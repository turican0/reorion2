// reorion2.cpp - vstupni bod portu hry Orion (puvodne DOS/real-mode binarka).
//
// Puvodni main() jen volal dekompilovanou funkci main__0 (dnes prejmenovanou
// na GameMain_10057, viz PROGRESS.md - vlna 01). Ted uz sem navic patri
// inicializace portovaci vrstvy (SDL3 okno/terminal/zvuk/mys) v poradi, ktere
// odpovida tomu, jak si to drivejsi DOS program cekal od BIOSu/DOSu: video a
// "textovy" rezim musi byt pripraveny driv, nez GameMain_10057 zacne cokoliv
// vypisovat nebo kreslit.

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <windows.h>
#include <dbghelp.h>
#include <map>
#include <string>
#pragma comment(lib, "dbghelp.lib")

// DEBUG (temporary, wave-23 x64 bisection): print the faulting instruction/address
// when an unhandled SEH exception occurs, since the default CRT abort() path gives
// no diagnostic info at all. Defined before including orion_common.h so the
// project's decomp_compat.h macros (fflush/fprintf -> PortFile_*)
// don't clobber this plain Win32 code.
/* vlna 92: dopredna deklarace - definice je az na konci souboru. */
extern "C" void PortDebug_Symbolize(const char* tag, void* addr);
extern "C" void PortDebug_CrashLog(const char* fmt, ...);
extern "C" void PortDebug_Backtrace(const char* tag, int frames);
extern "C" void PortDebug_WatchEnable(int on);
namespace Port::Memory { int FenceFault(void* exceptionPointers); }   // port_memory.cpp
extern "C" void PortDebug_RngRingFlush();
extern "C" unsigned PortGr_Clicks(void);   /* port_rec.cpp: GAMEPLAY position for the watchpoint report */
extern "C" unsigned PortGr_Waits(void);
extern "C" void PortCtl_Init();   /* vlna 112: srovnavaci harness (port_ctl.cpp) */
extern "C" uint8_t dseg[];   /* wave 184: REORION2_HWWATCH */
extern "C" void InitDataSegment(void);   /* wave 180: pointer slots of the data segment (orion_dseg.c) */
extern "C" void InitEseg150(void);       /* wave 185: pointer slots of the 1.50 block data (orion150_eseg.c) */
extern "C" uint8_t eseg[], ecode[];
extern "C" int sub_2029AB(char* a1, char* a2, int a3, uint32_t* a4, int a5, int a6, int a7, int a8);
extern "C" int g_orion150;   /* wave 185: the game functions take the 1.50 hooks (orion150_hooks.h) */

// Wave 185: the 1.50 patch block starts like in ORION150.EXE before main__0 (main_ 10018 -> 169725 ->
// loader 169583 -> 169716 call entry 2029AB). Its arguments: argc, argv (32-bit pointers), block base,
// block size 0x7598E (code + data), data object base, code object base. Only with REORION2_150=1 until
// the hooks are wired into the 1.31 functions.
static void Start150(int argc, char** argv)
{
    static uint32_t argv32[64];
    int n = argc < 63 ? argc : 63;

    InitEseg150();
    g_orion150 = 1;
    for (int i = 0; i < n; ++i)
        argv32[i] = (uint32_t)(uintptr_t)argv[i];
    sub_2029AB(nullptr, nullptr, n, argv32, (int)(intptr_t)ecode, 0x7598E, (int)(intptr_t)dseg, 0x10000);
}

// PORT (vlna 133): spinac vypisu hardwaroveho watchpointu (PortDebug_WatchWrite).
// Registr zustava nastaveny, jen se hlaseni potlaci - hodi se, kdyz se
// sledovana promenna legitimne prepisuje casto a hleda se JEDEN konkretni zapis.
static volatile long g_watchLog = 1;

extern "C" void PortRec_Flush(void);

