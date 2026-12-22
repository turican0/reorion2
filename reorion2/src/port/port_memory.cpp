#include "port_memory.h"

#include <cstdlib>
#include <cstdio>
extern "C" void PortDebug_CrashLog(const char* fmt, ...);
extern "C" void PortDebug_Backtrace(const char* tag, int frames);
extern "C" void PortDebug_Symbolize(const char* tag, void* addr);
extern "C" unsigned PortGr_Clicks(void);
extern "C" unsigned PortGr_Waits(void);
#include <cstring>
#include <unordered_map>
#include <mutex>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace Port::Memory {

namespace {

struct AllocInfo {
    std::size_t size;
    const char* debugTag;
};

// Jednoducha evidence zivych alokaci. Mutex je tu kvuli budouci moznosti
// vicevlaknoveho pristupu (napr. asynchronni nacitani zdroju) - dnes to
// puvodni DOS kod resit nemusel, protoze byl vzdy jednovlaknovy.
std::mutex g_mutex;
std::unordered_map<void*, AllocInfo> g_liveAllocations;
std::size_t g_liveBytes = 0;
bool g_trackingEnabled = false;

// Emulovany rozpocet pameti - viz komentar v port_memory.h (vlna 11).
// 32 MiB odpovida referencnimu dosbox-x behu (memsize=32), na kterem byly
// zmerene hodnoty originalu (DPMI+memavl ~26.3 MB volnych po startu DOSu).
constexpr std::size_t kDefaultBudgetBytes = 32u * 1024u * 1024u;
std::size_t g_budgetBytes = kDefaultBudgetBytes;

// Vejde se dalsich "size" bajtu do rozpoctu? Volat pod zamkem g_mutex.
// Enforcement jen pri zapnute evidenci (bez ni nezname g_liveBytes) -
// Port::Memory::Init() se vola jako prvni vec v main(), takze herni beh
// je pokryty vzdy; bez Init() (izolovane testy) se chova jako driv.
bool FitsBudgetLocked(std::size_t size)
{
    if (!g_trackingEnabled)
        return true;
    return size <= g_budgetBytes && g_liveBytes <= g_budgetBytes - size;
}

} // namespace

// PORT (vlna 99): STRAZNI BAJTY kolem hernich alokaci.
// Herni pamet jde pres std::malloc, tedy pres SKUTECNOU haldu procesu - kdyz
// dekompilovany kod prestreli buffer, poskodi metadata haldy a Windows to
// nahlasi az pri nejakem pozdejsim free() UPLNE JINDE (typicky
// ntdll!RtlpFreeHeap na cizim vlakne - presne tak to vypadalo u FLEETS).
// S REORION2_MEM_GUARD=1 se kolem kazdeho bloku alokuje 32 B vzoru 0xAB a
// pri uvolneni (nebo na vyzadani) se rekne, KTERY blok prestrelil - i s tagem.
static std::size_t g_guard = 0;   // 0 = vypnuto
static const unsigned char kGuardByte = 0xAB;

static void FillGuards(unsigned char* raw, std::size_t size)
{
    if (!g_guard) return;
    std::memset(raw, kGuardByte, g_guard);
    std::memset(raw + g_guard + size, kGuardByte, g_guard);
}

// 0 = v poradku, -1 = poskozena predni straz, +1 = zadni
static int TestGuards(const unsigned char* raw, std::size_t size)
{
    if (!g_guard) return 0;
    for (std::size_t i = 0; i < g_guard; ++i)
        if (raw[i] != kGuardByte) return -1;
    for (std::size_t i = 0; i < g_guard; ++i)
        if (raw[g_guard + size + i] != kGuardByte) return 1;
    return 0;
}

struct FenceBlock { unsigned char* base; unsigned char* user; std::size_t size, total; };
static FenceBlock g_fenceBlocks[4096];
// TOOL: REORION2_MEM_FENCE=1 - every block gets its own pages with forbidden pages around (4 MB for the big
// ones) and ends at the end of a page: a write or read outside is logged with a backtrace (stderr, each
// instruction once) and the game goes on. Without the fence such an access hits whatever Windows put
// there - different in every run.
static bool FenceOn()
{
    static const bool s_on = [] { const char* e = std::getenv("REORION2_MEM_FENCE"); return e && *e == '1'; }();
    return s_on;
}

