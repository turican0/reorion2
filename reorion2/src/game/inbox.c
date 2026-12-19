#include <stdarg.h>
#include "orion_common.h"

/* minimap, inbox (0x90C4F - 0x91F14) */

//----- (00090C4F) --------------------------------------------------------
void DrawGalaxyMinimap_90C4F(
        int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
        int a9, int a10, int a11, int a12)
{
  int i; // eax
  char v13; // dl
  int16_t v14; // bx
  int16_t v15; // di
  int16_t v16; // ax
  int j; // eax
  int16_t v18; // dx
  char *v19; // eax
  int16_t k; // cx
  int v21; // ebx
  int v22; // eax
  int v23; // eax
  int v24; // edx
  int v25; // eax
  int v26; // ebx
  int16_t v27; // dx
  int16_t v28; // ax
  int16_t v29; // ax
  int v30 = a12; // [ebp-44h] - wave 184: 90C55 push eax (flag tested at 90CDF)
  _BYTE v31[8]; // [esp+4h] [ebp-40h] BYREF
  int v32; // [esp+Ch] [ebp-38h]
  int v33; // [esp+10h] [ebp-34h]
  int v34; // [esp+14h] [ebp-30h]
  int v35; // [esp+18h] [ebp-2Ch]
  int v36; // [esp+1Ch] [ebp-28h]
  int v37; // [esp+20h] [ebp-24h]
  int v38; // [esp+24h] [ebp-20h]
  int v39; // [esp+28h] [ebp-1Ch]
  int v40; // [esp+2Ch] [ebp-18h]
  int v41; // [esp+30h] [ebp-14h]
  int v42; // [esp+34h] [ebp-10h]
  int v43; // [esp+38h] [ebp-Ch]
  int v44; // [esp+3Ch] [ebp-8h]
  int v45; // [esp+40h] [ebp-4h]

  a11 = (int16_t)a11;   /* wave 185: the stack word arg_18 is read as a word */
  a12 = (int16_t)a12;   /* wave 185: the stack word arg_1C is read as a word */
  v45 = a1;
  v41 = 1000;
  for ( i = 2; i < 8; v31[i - 1] = v13 + 100 )
    v13 = i++;
  v45 += a9;
  v14 = a4;
  v36 = 506 * v41 / a4;
  v15 = a8 + a2;
  v34 = 400 * v41 / a5;
  if ( a11 == 1 )
    goto LABEL_61;
  if ( a11 > -1 )
  {
    if ( byte_182ACE )
    {
      v16 = a5;
    }
    else
    {
      v14 = word_192FFE;
      v16 = word_192FFC;
    }
    if ( a10 != 4 )
    {
      if ( v30 && !byte_182ACE )
      {
        for ( j = 0; j < 8; ++j )
        {
          if ( j )
            v31[j] = j + 100;
          else
            v31[0] = 98;
        }
        if ( !currentScreen_199A08 )
        {
          SetFontCharSpacing_120E8C(2);
          SetFontStyleShadow_120CCB(3, (int)v31);
          SetFontEffectColors_120DED(98, 101);
          v18 = v45;
          v19 = GetHString_7A990(0xF3u);
          PrintCentered_1210FD(v15 + 87, v18 + 13, (int)v19);
          ResetFontCharSpacing_8FE2E();
        }
      }
      else
      {
        v38 = (int16_t)(v45 + v16);
        v39 = (int16_t)(v15 + v14);
        v42 = (int16_t)v45;
        v40 = v15;
        SetWindow_128AB6(v15, v45, v15 + v14, v38);
        EnableClipping_12B634();
        if ( currentScreen_199A08 != 6 && !byte_182ACE )
          Fill_128C32(v40, v42, v39, v38, 0);
        DisableClipping_12B65C();
        ResetWindow_128BE7();
      }
    }
  }
  v35 = (int16_t)(a7 + v45 + a5);
  SetWindow_128AB6(v15 + a6, a7 + v45, v15 + a6 + a4, v35);
  EnableClipping_12B634();
  for ( k = 0; ; ++k )
  {
    if ( k >= numStars_19999A )
    {
      DisableClipping_12B65C();
      ResetWindow_128BE7();
      if ( (uint16_t)currentScreen_199A08 >= 4u )
      {
        if ( (uint16_t)currentScreen_199A08 <= 4u )
        {
          if ( selectedStar_199960 > -1 )
            sub_909AF();
        }
        else if ( currentScreen_199A08 == 29 )
        {
          sub_909FA(a6, a7, v36, v34);
        }
      }
LABEL_61:
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9036B je epilog funkce */
    }
    v21 = 113 * k + ((uint8_t*)stars_19306C);
    v22 = v41 * *(int16_t *)(v21 + 15);
    v35 = mapScaleMax_1999A0;
    v33 = v22 / mapScaleMax_1999A0;
    v32 = v41 * *(int16_t *)(v21 + 17) / mapScaleMax_1999A0;
    v37 = 10 * v33 / v36 + v15 + a6;
    v35 = a7 + (int16_t)v45;
    v23 = 10 * v32 / v34;
    v24 = v23 + v35;
    LOWORD(v23) = *(char *)(v21 + 20);
    v43 = v24;
    v44 = v23;
    if ( *(_BYTE *)(v21 + 22) == 6 && byte_182ACE )
    {
      a3 = 9;
      goto LABEL_35;
    }
    v25 = ((uint8_t*)stars_19306C) + 113 * k;
    if ( *(_BYTE *)(v25 + 22) == 6 )
    {
      a3 = 10;
      goto LABEL_35;
    }
    if ( !g_orion150 && *(_BYTE *)(v25 + 22) == 5 )   /* 1.50 90EB0: nop */
      goto LABEL_34;
    if ( (int16_t)v44 > -1 && (int16_t)v44 < 8 )
    {
      a3 = players_197F98[*(char *)(v25 + 20)].color;
      goto LABEL_35;
    }
    if ( IsStarExploredBy_79E32(currentPlayer_19999C, k) || (unsigned int)(int16_t)v44 >= 0xFFFFFFFE )
LABEL_34:
      a3 = 8;
LABEL_35:
    if ( a10 )
    {
      switch ( a10 )
      {
        case 1:
        case 4:
          sub_12B726(dword_1932E0[a3]);
          v27 = v43 - 2;
          v28 = v37 - 2;
          v26 = dword_1932E0[a3];
          break;
        case 2:
          if ( word_1999BC < 1000 )
            v29 = word_1999BC;
          else
            v29 = word_1999BC - 1000;
          if ( k == v29 )
          {
            FlicSetFrame_12B753(dword_197588[a3], (uint8_t)byte_199F29);
            byte_199F29 = ((uint8_t)byte_199F29 + 1) % *(int16_t *)(dword_197588[a3] + 6);
          }
          else
          {
            sub_12B726(dword_197588[a3]);
          }
          v26 = dword_197588[a3];
          v27 = v43 - 2;
          v28 = v37 - 2;
          break;
        case 3:
          if ( k != selectedStar_199960 )
            sub_12B726(dword_190688[a3]);
          v26 = dword_190688[a3];
          v27 = v43 - 1;
          v28 = v37 - 1;
          break;
        default:
          continue;
      }
    }
    else
    {
      v26 = dword_197490[a3];
      v27 = v43 - 1;
      v28 = v37 - 1;
    }
    FlicDraw_12A478(v28, v27, v26);
  }
}
// 182ACE: using guessed type char byte_182ACE;
// 190688: using guessed type int dword_190688[10];
// 192FFC: using guessed type int16_t word_192FFC;
// 192FFE: using guessed type int16_t word_192FFE;
// 19306C: using guessed type int stars_19306C;
// 1932E0: using guessed type int dword_1932E0[11];
// 197490: using guessed type int dword_197490[62];
// 197588: using guessed type int dword_197588[11];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199960: using guessed type int16_t selectedStar_199960;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999BC: using guessed type int16_t word_1999BC;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F29: using guessed type char byte_199F29;


