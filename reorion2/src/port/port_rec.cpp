// port_rec.cpp - deterministic game record / replay (wave 183).
//
// REORION2_RECORD=<file.r2rec | auto>   records a whole session into ONE file
// REORION2_REPLAY=<file.r2rec>          replays it bit-exact, then goes live
//   REORION2_REPLAY_EXTRACT=1           first writes the start files to cwd
//   REORION2_REPLAY_FAST=1              no real-time waits while replaying
//
// Idea: the game code is deterministic, only the values it reads from the
// outside world are not. Every such read goes through PortRec_Value(src,
// live): the recorder stores the value (only when it changes) indexed by the
// GLOBAL call counter G; the replayer returns the stored value at the same G.
// The game then executes the same code, the RNG (LCG randomSeed_1B9E34) follows
// the same sequence and the saves come out byte-identical. Sources:
//   mouse (ComputeVirtualMouse), key (PortInput_PollKeyPress), BIOS tick,
//   AIL ms counter, frame-wait clock (PortVga_WaitSliced), audio queue depth
//   (drives the game mixer and the video waits), file date/time.
//
// File: "R2REC\x01\0\0" + chunks { char tag[4]; u32 len; payload }
//   META  text "key=value\n" (build, env REORION2_* at record start)
//   FILE  u16 name_len, name, data         start files (MOX.SET, SAVE*.GAM)
//   EVTS  record stream (continues across chunks):
//           u8 type, varint dG, payload
//           type < 0x40  value of source `type`, payload zigzag(v - last)
//           0x40 CHECK   payload varint RNG seed (taken inside the call)
//           0x41 MARK    no payload ("the recorder reached G")
//           0x42 PRESS   varint ms, varint mouse, varint CRC32 x regions, varint RNG,
//                        varint waiting game function, varint its caller (IDA)
//           0x43 RELEASE varint ms, varint mouse
//           0x44 SYNC    varint ms (first entry of the main menu MainMenuScreen_816F2)
//           0x45 KEYMS   varint ms, varint key code
//         (0x42..0x45 carry real time + structure state for the DOSBox
//          comparison, tools/compare/r2rec.py)
//   SAVE  u64 G, u16 name_len, name, data  every save the game wrote
// A replay compares the RNG at each CHECK and every save it writes with the
// recorded one; results go to reorion2_replay.log.
#include <SDL3/SDL.h>

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <dbghelp.h>
#ifdef _DEBUG
#include <crtdbg.h>
#endif
#pragma comment(lib, "dbghelp.lib")
#endif

#include "../game/orion_structs.h"
extern "C" uint8_t dseg[];
extern "C" type_player *players_197F98; extern "C" type_star *stars_19306C;
extern "C" type_colony *colonies_192B18; extern "C" type_ship *ships_197F9C;   // wave 184: .game dumps
extern "C" type_planet *planets_1930D4;
extern "C" type_combat_unit *combatUnits_192864; extern "C" type_combat_missile *combatMissiles_192B14;
extern "C" void PortRec_GameRegions(const uint8_t* ptr[10], uint32_t size[10]);
extern "C" void PortDebug_Backtrace(const char* tag, int frames);
extern "C" void PortDebug_CrashLog(const char* fmt, ...);
extern "C" void PortDebug_GrTrace(int src, unsigned value);   // wave 184 (reorion2.cpp)

