#include <stdarg.h>
#include "orion_common.h"

/* digital sound streaming (0x149890 - 0x14BC40) */

//----- (00149890) --------------------------------------------------------
char sub_149890(unsigned int a1, int a2)
{
  unsigned int v2; // ebx

  v2 = a1;
  // PORT (vlna 26): tenhle blok instaluje CELOU audio vtable vcetne
  // `dword_189164` (otevreni audio streamu videa) - a je podminen tim, ze
  // `dword_18A5AC` je jeste NULL. Nastavuje ho ale i `sub_15C730`; kdyz
  // probehne driv, instalace se tise preskoci a video pak nema audio stopu
  // (`a1[264]` zustane -1).
  PortDebug_Checkpoint("149890.install_block", dword_18A5AC == NULL);
  if ( !dword_18A5AC )
  {
    dword_18916C = 0;
    dword_1C3C34 = (int (*)(_DWORD))sub_149F20;
    dword_189164 = (int)sub_149C80;
    dword_1C3C3C = (int)sub_149BC0;
    dword_1C3C38 = (int (*)(_DWORD))sub_149ED0;
    dword_1C3C30 = sub_149C40;
    dword_189168 = sub_149C40;
    dword_189170 = sub_149950;
    off_18A5B8 = (int (*)())sub_149A20;
    dword_18A5AC = (int (*)(_DWORD))sub_149B30;
    dword_1C9830 = (int)sub_1499C0;
  }
  // PORT (vlna 26): `a2` je DIG_DRIVER (volajici predava dword_184388) a
  // stava se z nej `dword_189140`, ze ktereho pak `sub_149C80` otevira audio
  // stopu videa. Kdyz uz nejake video bezi (`dword_18913C`), funkce se vraci
  // driv a `dword_189140` zustane 0 -> audio se neotevre. Odtud zbytkovy
  // nedeterminismus "jednou zvuk je, jindy neni".
  PortDebug_Checkpoint("149890.a2_digDriver", a2);
  PortDebug_Checkpoint("149890.activeVideo_18913C", dword_18913C);
  if ( dword_18913C )
    return 0;
  dword_189140 = a2;
  if ( a1 <= 0xC8 )
    v2 = 200;
  dword_1C3C1C = v2;
  dword_1C3C18 = 0x1234DD / v2;
  return 1;
}
// 149950: using guessed type int sub_149950(int, int, int);
// 1499C0: using guessed type int sub_1499C0();
// 149B30: using guessed type int sub_149B30();
// 149C40: using guessed type int sub_149C40(int);
// 18913C: using guessed type int dword_18913C;
// 189140: using guessed type int dword_189140;
// 189164: using guessed type int dword_189164;
// 189168: using guessed type int (*dword_189168)(_DWORD);
// 18916C: using guessed type int (*dword_18916C)(_DWORD);
// 189170: using guessed type int (*dword_189170)(_DWORD, _DWORD, _DWORD);
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);
// 18A5B8: using guessed type int (*off_18A5B8)();
// 1C3C18: using guessed type int dword_1C3C18;
// 1C3C1C: using guessed type int dword_1C3C1C;
// 1C3C30: using guessed type int (*dword_1C3C30)(_DWORD);
// 1C3C34: using guessed type int (*dword_1C3C34)(_DWORD);
// 1C3C38: using guessed type int (*dword_1C3C38)(_DWORD);
// 1C3C3C: using guessed type int dword_1C3C3C;
// 1C9830: using guessed type int dword_1C9830;


//----- (00149A20) --------------------------------------------------------
// Miles Sound System timer install (first call only). The original probed for a
// Windows sound VxD via `int 2Fh` (AX=1684h): if one was present (ES:DI != 0) it
// took the "VxD API found" path (loc_149A77 in Orion2.exe.asm) — just record the
// timer callback in dword_18A5AC and return; otherwise it installed a raw DOS PIT
// timer ISR (ports 0x43/0x40) and spun in `while(1)` until that interrupt fired.
// PORT: int 2Fh, the PIT and hardware interrupts do not exist here, so the DOS
// path would spin forever (the observed hang at the end of the intro). We take
// the "VxD present" path unconditionally — a modern OS owns the timing. Actual
// sound timing is not wired up yet (see port_sound); this only avoids the hang.
void sub_149A20()
{
  /* wave 184: the original under DOS (DOSBox) finds no VxD and takes loc_149A85: the
     ms counter stays sub_149B30 (set by sub_149890). Switching to sub_149B10 here made
     the port read live time (GAMEPLAY source 19 is empty) - not deterministic. */
  if ( ++dword_18914C == 1 && !dword_18A5AC )
    dword_18A5AC = (int (*)(_DWORD))sub_149B30;
}
// 149B10: using guessed type int sub_149B10();
// 149B30: using guessed type int sub_149B30();
// 149BB0: using guessed type int sub_149BB0(int);
// 189148: using guessed type int dword_189148;
// 18914C: using guessed type int dword_18914C;
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);
// 1C3C10: using guessed type int dword_1C3C10;
// 1C3C1C: using guessed type int dword_1C3C1C;


//----- (00149BC0) --------------------------------------------------------
void sub_149BC0(_DWORD *a1)
{
  int v1; // eax
  _DWORD *v2; // ecx

  if ( dword_18913C )
  {
    AilEndSample_1411BA(a1[14]);
    AilReleaseSampleHandle_140D8F(a1[14]);
    sub_1543D5(a1[21], 2 * a1[15]);
    FreeAligned_132614(a1[21]);
    v1 = dword_18913C;
    if ( a1 == (_DWORD *)dword_18913C )
    {
      dword_18913C = *(_DWORD *)(dword_18913C + 52);
    }
    else if ( *(_DWORD *)(dword_18913C + 52) )
    {
      while ( 1 )
      {
        // PORT (wave 25): +52 is a plain 32-bit "next" link (see the
        // `_DWORD` read/write of this same offset just above/below) -
        // reading it as a native pointer pulls in 4 garbage high bytes
        // on x64. Same bug class at every `_DWORD**`/`char**` cast onto
        // this struct's raw offsets in this file - fixed throughout.
        v2 = (_DWORD *)(uintptr_t)*(_DWORD *)(v1 + 52);
        if ( a1 == v2 )
          break;
        v1 = *(_DWORD *)(v1 + 52);
        if ( !*(_DWORD *)(v1 + 52) )
          return;
      }
      *(_DWORD *)(v1 + 52) = v2[13];
    }
  }
}
// 18913C: using guessed type int dword_18913C;


//----- (00149C80) --------------------------------------------------------
char sub_149C80( int a1, _DWORD *a2)
{
  bool v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  char result; // al
  int v7; // eax
  int v8; // eax
  int v9; // eax
  unsigned int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax

  // PORT (vlna 26 pokr. 27): audio stopa VIDEA je hotova a ZAPNUTA VE
  // VYCHOZIM STAVU. Drive byla za `REORION2_VIDEO_AUDIO=1`, protoze se
  // prehrala jen prvni davka a video se pak zastavilo; to je vyreseno
  // (emulovany AIL casovac + opravy mixeru, viz pokr. 19-26).
  // Vypnout se da `REORION2_VIDEO_AUDIO=0` - hodi se pri regresnim dumpu
  // snimku, kde zvuk jen zdrzuje.
  {
    static int s_enabled = -1;
    if ( s_enabled < 0 )
    {
      const char *e = getenv("REORION2_VIDEO_AUDIO");
      s_enabled = (e && *e == '0') ? 0 : 1;
    }
    if ( !s_enabled )
      return 0;
  }
  if ( dword_189140 )
    goto LABEL_12;
  if ( dword_189144 )
  {
    AilSetPreference_13F84F(6, dword_189140);
    v2 = (a1 & 0x20) != 0 || a2[19];
    AilSetPreference_13F84F(7, v2);
    AilSetPreference_13F84F(8, a2[18] != 0);
    // PORT (vlna 26): tri ztracene navratove hodnoty - asm po kazdem volani
    // dela `add esp,8 / mov dword_181140, eax`. Bez nich dostaval
    // `dword_189140` SMETI ZE ZASOBNIKU, takze audio jednou naskocilo
    // (smeti != 0 a != -1) a jindy vubec (smeti == 0). Odtud nedeterminismus.
    v3 = AilInstallDigDriverFile_140A57(aSb16Dig, 0);
    dword_189140 = v3;
    if ( !v3 )
    {
      v4 = AilInstallDigDriverFile_140A57(aSbproDig, 0);
      dword_189140 = v4;
      if ( !v4 )
      {
        v5 = AilInstallDigDriverFile_140A57(aSblasterDig, 0);
        dword_189140 = v5;
      }
    }
  }
  if ( dword_189140 )
  {
LABEL_12:
    if ( dword_189140 == -1 )
    {
      return 0;
    }
    else
    {
      if ( a2[18] )
      {
        if ( a2[19] )
          v7 = 3;
        else
          v7 = 1;
      }
      else if ( a2[19] )
      {
        v7 = 2;
      }
      else
      {
        v7 = 0;
      }
      // PORT (vlna 26): ztracena navratova hodnota - viz AilMinimumSampleBufferSize_14197D.
      v8 = AilMinimumSampleBufferSize_14197D((_DWORD *)(uintptr_t)dword_189140, a2[16], v7);
      v8 += 3;
      LOBYTE(v8) = v8 & 0xFC;
      a2[25] = v8;
      v9 = (a2[5] >> 2) + 4095;
      LOWORD(v9) = v9 & 0xF000;
      a2[15] = v9;
      v10 = a2[25];
      if ( v10 > a2[15] )
        a2[15] = v10;
      v11 = AllocAligned_13259F(2 * a2[15]);
      a2[21] = v11;
      if ( v11 )
      {
        sub_1543A1(a2[21], 2 * a2[15]);
        // PORT (vlna 26): ztracena navratova hodnota - asm dela
        // `call AilAllocateSampleHandle_140BB1 / add esp,4 / mov [esi+38h], eax / cmp ..., 0`,
        // tedy a2[14] (offset 0x38 = 56) je HANDLE SAMPLU pro audio stopu
        // videa. Drive se sem ulozila neinicializovana `v12`, takze
        // `sub_149E40` pak predal smeti do `AilSetSampleType_140FF1`/`sub_157780` a padalo
        // to na zapisu do `handle+52`.
        v12 = AilAllocateSampleHandle_140BB1(dword_189140);
        a2[14] = v12;
        PortDebug_Checkpoint("149C80.sampleHandle", v12);
        PortDebug_Checkpoint("149C80.digDriver_189140", dword_189140);
        if ( a2[14] )
        {
          a2[22] = a2[15] + a2[21];
          sub_149E40((int)a2);
          v13 = dword_18913C;
          dword_18913C = (int)a2;
          a2[13] = v13;
          return 1;
        }
        else
        {
          FreeAligned_132614(a2[21]);
          return 0;
        }
      }
      else
      {
        return 0;
      }
    }
  }
  else
  {
    result = 0;
    dword_189140 = -1;
  }
  return result;
}
// 18913C: using guessed type int dword_18913C;
// 189140: using guessed type int dword_189140;
// 189144: using guessed type int dword_189144;


