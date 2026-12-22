/*
 * decomp_compat.h
 * Kompatibilni vrstva pro preklad decompiled output
 * (Orion2.exe, Watcom C++, DOS4GW protected mode) beznym C kompilatorem.
 *
 * Ucel: umoznit SYNTAKTICKY preklad puvodniho pseudokodu, ne nutne
 * bit-presnou funkcni ekvivalenci. Failed functions are rewritten from the asm.
 */
#ifndef DECOMP_COMPAT_H
#define DECOMP_COMPAT_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <intrin.h> /* _ReturnAddress() - used for ad-hoc call-site debugging */
/* POZOR: zamerne NEpridavame <stdio.h> sem. Dekompilovany kod vola
   fopen/fseek/fgets/fgetc/ftell s jinym poctem argumentu, nez maji
   skutecne CRT prototypy (typicky decompiler "guessed type" artifact) -
   bez prototypu se to preklada jako implicitni K&R deklarace (funguje
   na cdecl ABI), se skutecnym prototypem z <stdio.h> uz ne. fprintf a
   spol. proto zustavaji take bez explicitniho prototypu zde - viz
   poznamka v link_stubs.c u jejich odstranenych stubu. */

/* ---- presmerovani alokacnich funkci na port_memory (vlna 06) ----
   VSECHNY malloc/calloc/realloc/free v dekompilovanem kodu jdou od ted
   pres Port::Memory:: evidenci zivych alokaci (leak-report pri shutdownu
   - viz src/port/port_memory.h/.cpp) misto primo na CRT alokator. Stejne
   jako u fprintf/sprintf drive NEpridavame <stdlib.h> - staci proste C
   deklarace primo tady, aby makra nekolidovala se skutecnymi prototypy.
   nmalloc/nfree (Watcom "near heap" varianty) NEJSOU makra, protoze uz
   maji vlastni extern deklaraci v orion_common.h ("unsigned int" misto
   "size_t") - kdyby se tu prejmenovaly makrem, ta deklarace by se
   makro-expandovala taky a vytvorila neshodujici se redeklaraci. Misto
   toho jsou nmalloc/nfree REALNE funkce definovane v link_stubs.c, ktere
   uvnitr volaji tyhle same PortMemory_* funkce - viz tam. */
#ifdef __cplusplus
extern "C" {
#endif
void* PortMemory_Alloc(size_t size);
void* PortMemory_Calloc(size_t count, size_t size);
void* PortMemory_Realloc(void* ptr, size_t size);
int   PortMemory_Free(void* ptr);
void  PortMemory_SlackNext(size_t bytes);   /* more room behind the next block, outside the budget */
#ifdef __cplusplus
}
#endif

#define malloc(sz)      PortMemory_Alloc(sz)
#define calloc(cnt, sz) PortMemory_Calloc((cnt), (sz))
#define realloc(p, sz)  PortMemory_Realloc((p), (sz))
#define free(p)         ((void)PortMemory_Free(p))

/* ---- presmerovani souborovych funkci na port_file (vlna 06) ----
   fopen/fclose/fread/fwrite/fflush/access presmerovane na case-insensitive
   wrappery (viz src/port/port_file.h/.cpp) - overeno, ze VSECHNA jejich
   volani v dekompilovanem kodu maji spravny pocet argumentu.
   Handle je "int" (ne FILE*) - dekompilovany kod vzdy uklada vysledek
   fopen() do "int"/"_DWORD" promennych; skutecny 8bajtovy FILE* na x64
   by se pri takovem ulozeni oriznul. Viz port_file.h. */
#ifdef __cplusplus
extern "C" {
#endif
int    PortFile_Open(const char* path, const char* mode);
int    PortFile_Close(int handle);
size_t PortFile_Read(void* buffer, size_t size, size_t count, int handle);
size_t PortFile_Write(const void* buffer, size_t size, size_t count, int handle);
int    PortFile_Seek(int handle, long offset, int origin);
long   PortFile_Tell(int handle);
int    PortFile_Flush(int handle);
int    PortFile_Access(const char* path, int mode);
/* Znakove/textove stdio - vlna 15 (viz port_file.cpp). Stream = int handle. */
char*  PortFile_Gets(char* buffer, int n, int handle);
int    PortFile_Getc(int handle);
int    PortFile_Putc(int c, int handle);
int    PortFile_Puts(const char* s, int handle);
int    PortFile_Setbuf(int handle, char* buf);
int    PortFile_Printf(int handle, const char* fmt, ...);
int    PortFile_Scanf(int handle, const char* fmt, ...);
#ifdef __cplusplus
}
#endif

