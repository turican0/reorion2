#include <stdarg.h>
#include "orion_common.h"

/* startup, settings, save/load, new game, turn processing (0x10057 - 0x149D5) */

//----- (00010057) --------------------------------------------------------
void GameMain_10057(int argc, char** argv, int16_t *a3)
{
  int v4; // eax
  _BYTE v5[32]; // [esp+6Ch] [ebp+3Eh] BYREF
  char v6[16]; // [esp+9Ch] [ebp+6Eh] BYREF

  PortDebug_Checkpoint("GameMain_10057.enter", argc);
  lastScreen_199F19 = -1;
  byte_199F36 = 1;
  word_1999EC = 1;
  word_1999EA = 20;
  word_1999EE = 20;
  byte_19A006 = -1;
  if ( g_orion150 )
    byte_19A006 = Hook150_MonstersSetting();   /* 1.50 1009B call sub_1E0824: the config value first */
  ParseCommandLine_107E6(argc, argv);   /* 1009B: eax = argc (movsx var_B0) */
  if ( g_orion150 )
    sub_1E6B83(0);   /* 1E0836: the switches back into the config */
  PortDebug_Checkpoint("GameMain.after_ParseCmdLine", 0);
  ServiceAudioTick_FE8BE(0, 0, 0, a3);   /* 100A0: registers are leftovers, result unused */
  PortDebug_Checkpoint("GameMain.after_FE8BE", 0);
  MarkMemPoolReady_110B34();
  PortDebug_Checkpoint("GameMain.after_MarkPoolReady", 0);
  dword_19916C = PoolAlloc_110B89(0x64000);
  PortDebug_Checkpoint("GameMain.pool64000.done", dword_19916C != 0);
  v4 = FindMoxSetPath_1114D7(aMoxSet, v5);
  PortDebug_Checkpoint("nastaveni.mox_set_nalezen", v4);
  if ( v4 )
  {
    LoadSettingsFile_11C39(v4);
    PortDebug_Checkpoint("nastaveni.hudba_199BEF", (uint8_t)optMusic_199BEF);
    PortDebug_Checkpoint("nastaveni.zvuk_199BED", (uint8_t)optSoundFx_199BED);
    if ( word_199CBE != 130 )
      LoadOrResetSettings_12227();
  }
  else
  {
    InitDefaultSettings_127E1();
  }
  LoadLanguageSetting_10C2F();
  GetFontsLbxName_7AA33(v6);
  SelectResourceModule_111959(dword_19916C);
  PortDebug_Checkpoint("GameMain.beforeRunGame", 0);
  RunGameAndExit_113D47(4, v6);

  // =================== OCAS GameMain_10057 (vlna 15) ===================
  // Vse za timto bodem IDA ZAHODILA jako nedosazitelne kvuli spatnemu
  // na CalibrateCpuTick_132AA4 (selhana dekompilace, viz vlna
  // 13). RunGameAndExit_113D47 se ale VRACI a GameMain pokracuje:
  // doinicializuje, prehraje intro (PlayIntro_24ED3 = MicroProse/SimTex loga),
  // spusti hlavni menu smycku (MainGameLoop_1049B) a na konci vypise lokalizovane
  // "Thanks for playing" a ukonci hru (ExitWithMessage_126487 = noreturn). Bez tohoto
  // ocasu se GameMain hned vratil do main() a hra "skoncila".
  // Rekonstruovano z ref/GameMain_10057.orig.asm.txt (kompletni
  // disassembling z bezici hry). Registrove argumenty overeny DUMPREGS.
  // Adresy kodu = IDA+0x224000, data = IDA+0x216000.
  {
    // Lokalizovane retezce (language_199CAE = jazyk: 0=EN,1=DE,2=FR,3=ES,4=IT).
    // Puvodne kopirovane rep-movs ze switche do bufferu (0x1780a1.., 0x1781b5..),
    // presny obsah nacten DUMPMEM z originalu.
    static const char *const kLoadingMsg[5] = {
      "Loading Master of Orion II, please wait....",
      "Master of Orion II wird geladen, bitte warten....",
      "Chargement de Master of Orion II en cours, veuillez patienter....",
      "Cargando Master of Orion II, espera, por favor...",
      "Caricamento di Master of Orion II. Attendere, prego..." };
    static const char *const kThanksMsg[5] = {
      "Thanks for playing Master of Orion ][",
      "Danke, da\x9f Sie Master of Orion II gew\x84" "hlt haben.",
      "Merci de jouer \x85 Master of Orion II",
      "Gracias por jugar con Master of Orion II",
      "Grazie per aver giocato a Master of Orion II !" };
    _BYTE *resBuf;            // navratova hodnota AllocGameTables_10CB5 (buffer intra)
    char loadingBuf[80];      // [ebp-0x26] - pracovni buffer hlasky "Loading"
    char thanksBuf[80];       // byte_199F3C - buffer zaverecne hlasky
    char saveNameBuf[16];     // [ebp+0x5e] - rozresena cesta save10.gam
    int16_t menuBuf[128];     // [ebp+0x7e] - pracovni/zpravovy buffer menu (a6)
    unsigned int lang;

    CheckGameFiles_10A72();                              // 01010A
    PortDebug_Checkpoint("tail.after_10A72", 0);
    sub_11919E((int)ServiceAudioTick_FE8BE);               // 010119 (eax=&ServiceAudioTick_FE8BE)
    LoadPalette_1205E6(5, 0, 255);                    // 010125 (eax=5,edx=0,ebx=0xFF)
    if ( g_orion150 )
      Hook150_VideoReady();                   // 1.50 010125: call sub_1E2BDA
    PortDebug_Checkpoint("tail.after_1205E6", 0);
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);          // 010134 (eax=defaultMouseList_17CF00,edx=1)
    sub_123387(2);                            // 01013E
    gameMode_199F3A = 0;                          // 010143
    ApplySoundSettings_7A06C();                              // 01014A
    PortDebug_Checkpoint("tail.before_10CB5", 0);
    resBuf = AllocGameTables_10CB5(16, 1);                // 01014F (eax=0x10,edx=1)
    byte_19A005 = 1;                          // 010154
    // DOCASNE (ladeni vlny 15): intro PlayIntro_24ED3 zatim pada v grafickem
    // pipeline (dalsi mis-sized buffery) - preskoceni pres env REORION2_SKIPINTRO
    // dovoluje otestovat menu. Bez env se chova jako original (intro bezi).
    if ( getenv("REORION2_SKIPINTRO") )
      byte_19A004 = 1;
    if ( !byte_19A004 )                       // 01015B (default: byte_19A004==0)
    {
      PortDebug_Checkpoint("tail.before_intro", 0);
      PlayIntro_24ED3((int16_t *)resBuf);           // 010164 (a1 = navrat AllocGameTables_10CB5) -> INTRO
      PortDebug_Checkpoint("tail.after_intro", 0);
      sub_11919E((int)ServiceAudioTick_FE8BE);             // 010173
      LoadPalette_1205E6(5, 0, 255);                  // 01017F
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);        // 01018E
    }
    PortDebug_Checkpoint("tail.before_2484F", (uint8_t)optMusic_199BEF);
    PlayRandomMapMusic_2484F();                              // 010193
    PortDebug_Checkpoint("tail.after_2484F", 0);
    ServiceAudioTick_FE8BE(0, 0, 0, 0);                    // 010198 (registers are leftovers)
    PortDebug_Checkpoint("tail.after_FE8BE", 0);
    IsMemPoolReady_110B5C();                  // 01019D
    if ( fixedRandomSeed_19327C )                       // 0101A2
      SetRandomSeed_124820(fixedRandomSeed_19327C);               // 0101B0
    else
      RandomizeSeedFromTime_124878();                           // 0101B7
    PortDebug_Checkpoint("tail.after_124878", 0);
    byte_199F05 = 0;                          // 0101BC
    sub_124B65();                             // 0101D5 (ebx/edx/ecx/edi telo ignoruje)
    PortDebug_Checkpoint("tail.after_124B65", 0);
    byte_199F34 = 0x75;                       // 0101DF
    PortDebug_Checkpoint("tail.before_8E5C5", 0);
    resBuf = (_BYTE *)BuildColorRamp_8E5C5(4, 0xD3, 0xDC);   // 0101E6 (eax=4; edx=0xD3, ebx=0xDC set at 0x101C3 before sub_124B65) - colour ramp
    SetFontStyle_120BB5(4, (int)resBuf);               // 0101F9 (cte 8 bajtu z bufferu)
    SetPageOff_124D41();                             // 0101FE
    PortDebug_Checkpoint("tail.before_switch1", (uint8_t)language_199CAE);

    // switch1 (010203): lokalizovana hlaska "Loading..." -> Print_1212B3
    lang = (unsigned int)(uint8_t)language_199CAE <= 4u ? (uint8_t)language_199CAE : 0u;
    strcpy(loadingBuf, kLoadingMsg[lang]);
    Print_1212B3(5, 10, (int)loadingBuf);       // 010271 (eax=5,edx=0xa,ebx=&buf)
    PortDebug_Checkpoint("tail.after_1212B3", 0);

    ServiceAudioTick_FE8BE(0, 0, 0, 0);                    // 010276
    PortDebug_Checkpoint("tail.after_FE8BE2", 0);
    TogglePages_124ECB();                             // 01027B
    PortDebug_Checkpoint("tail.after_124ECB", 0);
    sub_13174(0, 0, menuBuf);                 // 010280 (a3=buffer)
    PortDebug_Checkpoint("tail.after_13174", (uint8_t)language_199CAE); // vlna 59: hlida poskozeni jazyka
    LoadHStrings_7A816();                              // 010285
    LoadRStrings_FECDA();                              // 01028A
    LoadEStrings_CDF65(0, 0, 0);                       // 01028F
    ServiceAudioTick_FE8BE(0, 0, 0, 0);                    // 010294
    PortDebug_Checkpoint("tail.after_294", 0);

    // 010299: argv[1] -> textBuffer_18FF78 (a text buffer in dseg)
    if ( argc < 2 )
      *(char *)&textBuffer_18FF78 = 0;
    else
      strcpy((char *)&textBuffer_18FF78, argv[1]);

    // Vyber pocatecniho herniho stavu (currentScreen_199A08) - 0102BD..010360.
    if ( byte_19A007 )
    {
      // 0102C6: debug switch only; sub_1202D ignores its eax and returns 0
      if ( sub_1202D() )
      {
        InitNewGame_12479_131((uint8_t)difficulty_199CB0, (uint8_t)galaxySize_199CB2,   /* 1.50 1030F: not hooked */
                     (uint8_t)galaxyAge_199CB3, (uint8_t)optNumPlayers_199CB1,
                     (uint8_t)byte_199CB4, (uint8_t)byte_199CB5);
        currentScreen_199A08 = 0x27;
      }
      else
      {
        currentScreen_199A08 = 10;
      }
    }
    else if ( *(char *)&textBuffer_18FF78 == 'q'
              && FindMoxSetPath_1114D7("save10.gam", saveNameBuf) )
    {
      // Rychle nacteni savu z prikazove radky (nedefaultni).
      LoadGame_10E2F(9, 0, 0, 0);
      if ( gameMode_199F3A == 1 )
        currentScreen_199A08 = 17;
    }
    else
    {
      currentScreen_199A08 = 10;   // <<< NORMALNI START: hlavni menu (MainMenuScreen_816F2)
    }

    nullsub_3(0);                             // 010360
    // PORT (ladeni, vlna 58): REORION2_STATE=<cislo> presadi pocatecni herni
    // stav (currentScreen_199A08) a obejde tim rucni proklikani menu. Synteticky klik
    // se do hry nedostane (vlna 53), takze bez tohohle prepinace nejde stavy
    // za menu vubec automatizovane testovat. 13 = NEW GAME (sub_CD435),
    // 14 = HALL OF FAME (HallOfFameScreen_9F286), 15 = LOAD GAME, 7 = QUIT.
    // REORION2_STATE2 nastavi navratovy stav `returnScreen_199A10` - tlacitka menu ho
    // plni spolu s `currentScreen_199A08` (napr. HALL OF FAME dela 14 + 10), a bez nej
    // se obrazovka chova jinak nez pri skutecnem kliknuti.
    {
      int envState = PortDebug_EnvInt("REORION2_STATE", -1);
      if ( envState >= 0 )
        currentScreen_199A08 = (int16_t)envState;
      envState = PortDebug_EnvInt("REORION2_STATE2", -1);
      if ( envState >= 0 )
        returnScreen_199A10 = (int16_t)envState;
    }
    /* TOOL (wave 184): REORION2_GAMEPLAY_FROM=<n> - the run dir holds save n as SAVE10.GAM,
       written by the autosave of TURN (AutoSave_13822, before the turn is processed): load it
       as the `q` argument does and run that TURN with the replay skipped to the save */
    if ( PortGr_FromSave() )
    {
      if ( FindMoxSetPath_1114D7("save10.gam", saveNameBuf) )
        LoadGame_10E2F(9, 0, 0, 0);
      currentScreen_199A08 = 12;
      returnScreen_199A10 = 0;
      PortGr_StartFrom();
    }
    PortDebug_Checkpoint("GameMain.beforeMenu", currentScreen_199A08);
    MainGameLoop_1049B(0, 0, 0, 0, 0, (char *)menuBuf);   // <<< HLAVNI MENU/HERNI SMYCKA
    PortDebug_Checkpoint("GameMain.afterMenu", 0);

    // switch2 (01036A): lokalizovane "Thanks for playing" + ukonceni hry.
    lang = (unsigned int)(uint8_t)language_199CAE <= 4u ? (uint8_t)language_199CAE : 0u;
    strcpy(thanksBuf, kThanksMsg[lang]);
    if ( g_orion150 )
      Hook150_Exit(thanksBuf, 1);             // 1.50 0103DA: call sub_16957E, a normal end
    ExitWithMessage_126487(thanksBuf, 0);                 // noreturn: printf + exit
  }
}
// 12479: using guessed type _DWORD InitNewGame_12479(_DWORD, _DWORD);
// 586D3: using guessed type int nullsub_3(_DWORD);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 19327C: using guessed type int fixedRandomSeed_19327C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19916C: using guessed type int dword_19916C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999EA: using guessed type int16_t word_1999EA;
// 1999EC: using guessed type int16_t word_1999EC;
// 1999EE: using guessed type int16_t word_1999EE;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199CAE: using guessed type char language_199CAE;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 199CB2: using guessed type char galaxySize_199CB2;
// 199CB3: using guessed type char galaxyAge_199CB3;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;
// 199CBE: using guessed type int16_t word_199CBE;
// 199F05: using guessed type char byte_199F05;
// 199F19: using guessed type char lastScreen_199F19;
// 199F34: using guessed type char byte_199F34;
// 199F36: using guessed type char byte_199F36;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A004: using guessed type char byte_19A004;
// 19A005: using guessed type char byte_19A005;
// 19A006: using guessed type char byte_19A006;
// 19A007: using guessed type char byte_19A007;


//----- (0001049B) --------------------------------------------------------
void MainGameLoop_1049B(int a1, int a2, int a3, int a4, int a5, char *a6)
{
  int v6; // esi
  int16_t v7; // kr02_2

  v6 = 0;
  while ( !v6 )
  {
    word_199A0E = 0;
    v7 = HIWORD(a1);
    a1 = (uint16_t)currentScreen_199A08;    switch ( currentScreen_199A08 )
    {
      case 0:
        MainScreen_86188(a6);
        lastScreen_199F19 = 0;
        break;
      case 1:
        ColonyScreen_C058A(a4, (int16_t *)a6);
        lastScreen_199F19 = 1;
        break;
      case 3:
        ShipDesignScreen_6B9B2(a3, a4, (int16_t *)a6);
        lastScreen_199F19 = 3;
        break;
      case 4:
        FleetsScreen_73980((uint16_t)currentScreen_199A08, (int16_t *)a6, 0);
        lastScreen_199F19 = 4;
        break;
      case 6:
        RacesScreen_10ACBA((int16_t *)a6);
        lastScreen_199F19 = 6;
        break;
      case 7:
        v6 = 1;
        break;
      case 8:
        LoadSaveScreen_8012F((uint16_t)currentScreen_199A08, a2);
        lastScreen_199F19 = 8;
        break;
      case 9:
        InfoScreen_106CAC((int16_t)a6);
        lastScreen_199F19 = 9;
        break;
      case 10:
        MainMenuScreen_816F2(a2, a3, a4, (int16_t *)a6);
        lastScreen_199F19 = 10;
        break;
      case 12:
        a1 = EndTurn_13870((uint16_t)currentScreen_199A08, a2, a3, a4, a5, (int16_t *)a6, 0);
        lastScreen_199F19 = 12;
        break;
      case 13:
        if ( gameMode_199F3A )
        {
          returnScreen_199A10 = 15;
          sub_CD435((int16_t *)a6);
        }
        else
        {
          // vlna 78: asm `call sub_CD435 / test ax, ax / jz loc_105F6` -
          // navratovou hodnotu IDA zahodila a `a1` zustalo NEINICIALIZOVANE,
          // takze se po vyberu rasy nepoznalo, jestli se ma zacit hra
          // (InitNewGame_12479) nebo se ma jit zpet do hlavniho menu (currentScreen_199A08=10).
          a1 = sub_CD435((int16_t *)a6);
          if ( (_WORD)a1 )
          {
            a3 = (uint8_t)optNumPlayers_199CB1;
            a4 = (uint8_t)galaxyAge_199CB3;
            a2 = (uint8_t)galaxySize_199CB2;
            // vlna 79: asm vola InitNewGame_12479 PRIMO (sub_169410 je artefakt IDA
            // v orion_part_26) a navratovou hodnotu nepouziva.
            InitNewGame_12479((uint8_t)difficulty_199CB0, (uint8_t)galaxySize_199CB2,
                     (uint8_t)galaxyAge_199CB3, (uint8_t)optNumPlayers_199CB1,
                     (uint8_t)byte_199CB4, (uint8_t)byte_199CB5);
          }
          else
          {
            currentScreen_199A08 = 10;
          }
        }
        lastScreen_199F19 = 13;
        break;
      case 14:
        HallOfFameScreen_9F286(-1, a2, a4, a3);
        currentScreen_199A08 = 10;
        lastScreen_199F19 = 14;
        break;
      case 15:
        NetLoadGameScreen_F4D99((int16_t *)a6);
        lastScreen_199F19 = 15;
        break;
      case 16:
        HumanPlayersScreen_628E2((int16_t *)a6);
        lastScreen_199F19 = 16;
        break;
      case 17:
        NetGameScreen_F3AE4((int16_t *)a6);
        lastScreen_199F19 = 17;
        break;
      case 18:
        a1 = nullsub_4((uint16_t)currentScreen_199A08);
        lastScreen_199F19 = 18;
        break;
      case 20:
        ColoniesScreen_C4562(a3, (int16_t *)a6, 0);
        lastScreen_199F19 = 20;
        break;
      case 21:
        LOBYTE(a1) = sub_FB7E5((int16_t *)a6);   /* 10658 test al, al */
        if ( (_BYTE)a1 )
          currentScreen_199A08 = 39;
        lastScreen_199F19 = 21;
        break;
      case 22:
        LOBYTE(a1) = sub_FAEDB((int16_t *)a6);
        goto LABEL_31;
      case 25:
        BuildListScreen_B4041(a4, (int16_t *)a6);
        lastScreen_199F19 = 25;
        break;
      case 28:
        ChooseStarOnMap_8AB6D();
        lastScreen_199F19 = 28;
        currentScreen_199A08 = returnScreen_199A10;
        break;
      case 29:
        LeadersScreen_94C1D((uint16_t)currentScreen_199A08, a4, (int16_t *)a6, 0);
        lastScreen_199F19 = 29;
        break;
      case 30:
        sub_8B2DE();
        lastScreen_199F19 = 30;
        break;
      case 31:
        a1 = sub_8A97A((int16_t *)a6);
        lastScreen_199F19 = 31;
        break;
      case 32:
        PlanetsScreen_9D252();
        lastScreen_199F19 = 32;
        break;
      case 33:
        a1 = ShowColonyBuilt_B9802(a2, a3, (int16_t *)a6);
        lastScreen_199F19 = 33;
        break;
      case 34:
        a1 = sub_8B7A5((int16_t *)a6);
        lastScreen_199F19 = 34;
        break;
      case 35:
        ScrapFreightersDialog_8B519();
        lastScreen_199F19 = 35;
        break;
      case 36:
        ChooseResearchScreen_10DBCE(a4, (int16_t *)a6);
        lastScreen_199F19 = 36;
        break;
      case 37:
        sub_FC470((uint16_t)currentScreen_199A08, a2, a4, a3);
        break;
      case 39:
        sub_8B956((int16_t *)a6);
        lastScreen_199F19 = 39;
        break;
      case 40:
        TurnSummaryScreen_10FB02();
        lastScreen_199F19 = 40;
        break;
      case 41:
        sub_FB27B((int16_t *)a6);
LABEL_31:
        if ( (_BYTE)a1 )
          currentScreen_199A08 = 39;
        lastScreen_199F19 = 22;
        break;
      case 43:
        sub_8BAB9((int16_t *)a6);
        lastScreen_199F19 = 43;
        break;
      default:
        HIWORD(a1) = v7;
        break;
    }
  }
}
// 79C1C: using guessed type int nullsub_4(_DWORD);
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A0E: using guessed type int16_t word_199A0E;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 199CB2: using guessed type char galaxySize_199CB2;
// 199CB3: using guessed type char galaxyAge_199CB3;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;
// 199F19: using guessed type char lastScreen_199F19;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (0001077D) --------------------------------------------------------
int TogglePagesWithAudio_1077D(int a1, int a2, int a3, int16_t *a4)
{
  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  return TogglePages_124ECB();
}


