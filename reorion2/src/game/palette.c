#include <stdarg.h>
#include "orion_common.h"

/* palette, vsync (0x1318D4 - 0x132F27) */

//----- (001318D4) --------------------------------------------------------
int MarkPaletteChanged_1318D4( int a1, int a2)
{
  int result; // eax
  int i; // [esp+0h] [ebp-Ch]

  /* PORT (vlna 109): ZACHRANNA BRZDA. Tahle smycka pise priznak 1 do palety pro
     i = a1..a2 a NEMA zadnou horni kontrolu. Paleta ma 256 zaznamu po 4 B
     (byte_1BB358, 1024 B); index 330 uz trefi presne `dword_1BB880`, coz je
     UKAZATEL na tu samou paletu - a ten se pak pouziva v `SetPaletteDarkness_132C80` jako cil
     zapisu (pad na 0x01010101, zmereno). Rozsah tedy orezavame a jednou hlasime.
     Volajici: `LoadPalette_1205E6` (rozsah z palety resource) a `MarkPaletteChanged_1318D4(0, 255)`. */
  if ( a1 < 0 || a2 > 255 )
  {
    static int rep = 0;
    if ( rep < 4 )
    {
      ++rep;
      PortDebug_CrashLog("MarkPaletteChanged_1318D4 mimo paletu: a1=%d a2=%d", a1, a2);
      PortDebug_Backtrace("paleta.priznak", 5);
    }
    if ( a1 < 0 )
      a1 = 0;
    if ( a2 > 255 )
      a2 = 255;
  }
  for ( i = a1; ; ++i )
  {
    result = a2;
    if ( a2 < i )
      break;
    byte_1BB358[4 * i] = 1;
  }
  return result;
}


//----- (00131922) --------------------------------------------------------
int ClearPaletteChanged_131922( int a1, int a2)
{
  int result; // eax
  int i; // [esp+0h] [ebp-Ch]

  for ( i = a1; ; ++i )
  {
    result = a2;
    if ( a2 < i )
      break;
    byte_1BB358[4 * i] = 0;
  }
  return result;
}


//----- (00131970) --------------------------------------------------------
void *SavePalette_131970()
{
  return MemCopyAligned_1276AE(&unk_1BC390, byte_1BB358, 0x400u);
}


//----- (001319A3) --------------------------------------------------------
int RestorePalette_1319A3()
{
  MemCopyAligned_1276AE(byte_1BB358, &unk_1BC390, 0x400u);
  return MarkPaletteChanged_1318D4(0, 255);
}


//----- (001319E4) --------------------------------------------------------
int sub_1319E4(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  int result; // eax
  int i; // [esp+14h] [ebp-14h]

  /* PORT (vlna 108): ZACHRANNA BRZDA + sonda. Tahle funkce pise barevnou rampu
     do palety `byte_1BB358` (256 zaznamu po 4 B) na `4 * a1 + 4 * i`. Kdyz jsou
     `a1`/`a2` smeti, zapisuje daleko za paletu (nebo pod ni) - a protoze prvni
     bajt kazdeho zaznamu je 1 a rampa z 1 do 1 da same jednicky, vznikne v pameti
     souvisly vzor 0x01010101. Presne ten byl videt ve dvou nesouvisejicich
     globalech: `dword_1BB880` (ukazatel na paletu, lezi hned za blokem) i drive
     v AIL handlu. Rozsah tedy overujeme a mimo nej jen jednou nahlasime. */
  if ( a1 < 0 || a2 < 0 || a1 > 255 || a1 + a2 > 256 )
  {
    static int rep = 0;
    if ( rep < 4 )
    {
      ++rep;
      PortDebug_CrashLog("sub_1319E4 mimo paletu: a1=%d a2=%d rgb %d,%d,%d -> %d,%d,%d",
                         a1, a2, a3, a4, a5, a6, a7, a8);
      PortDebug_Backtrace("paleta.rampa", 5);
    }
    return 0;
  }
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= a2 )
      break;
    byte_1BB358[4 * a1 + 4 * i] = 1;
    byte_1BB359[4 * a1 + 4 * i] = i * (a6 - a3) / (a2 - 1) + a3;
    byte_1BB35A[4 * a1 + 4 * i] = i * (a7 - a4) / (a2 - 1) + a4;
    byte_1BB35B[4 * a1 + 4 * i] = i * (a8 - a5) / (a2 - 1) + a5;
  }
  return result;
}