/* SEEK_SET/SEEK_CUR/SEEK_END normalne prijdou z <stdio.h>, ktere sem
   zamerne nevkladame (viz vyse) - hodnoty jsou soucasti C standardu a
   nemeni se mezi platformami/kompilatory, takze je bezpecne je definovat
   primo tady. */
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* Wave 182: the original's qsort_ (Watcom) - equal keys must come out in the
   same order as in the original; see src/port/port_qsort.c. */
#ifdef __cplusplus
extern "C" {
#endif
int PortWatcom_Qsort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *));
#ifdef __cplusplus
}
#endif
#define qsort(b, n, s, c) \
    PortWatcom_Qsort((void *)(intptr_t)(b), (size_t)(n), (size_t)(s), (int (*)(const void *, const void *))(c))

/* Wave 183: time() goes through record / replay (the RNG seed of a new game);
   Watcom time_t is 32 bits, so only 4 bytes are stored through the pointer. */
#ifdef __cplusplus
extern "C" {
#endif
int PortRec_Time(void *p);
/* wave 183: REORION2_GAMEPLAY - the inputs a GAMEREC record of the original got (port_rec.cpp) */
int PortGr_Active(void);
/* wave 184: REORION2_GAMEPLAY_FROM=<n> - continue the replay from save n (GameMain) */
int PortGr_FromSave(void);
int PortGr_StartFrom(void);
uint32_t PortGr_Value(int src, uint32_t live);
uint32_t PortGr_LastTick(uint32_t live);
uint32_t PortGr_Wait(uint32_t base, int n);
void PortGr_FrameWait(void);
#ifdef __cplusplus
}
#endif
#define time(p)                    PortRec_Time((void *)(p))

#define fopen(path, mode)          PortFile_Open((path), (mode))
#define fclose(stream)             PortFile_Close(stream)
#define fread(buf, sz, cnt, str)   PortFile_Read((buf), (sz), (cnt), (str))
#define fwrite(buf, sz, cnt, str)  PortFile_Write((buf), (sz), (cnt), (str))
#define fseek(str, off, orig)      PortFile_Seek((str), (off), (orig))
#define ftell(str)                 PortFile_Tell(str)
#define fflush(str)                PortFile_Flush(str)
#define access(path, mode)         PortFile_Access((path), (mode))

/* Znakove/textove stdio (vlna 15) - stream je int handle z PortFile_Open,
   ne FILE*. fgets/fscanf/fprintf maji v dekompilaci casto navic zdvojeny
   posledni argument (decompiler artifact) - variadicka makra ho zahodi.
   fprintf smeruje vyhradne na herni handle (AIL debug log ailLogFile_1C0E50 /
   dword_1849E6), nikdy na stdout/stderr - viz analyza vlny 15. */
#define fgets(buf, n, str, ...)    PortFile_Gets((buf), (n), (str))
#define fgetc(str)                 PortFile_Getc(str)
#define fputc(c, str)              PortFile_Putc((c), (str))
#define fputs(s, str)              PortFile_Puts((s), (str))
#define setbuf(str, buf)           PortFile_Setbuf((str), (buf))
#define fscanf(str, ...)           PortFile_Scanf((str), __VA_ARGS__)
#define fprintf(str, ...)          PortFile_Printf((str), __VA_ARGS__)

/* ---- DOS FINDFIRST/FINDNEXT (vlna 08) ----
   "unknown_libname_1"/"unknown_libname_2" jsou puvodni Watcom v9.x DOS
   runtime knihovni funkce (had no recognizable address of their own in the disassembler),
   ktere spojuji INT 21h AH=1Ah (SET DTA) + AH=4Eh/4Fh (FIND FIRST/NEXT
   ASCIZ) do jednoho volani. Skutecna implementace (case-insensitive
   hledani se * a ? wildcards, vyuziva stejny resolver jako fopen() vyse)
   je v src/port/port_file.cpp - logicky tam patri vic nez do port_dos.cpp,
   protoze jde primo o adresarove hledani souboru.
   DosDta layout je OVEREN primo z volajicich mist v orion_part_18.c
   (pevne bytove offsety na `fileSizeInfo_1AD828` odpovidaji presne standardnimu
   DOS DTA formatu - viz komentar u struktury nize a v port_file.h). */