//----- (00149E40) --------------------------------------------------------
void sub_149E40(int a1)
{
  int v2; // ebx
  int v3; // eax

  // PORT (vlna 26): a1+56 je 32bitove ULOZENY ukazatel (sample handle) -
  // `*(int**)` by ho na x64 precetlo jako 8bajtovy a natahlo sousedni a1+60
  // jako horni pulku. O par radek niz uz se stejne pole cte spravne jako
  // `*(_DWORD *)`. Stejna trida jako opravy ve vlne 25 (orion_part_22.c).
  AilInitSample_140DFC((int *)(uintptr_t)*(_DWORD *)(a1 + 56));
  v2 = *(_DWORD *)(a1 + 72);
  if ( v2 )
  {
    if ( *(_DWORD *)(a1 + 76) )
      v3 = 3;
    else
      v3 = 1;
  }
  else if ( *(_DWORD *)(a1 + 76) )
  {
    v3 = 2;
  }
  else
  {
    v3 = 0;
  }
  // PORT (vlna 26): `v3` je Miles sample type (bit0 = 16bit z a1+72,
  // bit1 = stereo z a1+76) - stejna hodnota, kterou dostane
  // AIL_set_sample_type. Predame ji port_sound, ktery podle ni otevre SDL
  // zarizeni; frekvenci bere DIG_DRIVER na +20.
  PortSound_SetStreamFormat(v3, *(int *)(uintptr_t)(*(_DWORD *)(a1 + 56) + 60));
  AilSetSampleType_140FF1(*(_DWORD *)(a1 + 56), v3, v2 != 0);
  AilSetSamplePlaybackRate_141227(*(_DWORD *)(a1 + 56), *(_DWORD *)(a1 + 64));
  AilSetSampleUserData_1420F9(*(_DWORD *)(a1 + 56), 0, a1);
  AilSetSampleVolume_14129D(*(_DWORD *)(a1 + 56), 127);
}


//----- (00149ED0) --------------------------------------------------------
unsigned int sub_149ED0(unsigned int *a1)
{
  int v1; // eax
  unsigned int v2; // eax
  unsigned int v3; // ecx

  sub_149F20();
  if ( a1[27] )
    v2 = (dword_18A5AC(v1) - a1[27]) * (uint64_t)a1[5] / 0x3E8;
  else
    v2 = a1[26];
  v3 = v2;
  if ( v2 > a1[26] )
  {
    a1[27] = 0;
    v3 = a1[26];
  }
  return v3 + a1[20];
}
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);


//----- (00149F20) --------------------------------------------------------
void sub_149F20()
{
  int i; // esi
  unsigned int v1; // eax
  unsigned int v2; // eax
  int v3; // ebp
  int v4; // eax
  unsigned int v5; // edi
  unsigned int v6; // eax
  char *v7; // eax
  int v8; // edx
  int v9; // eax
  int v10; // ecx
  int v11; // eax
  unsigned int v12; // ecx
  int v13; // [esp+0h] [ebp-10h]

  for ( i = dword_18913C; i; i = *(_DWORD *)(i + 52) )
  {
    v1 = *(_DWORD *)(uintptr_t)(i + 16);
    // PORT (vlna 26): vstupni brana dokoncovaciho bloku audio pumpy. `+16` =
    // cekajici bajty (plni je audio davky), `+100` = spodni hranice. Kdyz
    // brana neprojde, neposune se `+80`/`+104`/`+108` a prehravani se zasekne.
    {
      static unsigned n = 0;
      if ( ++n <= 6 || (n % 5000) == 0 )
      {
        PortDebug_Checkpoint("149F20.n", (int)n);
        PortDebug_Checkpoint("149F20.pending_16", v1);
        PortDebug_Checkpoint("149F20.lowWater_100", *(_DWORD *)(uintptr_t)(i + 100));
        PortDebug_Checkpoint("149F20.starved_68", *(_DWORD *)(uintptr_t)(i + 68));
        PortDebug_Checkpoint("149F20.submitted_104", *(_DWORD *)(uintptr_t)(i + 104));
        PortDebug_Checkpoint("149F20.base_80", *(_DWORD *)(uintptr_t)(i + 80));
      }
    }
    if ( v1 > *(_DWORD *)(uintptr_t)(i + 100) || *(_DWORD *)(uintptr_t)(i + 68) && v1 > 3 )
    {
      // PORT (vlna 26): ztracena navratova hodnota - viz AilSampleBufferReady_141A76.
      // Asm: `call AilSampleBufferReady_141A76 / mov edi, eax / mov ebp, eax / cmp edi, 1 /
      // ja`. Bez toho testovala audio "pumpa" neinicializovanou promennou a
      // dalsi audio davky se nikdy nezafrontily -> hra cekala a video stalo.
      v2 = (unsigned int)AilSampleBufferReady_141A76((_DWORD *)(uintptr_t)*(_DWORD *)(i + 56));
      v3 = v2;
      if ( v2 <= 1 )
      {
        v4 = dword_18A5AC(v2);
        v5 = *(_DWORD *)(i + 16);
        v13 = v4;
        LOWORD(v5) = v5 & 0xFFFC;
        v6 = *(_DWORD *)(i + 60);
        if ( v5 > v6 )
          v5 = v6 & 0xFFFFFFFC;
        // PORT (vlna 26): vsechny tri jsou 32bitove ULOZENE ukazatele - `*(char**)`
        // by je na x64 precetlo jako 8bajtove a natahlo sousedni dword jako horni
        // pulku (pad v qmemcpy/memmove na cteni z -1). Stejna trida jako opravy
        // ve vlne 25.
        v7 = sub_14A010(v5,
                        *(_DWORD *)(uintptr_t)(i + 4),
                        (char *)(uintptr_t)*(_DWORD *)(uintptr_t)i,
                        (char *)(uintptr_t)*(_DWORD *)(uintptr_t)(i + 8),
                        (char *)(uintptr_t)*(_DWORD *)(uintptr_t)(i + 4 * v3 + 84));
        v8 = *(_DWORD *)(i + 108);
        *(_DWORD *)(i + 8) = v7;
        // PORT (vlna 26): ztracena navratova hodnota - asm dela
        // `call AilSampleStatus_1413FF / add esp,4 / cmp eax, 2 / jnz`. `v9` je stav
        // samplu; bez nej se casove razitko startu prehravani (`i+108`)
        // aktualizovalo nahodne, a prave z nej pocita `sub_149ED0` prehranou
        // pozici. Kdyz pozice nerostla, `sub_14A090` obsluhoval donekonecna
        // (namereno ~2,5 miliardy iteraci) a video stalo.
        // Poradi zachovano: v asm je volani az v DRUHEM operandu OR, takze
        // se provede jen kdyz `!v8` neplati (zkracene vyhodnoceni).
        if ( !v8 || ((v9 = AilSampleStatus_1413FF(*(_DWORD *)(i + 56))) == 2) )
        {
          *(_DWORD *)(i + 108) = v13;
          v10 = *(_DWORD *)(i + 80);
          v11 = *(_DWORD *)(i + 104);
          *(_DWORD *)(i + 104) = 0;
          *(_DWORD *)(i + 80) = v11 + v10;
        }
        // PORT (vlna 26): i+56 je 32bitovy ulozeny sample handle - viz vyse.
        AilLoadSampleBuffer_141B5B((int *)(uintptr_t)*(_DWORD *)(uintptr_t)(i + 56),
                   v3,
                   *(_DWORD *)(uintptr_t)(i + 4 * v3 + 84),
                   v5);
        v12 = *(_DWORD *)(i + 16) - v5;
        *(_DWORD *)(i + 104) += v5;
        *(_DWORD *)(i + 16) = v12;
      }
    }
  }
}
// 18913C: using guessed type int dword_18913C;
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);


//----- (0014A010) --------------------------------------------------------
char *sub_14A010(unsigned int a1, int a2, char *a3, char *a4, char *a5)
{
  char *v5; // edx
  unsigned int v6; // ebp

  v5 = a4;
  v6 = a2 - (_DWORD)a4;
  if ( a2 - (int)a4 <= a1 )
  {
    if ( v6 )
    {
      qmemcpy(a5, a4, v6);
      a5 += v6;
      a1 -= v6;
    }
    v5 = a3;
  }
  if ( a1 )
  {
    qmemcpy(a5, v5, a1);
    v5 += a1;
  }
  return v5;
}


//----- (0014A090) --------------------------------------------------------
int sub_14A090(int a1, int a2, int a3, int a4, _DWORD *a5)
{
  int v6; // ebx
  int v7; // edx
  unsigned int v8; // edi
  unsigned int v9; // eax
  unsigned int v10; // ebx
  unsigned int v11; // edi

  // PORT (vlna 26 pokr. 19): tep emulovaneho AIL casovace. Tohle je herni
  // obsluzna funkce, kterou `sub_132869` vola v cekaci smycce dokola, takze
  // tep bezi i kdyz se video zastavi - narozdil od PortVga_BlitBackBuffer,
  // kde visel drive a kde umrel spolu s videem.
  // Referencni hodnoty z originalu (dosbox, Release build, DUMPREGS na
  // 0x0037A680 / 0x00386000): casovac 1136 volani po ~301 500 cyklech,
  // mixer 106 volani. Port mel pritom 2-3 volani mixeru.
  PortSound_ServiceTimer();

  if ( !a5 )
    return 0;
  if ( dword_189154 )
    a1 = ((int(*)())(void*)dword_1C3C34)();
  v6 = a5[264];
  if ( v6 != -1 )
  {
    if ( !a5[265] || a5[266] )
      return 0;
    // PORT (vlna 26): sem se to zacyklilo - obsluhuje se dal, dokud je
    // prehrana pozice pod prahem. Merime obe strany.
    {
      static unsigned n = 0;
      if ( (++n % 200000) == 1 )
      {
        PortDebug_Checkpoint("14A090.played", (int)dword_1C3C38(a5[v6 + 257]));
        PortDebug_Checkpoint("14A090.threshold", (int)(*(_DWORD *)(uintptr_t)(a5[a5[264] + 257] + 32) >> 7));
        PortDebug_Checkpoint("14A090.startStamp_27", *(int *)(uintptr_t)(a5[v6 + 257] + 108));
      }
    }
    if ( (unsigned int)dword_1C3C38(a5[v6 + 257]) >= *(_DWORD *)(uintptr_t)(a5[a5[264] + 257] + 32) >> 7 )
    {
      a5[265] = 0;
      return 0;
    }
    goto LABEL_21;
  }
  if ( a5[254] )
    return 0;
  v7 = dword_18A5AC(a1);
  v8 = a5[255];
  v9 = 100 * v7;
  if ( v8 == -1 )
  {
    a5[255] = a5[256] + v9;
LABEL_21:
    sub_14D000(a5);
    return 1;
  }
  if ( v9 < v8 )
    goto LABEL_21;
  v10 = v8 + a5[256];
  v11 = a5[256];
  a5[255] = v10;
  if ( v9 - v10 > v11 )
    a5[255] = v11 + v9;
  if ( a5[256] )
    a5[254] = 1;
  return 0;
}
// 189154: using guessed type int dword_189154;
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);
// 1C3C34: using guessed type int (*dword_1C3C34)(void);
// 1C3C38: using guessed type int (*dword_1C3C38)(_DWORD);