void* RawAlloc(std::size_t size)
{
    if (!FenceOn()) return std::malloc(size);
    std::size_t gap = size >= 0x10000 ? 0x400000 : 0x10000;
    const std::size_t span = (size + 0xFFF) & ~static_cast<std::size_t>(0xFFF);
    auto* base = static_cast<unsigned char*>(VirtualAlloc(nullptr, span + 2 * gap, MEM_RESERVE, PAGE_NOACCESS));
    if (!base) {   // the low 2 GB are in pieces: a smaller fence
        gap = 0x10000;
        base = static_cast<unsigned char*>(VirtualAlloc(nullptr, span + 2 * gap, MEM_RESERVE, PAGE_NOACCESS));
    }
    if (!base || !VirtualAlloc(base + gap, span, MEM_COMMIT, PAGE_READWRITE)) {
        std::fprintf(stderr, "FENCE: no room for a block of %zu B (error %lu)\n", size, GetLastError());
        return nullptr;
    }
    for (FenceBlock& b : g_fenceBlocks)
        if (!b.base) { b = FenceBlock{ base, base + gap + ((span - size) & ~static_cast<std::size_t>(15)), size, span + 2 * gap }; break; }
    std::memset(base + gap, 0xCD, span);
    return base + gap + ((span - size) & ~static_cast<std::size_t>(15));
}

void RawFree(void* p)
{
    if (!FenceOn()) { std::free(p); return; }
    MEMORY_BASIC_INFORMATION mi{};
    if (!p || !VirtualQuery(p, &mi, sizeof mi)) return;
    for (FenceBlock& b : g_fenceBlocks) if (b.base == mi.AllocationBase) b.base = nullptr;
    VirtualFree(mi.AllocationBase, 0, MEM_RELEASE);
}

// The fault handler (reorion2.cpp): the page is opened for the one instruction (single step) and
// closed again. 1 = it was a fence.
static void* s_fenceOpen[8];
static int s_fenceOpenN = 0;
int FenceFault(void* exceptionPointers)
{
    if (!FenceOn()) return 0;
    auto* ep = static_cast<EXCEPTION_POINTERS*>(exceptionPointers);
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_SINGLE_STEP) {
        if (!s_fenceOpenN) return 0;
        DWORD old;
        while (s_fenceOpenN) VirtualProtect(s_fenceOpen[--s_fenceOpenN], 0x1000, PAGE_NOACCESS, &old);
        ep->ContextRecord->EFlags &= ~0x100u;
        return 1;
    }
    if (ep->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || s_fenceOpenN == 8) return 0;
    auto* a = reinterpret_cast<unsigned char*>(ep->ExceptionRecord->ExceptionInformation[1]);
    for (const FenceBlock& b : g_fenceBlocks) {
        if (!b.base || a < b.base || a >= b.base + b.total) continue;
        void* page = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(a) & ~static_cast<uintptr_t>(0xFFF));
        MEMORY_BASIC_INFORMATION mi{};
        VirtualQuery(page, &mi, sizeof mi);
        if (mi.State != MEM_COMMIT) {
            if (!VirtualAlloc(page, 0x1000, MEM_COMMIT, PAGE_READWRITE)) return 0;
            std::memset(page, 0xCD, 0x1000);
        } else {
            DWORD old;
            VirtualProtect(page, 0x1000, PAGE_READWRITE, &old);
        }
        s_fenceOpen[s_fenceOpenN++] = page;
        ep->ContextRecord->EFlags |= 0x100u;   // TF

        static void* s_seen[256];
        static int s_seenN = 0;
        void* rip = reinterpret_cast<void*>(ep->ContextRecord->Rip);
        for (int i = 0; i < s_seenN; ++i) if (s_seen[i] == rip) return 1;
        if (s_seenN < 256) {
            s_seen[s_seenN++] = rip;
            const long long off = a - b.user;
            std::fprintf(stderr, "FENCE %s %lld B %s of a block of %zu B (c%u w%u)\n",
                         ep->ExceptionRecord->ExceptionInformation[0] == 1 ? "WRITE" : "read",
                         off < 0 ? -off : off - (long long)b.size, off < 0 ? "before the start" : "after the end", b.size,
                         PortGr_Clicks(), PortGr_Waits());
            PortDebug_Symbolize("FENCE", rip);
            PortDebug_Backtrace("fence", 16);
        }
        return 1;
    }
    return 0;
}