#pragma pack(push, 1)
struct DosDta {
    uint8_t  reserved[21]; /* interne pouzivano Port::File pro handle hledani */
    uint8_t  attr;         /* +0x15 */
    uint16_t time;         /* +0x16 */
    uint16_t date;         /* +0x18 */
    uint32_t size;         /* +0x1A */
    char     name[13];     /* +0x1E - 8.3 jmeno, null-terminated */
};
#pragma pack(pop)

#ifdef __cplusplus
extern "C" {
#endif
int unknown_libname_1(const char* pattern, int attrMask, struct DosDta* dta); /* FINDFIRST */
int unknown_libname_2(struct DosDta* dta); /* FINDNEXT */
#ifdef __cplusplus
}
#endif

/* ---- diagnosticke checkpointy (vlna 11) ----
   Zapina se env promennou REORION2_TRACE=1 - pak kazdy checkpoint vypise
   radek "DIAG <jmeno> <hodnota>" na stderr (unbuffered, prezije i pad).
   Bez promenne no-op. Implementace v port_dos.cpp. Pouziti: docasne i
   trvale znacky v miste dulezitych prechodu init sekvence - pomaha najit,
   KAM az se beh dostal, kdyz stdout buffer pri padu zmizi. */
#ifdef __cplusplus
extern "C" {
#endif
void PortDebug_Checkpoint(const char* name, int value);
void PortDebug_CheckpointPtr(const char* name, const void* value);
void PortDebug_Symbolize(const char* tag, void* addr);
/* TOOL (wave 182): REORION2_RNG_LOG=<file> - one line per Random_1247A0 call
   (argument, seed before the call, calling function) once armed. */
extern int g_rngLogArmed;
void PortDebug_RngLog(unsigned arg, unsigned seed, void* caller);
/* TOOL: a probe into the REORION2_RNG_RING ring without any call (the entry layout of
   reorion2.cpp RngRingEntry: arg, seed, caller, clicks, waits); tag = small number shown as caller */
extern void* g_portRing;
extern unsigned g_rngRingN;
#define PORT_RING_PUT(a, s, tag) do { if ( g_portRing ) { \
    unsigned *e_ = (unsigned *)((char *)g_portRing + (size_t)(g_rngRingN++ & 0xFFFFF) * (2 * sizeof(unsigned) + sizeof(void *) + 2 * sizeof(unsigned))); \
    e_[0] = (unsigned)(a); e_[1] = (unsigned)(s); *(void **)(e_ + 2) = (void *)(intptr_t)(tag); \
    *(unsigned *)((char *)(e_ + 2) + sizeof(void *)) = 0; *((unsigned *)((char *)(e_ + 2) + sizeof(void *)) + 1) = 0; } } while (0)
/* TOOL (wave 184): REORION2_MEM_RING=<file> - copy of game memory kept in RAM, written at the
   GAMEPLAY END (no deep calls, so the probe does not change uninitialized locals) */
void PortDebug_MemRing(unsigned tag, const void* p, unsigned len);
/* Cislo z env promenne (vlna 58). V dekompilatu neni <stdlib.h>, takze primy
   `getenv` tam ma implicitni deklaraci vracejici int -> orezany ukazatel. */
int PortDebug_EnvInt(const char* name, int fallback);
/* Hlaska o ukonceni programu primo na stderr (vlna 58) - `fflush(0)` je tu
   presmerovany na PortFile_Flush, takze stdout se pri padu ztratil. */
void PortDebug_Message(const char* text);
/* vlna 94: radek do reorion2_crash.log (prezije i beh pod debuggerem). */
void PortDebug_CrashLog(const char* fmt, ...);
/* vlna 103: N ramcu zasobniku z aktualniho mista (viz reorion2.cpp). */
void PortDebug_Backtrace(const char* tag, int frames);
/* Vsync cekani (port 0x3DA) -> vykresleni snimku + ~70Hz takt, vlna 13. */
void PortVga_WaitVsync(void);
/* Stejne, ale ~1 BIOS tik (~55ms) mezi Present() volanimi - pro busy-wait
   smycky (ReleaseTime_12C2C6), ktere by jinak volaly WaitVsync 4x na kazdy
   skutecny tik, ktery cekaji, vlna 25p. */
