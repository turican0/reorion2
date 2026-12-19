#include <stdarg.h>
#include "orion_common.h"

/* sound effects, MIDI and stream music (0x111959 - 0x113D23) */

//----- (00111959) --------------------------------------------------------
int SelectResourceModule_111959(int a1)
{
  if ( a1 )
  {
    dword_184398 = GetRemainingBlockSpace_111499(a1);
    if ( dword_184398 )
      dword_184394 = a1;
    else
      dword_184394 = 0;
  }
  else
  {
    dword_184398 = 0;
    dword_184394 = 0;
  }
  return sub_1121BA();
}
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;


//----- (001119BE) --------------------------------------------------------
int sub_1119BE(int a1)
{
  int result; // eax
  int v2; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]

  ++dword_18445B;
  v2 = 1;
LABEL_2:
  if ( v2 < 33 )
  {
    for ( i = 0; ; ++i )
    {
      if ( i >= dword_1AE0B4[10 * v2] )
      {
        result = v2++;
        goto LABEL_2;
      }
      if ( a1 == dword_1B0670[(uint8_t)byte_1AE0B8[40 * v2 + i]] )
        break;
    }
    if ( dword_1AE0B4[10 * v2] <= 1 )
    {
      result = 40 * v2;
      dword_1AE0B4[10 * v2] = -1;
    }
    else
    {
      --dword_1AE0B4[10 * v2];
      result = i + 40 * v2;
      byte_1AE0B8[result] = byte_1AE0B8[40 * v2 + dword_1AE0B4[10 * v2]];
    }
  }
  return result;
}
// 18445B: using guessed type int dword_18445B;
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00111A82) --------------------------------------------------------
int sub_111A82()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 1; i < 33; ++i )
  {
    if ( &dword_1AE0AC[10 * i] == (int *)5 )
      dword_1AE0B4[10 * i] = -1;
    result = i;
  }
  return result;
}
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];


//----- (00111ACD) --------------------------------------------------------
void sub_111ACD()
{
  ++dword_1843A0;
}
// 1843A0: using guessed type int dword_1843A0;


//----- (00111AE2) --------------------------------------------------------
int sub_111AE2()
{
  int v0; // eax
  int v1; // eax
  int i; // [esp+0h] [ebp-8h]
  int j; // [esp+0h] [ebp-8h]

  // PORT (vlna 26 pokr. 46): ZTRACENA NAVRATOVA HODNOTA. `AilSampleStatus_1413FF`
  // (AIL_sample_status) vraci stav vzorku v EAX a asm ho pouziva primo:
  //   push dword_1A8670[eax] / call AilSampleStatus_1413FF / add esp,4 / cmp eax, 2
  // IDA z toho udelala volani zahozene do prazdna a porovnavala
  // NEINICIALIZOVANE `v0`/`v1`. Hledani volneho slotu proto vracelo 0,
  // `PlayStreamMusic_113765` na tom hned na zacatku skoncilo a HUDBA MENU se nikdy
  // nerozjela (zmereno: hudba.113765_slot = 0).
  // PORT (vlna 26 pokr. 49): oprava nize je podle asm SPRAVNA, ale tehdy nove
  // zpristupnila hudebni cestu, ktera dal padala (navratovy kod 3 = CRT
  // abort), takze byla docasne za prepinacem `REORION2_MUSIC`.
  // PORT (vlna 26 pokr. 56): PREPINAC UPLNE ODSTRANEN (na zadost uzivatele).
  // Obe chyby, kvuli kterym existoval, jsou opravene a overene:
  //   pokr. 50 - `dword_1AE0A4` musi byt DVOUPRVKOVE pole pul-bufferu
  //              (indexovalo se [1] mimo pole -> poruseni haldy -> ten abort)
  //   pokr. 51 - registrova konvence vsech 72 rutin tabulky `funcs_16213C`
  //              (mixer cetl z ukazatele 0x80000008)
  // Zmereno po opravach: hudba menu hraje v realnem case (520+ davek po
  // 2048 B za 25 s), regresni test videa 600/600 matched.
  // POZOR: tahle funkce hleda volny slot samplu i pro ZVUKOVE EFEKTY, takze
  // prepinac vypinal i je - proto tu ted zadny neni a hraje se vzdy, stejne
  // jako v originale.
  for ( i = 1; i < 16; ++i )
  {
    v0 = AilSampleStatus_1413FF(dword_1B0670[i]);
    if ( v0 == 2 )
      return i;
  }
  for ( j = 1; ; ++j )
  {
    if ( j >= 16 )
      return 0;
    v1 = AilSampleStatus_1413FF(dword_1B0670[j]);
    if ( v1 == 8 )
      break;
  }
  return j;
}
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00111B77) --------------------------------------------------------
int sub_111B77()
{
  int i; // [esp+0h] [ebp-8h]

  for ( i = 1; ; ++i )
  {
    if ( i >= 33 )
    {
      hr_debugbreak();
      return -1;
    }
    if ( dword_1AE0CC[10 * i] == -1 && dword_1AE0D0[10 * i] == -1 )
      break;
  }
  return i;
}
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];