//----- (000107AF) --------------------------------------------------------
_DWORD *GetAutoFunction_107AF(_DWORD *result)
{
  *result = autoFunction_1B0840;
  return result;
}
// 1B0840: using guessed type int autoFunction_1B0840;


//----- (000107BA) --------------------------------------------------------
int SetAutoFunction_107BA(int *a1)
{
  int result; // eax

  result = *a1;
  autoFunction_1B0840 = result;
  return result;
}
// 1B0840: using guessed type int autoFunction_1B0840;


//----- (000107C2) --------------------------------------------------------
// PORT (wave 25l): callers pass the address of a plain 32-bit global
// (e.g. `&dword_1A11C0`, a "run once" callback slot) as `result`.
// `*result` dereferenced that address as a native (8-byte on x64)
// function pointer, reading 4 bytes of adjacent memory as the callee
// address's high half. The slot itself only ever holds a 32-bit stored
// address, so read/widen it explicitly instead.
int (**CallStoredFunction_107C2(int (**result)(void)))(void)
{
  uint32_t stored = *(uint32_t *)result;
  if ( stored )
    return (int (**)(void))(uintptr_t)((int (*)(void))(uintptr_t)stored)();
  return result;
}


//----- (000107CA) --------------------------------------------------------
int InitRandomSeed_107CA()
{
  IsMemPoolReady_110B5C();
  if ( fixedRandomSeed_19327C )
    return SetRandomSeed_124820(fixedRandomSeed_19327C);
  else
    return RandomizeSeedFromTime_124878();
}
// 19327C: using guessed type int fixedRandomSeed_19327C;


//----- (000107E6) --------------------------------------------------------
//
void ParseCommandLine_107E6(int argCount_a1, char** argValues_a2)
{
  int argIndex_v1;              // ecx - index prochazeneho argv[]
  int saveSlotNumber_v2;        // eax - cislo save slotu ze "SAVESET=N"
  int picksCount_v9;            // eax - z "PICKS=N", povoleny rozsah 10..14
  int planetsCount_v10;         // eax - z "PLANETS=N", povoleny rozsah 2..5
  _BYTE* gameFlagsTable_v11;    // [esp-Ch] [ebp-42h] - spolecna tabulka nastaveni (viz GetGameFlagsTable_F4B81)
  char messageBuffer_v15[46];   // [esp+8h] [ebp-2Eh] BYREF
  char currentArg_v17[80];      // [esp+58h] [ebp+22h] BYREF - aktualne zpracovavany argv[i]
  char nosavesPrefix_v18[12];   // [esp+A8h] [ebp+72h] BYREF
  char statsPrefix_v19[8];      // [esp+B4h] [ebp+7Eh] BYREF

  byte_19A007 = 0;
  byte_19A004 = 0;
  fixedRandomSeed_19327C = 0;
  byte_199F2A = 0;
  strcpy(nosavesPrefix_v18, "/nosaves=");
  word_1999E4 = 0;
  word_1999E0 = 0;
  argIndex_v1 = 0;
  strcpy(statsPrefix_v19, "/stats=");
  while ( 1 )
  {
    if ( (int16_t)argIndex_v1 >= argCount_a1 )
      return;
    strcpy(currentArg_v17, argValues_a2[argIndex_v1]);
    if ( strstr(currentArg_v17, aSaveset) )
      break;
    if ( !strstr(currentArg_v17, aMaps) )
    {
      if ( strstr(currentArg_v17, aSeed) )
      {
        fixedRandomSeed_19327C = sub_10A0E(aSeed, currentArg_v17);
      }
      else if ( strstr(currentArg_v17, aNolog) )
      {
        byte_1AB093 = 1;
      }
      else if ( !strstr(currentArg_v17, aNet)
             && !strstr(currentArg_v17, nosavesPrefix_v18)
             && !strstr(currentArg_v17, statsPrefix_v19)
             && !strstr(currentArg_v17, aQuickstart) )
      {
        // 1.50 109A9 jmp F4ACA..F4D09 (1.40 switches): the flag of a switch is the byte after its
        // string in dseg (FFh when given), a value switch keeps its number there
        MarkCheatPatternFlag_F4FD5(aNowh, currentArg_v17);
        MarkCheatPatternFlag_F4FD5(aNobh, currentArg_v17);
        MarkCheatPatternFlag_F4FD5(aNoorion, currentArg_v17);
        MarkCheatPatternFlag_F4FD5((char*)byte_178440, currentArg_v17);
        MarkCheatPatternFlag_F4FD5(aGoodstart, currentArg_v17);
        MarkCheatPatternFlag_F4FD5((char*)byte_178463, currentArg_v17);
        MarkCheatPatternFlag_F4FD5(aRichstart, currentArg_v17);
        MarkCheatPatternFlag_F4FD5(aNosplint, currentArg_v17);
        // GetGameFlagsTable_F4B81() je cisty getter (vraci porad stejnou globalni
        // adresu &unk_1784DD) - puvodni kod ho volal 2x zbytecne (v11 i v12 mely
        // vzdy stejnou hodnotu), takze staci jedno volani/jedna promenna.
        gameFlagsTable_v11 = (_BYTE*)GetGameFlagsTable_F4B81();
        MarkCheatPatternFlag_F4FD5((char*)(gameFlagsTable_v11 + 712), currentArg_v17);
        MarkCheatPatternFlag_F4FD5((char*)(gameFlagsTable_v11 + 721), currentArg_v17);
        MarkCheatPatternFlag_F4FD5((char*)(gameFlagsTable_v11 + 732), currentArg_v17);
        MarkCheatPatternFlag_F4FD5((char*)(gameFlagsTable_v11 + 610), currentArg_v17);
        MarkCheatPatternFlag_F4FD5((char*)(gameFlagsTable_v11 + 621), currentArg_v17);
        if ( MarkCheatPatternFlag_F4FD5(aPicks, currentArg_v17) )   /* F4C89 */
        {
          picksCount_v9 = sub_10A0E(aPicks, currentArg_v17);
          ((char *)aPicks)[sizeof(aPicks)] = picksCount_v9 >= 10 && picksCount_v9 < 15 ? picksCount_v9 : 10;
        }
        if ( MarkCheatPatternFlag_F4FD5(aPlanets, currentArg_v17) )   /* F4CC3 */
        {
          planetsCount_v10 = sub_10A0E(aPlanets, currentArg_v17);
          ((char *)aPlanets)[sizeof(aPlanets)] = planetsCount_v10 >= 1 && planetsCount_v10 < 6 ? planetsCount_v10 : 3;
        }
        if ( strstr(currentArg_v17, aSkipintro) )
        {
          byte_19A004 = 1;
        }
        else if ( strstr(currentArg_v17, aMonsters) )
        {
          byte_19A006 = sub_10A0E(aMonsters, currentArg_v17);
        }
        else
        {
          if ( strstr(currentArg_v17, aDate) )   /* /date prints the build date and ends */
          {
            if ( g_orion150 )
              Hook150_Exit(aDec232024, 1);   /* 1.50 109F9: call sub_16957E, a normal end */
            ExitWithMessage_126487(aDec232024, 0);
            return;
          }
        }
      }
    }
    ++argIndex_v1;
  }
  saveSlotNumber_v2 = sub_10A0E(aSaveset_0, currentArg_v17);
  sprintf(messageBuffer_v15, "SAVE%d.GAM", (int16_t)saveSlotNumber_v2);
  if ( !FindMoxSetPath_1114D7(messageBuffer_v15, messageBuffer_v15) )
  {
    sprintf(messageBuffer_v15, "Unable to open SAVE%d.GAM", (int16_t)saveSlotNumber_v2);
    ExitWithMessage_126487(messageBuffer_v15, 0);
  }
  LoadGame_10E2F((int16_t)(saveSlotNumber_v2 - 1), (int)messageBuffer_v15, saveSlotNumber_v2 - 1, argIndex_v1);
  if ( (uint8_t)ExtractSaveSettings_11F11((int16_t)saveSlotNumber_v2, (int)aSetTmp) )
    sprintf(messageBuffer_v15, "settings from SAVE%d.GAM saved to SET.TMP", (int16_t)saveSlotNumber_v2);
  else
    sprintf(messageBuffer_v15, "Unable to convert settings saved in SAVE%d.GAM", (int16_t)saveSlotNumber_v2);
  if ( g_orion150 )
    Hook150_Exit(messageBuffer_v15, 1);   /* 1.50 108C4: call sub_16957E, a normal end */
  ExitWithMessage_126487(messageBuffer_v15, 0);
}
// 178440: using guessed type _BYTE[10];
// 178463: using guessed type _BYTE[11];
// 19327C: using guessed type int fixedRandomSeed_19327C;
// 1999E0: using guessed type int16_t word_1999E0;
// 1999E4: using guessed type int16_t word_1999E4;
// 199F2A: using guessed type char byte_199F2A;
// 19A004: using guessed type char byte_19A004;
// 19A006: using guessed type char byte_19A006;
// 19A007: using guessed type char byte_19A007;
// 1AB093: using guessed type char byte_1AB093;


//----- (00010A0E) --------------------------------------------------------
int sub_10A0E(char *a1, char *a2)
{
  int16_t v3; // dx
  int16_t i; // si
  int v5; // edi
  char v6; // al
  _BYTE v8[200]; // [esp+0h] [ebp-C8h] BYREF

  v3 = 0;
  for ( i = strlen(a1); i < strlen(a2) && v3 <= 199; ++i )
  {
    v5 = v3++;
    v6 = a2[i];
    v8[v5] = v6;
  }
  v8[v3] = 0;
  return atoi(v8);
}
// 126622: using guessed type int atoi(_DWORD);