//----- (0014A1C0) --------------------------------------------------------
void sub_14A1C0(void (*a1)(), void (*a2)(), int a3, int a4)
{
  void (*v4)(); // esi
  void (*v5)(); // ebp
  int v6; // eax
  uint8_t i; // dl
  int v8; // eax

  v4 = a1;
  v5 = a2;
  if ( a4 && *(_DWORD *)(a4 + 1056) != -1 )
  {
    if ( (unsigned int)a2 > (unsigned int)sub_10000 )
      v5 = sub_10000;
    if ( (unsigned int)a1 > (unsigned int)sub_10000 )
      v4 = sub_10000;
    while ( (a3 & 0xFE000) != 0 )
    {
      v6 = 0x2000;
      for ( i = 0; i < 7u; ++i )
      {
        if ( (a3 & v6) != 0 )
        {
          a3 &= ~v6;
          goto LABEL_13;
        }
        v6 *= 2;
      }
      i = -1;
LABEL_13:
      if ( i < 7u )
      {
        v8 = a4 + 4 * i;
        if ( *(_DWORD *)(v8 + 1028) )
        {
          if ( dword_189170 )
            dword_189170(v4, v5, *(_DWORD *)(v8 + 1028));
        }
      }
    }
  }
}
// 10000: using guessed type void sub_10000();
// 189170: using guessed type int (*dword_189170)(_DWORD, _DWORD, _DWORD);


//----- (0014A2D0) --------------------------------------------------------
int sub_14A2D0(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  int v7; // eax
  int v8; // edi
  int v9; // ebx
  unsigned int v10; // ebx
  unsigned int v11; // edi
  unsigned int v12; // ebp
  unsigned int v13; // ecx
  unsigned int v14; // eax
  int v15; // eax
  int v16; // [esp+10h] [ebp-14h]
  int v17; // [esp+14h] [ebp-10h]

  if ( !a6 )
    return 0;
  if ( dword_189154 )
    a1 = ((int(*)())(void*)dword_1C3C34)();
  if ( !*(_DWORD *)(a6 + 996) || a5 == 2 )
    return 0;
  if ( !*(_DWORD *)(a6 + 1128) )
  {
    v7 = dword_18A5AC(a1);
    v8 = *(_DWORD *)(a6 + 1124);
    *(_DWORD *)(a6 + 1128) = v7;
    if ( v8 )
    {
      v9 = *(_DWORD *)(a6 + 1156);
      *(_DWORD *)(a6 + 1124) = 0;
      *(_DWORD *)(a6 + 1156) = v7 - v8 + v9;
    }
  }
  if ( *(_DWORD *)(a6 + 996) == 1 )
  {
    if ( !(uint8_t)sub_167F40(*(_DWORD *)(a6 + 928), (unsigned int *)(a6 + 1000)) )
    {
      result = *(_DWORD *)(a6 + 104);
      *(_DWORD *)(a6 + 996) = 0;
      if ( result )
      {
        *(_DWORD *)(a6 + 884) = 0;
        *(_DWORD *)(a6 + 888) = 0;
        *(_DWORD *)(a6 + 892) = 0;
        result = 1;
        *(_DWORD *)(a6 + 896) = 0;
      }
      return result;
    }
    *(_DWORD *)(a6 + 996) = 2;
  }
  v10 = *(_DWORD *)(a6 + 1000);
  v16 = *(_DWORD *)(a6 + 1004);
  v11 = v10 + *(_DWORD *)(a6 + 1008);
  v17 = *(_DWORD *)(a6 + 1012) + v16;
  if ( a5 == 1 )
  {
    while ( (uint8_t)sub_167F40(*(_DWORD *)(a6 + 928), (unsigned int *)(a6 + 1000)) )
    {
      if ( v10 > *(_DWORD *)(a6 + 1000) )
        v10 = *(_DWORD *)(a6 + 1000);
      if ( *(_DWORD *)(a6 + 1008) + *(_DWORD *)(a6 + 1000) > v11 )
        v11 = *(_DWORD *)(a6 + 1008) + *(_DWORD *)(a6 + 1000);
      v17 = *(_DWORD *)(a6 + 1012) + *(_DWORD *)(a6 + 1004);
    }
  }
  else
  {
    v12 = (unsigned int)(5 * *(_DWORD *)(a6 + 1012) * *(_DWORD *)(a6 + 1008)) >> 2;
    while ( (uint8_t)sub_167F40(*(_DWORD *)(a6 + 928), (unsigned int *)(a6 + 1000)) )
    {
      v13 = *(_DWORD *)(a6 + 1000);
      v12 += (unsigned int)(5 * *(_DWORD *)(a6 + 1012) * *(_DWORD *)(a6 + 1008)) >> 2;
      if ( v10 <= v13 )
        v13 = v10;
      v14 = *(_DWORD *)(a6 + 1008) + *(_DWORD *)(a6 + 1000);
      if ( v11 > v14 )
        v14 = v11;
      if ( v12 < (v14 - v13) * (*(_DWORD *)(a6 + 1012) + *(_DWORD *)(a6 + 1004) - v16) )
        goto LABEL_32;
      v11 = v14;
      v10 = v13;
      v17 = *(_DWORD *)(a6 + 1012) + *(_DWORD *)(a6 + 1004);
    }
  }
  *(_DWORD *)(a6 + 996) = 0;
LABEL_32:
  if ( (*(_BYTE *)(a6 + 902) & 0x30) != 0 )
  {
    v16 *= 2;
    v17 *= 2;
  }
  v15 = *(_DWORD *)(a6 + 908);
  *(_DWORD *)(a6 + 884) = v10 + *(_DWORD *)(a6 + 904);
  *(_DWORD *)(a6 + 888) = v15 + v16;
  *(_DWORD *)(a6 + 892) = v11 - v10;
  *(_DWORD *)(a6 + 896) = v17 - v16;
  return 1;
}
// 189154: using guessed type int dword_189154;
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);
// 1C3C34: using guessed type int (*dword_1C3C34)(void);


//----- (0014A580) --------------------------------------------------------
int sub_14A580(int a1, void *a2, int a3)
{
  int result; // eax
  int v4; // eax
  uint8_t v5; // dl
  int v6; // eax
  _DWORD *v7; // ebp
  int v8; // eax
  unsigned int v9; // esi
  unsigned int v10; // edx

  if ( !a3 )
    return 0;
  v4 = 0x2000;
  v5 = 0;
  while ( (a1 & v4) == 0 )
  {
    ++v5;
    v4 *= 2;
    if ( v5 >= 7u )
    {
      v5 = -1;
      break;
    }
  }
  if ( v5 >= 7u )
    return 0;
  v6 = a3 + 4 * v5;
  v7 = (_DWORD *)(uintptr_t)*(_DWORD *)(v6 + 964);
  if ( !v7 )
    return 0;
  if ( (HIBYTE(*(_DWORD *)(v6 + 72)) & 0x80u) == 0 )
  {
    if ( *v7 != 4 && *v7 != 3 )
      qmemcpy(a2, v7 + 1, *v7 - 4);
    return *v7 - 4;
  }
  else
  {
    v8 = v7[1];
    if ( !v8 || v8 == -1 )
      return v7[1];
    if ( dword_189158 )
      goto LABEL_18;
    v9 = *(_DWORD *)(a3 + 1116) + 0x2000;
    v10 = *(_DWORD *)(a3 + 1180);
    *(_DWORD *)(a3 + 1116) = v9;
    if ( v9 > v10 )
      *(_DWORD *)(a3 + 1180) = v9;
    result = AllocAligned_13259F(0x2000);
    dword_189158 = result;
    if ( result )
    {
LABEL_18:
      sub_1676F0(v7 + 2, v7[1], dword_189158, (int)a2, (int)a2 + 0x1000000, (int)a2);
      return v7[1];
    }
  }
  return result;
}
// 189158: using guessed type int dword_189158;


//----- (0014A6BC) --------------------------------------------------------
void sub_14A6BC( int a1, unsigned int a2, int a3, int a4)
{
  int v4; // edi
  int v5; // ebx
  uint8_t *v6; // ebp
  uint8_t v7; // cl
  uint8_t v8; // ch
  int v9; // eax
  int v10; // eax
  int v11; // edx
  int v12; // eax
  int v13; // ebp
  int v14; // eax
  int v15; // eax
  int v16; // ebp
  unsigned int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // ebp
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // edx
  int v25; // eax
  int v26; // eax
  int v27; // edx
  _BYTE v28[256]; // [esp+0h] [ebp-130h] BYREF
  int v29; // [esp+100h] [ebp-30h]
  int v30; // [esp+104h] [ebp-2Ch]
  uint8_t *v31; // [esp+108h] [ebp-28h]
  unsigned int v32; // [esp+110h] [ebp-20h]
  unsigned int v33; // [esp+114h] [ebp-1Ch]
  unsigned int v34; // [esp+118h] [ebp-18h]
  char v35; // [esp+11Ch] [ebp-14h]
  uint8_t v36; // [esp+120h] [ebp-10h]

  if ( a4 )
  {
    if ( a2 > 0x100 )
      a2 = 256;
    if ( (a1 & 8) != 0 )
      v4 = 8;
    else
      v4 = ((a1 & 1) != 0) + 3;
    v32 = a1 & 0xE;
    v31 = (uint8_t *)(a4 + 108);
    v30 = 0;
    do
    {
      v5 = v30;
      v6 = v31 + 1;
      v33 = -1;
      v7 = *v31;
      v31 += 2;
      v8 = *v6;
      v36 = *v31;
      v34 = 0;
      ++v31;
      if ( a2 )
      {
        do
        {
          if ( v32 > 6 )
          {
LABEL_15:
            v29 = (int)*(uint8_t *)(a3 + v4 * v5 + 2) >> 2;
            v29 = (v7 - v29) * (v7 - v29);
            v26 = v8 - ((int)*(uint8_t *)(a3 + v4 * v5 + 4) >> 2);
            v11 = v26 * v26 + v29;
            v13 = v36;
            v12 = (int)*(uint8_t *)(a3 + v4 * v5 + 6) >> 2;
LABEL_16:
            v29 = v11;
            v21 = v13 - v12;
LABEL_17:
            v17 = v29 + v21 * v21;
          }
          else
          {
            switch ( v5 )
            {
              case 0:
                v9 = v7 - *(uint8_t *)(a3 + v4 * v5);
                v29 = v9 * v9;
                v10 = v8 - *(uint8_t *)(a3 + v4 * v5 + 1);
                v11 = v10 * v10 + v29;
                v12 = *(uint8_t *)(a3 + v4 * v5 + 2);
                v13 = v36;
                goto LABEL_16;
              case 1:
              case 3:
              case 5:
                goto LABEL_15;
              case 2:
                v14 = v7 - ((int)*(uint8_t *)(a3 + v4 * v5) >> 2);
                v29 = v14 * v14;
                v15 = v8 - ((int)*(uint8_t *)(a3 + v4 * v5 + 1) >> 2);
                v16 = (int)*(uint8_t *)(a3 + v4 * v5 + 2) >> 2;
                v29 += v15 * v15;
                v17 = v29 + (v36 - v16) * (v36 - v16);
                break;
              case 4:
                v18 = v7 - *(uint8_t *)(a3 + v4 * v5 + 2);
                v29 = v18 * v18;
                v19 = v8 - *(uint8_t *)(a3 + v4 * v5 + 1);
                v20 = *(uint8_t *)(a3 + v4 * v5);
                v29 += v19 * v19;
                v21 = v36 - v20;
                goto LABEL_17;
              case 6:
                v22 = v7 - ((int)*(uint8_t *)(a3 + v4 * v5 + 2) >> 2);
                v29 = v22 * v22;
                v23 = v8 - ((int)*(uint8_t *)(a3 + v4 * v5 + 1) >> 2);
                v24 = v23 * v23 + v29;
                v25 = v36 - ((int)*(uint8_t *)(a3 + v4 * v5) >> 2);
                v29 = v24;
                v17 = v24 + v25 * v25;
                break;
            }
          }
          if ( v17 < v33 )
          {
            v35 = v5;
            v33 = v17;
            if ( !v17 )
              break;
          }
          if ( ++v5 == 256 )
            v5 = 0;
          ++v34;
        }
        while ( v34 < a2 );
      }
      v27 = v30;
      v28[v30] = v35;
      v30 = v27 + 1;
    }
    while ( (unsigned int)(v27 + 1) < 0x100 );
    sub_168060(*(_DWORD *)(a4 + 924), v28);
  }
}