//----- (00111BD6) --------------------------------------------------------
int sub_111BD6()
{
  int result; // eax
  int i; // [esp+0h] [ebp-Ch]
  int *v2; // [esp+4h] [ebp-8h]
  int *v3; // [esp+8h] [ebp-4h]

  for ( i = 1; i != -1; i = result )
  {
    result = 40 * i;
    if ( dword_1AE0CC[10 * i] == -1 )
      break;
    v2 = &dword_1AE0AC[10 * i];
    v3 = &dword_1AE0AC[10 * v2[8]];
    if ( !v2[2] && !v3[2] )
    {
      v2[8] = v3[8];
      v2[1] += v3[1];
      v2[2] = 0;
      *((_BYTE *)v2 + 12) = 0;
      v2[7] = 0;
      memset(v3, 0, 40);
      v3[8] = -1;
      v3[9] = -1;
    }
    result = v2[8];
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0CC: using guessed type int dword_1AE0CC[];


//----- (00111CA3) --------------------------------------------------------
int sub_111CA3()
{
  int result; // eax
  int i; // [esp+0h] [ebp-Ch]
  int *v2; // [esp+4h] [ebp-8h]
  int *v3; // [esp+8h] [ebp-4h]

  for ( i = 1; i != -1; i = result )
  {
    result = 40 * i;
    if ( dword_1AE0CC[10 * i] == -1 )
      break;
    v2 = &dword_1AE0AC[10 * i];
    v3 = &dword_1AE0AC[10 * v2[8]];
    if ( v2[2] < 1 && v3[2] < 1 )
    {
      v2[8] = v3[8];
      v2[1] += v3[1];
      v2[2] = 0;
      *((_BYTE *)v2 + 12) = 0;
      v2[7] = 0;
      memset(v3, 0, 40);
      v3[8] = -1;
      v3[9] = -1;
    }
    result = v2[8];
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0CC: using guessed type int dword_1AE0CC[];


//----- (00111D70) --------------------------------------------------------
int sub_111D70( int a1, int a2, int a3)
{
  bool v4; // [esp+0h] [ebp-2Ch]
  int v6; // [esp+18h] [ebp-14h]
  int i; // [esp+1Ch] [ebp-10h]
  int *v8; // [esp+20h] [ebp-Ch]
  int v9; // [esp+24h] [ebp-8h]

  v8 = dword_1AE0AC;
  v9 = 0;
  if ( a3 > dword_184398 )
    return 0;
  sub_111BD6();
  for ( i = 0; i < 3; ++i )
  {
    while ( 1 )
    {
      if ( i )
        v4 = v8[2] < 1;
      else
        v4 = v8[2] == 0;
      if ( v4 && a3 <= v8[1] )
      {
        v6 = sub_111B77();
        if ( v6 < 0 )
          return 0;
        dword_1AE0D0[10 * v6] = v9;
        dword_1AE0CC[10 * v6] = v8[8];
        dword_1AE0AC[10 * v6] = a3 + *v8;
        dword_1AE0B0[10 * v6] = v8[1] - a3;
        dword_1AE0B4[10 * v6] = 0;
        byte_1AE0B8[40 * v6] = 0;
        dword_1AE0C8[10 * v6] = 0;
        v8[8] = v6;
        *((_BYTE *)v8 + 12) = a1;
        v8[7] = a2;
        v8[1] = a3;
        v8[2] = 1;
        return dword_184394 + *v8;
      }
      if ( v8[8] < 0 )
        break;
      v9 = v8[8];
      v8 = &dword_1AE0AC[10 * v9];
    }
    v8 = dword_1AE0AC;
    v9 = 0;
    if ( i == 1 )
      sub_111CA3();
  }
  return 0;
}
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B0: using guessed type int dword_1AE0B0[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];


//----- (00111F3E) --------------------------------------------------------
void sub_111F3E()
{
  int v0 = 0; // eax
  int v1 = 0; // eax
  int v2; // eax
  int i; // [esp+0h] [ebp-8h]
  int j; // [esp+0h] [ebp-8h]
  int v5; // [esp+4h] [ebp-4h]

  if ( !dword_18439C )
  {
    dword_18439C = 1;
    memset(word_1AE5D4, 0, sizeof(word_1AE5D4));
    memset(&unk_1AF620, 0, 4172);
    memset(dword_1B06B4, 0, sizeof(dword_1B06B4));
    PortDebug_Checkpoint("111F3E.after_memsets", 0);
    AilStartup_13F640();
    PortDebug_Checkpoint("111F3E.after_13F640", 0);
    // PORT (vlna 26): tri ztracene navratove hodnoty, vsechny overene proti
    // Debug/diss/Orion2.exe.asm (sub_111F3E). Bez nich `v1` zustalo 0, takze
    // `if (v1)` nikdy neplatilo a hra tise preskocila nacteni SOUND.LBX i
    // alokaci sample handlu - proto v portu nebyl zvuk.
    //   asm: `call AilRegisterTimer_1400A9 / mov [ebp+var_4], eax / cmp ..., 0FFFFFFFFh`
    v0 = AilRegisterTimer_1400A9((int)sub_111ACD);
    PortDebug_Checkpoint("111F3E.after_1400A9", v0);
    v5 = v0;
    if ( v0 == -1 )
    {
      printf("\r\nCould not register timer with AIL.\r\n");
      AilShutdown_13F7BC();
      exit(255);
    }
    AilSetTimerFrequency_1402FD(v0, 0x3Cu);
    PortDebug_Checkpoint("111F3E.after_1402FD", 0);
    AilStartTimer_1404C7(v5);
    PortDebug_Checkpoint("111F3E.after_1404C7", 0);
    AilSetPreference_13F84F(4, 17);
    AilSetPreference_13F84F(7, 1);
    AilSetPreference_13F84F(1, 22050);
    AilSetPreference_13F84F(8, 0);
    AilSetPreference_13F84F(0, 80);
    PortDebug_Checkpoint("111F3E.after_13F84F", 0);
    //   asm: `call AilInstallDigIni_140979 / mov dword_17C388, eax / cmp dword_17C388, 0`
    //   - EAX jde PRIMO do dword_184388 a testuje se ta globalni promenna,
    //     zadny mezi-lokal `v1` v originalu neexistuje.
    dword_184388 = AilInstallDigIni_140979();
    PortDebug_Checkpoint("111F3E.after_140979", dword_184388);
    v1 = dword_184388;
    if ( dword_184388 )
    {
      OpenStreamFile_13AD33(word_1AE5D4, (int)aSoundLbx);
      memset(dword_1B0670, 0, 4);
      for ( i = 1; i <= 16; ++i )
      {
        //   asm: `call AilAllocateSampleHandle_140BB1 / ... / mov dword_1A8670[edx], eax`
        v2 = AilAllocateSampleHandle_140BB1(dword_184388);
        dword_1B0670[i] = v2;
        AilInitSample_140DFC((int *)(uintptr_t)dword_1B0670[i]);
      }
      /* DOCASNA SONDA (vlna 107): snimek handlu po inicializaci - pak se po
         kazdem audio tepu overuje, jestli je nekdo neprepsal. */
      {
        extern int g_ailSnapshot[17];
        extern int g_ailSnapshotValid;
        int k;
        for ( k = 0; k < 17; ++k )
          g_ailSnapshot[k] = dword_1B0670[k];
        g_ailSnapshotValid = 1;
      }
      /* DOCASNA SONDA (vlna 107): odkud je handle 0x01010101? */
      PortDebug_CrashLog("AIL init: drv=0x%X  +92=0x%X  +96=%d  h1=0x%X h2=0x%X h16=0x%X",
                         (unsigned)dword_184388,
                         (unsigned)*(_DWORD *)((uintptr_t)dword_184388 + 92),
                         *(int *)((uintptr_t)dword_184388 + 96),
                         (unsigned)dword_1B0670[1], (unsigned)dword_1B0670[2],
                         (unsigned)dword_1B0670[16]);
      soundFxEnabled_184380 = 1;
    }
    if ( dword_184394 )
    {
      dword_184398 = GetRemainingBlockSpace_111499(dword_184394);
      memset(dword_184394, 0, dword_184398);
    }
    PortDebug_Checkpoint("111F3E.before_slots_memset", 0);
    memset(dword_1AE0AC, 0, 1320);
    for ( j = 0; j < 33; ++j )
    {
      dword_1AE0CC[10 * j] = -1;
      dword_1AE0D0[10 * j] = -1;
    }
    dword_1AE0CC[0] = 1;
    dword_1AE0C8[0] = -1;
    dword_1AE0B4[0] = 1000000; // vlna 12: IDA false-positive "&loc_F4240" = konstanta 1e6 (AIL us)
    dword_1AE0D8 = dword_184398;
    dword_1AE0F8 = 0;
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13F2D1: using guessed type _DWORD printf(char *, ...);
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 18439C: using guessed type int dword_18439C;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];
// 1AE0D8: using guessed type int dword_1AE0D8;
// 1AE0F8: using guessed type int dword_1AE0F8;
// 1AE5D4: using guessed type int16_t word_1AE5D4[2086];
// 1B0670: using guessed type int dword_1B0670[17];
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (0011215B) --------------------------------------------------------
int sub_11215B()
{
  int result=0; // eax

  if ( dword_18439C )
  {
    dword_18439C = 0;
    StopAllSoundFx_112816();
    sub_112FD4();
    CloseStreamFile_13AE74((int)&unk_1AE5D4);
    CloseStreamFile_13AE74((int)&unk_1AF620);
    result = AilShutdown_13F7BC();
    soundFxEnabled_184380 = 0;
    midiMusicEnabled_184384 = 0;
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 184384: using guessed type int midiMusicEnabled_184384;
// 18439C: using guessed type int dword_18439C;


//----- (001121BA) --------------------------------------------------------
int sub_1121BA()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  StopAllSoundFx_112816();
  if ( dword_184394 )
    memset(dword_184394, 0, dword_184398);
  memset(dword_1AE0AC, 0, 1320);
  for ( i = 0; i < 33; ++i )
  {
    dword_1AE0CC[10 * i] = -1;
    dword_1AE0D0[10 * i] = -1;
  }
  dword_1AE0CC[0] = 1;
  dword_1AE0C8[0] = -1;
  dword_1AE0B4[0] = 1000000; // vlna 12: IDA false-positive "&loc_F4240" = konstanta 1e6 (AIL us)
  result = dword_184398;
  dword_1AE0D8 = dword_184398;
  dword_1AE0F8 = 0;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];
// 1AE0D8: using guessed type int dword_1AE0D8;
// 1AE0F8: using guessed type int dword_1AE0F8;


//----- (00112269) --------------------------------------------------------
void EnableSoundFx_112269()
{
  if ( dword_18439C )
  {
    if ( dword_184388 )
      soundFxEnabled_184380 = 1;
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 18439C: using guessed type int dword_18439C;


//----- (0011229C) --------------------------------------------------------
int DisableSoundFx_11229C()
{
  int result; // eax

  result = StopAllSoundFx_112816();
  soundFxEnabled_184380 = 0;
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;


//----- (001122C0) --------------------------------------------------------
int sub_1122C0(int a1)
{
  int v1; // eax
  int v4; // [esp+4h] [ebp-8h]

  // PORT (vlna 26): diagnostika prehravani zvuku - kde se retez zastavi.
  {
    static unsigned n = 0;
    if ( ++n <= 12 )
    {
      PortDebug_Checkpoint("1122C0.play.n", (int)n);
      PortDebug_Checkpoint("1122C0.soundOn_184380", soundFxEnabled_184380);
      PortDebug_Checkpoint("1122C0.effectId", a1);
    }
  }
  if ( !soundFxEnabled_184380 )
    return 0;
  v4 = sub_111AE2();
  {
    static unsigned n2 = 0;
    if ( ++n2 <= 12 )
      PortDebug_Checkpoint("1122C0.freeSlot", v4);
  }
  if ( !v4 )
    return 0;
  AilInitSample_140DFC((int *)dword_1B0670[v4]);
  AilSetSampleVolume_14129D(dword_1B0670[v4], (uint8_t)byte_1843A4);
  AilSetSamplePan_141313(dword_1B0670[v4], (uint8_t)byte_1843A5);
  // PORT (vlna 26): ztracena navratova hodnota - asm dela `call AilSetSampleFile_140E69 /
  // test eax, eax / jnz`, tedy zvuk se spusti jen kdyz set_sample_file uspel.
  // Drive se cetla neinicializovana `v1`, takze se sample nikdy nerozehral.
  v1 = AilSetSampleFile_140E69((_DWORD *)(uintptr_t)dword_1B0670[v4], a1, -1);
  if ( !v1 )
    return 0;
  AilStartSample_141073((_DWORD *)dword_1B0670[v4]);
  return v4;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1843A4: using guessed type char byte_1843A4;
// 1843A5: using guessed type char byte_1843A5;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112399) --------------------------------------------------------
int sub_112399_131(int a1)
{
  int v1; // eax
  int v2; // eax
  int i; // [esp+4h] [ebp-14h]
  int v6; // [esp+Ch] [ebp-Ch]
  int v7; // [esp+10h] [ebp-8h]

  PortDebug_Checkpoint("zvuk.112399_vstup", a1);
  if ( !soundFxEnabled_184380 )
  {
    PortDebug_Checkpoint("zvuk.112399_zvuk_vypnut", 0);
    return 0;
  }
  v7 = sub_111AE2();
  if ( !v7 || !a1 || !dword_184394 || !dword_184398 )
  {
    PortDebug_Checkpoint("zvuk.112399_slot", v7);
    PortDebug_Checkpoint("zvuk.112399_184394", dword_184394);
    PortDebug_Checkpoint("zvuk.112399_184398", dword_184398);
    return 0;
  }
  for ( i = 0; i < 33; ++i )
  {
    if ( dword_1AE0C8[10 * i] == a1 && dword_1AE0B4[10 * i] )
    {
      if ( dword_1AE0B4[10 * i] == -1 )
      {
        dword_1AE0B4[10 * i] = 1;
        byte_1AE0B8[40 * i] = v7;
LABEL_21:
        AilInitSample_140DFC((int *)dword_1B0670[v7]);
        AilSetSampleVolume_14129D(dword_1B0670[v7], (uint8_t)byte_1843A4);
        AilSetSamplePan_141313(dword_1B0670[v7], (uint8_t)byte_1843A5);
        AilRegisterEosCallback_141F1F(dword_1B0670[v7], (int)sub_1119BE);
        AilSetSampleFile_140E69((_DWORD *)dword_1B0670[v7], dword_184394 + dword_1AE0AC[10 * i], -1);
        AilStartSample_141073((_DWORD *)dword_1B0670[v7]);
        ++dword_184457;
        PortDebug_Checkpoint("zvuk.112399_spusteno_z_cache", a1);
        return v7;
      }
      if ( dword_1AE0B4[10 * i] > 0 )
      {
        byte_1AE0B8[40 * i + dword_1AE0B4[10 * i]++] = v7;
        goto LABEL_21;
      }
    }
  }
  v1 = sub_13AFD2((int)&unk_1AE5D4, a1);
  if ( !v1 )
  {
    PortDebug_Checkpoint("zvuk.112399_13AFD2_nenasel", a1);
    return 0;
  }
  v6 = sub_111D70(v7, a1, v1);
  if ( !v6 )
  {
    PortDebug_Checkpoint("zvuk.112399_111D70_selhal", a1);
    return 0;
  }
  sub_13AEBB((int)&unk_1AE5D4, a1, v6);
  AilInitSample_140DFC((int *)dword_1B0670[v7]);
  AilSetSampleVolume_14129D(dword_1B0670[v7], (uint8_t)byte_1843A4);
  AilSetSamplePan_141313(dword_1B0670[v7], (uint8_t)byte_1843A5);
  // PORT (vlna 26 pokr. 54): ZTRACENA NAVRATOVA HODNOTA - proto nehral zvuk
  // pri otevirani menu. Tahle vetev se jde poprve, kdyz jeste neni vzorek v
  // cache (`sub_13AFD2` ho nenajde) - a prave sem spadaji zvuky animace
  // otevirajiciho se menu (`PlaySoundEffect_147D7(53)` na snimku 5 a `(54)` na 46).
  // asm (sub_112399, 0x1125FB):
  //     call AilSetSampleFile_140E69 / add esp, 0Ch / test eax, eax / jnz loc_112610
  // Dekompilat volani zahodil a testoval NEINICIALIZOVANE `v2`, takze se
  // nahodne (a vetsinou) vracelo 0 JESTE PRED `AilStartSample_141073`, coz je az to
  // skutecne spusteni prehravani. Cesta pres cache (LABEL_21 vyse) tuhle
  // kontrolu vubec nema, proto uz jednou nacteny zvuk hral.
  v2 = AilSetSampleFile_140E69((_DWORD *)dword_1B0670[v7], v6, -1);
  if ( !v2 )
  {
    PortDebug_Checkpoint("zvuk.112399_neuspech_140E69", a1);
    return 0;
  }
  AilRegisterEosCallback_141F1F(dword_1B0670[v7], (int)sub_1119BE);
  AilStartSample_141073((_DWORD *)dword_1B0670[v7]);
  ++dword_184457;
  // Kontrolni bod (REORION2_TRACE=1): cislo prave spustenehoe zvukoveho
  // efektu. Zvuky animace otevirajiciho se menu jsou 53 a 54.
  PortDebug_Checkpoint("zvuk.112399_spusteno", a1);
  return v7;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 1843A4: using guessed type char byte_1843A4;
// 1843A5: using guessed type char byte_1843A5;
// 184457: using guessed type int dword_184457;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112656) --------------------------------------------------------
int sub_112656()
{
  return 100 * dword_1843A7 / 127;
}
// 1843A7: using guessed type int dword_1843A7;


//----- (00112686) --------------------------------------------------------
char sub_112686(int a1)
{
  char result; // al
  int v2; // [esp+0h] [ebp-10h]
  int v3; // [esp+4h] [ebp-Ch]
  int i; // [esp+Ch] [ebp-4h]

  if ( 127 * a1 / 100 >= 0 )
  {
    if ( 127 * a1 / 100 <= 127 )
      v3 = 127 * a1 / 100;
    else
      v3 = 127;
    v2 = v3;
  }
  else
  {
    v2 = 0;
  }
  dword_1843A7 = v2;
  result = v2;
  byte_1843A4 = v2;
  for ( i = 1; i <= 16; ++i )
  {
    if ( sub_1128EA(i) && sub_11299D(i) > (uint8_t)byte_1843A4 && i != dword_184447 )
      sub_1129FA(i, (uint8_t)byte_1843A4);
    result = i;
  }
  return result;
}
// 1843A4: using guessed type char byte_1843A4;
// 1843A7: using guessed type int dword_1843A7;
// 184447: using guessed type int dword_184447;


//----- (0011275E) --------------------------------------------------------
void sub_11275E(int a1)
{
  if ( soundFxEnabled_184380 && a1 > 0 && a1 < 33 )
    AilStartSample_141073((_DWORD *)dword_1B0670[a1]);
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001127A3) --------------------------------------------------------
int StopSoundFx_1127A3(int result)
{
  int v1; // [esp+0h] [ebp-4h]

  v1 = result;
  if ( soundFxEnabled_184380 )
  {
    if ( result == -1 )
    {
      return StopAllSoundFx_112816();
    }
    else if ( result && result <= 16 && result != dword_184447 )
    {
      AilStopSample_1410E0(dword_1B0670[result]);
      return sub_1119BE(dword_1B0670[v1]);
    }
  }
  return result;
}
// 112816: using guessed type int StopAllSoundFx_112816(void);
// 184380: using guessed type int soundFxEnabled_184380;
// 184447: using guessed type int dword_184447;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112816) --------------------------------------------------------
int StopAllSoundFx_112816()
{
  int result=0; // eax
  int i; // [esp+0h] [ebp-4h]

  if ( soundFxEnabled_184380 )
  {
    for ( i = 1; i <= 16; ++i )
    {
      StopSoundFx_1127A3(i);
      result = i;
    }
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;


//----- (00112857) --------------------------------------------------------
void sub_112857(int a1)
{
  if ( soundFxEnabled_184380 )
  {
    if ( a1 == -1 )
    {
      sub_1128A9();
    }
    else if ( a1 )
    {
      if ( a1 <= 16 )
        AilResumeSample_14114D(dword_1B0670[a1]);
    }
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001128A9) --------------------------------------------------------
int sub_1128A9()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  if ( soundFxEnabled_184380 )
  {
    for ( i = 1; i <= 16; ++i )
    {
      sub_112857(i);
      result = i;
    }
  }
  return result;
}
// 112857: using guessed type int sub_112857(_DWORD);
// 184380: using guessed type int soundFxEnabled_184380;


//----- (001128EA) --------------------------------------------------------
int sub_1128EA(int a1)
{
  int i; // [esp+4h] [ebp-Ch]
  int j; // [esp+8h] [ebp-8h]

  if ( !soundFxEnabled_184380 )
    return 0;
  if ( !a1 )
    return 0;
  for ( i = 0; i < 16; ++i )
  {
    if ( dword_1AE0B4[10 * i] > 0 )
    {
      for ( j = 0; j < dword_1AE0B4[10 * i]; ++j )
      {
        if ( (uint8_t)byte_1AE0B8[40 * i + j] == a1 )
          return 1;
      }
    }
  }
  return 0;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1AE0B4: using guessed type int dword_1AE0B4[];


//----- (0011299D) --------------------------------------------------------
int sub_11299D(int a1)
{
  int v1; // eax

  if ( !soundFxEnabled_184380 )
    return 0;
  if ( !a1 || a1 > 16 )
    return 0;
  /* PORT (vlna 106): navratova hodnota `AilSampleVolume_1415D5` (hlasitost samplu) se
     zahazovala a vracela se neinicializovana `v1`; `sub_1131F0` s ni pocital
     fade hlasitosti.
     DOCASNA SONDA: nesmyslny handle nahlas a nepredavej dal - pad byl prave
     v `sub_1577D0` na `*(handle + 64)`. */
  if ( (unsigned int)dword_1B0670[a1] < 0x1000u )
  {
    static int rep = 0;
    if ( rep < 3 )
    {
      ++rep;
      PortDebug_CrashLog("sub_11299D: kanal %d ma handle 0x%X (dword_184380=%d)",
                         a1, (unsigned)dword_1B0670[a1], soundFxEnabled_184380);
    }
    return 0;
  }
  return AilSampleVolume_1415D5(dword_1B0670[a1]);
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001129FA) --------------------------------------------------------
void sub_1129FA(int a1, int a2)
{
  if ( soundFxEnabled_184380 )
  {
    if ( a1 == -1 )
    {
      sub_112A5C(a2);
    }
    else if ( a1 && a1 <= 16 && a2 <= 127 )
    {
      AilSetSampleVolume_14129D(dword_1B0670[a1], a2);
    }
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112A5C) --------------------------------------------------------
char sub_112A5C(int a1)
{
  char v2; // [esp+4h] [ebp-Ch]
  int v3; // [esp+8h] [ebp-8h]
  int i; // [esp+Ch] [ebp-4h]

  v3 = a1;
  if ( soundFxEnabled_184380 )
  {
    if ( a1 >= 0 )
    {
      if ( a1 > 127 )
        v3 = 127;
    }
    else
    {
      v3 = 0;
    }
    if ( v3 <= dword_1843A7 )
      v2 = v3;
    else
      v2 = dword_1843A7;
    LOBYTE(a1) = v2;
    byte_1843A4 = v2;
    for ( i = 1; i <= 16; ++i )
    {
      if ( i != dword_184447 )
        sub_1129FA(i, v3);
      LOBYTE(a1) = i;
    }
  }
  return a1;
}
// 112A9A: conditional instruction was optimized away because %var_8.4<80u
// 1129FA: using guessed type int sub_1129FA(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843A4: using guessed type char byte_1843A4;
// 1843A7: using guessed type int dword_1843A7;
// 184447: using guessed type int dword_184447;


//----- (00112B06) --------------------------------------------------------
int sub_112B06(int a1)
{
  int v1; // eax

  if ( !soundFxEnabled_184380 || !a1 || a1 > 16 )
    return 64;
  v1 = AilSamplePan_1416BA(dword_1B0670[a1]);   /* 112B44 */
  return v1;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112B5C) --------------------------------------------------------
void sub_112B5C(int a1, int a2)
{
  if ( soundFxEnabled_184380 )
  {
    if ( a1 == -1 )
    {
      sub_112BBE(a2);
    }
    else if ( a1 && a1 <= 16 && a2 <= 127 )
    {
      AilSetSamplePan_141313(dword_1B0670[a1], a2);
    }
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112BBE) --------------------------------------------------------
char sub_112BBE(int a1)
{
  int v2; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  v2 = a1;
  if ( soundFxEnabled_184380 )
  {
    if ( a1 >= 0 )
    {
      if ( a1 > 127 )
        v2 = 127;
    }
    else
    {
      v2 = 0;
    }
    LOBYTE(a1) = v2;
    byte_1843A5 = v2;
    for ( i = 1; i <= 16; ++i )
    {
      sub_112B5C(i, v2);
      LOBYTE(a1) = i;
    }
  }
  return a1;
}
// 112B5C: using guessed type int sub_112B5C(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843A5: using guessed type char byte_1843A5;


//----- (00112C29) --------------------------------------------------------
void sub_112C29(int a1, int a2)
{
  int v3; // [esp+4h] [ebp-4h]

  v3 = a2;
  if ( a1 >= 1 && a1 <= 16 && a2 && soundFxEnabled_184380 )
  {
    if ( a2 == -1 )
      v3 = 0;
    if ( sub_1128EA(a1) )
      AilSetSampleLoopCount_141389(dword_1B0670[a1], v3);
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112C96) --------------------------------------------------------
int sub_112C96(int result, int a2)
{
  int v2; // [esp+0h] [ebp-8h]

  v2 = result;
  if ( result >= 1 && result <= 16 )
  {
    if ( soundFxEnabled_184380 )
    {
      result = a2;
      dword_1B06B4[v2] = a2;
    }
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00112CD9) --------------------------------------------------------
void sub_112CD9(int a1, int a2)
{
  int v2; // eax
  int v4; // [esp+8h] [ebp-4h]

  if ( a1 >= 1 && a1 <= 16 && soundFxEnabled_184380 )
  {
    v2 = AilSamplePlaybackRate_1414E4(dword_1B0670[a1]);   /* 112D19 mov [var_4], eax */
    v4 = a2 + v2;
    if ( a2 + v2 < 0 )
      v4 = 0;
    AilSetSamplePlaybackRate_141227(dword_1B0670[a1], v4);
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112D4F) --------------------------------------------------------
void EnableMidiMusic_112D4F()
{
  if ( dword_18439C )
  {
    if ( dword_18438C )
      midiMusicEnabled_184384 = 1;
  }
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 18438C: using guessed type int dword_18438C;
// 18439C: using guessed type int dword_18439C;


//----- (00112D82) --------------------------------------------------------
void DisableMidiMusic_112D82()
{
  sub_112FD4();
  midiMusicEnabled_184384 = 0;
}
// 184384: using guessed type int midiMusicEnabled_184384;


//----- (00112DA6) --------------------------------------------------------
void sub_112DA6(int a1)
{
  int v1; // eax

  if ( midiMusicEnabled_184384 )
  {
    v1 = AilInitSequence_1426D1((int **)dword_1B066C, a1, 0);   /* 112DDB */
    if ( v1 > 0 )
    {
      AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, (uint8_t)byte_1843A6, 200);
      AilStartSequence_1427CA((_DWORD *)dword_1B066C);
    }
  }
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1843A6: using guessed type char byte_1843A6;
// 1B066C: using guessed type int dword_1B066C;


//----- (00112E0F) --------------------------------------------------------
void sub_112E0F(int a1)
{
  int v1; // eax
  int i; // [esp+4h] [ebp-Ch]
  int v4; // [esp+Ch] [ebp-4h]

  if ( a1 && midiMusicEnabled_184384 )
  {
    for ( i = 0; i < 33; ++i )
    {
      if ( a1 + 512 == dword_1AE0C8[10 * i] && dword_1AE0B4[10 * i] )
      {
        if ( dword_1AE0B4[10 * i] == -1 )
        {
          dword_1AE0B4[10 * i] = 1;
LABEL_16:
          AilStopSequence_142837((_DWORD *)dword_1B066C);
          AilRegisterSequenceCallback_14390B(dword_1B066C, (int)sub_111A82);
          AilInitSequence_1426D1((int **)dword_1B066C, dword_1AE0AC[10 * i] + dword_184394, 0);
          AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, (uint8_t)byte_1843A6, 200);
          AilStartSequence_1427CA((_DWORD *)dword_1B066C);
          return;
        }
        if ( dword_1AE0B4[10 * i] > 0 )
        {
          ++dword_1AE0B4[10 * i];
          goto LABEL_16;
        }
      }
    }
    v1 = sub_13AFD2((int)&unk_1AF620, a1);
    if ( v1 )
    {
      v4 = sub_111D70(17, a1 + 512, v1);
      if ( v4 )
      {
        sub_13AEBB((int)&unk_1AF620, a1, v4);
        AilStopSequence_142837((_DWORD *)dword_1B066C);
        AilInitSequence_1426D1((int **)dword_1B066C, v4, 0);
        AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, (uint8_t)byte_1843A6, 200);
        AilRegisterSequenceCallback_14390B(dword_1B066C, (int)sub_111A82);
        AilStartSequence_1427CA((_DWORD *)dword_1B066C);
      }
    }
  }
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 184394: using guessed type int dword_184394;
// 1843A6: using guessed type char byte_1843A6;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1B066C: using guessed type int dword_1B066C;


//----- (00112FD4) --------------------------------------------------------
void sub_112FD4()
{
  if ( midiMusicEnabled_184384 )
    AilEndSequence_142911((_DWORD *)dword_1B066C);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (00113000) --------------------------------------------------------
void sub_113000()
{
  if ( midiMusicEnabled_184384 )
    AilResumeSequence_1428A4((_DWORD *)dword_1B066C);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (0011302C) --------------------------------------------------------
unsigned int sub_11302C(unsigned int result)
{
  if ( result < 0x80 )
  {
    if ( midiMusicEnabled_184384 )
    {
      byte_1843A6 = result;
      return AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, result, 200);
    }
  }
  return result;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1843A6: using guessed type char byte_1843A6;
// 1B066C: using guessed type int dword_1B066C;


//----- (0011307E) --------------------------------------------------------
int sub_11307E()
{
  int v0; // eax

  if ( !midiMusicEnabled_184384 )
    return 0;
  v0 = AilSequenceVolume_142CC2(dword_1B066C);   /* 1130AC */
  return v0;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001130BB) --------------------------------------------------------
void sub_1130BB(int a1)
{
  if ( midiMusicEnabled_184384 )
    AilSetSequenceLoopCount_142A82(dword_1B066C, a1);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001130F0) --------------------------------------------------------
int sub_1130F0(int result)
{
  if ( midiMusicEnabled_184384 )
    return AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, 0, 1000 * result);
  return result;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (0011312B) --------------------------------------------------------
int sub_11312B(int result)
{
  if ( midiMusicEnabled_184384 )
    return AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, 127, 1000 * result);
  return result;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (00113166) --------------------------------------------------------
bool sub_113166()
{
  int v0; // eax

  if ( !midiMusicEnabled_184384 )
    return 0;
  v0 = AilSequenceStatus_142AF8(dword_1B066C);   /* 113197 */
  return v0 == 4;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001131BB) --------------------------------------------------------
void sub_1131BB(int a1)
{
  if ( midiMusicEnabled_184384 )
    AilRegisterSequenceCallback_14390B(dword_1B066C, a1);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001131F0) --------------------------------------------------------
int g_ailSnapshot[17];
int g_ailSnapshotValid;

int sub_1131F0(int a1, int a2)
{
  /* DOCASNA SONDA (vlna 107): kontrola invariantu po fazich (recept z vlny 87).
     Handle 0x01010101 v `dword_1B0670` nevznika pri inicializaci (zmereno),
     takze ho nekdo prepisuje az za behu - tohle rekne KDY a na kterem indexu. */
  /* DOCASNA SONDA (vlna 108): `dword_1BB880` (ukazatel na paletu) se za behu
     meni na 0x01010101 a `SetPaletteDarkness_132C80` pak pise na tuhle adresu. Nastavuje ho
     jen `SetVideoMode_1248AB` na `&byte_1BB358`, takze kazda jina hodnota = prepis. */
  {
    static int palReported = 0;
    if ( !palReported && dword_1BB880 && dword_1BB880 != (int)(intptr_t)byte_1BB358 )
    {
      palReported = 1;
      PortDebug_CrashLog("dword_1BB880 prepsan: 0x%X (ma byt 0x%X)",
                         (unsigned)dword_1BB880, (unsigned)(uintptr_t)byte_1BB358);
      PortDebug_Backtrace("paleta.prepis", 6);
    }
  }
  if ( g_ailSnapshotValid )
  {
    int k;
    for ( k = 0; k < 17; ++k )
    {
      if ( dword_1B0670[k] != g_ailSnapshot[k] )
      {
        g_ailSnapshotValid = 0;   /* nahlas jen prvni zmenu */
        PortDebug_CrashLog("AIL handle prepsan: index %d  0x%X -> 0x%X",
                           k, (unsigned)g_ailSnapshot[k], (unsigned)dword_1B0670[k]);
        PortDebug_Backtrace("AIL.prepis", 6);
        break;
      }
    }
  }
  int v2; // eax
  unsigned int v3; // eax
  int v4; // [esp+0h] [ebp-20h]
  int v5; // [esp+8h] [ebp-18h]
  int i; // [esp+Ch] [ebp-14h]
  int v7; // [esp+10h] [ebp-10h]
  int v8; // [esp+10h] [ebp-10h]
  int v9; // [esp+14h] [ebp-Ch]
  int v10; // [esp+18h] [ebp-8h]
  bool v11; // [esp+1Ch] [ebp-4h]
  int r = a1;   /* eax: untouched when the sound is off (113205) */

  if ( soundFxEnabled_184380 )
  {
    for ( i = 1; i < 16; ++i )
    {
      if ( dword_1B06B4[i] && sub_1128EA(i) )
      {
        v5 = sub_11299D(i) - dword_1B06B4[i] <= 0 ? 0 : sub_11299D(i) - dword_1B06B4[i];
        a2 = v5;
        sub_1129FA(i, v5);
        if ( !v5 )
        {
          StopSoundFx_1127A3(i);
          dword_1B06B4[i] = 0;
        }
      }
    }
    { static int n = 0;
      if ( (n++ % 200) == 0 )
        PortDebug_Checkpoint("hudba.obsluha_437_42B",
                             ((dword_184437 != 0) << 16) | (streamMusicSample_18442B != 0)); }
    r = 15;   /* 11321D: eax = last loop index */
    if ( dword_184437 && streamMusicSample_18442B )
    {
      if ( dword_1843AB )
      {
        a2 = GetStreamMusicSampleVolume_113B56() + dword_18444F;
        v7 = a2;
        if ( a2 >= streamMusicVolume_18444B )
        {
          v7 = streamMusicVolume_18444B;
          dword_1843AB = 0;
        }
        SetStreamMusicSampleVolume_113AF2(v7);
      }
      // PORT (vlna 26 pokr. 47): dalsi dve ZTRACENE NAVRATOVE HODNOTY ze
      // stejne rodiny jako v sub_111AE2/PlayStreamMusic_113765. `AilSampleStatus_1413FF`
      // (stav samplu) i `AilSampleBufferReady_141A76` (index hotoveho bufferu) vraci vysledek
      // v EAX a asm ho uklada:  call AilSampleBufferReady_141A76 / add esp,4 /
      // mov [ebp+var_8], eax / cmp [ebp+var_8], 0FFFFFFFFh
      // Dekompilat volani zahodil a porovnaval neinicializovane `v2`/`v3`,
      // takze obsluha streamu skakala do nahodne vetve - zmereno, ze skoncila
      // na fatalnim "AIL error" hned po rozjeti hudby menu.
      v2 = AilSampleStatus_1413FF(streamMusicSample_18442B);
      v11 = v2 == 2;
      v3 = AilSampleBufferReady_141A76((_DWORD *)streamMusicSample_18442B);
      v10 = v3;
      r = v3;   /* 11333A: eax = -1 when no buffer is done */
      if ( v3 == -1 )
      {
        if ( v11 )
        {
          v8 = GetStreamMusicSampleVolume_113B56();
          AilStopSample_1410E0(streamMusicSample_18442B);
          dword_184437 = 0;
          r = fclose(dword_18442F);   /* 113405 */
          dword_18442F = 0;
          streamMusicSample_18442B = 0;
          dword_184447 = 0;
          dword_18444F = -1;
          if ( streamMusicLoops_18443B )
          {
            if ( dword_184443 >= 1 )
              r = PlayStreamMusic_113765(dword_184443, v8);   /* 113458 */
            else
              r = sub_113475(byte_1AE054, a2);   /* 113449 */
            if ( streamMusicLoops_18443B > 0 )
              --streamMusicLoops_18443B;
          }
        }
      }
      else
      {
        if ( v3 > 1 )
          ExitWithMessage_126487(aAilError, a2);
        if ( dword_18443F <= dword_184433 )
          v4 = dword_18443F;
        else
          v4 = dword_184433;
        v9 = fread(dword_1AE0A4[v3], 1, v4, dword_18442F);
        dword_18443F -= v9;
        // PORT (docasne mereni): pad v mixeru na ukazateli 0x80000008 -
        // overujeme, co se do samplu vlastne zaradi.
        { static int n = 0;
          if ( n++ < 6 ) {
            PortDebug_Checkpoint("hudba.zarad_index", v10);
            PortDebug_Checkpoint("hudba.zarad_buffer", dword_1AE0A4[v10 & 1]);
            PortDebug_Checkpoint("hudba.zarad_delka", v9); } }
        r = AilLoadSampleBuffer_141B5B((int *)streamMusicSample_18442B, v10, dword_1AE0A4[v10], v9);   /* 1133C9 */
      }
    }
  }
  return r;
}
// 113765: using guessed type int PlayStreamMusic_113765(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843AB: using guessed type int dword_1843AB;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184433: using guessed type int dword_184433;
// 184437: using guessed type int dword_184437;
// 18443B: using guessed type int streamMusicLoops_18443B;
// 18443F: using guessed type int dword_18443F;
// 184443: using guessed type int dword_184443;
// 184447: using guessed type int dword_184447;
// 18444B: using guessed type int streamMusicVolume_18444B;
// 18444F: using guessed type int dword_18444F;
// 1AE0A4: using guessed type int dword_1AE0A4[];
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00113475) --------------------------------------------------------
int sub_113475(char *a1, int a2)
{
  int v2; // eax
  char v4[80]; // [esp+0h] [ebp-60h] BYREF
  char *v5; // [esp+50h] [ebp-10h]
  int v6; // [esp+58h] [ebp-8h]

  v5 = a1;
  if ( !soundFxEnabled_184380 || !streamMusicEnabled_184453 )
    return 0;
  v6 = sub_111AE2();
  if ( !v6 )
    return 0;
  if ( !dword_184427 )
  {
    // PORT (vlna 26 pokr. 51): STEJNA ztracena navratova hodnota jako v
    // sesterske PlayStreamMusic_113765 (vlna 26 pokr. 46). asm (sub_113475, loc_1134BE):
    //     call AilMinimumSampleBufferSize_14197D / add esp, 0Ch / shl eax, 5 / mov dword_17C433, eax
    // Dekompilat volani zahodil a nasobil neinicializovane `v2`, takze
    // velikost obou nmalloc bufferu vysla ze smeti.
    v2 = AilMinimumSampleBufferSize_14197D((_DWORD *)dword_184388, 22050, 2);
    dword_184433 = 32 * v2;
    dword_1AE0A4[0] = nmalloc(32 * v2);
    dword_1AE0A8 = nmalloc(dword_184433);
    if ( !dword_1AE0A4[0] || !dword_1AE0A4[1] )
      ExitWithMessage_126487(aOutOfMemory, a2);
    dword_184427 = 1;
  }
  if ( streamMusicSample_18442B )
    AilStopSample_1410E0(streamMusicSample_18442B);
  if ( dword_18442F && dword_184443 < 1 )
    fclose(dword_18442F);
  dword_18443F = 0;
  dword_184443 = -1;
  // PORT (vlna 26 pokr. 50): `dword_1AE0A4` je POLE UKAZATELU - nulovat se
  // musi buffer, na ktery ukazuje prvek [0], ne pamet, kde lezi samotne pole.
  // Sesterska `PlayStreamMusic_113765` to ma spravne; tady dekompilat zamenil pole za
  // ukazatel a memset prepisoval globaly.
  memset(dword_1AE0A4[0], 0, dword_184433);
  memset(dword_1AE0A4[1], 0, dword_184433);
  if ( FileExists_11181C((int)v5) )
  {
    dword_18442F = fopen(v5, aRb_2);
  }
  else
  {
    strcpy(v4, byte_184544);
    strcat(v4, v5);
    if ( !FileExists_11181C((int)v4) )
      return 0;
    dword_18442F = fopen(v4, aRb_2);
  }
  if ( !dword_18442F )
  {
    sprintf(v4, "\nError opening %s\n", v5);
    ExitWithMessage_126487(v4, (int)aRb_2);
  }
  fread(dword_1AE0A4[0], 1, 44, dword_18442F);
  dword_18443F = *(_DWORD *)(dword_1AE0A4[0] + 40);
  if ( !dword_18442F )
    return 0;
  strcpy(&unk_1AE054, v5);
  dword_184437 = 1;
  streamMusicSample_18442B = dword_1B0670[v6];
  AilInitSample_140DFC((int *)streamMusicSample_18442B);
  AilSetSampleType_140FF1(streamMusicSample_18442B, 2, 0);
  AilSetSamplePlaybackRate_141227(streamMusicSample_18442B, 22050);
  ((void (*)())(void*)sub_1131F0)();
  return v6;
}
// 1131F0: using guessed type int sub_1131F0(void);
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13CB78: using guessed type int nmalloc(_DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 184427: using guessed type int dword_184427;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184433: using guessed type int dword_184433;
// 184437: using guessed type int dword_184437;
// 18443F: using guessed type int dword_18443F;
// 184443: using guessed type int dword_184443;
// 184453: using guessed type int streamMusicEnabled_184453;
// 1AE0A4: using guessed type int dword_1AE0A4;
// 1AE0A8: using guessed type int dword_1AE0A8;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001136CA) --------------------------------------------------------
int sub_1136CA(int result)
{
  streamMusicLoops_18443B = result;
  return result;
}
// 18443B: using guessed type int streamMusicLoops_18443B;


//----- (001136EC) --------------------------------------------------------
int SetStreamLbxName_1136EC(_BYTE *a1)
{
  unsigned int i; // [esp+4h] [ebp-4h]

  if ( *a1 )
    strcpy(aStreamLbx_0, a1);
  for ( i = 0; strlen(a1) > i; ++i )
  {
    if ( a1[i] == 46 )
    {
      a1[i] = 0;
      return strcat(a1, aLbx);
    }
  }
  return strcat(a1, aLbx);
}
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 14432F: using guessed type int strlen(_DWORD);


//----- (00113765) --------------------------------------------------------
int PlayStreamMusic_113765(int a1, int a2)
{
  int v2; // eax
  int v3; // eax
  int v5; // [esp+0h] [ebp-68h]
  _BYTE v6[80]; // [esp+4h] [ebp-64h] BYREF
  int v7; // [esp+54h] [ebp-14h]
  int v8; // [esp+58h] [ebp-10h]
  int v9; // [esp+60h] [ebp-8h]

  v8 = a1;
  v7 = a2;
  PortDebug_Checkpoint("hudba.113765_skladba", a1);
  PortDebug_Checkpoint("hudba.113765_povoleno_184453", streamMusicEnabled_184453);
  PortDebug_Checkpoint("hudba.113765_zvuk_184380", soundFxEnabled_184380);
  if ( a1 < 1 || !streamMusicEnabled_184453 || !soundFxEnabled_184380 )
    return 0;
  PortDebug_Checkpoint("hudba.113765_prosel", 1);
  v9 = sub_111AE2();
  PortDebug_Checkpoint("hudba.113765_slot", v9);
  if ( !v9 )
    return 0;
  if ( !dword_184427 )
  {
    v5 = 16;
    dword_1AE0A4[0] = 0;
    dword_1AE0A8 = 0;
    while ( v5 && (!dword_1AE0A4[0] || !dword_1AE0A8) )
    {
      // PORT (vlna 26 pokr. 46): dalsi ZTRACENA NAVRATOVA HODNOTA.
      // `AilMinimumSampleBufferSize_14197D` (velikost bufferu pro dany format) vraci vysledek v EAX
      // a asm ho hned nasobi poctem bufferu:
      //   call AilMinimumSampleBufferSize_14197D / add esp,0Ch / mov edx,[var_68] / imul edx, eax
      // IDA volani zahodila a nasobila NEINICIALIZOVANE `v2`, takze
      // `dword_184433` (a tim i velikosti obou nmalloc bufferu) vysly ze
      // smeti - alokace pak selhala a hudba menu se nerozjela.
      v2 = AilMinimumSampleBufferSize_14197D((_DWORD *)dword_184388, 22050, 2);
      a2 = v2 * v5;
      dword_184433 = v2 * v5;
      dword_1AE0A4[0] = nmalloc(v2 * v5);
      dword_1AE0A8 = nmalloc(dword_184433);
      v5 -= 2;
    }
    if ( !dword_1AE0A4[0] || !dword_1AE0A8 )
      ExitWithMessage_126487(aOutOfMemory, a2);
    dword_184427 = 1;
  }
  if ( streamMusicSample_18442B )
    AilStopSample_1410E0(streamMusicSample_18442B);
  if ( dword_18442F )
    fclose(dword_18442F);
  dword_18443F = 0;
  dword_184443 = v8;
  memset(dword_1AE0A4[0], 0, dword_184433);
  memset(dword_1AE0A8, 0, dword_184433);
  PortDebug_Checkpoint("hudba.113765_hledani", FileExists_11181C((int)aStreamLbx_0));
  PortDebug_Checkpoint("hudba.113765_jmeno0", (uint8_t)aStreamLbx_0[0]);
  if ( FileExists_11181C((int)aStreamLbx_0) )
  {
    dword_18442F = fopen(aStreamLbx_0, aRb_2);
  }
  else
  {
    strcpy(v6, byte_184544);
    strcat(v6, aStreamLbx_0);
    if ( !FileExists_11181C((int)v6) )
      return 0;
    dword_18442F = fopen(v6, aRb_2);
  }
  if ( !dword_18442F )
    return 0;
  fread(unk_1AD854, 2048, 1, dword_18442F);
  fseek(dword_18442F, *(int *)((char *)unk_1AD854 + 8 + 4 * v8), SEEK_SET);
  fread(dword_1AE0A4[0], 1, 44, dword_18442F);
  dword_18443F = *(_DWORD *)(dword_1AE0A4[0] + 40);
  strcpy(byte_1AE054, aStreamLbx_0);
  dword_184437 = 1;
  streamMusicSample_18442B = dword_1B0670[v9];
  dword_184447 = v9;
  AilInitSample_140DFC((int *)streamMusicSample_18442B);
  AilSetSampleType_140FF1(streamMusicSample_18442B, 2, 0);
  AilSetSamplePlaybackRate_141227(streamMusicSample_18442B, 22050);
  SetStreamMusicSampleVolume_113AF2(v7);
  sub_1131F0(0, (int)aStreamLbx_0);
  PortDebug_Checkpoint("hudba.113765_hotovo_handle", streamMusicSample_18442B);
  return v9;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13CB78: using guessed type int nmalloc(_DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 184427: using guessed type int dword_184427;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184433: using guessed type int dword_184433;
// 184437: using guessed type int dword_184437;
// 18443F: using guessed type int dword_18443F;
// 184443: using guessed type int dword_184443;
// 184447: using guessed type int dword_184447;
// 184453: using guessed type int streamMusicEnabled_184453;
// 1AE0A4: using guessed type int dword_1AE0A4[];
// 1AE0A8: using guessed type int dword_1AE0A8;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00113A20) --------------------------------------------------------
int PlayStreamMusicDefaultVolume_113A20(int a1)
{
  return PlayStreamMusic_113765(a1, streamMusicVolume_18444B);
}
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113A4E) --------------------------------------------------------
int StopStreamMusic_113A4E()
{
  int result=0; // eax

  if ( soundFxEnabled_184380 && streamMusicSample_18442B )
  {
    AilStopSample_1410E0(streamMusicSample_18442B);
    result = 4 * dword_184447;
    dword_1B06B4[dword_184447] = 0;
    dword_184437 = 0;
    if ( dword_18442F )
      result = fclose(dword_18442F);
    dword_18442F = 0;
    streamMusicSample_18442B = 0;
    dword_184447 = 0;
    dword_18444F = -1;
    streamMusicLoops_18443B = 0;
    dword_1843AB = 0;
  }
  return result;
}
// 12697A: using guessed type int fclose(_DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843AB: using guessed type int dword_1843AB;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184437: using guessed type int dword_184437;
// 18443B: using guessed type int streamMusicLoops_18443B;
// 184447: using guessed type int dword_184447;
// 18444F: using guessed type int dword_18444F;
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00113AF2) --------------------------------------------------------
void SetStreamMusicSampleVolume_113AF2(int a1)
{
  int v1; // [esp+0h] [ebp-4h]
  int v2; // [esp+0h] [ebp-4h]

  v1 = a1;
  if ( soundFxEnabled_184380 )
  {
    if ( a1 > streamMusicVolume_18444B )
      v1 = streamMusicVolume_18444B;
    v2 = 127 * v1 / 100;
    if ( streamMusicSample_18442B )
      AilSetSampleVolume_14129D(streamMusicSample_18442B, v2);
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113B56) --------------------------------------------------------
int GetStreamMusicSampleVolume_113B56()
{
  int v0; // eax

  if ( !streamMusicSample_18442B )
    return 0;
  v0 = AilSampleVolume_1415D5(streamMusicSample_18442B);   /* 113B7B mov [var_8], eax */
  return 100 * v0 / 127;
}
// 18442B: using guessed type int streamMusicSample_18442B;


//----- (00113BAC) --------------------------------------------------------
int SetStreamMusicLoops_113BAC(int result)
{
  streamMusicLoops_18443B = result;
  return result;
}
// 18443B: using guessed type int streamMusicLoops_18443B;


//----- (00113BCE) --------------------------------------------------------
bool sub_113BCE()
{
  int v0; // eax
  int v2; // [esp+0h] [ebp-4h]

  if ( soundFxEnabled_184380 )
  {
    v2 = 0;
    if ( streamMusicSample_18442B )
    {
      v0 = AilSampleStatus_1413FF(streamMusicSample_18442B);   /* 113C08 */
      if ( v0 == 4 )
        return 1;
    }
  }
  else
  {
    return 0;
  }
  return v2;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 18442B: using guessed type int streamMusicSample_18442B;


//----- (00113C28) --------------------------------------------------------
int FadeOutStreamMusic_113C28(int result)
{
  if ( soundFxEnabled_184380 )
  {
    if ( dword_184447 > 0 )
    {
      dword_1843AB = 0;
      return sub_112C96(dword_184447, result);
    }
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1843AB: using guessed type int dword_1843AB;
// 184447: using guessed type int dword_184447;


//----- (00113C6B) --------------------------------------------------------
unsigned int SetStreamMusicVolume_113C6B(unsigned int result)
{
  if ( result <= 0x64 )
    streamMusicVolume_18444B = result;
  return result;
}
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113C9B) --------------------------------------------------------
int GetStreamMusicVolume_113C9B()
{
  return streamMusicVolume_18444B;
}
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113CBD) --------------------------------------------------------
int FadeInStreamMusic_113CBD(int result)
{
  // PORT (docasne mereni): `dword_1B06B4` ma 17 prvku a index se nikde
  // nekontroluje - podezreni na zapis mimo pole (soused dword_1B06F8/FC uz
  // jednou obeti prepisu byl).
  PortDebug_Checkpoint("hudba.113CBD_index", dword_184447);
  dword_1B06B4[dword_184447] = 0;
  dword_18444F = result;
  dword_1843AB = 1;
  return result;
}
// 1843AB: using guessed type int dword_1843AB;
// 184447: using guessed type int dword_184447;
// 18444F: using guessed type int dword_18444F;
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00113CFB) --------------------------------------------------------
void EnableStreamMusic_113CFB()
{
  if ( dword_18439C )
    streamMusicEnabled_184453 = 1;
}
// 18439C: using guessed type int dword_18439C;
// 184453: using guessed type int streamMusicEnabled_184453;


//----- (00113D23) --------------------------------------------------------
int DisableStreamMusic_113D23()
{
  int result; // eax

  result = StopStreamMusic_113A4E();
  streamMusicEnabled_184453 = 0;
  return result;
}
// 184453: using guessed type int streamMusicEnabled_184453;