void PortVga_WaitVsyncSlow(void);
/* PORT (wave 25r-4): blit-triggered framebuffer capture, called from
   sub_125814 so the port samples frames at the same point dosbox-x's
   DUMPFRAME does. No-op unless REORION2_BLIT_DUMP_DIR is set. */
void PortVga_CaptureBlit(const void* backBuffer);
/* PORT (wave 25r-8): mirror the game back buffer into the presented surface -
   in VESA mode 5 that buffer IS the display; see port_vga.cpp. */
void PortVga_BlitBackBuffer(const void* backBuffer);
/* PORT (wave 182): show the screen buffer as it is (no back buffer copy). */
void PortVga_PresentScreen(void);
/* PORT (vlna 26): nahradni AIL DIG_DRIVER (DIG.INI + SB16.DIG nelze spustit) -
   rozlozeni opsane z originalu, viz port_sound.h/.cpp. */
int PortSound_CreateDigDriver(void);
void PortSound_SetStreamFormat(int milesSampleType, int rateHz);
void PortSound_FeedStream(const void* pcm, int bytes);
int PortSound_QueuedBytes(void);
/* PORT (vlna 26 pokr. 12): kolik bajtu jeste smi byt ve fronte, aby se sample
   uz hlasil jako dohrany (sub_157740). Original tuhle informaci dostaval od
   DIG driveru na hranici pul-bufferu (driver+68 = 2048 B), ne az pri uplnem
   vyschnuti - proto se pri prahu 0 zvuk trhal. Laditelne pres
   REORION2_AUDIO_REFILL. */
int PortSound_RefillThreshold(void);
int PortSound_TimerEnabled(void);
void PortSound_ServiceTimer(void);
/* Nahrada za INT 9 - viz port_mouse.cpp a KeyPressed_12C392. */
int PortInput_PollKeyPress(void);
#define PORTSOUND_REFILL_THRESHOLD PortSound_RefillThreshold()
/* PORT (wave 25q): real 32-bit rotates (see link_stubs.c). Without these
   prototypes the C build fell back to an implicit `int f()` declaration,
   which happily linked against the old `return 0;` stubs and silently made
   every rotate in the decompiled code evaluate to zero. */
unsigned int __ROL4__(unsigned int value, int count);
unsigned int __ROR4__(unsigned int value, int count);
unsigned char *PortVga_Framebuffer(void);
/* PORT (vlna 26 pokr. 41): VESA "okno" do videopameti (v originale 0xA0000).
   Nizkourovnove rutiny kurzoru (sub_144A91/144EAC/14529D) do nej sahaji primo
   a mezi radky si prepinaji BANKU pres INT 10h AX=4F05h (sub_138C34/138C58).
   Port mel obe prepinaci rutiny prazdne, takze vsechno padalo do prvni banky
   (64 KB = ~102 radku) - namereno uzivatelem: kurzor sledoval mys jen v horni
   petine obrazovky a niz uz se kreslil na spatne misto. */
void PortVga_SetVideoWindow(int bank);
unsigned char *PortVga_VideoWindow(void);
void PortVga_SetPaletteEntry(int index, int r, int g, int b);
/* BIOS tick counter (0x46C, ~18.2 Hz) z realneho casu, vlna 15. */
unsigned int PortDos_BiosTick(void);
/* Wave 183: REORION2_INPUT_LOG - input record + replay anchor. */
void PortInput_Log(const char *fmt, ...);
void PortInput_Sync(const char *name);
#ifdef __cplusplus
}
#endif

/* ---- DOS diskfree + interrupt vektory (vlna 09) ----
   dos_getdiskfree/dos_getvect/dos_setvect jsou Watcom runtime funkce
   (_dos_getdiskfree = INT 21h AH=36h, _dos_getvect/AH=35h,
   _dos_setvect/AH=25h). Skutecna implementace je v src/port/port_dos.cpp
   (emulovana tabulka vektoru + realne volne misto na disku pres
   std::filesystem) - struktury a deklarace jsou zrcadlene z port_dos.h,
   viz komentare tam (layout DosDiskFree OVEREN z GetFreeDiskSpace_111763,
   navratova konvence 0=uspech je klasicky DOS "errno" styl - stejne
   ponauceni jako FINDFIRST ve vlne 08). Sdileny guard s port_dos.h -
   reorion2.cpp includuje obe hlavicky najednou. */
