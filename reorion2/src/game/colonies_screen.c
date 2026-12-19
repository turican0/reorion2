#include <stdarg.h>
#include "orion_common.h"

/* colonies screen (0xC2259 - 0xC5512) */

//----- (000C2259) --------------------------------------------------------
void LoadEventNames_C2259()
{
  if ( !byte_183184 )
  {
    byte_183184 = 1;
    dword_19FA2C[0] = GetEString_CDF5C(260);
    dword_19FA30 = GetEString_CDF5C(221);
    dword_19FA34 = GetEString_CDF5C(240);
    dword_19FA38 = GetEString_CDF5C(551);
    dword_19FA3C = GetEString_CDF5C(204);
    dword_19FA40 = GetEString_CDF5C(369);
    dword_19FA44 = GetEString_CDF5C(270);
    dword_19FA48 = GetEString_CDF5C(279);
    dword_19FA4C = GetEString_CDF5C(167);
    dword_19FA50 = GetEString_CDF5C(295);
    dword_19FA54 = GetEString_CDF5C(167);
    dword_19FA58 = GetEString_CDF5C(258);
    dword_19FA5C = GetEString_CDF5C(259);
    dword_19FA60 = GetEString_CDF5C(381);
    dword_19FA64 = GetEString_CDF5C(414);
    dword_19FA68 = GetEString_CDF5C(413);
    dword_19FA6C = GetEString_CDF5C(415);
    dword_19FA70 = GetEString_CDF5C(206);
    dword_19FA74 = GetEString_CDF5C(466);
    dword_19FA78 = GetEString_CDF5C(173);
    dword_19FA7C = GetEString_CDF5C(246);
    dword_19FA80 = GetEString_CDF5C(272);
    dword_19FA84 = GetEString_CDF5C(281);
    dword_19FA88 = GetEString_CDF5C(324);
    dword_19FA8C = GetEString_CDF5C(398);
    dword_19FA90 = GetEString_CDF5C(182);
    dword_19FA94 = GetEString_CDF5C(198);
    dword_19FA98 = GetEString_CDF5C(302);
    dword_19FA9C = GetEString_CDF5C(558);
    dword_19FAA0 = GetEString_CDF5C(438);
    dword_19FAA4 = GetEString_CDF5C(417);
    dword_19FAA8 = GetEString_CDF5C(309);
    dword_19FAAC = GetEString_CDF5C(403);
    dword_19FAB0 = GetEString_CDF5C(255);
    dword_19FAB4 = GetEString_CDF5C(500);
    dword_19FAB8 = GetEString_CDF5C(390);
  }
}
// 183184: using guessed type char byte_183184;
// 19FA2C: using guessed type int dword_19FA2C;
// 19FA30: using guessed type int dword_19FA30;
// 19FA34: using guessed type int dword_19FA34;
// 19FA38: using guessed type int dword_19FA38;
// 19FA3C: using guessed type int dword_19FA3C;
// 19FA40: using guessed type int dword_19FA40;
// 19FA44: using guessed type int dword_19FA44;
// 19FA48: using guessed type int dword_19FA48;
// 19FA4C: using guessed type int dword_19FA4C;
// 19FA50: using guessed type int dword_19FA50;
// 19FA54: using guessed type int dword_19FA54;
// 19FA58: using guessed type int dword_19FA58;
// 19FA5C: using guessed type int dword_19FA5C;
// 19FA60: using guessed type int dword_19FA60;
// 19FA64: using guessed type int dword_19FA64;
// 19FA68: using guessed type int dword_19FA68;
// 19FA6C: using guessed type int dword_19FA6C;
// 19FA70: using guessed type int dword_19FA70;
// 19FA74: using guessed type int dword_19FA74;
// 19FA78: using guessed type int dword_19FA78;
// 19FA7C: using guessed type int dword_19FA7C;
// 19FA80: using guessed type int dword_19FA80;
// 19FA84: using guessed type int dword_19FA84;
// 19FA88: using guessed type int dword_19FA88;
// 19FA8C: using guessed type int dword_19FA8C;
// 19FA90: using guessed type int dword_19FA90;
// 19FA94: using guessed type int dword_19FA94;
// 19FA98: using guessed type int dword_19FA98;
// 19FA9C: using guessed type int dword_19FA9C;
// 19FAA0: using guessed type int dword_19FAA0;
// 19FAA4: using guessed type int dword_19FAA4;
// 19FAA8: using guessed type int dword_19FAA8;
// 19FAAC: using guessed type int dword_19FAAC;
// 19FAB0: using guessed type int dword_19FAB0;
// 19FAB4: using guessed type int dword_19FAB4;
// 19FAB8: using guessed type int dword_19FAB8;


//----- (000C24B1) --------------------------------------------------------
int sub_C24B1()
{
  int result; // eax
  int v1; // edx

  result = 0;
  do
  {
    v1 = (int16_t)result++;
    word_1A0534[v1] = -1;
  }
  while ( (int16_t)result < 10 );
  return result;
}
// 1A0534: using guessed type int16_t word_1A0534[9];


//----- (000C24CA) --------------------------------------------------------
int LoadColoniesScreenGraphics_C24CA()
{
  int16_t i; // cx
  int v1; // esi
  _DWORD *v2; // eax

  LoadColonyBuildingGraphics_B0A24();
  for ( i = 0; i < 21; ++i )
  {
    v1 = i;
    v2 = LbxReloadNext_126B42((int)aColsumLbx, i, mainPool_192ED4);
    dword_183106[v1] = (int)v2;
  }
  return LoadStarPictures_BB91D();
}
// 183106: using guessed type int dword_183106[];
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000C2539) --------------------------------------------------------
void DrawColoniesScrollbar_C2539()
{
  int16_t v0; // si
  int v1; // esi
  int v2; // [esp+0h] [ebp-4h]

  v0 = CountPlayerColonies_C5560(currentPlayer_19999C);
  sub_C2685(10, &word_18315A, &word_18315C);
  if ( v0 >= 10 )
  {
    v2 = 271 * word_18315A / v0 + 40;
    v1 = 271 * (word_18315A + 10) / v0 + 40;
    SetWindow_128AB6(0, 0, 639, 479);
    EnableClipping_12B634();
    Fill_128C32(621, (int16_t)v2, 626, (int16_t)v1, 229);
    DrawLine_134D2D(621, (int16_t)v2, 626, (int16_t)v2, 230);
    DrawLine_134D2D(621, (int16_t)v2, 621, (int16_t)v1, 230);
    DrawLine_134D2D(626, (int16_t)v2, 626, (int16_t)v1, 228);
    DrawLine_134D2D(621, (int16_t)v1, 626, (int16_t)v1, 228);
    PutPixel_12972D(621, 40, 80);
    PutPixel_12972D(626, 40, 80);
    PutPixel_12972D(621, 311, 80);
    PutPixel_12972D(626, 311, 80);
  }
  DisableClipping_12B65C();
}
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C2685) --------------------------------------------------------
int16_t sub_C2685( int a1, int16_t *a2, int16_t *a3)
{
  int v4 = 0; // eax
  int16_t v5; // cx
  int16_t v6; // cx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  LOWORD(v4) = CountPlayerColonies_C5560(currentPlayer_19999C);
  if ( (int16_t)v4 >= a1 )
  {
    v4 = CountPlayerColonies_C5560(currentPlayer_19999C) - a1 - *a2;
    if ( *a3 != v4 )
    {
      redrawBackground_182ACA = 1;
      v5 = CountPlayerColonies_C5560(currentPlayer_19999C) - a1;
      LOWORD(v4) = *a3;
      v6 = v5 - *a3;
      word_182ABC = -1;
      *a2 = v6;
    }
  }
  else
  {
    *a3 = -1;
    *a2 = 0;
  }
  return v4;
}
// 182ABC: using guessed type int16_t word_182ABC;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C26F4) --------------------------------------------------------
int DrawEmpireSummary_C26F4()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int16_t v6;             /* vlna 89: hodnota z +0B2h, predava se dvakrat */
  uint8_t *base;          /* vlna 89: zaznam rasy v ((uint8_t*)players_197F98) */
  char v7[200]; // [esp+0h] [ebp+7Eh] BYREF

  /* vlna 89: promenna cast argumentu obnovena z asm (poradi push = obracene
     poradi argumentu). Kazde volani predava unk_179E03, unk_179E00 a hodnotu
     z tabulky ras; druhe navic i vysledek sub_C603D. Drive tu bylo
     `(char)&unk_179E03`, tedy adresa oriznuta na jeden bajt. */
  base = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
  SetColonyFont_BB04E(2u);
  v0 = GetEString_CDF5C(118);
  FormatString_C5AC8(v7, 0, (const char *)v0, unk_179E03, unk_179E00, *(_DWORD *)(base + 0x32));
  v6 = *(int16_t *)(base + 0xB2);
  v1 = GetEString_CDF5C(106);
  FormatString_C5AC8(v7, 1, (const char *)v1, unk_179E03, unk_179E00, sub_C603D(v6), v6);
  if ( g_orion150 && *(int16_t *)(base + 0x40) )   /* 1.50 0C279B: sub_1E5006 */
  {
    int a6 = *(int16_t *)(base + 0xA6), b40 = *(int16_t *)(base + 0x40);
    v2 = GetEString_CDF5C((b40 < 10 && a6 < 1000) || (b40 < 100 && a6 < 100) ? 358 : 359);
    FormatString_C5AC8(v7, 2, (const char *)v2, unk_179E03, unk_179E00, a6, b40);
  }
  else
  {
  v2 = GetEString_CDF5C(114);
  FormatString_C5AC8(v7, 2, (const char *)v2, unk_179E03, unk_179E00, *(int16_t *)(base + 0xA6));
  }
  v3 = GetEString_CDF5C(103);
  FormatString_C5AC8(v7, 3, (const char *)v3, unk_179E03, unk_179E00, *(int16_t *)(base + 0x38));
  v4 = GetEString_CDF5C(102);
  FormatString_C5AC8(v7, 4, (const char *)v4, unk_179E03, unk_179E00, *(int16_t *)(base + 0xB0));
  if ( g_orion150 )   /* 1.50 0C2853: sub_1E4F76, research line by the mode byte 23F071 */
  {
    int mode = *Hook150_Eseg(0x23F071), val = *(int16_t *)(base + 0xAC), pct;

    if ( mode != 0 && mode != 3 )
    {
      val += *(int32_t *)(base + 0x1EB);
      if ( mode != 1 )
      {
        int cost = GetResearchFieldCost_E1E96((int)(intptr_t)base, *(uint8_t *)(base + 0x321));
        val = mode == 4 ? cost - val : 2 * cost - val;
      }
    }
    if ( mode == 3 || mode == 4 )
    {
      pct = sub_E1EF4((int)(intptr_t)base);
      if ( pct > 0 )
      {
        v5 = GetEString_CDF5C(126);
        FormatString_C5AC8(v7, 5, (const char *)v5, unk_179E03, unk_179E00, pct);
        goto LABEL_150;
      }
      if ( mode == 3 )
        val = *(int16_t *)(base + 0xAC);
    }
    v5 = GetEString_CDF5C(117);
    FormatString_C5AC8(v7, 5, (const char *)v5, unk_179E03, unk_179E00, val);
LABEL_150:
    ;
  }
  else
  {
  v5 = GetEString_CDF5C(117);
  FormatString_C5AC8(v7, 5, (const char *)v5, unk_179E03, unk_179E00, *(int16_t *)(base + 0xAC));
  }
  PrintWrappedTextAltEx_103BC4(0x208u, 0x162u, 104, (int)v7, 3);
  return SetColonyShadowFont_BAEFE();
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C28A8) --------------------------------------------------------
void sub_C28A8( int a1)
{
  int16_t v2; // si
  unsigned int v3; // eax
  unsigned int v4; // ebx
  int16_t v5; // ax
  int16_t v6; // ax
  int v7; // edx
  int16_t v8; // [esp-18h] [ebp-28h]
  char *v9; // [esp-10h] [ebp-20h]
  _WORD *v10; // [esp-Ch] [ebp-1Ch]
  int16_t *v11; // [esp-8h] [ebp-18h]
  int16_t *v12; // [esp-4h] [ebp-14h]
  int16_t v13; // [esp+8h] [ebp-8h]
  int16_t v14; // [esp+Ch] [ebp-4h]

  v14 = word_1A0534[a1];
  v2 = 0;
  v13 = 31 * a1 + 38;
  while ( 1 )
  {
    v3 = 6 * a1;
    v4 = 2 * v2;
    v12 = &word_1A04F8[v3 / 2 + v4 / 2];
    v11 = (int16_t *)((char *)&unk_1A04A8 + v3 + v4);
    v10 = (_WORD *)((char *)&unk_1A055C + v3 + v4);
    v9 = (char *)&unk_19FABC + 252 * a1 + 84 * v2;
    if ( v2 == -1 )
    {
      v5 = 101;
    }
    else if ( v2 )
    {
      if ( v2 == 1 )
        v5 = 378;
      else
        v5 = 512;
    }
    else
    {
      v5 = 236;
    }
    v8 = v5 - 10;
    if ( v2 )
    {
      if ( v2 == 1 )
      {
        v6 = 236;
      }
      else if ( v2 == 2 )
      {
        v6 = 378;
      }
      else
      {
        v6 = 512;
      }
    }
    else
    {
      v6 = 101;
    }
    v7 = v2++;
    sub_B4EF6(v14, v7, 0, v6, v13, v8, 0, (int)v9, v10, v11, v12);
    if ( v2 >= 3 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC267E je epilog funkce */
  }
}
// 1A04F8: using guessed type int16_t word_1A04F8[30];
// 1A0534: using guessed type int16_t word_1A0534[9];


//----- (000C2994) --------------------------------------------------------
int sub_C2994( int a1, int a2)
{
  int v2; // ebx
  unsigned int v3; // esi
  unsigned int v4; // eax
  int16_t v5; // ax
  int16_t v6; // ax
  int result; // eax
  int16_t v8; // [esp-18h] [ebp-24h]
  _WORD *v9; // [esp-Ch] [ebp-18h]
  int16_t *v10; // [esp-8h] [ebp-14h]
  int16_t *v11; // [esp-4h] [ebp-10h]
  int16_t v12; // [esp+0h] [ebp-Ch]
  int16_t v13; // [esp+8h] [ebp-4h]

  v12 = a1;   /* wave 181: v12 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = 6 * a1;
  v13 = word_1A0534[a1];
  v4 = 2 * a2;
  v11 = &word_1A04F8[v3 / 2 + v4 / 2];
  v10 = (int16_t *)((char *)&unk_1A04A8 + v3 + v4);
  v9 = (_WORD *)((char *)&unk_1A055C + v3 + v4);
  if ( a2 == -1 )
  {
    v5 = 101;
  }
  else if ( a2 )
  {
    if ( a2 == 1 )
      v5 = 378;
    else
      v5 = 512;
  }
  else
  {
    v5 = 236;
  }
  v8 = v5 - 10;
  if ( a2 )
  {
    if ( a2 == 1 )
    {
      v6 = 236;
    }
    else if ( a2 == 2 )
    {
      v6 = 378;
    }
    else
    {
      v6 = 512;
    }
  }
  else
  {
    v6 = 101;
  }
  result = sub_B4EF6(v13, a2, 4, v6, 31 * v12 + 38, v8, 0, (int)&unk_19FABC + 252 * v2 + 84 * a2, v9, v10, v11);
  word_182AB7 = v13;
  selectedStar_199960 = planets_1930D4[colonies_192B18[v13].planet].star;
  return result;
}
// 182AB7: using guessed type int16_t word_182AB7;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199960: using guessed type int16_t selectedStar_199960;
// 1A04F8: using guessed type int16_t word_1A04F8[30];
// 1A0534: using guessed type int16_t word_1A0534[9];


//----- (000C2A9A) --------------------------------------------------------
int16_t sub_C2A9A( int a1, int a2)
{
  int v3; // esi
  unsigned int v4; // ecx
  unsigned int v5; // eax
  int16_t v6; // ax
  int16_t v7; // ax
  int16_t v8; // [esp-18h] [ebp-24h]
  _WORD *v9; // [esp-Ch] [ebp-18h]
  int16_t *v10; // [esp-8h] [ebp-14h]
  int16_t *v11; // [esp-4h] [ebp-10h]
  int16_t v12; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  v4 = 6 * a1;
  v12 = word_1A0534[a1];
  v5 = 2 * a2;
  v11 = &word_1A04F8[v4 / 2 + v5 / 2];
  v10 = (int16_t *)((char *)&unk_1A04A8 + v4 + v5);
  v9 = (_WORD *)((char *)&unk_1A055C + v4 + v5);
  if ( a2 == -1 )
  {
    v6 = 101;
  }
  else if ( a2 )
  {
    if ( a2 == 1 )
      v6 = 378;
    else
      v6 = 512;
  }
  else
  {
    v6 = 236;
  }
  v8 = v6 - 10;
  if ( a2 )
  {
    if ( a2 == 1 )
    {
      v7 = 236;
    }
    else if ( a2 == 2 )
    {
      v7 = 378;
    }
    else
    {
      v7 = 512;
    }
  }
  else
  {
    v7 = 101;
  }
  return sub_B4EF6(v12, a2, 3, v7, 31 * a1 + 38, v8, 0, (int)&unk_19FABC + 252 * v3 + 84 * a2, v9, v10, v11);
}
// 1A04F8: using guessed type int16_t word_1A04F8[30];
// 1A0534: using guessed type int16_t word_1A0534[9];


//----- (000C2B72) --------------------------------------------------------
void sub_C2B72( int a1)
{
  int16_t v2; // si
  unsigned int v3; // ebx
  unsigned int v4; // eax
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // [esp-18h] [ebp-28h]
  _WORD *v8; // [esp-Ch] [ebp-1Ch]
  int16_t *v9; // [esp-8h] [ebp-18h]
  int16_t *v10; // [esp-4h] [ebp-14h]
  int16_t v11; // [esp+8h] [ebp-8h]
  int16_t v12; // [esp+Ch] [ebp-4h]

  v11 = word_1A0534[a1];
  v2 = 0;
  v12 = 31 * a1 + 34;
  while ( 1 )
  {
    if ( v11 == -1 )
    {
      word_1A04F8[3 * a1 + v2] = -1000;
    }
    else
    {
      v3 = 6 * a1;
      v4 = 2 * v2;
      v10 = &word_1A04F8[v3 / 2 + v4 / 2];
      v9 = (int16_t *)((char *)&unk_1A04A8 + v3 + v4);
      v8 = (_WORD *)((char *)&unk_1A055C + v3 + v4);
      if ( v2 == -1 )
      {
        v5 = 101;
      }
      else if ( v2 )
      {
        if ( v2 == 1 )
          v5 = 378;
        else
          v5 = 512;
      }
      else
      {
        v5 = 236;
      }
      v7 = v5 - 10;
      if ( v2 )
      {
        if ( v2 == 1 )
        {
          v6 = 236;
        }
        else if ( v2 == 2 )
        {
          v6 = 378;
        }
        else
        {
          v6 = 512;
        }
      }
      else
      {
        v6 = 101;
      }
      sub_B4EF6(v11, v2, 1, v6, v12, v7, 0, (int)&unk_19FABC + 252 * a1 + 84 * v2, v8, v9, v10);
    }
    if ( ++v2 >= 3 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC267E je epilog funkce */
  }
}
// 1A04F8: using guessed type int16_t word_1A04F8[30];
// 1A0534: using guessed type int16_t word_1A0534[9];