//----- (00131ACB) --------------------------------------------------------
char sub_131ACB( int a1, int a2, int a3, int a4, int a5)
{
  int v5; // edx
  char result; // al

  byte_1BA318[4 * a1] = a5;
  byte_1BA319[4 * a1] = a2;
  byte_1BA31B[4 * a1] = a4;
  v5 = 4 * a1;
  result = a3;
  byte_1BA31A[v5] = a3;
  return result;
}


//----- (00131B34) --------------------------------------------------------
void sub_131B34()
{
  dword_1845EC = -1;
}
// 1845EC: using guessed type int dword_1845EC;


//----- (00131B5D) --------------------------------------------------------
char sub_131B5D(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  char result; // al
  unsigned int v9; // [esp+0h] [ebp-2Ch]
  int v10; // [esp+4h] [ebp-28h]
  int v11; // [esp+8h] [ebp-24h]
  int v12; // [esp+Ch] [ebp-20h]
  int v13; // [esp+10h] [ebp-1Ch]
  int v14 = 0; // [esp+14h] [ebp-18h]
  int v15; // [esp+18h] [ebp-14h]
  int v16; // [esp+1Ch] [ebp-10h] BYREF
  int v17; // [esp+20h] [ebp-Ch] BYREF
  int v18; // [esp+24h] [ebp-8h] BYREF
  int v19; // [esp+28h] [ebp-4h]

  v19 = a1;
  v16 = a2;
  v18 = a3;
  v17 = a4;
  v10 = a5 - (int16_t)a2;
  v11 = a6 - (int16_t)a3;
  v15 = a7 - (int16_t)a4;
  if ( v10 < 0 )
    v10 = (int16_t)a2 - a5;
  if ( v11 < 0 )
    v11 = (int16_t)a3 - a6;
  if ( v15 < 0 )
    v15 = (int16_t)a4 - a7;
  dword_1BC794 = a8;
  v9 = 2;
  if ( v10 >= v11 && v10 >= v15 )
  {
    v9 = 0;
  }
  else if ( v11 >= v10 && v11 >= v15 )
  {
    v9 = 1;
  }
  if ( dword_1845EC == -1 )
  {
    dword_1845EC = 0;
    if ( v9 )
    {
      if ( v9 <= 1 )
        dword_1BC790 = (int16_t)v18;
      else
        dword_1BC790 = (int16_t)v17;
    }
    else
    {
      dword_1BC790 = (int16_t)v16;
    }
  }
  if ( v9 )
  {
    if ( v9 <= 1 )
    {
      LOBYTE(v14) = dword_1BC790;
      v12 = (int16_t)v16 + (a5 - (int16_t)v16) * (dword_1BC790 - (int16_t)v18) / (a6 - (int16_t)v18);
      v13 = (int16_t)v17 + (a7 - (int16_t)v17) * (dword_1BC790 - (int16_t)v18) / (a6 - (int16_t)v18);
    }
    else
    {
      LOBYTE(v13) = dword_1BC790;
      v14 = (int16_t)v18 + (a6 - (int16_t)v18) * (dword_1BC790 - (int16_t)v17) / (a7 - (int16_t)v17);
      v12 = (int16_t)v16 + (a5 - (int16_t)v16) * (dword_1BC790 - (int16_t)v17) / (a7 - (int16_t)v17);
    }
  }
  else
  {
    LOBYTE(v12) = dword_1BC790;
    v14 = (int16_t)v18 + (a6 - (int16_t)v18) * (dword_1BC790 - (int16_t)v16) / (a5 - (int16_t)v16);
    v13 = (int16_t)v17 + (a7 - (int16_t)v17) * (dword_1BC790 - (int16_t)v16) / (a5 - (int16_t)v16);
  }
  if ( v9 )
  {
    if ( v9 <= 1 )
      sub_131E6B((int16_t *)&v18, &a6);
    else
      sub_131E6B((int16_t *)&v17, &a7);
  }
  else
  {
    sub_131E6B((int16_t *)&v16, &a5);
  }
  sub_132F27(v19, (uint8_t)v12, (uint8_t)v14, (uint8_t)v13);
  byte_1BB359[4 * (int16_t)v19] = v12;
  byte_1BB35A[4 * (int16_t)v19] = v14;
  result = v13;
  byte_1BB35B[4 * (int16_t)v19] = v13;
  return result;
}
// 131C27: conditional instruction was optimized away because %var_2C.4==2
// 131C64: conditional instruction was optimized away because %var_2C.4==2
// 131DEC: conditional instruction was optimized away because %var_2C.4==2
// 1845EC: using guessed type int dword_1845EC;
// 1BC790: using guessed type int dword_1BC790;
// 1BC794: using guessed type int dword_1BC794;