//----- (0014AA40) --------------------------------------------------------
void sub_14AA40(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  // PORT (wave 25r-4): rate diagnostic. The original runs decode:copy:blit
  // at 1:1:1 (dosbox DUMPREGS repeat=always on 0x38B320/0x36EA40/0x349814
  // gives 784/784/784 with 864 blits); if the port's ratios differ, the
  // cinematic is decoded but never reaches the screen.
  { static unsigned n = 0; if ((++n % 100) == 1) PortDebug_Checkpoint("rate.COPY_14AA40", (int)n); }

  int v7; // eax
  int v8; // ebp
  int v9; // ebp
  char v10; // dl
  _BYTE *v11; // edi
  int v12; // edi
  unsigned int v13; // ebx
  int v14; // eax
  unsigned int v15; // eax
  int v16; // eax
  unsigned int v17; // ecx
  char *v18; // edi
  int v19; // eax
  char v20; // bl
  _BYTE *v21; // eax
  _DWORD *v22; // eax
  int v23; // edx
  int v24; // ebx
  unsigned int *v25; // eax
  int *v26; // edx
  _DWORD *v27; // edi
  _DWORD *v28; // eax
  _DWORD *v29; // eax
  unsigned int *v30; // eax
  _DWORD *v31; // [esp+0h] [ebp-1Ch]
  int *v32; // [esp+4h] [ebp-18h]
  int v33; // [esp+8h] [ebp-14h]
  unsigned int v34; // [esp+Ch] [ebp-10h]

  if ( !a7 )
    return;
  if ( !a2 )
  {
    if ( *(_DWORD *)(a7 + 928) )
    {
      FreeAligned_132614(*(_DWORD *)(a7 + 928));
      v7 = *(_DWORD *)(a7 + 932);
      v8 = *(_DWORD *)(a7 + 1116);
      *(_DWORD *)(a7 + 928) = 0;
      *(_DWORD *)(a7 + 1116) = v8 - v7;
    }
    return;
  }
  v9 = a4;
  v10 = *(_BYTE *)(a7 + 902);
  v33 = 3;
  v34 = *(_DWORD *)(a7 + 8);
  if ( (v10 & 0x10) != 0 )
  {
    v34 >>= 1;
    v9 = 2 * a4;
  }
  else if ( (v10 & 0x20) != 0 )
  {
    v34 >>= 1;
    v33 = 7;
  }
  // PORT (wave 25g): +928 is a plain 32-bit stored buffer pointer (see the
  // `*(_DWORD*)(a7+928)` reads/writes a few lines up and down from here) -
  // same x64 pointer-width bug as the sub_14BC40/sub_14CD50/sub_14C740
  // family fixed earlier in this file: `*(_BYTE**)(...)` pulls in 8 bytes
  // on x64 instead of the stored 32-bit value, corrupting the pointer with
  // adjacent memory.
  v11 = (_BYTE *)(uintptr_t)*(_DWORD *)(a7 + 928);
  if ( v11 )
  {
    if ( *v11 == 1 )
    {
LABEL_16:
      *(_DWORD *)(a7 + 908) = a5;
      *(_DWORD *)(a7 + 904) = a6;
      v21 = (_BYTE *)(uintptr_t)*(_DWORD *)(a7 + 928);
      *v21 = 1;
      v22 = v21 + 4;
      *((_BYTE *)v22 - 3) = (*(_BYTE *)(a7 + 902) & 0x20) != 0;
      if ( a1 )
        v23 = a3 - a5 - 1;
      else
        v23 = a5;
      v24 = v9 * v33;
      *v22 = v23 * a4 + a6 + a2;
      v25 = v22 + 1;
      *v25++ = *(_DWORD *)(a7 + 4) >> 2;
      *v25 = v34 >> 2;
      v26 = (int *)(v25 + 2);
      v27 = v25 + 4;
      v32 = (int *)(v25 + 3);
      v31 = v25 + 5;
      v28 = v25 + 1;
      if ( a1 )
      {
        *v28 = -(v24 + 4);
        *v26 = -v24;
        *v32 = -v9;
        *v27 = v9 - *(_DWORD *)(a7 + 4) - v9 * (v33 + 2);
        v29 = v31;
      }
      else
      {
        *v28 = v24 - 4;
        *v26 = v24;
        *v32 = v9;
        v29 = v31;
        *v27 = v9 - *(_DWORD *)(a7 + 4) + v24;
      }
      v30 = v29 + 2;
      *(v30 - 1) = *(_DWORD *)(a7 + 4);
      *v30 = v34;
      return;
    }
    FreeAligned_132614(*(_DWORD *)(a7 + 928));
    *(_DWORD *)(a7 + 1116) -= *(_DWORD *)(a7 + 932);
  }
  v12 = sub_167F20(*(_DWORD *)(a7 + 4), v34) + 32;
  v13 = *(_DWORD *)(a7 + 1180);
  v14 = *(_DWORD *)(a7 + 1116);
  *(_DWORD *)(a7 + 932) = v12;
  v15 = v12 + v14;
  *(_DWORD *)(a7 + 1116) = v15;
  if ( v15 > v13 )
    *(_DWORD *)(a7 + 1180) = v15;
  v16 = AllocAligned_13259F(v12);
  *(_DWORD *)(a7 + 928) = v16;
  if ( v16 )
  {
    v17 = v12;
    v18 = (char *)v16;
    LOWORD(v16) = 0;
    v19 = v16 << 16;
    LOWORD(v19) = 0;
    v20 = v17;
    v17 >>= 2;
    memset32(v18, v19, v17);
    memset(&v18[4 * v17], 0, v20 & 3);
    goto LABEL_16;
  }
}