//----- (000C2E4D) --------------------------------------------------------
void sub_C2E4D_131()
{
  _BYTE *v0; // eax
  int16_t v1; // di
  int v2; // esi
  _BYTE *v3; // eax
  int16_t v4; // ax
  int16_t v5; // cx
  _BYTE *v6; // eax
  _WORD *v7; // ecx
  int v8; // eax
  int16_t v9; // dx
  int16_t v10; // ax
  _BYTE *v11; // eax
  int16_t v12; // ax
  int v13 = 0; // eax
  _WORD *v14; // ecx
  int v15; // eax
  _WORD *v16; // ecx
  int v17; // eax
  _WORD *v18; // ecx
  int v19; // eax
  _BYTE *v20; // eax
  _WORD *v21; // ecx
  int v22; // eax
  _WORD *v23; // ecx
  int v24; // eax
  _WORD *v25; // ecx
  int v26; // eax
  _WORD *v27; // ecx
  int v28; // eax
  _WORD *v29; // ecx
  int v30; // eax
  _WORD *v31; // ecx
  int v32; // eax
  int v33; // edx
  _WORD *v34; // ecx
  int v35; // eax
  _BYTE *v36; // eax
  _BYTE *v37; // [esp-8h] [ebp-48h]
  _BYTE *v38; // [esp-8h] [ebp-48h]
  _BYTE *v39; // [esp-8h] [ebp-48h]
  _BYTE *v40; // [esp-8h] [ebp-48h]
  _BYTE *v41; // [esp-8h] [ebp-48h]
  _BYTE *v42; // [esp-8h] [ebp-48h]
  _BYTE *v43; // [esp-8h] [ebp-48h]
  _BYTE *v44; // [esp-8h] [ebp-48h]
  _WORD v45[10]; // [esp+0h] [ebp-40h] - x of 10 boxes (C2E6F: movsd x5 from byte_C221F)
  _WORD v48[10]; // [esp+14h] [ebp-2Ch] - y of 10 boxes (C2E86: movsd x5 from byte_C2233)
  int v51; // [esp+28h] [ebp-18h]
  int v52; // [esp+2Ch] [ebp-14h]
  int v53; // [esp+30h] [ebp-10h]
  int v54; // [esp+34h] [ebp-Ch]
  int v55; // [esp+38h] [ebp-8h]
  int v56; // [esp+3Ch] [ebp-4h]

  LOWORD(v13) = CountPlayerColonies_C5560(currentPlayer_19999C);
  memcpy(v45, (char *)&dword_C2220 - 1, 20);
  v55 = v13;
  memcpy(v48, (char *)&dword_C2234 - 1, 20);
  v38 = (_BYTE *)GetEString_CDF5C(137);
  v14 = (_WORD *)dword_18310E;
  v15 = GetEString_CDF5C(12);
  word_1830EA = (uint16_t)AddButtonField_1151B0(619, 15, v15, v14, v38, 40);
  v39 = (_BYTE *)GetEString_CDF5C(11);
  v16 = (_WORD *)dword_183112;
  v17 = GetEString_CDF5C(12);
  word_1830EC = (uint16_t)AddButtonField_1151B0(619, 316, v17, v16, v39, 40);
  v40 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E0220) : (_BYTE *)GetEString_CDF5C(12);   /* 1.50 C2EF3: " " */
  v18 = (_WORD *)dword_18310A;
  v19 = GetEString_CDF5C(12);
  word_1830EE = (uint16_t)AddButtonField_1151B0(531, 445, v19, v18, v40, 40);
  v20 = (_BYTE *)GetEString_CDF5C(135);
  word_1830F0 = AddHotKey_114C72(v20, 445);
  v41 = (_BYTE *)GetEString_CDF5C(384);
  v21 = (_WORD *)dword_183116;
  v22 = GetEString_CDF5C(12);
  word_1830F2 = AddMultiButtonField_115383(89, 446, v22, v21, (int)&word_183104, 0, v41, 41);
  v23 = (_WORD *)dword_18311A;
  v24 = GetEString_CDF5C(12);
  word_1830F4 = AddMultiButtonField_115383(140, 446, v24, v23, (int)&word_183104, 1, byte_179E06, 41);
  v25 = (_WORD *)dword_18311E;
  v26 = GetEString_CDF5C(12);
  word_1830F6 = AddMultiButtonField_115383(219, 446, v26, v25, (int)&word_183104, 2, aFs, 41);
  v42 = (_BYTE *)GetEString_CDF5C(327);
  v27 = (_WORD *)dword_183122;
  v28 = GetEString_CDF5C(12);
  word_1830F8 = AddMultiButtonField_115383(262, 446, v28, v27, (int)&word_183104, 3, v42, 41);
  v29 = (_WORD *)dword_183126;
  v30 = GetEString_CDF5C(12);
  word_1830FA = AddMultiButtonField_115383(326, 446, v30, v29, (int)&word_183104, 4, &aFs[1], 41);
  v43 = (_BYTE *)GetEString_CDF5C(436);
  v31 = (_WORD *)dword_18312A;
  v32 = GetEString_CDF5C(12);
  word_1830FC = AddMultiButtonField_115383(393, 446, v32, v31, (int)&word_183104, 5, v43, 41);
  v44 = (_BYTE *)GetEString_CDF5C(193);
  v33 = 446;
  v34 = (_WORD *)dword_18312E;
  v35 = GetEString_CDF5C(12);
  word_1830FE = AddMultiButtonField_115383(480, 446, v35, v34, (int)&word_183104, 6, v44, 41);
  if ( (int16_t)v55 < 10 )
  {
    word_183100 = -1000;
  }
  else
  {
    v36 = (_BYTE *)GetEString_CDF5C(12);
    v33 = 40;
    word_183100 = sub_115478(621, 40, 0, v55, 0, v55 - 10, 5, 271, (int)&word_18315C, v36, 0);
  }
  v56 = 35;
  v54 = 65;
  v0 = (_BYTE *)GetEString_CDF5C(596);
  v1 = 0;
  word_183102 = AddHotKey_114C72(v0, v33);
  while ( 1 )
  {
    v52 = v1;
    v2 = v1;
    if ( word_1A0534[v2] == -1 )
    {
      word_1A0598[v1] = -1000;
      word_1A0548[v1] = -1000;
      word_1A04E4[v1] = -1000;
    }
    else
    {
      v3 = (_BYTE *)GetEString_CDF5C(12);
      v51 = (int16_t)v54;
      v53 = (int16_t)v56;
      v4 = AddHiddenField_11438B(12, v56, 101, v54, v3, 0);
      v5 = v51;
      word_1A0598[v1] = v4;
      v6 = (_BYTE *)GetEString_CDF5C(12);
      word_1A0548[v1] = AddHiddenField_11438B(512, v53, 597, v5, v6, 0);
      if ( sub_BEFA8(word_1A0534[v1]) || colonies_192B18[word_1A0534[v1]].boughtProgress )
      {
        v37 = (_BYTE *)GetEString_CDF5C(12);
        v2 = v1;
        v7 = (_WORD *)dword_183132[v1];
        v8 = GetEString_CDF5C(12);
        v9 = *(_WORD *)((char *)v48 + v2 * 2);
        v53 = *(int16_t *)((char *)v45 + v2 * 2);
        v10 = AddLockableButtonField_1152DF(v53, v9, v8, v7, (int)&word_1A0494[v2], v37, 41);
      }
      else
      {
        v11 = (_BYTE *)GetEString_CDF5C(12);
        v10 = AddHiddenField_11438B(
                *((_WORD *)v45 + v1),
                *((_WORD *)v48 + v1),
                *(_WORD *)dword_183132[v52] + *((_WORD *)v45 + v1),
                *(_WORD *)(dword_183132[v52] + 2) + *((_WORD *)v48 + v1),
                v11,
                0);
      }
      word_1A04E4[v2] = v10;
    }
    v56 += 31;
    v54 += 31;
    v12 = v1++;
    sub_C2B72(v12);
    if ( v1 >= 10 )
    {
      word_1830E8 = AddHiddenField_11438B(0, 0, 639, 479, &aFs[2], 0);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC267E je epilog funkce */
    }
  }
}
// C2220: using guessed type int[4];
// C2234: using guessed type int dword_C2234[7];
// 179E06: using guessed type _BYTE byte_179E06[2];
// 179E08: using guessed type wchar_t aFs[3];
// 1830E8: using guessed type int16_t word_1830E8;
// 1830EA: using guessed type int16_t word_1830EA;
// 1830EC: using guessed type int16_t word_1830EC;
// 1830EE: using guessed type int16_t word_1830EE;
// 1830F0: using guessed type int16_t word_1830F0;
// 1830F2: using guessed type int16_t word_1830F2;
// 1830F4: using guessed type int16_t word_1830F4;
// 1830F6: using guessed type int16_t word_1830F6;
// 1830F8: using guessed type int16_t word_1830F8;
// 1830FA: using guessed type int16_t word_1830FA;
// 1830FC: using guessed type int16_t word_1830FC;
// 1830FE: using guessed type int16_t word_1830FE;
// 183100: using guessed type int16_t word_183100;
// 183102: using guessed type int16_t word_183102;
// 183104: using guessed type int16_t word_183104;
// 18310A: using guessed type int dword_18310A;
// 18310E: using guessed type int dword_18310E;
// 183112: using guessed type int dword_183112;
// 183116: using guessed type int dword_183116;
// 18311A: using guessed type int dword_18311A;
// 18311E: using guessed type int dword_18311E;
// 183122: using guessed type int dword_183122;
// 183126: using guessed type int dword_183126;
// 18312A: using guessed type int dword_18312A;
// 18312E: using guessed type int dword_18312E;
// 183132: using guessed type int dword_183132[10];
// 18315C: using guessed type int16_t word_18315C;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A0494: using guessed type int16_t word_1A0494[];
// 1A04E4: using guessed type int16_t word_1A04E4[10];
// 1A0534: using guessed type int16_t word_1A0534[9];
// 1A0548: using guessed type int16_t word_1A0548[10];
// 1A0598: using guessed type int16_t word_1A0598[10];


