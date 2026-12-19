#include <stdarg.h>
#include "orion_common.h"

/* FLIC pictures, clipping (0x12A478 - 0x12C117) */

//----- (0012A478) --------------------------------------------------------

int FlicDraw_12A478( int a1, int a2, int a3)
{
  int v3; // edx
  int result; // eax
  int64_t v5; // [esp+0h] [ebp-38h]
  char *v6; // [esp+8h] [ebp-30h]
  int v7; // [esp+14h] [ebp-24h]
  int *v8; // [esp+20h] [ebp-18h]
  int16_t v11; // [esp+30h] [ebp-8h]
  int16_t v12; // [esp+34h] [ebp-4h]

  // PORT (wave 24, defensive guard - see sub_12B726 for the matching one):
  // the original never checks a3 for NULL either, but this port's window-
  // slot init leaves some slots' resource pointer at 0 - root cause not yet
  // found, see PROGRESS.md wave 24.
  // PORT (vlna 26 pokr. 37): merime, jak casto se blit zahodi kvuli
  // nulovemu ukazateli na zdroj - podezreni, ze prave tak mizi pozadi menu
  // (vykresli se cele, pak uz jen text). Zapina REORION2_BLIT_STATS=1.
  {
    static int s_on = -1, s_null = 0, s_ok = 0;
    if ( s_on < 0 ) { const char *e = getenv("REORION2_BLIT_STATS"); s_on = (e && *e != '0') ? 1 : 0; }
    if ( s_on )
    {
      if ( a3 ) ++s_ok; else ++s_null;
      if ( ((s_ok + s_null) % 500) == 0 )
        PortDebug_Checkpoint("blit.null_vs_ok", (s_null << 16) | (s_ok & 0xFFFF));
      // Kdo nulovy zdroj posila - navratova adresa identifikuje volajiciho.
      if ( !a3 )
      {
        static int s_shown = 0;
        if ( s_shown < 6 )
        {
          ++s_shown;
          PortDebug_Symbolize("blit.NULL_volajici", _ReturnAddress());
          PortDebug_Checkpoint("blit.NULL_xy", (a1 << 16) | (a2 & 0xFFFF));
        }
      }
    }
  }
  if ( !a3 )
    return 0;
  // PORT (vlna 26 pokr. 55): SOURADNICE JSOU 16BITOVE. V asm se `a1`/`a2`
  // (var_10/var_C) pouzivaji VYHRADNE pres dolni slovo - orezove testy delaji
  // `cmp ax, word ptr ...` a vsech ~30 dalsich pouziti je
  // `movsx edx, word ptr [ebp+var_C]`. Dekompilat z nich udelal plnohodnotne
  // 32bitove `int`.
  // Volajici pritom bezne predava hodnotu, ktera ma v horni pulce zbytek
  // predchoziho vypoctu - rolovani titulku v hlavnim menu (`sub_81147`) dela
  //     v0 = (422 - dword_19C078) / 14;  LOWORD(v0) = dword_19C078;  v13 = v0;
  // takze uz po prvnich 14 odrolovanych pixelech je horni pulka nenulova,
  // `a2 > clip` vyjde true a blit se ZAHODI. Presne proto se titulky po
  // chvilce prestaly kreslit.
  // Orez tady je ekvivalent toho `movsx` a plati pro celou funkci naraz.
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  v7 = 0;
  curFlic_1BC2A8 = a3;
  v12 = *(_WORD *)a3 + a1 - 1;
  v11 = *(_WORD *)(a3 + 2) + a2 - 1;
  if ( (*(_BYTE *)(a3 + 11) & 0x10) != 0 )
    sub_12AE00();
  v3 = curFlic_1BC2A8;
  v8 = (int *)(curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16)));
  if ( clippingEnabled_1845D8 )
  {
    if ( a1 > (int16_t)dword_1BBA4E
      || a2 > (int16_t)dword_1BBA52
      || v12 < SHIWORD(dword_1BBA4A)
      || v11 < SHIWORD(dword_1BBA4E) )
    {
      { static int n = 0; if ( n++ < 8 ) {
          PortDebug_Checkpoint("blit.orez_zahozen_x", a1);
          PortDebug_Checkpoint("blit.orez_zahozen_y", a2);
          PortDebug_Checkpoint("blit.orez_prava", (int16_t)dword_1BBA4E);
          PortDebug_Checkpoint("blit.orez_dolni", (int16_t)dword_1BBA52);
          PortDebug_Checkpoint("blit.orez_leva", SHIWORD(dword_1BBA4A));
          PortDebug_Checkpoint("blit.orez_horni", SHIWORD(dword_1BBA4E)); } }
      goto LABEL_57;
    }
    if ( a1 < SHIWORD(dword_1BBA4A)
      || a2 < SHIWORD(dword_1BBA4E)
      || v12 > (int16_t)dword_1BBA4E
      || v11 > (int16_t)dword_1BBA52 )
    {
      v7 = 1;
    }
  }
  if ( v7 )
  {
    if ( word_1845DA )
    {
      if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 3) == 0 )
        sub_148F57(a1, a2, (int)v8);
    }
    else
    {
      if ( dword_1BBA28 >= 2 )
      {
        v3 = a2;
        sub_138CEE(a1, a2, v12, v11);
      }
      switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
      {
        case 0:
          if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
            sub_148C33(a1, a2, v8);
          else
            sub_1489F4(a1, a2, v8);
          break;
        case 1:
          if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
            sub_1487E0(a1, a2, v8);
          else
            sub_14861D(a1, a2, (char *)v8);
          break;
        case 2:
          ExitWithMessage_126487(aScreenBackgrou_0, v3);
        case 3:
          ExitWithMessage_126487(aRefreshMaskCan, v3);
        default:
          break;
      }
    }
  }
  else
  {
    if ( dword_1BBA28 >= 2 )
    {
      result = curFlic_1BC2A8;
      if ( !*(_WORD *)curFlic_1BC2A8 )
        return result;
      result = curFlic_1BC2A8;
      if ( !*(_WORD *)(curFlic_1BC2A8 + 2) )
        return result;
      v3 = a2;
      sub_138CEE(a1, a2, *(int16_t *)curFlic_1BC2A8 + a1 - 1, a2 + (*(int *)curFlic_1BC2A8 >> 16) - 1);
    }
    if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
    {
      switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
      {
        case 0:
          sub_12ACA4(a1, a2, (int)v8);
          break;
        case 1:
          sub_12AEC0(a1, a2, (int)v8);
          break;
        case 2:
          if ( dword_1BBA42 >> 16 == 1 )
            sub_12B501((int)v8);
          else
            sub_12B3E0((int)v8);
          if ( dword_1BBA28 >= 2 )
            sub_138CEE(0, 0, 639, 479);
          break;
        case 3:
          ExitWithMessage_126487(aRefreshMaskCan, v3);
        default:
          break;
      }
    }
    else
    {
      LOBYTE(v6) = *(_BYTE *)(curFlic_1BC2A8 + 11) & 3;
      switch ( (char)v6 )
      {
        case 0:
          sub_14852C((int16_t)a1, (int16_t)a2, (int)(intptr_t)v8); // wave 20: args from original asm
          break;
        case 1:
          sub_1485B3((int16_t)a1, (int16_t)a2, (char *)v8); // wave 20
          break;
        case 2:
          if ( dword_1BBA42 >> 16 == 1 )
            sub_12B2D9((int)v8);
          else
            sub_12AFCC((int)v8);
          if ( dword_1BBA28 >= 2 )
            sub_138CEE(0, 0, 639, 479);
          break;
        case 3:
          ExitWithMessage_126487(aRefreshMaskCan, v3);
        default:
          break;
      }
    }
  }