//----- (00131E6B) --------------------------------------------------------
int sub_131E6B(int16_t *a1, int16_t *a2)
{
  int result; // eax

  if ( dword_1845EC )
  {
    if ( *a2 <= *a1 )
    {
      dword_1BC790 += dword_1BC794;
      result = *a2;
      if ( result < dword_1BC790 )
      {
        result = *a2 - 1;
        dword_1BC790 = result;
        dword_1845EC = 0;
      }
    }
    else
    {
      dword_1BC790 -= dword_1BC794;
      result = *a1;
      if ( result > dword_1BC790 )
      {
        result = *a1 + 1;
        dword_1BC790 = result;
        dword_1845EC = 0;
      }
    }
  }
  else if ( *a2 <= *a1 )
  {
    dword_1BC790 -= dword_1BC794;
    result = *a1;
    if ( result > dword_1BC790 )
    {
      result = *a1 + 1;
      dword_1BC790 = result;
      dword_1845EC = 1;
    }
  }
  else
  {
    dword_1BC790 += dword_1BC794;
    result = *a2;
    if ( result < dword_1BC790 )
    {
      result = *a2 - 1;
      dword_1BC790 = result;
      dword_1845EC = 1;
    }
  }
  return result;
}
// 1845EC: using guessed type int dword_1845EC;
// 1BC790: using guessed type int dword_1BC790;
// 1BC794: using guessed type int dword_1BC794;


//----- (00131F7B) --------------------------------------------------------
// Uploads the dirty palette table byte_1BB358 (256 entries x 4 bytes; byte[0] =
// "active" flag) to the DAC in runs of consecutive active entries (<=128 each).
// PORT: the index was an int64_t whose HIGH dword IDA used as the counter (the
// low dword was the fused-away SetDacPalette_132AF8 pointer arg); it is now a plain int.
int ApplyPaletteChanges_131F7B()
{
  int index; // start of the current run
  int count;
  int i;

  index = 0;
  while ( index < 256 )
  {
    while ( !byte_1BB358[4 * index] && index < 256 )
      ++index;
    if ( index < 256 )
    {
      count = 1;
      for ( i = index + 1; byte_1BB358[4 * i] && i < 256; ++i )
        ++count;
      if ( count >= 128 )
        count = 128;
      WaitVsyncIfNeeded_132B27();
      // original (asm): eax = &byte_1BB358[startIndex*4], ebx = count, edx = startIndex
      SetDacPalette_132AF8((unsigned int *)&byte_1BB358[4 * index], count, index);
      index += count;
    }
  }
  return ClearPaletteChanged_131922(0, 255);
}


//----- (00132065) --------------------------------------------------------
_DWORD *sub_132065(int a1)
{
  return (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)a1, 4160);
}


//----- (0013209C) --------------------------------------------------------
_BYTE *sub_13209C(_BYTE *a1)
{
  MemCopy_12779E(a1, remapTables_1BA358, 0x1000u);
  return MemCopy_12779E(a1 + 4096, byte_1BA318, 0x40u);
}


//----- (001320E9) --------------------------------------------------------
_BYTE *sub_1320E9(_BYTE *a1)
{
  MemCopy_12779E(remapTables_1BA358, a1, 0x1000u);
  return MemCopy_12779E(byte_1BA318, a1 + 4096, 0x40u);
}


//----- (00132137) --------------------------------------------------------
int sub_132137( unsigned int a1, unsigned int a2, unsigned int a3, int *a4, int *a5, int *a6)
{
  int64_t v6; // rtt
  int result; // eax
  int v8; // [esp+0h] [ebp-38h]
  int v9; // [esp+4h] [ebp-34h]
  int v10; // [esp+8h] [ebp-30h]
  int v11; // [esp+Ch] [ebp-2Ch]
  int v12; // [esp+1Ch] [ebp-1Ch]
  int v13; // [esp+20h] [ebp-18h]
  int v14; // [esp+24h] [ebp-14h]
  int v15; // [esp+28h] [ebp-10h]

  LODWORD(v6) = 1000 * a1;
  HIDWORD(v6) = a1 / 0x20C49Cu;
  v12 = v6 / 63;
  LODWORD(v6) = 1000 * a2;
  HIDWORD(v6) = a2 / 0x20C49Cu;
  v13 = v6 / 63;
  LODWORD(v6) = 1000 * a3;
  HIDWORD(v6) = a3 / 0x20C49Cu;
  v14 = v6 / 63;
  if ( v12 >= v13 )
    v11 = v12;
  else
    v11 = v13;
  if ( v14 >= v11 )
    v10 = v14;
  else
    v10 = v11;
  if ( v12 <= v13 )
    v9 = v12;
  else
    v9 = v13;
  if ( v14 <= v9 )
    v8 = v14;
  else
    v8 = v9;
  *a5 = (v8 + v10) / 2;
  if ( v10 == v8 )
  {
    *a6 = 0;
    result = (int)a4;
    *a4 = -1;
  }
  else
  {
    if ( *a5 > 500 )
      *a6 = 1000 * (v10 - v8) / (2000 - v10 - v8);
    else
      *a6 = 1000 * (v10 - v8) / (v8 + v10);
    v15 = v10 - v8;
    if ( v12 == v10 )
    {
      *a4 = 1000 * (v13 - v14) / v15;
    }
    else if ( v13 == v10 )
    {
      *a4 = 1000 * (v14 - v12) / v15 + 2000;
    }
    else if ( v14 == v10 )
    {
      *a4 = 1000 * (v12 - v13) / v15 + 4000;
    }
    *a4 *= 60;
    if ( *a4 < 0 )
      *a4 += 360;
    result = *a4 / 1000;
    *a4 = result;
  }
  return result;
}