//----- (000C3111) --------------------------------------------------------
/* vlna 89: parametr se puvodne jmenoval `a1` a STINIL retezcovy global
   `char a1[3]` = ESC + "1" (IDA takhle pojmenovala retezcove literaly).
   Vsechna mista, kde asm dela `push offset a1`, tak dostavala misto retezce
   cislo hvezdy. Parametr je proto prejmenovan na a1_idx. */
void DrawColoniesRow_C3111( int a1_idx)
{
  int16_t v3; // di
  int v4; // eax
  int16_t v5; // cx
  char *v6; // eax
  char *v7; // eax   /* vlna 89: navratova hodnota GetPlanetNameRaw_77B42 (retezec) */
  char *v8; // eax
  char *v9; // eax
  int16_t v10; // ax
  char *v11; // eax
  char *v12; // eax
  char *v13; // eax  /* vlna 89: navratova hodnota GetPlanetNameRaw_77B42 (retezec) */
  char *v14; // eax
  int16_t v15; // bx
  int v16; // eax
  int v17; // edx
  char *v18; // eax
  char *v19; // eax
  int v20; // eax
  char *v21; // eax
  char *v22; // eax
  char *v23; // eax
  char *v24; // [esp-Ch] [ebp-376h]
  char *v25; // [esp-8h] [ebp-372h]
  _BYTE *v26; // [esp-8h] [ebp-372h]
  _BYTE *v27; // [esp-8h] [ebp-372h]
  char *v28; // [esp-4h] [ebp-36Eh]
  int v29; // [esp-4h] [ebp-36Eh]
  _BYTE *v30; // [esp-4h] [ebp-36Eh]
  _BYTE *v31; // [esp-4h] [ebp-36Eh]
  _BYTE *v32; // [esp-4h] [ebp-36Eh]
  _BYTE v33[500]; // [esp+0h] [ebp-36Ah] BYREF
  _BYTE v34[500]; // [esp+1F4h] [ebp-176h] BYREF
  _BYTE v35[500]; // [esp+3E8h] [ebp+7Eh] BYREF
  int v36; // [esp+5DCh] [ebp+272h]
  int16_t v37_w; // vlna 121: ebx (sirka textoveho pole) - v asm se lisi podle vetve

  v3 = word_1A0534[a1_idx];
  v4 = 361 * v3;
  LOWORD(v4) = *(_WORD *)((uint8_t*)colonies_192B18 + v4 + 2);
  v36 = v4;
  SetFontEffectColors_120DED(80, 80);
  if ( v3 == word_182AB7 )
    sub_C28A8(a1_idx);
  v5 = GetColonyEvent_23E60(v3);
  sub_BAF84(2u, v3 == word_182AB7);
  if ( v5 == -1 )
  {
    if ( (((int)*(uint8_t *)(((uint8_t*)stars_19306C)
                                   + 113
                                   * planets_1930D4[colonies_192B18[v3].planet].star
                                   + 42) >> currentPlayer_19999C)
        & 1) != 0 )
    {
      v11 = (char *)GetEString_CDF5C(70);
      sprintf(v34, v11, a2);
      v10 = 134;
    }
    else
    {
      v9 = (char *)GetEString_CDF5C(12);
      sprintf(v34, v9);
      v10 = 12;
    }
    v12 = (char *)GetEString_CDF5C(v10);
    sprintf(v33, v12);
    /* vlna 89: asm `movsx eax, word ptr [var_4] / call GetPlanetNameRaw_77B42 / push eax` */
    v13 = GetPlanetNameRaw_77B42((int16_t)v36);
    v25 = v13;
    v14 = (char *)GetEString_CDF5C(81);
    /* vlna 89: poradi argumentu podle asm - push var_5E0(v33), push 77B42, 
       push var_3EC(v34), push fmt, push var_1F8(v35) */
    sprintf(v35, v14, v25, v34, v33);
    v37_w = 89;   /* asm 0xC32FC: `mov ebx, 59h` */
  }
  else
  {
    if ( byte_183160[v5] )
      v28 = a1;   /* vlna 89: asm `push offset a1` = retezec ESC+"1", ne index */
    else
      v28 = a2;
    v6 = (char *)GetEString_CDF5C(70);
    sprintf(v34, v6, v28);
    v29 = dword_19FA2C[v5];
    /* vlna 89: asm `movsx eax, word ptr [var_4] / call GetPlanetNameRaw_77B42 / push eax` */
    v7 = GetPlanetNameRaw_77B42((int16_t)v36);
    v24 = v7;
    v8 = (char *)GetEString_CDF5C(85);
    sprintf(v35, v8, v24, v34, (char *)(intptr_t)v29);
    v37_w = 87;   /* asm 0xC3216: `mov ebx, 57h` */
  }
  /* vlna 121: asm loc_C3305 - eax=0Ch, edx=31*radek+26h, ebx=viz vyse, ecx=17h.
     ecx vznika jako ((radek+1)*31 + 38) - (radek*31 + 38) - 8 = 23. */
  sub_10323B(12, 31 * (int16_t)a1_idx + 38, v37_w, 23, (int)v35, 0);
  if ( redrawBackground_182ACA )
  {
    SetFontStyleShadow_120CCB(0, (int)&unk_182C2E);
    sub_C28A8(a1_idx);
    v15 = GetColonyBuildTurns_BDC93(v3);
    SetColonyFont_BB04E(1u);
    v16 = (uint8_t*)colonies_192B18 + 361 * v3;
    v17 = *(int16_t *)(v16 + 277);
    if ( v17 == -1 )
    {
      if ( !*(_BYTE *)(v16 + 297) )
        goto LABEL_26;
      v32 = GetBuildItemName_B2FFA(*(_WORD *)(v16 + 277));
      v23 = (char *)GetEString_CDF5C(93);
      sprintf(v35, v23, a1, a0_0, v32);
      /* vlna 95: asm 0xC34BD - eax=200h, ebx=055h, ecx=016h; edx (y) =
         31*radek + 26h (vlna 183 doplneno). */
      sub_1031AA(512, 31 * (int16_t)a1_idx + 38, 85, 22, (int)v35, 0);   /* wave 183: C3456/C3476 edx = 31*esi + 26h */
    }
    else
    {
      if ( v15 <= 0 || v15 >= 10000 )
      {
        v20 = (uint8_t*)colonies_192B18 + 361 * v3;
        if ( *(_BYTE *)(v20 + 297) )
        {
          v30 = GetBuildItemName_B2FFA(*(_WORD *)(v20 + 277));
          v21 = (char *)GetEString_CDF5C(93);
          sprintf(v35, v21, a1, a0_0, v30);
        }
        else
        {
          v31 = GetBuildItemName_B2FFA(*(_WORD *)(v20 + 277));
          v22 = (char *)GetEString_CDF5C(70);
          sprintf(v35, v22, v31);
        }
      }
      else if ( *(_BYTE *)(v16 + 297) )
      {
        v26 = GetBuildItemName_B2FFA(v17);
        v18 = (char *)GetEString_CDF5C(92);
        sprintf(v35, v18, a1, a0_0, v26, v15);
      }
      else
      {
        v27 = GetBuildItemName_B2FFA(v17);
        v19 = (char *)GetEString_CDF5C(39);
        sprintf(v35, v19, v27, v15);
      }
      sub_BAF84(2u, 0);
      /* vlna 95: tentyz asm call 0xC34BD (dve vetve se tam sbihaji). */
      sub_1031AA(512, 31 * (int16_t)a1_idx + 38, 85, 22, (int)v35, 0);   /* wave 183: C3456/C3476 edx = 31*esi + 26h */
    }
    SetFontStyleShadow_120CCB(1, (int)&unk_182C2E);
  }
LABEL_26:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC267F je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182AB7: using guessed type int16_t word_182AB7;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19FA2C: using guessed type int dword_19FA2C[];
// 1A0534: using guessed type int16_t word_1A0534[9];


//----- (000C34DD) --------------------------------------------------------
int sub_C34DD( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a1 >= a2 )
    return a1 > a2;
  else
    return -1;
}