//----- (00010A72) --------------------------------------------------------
int CheckGameFiles_10A72()
{
  int64_t v0; // rax
  int v1; // ecx
  unsigned int v2; // kr04_4
  int16_t v3; // cx
  int v4; // eax
  char *v5; // edi
  _BYTE v7[100]; // [esp+0h] [ebp-4Ah] BYREF
  _BYTE v8[99]; // [esp+64h] [ebp+1Ah] BYREF
  char v9; // [esp+C7h] [ebp+7Dh] BYREF
  char v10[80]; // [esp+C8h] [ebp+7Eh] BYREF
  _BYTE v11[80]; // [esp+118h] [ebp+CEh] BYREF

  HIDWORD(v0) = v10;
  if ( !FindMoxSetPath_1114D7(aOrioncdIni, v10) )
  {
    if ( language_199CAE )
    {
      switch ( language_199CAE )
      {
        case 1:
          v0 = sprintf(v8, aOrioncdIniNich);
          break;
        case 2:
          v0 = sprintf(v8, aOrioncdIniIntr);
          break;
        case 3:
          v0 = sprintf(v8, aOrioncdIniNoSe);
          break;
        case 4:
          v0 = sprintf(v8, aNonTrovoIlFile);
          break;
      }
    }
    else
    {
      v0 = sprintf(v8, aOrioncdIniNotF);
    }
    LODWORD(v0) = v8;
LABEL_34:
    ExitWithMessage_126487((char *)v0, SHIDWORD(v0));
  }
    v1 = fopen(aOrioncdIni, aRt);   /* 10A96 edx = aRt "rt" */
  fgets(v10, 60, v1, v1);
  fclose(v1);
  v10[60] = 0;
  v2 = strlen(v10) + 1;
  v3 = v2 - 1;
  if ( v10[(int16_t)(v2 - 1) - 1] == 13 )
  {
    v3 = v2 - 2;
    v10[(int16_t)(v2 - 1) - 1] = 0;
  }
  v4 = v3;
  if ( v10[v3 - 1] == 10 )
  {
    --v3;
    v10[v4 - 1] = 0;
  }
  sub_127593((int)v10);
  if ( v10[v3 - 1] != 92 )
  {
    v5 = v10;
    while ( *v5 )
      ++v5;
    strcpy(v5, asc_17837F);
  }
  sprintf(v11, "%sdiplomat.lbx", v10);
  LODWORD(v0) = FindMoxSetPath_1114D7(aDiplomatLbx, v10);
  if ( !(_DWORD)v0 )
  {
    v0 = __PAIR64__(v10, FindMoxSetPath_1114D7(v11, v10));
    if ( !(_DWORD)v0 )
    {
      if ( language_199CAE )
      {
        switch ( language_199CAE )
        {
          case 1:
            v0 = sprintf(v7, aNichtAlleSpiel);
            break;
          case 2:
            v0 = sprintf(v7, aVeuillezIns);
            break;
          case 3:
            v0 = sprintf(v7, aNoSePuedeLocal);
            break;
          case 4:
            v0 = sprintf(v7, aNonRiescoATrov);
            break;
        }
      }
      else
      {
        v0 = sprintf(v7, aCannotLocateAl);
      }
      LODWORD(v0) = v7;
      goto LABEL_34;
    }
  }
  return v0;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 126911: using guessed type int fgets(_DWORD, _DWORD, _DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 199CAE: using guessed type char language_199CAE;


//----- (00010C2F) --------------------------------------------------------
int LoadLanguageSetting_10C2F()
{
  int result; // eax
  int v1; // ecx
  char v2; // cl
  char v3[80]; // [esp+0h] [ebp-A0h] BYREF
  _BYTE v4[80]; // [esp+50h] [ebp-50h] BYREF

  result = FindMoxSetPath_1114D7(aLanguageIni, v4);
  if ( result )
  {
    v1 = fopen(aLanguageIni, aRt);   /* 10C4C edx = aRt "rt" */
    fgets(v3, 60, v1, v1);
    fclose(v1);
    result = sub_12760B(v3);
    v2 = result;
    if ( (uint16_t)result >= 6u )
      v2 = 0;
    language_199CAE = v2;
  }
  else
  {
    language_199CAE = 0;
  }
  if ( !g_orion150 )   /* 1.50 010C92: the language of LANGUAGE.INI stays */
    language_199CAE = 0;
  return result;
}
// 126911: using guessed type int fgets(_DWORD, _DWORD, _DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 199CAE: using guessed type char language_199CAE;


//----- (00010CB5) --------------------------------------------------------
_BYTE* AllocGameTables_10CB5(int a1, int a2)
{
    signed int v2; // edx
    _DWORD* v3; // eax
    _DWORD* v4; // eax
    PoolMemHeader* result; // eax
    PortDebug_Checkpoint("AllocGameTables_10CB5.enter", a1);
    dword_192EF4 = PoolAlloc_110B89(1790000);
    dword_193178 = (uint8_t*)PoolAlloc_110B89(30000);
    dword_19A00C = (uint8_t*)PoolAlloc_110B89(1000);
    planets_1930D4 = (type_planet*)PoolAlloc_110B89(6120);
    MemClear_127776((_BYTE*)planets_1930D4, 0x17E8u);
    players_197F98 = (type_player*)PoolAlloc_110B89(30024);
    MemClear_127776((_BYTE*)players_197F98, 0x7548u);
    colonies_192B18 = (type_colony*)PoolAlloc_110B89(90250);
    v2 = MemClear_127776((_BYTE*)colonies_192B18, 90250u);
    if (DetectWindows_127880())
    {
        // puvodni "LABEL_6" vetev
        dword_192EF0 = 0;
        v3 = sub_1279AF(1525000, v2);
        dword_193170 = 1525000;
        lbxCachePool_193174 = (int)v3;
    }
    else
    {
        // v2 = volna pamet v bajtech (GetFreeMemoryKb_110F89 vraci KiB, hra nasobi 1000);
        // prah 1791000 = velikost hlavniho zvukoveho bufferu 1790000 + rezerva.
        // Za behu originalu (32MB stroj) tudy proslo v2 = 0x188AB70 (~25.7 MB)
        // -> vetev s PoolAlloc(256000) nize, presne dle tohoto kodu.
        v2 = 1000 * GetFreeMemoryKb_110F89();
        PortDebug_Checkpoint("AllocGameTables_10CB5.availBytes", v2);
        if (v2 <= 1791000)
        {
            // opet puvodni "LABEL_6" vetev
            dword_192EF0 = 0;
            dword_193170 = 1000 * (GetFreeMemoryKb_110F89() - 50);
            v3 = sub_1279AF(dword_193170, v2);
            lbxCachePool_193174 = (int)v3;
        }
        else
        {
            v4 = PoolAlloc_110B89(256000);
            v2 -= 266000;
            dword_192EF0 = (int)v4;
            lbxCachePool_193174 = (int)sub_1279AF(v2, v2);
            dword_193170 = v2;
        }
    }
    // puvodni "LABEL_7" - spolecne pokracovani pro vsechny tri vetve vyse
    dword_192EE8 = PoolAllocFallback_110C62(10240);
    dword_193068 = (uint8_t*)PoolAllocFallback_110C62(20);
    MemClear_127776((_BYTE*)dword_193068, 0x14u);
    stars_19306C = (type_star*)PoolAllocFallback_110C62(8136);
    MemClear_127776((_BYTE*)stars_19306C, 0x1FC8u);
    ships_197F9C = (type_ship*)PoolAllocFallback_110C62(64500);
    MemClear_127776((_BYTE*)ships_197F9C, 0xFBF4u);
    result = PoolAllocFallback_110C62(3953);
    leaders_1930DC = (int)result;
    MemClear_127776(result, 0xF71u);
    return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 192EF0: using guessed type int dword_192EF0;
// 192EF4: using guessed type int dword_192EF4;
// 193068: using guessed type int dword_193068;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 193170: using guessed type int dword_193170;
// 193174: using guessed type int lbxCachePool_193174;
// 193178: using guessed type int dword_193178;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19A00C: using guessed type int dword_19A00C;


//----- (00010E2F) --------------------------------------------------------
char LoadGame_10E2F(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  char *v5; // edi
  char *v6; // edi
  int v7; // eax
  int v8; // eax
  int16_t *v9; // edi
  int v10; // esi
  int v12; // eax
  int v13; // eax
  int16_t *v14; // edi
  char *v15; // eax
  int v16; // eax
  int i; // edi
  int v18; // eax
  int v19; // eax
  int j; // edi
  int v21; // eax
  int v22; // eax
  int k; // edi
  int v24; // eax
  int v25; // eax
  int m; // edi
  int v27; // eax
  int n; // edi
  int v29; // eax
  int v30; // eax
  int v31; // eax
  int v32; // eax
  int v33; // eax
  int v34; // edx
  int v35; // eax
  int v36; // eax
  _BYTE *v37; // eax
  int v38 = 0; // eax
  int v39; // esi
  int v40; // eax
  int v41; // eax
  int v42; // eax
  int v43; // eax
  int v44; // edx
  int v45; // edx
  int v46; // esi
  int ii; // eax
  int16_t v48; // [esp+0h] [ebp-64Ah]
  _BYTE v49[1000]; // [esp+4h] [ebp-646h] BYREF
  _BYTE v50[553]; // [esp+3ECh] [ebp-25Eh] BYREF - wave 182: fread 553 bytes (v51 was its dword at 218)
  _BYTE v52[120]; // [esp+618h] [ebp-32h] BYREF
  char v53[19]; // [esp+690h] [ebp+46h] BYREF
  char v54; // [esp+6A3h] [ebp+59h] BYREF
  int16_t v55[10]; // [esp+6A4h] [ebp+5Ah] BYREF
  int v56; // [esp+6B8h] [ebp+6Eh] BYREF
  int v57; // [esp+6BCh] [ebp+72h] BYREF
  int v58; // [esp+6C0h] [ebp+76h]
  int v59; // [esp+6C4h] [ebp+7Ah]
  int v60; // [esp+6C8h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* eax spilled to var_6CC (word ptr): read as a word */
  v48 = a1;   /* wave 181: v48 saved by the prologue (push eax) */
  sub_7A795();
  /* vlna 113: `v48` byla NEINICIALIZOVANA - je to SPILLNUTY prvni argument,
     tedy CISLO SLOTU. Asm: `enter 6C8h,0` / `push eax` / `sub ebp, 82h`,
     takze [ebp+82h+var_6CC] = [ebp-64Ah] = prave `v48`. Bez toho port
     nacital vzdy slot 1 bez ohledu na vyber i na to, ze CONTINUE zada 9. */
  v48 = (int16_t)a1;
  v59 = v48;
  v58 = v48 + 1;
  v4 = itoa(v58, v53, 10, a4);
  /* vlna 112: jmeno souboru se sklada v `v55` (asm `lea edi, [ebp+82h+var_28]`).
     IDA to napsala pres `&v54`, tedy pres bajt TESNE PRED bufferem - to plati
     jen kdyz spolu v pameti sousedi. Na x64 nesousedi, takze se "SAVE<n>.GAM"
     skladalo mimo buffer, `fopen` selhal a LOAD tise nenacetl nic. */
  strcpy((char *)v55, "SAVE");
  v5 = (char *)v55;
  while ( *v5 )
    ++v5;
  strcpy(v5, v53);
  v6 = (char *)v55;
  while ( *v6 )
    ++v6;
  strcpy(v6, aGam);
  ServiceAudioTick_FE8BE(0, (int)aRb, 10, v55);

  nullsub_14(v7);
  v60 = 0;
    v8 = fopen(v55, aRb);
  v9 = (int16_t *)v8;
  v10 = v8;
  if ( !v8 )
  {
    _wcpp_1_unwind_leave(0, 0, aFileReadError);
    DebugPause_6497C();
    return 0;
  }
  fread(&v56, 4, 1, v8);
  if ( v56 != 224 )
  {
    if ( language_199CAE )
    {
      switch ( language_199CAE )
      {
        case 1:
          sprintf(v52, aSaveDGamIstUng, v58);
          break;
        case 2:
          sprintf(v52, "SAUVEGARDER%d.GAM n'est pas valide!", v58);
          break;
        case 3:
          sprintf(v52, "#SAVE%d.GAM no es v<lido!", v58);
          break;
        case 4:
          sprintf(v52, "Il file SAVE%d.GAM non > valido!8", v58);
          break;
      }
    }
    else
    {
      sprintf(v52, "SAVE%d.GAM is invalid! Try another save slot or start a NEW game", v58);
    }
    sub_77433(v52);
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    return 0;
  }
  sub_8F855();
  if ( v48 >= 9 )
    v12 = 9;
  else
    v12 = v59;
  fread(&saveSlotInfo_199699[1 + v12],   /* wave 182: byte_1916BE + 37 * i (0x10FB3) */ sizeof(TypeSaveSlotInfo_199699), 1, v9);
  fread(&stardate_192FD8, 4, 1, v10);
  fread(&gameMode_199F3A, 1, 1, v10);
  fread(v50, 553, 1, v10);
  v13 = fread(&v57, 4, 1, v10);
  ServiceAudioTick_FE8BE(v13, 4, 1, v9);
  v14 = 0;
  fread(&numColonies_199996, 2, 1, v10);
  do
  {
    v15 = (intptr_t)v14 + (uint8_t*)colonies_192B18;
    v14 = (int16_t *)((char *)v14 + 361);
    v16 = fread(v15, 361, 1, v10);
  }
  // 90250 = 361*250: konec bufferu (uint8_t*)colonies_192B18 (250 zaznamu po 361 B),
  // v14 je bezici bytovy offset - viz vlna 10 (drive "(char*)&loc_16085+5").
  while ( v14 != (int16_t *)90250 );
  ServiceAudioTick_FE8BE(v16, 361, 1, v14);
  fread(&numPlanets_1999A2, 2, 1, v10);
  for ( i = 0; i != 6120; i += 17 )
  {
    v18 = i + (uint8_t*)planets_1930D4;
    v19 = fread(v18, 17, 1, v10);
  }
  ServiceAudioTick_FE8BE(v19, 17, 1, (int16_t *)0x17E8);
  fread(&numStars_19999A, 2, 1, v10);
  for ( j = 0; j != 8136; j += 113 )
  {
    v21 = j + ((uint8_t*)stars_19306C);
    v22 = fread(v21, 113, 1, v10);
  }
  ServiceAudioTick_FE8BE(v22, 113, 1, (int16_t *)0x1FC8);
  for ( k = 0; k != 3953; k += 59 )
  {
    v24 = k + leaders_1930DC;
    v25 = fread(v24, 59, 1, v10);
  }
  ServiceAudioTick_FE8BE(v25, 59, 1, (int16_t *)0xF71);
  fread(&numPlayers_199998, 2, 1, v10);
  for ( m = 0; m != 30024; m += 3753 )
  {
    v27 = m + (uint8_t*)players_197F98;
    fread(v27, 3753, 1, v10);
  }
  fread(&numShips_199994, 2, 1, v10);
  for ( n = 0; n != 64500; n += 129 )
  {
    v29 = n + ((uint8_t*)ships_197F9C);
    fread(v29, 129, 1, v10);
  }
  fread(word_192FDC, 28, 5, v10);
  fread(word_1992E8, 2, 5, v10);
  fread(&currentPlayer_19999C, 2, 1, v10);
  fread(&mapScaleMax_1999A0, 2, 1, v10);
  fread(&mapZoomMax_19997C, 2, 1, v10);
  fread(&byte_199F0A, 1, 1, v10);
  fread(&mapMaxX_199A0C, 2, 1, v10);
  v30 = fread(&mapMaxY_199A0A, 2, 1, v10);
  ServiceAudioTick_FE8BE(v30, 2, 1, (int16_t *)0xFBF4);
  fread(&unk_1999F0, 2, 1, v10);
  fread(dword_193068, 20, 1, v10);
  fread(&byte_199F0D, 1, 1, v10);
  if ( !dword_192EF0 )
    byte_199F0D = 0;
  v31 = fread(&word_17D634, 12, 1, v10);
  ServiceAudioTick_FE8BE(v31, 12, 1, (int16_t *)0xFBF4);
  fread(&word_1AB502, 2, 1, v10);
  fread(byte_1AB14C, 950, 1, v10);
  fread(&byte_1AB50D, 1, 1, v10);
  fread(byte_1AB124, 8, 1, v10);
  fread(&unk_1AB504, 9, 1, v10);
  v32 = fread(randomEventPlayer_19ABA4, 9, 36, v10);
  ServiceAudioTick_FE8BE(v32, 9, 36, (int16_t *)0xFBF4);
  fread(&turnMessages_1AA414, 18, 100, v10);
  fread(byte_1AA40C, 1, 8, v10);
  fread(byte_1AAB24, 1, 8, v10);
  fread(byte_1AAB1C, 1, 8, v10);
  fread(&byte_1AB50F, 1, 1, v10);
  fread(&byte_1AB50E, 1, 1, v10);
  fread(&word_19A0E2, 2, 1, v10);
  v33 = fread(&nextCouncilStardate_19A0E4, 2, 1, v10);
  ServiceAudioTick_FE8BE(v33, 2, 1, (int16_t *)0xFBF4);
  fread(&unk_19994A, 2, 1, v10);
  fread(&unk_1999B6, 2, 1, v10);
  fread(&word_1999E4, 2, 1, v10);
  fread(&dword_19ACE8, 4, 1, v10);
  fread(&word_19ACEC, 2, 1, v10);
  fread(&word_199174, 66, 1, v10);
  fread(&mapScale_199992, 2, 1, v10);
  fread(&mapOriginX_19998C, 2, 1, v10);
  fread(&mapOriginY_199990, 2, 1, v10);
  v34 = 1000 - (int16_t)v60;
  fread(v49, v34, 1, v10);
  if ( g_orion150 )   /* 1.50 0114B7: the file stays open for sub_1FEADB, sub_1E1ED8 (115ED) closes it */
  {
    *(int32_t *)Hook150_Eseg(0x23FC5A) = (int32_t)v10;
    v35 = (int32_t)v10;
  }
  else
  v35 = fclose(v10);
  InitMainScreenState_1279F(v35);
  v36 = SetRandomSeed_124820(v57);
  ServiceAudioTick_FE8BE(v36, v34, 1, (int16_t *)0xFBF4);
  v37 = sub_103421();
  ServiceAudioTick_FE8BE((int)v37, v34, 1, (int16_t *)0xFBF4);
  if ( byte_199F0D )
    LoadStarBackgrounds_8DA07(v34, 1, (int16_t *)0xFBF4);
  UpdateStarDisplayOwners_8A4C4();
  LOWORD(v38) = sub_918D5(2);
  if ( (_WORD)v38 )
    LOWORD(v38) = sub_71A17();
  nullsub_12(v38);
  byte_199CAF = v50[211];
  difficulty_199CB0 = v50[212];
  optNumPlayers_199CB1 = v50[213];
  galaxySize_199CB2 = v50[214];
  galaxyAge_199CB3 = v50[215];
  byte_199CB4 = v50[216];
  byte_199CB5 = v50[217];
  dword_199CB6 = *(int *)&v50[218];   /* wave 182: 0x11551 mov eax, [var_206] - the seed is in the same block */
  byte_199BDE = v50[2];
  v39 = 0;
  ValidatePlanetOrbits_78E67();
  nullsub_14(v40);
  v41 = UpdateStarDisplayOwners2_8A503();
  v42 = nullsub_14(v41);
  sub_7AB13(v42, v34);
  do
  {
    v43 = v39 + (uint8_t*)players_197F98;
    if ( *(_WORD *)(v39 + (uint8_t*)players_197F98 + 46) )
    {
      v44 = *(uint16_t *)(v43 + 46);
      *(_WORD *)(v43 + 46) = 0;
      *(_DWORD *)(v43 + 491) = v44;
    }
    v39 += 3753;
  }
  while ( v39 != 30024 );
  v45 = 0;
  v46 = 0;
  while ( v45 < numPlayers_199998 )
  {
    for ( ii = 0; ii < numPlayers_199998; *(_BYTE *)(v46 + (uint8_t*)players_197F98 + ii + 2198) = -1 )
      ++ii;
    v46 += 3753;
    ++v45;
  }
  Hook150_1E1ED8();   /* 1.50 0115ED */
  sub_FE8C8(mainPool_192ED4, v45);
  return 1;
}
// 77433: using guessed type int sub_77433(_DWORD);
// E5407: using guessed type int nullsub_12(_DWORD);
// FE8BD: using guessed type int nullsub_14(_DWORD);
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 12697A: using guessed type int fclose(_DWORD);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 17D634: using guessed type int16_t word_17D634;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 192EF0: using guessed type int dword_192EF0;
// 192FD8: using guessed type int stardate_192FD8;
// 192FDC: using guessed type int16_t word_192FDC[];
// 193068: using guessed type int dword_193068;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199174: using guessed type int16_t word_199174;
// 1992E8: using guessed type int16_t word_1992E8[5];
// 19997C: using guessed type int16_t mapZoomMax_19997C;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199992: using guessed type int16_t mapScale_199992;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1999E4: using guessed type int16_t word_1999E4;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199BDE: using guessed type char byte_199BDE;
// 199CAE: using guessed type char language_199CAE;
// 199CAF: using guessed type char byte_199CAF;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 199CB2: using guessed type char galaxySize_199CB2;
// 199CB3: using guessed type char galaxyAge_199CB3;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;
// 199CB6: using guessed type int dword_199CB6;
// 199F0A: using guessed type char byte_199F0A;
// 199F0D: using guessed type char byte_199F0D;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19A0E4: using guessed type int16_t nextCouncilStardate_19A0E4;
// 19ACE8: using guessed type int dword_19ACE8;
// 19ACEC: using guessed type int16_t word_19ACEC;
// 1AB502: using guessed type int16_t word_1AB502;
// 1AB50D: using guessed type char byte_1AB50D;
// 1AB50E: using guessed type char byte_1AB50E;
// 1AB50F: using guessed type char byte_1AB50F;


//----- (0001160B) --------------------------------------------------------
// bad sp value at call has been detected, the output may be wrong!
void SaveGame_1160B(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  char *v5; // edi
  char *v6; // edi
  int16_t *v7; // edi
  _DWORD *v8; // eax
  char *v9; // esi
  char *v10; // edi
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24 = 0; // eax
  int16_t v25; // [esp+0h] [ebp-41Ah]
  a1 = (int16_t)a1;   /* eax spilled to var_49C (word ptr): read as a word */
  /* wave 182: v26..v27 are one 1000-byte record in the frame (ebp-416h) */
  _BYTE blk1160B_v26[1000];
#define v26 ((_BYTE *)(blk1160B_v26 + 0))
#define v27 (*(char *)(blk1160B_v26 + 999))
  char v28[119]; // [esp+3ECh] [ebp-2Eh] BYREF
  char v29; // [esp+463h] [ebp+49h] BYREF
  char v30[20]; // [esp+464h] [ebp+4Ah] BYREF
  char v31[20]; // [esp+478h] [ebp+5Eh] BYREF
  int v32; // [esp+48Ch] [ebp+72h] BYREF
  int v33; // [esp+490h] [ebp+76h] BYREF
  int v34; // [esp+494h] [ebp+7Ah]
  int v35; // [esp+498h] [ebp+7Eh]

  v25 = a1;   /* wave 181: v25 saved by the prologue (push eax) */
  v33 = GetRandomSeed_12484C();
  memset(v26, 0, 1000);
  sub_7A795();
  v34 = v25;
  v4 = itoa(v25 + 1, v31, 10, a4);
  strcpy(v30, "SAVE");
  v5 = v30;
  while ( *v5 )
    ++v5;
  strcpy(v5, v31);
  v6 = v30;
  while ( *v6 )
    ++v6;
  strcpy(v6, aGam);
  nullsub_14(v4);
  v35 = 0;
  v7 = (int16_t *)fopen(v30, aWb);
  if ( v7 )
  {
    v32 = 224;
    sub_8F855();
    fwrite(&v32, 4, 1, v7);
    if ( v25 >= 9 )
      v11 = 9;
    else
      v11 = v34;
    fwrite(&saveSlotInfo_199699[1 + v11],   /* wave 182: byte_1916BE + 37 * i (0x1172C) */ sizeof(TypeSaveSlotInfo_199699), 1, v7);
    fwrite(&stardate_192FD8, 4, 1, v7);
    fwrite(&gameMode_199F3A, 1, 1, v7);
    v12 = fwrite(&settings_199BDC, 553, 1, v7);
    ServiceAudioTick_FE8BE(v12, 553, 1, v7);
    fwrite(&v33, 4, 1, v7);
    fwrite(&numColonies_199996, 2, 1, v7);
    v13 = fwrite((uint8_t*)colonies_192B18, 361, 250, v7);
    ServiceAudioTick_FE8BE(v13, 361, 250, v7);
    fwrite(&numPlanets_1999A2, 2, 1, v7);
    v14 = fwrite((uint8_t*)planets_1930D4, 17, 360, v7);
    ServiceAudioTick_FE8BE(v14, 17, 360, v7);
    fwrite(&numStars_19999A, 2, 1, v7);
    v15 = fwrite(((uint8_t*)stars_19306C), 113, 72, v7);
    ServiceAudioTick_FE8BE(v15, 113, 72, v7);
    v16 = fwrite(leaders_1930DC, 59, 67, v7);
    ServiceAudioTick_FE8BE(v16, 59, 67, v7);
    fwrite(&numPlayers_199998, 2, 1, v7);
    v17 = fwrite((uint8_t*)players_197F98, 3753, 8, v7);
    ServiceAudioTick_FE8BE(v17, 3753, 8, v7);
    fwrite(&numShips_199994, 2, 1, v7);
    v18 = fwrite(((uint8_t*)ships_197F9C), 129, 500, v7);
    ServiceAudioTick_FE8BE(v18, 129, 500, v7);
    fwrite(word_192FDC, 28, 5, v7);
    fwrite(word_1992E8, 2, 5, v7);
    fwrite(&currentPlayer_19999C, 2, 1, v7);
    fwrite(&mapScaleMax_1999A0, 2, 1, v7);
    v19 = fwrite(&mapZoomMax_19997C, 2, 1, v7);
    ServiceAudioTick_FE8BE(v19, 2, 1, v7);
    fwrite(&byte_199F0A, 1, 1, v7);
    fwrite(&mapMaxX_199A0C, 2, 1, v7);
    fwrite(&mapMaxY_199A0A, 2, 1, v7);
    fwrite(&unk_1999F0, 2, 1, v7);
    fwrite(dword_193068, 20, 1, v7);
    fwrite(&byte_199F0D, 1, 1, v7);
    v20 = fwrite(&word_17D634, 12, 1, v7);
    ServiceAudioTick_FE8BE(v20, 12, 1, v7);
    fwrite(&word_1AB502, 2, 1, v7);
    fwrite(byte_1AB14C, 950, 1, v7);
    fwrite(&byte_1AB50D, 1, 1, v7);
    fwrite(byte_1AB124, 8, 1, v7);
    fwrite(&unk_1AB504, 9, 1, v7);
    v21 = fwrite(randomEventPlayer_19ABA4, 9, 36, v7);
    ServiceAudioTick_FE8BE(v21, 9, 36, v7);
    fwrite(&turnMessages_1AA414, 18, 100, v7);
    fwrite(byte_1AA40C, 1, 8, v7);
    fwrite(byte_1AAB24, 1, 8, v7);
    fwrite(byte_1AAB1C, 1, 8, v7);
    fwrite(&byte_1AB50F, 1, 1, v7);
    v22 = fwrite(&byte_1AB50E, 1, 1, v7);
    ServiceAudioTick_FE8BE(v22, 1, 1, v7);
    fwrite(&word_19A0E2, 2, 1, v7);
    fwrite(&nextCouncilStardate_19A0E4, 2, 1, v7);
    fwrite(&unk_19994A, 2, 1, v7);
    fwrite(&unk_1999B6, 2, 1, v7);
    fwrite(&word_1999E4, 2, 1, v7);
    fwrite(&dword_19ACE8, 4, 1, v7);
    fwrite(&word_19ACEC, 2, 1, v7);
    v23 = fwrite(&word_199174, 66, 1, v7);
    ServiceAudioTick_FE8BE(v23, 66, 1, v7);
    fwrite(&mapScale_199992, 2, 1, v7);
    fwrite(&mapOriginX_19998C, 2, 1, v7);
    fwrite(&mapOriginY_199990, 2, 1, v7);
    fwrite(v26, 1000 - (int16_t)v35, 1, v7);
    Hook150_1E1ECB(v7);   /* 1.50 11BCB */
    LOWORD(v24) = sub_7A7CF();
    nullsub_14(v24);
    sub_11BE4();
  }
  else
  {
    strcpy(v28, "Error saving game.\n");
    v8 = sub_129C88();
    v9 = (char *)strerror(*v8);
    v10 = v28;
    while ( *v10 )
      ++v10;
    strcpy(v10, v9);
    ShowMessage_77423((int)v28);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x115FE je epilog funkce */
#undef v26
#undef v27
}
// 11789: bad sp value at call
// 11BC4: bad sp value at call
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 129C94: using guessed type int strerror(_DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 17D634: using guessed type int16_t word_17D634;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FD8: using guessed type int stardate_192FD8;
// 192FDC: using guessed type int16_t word_192FDC[];
// 193068: using guessed type int dword_193068;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199174: using guessed type int16_t word_199174;
// 1992E8: using guessed type int16_t word_1992E8[5];
// 19997C: using guessed type int16_t mapZoomMax_19997C;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199992: using guessed type int16_t mapScale_199992;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1999E4: using guessed type int16_t word_1999E4;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199BDC: using guessed type char settings_199BDC;
// 199F0A: using guessed type char byte_199F0A;
// 199F0D: using guessed type char byte_199F0D;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19A0E4: using guessed type int16_t nextCouncilStardate_19A0E4;
// 19ACE8: using guessed type int dword_19ACE8;
// 19ACEC: using guessed type int16_t word_19ACEC;
// 1AB502: using guessed type int16_t word_1AB502;
// 1AB50D: using guessed type char byte_1AB50D;
// 1AB50E: using guessed type char byte_1AB50E;
// 1AB50F: using guessed type char byte_1AB50F;


//----- (00011BE4) --------------------------------------------------------
char sub_11BE4_131()
{
  int v0; // eax
  int v1; // esi
  int v2; // eax

  ((void (*)(void))nullsub_14)();
  v0 = fopen(aMoxSet_0, aWb);
  v1 = v0;
  if ( !v0 )
    return 0;
  fwrite(&settings_199BDC, 553, 1, v0);
  v2 = g_orion150 ? 0 : fclose(v1);   /* 1.50 11C1A: call nullsub_40 - the file is closed once */
  nullsub_14(v2);
  fclose(v1);
  return 1;
}
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 199BDC: using guessed type char settings_199BDC;


//----- (00011C39) --------------------------------------------------------
char LoadSettingsFile_11C39(int a1)
{
  int v1; // eax
  int v2; // esi
  int v3; // eax

  nullsub_14(a1);
  v1 = fopen(aMoxSet_0, "rb");
  v2 = v1;
  if ( v1 )
  {
    fread(&settings_199BDC, 553, 1, v1);
    v3 = fclose(v2);   /* 1.50 11C6F: call j_fclose_, the same */
    nullsub_14(v3);
  }
  return ApplySoundSettings_7A06C();
}
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 199BDC: using guessed type char settings_199BDC;


//----- (00011C83) --------------------------------------------------------
void ReadSaveSlotInfo_11C83(int a1)
{
  int v0; // ecx
  char *v1; // edi
  char *v2; // edi
  int v3; // esi
  int v4; // eax
  int v5; // eax
  int v6; // edi
  int v7; // [esp+0h] [ebp-30h] BYREF
  char v8[16]; // [esp+4h] [ebp-2Ch] BYREF
  char v9[8]; // [esp+14h] [ebp-1Ch] BYREF
  char *v10; // [esp+1Ch] [ebp-14h]
  int v11; // [esp+20h] [ebp-10h] BYREF
  _DWORD *v12; // [esp+24h] [ebp-Ch]
  int v13; // [esp+28h] [ebp-8h]
  int v14; // [esp+2Ch] [ebp-4h]

  /* vlna 111: `v7` byla NEINICIALIZOVANA. Asm ma `enter 2Ch,0` + `push eax`,
     takze [ebp+var_30] je SPILLNUTY prvni argument - ukazatel na pole 10
     dwordu volajiciho, do ktereho se pak cte `fread(v12, 4, 1, ...)`.
     Bez toho slo do fread smeti (nebo NULL) a ladici CRT spustil zarazku. */
  v7 = a1;
  v14 = 0;
  while ( 1 )
  {
    v0 = (int16_t)v14;
    itoa((int16_t)v14 + 1, v9, 10, (int16_t)v14);
    strcpy(v8, "SAVE");
    /* vlna 111: asm hleda konec retezce v `v8` (`lea edi, [ebp+var_2C]`).
       IDA to napsala jako `&v7 + 3`, coz plati jen kdyz v7 a v8 sousedi -
       na x64 to neplati a zapis sel mimo buffer nazvu souboru. */
    v1 = v8;
    while ( *v1 )
      ++v1;
    strcpy(v1, v9);
    v2 = v8;
    while ( *v2 )
      ++v2;
    strcpy(v2, aGam);
    v3 = 37 * v0;
    v4 = access(v8, 0);
    v12 = (_DWORD *)(4 * v0 + v7);
    v10 = &saveSlotInfo_199699[1 + v0];   /* vlna 111: asm base byte_1916BE = slot 1, ne 0 */
    if ( v4 )
    {
      strcpy(v10, GetHString_7A990(0x184u));
      *v12 = -1;
    }
    else
    {
    v5 = fopen(v8, aRb);
      v6 = v5;
      v13 = v5;
      if ( v5 )
      {
        fread(&v11, 4, 1, v5);
        fread(v10, 37, 1, v6);
        fread(v12, 4, 1, v6);
        if ( v11 == 224 )
        {
          if ( (_WORD)v14 == 9 )
          {
            strcpy(v10, "(Auto Save)");
          }
          else if ( !saveSlotInfo_199699[1 + v0].name[0])
          {
            strcpy(v10, "<< no description >>");
          }
        }
        else
        {
          *v12 = -1;
          strcpy(v10, GetHString_7A990(0x184u));
        }
        fclose(v13);
      }
    }
    if ( (int16_t)++v14 >= 10 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x11605 je epilog funkce */
  }
}
// 12697A: using guessed type int fclose(_DWORD);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129E6B: using guessed type int access(_DWORD, _DWORD);


//----- (00011E04) --------------------------------------------------------
char sub_11E04(int a1)
{
  int v1; // eax
  int v2; // esi
  int v4; // [esp+0h] [ebp-8h] BYREF
  char v5; // [esp+4h] [ebp-4h]

  v5 = 0;
  v1 = fopen(a1, aRb);
  v2 = v1;
  if ( v1 )
  {
    fread(&v4, 4, 1, v1);
    if ( v4 == 224 )
      v5 = 1;
    fclose(v2);
  }
  return v5;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (00011E56) --------------------------------------------------------
int sub_11E56(int a1)
{
  int v1; // ecx
  int v2; // [esp+0h] [ebp-4h] BYREF

  v2 = 0;
  v1 = fopen(a1, aRb);
  if ( v1 )
  {
    if ( !fseek(v1, 41, SEEK_SET) )   /* wave 182: 0x11E77 mov edx, 29h */
      fread(&v2, 4, 1, v1);
    fclose(v1);
  }
  return v2;   /* wave 182: 0x11EA0 mov eax, [ebp+var_4] */
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129EE8: using guessed type int fseek(_DWORD);


//----- (00011EAE) --------------------------------------------------------
int ReadSaveSettings_11EAE( int a1, int a2)
{
  int v2; // eax
  int v3; // esi
  _DWORD v5[4]; // [esp+0h] [ebp-10h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sprintf(v5, "SAVE%d.GAM", a1 + 1);
  v2 = fopen(v5, aRb);
  v3 = v2;
  if ( v2 )
  {
    fseek(v3, 46, SEEK_SET);   /* wave 182: 0x11EDF mov edx, 2Eh */
    fread(a2, 553, 1, v3);
    v2 = fclose(v3);
    LOBYTE(v2) = 1;
  }
  else
  {
    LOBYTE(v2) = 0;
  }
  return nullsub_1(v2);
}
// 11F10: using guessed type int nullsub_1(_DWORD);
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129EE8: using guessed type int fseek(_DWORD);


//----- (00011F11) --------------------------------------------------------
int ExtractSaveSettings_11F11( int a1, int a2)
{
  int v4; // esi
  char v5; // dl
  int v6; // eax
  int v7; // edi
  _BYTE v8[556]; // [esp+0h] [ebp-240h] BYREF
  char v9[16]; // [esp+22Ch] [ebp-14h] BYREF
  char v10; // [esp+23Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sprintf(v9, "SAVE%d.GAM", a1);
  v10 = 1;
    v4 = fopen(v9, aRb);
  if ( v4 )
  {
    fseek(v4, 46, SEEK_SET);   /* wave 182: 0x11F62 mov edx, 2Eh */
    fread(v8, 553, 1, v4);
    fclose(v4);
    v6 = fopen(a2, aWb);   /* wave 182: 0x11F87 mov edx, offset aWb */
    v7 = v6;
    if ( v6 )
    {
      /* wave 182: 0x11FAE mov ecx, esi - the original writes to the closed
         read handle, Watcom fwrite fails on it and SET.TMP stays empty. */
      v6 = fclose(v7);
    }
    else
    {
      v10 = 0;
    }
    v5 = v10;
  }
  else
  {
    _wcpp_1_unwind_leave(0, 2, "Cannot locate %s!", v9);
    v5 = 0;
    DebugPause_6497C();
  }
  LOBYTE(v6) = v5;
  return nullsub_1(v6);
}
// 11F10: using guessed type int nullsub_1(_DWORD);
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (00011FCC) --------------------------------------------------------
int8_t GetSaveGameType_11FCC( int a1)
{
  int v1; // ecx
  _DWORD v2[4]; // [esp+0h] [ebp-14h] BYREF
  char v3[4]; // [esp+10h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3[0] = -1;
  sprintf(v2, "SAVE%d.GAM", a1 + 1);
  v1 = fopen(v2, aRb);
  if ( v1 )
  {
    if ( !fseek(v1, 45, SEEK_SET) )   /* wave 182: 0x12005 mov edx, 2Dh */
      fread(v3, 1, 1, v1);
    fclose(v1);   /* wave 182: 0x11E46 */
  }
  return v3[0];   /* wave 182: 0x11E4D mov al, [ebp+var_4] */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129EE8: using guessed type int fseek(_DWORD);


//----- (0001202D) --------------------------------------------------------
char sub_1202D()
{
  return 0;
}


//----- (00012030) --------------------------------------------------------
void LoadSettings_12030()
{
  int v0; // edx
  int v1; // eax
  int v2; // esi
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // esi
  _BYTE v7[556]; // [esp+0h] [ebp-54h] BYREF
  char v8; // [esp+22Ch] [ebp+1D8h]

  v0 = (int)aRb;
  v8 = 0;
    v1 = fopen(aMoxSet_0, aRb);
  v2 = v1;
  if ( v1 )
  {
    fread(v7, 553, 1, v1);
    v0 = (int)aWb;
    v3 = fclose(v2);
    v4 = nullsub_14(v3);
    qmemcpy(v7, &settings_199BDC, 0xD3u);
    nullsub_14(v4);
    v8 = 1;
    v5 = fopen(aMoxSet_0, aWb);
    v6 = v5;
    if ( v5 )
    {
      v0 = 553;
      fwrite(v7, 553, 1, v5);
      fclose(v6);
    }
    else
    {
      v8 = 0;
    }
  }
  if ( !v8 )
    ExitWithMessage_126487(aSettingsFileMo, v0);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x11604 je epilog funkce */
}
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 199BDC: using guessed type char settings_199BDC;


//----- (00012175) --------------------------------------------------------
int64_t GetGameModeName_12175()
{
  int v1; // [esp-4h] [ebp-24h]
  char v2[32]; // [esp+0h] [ebp-20h] BYREF

  v2[0] = 0;
  switch ( gameMode_199F3A )
  {
    case 0:
      strcpy(v2, "Single Player");
      break;
    case 1:
      v1 = (int16_t)sub_121F0();
      sprintf(v2, "%d Human, Hot Seat", v1);
      break;
    case 2:
      sprintf(v2, "%d Human, Network", (uint8_t)byte_1AAF5D);
      break;
    case 3:
      strcpy(v2, "Modem");
      break;
    default:
      return sprintf(byte_19980B, "%s Auto Save", v2);
  }
  return sprintf(byte_19980B, "%s Auto Save", v2);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199F3A: using guessed type char gameMode_199F3A;
// 1AAF5D: using guessed type char byte_1AAF5D;


//----- (000121F0) --------------------------------------------------------
int sub_121F0()
{
  int v0; // edx
  int16_t i; // bx
  int v2; // eax

  v0 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v2 = (uint8_t*)players_197F98 + 3753 * i;
    if ( *(_BYTE *)(v2 + 40) == 100 && !*(_BYTE *)(v2 + 36) )
      ++v0;
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00012227) --------------------------------------------------------
char LoadOrResetSettings_12227()
{
  int v0; // eax
  char v1; // bl
  int v2; // eax

  v0 = fopen(aMoxSet_0,"rb");
  v1 = 0;
  if ( !v0 || (v2 = fclose(v0), LoadSettingsFile_11C39(v2), word_199CBE = 130, LOBYTE(v0) = sub_11BE4(), !(_BYTE)v0) )
    v1 = 1;
  if ( v1 )
    LOBYTE(v0) = InitDefaultSettings_127E1();
  return v0;
}
// 12697A: using guessed type int fclose(_DWORD);
// 199CBE: using guessed type int16_t word_199CBE;


//----- (00012268) --------------------------------------------------------
void ClearShips_12268()
{
  int v0; // edx
  int v1; // eax

  memset(((uint8_t*)ships_197F9C), 0, 64500);
  numShips_199994 = 0;
  do
  {
    v0 = 129 * numShips_199994;
    v1 = ((uint8_t*)ships_197F9C);
    *(_BYTE *)(v0 + ((uint8_t*)ships_197F9C) + 100) = 5;
    *(_WORD *)(v0 + v1 + 101) = -1;
    ++numShips_199994;
    *(_WORD *)(v0 + v1 + 116) = -1;
  }
  while ( numShips_199994 < 500 );
  numShips_199994 = 0;
  sub_10011B();
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000122CC) --------------------------------------------------------
char sub_122CC()
{
  char result; // al
  uint8_t* v1; // ecx
  int16_t v2; // si
  int16_t v3; // di
  uint8_t *v4; // eax
  int16_t i; // cx
  char v6; // [esp+0h] [ebp-4h]

  result = ((uint8_t*)stars_19306C);
  v6 = 0;
  v1 = ((uint8_t*)stars_19306C) + 113 * numStars_19999A;
  while ( v1 > ((uint8_t*)stars_19306C) )
  {
    v1 -= 113;
    if ( *(_BYTE *)(v1 + 40) == 9 )
    {
      v2 = Random_1247A0(5u) + 9;
      v3 = PickRandomStarPlanet_7C94E((int)(v1 - ((uint8_t*)stars_19306C)) / 113);
      ships_197F9C[numShips_199994].owner = 8;
      sub_A16BF(v2, (int)(v1 - ((uint8_t*)stars_19306C)) / 113, 0);
      *(_BYTE *)(v1 + 40) = *(_BYTE *)(v1 + 100);
      v4 = (uint8_t *)(17 * v3 + (uint8_t*)planets_1930D4);
      *(_BYTE *)(v1 + 100) = 0;
      result = UpgradeGuardedPlanet_7C9EE(v4, v2);
    }
  }
  for ( i = 0; i < numStars_19999A && !v6; ++i )
  {
    result = ((uint8_t*)stars_19306C);
    if ( stars_19306C[i].special == 11 )
    {
      ships_197F9C[numShips_199994].owner = 8;
      v6 = 1;
      result = sub_A16BF(9, i, 0);
    }
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000123CE) --------------------------------------------------------
void sub_123CE()
{
  int16_t i; // cx
  int v1; // eax
  int v2; // edx
  int16_t v3; // [esp+0h] [ebp-4h] BYREF

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = 0;
    do
    {
      v2 = (int16_t)v1++;
      *(_BYTE *)(v2 + 113 * i + ((uint8_t*)stars_19306C) + 23) = -1;
    }
    while ( (int16_t)v1 < 8 );
    sub_7862B(i, currentPlayer_19999C, &v3);
  }
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0001241A) --------------------------------------------------------
int ClearColonies_1241A()
{
  int result; // eax
  int v1; // edx

  memset((uint8_t*)colonies_192B18, 0, 90250); // cely buffer 250x361 B, viz vlna 10
  numColonies_199996 = 0;
  do
  {
    result = 361 * numColonies_199996;
    v1 = (uint8_t*)colonies_192B18;
    *(_WORD *)((uint8_t*)colonies_192B18 + result + 2) = -1;
    *(_BYTE *)(v1 + result) = -1;
    ++numColonies_199996;
    *(_WORD *)(v1 + result + 4) = -1;
  }
  while ( numColonies_199996 < 250 );
  numColonies_199996 = 0;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;



//----- (00012479) --------------------------------------------------------
// PORT (vlna 79): REKONSTRUOVANO Z ASM (0x12479..0x1279A). IDA to vzdala
// ("call analysis failed", funcsize=170) a nechala prazdny pahyl - a je
// to pritom funkce, ktera HRU SPOUSTI (generovani vesmiru + prechod do stavu
// 39). Dokud byla prazdna, po vyberu rasy a barvy vlajky se stav nezmenil,
// `MainGameLoop_1049B` se v case 13 zatocil zpatky na NEW GAME / vyber rasy a hra
// nikdy nezacala.
//
// REGISTROVE ARGUMENTY: v prologu je `push eax / push edx / push ebx`
// (spillnute registry, ktere pak telo cte jako var_8/var_C/var_10) a
// `mov word_191998, cx`. Vsechna ctyri volani v asm (main__0+2B8,
// MainGameLoop_1049B+154, HumanPlayersScreen_628E2, sub_FB7E5) plni registry stejne:
//   eax = difficulty_199CB0, edx = galaxySize_199CB2, ebx = galaxyAge_199CB3,
//   ecx = optNumPlayers_199CB1, push byte_199CB5, push byte_199CB4.
// Dva zasobnikove argumenty (`retn 8`) telo NEPOUZIVA.
void InitNewGame_12479_131(int a1, int a2, int a3, int a4, int a5, int a6)
{
  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_10 (word ptr): read as a word */
  int16_t v8;   /* var_8  = spillnute eax */
  int16_t vC;   /* var_C  = spillnute edx */
  int16_t v10;  /* var_10 = spillnute ebx */
  int16_t v4;   /* var_4  - priznak ladiciho vypisu map */
  int16_t si;   /* esi - poradi generovane mapy (ladici smycka) */
  int di;       /* edi - navratova hodnota GenerateGalaxy_7B8CD */

  (void)a5;
  (void)a6;
  v8 = (int16_t)a1;
  vC = (int16_t)a2;
  v10 = (int16_t)a3;

  dword_199CB6 = GetRandomSeed_12484C();
  v4 = 0;
  InitRandomSeed_107CA();
  stardate_192FD8 = 0x88B8;
  numPlayers_199998 = (int16_t)a4;
  ClearShips_12268();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  ClearColonies_1241A();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  si = 0;
  // asm: `mov eax, offset word_191174 / xor edx, edx / mov ebx, 42h /
  // call memset_`, tedy memset(word_199174, 0, 0x42). V originale je to
  // JEDEN souvisly 66bajtovy blok 0x199174..0x1991B5 (dalsi symbol je az
  // word_1991B6), IDA ho ale rozsekala na jedenact samostatnych promennych a
  // v portu na sebe nenavazuji. Misto slucovani do pole (nic pres nej
  // neindexuje, je to jen vynulovani) se nuluji jednotlive - efekt je stejny.
  word_199174 = 0;
  antaranOffensiveForce_199176 = 0;
  antaranDefensiveForce_199178 = 0;
  memset(word_19917A, 0, sizeof(word_19917A));
  word_199182 = 0;
  word_19918A[0] = 0;
  memset(word_19918C, 0, sizeof(word_19918C));
  memset(word_19919E, 0, sizeof(word_19919E));
  byte_1991B0 = 0;
  dword_1991B1 = 0;
  byte_1991B5 = 0;
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( gameMode_199F3A != 2 )
    currentPlayer_19999C = 0;
  LoadLeaders_1307F();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_12983(0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_103421();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_EEB3A();
  InitRandomSeed_107CA();
  dword_199CB6 = GetRandomSeed_12484C();
  do
  {
    // asm: `movsx ebx, var_8 / movsx edx, var_10 / movsx eax, var_C`, tedy
    // sub_8DAE8(eax = var_C, edx = var_10, ebx = var_8) - poradi je
    // PROHOZENE proti tomu, jak sem hodnoty prisly.
    // a4..a25 jsou v `sub_8DAE8` jen ZASOBNIKOVE SMETI (IDA z posunuteho
    // ramce vyrobila 25 parametru, telo je pouziva jako lokalni odkladiste) -
    // original jim taky nic nepredava.
    sub_8DAE8(vC, v10, v8, 0);
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    di = GenerateGalaxy_7B8CD();
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    if ( (int16_t)di )
    {
      SetPageOff_124D41();
      Fill_128C32(0, 0, 639, 479, 0);
      TogglePages_124ECB();
      TrimPlanets_8BC39(250);
      sub_8D65D();
      ValidatePlanetOrbits_78E67();
      if ( byte_199CB5 == 2 )
      {
        sub_62C70(0, 0);
        sub_63848();
      }
    }
    if ( si < (uint8_t)byte_199F2A )
    {
      // Ladici smycka "vygeneruj N map a skonci" - `byte_199F2A` nastavuje
      // jen prepinac prikazove radky, ve hre je 0, takze se neprovede.
      word_1931AC[0] = 0x21;
      word_1931AE = 0x1D;
      word_1931B0 = 0x19;
      word_1931B2 = 0x17;
      word_1931B4 = 0x15;
      word_1931B6 = 0x11;
      sub_79FDB();
      UpdateStarDisplayOwners2_8A503();
      SetPageOff_124D41();
      DrawMainScreen_84E9D();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      _wcpp_1_unwind_leave(0, 0x17, "Map:  %d", si);
      v4 = 1;
      _wcpp_1_unwind_leave(0, 0x18, "Seed: %ld", dword_199CB6);
      di = 0;
      ++si;
      sub_1101F0(0, 0, 0, 0);
    }
  }
  while ( !(int16_t)di );
  if ( v4 )
    ExitWithMessage_126487("done", 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_7CDC5();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_122CC();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_8CC15();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( byte_199CB5 == 2 )
  {
    sub_98489();
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
  }
  sub_8BB51();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_EB87D(45);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_EBA96();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  mapOriginX_19998C = 0;
  mapOriginY_199990 = 0;
  currentScreen_199A08 = 39;
  word_19A0E0 = -1;
  nullsub_3();
  sub_792C3();
  nullsub_10();
  sub_10206E();
  word_199A0E = 0;
  nullsub_3();
  sub_7962C();
  sub_C5F52();
  sub_102037();
  UpdateStarDisplayOwners2_8A503();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_E64F4();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_E5832(0, 0, 0, 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_10011B();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  UpdateAllStarSummaries_E5408();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_101E77();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( byte_199BE3 )
    sub_123CE();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_FD81C();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_E4E54();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( !g_orion150 )   /* 1.50 12759: nop */
    SaveGame_1160B(9, 0, 0, 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_11BE4();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  LoadStarBackgrounds_8DA07(0, 0, 0);
  InitMainScreenState_1279F(0);
  if ( !gameMode_199F3A )
    nullsub_1();
    if ( g_orion150 )
      Hook150_1E0380();   /* 1.50 1278A, 1278F */
    else
      SetRandomSeed_124820(dword_199CB6);
}


//----- (0001279F) --------------------------------------------------------
unsigned int InitMainScreenState_1279F(int a1)
{
  int v1; // eax
  unsigned int result; // eax

  mapOriginX_19998C = 0;
  mapOriginY_199990 = 0;
  currentScreen_199A08 = 39;
  word_19A0E0 = -1;
  nullsub_3(a1);
  v1 = sub_792C3();
  nullsub_10(v1);
  result = sub_10206E();
  word_199A0E = 0;
  return result;
}
// 586D3: using guessed type int nullsub_3(_DWORD);
// C5E9F: using guessed type int nullsub_10(_DWORD);
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A0E: using guessed type int16_t word_199A0E;
// 19A0E0: using guessed type int16_t word_19A0E0;


//----- (000127E1) --------------------------------------------------------
int InitDefaultSettings_127E1()
{
  int i; // eax
  uint64_t v1; // rax

  memset(&settings_199BDC, 0, 553);
  settings_199BDC = 1;
  byte_199BDD = 1;
  byte_199BDE = 1;
  byte_199BDF = 0;
  byte_199BE0 = 0;
  byte_199BE1 = 1;
  byte_199BE2 = 1;
  byte_199BE3 = 0;
  byte_199BE4 = 1;
  byte_199BE5 = 1;
  byte_199BE6 = 0;
  byte_199BE7 = 1;
  byte_199BE8 = 0;
  byte_199BE9 = g_orion150 ? 1 : 0;   /* 1.50 012855 */
  byte_199BEA = 0;
  byte_199BEB = 0;
  optSoundFx_199BED = 1;
  optSoundFxVolume_199BEE = 50;
  optMusic_199BEF = 1;
  optMusicVolume_199BF0 = 50;
  byte_199CAF = 1;
  word_199CBE = 130;
  byte_199BF1 = -1;
  difficulty_199CB0 = 0;
  optNumPlayers_199CB1 = 5;
  galaxySize_199CB2 = 1;
  galaxyAge_199CB3 = 1;
  byte_199CB4 = g_orion150 ? 0 : 1;   /* 1.50 0128B9 */
  byte_199CB5 = 1;
  byte_199C90 = 0;
  byte_199C91 = g_orion150 ? 1 : 0;   /* 1.50 0128CE */
  byte_199C92 = 1;
  byte_199C93 = 0;
  byte_199C94 = 0;
  word_199CBC = 1;
  word_199CBA = 2;
  /*for (i = 0; i != 370; byte_199699[i] = 0)
    i += 37;*/
  for (int slot = 0; slot < 10; slot++)
    saveSlotInfo_199699[slot].name[0] = 0;
  v1 = j___clock(370, 0, 10);
  sprintf(&byte_199BF3, "MOX-%d", (unsigned int)(v1 % 0xA));
  InitModemSettings_F46E7();
  return WriteSettings_12937();
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 199BDC: using guessed type char settings_199BDC;
// 199BDD: using guessed type char byte_199BDD;
// 199BDE: using guessed type char byte_199BDE;
// 199BDF: using guessed type char byte_199BDF;
// 199BE0: using guessed type char byte_199BE0;
// 199BE1: using guessed type char byte_199BE1;
// 199BE2: using guessed type char byte_199BE2;
// 199BE3: using guessed type char byte_199BE3;
// 199BE4: using guessed type char byte_199BE4;
// 199BE5: using guessed type char byte_199BE5;
// 199BE6: using guessed type char byte_199BE6;
// 199BE7: using guessed type char byte_199BE7;
// 199BE8: using guessed type char byte_199BE8;
// 199BE9: using guessed type char byte_199BE9;
// 199BEA: using guessed type char byte_199BEA;
// 199BEB: using guessed type char byte_199BEB;
// 199BED: using guessed type char optSoundFx_199BED;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BEF: using guessed type char optMusic_199BEF;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 199BF1: using guessed type char byte_199BF1;
// 199BF3: using guessed type char byte_199BF3;
// 199C90: using guessed type char byte_199C90;
// 199C91: using guessed type char byte_199C91;
// 199C92: using guessed type char byte_199C92;
// 199C93: using guessed type char byte_199C93;
// 199C94: using guessed type char byte_199C94;
// 199CAF: using guessed type char byte_199CAF;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 199CB2: using guessed type char galaxySize_199CB2;
// 199CB3: using guessed type char galaxyAge_199CB3;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;
// 199CBA: using guessed type int16_t word_199CBA;
// 199CBC: using guessed type int16_t word_199CBC;
// 199CBE: using guessed type int16_t word_199CBE;


//----- (00012937) --------------------------------------------------------
int WriteSettings_12937()
{
  int v0; // esi

    v0 = fopen(aMoxSet_1, aWb);
  if ( !v0 )
    ExitWithMessage_126487(aUnableToOpenMo, (int)aWb_0);
  fwrite(&settings_199BDC, 553, 1, v0);
  fflush(v0);
  return fclose(v0);
}
// 12697A: using guessed type int fclose(_DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 129FE9: using guessed type int fflush(_DWORD);
// 199BDC: using guessed type char settings_199BDC;


//----- (00012983) --------------------------------------------------------
void sub_12983(int16_t *a1)
{
  int v1; // ebx
  int v2 = 0; // esi
  int v3; // edx
  int16_t *v4; // edi
  int v5; // ebx
  _DWORD *v6; // eax
  int v7; // eax
  _BYTE *v8; // eax
  int16_t v9; // dx
  int16_t j; // ax
  int v11; // eax
  _BYTE *v12; // edx
  _BYTE *v13; // eax
  int v14; // eax
  int v15; // edx
  int v16; // esi
  _BYTE *v17; // eax
  int v18; // ebx
  int v19; // eax
  int16_t k; // cx
  int16_t v21; // si
  int16_t m; // ax
  int v23; // edi
  int v24; // eax
  int16_t v25; // ax
  int16_t *v26; // edi
  char v27; // al
  int v28; // eax
  int n; // edx
  int v30; // eax
  char *v31; // eax
  int ii; // eax
  int v33; // ecx
  int v34; // eax
  int16_t v35; // ax
  int v36; // eax
  int v37; // eax
  int v38; // ebx
  int v39; // edx
  int v40; // eax
  int v41; // eax
  int16_t *v42; // [esp-4h] [ebp-14h]
  int16_t *v43; // [esp-4h] [ebp-14h]
  int v44; // [esp+4h] [ebp-Ch]
  int16_t v45; // [esp+8h] [ebp-8h]
  int i; // [esp+Ch] [ebp-4h]

  v1 = (uint8_t*)dword_192EE8;
  LOWORD(v2) = 1;
  dword_19B7DC[0] = (int)LbxReloadRecords_126BDD((int)aRacestufLbx, 7, (uint8_t*)dword_192EE8, 0, 1u, 31);
  ServiceAudioTick_FE8BE(dword_19B7DC[0], 7, v1, a1);
  do
  {
    v3 = 7;
    v4 = (int16_t *)(int16_t)v2;
    v5 = (uint8_t*)dword_192EE8;
    v6 = LbxReloadNextRecords_126C37((int)aRacestufLbx, 7, (uint8_t*)dword_192EE8, (int16_t)v2, 1u, 31);
    LOWORD(v2) = v2 + 1;
    dword_19B7DC[(_DWORD)v4] = (int)v6;
    ServiceAudioTick_FE8BE((int)v6, 7, v5, v4);
  }
  while ( (int16_t)v2 < 13 );
  Hook150_1E12FB(0, 7, v5, v4);   /* 1.50 0129E7 */
  for ( i = 0; (int16_t)i < numPlayers_199998; ++i )
  {
    v8 = (_BYTE *)((uint8_t*)players_197F98 + 3753 * (int16_t)i);
    if ( v8[40] == 100 )
    {
      v3 = (int)(v8 + 2207);
      v5 = 31;
      MemCopy_12779E(v8 + 2238, v8 + 2207, 0x1Fu);
    }
    else
    {
      do
      {
        v9 = 1;
        v45 = Random_1247A0(0xDu) - 1;
        for ( j = 0; j < (int16_t)i && v9; ++j )
        {
          if ( players_197F98[j].picture == v45 )
            v9 = 0;
        }
      }
      while ( !v9 );
      v44 = 3753 * (int16_t)i;
      v11 = v44 + (uint8_t*)players_197F98;
      *(_BYTE *)(v11 + 37) = v45;
      v42 = (int16_t *)(v11 + 21);
      strcpy((char *)(v11 + 21), (char *)dword_192630[v45]);
      MemCopy_12779E((_BYTE *)(v44 + (uint8_t*)players_197F98 + 2207), (_BYTE *)dword_19B7DC[v45], 0x1Fu);
      v12 = (_BYTE *)dword_19B7DC[v45];
      v13 = MemCopy_12779E((_BYTE *)(v44 + (uint8_t*)players_197F98 + 2238), v12, 0x1Fu);
      ServiceAudioTick_FE8BE((int)v13, (int)v12, 31, v42);
      v14 = sub_150FB((int16_t)i);
      ServiceAudioTick_FE8BE(v14, (int)v12, 31, v42);
      v15 = 1;
      v16 = v44 + (uint8_t*)players_197F98 + 2207;
      do
      {
        v17 = (_BYTE *)(v16 + (int16_t)v15);
        if ( *v17 )
          *v17 = byte_17D1F9[3 * (int16_t)v15 + (char)*v17];
        else
          *v17 = 0;
        v18 = (int16_t)v15;
        v19 = (int16_t)v15 + (uint8_t*)players_197F98 + 3753 * (int16_t)i;
        if ( *(_BYTE *)(v19 + 2238) )
        {
          v18 = 3 * (int16_t)v15;
          LOBYTE(v18) = byte_17D1F9[*(char *)(v19 + 2238) + v18];
          *(_BYTE *)(v19 + 2238) = v18;
        }
        else
        {
          *(_BYTE *)(v19 + 2238) = 0;
        }
        ++v15;
      }
      while ( (int16_t)v15 < 10 );
      ServiceAudioTick_FE8BE(v19, v15, v18, v42);
      for ( k = Random_1247A0(8u) - 1; ; k = v15 )
      {
        v21 = 0;
        for ( m = 0; m < (int16_t)i; ++m )
        {
          v18 = 3753 * m;
          HIWORD(v15) = HIWORD(players_197F98);
          LOWORD(v15) = *(uint8_t *)((uint8_t*)players_197F98 + v18 + 38);
          if ( (_WORD)v15 == k )
            v21 = 1;
        }
        if ( !v21 )
          break;
        v18 = 8;
        v15 = (k + 1) % 8;
      }
      v23 = 3753 * (int16_t)i;
      v24 = (uint8_t*)players_197F98;
      *(_BYTE *)(v23 + (uint8_t*)players_197F98 + 38) = k;
      ServiceAudioTick_FE8BE(v24, v15, v18, (int16_t *)v23);
      MarkBlock_1112EC(mainPool_192ED4, v15);
      v25 = Random_1247A0(8u);
      v5 = mainPool_192ED4;
      v3 = 0;
      v2 = (int)LbxReloadNextRecords_126C37((int)aRacenameLbx, 0, mainPool_192ED4, (int16_t)(8 * v45 + v25 - 1), 1u, 20);
      ServiceAudioTick_FE8BE(v2, 0, v5, (int16_t *)v23);
      ReleaseBlock_1113CC(mainPool_192ED4, 0);
      v26 = (int16_t *)((uint8_t*)players_197F98 + v23 + 1);
      v43 = v26;
      do
      {
        v27 = *(_BYTE *)v2++;
        *(_BYTE *)v26 = v27;
        v26 = (int16_t *)((char *)v26 + 1);
      }
      while ( v27 );
      v4 = v43;
    }
  }
  ServiceAudioTick_FE8BE(i, v3, v5, v4);
  v28 = sub_589D6();
  ServiceAudioTick_FE8BE(v28, v3, v5, v4);
  for ( n = 0; (int16_t)n < numPlayers_199998; ++n )
  {
    v4 = (int16_t *)(3753 * (int16_t)n);
    v30 = (int)v4 + (uint8_t*)players_197F98;
    *(_BYTE *)(v30 + 1441) = -1;
    *(_BYTE *)(v30 + 1438) = -1;
    *(_BYTE *)((int16_t)n + v30 + 1412) = 1;
    *(_BYTE *)(v30 + 45) = 0;
    *(_DWORD *)(v30 + 50) = 50;
    ServiceAudioTick_FE8BE(v30, n, v5, v4);
    v31 = (intptr_t)v4 + (uint8_t*)players_197F98;
    v31[(int16_t)n + 3671] = 0;
    v31[3679] = 79;
    v31[3680] = 0;
    *((_WORD *)v31 + 27) = 0;
    for ( ii = 0; (int16_t)ii < numPlayers_199998; ++ii )
    {
      v33 = 4 * (int16_t)ii + 3753 * (int16_t)n + (uint8_t*)players_197F98;
      v5 = stardate_192FD8;
      *(_DWORD *)(v33 + 553) = stardate_192FD8;
    }
    ServiceAudioTick_FE8BE(ii, n, v5, v4);
    sub_5E55F(n);
    ServiceAudioTick_FE8BE(0, n, v5, v4);
    sub_54FBF(n);
    v35 = sub_5709F(n);   /* vlna 150: asm `movsx esi, ax; imul esi, 0Ah` */
    v2 = 10 * v35;
    HIWORD(v5) = HIWORD(players_197F98);
    v36 = (uint8_t*)players_197F98 + 3753 * (int16_t)n;
    LOWORD(v5) = *(int16_t *)((char *)word_17FFEA + v2);
    *(_WORD *)(v36 + 804) = v5;
  }
  v37 = currentPlayer_19999C;
  v38 = (uint8_t*)players_197F98;
  v39 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
  *(_BYTE *)(v39 + currentPlayer_19999C + 1412) = 1;
  ServiceAudioTick_FE8BE(v37, v39, v38, v4);
  AssignHomeStarNames_7AC71();
  ServiceAudioTick_FE8BE(0, v39, v38, v4);
  v41 = sub_4D78E(v2);
  ServiceAudioTick_FE8BE(v41, v39, v38, v4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x123C7 je epilog funkce */
}
// 17FFEA: using guessed type int16_t word_17FFEA[];
// 192630: using guessed type int dword_192630[];
// 192ED4: using guessed type int mainPool_192ED4;
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19B7DC: using guessed type int dword_19B7DC[13];


//----- (00012D75) --------------------------------------------------------
int sub_12D75(int a1, int a2, int a3)
{
  int16_t v3; // si
  int16_t v4; // di
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int i; // edx
  int result; // eax
  int v10; // [esp+0h] [ebp-4h]

  v3 = a1;
  v4 = a2;
  v10 = 361 * a1;
  memset(361 * a1 + (uint8_t*)colonies_192B18, 0, 361);
  v5 = (uint8_t*)planets_1930D4 + 17 * a2;
  v6 = v10 + (uint8_t*)colonies_192B18;
  *(_WORD *)v5 = v3;
  *(_WORD *)(v6 + 4) = -1;
  *(_WORD *)(v6 + 2) = v4;
  *(_BYTE *)v6 = a3;
  v7 = ((uint8_t*)stars_19306C) + 113 * *(uint8_t *)(v5 + 2);
  *(_BYTE *)(v7 + 51) |= 1 << a3;
  for ( i = 0; i != 14; *(_WORD *)(i + v10 + (uint8_t*)colonies_192B18 + 275) = -1 )
  {
    i += 2;
    result = v10 + (uint8_t*)colonies_192B18;
  }
  *(_BYTE *)(result + 303) = 4;
  *(_WORD *)(result + 291) = -1;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00012E08) --------------------------------------------------------
int sub_12E08( int a1, int a2)
{
  char *v2; // eax
  char *v3; // edi
  int v4; // eax
  char v5; // bl
  int v6; // eax
  int v7; // edx
  int16_t v8; // bx
  int v9; // eax
  int16_t v10; // dx
  char v11; // dl
  int v12; // eax
  int v13; // ebx
  int v14; // edx
  int v15; // eax
  int v16; // ebx
  int v17; // eax
  int v18; // ebx
  int v19; // edx
  int v20; // eax
  int v21; // ebx
  char v22; // dl
  char v23; // dl
  int result; // eax
  char v26[8]; // [esp+4h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  itoa(numShips_199994, v26, 10, a2);
  v2 = (char *)(((uint8_t*)ships_197F9C) + 129 * numShips_199994);
  strcpy(v2, "Ship No:");
  v3 = v2 - 1;
  do
    ++v3;
  while ( *v3 );
  strcpy(v3, v26);
  v4 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  *(_BYTE *)(v4 + 100) = 0;
  *(_WORD *)(v4 + 101) = a2;
  *(_BYTE *)(v4 + 99) = a1;
  v5 = Random_1247A0(5u);
  v6 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  *(_BYTE *)(v6 + 16) = v5 - 1;
  v7 = ((uint8_t*)stars_19306C) + 113 * a2;
  *(_WORD *)(v6 + 103) = *(_WORD *)(v7 + 15);
  *(_WORD *)(v6 + 105) = *(_WORD *)(v7 + 17);
  v8 = Random_1247A0(0x79u);
  v9 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
  *(_WORD *)(v9 + 114) = v8 - 1;
  if ( (uint8_t)players_197F98[a1].traits[30] )
  {
    if ( *(int16_t *)(v9 + 114) <= 20 )
      v10 = 20;
    else
      v10 = *(_WORD *)(v9 + 114);
    ships_197F9C[numShips_199994].crewExp = v10;
  }
  v11 = sub_75999(ships_197F9C[numShips_199994].crewExp, ((uint8_t*)ships_197F9C));
  v12 = 129 * numShips_199994;
  v13 = ((uint8_t*)ships_197F9C);
  *(_BYTE *)(((uint8_t*)ships_197F9C) + v12 + 18) = 1;
  *(_BYTE *)(v13 + v12 + 19) = 2;
  *(_BYTE *)(v13 + v12 + 21) = 1;
  *(_BYTE *)(v13 + v12 + 22) = 1;
  *(_WORD *)(v13 + v12 + 116) = -1;
  *(_WORD *)(v13 + v12 + 28) = 3;
  *(_BYTE *)(v13 + v12 + 30) = 3;
  *(_BYTE *)(v13 + v12 + 32) = 1;
  *(_WORD *)(v13 + v12 + 33) = 64;
  *(_WORD *)(v13 + v12 + 36) = 14;
  *(_BYTE *)(v13 + v12 + 38) = 5;
  *(_BYTE *)(v13 + v12 + 43) = 5;
  *(_BYTE *)(v13 + v12 + 40) = 15;
  *(_WORD *)(v13 + v12 + 41) = 0;
  *(_BYTE *)(v13 + v12 + 113) = v11;
  v14 = 2;
  do
  {
    v15 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
    v16 = (int16_t)v14;
    *(_WORD *)(v15 + 8 * (int16_t)v14 + 28) = 0;
    *(_BYTE *)(v15 + 8 * (int16_t)v14 + 30) = 0;
    *(_BYTE *)(v15 + 8 * (int16_t)v14++ + 32) = 1;
    *(_WORD *)(v15 + 8 * v16 + 33) = 64;
  }
  while ( (int16_t)v14 < 8 );
  v17 = 0;
  do
  {
    v18 = (int16_t)v17++;
    *(_BYTE *)(((uint8_t*)ships_197F9C) + 129 * numShips_199994 + v18 + 23) = 0;
  }
  while ( (int16_t)v17 < 5 );
  v19 = 0;
  do
  {
    v20 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
    v21 = (int16_t)v19++;
    *(_BYTE *)(v21 + v20 + 118) = 0;
  }
  while ( (int16_t)v19 < 5 );
  *(_WORD *)(v20 + 123) = 0;
  *(_WORD *)(v20 + 125) = 0;
  v22 = 8 * *(_BYTE *)(v20 + 16);
  v23 = Random_1247A0(8u) - 1 + v22;
  result = 129 * numShips_199994++;
  *(_BYTE *)(((uint8_t*)ships_197F9C) + result + 92) = v23;
  return result;
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (0001307F) --------------------------------------------------------
void LoadLeaders_1307F()
{
  _DWORD *v0; // eax
  int16_t *v1; // edi
  int16_t v2; // si
  int v3; // edx
  int v4; // ebx
  int v5; // eax
  int v6; // [esp-4h] [ebp-18h]
  _DWORD v7[5]; // [esp+0h] [ebp-14h] BYREF

  GetHeroDataLbxName_7AAD3(v7);
  v0 = LbxReloadRecords_126BDD((int)v7, 0, mainPool_192ED4, 0, 0x43u, 59);
  v6 = leaders_1930DC;
  qmemcpy((void *)leaders_1930DC, v0, 0xF71u);
  v1 = (int16_t *)v6;
  v2 = 0;
  while ( 1 )
  {
    switch ( v2 )
    {
      case ')':
        sub_93EB2((_DWORD *)(leaders_1930DC + 2461), (_DWORD *)(leaders_1930DC + 2457), 2, 5, 1);
        break;
      case '4':
        sub_93EB2((_DWORD *)(leaders_1930DC + 3110), (_DWORD *)(leaders_1930DC + 3106), 1, 5, 1);
        break;
      case 'A':
        *(_BYTE *)(leaders_1930DC + 3881) = g_orion150 ? Random_1247A0(0x65u) : Random_1247A0(0x66u) - 1;   /* 1.50 013118, 013128 */
        *(_BYTE *)(leaders_1930DC + 3882) = Random_1247A0(0x66u) + 101;
        break;
    }
    v3 = 59 * v2;
    v4 = sub_946B7(v2);
    v5 = leaders_1930DC;
    ++v2;
    *(_WORD *)(v3 + leaders_1930DC + 50) = v4;
    ServiceAudioTick_FE8BE(v5, v3, v4, v1);
    // PORT (vlna 79): `JUMPOUT(0x123C7)` byl NO-OP, takze se `while (1)`
    // nikdy neukoncil a nacitani tabulky technologii se zatocilo donekonecna
    // (zmereno: hra po vyberu barvy vlajky zamrzla prave tady).
    // `locret_123C7` je `leave / pop edi,esi,edx,ecx,ebx / retn`, tedy navrat.
    if ( v2 >= 67 )
      return;
  }
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00013174) --------------------------------------------------------
int sub_13174(int a1, int a2, int16_t *a3)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  v3 = LoadMainScreenGraphics_131C2(a3);
  ServiceAudioTick_FE8BE(v3, a1, a2, a3);
  v4 = sub_BBC16();
  ServiceAudioTick_FE8BE(v4, a1, a2, a3);
  if ( g_orion150 )
    sub_1E0622(0, 0, 0, 0);   /* 1.50 1318A: call sub_1E0622 */
  else
    InitTechTables_5E1E3(0, a1, a2, a3);
  ServiceAudioTick_FE8BE(0, a1, a2, a3);
  v7 = GetRemainingBlockSpace_111499(dword_192EF4);
  mainPool_192ED4 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EF4, v7 - 12);
  return memset(mainPool_192ED4 + 12, 0, 20);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 192EF4: using guessed type int dword_192EF4;


//----- (000131C2) --------------------------------------------------------
int LoadMainScreenGraphics_131C2(int16_t *a1)
{
  int v1; // edx
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // ebx
  _DWORD *v7; // eax
  int v8; // ebx
  int16_t v9; // cx
  int v10; // edx
  int v11; // eax
  int v12; // eax
  int v13; // esi
  _DWORD *v14; // eax
  int v15; // esi
  int v16; // ebx
  int v17; // edx
  int v18; // eax
  int v19; // ecx
  int v20; // ecx
  int v21; // edi
  _DWORD *v22; // eax
  int v23; // ecx
  int v24; // esi
  int16_t v25; // si
  int v26; // ecx
  _DWORD *v27; // eax
  int v28; // edi
  int16_t i; // [esp+0h] [ebp-8h]
  int v31; // [esp+4h] [ebp-4h]

  GetRemainingBlockSpace_111499(dword_192EF4);
  dword_192EEC = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 1, dword_192EF4);
  dword_192E7C = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 2, dword_192EF4);
  dword_192F10 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 3, dword_192EF4);
  dword_1932C8 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 4, dword_192EF4);
  dword_192ED8 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 5, dword_192EF4);
  dword_192EF8 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 6, dword_192EF4);
  dword_192F00 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 7, dword_192EF4);
  dword_1932A8 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 8, dword_192EF4);
  dword_192E8C = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 9, dword_192EF4);
  dword_192EC4 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 10, dword_192EF4);
  dword_19340C = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 11, dword_192EF4);
  dword_1933F0 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 12, dword_192EF4);
  v1 = 0;
  do
  {
    v2 = 0;
    do
      ++v2;
    while ( (int16_t)v2 < 4 );
    ++v1;
  }
  while ( (int16_t)v1 < 4 );
  v3 = 0;
  do
    ++v3;
  while ( (int16_t)v3 < 8 );
  v4 = 0;
  do
    ++v4;
  while ( (int16_t)v4 < 8 );
  GetRemainingBlockSpace_111499(dword_192EF4);
  v5 = 0;
  do
    ++v5;
  while ( (int16_t)v5 < 5 );
  v6 = dword_192EF4;
  dword_193080 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 82, dword_192EF4);
  ServiceAudioTick_FE8BE(dword_193080, 82, v6, a1);
  GetRemainingBlockSpace_111499(dword_192EF4);
  dword_1930A8 = 0;
  dword_193294 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 58, dword_192EF4);
  v7 = LbxReloadNext_126B42((int)aBuffer0Lbx, 59, dword_192EF4);
  v8 = dword_192EF4;
  dword_1932A4 = (int)v7;
  dword_19328C = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 60, dword_192EF4);
  ServiceAudioTick_FE8BE(dword_19328C, 61, v8, a1);
  dword_193284 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 61, dword_192EF4);
  dword_1932A0 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 62, dword_192EF4);
  dword_1932C0 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 63, dword_192EF4);
  dword_193290 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 64, dword_192EF4);
  dword_1932B4 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 65, dword_192EF4);
  dword_193278 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 66, dword_192EF4);
  dword_1932C4 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 67, dword_192EF4);
  dword_19329C = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 68, dword_192EF4);
  dword_1932B8 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 69, dword_192EF4);
  dword_193280 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 70, dword_192EF4);
  dword_193288 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 71, dword_192EF4);
  v9 = 205;
  dword_1931B8 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, 72, dword_192EF4);
  v10 = 0;
  GetRemainingBlockSpace_111499(dword_192EF4);
  do
  {
    v11 = 0;
    do
    {
      ++v11;
      ++v9;
    }
    while ( (int16_t)v11 < 4 );
    ++v10;
  }
  while ( (int16_t)v10 < 8 );
  v12 = 0;
  do
  {
    ++v12;
    ++v9;
  }
  while ( (int16_t)v12 < 4 );
  for ( i = 0; i < 6; ++i )
  {
    v31 = 0;
    do
    {
      v13 = (int16_t)v31;
      v14 = LbxReloadNext_126B42((int)aBuffer0Lbx, v9, dword_192EF4);
      ++v31;
      v15 = 16 * i + 4 * v13;
      v16 = dword_192EF4;
      v17 = v9;
      *(int *)((char *)dword_190518 + v15) = (int)v14;
      ++v9;
      *(int *)((char *)dword_190598 + v15) = (int)LbxReloadNext_126B42((int)aBuffer0Lbx, v17, v16);
    }
    while ( (int16_t)v31 < 4 );
  }
  GetRemainingBlockSpace_111499(dword_192EF4);
  v18 = 0;
  do
  {
    v19 = 0;
    do
      ++v19;
    while ( (int16_t)v19 < 6 );
    ++v18;
  }
  while ( (int16_t)v18 < 6 );
  v20 = 0;
  do
    ++v20;
  while ( (int16_t)v20 < 21 );
  word_19996E = 33;
  word_199954 = 33;
  v21 = 1;
  ServiceAudioTick_FE8BE(v18, v17, v16, (int16_t *)1);
  v23 = 0;
  do
  {
    ServiceAudioTick_FE8BE(0, v17, v16, (int16_t *)v21);
    v16 = dword_192EF4;
    v17 = (int16_t)v21;
    v22 = LbxReloadNext_126B42((int)aGstarLbx, (int16_t)v21, dword_192EF4);
    v24 = (int16_t)v23;
    ++v21;
    ++v23;
    dword_197490[v24] = (int)v22;
  }
  while ( (int16_t)v23 < 11 );
  v25 = 265;
  v26 = 0;
  dword_19D214 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EF4, 220);
  do
  {
    v27 = LbxReloadNext_126B42((int)aBuffer0Lbx, v25, dword_192EF4);
    v28 = (int16_t)v26;
    ++v25;
    ++v26;
    dword_19C128[v28] = (int)v27;
  }
  while ( (int16_t)v26 < 8 );
  return GetRemainingBlockSpace_111499(dword_192EF4);
}
// 190518: using guessed type int dword_190518[32];
// 190598: using guessed type int dword_190598[24];
// 192E7C: using guessed type int dword_192E7C;
// 192E8C: using guessed type int dword_192E8C;
// 192EC4: using guessed type int dword_192EC4;
// 192ED8: using guessed type int dword_192ED8;
// 192EEC: using guessed type int dword_192EEC;
// 192EF4: using guessed type int dword_192EF4;
// 192EF8: using guessed type int dword_192EF8;
// 192F00: using guessed type int dword_192F00;
// 192F10: using guessed type int dword_192F10;
// 193080: using guessed type int dword_193080;
// 1930A8: using guessed type int dword_1930A8;
// 1931B8: using guessed type int dword_1931B8;
// 193278: using guessed type int dword_193278;
// 193280: using guessed type int dword_193280;
// 193284: using guessed type int dword_193284;
// 193288: using guessed type int dword_193288;
// 19328C: using guessed type int dword_19328C;
// 193290: using guessed type int dword_193290;
// 193294: using guessed type int dword_193294;
// 19329C: using guessed type int dword_19329C;
// 1932A0: using guessed type int dword_1932A0;
// 1932A4: using guessed type int dword_1932A4;
// 1932A8: using guessed type int dword_1932A8;
// 1932B4: using guessed type int dword_1932B4;
// 1932B8: using guessed type int dword_1932B8;
// 1932C0: using guessed type int dword_1932C0;
// 1932C4: using guessed type int dword_1932C4;
// 1932C8: using guessed type int dword_1932C8;
// 1933F0: using guessed type int dword_1933F0;
// 19340C: using guessed type int dword_19340C;
// 197490: using guessed type int dword_197490[62];
// 199954: using guessed type int16_t word_199954;
// 19996E: using guessed type int16_t word_19996E;
// 19C128: using guessed type int dword_19C128[8];
// 19D214: using guessed type int dword_19D214;