static LONG __stdcall DebugVectoredHandler(EXCEPTION_POINTERS* ep)
{
    // PORT (vlna 92): POJISTKA PROTI ZACYKLENI. Vectored handler bezi na
    // KAZDOU vyjimku vcetne te, kterou zpusobi sam (StackWalk64 nad
    // rozbitym zasobnikem cte mimo). Bez tehle zavory se do stderr valily
    // tisice radku `av_read=0xFFFFFFFFFFFFFFFF` a PRVNI - jediny zajimavy -
    // vypis se v nich ztratil (zmereno pri padu na obrazovce kolonie).
    static volatile LONG s_inHandler = 0;
    if (InterlockedCompareExchange(&s_inHandler, 1, 0) != 0)
        return EXCEPTION_CONTINUE_SEARCH;
    struct HandlerGuard { volatile LONG* f; ~HandlerGuard() { InterlockedExchange((LONG*)f, 0); } } guard{ &s_inHandler };

    if (Port::Memory::FenceFault(ep)) return EXCEPTION_CONTINUE_EXECUTION;   // REORION2_MEM_FENCE

    // PORT (vlna 130): HARDWAROVY WATCHPOINT. Kdyz je nastaveny pres
    // PortDebug_WatchWrite, procesor po kazdem zapisu na hlidanou adresu
    // vyvola EXCEPTION_SINGLE_STEP a DR6 rekne, ktery registr to byl.
    // Timhle se najde prepisujici instrukce primo, bez hadani podle sousedu.
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_SINGLE_STEP &&
        (ep->ContextRecord->Dr6 & 0xF) != 0)
    {
        static int s_hits = 0;
        static const int s_max = std::getenv("REORION2_HWWATCH_MAX") ? std::atoi(std::getenv("REORION2_HWWATCH_MAX")) : 8;   // wave 184
        if (s_hits < s_max && g_watchLog) {
            ++s_hits;
            PortDebug_CrashLog("WATCHPOINT: zapis na hlidanou adresu, DR6=0x%llx rip=%p",
                               (unsigned long long)ep->ContextRecord->Dr6,
                               (void*)ep->ContextRecord->Rip);
            std::fprintf(stderr, "WATCHPOINT hit c%u w%u\n", PortGr_Clicks(), PortGr_Waits());   // GAMEPLAY position
            PortDebug_Backtrace("watchpoint", 12);
        }
        ep->ContextRecord->Dr6 = 0;
        return EXCEPTION_CONTINUE_EXECUTION;
    }

    DWORD code = ep->ExceptionRecord->ExceptionCode;
    if (code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_STACK_OVERFLOW ||
        code == EXCEPTION_ILLEGAL_INSTRUCTION || code == EXCEPTION_INT_DIVIDE_BY_ZERO)
    {
        // wave 183: a second fault after the first one (corrupted heap - dbghelp
        // and the CRT keep faulting) used to loop here forever; end the process
        static int s_faults = 0;
        if (++s_faults > 1) {
            PortRec_Flush();
            TerminateProcess(GetCurrentProcess(), 3);
        }
        PortRec_Flush();   // wave 183: the record keeps everything up to the crash
        std::fprintf(stderr, "SEH code=0x%08lX addr=%p", code, ep->ExceptionRecord->ExceptionAddress);
        if (code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2)
        {
            // ExceptionInformation[0]: 0 = cteni, 1 = zapis, 8 = DEP/spusteni.
            // Puvodne se tu vsechno nenulove tisklo jako "write", takze skok
            // pres rozbity funkcni ukazatel vypadal jako zapis - matouci.
            ULONG_PTR kind = ep->ExceptionRecord->ExceptionInformation[0];
            const char* kindName = kind == 0 ? "read" : (kind == 1 ? "write" : "execute");
            std::fprintf(stderr, " av_%s(info0=%zu)=0x%p", kindName, (size_t)kind,
                (void*)ep->ExceptionRecord->ExceptionInformation[1]);
        }
        // PORT (vlna 92): modul + RVA se tisknou HNED. Drive se vypisovaly
        // az za rozvinutim zasobniku, takze kdyz to rozvinuti spadlo,
        // zbyla jen absolutni adresa - a ta je pri ASLR k nicemu.
        {
            HMODULE m0 = nullptr;
            if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                   (LPCSTR)ep->ExceptionRecord->ExceptionAddress, &m0) && m0)
            {
                char p0[MAX_PATH] = {0};
                GetModuleFileNameA(m0, p0, MAX_PATH);
                std::fprintf(stderr, " module=%s base=%p rva=0x%zx\n", p0, (void*)m0,
                    (size_t)((char*)ep->ExceptionRecord->ExceptionAddress - (char*)m0));
                std::fflush(stderr);
                PortDebug_CrashLog("SEH code=0x%08lX addr=%p rva=0x%zx modul=%s", code,
                    ep->ExceptionRecord->ExceptionAddress,
                    (size_t)((char*)ep->ExceptionRecord->ExceptionAddress - (char*)m0), p0);
            }
            // a rovnou i jmeno funkce + radek (PortDebug_Symbolize umi obe).
            PortDebug_Symbolize("SEH.rip", (void*)ep->ExceptionRecord->ExceptionAddress);
        }
#if !defined(_M_IX86)
        // Kdyz RIP neni v zadnem modulu, StackWalk64 nema podle ceho rozvinout
        // ramec a vypis konci hned. Skok pres rozbity ukazatel ale nechava
        // navratovou adresu na vrcholu zasobniku - vypiseme prvnich par
        // qwordu, ktere lezi v nejakem modulu, at je videt volajici.
        HMODULE faultMod = nullptr;
        if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                (LPCSTR)ep->ExceptionRecord->ExceptionAddress, &faultMod))
        {
            const ULONG_PTR* sp = (const ULONG_PTR*)ep->ContextRecord->Rsp;
            for (int i = 0, shown = 0; i < 24 && shown < 6; ++i)
            {
                HMODULE m = nullptr;
                if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                       (LPCSTR)sp[i], &m) && m)
                {
                    char p[MAX_PATH] = {0};
                    GetModuleFileNameA(m, p, MAX_PATH);
                    std::fprintf(stderr, "  stack[%d] = %p  %s+0x%zx\n", i, (void*)sp[i], p,
                                 (size_t)((char*)sp[i] - (char*)m));
                    ++shown;
                }
            }
        }