LABEL_57:
  ++*(_WORD *)(curFlic_1BC2A8 + 4);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x20) != 0 )
  {
    result = curFlic_1BC2A8;
    if ( *(uint8_t *)(curFlic_1BC2A8 + 8) < *(int16_t *)(curFlic_1BC2A8 + 4) )
    {
      if ( *(int *)(curFlic_1BC2A8 + 2) >> 16 == *(uint8_t *)(curFlic_1BC2A8 + 8) + 1 )
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
      }
      else
      {
        result = curFlic_1BC2A8;
        if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
        {
          result = curFlic_1BC2A8;
          *(_WORD *)(curFlic_1BC2A8 + 4) = *(_WORD *)(curFlic_1BC2A8 + 6) - 1;
        }
      }
    }
  }
  else
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      result = curFlic_1BC2A8;
      *(_WORD *)(curFlic_1BC2A8 + 4) = *(uint8_t *)(curFlic_1BC2A8 + 8);
    }
  }
  return result;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1845DA: using guessed type int16_t word_1845DA;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012A914) --------------------------------------------------------
int sub_12A914( int a1, int a2, int a3)
{
  int result; // eax
  int16_t v4; // ax
  int v5; // ebx
  int v6; // [esp+0h] [ebp-60h]
  int v8; // [esp+14h] [ebp-4Ch]
  int v9; // [esp+1Ch] [ebp-44h]
  int v10; // [esp+20h] [ebp-40h]
  int v11; // [esp+24h] [ebp-3Ch]
  int v12; // [esp+28h] [ebp-38h]
  int v13; // [esp+2Ch] [ebp-34h]
  int v15; // [esp+40h] [ebp-20h]
  int16_t v17; // [esp+50h] [ebp-10h]
  int16_t v18; // [esp+54h] [ebp-Ch]

  v17 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v9 = *(uint16_t *)(a3 + 2);
  v11 = a1 + (v9 + a2) * HIDWORD(qword_184530);
  v8 = v11;
  v13 = 2;
  v15 = a1;
  v10 = a2 + v9;
  while ( 1 )
  {
    result = v17;
    if ( v17 <= v9 )
      break;
    v18 = *(_WORD *)(a3 + 2 * v13);
    v4 = *(_WORD *)(a3 + 2 * v13 + 2);
    v13 += 2;
    if ( v18 )
    {
      v15 += v4;
      v8 += v4;
      v12 = 2 * v13;
      v6 = v18 + v8;
      sub_138CEE(v15, v10, v15 + v18, v10);
      while ( v8 < v6 )
      {
        memcpy(v8 + backPage_1BB8FC, v12 + a3, v6 - v8);
        v5 = v6 - v8;
        memcpy(v8 + drawPage_1BB904, v12 + a3, v6 - v8);
        v12 += v6 - v8;
        v8 = v6;
        v15 += v5;
      }
      v13 += (v18 + 1) / 2;
    }
    else
    {
      v10 += v4;
      v9 += v4;
      v11 += 640 * v4;
      v8 = v11;
      v15 = a1;
    }
  }
  return result;
}
// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 184530: using guessed type int64_t qword_184530;
// 1BB8FC: using guessed type int backPage_1BB8FC;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012AAA1) --------------------------------------------------------
int sub_12AAA1( int a1, int a2, int a3)
{
  int result; // eax
  int16_t v4; // ax
  int v5; // [esp+0h] [ebp-58h]
  int v6; // [esp+4h] [ebp-54h]
  int v7; // [esp+14h] [ebp-44h]
  int v8; // [esp+1Ch] [ebp-3Ch]
  int v9; // [esp+24h] [ebp-34h]
  int v10; // [esp+28h] [ebp-30h]
  int16_t v11; // [esp+38h] [ebp-20h]
  int16_t v12; // [esp+4Ch] [ebp-Ch]
  uint8_t v13; // [esp+50h] [ebp-8h]

  v12 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v8 = *(uint16_t *)(a3 + 2);
  v9 = a1 + (v8 + a2) * HIDWORD(qword_184530);
  v7 = v9;
  v5 = 2;
  while ( 1 )
  {
    result = v12;
    if ( v12 <= v8 )
      break;
    v11 = *(_WORD *)(a3 + 2 * v5);
    v4 = *(_WORD *)(a3 + 2 * v5 + 2);
    v5 += 2;
    if ( v11 )
    {
      v7 += v4;
      v10 = 2 * v5;
      v6 = v11 + v7;
      while ( v7 < v6 )
      {
        v13 = *(_BYTE *)(v10 + a3);
        if ( v13 < 0xF0u )
          *(_BYTE *)(v7 + drawPage_1BB904) = v13;
        ++v10;
        ++v7;
      }
      v5 += (v11 + 1) / 2;
    }
    else
    {
      v8 += v4;
      v9 += 640 * v4;
      v7 = v9;
    }
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012ABCC) --------------------------------------------------------
int sub_12ABCC( int a1, int a2, int a3)
{
  int result; // eax
  int j; // [esp+0h] [ebp-38h]
  int i; // [esp+4h] [ebp-34h]
  int v6; // [esp+10h] [ebp-28h]
  int v7; // [esp+14h] [ebp-24h]
  int v8; // [esp+18h] [ebp-20h]
  int16_t v9; // [esp+28h] [ebp-10h]
  int16_t v10; // [esp+2Ch] [ebp-Ch]
  uint8_t v11; // [esp+30h] [ebp-8h]

  v10 = *(_WORD *)curFlic_1BC2A8;
  v9 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v6 = 0;
  v7 = a1 + a2 * HIDWORD(qword_184530);
  v8 = HIDWORD(qword_184530) - *(int16_t *)curFlic_1BC2A8;
  for ( i = 0; ; ++i )
  {
    result = v9;
    if ( v9 <= i )
      break;
    for ( j = 0; v10 > j; ++j )
    {
      v11 = *(_BYTE *)(v6 + a3);
      if ( v11 )
      {
        if ( v11 < 0xF0u )
          *(_BYTE *)(v7 + drawPage_1BB904) = v11;
      }
      ++v6;
      ++v7;
    }
    v7 += v8;
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012ACA4) --------------------------------------------------------
int sub_12ACA4( int a1, int a2, int a3)
{
  int result; // eax
  int16_t v4; // ax
  int v5; // [esp+0h] [ebp-58h]
  int v6; // [esp+4h] [ebp-54h]
  int v7; // [esp+14h] [ebp-44h]
  int v8; // [esp+1Ch] [ebp-3Ch]
  int v9; // [esp+24h] [ebp-34h]
  int v10; // [esp+28h] [ebp-30h]
  int16_t v11; // [esp+38h] [ebp-20h]
  int16_t v12; // [esp+4Ch] [ebp-Ch]
  uint8_t v13; // [esp+50h] [ebp-8h]

  v12 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v8 = *(uint16_t *)(a3 + 2);
  v9 = a1 + (v8 + a2) * HIDWORD(qword_184530);
  v7 = v9;
  v5 = 2;
  while ( 1 )
  {
    result = v12;
    if ( v12 <= v8 )
      break;
    v11 = *(_WORD *)(a3 + 2 * v5);
    v4 = *(_WORD *)(a3 + 2 * v5 + 2);
    v5 += 2;
    if ( v11 )
    {
      v7 += v4;
      v10 = 2 * v5;
      v6 = v11 + v7;
      while ( v7 < v6 )
      {
        v13 = *(_BYTE *)(v10 + a3);
        if ( v13 < 0xF0u )
          *(_BYTE *)(v7 + drawPage_1BB904) = v13;
        else
          *(_BYTE *)(v7 + drawPage_1BB904) = byte_1AB358[256 * v13 + *(uint8_t *)(v7 + drawPage_1BB904)];
        ++v10;
        ++v7;
      }
      v5 += (v11 + 1) / 2;
    }
    else
    {
      v8 += v4;
      v9 += 640 * v4;
      v7 = v9;
    }
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012AE00) --------------------------------------------------------
int sub_12AE00()
{
  int result; // eax
  int i; // [esp+0h] [ebp-18h]
  int v2; // [esp+4h] [ebp-14h]
  int v3; // [esp+8h] [ebp-10h]
  int v4; // [esp+14h] [ebp-4h]

  dword_1BC2A4 = 4 * (*(int *)(curFlic_1BC2A8 + 4) >> 16) + curFlic_1BC2A8 + 16;
  v2 = *(int16_t *)dword_1BC2A4;
  v3 = *(int *)dword_1BC2A4 >> 16;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= v3 )
      break;
    v4 = *(_DWORD *)(dword_1BC2A4 + 4 * i + 4);
    if ( *(_DWORD *)&byte_1BB358[4 * v2 + 4 * i] != v4 )
    {
      *(_DWORD *)&byte_1BB358[4 * v2 + 4 * i] = v4 + 1;
      byte_1BB358[4 * v2 + 4 * i] = 1;
    }
  }
  return result;
}
// 1BC2A4: using guessed type int dword_1BC2A4;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012AEC0) --------------------------------------------------------
int sub_12AEC0( int a1, int a2, int a3)
{
  int result; // eax
  int j; // [esp+0h] [ebp-38h]
  int i; // [esp+4h] [ebp-34h]
  int v6; // [esp+10h] [ebp-28h]
  int v7; // [esp+14h] [ebp-24h]
  int v8; // [esp+18h] [ebp-20h]
  int16_t v9; // [esp+28h] [ebp-10h]
  int16_t v10; // [esp+2Ch] [ebp-Ch]
  uint8_t v11; // [esp+30h] [ebp-8h]

  v10 = *(_WORD *)curFlic_1BC2A8;
  v9 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v6 = 0;
  v7 = a1 + a2 * HIDWORD(qword_184530);
  v8 = HIDWORD(qword_184530) - *(int16_t *)curFlic_1BC2A8;
  for ( i = 0; ; ++i )
  {
    result = v9;
    if ( v9 <= i )
      break;
    for ( j = 0; v10 > j; ++j )
    {
      v11 = *(_BYTE *)(v6 + a3);
      if ( v11 )
      {
        if ( v11 < 0xF0u )
          *(_BYTE *)(v7 + drawPage_1BB904) = v11;
        else
          *(_BYTE *)(v7 + drawPage_1BB904) = byte_1AB358[256 * v11 + *(uint8_t *)(v7 + drawPage_1BB904)];
      }
      ++v6;
      ++v7;
    }
    v7 += v8;
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012AFCC) --------------------------------------------------------
int sub_12AFCC(int a1)
{
  int result; // eax
  int i; // [esp+4h] [ebp-24h]
  int v4; // [esp+8h] [ebp-20h]
  int v5; // [esp+Ch] [ebp-1Ch]
  int v6; // [esp+14h] [ebp-14h]
  int v7; // [esp+1Ch] [ebp-Ch]
  int v8; // [esp+20h] [ebp-8h]
  int v9; // [esp+24h] [ebp-4h]

  v4 = 0;
  result = drawPage_1BB904;
  v9 = drawPage_1BB904;
  for ( i = 0; i < 5; ++i )
  {
    v7 = *(_DWORD *)(a1 + 4 * v4);
    v8 = *(_DWORD *)(a1 + 4 * v4 + 4);
    v5 = i << 14;
    v4 += 2;
    while ( v8 || v7 )
    {
      v5 += v7;
      v6 = v8 + v4;
      while ( v4 < v6 && v5 < 0x12C00 )
        *(_DWORD *)(v9 + 4 * v5++) = *(_DWORD *)(a1 + 4 * v4++);
      v7 = *(_DWORD *)(a1 + 4 * v4);
      v8 = *(_DWORD *)(a1 + 4 * v4 + 4);
      v4 += 2;
    }
    result = i;
  }
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;


//----- (0012B0B7) --------------------------------------------------------
int sub_12B0B7( int a1, int a2, int a3)
{
  int result; // eax
  int16_t v4; // ax
  int v5; // [esp+0h] [ebp-6Ch]
  int v6; // [esp+Ch] [ebp-60h]
  int v7; // [esp+10h] [ebp-5Ch]
  int v8; // [esp+1Ch] [ebp-50h]
  int v9; // [esp+1Ch] [ebp-50h]
  int v10; // [esp+24h] [ebp-48h]
  int v11; // [esp+2Ch] [ebp-40h]
  int v12; // [esp+44h] [ebp-28h]
  int v13; // [esp+48h] [ebp-24h]
  int v14; // [esp+48h] [ebp-24h]
  int16_t v15; // [esp+58h] [ebp-14h]
  int16_t v16; // [esp+5Ch] [ebp-10h]

  v7 = 0;
  dword_1BB8A4(5 * (dword_1BBA64 >> 16));
  v15 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v10 = *(uint16_t *)(a3 + 2);
  v11 = a1 + (v10 + a2) * HIDWORD(qword_184530);
  v8 = v11;
  v5 = 2;
  v13 = a1;
  v12 = a2 + v10;
  while ( 1 )
  {
    result = v15;
    if ( v15 <= v10 )
      break;
    v16 = *(_WORD *)(a3 + 2 * v5);
    v4 = *(_WORD *)(a3 + 2 * v5 + 2);
    v5 += 2;
    if ( v16 )
    {
      v14 = v4 + v13;
      v9 = v4 + v8;
      sub_138CEE(v14, v12, v14 + v16, v12);
      v6 = v9 % (int)sub_10000;
      if ( (v9 - (__CFSHL__(v9 >> 31, 16) + (v9 >> 31 << 16))) >> 16 != v7 )
      {
        v7 = (v9 - (__CFSHL__(v9 >> 31, 16) + (v9 >> 31 << 16))) >> 16;
        v6 = v9 % (int)sub_10000;
        dword_1BB8A4(v7 + 5 * (dword_1BBA64 >> 16));
      }
      memcpy(v6 + videoPage_1BB910[0], 2 * v5 + a3, v16);
      v8 = v16 + v9;
      v13 = v16 + v14;
      v5 += (v16 + 1) / 2;
    }
    else
    {
      v12 += v4;
      v10 += v4;
      v11 += 640 * v4;
      v8 = v11;
      v13 = a1;
    }
  }
  return result;
}
// 10000: using guessed type void sub_10000();
// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 184530: using guessed type int64_t qword_184530;
// 1BB8A4: using guessed type int (*dword_1BB8A4)(_DWORD);
// 1BB910: using guessed type int videoPage_1BB910[];
// 1BBA64: using guessed type int dword_1BBA64;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012B2D9) --------------------------------------------------------
int sub_12B2D9(int a1)
{
  int result; // eax
  int i; // [esp+4h] [ebp-24h]
  int v4; // [esp+8h] [ebp-20h]
  int v5; // [esp+Ch] [ebp-1Ch]
  int v6; // [esp+14h] [ebp-14h]
  int v7; // [esp+1Ch] [ebp-Ch]
  int v8; // [esp+20h] [ebp-8h]
  int v9; // [esp+24h] [ebp-4h]

  v4 = 0;
  result = videoPage_1BB910;
  v9 = videoPage_1BB910;
  for ( i = 0; i < 5; ++i )
  {
    v7 = *(_DWORD *)(a1 + 4 * v4);
    v8 = *(_DWORD *)(a1 + 4 * v4 + 4);
    v5 = 0;
    v4 += 2;
    while ( v8 || v7 )
    {
      dword_1BB8A4(i + 5 * (dword_1BBA64 >> 16));
      while ( v8 || v7 )
      {
        v5 += v7;
        v6 = v8 + v4;
        while ( v4 < v6 )
          *(_DWORD *)(v9 + 4 * v5++) = *(_DWORD *)(a1 + 4 * v4++);
        v7 = *(_DWORD *)(a1 + 4 * v4);
        v8 = *(_DWORD *)(a1 + 4 * v4 + 4);
        v4 += 2;
      }
    }
    result = i;
  }
  return result;
}
// 1BB8A4: using guessed type int (*dword_1BB8A4)(_DWORD);
// 1BB910: using guessed type int videoPage_1BB910;
// 1BBA64: using guessed type int dword_1BBA64;


//----- (0012B3E0) --------------------------------------------------------
int sub_12B3E0(int result)
{
  int v1; // [esp+0h] [ebp-2Ch]
  int i; // [esp+4h] [ebp-28h]
  int v3; // [esp+8h] [ebp-24h]
  int v4; // [esp+Ch] [ebp-20h]
  int v5; // [esp+14h] [ebp-18h]
  int v6; // [esp+1Ch] [ebp-10h]
  int v7; // [esp+20h] [ebp-Ch]
  uint8_t v8; // [esp+28h] [ebp-4h]

  v1 = result;
  v3 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v6 = *(uint8_t *)(v3 + v1);
    v7 = *(uint8_t *)(v3 + v1 + 1);
    v4 = i << 16;
    v3 += 2;
    if ( v7 )
    {
      while ( v7 )
      {
        v4 += v6;
        v5 = 4 * v7 + v3;
        while ( v3 < v5 )
        {
          v8 = *(_BYTE *)(v3 + v1);
          if ( v8 < 0xF0u )
            *(_BYTE *)(v4 + drawPage_1BB904) = v8;
          else
            *(_BYTE *)(v4 + drawPage_1BB904) = byte_1AB358[256 * v8 + *(uint8_t *)(v4 + drawPage_1BB904)];
          ++v4;
          ++v3;
        }
        v6 = *(uint8_t *)(v3 + v1);
        v7 = *(uint8_t *)(v3 + v1 + 1);
        v3 += 2;
      }
    }
    result = i;
  }
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;


//----- (0012B501) --------------------------------------------------------
int sub_12B501(int result)
{
  int v1; // [esp+0h] [ebp-34h]
  int i; // [esp+4h] [ebp-30h]
  int v3; // [esp+8h] [ebp-2Ch]
  int v4; // [esp+Ch] [ebp-28h]
  int v5; // [esp+14h] [ebp-20h]
  int v6; // [esp+1Ch] [ebp-18h]
  int v7; // [esp+20h] [ebp-14h]
  uint8_t v8; // [esp+30h] [ebp-4h]

  v1 = result;
  v3 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v6 = *(uint8_t *)(v3 + v1);
    v7 = *(uint8_t *)(v3 + v1 + 1);
    v4 = 0;
    v3 += 2;
    if ( v7 )
    {
      dword_1BB8A4(i + 5 * (dword_1BBA64 >> 16));
      while ( v7 )
      {
        v4 += v6;
        v5 = 4 * v7 + v3;
        while ( v3 < v5 )
        {
          v8 = *(_BYTE *)(v3 + v1);
          if ( v8 < 0xF0u )
            *(_BYTE *)(v4 + drawPage_1BB904) = v8;
          else
            *(_BYTE *)(v4 + drawPage_1BB904) = byte_1AB358[256 * v8 + *(uint8_t *)(v4 + drawPage_1BB904)];
          ++v4;
          ++v3;
        }
        v6 = *(uint8_t *)(v3 + v1);
        v7 = *(uint8_t *)(v3 + v1 + 1);
        v3 += 2;
      }
    }
    result = i;
  }
  return result;
}
// 1BB8A4: using guessed type int (*dword_1BB8A4)(_DWORD);
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA64: using guessed type int dword_1BBA64;


//----- (0012B634) --------------------------------------------------------
void EnableClipping_12B634()
{
  // PORT (vlna 92): prepinac pro A/B test vlny 90. `clippingEnabled_1845D8` je
  // priznak orezavani; do vlny 90 se v portu nikdy necetl spravne, takze
  // se VSECHNY orezavaci vetve (sub_122309, sub_12B7E1, sub_12BC0B)
  // poprve rozbehly az ted. REORION2_NOCLIP=1 vrati stare chovani, aby
  // slo jednim behem rozhodnout, jestli novy pad pochazi odsud.
  static int noclip = -1;
  if ( noclip < 0 )
    noclip = PortDebug_EnvInt("REORION2_NOCLIP", 0);
  clippingEnabled_1845D8 = noclip ? 0 : 1;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;


//----- (0012B65C) --------------------------------------------------------
void DisableClipping_12B65C()
{
  clippingEnabled_1845D8 = 0;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;


//----- (0012B6D4) --------------------------------------------------------
bool sub_12B6D4(int a1)
{
  curFlic_1BC2A8 = a1;
  return (*(_BYTE *)(a1 + 11) & 4) != 0;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012B726) --------------------------------------------------------
int sub_12B726(int result)
{
  // PORT (wave 24, defensive guard - NOT a root-cause fix): the original asm
  // (Debug/diss/Orion2.exe.asm sub_12B726 @ 0x12B726) unconditionally does
  // `mov eax,[ebp+var_4]; mov word ptr [eax+4],0`, i.e. it never checks for
  // NULL either - the original relied on every fields_184480[] window-slot's
  // +44 resource-pointer field always being populated by the time
  // sub_11E718's per-slot switch reaches this call. In this port some slots
  // still reach here with that field at 0 (root cause not yet found - likely
  // an incomplete window-slot init path upstream, possibly interacting with
  // the fields_184480/unk_1B0848 array-size fix earlier in this wave). Guarding
  // here avoids the crash and lets execution proceed past this frontier;
  // the skipped slots may render incorrectly until the real init gap is
  // found - flagged as an open item, see PROGRESS.md wave 24.
  /* PORT (vlna 108): obrana z vlny 24 chytala jen NULU, jenze nenaplneny slot
     okenni tabulky nese casto smeti (zmereno 0x2100). Kazdy skutecny sprite lezi
     v herni hromade hluboko nad 64 KB, takze cokoliv pod tim je jiste vadne.
     Hlasi se jednou i s backtrace, at je ta fronta z vlny 24 porad videt. */
  if ((unsigned int)result < 0x10000u)
  {
    if (result)
    {
      static int rep = 0;
      if (!rep)
      {
        rep = 1;
        PortDebug_CrashLog("sub_12B726: sprite 0x%X - nenaplneny slot okenni tabulky", (unsigned)result);
        PortDebug_Backtrace("sprite.smeti", 5);
      }
    }
    return result;
  }
  *(_WORD *)(result + 4) = 0;
  return result;
}


//----- (0012B753) --------------------------------------------------------
int FlicSetFrame_12B753(int a1, int a2)
{
  int result; // eax
  int v4; // [esp+4h] [ebp-4h]

  v4 = a2;
  if ( g_orion150 ? (*(uint32_t *)(a1 + 4) >> 16) <= (uint32_t)a2 : *(int *)(a1 + 4) >> 16 <= a2 )   /* 1.50 12B777, 12B77C, 12B785: shr / ja */
    v4 = (g_orion150 ? (int)(*(uint32_t *)(a1 + 4) >> 16) : *(int *)(a1 + 4) >> 16) - 1;
  result = v4;
  *(_WORD *)(a1 + 4) = v4;
  return result;
}


//----- (0012B79D) --------------------------------------------------------
int FlicUnpackIfNeeded_12B79D(int a1)
{
  int result; // eax

  curFlic_1BC2A8 = a1;
  result = *(_BYTE *)(a1 + 11) & 0x10;
  if ( result )
    return sub_12AE00();
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012B7E1) --------------------------------------------------------
int sub_12B7E1(int result, int a2, _WORD *a3)
{
  int v3 = 0; // edx
  int v4 = 0; // edx
  int v5; // edx
  int v6; // [esp+8h] [ebp-24h]
  int16_t v8; // [esp+1Ch] [ebp-10h]
  int16_t v9; // [esp+20h] [ebp-Ch]
  int16_t v10; // [esp+24h] [ebp-8h]
  int v11; // [esp+28h] [ebp-4h]

  v10 = result;
  curFlic_1BC2A8 = (int)a3;
  HIWORD(v3) = HIWORD(result);
  LOWORD(v3) = *a3 + result;
  v11 = v3 - 1;
  HIWORD(v4) = HIWORD(a2);
  LOWORD(v4) = a3[1] + a2;
  v8 = v4 - 1;
  v9 = 0;
  // PORT (vlna 90): `clippingEnabled_1845D8` = priznak orezavani; v asm se cte pres
  // sousedni symbol (`off_17C5D4+2 / sar 10h`). Viz orion_part_19.c.
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( (int16_t)result > (int16_t)dword_1BBA4E )
      return result;
    result = a2;
    if ( (int16_t)a2 > (int16_t)dword_1BBA52 )
      return result;
    result = v11;
    if ( (int16_t)v11 < SHIWORD(dword_1BBA4A) )
      return result;
    result = v4 - 1;
    if ( v8 < SHIWORD(dword_1BBA4E) )
      return result;
    if ( v10 < SHIWORD(dword_1BBA4A)
      || (int16_t)a2 < SHIWORD(dword_1BBA4E)
      || (int16_t)v11 > (int16_t)dword_1BBA4E
      || v8 > (int16_t)dword_1BBA52 )
    {
      v9 = 1;
      if ( (int16_t)v11 > (int16_t)dword_1BBA4E )
        LOWORD(v11) = dword_1BBA4E;
      if ( v8 > (int16_t)dword_1BBA52 )
        v8 = dword_1BBA52;
    }
  }
  v5 = curFlic_1BC2A8;
  v6 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16) + 12);
  if ( v9 )
  {
    if ( !word_1845DA )
    {
      if ( dword_1BBA28 >= 2 )
      {
        v5 = (int16_t)a2;
        sub_138CEE(v10, (int16_t)a2, (int16_t)v11, v8);
      }
      switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
      {
        case 0:
          sub_12BC0B(v10, a2, v6);
          break;
        case 1:
          ExitWithMessage_126487(aRemapDrawNotSu_7, v5);
        case 2:
          ExitWithMessage_126487(aRemapDrawNotSu_8, v5);
        case 3:
          ExitWithMessage_126487(aRemapDrawNotSu_6, v5);
        default:
          break;
      }
    }
  }
  else
  {
    if ( dword_1BBA28 >= 2 )
    {
      v5 = (int16_t)a2;
      sub_138CEE(v10, (int16_t)a2, (int16_t)v11, v8);
    }
    switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
    {
      case 0:
        sub_12BAEB(v10, a2, v6);
        break;
      case 1:
        ExitWithMessage_126487(aRemapDrawNotSu_4, v5);
      case 2:
        ExitWithMessage_126487(aRemapDrawNotSu_5, v5);
      case 3:
        ExitWithMessage_126487(aRemapDrawNotSu_6, v5);
      default:
        break;
    }
  }
  ++*(_WORD *)(curFlic_1BC2A8 + 4);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x20) != 0 )
  {
    result = curFlic_1BC2A8;
    if ( *(uint8_t *)(curFlic_1BC2A8 + 8) < *(int16_t *)(curFlic_1BC2A8 + 4) )
    {
      if ( *(int *)(curFlic_1BC2A8 + 2) >> 16 == *(uint8_t *)(curFlic_1BC2A8 + 8) + 1 )
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
      }
      else
      {
        result = curFlic_1BC2A8;
        if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
        {
          result = curFlic_1BC2A8;
          *(_WORD *)(curFlic_1BC2A8 + 4) = *(_WORD *)(curFlic_1BC2A8 + 6) - 1;
        }
      }
    }
  }
  else
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      result = curFlic_1BC2A8;
      *(_WORD *)(curFlic_1BC2A8 + 4) = *(uint8_t *)(curFlic_1BC2A8 + 8);
    }
  }
  return result;
}
// 1845D4: using guessed type char *off_1845D4;
// 1845DA: using guessed type int16_t word_1845DA;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012BAEB) --------------------------------------------------------
int sub_12BAEB( int a1, int a2, int a3)
{
  int result; // eax
  int16_t v4; // ax
  int v5; // [esp+0h] [ebp-50h]
  int v6; // [esp+4h] [ebp-4Ch]
  int v7; // [esp+14h] [ebp-3Ch]
  int v8; // [esp+1Ch] [ebp-34h]
  int v9; // [esp+24h] [ebp-2Ch]
  int v10; // [esp+30h] [ebp-20h]
  int16_t v11; // [esp+38h] [ebp-18h]
  int16_t v12; // [esp+4Ch] [ebp-4h]

  v12 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v8 = *(uint16_t *)(a3 + 2);
  v9 = a1 + (v8 + a2) * HIDWORD(qword_184530);
  v7 = v9;
  v6 = 2;
  while ( 1 )
  {
    result = v12;
    if ( v12 <= v8 )
      break;
    v11 = *(_WORD *)(a3 + 2 * v6);
    v4 = *(_WORD *)(a3 + 2 * v6 + 2);
    v6 += 2;
    if ( v11 )
    {
      v7 += v4;
      v5 = 2 * v6;
      v10 = v11 + v7;
      while ( v7 < v10 )
      {
        *(_BYTE *)(v7 + drawPage_1BB904) = byte_1BC79C[*(uint8_t *)(v5 + a3)];
        ++v5;
        ++v7;
      }
      v6 += (v11 + 1) / 2;
    }
    else
    {
      v8 += v4;
      v9 += 640 * v4;
      v7 = v9;
    }
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012BC0B) --------------------------------------------------------
int sub_12BC0B( int a1, int a2, int a3)
{
  int16_t v3; // ax
  int result; // eax
  int16_t v5; // ax
  int v6; // [esp+0h] [ebp-74h]
  int v7; // [esp+4h] [ebp-70h]
  int v8; // [esp+Ch] [ebp-68h]
  int v9; // [esp+10h] [ebp-64h]
  int v10; // [esp+10h] [ebp-64h]
  int v11; // [esp+14h] [ebp-60h]
  int v12; // [esp+18h] [ebp-5Ch]
  int v13; // [esp+1Ch] [ebp-58h]
  int v14; // [esp+20h] [ebp-54h]
  int v15; // [esp+20h] [ebp-54h]
  int16_t v16; // [esp+40h] [ebp-34h]
  int16_t v17; // [esp+44h] [ebp-30h]
  int16_t v18; // [esp+48h] [ebp-2Ch]
  int16_t v19; // [esp+4Ch] [ebp-28h]
  int16_t v20; // [esp+50h] [ebp-24h]
  int16_t v21; // [esp+54h] [ebp-20h]
  int16_t v22; // [esp+58h] [ebp-1Ch]
  int16_t v23; // [esp+5Ch] [ebp-18h]
  int16_t v24; // [esp+60h] [ebp-14h]
  int16_t v25; // [esp+6Ch] [ebp-8h]

  v25 = *(_WORD *)curFlic_1BC2A8;
  if ( a1 < SHIWORD(dword_1BBA4A) )
  {
    v16 = HIWORD(dword_1BBA4A) - a1;
    v17 = HIWORD(dword_1BBA4A);
  }
  else
  {
    v16 = 0;
    v17 = a1;
  }
  if ( a2 < SHIWORD(dword_1BBA4E) )
  {
    v18 = HIWORD(dword_1BBA4E) - a2;
    v19 = HIWORD(dword_1BBA4E);
  }
  else
  {
    v18 = 0;
    v19 = a2;
  }
  if ( (int16_t)(v25 + a1 - 1) >= (int16_t)dword_1BBA4E )
    v20 = dword_1BBA4E - v17 + 1;
  else
    v20 = v25 + a1 - v17;
  if ( (int16_t)(*(_WORD *)(curFlic_1BC2A8 + 2) + a2 - 1) >= (int16_t)dword_1BBA52 )
    v21 = dword_1BBA52 - v19 + 1;
  else
    v21 = *(_WORD *)(curFlic_1BC2A8 + 2) + a2 - v19;
  v9 = *(uint16_t *)(a3 + 2);
  v7 = a1 + v19 * HIDWORD(qword_184530);
  v8 = v7;
  v13 = 2;
  while ( v18 > v9 )
  {
    v3 = *(_WORD *)(a3 + 2 * v13);
    if ( v3 )
      v13 += (v3 + 1) / 2;
    else
      v9 += *(uint16_t *)(a3 + 2 * v13 + 2);
    v13 += 2;
  }
  if ( v18 < v9 )
  {
    v7 += HIDWORD(qword_184530) * (v9 - v18);
    v8 = v7;
  }
  v10 = v9 - v18;
  v11 = v16 + v7;
  v6 = v20 + v16 + v7;
  while ( 1 )
  {
    result = v21;
    if ( v21 <= v10 )
      break;
    v24 = *(_WORD *)(a3 + 2 * v13);
    v5 = *(_WORD *)(a3 + 2 * v13 + 2);
    v13 += 2;
    if ( v24 )
    {
      v8 += v5;
      v12 = 2 * v13;
      v14 = v24 + v8;
      if ( v8 < v6 )
      {
        if ( v8 < v11 )
        {
          v22 = v11 - v8;
          if ( (int16_t)(v11 - v8) > v24 )
            v22 = v24;
          v12 += v22;
          v8 += v22;
        }
        v23 = v6 - v8;
        if ( v8 + (int16_t)(v6 - v8) >= v14 )
          v23 = v14 - v8;
        v15 = v23 + v8;
        while ( v8 < v15 )
        {
          *(_BYTE *)(v8 + drawPage_1BB904) = byte_1BC79C[*(uint8_t *)(v12 + a3)];
          ++v12;
          ++v8;
        }
      }
      v13 += (v24 + 1) / 2;
    }
    else
    {
      v10 += v5;
      v7 += 640 * v5;
      v8 = v7;
      v11 = v16 + v7;
      v6 = v20 + v16 + v7;
    }
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012C117) --------------------------------------------------------
int sub_12C117(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int v6; // [esp+Ch] [ebp-34h]
  int i; // [esp+10h] [ebp-30h]
  int v8; // [esp+14h] [ebp-2Ch]
  int v9; // [esp+18h] [ebp-28h]
  int v10; // [esp+20h] [ebp-20h]
  int v11; // [esp+24h] [ebp-1Ch]
  uint8_t *v12; // [esp+28h] [ebp-18h]
  int v13; // [esp+30h] [ebp-10h]

  v8 = 0;
  v11 = drawPage_1BB904;
  dword_1BD09C = (int)byte_1BC89C;
  result = sub_1380E0(a3, a4);
  for ( i = 0; i < 5; ++i )
  {
    v6 = *(_DWORD *)(a1 + 4 * v8);
    v13 = *(_DWORD *)(a1 + 4 * v8 + 4);
    v9 = i << 16;
    v8 += 2;
    while ( v13 || v6 )
    {
      v9 += 4 * v6;
      v10 = v13 + v8;
      while ( v8 < v10 && v9 < 307200 )
      {
        v12 = (uint8_t *)(4 * v8 + a1);
        *(_BYTE *)(v9 + v11) = a2 + *(_BYTE *)(*v12 + dword_1BD09C);
        *(_BYTE *)(v9 + v11 + 1) = a2 + *(_BYTE *)(v12[1] + dword_1BD09C);
        *(_BYTE *)(v9 + v11 + 2) = a2 + *(_BYTE *)(dword_1BD09C + v12[2]);
        *(_BYTE *)(v9 + v11 + 3) = a2 + *(_BYTE *)(dword_1BD09C + v12[3]);
        v9 += 4;
        ++v8;
      }
      v6 = *(_DWORD *)(a1 + 4 * v8);
      v13 = *(_DWORD *)(a1 + 4 * v8 + 4);
      v8 += 2;
    }
    result = i;
  }
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;
// 1BD09C: using guessed type int dword_1BD09C;