//----- (00013652) --------------------------------------------------------
int LoadRaceStrings_13652()
{
  int v0; // ebx
  _DWORD *v1; // esi
  int result; // eax
  _BYTE *v3; // edx
  int v4; // ecx

  v0 = 1;
  v1 = LbxReload_126AFD((int)aRacestufLbx_0, (int16_t)((uint8_t)language_199CAE + 8), dword_19A00C);
  dword_192190[0] = (int)v1;
  result = 0;
  do
  {
    while ( *((_BYTE *)v1 + (int16_t)result) )
      ++result;
    while ( 1 )
    {
      v3 = (char *)v1 + (int16_t)result;
      if ( *v3 )
        break;
      ++result;
    }
    v4 = (int16_t)v0++;
    dword_192190[v4] = (int)v3;
  }
  while ( (int16_t)v0 < 32 );
  return result;
}
// 192190: using guessed type int dword_192190[31];
// 199CAE: using guessed type char language_199CAE;
// 19A00C: using guessed type int dword_19A00C;


//----- (000136B3) --------------------------------------------------------
int16_t ProcessTurn_136B3(
        int a1,
        int a2,
        int a3,
        int a4,
        int16_t *a5, int a6)
{
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int i; // edx
  int16_t result; // ax

  g_rngLogArmed = 1;   /* TOOL (wave 182): REORION2_RNG_LOG starts at the first turn */
  if ( (uint8_t)gameMode_199F3A <= 1u )
  {
    Hook150_1E2FE7((uint8_t)gameMode_199F3A);   /* 1.50 0136BD */
    a1 = 1;
    AssignAutoFunction_1191CA((int)nullsub_15, 1);
  }
  sub_EEB3A();
  if ( byte_199CAF && !byte_1991B0 )
    UpdateAntarans_63D92((int16_t)a5);
  if ( g_orion150 )   /* 1.50 0136E9, 013765, 01376B: the order of the turn steps */
  {
    sub_D3D34(0, (uint16_t)a5);
    sub_1FFED();
    sub_1FD80();
    sub_5090C();
    sub_252A7(a4);
    sub_4DD6B();
    sub_D7439();
    v8 = sub_CFCB6(0, a1, a3, a5);
    sub_D6F67(v8, a5);
    sub_DBB29(a5);
    UpdateAIPlayers_E67F6();
    sub_DCA69();
    DestroyScrappedShips_EDF92((uint16_t)a5);
    sub_FD81C();
    sub_101E77();
    sub_FFEEA();
    sub_10192B();
    v10 = RecalculateAllColonies_E2B31(v10, (uint16_t)a5);
    sub_E4F49(a5);
    sub_E3FDC((uint16_t)a5);
    sub_E4DC9();
    v9 = sub_D574D(v9, a1);
    sub_E9D62(a2, a5);
    sub_DCBB0();
    StartRandomEvent_2230A(a6);
    sub_100828();   /* sub_1E2CEE */
    sub_14A27();
    UpdateRandomEvents_206A2((uint16_t)a5);
    sub_ED8BF((uint16_t)a5);
    goto LABEL_E5097;
  }
  sub_DCBB0();
  sub_D3D34(0, (uint16_t)a5);
  sub_1FFED();
  sub_1FD80();
  sub_5090C();
  sub_252A7(a4);
  sub_4DD6B();
  sub_D7439();
  v8 = sub_CFCB6(0, a1, a3, a5);
  sub_D6F67(v8, a5);
  sub_DBB29(a5);
  UpdateAIPlayers_E67F6();
  sub_DCA69();
  DestroyScrappedShips_EDF92((uint16_t)a5);
  sub_FD81C();
  sub_101E77();
  sub_FFEEA();
  sub_10192B();
  sub_E3FDC((uint16_t)a5);
  sub_E4DC9();
  v9 = sub_D574D(v9, a1);   /* 13751 */
  sub_E9D62(a2, a5);
  StartRandomEvent_2230A(a6);
  sub_14A27();
  UpdateRandomEvents_206A2((uint16_t)a5);
  sub_ED8BF((uint16_t)a5);
  v10 = RecalculateAllColonies_E2B31(v10, (uint16_t)a5);   /* 1376F */
  sub_E4F49(a5);   /* wave 181: asm order - after RecalculateAllColonies_E2B31, not after sub_10192B */
LABEL_E5097:
  UpdateStarBlockades_E5097();
  v11 = sub_FF212();
  RecalculateAllColonies_E2B31(v11, (uint16_t)a5);
  sub_10011B();
  sub_92FDA();
  UpdateLeaderTimers_934CF((uint16_t)a5);
  sub_ED44A();
  UpgradeShipDrives_580F5();
  v12 = sub_E64F4();
  sub_EB192(v12);
  sub_50B57();
  sub_10087D();
  sub_4EB06();
  sub_4DAB2();
  if ( !gameMode_199F3A && !cheatUsed_1ACE74 )
    CheckCouncilMeeting_168AF(a5);
  for ( i = 0; i < numPlayers_199998; ++i )
    RollLeaderOffer_97A66(i);
  sub_EF827();
  if ( !IsMemPoolReady_110B5C() )
    sub_92C87();
  result = sub_10208A();
  ++stardate_192FD8;
  if ( !byte_19C196 )
    return SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  return result;
}
// FE8D4: using guessed type int nullsub_15(_DWORD, _DWORD);
// 192FD8: using guessed type int stardate_192FD8;
// 1991B0: using guessed type char byte_1991B0;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CAF: using guessed type char byte_199CAF;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C196: using guessed type char byte_19C196;
// 1ACE74: using guessed type char cheatUsed_1ACE74;