void Init()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    g_liveAllocations.clear();
    g_liveBytes = 0;
    g_trackingEnabled = true;

    // Volitelny prepis rozpoctu (v bajtech) - pro ladeni shody s DOSBox
    // referenci nebo simulaci mensiho stroje.
    if (std::getenv("REORION2_MEM_GUARD"))
        g_guard = 32;   // vlna 99: strazni bajty kolem kazde alokace

    if (const char* env = std::getenv("REORION2_MEM_BUDGET")) {
        const unsigned long long v = std::strtoull(env, nullptr, 0);
        if (v > 0)
            g_budgetBytes = (std::size_t)v;
    }
}

void Shutdown()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_trackingEnabled && !g_liveAllocations.empty()) {
        std::fprintf(stderr, "Port::Memory::Shutdown - nalezeno %zu neuvolnenych bloku (%zu bajtu):\n",
                      g_liveAllocations.size(), g_liveBytes);
        for (const auto& [ptr, info] : g_liveAllocations) {
            std::fprintf(stderr, "  %p  %zu bajtu  tag=%s\n", ptr, info.size,
                          info.debugTag ? info.debugTag : "(bez popisku)");
        }
        // OVERENO proti originalu (vlna 14): pri ukonceni hry je tento vypis
        // OCEKAVANY - puvodni DOS kod trvale zive bloky (resource buffer
        // 0x64000, VGA stranky, fonty...) NIKDY neuvolnoval a spolehal na
        // zanik procesu (v celem dumpu neexistuje jedine nfree na tyto
        // globaly, exit retez ShutdownSystems_113DBD jen resetuje mys/video/AIL).
        // Vyznam ma tento report pro bloky, ktere by rostly BEHEM hrani.
        std::fprintf(stderr, "  (pozn.: trvale bloky hry se pri exitu neuvolnuji ani v originale - viz PROGRESS.md vlna 14)\n");
    }
    g_trackingEnabled = false;
}

static std::size_t g_slackNext = 0;

void* Alloc(std::size_t size, const char* debugTag)
{
    const std::size_t slack = g_slackNext;   // outside the budget
    g_slackNext = 0;
    {
        // Rozpocet kontrolovat PRED malloc - emuluje DOS "dosla pamet",
        // vcetne pripadu, kdy dekompilovany kod dorazi se zapornym intem
        // pretypovanym na obri size_t (ten rozpocet prekroci vzdy).
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!FitsBudgetLocked(size))
            return nullptr;
    }

    unsigned char* raw = static_cast<unsigned char*>(RawAlloc(size + slack + 2 * g_guard));
    if (!raw)
        return nullptr;
    FillGuards(raw, size);
    void* ptr = raw + g_guard;

    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_trackingEnabled) {
        g_liveAllocations[ptr] = AllocInfo{size, debugTag};
        g_liveBytes += size;
    }
    return ptr;
}

void Free(void* ptr)
{
    if (!ptr)
        return;

    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_trackingEnabled) {
        auto it = g_liveAllocations.find(ptr);
        if (it != g_liveAllocations.end()) {
            if (g_guard) {
                unsigned char* raw = static_cast<unsigned char*>(ptr) - g_guard;
                int bad = TestGuards(raw, it->second.size);
                if (bad)
                    std::fprintf(stderr, "Port::Memory: PRESTRELENY BLOK %p (%zu B, tag=%s) - %s straz\n",
                                 ptr, it->second.size,
                                 it->second.debugTag ? it->second.debugTag : "?",
                                 bad < 0 ? "predni" : "zadni");
            }
            g_liveBytes -= it->second.size;
            g_liveAllocations.erase(it);
        }
    }
    RawFree(g_guard ? static_cast<unsigned char*>(ptr) - g_guard : ptr);
}