//----- (0014AC60) --------------------------------------------------------
void sub_14AC60(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v6; // ebp
  int v7; // esi
  unsigned int v8; // ebp
  char v9; // cl
  int v10; // ecx
  int v11; // eax
  unsigned int v12; // ecx
  int v13; // eax
  _BYTE *v14; // eax
  int16_t *v15; // eax
  int16_t v16; // dx
  int16_t *v17; // edx
  _WORD *v18; // eax
  _WORD *v19; // ebp
  _WORD *v20; // ebp
  _WORD *v21; // eax
  _WORD *v22; // eax
  _WORD *v23; // ebp
  _WORD *v24; // eax
  unsigned int i; // edx
  int16_t v26; // dx
  _WORD *v27; // ebp
  _WORD *v28; // ebp
  int16_t v29; // ax
  unsigned int v30; // eax
  _WORD *v31; // ebp
  _WORD *v32; // ebp
  char *v33; // [esp+0h] [ebp-40h]
  unsigned int v34; // [esp+4h] [ebp-3Ch]
  unsigned int v35; // [esp+8h] [ebp-38h]
  int v36; // [esp+Ch] [ebp-34h]
  int v37; // [esp+Ch] [ebp-34h]
  int v38; // [esp+18h] [ebp-28h]
  int v39; // [esp+1Ch] [ebp-24h]
  int16_t v40; // [esp+20h] [ebp-20h]
  int v41; // [esp+24h] [ebp-1Ch]
  int16_t v42; // [esp+28h] [ebp-18h]
  unsigned int v43; // [esp+2Ch] [ebp-14h]
  char *v44; // [esp+30h] [ebp-10h]

  v33 = 0;
  if ( a6 )
  {
    if ( a3 == 320 )
    {
      a1 = 0;
      a2 = 655360;
    }
    v6 = *(_DWORD *)(a6 + 928);
    if ( v6 )
    {
      if ( *(_BYTE *)v6 == 1 )
      {
        v38 = *(_DWORD *)(v6 + 24);
        v33 = *(char **)(v6 + 4);
      }
      FreeAligned_132614(*(_DWORD *)(a6 + 928));
      *(_DWORD *)(a6 + 1116) -= *(_DWORD *)(a6 + 932);
    }
    v7 = a3;
    v41 = a3;
    v43 = 4;
    v36 = 0;
    v8 = *(_DWORD *)(a6 + 8);
    v40 = 3;
    v9 = *(_BYTE *)(a6 + 902);
    if ( (v9 & 0x10) != 0 )
    {
      v41 = 2 * a3;
      v7 = 2 * a3;
      v8 >>= 1;
    }
    else if ( (v9 & 0x20) != 0 )
    {
      v36 = a3;
      v7 = 2 * a3;
      v8 >>= 1;
      v43 = 8;
      v40 = 7;
    }
    v10 = *(_DWORD *)(a6 + 4) + 3 * v7 + v36;
    v11 = ((v8 * v7 + a3 * a4) >> 16) * v43 * *(_DWORD *)(a6 + 4) + 1024;
    *(_DWORD *)(a6 + 932) = v11;
    v37 = v10;
    v12 = v11 + *(_DWORD *)(a6 + 1116);
    *(_DWORD *)(a6 + 1116) = v12;
    if ( v12 > *(_DWORD *)(a6 + 1180) )
      *(_DWORD *)(a6 + 1180) = v12;
    v13 = AllocAligned_13259F(v11);
    *(_DWORD *)(a6 + 928) = v13;
    if ( v13 )
    {
      LOBYTE(a5) = a5 & 0xFC;
      *(_DWORD *)(a6 + 908) = a4;
      *(_DWORD *)(a6 + 904) = a5;
      v44 = (char *)(*(_DWORD *)(a6 + 928) + 1024);
      v14 = (_BYTE *)(intptr_t)*(uint32_t *)(a6 + 928);
      *v14 = 0;
      v14[1] = (*(_BYTE *)(a6 + 902) & 0x20) != 0;
      v35 = a4 * a3 + a5;
      v14 += 8;
      v34 = HIWORD(v35);
      *((_DWORD *)v14 - 1) = a1;
      v15 = (int16_t *)(v14 + 2);
      *(v15 - 1) = v41 - *(_WORD *)(a6 + 4);
      if ( a1 )
      {
        v17 = (int16_t *)(a2 + 2 * v34++);
        v16 = *v17;
      }
      else
      {
        v16 = -2;
      }
      *v15 = v16;
      v18 = sub_14B1C0(v15 + 1, v41, *(_DWORD *)(a6 + 4), v40, v43);
      if ( a1 )
      {
        HIWORD(v35) = 0;
        *(_DWORD *)v18 = (uint16_t)v35 + 655360;
        v42 = 0;
        v39 = v8 * *(_DWORD *)(a6 + 4);
        v19 = v18 + 2;
        while ( v39 )
        {
          if ( v35 <= (unsigned int)sub_10000 )
          {
            if ( v35 + v37 <= (unsigned int)sub_10000 )
            {
              if ( v33 )
                v33 += 4 * v38;
              ++v42;
              v35 += 4 * v7;
            }
            else
            {
              v23 = v19 + 1;
              *(v23 - 1) = v42;
              *v23 = -2;
              v42 = 0;
              v24 = sub_14B1C0(v23 + 1, *(_DWORD *)(a6 + 4), *(_DWORD *)(a6 + 4), v40, v43);
              *(_DWORD *)v24 = v44;
              v24[2] = 1;
              v24[3] = -3;
              *((_DWORD *)v24 + 2) = v44;
              if ( v33 )
              {
                for ( i = 0; i < v43; ++i )
                {
                  qmemcpy(v44, v33, *(_DWORD *)(a6 + 4));
                  v44 += *(_DWORD *)(a6 + 4);
                  v33 += v38;
                }
              }
              else
              {
                v44 += v43 * *(_DWORD *)(a6 + 4);
              }
              v26 = 0;
              *((_DWORD *)v24 + 3) = v35 + 655360;
              while ( v41 + v35 <= (unsigned int)sub_10000 )
              {
                ++v26;
                v35 += v41;
              }
              v27 = v24 + 9;
              v24[8] = v26;
              if ( v35 <= (unsigned int)sub_10000 )
              {
                v30 = (unsigned int)sub_10000 - v35;
                if ( (unsigned int)sub_10000 - v35 > *(_DWORD *)(a6 + 4) )
                  v30 = *(_DWORD *)(a6 + 4);
                *v27 = v30 >> 2;
                v27[1] = *(_WORD *)(a2 + 2 * v34);
                v31 = v27 + 2;
                *v31 = (*(_DWORD *)(a6 + 4) - v30) >> 2;
                v28 = v31 + 2;
                v29 = v43 - v26 - 1;
                ++v34;
              }
              else
              {
                *v27 = 0;
                v24[10] = *(_WORD *)(a2 + 2 * v34);
                v24[11] = 0;
                v28 = v24 + 13;
                v29 = v43 - v26;
                ++v34;
              }
              *(v28 - 1) = v29;
              v35 = (uint16_t)(v35 + v41 * (v43 - v26));
              v19 = sub_14B1C0(v28, v41, *(_DWORD *)(a6 + 4), v40, v43);
            }
            v39 -= 4 * *(_DWORD *)(a6 + 4);
          }
          else
          {
            v20 = v19 + 1;
            *(v20 - 1) = v42;
            v42 = 0;
            v21 = (_WORD *)(a2 + 2 * v34++);
            *v20 = *v21;
            v22 = sub_14B1C0(v20 + 1, v41, *(_DWORD *)(a6 + 4), v40, v43);
            HIWORD(v35) = 0;
            v19 = v22 + 2;
            *(_DWORD *)v22 = (uint16_t)v35 + 655360;
          }
        }
        v32 = v19 + 1;
        *(v32 - 1) = v42;
        *v32 = -1;
      }
      else
      {
        *(_DWORD *)v18 = v35 + a2;
        v18[2] = v8 >> 2;
        v18[3] = -1;
      }
    }
  }
}
// 14AFDC: conditional instruction was optimized away because %var_14.4 is in (==4|==8)
// 14B01A: v38 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 10000: using guessed type void sub_10000();


//----- (0014B1C0) --------------------------------------------------------
_WORD *sub_14B1C0(_WORD *a1, int a2, unsigned int a3, int a4, int a5)
{
  int16_t v5; // cx
  _WORD *result; // eax

  v5 = a2 * a4;
  *a1 = a2;
  a1[1] = a3 >> 2;
  a1[2] = v5 - 4;
  a1[3] = v5;
  result = a1 + 5;
  *(result - 1) = a5 * a2 - a3;
  return result;
}


//----- (0014B200) --------------------------------------------------------
void sub_14B200(int a1)
{
  unsigned int v1; // ecx
  int v2; // edx
  int v3; // ebx
  unsigned int v4; // edi
  int v5 = 0; // eax

  if ( a1 )
  {
    if ( dword_189154 )
      ((void (*)(void))dword_1C3C34)();
    sub_14B3B0((_DWORD *)a1);
    v1 = *(_DWORD *)(a1 + 880) + 1;
    v2 = *(_DWORD *)(*(_DWORD *)(a1 + 952) + 4 * *(_DWORD *)(a1 + 880));
    v3 = *(_DWORD *)(a1 + 944);
    *(_DWORD *)(a1 + 880) = v1;
    v4 = *(_DWORD *)(a1 + 12);
    *(_DWORD *)(a1 + 944) = v2 + v3;
    if ( v1 < v4 && (*(_BYTE *)(a1 + 901) & 2) == 0 )
    {
      *(_DWORD *)(a1 + 944) = *(_DWORD *)(a1 + 940);
      sub_14CD50(a1, (char *)(uintptr_t)*(_DWORD *)(a1 + 940), *(_DWORD *)(*(_DWORD *)(a1 + 952) + 4 * *(_DWORD *)(a1 + 880)));
    }
    LOBYTE(v5) = sub_14C740(a1);
    if ( dword_189154 )
      dword_1C3C34(v5);
  }
}
// 189154: using guessed type int dword_189154;
// 1C3C34: using guessed type int (*dword_1C3C34)(_DWORD);


//----- (0014B2B0) --------------------------------------------------------
int sub_14B2B0(_DWORD *a1, _DWORD *a2)
{
  int v2; // eax
  int v3; // ebx
  int v4; // eax
  int result; // eax

  v2 = sub_14B3B0(a2);
  *a1 = dword_18A5AC(v2) - a2[283];
  a1[1] = a2[256];
  a1[2] = a2[284];
  a1[3] = a2[286];
  a1[4] = a2[287];
  a1[5] = a2[288];
  a1[6] = a2[275] - a2[285];
  a1[8] = a2[277];
  a1[7] = a2[289];
  v3 = a2[275] + a2[277];
  if ( v3 )
    v4 = 1000 * (uint64_t)(unsigned int)(a2[276] + a2[274]) / (unsigned int)v3;
  else
    v4 = 0;
  a1[9] = v4;
  a1[10] = a2[290];
  a1[12] = a2[292] + 1;
  a1[11] = a2[291];
  a1[13] = a2[293] + 1;
  a1[14] = a2[294];
  a1[17] = a2[295];
  a1[18] = a2[272];
  a1[19] = a2[278];
  a1[15] = a2[297];
  result = a2[298] + 1;
  a1[16] = result;
  return result;
}
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);


//----- (0014B3B0) --------------------------------------------------------
int sub_14B3B0(_DWORD *a1)
{
  int v2; // edx
  int result; // eax
  unsigned int v4; // ecx
  unsigned int v5; // edx
  int v6; // ebx
  int v7; // edx
  int v8; // ebp

  v2 = a1[280];
  result = -1;
  if ( v2 )
  {
    result = dword_18A5AC(-1);
    v4 = a1[290];
    v5 = result - a1[280];
    a1[280] = 0;
    if ( v5 <= v4 )
    {
      if ( v5 > a1[291] && a1[292] != a1[220] )
      {
        a1[291] = v5;
        a1[293] = a1[220];
      }
    }
    else
    {
      if ( a1[292] != a1[220] )
      {
        a1[291] = a1[290];
        a1[293] = a1[292];
        a1[292] = a1[220];
      }
      a1[290] = v5;
    }
  }
  if ( a1[282] )
  {
    if ( result == -1 )
      result = dword_18A5AC(-1);
    v6 = a1[288];
    v7 = result - a1[282];
    a1[282] = 0;
    a1[288] = v7 + v6;
  }
  if ( a1[281] )
  {
    if ( result == -1 )
      result = dword_18A5AC(-1);
    v8 = a1[289];
    result -= a1[281];
    a1[281] = 0;
    a1[289] = result + v8;
  }
  return result;
}
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);


//----- (0014B4D0) --------------------------------------------------------
int sub_14B4D0(int a1, int a2, int a3, int a4, int a5)
{
  int v6; // eax
  int v7; // edx
  void *v8; // eax
  unsigned int *v9; // [esp-Ch] [ebp-18h]
  int v10; // [esp-8h] [ebp-14h]
  int v11; // [esp-4h] [ebp-10h]
  uint8_t v12; // [esp+0h] [ebp-Ch]

  if ( !a5 )
    return 0;
  v6 = dword_18A5AC(a1);
  *(_DWORD *)(a5 + 1124) = v6;
  v7 = *(_DWORD *)(a5 + 1132);
  *(_DWORD *)(a5 + 1120) = v6;
  if ( !v7 )
    *(_DWORD *)(a5 + 1132) = v6;
  if ( *(_DWORD *)(a5 + 104) )
    *(_DWORD *)(a5 + 948) = *(_DWORD *)(a5 + 880);
  ++*(_DWORD *)(a5 + 1144);
  v8 = sub_14B620((_DWORD *)a5);
  if ( (*(_BYTE *)(a5 + 901) & 4) == 0 && *(_DWORD *)(a5 + 1024) )
    LOBYTE(v8) = sub_14B5B0((_DWORD *)a5);
  else
    LOBYTE(v8) = 0;
  v12 = (uint8_t)v8;
  if ( *(_DWORD *)(a5 + 928) )
  {
    if ( (_BYTE)v8 )
    {
      ++*(_DWORD *)(a5 + 1148);
    }
    else
    {
      v11 = *(_DWORD *)(a5 + 928);
      v10 = *(_DWORD *)(a5 + 924);
      v9 = (unsigned int *)(uintptr_t)*(_DWORD *)(a5 + 992);
      *(_DWORD *)(a5 + 996) = 1;
      // PORT (wave 25r-2): frame-advance diagnostics. Verified against the
      // asm (loc_14B562): the three args go on the STACK (push eax/edx/ebx,
      // `add esp,0Ch`), cdecl right-to-left, so this call site's argument
      // order is correct. At sub_167320's entry the original's leftover
      // registers therefore read eax=a3 (*(a5+928), constant buffer base),
      // edx=a2 (*(a5+924), constant) and ebx=a1 (*(a5+992)) - and it is a1
      // that takes 38 distinct values across the 39 captured calls, i.e. a1
      // is the per-frame compressed-data pointer. If a1 stays constant here
      // the same frame is decoded forever (the wave 25r-2 symptom).
      PortDebug_Checkpoint("14B4D0.frame_no", *(_DWORD *)(a5 + 1144));
      PortDebug_CheckpointPtr("14B4D0.a1_framedata", (void *)v9);
      v8 = sub_167320(v9, v10, v11);
    }
  }
  if ( dword_189154 )
    dword_1C3C34(v8);
  return v12;
}
// 189154: using guessed type int dword_189154;
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);
// 1C3C34: using guessed type int (*dword_1C3C34)(_DWORD);