#endif
        HMODULE mod = nullptr;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                (LPCSTR)ep->ExceptionRecord->ExceptionAddress, &mod))
        {
            char path[MAX_PATH] = {0};
            GetModuleFileNameA(mod, path, MAX_PATH);
            std::fprintf(stderr, " module=%s base=%p rva=0x%zx", path, (void*)mod,
                (size_t)((char*)ep->ExceptionRecord->ExceptionAddress - (char*)mod));
        }
        std::fprintf(stderr, "\n");

        // PORT (wave 24e): print the call stack so an AV inside a CRT/system
        // DLL (e.g. memcpy called with a garbage pointer/size) can still be
        // traced back to the game-code call site that triggered it - without
        // this, "module=vcruntime140d.dll" alone gives no way to find the bug.
        SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
        HANDLE process = GetCurrentProcess();
        // PORT (vlna 101): SymInitialize VRACI FALSE, kdyz uz je pro proces
        // inicializovano - a to od vlny 92 je, protoze PortDebug_Symbolize se
        // vola o par radku vys. Podminka tim cely vypis zasobniku umlcela,
        // takze u padu v CRT (memcpy) nebylo videt, kdo ho zavolal.
        SymInitialize(process, nullptr, TRUE);
        {
            STACKFRAME64 frame = {};
            DWORD machine = IMAGE_FILE_MACHINE_AMD64;
#if defined(_M_IX86)
            machine = IMAGE_FILE_MACHINE_I386;
            frame.AddrPC.Offset = ep->ContextRecord->Eip;
            frame.AddrFrame.Offset = ep->ContextRecord->Ebp;
            frame.AddrStack.Offset = ep->ContextRecord->Esp;
#else
            frame.AddrPC.Offset = ep->ContextRecord->Rip;
            frame.AddrFrame.Offset = ep->ContextRecord->Rbp;
            frame.AddrStack.Offset = ep->ContextRecord->Rsp;
#endif
            frame.AddrPC.Mode = AddrModeFlat;
            frame.AddrFrame.Mode = AddrModeFlat;
            frame.AddrStack.Mode = AddrModeFlat;

            CONTEXT ctx = *ep->ContextRecord;
            for (int i = 0; i < 32; ++i)
            {
                if (!StackWalk64(machine, process, GetCurrentThread(), &frame, &ctx,
                                  nullptr, SymFunctionTableAccess64, SymGetModuleBase64, nullptr))
                    break;
                if (frame.AddrPC.Offset == 0)
                    break;

                char symBuf[sizeof(SYMBOL_INFO) + 256] = {0};
                SYMBOL_INFO* sym = (SYMBOL_INFO*)symBuf;
                sym->SizeOfStruct = sizeof(SYMBOL_INFO);
                sym->MaxNameLen = 256;
                DWORD64 displacement = 0;
                // PORT (vlna 89): doplneno CISLO RADKU. SYMOPT_LOAD_LINES uz je
                // nastaveno vys, ale vypis ho nepouzival, takze se z padu dal
                // vycist jen offset typu "sub_11B05A+0xb11" a radek se musel
                // dohledavat rucne (nebo cekat, az uzivatel posle screenshot
                // z debuggeru). Hlidac (REORION2_WATCHDOG) to umi uz od vlny 84,
                // tady to chybelo.
                IMAGEHLP_LINE64 line = {};
                line.SizeOfStruct = sizeof(line);
                DWORD lineDisp = 0;
                if (SymFromAddr(process, frame.AddrPC.Offset, &displacement, sym))
                {
                    if (SymGetLineFromAddr64(process, frame.AddrPC.Offset, &lineDisp, &line))
                        std::fprintf(stderr, "  #%d %p %s+0x%llx  (%s:%lu)\n", i,
                                     (void*)frame.AddrPC.Offset, sym->Name,
                                     (unsigned long long)displacement,
                                     line.FileName, (unsigned long)line.LineNumber);
                    else
                        std::fprintf(stderr, "  #%d %p %s+0x%llx\n", i, (void*)frame.AddrPC.Offset,
                                     sym->Name, (unsigned long long)displacement);
                }
                else
                    std::fprintf(stderr, "  #%d %p ?\n", i, (void*)frame.AddrPC.Offset);
            }
            SymCleanup(process);
        }
        std::fflush(stderr);
        PortDebug_RngRingFlush();   // the rings show where the run left the original
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// ---------------------------------------------------------------------
// HLIDAC ZAMRZNUTI (vlna 26 pokr. 35)
// Kdyz se delsi dobu nezavola Present(), hra uvizla ve smycce a okno
// prestane odpovidat - z logu se pak nepozna KDE. Na stroji neni cdb ani
// windbg, ale dbghelp uz linkujeme kvuli SEH vypisu, takze si zasobnik
// hlavniho vlakna rozvineme sami: pozastavime ho, precteme kontext a
// vypiseme ramce. Presne to, co by ukazal debugger.
// Zapina REORION2_WATCHDOG=<sekundy>.
static HANDLE g_mainThread = nullptr;
static volatile LONG64 g_lastPresentTick = 0;

extern "C" void PortWatchdog_Ping(void)
{
    InterlockedExchange64(&g_lastPresentTick, (LONG64)GetTickCount64());
}