namespace {

enum { kSrcCount = 16 };
int g_pressNow = 0;   // wave 183: presses replayed so far (REORION2_REPLAY_FRAMES)
const char* const kSrcName[kSrcCount] = { "mouse", "key", "tick", "ms", "wait", "audioq", "ftime", "time", "clock" };

int      g_mode = 0;          // 0 off, 1 record, 2 replay
FILE*    g_out = nullptr;     // record
std::vector<uint8_t> g_buf;   // record: pending EVTS payload
uint64_t g_G = 0;             // global call counter
uint64_t g_lastEvG = 0;       // G of the last written/read record
uint32_t g_last[kSrcCount];   // last value per source (delta base)
bool g_recClock = false;      // the replayed record has source clock (older ones do not)
uint64_t g_lastFlushMs = 0;
unsigned long g_thread = 0;

// replay
std::vector<uint8_t> g_ev;    // all EVTS payloads concatenated
size_t   g_pos = 0;
uint64_t g_nextG = UINT64_MAX; // G of the next record (UINT64_MAX = none)
int      g_nextType = -1;
uint64_t g_endG = 0;           // last G mentioned in the record
bool     g_fast = false;
struct SaveRec { uint64_t G; std::string name; std::vector<uint8_t> data; };
std::vector<SaveRec> g_saves;  // replay: recorded saves, in order
size_t   g_saveIdx = 0;        // record + replay: saves seen so far
int      g_checks = 0, g_checkFails = 0;
std::vector<std::string> g_metaEnv;   // replay: REORION2_* names set in the record

uint32_t Rng() { return *reinterpret_cast<uint32_t*>(dseg + 0x41E34); }   // randomSeed_1B9E34

// Main game structures (= what the save holds, MainGameLoop_1049B writer). C address,
// pointer or not, size. The same table is in my DOSBox (engine.cpp STATE),
// DOSBox address = C + 0x216000, dseg offset = C - 0x178000.
struct Region { const char* name; uint32_t c; bool ptr; uint32_t size; };
const Region kRegions[] = {
    { "colonies", 0x192B18, true,  361 * 250 },
    { "planets",  0x1930D4, true,  17 * 360 },
    { "stars",    0x19306C, true,  113 * 72 },
    { "leaders",  0x1930DC, true,  59 * 67 },
    { "players",  0x197F98, true,  3753 * 8 },
    { "ships",    0x197F9C, true,  129 * 500 },
    { "events",   0x1AB14C, false, 950 },
    { "1AA414",   0x1AA414, false, 18 * 100 },
    { "19ABA4",   0x19ABA4, false, 9 * 36 },
    { "counts",   0x199994, false, 0x10 },   // 199994..1999A3: ship/player/star/colony/planet counts
};
enum { kRegionCount = sizeof(kRegions) / sizeof(kRegions[0]) };

uint32_t Crc32(const uint8_t* p, uint32_t n)
{
    static uint32_t t[256];
    if (!t[1])
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            t[i] = c;
        }
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = t[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return ~c;
}

// Where the game waits for this input: the innermost two game functions on the
// stack (IDA start addresses from the symbol names sub_XXXXX / Name_XXXXX).
// My DOSBox presses a step only when it sees the same function called from the
// same caller - the game is back in the same input loop (not in an animation).
void GameFrames(uint32_t& inner, uint32_t& outer)
{
    inner = outer = 0;
#ifdef _WIN32
    static bool inited = false;
    HANDLE proc = GetCurrentProcess();
    if (!inited) { SymSetOptions(SYMOPT_UNDNAME); SymInitialize(proc, nullptr, TRUE); inited = true; }
    void* st[48] = {0};
    const USHORT got = CaptureStackBackTrace(1, 48, st, nullptr);
    unsigned char buf[sizeof(SYMBOL_INFO) + 256] = {0};
    SYMBOL_INFO* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    for (USHORT i = 0; i < got && !outer; ++i) {
        std::memset(buf, 0, sizeof buf);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 255;
        DWORD64 disp = 0;
        if (!SymFromAddr(proc, (DWORD64)st[i], &disp, sym)) continue;
        const char* us = std::strrchr(sym->Name, '_');
        if (!us || std::strlen(us + 1) < 4) continue;
        char* end = nullptr;
        const unsigned long a = std::strtoul(us + 1, &end, 16);
        if (!end || *end || a < 0x10000 || a >= 0x200000) continue;
        if (!inner) inner = (uint32_t)a;
        else if ((uint32_t)a != inner) outer = (uint32_t)a;
    }
#endif
}

void StateHashes(uint32_t out[kRegionCount])
{
    // the pointers are separate C globals in the port (orion_data.c), so the
    // table lives in the game code (orion_part_19.c)
    const uint8_t* p[kRegionCount];
    uint32_t n[kRegionCount];
    PortRec_GameRegions(p, n);
    for (int i = 0; i < kRegionCount; ++i)
        out[i] = p[i] ? Crc32(p[i], n[i]) : 0;
}

void Log(const char* fmt, ...)
{
    static FILE* f = nullptr;
    if (!f) f = std::fopen("reorion2_replay.log", g_mode == 2 ? "w" : "a");
    char line[1024];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    SDL_Log("PortRec: %s", line);
    if (f) { std::fprintf(f, "%s\n", line); std::fflush(f); }
}

unsigned long ThreadId()
{
#ifdef _WIN32
    return (unsigned long)GetCurrentThreadId();
#else
    return 0;
#endif
}

void PutVar(std::vector<uint8_t>& b, uint64_t v)
{
    while (v >= 0x80) { b.push_back((uint8_t)(v | 0x80)); v >>= 7; }
    b.push_back((uint8_t)v);
}

bool GetVar(uint64_t& v)
{
    v = 0;
    for (int sh = 0; g_pos < g_ev.size() && sh < 64; sh += 7) {
        const uint8_t c = g_ev[g_pos++];
        v |= (uint64_t)(c & 0x7F) << sh;
        if (!(c & 0x80)) return true;
    }
    return false;
}

void WriteChunk(const char tag[4], const void* p, uint32_t n)
{
    if (!g_out) return;
    std::fwrite(tag, 1, 4, g_out);
    std::fwrite(&n, 4, 1, g_out);
    if (n) std::fwrite(p, 1, n, g_out);
    std::fflush(g_out);
}

void FlushEvents()
{
    if (g_mode != 1 || !g_out) return;
    g_buf.push_back(0x41);                 // MARK: reached G
    PutVar(g_buf, g_G - g_lastEvG);
    g_lastEvG = g_G;
    WriteChunk("EVTS", g_buf.data(), (uint32_t)g_buf.size());
    g_buf.clear();
    g_lastFlushMs = SDL_GetTicks();
}

void Emit(int type, uint64_t payload, bool hasPayload)
{
    g_buf.push_back((uint8_t)type);
    PutVar(g_buf, g_G - g_lastEvG);
    g_lastEvG = g_G;
    if (hasPayload) PutVar(g_buf, payload);
    if (g_buf.size() > 65536) FlushEvents();
}

std::vector<uint8_t> ReadFile(const std::string& path)
{
    std::vector<uint8_t> d;
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return d;
    std::fseek(f, 0, SEEK_END);
    long n = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (n > 0) { d.resize((size_t)n); d.resize(std::fread(d.data(), 1, (size_t)n, f)); }
    std::fclose(f);
    return d;
}

std::string Upper(std::string s) { for (auto& c : s) c = (char)toupper((unsigned char)c); return s; }

bool IsGameFile(const std::string& name)
{
    const std::string u = Upper(name);
    return u == "MOX.SET" || (u.rfind("SAVE", 0) == 0 && u.size() > 8 && u.substr(u.size() - 4) == ".GAM");
}

// replay: read the next record header (type + G)
void NextRecord()
{
    g_nextG = UINT64_MAX;
    g_nextType = -1;
    if (g_pos >= g_ev.size()) return;
    const int type = g_ev[g_pos++];
    uint64_t dg = 0;
    if (!GetVar(dg)) return;
    g_nextType = type;
    g_nextG = g_lastEvG + dg;
    g_lastEvG = g_nextG;
}

int PayloadVars(int type)
{
    if (type < kSrcCount || type == 0x40 || type == 0x44) return 1;
    if (type == 0x42) return 2 + kRegionCount + 1 + 2;
    if (type == 0x43 || type == 0x45) return 2;
    return 0;
}

void EndReplay(const char* why)
{
    Log("REPLAY END (%s) at G=%llu, record end G=%llu, checks %d ok / %d failed - input is live now",
        why, (unsigned long long)g_G, (unsigned long long)g_endG, g_checks - g_checkFails, g_checkFails);
    g_mode = 0;
}

bool LoadReplay(const char* path)
{
    std::vector<uint8_t> d = ReadFile(path);
    if (d.size() < 8 || std::memcmp(d.data(), "R2REC\x01", 6) != 0) {
        Log("REPLAY: %s is not a record", path);
        return false;
    }
    const bool extract = SDL_getenv("REORION2_REPLAY_EXTRACT") && *SDL_getenv("REORION2_REPLAY_EXTRACT") == '1';
    size_t p = 8;
    int files = 0;
    while (p + 8 <= d.size()) {
        char tag[5] = {0};
        std::memcpy(tag, &d[p], 4);
        uint32_t n = 0;
        std::memcpy(&n, &d[p + 4], 4);
        p += 8;
        if (p + n > d.size()) { Log("REPLAY: truncated chunk %s (crash while recording?)", tag); break; }
        const uint8_t* c = &d[p];
        if (!std::strcmp(tag, "EVTS")) {
            g_ev.insert(g_ev.end(), c, c + n);
        } else if (!std::strcmp(tag, "META")) {
            // env of the recording (SKIPINTRO etc.) - the game must take the same paths
            std::string meta((const char*)c, n);
            size_t a = 0;
            while (a < meta.size()) {
                size_t e = meta.find('\n', a);
                if (e == std::string::npos) e = meta.size();
                const std::string ln = meta.substr(a, e - a);
                a = e + 1;
                if (ln == "clock=1") g_recClock = true;
                const size_t eq = ln.find('=');
                if (ln.rfind("env.", 0) != 0 || eq == std::string::npos) continue;
                const std::string k = ln.substr(4, eq - 4), v = ln.substr(eq + 1);
                // scripted input is in the record already
                if (k.rfind("REORION2_CLICK", 0) == 0 || k.rfind("REORION2_SENDKEY", 0) == 0 ||
                    k.rfind("REORION2_FAKE_", 0) == 0) continue;
                g_metaEnv.push_back(k);
                // wave 183: the recorded env WINS - a different REORION2_VIDEO_AUDIO
                // took the intro through other clocks (desync at G=4520)
                const char* cur = SDL_getenv(k.c_str());
                if (cur && v == cur) continue;
#ifdef _WIN32
                _putenv_s(k.c_str(), v.c_str());
#else
                setenv(k.c_str(), v.c_str(), 1);
#endif
                SDL_setenv_unsafe(k.c_str(), v.c_str(), 1);
                Log("REPLAY: env %s=%s (from the record)", k.c_str(), v.c_str());
            }
        } else if (!std::strcmp(tag, "FILE") && n >= 2) {
            uint16_t nl = 0;
            std::memcpy(&nl, c, 2);
            const std::string name((const char*)c + 2, nl);
            if (extract) {
                FILE* f = std::fopen(name.c_str(), "wb");
                if (f) { std::fwrite(c + 2 + nl, 1, n - 2 - nl, f); std::fclose(f); ++files; }
            }
        } else if (!std::strcmp(tag, "SAVE") && n >= 10) {
            SaveRec s;
            std::memcpy(&s.G, c, 8);
            uint16_t nl = 0;
            std::memcpy(&nl, c + 8, 2);
            s.name.assign((const char*)c + 10, nl);
            s.data.assign(c + 10 + nl, c + n);
            g_saves.push_back(std::move(s));
        }
        p += n;
    }
    // game switches that were NOT set while recording must not be set now
    // (tool / debug variables stay: they do not change what the game does)
    {
        static const char* const tools[] = { "REORION2_REPLAY", "REORION2_RECORD", "REORION2_DUMP",
            "REORION2_BLIT_DUMP", "REORION2_RNG_LOG", "REORION2_INPUT_LOG", "REORION2_PROBE",
            "REORION2_TRACE", "REORION2_MOUSE_TRACE", "REORION2_PRESENT_TRACE", "REORION2_AUDIO_TRACE",
            "REORION2_AUDIO_STATS", "REORION2_CTL", "REORION2_CLICK", "REORION2_SENDKEY", "REORION2_FAKE_",
            "REORION2_IGNORE_REAL_INPUT" };
        std::vector<std::string> drop;
#ifdef _WIN32
        for (char** e = _environ; e && *e; ++e) {
#else
        extern char** environ;
        for (char** e = environ; e && *e; ++e) {
#endif
            const std::string s = *e;
            const size_t eq = s.find('=');
            if (s.rfind("REORION2_", 0) != 0 || eq == std::string::npos) continue;
            const std::string k = s.substr(0, eq);
            bool keep = false;
            for (const char* t : tools) if (k.rfind(t, 0) == 0) keep = true;
            for (const std::string& m : g_metaEnv) if (m == k) keep = true;
            if (!keep) drop.push_back(k);
        }
        for (const std::string& k : drop) {
#ifdef _WIN32
            _putenv_s(k.c_str(), "");
#else
            unsetenv(k.c_str());
#endif
            SDL_unsetenv_unsafe(k.c_str());
            Log("REPLAY: env %s removed (not set in the record)", k.c_str());
        }
    }
    // last G mentioned = end of the recording
    {
        size_t save = g_pos; uint64_t lg = g_lastEvG;
        while (true) {
            NextRecord();
            if (g_nextType < 0) break;
            g_endG = g_nextG;
            for (int k = PayloadVars(g_nextType); k > 0; --k) { uint64_t v; GetVar(v); }
        }
        g_pos = save; g_lastEvG = lg;
    }
    NextRecord();
    Log("REPLAY %s: %zu B of events, end G=%llu, %zu saves%s", path, g_ev.size(),
        (unsigned long long)g_endG, g_saves.size(), extract ? "" : " (start files NOT extracted)");
    if (extract) Log("REPLAY: %d start files written to the current directory", files);
    return true;
}

bool StartRecord(const char* spec)
{
    std::string path = spec;
    if (path == "auto" || path == "1") {
        char nm[64];
        std::time_t t = std::time(nullptr);
        std::tm tmv{};
#ifdef _WIN32
        localtime_s(&tmv, &t);
#else
        localtime_r(&t, &tmv);
#endif
        std::strftime(nm, sizeof nm, "record_%Y%m%d_%H%M%S.r2rec", &tmv);
        path = nm;
    }
    g_out = std::fopen(path.c_str(), "wb");
    if (!g_out) { Log("RECORD: cannot create %s", path.c_str()); return false; }
    std::fwrite("R2REC\x01\0\0", 1, 8, g_out);
    std::string meta = "build=" __DATE__ " " __TIME__ "\nclock=1\n";
    {
        std::time_t t = std::time(nullptr);
        meta += "started=" + std::to_string((long long)t) + "\n";
    }
#ifdef _WIN32
    for (char** e = _environ; e && *e; ++e) {
#else
    extern char** environ;
    for (char** e = environ; e && *e; ++e) {
#endif
        const std::string s = *e;
        if (s.rfind("REORION2_", 0) != 0) continue;
        static const char* const skip[] = { "REORION2_RECORD", "REORION2_REPLAY", "REORION2_DUMP",
            "REORION2_BLIT_DUMP", "REORION2_RNG_LOG", "REORION2_INPUT_LOG", "REORION2_PROBE" };
        bool bad = false;
        for (const char* k : skip) if (s.rfind(k, 0) == 0) bad = true;
        if (!bad) meta += "env." + s + "\n";
    }
    WriteChunk("META", meta.data(), (uint32_t)meta.size());
    int files = 0;
    std::error_code ec;
    for (const auto& de : std::filesystem::directory_iterator(".", ec)) {
        const std::string name = de.path().filename().string();
        if (!de.is_regular_file() || !IsGameFile(name)) continue;
        const std::vector<uint8_t> d = ReadFile(name);
        std::vector<uint8_t> c(2 + name.size());
        const uint16_t nl = (uint16_t)name.size();
        std::memcpy(c.data(), &nl, 2);
        std::memcpy(c.data() + 2, name.data(), name.size());
        c.insert(c.end(), d.begin(), d.end());
        WriteChunk("FILE", c.data(), (uint32_t)c.size());
        ++files;
    }
    Log("RECORD %s: %d start files", path.c_str(), files);
    return true;
}

} // namespace

extern "C" {

void PortRec_Init(void)
{
    g_thread = ThreadId();
    std::memset(g_last, 0, sizeof g_last);
    if (const char* r = SDL_getenv("REORION2_REPLAY"); r && *r) {
        if (LoadReplay(r)) {
            g_mode = 2;
            g_fast = SDL_getenv("REORION2_REPLAY_FAST") && *SDL_getenv("REORION2_REPLAY_FAST") == '1';
        }
        return;
    }
    if (const char* r = SDL_getenv("REORION2_RECORD"); r && *r) {
        if (StartRecord(r)) {
            g_mode = 1;
            std::atexit([] { FlushEvents(); });
        }
    }
}

void PortVga_DumpShown(const char* path);   // port_vga.cpp: the frame on screen
void PortVga_PresentScreen(void);

// ---- REORION2_CHAIN: steps recorded in the original (my DOSBox RECORDINPUT) ----
// REORION2_CHAIN=<file of SENDCLICK seq=1 lines>. Each step waits its gap
// (at most 2.5 s), then presses once the 10 structures equal the original's at
// that press and stay still for 300 ms; a step that does not match within 3 s
// of stillness is pressed anyway and logged as DIFF (the test result).
// x/y: game pixels; vx/vy (driver coordinates) when the record has them; old
// records rounded the game x up - the original most likely saw x - 1.
// REORION2_CHAIN_EXIT=1: after the last step wait for the autosave (SAVE10.GAM
// changes) and quit. Log: chain_log.txt in the current directory.
namespace {
struct ChainStep {
    std::string label;
    double gap = 0, hold = 100;
    int gx = 0, gy = 0, rgx = -1, rgy = -1;
    bool has_state = false;
    uint32_t state[kRegionCount] = {0};
    std::vector<int> path;   // gx, gy, ms
    bool has_rng = false;
    uint32_t rng = 0;        // RNG (randomSeed_1B9E34) of the original at the press
};
std::vector<ChainStep> g_chain;
const char* ChainFramesDir() {   // REORION2_CHAIN_FRAMES=<dir>: <label>_a.raw before a press, _b 300 ms after release
    static int s = -1;
    if (s < 0) { const char* e = SDL_getenv("REORION2_CHAIN_FRAMES"); s = (e && *e) ? 1 : 0; }
    return s ? SDL_getenv("REORION2_CHAIN_FRAMES") : nullptr;
}
size_t g_chainIdx = 0;
double g_frameDue = -1;
std::string g_frameLabel;
int g_chainInit = 0;
FILE* g_chainLog = nullptr;

void ChainLog(const char* fmt, ...)
{
    if (!g_chainLog) g_chainLog = std::fopen("chain_log.txt", "a");
    va_list ap;
    va_start(ap, fmt);
    if (g_chainLog) { std::vfprintf(g_chainLog, fmt, ap); std::fputc('\n', g_chainLog); std::fflush(g_chainLog); }
    va_end(ap);
}

int GameX(double v, bool raw) { return raw ? ((int)v) >> 1 : (int)v - 1; }

void ChainLoad(const char* path)
{
    FILE* f = std::fopen(path, "rt");
    if (!f) return;
    char line[8192];
    while (std::fgets(line, sizeof line, f)) {
        if (std::strncmp(line, "SENDCLICK", 9) != 0) continue;
        ChainStep s;
        bool raw = false, rraw = false, haveR = false;
        double vx = 0, vy = 0, rvx = -1, rvy = -1;
        int x = 0, y = 0, rx = -1, ry = -1;
        std::string pathTxt, vpathTxt;
        for (char* tok = std::strtok(line, " \t\r\n"); tok; tok = std::strtok(nullptr, " \t\r\n")) {
            char* eq = std::strchr(tok, '=');
            if (!eq) continue;
            *eq = 0;
            const std::string k = tok, v = eq + 1;
            if (k == "gapms") s.gap = std::atof(v.c_str());
            else if (k == "holdms") s.hold = std::atof(v.c_str());
            else if (k == "x") x = std::atoi(v.c_str());
            else if (k == "y") y = std::atoi(v.c_str());
            else if (k == "rx") { rx = std::atoi(v.c_str()); haveR = true; }
            else if (k == "ry") ry = std::atoi(v.c_str());
            else if (k == "vx") { vx = std::atof(v.c_str()); raw = true; }
            else if (k == "vy") vy = std::atof(v.c_str());
            else if (k == "rvx") { rvx = std::atof(v.c_str()); rraw = true; }
            else if (k == "rvy") rvy = std::atof(v.c_str());
            else if (k == "path") pathTxt = v;
            else if (k == "vpath") vpathTxt = v;
            else if (k == "label") s.label = v;
            else if (k == "rng") { s.rng = (uint32_t)std::strtoul(v.c_str(), nullptr, 16); s.has_rng = true; }
            else if (k == "state") {
                int n = 0;
                for (const char* p = v.c_str(); n < kRegionCount && *p; ++n) {
                    s.state[n] = (uint32_t)std::strtoul(p, nullptr, 16);
                    p = std::strchr(p, ',');
                    if (!p) { ++n; break; }
                    ++p;
                }
                s.has_state = (n == kRegionCount);
            }
        }
        s.gx = raw ? GameX(vx, true) : GameX(x, false);
        s.gy = raw ? (int)vy : y;
        if (rraw) { s.rgx = GameX(rvx, true); s.rgy = (int)rvy; }
        else if (haveR) { s.rgx = GameX(rx, false); s.rgy = ry; }
        const std::string& pt = raw ? vpathTxt : pathTxt;
        for (size_t a = 0; a < pt.size();) {
            size_t e = pt.find('/', a);
            if (e == std::string::npos) e = pt.size();
            double px = 0, py = 0, pm = 0;
            if (std::sscanf(pt.substr(a, e - a).c_str(), "%lf:%lf:%lf", &px, &py, &pm) == 3) {
                s.path.push_back(GameX(px, raw)); s.path.push_back((int)py); s.path.push_back((int)pm);
            }
            a = e + 1;
        }
        g_chain.push_back(s);
    }
    std::fclose(f);
}
}  // namespace

// returns 1 when the chain drives the mouse (gx, gy game pixels, buttons)
int PortChain_Mouse(int* gx, int* gy, int* buttons)
{
    if (!g_chainInit) {
        g_chainInit = 1;
        if (const char* p = SDL_getenv("REORION2_CHAIN"); p && *p) {
            ChainLoad(p);
            ChainLog("CHAIN %s: %zu steps", p, g_chain.size());
            g_chainInit = g_chain.empty() ? 1 : 2;
        }
    }
    if (g_chainInit != 2) return 0;
    static int phase = 0;            // 0 start, 1 wait, 2 down, 3 done
    static double t0 = 0, pressT = 0, still = 0, matchSince = -1;
    static uint32_t lastSig = 0;
    static int curX = 0, curY = 0;
    static size_t pathI = 0;
    static uint64_t saveSig = 0;
    const double now = (double)SDL_GetTicks();
    if (const char* sd = SDL_getenv("REORION2_CHAIN_SAVES"); sd && *sd) {   // archive every autosave
        static double nextPoll = 0, changedAt = -1;
        static uint64_t lastSig = 0;
        static bool baseSet = false;
        static int saveNo = 0;
        if (now >= nextPoll) {
            nextPoll = now + 250.0;
            std::error_code ec;
            const auto ft = std::filesystem::last_write_time("SAVE10.GAM", ec);
            const uint64_t sig = ec ? 0 : (uint64_t)ft.time_since_epoch().count();
            if (!baseSet) { baseSet = true; lastSig = sig; }
            else if (sig != lastSig) { lastSig = sig; changedAt = now; }
            else if (changedAt >= 0 && now - changedAt >= 1000.0) {
                changedAt = -1;
                char nm[600];
                std::snprintf(nm, sizeof nm, "%s/save%03d.GAM", sd, ++saveNo);
                std::filesystem::copy_file("SAVE10.GAM", nm, std::filesystem::copy_options::overwrite_existing, ec);
                ChainLog("SAVE %d after=%zu", saveNo, g_chainIdx);
            }
        }
    }
    if (g_frameDue >= 0 && now >= g_frameDue) {
        g_frameDue = -1;
        char nm[600];
        std::snprintf(nm, sizeof nm, "%s/%s_b.raw", ChainFramesDir(), g_frameLabel.c_str());
        PortVga_DumpShown(nm);
    }
    if (phase == 3) {                // done: wait for the autosave, then quit
        static double doneT = now;
        std::error_code ec;
        const auto t = std::filesystem::last_write_time("SAVE10.GAM", ec);
        const uint64_t sig = ec ? 0 : (uint64_t)t.time_since_epoch().count();
        if (SDL_getenv("REORION2_CHAIN_EXIT") && (sig != saveSig || now - doneT > 120000.0)) {
            static double seenT = -1;
            if (seenT < 0) seenT = now;
            if (now - seenT > 1500.0) {
                ChainLog("EXIT autosave %s", sig != saveSig ? "written" : "NOT written (timeout)");
                std::_Exit(0);
            }
        }
        *gx = curX; *gy = curY; *buttons = 0;
        return 1;
    }
    const ChainStep& s = g_chain[g_chainIdx];
    if (phase == 0) {
        phase = 1; t0 = now; still = now; matchSince = -1; lastSig = 0;
        if (g_chainIdx == 0) {
            std::error_code ec;
            const auto t = std::filesystem::last_write_time("SAVE10.GAM", ec);
            saveSig = ec ? 0 : (uint64_t)t.time_since_epoch().count();
        }
    }
    if (phase == 1) {
        uint32_t h[kRegionCount];
        StateHashes(h);
        uint32_t sig = 0;   // structures only - animations move the RNG every frame
        for (int i = 0; i < kRegionCount; ++i) sig = sig * 31u + h[i];
        if (sig != lastSig) { lastSig = sig; still = now; }
        bool ok = true;
        std::string bad;
        if (s.has_state)
            for (int i = 0; i < kRegionCount; ++i)
                if (h[i] != s.state[i]) { ok = false; bad += ' '; bad += kRegions[i].name; }
        const double gap = s.gap < 150.0 ? 150.0 : (s.gap > 2500.0 ? 2500.0 : s.gap);
        if (now - t0 < gap) { *gx = curX; *gy = curY; *buttons = 0; return 1; }
        // a press made while the original was still busy (fast clicks during a turn) has
        // the state from before; the game is already at the next step's state - press now
        bool late = false;
        if (!ok && g_chainIdx + 1 < g_chain.size() && g_chain[g_chainIdx + 1].has_state)
            late = std::memcmp(h, g_chain[g_chainIdx + 1].state, sizeof h) == 0;
        bool go = false;
        if (late) {
            ChainLog("LATE %s", s.label.c_str());
            go = true;
        } else if (ok) {
            if (matchSince < 0) matchSince = now;
            go = now - matchSince >= 300.0;
        } else {
            matchSince = -1;
            // the first step waits for the game to load (CONTINUE)
            const double limit = g_chainIdx == 0 ? 30000.0 : 3000.0;
            if (now - still >= limit || now - t0 > 60000.0) {
                ChainLog("DIFF %s: state differs in%s", s.label.c_str(), bad.c_str());
                go = true;
            }
        }
        if (!go) { *gx = curX; *gy = curY; *buttons = 0; return 1; }
        if (const char* d = ChainFramesDir()) {   // the frame on screen at the press
            char nm[600];
            std::snprintf(nm, sizeof nm, "%s/%s_a.raw", d, s.label.c_str());
            PortVga_DumpShown(nm);
        }
        if (s.has_rng && ok && Rng() != s.rng) {   // animations use the generator at their own pace
            ChainLog("RNG %s: %08X -> %08X", s.label.c_str(), Rng(), s.rng);
            *reinterpret_cast<uint32_t*>(dseg + 0x41E34) = s.rng;
        }
        if (const char* dl = SDL_getenv("REORION2_CHAIN_DUMP"); dl && *dl) {   // ,p23,p40,: dseg before the press
            const std::string list = std::string(",") + dl + ",";
            if (list.find("," + s.label + ",") != std::string::npos) {
                const std::string nm = "dseg_" + s.label + ".bin";
                if (FILE* df = std::fopen(nm.c_str(), "wb")) { std::fwrite(dseg, 1, 0x5DCD0, df); std::fclose(df); }
            }
        }
        if (ok) ChainLog("OK %s", s.label.c_str());
        curX = s.gx; curY = s.gy;
        pressT = now; pathI = 0; phase = 2;
    }
    if (phase == 2) {
        while (pathI + 2 < s.path.size() && now >= pressT + s.path[pathI + 2]) {
            curX = s.path[pathI]; curY = s.path[pathI + 1];
            pathI += 3;
        }
        const double hold = s.hold < 80.0 ? 80.0 : s.hold;
        if (now < pressT + hold) { *gx = curX; *gy = curY; *buttons = 1; return 1; }
        if (s.rgx >= 0) { curX = s.rgx; curY = s.rgy; }
        if (ChainFramesDir()) { g_frameDue = now + 300.0; g_frameLabel = s.label; }
        ++g_chainIdx;
        phase = (g_chainIdx >= g_chain.size()) ? 3 : 0;
        if (phase == 3) ChainLog("CHAIN done (%zu steps)", g_chain.size());
    }
    *gx = curX; *gy = curY; *buttons = 0;
    return 1;
}

int PortRec_Replaying(void) { return g_mode == 2; }
unsigned long long PortRec_G(void) { return g_G; }   // for probes
int PortRec_PressIndex(void) { return g_pressNow; }   // wave 183: presses replayed so far
int PortRec_FastReplay(void) { return g_mode == 2 && g_fast; }

uint32_t PortRec_Value(int src, uint32_t live)
{
    if (!g_mode) return live;
    if (ThreadId() != g_thread) {
        static bool warned = false;
        if (!warned) { warned = true; Log("WARNING: source %s read from another thread - not recorded", kSrcName[src]); }
        return live;
    }
    if (g_mode == 1) {
        const bool check = src <= 1 || (g_G & 8191) == 0;
        if (live != g_last[src]) {
            const uint32_t prev = g_last[src];
            const int32_t d = (int32_t)(live - prev);
            Emit(src, ((uint32_t)d << 1) ^ (uint32_t)(d >> 31), true);
            g_last[src] = live;
            if (check) Emit(0x40, Rng(), true);
            const uint64_t ms = SDL_GetTicks();
            if (src == 0 && !(prev >> 24) && (live >> 24)) {          // button pressed
                uint32_t h[kRegionCount];
                StateHashes(h);
                Emit(0x42, ms, true);
                PutVar(g_buf, live);
                for (int i = 0; i < kRegionCount; ++i) PutVar(g_buf, h[i]);
                PutVar(g_buf, Rng());
                uint32_t fin = 0, fout = 0;
                GameFrames(fin, fout);
                PutVar(g_buf, fin);
                PutVar(g_buf, fout);
            } else if (src == 0 && (prev >> 24) && !(live >> 24)) {   // all released
                Emit(0x43, ms, true);
                PutVar(g_buf, live);
            } else if (src == 1 && live) {
                Emit(0x45, ms, true);
                PutVar(g_buf, live);
            }
        } else if ((g_G & 8191) == 0) {
            Emit(0x40, Rng(), true);
        }
        ++g_G;
        return live;
    }
    // replay
    while (g_nextG == g_G) {
        const int t = g_nextType;
        if (t == 0x41) { NextRecord(); continue; }
        uint64_t pl = 0;
        GetVar(pl);
        if (t == 0x42) {                                   // state at a press
            static int s_press = 0;
            uint64_t mouse = 0, v = 0;
            GetVar(mouse);
            uint32_t h[kRegionCount];
            StateHashes(h);
            std::string bad;
            for (int i = 0; i < kRegionCount; ++i) {
                GetVar(v);
                if ((uint32_t)v != h[i]) { bad += ' '; bad += kRegions[i].name; }
            }
            GetVar(v);                                     // RNG
            GetVar(v);                                     // waiting function
            GetVar(v);                                     // its caller
            ++s_press;
            g_pressNow = s_press;
            // REORION2_REPLAY_TRACE_PRESS=N: call stack at press N (which game loop reads it)
            static int s_trace = -2;
            if (s_trace == -2) {
                const char* e = SDL_getenv("REORION2_REPLAY_TRACE_PRESS");
                s_trace = e ? std::atoi(e) : -1;
            }
            // REORION2_REPLAY_DUMP_PRESS=5,6,7: dseg (0x5DCD0 B, C 0x178000..) before press N
            if (const char* e = SDL_getenv("REORION2_REPLAY_DUMP_PRESS")) {
                const std::string list = std::string(",") + e + ",";
                if (list.find("," + std::to_string(s_press) + ",") != std::string::npos) {
                    char nm[64];
                    std::snprintf(nm, sizeof nm, "dseg_p%d.bin", s_press);
                    if (FILE* f = std::fopen(nm, "wb")) { std::fwrite(dseg, 1, 0x5DCD0, f); std::fclose(f); }
                    // + the 10 main structures back to back (same order as kRegions)
                    std::snprintf(nm, sizeof nm, "regions_p%d.bin", s_press);
                    if (FILE* f = std::fopen(nm, "wb")) {
                        const uint8_t* rp[kRegionCount];
                        uint32_t rn[kRegionCount];
                        PortRec_GameRegions(rp, rn);
                        for (int i = 0; i < kRegionCount; ++i)
                            if (rp[i]) std::fwrite(rp[i], 1, rn[i], f);
                        std::fclose(f);
                    }
                }
            }
            if (s_press == s_trace) {
                Log("PRESS #%d at G=%llu: call stack -> reorion2_crash.log", s_press, (unsigned long long)g_G);
                PortDebug_Backtrace("replay press", 24);
            }
            if (!bad.empty() && ++g_checkFails <= 20)
                Log("PRESS #%d at G=%llu (%d,%d): state DIFFERS in%s", s_press, (unsigned long long)g_G,
                    (int)(mouse & 0xFFF), (int)((mouse >> 12) & 0xFFF), bad.c_str());
            ++g_checks;
            NextRecord();
            continue;
        }
        if (t >= 0x43) {                                   // DOSBox-side info only
            for (int k = PayloadVars(t) - 1; k > 0; --k) { uint64_t v; GetVar(v); }
            NextRecord();
            continue;
        }
        if (t == 0x40) {
            ++g_checks;
            if ((uint32_t)pl != Rng()) {
                if (++g_checkFails <= 20)
                    Log("CHECK FAILED at G=%llu (%s): RNG record %08X, replay %08X",
                        (unsigned long long)g_G, kSrcName[src], (unsigned)pl, (unsigned)Rng());
            }
        } else if (t < kSrcCount) {
            if (t != src) {
                Log("DESYNC at G=%llu: record reads %s, replay reads %s", (unsigned long long)g_G,
                    kSrcName[t], kSrcName[src]);
                EndReplay("desync");
                return live;
            }
            const uint32_t z = (uint32_t)pl;
            const int32_t d = (int32_t)((z >> 1) ^ (0u - (z & 1)));
            g_last[src] += (uint32_t)d;
        }
        NextRecord();
    }
    const uint32_t v = g_last[src];
    ++g_G;
    if (g_G > g_endG) EndReplay("end of the record");
    return v;
}

// Called from Present: periodic flush so a crash loses at most ~200 ms.
void PortRec_Tick(void)
{
    if (g_mode == 1 && SDL_GetTicks() - g_lastFlushMs >= 200) FlushEvents();
}

void PortRec_Flush(void) { FlushEvents(); }

// ---- REORION2_GAMEPLAY: a GAMEREC record of the original (my DOSBox) ----
// input.txt: per read point of the original, runs "<src> <hex value> <count>"
// (DOSBox engine.cpp kGrTick / kGrFunc). The game code asks PortGr_Value at the
// same points, so it gets the original's inputs in the same order. Sources:
// 0-7 tick reads (0 MarkTime_12C2A0, 3 the wait loop of ReleaseTime_12C2C6), 8 mouse x, 9 y,
// 10 click x, 11 click y, 12 click buttons, 13 click flag 2, 14 click flag,
// 15 buttons now, 16 key ready, 17 key read, 18 key peek, 19/20 AIL ms, 21 time,
// 22 clock, 23 BIOS tick read by the 1.50 block, 24 / 25 cursor shape / field of the region
// under the mouse (sub_124039 / sub_123FFB - the mouse interrupt picks the region).
// Sources an older record has not: REORION2_GAMEPLAY_LIVE=<live.txt of a DOSBox replay>.
// REORION2_GAMEPLAY_FRAMES=<dir>: frames at the original's points - c<n>.raw at the
// frame wait after the n-th click taken, t<n>.raw every 200th frame wait - with the
// cursor position (2 x int16) after the pixels, as engine.cpp gr_dump writes them.
extern "C" void PortDebug_RngRingFlush();   // reorion2.cpp, REORION2_RNG_RING
namespace {
enum { kGrSrc = 26, kGrClickFlag = 14, kGrWaitSrc = 3, kGrClock = 22, kGrBlockTick = 23, kGrTickSrcs = 8 };
uint32_t g_grLastTick = 0;

// The time of the record in us: how far any of its clocks (BIOS ticks, AIL ms) got since its
// first read. The sound mixer runs by it, so a replay does not depend on the speed of the PC.
struct GrClock { bool on; uint32_t v0; uint64_t us0; };
GrClock g_grClocks[26];
uint64_t g_grClockUs = 0;
void GrClockRead(int src, uint32_t v)
{
    const bool tick = src < 8;
    if (!tick && src != 19 && src != 20) return;
    GrClock& c = g_grClocks[src];
    if (!c.on || v < c.v0) { c = GrClock{ true, v, g_grClockUs }; return; }
    const uint64_t us = c.us0 + (uint64_t)(v - c.v0) * (tick ? 54925u : 1000u);
    if (us > g_grClockUs) g_grClockUs = us;
}
struct GrRun { uint32_t v; uint64_t n; };
std::vector<GrRun> g_grRuns[kGrSrc];
size_t g_grPos[kGrSrc];
uint64_t g_grLeft[kGrSrc];
bool g_grEnd[kGrSrc];
int g_grInit = 0;   // 0 not yet, 1 off, 2 on
bool g_grClickDump = false;
uint64_t g_grClicks = 0, g_grWaits = 0;
uint64_t g_grReads[kGrSrc];   // wave 184: reads per source so far (<frame>.cnt)

bool GrOn()
{
    if (!g_grInit) {
        g_grInit = 1;
        const char* p = SDL_getenv("REORION2_GAMEPLAY");
        if (!p || !*p) return false;
        FILE* f = std::fopen(p, "rt");
        if (!f) { Log("GAMEPLAY: cannot read %s", p); return false; }
        char line[256];
        size_t runs = 0;
        const auto load = [&](FILE* in) {
            while (std::fgets(line, sizeof line, in)) {
                int s = 0; unsigned v = 0; unsigned long long n = 0;
                if (line[0] == '#' || std::sscanf(line, "%d %X %llu", &s, &v, &n) != 3 || s < 0 || s >= kGrSrc) continue;
                g_grRuns[s].push_back(GrRun{v, n});
                ++runs;
            }
            std::fclose(in);
        };
        load(f);
        if (const char* c = SDL_getenv("REORION2_GAMEPLAY_LIVE"); c && *c) {
            if (FILE* fc = std::fopen(c, "rt")) load(fc);
            else Log("GAMEPLAY: cannot read %s", c);
        }
        Log("GAMEPLAY %s: %zu runs", p, runs);
        g_grInit = 2;
        // wave 184: REORION2_GAMEPLAY_FROM=<save>: live until PortGr_StartFrom (GameMain)
        if (const char* from = SDL_getenv("REORION2_GAMEPLAY_FROM"); from && *from) g_grInit = 3;
    }
    return g_grInit == 2;
}

// the run the next read takes from (nullptr at the end)
GrRun* GrCur(int s)
{
    while (!g_grLeft[s]) {
        if (g_grPos[s] >= g_grRuns[s].size()) {
            if (!g_grEnd[s]) {
                g_grEnd[s] = true;
                if (g_grRuns[s].empty()) return nullptr;   // a source the record does not have
                Log("GAMEPLAY: END source %d - live from here (after click frame c%llu, wait %llu)", s,
                    (unsigned long long)g_grClicks, (unsigned long long)g_grWaits);
                PortDebug_RngRingFlush();   // wave 184: REORION2_RNG_RING
            }
            return nullptr;
        }
        g_grLeft[s] = g_grRuns[s][g_grPos[s]++].n;
    }
    return &g_grRuns[s][g_grPos[s] - 1];
}

void GrDump(const std::string& path)
{
    PortVga_PresentScreen();   // DOSBox dumps vga display_start: a page the game flipped to this frame counts
    PortVga_DumpShown(path.c_str());
    if (SDL_getenv("REORION2_GAMEPLAY_CNT"))   // wave 184: <frame>.cnt as DOSBOX_GR_CNT
        if (FILE* c = std::fopen((path + ".cnt").c_str(), "wt")) {
            for (int s = 0; s < kGrSrc; ++s) std::fprintf(c, "%d %llu\n", s, (unsigned long long)g_grReads[s]);
            std::fclose(c);
        }
    if (SDL_getenv("REORION2_GAMEPLAY_BACK"))   // <frame>.back: the game's draw buffer drawPage_1BB904 (640x480)
    {
        if (const uint32_t bb = *reinterpret_cast<uint32_t*>(dseg + 0x43904))
            if (FILE* d = std::fopen((path + ".back").c_str(), "wb")) {
                std::fwrite(reinterpret_cast<const void*>((uintptr_t)bb), 1, 640 * 480, d);
                std::fclose(d);
            }
        // <frame>.dirty: the dirty-row table dword_1BB908 (480 dwords: first / last dirty dword of the row)
        if (const uint32_t dt = *reinterpret_cast<uint32_t*>(dseg + 0x43908))
            if (FILE* d = std::fopen((path + ".dirty").c_str(), "wb")) {
                std::fwrite(reinterpret_cast<const void*>((uintptr_t)dt), 4, 480, d);
                std::fclose(d);
            }
    }
    if (SDL_getenv("REORION2_GAMEPLAY_DSEG"))   // <frame>.dseg, as DOSBOX_GR_DSEG
        if (FILE* d = std::fopen((path + ".dseg").c_str(), "wb")) { std::fwrite(dseg, 1, 0x5DCD0, d); std::fclose(d); }
    // wave 184: <frame>.game - the heap game arrays (players, stars, planets, colonies,
    // ships, leaders) in this order, to compare with DOSBOX_GR_MEM (tools gamecmp.py)
    if (SDL_getenv("REORION2_GAMEPLAY_GAME"))
        if (FILE* d = std::fopen((path + ".game").c_str(), "wb")) {
            // five of them are real C pointers (orion_data.c), the leaders sit in dseg
            const struct { const uint8_t* p; uint32_t size; } arr[] = {
                { (uint8_t*)players_197F98, 8 * 3753 }, { (uint8_t*)stars_19306C, 72 * 113 }, { (const uint8_t*)planets_1930D4, 360 * 17 },
                { (uint8_t*)colonies_192B18, 250 * 361 }, { (uint8_t*)ships_197F9C, 500 * 129 },
                { reinterpret_cast<const uint8_t*>((uintptr_t)*reinterpret_cast<uint32_t*>(dseg + 0x1B0DC)), 67 * 59 } };
            for (const auto& a : arr) {
                std::vector<uint8_t> z(a.size, 0);
                std::fwrite(a.p ? a.p : z.data(), 1, a.size, d);
            }
            std::fclose(d);
            // the combat arrays too (<frame>.comb): combat ships combatUnits_192864 (10 x 313), missiles combatMissiles_192B14 (100 x 26)
            if (FILE* c = std::fopen((path + ".comb").c_str(), "wb")) {
                const struct { const uint8_t* p; uint32_t size; } cb[] = {
                    { (const uint8_t*)combatUnits_192864, 10 * 313 }, { (const uint8_t*)combatMissiles_192B14, 100 * 26 } };
                for (const auto& a : cb) {
                    std::vector<uint8_t> z(a.size, 0);
                    std::fwrite(a.p ? a.p : z.data(), 1, a.size, c);
                }
                std::fclose(c);
            }
        }
    if (FILE* f = std::fopen(path.c_str(), "ab")) {
        const uint16_t xy[2] = { *reinterpret_cast<uint16_t*>(dseg + 0x43A38), *reinterpret_cast<uint16_t*>(dseg + 0x43A36) };
        std::fwrite(xy, 2, 2, f);
        std::fclose(f);
    }
}
}  // namespace

int PortGr_Active(void) { return GrOn() ? 1 : 0; }
uint64_t PortGr_ClockUs(void) { return g_grClockUs; }

namespace { int g_saveN = 0; }   // numbers of the archived saves (REORION2_GAMEPLAY_SAVES)

// wave 184: REORION2_GAMEPLAY_FROM=<n> - the replay continues from save n. GameMain loads
// SAVE10.GAM (the run dir holds the record's save n) and starts TURN (state 12), whose
// autosave is where DOSBox wrote the line "save n ..." of REORION2_GAMEPLAY_SAVEPOS
// (DOSBOX_GR_SAVEPOS: RNG seed, frame counters, reads per source); here the record is
// skipped to those reads and the replay goes on. Returns 1 when the replay is armed.
int PortGr_FromSave(void)
{
    GrOn();
    return g_grInit == 3 ? 1 : 0;
}

int PortGr_StartFrom(void)
{
    if (g_grInit != 3) return 0;
    const int want = std::atoi(SDL_getenv("REORION2_GAMEPLAY_FROM"));
    const char* pp = SDL_getenv("REORION2_GAMEPLAY_SAVEPOS");
    FILE* f = pp ? std::fopen(pp, "rt") : nullptr;
    if (!f) { Log("GAMEPLAY FROM: cannot read REORION2_GAMEPLAY_SAVEPOS"); g_grInit = 1; return 0; }
    char line[1024];
    bool found = false;
    while (!found && std::fgets(line, sizeof line, f)) {
        int n = 0, slot = 0, pending = 0, used = 0;
        unsigned seed = 0;
        unsigned long long clicks = 0, waits = 0;
        if (std::sscanf(line, "save %d slot %d seed %X clicks %llu waits %llu pending %d reads%n",
                        &n, &slot, &seed, &clicks, &waits, &pending, &used) != 6 || n != want)
            continue;
        const char* q = line + used;
        for (int s = 0; s < kGrSrc; ++s) {
            unsigned long long reads = std::strtoull(q, const_cast<char**>(&q), 10);
            for (unsigned long long skip = reads; skip;) {   // the reads the original made so far
                if (!GrCur(s)) break;
                const uint64_t take = skip < g_grLeft[s] ? skip : g_grLeft[s];
                g_grLeft[s] -= take;
                skip -= take;
            }
            g_grReads[s] = reads;
        }
        *reinterpret_cast<uint32_t*>(dseg + 0x41E34) = seed;   // randomSeed_1B9E34, the RNG
        g_grClicks = clicks;
        g_grWaits = waits;
        g_grClickDump = pending != 0;
        g_saveN = want - 1;   // the autosave of this TURN is save n again
        found = true;
        Log("GAMEPLAY FROM save %d: seed %08X, frames c%llu / wait %llu", want, seed, clicks, waits);
    }
    std::fclose(f);
    g_grInit = found ? 2 : 1;
    if (!found) Log("GAMEPLAY FROM: save %d not in %s", want, pp);
    return found ? 1 : 0;
}
// wave 184: reads of source s so far (debug probes)
unsigned long long PortGr_Reads(int s) { return (s >= 0 && s < kGrSrc) ? g_grReads[s] : 0; }
// click frames dumped so far and waits (ReleaseTime_12C2C6 entries; t<n> = every 200th) - debug probes
extern "C" unsigned PortGr_Clicks(void) { return (unsigned)g_grClicks; }
extern "C" unsigned PortGr_Waits(void) { return (unsigned)g_grWaits; }

// wave 185: the value the next read of source s gets, without taking it (engine.cpp gr_peek)
namespace {
int64_t GrPeek(int s)
{
    if (g_grEnd[s]) return -1;
    if (g_grLeft[s]) return g_grRuns[s][g_grPos[s] - 1].v;
    return g_grPos[s] < g_grRuns[s].size() ? (int64_t)g_grRuns[s][g_grPos[s]].v : -1;
}
int16_t g_grMx = -1, g_grMy = -1;   // the last recorded position the game read (-1 not yet)
int g_grDrvX = -1, g_grDrvY = -1;   // the emulated mouse of the driver, X doubled (-1 not yet)
}  // namespace
extern "C" void PortDos_GrMouseMoved(void);

// wave 185: as in my DOSBox the emulated mouse follows the recorded position the game
// reads (sources 8, 9) and goes to the click (10, 11) when the click flag is taken. The
// mouse interrupt then stores the raw position (mouseX_1BBA38 / 1BBA36) and draws the
// cursor; what the game takes from it (sources 24, 25) is replayed. DOSBox raises the
// interrupt at once in a replay (mouse.cpp g_mouseGameplay), so the handler runs here.
// The rules are those of engine.cpp: a read moves the mouse only when it differs from the
// driver position; a click and the game itself (INT 33h fn 4) move the driver position only.
static void GrMouseFollow(int src, uint32_t v)
{
    if (src == 8 || src == 9) {
        if (src == 8) g_grMx = (int16_t)v; else g_grMy = (int16_t)v;
        if (g_grMx < 0 || g_grMy < 0 || (g_grDrvX >> 1 == g_grMx && g_grDrvY == g_grMy)) return;
        g_grDrvX = g_grMx * 2;
        g_grDrvY = g_grMy;
    } else {
        const int64_t cx = GrPeek(10), cy = GrPeek(11);
        if (cx < 0 || cy < 0) return;
        g_grDrvX = (int16_t)cx * 2;
        g_grDrvY = (int16_t)cy;
    }
    PortDos_GrMouseMoved();
}

// 1 and the emulated mouse (driver coordinates) while GAMEPLAY drives it
int PortGr_Mouse(int* x, int* y)
{
    if (!GrOn() || g_grDrvX < 0 || g_grDrvY < 0) return 0;
    *x = g_grDrvX;
    *y = g_grDrvY;
    return 1;
}

// INT 33h fn 4: the game moved the mouse (driver coordinates), no event
void PortGr_SetMouse(int x, int y)
{
    if (!GrOn()) return;
    g_grDrvX = x;
    g_grDrvY = y;
}

// one read at point src of the original: its recorded value, or live after the record
uint32_t PortGr_Value(int src, uint32_t live)
{
    if (!GrOn() || src < 0 || src >= kGrSrc) return live;
    ++g_grReads[src];
    GrRun* r = GrCur(src);
    if (!r) { if (src < kGrTickSrcs) g_grLastTick = live; GrClockRead(src, live); return live; }
    --g_grLeft[src];
    if (src < kGrTickSrcs) g_grLastTick = r->v;
    GrClockRead(src, r->v);
    PortDebug_GrTrace(src, r->v);   // wave 184: REORION2_GR_TRACE
    if (src == kGrClickFlag && (r->v & 0xFFFF)) g_grClickDump = true;
    if (src == 8 || src == 9 || (src == kGrClickFlag && (r->v & 0xFFFF))) GrMouseFollow(src, r->v);
    return r->v;
}

// a tick read the record has no point for (1.50 block): the tick the game saw last -
// it waits on the tick nearly all the time, so that is the value at that moment
uint32_t PortGr_LastTick(uint32_t live)
{
    if (!GrOn()) return live;
    if (!g_grRuns[kGrBlockTick].empty()) return PortGr_Value(kGrBlockTick, live);
    return g_grLastTick ? g_grLastTick : live;
}

// ReleaseTime_12C2C6: the original spins on lodsd until (tick - base) < 0 or >= n; the
// reads in between change nothing, so whole runs are skipped - returns the tick
// the loop ended on
uint32_t PortGr_Wait(uint32_t base, int n)
{
    for (;;) {
        GrRun* r = GrCur(kGrWaitSrc);
        if (!r) { GrClockRead(kGrWaitSrc, base + (uint32_t)n); return g_grLastTick = base + (uint32_t)n; }
        const int32_t d = (int32_t)(r->v - base);
        if (d < 0 || d >= n) { --g_grLeft[kGrWaitSrc]; ++g_grReads[kGrWaitSrc]; GrClockRead(kGrWaitSrc, r->v); return g_grLastTick = r->v; }
        g_grReads[kGrWaitSrc] += g_grLeft[kGrWaitSrc];
        g_grLeft[kGrWaitSrc] = 0;   // the whole run is spent in the loop
    }
}

// entry of ReleaseTime_12C2C6: the frame of the last click taken, every 200th wait a frame
extern "C" void PortDebug_StackScrub(void);   // reorion2.cpp, REORION2_STACK_SCRUB
extern "C" void PortDebug_WatchEnable(int on);
extern "C" void PortDebug_WatchWrite(void* addr, int len);
void PortGr_FrameWait(void)
{
    PortDebug_StackScrub();
    // TOOL: REORION2_WATCH_PIXEL=<click>:<x>:<y> - hardware write watch on that pixel of the draw buffer
    // drawPage_1BB904 from the given click on (writer backtraces to stderr, REORION2_HWWATCH_MAX of them)
    if (static const char* wp = SDL_getenv("REORION2_WATCH_PIXEL"); wp && *wp) {
        static bool armed = false;
        unsigned c = 0, x = 0, y = 0;
        if (!armed && std::sscanf(wp, "%u:%u:%u", &c, &x, &y) == 3 && (unsigned)g_grClicks >= c)
            if (const uint32_t bb = *reinterpret_cast<uint32_t*>(dseg + 0x43904)) {
                armed = true;
                PortDebug_WatchEnable(1);
                PortDebug_WatchWrite(reinterpret_cast<void*>((uintptr_t)bb + y * 640 + x), 1);
            }
    }
#ifdef _DEBUG
    // TOOL: REORION2_HEAPCHECK=<n> - CRT heap check at every n-th frame wait; the first failure is logged with the
    // click / wait counters (the CRT report hook in reorion2.cpp adds the backtrace), then the check stops
    if (static const int hc = [] { const char* e = SDL_getenv("REORION2_HEAPCHECK"); return e ? std::atoi(e) : 0; }(); hc > 0) {
        static bool failed = false;
        static int n = 0;
        if (!failed && ++n % hc == 0 && !_CrtCheckMemory()) {
            failed = true;
            PortDebug_CrashLog("HEAPCHECK FAILED c%u w%u", (unsigned)g_grClicks, (unsigned)g_grWaits);
        }
    }
#endif
    if (!GrOn()) return;
    const char* d = SDL_getenv("REORION2_GAMEPLAY_FRAMES");
    if (!d || !*d) return;
    if (g_grClickDump) {
        g_grClickDump = false;
        GrDump(std::string(d) + "/c" + std::to_string(++g_grClicks) + ".raw");
        // REORION2_GAMEPLAY_EXIT=<n>: ends after click frame n with the rings written (they show what ran before a difference)
        static const char* stop = SDL_getenv("REORION2_GAMEPLAY_EXIT");
        if (stop && *stop && g_grClicks >= (uint64_t)std::atoi(stop)) {
            PortDebug_RngRingFlush();
            std::_Exit(0);
        }
    }
    if ((++g_grWaits % 200) == 0) GrDump(std::string(d) + "/t" + std::to_string(g_grWaits / 200) + ".raw");
}

// time() of the game code (decomp_compat.h macro) - Watcom time_t is 32 bits.
int PortRec_Time(void* p)
{
    const uint32_t v = (uint32_t)PortGr_Value(21, PortRec_Value(7, (uint32_t)std::time(nullptr)));
    if (p) std::memcpy(p, &v, 4);
    return (int)v;
}

// clock() of the game code - Watcom counts ms from the start of the program.
uint32_t PortRec_Clock(void)
{
    const uint32_t live = (uint32_t)SDL_GetTicks();
    return PortGr_Value(kGrClock, g_mode == 2 && !g_recClock ? live : PortRec_Value(8, live));
}

// First entry of the main menu (MainMenuScreen_816F2) = DOSBox after=0x002A56F2 anchor.
void PortRec_Sync(void)
{
    if (g_mode == 1) Emit(0x44, SDL_GetTicks(), true);
}

// The game closed a file it wrote (port_file.cpp).
void PortRec_OnFileWritten(const char* path)
{
    // wave 184: REORION2_GAMEPLAY_SAVES=<dir> - every SAVE*.GAM the game writes, numbered
    // (a 2 s folder poll missed saves written close together)
    if (const char* sd = SDL_getenv("REORION2_GAMEPLAY_SAVES"); sd && *sd && path) {
        const std::string name = std::filesystem::path(path).filename().string();
        if (Upper(name).rfind("SAVE", 0) == 0) {
            char num[16];
            std::snprintf(num, sizeof num, "%03d_", ++g_saveN);
            std::error_code ec;
            std::filesystem::copy_file(path, std::string(sd) + "/" + num + name,
                                       std::filesystem::copy_options::overwrite_existing, ec);
        }
    }
    if (!g_mode || !path) return;
    const std::string name = std::filesystem::path(path).filename().string();
    if (!IsGameFile(name) || Upper(name) == "MOX.SET") return;
    const std::vector<uint8_t> d = ReadFile(path);
    if (g_mode == 1) {
        FlushEvents();
        std::vector<uint8_t> c(10 + name.size());
        const uint16_t nl = (uint16_t)name.size();
        std::memcpy(c.data(), &g_G, 8);
        std::memcpy(c.data() + 8, &nl, 2);
        std::memcpy(c.data() + 10, name.data(), name.size());
        c.insert(c.end(), d.begin(), d.end());
        WriteChunk("SAVE", c.data(), (uint32_t)c.size());
        Log("RECORD: save #%zu %s at G=%llu (RNG %08X)", ++g_saveIdx, name.c_str(),
            (unsigned long long)g_G, (unsigned)Rng());
        return;
    }
    if (g_saveIdx >= g_saves.size()) {
        Log("REPLAY: save %s at G=%llu has no recorded counterpart", name.c_str(), (unsigned long long)g_G);
        return;
    }
    const SaveRec& s = g_saves[g_saveIdx++];
    int diffs = 0;
    std::string first;
    const size_t n = s.data.size() > d.size() ? s.data.size() : d.size();
    for (size_t i = 0; i < n; ++i) {
        const int a = i < s.data.size() ? s.data[i] : -1, b = i < d.size() ? d[i] : -1;
        if (a == b) continue;
        if (++diffs <= 8) {
            char t[48];
            std::snprintf(t, sizeof t, " %zX:%02X/%02X", i, a & 0xFF, b & 0xFF);
            first += t;
        }
    }
    Log("SAVE #%zu %s (record %s, G %llu/%llu): %s%s", g_saveIdx, name.c_str(), s.name.c_str(),
        (unsigned long long)s.G, (unsigned long long)g_G,
        diffs ? "DIFFERS" : "identical", diffs ? (" in " + std::to_string(diffs) + " bytes:" + first).c_str() : "");
}

} // extern "C"