//----- (0013234E) --------------------------------------------------------
char sub_13234E(int a1, int a2, int a3, char *a4, char *a5, char *a6)
{
  char result; // al
  char v7; // dl
  int v9; // [esp+10h] [ebp-8h]
  int v10; // [esp+14h] [ebp-4h]

  if ( a2 > 500 )
    v9 = a3 + a2 - a3 * a2 / 1000;
  else
    v9 = a2 * (a3 + 1000) / 1000;
  v10 = 2 * a2 - v9;
  if ( a3 )
  {
    *a4 = sub_132461(v10, v9, a1 + 120);
    *a5 = sub_132461(v10, v9, a1);
    v7 = sub_132461(v10, v9, a1 - 120);
    result = (char)a6;
    *a6 = v7;
  }
  else
  {
    if ( a1 == -1 )
    {
      *a6 = 63 * a2 / 1000;
      *a5 = *a6;
      result = *a5;
    }
    else
    {
      *a6 = 0;
      *a5 = *a6;
      result = (char)a4;
    }
    *a4 = *a5;
  }
  return result;
}


//----- (00132461) --------------------------------------------------------
char sub_132461(int a1, int a2, int a3)
{
  int v4; // [esp+8h] [ebp-14h]

  if ( a3 <= 360 )
    v4 = a3 + (a3 < 0 ? 0x168 : 0);
  else
    v4 = a3 - 360;
  if ( v4 < 60 )
    return 63 * (a1 + (a2 - a1) * (1000 * v4 / 60) / 1000) / 1000;
  if ( v4 < 180 )
    return 63 * a2 / 1000;
  if ( v4 >= 240 )
    return 63 * a1 / 1000;
  return 63 * (a1 + (a2 - a1) * (1000 * (240 - v4) / 60) / 1000) / 1000;
}


//----- (0013259F) --------------------------------------------------------
int AllocAligned_13259F(int a1)
{
  int v2; // [esp+0h] [ebp-10h]
  uint8_t v4; // [esp+Ch] [ebp-4h]

  if ( !a1 )
    return 0;
  if ( a1 == -1 )
    v2 = 0;
  else
    v2 = nmalloc(a1 + 16);
  // PORT (vlna 26): kdyz alokace neprobehla (v2 == 0 - bud a1 == -1, nebo
  // nmalloc selhal), puvodni kod stejne zapsal zarovnavaci bajt na adresu
  // `16 + 0 - 1` = 15. Pod DOS4GW to byl neskodny skrabanec do nulte
  // stranky, tady je to pad (av_write na 0x0000000F). Vracime 0 = "nelze
  // alokovat", coz volajici uz osetruje.
  if ( !v2 )
  {
    PortDebug_Checkpoint("13259F.alloc_failed.size", a1);
    return 0;
  }
  v4 = 16 - (v2 & 0xF);
  *(_BYTE *)(uintptr_t)(v4 + v2 - 1) = v4;
  return v4 + v2;
}
// 13CB78: using guessed type int nmalloc(_DWORD);


//----- (00132614) --------------------------------------------------------
int FreeAligned_132614(int a1)
{
  return nfree(a1 - *(uint8_t *)(a1 - 1));
}
// 13CAF6: using guessed type int nfree(_DWORD);