//----- (0014B5B0) --------------------------------------------------------
char sub_14B5B0(_DWORD *a1)
{
  int v2; // edx
  char result; // al

  // PORT (vlna 26): tady se rozhoduje "dekoduj dalsi snimek" vs "cekej na
  // audio". Kdyz to porad vraci 1, video stoji (cerna obrazovka).
  {
    static unsigned n = 0;
    if ( ++n <= 10 && a1[264] != -1 )
    {
      PortDebug_Checkpoint("14B5B0.n", (int)n);
      PortDebug_Checkpoint("14B5B0.ready_265", a1[265]);
      PortDebug_Checkpoint("14B5B0.gate_256", a1[256]);
      PortDebug_Checkpoint("14B5B0.starved_68", *(_DWORD *)(uintptr_t)(a1[a1[264] + 257] + 68));
      PortDebug_Checkpoint("14B5B0.played", (int)dword_1C3C38(a1[a1[264] + 257]));
      PortDebug_Checkpoint("14B5B0.threshold", (int)(*(_DWORD *)(uintptr_t)(a1[a1[264] + 257] + 36) >> 7));
    }
  }
  v2 = a1[264];
  if ( v2 == -1 || a1[266] )
    return 0;
  if ( !a1[265] )
    return 1;
  if ( *(_DWORD *)(a1[v2 + 257] + 68)
    || (unsigned int)dword_1C3C38(a1[v2 + 257]) < *(_DWORD *)(a1[a1[264] + 257] + 36) >> 7 )
  {
    return 0;
  }
  result = 1;
  a1[265] = 0;
  return result;
}
// 1C3C38: using guessed type int (*dword_1C3C38)(_DWORD);


//----- (0014B620) --------------------------------------------------------
_DWORD *sub_14B620(_DWORD *result)
{
  int v1; // ebp
  int v2; // eax
  uint8_t v3; // dl
  int v4; // eax
  char *v5; // eax
  _DWORD *v6; // esi
  int v7; // eax
  bool v8; // edx
  int v9; // eax
  int *v10; // ebp
  unsigned int v11; // ecx
  char *v12; // edi
  unsigned int v13; // ebx
  char *v14; // edx
  int v15; // eax
  unsigned int v16; // ecx
  char *v17; // esi
  int v18; // edi
  int v19; // edx
  unsigned int v20; // edx
  unsigned int v21; // ebx
  int v22; // eax
  uint8_t i; // dl
  char *v24; // eax
  int v25; // eax
  unsigned int v26; // ebx
  int v27; // [esp+0h] [ebp-2Ch]
  _DWORD *v28; // [esp+4h] [ebp-28h]
  _DWORD *v29; // [esp+8h] [ebp-24h]
  int v30; // [esp+Ch] [ebp-20h]
  uint8_t v31; // [esp+10h] [ebp-1Ch]

  // PORT (vlna 26): brana audio cesty videa. `result[264]` je index audio
  // stopy (-1 = zadna), `result[266]` ji umi docasne vypnout. Kdyz projde,
  // dole se do ring bufferu bud kopiruje syrove PCM (qmemcpy vetev), nebo
  // dekomprimuje pres `sub_1676F0` - a to je zvuk intra.
  {
    static unsigned n = 0;
    ++n;
    if ( n <= 8 || (n % 200) == 0 )
    {
      PortDebug_Checkpoint("14B620.n", (int)n);
      PortDebug_Checkpoint("14B620.audioTrack_264", result[264]);
      PortDebug_Checkpoint("14B620.mute_266", result[266]);
      PortDebug_Checkpoint("14B620.flags_225", result[225]);
    }
  }
  v29 = result;
  if ( result[264] != -1 && !result[266] )
  {
    if ( result[256] )
      result[265] = 1;
    v28 = (_DWORD *)result[result[264] + 257];
    v1 = v28[9];
    v2 = v28[7];
    v28[8] += v2;
    v28[9] = v2 + v1;
    v3 = 0;
    v27 = v29[225];
    v4 = 0x2000;
    do
    {
      if ( (v27 & v4) != 0 )
      {
        v27 &= ~v4;
        goto LABEL_10;
      }
      ++v3;
      v4 *= 2;
    }
    while ( v3 < 7u );
    v3 = -1;
LABEL_10:
    v5 = (char *)&v29[v3];
    v6 = (_DWORD *)*((_DWORD *)v5 + 241);
    v31 = v3;
    if ( v6 )
    {
      if ( v5[75] >= 0 )
        v7 = *v6 - 4;
      else
        v7 = v6[1];
    }
    else
    {
      v7 = 0;
    }
    // PORT (vlna 26): `v6` = ukazatel na audio chunk snimku, `v7` jeho delka.
    // Audio blok nize se provede jen kdyz `v7 != 0`. Merime, proc se to deje
    // jen jednou, kdyz chunky maji byt u kazdeho snimku.
    {
      static unsigned n = 0;
      ++n;
      if ( n <= 8 || (n % 100) == 0 )
      {
        PortDebug_Checkpoint("14B620.chunk.n", (int)n);
        PortDebug_CheckpointPtr("14B620.chunk.ptr_v6", (void *)v6);
        PortDebug_Checkpoint("14B620.chunk.len_v7", v7);
        PortDebug_Checkpoint("14B620.chunk.flagByte75", (int)(signed char)v5[75]);
      }
    }
    v30 = v7;
    v8 = v7 == 0;
    v9 = v29[v31 + 257];
    *(_DWORD *)(v9 + 68) = v8;
    if ( !v8 )
    {
      if ( dword_189154 )
        dword_1C3C34(v9);
      while ( 1 )
      {
        v10 = (int *)v29[v31 + 257];
        v11 = v10[6];
        if ( v30 + v10[4] > v11 )
        {
          v30 = v11 - v10[4];
          ++v10[11];
        }
        // PORT (vlna 26): tady se do audio ring bufferu bud KOPIRUJE syrove
        // PCM (tato vetev, `v29[v31+18] >= 0`), nebo se dekomprimuje pres
        // `sub_1676F0`. Intro pouziva tuhle - proto se sub_1676F0 nevolal.
        {
          static unsigned n = 0;
          ++n;
          // Prubezne, at je videt, jestli se audio dodava porad, nebo prestane.
          if ( n <= 6 || (n % 25) == 0 )
          {
            PortDebug_Checkpoint("14B620.feed.n", (int)n);
            PortDebug_Checkpoint("14B620.feed.bytes", v30);
            // Original ma tady 0xD0002B11: dolni slovo = 11025 Hz, horni
            // bajt = priznaky (nejvyssi bit = KOMPRIMOVANO). Zaporna hodnota
            // tedy vybira dekompresi pres sub_1676F0.
            PortDebug_Checkpoint("14B620.feed.trackFlags_raw", v29[v31 + 18]);
            PortDebug_Checkpoint("14B620.feed.compressed", (int)v29[v31 + 18] < 0);
            PortDebug_CheckpointPtr("14B620.feed.ringBase", (void *)(uintptr_t)v10[0]);
            PortDebug_CheckpointPtr("14B620.feed.writePtr", (void *)(uintptr_t)v10[3]);
          }
        }
        // PORT (vlna 26): tenhle test MUSI byt ZNAMENKOVY. Asm dela
        // `test byte ptr [eax+4Bh], 80h`, tedy bit 7 bajtu na +75 = horni
        // bajt dwordu na +72 => "dword je zaporny" => audio je KOMPRIMOVANE.
        // `v29` je ale `_DWORD *` (unsigned), takze `>= 0` platilo vzdy a
        // port bral syrovou vetev, i kdyz jsou data komprimovana. Overeno
        // dumpem: original i port maji na +72 shodne 0xD0002B11 (dolni slovo
        // 0x2B11 = 11025 Hz, horni bajt 0xD0 = priznaky vcetne komprese).
        if ( (int)v29[v31 + 18] >= 0 )
        {
          v12 = (char *)v10[3];
          v13 = v10[1];
          v14 = (char *)(v6 + 1);
          if ( (unsigned int)&v12[v30] <= v13 )
          {
            v16 = v30;
            v17 = (char *)(v6 + 1);
          }
          else
          {
            qmemcpy(v12, v14, v13 - (_DWORD)v12);
            v15 = v10[1] - v10[3];
            v16 = v30 - v15;
            v12 = (char *)*v10;
            v17 = &v14[4 * v15];
          }
          qmemcpy(v12, v17, v16);
        }
        else
        {
          sub_1676F0(v6 + 2, v30, dword_189158, *v10, v10[1], v10[3]);
        }
        v18 = v10[4];
        v10[10] += v30;
        v19 = v10[3];
        v10[4] = v30 + v18;
        v20 = v30 + v19;
        v21 = v10[1];
        v10[3] = v20;
        if ( v20 >= v21 )
          v10[3] = v20 - v21 + *v10;
        // PORT (vlna 26): posleme do SDL prave zapsany usek RING BUFFERU -
        // funguje to pro obe vetve (syrovou i po dekompresi `sub_1676F0`) a
        // uz je to hotove PCM. `v19` je stary zapisovy ukazatel, delka `v30`,
        // `v21` je konec kruhu a `*v10` jeho zacatek - kdyz se to zalomi,
        // posilame to nadvakrat.
        if ( v30 > 0 )
        {
          unsigned int firstPart = ( (unsigned int)(v19 + v30) > (unsigned int)v21 )
                                     ? (unsigned int)(v21 - v19)
                                     : (unsigned int)v30;
          PortSound_FeedStream((const void *)(uintptr_t)v19, (int)firstPart);
          if ( (unsigned int)v30 > firstPart )
            PortSound_FeedStream((const void *)(uintptr_t)*v10, (int)((unsigned int)v30 - firstPart));
        }
        v22 = 0x2000;
        for ( i = 0; i < 7u; ++i )
        {
          if ( (v27 & v22) != 0 )
          {
            v27 &= ~v22;
            goto LABEL_33;
          }
          v22 *= 2;
        }
        i = -1;
LABEL_33:
        v31 = i;
        if ( i == 0xFF )
          break;
        v24 = (char *)&v29[i];
        v6 = (_DWORD *)*((_DWORD *)v24 + 241);
        if ( v6 )
        {
          if ( v24[75] >= 0 )
            v25 = *v6 - 4;
          else
            v25 = v6[1];
        }
        else
        {
          v25 = 0;
        }
        v30 = v25;
      }
    }
    v26 = v28[10];
    result = (_DWORD *)(v28[8] >> 7);
    if ( (unsigned int)result > v26 )
    {
      result = (_DWORD *)(v26 << 7);
      v28[8] = v26 << 7;
    }
  }
  return result;
}
// 189154: using guessed type int dword_189154;
// 189158: using guessed type int dword_189158;
// 1C3C34: using guessed type int (*dword_1C3C34)(_DWORD);