//----- (000C34F3) --------------------------------------------------------
/* vlna 89: komparator jmen hvezd. IDA ztratila OBA registrove argumenty
   (asm `cwde` na EAX = a1, `movsx eax, dx` = a2) i argument volani
   GetPlanetNameRaw_77B42, takze v0/v1 byly neinicializovane -> pad ve strcpy
   (cteni z 0x0000000200000002).  asm 0xC34F3:
     cwde / imul eax, 169h / mov edi, dword_18AB18
     movsx eax, word ptr [edi+eax+2] / call GetPlanetNameRaw_77B42   ; -> var_34
     movsx eax, dx / imul edx, eax, 169h / mov eax, dword_18AB18
     movsx eax, word ptr [edx+eax+2] / call GetPlanetNameRaw_77B42   ; -> var_68
     lea eax, [ebp+var_34] / call stricmp_              ; stricmp(var_34, var_68) */
int sub_C34F3( int16_t a1, int16_t a2)
{
  char v3[52]; // [esp+0h] [ebp-68h] BYREF
  char v4[52]; // [esp+34h] [ebp-34h] BYREF

  strcpy(v4, GetPlanetNameRaw_77B42(colonies_192B18[a1].planet));
  strcpy(v3, GetPlanetNameRaw_77B42(colonies_192B18[a2].planet));
  return stricmp(v4, v3);
}
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C3555) --------------------------------------------------------
int sub_C3555( int a1)
{
  int v1 = 0; // eax
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a1 <= -100 )
  {
    HIWORD(v1) = HIWORD(ships_197F9C);
    LOWORD(v1) = *(uint8_t *)(-129 * (a1 + 100) + ((uint8_t*)ships_197F9C) + 16);
    return v1 + 10000;
  }
  if ( a1 == -15 )
    return 9999;
  if ( a1 > 0 && a1 < 49 )
  {
    v3 = 19 * a1;
    LOWORD(v3) = *(_WORD *)((char *)&dword_17EB45 + v3);
    return v3 + 10;
  }
  if ( a1 == -6 || a1 == -4 || a1 == -5 || a1 == -7 )
    return -1;
  if ( a1 == -3 || a1 == -2 || a1 == -10 )
    return -2;
  if ( (a1 <= -100 || a1 > -50)
    && a1 != -11
    && a1 != -12
    && a1 != -13
    && a1 != -17
    && a1 != -16
    && a1 != -8
    && a1 != -9
    && a1 < 49
    && a1 == -1 )
  {
    return -1;
  }
  return 0;
}
// 17EB45: using guessed type int dword_17EB45;
// 197F9C: using guessed type int ships_197F9C;


//----- (000C3614) --------------------------------------------------------
int sub_C3614( int a1, int a2)
{
  int16_t v4; // cx
  int16_t v5; // dx
  int16_t v6; // ax
  int v7; // eax
  int v8; // edx
  _BYTE *v9; // edx
  _BYTE *v10; // eax
  int16_t v11; // dx
  int16_t v12; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = (uint16_t)colonies_192B18[a2].buildQueue[0];
  v5 = sub_C3555((uint16_t)colonies_192B18[a1].buildQueue[0]);
  v6 = sub_C3555(v4);
  if ( v5 >= v6 )
    v7 = v5 > v6;
  else
    v7 = -1;
  v8 = v7;
  if ( (_WORD)v7 )
    return -v8;
  v9 = GetBuildItemName_B2FFA((uint16_t)colonies_192B18[a2].buildQueue[0]);
  v10 = GetBuildItemName_B2FFA((uint16_t)colonies_192B18[a1].buildQueue[0]);
  v8 = strcmp(v10, v9);
  if ( (_WORD)v8 )
    return -v8;
  v11 = GetColonyBuildTurns_BDC93(a1);
  v12 = GetColonyBuildTurns_BDC93(a2);
  if ( v11 >= v12 )
    return v11 > v12;
  else
    return -1;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C36F5) --------------------------------------------------------
int sub_C36F5( int a1, int a2)
{
  int16_t v2; // bx
  int16_t v3; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = colonies_192B18[a1].population;
  v3 = colonies_192B18[a2].population;
  if ( v2 >= v3 )
    return v2 > v3;
  else
    return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C3737) --------------------------------------------------------
int sub_C3737( int a1, int a2)
{
  int16_t v2; // bx
  int16_t v3; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = colonies_192B18[a1].totalFood;
  v3 = colonies_192B18[a2].totalFood;
  if ( v2 >= v3 )
    return v2 > v3;
  else
    return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C377D) --------------------------------------------------------
int sub_C377D( int a1, int a2)
{
  int16_t v2; // bx
  int16_t v3; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = colonies_192B18[a1].netIndustry;
  v3 = colonies_192B18[a2].netIndustry;
  if ( v2 >= v3 )
    return v2 > v3;
  else
    return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C37C3) --------------------------------------------------------
int sub_C37C3( int a1, int a2)
{
  int16_t v2; // bx
  int16_t v3; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = colonies_192B18[a1].totalResearch;
  v3 = colonies_192B18[a2].totalResearch;
  if ( v2 >= v3 )
    return v2 > v3;
  else
    return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C3809) --------------------------------------------------------
int sub_C3809( int a1, int a2)
{
  int16_t v2; // bx
  int16_t v3; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = colonies_192B18[a1].totalRevenue;
  v3 = colonies_192B18[a2].totalRevenue;
  if ( v2 >= v3 )
    return v2 > v3;
  else
    return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C386B) --------------------------------------------------------
int sub_C386B( int a1, int a2)
{
  int v2; // esi
  int v3; // ecx
  int16_t v5; // bx
  int16_t v6; // ax
  int16_t v7; // dx

  /* PORT (vlna 121): `movsx ebx, bx` / `movsx edx, dx` hned v prologu -
     funkce si oba argumenty zuzuje na 16 bitu SE ZNAMENKEM. */
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  if ( a1 != -1 && a2 != -1 )
  {
    v2 = 361 * a1;
    v3 = 361 * a2;
    switch ( word_183104 )
    {
      case 0:
        /* vlna 89: asm `mov eax, ebx / call sub_C34F3` - oba indexy v EAX/EDX */
        return sub_C34F3((int16_t)a1, (int16_t)a2);
      case 1:
        v5 = *(uint8_t *)(v3 + (uint8_t*)colonies_192B18 + 10);
        v6 = *(uint8_t *)((uint8_t*)colonies_192B18 + v2 + 10);
        goto LABEL_7;
      case 2:
        v7 = *(_WORD *)(v3 + (uint8_t*)colonies_192B18 + 231);
        v6 = *(_WORD *)(v2 + (uint8_t*)colonies_192B18 + 231);
        return -sub_C34DD(v6, v7);
      case 3:
        v5 = *(_WORD *)(v3 + (uint8_t*)colonies_192B18 + 233);
        v6 = *(_WORD *)((uint8_t*)colonies_192B18 + v2 + 233);
LABEL_7:
        v7 = v5;
        return -sub_C34DD(v6, v7);
      case 4:
        v7 = *(_WORD *)(v3 + (uint8_t*)colonies_192B18 + 235);
        v6 = *(_WORD *)(v2 + (uint8_t*)colonies_192B18 + 235);
        return -sub_C34DD(v6, v7);
      case 5:
        return sub_C3614(a1, a2);
      case 6:
        v7 = *(_WORD *)(v3 + (uint8_t*)colonies_192B18 + 237);
        v6 = *(_WORD *)(v2 + (uint8_t*)colonies_192B18 + 237);
        return -sub_C34DD(v6, v7);
      default:
        break;
    }
  }
  /* PORT (vlna 121): `loc_C36F0` = `def_C38AB` je jen spolecny epilog
     (pop edi/esi/ecx/ebx; retn) a sub_C386B do nej skace az PO `xor eax, eax`,
     tedy VZDY s navratovou hodnotou 0. Jako NO-OP JUMPOUT vracela funkce smeti;
     bublinkove trideni v sub_C3947 pak porovnavalo platny index s -1 kladne,
     odsunulo jedinou kolonii na konec seznamu a obrazovka COLONIES zustala
     prazdna. */
  return 0;
}
// 183104: using guessed type int16_t word_183104;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000C3947) --------------------------------------------------------
_WORD *sub_C3947()
{
  int v0; // ecx
  int16_t i; // bx
  int v2; // esi
  _WORD *result; // eax
  int16_t v4; // dx

  v0 = 0;
  do
  {
    for ( i = 0; i < 249; ++i )
    {
      v2 = 2 * i;
      /* PORT (vlna 121): asm cte oba indexy pres `movsx` (`movsx edx, word ptr
         [esi+eax+2]`), tedy ZNAMENKOVE. IDA dala `_WORD`, coz je bez znamenka,
         takze prazdna polozka -1 prisla do porovnani jako 65535, projela
         kontrolou `a1 != -1` a sub_C386B pak cetla 361*65535 mimo pole a vratila
         smeti. Trideni proto odsunulo jedinou kolonii na konec seznamu. */
      result = (_WORD *)sub_C386B(*(int16_t *)(v2 + dword_1A08B0), *(int16_t *)(v2 + dword_1A08B0 + 2));
      if ( (int16_t)result > 0 )
      {
        result = (_WORD *)(v2 + dword_1A08B0);
        v4 = *(_WORD *)(v2 + dword_1A08B0);
        *result = *(_WORD *)(v2 + dword_1A08B0 + 2);
        result[1] = v4;
      }
    }
    ++v0;
  }
  while ( (int16_t)v0 < 250 );
  return result;
}
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)


//----- (000C3996) --------------------------------------------------------
void sub_C3996()
{
  int16_t i; // dx
  int16_t v1; // bx

  for ( i = 0; i < 10; ++i )
  {
    v1 = *(_WORD *)(dword_1A08B0 + 2 * (i + word_18315A));
    word_1A0534[i] = v1;
    if ( v1 == -1 )
      word_1A0494[i] = 0;
    else
      word_1A0494[i] = colonies_192B18[v1].boughtProgress;
  }
  ClearFields_11C2F0();
  sub_C683E();
  sub_BF52F();
  sub_C2E4D();
}
// 18315A: using guessed type int16_t word_18315A;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1A0494: using guessed type int16_t word_1A0494[10];
// 1A0534: using guessed type int16_t word_1A0534[9];
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)


//----- (000C3A07) --------------------------------------------------------
int sub_C3A07( int a1, int a2, int a3)
{
  int v4; // [esp+0h] [ebp-10h] BYREF
  int v5; // [esp+4h] [ebp-Ch] BYREF
  int v6; // [esp+8h] [ebp-8h] BYREF
  int v7; // [esp+Ch] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_911D5(a1, 380, 349, 128, 91, 0, 0, 0, &v6, &v7);
  sub_911D5(a2, 380, 349, 128, 91, 0, 0, 0, &v5, &v4);
  return sub_A11C0(v6 + 2, v7 + 2, v5 + 2, v4 + 2, a3, (int16_t)dword_19F7B4 % 6);
}
// 19F7B4: using guessed type int dword_19F7B4;


//----- (000C3A9A) --------------------------------------------------------
void sub_C3A9A( int a1, unsigned int a2)
{
  int v2; // ebx
  int16_t v3; // ax
  uint8_t v4[12]; // [esp+0h] [ebp-18h] - colour table, 12 bytes (C3AAF: movsd x3 from dword_C2234+13h)
  int16_t v6; // [esp+Ch] [ebp-Ch] BYREF
  int16_t v7; // [esp+10h] [ebp-8h] BYREF
  uint8_t v8; // [esp+14h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v8 = a2;
  memcpy(v4, (char *)&dword_C2234[4] + 3, 12);
  sub_911D5(a1, 380, 349, 128, 91, 0, 0, 0, &v6, &v7);
  v2 = 6 * v8;
  v3 = sub_C5D97(30, 5);
  DrawFrame_1297C3(v6, v7, 5, 5, 1, v4[v2 + v3]);   /* C3AEE: movzx eax, byte ptr [eax+ebp-18h] */
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC2A94 je epilog funkce */
}
// C2234: using guessed type int dword_C2234[7];