//----- (00132646) --------------------------------------------------------
_BOOL1 sub_132646_131(int a1, int a2, int a3)
{
  _DWORD v4[25]; // [esp+0h] [ebp-78h] BYREF
  int v5; // [esp+64h] [ebp-14h]
  int v6; // [esp+68h] [ebp-10h]
  int v7; // [esp+6Ch] [ebp-Ch]
  char v8; // [esp+70h] [ebp-8h]

  v5 = a1;
  v8 = a2;
  v6 = a3;
  strcpy(v4, a1);
  sub_149890(0x3Cu, dword_184388);
  if ( v8 == 1 )
    v7 = 1040448;
  else
    v7 = 0;
  v7 |= v6;
  PortDebug_Checkpoint("132646.before_14BC40", (int)(intptr_t)v4);
  dword_1845F0 = (int)sub_14BC40(0xFFFFFFFF, v7, v4);
  PortDebug_Checkpoint("132646.after_14BC40", dword_1845F0);
  if ( !dword_1845F0 )
  {
    if ( !byte_184544[0] )
    {
      PortDebug_Checkpoint("132646.no_fallback_prefix", 0);
      return 0;
    }
    strcpy(v4, byte_184544);
    strcat(v4, v5);
    dword_1845F0 = (int)sub_14BC40(0xFFFFFFFF, v7, v4);
    PortDebug_Checkpoint("132646.after_14BC40_fallback", dword_1845F0);
  }
  if ( dword_1845F0 && v8 == 1 )
    sub_14A1C0((void (*)())0x8000, (void (*)())0x8000, 1, dword_1845F0);
  return dword_1845F0 != 0;
}
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184388: using guessed type int dword_184388;
// 1845F0: using guessed type int dword_1845F0;


//----- (00132762) --------------------------------------------------------
int sub_132762()
{
  if ( dword_1845F0 )
    return *(_DWORD *)(dword_1845F0 + 8);
  else
    return 0;
}
// 1845F0: using guessed type int dword_1845F0;


//----- (001327A3) --------------------------------------------------------
int sub_1327A3()
{
  if ( dword_1845F0 )
    return *(_DWORD *)(dword_1845F0 + 4);
  else
    return 0;
}
// 1845F0: using guessed type int dword_1845F0;


//----- (001327E4) --------------------------------------------------------
int sub_1327E4()
{
  if ( dword_1845F0 )
    return *(_DWORD *)(dword_1845F0 + 12);
  else
    return 0;
}
// 1845F0: using guessed type int dword_1845F0;


//----- (00132825) --------------------------------------------------------
int sub_132825()
{
  if ( dword_1845F0 )
    return *(_DWORD *)(dword_1845F0 + 880);
  else
    return 0;
}
// 1845F0: using guessed type int dword_1845F0;


//----- (00132869) --------------------------------------------------------
void sub_132869(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int v5; // eax
  int v6; // [esp+0h] [ebp-8h]

  v6 = a1;
  if ( dword_1845F0 )
  {
    // PORT (vlna 26): `sub_14A090` obsluhuje datove proudy videa a vraci
    // nenulu, dokud ma co delat. Po zapnuti audia se hra zasekava prave
    // tady - hlidame, kolikrat se to protoci.
    {
      static unsigned spin = 0;
      do
      {
        a1 = sub_14A090(a1, a2, a3, a4, (_DWORD *)dword_1845F0);
        if ( ++spin % 20000 == 0 )
          PortDebug_Checkpoint("132869.serviceLoop.spin", (int)spin);
      }
      while ( a1 );
    }
    if ( *(_DWORD *)(dword_1845F0 + 104) ) {
      sub_132A11();
      PortDebug_Checkpoint("sub_132869.paletteApplied",
                            (sub_132825() << 16) | ((uint8_t)byte_1BB359[4*10] << 8) | (uint8_t)byte_1BB358[4*10]);
    }
    sub_14AA40(0, drawPage_1BB904, *(_DWORD *)(dword_1845F0 + 8), 640, a2, v6, dword_1845F0);
    v5 = sub_14B4D0(v4, a2, a3, a4, dword_1845F0);
    while ( sub_14A2D0(v5, a2, a3, a4, 0, dword_1845F0) )
    {
      a4 = *(_DWORD *)(dword_1845F0 + 896) + *(_DWORD *)(dword_1845F0 + 888);
      a3 = *(_DWORD *)(dword_1845F0 + 892) + *(_DWORD *)(dword_1845F0 + 884);
      a2 = *(_DWORD *)(dword_1845F0 + 888);
      sub_138CEE(*(_DWORD *)(dword_1845F0 + 884), a2, a3, a4);
      v5 = dword_1845F0;
      if ( !*(_DWORD *)(dword_1845F0 + 884) )
      {
        v5 = dword_1845F0;
        if ( !*(_DWORD *)(dword_1845F0 + 888) )
        {
          v5 = dword_1845F0;
          a2 = *(_DWORD *)(dword_1845F0 + 892);
          if ( a2 == *(_DWORD *)(dword_1845F0 + 4) )
          {
            v5 = dword_1845F0;
            a2 = *(_DWORD *)(dword_1845F0 + 896);
            if ( a2 == *(_DWORD *)(dword_1845F0 + 8) )
            {
              v5 = *(_DWORD *)(dword_1845F0 + 880) + 1;
              dword_1845F4 = v5;
            }
          }
        }
      }
    }
    if ( *(_DWORD *)(dword_1845F0 + 12) - 1 != *(_DWORD *)(dword_1845F0 + 880) )
      sub_14B200(dword_1845F0);
  }
}
// 1845F0: using guessed type int dword_1845F0;
// 1845F4: using guessed type int dword_1845F4;
// 1BB904: using guessed type int drawPage_1BB904;