//----- (0014B8B0) --------------------------------------------------------
void sub_14B8B0(int a1)
{
  int v1; // esi
  int v2; // ecx
  int v3; // eax
  int v4; // esi
  int v5; // eax

  if ( a1 )
  {
    if ( *(_DWORD *)(a1 + 1056) != -1 )
    {
      v1 = a1;
      do
      {
        if ( *(_DWORD *)(v1 + 1028) )
        {
          dword_1C3C3C(*(_DWORD *)(v1 + 1028));
          FreeAligned_132614(*(_DWORD *)(uintptr_t)*(_DWORD *)(v1 + 1028));
          FreeAligned_132614(*(_DWORD *)(v1 + 1028));
          v2 = dword_189154 - 1;
          *(_DWORD *)(v1 + 1028) = 0;
          dword_189154 = v2;
        }
        v1 += 4;
      }
      while ( v1 != a1 + 28 );
      *(_DWORD *)(a1 + 1056) = -1;
    }
    if ( !dword_189154 && dword_189158 )
    {
      FreeAligned_132614(dword_189158);
      dword_189158 = 0;
    }
    if ( *(_DWORD *)(a1 + 916) != -1 && (*(_BYTE *)(a1 + 901) & 0x10) == 0 )
      sub_15C971();
    if ( *(_DWORD *)(a1 + 928) )
      FreeAligned_132614(*(_DWORD *)(a1 + 928));
    if ( *(_DWORD *)(a1 + 924) )
      FreeAligned_132614(*(_DWORD *)(a1 + 924));
    if ( *(_DWORD *)(a1 + 956) )
      FreeAligned_132614(*(_DWORD *)(a1 + 956));
    if ( *(_DWORD *)(a1 + 940) )
      FreeAligned_132614(*(_DWORD *)(a1 + 940));
    v3 = *(_DWORD *)(a1 + 1068);
    if ( v3 )
      v3 = FreeAligned_132614(*(_DWORD *)(a1 + 1068));
    LOWORD(v3) = 0;
    v4 = *(_DWORD *)(a1 + 900) & 0x2000000;
    v5 = v3 << 16;
    LOWORD(v5) = 0;
    memset32((void *)a1, v5, 0x12Bu);
    if ( !v4 )
      v5 = FreeAligned_132614(a1);
    dword_1C9830(v5);
  }
}
// 1C3C3C: invalid function type '?' has been ignored
// 189154: using guessed type int dword_189154;
// 189158: using guessed type int dword_189158;
// 1C3C3C: using guessed type int (*dword_1C3C3C)(_DWORD);
// 1C9830: using guessed type int (*dword_1C9830)(_DWORD);


//----- (0014BA00) --------------------------------------------------------
int sub_14BA00(int a1, unsigned int a2)
{
  void **v3; // esi
  int v4; // eax
  unsigned int v5; // ebp
  char *v6; // edx
  unsigned int v7; // ecx
  unsigned int v8; // ebp
  unsigned int v9; // edi
  unsigned int v10; // ebp
  char v11; // al
  char *v12; // edi
  unsigned int v13; // ebx
  char *v14; // eax
  unsigned int v15; // ecx
  int16_t v16; // bx
  int v17; // eax
  int v18; // eax
  int v19; // edi
  unsigned int v20; // ecx
  char *v21; // edi
  int16_t v22; // bx
  int16_t v23; // bx
  int v24; // eax
  unsigned int v25; // ecx
  unsigned int v26; // edi
  int *v27; // esi
  int v28; // eax
  int v29; // ecx
  int v30; // eax
  char v31; // [esp+8h] [ebp-14h]
  unsigned int v32; // [esp+Ch] [ebp-10h]

  if ( !a2 )
    return 0;
  if ( !a1 )
  {
    if ( !*(_DWORD *)(a2 + 1064) )
    {
      v26 = a2;
      *(_DWORD *)(a2 + 1064) = 1;
      do
      {
        if ( *(_DWORD *)(v26 + 1028) )
        {
          if ( dword_189168 )
            dword_189168(*(_DWORD *)(v26 + 1028));
          v27 = *(int **)(v26 + 1028);
          v28 = *v27;
          v27[3] = *v27;
          v27[2] = v28;
          v29 = v27[4];
          v30 = v27[10];
          v27[4] = 0;
          v27[10] = v30 - v29;
        }
        v26 += 4;
      }
      while ( v26 != a2 + 28 );
    }
    return 1;
  }
  if ( !*(_DWORD *)(a2 + 1064) )
    return 1;
  v32 = a2;
  *(_DWORD *)(a2 + 1064) = 0;
  do
  {
    if ( *(_DWORD *)(v32 + 1028) )
    {
      v3 = *(void ***)(v32 + 1028);
      if ( dword_18916C && !(uint8_t)dword_18916C(*(_DWORD *)(v32 + 1028)) )
        return 0;
      v4 = dword_1C3C38(v3);
      v5 = (unsigned int)v3[10] - v4;
      v3[9] = (void *)((_BYTE *)v3[9] - (_BYTE *)v3[8]);
      v4 <<= 7;
      v6 = (char *)v3[9];
      v3[8] = (void *)v4;
      v3[9] = &v6[v4];
      if ( *(_DWORD *)(a2 + 880) )
      {
        v7 = (unsigned int)v3[12];
        if ( v5 < v7 )
        {
          v8 = v7 - v5;
          v9 = (unsigned int)v3[6];
          if ( (unsigned int)v3[4] + v8 > v9 )
            v8 = v9 - (_DWORD)v3[4];
          v10 = v8 & 0xFFFFFFFC;
          if ( v3[18] )
            v11 = 0;
          else
            v11 = 0x80;
          v31 = v11;
          v12 = (char *)v3[3];
          v13 = (unsigned int)v3[1];
          v14 = &v12[v10];
          LOBYTE(v14) = v31;
          if ( (unsigned int)&v12[v10] < v13 )
          {
            BYTE1(v14) = v31;
            v23 = (int16_t)v14;
            v24 = (_DWORD)v14 << 16;
            LOWORD(v24) = v23;
            memset32(v12, v24, v10 >> 2);
            memset(&v12[4 * (v10 >> 2)], v23, v10 & 3);
            v3[3] = (char *)v3[3] + v10;
          }
          else
          {
            v15 = v13 - (_DWORD)v12;
            BYTE1(v14) = v31;
            v16 = (int16_t)v14;
            v17 = (_DWORD)v14 << 16;
            LOWORD(v17) = v16;
            LOBYTE(v16) = v15;
            v15 >>= 2;
            memset32(v12, v17, v15);
            memset(&v12[4 * v15], v17, v16 & 3);
            v18 = (int)v3[3];
            v19 = (int)v3[1] - v18;
            LOBYTE(v18) = v31;
            v20 = v10 - v19;
            v21 = (char *)*v3;
            BYTE1(v18) = v31;
            v22 = v18;
            v18 <<= 16;
            LOWORD(v18) = v22;
            LOBYTE(v22) = v20;
            v20 >>= 2;
            memset32(*v3, v18, v20);
            memset(&v21[4 * v20], v18, v22 & 3);
            v3[3] = (char *)*v3 + v10 - ((_BYTE *)v3[3] - (_BYTE *)v3[1]);
          }
          v25 = (unsigned int)v3[10] + v10;
          v3[4] = (char *)v3[4] + v10;
          v3[10] = (void *)v25;
        }
      }
    }
    v32 += 4;
  }
  while ( v32 < a2 + 28 );
  return 1;
}
// 189168: using guessed type int (*dword_189168)(_DWORD);
// 18916C: using guessed type int (*dword_18916C)(_DWORD);
// 1C3C38: using guessed type int (*dword_1C3C38)(_DWORD);


//----- (0014BC30) --------------------------------------------------------
int sub_14BC30(int a1)
{
  int result; // eax

  result = a1;
  dword_18915C = a1;
  return result;
}
// 18915C: using guessed type int dword_18915C;