#ifndef REORION2_DOS_STRUCTS_DEFINED
#define REORION2_DOS_STRUCTS_DEFINED
#pragma pack(push, 1)
struct DosDiskFree {
    uint16_t total_clusters;      /* +0 - DX */
    uint16_t avail_clusters;      /* +2 - BX */
    uint16_t sectors_per_cluster; /* +4 - AX */
    uint16_t bytes_per_sector;    /* +6 - CX */
};
struct DosFarPointer {
    uint32_t offset;  /* +0 */
    uint16_t segment; /* +4 - selektor/segment puvodniho 48bit far ptr */
};
#pragma pack(pop)
#endif /* REORION2_DOS_STRUCTS_DEFINED */

#ifdef __cplusplus
extern "C" {
#endif
int dos_getdiskfree(unsigned int drive, struct DosDiskFree* out); /* 0 = uspech */
unsigned int dos_getvect(unsigned int vectorNumber); /* vraci offset handleru */
int dos_setvect(unsigned int vectorNumber, unsigned int vectorNumberDup,
                unsigned int handlerOffset, unsigned int handlerSegment);
#ifdef __cplusplus
}
#endif

/* wave 185: all 21 fseek/ftell calls have their (handle, offset, origin) from the asm.
   VSECHNY fseek/ftell/fopen/fclose/fread/fwrite ted konzistentne pouzivaji
   stejny int-handle system (viz port_file.h) - fseek/ftell NEMOHOU zustat
   na skutecnem CRT FILE*, protoze fopen uz vraci jen maly int handle. */

/* ---- zakladni typy ----
   __int8/16/32/64 a jejich unsigned/signed kombinace jsou v preprocesnim
   kroku (split.py) nahrazeny primo za stdint typy, protoze "unsigned __intN"
   neni v C platna kombinace typedef + unsigned. */

typedef uint8_t  _BYTE;
typedef uint16_t _WORD;
typedef uint32_t _DWORD;
typedef uint64_t _QWORD;

/* The decompiler's _BOOLn nejsou 'bool' - jde o vysledek flagoveho vyrazu ulozeny
   do n-bytoveho registru/promenne, chova se jako int. */
typedef int _BOOL1;
typedef int _BOOL2;
typedef int _BOOL4;

/* nezname/nerozpoznane typy - typicky jednobytove placeholdery */
typedef char _UNKNOWN;

/* __int8/16/32/64 jsou MSVC vestavene typy - split.py je typicky prevadi
   primo na stdint typy, ale par vyskytu (napr. sub_1AFA0 v orion_part_01.c)
   proslo beze zmeny. GCC/Clang je neznaji, proto tu pro ne (a jen pro ne -
   pod MSVC uz tyto typy existuji nativne) pridavame ekvivalentni typedef,
   aby slo sanity-checkovat preklad i mimo Visual Studio. */
#if !defined(_MSC_VER) && !defined(__int8)
typedef int8_t   __int8;
#endif
#if !defined(_MSC_VER) && !defined(__int16)
typedef int16_t  __int16;
#endif
#if !defined(_MSC_VER) && !defined(__int32)
typedef int32_t  __int32;
#endif
#if !defined(_MSC_VER) && !defined(__int64)
typedef int64_t  __int64;
#endif

/* ---- extrakce bajtu/slov z promennych (decompiler macros) ---- */
#define LOBYTE(x)   (*((unsigned char*)&(x)))
#define LOWORD(x)   (*((unsigned short*)&(x)))
#define LODWORD(x)  (*((unsigned int*)&(x)))
/* wave 183: IDA's HIBYTE is the TOP byte of the variable (byte 3 of an int,
   byte 1 of an int16). It was always byte 1 here, so every HIBYTE on an int
   wrote/read the wrong byte (e.g. the turn report in sub_E2DCA). 8-byte
   variables are pointers in the port that were 4-byte in the original. */