static DWORD WINAPI WatchdogProc(LPVOID param)
{
    const DWORD timeoutMs = (DWORD)(uintptr_t)param;
    bool reported = false;
    for (;;) {
        Sleep(500);
        const LONG64 last = InterlockedCompareExchange64(&g_lastPresentTick, 0, 0);
        if (last == 0)
            continue;
        const ULONGLONG now = GetTickCount64();
        if ((ULONGLONG)(now - (ULONGLONG)last) < timeoutMs) { reported = false; continue; }
        if (reported)
            continue;
        reported = true;

        std::fprintf(stderr, "\n=== HLIDAC: zadny Present uz %llu ms - zasobnik hlavniho vlakna ===\n",
                     (unsigned long long)(now - (ULONGLONG)last));
        if (SuspendThread(g_mainThread) == (DWORD)-1) {
            std::fprintf(stderr, "HLIDAC: nelze pozastavit hlavni vlakno\n");
            continue;
        }
        CONTEXT ctx = {};
        ctx.ContextFlags = CONTEXT_FULL;
        if (GetThreadContext(g_mainThread, &ctx)) {
            SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
            HANDLE proc = GetCurrentProcess();
            SymInitialize(proc, nullptr, TRUE);
            STACKFRAME64 f = {};
            f.AddrPC.Offset = ctx.Rip;    f.AddrPC.Mode = AddrModeFlat;
            f.AddrFrame.Offset = ctx.Rbp; f.AddrFrame.Mode = AddrModeFlat;
            f.AddrStack.Offset = ctx.Rsp; f.AddrStack.Mode = AddrModeFlat;
            for (int i = 0; i < 20; ++i) {
                if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, proc, g_mainThread, &f, &ctx,
                                 nullptr, SymFunctionTableAccess64, SymGetModuleBase64, nullptr))
                    break;
                if (!f.AddrPC.Offset)
                    break;
                unsigned char buf[sizeof(SYMBOL_INFO) + 256] = {0};
                auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
                sym->SizeOfStruct = sizeof(SYMBOL_INFO);
                sym->MaxNameLen = 255;
                DWORD64 disp = 0;
                IMAGEHLP_LINE64 line = {}; line.SizeOfStruct = sizeof(line);
                DWORD lineDisp = 0;
                if (SymFromAddr(proc, f.AddrPC.Offset, &disp, sym)) {
                    if (SymGetLineFromAddr64(proc, f.AddrPC.Offset, &lineDisp, &line))
                        std::fprintf(stderr, "  #%d %s+0x%llx  (%s:%lu)\n", i, sym->Name,
                                     (unsigned long long)disp, line.FileName, line.LineNumber);
                    else
                        std::fprintf(stderr, "  #%d %s+0x%llx\n", i, sym->Name,
                                     (unsigned long long)disp);
                } else {
                    std::fprintf(stderr, "  #%d %p\n", i, (void*)f.AddrPC.Offset);
                }
            }
        }
        ResumeThread(g_mainThread);
        std::fflush(stderr);
    }
    return 0;
}

static void StartWatchdog()
{
    const char* env = getenv("REORION2_WATCHDOG");
    if (!env)
        return;
    int seconds = atoi(env);
    if (seconds <= 0)
        seconds = 5;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(),
                    GetCurrentProcess(), &g_mainThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
    PortWatchdog_Ping();
    CreateThread(nullptr, 0, WatchdogProc, (LPVOID)(uintptr_t)(seconds * 1000), 0, nullptr);
    std::fprintf(stderr, "HLIDAC zapnut, prah %d s\n", seconds);
}


// Prelozi adresu na jmeno funkce + radek (vlna 26 pokr. 37). Pouziva se z
// dekompilovaneho kodu k identifikaci volajiciho pres _ReturnAddress().
// PORT (vlna 103): vypis N ramcu zasobniku z MISTA VOLANI v hernim kodu.
// `PortDebug_Symbolize(_ReturnAddress())` rekne jen primeho volajiciho; kdyz je
// chyba o dva-tri ramce vys (typicky u obecnych kreslicich funkci jako
// FlicDraw_12A478, kterou vola pul hry), je potreba videt cely retez.
// PORT (vlna 130): nastavi hardwarovy watchpoint na ZAPIS.
//
// Debug registry jsou per-vlakno, takze se to musi volat z toho vlakna,
// ktere hru pousti (hlavni). `len` smi byt 1, 2 nebo 4 a adresa musi byt
// na tolik zarovnana - jinak procesor hlidani proste neprovede.
//
// DR7: bity 0/2/4/6 = "lokalne zapnuto" pro DR0..DR3, pak dvojice bitu
// od 16 urcuji typ (01 = zapis) a od 18 delku (00=1 B, 01=2 B, 11=4 B).
// PORT (vlna 133): spinac vypisu watchpointu. Registr zustava nastaveny,
// jen se hlaseni potlaci - viz PortDebug_WatchWrite nize.

extern "C" void PortDebug_WatchEnable(int on)
{
    g_watchLog = on ? 1 : 0;
}