//----- (000C3B0F) --------------------------------------------------------
void sub_C3B0F( int a1)
{
  DrawGalaxyMinimap_90C4F(349, 380, a1, 128, 91, 0, 0, 0, 0, 3, 0, 0);
}


//----- (000C3B3C) --------------------------------------------------------
void DrawSelectedColonyInfo_C3B3C()
{
  int16_t v0; // si
  int v1; // eax
  int16_t v2; // di
  uint8_t v3; // dl
  int v4; // eax
  int v5; // edx
  char *v6; // eax
  int16_t v7; // ax
  uint8_t *v8; // eax
  char *v9; // eax
  char *v10; // eax
  char *v11; // [esp-28h] [ebp-41Ch]
  // PORT (vlna 93): v12..v15 jdou do sprintf jako %s (format c. 74 ze
  // ESTRINGS.LBX obsahuje petkrat %s a az pak %d), takze to MUSI byt
  // UKAZATELE. IDA je otypovala jako `int` - na x64 se do varargs slotu
  // ulozi jen dolni polovina a horni zustane po predchozim zapisu, takze
  // `%s` dostal skoro platny ukazatel typu 0x00007FFF008611FF a padal.
  // Tabulky drzi ukazatele v `int` slotech (GetEString_CDF5C vraci int) - dokud
  // retezcovy pool lezi pod 2 GB, staci pretypovat pri predani.
  char *v12; // [esp-24h] [ebp-418h]
  char *v13; // [esp-20h] [ebp-414h]
  char *v14; // [esp-1Ch] [ebp-410h]
  char *v15; // [esp-18h] [ebp-40Ch]
  int v16; // [esp-14h] [ebp-408h]
  int v17; // [esp-10h] [ebp-404h]
  char *v18; // [esp-Ch] [ebp-400h]
  _BYTE v19[1000]; // [esp+0h] [ebp-3F4h] BYREF
  int v20; // [esp+3E8h] [ebp-Ch]
  int v21; // [esp+3ECh] [ebp-8h]
  uint8_t v22; // [esp+3F0h] [ebp-4h]

  v0 = 0;
  if ( word_182AB7 != -1 )
  {
    v1 = (uint8_t*)colonies_192B18 + 361 * word_182AB7;
    v21 = 349;
    v2 = 0;
    v3 = *(_BYTE *)(v1 + 226);
    LOWORD(v1) = *(_WORD *)(v1 + 2);
    v22 = v3;
    v20 = v1;
    do
    {
      /* vlna 129: asm 0xC3B7E - ecx=[ebp+var_8] se cte PRED prictenim 18,
         takze y je 349, 367, 385, 403. IDA zvedla obe inkrementace nad
         volani a registrove argumenty zahodila uplne. */
      sub_B55C7(word_182AB7, v2, 106, v21, 366, 20);
      v21 += 18;
      ++v2;
    }
    while ( v2 < 4 );
    sub_B53C8(word_182AB7, 106, 421, 366);   /* vlna 129: asm 0xC3BAD */
    SetColonyFont_BB04E(1u);
    v4 = 0;
    do
    {
      v5 = (int16_t)v4++;
      v0 += (uint16_t)colonies_192B18[word_182AB7].popGrowth[v5];
    }
    while ( (int16_t)v4 < 10 );
    sub_BC972(word_182AB7, -1, -1, -1, -1, -1);
    if ( v0 < 0 )
      v6 = a2;
    else
      v6 = (char *)&unk_179E17;
    v18 = v6;
    // PORT (vlna 91): asm `call sub_E0B4F / cwde / push eax` - navratova hodnota
    // jde primo jako argument do sprintf. IDA ji zahodila a nechala tu
    // NEINICIALIZOVANOU lokalku v7 (`variable 'v7' is possibly undefined`).
    v17 = (int16_t)sub_E0B4F((int16_t *)(17 * colonies_192B18[word_182AB7].planet + (uint8_t*)planets_1930D4), currentPlayer_19999C);
    v16 = colonies_192B18[word_182AB7].population;
    v8 = (uint8_t *)((uint8_t*)planets_1930D4 + 17 * (int16_t)v20);
    v15 = (char *)(intptr_t)dword_192BF4[v8[10]];
    v14 = (char *)(intptr_t)dword_192C74[v8[6]];
    v13 = (char *)(intptr_t)dword_18F990[v22];
    v12 = (char *)(intptr_t)dword_192BE0[v8[5]];
    if ( v0 < 0 )
      v9 = a2;
    else
      v9 = (char *)&unk_179E17;
    v11 = v9;
    v10 = (char *)GetEString_CDF5C(74);
    if ( g_orion150 )   /* 1.50 0C3BCF, 0C3BE8, 0C3BF8, 0C3C0F, C3C14, C3CD3: sub_1E4677, 1E4681, 1E4692, 1E469C - six more arguments */
    {
      uint8_t *col = (uint8_t *)colonies_192B18 + 361 * word_182AB7;
      int16_t sB4 = 0;
      int e9, f0, w125, diff, sum, k;

      for ( k = 0; k < 10; ++k )
        sB4 += *(int16_t *)(col + 2 * k + 180);
      e9 = *(int16_t *)(col + 233);
      f0 = *(int16_t *)(col + 240);
      if ( e9 < f0 )
        e9 = f0;
      diff = (e9 & 0xFFFF0000) | (uint16_t)(e9 - f0);
      w125 = *(int16_t *)(col + 293);
      sum = (w125 & 0xFFFF0000) | (uint16_t)(w125 + *(uint16_t *)(col + 300));
      k = sB4 + v0;
      sprintf(v19, v10, v11, v12, v13, v14, v15, v16, v17, v18, sub_1E7E53(), (int)sB4, (int)v0,
              k / 1000 - (k < 0), sum, GetCurrentBuildCost_E0F95((int)(intptr_t)col), diff, a0_1);
    }
    else
    sprintf(v19, v10, v11, v12, v13, v14, v15, v16, v17, v18, v0, a0_0);
    /* vlna 95: asm 0xC3CF1 - eax=00Dh, edx=162h, ebx=050h, ecx=058h.
       Tohle je popis kolonie pod portretem planety. */
    sub_1031AA(13, 354, 80, 88, (int)v19, 0);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC267E je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182AB7: using guessed type int16_t word_182AB7;
// 18F990: using guessed type int dword_18F990[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192BE0: using guessed type int dword_192BE0[];
// 192BF4: using guessed type int dword_192BF4[];
// 192C74: using guessed type int dword_192C74[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C3CFB) --------------------------------------------------------
int sub_C3CFB()
{
  int result; // eax

  DrawSelectedColonyInfo_C3B3C();
  result = SetColonyFont_BB04E(1u);
  if ( selectedStar_199960 != -1 )
    return PrintCentered_1210FD(444, 431, ((uint8_t*)stars_19306C) + 113 * selectedStar_199960);
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 199960: using guessed type int16_t selectedStar_199960;


//----- (000C3D34) --------------------------------------------------------

void DrawColoniesScreen_C3D34( int a1)
{
  int v1; // edx
  int v2; // eax
  int16_t v3; // dx
  int16_t v4; // ax
  int16_t v5; // dx
  int16_t v6; // ax
  uint8_t v7[8]; // [esp+0h] [ebp-Ch] BYREF - line pattern: 6 bytes copied (C3EA9: movsd / movsw), 2 read by DrawPatternLine_135870
  int v9; // [esp+8h] [ebp-4h]

  LOWORD(dword_19F7B4) = dword_19F7B4 + 1;
  SetPageOff_124D41();
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  sub_C2685(10, &word_18315A, &word_18315C);
  if ( redrawBackground_182ACA )
  {
    SetFontStyleShadow_120CCB(1, (int)&unk_182C2E);
    Fill_128C32(0, 0, 639, 479, 0);
    FlicDraw_12A478(0, 0, dword_183106[0]);
    v1 = 0;
    do
    {
      v2 = (int16_t)v1++;
      word_1A0534[v2] = -1;
    }
    while ( (int16_t)v1 < 10 );
    sub_C3996();
    DrawEmpireSummary_C26F4();
  }
  DrawGalaxyMinimap_90C4F(349, 380, a1, 128, 91, 0, 0, 0, 0, 3, 0, 0);
  v3 = 0;
  while ( 1 )
  {
    if ( word_1A0534[v3] != -1 )
      DrawColoniesRow_C3111(v3);
    if ( ++v3 >= 10 )
    {
      if ( redrawBackground_182ACA )
      {
        if ( (_WORD)dword_1844E6 )
        {
          sub_11E718();
        }
        else
        {
          sub_1172FC();
          sub_11E718();
          sub_1172D4();
        }
        CopyOffToBack_124DEC();
      }
      DrawSelectedColonyInfo_C3B3C();
      SetColonyFont_BB04E(1u);
      if ( selectedStar_199960 != -1 )
        PrintCentered_1210FD(444, 431, 113 * selectedStar_199960 + ((uint8_t*)stars_19306C));
      v9 = word_182974;
      if ( word_182974 != -1 && word_182AB7 != -1 )
      {
        memcpy(v7, (char *)&dword_C2234 + 0x1F, 6);
        v7[6] = 0x3F; v7[7] = 0;   /* original: stack leftovers, DOSBox 3F 00 (from ColoniesScreen_C4562), 00 00 (CallAutoFunction_1192D1) */
        sub_C3A07(
          planets_1930D4[colonies_192B18[v9].planet].star,
          planets_1930D4[colonies_192B18[word_182AB7].planet].star,
          (int)v7);
      }
      if ( byte_18315F == 1 )
      {
        v4 = GetStarPlanet_79C54(word_199830, word_199832);
        sub_C0E1D(229, 135, v4);
      }
      DrawColoniesScrollbar_C2539();
      sub_C6782();
      sub_11E718();
      v5 = GetMouseY_123AE7();
      v6 = GetMouseX_123ABA();
      sub_B9B49(v6, v5);
      /* vlna 89d: `JUMPOUT(0xC2679)` je v portu NO-OP, takze `while (1)` se
         NIKDY neukoncil a bezel dal s v3 = 10, 11, ... - `word_1A0534` ma
         pritom jen 9 prvku (dalsi symbol v asm je word_198546 = word_1A0546).
         ZMERENO: DrawColoniesRow_C3111 dostavala a1_idx = 16 a z toho v3 = -1000, cimz
         cetla zaznam kolonie uplne mimo pole; v17 vyslo 20560 ("PP"),
         GetBuildItemName_B2FFA na to vratila -1 a hra padla ve `sprintf` na `%s`.
         loc_C2679 NENI holy epilog - nejdriv vola DisableClipping_12B65C a az pak se
         vraci (locret_C267E: leave / loc_C267F: pop.../retn), takze `return;`
         samo o sobe by nestacilo. Tohle je jeden z peti pripadu, ktere davkova
         zmena z vlny 79 oznacila jako "pokracuje jinam". */
      DisableClipping_12B65C();
      return;
    }
  }
}
// 182974: using guessed type int16_t word_182974;
// 182AB7: using guessed type int16_t word_182AB7;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 183106: using guessed type int dword_183106[];
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 18315F: using guessed type char byte_18315F;
// 1844E6: using guessed type int dword_1844E6;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 199960: using guessed type int16_t selectedStar_199960;
// 19F7B4: using guessed type int dword_19F7B4;
// 1A0534: using guessed type int16_t word_1A0534[9];


//----- (000C3F30) --------------------------------------------------------
char sub_C3F30(int16_t *a1, int16_t *a2)
{
  _BOOL1 v3; // sf
  int16_t i; // si
  int v5; // eax
  int v6; // ecx
  int16_t v7; // dx
  int16_t v8; // ax
  int v10; // eax

  if ( byte_18315F != 1 )
  {
LABEL_5:
    for ( i = 0; ; ++i )
    {
      if ( i >= 10 )
        return 1;
      if ( *a1 == word_1A0598[i] )
        break;
      if ( *a1 == word_1A0548[i] )
      {
        DeactivateAutoFunction_119281();
        sub_C683E();
        sub_BF52F();
        ClearFields_11C2F0();
        v6 = 17 * colonies_192B18[word_1A0534[i]].planet + (uint8_t*)planets_1930D4;
        word_199830 = *(uint8_t *)(v6 + 2);
        v7 = *(uint8_t *)(v6 + 3);
        word_199832 = v7;
        planets_1930D4[GetStarPlanet_79C54(*(uint8_t *)(v6 + 2), v7)].colony = word_1A0534[i];
        if ( word_182974 != -1 )
        {
          sub_B9A8C();
          ResetMouseCursor_C0AF4();
        }
        v8 = currentScreen_199A08;
        currentScreen_199A08 = 25;
        returnScreen_199A10 = v8;
        return 0;
      }
      if ( word_1A0598[i] == -*a1 )
      {
        v10 = 17 * colonies_192B18[word_1A0534[i]].planet;
        word_199830 = *(uint8_t *)(v10 + (uint8_t*)planets_1930D4 + 2);
        LOWORD(v10) = *(uint8_t *)(v10 + (uint8_t*)planets_1930D4 + 3);
        byte_18315F = 1;
        word_199832 = v10;
        goto LABEL_19;
      }
      if ( *a1 == word_1A04E4[i] )
      {
        BuyProduction_BFC0B(word_1A0534[i]);
        DeactivateAutoFunction_119281();
LABEL_18:
        AssignAutoFunction_1191CA((int)DrawColoniesScreen_C3D34, 1);
        redrawBackground_182ACA = 1;
        SetPageOff_124D41();
        DrawColoniesScreen_C3D34(i);
        CopyOffToBack_124DEC();
        sub_124C08();
        sub_CDB18();
      }
LABEL_19:
      sub_C4169(a1, a2, i);
    }
    if ( word_182974 == -1 )
    {
      v5 = 17 * colonies_192B18[word_1A0534[i]].planet;
      word_199830 = *(uint8_t *)(v5 + (uint8_t*)planets_1930D4 + 2);
      word_199832 = *(uint8_t *)(v5 + (uint8_t*)planets_1930D4 + 3);
      returnScreen_199A10 = currentScreen_199A08;
      currentScreen_199A08 = 1;
      *a1 = word_1830EE;
      goto LABEL_19;
    }
    MovePickedColonists_B9E94(word_1A0534[i], -1);
    DeactivateAutoFunction_119281();
    goto LABEL_18;
  }
  v3 = *a1 < 0;
  if ( *a1 )
  {
    byte_18315F = 0;
    if ( !v3 )
      *a1 = 0;
    goto LABEL_5;
  }
  return 1;
}
// 182974: using guessed type int16_t word_182974;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830EE: using guessed type int16_t word_1830EE;
// 18315F: using guessed type char byte_18315F;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 1A04E4: using guessed type int16_t word_1A04E4[10];
// 1A0534: using guessed type int16_t word_1A0534[9];
// 1A0548: using guessed type int16_t word_1A0548[10];
// 1A0598: using guessed type int16_t word_1A0598[10];


//----- (000C4169) --------------------------------------------------------
int16_t sub_C4169(_WORD *a1, int16_t *a2, int a3)
{
  int v4; // edi
  int16_t v5; // ax
  int v6; // eax
  int16_t v7; // dx

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( !a3 )
    word_182ABC = -1;
  v4 = 0;
  do
  {
    if ( *a1 == word_1A04F8[3 * a3 + (int16_t)v4] )
    {
      if ( word_182974 == -1 )
      {
        v5 = sub_C2A9A(a3, v4);   /* wave 182: dragged colonist */
        if ( v5 != -1 )
          PickUpColonists_B9C3D(word_1A0534[a3], v5, v4);
        redrawBackground_182ACA = 1;
      }
      else
      {
        MovePickedColonists_B9E94(word_1A0534[a3], (int16_t)v4);   /* wave 182: edx = di */
        DeactivateAutoFunction_119281();
        AssignAutoFunction_1191CA((int)DrawColoniesScreen_C3D34, 1);
        redrawBackground_182ACA = 1;
        SetPageOff_124D41();
        DrawColoniesScreen_C3D34(a3);
        CopyOffToBack_124DEC();
        sub_124C08();
        sub_CDB18();
      }
    }
    if ( *a2 == word_1A04F8[3 * a3 + (int16_t)v4] )
      word_182ABC = sub_C2994(a3, v4);
    ++v4;
  }
  while ( (int16_t)v4 < 3 );
  v6 = 2 * a3;
  v7 = *a2;
  if ( *a2 == *(int16_t *)((char *)word_1A0598 + v6) || v7 == word_1A0548[a3] || v7 == word_1A04E4[a3] )
  {
    word_182AB7 = word_1A0534[a3];
    LOWORD(v6) = planets_1930D4[colonies_192B18[word_182AB7].planet].star;
    selectedStar_199960 = v6;
  }
  return v6;
}
// 182974: using guessed type int16_t word_182974;
// 182AB7: using guessed type int16_t word_182AB7;
// 182ABC: using guessed type int16_t word_182ABC;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199960: using guessed type int16_t selectedStar_199960;
// 1A04E4: using guessed type int16_t word_1A04E4[10];
// 1A04F8: using guessed type int16_t word_1A04F8[30];
// 1A0534: using guessed type int16_t word_1A0534[9];
// 1A0548: using guessed type int16_t word_1A0548[10];
// 1A0598: using guessed type int16_t word_1A0598[10];


//----- (000C42B4) --------------------------------------------------------
int16_t sub_C42B4( int a1)
{
  int16_t result; // ax
  int16_t v3; // ax

  result = CountPlayerColonies_C5560(currentPlayer_19999C);
  if ( result >= a1 )
  {
    v3 = word_18315A - 1;
    if ( word_18315A - 1 <= 0 )
      v3 = 0;
    word_18315A = v3;
    result = CountPlayerColonies_C5560(currentPlayer_19999C) - a1 - v3;
    redrawBackground_182ACA = 1;
    word_18315C = result;
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C4302) --------------------------------------------------------
int16_t sub_C4302( int a1)
{
  int16_t result; // ax

  result = CountPlayerColonies_C5560(currentPlayer_19999C);
  if ( result >= a1 )
  {
    ++word_18315A;
    result = CountPlayerColonies_C5560(currentPlayer_19999C) - a1 - word_18315A;
    redrawBackground_182ACA = 1;
    word_18315C = result;
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C4343) --------------------------------------------------------
char sub_C4343_131(int16_t *a1, int16_t *a2, int a3)
{
  int16_t v4; // ax
  int16_t v5; // ax
  int v6; // eax
  int v7; // ebx
  char v9; // [esp+0h] [ebp-4h]

  v9 = 1;
  if ( *a1 == word_1830EA )
  {
    sub_C42B4(10);
    return v9;
  }
  if ( *a1 != word_1830EC || *(int16_t *)(dword_1A08B0 + 2 * word_18315A + 20) == -1 )
  {
    v5 = *a1;
    if ( *a1 != word_1830EE && v5 != word_1830F0 )
    {
      if ( v5 != word_183102 )
      {
        if ( v5 != word_1830F2
          && v5 != word_1830F4
          && v5 != word_1830F6
          && v5 != word_1830F8
          && v5 != word_1830FA
          && v5 != word_1830FC
          && v5 != word_1830FE )
        {
          if ( word_19994C )
          {
            DeactivateAutoFunction_119281();
            AssignAutoFunction_1191CA((int)DrawColoniesScreen_C3D34, 1);
            redrawBackground_182ACA = 1;
            SetPageOff_124D41();
            DrawColoniesScreen_C3D34(a3);
            CopyOffToBack_124DEC();
            sub_124C08();
            sub_CDB18();
            word_19994C = 0;
          }
          else
          {
            v9 = sub_C3F30(a1, a2);
            sub_C47C1(a1, a2);
          }
          return v9;
        }
        sub_C3947();
        v6 = 0;
        do
        {
          v7 = (int16_t)v6++;
          word_1A0534[v7] = -1;
        }
        while ( (int16_t)v6 < 10 );
        word_18315A = 0;
        sub_C42B4(10);
        sub_C2685(10, &word_18315A, &word_18315C);
        sub_C3996();
      }
      redrawBackground_182ACA = 1;
      return v9;
    }
    if ( word_182974 != -1 )
    {
      sub_B9A8C();
      ResetMouseCursor_C0AF4();
    }
    if ( currentScreen_199A08 == returnScreen_199A10 && byte_1827BD )
    {
      currentScreen_199A08 = 25;
    }
    else
    {
      currentScreen_199A08 = word_1A05AC;
      returnScreen_199A10 = word_1A05AC;
    }
    if ( *a1 == word_1830F0 )
      *a1 = word_1830EE;
  }
  else if ( CountPlayerColonies_C5560(currentPlayer_19999C) >= 10 )
  {
    ++word_18315A;
    v4 = CountPlayerColonies_C5560(currentPlayer_19999C);
    redrawBackground_182ACA = 1;
    word_18315C = v4 - 10 - word_18315A;
  }
  return v9;
}
// 1827BD: using guessed type char byte_1827BD;
// 182974: using guessed type int16_t word_182974;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830EA: using guessed type int16_t word_1830EA;
// 1830EC: using guessed type int16_t word_1830EC;
// 1830EE: using guessed type int16_t word_1830EE;
// 1830F0: using guessed type int16_t word_1830F0;
// 1830F2: using guessed type int16_t word_1830F2;
// 1830F4: using guessed type int16_t word_1830F4;
// 1830F6: using guessed type int16_t word_1830F6;
// 1830F8: using guessed type int16_t word_1830F8;
// 1830FA: using guessed type int16_t word_1830FA;
// 1830FC: using guessed type int16_t word_1830FC;
// 1830FE: using guessed type int16_t word_1830FE;
// 183102: using guessed type int16_t word_183102;
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 1A0534: using guessed type int16_t word_1A0534[9];
// 1A05AC: using guessed type int16_t word_1A05AC;
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)


//----- (000C4562) --------------------------------------------------------
void ColoniesScreen_C4562(int a1, int16_t *a2, int a3)
{
  int v3; // eax
  int v4; // eax
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  /* PORT (vlna 121): v originale `var_200 = byte ptr -200h` a `enter 200h,0`,
     tedy 0x200-0xC = 500 B buffer (250 polozek po 2 B) - presne tolik, kolik
     jich `sub_C58D1` plni. IDA z nej udelala JEDEN bajt, takze seznam kolonii
     se zapisoval pod ramec a volane funkce ho hned prepsaly - obrazovka
     COLONIES pak byla prazdna (zadny radek, zadne panely). */
  char v9[500]; // [esp+0h] [ebp-200h] BYREF
  int v10; // [esp+1F4h] [ebp-Ch] BYREF
  char *v11; // [esp+1F8h] [ebp-8h] BYREF
  int v12; // [esp+1FCh] [ebp-4h] BYREF

  v12 = 0;
  v11 = 0;
  dword_1A08B0 = (uint8_t *)v9;   /* vlna 89: byl (int) - orez adresy zasobniku */
  byte_18315F = 0;
  if ( currentScreen_199A08 != returnScreen_199A10 && !byte_1827BD && returnScreen_199A10 != 25 )
    word_1A05AC = returnScreen_199A10;
  LoadColoniesScreenGraphics_C24CA();
  LoadEventNames_C2259();
  nullsub_8();
  sub_C58D1();
  sub_C3947();
  sub_C3996();
  if ( word_1A0546 == -1 )
  {
    word_18315A = 0;
    sub_C24B1();
    sub_C3996();
    sub_C3996();
  }
  SetFontStyleShadow_120CCB(1, (int)&unk_182C2E);
  GetAutoFunction_107AF(&v10);
  SetMouseList_123E6C((int)unk_1828C0, 1);
  DeactivateAutoFunction_119281();
  if ( sub_C5C85() )
  {
    FadeOut_C5BB9();
    a1 = 479;
    Fill_128C32(0, 0, 639, 479, 0);
  }
  LoadPalette_1205E6(1, 0, 255);
  FlicUnpackIfNeeded_12B79D(dword_183106[0]);
  sub_133237();
  if ( sub_C5C85() )
  {
    SetPaletteDarkness_132C80(100);
    ClearPaletteChanged_131922(0, 255);
  }
  ApplyPaletteChanges_131F7B();
  word_182AB7 = word_1A0534[0];
  v3 = 17 * colonies_192B18[word_1A0534[0]].planet;
  byte_182ACE = 1;
  redrawBackground_182ACA = 1;
  selectedStar_199960 = *(uint8_t *)((uint8_t*)planets_1930D4 + v3 + 2);
  sub_CDB18();
  AssignAutoFunction_1191CA((int)DrawColoniesScreen_C3D34, 1);
  DrawColoniesScreen_C3D34(a3);
  ClearPaletteChanged_131922(0, 255);
  sub_124C08();
  v4 = sub_11E718();
  TogglePagesWithAudio_1077D(v4, 255, 255, a2);
  redrawBackground_182ACA = 0;
  v5 = 1;
  FadeIn_C5C44();
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  sub_124C08();
  sub_C3996();
  do
  {
    MarkTime_12C2A0();
    v7 = GetInput_1171AB(0, v5, 255, a1);
    v5 = (int)&v11;
    v12 = v7;
    v11 = GetHoverField_114177();
    if ( !sub_C4343((int16_t *)&v12, (int16_t *)&v11, a3) )
    {
      sub_C683E();
      sub_BF52F();
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      goto LABEL_18;
    }
    DrawColoniesScreen_C3D34(a3);
    if ( redrawBackground_182ACA )
    {
      sub_C3996();
      redrawBackground_182ACA = 0;
    }
    TogglePagesWithAudio_1077D(0, (int)&v11, 255, a2);
    ReleaseTime_12C2C6(1);
  }
  while ( (_WORD)v12 != word_1830EE );
  sub_C683E();
  sub_BF52F();
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  DeactivateHelpList_1196F7();
  SetAutoFunction_107BA(&v10);
LABEL_18:
  byte_182ACE = 0;
}
// C0589: using guessed type int nullsub_8(void);
// 1827BD: using guessed type char byte_1827BD;
// 182AB7: using guessed type int16_t word_182AB7;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACE: using guessed type char byte_182ACE;
// 1830EE: using guessed type int16_t word_1830EE;
// 183106: using guessed type int dword_183106[];
// 18315A: using guessed type int16_t word_18315A;
// 18315F: using guessed type char byte_18315F;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199960: using guessed type int16_t selectedStar_199960;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 1A0534: using guessed type int16_t word_1A0534[9];
// 1A0546: using guessed type int16_t word_1A0546;
// 1A05AC: using guessed type int16_t word_1A05AC;
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)


//----- (000C47C1) --------------------------------------------------------
void sub_C47C1(_WORD *a1, _WORD *a2)
{
  int16_t i; // cx
  int v4; // edx
  int v5; // eax
  int16_t j; // si
  int v7; // eax
  int16_t v8; // ax
  int v10; // [esp+4h] [ebp-4h]

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v4 = i;
    v5 = sub_C48EF(i, i);
    v10 = v5;
    if ( *a1 == word_190178[i] && (int16_t)v5 != -1 )
    {
      for ( j = 0; j < numColonies_199996; ++j )
      {
        v4 = (int)(intptr_t)dword_1A08B0;   /* jen zbytkovy EDX, hodnota se nepouziva */
        v7 = *(int16_t *)(dword_1A08B0 + 2 * j);
        if ( v7 != -1 )
        {
          v4 = v10;
          if ( (_WORD)v10 == (uint16_t)colonies_192B18[v7].planet )
          {
            word_18315A = j;
            while ( *(int16_t *)(dword_1A08B0 + 2 * word_18315A + 18) == -1 )
              sub_C42B4(10);
            v4 = (int)&word_18315A;
            word_18315C = CountPlayerColonies_C5560(currentPlayer_19999C) - 10 - word_18315A;
            sub_C2685(10, &word_18315A, &word_18315C);
            sub_C3996();
            redrawBackground_182ACA = 1;
          }
        }
      }
    }
    if ( *a2 == word_190178[i] )
    {
      v8 = sub_C48EF(i, v4);
      selectedStar_199960 = i;
      if ( v8 != -1 )
        word_182AB7 = (uint16_t)planets_1930D4[v8].colony;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC2A94 je epilog funkce */
}
// 182AB7: using guessed type int16_t word_182AB7;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 190178: using guessed type int16_t word_190178[72];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199960: using guessed type int16_t selectedStar_199960;
// 199996: using guessed type int16_t numColonies_199996;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)


//----- (000C48EF) --------------------------------------------------------
int sub_C48EF( int a1, int a2)
{
  int v3; // ebx
  int v4; // eax
  int16_t i; // ax
  int v6; // esi
  int v7; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 113 * a1 + ((uint8_t*)stars_19306C);
  LOWORD(a2) = *(char *)(v3 + currentPlayer_19999C + 23);
  if ( *(char *)(v3 + currentPlayer_19999C + 23) == -1
    || (v4 = planets_1930D4[*(char *)(v3 + currentPlayer_19999C + 23)].colony, v4 == -1)
    || colonies_192B18[v4].owner )
  {
    for ( i = 0; i < 5; ++i )
    {
      v6 = 113 * a1 + ((uint8_t*)stars_19306C);
      LOWORD(v6) = *(_WORD *)(v6 + 2 * i + 74);
      if ( (int16_t)v6 != -1 )
      {
        v7 = planets_1930D4[(int16_t)v6].colony;
        if ( v7 != -1 && (int8_t)colonies_192B18[v7].owner == currentPlayer_19999C )
          a2 = v6;
      }
    }
  }
  return a2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C49AA) --------------------------------------------------------
int sub_C49AA( int a1, int a2)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = LbxCacheLoad_127C27((int)aColsysdiLbx, 5 * a1 + 11 + a2, lbxCachePool_193174);
  return nullsub_9(v2);
}
// C49C8: using guessed type int nullsub_9(_DWORD);
// 193174: using guessed type int lbxCachePool_193174;


//----- (000C49C9) --------------------------------------------------------
int sub_C49C9(int a1, int a2)
{
  int16_t v2; // di
  int16_t v3; // si
  int16_t v4; // cx
  int16_t *v5; // eax
  int v6; // edx
  uint8_t v7; // al
  int v8; // eax
  int16_t *v9; // eax
  int16_t *v10; // eax
  int16_t *v11; // eax
  int16_t v12; // dx
  int result; // eax
  int v14; // [esp+0h] [ebp-214h]
  _BYTE v15[500]; // [esp+4h] [ebp-210h] BYREF
  int v16; // [esp+1F8h] [ebp-1Ch]
  int v17; // [esp+1FCh] [ebp-18h]
  int v18; // [esp+200h] [ebp-14h]
  int v19; // [esp+204h] [ebp-10h]
  int v20; // [esp+208h] [ebp-Ch]
  int v21; // [esp+20Ch] [ebp-8h]
  uint8_t v22; // [esp+210h] [ebp-4h]

  v14 = a1;   /* wave 181: v14 saved by the prologue (push eax) */
  v2 = a2;
  LOWORD(a1) = dword_19F82C;
  v17 = a1;
  v19 = v14 + 28;
  v18 = 117 - (v14 + 28);
  v3 = 0;
  v21 = 0;
  v20 = a2 + 7;
  do
  {
    v4 = (uint16_t)stars_19306C[(int16_t)v17].planetIndex[(int16_t)v21];
    if ( v4 == -1 )
      goto LABEL_14;
    v5 = (int16_t *)((uint8_t*)planets_1930D4 + 17 * v4);
    v6 = *v5;
    if ( v6 == -1 )
      v7 = *((_BYTE *)v5 + 8);
    else
      v7 = colonies_192B18[v6].climate;
    v22 = v7;
    v8 = (uint8_t*)planets_1930D4 + 17 * v4;
    if ( *(_BYTE *)(v8 + 4) == 3 )
    {
      v9 = (int16_t *)sub_C49AA(v22, *(uint8_t *)(v8 + 5));
    }
    else
    {
      if ( *(_BYTE *)(v8 + 4) == 2 )
      {
        v10 = (int16_t *)LbxCacheLoad_127C27((int)aColsysdiLbx, 62, lbxCachePool_193174);
        v16 = (int16_t)v14 + 15;
        FlicDrawCentered_C5CFF(v14 + 15, v2 + 14 + 24 * v3, v10);
      }
      if ( planets_1930D4[v4].type != 1 )
        goto LABEL_13;
      v9 = (int16_t *)LbxCacheLoad_127C27((int)aColsysdiLbx, 63, lbxCachePool_193174);
    }
    v16 = (int16_t)v14 + 15;
    FlicDrawCentered_C5CFF(v14 + 15, v2 + 14 + 24 * v3, v9);
LABEL_13:
    SetColonyFont_BB04E(1u);
    FormatPlanetSummary_C4B98((int)v15, v4, 1);
    PrintWrappedTextEx_103915(0, (int16_t)v19, (int16_t)v20, (int)v15, (int16_t)v18);   /* wave 182: 0xC4B43 */
LABEL_14:
    v11 = (int16_t *)LbxCacheLoad_127C27((int)aColsysdiLbx, 65, lbxCachePool_193174);
    v20 += 24;
    ++v21;
    v12 = v2 + 14 + 24 * v3++ - 2;
    result = FlicDrawCentered_C5CFF(v14 + 2, v12, v11);
  }
  while ( (int16_t)v21 < 5 );
  return result;
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 19F82C: using guessed type int dword_19F82C;


//----- (000C4B98) --------------------------------------------------------
int FormatPlanetSummary_C4B98(int a1, int a2, int a3)
{
  int v4; // edi
  int16_t v5; // bx
  int v6; // esi
  uint8_t v7; // al
  int v8; // eax
  int v9; // edi
  int16_t v10; // dx
  int16_t v11; // ax
  char *v12; // eax
  uint8_t *v13; // eax
  char *v14; // eax
  int result; // eax
  char *v16; // eax
  char *v17; // eax
  char *v18; // eax
  int v19; // [esp-14h] [ebp-250h]
  int v20; // [esp-10h] [ebp-24Ch]
  int v21; // [esp-10h] [ebp-24Ch]
  int v22; // [esp-Ch] [ebp-248h]
  int v23; // [esp-8h] [ebp-244h]
  int v24; // [esp-8h] [ebp-244h]
  int v25; // [esp-4h] [ebp-240h]
  int v26; // [esp+0h] [ebp-23Ch]
  char v27[500]; // [esp+4h] [ebp-238h] BYREF
  _DWORD v28[5]; // [esp+1F8h] [ebp-44h]
  _DWORD v29[5]; // [esp+20Ch] [ebp-30h]
  _DWORD v30[3]; // [esp+220h] [ebp-1Ch]
  int v31; // [esp+22Ch] [ebp-10h]
  int v32; // [esp+230h] [ebp-Ch]
  int16_t v33; // [esp+234h] [ebp-8h]
  uint8_t v34; // [esp+238h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v26 = a1;   /* wave 181: v26 saved by the prologue (push eax) */
  v33 = a3;
  v4 = 17 * a2;
  v5 = *(_WORD *)(v4 + (uint8_t*)planets_1930D4);
  v30[0] = GetEString_CDF5C(361);
  v30[1] = GetEString_CDF5C(12);
  v30[2] = GetEString_CDF5C(603);
  v29[0] = GetEString_CDF5C(502);
  v29[1] = GetEString_CDF5C(604);
  v29[2] = GetEString_CDF5C(605);
  v29[3] = GetEString_CDF5C(606);
  v29[4] = GetEString_CDF5C(607);
  v28[0] = GetEString_CDF5C(546);
  v28[1] = GetEString_CDF5C(423);
  v28[2] = GetEString_CDF5C(12);
  v28[3] = GetEString_CDF5C(450);
  v28[4] = GetEString_CDF5C(547);
  GetEString_CDF5C(441);
  GetEString_CDF5C(334);
  GetEString_CDF5C(539);
  GetEString_CDF5C(194);
  GetEString_CDF5C(262);
  GetEString_CDF5C(543);
  GetEString_CDF5C(399);
  GetEString_CDF5C(501);
  GetEString_CDF5C(184);
  GetEString_CDF5C(508);
  GetEString_CDF5C(303);
  v6 = GetEString_CDF5C(306);
  v32 = GetEString_CDF5C(186);
  if ( v5 == -1 )
    v7 = *(_BYTE *)(v4 + (uint8_t*)planets_1930D4 + 8);
  else
    v7 = colonies_192B18[v5].climate;
  v34 = v7;
  v8 = (uint8_t*)planets_1930D4 + 17 * a2;
  if ( *(_BYTE *)(v8 + 4) == 3 )
  {
    if ( v5 == -1 )
    {
      strcpy(v27, (char *)GetEString_CDF5C(12));
    }
    else
    {
      if ( v33 != -1 )
        SetPlayerColorFont_BAF3C(v33, colonies_192B18[v5].owner);
      v9 = 361 * v5;
      v10 = *(char *)(v9 + (uint8_t*)colonies_192B18);
      v31 = 17 * a2;
      v25 = (int16_t)sub_E0B4F((int16_t *)(v31 + (uint8_t*)planets_1930D4), v10);   /* wave 182: 0xC4D74 cwde / push eax */
      v23 = *(uint8_t *)(v9 + (uint8_t*)colonies_192B18 + 10);
      v12 = (char *)GetEString_CDF5C(8);
      sprintf(v27, v12, v23, v25);
    }
    v13 = (uint8_t *)(17 * a2 + (uint8_t*)planets_1930D4);
    v24 = v28[v13[10]];
    v22 = v30[v13[6]];
    if ( v5 == -1 )
    {
      v21 = dword_18F990[v34];
      v19 = v29[v13[5]];
      v16 = (char *)GetEString_CDF5C(44);
      return sprintf(v26, v16, (char *)(intptr_t)v19, (char *)(intptr_t)v21, (char *)(intptr_t)v22, (char *)(intptr_t)v24, v27);
    }
    else
    {
      v20 = 3753 * (int8_t)colonies_192B18[v5].owner + (uint8_t*)players_197F98 + 21;
      v14 = (char *)GetEString_CDF5C(41);
      return sprintf(v26, v14, (char *)(intptr_t)v20, (char *)(intptr_t)v22, (char *)(intptr_t)v24, v27);
    }
  }
  else
  {
    if ( *(_BYTE *)(v8 + 4) == 2 )
    {
      v17 = (char *)GetEString_CDF5C(70);
      sprintf(v26, v17, (char *)(intptr_t)v6);
    }
    result = (uint8_t*)planets_1930D4;
    if ( planets_1930D4[a2].type == 1 )
    {
      v18 = (char *)GetEString_CDF5C(70);
      return sprintf(v26, v18, (char *)(intptr_t)v32);
    }
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18F990: using guessed type int dword_18F990[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000C4ED1) --------------------------------------------------------
unsigned int sub_C4ED1( int a1, int a2, int a3)
{
  int v3; // ecx
  unsigned int result; // eax
  int16_t *v5; // eax
  int16_t v6; // dx
  int16_t v7; // di
  _BYTE *v8; // eax
  _BYTE *v9; // [esp-8h] [ebp-30h]
  int16_t v12; // [esp+10h] [ebp-18h]
  int16_t v13; // [esp+14h] [ebp-14h]
  int16_t v14; // [esp+18h] [ebp-10h]
  int16_t i; // [esp+20h] [ebp-8h]

  a1 = (int16_t)a1;   /* eax spilled to var_24 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_28 (word ptr): read as a word */
  v3 = 0;
  v14 = dword_19F82C;
  for ( i = 0; i < 5; ++i )
  {
    result = stars_19306C[v14].planetIndex[i];
    if ( result == -1 )
    {
      ++v3;
      word_19F9CA[i] = -1000;
    }
    else
    {
      v5 = (int16_t *)LbxCacheLoad_127C27(
                        (int)aColsysdiLbx,
                        planets_1930D4[result].size
                      + 5 * planets_1930D4[result].climate
                      + 11,
                        lbxCachePool_193174);
      v6 = v5[1];
      v13 = *v5;
      v9 = (_BYTE *)GetEString_CDF5C(12);
      v7 = v6 / 2 + 24 * v3 + a2 + 14;
      v12 = 24 * v3 + a2 + 14 - v6 / 2;
      word_19F9CA[i] = AddHiddenField_11438B(a1 + 15 - v13 / 2, v12, a1 + 15 + v13 / 2, v7, v9, 0);
      v8 = (_BYTE *)GetEString_CDF5C(12);
      result = AddHiddenField_11438B(a1 + 15 + v13 / 2 + 2, v12, a3 - 2, v7, v8, 0);
      ++v3;
      word_19F9C0[i] = result;
    }
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 19F82C: using guessed type int dword_19F82C;
// 19F9C0: using guessed type int16_t word_19F9C0[5];
// 19F9CA: using guessed type int16_t word_19F9CA[5];


//----- (000C500B) --------------------------------------------------------
void sub_C500B(int a1, int a2)
{
  int16_t v3; // ax
  int16_t *v4; // eax
  int v5; // edx
  uint8_t v6; // dl
  int16_t i; // cx
  int v8; // eax
  int v9; // esi
  int v10; // eax
  int16_t *v11; // eax
  int16_t v12; // [esp+0h] [ebp-8h]
  int16_t v13; // [esp+4h] [ebp-4h]

  v12 = a1;   /* wave 181: v12 saved by the prologue (push eax) */
  v3 = (uint16_t)colonies_192B18[curColony_19F7A8].planet;
  v13 = v3;
  if ( v3 != -1 )
  {
    v4 = (int16_t *)((uint8_t*)planets_1930D4 + 17 * v3);
    v5 = *v4;
    if ( v5 == -1 )
      v6 = *((_BYTE *)v4 + 8);
    else
      v6 = colonies_192B18[v5].climate;
    for ( i = 0; ; ++i )
    {
      v8 = (uint8_t*)planets_1930D4 + 17 * v13;
      if ( i > *(uint8_t *)(v8 + 3) )
        break;
    }
    LbxCacheLoad_127C27((int)aColsysdiLbx, 5 * v6 + 11 + *(uint8_t *)(v8 + 5), lbxCachePool_193174);
    v9 = (int16_t)sub_C5D97(50, 6);
    v10 = LbxCacheLoad_127C27((int)aColsysdiLbx, 64, lbxCachePool_193174);
    FlicSetFrame_12B753(v10, v9);
    v11 = (int16_t *)LbxCacheLoad_127C27((int)aColsysdiLbx, 64, lbxCachePool_193174);
    FlicDrawCentered_C5CFF(v12 + 2, a2 + 14 + 24 * (i - 1) - 2, v11);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC4B92 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000C52F6) --------------------------------------------------------
_DWORD *LoadColonyPopupPictures2_C52F6()
{
  _DWORD *result; // eax

  dword_183194 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 17, mainPool_192ED4);
  dword_18318C = (int)LbxReloadNext_126B42((int)aColpupsLbx, 19, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aColpupsLbx, 20, mainPool_192ED4);
  dword_183190 = (int)result;
  return result;
}
// 18318C: using guessed type int dword_18318C;
// 183190: using guessed type int dword_183190;
// 183194: using guessed type int dword_183194;
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000C534E) --------------------------------------------------------
unsigned int sub_C534E()
{
  int16_t v0; // si
  _BYTE *v1; // eax
  _WORD *v2; // ecx
  int v3; // eax
  _WORD *v4; // ecx
  int v5; // eax
  _WORD *v6; // ecx
  int v7; // eax
  int16_t v8; // di
  unsigned int result; // eax
  _BYTE *v10; // eax
  _BYTE *v11; // [esp-8h] [ebp-10h]
  _BYTE *v12; // [esp-8h] [ebp-10h]
  _BYTE *v13; // [esp-8h] [ebp-10h]
  int16_t v14; // [esp+0h] [ebp-8h]
  int16_t v15; // [esp+4h] [ebp-4h]

  v0 = CountPlayerColonies_C5560(currentPlayer_19999C);
  if ( v0 < 6 )
  {
    word_1A06A4 = -1000;
  }
  else
  {
    v1 = (_BYTE *)GetEString_CDF5C(12);
    word_1A06A4 = sub_115478(449, 75, 0, v0, 0, v0 - 6, 14, 164, (int)&word_18315C, v1, 0);
  }
  v11 = (_BYTE *)GetEString_CDF5C(12);
  v2 = (_WORD *)dword_18318C;
  v3 = GetEString_CDF5C(12);
  v15 = 52;
  word_1A06A8 = (uint16_t)AddButtonField_1151B0(448, 52, v3, v2, v11, 40);
  v12 = (_BYTE *)GetEString_CDF5C(12);
  v4 = (_WORD *)dword_183190;
  v5 = GetEString_CDF5C(12);
  v14 = 83;
  word_1A06AA = (uint16_t)AddButtonField_1151B0(447, 243, v5, v4, v12, 40);
  v13 = (_BYTE *)GetEString_CDF5C(12);
  v6 = (_WORD *)dword_183194;
  v7 = GetEString_CDF5C(12);
  v8 = 0;
  word_1A06A6 = (uint16_t)AddButtonField_1151B0(352, 285, v7, v6, v13, 40);
  do
  {
    result = word_1A08C0[v8];
    if ( result != -1 )
    {
      v10 = (_BYTE *)GetEString_CDF5C(12);
      result = AddHiddenField_11438B(15, v15, 441, v14, v10, 0);
      word_1A08E4[v8] = result;
    }
    v15 += 38;
    ++v8;
    v14 += 38;
  }
  while ( v8 < 6 );
  return result;
}
// 18315C: using guessed type int16_t word_18315C;
// 18318C: using guessed type int dword_18318C;
// 183190: using guessed type int dword_183190;
// 183194: using guessed type int dword_183194;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A06A4: using guessed type int16_t word_1A06A4;
// 1A06A6: using guessed type int16_t word_1A06A6;
// 1A06A8: using guessed type int16_t word_1A06A8;
// 1A06AA: using guessed type int16_t word_1A06AA;
// 1A08C0: using guessed type int16_t word_1A08C0[12];
// 1A08E4: using guessed type int16_t word_1A08E4[];


//----- (000C53C9) --------------------------------------------------------
int sub_C53C9( int a1)
{
  return sub_B4EF6(
           word_1A08C0[a1],
           -1,
           0,
           148,
           38 * a1 + 54,
           441,
           0,
           (int)&unk_1A06AC + 84 * a1,
           &word_1A08D8[a1],
           &word_1A08B4[a1],
           &word_1A08A4[a1]);
}
// 1A08A4: using guessed type _WORD word_1A08A4[6];
// 1A08B4: using guessed type int16_t word_1A08B4[6];
// 1A08C0: using guessed type int16_t word_1A08C0[12];
// 1A08D8: using guessed type _WORD word_1A08D8[6];


//----- (000C5426) --------------------------------------------------------
int sub_C5426( int a1, int a2)
{
  int16_t *v3; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  word_1A08C0[a2] = a1;
  if ( (((int)*(uint8_t *)(((uint8_t*)stars_19306C)
                                 + 113
                                 * planets_1930D4[colonies_192B18[a1].planet].star
                                 + 42) >> currentPlayer_19999C)
      & 1) != 0
    || IsEvent16AtColony_234B8(a1) )
  {
    sub_BB012(4u, 0);
  }
  else
  {
    SetColonyFont_BB04E(4u);
  }
  v3 = GetPlanetName_77B28((uint16_t)colonies_192B18[a1].planet);
  /* vlna 122: asm 0xC54BC - eax=0Fh, edx=26h*radek+36h, ebx=82h, ecx=1Ch */
  sub_10315D(15, 38 * (int16_t)a2 + 54, 130, 28, (int)v3, 0);
  return sub_C53C9(a2);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A08C0: using guessed type int16_t word_1A08C0[12];


//----- (000C54DF) --------------------------------------------------------
int16_t sub_C54DF( int result)
{
  char v1; // cl
  int16_t i; // dx
  int v3; // ebx

  v1 = result;
  if ( (_BYTE)result == 1 )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      v3 = i;
      result = CountPlayerColonies_C5560(i);
      word_1A0694[v3] = result;
    }
  }
  byte_183198 = v1;
  return result;
}
// 183198: using guessed type char byte_183198;
// 199998: using guessed type int16_t numPlayers_199998;
// 1A0694: using guessed type int16_t word_1A0694[8];


//----- (000C5512) --------------------------------------------------------
int16_t sub_C5512( int a1)
{
  int16_t v2; // dx
  int16_t i; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  if ( byte_183198 )
    return word_1A0694[a1];
  for ( i = 0; i < numColonies_199996; ++i )
  {
    if ( (int8_t)colonies_192B18[i].owner == a1 )
      ++v2;
  }
  return v2;
}
// 183198: using guessed type char byte_183198;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;
// 1A0694: using guessed type int16_t word_1A0694[8];