#define PORT_HIBYTE_OFF(x) (sizeof(x) == 16 ? 15 : sizeof(x) >= 8 ? 3 : sizeof(x) - 1)
#define HIBYTE(x)   (*((unsigned char*)&(x) + PORT_HIBYTE_OFF(x)))
#define HIWORD64(x) (*((unsigned short*)&(x) + 3))   /* wave 183: HIWORD of a real int64 */
/* wave 185: on a 16-byte hr_int128_t these are its top word / dword, as in IDA */
#define PORT_HIWORD_IDX(x)  (sizeof(x) == 16 ? 7 : 1)
#define PORT_HIDWORD_IDX(x) (sizeof(x) == 16 ? 3 : 1)
#define HIWORD(x)   (*((unsigned short*)&(x) + PORT_HIWORD_IDX(x)))
#define HIDWORD(x)  (*((unsigned int*)&(x) + PORT_HIDWORD_IDX(x)))
#define SHIDWORD(x) (*((int*)&(x) + PORT_HIDWORD_IDX(x)))
#define SLODWORD(x) (*((int*)&(x)))
#define SLOWORD(x)  (*((short*)&(x)))
#define SHIWORD(x)  (*((short*)&(x) + PORT_HIWORD_IDX(x)))
#define SLOBYTE(x)  (*((signed char*)&(x)))
#define SHIBYTE(x)  (*((signed char*)&(x) + PORT_HIBYTE_OFF(x)))   /* wave 183: top byte, see HIBYTE */

#define BYTE1(x) (*((unsigned char*)&(x)+1))
#define BYTE2(x) (*((unsigned char*)&(x)+2))
#define BYTE3(x) (*((unsigned char*)&(x)+3))
#define BYTE4(x) (*((unsigned char*)&(x)+4))

/* PORT (wave 25l): the decompiler represents "call the function pointer
   stored at this address" (a DOS/Watcom vtable-dispatch idiom used all
   over this codebase - AIL/Miles driver objects, per-instance method
   tables, etc.) as `(*(RETTYPE (**)(ARGS))(ADDR))(...)`. On x86 that cast
   coincidentally works because sizeof(void*)==4 matches the 32-bit value
   actually stored at ADDR; on x64 the `**` dereference reads 8 bytes
   instead of 4, pulling in 4 bytes of unrelated adjacent memory as the
   pointer's high half and crashing on call. VCALL reads the stored
   32-bit value explicitly and widens it to a real function pointer of
   the given type before calling through it - use as
   `VCALL(base + offset, RETTYPE (*)(ARGS))(args...)`. */
#define VCALL(addr, functype) ((functype)(uintptr_t)*(unsigned int *)(addr))

/* PORT (vlna 58): tataz vec pro DATOVE ukazatele. Dekompilat pise
   `*(TYPE **)(adresa)`, coz na x64 nacte 8 bajtu z ctyrbajtoveho pole a horni
   pulku vezme ze sousedni promenne (typicky pad na adrese 0x0000000N_XXXXXXXX).
   PORT_PTR32 precte ulozenou 32bitovou hodnotu a rozsiri ji na skutecny
   ukazatel. Alokace portu lezi diky LARGEADDRESSAWARE:NO pod 4 GB, takze
   ulozeni ukazatele do 32bit pole je v poradku. */
#define PORT_PTR32(type, addr) ((type)(uintptr_t)*(const unsigned int *)(addr))
// a 32-bit address kept in a record field: to a pointer and back
#define PORT_ADDR32(type, value) ((type)(uintptr_t)(uint32_t)(value))
#define PORT_TO32(p) ((uint32_t)(uintptr_t)(p))
#define BYTE5(x) (*((unsigned char*)&(x)+5))
#define BYTE6(x) (*((unsigned char*)&(x)+6))
#define BYTE7(x) (*((unsigned char*)&(x)+7))
#define BYTE14(x) (*((unsigned char*)&(x)+14))
#define SBYTE1(x) (*((signed char*)&(x)+1))
#define SBYTE2(x) (*((signed char*)&(x)+2))
#define SBYTE3(x) (*((signed char*)&(x)+3))
#define WORD1(x) (*((unsigned short*)&(x)+1))
#define WORD2(x) (*((unsigned short*)&(x)+2))
#define WORD3(x) (*((unsigned short*)&(x)+3))
#define WORD4(x) (*((unsigned short*)&(x)+4))
#define WORD5(x) (*((unsigned short*)&(x)+5))
#define WORD6(x) (*((unsigned short*)&(x)+6))
/* MK_FP(seg,off): DOS "vytvor far pointer ze seg:off". V protected-mode
   dumpu jde uz jen o pozustatek/pseudo-adresaci - pro preklad staci vratit
   ukazatel na fiktivni linearni adresu. */
#define MK_FP(seg, off) ((int*)(long)(((unsigned int)(seg) << 4) + (unsigned int)(off)))