//----- (00013822) --------------------------------------------------------
void AutoSave_13822(int a1, int a2, int a3, int a4)
{
  uint8_t v4; // al

  v4 = g_orion150 ? 1 : 4;   /* 1.50 013827: the auto save every turn */
  if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 )
    v4 = 1;
  if ( byte_199BE7 )
  {
    if ( !(stardate_192FD8 % v4) )
    {
      strcpy(byte_19980B, "(Auto Save)");
      SaveGame_1160B(9, 0, v4, a4);
    }
  }
}
// 192FD8: using guessed type int stardate_192FD8;
// 199BE7: using guessed type char byte_199BE7;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (00013870) --------------------------------------------------------
int EndTurn_13870(
        int a1,
        int a2,
        int a3,
        int a4,
        int a5,
        int16_t *a6, int a7)
{
  int v7 = 0; // eax
  int v8; // eax
  int16_t v9; // bx
  unsigned int v10; // ebx
  int result; // eax
  int v12; // edx

  if ( (uint8_t)gameMode_199F3A <= 1u )
    AutoSave_13822(a1, a2, a4, a3);
  ValidatePlanetOrbits_78E67();
  ProcessTurn_136B3(a2, a3, a4, a5, a6, a7);
  currentScreen_199A08 = returnScreen_199A10;
  if ( gameMode_199F3A != 2 && gameMode_199F3A != 3 && !cheatUsed_1ACE74 )
  {
    if ( (int16_t)CountAliveHumans_E505E() < 1 )
    {
      FadeOut_C5BB9();
      SetPageOff_124D41();
      LOBYTE(v7) = Fill_128C32(0, 0, 639, 479, 0);
      TogglePagesWithAudio_1077D(0, 0, 639, a6);
      CopyOffToBack_124DEC();
      sub_124C08();
LABEL_8:
      PlayLoserFinale_C6762();
LABEL_9:
      v8 = currentPlayer_19999C;
LABEL_10:
      GameOverScreen_9F712(v8, a6);
      currentScreen_199A08 = 10;
      goto LABEL_20;
    }
    if ( (int16_t)CountAlivePlayers_E502A() <= 1 )
    {
      v9 = FindSurvivingPlayer_139E8();
      FadeOut_C5BB9();
      PlayGenericWinFinale_C671B();
      v8 = v9;
      goto LABEL_10;
    }
    if ( word_19A0E0 != -1 )
    {
      if ( word_19A0E0 == currentPlayer_19999C )
        goto LABEL_9;
      goto LABEL_8;
    }
    v10 = 3753 * numPlayers_199998 + (uint8_t*)players_197F98;
    while ( v10 > (uint8_t*)players_197F98 )
    {
      v10 -= 3753;
      if ( *(_BYTE *)(v10 + 496) )
      {
        DeactivateAutoFunction_119281();
        PlayAntaranWinFinale_C673D();
        GameOverScreen_9F712((int16_t)((int)((uint8_t*)v10 - (uint8_t*)players_197F98) / 3753), a6);
        currentScreen_199A08 = 10;
      }
    }
  }
LABEL_20:
  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    v12 = 3753 * (int16_t)result;
    *(_BYTE *)(v12 + (uint8_t*)players_197F98 + 45) = 0;
  }
  word_1999E2 = -1;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999E2: using guessed type int16_t word_1999E2;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A0E0: using guessed type int16_t word_19A0E0;