void* Realloc(void* ptr, std::size_t newSize, const char* debugTag)
{
    if (!ptr)
        return Alloc(newSize, debugTag);
    if (newSize == 0) {
        Free(ptr);
        return nullptr;
    }

    std::size_t oldSize = 0;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_liveAllocations.find(ptr);
        if (it != g_liveAllocations.end())
            oldSize = it->second.size;
        // Rozpocet: pocita se jen NARUST oproti stavajici velikosti bloku.
        if (newSize > oldSize && !FitsBudgetLocked(newSize - oldSize))
            return nullptr;
    }

    if (g_guard || FenceOn()) {
        // pod strazemi nejde volat realloc primo - blok ma jiny zacatek
        void* fresh = Alloc(newSize, debugTag);
        if (!fresh)
            return nullptr;
        std::memcpy(fresh, ptr, oldSize < newSize ? oldSize : newSize);
        Free(ptr);
        return fresh;
    }
    void* newPtr = std::realloc(ptr, newSize);
    if (!newPtr)
        return nullptr; // puvodni ptr dle realloc kontraktu zustava platny

    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_trackingEnabled) {
        if (oldSize) {
            g_liveAllocations.erase(ptr);
            g_liveBytes -= oldSize;
        }
        g_liveAllocations[newPtr] = AllocInfo{newSize, debugTag};
        g_liveBytes += newSize;
    }
    return newPtr;
}

// PORT (vlna 99): projde VSECHNY zive bloky a nahlasi prvni, ktery ma
// poskozenou straz. Volat po podezrelem useku (napr. po vykresleni
// obrazovky) - rekne jmeno a velikost bloku, ktery se prestrelil, misto aby
// se chyba projevila az za dlouho v ntdll pri cizim free().
// Bez REORION2_MEM_GUARD=1 nedela nic a vraci 0.
int CheckGuards(const char* where)
{
    if (!g_guard)
        return 0;
    std::lock_guard<std::mutex> lock(g_mutex);
    int damaged = 0;
    for (const auto& [ptr, info] : g_liveAllocations) {
        const unsigned char* raw = static_cast<const unsigned char*>(ptr) - g_guard;
        int bad = TestGuards(raw, info.size);
        if (!bad)
            continue;
        ++damaged;
        if (damaged == 1) {
            std::fprintf(stderr, "Port::Memory[%s]: PRESTRELENY BLOK %p (%zu B, tag=%s) - %s straz\n",
                         where ? where : "?", ptr, info.size,
                         info.debugTag ? info.debugTag : "?", bad < 0 ? "predni" : "zadni");
            std::fflush(stderr);
            PortDebug_CrashLog("MEM[%s]: prestreleny blok %p (%zu B, tag=%s) - %s straz",
                               where ? where : "?", ptr, info.size,
                               info.debugTag ? info.debugTag : "?", bad < 0 ? "predni" : "zadni");
        }
    }
    return damaged;
}

std::size_t GetLiveBytes()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_liveBytes;
}

std::size_t GetLiveAllocationCount()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_liveAllocations.size();
}

std::size_t GetBudgetBytes()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_budgetBytes;
}

std::size_t GetAvailableBytes()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_liveBytes < g_budgetBytes ? g_budgetBytes - g_liveBytes : 0;
}

} // namespace Port::Memory

// ---------------------------------------------------------------------
// C-linkage most - viz port_memory.h. Vsechny 4 funkce jsou
// jen tenke obalky nad Port::Memory:: API vyse.
extern "C" {

void* PortMemory_Alloc(size_t size)
{
    return Port::Memory::Alloc(size, "malloc");
}

void* PortMemory_Calloc(size_t count, size_t size)
{
    // std::malloc negarantuje vynulovani pameti - calloc na rozdil od
    // malloc musi vratit vynulovany blok, proto rucni memset.
    std::size_t total = count * size;
    void* ptr = Port::Memory::Alloc(total, "calloc");
    if (ptr)
        std::memset(ptr, 0, total);
    return ptr;
}

void* PortMemory_Realloc(void* ptr, size_t size)
{
    return Port::Memory::Realloc(ptr, size, "realloc");
}

void PortMemory_SlackNext(size_t bytes)
{
    Port::Memory::g_slackNext = bytes;
}

int PortMemory_Free(void* ptr)
{
    if (!ptr)
        return 0;
    Port::Memory::Free(ptr);
    return 1;
}

int memavl(void)
{
    // Watcom _memavl: kolik bajtu je jeste k dispozici pro alokaci.
    // V portu = zbytek emulovaneho rozpoctu. Clamp na INT_MAX kvuli
    // navratovemu typu int (dekompilovany kod pocita v intech).
    const std::size_t avail = Port::Memory::GetAvailableBytes();
    return avail > 0x7FFFFFFFu ? 0x7FFFFFFF : (int)avail;
}

} // extern "C"