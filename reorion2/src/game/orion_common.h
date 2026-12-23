#ifndef ORION_COMMON_H
#define ORION_COMMON_H

/* Pri includovani z C++ (napr. .cpp wrapper volajici GameMain_10057)
   potrebuji tyto deklarace C linkage, jinak se nenajdou symboly
   z .c souboru prelozenych jako C. */
#ifdef __cplusplus
extern "C" {
#endif

#include "decomp_compat.h"
#include "orion_structs.h"

#pragma pack(push, 1)
typedef struct
{
    char    name[19];   // puvodne byte_199699 (slot 0) / byte_1996BE[37*n] (sloty 1-9) / byte_19980B (slot 10)
    int16_t misc[9];    // rest of the 37-byte slot record; the code only copies it
} TypeSaveSlotInfo_199699;
#pragma pack(pop)
//static_assert(sizeof(SaveSlotInfo) == 37, "SaveSlotInfo musi mit 37 bajtu");

// ==== int386x VESA/DPMI register block, 52 bytes ====
// IDA decompiled the VESA-mode-set helpers (sub_145FD2/sub_1460C1/sub_1461F0)
// with this ~50-byte stack buffer split into a short `char v1[]` plus several
// separate locals (v2/v3/... at [ebp-2Ch]/[ebp-24h]/[ebp-1Eh]...). Those locals
// are really FIELDS of this one block, which `dword_1BB8F4 = (int)&block` hands
// to int386x. The functions zero the whole block with a 0x32 (50-byte) memset,
// so the C buffer has to cover all of them (otherwise memset32 — real since
// wave 22k — overflows the undersized array and trips MSVC /RTC). Modeled as a
// struct so the fields sit at their true offsets; only the ones actually used
// are named. int386x is a no-op stub in the port, so contents don't drive
// behaviour, but the layout must still be correct.
#pragma pack(push, 1)
typedef struct Int386xRegs
{
    char    reserved0[20];
    int     f20;      // +20 (sub_1461F0)
    int     f24;      // +24 (sub_1461F0)
    int     status;   // +28 (all three; low byte is the VESA AL==0x4F success code)
    char    reserved32[2];
    int16_t f34;      // +34 (all three)
    char    reserved36[16]; // pad to 52 bytes (>= the 0x32 memset)
} Int386xRegs;
#pragma pack(pop)

// ==== AIL (Miles Sound System) sample handle, 2196 bytes ====
// The decompiler treats sample handles as plain `int`, but they are pointers to
// this heap struct: allocated in slots of 2196 bytes by sub_157610, and
// dereferenced at fixed offsets (e.g. +0x850 = EOS callback). Only the fields
// touched so far are named; the rest stays reserved and is filled in as more
// AIL functions are decoded. Access sites are being retyped from
// *(_DWORD*)(handle + off) to struct members progressively.
#pragma pack(push, 1)
typedef struct AilSample
{
    // Vlna 26 pokr. 16: prvnich 48 bajtu pojmenovano podle VEREJNE hlavicky
    // Miles Sound System (MSS.H, struct SAMPLE) - stav samplu a kruhovy buffer
    // se dvema polozkami. Zdroj jmen: https://github.com/domz1/SourceFlyFF
    // (Program/_Common/mss.h). Prevzata jsou JEN jmena a semantika, ne kod.
    // Offsety sedi na to, co je namerene z originalu v dosboxu.
    int  driver;               // +0   zpetny ukazatel na DIG_DRIVER (32bit!)
    int  status;               // +4   SMP_FREE 1 / SMP_DONE 2 / SMP_PLAYING 4 / SMP_STOPPED 8
    int  buf_data[2];          // +8,  +12  buf[i].data  - ukazatele na PCM
    int  buf_len[2];           // +16, +20  buf[i].len   - delka dat
    int  buf_pos[2];           // +24, +28  buf[i].pos   - kolik uz mixer prectl
    int  buf_done[2];          // +32, +36  buf[i].done  - priznak "dohrano"
    int  head;                 // +40  posouva MIXER, kdyz buffer dohraje (sub_162000)
    int  tail;                 // +44  posouva AIL_sample_buffer_ready (sub_157B90)
    int  n_buffers;            // +48  pocet bufferu v kruhu (MSS default 2)
    char reserved_52[2072];    // +52 .. +2123
    int  eob_callback;         // +2124 (0x84C)  AIL_register_EOB_callback (sub_1579D0)
    int  eos_callback;         // +2128 (0x850)  AIL_register_EOS_callback (sub_1579F0)
    char reserved_2132[32];    // +2132 .. +2163
    int  field_2164;           // +2164  sub_1580A3 clears to 0
    int  data_ptr;             // +2168  sub_1580A3: pointer into the loaded file data
    char reserved_2172[8];     // +2172 .. +2179
    int  field_2180;           // +2180  sub_1580A3: a3 (loop/param)
    int  field_2184;           // +2184  sub_1580A3: (a3 == -1) flag
    int  status_2188;          // +2188  sub_1580A3: 1 = ready, -1 = invalid/missing data
    char reserved_2192[4];     // +2192 .. +2195  (total 2196)
} AilSample;
#pragma pack(pop)

// ==== State/settings block 0x199BDC..0x199E05 (553 bytes) - wave 18. ====
// Extracted from ~52 individual IDA globals into one packed struct so the
// original contiguous memory layout is preserved and the region is easier to
// navigate. Member names keep the absolute address (e.g. b_199CAE = language
// byte at 0x199CAE). Old symbol names stay valid through the #define macros
// below, so existing decompiled code compiles unchanged. reserved_* are gaps
// (unmapped bytes) present in the original layout.
#pragma pack(push, 1)
typedef struct
{
    char     b_199BDC;
    char     b_199BDD;
    char     b_199BDE;
    char     b_199BDF;
    char     b_199BE0;
    char     b_199BE1;
    char     b_199BE2;
    char     b_199BE3;
    char     b_199BE4;
    char     b_199BE5;
    char     b_199BE6;
    char     b_199BE7;
    char     b_199BE8;
    char     b_199BE9;
    char     b_199BEA;
    char     b_199BEB;
    char     reserved_199BEC[1];
    char     b_199BED;
    char     b_199BEE;
    char     b_199BEF;
    char     b_199BF0;
    char     b_199BF1;
    char     b_199BF2;
    char     b_199BF3;
    char     reserved_199BF4[5];
    char     b_199BF9;
    _BYTE    algn_m_199BFA[2];
    int      d_199BFC;
    int      d_199C00;
    char     b_199C04;
    int      d_199C05;
    int      d_199C09;
    int      d_199C0D;
    char     reserved_199C11[26];
    char     b_199C2B[30];
    char     b_199C49[30];
    char     b_199C67[40];
    char     b_199C8F;
    char     b_199C90;
    char     b_199C91;
    char     b_199C92;
    char     b_199C93;
    char     b_199C94;
    char     reserved_199C95[25];
    char     b_199CAE;
    char     b_199CAF;
    char     b_199CB0;
    char     b_199CB1;
    char     b_199CB2;
    char     b_199CB3;
    char     b_199CB4;
    char     b_199CB5;
    int      d_199CB6;
    int16_t  w_199CBA;
    int16_t  w_199CBC;
    int16_t  w_199CBE;
    char     reserved_199CC0[325];
} TypeStateBlock_199BDC;
#pragma pack(pop)

#define settings_199BDC stateBlock_199BDC.b_199BDC
#define byte_199BDD stateBlock_199BDC.b_199BDD
#define byte_199BDE stateBlock_199BDC.b_199BDE
#define byte_199BDF stateBlock_199BDC.b_199BDF
#define byte_199BE0 stateBlock_199BDC.b_199BE0
#define byte_199BE1 stateBlock_199BDC.b_199BE1
#define byte_199BE2 stateBlock_199BDC.b_199BE2
#define byte_199BE3 stateBlock_199BDC.b_199BE3
#define byte_199BE4 stateBlock_199BDC.b_199BE4
#define byte_199BE5 stateBlock_199BDC.b_199BE5
#define byte_199BE6 stateBlock_199BDC.b_199BE6
#define byte_199BE7 stateBlock_199BDC.b_199BE7
#define byte_199BE8 stateBlock_199BDC.b_199BE8
#define byte_199BE9 stateBlock_199BDC.b_199BE9
#define byte_199BEA stateBlock_199BDC.b_199BEA
#define byte_199BEB stateBlock_199BDC.b_199BEB
#define optSoundFx_199BED stateBlock_199BDC.b_199BED
#define optSoundFxVolume_199BEE stateBlock_199BDC.b_199BEE
#define optMusic_199BEF stateBlock_199BDC.b_199BEF
#define optMusicVolume_199BF0 stateBlock_199BDC.b_199BF0
#define byte_199BF1 stateBlock_199BDC.b_199BF1
#define byte_199BF2 stateBlock_199BDC.b_199BF2
#define byte_199BF3 stateBlock_199BDC.b_199BF3
#define byte_199BF9 stateBlock_199BDC.b_199BF9
#define algn_199BFA stateBlock_199BDC.algn_m_199BFA
#define dword_199BFC stateBlock_199BDC.d_199BFC
#define dword_199C00 stateBlock_199BDC.d_199C00
#define byte_199C04 stateBlock_199BDC.b_199C04
#define dword_199C05 stateBlock_199BDC.d_199C05
#define dword_199C09 stateBlock_199BDC.d_199C09
#define dword_199C0D stateBlock_199BDC.d_199C0D
#define byte_199C2B stateBlock_199BDC.b_199C2B
#define byte_199C49 stateBlock_199BDC.b_199C49
#define byte_199C67 stateBlock_199BDC.b_199C67
#define byte_199C8F stateBlock_199BDC.b_199C8F
#define byte_199C90 stateBlock_199BDC.b_199C90
#define byte_199C91 stateBlock_199BDC.b_199C91
#define byte_199C92 stateBlock_199BDC.b_199C92
#define byte_199C93 stateBlock_199BDC.b_199C93
#define byte_199C94 stateBlock_199BDC.b_199C94
#define language_199CAE stateBlock_199BDC.b_199CAE
#define byte_199CAF stateBlock_199BDC.b_199CAF
#define difficulty_199CB0 stateBlock_199BDC.b_199CB0
#define optNumPlayers_199CB1 stateBlock_199BDC.b_199CB1
#define galaxySize_199CB2 stateBlock_199BDC.b_199CB2
#define galaxyAge_199CB3 stateBlock_199BDC.b_199CB3
#define byte_199CB4 stateBlock_199BDC.b_199CB4
#define byte_199CB5 stateBlock_199BDC.b_199CB5
#define dword_199CB6 stateBlock_199BDC.d_199CB6
#define word_199CBA stateBlock_199BDC.w_199CBA
#define word_199CBC stateBlock_199BDC.w_199CBC
#define word_199CBE stateBlock_199BDC.w_199CBE

/* ==== deklarace vsech funkci - odvozene primo z definic, aby typy
   vzdy presne sedely (puvodni Hex-Rays hlavicka byla u cca 700
   funkci s registrovymi anotacemi jen v komentari a neshodovala
   se vzdy s telem). Puvodni hlavicka je nize pro referenci v #if 0. ==== */
/* ==== deklarace vsech funkci - odvozene primo z definic. Pouzity
   je zaverny K&R styl (bez seznamu parametru): Hex-Rays u mnoha
   /funkci generuje na ruznych mistech volani
   ruzny pocet argumentu (typicky artefakt dekompilace registrovych
   parametru), takze presny prototyp by odmital jinak platny kod.
   Skutecna/plna signatura je v komentari nad kazdou deklaraci a v
   tele prislusne definice. ==== */
// plna signatura: void GameMain_10057(int argc, char** argv, int16_t *a3);
extern void GameMain_10057(int argc, char** argv, int16_t *a3);
// plna signatura: void MainGameLoop_1049B(int a1, int a2, int a3, int a4, int a5, char *a6);
void MainGameLoop_1049B(int a1, int a3, char *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int TogglePagesWithAudio_1077D(int a1, int a2, int a3, int16_t *a4);
int TogglePagesWithAudio_1077D(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *GetAutoFunction_107AF(_DWORD *result);
_DWORD *GetAutoFunction_107AF(_DWORD *result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int SetAutoFunction_107BA(int *a1);
int SetAutoFunction_107BA(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int (**CallStoredFunction_107C2(int (**result)(void)))(void);
extern int (**CallStoredFunction_107C2(int (**result)(void)))(void);
// plna signatura: int InitRandomSeed_107CA();
extern int InitRandomSeed_107CA();
// plna signatura: void ParseCommandLine_107E6(int argCount_a1, char** argValues_a2);
extern void ParseCommandLine_107E6(int argCount_a1, char** argValues_a2);
// plna signatura: int sub_10A0E(char *a1, char *a2);
int sub_10A0E(char *a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int CheckGameFiles_10A72();
extern int CheckGameFiles_10A72();
// plna signatura: int LoadLanguageSetting_10C2F();
extern int LoadLanguageSetting_10C2F();
// plna signatura: _BYTE *AllocGameTables_10CB5(int a1, int a2);
_BYTE *AllocGameTables_10CB5(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char LoadGame_10E2F(int a1, int a2, int a3, int a4);
extern char LoadGame_10E2F(int16_t a1, int a4);
// plna signatura: void SaveGame_1160B(int a1, int a2, int a3, int a4);
extern void SaveGame_1160B(int16_t a1, int a4);
// plna signatura: char sub_11BE4();
extern char sub_11BE4();
// plna signatura: char LoadSettingsFile_11C39(int a1);
extern char LoadSettingsFile_11C39();
// plna signatura: void ReadSaveSlotInfo_11C83(int a1);
void ReadSaveSlotInfo_11C83(int a1);   /* vlna 111: spillnuty registrovy argument (pole 10 dwordu volajiciho) */
// plna signatura: char sub_11E04(int a1);
extern char sub_11E04();
// plna signatura: int sub_11E56(int a1);
extern int sub_11E56();
// plna signatura: int ReadSaveSettings_11EAE( int a1, int a2);
extern int ReadSaveSettings_11EAE(int16_t a1, int a2);
// plna signatura: int ExtractSaveSettings_11F11( int a1, int a2);
extern int8_t ExtractSaveSettings_11F11(int16_t a1, int a2);
// plna signatura: int8_t GetSaveGameType_11FCC( int a1);
extern int8_t GetSaveGameType_11FCC(int16_t a1);
// plna signatura: char sub_1202D();
extern char sub_1202D();
// plna signatura: void LoadSettings_12030();
extern void LoadSettings_12030();
// plna signatura: int64_t GetGameModeName_12175();
extern int64_t GetGameModeName_12175();
// plna signatura: int sub_121F0();
extern int sub_121F0();
// plna signatura: char LoadOrResetSettings_12227();
extern char LoadOrResetSettings_12227();
// plna signatura: void ClearShips_12268();
extern void ClearShips_12268();
// plna signatura: char sub_122CC();
extern char sub_122CC();
// plna signatura: void sub_123CE();
extern void sub_123CE();
// plna signatura: int ClearColonies_1241A();
extern int ClearColonies_1241A();
// plna signatura: void InitNewGame_12479(int a1, int a2, int a3, int a4, int a5, int a6);
// vlna 79: rekonstruovano z asm, registrove argumenty - viz orion_part_01.c
extern void InitNewGame_12479();
// plna signatura: unsigned int InitMainScreenState_1279F(int a1);
extern unsigned int InitMainScreenState_1279F();
// plna signatura: int InitDefaultSettings_127E1();
extern int InitDefaultSettings_127E1();
// plna signatura: int WriteSettings_12937();
extern int WriteSettings_12937();
// plna signatura: void sub_12983(int16_t *a1);
void sub_12983(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12D75(int a1, int a2, int a3);
extern int sub_12D75(int a1, int a2, int8_t a3);
// plna signatura: int sub_12E08( int a1, int a2);
extern int sub_12E08();
// plna signatura: void LoadLeaders_1307F();
extern void LoadLeaders_1307F();
// plna signatura: int sub_13174(int a1, int a2, int16_t *a3);
int sub_13174(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int LoadMainScreenGraphics_131C2(int16_t *a1);
int LoadMainScreenGraphics_131C2(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int LoadRaceStrings_13652();
extern int LoadRaceStrings_13652();
// plna signatura: int16_t ProcessTurn_136B3( int a1, int a2, int a3, int a4, int16_t *a5, int a6);
int16_t ProcessTurn_136B3(int a2, int16_t *a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AutoSave_13822(int a1, int a2, int a3, int a4);
extern void AutoSave_13822();
// plna signatura: int EndTurn_13870( int a1, int a2, int a3, int a4, int a5, int16_t *a6, int a7);
int EndTurn_13870(int a3, int16_t *a6, int a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int FindSurvivingPlayer_139E8();
extern int FindSurvivingPlayer_139E8();
// plna signatura: int64_t CreateColony_13A3D( int a1, int a2, int a3);
extern int64_t CreateColony_13A3D(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_13FA7( int a1, int a2);
extern int sub_13FA7(int16_t a1, int16_t a2);
int sub_13FB8(int16_t a1, int16_t a2);
// plna signatura: void sub_13FD9( int a1, unsigned int a2);
extern void sub_13FD9();
// plna signatura: void RemoveColonyBuilding_145EA( int a1, unsigned int a2, int a3);
extern void RemoveColonyBuilding_145EA(int16_t a1, int16_t a2);
// plna signatura: int PlaySoundEffect_147D7(int a1);
extern int PlaySoundEffect_147D7();
// plna signatura: int sub_147E7( int a1);
extern int sub_147E7(int16_t a1);
// plna signatura: void sub_1487A( int a1);
extern void sub_1487A(int16_t a1);
// plna signatura: int sub_14915(int a1);
extern int sub_14915();
// plna signatura: int sub_149D5( int a1, int a2);
extern int sub_149D5(int16_t a1, int16_t a2);
// plna signatura: unsigned int sub_14A27();
extern unsigned int sub_14A27();
// plna signatura: int AntaranMessageScreen_14AAC( int a1, int16_t *a2);
int AntaranMessageScreen_14AAC( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawAntaranMessageScreen_14BFD();
extern int DrawAntaranMessageScreen_14BFD();
// plna signatura: int16_t LoadAntaranRoom_14C83();
extern int16_t LoadAntaranRoom_14C83();
// plna signatura: char GetAntaranMessage_14D7C( int a1);
extern char GetAntaranMessage_14D7C(int16_t a1);
// plna signatura: void PlayFinaleAnimation_14DF7(int a1, int a2, int a3);
extern void PlayFinaleAnimation_14DF7();
// plna signatura: int16_t sub_15085( int a1);
extern int16_t sub_15085(int16_t a1);
// plna signatura: void DrawFinaleFrame_150E5(int a1, int a2, int a3, int a4);
extern void DrawFinaleFrame_150E5();
// plna signatura: int sub_150FB(int result);
extern int sub_150FB();
// plna signatura: void CouncilScreen_15239(int16_t *a1);
void CouncilScreen_15239(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void CouncilWaitForClick_153A0();
extern void CouncilWaitForClick_153A0();
// plna signatura: void DrawCouncilScreen_15421();
extern void DrawCouncilScreen_15421();
// plna signatura: void CouncilSession_156D4(int a1);
extern void CouncilSession_156D4();
// plna signatura: int sub_15B90( unsigned int a1);
extern int16_t sub_15B90(uint8_t a1);
// plna signatura: void ShowCouncilResult_15BE9();
extern void ShowCouncilResult_15BE9();
// plna signatura: int sub_15DF8();
extern int sub_15DF8();
// plna signatura: void sub_15EBC();
extern void sub_15EBC();
// plna signatura: _BOOL2 sub_16021( int a1, int a2, int a3);
extern _BOOL2 sub_16021(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_161E4( unsigned int a1, unsigned int a2);
extern void sub_161E4(uint8_t a1, uint8_t a2);
// plna signatura: void CouncilVoteDialog_1633C();
extern void CouncilVoteDialog_1633C();
// plna signatura: int16_t CouncilAcceptRulingDialog_1660B(int16_t *a1);
int16_t CouncilAcceptRulingDialog_1660B(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int CheckCouncilMeeting_168AF(int16_t *a1);
int CheckCouncilMeeting_168AF(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char DrawCouncilVotes_1695A();
extern char DrawCouncilVotes_1695A();
// plna signatura: int16_t CouncilRulingScreen_169C9(int16_t *a1);
int16_t CouncilRulingScreen_169C9(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void CouncilRaceSpeech_16A3F( int a1, int a2, int16_t *a3);
void CouncilRaceSpeech_16A3F( int16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawCouncilRulingScreen_16AD2(int16_t *a1);
void DrawCouncilRulingScreen_16AD2(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *GetRandomCouncilMessage_16BFC();
_DWORD *GetRandomCouncilMessage_16BFC();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DiplomacyScreen_16C4E( int a1, int16_t *a2);
void DiplomacyScreen_16C4E( char a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawDiplomacyScreen_16F00(int a1, int a2, int a3, int a4);
extern int DrawDiplomacyScreen_16F00();
// plna signatura: int16_t sub_17227( int a1, int a2, int a3, int16_t *a4);
int16_t sub_17227( int16_t a1, int16_t a2, char a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DiplomacyMenuLoop_1758C(int16_t *a1);
void DiplomacyMenuLoop_1758C(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_17847( int a1, int a2, _BYTE *a3);
_BOOL1 sub_17847( int16_t a1, int16_t a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ConfirmDeclareWar_179F4(int16_t *a1);
int16_t ConfirmDeclareWar_179F4(int16_t a1, int16_t a2);   /* wave 183: eax, edx, edi; vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *PlayDiplomatAnimation_17B51();
void *PlayDiplomatAnimation_17B51();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int OpenDiplomatGreetingAnim_17BB2(int a1, int a2, int a3, int a4);
extern int OpenDiplomatGreetingAnim_17BB2(int16_t a1, int a4);
// plna signatura: int ShowDiplomatGreeting_17C07(void);
int ShowDiplomatGreeting_17C07(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawDiplomatGreeting_17D1D();
extern int DrawDiplomatGreeting_17D1D();
// plna signatura: void ProposeTreatyMenu_17D5B( int a1, int a2);
extern void ProposeTreatyMenu_17D5B(int16_t a1, int16_t a2);
// plna signatura: void BreakTreatyMenu_180D4( int a1, int a2);
extern void BreakTreatyMenu_180D4(int16_t a1, int16_t a2);
// plna signatura: void ApplyBreakTreaty_18309( int a1, int a2, unsigned int a3, int16_t *a4);
void ApplyBreakTreaty_18309( int16_t a1, int16_t a2, uint16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void FormatSurrenderedMessage_18560();
void FormatSurrenderedMessage_18560(int16_t a1);   /* wave 182 */
int FormatDeclaredWarMessage_18596(int16_t a1);
extern int FormatDeclaredWarMessage_18596(int16_t a1);
// plna signatura: void FormatGiftMessage_185BD( int a1, int a2, int a3);
extern void FormatGiftMessage_185BD(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void FormatDemandMessage_186D3( int a1, int a2, int a3);
void FormatDemandMessage_186D3(int16_t a1, int16_t a3, int16_t a4);   /* wave 182 */
// plna signatura: void sub_1883A(int a1, unsigned int a2);
extern void sub_1883A(int16_t a1, int16_t a2);
// plna signatura: char sub_188E0(int a1, int a2, unsigned int a3, int a4);
extern char sub_188E0(int a1, int16_t a3, int16_t a4);
// plna signatura: char sub_189EC( unsigned int a1);
extern char sub_189EC();
// plna signatura: int FormatTradeOfferMessage_18A97(int a1, int a2, int a3);
int FormatTradeOfferMessage_18A97(int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 182 */
// plna signatura: int FormatTechRequestMessage_18AE2();
int FormatTechRequestMessage_18AE2(int16_t a1, int16_t a2, int16_t a3);   /* wave 182 */
int FormatExchangeAgreedMessage_18B27(void);
extern int FormatExchangeAgreedMessage_18B27(void);
int FormatExchangeRefusedMessage_18B3E(void);
extern int FormatExchangeRefusedMessage_18B3E(void);
// plna signatura: void sub_18B79(int a1, int a2);
void sub_18B79(int16_t a1, int16_t a2);   /* wave 183: eax, edx */
// plna signatura: void sub_194C5(int a1, int a2);
void sub_194C5(int16_t a1, int16_t a2);   /* wave 183: eax, edx */
// plna signatura: void DiplomacyWaitForClick_19919(int16_t *a1);
void DiplomacyWaitForClick_19919(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_19997(int a1, int a2, unsigned int a3);
extern int16_t sub_19997(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_19B78( int a1, unsigned int a2, int a3, int a4, int a5);
extern uint16_t sub_19B78(uint16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: int sub_19D5F(int a1, int a2, _WORD *a3, int a4);
int sub_19D5F(int16_t a1, int16_t a2, _WORD *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DiplomacyChoiceList_19DE8( int a1, int a2, int a3, int a4);
extern int DiplomacyChoiceList_19DE8(int16_t a1, int a2, int8_t a3, int a4);
// plna signatura: int DiplomacyPagedList_19F26( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, hr_int128_t a18, int64_t a19, int64_t a20, int64_t a21, int a22, int a23, int a24, int64_t a25);
int DiplomacyPagedList_19F26(int16_t a1, int a2, int a3, char *a4, int16_t a5, char a6);   /* wave 183: eax, edx, ebx, ecx + 2 stack */
// plna signatura: int ChooseSystemOffer_1A1FD( int a1, int a2, int a3, int a4);
extern int16_t ChooseSystemOffer_1A1FD(int16_t a1, int16_t a2, int16_t a3, uint16_t a4);
// plna signatura: void DrawChooseSystemOffer_1A42D(int a1, int a2, int a3, int a4, int a5);
extern void DrawChooseSystemOffer_1A42D();
// plna signatura: void sub_1A44D( int a1, int a2, unsigned int a3, _WORD *a4, int a5);
void sub_1A44D( int16_t a1, int a2, uint16_t a3, _WORD *a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1A507(int16_t *a1, int a2);
int sub_1A507(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1ABBE( int a1, int a2);
extern int sub_1ABBE(int16_t a1, int16_t a2);
// plna signatura: int AskAcceptExchange_1AC12(int16_t *a1);
int16_t AskAcceptExchange_1AC12(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1AEB5( int a1, int a2);
extern void sub_1AEB5(int16_t a1, int16_t a2);
// plna signatura: int sub_1AFA0(__int16 a1, __int16 a2);
extern int sub_1AFA0(__int16 a1, __int16 a2);
// plna signatura: int sub_1AFA6( int a1, int a2, int16_t *a3, int a4);
int sub_1AFA6(int a1, int8_t a2, int a4);
// plna signatura: int sub_1B06B( int a1, int a2, unsigned int a3, int16_t *a4);
int16_t sub_1B06B( int16_t a1, int16_t a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AskAcceptCounterOffer_1B1A7(int a1, int a2, unsigned int a3);
extern int AskAcceptCounterOffer_1B1A7(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_1B35A( int a1, int a2);
extern int16_t sub_1B35A(int16_t a1, int16_t a2);   /* wave 183: returns ax */
// plna signatura: int AskAcceptDemand_1B3B5( int a1, int a2, int a3, int a4);
extern int16_t AskAcceptDemand_1B3B5(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_1B487( int a1, int a2, int a3, int a4, int a5);
extern void sub_1B487(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_1B5B8( int a1, int a2, int a3, int a4, int a5, int a6, _WORD *a7);
void sub_1B5B8( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, _WORD *a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1B724( int a1, int a2, int a3, int a4, int16_t *a5);
void sub_1B724( int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL2 sub_1B7FB();
extern _BOOL2 sub_1B7FB();
// plna signatura: int OpenDiplomatAnimation_1B881(int a1);
extern int OpenDiplomatAnimation_1B881(int16_t a1);
// plna signatura: void DrawDiplomatPortrait_1B92E(int16_t *a1);
void DrawDiplomatPortrait_1B92E(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
uint16_t NegotiateOffer_1BD5B(int16_t a1, int16_t a2);   /* wave 184: rewritten from asm, returns esi */
// plna signatura: void sub_1C417( int a1, int a2);
extern int16_t sub_1C417(int16_t a1, int16_t a2);
// plna signatura: int ChooseStarSystem_1C479( int a1, int a2, int a3);
extern int ChooseStarSystem_1C479(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void DrawStarSystemChoice_1C7E8(int a1, int a2, int a3, int a4, int a5);
extern void DrawStarSystemChoice_1C7E8();
// plna signatura: void sub_1C873( int a1);
extern void sub_1C873();
// plna signatura: void sub_1C8D9( int a1, int a2);
extern void sub_1C8D9(int16_t a1, int16_t a2);
int sub_1CA7C(int16_t a1, int16_t a2, _WORD *a3, int16_t *a4, int a5);   /* wave 184: returns the owner */
// plna signatura: void ChooseTechTrade_1CB4D(int a1, int a2);
extern void ChooseTechTrade_1CB4D(int16_t a1, int16_t a2);
int sub_1CFB1(int16_t a1, int16_t a2, int16_t *a3, int16_t *a4, int16_t *a5);   /* wave 184: dead code in the original */
// plna signatura: void ConfirmSurrender_1D0F8(int16_t *a1);
int16_t ConfirmSurrender_1D0F8(int16_t a1, int16_t a2);   /* wave 183: eax, edx, edi; vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int OfferMoneyDialog_1D237( int a1, int a2, int a3);
extern int16_t OfferMoneyDialog_1D237(int16_t a1, int16_t a2, char a3);
// plna signatura: int16_t FormatDiplomacyMessage_1D565( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, char *a24, int a25, int a26, int a27, int a28);
int16_t FormatDiplomacyMessage_1D565(int16_t msg, int16_t player, uint8_t other, char *out);   /* wave 183: register arguments */
// plna signatura: char *sub_1DE17(_BYTE *a1);
char *sub_1DE17(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void NetDiplomacyScreen_1DEF8(int16_t *a1);
void NetDiplomacyScreen_1DEF8(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1ED17(int16_t *a1);
void sub_1ED17(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1ED9C( int a1, int a2, int16_t *a3);
void sub_1ED9C( int16_t a1, char a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1EDE9( int a1, int a2, int a3, unsigned int a4, int16_t *a5);
void sub_1EDE9( int16_t a1, int16_t a2, int a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_1EF5B( int a1, int a2, int a3, int a4);
extern char sub_1EF5B();
// plna signatura: int sub_1F0BC(int a1, int a2, int a3, int a4);
extern int sub_1F0BC();
// plna signatura: int sub_1F12F(int a1, int a2, int16_t *a3);
int sub_1F12F(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_1F17D();
extern char sub_1F17D();
// plna signatura: char sub_1F230(int a1, unsigned int a2, int a3, int a4);
extern char sub_1F230(int a1, int16_t a2, int a4);
int ShowWaitingForPlayer_1F34B(int16_t a1);
extern int ShowWaitingForPlayer_1F34B(int16_t a1);
// plna signatura: void DiplomacyOptionsMenu_1F37C(int a1, int a2, int a3, int16_t *a4);
void DiplomacyOptionsMenu_1F37C(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void SetDiplomacyListHelp_1FC13( int a1, int a2);
extern void SetDiplomacyListHelp_1FC13(int16_t a1, int a2);
// plna signatura: int SetDiplomacyScreenHelp_1FD06( int a1);
extern int SetDiplomacyScreenHelp_1FD06(int16_t a1);
// plna signatura: void sub_1FD80();
extern void sub_1FD80();
// plna signatura: void sub_1FEF5();
extern void sub_1FEF5();
// plna signatura: void sub_1FFED();
extern void sub_1FFED();
// plna signatura: char sub_200C3(int16_t *a1, int a2, int a3, int a4);
char sub_200C3(int16_t *a1, int16_t a2, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_20162( int a1);
extern _BOOL1 sub_20162(int16_t a1);
// plna signatura: int sub_201A4();
extern int sub_201A4();
// plna signatura: int sub_201F9();
extern int sub_201F9();
// plna signatura: int sub_2023F();
extern int sub_2023F();
// plna signatura: int sub_2027E(int a1);
extern int sub_2027E(int16_t a1);
// plna signatura: int ShowEventScreen_2031D();
extern int ShowEventScreen_2031D();
// plna signatura: _DWORD *LoadEventPicture_203CB( int a1);
_DWORD *LoadEventPicture_203CB( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_20400(int16_t *a1);
void sub_20400(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawEventScreen_20460();
extern int DrawEventScreen_20460();
// plna signatura: int16_t LoadEventsBackground_20538();
extern int16_t LoadEventsBackground_20538();
// plna signatura: void UpdateRandomEvents_206A2(int a1);
extern void UpdateRandomEvents_206A2();
// plna signatura: void ShowEventMessage_21371(int a1, int a2);
extern void ShowEventMessage_21371(int16_t a1, int16_t a2);
// plna signatura: char FormatEventMessage_21B6D( hr_int128_t a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, hr_int128_t a10, int64_t a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int64_t a25);
char FormatEventMessage_21B6D(int16_t a1, int16_t a2, int16_t a3, int a4, int s1, int16_t s2, int16_t s3, int16_t s4, int16_t s5, int16_t s6, int16_t s7, int16_t s8, int16_t s9, char *out);   /* wave 183 */
// plna signatura: int sub_2223D( int a1);
extern int sub_2223D(int16_t a1);
// plna signatura: void StartRandomEvent_2230A( int a1);
extern void StartRandomEvent_2230A();
int16_t sub_22D57(char a1);   /* wave 184: returns the chosen player or -1 */
// plna signatura: int16_t sub_22F5C( int a1);
extern int16_t sub_22F5C(int16_t a1);
// plna signatura: int sub_230B6( int a1);
extern int16_t sub_230B6(int16_t a1);
int16_t sub_2310C(int16_t a1);   /* wave 184: returns the colony */
int16_t sub_231B4(int16_t a1);   /* wave 184: returns the colony */
int16_t sub_2325E(int16_t a1);
int16_t sub_232BB(int16_t a1);
// plna signatura: int sub_2332C(int a1, int a2, int a3);
extern int sub_2332C();
// plna signatura: char sub_233AB( int result);
extern char sub_233AB(char result);
// plna signatura: char sub_233B8( int result);
extern char sub_233B8(char result);
// plna signatura: char sub_233C5( int result);
extern char sub_233C5(char result);
// plna signatura: char sub_233D2( int result, int a2);
extern char sub_233D2(char result, int16_t a2);
// plna signatura: char sub_233E6( int result, int a2);
extern char sub_233E6(char result, int16_t a2);
// plna signatura: bool IsEvent9Active_233FA();
extern bool IsEvent9Active_233FA();
// plna signatura: bool IsEvent25AtColony_2341E( int a1);
extern bool IsEvent25AtColony_2341E(int16_t a1);
// plna signatura: bool sub_2346E( int a1);
extern bool sub_2346E(int16_t a1);
// plna signatura: bool IsEvent16AtColony_234B8( int a1);
extern bool IsEvent16AtColony_234B8(int16_t a1);
// plna signatura: bool sub_234E5();
extern bool sub_234E5();
// plna signatura: bool IsEvent17AtColony_23509( int a1);
extern bool IsEvent17AtColony_23509(int16_t a1);
// plna signatura: bool sub_23536( int a1);
extern bool sub_23536(int16_t a1);
// plna signatura: void sub_23563();
extern void sub_23563();
// plna signatura: void sub_23780( int a1);
extern void sub_23780(int16_t colonyId);
// plna signatura: void sub_23833( int a1);
extern void sub_23833(int16_t colonyId);
void sub_238A8(int16_t colonyId, uint16_t *populationLost, uint16_t *buildingsLost);
// plna signatura: int sub_23988( int a1, int a2);
extern int sub_23988(int16_t a1, int16_t a2);
// plna signatura: int sub_239E8( int a1, int a2);
extern int sub_239E8(int16_t a1, int16_t a2);
int16_t PickRandomColonyStar_23A5F();
// plna signatura: int sub_23B28( int a1);
extern int16_t sub_23B28(int16_t a1);
// plna signatura: int16_t GetColonyResearch_23B64( int a1);
extern int16_t GetColonyResearch_23B64(int16_t a1);
int sub_23B7D(int a1);   /* wave 184: random pick */
int16_t PickRandomPlayerStar_23BEC(int16_t a1);   /* wave 184: random pick */
int sub_23CA1(int16_t a1);   /* wave 184: random pick, no caller */
int PickRandomShip_23CED(int16_t a1);   /* wave 184: random pick */
// plna signatura: int PickRandomColony_23D44( int a1);
extern int16_t PickRandomColony_23D44(int16_t a1);
int16_t sub_23DA0(int16_t a1);
// plna signatura: bool IsColonyResearchBlocked_23DFE( int a1);
extern bool IsColonyResearchBlocked_23DFE(int16_t a1);
// plna signatura: int GetColonyEvent_23E60( int a1);
extern int16_t GetColonyEvent_23E60(int16_t a1);
// plna signatura: void EndColonyEvents_2401F( int a1);
extern void EndColonyEvents_2401F(int16_t a1);
// plna signatura: bool IsEvent25AtStar_242CF( int a1);
extern bool IsEvent25AtStar_242CF(int16_t a1);
// plna signatura: int GetStarEvent_242FC( int a1);
extern int16_t GetStarEvent_242FC(int16_t a1);
// plna signatura: int16_t sub_2448F( int a1);
extern int16_t sub_2448F(int16_t a1);
// plna signatura: int sub_24511();
extern int sub_24511();
// plna signatura: void sub_245C4();
extern void sub_245C4();
// plna signatura: int16_t sub_245FD(int16_t *a1);
int16_t sub_245FD(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int PlayMusic_24677(int result, int a2, int a3);
extern int PlayMusic_24677(int result, int16_t a2, int a3);
// plna signatura: int StopStreamMusicReset_24831();
extern int StopStreamMusicReset_24831();
// plna signatura: int PlayRandomMapMusic_2484F();
extern int PlayRandomMapMusic_2484F();
// plna signatura: int sub_2490D(int16_t *a1);
int sub_2490D(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int PlayRandomCombatMusic_2496C();
extern int PlayRandomCombatMusic_2496C();
// plna signatura: char LoadLbxMessage_249F9(char *a1, int a2, char *a3, int a4);
char LoadLbxMessage_249F9(char *a1, int16_t a2, char *a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char DecodeMessage_24ACA( unsigned int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int a27, int a28, int64_t a29, int a30, int a31, int a32, int a33, int a34, int a35, int a36, int a37);
char DecodeMessage_24ACA(char *bufEax, int16_t regEdx, int16_t regEbx, int16_t regEcx, int16_t s1, int16_t s2, int16_t s3, int16_t s4, int16_t s5);   /* vlna 139: skutecna signatura podle asm */
// plna signatura: void DecodeMsgPlayer_24D30();
int DecodeMsgPlayer_24D30(char *a1, int16_t a2, int16_t a3);   /* wave 182: text template thunk */
// plna signatura: int DecodeMsgPlayerNum_24D4C(_DWORD _p0, _DWORD _p1, _DWORD _p2, _DWORD _p3);
int DecodeMsgPlayerNum_24D4C(char *a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 182: text template thunk */
// plna signatura: void DecodeMsgPlayerStar_24D6A();
int DecodeMsgPlayerStar_24D6A(char *a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 182: text template thunk */
// plna signatura: void DecodeMsgPlayerTech_24D83();
int DecodeMsgPlayerTech_24D83(char *a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 182: text template thunk */
// plna signatura: _DWORD DecodeMsgTwoPlayersTech_24D9C( int _p0);
int DecodeMsgTwoPlayersTech_24D9C(char *a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);   /* wave 182: text template thunk */
// plna signatura: _DWORD DecodeMsgPlayerTwoTechs_24DC5( int _p0, int _p1);
int DecodeMsgPlayerTwoTechs_24DC5(char *a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);   /* wave 182: text template thunk */
// plna signatura: void DecodeMsgTwoPlayers_24DF0();
int DecodeMsgTwoPlayers_24DF0(char *a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 182: text template thunk */
// plna signatura: int DecodeMsgNum_24E08(_DWORD _p0, _DWORD _p1, _DWORD _p2);
int DecodeMsgNum_24E08(char *a1, int16_t a2, int16_t a3);   /* wave 182: text template thunk */
// plna signatura: void DecodeMsgStar_24E27();
int DecodeMsgStar_24E27(char *a1, int16_t a2, int16_t a3);   /* wave 182: text template thunk */
// plna signatura: void DecodeMsgField_24E3E();
int DecodeMsgField_24E3E(char *a1, int16_t a2, int16_t a3);   /* wave 182: text template thunk */
// plna signatura: int DecodeMsgPlain_24E54(_DWORD _p0, _DWORD _p1);
int DecodeMsgPlain_24E54(char *a1, int16_t a2);   /* wave 182: text template thunk */
// plna signatura: void DecodeMsgPlayerTechPlayer_24E73( int a1);
int DecodeMsgPlayerTechPlayer_24E73(char *a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);   /* wave 182: text template thunk */
// plna signatura: int16_t sub_24E96(int a1);
extern int16_t sub_24E96();
// plna signatura: void PlayIntro_24ED3(int16_t *a1);
void PlayIntro_24ED3(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_2518F(int a1, int a2, int16_t *a3);
void sub_2518F(int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_251EF(int16_t *a1);
int16_t sub_251EF(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool FindSimtexLbx_25259();
extern bool FindSimtexLbx_25259();
// plna signatura: void sub_252A7(int a1);
extern void sub_252A7();
// plna signatura: void sub_252D5();
extern void sub_252D5();
// plna signatura: void sub_2552D();
extern void sub_2552D();
// plna signatura: int sub_25AD2( int a1, int a2);
extern int sub_25AD2(int16_t a1, int16_t a2);
// plna signatura: void sub_25BC6();
extern void sub_25BC6();
// plna signatura: void sub_25C7C();
extern void sub_25C7C();
// plna signatura: void sub_25DF1();
extern void sub_25DF1();
// plna signatura: void sub_2670A();
extern void sub_2670A();
// plna signatura: void sub_2689D( int a1, int a2);
extern void sub_2689D(int16_t a1, int16_t a2);
// plna signatura: int sub_26BBD( int a1, int a2, int a3);
extern int16_t sub_26BBD(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_26D0D(_DWORD *a1, _DWORD *a2);
int sub_26D0D(_DWORD *a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_26D12(_DWORD *a1, _DWORD *a2);
int sub_26D12(_DWORD *a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_26D19( int a1, int a2, int16_t *a3, int a4, int a5);
void sub_26D19( int16_t a1, int16_t a2, int16_t *a3, int a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_26FBA(int16_t a1, int16_t a2);   /* wave 184: attitude */
// plna signatura: _DWORD *GetTradeableTechs_27094( int a1, int a2, unsigned int a3, unsigned int a4, char *a5, _DWORD *a6, int16_t *a7, int a8);
_DWORD *GetTradeableTechs_27094( int16_t a1, int16_t a2, unsigned int a3, unsigned int a4, char *a5, _DWORD *a6, int16_t *a7, int16_t a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_2720F( int a1, int a2);
char *sub_2720F( int16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_2736E( int a1, int a2);   /* wave 184: returns AX */
extern int16_t sub_2736E(int16_t a1, int16_t a2);
// plna signatura: int sub_27507( int a1, int a2);
extern int sub_27507(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_2755F( int a1, int a2, _WORD *a3);
int16_t sub_2755F( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_276E6( int a1, int a2, int a3);
extern int sub_276E6(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: void sub_277CF();
extern void sub_277CF();
int16_t sub_27A3D(int16_t a1);   /* wave 184: returns the chosen player */
char sub_27F26(int16_t a1);   /* wave 184: eax = ship */
char sub_27F9F(int16_t a1);   /* wave 184: eax = ship */
char sub_28168(int16_t a1);   /* wave 184: 1 = retreat */
int sub_285C6(int16_t a1);   /* wave 184: eax = owner */
int16_t sub_2864A(int16_t a1);   /* wave 184: alive enemy ships minus IsCombatUnitInStasis_3E563 ones */
// plna signatura: int sub_286E8( int a1, int a2, int a3);
extern int sub_286E8(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_28836( int a1, int a2);
extern int sub_28836(int16_t a1, int16_t a2);
int sub_2885A(int16_t a1, int16_t a2);   /* wave 184: distance in hexes */
// plna signatura: unsigned int sub_289C4( int a1, int a2, int a3, int a4, int a5);
extern int16_t sub_289C4(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int16_t sub_28EAE(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5, int16_t a6);   /* wave 184: a6 = caller esi */
// plna signatura: int sub_290DA( int a1, int a2, int a3, int a4, int a5, int a6);
extern int sub_290DA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
int16_t sub_293D8(int16_t a1);
// plna signatura: int sub_29480( int a1);
extern int16_t sub_29480(int16_t a1);
// plna signatura: int sub_294DF( int a1);
extern int16_t sub_294DF(int16_t a1);
// plna signatura: int sub_295D0( int a1);
extern int16_t sub_295D0(int16_t a1);
// plna signatura: int sub_29616();
extern int sub_29616();
// plna signatura: void sub_29790( int a1);
extern void sub_29790(int16_t a1);
void sub_29837(void);   /* wave 184: AI ship turn in tactical combat */
// plna signatura: int sub_29F1B( int a1, int a2, int a3);
extern int sub_29F1B(int16_t a1, int16_t a2, int16_t a3);
void sub_2A145(int16_t a1);
// plna signatura: int sub_2A239( int a1, int a2, int a3);
extern int sub_2A239(int16_t a1, int16_t a2, int16_t a3);
int sub_2A46A(int16_t a1);
// plna signatura: int sub_2A4E8( int a1);
extern int sub_2A4E8(int16_t a1);
int8_t sub_2A545(int16_t a1, int16_t a2);   /* wave 184: 0/1/2 range choice */
int16_t sub_2A77D(int16_t a1, uint16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t *a6, _WORD *a7, _WORD *a8, int16_t a9);
// plna signatura: int sub_2A810( int a1, int a2, int a3, int16_t *a4);
int sub_2A810( int16_t a1, int16_t a2, int16_t a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_2A9A5(int16_t a1, int16_t a2);   /* wave 184: eax = ship, edx = target */
// plna signatura: int sub_2ACF9( int a1, int a2, int a3, int *a4, int a5);
int16_t sub_2ACF9( int16_t a1, int16_t a2, int a3, int *a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL2 sub_2AED2( int a1, int a2);
extern _BOOL2 sub_2AED2();
// plna signatura: int sub_2AFA9( int a1, int *a2);
int16_t sub_2AFA9( int16_t a1, int *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_2B09E(int16_t a1, int16_t a2);   /* wave 184: returns the target */
// plna signatura: int sub_2B191( int a1, int a2);
extern int16_t sub_2B191(int16_t a1, int a2);
int16_t sub_2B1FD(int16_t a1, _WORD *a2);   /* wave 184: returns var_10 */
int16_t sub_2B7CC(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t *a5, int16_t a6);   /* wave 184: returns edi */
// plna signatura: int16_t sub_2B9E3( int a1, int a2);
extern int16_t sub_2B9E3(int16_t a1, int16_t a2);
// plna signatura: int sub_2BA5E( int a1);
extern int16_t sub_2BA5E(int16_t a1);
int16_t sub_2BB06(int16_t a1, int a2);
int16_t sub_2BBA1(int16_t a1, int a4);   /* wave 184: returns var_8 */
// plna signatura: int sub_2BE25( int a1);
extern int16_t sub_2BE25(int16_t a1);
int sub_2BF73(int a1, int16_t a2, int16_t a3);
// plna signatura: int sub_2C129( int a1, int a2);
extern int sub_2C129();
int8_t sub_2C43A(int16_t a1);   /* wave 184: combat decision */
// plna signatura: int sub_2C555();
extern int sub_2C555();
// plna signatura: void RedrawCombatScreen_2C601(int a1, int a2);
extern void RedrawCombatScreen_2C601();
// plna signatura: void DrawCombatScreen_2C6BA(int a1);
extern void DrawCombatScreen_2C6BA();
// plna signatura: int16_t DrawCombatInfoPanel_2CBCC( int a1, int a2, int a3);
extern int16_t DrawCombatInfoPanel_2CBCC(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_2D1ED( int a1, int a2, int a3, int a4);
extern int sub_2D1ED(int16_t a1, int16_t a2, int16_t a3, int a4);
int sub_2E2CD(int a1, int a2);   /* wave 184: eax = ship, edx = missile */
// plna signatura: void sub_2E98D();
extern void sub_2E98D();
// plna signatura: char sub_2EB0F( int a1, int a2, int a3, int a4);
extern char sub_2EB0F(int16_t a1, int16_t a2, uint8_t a3, uint8_t a4);
// plna signatura: void sub_2EB82( int a1, int a2, int a3, int a4);
extern void sub_2EB82(int16_t a1, int16_t a2, uint8_t a3, uint8_t a4);
// plna signatura: void sub_2EC55( int a1, int a2, int a3, int a4);
extern void sub_2EC55(int16_t a1, int16_t a2, uint8_t a3, uint8_t a4);
// plna signatura: void sub_2ED88( int a1, int a2, int a3, int a4);
extern void sub_2ED88(int16_t a1, int16_t a2, uint8_t a3, uint8_t a4);
// plna signatura: int sub_2EF51();
extern int sub_2EF51();
// plna signatura: void sub_2F172();
extern void sub_2F172();
// plna signatura: int sub_2F382();
extern int sub_2F382();
// plna signatura: int sub_2F445( int a1, int a2, int a3);
extern int sub_2F445(int16_t a1, int16_t a2, int16_t a3);
int CombatAnimationTick_2F4EE(void);   /* wave 184: combat screen redraw */
void DrawCombatUnit_30062(int a1, int16_t a2, int a3);   /* wave 184: the frame is a struct */
// plna signatura: void DrawShipInfoScreen_30631();
extern void DrawShipInfoScreen_30631();
// plna signatura: void ShipInfoScreen_31F25( int a1);
extern void ShipInfoScreen_31F25(int16_t a1);
// plna signatura: void DrawShieldArcLabels_32243();
extern void DrawShieldArcLabels_32243();
// plna signatura: void sub_32735();
extern void sub_32735();
// plna signatura: int sub_329A4( int a1, int a2, int a3);
extern int16_t sub_329A4(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_32A20( int a1, int a2);
extern int16_t sub_32A20(int16_t a1, int16_t a2);
// plna signatura: char sub_32AD1( int a1);
extern char sub_32AD1(int16_t a1);
// plna signatura: int GetCombatUnitPicture_32B26( int a1, int a2, int a3, int a4);
extern int GetCombatUnitPicture_32B26(int16_t a1, int16_t a3, int16_t a4);
// plna signatura: void sub_32D94( int a1);
extern void sub_32D94(int16_t a1);
// plna signatura: _WORD *sub_33156( int a1, _WORD *a2, _WORD *a3);
_WORD *sub_33156( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_33199( int a1, int a2);
extern int sub_33199(int16_t a1, int16_t a2);
void DrawCombatBackground_33543(void);   /* wave 184: combat map redraw */
// plna signatura: int GetCombatUnitScreenPos_339A7( int a1, int a2, int a3);
extern bool GetCombatUnitScreenPos_339A7();
int sub_33B19(int16_t a1);   /* wave 184: returns the IsInCombatView_3D259 tests (ax) */
// plna signatura: int SelectCombatUnit_33C05( int a1);
extern int SelectCombatUnit_33C05(int16_t a1);
// plna signatura: int16_t *sub_33CFA( int a1);
int16_t *sub_33CFA( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_33DC3(int16_t *a1, int a2, int a3, int a4);
int sub_33DC3(int16_t *a1, int16_t a2, uint16_t a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_33F60( int a1, int a2, int a3, int a4);
extern int sub_33F60(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_34286();
extern void sub_34286();
// plna signatura: char sub_34454( int a1, _WORD *a2, _WORD *a3);
char sub_34454( int a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetCombatUnitScreenPos_34543( int a1, _WORD *a2, _WORD *a3);
int GetCombatUnitScreenPos_34543( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_3459E(int a1, int a2);
extern void sub_3459E(int a1, int16_t a2);
// plna signatura: int sub_34921();
extern int sub_34921();
// plna signatura: void sub_34AB6();
extern void sub_34AB6();
// plna signatura: void sub_34C42(int a1, int a2);
extern void sub_34C42();
// plna signatura: void DrawCombatSliderDialog_34EC8();
extern void DrawCombatSliderDialog_34EC8();
// plna signatura: int CombatSliderDialog_34FC3( int a1, int a2, int a3, _WORD *a4);
int16_t CombatSliderDialog_34FC3( int16_t a1, int16_t a2, int a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_35251( int a1, int16_t *a2, int a3, int a4, int a5);
int16_t sub_35251( int16_t a1, int16_t *a2, int16_t a3, int16_t a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_35821( int a1, int a2, int a3, int a4);
extern int sub_35821();
// plna signatura: int sub_35C3A(int result);
extern int sub_35C3A();
// plna signatura: void sub_35C56( int a1, int a2, int a3, _WORD *a4, _WORD *a5);
void sub_35C56( int16_t a1, int16_t a2, int16_t a3, _WORD *a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_35C7F( int a1);
extern int16_t sub_35C7F(int16_t a1);
// plna signatura: int16_t sub_35CAD( int a1);
extern int16_t sub_35CAD(int16_t a1);
int sub_35D0D(int16_t a1, int16_t a2);   /* wave 184: defence value */
// plna signatura: int sub_35E0C( int a1);
extern int sub_35E0C(int16_t a1);
// plna signatura: int sub_35E6A( int a1);
extern int sub_35E6A(int16_t a1);
// plna signatura: int sub_35EAE( int a1);
extern int sub_35EAE(int16_t a1);
// plna signatura: int sub_35F0A();
extern int sub_35F0A();
// plna signatura: int sub_35F4D( int a1);
extern int16_t sub_35F4D( int16_t a1);
// plna signatura: int sub_35F7E( int a1);
extern int16_t sub_35F7E(int16_t a1);
// plna signatura: int sub_35FDA( int a1);
extern int sub_35FDA(int16_t a1);
int sub_36036(int16_t a1);
// plna signatura: int sub_3607A( int a1);
extern int sub_3607A( int16_t a1);
// plna signatura: int sub_360AA( int a1);
extern int sub_360AA(int16_t a1);
// plna signatura: int sub_36106( int a1);
extern int sub_36106( int16_t a1);
// plna signatura: int sub_36139( int a1, int a2, int16_t *a3);
int sub_36139( int16_t a1, int16_t a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_36266(int16_t a1);   /* wave 184: eax = owner */
// plna signatura: void CalcDesignCombatStats_36470(int a1);
extern void CalcDesignCombatStats_36470();
// plna signatura: int sub_366AF( int a1, int a2);
extern int sub_366AF(int16_t a1, int16_t a2);
int16_t sub_366DD(int16_t a1);   /* wave 184: attack value */
// plna signatura: int sub_3677D( int a1);
extern int sub_3677D( int16_t a1);
// plna signatura: int sub_367AE( int a1);
extern int sub_367AE( int16_t a1);
// plna signatura: int sub_367DF( int a1);
extern int sub_367DF( int16_t a1);
// plna signatura: int sub_36810( int a1, _WORD *a2, _WORD *a3, int a4, int a5, int a6, int a7);
int sub_36810( int16_t a1, _WORD *a2, _WORD *a3, uint16_t a4, int16_t a5, int16_t a6, int16_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_36A63( int a1, int a2, _WORD *a3);
int sub_36A63( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_36B46( int a1);
extern int sub_36B46(int16_t a1);
// plna signatura: int16_t sub_36B64( int a1);
extern int16_t sub_36B64(int16_t a1);
// plna signatura: int16_t sub_36BE2( int a1);
extern int16_t sub_36BE2(int16_t a1);
// plna signatura: int sub_36C60(int a1, int a2);
extern int sub_36C60(int a1, int16_t a2);
// plna signatura: int16_t sub_36C9C( int a1, int a2, int a3, int a4);
extern int16_t sub_36C9C(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_36ED1( int a1, int a2, int a3, int a4, int a5);
extern void sub_36ED1(int16_t a1, int a2, int a3, int a4, int a5);
int sub_37173(int16_t a1);
int16_t sub_37254(int16_t a1, int16_t a2);   /* wave 184: the a2-th special of the ship */
// plna signatura: int sub_372BD( int a1, _WORD *a2);
int16_t sub_372BD( int16_t a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_37308(int16_t a1, int16_t a2, int a3, int a4);   /* wave 184: marine raid, a3 -> troops */
void sub_37DA8(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);   /* wave 184: boarding combat, retn 4 */
// plna signatura: int sub_38312( int a1, int a2, int a3);
extern int sub_38312(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_384A8( int a1, _WORD *a2, _WORD *a3);
int sub_384A8( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_38656( int a1);
extern int16_t sub_38656(int16_t a1);
char sub_3868F(char a1);   /* wave 184: returns al */
// plna signatura: int sub_3883A( int a1);
extern int16_t sub_3883A(int16_t a1);
// plna signatura: int sub_38858( int a1);
extern int sub_38858(int16_t a1);
int sub_38876(int16_t a1);
extern int sub_38876(int16_t a1);
int sub_3888C(int16_t a1);
extern int sub_3888C(int16_t a1);
int16_t sub_388A2(int16_t a1);
extern int16_t sub_388A2(int16_t a1);
int sub_388B8(int16_t a1);
extern int sub_388B8(int16_t a1);
int16_t sub_388CE(int16_t a1);
extern int16_t sub_388CE(int16_t a1);
int sub_388E7(int16_t a1);
extern int sub_388E7(int16_t a1);
// plna signatura: void sub_3891E( int a1);
extern void sub_3891E(int16_t a1);
// plna signatura: int sub_3897A( int a1);
extern int sub_3897A(int16_t a1);
// plna signatura: int sub_389E8( int a1, int a2, int a3, int a4);
extern int16_t sub_389E8(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_38B5E(int a1, unsigned int a2, unsigned int a3, int a4, int a5, int a6, int a7);
extern int16_t sub_38B5E(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
// plna signatura: int16_t sub_39406( int a1, int a2);
extern int16_t sub_39406(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_39434(int a1, int a2, int a3, int a4, _WORD *a5, _WORD *a6);
int16_t sub_39434(int16_t a1, int16_t a2, int8_t a3, int16_t a4, _WORD *a5, _WORD *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_394F7(int a1, int a2, int a3, int a4, int a5, _WORD *a6, _WORD *a7, _WORD *a8);
int16_t sub_394F7(int a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, _WORD *a6, _WORD *a7, _WORD *a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_39985( int a1, int16_t *a2, int16_t *a3, int a4, int a5, int a6, int a7, int a8, int a9);
int sub_39985( int16_t a1, int16_t *a2, int16_t *a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AngleToQuadrant_39DE0( int a1);
extern int AngleToQuadrant_39DE0(int16_t a1);
// plna signatura: int sub_39E15( int a1, int a2, int a3, int a4);
extern int sub_39E15(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_39F1D( int a1, int a2, int a3, int a4, int a5);
extern int16_t sub_39F1D(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
// plna signatura: int sub_3A0B9( int a1, int16_t *a2);
void sub_3A0B9(int16_t missile, int16_t *damage);
// plna signatura: int GetCombatColonyDefenseFlags_3A142(int a1, int a2);
extern int GetCombatColonyDefenseFlags_3A142();
// plna signatura: int sub_3A19E(int a1);
extern int sub_3A19E(int16_t a1);
// plna signatura: int sub_3A3C3(int16_t *a1, int a2, int a3);
int16_t sub_3A3C3(int16_t *a1, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_3A6CA( int a1, int a2, int a3);
extern int16_t sub_3A6CA(int16_t a1, int16_t a3);
// plna signatura: int sub_3A7AA( int a1, int a2);
extern int16_t sub_3A7AA(int16_t a1, int8_t a2);
// plna signatura: void sub_3A812( int a1, int a2);
extern void sub_3A812(int16_t a1, uint8_t a2);
// plna signatura: void sub_3A82F( int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_3A82F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
void sub_3AC20(int16_t missile, int16_t side, int16_t *shieldDamage, int16_t *hullDamage);
void sub_3AD57(int16_t missile, int16_t side, int16_t targetIsMissile, int16_t *shieldDamage, int16_t *hullDamage);
// plna signatura: int sub_3AFB3( int a1);
extern int sub_3AFB3(int16_t a1);
// plna signatura: _BOOL1 sub_3AFE5( int a1, int a2);
extern _BOOL1 sub_3AFE5(int16_t a1, int16_t a2);
// plna signatura: char sub_3B004( int a1, int a2);
extern char sub_3B004(int16_t a1, int16_t a2);
// plna signatura: void sub_3B077(int a1, int a2);
extern void sub_3B077(int16_t a1, int16_t a2);
// plna signatura: int sub_3B332( int a1, int a2, int a3);
extern int sub_3B332(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_3B3ED( int a1, int a2, int a3);
extern int sub_3B3ED(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: _BYTE *sub_3B4C0( int a1, int a2, int a3);
_BYTE *sub_3B4C0( int16_t a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_3B627( int a1, int a2);
extern void sub_3B627(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_3BB3D( int a1);
extern int16_t sub_3BB3D(int16_t a1);
// plna signatura: int sub_3BB50( int a1);
extern int sub_3BB50(int16_t a1);
int sub_3BBF6(int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint8_t a5, int16_t *a6, int16_t *a7);
// plna signatura: void RemoveMissile_3BC80( int a1);
extern void RemoveMissile_3BC80(int16_t a1);
// plna signatura: _BOOL1 sub_3BCCD( int a1, int a2, int a3);
extern _BOOL1 sub_3BCCD(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_3BD2C( int a1);
extern int16_t sub_3BD2C(int16_t a1);
int16_t sub_3BDDA(int16_t a1, uint16_t a2, int16_t *a3, int16_t *a4);
int16_t sub_3BF72(int16_t a1, uint16_t a2, int16_t *a3, int16_t *a4);
// plna signatura: void sub_3C2DC( int a1, int a2, int a3, int a4);
extern void sub_3C2DC(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_3C539(int a1, int a2, int16_t a3);   /* wave 184: the frame is a struct */
// plna signatura: void sub_3C834();
extern void sub_3C834();
// plna signatura: void sub_3C892(int a1, int a2, int a3, int a4);
extern void sub_3C892(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: char *sub_3CC24(int16_t *a1, _WORD *a2, int a3, int a4, unsigned int a5);
char *sub_3CC24(int16_t *a1, _WORD *a2, int16_t a3, int16_t a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_3CC9C( int a1, int a2, int a3);
extern int8_t sub_3CC9C(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_3CD21( unsigned int a1, int a2, int a3);
extern int sub_3CD21();
// plna signatura: _BOOL1 sub_3CE4F( int a1);
extern _BOOL1 sub_3CE4F(int16_t a1);
// plna signatura: char sub_3CEB7( int a1, int a2, int a3, int a4);
extern char sub_3CEB7(int16_t a1, uint16_t a2, int16_t a3, uint16_t a4);
// plna signatura: int16_t *sub_3D21D(int16_t *result);
int16_t *sub_3D21D(int16_t *result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 IsInCombatView_3D259( int a1, int a2);
extern _BOOL1 IsInCombatView_3D259(int16_t a1, int16_t a2);
// plna signatura: int sub_3D299( int a1);
extern int16_t sub_3D299(int16_t a1);
void sub_3D2DF(int16_t missile, int16_t x, int16_t y);
int sub_3DB8F(int16_t a1);   /* wave 184: weakest shield side */
void sub_3DBD1(int16_t salvo, int16_t x, int16_t y, uint16_t fullScreen);
// plna signatura: void RetargetMissile_3DDD8( int a1);
extern void RetargetMissile_3DDD8(int16_t a1);
// plna signatura: int sub_3DF8D( int a1);
extern int sub_3DF8D(int16_t a1);
// plna signatura: int sub_3DFE0( int a1, int a2);
extern int sub_3DFE0(int16_t a1, int16_t a2);
// plna signatura: int sub_3E095( unsigned int a1, int a2, int a3, int a4);
extern int sub_3E095();
void sub_3E1A4(int16_t salvo, int16_t x, int16_t y, int16_t shieldDamage, int16_t hullDamage);
// plna signatura: _BOOL1 IsCombatUnitInStasis_3E563( int a1);
extern _BOOL1 IsCombatUnitInStasis_3E563(int16_t a1);
// plna signatura: _BOOL1 sub_3E57C( int a1);
extern _BOOL1 sub_3E57C(int16_t a1);
// plna signatura: int16_t sub_3E598( int a1, int a2, int a3);
extern int16_t sub_3E598(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_3E7A9( int a1, _WORD *a2);
int sub_3E7A9( int a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool sub_3EA09( int a1, int a2, int a3, int a4, int a5);
extern bool sub_3EA09(int16_t a1, int16_t a2, int a3, int16_t a4, int16_t a5);
int16_t sub_3EAA5(int16_t a1, int16_t *a2, int16_t *a3, int16_t *a4);
int16_t sub_3EE0F(int16_t ship, int16_t x, int16_t y);
// plna signatura: int GetDirection16_3F5F1( int a1, int a2, int a3, int a4);
extern int GetDirection16_3F5F1(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_3F628( int a1, int a2, int a3, int a4);
extern int sub_3F628(int16_t a1, int16_t a2, int a3, int a4);
// plna signatura: int sub_3F923( int a1);
extern int16_t sub_3F923(int16_t a1);
// plna signatura: unsigned int sub_3F95F( int a1, int a2, int a3);
extern unsigned int sub_3F95F(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_3FA61( int a1, int a2, int a3);
extern void sub_3FA61(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_3FBFE(int a1);
extern int sub_3FBFE(int16_t a1);
// plna signatura: int16_t sub_3FCD8(int a1, int a2, int a3, _BYTE *a4);
int16_t sub_3FCD8(int16_t a2, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t ShowMessageBoxSimple_3FDAA(int a1, int a2);
extern int16_t ShowMessageBoxSimple_3FDAA();
void sub_3FDB4( int16_t a1, int16_t a2);
void sub_3FEF2();
// plna signatura: int sub_40034(int result, int a2, int16_t *a3, int16_t *a4, int16_t *a5, int16_t *a6, int16_t *a7);
int sub_40034(int result, int16_t a2, int16_t *a3, int16_t *a4, int16_t *a5, int16_t *a6, int16_t *a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int RunTacticalCombat_40148(int16_t *a1, int a2, int16_t *a3, int a4, int a5, int a6, char *a7, _DWORD *a8);
int16_t RunTacticalCombat_40148(int16_t *a1, int16_t a2, int16_t *a3, int a4, int16_t a5, int16_t a6, char *a7, _DWORD *a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_40C2A( int16_t a1, int16_t a2);
// plna signatura: char GetMonsterName_40CC3( int a1, char *a2);
char GetMonsterName_40CC3( uint16_t a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_40D40(char *a1, _DWORD *a2, int a3, int a4, int a5);
char sub_40D40(char *a1, _DWORD *a2, int16_t a3, int16_t a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_416CF(int16_t *a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
void sub_41E22(int16_t a1);
// plna signatura: int16_t sub_41E88( int a1);
extern int16_t sub_41E88(int16_t a1);
// plna signatura: int sub_41F20( int a1);
extern int16_t sub_41F20(int16_t a1);
// plna signatura: void sub_41F80( int a1, int a2);
extern void sub_41F80(int16_t a1, int16_t a2);
void sub_420C0( int16_t a1);
void sub_4213B( int16_t a1);
// plna signatura: void sub_4215C( int a1, int a2);
extern void sub_4215C(int16_t a1, int a2);
// plna signatura: void sub_4221F( int a1, int a2);
extern void sub_4221F(int16_t a1, int16_t a2);
int16_t sub_42371();
// plna signatura: void sub_423F6(int a1);
extern void sub_423F6(void);
int sub_4257E(int16_t *a1, int16_t a2, const type_bombardment *bombing);
void CalcBombardment_4267B(type_bombardment *bombing);
// plna signatura: int sub_42744(int16_t *a1, int16_t *a2);
int sub_42744(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_42781(int16_t *a1, int16_t a2, type_bombardment *bombing);
// plna signatura: int sub_429EE( int a1);
extern int sub_429EE();
// plna signatura: bool sub_42A27( int a1);
extern bool sub_42A27(int16_t a1);
int sub_42A61(uint16_t a1);   /* wave 184: 1 = an enemy ship has special 37 */
// plna signatura: int sub_42ABF( int a1);
extern int16_t sub_42ABF(int16_t a1);
// plna signatura: int sub_42B0F( int a1, int a2, int a3, int a4, int a5);
extern int sub_42B0F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: int sub_42B70( int a1);
extern int sub_42B70(int16_t a1);
// plna signatura: void sub_42DE8();
extern void sub_42DE8();
// plna signatura: int sub_42E66( int a1);
extern int16_t sub_42E66(int16_t a1);
// plna signatura: int sub_42E9C(int16_t *a1, int16_t *a2);
int sub_42E9C(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void TacticalCombatLoop_42F7F(int16_t side, int16_t secondPhase, int16_t input);
// plna signatura: void sub_44EA4( int a1);
extern void sub_44EA4();
int GetCombatUnitSpeed_4528F(int16_t a1);   /* wave 184: returns the value for +59 */
int sub_4545B(int a1, int a2);   /* wave 184: combat outcome */
// plna signatura: void sub_45507( int a1, int a2, int a3);
extern void sub_45507(int16_t a1, int a2, int a3);
int sub_455A4(int a2);   /* wave 184: 1 = no ship left */
// plna signatura: _BOOL1 sub_4584C( int a1, int a2);
extern _BOOL1 sub_4584C(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_4586C( int a1, int a2);
extern _BOOL1 sub_4586C(int16_t a1, int16_t a2);
// plna signatura: int sub_4588C(int result);
extern int sub_4588C();
int sub_4590D();
// plna signatura: int sub_45964( int a1);
extern int sub_45964(int16_t a1);
void sub_459E7(int a1, int a2);   /* wave 184: boarding order */
// plna signatura: void sub_4602A();
extern void sub_4602A();
// plna signatura: void SetupCombatControls_465D0();
extern void SetupCombatControls_465D0();
// plna signatura: int sub_48EDF(int a1, int a2);
extern int sub_48EDF();
// plna signatura: char sub_48F49( int a1, int a2, int a3, int a4);
extern char sub_48F49(int16_t a1, int16_t a2, int16_t a3, int a4);
// plna signatura: _BYTE *sub_49043();
_BYTE *sub_49043();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
extern int CalcShieldStrength_494A8(int16_t unitIndex);
// plna signatura: int sub_4954A( int a1, int a2);
extern int sub_4954A(int a1, int16_t a2);
// plna signatura: void ScrollCombatViewByMouse_49A41(int a1, int a2);
extern void ScrollCombatViewByMouse_49A41(int a1, int16_t a2);
// plna signatura: void CenterCombatView_49D09(int a1, int a2);
extern void CenterCombatView_49D09();
// plna signatura: int GetCombatUnitSize_49ED1( int a1, _WORD *a2, _WORD *a3);
int GetCombatUnitSize_49ED1(int16_t a1, int16_t *a2, int16_t *a3);
void LoadCombatSideColors_49F99(int16_t a1);
void LoadCombatSidePictures_4A12A(int16_t a1);
// plna signatura: void sub_4A4E4( int a1);
extern void sub_4A4E4(int16_t a1);
// plna signatura: int sub_4A575(int di);
extern int sub_4A575(uint16_t di);
void ApplyPlasmaWebs_4A5CE(int16_t side);
void RechargeShields_4A790(void);
extern int16_t GetColonyBaseSize_4A884(int16_t colonyId);
// plna signatura: int SetupAntaresCombatPlanet_4A8D3();
extern int SetupAntaresCombatPlanet_4A8D3();
void SetupColonyDefense_4A9E9(int16_t colonyId);
void SetupCombatPlanet_4AA36(int16_t colonyId, int16_t loadPicture);
// plna signatura: int LoadCombatPlanetPicture_4B01A( int a1);
extern int LoadCombatPlanetPicture_4B01A(int16_t a1);
// plna signatura: bool CombatUnitHasWorkingSystem_4B0D3( int a1, int a2);
extern bool CombatUnitHasWorkingSystem_4B0D3(int16_t a1, int16_t a2);
void sub_4B11E(int16_t player, int16_t place, int16_t item);
void FinishCombat_4B184(int16_t star, int16_t populationLost, int16_t result);
void StoreUnitToShip_4B9E1(int16_t unitIndex);
void SetupCombatBase_4BBD5(uint16_t size);
// plna signatura: int sub_4C9F6( int a1);
extern int sub_4C9F6(int16_t a1);
// plna signatura: void PrepareShipInfoUnit_4CB1E(int a1, int a2, int a3, int a4);
extern void PrepareShipInfoUnit_4CB1E(int16_t a1, int a4);
// plna signatura: int sub_4CFE7();
extern int sub_4CFE7();
// plna signatura: void sub_4D10E( int a1, int a2);
extern void sub_4D10E(int16_t a1, int16_t a2);
// plna signatura: void sub_4D141();
extern void sub_4D141();
void sub_4D18E();
// plna signatura: int sub_4D78E( int a1);
extern int sub_4D78E(int16_t a1);
// plna signatura: void sub_4DAB2();
extern void sub_4DAB2();
void sub_4DD6B();
void AddRelationEvent_4E3B5(int16_t points, int16_t playerId, int16_t judgeId, int16_t event, int16_t place, int16_t item);
void sub_4EA03(int player, int16_t enemy, int16_t place);
void sub_4EB06(void);
void sub_4F0DC(int16_t playerId, int16_t otherId);
void sub_4F59B(int16_t playerId, int16_t otherId, uint8_t event);
void sub_4F694(int16_t playerId, int16_t otherId);
// plna signatura: int sub_4F93B( int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern int16_t sub_4F93B(int16_t a1, int a2, int16_t a3, int16_t a4, int a5, int a6, int a7);
void sub_4FD30(int16_t playerId, int16_t otherId);
void sub_4FE25(int16_t playerId, int16_t otherId);
// plna signatura: int sub_50028( int a1, int a2);
extern int16_t sub_50028(int16_t a1, int16_t a2);
// plna signatura: int sub_5008B( int a1);
extern int sub_5008B();
unsigned int sub_500CF(int16_t a1, int16_t a2);   /* wave 184: returns eax */
// plna signatura: unsigned int sub_50164( int a1, int a2);
extern unsigned int sub_50164(int16_t a1, int16_t a2);
unsigned int sub_5019E(int16_t a1, int16_t a2);
// plna signatura: void sub_501CA( int a1, int a2);
extern void sub_501CA(int16_t a1, int16_t a2);
// plna signatura: void sub_50827( int a1, int a2, int a3, int a4);
extern void sub_50827(int16_t a1, int16_t a2, int8_t a3, uint8_t a4);
// plna signatura: void sub_5090C();
extern void sub_5090C();
// plna signatura: int sub_50AD1();
extern int sub_50AD1();
// plna signatura: void sub_50B57();
extern void sub_50B57();
// plna signatura: void sub_50DAC();
extern void sub_50DAC();
// plna signatura: int GetPlayerRelation_50FDF( int a1, int a2);
extern int16_t GetPlayerRelation_50FDF(int16_t a1, int16_t a2);
// plna signatura: void DeclareWar_51078( int a1, int a2);
extern void DeclareWar_51078(int16_t a1, int16_t a2);
void BreakTreaty_5138E(int16_t playerId, int16_t otherId);
void CancelResearchTreaty_5175B(int16_t playerId, int16_t otherId);
void CancelTradeTreaty_519AC(int16_t playerId, int16_t otherId);
void CancelTribute_51C02(int16_t playerId, int16_t otherId);
// plna signatura: int sub_51DCE( int a1, int a2);
extern int16_t sub_51DCE(int16_t a1, int16_t a2);
// plna signatura: int sub_51E3B( int a1, int a2);
extern int16_t sub_51E3B(int16_t a1, int16_t a2);
// plna signatura: int sub_51E98( int a1, int a2);
extern int sub_51E98(int16_t a1, int16_t a2);
int16_t sub_51F0F(int16_t a1, int16_t a2);   /* wave 184: strength ratio */
// plna signatura: int sub_51FE5( int a1, int a2);
extern int sub_51FE5(int16_t a1, int16_t a2);
// plna signatura: int sub_52049( int a1, int a2, int a3);
extern int sub_52049(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void SignResearchTreaty_52150( int a1, int a2);
extern void SignResearchTreaty_52150(int16_t a1, int16_t a2);
// plna signatura: void SignTradeTreaty_5223F( int a1, int a2);
extern void SignTradeTreaty_5223F(int16_t a1, int16_t a2);
// plna signatura: int sub_5232E( int a1, int a2, int a3);
extern int sub_5232E(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int LowerRelations_524C3( int a1, int a2);
extern int LowerRelations_524C3(int16_t a1, int16_t a2);
// plna signatura: void MakePeace_524FB( int a1, int a2);
extern void MakePeace_524FB(int16_t a1, int16_t a2);
// plna signatura: void sub_52602();
extern void sub_52602();
// plna signatura: int CanProposeTreaty_5265E( int a1, int a2, unsigned int a3);
extern int16_t CanProposeTreaty_5265E(int16_t a1, int16_t a2, uint16_t a3);
// plna signatura: int sub_5272D( int a1, int a2, unsigned int a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8, _WORD *a9);
int16_t sub_5272D( int16_t a1, int16_t a2, uint16_t a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8, _WORD *a9);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_53146( int a1, int a2, int a3, int a4);
extern uint16_t sub_53146(int16_t a1, int16_t a2, int16_t a3, uint16_t a4);
// plna signatura: int sub_533F4( int a1, int a2, _WORD *a3);
int sub_533F4( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_534C9( int a1, int a2, _WORD *a3);
void sub_534C9( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_5356C( int a1, int a2, _WORD *a3);
void sub_5356C( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_5360F( int a1, int a2, _WORD *a3);
int sub_5360F( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_536BC( int a1, int a2, _WORD *a3);
int sub_536BC( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_53723( int a1, int a2, int a3, int a4, _WORD *a5);
void sub_53723( int16_t a1, int16_t a2, uint16_t a3, int16_t a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_539D9( int a1, int a2, int a3, int a4, _WORD *a5, _WORD *a6);
void sub_539D9( int16_t a1, int16_t a2, uint16_t a3, int16_t a4, _WORD *a5, _WORD *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_53E96( int a1, int a2);
extern int16_t sub_53E96(int16_t a1, int16_t a2);
// plna signatura: void sub_53EDB();
extern void sub_53EDB();
int16_t sub_544A1(int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);   /* wave 184: answer 0..4 */
// plna signatura: int sub_54CC0( int a1, int a2);
extern int sub_54CC0(int16_t a1, int16_t a2);
// plna signatura: int sub_54D4D( int a1, int a2);
extern int sub_54D4D(int16_t a1, int16_t a2);
void CalcDesignCombatRatings_54D80(const type_ship_design *design, int16_t *beamAttack, int16_t *beamDefense, int16_t *missileEvasion);
// plna signatura: int CalcShipCombatRatings_54E5B(int a1, _WORD *a2, _WORD *a3, _WORD *a4);
int CalcShipCombatRatings_54E5B(int16_t a1, _WORD *a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_54FBF( int a1);
extern void sub_54FBF(int16_t a1);
// plna signatura: char CreateAntaranDesign_5514C(int a1, int a2);
char CreateAntaranDesign_5514C(type_ship_design *a1, int16_t a2);
// plna signatura: void CreateAntaranRaider_55161( int a1);
extern void CreateAntaranRaider_55161(int16_t a1);
// plna signatura: void CreateAntaranMarauder_5542C( int a1);
extern void CreateAntaranMarauder_5542C(int16_t a1);
// plna signatura: void CreateAntaranIntruder_55738( int a1);
extern void CreateAntaranIntruder_55738(int16_t a1);
// plna signatura: void CreateAntaranInterdictor_55B12( int a1);
extern void CreateAntaranInterdictor_55B12(int16_t a1);
// plna signatura: void CreateAntaranHarbinger_55F67( int a1);
extern void CreateAntaranHarbinger_55F67(int16_t a1);
// plna signatura: char sub_56460( int a1, char *a2);
char sub_56460( int16_t a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void TranslateShipNames_56484();
extern void TranslateShipNames_56484();
// plna signatura: char CreateColonyShipDesign_564CD( int a1, int a2);
char CreateColonyShipDesign_564CD(int16_t a1, type_ship_design *a2);
// plna signatura: void CreateOutpostShipDesign_56586( int a1, int a2);
void CreateOutpostShipDesign_56586(int16_t a1, type_ship_design *a2);
// plna signatura: int CreateTransportDesign_5663E( int a1, int a2);
int CreateTransportDesign_5663E(int a1, type_ship_design *a2);
// plna signatura: int GetBestDrive_56726( int a1);
extern int GetBestDrive_56726(int16_t a1);
// plna signatura: int GetBestShield_5679E( int a1);
extern int GetBestShield_5679E(int16_t a1);
// plna signatura: int GetBestComputer_5680D( int a1);
extern int16_t GetBestComputer_5680D(int16_t a1);
// plna signatura: int16_t GetBestArmor_5685F(int a1);   /* vlna 101 */
extern int16_t GetBestArmor_5685F(int16_t a1);
// plna signatura: void GetBestWeapon_568EB( int a1);
extern int16_t GetBestWeapon_568EB(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: void sub_5699C( int a1);
extern int16_t sub_5699C(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: int sub_56A3A( int a1, int a2);
extern int16_t sub_56A3A(int16_t a1, int16_t a2);
// plna signatura: void GetBestPointDefense_56A78( int a1);
extern int16_t GetBestPointDefense_56A78();   /* wave 182: returns the weapon index */
// plna signatura: void sub_56B26( int a1);
extern int16_t sub_56B26(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: void GetBestMissile_56BFA( int a1);
extern int16_t GetBestMissile_56BFA();   /* wave 182: returns the weapon index */
// plna signatura: int GetBestKnownWeapon_56CA2( int a1);
extern int16_t GetBestKnownWeapon_56CA2(int16_t a1);
// plna signatura: int sub_56D3A( int a1, int a2);
extern int16_t sub_56D3A(int16_t a1, int16_t a2);
// plna signatura: void sub_56E04( int a1);
extern int16_t sub_56E04(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: void sub_56E72( int a1);
extern int16_t sub_56E72(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: void sub_56EF0( int a1);
extern int16_t sub_56EF0(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: void sub_56F6E( int a1);
extern int16_t sub_56F6E(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: void sub_56FEC( int a1);
extern int16_t sub_56FEC(int16_t a1);   /* wave 182: returns the weapon index */
// plna signatura: int sub_57072( int a1);
extern int sub_57072();
// plna signatura: int16_t sub_5709F( int a1);   /* vlna 150 */
extern int16_t sub_5709F(int16_t a1);   /* vlna 150: vraci index do tabulky dosahu */
// plna signatura: void sub_57112( int a1);
extern void sub_57112(int16_t a1);
// plna signatura: void sub_57197( int a1);
extern void sub_57197(int16_t playerId);
// plna signatura: void sub_572AB( int a1);
extern void sub_572AB(int16_t playerId);
// plna signatura: void sub_573C7();
extern void sub_573C7();
// plna signatura: void sub_574A1(int a1);   /* wave 184: player in EAX */
extern void sub_574A1(int16_t a1);
// plna signatura: int sub_57566( int a1, int a2);
extern int sub_57566(int16_t a1, int a2);
// plna signatura: int16_t GetPlayerDriveSpeed_57597( int a1);
extern int16_t GetPlayerDriveSpeed_57597(int16_t a1);
// plna signatura: int16_t GetDriveSpeed_575D6( int a1, int a2);
extern int16_t GetDriveSpeed_575D6(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_57617( int a1, int a2);
extern int16_t sub_57617(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_57651( int a1);
extern int16_t sub_57651(int16_t a1);
// plna signatura: int16_t sub_5765D( int a1);
extern int16_t sub_5765D(int16_t a1);
// plna signatura: void AddDefaultWeapons_57675(int a1, int a2, int a3);
void AddDefaultWeapons_57675(type_ship_design *a1, int16_t a2, int16_t a3);
// plna signatura: int16_t InitShipDesign_57871( int a1, int a2, int a3);
int16_t InitShipDesign_57871(int16_t a1, int16_t a2, type_ship_design *a3);
// plna signatura: void UpgradeShipToBestParts_5794B( int a1);
extern void UpgradeShipToBestParts_5794B(int16_t a1);
// plna signatura: int sub_57A02(uint8_t *a1, int a2);
int sub_57A02(uint8_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_57B1C(uint8_t *a1, int a2);
int sub_57B1C(uint8_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_57C0B(uint8_t *a1, int a2);
int sub_57C0B(uint8_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_57D14(uint8_t *a1, int a2);
void sub_57D14(uint8_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_57E1B(uint8_t *a1, int a2);
char sub_57E1B(uint8_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_57F2C(uint8_t *a1);
void sub_57F2C(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_58088( int a1);
extern void sub_58088(int16_t a1);
// plna signatura: void UpgradeShipDrives_580F5();
extern void UpgradeShipDrives_580F5();
// plna signatura: int sub_581F3( int a1);
extern int sub_581F3(int16_t a1);
int16_t sub_58270(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_582BF(const uint8_t *a1);
int16_t sub_582BF(const uint8_t *a1);
// plna signatura: int CalcStructurePoints_58330( int a1, int a2, int a3);
extern int16_t CalcStructurePoints_58330(int16_t a1, int8_t a2, int16_t a3);
// plna signatura: int sub_58387( int a1, int a2, int a3, int a4);
extern int16_t sub_58387(int16_t a1, int16_t a4);
// plna signatura: int CalcShipArmorPoints_58425( int a1);
extern int CalcShipArmorPoints_58425(int16_t a1);
// plna signatura: void CreateAvengerDesign_58487(int a1);
void CreateAvengerDesign_58487(type_ship_design *a1);
// plna signatura: int LoadShipColorPalette_585E0( int a1, int a2);
extern int LoadShipColorPalette_585E0(int16_t a1, int a2);
// plna signatura: int GetShipPictureOf_58678( int a1);
extern int GetShipPictureOf_58678(int16_t a1);
// plna signatura: int sub_58697( int a1, int a2);
extern int sub_58697(int16_t a1, int16_t a2);
// plna signatura: int GetShipPicture_5869B( int a1, int a2);
extern int GetShipPicture_5869B(int16_t a1, int16_t a2);
// plna signatura: int sub_586D4(uint16_t *a1, int a2);
int16_t sub_586D4(uint16_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_5874B(_DWORD *a1, int a2);
int sub_5874B(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_587B3(uint16_t *a1, int a2, int a3);
int sub_587B3(uint16_t *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_58807(_DWORD *a1, int a2, int a3);
int sub_58807(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _WORD *sub_58853( int a1, int a2, int16_t *a3);
_WORD *sub_58853( int16_t a1, int a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_589D6();
extern int sub_589D6();
// plna signatura: char LoadKenText_58F1E(int a1, char *a2, int a3);
char LoadKenText_58F1E(int a1, char *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_58F4A( int a1);
extern int16_t sub_58F4A(int16_t a1);
// plna signatura: int LoadCustomRaceGraphics_58FC3(int16_t *a1);
int LoadCustomRaceGraphics_58FC3(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_59053(int a1, int a2, int a3);
extern void sub_59053(void);
// plna signatura: int DrawCustomRacePicks_59105();
extern int DrawCustomRacePicks_59105();
// plna signatura: void DrawCustomRaceScreen_596A5();
extern void DrawCustomRaceScreen_596A5();
// plna signatura: int sub_59FA1();
extern int sub_59FA1();
// plna signatura: int CustomRaceScreen_5A3BC(int a1, int a2, int a3, int a4); // vlna 70
extern int CustomRaceScreen_5A3BC(int a1, int a4);
// plna signatura: void sub_5AAD4();
extern void sub_5AAD4();
// plna signatura: void LoadCustomRacePicks_5AD97(int a1);
extern void LoadCustomRacePicks_5AD97();
// plna signatura: int StoreCustomRacePicks_5AE38(int a1);
extern int StoreCustomRacePicks_5AE38();
// plna signatura: int sub_5AEF4();
extern int sub_5AEF4();
// plna signatura: int16_t sub_5AF69(int a1);
extern int16_t sub_5AF69(int16_t a1);
// plna signatura: void sub_5B0AA( int a1);
extern void sub_5B0AA(int16_t a1);
// plna signatura: int sub_5B14A(int a1, int a2);
extern int sub_5B14A(int a1, int16_t a2);
// plna signatura: void sub_5B4CD(char *a1);
void sub_5B4CD(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_5B5A5(int a1);
extern void sub_5B5A5();
void sub_5B649(int a1);
// plna signatura: int sub_5BC24(int a1);
extern int sub_5BC24();
// plna signatura: _DWORD *LoadRacePresets_5BC74(int a1, int a2);
_DWORD *LoadRacePresets_5BC74(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawRaceSelectScreen_5BD97();
extern void DrawRaceSelectScreen_5BD97();
// plna signatura: char sub_5C20E(int16_t *a1, int a2, int a3);
char sub_5C20E(int16_t *a1, int16_t a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_5C25B();
extern int sub_5C25B();
// plna signatura: int RaceSelectScreen_5C510(int base, int16_t *a1);   /* vlna 75 */ // vlna 69: EAX = zaznam hrace
extern int RaceSelectScreen_5C510();
// plna signatura: void sub_5CF37();
extern void sub_5CF37();
// plna signatura: int sub_5D03C(int16_t *a1, int a2, int a3);   /* vlna 75 */
extern int sub_5D03C();
// plna signatura: int DrawRaceNameScreen_5D273();
extern int DrawRaceNameScreen_5D273();
// plna signatura: int RaceNameScreen_5D2BB(char *a1, int a2, int16_t *a3);
int RaceNameScreen_5D2BB(char *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool ShipHasWorkingSpecial_5D393( int a1, int a2);
extern bool ShipHasWorkingSpecial_5D393(int16_t a1, int16_t a2);
// plna signatura: char sub_5D3DB( int a1);
extern char sub_5D3DB(int16_t a1);
// plna signatura: void RebuildShipList_5D41E();
extern void RebuildShipList_5D41E();
// plna signatura: void sub_5D618();
extern void sub_5D618();
// plna signatura: int16_t sub_5D689( int a1, int a2, int a3);
extern int16_t sub_5D689(int16_t a1, int a2, int16_t a3);
// plna signatura: void sub_5D87C( int a1, int a2);
extern void sub_5D87C(int16_t a1, int16_t a2);
// plna signatura: void sub_5D953();
extern void sub_5D953();
// plna signatura: _BYTE *RemoveFleetHead_5DD84( int a1);
_BYTE *RemoveFleetHead_5DD84( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_5DDA9( int result, int a2, int a3);
extern int16_t sub_5DDA9(int16_t result, int16_t a2, int16_t a3);
// plna signatura: int sub_5DDE0( int a1);
extern int sub_5DDE0(int16_t a1);
// plna signatura: int sub_5DE49( int a1, int a2, int16_t *a3);
int sub_5DE49( int16_t a1, int a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_5DEFD(int a1, int a2);
extern int sub_5DEFD();
// plna signatura: int LoadTechNames_5DF0A(int a1, int a2, int16_t *a3);
int LoadTechNames_5DF0A(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void InitTechTables_5E1E3(int a1, int a2, int a3, int16_t *a4);
void InitTechTables_5E1E3(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_5E3FF( int a1, int a2, int a3);
extern int sub_5E3FF();
// plna signatura: int sub_5E481( int a1, int a2);
extern int sub_5E481(int16_t a1, int16_t a2);
// plna signatura: void sub_5E55F( int a1);
extern void sub_5E55F(int16_t a1);
// plna signatura: int sub_5EAE9(int a1);
extern int sub_5EAE9(int16_t a1);
// plna signatura: int16_t GetPlayerComputerRating_5EB39( int a1);
extern int16_t GetPlayerComputerRating_5EB39(int16_t a1);
int sub_5EB72(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: unsigned int sub_5EE27( unsigned int a1, int a2);
extern uint16_t sub_5EE27(uint16_t a1, int16_t a2);
// plna signatura: int sub_5EED4( int a1);
extern int16_t sub_5EED4(int16_t a1);
// plna signatura: unsigned int CalcShipRawFirepower_5EF09( int a1, int a2);
extern unsigned int CalcShipRawFirepower_5EF09(int16_t a1, int16_t a2);
// plna signatura: unsigned int CalcShipFirepowerVsShields_5EF17( int a1, int a2);
extern unsigned int CalcShipFirepowerVsShields_5EF17(int16_t a1, int16_t a2);
// plna signatura: unsigned int CalcShipFirepower_5EF4B( int a1, int a2, int a3);
extern unsigned int CalcShipFirepower_5EF4B(int16_t a1, int a2, int16_t a3);
// plna signatura: int sub_5F2C3( int a1, int a2, int a3, int a4);
extern int16_t sub_5F2C3(int16_t a1, int16_t a4);
// plna signatura: int sub_5F2F6( int a1, int a2, int a3, int a4);
extern int16_t sub_5F2F6(int16_t a1, int16_t a4);
// plna signatura: _WORD *sub_5F379(int a1, int a2);
_WORD *sub_5F379(int16_t a1, uint16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_5F524( int a1, int a2);
extern uint16_t sub_5F524(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: void sub_5F5A3( int a1, int a2);
extern int16_t sub_5F5A3(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: void sub_5F64C( int a1, int a2);
extern int16_t sub_5F64C(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: int sub_5F747( int a1, int a2);
extern uint16_t sub_5F747(int16_t a1, int16_t a2);
uint16_t sub_5F804(int16_t a1, int16_t a2);
// plna signatura: int GetPlayerShieldStrength_5F871( int a1, int a2);
extern int16_t GetPlayerShieldStrength_5F871(int16_t a1, int16_t a2);
// plna signatura: int sub_5F8D1(int a1, int a2);
extern int16_t sub_5F8D1(int playerId, int16_t kind);
// plna signatura: _BOOL1 sub_5F927();
extern _BOOL1 sub_5F927();
// plna signatura: int16_t sub_616A5( int a1, int a2, int a3);
int16_t sub_616A5(int16_t a1, type_ship_design *a2, int16_t a3);
// plna signatura: _DWORD *LoadHumanPlayersGraphics_625CA();
_DWORD *LoadHumanPlayersGraphics_625CA();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *sub_6264E(int16_t *a1);
void *sub_6264E(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t DrawHumanPlayersScreen_626D6();
extern int16_t DrawHumanPlayersScreen_626D6();
// plna signatura: int sub_627DD(_WORD *a1, int16_t *a2, _WORD *a3);
int sub_627DD(_WORD *a1, int16_t *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void HumanPlayersScreen_628E2(int16_t *a1);
void HumanPlayersScreen_628E2(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_62BB7();
extern int sub_62BB7();
// plna signatura: int sub_62BEA(int a1);
extern int sub_62BEA();
// plna signatura: void sub_62C70(int a1, int16_t *a2);
void sub_62C70(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_62E98();
extern void sub_62E98();
// plna signatura: void sub_63035();
extern void sub_63035();
// plna signatura: void sub_63156();
extern void sub_63156();
// plna signatura: int sub_63259(int result, int a2, int *a3, _BYTE *a4, int16_t *a5);
int sub_63259(int result, int16_t a2, int *a3, _BYTE *a4, int16_t *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_63312( int a1, int a2);
extern int16_t sub_63312(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_633D5( int a1, int a2);
extern _BOOL1 sub_633D5(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_633FE( int a1, int a2);
extern _BOOL1 sub_633FE(int16_t a1, int16_t a2);
int16_t sub_6341C(int16_t a1, int a2);
// plna signatura: void sub_63577(int a1, int a2, int a3, int a4);
extern void sub_63577(void);
// plna signatura: int sub_63848();
extern int sub_63848();
int sub_63861(int16_t a1, int16_t a2);
// plna signatura: void sub_638A9();
extern void sub_638A9();
// plna signatura: void sub_63B5A();
extern void sub_63B5A();
// plna signatura: char sub_63B8F( int a1, int a2);
extern char sub_63B8F(int16_t a1, int a2);
int sub_63CA0(int16_t a1);
// plna signatura: int sub_63D0A(int a1, int a2, int a3, int a4);
extern int sub_63D0A(int16_t a2, int16_t a3, int a4);
// plna signatura: void UpdateAntarans_63D92( int a1);
extern void UpdateAntarans_63D92();
// plna signatura: int sub_63DDA();
extern int16_t sub_63DDA();
// plna signatura: int sub_63E4C();
extern int sub_63E4C();
// plna signatura: int sub_63E73();
extern int16_t sub_63E73();
// plna signatura: int16_t sub_63E9E();
extern int16_t sub_63E9E();
// plna signatura: char sub_63EDD();
extern char sub_63EDD();
// plna signatura: int16_t BuildAntaranDefensiveForce_63F9C();
extern int16_t BuildAntaranDefensiveForce_63F9C();
// plna signatura: int16_t BuildAntaranOffensiveForce_63FCB();
extern int16_t BuildAntaranOffensiveForce_63FCB();
// plna signatura: int16_t BuildAntaranForce_63FF0(int16_t *a1, int a2, int a3, int a4);
int16_t BuildAntaranForce_63FF0(int16_t *a1, int a2, int a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_64311( int a1, int a2, int16_t *a3);
int sub_64311( int16_t a1, int a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_64395();
extern int sub_64395();
// plna signatura: char LogAntaranShips_643A0( int a1);
extern char LogAntaranShips_643A0(int16_t a1);
// plna signatura: int sub_645A4( int a1);
extern int16_t sub_645A4(int16_t a1);
// plna signatura: char sub_645EC();
extern char sub_645EC();
// plna signatura: char sub_646BD();
extern char sub_646BD();
// plna signatura: int sub_646F9( int a1);
extern int sub_646F9(int16_t a1);
// plna signatura: int sub_6474B( int a1);
extern int sub_6474B(int16_t a1);
// plna signatura: int16_t sub_6478D();
extern int16_t sub_6478D();
// plna signatura: int sub_647D7();
extern int16_t sub_647D7();
// plna signatura: int sub_6481B();
extern int16_t sub_6481B();
// plna signatura: int16_t sub_6485F( int result);
extern int16_t sub_6485F(int16_t result);
// plna signatura: char sub_64883(int a1, char *a2, char *a3, int a4);
char sub_64883(char *a2, char *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char DebugPause_6497C();
extern char DebugPause_6497C();
// plna signatura: unsigned int sub_64A02(uint16_t *a1, _WORD *a2, _WORD *a3);
unsigned int sub_64A02(uint16_t *a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_64B94(int a1, int a2, int a3);
extern void sub_64B94();
// plna signatura: int16_t sub_65288(_WORD *a1, _WORD *a2);
int16_t sub_65288(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_654DD( int a1);
extern int16_t sub_654DD(int16_t a1);
// plna signatura: int sub_654EA();
extern int sub_654EA();
// plna signatura: void sub_65539(int a1, int a2, int16_t *a3);
void sub_65539(int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_6558C( int a1, int a2, int a3, int a4);
extern char sub_6558C(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_65758();
extern void sub_65758();
// plna signatura: void sub_65853();
extern void sub_65853();
// plna signatura: void sub_65923(int a1);
extern void sub_65923();
// plna signatura: void sub_65A2B(int a1, int a2);
extern void sub_65A2B(int16_t a1, int16_t a2);
// plna signatura: void sub_65B25( int a1, int a2);
extern void sub_65B25(int16_t a1, int16_t a2);
// plna signatura: void sub_65C32( int a1, int a2);
extern void sub_65C32(int16_t a1, int16_t a2);
// plna signatura: void DrawChooseWeaponArc_65CFA();
extern void DrawChooseWeaponArc_65CFA();
// plna signatura: void sub_65F33();
extern void sub_65F33();
// plna signatura: void sub_6603E(int16_t *a1);
void sub_6603E(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_6626E();
extern int16_t sub_6626E();
// plna signatura: int sub_663B8();
extern int sub_663B8();
// plna signatura: char sub_6649D(int16_t *a1, int a2, int a3);
char sub_6649D(int16_t *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_6667C();
extern int sub_6667C();
// plna signatura: _BOOL1 sub_666F5();
extern _BOOL1 sub_666F5();
// plna signatura: int sub_66742();
extern int16_t sub_66742();
// plna signatura: char sub_6678C( int a1);
extern char sub_6678C(int8_t a1);
// plna signatura: int sub_66810( int a1);
extern int sub_66810(int8_t a1);
int16_t sub_66870(int8_t a1);
void DesignComputerPopup_668FD(int16_t a1, int16_t a2);
int16_t DesignWeaponPopup_66CEC(int16_t a1, int16_t a2);
void DesignShieldPopup_67312(int16_t a1, int16_t a2);
void DesignSpecialPopup_6767F(int16_t a1, int16_t a2);
// plna signatura: void sub_67BC7(int a1);
extern void sub_67BC7(int16_t a1);
// plna signatura: void sub_67CCF( int a1);
extern void sub_67CCF(int16_t a1);
// plna signatura: void *sub_67E50();
void *sub_67E50();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_67E9C( int a1, int a2, _WORD *a3, _WORD *a4);
int16_t sub_67E9C( int a1, int a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _WORD *sub_67F5C(_WORD *result);
_WORD *sub_67F5C(_WORD *result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_67F9F();
extern int16_t sub_67F9F();
// plna signatura: void sub_67FFC( int a1);
extern void sub_67FFC(int16_t a1);
// plna signatura: int sub_68177();
extern int sub_68177();
// plna signatura: char sub_6825F( int a1);
extern char sub_6825F(int16_t a1);
// plna signatura: void sub_6828D();
extern void sub_6828D();
// plna signatura: int16_t sub_6831F( int a1, int a2, int a3);
extern int16_t sub_6831F(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_68413();
extern void sub_68413();
int16_t sub_68613(int16_t a1, _WORD *a2);
// plna signatura: int sub_686CB(int a1, int a2);
extern int sub_686CB(int16_t a2);
// plna signatura: int16_t sub_68755(int16_t *a1);
int16_t sub_68755(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_68D3D( int a1, _WORD *a2, int16_t *a3, int a4);
int sub_68D3D( int16_t a1, _WORD *a2, int16_t *a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_68DE3(int16_t a1);
void AcceptDesignWeapon_68E78(int16_t *done, int16_t row, int16_t slot);
// plna signatura: void sub_6908A(int a1);
extern void sub_6908A();
// plna signatura: int ValidateWeaponArc_691A3(char *a1);
int16_t ValidateWeaponArc_691A3(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void TryAddDesignWeapon_6921B( int a1);
extern void TryAddDesignWeapon_6921B(int16_t a1);
// plna signatura: int16_t sub_69529( int a1);
extern int16_t sub_69529(int16_t a1);
// plna signatura: int sub_6953B( int a1);
extern int sub_6953B(int16_t a1);
// plna signatura: void ChooseWeaponArc_69583();
extern void ChooseWeaponArc_69583();
// plna signatura: int DrawFrameRect_69E2F( int a1, int a2, int a3, int a4, int a5, int a6);
extern int DrawFrameRect_69E2F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: int sub_69E59(int a1, int a2);
extern int sub_69E59();
// plna signatura: unsigned int sub_69E62();
extern unsigned int sub_69E62();
// plna signatura: char sub_6A3E5();
extern char sub_6A3E5();
// plna signatura: int16_t GetWeaponModDamageBonus_6A406( int result, _WORD *a2, _WORD *a3);
int16_t GetWeaponModDamageBonus_6A406( int16_t result, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t GetWeaponMountMultiplier_6A636( int result, _WORD *a2, _WORD *a3);
int16_t GetWeaponMountMultiplier_6A636( int16_t result, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void GetScreenDesign_6A6A1(type_ship_design *design);
// plna signatura: int sub_6A7C8( int a1, int a2);
extern int sub_6A7C8(int16_t a1, int16_t a2);
// plna signatura: int sub_6AB1B();
extern int sub_6AB1B();
// plna signatura: int sub_6AB4E();
extern int sub_6AB4E();
// plna signatura: void sub_6AB9A();
extern void sub_6AB9A();
// plna signatura: _BOOL1 sub_6AD3E();
extern _BOOL1 sub_6AD3E();
// plna signatura: int DesignComputerClick_6AD7C(int result, _WORD *a2, _WORD *a3, int16_t *a4);
int DesignComputerClick_6AD7C(int result, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_6AE96( int a1);
extern char sub_6AE96(int16_t a1);
// plna signatura: int16_t sub_6AF9B( int a1, _WORD *a2, int16_t *a3);
int16_t sub_6AF9B( int16_t a1, _WORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_6B0EF( int a1, int a2, _WORD *a3);
void sub_6B0EF( int a1, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_6B247();
extern int sub_6B247();
// plna signatura: void sub_6B342( int a1, int a2);
extern void sub_6B342(int16_t a1, int16_t a2);
// plna signatura: int sub_6B3B4( int a1);
extern int sub_6B3B4();
// plna signatura: void sub_6B428( int a1);
extern void sub_6B428();
// plna signatura: int16_t sub_6B4D7( int a1);
extern int16_t sub_6B4D7(int16_t a1);
// plna signatura: int sub_6B519( int a1, int a2);
extern int16_t sub_6B519(int16_t a1, int16_t a2);
// plna signatura: int sub_6B577(int a1, int a2);
int16_t sub_6B577(int16_t a1, type_ship_design *a2);
int16_t CalcDesignArmor_6B77B(void);
uint8_t CalcDesignCombatSpeed_6B7CF(const type_ship_design_state *state);
int8_t DesignHasSpecial_6B7FF(const type_ship_design_state *state, int16_t special);
// plna signatura: char sub_6B82A(int a1);
extern char sub_6B82A();
// plna signatura: char sub_6B84A(int a1);
extern char sub_6B84A();
uint8_t CalcSpeedByLoad_6B86A(const type_ship_design_state *state);
// plna signatura: char sub_6B8D2();
extern char sub_6B8D2();
// plna signatura: int16_t sub_6B8DB();
extern int16_t sub_6B8DB();
// plna signatura: int16_t sub_6B8E5();
extern int16_t sub_6B8E5();
int GetDesignShieldStrength_6B8EF(void);
int CalcDesignStructure_6B91A(void);
// plna signatura: int16_t GetDesignCost_6B949();
extern int16_t GetDesignCost_6B949();
// plna signatura: void ShipDesignScreen_6B9B2(int a1, int a2, int16_t *a3);
void ShipDesignScreen_6B9B2(int a1, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_6C087( int a1);
extern void sub_6C087(int16_t a1);
// plna signatura: void sub_6C287( int a1);
extern void sub_6C287(int16_t a1);
void GetWeaponDamageText_6C47E(int16_t item, char *text, int16_t selected, int16_t row);
// plna signatura: int DrawShipDesignScreen_6C6CD();
extern int DrawShipDesignScreen_6C6CD();
// plna signatura: void sub_6C704();
extern void sub_6C704();
// plna signatura: char GetShipName_6C897(int a1, int a2, int a3, char *a4);
char GetShipName_6C897(int16_t a1, int16_t a2, int16_t a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_6C8F9( int a1, _WORD *a2, _WORD *a3, int16_t *a4, int16_t *a5);
int16_t sub_6C8F9( int16_t a1, _WORD *a2, _WORD *a3, int16_t *a4, int16_t *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_6C98D(int a1, int a2, int a3, int16_t *a4);
void sub_6C98D(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void CountKnownTechPrereqs_6D048( int a1, int a2);
extern int16_t CountKnownTechPrereqs_6D048(int16_t a1, int16_t a2);   /* wave 182: returns the prerequisite count */
// plna signatura: int sub_6D0DE(int a1, int a2);
extern int sub_6D0DE(int a1, int16_t a2);
// plna signatura: int sub_6D10F( int a1);
extern int sub_6D10F(int8_t a1);
// plna signatura: char sub_6D167();
extern char sub_6D167();
// plna signatura: char sub_6D191();
extern char sub_6D191();
// plna signatura: int sub_6D1B4( int a1, int a2, unsigned int a3, int a4);
extern int16_t sub_6D1B4(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void DrawDesignInfo_6D29C(void);
// plna signatura: int16_t sub_6E091( int a1);
extern int16_t sub_6E091(int16_t a1);
// plna signatura: int sub_6E1A0( int a1, int *a2);
int sub_6E1A0( int a1, int *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_6E1DC(int16_t a1);
// plna signatura: int16_t SetBlinkingFont_6E240( int a1, int a2);
extern int16_t SetBlinkingFont_6E240(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_6E2E8( int a1);
extern int16_t sub_6E2E8(int16_t a1);
// plna signatura: int sub_6E316( int a1);
extern int sub_6E316(int16_t a1);
// plna signatura: int16_t sub_6E369( int a1, int a2);
extern int16_t sub_6E369(int16_t a1, int16_t a2);
// plna signatura: int sub_6E38E( int a1, int a2, int a3);
extern int16_t sub_6E38E(int16_t a1, int16_t a2, int16_t a3);
int16_t CalcDesignShieldPoints_6E3D3(void);
int8_t CanAddSpecial_6E42E(void);
int8_t CanAddWeapon_6E571(void);
// plna signatura: int sub_6E60E( int a1, int a2, int a3);
extern int16_t sub_6E60E(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_6E69E( int a1, unsigned int a2);
extern int16_t sub_6E69E(int16_t a1, int16_t a2);
// plna signatura: void TechLevel_6E70A( int a1, int a2);
extern int16_t TechLevel_6E70A(int a1, int16_t a2);   /* wave 182: returns the tech level */
// plna signatura: void sub_6E777();
extern int sub_6E777();
// plna signatura: int sub_6E81F();
extern int sub_6E81F();
// plna signatura: void sub_6E862();
extern int sub_6E862();
// plna signatura: int sub_6E8DA( int a1);
extern int sub_6E8DA(int16_t a1);
// plna signatura: void sub_6EA48( int a1, int a2);
extern void sub_6EA48(int16_t a1, int16_t a2);
// plna signatura: int sub_6EC74( int a1, int a2, int a3, unsigned int a4, int a5);
extern int sub_6EC74(int16_t a1, int16_t a2, int16_t a3, uint16_t a4, int16_t a5);
// plna signatura: _BOOL2 IsBeamWeapon_6EDAE( int a1);
extern _BOOL2 IsBeamWeapon_6EDAE(int16_t a1);
// plna signatura: int sub_6EDC6( int a1);
extern int16_t sub_6EDC6(int16_t a1);
// plna signatura: int CalcWeaponDamage_6EE8E(int a1, int a2, int a3, int a4, unsigned int a5, int a6);
extern int CalcWeaponDamage_6EE8E(int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint16_t a5, int16_t a6);
// plna signatura: int16_t GetWeaponType_6EFEB( int a1);
extern int16_t GetWeaponType_6EFEB(int16_t a1);
void GetWeaponArcText_6EFF8(int8_t arc, char *text);
void GetWeaponModsText_6F07F(int mods, char *text);
// plna signatura: char sub_6F11C( int a1);
extern char sub_6F11C();
// plna signatura: int sub_6F1CC( unsigned int a1);
extern int16_t sub_6F1CC(int16_t a1);
// plna signatura: char *GetTechDescLbxName_6F23C(char *a1);
char *GetTechDescLbxName_6F23C(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_6F280();
extern int sub_6F280();
// plna signatura: int sub_6F52D();
extern int sub_6F52D();
// plna signatura: void sub_6F544( int a1, int a2);
extern void sub_6F544(int16_t a1, int16_t a2);
// plna signatura: int sub_6F5C1( int a1, int a2, int a3, int a4);
extern int sub_6F5C1(int16_t a1, uint16_t a2, int16_t a3, int8_t a4);
int sub_6F826(void);
extern int sub_6F826(void);
int sub_6F83B(void);
extern int sub_6F83B(void);
int sub_6F850(void);
extern int sub_6F850(void);
int SetSaveScreenHelp_6F865(void);
extern int SetSaveScreenHelp_6F865(void);
int SetSettingsScreenHelp_6F87A(void);
extern int SetSettingsScreenHelp_6F87A(void);
// plna signatura: void sub_6F88F( int a1);
extern void sub_6F88F(int16_t a1);
// plna signatura: void sub_6F95F(int a1);
extern void sub_6F95F();
// plna signatura: void sub_6F9BD(int a1, int a2);
extern void sub_6F9BD(int a1, int16_t a2);
int sub_6FAC0(void);
extern int sub_6FAC0(void);
int sub_6FAD5(void);
extern int sub_6FAD5(void);
// plna signatura: void sub_6FAEA( int a1, int a2);
extern void sub_6FAEA(int16_t a1, int16_t a2);
// plna signatura: int sub_6FB1F( int a1, int a2);
extern int sub_6FB1F(int16_t a1, int16_t a2);
int sub_6FB5E(void);
extern int sub_6FB5E(void);
int sub_6FB73(int16_t a1, int16_t a2);
int sub_6FB88(int16_t a1, int16_t a2);
// plna signatura: _DWORD *GetHelpEntryTitle_6FBEA(char *a1, int a2);
_DWORD *GetHelpEntryTitle_6FBEA(char *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_6FC59(int a1, int a2);
extern void sub_6FC59(int16_t a1, int a2);
// plna signatura: int sub_6FC7E(int result, int a2, int a3, int a4);
extern int sub_6FC7E(int result, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int SaveHelpList_6FCAB();
extern int SaveHelpList_6FCAB();
// plna signatura: void RestoreHelpList_6FCCE();
extern void RestoreHelpList_6FCCE();
// plna signatura: int sub_6FD10(int a1, int a2);
extern int sub_6FD10();
// plna signatura: int sub_6FD24( int a1, int a2);
extern int sub_6FD24(int16_t a1, int16_t a2);
void sub_6FF08(int16_t a2);
// plna signatura: _BOOL1 sub_7020A(int a1);
extern _BOOL1 sub_7020A(int16_t a1);
// plna signatura: _BOOL1 sub_7022D( int a1);
extern _BOOL1 sub_7022D(int16_t a1);
// plna signatura: int sub_702C5();
extern int sub_702C5();
// plna signatura: void sub_702EA( int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_702EA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: int16_t sub_704A6(int a1, int a2, int a3, int a4, int a5, int16_t *a6);
int16_t sub_704A6(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_70602(int a1, int a2, int a3, int a4, int a5, int16_t *a6);
int16_t sub_70602(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t *a6);   /* wave 164: the shared tail returns a height; wave 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7078B(int a1, int a2, int a3, int a4);
extern int sub_7078B(void);
// plna signatura: void sub_70875();
extern void sub_70875();
// plna signatura: void sub_70F02( int a1, int a2);
extern void sub_70F02(int16_t a1, int16_t a2);
// plna signatura: int sub_7109B();
extern int16_t sub_7109B();
// plna signatura: int16_t sub_71198( unsigned int a1);
extern int16_t sub_71198(uint16_t a1);
// plna signatura: int16_t sub_711E6( int a1);   /* wave 161 */
extern int16_t sub_711E6(int16_t a1);   /* wave 161: returns the panel height */
// plna signatura: int16_t sub_712D8();
extern int16_t sub_712D8();
// plna signatura: int sub_712E1();
extern int sub_712E1();
// plna signatura: int16_t sub_71315( int a1, int16_t *a2, int16_t *a3, _WORD *a4);
int16_t sub_71315( int16_t a1, int16_t *a2, int16_t *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7139F( int a1, _WORD *a2, _WORD *a3);
int sub_7139F( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_713CE(char *a1);
void sub_713CE(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_71465( int a1);
extern int16_t sub_71465(int16_t a1);
// plna signatura: char sub_714A1( int a1);
extern char sub_714A1(int16_t a1);
// plna signatura: void DrawFleetDestinationInfo_71506();
extern void DrawFleetDestinationInfo_71506();
// plna signatura: int16_t sub_71A17();
extern int16_t sub_71A17();
// plna signatura: int16_t sub_71A37( int a1);
extern int16_t sub_71A37(int16_t a1);
// plna signatura: int sub_71B0E( int a1, int a2);
extern int sub_71B0E(int16_t a1, int a2);
// plna signatura: char sub_71B1C();
extern char sub_71B1C();
// plna signatura: int sub_71B91();
extern int sub_71B91();
// plna signatura: int16_t sub_71C01();
extern int16_t sub_71C01();
// plna signatura: char sub_71CE7();   /* wave 163 */
extern char sub_71CE7();
// plna signatura: char sub_71DD8( int a1);   /* wave 163 */
extern char sub_71DD8(int16_t a1);
// plna signatura: char sub_71F35( int a1);   /* wave 163 */
extern char sub_71F35(int16_t a1);
// plna signatura: char sub_7209D( int a1);   /* wave 163 */
extern char sub_7209D(int16_t a1);
// plna signatura: int16_t sub_721EB();
extern int16_t sub_721EB();
// plna signatura: void sub_7226A( int a1);
extern void sub_7226A(int16_t a1);
// plna signatura: void sub_7229E( int a1, int a2);
extern void sub_7229E(int16_t a1, int8_t a2);
// plna signatura: char sub_72346( int a1);   /* wave 163 */
extern char sub_72346(int16_t a1);
// plna signatura: _BOOL1 sub_724CF( int a1);
extern _BOOL1 sub_724CF(int16_t a1);
// plna signatura: int sub_724E8(int a1, int a2);
extern int sub_724E8(int a1, uint16_t a2);
// plna signatura: char sub_7252F( int a1);
extern char sub_7252F(int16_t a1);
// plna signatura: int sub_72590();
extern int sub_72590();
// plna signatura: _BOOL1 sub_72617();
extern _BOOL1 sub_72617();
// plna signatura: _BOOL1 IsFleetOwnedByCurrentPlayer_72651( int a1);
extern _BOOL1 IsFleetOwnedByCurrentPlayer_72651(int16_t a1);
// plna signatura: int64_t sub_7267D( _WORD *a1, _WORD *a2, _WORD *a3, uint16_t *a4, _WORD *a5, _WORD *a6, uint16_t *a7, uint16_t *a8, _WORD *a9, int16_t *a10);
int64_t sub_7267D( _WORD *a1, _WORD *a2, _WORD *a3, uint16_t *a4, _WORD *a5, _WORD *a6, uint16_t *a7, uint16_t *a8, _WORD *a9, int16_t *a10);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_72A65();
extern int sub_72A65();
// plna signatura: int16_t sub_72AE4(intptr_t a1, _WORD *a2);   /* vlna 154 */
int16_t sub_72AE4(intptr_t a1, _WORD *a2);   /* vlna 105 + 154: a1 je ukazatel */
// plna signatura: char sub_72B33(int a1, int a2, int a3);
extern char sub_72B33(int a1, int16_t a2, char a3);
// plna signatura: int GetSelectedShipsScrapValue_72E61();
extern int GetSelectedShipsScrapValue_72E61();
// plna signatura: int sub_72EA6(int a1);
extern int sub_72EA6();
// plna signatura: int ShowCannotReceiveOrders_72EDF(int a1);
extern int ShowCannotReceiveOrders_72EDF();
// plna signatura: int sub_72F19();
extern int sub_72F19();
// plna signatura: int DrawFleetsScreen_72F92( int a1);
extern int DrawFleetsScreen_72F92();
// plna signatura: int sub_732D6( int a1, int a2, int a3);
extern int sub_732D6(int16_t a1);
// plna signatura: int sub_734A9( int a1);
extern int sub_734A9(int16_t a1);
// plna signatura: void sub_734F1( int a1);
extern void sub_734F1(int16_t a1);
// plna signatura: void sub_737A2();
extern void sub_737A2();
// plna signatura: void sub_73873();
extern void sub_73873();
// plna signatura: void FleetsScreen_73980(int a1, int16_t *a2, char *a3);
void FleetsScreen_73980(char *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_744CD(int a1, int a2, int a3, int a4);
_DWORD *sub_744CD(int16_t a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_74502();
extern void sub_74502();
// plna signatura: void sub_745A5(int a1, int a2);
extern void sub_745A5();
// plna signatura: void sub_7464A();
extern void sub_7464A();
// plna signatura: int sub_74900();
extern int sub_74900();
// plna signatura: void sub_74937();
extern void sub_74937();
// plna signatura: int sub_749F0(int a1, int a2, _WORD *a3, _WORD *a4);
int sub_749F0(int16_t a1, int16_t a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_74AB4(int a1, int a2, int a3);
extern char sub_74AB4(int a1, int16_t a2, char a3);
// plna signatura: char ConfirmScrapShip_74AFE(int a1, int16_t *a2, int a3, int a4);
char ConfirmScrapShip_74AFE(int16_t a1, int16_t *a2, int16_t a3, char a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_74E04(int result);
extern int sub_74E04();
// plna signatura: int sub_74E4A();
extern int16_t sub_74E4A();
// plna signatura: int sub_74ED8();
extern int16_t sub_74ED8();
// plna signatura: _BOOL1 sub_74F14();
extern _BOOL1 sub_74F14();
// plna signatura: int sub_74F51( int a1);
extern int16_t sub_74F51(int16_t a1);
// plna signatura: char sub_74F8A( int a1);
extern char sub_74F8A(int16_t a1);
// plna signatura: char CanRelocateBetweenStars_74FAA( int a1, int a2);
extern char CanRelocateBetweenStars_74FAA(int16_t a1, int16_t a2);
// plna signatura: char CanRelocateToStar_75035( int a1, int a2);
extern char CanRelocateToStar_75035(int16_t a1, int8_t a2);
// plna signatura: char SelectRelocationStar_75180(int16_t *a1, int16_t *a2, int a3);
char SelectRelocationStar_75180(int16_t *a1, int16_t *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int CancelShipRelocation_7522B( int a1);
extern int CancelShipRelocation_7522B(int16_t a1);
// plna signatura: void sub_7527A( int a1);
extern void sub_7527A(int16_t a1);
// plna signatura: int sub_75398();
extern int16_t sub_75398();
// plna signatura: int16_t *sub_753F2( int a1);
int16_t *sub_753F2( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_7545C( int a1);
extern void sub_7545C(int16_t a1);
// plna signatura: void sub_755D2();
extern void sub_755D2();
// plna signatura: int16_t sub_7563F( int a1);
extern int16_t sub_7563F(int16_t a1);
// plna signatura: int sub_75802(int result);
extern int sub_75802();
int sub_7585D(int a1);
// plna signatura: void sub_758D9( int a1);
extern void sub_758D9();
// plna signatura: int sub_75943( int a1);
extern int sub_75943(int16_t a1);
// plna signatura: int sub_75970( int a1, int a2);
extern int sub_75970(int16_t a1, int16_t a2);
// plna signatura: int sub_75999( int a1, int a2);
extern int sub_75999(int16_t a1, int a2);
// plna signatura: int sub_759D3();
extern int sub_759D3();
// plna signatura: char sub_759D9( int a1);
extern char sub_759D9(int16_t a1);
// plna signatura: int sub_75B5F( int a1, int a2, int a3, int16_t *a4, int a5);
int sub_75B5F( int16_t a1, int a2, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_75B80(int16_t *a1, int a2, int a3, int a4, int a5);
int16_t sub_75B80(int16_t *a1, int16_t a2, int16_t a3, int a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void SendFleetToStar_75D48( int a1);
extern void SendFleetToStar_75D48(int16_t a1);
int sub_75EE8(int16_t a1);
// plna signatura: char sub_75F79(_WORD *a1, _WORD *a2);
char sub_75F79(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_75FE2();
extern uint16_t sub_75FE2();
// plna signatura: int sub_76028( int a1, _WORD *a2, _WORD *a3);
int sub_76028( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_760D1( int a1, int a2, int a3, int a4);
extern int sub_760D1(int16_t a1, int a4);
// plna signatura: char sub_76127( int a1);
extern char sub_76127(int16_t a1);
// plna signatura: void DrawFleetLocationInfo_761A5();
extern void DrawFleetLocationInfo_761A5();
// plna signatura: void DrawShipDetails_7670E( int a1);
extern void DrawShipDetails_7670E(int16_t a1);
// plna signatura: int sub_76F22( int a1, int a2, int16_t *a3, int16_t *a4);
int sub_76F22( int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_77048( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int64_t a26, int a27);
extern int sub_77048(int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* vlna 101: ctyri registrove argumenty */
// plna signatura: int16_t sub_772C4( int a1);
extern int16_t sub_772C4(int8_t a1);
// plna signatura: int sub_77393();
extern int sub_77393();
// plna signatura: int16_t sub_773B7( int a1, _WORD *a2, _WORD *a3);
int16_t sub_773B7( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t ShowMessage_77423(int a1);
extern int16_t ShowMessage_77423();
// plna signatura: int16_t ShowWarningDialog_7743A(int a1);
extern int16_t ShowWarningDialog_7743A();
// plna signatura: void ConfirmDialog_77658(int a1);
extern int ConfirmDialog_77658();   /* wave 182: YES/NO */
// plna signatura: int DrawWarningDialog_77860();
extern int DrawWarningDialog_77860();
// plna signatura: int DrawConfirmDialog_778E4();
extern int DrawConfirmDialog_778E4();
// plna signatura: void sub_77961();
extern void sub_77961();
// plna signatura: int16_t sub_779FC(int a1, int a2);
extern int16_t sub_779FC();
// plna signatura: int sub_77A74( unsigned int a1, int a2, int a3, int a4, int a5);
extern int sub_77A74(int16_t a1, int16_t a2, int16_t a3, int a4, int a5);
// plna signatura: int16_t *sub_77AE6( int a1, int a2);
int16_t *sub_77AE6( int16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t *GetPlanetName_77B28( int a1);
int16_t *GetPlanetName_77B28( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *GetPlanetNameRaw_77B42( int16_t a1);
char *GetPlanetNameRaw_77B42( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_77B4E();
extern int sub_77B4E();
// plna signatura: int sub_77BB1(int result);
extern int sub_77BB1();
// plna signatura: int sub_77BF1();
extern int sub_77BF1();
// plna signatura: int sub_77C07( int a1, int a2);
extern int sub_77C07(int16_t a1, int16_t a2);
// plna signatura: char sub_77C59( int a1, int a2);
extern char sub_77C59(int16_t a1, int16_t a2);
// plna signatura: char sub_77C78( int a1, int a2);
extern char sub_77C78(int16_t a1, int16_t a2);
// plna signatura: char sub_77C97( int a1, int a2);
extern char sub_77C97(int16_t a1, int16_t a2);
// plna signatura: char sub_77CB6( int a1, int a2);
extern char sub_77CB6(int16_t a1, int16_t a2);
// plna signatura: char sub_77CD5( int a1, int a2);
extern char sub_77CD5(int16_t a1, int16_t a2);
// plna signatura: char sub_77CF4( int a1, int a2);
extern char sub_77CF4(int16_t a1, int16_t a2);
// plna signatura: char sub_77D13( int a1, int a2);
extern char sub_77D13(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_77D32( int a1, int a2);
extern int16_t sub_77D32(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_77D69( int a1, int a2, int a3);
extern int16_t sub_77D69(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_77D8E( int a1, int a2, int a3);
extern char sub_77D8E(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_77DB2( int a1, int a2, int a3);
extern char sub_77DB2(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_77DD6( int a1, int a2, int a3);
extern char sub_77DD6(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int16_t sub_77DFA( int a1, int a2, int a3);
extern int16_t sub_77DFA(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char FormatPlanetName_77E1F( int a1, char *a2, int a3);
char FormatPlanetName_77E1F( int16_t a1, char *a2, int8_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_77EED();
extern _BOOL1 sub_77EED();
// plna signatura: char sub_77F5D( int a1);
extern char sub_77F5D(int16_t a1);
// plna signatura: int sub_77F73( int a1);
extern int sub_77F73(int16_t a1);
// plna signatura: int GetShipListOwner_77FE9( int a1);
extern int GetShipListOwner_77FE9(int16_t a1);
// plna signatura: int16_t GetShipOwner_77FF5( int a1);
extern int16_t GetShipOwner_77FF5(int16_t a1);
// plna signatura: int16_t GetFleetFirstShip_78013( int a1);
extern int16_t GetFleetFirstShip_78013(int16_t a1);
// plna signatura: int BuildPlayerShipList_7802A(int a1, int a2, int a3);
extern int16_t BuildPlayerShipList_7802A(int a1, int16_t a2, int16_t a3);
// plna signatura: _BOOL1 sub_780D3();
extern _BOOL1 sub_780D3();
// plna signatura: _BOOL1 sub_78182( int a1);
extern _BOOL1 sub_78182(int16_t a1);
// plna signatura: int sub_7819E( int a1, int a2);
extern int16_t sub_7819E(int16_t a1, int16_t a2);
// plna signatura: char sub_7826A( int a1, int a2);
extern char sub_7826A(int16_t a1, int16_t a2);
// plna signatura: char sub_782ED( int a1);
extern char sub_782ED(int16_t a1);
// plna signatura: int sub_7832B( int a1, int a2);
extern int sub_7832B();
// plna signatura: int16_t GetFleetHead_7836A( int a1);   /* vlna 158 */
extern int16_t GetFleetHead_7836A(int16_t a1);   /* vlna 158: vraci vybranou lod */
// plna signatura: char sub_78398();
extern char sub_78398();
// plna signatura: int16_t sub_783ED( int a1);
extern int16_t sub_783ED(int16_t a1);
// plna signatura: char sub_7843D( int a1, int a2);
char sub_7843D(int16_t a1, type_ship *a2);
// plna signatura: _BOOL1 sub_78457( int a1, int a2);
extern _BOOL1 sub_78457(int16_t a1, int16_t a2);
// plna signatura: int16_t *GetPlayerNameStr_78477( int a1);
int16_t *GetPlayerNameStr_78477( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char GetPlayerName_784A0( int a1, char *a2);
char GetPlayerName_784A0( int16_t a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_784F0( int a1, int a2);
extern int16_t sub_784F0(int16_t a1, int16_t a2);
// plna signatura: void sub_78507();
extern void sub_78507();
// plna signatura: int RedirectAllRelocations_785EC(int result, int a2);
extern int RedirectAllRelocations_785EC(int result, int16_t a2);
// plna signatura: int sub_7862B(int a1, int a2, _WORD *a3);
int sub_7862B(int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_786E9( int a1, int a2);
extern int sub_786E9(int16_t a1, int16_t a2);
// plna signatura: int sub_7872E( int a1);
extern int sub_7872E(int16_t a1);
// plna signatura: int16_t sub_78770( int a1);
extern int16_t sub_78770(int16_t a1);
// plna signatura: int sub_787EA( int a1, int a2, int a3);
extern int sub_787EA(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_78800( int a1);   /* vlna 147 */
int sub_78800(int16_t a1);   /* vlna 147: vraci nalezeny index */
// plna signatura: int sub_78879( int a1);
extern int16_t sub_78879(int16_t a1);
// plna signatura: int16_t sub_78889( int a1);
extern int16_t sub_78889(int16_t a1);
// plna signatura: int16_t sub_788A2( int a1);
extern int16_t sub_788A2(int16_t a1);
int sub_788AE(int16_t a1);
extern int sub_788AE(int16_t a1);
// plna signatura: int16_t sub_789D4();   /* vlna 158 */
extern int16_t sub_789D4();   /* vlna 158: vraci index lodi */
// plna signatura: int sub_78ABA( int a1);
extern int sub_78ABA(int16_t a1);
int sub_78B0E(int16_t a1);   /* wave 184: returns esi, the group index */
// plna signatura: int16_t sub_78B93( int a1);
extern int16_t sub_78B93(int16_t a1);
// plna signatura: int16_t sub_78BB2( int a1);
extern int16_t sub_78BB2(int16_t a1);
// plna signatura: int16_t sub_78BCF( int a1);
extern int16_t sub_78BCF(int16_t a1);
// plna signatura: int sub_78BEC( int a1);
extern int sub_78BEC(int16_t a1);
// plna signatura: _BOOL1 sub_78C5B( int a1);
extern _BOOL1 sub_78C5B(int16_t a1);
// plna signatura: _BOOL1 sub_78C94( int a1, int a2);
extern _BOOL1 sub_78C94(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_78CDB( int a1, int a2);
extern int16_t sub_78CDB(int16_t a1, int16_t a2);
int sub_78CF2(int16_t a1);
// plna signatura: int sub_78D3E( int a1);
extern int sub_78D3E(int16_t a1);
// plna signatura: _BOOL1 sub_78D71( int a1, int a2);
extern _BOOL1 sub_78D71(int16_t a1, int16_t a2);
int sub_78D86(int a1);
// plna signatura: int DecodeShipLocation_78E07(int result);
extern int DecodeShipLocation_78E07();
// plna signatura: int sub_78E2D( int a1, int16_t *a2);
int sub_78E2D( int a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void ValidatePlanetOrbits_78E67();
extern void ValidatePlanetOrbits_78E67();
// plna signatura: _BOOL1 StarHasContactedColony_78F4B( int a1);
extern _BOOL1 StarHasContactedColony_78F4B(int16_t a1);
// plna signatura: char HasContactWith_78FB8( int a1, int a2);
extern char HasContactWith_78FB8(int16_t a1, int16_t a2);
// plna signatura: void DecreaseMapZoom_78FE6();
extern void DecreaseMapZoom_78FE6();
// plna signatura: _BOOL1 sub_79001( int a1);
extern _BOOL1 sub_79001(int16_t a1);
// plna signatura: _BOOL1 sub_79037( int a1);
extern _BOOL1 sub_79037();
// plna signatura: int GetMapScaleForZoom_790A4( int a1);
extern int16_t GetMapScaleForZoom_790A4(int16_t a1);
void BuildPlayerColorRamp_79138(int16_t player, int16_t font, uint8_t *ramp, int8_t brighten);
// plna signatura: int ScaleToMapScale_7926C( int a1);
extern int ScaleToMapScale_7926C(int16_t a1);
// plna signatura: int ScaleFromMapScale_7927F( int a1);   /* vlna 89k */
extern int ScaleFromMapScale_7927F(int16_t a1);   /* wave 182: full prototype, callers traced from the asm */
int sub_79293(int16_t a1);
// plna signatura: _BOOL2 IsNormalStar_792A9( int a1);
extern _BOOL2 IsNormalStar_792A9(int16_t a1);
// plna signatura: int sub_792C3();
extern int sub_792C3();
// plna signatura: void sub_7962C();
extern void sub_7962C();
// plna signatura: int sub_7966E( int a1);
extern int sub_7966E();
// plna signatura: int16_t IncreaseMapZoom_796BF();
extern int16_t IncreaseMapZoom_796BF();
// plna signatura: int IncreaseMapZoomChecked_796E2();
extern int16_t IncreaseMapZoomChecked_796E2();
// plna signatura: void sub_7971F();
extern void sub_7971F();
// plna signatura: int sub_79756();
extern int sub_79756();
// plna signatura: int sub_797DD();
extern int sub_797DD();
// plna signatura: char sub_7987A( int a1);
extern char sub_7987A(int16_t a1);
// plna signatura: _BOOL1 sub_798C4( int a1);
extern _BOOL1 sub_798C4(int16_t a1);
// plna signatura: int16_t sub_798D2();
extern int16_t sub_798D2();
// plna signatura: int GetMapZoomIndex_79917();
extern int GetMapZoomIndex_79917();
int16_t CountStarOwners_79979(int16_t star);
void CountStarColonies_799F7(int16_t star, int16_t *counts, int16_t *numOwners, int8_t knownOnly);
// plna signatura: char sub_79AE8( int a1);
extern char sub_79AE8();
// plna signatura: char CountStarPlanets_79B2D( int a1);
extern char CountStarPlanets_79B2D(int16_t a1);
// plna signatura: int sub_79B73( int a1);
extern int16_t sub_79B73(int16_t a1);
// plna signatura: char sub_79BAE( int a1);
extern char sub_79BAE(int16_t a1);
// plna signatura: int sub_79BEB( int a1, int a2);
extern int16_t sub_79BEB(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_79C1D( int a1);
extern _BOOL1 sub_79C1D(int16_t a1);
// plna signatura: int16_t GetStarPlanet_79C54( int a1, int a2);
extern int16_t GetStarPlanet_79C54(int16_t a1, int16_t a2);
// plna signatura: char GetPlanetIndexInSystem_79C6B( int a1);
extern char GetPlanetIndexInSystem_79C6B(int16_t a1);
// plna signatura: int16_t sub_79CD2( int a1, int a2);
extern int16_t sub_79CD2(int16_t a1, int16_t a2);
// plna signatura: int sub_79CF9(int a1, int a2);
int8_t sub_79CF9(type_player *a1, type_star *a2);
// plna signatura: _BOOL1 HasColonyAtStar_79D1C( int a1, int a2);
extern _BOOL1 HasColonyAtStar_79D1C(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_79D40(int a1);
_BOOL1 sub_79D40(type_star *a1);
// plna signatura: _BOOL1 sub_79D48(int a1);
_BOOL1 sub_79D48(type_star *a1);
// plna signatura: int sub_79D50(int a1, int a2);   /* vlna 146 */
int8_t sub_79D50(int a1, type_star *a2);
// plna signatura: int sub_79D68( int a1, int a2);
extern int sub_79D68(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_79D86(int a1, int a2);
extern _BOOL1 sub_79D86(int16_t a2);
// plna signatura: int sub_79DEA(int a1, int a2);   /* vlna 148 */
int sub_79DEA(int8_t a1, int16_t a2);   /* vlna 148: sourozenec sub_79D68, bajt +3Dh */
// plna signatura: _BOOL1 IsPlayerOmniscient_79E06( int a1);
extern _BOOL1 IsPlayerOmniscient_79E06(int16_t a1);
// plna signatura: char IsStarExploredBy_79E32( int a1, int a2);
extern char IsStarExploredBy_79E32(int8_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_79E4D( int a1, int a2);
extern _BOOL1 sub_79E4D(int8_t a1, int16_t a2);
// plna signatura: int sub_79E8D( int a1);
extern int16_t sub_79E8D(int16_t a1);
// plna signatura: int RandomPreserveSeed_79F05(unsigned int a1);
extern int RandomPreserveSeed_79F05();
// plna signatura: int sub_79F26(int a1, int a2, int a3);
extern int sub_79F26(int a1, int16_t a2, int8_t a3);
// plna signatura: int sub_79FA6();
extern int sub_79FA6();
// plna signatura: int sub_79FDB();
extern int sub_79FDB();
void SetMapLabelFont_7A00A(int16_t player, int8_t brighten, uint8_t font);
// plna signatura: char ApplySoundSettings_7A06C();
extern char ApplySoundSettings_7A06C();
// plna signatura: int16_t sub_7A0D9( int a1);
extern int16_t sub_7A0D9(int16_t a1);
// plna signatura: _BOOL1 IsOrionStar_7A115( int a1);
extern _BOOL1 IsOrionStar_7A115(int16_t a1);
bool HasStarOnlyOutposts_7A133(int16_t star);
int16_t GetStarDisplayOwner_7A1A8(int16_t star, int16_t player);
// plna signatura: int ShowMessageByType_7A25F(_BYTE *a1, int a2, int a3);
int ShowMessageByType_7A25F(_BYTE *a1, int a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7A352(int a1);
extern int16_t sub_7A352();
// plna signatura: int sub_7A371(int result, int a2, int16_t *a3);
int sub_7A371(int result, int a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int FindStarAt_7A3E3( int a1, int a2);
extern int FindStarAt_7A3E3(int16_t a1, int16_t a2);
uint8_t GetMapLabelFont_7A440();
// plna signatura: char sub_7A47A( int a1, _WORD *a2);
char sub_7A47A( int16_t a1, _WORD *a2);   /* vlna 105: skutecny prototyp; vlna 127: vraci cl */
// plna signatura: char sub_7A523( int a1);
extern char sub_7A523();
// plna signatura: int sub_7A54F();
extern int16_t sub_7A54F();
// plna signatura: _DWORD *sub_7A586(int a1, int a2, int a3, _WORD *a4, _WORD *a5);
_DWORD *sub_7A586(int a1, int16_t a2, int16_t a3, _WORD *a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7A5F7( int a1, int a2, int a3, int a4, int a5, int a6);
extern int sub_7A5F7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t a6);
// plna signatura: int sub_7A795();
extern int sub_7A795();
// plna signatura: int16_t sub_7A7CF();
extern int16_t sub_7A7CF();
// plna signatura: void sub_7A7EC();
extern void sub_7A7EC();
// plna signatura: _BOOL1 sub_7A7F6();
extern _BOOL1 sub_7A7F6();
// plna signatura: void LoadHStrings_7A816();
extern void LoadHStrings_7A816();
// plna signatura: char *GetHString_7A990( unsigned int a1);
char *GetHString_7A990( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_7A9B1(int a1, char *a2, int16_t *a3);
void sub_7A9B1(char *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7AA05();
extern int sub_7AA05();
// plna signatura: char *GetFontsLbxName_7AA33(char *a1);
char *GetFontsLbxName_7AA33(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int SaveLanguageIni_7AA79();
extern int SaveLanguageIni_7AA79();
// plna signatura: int GetHeroDataLbxName_7AAD3(_DWORD *a1);
int GetHeroDataLbxName_7AAD3(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_7AB13(int a1, int a2);
extern void sub_7AB13();
// plna signatura: int sub_7ABA6(int a1);
extern int sub_7ABA6();
// plna signatura: void sub_7ABD7();
extern void sub_7ABD7();
// plna signatura: int sub_7AC30( int a1, int a2, _WORD *a3);
int sub_7AC30( int16_t a1, int a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AssignHomeStarNames_7AC71();
extern void AssignHomeStarNames_7AC71();
// plna signatura: char sub_7AD13(int a1, int a2);
extern char sub_7AD13();
// plna signatura: void sub_7B020(int a1, int a2, int a3, int16_t *a4);
void sub_7B020(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7B0B4( int a1, int a2);
extern int sub_7B0B4(int16_t a1, int16_t a2);
// plna signatura: int sub_7B0FB( int a1, int a2, int a3, int a4);
extern int sub_7B0FB(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void EnsureHomeSystemPlanets_7B11A( int a1);
extern void EnsureHomeSystemPlanets_7B11A(int16_t a1);
// plna signatura: int16_t EnforceMinSatellites_7B22B( int a1, int a2, int16_t *a3, int a4);
int16_t EnforceMinSatellites_7B22B( int16_t a1, int16_t a2, int16_t *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7B45C( int a1, unsigned int a2, int a3);
extern int sub_7B45C(int16_t a1, int8_t a2, int16_t a3);
// plna signatura: int sub_7B4B4( int a1);
extern int sub_7B4B4(int16_t a1);
// plna signatura: uint8_t *sub_7B4DA( int a1, int a2);
uint8_t *sub_7B4DA( int16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7B5B2( int a1, int a2);
extern int sub_7B5B2(int16_t a1, int16_t a2);
// plna signatura: int sub_7B5D3( int a1, int a2);
extern int sub_7B5D3(int16_t a1, uint8_t a2);
// plna signatura: int sub_7B5E4( int a1, int a2);
extern int sub_7B5E4(int16_t a1, int16_t a2);
// plna signatura: void sub_7B631();
extern void sub_7B631();
// plna signatura: int GenerateGalaxy_7B8CD();   /* vlna 79: vraci 0/1 */
extern int GenerateGalaxy_7B8CD();
// plna signatura: int sub_7BBB6();
extern int sub_7BBB6();
// plna signatura: int sub_7BBBC();
extern int sub_7BBBC();
// plna signatura: int PickOrionSwapStar_7BD87();   /* wave 184: returns a star index */
extern int16_t PickOrionSwapStar_7BD87();
// plna signatura: int sub_7BF5D(int a1, int a2, int a3, int a4);
extern int sub_7BF5D();
// plna signatura: void sub_7C107( int a1, int a2, int a3);
extern void sub_7C107(int16_t a1, int16_t a2, int a3);
// plna signatura: _BOOL1 sub_7C396( int a1);
extern _BOOL1 sub_7C396(int16_t a1);
// plna signatura: int CreatePlanetAtOrbit_7C3C4( int a1, int a2, int a3, int a4);
extern int CreatePlanetAtOrbit_7C3C4(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void SetupHomeSystems_7C4AF();
extern void SetupHomeSystems_7C4AF();
// plna signatura: void ShufflePlayerOrder_7C6EF(int a1);
extern void ShufflePlayerOrder_7C6EF();
// plna signatura: int sub_7C73D( int a1);
extern int sub_7C73D(int16_t a1);
// plna signatura: void PlaceHomeWorlds_7C78E();
extern void PlaceHomeWorlds_7C78E();
// plna signatura: _BOOL1 sub_7C8E6( int a1);
extern _BOOL1 sub_7C8E6(int16_t a1);
// plna signatura: int16_t PickRandomStarPlanet_7C94E( int a1);
extern int16_t PickRandomStarPlanet_7C94E(int16_t a1);
// plna signatura: char UpgradeGuardedPlanet_7C9EE(uint8_t *a1, int a2);
char UpgradeGuardedPlanet_7C9EE(type_planet *a1, int16_t a2);
// plna signatura: char sub_7CB7C(int a1, int a2);
char sub_7CB7C(type_star *a1, int16_t a2);
// plna signatura: int16_t sub_7CCB5( int a1);   /* vlna 84: vraci orbitu */
extern int16_t sub_7CCB5(int16_t a1);
// plna signatura: int sub_7CDA3(_WORD *a1, _WORD *a2);
int sub_7CDA3(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7CDC0(_DWORD *a1, _DWORD *a2);
int sub_7CDC0(_DWORD *a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_7CDC5();
extern void sub_7CDC5();
// plna signatura: _BOOL1 sub_7D036();
extern _BOOL1 sub_7D036();
// plna signatura: int DrawSaveSlotList_7D061(_WORD *a1, _WORD *a2);
int DrawSaveSlotList_7D061(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_7D892();
_DWORD *sub_7D892();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7D8F3( unsigned int a1, int a2, int16_t *a3);
int sub_7D8F3( uint16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_7D954(int a1);
void sub_7D954(int a1);   /* vlna 111: spillnuty registrovy argument */
// plna signatura: void sub_7DA13();
extern void sub_7DA13();
char LoadGameSlots_7DA76(_WORD *a1, uint8_t a3, int a4);   /* wave 184: returns var_4 */
// plna signatura: void GameMenuScreen_7DD41(int a1, int16_t *a2, char *a3);
void GameMenuScreen_7DD41(int a1, char *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void GameSettingsScreen_7E00F(_WORD *a1);
void GameSettingsScreen_7E00F(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void ChooseSaveSlot_7E154(int a1);
void ChooseSaveSlot_7E154(int a1);   /* vlna 110: spillnuty registrovy argument (&var_C volajiciho) */
// plna signatura: int sub_7E514(int a1, int a2, int16_t *a3);
int sub_7E514(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7E59A(int a1, unsigned int a2, int16_t *a3);
int16_t sub_7E59A(int a1, unsigned int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void GetFileDateString_7E609(int a1, _BYTE *a2);
void GetFileDateString_7E609(int a1, _BYTE *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_7E6C1( unsigned int a1, char *a2, char *a3);
char *sub_7E6C1( uint16_t a1, char *a2, char *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_7E752(int a1);
extern void sub_7E752();
// plna signatura: void DrawSaveGameList_7E7FF(int a1, int a2, int a3, int a4);
extern void DrawSaveGameList_7E7FF();
// plna signatura: char LoadMonthNames_7E913();
extern char LoadMonthNames_7E913();
// plna signatura: _DWORD *sub_7EA5C(int a1, int a2, int a3, int16_t *a4);
_DWORD *sub_7EA5C(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_7ED66(int a1, int a2);
extern int sub_7ED66();
// plna signatura: _DWORD *sub_7EDC4(int16_t *a1);
_DWORD *sub_7EDC4(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_7EDD9(int16_t *a1, unsigned int a2);
_DWORD *sub_7EDD9(int16_t *a1, unsigned int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_7EDF2(int16_t *a1, int a2, int a3, unsigned int a4);
_DWORD *sub_7EDF2(int16_t *a1, int a2, int a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _WORD *sub_7EFEF();
_WORD *sub_7EFEF();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_7F14C();
extern char sub_7F14C();
// plna signatura: void DrawGameMenuScreen_7F206();
extern void DrawGameMenuScreen_7F206();
// plna signatura: void sub_7F701(int a1, int a2);
extern void sub_7F701();
// plna signatura: void DrawGameSettingsScreen_7FA28();
extern void DrawGameSettingsScreen_7FA28();
// plna signatura: void LoadSaveScreen_8012F(int a1, int a2);
extern void LoadSaveScreen_8012F(void);
// plna signatura: int sub_803D9();
extern int sub_803D9();
// plna signatura: char InitMainMenu_804B7(_WORD *a1);
char InitMainMenu_804B7(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void LoadSaveSlotNames_80556();
extern void LoadSaveSlotNames_80556();
// plna signatura: void sub_80658(char *a1);
void sub_80658(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_806A2(char *a1, int a2);
int sub_806A2(char *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t ConfirmSaveGame_80715(_WORD *a1);
int16_t ConfirmSaveGame_80715(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char ConfirmLoadGame_807A6(_WORD *a1);
char ConfirmLoadGame_807A6(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_80841();
extern int sub_80841();
int sub_8086D(void);
extern int sub_8086D(void);
// plna signatura: void sub_80892();
extern void sub_80892();
// plna signatura: int sub_80918( int a1);
extern int sub_80918(int8_t a1);
// plna signatura: void sub_809AE( int a1);
extern void sub_809AE();
// plna signatura: int SetupMainMenuButtons_80AE4();
extern int SetupMainMenuButtons_80AE4();
// plna signatura: int sub_80C6F( int a1, int a2);
extern int sub_80C6F();
// plna signatura: char sub_80C8A( int a1, int a2);
extern char sub_80C8A(int16_t a1, int a2);
// plna signatura: int PlayMainMenuAnimation_80DB4(int a1, int a2, int a3, int a4);
extern int16_t PlayMainMenuAnimation_80DB4();
// plna signatura: char sub_810C7(int16_t *a1);
char sub_810C7(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_81147();
extern void sub_81147();
// plna signatura: int sub_81381();
extern int sub_81381();
// plna signatura: void sub_81395();
extern void sub_81395();
// plna signatura: void DrawMainMenuScreen_813A4(int16_t *a1);
void DrawMainMenuScreen_813A4(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8152B();
extern int sub_8152B();
// plna signatura: int sub_81547(int a1, int a2);
extern int sub_81547();
// plna signatura: void ShowCredits_8156B(int a1, int a2, int16_t *a3);
void ShowCredits_8156B(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void MainMenuScreen_816F2(int a1, int a2, int a3, int16_t *a4);
void MainMenuScreen_816F2(int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_81ABE(int a1, int a2, int a3, int16_t *a4);
void sub_81ABE(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *GetCreditsLbxName_81B7C(char *a1);
char *GetCreditsLbxName_81B7C(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_81CD3( unsigned int a1, int a2, unsigned int a3);
extern int sub_81CD3(uint8_t a1, int16_t a3);
// plna signatura: int InitCheatCodes_81D15(int a1, int a2);
extern int InitCheatCodes_81D15();
// plna signatura: unsigned int sub_81D73();
extern unsigned int sub_81D73();
// plna signatura: unsigned int sub_821A6(uint16_t *a1, uint16_t *a2, _WORD *a3, _WORD *a4);
unsigned int sub_821A6(uint16_t *a1, uint16_t *a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_822AF();
extern void sub_822AF();
// plna signatura: _DWORD *AllocMainScreenBuffers_82348();
_DWORD *AllocMainScreenBuffers_82348();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_8238B( int a1, int a2);
extern int16_t sub_8238B(int16_t a1, int16_t a2);
// plna signatura: int sub_8249C(int16_t *a1);
int sub_8249C(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ProcessAudienceRequests_8250C(int16_t *a1);
int ProcessAudienceRequests_8250C(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_825A8(int a1, _WORD *a2, int a3, int a4);
void sub_825A8(int16_t a1, _WORD *a2, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t ApplyCheatCode_82809(int a1, char *a2);
int16_t ApplyCheatCode_82809(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_82AC1();
extern void sub_82AC1();
// plna signatura: int sub_82BE8(int result, int a2, int a3);
extern int sub_82BE8(int result, int16_t a2, char a3);
// plna signatura: int sub_82CB7(int result, int a2, int a3);
extern int sub_82CB7(int result, int16_t a2, int8_t a3);
// plna signatura: int sub_82D82();
extern int sub_82D82();
// plna signatura: int sub_82D9B();
extern int sub_82D9B();
// plna signatura: int WorldToMapCoords_82DC8(_WORD *a1, _WORD *a2);
int WorldToMapCoords_82DC8(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_82DFF(int16_t *a1, int16_t *a2, int a3);
int16_t sub_82DFF(int16_t *a1, int16_t *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_8302C(int16_t *a1, int a2, int a3);
_BOOL1 sub_8302C(int16_t *a1, int16_t a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t TryOpenColonyScreen_8310E(char *a1, _WORD *a2);
int16_t TryOpenColonyScreen_8310E(char *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_831B1(int a1, int a2, int a3, int16_t *a4);
void sub_831B1(int16_t a1, uint8_t a2, uint8_t a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_83411(_WORD *a1, int a2, int a3);
int16_t sub_83411(_WORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int HandleAudienceRequest_8354E(int a1, int a2, int16_t *a3);
uint16_t HandleAudienceRequest_8354E(int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_83669( int a1);
extern void sub_83669(int16_t a1);
// plna signatura: void sub_83741( int a1);
extern void sub_83741(int16_t a1);
// plna signatura: void sub_83B02( int a1);
extern void sub_83B02(int16_t a1);
// plna signatura: void sub_83BF9();
extern void sub_83BF9();
// plna signatura: char sub_83D06();
extern char sub_83D06();
// plna signatura: void sub_83DEA();
extern void sub_83DEA();
// plna signatura: void sub_83EFD(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern void sub_83EFD(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6, int16_t a7);
// plna signatura: int sub_84357();
extern int sub_84357();
// plna signatura: void sub_843B3();
extern void sub_843B3();
// plna signatura: int DrawMainMapArea_8440E();
extern int DrawMainMapArea_8440E();
// plna signatura: void DrawMainScreenView_84555(_DWORD *a1);
void DrawMainScreenView_84555(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_849CC( int a1);
extern void sub_849CC();
// plna signatura: void DrawMainScreenFrame_84A95( int a1);
extern void DrawMainScreenFrame_84A95(int16_t a1);
// plna signatura: void sub_84BCE();
extern void sub_84BCE();
// plna signatura: void sub_84DB2( int a1);
extern void sub_84DB2();
// plna signatura: int16_t DrawMainScreen_84E9D();
extern int16_t DrawMainScreen_84E9D();
// plna signatura: void sub_84F8F();
extern void sub_84F8F();
// plna signatura: void DrawStarBackground_8500F();
extern void DrawStarBackground_8500F();
// plna signatura: void sub_8520C();
extern void sub_8520C();
// plna signatura: void sub_85320();
extern void sub_85320();
// plna signatura: void DrawAudienceRequest_853D3();
extern void DrawAudienceRequest_853D3();
// plna signatura: int sub_854C0();
extern int sub_854C0();
// plna signatura: void DrawMapStars_85550();
extern void DrawMapStars_85550();
// plna signatura: void sub_85593();
extern void sub_85593();
// plna signatura: char sub_85656( int a1, int a2, int a3);
extern char sub_85656(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: _WORD *sub_856F7(int a1, int a2, _WORD *a3, _WORD *a4);
_WORD *sub_856F7(int16_t a1, int16_t a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _WORD *sub_8574E( int a1, int a2, int a3, _WORD *a4, _WORD *a5);
_WORD *sub_8574E( int16_t a1, int16_t a2, int16_t a3, _WORD *a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_857F8( int a1, int16_t *a2, int16_t *a3);
int sub_857F8( int16_t a1, int16_t *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_8590A( int a1, int a2, int a3);
extern int16_t sub_8590A(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int MapPosToScreen_85ABF( int a1, int a2, _WORD *a3, _WORD *a4);
int MapPosToScreen_85ABF( int16_t a1, int16_t a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_85AEC();
extern int16_t sub_85AEC();
// plna signatura: int16_t sub_85B71( int a1);
extern int16_t sub_85B71(int16_t a1);
// plna signatura: int GetStarMapPosition_85B93( int a1, _WORD *a2, _WORD *a3);
int GetStarMapPosition_85B93( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_85BDD();
extern int16_t sub_85BDD();
void PrepareStarName_85C8A(int16_t star, int8_t selected, bool *shared, char *name, type_flic_header **picture);
// plna signatura: void sub_85F2F();
extern void sub_85F2F();
// plna signatura: void sub_85FF2(int a1);
extern void sub_85FF2();
// plna signatura: int16_t sub_86076( int a1);
extern int16_t sub_86076(int16_t a1);
// plna signatura: _BOOL1 sub_860C3();
extern _BOOL1 sub_860C3();
// plna signatura: _DWORD *sub_86111();
_DWORD *sub_86111();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void MainScreen_86188(char *a1);
void MainScreen_86188(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_87644(int a1, int a2, int16_t *a3);
void sub_87644(int a1, int a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_87698(int a1, int a2, int16_t *a3);
void sub_87698(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_876DB();
extern void sub_876DB();
// plna signatura: void sub_87720();
extern void sub_87720();
void DrawStarName_87768(int16_t star, bool shared, const char *name, type_flic_header *picture);
// plna signatura: void DrawSelectedStarLabel_879BC(int a1, int a2, unsigned int a3);
extern void DrawSelectedStarLabel_879BC(uint8_t a3);
void DrawSelectedStarName_87AF9(int16_t star);
// plna signatura: void sub_87BAE();
extern void sub_87BAE();
// plna signatura: void sub_88B0A( int a1, int a2);
extern void sub_88B0A(int16_t a1, int16_t a2);
bool PaintSharedStarName_88B5B(int16_t star, const char *name, type_flic_header **picture);
void DrawStarNames_88CB7();
// plna signatura: int16_t sub_88D39( int a1, int a2, int a3, int16_t *a4);
int16_t sub_88D39( int a1, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_88E5A();
extern int sub_88E5A();
// plna signatura: int sub_88F5D();
extern int sub_88F5D();
// plna signatura: int sub_88FDD( int a1, int a2, int16_t *a3, _WORD *a4);
int16_t sub_88FDD( int16_t a1, int16_t a2, int16_t *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_890EF( int a1, int a2, int16_t *a3, int16_t *a4);
int sub_890EF( int a1, int a2, int16_t *a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// full signature: void sub_89183(int a1, int a2, int a3, int16_t *a4, char *a5);   /* wave 166 */
extern void sub_89183(int a1, int16_t a2, int16_t a3, int16_t *a4, char *a5);
// plna signatura: void sub_896A7( int a1, int a2);
extern void sub_896A7(int a1, int16_t a2);
// full signature: int sub_897CC(int a1, int a2);   /* wave 167 */
extern int sub_897CC(int16_t a1, int16_t a2);
// plna signatura: int sub_899AB( int a1, int a2, int a3, int16_t *a4, int16_t *a5, int16_t *a6, _WORD *a7, int16_t *a8);
int sub_899AB( int16_t a1, int16_t a2, int a3, int16_t *a4, int16_t *a5, int16_t *a6, _WORD *a7, int16_t *a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void CenterMapOnPoint_89DF9( int a1, int a2);
extern void CenterMapOnPoint_89DF9(int16_t a1, int16_t a2);
// plna signatura: int ResetMainScreenFields_89F8A();
extern int ResetMainScreenFields_89F8A();
// plna signatura: void sub_8A0B7( int a1);
extern void sub_8A0B7(int16_t a1);
// plna signatura: void sub_8A159();
extern void sub_8A159();
// plna signatura: char sub_8A16A( int a1);
extern char sub_8A16A(int16_t a1);
// plna signatura: _BOOL1 IsStarOnMapView_8A188( int a1);
extern _BOOL1 IsStarOnMapView_8A188(int16_t a1);
// plna signatura: int sub_8A216( int a1, int a2);
extern int sub_8A216(int16_t a1, int a2);
void GetStarNameRect_8A3E7(int16_t star, int16_t *x, int16_t *y, int16_t *width);
// plna signatura: int UpdateStarDisplayOwners_8A4C4();
extern int UpdateStarDisplayOwners_8A4C4();
// plna signatura: int UpdateStarDisplayOwners2_8A503();
extern int UpdateStarDisplayOwners2_8A503();
// plna signatura: int sub_8A538( int a1, int a2);
extern int sub_8A538(int16_t a1, int16_t a2);
int sub_8A548(int16_t a1, int16_t a2);
// plna signatura: int sub_8A552( int a1, int a2);
extern int sub_8A552(int16_t a1, uint8_t a2);
// plna signatura: void sub_8A571();
extern void sub_8A571();
// plna signatura: void sub_8A6C2();
extern void sub_8A6C2();
// plna signatura: int sub_8A7FC(int a1);
extern int sub_8A7FC();
// plna signatura: void sub_8A84B(char *a1, int16_t *a2);
void sub_8A84B(char *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8A97A(int16_t *a1);
int sub_8A97A(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void ChooseStarOnMap_8AB6D();
extern void ChooseStarOnMap_8AB6D();
// plna signatura: void sub_8AD82(int16_t *a1);
void sub_8AD82(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawChooseStarOnMap_8AF4E(int a1);
extern void DrawChooseStarOnMap_8AF4E(void);
// plna signatura: void sub_8B17B(char *a1, int a2, int16_t *a3);
void sub_8B17B(char *a1, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_8B2DE();
extern void sub_8B2DE();
// plna signatura: void ScrapFreightersDialog_8B519();
extern void ScrapFreightersDialog_8B519();
// plna signatura: int sub_8B7A5(int16_t *a1);
int sub_8B7A5(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_8B956(int16_t *a1);
void sub_8B956(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_8BAB9(int16_t *a1);
int16_t sub_8BAB9(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_8BB51();
extern void sub_8BB51();
// plna signatura: void sub_8BC03();
extern void sub_8BC03();
// plna signatura: void TrimPlanets_8BC39(int a1);
extern void TrimPlanets_8BC39();
// plna signatura: int sub_8BE4D();
extern int sub_8BE4D();
// plna signatura: char PickPlanetPicture_8BEAB( int a1);   /* vlna 89i */
extern char PickPlanetPicture_8BEAB(int16_t a1);
// plna signatura: char sub_8BFA3( int a1, int a2);
extern char sub_8BFA3(int16_t a1, int16_t a2);
// plna signatura: char GetPlanetGravity_8BFE0( int a1);
extern char GetPlanetGravity_8BFE0(int16_t a1);
// plna signatura: char sub_8C01E( int a1, int a2);
extern char sub_8C01E(int16_t a1, int16_t a2);
// plna signatura: char RollPlanetMinerals_8C05B( int a1);
extern char RollPlanetMinerals_8C05B(int16_t a1);
// plna signatura: void sub_8C099(int a1, unsigned int a2);
extern void sub_8C099();
// plna signatura: char sub_8C4D3( int a1);
extern char sub_8C4D3();
// plna signatura: char RollStarPlanetCount_8C527( int a1);
extern char RollStarPlanetCount_8C527(int16_t a1);
// plna signatura: char PickPlanetOrbit_8C567( int a1);   /* vlna 83: vraci slot */
extern char PickPlanetOrbit_8C567(int16_t a1);
// plna signatura: int GeneratePlanetAttributes_8C5D7( int a1);
extern int GeneratePlanetAttributes_8C5D7(int16_t a1);
// plna signatura: int sub_8C6C0( int a1, int a2);
extern int sub_8C6C0(int16_t a1, int16_t a2);
// plna signatura: int16_t RollOrbitContents_8C6FE( int a1, unsigned int a2);
extern int16_t RollOrbitContents_8C6FE(int16_t a1, unsigned int a2);
// plna signatura: char RollPlanetSize_8C7D1();
extern char RollPlanetSize_8C7D1();
// plna signatura: int RollStarColor_8C807( int a1);
extern int8_t RollStarColor_8C807(int16_t a1);
// plna signatura: char sub_8C840( int a1, _WORD *a2, _BYTE *a3, int a4, int a5);
char sub_8C840( int16_t a1, _WORD *a2, _BYTE *a3, char a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8CB93( int a1, _WORD *a2, int a3);
int sub_8CB93( int16_t a1, _WORD *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_8CC15();
extern int16_t sub_8CC15();
// plna signatura: char GetClimateMineralModifier_8CD02( int a1);
extern char GetClimateMineralModifier_8CD02(int8_t a1);
// plna signatura: int16_t RollPlanetClimate_8CD55( int a1);
extern int16_t RollPlanetClimate_8CD55(int16_t a1);
// plna signatura: int16_t sub_8CDA9( int a1);
extern int16_t sub_8CDA9(int16_t a1);
// plna signatura: int sub_8CE12( int a1);
extern int sub_8CE12(int16_t a1);
// plna signatura: int sub_8CEAC( int a1);
extern int sub_8CEAC(int16_t a1);
// plna signatura: char sub_8CFFF( int a1, int a2, int a3, int a4, int a5);  /* vlna 83 */
extern char sub_8CFFF(int16_t a1, int16_t a2, int16_t a3, char a4, int8_t a5);
// plna signatura: char sub_8D43D( int a1, int a2, int a3, int a4);
extern char sub_8D43D(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_8D602(int a1);
extern void sub_8D602();
// plna signatura: void sub_8D65D();
extern void sub_8D65D();
void LoadNData_8D687(int a1);
// plna signatura: int sub_8D6D6( int a1, int a2);
extern int sub_8D6D6(int16_t a1, int a2);
// plna signatura: void sub_8D8A1( int a1);
extern void sub_8D8A1(int16_t a1);
// plna signatura: void LoadStarBackgrounds_8DA07(int a1, int a2, int16_t *a3);
void LoadStarBackgrounds_8DA07(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_8DAE8(int a1, int a2, int a3);   /* wave 184: the frame is a struct */
// plna signatura: int16_t AddRandomPlanet_8E280( int a1);
extern int16_t AddRandomPlanet_8E280();
// plna signatura: char sub_8E304(_WORD *a1, _WORD *a2);
char sub_8E304(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_8E341( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int16_t *a9, int a10);
int16_t sub_8E341( int16_t a1, int16_t a2, int a3, int a4, int16_t a5, int16_t a6, int a7, int a8, int16_t *a9, int16_t a10);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_8E4E0( int a1, int a2);
char *sub_8E4E0( int16_t a1, char a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *BuildColorRamp_8E5C5( unsigned int a1, int a2, int a3);
char *BuildColorRamp_8E5C5( uint16_t a1, int16_t a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t *sub_8E6DE(int a1);   /* vlna 89e */
extern int16_t * sub_8E6DE();
// plna signatura: int sub_8E822( int a1, int a2, int a3);
extern int sub_8E822(int16_t a1, char a2, char a3);
// plna signatura: int sub_8E94D(int a1, int a2);
extern int16_t sub_8E94D(int a1, int16_t a2);
// plna signatura: int16_t sub_8E98D( int a1);
extern int16_t sub_8E98D(int16_t a1);
// plna signatura: char sub_8E9EB( int a1, int a2, int16_t *a3, char *a4, int a5);
char sub_8E9EB( int16_t a1, int16_t a2, int16_t *a3, char *a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_8EA70( int a1, int a2, int a3, char *a4, int a5);
char sub_8EA70( int16_t a1, int a2, int a3, char *a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_8EB08( unsigned int a1, unsigned int a2, int a3, char *a4, int a5);
char sub_8EB08( unsigned int a1, unsigned int a2, int a3, char *a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_8EBBB( int a1);
extern void sub_8EBBB(int16_t a1);
void DarkenFontColors_8EBFE(int16_t amount);
// plna signatura: void sub_8EC70( int a1, int a2, int a3, int a4, int a5, unsigned int a6, unsigned int a7);
extern void sub_8EC70(int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint16_t a5, uint8_t a6, uint8_t a7);
// plna signatura: int sub_8EFE1( unsigned int a1, int16_t *a2, int a3, int16_t *a4, int a5, int a6, int a7, char *a8, int16_t *a9, int a10);
int sub_8EFE1( uint8_t a1, int16_t *a2, int16_t a3, int16_t *a4, int a5, int16_t a6, int16_t a7, char *a8, int16_t *a9, uint8_t a10);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8F055( int a1, int a2, int a3, int a4, unsigned int a5);
extern int sub_8F055(int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint8_t a5);
// plna signatura: int sub_8F0BD( int a1, int a2, int a3, int a4, uint8_t *a5);
int sub_8F0BD( int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint8_t *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void BeginScreen_8F1C4(void (*a1)(int, int), _BYTE *a2, int a3);
void BeginScreen_8F1C4(void (*a1)(int, int), _BYTE *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int FadeOutAndClear_8F26E(int16_t *a1);
int FadeOutAndClear_8F26E(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8F299( int a1, int16_t *a2);
int sub_8F299( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8F2DC(int a1, int a2, int a3, int a4, int a5, _WORD *a6);
int sub_8F2DC(int16_t a1, int16_t a2, int a3, int a4, int8_t a5, _WORD *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_8F328( int a1, int a2, int a3, int a4, int a5, _WORD *a6);
void sub_8F328( int a1, int a2, int a3, int a4, int8_t a5, _WORD *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t *sub_8F399( int a1, int a2, int16_t *a3, _WORD *a4, int16_t *a5, int16_t *a6, char *a7, int a8);
int16_t *sub_8F399( int a1, int16_t a2, int16_t *a3, _WORD *a4, int16_t *a5, int16_t *a6, char *a7, int8_t a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_8F4BA(_WORD *a1, _WORD *a2, _WORD *a3);
int16_t sub_8F4BA(_WORD *a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t GetOwnerNameWidth_8F4CA(int16_t count, int16_t total, const char *text);
// plna signatura: void sub_8F548(char *a1, char *a2, char *a3, int a4);
void sub_8F548(char *a1, char *a2, char *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void GetFontCurrentColors_8F625(uint8_t *ramp);
// plna signatura: int16_t GetFontCharSpacing_8F645();
extern int16_t GetFontCharSpacing_8F645();
// plna signatura: int16_t GetFontStyle_8F64C();
extern int16_t GetFontStyle_8F64C();
// plna signatura: void sub_8F653(int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_8F653(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: char CopyHString_8F6DF( unsigned int a1, char *a2);
char CopyHString_8F6DF( int16_t a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *CopyColorRamp_8F6F8( unsigned int a1, int a2, int a3, char *a4);
char *CopyColorRamp_8F6F8( int16_t a1, int16_t a2, int16_t a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t GetFileDateTimeParts_8F72D(int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7);
int16_t GetFileDateTimeParts_8F72D(int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_8F76D(int a1);   /* wave 184: file time in seconds */
// plna signatura: void ClearScreen_8F7D7();
extern void ClearScreen_8F7D7();
// plna signatura: void sub_8F7DF( int a1);
extern void sub_8F7DF(int16_t a1);
// plna signatura: int16_t sub_8F855();
extern int16_t sub_8F855();
// plna signatura: char sub_8F8DC( unsigned int a1);
extern char sub_8F8DC(uint16_t a1);
// plna signatura: int16_t sub_8F950(int a1, unsigned int a2, int a3);
extern int16_t sub_8F950();
// plna signatura: void sub_8F99A(char *a1, char *a2);
void sub_8F99A(char *a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8FACF( int a1, int a2);
extern int sub_8FACF(int16_t a1, int a2);
// plna signatura: _BOOL1 sub_8FAF6( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern _BOOL1 sub_8FAF6(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8);
// plna signatura: int sub_8FB65( int a1, int a2);
extern int sub_8FB65(int16_t a1, int16_t a2);
// plna signatura: void sub_8FB79();
extern void sub_8FB79();
// plna signatura: void sub_8FBEF(char *a1, char *a2);
void sub_8FBEF(char *a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_8FC82( int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int a8, int16_t *a9);
int16_t sub_8FC82( int16_t a1, int16_t a2, int16_t a3, int a4, int8_t a5, int a6, int a7, uint8_t a8, int16_t *a9);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_8FD21(char *a1, int a2, int a3);
char *sub_8FD21(char *a1, int8_t a2, char a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void RestoreWindowAndClipping_8FD56( int a1);
extern void RestoreWindowAndClipping_8FD56();
// plna signatura: int16_t SaveWindowAndClipping_8FD71(_WORD *a1);
int16_t SaveWindowAndClipping_8FD71(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_8FD84( int a1);
extern int sub_8FD84(int16_t a1);
void FitFontToWidth_8FDA1(const char *a1, const void *a2, int a3, int a4, int a5, int16_t a6, int16_t a7);
// plna signatura: int sub_8FE0A(int a1);
extern int sub_8FE0A();
// plna signatura: int16_t ResetFontCharSpacing_8FE2E();
extern int16_t ResetFontCharSpacing_8FE2E();
// plna signatura: int sub_8FE44(int a1, int a2);
extern int sub_8FE44();
// plna signatura: unsigned int sub_8FE65(char *a1);
int16_t sub_8FE65(char *a1, const char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void RecolorPictureRect_8FE88(int16_t x0, int16_t y0, int16_t x1, int16_t y1, const uint8_t *from, const uint8_t *to, int16_t numColors, type_flic_header *picture);
void ShiftPictureColors_8FF08(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int8_t whole, int8_t add, type_flic_header *picture);
// plna signatura: void sub_8FF7E( int a1, int a2, int a3, int a4, int a5, int a6, unsigned int a7, unsigned int a8, int16_t *a9);
void sub_8FF7E( int16_t a1, int16_t a2, int a3, int a4, int8_t a5, int8_t a6, unsigned int a7, unsigned int a8, int16_t *a9);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char ShadeRectClipped_90006( int a1, int a2, int a3, int a4);
extern char ShadeRectClipped_90006();
// plna signatura: int sub_90089( int a1, int a2, int a3, int a4);
extern int sub_90089(int16_t a1, int16_t a2, uint8_t a3, int a4);
// plna signatura: int sub_900CE(int a1, int a2, int a3, int a4);
extern int sub_900CE(int16_t a1, int16_t a2, uint8_t a3, int a4);
// plna signatura: void sub_90184( int a1, int a2, int a3, int a4, unsigned int a5, unsigned int a6, unsigned int a7);
extern void sub_90184(int16_t a1, int a2, int16_t a3, int a4, int16_t a5, int16_t a6, int16_t a7);
// plna signatura: int16_t sub_9023B( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, _WORD *a10, int a11, _WORD *a12);
int16_t sub_9023B( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a9, _WORD *a10, int a11, _WORD *a12);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_90371( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
extern void sub_90371(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a9, int a10);
// plna signatura: void sub_90430();
extern void sub_90430();
// plna signatura: int16_t sub_904FD( int a1);
extern int16_t sub_904FD(int16_t a1);
// plna signatura: int sub_905B8( int a1);
extern int sub_905B8(int16_t a1);
// plna signatura: int sub_90605( int a1, int a2);
extern int16_t sub_90605(int16_t a1, int16_t a2);
// plna signatura: int sub_90658();
extern int sub_90658();
// plna signatura: int sub_9068F();
extern int sub_9068F();
// plna signatura: int sub_9070A( int a1, int a2, int a3, int a4);
extern int sub_9070A(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_907CE();
extern void sub_907CE();
// plna signatura: int sub_90833( int a1);
extern int sub_90833();
// plna signatura: int16_t sub_9086B( int a1);
extern int16_t sub_9086B(int16_t a1);
// plna signatura: void sub_90945( int a1, int a2);
extern void sub_90945(int16_t a1, int16_t a2);
// plna signatura: int sub_909AF();
extern int sub_909AF();
// plna signatura: int sub_909FA( int a1, int a2, int a3, int a4);
extern int sub_909FA(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void DrawGalaxyMinimap_90C4F(int16_t a1, int16_t a2, int a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int16_t a10, int16_t a11, int16_t a12);   /* wave 184: a12 = eax */
// plna signatura: void sub_91099( int a1);
extern void sub_91099(int16_t a1);
// plna signatura: _WORD *sub_91151( int a1, int a2, int a3, int a4, int a5, _WORD *a6, _WORD *a7);
_WORD *sub_91151( int16_t a1, int16_t a2, uint16_t a3, int16_t a4, int16_t a5, _WORD *a6, _WORD *a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_911D5( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, _WORD *a9, _WORD *a10);
int sub_911D5( int16_t a1, uint16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, _WORD *a9, _WORD *a10);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_9128C( int a1);
extern void sub_9128C(int16_t a1);
// plna signatura: int16_t sub_91349( int a1, int a2, int a3);
extern int16_t sub_91349(int16_t a1, int16_t a2, int a3);
// plna signatura: int16_t sub_91776( int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5);
int16_t sub_91776( int16_t a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_917DD( int a1, int a2);
extern int sub_917DD(int16_t a1, int16_t a2);
// plna signatura: _BOOL2 sub_918D5( int a1);
extern _BOOL2 sub_918D5(int16_t a1);
// plna signatura: int sub_918F4( int a1);
extern int sub_918F4(int16_t a1);
// plna signatura: int sub_9191D();
extern int sub_9191D();
// plna signatura: int sub_91999( int a1);
extern int8_t sub_91999(int16_t a1);
// plna signatura: void sub_919A4();
extern void sub_919A4();
// plna signatura: int ResetMapFields_91A40();
extern int ResetMapFields_91A40();
// plna signatura: int sub_91ABC();
extern int sub_91ABC();
// plna signatura: char sub_91B0B();
extern char sub_91B0B();
// plna signatura: void DrawInboxScreen_91B89(int64_t a1, int a2, int16_t *a3);
void DrawInboxScreen_91B89(int64_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_91BB4(char *a1, int a2, int a3, char *a4, int a5, int a6);
char sub_91BB4(char *a1, int16_t a2, int16_t a3, char *a4, int16_t a5, int16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int InboxScreen_91BD4(int a1, int16_t *a2);
int InboxScreen_91BD4(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_91F14(char *a1, int a2, int a3, char *a4, int a5, int a6, int a7);
char sub_91F14(char *a1, int16_t a2, int16_t a3, char *a4, int16_t a5, int16_t a6, int8_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char StarHasNoPlanets_9222A( int a1);
extern char StarHasNoPlanets_9222A(int16_t a1);
// plna signatura: char EnterStarName_92281( int a1, int a2, int a3, int a4);
extern char EnterStarName_92281(int16_t a1, int16_t a2, int16_t a3, int8_t a4);
// plna signatura: char EnterHomeStarName_922A2( int a1, int a2, int a3);
extern char EnterHomeStarName_922A2(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_922C2( int a1, int a2, int a3, int a4, char *a5);
char sub_922C2( int16_t a1, int16_t a2, int16_t a3, int8_t a4, char *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_923BE();
extern int16_t sub_923BE();
// plna signatura: int sub_923C4();
extern int16_t sub_923C4();
// plna signatura: int sub_923CA();
extern int16_t sub_923CA();
// plna signatura: int sub_923D0();
extern int16_t sub_923D0();
// plna signatura: int sub_923D6();
extern int sub_923D6();
int sub_9241D(void);
extern int sub_9241D(void);
// plna signatura: int sub_92457( int a1);   /* vlna 89e */
extern int16_t sub_92457(int16_t a1);
_DWORD *LoadLeaderPicture_925AE(int16_t a2, PoolMemType *a3, int8_t a4, uint16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_92619(int a1, int a2, int a3, int a4);
_DWORD *sub_92619(int16_t a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int64_t sub_9264E( _WORD *a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, int a6, int a7, uint16_t *a8, uint16_t *a9, uint16_t *a10, _WORD *a11, int16_t *a12);
int64_t sub_9264E( _WORD *a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, int a6, int a7, uint16_t *a8, uint16_t *a9, uint16_t *a10, _WORD *a11, int16_t *a12);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_92A92( int a1, int a2, int a3, int a4, int a5);
extern char sub_92A92(int16_t a1, int16_t a2, int16_t a4, int a5);
// plna signatura: int ShowLeaderAlreadyHired_92C25( int a1, int a2, int a3);
extern int ShowLeaderAlreadyHired_92C25(int16_t a1);
// plna signatura: void sub_92C87();
extern void sub_92C87();
// plna signatura: int64_t ShowCannotAffordLeader_92CF8(int a1, int a2);
extern int64_t ShowCannotAffordLeader_92CF8(int16_t a1, int a2);
int OfferLeaderHire_92D72(int16_t a1);
// plna signatura: int16_t sub_92E72();
extern int16_t sub_92E72();
// plna signatura: int sub_92FDA();
extern int sub_92FDA();
// plna signatura: void sub_9301E(int16_t *a1, char *a2, int a3, int a4);
void sub_9301E(int16_t *a1, char *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_933F2( int a1);
extern int sub_933F2(int16_t a1);
// plna signatura: void UpdateLeaderTimers_934CF(int a1);
extern void UpdateLeaderTimers_934CF();
// plna signatura: void DrawLeadersScreen_93550( int a1);
extern void DrawLeadersScreen_93550();
// plna signatura: void DrawLeadersBackground_93A1E();
extern void DrawLeadersBackground_93A1E();
// plna signatura: int sub_93B65();
extern int sub_93B65();
int sub_93B7F(void);
extern int sub_93B7F(void);
// plna signatura: void sub_93BB0(int16_t *a1, int a2);
void sub_93BB0(int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_93C69( int a1);
extern void sub_93C69();
// plna signatura: int16_t sub_93D0A( int a1);
extern int16_t sub_93D0A(int16_t a1);
// plna signatura: int GetLeaderLevel_93D4B( int a1, int a2);
extern int GetLeaderLevel_93D4B();
// plna signatura: char GetLeaderCosts_93D8E( int a1, _WORD *a2, _WORD *a3);
char GetLeaderCosts_93D8E( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_93DF7();
extern void sub_93DF7();
// plna signatura: void sub_93EB2(_DWORD *a1, _DWORD *a2, int a3, int a4, int a5);
void sub_93EB2(_DWORD *a1, _DWORD *a2, int16_t a3, int16_t a4, int8_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_9402B( int a1);
extern void sub_9402B(int16_t a1);
// plna signatura: void sub_9412B(int a1, int a2);
extern void sub_9412B(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_941BB();
extern _BOOL1 sub_941BB();
// plna signatura: int DetachLeader_941C6( int a1, int a2);
extern int DetachLeader_941C6(int16_t a1);
// plna signatura: _BOOL1 sub_94254( int a1);
extern _BOOL1 sub_94254(int16_t a1);
// plna signatura: char sub_9427B();
extern char sub_9427B();
// plna signatura: void sub_942FD();
extern void sub_942FD();
// plna signatura: int sub_94376();
extern int sub_94376();
// plna signatura: void MoveLeaderToPool_943A0( int a1);
extern void MoveLeaderToPool_943A0(int16_t a1);
// plna signatura: int UnassignLeader_944A3( int a1, int a2);
extern int UnassignLeader_944A3(int16_t a1);
// plna signatura: void sub_9453C(_BYTE *a1, int16_t *a2, int a3);
void sub_9453C(_BYTE *a1, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 LeaderHasSkill_9467D(int a1, int a2, int a3);
extern _BOOL1 LeaderHasSkill_9467D(int16_t a2, int16_t a3);
// plna signatura: _BOOL1 LeaderHasSkill2_9469E(int a1, int a2, int a3);
extern _BOOL1 LeaderHasSkill2_9469E(int16_t a2, int16_t a3);
// plna signatura: int sub_946B7( int a1);
extern int sub_946B7(int16_t a1);
// plna signatura: char GetPlayerSeeAllFlag_94877( int a1);
extern char GetPlayerSeeAllFlag_94877(int16_t a1);
// plna signatura: void sub_9488F( int a1);
extern int16_t sub_9488F(int16_t a1);   /* wave 182 */
// plna signatura: int GetLeaderLevelForPlayer_94951(int a1);
extern int GetLeaderLevelForPlayer_94951();
// plna signatura: char sub_949A7( int a1, int a2);
extern char sub_949A7(int a1, int8_t a2);
// plna signatura: int GetLeaderUpkeep_94A9D( int a1, int a2);
extern int16_t GetLeaderUpkeep_94A9D(int16_t a1, int16_t a2);
// plna signatura: int ShowLeaderDialog_94B3A( int a1, unsigned int a2, int a3, int16_t *a4, int a5);
int16_t ShowLeaderDialog_94B3A( int a1, unsigned int a2, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetLeaderSkillValue_94BB2(int a1, int a2, int a3);
extern int16_t GetLeaderSkillValue_94BB2(int16_t a2, int16_t a3);
// plna signatura: void LeadersScreen_94C1D(int a1, int a2, int16_t *a3, int a4);
void LeadersScreen_94C1D(int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawLeaderEta_956E2( int a1, int a2, int a3, int a4);
extern int DrawLeaderEta_956E2(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void DrawFleetInfoPanel_957E3( int a1);
extern void DrawFleetInfoPanel_957E3(int16_t a1);
// plna signatura: _BOOL1 DrawLeaderEntry_95BAA( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
extern _BOOL1 DrawLeaderEntry_95BAA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9);
// plna signatura: int16_t sub_9636D( int a1, int a2, int a3);
extern int16_t sub_9636D(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_964BB();
extern void sub_964BB();
// plna signatura: unsigned int sub_965CE(uint16_t *a1, unsigned int *a2, int a3);
unsigned int sub_965CE(uint16_t *a1, unsigned int *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_96737(uint16_t *a1, int *a2, int a3, _WORD *a4, _WORD *a5);
void sub_96737(uint16_t *a1, int *a2, int a3, _WORD *a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_968D1(int a1, int16_t *a2);
void sub_968D1(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_96CE5(int a1);
extern void sub_96CE5();
// plna signatura: int sub_96D1B();
extern int sub_96D1B();
// plna signatura: void sub_96D52();
extern void sub_96D52();
// plna signatura: void sub_96E0B();
extern void sub_96E0B();
// plna signatura: void sub_96E27();
extern void sub_96E27();
void RecalcLeftStars_92F8A(void);
void SaveLeaderStars_96E3D(void);
void SaveLeaderStars2_96E69(void);
// plna signatura: int sub_96E95(int a1, int a2, int a3, int a4, _BYTE *a5, _WORD *a6, _WORD *a7);
int16_t sub_96E95(int a1, int a2, int16_t a3, int16_t a4, _BYTE *a5, _WORD *a6, _WORD *a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_97041( int a1, int a2, int16_t *a3, int16_t *a4);
int sub_97041( int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_97156(int a1);
extern int sub_97156();
// plna signatura: int sub_9718F( int a1, int a2, int a3, int a4);
extern int sub_9718F(int a1, int16_t a2, int16_t a3, int a4);
// plna signatura: bool sub_97287( int a1, int a2);
extern bool sub_97287(int16_t a1, int16_t a2);
// plna signatura: int sub_972C4( int a1, int a2);
extern int sub_972C4(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_972EE( int a1, int a2, int a3);
extern _BOOL1 sub_972EE(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_9733E( int a1, int a2);
extern void sub_9733E(int a1, int16_t a2);
// plna signatura: _BOOL1 sub_973CC( int a1, int a2);
extern _BOOL1 sub_973CC(int16_t a1, int16_t a2);
// plna signatura: void sub_97400();
extern void sub_97400();
// plna signatura: unsigned int sub_97478( int a1);
extern unsigned int sub_97478(int16_t a1);
// plna signatura: void sub_974A6( int a1);
extern void sub_974A6(int16_t a1);
// plna signatura: char sub_97529( int a1, int a2, int a3);
extern char sub_97529(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char *CopyLeaderTitle_97565(char *a1, int a2, int a3);
char *CopyLeaderTitle_97565(char *a1, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t *FormatLeaderTitle_97588( int a1, int a2);
int16_t *FormatLeaderTitle_97588( int16_t a1, char a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 IsLeaderActive_9773F( int a1);
extern _BOOL1 IsLeaderActive_9773F(int16_t a1);
// plna signatura: int16_t CountPlayerShipOfficers_9776C( int a1);
extern int16_t CountPlayerShipOfficers_9776C(int16_t a1);
// plna signatura: int16_t CountPlayerColonyLeaders_977AF( int a1);
extern int16_t CountPlayerColonyLeaders_977AF(int16_t a1);
// plna signatura: _BOOL1 CanHireMoreLeaders_977F9( int a1);
extern _BOOL1 CanHireMoreLeaders_977F9(int16_t a1);
// plna signatura: int sub_9781D( int a1);
extern int16_t sub_9781D(int16_t a1);
// plna signatura: void sub_979A0( int a1);
extern void sub_979A0(int16_t a1);
// plna signatura: int sub_97A29( int a1, int a2);
extern int16_t sub_97A29(int16_t a1, int16_t a2);
// plna signatura: int GetLeaderHireCost_97A2D( int a1, int a2);
extern int16_t GetLeaderHireCost_97A2D(int16_t a1, int16_t a2);
// plna signatura: void RollLeaderOffer_97A66( int a1);
extern void RollLeaderOffer_97A66();
// plna signatura: int sub_97AD4( int a1);
extern int sub_97AD4(int16_t a1);
// plna signatura: int sub_97B2D( int a1);
extern int16_t sub_97B2D(int16_t a1);
// plna signatura: _BOOL1 sub_97C2D( int a1);
extern _BOOL1 sub_97C2D(int16_t a1);
// plna signatura: int sub_97C64( int a1, int a2, int a3);
extern int sub_97C64(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void LocateLeader_97D59( int a1, int16_t *a2, char *a3);
void LocateLeader_97D59( int16_t a1, char *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_97F8D(int16_t *a1, int a2, int a3);
char sub_97F8D(int16_t *a1, int16_t a2, int a3, int16_t a4);   /* wave 175: a4 = spilled EAX */
// plna signatura: int16_t TryHireLeader_98062( int a1);
extern int16_t TryHireLeader_98062(int16_t a1);
// plna signatura: int sub_980DB( int a1, int a2, _WORD *a3);
int sub_980DB( int a1, int a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_981D1(char *a1, int a2, int a3);
char sub_981D1(char *a1, int a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_98282(int a1, int a2, int a3);
extern void sub_98282();
// plna signatura: void sub_982B6(int a1, int a2, int a3, _WORD *a4);
void sub_982B6(int16_t a1, int16_t a2, int a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_98363( int a1, int a2, int16_t *a3);
char sub_98363( int a1, int a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_983B8( int a1);
extern int16_t sub_983B8(int8_t a1);
// plna signatura: void sub_98489();
extern void sub_98489();
// plna signatura: void sub_98633(int a1);
extern void sub_98633();
// plna signatura: void sub_9872C();
extern void sub_9872C();
// plna signatura: void sub_98771( int a1);
extern void sub_98771(int16_t a1);
// plna signatura: void AssignLeaderDialog_987FB(int a1, int a2, int a3);
extern void AssignLeaderDialog_987FB(int16_t a1, int16_t a2);
// plna signatura: int sub_98C23(int a1, int a2, int a3);
int sub_98C23(type_player *a1, int a2, uint8_t* a3);
// plna signatura: char sub_98C87(int a1, int a2, int a3);
char sub_98C87(type_player *a1, int a2, type_star *a3);
// plna signatura: char sub_98CEB(int a1, int a2, int a3, int a4);
extern char sub_98CEB(int a1, int a2, uint8_t* a3, uint8_t a4);
// plna signatura: int sub_98DAD(int a1, int a2, int a3, int a4);
extern int sub_98DAD(int a2, uint8_t* a3, uint8_t a4);
// plna signatura: char sub_98E4B( int a1, int a2, int a3);
extern char sub_98E4B(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_98F42( int a1, int a2, int a3);
extern char sub_98F42(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_98FEE(int16_t *a1);
void sub_98FEE(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_99223( int a1, int a2);
extern void sub_99223(int16_t a1, int16_t a2);
// plna signatura: int sub_9935B( int a1);
extern int sub_9935B(int16_t a1);
// plna signatura: int GetSkillDescLbxName_99403(_DWORD *a1);
int GetSkillDescLbxName_99403(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_9946D( int a1, char *a2);
char sub_9946D( int16_t a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_99522(int result, int a2);
extern int sub_99522(int result, uint16_t a2);
// plna signatura: int16_t sub_9952D(int a1);
extern int16_t sub_9952D();
// plna signatura: unsigned int sub_9953F(_WORD *a1, int a2);
unsigned int sub_9953F(_WORD *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_9958B(_WORD *a1, int a2);
unsigned int sub_9958B(_WORD *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_995D1();
extern void sub_995D1();
// plna signatura: unsigned int sub_99981();
extern unsigned int sub_99981();
// plna signatura: int sub_999BF(int a1);
extern int sub_999BF();
// plna signatura: int sub_99A6F();
extern int sub_99A6F();
// plna signatura: void sub_99AFA();
extern void sub_99AFA();
// plna signatura: void sub_99E07();
extern void sub_99E07();
// plna signatura: char sub_99F38(char *a1, _BYTE *a2, unsigned int a3, _BYTE *a4);
char sub_99F38(char *a1, _BYTE *a2, unsigned int a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_9A04B(char *a1, _BYTE *a2, unsigned int a3);
char sub_9A04B(char *a1, _BYTE *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_9A07B();
extern char sub_9A07B();
// plna signatura: void sub_9A125();
extern void sub_9A125();
// plna signatura: void sub_9A1F0();
extern void sub_9A1F0();
// plna signatura: void BuildPlanetsList_9A2BA(int16_t *a1);
void BuildPlanetsList_9A2BA(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _WORD *sub_9A4F1( int a1, _WORD *a2, _WORD *a3);
_WORD *sub_9A4F1( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_9A5E8( int a1);
extern int16_t sub_9A5E8(int16_t a1);
// plna signatura: _DWORD *sub_9A66B( int a1);
_DWORD *sub_9A66B( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_9A6A0(int16_t *a1);
void sub_9A6A0(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_9A6C9();
extern int sub_9A6C9();
// plna signatura: int sub_9A709(int16_t *a1);
int sub_9A709(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_9A98A( int a1, int a2);
extern _BOOL1 sub_9A98A(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 IsPlanetVisible_9A9AC( int a1);
extern _BOOL1 IsPlanetVisible_9A9AC(int16_t a1);
// plna signatura: _BOOL1 sub_9A9E2( int a1);
extern _BOOL1 sub_9A9E2(int16_t a1);
// plna signatura: _BOOL1 sub_9A9F8( int a1);
extern _BOOL1 sub_9A9F8(int16_t a1);
// plna signatura: int sub_9AA2E( int a1);
extern int16_t sub_9AA2E(int16_t a1);
// plna signatura: int sub_9AA83( int a1);
extern int16_t sub_9AA83(int16_t a1);
// plna signatura: char IsPlanetWithinExtendedRange_9AAC1( int a1);
extern char IsPlanetWithinExtendedRange_9AAC1(int16_t a1);
// plna signatura: _BOOL1 sub_9AAED( int a1);
extern _BOOL1 sub_9AAED(int16_t a1);
// plna signatura: _BOOL1 sub_9ABEC( int a1);
extern _BOOL1 sub_9ABEC(int16_t a1);
// plna signatura: char sub_9AC0D( int a1);
extern char sub_9AC0D(int16_t a1);
// plna signatura: int sub_9AC37( int a1);
extern int16_t sub_9AC37(int16_t a1);
// plna signatura: char sub_9AC79(int a1, int a2, int a3, int a4, int a5);
extern char sub_9AC79(int16_t a1, int16_t a2, char a4, int8_t a5);
// plna signatura: int sub_9AF07( int a1, int a2);
extern int sub_9AF07(int16_t a1, int16_t a2);
// plna signatura: void sub_9AF72();
extern void sub_9AF72();
// plna signatura: int sub_9B04D( int a1, int a2, _WORD *a3);
int sub_9B04D( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_9B281();
extern char sub_9B281();
// plna signatura: int16_t sub_9B287( int a1);
extern int16_t sub_9B287(int16_t a1);
// plna signatura: void SendColonyShipToPlanet_9B2C7(int a1);
extern void SendColonyShipToPlanet_9B2C7(int16_t a1);
// plna signatura: char sub_9B7EB();
extern char sub_9B7EB();
// plna signatura: void sub_9B7F1( int a1, int a2);
extern void sub_9B7F1(int16_t a1, int16_t a2);
// plna signatura: void sub_9B998( int a1, int a2);
extern void sub_9B998(int16_t a1, int16_t a2);
// plna signatura: char sub_9BB40();
extern char sub_9BB40();
// plna signatura: _BOOL1 sub_9BB95(_WORD *a1);
_BOOL1 sub_9BB95(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_9BBED();
extern int16_t sub_9BBED();
// plna signatura: void sub_9BC46( int a1);
extern void sub_9BC46(int16_t a1);
// plna signatura: int sub_9BF1C( int a1);
extern int16_t sub_9BF1C(int16_t a1);
// plna signatura: void DrawPlanetsListRow_9BF70();
extern void DrawPlanetsListRow_9BF70();
// plna signatura: void DrawPlanetEta_9C600();
extern void DrawPlanetEta_9C600();
// plna signatura: int sub_9C9F2( int a1);
extern int sub_9C9F2();
// plna signatura: int sub_9CA34(int a1, int a2);
extern int sub_9CA34(int16_t a2);
// plna signatura: int sub_9CA6F(int a1, int a2);
extern int sub_9CA6F(int16_t a2);
// plna signatura: void sub_9CAA0();
extern void sub_9CAA0();
// plna signatura: int sub_9CCFF(const void *a1, const void *a2);
extern int sub_9CCFF(const void *a1, const void *a2);
// plna signatura: int sub_9CD0C(const void *a1, const void *a2);
int sub_9CD17(const void *a1, const void *a2);
int sub_62BE1(const void *a1, const void *a2);
int sub_9CD0C(const void *a1, const void *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_9CD24( int16_t a1, int16_t a2);
extern int16_t sub_9CD24();
// plna signatura: void sub_9CFA8();
extern void sub_9CFA8();
// plna signatura: int DrawPlanetsScreen_9D0C6();
extern int DrawPlanetsScreen_9D0C6();
// plna signatura: void PlanetsScreen_9D252();
extern void PlanetsScreen_9D252();
// plna signatura: int sub_9D7EA();
extern int sub_9D7EA();
// plna signatura: int sub_9D816( int a1);
extern int sub_9D816(int16_t a1);
// plna signatura: int sub_9D94C( int a1);
extern int sub_9D94C();
// plna signatura: int ComputeScoreBreakdown_9D977( int a1);
extern int ComputeScoreBreakdown_9D977(int16_t a1);
// plna signatura: char sub_9DB21( int a1);
extern char sub_9DB21(int16_t a1);
// plna signatura: char sub_9DB39( int a1);
extern char sub_9DB39(int16_t a1);
// plna signatura: int sub_9DB51( int a1);
extern int16_t sub_9DB51(int16_t a1);
// plna signatura: int DrawScoreAntaranHomeworld_9DB96();
extern int DrawScoreAntaranHomeworld_9DB96();
// plna signatura: int sub_9DBBB();
extern int sub_9DBBB();
// plna signatura: int sub_9DBDB();
extern int sub_9DBDB();
// plna signatura: int DrawScoreCouncilVote_9DC3F();
extern int DrawScoreCouncilVote_9DC3F();
// plna signatura: void DrawTotalScore_9DC76();
extern void DrawTotalScore_9DC76();
// plna signatura: void sub_9DEF7(int a1, int a2);
extern void sub_9DEF7(int a1, int16_t a2);
// plna signatura: void DrawScorePlayersEliminated_9E17C();
extern void DrawScorePlayersEliminated_9E17C();
int DrawScoreLine_9E207(int16_t a1, int a2, int (*a3)(void));   /* wave 184 */
// plna signatura: void DrawScoreBreakdown_9E27A();
extern void DrawScoreBreakdown_9E27A();
int DrawScoreCapturedOrion_9E3AD(void);
extern int DrawScoreCapturedOrion_9E3AD(void);
// plna signatura: int sub_9E3D1( int a1, int a2, int a3);
extern int sub_9E3D1(int8_t a1, int16_t a2, int16_t a3);
// plna signatura: void DrawScorePopulation_9E601();
extern void DrawScorePopulation_9E601();
int sub_9E64A(void);
extern int sub_9E64A(void);
int DrawScoreTechnology_9E664(void);
extern int DrawScoreTechnology_9E664(void);
int DrawScoreTime_9E68B(void);   /* wave 184 */
// plna signatura: int sub_9E735( int a1);
extern int sub_9E735(int16_t a1);
// plna signatura: void sub_9E76D();
extern void sub_9E76D();
// plna signatura: void sub_9E7C0();
extern void sub_9E7C0();
// plna signatura: int sub_9E84C( int a1);
extern int16_t sub_9E84C(int16_t a1);
// plna signatura: int sub_9E8C7( int a1);
extern int sub_9E8C7();
// plna signatura: int sub_9E90B( int a1, _WORD *a2, _WORD *a3);
int sub_9E90B( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_9E973( int a1);
extern int sub_9E973(int16_t a1);
// plna signatura: int sub_9E993();
extern int sub_9E993();
// plna signatura: int sub_9E9DA( int a1);
extern int16_t sub_9E9DA(int16_t a1);
// plna signatura: int16_t FinalScoreScreen_9EA3B( int a1, int16_t *a2);
int16_t FinalScoreScreen_9EA3B( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_9EB42();
extern int sub_9EB42();
// plna signatura: char sub_9EC32( int a1);
extern char sub_9EC32(int16_t a1);
int sub_9EC4A(int16_t a1, int16_t a2, int16_t a3, int a4);   /* wave 184: the frame is a struct */
// plna signatura: int16_t CalcPlayerScore_9ED88( int a1);
extern int16_t CalcPlayerScore_9ED88(int16_t a1);
// plna signatura: int LoadScoreGraphics_9EDE1();
extern int LoadScoreGraphics_9EDE1();
// plna signatura: void DrawHallOfFameScreen_9EE43();
extern void DrawHallOfFameScreen_9EE43();
// plna signatura: void HallOfFameScreen_9F286( int a1, int a2, int a3, int a4);
extern void HallOfFameScreen_9F286(int16_t a1, int a4);
// plna signatura: int sub_9F447(int16_t *a1, int16_t *a2);
int sub_9F447(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_9F47A(int16_t *a1, int16_t *a2);
int sub_9F47A(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int8_t LoadHallOfFame_9F4AD();
extern int8_t LoadHallOfFame_9F4AD();
// plna signatura: int sub_9F505();
extern int sub_9F505();
// plna signatura: void ResetHallOfFame_9F540();
extern void ResetHallOfFame_9F540();
// plna signatura: void GameOverScreen_9F712(int a1, int16_t *a2);
void GameOverScreen_9F712(int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawHallOfFameList_9F981();
extern void DrawHallOfFameList_9F981();
// plna signatura: int sub_9FBE9(int a1);
extern int sub_9FBE9();
// plna signatura: char sub_9FC27();
extern char sub_9FC27();
// plna signatura: void sub_9FCF0( int a1);
extern void sub_9FCF0();
// plna signatura: int16_t sub_9FF36(int a1, int a2, int a3, _WORD *a4, int16_t *a5);
int16_t sub_9FF36(int a1, int16_t a2, int16_t a3, _WORD *a4, int16_t *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_9FFEC(uint8_t *a1, uint8_t *a2);
int sub_9FFEC(uint8_t *a1, uint8_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_9FFF5(int a1);
extern int sub_9FFF5();
// plna signatura: int sub_A0040(int a1);
extern int sub_A0040();
// plna signatura: int16_t GetScrollThumbPos_A00F1(_WORD *a1);
int16_t GetScrollThumbPos_A00F1(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
char sub_A0125(int16_t *a1);   /* wave 184: 1 = clamped */
// plna signatura: int16_t ScrollBarUp_A015D(int16_t *a1);
int16_t ScrollBarUp_A015D(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t ScrollBarDown_A01C6(int16_t *a1);
int16_t ScrollBarDown_A01C6(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 UpdateScrollBar_A0226(int16_t *a1, void (*a2)(_DWORD));
_BOOL1 UpdateScrollBar_A0226(int16_t *a1, void (*a2)(_DWORD));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int BuildFleetMarkers_A0305();
extern int BuildFleetMarkers_A0305();
// plna signatura: void sub_A070F( int a1);
extern void sub_A070F(char a1);
// plna signatura: int UpdateFleetMarkerPositions_A07C8();
extern int UpdateFleetMarkerPositions_A07C8();
// plna signatura: void sub_A080D();
extern void sub_A080D();
// plna signatura: void AddFleetMarkerFields_A09D8();
extern void AddFleetMarkerFields_A09D8();
// plna signatura: int16_t GetFleetMarkerPos_A0A5C( int a1, _WORD *a2, int16_t *a3);
int16_t GetFleetMarkerPos_A0A5C( int16_t a1, _WORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _WORD *sub_A0BB0(int a1, int a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8);
_WORD *sub_A0BB0(int16_t a1, int16_t a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A0CD5( int a1, _WORD *a2, _WORD *a3);
int sub_A0CD5( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int LoadFleetIcon_A0D78( int a1, int a2);
extern int LoadFleetIcon_A0D78(int16_t a1, int8_t a2);
// plna signatura: int16_t sub_A0F2A(int16_t *a1, int a2, int16_t *a3);
int16_t sub_A0F2A(int16_t *a1, int a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A0FA8(int16_t *a1, int a2, int a3);
int16_t sub_A0FA8(int16_t *a1, int16_t a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_A1157(int a1, int a2);
extern void sub_A1157(int a1, int16_t a2);
// plna signatura: int sub_A11C0( int a1, int a2, int a3, int a4, int a5, int a6);
extern int sub_A11C0(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t a6);
// plna signatura: int sub_A1299( int a1, int a2, int a3, int a4, int a5);
extern int sub_A1299(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
// plna signatura: char sub_A1341( int a1);
extern char sub_A1341(int16_t a1);
// plna signatura: int sub_A13B0( int a1, int a2, int a3);
extern int sub_A13B0(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_A1455();
extern void sub_A1455();
// plna signatura: void DestroyShip_A163A( int a1, int a2);
extern void DestroyShip_A163A(int16_t a1);
// plna signatura: int sub_A16BF( int a1, int a2, unsigned int a3);
extern int sub_A16BF(uint16_t a1, int16_t a2, uint8_t a3);
// plna signatura: int sub_A1762( int a1, int a2, void *a3, int a4);
int sub_A1762( int16_t a1, int8_t a2, void *a3, int8_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void SendMonsterToStar_A1A23( int a1, int a2, int a3);
extern void SendMonsterToStar_A1A23(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_A1AFA();
extern int sub_A1AFA();
// plna signatura: int sub_A1B8E( int a1, int a2, int a3);
extern int sub_A1B8E(int16_t a1, int a2, uint8_t a3);
// plna signatura: char sub_A1BC9( int a1, _BYTE *a2, _BYTE *a3);
char sub_A1BC9( int16_t a1, _BYTE *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A1BF4(int result);
extern int sub_A1BF4();
// plna signatura: int sub_A1C0D(int a1);
extern int sub_A1C0D();
// plna signatura: unsigned int sub_A1C74( unsigned int result, int a2, int a3, int a4, int a5, int a6, int a7, _WORD *a8, _WORD *a9, _WORD *a10);
/* PORT (vlna 105): SKUTECNY prototyp, ne `()`. Blok "plnych signatur" nize je
   cel� v `#if 0`, takze se na volani NIC nekontroluje - a u funkci s
   UKAZATELOVYMI parametry to znamena, ze volajici zapise do 8bajtoveho slotu
   jen 4 bajty a horni pulka zustane po predchozim zapisu. Presne tim padaly
   LEADERS: `sub_A1C74(..., 0, &v30)` predalo `a9` jako 0x191B7CC800000000
   (zmereno sondou), takze `if (a9)` proslo a `*a9 = ...` slo do neznama. */
unsigned int sub_A1C74(unsigned int result, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7,
                       _WORD *a8, _WORD *a9, _WORD *a10);
// plna signatura: void sub_A200E(int a1);
extern void sub_A200E(int16_t a1);
// plna signatura: int sub_A20CD();
extern int sub_A20CD();
// plna signatura: int sub_A20EC();
extern int sub_A20EC();
// plna signatura: int DrawPlanetDescription_A2123( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, hr_int128_t a14, int64_t a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, hr_int128_t a24, int a25);
extern int DrawPlanetDescription_A2123(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t *a8, int16_t *a9, char a10);   /* wave 174 */
// plna signatura: int16_t DrawFleetDescription_A26E3(int a1, int a2, int a3, int a4, int a5, int16_t *a6, int16_t *a7, int a8);
int16_t DrawFleetDescription_A26E3(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t *a6, int16_t *a7, int8_t a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A2C11( int a1, int a2, int a3);
extern int sub_A2C11(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_A2C66( int a1, int a2, int a3, int a4, int a5, int a6);
extern char sub_A2C66(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: void sub_A2D2D(int a1, int a2, int a3);
extern void sub_A2D2D(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: _DWORD *sub_A2D7C( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
_DWORD *sub_A2D7C( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A3025( int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern int sub_A3025(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// full signature: void sub_A30C5(int a1, int a2, int a3, int a4, int a5, int a6, int a7);   /* wave 170 */
extern void sub_A30C5(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_A30FD( int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_A30FD(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: void DrawStarSystemInfo_A31DA(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern void DrawStarSystemInfo_A31DA(int16_t a1, char a2, int a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9);
// plna signatura: int sub_A3A15( int a1, int a2, int a3, int a4, int a5);
extern int sub_A3A15(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: void sub_A3BC4(int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_A3BC4(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: _WORD *sub_A3D2A( int a1, int a2, int a3, int a4, int a5, _WORD *a6, _WORD *a7);
_WORD *sub_A3D2A( uint16_t a1, uint16_t a2, uint16_t a3, uint16_t a4, _WORD *a6, _WORD *a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A3D84(int *a1, int a2);
int sub_A3D84(int *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_A3E3D(int a1, int a2, _WORD *a3, _WORD *a4, _WORD *a5);
void sub_A3E3D(int16_t a2, _WORD *a3, _WORD *a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_A3EFC( int a1, int a2, int a3, int a4, int a5, int16_t *a6, int16_t *a7);
int16_t sub_A3EFC( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t *a6, int16_t *a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_A3F21(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern void sub_A3F21(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int8_t a7);
// plna signatura: void sub_A3FE6( int a1);
extern void sub_A3FE6(int16_t a1);
// plna signatura: void sub_A404E( int a1);
extern void sub_A404E(int16_t a1);
// plna signatura: void sub_A432F( int a1, int a2, int a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, int a8);
void sub_A432F( int a1, int a2, int a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, int a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_A4426( int a1);
extern _BOOL1 sub_A4426(int16_t a1);
// plna signatura: void sub_A449A( int a1);
extern void sub_A449A(int16_t a1);
// plna signatura: _BOOL1 CanShowStarPlanets_A44FC( int a1, int a2);
extern _BOOL1 CanShowStarPlanets_A44FC(int16_t a1, int16_t a2);
void ShowColonyInfo_A453F(int16_t planetId);
// plna signatura: void DrawStarSystemNotes_A4989(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern void DrawStarSystemNotes_A4989(int16_t a1, uint16_t a2, int a3, int16_t a4, int a5, int16_t a6, int a7, int16_t a8);
int sub_A4C0F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);   /* wave 184 */
// plna signatura: void sub_A4C41( int a1, int a2, int a3, int a4, int a5);
extern void sub_A4C41(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
// plna signatura: int16_t sub_A4DB1( int a1, int a2, int a3, int a4, int a5);
extern int16_t sub_A4DB1(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: int sub_A4DD9();
extern int sub_A4DD9();
// plna signatura: void sub_A4E1B( int a1);
extern void sub_A4E1B(int16_t a1);
// plna signatura: int64_t sub_A4E93( int a1, int a2, int a3, _BYTE *a4);
int64_t sub_A4E93( int16_t a1, int16_t a2, int16_t a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_A4F1F( int a1, int a2, int a3, int a4, int a5, _WORD *a6);
unsigned int sub_A4F1F( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, _WORD *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_A4F58();
extern void sub_A4F58();
// plna signatura: void ShowStarSystemPanel_A4FBE(int a1, int a2, int a3);
extern void ShowStarSystemPanel_A4FBE(void);
// plna signatura: int sub_A5045(int a1, int a2);
extern int sub_A5045();
// plna signatura: void sub_A5050();
extern void sub_A5050();
// plna signatura: void DrawRemappedPicture_A512E( int a1, int a2, int16_t *a3, int a4);
void DrawRemappedPicture_A512E( int a1, int16_t a2, int16_t *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_A53DC( int a1, int a2, int a3, int a4);
extern void sub_A53DC(int16_t a1, int16_t a2, int a3, int a4);
// plna signatura: void sub_A54F2( int a1, int a2, int a3, int a4);
extern void sub_A54F2(int16_t a1, int16_t a2, int a3, int a4);
// plna signatura: void sub_A573B( int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_A573B(int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6);
// plna signatura: int LoadFleetBanner_A5844( int a1);
extern int LoadFleetBanner_A5844(int16_t a1);
// plna signatura: int16_t sub_A58CE( int a1, int a2, int16_t *a3, int16_t *a4, _WORD *a5, int a6, int a7);
int16_t sub_A58CE( int16_t a1, int16_t a2, int16_t *a3, int16_t *a4, _WORD *a5, int16_t a6, int8_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t ShowHelpPage_A59A1(int16_t a1);
// plna signatura: int16_t ShowTitledMessage_A5EB2(int a1, int a2);
extern int16_t ShowTitledMessage_A5EB2();
// plna signatura: int16_t ShowMessageBox_A5EBF(int a1, int a2, int a3);
extern int16_t ShowMessageBox_A5EBF(int a1, int a2, int16_t a3);
// plna signatura: int sub_A6166(int16_t *a1, _WORD *a2, int a3);
int sub_A6166(int16_t *a1, _WORD *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ShowTextBox_A62E0(int a1);
extern int ShowTextBox_A62E0();
// plna signatura: int16_t sub_A63DD(int a1, int a2);
extern int16_t sub_A63DD();
// plna signatura: int16_t sub_A644D( int a1, int a2, int a3, int a4);
extern int16_t sub_A644D(int16_t a1, int a4);
// plna signatura: char sub_A64AB( unsigned int a1, _BYTE *a2, _BYTE *a3);
char sub_A64AB( int16_t a1, _BYTE *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *GetHelpLbxName_A6547(char *a1);
char *GetHelpLbxName_A6547(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A6A2E(int16_t *a1, int16_t *a2, int a3, int a4, int a5);
int sub_A6A2E(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_A6B95();
extern int16_t sub_A6B95();
// plna signatura: char sub_A6B9C( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int a27, int a28, int a29, int a30, int a31, int a32, int a33, _DWORD *a34);
char sub_A6B9C( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a6, int a7, int a8, int16_t a9, int16_t a10, int16_t a11, int16_t a12, int16_t a13, int16_t a14, int16_t a15, int16_t a16, int16_t a17, int16_t a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int16_t a27, int a28, int a29, int a30, int16_t a31, int a32, int a33, _DWORD *a34);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_A7342(int a1, int a2, int a3, int a4);
extern int sub_A7342();
// plna signatura: int sub_A7364( int a1, int a2, int a3, int a4, int a5, int a6);
extern int sub_A7364(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6);
// plna signatura: int sub_A73B7( int a1, int a2, int a3, int a4, int a5);
extern int sub_A73B7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
// plna signatura: _DWORD *sub_A742B();
_DWORD *sub_A742B();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_A744A();
extern void sub_A744A();
// plna signatura: void sub_A74C5();
extern void sub_A74C5();
// plna signatura: _DWORD *LoadCombatBeamGraphics_A7518( int a1);
_DWORD *LoadCombatBeamGraphics_A7518( int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_A7582();
_DWORD *sub_A7582();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_A75B0();
extern void sub_A75B0();
// plna signatura: char sub_A75C3( int a1, int a2, int a3);
extern char sub_A75C3(int16_t a1, int16_t a2, int a3);
void sub_A761C(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t s2, int16_t s3, int16_t s4, int16_t s5, int16_t s6, int16_t s7, int16_t s8, int16_t s9, int16_t s10, int16_t s11, int16_t s12, int16_t s13, int s14);
int sub_A8197(int16_t a1, int a2, int16_t a3, int a4, int a16, int a17, int a18, int a19);   /* wave 184: a16..a19 = stack arg_72..arg_7E */
char sub_A9033(int16_t (*from)[2], int16_t count, int16_t x, int16_t y, int16_t color, int16_t frame);
// plna signatura: void sub_A916F();
extern void sub_A916F();
// plna signatura: int sub_A9179(int result, int a2, int a3, int a4, int a5, int a6);
extern int sub_A9179(int result, int16_t a2, int16_t a3, int16_t a4, int a5, char a6);
// plna signatura: int RemoveLineEffect_A91E8(int result);
extern int RemoveLineEffect_A91E8();
// plna signatura: void UpdateLineEffects_A9223();
extern void UpdateLineEffects_A9223();
// plna signatura: _BOOL1 NoLineEffects_A929A();
extern _BOOL1 NoLineEffects_A929A();
// plna signatura: void DrawLineEffect_A92A6( int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern void DrawLineEffect_A92A6(int16_t a1, int16_t a2, int16_t a3, int a4, int a5, int a6, int a7);
// plna signatura: void sub_A93AA(int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_A93AA(int a1, int a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: int sub_A9412( int a1, int a2, int a3, int a4);
extern int sub_A9412(int16_t a1, int16_t a2, int8_t a3, int16_t a4);
int sub_A943A(int16_t a1, int16_t a2, char a3, int16_t a4);
// plna signatura: _BOOL1 sub_A947F( int a1, int a2);
extern _BOOL1 sub_A947F(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_A94A1();
extern _BOOL1 sub_A94A1();
// plna signatura: int GetAngleToCombatUnit_A94FC( int a1, int a2, int a3);
extern int GetAngleToCombatUnit_A94FC(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int GetAngleBetweenCombatUnits_A956C( int a1, int a2);
extern int16_t GetAngleBetweenCombatUnits_A956C(int16_t a1, int16_t a2);
// plna signatura: int sub_A9618(int16_t *a1);
int sub_A9618(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_A96C7( int a1, int a2, int a3, int a4, int a5);
extern _BOOL1 sub_A96C7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: void sub_A9722();
extern void sub_A9722();
// plna signatura: void sub_A97A2();
extern void sub_A97A2();
// plna signatura: int sub_A97F7( int a1, int a2, int a3, int a4);
extern int sub_A97F7(int16_t a1, int16_t a2, int16_t a3, int a4);
void sub_A9867(int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 184 */
// plna signatura: void sub_A999F(int a1, int a2, int a3, int a4, int a5);
extern void sub_A999F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
// plna signatura: int16_t GetShipSizeClass_A9AAD( int a1);
extern int16_t GetShipSizeClass_A9AAD(int16_t a1);
int16_t sub_A9AC8(int16_t a1);
// plna signatura: void sub_A9AED( int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern void sub_A9AED(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
// plna signatura: int16_t sub_A9F9E( int a1);
extern int16_t sub_A9F9E(int16_t a1);
int16_t sub_A9FCB(int16_t a1);
// plna signatura: int sub_A9FFC(int16_t *a1);
int sub_A9FFC(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_AA0E1(int result);
extern int sub_AA0E1();
// plna signatura: int sub_AA109( int a1, int a2);
extern int sub_AA109(int16_t a1, int16_t a2);
void sub_AA127(int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 184: dead code in the original */
char sub_AA281(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int8_t a5);
// plna signatura: _DWORD *sub_AA38D( int a1, int a2, int a3, int a4, int a5);
_DWORD *sub_AA38D( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_AA55B( int a1, int a2, int a3, int a4, int a5);
extern _BOOL1 sub_AA55B(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: int sub_AA5B6( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, unsigned int a13, signed int a14, int a15, int a16);
extern int sub_AA5B6();
// plna signatura: int sub_AA657( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, unsigned int a14, unsigned int a15, int a16, int a17, int a18);
extern int sub_AA657(int a1, int a2, int a3, int a4, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, unsigned int a14, unsigned int a15, int a16, int a17, int16_t a18);
// plna signatura: void sub_AAC37(int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int a8);
extern void sub_AAC37();
// plna signatura: int sub_AB11C( unsigned int a1, int a2, void *a3);
int sub_AB11C( uint16_t a1, int16_t a2, void *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_AB52E( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, unsigned int a18, int a19, int a20, int a21, int a22);
extern int sub_AB52E(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6, int a7, int a8, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, unsigned int a18, int a19, int a20, int16_t a22);
// plna signatura: void sub_AB850( int a1, int a2);
extern void sub_AB850(int16_t a1, int16_t a2);
void sub_AB8BF(int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 184 */
void sub_ABA09(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);   /* wave 184 */
void sub_ABC5D(int16_t a1, int16_t a2);   /* wave 184: weapon 34 animation */
// plna signatura: void sub_ABFF3( int a1, int a2);
extern void sub_ABFF3(int16_t a1, int a2);
void sub_AC136(int16_t a1, int16_t a2, int16_t a3);   /* wave 184: weapon 34 */
void sub_AC472(int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 184: missile hit animation */
// plna signatura: _DWORD *sub_AC619( int a1, int a2, int a3, int a4);
_DWORD *sub_AC619( int16_t a1, int16_t a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_AC87A(int16_t a1, int16_t a2);   /* wave 184: beam animation */
// plna signatura: void sub_ACB4A( int a1, unsigned int a2);
extern void sub_ACB4A(int16_t a1, uint16_t a2);
// plna signatura: _DWORD *sub_ACCDB( int a1);
_DWORD *sub_ACCDB( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_ACE08( int a1, int a2, int a3);
_BYTE *sub_ACE08( int16_t a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_ACF83( int a1, int a2, int a3);
extern int sub_ACF83(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_AD3CA( int a1, int a2);
extern void sub_AD3CA(int16_t a1, int16_t a2);
void sub_AD580(int16_t a1, int a2, int a3);
void sub_AD7F5(int16_t a1, int16_t a2, int16_t a3);   /* wave 184 */
// plna signatura: _BOOL1 sub_AD98A( int a1, int a2, int a3);
extern _BOOL1 sub_AD98A(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_ADCFF();
extern void sub_ADCFF();
// plna signatura: int sub_ADD24();
extern int sub_ADD24();
// plna signatura: void sub_ADD40( int a1, int a2, int a3, int a4, int a5);
extern void sub_ADD40(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int8_t a5);
// plna signatura: void sub_ADE18(int a1, int a2, int a3, int a4, int a5);
extern void sub_ADE18(int16_t a1, int a2, int a3, int16_t a4, int16_t a5);
// plna signatura: int sub_AEC0B( int a1, int di);
extern int sub_AEC0B(uint16_t a1, int di);
// plna signatura: void sub_AEC7B( int a1, int a2, int a3, int a4, int a5);
extern void sub_AEC7B(int16_t a1, int a2, int16_t a3, int16_t a4, int a5);
// plna signatura: void sub_AF37E( int a1, int a2, int a3, int a4);
extern void sub_AF37E(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_AF542();
extern int sub_AF542();
// plna signatura: int sub_AF5AE();
extern int sub_AF5AE();
// plna signatura: int sub_AF5F6( int a1, int a2, int a3);
extern int sub_AF5F6();
// plna signatura: char sub_AF64E();
extern char sub_AF64E();
// plna signatura: int sub_AF67A(int a1, int a2);
extern int sub_AF67A(int16_t a1);
// plna signatura: int sub_AF692( int a1, int a2, int a3);
extern int sub_AF692(int16_t a1, int a2, int16_t a3);
// plna signatura: int GetBuildingPicture_AF6DC( int a1, int a2, int a3);
extern int GetBuildingPicture_AF6DC(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: _DWORD *sub_AF74F();
_DWORD *sub_AF74F();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_AF76F( int a1);
extern int16_t sub_AF76F(int16_t a1);
// plna signatura: int sub_AF7B4(int a1, int a2, int a3);
extern int sub_AF7B4(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_AFA36( int a1);
extern char sub_AFA36();
// plna signatura: int sub_AFA5C(int a1, int a2, int a3, int a4);
extern int sub_AFA5C(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_AFAB9(int a1, int a2);
extern void sub_AFAB9(int16_t a2);
// plna signatura: int sub_AFB0D( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int a27, int a28);
extern int sub_AFB0D(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void sub_AFBC1();
extern void sub_AFBC1();
// plna signatura: char sub_AFBCB(char *a1, int a2);
char sub_AFBCB(char *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetSpecialBuildItemName_AFC6D( int a1);
extern int GetSpecialBuildItemName_AFC6D(int16_t a1);
void sub_AFD42(int16_t a1);
// plna signatura: int sub_AFDE9( int a1);
extern int16_t sub_AFDE9(int16_t a1);
// plna signatura: int sub_AFE0C( int a1, int a2);
extern int16_t sub_AFE0C(int16_t a1, int16_t a2);
// plna signatura: int sub_AFE48(int a1, int a2);
extern int sub_AFE48();
// plna signatura: int sub_AFE6E( int a1);
extern int16_t sub_AFE6E(int16_t a1);
// plna signatura: int CompareTechNames_AFEE0(int16_t *a1, int16_t *a2);
int CompareTechNames_AFEE0(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_AFEFC(int a1, int a2, int a3);
extern int sub_AFEFC();
// plna signatura: void sub_AFF9E();
extern void sub_AFF9E();
// plna signatura: int sub_B0397(int result);
extern int sub_B0397();
// plna signatura: int sub_B0499(int result);
extern int sub_B0499();
// plna signatura: void sub_B04FD();
extern void sub_B04FD();
// plna signatura: void sub_B0663();
extern void sub_B0663();
// plna signatura: int sub_B08CA();
extern int sub_B08CA();
// plna signatura: int sub_B094C();
extern int sub_B094C();
// plna signatura: char sub_B09CE();
extern char sub_B09CE();
// plna signatura: _DWORD *LoadColonyBuildingGraphics_B0A24();
_DWORD *LoadColonyBuildingGraphics_B0A24();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_B0A9C( int a1);
extern void sub_B0A9C(int16_t a1);
// plna signatura: int sub_B0AE3(_DWORD _p0);
void sub_B0AE3(int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int64_t sub_B0BAE(int16_t *a1, int a2, int a3, unsigned int a4);
int64_t sub_B0BAE(int16_t *a1, int a2, char a3, uint8_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char FormatShipDesignSpecs_B0CF6(int a1, int a2, int a3);
extern char FormatShipDesignSpecs_B0CF6(uint8_t* a1, int a2, int8_t a3);
// plna signatura: void sub_B124A(int a1);
extern void sub_B124A();
// plna signatura: void sub_B12AC(int a1);
extern void sub_B12AC(int16_t a1);
// plna signatura: void sub_B13A0(int a1);
extern void sub_B13A0(int16_t a1);
// plna signatura: void HighlightBuildListItem_B1458();
extern void HighlightBuildListItem_B1458();
// plna signatura: int sub_B16F0( int a1);
extern int16_t sub_B16F0(int16_t a1);
// plna signatura: char AddToBuildQueue_B1715( int a1);
extern char AddToBuildQueue_B1715();
// plna signatura: int FindBuildQueueItem_B1C5D( int a1, int a2);
extern int16_t FindBuildQueueItem_B1C5D(int16_t a1, int16_t a2);
// plna signatura: int sub_B1D57( int a1);
extern int16_t sub_B1D57(int16_t a1);
// plna signatura: int16_t RemoveBuildQueueItem_B1E19( int a1, int a2);
extern int16_t RemoveBuildQueueItem_B1E19();
// plna signatura: int16_t RemoveRefitFromQueue_B1E77( int a1);
extern int16_t RemoveRefitFromQueue_B1E77(int16_t a1);
// plna signatura: void RemoveBuildItemFromQueue_B206F( int a1, int a2);
extern void RemoveBuildItemFromQueue_B206F(int16_t a1, int16_t a2);
// plna signatura: int16_t ClearBuildQueue_B20A1( int a1);
extern int16_t ClearBuildQueue_B20A1(int16_t a1);
// plna signatura: int sub_B20BD();
extern int sub_B20BD();
// plna signatura: int sub_B20ED( int a1, int a2);
extern int sub_B20ED(int16_t a1, int16_t a2);
// plna signatura: int ShiftBuildListItems_B2150( int a1);
extern int ShiftBuildListItems_B2150(int16_t a1);
// plna signatura: void QueueShipRefit_B2190();
extern void QueueShipRefit_B2190();
// plna signatura: void sub_B230D( int a1, int a2);
extern void sub_B230D();
// plna signatura: int sub_B23FA( int a1, int a2, int a3);
extern int sub_B23FA(int8_t a1);
// plna signatura: int16_t sub_B2501(int a1, int a2);
extern int16_t sub_B2501(void);
// plna signatura: void HandleBuildListClick_B2542(int16_t *a1, int16_t *a2, int a3);
void HandleBuildListClick_B2542(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *GetBuildItemName_B2FFA( int a1);
_BYTE *GetBuildItemName_B2FFA( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_B306F();
extern void sub_B306F();
// plna signatura: void sub_B325A();
extern void sub_B325A();
// plna signatura: int sub_B32B4(int16_t *a1);
int sub_B32B4(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_B32CA(int a1);
extern int sub_B32CA();
// plna signatura: void DrawBuildItemInfo_B3328();
extern void DrawBuildItemInfo_B3328();
// plna signatura: void PrintBuildItemCosts_B3B56( int a1, int a2, _WORD *a3);
void PrintBuildItemCosts_B3B56( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawBuildListScreen_B3CF7();
extern void DrawBuildListScreen_B3CF7();
// plna signatura: int sub_B3E7A();
extern int sub_B3E7A();
// plna signatura: void BuildListScreen_B4041( int a1, int16_t *a2);
void BuildListScreen_B4041(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_B432D();
extern unsigned int sub_B432D();
// plna signatura: _DWORD *sub_B435A();
_DWORD *sub_B435A();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_B4379();
extern void sub_B4379();
// plna signatura: _BYTE *sub_B4383( int a1);
_BYTE *sub_B4383( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_B43A6();
extern unsigned int sub_B43A6();
// plna signatura: unsigned int sub_B44EB( int a1);
extern unsigned int sub_B44EB(int16_t a1);
// plna signatura: int sub_B4523( int a1);
extern int sub_B4523(int16_t a1);
// plna signatura: int sub_B45D4( int a1);
extern int sub_B45D4(int16_t a1);
// plna signatura: void sub_B4606( int a1);
extern void sub_B4606(int16_t a1);
// plna signatura: void sub_B46CF();
extern void sub_B46CF();
// plna signatura: int sub_B4733( int a1, int a2, int a3, int a4);
extern int sub_B4733(int16_t a1, char a2, char a3, char a4);
// plna signatura: void ShowEnemyShipsBomb_B4800();
extern void ShowEnemyShipsBomb_B4800();
// plna signatura: int sub_B48EB(int a1);
extern int sub_B48EB(void);
// plna signatura: int16_t ShowColonyBombed_B494B();
extern int16_t ShowColonyBombed_B494B();
// plna signatura: void DrawBombingResults_B4B51();
extern void DrawBombingResults_B4B51();
int16_t ShowBombardment_B4D02(type_bombardment *bombing);
// plna signatura: int sub_B4E64( int a1, int a2, int a3, int a4);
extern int sub_B4E64(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_B4EF6( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, _WORD *a9, int16_t *a10, _WORD *a11);
int16_t sub_B4EF6( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, uint8_t a7, int a8, _WORD *a9, int16_t *a10, _WORD *a11);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_B53B6( int a1, int a2, int a3, int a4);
extern int sub_B53B6(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_B53C8(int a1, int a2, int a3, int a4);
extern int sub_B53C8(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_B53CC( int a1, int a2, int a3, int a4, int a5);
extern int sub_B53CC(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int8_t a5);
// plna signatura: void sub_B55A3( int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_B55A3(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: void sub_B55C7(int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_B55C7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: void sub_B55CF( int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern void sub_B55CF(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, uint8_t a7);
// plna signatura: void sub_B5ED2( int a1, int a2, int a3, int a4);
extern void sub_B5ED2(int16_t a1, int16_t a2, int16_t a3, int a4);
// plna signatura: uint8_t sub_B5FBE();
extern uint8_t sub_B5FBE();
// plna signatura: void sub_B6099();
extern void sub_B6099();
// plna signatura: int16_t sub_B6227( int a1, _WORD *a2, _WORD *a3);
int16_t sub_B6227( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawColonyRoads_B6255();
extern void DrawColonyRoads_B6255();
// plna signatura: void sub_B62D3();
extern void sub_B62D3();
// plna signatura: void sub_B634B(int a1, int a2);
extern void sub_B634B();
int8_t sub_B6352(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t *a6, int16_t a7);
// plna signatura: int GetColonyVegetationPicture_B65D8( int a1, int a2);
extern int GetColonyVegetationPicture_B65D8(int16_t a1, int16_t a2);
// plna signatura: int sub_B6647( int a1, int a2, int a3);
extern int16_t sub_B6647(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_B66D0( int a1);
extern int16_t sub_B66D0(int16_t a1);
// plna signatura: int sub_B67E4( int a1, int a2);
extern int16_t sub_B67E4(int16_t a1, int16_t a2);
// plna signatura: int sub_B6860(_WORD *a1, _WORD *a2, _WORD *a3, int a4);
int16_t sub_B6860(_WORD *a1, _WORD *a2, _WORD *a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_B6932();
extern int sub_B6932();
// plna signatura: void sub_B6977();
extern void sub_B6977();
// plna signatura: void sub_B6B95( int a1, int a2, unsigned int a3);
extern void sub_B6B95(int16_t a1, int16_t a2, uint8_t a3);
// plna signatura: unsigned int sub_B6D05();
extern unsigned int sub_B6D05();
// plna signatura: void sub_B6D47();
extern void sub_B6D47();
// plna signatura: _DWORD *sub_B6D51();
_DWORD *sub_B6D51();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_B7185( int a1, int a2);
extern unsigned int sub_B7185(int16_t a1, int16_t a2);
unsigned int sub_B71A0(int16_t a1, int16_t a2);
// plna signatura: int sub_B71B9();
extern int sub_B71B9();
// plna signatura: char DrawColonyAttacked_B7289();
extern char DrawColonyAttacked_B7289();
int16_t ShowColonyAttacked_B7491(type_ground_army *a1, type_ground_army *a2, int a3, int16_t a4);
int16_t sub_B771D( uint8_t a1);
// plna signatura: int16_t sub_B774D();
extern int16_t sub_B774D();
// plna signatura: int16_t sub_B776D( unsigned int a1);
extern int16_t sub_B776D(uint8_t a1);
void sub_B7786();
// plna signatura: int sub_B77A6();
extern int sub_B77A6();
void sub_B7825();
type_ground_soldier *sub_B78BE( uint8_t a1);
type_ground_soldier *sub_B7908( uint8_t a1, int16_t a2, int8_t a3);
void sub_B7990();
void sub_B7A12();
void sub_B7ACC();
int16_t sub_B7B1C(type_ground_soldier *a1);
int16_t sub_B7B57(type_ground_soldier *a1);
void sub_B7B92( uint8_t a1);
char sub_B7C8D(type_ground_soldier *a1, _WORD *a2, _WORD *a3);
char sub_B7D48(type_ground_soldier *a1, _WORD *a2, _WORD *a3);
type_ground_soldier *sub_B7E22( uint8_t a1);
void sub_B7E84(type_ground_soldier *a1);
// plna signatura: int sub_B81F7( unsigned int a1, int a2, unsigned int a3);
extern int sub_B81F7(uint8_t a1, uint8_t a2, uint8_t a3);
void sub_B828C(type_ground_soldier *a1);
char sub_B83ED(type_ground_soldier *a1);
void sub_B8575(type_ground_soldier *a1);
void sub_B861F(type_ground_soldier *a1);
// plna signatura: void sub_B86B4( unsigned int a1);
extern void sub_B86B4(uint8_t a1);
type_ground_soldier *sub_B86F6( uint8_t a1);
int16_t sub_B8732( int16_t a1, uint8_t a2);
// plna signatura: int sub_B877D( unsigned int a1);
extern int16_t sub_B877D(uint8_t a1);
void sub_B87CD( uint8_t a1);
void sub_B88B2( uint8_t a1);
int sub_B896D(int16_t a1, type_ground_army *a3);
// plna signatura: void DrawAttackSummary_B8BC7();
extern void DrawAttackSummary_B8BC7();
// plna signatura: void DrawDefenseSummary_B8C8B();
extern void DrawDefenseSummary_B8C8B();
int PrintGroundCombatLine_B8D4A(int a1, int16_t a2, _WORD *a3, type_ground_army *a4);
void sub_B8DBE(type_ground_army *a1, _WORD *a2);
void PrintGroundCombatBonuses_B8E43(type_ground_army *a1, _WORD *a2);
// plna signatura: int sub_B8EFB(int a1, int a2);
extern int sub_B8EFB(int a1, int16_t a2);
void sub_B8F5F(type_ground_soldier *a1);
int16_t sub_B92A4( uint8_t a1);
void sub_B92F8(type_ground_soldier *a1, int a3);
// plna signatura: unsigned int sub_B937B();
extern unsigned int sub_B937B();
// plna signatura: _DWORD *sub_B93A8();
_DWORD *sub_B93A8();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_B93C7();
extern void sub_B93C7();
// plna signatura: int DrawColonyBuilt_B93D1();
extern int DrawColonyBuilt_B93D1();
// plna signatura: int DrawColonyBuiltInfo_B953E( int a1);
extern int DrawColonyBuiltInfo_B953E(int16_t a1);
// plna signatura: int ShowColonyBuilt_B9802(int a1, int a2, int16_t *a3);
int ShowColonyBuilt_B9802(int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_B9A8C();
extern void sub_B9A8C();
// plna signatura: int FindPickedColonist_B9AD7( int a1);
extern int16_t FindPickedColonist_B9AD7(int16_t a1);
// plna signatura: int sub_B9B0F( int a1);
extern int16_t sub_B9B0F(int16_t a1);
// plna signatura: void sub_B9B49(int a1, int a2);
extern void sub_B9B49(int16_t a1, int16_t a2);
// plna signatura: void PickUpColonists_B9C3D( int a1, int a2, int a3);
extern void PickUpColonists_B9C3D(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_B9CE3( int a1, int a2, int a3, int a4);
extern _BOOL1 sub_B9CE3(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int64_t sub_B9DA2( int a1, int a2, int a3);
extern int64_t sub_B9DA2(int16_t a1, int16_t a2, int a3);
// plna signatura: char MovePickedColonists_B9E94( int a1);
extern char MovePickedColonists_B9E94(int16_t a1, int16_t a2);   /* wave 182: (a1, a2) */
// plna signatura: char sub_BA5DA( int a1, int a2, int a3);
extern char sub_BA5DA();
// plna signatura: int sub_BA8BF( int a1);
extern int16_t sub_BA8BF(int16_t a1);
// plna signatura: int sub_BA90B( int a1, int a2, int a3, int a4);
extern int sub_BA90B(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int sub_BA96D( int a1);
extern int16_t sub_BA96D(int16_t a1);
// plna signatura: int RemoveEmptyBuildQueueItems_BA9A5( int a1);
extern int RemoveEmptyBuildQueueItems_BA9A5(int16_t a1);
// plna signatura: int RemoveBuildQueueItem_BA9EC( int a1, int a2);
extern int RemoveBuildQueueItem_BA9EC(int16_t a1, int a2);
// plna signatura: void PurgeColonyBuildQueue_BAA3B( int a1);
extern void PurgeColonyBuildQueue_BAA3B(int16_t a1);
// plna signatura: int PurgeColonyBuildQueueAlt_BAA6B( int a1);
extern int PurgeColonyBuildQueueAlt_BAA6B(int16_t a1);
// plna signatura: int sub_BAAC5( int a1, int a2, int a3);
extern int sub_BAAC5(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_BABA4(int a1, int a2, int a3);
extern void sub_BABA4(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_BAC4C( int a1, int a2, int a3);
extern void sub_BAC4C(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_BAC81( unsigned int a1);
extern int sub_BAC81();
// plna signatura: int sub_BADA0(int a1);
extern int sub_BADA0();
// plna signatura: int16_t GetColonistOwner_BADCC( int a1, int a2);
extern int16_t GetColonistOwner_BADCC(int16_t a1, int16_t a2);
// plna signatura: int sub_BAE1A( int a1, int a2);
extern int sub_BAE1A(int16_t a1, int16_t a2);
// plna signatura: int sub_BAE88();
extern int sub_BAE88();
// plna signatura: int SetColonyShadowFont_BAEFE();
extern int SetColonyShadowFont_BAEFE();
// plna signatura: void SetPlayerColorFont_BAF3C( unsigned int a1, unsigned int a2);
extern void SetPlayerColorFont_BAF3C(int8_t a1, uint8_t a2);
// plna signatura: int sub_BAF84( unsigned int a1, unsigned int a2);
extern int sub_BAF84(uint8_t a1, int8_t a2);
// plna signatura: void sub_BAFC9( unsigned int a1, int a2);
extern void sub_BAFC9(int8_t a1, uint8_t a2);
// plna signatura: int sub_BB012( unsigned int a1, unsigned int a2);
extern int sub_BB012(uint8_t a1, uint8_t a2);
// plna signatura: int SetColonyFont_BB04E( unsigned int a1);
extern int SetColonyFont_BB04E(uint8_t a1);
// plna signatura: int sub_BB082( int a1, int a2);
extern int sub_BB082(int16_t a1);
// plna signatura: int sub_BB0C4();
extern int sub_BB0C4();
// plna signatura: int GetJobName_BB0F0( unsigned int a1);
extern int GetJobName_BB0F0(int16_t a1);
// plna signatura: int sub_BB121( int a1);
extern int sub_BB121(int8_t a1);
// plna signatura: int sub_BB147( int a1);
extern int sub_BB147(int16_t a1);
// plna signatura: int SetCurrentColony_BB16A( int a1);
extern int SetCurrentColony_BB16A(int16_t a1);
// plna signatura: int UpdateColonyScreen_BB1A6( int a1, int a2);
extern int UpdateColonyScreen_BB1A6(int16_t a1);
// plna signatura: void sub_BB1FA();
extern void sub_BB1FA();
// plna signatura: int AbortColonistDrag_BB2CB(int a1);
extern int AbortColonistDrag_BB2CB(void);
// plna signatura: int sub_BB382(int a1);
extern int sub_BB382(int16_t a1);
// plna signatura: int16_t sub_BB39F( int a1);
extern int16_t sub_BB39F(int16_t a1);
// plna signatura: char *GetBuildingName_BB3DB( int a1);   /* vlna 89d */
extern char *GetBuildingName_BB3DB(int16_t a1);
// plna signatura: char *GetTechName_BB40D( int a1);   /* vlna 89d */
extern char *GetTechName_BB40D(int16_t a1);
// plna signatura: char sub_BB418( int a1);
extern char sub_BB418();
// plna signatura: int64_t sub_BB469( int a1, int a2, int a3);
extern int64_t sub_BB469(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int GetColonistIcon_BB4A9( int a1, int a2);
extern int GetColonistIcon_BB4A9(int16_t a1, int16_t a2);
int sub_BB53E(int16_t a1);
extern int sub_BB53E(int16_t a1);
// plna signatura: int GetColonistPicture_BB54D( int a1, unsigned int a2, int a3);
extern int GetColonistPicture_BB54D(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_BB5BB( int a1, int a2);
extern int sub_BB5BB(int16_t a1, int16_t a2);
// plna signatura: int GetCurrentPlayerJobIcon_BB5DB( int a1, int a2);
extern int GetCurrentPlayerJobIcon_BB5DB(int16_t a1, int16_t a2);
// plna signatura: int sub_BB670( int a1, int a2);
extern int sub_BB670(int16_t a1, int16_t a2);
// plna signatura: int GetTroopTypeName_BB695( int a1, int a2);
extern int GetTroopTypeName_BB695(int16_t a1, int16_t a2);
// plna signatura: int GetJobIcon_BB723( int a1, int a2, int a3);
extern int GetJobIcon_BB723(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: _DWORD *sub_BB7BB();
_DWORD *sub_BB7BB();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_BB7DB();
_DWORD *sub_BB7DB();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *LoadColonyPopupPictures_BB822();
_DWORD *LoadColonyPopupPictures_BB822();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int LoadColonyLeaderPicture_BB8DD();
extern int LoadColonyLeaderPicture_BB8DD();
// plna signatura: int LoadStarPictures_BB91D();
extern int LoadStarPictures_BB91D();
// plna signatura: int sub_BB954(int a1, int a2);
extern int sub_BB954();
// plna signatura: int LoadColonyGraphic_BBA8E(int a1);
extern int LoadColonyGraphic_BBA8E();
// plna signatura: int sub_BBB8A(int a1);
extern int sub_BBB8A(int16_t a1);
// plna signatura: int sub_BBB9F( int a1);
extern int sub_BBB9F(int16_t a1);
// plna signatura: int sub_BBBBA( unsigned int a1);
extern int16_t sub_BBBBA(int16_t a1);
// plna signatura: int sub_BBC16();
extern int sub_BBC16();
// plna signatura: int sub_BBC46( int a1, int a2, int a3);
extern int sub_BBC46(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_BBC6F(int a1, int a2, int a3);
extern int sub_BBC6F(int a1, int a2, int8_t a3);
// plna signatura: int sub_BBC8B(int a1, int a2, int a3);
extern int sub_BBC8B(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_BBCDC();
extern int sub_BBCDC();
// plna signatura: void sub_BBCF5();
extern void sub_BBCF5();
// plna signatura: int sub_BBD05();
extern int sub_BBD05();
// plna signatura: _BOOL1 sub_BBD37(int a1, int16_t *a2, int16_t *a3);
_BOOL1 sub_BBD37(int16_t a1, int16_t *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_BBDC9();
extern void sub_BBDC9();
// plna signatura: int sub_BBF5E();
extern int16_t sub_BBF5E();
// plna signatura: int sub_BBFAE(int result, _WORD *a2, int16_t *a3);
int sub_BBFAE(int result, _WORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_BC05E( int a1, int a2, int a3, int a4);
extern int sub_BC05E(int16_t a1, int16_t a2, int16_t a3, uint8_t a4);
// plna signatura: _BOOL1 sub_BC21B( int a1);
extern _BOOL1 sub_BC21B(int16_t a1);
// plna signatura: int sub_BC27F( int a1);
extern int sub_BC27F(int16_t a1);
// plna signatura: char sub_BC2EE( int a1, int16_t *a2);
char sub_BC2EE( int16_t a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_BC30B(int a1, int a2);
extern int sub_BC30B(int16_t a1, char a2);
// plna signatura: int16_t GetColonyGridPoint_BC5D8( int a1, int a2, int a3);
extern int16_t GetColonyGridPoint_BC5D8(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int16_t GetColonyGridCell_BC5F2( int a1, int a2, int16_t *a3, int16_t *a4);
int16_t GetColonyGridCell_BC5F2( int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_BC6A5(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4, int16_t *a5, int16_t *a6);
void sub_BC6A5(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4, int16_t *a5, int16_t *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_BC768( int a1, int a2, int a3, int a4);
extern _BOOL1 sub_BC768(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: char sub_BC7E3(int16_t *a1);
char sub_BC7E3(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_BC811( int a1, int a2);
extern void sub_BC811(int16_t a1, int16_t a2);
// plna signatura: int sub_BC866(int a1, int a2, int a3);
extern int16_t sub_BC866();
// plna signatura: int sub_BC8A6(int a1, int a2);
extern int16_t sub_BC8A6(int16_t a1, int a2);
// plna signatura: int sub_BC8DF(int a1);
extern int sub_BC8DF();
// plna signatura: void sub_BC928();
extern void sub_BC928();
// plna signatura: char sub_BC932( int a1);
extern char sub_BC932(int16_t a1);
// plna signatura: int16_t sub_BC972( int a1, int a2, int a3, int a4, int a5, int a6);
extern int16_t sub_BC972(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a6);
// plna signatura: int GetColonistKind_BCACF( int a1, int a2);
extern uint16_t GetColonistKind_BCACF(int16_t a1, int16_t a2);
// plna signatura: int sub_BCB07(int a1);
extern int sub_BCB07(int16_t a1);
// plna signatura: int sub_BCB4B( int a1);
extern int sub_BCB4B(int16_t a1);
// plna signatura: int sub_BCBA0(int a1);
extern int16_t sub_BCBA0(int16_t a1);
// plna signatura: int sub_BCBE6(int a1);
extern int16_t sub_BCBE6(int16_t a1);
// plna signatura: int sub_BCC3D();
extern int sub_BCC3D();
// plna signatura: int sub_BCC6D( int a1);
extern int sub_BCC6D(int16_t a1);
// plna signatura: int sub_BCD70(void);
int sub_BCD8B(void);
extern int sub_BCD70(void);
int sub_BCD8B(void);
// plna signatura: void sub_BCE5E();
extern void sub_BCE5E();
// plna signatura: void sub_BCE7E(int a1);
extern void sub_BCE7E();
// plna signatura: int sub_BCEA2(int a1, int a2, int a3, unsigned int a4);
extern int sub_BCEA2();
// plna signatura: int sub_BD1FB();
extern int sub_BD1FB();
// plna signatura: int sub_BD236();
extern int sub_BD236();
// plna signatura: int DrawColonyLeaderInfo_BD26C();
extern int DrawColonyLeaderInfo_BD26C();
// plna signatura: int sub_BD3C1();
extern int sub_BD3C1();
// plna signatura: void sub_BD3E3();
extern void sub_BD3E3();
// plna signatura: int DrawColonyTitle_BD434();
extern int DrawColonyTitle_BD434();
// plna signatura: int sub_BD707();
extern int sub_BD707();
// plna signatura: int PrintBottomMessage_BD727(int a1);
extern int PrintBottomMessage_BD727();
// plna signatura: int sub_BD790();
extern int sub_BD790();
// plna signatura: int sub_BD7F2();
extern int sub_BD7F2();
// plna signatura: int sub_BD840();
extern int sub_BD840();
// plna signatura: int sub_BD8F6( int a1);
extern int sub_BD8F6(int16_t a1);
// plna signatura: int sub_BD947( int a1);
extern int sub_BD947(int16_t a1);
// plna signatura: int sub_BD988( int a1, int a2, int a3, int a4, int a5);
extern int sub_BD988(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// plna signatura: void sub_BDA57();
extern void sub_BDA57();
// plna signatura: void sub_BDAB4( int a1, int a2, int a3);
extern void sub_BDAB4(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_BDB62( int a1);
extern void sub_BDB62(int16_t a1);
// plna signatura: void sub_BDB79( int a1);
extern void sub_BDB79(int16_t a1);
// plna signatura: int sub_BDBB9( int a1, int a2);
extern int16_t sub_BDBB9(int16_t a1, int16_t a2);
// plna signatura: int sub_BDC18( int a1, int a2);
extern int sub_BDC18(int16_t a1, int16_t a2);
// plna signatura: int GetColonyBuildTurns_BDC93( int a1);
extern int16_t GetColonyBuildTurns_BDC93(int16_t a1);
// plna signatura: int PrintBuildTurns_BDCD8();
extern int PrintBuildTurns_BDCD8();
// plna signatura: int DrawColonyBuildItem_BDD2F();
extern int DrawColonyBuildItem_BDD2F();
// plna signatura: int sub_BDFB9();
extern int sub_BDFB9();
// plna signatura: int16_t ConfirmDestroyBuilding_BE09C(int16_t *a1, _WORD *a2);
int16_t ConfirmDestroyBuilding_BE09C(int16_t *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_BE271( int a1, int a2, unsigned int a3);
extern void sub_BE271(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_BE306(int a1);
extern int sub_BE306(int16_t a1);
// plna signatura: void sub_BE366();
extern void sub_BE366();
// plna signatura: unsigned int sub_BE44A();
extern unsigned int sub_BE44A();
// plna signatura: int sub_BE508(int result, int a2);
extern int sub_BE508(int16_t result, int16_t a2);
// plna signatura: char ConfirmDestroyBuilding2_BE530(int16_t *a1, _WORD *a2);
char ConfirmDestroyBuilding2_BE530(int16_t *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_BE896( int a1, int a2);
extern void sub_BE896(int16_t a1, int16_t a2);
// plna signatura: void sub_BE960( int a1, int a2, int a3, int a4, int a5);
extern void sub_BE960(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5);
// plna signatura: void sub_BEA33( int a1, int a2);
extern void sub_BEA33(int16_t a1, int16_t a2);
// plna signatura: int sub_BEB1D(int result, int a2, int16_t *a3);
int sub_BEB1D(int result, int16_t a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_BEBAE( int a1, _WORD *a2, _WORD *a3);
int16_t sub_BEBAE( int16_t a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_BEBDC();
extern void sub_BEBDC();
// plna signatura: int sub_BECA9(int16_t *a1);
int sub_BECA9(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char DrawColonyScreen_BED21(int a1, int a2);
extern char DrawColonyScreen_BED21();
// plna signatura: int sub_BEF4D( int a1);
extern int sub_BEF4D(int16_t a1);
// plna signatura: _BOOL1 sub_BEFA8( int a1);
extern _BOOL1 sub_BEFA8(int16_t a1);
// plna signatura: unsigned int sub_BF01B(int a1, int a2);
extern unsigned int sub_BF01B();
// plna signatura: char *sub_BF399();
char *sub_BF399();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_BF456();
extern unsigned int sub_BF456();
// plna signatura: int ResetStarPopupFields_BF500();
extern int ResetStarPopupFields_BF500();
// plna signatura: int sub_BF52F();
extern int sub_BF52F();
// plna signatura: char LoadColonyPalette_BF55A();
extern char LoadColonyPalette_BF55A();
// plna signatura: void sub_BF581();
extern void sub_BF581();
// plna signatura: int sub_BF5D4();
extern int sub_BF5D4();
// plna signatura: void sub_BF615();
extern void sub_BF615();
// plna signatura: void sub_BF627(int16_t *a1, _WORD *a2);
void sub_BF627(int16_t *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_BF72C(_WORD *a1, _WORD *a2, int16_t *a3);
int sub_BF72C(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_BF802(int16_t *a1, int16_t *a2);
char sub_BF802(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int BuyProduction_BFC0B( int a1);
extern int BuyProduction_BFC0B(int16_t a1);
// plna signatura: char sub_BFDEE(_WORD *a1, int a2, int a3);
char sub_BFDEE(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_C01FC(int result, int a2);
extern int16_t sub_C01FC(int16_t result, int16_t a2);
// plna signatura: int sub_C0257( int a1, int a2);
extern int sub_C0257(int16_t a1);
// plna signatura: char sub_C02F9(int16_t *a1, int16_t *a2, int16_t *a3);
char sub_C02F9(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ShowPlaceOrdersPrompt_C035E(int a1);
extern int ShowPlaceOrdersPrompt_C035E(void);
// plna signatura: int16_t ColonyScreen_C058A(int a1, int16_t *a2);
int16_t ColonyScreen_C058A(int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetPlanetPicture_C0965(int a1);
extern int GetPlanetPicture_C0965(int16_t a1);
// plna signatura: void PictureToMouse_C097A(int16_t *a1);
void PictureToMouse_C097A(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t PictureToMouseSimple_C0A5F(int16_t *a1);
int16_t PictureToMouseSimple_C0A5F(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void CancelColonistPick_C0ABC();
extern void CancelColonistPick_C0ABC();
int ResetMouseCursor_C0AF4(void);
extern int ResetMouseCursor_C0AF4(void);
// plna signatura: char sub_C0B09();
extern char sub_C0B09();
// plna signatura: int sub_C0B81();
extern int sub_C0B81();
// plna signatura: int HandleColonyDebugKeys_C0B87();
extern int HandleColonyDebugKeys_C0B87();
// plna signatura: int sub_C0DBC(int a1);
extern int sub_C0DBC(int16_t a1);
// plna signatura: void sub_C0E1D( int a1, int a2, int a3);
extern void sub_C0E1D(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: _DWORD *LoadRefitGraphics_C0ED4();
_DWORD *LoadRefitGraphics_C0ED4();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_C0F3E(int16_t *a1, int16_t *a2);
int sub_C0F3E(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C0FBD();
extern void sub_C0FBD();
// plna signatura: unsigned int sub_C10EA();
extern unsigned int sub_C10EA();
// plna signatura: unsigned int sub_C1209();
extern unsigned int sub_C1209();
// plna signatura: int sub_C12AB();
extern int sub_C12AB();
// plna signatura: void sub_C132A( int a1, int a2);
extern void sub_C132A(int16_t a1, int16_t a2);
// plna signatura: void sub_C143E( int a1);
extern void sub_C143E(int16_t a1);
// plna signatura: void sub_C1499();
extern void sub_C1499();
// plna signatura: void DrawChooseRefitShip_C14E8();
extern void DrawChooseRefitShip_C14E8();
// plna signatura: int RefitListClick_C1576(_WORD *a1, _WORD *a2);
int RefitListClick_C1576(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ChooseRefitShip_C187B(int16_t *a1);
int ChooseRefitShip_C187B(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int LoadCustomRefitGraphics_C19BA(void);
extern int LoadCustomRefitGraphics_C19BA(void);
// plna signatura: void sub_C19D6();
extern void sub_C19D6();
// plna signatura: void sub_C1B2F(int a1);
extern void sub_C1B2F();
// plna signatura: void PickRefitDesign_C1B68();
extern void PickRefitDesign_C1B68();
// plna signatura: void DrawChooseCustomRefitShip_C1D6B();
extern void DrawChooseCustomRefitShip_C1D6B();
int QuickRefitPopup_C1E74(int16_t *a1, _WORD *a2);
// plna signatura: int ChooseCustomRefitShip_C20AF( int a1, int16_t *a2);
int ChooseCustomRefitShip_C20AF( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void LoadEventNames_C2259();
extern void LoadEventNames_C2259();
// plna signatura: int sub_C24B1();
extern int sub_C24B1();
// plna signatura: int LoadColoniesScreenGraphics_C24CA();
extern int LoadColoniesScreenGraphics_C24CA();
// plna signatura: void DrawColoniesScrollbar_C2539();
extern void DrawColoniesScrollbar_C2539();
// plna signatura: int16_t sub_C2685( int a1, int16_t *a2, int16_t *a3);
int16_t sub_C2685( int16_t a1, int16_t *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawEmpireSummary_C26F4();
extern int DrawEmpireSummary_C26F4();
// plna signatura: void sub_C28A8( int a1);
extern void sub_C28A8(int16_t a1);
// plna signatura: int sub_C2994( int a1, int a2);
extern int16_t sub_C2994(int16_t a1, int16_t a2);
// plna signatura: void sub_C2A9A( int a1, int a2);
extern int16_t sub_C2A9A(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: void sub_C2B72( int a1);
extern void sub_C2B72(int16_t a1);
// plna signatura: void sub_C2E4D();
extern void sub_C2E4D();
void DrawColoniesRow_C3111(int16_t row);
// plna signatura: int sub_C34DD( int a1, int a2);
extern int16_t sub_C34DD(int16_t a1, int16_t a2);
// plna signatura: int sub_C34F3( int16_t a1, int16_t a2);
extern int16_t sub_C34F3();
// plna signatura: int sub_C3555( int a1);
extern int16_t sub_C3555(int16_t a1);
// plna signatura: int sub_C3614( int a1, int a2);
extern int16_t sub_C3614(int16_t a1, int16_t a2);
// plna signatura: int sub_C36F5( int a1, int a2);
extern int sub_C36F5(int16_t a1, int16_t a2);
// plna signatura: int sub_C3737( int a1, int a2);
extern int sub_C3737(int16_t a1, int16_t a2);
// plna signatura: int sub_C377D( int a1, int a2);
extern int sub_C377D(int16_t a1, int16_t a2);
// plna signatura: int sub_C37C3( int a1, int a2);
extern int sub_C37C3(int16_t a1, int16_t a2);
// plna signatura: int sub_C3809( int a1, int a2);
extern int sub_C3809(int16_t a1, int16_t a2);
// plna signatura: int sub_C386B( int a1, int a2);
extern int16_t sub_C386B(int16_t a1, int16_t a2);
// plna signatura: _WORD *sub_C3947();
_WORD *sub_C3947();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C3996();
extern void sub_C3996();
// plna signatura: int sub_C3A07( int a1, int a2, int a3);
extern int sub_C3A07(int16_t a1, int16_t a2, int a3);
// plna signatura: void sub_C3A9A( int a1, unsigned int a2);
extern void sub_C3A9A(int16_t a1, uint8_t a2);
// plna signatura: void sub_C3B0F( int a1);
extern void sub_C3B0F();
// plna signatura: void DrawSelectedColonyInfo_C3B3C();
extern void DrawSelectedColonyInfo_C3B3C();
// plna signatura: int sub_C3CFB();
extern int sub_C3CFB();
// plna signatura: void DrawColoniesScreen_C3D34( int a1);
extern void DrawColoniesScreen_C3D34();
// plna signatura: char sub_C3F30(int16_t *a1, int16_t *a2);
char sub_C3F30(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_C4169(_WORD *a1, int16_t *a2, int a3);
int16_t sub_C4169(_WORD *a1, int16_t *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_C42B4( int a1);
extern int16_t sub_C42B4();
// plna signatura: int16_t sub_C4302( int a1);
extern int16_t sub_C4302();
// plna signatura: char sub_C4343(int16_t *a1, int16_t *a2, int a3);
char sub_C4343(int16_t *a1, int16_t *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void ColoniesScreen_C4562(int a1, int16_t *a2, int a3);
void ColoniesScreen_C4562(int a1, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C47C1(_WORD *a1, _WORD *a2);
void sub_C47C1(_WORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_C48EF( int a1, int a2);
extern int16_t sub_C48EF(int16_t a1, int16_t a2);
// plna signatura: int sub_C49AA( int a1, int a2);
extern int sub_C49AA(int16_t a1, int16_t a2);
// plna signatura: int sub_C49C9(int a1, int a2);
extern int sub_C49C9(int16_t a1, int16_t a2);
// plna signatura: int FormatPlanetSummary_C4B98(int a1, int a2, int a3);
extern int FormatPlanetSummary_C4B98(int a1, int16_t a2, int16_t a3);
// plna signatura: unsigned int sub_C4ED1( int a1, int a2, int a3);
extern unsigned int sub_C4ED1(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_C500B(int a1, int a2);
extern void sub_C500B(int16_t a1, int16_t a2);
// plna signatura: _DWORD *LoadColonyPopupPictures2_C52F6();
_DWORD *LoadColonyPopupPictures2_C52F6();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_C534E();
extern unsigned int sub_C534E();
// plna signatura: int sub_C53C9( int a1);
extern int sub_C53C9(int16_t a1);
// plna signatura: int sub_C5426( int a1, int a2);
extern int sub_C5426(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_C54DF( int result);
extern int16_t sub_C54DF(int16_t result);
// plna signatura: int16_t sub_C5512( int a1);
extern int16_t sub_C5512(int16_t a1);
// plna signatura: int16_t CountPlayerColonies_C5560( int a1);
extern int16_t CountPlayerColonies_C5560(int16_t a1);
// plna signatura: void sub_C56BB();
extern void sub_C56BB();
// plna signatura: void sub_C5800();
extern void sub_C5800();
// plna signatura: int sub_C58D1();
extern int sub_C58D1();
int sub_C5934(void);
// plna signatura: char WordArrayContains_C5A84( int a1, int a2, unsigned int a3);
extern char WordArrayContains_C5A84(int16_t a1, int a2, uint16_t a3);
// plna signatura: int WordArrayIndexOf_C5AA7( int a1, int a2, unsigned int a3);
extern int16_t WordArrayIndexOf_C5AA7(int16_t a1, int a2, uint16_t a3);
// plna signatura: char FormatString_C5AC8(char *a1, int a2, const char *a3, ...);  /* vlna 89: VARIADICKA */
extern char FormatString_C5AC8(char *a1, int a2, const char *a3, ...);
// plna signatura: void sub_C5B64( unsigned int a1);
extern void sub_C5B64();
// plna signatura: char SetFadeStep_C5B85( int result);
extern char SetFadeStep_C5B85(char result);
// plna signatura: int16_t SetFadeStart_C5B94( int result);
extern int16_t SetFadeStart_C5B94();
// plna signatura: int16_t GetFadeStart_C5BB0();
extern int16_t GetFadeStart_C5BB0();
// plna signatura: void FadeOut_C5BB9();
extern void FadeOut_C5BB9();
// plna signatura: void FadeIn_C5C44();
extern void FadeIn_C5C44();
// plna signatura: char sub_C5C7F( int result);
extern char sub_C5C7F(char result);
// plna signatura: char sub_C5C85();
extern char sub_C5C85();
// plna signatura: int FlicDrawCentered_C5CFF( int a1, int a2, int16_t *a3);
int FlicDrawCentered_C5CFF( int16_t a1, int16_t a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawPictureBottomCenter_C5D55(int a1, int a2, int16_t *a3);
extern int DrawPictureBottomCenter_C5D55(int16_t a1, int16_t a2, int16_t *a3);
// plna signatura: int sub_C5D75( int a1, int a2, int16_t *a3);
int sub_C5D75( int16_t a1, int16_t a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_C5D97(int a1, int a2);
extern int16_t sub_C5D97(int16_t a1, int16_t a2);
// plna signatura: int sub_C5DB5(int a1, int a2, int a3, int a4);
extern int sub_C5DB5();
// plna signatura: char sub_C5DE7( int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern char sub_C5DE7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a7);
// plna signatura: int sub_C5E2D(int a1, int a2, int a3, int a4);
extern int sub_C5E2D(int a1, int a2, int16_t a4);
// plna signatura: int PrintWrappedCenteredVEx_C5ED3(int a1, int a2, int a3, int a4, int a5, int a6);
extern int PrintWrappedCenteredVEx_C5ED3(int16_t a1, int16_t a2, int16_t a3, uint16_t a4, int a5, int16_t a6);
// plna signatura: int PrintWrappedCenteredV_C5F14(int a1, int a2, int a3, int a4, int a5);
extern int PrintWrappedCenteredV_C5F14(int16_t a1, int16_t a2, int16_t a3, uint16_t a4, int a5);
// plna signatura: int sub_C5F52();
extern int sub_C5F52();
// plna signatura: int PickRandomPlayerColony_C5F5C( int a1);
extern int16_t PickRandomPlayerColony_C5F5C(int16_t a1);
// plna signatura: int sub_C5FB0( int a1);
extern int16_t sub_C5FB0(int16_t a1);
// plna signatura: int PickRandomAlivePlayer_C5FF7();
extern int PickRandomAlivePlayer_C5FF7();
// plna signatura: char *sub_C603D( int a1);
char *sub_C603D( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_C6052( int a1, int a2, int a3);
extern char sub_C6052(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_C60E9( int a1, int a2, int a3);
extern char sub_C60E9(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char sub_C613B( int a1, int a2);
extern char sub_C613B(int16_t a1, int16_t a2);
// plna signatura: _BOOL1 sub_C622A( int a1, int a2);
extern _BOOL1 sub_C622A(int16_t a1, int16_t a2);
// plna signatura: int DrawFinaleBackground_C6313();
extern int DrawFinaleBackground_C6313();
// plna signatura: void *PrepareFinale_C63BB();
void *PrepareFinale_C63BB();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: uint8_t PlayAmoebaFinale_C64AB();
extern uint8_t PlayAmoebaFinale_C64AB();
// plna signatura: uint8_t PlayPlanetDestroyedFinale_C6513();
extern uint8_t PlayPlanetDestroyedFinale_C6513();
// plna signatura: uint8_t PlayDimensionalFinale_C657B();
extern uint8_t PlayDimensionalFinale_C657B();
// plna signatura: uint8_t PlayAntaranAttackFinale_C65E3();
extern uint8_t PlayAntaranAttackFinale_C65E3();
// plna signatura: uint8_t PlayOrionFinale_C6650();
extern uint8_t PlayOrionFinale_C6650();
// plna signatura: int16_t PlayWinFinale_C66BD();
extern int16_t PlayWinFinale_C66BD();
int PlayGenericWinFinale_C671B(void);
extern int PlayGenericWinFinale_C671B(void);
int PlayAntaranWinFinale_C673D(void);
extern int PlayAntaranWinFinale_C673D(void);
int PlayLoserFinale_C6762(void);
extern int PlayLoserFinale_C6762(void);
// plna signatura: int16_t sub_C6782();
extern int16_t sub_C6782();
// plna signatura: int sub_C683E();
extern int sub_C683E();
// plna signatura: unsigned int sub_C685B( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6);
unsigned int sub_C685B( int a1, int16_t a2, _WORD *a4, _BYTE *a5, uint16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C68C4();
extern void sub_C68C4();
// plna signatura: int sub_C69B6( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
extern int sub_C69B6(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6, int16_t a7, int a8, int8_t a9, int16_t a10);
// plna signatura: int sub_C6A26();
extern int sub_C6A26();
// plna signatura: unsigned int sub_C6A43( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, _BYTE *a9, int a10, int a11);
int16_t sub_C6A43( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t a6, int a7, int8_t a8, _BYTE *a9, uint16_t a10, uint16_t a11);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C6AA4( int a1);
extern void sub_C6AA4(int16_t a1);
// plna signatura: _DWORD *LoadFirePoints_C6AF9();
_DWORD *LoadFirePoints_C6AF9();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_C6B6B( int a1, int a2, int a3);
extern int sub_C6B6B(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_C6BD0( _WORD *a1, _WORD *a2, int a3, int a4, int a5, int a6, int a7, unsigned int a8, unsigned int a9, int a10);
int sub_C6BD0( _WORD *a1, _WORD *a2, int16_t a3, int16_t a4, int16_t a5, int16_t a7, uint8_t a8, uint8_t a9, int16_t a10);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C6CA4();
extern void sub_C6CA4();
// plna signatura: unsigned int sub_C6CAE(unsigned int result, int a2, int a3, int a4, int a5);
extern unsigned int sub_C6CAE(unsigned int result, int16_t a2, int a3, char a4, int8_t a5);
// plna signatura: int16_t sub_C6CF7();
extern int16_t sub_C6CF7();
// plna signatura: int16_t sub_C6D10( int a1);
extern int16_t sub_C6D10(int16_t a1);
// plna signatura: _BYTE *sub_C6DFB( int a1);
_BYTE *sub_C6DFB( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t PushInputContext_C6E7E();
extern int16_t PushInputContext_C6E7E();
// plna signatura: char sub_C6EBF( int a1, int a2);
extern char sub_C6EBF(int16_t a1, int16_t a2);
// plna signatura: void sub_C6F26();
extern void sub_C6F26();
// plna signatura: int sub_C6F51( int a1, int a2);
extern int sub_C6F51(int16_t a1, int16_t a2);
// plna signatura: int sub_C6FB8( int a1);
extern int sub_C6FB8(int16_t a1);
// plna signatura: int sub_C6FF3( int a1, int a2, int a3, int a4);
extern int sub_C6FF3(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: void OpenStarPopup_C702E( int a1, int16_t *a2);
void OpenStarPopup_C702E( int16_t a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void PopInputContext_C7283(int a1, int a2);
extern void PopInputContext_C7283();
// plna signatura: int sub_C7318( int a1, int a2, int a3, int a4, int a5);
extern int sub_C7318(int16_t a1, int16_t a2, int a3, int a4, int a5);
// plna signatura: char sub_C754A();
extern char sub_C754A();
// plna signatura: int16_t sub_C760E(int64_t a1, int a2);
extern int sub_C760E(int16_t a1, int16_t a2, char *a3);   /* wave 182 */
// plna signatura: void DrawHireLeaderDialog_C76FA();
extern void DrawHireLeaderDialog_C76FA();
// plna signatura: void sub_C7965();
extern void sub_C7965();
// plna signatura: void sub_C79F0();
extern void sub_C79F0();
// plna signatura: int sub_C7A84(int16_t *a1);
int sub_C7A84(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_C7AB8( int a1, int a2, int a3);
extern char sub_C7AB8(int16_t a1, int16_t a2, int a3);
// plna signatura: char HireLeaderDialog_C7ADA(int a1);
extern char HireLeaderDialog_C7ADA(int16_t a1);
// plna signatura: void sub_C7F2F();
extern unsigned int sub_C7F2F();   /* wave 171 */
// plna signatura: void sub_C7F37();
extern void sub_C7F37();
// plna signatura: int (**RedrawStoredScreen_C7F84())(void);
extern int (**RedrawStoredScreen_C7F84())(void);
// plna signatura: void sub_C8020();
extern void sub_C8020();
// plna signatura: void sub_C81C5();
extern void sub_C81C5();
// plna signatura: void sub_C8209( int a1, int a2);
extern void sub_C8209(int16_t a1, int16_t a2);
// plna signatura: _DWORD *sub_C830E(int a1, int a2);
_DWORD *sub_C830E(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_C836E();
extern unsigned int sub_C836E();
// plna signatura: void DrawScoutsArrive_C83C5();
extern void DrawScoutsArrive_C83C5();
// plna signatura: int sub_C8508(int16_t *a1, int16_t *a2);
int sub_C8508(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void ShowScoutsArrive_C8556( int a1, int a2);
extern void ShowScoutsArrive_C8556(int16_t a1, int8_t a2);
// plna signatura: _DWORD *sub_C8771(int a1, int a2);
_DWORD *sub_C8771(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C87C1();
extern unsigned int sub_C87C1();   /* wave 171 */
// plna signatura: void DrawStarSystemPopup_C87DE();
extern void DrawStarSystemPopup_C87DE();
// plna signatura: int TryBuildArtificialPlanet_C8981(int16_t *a1, int16_t *a2, _WORD *a3);
int TryBuildArtificialPlanet_C8981(int16_t *a1, int16_t *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int HandleStarSystemPopupClick_C8BE0(int16_t *a1, int16_t *a2, _WORD *a3);
int HandleStarSystemPopupClick_C8BE0(int16_t *a1, int16_t *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_C8D3C(int16_t a1);   /* wave 184: returns StarSystemPopup_C8DB8's eax */
int16_t sub_C8D49(int16_t a1);   /* wave 184: StarSystemPopup_C8DB8(ax, 0) */
// plna signatura: int sub_C8D56( int a1);
extern int sub_C8D56(int16_t a1);
// plna signatura: int StarSystemPopup_C8DB8( int a1, int a2);
extern int16_t StarSystemPopup_C8DB8(int a1, char a2);
// plna signatura: void sub_C8F1C();
extern void sub_C8F1C();
// plna signatura: void sub_C8F6B();
extern void sub_C8F6B();
void sub_C8F9A(void);   /* wave 184 */
// plna signatura: void DrawSelectPlanetTarget_C8FC7();
extern void DrawSelectPlanetTarget_C8FC7();
// plna signatura: int16_t CheckPlanetAttackable_C9058(int16_t *a1, int16_t *a2, _WORD *a3);
int16_t CheckPlanetAttackable_C9058(int16_t *a1, int16_t *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void SelectPlanetTarget_C91B8( int a1, int a2);
extern void SelectPlanetTarget_C91B8(int16_t a1, int16_t a2);
// plna signatura: _DWORD *sub_C92C0();
_DWORD *sub_C92C0();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_C9303();
extern void sub_C9303();
// plna signatura: unsigned int sub_C9335();
extern unsigned int sub_C9335();
// plna signatura: void DrawSelectFleetTarget_C9342();
extern void DrawSelectFleetTarget_C9342();
// plna signatura: int CheckFleetAttackable_C93B5(int16_t *a1, int16_t *a2, _WORD *a3);
int CheckFleetAttackable_C93B5(int16_t *a1, int16_t *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int SelectFleetTarget_C9676( int a1, int a2);
extern int16_t SelectFleetTarget_C9676(int16_t a1, int16_t a2);
// plna signatura: int ShowCombatInSystem_C97DB(int a1, int a2, int a3, int a4);
extern int ShowCombatInSystem_C97DB(int16_t a1, int16_t a2, int a3, int16_t a4);
// plna signatura: _DWORD *LoadSliderPopupGraphics_C99DB();
_DWORD *LoadSliderPopupGraphics_C99DB();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_C9A6C();
extern int sub_C9A6C();
// plna signatura: int64_t AddSliderPopupFields_C9AA4( int a1, int a2, int a3);
extern int64_t AddSliderPopupFields_C9AA4(int16_t a1, int16_t a2, int a3);
// plna signatura: void DrawSliderPopup_C9C3D(int a1, int a2, int a3, int a4);
extern void DrawSliderPopup_C9C3D();
// plna signatura: int16_t SliderPopup_C9EB0( int a1, int a2, int a3, int a4, int16_t *a5, int a6);
int16_t SliderPopup_C9EB0( int16_t a1, int16_t a2, int a3, int16_t a4, int16_t *a5, int16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
char FormatColonyBonuses_C9FC4(int16_t a1);
void FormatColonyInfo_CA16D(int16_t planetId, char *text);
// plna signatura: int sub_CA63E( int a1);
extern int16_t sub_CA63E(int16_t a1);
int sub_CA6A6(type_ground_army *a1, type_ground_army *a2, int *a3, int16_t a4, int16_t a5, uint8_t a6);   /* returns the dialog answer */
// plna signatura: int sub_CA6FB(int16_t *a1, _BYTE *a2, _BYTE *a3, int a4, int a5, int a6, int a7);
int sub_CA6FB(int16_t *a1, _BYTE *a2, _BYTE *a3, int a4, int16_t a5, int16_t a6, int8_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_CA78F(_BYTE *a1, _BYTE *a2, int a3, int16_t a4, int16_t a5, uint8_t a6);
// plna signatura: int16_t sub_CA7CF(int a1, int a2, _BYTE *a3, _BYTE *a4, int a5, int a6, int a7, int a8);
int16_t sub_CA7CF(int a1, int a2, _BYTE *a3, _BYTE *a4, int a5, int16_t a6, int16_t a7, uint8_t a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_CA85C(type_bombardment *bombing, _WORD *a2, int16_t *a3, int16_t *a4);
int sub_CAB21(type_bombardment *bombing, type_ground_army *a2, type_ground_army *a3, int *a4, int16_t a5, int16_t a6, uint8_t a7);   /* returns the dialog answer */
// plna signatura: char sub_CAB7F( int a1);
extern char sub_CAB7F(int16_t a1);
// plna signatura: char LoadOrbitalAttackGraphics_CAC18();
extern char LoadOrbitalAttackGraphics_CAC18();
// plna signatura: void sub_CADA0( int a1, _WORD *a2);
void sub_CADA0( int16_t a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_CADC8( int a1, _WORD *a2);
void sub_CADC8( int16_t a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawOrbitalAttackScreen_CB23C();
extern void DrawOrbitalAttackScreen_CB23C();
// plna signatura: int SetBombardHelp_CB88C(int16_t *a1, int a2, _WORD *a3, _WORD *a4);
int SetBombardHelp_CB88C(int16_t *a1, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int OrbitalAttackScreen_CBAD0(int16_t a2, int *a4);   /* wave 184: returns the dialog answer */
// plna signatura: _DWORD *sub_CBEBB();
_DWORD *sub_CBEBB();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AddTaxRateButtons_CBFB5();
extern int AddTaxRateButtons_CBFB5();
// plna signatura: void *DrawTaxRatePopup_CC152();
void *DrawTaxRatePopup_CC152();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_CC198(int result, _WORD *a2, int a3);
int sub_CC198(int result, _WORD *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void TaxRatePopup_CC20B(int a1, int a2, int *a3, int a4);
void TaxRatePopup_CC20B(int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_CC359();
extern int sub_CC359();
// plna signatura: int16_t sub_CC3DB();
extern int16_t sub_CC3DB();
// plna signatura: int DrawChooseMonsterAttackStar_CC491( int a1);
extern int DrawChooseMonsterAttackStar_CC491();
// plna signatura: int ValidateMonsterAttackStar_CC64B(int16_t *a1, int16_t *a2, _WORD *a3, int a4);
int ValidateMonsterAttackStar_CC64B(int16_t *a1, int16_t *a2, _WORD *a3, uint16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ChooseMonsterAttackStar_CC735( int a1, int a2, int *a3, int a4);
int16_t ChooseMonsterAttackStar_CC735( int16_t a1, int16_t a2, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawNewGameScreen_CC81C();
extern int DrawNewGameScreen_CC81C();
// plna signatura: int NewGameScreen_CCA1C();
extern int NewGameScreen_CCA1C();
// plna signatura: void sub_CCC3D(int a1);
extern void sub_CCC3D();
// plna signatura: char sub_CCD3C(int a1);
extern char sub_CCD3C();
// plna signatura: void sub_CCE2E();
extern void sub_CCE2E();
// plna signatura: int sub_CD435(int16_t *a1);   /* vlna 78: vraci ecx (v5) */
extern int sub_CD435();
// plna signatura: _DWORD *sub_CD8E5();
_DWORD *sub_CD8E5();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *ConfirmAnnihilateConquered_CD969();
void *ConfirmAnnihilateConquered_CD969();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_CDAED(int a1, int a2);
extern int sub_CDAED(int a1, int16_t a2);
// plna signatura: int SetColonyScreenHelp_CDB01();
extern int SetColonyScreenHelp_CDB01();
int sub_CDB18(void);
extern int sub_CDB18(void);
int sub_CDB2A(void);
extern int sub_CDB2A(void);
int sub_CDB3C(void);
extern int sub_CDB3C(void);
int sub_CDB4E(void);
extern int sub_CDB4E(void);
int sub_CDB60(void);
extern int sub_CDB60(void);
// plna signatura: int sub_CDB72( unsigned int a1);
extern int sub_CDB72();
int sub_CDBC4(void);
extern int sub_CDBC4(void);
int sub_CDBD9(void);
extern int sub_CDBD9(void);
int sub_CDBEE(void);
extern int sub_CDBEE(void);
int sub_CDC03(void);
extern int sub_CDC03(void);
int sub_CDC18(void);
extern int sub_CDC18(void);
int sub_CDC2D(void);
extern int sub_CDC2D(void);
// plna signatura: int sub_CDC57(int16_t *a1);
int sub_CDC57(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_CDC74(int16_t *a1);
int sub_CDC74(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_CDCAF(int16_t *a1);
char sub_CDCAF(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_CDDF7(int16_t *a1);
int16_t sub_CDDF7(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_CDE51( int a1, int a2, int a3, int a4, int a5, int a6, int16_t *a7, int a8, int a9);
unsigned int sub_CDE51( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6, int16_t *a7, int16_t a8, int16_t a9);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_CDED3(int16_t *a1, int16_t *a2);
int16_t sub_CDED3(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetEString_CDF5C( int a1);
extern int GetEString_CDF5C(int16_t a1);
// plna signatura: int LoadEStrings_CDF65(int a1, int a2, char *a3);
int LoadEStrings_CDF65(char *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int InitEStringTables_CE0E5();
extern int InitEStringTables_CE0E5();
// plna signatura: int sub_CEC99(int a1, int a2, _WORD *a3);
int sub_CEC99(int a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_CED16(type_ground_army *a1, _WORD *a2);
void PrintGroundCombatBonuses_CED9B(type_ground_army *a1, _WORD *a2);
int64_t sub_CEE50(int16_t a1, type_ground_army *a3);
// plna signatura: unsigned int sub_CF0AC();
extern unsigned int sub_CF0AC();
// plna signatura: void *DrawGroundCombatInfo_CF0D9();
void *DrawGroundCombatInfo_CF0D9();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_CF1E0(int a1, int a2, int16_t *a3);
int sub_CF1E0(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_BOOL1 sub_CF26E(int16_t a1, int16_t *a2, int16_t a3, type_colony *colony);
// plna signatura: char sub_CF34C(int a1, int16_t *a2, int a3, int a4);
char sub_CF34C(int16_t *a2, int16_t a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *GetBuildItemNameAI_CF398( int a1);
char *GetBuildItemNameAI_CF398( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_CF3BD( int a1);
extern int sub_CF3BD(int16_t a1);
// plna signatura: int sub_CF40D( int a1);
extern int sub_CF40D(int16_t a1);
// plna signatura: void sub_CFAE5(int a1);
extern int16_t sub_CFAE5();   /* wave 182 */
// plna signatura: int sub_CFCB6(int a1, int a2, int a3, int16_t *a4);
int sub_CFCB6(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void BuildCanBuildTable_CFEAB(char *a1, int a2);
void BuildCanBuildTable_CFEAB(type_colony *a1, int a2);
int16_t sub_CFEDC(type_colony *colony);
// plna signatura: char sub_CFF02(char *a1);
char sub_CFF02(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D0036(char *a1, int a2);
int16_t sub_D0036(char *a1, uint16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D0B08(char *a1);
void sub_D0B08(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D0C7F(uint8_t *a1, uint8_t *a2);
int sub_D0C7F(uint8_t *a1, uint8_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_D0CF2(uint8_t *waiting, int pos, int *count, int16_t item);
// plna signatura: void sub_D0D2F(int16_t *a1);
void sub_D0D2F(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D1006( int a1);
extern int16_t sub_D1006(int16_t a1);
int sub_D108B(int playerId, type_ship_design *from, type_ship_design *to);
void sub_D10EE(int16_t playerId);
// plna signatura: void sub_D2754(int a1);
void sub_D2754(type_colony *a1);
// plna signatura: void sub_D2783(char *a1, int a2);
void sub_D2783(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D27A7(int a1, _BYTE *a2);
uint16_t sub_D27A7(type_planet *a1, type_player *a2);
// plna signatura: int16_t sub_D2A08(uint8_t *a1);
int16_t sub_D2A08(type_colony *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_D2AA9( int a1, int a2, int a3);
extern char sub_D2AA9(int16_t a1, int16_t a2, int a3);
// plna signatura: void sub_D2AEA(char *a1, int a2);
uint16_t sub_D2AEA(type_colony *a1, type_player *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D2CAE(int a1, int a2);
int16_t sub_D2CAE(type_colony *a1, type_player *a2);
// plna signatura: void sub_D302E();
extern void sub_D302E();
// plna signatura: void sub_D3125();
extern void sub_D3125();
// plna signatura: int sub_D3318(int16_t *a1, int16_t *a2);
int sub_D3318(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_D33D1(type_ship *a1, int a2);   /* wave 184: returns ebx, a2 = caller's edx */
// plna signatura: int sub_D356F(int a1, int a2);
extern int sub_D356F();
// plna signatura: int16_t sub_D3576( int a1, int a2, int a3, _WORD *a4, int a5);
int16_t sub_D3576( int16_t a1, int16_t a2, int16_t a3, _WORD *a4, int8_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_D383F( int a1, int a2, _WORD *a3);
int16_t sub_D383F( int16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_D3A68( int a1, int a2, int a3);
char *sub_D3A68( int16_t a1, uint8_t *a2, uint8_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D3BA0();
extern void sub_D3BA0();
// plna signatura: void sub_D3D34(int a1, int a2);
extern void sub_D3D34();
// plna signatura: _DWORD *sub_D574D(int a1, int a2);
_DWORD *sub_D574D(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int CompareColoniesByBlockade_D5761(uint8_t *a1, uint8_t *a2);
int CompareColoniesByBlockade_D5761(uint8_t *a1, uint8_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D5795();
extern int sub_D5795();
// plna signatura: void sub_D589B();
extern void sub_D589B();
// plna signatura: int16_t sub_D58D4( int a1);
extern int16_t sub_D58D4(char a1);
// plna signatura: void sub_D5CEE();
extern void sub_D5CEE();
// plna signatura: _WORD *sub_D5D99(int a1);
_WORD *sub_D5D99(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D5E19();
extern void sub_D5E19();
// plna signatura: void sub_D5FA9();
extern int sub_D5FA9(const void *a, const void *b);
// plna signatura: void sub_D5FE1(uint8_t *a1);
void sub_D5FE1(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D6125(char *a1, int a2);
int sub_D6125(type_colony *a1, uint32_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D614D(int a1, int a2);
int sub_D614D(uint32_t *a1, uint32_t *a2);
// plna signatura: void sub_D61E7(uint8_t *a1);
void sub_D61E7(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D6315(int a1, int a2);
int sub_D6315(uint32_t *a1, uint32_t *a2);
// plna signatura: int sub_D63A6(int a1, int a2);
int sub_D63A6(uint32_t *a1, uint32_t *a2);
// plna signatura: void sub_D648A(uint8_t *a1);
void sub_D648A(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D652C(uint8_t *a1);
void sub_D652C(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D664B(uint8_t *a1);
void sub_D664B(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D6682(uint8_t *a1);
void sub_D6682(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D66B3(int a1);
extern void sub_D66B3(void);
// plna signatura: int sub_D682A(uint8_t *a1, _DWORD *a2);
int16_t sub_D682A(uint8_t *a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_D68CB(_DWORD *a1, _DWORD *a2);
int sub_D68CB(_DWORD *a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D6A00(uint8_t *a1);
void sub_D6A00(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D6AD4();
extern void sub_D6AD4();
// plna signatura: void sub_D6D80(int a1);
extern void sub_D6D80(void);
// plna signatura: void sub_D6E1D(int16_t *a1);
void sub_D6E1D(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_D6ED4( int a1, int a2, int16_t *a3);
void sub_D6ED4( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_D6F67(int a1, int16_t *a2);
void sub_D6F67(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_D6FDA(int a1, int a2);
void sub_D6FDA(int a1, int a2);
// plna signatura: char sub_D7078(int a1, int a2);
extern char sub_D7078();
// plna signatura: void sub_D7171(int a1, int a2);
extern void sub_D7171();
// plna signatura: void sub_D73D4(int a1);
extern void sub_D73D4();
// plna signatura: void sub_D7439();
extern void sub_D7439();
// plna signatura: _BOOL1 sub_D7669( int a1, int a2);
extern _BOOL1 sub_D7669(int16_t a1, int16_t a2);
// plna signatura: int sub_D7F34(int a1, unsigned int a2, int a3);
extern int16_t sub_D7F34();
// plna signatura: void sub_D8D11();
extern int sub_D8D11(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: char sub_D8DE1(int a1, int a2);
extern char sub_D8DE1();
// plna signatura: int sub_D8E52(int a1, int a2, int a3);
extern int sub_D8E52(int a1, int8_t a2, int16_t a3);
int16_t FindColonyTarget_D8C79(int16_t playerId);
void DefendStars_D9F85(void);
void SpreadFleets_DA485(void);
void SendScouts_DAFD4(void);
int RateTarget_D8ED2(int16_t colonyId, const int16_t *ships, int16_t turns, uint8_t *mission, uint8_t *hopeless,
                     type_ai_target *target, int minPopulation);
void StartPlannedWar_DB257(void);
void FindHomeFleetTarget_DBC5C(int16_t playerId, int16_t enemy, int16_t minScore, type_ai_target *target);
void FindThreatenedStar_DBCC8(int playerId, int enemy, int *star, type_ai_target *target);
void SendTransports_DA99C(void);
void CloseStars_DB3E5(int playerId);
void sub_DB47E(int playerId);
// plna signatura: void sub_DB659();
extern int sub_DB659(const void *pa, const void *pb);
int sub_DB6D2(int a1, int a2);
// plna signatura: void sub_DB8D8();
extern void sub_DB8D8();
// plna signatura: void sub_DBB29(int16_t *a1);
void sub_DBB29(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_DBDB8(int a1, int8_t a2);   /* wave 184: count */
// plna signatura: int sub_DBE84( int a1);
void sub_DBE84(int16_t a1);
// plna signatura: char sub_DC288(uint8_t *a1);
char sub_DC288(type_player *a1);
// plna signatura: int sub_DC2F3(int a1);
extern int8_t sub_DC2F3();
// plna signatura: int sub_DC323(int a1);
extern int sub_DC323();
// plna signatura: int sub_DC34F(int a1);
extern int8_t sub_DC34F();
// plna signatura: int sub_DC37B(int a1);
extern int8_t sub_DC37B();
// plna signatura: int sub_DC3AA(_BYTE *a1);
int8_t sub_DC3AA(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_DC3E3(int a1);
extern int8_t sub_DC3E3();
// plna signatura: int sub_DC416(int a1);
extern int sub_DC416();
// plna signatura: int sub_DC449(int a1);
extern int sub_DC449();
// plna signatura: int sub_DC47C(int a1);
void sub_DC47C(type_ai_player_tech *a1);
// plna signatura: void sub_DCA69();
extern void sub_DCA69();
// plna signatura: int sub_DCAEE( int a1);
extern int16_t sub_DCAEE(int16_t a1);
// plna signatura: int sub_DCB47(int a1, int a2);
extern int16_t sub_DCB47(int16_t a1, int8_t a2);
// plna signatura: void sub_DCBB0();
extern void sub_DCBB0();
// plna signatura: char sub_DCC31(int a1, int a2);
extern char sub_DCC31(int a1, int16_t a2);
char sub_DCC83(int a1, int16_t a2);
// plna signatura: int sub_DCCCC(char *a1);
int sub_DCCCC(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DestroyColony_DCDAC(char *a1, int a2);
void DestroyColony_DCDAC(type_colony *a1, int a2);
int BombColony_DCEBD(type_colony *colony, type_bombardment *bombing, int bombs);
void DropSpores_DD13E(type_colony *colony, type_bombardment *bombing);
void BombardColony_DD2F2(type_bombardment *bombing);
// plna signatura: int sub_DD351( int a1, char *a2);
int sub_DD351( uint8_t a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_DD3B8(char *a1);
int sub_DD3B8(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_DD42A(char *a1);
void sub_DD42A(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
char *FormatSignedFraction_DDA36(int a1, int a2);
void AddMissileFields_45EA7(void);
extern void BuildCombatMap_46CC8();   /* K&R: the generated 1.50 code passes a second argument */
void SetCombatMouseList_46F42(void);
void MarkReachableCells_4752F(int16_t unitIndex, int16_t range, bool checkMovement);
bool ColonyHasDefense_478A3(int16_t colonyId);
int CompareShipSize_478FC(const int16_t *ship1, const int16_t *ship2);
int16_t RunCombat_47939(int16_t *attackers, int numAttackers, int16_t *defenders, int numDefenders, int16_t star, int16_t colonyId, int flag);
char *SetColonyTexts_DD4FD(char *text);
int GetColonyLeader_DD9F2(const type_colony *colony);
/* what a colony produces */
extern int GetGravityFactor_DDF2C();   /* K&R: the generated 1.50 code passes a third argument */
int16_t GetColonistOutput_DDFD3(const type_colony *colony, const uint32_t *colonist, int16_t job);
int16_t GetFoodPerFarmer_DE03E(const type_colony *colony, int16_t player, type_production *production);
int16_t GetRaceFood_DE0C6(const type_colony *colony, int16_t player, int16_t race, type_production *production);
int16_t GetUnitOutput_DE22C(const type_colony *colony, const uint32_t *colonist, int16_t job, type_production *production);
int16_t CalcProduction_DE280(const type_colony *colony, int16_t job, type_production *production);
void CalcFood_DE664(type_colony *colony, char *text);
void ShowFood_DEB1D(int16_t colonyId);
int16_t GetIndustryPerWorker_DEC95(const type_colony *colony, int player, type_production *production);
int16_t GetRaceIndustry_DED47(const type_colony *colony, int16_t player, int16_t race, type_production *production);
void CalcIndustry_DEE1B(type_colony *colony, char *text);
void ShowIndustry_DF518(int16_t colonyId);
void CalcIndustryConsumption_DF546(type_colony *colony);
void ReplicateFood_DF66F(type_colony *colony);
int16_t GetResearchPerScientist_DFDC6(const type_colony *colony, int player, type_production *production);
int16_t GetRaceResearch_DFE77(const type_colony *colony, int16_t player, int16_t race, type_production *production);
void CalcResearch_DFF74(type_colony *colony, char *text);
void ShowResearch_E03C3(int16_t colonyId);
// plna signatura: int sub_DDAD4(int a1);
extern int sub_DDAD4();
// plna signatura: void sub_DDB25(char *a1, char *a2);
void sub_DDB25(char *a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_DDEFB( int a1);
extern int16_t sub_DDEFB(int16_t a1);
// plna signatura: void sub_DEB4B(uint8_t *a1);
void sub_DEB4B(uint8_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int IsColonyBlockaded_DF8C1(int a1);
int IsColonyBlockaded_DF8C1(type_colony *a1);
// plna signatura: void sub_DF8F0( int a1, char *a2, int a3);
void sub_DF8F0( int16_t a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_E03F1(char *a1, char *a2);
void sub_E03F1(char *a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_E08C8( int a1);
extern void sub_E08C8(int16_t a1);
// plna signatura: int sub_E08F6(char *a1);
int sub_E08F6(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_E094F(int a1);
extern void sub_E094F();
// plna signatura: int sub_E0A14(int a1);
extern int16_t sub_E0A14(int16_t a1);
// plna signatura: int sub_E0A18(int a1, int a2, unsigned int a3);
extern int16_t sub_E0A18(int a1, int a2, uint8_t a3);
// plna signatura: int sub_E0A49(int a1, unsigned int a2);
extern int sub_E0A49();
// plna signatura: int sub_E0A93(int a1, unsigned int a2, int a3);
extern int16_t sub_E0A93(int a1, unsigned int a2, int16_t a3);
// plna signatura: int sub_E0B4F(int16_t *a1, int a2);   /* vlna 91: vraci ECX */
extern int sub_E0B4F();
// plna signatura: int sub_E0C1D(char *a1, int a2);
int sub_E0C1D(char *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_E0C6E(int a1, int a2);
extern int sub_E0C6E();
// plna signatura: int8_t sub_E0C9B(int a1, int a2);
extern int8_t sub_E0C9B(int a1, int a2);
// plna signatura: int sub_E0D98(unsigned int a1, int a2);
extern int16_t sub_E0D98(unsigned int a1, int16_t a2);
// plna signatura: int GetBuildItemCost_E0DD6(char *a1, int a2);
int GetBuildItemCost_E0DD6(type_colony *a1, int16_t a2);
// plna signatura: int GetCurrentBuildCost_E0F95(int a1);
int GetCurrentBuildCost_E0F95(type_colony *a1);
// plna signatura: int CanCompleteBuildItem_E0FA4(int a1);
int16_t CanCompleteBuildItem_E0FA4(type_colony *a1);
// plna signatura: void CalcBuyCost_E1002(char *a1, unsigned int a2, int a3);
int CalcBuyCost_E1002(char *a1, unsigned int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty); wave 182: returns ebx */
// plna signatura: int GetColonyBuyCost_E1085(int a1);
int GetColonyBuyCost_E1085(type_colony *a1);
// plna signatura: int BuyColonyProduction_E109D( int a1);
extern int BuyColonyProduction_E109D(int16_t a1);
// plna signatura: _BOOL1 sub_E10EA( int a1);
extern _BOOL1 sub_E10EA(int16_t a1);
// plna signatura: char sub_E112B(int a1);
extern char sub_E112B();
// plna signatura: void sub_E116F(int a1);
extern void sub_E116F();
// plna signatura: void CanColonyBuild_E11BC(char *a1, int a2);
int8_t CanColonyBuild_E11BC(type_colony *a1, int16_t a2);
// plna signatura: void sub_E1839(char *a1);
void sub_E1839(type_colony *a1);
// plna signatura: int UpdateColonyClimate_E1CED(char *a1);
int UpdateColonyClimate_E1CED(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void RecalculateColony_E1D59(char *a1);
void RecalculateColony_E1D59(type_colony *a1);
// plna signatura: char UpdateColonyMainOutput_E1E1F(int a1);
char UpdateColonyMainOutput_E1E1F(type_colony *a1);
// plna signatura: void RecalculateColonyFull_E1E84(char *a1, int a2);
void RecalculateColonyFull_E1E84(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetResearchFieldCost_E1E96(int a1, int a2);
extern int GetResearchFieldCost_E1E96(int a1, int16_t a2);
// plna signatura: int sub_E1EC6(int a1, int a2, int a3);
extern int sub_E1EC6();
// plna signatura: int sub_E1EF4(int a1);
int sub_E1EF4(type_player *a1);
// plna signatura: int sub_E1F24(int a1);
int16_t sub_E1F24(type_player *a1);
// plna signatura: _BOOL1 IsLeaderBlockedByEvent_E1F9E(int a1);
extern _BOOL1 IsLeaderBlockedByEvent_E1F9E();
// plna signatura: int CalcTribute_E1FC7(int a1, int a2);
extern int CalcTribute_E1FC7();
// plna signatura: void CalcPlayerExpenses_E2000(int a1, int a2);
extern void CalcPlayerExpenses_E2000();
// plna signatura: void sub_E2644(int a1);
extern void sub_E2644();
// plna signatura: void sub_E2671(int a1);
extern void sub_E2671();
// plna signatura: _BOOL1 sub_E26E0(int a1, int a2);
extern _BOOL1 sub_E26E0();
// plna signatura: void RecalcPlayerTotals_E2710(int a1);
void RecalcPlayerTotals_E2710(type_player *a1);
// plna signatura: void UpdateColony_E2A70( int a1, int a2);
extern void UpdateColony_E2A70(int16_t a1);
// plna signatura: void RecalcPlayerColoniesAtStar_E2AB1( int a1, int a2, int a3);
extern void RecalcPlayerColoniesAtStar_E2AB1(int16_t a1, int16_t a2);
// plna signatura: _BYTE *RecalculateAllColonies_E2B31(int a1, int a2);
_BYTE *RecalculateAllColonies_E2B31(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void RecalcPlayerColonies_E2D09( int a1, int a2);
extern void RecalcPlayerColonies_E2D09(int16_t a1);
// plna signatura: int UpdatePlayerColonies_E2D72(int a1, int a2);
extern int UpdatePlayerColonies_E2D72(int a1);
// plna signatura: void sub_E2DCA(char *a1);
void sub_E2DCA(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_E3456(char *a1);
void sub_E3456(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_E3616(char *result);
char *sub_E3616(char *result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_E36B7(char *a1);
_BOOL1 sub_E36B7(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_E36DF(char *a1, int a2);
void sub_E36DF(char *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_E3E9A(int a1);
extern void sub_E3E9A();
// plna signatura: void sub_E3F6E(char *a1, int a2);
void sub_E3F6E(char *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_E3FDC(int a1);
extern unsigned int sub_E3FDC();
// plna signatura: int sub_E401D(int a1, int a2, int a3);
extern int sub_E401D();
// plna signatura: unsigned int sub_E408F(int a1, int a2);
extern unsigned int sub_E408F();
// plna signatura: char IsTechAvailable_E412B(int a1, unsigned int a2);
char IsTechAvailable_E412B(type_player *a1, unsigned int a2);
// plna signatura: char sub_E41DB(unsigned int a1);
extern char sub_E41DB();
// plna signatura: char GivePlayerTech_E4204(int a1, unsigned int a2, int a3);
char GivePlayerTech_E4204(type_player *a1, int16_t a2);
// plna signatura: void sub_E4410(int a1, unsigned int a2, int a3, int a4);
extern void sub_E4410(int a1, unsigned int a2, int8_t a3);
// plna signatura: void sub_E44E0(int a1, int a2);
void sub_E44E0(type_player *a1, int16_t a2);
// plna signatura: void sub_E4535(int a1);
extern void sub_E4535();
// plna signatura: void sub_E45FF(int a1);
extern void sub_E45FF();
// plna signatura: int sub_E481F(char *a1, int a2, int a3);
int sub_E481F(type_colony *a1, int8_t a2);
// plna signatura: int sub_E493A( int a1, int a2, int a3, int a4);
extern int sub_E493A(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: char CanGiveStarSystem_E4A09(int a1, int a2, int a3);
extern char CanGiveStarSystem_E4A09();
// plna signatura: void sub_E4AB3( int a1, int a2, int a3);
extern void sub_E4AB3(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_E4B5F( int a1, int a2);
extern void sub_E4B5F();
// plna signatura: _BOOL1 IsIndependentOf_E4CD2(int a1, int a2);
extern _BOOL1 IsIndependentOf_E4CD2();
// plna signatura: void SubmitToPlayer_E4D06( int a1, int a2);
extern void SubmitToPlayer_E4D06(int16_t a1, int16_t a2);
// plna signatura: void sub_E4DC9();
extern void sub_E4DC9();
// plna signatura: int sub_E4E54();
extern int sub_E4E54();
// plna signatura: char sub_E4EB3();
extern char sub_E4EB3();
// plna signatura: void sub_E4F49(int16_t *a1);
void sub_E4F49(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int CountAlivePlayers_E502A();
extern int16_t CountAlivePlayers_E502A();
// plna signatura: int CountAliveHumans_E505E();
extern int CountAliveHumans_E505E();
// plna signatura: void UpdateStarBlockades_E5097();
extern void UpdateStarBlockades_E5097();
// plna signatura: _BOOL1 sub_E5275(_BYTE *a1);
_BOOL1 sub_E5275(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void UpdateStarSummary_E5296(_BYTE *a1);
void UpdateStarSummary_E5296(type_star *a1);
// plna signatura: int sub_E53CD(int a1);
int sub_E53CD(type_colony *a1);
// plna signatura: void UpdateAllStarSummaries_E5408();
extern void UpdateAllStarSummaries_E5408();
void GetPlanetYield_E5430(const type_player *player, const type_planet *planet, type_planet_yield *yield);
// plna signatura: void sub_E55BE(char *a1, int16_t *a2);
void sub_E55BE(type_colony *a1);
// plna signatura: void sub_E57D0(int a1);
extern void sub_E57D0();
// plna signatura: char sub_E57F4(int a1);
extern char sub_E57F4();
// plna signatura: void sub_E5832(int a1, int a2, int a3, int16_t *a4);
void sub_E5832(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_E5AE7(_BYTE *a1);
int16_t sub_E5AE7(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_E5B17( int a1);
extern int16_t sub_E5B17(int16_t a1);
int16_t GetPopulationAtStar_E5B69(int16_t a1, int16_t a2);
// plna signatura: int sub_E5BD8(int a1, int a2);
extern int sub_E5BD8();
int16_t sub_E5BE3(int16_t a1, int16_t a2, int16_t a3);   /* wave 184: rewritten from asm */
// plna signatura: int sub_E5CD4( int a1, int a2, int a3);
extern int16_t sub_E5CD4(int16_t a1, int16_t a2, int a3);
// plna signatura: int GetCombatantName_E5DE8(int a1);
extern int GetCombatantName_E5DE8();
// plna signatura: int sub_E5E09(int a1);
int sub_E5E09(int a1);
// plna signatura: void sub_E5EB3( int a1, int a2, int a3);
extern void sub_E5EB3(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: void sub_E6071( int a1, int a2);
extern void sub_E6071(int16_t a1, int16_t a2);
int sub_E607F(int16_t a1, int16_t a2);
extern int sub_E607F(int16_t a1, int16_t a2);
// plna signatura: int sub_E608B(int a1);
int16_t sub_E608B(type_star *a1);
// plna signatura: int sub_E60C8(int a1, int a2);
int sub_E60C8(type_star *a1, int16_t a2);
// plna signatura: int sub_E6132(int a1);
int16_t sub_E6132(type_star *a1);
// plna signatura: char sub_E6170();
void sub_E6170();
// plna signatura: int sub_E64F4();
extern int sub_E64F4();
// plna signatura: void sub_E65F8( int a1);
extern void sub_E65F8(int16_t a1);
// plna signatura: void UpdateAIPlayers_E67F6();
extern void UpdateAIPlayers_E67F6();
// plna signatura: unsigned int sub_E6828(char *a1);
unsigned int sub_E6828(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *sub_E6903(void *result);
void *sub_E6903(void *result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_E691A(void **message, int16_t star);
void sub_E6979(void **message, int16_t star);
// plna signatura: int sub_E69DE(int result);
extern int sub_E69DE();
// plna signatura: int sub_E69F7(int result);
extern int16_t sub_E69F7();
void CollectCombatShips_E6A0C(int16_t *list, int16_t star, int16_t attacker, int16_t *firstAttacker, int16_t *attackers, int16_t defender, int16_t *firstDefender, int16_t *defenders);
void sub_E6AA2(int star, int attacker, int defender);
void sub_E6B44(int16_t *ships, int16_t count);
// plna signatura: int sub_E6BCD( int a1, int a2);
extern int16_t sub_E6BCD(int16_t a1, int16_t a2);
void sub_E6CAA(int16_t star, int16_t player, int16_t colony);
void sub_E6E52();
// plna signatura: char sub_E7303(int a1, int a2);
extern char sub_E7303();
int8_t StartCombat_E7343(int16_t a1, int16_t *a2, int16_t a3, int16_t a4, int16_t *a5, int16_t a6, int16_t a7, int16_t a8, char a9, type_combat_report *report);   /* wave 184: written from the asm */

int sub_E7678(int8_t playerId, uint8_t colonyId);
void sub_E76B2(unsigned int *strength, unsigned int *firepower, unsigned int *a3, int16_t star, int16_t player);
// plna signatura: void sub_E78A7(int a1, int a2, int a3, int a4, int a5, unsigned int *a6, int16_t *a7, int a8);
void sub_E78A7(int a1, int a2, int a3, int16_t a4, int16_t a5, unsigned int *a6, int16_t *a7, int a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
char sub_E7B79(int a1, int a2);   /* wave 184: returns the war answer (al) */
// plna signatura: void sub_E7CDB(int16_t *a1, int a2, _WORD *a3, _WORD *a4);
void sub_E7CDB(int16_t *a1, int a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_E7DCA(int a1, int a2, _WORD *a3, _WORD *a4, _BYTE *a5);
unsigned int sub_E7DCA(int16_t a1, int16_t a2, _WORD *a3, _WORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_E8029(int result, int a2, _WORD *a3, _WORD *a4);
int sub_E8029(int16_t result, int16_t a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_E8194( int16_t star);
_BOOL1 sub_E8231(int side, int target);
void sub_E82B4( int16_t star, int16_t attacker);
// plna signatura: char sub_E841A( int a1);
extern char sub_E841A(int16_t a1);
void sub_E84A5(int16_t *star, int16_t *attacker);
int ShowCombatResultMessage_E859D(type_combat_report *report);
void ShowColonyReport_E85F7(type_combat_report *report);
char HasStellarConverter_E86A0(const int16_t *ships, int16_t shipCount);
int sub_E86E7(int16_t a1, int8_t a2);   /* wave 184: returns the count */
// plna signatura: int sub_E8739( int a1);
extern int sub_E8739(int8_t a1);
// plna signatura: char sub_E8776(int a1);
extern char sub_E8776();
void AttackColony_E87D2(int16_t *ships, int shipCount, int colonyId, type_combat_report *report);
void sub_E9358(int player);
// plna signatura: int16_t ResolveCombatAtStar_E938C(int a1, int a2, int a3, int a4, _BYTE *a5, int a6);
int16_t ResolveCombatAtStar_E938C(int a1, int a2, int a3, int a4, _BYTE *a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_E9869(int a1);
extern _BOOL1 sub_E9869();
// plna signatura: int sub_E9871(int a1, uint8_t (*a2)(int), int a3, int a4);
int16_t sub_E9871(int a1, uint8_t (*a2)(int), int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_E98BB();
extern int sub_E98BB();
// plna signatura: int sub_E98F2(int result);
extern int sub_E98F2();
// plna signatura: void sub_E9927(_BYTE *a1);
void sub_E9927(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_E9CD3(int player, int star, int16_t target);
void sub_E9D62();
// plna signatura: void sub_EA2F1(int a1, int16_t *a2);
void sub_EA2F1(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AddBattleReport_EA8CA(int a1, int a2);
extern void AddBattleReport_EA8CA();
// plna signatura: void sub_EA91B(int a1);
extern void sub_EA91B();
// plna signatura: void sub_EAAA1(int a1, int a2, int a3);
extern void sub_EAAA1();
// plna signatura: int16_t sub_EB192(int a1);
extern int16_t sub_EB192(void);
// plna signatura: int sub_EB4DD(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern int sub_EB4DD();
// plna signatura: char sub_EB531( int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern char sub_EB531(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
// plna signatura: int sub_EB7C5(int a1);
extern int sub_EB7C5();
// plna signatura: char sub_EB7FD(int a1, int a2, int a3, int a4);
extern char sub_EB7FD(int a1, int16_t a2, int a3, int a4);
// plna signatura: int16_t sub_EB87D();
extern int16_t sub_EB87D(int16_t a1);
// plna signatura: _BOOL1 sub_EB9C8( int a1, int a2, int a3);
extern _BOOL1 sub_EB9C8();
// plna signatura: _BOOL1 sub_EBA3A( int a1, int a2);
extern _BOOL1 sub_EBA3A(uint16_t a1, uint16_t a2);
// plna signatura: _BOOL1 sub_EBA7C(int a1);
extern _BOOL1 sub_EBA7C();
// plna signatura: int sub_EBA96();
extern int sub_EBA96();
// plna signatura: _BOOL1 sub_EBAC3( int a1, int a2, int a3, int a4);
_BOOL1 sub_EBAC3(int16_t a1, int16_t a2, int16_t a3, type_star *a4);
// plna signatura: _BOOL1 sub_EBB0C( int a1, int a2, int a3, int a4, int a5, int16_t *a6, int16_t *a7, _BYTE *a8, _BYTE *a9);
_BOOL1 sub_EBB0C( int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5, int16_t *a6, int16_t *a7, _BYTE *a8, _BYTE *a9);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_EBCB2( int a1, int a2, int a3);
extern _BOOL1 sub_EBCB2(int16_t a1, int a2, int8_t a3);
char sub_EBD80();
// plna signatura: void CalcDistanceParsecs_EBE79( int a1, int a2, int a3, int a4);
extern int CalcDistanceParsecs_EBE79(int16_t a1, int16_t a2, int16_t a3, int16_t a4);   /* wave 182 */
// plna signatura: void CalcStarDistance_EBEB7( int a1, int a2);
extern int CalcStarDistance_EBEB7(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: int sub_EBEEB(int a1, int a2, int *a3, int *a4, int *a5);
int sub_EBEEB(int a1, int a2, int *a3, int *a4, int *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int16_t sub_EBFCB(int a1, int a2);   /* wave 184: returns the orbit index or -1 */
int sub_EC0DE(int a1, int a2, int a3, int a4, int a5);
void sub_EC15C(int a1, type_army_bonus *a2, int8_t a3);
char sub_EC2AF(char *a1, type_army_bonus *a2);
char sub_EC2FD(int a1, int a2, type_army_bonus *a3);
void sub_EC3CE(type_ground_army *a1, type_army_bonus *a2, type_army_bonus *a3);
void sub_EC4FE(type_ground_army *a1, type_ground_army *a2);
void sub_EC601(type_ground_army *a1, type_ground_army *a2);
// plna signatura: int sub_EC61E(int a1);
extern int16_t sub_EC61E();
void sub_EC65A( int16_t a1, int16_t a2, char *a3, type_ground_army *a4, type_ground_army *a5);
void sub_EC767( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, type_ground_army *a7, type_ground_army *a8);
void sub_EC831(int16_t *a1, int16_t a2, type_colony *colony, type_ground_army *a4, type_ground_army *a5);
// plna signatura: int UpdateColonyRaces_EC97C(char *a1);
int UpdateColonyRaces_EC97C(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_ECB65(int a1, int a2);
extern int sub_ECB65();
// plna signatura: void sub_ECBF7(int a1, int a2);
extern void sub_ECBF7();
void sub_ECE05(type_ground_army *a1);
void sub_ECECA(type_ground_army *a1);
void ConquerColony_ECF41(type_colony *colony, int playerId, type_combat_report *report);
// plna signatura: void sub_ED260(int a1);
extern void sub_ED260();
// plna signatura: unsigned int sub_ED44A();
extern unsigned int sub_ED44A();
void InvadeColony_ED48B(int16_t *ships, int16_t shipCount, int16_t colonyId, type_combat_report *report);
// plna signatura: int sub_ED59D(char *a1);
int16_t sub_ED59D(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_ED5E7(char *a1);
int16_t sub_ED5E7(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_ED61D(char *a1);
int16_t sub_ED61D(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_ED674(char *a1);
int16_t sub_ED674(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_ED6B7(char *a1, int16_t *a2, int a3);
int sub_ED6B7(char *a1, int16_t *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
void sub_ED713(type_colony *a1, type_ground_army *a2);
// plna signatura: char sub_ED7A3(int a1, int a2, int a3);
extern char sub_ED7A3(int a1, int a2, int16_t a3);
// plna signatura: int16_t sub_ED82F(int a1, int a2, int a3);
extern int16_t sub_ED82F(int a1, int a2, int16_t a3);
// plna signatura: void sub_ED8BF(int a1);
extern void sub_ED8BF();
// plna signatura: int sub_ED908(int a1, int a2);
extern int sub_ED908();
// plna signatura: int sub_ED9EC(char *a1, unsigned int a2);
int sub_ED9EC(type_colony *a1, int16_t a2);
// plna signatura: _BOOL1 sub_EDAE2( int a1);
extern _BOOL1 sub_EDAE2(int16_t a1);
// plna signatura: _BOOL1 sub_EDB1D( int a1);
extern _BOOL1 sub_EDB1D(int16_t a1);
// plna signatura: int sub_EDB35(int a1, uint8_t (*a2)(_DWORD));
int sub_EDB35(int a1, uint8_t (*a2)(_DWORD));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_EDCBF(int a1);
extern void sub_EDCBF();
// plna signatura: char IsShipScrappable_EDD73(int a1);
extern char IsShipScrappable_EDD73();
// plna signatura: int GetShipScrapValue_EDDD8(int a1);
int GetShipScrapValue_EDDD8(type_ship *a1);
// plna signatura: int sub_EDDF7(int a1, int a2, int a3, int a4);
extern int sub_EDDF7(int a1, char a2, char a3, uint16_t a4);
// plna signatura: void DestroyScrappedShips_EDF92(int a1);
extern void DestroyScrappedShips_EDF92(void);
// plna signatura: void sub_EDFE0(int a1);
extern void sub_EDFE0();
// plna signatura: void sub_EE0B0(int a1, int a2);
extern void sub_EE0B0();
// plna signatura: unsigned int sub_EE4A1(char *a1);
unsigned int sub_EE4A1(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_EEB3A();
extern int sub_EEB3A();
// plna signatura: int16_t sub_EEBF8( int a1);
extern int16_t sub_EEBF8(int16_t a1);
// plna signatura: int16_t sub_EEC02( int a1);
extern int16_t sub_EEC02(int16_t a1);
// plna signatura: char sub_EEC98(int64_t a1);
extern char sub_EEC98();
// plna signatura: uint8_t AddTurnMessage_EF629(int a1, int a2, int a3, int a4, int a5, int a6);
extern uint8_t AddTurnMessage_EF629(int a1, int a2, int a3, int a4, uint16_t a5, int16_t a6);
// plna signatura: uint8_t AddTurnMessageAllPlayers_EF6BE(int a1, int a2, int a3, int a4, int a5);
extern uint8_t AddTurnMessageAllPlayers_EF6BE(int a1, int a2, int a3, int a4, uint16_t a5);
// plna signatura: char sub_EF6F0(_BYTE *a1);
char sub_EF6F0(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: uint8_t sub_EF766(int a1, int a2, int a3);
extern uint8_t sub_EF766();
// plna signatura: uint8_t sub_EF7FD(int a1, int a2);
extern uint8_t sub_EF7FD();
int sub_EF807(int a1, int a2);
extern int sub_EF807(int a1, int a2);
int sub_EF80F(int a1, int a2);
extern int sub_EF80F(int a1, int a2);
int sub_EF817(int a1, int a2);
extern int sub_EF817(int a1, int a2);
int sub_EF81F(int a1, int a2);
extern int sub_EF81F(int a1, int a2);
// plna signatura: void AddEventMessages_EF827();
extern void AddEventMessages_EF827();
// plna signatura: int sub_EFABA( int a1, int a2);
extern int sub_EFABA(int16_t a1, int16_t a2);
// plna signatura: int sub_EFB50();
extern int sub_EFB50();
// plna signatura: int sub_EFCEA(int a1, int a2);
extern int sub_EFCEA(int16_t a2);
// plna signatura: char LoadNetSavedGames_EFE7A();
extern char LoadNetSavedGames_EFE7A();
// plna signatura: int sub_EFF87();
extern int sub_EFF87();
// plna signatura: int sub_F009A();
extern int sub_F009A();
// plna signatura: void sub_F03F2(int a1);
extern void sub_F03F2(int16_t a1);
// plna signatura: int sub_F0678(int a1, int a2);
extern int sub_F0678();
// plna signatura: int sub_F0801();
extern int sub_F0801();
// plna signatura: void sub_F084F(int a1, int a2);
extern void sub_F084F(int16_t a2);
// plna signatura: int sub_F0943(int a1);
extern int sub_F0943(int16_t a1);
// plna signatura: char sub_F0B8C( int a1, int a2);
extern char sub_F0B8C(int16_t a1, char a2);
// plna signatura: int sub_F0C8E(int16_t *a1);
int sub_F0C8E(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ConfirmStartNetGame_F0E17(void *a1, int a2, int a3, int16_t *a4);
int16_t ConfirmStartNetGame_F0E17(void *a1, int a2, char a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F1075(int a1, int a2);
extern void sub_F1075(int a1, int16_t a2);
// plna signatura: void DrawConfirmStartNetGame_F166E();
extern void DrawConfirmStartNetGame_F166E();
// plna signatura: int sub_F19C7();
extern int sub_F19C7();
// plna signatura: void sub_F1AF4();
extern void sub_F1AF4();
// plna signatura: int DrawNetSaveSlots_F1CE6();
extern int DrawNetSaveSlots_F1CE6();
// plna signatura: int DrawNetLoadGameScreen_F2082();
extern int DrawNetLoadGameScreen_F2082();
// plna signatura: int sub_F21B2();
extern int sub_F21B2();
// plna signatura: void sub_F22D5(int a1, int a2);
extern void sub_F22D5();
// plna signatura: int sub_F2742( int a1);
extern int sub_F2742(int16_t a1);
// plna signatura: int sub_F27B7( int a1, int a2, int a3);
extern int sub_F27B7(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_F28B4(int a1, int a2);
extern int sub_F28B4();
// plna signatura: int16_t *DrawNetBackground_F2C8B();
int16_t *DrawNetBackground_F2C8B();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_F2DE5();
extern int sub_F2DE5();
// plna signatura: void DrawRaceSetupWait_F2F4E();
extern void DrawRaceSetupWait_F2F4E();
// plna signatura: char sub_F30B9( int a1, char *a2, _BYTE *a3, _BYTE *a4);
char sub_F30B9( int16_t a1, char *a2, _BYTE *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_F3119( int a1, char *a2, char *a3, char *a4);
char *sub_F3119( int16_t a1, char *a2, char *a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_F31BB();
extern int sub_F31BB();
// plna signatura: char sub_F33AE(int a1);
extern char sub_F33AE();
// plna signatura: void sub_F33EE();
extern void sub_F33EE();
// plna signatura: int DrawNetGameScreen_F34EA();
extern int DrawNetGameScreen_F34EA();
// plna signatura: int sub_F37FC();
extern int sub_F37FC();
// plna signatura: int sub_F38DC();
extern int16_t sub_F38DC();
// plna signatura: int sub_F390E(int a1, int a2);
extern int sub_F390E();
// plna signatura: int sub_F3A27( int a1, int a2, int a3, int a4);
extern int sub_F3A27(int16_t a1, int16_t a2);
// plna signatura: char ClearScreenBlack_F3AC8();
extern char ClearScreenBlack_F3AC8();
// plna signatura: void NetGameScreen_F3AE4(int16_t *a1);
void NetGameScreen_F3AE4(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_F3D67();
extern int sub_F3D67();
// plna signatura: int sub_F3E09( int a1);
extern int sub_F3E09(int16_t a1);
// plna signatura: int sub_F3E42(int a1);
extern int sub_F3E42();
// plna signatura: int sub_F3FC6(int a1, int a2, int a3, int16_t *a4);
int sub_F3FC6(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_F40D3(int a1, int a2, int a3, int16_t *a4);
int sub_F40D3(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F41AD(int a1, int a2, int a3, int16_t *a4);
void sub_F41AD(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F42CA(int a1, int a2, int a3, int16_t *a4);
void sub_F42CA(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F44BB();
extern void sub_F44BB();
// plna signatura: void sub_F45DB();
extern void sub_F45DB();
// plna signatura: int InitModemSettings_F46E7();
extern int InitModemSettings_F46E7();
int CheckMultiplayerSave_F4760(void);
// plna signatura: void sub_F4981();
extern void sub_F4981();
// plna signatura: int sub_F4B41( int a1, int a2, int a3);
extern int sub_F4B41(int8_t a1, int a3);
// plna signatura: void *GetGameFlagsTable_F4B81();
void *GetGameFlagsTable_F4B81();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_F4C45(int a1);
extern char sub_F4C45();
// plna signatura: void sub_F4D0E();
extern void sub_F4D0E();
// plna signatura: char sub_F4D24(int a1, int a2);
extern char sub_F4D24(int a1, int16_t a2);
// plna signatura: char sub_F4D39( int a1, _WORD *a2, _BYTE *a3, int a4, int a5);
char sub_F4D39( int16_t a1, _WORD *a2, _BYTE *a3, char a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_F4D46( int a1, _WORD *a2, _BYTE *a3, int a4, int a5);
char sub_F4D46( int16_t a1, _WORD *a2, _BYTE *a3, char a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F4D53();
extern void sub_F4D53();
// plna signatura: void NetLoadGameScreen_F4D99(int16_t *a1);
void NetLoadGameScreen_F4D99(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int MarkCheatPatternFlag_F4FD5(char *pattern_a1, char *argText_a2);
extern int MarkCheatPatternFlag_F4FD5(char *pattern_a1, char *argText_a2);
// plna signatura: void sub_F520A(int j, int a2);
extern void sub_F520A();
// plna signatura: int sub_F53CB();
extern int sub_F53CB();
// plna signatura: int InitNetScreenState_F53D7( int a1);
extern int InitNetScreenState_F53D7(int16_t a1);
// plna signatura: int sub_F54A0();
extern int sub_F54A0();
// plna signatura: void ResetNetScreenState_F54BE();
extern void ResetNetScreenState_F54BE();
// plna signatura: void sub_F54CF();
extern void sub_F54CF();
// plna signatura: void sub_F54D9();
extern void sub_F54D9();
// plna signatura: void sub_F551B();
extern void sub_F551B();
// plna signatura: int sub_F552A();
extern int sub_F552A();
// plna signatura: int sub_F5573();
extern int sub_F5573();
// plna signatura: int sub_F55A4(int a1, int a2, int a3, int a4);
extern int sub_F55A4();
// plna signatura: int sub_F5691();
extern int sub_F5691();
// plna signatura: void EnterNetGameName_F5777(int16_t *a1);
void EnterNetGameName_F5777(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_F5883(char *a1);
unsigned int sub_F5883(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F5A9F(int a1, int a2, unsigned int a3, unsigned int a4, char *a5);
void sub_F5A9F(int a1, int16_t a2, unsigned int a3, unsigned int a4, char *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F67C1( unsigned int a1, unsigned int a2, unsigned int a3, char *a4);
void sub_F67C1( uint16_t a1, uint16_t a2, uint16_t a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int NetSendMessage_F6816(int a1, int a2, int a3, unsigned int a4);
extern int NetSendMessage_F6816(int a1, uint16_t a2, int a3, unsigned int a4);
// plna signatura: int sub_F69FE(int a1, int a2, int a3, int16_t *a4);
int sub_F69FE(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int StreamSeek_F6F90(int a1, int a2, int a3);
extern int StreamSeek_F6F90();
// plna signatura: int sub_F6FD9(int a1);
extern int sub_F6FD9();
// plna signatura: int sub_F7023(void *a1, int a2, int a3, char *a4);
int sub_F7023(void *a1, int a2, int a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_F707D(void *a1, int a2, int a3, char *a4);
int sub_F707D(void *a1, int a2, int a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_F70EB(int a1, uint8_t *a2, int16_t *a3, char *a4, int a5);
_BYTE *sub_F70EB(int a1, uint8_t *a2, int16_t *a3, char *a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_F72D1(char *a1, char *a2, int a3, _BYTE *a4, int a5);
// plna signatura: char *sub_F73C2(int a1, int a2, int16_t *a3);
char *sub_F73C2(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F747B(char *a1, void *a2, int16_t *a3);
void sub_F747B(char *a1, void *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F74CD( int a1, int a2, int a3);
extern void sub_F74CD(char a1);
// plna signatura: char DecodeNetBroadcast_F79F6(char *a1, int16_t *a2, int a3);
char DecodeNetBroadcast_F79F6(char *a1, int16_t *a2, int8_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F7E95();
extern void sub_F7E95();
// plna signatura: void sub_F83D8(char *a1, int a2, int a3);
void sub_F83D8(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_F88D8(int a1, int a2, void *a3);
_DWORD *sub_F88D8(int16_t a1, int16_t a2, void *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F8C8E(char *a1);
void sub_F8C8E(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F8F98(int a1, int a2, int a3, int a4, int a5);
extern void sub_F8F98(int16_t a1, int16_t a2, int a3, int a4, int a5);
// plna signatura: void sub_F93E3(char *a1);
void sub_F93E3(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_F9711(int a1, int a2, int a3);
extern int sub_F9711(int a1, int16_t a2, int16_t a3);
void AddRelationEventOrSend_F975C(int16_t points, int16_t player, int16_t judge, int16_t event, int16_t place, int16_t item);
// plna signatura: _DWORD *sub_F97CD(int a1, int a2, int a3, int a4, int a5, int a6);
_DWORD *sub_F97CD(int a1, int16_t a2, int a3, int a4, int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_F9C58(char *a1);
void sub_F9C58(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_FA05D(int a1);
extern void sub_FA05D();
// plna signatura: int sub_FA0D3(int result);
extern int sub_FA0D3();
// plna signatura: int sub_FA104(int a1);
extern int sub_FA104();
// plna signatura: int sub_FA16C(int a1);
extern int sub_FA16C();
int sub_FA1A3(int a1);
// plna signatura: int sub_FA270( int a1);
extern int sub_FA270(char a1);
// plna signatura: char sub_FA2A9();
extern char sub_FA2A9();
// plna signatura: char sub_FA2C5();
extern char sub_FA2C5();
// plna signatura: char sub_FA38F();
extern char sub_FA38F();
// plna signatura: _BOOL1 sub_FA3D1();
extern _BOOL1 sub_FA3D1();
// plna signatura: char sub_FA3DC();
extern char sub_FA3DC();
int sub_FA3F6(int a1);
// plna signatura: char sub_FA521( int a1);
extern char sub_FA521(char a1);
// plna signatura: _BOOL1 sub_FA54B();
extern _BOOL1 sub_FA54B();
// plna signatura: char sub_FA556();
extern char sub_FA556();
// plna signatura: char sub_FA5A3(int a1);
extern char sub_FA5A3();
// plna signatura: void sub_FA5AA();
extern void sub_FA5AA();
// plna signatura: char sub_FA5B9();
extern char sub_FA5B9();
// plna signatura: int sub_FA5C6();
extern int16_t sub_FA5C6();
// plna signatura: int PickAudienceRequester_FA5CE();
extern int PickAudienceRequester_FA5CE();
// plna signatura: void sub_FA623(int a1, int16_t *a2);
void sub_FA623(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_FA728( int a1);
extern void sub_FA728();
int sub_FA774(int a1);
extern int sub_FA774(int a1);
// plna signatura: char sub_FA795();
extern char sub_FA795();
// plna signatura: char sub_FA79B();
extern char sub_FA79B();
// plna signatura: void sub_FA7B0(int a1, int a2, int a3);
extern void sub_FA7B0(int a1, uint16_t a2);
// plna signatura: void sub_FA8A2(int a1, char *a2);
void sub_FA8A2(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_FA97C(int a1, int a2);
extern void sub_FA97C(int a1);
void sub_FA989(int a1);
// plna signatura: unsigned int sub_FA991(char *a1);
unsigned int sub_FA991(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FAA71(int a1, int a2, int a3, int a4, int16_t *a5, int a6);
int sub_FAA71(int a1, int a2, int a3, int a4, int16_t *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_FAA94();
extern unsigned int sub_FAA94();
// plna signatura: int sub_FAAC3();
extern int sub_FAAC3();
// plna signatura: char sub_FAAD8(int16_t *a1);
char sub_FAAD8(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
char sub_FAC85(void);
// plna signatura: int sub_FAE80(int a1, int a2, int a3, int16_t *a4);
int8_t sub_FAE80(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FAEDB(int16_t *a1);
char sub_FAEDB(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FB1F2(int a1, int a2, int a3, int a4);
extern char sub_FB1F2();
// plna signatura: void sub_FB27B(int16_t *a1);
void sub_FB27B(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
char sub_FB7E5(int16_t *a1);
// plna signatura: _BOOL1 sub_FBE75( unsigned int a1, int16_t *a2);
_BOOL1 sub_FBE75( uint8_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_FBEE1( int a1, int a2, int a3, int16_t *a4);
_BOOL1 sub_FBEE1( uint8_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FBF76( unsigned int a1);
extern int sub_FBF76(uint8_t a1);
// plna signatura: unsigned int sub_FBFAF(char *a1);
unsigned int sub_FBFAF(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FBFE2(int a1, int a2, int a3, int a4);
extern int sub_FBFE2();
// plna signatura: char sub_FC299();
extern char sub_FC299();
// plna signatura: void sub_FC2D2(int16_t *a1);
void sub_FC2D2(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_FC470(int a1, int a2, int a3, int a4);
extern void sub_FC470();
// plna signatura: int sub_FC6A5();
extern int sub_FC6A5();
// plna signatura: int sub_FC734();
extern int sub_FC734();
// plna signatura: unsigned int sub_FC7AC( int a1, int a2);
extern unsigned int sub_FC7AC(int16_t a1, int16_t a2);
// plna signatura: int sub_FC845( int a1, unsigned int a2);
extern int sub_FC845(int16_t a1, int16_t a2);
// plna signatura: int sub_FD199( int a1, int a2);
extern int16_t sub_FD199(int16_t a1, int16_t a2);
// plna signatura: void sub_FD219( int a1);
extern void sub_FD219(int16_t a1);
// plna signatura: _BOOL1 sub_FD2F9(_BYTE *a1);
_BOOL1 sub_FD2F9(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FD335( int a1);
extern int16_t sub_FD335(int16_t a1);
// plna signatura: unsigned int sub_FD5EE(char *a1);
unsigned int sub_FD5EE(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FD69F(int64_t a1);
extern char sub_FD69F();
// plna signatura: int sub_FD7EA();
extern int sub_FD7EA();
// plna signatura: void sub_FD81C();
extern void sub_FD81C();
// plna signatura: int sub_FD846(int result);
extern int sub_FD846();
// plna signatura: char sub_FD875(int a1, int a2);
extern char sub_FD875(int a1, int16_t a2);
char sub_FD8ED(int a1, int a2);
// plna signatura: char sub_FD911( int a1, int a2, int16_t *a3);
char sub_FD911( int16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FD95A(int a1, int a2);
extern char sub_FD95A(int16_t a1, int8_t a2);
// plna signatura: char *sub_FDA3F( int a1, int a2);
char *sub_FDA3F( int16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_FDAA7( int a1, int a2, int a3, int a4);
extern unsigned int sub_FDAA7(int16_t a1, int16_t a2, int16_t a3, int8_t a4);
// plna signatura: char sub_FDB01( int a1, int a2);
extern char sub_FDB01(int16_t a1, int a2);
// plna signatura: char sub_FDF93( int a1, int a2);
extern char sub_FDF93(int a1, uint8_t a2);
// plna signatura: char sub_FE02C( int a1, int a2, int16_t *a3);
char sub_FE02C( int16_t a1, int8_t a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FE0EA( int a1, int a2);
extern char sub_FE0EA(int16_t a1, int8_t a2);
// plna signatura: char sub_FE251(int a1, int a2);
extern char sub_FE251(int16_t a1, int8_t a2);
// plna signatura: char sub_FE2E8( int a1, int a2, int16_t *a3);
char sub_FE2E8( int16_t a1, int8_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FE31F( int a1, int a2);
extern char sub_FE31F(int16_t a1, int8_t a2);
// plna signatura: char sub_FE359( int a1, int a2);
extern char sub_FE359(int16_t a1, char a2);
// plna signatura: char sub_FE408(int16_t *a1, int a2);
char sub_FE408(int16_t *a1, char a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FE514( int a1, int a2, int a3);
extern char sub_FE514(int16_t a1, int a2, int16_t a3);
// plna signatura: char sub_FE552( int a1, int16_t *a2);
char sub_FE552( int a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_FE63E( int a1, int16_t *a2);
char sub_FE63E( int a1, int16_t *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_FE785(int16_t *a1);
char sub_FE785(int16_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_FE793(int a1);
extern char sub_FE793(int16_t a1);
// plna signatura: char sub_FE86B(int a1, int16_t *a2);
char sub_FE86B(int16_t a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ServiceAudioTick_FE8BE(int a1, int a2, int a3, int16_t *a4);
int ServiceAudioTick_FE8BE(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FE8C8(int a1, int a2);
extern int sub_FE8C8();
// plna signatura: int RandomWeightedIndexBytes_FE8DA(const uint8_t *a1, int a2);
int16_t RandomWeightedIndexBytes_FE8DA(const uint8_t *a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int RandomWeightedIndex_FE92D(const uint16_t *a1, int a2);  /* vlna 82 */
extern int RandomWeightedIndex_FE92D(const uint16_t *a1, int16_t a2);
// plna signatura: int sub_FE96F(int a1, int a2);
extern int16_t sub_FE96F(int a1, int16_t a2);
// plna signatura: _BYTE *ShuffleByteArray_FE9B5(_BYTE *result, int a2);
_BYTE *ShuffleByteArray_FE9B5(_BYTE *result, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void ShuffleWordArray_FE9F5(int a1, int a2);
extern void ShuffleWordArray_FE9F5(int a1, int16_t a2);
// plna signatura: void ShuffleDwordArray_FEA3C(int a1, int a2);
extern void ShuffleDwordArray_FEA3C(int a1, int16_t a2);
// plna signatura: void sub_FEA82(_BYTE *a1, unsigned int a2, int a3);
void sub_FEA82(_BYTE *a1, int16_t a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FEB40( int a1);
extern int sub_FEB40(int16_t a1);
// plna signatura: char *GetStarNameOrAntares_FEB51(int a1);
char *GetStarNameOrAntares_FEB51(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FEB70(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4);
extern int sub_FEB70();
// plna signatura: int sub_FEC20(int a1, int a2);
extern int sub_FEC20(int a1);
// plna signatura: int16_t CheatGiveCurrentPlayer_FEC99(int a1);
extern int16_t CheatGiveCurrentPlayer_FEC99(void);
// plna signatura: unsigned int LoadRStrings_FECDA();
extern unsigned int LoadRStrings_FECDA();
// plna signatura: void sub_FED3F(int a1, int a2, int a3);
int8_t sub_FED3F(type_player *a1, int16_t a2, int16_t a3);
// plna signatura: _BOOL1 sub_FED77(char *a1, int a2, int a3);
_BOOL1 sub_FED77(char *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_FEE4C(char *a1, int a2, int a3, _BYTE *a4);
void sub_FEE4C(char *a1, int16_t a2, type_colony *a3, _BYTE *a4);
// plna signatura: _BOOL1 sub_FF015(unsigned int a1, int a2);
extern _BOOL1 sub_FF015();
// plna signatura: char *sub_FF116(char *result, int a2, int a3, int a4);
char *sub_FF116(char *result, int16_t a2, type_colony *a3, int a4);
// plna signatura: int sub_FF212();
extern int sub_FF212();
// plna signatura: int sub_FF477( int a1);
extern int16_t sub_FF477(int16_t a1);
// plna signatura: int GetShipSpeed_FF496(int a1);
extern int16_t GetShipSpeed_FF496();
// plna signatura: char sub_FF4E9(int a1, int a2, int a3);
extern char sub_FF4E9(uint8_t* a1, int16_t a2, int16_t a3);
// plna signatura: char IsStarInOwnRange_FF593(int a1, int a2, int a3);   /* vlna 149 */
extern char IsStarInOwnRange_FF593(int a1, int16_t a2, int16_t a3);   /* vlna 149: vraci priznak "na dosah" */
// plna signatura: char IsStarWithinRange_FF5F8(int a1, int a2, int a3);
extern char IsStarWithinRange_FF5F8(int a1, int16_t a2, int16_t a3);
// plna signatura: char IsStarInPlayerRange_FF666(int a1, int a2);
extern char IsStarInPlayerRange_FF666(int a1, int16_t a2);
// plna signatura: char IsStarWithinExtendedRange_FF68A(int a1, int a2);
extern char IsStarWithinExtendedRange_FF68A(int a1, int16_t a2);
// plna signatura: char sub_FF6BE(int a1);
char sub_FF6BE(type_ship *a1);
// plna signatura: char CalcFleetTravel_FF799(int16_t *a1, int a2, _BYTE *a3);
char CalcFleetTravel_FF799(int16_t *a1, int16_t a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FFBD6( int a1, int a2, int a3);
extern int sub_FFBD6(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int SetShipsDestination_FFD08(int16_t *a1, int a2, _BYTE *a3);
int SetShipsDestination_FFD08(int16_t *a1, int16_t a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_FFDDA(int a1, int a2);
extern int sub_FFDDA();
// plna signatura: void sub_FFEEA();
extern void sub_FFEEA();
// plna signatura: int sub_100010(int a1, void *a2, int a3, int a4);
int sub_100010(int8_t a1, void *a2, int16_t a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_10011B();
extern void sub_10011B();
// plna signatura: int16_t sub_10034D(int a1);
extern int16_t sub_10034D();
// plna signatura: int16_t UpdatePlayerDriveSpeeds_10038C();
extern int16_t UpdatePlayerDriveSpeeds_10038C();
// plna signatura: int sub_1003F2(int a1, int a2);
extern int sub_1003F2();
// plna signatura: void sub_10041C( int a1);
extern void sub_10041C(int16_t a1);
// plna signatura: void sub_100519(int a1, int a2);
extern void sub_100519();
// plna signatura: void sub_100618(int a1, int a2);
extern void sub_100618();
// plna signatura: unsigned int sub_100828();
extern unsigned int sub_100828();
// plna signatura: void sub_10087D();
extern void sub_10087D();
// plna signatura: char sub_1009C3(int a1, int a2);
extern char sub_1009C3(int a1, int8_t a2);
// plna signatura: int sub_100A3E(_BYTE *a1);
int16_t sub_100A3E(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_100A83(_BYTE *a1, _WORD *a2, _WORD *a3);
_BYTE *sub_100A83(_BYTE *a1, _WORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BOOL1 sub_100BC5( int a1, int a2, _WORD *a3, int a4);
_BOOL1 sub_100BC5( int16_t a1, int16_t a2, _WORD *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_100D19(_BYTE *a1);
void sub_100D19(type_player *a1);
// plna signatura: char sub_10119C(int a1, int a2, int a3);
extern char sub_10119C(int a1, int a2, char a3);
// plna signatura: int sub_10130A( int a1, int a2, int a3);
extern int sub_10130A(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_101483(int a1);
extern int sub_101483();
// plna signatura: void sub_1014A4(int a1);
void sub_1014A4(type_player *a1);
// plna signatura: void AssassinateSpy_101768(int a1);
extern void AssassinateSpy_101768(const type_leader *leader);
// plna signatura: void RollLeaderAssassins_1018A3();
extern void RollLeaderAssassins_1018A3(void);
// plna signatura: void sub_10192B();
extern void sub_10192B();
// plna signatura: int16_t sub_1019F0( int a1, int a2);
extern int16_t sub_1019F0(int16_t a1, int16_t a2);
// plna signatura: char *sub_101A42();
char *sub_101A42();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int CalcTradeTreatyBase_101B3C(int a1, int a2);
extern int16_t CalcTradeTreatyBase_101B3C(int a1, int16_t a2);
// plna signatura: int CalcTradeTreatyIncome_101BA4(int a1, int a2);   /* wave 184: returns AX */
extern int16_t CalcTradeTreatyIncome_101BA4(int a1, int16_t a2);
// plna signatura: int16_t sub_101C93(int a1, int a2);
extern int16_t sub_101C93(int a1, int16_t a2);
// plna signatura: int CalcResearchTreatyBonus_101CC5(int a1, int a2);
extern int16_t CalcResearchTreatyBonus_101CC5(int a1, int16_t a2);
// plna signatura: void sub_101D53(int a1, int a2);
extern void sub_101D53(int a1, int16_t a2);
// plna signatura: void sub_101DE5(int a1, int a2);
extern void sub_101DE5(int a1, int16_t a2);
// plna signatura: char *sub_101E77();
char *sub_101E77();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void StartTradeTreaty_101EE3(int a1, int a2);
void StartTradeTreaty_101EE3(type_player *a1, int16_t a2);
// plna signatura: void StartResearchTreaty_101F82(int a1, int a2);
void StartResearchTreaty_101F82(type_player *a1, int16_t a2);
// plna signatura: void sub_102037();
extern void sub_102037();
// plna signatura: unsigned int sub_10206E();
extern unsigned int sub_10206E();
// plna signatura: int sub_10208A();
extern int sub_10208A();
// plna signatura: int sub_102428( int a1, int a2);
extern int sub_102428(int16_t a1, int a2);
// plna signatura: int sub_10244D( int a1, int a2);
extern int sub_10244D(int16_t a1, int a2);
// plna signatura: int sub_10248B(int a1, int a2);
extern int sub_10248B(int a1, int8_t a2);
// plna signatura: int sub_102547(int a1, int a2);
extern int sub_102547(int a1, int8_t a2);
// plna signatura: int sub_102597(int a1, int a2);
extern int sub_102597(int a1, int8_t a2);
// plna signatura: int sub_102633(int a1, int a2);
extern int sub_102633(int a1, int8_t a2);
// plna signatura: int16_t GetSpyCount_1026CF( int a1, int a2);
extern int16_t GetSpyCount_1026CF(int16_t a1, int16_t a2);
// plna signatura: int sub_1026F1( int a1, int a2);
extern uint16_t sub_1026F1(int16_t a1, int16_t a2);
// plna signatura: int16_t sub_102711( int a1);
extern int16_t sub_102711(int16_t a1);
// plna signatura: int sub_102739( int a1);
extern int16_t sub_102739(int16_t a1);
// plna signatura: int16_t sub_10275F();
extern int16_t sub_10275F();
// plna signatura: int sub_102776();
extern int sub_102776();
// plna signatura: int SetSpyCount_10278D( int a1, int a2, int a3);
extern int SetSpyCount_10278D(int16_t a1, int16_t a2, int8_t a3);
void sub_1027B5(int16_t a1, int16_t a2, uint8_t a3);
// plna signatura: int sub_1027D9( int a1, int a2);
extern int sub_1027D9(int16_t a1, int8_t a2);
void sub_10280D(int16_t a1, uint8_t a2);
// plna signatura: int sub_10283D( int a1);
extern int sub_10283D(int8_t a1);
void sub_102872(uint8_t a1);
// plna signatura: int sub_1028A2( int a1, int a2);
extern int sub_1028A2(int16_t a1, int16_t a2);
// plna signatura: int sub_1028D5( int a1);
extern int sub_1028D5(int16_t a1);
// plna signatura: int sub_102912();
extern int sub_102912();
// plna signatura: int sub_10294B( int a1, int a2);
extern int16_t sub_10294B(int16_t a1, int16_t a2);
// plna signatura: int sub_102994();
extern int sub_102994();
// plna signatura: int16_t sub_1029D1(_WORD *a1);
int16_t sub_1029D1(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1029FA(int a1);
extern void sub_1029FA();
// plna signatura: int ResetPaletteDarkness_102CDF();
extern int ResetPaletteDarkness_102CDF();
// plna signatura: int16_t sub_102CF9();
extern int16_t sub_102CF9();
// plna signatura: int16_t sub_102D1B();
extern int16_t sub_102D1B();
// plna signatura: char *sub_102D3D(char *result);
char *sub_102D3D(char *result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_102D7D(char *result, int a2);
char *sub_102D7D(char *result, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_102D94( int result, int a2);
extern int16_t sub_102D94(int16_t result, int a2);
// plna signatura: void PrintTextShrinkToFit_102DAB( int a1, int a2, int a3, int a4, int a5, unsigned int a6, int a7);
extern void PrintTextShrinkToFit_102DAB(int16_t a1, int16_t a2, int a3, int16_t a4, int a5, int16_t a6, int8_t a7);
// plna signatura: void PrintShrinkToFit_102F10( int a1, int a2, int a3, int a4);
extern void PrintShrinkToFit_102F10(int16_t a1, int16_t a2, int a3, int16_t a4);
// plna signatura: void PrintShrinkToFitCentered_102F4F( int a1, int a2, int a3, int a4);
extern void PrintShrinkToFitCentered_102F4F(int16_t a1, int16_t a2, int a3, int16_t a4);
// plna signatura: void PrintShrinkToFitCenteredEx_102F78( int a1, int a2, int a3, int a4, int a5);
extern void PrintShrinkToFitCenteredEx_102F78(int16_t a1, int16_t a2, int a3, int16_t a4, int a5);
// plna signatura: void PrintShrinkToFitAlign2_102FA8(int a1, int a2, int a3, int a4);
extern void PrintShrinkToFitAlign2_102FA8(int16_t a1, int16_t a2, int a3, int16_t a4);
// plna signatura: _DWORD PrintFittedText_102FD8(_DWORD _p0, int _p1, _DWORD _p2, int _p3, int _p4);
_DWORD PrintFittedText_102FD8(_DWORD _p0, int _p1, _DWORD _p2, int _p3, int _p4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_10315D(int x, int y, int w, int h, int str, int a_word);
extern int sub_10315D(int16_t x, int16_t y, int16_t w, int16_t h, int str, int a_word);
// plna signatura: int sub_103183(int a1, int a2, int a3);
extern int sub_103183();
// plna signatura: int sub_1031AA(int x, int y, int w, int h, int str, int a_word);  /* vlna 95 */
extern int sub_1031AA(int16_t x, int16_t y, int16_t w, int16_t h, int str, int a_word);
int sub_1031B8(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
// plna signatura: int sub_1031C6(int a1, int a2);
extern int sub_1031C6(int16_t x, int16_t y, int16_t w, int16_t h, int str, int a_word);
// plna signatura: void sub_103200(int a1, int a2, int a3);
extern void sub_103200();
// plna signatura: void sub_10323B(int x, int y, int w, int h, int str, int a6);
extern void sub_10323B(int16_t x, int16_t y, int16_t w, int16_t h, int str, int a6);
int sub_10324A(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
int sub_103259(int16_t a1, int16_t a2, int16_t a3, int a4, int a5);   /* wave 184 */
int sub_1032D8(int16_t a1, int16_t a2, int16_t a3, int a4, int a5);   /* wave 184 */
// plna signatura: int sub_1032FB(int result);
extern int16_t sub_1032FB(int16_t result);
int CopyFile_103313(int a1, int a2);
// plna signatura: _BYTE *sub_103421();
char *sub_103428(int16_t a1);
_BYTE *sub_103421();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetSpyReportLbxName_1034CB();
char *GetSpyReportLbxName_1034CB();   /* wave 182 */
// plna signatura: int GetTheftReportLbxName_103521();
char *GetTheftReportLbxName_103521();   /* wave 182 */
// plna signatura: void sub_1035AF( int a1, int a2, int a3, int a4, unsigned int a5, int a6, int a7);
extern void sub_1035AF(int16_t a1, int16_t a2, int a3, int a4, unsigned int a5, int8_t a6, int a7);
// plna signatura: int PrintWrappedText_10370A( int result, unsigned int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int a27, int a28, int a29, int a30, int a31, int a32, int a33, int a34, int a35, int64_t a36);
extern int PrintWrappedText_10370A(int result, unsigned int a2, int a3, int16_t a4, int16_t a34, uint8_t a35, int a36);
// vlna 73: rekonstruovano z asm - viz orion_part_17.c
extern int PrintWrappedTextEx_103915(int16_t a1, int16_t x, int16_t y, int str, int16_t w);
/* vlna 73: mista, kde registrove argumenty jeste nejsou dohledane */
#define SUB_103915_TODO(a1) PrintWrappedTextEx_103915((a1), 0, 0, 0, 0)
int sub_103933(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5, int a6);   /* wave 184 */
// plna signatura: int MeasureTextHeight_103952(_DWORD _p0, _DWORD _p1, _DWORD _p2);
int MeasureTextHeight_103952(int16_t a1, int a2);
// plna signatura: int MeasureTextWidth_103971(_DWORD _p0, _DWORD _p1, _DWORD _p2);
int16_t MeasureTextWidth_103971(int16_t _p0, _DWORD _p1, int16_t _p2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_103990();
extern int sub_103990();
// plna signatura: void sub_1039B9();
extern void sub_1039B9();
// plna signatura: void sub_1039C8();
extern void sub_1039C8();
// plna signatura: int sub_1039D7();
extern int sub_1039D7();
// plna signatura: void sub_1039EE();
extern void sub_1039EE();
// plna signatura: void sub_1039FD();
extern void sub_1039FD();
// plna signatura: void sub_103A0C();
extern void sub_103A0C();
// plna signatura: void sub_103A1B();
extern void sub_103A1B();
int sub_103A2D(void);
extern int sub_103A2D(void);
int sub_103A3F(void);
extern int sub_103A3F(void);
int sub_103A51(void);
extern int sub_103A51(void);
int sub_103A63(void);
extern int sub_103A63(void);
int sub_103A78(void);
extern int sub_103A78(void);
int sub_103A8D(void);
extern int sub_103A8D(void);
int sub_103AA2(void);
extern int sub_103AA2(void);
int sub_103AB7(void);
extern int sub_103AB7(void);
// plna signatura: int sub_103BB3(int a1, int a2);
extern int sub_103BB3();
// plna signatura: int PrintWrappedTextAltEx_103BC4( unsigned int a1, unsigned int a2, int a3, int a4, int a5);
extern int PrintWrappedTextAltEx_103BC4(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5);
// plna signatura: int sub_103BE2( unsigned int a1, unsigned int a2, int a3, int a4, int a5, int a6);
extern int sub_103BE2(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5, int a6);
// plna signatura: int sub_103C01(int result);
extern int sub_103C01();
// plna signatura: int sub_103C07(int result, int a2);
extern int sub_103C07();
// plna signatura: int sub_103C23(int result, int a2);
extern int sub_103C23();
// plna signatura: int sub_103C3F(int result, int a2);
extern int sub_103C3F();
// plna signatura: int sub_103C5B(int result, int a2);
extern int sub_103C5B();
// plna signatura: int sub_103C77(int result, int a2);
extern int sub_103C77();
// plna signatura: int sub_103C93(int result, int a2);
extern int sub_103C93();
// plna signatura: int MeasureTextHeightAlt_103CAF( int a1, int a2);
extern int MeasureTextHeightAlt_103CAF(int16_t a1, int a2);
// plna signatura: int MeasureWrappedTextHeight_103CD6( int a1, int a2, int a3);
extern int16_t MeasureWrappedTextHeight_103CD6(int16_t a1, int a2, int16_t a3);
// plna signatura: int16_t sub_103D0C();
extern int16_t sub_103D0C();
// plna signatura: int PrintWrappedTextAlt_103D53( unsigned int a1, unsigned int a2, int a3, int a4, int a5, int a6, int a7);
extern int PrintWrappedTextAlt_103D53(int16_t a1, int16_t a2, int16_t a3, int a4, uint8_t a5, int a6, uint8_t a7);
// plna signatura: int LayoutFormattedText_103F5D(int a1);
extern int LayoutFormattedText_103F5D();
// plna signatura: int sub_104141( int a1);
extern int sub_104141(uint8_t a1);
// full signature: char sub_1041BB();
extern char sub_1041BB();
// plna signatura: int sub_104292( int a1);
extern int sub_104292(uint8_t a1);
// plna signatura: char HandleTextFormatCode_1043B0( unsigned int a1, int a2, int a3, int a4);
extern char HandleTextFormatCode_1043B0(uint8_t a1, int a2, int a3, int a4);
// plna signatura: char sub_10465A();
extern char sub_10465A();
// plna signatura: int sub_1046CE();
extern int sub_1046CE();
// plna signatura: int sub_1046FF();
extern int sub_1046FF();
// plna signatura: void sub_10478C();
extern void sub_10478C();
type_text_line *sub_1047D5(void);
// plna signatura: int sub_10487F();
extern int sub_10487F();
// plna signatura: char sub_1048AC();
extern char sub_1048AC();
// plna signatura: char sub_1048FF();
extern char sub_1048FF();
// plna signatura: char sub_10494E( int a1);
extern char sub_10494E(int16_t a1);
type_text_font *sub_10499B(void);
// plna signatura: int sub_1049DB();
extern int sub_1049DB();
// plna signatura: char sub_104A24();
extern char sub_104A24();
// plna signatura: int sub_104B2F();
extern int sub_104B2F();
// plna signatura: unsigned int sub_104B6B(unsigned int result);
extern unsigned int sub_104B6B();
// plna signatura: char sub_104BD7();
extern char sub_104BD7();
// plna signatura: char sub_104C2C();
extern char sub_104C2C();
// plna signatura: int sub_104DE7();
extern int sub_104DE7();
// plna signatura: int sub_104F19();
extern int sub_104F19();
// plna signatura: int sub_104F6A( unsigned int a1);
extern int sub_104F6A(uint16_t a1);
// plna signatura: char sub_104FEB( unsigned int a1, int a2);
extern char sub_104FEB(int16_t a1, int a2);
// plna signatura: void sub_105089(int a1, int a2, int a3);
extern void sub_105089();
// plna signatura: char sub_1053DA( int a1, int a2);
extern char sub_1053DA();
// plna signatura: int sub_10541B( unsigned int a1, int a2, int a3);
extern int sub_10541B(uint16_t a1, int8_t a2, int a3);
// plna signatura: char sub_10544B(uint16_t *a1);
char sub_10544B(uint16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1054B7(int a1);
extern int sub_1054B7();
// plna signatura: int sub_1054E1(int a1);
extern int sub_1054E1();
// plna signatura: char sub_105508();
extern char sub_105508();
// plna signatura: void sub_105533();
extern void sub_105533();
// plna signatura: char sub_10599E(int *a1, _BYTE *a2);
char sub_10599E(int *a1, _BYTE *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_105A2C( int a1, unsigned int a2, int a3, int a4, int a5);
extern char sub_105A2C(int8_t a1, unsigned int a2, int8_t a5);
// plna signatura: char sub_105B24(int a1, int a2, int a3, int a4, int a5);
extern char sub_105B24();
// plna signatura: char sub_105BA0(int a1, int a2, int a3, int a4, int a5);
extern char sub_105BA0(char a1, int a2, int16_t a3, int8_t a4, int8_t a5);
// plna signatura: char sub_105BFB( int a1, int a2, int a3, int a4, int a5);
extern char sub_105BFB(char a1, int a2, int8_t a4, int8_t a5);
// plna signatura: char sub_105CA4(int a1, int a2, int a3, int a4, int a5);
extern char sub_105CA4(int a2, int8_t a5);
// plna signatura: char sub_105D74(int a1, int a2, int a3, int a4, int a5);
extern char sub_105D74(int a2, int a4, int8_t a5);
// plna signatura: char sub_105DAC(int a1, int a2, int a3, int a4, int a5);
extern char sub_105DAC(int a2, int a4, int8_t a5);
// plna signatura: char sub_105DEF(int a1, int a2, int a3, int a4, int a5);
extern char sub_105DEF(char a1, int a2, int16_t a3, int8_t a4, int8_t a5);
// plna signatura: char sub_105E99(int a1, int a2, int a3, int a4, int a5);
extern char sub_105E99(int a2, int8_t a5);
// plna signatura: void sub_105EDC(int a1, int a2, unsigned int a3, int a4, int a5);
extern long long j___clock(void);
extern char sub_105EDC(char a1, int a2, uint16_t a3, int8_t a4, int8_t a5);
// plna signatura: char sub_105F89(int a1, int a2, int a3, int a4, int a5);
extern char sub_105F89(char a1, int a2, int16_t a3, int8_t a4);
// plna signatura: void sub_105FE9( unsigned int a1);
extern void sub_105FE9(uint8_t a1);
// plna signatura: void sub_106053( int a1);
extern void sub_106053();
// plna signatura: void sub_106171();
extern void sub_106171();
// plna signatura: int sub_1067BB(int16_t *a1, int16_t *a2);
int sub_1067BB(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1067C4();
extern int sub_1067C4();
// plna signatura: char sub_1067F0();
extern char sub_1067F0();
// plna signatura: int sub_10683F();
extern int sub_10683F();
// plna signatura: int16_t sub_10688C( int result);
extern int16_t sub_10688C(int16_t result);
// plna signatura: int sub_1068F1();
extern int sub_1068F1();
// plna signatura: int sub_1069EE(int result, int a2);
extern int sub_1069EE();
// plna signatura: int16_t sub_106A6E();
extern int16_t sub_106A6E();
// plna signatura: char sub_106AF3();
extern char sub_106AF3();
// plna signatura: void InfoScreen_106CAC( int a1);
extern void InfoScreen_106CAC();
// plna signatura: int DrawIncomeBreakdown_10709A(int *a1, int a2, int a3);
int DrawIncomeBreakdown_10709A(int *a1, int a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *DrawIncomeChart_107214(int a1, int a2, int a3, int a4);
_DWORD *DrawIncomeChart_107214(int a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1075AB(int a1);
extern int sub_1075AB();
// plna signatura: void sub_10766E();
extern int16_t sub_10766E();
// plna signatura: int sub_1078A9(int a1);
extern int sub_1078A9();
// plna signatura: int sub_1078ED(int a1);
extern int sub_1078ED();
// plna signatura: void sub_10794C(int a1);
extern void sub_10794C(int16_t a1);
// plna signatura: unsigned int sub_107D5B(int a1, int a2, int a3);
extern unsigned int sub_107D5B(int a1, int16_t a2, int16_t a3);
// plna signatura: void sub_107DEA();
extern void sub_107DEA();
// plna signatura: int InfoHistoryGraphPage_107E95(int a1, int a2, int a3);
extern int16_t InfoHistoryGraphPage_107E95(int a1, int16_t a2);
// plna signatura: int sub_108029( unsigned int a1, unsigned int a2, unsigned int a3);
extern int sub_108029(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int InfoTechReviewPage_108057(int a1, int a2);
extern int16_t InfoTechReviewPage_108057(int a1, int16_t a2);
// plna signatura: int DrawTechReview_108073(int a1, int a2, int a3);
extern int DrawTechReview_108073(int a1, int16_t a2, int16_t a3);
// plna signatura: char DrawTechReviewHover_10852A();
extern char DrawTechReviewHover_10852A();
// plna signatura: void sub_108611(int a1, int a2, int a3);
extern void sub_108611(int a1, int a2, uint16_t a3);
// full signature: void sub_1086D6(int a1, int a2, int a3, int a4);
extern void sub_1086D6(int16_t a1, int16_t a2, uint16_t a3, int a4);
// plna signatura: char sub_1088A0( int a1, int a2, unsigned int a3);
extern char sub_1088A0();
// full signature: int InfoRaceStatisticsPage_1089C6(int a1, int a2);
extern int16_t InfoRaceStatisticsPage_1089C6(int a1, int16_t a2);
// plna signatura: int sub_108E63(int result, int a2, unsigned int a3);
extern int sub_108E63(int16_t result, int16_t a2, uint8_t a3);
// plna signatura: int sub_108EC3(int result, int a2, int a3, int a4);
extern int sub_108EC3(int result, int16_t a2, uint16_t a3, uint16_t a4);
// plna signatura: int sub_108F81(int a1, int a2);
extern int sub_108F81(int a1, int16_t a2);
// plna signatura: void InfoTurnSummaryPage_108F98(int a1, int a2);
extern int16_t InfoTurnSummaryPage_108F98(int a1, int16_t a2);   /* wave 178 */
// plna signatura: void sub_1092BD();
extern void sub_1092BD();
// plna signatura: void InfoReferencePage_109331(int a1, int a2);   /* vlna 123 */
extern int16_t InfoReferencePage_109331(int a1, int16_t a2);   /* wave 178 */
// plna signatura: void ReferenceCategoriesPage_1093CD(int a1, int a2);   /* vlna 123 */
extern int16_t ReferenceCategoriesPage_1093CD(int a1, int16_t a2);   /* wave 178 */   /* vlna 123 */
// plna signatura: void DrawReferenceCategoriesHover_1096D9();
extern void DrawReferenceCategoriesHover_1096D9();
// plna signatura: void ReferenceHowToPage_109762(int a1);
extern int16_t ReferenceHowToPage_109762();   /* wave 178 */
// plna signatura: void ReferenceCategoryPage_10988E(int a1);   /* vlna 123 */
extern int16_t ReferenceCategoryPage_10988E(int a1);   /* wave 178 */   /* vlna 123 */
// plna signatura: void DrawReferenceCategoryHover_109D25();
extern void DrawReferenceCategoryHover_109D25();
// plna signatura: void sub_109DB5(int a1, int16_t *a2);
void sub_109DB5(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_109E01(int16_t *a1);
int sub_109E01(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_109F9E(int16_t *a1, unsigned int a2);
void sub_109F9E(int16_t *a1, unsigned int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_109FBA(int a1);
extern int sub_109FBA();
// plna signatura: int sub_10A036( int a1);
extern int sub_10A036(int8_t a1);
// plna signatura: int16_t *sub_10A064(int16_t *result, int a2, unsigned int a3, unsigned int a4);
int16_t *sub_10A064(int16_t *result, int a2, uint8_t a3, uint8_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_10A0A7(int a1, int a2, int a3);
extern int16_t sub_10A0A7(int a1);
// plna signatura: void sub_10A188(int a1);
extern int16_t sub_10A188();
// plna signatura: void sub_10A21D(int a1, int a2);
extern void sub_10A21D();
// plna signatura: void sub_10A345(int a1, int a2);
extern void sub_10A345();
// plna signatura: void sub_10A3AD(int a1, int a2);
extern void sub_10A3AD();
// plna signatura: void sub_10A4A7(int a1);
extern void sub_10A4A7();
// plna signatura: int sub_10A4E2(int result);
extern int sub_10A4E2();
// plna signatura: char ScrollListNext_10A527(int a1);
extern char ScrollListNext_10A527();
// plna signatura: char ScrollListPrev_10A540(int a1);
extern char ScrollListPrev_10A540();
// plna signatura: void sub_10A554(int a1, int a2);
extern void sub_10A554();
// plna signatura: int sub_10A5A3(int a1, int a2);
extern int sub_10A5A3(int a1, int8_t a2);
// plna signatura: void sub_10A5E3(int a1, int a2);
extern void sub_10A5E3(int a1, int16_t a2);
// plna signatura: unsigned int sub_10A659(int a1);
extern unsigned int sub_10A659();
// plna signatura: int16_t sub_10A689(int a1, int a2, int a3);
extern int16_t sub_10A689(int a1, int16_t a2, int16_t a3);
// plna signatura: int DrawRaceRelations_10A6C0( int a1, int a2, char *a3);
int DrawRaceRelations_10A6C0( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void RacesScreen_10ACBA(int16_t *a1);
void RacesScreen_10ACBA(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_10BA3D(int a1, int a2);
extern void sub_10BA3D();
// plna signatura: _DWORD *LoadRacesScreenGraphics_10BD50(int a1);
_DWORD *LoadRacesScreenGraphics_10BD50(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_10BDED(int a1);
extern void sub_10BDED();
// plna signatura: void sub_10BFBD(int a1);
extern void sub_10BFBD();
// plna signatura: int sub_10C4E9( int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8, _WORD *a9);
int sub_10C4E9( int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8, _WORD *a9);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_10C670(int a1, int a2);
extern char sub_10C670(int a1, int16_t a2);
// plna signatura: char sub_10C7F6(int a1, int a2);
extern char sub_10C7F6(int a1, int16_t a2);
// plna signatura: int sub_10C88D(int16_t *a1);
int sub_10C88D(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawRacesScreen_10C8E0();
extern void DrawRacesScreen_10C8E0();
// plna signatura: int sub_10CBDF( int a1, int16_t *a2);
int sub_10CBDF( int16_t a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_10CC4D(int16_t *a1);
void sub_10CC4D(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_10CCC5(int a1);
extern void sub_10CCC5();
// plna signatura: void sub_10CD65(int a1, int16_t *a2);
void sub_10CD65(int a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_10CDC1(int a1);
extern int sub_10CDC1();
// plna signatura: int16_t sub_10CDD8(_WORD *a1);
int16_t sub_10CDD8(_WORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_10CE64(int a1, int a2, int a3, _WORD *a4, int a5);
int16_t sub_10CE64(int a1, int a2, uint16_t a3, _WORD *a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_10CEBE(int a1, int a2, unsigned int a3);
extern int16_t sub_10CEBE();
// plna signatura: int sub_10CEF6(int16_t *a1, int a2, int a3, int a4);
int16_t sub_10CEF6(int16_t *a1, int a2, uint8_t a3, int8_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_10CFD7(int a1);
extern void sub_10CFD7();
// plna signatura: int ShowTechStolen_10D041( int a1);
int ShowTechStolen_10D041(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: int ShowTechTaken_10D0DA(int64_t a1, int a2);
int ShowTechTaken_10D0DA(int16_t *a1, uint16_t a2, int16_t a3);   /* wave 182 */
// plna signatura: int ShowTechCaptured_10D167( int a1, int a2, int a3);
int ShowTechCaptured_10D167(int16_t a1, int16_t a2);   /* wave 182 */
// plna signatura: void ShowResearchCompleted_10D1FC( int a1);
extern void ShowResearchCompleted_10D1FC(int16_t a1);
// plna signatura: int16_t ShowTechBreakthrough_10D31C( int64_t a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, hr_int128_t a21, int64_t a22, int64_t a23, int a24, int a25);
void ShowTechBreakthrough_10D31C(char *a1, int16_t a2, int16_t *a3, char *a4);   /* wave 182 */
// plna signatura: int sub_10DA98(int a1, int a2, int a3, int a4);
extern int sub_10DA98(int16_t a2, int a3, int a4);
// plna signatura: void sub_10DB17(int a1, int a2, unsigned int a3);
extern void sub_10DB17(int16_t a1, int16_t a2, int16_t a3);
// plna signatura: int sub_10DB69(int a1, int16_t *a2);
int sub_10DB69(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t ChooseResearchScreen_10DBCE(int a1, int16_t *a2);
int16_t ChooseResearchScreen_10DBCE(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void ResearchScreen_10DC12(int a1, int a2, int a3, int16_t *a4);
void ResearchScreen_10DC12(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char DrawResearchScreen_10E4B2(int a1);
extern char DrawResearchScreen_10E4B2();
// plna signatura: int sub_10E563(int result, int a2);
extern int sub_10E563(int result, int16_t a2);
// plna signatura: int16_t *DrawResearchCategories_10E6C7(int a1, int a2, int a3, int16_t *a4);
int16_t *DrawResearchCategories_10E6C7(int a1, char a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawResearchCategoriesHover_10EC96();
extern void DrawResearchCategoriesHover_10EC96();
// plna signatura: void sub_10ECE2(int a1);
extern void sub_10ECE2();
// plna signatura: void sub_10ED00(int a1);
extern void sub_10ED00();
// plna signatura: int sub_10EE6F(int result);
extern int sub_10EE6F();
// plna signatura: int sub_10EF45(int a1, int a2);
extern int sub_10EF45(int a1, int16_t a2);
// plna signatura: void sub_10EFC3(int16_t *a1);
void sub_10EFC3(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void DrawResearchStatus_10F089();
int DrawResearchStatus_10F089(int a1, int a2);   /* vlna 144: dva registrove argumenty + navratova hodnota */
// plna signatura: void sub_10F409(int a1, _WORD **a2);
void sub_10F409(int a1, _WORD **a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_10F49B(int a1, unsigned int a2);
extern void sub_10F49B(int a1, uint16_t a2);
// plna signatura: void DrawResearchCost_10F62F(int a1, int a2);
extern void DrawResearchCost_10F62F(int16_t a2);
// plna signatura: char *GetResearchFieldName_10F772( int a1);
char *GetResearchFieldName_10F772( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *GetTechNameWithLevel_10F7A1( int a1, int a2);
char *GetTechNameWithLevel_10F7A1( int16_t a1, int16_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_10F884( int a1);
extern int sub_10F884();
// plna signatura: char sub_10F8B7( int a1);
extern char sub_10F8B7(int16_t a1);
// plna signatura: int sub_10F8ED( int a1);
extern int sub_10F8ED(int16_t a1);
// plna signatura: int sub_10F919(int result, int a2);
extern int sub_10F919(int result, int16_t a2);
// plna signatura: int sub_10F94B(int result, int a2, int a3, int a4);
extern int sub_10F94B(int result, int a2, int a3, int16_t a4);
// plna signatura: void sub_10F9E0( int a1, int a2);
extern void sub_10F9E0();
// plna signatura: int sub_10FA35(int result, int a2, unsigned int a3);
extern int sub_10FA35(int16_t result, int16_t a2, uint8_t a3);
// plna signatura: int sub_10FA95(int a1, int a2);
extern int sub_10FA95(int a1, int16_t a2);
// plna signatura: void DrawTurnSummaryScreen_10FAAC();
extern void DrawTurnSummaryScreen_10FAAC();
// plna signatura: int16_t TurnSummaryScreen_10FB02();
extern int16_t TurnSummaryScreen_10FB02();
// plna signatura: int16_t SaveInputContext_10FE41(int a1);
extern int16_t SaveInputContext_10FE41();
// plna signatura: int16_t RestoreInputContext_10FEC1(int a1);
extern int16_t RestoreInputContext_10FEC1();
// plna signatura: int sub_1101F0(int a1, int a2, int a3, int a4);
extern int sub_1101F0();
// plna signatura: int Beep_110AFC();
extern int Beep_110AFC();
// plna signatura: void MarkMemPoolReady_110B34();
extern void MarkMemPoolReady_110B34();
// plna signatura: int16_t IsMemPoolReady_110B5C();
extern int16_t IsMemPoolReady_110B5C();
/* PoolMemHeader / PoolMemType: see orion_structs.h */

// plna signatura: _DWORD *PoolAlloc_110B89(int a1, int a2);
extern PoolMemType* PoolAlloc_110B89(int size);
// plna signatura: int GetBlockRequestedSize_110C29(int a1);
extern int GetBlockRequestedSize_110C29();
// plna signatura: _DWORD *PoolAllocFallback_110C62(int a1, int a2);
extern PoolMemType *PoolAllocFallback_110C62(int size);
// plna signatura: _DWORD *AllocateFirstBlock_110CEE(int a1, int a2);
extern PoolMemType *AllocateFirstBlock_110CEE();   /* vlna 105: prototyp NEzapnut - port ma vlastni typ, viz definice v orion_part_18.c */
// plna signatura: _DWORD *AllocateNextBlock_110D3C(int a1, int a2);
extern PoolMemType *AllocateNextBlock_110D3C();   /* vlna 105: dtto */
// plna signatura: _DWORD *PoolRawAlloc_110DFE(int a1);
extern PoolMemType *PoolRawAlloc_110DFE();   /* vlna 105: dtto */
// plna signatura: int sub_110E36(int a1);
extern int sub_110E36();
// plna signatura: void PoolAllocAbort_110EC3(int a1, int a2);
extern void PoolAllocAbort_110EC3(int size);
// plna signatura: void AbortBlockTooSmall_110F3A(int a1, int a2, int a3);
extern void AbortBlockTooSmall_110F3A();
// plna signatura: unsigned int GetFreeMemoryKb_110F89();
extern unsigned int GetFreeMemoryKb_110F89();
// plna signatura: int GetLinearSpaceFree_110FE7();
extern int GetLinearSpaceFree_110FE7();
// plna signatura: int GetDosSpaceFree_111090();
extern int GetDosSpaceFree_111090();
// plna signatura: _DWORD *PoolAllocNoHeader_111131(int a1, int a2);
_DWORD *PoolAllocNoHeader_111131(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *TryAllocateFirstBlock_111188(int a1, int a2);
_DWORD *TryAllocateFirstBlock_111188(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *TryAllocateNextBlock_1111D6(int a1, int a2);
_DWORD *TryAllocateNextBlock_1111D6(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *SaveBlockUsage_11127C(int a1);
_DWORD *SaveBlockUsage_11127C(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *RestoreBlockUsage_1112B4(int a1);
_DWORD *RestoreBlockUsage_1112B4(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int MarkBlock_1112EC(PoolMemType *a1);
_DWORD *ReleaseBlock_1113CC(PoolMemType *a1);
int GetRemainingBlockSpace_111499(PoolMemType *a1);
// plna signatura: int FindMoxSetPath_1114D7(_BYTE *a1, _BYTE *a2);
int FindMoxSetPath_1114D7(_BYTE *a1, _BYTE *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetFileSize_111610(int a1);
extern int GetFileSize_111610();
// plna signatura: int *GetFileDateTime_111660(int a1);
int *GetFileDateTime_111660(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetFreeDiskSpace_111763();
extern int GetFreeDiskSpace_111763();
// plna signatura: int DeleteFile_1117BF(int a1);
extern int DeleteFile_1117BF();
// plna signatura: bool FileExists_11181C(int a1);
extern bool FileExists_11181C();
// plna signatura: int SetSoundLbxName_11190B(int a1);
extern int SetSoundLbxName_11190B();
// plna signatura: int SetMusicLbxName_111932(int a1);
extern int SetMusicLbxName_111932();
// plna signatura: int SelectResourceModule_111959(int a1);
extern int SelectResourceModule_111959();
// plna signatura: int sub_1119BE(int a1);
extern int sub_1119BE();
// plna signatura: int sub_111A82();
extern int sub_111A82();
// plna signatura: void sub_111ACD();
extern void sub_111ACD();
// plna signatura: int sub_111AE2();
extern int sub_111AE2();
// plna signatura: int sub_111B77();
extern int sub_111B77();
// plna signatura: int sub_111BD6();
extern int sub_111BD6();
// plna signatura: int sub_111CA3();
extern int sub_111CA3();
// plna signatura: int sub_111D70( int a1, int a2, int a3);
extern int sub_111D70(uint8_t a1, int a2, int a3);
// plna signatura: void sub_111F3E();
extern void sub_111F3E();
// plna signatura: int sub_11215B();
extern int sub_11215B();
// plna signatura: int sub_1121BA();
extern int sub_1121BA();
// plna signatura: void EnableSoundFx_112269();
extern void EnableSoundFx_112269();
// plna signatura: int DisableSoundFx_11229C();
extern int DisableSoundFx_11229C();
// plna signatura: int sub_1122C0(int a1);
extern int sub_1122C0();
// plna signatura: int sub_112399(int a1);
extern int sub_112399();
// plna signatura: int sub_112656();
extern int sub_112656();
// plna signatura: char sub_112686(int a1);
extern char sub_112686();
// plna signatura: void sub_11275E(int a1);
extern void sub_11275E();
// plna signatura: int StopSoundFx_1127A3(int result);
extern int StopSoundFx_1127A3();
// plna signatura: int StopAllSoundFx_112816();
extern int StopAllSoundFx_112816();
// plna signatura: void sub_112857(int a1);
extern void sub_112857();
// plna signatura: int sub_1128A9();
extern int sub_1128A9();
// plna signatura: int sub_1128EA(int a1);
extern int sub_1128EA();
// plna signatura: int sub_11299D(int a1);
extern int sub_11299D();
// plna signatura: void sub_1129FA(int a1, int a2);
extern void sub_1129FA();
// plna signatura: char sub_112A5C(int a1);
extern char sub_112A5C();
// plna signatura: int sub_112B06(int a1);
extern int sub_112B06();
// plna signatura: void sub_112B5C(int a1, int a2);
extern void sub_112B5C();
// plna signatura: char sub_112BBE(int a1);
extern char sub_112BBE();
// plna signatura: void sub_112C29(int a1, int a2);
extern void sub_112C29();
// plna signatura: int sub_112C96(int result, int a2);
extern int sub_112C96();
// plna signatura: void sub_112CD9(int a1, int a2);
extern void sub_112CD9();
// plna signatura: void EnableMidiMusic_112D4F();
extern void EnableMidiMusic_112D4F();
// plna signatura: void DisableMidiMusic_112D82();
extern void DisableMidiMusic_112D82();
// plna signatura: void sub_112DA6(int a1);
extern void sub_112DA6();
// plna signatura: void sub_112E0F(int a1);
extern void sub_112E0F();
// plna signatura: void sub_112FD4();
extern void sub_112FD4();
// plna signatura: void sub_113000();
extern void sub_113000();
// plna signatura: unsigned int sub_11302C(unsigned int result);
extern unsigned int sub_11302C();
// plna signatura: int sub_11307E();
extern int sub_11307E();
// plna signatura: void sub_1130BB(int a1);
extern void sub_1130BB();
// plna signatura: int sub_1130F0(int result);
extern int sub_1130F0();
// plna signatura: int sub_11312B(int result);
extern int sub_11312B();
// plna signatura: bool sub_113166();
extern bool sub_113166();
// plna signatura: void sub_1131BB(int a1);
extern void sub_1131BB();
// plna signatura: int sub_1131F0(int a1, int a2);
extern int sub_1131F0();
// plna signatura: int sub_113475(char *a1, int a2);
int sub_113475(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1136CA(int result);
extern int sub_1136CA();
// plna signatura: int SetStreamLbxName_1136EC(_BYTE *a1);
int SetStreamLbxName_1136EC(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int PlayStreamMusic_113765(int a1, int a2);
extern int PlayStreamMusic_113765();
// plna signatura: int PlayStreamMusicDefaultVolume_113A20(int a1);
extern int PlayStreamMusicDefaultVolume_113A20();
// plna signatura: int StopStreamMusic_113A4E();
extern int StopStreamMusic_113A4E();
// plna signatura: void SetStreamMusicSampleVolume_113AF2(int a1);
extern void SetStreamMusicSampleVolume_113AF2();
// plna signatura: int GetStreamMusicSampleVolume_113B56();
extern int GetStreamMusicSampleVolume_113B56();
// plna signatura: int SetStreamMusicLoops_113BAC(int result);
extern int SetStreamMusicLoops_113BAC();
// plna signatura: bool sub_113BCE();
extern bool sub_113BCE();
// plna signatura: int FadeOutStreamMusic_113C28(int result);
extern int FadeOutStreamMusic_113C28();
// plna signatura: unsigned int SetStreamMusicVolume_113C6B(unsigned int result);
extern unsigned int SetStreamMusicVolume_113C6B();
// plna signatura: int GetStreamMusicVolume_113C9B();
extern int GetStreamMusicVolume_113C9B();
// plna signatura: int FadeInStreamMusic_113CBD(int result);
extern int FadeInStreamMusic_113CBD();
// plna signatura: void EnableStreamMusic_113CFB();
extern void EnableStreamMusic_113CFB();
// plna signatura: int DisableStreamMusic_113D23();
extern int DisableStreamMusic_113D23();
// plna signatura: void RunGameAndExit_113D47(int a1, _BYTE *a2);
// vlna 13: ODEBRAN - funkce se normalne vraci (viz orion_part_18.c)
extern void RunGameAndExit_113D47(int16_t a1, _BYTE *a2);
// plna signatura: int ShutdownSystems_113DBD();
extern int ShutdownSystems_113DBD();
// plna signatura: int sub_113E08(int a1, int a2);
extern int sub_113E08();
// plna signatura: int16_t GetFieldCount_113E65();
extern int16_t GetFieldCount_113E65();
// plna signatura: void sub_113E92();
extern void sub_113E92();
// plna signatura: void sub_113EE2();
extern void sub_113EE2();
// plna signatura: void sub_113F0A();
extern void sub_113F0A();
// plna signatura: int16_t sub_113F32();
extern int16_t sub_113F32();
// plna signatura: int16_t sub_113F5F();
extern int16_t sub_113F5F();
// plna signatura: int16_t sub_113F8C();
extern int16_t sub_113F8C();
// plna signatura: int GetFieldUnderMouse_113FB9();
extern int GetFieldUnderMouse_113FB9();
// plna signatura: char *GetHoverField_114177();
char *GetHoverField_114177();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int AddHiddenField_11438B( int a1, int a2, int a3, int a4, _BYTE *a5, int a6);
unsigned int AddHiddenField_11438B( int16_t a1, int16_t a2, int a3, int16_t a4, _BYTE *a5, uint16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AddCircleField_1146FD( int a1, int a2, int a3, _BYTE *a4, int a5);
int AddCircleField_1146FD( int a1, int a2, int a3, _BYTE *a4, uint16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AddHiddenFieldClipped_114A00( int a1, int a2, int a3, int a4, _BYTE *a5, int a6);
int16_t AddHiddenFieldClipped_114A00( int16_t a1, int16_t a2, int a3, int16_t a4, _BYTE *a5, uint16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int AddHotKey_114C72(_BYTE *a1, int a2);
unsigned int AddHotKey_114C72(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_114DCA( int a1, int a2, int a3, int a4, int a5, int a6, int64_t a7, int a8);
extern unsigned int sub_114DCA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int64_t a7, uint16_t a8);
// plna signatura: unsigned int InitPictureField_114FBA( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6);
unsigned int InitPictureField_114FBA( int16_t a1, int16_t a2, int a3, _WORD *a4, _BYTE *a5, uint16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *AddButtonField_1151B0( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6);
char *AddButtonField_1151B0( int16_t a1, int16_t a2, int a3, _WORD *a4, _BYTE *a5, int16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AddToggleButtonField_11523B( int a1, int a2, int a3, _WORD *a4, int a5, _BYTE *a6, int a7);
int AddToggleButtonField_11523B( int16_t a1, int16_t a2, int a3, _WORD *a4, int a5, _BYTE *a6, int16_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AddLockableButtonField_1152DF( int a1, int a2, int a3, _WORD *a4, int a5, _BYTE *a6, int a7);
int16_t AddLockableButtonField_1152DF( int16_t a1, int16_t a2, int a3, _WORD *a4, int a5, _BYTE *a6, int16_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AddMultiButtonField_115383( int a1, int a2, int a3, _WORD *a4, int a5, int a6, _BYTE *a7, int a8);
int AddMultiButtonField_115383( int16_t a1, int16_t a2, int a3, _WORD *a4, int a5, int16_t a6, _BYTE *a7, int16_t a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_115478( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, _BYTE *a10, int a11);
unsigned int sub_115478( int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint16_t a5, int16_t a6, int a7, int a8, int a9, _BYTE *a10, uint16_t a11);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1156E2( int a1);
extern int sub_1156E2(int16_t a1);
// plna signatura: char *sub_115994( int a1);
char *sub_115994( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_115AC0( int a1);
char *sub_115AC0( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_115BEA( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
char *sub_115BEA( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6, uint16_t a7, int a8, uint16_t a9, uint16_t a10);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_115E3B( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, _BYTE *a10, int a11);
char *sub_115E3B( int16_t a1, int16_t a2, int16_t a3, int a4, uint16_t a5, uint16_t a6, int16_t a7, int16_t a8, int a9, _BYTE *a10, uint16_t a11);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1160AE(int a1);
extern int16_t sub_1160AE(int16_t a1);
// plna signatura: int sub_1166F5(int a1, int a2);
extern int sub_1166F5();
// plna signatura: int16_t sub_117174( int a1);
extern int16_t sub_117174(uint16_t a1);
// plna signatura: int GetInput_1171AB(int a1, int a2, int a3, int a4);
extern int GetInput_1171AB();
// plna signatura: int16_t sub_117262();
extern int16_t sub_117262();
// plna signatura: void sub_1172B0(int a1, int a2);
extern void sub_1172B0();
// plna signatura: void sub_1172D4();
extern void sub_1172D4();
// plna signatura: void sub_1172FC();
extern void sub_1172FC();
// plna signatura: char *sub_117324( int a1);
char *sub_117324( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1173DC( int a1);
extern int16_t sub_1173DC(int16_t a1);
// plna signatura: int sub_117493();
extern int sub_117493();
// plna signatura: int sub_1174CB();
extern int sub_1174CB();
// plna signatura: int16_t sub_118FD4( int result, int a2, int a3);
extern int16_t sub_118FD4(int16_t result, int16_t a2, int a3);
// plna signatura: int sub_11919E(int result);
extern int sub_11919E();
int AssignAutoFunction_1191CA(int (*a1)(void), int a2);
// plna signatura: int SaveAutoFunction_119226();
extern int SaveAutoFunction_119226();
// plna signatura: int RestoreAutoFunction_11924F();
extern int RestoreAutoFunction_11924F();
// plna signatura: void DeactivateAutoFunction_119281();
extern void DeactivateAutoFunction_119281();
// plna signatura: void ActivateAutoFunction_1192A9();
extern void ActivateAutoFunction_1192A9();
// plna signatura: int CallAutoFunction_1192D1();
extern int CallAutoFunction_1192D1();
// plna signatura: int sub_119300();
extern int sub_119300();
// plna signatura: int sub_119325();
extern int sub_119325();
// plna signatura: int sub_1193A0();
extern int sub_1193A0();
// plna signatura: int16_t RestoreFieldCount_119400( int a1);
extern int16_t RestoreFieldCount_119400(int16_t a1);
// plna signatura: int16_t sub_119441();
extern int16_t sub_119441();
// plna signatura: int16_t sub_11946A( int result);
extern int16_t sub_11946A(int16_t result);
// plna signatura: int16_t sub_1194C4();
extern int16_t sub_1194C4();
// plna signatura: void sub_1194F6();
extern void sub_1194F6();
// plna signatura: int16_t ClearKeyboardBuffer_11951E();
extern int16_t ClearKeyboardBuffer_11951E();
// plna signatura: int SetHelpList_1196B8(int a1, int a2);
extern int SetHelpList_1196B8();
// plna signatura: void DeactivateHelpList_1196F7();
extern void DeactivateHelpList_1196F7();
// plna signatura: int sub_119732();
extern int sub_119732();
// plna signatura: int16_t SaveFieldState_119861();
extern int16_t SaveFieldState_119861();
// plna signatura: void *RestoreFieldState_1198F9();
void *RestoreFieldState_1198F9();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_119D61( int a1, int a2, int a3);
extern int sub_119D61(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_11A2C8();
extern int sub_11A2C8();
// plna signatura: int sub_11A558();
extern int sub_11A558();
// plna signatura: int sub_11A5D0( int a1, int a2);
extern int sub_11A5D0(int16_t a1, int16_t a2);
// plna signatura: char sub_11A6C4( int a1, int a2, int16_t *a3, _BYTE *a4, _BYTE *a5);
char sub_11A6C4( int16_t a1, int16_t a2, int16_t *a3, _BYTE *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_11A7B9();
extern int sub_11A7B9();
// plna signatura: int sub_11A92E( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, _BYTE *a9, int a10);
int sub_11A92E( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6, int16_t a7, uint16_t a8, _BYTE *a9, uint16_t a10);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_11AB8A( int a1);
extern char sub_11AB8A(int16_t a1);
// plna signatura: int sub_11ADB4(int a1, int a2);
extern int16_t sub_11ADB4();
// plna signatura: int sub_11AEF7();
extern int sub_11AEF7();
// plna signatura: int sub_11AF64( int a1);
extern int16_t sub_11AF64(int16_t a1);
// plna signatura: int16_t sub_11B05A(char *a1, int a2);
int16_t sub_11B05A(char *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t ClearFields_11C2F0();
extern int16_t ClearFields_11C2F0();
// plna signatura: char sub_11C358( int a1, int a2, int a3);
extern char sub_11C358(int a1, int a2, uint8_t a3);
// plna signatura: int sub_11C3C5( int a1, int a2, int a3, int16_t *a4, _BYTE *a5, int a6);
int16_t sub_11C3C5( int16_t a1, int a2, int a3, int16_t *a4, _BYTE *a5, uint16_t a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int RunListMenu_11C4C1( int a1, int a2, int a3, int a4, _BYTE *a5, int a6, int16_t *a7, int a8, int a9, int64_t a10, int a11, int a12, int a13);
int RunListMenu_11C4C1( int16_t a1, int16_t a2, int16_t a3, int a4, _BYTE *a5, int a6, int16_t *a7, int a8, int16_t a9, int64_t a10, int a11, int a12, int a13);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_11C817();
extern void sub_11C817();
// plna signatura: char *sub_11C83D( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int64_t a9, int a10, int a11, _BYTE *a12, int a13);
char *sub_11C83D( int16_t a1, int16_t a2, int16_t a3, int a4, uint16_t a5, int a6, int16_t a7, int16_t a8, int64_t a9, int a10, _BYTE *a12);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_11CACE(int16_t *a1);
int sub_11CACE(int16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_11CEF5(int a1, int a2, int a3, int a4);
extern int sub_11CEF5();
// plna signatura: int sub_11E718();
extern int sub_11E718();
// plna signatura: int sub_1203E4();
extern int sub_1203E4();
// plna signatura: int16_t sub_120486(int a1);
extern int16_t sub_120486();
// plna signatura: int sub_120526(int a1);
extern int sub_120526();
// plna signatura: int LoadPalette_1205E6( int a1, int a2, int a3);
extern int LoadPalette_1205E6();
int GetStringWidth_12066F(const char *a1);
// plna signatura: int16_t sub_120705(int a1, int a2);
extern int16_t sub_120705();
// plna signatura: int16_t sub_120940(int a1, int a2);
extern int16_t sub_120940();
int SetFontStyle_120BB5(int a1, const void *a2);
int SetFontStyleShadow_120CCB(int16_t a1, const void *a2);
int sub_120D05(int16_t a1, const void *a2);
int SetFontStyleOutline_120D79(int16_t a1, const void *a2);
int sub_120DB3(int16_t a1, const void *a2);
// plna signatura: int SetFontEffectColors_120DED( int a1, int a2);
extern int SetFontEffectColors_120DED(int16_t a1, int a2);
// plna signatura: int SetFontLineSpacing_120E24(int a1);
extern int SetFontLineSpacing_120E24();
// plna signatura: char sub_120E60( int result);
extern char sub_120E60(char result);
// plna signatura: int16_t SetFontCharSpacing_120E8C( int result);
extern int16_t SetFontCharSpacing_120E8C(int16_t result);
// plna signatura: int SetFontColors2_120EB9(int result);
extern int SetFontColors2_120EB9();
// plna signatura: int SetFontColors3_120F07(int result);
extern int SetFontColors3_120F07();
// plna signatura: char sub_120F55( int result);
extern char sub_120F55(char result);
// plna signatura: int PrintNumber_12102B(int a1, int a2, int a3, int a4);
extern int PrintNumber_12102B(int16_t a1, int16_t a2, int a3, int a4);
int PrintRight_1210B7(int16_t a1, int16_t a2, const char *a3);
int PrintCentered_1210FD(int16_t a1, int16_t a2, const char *a3);
// plna signatura: int PrintNumberRight_121153(int a1, int a2, int a3, int a4);
extern int PrintNumberRight_121153(int16_t a1, int16_t a2, int a3, int a4);
// plna signatura: int PrintNumberCentered_121199(int a1, int a2, int a3, int a4);
extern int PrintNumberCentered_121199(int16_t a1, int16_t a2, int a3, int a4);
// plna signatura: int sub_12126B( int a1, int a2, int a3, int a4);
extern int sub_12126B(int16_t a1, int16_t a2, int a3, int a4);
int Print_1212B3(int16_t a1, int16_t a2, const char *a3);
int PrintDisplay_1212EB(int16_t a1, int16_t a2, const char *a3, int16_t a4);
unsigned int sub_121814(uint16_t a1, uint16_t a2, const char *a3, int16_t a4, int16_t a5);
// plna signatura: int UseFontColors1_121B40();
extern int UseFontColors1_121B40();
// plna signatura: int UseFontColors2_121B8C();
extern int UseFontColors2_121B8C();
// plna signatura: int UseFontColors3_121BD8();
extern int UseFontColors3_121BD8();
// plna signatura: int16_t sub_121C24(int a1, int a2, int a3, int a4);
extern int16_t sub_121C24(int a1, int16_t a2, int a3, int a4);
// plna signatura: int16_t DebugPrint_121CE5( int a1, int a2, int a3);
extern int16_t DebugPrint_121CE5(int a1, int16_t a2, int a3);
// plna signatura: int16_t sub_121D19(int a1, int a2, int a3, int a4);
extern int16_t sub_121D19(int a1, int16_t a2, int a3, int a4);
// plna signatura: int DrawChar_121DEB(int a1, int a2, unsigned int a3);
extern int16_t DrawChar_121DEB(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_121E85(int a1, int a2, unsigned int a3);
extern int16_t sub_121E85(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int16_t DebugPrintAt_121F7B( int a1, int a2, int a3);
extern int16_t DebugPrintAt_121F7B(int a1, int16_t a2, int a3);
// plna signatura: int FindBrightestColor_122119();
extern int FindBrightestColor_122119();
// plna signatura: int16_t GetFontIndex_122201();
extern int16_t GetFontIndex_122201();
// plna signatura: char *GetFontColors_12222E();
char *GetFontColors_12222E();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t GetFontHeight_122259();
extern int16_t GetFontHeight_122259();
// plna signatura: int16_t sub_122286();
extern int16_t sub_122286();
// plna signatura: char *sub_1222B3();
char *sub_1222B3();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_1222DE();
char *sub_1222DE();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_122309(uint16_t a1, int16_t a2, const char *a3, int16_t a4, int16_t a5);
// plna signatura: int sub_12260F(int a1, int a2, unsigned int a3);
extern int16_t sub_12260F(int16_t a1, int16_t a2, int8_t a3);
// plna signatura: int sub_1227EC(int a1, int a2, unsigned int a3, int a4, int a5, int a6, int a7);
extern int sub_1227EC(int16_t a1, int16_t a2, int8_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
// plna signatura: char PrintToBitmapRight_12297B( int a1, int a2, int a3, int a4);
extern char PrintToBitmapRight_12297B(int16_t a1, int16_t a2, int a3, int a4);
// plna signatura: char PrintToBitmapCentered_1229C5( int a1, int a2, int a3, int a4);
extern char PrintToBitmapCentered_1229C5(int16_t a1, int16_t a2, int a3, int a4);
// plna signatura: char sub_122A1F( int a1, int a2, int a3, int a4, int a5);
extern char sub_122A1F(int16_t a1, int16_t a2, int a3, int16_t a4, int a5);
char PrintToBitmap_122A6E(int16_t a1, int16_t a2, const char *a3, type_flic_header *a4);
char PrintToBitmapDisplay_122AAB(int16_t a1, int16_t a2, const char *a3, int16_t a4, type_flic_header *a5);
char sub_122D8A(int a1, int a2, const char *a3, int16_t a4, int16_t a5, int16_t *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_123070(int a1, int a2, unsigned int a3, int16_t *a4);
int sub_123070(int a1, int16_t a2, int8_t a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1231B1( int a1, int a2, unsigned int a3, int a4, int a5, int a6, int a7, int16_t *a8);
int sub_1231B1( int16_t a1, int16_t a2, int8_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t *a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_123387( int result);
extern int16_t sub_123387(int16_t result);
// plna signatura: int GetMouseSensitivity_1233B4();
extern int GetMouseSensitivity_1233B4();
// plna signatura: int RestoreMouseSensitivity_123437();
extern int RestoreMouseSensitivity_123437();
// plna signatura: void InitMouse_123491();
extern void InitMouse_123491();
// plna signatura: void MouseIsr_1236D1(int a1_eventMask, int a2_buttons, int a3_x, int a4_y);
extern void MouseIsr_1236D1(int a1_eventMask, int16_t a2_buttons, int16_t a3_x, uint16_t a4_y);
// plna signatura: void InstallMouseHandler_1237F3();
extern void InstallMouseHandler_1237F3();
// plna signatura: void SetMouseHandlerMoveButtons_12386C();
extern void SetMouseHandlerMoveButtons_12386C();
// plna signatura: void SetMouseHandlerMove_123926();
extern void SetMouseHandlerMove_123926();
// plna signatura: void sub_1239E0();
extern void sub_1239E0();
// plna signatura: void sub_123A08();
extern void sub_123A08();
// plna signatura: int16_t sub_123A30();
extern int16_t sub_123A30();
// plna signatura: int16_t sub_123A64();
extern int16_t sub_123A64();
// plna signatura: int16_t GetMouseX_123ABA();
extern int16_t GetMouseX_123ABA();
// plna signatura: int16_t GetMouseY_123AE7();
extern int16_t GetMouseY_123AE7();
// plna signatura: void SetMousePosition_123B14( int a1, int a2);
extern void SetMousePosition_123B14(uint16_t a1, uint16_t a2);
// plna signatura: void SetMouseDriverPosition_123B58( int a1, int a2);
extern void SetMouseDriverPosition_123B58(uint16_t a1, uint16_t a2);
// plna signatura: int16_t GetClickX_123BC1();
extern int16_t GetClickX_123BC1();
// plna signatura: int16_t GetClickY_123BEE();
extern int16_t GetClickY_123BEE();
// plna signatura: int16_t sub_123C1B();
extern int16_t sub_123C1B();
// plna signatura: int16_t sub_123C48();
extern int16_t sub_123C48();
// plna signatura: int16_t sub_123C84();
extern int16_t sub_123C84();
// plna signatura: int16_t sub_123D53();
extern int16_t sub_123D53();
// plna signatura: void ShutdownMouse_123DD9();
extern void ShutdownMouse_123DD9();
int16_t SetMouseList_123E6C(type_mouse_region *a1, uint16_t a2);
// plna signatura: int16_t FindMouseRegion_123EA7();
extern int16_t FindMouseRegion_123EA7();
// plna signatura: int sub_123FFB();
extern int sub_123FFB();
// plna signatura: int sub_124039();
extern int sub_124039();
// plna signatura: int16_t GetMouseButtons_124075();
extern int16_t GetMouseButtons_124075();
// plna signatura: int WaitMouseRelease_124105();
extern int WaitMouseRelease_124105();
// plna signatura: int sub_12435C();
extern int sub_12435C();
// plna signatura: int sub_12439D();
extern int sub_12439D();
// plna signatura: unsigned int Random_1247A0(unsigned int a1);
extern unsigned int Random_1247A0();
// plna signatura: int SetRandomSeed_124820(int result);
extern int SetRandomSeed_124820();
// plna signatura: int GetRandomSeed_12484C();
extern int GetRandomSeed_12484C();
// plna signatura: int RandomizeSeedFromTime_124878();
extern int RandomizeSeedFromTime_124878();
// plna signatura: int16_t SetVideoMode_1248AB( int a1);
extern int16_t SetVideoMode_1248AB(int16_t a1);
// plna signatura: char GetDrawPage_124AA2();
extern char GetDrawPage_124AA2();
// plna signatura: int SetTextMode_124ACE();
extern int SetTextMode_124ACE();
// plna signatura: void sub_124B65();
extern void sub_124B65();
// plna signatura: int16_t sub_124B98();
extern int16_t sub_124B98();
// plna signatura: int sub_124BCF();
extern int sub_124BCF();
// plna signatura: void sub_124C08();
extern void sub_124C08();
// plna signatura: int16_t sub_124C3B();
extern int16_t sub_124C3B();
// plna signatura: void sub_124C9B();
extern void sub_124C9B();
// plna signatura: void sub_124CCE();
extern void sub_124CCE();
// plna signatura: int SetPageOff_124D41();
extern int SetPageOff_124D41();
// plna signatura: int SetPageBack_124D7A();
extern int SetPageBack_124D7A();
// plna signatura: void *CopyOffToBack_124DEC();
void *CopyOffToBack_124DEC();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *CopyBackToOff_124E36();
void *CopyBackToOff_124E36();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_124E80(int a1, int a2, int a3, int a4);
extern int sub_124E80(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int TogglePages_124ECB();
extern int TogglePages_124ECB();
// plna signatura: int sub_125064(int a1);
extern int sub_125064();
// plna signatura: int sub_1252C2();
extern int16_t sub_1252C2();
// plna signatura: void sub_125300();
extern void sub_125300();
// plna signatura: int AllocScreenBuffers_12537D(int a1, int a2);
extern int AllocScreenBuffers_12537D();
// plna signatura: int sub_12542A();
extern int16_t sub_12542A();
// plna signatura: int sub_1254C0();
extern int16_t sub_1254C0();
// plna signatura: void *CopyOffPageToVideo_1255DF();
void *CopyOffPageToVideo_1255DF();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_12567F();
_DWORD *sub_12567F();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *sub_125814();
void *sub_125814();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_125CE1();
extern int sub_125CE1();
// plna signatura: int sub_125D18();
extern int sub_125D18();
// plna signatura: int sub_125D4F();
extern int sub_125D4F();
// plna signatura: int sub_125E13(int a1, int a2);
extern int sub_125E13();
// plna signatura: int sub_125FFB(int a1, int a2, int a3);
extern int sub_125FFB();
// plna signatura: int sub_126224( int a1, int a2, int a3, int a4);
extern int sub_126224(int16_t a1, int16_t a2, int16_t a3, int a4);
// plna signatura: int sub_1263FF();
extern int sub_1263FF();
// plna signatura: int sub_12641A();
extern int sub_12641A();
// plna signatura: void ExitWithMemoryInfo_12643D(int a1, int a2);
extern void ExitWithMemoryInfo_12643D();
// plna signatura: void ExitWithMessage_126487(char *a1, int a2);
void ExitWithMessage_126487(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *LbxLoad_126ABD(int a1, int a2);
_DWORD *LbxLoad_126ABD(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_DWORD *LbxReload_126AFD(const char *a1, int a2, PoolMemType *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_DWORD *LbxReloadNext_126B42(const char *a1, int a2, PoolMemType *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_DWORD *LbxReloadRecords_126BDD(const char *a1, int a2, PoolMemType *a3, unsigned int a4, unsigned int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_DWORD *LbxReloadNextRecords_126C37(const char *a1, int a2, PoolMemType *a3, unsigned int a4, unsigned int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_DWORD *LbxLoadRecordsTo_126C91(const char *a1, int a2, void *a3, unsigned int a4, unsigned int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_DWORD *LbxLoadEntry_126CEB(const char *a1, int a2, void *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
_DWORD *sub_126F3B(const char *a1, int a2, void *a3, int a4, unsigned int a5, unsigned int a6, int a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_127233(const char *a1, int a2, int a4);
void LbxError_1273DC(const char *a1, unsigned int a2, int a3, int a4);
// plna signatura: int sub_127593(int a1);
extern int sub_127593();
// plna signatura: int sub_12760B(char *a1);
int sub_12760B(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int MemSet_127678(char *a1, unsigned int result, int a3);
unsigned int MemSet_127678(char *a1, unsigned int result, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *MemCopyAligned_1276AE(void *result, void *a2, unsigned int a3);
void *MemCopyAligned_1276AE(void *result, void *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *MemCopyDwords_1276BD(void *result, void *a2, int a3);
void *MemCopyDwords_1276BD(void *result, void *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int GetBit_1276F0(const uint8_t *a1, unsigned int a2);
int SetBit_127712(uint8_t *a1, unsigned int a2);
int ClearBit_12772A(uint8_t *a1, unsigned int a2);
// plna signatura: unsigned int MemClear_127776(_BYTE *a1, unsigned int result);
unsigned int MemClear_127776(_BYTE *a1, unsigned int result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *MemCopy_12779E(_BYTE *result, _BYTE *a2, unsigned int a3);
_BYTE *MemCopy_12779E(_BYTE *result, _BYTE *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void MemSwap_1277DE(void *a1, void *a2, unsigned int a3);   /* vlna 152 */
extern void MemSwap_1277DE();   /* vlna 152: prohozeni a3 bajtu mezi a1 a a2 */
// plna signatura: int DetectWindows_127880();
extern int DetectWindows_127880();
// plna signatura: int sub_1278A3();
extern int sub_1278A3();
// plna signatura: int sub_127969();
extern int sub_127969();
// plna signatura: _DWORD *sub_1279AF(int a1, int a2);
_DWORD *sub_1279AF(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int LbxCacheLoad_127C27(const char *a1, int a2, PoolMemType *a3);
_DWORD *sub_12816C(const char *a1, int a2, void *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12857C(int a1, int a2, int *a3, _DWORD *a4, int a5);
int sub_12857C(int a1, int a2, int *a3, _DWORD *a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1286BB(int *a1, _DWORD *a2);
int sub_1286BB(int *a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int SetWindow_128AB6( int a1, int a2, int a3, int a4);
extern int SetWindow_128AB6(int16_t a1, int16_t a2, int16_t a3, int a4);
// plna signatura: int16_t SaveWindow_128B49();
extern int16_t SaveWindow_128B49();
// plna signatura: int16_t RestoreWindow_128B98();
extern int16_t RestoreWindow_128B98();
// plna signatura: int16_t ResetWindow_128BE7();
extern int16_t ResetWindow_128BE7();
// plna signatura: char Fill_128C32(int a1, int a2, int a3, int a4, int a5);
extern char Fill_128C32(int a1, int a2, int a3, int a4, int16_t a5);
// plna signatura: char sub_128EDE( int a1, int a2, int a3, int a4, int a5, int a6);
extern char sub_128EDE(int a1, int a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
// plna signatura: int sub_129130(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern int sub_129130(int a1, int a2, int a3, int a4, int16_t a5, int16_t a6, int16_t a7);
// plna signatura: char sub_129399(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern char sub_129399(int a1, int a2, int a3, int a4, int a5, int16_t a6, int16_t a7);
// plna signatura: char PutPixel_12972D( int a1, int a2, int a3);
extern char PutPixel_12972D(int a1, int a2, uint8_t a3);
// plna signatura: int DrawFrame_1297C3( int a1, int a2, int a3, int a4, int a5, int a6);
extern int DrawFrame_1297C3(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, uint8_t a6);
// plna signatura: char ShadeRect_1298DE( int a1, int a2, int a3, int a4);
extern char ShadeRect_1298DE(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: char RemapRect_12991D(int a1, int a2, int a3, int a4, int a5);
extern char RemapRect_12991D(int a1, int a2, int a3, int a4, int16_t a5);
// plna signatura: char sub_129B84( int a1, int a2, int a3, int a4, unsigned int a5, uint8_t *a6, int a7, int a8, int a9);
char sub_129B84( int a1, int16_t a2, int16_t a3, int16_t a4, unsigned int a5, uint8_t *a6, int16_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *sub_129C88();
void *sub_129C88();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void *sub_129C8E();
void *sub_129C8E();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_129FF9( int a1, int a2, int a3);
extern int sub_129FF9(int16_t a1, int16_t a2, int a3);
int FlicDraw_12A478(int16_t a1, int16_t a2, type_flic_header *a3);
// plna signatura: int sub_12A914( int a1, int a2, int a3);
extern int sub_12A914(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_12AAA1( int a1, int a2, int a3);
extern int sub_12AAA1(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_12ABCC( int a1, int a2, int a3);
extern int sub_12ABCC(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_12ACA4( int a1, int a2, int a3);
extern int sub_12ACA4(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_12AE00();
extern int sub_12AE00();
// plna signatura: int sub_12AEC0( int a1, int a2, int a3);
extern int sub_12AEC0(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_12AFCC(int a1);
extern int sub_12AFCC();
// plna signatura: int sub_12B0B7( int a1, int a2, int a3);
extern int sub_12B0B7(int16_t a1, int a2, int a3);
// plna signatura: int sub_12B2D9(int a1);
extern int sub_12B2D9();
// plna signatura: int sub_12B3E0(int result);
extern int sub_12B3E0();
// plna signatura: int sub_12B501(int result);
extern int sub_12B501();
// plna signatura: void EnableClipping_12B634();
extern void EnableClipping_12B634();
// plna signatura: void DisableClipping_12B65C();
extern void DisableClipping_12B65C();
// plna signatura: bool sub_12B6D4(int a1);
extern bool sub_12B6D4();
// plna signatura: int sub_12B726(int result);
extern int sub_12B726();
// plna signatura: int FlicSetFrame_12B753(int a1, int a2);
extern int FlicSetFrame_12B753();
// plna signatura: int FlicUnpackIfNeeded_12B79D(int a1);
extern int FlicUnpackIfNeeded_12B79D();
// plna signatura: int sub_12B7E1(int result, int a2, _WORD *a3);
int sub_12B7E1(int result, int a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12BAEB( int a1, int a2, int a3);
extern int sub_12BAEB(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_12BC0B( int a1, int a2, int a3);
extern int sub_12BC0B(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_12C117(int a1, int a2, int a3, int a4);
extern int sub_12C117(int a1, uint8_t a2, int16_t a3, int16_t a4);
// plna signatura: void MarkTime_12C2A0();
extern void MarkTime_12C2A0();
// plna signatura: int ReleaseTime_12C2C6(int result);
extern int ReleaseTime_12C2C6();
// plna signatura: int ReadKey_12C2E1();
extern int ReadKey_12C2E1();
// plna signatura: int PeekKey_12C35B();
extern int PeekKey_12C35B();
// plna signatura: char KeyPressed_12C392();
extern char KeyPressed_12C392();
// plna signatura: _BOOL1 sub_12C3D3();
extern _BOOL1 sub_12C3D3();
// plna signatura: void InstallKeyboardIsr_12C420(int a1, int a2);
extern void InstallKeyboardIsr_12C420(uint16_t a2);
// plna signatura: void RestoreKeyboardIsr_12C493();
extern void RestoreKeyboardIsr_12C493();
// plna signatura: void KeyboardIsr_12C4D8();
extern void KeyboardIsr_12C4D8();
// plna signatura: int WaitForKey_12C574();
extern int WaitForKey_12C574();
// plna signatura: int sub_12C5AE();
extern int sub_12C5AE();
// plna signatura: int OpenFileAnimation_12C607(int a1, int a2, int a3, int a4);
extern int OpenFileAnimation_12C607(int a1, int16_t a2, int a4);
// plna signatura: int DrawFileAnimationFrame_12C7CC();
extern int DrawFileAnimationFrame_12C7CC();
// plna signatura: int sub_12CAD6( int a1);
extern int sub_12CAD6(int16_t a1);
// plna signatura: int DrawNextFileAnimationFrame_12CD2D();
extern int DrawNextFileAnimationFrame_12CD2D();
// plna signatura: int sub_12D1C5(int a1, int a2, int a3, int a4);
extern int sub_12D1C5(int a1, int16_t a2, int16_t a3, int a4);
// plna signatura: int sub_12D408( int a1);
extern int sub_12D408(int16_t a1);
// plna signatura: int SetFileAnimationFrame_12D6B2(int a1);
extern int SetFileAnimationFrame_12D6B2();
// plna signatura: int16_t sub_12D70B();
extern int16_t sub_12D70B();
// plna signatura: int16_t sub_12D745( int a1);
extern int16_t sub_12D745(int16_t a1);
// plna signatura: int SetAnimBufferToBackPage_12D78E();
extern int SetAnimBufferToBackPage_12D78E();
// plna signatura: int SetAnimBuffer_12D7B7(int result);
extern int SetAnimBuffer_12D7B7();
// plna signatura: int sub_12D7E3(int a1);
extern int sub_12D7E3();
// plna signatura: int sub_12D88F( int a1, int a2);
extern int sub_12D88F(int16_t a1, int16_t a2);
int CreateBlankPicture_12D8F5(int16_t a1, int16_t a2, void *a3);
// plna signatura: int InitPictureHeader_12D943( int a1, int a2, _WORD *a3);
int InitPictureHeader_12D943( uint16_t a1, int16_t a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int GetPictureBufferSize_12DAA4( int a1, int a2);
extern int GetPictureBufferSize_12DAA4(int16_t a1, int16_t a2);
// plna signatura: int sub_12DAFC(int a1);
extern int sub_12DAFC();
// plna signatura: _BYTE *sub_12DFB2(int a1, int16_t *a2, int a3);
_BYTE *sub_12DFB2(int a1, int16_t *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_12E0B2(int a1, int16_t *a2);
_BYTE *sub_12E0B2(int a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_12E148(int a1, int a2, int a3, int a4, int a5);
char *sub_12E148(int a1, int a2, int16_t a3, int16_t a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12E1E0( int a1, int a2, int16_t *a3, int a4);
int sub_12E1E0( int16_t a1, int16_t a2, int16_t *a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *ClearCursorImage_12E332( int a1);
char *ClearCursorImage_12E332( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12E374(int16_t *a1, int16_t *a2, int a3, int a4);
int sub_12E374(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t *sub_12E550(int16_t *a1, int16_t *a2, int a3);
int16_t *sub_12E550(int16_t *a1, int16_t *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_12E64F(int16_t *a1, int16_t *a2, int a3, int a4);
char sub_12E64F(int16_t *a1, int16_t *a2, int16_t a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_12E8D4(int16_t *a1, int16_t *a2, int a3);
char sub_12E8D4(int16_t *a1, int16_t *a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_12E9A1(int a1, int a2, int a3);
_DWORD *sub_12E9A1(int a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_12EB23(int a1, int a2, _WORD *a3, int *a4, unsigned int a5);
char sub_12EB23(int a1, int a2, _WORD *a3, int *a4, int8_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12EEE7(int16_t *a1, int16_t *a2, int a3, int a4);
int sub_12EEE7(int16_t *a1, int16_t *a2, int16_t a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_12EFBD(int a1, int a2, _WORD *a3, int *a4, int a5);
char sub_12EFBD(int a1, int a2, _WORD *a3, int *a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12F2A2(int16_t *a1, int a2, int a3);
int sub_12F2A2(int16_t *a1, int16_t a2, int16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_12F498(int16_t *a1, int a2, int a3, int a4, int a5);
char sub_12F498(int16_t *a1, int a2, int16_t a3, int a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int DrawPictureToBitmap_12F578(void *a1, type_flic_header *a2);
// plna signatura: int AddPictureToBitmap_12F7E6(int result, int a2, int16_t *a3, int16_t *a4);
int AddPictureToBitmap_12F7E6(int result, int16_t a2, int16_t *a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_12FDFF( int a1, int a2, int a3, int16_t *a4, int16_t *a5, int16_t *a6, int16_t *a7, int16_t *a8, int16_t *a9, int16_t *a10, int16_t *a11);
int sub_12FDFF( int16_t a1, int16_t a2, int16_t a3, int16_t *a4, int16_t *a5, int16_t *a6, int16_t *a7, int16_t *a8, int16_t *a9, int16_t *a10, int16_t *a11);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawBeamLine_130098(int a1, int a2, int a3, int a4, int a5);
extern int DrawBeamLine_130098(int16_t a1, int a2, int16_t a3, int16_t a4, int a5);
// plna signatura: int sub_1308A1( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
extern int sub_1308A1(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int a9, uint16_t a10, int16_t a11);
// plna signatura: int sub_130E33(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern int sub_130E33(uint16_t a1, int16_t a2, uint16_t a3, int16_t a4, int16_t a5, int a6, int a7, int a8, int a9);
// plna signatura: int sub_1311D5( int a1, int a2, int a3, int a4, int a5, int a6);
extern int sub_1311D5(int16_t a1, int a2, int16_t a3, int16_t a4, int a5, int16_t a6);
// plna signatura: _WORD *sub_131528(_WORD *a1, int16_t *a2, int16_t *a3, _WORD *a4, _WORD *a5);
_WORD *sub_131528(_WORD *a1, int16_t *a2, int16_t *a3, _WORD *a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_13165C( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
extern void sub_13165C(int16_t a1, int16_t a2, int a3, int a4, int a7, int a8, int a9, int a10, int a11);
// plna signatura: int MarkPaletteChanged_1318D4( int a1, int a2);
extern int MarkPaletteChanged_1318D4();
// plna signatura: int ClearPaletteChanged_131922( int a1, int a2);
extern int ClearPaletteChanged_131922(int16_t a1, int16_t a2);
// plna signatura: void *SavePalette_131970();
void *SavePalette_131970();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int RestorePalette_1319A3();
extern int RestorePalette_1319A3();
// plna signatura: int sub_1319E4(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern int sub_1319E4();
// plna signatura: char sub_131ACB( int a1, int a2, int a3, int a4, int a5);
extern char sub_131ACB(int16_t a1, char a2, char a3, char a4, char a5);
// plna signatura: void sub_131B34();
extern void sub_131B34();
// plna signatura: char sub_131B5D(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern char sub_131B5D(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6, int a7, int16_t a8);
// plna signatura: int sub_131E6B(int16_t *a1, int16_t *a2);
int sub_131E6B(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ApplyPaletteChanges_131F7B();
extern int ApplyPaletteChanges_131F7B();
_DWORD *sub_132065(PoolMemType *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_13209C(_BYTE *a1);
_BYTE *sub_13209C(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_1320E9(_BYTE *a1);
_BYTE *sub_1320E9(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_132137( unsigned int a1, unsigned int a2, unsigned int a3, int *a4, int *a5, int *a6);
int sub_132137( int8_t a1, int8_t a2, int8_t a3, int *a4, int *a5, int *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_13234E(int a1, int a2, int a3, char *a4, char *a5, char *a6);
char sub_13234E(int a1, int a2, int a3, char *a4, char *a5, char *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_132461(int a1, int a2, int a3);
extern char sub_132461();
// plna signatura: int AllocAligned_13259F(int a1);
extern int AllocAligned_13259F();
// plna signatura: int FreeAligned_132614(int a1);
extern int FreeAligned_132614();
// plna signatura: _BOOL1 sub_132646(int a1, int a2, int a3);
extern _BOOL1 sub_132646();
// plna signatura: int sub_132762();
extern int sub_132762();
// plna signatura: int sub_1327A3();
extern int sub_1327A3();
// plna signatura: int sub_1327E4();
extern int sub_1327E4();
// plna signatura: int sub_132825();
extern int16_t sub_132825();
// plna signatura: void sub_132869(int a1, int a2, int a3, int a4);
extern void sub_132869();
// plna signatura: void sub_1329D4();
extern void sub_1329D4();
// plna signatura: int sub_132A11();
extern int sub_132A11();
// plna signatura: void CalibrateCpuTick_132AA4();
// vlna 13: ODEBRAN - selhana dekompilace, skutecne telo se vraci
extern void CalibrateCpuTick_132AA4();
void SetDacPalette_132AF8(unsigned int *paletteData, int count, int startIndex);
// plna signatura: void WaitVsyncIfNeeded_132B27();
extern void WaitVsyncIfNeeded_132B27();
// plna signatura: void WaitVsync_132B41();
extern void WaitVsync_132B41();
// plna signatura: int SetPaletteDarkness_132C80(int a1);
extern int SetPaletteDarkness_132C80();
// plna signatura: char sub_132F27( int a1, int a2, int a3, int a4);
extern char sub_132F27(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int StrUpper_132F5C(int a1);
extern int StrUpper_132F5C();
void StrLower_132FCD(char *text);
// plna signatura: int TrimString_13303E(int a1);
extern int TrimString_13303E();
// plna signatura: int SwapInt_1330D2(int *a1, int *a2);
int SwapInt_1330D2(int *a1, int *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t SwapWord_133111(int16_t *a1, int16_t *a2);
int16_t SwapWord_133111(int16_t *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char SwapByte_133154(char *a1, char *a2);
char SwapByte_133154(char *a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *RemoveArrayItem_1331D2( int a1, int a2, int a3, int a4);
_BYTE *RemoveArrayItem_1331D2( int16_t a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_133237();
extern char sub_133237();
// plna signatura: char sub_13372A();
extern char sub_13372A();
// plna signatura: int sub_1338C9( unsigned int a1, unsigned int a2, unsigned int a3);
extern int8_t sub_1338C9(int8_t a1, int8_t a2, int8_t a3);
// plna signatura: _BYTE *GetPictureColor_133BAE(int a1, int a2, _BYTE *a3, _BYTE *a4, _BYTE *a5);
_BYTE *GetPictureColor_133BAE(int a1, int a2, _BYTE *a3, _BYTE *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int RemapPicture_133C9C(int a1, int a2);
extern int RemapPicture_133C9C();
// plna signatura: int sub_133D16(int a1, int a2);
extern int sub_133D16();
// plna signatura: char GetRemapColor_133DE1( unsigned int a1);
extern char GetRemapColor_133DE1(int8_t a1);
// plna signatura: int16_t sub_13432D(int16_t *a1, int16_t *a2, int a3, int a4, int a5);
int16_t sub_13432D(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4, int16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1344B0(int16_t *a1, int16_t *a2, int a3, int a4, int a5, int a6, int a7);
int16_t sub_1344B0(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int ApproxDistance_134637( int a1, int a2, int a3, int a4);
extern int ApproxDistance_134637(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// plna signatura: int ISqrt_134C92(unsigned int a1);
extern int ISqrt_134C92();
// plna signatura: int DrawLine_134D2D(int a1, int a2, int a3, int a4, int a5);
extern int DrawLine_134D2D(int16_t a1, int16_t a2, int a3, int16_t a4, uint8_t a5);
// plna signatura: int sub_135357(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4);
int16_t sub_135357(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_13579C(_BYTE **a1, int a2, int a3, int a4);
_BYTE *sub_13579C(_BYTE **a1, int16_t a2, int16_t a3, uint8_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_135806(_BYTE **a1, int a2, int a3, int a4);
_BYTE *sub_135806(_BYTE **a1, int16_t a2, int16_t a3, uint8_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int DrawPatternLine_135870(int a1, int a2, int a3, int a4, int a5, int a6);
extern int DrawPatternLine_135870(int16_t a1, int16_t a2, int a3, int16_t a4, int a5, int16_t a6);
// plna signatura: _BYTE *sub_135EDD(_BYTE **a1, int a2, int a3, int a4, _WORD *a5);
_BYTE *sub_135EDD(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_135F5D(_BYTE **a1, int a2, int a3, int a4, _WORD *a5);
_BYTE *sub_135F5D(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_136631(_BYTE **a1, int a2, int a3, int a4, int a5);
_BYTE *sub_136631(_BYTE **a1, int16_t a2, int16_t a3, uint8_t a4, uint8_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_1366AC(_BYTE **a1, int a2, int a3, int a4, int a5);
_BYTE *sub_1366AC(_BYTE **a1, int16_t a2, int16_t a3, uint8_t a4, uint8_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_136728( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern int sub_136728(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6, int8_t a7, int a8);
// plna signatura: int sub_1368D8(int a1, int a2, int a3);
extern int sub_1368D8(int a1, int8_t a2, int a3);
// plna signatura: int DrawLongPatternLine_136A2F(int a1, int a2, int a3, int a4, int a5, int a6);
extern int DrawLongPatternLine_136A2F(int16_t a1, int16_t a2, int a3, int16_t a4, int a5, int16_t a6);
// plna signatura: _BYTE *sub_1370A3(_BYTE **a1, int a2, int a3, int a4, _WORD *a5);
_BYTE *sub_1370A3(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_137121(_BYTE **a1, int a2, int a3, int a4, _WORD *a5);
_BYTE *sub_137121(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int sub_13719F(type_flic_header *a1, int16_t a2, uint8_t a3);
// plna signatura: int sub_13743E(int a1, int a2);
extern int sub_13743E(int a1, uint8_t a2);
// plna signatura: void sub_1376CF(int a1, int a2);
extern void sub_1376CF();
// plna signatura: int sub_137D86(int a1, int a2, int a3, int a4);
int sub_137D86(int picture, const uint8_t *shades, int first, int16_t count);
// plna signatura: int sub_1380E0(int result, int a2);
extern int sub_1380E0(int result, int16_t a2);
// plna signatura: int ShiftPaletteRange_1381B5(int a1, int a2);
extern int ShiftPaletteRange_1381B5();
// plna signatura: int sub_1382BF( int a1, int a2, int a3, int a4, int a5);
extern int sub_1382BF(int8_t a1, int16_t a2, int8_t a3, int16_t a4, int16_t a5);
// plna signatura: int GetAngleDegrees_1384B9(int a1, int a2);
extern int16_t GetAngleDegrees_1384B9();
// plna signatura: int SinScale_138615( int a1, int a2);
extern int SinScale_138615(int16_t a1, int a2);
// plna signatura: int CosScale_138776( int a1, int a2);
extern int CosScale_138776(int16_t a1, int a2);
// plna signatura: int sub_1387B2( int a1, int *a2, int *a3);
int sub_1387B2( int16_t a1, int *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_138C34();
extern void sub_138C34();
// plna signatura: void sub_138C58();
extern void sub_138C58();
// plna signatura: void sub_138C87();
extern void sub_138C87();
// plna signatura: int sub_138CB0(int a1, int a2);
extern int sub_138CB0(int a1, uint16_t a2);
// plna signatura: void *MemCopyKb_138CE0(void *result, void *a2, int a3);
void *MemCopyKb_138CE0(void *result, void *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_138CEE(int a1, int a2, int a3, int a4);
extern int sub_138CEE();
// plna signatura: int sub_138F3B(int a1, int a2, int (*a3)(_DWORD, _DWORD, _DWORD, _DWORD), int a4);
int sub_138F3B(int a1, int a2, int (*a3)(_DWORD, _DWORD, _DWORD, _DWORD), int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_139062();
extern int sub_139062();
// plna signatura: void sub_1390BB(int a1, int a2, int a3);
extern void sub_1390BB();
// plna signatura: int sub_139127();
extern int sub_139127();
// plna signatura: int sub_139153(int a1, int a2, int a3, unsigned int a4);
extern int sub_139153(int a1, int16_t a2, int a3, int16_t a4);
// plna signatura: int sub_139294(_BYTE *a1);
int sub_139294(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_139358();
extern void sub_139358();
// plna signatura: void sub_139387();
extern void sub_139387();
// plna signatura: int sub_139447();
extern int16_t sub_139447();
// plna signatura: int sub_139476();
extern int sub_139476();
// plna signatura: int sub_139659();
extern int sub_139659();
// plna signatura: char *sub_13968A(int a1);
char *sub_13968A(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_13974F(int a1);
extern int sub_13974F();
// plna signatura: int sub_13982D(int a1, int a2, int a3, int a4, int a5);
extern int sub_13982D();
// plna signatura: void sub_13998F(int a1, int a2);
extern void sub_13998F();
// plna signatura: int sub_139AF3(int a1, int a2, int a3, int a4);
extern int sub_139AF3(int a1, int16_t a2, int a3, int16_t a4);
// plna signatura: int sub_139D7E(int a1, int a2, unsigned int a3);
extern int sub_139D7E(int a1, int16_t a2, uint16_t a3);
// plna signatura: int sub_13A4A9(int a1, int a2, int a3, int a4);
extern int sub_13A4A9(int a1, int a2, int16_t a3, uint16_t a4);
// plna signatura: int sub_13A711( int a1);
extern uint16_t sub_13A711(int16_t a1);
// plna signatura: int sub_13A7CC(int a1, int a2);
extern int sub_13A7CC(int a1, int16_t a2);
// plna signatura: int sub_13A84F();
extern int16_t sub_13A84F();
// plna signatura: int sub_13A993(int a1, int a2);
extern int sub_13A993();
// plna signatura: void sub_13AAC1();
extern void sub_13AAC1();
// plna signatura: int sub_13AAE9(int a1, int a2);
extern int sub_13AAE9();
// plna signatura: int sub_13AC01( int a1, int a2);
extern int sub_13AC01(int16_t a1, int16_t a2);
// plna signatura: int OpenStreamFile_13AD33(int16_t *a1, int a2);
int OpenStreamFile_13AD33(int16_t *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int CloseStreamFile_13AE74(int a1);
extern int CloseStreamFile_13AE74();
// plna signatura: int sub_13AEBB(int result, int a2, int a3);
extern int sub_13AEBB();
// plna signatura: int sub_13AFD2(int a1, int a2);
extern int sub_13AFD2();
// plna signatura: int sub_13B009(int a1, int a2);
extern int sub_13B009();
// plna signatura: int sub_13B9BD(int a1, int a2);
extern int sub_13B9BD();
// plna signatura: int sub_13BA86();
extern int sub_13BA86();
// plna signatura: int sub_13BAFB( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19);
extern int sub_13BAFB(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int16_t a10, int16_t a12, int16_t a13, int16_t a14, int16_t a15, int16_t a16, int16_t a17, int16_t a18, int16_t a19);
// plna signatura: int sub_13BEC4( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14);
extern int sub_13BEC4(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int16_t a10, int16_t a12, int16_t a13, int16_t a14);
// plna signatura: int sub_13C22C( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21);
extern int sub_13C22C(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int16_t a11, int16_t a12, int16_t a13, int16_t a14, int16_t a16, int16_t a17, int16_t a18, int16_t a19, int16_t a20, int16_t a21);
// plna signatura: int sub_13CC5B(int a1, int (*a2)(_DWORD, _DWORD, _DWORD, _DWORD), int a3, int a4);
int sub_13CC5B(int a1, int (*a2)(_DWORD, _DWORD, _DWORD, _DWORD), int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_13CCC5();
extern int sub_13CCC5();
// plna signatura: int sub_13CDA5();
extern int8_t sub_13CDA5();
// plna signatura: bool sub_13CE01(int a1, int a2, int a3, int a4);
extern bool sub_13CE01();
// plna signatura: int sub_13CED8(_BYTE *a1, int a2, int a3);
int sub_13CED8(_BYTE *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool sub_13CFDD();
extern bool sub_13CFDD();
// plna signatura: int sub_13D0F1(char *a1);
int sub_13D0F1(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_13D190( unsigned int a1);
extern int sub_13D190(int8_t a1);
// plna signatura: int sub_13D1C7(int a1);
extern int sub_13D1C7();
// plna signatura: int sub_13D266();
extern int sub_13D266();
// plna signatura: int sub_13D2A6( unsigned int a1);
extern int sub_13D2A6(int16_t a1);
// plna signatura: int sub_13D344();
extern int sub_13D344();
// plna signatura: int sub_13D39C(int a1);
extern int sub_13D39C();
// plna signatura: int sub_13D44F(int a1);
extern int sub_13D44F();
// plna signatura: int sub_13D5CB(int a1, int a2, int a3);
extern int sub_13D5CB();
// plna signatura: int sub_13D6D8(void);
extern int sub_13D6D8();
// plna signatura: int sub_13D75B();
extern int sub_13D75B();
// plna signatura: int sub_13D805();
extern int sub_13D805();
// plna signatura: int sub_13D867( unsigned int a1, int a2, int a3);
extern int sub_13D867(int16_t a1, int a2, int a3);
// plna signatura: int sub_13D919();
extern int sub_13D919();
// plna signatura: bool sub_13D97D();
extern bool sub_13D97D();
// plna signatura: int16_t sub_13DABB( int a1, unsigned int a2, int a3);
extern int16_t sub_13DABB(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_13DE7E(int result, int a2, int a3);
extern int sub_13DE7E(int result, int16_t a2, uint16_t a3);
// plna signatura: int sub_13DFBF( int a1, int a2, unsigned int a3, unsigned int a4);
extern int sub_13DFBF(int16_t a1, int a2, int16_t a3, unsigned int a4);
// plna signatura: int NetLog_13E186(int a1, int a2);
extern int NetLog_13E186();
// plna signatura: int sub_13E47F(int a1, uint8_t *a2, int a3, int a4);
int sub_13E47F(int a1, uint8_t *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_13EBFE(int a1);
extern int sub_13EBFE();
// plna signatura: int sub_13EE7E( int a1, int a2, int a3, int a4, int a5);
extern int sub_13EE7E(int16_t a1, int16_t a2, int a3, int a4, int a5);
// plna signatura: void sub_13F1D8();
extern void sub_13F1D8();
// plna signatura: bool sub_13F486();
extern bool sub_13F486();
// plna signatura: int sub_13F52E();
extern int sub_13F52E();
// plna signatura: int sub_13F59A();
extern int sub_13F59A();
// plna signatura: void AilStartup_13F640();
extern void AilStartup_13F640();
// plna signatura: int AilShutdown_13F7BC();
extern int AilShutdown_13F7BC();
int AilSetPreference_13F84F(int a1, int a2);
int AilGetRealVect_13F953(int a1, int a3);
// plna signatura: void AilSetRealVect_13FA3E(int a1, int a2);
extern void AilSetRealVect_13FA3E();
// plna signatura: void AilSetUse16Isr_13FAB7(int a1, int a2, int a3);
extern void AilSetUse16Isr_13FAB7();
// plna signatura: int AilRestoreUse16Isr_13FB41(int a1);
extern int AilRestoreUse16Isr_13FB41();
// plna signatura: void sub_13FBBA(unsigned int a1);
extern void sub_13FBBA();
// plna signatura: int AilCallDriver_13FBC8(int a1, int a2, _WORD *a3, _WORD *a4);
int AilCallDriver_13FBC8(int a1, int a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilDelay_13FCDE(int a1);
extern void AilDelay_13FCDE();
// plna signatura: int AilApiReadIni_13FD50(int a1, char *a2);
int AilApiReadIni_13FD50(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AilRegisterTimer_1400A9(int a1); // PORT (vlna 26): vraci handle casovace
extern int AilRegisterTimer_1400A9();
int AilSetTimerUser_140194(int a1, int32_t a2);
// plna signatura: void AilSetTimerPeriod_140287(int a1, int a2);
extern void AilSetTimerPeriod_140287();
// plna signatura: void AilSetTimerFrequency_1402FD(int a1, unsigned int a2);
extern void AilSetTimerFrequency_1402FD();
int AilInterruptDivisor_1403E9();
// plna signatura: void AilStartTimer_1404C7(int a1);
extern void AilStartTimer_1404C7();
// plna signatura: void AilStopTimer_140596(int a1);
extern void AilStopTimer_140596();
// plna signatura: void AilReleaseTimerHandle_140665(int a1);
extern void AilReleaseTimerHandle_140665();
// plna signatura: void AilReleaseAllTimers_1406D2();
extern void AilReleaseAllTimers_1406D2();
int AilGetIoEnvironment_140734(int a1);
int AilInstallDriver_140819(int a1, int a2);
// plna signatura: void AilUninstallDriver_14090C(unsigned int a1);
extern void AilUninstallDriver_14090C();
// plna signatura: int AilInstallDigIni_140979(); // PORT (vlna 26): vraci AIL DIG_DRIVER handle v EAX (asm sub_111F3E)
extern int AilInstallDigIni_140979();
// plna signatura: int AilInstallDigDriverFile_140A57(char *a1, void *a2); // PORT (vlna 26)
extern int AilInstallDigDriverFile_140A57();
// plna signatura: int AilAllocateSampleHandle_140BB1(int a1);
extern int AilAllocateSampleHandle_140BB1();
// plna signatura: void AilAllocateFileSample_140C96(int a1, int a2, int a3);
extern void AilAllocateFileSample_140C96();
// plna signatura: void AilReleaseSampleHandle_140D8F(int a1);
extern void AilReleaseSampleHandle_140D8F();
// plna signatura: void AilInitSample_140DFC(int *a1);
void AilInitSample_140DFC(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AilSetSampleFile_140E69(_DWORD *a1, int a2, int a3); // PORT (vlna 26)
extern int AilSetSampleFile_140E69();
// plna signatura: _DWORD *AilSetSampleAddress_140F6F(_DWORD *a1, int a2, int a3);
_DWORD *AilSetSampleAddress_140F6F(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int *AilSetSampleType_140FF1(int a1, int a2, int a3);
int *AilSetSampleType_140FF1(int a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilStartSample_141073(_DWORD *a1);
void AilStartSample_141073(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilStopSample_1410E0(int a1);
extern void AilStopSample_1410E0();
// plna signatura: void AilResumeSample_14114D(int a1);
extern void AilResumeSample_14114D();
// plna signatura: void AilEndSample_1411BA(int a1);
extern void AilEndSample_1411BA();
// plna signatura: void AilSetSamplePlaybackRate_141227(int a1, int a2);
extern void AilSetSamplePlaybackRate_141227();
// plna signatura: void AilSetSampleVolume_14129D(int a1, int a2);
extern void AilSetSampleVolume_14129D();
// plna signatura: void AilSetSamplePan_141313(int a1, int a2);
extern void AilSetSamplePan_141313();
// plna signatura: void AilSetSampleLoopCount_141389(int a1, int a2);
extern void AilSetSampleLoopCount_141389();
// plna signatura: int AilSampleStatus_1413FF(int a1); // PORT (vlna 26): vraci stav samplu
extern int AilSampleStatus_1413FF();
int AilSamplePlaybackRate_1414E4(int a1);
int AilSampleVolume_1415D5(int a1);
int AilSamplePan_1416BA(int a1);
int AilSampleLoopCount_14179F(int a1);
// plna signatura: void AilInstallDigDriverImage_141884(int a1, int a2, void *a3);
void AilInstallDigDriverImage_141884(int a1, int a2, void *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AilMinimumSampleBufferSize_14197D(_DWORD *a1, int a2, int a3); // PORT (vlna 26)
extern int AilMinimumSampleBufferSize_14197D();
// plna signatura: int AilSampleBufferReady_141A76(_DWORD *a1); // PORT (vlna 26)
extern int AilSampleBufferReady_141A76();
// plna signatura: int AilLoadSampleBuffer_141B5B(int *a1, int a2, int a3, int a4);
int AilLoadSampleBuffer_141B5B(int *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int AilSamplePosition_141C60(int a1);
int AilRegisterSobCallback_141D45(int a1, int a2);
int AilRegisterEobCallback_141E32(int a1, int a2);
int AilRegisterEosCallback_141F1F(int a1, int a2);
int AilRegisterEofCallback_14200C(int a1, int a2);
// plna signatura: int AilSetSampleUserData_1420F9(int a1, int a2, int a3);
extern int AilSetSampleUserData_1420F9();
int AilSampleUserData_14217B(int a1, int a2);
int AilActiveSampleCount_142268(int a1);
// plna signatura: void AilInstallMdiIni_14234D();
extern void AilInstallMdiIni_14234D();
int AilInstallMdiDriverFile_142425(char *a1, void *a2);
int AilAllocateSequenceHandle_14257F(int a1);
int AilInitSequence_1426D1(int **a1, int a2, int a3);
// plna signatura: void AilStartSequence_1427CA(_DWORD *a1);
void AilStartSequence_1427CA(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilStopSequence_142837(_DWORD *a1);
void AilStopSequence_142837(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilResumeSequence_1428A4(_DWORD *a1);
void AilResumeSequence_1428A4(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilEndSequence_142911(_DWORD *a1);
void AilEndSequence_142911(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AilSetSequenceTempo_14297E(_DWORD *a1, int a2, int a3);
int AilSetSequenceTempo_14297E(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AilSetSequenceVolume_142A00(_DWORD *a1, int a2, int a3);
int AilSetSequenceVolume_142A00(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilSetSequenceLoopCount_142A82(int a1, int a2);
extern void AilSetSequenceLoopCount_142A82();
int AilSequenceStatus_142AF8(int a1);
int AilSequenceTempo_142BDD(int a1);
int AilSequenceVolume_142CC2(int a1);
int AilSequenceLoopCount_142DA7(int a1);
// plna signatura: void AilInstallMdiDriverImage_142E8C(int a1, int a2, void *a3);
void AilInstallMdiDriverImage_142E8C(int a1, int a2, void *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int AilTimbreStatus_142FF2(int *a1, int a2, int a3);
int AilInstallTimbre_1430EB(int *a1, int a2, int a3);
// plna signatura: int AilProtectTimbre_1431E4(int *a1, int a2, int a3);
int AilProtectTimbre_1431E4(int *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int AilUnprotectTimbre_143266(int *a1, int a2, int a3);
int AilUnprotectTimbre_143266(int *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int AilActiveSequenceCount_1432E8(int a1);
int AilControllerValue_1433CD(int a1, int a2, unsigned int a3);
int AilChannelNotes_1434C6(int a1, int a2);
// plna signatura: void AilSequencePosition_1435B3(_DWORD *a1, _DWORD *a2, int *a3);
void AilSequencePosition_1435B3(_DWORD *a1, _DWORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void AilBranchIndex_1436BB(_DWORD *a1, int a2);
void AilBranchIndex_1436BB(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int AilRegisterPrefixCallback_143731(int a1, int a2);
int AilRegisterTriggerCallback_14381E(int a1, int a2);
int AilRegisterSequenceCallback_14390B(int a1, int a2);
int AilRegisterEventCallback_1439F8(int a1, int a2);
int AilRegisterTimbreCallback_143AE5(int a1, int a2);
// plna signatura: int AilSetSequenceUserData_143BD2(int a1, int a2, int a3);
extern int AilSetSequenceUserData_143BD2();
int AilSequenceUserData_143C54(int a1, int a2);
int AilLockChannel_143DB7(_DWORD *a1);
// plna signatura: void AilReleaseChannel_143E9C(_DWORD *a1, int a2);
void AilReleaseChannel_143E9C(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *AilMapSequenceChannel_143F12(_DWORD *a1, int a2, int a3);
_DWORD *AilMapSequenceChannel_143F12(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
int AilTrueSequenceChannel_143F94(int a1, int a2);
// plna signatura: void AilSendChannelVoiceMessage_144081(int a1, int a2, int a3, unsigned int a4, int a5);
extern void AilSendChannelVoiceMessage_144081();
int AilCreateWaveSynthesizer_144190(int a1, int a2, int a3, int a4);
// plna signatura: bool sub_144305();
extern bool sub_144305();
// plna signatura: _DWORD *sub_144348(int a1, int a2);
_DWORD *sub_144348(void);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_14475C();
extern int16_t sub_14475C();
// plna signatura: int64_t sub_1449CC(int64_t a1, int a2, int a3);
extern int64_t sub_1449CC();
// plna signatura: int64_t sub_144A06(int64_t a1, int a2, int a3);
extern int64_t sub_144A06();
// plna signatura: void sub_144A46();
extern void sub_144A46();
// plna signatura: void sub_144A48();
extern void sub_144A48();
// plna signatura: void sub_144A91();
extern void sub_144A91();
// plna signatura: void sub_144EAC();
extern void sub_144EAC();
// plna signatura: void sub_14529D();
extern void sub_14529D();
// plna signatura: void sub_145719();
extern void sub_145719();
// plna signatura: void sub_145850();
extern void sub_145850();
// plna signatura: void sub_14595F();
extern void sub_14595F();
// plna signatura: void sub_145ADA();
extern void sub_145ADA();
// plna signatura: void sub_145AF9();
extern void sub_145AF9();
// plna signatura: void sub_145B18();
extern void sub_145B18();
// plna signatura: void sub_145B37();
extern void sub_145B37();
// plna signatura: void sub_145B56();
extern void sub_145B56();
// plna signatura: void sub_145B75();
extern void sub_145B75();
// plna signatura: void sub_145B94();
extern void sub_145B94();
// plna signatura: void sub_145BB3();
extern void sub_145BB3();
// plna signatura: void sub_145BD2();
extern void sub_145BD2();
// plna signatura: void sub_145BF1();
extern void sub_145BF1();
// plna signatura: void sub_145C10();
extern void sub_145C10();
// plna signatura: void sub_145C2F();
extern void sub_145C2F();
// plna signatura: void sub_145C4E();
extern void sub_145C4E();
// plna signatura: void sub_145C6D();
extern void sub_145C6D();
// plna signatura: void sub_145C8C();
extern void sub_145C8C();
// plna signatura: void sub_145CAB();
extern void sub_145CAB();
// plna signatura: void sub_145CCA();
extern void sub_145CCA();
// plna signatura: void sub_145CF1();
extern void sub_145CF1();
// plna signatura: void sub_145D18();
extern void sub_145D18();
// plna signatura: void sub_145D3F();
extern void sub_145D3F();
// plna signatura: void sub_145D66();
extern void sub_145D66();
// plna signatura: void sub_145D85();
extern void sub_145D85();
// plna signatura: void sub_145DA4();
extern void sub_145DA4();
// plna signatura: void sub_145DC3();
extern void sub_145DC3();
// plna signatura: void sub_145DE2();
extern void sub_145DE2();
// plna signatura: void sub_145E01();
extern void sub_145E01();
// plna signatura: void sub_145E20();
extern void sub_145E20();
// plna signatura: void sub_145E3F();
extern void sub_145E3F();
// plna signatura: void sub_145E5E();
extern void sub_145E5E();
// plna signatura: void sub_145E7D();
extern void sub_145E7D();
// plna signatura: void sub_145E9C();
extern void sub_145E9C();
// plna signatura: void sub_145EBB();
extern void sub_145EBB();
// plna signatura: void sub_145EDA();
extern void sub_145EDA();
// plna signatura: void sub_145EF9();
extern void sub_145EF9();
// plna signatura: void sub_145F18();
extern void sub_145F18();
// plna signatura: void sub_145F37();
extern void sub_145F37();
// plna signatura: void sub_145F56();
extern void sub_145F56();
// plna signatura: void sub_145F75();
extern void sub_145F75();
// plna signatura: void sub_145F94();
extern void sub_145F94();
// plna signatura: void sub_145FB3();
extern void sub_145FB3();
// plna signatura: bool sub_145FD2();
extern bool sub_145FD2();
// plna signatura: int sub_1460C1();
extern int16_t sub_1460C1();
// plna signatura: int sub_1461F0();
extern int16_t sub_1461F0();
// plna signatura: int sub_146348();
extern int sub_146348();
// plna signatura: int sub_14736A();
extern int sub_14736A();
// plna signatura: char sub_14759C( int result, char *a2, unsigned int a3, int a4);
char sub_14759C( int result, char *a2, unsigned int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1475BB(int a1, char *a2, int a3, int a4);
int sub_1475BB(int a1, char *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_1475EB( int a1, char *a2, unsigned int a3, int a4);
char sub_1475EB( int a1, char *a2, unsigned int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14760C(int a1, char *a2, int a3, int a4);
int sub_14760C(int a1, char *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14765E(int result, char *a2, unsigned int a3, int a4);
int sub_14765E(int result, char *a2, unsigned int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_147698(int result, char *a2, int a3, int a4);
int sub_147698(int result, char *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147723(int a1, _BYTE *a2, int a3, int a4);
char sub_147723(int a1, _BYTE *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147760(int a1, _BYTE *a2, int a3, int a4);
char sub_147760(int a1, _BYTE *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_1477B4(char *result, int a2, int a3);
char *sub_1477B4(char *result, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1477CF(int result, int a2, int a3);
extern int sub_1477CF();
// plna signatura: int sub_1477ED(_BYTE *a1, int a2, int a3, int a4);
int sub_1477ED(_BYTE *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int64_t sub_147826(int64_t a1, int a2, int a3);
extern int64_t sub_147826(int64_t a1, int a2, int a3);
// plna signatura: _BYTE *sub_14787E(_BYTE *a1, unsigned int a2, int a3);
_BYTE *sub_14787E(_BYTE *a1, unsigned int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_1478A6(_BYTE *result, int a2, int a3, int a4);
_BYTE *sub_1478A6(_BYTE *result, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_1478C3(_BYTE *a1, int a2, unsigned int a3);
_BYTE *sub_1478C3(_BYTE *a1, int a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1478EF(int result, unsigned int a2, int a3, char *a4);
int sub_1478EF(int result, unsigned int a2, int a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char *sub_14791B(char *result, unsigned int a2, int a3, char *a4);
char *sub_14791B(char *result, unsigned int a2, int a3, char *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_147935(int a1, int a2, int a3, int a4, int a5, unsigned int a6, int a7, int a8);
extern unsigned int sub_147935(int a1, int a2, int a3, int a4, int a5, uint16_t a6, int a7, int a8);
// plna signatura: int16_t sub_147A12(int a1, int a2, int a3, _BYTE *a4, int a5, int a6, int a7, int a8);
int16_t sub_147A12(int a1, int a2, int a3, _BYTE *a4, int a5, int a7, int a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_147ABC(int *a1, int a2, int *a3, unsigned int a4, unsigned int a5);
int sub_147ABC(int *a1, int a2, int *a3, unsigned int a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147B89(char *a1, int a2, _BYTE *a3, int a4);
char sub_147B89(char *a1, int a2, _BYTE *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: uint8_t sub_147C6A(uint8_t *a1, int a2, _BYTE *a3, int a4);
uint8_t sub_147C6A(uint8_t *a1, int a2, _BYTE *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147D53(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6, int a7);
char sub_147D53(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6, int a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_147DB0(_BYTE *a1, int a2, int a3, int a4);
int sub_147DB0(_BYTE *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_147DE7(_BYTE *a1, int a2, int a3, int a4);
int sub_147DE7(_BYTE *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147E23(char *a1, int a2, _BYTE *a3, int a4, int a5);
char sub_147E23(char *a1, int a2, _BYTE *a3, int a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147E61(char *a1, int a2, int a3, int a4, int a5);
char sub_147E61(char *a1, int a2, int a3, int a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int64_t sub_147E9F(int a1, int a2, int a3, int a4, int a5, int a6);
extern int64_t sub_147E9F();
// plna signatura: char sub_147F3E(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);
char sub_147F3E(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147F7B(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);
char sub_147F7B(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_147FDF(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);
char sub_147FDF(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14801C(int *a1, int a2, int a3, int a4, int a5);
int sub_14801C(int *a1, int a2, int a3, int a4, int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_148086(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
void sub_148086(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1480C8(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
void sub_1480C8(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14810A(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
void sub_14810A(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14814C(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
void sub_14814C(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int64_t sub_14818E(int64_t a1, int a2);
extern int64_t sub_14818E();
// plna signatura: int sub_1481C2(int a1, int a2);
extern int sub_1481C2();
// wave 20: real register signature recovered from the original (x=eax, y=edx, data=ebx)
extern void sub_14852C();
// wave 20: real register signature recovered from the original (x=eax, y=edx, data=ebx)
extern void sub_1485B3();
// plna signatura: char *sub_148605(char *a1, int a2, int a3);
char *sub_148605(char *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14861D( int a1, int a2, char *a3);
int sub_14861D( int16_t a1, int16_t a2, char *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1487E0(int a1, int a2, _BYTE *a3);
int sub_1487E0(int a1, int a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1489F4(int a1, int a2, int *a3);
int sub_1489F4(int a1, int a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_148C33(int a1, int a2, int *a3);
int sub_148C33(int a1, int a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_148F57( int a1, int a2, int a3);
extern int sub_148F57(int16_t a1, int16_t a2, int a3);
// plna signatura: char sub_149890(unsigned int a1, int a2);
extern char sub_149890();
// plna signatura: void sub_149A20();
extern void sub_149A20();
// plna signatura: void sub_149BC0(_DWORD *a1);
void sub_149BC0(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_149C80( int a1, _DWORD *a2);
char sub_149C80( int a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_149E40(int a1);
extern void sub_149E40();
// plna signatura: unsigned int sub_149ED0(unsigned int *a1);
unsigned int sub_149ED0(unsigned int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_149F20();
extern void sub_149F20();
// plna signatura: char *sub_14A010(unsigned int a1, int a2, char *a3, char *a4, char *a5);
char *sub_14A010(unsigned int a1, int a2, char *a3, char *a4, char *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14A090(int a1, int a2, int a3, int a4, _DWORD *a5);
int sub_14A090(int a1, _DWORD *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14A1C0(void (*a1)(), void (*a2)(), int a3, int a4);
void sub_14A1C0(void (*a1)(), void (*a2)(), int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14A2D0(int a1, int a2, int a3, int a4, int a5, int a6);
extern int sub_14A2D0();
// plna signatura: int sub_14A580(int a1, void *a2, int a3);
int sub_14A580(int a1, void *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14A6BC( int a1, unsigned int a2, int a3, int a4);
extern void sub_14A6BC();
// plna signatura: void sub_14AA40(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern void sub_14AA40();
// plna signatura: void sub_14AC60(int a1, int a2, int a3, int a4, int a5, int a6);
extern void sub_14AC60();
// plna signatura: _WORD *sub_14B1C0(_WORD *a1, int a2, unsigned int a3, int a4, int a5);
_WORD *sub_14B1C0(_WORD *a1, uint16_t a2, unsigned int a3, int16_t a4, uint16_t a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14B200(int a1);
extern void sub_14B200();
// plna signatura: int sub_14B2B0(_DWORD *a1, _DWORD *a2);
int sub_14B2B0(_DWORD *a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14B3B0(_DWORD *a1);
int sub_14B3B0(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14B4D0(int a1, int a2, int a3, int a4, int a5);
extern int sub_14B4D0();
// plna signatura: char sub_14B5B0(_DWORD *a1);
char sub_14B5B0(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_14B620(_DWORD *result);
_DWORD *sub_14B620(_DWORD *result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14B8B0(int a1);
extern void sub_14B8B0();
// plna signatura: int sub_14BA00(int a1, unsigned int a2);
extern int sub_14BA00();
// plna signatura: int sub_14BC30(int a1);
extern int sub_14BC30();
// plna signatura: _DWORD *sub_14BC40(unsigned int a1, int a2, _DWORD *a3);
_DWORD *sub_14BC40(unsigned int a1, int a2, _DWORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_14C490(_DWORD *a1);
char sub_14C490(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_14C4C0(_DWORD *a1, unsigned int a2);
char sub_14C4C0(_DWORD *a1, int8_t a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_14C740(int a1);
extern char sub_14C740();
// plna signatura: unsigned int sub_14CAA0(int a1);
extern unsigned int sub_14CAA0();
// plna signatura: unsigned int sub_14CD10(int a1);
extern unsigned int sub_14CD10();
// plna signatura: unsigned int sub_14CD50(int a1, char *a2, unsigned int a3);
unsigned int sub_14CD50(int a1, char *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14D000(_DWORD *a1);
int sub_14D000(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14D110(int a1, int a2);
extern int sub_14D110();
// plna signatura: int sub_14D1C2(int (**a1)(void));
int sub_14D1C2(int (**a1)(void));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14D1C9(int a1, int a2);
extern int sub_14D1C9();
// plna signatura: int sub_14D1D1(int a1, uint8_t *a2, int *a3);
int sub_14D1D1(int a1, uint8_t *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: uint8_t *sub_14D418(uint8_t *result, int a2);
uint8_t *sub_14D418(uint8_t *result, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14D50D(int a1);
extern int sub_14D50D();
// plna signatura: int sub_14D54C(int a1, int *a2, int a3, _WORD *a4);
int sub_14D54C(int a1, int *a2, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14D5E1(int a1, int *a2, int a3, _BYTE *a4);
void sub_14D5E1(int a1, int *a2, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14D704(int result, int *a2, int a3);
int sub_14D704(int result, int *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _BYTE *sub_14D762(uint8_t *a1, int a2);
_BYTE *sub_14D762(uint8_t *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14D7A5(int a1, int *a2, uint8_t **a3, _BYTE *a4);
int sub_14D7A5(int a1, int *a2, uint8_t **a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_14D89F(int a1, int *a2);
void sub_14D89F(int a1, int *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14DBB6(int a1, int *a2, int a3, int a4);
int sub_14DBB6(int a1, int *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14DDA6(int a1);
extern int sub_14DDA6();
// plna signatura: int sub_14DDCD(int a1);
extern int sub_14DDCD();
// plna signatura: int sub_14DDF3( unsigned int a1, char *a2, int a3, int (*a4)(_DWORD, _DWORD, _DWORD, _DWORD));
int sub_14DDF3( int16_t a1, char *a2, char a3, int (*a4)(_DWORD, _DWORD, _DWORD, _DWORD));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14DF7A();
extern int sub_14DF7A();
// plna signatura: int sub_14E02A(int a1, int a2, int a3);
extern int sub_14E02A();
// plna signatura: int sub_14E069(int a1, int a2, int a3, int a4, int a5, int a6);
extern int sub_14E069(int a1, int16_t a2, int16_t a3, uint16_t a4, int8_t a5, int16_t a6);
// plna signatura: char sub_14E1F2(int a1, int a2, int a3);
extern char sub_14E1F2();
// plna signatura: char sub_14E30F(uint16_t *a1);
char sub_14E30F(uint16_t *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14E46B(int a1, int a2, int a3);
extern int sub_14E46B();
// plna signatura: int sub_14E579(int a1, int a2, int a3);
extern int sub_14E579();
// plna signatura: unsigned int sub_14E6C8(int a1, int a2, int a3);
extern unsigned int sub_14E6C8();
// plna signatura: uint8_t *sub_14E7F3( int a1);
uint8_t *sub_14E7F3( int16_t a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14E853( unsigned int a1, int a2, int a3);
extern int sub_14E853(int16_t a1);
// plna signatura: char sub_14E8B0(int a1, int a2, int a3, int a4);
extern char sub_14E8B0();
// plna signatura: int sub_14E961();
extern int sub_14E961();
// plna signatura: int sub_14E9AE(int a1);
extern int sub_14E9AE();
// plna signatura: int sub_14EA0E(int a1);
extern int sub_14EA0E();
// plna signatura: int sub_14EA6E(int a1, unsigned int a2, int a3, unsigned int a4);
extern int sub_14EA6E(int a1, int16_t a2, int a3, int16_t a4);
// plna signatura: int sub_14EAB2();
extern int sub_14EAB2();
// plna signatura: int sub_14EAF4(int a1, int a2, int a3);
extern int sub_14EAF4(int16_t a1, int a2, int a3);
// plna signatura: bool sub_14ED47(int a1, int a2, int a3);
extern bool sub_14ED47();
// plna signatura: void sub_14EDD9(int a1, int a2, int a3);
extern void sub_14EDD9();
// plna signatura: int sub_14EE75(int a1, int a2, int a3);
extern int sub_14EE75();
// plna signatura: int sub_14F19F(int *a1, char *a2, int a3);
int sub_14F19F(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14F297(int *a1, char *a2, int a3);
int sub_14F297(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14F2F3(_DWORD *a1, int a2, int a3);
int sub_14F2F3(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14F435(int a1);
extern int sub_14F435();
// plna signatura: int sub_14F4CE();
extern int sub_14F4CE();
// plna signatura: int sub_14F591(int a1, int a2, int a3);
extern int sub_14F591();
// plna signatura: int sub_14F887(int a1);
extern int sub_14F887();
// plna signatura: uint8_t *sub_14F93A( unsigned int a1, int a2, int a3, int a4, int a5, int a6, int a7);
uint8_t *sub_14F93A( int16_t a1, int a2, uint8_t a3, int a4, int a5, int a6, uint16_t a7);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14FB47(int a1, int a2, int a3, int a4);
extern int sub_14FB47(uint8_t a1, int a2, int a3, int a4);
// plna signatura: int sub_14FCB0( int a1);
extern int sub_14FCB0(int16_t a1);
// plna signatura: int sub_14FD3B(int a1);
extern int16_t sub_14FD3B(int16_t a1);
// plna signatura: int sub_14FDC5(_DWORD *a1, _DWORD *a2, _WORD *a3);
int sub_14FDC5(_DWORD *a1, _DWORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_14FEE6(int a1);
extern int sub_14FEE6();
// plna signatura: int sub_15001F(int a1);
extern int sub_15001F();
// plna signatura: int sub_151D1F();
extern int sub_151D1F();
// plna signatura: int sub_151D54(char *a1, int a2);
int sub_151D54(char *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_151DA8(int a1, int a2, int a3);
extern int sub_151DA8();
// plna signatura: int sub_151EC8(int a1, unsigned int a2);
extern int sub_151EC8();
// plna signatura: int sub_151EDC(int a1, unsigned int a2);
extern int sub_151EDC();
// plna signatura: int sub_151EF0(int a1, unsigned int a2);
extern int sub_151EF0();
// plna signatura: int sub_151F04(int a1, unsigned int a2);
extern int sub_151F04();
// plna signatura: int sub_151F18(int a1, int a2);
extern int sub_151F18();
// plna signatura: int sub_151F28(int a1, int a2);
extern int sub_151F28();
// plna signatura: int sub_151F38(int a1, int a2);
extern int sub_151F38();
// plna signatura: int sub_151F48(int a1, int a2);
extern int sub_151F48();
// plna signatura: int sub_151F58(int a1, int a2);
extern int sub_151F58();
// plna signatura: int sub_151F68(int a1, int a2);
extern int sub_151F68();
// plna signatura: int sub_151F78(int a1, int a2);
extern int sub_151F78();
// plna signatura: int sub_151FB8(int a1);
extern int sub_151FB8();
// plna signatura: int sub_151FD4(int a1, unsigned int a2);
extern int sub_151FD4();
// plna signatura: int sub_151FF8(int a1, char *a2);
int sub_151FF8(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_152088(int a1);
extern int sub_152088();
// plna signatura: int sub_1520A4(int a1, char *a2);
int sub_1520A4(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15215C(int a1, char *a2);
int sub_15215C(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_152214(int a1);
extern int sub_152214();
// plna signatura: int sub_152230(int a1, char *a2, int a3);
int sub_152230(int a1, char *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1522D8(int a1, unsigned int a2);
extern int sub_1522D8();
// plna signatura: int sub_1522F8(int a1, unsigned int a2);
extern int sub_1522F8();
// plna signatura: int sub_152318(int a1, unsigned int a2);
extern int sub_152318();
// plna signatura: int sub_152338(int a1, unsigned int a2);
extern int sub_152338();
// plna signatura: int sub_152358(int a1, unsigned int a2);
extern int sub_152358();
// plna signatura: int sub_152378(int a1, unsigned int a2);
extern int sub_152378();
// plna signatura: int sub_152398(int a1, unsigned int a2);
extern int sub_152398();
// plna signatura: int sub_1523B8(int a1, unsigned int a2);
extern int sub_1523B8();
// plna signatura: int sub_1523D8(int a1, char *a2);
int sub_1523D8(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1523EC(int result);
extern int sub_1523EC();
// plna signatura: int sub_1523F4(int result);
extern int sub_1523F4();
// plna signatura: int sub_1523FC(int a1, char *a2);
int sub_1523FC(int a1, char *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1524D0(int a1, char *a2, int a3);
int sub_1524D0(int a1, char *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1524FC(int a1, int a2);
extern int sub_1524FC();
// plna signatura: int sub_152690(int a1, int a2, int a3, int a4);
extern int sub_152690();
// plna signatura: int sub_152754(int a1, unsigned int a2);
extern int sub_152754();
// plna signatura: int sub_152768(int a1, unsigned int a2);
extern int sub_152768();
// plna signatura: int sub_15277C(int a1, unsigned int a2);
extern int sub_15277C();
// plna signatura: int sub_152790(int a1, unsigned int a2);
extern int sub_152790();
// plna signatura: int sub_1527B0(int a1, int a2, int a3, int a4);
extern int sub_1527B0();
// plna signatura: int sub_1527F4(int a1);
extern int sub_1527F4();
// plna signatura: int sub_152840(int result, int a2);
extern int sub_152840();
// plna signatura: int sub_152850(int a1, int a2, int a3, int a4);
extern int sub_152850();
// plna signatura: int sub_152894(int a1);
extern int sub_152894();
// plna signatura: int sub_152934(int *a1);
int sub_152934(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1529B8(int a1, int a2);
extern int sub_1529B8();
// plna signatura: int sub_152A5C(int *a1, int a2, unsigned int a3);
int sub_152A5C(int *a1, int a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_152BCC(int a1, int a2, int a3, int a4);
extern int sub_152BCC();
// plna signatura: int sub_152C3C(int a1, int a2, int a3, int a4);
extern int sub_152C3C();
// plna signatura: int sub_152CAC(int a1, int a2, int a3, int a4, unsigned int a5, int a6);
extern int sub_152CAC(unsigned int a5, int16_t a6);
// plna signatura: int sub_152EC0(int a1);
extern int sub_152EC0();
// plna signatura: int sub_152F00(int *a1, int a2, int a3, int a4);
int sub_152F00(int *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_152FCC(int *a1, int a2, unsigned int a3);
int sub_152FCC(int *a1, int a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153118(int a1);
extern int sub_153118();
// plna signatura: bool sub_1531B8(int *a1, int a2, int a3, int a4);
bool sub_1531B8(int *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool sub_15325C(int *a1, int a2, int a3, int a4);
bool sub_15325C(int *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153300(int *a1, int a2, int a3, int a4);
int sub_153300(int *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153348(int *a1, int a2, int a3, int a4);
int sub_153348(int *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153388(int *a1, int a2, int a3, int a4);
int sub_153388(int *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153420(int *a1, int a2, int a3, int a4);
int sub_153420(int *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1534B8(int *a1, int a2, int a3, int a4);
int sub_1534B8(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153598(int *a1, int a2, int a3, int a4);
int sub_153598(int *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153610(int *a1, int a2, int a3, int a4);
int sub_153610(int *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1536B8(int *a1, int a2, unsigned int a3, int a4, unsigned int a5);
int sub_1536B8(int *a1, int a2, int8_t a3, int a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153800(int a1, int a2, int a3, int a4, unsigned int a5, int a6);
extern int sub_153800();
// plna signatura: int sub_15396C(int *a1, int a2, unsigned int a3, int a4, unsigned int a5);
int sub_15396C(int *a1, int a2, uint8_t a3, int a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int *sub_153BD8(unsigned int a1, int a2, unsigned int a3, int a4, unsigned int a5);
int *sub_153BD8(unsigned int a1, int a2, uint8_t a3, int a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153D54(unsigned int a1, int *a2, int *a3);
int sub_153D54(unsigned int a1, int *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153DF4(int result);
extern int sub_153DF4();
// plna signatura: char *sub_153E1B();
char *sub_153E1B();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_153FD7(int a1, int a2, int a3, int a4, int a5);
extern int sub_153FD7(int a1, int a2, int8_t a3, int a4, int a5);
// plna signatura: unsigned int sub_1540A6(int a1);
extern unsigned int sub_1540A6();
// plna signatura: int sub_1540EC(unsigned int a1, int a2);
extern int sub_1540EC();
// plna signatura: int sub_154124(int a1, _DWORD *a2, _DWORD *a3, _DWORD *a4);
int sub_154124(int a1, _DWORD *a2, _DWORD *a3, _DWORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1541D2(int a1, int a2, unsigned int a3);
extern int sub_1541D2();
// plna signatura: bool sub_15421D(unsigned int a1, unsigned int a2);
extern bool sub_15421D();
// plna signatura: bool sub_1542DF(unsigned int a1, unsigned int a2);
extern bool sub_1542DF();
// plna signatura: bool sub_1543A1(unsigned int a1, int a2);
extern bool sub_1543A1();
// plna signatura: bool sub_1543D5(unsigned int a1, int a2);
extern bool sub_1543D5();
// plna signatura: int sub_154409(int a1, int a2);
extern int sub_154409(int a1, int8_t a2);
// plna signatura: int sub_154A9A(int a1);
extern int sub_154A9A();
// plna signatura: int sub_154B18(int a1, int a2);
extern int sub_154B18();
// plna signatura: void sub_154D80();
extern void sub_154D80();
// plna signatura: void sub_154D8D();
extern void sub_154D8D();
// plna signatura: int sub_154D9A( int32_t a1, int a2, int a3, int a4, int a5, int32_t a6, int32_t a7);
extern int sub_154D9A();
// plna signatura: char sub_154EC0(int a1);
extern char sub_154EC0();
// plna signatura: char sub_154EF0(unsigned int a1);
extern char sub_154EF0();
// plna signatura: void sub_154F23();
extern void sub_154F23();
// plna signatura: void sub_154F88(int a1, unsigned int a2);
extern void sub_154F88();
// plna signatura: int sub_155076();
extern int sub_155076();
// plna signatura: int sub_1550B1(int a1, int a2, int a3, int a4);
extern int sub_1550B1(uint16_t a2, int a4);
// plna signatura: int sub_1550DD();
extern int sub_1550DD();
// plna signatura: void sub_155149();
extern void sub_155149();
// plna signatura: int sub_155159(int a1, int a2, int a3);
extern int sub_155159(int a1, int16_t a3);
// plna signatura: int sub_15536F(int a1);
extern int sub_15536F();
// plna signatura: unsigned int sub_1553B4();
extern unsigned int sub_1553B4();
// plna signatura: void sub_1553B8(unsigned int a1);
extern void sub_1553B8();
// plna signatura: int sub_15541F(int a1, int a2, _WORD *a3, _WORD *a4);
int sub_15541F(int a1, uint16_t a2, _WORD *a3, _WORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: uint8_t sub_1554F9(int a1);
extern uint8_t sub_1554F9();
// plna signatura: int sub_155536();
extern int sub_155536();
// plna signatura: unsigned int sub_155542(int a1);
extern unsigned int sub_155542();
// plna signatura: int32_t sub_155589(int a1, int32_t a2);
extern int32_t sub_155589();
// plna signatura: void sub_1555B1(int a1);
extern void sub_1555B1();
// plna signatura: void sub_1555D8();
extern void sub_1555D8();
// plna signatura: void sub_1555FC(int a1);
extern void sub_1555FC();
// plna signatura: void sub_15562C();
extern void sub_15562C();
// plna signatura: void sub_155650(int a1);
extern void sub_155650();
// plna signatura: void sub_155680();
extern void sub_155680();
// plna signatura: void sub_1556A4(int a1, int a2);
extern void sub_1556A4();
// plna signatura: void sub_1556D4(int a1, unsigned int a2);
extern void sub_1556D4();
// plna signatura: void sub_155704(int a1, unsigned int a2);
extern void sub_155704();
// plna signatura: int sub_155746();
extern int sub_155746();
// plna signatura: bool sub_155752();
extern bool sub_155752();
// plna signatura: bool sub_1557D8();
extern bool sub_1557D8();
// plna signatura: void sub_155861(int a1);
extern void sub_155861();
// plna signatura: int sub_1558B0(int a1, int a2, _DWORD *a3);
int16_t sub_1558B0(int a1, int a2, _DWORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_155951(void *a1, int a2);
int sub_155951(void *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_155C19(int a1, int a2);
extern int sub_155C19();
// plna signatura: int *sub_155C32(int a1, int a2);
int *sub_155C32(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_155E62(unsigned int a1);
extern int sub_155E62();
// plna signatura: void *sub_155F05(int a1);
void *sub_155F05(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_155F76(int a1, unsigned int a2);
extern void sub_155F76();
// plna signatura: int sub_15607C();
extern int sub_15607C();
// plna signatura: bool sub_1560A9();
extern bool sub_1560A9();
// plna signatura: bool sub_1562C0();
extern bool sub_1562C0();
// plna signatura: int sub_156380(int a1);
extern int sub_156380();
// plna signatura: int *sub_156400(int a1);
int *sub_156400(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_156680(int a1);
extern void sub_156680();
// plna signatura: int sub_156870(int a1, int a2);
extern int sub_156870();
// plna signatura: int sub_156CF0(int *a1, void *a2);
int sub_156CF0(int *a1, void *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_156DF0(int *a1);
int sub_156DF0(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int *sub_156EA0(int a1, void *a2);
int *sub_156EA0(int a1, void *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1574B0(int a1, void *a2);
int sub_1574B0(int a1, void *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_157530(int a1, int a2, void *a3);
void sub_157530(int a1, int a2, void *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void InstallDigDriverFromIni_157570();
extern void InstallDigDriverFromIni_157570();
// plna signatura: void sub_1575D0(unsigned int *a1);
void sub_1575D0(unsigned int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1575E0(int a1);
extern int sub_1575E0();
// plna signatura: int *sub_157610(int a1);
int *sub_157610(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_157680(int a1);
extern int sub_157680();
// plna signatura: int *sub_157690(int *a1);
int *sub_157690(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_157740(int a1);
extern int sub_157740();
// plna signatura: _DWORD *sub_157750(_DWORD *a1, int a2, int a3);
_DWORD *sub_157750(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int *sub_157780(int a1, int a2, int a3);
int *sub_157780(int a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1577B0(int a1);
extern int sub_1577B0();
// plna signatura: int sub_1577C0(int a1, int a2);
extern int sub_1577C0();
// plna signatura: int sub_1577D0(int a1);
extern int sub_1577D0();
// plna signatura: int *sub_1577E0(int a1, int a2);
int *sub_1577E0(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_157800(int a1);
extern int sub_157800();
// plna signatura: int *sub_157810(int a1, int a2);
int *sub_157810(int a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_157830(int a1);
extern int sub_157830();
// plna signatura: int sub_157850(int a1, int a2);
extern int sub_157850();
// plna signatura: int sub_157870(int a1);
extern int sub_157870();
// plna signatura: int sub_157890(int a1, int a2);
extern int sub_157890();
// plna signatura: void sub_1578A0(_DWORD *a1);
void sub_1578A0(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_157920(int a1);
extern int sub_157920();
// plna signatura: int sub_157940(int a1);
extern int sub_157940();
// plna signatura: int sub_157960(int a1);
extern int sub_157960();
// plna signatura: int sub_1579B0(int a1, int a2);
extern int sub_1579B0();
// plna signatura: int sub_1579D0(int a1, int a2);
extern int sub_1579D0();
// plna signatura: int sub_1579F0(int a1, int a2);
extern int sub_1579F0();
// plna signatura: int sub_157A10(int a1, int a2, int a3);
extern int sub_157A10();
// plna signatura: int sub_157A30(int a1, int a2);
extern int sub_157A30();
// plna signatura: int sub_157A60(int a1, _DWORD *a2, int a3, int a4);
int sub_157A60(int a1, _DWORD *a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_157B00(int *a1, int a2, int a3, int a4);
int sub_157B00(int *a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_157B90(_DWORD *a1);
char sub_157B90(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool sub_157BF0();
extern bool sub_157BF0();
// plna signatura: bool sub_157CA8();
extern bool sub_157CA8();
// plna signatura: int sub_157CD4(_DWORD *a1);
int sub_157CD4(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_157CDE(int a1);
extern void sub_157CDE();
// plna signatura: void sub_157D3C(_DWORD *a1, int a2);
void sub_157D3C(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_157FA9(_DWORD *a1);
void sub_157FA9(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_157FB9(int a1, _DWORD *a2);
_DWORD *sub_157FB9(int a1, _DWORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1580A3(int a1, int a2, int a3);
extern void sub_1580A3();
// plna signatura: int sub_1581CE(_DWORD *a1, int a2, int a3);
int sub_1581CE(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1582A6(int a1, int a2);
extern int sub_1582A6();
// plna signatura: bool sub_1582C2();
extern bool sub_1582C2();
// plna signatura: bool sub_1582F0();
extern bool sub_1582F0();
// plna signatura: int sub_158450(int a1);
extern int sub_158450();
// plna signatura: int sub_1584A0(int a1, int a2, int a3, int a4);
extern int sub_1584A0(int a1, uint8_t a2, uint8_t a3, uint8_t a4);
// plna signatura: int sub_1585C0(int a1, int a2, unsigned int a3);
extern int sub_1585C0();
// plna signatura: int sub_158680(_DWORD *a1);
int sub_158680(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1586F0(int a1, int a2);
extern int sub_1586F0();
// plna signatura: int sub_158810(int a1, int a2, unsigned int a3);
extern int sub_158810();
// plna signatura: unsigned int sub_158990(int a1, int a2, unsigned int a3, unsigned int a4);
extern unsigned int sub_158990();
// plna signatura: int sub_158B50(int a1, int a2, unsigned int a3, int a4, int a5);
extern int sub_158B50();
// plna signatura: void sub_158FA0(_DWORD *a1);
void sub_158FA0(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_159070(int *a1, int a2);
int sub_159070(int *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_159120(int a1, int a2);
extern void sub_159120();
// plna signatura: _DWORD *sub_159330(_DWORD *a1);
_DWORD *sub_159330(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_159400(int a1);
extern void sub_159400();
// plna signatura: int sub_159440(int *a1);
int sub_159440(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_159B70(int *a1, void *a2);
int sub_159B70(int *a1, void *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_159C40(_DWORD *a1);
int sub_159C40(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int *sub_159CA0(int a1, void *a2);
int *sub_159CA0(int a1, void *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15A340(int a1, void *a2);
int sub_15A340(int a1, void *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15A3C0(int a1, int a2, void *a3);
void sub_15A3C0(int a1, int a2, void *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void InstallMdiDriverFromIni_15A400();
extern void InstallMdiDriverFromIni_15A400();
// plna signatura: void sub_15A460(unsigned int *a1);
void sub_15A460(unsigned int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15A470(char *a1);
int sub_15A470(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_15A4F0(int a1);
_DWORD *sub_15A4F0(int a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15A570(_DWORD *a1);
void sub_15A570(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15A590(int **a1, int a2, int a3);
int sub_15A590(int **a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15A940(_DWORD *a1);
int sub_15A940(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15A980(_DWORD *a1);
void sub_15A980(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15AA50(_DWORD *a1);
void sub_15AA50(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15AAE0(_DWORD *a1);
void sub_15AAE0(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15AB10(int a1, int a2);
extern int sub_15AB10();
// plna signatura: int sub_15AB20(_DWORD *a1, int a2, int a3);
int sub_15AB20(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15AB90(_DWORD *a1, int a2, int a3);
int sub_15AB90(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15AC10(int a1);
extern int sub_15AC10();
// plna signatura: int sub_15AC20(int a1);
extern int sub_15AC20();
// plna signatura: int sub_15AC40(int a1);
extern int sub_15AC40();
// plna signatura: int sub_15AC50(int a1);
extern int sub_15AC50();
// plna signatura: int sub_15AC60(int *a1, int a2, int a3);
int sub_15AC60(int *a1, uint16_t a2, uint16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15ACA0(int *a1, int a2, int a3);
int sub_15ACA0(int *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15ADA0(int *a1, int a2, int a3);
int sub_15ADA0(int *a1, uint16_t a2, uint16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15ADE0(int *a1, int a2, int a3);
int sub_15ADE0(int *a1, uint16_t a2, uint16_t a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15AE20(int a1);
extern int sub_15AE20();
// plna signatura: int sub_15AE50(int a1, int a2, unsigned int a3);
extern int sub_15AE50();
// plna signatura: int sub_15AE80(int a1, int a2);
extern int sub_15AE80();
// plna signatura: void sub_15AEC0(_DWORD *a1, _DWORD *a2, int *a3);
void sub_15AEC0(_DWORD *a1, _DWORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15AF30(_DWORD *a1, int a2);
void sub_15AF30(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15AFC0(int a1, int a2);
extern int sub_15AFC0();
// plna signatura: int sub_15AFE0(int a1, int a2);
extern int sub_15AFE0();
// plna signatura: int sub_15B000(int a1, int a2);
extern int sub_15B000();
// plna signatura: int sub_15B020(int a1, int a2);
extern int sub_15B020();
// plna signatura: int sub_15B040(int a1, int a2);
extern int sub_15B040();
// plna signatura: int sub_15B060(int a1, int a2, int a3);
extern int sub_15B060();
// plna signatura: int sub_15B080(int a1, int a2);
extern int sub_15B080();
// plna signatura: int sub_15B0A0(int a1, int a2);
extern int sub_15B0A0();
// plna signatura: int sub_15B0B0(_DWORD *a1);
int sub_15B0B0(_DWORD *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_15B250(_DWORD *a1, int a2);
_DWORD *sub_15B250(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_15B380(_DWORD *a1, int a2, int a3);
_DWORD *sub_15B380(_DWORD *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15B3C0(int a1, int a2);
extern int sub_15B3C0();
// plna signatura: void sub_15B3E0(int a1, int a2, int a3, unsigned int a4, int a5);
extern void sub_15B3E0();
// plna signatura: int sub_15B490(_DWORD *a1, int a2);
int sub_15B490(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool sub_15B520();
extern bool sub_15B520();
// plna signatura: bool sub_15B814();
extern bool sub_15B814();
// plna signatura: _DWORD *sub_15B840(int a1, int a2, unsigned int a3, unsigned int a4);
_DWORD *sub_15B840(int a1, int a2, unsigned int a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: _DWORD *sub_15B9F5(_DWORD *result, int a2, int a3);
_DWORD *sub_15B9F5(_DWORD *result, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15BA1E(int a1, int a2);
extern void sub_15BA1E();
// plna signatura: void sub_15BA8A(int a1, int a2);
extern void sub_15BA8A();
// plna signatura: bool sub_15BB94(int a1, int a2, int a3);
extern bool sub_15BB94();
// plna signatura: int sub_15BBB9(int a1, int a2, int a3, unsigned int a4, int a5);
extern int sub_15BBB9();
// plna signatura: int *sub_15BFAD(int a1, int a2, int a3, int a4);
int *sub_15BFAD(int a1, int a2, int a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15C125(int *a1);
void sub_15C125(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool sub_15C179();
extern bool sub_15C179();
// plna signatura: int sub_15C24E(int a1, int a2);
extern int sub_15C24E();
// plna signatura: char sub_15C730();
extern char sub_15C730();
// plna signatura: int sub_15C850( int a1, int a2, int a3, int a4);
extern int sub_15C850();
// plna signatura: int sub_15C8A9( unsigned int a1, int a2, int a3, int a4, unsigned int a5, _DWORD *a6);
int sub_15C8A9( unsigned int a1, int a2, int a3, int a4, unsigned int a5, _DWORD *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
uint64_t sub_15C941(int a1, unsigned int a2);
uint64_t sub_15C965(int a1, unsigned int a2);
// plna signatura: int64_t sub_15C971();
extern int64_t sub_15C971();
// plna signatura: int sub_15CA26(int result, int a2, int a3, int *a4);
int sub_15CA26(int result, int a2, int a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15CB10(int result, int a2, int a3, _DWORD *a4);
int sub_15CB10(int result, int a2, int a3, _DWORD *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15CBEE(int a1, uint16_t *a2);
int sub_15CBEE(int a1, uint16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15CD2E(int result);
extern int sub_15CD2E();
// plna signatura: int sub_15CD9C(int a1, uint16_t *a2);
int sub_15CD9C(int a1, uint16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15CF06(int a1);
extern int sub_15CF06();
// plna signatura: void sub_15D2E5();
extern void sub_15D2E5();
// plna signatura: int sub_15D399();
extern int sub_15D399();
// plna signatura: int sub_15D3E7(int a1, int a2);
extern int sub_15D3E7();
// plna signatura: int sub_15D4E1(int a1, int a2, _WORD *a3);
int sub_15D4E1(int a1, int a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15D5B2(int a1, int a2);
extern int sub_15D5B2();
// plna signatura: int sub_15D5F1(int a1, int a2, _WORD *a3);
int sub_15D5F1(int a1, int a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_15D68B();
extern void sub_15D68B();
// plna signatura: int sub_15D6C6(uint8_t ***a1);
int sub_15D6C6(uint8_t ***a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15D741(uint8_t ***a1, uint16_t *a2);
int sub_15D741(uint8_t ***a1, uint16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15D8AB(int a1);
extern int16_t sub_15D8AB();
// plna signatura: _DWORD *sub_15D920(_DWORD *result, int a2);
_DWORD *sub_15D920(_DWORD *result, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15D98E(_DWORD *a1, uint16_t *a2);
int sub_15D98E(_DWORD *a1, uint16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15DBCA();
extern int sub_15DBCA();
// plna signatura: int16_t sub_15DCBA( int result);
extern int16_t sub_15DCBA();
// plna signatura: void sub_15DCEE();
extern void sub_15DCEE();
// plna signatura: void sub_15DD1A();
extern void sub_15DD1A();
// plna signatura: void sub_15DD55();
extern void sub_15DD55();
// plna signatura: bool sub_15DDE1();
extern bool sub_15DDE1();
// plna signatura: int sub_15DE09();
extern int sub_15DE09();
// plna signatura: int sub_15E0F0(unsigned int a1, int a2);
extern int sub_15E0F0();
// plna signatura: int sub_15E108(unsigned int a1, int a2);
extern int sub_15E108();
// plna signatura: int sub_15E124(int a1);
extern int sub_15E124();
// plna signatura: int sub_15E154(unsigned int a1, int a2);
extern int sub_15E154();
// plna signatura: int sub_15E184(unsigned int a1, int a2);
extern int sub_15E184();
// plna signatura: int sub_15E1A0(int a1, int a2, int a3, int a4);
extern int sub_15E1A0();
// plna signatura: int sub_15E1D4(int a1, int a2, int a3, int a4);
extern int sub_15E1D4();
// plna signatura: int sub_15E200(int a1, char *a2, int a3);
int sub_15E200(int a1, char *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15E270(int a1, int a2, int a3, int a4);
extern int sub_15E270();
// plna signatura: int sub_15E2F0(int a1, int a2);
extern int sub_15E2F0();
// plna signatura: int (*sub_15E324(int (*result)()))();
extern int (*sub_15E324(int (*result)()))();
// plna signatura: int sub_15E330();
extern int sub_15E330();
// plna signatura: int (*sub_15E340(int (*result)()))();
extern int (*sub_15E340(int (*result)()))();
// plna signatura: int sub_15E350(unsigned int a1, int a2, unsigned int a3, int a4);
extern int sub_15E350(unsigned int a1, uint8_t a3, int a4);
// plna signatura: void sub_15E37C(unsigned int a1, int a2, uint8_t *a3, int a4);
void sub_15E37C(unsigned int a1, uint8_t *a3, int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15E3A8(int result, int a2, int a3, int a4, unsigned int a5, int a6, int a7);
extern int sub_15E3A8();
// plna signatura: int sub_15E3D8();
extern int sub_15E3D8();
// plna signatura: int sub_15E3E4();
extern int16_t sub_15E3E4();
// plna signatura: int sub_15E3F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
extern int sub_15E3F0();
// plna signatura: int sub_15E650(int a1, int a2);
extern int sub_15E650();
// plna signatura: int sub_15E68C();
extern int sub_15E68C();
// plna signatura: int sub_15E7C8(int a1, int a2, int a3, int a4);
extern int sub_15E7C8();
// plna signatura: int sub_15E814(int a1);
extern int sub_15E814();
// plna signatura: int sub_15E918(int a1, int a2);
extern int sub_15E918();
// plna signatura: int16_t sub_15E990(int a1, int a2, int a3, int a4);
extern int16_t sub_15E990();
// plna signatura: int sub_15EA74(int a1, int a2);
extern int sub_15EA74();
// plna signatura: int sub_15EB04(int a1, unsigned int a2);
extern int sub_15EB04();
// plna signatura: int16_t sub_15EB44();
extern int16_t sub_15EB44();
// plna signatura: int sub_15EBF0(int a1, int a2, int a3, int a4, int a5, unsigned int a6);
extern int sub_15EBF0();
// plna signatura: int sub_15EC70(int a1, int a2);
extern int sub_15EC70();
// plna signatura: int sub_15ECC8( int a1);
extern int sub_15ECC8(char a1);
// plna signatura: int sub_15ED18(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern int sub_15ED18(char a1, int a3, int a4, int a5, int a6, int a7);
// plna signatura: int sub_15EDB4(int a1, int a2, int a3, int a4, int a5, unsigned int a6, int a7);
extern int sub_15EDB4();
// plna signatura: int sub_15EE80(int a1);
extern int sub_15EE80();
// plna signatura: int sub_15EE8C(int a1, int a2, int a3, int a4, int a5);
extern int sub_15EE8C();
// plna signatura: int sub_15EE9C(int a1, void (*a2)(_DWORD));
int sub_15EE9C(int a1, void (*a2)(_DWORD));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15EEC4(int a1);
extern int sub_15EEC4();
// plna signatura: int sub_15EF04();
extern int sub_15EF04();
// plna signatura: int sub_15EF24(int a1);
extern int16_t sub_15EF24();
// plna signatura: int sub_15F014(int a1);
extern int sub_15F014();
// plna signatura: int *sub_15F048();
int *sub_15F048();   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F090();
extern int sub_15F090();
// plna signatura: int sub_15F1E0();
extern int sub_15F1E0();
// plna signatura: int sub_15F248();
extern int sub_15F248();
// plna signatura: int sub_15F300();
extern int16_t sub_15F300();
// plna signatura: int sub_15F32C();
extern int sub_15F32C();
// plna signatura: int sub_15F360(int a1, int a2, int (*a3)(_BYTE *, _DWORD));
int sub_15F360(int a1, int a2, int (*a3)(_BYTE *, _DWORD));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F448(int a1, int (*a2)(_BYTE *));
int sub_15F448(int a1, int (*a2)(_BYTE *));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F4D4(int a1, int a2, int (*a3)(_BYTE *, _DWORD));
int sub_15F4D4(int a1, int a2, int (*a3)(_BYTE *, _DWORD));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F568(int a1, int (*a2)(_BYTE *));
int sub_15F568(int a1, int (*a2)(_BYTE *));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F614(int a1, int (*a2)(_BYTE *));
int sub_15F614(int a1, int (*a2)(_BYTE *));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F6A0(int a1, int a2, int (*a3)(_BYTE *));
int sub_15F6A0(int a1, int a2, int (*a3)(_BYTE *));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F6F4(int a1, int (*a2)(_BYTE *));
int sub_15F6F4(int a1, int (*a2)(_BYTE *));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F738(int a1, void (*a2)(_BYTE *, _DWORD), int a3, int a4);
int sub_15F738(int a1, void (*a2)(_BYTE *, _DWORD));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_15F884(int *a1, int (*a2)(_BYTE *), int a3, int a4);
int sub_15F884(int *a1, int (*a2)(_BYTE *));   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1606F8(int a1, _BYTE *a2, int *a3);
int sub_1606F8(int a1, _BYTE *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160709(int a1, _BYTE *a2, int *a3);
int sub_160709(int a1, _BYTE *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160715(int a1, _WORD *a2, int *a3);
int sub_160715(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160734(int a1, _WORD *a2, int *a3);
int sub_160734(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_160748(int a1, _WORD *a2, int *a3);
char sub_160748(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_160767(int a1, _WORD *a2, int *a3);
char sub_160767(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16077B(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_16077B(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160798(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_160798(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1607AA(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_1607AA(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1607C7(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_1607C7(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1607D9(int a1, _WORD *a2, int *a3);
int sub_1607D9(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1607ED(int a1, _WORD *a2, int *a3);
int sub_1607ED(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1607FC(int a1, _WORD *a2, int *a3);
int16_t sub_1607FC(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_160812(int a1, _WORD *a2, int *a3);
int16_t sub_160812(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160823(int a1, _WORD *a2, int *a3);
int sub_160823(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160844(int a1, _WORD *a2, int *a3);
int sub_160844(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16085A(int a1, _WORD *a2, int *a3);
int sub_16085A(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16087B(int a1, _WORD *a2, int *a3);
int sub_16087B(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160891(int a1, _WORD *a2, int *a3);
int sub_160891(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1608B6(int a1, _WORD *a2, int *a3);
int sub_1608B6(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1608D0(int a1, _WORD *a2, int *a3);
int sub_1608D0(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1608F5(int a1, _WORD *a2, int *a3);
int sub_1608F5(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16090F(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_16090F(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160932(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_160932(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16094A(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_16094A(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16096D(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_16096D(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160985(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_160985(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1609AC(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_1609AC(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1609C8(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_1609C8(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1609EF(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_1609EF(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160A0B(int a1, _BYTE *a2, int *a3);
int sub_160A0B(int a1, _BYTE *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160A38(int a1, _BYTE *a2, int *a3);
int sub_160A38(int a1, _BYTE *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160A60(int a1, _WORD *a2, int *a3);
int sub_160A60(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160AB9(int a1, _WORD *a2, int *a3);
int sub_160AB9(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_160B07(int a1, _WORD *a2, int *a3);
char sub_160B07(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_160B60(int a1, _WORD *a2, int *a3);
char sub_160B60(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160BAE(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_160BAE(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160C05(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_160C05(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160C51(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_160C51(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160CA8(int a1, _BYTE *a2, _BYTE *a3, int *a4);
int sub_160CA8(int a1, _BYTE *a2, _BYTE *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160CF4(int a1, _WORD *a2, int *a3);
int sub_160CF4(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160D24(int a1, _WORD *a2, int *a3);
int sub_160D24(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_160D4F(int a1, _WORD *a2, int *a3);
int16_t sub_160D4F(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_160D81(int a1, _WORD *a2, int *a3);
int16_t sub_160D81(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160DAE(int a1, _WORD *a2, int *a3);
int sub_160DAE(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160E09(int a1, _WORD *a2, int *a3);
int sub_160E09(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160E59(int a1, _WORD *a2, int *a3);
int sub_160E59(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160EB4(int a1, _WORD *a2, int *a3);
int sub_160EB4(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160F04(int a1, _WORD *a2, int *a3);
int sub_160F04(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_160F63(int a1, _WORD *a2, int *a3);
int16_t sub_160F63(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_160FB7(int a1, _WORD *a2, int *a3);
int sub_160FB7(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161016(int a1, _WORD *a2, int *a3);
int16_t sub_161016(int a1, _WORD *a2, int *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16106A(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_16106A(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1610C7(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_1610C7(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_161119(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_161119(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_161176(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_161176(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1611C8(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_1611C8(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161229(int a1, _WORD *a2, _WORD *a3, int *a4);
int16_t sub_161229(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16127F(int a1, _WORD *a2, _WORD *a3, int *a4);
int sub_16127F(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1612E0(int a1, _WORD *a2, _WORD *a3, int *a4);
int16_t sub_1612E0(int a1, _WORD *a2, _WORD *a3, int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_161336(int result, _DWORD *a2, _BYTE *a3);
int sub_161336(int result, _DWORD *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_161357(int result, _DWORD *a2, _BYTE *a3);
int sub_161357(int result, _DWORD *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16137B(int result, _DWORD *a2, _BYTE *a3);
int sub_16137B(int result, _DWORD *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1613A7(int result, int a2, _DWORD *a3, _BYTE *a4);
int sub_1613A7(int result, int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1613D9(int result, _DWORD *a2, unsigned int a3);
int sub_1613D9(int result, _DWORD *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_161405(int result, int a2, _DWORD *a3, _BYTE *a4);
int sub_161405(int result, int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161437(_DWORD *a1, _WORD *a2);
int16_t sub_161437(_DWORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_16145B(_DWORD *a1, _WORD *a2);
int16_t sub_16145B(_DWORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161482(_DWORD *a1, _WORD *a2);
int16_t sub_161482(_DWORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1614B0(_DWORD *a1, _WORD *a2);
int16_t sub_1614B0(_DWORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1614E4(_DWORD *a1, unsigned int a2);
int16_t sub_1614E4(_DWORD *a1, unsigned int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161512(_DWORD *a1, _WORD *a2);
int16_t sub_161512(_DWORD *a1, _WORD *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161546( int result, _DWORD *a2, _BYTE *a3);
int16_t sub_161546( int result, _DWORD *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161562( int result, _DWORD *a2, _BYTE *a3);
int16_t sub_161562( int result, _DWORD *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161581( int result, _DWORD *a2, _BYTE *a3);
int16_t sub_161581( int result, _DWORD *a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1615A2( int result, int a2, _DWORD *a3, _BYTE *a4);
int16_t sub_1615A2( int result, int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1615C9( int result, _DWORD *a2, unsigned int a3);
int16_t sub_1615C9( int result, _DWORD *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1615EA( int result, int a2, _DWORD *a3, _BYTE *a4);
int16_t sub_1615EA( int result, int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161611(_DWORD *a1, int16_t *a2);
int16_t sub_161611(_DWORD *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161630(_DWORD *a1, int16_t *a2);
int16_t sub_161630(_DWORD *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161652(_DWORD *a1, int16_t *a2);
int16_t sub_161652(_DWORD *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161675(_DWORD *a1, int16_t *a2);
int16_t sub_161675(_DWORD *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_16169E(_DWORD *a1, unsigned int a2);
int16_t sub_16169E(_DWORD *a1, unsigned int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1616C1(_DWORD *a1, int16_t *a2);
int16_t sub_1616C1(_DWORD *a1, int16_t *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1616EA(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
int sub_1616EA(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_161716(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
int sub_161716(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_161745(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
int sub_161745(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16177F( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);
int sub_16177F( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1617BF(int result, unsigned int a2, _DWORD *a3, unsigned int a4);
int sub_1617BF(int result, unsigned int a2, _DWORD *a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1617F9( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);
int sub_1617F9( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161839(unsigned int a1, _DWORD *a2, _WORD *a3);
int16_t sub_161839(unsigned int a1, _DWORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_16186B(unsigned int a1, _DWORD *a2, _WORD *a3);
int16_t sub_16186B(unsigned int a1, _DWORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1618A0(unsigned int a1, _DWORD *a2, _WORD *a3);
int16_t sub_1618A0(unsigned int a1, _DWORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1618DC(unsigned int a1, _DWORD *a2, _WORD *a3);
int16_t sub_1618DC(unsigned int a1, _DWORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_16191E(unsigned int a1, _DWORD *a2, unsigned int a3);
int16_t sub_16191E(unsigned int a1, _DWORD *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_16195A(unsigned int a1, _DWORD *a2, _WORD *a3);
int16_t sub_16195A(unsigned int a1, _DWORD *a2, _WORD *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_16199C( int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
int16_t sub_16199C( int result, unsigned int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1619C3( int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
int16_t sub_1619C3( int result, unsigned int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_1619ED( int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
int16_t sub_1619ED( int result, unsigned int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161A1C( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);
int16_t sub_161A1C( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161A51( int result, unsigned int a2, _DWORD *a3, unsigned int a4);
int16_t sub_161A51( int result, unsigned int a2, _DWORD *a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161A80( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);
int16_t sub_161A80( int result, unsigned int a2, int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161AB5(unsigned int a1, _DWORD *a2, int16_t *a3);
int16_t sub_161AB5(unsigned int a1, _DWORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161AE2(unsigned int a1, _DWORD *a2, int16_t *a3);
int16_t sub_161AE2(unsigned int a1, _DWORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161B12(unsigned int a1, _DWORD *a2, int16_t *a3);
int16_t sub_161B12(unsigned int a1, _DWORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161B43(unsigned int a1, _DWORD *a2, int16_t *a3);
int16_t sub_161B43(unsigned int a1, _DWORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161B7A(unsigned int a1, _DWORD *a2, unsigned int a3);
int16_t sub_161B7A(unsigned int a1, _DWORD *a2, unsigned int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_161BAB(unsigned int a1, _DWORD *a2, int16_t *a3);
int16_t sub_161BAB(unsigned int a1, _DWORD *a2, int16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161BE2(int a1, int a2, _DWORD *a3, _BYTE *a4);
char sub_161BE2(int a1, int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161BFE(int a1, int a2, _DWORD *a3, _BYTE *a4);
char sub_161BFE(int a1, int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161C24(int a1, int a2, _DWORD *a3, _BYTE *a4);
char sub_161C24(int a1, int a2, _DWORD *a3, _BYTE *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161C45(int a1, int a2, int a3, _DWORD *a4, _BYTE *a5);
char sub_161C45(int a1, int a2, int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161C70(int a1, int a2, _DWORD *a3, unsigned int a4);
char sub_161C70(int a1, int a2, _DWORD *a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161C91(int a1, int a2, int a3, _DWORD *a4, _BYTE *a5);
char sub_161C91(int a1, int a2, int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161CBC(int a1, int a2, _DWORD *a3, unsigned int a4);
char sub_161CBC(int a1, int a2, _DWORD *a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161CDB(int a1, int a2, _DWORD *a3, unsigned int a4);
char sub_161CDB(int a1, int a2, _DWORD *a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161D04(int a1, int a2, _DWORD *a3, unsigned int a4);
char sub_161D04(int a1, int a2, _DWORD *a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161D26(int a1, int a2, int a3, _DWORD *a4, unsigned int a5);
char sub_161D26(int a1, int a2, int a3, _DWORD *a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161D52(int a1, int a2, _DWORD *a3, unsigned int a4);
char sub_161D52(int a1, int a2, _DWORD *a3, unsigned int a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161D74(int a1, int a2, int a3, _DWORD *a4, unsigned int a5);
char sub_161D74(int a1, int a2, int a3, _DWORD *a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161DA0(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);
char sub_161DA0(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161DC7(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);
char sub_161DC7(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161DF8(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);
char sub_161DF8(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161E27( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, _BYTE *a6);
char sub_161E27( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, _BYTE *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161E60( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
char sub_161E60( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161E8F( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, _BYTE *a6);
char sub_161E8F( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, _BYTE *a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161EC8( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
char sub_161EC8( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161EF5( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
char sub_161EF5( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161F2C( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
char sub_161F2C( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161F5C( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, unsigned int a6);
char sub_161F5C( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, unsigned int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161F96( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
char sub_161F96( int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: char sub_161FC6( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, unsigned int a6);
char sub_161FC6( int a1, int a2, unsigned int a3, int a4, _DWORD *a5, unsigned int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_162000(int a1);
extern int sub_162000();
// plna signatura: int sub_162201(_DWORD *a1, int a2);
int sub_162201(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_162293(int a1);
extern int sub_162293();
// plna signatura: bool sub_1622BF();
extern bool sub_1622BF();
// plna signatura: int sub_1622EE(int a1);
extern int sub_1622EE();
// plna signatura: int sub_162359(int a1);
extern int sub_162359();
// plna signatura: int sub_1623C4(int a1);
extern int sub_1623C4();
// plna signatura: int sub_16242D(int a1);
extern int sub_16242D();
// plna signatura: int sub_162459(int result, int a2);
extern int sub_162459();
// plna signatura: int sub_162559(int a1, int a2, int a3);
extern int sub_162559(int a1, int a2, int8_t a3);
// plna signatura: bool sub_16267C(int a1);
extern bool sub_16267C();
// plna signatura: uint8_t ***sub_162B06(uint8_t ***result, int a2);
uint8_t ***sub_162B06(uint8_t ***result, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_162CA3(uint8_t ***a1, int a2, int a3);
int sub_162CA3(uint8_t ***a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: bool sub_162E63(_DWORD *a1, int a2);
bool sub_162E63(_DWORD *a1, int a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void FatalError_163233(int a1, int a2);
extern void FatalError_163233();
// plna signatura: int sub_1632B0(int a1, int a2);
extern int sub_1632B0();
// plna signatura: int sub_1632E8(int a1, int a2, int a3, int a4);
extern int sub_1632E8();
// plna signatura: bool sub_1633C4(int a1, int a2, int a3, int a4);
extern bool sub_1633C4();
// plna signatura: bool sub_163400(int a1, int a2, int a3, int a4);
extern bool sub_163400();
// plna signatura: int sub_163484();
extern int sub_163484();
// plna signatura: int sub_1634AC(int a1, int a2);
extern int sub_1634AC();
// plna signatura: bool sub_16356C(int a1, int a2);
extern bool sub_16356C();
// plna signatura: int sub_163608(int a1, int a2);
extern int sub_163608();
// plna signatura: int sub_1636A0(int a1, int a2);
extern int sub_1636A0();
// plna signatura: int sub_16371C(int a1, int a2, int a3, int a4, unsigned int a5);
extern int sub_16371C(int a1, int16_t a2, int a4, unsigned int a5);
// plna signatura: int sub_163800(int a1, int a2);
extern int sub_163800();
// plna signatura: bool sub_163B3C( int a1);
extern bool sub_163B3C();
// plna signatura: void sub_163B59(int a1, int a2);
extern void sub_163B59();
// plna signatura: void sub_163B9E();
extern void sub_163B9E();
// plna signatura: void sub_163BFB();
extern void sub_163BFB();
// plna signatura: void sub_163C58();
extern void sub_163C58();
// plna signatura: void sub_163C6D();
extern void sub_163C6D();
// plna signatura: void sub_163C7A();
extern void sub_163C7A();
// plna signatura: void sub_163D80( int a1, double *a2, double a3);
void sub_163D80( int16_t a1, double *a2, double a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_163E0D( int a1, int a2, double *a3, int a4, double a5);
void sub_163E0D( int a1, int a2, double *a3, uint16_t a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: double sub_163E5F( int a1, int a2, int a3, double a4);
extern double sub_163E5F(int a1, int a2, uint16_t a3);
// plna signatura: int64_t sub_163E85(int a1, int a2, int _ESI);
extern int64_t sub_163E85(int a1, int a2, int _ESI);
// plna signatura: double sub_163EAA( int a1, double *a2, double result);
double sub_163EAA( int a1, double *a2, double result);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_164200(unsigned int *a2, unsigned int **a3); (wave 25n: a1 accumulator -> g_smkBitAccum)
extern void sub_164200();
// plna signatura: char sub_1642A0( int a1, _DWORD *a2, int *a4, unsigned int **a5); (wave 25n: a3 accumulator -> g_smkBitAccum)
extern char sub_1642A0();
// plna signatura: int sub_164590(int a1, int a2);
extern int sub_164590();
// plna signatura: int sub_164600( int result, _DWORD *a2, int a4, unsigned int **a5); (wave 25n: a3 accumulator -> g_smkBitAccum)
extern int sub_164600();
// plna signatura: int sub_164690();
extern int sub_164690();
// plna signatura: unsigned int sub_1646A0(int a1, int a2, int a3, int a4, int a5, int a6);
extern unsigned int sub_1646A0();
// plna signatura: int sub_164920(int a1);
extern int sub_164920();
// plna signatura: unsigned int sub_1649E0(unsigned int a1, int a2, int a3);
extern unsigned int sub_1649E0();
// plna signatura: unsigned int sub_164A10(unsigned int a1, int a2);
extern unsigned int sub_164A10();
// plna signatura: int sub_164A40(int a1, unsigned int a2, _DWORD *a3, unsigned int *a4);
int sub_164A40(int a1, unsigned int a2, _DWORD *a3, unsigned int *a4);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int16_t sub_165760(int a1, int a2);
extern int16_t sub_165760();
// plna signatura: int sub_16576C(int a1, int a2);
extern int sub_16576C();
// plna signatura: int sub_165778(int a1, int a2);
extern int sub_165778();
// plna signatura: char sub_165784(int a1, int a2);
extern char sub_165784();
// plna signatura: int sub_165790(int a1, int a2);
extern int sub_165790();
// plna signatura: int sub_1657A0(int a1, int a2);
extern int sub_1657A0();
// plna signatura: int16_t sub_1657B0(int a1, int a2);
extern int16_t sub_1657B0();
// plna signatura: int16_t sub_1657C0(int a1, int a2);
extern int16_t sub_1657C0();
// plna signatura: int16_t sub_1657D0(int a1, int a2);
extern int16_t sub_1657D0(int a1, uint8_t a2);
// plna signatura: char sub_1657DC(int a1, int a2);
extern char sub_1657DC();
// plna signatura: int sub_1657E8(int a1, int a2);
extern int sub_1657E8();
// plna signatura: char sub_1657F4( int a1);
extern char sub_1657F4(char a1);
// plna signatura: int sub_165800(int a1, int a2);
extern int sub_165800();
// plna signatura: int sub_165810(int a1, int a2);
extern int sub_165810();
// plna signatura: int sub_165820(int a1, int a2);
extern int sub_165820();
// plna signatura: int16_t sub_165830(int a1, int a2);
extern int16_t sub_165830();
// plna signatura: char sub_165840(int a1, int a2);
extern char sub_165840(int a1, char a2);
// plna signatura: int sub_16584C(int a1, int a2);
extern int sub_16584C();
// plna signatura: int sub_165858(int a1, int a2);
extern int sub_165858();
// plna signatura: int16_t sub_165868(int a1, int a2);
extern int16_t sub_165868();
// plna signatura: int sub_165874(int a1, int a2);
extern int sub_165874();
// plna signatura: int sub_165884(int a1, int a2);
extern int sub_165884();
// plna signatura: int16_t sub_165894(int a1, int a2);
extern int16_t sub_165894();
// plna signatura: int sub_1658A4(int a1, int a2);
extern int sub_1658A4();
// plna signatura: int16_t sub_1658B4(int a1, int a2);
extern int16_t sub_1658B4(int a1, uint8_t a2);
// plna signatura: char sub_1658C0( int a1);
extern char sub_1658C0(char a1);
// plna signatura: int sub_1658CC(int a1, int a2);
extern int sub_1658CC();
// plna signatura: char sub_1658D8( int a1);
extern char sub_1658D8(char a1);
// plna signatura: int sub_1658E4(int a1, int a2);
extern int sub_1658E4();
// plna signatura: int sub_1658F4(int a1, int a2);
extern int sub_1658F4();
// plna signatura: int sub_165904(int a1, int a2);
extern int sub_165904();
// plna signatura: int16_t sub_165914(int a1, int a2);
extern int16_t sub_165914();
// plna signatura: int16_t sub_165924(int a1, int a2);
extern int16_t sub_165924();
// plna signatura: int sub_165930(int a1, int a2);
extern int sub_165930();
// plna signatura: int sub_165940(int a1, int a2);
extern int sub_165940();
// plna signatura: char sub_16594C( int a1);
extern char sub_16594C(char a1);
// plna signatura: int sub_165958(int a1, int a2);
extern int sub_165958();
// plna signatura: int sub_165968(int a1, int a2);
extern int sub_165968();
// plna signatura: int16_t sub_165978(int a1, int a2);
extern int16_t sub_165978();
// plna signatura: int sub_165988(int a1, int a2);
extern int sub_165988();
// plna signatura: int16_t sub_165998(int a1, int a2);
extern int16_t sub_165998(int a1, uint8_t a2);
// plna signatura: char sub_1659A4( int a1);
extern char sub_1659A4(char a1);
// plna signatura: int sub_1659B0(int a1, int a2);
extern int sub_1659B0();
// plna signatura: char sub_1659BC( int a1);
extern char sub_1659BC(char a1);
// plna signatura: int sub_1659C8(int a1, int a2);
extern int sub_1659C8();
// plna signatura: int sub_1659D8(int a1, int a2);
extern int sub_1659D8();
// plna signatura: int sub_1659E8(int a1, int a2);
extern int sub_1659E8();
// plna signatura: int16_t sub_1659F8(int a1, int a2);
extern int16_t sub_1659F8();
// plna signatura: int16_t sub_165A08(int a1, int a2);
extern int16_t sub_165A08();
// plna signatura: int sub_165A14(int a1, int a2);
extern int sub_165A14();
// plna signatura: int sub_165A20(int a1, int a2);
extern int sub_165A20();
// plna signatura: int sub_165A2C(int a1, int a2);
extern int sub_165A2C();
// plna signatura: char sub_165A38(int a1, int a2);
extern char sub_165A38(int a1, char a2);
// plna signatura: int sub_165A48(int a1, int a2);
extern int sub_165A48();
// plna signatura: int16_t sub_165A58(int a1, int a2);
extern int16_t sub_165A58(int a1, int16_t a2);
// plna signatura: int16_t sub_165A68(int a1, int a2);
extern int16_t sub_165A68();
// plna signatura: int16_t sub_165A78(int a1, int a2);
extern int16_t sub_165A78(int a1, uint8_t a2);
// plna signatura: char sub_165A84( int a1);
extern char sub_165A84(char a1);
// plna signatura: int sub_165A90(int a1, int a2);
extern int sub_165A90();
// plna signatura: char sub_165A9C( int a1);
extern char sub_165A9C(char a1);
// plna signatura: int sub_165AA8(int a1, int a2);
extern int sub_165AA8();
// plna signatura: int sub_165AB8(int a1, int a2);
extern int sub_165AB8();
// plna signatura: int sub_165AC8(int a1, int a2);
extern int sub_165AC8();
// plna signatura: int16_t sub_165AD8( int a1);
extern int16_t sub_165AD8(uint8_t a1);
// plna signatura: int16_t sub_165AE8(int a1, int a2);
extern int16_t sub_165AE8();
// plna signatura: int sub_165AF8(int a1, int a2);
extern int sub_165AF8();
// plna signatura: int sub_165B08(int a1, int a2);
extern int sub_165B08();
// plna signatura: char sub_165B18( int a1);
extern char sub_165B18(char a1);
// plna signatura: int sub_165B28(int a1, int a2);
extern int sub_165B28();
// plna signatura: int sub_165B34(int a1, int a2);
extern int sub_165B34();
// plna signatura: int16_t sub_165B40(int a1, int a2);
extern int16_t sub_165B40(int a1, int16_t a2);
// plna signatura: int16_t sub_165B50(int a1, int a2);
extern int16_t sub_165B50();
// plna signatura: int16_t sub_165B5C(int a1, int a2);
extern int16_t sub_165B5C(int a1, uint8_t a2);
// plna signatura: char sub_165B68(int a1, int a2);
extern char sub_165B68();
// plna signatura: int sub_165B74(int a1, int a2);
extern int sub_165B74();
// plna signatura: char sub_165B80(int a1, int a2);
extern char sub_165B80();
// plna signatura: int sub_165B8C(int a1, int a2);
extern int sub_165B8C();
// plna signatura: int sub_165B9C(int a1, int a2);
extern int sub_165B9C();
// plna signatura: int sub_165BAC(int a1, int a2);
extern int sub_165BAC();
// plna signatura: int16_t sub_165BBC(int a1, int a2);
extern int16_t sub_165BBC();
// plna signatura: int16_t sub_165BCC(int a1, int a2);
extern int16_t sub_165BCC();
// plna signatura: int sub_165BDC(int a1, int a2);
extern int sub_165BDC();
// plna signatura: int sub_165BEC(int a1, int a2);
extern int sub_165BEC();
// plna signatura: int sub_165BFC(int a1, int a2);
extern int sub_165BFC();
// plna signatura: char sub_165C0C(int a1, int a2);
extern char sub_165C0C(int a1, char a2);
// plna signatura: int sub_165C18(int a1, int a2);
extern int sub_165C18();
// plna signatura: int16_t sub_165C20(int a1, int a2);
extern int16_t sub_165C20(int a1, int16_t a2);
// plna signatura: int16_t sub_165C2C(int a1, int a2);
extern int16_t sub_165C2C();
// plna signatura: int16_t sub_165C38(int a1, int a2);
extern int16_t sub_165C38(int a1, uint8_t a2);
// plna signatura: int16_t sub_165C44(int a1, int a2);
extern int16_t sub_165C44(int a1, int16_t a2);
// plna signatura: int sub_165C50(int a1, int a2);
extern int sub_165C50();
// plna signatura: char sub_165C58( int a1);
extern char sub_165C58(char a1);
// plna signatura: int sub_165C64(int a1, int a2);
extern int sub_165C64();
// plna signatura: int sub_165C74(int a1, int a2);
extern int sub_165C74();
// plna signatura: int sub_165C84(int a1, int a2);
extern int sub_165C84();
// plna signatura: int16_t sub_165C94(int a1, int a2);
extern int16_t sub_165C94();
// plna signatura: int16_t sub_165CA4(int a1, int a2);
extern int16_t sub_165CA4();
// plna signatura: int sub_165CB4(int a1, int a2);
extern int sub_165CB4();
// plna signatura: int sub_165CC4(int a1, int a2);
extern int sub_165CC4();
// plna signatura: int sub_165CD4(int a1, int a2);
extern int sub_165CD4();
// plna signatura: char sub_165CE4(int a1, int a2);
extern char sub_165CE4(int a1, char a2);
// plna signatura: int sub_165CF4(int a1, int a2);
extern int sub_165CF4();
// plna signatura: int16_t sub_165D00(int a1, int a2);
extern int16_t sub_165D00(int a1, int16_t a2);
// plna signatura: int16_t sub_165D0C(int a1, int a2);
extern int16_t sub_165D0C();
// plna signatura: int16_t sub_165D1C(int a1, int a2);
extern int16_t sub_165D1C(int a1, uint8_t a2);
// plna signatura: int16_t sub_165D2C(int a1, int a2);
extern int16_t sub_165D2C();
// plna signatura: int sub_165D38(int a1, int a2);
extern int sub_165D38();
// plna signatura: char sub_165D44( int a1);
extern char sub_165D44(char a1);
// plna signatura: int sub_165D54(int a1, int a2);
extern int sub_165D54();
// plna signatura: int sub_165D64(int a1, int a2);
extern int sub_165D64();
// plna signatura: int sub_165D74(int a1, int a2);
extern int sub_165D74();
// plna signatura: int16_t sub_165D84(int a1, int a2);
extern int16_t sub_165D84();
// plna signatura: int16_t sub_165D94(int a1, int a2);
extern int16_t sub_165D94();
// plna signatura: int sub_165DA4(int a1, int a2);
extern int sub_165DA4();
// plna signatura: int sub_165DB4(int a1, int a2);
extern int sub_165DB4();
// plna signatura: int sub_165DC4(int a1, int a2);
extern int sub_165DC4();
// plna signatura: char sub_165DD4(int a1, int a2);
extern char sub_165DD4();
// plna signatura: int sub_165DE0(int a1, int a2);
extern int sub_165DE0();
// plna signatura: int16_t sub_165DEC(int a1, int a2);
extern int16_t sub_165DEC(int a1, int16_t a2);
// plna signatura: int sub_165DFC(int a1, int a2);
extern int sub_165DFC();
// plna signatura: int16_t sub_165E08(int a1, int a2);
extern int16_t sub_165E08();
// plna signatura: int16_t sub_165E14(int a1, int a2);
extern int16_t sub_165E14();
// plna signatura: int sub_165E20(int a1, int a2);
extern int sub_165E20();
// plna signatura: char sub_165E2C( int a1);
extern char sub_165E2C(char a1);
// plna signatura: char sub_165E38(int a1, int a2);
extern char sub_165E38(int a1, char a2);
// plna signatura: int sub_165E48(int a1, int a2);
extern int sub_165E48();
// plna signatura: int sub_165E58(int a1, int a2);
extern int sub_165E58();
// plna signatura: int16_t sub_165E68(int a1, int a2);
extern int16_t sub_165E68();
// plna signatura: int16_t sub_165E78(int a1, int a2);
extern int16_t sub_165E78();
// plna signatura: int sub_165E84(int a1, int a2);
extern int sub_165E84();
// plna signatura: int sub_165E90(int a1, int a2);
extern int sub_165E90();
// plna signatura: char sub_165E9C( int a1);
extern char sub_165E9C(char a1);
// plna signatura: int sub_165EA8(int a1, int a2);
extern int sub_165EA8();
// plna signatura: int sub_165EB4(int a1, int a2);
extern int sub_165EB4();
// plna signatura: int16_t sub_165EC0(int a1, int a2);
extern int16_t sub_165EC0(int a1, int16_t a2);
// plna signatura: int16_t sub_165ED0(int a1, int a2);
extern int16_t sub_165ED0();
// plna signatura: int16_t sub_165EDC(int a1, int a2);
extern int16_t sub_165EDC(int a1, uint8_t a2);
// plna signatura: int16_t sub_165EE4(int a1, int a2);
extern int16_t sub_165EE4(int a1, int16_t a2);
// plna signatura: int sub_165EF0(int a1, int a2);
extern int sub_165EF0();
// plna signatura: char sub_165EF8( int a1);
extern char sub_165EF8(char a1);
// plna signatura: int sub_165F00(int a1, int a2);
extern int sub_165F00();
// plna signatura: int sub_165F0C(int a1, int a2);
extern int sub_165F0C();
// plna signatura: int sub_165F18(int a1, int a2);
extern int sub_165F18();
// plna signatura: int16_t sub_165F24(int a1, int a2);
extern int16_t sub_165F24();
// plna signatura: int16_t sub_165F30(int a1, int a2);
extern int16_t sub_165F30();
// plna signatura: int sub_165F3C(int a1, int a2);
extern int sub_165F3C();
// plna signatura: int sub_165F4C(int a1, int a2);
extern int sub_165F4C();
// plna signatura: int sub_165F58(int a1, int a2);
extern int sub_165F58();
// plna signatura: char sub_165F64(int a1, int a2);
extern char sub_165F64(int a1, char a2);
// plna signatura: int sub_165F74(int a1, int a2);
extern int sub_165F74();
// plna signatura: int16_t sub_165F80(int a1, int a2);
extern int16_t sub_165F80(int a1, int16_t a2);
// plna signatura: int16_t sub_165F8C(int a1, int a2);
extern int16_t sub_165F8C();
// plna signatura: int16_t sub_165F9C(int a1, int a2);
extern int16_t sub_165F9C(int a1, uint8_t a2);
// plna signatura: char sub_165FA8( int a1);
extern char sub_165FA8(char a1);
// plna signatura: int sub_165FB4(int a1, int a2);
extern int sub_165FB4();
// plna signatura: char sub_165FC0( int a1);
extern char sub_165FC0(char a1);
// plna signatura: int sub_165FCC(int a1, int a2);
extern int sub_165FCC();
// plna signatura: int sub_165FD8(int a1, int a2);
extern int sub_165FD8();
// plna signatura: int sub_165FE8(int a1, int a2);
extern int sub_165FE8();
// plna signatura: int16_t sub_165FF4(int a1, int a2);
extern int16_t sub_165FF4();
// plna signatura: char sub_166000(int a1, int a2);
extern char sub_166000(int a1, char a2);
// plna signatura: int sub_16600C(int a1, int a2);
extern int sub_16600C();
// plna signatura: int sub_166018(int a1, int a2);
extern int sub_166018();
// plna signatura: char sub_166024( int a1);
extern char sub_166024(char a1);
// plna signatura: char sub_166030(int a1, int a2);
extern char sub_166030(int a1, char a2);
// plna signatura: int sub_16603C(int a1, int a2);
extern int sub_16603C();
// plna signatura: int16_t sub_166044(int a1, int a2);
extern int16_t sub_166044(int a1, int16_t a2);
// plna signatura: int16_t sub_166050(int a1, int a2);
extern int16_t sub_166050();
// plna signatura: int16_t sub_16605C(int a1, int a2);
extern int16_t sub_16605C(int a1, uint8_t a2);
// plna signatura: char sub_166064( int a1);
extern char sub_166064(char a1);
// plna signatura: int sub_166070(int a1, int a2);
extern int sub_166070();
// plna signatura: char sub_166078( int a1);
extern char sub_166078(char a1);
// plna signatura: int16_t sub_166080(int a1, int a2);
extern int16_t sub_166080();
// plna signatura: int sub_16608C(int a1, int a2);
extern int sub_16608C();
// plna signatura: int sub_166098(int a1, int a2);
extern int sub_166098();
// plna signatura: int16_t sub_1660A4(int a1, int a2);
extern int16_t sub_1660A4();
// plna signatura: int16_t sub_1660B0(int a1, int a2);
extern int16_t sub_1660B0();
// plna signatura: int sub_1660BC(int a1, int a2);
extern int sub_1660BC();
// plna signatura: int sub_1660C8(int a1, int a2);
extern int sub_1660C8();
// plna signatura: int sub_1660D4(int a1, int a2);
extern int sub_1660D4();
// plna signatura: char sub_1660E0(int a1, int a2);
extern char sub_1660E0(int a1, char a2);
// plna signatura: int sub_1660EC(int a1, int a2);
extern int sub_1660EC();
// plna signatura: int16_t sub_1660F8(int a1, int a2);
extern int16_t sub_1660F8(int a1, int16_t a2);
// plna signatura: int sub_166108(int a1, int a2);
extern int sub_166108();
// plna signatura: int16_t sub_166114(int a1, int a2);
extern int16_t sub_166114(int a1, uint8_t a2);
// plna signatura: char sub_16611C( int a1);
extern char sub_16611C(char a1);
// plna signatura: int sub_166128(int a1, int a2);
extern int sub_166128();
// plna signatura: char sub_166130( int a1);
extern char sub_166130(char a1);
// plna signatura: char sub_166138(int a1, int a2);
extern char sub_166138(int a1, char a2);
// plna signatura: int sub_166144(int a1, int a2);
extern int sub_166144();
// plna signatura: int sub_166150(int a1, int a2);
extern int sub_166150();
// plna signatura: int16_t sub_16615C(int a1, int a2);
extern int16_t sub_16615C();
// plna signatura: int16_t sub_166168(int a1, int a2);
extern int16_t sub_166168(int a1, uint8_t a2);
// plna signatura: int sub_166178(int a1, int a2);
extern int sub_166178();
// plna signatura: int sub_166188(int a1, int a2);
extern int sub_166188();
// plna signatura: int sub_166198(int a1, int a2);
extern int sub_166198();
// plna signatura: char sub_1661A8(int a1, int a2);
extern char sub_1661A8(int a1, char a2);
// plna signatura: int sub_1661B8(int a1, int a2);
extern int sub_1661B8();
// plna signatura: int16_t sub_1661C8(int a1, int a2);
extern int16_t sub_1661C8(int a1, int16_t a2);
// plna signatura: int16_t sub_1661D8(int a1, int a2);
extern int16_t sub_1661D8();
// plna signatura: int16_t sub_1661E8(int a1, int a2);
extern int16_t sub_1661E8(int a1, uint8_t a2);
// plna signatura: int16_t sub_1661F4(int a1, int a2);
extern int16_t sub_1661F4(int a1, int16_t a2);
// plna signatura: int sub_166200(int a1, int a2);
extern int sub_166200();
// plna signatura: char sub_16620C( int a1);
extern char sub_16620C(char a1);
// plna signatura: int sub_166218(int a1, int a2);
extern int sub_166218();
// plna signatura: int sub_166224(int a1, int a2);
extern int sub_166224();
// plna signatura: int sub_166230(int a1, int a2);
extern int sub_166230();
// plna signatura: int16_t sub_16623C(int a1, int a2);
extern int16_t sub_16623C();
// plna signatura: int16_t sub_166248(int a1, int a2);
extern int16_t sub_166248();
// plna signatura: int sub_166258(int a1, int a2);
extern int sub_166258();
// plna signatura: int sub_166268(int a1, int a2);
extern int sub_166268();
// plna signatura: int sub_166278(int a1, int a2);
extern int sub_166278();
// plna signatura: int sub_166288(int a1, int a2);
extern int sub_166288();
// plna signatura: int sub_166298(int a1, int a2);
extern int sub_166298();
// plna signatura: char sub_1662A8(int a1, int a2);
extern char sub_1662A8(int a1, char a2);
// plna signatura: int sub_1662B8(int a1, int a2);
extern int sub_1662B8();
// plna signatura: int16_t sub_1662C8(int a1, int a2);
extern int16_t sub_1662C8(int a1, uint8_t a2);
// plna signatura: int16_t sub_1662D4(int a1, int a2);
extern int16_t sub_1662D4(int a1, int16_t a2);
// plna signatura: int sub_1662E0(int a1, int a2);
extern int sub_1662E0();
// plna signatura: char sub_1662EC( int a1);
extern char sub_1662EC(char a1);
// plna signatura: char sub_1662F8(int a1, int a2);
extern char sub_1662F8(int a1, char a2);
// plna signatura: int sub_166304(int a1, int a2);
extern int sub_166304();
// plna signatura: int sub_166310(int a1, int a2);
extern int sub_166310();
// plna signatura: int16_t sub_166320(int a1, int a2);
extern int16_t sub_166320();
// plna signatura: int16_t sub_16632C(int a1, int a2);
extern int16_t sub_16632C();
// plna signatura: int sub_16633C(int a1, int a2);
extern int sub_16633C();
// plna signatura: int sub_16634C(int a1, int a2);
extern int sub_16634C();
// plna signatura: int sub_16635C(int a1, int a2);
extern int sub_16635C();
// plna signatura: int sub_16636C(int a1, int a2);
extern int sub_16636C();
// plna signatura: int sub_16637C(int a1, int a2);
extern int sub_16637C();
// plna signatura: char sub_16638C(int a1, int a2);
extern char sub_16638C(int a1, char a2);
// plna signatura: int sub_16639C(int a1, int a2);
extern int sub_16639C();
// plna signatura: int16_t sub_1663AC(int a1, int a2);
extern int16_t sub_1663AC(int a1, uint8_t a2);
// plna signatura: int16_t sub_1663B8(int a1, int a2);
extern int16_t sub_1663B8(int a1, int16_t a2);
// plna signatura: int sub_1663C4(int a1, int a2);
extern int sub_1663C4();
// plna signatura: char sub_1663D0( int a1);
extern char sub_1663D0(char a1);
// plna signatura: int16_t sub_1663DC(int a1, int a2);
extern int16_t sub_1663DC();
// plna signatura: int sub_1663E8(int a1, int a2);
extern int sub_1663E8();
// plna signatura: int sub_1663F8(int a1, int a2);
extern int sub_1663F8();
// plna signatura: char sub_166404( int a1);
extern char sub_166404(char a1);
// plna signatura: int16_t sub_166410(int a1, int a2);
extern int16_t sub_166410();
// plna signatura: int sub_166420(int a1, int a2);
extern int sub_166420();
// plna signatura: int sub_166430(int a1, int a2);
extern int sub_166430();
// plna signatura: int sub_166440(int a1, int a2);
extern int sub_166440();
// plna signatura: char sub_166450(int a1, int a2);
extern char sub_166450();
// plna signatura: int sub_166460(int a1, int a2);
extern int sub_166460();
// plna signatura: char sub_166470(int a1, int a2);
extern char sub_166470();
// plna signatura: int sub_166480(int a1, int a2);
extern int sub_166480();
// plna signatura: int16_t sub_166490(int a1, int a2);
extern int16_t sub_166490(int a1, uint8_t a2);
// plna signatura: int16_t sub_16649C(int a1, int a2);
extern int16_t sub_16649C();
// plna signatura: int sub_1664A8(int a1, int a2);
extern int sub_1664A8();
// plna signatura: char sub_1664B4( int a1);
extern char sub_1664B4(char a1);
// plna signatura: char sub_1664C0(int a1, int a2);
extern char sub_1664C0();
// plna signatura: int sub_1664CC(int a1, int a2);
extern int sub_1664CC();
// plna signatura: int sub_1664D8(int a1, int a2);
extern int sub_1664D8();
// plna signatura: int16_t sub_1664E4(int a1, int a2);
extern int16_t sub_1664E4();
// plna signatura: SmkFrameStatus sub_1664F0(int a1); (wave 25o: a2/a3/a4 -> g_smkFrameAccum/Output/Cursor globals) - see full decl above
// plna signatura: _BYTE *sub_167320(unsigned int *a1, int a2, int a3);
_BYTE *sub_167320(unsigned int *a1, int a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1676F0(unsigned int *a1, int a2, int a3, int a4, int a5, int a6);
void sub_1676F0(unsigned int *a1, int a2, int a3, int a4, int a5, int a6);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: unsigned int sub_167F20(int a1, int a2);
extern unsigned int sub_167F20();
// plna signatura: int sub_167F40(int a1, unsigned int *a2);
int8_t sub_167F40(int a1, unsigned int *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_168060(int a1, _BYTE *a2);
int sub_168060(int a1, _BYTE *a2);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_168541();
extern int16_t sub_168541();
// plna signatura: int sub_168545();
extern int sub_168545();
// plna signatura: int sub_168549(int a1);
extern int sub_168549();
// plna signatura: int sub_168560(int a1, int a2);
extern int sub_168560();
// plna signatura: char sub_168577(int a1, int a2);
extern char sub_168577();
// plna signatura: void sub_1685E9(int a1);
extern void sub_1685E9();
// plna signatura: int sub_169020(int result, int a2, int a3);
extern int sub_169020(int result, int a2, int8_t a3);
// plna signatura: int sub_1690CF(int a1, int a2);
extern int sub_1690CF(int a1);
// plna signatura: int sub_1690F9(int a1, int a2, uint16_t *a3, int a4);
int sub_1690F9(int a1, int16_t a2, uint16_t *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_16915C(int result, int a2);
extern int sub_16915C(int result, int16_t a2);
// plna signatura: int sub_169169(char *a1, int a2);   /* vlna 160 */
extern int sub_169169(char *a1, int16_t a2);
// plna signatura: void sub_1691A0();
extern void sub_1691A0();
// plna signatura: int sub_1691E7(int *a1, int a2);
int sub_1691E7(int *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_169245();
extern void sub_169245();
// plna signatura: _BOOL1 sub_1692A2( int a1, int a2, _BYTE *a3);
_BOOL1 sub_1692A2( int16_t a1, int16_t a2, _BYTE *a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: void sub_1692C7( int a1, int a2, int a3);
extern void sub_1692C7(int16_t a1, int16_t a2, int a3);
// plna signatura: int sub_1692E4(int a1, int a2);
extern int sub_1692E4(int a1);
// plna signatura: int sub_16933A( int a1);
extern int sub_16933A(uint16_t a1);
// plna signatura: void sub_16937A(char *a1);
void sub_16937A(char *a1);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */
// plna signatura: int sub_1693B6();
extern int sub_1693B6();
// plna signatura: int sub_169410(int a1, int a2);
extern int sub_169410();
// plna signatura: int sub_16945B(int a1);
extern int sub_16945B();
// plna signatura: void sub_16946E();
extern void sub_16946E();
// plna signatura: void sub_16948F();
extern void sub_16948F();
unsigned int sub_1694B7(int offset, int len, int destBase);
// plna signatura: void sub_1694B9( int a1);
extern void sub_1694B9(int16_t a1);
// plna signatura: void *sub_1694D9(void *a1, void *a2, int a3);
void *sub_1694D9(void *a1, void *a2, int a3);   /* vlna 105: skutecny prototyp (ukazatelove argumenty) */

#if 0 /* puvodni Hex-Rays deklarace, jen pro referenci - nekompiluje se */
// Function declarations

void sub_10000(); // weak
// void GameMain_10057(int a1, intptr_t a2, int16_t *a3);
// void MainGameLoop_1049B(int a1, int a2, int a3, int16_t a4, int a5, char *a6);
// int TogglePagesWithAudio_1077D(int a1, int a2, int a3, int16_t *a4);
_DWORD *GetAutoFunction_107AF(_DWORD *result);
int SetAutoFunction_107BA(int *a1);
int (**CallStoredFunction_107C2(int (**result)(void)))(void);
int InitRandomSeed_107CA();
void ParseCommandLine_107E6(int argCount_a1, char** argValues_a2); // opraveno ve vlne 02
int sub_10A0E(char *a1, char *a2);
int CheckGameFiles_10A72();
int LoadLanguageSetting_10C2F();
_BYTE *AllocGameTables_10CB5(int a1, int a2);
char LoadGame_10E2F(int a1, int a2, int a3, int a4);
void SaveGame_1160B(int a1, int a2, int a3, int a4);
char sub_11BE4();
char LoadSettingsFile_11C39(int a1);
void ReadSaveSlotInfo_11C83(int a1);
char sub_11E04(int a1);
int sub_11E56(int a1);
int ReadSaveSettings_11EAE(int16_t a1, int a2);
int nullsub_1(_DWORD); // weak
int ExtractSaveSettings_11F11(int16_t a1, int a2);
int8_t GetSaveGameType_11FCC(int16_t a1);
char sub_1202D();
void LoadSettings_12030();
int64_t GetGameModeName_12175();
int sub_121F0();
char LoadOrResetSettings_12227();
void ClearShips_12268();
char sub_122CC();
void sub_123CE();
int ClearColonies_1241A();
void InitNewGame_12479(int a1, int a2, int a3, int a4, int a5, int a6);
int sub_1279A(_DWORD); // weak
unsigned int InitMainScreenState_1279F(int a1);
int InitDefaultSettings_127E1();
int WriteSettings_12937();
// void sub_12983(int16_t *a1);
int sub_12D75(int a1, int a2, char a3);
int sub_12E08(int16_t a1, int16_t a2);
void LoadLeaders_1307F();
// int sub_13174(int a1, int a2, int16_t *a3);
// int LoadMainScreenGraphics_131C2(int16_t *a1);
int LoadRaceStrings_13652();
// int16_t ProcessTurn_136B3(int a1, int a2, int a3, int a4, int16_t *a5, int16_t a6);
void AutoSave_13822(int a1, int a2, int a3, int a4);
// int EndTurn_13870(int a1, int a2, int a3, int a4, int a5, int16_t *a6, int16_t a7);
int FindSurvivingPlayer_139E8();
int64_t CreateColony_13A3D(int16_t a1, int16_t a2, char a3);
int sub_13FA7(int16_t a1, int16_t a2);
int nullsub_2(_DWORD); // weak
void sub_13FD9(int16_t a1, uint16_t a2);
// void RemoveColonyBuilding_145EA(int16_t a1, uint16_t a2, int a3);
int PlaySoundEffect_147D7(int a1);
int sub_147E7(int16_t a1);
void sub_1487A(int16_t a1);
int sub_14915(int a1);
int sub_149D5(int16_t a1, int16_t a2);
unsigned int sub_14A27();
// int AntaranMessageScreen_14AAC(int16_t a1, int16_t *a2);
int DrawAntaranMessageScreen_14BFD();
int16_t LoadAntaranRoom_14C83();
char GetAntaranMessage_14D7C(int16_t a1);
void PlayFinaleAnimation_14DF7(int a1, int a2, char a3);
int16_t sub_15085(int16_t a1);
void DrawFinaleFrame_150E5(int a1, int a2, int a3, int a4);
int sub_150FB(int result);
// void CouncilScreen_15239(int16_t *a1);
void CouncilWaitForClick_153A0();
void DrawCouncilScreen_15421();
// void CouncilSession_156D4(int a1);
int sub_15B90(uint8_t a1);
void ShowCouncilResult_15BE9();
int sub_15DF8();
void sub_15EBC();
_BOOL2 sub_16021(int16_t a1, int16_t a2, int16_t a3);
void sub_161E4(uint8_t a1, uint8_t a2);
void CouncilVoteDialog_1633C();
// int16_t CouncilAcceptRulingDialog_1660B(int16_t *a1);
// int CheckCouncilMeeting_168AF(int16_t *a1);
char DrawCouncilVotes_1695A();
// int16_t CouncilRulingScreen_169C9(int16_t *a1);
// void CouncilRaceSpeech_16A3F(int16_t a1, int a2, int16_t *a3);
// void DrawCouncilRulingScreen_16AD2(int16_t *a1);
_DWORD *GetRandomCouncilMessage_16BFC();
// void DiplomacyScreen_16C4E(char a1, int16_t *a2);
int DrawDiplomacyScreen_16F00(int a1, int a2, int a3, int a4);
// int16_t sub_17227(int16_t a1, int16_t a2, char a3, int16_t *a4);
// void DiplomacyMenuLoop_1758C(int16_t *a1);
_BOOL1 sub_17847(int16_t a1, int16_t a2, _BYTE *a3);
// int ConfirmDeclareWar_179F4(int16_t *a1);
void *PlayDiplomatAnimation_17B51();
int OpenDiplomatGreetingAnim_17BB2(int a1, int a2, int a3, int a4);
int ShowDiplomatGreeting_17C07(void); // weak
int DrawDiplomatGreeting_17D1D();
void ProposeTreatyMenu_17D5B(int16_t a1, int16_t a2);
void BreakTreatyMenu_180D4(int16_t a1, int16_t a2);
// void ApplyBreakTreaty_18309(int16_t a1, int16_t a2, uint16_t a3, int16_t *a4);
void FormatSurrenderedMessage_18560(int a1);   /* wave 182 */
int FormatDeclaredWarMessage_18596(int a1);
void FormatGiftMessage_185BD(int16_t a1, int16_t a2, int a3);
void FormatDemandMessage_186D3(int a1, int a2, int a3, int a4);   /* wave 182 */
void sub_1883A(int a1, uint16_t a2);
char sub_188E0(int a1, int a2, uint16_t a3, int16_t a4);
char sub_189EC(uint16_t a1);
int FormatTradeOfferMessage_18A97(int a1, int a2, int a3, int a4);   /* wave 182 */
int FormatTechRequestMessage_18AE2(int a1, int a2, int a3);   /* wave 182 */
int FormatExchangeAgreedMessage_18B27(void);
int FormatExchangeRefusedMessage_18B3E(void);
void sub_18B79(int a1, int a2);
void sub_194C5(int a1, int a2);
// void DiplomacyWaitForClick_19919(int16_t *a1);
int sub_19997(int a1, int a2, uint16_t a3);
int sub_19B78(int16_t a1, uint16_t a2, int16_t a3, int16_t a4, int16_t a5);
int sub_19D5F(int a1, int a2, _WORD *a3, int a4);
int DiplomacyChoiceList_19DE8(int16_t a1, int a2, char a3, int a4);
// int DiplomacyPagedList_19F26(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, __int128 a18, int64_t a19, int64_t a20, int64_t a21, int a22, int a23, int a24, int64_t a25);
int ChooseSystemOffer_1A1FD(int16_t a1, int16_t a2, int16_t a3, int a4);
// void DrawChooseSystemOffer_1A42D(int a1, int a2, int a3, int a4, int16_t a5);
void sub_1A44D(int16_t a1, int16_t a2, uint16_t a3, _WORD *a4, int a5);
// int sub_1A507(int16_t *a1, int16_t a2);
int sub_1ABBE(int16_t a1, int16_t a2);
// int AskAcceptExchange_1AC12(int16_t *a1);
void sub_1AEB5(int16_t a1, int16_t a2);
int sub_1AFA0(int16_t a1);
// int sub_1AFA6(int16_t a1, char a2, int16_t *a3, int16_t a4);
// int sub_1B06B(int16_t a1, int16_t a2, uint16_t a3, int16_t *a4);
int AskAcceptCounterOffer_1B1A7(int a1, int a2, uint16_t a3);
int sub_1B35A(int16_t a1, int16_t a2);
int AskAcceptDemand_1B3B5(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// void sub_1B487(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
// void sub_1B5B8(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t a6, _WORD *a7);
// void sub_1B724(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t *a5);
_BOOL2 sub_1B7FB();
int OpenDiplomatAnimation_1B881(int a1);
void DrawDiplomatPortrait_1B92E(int16_t *a1);
int sub_1C417(int16_t a1, int16_t a2);
int ChooseStarSystem_1C479(int16_t a1, char a2, int16_t a3);
// void DrawStarSystemChoice_1C7E8(int a1, int a2, int a3, int a4, int16_t a5);
// void sub_1C873(int16_t a1);
void sub_1C8D9(int16_t a1, int a2);
void ChooseTechTrade_1CB4D(int a1, int a2);
// void ConfirmSurrender_1D0F8(int16_t *a1);
int OfferMoneyDialog_1D237(int16_t a1, int16_t a2, char a3);
int16_t FormatDiplomacyMessage_1D565(int msg, int player, int other, char *out);   /* wave 183: register arguments */
char *sub_1DE17(_BYTE *a1);
// void NetDiplomacyScreen_1DEF8(int16_t *a1);
// void sub_1ED17(int16_t *a1);
// void sub_1ED9C(int16_t a1, char a2, int16_t *a3);
// void sub_1EDE9(int16_t a1, int16_t a2, int a3, unsigned int a4, int16_t *a5);
char sub_1EF5B(int16_t a1, int a2, int a3, int a4);
int sub_1F0BC(int a1, int a2, int a3, int a4);
// int sub_1F12F(int a1, int a2, int16_t *a3);
char sub_1F17D();
char sub_1F230(int a1, uint16_t a2, int a3, int a4);
int ShowWaitingForPlayer_1F34B(int a1);
// void DiplomacyOptionsMenu_1F37C(int a1, int a2, int a3, int16_t *a4);
void SetDiplomacyListHelp_1FC13(int16_t a1, int a2);
int SetDiplomacyScreenHelp_1FD06(int16_t a1);
void sub_1FD80();
void sub_1FEF5();
void sub_1FFED();
char sub_200C3(int16_t *a1, int16_t a2, int a3, int a4);
_BOOL1 sub_20162(int16_t a1);
int sub_201A4();
int sub_201F9();
int sub_2023F();
// int sub_2027E(int a1);
int ShowEventScreen_2031D();
_DWORD *LoadEventPicture_203CB(int16_t a1);
// void sub_20400(int16_t *a1);
int DrawEventScreen_20460();
int16_t LoadEventsBackground_20538();
// void UpdateRandomEvents_206A2(int a1);
// void ShowEventMessage_21371(int a1, int a2);
// char FormatEventMessage_21B6D(__int128 a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, __int128 a10, int64_t a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int64_t a25);
int sub_2223D(int16_t a1);
// void StartRandomEvent_2230A(int16_t a1);
// int16_t sub_22F5C(int16_t a1);
int sub_230B6(int16_t a1);
int sub_2332C(int a1, int16_t a2, int16_t a3);
char sub_233AB(char result);
char sub_233B8(char result);
char sub_233C5(char result);
char sub_233D2(char result, int16_t a2);
char sub_233E6(char result, int16_t a2);
bool IsEvent9Active_233FA();
bool IsEvent25AtColony_2341E(int16_t a1);
bool sub_2346E(char a1);
bool IsEvent16AtColony_234B8(int16_t a1);
bool sub_234E5();
bool IsEvent17AtColony_23509(int16_t a1);
bool sub_23536(int16_t a1);
void sub_23563();
void sub_23780(int16_t a1);
void sub_23833(int16_t a1);
int sub_238A8(int16_t a1, _WORD *a2, _WORD *a3);
int sub_23988(int16_t a1, int16_t a2);
int sub_239E8(int16_t a1, int16_t a2);
int sub_23B28(int16_t a1);
int16_t GetColonyResearch_23B64(int16_t a1);
int PickRandomColony_23D44(int16_t a1);
bool IsColonyResearchBlocked_23DFE(int16_t a1);
int GetColonyEvent_23E60(int16_t a1);
void EndColonyEvents_2401F(int16_t a1);
bool IsEvent25AtStar_242CF(int16_t a1);
int GetStarEvent_242FC(int16_t a1);
int16_t sub_2448F(int16_t a1);
int sub_24511();
void sub_245C4();
// int16_t sub_245FD(int16_t *a1);
int PlayMusic_24677(int result, int16_t a2, int16_t a3);
int StopStreamMusicReset_24831();
int PlayRandomMapMusic_2484F();
// int sub_2490D(int16_t *a1);
int PlayRandomCombatMusic_2496C();
char LoadLbxMessage_249F9(char *a1, int a2, char *a3, int a4);
// char DecodeMessage_24ACA(unsigned int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int a27, int a28, int64_t a29, int a30, int a31, int a32, int a33, int a34, int a35, int a36, int a37);
int DecodeMsgPlayer_24D30(char *a1, int a2, int a3);   /* wave 182: text template thunk */
int DecodeMsgPlayerNum_24D4C(char *a1, int a2, int a3, int a4);   /* wave 182: text template thunk */
int DecodeMsgPlayerStar_24D6A(char *a1, int a2, int a3, int a4);   /* wave 182: text template thunk */
int DecodeMsgPlayerTech_24D83(char *a1, int a2, int a3, int a4);   /* wave 182: text template thunk */
int DecodeMsgTwoPlayersTech_24D9C(char *a1, int a2, int a3, int a4, int a5);   /* wave 182: text template thunk */
int DecodeMsgPlayerTwoTechs_24DC5(char *a1, int a2, int a3, int a4, int a5, int a6);   /* wave 182: text template thunk */
int DecodeMsgTwoPlayers_24DF0(char *a1, int a2, int a3, int a4);   /* wave 182: text template thunk */
int DecodeMsgNum_24E08(char *a1, int a2, int a3);   /* wave 182: text template thunk */
int DecodeMsgStar_24E27(char *a1, int a2, int a3);   /* wave 182: text template thunk */
int DecodeMsgField_24E3E(char *a1, int a2, int a3);   /* wave 182: text template thunk */
int DecodeMsgPlain_24E54(char *a1, int a2);   /* wave 182: text template thunk */
int DecodeMsgPlayerTechPlayer_24E73(char *a1, int a2, int a3, int a4, int a5);   /* wave 182: text template thunk */
int16_t sub_24E96(int a1);
// void PlayIntro_24ED3(int16_t *a1);
// void sub_2518F(int a1, int a2, int16_t *a3);
// int sub_251EF(int16_t *a1);
bool FindSimtexLbx_25259();
// void sub_252A7(int a1);
void sub_252D5();
void sub_2552D();
int sub_25AD2(int16_t a1, int16_t a2);
void sub_25BC6();
void sub_25C7C();
void sub_25DF1();
void sub_2670A();
void sub_2689D(int16_t a1, int16_t a2);
int sub_26BBD(int16_t a1, int16_t a2, int16_t a3);
int sub_26D0D(_DWORD *a1, _DWORD *a2);
int sub_26D12(_DWORD *a1, _DWORD *a2);
void sub_26D19(int16_t a1, int16_t a2, int16_t *a3, int a4, int a5);
_DWORD *GetTradeableTechs_27094(int16_t a1, int16_t a2, unsigned int a3, unsigned int a4, char *a5, _DWORD *a6, int16_t *a7, int16_t a8);
char *sub_2720F(int16_t a1, int a2);
int sub_2736E(int16_t a1, int16_t a2);
int sub_27507(int16_t a1, int16_t a2);
int16_t sub_2755F(int16_t a1, int16_t a2, _WORD *a3);
int sub_276E6(int16_t a1, int16_t a2, char a3);
void sub_277CF();
int sub_286E8(int16_t a1, int16_t a2, int16_t a3);
int sub_28836(int16_t a1, int16_t a2);
unsigned int sub_289C4(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int sub_290DA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
int sub_29480(int16_t a1);
int sub_294DF(int16_t a1);
int sub_295D0(int16_t a1);
int sub_29616();
void sub_29790(int16_t a1);
int sub_29F1B(int16_t a1, int16_t a2, int16_t a3);
// int sub_2A239(int16_t a1, int16_t a2, int a3);
int sub_2A4E8(int16_t a1);
int sub_2A810(int16_t a1, int16_t a2, int16_t a3, int16_t *a4);
// int sub_2ACF9(int16_t a1, int16_t a2, int a3, int *a4, int a5);
_BOOL2 sub_2AED2(int16_t a1, int16_t a2);
int sub_2AFA9(int16_t a1, int *a2);
int sub_2B191(int16_t a1, int a2);
int16_t sub_2B9E3(int16_t a1, int16_t a2);
int sub_2BA5E(int16_t a1);
int sub_2BE25(int16_t a1);
int sub_2C129(int16_t a1, int16_t a2);
int sub_2C555();
void RedrawCombatScreen_2C601(int a1, int a2);
void DrawCombatScreen_2C6BA(int a1);
int16_t DrawCombatInfoPanel_2CBCC(int16_t a1, int16_t a2, int16_t a3);
int sub_2D1ED(int16_t a1, int a2, int16_t a3, int a4);
void sub_2E98D();
char sub_2EB0F(int16_t a1, int16_t a2, char a3, char a4);
void sub_2EB82(int16_t a1, int16_t a2, char a3, char a4);
void sub_2EC55(int16_t a1, int16_t a2, char a3, char a4);
void sub_2ED88(int16_t a1, int16_t a2, char a3, char a4);
int sub_2EF51();
void sub_2F172();
int sub_2F382();
int sub_2F445(int16_t a1, int a2, int16_t a3);
void DrawShipInfoScreen_30631();
void ShipInfoScreen_31F25(int16_t a1);
void DrawShieldArcLabels_32243();
void sub_32735();
int sub_329A4(int16_t a1, int16_t a2, int16_t a3);
int sub_32A20(int16_t a1, int16_t a2);
char sub_32AD1(int16_t a1);
int GetCombatUnitPicture_32B26(int16_t a1, int a2, int a3, int16_t a4);
void sub_32D94(int16_t a1);
_WORD *sub_33156(int16_t a1, _WORD *a2, _WORD *a3);
int sub_33199(int16_t a1, int16_t a2);
int GetCombatUnitScreenPos_339A7(int16_t a1, int a2, int a3);
int SelectCombatUnit_33C05(int16_t a1);
int16_t *sub_33CFA(int16_t a1);
int sub_33DC3(int16_t *a1, int16_t a2, int16_t a3, int a4);
int sub_33F60(int16_t a1, int a2, int16_t a3, int16_t a4);
void sub_34286();
char sub_34454(int16_t a1, _WORD *a2, _WORD *a3);
int GetCombatUnitScreenPos_34543(int16_t a1, _WORD *a2, _WORD *a3);
void sub_3459E(int a1, int a2);
int sub_34921();
void sub_34AB6();
void sub_34C42(int a1, int a2);
void DrawCombatSliderDialog_34EC8();
int CombatSliderDialog_34FC3(int16_t a1, int16_t a2, int a3, _WORD *a4);
int16_t sub_35251(int16_t a1, int16_t *a2, int16_t a3, int16_t a4, int16_t a5);
int sub_35821(int16_t a1, int16_t a2, int a3, int a4);
int sub_35C3A(int result);
void sub_35C56(int16_t a1, int16_t a2, int16_t a3, _WORD *a4, _WORD *a5);
int16_t sub_35C7F(int16_t a1);
int16_t sub_35CAD(int16_t a1);
int sub_35E0C(int16_t a1);
int sub_35E6A(int16_t a1);
int sub_35EAE(int16_t a1);
int sub_35F0A();
int sub_35F4D( int a1);
int sub_35F7E(int16_t a1);
int sub_35FDA(int16_t a1);
int sub_3607A( int a1);
int sub_360AA(int16_t a1);
int sub_36106( int a1);
int sub_36139(int16_t a1, int16_t a2, int16_t *a3);
void CalcDesignCombatStats_36470(int a1);
int sub_366AF(int16_t a1, int16_t a2);
int sub_3677D( int a1);
int sub_367AE( int a1);
int sub_367DF( int a1);
int sub_36810(int16_t a1, _WORD *a2, _WORD *a3, int a4, int16_t a5, int16_t a6, int16_t a7);
int sub_36A63(int16_t a1, int16_t a2, _WORD *a3);
int sub_36B46(int16_t a1);
int16_t sub_36B64(int16_t a1);
int16_t sub_36BE2(int16_t a1);
int sub_36C60(int a1, int16_t a2);
int16_t sub_36C9C(int16_t a1, int a2, int a3, int a4);
void sub_36ED1(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int sub_372BD(int16_t a1, _WORD *a2);
int sub_38312(int16_t a1, int a2, int16_t a3);
int sub_384A8(int16_t a1, _WORD *a2, _WORD *a3);
int16_t sub_38656(int16_t a1);
int sub_3883A(int16_t a1);
int sub_38858(int16_t a1);
int sub_38876(int a1);
int sub_3888C(int a1);
int sub_388A2(int a1);
int sub_388B8(int a1);
int sub_388CE(int a1);
int sub_388E7(int a1);
void sub_3891E(int16_t a1);
int sub_3897A(int16_t a1);
int sub_389E8(int16_t a1, char a2, int16_t a3, int16_t a4);
int sub_38B5E(int a1, unsigned int a2, unsigned int a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
int16_t sub_39406(int16_t a1, int16_t a2);
int16_t sub_39434(int a1, int16_t a2, char a3, int16_t a4, _WORD *a5, _WORD *a6);
int sub_394F7(int a1, int a2, int a3, int16_t a4, int16_t a5, _WORD *a6, _WORD *a7, _WORD *a8);
int sub_39985(int16_t a1, int16_t *a2, int16_t *a3, int a4, int16_t a5, int a6, int16_t a7, int16_t a8, int16_t a9);
int AngleToQuadrant_39DE0(int16_t a1);
int sub_39E15(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_39F1D(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int sub_3A0B9(int16_t a1, int16_t *a2);
// int GetCombatColonyDefenseFlags_3A142(int a1, int a2);
int sub_3A19E(int a1);
int sub_3A3C3(int16_t *a1, int a2, int16_t a3);
int sub_3A6CA(int16_t a1, int a2, int16_t a3);
int sub_3A7AA(int16_t a1, char a2);
void sub_3A812(int16_t a1, char a2);
void sub_3A82F(int16_t a1, int a2, int a3, int16_t a4, int16_t a5, int16_t a6);
int sub_3AC20(int16_t a1, int16_t a2, _WORD *a3, _WORD *a4);
void sub_3AD57(int16_t a1, int16_t a2, int16_t a3, _WORD *a4, _WORD *a5);
int sub_3AFB3(int16_t a1);
_BOOL1 sub_3AFE5(int16_t a1, int16_t a2);
char sub_3B004(int16_t a1, int16_t a2);
void sub_3B077(int a1, int16_t a2);
int sub_3B332(int16_t a1, int16_t a2, int16_t a3);
int sub_3B3ED(int16_t a1, int16_t a2, int a3);
_BYTE *sub_3B4C0(int16_t a1, int a2, int a3);
void sub_3B627(int16_t a1, int16_t a2);
int16_t sub_3BB3D(int16_t a1);
int sub_3BB50(int16_t a1);
void RemoveMissile_3BC80(int16_t a1);
_BOOL1 sub_3BCCD(int16_t a1, int16_t a2, int16_t a3);
int sub_3BD2C(int16_t a1);
void sub_3C2DC(int16_t a1, int a2, int a3, int a4);
void sub_3C834();
void sub_3C892(int a1, int16_t a2, int a3, int16_t a4);
char *sub_3CC24(int16_t *a1, _WORD *a2, int16_t a3, int16_t a4, uint8_t a5);
int sub_3CC9C(int16_t a1, int16_t a2, int16_t a3);
// int sub_3CD21(uint16_t a1, char a2, int16_t a3);
_BOOL1 sub_3CE4F(int16_t a1);
char sub_3CEB7(int16_t a1, int16_t a2, int a3, int16_t a4);
int16_t *sub_3D21D(int16_t *result);
_BOOL1 IsInCombatView_3D259(int16_t a1, int16_t a2);
int sub_3D299(int16_t a1);
int sub_3D2DF(int a1, int a2, int a3);
void RetargetMissile_3DDD8(int16_t a1);
int sub_3DF8D(int16_t a1);
int sub_3DFE0(int16_t a1, int16_t a2);
// int sub_3E095(uint16_t a1, int16_t a2, int a3, char a4);
_BOOL1 IsCombatUnitInStasis_3E563(int16_t a1);
_BOOL1 sub_3E57C(int16_t a1);
int16_t sub_3E598(int16_t a1, int a2, int a3);
int sub_3E7A9(int16_t a1, _WORD *a2);
bool sub_3EA09(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int GetDirection16_3F5F1(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_3F628(int16_t a1, int a2, int a3, int a4);
int sub_3F923(int16_t a1);
unsigned int sub_3F95F(int16_t a1, int16_t a2, int a3);
void sub_3FA61(int16_t a1, int16_t a2, int16_t a3);
int sub_3FBFE(int a1);
int16_t sub_3FCD8(int a1, int16_t a2, int a3, _BYTE *a4);
int16_t ShowMessageBoxSimple_3FDAA(int a1, int a2);
int sub_3FDB4(int16_t a1, int16_t a2);
int sub_3FEF2();
int sub_40034(int result, int16_t a2, int16_t *a3, int16_t *a4, int16_t *a5, int16_t *a6, int16_t *a7);
int RunTacticalCombat_40148(int16_t *a1, int a2, int16_t *a3, int a4, int16_t a5, int16_t a6, char *a7, _DWORD *a8);
int sub_40C2A(int16_t a1, int16_t a2);
char GetMonsterName_40CC3(int16_t a1, char *a2);
char sub_40D40(char *a1, _DWORD *a2, int16_t a3, int16_t a4, int16_t a5);
char *sub_416CF(int16_t *a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6);
int16_t sub_41E88(int16_t a1);
int sub_41F20(int16_t a1);
void sub_41F80(int16_t a1, int16_t a2);
int sub_420C0(int16_t a1);
int sub_4213B(int16_t a1);
void sub_4215C(int16_t a1, int16_t a2);
void sub_4221F(int16_t a1, int16_t a2);
int sub_42371(int a1, int a2);
// void sub_423F6(int a1);
int sub_4257E(int16_t *a1, int16_t a2, int16_t a3);
void CalcBombardment_4267B(int a1);
int sub_42744(int16_t *a1, int16_t *a2);
_DWORD *sub_42781(int16_t *a1, int16_t a2, int a3);
int sub_429EE(int16_t a1);
bool sub_42A27(int16_t a1);
int sub_42ABF(int16_t a1);
int sub_42B0F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int sub_42B70(int16_t a1);
void sub_42DE8();
int sub_42E66(int16_t a1);
int sub_42E9C(int16_t *a1, int16_t *a2);
// void TacticalCombatLoop_42F7F(int a1, int a2, int16_t a3);
void sub_44EA4(int16_t a1);
// void sub_45507(int16_t a1, int a2, int a3);
_BOOL1 sub_4584C(int16_t a1, int16_t a2);
_BOOL1 sub_4586C(int16_t a1, int16_t a2);
int sub_4588C(int result);
int sub_45964(int16_t a1);
void sub_4602A();
void SetupCombatControls_465D0();
int sub_48EDF(int a1, int a2);
char sub_48F49(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
_BYTE *sub_49043();
// int CalcShieldStrength_494A8(int16_t a1, int a2);
int sub_4954A(int16_t a1, int a2);
// void ScrollCombatViewByMouse_49A41(int a1, int a2);
void CenterCombatView_49D09(int a1, int a2);
int GetCombatUnitSize_49ED1(int16_t a1, _WORD *a2, _WORD *a3);
void sub_4A4E4(int16_t a1);
int sub_4A575(int di);
void ApplyPlasmaWebs_4A5CE(int a1);
void RechargeShields_4A790();
int GetColonyBaseSize_4A884(int16_t a1);
int SetupAntaresCombatPlanet_4A8D3();
// void SetupColonyDefense_4A9E9(int16_t a1, int16_t a2);
void SetupCombatPlanet_4AA36(int16_t a1, int16_t a2);
int LoadCombatPlanetPicture_4B01A(int16_t a1);
bool CombatUnitHasWorkingSystem_4B0D3(int16_t a1, int16_t a2);
char sub_4B11E(int16_t a1, int16_t a2, int16_t a3);
void FinishCombat_4B184(int16_t a1, int16_t a2, int16_t a3);
void StoreUnitToShip_4B9E1(int16_t a1);
// void SetupCombatBase_4BBD5(uint16_t a1, int16_t a2);
int sub_4C9F6(int16_t a1);
void PrepareShipInfoUnit_4CB1E(int a1, int a2, int a3, int16_t a4);
int sub_4CFE7();
void sub_4D10E(int16_t a1, int16_t a2);
void sub_4D141();
void sub_4D18E();
// int sub_4D78E(int16_t a1);
void sub_4DAB2();
void sub_4DD6B();
char AddRelationEvent_4E3B5(int a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
void sub_4EA03(int a1, int16_t a2, int16_t a3, int16_t a4, int a5);
void sub_4EB06();
char sub_4F0DC(int a1, int16_t a2);
int sub_4F59B(int16_t a1, int16_t a2, char a3);
signed int sub_4F694(int16_t a1, int16_t a2);
int sub_4F93B(int16_t a1, int a2, int16_t a3, int a4, int16_t a5, int16_t a6, int16_t a7);
unsigned int sub_4FD30(int16_t a1, int16_t a2);
int sub_4FE25(int16_t a1, int16_t a2);
int sub_50028(int16_t a1, int16_t a2);
int sub_5008B(int16_t a1);
unsigned int sub_50164(int16_t a1, int16_t a2);
void sub_501CA(int16_t a1, int16_t a2);
void sub_50827(int16_t a1, int16_t a2, char a3, char a4);
void sub_5090C();
int sub_50AD1();
void sub_50B57();
void sub_50DAC();
int GetPlayerRelation_50FDF(int16_t a1, int16_t a2);
void DeclareWar_51078(int16_t a1, int16_t a2);
void BreakTreaty_5138E(int16_t a1, int16_t a2);
void CancelResearchTreaty_5175B(int16_t a1, int16_t a2);
void CancelTradeTreaty_519AC(int16_t a1, int16_t a2);
void CancelTribute_51C02(int16_t a1, int16_t a2);
int sub_51DCE(int16_t a1, int16_t a2);
int sub_51E3B(int16_t a1, int16_t a2);
int sub_51E98(int16_t a1, int16_t a2);
int sub_51FE5(int16_t a1, int16_t a2);
int sub_52049(int16_t a1, int16_t a2, int16_t a3);
void SignResearchTreaty_52150(int16_t a1, int16_t a2);
void SignTradeTreaty_5223F(int16_t a1, int16_t a2);
int sub_5232E(int16_t a1, int16_t a2, int16_t a3);
int LowerRelations_524C3(int16_t a1, int16_t a2);
void MakePeace_524FB(int16_t a1, int16_t a2);
void sub_52602();
int CanProposeTreaty_5265E(int16_t a1, int16_t a2, uint16_t a3);
int sub_5272D(int a1, int16_t a2, uint16_t a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8, _WORD *a9);
int sub_53146(int16_t a1, int16_t a2, int a3, int16_t a4);
int sub_533F4(int16_t a1, int16_t a2, _WORD *a3);
void sub_534C9(int16_t a1, int16_t a2, _WORD *a3);
void sub_5356C(int16_t a1, int16_t a2, _WORD *a3);
int sub_5360F(int16_t a1, int16_t a2, _WORD *a3);
int sub_536BC(int16_t a1, int16_t a2, _WORD *a3);
void sub_53723(int16_t a1, int16_t a2, int16_t a3, int16_t a4, _WORD *a5);
void sub_539D9(int16_t a1, int16_t a2, int16_t a3, int16_t a4, _WORD *a5, _WORD *a6);
int16_t sub_53E96(int16_t a1, int16_t a2);
void sub_53EDB();
int sub_54CC0(int16_t a1, int16_t a2);
int sub_54D4D(int16_t a1, int16_t a2);
int16_t *CalcDesignCombatRatings_54D80(const uint8_t *a1, int16_t *a26, _WORD *a27, int16_t *a28);
int CalcShipCombatRatings_54E5B(int a1, _WORD *a2, _WORD *a3, _WORD *a4);
void sub_54FBF(int16_t a1);
char CreateAntaranDesign_5514C(type_ship_design *a1, int a2);
void CreateAntaranRaider_55161(int16_t a1);
void CreateAntaranMarauder_5542C(int16_t a1);
void CreateAntaranIntruder_55738(int16_t a1);
void CreateAntaranInterdictor_55B12(int16_t a1);
void CreateAntaranHarbinger_55F67(int16_t a1);
char sub_56460(int16_t a1, char *a2);
void TranslateShipNames_56484();
char CreateColonyShipDesign_564CD(int16_t a1, int a2);
void CreateOutpostShipDesign_56586(int16_t a1, int a2);
int CreateTransportDesign_5663E(int16_t a1, int a2);
int GetBestDrive_56726(int16_t a1);
int GetBestShield_5679E(int16_t a1);
int GetBestComputer_5680D(int16_t a1);
int16_t GetBestArmor_5685F(int16_t a1);   /* vlna 101: vraci index v EAX */
int16_t GetBestWeapon_568EB(int a1);
int16_t sub_5699C(int a1);
int sub_56A3A(int16_t a1, int16_t a2);
int16_t GetBestPointDefense_56A78(int a1);
int16_t sub_56B26(int a1);
int16_t GetBestMissile_56BFA(int a1);
int GetBestKnownWeapon_56CA2(int16_t a1);
int sub_56D3A(int16_t a1, int16_t a2);
int16_t sub_56E04(int a1);
int16_t sub_56E72(int a1);
int16_t sub_56EF0(int a1);
int16_t sub_56F6E(int a1);
int16_t sub_56FEC(int a1);
int sub_57072(int16_t a1);
int16_t sub_5709F(int a1);   /* vlna 150 */
void sub_57112(int16_t a1);
void sub_57197(int16_t a1);
void sub_572AB(int16_t a1);
void sub_573C7();
void sub_574A1(int a1);
int sub_57566(int16_t a1, int a2);
int16_t GetPlayerDriveSpeed_57597(int16_t a1);
int16_t GetDriveSpeed_575D6(int16_t a1, int16_t a2);
int16_t sub_57617(int16_t a1, int16_t a2);
int16_t sub_57651(int16_t a1);
int16_t sub_5765D(int16_t a1);
void AddDefaultWeapons_57675(int a1, int16_t a2, int16_t a3);
int16_t InitShipDesign_57871(int16_t a1, int16_t a2, int a3);
void UpgradeShipToBestParts_5794B(int16_t a1);
int sub_57A02(int a1, int16_t a2);
int sub_57B1C(int a1, int16_t a2);
int sub_57C0B(int a1, int16_t a2);
void sub_57D14(int a1, int16_t a2);
char sub_57E1B(int a1, int16_t a2);
void sub_57F2C(uint8_t *a1);
void sub_58088(int16_t a1);
void UpgradeShipDrives_580F5();
int sub_581F3(int16_t a1);
int16_t sub_582BF(const uint8_t *a1);
int CalcStructurePoints_58330(int16_t a1, char a2, int16_t a3);
int sub_58387(int16_t a1, int a2, int a3, int a4);
int CalcShipArmorPoints_58425(int16_t a1);
void CreateAvengerDesign_58487(int a1);
int LoadShipColorPalette_585E0(int16_t a1, int a2);
int GetShipPictureOf_58678(int16_t a1);
int sub_58697(int16_t a1, int16_t a2);
int GetShipPicture_5869B(int16_t a1, int16_t a2);
int nullsub_3(_DWORD); // weak
int sub_586D4(uint16_t *a1, int16_t a2);
int sub_5874B(_DWORD *a1, int16_t a2);
int sub_587B3(uint16_t *a1, int16_t a2, int16_t a3);
int sub_58807(_DWORD *a1, int16_t a2, int16_t a3);
_WORD *sub_58853(int16_t a1, int a2, int16_t *a3);
int sub_589D6();
char LoadKenText_58F1E(int a1, char *a2, int16_t a3);
int sub_58F4A(int16_t a1);
// int LoadCustomRaceGraphics_58FC3(int16_t *a1);
void sub_59053(int a1, int a2, int16_t a3);
int DrawCustomRacePicks_59105();
void DrawCustomRaceScreen_596A5();
int sub_59FA1();
int CustomRaceScreen_5A3BC(int a1, int a2, int16_t a3, int a4); // vlna 70: vraci 0/1
void sub_5AAD4();
void LoadCustomRacePicks_5AD97(int a1);
int StoreCustomRacePicks_5AE38(int a1);
int sub_5AEF4();
int16_t sub_5AF69(int a1);
void sub_5B0AA(int16_t a1);
int sub_5B14A(int a1, int16_t a2);
void sub_5B4CD(char *a1);
void sub_5B5A5(int a1);
int sub_5BC24(int a1);
_DWORD *LoadRacePresets_5BC74(int a1, int a2);
void DrawRaceSelectScreen_5BD97();
char sub_5C20E(int16_t *a1, int16_t a2, int a3);
int sub_5C25B();
// void RaceSelectScreen_5C510(int16_t *a1);
void sub_5CF37();
int sub_5D03C(int16_t *a1, int a2, int a3);
int DrawRaceNameScreen_5D273();
// int RaceNameScreen_5D2BB(char *a1, int a2, int16_t *a3);
bool ShipHasWorkingSpecial_5D393(int16_t a1, int16_t a2);
char sub_5D3DB(int16_t a1);
void RebuildShipList_5D41E();
void sub_5D618();
int16_t sub_5D689(int16_t a1, int a2, int16_t a3);
void sub_5D87C(int16_t a1, int16_t a2);
void sub_5D953();
_BYTE *RemoveFleetHead_5DD84(int16_t a1);
int16_t sub_5DDA9(int16_t result, int16_t a2, int16_t a3);
int sub_5DDE0(int16_t a1);
int sub_5DE49(int16_t a1, int a2, int16_t *a3);
int sub_5DEFD(int a1, int a2);
// int LoadTechNames_5DF0A(int a1, int a2, int16_t *a3);
// void InitTechTables_5E1E3(int a1, int a2, int a3, int16_t *a4);
int sub_5E3FF(int16_t a1, int a2, int16_t a3);
int sub_5E481(int16_t a1, int16_t a2);
void sub_5E55F(int16_t a1);
int sub_5EAE9(int a1);
int16_t GetPlayerComputerRating_5EB39(int16_t a1);
unsigned int sub_5EE27(uint16_t a1, int16_t a2);
int sub_5EED4(int16_t a1);
unsigned int CalcShipRawFirepower_5EF09(int16_t a1, int16_t a2);
unsigned int CalcShipFirepowerVsShields_5EF17(int16_t a1, int16_t a2);
unsigned int CalcShipFirepower_5EF4B(int16_t a1, int a2, int16_t a3);
int sub_5F2C3(int16_t a1, int a2, int a3, int a4);
int sub_5F2F6(int16_t a1, int a2, int a3, int a4);
_WORD *sub_5F379(int a1, int a2);
int sub_5F524(int a1, int a2);
int sub_5F5A3(int a1, int a2);
int sub_5F64C(int a1, int a2);
int sub_5F747(int16_t a1, int16_t a2);
int GetPlayerShieldStrength_5F871(int16_t a1, int a2);
int sub_5F8D1(int a1, int16_t a2);
_BOOL1 sub_5F927();
int sub_5F968(int16_t a1);
int sub_5F9A0(int16_t a1);
int sub_5F9EA(int16_t a1);
int sub_5FA87(int16_t a1);
int sub_5FD8C(int a1, int16_t a2);
int sub_5FE14(int a1, int16_t a2, int16_t a3, int a4, int a5, int16_t *a6);
int sub_600BF(int a1, int a2, int16_t a3, int16_t *a4);
int sub_601AC(int16_t a1, int a2, int16_t *a3, int16_t a4);
int16_t sub_60362(int a1, int16_t *a2, int a3, int a4, int16_t a5, uint16_t *a6);
int sub_60779(int a1, int a2, int16_t *a3, int16_t a4, uint16_t a5);
int16_t sub_608AF(int a1, _WORD *a2);
int sub_60A5D(int16_t a1, int a2, int16_t *a3, int a4);
signed int sub_60B59(int a1, int a2, _WORD *a3, int16_t *a4, _WORD *a5, _WORD *a6, int16_t *a7, _WORD *a8, _WORD *a9, int16_t *a10, _WORD *a11);
int sub_6147F(int16_t a1, int a2, int16_t *a3, int16_t a4, int16_t a5);
int16_t sub_616A5(int16_t a1, int a2, int16_t a3);
_DWORD *LoadHumanPlayersGraphics_625CA();
// void *sub_6264E(int16_t *a1);
int16_t DrawHumanPlayersScreen_626D6();
int sub_627DD(_WORD *a1, int16_t *a2, _WORD *a3);
// void HumanPlayersScreen_628E2(int16_t *a1);
int sub_62BB7();
int sub_62BEA(int a1);
// void sub_62C70(int a1, int16_t *a2);
void sub_62E98();
void sub_63035();
void sub_63156();
int sub_63259(int result, int16_t a2, int *a3, _BYTE *a4, int16_t *a5);
int sub_63312(int16_t a1, int16_t a2);
_BOOL1 sub_633D5(int16_t a1, int16_t a2);
_BOOL1 sub_633FE(int16_t a1, int16_t a2);
void sub_63577(int a1, int a2, int a3, int a4);
int sub_63848();
void sub_638A9();
void sub_63B5A();
char sub_63B8F(int16_t a1, int a2);
int sub_63D0A(int a1, int16_t a2, int16_t a3, char a4);
// void UpdateAntarans_63D92(int16_t a1);
int sub_63DDA();
int sub_63E4C();
int sub_63E73();
int16_t sub_63E9E();
char sub_63EDD();
int16_t BuildAntaranDefensiveForce_63F9C();
int16_t BuildAntaranOffensiveForce_63FCB();
int16_t BuildAntaranForce_63FF0(int16_t *a1, int a2, int a3, char a4);
int sub_64311(int16_t a1, int a2, int16_t *a3);
int sub_64395();
// char LogAntaranShips_643A0(int16_t a1);
int sub_645A4(int16_t a1);
char sub_645EC();
char sub_646BD();
int sub_646F9(int16_t a1);
int sub_6474B(int16_t a1);
int16_t sub_6478D();
int sub_647D7();
int sub_6481B();
int16_t sub_6485F(int16_t result);
char sub_64883(int a1, char *a2, char *a3, int a4);
char DebugPause_6497C();
unsigned int sub_64A02(uint16_t *a1, _WORD *a2, _WORD *a3);
void sub_64B94(int a1, int a2, int a3);
int16_t sub_65288(_WORD *a1, _WORD *a2);
int16_t sub_654DD(int16_t a1);
int sub_654EA();
// void sub_65539(int a1, int a2, int16_t *a3);
char sub_6558C(int16_t a1, int16_t a2, int a3, int a4);
void sub_65758();
void sub_65853();
void sub_65923(int a1);
void sub_65A2B(int a1, int a2);
void sub_65B25(int16_t a1, int16_t a2);
void sub_65C32(int16_t a1, int16_t a2);
void DrawChooseWeaponArc_65CFA();
void sub_65F33();
// void sub_6603E(int16_t *a1);
int16_t sub_6626E();
int sub_663B8();
char sub_6649D(int16_t *a1, int a2, int a3);
int sub_6667C();
_BOOL1 sub_666F5();
int sub_66742();
char sub_6678C(char a1);
int sub_66810(char a1);
void sub_67BC7(int a1);
void sub_67CCF(int16_t a1);
void *sub_67E50();
int sub_67E9C(int16_t a1, int16_t a2, _WORD *a3, _WORD *a4);
_WORD *sub_67F5C(_WORD *result);
int16_t sub_67F9F();
void sub_67FFC(int16_t a1);
int sub_68177();
char sub_6825F(int16_t a1);
void sub_6828D();
// int16_t sub_6831F(int16_t a1, int16_t a2, int16_t a3);
void sub_68413();
int sub_686CB(int a1, int16_t a2);
// int16_t sub_68755(int16_t *a1);
// int sub_68D3D(int16_t a1, _WORD *a2, int16_t *a3, int a4);
int16_t sub_68E78(int a1, int16_t a2, int16_t a3);
void sub_6908A(int a1);
int ValidateWeaponArc_691A3(char *a1);
void TryAddDesignWeapon_6921B(int16_t a1);
int16_t sub_69529(int16_t a1);
int sub_6953B(int16_t a1);
void ChooseWeaponArc_69583();
int DrawFrameRect_69E2F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
int sub_69E59(int a1, int a2);
unsigned int sub_69E62();
char sub_6A3E5();
int16_t GetWeaponModDamageBonus_6A406(int16_t result, _WORD *a2, _WORD *a3);
int16_t GetWeaponMountMultiplier_6A636(int16_t result, _WORD *a2, _WORD *a3);
void GetScreenDesign_6A6A1(int a1);
int sub_6A7C8(int16_t a1, int16_t a2);
int sub_6AB1B();
int sub_6AB4E();
void sub_6AB9A();
_BOOL1 sub_6AD3E();
// int DesignComputerClick_6AD7C(int result, _WORD *a2, _WORD *a3, int16_t *a4);
char sub_6AE96(int16_t a1);
// int16_t sub_6AF9B(int16_t a1, _WORD *a2, int16_t *a3);
void sub_6B0EF(int16_t a1, int a2, _WORD *a3);
int sub_6B247();
void sub_6B342(int16_t a1, int16_t a2);
int sub_6B3B4(int16_t a1);
void sub_6B428(int16_t a1);
int16_t sub_6B4D7(int16_t a1);
int sub_6B519(int16_t a1, int16_t a2);
int sub_6B577(int a1, int a2);
int CalcDesignArmor_6B77B();
char CalcDesignCombatSpeed_6B7CF(int a1, int a2, int a3, int a4);
int DesignHasSpecial_6B7FF(int result, int16_t a2);
char sub_6B82A(int a1);
char sub_6B84A(int a1);
int CalcSpeedByLoad_6B86A(int a1, int a2, int a3, int a4);
char sub_6B8D2();
int16_t sub_6B8DB();
int16_t sub_6B8E5();
int GetDesignShieldStrength_6B8EF();
int CalcDesignStructure_6B91A();
int16_t GetDesignCost_6B949();
// void ShipDesignScreen_6B9B2(int a1, int a2, int16_t *a3);
void sub_6C087(int16_t a1);
void sub_6C287(int16_t a1);
char GetWeaponDamageText_6C47E(int a1, char *a2, int16_t a3, int16_t a4);
int DrawShipDesignScreen_6C6CD();
void sub_6C704();
char GetShipName_6C897(int a1, int a2, int16_t a3, char *a4);
int16_t sub_6C8F9(int16_t a1, _WORD *a2, _WORD *a3, int16_t *a4, int16_t *a5);
// void sub_6C98D(int a1, int a2, int a3, int16_t *a4);
int16_t CountKnownTechPrereqs_6D048(int16_t a1, int16_t a2);
int sub_6D0DE(int a1, char a2);
int sub_6D10F(char a1);
char sub_6D167();
char sub_6D191();
int sub_6D1B4(int16_t a1, int16_t a2, uint16_t a3, int16_t a4);
void DrawDesignInfo_6D29C();
int16_t sub_6E091(int16_t a1);
int sub_6E1A0(int16_t a1, int *a2);
int16_t SetBlinkingFont_6E240(int16_t a1, int16_t a2);
int16_t sub_6E2E8(int16_t a1);
int sub_6E316(int16_t a1);
int16_t sub_6E369(int16_t a1, int16_t a2);
int sub_6E38E(int16_t a1, int16_t a2, int16_t a3);
int CalcDesignShieldPoints_6E3D3(int a1, int a2, int a3);
_BOOL2 CanAddWeapon_6E571();
int sub_6E60E(int16_t a1, int16_t a2, char a3);
int sub_6E69E(int16_t a1, uint16_t a2);
int16_t TechLevel_6E70A(int16_t a1, int16_t a2);
int sub_6E777();
int sub_6E81F();
int sub_6E862();
int sub_6E8DA(int16_t a1);
void sub_6EA48(int16_t a1, int16_t a2);
int sub_6EC74(int16_t a1, int a2, int16_t a3, uint16_t a4, int16_t a5);
_BOOL2 IsBeamWeapon_6EDAE(int16_t a1);
int sub_6EDC6(int16_t a1);
int CalcWeaponDamage_6EE8E(int a1, int16_t a2, int16_t a3, int16_t a4, uint16_t a5, int16_t a6);
int16_t GetWeaponType_6EFEB(int16_t a1);
char GetWeaponArcText_6EFF8(char result, _BYTE *a2);
int GetWeaponModsText_6F07F(int16_t a1, char *a2);
char sub_6F11C(int16_t a1);
int sub_6F1CC(uint16_t a1);
char *GetTechDescLbxName_6F23C(char *a1);
int sub_6F280();
int sub_6F52D();
void sub_6F544(int16_t a1, int16_t a2);
int sub_6F5C1(int16_t a1, int16_t a2, int16_t a3, char a4);
int sub_6F826(void);
int sub_6F83B(void);
int sub_6F850(void);
int SetSaveScreenHelp_6F865(void);
int SetSettingsScreenHelp_6F87A(void);
void sub_6F88F(int16_t a1);
void sub_6F95F(int a1);
void sub_6F9BD(int a1, int16_t a2);
int sub_6FAC0(void);
int sub_6FAD5(void);
void sub_6FAEA(int16_t a1, int16_t a2);
int sub_6FB1F(int16_t a1, int16_t a2);
int sub_6FB5E(void);
_DWORD *GetHelpEntryTitle_6FBEA(char *a1, int16_t a2);
void sub_6FC59(int a1, int a2);
int sub_6FC7E(int result, int16_t a2, int16_t a3, int16_t a4);
int SaveHelpList_6FCAB();
void RestoreHelpList_6FCCE();
int sub_6FD10(int a1, int16_t a2);
int sub_6FD24(int16_t a1, int16_t a2);
_BOOL1 sub_7020A(int a1);
_BOOL1 sub_7022D(int16_t a1);
int sub_702C5();
int sub_702E5();
void sub_702EA(int16_t a1, int a2, int a3, int a4, int16_t a5, int16_t a6);
int16_t sub_704A6(int a1, int a2, int a3, int a4, int a5, int16_t *a6);
int16_t sub_70602(int a1, int16_t a2, int a3, int16_t a4, int16_t a5, int16_t *a6);   /* wave 164 */
int sub_7078B(int a1, int a2, int a3, int a4);
void sub_70875();
void sub_70F02(int16_t a1, int16_t a2);
int sub_7109B();
int16_t sub_71198(uint16_t a1);
int16_t sub_711E6(int a1);   /* wave 161 */
int16_t sub_712D8();
int sub_712E1();
int16_t sub_71315(int16_t a1, int16_t *a2, int16_t *a3, _WORD *a4);
int sub_7139F(int16_t a1, _WORD *a2, _WORD *a3);
void sub_713CE(char *a1);
int sub_71465(int16_t a1);
char sub_714A1(int16_t a1);
void DrawFleetDestinationInfo_71506();
int16_t sub_71A17();
int16_t sub_71A37(int16_t a1);
int sub_71B0E(int16_t a1, int a2);
char sub_71B1C();
int sub_71B91();
int16_t sub_71C01();
char sub_71CE7();   /* wave 163 */
char sub_71DD8(int16_t a1);   /* wave 163 */
char sub_71F35(int16_t a1);   /* wave 163 */
char sub_7209D(int16_t a1);   /* wave 163 */
int16_t sub_721EB();
void sub_7226A(int16_t a1);
void sub_7229E(int16_t a1, char a2);
char sub_72346(int16_t a1);   /* wave 163 */
_BOOL1 sub_724CF(int16_t a1);
int sub_724E8(int a1, int16_t a2);
char sub_7252F(int16_t a1);
int sub_72590();
_BOOL1 sub_72617();
_BOOL1 IsFleetOwnedByCurrentPlayer_72651(int16_t a1);
int64_t sub_7267D(_WORD *a1, _WORD *a2, _WORD *a3, uint16_t *a4, _WORD *a5, _WORD *a6, uint16_t *a7, uint16_t *a8, _WORD *a9, int16_t *a10);
int sub_72A65();
int16_t sub_72AE4(intptr_t a1, _WORD *a2);   /* vlna 154 */
char sub_72B33(int a1, int a2, char a3);
int GetSelectedShipsScrapValue_72E61();
int sub_72EA6(int a1);
int ShowCannotReceiveOrders_72EDF(int a1);
int sub_72F19();
// int DrawFleetsScreen_72F92(int16_t a1);
// int sub_732D6(int16_t a1, int a2, int a3);
int sub_734A9(int16_t a1);
void sub_734F1(int16_t a1);
void sub_737A2();
void sub_73873();
// void FleetsScreen_73980(int a1, int16_t *a2, char *a3);
_DWORD *sub_744CD(int a1, int16_t a2, int a3, char a4);
void sub_74502();
void sub_745A5(int a1, int a2);
void sub_7464A();
int sub_74900();
void sub_74937();
int sub_749F0(int a1, int16_t a2, _WORD *a3, _WORD *a4);
char sub_74AB4(int a1, int16_t a2, char a3);
// char ConfirmScrapShip_74AFE(int a1, int16_t *a2, int a3, int a4);
int sub_74E04(int result);
int sub_74E4A();
int sub_74ED8();
_BOOL1 sub_74F14();
int sub_74F51(int16_t a1);
char sub_74F8A(int16_t a1);
char CanRelocateBetweenStars_74FAA(int16_t a1, int16_t a2);
char CanRelocateToStar_75035(int16_t a1, char a2);
char SelectRelocationStar_75180(int16_t *a1, int16_t *a2, int16_t a3);
int CancelShipRelocation_7522B(int16_t a1);
void sub_7527A(int16_t a1);
int sub_75398();
int16_t *sub_753F2(int16_t a1);
void sub_7545C(int16_t a1);
void sub_755D2();
int16_t sub_7563F(int16_t a1);
int sub_75802(int result);
void sub_758D9(int16_t a1);
int sub_75943(int16_t a1);
int sub_75970(int16_t a1, int16_t a2);
int sub_75999(int16_t a1, int a2);
int sub_759D3();
char sub_759D9(int16_t a1);
// int sub_75B5F(int16_t a1, int a2, int a3, int16_t *a4, int16_t a5);
int16_t sub_75B80(int16_t *a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
void SendFleetToStar_75D48(int16_t a1);
char sub_75F79(_WORD *a1, _WORD *a2);
int sub_75FE2();
int sub_76028(int16_t a1, _WORD *a2, _WORD *a3);
int sub_760D1(int16_t a1, int a2, int a3, int a4);
char sub_76127(int16_t a1);
void DrawFleetLocationInfo_761A5();
void DrawShipDetails_7670E(int16_t a1);
int sub_76F22(int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);
int sub_77048(int a1, int a2, int a3, int a4);   /* vlna 101 */
int sub_772BF(_DWORD, _DWORD, _DWORD, _DWORD); // weak
int16_t sub_772C4(char a1);
int sub_77393();
int16_t sub_773B7(int16_t a1, _WORD *a2, _WORD *a3);
int16_t ShowMessage_77423(int a1);
int sub_77433(_DWORD); // weak
int16_t ShowWarningDialog_7743A(int a1);
int ConfirmDialog_77658(int a1);
int DrawWarningDialog_77860();
int DrawConfirmDialog_778E4();
void sub_77961();
int16_t sub_779FC(int a1, int a2);
int sub_77A74(uint16_t a1, int16_t a2, int16_t a3, int a4, int a5);
int16_t *sub_77AE6(int16_t a1, int16_t a2);
int16_t *GetPlanetName_77B28(int16_t a1);
char *GetPlanetNameRaw_77B42(int16_t a1);
int sub_77B4E();
int sub_77BB1(int result);
int sub_77BF1();
int sub_77C07(int16_t a1, int16_t a2);
char sub_77C59(int16_t a1, int16_t a2);
char sub_77C78(int16_t a1, int16_t a2);
char sub_77C97(int16_t a1, int16_t a2);
char sub_77CB6(int16_t a1, int16_t a2);
char sub_77CD5(int16_t a1, int16_t a2);
char sub_77CF4(int16_t a1, int16_t a2);
char sub_77D13(int16_t a1, int16_t a2);
int16_t sub_77D32(int16_t a1, int16_t a2);
int16_t sub_77D69(int16_t a1, int16_t a2, int16_t a3);
char sub_77D8E(int16_t a1, int16_t a2, int16_t a3);
char sub_77DB2(int16_t a1, int16_t a2, int16_t a3);
char sub_77DD6(int16_t a1, int16_t a2, int16_t a3);
int16_t sub_77DFA(int16_t a1, int16_t a2, int16_t a3);
char FormatPlanetName_77E1F(int16_t a1, char *a2, char a3);
_BOOL1 sub_77EED();
char sub_77F5D(int16_t a1);
int sub_77F73(int16_t a1);
int GetShipListOwner_77FE9(int16_t a1);
int16_t GetShipOwner_77FF5(int16_t a1);
int16_t GetFleetFirstShip_78013(int16_t a1);
int BuildPlayerShipList_7802A(int a1, int a2, int a3);
_BOOL1 sub_780D3();
_BOOL1 sub_78182(int16_t a1);
int sub_7819E(int16_t a1, int16_t a2);
char sub_7826A(int16_t a1, int16_t a2);
char sub_782ED(int16_t a1);
// int sub_7832B(int16_t a1, int a2);
int16_t GetFleetHead_7836A(int a1);   /* vlna 158 */
char sub_78398();
int16_t sub_783ED(int16_t a1);
char sub_7843D(int16_t a1, int a2);
_BOOL1 sub_78457(int16_t a1, int16_t a2);
int16_t *GetPlayerNameStr_78477(int16_t a1);
char GetPlayerName_784A0(int16_t a1, char *a2);
int16_t sub_784F0(int16_t a1, int16_t a2);
void sub_78507();
int RedirectAllRelocations_785EC(int result, int16_t a2);
int sub_7862B(int a1, int16_t a2, _WORD *a3);
int sub_786E9(int16_t a1, int16_t a2);
int sub_7872E(int16_t a1);
int16_t sub_78770(int16_t a1);
int sub_787EA(int16_t a1, int16_t a2, int16_t a3);
int sub_78800(int a1);   /* vlna 147 */
int sub_78879(int16_t a1);
int16_t sub_78889(int16_t a1);
int16_t sub_788A2(int16_t a1);
int sub_788AE(int a1);
void sub_789D4();
int sub_78ABA(int16_t a1);
int16_t sub_78B93(int16_t a1);
int16_t sub_78BB2(int16_t a1);
int16_t sub_78BCF(int16_t a1);
int sub_78BEC(int16_t a1);
_BOOL1 sub_78C5B(int16_t a1);
_BOOL1 sub_78C94(int16_t a1, int16_t a2);
int16_t sub_78CDB(int16_t a1, int16_t a2);
int sub_78D3E(int16_t a1);
_BOOL1 sub_78D71(int16_t a1, int16_t a2);
int DecodeShipLocation_78E07(int result);
int sub_78E2D(int16_t a1, int16_t *a2);
void ValidatePlanetOrbits_78E67();
_BOOL1 StarHasContactedColony_78F4B(int16_t a1);
char HasContactWith_78FB8(int16_t a1, int16_t a2);
void DecreaseMapZoom_78FE6();
_BOOL1 sub_79001(int16_t a1);
_BOOL1 sub_79037(int16_t a1);
int GetMapScaleForZoom_790A4(int16_t a1);
int BuildPlayerColorRamp_79138(int16_t a1, uint16_t a2, char *a3, char a4);
int ScaleToMapScale_7926C(int16_t a1);
int ScaleFromMapScale_7927F(int a1);
_BOOL2 IsNormalStar_792A9(int16_t a1);
int sub_792C3();
void sub_7962C();
int sub_7966E(int16_t a1);
int16_t IncreaseMapZoom_796BF();
int IncreaseMapZoomChecked_796E2();
void sub_7971F();
int sub_79756();
int sub_797DD();
char sub_7987A(int16_t a1);
_BOOL1 sub_798C4(int16_t a1);
int16_t sub_798D2();
int GetMapZoomIndex_79917();
int CountStarOwners_79979(int16_t a1);
int CountStarColonies_799F7(int a1, int a2, _WORD *a3, char a4);
char sub_79AE8(int16_t a1);
char CountStarPlanets_79B2D(int16_t a1);
int sub_79B73(int16_t a1);
char sub_79BAE(int16_t a1);
int sub_79BEB(int16_t a1, int16_t a2);
int nullsub_4(_DWORD); // weak
_BOOL1 sub_79C1D(int16_t a1);
int16_t GetStarPlanet_79C54(int16_t a1, int16_t a2);
char GetPlanetIndexInSystem_79C6B(int16_t a1);   /* vlna 125: vraci poradi planety v soustave */
int16_t sub_79CD2(int16_t a1, int16_t a2);
int sub_79CF9(int a1, int a2);
_BOOL1 HasColonyAtStar_79D1C(int16_t a1, int16_t a2);
_BOOL1 sub_79D40(int a1);
_BOOL1 sub_79D48(int a1);
int sub_79D50(int a1, int a2);   /* vlna 146: sourozenec sub_79CF9, bajt +40h */
int sub_79D68(char a1, int16_t a2);
_BOOL1 sub_79D86(int a1, int16_t a2);
int sub_79DEA(int a1, int a2);   /* vlna 148: sourozenec sub_79D68, bajt +3Dh */
_BOOL1 IsPlayerOmniscient_79E06(int16_t a1);
char IsStarExploredBy_79E32(char a1, int16_t a2);
_BOOL1 sub_79E4D(char a1, int16_t a2);
int sub_79E8D(int16_t a1);
int RandomPreserveSeed_79F05(unsigned int a1);
int sub_79F26(int a1, int16_t a2, char a3);
int sub_79FA6();
int sub_79FDB();
int SetMapLabelFont_7A00A(int16_t a1, char a2, uint8_t a3);
char ApplySoundSettings_7A06C();
int16_t sub_7A0D9(int16_t a1);
_BOOL1 IsOrionStar_7A115(int16_t a1);
_BOOL1 HasStarOnlyOutposts_7A133(int16_t a1);
int GetStarDisplayOwner_7A1A8(int16_t a1, int16_t a2);
int ShowMessageByType_7A25F(_BYTE *a1, int a2, int16_t a3);
int sub_7A352(int a1);
int sub_7A371(int result, int a2, int16_t *a3);
int FindStarAt_7A3E3(int16_t a1, int16_t a2);
int GetMapLabelFont_7A440();
char sub_7A47A(int16_t a1, _WORD *a2);   /* vlna 127: vraci cl */
char sub_7A523(int16_t a1);
int sub_7A54F();
_DWORD *sub_7A586(int a1, int a2, int16_t a3, _WORD *a4, _WORD *a5);
int sub_7A5F7(int16_t a1, int16_t a2, int16_t a3, int a4, int a5, int16_t a6);
int sub_7A795();
int16_t sub_7A7CF();
void sub_7A7EC();
_BOOL1 sub_7A7F6();
void LoadHStrings_7A816();
char *GetHString_7A990(uint16_t a1);
// void sub_7A9B1(int a1, char *a2, int16_t *a3);
int sub_7AA05();
char *GetFontsLbxName_7AA33(char *a1);
int SaveLanguageIni_7AA79();
int GetHeroDataLbxName_7AAD3(_DWORD *a1);
void sub_7AB13(int a1, int a2);
int sub_7ABA6(int a1);
void sub_7ABD7();
int sub_7AC30(int16_t a1, int a2, _WORD *a3);
void AssignHomeStarNames_7AC71();
char sub_7AD13(int a1, int a2);
// void sub_7B020(int a1, int a2, int a3, int16_t *a4);
int sub_7B0B4(int16_t a1, int16_t a2);
int sub_7B0FB(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void EnsureHomeSystemPlanets_7B11A(int16_t a1);
// int16_t EnforceMinSatellites_7B22B(int16_t a1, int16_t a2, int16_t *a3, int16_t a4);
int sub_7B45C(int16_t a1, uint8_t a2, int16_t a3);
int sub_7B4B4(int16_t a1);
uint8_t *sub_7B4DA(int16_t a1, int16_t a2);
int sub_7B5B2(int16_t a1, int16_t a2);
int sub_7B5D3(int16_t a1, char a2);
int sub_7B5E4(int16_t a1, int16_t a2);
void sub_7B631();
int GenerateGalaxy_7B8CD();
int sub_7BBB6();
int sub_7BBBC();
int PickOrionSwapStar_7BD87();
int sub_7BF5D(int a1, int a2, int a3, int a4);
void sub_7C107(int16_t a1, int16_t a2, int a3);
_BOOL1 sub_7C396(int16_t a1);
int CreatePlanetAtOrbit_7C3C4(int16_t a1, int16_t a2, int16_t a3, char a4);
void SetupHomeSystems_7C4AF();
void ShufflePlayerOrder_7C6EF(int a1);
int sub_7C73D(int16_t a1);
void PlaceHomeWorlds_7C78E();
_BOOL1 sub_7C8E6(int16_t a1);
int16_t PickRandomStarPlanet_7C94E(int16_t a1);
char UpgradeGuardedPlanet_7C9EE(uint8_t *a1, int16_t a2);
char sub_7CB7C(uint8_t* a1, int16_t a2);
int16_t sub_7CCB5(int16_t a1);
int sub_7CDA3(_WORD *a1, _WORD *a2);
int sub_7CDC0(_DWORD *a1, _DWORD *a2);
void sub_7CDC5();
_BOOL1 sub_7D036();
int DrawSaveSlotList_7D061(_WORD *a1, _WORD *a2);
_DWORD *sub_7D892();
// int sub_7D8F3(uint16_t a1, int16_t a2, int16_t *a3);
void sub_7D954(int a1);
void sub_7DA13();
// void GameMenuScreen_7DD41(int a1, int16_t *a2, char *a3);
void GameSettingsScreen_7E00F(_WORD *a1);
void ChooseSaveSlot_7E154(int a1);
// int sub_7E514(int a1, int a2, int16_t *a3);
// int sub_7E59A(int a1, uint16_t a2, int16_t *a3);
void GetFileDateString_7E609(int a1, _BYTE *a2);
char *sub_7E6C1(uint16_t a1, char *a2, char *a3);
void sub_7E752(int a1);
void DrawSaveGameList_7E7FF(int a1, int a2, int a3, int a4);
char LoadMonthNames_7E913();
// _DWORD *sub_7EA5C(int a1, int a2, int a3, int16_t *a4);
// int sub_7ED66(int a1, int a2);
_DWORD *sub_7EDC4(int16_t *a1);
_DWORD *sub_7EDD9(int16_t *a1, uint16_t a2);
_DWORD *sub_7EDF2(int16_t *a1, int a2, int a3, uint16_t a4);
_WORD *sub_7EFEF();
char sub_7F14C();
void DrawGameMenuScreen_7F206();
// void sub_7F701(int a1, int a2);
void DrawGameSettingsScreen_7FA28();
void LoadSaveScreen_8012F(int a1, int a2);
int sub_803D9();
char InitMainMenu_804B7(_WORD *a1);
void LoadSaveSlotNames_80556();
void sub_80658(char *a1);
int sub_806A2(char *a1, int16_t a2);
int16_t ConfirmSaveGame_80715(_WORD *a1);
char ConfirmLoadGame_807A6(_WORD *a1);
int sub_80841();
int sub_8086D(void);
void sub_80892();
int sub_80918(char a1);
void sub_809AE(int16_t a1);
int SetupMainMenuButtons_80AE4();
int sub_80C6F(char a1, int a2);
char sub_80C8A(int16_t a1, int a2);
int PlayMainMenuAnimation_80DB4(int a1, int a2, int a3, int a4);
// char sub_810C7(int16_t *a1);
void sub_81147();
int sub_81381();
void sub_81395();
int sub_8139F();
// void DrawMainMenuScreen_813A4(int16_t *a1);
int sub_8152B();
int sub_81547(int a1, int a2);
// void ShowCredits_8156B(int a1, int a2, int16_t *a3);
// void MainMenuScreen_816F2(int a1, int a2, int a3, int16_t *a4);
// void sub_81ABE(int a1, int a2, int a3, int16_t *a4);
char *GetCreditsLbxName_81B7C(char *a1);
int sub_81CD3(uint8_t a1, int a2, uint8_t a3);
int InitCheatCodes_81D15(int a1, int a2);
unsigned int sub_81D73();
unsigned int sub_821A6(uint16_t *a1, uint16_t *a2, _WORD *a3, _WORD *a4);
void sub_822AF();
_DWORD *AllocMainScreenBuffers_82348();
int16_t sub_8238B(int16_t a1, int16_t a2);
// int sub_8249C(int16_t *a1);
// int ProcessAudienceRequests_8250C(int16_t *a1);
void sub_825A8(int a1, _WORD *a2, int a3, int a4);
// int16_t ApplyCheatCode_82809(int a1, char *a2);
void sub_82AC1();
int sub_82BE8(int result, int16_t a2, char a3);
int sub_82CB7(int result, int16_t a2, char a3);
int sub_82D82();
int sub_82D9B();
int WorldToMapCoords_82DC8(_WORD *a1, _WORD *a2);
int16_t sub_82DFF(int16_t *a1, int16_t *a2, int16_t a3);
_BOOL1 sub_8302C(int16_t *a1, int16_t a2, int16_t a3);
int16_t TryOpenColonyScreen_8310E(char *a1, _WORD *a2);
// void sub_831B1(int a1, char a2, int16_t a3, int16_t *a4);
int16_t sub_83411(_WORD *a1, char a2, int a3);
// int HandleAudienceRequest_8354E(int a1, int a2, int16_t *a3);
void sub_83669(int16_t a1);
void sub_83741(int16_t a1);
void sub_83B02(int16_t a1);
void sub_83BF9();
char sub_83D06();
void sub_83DEA();
void sub_83EFD(int a1, int a2, int a3, int a4, int16_t a5, int16_t a6, int16_t a7);
int sub_84357();
void sub_843B3();
int DrawMainMapArea_8440E();
// void DrawMainScreenView_84555(_DWORD *a1);
// void sub_849CC(int16_t a1);
void DrawMainScreenFrame_84A95(int16_t a1);
void sub_84BCE();
// void sub_84DB2(int16_t a1);
int16_t DrawMainScreen_84E9D();
void sub_84F8F();
void DrawStarBackground_8500F();
void sub_8520C();
void sub_85320();
void DrawAudienceRequest_853D3();
int sub_854C0();
void DrawMapStars_85550();
void sub_85593();
char sub_85656(int16_t a1, int16_t a2, char a3);
_WORD *sub_856F7(int a1, int16_t a2, _WORD *a3, _WORD *a4);
_WORD *sub_8574E(int16_t a1, int16_t a2, int16_t a3, _WORD *a4, _WORD *a5);
int sub_857F8(int16_t a1, int16_t *a2, int16_t *a3);
int16_t sub_8590A(int16_t a1, int16_t a2, int16_t a3);
int MapPosToScreen_85ABF(int16_t a1, int16_t a2, _WORD *a3, _WORD *a4);
int sub_85AEC();
int16_t sub_85B71(int16_t a1);
int GetStarMapPosition_85B93(int16_t a1, _WORD *a2, _WORD *a3);
int16_t sub_85BDD();
void PrepareStarName_85C8A(int a1, int a2, _BYTE *a3, char *a4, int16_t **a5);
void sub_85F2F();
// void sub_85FF2(int a1);
int16_t sub_86076(int16_t a1);
_BOOL1 sub_860C3();
_DWORD *sub_86111();
// void MainScreen_86188(char *a1);
// void sub_87644(int a1, int a2, int16_t *a3);
// void sub_87698(int a1, int a2, int16_t *a3);
void sub_876DB();
void sub_87720();
int DrawStarName_87768(int16_t a1, char a2, int a3, int a4);
void DrawSelectedStarLabel_879BC(int a1, int a2, uint8_t a3);
void DrawSelectedStarName_87AF9(int16_t a1);
void sub_87BAE();
void sub_88B0A(int16_t a1, int16_t a2);
char PaintSharedStarName_88B5B(int16_t a1, char *a2, int16_t **a3);
void DrawStarNames_88CB7();
// int16_t sub_88D39(char a1, int a2, int a3, int16_t *a4);
int sub_88E5A();
int sub_88F5D();
int sub_88FDD(int16_t a1, int16_t a2, int16_t *a3, _WORD *a4);
int sub_890EF(int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);
// void sub_89183(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int64_t a25, int64_t a26, int a27);
void sub_896A7(int16_t a1, int16_t a2);
int sub_897CC();
int sub_899AB(int16_t a1, int16_t a2, int a3, int16_t *a4, int16_t *a5, int16_t *a6, _WORD *a7, int16_t *a8);
void CenterMapOnPoint_89DF9(int16_t a1, int a2);
int ResetMainScreenFields_89F8A();
void sub_8A0B7(int16_t a1);
void sub_8A159();
char sub_8A16A(int16_t a1);
_BOOL1 IsStarOnMapView_8A188(int16_t a1);
int sub_8A216(int16_t a1, char a2);
int GetStarNameRect_8A3E7(int a1, _WORD *a2, _WORD *a3, int16_t *a4);
int UpdateStarDisplayOwners_8A4C4();
int UpdateStarDisplayOwners2_8A503();
int sub_8A538(int16_t a1, int16_t a2);
int sub_8A552(int16_t a1, char a2);
void sub_8A571();
void sub_8A6C2();
int sub_8A7FC(int a1);
// void sub_8A84B(char *a1, int16_t *a2);
// int sub_8A97A(int16_t *a1);
void ChooseStarOnMap_8AB6D();
// void sub_8AD82(int16_t *a1);
void DrawChooseStarOnMap_8AF4E(int a1);
// void sub_8B17B(char *a1, int a2, int16_t *a3);
void sub_8B2DE();
void ScrapFreightersDialog_8B519();
// int sub_8B7A5(int16_t *a1);
// void sub_8B956(int16_t *a1);
// int16_t sub_8BAB9(int16_t *a1);
void sub_8BB51();
void sub_8BC03();
void TrimPlanets_8BC39(int a1);
int sub_8BE4D();
char PickPlanetPicture_8BEAB(int16_t a1);
char sub_8BFA3(int16_t a1, int16_t a2);
char GetPlanetGravity_8BFE0(int16_t a1);
char sub_8C01E(int16_t a1, int16_t a2);
char RollPlanetMinerals_8C05B(int16_t a1);
// void sub_8C099(int a1, unsigned int a2);
char sub_8C4D3(int16_t a1);
char RollStarPlanetCount_8C527(int16_t a1);
char PickPlanetOrbit_8C567(int16_t a1);
int GeneratePlanetAttributes_8C5D7(int16_t a1);
int sub_8C6C0(int16_t a1, int16_t a2);
int16_t RollOrbitContents_8C6FE(int16_t a1, uint8_t a2);
char RollPlanetSize_8C7D1();
int RollStarColor_8C807(int16_t a1);
char sub_8C840(int16_t a1, _WORD *a2, _BYTE *a3, char a4, int a5);
int sub_8CB93(int16_t a1, _WORD *a2, int a3);
int16_t sub_8CC15();
char GetClimateMineralModifier_8CD02(char a1);
int16_t RollPlanetClimate_8CD55(int16_t a1);
int16_t sub_8CDA9(int16_t a1);
int sub_8CE12(int16_t a1);
int sub_8CEAC(int16_t a1);
int64_t SetGalaxySize_8CF09(_DWORD, _DWORD); // weak
char sub_8CFFF(int16_t a1, int16_t a2, int a3, char a4, char a5);
char sub_8D43D(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void sub_8D602(int a1);
void sub_8D65D();
int sub_8D6D6(int16_t a1, int a2);
void sub_8D8A1(int16_t a1);
// void LoadStarBackgrounds_8DA07(int a1, int a2, int16_t *a3);
int16_t AddRandomPlanet_8E280(int16_t a1);
char sub_8E304(_WORD *a1, _WORD *a2);
int16_t sub_8E341(int a1, int a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int a7, int a8, int16_t *a9, int16_t a10);
char *sub_8E4E0(int16_t a1, char a2);
char *BuildColorRamp_8E5C5(uint16_t a1, int16_t a2, int16_t a3);
int16_t *sub_8E6DE(int a1);
int sub_8E822(int16_t a1, char a2, char a3);
int sub_8E94D(int a1, int16_t a2);
int16_t sub_8E98D(int16_t a1);
char sub_8E9EB(int16_t a1, int16_t a2, int16_t *a3, char *a4, int16_t a5);
char sub_8EA70(int16_t a1, int16_t a2, int a3, char *a4, int16_t a5);
char sub_8EB08(uint16_t a1, uint16_t a2, int16_t a3, char *a4, int16_t a5);
void sub_8EBBB(int16_t a1);
int DarkenFontColors_8EBFE(int16_t a1);
void sub_8EC70(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, uint8_t a6, uint8_t a7);
int sub_8EFE1(uint8_t a1, int16_t *a2, int16_t a3, int16_t *a4, int a5, int16_t a6, int16_t a7, char *a8, int16_t *a9, char a10);
int sub_8F055(int16_t a1, int16_t a2, int a3, int16_t a4, uint8_t a5);
int sub_8F0BD(int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint8_t *a5);
void BeginScreen_8F1C4(void (*a1)(int, int), _BYTE *a2, int16_t a3);
// int FadeOutAndClear_8F26E(int16_t *a1);
// int sub_8F299(int16_t a1, int16_t *a2);
int sub_8F2DC(int a1, int16_t a2, int16_t a3, int16_t a4, char a5, _WORD *a6);
void sub_8F328(int16_t a1, int16_t a2, int16_t a3, int16_t a4, char a5, _WORD *a6);
int16_t *sub_8F399(int16_t a1, int16_t a2, int16_t *a3, _WORD *a4, int16_t *a5, int16_t *a6, char *a7, char a8);
int16_t sub_8F4BA(_WORD *a1, _WORD *a2, _WORD *a3);
int16_t *GetOwnerNameWidth_8F4CA(int16_t a1, int16_t a2, int16_t *a3, _WORD *a4, int16_t *a5, int16_t *a6, char *a7);
void sub_8F548(char *a1, char *a2, char *a3, int16_t a4);
int GetFontCurrentColors_8F625(int a1);
int16_t GetFontCharSpacing_8F645();
int16_t GetFontStyle_8F64C();
void sub_8F653(int a1, int a2, int a3, int a4, int16_t a5, int16_t a6);
char CopyHString_8F6DF(uint16_t a1, char *a2);
char *CopyColorRamp_8F6F8(uint16_t a1, int16_t a2, int16_t a3, char *a4);
int16_t GetFileDateTimeParts_8F72D(int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7);
void ClearScreen_8F7D7();
void sub_8F7DF(int16_t a1);
int16_t sub_8F855();
char sub_8F8DC(uint8_t a1);
int16_t sub_8F950(int a1, uint8_t a2, char a3);
void sub_8F99A(char *a1, char *a2);
int sub_8FACF(int16_t a1, int a2);
_BOOL1 sub_8FAF6(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8);
int sub_8FB65(int16_t a1, int16_t a2);
void sub_8FB79();
void sub_8FBEF(char *a1, char *a2);
int16_t sub_8FC82(int a1, int16_t a2, int a3, int16_t a4, char a5, int a6, int a7, uint8_t a8, int16_t *a9);
char *sub_8FD21(char *a1, char a2, char a3);
void RestoreWindowAndClipping_8FD56(int16_t a1);
int16_t SaveWindowAndClipping_8FD71(_WORD *a1);
int sub_8FD84(int16_t a1);
void FitFontToWidth_8FDA1(int a1, int a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
int sub_8FE0A(int a1);
int16_t ResetFontCharSpacing_8FE2E();
int sub_8FE44(int a1, int a2);
unsigned int sub_8FE65(char *a1, const char *a2);
void RecolorPictureRect_8FE88(int a1, int16_t a2, int a3, int16_t a4, int a5, int a6, int16_t a7, int16_t *a8);
void ShiftPictureColors_8FF08(int16_t a1, int16_t a2, int16_t a3, int16_t a4, char a5, char a6, int16_t *a7);
void sub_8FF7E(int16_t a1, int16_t a2, int16_t a3, int16_t a4, char a5, char a6, uint8_t a7, uint8_t a8, int16_t *a9);
char ShadeRectClipped_90006(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_90089(int16_t a1, int16_t a2, char a3, int a4);
int sub_900CE(int a1, int a2, char a3, int a4);
void sub_90184(int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint8_t a5, uint8_t a6, uint8_t a7);
int16_t sub_9023B(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int a7, int a8, int16_t a9, _WORD *a10, int a11, _WORD *a12);
void sub_90371(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int a7, int a8, int16_t a9, int a10);
void sub_90430();
int16_t sub_904FD(int16_t a1);
int sub_905B8(int16_t a1);
int sub_90605(int16_t a1, int16_t a2);
int sub_90658();
int sub_9068F();
int sub_9070A(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void sub_907CE();
int sub_90833(int16_t a1);
int16_t sub_9086B(int16_t a1);
void sub_90945(int16_t a1, int a2);
int sub_909AF();
int sub_909FA(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void sub_91099(int16_t a1);
_WORD *sub_91151(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, _WORD *a6, _WORD *a7);
int sub_911D5(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, _WORD *a9, _WORD *a10);
void sub_9128C(int16_t a1);
// int16_t sub_91349(int16_t a1, int16_t a2, int16_t a3);
int16_t sub_91776(int16_t a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5);
int sub_917DD(int16_t a1, int16_t a2);
_BOOL2 sub_918D5(int16_t a1);
int sub_918F4(int16_t a1);
int sub_9191D();
int sub_91999(int16_t a1);
int nullsub_5(_DWORD); // weak
void sub_919A4();
int ResetMapFields_91A40();
int sub_91ABC();
char sub_91B0B();
// void DrawInboxScreen_91B89(int64_t a1, int a2, int16_t *a3);
char sub_91BB4(char *a1, int16_t a2, int16_t a3, char *a4, int16_t a5, int16_t a6);
// int InboxScreen_91BD4(int a1, int16_t *a2);
char sub_91F14(char *a1, int16_t a2, int16_t a3, char *a4, int16_t a5, int16_t a6, char a7);
char StarHasNoPlanets_9222A(int16_t a1);
char EnterStarName_92281(int16_t a1, int16_t a2, int16_t a3, char a4);
char EnterHomeStarName_922A2(int16_t a1, int16_t a2, int16_t a3);
char sub_922C2(int16_t a1, int16_t a2, int16_t a3, char a4, char *a5);
int sub_923BE();
int sub_923C4();
int sub_923CA();
int sub_923D0();
int sub_923D6();
int sub_9241D(void);
int sub_92457(int16_t a1);
_DWORD *LoadLeaderPicture_925AE(int a1, int16_t a2, int a3, char a4, uint16_t a5);
_DWORD *sub_92619(int a1, int16_t a2, int a3, char a4);
int64_t sub_9264E(_WORD *a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, int a6, int a7, uint16_t *a8, uint16_t *a9, uint16_t *a10, _WORD *a11, int16_t *a12);
char sub_92A92(int16_t a1, int a2, int a3, int16_t a4, int a5);
int ShowLeaderAlreadyHired_92C25(int16_t a1, int a2, int a3);
void sub_92C87();
int64_t ShowCannotAffordLeader_92CF8(int a1, int a2);
int16_t sub_92E72();
int sub_92FDA();
void sub_9301E(int16_t *a1, char *a2, int a3, int a4);
int sub_933F2(int16_t a1);
// void UpdateLeaderTimers_934CF(int a1);
// void DrawLeadersScreen_93550(int16_t a1);
void DrawLeadersBackground_93A1E();
int sub_93B65();
int sub_93B7F(void);
// void sub_93BB0(int16_t *a1, int16_t a2);
void sub_93C69(int16_t a1);
int16_t sub_93D0A(int16_t a1);
int GetLeaderLevel_93D4B(int16_t a1, char a2);
char GetLeaderCosts_93D8E(int16_t a1, _WORD *a2, _WORD *a3);
void sub_93DF7();
void sub_93EB2(_DWORD *a1, _DWORD *a2, int16_t a3, int16_t a4, char a5);
void sub_9402B(int16_t a1);
void sub_9412B(int a1, int16_t a2);
_BOOL1 sub_941BB();
// int DetachLeader_941C6(int16_t a1, int a2);
_BOOL1 sub_94254(int16_t a1);
char sub_9427B();
void sub_942FD();
int sub_94376();
void MoveLeaderToPool_943A0(int16_t a1);
// int UnassignLeader_944A3(int16_t a1, int a2);
// void sub_9453C(_BYTE *a1, int16_t *a2, int16_t a3);
_BOOL1 LeaderHasSkill_9467D(int a1, int16_t a2, int16_t a3);
_BOOL1 LeaderHasSkill2_9469E(int a1, int a2, int a3);
int sub_946B7(int16_t a1);
char GetPlayerSeeAllFlag_94877(int16_t a1);
int16_t sub_9488F(int16_t a1);
int GetLeaderLevelForPlayer_94951(int a1);
char sub_949A7(int16_t a1, char a2);
int GetLeaderUpkeep_94A9D(int16_t a1, int16_t a2);
// int ShowLeaderDialog_94B3A(int a1, uint16_t a2, int a3, int16_t *a4, int16_t a5);
int GetLeaderSkillValue_94BB2(int a1, int16_t a2, int16_t a3);
// void LeadersScreen_94C1D(int a1, int a2, int16_t *a3, int16_t a4);
int DrawLeaderEta_956E2(int16_t a1, int16_t a2, int a3, int16_t a4);
void DrawFleetInfoPanel_957E3(int16_t a1);
_BOOL1 DrawLeaderEntry_95BAA(int16_t a1, int a2, int a3, int a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int a9, int a10);
int16_t sub_9636D(int16_t a1, int a2, int16_t a3);
void sub_964BB();
unsigned int sub_965CE(uint16_t *a1, unsigned int *a2, int16_t a3);
void sub_96737(uint16_t *a1, int *a2, int16_t a3, _WORD *a4, _WORD *a5);
// void sub_968D1(int a1, int16_t *a2);
void sub_96CE5(int a1);
int sub_96D1B();
void sub_96D52();
void sub_96E0B();
void sub_96E27();
int sub_96E95(int a1, int a2, int16_t a3, int16_t a4, _BYTE *a5, _WORD *a6, _WORD *a7);
int sub_97041(int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);
int sub_97156(int a1);
// int sub_9718F(int16_t a1, int16_t a2, char a3, int a4);
bool sub_97287(int16_t a1, int16_t a2);
int sub_972C4(int16_t a1, int16_t a2);
_BOOL1 sub_972EE(int16_t a1, int16_t a2, int16_t a3);
void sub_9733E(int16_t a1, int16_t a2);
_BOOL1 sub_973CC(int16_t a1, int16_t a2);
void sub_97400();
unsigned int sub_97478(int16_t a1);
void sub_974A6(int16_t a1);
char sub_97529(int16_t a1, int16_t a2, int16_t a3);
char *CopyLeaderTitle_97565(char *a1, int a2, int16_t a3);
int16_t *FormatLeaderTitle_97588(int16_t a1, char a2);
_BOOL1 IsLeaderActive_9773F(int16_t a1);
int16_t CountPlayerShipOfficers_9776C(int16_t a1);
int16_t CountPlayerColonyLeaders_977AF(int16_t a1);
_BOOL1 CanHireMoreLeaders_977F9(int16_t a1);
int sub_9781D(int16_t a1);
void sub_979A0(int16_t a1);
int sub_97A29(int16_t a1, int16_t a2);
int GetLeaderHireCost_97A2D(int16_t a1, int16_t a2);
void RollLeaderOffer_97A66(int16_t a1);
int sub_97AD4(int16_t a1);
int sub_97B2D(int16_t a1);
_BOOL1 sub_97C2D(int16_t a1);
int sub_97C64(int16_t a1, int16_t a2, int16_t a3);
// void LocateLeader_97D59(int16_t a1, int16_t *a2, char *a3);
// char sub_97F8D(int16_t *a1, int16_t a2, int a3);
int16_t TryHireLeader_98062(int16_t a1);
int sub_980DB(int16_t a1, int a2, _WORD *a3);
char sub_981D1(char *a1, int a2, int16_t a3);
void sub_98282(int a1, int a2, int16_t a3);
void sub_982B6(int a1, int16_t a2, int a3, _WORD *a4);
char sub_98363(int16_t a1, int a2, int16_t *a3);
int sub_983B8(int a1);
void sub_98489();
void sub_98633(int a1);
void sub_9872C();
void sub_98771(int16_t a1);
void AssignLeaderDialog_987FB(int a1, int a2, int a3);
int sub_98C23(int a1, int a2, uint8_t* a3);
char sub_98C87(int a1, int a2, uint8_t* a3);
char sub_98CEB(int a1, int a2, uint8_t* a3, char a4);
int sub_98DAD(int a1, int a2, uint8_t* a3, char a4);
char sub_98E4B(int16_t a1, int16_t a2, int16_t a3);
char sub_98F42(int16_t a1, int16_t a2, int16_t a3);
// void sub_98FEE(int16_t *a1);
void sub_99223(int16_t a1, int16_t a2);
int sub_9935B(int16_t a1);
int GetSkillDescLbxName_99403(_DWORD *a1);
char sub_9946D(int16_t a1, char *a2);
int sub_99522(int result, int16_t a2);
int16_t sub_9952D(int a1);
unsigned int sub_9953F(_WORD *a1, int16_t a2);
unsigned int sub_9958B(_WORD *a1, int16_t a2);
void sub_995D1();
unsigned int sub_99981();
int sub_999BF(int a1);
int sub_99A6F();
void sub_99AFA();
void sub_99E07();
char sub_99F38(char *a1, _BYTE *a2, uint8_t a3, _BYTE *a4);
char sub_9A04B(char *a1, _BYTE *a2, uint8_t a3);
char sub_9A07B();
void sub_9A125();
void sub_9A1F0();
void BuildPlanetsList_9A2BA(int16_t *a1);
_WORD *sub_9A4F1(int16_t a1, _WORD *a2, _WORD *a3);
int sub_9A5E8(int16_t a1);
_DWORD *sub_9A66B(int16_t a1);
// void sub_9A6A0(int16_t *a1);
int sub_9A6C9();
// int sub_9A709(int16_t *a1);
_BOOL1 sub_9A98A(int16_t a1, int16_t a2);
_BOOL1 IsPlanetVisible_9A9AC(int16_t a1);
_BOOL1 sub_9A9E2(int16_t a1);
_BOOL1 sub_9A9F8(int16_t a1);
int sub_9AA2E(int16_t a1);
int sub_9AA83(int16_t a1);
char IsPlanetWithinExtendedRange_9AAC1(int16_t a1);
_BOOL1 sub_9AAED(int16_t a1);
_BOOL1 sub_9ABEC(int16_t a1);
char sub_9AC0D(int16_t a1);
int sub_9AC37(int16_t a1);
char sub_9AC79(int a1, int a2, int a3, char a4, char a5);
int sub_9AF07(int16_t a1, int16_t a2);
void sub_9AF72();
int sub_9B04D(int16_t a1, int16_t a2, _WORD *a3);
char sub_9B281();
int16_t sub_9B287(int16_t a1);
void SendColonyShipToPlanet_9B2C7(int a1);
char sub_9B7EB();
void sub_9B7F1(int16_t a1, int16_t a2);
void sub_9B998(int16_t a1, int16_t a2);
char sub_9BB40();
_BOOL1 sub_9BB95(_WORD *a1);
int16_t sub_9BBED();
void sub_9BC46(int16_t a1);
int sub_9BF1C(int16_t a1);
void DrawPlanetsListRow_9BF70();
void DrawPlanetEta_9C600();
int sub_9C9F2(int16_t a1);
int sub_9CA34(int a1, int16_t a2);
int sub_9CA6F(int a1, int16_t a2);
void sub_9CAA0();
int sub_9CCFF(const void *a1, const void *a2);
int sub_9CD0C(const void *a1, const void *a2);
int16_t sub_9CD24(int16_t a1, int16_t a2);
void sub_9CFA8();
int DrawPlanetsScreen_9D0C6();
void PlanetsScreen_9D252();
int sub_9D7EA();
int sub_9D816(int16_t a1);
int sub_9D94C(int16_t a1);
int ComputeScoreBreakdown_9D977(int16_t a1);
char sub_9DB21(int16_t a1);
char sub_9DB39(int16_t a1);
int sub_9DB51(int16_t a1);
int DrawScoreAntaranHomeworld_9DB96();
int sub_9DBBB();
int sub_9DBDB();
int DrawScoreCouncilVote_9DC3F();
void DrawTotalScore_9DC76();
void sub_9DEF7(int a1, int a2);
void DrawScorePlayersEliminated_9E17C();
void DrawScoreBreakdown_9E27A();
int DrawScoreCapturedOrion_9E3AD(void);
int sub_9E3D1(char a1, int16_t a2, int16_t a3);
void DrawScorePopulation_9E601();
int sub_9E64A(void);
int DrawScoreTechnology_9E664(void);
int sub_9E735(int16_t a1);
void sub_9E76D();
void sub_9E7C0();
int sub_9E84C(int16_t a1);
int sub_9E8C7(int16_t a1);
int sub_9E90B(int16_t a1, _WORD *a2, _WORD *a3);
int sub_9E973(int16_t a1);
int sub_9E993();
int sub_9E9DA(int16_t a1);
// int16_t FinalScoreScreen_9EA3B(int16_t a1, int16_t *a2);
int sub_9EB42();
char sub_9EC32(int16_t a1);
int16_t CalcPlayerScore_9ED88(int16_t a1);
int LoadScoreGraphics_9EDE1();
void DrawHallOfFameScreen_9EE43();
void HallOfFameScreen_9F286(int16_t a1, int a2, int a3, int a4);
int sub_9F447(int16_t *a1, int16_t *a2);
int sub_9F47A(int16_t *a1, int16_t *a2);
int8_t LoadHallOfFame_9F4AD();
int sub_9F505();
void ResetHallOfFame_9F540();
// void GameOverScreen_9F712(int a1, int16_t *a2);
void DrawHallOfFameList_9F981();
int sub_9FBE9(int a1);
char sub_9FC27(int a1); // vlna 58: registrovy argument (EAX) - ukazatel na serazene pole
void sub_9FCF0(int16_t a1);
int16_t sub_9FF36(int a1, int16_t a2, int16_t a3, _WORD *a4, int16_t *a5);
int sub_9FFEC(uint8_t *a1, uint8_t *a2);
int sub_9FFF5(int a1);
int sub_A0040(int a1);
int16_t GetScrollThumbPos_A00F1(_WORD *a1);
int16_t ScrollBarUp_A015D(int16_t *a1);
int16_t ScrollBarDown_A01C6(int16_t *a1);
_BOOL1 UpdateScrollBar_A0226(int16_t *a1, void (*a2)(_DWORD));
int BuildFleetMarkers_A0305();
void sub_A070F(char a1);
int UpdateFleetMarkerPositions_A07C8();
void sub_A080D();
void AddFleetMarkerFields_A09D8();
int16_t GetFleetMarkerPos_A0A5C(int16_t a1, _WORD *a2, int16_t *a3);
_WORD *sub_A0BB0(int a1, int16_t a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8);
int sub_A0CD5(int16_t a1, _WORD *a2, _WORD *a3);
int LoadFleetIcon_A0D78(int16_t a1, char a2);
int16_t sub_A0F2A(int16_t *a1, int a2, int16_t *a3);
int sub_A0FA8(int16_t *a1, int a2, int a3);
void sub_A1157(int a1, int16_t a2);
int sub_A11C0(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6);
int sub_A1299(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
char sub_A1341(int16_t a1);
int sub_A13B0(int16_t a1, int a2, int16_t a3, int a4);
void sub_A1455();
int sub_A162D(); // weak
// void DestroyShip_A163A(int16_t a1, int a2);
int sub_A16BF(int16_t a1, int16_t a2, uint8_t a3);
int sub_A1762(int16_t a1, int16_t a2, void *a3, char a4);
void SendMonsterToStar_A1A23(int16_t a1, int16_t a2, char a3);
int sub_A1AFA();
int sub_A1B8E(int16_t a1, int16_t a2, char a3);
char sub_A1BC9(int16_t a1, _BYTE *a2, _BYTE *a3);
int sub_A1BF4(int result);
int sub_A1C0D(int a1);
unsigned int sub_A1C74(unsigned int result, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, _WORD *a8, _WORD *a9, _WORD *a10);
void sub_A200E(int a1);
int sub_A20CD();
int sub_A20EC();
// int DrawPlanetDescription_A2123(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, __int128 a14, int64_t a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, __int128 a24, int a25);
int16_t DrawFleetDescription_A26E3(int a1, int a2, int a3, int a4, int16_t a5, int16_t *a6, int16_t *a7, char a8);
int sub_A2C11(int16_t a1, int16_t a2, int16_t a3);
char sub_A2C66(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6);
void sub_A2D2D(int a1, int a2, int16_t a3);
_DWORD *sub_A2D7C(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8);
int sub_A3025(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6, int a7);
void sub_A30C5(int a1, int a2, int a3);
void sub_A30FD(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
void DrawStarSystemInfo_A31DA(int a1, char a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
int sub_A3A15(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
void sub_A3BC4(int a1, int a2, int a3, int a4, int a5, int16_t a6);
_WORD *sub_A3D2A(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, _WORD *a6, _WORD *a7);
int sub_A3D84(int *a1, int16_t a2);
void sub_A3E3D(int a1, int16_t a2, _WORD *a3, _WORD *a4, _WORD *a5);
int16_t sub_A3EFC(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t *a6, int16_t *a7);
void sub_A3F21(int a1, int a2, int a3, int a4, int a5, int a6, char a7);
void sub_A3FE6(int16_t a1);
void sub_A404E(int16_t a1);
void sub_A432F(int16_t a1, int16_t a2, int16_t a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, int a8);
_BOOL1 sub_A4426(int16_t a1);
void sub_A449A(int16_t a1);
_BOOL1 CanShowStarPlanets_A44FC(int16_t a1, int16_t a2);
void DrawStarSystemNotes_A4989(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
void sub_A4C41(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5);
int16_t sub_A4DB1(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int sub_A4DD9();
void sub_A4E1B(int16_t a1);
int64_t sub_A4E93(int16_t a1, int16_t a2, int16_t a3, _BYTE *a4);
unsigned int sub_A4F1F(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, _WORD *a6);
void sub_A4F58();
void ShowStarSystemPanel_A4FBE(int a1, int a2, int a3);
int sub_A5045(int a1, int a2);
void sub_A5050();
void DrawRemappedPicture_A512E(int16_t a1, int16_t a2, int16_t *a3, int a4);
void sub_A53DC(int16_t a1, int16_t a2, int a3, int a4);
void sub_A54F2(int16_t a1, int16_t a2, int a3, int a4);
// void sub_A573B(int a1, int16_t a2, int a3, int16_t a4, int16_t a5, int16_t a6);
int LoadFleetBanner_A5844(int16_t a1);
void sub_A58CE(int16_t a1, int16_t a2, int16_t *a3, int16_t *a4, _WORD *a5, int16_t a6, char a7);
int16_t ShowTitledMessage_A5EB2(int a1, int a2);
int sub_A5EBC(_DWORD, _DWORD, _DWORD); // weak
int16_t ShowMessageBox_A5EBF(int a1, int a2, int16_t a3);
int sub_A6166(int16_t *a1, _WORD *a2, int a3);
int ShowTextBox_A62E0(int a1);
int16_t sub_A63DD(int a1, int a2);
int16_t sub_A644D(int16_t a1, int a2, int a3, int a4);
char sub_A64AB(uint16_t a1, _BYTE *a2, _BYTE *a3);
char *GetHelpLbxName_A6547(char *a1);
int sub_A6A2E(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4, int a5);
int16_t sub_A6B95();
char sub_A6B9C(int a1, int a2, int a3, int a4, int a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int16_t a10, int a11, int16_t a12, int16_t a13, int16_t a14, int16_t a15, int16_t a16, int16_t a17, int16_t a18, int16_t a19, int16_t a20, int16_t a21, int16_t a22, int16_t a23, int16_t a24, int16_t a25, int a26, int16_t a27, int16_t a28, int16_t a29, int16_t a30, int16_t a31, int16_t a32, int16_t a33, _DWORD *a34);
int sub_A7342(int a1, int a2, int a3, int a4);
int sub_A7364(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
int sub_A73B7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
_DWORD *sub_A742B();
void sub_A744A();
void sub_A74C5();
_DWORD *LoadCombatBeamGraphics_A7518(char a1);
_DWORD *sub_A7582();
void sub_A75B0();
char sub_A75C3(int16_t a1, int16_t a2, int16_t a3);
void sub_A916F();
int sub_A9179(int result, int16_t a2, int16_t a3, int16_t a4, int16_t a5, char a6);
int RemoveLineEffect_A91E8(int result);
void UpdateLineEffects_A9223();
_BOOL1 NoLineEffects_A929A();
void DrawLineEffect_A92A6(int16_t a1, int16_t a2, int a3, int16_t a4, int16_t a5, char a6, int16_t a7);
void sub_A93AA(int a1, int a2, int16_t a3, int a4, int16_t a5, int16_t a6);
int sub_A9412(int16_t a1, int16_t a2, char a3, int16_t a4);
_BOOL1 sub_A947F(int16_t a1, int16_t a2);
_BOOL1 sub_A94A1();
int GetAngleToCombatUnit_A94FC(int16_t a1, int16_t a2, int16_t a3);
int GetAngleBetweenCombatUnits_A956C(int16_t a1, int16_t a2);
int sub_A9618(int16_t *a1);
_BOOL1 sub_A96C7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
void sub_A9722();
void sub_A97A2();
int sub_A97F7(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void sub_A999F(int a1, int16_t a2, int16_t a3, int a4, char a5);
int16_t GetShipSizeClass_A9AAD(int16_t a1);
void sub_A9AED(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
int16_t sub_A9F9E(int16_t a1);
int sub_A9FFC(int16_t *a1);
int sub_AA0E1(int result);
int sub_AA109(int16_t a1, int16_t a2);
_DWORD *sub_AA38D(int16_t a1, int a2, int16_t a3, int16_t a4, int16_t a5);
_BOOL1 sub_AA55B(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
int sub_AA5B6(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, unsigned int a13, signed int a14, int a15, int a16);
int sub_AA657(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, unsigned int a14, unsigned int a15, int a16, int a17, int16_t a18);
void sub_AAC37(int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int a8);
int sub_AB11C(uint16_t a1, int16_t a2, void *a3);
int sub_AB52E(int a1, int16_t a2, int16_t a3, int16_t a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, unsigned int a18, int a19, int a20, int a21, int16_t a22);
void sub_AB850(int16_t a1, int16_t a2);
void sub_ABFF3(int16_t a1, int a2);
_DWORD *sub_AC619(int16_t a1, int16_t a2, int a3, int a4);
void sub_ACB4A(int16_t a1, uint16_t a2);
_DWORD *sub_ACCDB(int16_t a1);
_BYTE *sub_ACE08(int16_t a1, int a2, int a3);
int sub_ACF83(int16_t a1, int16_t a2, int16_t a3);
void sub_AD3CA(int16_t a1, int16_t a2);
void sub_AD580(int16_t a1, int a2);
_BOOL1 sub_AD98A(int16_t a1, int a2, int a3);
void sub_ADCFF();
int sub_ADD24();
void sub_ADD40(int16_t a1, int a2, int a3, int16_t a4, char a5);
void sub_ADE18(int a1, int a2, int a3, int a4, int16_t a5);
int sub_AEC0B(int a1, int di);
// void sub_AEC7B(int16_t a1, int a2, int16_t a3, int a4, int a5);
void sub_AF37E(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_AF542();
int sub_AF5AE();
int sub_AF5F6(int16_t a1, int16_t a2, int16_t a3);
char sub_AF64E();
int sub_AF67A(int a1, int a2);
int sub_AF692(int16_t a1, int16_t a2, int16_t a3);
int GetBuildingPicture_AF6DC(int16_t a1, int16_t a2, int16_t a3);
_DWORD *sub_AF74F();
int sub_AF76F(int16_t a1);
int sub_AF7B4(int a1, int16_t a2, int16_t a3);
char sub_AFA36(int16_t a1);
int sub_AFA5C(int a1, int a2, int a3, int16_t a4);
void sub_AFAB9(int a1, int16_t a2);
int sub_AFB0D(int a1, int a2, int a3, int a4);
void sub_AFBC1();
char sub_AFBCB(char *a1, int16_t a2);
int GetSpecialBuildItemName_AFC6D(int16_t a1);
int sub_AFDE9(int16_t a1);
int sub_AFE0C(int16_t a1, int16_t a2);
int sub_AFE48(int a1, int16_t a2);
int sub_AFE6E(int16_t a1);
int CompareTechNames_AFEE0(int16_t *a1, int16_t *a2);
int sub_AFEFC(int a1, int a2, int16_t a3);
void sub_AFF9E();
int sub_B0397(int result);
int sub_B0499(int result);
void sub_B04FD();
void sub_B0663();
int sub_B08CA();
int sub_B094C();
char sub_B09CE();
_DWORD *LoadColonyBuildingGraphics_B0A24();
void sub_B0A9C(int16_t a1);
void sub_B0AE3(int a1);
int64_t sub_B0BAE(int16_t *a1, int a2, char a3, uint8_t a4);
char FormatShipDesignSpecs_B0CF6(uint8_t* a1, int a2, char a3);
void sub_B124A(int a1);
void sub_B12AC(int a1);
void sub_B13A0(int a1);
void HighlightBuildListItem_B1458();
int sub_B16F0(int16_t a1);
char AddToBuildQueue_B1715(int16_t a1);
int FindBuildQueueItem_B1C5D(int16_t a1, int16_t a2);
int sub_B1D57(int16_t a1);
int16_t RemoveBuildQueueItem_B1E19(int16_t a1, int16_t a2);
int16_t RemoveRefitFromQueue_B1E77(int16_t a1);
void RemoveBuildItemFromQueue_B206F(int16_t a1, int16_t a2);
int16_t ClearBuildQueue_B20A1(int16_t a1);
int sub_B20BD();
int sub_B20ED(int16_t a1, int16_t a2);
int ShiftBuildListItems_B2150(int16_t a1);
void QueueShipRefit_B2190();
void sub_B230D(int16_t a1, int16_t a2);
// int sub_B23FA(char a1, int a2, int a3);
// int16_t sub_B2501(int a1, int a2);
// void HandleBuildListClick_B2542(int16_t *a1, int16_t *a2, int a3);
_BYTE *GetBuildItemName_B2FFA(int16_t a1);
void sub_B306F();
void sub_B325A();
int sub_B32B4(int16_t *a1);
int sub_B32CA(int a1);
void DrawBuildItemInfo_B3328();
void PrintBuildItemCosts_B3B56(int16_t a1, int16_t a2, _WORD *a3);
void DrawBuildListScreen_B3CF7();
int sub_B3E75(_DWORD); // weak
int sub_B3E7A();
// void BuildListScreen_B4041(int16_t a1, int16_t *a2);
unsigned int sub_B432D();
_DWORD *sub_B435A();
void sub_B4379();
_BYTE *sub_B4383(int16_t a1);
unsigned int sub_B43A6();
unsigned int sub_B44EB(int16_t a1);
int sub_B4523(int16_t a1);
int sub_B45D4(int16_t a1);
void sub_B4606(int16_t a1);
void sub_B46CF();
int sub_B4733(int16_t a1, char a2, char a3, char a4);
void ShowEnemyShipsBomb_B4800();
// int sub_B48EB(int a1);
int16_t ShowColonyBombed_B494B();
void DrawBombingResults_B4B51();
int16_t ShowBombardment_B4D02(_BYTE *a1);
int sub_B4E64(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_B4EF6(int16_t a1, int a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, char a7, int a8, _WORD *a9, int16_t *a10, _WORD *a11);
int sub_B53B6(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_B53C8(int a1, int a2, int a3, int a4);
int sub_B53CC(int16_t a1, int16_t a2, int16_t a3, int16_t a4, char a5);
void sub_B55A3(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
void sub_B55C7(int a1, int a2, int a3, int a4, int a5, int a6);
void sub_B55CF(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, char a7);
void sub_B5ED2(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
uint8_t sub_B5FBE();
void sub_B6099();
int16_t sub_B6227(int16_t a1, _WORD *a2, _WORD *a3);
void DrawColonyRoads_B6255();
void sub_B62D3();
void sub_B634B(int a1, int a2);
int GetColonyVegetationPicture_B65D8(int16_t a1, int16_t a2);
int sub_B6647(int16_t a1, int16_t a2, int16_t a3);
int sub_B66D0(int16_t a1);
int sub_B67E4(int16_t a1, int16_t a2);
int sub_B6860(_WORD *a1, _WORD *a2, _WORD *a3, int16_t a4);
int sub_B6932();
void sub_B6977();
void sub_B6B95(int16_t a1, int16_t a2, uint8_t a3);
unsigned int sub_B6D05();
void sub_B6D47();
_DWORD *sub_B6D51();
unsigned int sub_B7185(int16_t a1, int16_t a2);
int sub_B71B9();
char DrawColonyAttacked_B7289();
int16_t ShowColonyAttacked_B7491(int a1, int a2, int a3, int16_t a4);
int sub_B771D(uint8_t a1);
int16_t sub_B774D();
int16_t sub_B776D(uint8_t a1);
_BYTE *sub_B7786();
int sub_B77A6();
_BYTE *sub_B7825();
char *sub_B78BE(uint8_t a1);
char *sub_B7908(uint8_t a1, int16_t a2, char a3);
int sub_B7990();
void sub_B7A12();
_BYTE *sub_B7ACC();
int sub_B7B1C(_BYTE *a1);
int sub_B7B57(unsigned int a1);
_BYTE *sub_B7B92(uint8_t a1);
char sub_B7C8D(int a1, _WORD *a2, _WORD *a3);
char sub_B7D48(int a1, _WORD *a2, _WORD *a3);
char *sub_B7E22(uint8_t a1);
void sub_B7E84(unsigned int a1);
int sub_B81F7(uint8_t a1, char a2, uint8_t a3);
void sub_B828C(int a1);
void sub_B8575(int a1);
void sub_B861F(int a1);
void sub_B86B4(uint8_t a1);
char *sub_B86F6(uint8_t a1);
int sub_B8732(int16_t a1, uint8_t a2);
int sub_B877D(uint8_t a1);
void sub_B87CD(uint8_t a1);
int16_t sub_B88B2(uint8_t a1);
int sub_B896D(int a1, int a2, int16_t *a3);
void DrawAttackSummary_B8BC7();
void DrawDefenseSummary_B8C8B();
int PrintGroundCombatLine_B8D4A(int a1, int16_t a2, _WORD *a3, int a4);
int sub_B8DBE(int result, _WORD *a2);
void PrintGroundCombatBonuses_B8E43(int16_t *a1, _WORD *a2);
int sub_B8EFB(int a1, int16_t a2);
void sub_B8F5F(int a1);
// char sub_B90BA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, char a7);
int sub_B92A4(char a1, int a2);
int sub_B92F8(int a1, int a2, int16_t a3, int a4);
unsigned int sub_B937B();
_DWORD *sub_B93A8();
void sub_B93C7();
int DrawColonyBuilt_B93D1();
int DrawColonyBuiltInfo_B953E(int16_t a1);
// int ShowColonyBuilt_B9802(int a1, int a2, int16_t *a3);
void sub_B9A8C();
int FindPickedColonist_B9AD7(int16_t a1);
int sub_B9B0F(int16_t a1);
void sub_B9B49(int a1, int16_t a2);
// void PickUpColonists_B9C3D(int16_t a1, int a2, int a3);
_BOOL1 sub_B9CE3(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int64_t sub_B9DA2(int16_t a1, int16_t a2, int a3);
char MovePickedColonists_B9E94(int16_t a1, int16_t a2);
char sub_BA5DA(int16_t a1, int16_t a2, int16_t a3);
int sub_BA8BF(int16_t a1);
int sub_BA90B(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_BA96D(int16_t a1);
int RemoveEmptyBuildQueueItems_BA9A5(int16_t a1);
int RemoveBuildQueueItem_BA9EC(int16_t a1, int16_t a2);
void PurgeColonyBuildQueue_BAA3B(int16_t a1);
int PurgeColonyBuildQueueAlt_BAA6B(int16_t a1);
int sub_BAAC5(int16_t a1, int16_t a2, int16_t a3);
void sub_BABA4(int a1, int a2, int16_t a3);
void sub_BAC4C(int16_t a1, int16_t a2, int16_t a3);
int sub_BAC81(uint16_t a1);
int sub_BADA0(int a1);
int16_t GetColonistOwner_BADCC(int16_t a1, int16_t a2);
int sub_BAE1A(int16_t a1, int16_t a2);
int sub_BAE88();
int SetColonyShadowFont_BAEFE();
void SetPlayerColorFont_BAF3C(uint8_t a1, uint8_t a2);
int sub_BAF84(uint8_t a1, uint8_t a2);
void sub_BAFC9(uint8_t a1, char a2);
int sub_BB012(uint8_t a1, uint8_t a2);
int SetColonyFont_BB04E(uint8_t a1);
int sub_BB082(int16_t a1, int a2);
int nullsub_6(_DWORD, _DWORD); // weak
int sub_BB0C4();
int GetJobName_BB0F0(uint16_t a1);
int sub_BB121(char a1);
int sub_BB147(int16_t a1);
int SetCurrentColony_BB16A(int16_t a1);
// int UpdateColonyScreen_BB1A6(int16_t a1, int a2);
void sub_BB1FA();
// int AbortColonistDrag_BB2CB(int a1);
int sub_BB382(int a1);
int16_t sub_BB39F(int16_t a1);
char *GetBuildingName_BB3DB(int16_t a1);
char *GetTechName_BB40D(int16_t a1);
char sub_BB418(int16_t a1);
int64_t sub_BB469(int16_t a1, int16_t a2, int16_t a3);
int GetColonistIcon_BB4A9(int16_t a1, int16_t a2);
int sub_BB53E(int a1);
int GetColonistPicture_BB54D(int16_t a1, uint16_t a2, int16_t a3);
int sub_BB5BB(int16_t a1, int16_t a2);
int GetCurrentPlayerJobIcon_BB5DB(int16_t a1, int16_t a2);
int sub_BB670(int16_t a1, int16_t a2);
int GetTroopTypeName_BB695(int16_t a1, int16_t a2);
int GetJobIcon_BB723(int16_t a1, int16_t a2, int16_t a3);
_DWORD *sub_BB7BB();
_DWORD *sub_BB7DB();
_DWORD *LoadColonyPopupPictures_BB822();
int LoadColonyLeaderPicture_BB8DD();
int LoadStarPictures_BB91D();
int sub_BB954(int a1, int a2);
int nullsub_7(_DWORD, _DWORD); // weak
int LoadColonyGraphic_BBA8E(int a1);
int sub_BBB8A(int a1);
int sub_BBB9F(int16_t a1);
int sub_BBBBA(uint16_t a1);
int sub_BBC16();
int sub_BBC46(int16_t a1, int16_t a2, char a3);
int sub_BBC6F(int a1, int a2, int a3);
int sub_BBC8B(int a1, int a2, int a3);
int sub_BBCDC();
void sub_BBCF5();
int sub_BBD05();
_BOOL1 sub_BBD37(int a1, int16_t *a2, int16_t *a3);
void sub_BBDC9();
int sub_BBF5E();
int sub_BBFAE(int result, _WORD *a2, int16_t *a3);
int sub_BC05E(int16_t a1, int16_t a2, int16_t a3, char a4);
_BOOL1 sub_BC21B(int16_t a1);
int sub_BC27F(int16_t a1);
char sub_BC2EE(int16_t a1, int16_t *a2);
int sub_BC30B(int a1, char a2);
int16_t GetColonyGridPoint_BC5D8(int16_t a1, int16_t a2, int16_t a3);
int16_t GetColonyGridCell_BC5F2(int16_t a1, int16_t a2, int16_t *a3, int16_t *a4);
void sub_BC6A5(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4, int16_t *a5, int16_t *a6);
_BOOL1 sub_BC768(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
// char sub_BC7E3(int16_t *a1);
void sub_BC811(int16_t a1, int16_t a2);
int sub_BC866(int a1, int a2, int a3);
int sub_BC8A6(int a1, int a2);
int sub_BC8DF(int a1);
void sub_BC928();
char sub_BC932(int16_t a1);
int16_t sub_BC972(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t a6);
int GetColonistKind_BCACF(int16_t a1, int16_t a2);
int sub_BCB07(int a1);
int sub_BCB4B(int16_t a1);
int sub_BCBA0(int a1);
int sub_BCBE6(int a1);
int sub_BCC3D();
int sub_BCC6D(int16_t a1);
// int sub_BCD70(void);
int sub_BCD8B(void);
void sub_BCE5E();
void sub_BCE7E(int a1);
int sub_BCEA2(int a1, int a2, int a3, unsigned int a4);
int sub_BD1FB();
int sub_BD236();
int DrawColonyLeaderInfo_BD26C();
int sub_BD3C1();
void sub_BD3E3();
int DrawColonyTitle_BD434();
int sub_BD707();
int PrintBottomMessage_BD727(int a1);
int sub_BD790();
int sub_BD7F2();
int sub_BD840();
int sub_BD8F6(int16_t a1);
int sub_BD947(int16_t a1);
int sub_BD988(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
void sub_BDA57();
void sub_BDAB4(int16_t a1, int16_t a2, int16_t a3);
void sub_BDB62(int16_t a1);
void sub_BDB79(int16_t a1);
int sub_BDBB9(int16_t a1, int16_t a2);
int sub_BDC18(int16_t a1, int16_t a2);
int GetColonyBuildTurns_BDC93(int16_t a1);
int PrintBuildTurns_BDCD8();
int DrawColonyBuildItem_BDD2F();
int sub_BDFB9();
int16_t ConfirmDestroyBuilding_BE09C(int16_t *a1, _WORD *a2);
void sub_BE271(int16_t a1, int16_t a2, uint16_t a3);
int sub_BE306(int a1);
void sub_BE366();
unsigned int sub_BE44A();
int sub_BE508(int result, int16_t a2);
char ConfirmDestroyBuilding2_BE530(int16_t *a1, _WORD *a2);
void sub_BE896(int16_t a1, int16_t a2);
void sub_BE960(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5);
void sub_BEA33(int16_t a1, int16_t a2);
int sub_BEB1D(int result, int16_t a2, int16_t *a3);
int16_t sub_BEBAE(int16_t a1, _WORD *a2, _WORD *a3);
void sub_BEBDC();
int sub_BECA9(int16_t *a1);
// char DrawColonyScreen_BED21(int a1, int16_t a2);
int sub_BEF4D(int16_t a1);
_BOOL1 sub_BEFA8(int16_t a1);
unsigned int sub_BF01B(int a1, int a2);
char *sub_BF399();
unsigned int sub_BF456();
int ResetStarPopupFields_BF500();
int sub_BF52F();
char LoadColonyPalette_BF55A();
void sub_BF581();
int sub_BF5D4();
void sub_BF615();
void sub_BF627(int16_t *a1, _WORD *a2);
// int sub_BF72C(_WORD *a1, _WORD *a2, int16_t *a3);
char sub_BF802(int16_t *a1, int16_t *a2);
int BuyProduction_BFC0B(int16_t a1);
// char sub_BFDEE(_WORD *a1, int a2, int a3);
int sub_C01FC(int result, int16_t a2);
// int sub_C0257(int16_t a1, int a2);
// char sub_C02F9(int16_t *a1, int16_t *a2, int16_t *a3);
// int ShowPlaceOrdersPrompt_C035E(int a1);
int nullsub_8(void); // weak
// int16_t ColonyScreen_C058A(int a1, int16_t *a2);
int GetPlanetPicture_C0965(int a1);
void PictureToMouse_C097A(int16_t *a1);
int16_t PictureToMouseSimple_C0A5F(int16_t *a1);
void CancelColonistPick_C0ABC();
int ResetMouseCursor_C0AF4(void);
char sub_C0B09();
int sub_C0B81();
int HandleColonyDebugKeys_C0B87();
int sub_C0DBC(int a1);
void sub_C0E1D(int16_t a1, int16_t a2, int a3);
_DWORD *LoadRefitGraphics_C0ED4();
int sub_C0F3E(int16_t *a1, int16_t *a2);
void sub_C0FBD();
unsigned int sub_C10EA();
unsigned int sub_C1209();
int sub_C12AB();
void sub_C132A(int16_t a1, int16_t a2);
void sub_C143E(int16_t a1);
void sub_C1499();
void DrawChooseRefitShip_C14E8();
int RefitListClick_C1576(_WORD *a1, _WORD *a2);
// int ChooseRefitShip_C187B(int16_t *a1);
int LoadCustomRefitGraphics_C19BA(void);
void sub_C19D6();
void sub_C1B2F(int a1);
void PickRefitDesign_C1B68();
void DrawChooseCustomRefitShip_C1D6B();
// int ChooseCustomRefitShip_C20AF(int16_t a1, int16_t *a2);
void LoadEventNames_C2259();
int sub_C24B1();
int LoadColoniesScreenGraphics_C24CA();
void DrawColoniesScrollbar_C2539();
int16_t sub_C2685(int16_t a1, int16_t *a2, int16_t *a3);
int DrawEmpireSummary_C26F4();
void sub_C28A8(int16_t a1);
int sub_C2994(int16_t a1, int16_t a2);
int16_t sub_C2A9A(int16_t a1, int16_t a2);
void sub_C2B72(int16_t a1);
void sub_C2E4D();
void DrawColoniesRow_C3111(int16_t a1);
int sub_C34DD(int16_t a1, int16_t a2);
int sub_C34F3(int16_t a1, int16_t a2);
int sub_C3555(int16_t a1);
int sub_C3614(int16_t a1, int16_t a2);
int sub_C36F5(int16_t a1, int16_t a2);
int sub_C3737(int16_t a1, int16_t a2);
int sub_C377D(int16_t a1, int16_t a2);
int sub_C37C3(int16_t a1, int16_t a2);
int sub_C3809(int16_t a1, int16_t a2);
int sub_C386B(int16_t a1, int16_t a2);
_WORD *sub_C3947();
void sub_C3996();
int sub_C3A07(int16_t a1, int16_t a2, int a3);
void sub_C3A9A(int16_t a1, uint8_t a2);
// void sub_C3B0F(int16_t a1);
void DrawSelectedColonyInfo_C3B3C();
int sub_C3CFB();
// void DrawColoniesScreen_C3D34(int16_t a1);
char sub_C3F30(int16_t *a1, int16_t *a2);
int16_t sub_C4169(_WORD *a1, int16_t *a2, int16_t a3);
int16_t sub_C42B4(int16_t a1);
int16_t sub_C4302(int16_t a1);
// char sub_C4343(int16_t *a1, int16_t *a2, int16_t a3);
// void ColoniesScreen_C4562(int a1, int16_t *a2, int16_t a3);
void sub_C47C1(_WORD *a1, _WORD *a2);
int sub_C48EF(int16_t a1, int a2);
int sub_C49AA(int16_t a1, int16_t a2);
int nullsub_9(_DWORD); // weak
int sub_C49C9(int a1, int a2);
int FormatPlanetSummary_C4B98(int a1, int16_t a2, int16_t a3);
unsigned int sub_C4ED1(int16_t a1, int16_t a2, int16_t a3);
void sub_C500B(int a1, int16_t a2);
_DWORD *LoadColonyPopupPictures2_C52F6();
unsigned int sub_C534E();
int sub_C53C9(int16_t a1);
int sub_C5426(int16_t a1, int16_t a2);
int16_t sub_C54DF(int16_t result);
int16_t sub_C5512(int16_t a1);
int16_t CountPlayerColonies_C5560(int16_t a1);
void sub_C56BB();
void sub_C5800();
int sub_C58D1();
char WordArrayContains_C5A84(int16_t a1, int a2, uint16_t a3);
int WordArrayIndexOf_C5AA7(int16_t a1, int a2, uint16_t a3);
char FormatString_C5AC8(char *a1, int a2, const char *a3, ...);   /* vlna 89: VARIADICKA, viz orion_part_12.c */
int16_t sub_C5B5F(int);
void sub_C5B64(uint16_t a1);
char SetFadeStep_C5B85(char result);
int16_t SetFadeStart_C5B94(int16_t result);
int16_t GetFadeStart_C5BB0();
void FadeOut_C5BB9();
void FadeIn_C5C44();
char sub_C5C7F(char result);
char sub_C5C85();
int FlicDrawCentered_C5CFF(int16_t a1, int16_t a2, int16_t *a3);
int DrawPictureBottomCenter_C5D55(int a1, int a2, int16_t *a3);
int sub_C5D75(int16_t a1, int16_t a2, int16_t *a3);
unsigned int sub_C5D97(int a1, int a2);
int sub_C5DB5(int a1, int a2, int a3, int a4);
char sub_C5DE7(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6, int16_t a7);
int sub_C5E2D(int a1, int a2, int a3, int16_t a4);
int nullsub_10(_DWORD); // weak
int PrintWrappedCenteredVEx_C5ED3(int a1, int a2, int16_t a3, int a4, int a5, int16_t a6);
int PrintWrappedCenteredV_C5F14(int a1, int a2, int16_t a3, int a4, int a5);
int sub_C5F52();
int PickRandomPlayerColony_C5F5C(int16_t a1);
int sub_C5FB0(int16_t a1);
int PickRandomAlivePlayer_C5FF7();
char *sub_C603D(int16_t a1);
char sub_C6052(int16_t a1, int16_t a2, int16_t a3);
char sub_C60E9(int16_t a1, int16_t a2, int16_t a3);
char sub_C613B(int16_t a1, int16_t a2);
_BOOL1 sub_C622A(int16_t a1, int16_t a2);
int DrawFinaleBackground_C6313();
void *PrepareFinale_C63BB();
uint8_t PlayAmoebaFinale_C64AB();
uint8_t PlayPlanetDestroyedFinale_C6513();
uint8_t PlayDimensionalFinale_C657B();
uint8_t PlayAntaranAttackFinale_C65E3();
uint8_t PlayOrionFinale_C6650();
int16_t PlayWinFinale_C66BD();
int PlayGenericWinFinale_C671B(void);
int PlayAntaranWinFinale_C673D(void);
int PlayLoserFinale_C6762(void);
int16_t sub_C6782();
int sub_C683E();
unsigned int sub_C685B(int16_t a1, int16_t a2, int a3, _WORD *a4, _BYTE *a5, int16_t a6);
void sub_C68C4();
int sub_C69B6(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int a6, int16_t a7, int a8, char a9, int16_t a10);
int sub_C6A26();
unsigned int sub_C6A43(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t a6, int a7, char a8, _BYTE *a9, int16_t a10, int16_t a11);
void sub_C6AA4(int16_t a1);
_DWORD *LoadFirePoints_C6AF9();
int sub_C6B6B(int16_t a1, int16_t a2, int a3);
int sub_C6BD0(_WORD *a1, _WORD *a2, int a3, int16_t a4, int16_t a5, int a6, int16_t a7, uint8_t a8, uint8_t a9, int16_t a10);
void sub_C6CA4();
unsigned int sub_C6CAE(unsigned int result, int16_t a2, int a3, char a4, char a5);
int16_t sub_C6CF7();
int16_t sub_C6D10(int16_t a1);
_BYTE *sub_C6DFB(int16_t a1);
int16_t PushInputContext_C6E7E();
char sub_C6EBF(int16_t a1, int16_t a2);
void sub_C6F26();
int sub_C6F51(int16_t a1, int16_t a2);
int sub_C6FB8(int16_t a1);
int sub_C6FF3(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
void OpenStarPopup_C702E(int16_t a1, int16_t *a2);
void PopInputContext_C7283(int a1, int a2);
int sub_C7318(int16_t a1, int16_t a2, int a3, int a4, int a5);
char sub_C754A();
int sub_C760E(int a1, int a2, char *a3);
void DrawHireLeaderDialog_C76FA();
void sub_C7965();
void sub_C79F0();
int sub_C7A84(int16_t *a1);
char sub_C7AB8(int16_t a1, int16_t a2, int a3);
char HireLeaderDialog_C7ADA(int a1);
void sub_C7F2F();
void sub_C7F37();
int (**RedrawStoredScreen_C7F84())(void);
void sub_C8020();
void sub_C81C5();
void sub_C8209(int16_t a1, int16_t a2);
_DWORD *sub_C830E(int a1, int a2);
unsigned int sub_C836E();
void DrawScoutsArrive_C83C5();
int sub_C8508(int16_t *a1, int16_t *a2);
void ShowScoutsArrive_C8556(int16_t a1, char a2);
_DWORD *sub_C8771(int a1, int a2);
void sub_C87C1();
void DrawStarSystemPopup_C87DE();
int TryBuildArtificialPlanet_C8981(int16_t *a1, int16_t *a2, _WORD *a3);
int HandleStarSystemPopupClick_C8BE0(int16_t *a1, int16_t *a2, _WORD *a3);
int sub_C8D56(int16_t a1);
void StarSystemPopup_C8DB8(int16_t a1, char a2);
void sub_C8F1C();
void sub_C8F6B();
void DrawSelectPlanetTarget_C8FC7();
int16_t CheckPlanetAttackable_C9058(int16_t *a1, int16_t *a2, _WORD *a3);
void SelectPlanetTarget_C91B8(int16_t a1, int16_t a2);
_DWORD *sub_C92C0();
void sub_C9303();
unsigned int sub_C9335();
void DrawSelectFleetTarget_C9342();
int CheckFleetAttackable_C93B5(int16_t *a1, int16_t *a2, _WORD *a3);
int SelectFleetTarget_C9676(int16_t a1, int16_t a2);
int ShowCombatInSystem_C97DB(int a1, int16_t a2, int16_t a3, int16_t a4);
_DWORD *LoadSliderPopupGraphics_C99DB();
int sub_C9A6C();
int64_t AddSliderPopupFields_C9AA4(int16_t a1, int16_t a2, int a3);
void DrawSliderPopup_C9C3D(int a1, int a2, int a3, int a4);
// int16_t SliderPopup_C9EB0(int16_t a1, int16_t a2, int a3, int16_t a4, int16_t *a5, int16_t a6);
int sub_CA63E(int16_t a1);

int sub_CA6FB(int16_t *a1, _BYTE *a2, _BYTE *a3, int a4, int16_t a5, int16_t a6, char a7);
int16_t sub_CA7CF(int a1, int a2, _BYTE *a3, _BYTE *a4, int a5, int16_t a6, int16_t a7, char a8);
int sub_CA85C(int a1, _WORD *a2, int16_t *a3, int16_t *a4);

char sub_CAB7F(int16_t a1);
char LoadOrbitalAttackGraphics_CAC18();
void sub_CADA0(int16_t a1, _WORD *a2);
void sub_CADC8(int16_t a1, _WORD *a2);
void DrawOrbitalAttackScreen_CB23C();
int SetBombardHelp_CB88C(int16_t *a1, int a2, _WORD *a3, _WORD *a4);

_DWORD *sub_CBEBB();
int AddTaxRateButtons_CBFB5();
void *DrawTaxRatePopup_CC152();
// int sub_CC198(int result, _WORD *a2, int a3);
void TaxRatePopup_CC20B(int a1, int a2, int *a3, int a4);
int sub_CC359();
int16_t sub_CC3DB();
// int DrawChooseMonsterAttackStar_CC491(int16_t a1);
int ValidateMonsterAttackStar_CC64B(int16_t *a1, int16_t *a2, _WORD *a3, int a4);
int ChooseMonsterAttackStar_CC735(int16_t a1, int16_t a2, int *a3, int a4);
int DrawNewGameScreen_CC81C();
int NewGameScreen_CCA1C();
// void sub_CCC3D(int a1);
// char sub_CCD3C(int a1);
void sub_CCE2E();
// void sub_CD435(int16_t *a1);
_DWORD *sub_CD8E5();
void *ConfirmAnnihilateConquered_CD969();
int sub_CDAED(int a1, int16_t a2);
int SetColonyScreenHelp_CDB01();
int sub_CDB18(void);
int sub_CDB2A(void);
int sub_CDB3C(void);
int sub_CDB4E(void);
int sub_CDB60(void);
int sub_CDB72(uint16_t a1);
int nullsub_11(_DWORD); // weak
int sub_CDBC4(void);
int sub_CDBD9(void);
int sub_CDBEE(void);
int sub_CDC03(void);
int sub_CDC18(void);
int sub_CDC2D(void);
int sub_CDC57(int16_t *a1);
int sub_CDC74(int16_t *a1);
char sub_CDCAF(int16_t *a1);
int16_t sub_CDDF7(int16_t *a1);
unsigned int sub_CDE51(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t *a7, int16_t a8, int16_t a9);
int16_t sub_CDED3(int16_t *a1, int16_t *a2);
int GetEString_CDF5C(int16_t a1);
int LoadEStrings_CDF65(int a1, int a2, char *a3);
int InitEStringTables_CE0E5();
int sub_CEC99(int a1, int16_t a2, _WORD *a3);
int sub_CED16(int result, _WORD *a2);
int16_t PrintGroundCombatBonuses_CED9B(int16_t *a1, _WORD *a2);
int64_t sub_CEE50(int a1, int a2, int16_t *a3);
unsigned int sub_CF0AC();
void *DrawGroundCombatInfo_CF0D9();
// int sub_CF1E0(int a1, int a2, int16_t *a3);
_BOOL1 sub_CF26E(int16_t a1, int16_t *a2, int16_t a3, char *a4);
char sub_CF34C(int a1, int16_t *a2, int16_t a3, int16_t a4);
char *GetBuildItemNameAI_CF398(int16_t a1);
int sub_CF3BD(int16_t a1);
int sub_CF40D(int16_t a1);
int16_t sub_CFAE5(uint8_t* a1);
// int sub_CFCB6(int a1, int a2, int a3, int16_t *a4);
void BuildCanBuildTable_CFEAB(char *a1, int a2);
int sub_CFEDC(int a1);
char sub_CFF02(char *a1);
int sub_D0036(char *a1, int16_t a2);
void sub_D0B08(char *a1);
int sub_D0C7F(uint8_t *a1, uint8_t *a2);
int sub_D0CF2(int a1, int16_t a2, _DWORD *a3, int16_t a4);
void sub_D0D2F(int16_t *a1);
int sub_D1006(int16_t a1);
int sub_D108B(int16_t a1, int a2, int a3);
// void sub_D10EE(int16_t a1, int16_t *a2);
void sub_D2754(int a1);
// void sub_D2783(char *a1, int a2);
int sub_D27A7(int a1, _BYTE *a2);
int16_t sub_D2A08(uint8_t *a1);
char sub_D2AA9(int16_t a1, int a2, int a3);
int sub_D2AEA(char *a1, int a2);
int sub_D2CAE(int a1, int a2);
void sub_D302E();
void sub_D3125();
int sub_D3318(int16_t *a1, int16_t *a2);
int sub_D356F(int a1, int a2);
int16_t sub_D3576(int16_t a1, int16_t a2, int16_t a3, _WORD *a4, char a5);
int16_t sub_D383F(int16_t a1, int16_t a2, _WORD *a3);
char *sub_D3A68(int16_t a1, int a2, int a3);
void sub_D3BA0();
// void sub_D3D34(int a1, int a2);
_DWORD *sub_D574D(int a1, int a2);
int CompareColoniesByBlockade_D5761(uint8_t *a1, uint8_t *a2);
int sub_D5795();
void sub_D589B();
int16_t sub_D58D4(char a1);
void sub_D5CEE();
_WORD *sub_D5D99(int a1);
void sub_D5E19();
int sub_D5FA9(const void *a, const void *b);
void sub_D5FE1(uint8_t *a1);
int sub_D6125(char *a1, int a2);
int sub_D614D(int a1, int a2);
void sub_D61E7(uint8_t *a1);
int sub_D6315(int a1, int a2);
int sub_D63A6(int a1, int a2);
void sub_D648A(uint8_t *a1);
void sub_D652C(uint8_t *a1);
void sub_D664B(uint8_t *a1);
void sub_D6682(uint8_t *a1);
// void sub_D66B3(int a1);
int sub_D682A(uint8_t *a1, _DWORD *a2);
int sub_D68CB(_DWORD *a1, _DWORD *a2);
void sub_D6A00(uint8_t *a1);
void sub_D6AD4();
// void sub_D6D80(int a1);
// void sub_D6E1D(int16_t *a1);
// void sub_D6ED4(int16_t a1, int a2, int16_t *a3);
// unsigned int sub_D6F67(int a1, int16_t *a2);
unsigned int sub_D6FDA(int a1, int a2);
char sub_D7078(int a1, int a2);
void sub_D7171(int a1, int a2);
void sub_D73D4(int a1);
void sub_D7439();
_BOOL1 sub_D7669(int16_t a1, int16_t a2);
int sub_D7F34(int a1, uint16_t a2, int a3);
int sub_D8D11(int a1, int a2);
char sub_D8DE1(int a1, int a2);
int sub_D8E52(int a1, char a2, int16_t a3);
int sub_DB659(const void *pa, const void *pb);
void sub_DB8D8();
// void sub_DBB29(int16_t *a1);
int sub_DBE84(int16_t a1);
char sub_DC288(uint8_t *a1);
int sub_DC2F3(int a1);
int sub_DC323(int a1);
int sub_DC34F(int a1);
int sub_DC37B(int a1);
int sub_DC3AA(_BYTE *a1);
int sub_DC3E3(int a1);
int sub_DC416(int a1);
int sub_DC449(int a1);
int sub_DC47C(int a1);
void sub_DCA69();
int sub_DCAEE(int16_t a1);
int sub_DCB47(int a1, char a2);
void sub_DCBB0();
char sub_DCC31(int a1, int16_t a2);
int sub_DCCCC(char *a1);
void DestroyColony_DCDAC(char *a1, int a2);
int BombColony_DCEBD(char *a1, char *a2, int a3);
void DropSpores_DD13E(char *a1, char *a2);
void BombardColony_DD2F2(int a1);
int sub_DD351(char a1, char *a2);
int sub_DD3B8(char *a1);
void sub_DD42A(char *a1);
int sub_DDAD4(int a1);
void sub_DDB25(char *a1, char *a2);
int16_t sub_DDEFB(int16_t a1);
void sub_DEB4B(uint8_t *a1);
int IsColonyBlockaded_DF8C1(int a1);
// void sub_DF8F0(int16_t a1, char *a2, int a3);
void sub_E03F1(char *a1, char *a2);
void sub_E08C8(int16_t a1);
int sub_E08F6(char *a1);
void sub_E094F(int a1);
int sub_E0A14(int a1);
int sub_E0A18(int a1, int a2, uint8_t a3);
int sub_E0A49(int a1, unsigned int a2);
int sub_E0A93(int a1, unsigned int a2, int16_t a3);
int sub_E0B4F(int16_t *a1, int16_t a2);   /* vlna 91: vraci ECX */
int sub_E0C1D(char *a1, int16_t a2);
int sub_E0C6E(int a1, int a2);
int8_t sub_E0C9B(int a1, int a2);
int sub_E0D98(unsigned int a1, int16_t a2);
int GetBuildItemCost_E0DD6(char *a1, int16_t a2);
int GetCurrentBuildCost_E0F95(int a1);
int CanCompleteBuildItem_E0FA4(int a1);
int CalcBuyCost_E1002(char *a1, unsigned int a2, int a3);
int GetColonyBuyCost_E1085(int a1);
int BuyColonyProduction_E109D(int16_t a1);
_BOOL1 sub_E10EA(int16_t a1);
char sub_E112B(int a1);
void sub_E116F(int a1);
int8_t CanColonyBuild_E11BC(char *a1, int16_t a2);
void sub_E1839(char *a1);
int UpdateColonyClimate_E1CED(char *a1);
void RecalculateColony_E1D59(char *a1);
char UpdateColonyMainOutput_E1E1F(int a1);
// void RecalculateColonyFull_E1E84(char *a1, int a2);
int GetResearchFieldCost_E1E96(int a1, int16_t a2);
int sub_E1EC6(int a1, int a2, int a3);
int sub_E1EF4(int a1);
int sub_E1F24(int a1);
_BOOL1 IsLeaderBlockedByEvent_E1F9E(int a1);
int CalcTribute_E1FC7(int a1, int a2);
void CalcPlayerExpenses_E2000(int a1, int a2);
void sub_E2644(int a1);
void sub_E2671(int a1);
_BOOL1 sub_E26E0(int a1, int a2);
void RecalcPlayerTotals_E2710(int a1);
// void UpdateColony_E2A70(int16_t a1, int a2);
// void RecalcPlayerColoniesAtStar_E2AB1(int16_t a1, int16_t a2, int a3);
// _BYTE *RecalculateAllColonies_E2B31(int a1, int a2);
// void RecalcPlayerColonies_E2D09(int16_t a1, int a2);
// int UpdatePlayerColonies_E2D72(int a1, int a2);
void sub_E2DCA(char *a1);
void sub_E3456(char *a1);
char *sub_E3616(char *result);
_BOOL1 sub_E36B7(char *a1);
// void sub_E36DF(char *a1, int a2);
void sub_E3E9A(int a1);
// void sub_E3F6E(char *a1, int a2);
// unsigned int sub_E3FDC(int a1);
int sub_E401D(int a1, int a2, char a3);
unsigned int sub_E408F(int a1, int a2);
char IsTechAvailable_E412B(int a1, unsigned int a2);
char sub_E41DB(unsigned int a1);
// char GivePlayerTech_E4204(int a1, uint16_t a2, int a3);
// void sub_E4410(int a1, unsigned int a2, char a3, int a4);
// void sub_E44E0(int a1, int a2);
void sub_E4535(int a1);
void sub_E45FF(int a1);
// int sub_E481F(char *a1, char a2, int a3);
// int sub_E493A(int16_t a1, int16_t a2, char a3, int a4);
char CanGiveStarSystem_E4A09(int a1, int a2, int a3);
void sub_E4AB3(int16_t a1, int16_t a2, int16_t a3);
void sub_E4B5F(int16_t a1, int16_t a2);
_BOOL1 IsIndependentOf_E4CD2(int a1, int a2);
void SubmitToPlayer_E4D06(int16_t a1, int16_t a2);
void sub_E4DC9();
int sub_E4E54();
char sub_E4EB3();
// void sub_E4F49(int16_t *a1);
int CountAlivePlayers_E502A();
int CountAliveHumans_E505E();
void UpdateStarBlockades_E5097();
_BOOL1 sub_E5275(_BYTE *a1);
void UpdateStarSummary_E5296(_BYTE *a1);
int sub_E53CD(int a1);
int nullsub_12(_DWORD); // weak
void UpdateAllStarSummaries_E5408();
// void sub_E55BE(char *a1, int16_t *a2);
void sub_E57D0(int a1);
char sub_E57F4(int a1);
// void sub_E5832(int a1, int a2, int a3, int16_t *a4);
int sub_E5AE7(_BYTE *a1);
int sub_E5B17(int16_t a1);
int sub_E5BD8(int a1, int a2);
int sub_E5CD4(int16_t a1, int16_t a2, int a3);
int GetCombatantName_E5DE8(int a1);
int sub_E5E09(int a1);
void sub_E5EB3(int16_t a1, int a2, int16_t a3);
void sub_E6071(int16_t a1, int16_t a2);
int sub_E607F(int a1, int a2);
int sub_E608B(int a1);
int sub_E60C8(int a1, int16_t a2);
int sub_E6132(int a1);
char sub_E6170();
int sub_E64F4();
void sub_E65F8(int16_t a1);
void UpdateAIPlayers_E67F6();
unsigned int sub_E6828(char *a1);
void *sub_E6903(void *result);
void **sub_E691A(void **result, int16_t a2);
void **sub_E6979(void **result, int16_t a2);
int sub_E69DE(int result);
int sub_E69F7(int result);
int16_t CollectCombatShips_E6A0C(int a1, int16_t a2, int16_t a3, _WORD *a4, int16_t *a5, int16_t a6, _WORD *a7, _WORD *a8);
int sub_E6AA2(int a1, int a2, int a3);
// int16_t *sub_E6B44(int16_t *result, int16_t a2, int a3);
// int sub_E6BCD(int16_t a1, int a2);
unsigned int sub_E6CAA(int16_t a1, int16_t a2, int16_t a3);
// void sub_E6E52(int a1);
char sub_E7303(int a1, int a2);

int sub_E7678(char a1, int16_t a2);
int16_t sub_E76B2(int a1, unsigned int *a2, int a3, int a4, int16_t a5);
void sub_E78A7(int a1, int a2, int a3, int16_t a4, int16_t a5, unsigned int *a6, int16_t *a7, int a8);
void sub_E7CDB(int16_t *a1, int16_t a2, _WORD *a3, _WORD *a4);
unsigned int sub_E7DCA(int a1, int a2, _WORD *a3, _WORD *a4, _BYTE *a5);
int sub_E8029(int result, int16_t a2, _WORD *a3, _WORD *a4);
int sub_E8194(int16_t a1);
_BOOL1 sub_E8231(int a1, int a2);
void sub_E82B4(int16_t a1, int16_t a2);
char sub_E841A(int16_t a1);
// void sub_E84A5(int16_t *a1, int16_t *a2, int a3);
int ShowCombatResultMessage_E859D(int a1);
void ShowColonyReport_E85F7(int a1);
char HasStellarConverter_E86A0(int a1, int16_t a2);

int sub_E8739(char a1);
char sub_E8776(int a1);

int sub_E9358(int a1);
int16_t ResolveCombatAtStar_E938C(int a1, int16_t a2, int16_t a3, int a4, _BYTE *a5, char a6);
_BOOL1 sub_E9869(int a1);
int sub_E9871(int a1, uint8_t (*a2)(int), int a3, int a4);
int sub_E98BB();
int sub_E98F2(int result);
void sub_E9927(_BYTE *a1);
int sub_E9CD3(int a1, int a2, int a3);
// void sub_E9D62(int a1, int16_t *a2);
// void sub_EA2F1(int a1, int16_t *a2);
void AddBattleReport_EA8CA(int a1, int a2);
void sub_EA91B(int a1);
// void sub_EAAA1(int a1, int a2, int a3);
int16_t sub_EB192(int a1);
int sub_EB4DD(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
char sub_EB531(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
int sub_EB7C5(int a1);
char sub_EB7FD(int a1, int a2, int a3, int a4);
int16_t sub_EB87D(int a1);
_BOOL1 sub_EB9C8(int16_t a1, int16_t a2, int16_t a3);
_BOOL1 sub_EBA3A(int16_t a1, int16_t a2);
_BOOL1 sub_EBA7C(int a1);
int sub_EBA96();
_BOOL1 sub_EBAC3(int16_t a1, int16_t a2, char a3, int a4);
_BOOL1 sub_EBB0C(char a1, int16_t a2, int16_t a3, int a4, int16_t a5, int16_t *a6, int16_t *a7, _BYTE *a8, _BYTE *a9);
_BOOL1 sub_EBCB2(int16_t a1, int16_t a2, char a3);
int CalcDistanceParsecs_EBE79(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int CalcStarDistance_EBEB7(int16_t a1, int16_t a2);
int sub_EBEEB(int a1, int a2, int *a3, int *a4, int *a5);
char sub_EC15C(int a1, _BYTE *a2, char a3);
char sub_EC2AF(char *a1, int a2);
char sub_EC2FD(int a1, int16_t a2, int a3);
int sub_EC3CE(int a1, uint8_t *a2, uint8_t *a3);
char sub_EC4FE(uint8_t *a1, uint8_t *a2);
void sub_EC601(uint8_t *a1, uint8_t *a2);
int sub_EC61E(int a1);
int sub_EC65A(int16_t a1, int16_t a2, char *a3, int16_t *a4, int a5);
int sub_EC767(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t *a7, int a8);
void sub_EC831(int16_t *a1, int16_t a2, char *a3, int16_t *a4, int a5);
int UpdateColonyRaces_EC97C(char *a1);
int sub_ECB65(int a1, int a2);
void sub_ECBF7(int a1, int a2);
void sub_ECE05(int a1, int a2, int a3, int16_t a4, int a5, int a6, int a7, int a8, int16_t a9, int a10, int a11, int a12, int a13, int a14);
void sub_ECECA(int a1, int a2, int a3, int a4, int16_t a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14);
// int16_t ConquerColony_ECF41(char *a1, int a2, int a3, int a4);
void sub_ED260(int a1);
unsigned int sub_ED44A();
int sub_ED59D(char *a1);
int sub_ED5E7(char *a1);
int sub_ED61D(char *a1);
int sub_ED674(char *a1);
int sub_ED6B7(char *a1, int16_t *a2, int a3);
int sub_ED713(char *a1, int a2);
char sub_ED7A3(int a1, int a2, int16_t a3);
int16_t sub_ED82F(int a1, int a2, int16_t a3);
// void sub_ED8BF(int a1);
// int sub_ED908(int a1, int a2);
int sub_ED9EC(char *a1, uint16_t a2);
_BOOL1 sub_EDAE2(int16_t a1);
_BOOL1 sub_EDB1D(int16_t a1);
int sub_EDB35(int a1, uint8_t (*a2)(_DWORD));
void sub_EDCBF(int a1);
char IsShipScrappable_EDD73(int a1);
int GetShipScrapValue_EDDD8(int a1);
int sub_EDDF7(int a1, char a2, char a3, int a4);
// void DestroyScrappedShips_EDF92(int a1);
void sub_EDFE0(int a1);
// void sub_EE0B0(int a1, int a2);
unsigned int sub_EE4A1(char *a1);
int sub_EEB3A();
int16_t sub_EEBF8(int16_t a1);
int16_t sub_EEC02(int16_t a1);
char sub_EEC98(int64_t a1);
uint8_t AddTurnMessage_EF629(int a1, int a2, int a3, int a4, int16_t a5, int16_t a6);
uint8_t AddTurnMessageAllPlayers_EF6BE(int a1, int a2, int a3, int a4, int16_t a5);
char sub_EF6F0(_BYTE *a1);
uint8_t sub_EF766(int a1, int a2, int a3);
uint8_t sub_EF7FD(int a1, int a2);
int sub_EF807(int a1, int a2);
int sub_EF80F(int a1, int a2);
int sub_EF817(int a1, int a2);
int sub_EF81F(int a1, int a2);
void AddEventMessages_EF827();
int sub_EFABA(int16_t a1, int16_t a2);
int sub_EFB50();
int sub_EFCEA(int a1, int a2);
char LoadNetSavedGames_EFE7A();
int sub_EFF87();
int sub_F009A();
// void sub_F03F2(int a1);
int sub_F0678(int a1, int a2);
int sub_F0801();
void sub_F084F(int a1, int a2);
// int sub_F0943(int a1);
char sub_F0B8C(int16_t a1, char a2);
// int sub_F0C8E(int16_t *a1);
// int ConfirmStartNetGame_F0E17(void *a1, char a2, char a3, int16_t *a4);
void sub_F1075(int a1, int a2);
void DrawConfirmStartNetGame_F166E();
int sub_F19C7();
void sub_F1AF4();
int DrawNetSaveSlots_F1CE6();
int DrawNetLoadGameScreen_F2082();
int sub_F21B2();
void sub_F22D5(int a1, int a2);
int sub_F2742(int16_t a1);
int sub_F27B7(int16_t a1, int16_t a2, char a3);
int sub_F28B4(int a1, int a2);
int16_t *DrawNetBackground_F2C8B();
int sub_F2DE5();
void DrawRaceSetupWait_F2F4E();
char sub_F30B9(int16_t a1, char *a2, _BYTE *a3, _BYTE *a4);
char *sub_F3119(int16_t a1, char *a2, char *a3, char *a4);
int sub_F31BB();
char sub_F33AE(int a1);
void sub_F33EE();
int DrawNetGameScreen_F34EA();
int sub_F37FC();
int sub_F38DC();
int sub_F390E(int a1, int a2);
int sub_F3A27(int16_t a1, int16_t a2, int a3, int a4);
char ClearScreenBlack_F3AC8();
// void NetGameScreen_F3AE4(int16_t *a1);
int sub_F3D67();
int sub_F3E09(int16_t a1);
int sub_F3E42(int a1);
// int sub_F3FC6(int a1, int a2, int a3, int16_t *a4);
// int sub_F40D3(int a1, int a2, int a3, int16_t *a4);
// void sub_F41AD(int a1, int a2, int a3, int16_t *a4);
// void sub_F42CA(int a1, int a2, int a3, int16_t *a4);
void sub_F44BB();
void sub_F45DB();
int InitModemSettings_F46E7();
void sub_F4981();
int nullsub_13(_DWORD, _DWORD); // weak
int sub_F4B41(char a1, int a2, int a3);
void *GetGameFlagsTable_F4B81();
// char sub_F4C45(int a1);
void sub_F4D0E();
char sub_F4D24(int a1, int16_t a2);
char sub_F4D39(int16_t a1, _WORD *a2, _BYTE *a3, char a4, int a5);
char sub_F4D46(int16_t a1, _WORD *a2, _BYTE *a3, char a4, int a5);
void sub_F4D53();
// void NetLoadGameScreen_F4D99(int16_t *a1);
// int MarkCheatPatternFlag_F4FD5(_BYTE *a1, int a2);
// void sub_F520A(int j, int a2);
int sub_F53CB();
void InitNetScreenState_F53D7(int16_t a1);
int sub_F54A0();
void ResetNetScreenState_F54BE();
void sub_F54CF();
void sub_F54D9();
void sub_F551B();
int sub_F552A();
int sub_F5573();
int sub_F55A4(int a1, int a2, int a3, int a4);
int sub_F5691();
// void EnterNetGameName_F5777(int16_t *a1);
unsigned int sub_F5883(char *a1);
void sub_F5A9F(int a1, int a2, uint16_t a3, uint16_t a4, char *a5);
void sub_F67C1(uint16_t a1, uint16_t a2, uint16_t a3, char *a4);
int NetSendMessage_F6816(int a1, int16_t a2, int a3, uint16_t a4);
// int sub_F69FE(int a1, int a2, int a3, int16_t *a4);
int StreamSeek_F6F90(int a1, int a2, int a3);
int sub_F6FD9(int a1);
int sub_F7023(void *a1, int a2, int a3, char *a4);
int sub_F707D(void *a1, int a2, int a3, char *a4);
_BYTE *sub_F70EB(int a1, uint8_t *a2, int16_t *a3, char *a4, int a5);
// char *sub_F73C2(int a1, int a2, int16_t *a3);
void sub_F747B(char *a1, void *a2, int16_t *a3);
void sub_F74CD(char a1, int a2, int a3);
char DecodeNetBroadcast_F79F6(char *a1, int16_t *a2, char a3);
void sub_F7E95();
void sub_F83D8(char *a1, int a2, int a3);
_DWORD *sub_F88D8(int a1, int a2, void *a3);
void sub_F8C8E(char *a1);
void sub_F8F98(int a1, int a2, int a3, int a4, int16_t a5);
void sub_F93E3(char *a1);
int sub_F9711(int a1, int a2, int a3);
char AddRelationEventOrSend_F975C(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
_DWORD *sub_F97CD(int a1, int a2, int a3, int a4, int16_t a5, int16_t a6);
void sub_F9C58(char *a1);
void sub_FA05D(int a1);
int sub_FA0D3(int result);
int sub_FA104(int a1);
int sub_FA16C(int a1);
int sub_FA270(char a1);
char sub_FA2A9();
char sub_FA2C5();
char sub_FA38F();
_BOOL1 sub_FA3D1();
char sub_FA3DC();
// char sub_FA521(char a1);
_BOOL1 sub_FA54B();
char sub_FA556();
char sub_FA5A3(int a1);
void sub_FA5AA();
char sub_FA5B9();
int sub_FA5C6();
int PickAudienceRequester_FA5CE();
// void sub_FA623(int a1, int16_t *a2);
void sub_FA728(char a1);
int sub_FA774(int a1);
char sub_FA795();
char sub_FA79B();
// void sub_FA7B0(int a1, int a2, int a3);
void sub_FA8A2(int a1, char *a2);
// void sub_FA97C(int a1, int a2);
unsigned int sub_FA991(char *a1);
// int sub_FAA71(int a1, int a2, int a3, int a4, int16_t *a5, int a6);
unsigned int sub_FAA94();
int sub_FAAC3();
// char sub_FAAD8(int16_t *a1);
// int sub_FAE80(int a1, int a2, int a3, int16_t *a4);
// char sub_FAEDB(int16_t *a1);
char sub_FB1F2(int a1, int a2, int a3, int a4);
// void sub_FB27B(int16_t *a1);
// _BOOL1 sub_FBE75(uint8_t a1, int16_t *a2);
// _BOOL1 sub_FBEE1(char a1, int a2, int a3, int16_t *a4);
int sub_FBF76(uint8_t a1);
unsigned int sub_FBFAF(char *a1);
int sub_FBFE2(int a1, int a2, int a3, int a4);
char sub_FC299();
// void sub_FC2D2(int16_t *a1);
void sub_FC470(int a1, int a2, int a3, int a4);
int sub_FC6A5();
int sub_FC734();
unsigned int sub_FC7AC(int16_t a1, int16_t a2);
int sub_FC845(int16_t a1, uint16_t a2);
int sub_FD199(int16_t a1, int16_t a2);
void sub_FD219(int16_t a1);
_BOOL1 sub_FD2F9(_BYTE *a1);
int sub_FD335(int16_t a1);
unsigned int sub_FD5EE(char *a1);
char sub_FD69F(int64_t a1);
int sub_FD7EA();
void sub_FD81C();
int sub_FD846(int result);
char sub_FD875(int a1, int16_t a2);
// char sub_FD911(int16_t a1, char a2, int16_t *a3);
char sub_FD95A(int a1, int a2);
char *sub_FDA3F(int16_t a1, int16_t a2);
unsigned int sub_FDAA7(int16_t a1, int16_t a2, int16_t a3, char a4);
// char sub_FDB01(char a1, int a2);
char sub_FDF93(int16_t a1, char a2);
// char sub_FE02C(int16_t a1, char a2, int16_t *a3);
char sub_FE0EA(int a1, int a2);
char sub_FE251(int a1, char a2);
// char sub_FE2E8(int16_t a1, char a2, int16_t *a3);
char sub_FE31F(int16_t a1, char a2);
char sub_FE359(int a1, int a2);
char sub_FE408(int16_t *a1, int a2);
// char sub_FE514(char a1, char a2, int a3);
// char sub_FE552(char a1, int16_t *a2);
// void sub_FE63E(char a1, int16_t *a2);
// void sub_FE785(int16_t *a1);
char sub_FE793(int a1);
// char sub_FE86B(int a1, int16_t *a2);
int nullsub_14(_DWORD); // weak
// void sub_FE8BE(int a1, int a2, int a3, int16_t *a4);
int sub_FE8C8(int a1, int a2);
int nullsub_15(_DWORD, _DWORD); // weak
// int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...); weak
int RandomWeightedIndexBytes_FE8DA(const uint8_t *a1, int a2);
int RandomWeightedIndex_FE92D(const uint16_t *a1, int a2);
int sub_FE96F(int a1, int16_t a2);
_BYTE *ShuffleByteArray_FE9B5(_BYTE *result, int16_t a2);
void ShuffleWordArray_FE9F5(int a1, int16_t a2);
void ShuffleDwordArray_FEA3C(int a1, int16_t a2);
void sub_FEA82(_BYTE *a1, uint16_t a2, int16_t a3);
int sub_FEB40(int16_t a1);
char *GetStarNameOrAntares_FEB51(int a1);
int sub_FEB70(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4);
// int sub_FEC20(int a1, int a2);
// int16_t CheatGiveCurrentPlayer_FEC99(int a1);
unsigned int LoadRStrings_FECDA();
void sub_FED3F(int a1, int16_t a2, int16_t a3);
_BOOL1 sub_FED77(char *a1, int16_t a2, char a3);
void sub_FEE4C(char *a1, int16_t a2, int a3, _BYTE *a4);
_BOOL1 sub_FF015(unsigned int a1, int a2);
char *sub_FF116(char *result, int16_t a2, int a3, int a4);
int sub_FF212();
int sub_FF477(int16_t a1);
int GetShipSpeed_FF496(int a1);
char sub_FF4E9(uint8_t* a1, char a2, int16_t a3);
char IsStarInOwnRange_FF593(int a1, int a2, int a3);   /* vlna 149 */
char IsStarWithinRange_FF5F8(int a1, int16_t a2, int16_t a3);
char IsStarInPlayerRange_FF666(int a1, int16_t a2);
char IsStarWithinExtendedRange_FF68A(int a1, int16_t a2);
char sub_FF6BE(int a1);
char CalcFleetTravel_FF799(int16_t *a1, int16_t a2, _BYTE *a3);
int sub_FFBD6(int16_t a1, int16_t a2, int16_t a3);
int SetShipsDestination_FFD08(int16_t *a1, int16_t a2, _BYTE *a3);
int sub_FFDDA(int a1, int a2);
void sub_FFEEA();
int sub_100010(int a1, void *a2, int16_t a3, int16_t a4);
void sub_10011B();
int16_t sub_10034D(int a1);
int16_t UpdatePlayerDriveSpeeds_10038C();
int sub_1003F2(int a1, int a2);
void sub_10041C(int16_t a1);
void sub_100519(int a1, int a2);
// void sub_100618(int a1, int a2);
unsigned int sub_100828();
void sub_10087D();
char sub_1009C3(int a1, char a2);
int sub_100A3E(_BYTE *a1);
_BYTE *sub_100A83(_BYTE *a1, _WORD *a2, _WORD *a3);
_BOOL1 sub_100BC5(int16_t a1, int16_t a2, _WORD *a3, int a4);
void sub_100D19(_BYTE *a1);
char sub_10119C(int a1, int a2, char a3);
int sub_10130A(int16_t a1, int16_t a2, int a3);
int sub_101483(int a1);
void sub_1014A4(int a1);
void AssassinateSpy_101768(int a1);
void RollLeaderAssassins_1018A3();
void sub_10192B();
int16_t sub_1019F0(int16_t a1, int16_t a2);
char *sub_101A42();
int CalcTradeTreatyBase_101B3C(int a1, int16_t a2);
int CalcTradeTreatyIncome_101BA4(int a1, int16_t a2);
int16_t sub_101C93(int a1, int16_t a2);
int CalcResearchTreatyBonus_101CC5(int a1, int a2);
void sub_101D53(int a1, int16_t a2);
void sub_101DE5(int a1, int16_t a2);
char *sub_101E77();
void StartTradeTreaty_101EE3(int a1, int16_t a2);
void StartResearchTreaty_101F82(int a1, int a2);
void sub_102037();
unsigned int sub_10206E();
int sub_10208A();
int sub_102428(int16_t a1, char a2);
int sub_10244D(int16_t a1, char a2);
int sub_10248B(int a1, char a2);
int sub_102547(int a1, char a2);
int sub_102597(int a1, char a2);
int sub_102633(int a1, char a2);
int16_t GetSpyCount_1026CF(int16_t a1, int16_t a2);
int sub_1026F1(int16_t a1, int16_t a2);
int16_t sub_102711(int16_t a1);
int sub_102739(int16_t a1);
int16_t sub_10275F();
int sub_102776();
int SetSpyCount_10278D(int16_t a1, int16_t a2, char a3);
int sub_1027D9(int16_t a1, char a2);
int sub_10283D(char a1);
int sub_1028A2(int16_t a1, int16_t a2);
int sub_1028D5(int16_t a1);
int sub_102912();
int sub_10294B(int16_t a1, int a2);
int sub_102994();
int16_t sub_1029D1(_WORD *a1);
void sub_1029FA(int a1);
int ResetPaletteDarkness_102CDF();
int16_t sub_102CF9();
int16_t sub_102D1B();
char *sub_102D3D(char *result);
char *sub_102D7D(char *result, int16_t a2);
int16_t sub_102D94(int16_t result, int16_t a2);
void PrintTextShrinkToFit_102DAB(int16_t a1, int16_t a2, int a3, int16_t a4, int a5, uint16_t a6, char a7);
void PrintShrinkToFit_102F10(int16_t a1, int16_t a2, int a3, int16_t a4);
void PrintShrinkToFitCentered_102F4F(int16_t a1, int16_t a2, int a3, int16_t a4);
void PrintShrinkToFitCenteredEx_102F78(int16_t a1, int16_t a2, int a3, int16_t a4, int a5);
void PrintShrinkToFitAlign2_102FA8(int a1, int a2, int a3, int a4);
_DWORD PrintFittedText_102FD8(_DWORD, int16_t, _DWORD, char, char); // weak
int sub_10315D(int a1, int16_t a2);
int sub_103183(int a1, int16_t a2, int a3);
int sub_1031AA(int x, int y, int w, int h, int str, int a_word);   /* vlna 95: doplneny registrove argumenty */
int sub_1031C6(int x, int y, int w, int h, int str, int a_word); // vlna 61
void sub_103200(int a1, int16_t a2, int a3);
void sub_10323B(int x, int y, int w, int h, int str, int a6);   /* vlna 121: doplneny registrove argumenty (eax/edx/ebx/ecx) */
int sub_1032FB(int result);
_BYTE *sub_103421();
char *GetSpyReportLbxName_1034CB();   /* wave 182 */
char *GetTheftReportLbxName_103521();   /* wave 182 */
void sub_1035AF(int16_t a1, int16_t a2, int16_t a3, int a4, uint16_t a5, char a6, int a7);
// int PrintWrappedText_10370A(int result, uint16_t a2, int a3, int16_t a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int a27, int a28, int a29, int a30, int a31, int a32, int a33, int a34, int a35, int64_t a36);
// 103915: vlna 73 - int PrintWrappedTextEx_103915(int a1, int x, int y, int str, int w);
int MeasureTextHeight_103952(_DWORD, _DWORD, _DWORD); // weak
int MeasureTextWidth_103971(_DWORD, _DWORD, _DWORD); // weak
int sub_103990();
void sub_1039B9();
void sub_1039C8();
int sub_1039D7();
void sub_1039EE();
void sub_1039FD();
void sub_103A0C();
void sub_103A1B();
int sub_103A2D(void);
int sub_103A3F(void);
int sub_103A51(void);
int sub_103A63(void);
int sub_103A78(void);
int sub_103A8D(void);
int sub_103AA2(void);
int sub_103AB7(void);
int sub_103BB3(int a1, int a2);
int PrintWrappedTextAltEx_103BC4(uint16_t a1, uint16_t a2, int16_t a3, int a4, int16_t a5);
int sub_103BE2(uint16_t a1, uint16_t a2, int16_t a3, int a4, int16_t a5, int a6);
int sub_103C01(int result);
int sub_103C07(int result, int a2);
int sub_103C23(int result, int a2);
int sub_103C3F(int result, int a2);
int sub_103C5B(int result, int a2);
int sub_103C77(int result, int a2);
int sub_103C93(int result, int a2);
int MeasureTextHeightAlt_103CAF(int16_t a1, int a2);
int MeasureWrappedTextHeight_103CD6(int16_t a1, int a2, char a3);
int16_t sub_103D0C();
int PrintWrappedTextAlt_103D53(uint16_t a1, uint16_t a2, int16_t a3, int a4, char a5, int a6, char a7);
// int LayoutFormattedText_103F5D(int a1);
int sub_104141(char a1);
char sub_1041BB();
int sub_104292(char a1);
// char HandleTextFormatCode_1043B0(uint8_t a1, int16_t a2, int a3, int a4);
char sub_10465A();
int sub_1046CE();
int sub_1046FF();
void sub_10478C();
int16_t *sub_1047D5();
int sub_10487F();
char sub_1048AC();
char sub_1048FF();
char sub_10494E(int16_t a1);
uint8_t *sub_10499B();
int sub_1049DB();
char sub_104A24();
int sub_104B2F();
unsigned int sub_104B6B(unsigned int result);
char sub_104BD7();
char sub_104C2C();
int sub_104DE7();
int sub_104F19();
int sub_104F6A(uint16_t a1);
char sub_104FEB(uint16_t a1, int a2);
// void sub_105089(int a1, int a2, int a3);
char sub_1053DA(char a1, int a2);
int sub_10541B(uint16_t a1, char a2, int a3);
char sub_10544B(uint16_t *a1);
int sub_1054B7(int a1);
int sub_1054E1(int a1);
char sub_105508();
void sub_105533();
char sub_10599E(int *a1, _BYTE *a2);
char sub_105A2C(char a1, unsigned int a2, int a3, int a4, char a5);
char sub_105B24(int a1, int a2, int a3, int a4, int a5);
char sub_105BA0(int a1, int a2, int16_t a3, char a4, char a5);
char sub_105BFB(char a1, int a2, int a3, char a4, char a5);
char sub_105CA4(int a1, int a2, int a3, int a4, char a5);
char sub_105D74(int a1, int a2, int a3, char a4, char a5);
char sub_105DAC(int a1, int a2, int a3, char a4, char a5);
char sub_105DEF(int a1, int a2, int16_t a3, char a4, char a5);
char sub_105E99(int a1, int a2, int a3, int a4, char a5);
void sub_105EDC(int a1, int a2, uint16_t a3, char a4, char a5);
char sub_105F89(int a1, int a2, int16_t a3, char a4, int a5);
void sub_105FE9(uint8_t a1);
void sub_106053(int16_t a1);
void sub_106171();
int sub_1067BB(int16_t *a1, int16_t *a2);
int sub_1067C4();
char sub_1067F0();
int sub_10683F();
int16_t sub_10688C(int16_t result);
int sub_1068F1();
int sub_1069EE(int result, int a2);
int16_t sub_106A6E();
char sub_106AF3();   /* vlna 121: vraci al, viz orion_part_17.c */
// void InfoScreen_106CAC(int16_t a1);
int DrawIncomeBreakdown_10709A(int *a1, int a2, int16_t a3);
_DWORD *DrawIncomeChart_107214(int a1, int a2, int a3, int a4);
int sub_1075AB(int a1);
int sub_10766E();
int sub_1078A9(int a1);
int sub_1078ED(int a1);
void sub_10794C(int a1);
unsigned int sub_107D5B(int a1, int16_t a2, int16_t a3);
void sub_107DEA();
// int InfoHistoryGraphPage_107E95(int a1, int a2, int a3);
int nullsub_16(_DWORD, _DWORD); // weak
int sub_108029(uint16_t a1, uint16_t a2, uint8_t a3);
int InfoTechReviewPage_108057(int a1, int16_t a2);
int DrawTechReview_108073(int a1, int16_t a2, int16_t a3);
char DrawTechReviewHover_10852A();
void sub_108611(int a1, int a2, int a3);
// void sub_1086D6(uint16_t a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int64_t a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, __int128 a27);
char sub_1088A0(int16_t a1, int a2, uint8_t a3);
int InfoRaceStatisticsPage_1089C6();
int nullsub_17(_DWORD, _DWORD); // weak
int sub_108E63(int result, int16_t a2, uint8_t a3);
int sub_108EC3(int result, int a2, int a3, int a4);
int sub_108F81(int a1, int16_t a2);
int nullsub_18(_DWORD); // weak
void InfoTurnSummaryPage_108F98(int a1, int a2);
void sub_1092BD();
void InfoReferencePage_109331(int a1, int a2);   /* vlna 123 */
void ReferenceCategoriesPage_1093CD(int a1, int a2);   /* vlna 123 */
void DrawReferenceCategoriesHover_1096D9();
void ReferenceHowToPage_109762(int a1);
void ReferenceCategoryPage_10988E(int a1);   /* vlna 123 */
void DrawReferenceCategoryHover_109D25();
// void sub_109DB5(int a1, int16_t *a2);
int sub_109E01(int16_t *a1);
void sub_109F9E(int16_t *a1, uint16_t a2);
int sub_109FBA(int a1);
int sub_10A036(char a1);
int16_t *sub_10A064(int16_t *result, int a2, uint8_t a3, uint8_t a4);
int sub_10A0A7(int a1, int a2, int a3);
int sub_10A188(int a1);
void sub_10A21D(int a1, int a2);
void sub_10A345(int a1, int a2);
void sub_10A3AD(int a1, int a2);
void sub_10A4A7(int a1);
int sub_10A4E2(int result);
char ScrollListNext_10A527(int a1);
char ScrollListPrev_10A540(int a1);
void sub_10A554(int a1, int a2);
int sub_10A5A3(int a1, char a2);
void sub_10A5E3(int a1, int16_t a2);
unsigned int sub_10A659(int a1);
int16_t sub_10A689(int a1, int16_t a2, int16_t a3);
// int DrawRaceRelations_10A6C0(int16_t a1, int a2, char *a3);
// void RacesScreen_10ACBA(int16_t *a1);
void sub_10BA3D(int a1, int a2);
_DWORD *LoadRacesScreenGraphics_10BD50(int a1);
void sub_10BDED(int a1);
void sub_10BFBD(int a1);
int sub_10C4E9(int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8, _WORD *a9);
char sub_10C670(int a1, int16_t a2);
char sub_10C7F6(int a1, int16_t a2);
int sub_10C88D(int16_t *a1);
void DrawRacesScreen_10C8E0();
int sub_10CBDF(int16_t a1, int16_t *a2);
void sub_10CC4D(int16_t *a1);
void sub_10CCC5(int a1);
void sub_10CD65(int a1, int16_t *a2);
int sub_10CDC1(int a1);
int16_t sub_10CDD8(_WORD *a1);
int16_t sub_10CE64(int a1, int a2, int16_t a3, _WORD *a4, int a5);
int16_t sub_10CEBE(int a1, int a2, uint16_t a3);
int sub_10CEF6(int16_t *a1, int16_t a2, int16_t a3, char a4);
void sub_10CFD7(int a1);
// int ShowTechStolen_10D041(int16_t a1);
int ShowTechTaken_10D0DA(int16_t *a1, int a2, int a3);   /* wave 182 */
// int ShowTechCaptured_10D167(int16_t a1, int a2, int16_t a3);
void ShowResearchCompleted_10D1FC(int16_t a1);
// int16_t ShowTechBreakthrough_10D31C(int64_t a1, int16_t a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, __int128 a21, int64_t a22, int64_t a23, int a24, int a25);
int sub_10DA98(int a1, char a2, char a3, char a4);
int nullsub_19(_DWORD); // weak
void sub_10DB17(int a1, int16_t a2, uint8_t a3);
// int sub_10DB69(int a1, int16_t *a2);
// int16_t ChooseResearchScreen_10DBCE(int a1, int16_t *a2);
// void ResearchScreen_10DC12(int a1, int a2, int a3, int16_t *a4);
// char DrawResearchScreen_10E4B2(int a1);
// int sub_10E563(int result, int a2);
// int16_t *DrawResearchCategories_10E6C7(int a1, int a2, int a3, int16_t *a4);
void DrawResearchCategoriesHover_10EC96();
void sub_10ECE2(int a1);
void sub_10ED00(int a1);
int sub_10EE6F(int result);
int sub_10EF45(int a1, int16_t a2);
void sub_10EFC3(int16_t *a1);
int DrawResearchStatus_10F089(int a1, int a2);   /* vlna 144: dva registrove argumenty + navratova hodnota */
void sub_10F409(int a1, _WORD **a2);
void sub_10F49B(int a1, uint16_t a2);
void DrawResearchCost_10F62F(int a1, int16_t a2);
char *GetResearchFieldName_10F772(int16_t a1);
char *GetTechNameWithLevel_10F7A1(int16_t a1, int16_t a2);
int sub_10F884(int16_t a1);
char sub_10F8B7(int16_t a1);
int sub_10F8ED(int16_t a1);
int sub_10F919(int result, int16_t a2);
int sub_10F94B(int result, int a2, int a3, int16_t a4);
void sub_10F9E0(int16_t a1, int a2);
int sub_10FA35(int result, int16_t a2, uint8_t a3);
int sub_10FA95(int a1, int16_t a2);
void DrawTurnSummaryScreen_10FAAC();
int16_t TurnSummaryScreen_10FB02();
int16_t SaveInputContext_10FE41(int a1);
int16_t RestoreInputContext_10FEC1(int a1);
// void start(); weak
int sub_1101F0(int a1, int a2, int a3, int a4);
int Beep_110AFC();
void MarkMemPoolReady_110B34();
int16_t IsMemPoolReady_110B5C();
_DWORD *PoolAlloc_110B89(int a1, int a2);
int GetBlockRequestedSize_110C29(int a1);
_DWORD *PoolAllocFallback_110C62(int a1, int a2);
_DWORD *AllocateFirstBlock_110CEE(int a1, int a2);
_DWORD *AllocateNextBlock_110D3C(int a1, int a2);
_DWORD *PoolRawAlloc_110DFE(int a1);
int sub_110E36(int a1);
void PoolAllocAbort_110EC3(int a1, int a2);
void AbortBlockTooSmall_110F3A(int a1, int a2, int a3);
unsigned int GetFreeMemoryKb_110F89();
int GetLinearSpaceFree_110FE7();
int GetDosSpaceFree_111090();
_DWORD *PoolAllocNoHeader_111131(int a1, int a2);
_DWORD *TryAllocateFirstBlock_111188(int a1, int a2);
_DWORD *TryAllocateNextBlock_1111D6(int a1, int a2);
_DWORD *SaveBlockUsage_11127C(int a1);
_DWORD *RestoreBlockUsage_1112B4(int a1);
int MarkBlock_1112EC(int a1, int a2);
_DWORD *ReleaseBlock_1113CC(int a1, int a2);
int GetRemainingBlockSpace_111499(int a1);
int FindMoxSetPath_1114D7(_BYTE *a1, _BYTE *a2);
int GetFileSize_111610(int a1);
int *GetFileDateTime_111660(int a1);
int GetFreeDiskSpace_111763();
int DeleteFile_1117BF(int a1);
bool FileExists_11181C(int a1);
int SetSoundLbxName_11190B(int a1);
int SetMusicLbxName_111932(int a1);
int SelectResourceModule_111959(int a1);
int sub_1119BE(int a1);
int sub_111A82();
void sub_111ACD();
int sub_111AE2();
int sub_111B77();
int sub_111BD6();
int sub_111CA3();
int sub_111D70(char a1, int a2, int a3);
void sub_111F3E();
int sub_11215B();
int sub_1121BA();
void EnableSoundFx_112269();
int DisableSoundFx_11229C();
int sub_1122C0(int a1);
int sub_112399(int a1);
int sub_112656();
char sub_112686(int a1);
void sub_11275E(int a1);
int StopSoundFx_1127A3(int result);
int StopAllSoundFx_112816();
void sub_112857(int a1);
int sub_1128A9();
int sub_1128EA(int a1);
int sub_11299D(int a1);
void sub_1129FA(int a1, int a2);
char sub_112A5C(int a1);
int sub_112B06(int a1);
void sub_112B5C(int a1, int a2);
char sub_112BBE(int a1);
void sub_112C29(int a1, int a2);
int sub_112C96(int result, int a2);
void sub_112CD9(int a1, int a2);
void EnableMidiMusic_112D4F();
void DisableMidiMusic_112D82();
void sub_112DA6(int a1);
void sub_112E0F(int a1);
void sub_112FD4();
void sub_113000();
unsigned int sub_11302C(unsigned int result);
int sub_11307E();
void sub_1130BB(int a1);
int sub_1130F0(int result);
int sub_11312B(int result);
bool sub_113166();
void sub_1131BB(int a1);
int sub_1131F0(int a1, int a2);
int sub_113475(char *a1, int a2);
int sub_1136CA(int result);
int SetStreamLbxName_1136EC(_BYTE *a1);
int PlayStreamMusic_113765(int a1, int a2);
int PlayStreamMusicDefaultVolume_113A20(int a1);
int StopStreamMusic_113A4E();
void SetStreamMusicSampleVolume_113AF2(int a1);
int GetStreamMusicSampleVolume_113B56();
int SetStreamMusicLoops_113BAC(int result);
bool sub_113BCE();
int FadeOutStreamMusic_113C28(int result);
unsigned int SetStreamMusicVolume_113C6B(unsigned int result);
int GetStreamMusicVolume_113C9B();
int FadeInStreamMusic_113CBD(int result);
void EnableStreamMusic_113CFB();
int DisableStreamMusic_113D23();
void RunGameAndExit_113D47(int a1, _BYTE *a2); // vlna 13: odebran
int ShutdownSystems_113DBD();
int sub_113E08(int a1, int a2);
int16_t GetFieldCount_113E65();
void sub_113E92();
void sub_113EE2();
void sub_113F0A();
int16_t sub_113F32();
int16_t sub_113F5F();
int16_t sub_113F8C();
int GetFieldUnderMouse_113FB9();
char *GetHoverField_114177();
unsigned int AddHiddenField_11438B(int16_t a1, int16_t a2, int16_t a3, int16_t a4, _BYTE *a5, int16_t a6);
int AddCircleField_1146FD(int16_t a1, int16_t a2, int16_t a3, _BYTE *a4, int16_t a5);
int AddHiddenFieldClipped_114A00(int16_t a1, int16_t a2, int16_t a3, int16_t a4, _BYTE *a5, int16_t a6);
unsigned int AddHotKey_114C72(_BYTE *a1, int a2);
unsigned int sub_114DCA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int64_t a7, int16_t a8);
unsigned int InitPictureField_114FBA(int16_t a1, int16_t a2, int a3, _WORD *a4, _BYTE *a5, int16_t a6);
char *AddButtonField_1151B0(int16_t a1, int16_t a2, int a3, _WORD *a4, _BYTE *a5, int16_t a6);
int AddToggleButtonField_11523B(int16_t a1, int16_t a2, int a3, _WORD *a4, int a5, _BYTE *a6, int16_t a7);
int AddLockableButtonField_1152DF(int16_t a1, int16_t a2, int a3, _WORD *a4, int a5, _BYTE *a6, int16_t a7);
int AddMultiButtonField_115383(int16_t a1, int16_t a2, int a3, _WORD *a4, int a5, int a6, _BYTE *a7, int16_t a8);
unsigned int sub_115478(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int a9, _BYTE *a10, int16_t a11);
int sub_1156E2(int16_t a1);
char *sub_115994(int16_t a1);
char *sub_115AC0(int16_t a1);
char *sub_115BEA(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int a5, int16_t a6, int16_t a7, int a8, int16_t a9, int16_t a10);
char *sub_115E3B(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int a9, _BYTE *a10, int16_t a11);
int16_t sub_1160AE(int a1);
int sub_1166F5(int a1, int a2);
int16_t sub_117174(int16_t a1);
int GetInput_1171AB(int a1, int a2, int a3, int a4);
int16_t sub_117262();
void sub_1172B0(int a1, int a2);
void sub_1172D4();
void sub_1172FC();
char *sub_117324(int16_t a1);
int16_t sub_1173DC(int16_t a1);
int sub_117493();
int sub_1174CB();
int16_t sub_118FD4(int16_t result, int16_t a2, int16_t a3);
int sub_11919E(int result);
int AssignAutoFunction_1191CA(int result, int a2);
int SaveAutoFunction_119226();
int RestoreAutoFunction_11924F();
void DeactivateAutoFunction_119281();
void ActivateAutoFunction_1192A9();
int CallAutoFunction_1192D1();
int sub_119300();
int sub_119325();
int sub_1193A0();
int16_t RestoreFieldCount_119400(int16_t a1);
int16_t sub_119441();
int16_t sub_11946A(int16_t result);
int16_t sub_1194C4();
void sub_1194F6();
int16_t ClearKeyboardBuffer_11951E();
int SetHelpList_1196B8(int a1, int a2);
void DeactivateHelpList_1196F7();
int sub_119732();
int16_t SaveFieldState_119861();
void *RestoreFieldState_1198F9();
int sub_119D61(int16_t a1, int16_t a2, int a3);
int sub_11A2C8();
int sub_11A558();
int sub_11A5D0(int16_t a1, int16_t a2);
char sub_11A6C4(int16_t a1, int16_t a2, int16_t *a3, _BYTE *a4, _BYTE *a5);
int sub_11A7B9();
int sub_11A92E(int a1, int a2, int a3, int a4, int a5, int a6, int16_t a7, int16_t a8, _BYTE *a9, int16_t a10);
char sub_11AB8A(int16_t a1);
int sub_11ADB4(int a1, int a2);
int sub_11AEF7();
int sub_11AF64(int16_t a1);
int16_t sub_11B05A(char *a1, int16_t a2);
int16_t ClearFields_11C2F0();
char sub_11C358(int16_t a1, int16_t a2, char a3);
int sub_11C3C5(int16_t a1, int a2, int a3, int16_t *a4, _BYTE *a5, int16_t a6);
int RunListMenu_11C4C1(int16_t a1, int16_t a2, int16_t a3, int a4, _BYTE *a5, int a6, int16_t *a7, int a8, int16_t a9, int64_t a10, int a11, int a12, int a13);
void sub_11C817();
char *sub_11C83D(int16_t a1, int16_t a2, int16_t a3, int a4, int16_t a5, int a6, int16_t a7, int16_t a8, int64_t a9, int a10, int a11, _BYTE *a12, int a13);
int sub_11CACE(int16_t *a1);
int sub_11CEF5(int a1, int a2, int a3, int a4);
int sub_11E718();
int sub_1203E4();
int16_t sub_120486(int a1);
int sub_120526(int a1);
int LoadPalette_1205E6(int16_t a1, int16_t a2, int16_t a3);
int GetStringWidth_12066F(int a1);
int16_t sub_120705(int a1, int a2);
int16_t sub_120940(int a1, int a2);
int SetFontStyle_120BB5(int a1, int a2);
int SetFontStyleShadow_120CCB(int16_t a1, int a2);
int sub_120D05(int16_t a1, int a2);
int SetFontStyleOutline_120D79(int16_t a1, int a2);
int sub_120DB3(int16_t a1, int a2);
int SetFontEffectColors_120DED(int16_t a1, int a2);
int SetFontLineSpacing_120E24(int a1);
char sub_120E60(char result);
int16_t SetFontCharSpacing_120E8C(int16_t result);
int SetFontColors2_120EB9(int result);
int SetFontColors3_120F07(int result);
char sub_120F55(char result);
int PrintNumber_12102B(int a1, int a2, int a3, int a4);
int PrintRight_1210B7(int16_t a1, int16_t a2, int a3);
int PrintCentered_1210FD(int16_t a1, int16_t a2, int a3);
int PrintNumberRight_121153(int a1, int a2, int a3, int a4);
int PrintNumberCentered_121199(int a1, int a2, int a3, int a4);
int sub_12126B(int16_t a1, int16_t a2, int a3, int a4);
int Print_1212B3(int16_t a1, int16_t a2, int a3);
int PrintDisplay_1212EB(int16_t a1, int16_t a2, int a3, int16_t a4);
unsigned int sub_121814(int16_t a1, int16_t a2, int a3, int16_t a4, int a5);
int UseFontColors1_121B40();
int UseFontColors2_121B8C();
int UseFontColors3_121BD8();
int16_t sub_121C24(int a1, int a2, int a3, int a4);
int16_t DebugPrint_121CE5(int16_t a1, int a2, int a3);
int16_t sub_121D19(int a1, int a2, int a3, int a4);
int DrawChar_121DEB(int a1, int16_t a2, uint8_t a3);
int sub_121E85(int a1, int16_t a2, uint8_t a3);
int16_t DebugPrintAt_121F7B(int16_t a1, int a2, int a3);
int FindBrightestColor_122119();
int16_t GetFontIndex_122201();
char *GetFontColors_12222E();
int16_t GetFontHeight_122259();
int16_t sub_122286();
char *sub_1222B3();
char *sub_1222DE();
int sub_122309(int16_t a1, int16_t a2, int a3, int16_t a4, int a5);
int sub_12260F(int a1, int16_t a2, uint8_t a3);
int sub_1227EC(int a1, int16_t a2, uint8_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
char PrintToBitmapRight_12297B(int16_t a1, int16_t a2, int a3, int a4);
char PrintToBitmapCentered_1229C5(int16_t a1, int16_t a2, int a3, int a4);
char sub_122A1F(int16_t a1, int16_t a2, int a3, int16_t a4, int a5);
char PrintToBitmap_122A6E(int16_t a1, int16_t a2, int a3, int a4);
char PrintToBitmapDisplay_122AAB(int16_t a1, int16_t a2, int a3, int16_t a4, int a5);
char sub_122D8A(int16_t a1, int16_t a2, int a3, int16_t a4, int a5, int16_t *a6);
int sub_123070(int a1, int a2, uint8_t a3, int16_t *a4);
int sub_1231B1(int a1, int16_t a2, uint8_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t *a8);
int16_t sub_123387(int16_t result);
int GetMouseSensitivity_1233B4();
int RestoreMouseSensitivity_123437();
void InitMouse_123491();
// OBSLUZNA RUTINA MYSHI - argumenty odpovidaji registrum AX/BX/CX/DX,
// se kterymi ji volal DOS ovladac (viz definice v orion_part_19.c).
void MouseIsr_1236D1(int a1_eventMask, int a2_buttons, int a3_x, int a4_y);
void InstallMouseHandler_1237F3();
void SetMouseHandlerMoveButtons_12386C();
void SetMouseHandlerMove_123926();
void sub_1239E0();
void sub_123A08();
int16_t sub_123A30();
int16_t sub_123A64();
int16_t GetMouseX_123ABA();
int16_t GetMouseY_123AE7();
void SetMousePosition_123B14(int16_t a1, int16_t a2);
void SetMouseDriverPosition_123B58(int16_t a1, int16_t a2);
int16_t GetClickX_123BC1();
int16_t GetClickY_123BEE();
int16_t sub_123C1B();
int16_t sub_123C48();
int16_t sub_123C84();
int16_t sub_123D53();
void ShutdownMouse_123DD9();
int16_t SetMouseList_123E6C(int a1, int16_t a2);
int16_t FindMouseRegion_123EA7();
int sub_123FFB();
int sub_124039();
int16_t GetMouseButtons_124075();
int WaitMouseRelease_124105();
int sub_12435C();
int sub_12439D();
unsigned int Random_1247A0(unsigned int a1);
int SetRandomSeed_124820(int result);
int GetRandomSeed_12484C();
int RandomizeSeedFromTime_124878();
int16_t SetVideoMode_1248AB(int16_t a1);
char GetDrawPage_124AA2();
int SetTextMode_124ACE();
void sub_124B65();
int16_t sub_124B98();
int sub_124BCF();
void sub_124C08();
int16_t sub_124C3B();
void sub_124C9B();
void sub_124CCE();
int SetPageOff_124D41();
int SetPageBack_124D7A();
void *CopyOffToBack_124DEC();
void *CopyBackToOff_124E36();
int sub_124E80(int a1, int a2, int a3, int a4);
int TogglePages_124ECB();
int sub_125064(int a1);
int sub_1252C2();
void sub_125300();
int AllocScreenBuffers_12537D(int a1, int a2);
int sub_12542A();
int sub_1254C0();
void *CopyOffPageToVideo_1255DF();
_DWORD *sub_12567F();
void *sub_125814();
int sub_125CE1();
int sub_125D18();
int sub_125D4F();
int sub_125E13(int a1, int a2);
int sub_125FFB(int a1, int a2, int a3);
int sub_126224(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int sub_1263FF();
int sub_12641A();
void ExitWithMemoryInfo_12643D(int a1, int a2);
void ExitWithMessage_126487(char *a1, int a2);
// int64_t sprintf(_DWORD, char *, ...); weak
// int atoi(_DWORD); weak
// int fopen(_DWORD);
// int fgets(_DWORD, _DWORD, _DWORD, _DWORD); weak
// int fclose(_DWORD); weak
_DWORD *LbxLoad_126ABD(int a1, int a2);
_DWORD *LbxReload_126AFD(int a1, int a2, int a3);
_DWORD *LbxReloadNext_126B42(int a1, int a2, int a3);
_DWORD *LbxReloadRecords_126BDD(int a1, int a2, int a3, unsigned int a4, uint16_t a5, int16_t a6);
_DWORD *LbxReloadNextRecords_126C37(int a1, int a2, int a3, unsigned int a4, uint16_t a5, int16_t a6);
_DWORD *LbxLoadRecordsTo_126C91(int a1, int a2, int a3, unsigned int a4, uint16_t a5, int16_t a6);
_DWORD *LbxLoadEntry_126CEB(int a1, int a2, int a3, int a4);
_DWORD *sub_126F3B(int a1, int a2, int a3, int a4, unsigned int a5, uint16_t a6, int16_t a7);
int sub_127233(int a1, int a2, int a3, int a4);
void LbxError_1273DC(int a1, unsigned int a2, int a3, int a4);
int sub_127593(int a1);
int sub_12760B(char *a1);
// unsigned int MemSet_127678(char *a1, unsigned int result, int a3);
void *MemCopyAligned_1276AE(void *result, void *a2, unsigned int a3);
void *MemCopyDwords_1276BD(void *result, void *a2, int a3);
// unsigned int MemClear_127776(_BYTE *a1, unsigned int result);
_BYTE *MemCopy_12779E(_BYTE *result, _BYTE *a2, unsigned int a3);
void MemSwap_1277DE(void *a1, void *a2, unsigned int a3);   /* vlna 152 */
int DetectWindows_127880();
int sub_1278A3();
int sub_127969();
_DWORD *sub_1279AF(int a1, int a2);
int LbxCacheLoad_127C27(int a1, int a2, int a3);
_DWORD *sub_12816C(int a1, int a2, int a3, int *a4);
int sub_12857C(int a1, int a2, int *a3, _DWORD *a4, int a5);
int sub_1286BB(int *a1, _DWORD *a2);
// int itoa(_DWORD, _DWORD, _DWORD, _DWORD); weak
// int fread(_DWORD, _DWORD, _DWORD, _DWORD); weak
int SetWindow_128AB6(int16_t a1, int16_t a2, int16_t a3, int a4);
int16_t SaveWindow_128B49();
int16_t RestoreWindow_128B98();
int16_t ResetWindow_128BE7();
char Fill_128C32(int a1, int a2, int a3, int a4, int16_t a5);
char sub_128EDE(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
int sub_129130(int a1, int a2, int a3, int a4, int16_t a5, int16_t a6, int16_t a7);
char sub_129399(int a1, int a2, int a3, int a4, int a5, int16_t a6, int16_t a7);
char PutPixel_12972D(int16_t a1, int16_t a2, char a3);
int DrawFrame_1297C3(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6);
char ShadeRect_1298DE(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
char RemapRect_12991D(int a1, int a2, int a3, int a4, int16_t a5);
char sub_129B84(int16_t a1, int16_t a2, int16_t a3, int16_t a4, unsigned int a5, uint8_t *a6, int16_t a7, int a8, int a9);
// int memset(_DWORD, _DWORD, _DWORD); weak
void *sub_129C88();
void *sub_129C8E();
// int strerror(_DWORD); weak
// int fwrite(_DWORD, _DWORD, _DWORD, _DWORD); weak
// int access(_DWORD, _DWORD); weak
// int fseek();
int64_t j___clock(_DWORD, _DWORD, _DWORD); // weak
// int fflush(_DWORD); weak
int sub_129FF9(int16_t a1, int16_t a2, int a3);
int FlicDraw_12A478(int16_t a1, int16_t a2, int a3);
int sub_12A914(int16_t a1, int16_t a2, int a3);
int sub_12AAA1(int16_t a1, int16_t a2, int a3);
int sub_12ABCC(int16_t a1, int16_t a2, int a3);
int sub_12ACA4(int16_t a1, int16_t a2, int a3);
int sub_12AE00();
int sub_12AEC0(int16_t a1, int16_t a2, int a3);
int sub_12AFCC(int a1);
int sub_12B0B7(int16_t a1, int16_t a2, int a3);
int sub_12B2D9(int a1);
int sub_12B3E0(int result);
int sub_12B501(int result);
void EnableClipping_12B634();
void DisableClipping_12B65C();
bool sub_12B6D4(int a1);
int sub_12B726(int result);
int FlicSetFrame_12B753(int a1, int a2);
int FlicUnpackIfNeeded_12B79D(int a1);
int sub_12B7E1(int result, int a2, _WORD *a3);
int sub_12BAEB(int16_t a1, int16_t a2, int a3);
int sub_12BC0B(int16_t a1, int16_t a2, int a3);
int sub_12C117(int a1, char a2, int16_t a3, int16_t a4);
void MarkTime_12C2A0();
int ReleaseTime_12C2C6(int result);
int ReadKey_12C2E1();
int PeekKey_12C35B();
char KeyPressed_12C392();
_BOOL1 sub_12C3D3();
void InstallKeyboardIsr_12C420(int a1, int16_t a2);
void RestoreKeyboardIsr_12C493();
void KeyboardIsr_12C4D8();
int WaitForKey_12C574();
int sub_12C5AE();
int OpenFileAnimation_12C607(int a1, int a2, int a3, int a4);
int DrawFileAnimationFrame_12C7CC();
int sub_12CAD6(int16_t a1);
int DrawNextFileAnimationFrame_12CD2D();
int sub_12D1C5(int a1, int a2, int a3, int a4);
int sub_12D408(int16_t a1);
int SetFileAnimationFrame_12D6B2(int a1);
int16_t sub_12D70B();
int16_t sub_12D745(int16_t a1);
int SetAnimBufferToBackPage_12D78E();
int SetAnimBuffer_12D7B7(int result);
int sub_12D7E3(int a1);
int sub_12D88F(int16_t a1, int a2);
int CreateBlankPicture_12D8F5(int16_t a1, int16_t a2, int a3);
int InitPictureHeader_12D943(int16_t a1, int16_t a2, _WORD *a3);
int GetPictureBufferSize_12DAA4(int16_t a1, int16_t a2);
int sub_12DAFC(int a1);
_BYTE *sub_12DFB2(int a1, int16_t *a2, int16_t a3);
_BYTE *sub_12E0B2(int a1, int16_t *a2);
char *sub_12E148(int a1, int a2, int a3, int a4, int a5);
int sub_12E1E0(int16_t a1, int16_t a2, int16_t *a3, int16_t a4);
char *ClearCursorImage_12E332(int16_t a1);
int sub_12E374(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4);
int16_t *sub_12E550(int16_t *a1, int16_t *a2, int16_t a3);
char sub_12E64F(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4);
char sub_12E8D4(int16_t *a1, int16_t *a2, int16_t a3);
_DWORD *sub_12E9A1(int a1, int a2, char a3);
char sub_12EB23(int a1, int a2, _WORD *a3, int *a4, uint8_t a5);
int sub_12EEE7(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4);
char sub_12EFBD(int a1, int a2, _WORD *a3, int *a4, int16_t a5);
int sub_12F2A2(int16_t *a1, int16_t a2, int16_t a3);
char sub_12F498(int16_t *a1, int a2, int16_t a3, int a4, int16_t a5);
int DrawPictureToBitmap_12F578(int a1, int a2);
int AddPictureToBitmap_12F7E6(int result, int a2, int16_t *a3, int16_t *a4);
int sub_12FDFF(int16_t a1, int16_t a2, int16_t a3, int16_t *a4, int16_t *a5, int16_t *a6, int16_t *a7, int16_t *a8, int16_t *a9, int16_t *a10, int16_t *a11);
int DrawBeamLine_130098(int a1, int a2, int a3, int a4, int a5);
int sub_1308A1(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int16_t a10, int16_t a11);
int sub_130E33(int a1, int a2, int a3, int a4, int16_t a5, int a6, int a7, int a8, int a9);
int sub_1311D5(int16_t a1, int a2, int16_t a3, int16_t a4, int a5, int16_t a6);
_WORD *sub_131528(_WORD *a1, int16_t *a2, int16_t *a3, _WORD *a4, _WORD *a5);
void sub_13165C(int16_t a1, int16_t a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
int MarkPaletteChanged_1318D4(int16_t a1, int16_t a2);
int ClearPaletteChanged_131922(int16_t a1, int16_t a2);
void *SavePalette_131970();
int RestorePalette_1319A3();
int sub_1319E4(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
char sub_131ACB(int16_t a1, char a2, char a3, char a4, char a5);
void sub_131B34();
char sub_131B5D(int a1, int a2, int a3, int a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8);
int sub_131E6B(int16_t *a1, int16_t *a2);
int ApplyPaletteChanges_131F7B();
_DWORD *sub_132065(int a1);
_BYTE *sub_13209C(_BYTE *a1);
_BYTE *sub_1320E9(_BYTE *a1);
int sub_132137(uint8_t a1, uint8_t a2, uint8_t a3, int *a4, int *a5, int *a6);
char sub_13234E(int a1, int a2, int a3, char *a4, char *a5, char *a6);
char sub_132461(int a1, int a2, int a3);
int AllocAligned_13259F(int a1);
int FreeAligned_132614(int a1);
_BOOL1 sub_132646(int a1, char a2, int a3);
int sub_132762();
int sub_1327A3();
int sub_1327E4();
int sub_132825();
void sub_132869(int a1, int a2, int a3, int a4);
void sub_1329D4();
int sub_132A11();
void CalibrateCpuTick_132AA4(); // vlna 13: odebran
/* SetDacPalette_132AF8 declared above (palette upload) */
void WaitVsyncIfNeeded_132B27();
void WaitVsync_132B41();
int SetPaletteDarkness_132C80(int a1);
char sub_132F27(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int StrUpper_132F5C(int a1);
int StrLower_132FCD(int a1);
int TrimString_13303E(int a1);
int SwapInt_1330D2(int *a1, int *a2);
int16_t SwapWord_133111(int16_t *a1, int16_t *a2);
char SwapByte_133154(char *a1, char *a2);
_BYTE *RemoveArrayItem_1331D2(int16_t a1, int a2, int a3, int16_t a4);
char sub_133237();
char sub_13372A();
int sub_1338C9(uint8_t a1, uint8_t a2, uint8_t a3);
_BYTE *GetPictureColor_133BAE(int a1, int a2, _BYTE *a3, _BYTE *a4, _BYTE *a5);
int RemapPicture_133C9C(int a1, int a2);
int sub_133D16(int a1, int a2);
char GetRemapColor_133DE1(uint8_t a1);
// int qsort(_DWORD, _DWORD, _DWORD);
int16_t sub_13432D(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4, int16_t a5);
int16_t sub_1344B0(int16_t *a1, int16_t *a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7);
int ApproxDistance_134637(int16_t a1, int16_t a2, int16_t a3, int16_t a4);
int ISqrt_134C92(unsigned int a1);
int DrawLine_134D2D(int a1, int a2, int a3, int a4, int16_t a5);
int sub_135357(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4);
_BYTE *sub_13579C(_BYTE **a1, int16_t a2, int16_t a3, char a4);
_BYTE *sub_135806(_BYTE **a1, int16_t a2, int16_t a3, char a4);
int DrawPatternLine_135870(int a1, int a2, int a3, int a4, int a5, int a6);
_BYTE *sub_135EDD(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);
_BYTE *sub_135F5D(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);
_BYTE *sub_136631(_BYTE **a1, int16_t a2, int16_t a3, char a4, char a5);
_BYTE *sub_1366AC(_BYTE **a1, int16_t a2, int16_t a3, char a4, char a5);
int sub_136728(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int a8);
int sub_1368D8(int a1, char a2, int a3);
int DrawLongPatternLine_136A2F(int a1, int a2, int a3, int a4, int a5, int a6);
_BYTE *sub_1370A3(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);
_BYTE *sub_137121(_BYTE **a1, int16_t a2, int16_t a3, int a4, _WORD *a5);
int sub_13719F(int a1, int16_t a2, char a3);
int sub_13743E(int a1, char a2);
void sub_1376CF(int a1, int a2);
int sub_137D86(int a1, int a2, int16_t a3, int16_t a4);
int sub_1380E0(int result, int16_t a2);
int ShiftPaletteRange_1381B5(int a1, int a2);
int sub_1382BF(int a1, int a2, int a3, int a4, int a5);
int GetAngleDegrees_1384B9(int a1, int a2);
int SinScale_138615(int16_t a1, int a2);
int CosScale_138776(int16_t a1, int a2);
int sub_1387B2(int16_t a1, int *a2, int *a3);
// int strcmp(_DWORD, _DWORD); weak
void sub_138C34();
void sub_138C58();
void sub_138C87();
int sub_138CB0(int a1, int16_t a2);
void *MemCopyKb_138CE0(void *result, void *a2, int a3);
int sub_138CEE(int a1, int a2, int a3, int a4);
// _DWORD fscanf(_DWORD, char *, ...); weak
// int fputs(_DWORD, _DWORD); weak
int sub_138F3B(int a1, int a2, int (*a3)(_DWORD, _DWORD, _DWORD, _DWORD), int a4);
int sub_139062();
void sub_1390BB(int a1, int a2, int a3);
int sub_139127();
int sub_139153(int a1, int16_t a2, int a3, uint16_t a4);
int sub_139294(_BYTE *a1);
void sub_139358();
void sub_139387();
int sub_139447();
int sub_139476();
int sub_139659();
char *sub_13968A(int a1);
int sub_13974F(int a1);
int sub_13982D(int a1, int a2, int a3, int a4, int a5);
void sub_13998F(int a1, int a2);
// int memmove(_DWORD, _DWORD, _DWORD); weak
// int unknown_libname_1(_DWORD, _DWORD, _DWORD); weak
// int unknown_libname_2(_DWORD); weak
// int strncpy(_DWORD, _DWORD, _DWORD); weak
int sub_139AF3(int a1, int16_t a2, int16_t a3, int16_t a4);
int sub_139D7E(int a1, int16_t a2, uint16_t a3);
int sub_13A4A9(int a1, int a2, int16_t a3, int a4);
int sub_13A711(int16_t a1);
int sub_13A7CC(int a1, int16_t a2);
int sub_13A84F();
int sub_13A993(int a1, int a2);
void sub_13AAC1();
int sub_13AAE9(int a1, int a2);
int sub_13AC01(int16_t a1, int16_t a2);
// int strncmp(_DWORD, _DWORD, _DWORD); weak
int OpenStreamFile_13AD33(int16_t *a1, int a2);
int CloseStreamFile_13AE74(int a1);
int sub_13AEBB(int result, int a2, int a3);
int sub_13AFD2(int a1, int a2);
int sub_13B009(int a1, int a2);
int sub_13B9BD(int a1, int a2);
int sub_13BA86();
int sub_13BAFB(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int16_t a10, int a11, int16_t a12, int16_t a13, int16_t a14, int16_t a15, int16_t a16, int16_t a17, int16_t a18, int16_t a19);
int sub_13BEC4(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int16_t a10, int a11, int16_t a12, int16_t a13, int16_t a14);
int sub_13C22C(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6, int16_t a7, int16_t a8, int16_t a9, int a10, int16_t a11, int16_t a12, int16_t a13, int16_t a14, int a15, int16_t a16, int16_t a17, int16_t a18, int16_t a19, int16_t a20, int16_t a21);
// int stricmp(_DWORD, _DWORD); weak
// int vsprintf(_DWORD, _DWORD, _DWORD); weak
// int64_t time(_DWORD); weak
// int localtime(int, time_t *timer); idb
// int fgetc(_DWORD, _DWORD); weak
// int nfree(_DWORD); weak
// int nmalloc(_DWORD); weak
int sub_13CC5B(int a1, int (*a2)(_DWORD, _DWORD, _DWORD, _DWORD), int a3, int a4);
int sub_13CCC5();
int sub_13CDA5();
bool sub_13CE01(int a1, int a2, int a3, int a4);
int sub_13CED8(_BYTE *a1, int a2, int a3);
bool sub_13CFDD();
int sub_13D0F1(char *a1);
int sub_13D190(uint8_t a1);
int sub_13D1C7(int a1);
int sub_13D266();
int sub_13D2A6(uint16_t a1);
int sub_13D344();
int sub_13D39C(int a1);
int sub_13D44F(int a1);
int sub_13D5CB(int a1, int a2, int a3);
int sub_13D6D8(void);
int sub_13D75B();
int sub_13D805();
int sub_13D867(uint8_t a1, int a2, int a3);
int sub_13D919();
bool sub_13D97D();
int16_t sub_13DABB(int16_t a1, uint16_t a2, int a3);
int sub_13DE7E(int result, int a2, int16_t a3);
int sub_13DFBF(int16_t a1, int a2, uint16_t a3, uint16_t a4);
int NetLog_13E186(int a1, char a2);
// int toupper(_DWORD, _DWORD); weak
// int tolower(_DWORD); weak
int sub_13E47F(int a1, uint8_t *a2, int16_t a3, int a4);
int sub_13EBFE(int a1);
// int strupr(_DWORD); weak
int sub_13EE7E(int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5);
// void _CMain(int, char **argv); idb
// int64_t _InitRtns(_DWORD); weak
void sub_13F1D8();
// int strcat(_DWORD, _DWORD); weak
// int int386(_DWORD, _DWORD, _DWORD); weak
// int sound(_DWORD); weak
// int nosound(_DWORD); weak
int j___delay(_DWORD); // weak
// _DWORD printf(char *, ...); weak
// void exit(int, int status); idb
// int memavl(_DWORD); weak
// int memcpy(_DWORD, _DWORD, _DWORD); weak
// int strcpy(_DWORD, _DWORD); weak
// dos_getdiskfree: realna deklarace v decomp_compat.h, implementace v port_dos.cpp (vlna 09)
int j_unlink(_DWORD); // weak
bool sub_13F486();
int sub_13F52E();
int sub_13F59A();
void AilStartup_13F640();
int AilShutdown_13F7BC();
void sub_13F949();
void sub_13F94E();
void AilSetRealVect_13FA3E(int a1, int a2);
void AilSetUse16Isr_13FAB7(int a1, int a2, int a3);
int AilRestoreUse16Isr_13FB41(int a1);
unsigned int sub_13FBB5();
void sub_13FBBA(unsigned int a1);
int AilCallDriver_13FBC8(int a1, int a2, _WORD *a3, _WORD *a4);
void AilDelay_13FCDE(int a1);
int sub_13FD4B();
int AilApiReadIni_13FD50(int a1, char *a2);
int AilRegisterTimer_1400A9(int a1); // PORT (vlna 26): vraci handle casovace, viz orion_part_21.c
void AilSetTimerPeriod_140287(int a1, int a2);
void AilSetTimerFrequency_1402FD(int a1, unsigned int a2);
void AilStartTimer_1404C7(int a1);
void AilStopTimer_140596(int a1);
void AilReleaseTimerHandle_140665(int a1);
void AilReleaseAllTimers_1406D2();
void AilUninstallDriver_14090C(unsigned int a1);
int AilInstallDigIni_140979(); // PORT (vlna 26): vraci DIG_DRIVER handle, viz orion_part_21.c
int AilInstallDigDriverFile_140A57(char *a1, void *a2); // PORT (vlna 26): vraci DIG_DRIVER handle
int AilAllocateSampleHandle_140BB1(int a1);
void AilAllocateFileSample_140C96(int a1, int a2, int a3);
void AilReleaseSampleHandle_140D8F(int a1);
void AilInitSample_140DFC(int *a1);
int AilSetSampleFile_140E69(_DWORD *a1, int a2, int a3); // PORT (vlna 26): vraci uspech, viz orion_part_21.c
_DWORD *AilSetSampleAddress_140F6F(_DWORD *a1, int a2, int a3);
int *AilSetSampleType_140FF1(int a1, int a2, int a3);
void AilStartSample_141073(_DWORD *a1);
void AilStopSample_1410E0(int a1);
void AilResumeSample_14114D(int a1);
void AilEndSample_1411BA(int a1);
void AilSetSamplePlaybackRate_141227(int a1, int a2);
void AilSetSampleVolume_14129D(int a1, int a2);
void AilSetSamplePan_141313(int a1, int a2);
void AilSetSampleLoopCount_141389(int a1, int a2);
int AilSampleStatus_1413FF(int a1); // PORT (vlna 26): vraci stav samplu
void AilInstallDigDriverImage_141884(int a1, int a2, void *a3);
int AilMinimumSampleBufferSize_14197D(_DWORD *a1, int a2, int a3); // PORT (vlna 26): min. velikost bufferu
int AilSampleBufferReady_141A76(_DWORD *a1); // PORT (vlna 26): vraci pripraveny buffer
int AilLoadSampleBuffer_141B5B(int *a1, int a2, int a3, int a4);
int AilSetSampleUserData_1420F9(int a1, int a2, int a3);
void AilInstallMdiIni_14234D();
void AilStartSequence_1427CA(_DWORD *a1);
void AilStopSequence_142837(_DWORD *a1);
void AilResumeSequence_1428A4(_DWORD *a1);
void AilEndSequence_142911(_DWORD *a1);
int AilSetSequenceTempo_14297E(_DWORD *a1, int a2, int a3);
int AilSetSequenceVolume_142A00(_DWORD *a1, int a2, int a3);
void AilSetSequenceLoopCount_142A82(int a1, int a2);
void AilInstallMdiDriverImage_142E8C(int a1, int a2, void *a3);
int AilProtectTimbre_1431E4(int *a1, int a2, int a3);
int AilUnprotectTimbre_143266(int *a1, int a2, int a3);
void AilSequencePosition_1435B3(_DWORD *a1, _DWORD *a2, int *a3);
void AilBranchIndex_1436BB(_DWORD *a1, int a2);
int AilSetSequenceUserData_143BD2(int a1, int a2, int a3);
void AilReleaseChannel_143E9C(_DWORD *a1, int a2);
_DWORD *AilMapSequenceChannel_143F12(_DWORD *a1, int a2, int a3);
void AilSendChannelVoiceMessage_144081(int a1, int a2, int a3, unsigned int a4, int a5);
bool sub_144305();
// int strlen(_DWORD); weak
_DWORD *sub_144348(int a1, int a2);
int16_t sub_14475C();
// int atexit(_DWORD); weak
int64_t sub_1449CC(int64_t a1, int a2, int a3);
int64_t sub_144A06(int64_t a1, int a2, int a3);
void sub_144A46();
void sub_144A48();
// int int386x(_DWORD, _DWORD); weak
void sub_144A91();
void sub_144EAC();
void sub_14529D();
void sub_145719();
void sub_145850();
void sub_14595F();
void sub_145ADA();
void sub_145AF9();
void sub_145B18();
void sub_145B37();
void sub_145B56();
void sub_145B75();
void sub_145B94();
void sub_145BB3();
void sub_145BD2();
void sub_145BF1();
void sub_145C10();
void sub_145C2F();
void sub_145C4E();
void sub_145C6D();
void sub_145C8C();
void sub_145CAB();
void sub_145CCA();
void sub_145CF1();
void sub_145D18();
void sub_145D3F();
void sub_145D66();
void sub_145D85();
void sub_145DA4();
void sub_145DC3();
void sub_145DE2();
void sub_145E01();
void sub_145E20();
void sub_145E3F();
void sub_145E5E();
void sub_145E7D();
void sub_145E9C();
void sub_145EBB();
void sub_145EDA();
void sub_145EF9();
void sub_145F18();
void sub_145F37();
void sub_145F56();
void sub_145F75();
void sub_145F94();
void sub_145FB3();
bool sub_145FD2();
int sub_1460C1();
int sub_1461F0();
int sub_146348();
// _DWORD open(_DWORD, _DWORD);
int sub_14736A();
// int ftell(_DWORD, _DWORD, _DWORD); weak
// int lseek(_DWORD, _DWORD, _DWORD); weak
char sub_14759C(char result, char *a2, unsigned int a3, int a4);
int sub_1475BB(int a1, char *a2, int a3, int a4);
char sub_1475EB(int16_t a1, char *a2, unsigned int a3, int a4);
int sub_14760C(int a1, char *a2, int a3, int a4);
int sub_14765E(int result, char *a2, unsigned int a3, int a4);
int sub_147698(int result, char *a2, int a3, int a4);
char sub_147723(int a1, _BYTE *a2, int a3, int a4);
char sub_147760(int a1, _BYTE *a2, int a3, int a4);
char *sub_1477B4(char *result, int a2, int a3);
int sub_1477CF(int result, int a2, int a3);
// int sub_1477ED(_BYTE *a1, int a2, int a3, int a4);
int64_t sub_147826(int64_t a1, int a2, int a3);
_BYTE *sub_14787E(_BYTE *a1, unsigned int a2, int a3);
_BYTE *sub_1478A6(_BYTE *result, int a2, int a3, int a4);
_BYTE *sub_1478C3(_BYTE *a1, int a2, unsigned int a3);
int sub_1478EF(int result, unsigned int a2, int a3, char *a4);
char *sub_14791B(char *result, unsigned int a2, int a3, char *a4);
unsigned int sub_147935(int a1, int a2, int a3, int a4, int a5, uint16_t a6, int a7, int a8);
int16_t sub_147A12(int a1, int a2, int a3, _BYTE *a4, int a5, int a6, int a7, int a8);
// int sub_147ABC(int *a1, int a2, int *a3, unsigned int a4, uint16_t a5);
// char sub_147B89(char *a1, int a2, _BYTE *a3, int a4);
// uint8_t sub_147C6A(uint8_t *a1, int a2, _BYTE *a3, int a4);
char sub_147D53(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6, int a7);
// int sub_147DB0(_BYTE *a1, int a2, int a3, int a4);
// int sub_147DE7(_BYTE *a1, int a2, int a3, int a4);
// char sub_147E23(char *a1, int a2, _BYTE *a3, int a4, int a5);
char sub_147E61(char *a1, int a2, int a3, int a4, int a5);
int64_t sub_147E9F(int a1, int a2, int a3, int a4, int a5, int a6);
char sub_147F3E(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);
char sub_147F7B(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);
char sub_147FDF(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6);
// int sub_14801C(int *a1, int a2, int a3, int a4, int a5);
void sub_148086(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
void sub_1480C8(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
void sub_14810A(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
void sub_14814C(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8);
int64_t sub_14818E(int64_t a1, int a2);
int sub_1481C2(int a1, int a2);
// int fputc(_DWORD, _DWORD); weak
void sub_14852C(int x, int y, int a2); // wave 20
void sub_1485B3(int x, int y, char *a2); // wave 20
char *sub_148605(char *a1, int a2, int a3);
int sub_14861D(int16_t a1, int16_t a2, char *a3);
int sub_1487E0(int a1, int a2, _BYTE *a3);
int sub_1489F4(int a1, int a2, int *a3);
int sub_148C33(int a1, int a2, int *a3);
int sub_148F57(int16_t a1, int16_t a2, int a3);
// dos_getvect/dos_setvect: realne deklarace v decomp_compat.h, implementace v port_dos.cpp (vlna 09)
char sub_149890(unsigned int a1, int a2);
int sub_149950(int, int, int); // weak
int sub_1499C0(); // weak
void sub_149A20();
int sub_149B10(); // weak
int sub_149B30(); // weak
int sub_149BB0(int); // weak
void sub_149BC0(_DWORD *a1);
int sub_149C40(int); // weak
char sub_149C80(char a1, _DWORD *a2);
void sub_149E40(int a1);
unsigned int sub_149ED0(unsigned int *a1);
void sub_149F20();
char *sub_14A010(unsigned int a1, int a2, char *a3, char *a4, char *a5);
int sub_14A090(int a1, int a2, int a3, int a4, _DWORD *a5);
void sub_14A1C0(void (*a1)(), void (*a2)(), int a3, int a4);
int sub_14A2D0(int a1, int a2, int a3, int a4, int a5, int a6);
int sub_14A580(int a1, void *a2, int a3);
void sub_14A6BC(char a1, unsigned int a2, int a3, int a4);
void sub_14AA40(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
void sub_14AC60(int a1, int a2, int a3, int a4, int a5, int a6);
_WORD *sub_14B1C0(_WORD *a1, int16_t a2, unsigned int a3, int16_t a4, int16_t a5);
void sub_14B200(int a1);
int sub_14B2B0(_DWORD *a1, _DWORD *a2);
int sub_14B3B0(_DWORD *a1);
int sub_14B4D0(int a1, int a2, int a3, int a4, int a5);
char sub_14B5B0(_DWORD *a1);
_DWORD *sub_14B620(_DWORD *result);
void sub_14B8B0(int a1);
int sub_14BA00(int a1, unsigned int a2);
int sub_14BC30(int a1);
_DWORD *sub_14BC40(unsigned int a1, int a2, _DWORD *a3);
char sub_14C490(_DWORD *a1);
char sub_14C4C0(_DWORD *a1, uint8_t a2);
char sub_14C740(int a1);
unsigned int sub_14CAA0(int a1);
unsigned int sub_14CD10(int a1);
unsigned int sub_14CD50(int a1, char *a2, unsigned int a3);
int sub_14D000(_DWORD *a1);
int sub_14D110(int a1, int a2);
// int64_t abs(_DWORD); weak
int sub_14D1C2(int (**a1)(void));
int sub_14D1C9(int a1, int a2);
int sub_14D1D1(int a1, uint8_t *a2, int *a3);
uint8_t *sub_14D418(uint8_t *result, int a2);
int sub_14D50D(int a1);
int sub_14D54C(int a1, int *a2, int a3, _WORD *a4);
void sub_14D5E1(int a1, int *a2, int a3, _BYTE *a4);
int sub_14D704(int result, int *a2, int a3);
_BYTE *sub_14D762(uint8_t *a1, int a2);
// int sub_14D7A5(int a1, int *a2, uint8_t **a3, _BYTE *a4);
void sub_14D89F(int a1, int *a2);
int sub_14DBB6(int a1, int *a2, int a3, int a4);
int sub_14DDA6(int a1);
int sub_14DDCD(int a1);
int sub_14DDF3(uint16_t a1, char *a2, int a3, int (*a4)(_DWORD, _DWORD, _DWORD, _DWORD));
int sub_14DF7A();
int sub_14E02A(int a1, int a2, int a3);
int sub_14E069(int a1, int a2, int a3, int a4, char a5, int16_t a6);
char sub_14E1F2(int a1, int a2, int a3);
char sub_14E30F(uint16_t *a1);
int sub_14E46B(int a1, int a2, int a3);
int sub_14E579(int a1, int a2, int a3);
unsigned int sub_14E6C8(int a1, int a2, int a3);
uint8_t *sub_14E7F3(int16_t a1);
int sub_14E853(uint16_t a1, int a2, int a3);
char sub_14E8B0(int a1, int a2, int a3, int a4);
int sub_14E961();
int sub_14E9AE(int a1);
int sub_14EA0E(int a1);
int sub_14EA6E(int a1, uint16_t a2, int a3, uint16_t a4);
int sub_14EAB2();
int sub_14EAF4(int a1, int a2, int a3);
bool sub_14ED47(int a1, int a2, int a3);
void sub_14EDD9(int a1, int a2, int a3);
int sub_14EE75(int a1, int a2, int a3);
int sub_14F19F(int *a1, char *a2, int a3);
int sub_14F297(int *a1, char *a2, int a3);
int sub_14F2F3(_DWORD *a1, int a2, int a3);
int sub_14F435(int a1);
int sub_14F4CE();
int sub_14F591(int a1, int a2, int a3);
int sub_14F887(int a1);
uint8_t *sub_14F93A(uint16_t a1, int a2, int a3, int a4, int a5, int a6, int16_t a7);
int sub_14FB47(int a1, int a2, int a3, int a4);
int sub_14FCB0(int16_t a1);
int sub_14FD3B(int a1);
int sub_14FDC5(_DWORD *a1, _DWORD *a2, _WORD *a3);
int sub_14FEE6(int a1);
int sub_15001F(int a1);
int sub_151D1F();
int sub_151D54(char *a1, int a2);
int sub_151DA8(int a1, int a2, int a3);
int sub_151EC8(int a1, uint8_t a2);
int sub_151EDC(int a1, uint8_t a2);
int sub_151EF0(int a1, uint8_t a2);
int sub_151F04(int a1, uint8_t a2);
int sub_151F18(int a1, int a2);
int sub_151F28(int a1, int a2);
int sub_151F38(int a1, int a2);
int sub_151F48(int a1, int a2);
int sub_151F58(int a1, int a2);
int sub_151F68(int a1, int a2);
int sub_151F78(int a1, int a2);
int sub_151FB8(int a1);
int sub_151FD4(int a1, unsigned int a2);
int sub_151FF8(int a1, char *a2);
int sub_152088(int a1);
int sub_1520A4(int a1, char *a2);
int sub_15215C(int a1, char *a2);
int sub_152214(int a1);
int sub_152230(int a1, char *a2, int a3);
int sub_1522D8(int a1, unsigned int a2);
int sub_1522F8(int a1, unsigned int a2);
int sub_152318(int a1, unsigned int a2);
int sub_152338(int a1, unsigned int a2);
int sub_152358(int a1, unsigned int a2);
int sub_152378(int a1, unsigned int a2);
int sub_152398(int a1, unsigned int a2);
int sub_1523B8(int a1, unsigned int a2);
int sub_1523D8(int a1, char *a2);
int sub_1523EC(int result);
int sub_1523F4(int result);
int sub_1523FC(int a1, char *a2);
int sub_1524D0(int a1, char *a2, int a3);
int sub_1524FC(int a1, int a2);
int sub_152690(int a1, int a2, int a3, int a4);
int sub_152754(int a1, uint8_t a2);
int sub_152768(int a1, uint8_t a2);
int sub_15277C(int a1, uint8_t a2);
int sub_152790(int a1, uint8_t a2);
int sub_1527B0(int a1, int a2, int a3, int a4);
int sub_1527F4(int a1);
int sub_152840(int result, int a2);
int sub_152850(int a1, int a2, int a3, int a4);
int sub_152894(int a1);
int sub_152934(int *a1);
int sub_1529B8(int a1, int a2);
int sub_152A5C(int *a1, int a2, unsigned int a3);
int sub_152BCC(int a1, int a2, int a3, int a4);
int sub_152C3C(int a1, int a2, int a3, int a4);
int sub_152CAC(int a1, int a2, int a3, int a4, unsigned int a5, int a6);
int sub_152EC0(int a1);
int sub_152F00(int *a1, int a2, int a3, int a4);
int sub_152FCC(int *a1, int a2, unsigned int a3);
int sub_153118(int a1);
bool sub_1531B8(int *a1, int a2, int a3, int a4);
bool sub_15325C(int *a1, int a2, int a3, int a4);
int sub_153300(int *a1, int a2, int a3, int a4);
int sub_153348(int *a1, int a2, int a3, int a4);
int sub_153388(int *a1, int a2, int a3, int a4);
int sub_153420(int *a1, int a2, int a3, int a4);
int sub_1534B8(int *a1, int a2, int a3, int a4);
int sub_153598(int *a1, int a2, int a3, int a4);
int sub_153610(int *a1, int a2, int a3, int a4);
int sub_1536B8(int *a1, int a2, uint8_t a3, int a4, unsigned int a5);
int sub_153800(int a1, int a2, int a3, int a4, unsigned int a5, int a6);
int sub_15396C(int *a1, int a2, uint8_t a3, int a4, unsigned int a5);
int *sub_153BD8(unsigned int a1, int a2, uint8_t a3, int a4, unsigned int a5);
int sub_153D54(unsigned int a1, int *a2, int *a3);
int sub_153DF4(int result);
// _DWORD fprintf(_DWORD, _DWORD, ...); weak
char *sub_153E1B();
// int segread(_DWORD, _DWORD, _DWORD); weak
int sub_153FD7(int a1, int a2, char a3, int a4, int a5);
unsigned int sub_1540A6(int a1);
int sub_1540EC(unsigned int a1, int a2);
int sub_154124(int a1, _DWORD *a2, _DWORD *a3, _DWORD *a4);
int sub_1541D2(int a1, int a2, uint16_t a3);
bool sub_15421D(unsigned int a1, unsigned int a2);
bool sub_1542DF(unsigned int a1, unsigned int a2);
bool sub_1543A1(unsigned int a1, int a2);
bool sub_1543D5(unsigned int a1, int a2);
int sub_154409(int a1, char a2);
int sub_154A9A(int a1);
int sub_154B18(int a1, int a2);
void sub_154D80();
void sub_154D8D();
// int sub_154D9A(int32_t a1, int a2, int a3, int a4, int a5, int32_t a6, int32_t a7);
char sub_154EC0(int a1);
char sub_154EF0(unsigned int a1);
void sub_154F23();
void sub_154F88(int a1, uint16_t a2);
int sub_155076();
int sub_1550B1(int a1, int16_t a2, int a3, int a4);
int sub_1550DD();
void sub_155149();
int sub_155159(int a1, int a2, int16_t a3);
int sub_15536F(int a1);
unsigned int sub_1553B4();
void sub_1553B8(unsigned int a1);
int sub_15541F(int a1, int16_t a2, _WORD *a3, _WORD *a4);
uint8_t sub_1554F9(int a1);
int sub_155536();
unsigned int sub_155542(int a1);
int32_t sub_155589(int a1, int32_t a2);
void sub_1555B1(int a1);
void sub_1555D8();
void sub_1555FC(int a1);
void sub_15562C();
void sub_155650(int a1);
void sub_155680();
void sub_1556A4(int a1, int a2);
void sub_1556D4(int a1, unsigned int a2);
void sub_155704(int a1, unsigned int a2);
int sub_155746();
bool sub_155752();
// int getenv(_DWORD); weak
bool sub_1557D8();
void sub_155861(int a1);
int sub_1558B0(int a1, int a2, _DWORD *a3);
int sub_155951(void *a1, int a2);
int sub_155C19(int a1, int a2);
int *sub_155C32(int a1, int a2);
int sub_155E62(unsigned int a1);
void *sub_155F05(int a1);
void sub_155F76(int a1, uint16_t a2);
int sub_15607C();
bool sub_1560A9();
// int isatty(_DWORD, _DWORD); weak
// int setbuf(_DWORD, _DWORD); weak
// int asctime(int, struct tm *timeptr); idb
bool sub_1562C0();
int sub_156380(int a1);
int *sub_156400(int a1);
void sub_156680(int a1);
// int sub_156870(int a1, int a2);
int sub_156CF0(int *a1, void *a2);
int sub_156DF0(int *a1);
int *sub_156EA0(int a1, void *a2);
int sub_1574B0(int a1, void *a2);
void sub_157530(int a1, int a2, void *a3);
void InstallDigDriverFromIni_157570();
void sub_1575D0(unsigned int *a1);
int sub_1575E0(int a1);
int *sub_157610(int a1);
int sub_157680(int a1);
int *sub_157690(int *a1);
int sub_157740(int a1);
_DWORD *sub_157750(_DWORD *a1, int a2, int a3);
int *sub_157780(int a1, int a2, int a3);
int sub_1577B0(int a1);
int sub_1577C0(int a1, int a2);
int sub_1577D0(int a1);
int *sub_1577E0(int a1, int a2);
int sub_157800(int a1);
int *sub_157810(int a1, int a2);
int sub_157830(int a1);
int sub_157850(int a1, int a2);
int sub_157870(int a1);
int sub_157890(int a1, int a2);
void sub_1578A0(_DWORD *a1);
int sub_157920(int a1);
int sub_157940(int a1);
int sub_157960(int a1);
int sub_1579B0(int a1, int a2);
int sub_1579D0(int a1, int a2);
int sub_1579F0(int a1, int a2);
int sub_157A10(int a1, int a2, int a3);
int sub_157A30(int a1, int a2);
// int sub_157A60(int a1, _DWORD *a2, int a3, int a4);
int sub_157B00(int *a1, int a2, int a3, int a4);
char sub_157B90(_DWORD *a1);
bool sub_157BF0();
bool sub_157CA8();
int sub_157CD4(_DWORD *a1);
void sub_157CDE(int a1);
void sub_157D3C(_DWORD *a1, int a2);
void sub_157FA9(_DWORD *a1);
_DWORD *sub_157FB9(int a1, _DWORD *a2);
void sub_1580A3(int a1, int a2, int a3);
int sub_1581CE(_DWORD *a1, int a2, int a3);
int sub_1582A6(int a1, int a2);
bool sub_1582C2();
bool sub_1582F0();
int sub_158450(int a1);
int sub_1584A0(int a1, char a2, char a3, char a4);
int sub_1585C0(int a1, int a2, unsigned int a3);
int sub_158680(_DWORD *a1);
int sub_1586F0(int a1, int a2);
int sub_158810(int a1, char a2, unsigned int a3);
unsigned int sub_158990(int a1, char a2, unsigned int a3, uint8_t a4);
void sub_158B50(int a1, char a2, unsigned int a3, int a4, int a5);
void sub_158FA0(_DWORD *a1);
int sub_159070(int *a1, int a2);
void sub_159120(int a1, int a2);
_DWORD *sub_159330(_DWORD *a1);
void sub_159400(int a1);
int sub_159440(int *a1);
int sub_159B70(int *a1, void *a2);
int sub_159C40(_DWORD *a1);
int *sub_159CA0(int a1, void *a2);
int sub_15A340(int a1, void *a2);
void sub_15A3C0(int a1, int a2, void *a3);
void InstallMdiDriverFromIni_15A400();
void sub_15A460(unsigned int *a1);
int sub_15A470(char *a1);
_DWORD *sub_15A4F0(int a1);
void sub_15A570(_DWORD *a1);
int sub_15A590(int **a1, int a2, int a3);
int sub_15A940(_DWORD *a1);
void sub_15A980(_DWORD *a1);
void sub_15AA50(_DWORD *a1);
void sub_15AAE0(_DWORD *a1);
int sub_15AB10(int a1, int a2);
int sub_15AB20(_DWORD *a1, int a2, int a3);
int sub_15AB90(_DWORD *a1, int a2, int a3);
int sub_15AC10(int a1);
int sub_15AC20(int a1);
int sub_15AC40(int a1);
int sub_15AC50(int a1);
int sub_15AC60(int *a1, int16_t a2, int16_t a3);
int sub_15ACA0(int *a1, int a2, int a3);
int sub_15ADA0(int *a1, int16_t a2, int16_t a3);
int sub_15ADE0(int *a1, int16_t a2, int16_t a3);
int sub_15AE20(int a1);
int sub_15AE50(int a1, char a2, unsigned int a3);
int sub_15AE80(int a1, int a2);
void sub_15AEC0(_DWORD *a1, _DWORD *a2, int *a3);
void sub_15AF30(_DWORD *a1, int a2);
int sub_15AFC0(int a1, int a2);
int sub_15AFE0(int a1, int a2);
int sub_15B000(int a1, int a2);
int sub_15B020(int a1, int a2);
int sub_15B040(int a1, int a2);
int sub_15B060(int a1, int a2, int a3);
int sub_15B080(int a1, int a2);
int sub_15B0A0(int a1, int a2);
int sub_15B0B0(_DWORD *a1);
_DWORD *sub_15B250(_DWORD *a1, int a2);
_DWORD *sub_15B380(_DWORD *a1, int a2, int a3);
int sub_15B3C0(int a1, int a2);
void sub_15B3E0(int a1, int a2, int a3, unsigned int a4, int a5);
int sub_15B490(_DWORD *a1, int a2);
bool sub_15B520();
bool sub_15B814();
_DWORD *sub_15B840(int a1, char a2, unsigned int a3, uint8_t a4);
_DWORD *sub_15B9F5(_DWORD *result, int a2, int a3);
void sub_15BA1E(int a1, int a2);
void sub_15BA8A(int a1, int a2);
bool sub_15BB94(int a1, int a2, int a3);
int sub_15BBB9(int a1, int a2, char a3, unsigned int a4, int a5);
int *sub_15BFAD(int a1, int a2, int a3, int a4);
void sub_15C125(int *a1);
bool sub_15C179();
int sub_15C24E(int a1, int a2);
// void _no_support_loaded(void); idb
char sub_15C730();
int nullsub_21(); // weak
int sub_15C7F0(); // weak
// int sub_15C850(char a1, int a2, int16_t a3, char a4);
// int sub_15C8A9(uint16_t a1, int a2, int a3, int16_t a4, unsigned int a5, _DWORD *a6);
int64_t sub_15C971();
// int _FDFS(_DWORD, _DWORD, _DWORD); weak
int sub_15CA26(int result, int a2, int a3, int *a4);
int sub_15CB10(int result, int a2, int a3, _DWORD *a4);
int sub_15CBEE(int a1, uint16_t *a2);
int sub_15CD2E(int result);
int sub_15CD9C(int a1, uint16_t *a2);
int sub_15CF06(int a1);
void sub_15D2E5();
int sub_15D399();
int sub_15D3E7(int a1, int a2);
int sub_15D4E1(int a1, int a2, _WORD *a3);
int sub_15D5B2(int a1, int a2);
int sub_15D5F1(int a1, int a2, _WORD *a3);
void sub_15D68B();
int sub_15D6C6(uint8_t ***a1);
int sub_15D741(uint8_t ***a1, uint16_t *a2);
int sub_15D8AB(int a1);
_DWORD *sub_15D920(_DWORD *result, int a2);
int sub_15D98E(_DWORD *a1, uint16_t *a2);
int sub_15DBCA();
int16_t sub_15DCBA(int16_t result);
void sub_15DCEE();
void sub_15DD1A();
void sub_15DD55();
bool sub_15DDE1();
int sub_15DE09();
// void _assert(_DWORD, _DWORD, _DWORD, _DWORD); weak
int sub_15E0F0(unsigned int a1, int a2);
int sub_15E108(unsigned int a1, int a2);
int sub_15E124(int a1);
int j__nfree(_DWORD); // weak
int sub_15E154(unsigned int a1, int a2);
int sub_15E184(unsigned int a1, int a2);
int sub_15E1A0(int a1, int a2, int a3, int a4);
int sub_15E1D4(int a1, int a2, int a3, int a4);
int sub_15E200(int a1, char *a2, int a3);
int sub_15E270(int a1, int a2, int a3, int a4);
int sub_15E2F0(int a1, int a2);
int (*sub_15E324(int (*result)()))();
int sub_15E330();
int (*sub_15E340(int (*result)()))();
int sub_15E350(unsigned int a1, int16_t a2, uint8_t a3, int a4);
void sub_15E37C(unsigned int a1, int16_t a2, uint8_t *a3, int a4);
int sub_15E3A8(int result, int a2, int a3, int a4, unsigned int a5, int16_t a6, int a7);
int sub_15E3D8();
int sub_15E3E4();
int sub_15E3F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
// int sub_15E650(int a1, int a2);
int sub_15E68C();
int sub_15E7C8(int a1, int a2, int a3, int a4);
int sub_15E814(int a1);
// int sub_15E918(int a1, int a2);
int16_t sub_15E990(int a1, int a2, int a3, int a4);
// int sub_15EA74(int a1, int a2);
int sub_15EB04(int a1, uint16_t a2);
int16_t sub_15EB44();
int sub_15EBF0(int a1, int a2, int a3, int a4, int a5, uint16_t a6);
// int sub_15EC70(int a1, int a2);
int sub_15ECC8(char a1);
int sub_15ED18(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
int sub_15EDB4(int a1, int a2, int a3, int a4, int a5, uint16_t a6, int a7);
int sub_15EE80(int a1);
int sub_15EE8C(int a1, int a2, int a3, int a4, int a5);
int sub_15EE9C(int a1, void (*a2)(_DWORD));
int sub_15EEC4(int a1);
int sub_15EF04();
int sub_15EF24(int a1);
int sub_15F014(int a1);
int *sub_15F048();
int sub_15F090();
int sub_15F1E0();
int sub_15F248();
int sub_15F300();
int sub_15F32C();
int sub_15F360(int a1, int a2, int (*a3)(_BYTE *, _DWORD));
int sub_15F448(int a1, int (*a2)(_BYTE *));
int sub_15F4D4(int a1, int a2, int (*a3)(_BYTE *, _DWORD));
int sub_15F568(int a1, int (*a2)(_BYTE *));
int sub_15F614(int a1, int (*a2)(_BYTE *));
int sub_15F6A0(int a1, int a2, int (*a3)(_BYTE *));
int sub_15F6F4(int a1, int (*a2)(_BYTE *));
int sub_15F738(int a1, void (*a2)(_BYTE *, _DWORD), int a3, int a4);
int sub_15F884(int *a1, int (*a2)(_BYTE *), int a3, int a4);
// int read(_DWORD, _DWORD, _DWORD); weak
// int close(_DWORD); weak
// int filelength(_DWORD); weak
// int strnicmp(_DWORD, _DWORD, _DWORD); weak
// int sub_1606F8(int a1, _BYTE *a2, int *a3);
// int sub_160709(int a1, _BYTE *a2, int *a3);
// int sub_160715(int a1, _WORD *a2, int *a3);
// int sub_160734(int a1, _WORD *a2, int *a3);
// char sub_160748(int a1, _WORD *a2, int *a3);
// char sub_160767(int a1, _WORD *a2, int *a3);
// int sub_16077B(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_160798(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_1607AA(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_1607C7(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_1607D9(int a1, _WORD *a2, int *a3);
// int sub_1607ED(int a1, _WORD *a2, int *a3);
// int16_t sub_1607FC(int a1, _WORD *a2, int *a3);
// int16_t sub_160812(int a1, _WORD *a2, int *a3);
// int sub_160823(int a1, _WORD *a2, int *a3);
// int sub_160844(int a1, _WORD *a2, int *a3);
// int sub_16085A(int a1, _WORD *a2, int *a3);
// int sub_16087B(int a1, _WORD *a2, int *a3);
// int sub_160891(int a1, _WORD *a2, int *a3);
// int sub_1608B6(int a1, _WORD *a2, int *a3);
// int sub_1608D0(int a1, _WORD *a2, int *a3);
// int sub_1608F5(int a1, _WORD *a2, int *a3);
// int sub_16090F(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_160932(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_16094A(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_16096D(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_160985(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_1609AC(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_1609C8(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_1609EF(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_160A0B(int a1, _BYTE *a2, int *a3);
// int sub_160A38(int a1, _BYTE *a2, int *a3);
// int sub_160A60(int a1, _WORD *a2, int *a3);
// int sub_160AB9(int a1, _WORD *a2, int *a3);
// char sub_160B07(int a1, _WORD *a2, int *a3);
// char sub_160B60(int a1, _WORD *a2, int *a3);
// int sub_160BAE(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_160C05(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_160C51(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_160CA8(int a1, _BYTE *a2, _BYTE *a3, int *a4);
// int sub_160CF4(int a1, _WORD *a2, int *a3);
// int sub_160D24(int a1, _WORD *a2, int *a3);
// int16_t sub_160D4F(int a1, _WORD *a2, int *a3);
// int16_t sub_160D81(int a1, _WORD *a2, int *a3);
// int sub_160DAE(int a1, _WORD *a2, int *a3);
// int sub_160E09(int a1, _WORD *a2, int *a3);
// int sub_160E59(int a1, _WORD *a2, int *a3);
// int sub_160EB4(int a1, _WORD *a2, int *a3);
// int sub_160F04(int a1, _WORD *a2, int *a3);
// int16_t sub_160F63(int a1, _WORD *a2, int *a3);
// int sub_160FB7(int a1, _WORD *a2, int *a3);
// int16_t sub_161016(int a1, _WORD *a2, int *a3);
// int sub_16106A(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_1610C7(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_161119(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_161176(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_1611C8(int a1, _WORD *a2, _WORD *a3, int *a4);
// int16_t sub_161229(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_16127F(int a1, _WORD *a2, _WORD *a3, int *a4);
// int16_t sub_1612E0(int a1, _WORD *a2, _WORD *a3, int *a4);
// int sub_161336(int result, _DWORD *a2, _BYTE *a3);
// int sub_161357(int result, _DWORD *a2, _BYTE *a3);
// int sub_16137B(int result, _DWORD *a2, _BYTE *a3);
// int sub_1613A7(int result, int16_t a2, _DWORD *a3, _BYTE *a4);
// int sub_1613D9(int result, _DWORD *a2, unsigned int a3);
// int sub_161405(int result, int16_t a2, _DWORD *a3, _BYTE *a4);
// int16_t sub_161437(_DWORD *a1, _WORD *a2);
// int16_t sub_16145B(_DWORD *a1, _WORD *a2);
// int16_t sub_161482(_DWORD *a1, _WORD *a2);
// int16_t sub_1614B0(_DWORD *a1, _WORD *a2);
// int16_t sub_1614E4(_DWORD *a1, unsigned int a2);
// int16_t sub_161512(_DWORD *a1, _WORD *a2);
// int16_t sub_161546(int16_t result, _DWORD *a2, _BYTE *a3);
// int16_t sub_161562(int16_t result, _DWORD *a2, _BYTE *a3);
// int16_t sub_161581(int16_t result, _DWORD *a2, _BYTE *a3);
// int16_t sub_1615A2(int16_t result, int16_t a2, _DWORD *a3, _BYTE *a4);
// int16_t sub_1615C9(int16_t result, _DWORD *a2, unsigned int a3);
// int16_t sub_1615EA(int16_t result, int16_t a2, _DWORD *a3, _BYTE *a4);
// int16_t sub_161611(_DWORD *a1, int16_t *a2);
// int16_t sub_161630(_DWORD *a1, int16_t *a2);
// int16_t sub_161652(_DWORD *a1, int16_t *a2);
// int16_t sub_161675(_DWORD *a1, int16_t *a2);
// int16_t sub_16169E(_DWORD *a1, unsigned int a2);
// int16_t sub_1616C1(_DWORD *a1, int16_t *a2);
// int sub_1616EA(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
// int sub_161716(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
// int sub_161745(int result, unsigned int a2, _DWORD *a3, _BYTE *a4);
// int sub_16177F(int result, unsigned int a2, int16_t a3, _DWORD *a4, _BYTE *a5);
// int sub_1617BF(int result, unsigned int a2, _DWORD *a3, unsigned int a4);
// int sub_1617F9(int result, unsigned int a2, int16_t a3, _DWORD *a4, _BYTE *a5);
// int16_t sub_161839(unsigned int a1, _DWORD *a2, _WORD *a3);
// int16_t sub_16186B(unsigned int a1, _DWORD *a2, _WORD *a3);
// int16_t sub_1618A0(unsigned int a1, _DWORD *a2, _WORD *a3);
// int16_t sub_1618DC(unsigned int a1, _DWORD *a2, _WORD *a3);
// int16_t sub_16191E(unsigned int a1, _DWORD *a2, unsigned int a3);
// int16_t sub_16195A(unsigned int a1, _DWORD *a2, _WORD *a3);
// int16_t sub_16199C(int16_t result, unsigned int a2, _DWORD *a3, _BYTE *a4);
// int16_t sub_1619C3(int16_t result, unsigned int a2, _DWORD *a3, _BYTE *a4);
// int16_t sub_1619ED(int16_t result, unsigned int a2, _DWORD *a3, _BYTE *a4);
// int16_t sub_161A1C(int16_t result, unsigned int a2, int16_t a3, _DWORD *a4, _BYTE *a5);
// int16_t sub_161A51(int16_t result, unsigned int a2, _DWORD *a3, unsigned int a4);
// int16_t sub_161A80(int16_t result, unsigned int a2, int16_t a3, _DWORD *a4, _BYTE *a5);
// int16_t sub_161AB5(unsigned int a1, _DWORD *a2, int16_t *a3);
// int16_t sub_161AE2(unsigned int a1, _DWORD *a2, int16_t *a3);
// int16_t sub_161B12(unsigned int a1, _DWORD *a2, int16_t *a3);
// int16_t sub_161B43(unsigned int a1, _DWORD *a2, int16_t *a3);
// int16_t sub_161B7A(unsigned int a1, _DWORD *a2, unsigned int a3);
// int16_t sub_161BAB(unsigned int a1, _DWORD *a2, int16_t *a3);
// char sub_161BE2(int a1, int a2, _DWORD *a3, _BYTE *a4);
// char sub_161BFE(int a1, int a2, _DWORD *a3, _BYTE *a4);
// char sub_161C24(int a1, int a2, _DWORD *a3, _BYTE *a4);
// char sub_161C45(int a1, int a2, int a3, _DWORD *a4, _BYTE *a5);
// char sub_161C70(int a1, int a2, _DWORD *a3, unsigned int a4);
// char sub_161C91(int a1, int a2, int a3, _DWORD *a4, _BYTE *a5);
// char sub_161CBC(int a1, int a2, _DWORD *a3, unsigned int a4);
// char sub_161CDB(int a1, int a2, _DWORD *a3, unsigned int a4);
// char sub_161D04(int a1, int a2, _DWORD *a3, unsigned int a4);
// char sub_161D26(int a1, int a2, int a3, _DWORD *a4, unsigned int a5);
// char sub_161D52(int a1, int a2, _DWORD *a3, unsigned int a4);
// char sub_161D74(int a1, int a2, int a3, _DWORD *a4, unsigned int a5);
// char sub_161DA0(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);
// char sub_161DC7(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);
// char sub_161DF8(int a1, int a2, unsigned int a3, _DWORD *a4, _BYTE *a5);
// char sub_161E27(int a1, int a2, unsigned int a3, int a4, _DWORD *a5, _BYTE *a6);
// char sub_161E60(int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
// char sub_161E8F(int a1, int a2, unsigned int a3, int a4, _DWORD *a5, _BYTE *a6);
// char sub_161EC8(int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
// char sub_161EF5(int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
// char sub_161F2C(int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
// char sub_161F5C(int a1, int a2, unsigned int a3, int a4, _DWORD *a5, unsigned int a6);
// char sub_161F96(int a1, int a2, unsigned int a3, _DWORD *a4, unsigned int a5);
// char sub_161FC6(int a1, int a2, unsigned int a3, int a4, _DWORD *a5, unsigned int a6);
int sub_162000(int a1);
int sub_162201(_DWORD *a1, int a2);
int sub_162293(int a1);
bool sub_1622BF();
int sub_1622EE(int a1);
int sub_162359(int a1);
int sub_1623C4(int a1);
int sub_16242D(int a1);
int sub_162459(int result, int a2);
int sub_162559(int a1, int a2, char a3);
bool sub_16267C(int a1);
uint8_t ***sub_162B06(uint8_t ***result, int a2);
int sub_162CA3(uint8_t ***a1, int a2, char a3);
bool sub_162E63(_DWORD *a1, int a2);
// int calloc(_DWORD); weak
void FatalError_163233(int a1, char a2);
int sub_1632B0(int a1, int a2);
int sub_1632E8(int a1, int a2, int a3, int a4);
bool sub_1633C4(int a1, int a2, int a3, int a4);
bool sub_163400(int a1, int a2, int a3, int a4);
int sub_163484();
int sub_1634AC(int a1, int a2);
bool sub_16356C(int a1, int a2);
int sub_163608(int a1, int a2);
int sub_1636A0(int a1, int a2);
int sub_16371C(int a1, int a2, int a3, int a4, unsigned int a5);
int sub_163800(int a1, int a2);
// bool sub_163B3C(char a1);
void sub_163B59(int a1, int16_t a2);
void sub_163B9E();
void sub_163BFB();
void sub_163C58();
void sub_163C6D(); // weak
void sub_163C7A();
// void sub_163D80(int16_t a1, double *a2, double a3);
// void sub_163E0D(int16_t a1, int a2, double *a3, int16_t a4, double a5);
// double sub_163E5F(char a1, int a2, int16_t a3, double a4);
// int64_t sub_163E85(int a1, int16_t a2, int _ESI);
// double sub_163EAA(char a1, double *a2, double result);
// int _Phar_hook_init(void); weak
// int _Phar_hook_fini(void); weak
// int _DOS4G_hook_init(void); weak
// int _DOS4G_hook_fini(void); weak
// int _Ergo_hook_init(void); weak
// int _Ergo_hook_fini(void); weak
// int _Intel_hook_init(void); weak
// int _Intel_hook_fini(void); weak
// void sub_164200(unsigned int a1, unsigned int *a2, unsigned int *a3);
// char sub_1642A0(int a1, _DWORD *a2, unsigned int a3, int *a4, unsigned int *a5);
// int sub_164590(int a1, int a2);
// int sub_164600(int result, _DWORD *a2, unsigned int a3, int a4, unsigned int *a5);
int sub_164690();
unsigned int sub_1646A0(int a1, int a2, int a3, int a4, int a5, int a6);
// int sub_164920(int a1);
// unsigned int sub_1649E0(unsigned int a1, int a2, int a3);
// unsigned int sub_164A10(unsigned int a1, int a2);
// int sub_164A40(int a1, unsigned int a2, _DWORD *a3, unsigned int *a4);
int sub_164DA0(); // weak
int sub_1655B0(); // weak
int16_t sub_165760(int a1, int a2);
int sub_16576C(int a1, int a2);
int sub_165778(int a1, int a2);
char sub_165784(int a1, int a2);
int sub_165790(int a1, int a2);
int sub_1657A0(int a1, int a2);
int16_t sub_1657B0(int a1, int a2);
int16_t sub_1657C0(int a1, int a2);
int16_t sub_1657D0(int a1, char a2);
char sub_1657DC(int a1, int a2);
int sub_1657E8(int a1, int a2);
// char sub_1657F4(char a1);
int sub_165800(int a1, int a2);
int sub_165810(int a1, int a2);
int sub_165820(int a1, int a2);
int16_t sub_165830(int a1, int a2);
char sub_165840(int a1, char a2);
int sub_16584C(int a1, int a2);
int sub_165858(int a1, int a2);
int16_t sub_165868(int a1, int a2);
int sub_165874(int a1, int a2);
int sub_165884(int a1, int a2);
int16_t sub_165894(int a1, int a2);
int sub_1658A4(int a1, int a2);
int16_t sub_1658B4(int a1, char a2);
// char sub_1658C0(char a1);
int sub_1658CC(int a1, int a2);
// char sub_1658D8(char a1);
int sub_1658E4(int a1, int a2);
int sub_1658F4(int a1, int a2);
int sub_165904(int a1, int a2);
int16_t sub_165914(int a1, int a2);
int16_t sub_165924(int a1, int a2);
int sub_165930(int a1, int a2);
int sub_165940(int a1, int a2);
// char sub_16594C(char a1);
int sub_165958(int a1, int a2);
int sub_165968(int a1, int a2);
int16_t sub_165978(int a1, int a2);
int sub_165988(int a1, int a2);
int16_t sub_165998(int a1, char a2);
// char sub_1659A4(char a1);
int sub_1659B0(int a1, int a2);
// char sub_1659BC(char a1);
int sub_1659C8(int a1, int a2);
int sub_1659D8(int a1, int a2);
int sub_1659E8(int a1, int a2);
int16_t sub_1659F8(int a1, int a2);
int16_t sub_165A08(int a1, int a2);
int sub_165A14(int a1, int a2);
int sub_165A20(int a1, int a2);
int sub_165A2C(int a1, int a2);
char sub_165A38(int a1, char a2);
int sub_165A48(int a1, int a2);
int16_t sub_165A58(int a1, int16_t a2);
int16_t sub_165A68(int a1, int a2);
int16_t sub_165A78(int a1, char a2);
// char sub_165A84(char a1);
int sub_165A90(int a1, int a2);
// char sub_165A9C(char a1);
int sub_165AA8(int a1, int a2);
int sub_165AB8(int a1, int a2);
int sub_165AC8(int a1, int a2);
// int16_t sub_165AD8(char a1);
int16_t sub_165AE8(int a1, int a2);
int sub_165AF8(int a1, int a2);
int sub_165B08(int a1, int a2);
// char sub_165B18(char a1);
int sub_165B28(int a1, int a2);
int sub_165B34(int a1, int a2);
int16_t sub_165B40(int a1, int16_t a2);
int16_t sub_165B50(int a1, int a2);
int16_t sub_165B5C(int a1, char a2);
char sub_165B68(int a1, int a2);
int sub_165B74(int a1, int a2);
char sub_165B80(int a1, int a2);
int sub_165B8C(int a1, int a2);
int sub_165B9C(int a1, int a2);
int sub_165BAC(int a1, int a2);
int16_t sub_165BBC(int a1, int a2);
int16_t sub_165BCC(int a1, int a2);
int sub_165BDC(int a1, int a2);
int sub_165BEC(int a1, int a2);
int sub_165BFC(int a1, int a2);
char sub_165C0C(int a1, char a2);
int sub_165C18(int a1, int a2);
int16_t sub_165C20(int a1, int16_t a2);
int16_t sub_165C2C(int a1, int a2);
int16_t sub_165C38(int a1, char a2);
int16_t sub_165C44(int a1, int16_t a2);
int sub_165C50(int a1, int a2);
// char sub_165C58(char a1);
int sub_165C64(int a1, int a2);
int sub_165C74(int a1, int a2);
int sub_165C84(int a1, int a2);
int16_t sub_165C94(int a1, int a2);
int16_t sub_165CA4(int a1, int a2);
int sub_165CB4(int a1, int a2);
int sub_165CC4(int a1, int a2);
int sub_165CD4(int a1, int a2);
char sub_165CE4(int a1, char a2);
int sub_165CF4(int a1, int a2);
int16_t sub_165D00(int a1, int16_t a2);
int16_t sub_165D0C(int a1, int a2);
int16_t sub_165D1C(int a1, char a2);
int16_t sub_165D2C(int a1, int a2);
int sub_165D38(int a1, int a2);
// char sub_165D44(char a1);
int sub_165D54(int a1, int a2);
int sub_165D64(int a1, int a2);
int sub_165D74(int a1, int a2);
int16_t sub_165D84(int a1, int a2);
int16_t sub_165D94(int a1, int a2);
int sub_165DA4(int a1, int a2);
int sub_165DB4(int a1, int a2);
int sub_165DC4(int a1, int a2);
char sub_165DD4(int a1, int a2);
int sub_165DE0(int a1, int a2);
int16_t sub_165DEC(int a1, int16_t a2);
int sub_165DFC(int a1, int a2);
int16_t sub_165E08(int a1, int a2);
int16_t sub_165E14(int a1, int a2);
int sub_165E20(int a1, int a2);
// char sub_165E2C(char a1);
char sub_165E38(int a1, char a2);
int sub_165E48(int a1, int a2);
int sub_165E58(int a1, int a2);
int16_t sub_165E68(int a1, int a2);
int16_t sub_165E78(int a1, int a2);
int sub_165E84(int a1, int a2);
int sub_165E90(int a1, int a2);
// char sub_165E9C(char a1);
int sub_165EA8(int a1, int a2);
int sub_165EB4(int a1, int a2);
int16_t sub_165EC0(int a1, int16_t a2);
int16_t sub_165ED0(int a1, int a2);
int16_t sub_165EDC(int a1, char a2);
int16_t sub_165EE4(int a1, int16_t a2);
int sub_165EF0(int a1, int a2);
// char sub_165EF8(char a1);
int sub_165F00(int a1, int a2);
int sub_165F0C(int a1, int a2);
int sub_165F18(int a1, int a2);
int16_t sub_165F24(int a1, int a2);
int16_t sub_165F30(int a1, int a2);
int sub_165F3C(int a1, int a2);
int sub_165F4C(int a1, int a2);
int sub_165F58(int a1, int a2);
char sub_165F64(int a1, char a2);
int sub_165F74(int a1, int a2);
int16_t sub_165F80(int a1, int16_t a2);
int16_t sub_165F8C(int a1, int a2);
int16_t sub_165F9C(int a1, char a2);
// char sub_165FA8(char a1);
int sub_165FB4(int a1, int a2);
// char sub_165FC0(char a1);
int sub_165FCC(int a1, int a2);
int sub_165FD8(int a1, int a2);
int sub_165FE8(int a1, int a2);
int16_t sub_165FF4(int a1, int a2);
char sub_166000(int a1, char a2);
int sub_16600C(int a1, int a2);
int sub_166018(int a1, int a2);
// char sub_166024(char a1);
char sub_166030(int a1, char a2);
int sub_16603C(int a1, int a2);
int16_t sub_166044(int a1, int16_t a2);
int16_t sub_166050(int a1, int a2);
int16_t sub_16605C(int a1, char a2);
// char sub_166064(char a1);
int sub_166070(int a1, int a2);
// char sub_166078(char a1);
int16_t sub_166080(int a1, int a2);
int sub_16608C(int a1, int a2);
int sub_166098(int a1, int a2);
int16_t sub_1660A4(int a1, int a2);
int16_t sub_1660B0(int a1, int a2);
int sub_1660BC(int a1, int a2);
int sub_1660C8(int a1, int a2);
int sub_1660D4(int a1, int a2);
char sub_1660E0(int a1, char a2);
int sub_1660EC(int a1, int a2);
int16_t sub_1660F8(int a1, int16_t a2);
int sub_166108(int a1, int a2);
int16_t sub_166114(int a1, char a2);
// char sub_16611C(char a1);
int sub_166128(int a1, int a2);
// char sub_166130(char a1);
char sub_166138(int a1, char a2);
int sub_166144(int a1, int a2);
int sub_166150(int a1, int a2);
int16_t sub_16615C(int a1, int a2);
int16_t sub_166168(int a1, char a2);
int sub_166178(int a1, int a2);
int sub_166188(int a1, int a2);
int sub_166198(int a1, int a2);
char sub_1661A8(int a1, char a2);
int sub_1661B8(int a1, int a2);
int16_t sub_1661C8(int a1, int16_t a2);
int16_t sub_1661D8(int a1, int a2);
int16_t sub_1661E8(int a1, char a2);
int16_t sub_1661F4(int a1, int16_t a2);
int sub_166200(int a1, int a2);
// char sub_16620C(char a1);
int sub_166218(int a1, int a2);
int sub_166224(int a1, int a2);
int sub_166230(int a1, int a2);
int16_t sub_16623C(int a1, int a2);
int16_t sub_166248(int a1, int a2);
int sub_166258(int a1, int a2);
int sub_166268(int a1, int a2);
int sub_166278(int a1, int a2);
int sub_166288(int a1, int a2);
int sub_166298(int a1, int a2);
char sub_1662A8(int a1, char a2);
int sub_1662B8(int a1, int a2);
int16_t sub_1662C8(int a1, char a2);
int16_t sub_1662D4(int a1, int16_t a2);
int sub_1662E0(int a1, int a2);
// char sub_1662EC(char a1);
char sub_1662F8(int a1, char a2);
int sub_166304(int a1, int a2);
int sub_166310(int a1, int a2);
int16_t sub_166320(int a1, int a2);
int16_t sub_16632C(int a1, int a2);
int sub_16633C(int a1, int a2);
int sub_16634C(int a1, int a2);
int sub_16635C(int a1, int a2);
int sub_16636C(int a1, int a2);
int sub_16637C(int a1, int a2);
char sub_16638C(int a1, char a2);
int sub_16639C(int a1, int a2);
int16_t sub_1663AC(int a1, char a2);
int16_t sub_1663B8(int a1, int16_t a2);
int sub_1663C4(int a1, int a2);
// char sub_1663D0(char a1);
int16_t sub_1663DC(int a1, int a2);
int sub_1663E8(int a1, int a2);
int sub_1663F8(int a1, int a2);
// char sub_166404(char a1);
int16_t sub_166410(int a1, int a2);
int sub_166420(int a1, int a2);
int sub_166430(int a1, int a2);
int sub_166440(int a1, int a2);
char sub_166450(int a1, int a2);
int sub_166460(int a1, int a2);
char sub_166470(int a1, int a2);
int sub_166480(int a1, int a2);
int16_t sub_166490(int a1, char a2);
int16_t sub_16649C(int a1, int a2);
int sub_1664A8(int a1, int a2);
// char sub_1664B4(char a1);
char sub_1664C0(int a1, int a2);
int sub_1664CC(int a1, int a2);
int sub_1664D8(int a1, int a2);
int16_t sub_1664E4(int a1, int a2);
// int sub_1664F0(int a1, unsigned int a2, _DWORD *a3, unsigned int *a4);
SmkFrameStatus sub_166830(int a1); // PORT (wave 25q): ported from asm, see orion_part_26.c
SmkFrameStatus sub_167040(int a1); // PORT (wave 25q): ported from asm, see orion_part_26.c
SmkFrameStatus sub_167190(int a1); // PORT (wave 25q): ported from asm, see orion_part_26.c
_BYTE *sub_167320(unsigned int *a1, int a2, int a3);
void sub_1676F0(unsigned int *a1, int a2, int a3, int a4, int a5, int a6);
unsigned int sub_167F20(int a1, int a2);
int sub_167F40(int a1, unsigned int *a2);
int sub_168060(int a1, _BYTE *a2);
int sub_168541();
int sub_168545();
int sub_168549(int a1);
int sub_168560(int a1, int a2);
char sub_168577(int a1, int16_t a2);
void sub_1685E9(int a1);
int nullsub_22(_DWORD, _DWORD); // weak
int sub_169020(int result, int a2, char a3);
// int sub_1690CF(int a1, int a2);
// int sub_1690F9(int a1, int a2, uint16_t *a3, int a4);
int sub_16915C(int result, int16_t a2);
int sub_169169(char *a1, int a2);   /* vlna 160 */
void sub_1691A0();
// int sub_1691E7(int *a1, int a2);
void sub_169245();
_BOOL1 sub_1692A2(int16_t a1, int16_t a2, _BYTE *a3);
// void sub_1692C7(int16_t a1, int16_t a2, int a3);
// int sub_1692E4(int a1, int a2);
int sub_16933A(int16_t a1);
void sub_16937A(char *a1);
int sub_1693B6();
int sub_169410(int a1, int a2);
int sub_16945B(int a1);
void sub_16946E();
void sub_16948F();
// unsigned int sub_1694B7(int a1, int a2, int a3);
void sub_1694B9(int16_t a1);
void *sub_1694D9(void *a1, void *a2, int a3);

//-------------------------------------------------------------------------

#endif

/* ==== extern deklarace vsech globalnich dat (definice viz orion_data.c) ==== */
extern _UNKNOWN loc_1193F;
extern _UNKNOWN loc_12C00;
extern _UNKNOWN loc_14C05;
// loc_16085 odstraneno - IDA false-positive z konstanty 90250 (vlna 10)
extern _UNKNOWN loc_186A0;
extern _UNKNOWN loc_1D4BC;
extern _UNKNOWN loc_20000;
extern _UNKNOWN loc_2152F;
extern _UNKNOWN loc_28800;
extern _UNKNOWN loc_2D000;
extern _UNKNOWN loc_30D40;
// loc_3E7FB/loc_40F0D odstraneno - IDA false-positive z konstant 256000/266000 (vlna 10)
extern _UNKNOWN loc_61A80;
extern _UNKNOWN loc_63FFB;
extern _UNKNOWN loc_70002;
extern _UNKNOWN loc_7C830;
extern _UNKNOWN loc_80000;
extern _UNKNOWN loc_81CAC;
extern _UNKNOWN loc_81CB0;
extern _UNKNOWN loc_925A6;
extern _UNKNOWN loc_925AA;
extern _UNKNOWN loc_9FFFD;
extern void (*off_A6606)();
extern _UNKNOWN loc_BCD8B;
extern _UNKNOWN loc_BFFF4;
extern _UNKNOWN loc_E0002;
extern _UNKNOWN loc_E1000;
extern _UNKNOWN loc_EB4BD;
extern int16_t csegTable_EB4C1[14];   /* wave 181 */
extern _UNKNOWN loc_EB4BF;
#define word_EB4C7 (word_EB4C5 + 1)   /* vlna 131: tataz tabulka, posunuta o slovo */
extern _UNKNOWN locret_ED903;
extern _UNKNOWN *off_EDB2D;
// loc_F4240 odstraneno - IDA false-positive z konstanty 1000000 (vlna 12)
extern _UNKNOWN loc_FFFF8;
extern _UNKNOWN loc_100000;
extern _UNKNOWN loc_103428;
extern _UNKNOWN loc_1310FD;
extern _UNKNOWN loc_1381E8;
/* vlna 131: druha baze tehoz pole - `(uint16_t *)&loc_13829B + v + 1`
   je 0x13829B + 2*(v+1), coz pro v=180 dava 0x138405 = word_138405[0]. */
extern _UNKNOWN loc_138350;
extern _UNKNOWN *off_15C810;
extern _UNKNOWN *off_15EEFC;
extern int (*off_1602F8[128])();
extern int (*funcs_16213C[128])();
extern _UNKNOWN loc_164A90;
extern _UNKNOWN loc_164DF0;
extern _UNKNOWN loc_165600;
extern _UNKNOWN loc_166540;
extern _UNKNOWN loc_166880;
extern _UNKNOWN loc_167084;
extern _UNKNOWN loc_1671E0;
extern _UNKNOWN loc_16845A;
extern wchar_t aAcg[4];
extern char a360[4];
extern char a0[2];
extern wchar_t aLb[3];
extern wchar_t aNsqoA[6];
extern wchar_t aLnmhq[6];
extern wchar_t aDph[3];
extern char a3[2];
extern char a4[2];
extern char a5[2];
// VLNA 89: dva tribajtove retezce s ridicim kodem 1Ah, viz orion_data.c
extern wchar_t aFs[3];
extern char a1[3];
extern char a2[3];
extern char a05[5];
extern wchar_t aRad[4];
extern char a302[5];
extern char aWdigIni[14]; // PORT (vlna 26): "wDIG_fake.INI", viz orion_data.c
extern char aRmdiIni[14]; // PORT (vlna 26): "rMDI_fake.INI", viz orion_data.c
extern char IsTable[256];
extern char *off_17CF22;
#define byte_17D1FA (byte_17D1F9 + 1)
#define byte_17D1FB (byte_17D1F9 + 2)
#define byte_17D1FC (byte_17D1F9 + 3)
extern char *off_17D5E0[21];
extern char *off_17D5E4[20];
// VLNA 89i: deset polozek; byte_17D824/825 jsou prvky 8 a 9 tehoz pole
#define byte_17D824 (byte_17D81C[8])
#define byte_17D825 (byte_17D81C[9])
// PORT (vlna 80): STROM TECHNOLOGII. V originale je 0x17E06C..0x17EB3C JEDEN
// souvisly blok: 13 B hlavicka a za ni 212 zaznamu po 13 B. IDA z nej udelala
// sedm nezavislych promennych, a co je horsi, jejich OBSAH se do portu nikdy
// neprenesl - vsechny byly vynulovane. Bez nich `InitTechTables_5E1E3` nemel co zapsat do
// `word_17D90E`, `sub_5E55F` pak volal `Random_1247A0(0)` a hra padla na deleni
// nulou hned po vyberu barvy vlajky.
// Rozlozeni jednoho zaznamu (13 B), zmereno z Debug/diss/Orion2.exe.lst:
//   +0  dword  ukazatel na nazev (staticky jen placeholder 0x00170A04,
//              za behu ho prepisuje LoadTechNames_5DF0A) - v portu se NEPOUZIVA,
//              nazvy drzi dal samostatne `off_17E079` & spol.
//   +4  int16  poradove cislo technologie (0..211, overeno: rovna se indexu)
//   +6  int16  slot ve stromu (0..74, jednou -1) - tohle cte InitTechTables_5E1E3
//   +8..+10   dalsi priznaky (+9 = cena vyzkumu)
//   +11 byte   dostupnost
//   +12 byte   priznak, ktery InitTechTables_5E1E3 prepisuje
#define dword_17E06C  (*(int *)(techBlk_17E06C + 0x000))
#define word_17E07D   (*(int16_t *)(techBlk_17E06C + 0x011))
#define word_17E07F   (*(int16_t *)(techBlk_17E06C + 0x013))
#define byte_17E082   ((char *)(techBlk_17E06C + 0x016))
#define byte_17E084   ((char *)(techBlk_17E06C + 0x018))
#define byte_17E085   ((char *)(techBlk_17E06C + 0x019))
// wave 179: the name pointer (+0) of every record is a 32-bit address that
// LoadTechNames_5DF0A writes through dword_17E06C. IDA named the +0 field of records
// 0, 9, 147 and 195; the code reads it as `*(int *)((char *)&off_17E079 + 13 * i)`.
#define off_17E079  (*(uint32_t *)(techBlk_17E06C + 0x00D))
#define off_17E0EE  (*(uint32_t *)(techBlk_17E06C + 0x082))
#define off_17E7F0  (*(uint32_t *)(techBlk_17E06C + 0x784))
#define off_17EA60  (*(uint32_t *)(techBlk_17E06C + 0x9F4))
// VLNA 89d: ukazatele na nazvy technologii mimo 19bajtovy blok, viz orion_data.c.
// TECHNAME_AT(off) bere BAJTOVY offset od &off_17EB3D (tedy tak, jak ho psal
// dekompilat) a prevadi ho na index do postranniho pole.
extern char *techName_17EB2A[64];
#define TECHNAME_AT(off) (techName_17EB2A[((off) / 19) + 1])
/* wave 182: weapon names - 28-byte records in dseg at 0x17F803 / 0x17F807
   (name pointers stored by LoadTechNames_5DF0A); o = 0x7803 or 0x7807, i = weapon */
/* a text whose address is kept in 32 bits */
#define TEXT32(p) ((const char *)(intptr_t)(p))
#define WEAPON_NAME(o, i) ((char *)(intptr_t)*(uint32_t *)(dseg + (o) + 28 * (i)))
// vlna 81: nazvy velikosti lodi mimo blob (na x64 se 4bajtovy ukazatel
// do 36bajtoveho zaznamu nevejde) - viz orion_data.c
extern char *shipSizeNameA_18003A[9];
extern char *shipSizeNameB_18003E[9];
extern char *off_18175C;
extern char *off_181FE4;
extern char *off_1820B4;
extern char *off_182278;
#define word_1822BA (word_1822B8 + 1)
extern char *off_1822FA;
extern char *off_182314;
#define byte_1823E1 (byte_1823E0[1])
#define byte_1823E2 (byte_1823E0[2])
#define byte_1823E3 (byte_1823E0[3])
#define byte_1823E4 (byte_1823E0[4])
#define byte_1823E5 (byte_1823E0[5])
#define byte_1823E6 (byte_1823E0[6])
#define byte_1823E7 (byte_1823E0[7])
#define byte_1823E8 (byte_1823E0[8])
#define byte_1823E9 (byte_1823E0[9])
extern uint16_t (*off_183554)[360];
extern uint16_t (*off_183558)[360];
extern char a1200[5];
extern char *off_183871[21];
extern char *off_183899[11];
extern char a1234567890[14];
extern uint8_t *off_183B0E[4];   /* wave 179 */
extern char *off_183B77[7];   /* vlna 122: sedm ukazatelu, ne jeden */
extern char *off_183BCB[7];   /* vlna 122: sedm ukazatelu, ne jeden */
#define byte_183C28 (byte_183C27 + 1)   /* vlna 129: tataz tabulka, posunuta o bajt */
#define word_183C33 (word_183C31 + 1)   /* wave 179: y of the (x, y) pairs */
#define word_183FF3 (word_183FF1 + 1)   /* vlna 130: tataz tabulka, posunuta o slovo */
#define word_18400F (word_18400D + 1)   /* vlna 130: tataz tabulka, posunuta o slovo */
#define word_184039 (word_184037 + 1)   /* vlna 130: tataz tabulka, posunuta o slovo */
#define word_184055 (word_184053 + 1)   /* vlna 130: tataz tabulka, posunuta o slovo */
#define word_184071 (word_18406F + 1)   /* vlna 130: tataz tabulka, posunuta o slovo */
extern int (*off_1840A3)();
extern type_field *fields_184480;
extern _UNKNOWN *off_184484;
extern int (*dword_184488)(_DWORD);
extern _UNKNOWN *off_184496;
extern int64_t qword_184530;
extern char *off_1845D4;
extern int (*dword_189164)(_DWORD, _DWORD);
extern int (*dword_189168)(_DWORD);
extern int (*dword_18916C)(_DWORD);
extern int (*dword_189170)(_DWORD, _DWORD, _DWORD);
extern char *off_1897C4;
extern int (*dword_1897C8)(_DWORD);
extern int (*off_189864)(_DWORD);
extern int (*off_189868)(_DWORD);
extern void (*off_18A54C)(void);
extern int (*dword_18A5AC)(_DWORD);
extern char (*off_18A5B8)();
// PORT (wave 25h): overlay for one contiguous 64-byte block, formerly 13
// separate 4-byte globals (dword_18A610/614/618/61C/620/624/628/62C/630/
// 640/644/648/64C) - see the backing array comment in orion_data.c. All
// call sites now index block18A610[] directly instead of using macros.
extern uint32_t block18A610[16];
extern int (*dword_18A69C)(_DWORD);
extern unsigned int g_smkBitAccum; // PORT (wave 25n): persistent Smacker bit-accumulator, see orion_data.c
extern unsigned int g_smkFrameAccum; // PORT (wave 25o): persistent per-frame decode accumulator, see orion_data.c
extern unsigned int *g_smkFrameCursor; // PORT (wave 25o): persistent per-frame decode cursor, see orion_data.c
extern _DWORD *g_smkFrameOutput; // PORT (wave 25o): persistent per-frame decode output pointer, see orion_data.c
extern int g_smkBlockTypeSymbol; // PORT (wave 25o): persistent block-type symbol register, see orion_data.c
typedef enum { SmkFrame_Continue = 0, SmkFrame_Done = 1 } SmkFrameStatus;
SmkFrameStatus Smk167320_DecodeBlockTypeAndDispatch(void);
SmkFrameStatus sub_1664F0(int a1);
extern int block18A6E0[64]; // PORT (wave 25p): was mis-declared as a single dword, see orion_data.c
extern int (*funcs_164C45[256])();
extern int (*off_18ACD4[2])();
extern int (*off_18ACD8)();
// PORT (vlna 26 pokr. 14): tyhle dva globaly MUSI lezet za sebou.
// `sub_16177F` (a sourozenci v mixeru) dela
//     a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
// kde v5 je prenos 0/1 - tedy index 1 = horni pulka qwordu (krok) a
// index 2 = `dword_18AD44` (krok+1). V originale je to souvisly blok
// 0x18AD28..0x18AD48; IDA ho rozdrobila na samostatne promenne a int64_t
// si navic vynuti 8bajtove zarovnani, takze index 2 cetl smeti a zdrojovy
// ukazatel odskocil mimo buffer (namereno: cetlo se z ~2x adresy bufferu).
#pragma pack(push, 4)
typedef struct { int64_t step; int stepPlus1; } MixStepBlock;
#pragma pack(pop)
extern MixStepBlock g_mixStepBlock;
#define qword_18AD3C (g_mixStepBlock.step)
#define dword_18AD44 (g_mixStepBlock.stepPlus1)
extern void (*off_18AD48)();
// PORT (vlna 26 pokr. 15): viz orion_data.c - navratove ukazatele mixeru.
extern _BYTE *g_mixSrcAfter;
extern _DWORD *g_mixDstAfter;
extern double dbl_18ADBE;
extern float flt_18ADC6;
extern _UNKNOWN *off_18B018;
extern _UNKNOWN *off_18B04A;
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_8F990[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_18F990[i]` slo mimo. */
#define dword_18F994 dword_18F990[1]
#define dword_18F998 dword_18F990[2]
#define dword_18F99C dword_18F990[3]
#define dword_18F9A0 dword_18F990[4]
#define dword_18F9A4 dword_18F990[5]
#define dword_18F9A8 dword_18F990[6]
#define dword_18F9AC dword_18F990[7]
#define dword_18F9B0 dword_18F990[8]
#define dword_18F9B4 dword_18F990[9]
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_8F9B8[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_18F9B8[i]` slo mimo. */
#define dword_18F9BC dword_18F9B8[1]
#define dword_18F9C0 dword_18F9B8[2]
#define dword_18F9C4 dword_18F9B8[3]
#define dword_18F9C8 dword_18F9B8[4]
#define dword_18F9CC dword_18F9B8[5]
#define dword_18F9D0 dword_18F9B8[6]
#define dword_18F9D4 dword_18F9B8[7]
#define dword_18F9D8 dword_18F9B8[8]
#define dword_18F9DC dword_18F9B8[9]
#define dword_18F9E0 dword_18F9B8[10]
#define dword_18F9E4 dword_18F9B8[11]
#define dword_18F9E8 dword_18F9B8[12]
#define dword_18F9EC dword_18F9B8[13]
#define dword_18F9F0 dword_18F9B8[14]
#define dword_18F9F4 dword_18F9B8[15]
extern void *dword_190298[48];   /* vlna 85 */
#define dword_1902A4  (dword_190298 + 3)   /* vlna 85 */
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_90430[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_190430[i]` slo mimo. */
#define dword_190434 dword_190430[1]
#define dword_190438 dword_190430[2]
#define dword_19043C dword_190430[3]
#define dword_190440 dword_190430[4]
#define dword_190444 dword_190430[5]
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_90448[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_190448[i]` slo mimo. */
#define dword_19044C dword_190448[1]
#define dword_190450 dword_190448[2]
#define dword_190454 dword_190448[3]
#define dword_190458 dword_190448[4]
#define dword_19045C dword_190448[5]
/* vlna 103: souvisly blok zaznamu po 12 B od 0x1906C0 (asm 0x1886C0..0x18A190).
   Kod indexuje vsechna pole jako `6 * i`, takze musi jit o JEDNO pole. */
#define word_1906C2  (fleetMarkers_1906C0 + 1)
#define word_1906C4  (fleetMarkers_1906C0 + 2)
#define word_1906C6  (fleetMarkers_1906C0 + 3)
#define word_1906C8  (fleetMarkers_1906C0 + 4)
#define word_1906CA  (fleetMarkers_1906C0 + 5)
#define dword_19220C (dword_192190[31])
#define dword_192214 (dword_192210[1])
#define dword_192218 (dword_192210[2])
#define dword_19221C (dword_192210[3])
#define dword_192220 (dword_192210[4])
#define dword_192224 (dword_192210[5])
#define dword_19222C (dword_192228[1])
#define dword_192230 (dword_192228[2])
#define dword_192234 (dword_192228[3])
#define dword_192238 (dword_192228[4])
#define dword_19223C (dword_192228[5])
#define dword_192240 (dword_192228[6])
#define dword_192244 (dword_192228[7])
// Souvisla tabulka 20 ukazatelu na retezce (vlna 58) - viz orion_data.c.
#define dword_192634 (dword_192630[1])
#define dword_192638 (dword_192630[2])
#define dword_19263C (dword_192630[3])
#define dword_192640 (dword_192630[4])
#define dword_192644 (dword_192630 + 5) /* pouziva se i jako pole */
#define dword_192648 (dword_192630[6])
#define dword_19264C (dword_192630[7])
#define dword_192650 (dword_192630[8])
#define dword_192654 (dword_192630[9])
#define dword_192658 (dword_192630[10])
#define dword_19265C (dword_192630[11])
#define dword_192660 (dword_192630[12])
#define dword_192664 (dword_192630[13])
#define dword_192668 (dword_192630[14])
#define dword_19266C (dword_192630[15])
#define dword_192670 (dword_192630[16])
#define dword_192674 (dword_192630[17])
#define dword_192678 (dword_192630[18])
#define dword_19267C (dword_192630[19])
extern type_colony* colonies_192B18;
extern intptr_t dword_192B24;   /* vlna 154: drzi ukazatel */
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_92BE0[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_192BE0[i]` slo mimo. */
#define dword_192BE4 dword_192BE0[1]
#define dword_192BE8 dword_192BE0[2]
#define dword_192BEC dword_192BE0[3]
#define dword_192BF0 dword_192BE0[4]
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_92BF4[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_192BF4[i]` slo mimo. */
#define dword_192BF8 dword_192BF4[1]
#define dword_192BFC dword_192BF4[2]
#define dword_192C00 dword_192BF4[3]
#define dword_192C04 dword_192BF4[4]
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_92C08[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_192C08[i]` slo mimo. */
#define dword_192C0C dword_192C08[1]
#define dword_192C10 dword_192C08[2]
#define dword_192C14 dword_192C08[3]
#define dword_192C18 dword_192C08[4]
#define dword_192C1C dword_192C08[5]
#define dword_192C20 dword_192C08[6]
#define dword_192C24 dword_192C08[7]
#define dword_192C28 dword_192C08[8]
#define dword_192C2C dword_192C08[9]
#define dword_192C30 dword_192C08[10]
#define dword_192C34 dword_192C08[11]
#define dword_192C38 dword_192C08[12]
#define dword_192C3C dword_192C08[13]
#define dword_192C40 dword_192C08[14]
#define dword_192C44 dword_192C08[15]
#define dword_192C48 dword_192C08[16]
#define dword_192C4C dword_192C08[17]
#define dword_192C50 dword_192C08[18]
#define dword_192C54 dword_192C08[19]
#define dword_192C58 dword_192C08[20]
#define dword_192C5C dword_192C08[21]
#define dword_192C60 dword_192C08[22]
#define dword_192C64 dword_192C08[23]
#define dword_192C68 dword_192C08[24]
#define dword_192C6C dword_192C08[25]
#define dword_192C70 dword_192C08[26]
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_92C74[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_192C74[i]` slo mimo. */
#define dword_192C78 dword_192C74[1]
#define dword_192C7C dword_192C74[2]
extern PoolMemType* dword_192EE8;
extern PoolMemType* dword_192EF4;
#define word_192FDE  (word_192FDC + 1)   /* vlna 88: blok zacina u word_192FDC */
#define word_192FE0  (word_192FDC + 2)   /* vlna 156 */
#define word_192FE2  (word_192FDC + 3)   /* vlna 156 */
#define word_192FE4  (word_192FDC + 4)   /* vlna 88 */
#define word_192FE6  (word_192FDC + 5)   /* vlna 88 */
#define word_192FE8  (word_192FDC + 6)   /* vlna 156 */
#define word_192FEA  (word_192FDC + 7)   /* vlna 156 */
#define word_192FEC  (word_192FDC + 8)   /* vlna 156 */
#define word_192FEE  (word_192FDC + 9)   /* vlna 156 */
#define word_192FF0  (word_192FDC + 10)   /* vlna 156 */
#define word_192FF2  (word_192FDC + 11)   /* vlna 156 */
#define word_192FF4  (word_192FDC + 12)   /* vlna 156 */
#define word_192FF6  (word_192FDC + 13)   /* vlna 156 */
#define word_192FF8  (word_192FDC[14])   /* vlna 156 */
#define word_192FFC  (word_192FDC[16])   /* vlna 156 */
#define word_192FFE  (word_192FDC[17])   /* vlna 156 */
#define word_193014  (word_192FDC[28])   /* vlna 156 */
#define word_193016  (word_192FDC[29])   /* vlna 156 */
#define word_193018  (word_192FDC[30])   /* vlna 156 */
#define word_19301A  (word_192FDC[31])   /* vlna 156 */
#define word_19301C  (word_192FDC[32])   /* vlna 156 */
#define word_19301E  (word_192FDC[33])   /* vlna 156 */
#define word_193022  (word_192FDC[35])   /* vlna 156 */
#define word_193024  (word_192FDC[36])   /* vlna 156 */
#define word_193026  (word_192FDC[37])   /* vlna 156 */
#define word_193028  (word_192FDC[38])   /* vlna 156 */
#define word_19302A  (word_192FDC[39])   /* vlna 156 */
#define word_19302C  (word_192FDC[40])   /* vlna 156 */
#define word_19302E  (word_192FDC[41])   /* vlna 156 */
#define word_193030  (word_192FDC[42])   /* vlna 156 */
#define word_193038  (word_192FDC[46])   /* vlna 156 */
#define word_19303A  (word_192FDC[47])   /* vlna 156 */
#define word_19303E  (word_192FDC[49])   /* vlna 156 */
#define word_193040  (word_192FDC[50])   /* vlna 156 */
#define word_193042  (word_192FDC[51])   /* vlna 156 */
#define word_193044  (word_192FDC[52])   /* vlna 156 */
#define word_193046  (word_192FDC[53])   /* vlna 156 */
#define word_193048  (word_192FDC[54])   /* vlna 156 */
#define word_19304A  (word_192FDC[55])   /* vlna 156 */
#define word_19304C  (word_192FDC[56])   /* vlna 156 */
extern uint8_t* dword_193068;
extern type_star* stars_19306C;
extern type_planet* planets_1930D4;
extern uint8_t* combatStars_1AA37C;
extern uint16_t* starAttackers_1AA3AC;
extern uint8_t* starMonsters_1AA3B4;
extern _BYTE* dword_192944;
extern type_mouse_region *combatMouseList_19287C;
extern char* dword_1AA31C;
extern char *dword_1AA32C;
extern char *dword_1AA2FC;
extern char *dword_1AA308;
extern char *dword_1AA320;
extern char *dword_1AA314;
extern char *dword_1AA324;
extern char *dword_1AA310;
extern char *dword_1AA304;
extern char *dword_1AA33C;
extern char *dword_1AA318;
extern char *dword_1AA2F4;
extern char *dword_1AA290;
extern char *dword_1AA2CC;
extern char *dword_1AA2EC;
extern char *dword_1AA294;
extern char *dword_1AA2A8;
extern char *dword_1AA2BC;
extern char *dword_1AA2C4;
extern char *dword_1AA2E8;
extern char *dword_1AA2C8;
extern char *dword_1AA2D4;
extern char *dword_1AA2B0;
extern char *dword_1AA2B8;
extern char *dword_1AA2A4;
extern char *dword_1AA298;
extern char *dword_1AA2AC;
extern char *dword_1AA2D8;
extern char *dword_1AA29C;
extern char *dword_1AA2C0;
extern char *dword_1AA2DC;
extern char *dword_1AA2A0;
extern char *dword_1AA2E0;
extern char *dword_1AA2F0;
extern char *dword_1AA2B4;
extern char *dword_1AA260;
extern char *dword_1AA288;
extern char *dword_1AA258;
extern char *dword_1AA28C;
extern char *dword_1AA270;
extern char *dword_1AA264;
extern char *dword_1AA274;
extern char *dword_1AA284;
extern char *dword_1AA254;
extern char *dword_1AA26C;
extern char *dword_1AA280;
extern char *dword_1AA27C;
extern char *dword_1AA268;
extern char *dword_1AA278;
extern char *dword_1AA25C;
extern char* dword_1AA2E4;
extern char* dword_1AA2F8;
extern char* dword_1AA330;
extern char* dword_1AA338;
extern char* dword_19A2C8;
extern _WORD* dword_192788;
extern int16_t* dword_19B874;
extern PoolMemType* animBuffer_1BC324;
extern uint8_t* combatMonsters_1AA3E4;
extern int* dword_18A690;
extern int16_t* dword_19285C;
extern int16_t* dword_192840;
extern unsigned int* dword_18AC24;
extern char* dword_1AA2D0;
extern char* dword_1AA300;
extern char* dword_1AA30C;
extern char* dword_1AA334;
extern char* dword_1AA340;
extern char* dword_19A2AC;
extern int* dword_18A68C;
extern int16_t* dword_19F7C4;
extern int16_t* dword_1A1120;
extern char* dword_1AA328;
extern int16_t* dword_19F7B0;
extern char* dword_19A0C4;
extern _WORD* dword_18A6A0;
extern int16_t* dword_19C2E4;
extern char* dword_1AAF72;
extern int16_t* dword_19C034;
extern char* dword_1AAEA4;
extern int16_t* dword_19C150;
extern _BYTE* dword_192950;
extern int16_t* dword_19DD8C;
extern uint8_t* dword_1C40EA;
extern _DWORD* dword_1B066C;
extern int16_t* dword_19283C;
extern int16_t* dword_192824;
extern PoolMemType* mainPool_192ED4;
extern type_leader* leaders_1930DC;
extern int16_t *leaderStars_1930EC;    /* 67 stars of the leaders when the screen opened */
extern int16_t *leaderStars2_193114;   /* the same, never read */
extern type_mouse_region* mouseList_1B9204;
extern type_rec_19C5A4* dword_19C5A4;
extern type_rec_1AD39C* dword_1AD39C;
extern type_star_presence* starPresence_1AA3B0;
extern type_rec_19D224* dword_19D224;
extern type_bombardment *bombingShown_19DEB8;
extern type_ground_army* dword_19F378;
extern type_bombardment *bombingResult_19DEB4;
extern type_rec_19B710* dword_19B710;
extern type_rec_19C090* dword_19C090;
extern type_flic_header* curFlic_1BC2A8;
extern type_rec_18AC04* dword_18AC04;
extern type_rec_1845F0* dword_1845F0;
extern type_ground_army* dword_19F37C;
extern type_rec_19B888* dword_19B888;
extern type_rec_193184* dword_193184;
extern type_rec_192694* dword_192694;
extern type_rec_1B081C* dword_1B081C;
extern type_presence* combatPresence_1AA3E0;
extern uint8_t (*dword_1AA1B4)[72];
extern type_ai_route (*dword_1AA1B8)[72][8];
extern uint16_t (*dword_1AA1BC)[8];
extern type_ai_ship_route (*dword_1AA1C0)[72];
extern type_ai_ship_list *dword_1AA1C4;
extern int16_t (*dword_1AA1C8)[73];
extern uint32_t *dword_1AA1CC;
extern int16_t *dword_1AA1D4;
extern uint8_t (*dword_1AA1D8)[10];
extern uint16_t (*dword_1AA1DC)[8];
extern uint32_t (*dword_1AA1E0)[8];
extern uint8_t (*dword_1AA1E4)[8][10];
extern uint8_t (*dword_1AA1E8)[72][8];
extern uint32_t (*dword_1AA1F0)[8][8][10];
extern uint16_t (*dword_1AA1F4)[8];
extern type_ai_star_info *dword_1AA1F8;
extern uint16_t (*dword_1AA1FC)[4];
extern type_ai_player_tech *dword_1AA1D0;
extern uint8_t *dword_1AA200;
extern uint32_t (*dword_1AA208)[8][8][10];
extern uint8_t (*dword_1AA20C)[8];
extern uint32_t (*dword_1AA210)[8];
extern uint8_t *dword_1AA214;
extern uint8_t (*aiStarDanger_1AA240)[10];
extern uint8_t *aiStarMonster_1AA23C;
extern type_rec_1AA204* dword_1AA204;
extern type_rec_1AA1EC* dword_1AA1EC;
extern type_rec_19C5A0* dword_19C5A0;
extern type_auto_combat_unit* autoCombatUnits_192844;
extern type_colony* dword_1AA224;
extern type_player* dword_1AA21C;
extern type_player* dword_1AA248;
extern type_player* curPlayerPtr_192BD8;
extern type_rec_1A11AC* dword_1A11AC;
extern type_rec_19C598* dword_19C598;
extern type_rec_19C038* dword_19C038;
extern type_rec_19C044* dword_19C044;
extern type_rec_1975C4* dword_1975C4;
extern type_ship_design_state* shipDesignState_1927A8;
extern type_score_screen_state* scoreScreenState_19C7C0;
extern type_net_screen_state* netScreenState_192680;
extern type_combat_missile* combatMissiles_192B14;
extern type_combat_unit* combatUnits_192864;
extern uint8_t* dword_193178;
#define word_1931AE word_1931AC[1]
#define word_1931B0 word_1931AC[2]
#define word_1931B2 word_1931AC[3]
#define word_1931B4 word_1931AC[4]
#define word_1931B6 word_1931AC[5]
/* vlna 132: jedna tabulka 15 zaznamu po 12 B - viz orion_data.c */
#define word_1931BC  ((int16_t *)blok_1931BC)
#define word_1931BE  ((int16_t *)(blok_1931BC + 2))
#define word_1931C0  ((int16_t *)(blok_1931BC + 4))
#define word_1931C2  ((int16_t *)(blok_1931BC + 6))
#define dword_1931C4 ((int *)(blok_1931BC + 8))
// vlna 86: 500 zaznamu po 5 B - viz orion_data.c
#define shipList_1975D4  (*(int16_t *)(blk_1975D4 + 0))
#define shipListNext_1975D6  (*(int16_t *)(blk_1975D4 + 2))
#define byte_1975D8  ((char *)(blk_1975D4 + 4))
extern type_player* players_197F98;
extern type_ship* ships_197F9C;
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_97FA0[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_197FA0[i]` slo mimo. */
#define dword_197FA4 dword_197FA0[1]
#define dword_197FA8 dword_197FA0[2]
#define dword_197FAC dword_197FA0[3]
#define dword_197FB0 dword_197FA0[4]
#define dword_197FB4 dword_197FA0[5]
#define dword_197FB8 dword_197FA0[6]
#define unk_197FBC   (*blk_197FBC)
#define word_197FBD  (*(int16_t *)(blk_197FBC + 1))
#define word_197FBF  (*(int16_t *)(blk_197FBC + 3))
#define word_197FC1  (*(int16_t *)(blk_197FBC + 5))
#define word_197FC3  (*(int16_t *)(blk_197FBC + 7))
/* PORT (vlna 91): souvisly blok ukazatelu na retezce, ktery plni InitEStringTables_CE0E5.
   V IDA dumpu je anotovany jako `; int dword_99150[]`, ale prvky 1..N-1 mely v portu
   vlastni symboly, takze indexovane cteni `dword_199150[i]` slo mimo. */
#define dword_199154 dword_199150[1]
#define dword_199158 dword_199150[2]
#define dword_19915C dword_199150[3]
#define dword_199160 dword_199150[4]
#define dword_199164 dword_199150[5]
#define dword_199168 dword_199150[6]
extern PoolMemHeader* dword_19916C;
#define word_1992C2  (word_1992C0[1])   /* vlna 85 */
#define word_1992C4  (word_1992C0[2])   /* vlna 85 */
#define word_1992C6  (word_1992C0[3])   /* vlna 85 */
#define word_1992C8  (word_1992C0[4])   /* vlna 85 */
extern TypeSaveSlotInfo_199699 saveSlotInfo_199699[11];
//extern char byte_199699[19];
//extern int16_t word_1996AC[9];
#define word_1996AC (saveSlotInfo_199699[0].misc)   /* wave 183: fleet window slot -> list index (70CE4, 8A0FF) */
//extern char byte_1996BE[333];
#define byte_19980B ((char *)&saveSlotInfo_199699[10])   /* vlna 111: slot 10, ne samostatny objekt */
// vlna 85: pet zaznamu po 3 B (int16 + byte) - viz orion_data.c
#define word_199BCD  (*(int16_t *)(blk_199BCD + 0))
#define byte_199BCF  ((char *)(blk_199BCD + 2))
#define word_199BD3  (*(int16_t *)(blk_199BCD + 6))
#define byte_199BD5  (*(char *)(blk_199BCD + 8))
#define byte_199EC3 (byte_199EC2[1])
#define byte_199EC4 (byte_199EC2[2])
#define byte_199EC5 (byte_199EC2[3])
#define byte_199EC6 (byte_199EC2[4])
/* vlna 135: jeden devitibajtovy blok mazany jednim memsetem - viz orion_data.c */
#define word_199EC7 (*(int16_t *)(blok_199EC7 + 0))
#define word_199EC9 (*(int16_t *)(blok_199EC7 + 2))
#define word_199ECB (*(int16_t *)(blok_199EC7 + 4))
#define word_199ECD (*(int16_t *)(blok_199EC7 + 6))
#define byte_199ECF (blok_199EC7[8])
extern int16_t word_199ED0_block[15];   /* vlna 157: struktura posuvniku */
#define word_199ED0  (word_199ED0_block[0])
#define word_199ED2  (word_199ED0_block[1])   /* vlna 157 */
#define word_199ED6  (word_199ED0_block[3])   /* vlna 157 */
#define word_199ED8  (word_199ED0_block[4])   /* vlna 157 */
#define word_199EDA  (word_199ED0_block[5])   /* vlna 157 */
#define word_199EDC  (word_199ED0_block[6])   /* vlna 157 */
#define word_199EDE  (word_199ED0_block[7])   /* vlna 157 */
#define word_199EE0  (word_199ED0_block[8])   /* vlna 157 */
#define word_199EE2  (word_199ED0_block[9])   /* vlna 157 */
#define byte_199EE8  (((char *)word_199ED0_block)[24])   /* vlna 157 */
#define byte_199EEA  (((char *)word_199ED0_block)[26])   /* vlna 157 */
extern uint8_t* dword_19A00C;
extern int (*dword_19B568)(void);
#define byte_19B689 (byte_19B688[1])
#define byte_19B68A (byte_19B688[2])
/* PORT (vlna 73): 19B694..19B6A5 je jedno pole 9 wordu (asm: word_193694 +
   word_193696 s 14 doplnujicimi bajty). LoadCustomRacePicks_5AD97 do nej plni indexy 0..8. */
#define word_19B696 (word_19B694[1])
#define word_19B6A6 (word_19B694[9])
/* PORT (vlna 73): 19B6C8..19B707 je JEDNO pole 32 wordu. LoadCustomRacePicks_5AD97 do nej
   zapisuje `word_19B6C8[i + v2]` pro i = 10..30 (v asm
   `mov word_1936C8[eax*2], di`, eax = esi + edx, edx = 10..30), tedy az na
   index 31 = adresu 0x193706. IDA z nej odstepila skoro dve desitky
   samostatnych symbolu; v portu to byly oddelene promenne, takze zapis uz od
   indexu 10 sel mimo a na i == 15 to spadlo. Offsety odpovidaji rozvrzeni
   v asm (word_1936CA = index 1, dword_1936D4 = 6, dword_1936D8 = 8,
   word_1936DC = 10, word_1936DE = 11, word_1936E6 = 15, ...). */
#define word_19B6C8 (word_19B6A8 + 16)   /* vlna 74 */
#define word_19B6CA (word_19B6C8 + 1)
#define dword_19B6D4 (*(int *)&word_19B6C8[6])
#define dword_19B6D8 (*(int *)&word_19B6C8[8])
#define word_19B6DC (word_19B6C8 + 10)
#define word_19B6DE (word_19B6C8[11])
#define word_19B6E6 (word_19B6C8[15])
#define word_19B6E8 (word_19B6C8[16])
#define word_19B6EC (word_19B6C8[18])
#define word_19B6EE (word_19B6C8[19])
#define word_19B6F0 (word_19B6C8[20])
#define word_19B6F2 (word_19B6C8[21])
#define word_19B6F4 (word_19B6C8[22])
#define word_19B6F6 (word_19B6C8[23])
#define dword_19B7D8 (dword_19B7A4[13])
#define dword_19B810 (dword_19B7DC[13])
// Souvisle pole 14 prvku (vlna 67) - viz orion_data.c.
#define word_19B826 (word_19B820[3])
#define unk_19B83A (word_19B820[13]) /* vlna 67: prvek tehoz pole */
/* PORT (vlna 107): SOUVISLY BLOK 160 B od 0x19BA34. `sub_6F95F` do nej dela
   `qmemcpy(&unk_19BA34, &off_181C7C, 0xA0u)` - tedy 160 bajtu - a hned potom
   pise `word_19BA38[5*i+15]`, coz je tentyz blok od offsetu 4. V portu byl
   `unk_19BA34` JEDNOBAJTOVY objekt, takze to kopirovani prepsalo 159 bajtu
   sousednich globalu a do `word_19BA38` se pritom nedostalo nic.
   Rozsah z asm: unk_193A34 (0x193A34) + word_193A38[78] konci na 0x193AD4. */
#define unk_19BA34   (*(uint8_t *)(blk_19BA34 + 0))
#define word_19BA38  ((int16_t *)(blk_19BA34 + 4))
extern int (*dword_19BED8)(void);
/* vlna 155: dword_19BEE0 a dword_19BEE4 jsou PRVKY toho pole (asm 0x193EE0
   a 0x193EE4 = dword_193EDC + 4 a + 8), ne samostatne globaly. */
#define dword_19BEE0  (dword_19BEDC[1])
#define dword_19BEE4  (dword_19BEDC[2])
#define byte_19C31D byte_19C31C[1]
#define byte_19C31E byte_19C31C[2]
#define byte_19C31F byte_19C31C[3]
#define byte_19C320 byte_19C31C[4]
#define byte_19C321 byte_19C31C[5]
#define byte_19C322 byte_19C31C[6]
#define byte_19C323 byte_19C31C[7]
// Zaznam Hall of Fame - 452 B vcelku (vlna 58), viz orion_data.c.
#define word_19C5FC  (*(int16_t *)(hofBlock_19C5FC + 0))
#define byte_19C5FE  ((char *)(hofBlock_19C5FC + 2))
#define word_19C6C6  ((int16_t *)(hofBlock_19C5FC + 202))
#define word_19C6C8  (word_19C6C6 + 1)
#define word_19C6DA  ((int16_t *)(hofBlock_19C5FC + 222))
#define word_19C6DC  (word_19C6DA + 1)
#define byte_19C6EE  ((char *)(hofBlock_19C5FC + 242))
#define byte_19C6EF  (byte_19C6EE + 1)
#define byte_19C6F8  ((char *)(hofBlock_19C5FC + 252))
/* vlna 134: stinovaci tabulka planet. Kod ji cte jako
   `byte_19C714[256*stin + barva]` (index vzdy >= 256, stin 0 se preskakuje),
   ale ulozena je jako byte_19C813[1..2560] (plni sub_A5050). Adresne plati
   byte_19C714[i] == byte_19C813[i - 255]. */
#define byte_19C714 (byte_19C813 - 255)
// Nazvy obtiznosti - souvisle sloty po 15 B (vlna 58), viz orion_data.c.
#define byte_19C7D5 (byte_19C7C6 + 15)
#define byte_19C7E4 (byte_19C7C6 + 30)
#define byte_19C7F3 (byte_19C7C6 + 45)
#define word_19C802 ((int16_t *)(byte_19C7C6 + 60)) /* vlna 58: paty slot */
extern int (*dword_19D358)(void);
extern int (*dword_19FA1C)(void);
// VLNA 89e: deset prvku; word_1A0546 je prvek 9 tehoz pole (viz orion_data.c)
#define word_1A0546 (word_1A0534[9])
extern uint8_t *dword_1A08B0;  /* vlna 89: v originale 4bajtovy slot s ukazatelem na zasobnikovy buffer seznamu; jako int se na x64 orezaval */
extern int (*dword_1A08F0)(void);
// Pole aktivnich oblasti okna - 25 zaznamu po 23 bajtech (vlna 58).
// Viz komentar u definice v orion_data.c. Rozlozeni zaznamu podle asm:
//   +0 x1, +2 y1, +4 x2, +6 y2, +8 klavesa, +10 klavesa2, +12 ukazatel na
//   tabulku textu, +16 index, +18 ukazatel na kurzor (WORD), +22 barva/priznak
#define word_1A09FE  (*(int16_t *)(winRecs_1A09FE + 0))
#define word_1A0A00  (*(int16_t *)(winRecs_1A09FE + 2))
#define word_1A0A02  (*(int16_t *)(winRecs_1A09FE + 4))
#define word_1A0A04  (*(int16_t *)(winRecs_1A09FE + 6))
#define word_1A0A06  (*(int16_t *)(winRecs_1A09FE + 8))
#define word_1A0A08  (*(int16_t *)(winRecs_1A09FE + 10))
#define dword_1A0A0A (*(int *)(winRecs_1A09FE + 12))
#define word_1A0A0E  (*(int16_t *)(winRecs_1A09FE + 16))
#define dword_1A0A10 (*(int *)(winRecs_1A09FE + 18))
#define byte_1A0A14  ((char *)(winRecs_1A09FE + 22))
extern int (*dword_1A11B0)(void);
extern int (*dword_1A11BC)(void);
// Souvisly blok 0x1A125C..0x1A1274 (vlna 66) - prvnich 8 B je barevna rampa
// fontu, kterou cte SetFontStyle_120BB5; zbytek je tabulka ukazatelu z vlny 58.
#define byte_1A125C ((char *)(colorBlock_1A125C + 0))
#define byte_1A125D (colorBlock_1A125C[1])
#define byte_1A125E (colorBlock_1A125C[2])
#define byte_1A125F (colorBlock_1A125C[3])
// PORT (vlna 58): 0x1A1260..0x1A1274 je JEDNO pole 5 ukazatelu na sprite.
// NewGameScreen_CCA1C do nej PISE pres `dword_1A1260[1..4]` (asm: `mov dword_199260[edi],
// eax`, edi = 4,8,12,16), sub_CCC3D z nej CTE pres `dword_1A1264[index]`.
// V portu to byly dva ruzne ctyrbajtove objekty - zapis pretekl a cteni vracelo
// nuly. Stejna trida i u 1A12D4, 1A12FC a 1A1310 nize.
#define dword_1A1260 ((int *)(colorBlock_1A125C + 4))
#define dword_1A1264 (dword_1A1260 + 1)
// Tabulka retezcu GALAXY AGE - 3 polozky (vlna 65). Sousedni globaly, do kterych sub_CCE2E indexuje `dword_1A1274[kurzor]`.
#define dword_1A1278 (dword_1A1274[1])
#define dword_1A127C (dword_1A1274[2])
// Tabulka retezcu TECH LEVEL - 3 polozky (vlna 65). Sousedni globaly, do kterych sub_CCE2E indexuje `dword_1A1280[kurzor]`.
#define dword_1A1284 (dword_1A1280[1])
#define dword_1A1288 (dword_1A1280[2])
// Tabulka retezcu PLAYERS - 7 polozek (vlna 65). Sousedni globaly, do kterych sub_CCE2E indexuje `dword_1A128C[kurzor]`.
#define dword_1A1290 (dword_1A128C[1])
#define dword_1A1294 (dword_1A128C[2])
#define dword_1A1298 (dword_1A128C[3])
#define dword_1A129C (dword_1A128C[4])
#define dword_1A12A0 (dword_1A128C[5])
#define dword_1A12A4 (dword_1A128C[6])
// PORT (vlna 26 pokr. 57): 1bajtovy placeholder, do ktereho ale
// `DrawNewGameScreen_CC81C` sprintf-uje retezce ("Piccola", "Media", "%sen").
// Vzdalenost k dalsimu symbolu 0x1A12BC - 0x1A12A8 = 20 B.
// 0x1A12D4..0x1A12EC: 6 ukazatelu (zapis dword_1A12D4[0] a [1..5], cteni
// dword_1A12D8[index]) - viz komentar u dword_1A1260.
#define dword_1A12D8 (dword_1A12D4 + 1)
// Tabulka retezcu DIFFICULTY - 5 polozek (0x1A12EC..0x1A1300), vlna 65.
// Blok pokracuje az k 0x1A1310, protoze na 0x1A12FC zacina druhy pohled
// (`dword_1A12FC`), do ktereho pise NewGameScreen_CCA1C - proto jeden spolecny blok.
#define dword_1A12F0 (dword_1A12EC[1])
#define dword_1A12F4 (dword_1A12EC[2])
#define dword_1A12F8 (dword_1A12EC[3])
#define dword_1A12FC (dword_1A12EC + 4) /* vlna 65: pohled do tehoz bloku */
#define dword_1A1300 (dword_1A12EC + 5)
// 0x1A1310..0x1A133C: dva prekryvajici se useky jednoho bloku. NewGameScreen_CCA1C pise
// dword_1A1310[1..7] (posledni zapis uz padne na 0x1A132C!) a dword_1A132C[1..3];
// sub_CCC3D cte dword_1A1314[index] a dword_1A1330[index]. IDA orezala
// dword_1A1314 na [6] jen proto, ze na 0x1A132C nasel dalsi jmeno.
#define dword_1A1314 (dword_1A1310 + 1)
#define dword_1A132C (dword_1A1310 + 7)
#define dword_1A1330 (dword_1A1310 + 8)
extern int (*dword_1A722C[2])(void);
extern type_text_glyph *dword_1ACEFC; // wave 23b: real pointer-holder, see orion_data.c
extern type_text_font *dword_1ACF00;
extern type_text_glyph *dword_1ACF04;
extern type_text_line *dword_1ACF08;
extern type_text_save *dword_1ACF0C;
extern type_text_glyph *dword_1ACF10;
extern type_text_fmt *fmtTextState_1ACF14;
extern int (*dword_1ACF70)(_DWORD, _DWORD, _DWORD);
extern struct DosDta fileSizeInfo_1AD828; /* PORT: DTA pro FINDFIRST, viz orion_data.c */
#define dword_1AE0A8 dword_1AE0A4[1] /* PORT: prvek [1] tehoz pole, viz orion_data.c */
// VLNA 12: tabulka zvukovych slotu - jeden souvisly blok 1320 B, puvodni
// IDA symboly jsou PREKRYVY do nej (viz komentar v orion_data.c). Makra
// zachovavaji vsechny dekompilovane vyrazy (dword_1AE0B4[10*slot] apod.)
// beze zmeny, ale zapisy uz nesahaji mimo pamet.
#define dword_1AE0AC ((int *)(soundSlots_1AE0AC + 0x00))
#define dword_1AE0B0 ((int *)(soundSlots_1AE0AC + 0x04))
#define dword_1AE0B4 ((int *)(soundSlots_1AE0AC + 0x08))
#define byte_1AE0B8  ((char *)(soundSlots_1AE0AC + 0x0C))
#define dword_1AE0C8 ((int *)(soundSlots_1AE0AC + 0x1C))
#define dword_1AE0CC ((int *)(soundSlots_1AE0AC + 0x20))
#define dword_1AE0D0 ((int *)(soundSlots_1AE0AC + 0x24))
#define dword_1AE0D8 (*(int *)(soundSlots_1AE0AC + 0x2C))
#define dword_1AE0F8 (*(int *)(soundSlots_1AE0AC + 0x4C))
#define byte_1B071C (byte_1B071B + 1)
#define byte_1B071D (byte_1B071B + 2)
#define byte_1B071E (byte_1B071B + 3)
extern int (*autoFunction_1B0840)(void);
extern int (*savedAutoFunction_1B0844)(void);
// Font data block - see fontBlock_1B3E7C in orion_data.c (wave 20).
#define byte_1B3E7C ((char *)(fontBlock_1B3E7C + 0))
#define fontHeight_1B3E82 (*(int *)(fontBlock_1B3E7C + 6))
#define fontEffect_1B3E86 (*(int16_t *)(fontBlock_1B3E7C + 10))
#define fontColors1_1B3E88 ((char *)(fontBlock_1B3E7C + 12))
#define fontColors2_1B3E90 ((char *)(fontBlock_1B3E7C + 20))
#define fontColors3_1B3E98 ((char *)(fontBlock_1B3E7C + 28))
#define word_1B3EA0 (*(int16_t *)(fontBlock_1B3E7C + 36))
#define fontLineSpacing_1B3EA2 (*(int16_t *)(fontBlock_1B3E7C + 38))
#define word_1B3EA4 (*(int16_t *)(fontBlock_1B3E7C + 40))
#define fontCharSpacing_1B3EA6 (*(int16_t *)(fontBlock_1B3E7C + 42))
#define byte_1B3EA8 ((char *)(fontBlock_1B3E7C + 44))
#define byte_1B3EC8 (*(char *)(fontBlock_1B3E7C + 76))
#define byte_1B3ED5 (*(char *)(fontBlock_1B3E7C + 89))
#define dword_1B3FA8 ((int *)(fontBlock_1B3E7C + 300))
#define word_1B43A8 ((int16_t *)(fontBlock_1B3E7C + 1324))
#define word_1B43B8 ((int16_t *)(fontBlock_1B3E7C + 1340))
#define word_1B43BC (*(int16_t *)(fontBlock_1B3E7C + 1344))
#define word_1B43C8 ((int16_t *)(fontBlock_1B3E7C + 1356))
#define byte_1B43D8 ((char *)(fontBlock_1B3E7C + 1372))
#define byte_1B43F8 ((char *)(fontBlock_1B3E7C + 1404))
#define dword_1B49D8 ((int *)(fontBlock_1B3E7C + 2908))
// unk_1B5030/unk_1B5418 odstraneno - IDA false-positive z konstant 1790000/1791000 (vlna 10)
extern int (*dword_1B9208)(_DWORD, _DWORD, _DWORD, _DWORD);
extern int (*dword_1B920C)(_DWORD);
extern int (*dword_1B9210)(_DWORD);
// VLNA 89: 0x1BA318..0x1BA357 je jeden souvisly blok 16 zaznamu po 4 B.
// Makra jsou lvalue, takze `byte_1BA319[4 * j]` funguje dal beze zmeny.
#define byte_1BA319 (byte_1BA318 + 1)
#define byte_1BA31A (byte_1BA318 + 2)
#define byte_1BA31B (byte_1BA318 + 3)
extern char* byte_1BB359;
extern char* byte_1BB35A;
extern char* byte_1BB35B;
// VLNA 89: 0x1BB758..0x1BB87F je jeden souvisly 296bajtovy blok (setridena
// tabulka indexu palety). byte_1BB759 je +1, unk_1BB857 je +255 (koncova
// zaslepka). Makra jsou lvalue, takze existujici indexovani funguje dal.
#define byte_1BB759 (byte_1BB758 + 1)
#define unk_1BB857  (byte_1BB758[255])
extern int (*dword_1BB888)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD);
extern int (*dword_1BB88C)(void);
extern int (*dword_1BB894)(void);
extern int (*dword_1BB898)(_DWORD);
extern int (*dword_1BB89C)(void);
extern int (*dword_1BB8A0)(_DWORD);
extern int (*dword_1BB8A4)(_DWORD);
extern int (*dword_1BB8A8)(_DWORD);
// REGS union buffer - see regsBlock_1BB8E0 in orion_data.c (wave 19).
#define dword_1BB8E0 regsBlock_1BB8E0[0]
#define dword_1BB8E4 regsBlock_1BB8E0[1]
#define dword_1BB8E8 regsBlock_1BB8E0[2]
#define dword_1BB8EC regsBlock_1BB8E0[3]
#define dword_1BB8F4 regsBlock_1BB8E0[5]
// Overlay 0x1BB910..0x1BBA13 (65 ints): the original is ONE contiguous array.
// videoPage_1BB910[0] is the screen/framebuffer pointer AND element 0 of a 65-entry
// colour/plane lookup table; dword_1BB914 aliases &table[1] (0x1BB914). Code
// like `dword_1BB914[k] = videoPage_1BB910[k]` (orion_part_20.c) relies on that
// adjacency (it is really table[k+1] = table[k] propagation). Splitting them
// into separate globals made videoPage_1BB910[k>0] read/write out of bounds and
// corrupt neighbours (observed: the framebuffer pointer in [0] getting zeroed).
// VLNA 89: [66] misto [65] - polozka 65 (0x1BBA14) je dword_1BBA14, koncova
// zaslepka tabulky kosu, kterou sub_1338C9 cte jako dword_1BB914[64].
#define videoPage_1BB910 screenPtrs_1BB910
#define dword_1BB914 (screenPtrs_1BB910 + 1)
#define dword_1BBA14 (screenPtrs_1BB910[65])
// VLNA 12: cache LBX hlavicky - jeden souvisly blok, puvodni IDA symboly
// jsou prekryvy (viz komentar v orion_data.c).
#define unk_1BBA6A   (*(int32_t *)(lbxHeader_1BBA6A + 0x0))
#define drawPageId_1BBA6B  (*(char *)(lbxHeader_1BBA6A + 0x1))
#define unk_1BBA6C   (*(uint8_t *)(lbxHeader_1BBA6A + 0x2))
#define word_1BBA6E  (*(int16_t *)(lbxHeader_1BBA6A + 0x4))
#define dword_1BBA74 ((int *)(lbxHeader_1BBA6A + 0x0A))
#define dword_1BBA78 ((int *)(lbxHeader_1BBA6A + 0x0E))
extern struct DosFarPointer savedKeyboardVector_1BC2DC; // puvodni INT 9 vektor (offset+segment), viz orion_part_20.c
/* PORT (vlna 92): 256bajtova PREVODNI TABULKA BAREV ("gray scale"), kterou
   `sub_133D16` plni smyckou `for (i=0;i<256;++i) byte[i]=i;` a cte ji kazdy
   sprite blit (`byte_1BC79C[pixel]`). V portu to byl JEDNOBAJTOVY objekt
   (+ duplicitni `int byte_1BC79C;` v link_stubs.c), takze to plneni prepsalo
   ~252 bajtu sousednich globalu - podle toho, co tam linker zrovna dal.
   Odtud "Memory Corruption!" ze `GetShipOwner_77FF5` (kontrola seznamu lodi).
   V asm dumpu je blok 0x1B479C..0x1B489B (dalsi symbol je byte_1B489B),
   uvnitr nej ma IDA jeste tri jednotlive bajty - ty jsou ted makra do pole. */
#define byte_1BC79E byte_1BC79C[2]
#define byte_1BC79F byte_1BC79C[3]
#define byte_1BC7A0 byte_1BC79C[4]
/* vlna 130: jedna tabulka 256 zaznamu po 12 B - viz orion_data.c */
#define dword_1BD352 ((int *)blok_1BD352)
#define word_1BD356  ((int16_t *)(blok_1BD352 + 4))
#define word_1BD358  ((int16_t *)(blok_1BD352 + 6))
#define byte_1BD35A  (blok_1BD352 + 8)
#define byte_1BD35B  (blok_1BD352 + 9)
#define byte_1BD35C  (blok_1BD352 + 10)
#define byte_1BD35D  (blok_1BD352 + 11)
#define byte_1BD35E  (blok_1BD352 + 12)
#define byte_1BD35F  (blok_1BD352 + 13)
#define word_1BDF54 (word_1BDF52 + 1)
#define word_1BDF56 (word_1BDF52 + 2)
/* vlna 133: jeden blok 512 zaznamu po 4 B - viz orion_data.c */
#define unk_1BE354  (blok_1BE354[0])
#define byte_1BE355 (blok_1BE354 + 1)
#define byte_1BE356 (blok_1BE354 + 2)
#define byte_1BE357 (blok_1BE354 + 3)
extern int (*dword_1BF388)(_DWORD, _DWORD, _DWORD, _DWORD);
extern int (*dword_1C0990)(_DWORD, _DWORD, _DWORD, _DWORD);
extern int (*dword_1C3C30)(_DWORD);
extern int (*dword_1C3C34)(_DWORD);
extern int (*dword_1C3C38)(_DWORD);
extern int (*dword_1C3C3C)(_DWORD);
extern int (*dword_1C3C68)(_DWORD, _DWORD, _DWORD);
extern int (*dword_1C9830)(_DWORD);

/* ==== osirele symboly: adresa je nekde pouzita (napr. jako cil skoku,
   ukazatel v datech, nebo volani), ale Hex-Rays pro ni negeneroval
   zadnou deklaraci ani telo - typicky adresy uvnitr staticky
   linkovane knihovny nebo prekryvajicich se segmentu. ==== */
extern int nullsub_1();
extern int nullsub_10();
extern int nullsub_11();
extern int nullsub_12();
extern int nullsub_13();
extern int nullsub_14();
extern int nullsub_15();
extern int nullsub_16();
extern int nullsub_17();
extern int nullsub_18();
extern int nullsub_19();
extern int nullsub_2();
extern int nullsub_21();
extern int nullsub_22();
extern int nullsub_3();
extern int nullsub_4();
extern int nullsub_5();
extern int nullsub_6();
extern int nullsub_7();
extern int nullsub_8();
extern int nullsub_9();
// PORT (wave 23b): NOT a function - IDA misread the plain integer constant
// 0x10000 (65536, a VESA 64KB bank size) as a call target because it happens
// to fall inside the loaded image's address range, same false-positive class
// as the earlier "0x64000 -> &loc_63FFB+5" PoolAlloc size (see GameMain_10057
// wave 06) and loc_20000/0x30000/0x40000 below (sub_125814 wave 21 comment).
// All ~90 call sites use it purely as a value (`(int)sub_10000`, never
// `sub_10000()`), so a real int constant fixes every site at once - and,
// unlike a #define, still allows the two `&sub_10000` sites (orion_data.c,
// storing it as a placeholder/never-called function pointer) to compile.
extern const int sub_10000;
extern int sub_1279A();
extern int sub_13F949();
extern int sub_13F94E();
extern int sub_13FBB5();
extern int sub_13FD4B();
extern int sub_149950();
extern int sub_1499C0();
extern int sub_149B10();
extern int sub_149B30();
extern int sub_149BB0();
extern int sub_149C40();
extern int sub_15C7F0();
extern int sub_164DA0();
extern int sub_1655B0();
/* sub_166830 declared above (wave 25q) */
/* sub_167040 declared above (wave 25q) */
/* sub_167190 declared above (wave 25q) */
extern int sub_702E5();
extern int sub_772BF();
extern int sub_77433();
extern int sub_8139F();
extern int SetGalaxySize_8CF09();
extern int sub_A162D();
extern int sub_A5EBC(int a1, int a2, int16_t a3);
extern int sub_B3E75();
extern int16_t sub_C5B5F(int a1);   /* wave 176: thunk to ShowMessage_77423 */
extern _UNKNOWN dword_184532;
extern _UNKNOWN dword_184536;
extern _UNKNOWN loc_110177;
extern _UNKNOWN loc_168636;
extern _UNKNOWN loc_90139;
extern _UNKNOWN loc_93D66;
extern _UNKNOWN loc_A0020;
extern _UNKNOWN loc_E0000;
extern _UNKNOWN loc_E40C7;
#define unk_183CEB (*word_183CEB)
#define unk_199A12 (*byte_199A12)
/* vlna 73: unk_19B772 == word_19B772, samostatny symbol zrusen */
#define unk_19C048 (*word_19C048)
/* vlna 73: unk_19C348 == byte_19C348, samostatny symbol zrusen */
// vlna 58: TENTYZ objekt jako byte_19C6F8 (nazvy ras v zaznamu Hall of
// Fame). sub_9FC27 z nej pri prestavbe zaznamu CTE (`&unk_19C6F8 + v8`),
// zatimco ResetHallOfFame_9F540 do nej PISE pres byte_19C6F8 - jako dva ruzne objekty
// se cetly prazdne retezce, takze sloupec ras zustal prazdny.
#define unk_19C6F8 (*byte_19C6F8)
// vlna 58: TENTYZ objekt jako byte_19C7C6 (dve jmena IDA pro jednu adresu).
#define unk_19C7C6 (*byte_19C7C6)
#define unk_19DA6C (*byte_19DA6C)
#define turnMessages_1AA414 (*byte_1AA414)
#define unk_1AAED5 (*byte_1AAED5)
#define unk_1AD404 (*byte_1AD404)
#define unk_1AD418 (*byte_1AD418)
#define unk_1AD454 (*byte_1AD454)
#define unk_1AD494 (*byte_1AD494)
#define unk_1AE054 (*byte_1AE054)
// PORT (vlna 26 pokr. 54): `unk_1AE5D4` a `word_1AE5D4` jsou V ORIGINALE
// TENTYZ SYMBOL (IDA ho na ruznych mistech pojmenovala jednou jako pole slov,
// jednou jako `_UNKNOWN`). V portu z toho vznikly DVA RUZNE objekty:
// `word_1AE5D4[2086]` (= 4172 B, do nej se nacita SOUND.LBX pres
// `OpenStreamFile_13AD33`) a ctyrbajtovy stub `unk_1AE5D4` v link_stubs.c. Zvukove
// efekty se hledaly PRES TEN STUB (`sub_13AFD2(&unk_1AE5D4, id)` cte
// `*(_DWORD *)(base + 8*id + 16)`), takze vracely 0 a nic nehralo - a
// `CloseStreamFile_13AE74(&unk_1AE5D4)` navic delal `memset(base, 0, 4172)`, tedy
// prepisoval 4168 bajtu sousednich globalu.
// Prekryv makrem, at obe jmena ukazuji na tentyz blok.
#define unk_1AE5D4 (*(uint8_t *)word_1AE5D4)
#define unk_1BB8C4 (*byte_1BB8C4)
#define unk_1C95D8 (*word_1C95D8)

/* ==== ruzne pojmenovane FLIRT-rozpoznane knihovni symboly ==== */
extern void* nmalloc(unsigned int);
extern int nfree(unsigned int);
extern void _no_support_loaded(void);

#include "orion_dseg.h"   /* wave 180 */
/* 1.50 126D2B, 126D56, 126DA1, 126F7B, 126FA6, 126FF4, 12726F, 12729A, 1272E5, 1281AC, 1281D7, 128225: the last LBX
   name moved from a 16 byte buffer to 261 bytes at 1E068E, the names returned by sub_1EC7CF can be longer */
#define LBX_LAST_NAME (g_orion150 ? (char *)Hook150_Ecode(0x1E068E) : (char *)unk_1BC270)
#include "orion_cseg.h"   /* wave 182 */
#include "orion_blocks.h"   /* wave 179 */
#include "../game150/orion150_hooks.h"   /* wave 185 */

/* the original passes 32-bit values, a text often as an int: on x64 the upper half of a value on the stack
   is garbage - these read every value as 32 bits */
int PortSprintf32(char *out, const char *fmt, ...);
int PortVsprintf32(char *out, const char *fmt, va_list ap);
#define sprintf PortSprintf32
#define vsprintf PortVsprintf32

#ifdef __cplusplus
}
#endif

#endif