#define DWORD1(x) (*((unsigned int*)&(x)+1))
#define DWORD2(x) (*((unsigned int*)&(x)+2))

/* PORT (vlna 58): ZNAMENKOVE varianty pristupovych maker a par aritmetickych
   pseudo-funkci dekompilatoru tady CHYBELY. Protoze se herni .c prekladaji
   jako C (/TC), spadlo kazde jejich pouziti na implicitni deklaraci
   `int NAME()` a slinkovalo se s pahyly v link_stubs.c:
     - SWORD1/3/4/5/6, SDWORD1/2, SBYTE4, abs16, abs32, __PAIR32__
       byly `return 0;` -> ~200 mist tise pocitalo s nulou;
     - SWORD2 (144 pouziti) a __PAIR64__ (15) byly dokonce DATOVE symboly
       (`int SWORD2;`), takze se na ne SKAKALO. Presne tohle byl pad NEW GAME:
       "0xC0000005 pri PROVEDENI", zasobnik #0 = SWORD2+0x0, #1 = DrawNewGameScreen_CC81C
       (`dword_1A124C[SWORD2(v3)]`).
   Stejna trida jako no-op __ROL4__/__ROR4__ z vlny 25q - viz katalog v
   PROGRESS.md. Semantika podle IDA defs.h: SWORDn(x) = *((int16*)&x + n),
   obdobne SDWORDn/SBYTEn. abs32/abs16 = absolutni hodnota; overeno v asm
   (sub_81147: `cdq / xor eax,edx / sub eax,edx`). __PAIR64__/__PAIR32__
   sklada dva registry do jedne sirsi hodnoty. */
#define SWORD1(x) (*((short*)&(x)+1))
#define SWORD2(x) (*((short*)&(x)+2))
#define SWORD3(x) (*((short*)&(x)+3))
#define SWORD4(x) (*((short*)&(x)+4))
#define SWORD5(x) (*((short*)&(x)+5))
#define SWORD6(x) (*((short*)&(x)+6))
#define SWORD7(x) (*((short*)&(x)+7))
#define SDWORD1(x) (*((int*)&(x)+1))
#define SDWORD2(x) (*((int*)&(x)+2))
#define SDWORD3(x) (*((int*)&(x)+3))
#define SBYTE4(x) (*((signed char*)&(x)+4))
#define SBYTE5(x) (*((signed char*)&(x)+5))
#define SBYTE6(x) (*((signed char*)&(x)+6))
#define SBYTE7(x) (*((signed char*)&(x)+7))

/* abs16/abs32 jsou funkce (ne makra) schvalne - argument byva volani funkce
   (`abs32((int16_t)GetDirection16_3F5F1(...) - v13)`) a makro by ho vyhodnotilo dvakrat. */
static __inline int abs32(int v) { return v < 0 ? -v : v; }
static __inline int abs16(short v) { return v < 0 ? -(int)v : (int)v; }

#define __PAIR64__(high, low) \
    (((long long)(unsigned int)(uintptr_t)(high) << 32) | (unsigned int)(uintptr_t)(low))
#define __PAIR32__(high, low) \
    (((unsigned int)(unsigned short)(uintptr_t)(high) << 16) | (unsigned short)(uintptr_t)(low))

/* ---- CPU flags of 32-bit shifts and subtractions and of 8-bit additions ---- */
#define __CFSHL__(x,y) ((int)(((uint32_t)(x) >> (32 - (y))) & 1))
#define __CFSHR__(x,y) ((int)(((uint32_t)(x) >> ((y) - 1)) & 1))
#define __CFADD__(x,y) ((uint8_t)(x) + (uint8_t)(y) > 0xFF)
#define __OFSUB__(x,y) ((int)((((uint32_t)(x) ^ (uint32_t)(y)) & ((uint32_t)(x) ^ ((uint32_t)(x) - (uint32_t)(y)))) >> 31))

/* pseudo-pole reprezentujici obsah zasobniku pri primem/absolutnim
   pristupu (STACK[n]) - jen pro syntakticky preklad. */
extern int DECOMP_STACK_STUB[0x8000];
#define STACK DECOMP_STACK_STUB

/* CPU flagy a _EBP jako pseudo-registr - vysledek vyrazu s vedlejsimi
   ucinky na priznaky/ukazatel zasobnikoveho ramce, zde jen stub. */