extern "C" void PortDebug_WatchWrite(void* addr, int len)
{
    static int slot = 0;
    static void* uz[4] = {};
    for (int s = 0; s < 4; ++s)
        if (uz[s] == addr)
            return;              // tuhle adresu uz hlidame
    if (slot > 3 || !addr)
        return;
    CONTEXT ctx = {};
    ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    HANDLE th = GetCurrentThread();
    if (!GetThreadContext(th, &ctx)) {
        PortDebug_CrashLog("WATCHPOINT: GetThreadContext selhalo");
        return;
    }
    const DWORD64 a = (DWORD64)(uintptr_t)addr;
    switch (slot) {
        case 0: ctx.Dr0 = a; break;
        case 1: ctx.Dr1 = a; break;
        case 2: ctx.Dr2 = a; break;
        default: ctx.Dr3 = a; break;
    }
    DWORD64 delka = (len == 1) ? 0ull : (len == 2) ? 1ull : 3ull;
    ctx.Dr7 &= ~(0xFull << (16 + 4 * slot));
    ctx.Dr7 |= (1ull | (delka << 2)) << (16 + 4 * slot);   // 01 = zapis
    ctx.Dr7 |= 1ull << (2 * slot);                          // lokalne zapnuto
    ctx.Dr6 = 0;
    if (!SetThreadContext(th, &ctx)) {
        PortDebug_CrashLog("WATCHPOINT: SetThreadContext selhalo (err=%lu)", GetLastError());
        return;
    }
    PortDebug_CrashLog("WATCHPOINT: hlidam zapis na %p (%d B, DR%d)", addr, len, slot);
    uz[slot] = addr;
    ++slot;
}


extern "C" void PortDebug_Backtrace(const char* tag, int frames)
{
    static bool btInited = false;
    HANDLE proc = GetCurrentProcess();
    if (!btInited) { SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME); SymInitialize(proc, nullptr, TRUE); btInited = true; }
    if (frames <= 0 || frames > 24) frames = 8;
    void* stack[24] = {0};
    USHORT got = CaptureStackBackTrace(1, (ULONG)frames, stack, nullptr);
    unsigned char btbuf[sizeof(SYMBOL_INFO) + 256] = {0};
    SYMBOL_INFO* sym = reinterpret_cast<SYMBOL_INFO*>(btbuf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    for (USHORT i = 0; i < got; ++i) {
        DWORD64 disp = 0;
        IMAGEHLP_LINE64 line = {}; line.SizeOfStruct = sizeof(line);
        DWORD ld = 0;
        if (SymFromAddr(proc, (DWORD64)stack[i], &disp, sym)) {
            if (SymGetLineFromAddr64(proc, (DWORD64)stack[i], &ld, &line))
                std::fprintf(stderr, "BT %s #%u %s+0x%llx  (%s:%lu)\n", tag, i, sym->Name,
                             (unsigned long long)disp, line.FileName, line.LineNumber);
            else
                std::fprintf(stderr, "BT %s #%u %s+0x%llx\n", tag, i, sym->Name,
                             (unsigned long long)disp);
        } else {
            std::fprintf(stderr, "BT %s #%u %p\n", tag, i, stack[i]);
        }
    }
    std::fflush(stderr);
}

extern "C" int g_rngLogArmed = 0;

// TOOL (wave 182): the RNG call sequence of a turn, to compare with DOSBox
// (DUMPREGS at Random_1247A0 gives eax = argument and the return address).
// TOOL (wave 184): REORION2_RNG_RING=<file> - the same sequence kept in memory without any
// further calls (the file log rewrites deep stack and so changes uninitialized locals of
// the game); written with symbols by PortDebug_RngRingFlush at the GAMEPLAY END
struct RngRingEntry { unsigned arg, seed; void* caller; unsigned clicks, waits; };
extern "C" unsigned PortGr_Clicks(void);
extern "C" unsigned PortGr_Waits(void);
static RngRingEntry g_rngRing[1 << 20];   // circular, the last 1M calls (absolute index in the dump)
extern "C" unsigned g_rngRingN = 0;
// PORT_RING_PUT (decomp_compat.h) writes here directly - a probe without any call (no stack use)
extern "C" void* g_portRing = nullptr;
static const char* g_rngRingPath = nullptr;

static void GrRingFlush();

// TOOL (wave 184): REORION2_MEM_RING=<file> - PortDebug_MemRing(tag, p, len) copies game memory
// into a static buffer (records: tag, len, bytes), written by PortDebug_RngRingFlush
static unsigned char g_memRing[32 << 20];
static size_t g_memRingN = 0;
static int g_memRingOn = -1;
static const char* g_memRingPath = nullptr;

extern "C" void PortDebug_MemRing(unsigned tag, const void* p, unsigned len)
{
    if (g_memRingOn < 0) {
        g_memRingPath = std::getenv("REORION2_MEM_RING");
        g_memRingOn = g_memRingPath && *g_memRingPath;
    }
    if (!g_memRingOn || g_memRingN + 8 + len > sizeof(g_memRing)) return;
    memcpy(g_memRing + g_memRingN, &tag, 4);
    memcpy(g_memRing + g_memRingN + 4, &len, 4);
    memcpy(g_memRing + g_memRingN + 8, p, len);
    g_memRingN += 8 + len;
}

// TOOL: REORION2_STACK_SCRUB=<byte> - fills 128 KB of the stack below the caller with the byte
// (called at every frame wait), so a game read of an uninitialized local sees that byte instead
// of whatever earlier calls left there; two runs with different bytes diverge at such a read
extern "C" __declspec(noinline) void PortDebug_StackScrub(void)
{
    static int pat = -2;
    if (pat == -2) {
        const char* s = std::getenv("REORION2_STACK_SCRUB");
        pat = (s && *s) ? (int)(std::strtol(s, nullptr, 0) & 0xFF) : -1;
    }
    if (pat < 0) return;
    volatile unsigned char buf[128 * 1024];
    for (size_t i = 0; i < sizeof(buf); ++i) buf[i] = (unsigned char)pat;
}