//----- (0014BC40) --------------------------------------------------------
_DWORD *sub_14BC40(unsigned int a1, int a2, _DWORD *a3)
{
  _DWORD *v3; // esi
  unsigned int v4; // ebp
  int v6 = 0; // eax
  _DWORD *v7; // eax
  unsigned int v8; // eax
  int v9; // eax
  unsigned int v10; // eax
  int v11; // eax
  int v12; // edx
  int v13; // eax
  unsigned int v14; // eax
  unsigned int v15; // ecx
  unsigned int v16; // ebx
  int v17; // edx
  char *v18; // edx
  int v19; // eax
  unsigned int v20; // edi
  unsigned int v21; // ecx
  int v22; // eax
  unsigned int v23; // edx
  unsigned int v24; // ecx
  unsigned int v25; // edi
  int v26; // eax
  int v27; // edi
  int v28; // ebx
  int v29; // ecx
  int v30; // edx
  int v31; // eax
  unsigned int v32; // ecx
  unsigned int *v33; // eax
  unsigned int v34; // ebx
  int v35; // edx
  unsigned int v36; // edx
  unsigned int i; // ebx
  unsigned int *v38; // eax
  int v39; // edx
  unsigned int v40; // eax
  unsigned int v41; // eax
  unsigned int v42; // edi
  unsigned int v43; // ecx
  int v44; // eax
  unsigned int v45; // ecx
  unsigned int v46; // ebx
  int v47; // edx
  int v48; // eax
  int v49; // eax
  uint8_t j; // dl
  int v51; // eax
  void *v52; // eax
  int v53; // eax
  unsigned int v54; // eax
  int v55; // eax
  int v56; // ebx
  int v57; // ecx
  int v58; // eax
  int v59; // ebx
  int v60; // eax
  int v61; // ecx
  int v62; // eax
  unsigned int v63; // [esp+0h] [ebp-2Ch] BYREF
  unsigned int v64; // [esp+4h] [ebp-28h]
  int v65; // [esp+8h] [ebp-24h]
  unsigned int v66; // [esp+Ch] [ebp-20h]
  unsigned int v67; // [esp+10h] [ebp-1Ch]
  unsigned int v68; // [esp+14h] [ebp-18h]
  unsigned int v69; // [esp+18h] [ebp-14h]
  unsigned int *v70; // [esp+1Ch] [ebp-10h]
  unsigned int v71; // [esp+30h] [ebp+4h]

  v3 = a3;
  v4 = 0;
  v64 = 0;
  if ( !a3 )
    return 0;
  LOBYTE(v6) = off_18A5B8();
  v65 = dword_18A5AC(v6);
  if ( (a2 & 0x1000) != 0 )
  {
    if ( (a2 & 0x2000000) != 0 )
      v7 = (_DWORD *)*a3;
    else
      v7 = a3;
    v66 = (unsigned int)v7;
    v8 = (unsigned int)sub_15C965((int)v66, 0);   /* 14BC90 mov [var_2C], eax */
    v63 = v8;
  }
  else
  {
    v8 = sub_15C850(0, (int)a3, __DS__, 0);
    v66 = v8;
    v63 = 0;
  }
  PortDebug_Checkpoint("14BC40.v66_after_open", v66);
  if ( v66 == -1 )
    goto LABEL_12;
  if ( (a2 & 0x2000000) == 0 )
  {
    v8 = AllocAligned_13259F(1196);
    v3 = (_DWORD *)v8;
    if ( !v8 )
      goto LABEL_12;
  }
  LOWORD(v8) = 0;
  v9 = v8 << 16;
  LOWORD(v9) = 0;
  memset32(v3, v9, 0x12Bu);
  v10 = v66;
  v3[279] = 1196;
  v3[229] = v10;
  v3[234] = v63;
  if ( (a2 & 0x800) != 0 )
    v3[296] = dword_18915C;
  v63 = 0;
  *v3 = 0;
  v8 = sub_14CD50((int)v3, (char *)v3, 0x68u);
  PortDebug_Checkpoint("14BC40.magic", *v3);
  if ( *v3 == 843795795 )
  {
    if ( (a2 & 0x80u) != 0 )
      v3[4] = dword_189160;
    v12 = v3[4];
    if ( v12 >= 0 )
      v13 = 100 * v12;
    else
      v13 = -v12;
    v3[256] = v13;
    if ( v13 )
      v14 = 100000 / v3[256]; // FIX: was 0x186A0 -- decompiler
                              // emitted address-of-label for the immediate 0x186A0
                              // (100000); in the 64-bit rebuild that's a real
                              // (unrelated) code address, not the constant.
    else
      v14 = 100000; // FIX: same &loc_186A0 artifact
    v69 = v14;
    if ( !v14 )
      v69 = 1;
    v63 = (v3[5] & 1) + v3[3];
    v15 = v3[295];
    v16 = 5 * v63 + 4 + v3[279];
    v17 = 5 * v63 + 4;
    v3[279] = v16;
    if ( v16 > v15 )
      v3[295] = v16;
    v8 = AllocAligned_13259F(v17);
    v3[239] = v8;
    if ( v8 )
    {
      v18 = (char *)(v8 + v63);
      v3[238] = v8 + v63;
      sub_14CD50((int)v3, v18, 4 * v63);
      sub_14CD50((int)v3, (char *)v3[239], v63);
      v3[234] += 5 * v63;
      v19 = v3[17] + v3[16] + v3[15] + v3[14] + sub_164690();
      v20 = v3[295];
      v21 = v19 + v3[279];
      v3[279] = v21;
      if ( v21 > v20 )
        v3[295] = v21;
      v22 = AllocAligned_13259F(v19);
      v3[231] = v22;
      if ( !v22 )
      {
        v8 = FreeAligned_132614(v3[239]);
        goto LABEL_16;
      }
      v23 = v3[13] + 4099;
      LOBYTE(v23) = v23 & 0xFC;
      if ( v23 < 0x2000 )
        v23 = 0x2000;
      v24 = v23 + v3[279];
      v25 = v3[295];
      v3[279] = v24;
      if ( v24 > v25 )
        v3[295] = v24;
      v26 = AllocAligned_13259F(v23);
      v27 = v26;
      if ( !v26 )
      {
LABEL_42:
        FreeAligned_132614(v3[231]);
        v8 = FreeAligned_132614(v3[239]);
        goto LABEL_16;
      }
      sub_14CD50((int)v3, (char *)(v26 + 4096), v3[13]);
      sub_1646A0(v27, v3[231], v3[14], v3[15], v3[16], v3[17]);
      FreeAligned_132614(v27);
      v28 = v3[13];
      v29 = v3[234];
      v3[279] -= v28 + 4096;
      v30 = v3[3] - 1;
      v31 = v3[5] & 1;
      v3[234] = v28 + 104 + v29;
      v63 = v31 + v30;
      v32 = 0;
      v33 = (unsigned int *)v3[238];
      if ( v63 >= v69 )
      {
        v36 = 0;
        for ( i = 0; i < v69; ++v33 )
        {
          ++i;
          v36 += *v33;
        }
        v38 = (unsigned int *)v3[238];
        v67 = v63 - v69;
        v34 = 0;
        v70 = &v38[v69];
        do
        {
          if ( v36 > v32 && v34 )
          {
            v32 = v36;
            v68 = v34;
          }
          v36 = *v70 + v36 - *v38;
          if ( *v38 > v64 )
            v64 = *v38;
          v4 += *v38;
          ++v34;
          ++v70;
          ++v38;
        }
        while ( v34 <= v67 );
        while ( v34 <= v63 )
        {
          if ( *v38 > v64 )
            v64 = *v38;
          v39 = *v38++;
          ++v34;
          v4 += v39;
        }
      }
      else
      {
        v68 = 0;
        v34 = 0;
        do
        {
          v32 += *v33;
          if ( *v33 > v64 )
            v64 = *v33;
          v35 = *v33++;
          ++v34;
          v4 += v35;
        }
        while ( v34 <= v63 );
      }
      v3[298] = v68;
      v3[297] = v32;
      v3[294] = v4 / v34;
      if ( (a2 & 0x200) != 0 )
      {
        v3[230] = v4;
      }
      else
      {
        if ( a1 == -1 )
        {
          if ( v3[256] )
            v40 = v3[297];
          else
            v40 = 12288;
          a1 = v40;
          if ( v40 > v4 >> 2 )
            a1 = v4 >> 2;
          if ( a1 < 0x3000 )
            a1 = 12288;
        }
        v71 = (a1 + 4095) >> 12 << 12;
        if ( v71 < 0x2000 )
          v71 = 0x2000;
        if ( 4 * v4 / 5 > v71 )
        {
          v41 = v64;
          v3[272] = v71;
          v3[230] = v41;
          v42 = v3[295];
          v43 = v71 + 4096 + v3[279];
          v3[279] = v43;
          if ( v43 > v42 )
            v3[295] = v43;
          v44 = AllocAligned_13259F(v71 + 4096);
          v3[267] = v44;
          v3[269] = v44;
          v3[270] = v44;
          if ( !v44 )
            goto LABEL_42;
          v3[268] = v3[272] + v44;
        }
        else
        {
          BYTE1(a2) |= 2u;
          v3[230] = v4;
        }
      }
      v45 = v3[295];
      v46 = v3[230] + 8 + v3[279];
      v47 = v3[230] + 8;
      v3[279] = v46;
      if ( v46 > v45 )
        v3[295] = v46;
      v48 = AllocAligned_13259F(v47);
      v3[235] = v48;
      if ( !v48 )
      {
        if ( v3[267] )
          FreeAligned_132614(v3[267]);
        goto LABEL_42;
      }
      v3[273] = v3[234];
      if ( (a2 & 0x200) != 0 )
      {
        sub_14CD50((int)v3, (char *)v3[235], v4);
        if ( (a2 & 0x1000) == 0 )
          sub_15C971();
        v3[229] = -1;
        v3[236] = v3[235];
      }
      else
      {
        v63 = v3[234] & 0xFFF;
        if ( v63 )
        {
          sub_15C8A9(__DS__, v3[229], v3[267], __DS__, 4096 - v63, &v63);
          v3[270] = v3[267] + v63;
          v3[271] = v63;
        }
        if ( (*((_BYTE *)v3 + 901) & 2) == 0 )
        {
          v3[236] = v3[235];
          sub_14CD50((int)v3, (char *)v3[235], *(_DWORD *)(v3[238] + 4 * v3[220]));
        }
      }
      v3[237] = -1;
      sub_14C740((int)v3);
      v3[264] = -1;
      v3[225] = a2 & 0xFFC01FFF;
      while ( (a2 & 0xFE000) != 0 )
      {
        v49 = 0x2000;
        for ( j = 0; j < 7u; ++j )
        {
          if ( (a2 & v49) != 0 )
          {
            a2 &= ~v49;
            goto LABEL_101;
          }
          v49 *= 2;
        }
        j = -1;
LABEL_101:
        v63 = j;
        v51 = sub_14D110((int)v3, 116);
        v3[v63 + 257] = v51;
        if ( v3[v63 + 257] )
        {
          if ( sub_14C4C0(v3, v63) )
          {
            v3[225] |= 1 << (v63 + 13);
          }
          else
          {
            FreeAligned_132614(v3[v63 + 257]);
            v3[279] -= 116;
            v3[v63 + 257] = 0;
          }
        }
      }
      v3[255] = -1;
      if ( (a2 & 0x100) != 0 )
      {
        while ( sub_14D000(v3) )
          ;
      }
      v52 = (void *)(a2 & 0x300000);
      if ( (a2 & 0x300000u) < 0x200000 )
      {
        if ( v52 != (void *)0x100000 ) // FIX: was &loc_100000 (decompiler
                                       // address-of-label artifact for the
                                       // immediate 0x100000) -- previously
                                       // this branch was never taken, so the
                                       // v3[5] flag bit below never got set.
          goto LABEL_118;
        v53 = v3[5];
        LOBYTE(v53) = v53 & 0xF9 | 2;
      }
      else
      {
        if ( (a2 & 0x300000u) > 0x200000 )
        {
          if ( v52 == (void *)3145728 )
            *((_BYTE *)v3 + 20) &= 0xF9u;
          goto LABEL_118;
        }
        v53 = v3[5];
        LOBYTE(v53) = v53 & 0xF9 | 4;
      }
      v3[5] = v53;
LABEL_118:
      v54 = v3[5] & 6;
      if ( v54 >= 2 )
      {
        if ( v54 <= 2 )
        {
          *((_BYTE *)v3 + 902) |= 0x10u;
        }
        else if ( v54 == 4 )
        {
          *((_BYTE *)v3 + 902) |= 0x20u;
        }
      }
      if ( (*((_BYTE *)v3 + 902) & 0x30) != 0 )
      {
        v54 = 2 * v3[2];
        v3[2] = v54;
      }
      v55 = dword_18A5AC(v54);
      v3[284] = v55 - v65;
      v56 = v3[275];
      v57 = v3[274];
      v58 = v3[277];
      v3[277] = 0;
      v59 = v58 + v56;
      v60 = v3[276];
      v3[275] = v59;
      v61 = v60 + v57;
      v62 = v3[275];
      v3[274] = v61;
      v3[285] = v62;
      return v3;
    }
  }
LABEL_16:
  if ( (a2 & 0x1000) == 0 )
    v8 = sub_15C971();
  if ( (a2 & 0x2000000) != 0 )
  {
LABEL_12:
    dword_1C9830(v8);
    return 0;
  }
  v11 = FreeAligned_132614((int)v3);
  dword_1C9830(v11);
  return 0;
}
// 1C9830: invalid function type '?' has been ignored
// 14C13C: conditional instruction was optimized away because edx.4>=2000u
// 18915C: using guessed type int dword_18915C;
// 189160: using guessed type int dword_189160;
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);
// 18A5B8: using guessed type char (*off_18A5B8)();
// 1C9830: using guessed type int (*dword_1C9830)(_DWORD);