//----- (001329D4) --------------------------------------------------------
void sub_1329D4()
{
  if ( dword_1845F0 )
  {
    sub_14B8B0(dword_1845F0);
    dword_1845F0 = 0;
  }
}
// 1845F0: using guessed type int dword_1845F0;


//----- (00132A11) --------------------------------------------------------
int sub_132A11()
{
  int result; // eax
  char *v1; // eax
  int i; // [esp+0h] [ebp-8h]
  char *v3; // [esp+4h] [ebp-4h]

  result = dword_1845F0 + 138;
  v3 = (char *)(dword_1845F0 + 138);
  for ( i = 10; i < 246; ++i )
  {
    byte_1BB358[4 * i] = 1;
    byte_1BB359[4 * i] = *v3;
    byte_1BB35A[4 * i] = v3[1];
    v1 = v3 + 2;
    v3 += 3;
    byte_1BB35B[4 * i] = *v1;
    result = i;
  }
  return result;
}
// 1845F0: using guessed type int dword_1845F0;


//----- (00132AA4) --------------------------------------------------------
// VLNA 13: dekompilace teto funkce SELHALA ("could not find valid
// save-restore pair") a Hex-Rays vypustil telo jako "while(1);" s
// - coz (a) byla nekonecna smycka v portu a (b) zpusobilo
// URIZNUTI zbytku volajici RunGameAndExit_113D47 (vse za volanim
// dekompiler zahodil jako nedosazitelne, vcetne volani MouseInit
// InitMouse_123491 a normalniho navratu!).
// Skutecne telo ZISKANO Z BEZICIHO ORIGINALU (DOSBox DUMPMEM na
// runtime 0x356AA4, viz PROGRESS.md vlna 13) a disassemblovano:
//   pushal
//   ; pockej na hranu BIOS ticku (dword na 0x46C, 18.2 Hz)
//   L0: ebx = [0x46C]
//   L1: eax = [0x46C]; cmp eax,ebx; je L1
//   ; kalibrace: pocitej 255-nasobna cteni pameti behem JEDNOHO ticku
//   ebx = [0x46C]; edx = 0
//   L2: ecx = 255
//   L3: eax = [dword_1845F8]; loop L3
//       edx++; eax = [0x46C]; cmp eax,ebx; je L2
//   ; vysledek edx je v TETO verzi binarky ZAHOZEN (mov edx,1500 ho
//   ; prepise) a OBE vetve jb zapisuji totez -> jediny efekt funkce:
//   dword_1BC798 = 0
//   popal; ret            ; <- funkce se NORMALNE VRACI
// Port: cekani na BIOS tick nema smysl (MEMORY[0x46C] je stub a presne
// tady se beh zasekaval) - zustava jen skutecny efekt.
void CalibrateCpuTick_132AA4()
{
  dword_1BC798 = 0; // 0 = "pouzivej cekani na vertical retrace" (viz WaitVsyncIfNeeded_132B27)
}
// 1BC798: using guessed type int dword_1BC798;