//----- (00091099) --------------------------------------------------------
void sub_91099( int a1)
{
  int v1; // ebx
  int v2; // eax
  int16_t v3; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  v2 = 14 * a1;
  if ( word_192FDE[v2] > word_1992C0[v1] )
  {
    if ( byte_19D32F )
    {
      byte_19D32F = 0;
    }
    else
    {
      v3 = word_192FDC[v2];
      if ( v3 )
      {
        if ( (uint16_t)v3 <= 1u )
        {
          DrawGalaxyMinimap_90C4F(
            word_192FE6[v2],
            word_192FE4[v2],
            word_192FE4[v2],
            word_19995A,
            word_199970,
            8,
            38,
            word_192FF4[v2],
            word_192FF6[v2],
            0,
            0,
            *(int *)((char *)&dword_193070 + 20 * v1));   /* wave 184: 91137 eax = dword_18B070[ebx*14h] */
        }
        else if ( v3 == 2 )
        {
          sub_70875();
        }
      }
      else
      {
        ShowStarSystemPanel_A4FBE(v2 * 2, 0, v1);
      }
    }
  }
}
// 192FDC: using guessed type int16_t word_192FDC[];
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FF4: using guessed type int16_t word_192FF4[];
// 192FF6: using guessed type int16_t word_192FF6[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 19995A: using guessed type int16_t word_19995A;
// 199970: using guessed type int16_t word_199970;
// 19D32F: using guessed type char byte_19D32F;


//----- (00091151) --------------------------------------------------------
_WORD *sub_91151( int a1, int a2, int a3, int a4, int a5, _WORD *a6, _WORD *a7)
{
  int v7; // eax
  int16_t v8; // si
  _WORD *result; // eax
  int v10; // [esp+4h] [ebp-8h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v7 = 6 * a1;
  v10 = word_1906CA[v7] - 21;
  v8 = (1000 * a4 / 506 + 1) * (word_1906C8[v7] - 21) / 1000 + a2;
  result = a7;
  *a6 = v8;
  *a7 = (1000 * a5 / 400 + 1) * v10 / 1000 + a3;
  return result;
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];