extern int _CF, _ZF, _SF, _OF, _PF;
extern void *_EBP;

typedef struct { unsigned char b[16]; } _OWORD;

#if defined(_MSC_VER)
/* MSVC nema nativni 128bitovy typ A NAVIC bere "__int128" jako rezervovane
   (byt nepodporovane) klicove slovo - nejde ho ani pouzit jako jmeno
   typedefu. split.py proto v generovanem kodu VSECHNY vyskyty "__int128"
   prejmenuje na "hr_int128_t" - tenhle typedef je pak jeho realna definice.
   Protoze struct se neprevede implicitne na int, split.py zaroven obaluje
   kazde HOLE predani takove promenne jako argumentu volani do LODWORD(...).
   Pokud i presto narazis na chybu "argument nekompatibilni s int" u
   nejakeho hr_int128_t, oznac mi presny soubor+radek. */
/* wave 185: the variables of this type are 16-byte stack blocks reached by
   offset (WORD5, HIDWORD, (char *)&x + 14, frame fields); as a uint64_t the
   upper half lay in the neighbouring locals. */
typedef struct { uint64_t lo, hi; } hr_int128_t;
#else
/* GCC/Clang maji __int128 jako vestavany typ - hr_int128_t je na nej jen alias. */
typedef __int128 hr_int128_t;
#endif

/* close(handle): Watcom CRT - deklarace chybela v puvodnim vystupu. */
extern int close(int);
extern void _terminate(void);

/* ---- primy pristup do pameti (MEMORY[adresa]) ----
   V originale jde o cely 32bit adresni prostor DOS4GW; pro ucely prekladu
   (ne behu) je nahrazen fiktivnim polem. Skutecna semantika (BIOS tick
   pri 0x46C apod.) se dorezi az pri realne portaci. */
extern int DECOMP_MEMORY_STUB[0x40000];
#define MEMORY DECOMP_MEMORY_STUB

/* ---- nedekodovane/nerekonstruovane skoky ----
   JUMPOUT(adr) = dekompilator nedokazal prevest control-flow na strukturu.
   Stub jen zaznamena adresu, functions with JUMPOUT must be looked up by hand in the disassembly. */
static inline void DECOMP_JUMPOUT_STUB(unsigned int addr) { (void)addr; }
#define JUMPOUT(addr) DECOMP_JUMPOUT_STUB(addr)

/* ---- pseudo-registry / DOS4GW segmentove intrinsics ----
   Pouzity jen ojedinele (FPU inicializace apod.) - stub hodnoty. */
extern int __DS__, __ES__, __CS__, __SS__, __FS__, __GS__;
extern void *_EBP_STUB;
static inline void _enable(void) {}
static inline void _disable(void) {}
static inline void *_GETDS_STUB(void) { return (void*)0; }
#define _GETDS _GETDS_STUB

/* ---- MSVC/Watcom intrinsics (port I/O, GS-segmentovy pristup, flagy) ----
   The port has no I/O ports or GS segment: VGA, timer and keyboard go through
   src/port, these stay inert. */
/* MSVC bere tyto nazvy jako sve vlastni vestavene intrinsiky (nejdou
   predefinovat) - split.py proto v generovanem kodu VSECHNY vyskyty
   __readgsbyte/__outbyte/... prejmenuje na hr_readgsbyte/hr_outbyte/...
   nize je jejich realna (stub) definice. */
static inline void hr_outbyte(int port, unsigned char data) { (void)port; (void)data; }
static inline unsigned char hr_inbyte(int port) { (void)port; return 0; }
static inline unsigned int hr_readeflags(void) { return 0; }
static inline void hr_writeeflags(unsigned int v) { (void)v; }
static inline unsigned int hr_getcallerseflags(void) { return 0; }
static inline void hr_debugbreak(void) {}
static inline unsigned char hr_readgsbyte(unsigned int off) { (void)off; return 0; }
static inline unsigned short hr_readgsword(unsigned int off) { (void)off; return 0; }
static inline void hr_writegsbyte(unsigned int off, unsigned char v) { (void)off; (void)v; }
static inline void hr_writegsword(unsigned int off, unsigned short v) { (void)off; (void)v; }
static inline void hr_writegsdword(unsigned int off, unsigned int v) { (void)off; (void)v; }
static inline void hr_addgsword(unsigned int off, unsigned short v) { (void)off; (void)v; }

#endif /* DECOMP_COMPAT_H */