static void MemRingFlush()
{
    if (g_memRingOn != 1) return;
    g_memRingOn = 0;
    if (FILE* f = std::fopen(g_memRingPath, "wb")) {
        std::fwrite(g_memRing, 1, g_memRingN, f);
        std::fclose(f);
    }
}

extern "C" void PortDebug_RngRingFlush()
{
    GrRingFlush();
    MemRingFlush();
    if (!g_rngRingPath) return;
    // rewritten at every GAMEPLAY END (each source ends once), so the file holds the calls
    // up to the last source end
    // written to <path>.tmp and renamed, so a kill during the write keeps the previous dump
    const std::string tmp = std::string(g_rngRingPath) + ".tmp";
    FILE* f = std::fopen(tmp.c_str(), "w");
    if (!f) return;
    HANDLE proc = GetCurrentProcess();
    static bool symInit = false;
    if (!symInit) { SymSetOptions(SYMOPT_UNDNAME); SymInitialize(proc, nullptr, TRUE); symInit = true; }
    unsigned char buf[sizeof(SYMBOL_INFO) + 256] = {0};
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    std::map<void*, std::string> names;
    const unsigned size = 1u << 20;
    for (unsigned i = g_rngRingN > size ? g_rngRingN - size : 0; i < g_rngRingN; ++i) {
        const RngRingEntry& e = g_rngRing[i & (size - 1)];
        auto it = names.find(e.caller);
        if (it == names.end()) {
            DWORD64 disp = 0;
            char s[300];
            if (SymFromAddr(proc, (DWORD64)e.caller, &disp, sym)) std::snprintf(s, sizeof s, "%s+0x%llx", sym->Name, (unsigned long long)disp);
            else std::snprintf(s, sizeof s, "%p", e.caller);
            it = names.emplace(e.caller, s).first;
        }
        std::fprintf(f, "%u %u %08X %s c%u w%u\n", i, e.arg, e.seed, it->second.c_str(), e.clicks, e.waits);
    }
    std::fclose(f);
    MoveFileExA(tmp.c_str(), g_rngRingPath, MOVEFILE_REPLACE_EXISTING);
}

extern "C" void PortDebug_RngLog(unsigned arg, unsigned seed, void* caller)
{
    static FILE* f = nullptr;
    static bool tried = false;
    static bool inited = false;
    static unsigned n = 0;
    if (!tried) {
        tried = true;
        const char* path = std::getenv("REORION2_RNG_LOG");
        if (path && *path)
            f = std::fopen(path, "w");
        else if ((path = std::getenv("REORION2_RNG_RING")) && *path) {
            g_rngRingPath = path;
            g_portRing = g_rngRing;
            std::atexit(PortDebug_RngRingFlush);   // also at the end of the game (some records never END)
        }
    }
    if (g_rngRingPath) {
        g_rngRing[g_rngRingN++ & ((1u << 20) - 1)] = RngRingEntry{ arg, seed, caller, PortGr_Clicks(), PortGr_Waits() };
        return;
    }
    if (!f)
        return;
    HANDLE proc = GetCurrentProcess();
    if (!inited) { SymSetOptions(SYMOPT_UNDNAME); SymInitialize(proc, nullptr, TRUE); inited = true; }
    unsigned char buf[sizeof(SYMBOL_INFO) + 256] = {0};
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    DWORD64 disp = 0;
    if (SymFromAddr(proc, (DWORD64)caller, &disp, sym))
        std::fprintf(f, "%u %u %08X %s+0x%llx", n++, arg, seed, sym->Name, (unsigned long long)disp);
    else
        std::fprintf(f, "%u %u %08X %p", n++, arg, seed, caller);
    // wave 184: the caller's caller too (frames: this, Random_1247A0, caller, its caller)
    void* fr[4] = {};
    DWORD64 d2 = 0;
    if (RtlCaptureStackBackTrace(0, 4, fr, nullptr) == 4 && SymFromAddr(proc, (DWORD64)fr[3], &d2, sym))
        std::fprintf(f, " %s+0x%llx", sym->Name, (unsigned long long)d2);
    std::fprintf(f, "\n");
    std::fflush(f);
}

// TOOL (wave 184): REORION2_GR_TRACE=<file> - every GAMEPLAY input read (sources 8-18) with
// the game function that called the accessor, to compare with DOSBox DUMPREGS at the accessors
// REORION2_GR_RING=<file>: the same kept in memory (frames only), written by PortDebug_RngRingFlush
struct GrRingEntry { int src; unsigned value; void* fr[6]; };
static GrRingEntry g_grRing[1 << 18];
static unsigned g_grRingN = 0;
static const char* g_grRingPath = nullptr;