//----- (000911D5) --------------------------------------------------------
int sub_911D5( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
        _WORD *a9,
        _WORD *a10)
{
  int v10; // ebx
  int v11; // esi
  int v12; // ecx
  int v13; // ebx
  int v14; // ebx
  int result; // eax
  int v16; // [esp+0h] [ebp-Ch]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a8 = (int16_t)a8;   /* wave 185: the stack word arg_C is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  /* PORT (vlna 100): ZACHRANNA BRZDA, ne oprava. `506000 / a4` a
     `400000 / a5` v originale nikdy nedeli nulou, protoze `sub_77048` dostava
     ctyri REGISTROVE argumenty (asm 0x94D63: eax=132h, edx=0EBh, ebx=13Eh,
     ecx=0A9h) - jenze `sub_77048` si zbytek argumentu cte z RAMCE VOLAJICIHO
     (offsety arg_46..arg_6E, tedy nad navratovou adresou), coz dekompilat
     prevedl na neinicializovane pole `v33[25]`. Dokud se ta konvence
     nezrekonstruuje, obrazovka FLEETS by padala na deleni nulou; radeji
     nevykreslime nic a jednou to nahlasime. Viz PROGRESS.md vlna 100. */
  if ( !a4 || !a5 )
  {
    static int reported = 0;
    if ( !reported )
    {
      reported = 1;
      PortDebug_CrashLog("sub_911D5: nulovy delitel (a4=%d, a5=%d) - viz vlna 100", a4, a5);
      PortDebug_Symbolize("sub_911D5.volajici", _ReturnAddress());
    }
    return 0;
  }
  v16 = 506000 / a4 + 1;
  v10 = 113 * a1 + ((uint8_t*)stars_19306C);
  v11 = 1000 * *(int16_t *)(v10 + 15) / mapScaleMax_1999A0;
  v12 = 1000 * *(int16_t *)(v10 + 17) / mapScaleMax_1999A0;
  if ( a8 )
    v13 = 6;
  else
    v13 = 4;
  v14 = v13 / 2;
  *a9 = 10 * v11 / v16 + a2 + a6 - v14;
  result = a7 + a3 + 10 * v12 / (0x61A80 / a5 + 1) - v14;
  *a10 = result;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (0009128C) --------------------------------------------------------
void sub_9128C( int a1)
{
  int16_t v2; // bx
  int16_t i; // ax
  int v4; // edx
  int16_t v5; // ax
  int16_t v6; // bx
  int16_t v7; // cx
  int16_t j; // dx
  int16_t v9; // si
  int v10; // edx
  int v11; // eax
  int16_t v12; // bx
  _WORD v13[6]; // [esp+0h] [ebp-Ch] BYREF

  memset(v13, 0, 10);
  v2 = -1;
  for ( i = 0; ; ++i )
  {
    if ( i >= 5 )
      goto LABEL_6;
    if ( a1 == word_1992E8[i] )
      break;
  }
  v2 = i;
LABEL_6:
  v4 = v2;
  v5 = word_1992E8[v2];
  v6 = 1;
  v13[0] = v5;
  word_1992E8[v4] = -1;
  while ( 1 )
  {
    v7 = 0;
    for ( j = 0; j < 5 && !v7; ++j )
    {
      if ( word_1992E8[j] != -1 )
      {
        v9 = word_1992E8[j];
        word_1992E8[j] = -1;
        v13[v6] = v9;
        v7 = 1;
      }
    }
    if ( ++v6 >= 5 )
    {
      v10 = 0;
      do
      {
        v11 = (int16_t)v10;
        v12 = v13[(int16_t)v10++];
        word_1992E8[v11] = v12;
      }
      while ( (int16_t)v10 < 5 );
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x905FF je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (00091349) --------------------------------------------------------
int16_t sub_91349( int a1, int a2, int a3)
{
  int16_t v4; // cx
  int16_t v5; // si
  int16_t v6; // ax
  int v7; // edx
  int v8 = 0; // eax
  int16_t v9; // ax
  int v10; // edx
  int16_t v11; // ax
  int v12; // edx
  int16_t v14; // [esp+Ch] [ebp-8h]
  int16_t v15; // [esp+Ch] [ebp-8h]
  int16_t v16; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a1 == 2 )
  {
    a3 = 28;
    byte_199BC7 = byte_199F32 == 2;
  }
  else if ( !a1 )
  {
    a3 = 43;
  }
  if ( a1 == 2 )
  {
    v4 = word_199BB2;
    v5 = word_199BB0;
    if ( byte_199BCA )
      byte_199BCA = 2;
  }
  else if ( word_192FDE[14 * a1] <= word_1992C0[a1] )
  {
    v4 = word_192FF0[14 * a1];
    v5 = word_192FF2[14 * a1];
  }
  else
  {
    v4 = word_192FE2[14 * a1];
    v5 = word_192FE0[14 * a1];
  }
  if ( a2 && (sub_113F8C() == word_192FEA[14 * a1] || word_192FE8[14 * a1] == 1) )
  {
    DeactivateHelpList_1196F7();
    byte_199F32 = a2;
    sub_1194F6();
    sub_1172D4();
    word_199976 = 1;
    if ( word_199964 == -1 )
    {
      word_199956 = 1;
      word_199964 = a1;
    }
    sub_1172D4();
    v6 = GetMouseX_123ABA();
    word_192FF4[14 * a1] = v6 - sub_113F32();
    v14 = GetMouseY_123AE7();
    word_192FF6[14 * a1] = v14 - sub_113F5F();
    if ( word_192FF4[14 * a1] + word_192FE4[14 * a1] < 22 )
      word_192FF4[14 * a1] = 22 - word_192FE4[14 * a1];
    if ( word_192FF4[14 * a1] + word_192FE4[14 * a1] > 526 - v4 )
      word_192FF4[14 * a1] = 527 - v4 - word_192FE4[14 * a1];
    if ( word_192FE6[14 * a1] + word_192FF6[14 * a1] < 22 )
      word_192FF6[14 * a1] = 22 - word_192FE6[14 * a1];
    if ( a2 != 2 || a1 )
    {
      v7 = 14 * a1;
      LOWORD(v8) = v5;
      if ( word_192FE6[v7] + word_192FF6[v7] > 420 - v5 )
      {
        LOWORD(v8) = 421 - v5 - word_192FE6[14 * a1];
        goto LABEL_28;
      }
    }
    else
    {
      v7 = 0;
      v8 = word_192FE6[0] + word_192FF6[0] + a3;
      if ( v8 > 420 )
      {
        LOWORD(v8) = 421 - word_192FE6[0] - a3;
LABEL_28:
        word_192FF6[v7] = v8;
      }
    }
    word_192FE8[14 * a1] = 1;
    return v8;
  }
  byte_199F28 = 1;
  sub_1172FC();
  sub_6F280();
  ClearFields_11C2F0();
  sub_9086B(a1);
  word_199976 = 1;
  if ( word_192FE8[14 * a1] == 1 )
  {
    v16 = GetMouseX_123ABA();
    word_192FE4[14 * a1] += v16 - sub_113F32();
    v15 = GetMouseY_123AE7();
    v9 = sub_113F5F();
    word_199964 = -2;
    word_192FE6[14 * a1] += v15 - v9;
  }
  if ( word_192FE4[14 * a1] < 22 )
    word_192FE4[14 * a1] = 22;
  if ( word_192FE4[14 * a1] > 526 - v4 )
    word_192FE4[14 * a1] = 527 - v4;
  if ( word_192FE6[14 * a1] < 22 )
    word_192FE6[14 * a1] = 22;
  if ( byte_199F32 != 2 || a1 )
  {
    v10 = 14 * a1;
    if ( word_192FE6[v10] > 420 - v5 )
    {
      v11 = 421 - v5;
      goto LABEL_44;
    }
  }
  else
  {
    v10 = 0;
    if ( word_192FE6[0] > 420 - a3 )
    {
      v11 = 421 - a3;
LABEL_44:
      word_192FE6[v10] = v11;
    }
  }
  v12 = 14 * a1;
  word_192FF4[v12] = 0;
  word_192FF6[v12] = 0;
  word_192FE8[v12] = 0;
  sub_9128C(a1);
  if ( a1 == 2 )
  {
    word_199BAC = word_19301C;
    word_199BAE = word_19301E;
  }
  byte_199F28 = 1;
  LOWORD(v8) = sub_6F280();
  return v8;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FE8: using guessed type int16_t word_192FE8[];
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FF0: using guessed type int16_t word_192FF0[];
// 192FF2: using guessed type int16_t word_192FF2[];
// 192FF4: using guessed type int16_t word_192FF4[];
// 192FF6: using guessed type int16_t word_192FF6[];
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 1992C0: using guessed type int16_t word_1992C0[];
// 199956: using guessed type int16_t word_199956;
// 199964: using guessed type int16_t word_199964;
// 199976: using guessed type int16_t word_199976;
// 199BAC: using guessed type int16_t word_199BAC;
// 199BAE: using guessed type int16_t word_199BAE;
// 199BB0: using guessed type int16_t word_199BB0;
// 199BB2: using guessed type int16_t word_199BB2;
// 199BC7: using guessed type char byte_199BC7;
// 199BCA: using guessed type char byte_199BCA;
// 199F28: using guessed type char byte_199F28;
// 199F32: using guessed type char byte_199F32;


//----- (00091776) --------------------------------------------------------
int16_t sub_91776( int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5)
{
  int v6; // eax
  int16_t result; // ax
  int16_t v8; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v6 = 14 * a1;
  *a2 = word_192FE4[v6];
  *a3 = word_192FE6[v6];
  if ( a1 == 2 )
  {
    *a4 = word_199BB2 + *a2;
    result = word_199BBA + *a3;
    *a5 = result;
  }
  else
  {
    *a4 = word_192FE2[v6] + *a2;
    v8 = word_192FE0[v6] + *a3;
    result = (int16_t)a5;
    *a5 = v8;
  }
  return result;
}
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 199BB2: using guessed type int16_t word_199BB2;
// 199BBA: using guessed type int16_t word_199BBA;


//----- (000917DD) --------------------------------------------------------
int sub_917DD( int a1, int a2)
{
  int16_t v2; // di
  int v3; // esi
  int16_t v4; // bx
  int v6; // [esp+0h] [ebp-20h] BYREF
  int v7; // [esp+4h] [ebp-1Ch] BYREF
  int v8; // [esp+8h] [ebp-18h] BYREF
  int v9; // [esp+Ch] [ebp-14h] BYREF
  int v10; // [esp+10h] [ebp-10h] BYREF
  int v11; // [esp+14h] [ebp-Ch] BYREF
  int v12; // [esp+18h] [ebp-8h] BYREF
  int v13; // [esp+1Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a2 - 1;
  v3 = 0;
  sub_91776(a1, &v12, &v11, &v10, &v9);
  while ( v2 > -1 )
  {
    v4 = word_1992E8[v2];
    if ( word_192FDE[14 * v4] > word_1992C0[v4] )
    {
      if ( (sub_91776(v4, &v8, &v7, &v13, &v6), (int16_t)v12 >= (int16_t)v8) && (int16_t)v12 <= (int16_t)v13
        || (int16_t)v10 >= (int16_t)v8 && (int16_t)v10 <= (int16_t)v13
        || (int16_t)v8 >= (int16_t)v12 && (int16_t)v8 <= (int16_t)v10
        || (int16_t)v13 >= (int16_t)v12 && (int16_t)v13 <= (int16_t)v10 )
      {
        if ( (int16_t)v11 >= (int16_t)v7 && (int16_t)v11 <= (int16_t)v6
          || (int16_t)v9 >= (int16_t)v7 && (int16_t)v9 <= (int16_t)v6
          || (int16_t)v7 >= (int16_t)v11 && (int16_t)v7 <= (int16_t)v9
          || (int16_t)v6 >= (int16_t)v11 && (int16_t)v6 <= (int16_t)v9 )
        {
          v3 = 1;
        }
      }
    }
    --v2;
  }
  return v3;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (000918D5) --------------------------------------------------------
_BOOL2 sub_918D5( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return word_192FDE[14 * a1] > word_1992C0[a1];
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 1992C0: using guessed type int16_t word_1992C0[];


//----- (000918F4) --------------------------------------------------------
int sub_918F4( int a1)
{
  int v2; // ebx
  int16_t i; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    if ( i != a1 && sub_918D5(i) )
      ++v2;
  }
  return v2;
}


//----- (0009191D) --------------------------------------------------------
int sub_9191D()
{
  int16_t i; // dx
  int result; // eax

  for ( i = 0; i < 5; ++i )
  {
    result = 3 * i;
    if ( *(int16_t *)((char *)&word_199BCD + result) != -1000 )
    {
      word_192FDE[14 * i] = *(int16_t *)((char *)&word_199BCD + 3 * i);
      if ( byte_199BCF[3 * i] )
      {
        if ( i )
        {
          if ( i == 2 && !sub_780D3() )
            ResetMapFields_91A40();
        }
        else
        {
          sub_A3FE6(word_192FDE[0]);
        }
      }
      result = 3 * i;
      byte_199BCF[result] = 0;
      *(int16_t *)((char *)&word_199BCD + result) = -1000;
    }
  }
  return result;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 199BCD: using guessed type int16_t word_199BCD;


//----- (00091999) --------------------------------------------------------
int sub_91999( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  v1 = 3 * a1;
  LOBYTE(v1) = byte_199BCF[v1];
  return nullsub_5(v1);
}
// 919A3: using guessed type int nullsub_5(_DWORD);


//----- (000919A4) --------------------------------------------------------
void sub_919A4()
{
  int16_t v0; // dx
  int v1; // eax
  _BOOL2 v2; // si
  int v3; // ebx
  int v4; // eax
  int v5; // ebx

  v0 = 0;
  while ( 1 )
  {
    v1 = 14 * v0;
    v2 = word_192FDE[v1] > word_1992C0[v0];
    v3 = 3 * v0;
    *(int16_t *)((char *)&word_199BCD + v3) = word_192FDE[v1];
    byte_199BCF[v3] = v2;
    if ( v0 || !v2 )
    {
      if ( v0 == 2 && v2 )
        ResetMapFields_91A40();
    }
    else
    {
      sub_91ABC();
    }
    v4 = 14 * v0;
    v5 = word_192FDC[v4];
    word_199ECB = -1;
    ++v0;
    word_192FDE[v4] = word_1992C0[v5];
    if ( v0 >= 5 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x905FF je epilog funkce */
  }
}
// 192FDC: using guessed type int16_t word_192FDC[];
// 192FDE: using guessed type int16_t word_192FDE[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 199BCD: using guessed type int16_t word_199BCD;
// 199ECB: using guessed type int16_t word_199ECB;


//----- (00091A40) --------------------------------------------------------
int ResetMapFields_91A40()
{
  int16_t i; // ax
  int v1; // edx
  int result; // eax

  word_193016 = word_1992C4;
  for ( i = 0; i < word_199BB8; ++i )
  {
    v1 = 9 * i;
    *(int16_t *)((char *)&word_197FC1 + v1) = -1000;
  }
  word_199982 = -1000;
  word_1999CE = -1000;
  word_193022 = -1000;
  word_193024 = -1000;
  word_199EC7 = -1;
  word_19995C = -1;
  word_1999CA = -1;
  sub_702E5();
  result = sub_6F280();
  byte_199F38 = 0;
  return result;
}
// 193016: using guessed type int16_t word_193016;
// 193022: using guessed type int16_t word_193022;
// 193024: using guessed type int16_t word_193024;
// 197FC1: using guessed type int16_t word_197FC1;
// 1992C4: using guessed type int16_t word_1992C4;
// 19995C: using guessed type int16_t word_19995C;
// 199982: using guessed type int16_t word_199982;
// 1999CA: using guessed type int16_t word_1999CA;
// 1999CE: using guessed type int16_t word_1999CE;
// 199BB8: using guessed type int16_t word_199BB8;
// 199EC7: using guessed type int16_t word_199EC7;
// 199F38: using guessed type char byte_199F38;


//----- (00091ABC) --------------------------------------------------------
int sub_91ABC()
{
  int v0; // eax
  int v1; // edx
  int result; // eax
  int v3; // edx

  word_192FDE[0] = word_1992C0[0];
  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    word_1992D4[v1] = -1000;
  }
  while ( (int16_t)v0 < 5 );
  result = 0;
  do
  {
    v3 = 6 * (int16_t)result++;
    word_1931C0[v3] = -1000;
  }
  while ( (int16_t)result < 8 );
  word_192FEA[0] = -1000;
  word_192FEC[0] = -1000;
  return result;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEC: using guessed type int16_t word_192FEC;
// 1931C0: using guessed type int16_t word_1931C0[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992D4: using guessed type int16_t word_1992D4[10];


//----- (00091B0B) --------------------------------------------------------
char sub_91B0B()
{
  int16_t v0; // si
  int16_t v1; // bx
  char v2; // dl
  int16_t v4; // [esp+8h] [ebp-8h]

  v0 = GetMouseX_123ABA();
  v1 = GetMouseY_123AE7();
  v2 = 0;
  if ( word_193018 + word_19301E <= 421 )
    v4 = word_193018 + word_19301E;
  else
    v4 = 421;
  if ( v0 >= word_19301C && v0 <= (int16_t)(word_19301C + word_19301A) && v1 >= word_19301E && v1 <= v4 )
    return 1;
  return v2;
}
// 193018: using guessed type int16_t word_193018;
// 19301A: using guessed type int16_t word_19301A;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;


//----- (00091B89) --------------------------------------------------------
void DrawInboxScreen_91B89(int64_t a1, int a2, int16_t *a3)
{
  _DWORD *v3; // eax

  if ( word_19994C )
  {
    v3 = ReleaseBlock_1113CC(mainPool_192ED4, SHIDWORD(a1));
    a1 = InboxScreen_91BD4(v3, 0);
    word_19994C = 0;
  }
  ServiceAudioTick_FE8BE(a1, SHIDWORD(a1), a2, a3);
}
// 91BD4: using guessed type int64_t InboxScreen_91BD4(_DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;


//----- (00091BB4) --------------------------------------------------------
char sub_91BB4(char *a1, int a2, int a3, char *a4, int a5, int a6)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return sub_91F14(a1, a2, a3, a4, a5, a6, 1);
}


//----- (00091BD4) --------------------------------------------------------
int InboxScreen_91BD4(int a1, int16_t *a2)
{
  _DWORD *v2; // eax
  int v3; // ebx
  void *v4; // eax
  int v5 = 0; // edx
  int16_t v6; // dx
  int16_t v7; // bx
  uint16_t v8; // ax
  int16_t v9; // dx
  int v10; // kr00_4
  int v11; // edx
  int v12; // ebx
  int v13; // edx
  void *v14; // eax
  uint16_t v15; // ax
  uint16_t v16; // ax
  int16_t v18; // [esp+0h] [ebp-Ch]
  int16_t v19; // [esp+4h] [ebp-8h]
  int16_t v20; // [esp+8h] [ebp-4h]

  ClearFields_11C2F0();
  MarkBlock_1112EC(mainPool_192ED4, a1);
  v2 = LbxReloadNext_126B42((int)aInboxLbx, 0, mainPool_192ED4);
  HIWORD(v5) = 0;
  v3 = mainPool_192ED4;
  dword_19C334 = (int)v2;
  dword_19C330 = (int)LbxReloadNext_126B42((int)aInboxLbx, 1, mainPool_192ED4);
  SetPageOff_124D41();
  sub_119300();
  v4 = CopyOffToBack_124DEC();
  TogglePagesWithAudio_1077D((int)v4, 1, v3, a2);
  sub_124C08();
  SetPageOff_124D41();
  LOWORD(v5) = *(_WORD *)dword_19C334;
  v19 = *(_WORD *)dword_19C334;
  if ( byte_19C386 )
  {
    RemapPicture_133C9C(dword_19C334, v5);
    RemapPicture_133C9C(dword_19C330, v5);
    sub_12B7E1(word_19C391, word_19C393, (_WORD *)dword_19C334);
    sub_12B726(dword_19C330);
    sub_12B7E1(word_19C389, word_19C38B, (_WORD *)dword_19C330);
  }
  else
  {
    FlicDraw_12A478(word_19C391, word_19C393, dword_19C334);
    qmemcpy(&byte_19C340, &unk_19C338, 8u);
  }
  FitFontToWidth_8FDA1((int)byte_19C348, (int)&unk_19C338, 4, 2, 0, v19 - 54, 1);
  v6 = GetFontStyle_8F64C();
  v18 = v6;
  v20 = GetFontCharSpacing_8F645();
  if ( currentScreen_199A08 == 13 )
  {
    byte_199F34 = 20;
    v7 = 26;
    v8 = v6;
    v9 = 10;
  }
  else
  {
    byte_199F34 = 19;
    v7 = 24;
    v8 = v6;
    v9 = 12;
  }
  qmemcpy(&byte_19C340, BuildColorRamp_8E5C5(v8, v9, v7), 8u);
  if ( byte_19C386 )
    sub_120940(4, (int)&byte_19C340);
  else
    SetFontStyle_120BB5(v18, (int)&byte_19C340);
  SetFontCharSpacing_120E8C(v20);
  v10 = v19 - (int16_t)GetStringWidth_12066F((int)byte_19C348);
  v11 = word_19C384;
  v12 = word_19C391 + v10 / 2;
  v13 = (int16_t)(word_19C387 + (v11 - GetFontHeight_122259()) / 2);
  // PORT (vlna 73): `unk_19C348` je TATAZ adresa jako `byte_19C348` (v asm
  // `mov ebx, offset byte_194348`), jen ji IDA v tomhle miste pojmenovala
  // jinak. V portu to byl samostatny prazdny symbol, takze se nadpis
  // dialogu (napr. "Enter Ruler Name") nikdy nevypsal.
  Print_1212B3(v12, v13, (int)byte_19C348);
  v14 = CopyOffToBack_124DEC();
  TogglePagesWithAudio_1077D((int)v14, v13, (int)byte_19C348, (int16_t *)&byte_19C340);
  SetPageOff_124D41();
  byte_19C340[0] = 1;   /* vlna 81: asm `mov byte_194340, 1` */
  if ( byte_19C386 )
    sub_120940(3, (int)&unk_19C338);
  else
    SetFontStyle_120BB5(3, (int)&unk_19C338);
  if ( byte_19C386 )
    v15 = AddHiddenField_11438B(
            word_19C389,
            word_19C38B,
            *(_WORD *)dword_19C330 + word_19C389,
            *(_WORD *)(dword_19C330 + 2) + word_19C38B,
            &unk_179AC2,
            40);
  else
    v15 = (uint16_t)AddButtonField_1151B0(
                              word_19C389,
                              word_19C38B,
                              (int)&unk_179AC2,
                              (_WORD *)dword_19C330,
                              &unk_179AC2,
                              40);
  word_19C403 = v15;
  v16 = (uint16_t)sub_115BEA(
                            word_19C38D,
                            word_19C38F,
                            word_19C399,
                            word_19C39B,
                            (int)byte_19C39D,
                            word_19C395,
                            0,
                            0,
                            41,
                            0);
  word_1844CA = 1;
  dword_1844C6 = 0;
  word_19C401 = v16;
  HIWORD(dword_1844CE) = v16;
  strcpy(byte_1B071C, byte_19C39D);
  byte_1B3E18 = 1;
  word_19994C = 0;
  return AssignAutoFunction_1191CA((int)DrawInboxScreen_91B89, 1);
}
// 1844C6: using guessed type int dword_1844C6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F34: using guessed type char byte_199F34;
// 19C330: using guessed type int dword_19C330;
// 19C334: using guessed type int dword_19C334;
// 19C340: using guessed type char byte_19C340;
// 19C384: using guessed type int16_t word_19C384;
// 19C386: using guessed type char byte_19C386;
// 19C387: using guessed type int16_t word_19C387;
// 19C389: using guessed type int16_t word_19C389;
// 19C38B: using guessed type int16_t word_19C38B;
// 19C38D: using guessed type int16_t word_19C38D;
// 19C38F: using guessed type int16_t word_19C38F;
// 19C391: using guessed type int16_t word_19C391;
// 19C393: using guessed type int16_t word_19C393;
// 19C395: using guessed type int16_t word_19C395;
// 19C399: using guessed type int16_t word_19C399;
// 19C39B: using guessed type int16_t word_19C39B;
// 19C401: using guessed type int16_t word_19C401;
// 19C403: using guessed type int16_t word_19C403;
// 1B3E18: using guessed type char byte_1B3E18;


//----- (00091F14) --------------------------------------------------------
char sub_91F14(char *a1, int a2, int a3, char *a4, int a5, int a6, int a7)
{
  int16_t v7; // ax
  int v8; // ebx
  int v9; // edx
  char *v10; // edi
  unsigned int v11; // kr0C_4
  int v12; // ecx
  int v13; // eax
  char *v14; // edi
  int v15; // eax
  int v16; // eax
  char *v18; // [esp-4h] [ebp-80h]
  char v21[100]; // [esp+10h] [ebp-6Ch] BYREF
  int v22; // [esp+74h] [ebp-8h]
  int v23; // [esp+78h] [ebp-4h]

  a7 = (int8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  SaveHelpList_6FCAB();
  SaveAutoFunction_119226();
  sub_6FB5E();
  v23 = 0;
  v22 = 1;
  memset(&dword_19C330, 0, 215);
  if ( strlen(a1) < 0x64 )
  {
    strcpy(byte_19C39D, a1);
  }
  else
  {
    strncpy(byte_19C39D, a1, 100);
    byte_19C400 = 0;
  }
  if ( strlen(a4) < 0x3C )
  {
    strcpy(byte_19C348, a4);
  }
  else
  {
    strncpy(byte_19C348, a4, 60);
    byte_19C383 = 0;
  }
  word_19C395 = a2;
  word_19C387 = a6 + 3;
  byte_19C386 = a7;
  word_19C389 = a5 + 96;
  word_19C38B = a6 + 100;
  word_19C38D = a5 + 34;
  word_19C384 = 54;
  word_19C38F = a6 + 54;
  if ( a3 && a3 <= 205 )
    v7 = a3;
  else
    v7 = 205;
  word_19C399 = v7;
  word_19C391 = a5;
  word_19C393 = a6;
  word_19C39B = 26;
  word_19C397 = a3;
  if ( currentScreen_199A08 == 13 )
  {
    byte_199F34 = 20;
    v8 = 20;
    v9 = 0;
  }
  else
  {
    byte_199F34 = 16;
    v8 = 24;
    v9 = 12;
  }
  qmemcpy(&unk_19C338, BuildColorRamp_8E5C5(3u, v9, v8), 8u);
  v11 = strlen(byte_19C39D) + 1;
  v10 = &byte_19C39D[v11];
  v12 = v11 - 1;
  if ( v11 - 1 < 0x64 )
  {
    strcpy(v21, byte_19C39D);
    v10 = v21;
  }
  else
  {
    v8 = 100;
    v9 = (int)byte_19C39D;
    strncpy(v21, byte_19C39D, 100);
    v21[99] = 0;
  }
  v13 = InboxScreen_91BD4(v9, (int16_t *)v10);
  LOBYTE(v12) = 1;
  v14 = byte_19C39D;
  while ( !(_WORD)v23 )
  {
    v13 = GetInput_1171AB(v13, v9, v8, v12);
    v9 = v13;
    if ( (_WORD)v13 == word_19C401 )
    {
      if ( (int16_t)v22 > 0 )
        v23 = 1;
      ++v22;
    }
    if ( (v13 & 0x8000u) != 0 )
    {
      v23 = 1;
      v18 = v14;
      strcpy(v14, v21);
      v14 = v18;
      LOBYTE(v12) = 0;
    }
    if ( (_WORD)v9 == word_19C403 )
      v23 = 2;
    if ( !(_WORD)v23 )
    {
      v15 = SetPageOff_124D41();
      goto LABEL_29;
    }
    if ( (_WORD)v23 == 2 && a7 )
    {
      SetPageOff_124D41();
      FlicSetFrame_12B753(dword_19C330, 1);
      v8 = dword_19C330;
      v9 = word_19C38B;
      v15 = sub_12B7E1(word_19C389, word_19C38B, (_WORD *)dword_19C330);
LABEL_29:
      if ( word_19994C )
      {
        ReleaseBlock_1113CC(mainPool_192ED4, v9);
        v15 = InboxScreen_91BD4(v9, (int16_t *)v14);
        word_19994C = 0;
      }
      ServiceAudioTick_FE8BE(v15, v9, v8, (int16_t *)v14);
      v13 = TogglePagesWithAudio_1077D(0, v9, v8, (int16_t *)v14);
    }
  }
  TrimString_13303E((int)byte_19C39D);
  strcpy(a1, byte_19C39D);
  ReleaseBlock_1113CC(mainPool_192ED4, v9);
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  RestoreHelpList_6FCCE();
  RestoreAutoFunction_11924F();
  word_19994C = 1;
  return v12;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 139ACE: using guessed type int strncpy(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F34: using guessed type char byte_199F34;
// 19C330: using guessed type int dword_19C330;
// 19C383: using guessed type char byte_19C383;
// 19C384: using guessed type int16_t word_19C384;
// 19C386: using guessed type char byte_19C386;
// 19C387: using guessed type int16_t word_19C387;
// 19C389: using guessed type int16_t word_19C389;
// 19C38B: using guessed type int16_t word_19C38B;
// 19C38D: using guessed type int16_t word_19C38D;
// 19C38F: using guessed type int16_t word_19C38F;
// 19C391: using guessed type int16_t word_19C391;
// 19C393: using guessed type int16_t word_19C393;
// 19C395: using guessed type int16_t word_19C395;
// 19C397: using guessed type int16_t word_19C397;
// 19C399: using guessed type int16_t word_19C399;
// 19C39B: using guessed type int16_t word_19C39B;
// 19C400: using guessed type char byte_19C400;
// 19C401: using guessed type int16_t word_19C401;
// 19C403: using guessed type int16_t word_19C403;