// 1ACE74: using guessed type char cheatUsed_1ACE74;


//----- (000139E8) --------------------------------------------------------
int FindSurvivingPlayer_139E8()
{
  int v0; // ebx
  int i; // edx
  int v2; // eax

  v0 = -1;
  if ( word_19A0E0 == -1 )
  {
    for ( i = 0; (int16_t)i < numPlayers_199998; ++i )
    {
      v2 = 3753 * (int16_t)i + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v2 + 496) || !*(_BYTE *)(v2 + 36) )
        v0 = i;
    }
  }
  else
  {
    LOWORD(v0) = word_19A0E0;
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19A0E0: using guessed type int16_t word_19A0E0;


//----- (00013A3D) --------------------------------------------------------
int64_t CreateColony_13A3D( int a1, int a2, int a3)
{
  int v3; // esi
  int v4; // ebx
  int v5; // eax
  int v6; // ebx
  int v7; // ecx
  char *v8; // ebx
  int v9; // eax
  int v10; // ebx
  int v11; // eax
  int v12; // eax
  int v13; // edi
  int v14; // ecx
  int v15; // ebx
  int v16; // ebx
  int v17; // eax
  int v18; // eax
  int v19; // ecx
  unsigned int v20; // ebx
  char v21; // al
  int v22; // eax
  _BOOL1 v23; // zf
  _BOOL1 v24; // zf
  int v25; // esi
  int v26; // eax
  int v27; // ecx
  int v28; // edx
  int v31; // [esp+Ch] [ebp-18h]
  int v32; // [esp+10h] [ebp-14h]
  int v33; // [esp+14h] [ebp-10h]
  int16_t v34; // [esp+18h] [ebp-Ch]
  char v35; // [esp+1Ch] [ebp-8h]

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  v3 = numColonies_199996;
  v4 = 361 * numColonies_199996++;
  v34 = 0;
  memset((uint8_t*)colonies_192B18 + v4, 0, 361);
  if ( byte_182978 )
  {
    _wcpp_1_unwind_leave(0, 0, "INITING HOMEWORLD ph:%d pl:%d num:%d", a1, a2, numColonies_199996);
    DebugPause_6497C();
  }
  sub_12D75(v3, a1, a2);
  SetCurrentColony_BB16A(v3);
  v5 = (uint8_t*)planets_1930D4 + 17 * a1;
  v6 = 113 * *(uint8_t *)(v5 + 2) + ((uint8_t*)stars_19306C);
  v7 = 361 * v3;
  *(_BYTE *)(v6 + 51) |= 1 << a2;
  v8 = (char *)(361 * v3 + (uint8_t*)colonies_192B18);
  v8[226] = *(_BYTE *)(v5 + 8);
  v32 = (int16_t)sub_E0C1D(v8, a2);
  if ( byte_199CB5 == 2 )
  {
    v9 = 6 * v32 * (players_197F98[a2].traits[1] + 300) / 3000;
    v10 = v7 + (uint8_t*)colonies_192B18;
    *(_BYTE *)(v7 + (uint8_t*)colonies_192B18 + 10) = v9;
    if ( v32 <= 8 )
      *(_BYTE *)(v10 + 10) = (v32 + (uint8_t)v9) / 2;
    v11 = (uint8_t*)colonies_192B18 + 361 * v3;
    if ( !*(_BYTE *)(v11 + 10) )
      *(_BYTE *)(v11 + 10) = 1;
    if ( a3 )
    {
      v12 = (uint8_t*)colonies_192B18 + 361 * v3;
      if ( *(_BYTE *)(v12 + 10) < 8u )
        *(_BYTE *)(v12 + 10) = 8;
    }
  }
  else
  {
    *(_BYTE *)(v7 + (uint8_t*)colonies_192B18 + 10) = 8;
  }
  v13 = 0;
  v33 = 0;
  v14 = 361 * v3;
  while ( 1 )
  {
    v18 = v14 + (uint8_t*)colonies_192B18;
    if ( v13 >= *(uint8_t *)(v14 + (uint8_t*)colonies_192B18 + 10) )
      break;
    if ( !planets_1930D4[a1].foodbase || (uint8_t)players_197F98[a2].traits[18] )
    {
      v16 = v14 + (uint8_t*)colonies_192B18 + v33;
      *(_WORD *)(v16 + 12) &= 0xFE7Fu;
      *(_DWORD *)(v16 + 12) |= (((uint8_t)(v13 % 2) + 1) & 3) << 7;
    }
    else
    {
      v15 = v18 + v33;
      *(_WORD *)(v15 + 12) &= 0xFE7Fu;
      *(_DWORD *)(v15 + 12) |= ((v13 % 3) & 3) << 7;
    }
    v17 = v33 + v14 + (uint8_t*)colonies_192B18;
    *(_BYTE *)(v17 + 12) &= 0xF0u;
    *(_DWORD *)(v17 + 12) |= a2 & 0xF;
    *(_BYTE *)(v17 + 12) &= 0x8Fu;
    ++v13;
    *(_DWORD *)(v17 + 12) |= 16 * (a2 & 7);
    v33 += 4;
    *(_BYTE *)(v17 + 13) &= 0xF9u;
    *(_BYTE *)(v17 + 13) |= 2u;
  }
  memset(v18 + 310, 0, 49);
  if ( players_197F98[*(char *)(v14 + (uint8_t*)colonies_192B18)].traits[0] < 6 && a3 )
    sub_13FD9(v3, 9u);
  v35 = 0;
  v19 = 0;
  v31 = 361 * v3;
  do
  {
    v20 = word_17D8AC[v19];
    if ( !word_17D8AC[v19]
      || (uint8_t)byte_13A3A[(uint8_t)byte_199CB5] <= v34
      || 3 * v34 / 2 >= *(uint8_t *)(v31 + (uint8_t*)colonies_192B18 + 10) )
    {
      v35 = 1;
      goto LABEL_56;
    }
    v21 = CanColonyBuild_E11BC((char *)(v31 + (uint8_t*)colonies_192B18), v20);   /* wave 182: result in al */
    if ( v21 )
    {
      v22 = 1;
      if ( v20 < 0x15 )
      {
        if ( v20 < 0xA )
        {
          if ( v20 != 5 )
            goto LABEL_54;
          goto LABEL_51;
        }
        if ( v20 > 0xA )
        {
          if ( v20 < 0xD )
            goto LABEL_54;
          if ( v20 <= 0xD )
            goto LABEL_51;
          v23 = v20 == 20;
LABEL_39:
          if ( !v23 )
            goto LABEL_54;
          LOBYTE(v22) = players_197F98[a2].traits[0] / 2 != 3;
LABEL_53:
          v22 = (uint8_t)v22;
          goto LABEL_54;
        }
      }
      else
      {
        if ( v20 <= 0x15 )
        {
LABEL_49:
          v24 = (uint8_t)players_197F98[a2].traits[18] == 0;
LABEL_50:
          LOBYTE(v22) = v24;
          goto LABEL_53;
        }
        if ( v20 >= 0x20 )
        {
          if ( v20 > 0x20 )
          {
            if ( v20 < 0x25 || v20 > 0x25 && v20 != 43 )
            {
LABEL_54:
              if ( v22 )
              {
                ++v34;
                sub_13FD9(v3, v20);
              }
              goto LABEL_56;
            }
            goto LABEL_49;
          }
LABEL_51:
          v24 = (uint8_t)players_197F98[a2].traits[23] == 0;
          goto LABEL_50;
        }
        if ( v20 < 0x19 )
          goto LABEL_54;
        if ( v20 > 0x19 )
        {
          v23 = v20 == 31;
          goto LABEL_39;
        }
      }
      LOBYTE(v22) = *(uint8_t *)(v31 + (uint8_t*)colonies_192B18 + 10) < v32;
      goto LABEL_53;
    }
LABEL_56:
    ++v19;
  }
  while ( !v35 );
  if ( byte_199CB5 == 1 && a3 )
  {
    ships_197F9C[numShips_199994].owner = a2;
    sub_AF7B4(a2, 0, v3);
    ships_197F9C[numShips_199994].owner = a2;
    sub_AF7B4(a2, 0, v3);
    ships_197F9C[numShips_199994].owner = a2;
    Hook150_1E19B1(a2, (int)(intptr_t)((uint8_t*)players_197F98 + 3753 * a2 + 1301), v3);   /* 1.50 13F1F */
    sub_AF7B4(a2, 5, v3);
  }
  v25 = 361 * v3;
  v26 = v25 + (uint8_t*)colonies_192B18;
  v27 = (uint8_t*)planets_1930D4;
  *(_BYTE *)(v26 + 221) = planets_1930D4[*(int16_t *)(v25 + (uint8_t*)colonies_192B18 + 2)].foodbase;
  *(_BYTE *)(v26 + 224) = *(_BYTE *)(v27 + 17 * *(int16_t *)(v26 + 2) + 13);
  v28 = 17 * *(int16_t *)(v26 + 2);
  v26 += 231;
  *(_BYTE *)(v26 - 5) = *(_BYTE *)(v27 + v28 + 8);
  *(_WORD *)(v26 + 73) = 3;
  memset(v26, 0, 8);
  return (unsigned int)memset(v25 + (uint8_t*)colonies_192B18 + 239, 0, 4);
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D8AC: using guessed type int16_t word_17D8AC[];
// 182978: using guessed type char byte_182978;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199CB5: using guessed type char byte_199CB5;


//----- (00013FA7) --------------------------------------------------------
int sub_13FA7( int a1, int a2)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = CreateColony_13A3D(a1, a2, 1);
  return nullsub_2(v2);
}
// 13FB7: using guessed type int nullsub_2(_DWORD);


//----- (00013FB8) --------------------------------------------------------
int sub_13FB8(int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  return (int)CreateColony_13A3D((int16_t)a1, (int16_t)a2, 0);   /* wave 184: 13FBD xor ebx, ebx; jmp 13FB1 */
}


//----- (00013FD9) --------------------------------------------------------
void sub_13FD9_131( int a1, unsigned int a2)
{
  char *v4; // ebx
  int v5; // eax
  int v6; // eax
  int16_t v7; // dx
  int16_t v8; // ax
  uint8_t *v9; // edx
  int16_t *v10; // eax
  char v11; // al
  int v12; // edx
  int v13; // eax
  int v14; // edx
  int v15; // edx
  int v16; // ecx
  int v17; // edx
  char v18; // al
  int v19; // edx
  char v20; // al
  int v21; // eax
  int v22; // eax
  char *v23; // eax
  int v24; // eax
  char *v25; // eax
  int v26; // eax
  int v27; // [esp+8h] [ebp-3Ch]
  int v28; // [esp+Ch] [ebp-38h]
  int v29; // [esp+10h] [ebp-34h]
  int v30; // [esp+14h] [ebp-30h]
  int v31; // [esp+1Ch] [ebp-28h]
  int v32; // [esp+20h] [ebp-24h]
  int v33; // [esp+24h] [ebp-20h]
  int v34; // [esp+28h] [ebp-1Ch]
  int v35; // [esp+2Ch] [ebp-18h]
  int v36; // [esp+30h] [ebp-14h]
  int16_t v37; // [esp+34h] [ebp-10h]
  char v38; // [esp+38h] [ebp-Ch]
  char v39; // [esp+3Ch] [ebp-8h]
  char v40; // [esp+40h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = (char *)((uint8_t*)colonies_192B18 + 361 * a1);
  v39 = 1;
  v38 = 0;
  v40 = 0;
  v35 = 3753 * *v4 + (uint8_t*)players_197F98;
  if ( a2 < 0x17u )
  {
    if ( a2 >= 0xBu )
    {
      if ( a2 <= 0xBu )
      {
        v5 = ((uint8_t*)stars_19306C)
           + 113 * planets_1930D4[colonies_192B18[a1].planet].star;
        *(_BYTE *)(v5 + 53) &= ~(1 << *v4);
        goto LABEL_95;
      }
      if ( a2 < 0xEu )
      {
        if ( a2 != 13 )
          goto LABEL_95;
        if ( v4[342] )
        {
          v21 = dword_17EDA5;
          v4[342] = 0;
          *(_DWORD *)(v35 + 50) += v21;
        }
        RemoveBuildItemFromQueue_B206F(a1, 32);
        if ( v4[315] )
        {
          v22 = dword_17EBA4;
          v4[315] = 0;
          *(_DWORD *)(v35 + 50) += v22;
        }
        v7 = 5;
        v8 = a1;
      }
      else
      {
        if ( a2 <= 0xEu )
          goto LABEL_94;
        if ( a2 < 0x11u )
          goto LABEL_95;
        if ( a2 > 0x11u )
        {
          if ( a2 == 22 )
          {
            v23 = (char *)((uint8_t*)colonies_192B18 + 361 * a1);
            v4[309] = 0;
            v24 = (int16_t)sub_ED5E7(v23);
            if ( (int16_t)v24 > 4 )
              v24 = 4;
            if ( *((int16_t *)v4 + 152) < v24 )
              *((_WORD *)v4 + 152) = v24;
          }
          goto LABEL_95;
        }
        v6 = (uint8_t*)planets_1930D4 + 17 * *((int16_t *)v4 + 1);
        if ( v4[226] == 8 )
        {
          *(_BYTE *)(v6 + 8) = 9;
          *(_BYTE *)(v6 + 11) += byte_17D825 - byte_17D824;
        }
        v7 = 44;
        v8 = a1;
        v39 = 0;
      }
      RemoveBuildItemFromQueue_B206F(v8, v7);
      goto LABEL_95;
    }
    if ( a2 < 3u )
    {
      if ( a2 == 2 )
      {
        v25 = (char *)(361 * a1 + (uint8_t*)colonies_192B18);
        v4[308] = 0;
        v26 = (int16_t)sub_ED674(v25);
        if ( (int16_t)v26 > 2 )
          v26 = 2;
        if ( *((int16_t *)v4 + 153) < v26 )
          *((_WORD *)v4 + 153) = v26;
      }
      goto LABEL_95;
    }
    if ( a2 <= 3u )
    {
      if ( g_orion150 )   /* 1.50 0140F8 */
        goto LABEL_77;
LABEL_94:
      v38 = 1;
      goto LABEL_95;
    }
    if ( a2 < 8u )
      goto LABEL_95;
    if ( a2 > 8u )
    {
      if ( a2 == 9 )
      {
        players_197F98[*v4].homePlayerId = *((_WORD *)v4 + 1);
        v27 = numColonies_199996;
        v31 = 361 * numColonies_199996;
        while ( v27 > 0 )
        {
          --v27;
          v31 -= 361;
          if ( a1 != v27 && *(_BYTE *)(v31 + (uint8_t*)colonies_192B18) == *v4 )
            RemoveBuildItemFromQueue_B206F(v27, 9);
        }
      }
      goto LABEL_95;
    }
LABEL_76:
    v4[350] = 0;
    RemoveBuildItemFromQueue_B206F(a1, 40);
    goto LABEL_77;
  }
  if ( a2 <= 0x17u )
  {
    v4[334] = 0;
    RemoveBuildItemFromQueue_B206F(a1, 24);
    goto LABEL_80;
  }
  if ( a2 < 0x28u )
  {
    if ( a2 >= 0x1Au )
    {
      if ( g_orion150 && a2 == 0x1Cu )   /* 1.50 014088 */
        goto LABEL_95;
      if ( a2 > 0x1Cu )
      {
        if ( a2 == 37 )
        {
          v12 = (uint8_t*)planets_1930D4;
          planets_1930D4[*((int16_t *)v4 + 1)].foodbase += g_orion150 ? *Hook150_Eseg(0x23CDDC) : 1;   /* 1.50 0142E8 */
          v39 = 0;
          *(_BYTE *)(v12 + 17 * *((int16_t *)v4 + 1) + 16) |= 2u;
        }
        goto LABEL_95;
      }
LABEL_78:
      v40 = 1;
      goto LABEL_95;
    }
    if ( a2 != 24 )
      goto LABEL_95;
LABEL_80:
    v4[338] = 0;
    RemoveBuildItemFromQueue_B206F(a1, 28);
    if ( g_orion150 )   /* 1.50 01448D */
      goto LABEL_95;
    goto LABEL_78;
  }
  if ( a2 <= 0x28u )
  {
LABEL_77:
    v38 = 1;
    goto LABEL_78;
  }
  if ( a2 < 0x2Cu )
  {
    if ( a2 > 0x29u )
    {
      if ( a2 != 42 )
        goto LABEL_95;
      goto LABEL_78;
    }
    v4[318] = 0;
    RemoveBuildItemFromQueue_B206F(a1, 8);
    goto LABEL_76;
  }
  if ( a2 <= 0x2Cu )
  {
    v36 = *((int16_t *)v4 + 1);
    v9 = (uint8_t *)((uint8_t*)planets_1930D4 + 17 * v36);
    v37 = (uint8_t)v4[226];
    switch ( v4[226] )
    {
      case 2:
        v10 = (int16_t *)(113 * v9[2] + ((uint8_t*)stars_19306C));
        if ( v10[37] == v36 || v10[38] == v36 )
        {
          v9[8] = 3;
        }
        else if ( v10[40] == v36 || v10[41] == v36 )
        {
          v9[8] = 4;
        }
        else
        {
          v9[8] = (Random_1247A0(2u) != 1) + 3;
        }
        break;
      case 3:
        v9[8] = 7;
        break;
      case 4:
        v9[8] = 6;
        break;
      case 5:
      case 6:
      case 7:
        v9[8] = 8;
        break;
      default:
        break;
    }
    v39 = 0;
    v11 = byte_17D81C[v9[8]] - byte_17D81C[v37];
    ++v9[12];
    v9[11] += v11;
    goto LABEL_95;
  }
  if ( a2 <= 0x2Du )
    goto LABEL_94;
  if ( g_orion150 && a2 == 47 )   /* 1.50 014054 */
    goto LABEL_78;
  if ( a2 == 48 )
  {
    v28 = -1;
    v32 = 5;
    v29 = 113 * planets_1930D4[*((int16_t *)v4 + 1)].star + ((uint8_t*)stars_19306C);
    v30 = v29 + 10;
    while ( v32 > 0 )
    {
      v30 -= 2;
      v14 = *(int16_t *)(v30 + 74);
      --v32;
      if ( v14 != -1 && planets_1930D4[v14].type == 2 )
      {
        v34 = 4;
        v28 = *(int16_t *)(v30 + 74);
        break;
      }
    }
    if ( v28 == -1 )
    {
      v33 = 5;
      v13 = v29 + 10;
      while ( v33 > 0 )
      {
        --v33;
        v15 = *(int16_t *)(v13 + 72);
        v13 -= 2;
        if ( v15 != -1 && planets_1930D4[v15].type == 1 )
        {
          v34 = 3;
          v28 = v15;
          break;
        }
      }
    }
    if ( v28 != -1 )
    {
      v16 = 17 * v28;
      v17 = (uint8_t*)planets_1930D4;
      *(_BYTE *)(v16 + (uint8_t*)planets_1930D4 + 4) = 3;
      *(_BYTE *)(v16 + v17 + 6) = 1;
      *(_BYTE *)(v16 + v17 + 7) = 0;
      *(_BYTE *)(v16 + v17 + 5) = v34;
      *(_BYTE *)(v16 + v17 + 8) = 2;
      v18 = Random_1247A0(3u);
      v19 = (uint8_t*)planets_1930D4;
      *(_BYTE *)(v16 + (uint8_t*)planets_1930D4 + 10) = 2;
      *(_BYTE *)(v16 + v19 + 11) = g_orion150 ? byte_17D81C[2] : 0;   /* 1.50 0143F9 */
      *(_BYTE *)(v16 + v19 + 9) = v18 - 1;
      *(_BYTE *)(v16 + v19 + 12) = 0;
      *(_BYTE *)(v16 + v19 + 13) = byte_17D7FC[v34];
      v20 = byte_17D806[v34];
      *(_BYTE *)(v16 + v19 + 16) = 0;
      *(_BYTE *)(v16 + v19 + 14) = v20;
    }
    v39 = 0;
  }
LABEL_95:
  if ( v39 )
    v4[(int16_t)a2 + 310] = 1;
  if ( v38 )
  {
    UpdateStarSummary_E5296((_BYTE *)(113 * planets_1930D4[colonies_192B18[a1].planet].star
                      + ((uint8_t*)stars_19306C)));
    if ( a2 == 45 )
      sub_10041C(*v4);
  }
  if ( v40 )
    stars_19306C[planets_1930D4[colonies_192B18[a1].planet].star].ignoreCombatShips = 0;
}
// 143D9: v34 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 17D824: using guessed type char byte_17D824;
// 17D825: using guessed type char byte_17D825;
// 17EBA4: using guessed type int dword_17EBA4;
// 17EDA5: using guessed type int dword_17EDA5;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000145EA) --------------------------------------------------------
void RemoveColonyBuilding_145EA( int a1, unsigned int a2, int a3)
{
  int v5; // edx
  char *v6; // eax
  _BOOL1 v7; // zf
  int j; // esi
  int v9; // eax
  int v10; // edx
  int i; // ebx
  int v12; // eax
  int v13; // esi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = a1;
  v6 = (char *)((uint8_t*)colonies_192B18 + 361 * a1);
  Hook150_1E3193(v6, (int16_t)a2);   /* 1.50 014605 */
  v6[(int16_t)a2 + 310] = 0;
  if ( a2 >= 0xFu )
  {
    if ( a2 > 0xFu )
    {
      if ( a2 < 0x1Cu )
      {
        if ( a2 < 0x16u )
          goto LABEL_38;
        if ( a2 <= 0x16u )
        {
          for ( i = 0; (int16_t)i < 7; ++i )
          {
            v12 = colonies_192B18[a1].buildQueue[(int16_t)i];
            if ( v12 <= -100 && *(_BYTE *)(-129 * (v12 + 100) + ((uint8_t*)ships_197F9C) + 17) == 2 )
              RemoveBuildQueueItem_B1E19(a1, i--);
          }
LABEL_38:
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x145E4 je epilog funkce */
        }
        if ( a2 > 0x18u )
          goto LABEL_38;
      }
      else if ( a2 > 0x1Cu )
      {
        if ( a2 < 0x28u )
          goto LABEL_38;
        if ( a2 > 0x29u )
        {
          v7 = a2 == 45;
          goto LABEL_8;
        }
LABEL_20:
        for ( j = 0; (int16_t)j < 7; ++j )
        {
          v9 = colonies_192B18[a1].buildQueue[(int16_t)j];
          if ( v9 <= -100 && *(_BYTE *)(-129 * (v9 + 100) + ((uint8_t*)ships_197F9C) + 16) >= 2u )
            RemoveBuildQueueItem_B1E19(a1, j--);
        }
LABEL_26:
        v10 = 361 * a1;
        UpdateStarSummary_E5296((_BYTE *)(((uint8_t*)stars_19306C)
                          + 113 * planets_1930D4[*(int16_t *)(v10 + (uint8_t*)colonies_192B18 + 2)].star));
        if ( a2 == 45 )
          sub_10041C(*(char *)(v10 + (uint8_t*)colonies_192B18));
        goto LABEL_38;
      }
      if ( planets_1930D4[colonies_192B18[a1].planet].climate < 2u )
        RemoveBuildItemFromQueue_B206F(a1, 44);
    }
    v13 = 361 * a1;
    UpdateColonyClimate_E1CED((char *)(v13 + (uint8_t*)colonies_192B18));
    UpdateColonyRaces_EC97C((char *)(v13 + (uint8_t*)colonies_192B18));
    UpdateColony_E2A70(a1, a3);
    goto LABEL_38;
  }
  if ( a2 < 8u )
  {
    v7 = a2 == 3;
  }
  else
  {
    if ( a2 <= 8u )
      goto LABEL_20;
    if ( a2 <= 9u )
    {
      sub_ECB65(*v6, v5);
      goto LABEL_38;
    }
    v7 = a2 == 14;
  }
LABEL_8:
  if ( !v7 )
    goto LABEL_38;
  goto LABEL_26;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (000147D7) --------------------------------------------------------
int PlaySoundEffect_147D7(int a1)
{
  if ( optSoundFx_199BED )
  {
    if ( g_orion150 && (word_1998E0 || (unsigned int)a1 > 0x44) )   /* 1.50 0147DF: sub_1E3D5B */
      return a1;
    return sub_112399(a1);
  }
  else
    return 0;
}
// 199BED: using guessed type char optSoundFx_199BED;


//----- (000147E7) --------------------------------------------------------
int sub_147E7( int a1)
{
  int v2; // ecx
  int16_t v3; // ax
  int v4; // esi
  char v5; // cl
  int result; // eax

  v2 = 129 * a1;
  v3 = 0;
  v4 = 0;
  do
  {
    if ( word_17D176[4 * v3] <= (int16_t)ships_197F9C[a1].crewExp )
      ++v3;
    ++v4;
  }
  while ( (int16_t)v4 < 4 );
  if ( (uint8_t)players_197F98[*(char *)(v2 + ((uint8_t*)ships_197F9C) + 99)].traits[30] )
    ++v3;
  if ( v3 <= 5 )
    v5 = v3;
  else
    v5 = 5;
  result = ((uint8_t*)ships_197F9C);
  ships_197F9C[a1].crewLevel = v5;
  return result;
}
// 17D176: using guessed type int16_t word_17D176[4];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (0001487A) --------------------------------------------------------
void sub_1487A( int a1)
{
  int v2; // eax
  int16_t v3; // si
  int16_t i; // dx
  int v5; // eax
  int v6; // eax
  char *v7; // eax
  int16_t v8; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = ((uint8_t*)ships_197F9C) + 129 * a1;
  if ( !*(_BYTE *)(v2 + 100) )
  {
    v3 = *(char *)(v2 + 99);
    v8 = *(_WORD *)(v2 + 101);
    for ( i = 0; i < 5; ++i )
    {
      v5 = stars_19306C[v8].planetIndex[i];
      if ( v5 > -1 )
      {
        v6 = planets_1930D4[v5].colony;
        if ( v6 > -1 )
        {
          v7 = (char *)(361 * v6 + (uint8_t*)colonies_192B18);
          if ( *v7 == v3 )
          {
            if ( v7[348] )
              ++ships_197F9C[a1].crewExp;
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x14874 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (00014915) --------------------------------------------------------
int sub_14915(int a1)
{
  int16_t i; // di
  int result; // eax
  int16_t v3; // dx
  int v4; // ecx
  char v5; // al
  int16_t v6; // bx
  char v7; // al
  int16_t v9; // [esp+4h] [ebp-8h]

  for ( i = 0; i < 67; ++i )
  {
    result = leaders_1930DC + 59 * i;
    v3 = *(char *)(result + 58);
    if ( *(_BYTE *)(result + 35) == 1 && *(char *)(result + 57) >= 0 && !*(_BYTE *)(result + 55) )
    {
      v4 = *(char *)(result + 58);
      if ( v4 > -1 && v3 < 8 )
      {
        v9 = 0;
        v5 = LeaderHasSkill2_9469E(v4, i, 22);   /* wave 182: 0x1497C eax = owner, edx = leader */
        if ( v5 )
        {
          v6 = 22;
        }
        else
        {
          v7 = LeaderHasSkill2_9469E(v4, i, 23);   /* 0x14995 */
          if ( !v7 )
            goto LABEL_12;
          v6 = 23;
        }
        v9 = GetLeaderSkillValue_94BB2(v4, i, v6);
LABEL_12:
        result = a1 + 2 * v3;
        if ( v9 > *(int16_t *)result )
          *(_WORD *)result = v9;
        continue;
      }
    }
  }
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (000149D5) --------------------------------------------------------
int sub_149D5( int a1, int a2)
{
  int v4; // edx
  int v5; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = a1;
  sub_1487A(a1);
  v5 = a2 + (int16_t)ships_197F9C[v4].crewExp + 1;
  if ( v5 > word_17D186 )
    LOWORD(v5) = word_17D186;
  ships_197F9C[a1].crewExp = v5;
  return sub_147E7(a1);
}
// 17D186: using guessed type int16_t word_17D186;
// 197F9C: using guessed type int ships_197F9C;