//----- (00132AF8) --------------------------------------------------------
// Sets `count` DAC palette entries starting at `startIndex` from `paletteData`
// (one packed dword per entry: byte0 = active flag/unused, byte1 = R, byte2 = G,
// byte3 = B, each a 6-bit VGA DAC value).
//
// PORT: the original took three register args (eax = data ptr, ebx = count,
// edx = start index) and streamed them to the VGA DAC ports 0x3C6/0x3C8/0x3C9
// (Orion2.exe.asm SetDacPalette_132AF8: `mov esi,eax; mov ecx,ebx; mov ebx,edx; ...
// out dx,al; lodsd; ...`). IDA fused eax:edx into a fake `int64_t a1`, whose
// low half (the data pointer) the single caller ApplyPaletteChanges_131F7B never set -> the
// pointer read 0xCCCCCCCC and crashed. The args are now explicit, and the DAC
// port I/O is replaced by PortVga_SetPaletteEntry (the ports are no-ops in the
// port). 6-bit DAC values are scaled to 8 bits for SDL: (v<<2)|(v>>4).
void SetDacPalette_132AF8(unsigned int *paletteData, int count, int startIndex)
{
  for ( int i = 0; i < count; ++i )
  {
    unsigned int entry = paletteData[i];
    unsigned int r = (entry >> 8) & 0x3F;
    unsigned int g = (entry >> 16) & 0x3F;
    unsigned int b = (entry >> 24) & 0x3F;
    PortVga_SetPaletteEntry(startIndex + i,
                            (r << 2) | (r >> 4),
                            (g << 2) | (g >> 4),
                            (b << 2) | (b >> 4));
  }
}


//----- (00132B27) --------------------------------------------------------
// Cekani na VGA vertical retrace (port 0x3DA, bit 8), pokud je zapnute
// (dword_1BC798 == 0, nastavuje CalibrateCpuTick_132AA4). VLNA 13: v
// portu zadny VGA port neni (hr_inbyte stub vracel 0 -> druha smycka by
// cekala donekonecna) - misto toho se snimek vykresli pres SDL3 a herni
// smycka se taktuje na ~70 Hz, viz PortVga_WaitVsync v port_vga.cpp.
// Puvodni telo (overeno i v ASM originalu, DUMPMEM vlna 13):
//   do v0 = in(0x3DA); while (v0 & 8);   // pockej na KONEC retrace
//   do v1 = in(0x3DA); while (!(v1 & 8)); // pockej na ZACATEK retrace
void WaitVsyncIfNeeded_132B27()
{
  if ( !dword_1BC798 )
    PortVga_WaitVsync();
}
// 1BC798: using guessed type int dword_1BC798;


//----- (00132B41) --------------------------------------------------------
// Bezpodminecna varianta cekani na vertical retrace - viz WaitVsyncIfNeeded_132B27
// (stejna nahrada, vlna 13).
void WaitVsync_132B41()
{
  PortVga_WaitVsync();
}