extern "C" void PortDebug_GrTrace(int src, unsigned value)
{
    static FILE* f = nullptr;
    static bool tried = false, inited = false;
    static unsigned long long n = 0;
    if (!tried) {
        tried = true;
        if (const char* p = std::getenv("REORION2_GR_TRACE"); p && *p) f = std::fopen(p, "w");
        else if ((p = std::getenv("REORION2_GR_RING")) && *p) {
            g_grRingPath = p;
            std::atexit(GrRingFlush);
        }
    }
    if (g_grRingPath && ((src >= 8 && src <= 18) || src == 22) && g_grRingN < (1u << 18)) {
        void* fr[9] = {};
        RtlCaptureStackBackTrace(0, 9, fr, nullptr);
        g_grRing[g_grRingN++] = GrRingEntry{ src, value, { fr[3], fr[4], fr[5], fr[6], fr[7], fr[8] } };
        return;
    }
    if (!f || src < 8 || src > 18) return;
    HANDLE proc = GetCurrentProcess();
    if (!inited) { SymSetOptions(SYMOPT_UNDNAME); SymInitialize(proc, nullptr, TRUE); inited = true; }
    void* fr[6] = {};
    // frames: this, PortGr_Value, the accessor (GetMouseX_123ABA..), its caller, 2 more callers
    const USHORT got = RtlCaptureStackBackTrace(0, 6, fr, nullptr);
    unsigned char buf[sizeof(SYMBOL_INFO) + 256] = {0};
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    std::fprintf(f, "%llu %d %X", n++, src, value);
    for (USHORT k = 3; k < got; ++k) {
        DWORD64 disp = 0;
        if (SymFromAddr(proc, (DWORD64)fr[k], &disp, sym)) std::fprintf(f, " %s+0x%llx", sym->Name, (unsigned long long)disp);
        else std::fprintf(f, " ?");
    }
    std::fprintf(f, "\n");
}

static void GrRingFlush()
{
    if (!g_grRingPath) return;
    // rewritten at every GAMEPLAY END and at the exit, so the file holds the whole run;
    // <path>.tmp is renamed, so a kill during the write keeps the previous dump
    const std::string tmp = std::string(g_grRingPath) + ".tmp";
    FILE* f = std::fopen(tmp.c_str(), "w");
    if (!f) return;
    HANDLE proc = GetCurrentProcess();
    static bool symInit = false;
    if (!symInit) { SymSetOptions(SYMOPT_UNDNAME); SymInitialize(proc, nullptr, TRUE); symInit = true; }
    static auto& names = *new std::map<void*, std::string>;   // never destroyed, the flush runs at the exit too
    unsigned char buf[sizeof(SYMBOL_INFO) + 256] = {0};
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    for (unsigned i = 0; i < g_grRingN; ++i) {
        std::fprintf(f, "%u %d %X", i, g_grRing[i].src, g_grRing[i].value);
        for (void* a : g_grRing[i].fr) {
            auto it = names.find(a);
            if (it == names.end()) {
                DWORD64 disp = 0;
                char s[300] = "?";
                if (a && SymFromAddr(proc, (DWORD64)a, &disp, sym)) std::snprintf(s, sizeof s, "%s+0x%llx", sym->Name, (unsigned long long)disp);
                it = names.emplace(a, s).first;
            }
            std::fprintf(f, " %s", it->second.c_str());
        }
        std::fprintf(f, "\n");
    }
    std::fclose(f);
    MoveFileExA(tmp.c_str(), g_grRingPath, MOVEFILE_REPLACE_EXISTING);
}

extern "C" void PortDebug_Symbolize(const char* tag, void* addr)
{
    static bool inited = false;
    HANDLE proc = GetCurrentProcess();
    if (!inited) { SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME); SymInitialize(proc, nullptr, TRUE); inited = true; }
    unsigned char buf[sizeof(SYMBOL_INFO) + 256] = {0};
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    DWORD64 disp = 0;
    IMAGEHLP_LINE64 line = {}; line.SizeOfStruct = sizeof(line);
    DWORD ld = 0;
    if (SymFromAddr(proc, (DWORD64)addr, &disp, sym)) {
        if (SymGetLineFromAddr64(proc, (DWORD64)addr, &ld, &line))
            std::fprintf(stderr, "SYMBOL %s = %s+0x%llx  (%s:%lu)\n", tag, sym->Name,
                         (unsigned long long)disp, line.FileName, line.LineNumber);
        else
            std::fprintf(stderr, "SYMBOL %s = %s+0x%llx\n", tag, sym->Name, (unsigned long long)disp);
    } else {
        std::fprintf(stderr, "SYMBOL %s = %p (nezname)\n", tag, addr);
    }
    std::fflush(stderr);
}

#include "game/orion_common.h"
#include "port/port_dos.h"
#include "port/port_vga.h"
#include "port/port_sound.h"
#include "port/port_mouse.h"
#include "port/port_memory.h"
#include "port/port_rec.h"

#ifdef __MSVC_RUNTIME_CHECKS
#include <rtcapi.h>
#include <cstdarg>
#include <set>
#include <string>
// TOOL: a build with the env CL=/RTCu (uninitialized locals) or CL=/RTCs (overrun locals, 0xCC fill) in its own
// OutDir/IntDir (tools/compare/port_gameplay.ps1 -Exe) logs each RTC failure once per call site with a backtrace
// to stderr instead of the blocking dialog. Normal builds do not compile this.
static int __cdecl RtcLog(int type, const wchar_t* file, int line, const wchar_t* module, const wchar_t* fmt, ...)
{
    (void)type; (void)file; (void)line; (void)module;
    static std::set<std::wstring> s_seen;
    wchar_t msg[512];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(msg, 512, _TRUNCATE, fmt, ap);
    va_end(ap);
    void* fr[8] = {};
    const USHORT n = CaptureStackBackTrace(1, 8, fr, nullptr);
    wchar_t key[800];
    _snwprintf_s(key, 800, _TRUNCATE, L"%s %p %p %p %p", msg, n > 1 ? fr[1] : 0, n > 2 ? fr[2] : 0, n > 3 ? fr[3] : 0, n > 4 ? fr[4] : 0);
    if (s_seen.insert(key).second) {
        char tag[300];
        std::snprintf(tag, sizeof tag, "RTC %ls", msg + (wcslen(msg) > 40 ? 40 : 0));
        PortDebug_Backtrace(tag, 6);
    }
    return 0;
}
#endif