//----- (00132C80) --------------------------------------------------------
// PORT (wave 25): this is the OTHER palette-brightness-scaling path (besides
// SetDacPalette_132AF8) - called repeatedly by sub_251EF (fade-in, 101 calls with a1
// counting 100->0) and FadeOut_C5BB9/FadeIn_C5C44 (fade-in/out, a1 counting 0->100
// or 100->0 in steps). It reads a baseline palette snapshot from
// dword_1BB880 (same [flag,R,G,B]*256 layout as byte_1BB358) and writes each
// channel scaled by `(100-a1)/100` directly to the VGA DAC ports via
// `hr_outbyte` - a no-op stub in this port (see decomp_compat.h). Every
// control-flow detail here (the 100-101-step loops, the "100-a1" brightness
// inversion) was ALREADY correct and reaching this function with the right
// values - dosbox-x confirmed the original calls this 100+ times in a row
// with a1 stepping down - but every single call was silently discarded by
// the stubbed-out port I/O, so neither fade-in nor fade-out ever reached the
// screen. Fix: write through PortVga_SetPaletteEntry (same bridge already
// used by SetDacPalette_132AF8), keeping the original's read pattern (skip the flag
// byte, read R/G/B, scale each by (100-a1)/100) intact.
int SetPaletteDarkness_132C80(int a1)
{
  int scale = 100 - a1;
  uint8_t *v2 = (uint8_t *)dword_1BB880;

  // PORT (wave 25c): the original called WaitVsync_132B41()/WaitVsyncIfNeeded_132B27() here
  // (VGA vertical-retrace wait) BEFORE/BETWEEN the two 128-entry DAC-write
  // halves. I dropped both calls in the first pass at this function,
  // reasoning they were now-pointless leftover VGA timing - but in this
  // port WaitVsyncIfNeeded_132B27/WaitVsync_132B41 are what call Port::Vga::Present() (see
  // PortVga_WaitVsync in port_vga.cpp): they are the ONLY thing that
  // actually pushes g_palette[] to the screen. PortVga_SetPaletteEntry
  // just updates that array in memory. Dropping the wait calls meant all
  // 256 entries got written correctly on every one of the 101 fade steps
  // sub_251EF performs, but the screen was never repainted in between -
  // only whatever Present() ran next (elsewhere, e.g. inside TogglePages_124ECB)
  // showed anything, and by then the palette had already reached its
  // final (100%) value. Net effect: fade logic ran correctly and
  // invisibly. Restored both calls so each step actually reaches the
  // screen.
  // PORT (wave 25d): dword_1BB880 stores 6-bit VGA DAC values (0-63), same
  // as byte_1BB358 which SetDacPalette_132AF8 reads from - see that function's own
  // comment. I scaled the fade percentage directly onto those 6-bit values
  // and passed the result straight to PortVga_SetPaletteEntry, which
  // expects 8-bit (0-255) channels - so every fade step topped out at 63
  // (~25% brightness) instead of 255, making the ramp look dim/slow, then
  // "jump" the instant something else (ApplyPaletteChanges_131F7B/SetDacPalette_132AF8, which DOES
  // do the 6-to-8 scaling) next wrote the real palette. Fixed: apply the
  // same `(v<<2)|(v>>4)` widening as SetDacPalette_132AF8, AFTER scaling by the fade
  // percentage (so the widening always sees the intended 0-63 range).
  // PORT (wave 25e): the original split the 256-entry DAC write into two
  // 128-entry halves separated by a vertical-retrace wait, because writing
  // to the DAC while the electron beam is actively scanning causes visible
  // "snow" on real VGA hardware - the retrace wait is a safe window, not a
  // meaningful pacing device, and the two halves together are meant to be
  // seen as a single atomic palette change. In this port, WaitVsync_132B41/
  // WaitVsyncIfNeeded_132B27 call Port::Vga::Present() (see comment above) - calling one
  // of them BETWEEN the two halves, as the original instruction order
  // suggests, made every step of the fade briefly show a torn palette
  // (indices 0-127 already at the new brightness, 128-255 still at the
  // old one) for one whole frame. Barely visible with sub_251EF's 101 fine
  // (1%) steps, but glaring with sub_2518F's 11 coarse (10%) steps - this
  // is the "blinks oddly" artifact. Fix: write all 256 entries first, THEN
  // do both retrace-wait/present calls, so every visible frame shows a
  // fully consistent palette (the second present is a harmless repeat,
  // kept only to preserve the original's per-step pacing/duration).
  for ( int index = 0; index < 128; ++index )
  {
    ++v2; // skip the [flag] byte - same 4-byte [flag,R,G,B] layout as byte_1BB358
    unsigned int r = (scale * *v2++) / 100;
    unsigned int g = (scale * *v2++) / 100;
    unsigned int b = (scale * *v2++) / 100;
    PortVga_SetPaletteEntry(index,
                            (r << 2) | (r >> 4),
                            (g << 2) | (g >> 4),
                            (b << 2) | (b >> 4));
  }
  for ( int index = 128; index < 256; ++index )
  {
    ++v2;
    unsigned int r = (scale * *v2++) / 100;
    unsigned int g = (scale * *v2++) / 100;
    unsigned int b = (scale * *v2++) / 100;
    PortVga_SetPaletteEntry(index,
                            (r << 2) | (r >> 4),
                            (g << 2) | (g >> 4),
                            (b << 2) | (b >> 4));
  }
  WaitVsync_132B41();
  WaitVsyncIfNeeded_132B27();

  _BYTE *v18 = (_BYTE *)dword_1BB880;
  for ( int i = 0; i < 256; ++i )
  {
    *v18 = 1;
    v18 += 4;
  }
  return a1;
}
// 184608: using guessed type int dword_184608;
// 1BB880: using guessed type int dword_1BB880;


//----- (00132F27) --------------------------------------------------------
char sub_132F27( int a1, int a2, int a3, int a4)
{
  char result; // al

  word_18462A = a1;
  word_184612 = a2;
  word_184616 = a3;
  word_184614 = a4;
  /* 132F44: out 3C8h / 3 x out 3C9h - one DAC entry; the ports are no-ops in the port,
     so through the palette bridge (6-bit DAC -> 8 bit, as SetDacPalette_132AF8) */
  {
    unsigned int r = (uint8_t)word_184612 & 0x3F, g = (uint8_t)word_184616 & 0x3F, b = (uint8_t)word_184614 & 0x3F;
    PortVga_SetPaletteEntry((uint8_t)a1, (r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4));
  }
  result = word_184614;
  return result;
}
// 184612: using guessed type int16_t word_184612;
// 184614: using guessed type int16_t word_184614;
// 184616: using guessed type int16_t word_184616;
// 18462A: using guessed type int16_t word_18462A;