#ifdef _DEBUG
#include <crtdbg.h>
// TOOL: a CRT debug report (heap corruption, assert) goes to stderr with a backtrace instead of a dialog
static int CrtReportLog(int type, char* msg, int* ret)
{
    PortDebug_CrashLog("CRT REPORT %d: %s", type, msg ? msg : "");
    PortDebug_Backtrace("crt.report", 24);
    if (ret) *ret = 0;
    return TRUE;
}
#endif

// TOOL: REORION2_HEAPCHECK=1 - CRT heap check at a named point (logged only when it fails)
extern "C" void PortDebug_HeapCheck(const char* where)
{
#ifdef _DEBUG
    static const bool on = [] { const char* e = std::getenv("REORION2_HEAPCHECK"); return e && *e == '1'; }();
    if (on && !_CrtCheckMemory())
        PortDebug_CrashLog("HEAPCHECK FAILED at %s", where);
#else
    (void)where;
#endif
}
#ifdef _DEBUG
static void HeapCheckAtExit() { PortDebug_HeapCheck("atexit"); }
#endif

int main(int argc, char* argv[])
{
#ifdef _DEBUG
    _CrtSetReportHook2(_CRT_RPTHOOK_INSTALL, CrtReportLog);
    std::atexit(HeapCheckAtExit);
#endif
#ifdef __MSVC_RUNTIME_CHECKS
    _RTC_SetErrorFuncW(RtcLog);
#endif
    AddVectoredExceptionHandler(1, DebugVectoredHandler);
    // wave 183: record / replay first - a replay sets the recorded env
    PortRec_Init();
    // TOOL (wave 184): REORION2_RNG_LOG_ALL=1 logs the RNG from boot, not from the first turn
    if (const char* a = std::getenv("REORION2_RNG_LOG_ALL")) if (*a == '1') g_rngLogArmed = 1;
    // PORT (vlna 95): ZMERENO jednorazovou sondou (uz odstranena):
    //   zasobnik = 0x00000000004FFBF0, kod = 0x0000000000753014
    // Obe adresy jsou hluboko pod 2 GB (ImageBase 0x400000 + ASLR jen v ramci
    // nizkych 4 GB, HIGH_ENTROPY_VA je vypnute), takze `(int)&lokalka` ani
    // `(int)funkce` v dekompilatu nic neorezavaji. To je duvod, proc port
    // vubec bezi - a zaroven proc chyby typu "int misto ukazatele" boli az
    // ve VARARGS (viz vlna 93), kde jde o sirku slotu, ne o velikost adresy.
    // Evidence alokaci zapnout uplne prvni, aby zachytila i pripadne
    // alokace, ktere si udelaji Init() funkce port vrstvy nize.
    Port::Memory::Init();

    // Terminal/video emulace se musi zapnout uplne prvni - stejne jako driv
    // BIOS pripravil textovy/VGA rezim jeste pred spustenim programu.
    Port::Dos::InitTerminalEmulation();
    Port::Vga::Init();
    Port::Sound::Init();
    Port::Mouse::Init();
    StartWatchdog();

    // vlna 112: nativni strana srovnavaciho harnessu (genCompare/).
    // Aktivuje se jen kdyz je nastaveno REORION2_CTL / DOSBOX_CTL_FILE.
    PortCtl_Init();

    // Predavame puvodni parametry programu i tehdy, kdyz uzivatel nezadal
    // zadny argument (argc je v takovem pripade 1 a argv obsahuje cestu EXE).
    // Treti parametr dekompilovaneho vstupu (a3) neni ve standardnim main
    // dostupny. It only reaches the network path of ServiceAudioTick_FE8BE (a4): nullptr.
    InitDataSegment();
    // TOOL (wave 184): REORION2_HWWATCH=<C address hex>[:len] - hardware write watch on a
    // data segment variable (C address = dseg offset + 0x178000), writer backtraces to stderr
    for (const char* w = std::getenv("REORION2_HWWATCH"); w && *w; ) {   // up to 4, comma separated
        char* end = nullptr;
        unsigned long c = std::strtoul(w, &end, 16);
        int len = 1;
        if (end && *end == ':') len = (int)std::strtol(end + 1, &end, 10);
        if (c >= 0x178000) {
            PortDebug_WatchEnable(1);
            PortDebug_WatchWrite(dseg + (c - 0x178000), len);
        }
        if (!end || *end != ',') break;
        w = end + 1;
    }
    if (std::getenv("REORION2_150"))
        Start150(argc, argv);
    GameMain_10057(argc, argv, nullptr);

    // GameMain_10057 je (interne kdyz nekonci hru, zavola exit()
    // pres RunGameAndExit_113D47 -> atexit(...)), takze se sem beh nikdy
    // nevrati. Return tu je jen kvuli tvaru signatury main().
    Port::Sound::Shutdown();
    Port::Vga::Shutdown();
    Port::Memory::Shutdown();
    return 0;
}
