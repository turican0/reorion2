#include <stdarg.h>
#include "orion_common.h"

/* score, hall of fame, game over (0x9D977 - 0xA0040) */

//----- (0009D977) --------------------------------------------------------
int ComputeScoreBreakdown_9D977( int a1)
{
  int16_t v3; // dx
  int16_t v4; // dx
  int16_t v6; // ax
  int16_t v7; // cx
  int v8; // ebx
  uint16_t v9; // dx
  int v10; // esi
  int16_t v11; // dx
  int v12; // eax
  int16_t v13; // dx
  int v14; // eax
  int16_t v15; // ax
  int16_t *v16; // ebx
  int result; // eax
  int v18; // [esp+0h] [ebp-8h] BYREF
  int v19; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  *(_WORD *)(scoreScreenState_19C7C0 + 118) = sub_9E84C(a1);
  sub_9E90B(a1, &v18, &v19);
  *(_WORD *)(scoreScreenState_19C7C0 + 168) = 5 * v19 + 3 * v18;
  if ( sub_9DB21(a1) )
    v3 = 250;
  else
    v3 = 0;
  *(_WORD *)(scoreScreenState_19C7C0 + 105) = v3;
  if ( sub_9DB39(a1) )
    v4 = 100;
  else
    v4 = 0;
  *(_WORD *)(scoreScreenState_19C7C0 + 162) = v4;
  if ( sub_9EC32(a1) )
    v6 = 100;
  else
    v6 = 0;
  v7 = a1;
  v8 = scoreScreenState_19C7C0;
  *(_WORD *)(scoreScreenState_19C7C0 + 176) = v6;
  v9 = *(_WORD *)(3753 * a1 + (uint8_t*)players_197F98 + 514);
  v10 = (uint8_t)galaxySize_199CB2 + 1;
  *(_WORD *)(v8 + 140) = v9;
  *(_WORD *)(v8 + 108) = 2 * v9 / v10;
  v11 = sub_9E9DA(v7);
  v12 = scoreScreenState_19C7C0;
  *(_WORD *)(scoreScreenState_19C7C0 + 160) = v11;
  *(_WORD *)(v12 + 164) = v11;
  v13 = numPlayers_199998 * (20 * ((uint8_t)galaxySize_199CB2 + 1) + 80) - (stardate_192FD8 + 30536);
  if ( !*(_WORD *)(v12 + 160) )
    v13 = 0;
  v14 = scoreScreenState_19C7C0;
  *(_WORD *)(scoreScreenState_19C7C0 + 172) = v13;
  *(_WORD *)(v14 + 170) = *(_WORD *)(v14 + 164)
                        + *(_WORD *)(v14 + 108)
                        + *(_WORD *)(v14 + 176)
                        + *(_WORD *)(v14 + 105)
                        + *(_WORD *)(v14 + 168)
                        + *(_WORD *)(v14 + 118)
                        + v13
                        + *(_WORD *)(v14 + 162);
  v15 = sub_58F4A(*(uint8_t *)(v14 + 104));
  v16 = (int16_t *)scoreScreenState_19C7C0;
  *(_WORD *)(scoreScreenState_19C7C0 + 182) = v15;
  result = (v16[91] * v16[85] + 50) / 100;
  v16[87] = result;
  return result;
}
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB2: using guessed type char galaxySize_199CB2;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009DB21) --------------------------------------------------------
char sub_9DB21( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return players_197F98[a1].unknown495[1];
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0009DB39) --------------------------------------------------------
char sub_9DB39( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return players_197F98[a1].unknown495[0];
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0009DB51) --------------------------------------------------------
int sub_9DB51( int a1)
{
  uint16_t v2; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  MarkBlock_1112EC((uint8_t*)dword_192EE8, 293);
  scoreScreenState_19C7C0 = (int)(_DWORD*)AllocateFirstBlock_110CEE(dword_192EE8, 293);
  ComputeScoreBreakdown_9D977(a1);
  v2 = *(_WORD *)(scoreScreenState_19C7C0 + 174);
  ReleaseBlock_1113CC((uint8_t*)dword_192EE8, v2);
  return v2;
}
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009DB96) --------------------------------------------------------
int DrawScoreAntaranHomeworld_9DB96()
{
  char *v0; // eax

  v0 = GetHString_7A990(0x153u);
  return DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 105), v0, 0, 0);
}
// 9E207: using guessed type int DrawScoreLine_9E207(_DWORD, _DWORD, _DWORD, _DWORD);
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009DBBB) --------------------------------------------------------
int sub_9DBBB()
{
  return sub_9E3D1(1, 2, *(_WORD *)(scoreScreenState_19C7C0 + 138));
}
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009DBDB) --------------------------------------------------------
int sub_9DBDB()
{
  uint16_t v0; // ax
  char *v1; // eax
  int v3; // [esp-4h] [ebp-54h]
  _BYTE v4[80]; // [esp+0h] [ebp-50h] BYREF

  v3 = *(int16_t *)(scoreScreenState_19C7C0 + 140);
  if ( *(_WORD *)(scoreScreenState_19C7C0 + 140) == 1 )
    v0 = 340;
  else
    v0 = 341;
  v1 = GetHString_7A990(v0);
  sprintf(v4, v1, v3);
  return DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 108), v4, sub_9DBBB, 360);
}
// 9E207: using guessed type int DrawScoreLine_9E207(_DWORD, _DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009DC3F) --------------------------------------------------------
int DrawScoreCouncilVote_9DC3F()
{
  int result; // eax
  char *v1; // edx

  result = scoreScreenState_19C7C0;
  if ( *(int16_t *)(scoreScreenState_19C7C0 + 176) > 0 )
  {
    v1 = GetHString_7A990(0x156u);
    return DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 176), v1, 0, 0);
  }
  return result;
}
// 9E207: using guessed type int DrawScoreLine_9E207(_DWORD, _DWORD, _DWORD, _DWORD);
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009DC76) --------------------------------------------------------
void DrawTotalScore_9DC76()
{
  int v0; // edx
  int16_t v1; // dx
  int v2; // ecx
  int v3; // eax
  int v4; // edi
  int16_t v5; // si
  char *v6; // eax
  int v7; // esi
  int v8; // ecx
  int16_t v9; // di
  int v10; // ecx
  int16_t v11; // si
  char v12[80]; // [esp+0h] [ebp-56h] BYREF
  _BYTE v13[80]; // [esp+50h] [ebp-6h] BYREF
  char v14[12]; // [esp+A0h] [ebp+4Ah] BYREF
  _BYTE v15[8]; // [esp+ACh] [ebp+56h] BYREF
  int v16; // [esp+B4h] [ebp+5Eh]
  int v17; // [esp+B8h] [ebp+62h]
  int v18; // [esp+BCh] [ebp+66h]
  int v19; // [esp+C0h] [ebp+6Ah]
  char *v20; // [esp+C4h] [ebp+6Eh] BYREF
  int v21; // [esp+C8h] [ebp+72h]
  int v22; // [esp+CCh] [ebp+76h]
  int v23; // [esp+D0h] [ebp+7Ah]
  int i; // [esp+D4h] [ebp+7Eh]

  v0 = *(int16_t *)(scoreScreenState_19C7C0 + 178) + 6;
  v16 = v0;
  v18 = v0;
  LOWORD(v0) = *(_WORD *)(scoreScreenState_19C7C0 + 178);
  v19 = v0 + 6;
  SetFontStyle_120BB5(4, scoreScreenState_19C7C0 + 110);
  SetFontCharSpacing_120E8C(1);
  strcpy(v12, GetHString_7A990(0x157u));
  v23 = GetStringWidth_12066F((int)v12);
  v17 = 498;
  v1 = *(_WORD *)(scoreScreenState_19C7C0 + 174);
  i = 140;
  if ( v1 == *(_WORD *)(scoreScreenState_19C7C0 + 170) )
  {
    sprintf(v13, "%d", v1);
  }
  else
  {
    if ( *(int16_t *)(scoreScreenState_19C7C0 + 182) >= 100 )
      sprintf(v14, "%d.%d", *(int16_t *)(scoreScreenState_19C7C0 + 182) / 100, *(int16_t *)(scoreScreenState_19C7C0 + 182) % 100);
    else
      sprintf(v14, ".%d", *(int16_t *)(scoreScreenState_19C7C0 + 182));
    sprintf(v13, "(%d x %s) %d", *(int16_t *)(scoreScreenState_19C7C0 + 170), v14, *(int16_t *)(scoreScreenState_19C7C0 + 174));
  }
  v2 = (int16_t)v18;
  v3 = GetStringWidth_12066F((int)v13);
  v4 = (int16_t)v17;
  v22 = v3 + 2;
  v5 = 500 - (v3 + 2);
  DrawLine_134D2D(v5, (int16_t)v16, (int16_t)v17, v2, 209);
  DrawLine_134D2D(v5, (int16_t)(v16 + 1), v4, (int16_t)(v18 + 1), 210);
  DrawLine_134D2D(v5, (int16_t)(v16 + 2), v4, (int16_t)(v18 + 2), 209);
  GetFontHeight_122259();
  v6 = BuildColorRamp_8E5C5(4u, 208, 209);
  qmemcpy(v15, v6, sizeof(v15));
  LOWORD(v6) = word_179BCB;
  v20 = v6;
  v7 = GetStringWidth_12066F((int)&v20);
  v21 = v7;
  SetFontStyle_120BB5(4, scoreScreenState_19C7C0 + 110);
  LOWORD(v4) = v19;
  v8 = i;
  SetFontCharSpacing_120E8C(1);
  v9 = v4 + 4;
  v8 += 4;
  Print_1212B3(v8, v9, (int)v12);
  SetFontStyle_120BB5(4, (int)v15);
  v10 = v7 + v23 + v8;
  SetFontCharSpacing_120E8C(1);
  for ( i = v10; ; i += v21 )
  {
    v11 = i;
    if ( (int16_t)i >= 500 - (int16_t)v22 )
      break;
    Print_1212B3(i, v9, (int)&v20);
  }
  SetFontStyle_120BB5(4, scoreScreenState_19C7C0 + 110);
  SetFontCharSpacing_120E8C(1);
  Print_1212B3(v11, v9, (int)v13);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D946 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 179BCB: using guessed type int16_t word_179BCB;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009DEF7) --------------------------------------------------------
void sub_9DEF7(int a1, int a2)
{
  int v2 = 0; // eax
  int16_t v3; // si
  int v4; // edx
  int v5 = 0; // eax
  int16_t *v6; // ebx
  int16_t v7; // di
  int16_t v8; // cx
  int16_t v9; // dx
  type_player *v10; // ebx
  int16_t v11; // ax
  int v12; // ebx
  int16_t v13; // dx
  int16_t v14; // ax
  int v15; // ebx
  _BYTE v16[40]; // [esp+0h] [ebp-64h] BYREF
  int v17; // [esp+28h] [ebp-3Ch]
  int v18; // [esp+2Ch] [ebp-38h]
  int v19; // [esp+30h] [ebp-34h]
  int v20; // [esp+34h] [ebp-30h]
  int v21; // [esp+38h] [ebp-2Ch]
  int v22; // [esp+3Ch] [ebp-28h]
  int v23; // [esp+40h] [ebp-24h]
  int v24; // [esp+44h] [ebp-20h]
  int v25; // [esp+48h] [ebp-1Ch]
  int v26; // [esp+4Ch] [ebp-18h]
  int v27; // [esp+50h] [ebp-14h]
  int v28; // [esp+54h] [ebp-10h]
  int v29; // [esp+58h] [ebp-Ch]
  int v30; // [esp+5Ch] [ebp-8h]
  char v31; // [esp+60h] [ebp-4h]

  HIWORD(v2) = HIWORD(scoreScreenState_19C7C0);
  LOWORD(a2) = *(uint8_t *)(scoreScreenState_19C7C0 + 104);
  v3 = 142;
  v28 = a2;
  LOWORD(a2) = *(_WORD *)(scoreScreenState_19C7C0 + 178);
  v31 = 0;
  v4 = a2 + 2;
  v27 = 0;
  v29 = v4;
  LOWORD(v4) = *(_WORD *)(scoreScreenState_19C7C0 + 178);
  LOWORD(v2) = v4;
  v30 = v2;
  v24 = v4 + 1;
  v23 = v2 + 3;
  while ( (int16_t)v27 < numPlayers_199998 )
  {
    v21 = 3753 * (int16_t)v28;
    v20 = 2 * (int16_t)v27;
    if ( *(_WORD *)(v20 + (uint8_t*)players_197F98 + v21 + 498) )
    {
      HIWORD(v5) = HIWORD(scoreScreenState_19C7C0);
      v6 = (int16_t *)(intptr_t)*(uint32_t *)(scoreScreenState_19C7C0 + 4 * players_197F98[(int16_t)v27].picture + 12);
      LOWORD(v5) = v6[1];
      v19 = 3753 * (int16_t)v27;
      v26 = v5;
      v7 = *v6;
      v17 = (int16_t)v29;
      v22 = v3;
      FlicDraw_12A478(v3, v29, (int)v6);
      v25 = v26 + v29;
      SetWindow_128AB6(v22, v17, v7 + v3, (int16_t)(v26 + v29));
      EnableClipping_12B634();
      SetFontStyleOutline_120D79(1, scoreScreenState_19C7C0 + 110);
      SetFontEffectColors_120DED(2, 1);
      SetFontCharSpacing_120E8C(1);
      sprintf(
        v16,
        "%d.%d",
        *(uint16_t *)(v20 + v21 + (uint8_t*)players_197F98 + 498) / 10,
        *(uint16_t *)(v20 + v21 + (uint8_t*)players_197F98 + 498) % 10);
      v17 = (int16_t)v23;
      v8 = v22 + v7 / 2;
      PrintCentered_1210FD(v8, v23, (int)v16);
      SetFontStyleOutline_120D79(1, scoreScreenState_19C7C0 + 110);
      SetFontEffectColors_120DED(2, 1);
      v31 = 1;
      if ( (int16_t)GetStringWidth_12066F(v19 + (uint8_t*)players_197F98 + 1) <= v7 )
      {
        v12 = v19 + (uint8_t*)players_197F98 + 1;
        v13 = v25;
        v14 = GetFontHeight_122259();
        PrintCentered_1210FD(v8, v13 - v14 - 1, v12);
      }
      else
      {
        v9 = v25;
        v10 = players_197F98;
        v11 = GetFontHeight_122259();
        Print_1212B3(v3 + 1, v9 - v11 - 1, v19 + ((int)(intptr_t)v10) + 1);
      }
      ResetWindow_128BE7();
      DisableClipping_12B65C();
      v15 = *(_DWORD *)(scoreScreenState_19C7C0 + 68);
      v17 = (int16_t)v24;
      v18 = (int16_t)(v3 - 1);
      FlicDraw_12A478(v3 - 1, v24, v15);
      DrawFrame_1297C3(v3 - 2, v30, v7 + 3, v26 + 3, 1, 75);
      v3 += v7 + 4;
      DrawFrame_1297C3(v18, v17, v7 + 1, v26 + 1, 1, 15);
    }
    ++v27;
  }
  if ( v31 )
    *(_WORD *)(scoreScreenState_19C7C0 + 178) += v26 + 4;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D945 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E17C) --------------------------------------------------------
void DrawScorePlayersEliminated_9E17C()
{
  uint16_t v0; // ax
  char *v1; // eax
  int v2; // [esp-4h] [ebp-54h]
  char v3[80]; // [esp+0h] [ebp-50h] BYREF

  if ( *(_WORD *)(scoreScreenState_19C7C0 + 136) )
  {
    v2 = *(int16_t *)(scoreScreenState_19C7C0 + 136);
    if ( *(_WORD *)(scoreScreenState_19C7C0 + 136) == 1 )
      v0 = 345;
    else
      v0 = 346;
    v1 = GetHString_7A990(v0);
    sprintf(v3, v1, v2);
  }
  else
  {
    strcpy(v3, GetHString_7A990(0x158u));
  }
  DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 118), v3, sub_9DEF7, 360);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D945 je epilog funkce */
}
// 9E207: using guessed type int DrawScoreLine_9E207(_DWORD, _DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E207) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - one GNN text line: eax = x, edx = text, ebx = callback
   run after it (0 = none); y is the word at +0B2h of the GNN block, which moves down by the
   line height + 2. ecx (a4) is not read. Returns eax: the callback's result or the block. */
int DrawScoreLine_9E207(int a1, int a2, int (*a3)(void), int a4)
{
  int16_t v5; // bx
  int v6;     // [var_8]
  int v7;     // eax

  SetFontStyle_120BB5(4, (int)(intptr_t)(scoreScreenState_19C7C0 + 0x6E));
  SetFontCharSpacing_120E8C(1);
  v5 = *(int16_t *)(scoreScreenState_19C7C0 + 0xB2);
  v6 = v5 + GetFontHeight_122259();   /* 9E23D lea edx, [ebx+eax] */
  sub_9EC4A(140, v5, (int16_t)a1, a2);
  *(int16_t *)(scoreScreenState_19C7C0 + 0xB2) = v6 + 2;
  v7 = (int)scoreScreenState_19C7C0;
  if ( a3 )
    v7 = a3();
  return v7;
}


//----- (0009E27A) --------------------------------------------------------
void DrawScoreBreakdown_9E27A()
{
  int v0; // eax
  char *v1; // eax
  char *v2; // eax
  char *v3; // eax
  char *v4; // eax
  char *v5; // eax
  int v6; // [esp-4h] [ebp-54h]
  _BYTE v7[80]; // [esp+0h] [ebp-50h] BYREF

  if ( *(_BYTE *)(scoreScreenState_19C7C0 + 107) )
  {
    Fill_128C32(0, 0, 639, 479, 0);
    *(_BYTE *)(scoreScreenState_19C7C0 + 107) = 0;
  }
  v0 = FlicDraw_12A478(0, 0, *(_DWORD *)(scoreScreenState_19C7C0 + 4));
  DrawScoreTime_9E68B();
  v6 = *(int16_t *)(scoreScreenState_19C7C0 + 160);
  v1 = GetHString_7A990(0x15Cu);
  sprintf(v7, v1, v6);
  DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 164), v7, sub_9E64A, 360);
  DrawScorePlayersEliminated_9E17C();
  sub_9DBDB();
  v2 = GetHString_7A990(0x15Du);
  DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 168), v2, 0, 360);
  v3 = GetHString_7A990(0x15Bu);
  DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 162), v3, 0, 0);
  v4 = GetHString_7A990(0x153u);
  DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 105), v4, 0, 0);
  if ( *(int16_t *)(scoreScreenState_19C7C0 + 176) > 0 )
  {
    v5 = GetHString_7A990(0x156u);
    DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 176), v5, 0, 0);
  }
  DrawTotalScore_9DC76();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9DB1B je epilog funkce */
}
// 9E207: using guessed type int DrawScoreLine_9E207(_DWORD, _DWORD, _DWORD, _DWORD);
// 9E68B: using guessed type int DrawScoreTime_9E68B(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E3AD) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x9DC6D */
int DrawScoreCapturedOrion_9E3AD(void)
{
  int r1;
  int t2;
  int r3;

  r1 = GetHString_7A990(347);
  t2 = (int16_t)(*(int16_t *)(intptr_t)((int)(intptr_t)scoreScreenState_19C7C0 + 162));
  r3 = DrawScoreLine_9E207(t2, r1, 0, 0);
  return r3;
}
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E3D1) --------------------------------------------------------
int sub_9E3D1( int a1, int a2, int a3)
{
  int16_t v3; // si
  int v4; // eax
  int v5; // ecx
  int v6 = 0; // edi
  _WORD *v7; // eax
  int v8; // eax
  int result; // eax
  int16_t v10; // [esp+0h] [ebp-34h]
  int16_t i; // [esp+8h] [ebp-2Ch]
  int v12; // [esp+Ch] [ebp-28h]
  int v13; // [esp+24h] [ebp-10h]
  int v14; // [esp+28h] [ebp-Ch]
  int16_t v15; // [esp+2Ch] [ebp-8h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v3 = *(_WORD *)(scoreScreenState_19C7C0 + 178);
  v4 = LoadColonyGraphic_BBA8E(13);
  RemapPicture_133C9C(v4, a2);
  v12 = 0;
  v5 = 0;
  LOWORD(v6) = 0;
  v10 = 0;
  if ( a3 >= 48 * a2 )
  {
    if ( a3 >= 58 * a2 )
    {
      if ( a3 >= 72 * a2 )
      {
        if ( a3 >= 97 * a2 )
        {
          v14 = 4;
          v15 = 4;
          v13 = 4;
        }
        else
        {
          v14 = 6;
          v15 = 6;
          v13 = 6;
        }
      }
      else
      {
        v14 = 8;
        v15 = 8;
        v13 = 8;
      }
    }
    else
    {
      v14 = 10;
      v15 = 10;
      v13 = 10;
    }
  }
  else
  {
    v14 = 12;
    v15 = 12;
    v13 = 12;
  }
  for ( i = 0; i < a3; ++i )
  {
    if ( i < 97 * a2 )
    {
      if ( a1 )
        sub_BB53E(*(uint8_t *)(scoreScreenState_19C7C0 + i + 142));
      else
        v7 = (_WORD *)GetColonistIcon_BB4A9(*(_WORD *)(scoreScreenState_19C7C0 + 4 * i + 189), *(_WORD *)(scoreScreenState_19C7C0 + 4 * i + 191));
      if ( a3 > 27 * a2 )
      {
        if ( v10 % 2 )
        {
          LOWORD(v6) = v15;
          sub_12B7E1((int16_t)(v5 + 140), (int16_t)(v3 + v15), v7);
          v8 = v12 + 1;
          v5 += v14;
        }
        else
        {
          sub_12B7E1((int16_t)(v5 + 140), v3, v7);
          v5 += v13;
          v8 = v12 + 1;
          LOWORD(v6) = 0;
        }
        v12 = v8;
        if ( (int16_t)v5 + 24 > 360 )
        {
          v10 = 0;
          v3 += 30;
          v5 = 0;
          LOWORD(v6) = 0;
        }
      }
      else
      {
        v5 = 22 * ((int16_t)v12 % 25);
        v6 = 22 * ((int16_t)v12 / 25);
        sub_12B7E1((int16_t)(v5 + 140), (int16_t)(v6 + v3), v7);
        ++v12;
      }
      ++v10;
    }
  }
  result = scoreScreenState_19C7C0;
  if ( a3 <= 0 )
    *(_WORD *)(scoreScreenState_19C7C0 + 178) += 3;
  else
    *(_WORD *)(scoreScreenState_19C7C0 + 178) = v6 + v3 + 28;
  return result;
}
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E601) --------------------------------------------------------
void DrawScorePopulation_9E601()
{
  char *v0; // eax
  int v1; // [esp-4h] [ebp-54h]
  _BYTE v2[80]; // [esp+0h] [ebp-50h] BYREF

  v1 = *(int16_t *)(scoreScreenState_19C7C0 + 160);
  v0 = GetHString_7A990(0x15Cu);
  sprintf(v2, v0, v1);
  DrawScoreLine_9E207(*(int16_t *)(scoreScreenState_19C7C0 + 164), (int)(intptr_t)v2, (int (*)(void))sub_9E64A, 360);   /* wave 184: 9E645 jmp 9DC35 */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E64A) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x9DBD3 */
int sub_9E64A(void)
{
  int t1;
  int r2;

  t1 = (int16_t)(*(int16_t *)(intptr_t)((int)(intptr_t)scoreScreenState_19C7C0 + 158));
  r2 = sub_9E3D1(0, 4, t1);
  return r2;
}


//----- (0009E664) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x9DC6D */
int DrawScoreTechnology_9E664(void)
{
  int r1;
  int t2;
  int r3;

  r1 = GetHString_7A990(349);
  t2 = (int16_t)(*(int16_t *)(intptr_t)((int)(intptr_t)scoreScreenState_19C7C0 + 168));
  r3 = DrawScoreLine_9E207(t2, r1, 0, 360);
  return r3;
}
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E68B) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - the GNN date line: text 15Eh with the year
   (stardate_192FD8 - 35000) at x = word +0ACh, y = 139; the next line starts at the
   line height + 146. Returns eax = the GNN block (shared epilogue 9DB1B). */
int DrawScoreTime_9E68B(void)
{
  int16_t v1; // cx
  int16_t v2; // bx
  int16_t v3; // esi
  _BYTE v4[80]; // [var_50]

  v1 = *(int16_t *)(scoreScreenState_19C7C0 + 0xAC);
  v2 = (int16_t)stardate_192FD8;
  SetFontStyle_120BB5(4, (int)(intptr_t)(scoreScreenState_19C7C0 + 0x6E));
  SetFontCharSpacing_120E8C(1);
  v2 -= 35000;   /* 9E6B8 sub ebx, 88B8h */
  v3 = GetFontHeight_122259();
  sprintf(v4, GetHString_7A990(0x15Eu), (int)v2);
  sub_9EC4A(140, 139, v1, (int)(intptr_t)v4);
  *(int16_t *)(scoreScreenState_19C7C0 + 0xB2) = v3 + 146;
  return (int)scoreScreenState_19C7C0;
}


//----- (0009E735) --------------------------------------------------------
int sub_9E735( int a1)
{
  uint16_t v1; // bx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = *(_WORD *)((uint8_t*)players_197F98 + 3753 * a1 + 514);
  *(_WORD *)(scoreScreenState_19C7C0 + 140) = v1;
  return 2 * v1 / ((uint8_t)galaxySize_199CB2 + 1);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB2: using guessed type char galaxySize_199CB2;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E76D) --------------------------------------------------------
void sub_9E76D()
{
  int v0; // eax

  byte_199F34 = -16;
  qmemcpy((void *)(scoreScreenState_19C7C0 + 110), BuildColorRamp_8E5C5(4u, 239, 244), 8u);
  v0 = scoreScreenState_19C7C0;
  *(_BYTE *)(scoreScreenState_19C7C0 + 184) = 3;
  *(_BYTE *)(v0 + 185) = 1;
  *(_BYTE *)(v0 + 186) = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D946 je epilog funkce */
}
// 199F34: using guessed type char byte_199F34;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E7C0) --------------------------------------------------------
void sub_9E7C0()
{
  qmemcpy((void *)(scoreScreenState_19C7C0 + 110), BuildColorRamp_8E5C5(4u, 208, 210), 8u);
  qmemcpy((void *)(scoreScreenState_19C7C0 + 128), BuildColorRamp_8E5C5(4u, 208, 210), 8u);
  byte_199F34 = -13;
  qmemcpy((void *)(scoreScreenState_19C7C0 + 120), BuildColorRamp_8E5C5(4u, 208, 210), 8u);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D946 je epilog funkce */
}
// 199F34: using guessed type char byte_199F34;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E84C) --------------------------------------------------------
int sub_9E84C( int a1)
{
  int v1; // ebx
  int16_t v2; // dx

  v1 = 0;
  v2 = 0;
  *(_WORD *)(scoreScreenState_19C7C0 + 136) = 0;
  while ( v2 < numPlayers_199998 )
  {
    if ( *(_WORD *)(3753 * a1 + (uint8_t*)players_197F98 + 2 * v2 + 498) )
    {
      v1 += 50;
      ++*(_WORD *)(scoreScreenState_19C7C0 + 136);
    }
    ++v2;
  }
  return v1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E8C7) --------------------------------------------------------
int sub_9E8C7( int a1)
{
  int16_t v2; // bx
  int16_t i; // dx
  type_colony *v4; // eax

  v2 = 0;
  for ( i = 0; i < numColonies_199996; ++i )
  {
    v4 = &colonies_192B18[i];
    if ( (int8_t)v4->owner == a1 )
      v2 += (uint8_t)(int8_t)v4->population;
  }
  *(_WORD *)(scoreScreenState_19C7C0 + 160) = v2;
  return v2;   /* wave 181: tail loc_9E89C `mov     eax, ebx` */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E90B) --------------------------------------------------------
int sub_9E90B( int a1, _WORD *a2, _WORD *a3)
{
  int16_t v4; // ax
  int result; // eax

  *a2 = 0;
  v4 = 0;
  *a3 = 0;
  do
  {
    if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + v4 + 196) == 3 )
      ++*a2;
    ++v4;
  }
  while ( v4 < 83 );
  result = 0;
  do
  {
    if ( *(_BYTE *)((int16_t)result + 3753 * a1 + (uint8_t*)players_197F98 + 540) )
      ++*a3;
    ++result;
  }
  while ( (int16_t)result < 8 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0009E973) --------------------------------------------------------
int sub_9E973( int a1)
{
  int v2; // [esp+0h] [ebp-8h] BYREF
  int v3; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_9E90B(a1, &v3, &v2);
  return 5 * v2 + 3 * v3;
}


//----- (0009E993) --------------------------------------------------------
int sub_9E993()
{
  if ( *(_WORD *)(scoreScreenState_19C7C0 + 160) )
    return (20 * (int16_t)((uint8_t)galaxySize_199CB2 + 1) + 80) * numPlayers_199998 - (int16_t)(stardate_192FD8 + 30536);
  else
    return 0;
}
// 192FD8: using guessed type int stardate_192FD8;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB2: using guessed type char galaxySize_199CB2;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009E9DA) --------------------------------------------------------
int sub_9E9DA( int a1)
{
  int v2; // edx
  int16_t i; // bx
  int v4; // eax

  v2 = 0;
  for ( i = 0; i < numColonies_199996; ++i )
  {
    v4 = 361 * i + (uint8_t*)colonies_192B18;
    if ( *(char *)v4 == a1 )
    {
      LOWORD(v4) = *(uint8_t *)(v4 + 10);
      v2 += v4;
    }
  }
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (0009EA3B) --------------------------------------------------------
int16_t FinalScoreScreen_9EA3B( int a1, int16_t *a2)
{
  int v3; // ecx
  char v4; // al
  int16_t v5; // dx
  int v6; // ebx
  int v7; // edx
  int v8 = 0; // eax
  int16_t v9; // ax
  int v10; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  DeactivateHelpList_1196F7();
  v3 = 0;
  if ( !LoadHallOfFame_9F4AD() )   /* wave 182: 0x9EA4C test al, al */
    ResetHallOfFame_9F540();
  AssignAutoFunction_1191CA((int)DrawScoreBreakdown_9E27A, 1);
  ClearFields_11C2F0();
  sub_9EB42();
  *(_BYTE *)(scoreScreenState_19C7C0 + 104) = a1;
  v5 = a1;
  ComputeScoreBreakdown_9D977(a1);
  *(_BYTE *)(scoreScreenState_19C7C0 + 187) = -1;
  sub_9E7C0();
  sub_9D7EA();
  sub_9E9DA(a1);
  v6 = GetRandomSeed_12484C();
  sub_9FCF0(v5);
  SetRandomSeed_124820(v6);
  sub_9D816(v5);
  v7 = scoreScreenState_19C7C0 + 107;
  BeginScreen_8F1C4((void (*)(int, int))DrawScoreBreakdown_9E27A, (_BYTE *)(scoreScreenState_19C7C0 + 107), 12);
  LOBYTE(v8) = sub_133237();
  while ( 1 )
  {
    v9 = GetInput_1171AB(0, v7, 12, v3);
    v7 = scoreScreenState_19C7C0;
    if ( v9 == *(_WORD *)(scoreScreenState_19C7C0 + 76) )
      v3 = 1;
    if ( (_WORD)v3 )
      break;
    SetPageOff_124D41();
    DrawScoreBreakdown_9E27A();
    v8 = TogglePagesWithAudio_1077D(0, v7, 12, a2);
  }
  SetPageOff_124D41();
  DrawScoreBreakdown_9E27A();
  CopyOffToBack_124DEC();
  sub_124C08();
  currentScreen_199A08 = returnScreen_199A10;
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  return *(_WORD *)(scoreScreenState_19C7C0 + 174);
}
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009EB42) --------------------------------------------------------
int sub_9EB42()
{
  int v0; // eax
  _DWORD *v1; // eax
  int v2; // eax
  _DWORD *v3; // eax
  int v4; // ebx
  int16_t v5; // si
  int v6; // ecx
  _DWORD *v7; // eax
  _DWORD *v8; // edx
  int result; // eax
  int v10; // ebx

  scoreScreenState_19C7C0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 293);
  memset(scoreScreenState_19C7C0, 0, 293);
  v0 = GetPictureBufferSize_12DAA4(600, 300);
  v1 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v0);
  *(_DWORD *)(scoreScreenState_19C7C0 + 8) = v1;
  CreateBlankPicture_12D8F5(600, 300, (int)v1);
  v2 = GetPictureBufferSize_12DAA4(50, 50);
  dword_19C150 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v2);
  v3 = LbxReloadNext_126B42((int)off_182314, 0, mainPool_192ED4);
  v4 = mainPool_192ED4;
  *(_DWORD *)(scoreScreenState_19C7C0 + 4) = v3;
  v5 = 2;
  v6 = 0;
  *(_DWORD *)(scoreScreenState_19C7C0 + 68) = LbxReloadNext_126B42((int)off_182314, 1, v4);
  do
  {
    v7 = LbxReloadNext_126B42((int)off_182314, v5++, mainPool_192ED4);
    v8 = v7;
    result = scoreScreenState_19C7C0;
    v10 = 4 * (int16_t)v6++;
    *(_DWORD *)(v10 + scoreScreenState_19C7C0 + 12) = v8;
  }
  while ( (int16_t)v6 < 13 );
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182314: using guessed type char *off_182314;
// 192ED4: using guessed type int mainPool_192ED4;
// 19C150: using guessed type int dword_19C150;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009EC32) --------------------------------------------------------
char sub_9EC32( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return players_197F98[a1].unknown495[2];
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0009EC4A) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
/* wave 184: the frame above the moved ebp (Hex-Rays made it arguments a5..a25) */
#pragma pack(push, 1)
typedef struct {
  int a5;
  int a6;
  int a7;
  int a8;
  int a9;
  int a10;
  int a11;
  int a12;
  int a13;
  int a14;
  int a15;
  int a16;
  int a17;
  int a18;
  int a19;
  int a20;
  int a21;
  int a22;
  int a23;
  int a24;
  hr_int128_t a25;
  char pad[8];   /* *(_DWORD *)((char *)&a25 + 14) reaches past a25 */
} frame9EC4A_t;
#pragma pack(pop)
/* the frame fields are 8 and 16 bytes wide: Hex-Rays HIWORD is their top word, not the second word */
#pragma push_macro("HIWORD")
#pragma push_macro("SHIWORD")
#undef HIWORD
#undef SHIWORD
#define HIWORD(x)  (*((unsigned short*)&(x) + sizeof(x) / 2 - 1))
#define SHIWORD(x) (*((short*)&(x) + sizeof(x) / 2 - 1))
int sub_9EC4A(int a1, int a2, int a3, int a4)
{
  char *v25; // eax
  int v26; // ecx
  int16_t v27; // di
  int16_t v28; // si
  char *v30; // [esp+72h] [ebp-46h]
  int16_t v31; // [esp+76h] [ebp-42h]
  int16_t v32; // [esp+7Ah] [ebp-3Eh]
  int16_t v33; // [esp+7Eh] [ebp-3Ah]
  int16_t i; // [esp+7Eh] [ebp-3Ah]
  char v35[54]; // [esp+82h] [ebp-36h] BYREF
  char num9EC4A[16];   /* the %d text Hex-Rays put at &a3 + 2 (a frame slot, not the register argument) */

  frame9EC4A_t frm9EC4A;
  memset(&frm9EC4A, 0, sizeof(frm9EC4A));
#define a5 (frm9EC4A.a5)
#define a6 (frm9EC4A.a6)
#define a7 (frm9EC4A.a7)
#define a8 (frm9EC4A.a8)
#define a9 (frm9EC4A.a9)
#define a10 (frm9EC4A.a10)
#define a11 (frm9EC4A.a11)
#define a12 (frm9EC4A.a12)
#define a13 (frm9EC4A.a13)
#define a14 (frm9EC4A.a14)
#define a15 (frm9EC4A.a15)
#define a16 (frm9EC4A.a16)
#define a17 (frm9EC4A.a17)
#define a18 (frm9EC4A.a18)
#define a19 (frm9EC4A.a19)
#define a20 (frm9EC4A.a20)
#define a21 (frm9EC4A.a21)
#define a22 (frm9EC4A.a22)
#define a23 (frm9EC4A.a23)
#define a24 (frm9EC4A.a24)
#define a25 (frm9EC4A.a25)
  v33 = a1;   /* wave 184: push eax in the prologue */
  v32 = a2;   /* wave 184: push edx in the prologue */
  v31 = a3;   /* wave 184: push ebx in the prologue */
  v30 = a4;   /* wave 184: push ecx in the prologue */
  v25 = BuildColorRamp_8E5C5(4u, 208, 209);
  qmemcpy((char *)&a23 + 2, v25, 8u);
  LOWORD(v25) = word_179BCB;
  *(_DWORD *)((char *)&a25 + 6) = v25;
  v26 = GetStringWidth_12066F((int)&a25 + 6);
  *(_DWORD *)((char *)&a25 + 10) = v26;
  strcpy(v35, v30);
  *(_DWORD *)((char *)&a25 + 2) = GetStringWidth_12066F((int)v35);
  sprintf(num9EC4A, "%d", v31);
  *(_DWORD *)((char *)&a25 + 14) = GetStringWidth_12066F((int)num9EC4A) + 3;
  v27 = v32 + 4;
  SetFontStyle_120BB5(4, scoreScreenState_19C7C0 + 110);
  SetFontCharSpacing_120E8C(1);
  Print_1212B3(v33 + 4, v32 + 4, (int)v35);
  SetFontStyle_120BB5(4, (int)&a23 + 2);
  v28 = v26 + WORD1(a25) + v33 + 4;
  SetFontCharSpacing_120E8C(1);
  for ( i = v28; i < 499 - SHIWORD(a25); i += WORD5(a25) )
    Print_1212B3(i, v27, (int)&a25 + 6);
  SetFontStyle_120BB5(4, scoreScreenState_19C7C0 + 110);
  SetFontCharSpacing_120E8C(1);
  return PrintRight_1210B7(499, v27, (int)num9EC4A);
#undef a5
#undef a6
#undef a7
#undef a8
#undef a9
#undef a10
#undef a11
#undef a12
#undef a13
#undef a14
#undef a15
#undef a16
#undef a17
#undef a18
#undef a19
#undef a20
#undef a21
#undef a22
#undef a23
#undef a24
#undef a25
}
// 9ECDF: inconsistent variable size for '^144.16'
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 179BCB: using guessed type int16_t word_179BCB;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


#pragma pop_macro("HIWORD")
#pragma pop_macro("SHIWORD")

//----- (0009ED88) --------------------------------------------------------
int16_t CalcPlayerScore_9ED88( int a1)
{
  MarkBlock_1112EC(mainPool_192ED4, 293);
  scoreScreenState_19C7C0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 293);
  memset(scoreScreenState_19C7C0, 0, 293);
  *(_BYTE *)(scoreScreenState_19C7C0 + 104) = a1;
  ComputeScoreBreakdown_9D977(a1);
  ReleaseBlock_1113CC(mainPool_192ED4, 0);
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return *(_WORD *)(scoreScreenState_19C7C0 + 174);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009EDE1) --------------------------------------------------------
int LoadScoreGraphics_9EDE1()
{
  _DWORD *v0; // eax
  int v1; // ebx
  _DWORD *v2; // edx
  int result; // eax

  scoreScreenState_19C7C0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 293);
  memset(scoreScreenState_19C7C0, 0, 293);
  v0 = LbxReloadNext_126B42((int)aScoreLbx, 15, mainPool_192ED4);
  v1 = mainPool_192ED4;
  *(_DWORD *)(scoreScreenState_19C7C0 + 72) = v0;
  v2 = LbxReloadNext_126B42((int)aScoreLbx, 16, v1);
  result = scoreScreenState_19C7C0;
  *(_DWORD *)scoreScreenState_19C7C0 = v2;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009EE43) --------------------------------------------------------
void DrawHallOfFameScreen_9EE43()
{
  int16_t v0; // di
  int16_t i; // si
  int16_t v2; // si
  int v3; // ebx
  int v4; // edx
  int v5; // eax
  char v6; // cl
  int16_t v7; // ax
  char *v8; // ebx
  int16_t v9; // ax
  int v10; // ecx
  int16_t v11; // cx
  int16_t v12; // ax
  int16_t v13; // si
  _BYTE *v14; // ebx
  int16_t v15; // [esp+Ch] [ebp-24h]
  char v16; // [esp+10h] [ebp-20h]
  int16_t v17; // [esp+14h] [ebp-1Ch]
  int16_t v18; // [esp+18h] [ebp-18h]
  int16_t v19; // [esp+1Ch] [ebp-14h]
  int16_t v20; // [esp+20h] [ebp-10h]
  int16_t v21; // [esp+2Ch] [ebp-4h]

  v0 = 4;
  v17 = 2;
  v18 = 2;
  for ( i = 0; i < 10; ++i )
  {
    v15 = *(_WORD *)(scoreScreenState_19C7C0 + 4 * i + 255);
    FitFontToWidth_8FDA1((int)&byte_19C6F8[20 * v15], scoreScreenState_19C7C0 + 110, 4, 2, -1, 67, 1);
    if ( GetFontStyle_8F64C() < v0 )
      v0 = GetFontStyle_8F64C();
    if ( GetFontCharSpacing_8F645() < v17 )
      v17 = GetFontCharSpacing_8F645();
    FitFontToWidth_8FDA1((int)&unk_19C7C6 + 15 * (uint8_t)byte_19C6EE[v15], scoreScreenState_19C7C0 + 110, 4, 2, -1, 86, 1);
    if ( GetFontStyle_8F64C() < v0 )
      v0 = GetFontStyle_8F64C();
    if ( GetFontCharSpacing_8F645() < v18 )
      v18 = GetFontCharSpacing_8F645();
  }
  if ( *(_BYTE *)(scoreScreenState_19C7C0 + 107) || *(char *)(scoreScreenState_19C7C0 + 187) < -2 )
  {
    *(_BYTE *)(scoreScreenState_19C7C0 + 187) = -1;
    Fill_128C32(0, 0, 639, 479, 0);
    FlicDraw_12A478(0, 0, *(_DWORD *)(scoreScreenState_19C7C0 + 72));
    word_19994C = 0;
  }
  v20 = 0;
  v19 = 135;
  do
  {
    v2 = v19;
    v21 = *(_WORD *)(scoreScreenState_19C7C0 + 4 * v20 + 255);
    if ( v21 == word_19C7C4 )
      v16 = *(_BYTE *)(scoreScreenState_19C7C0 + 184);
    else
      v16 = 0;
    v3 = 1;
    *(_BYTE *)(scoreScreenState_19C7C0 + 120) = *(_BYTE *)(scoreScreenState_19C7C0 + 110);
    do
    {
      v4 = scoreScreenState_19C7C0;
      v5 = (int16_t)v3;
      v6 = v16 + *(_BYTE *)(scoreScreenState_19C7C0 + (int16_t)v3++ + 110);
      *(_BYTE *)(scoreScreenState_19C7C0 + v5 + 120) = v6;
    }
    while ( (int16_t)v3 < 8 );
    SetFontStyle_120BB5(4, v4 + 120);
    SetFontCharSpacing_120E8C(1);
    SetWindow_128AB6(164, v19, 281, (int16_t)(v19 + 20));
    EnableClipping_12B634();
    Print_1212B3(164, v19, (int)&byte_19C5FE[20 * v21]);
    if ( language_199CAE )
    {
      SetFontStyle_120BB5(v0, scoreScreenState_19C7C0 + 120);
      SetFontCharSpacing_120E8C(v17);
    }
    SetWindow_128AB6(292, v19, 354, (int16_t)(v19 + 20));
    EnableClipping_12B634();
    v7 = GetFontHeight_122259();
    Print_1212B3(292, v19 + 16 - v7, (int)&byte_19C6F8[20 * v21]);
    if ( language_199CAE )
    {
      SetFontStyle_120BB5(v0, scoreScreenState_19C7C0 + 120);
      SetFontCharSpacing_120E8C(v18);
    }
    SetWindow_128AB6(364, v19, 449, (int16_t)(v19 + 20));
    EnableClipping_12B634();
    v8 = (char *)&unk_19C7C6 + 15 * (uint8_t)byte_19C6EE[v21];
    v9 = GetFontHeight_122259();
    Print_1212B3(364, v19 + 16 - v9, (int)v8);
    if ( language_199CAE )
    {
      SetFontStyle_120BB5(4, scoreScreenState_19C7C0 + 120);
      SetFontCharSpacing_120E8C(1);
    }
    v10 = (int16_t)(v19 + 20);
    v19 += 29;
    SetWindow_128AB6(458, v2, 500, v10);
    EnableClipping_12B634();
    ++v20;
    PrintNumberRight_121153(500, v2, word_19C6C6[v21], v10);
  }
  while ( v20 < 10 );
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  if ( !*(_BYTE *)(scoreScreenState_19C7C0 + 107) )
  {
    SetWindow_128AB6(0, 0, 640, 480);
    EnableClipping_12B634();
    v11 = GetMouseX_123ABA();
    v12 = GetMouseY_123AE7();
    v13 = v12;
    if ( v11 > 636 )
      v11 = 636;
    if ( v12 > 476 )
      v13 = 476;
    FlicDraw_12A478(v11, v13, *(_DWORD *)scoreScreenState_19C7C0);
    ResetWindow_128BE7();
    DisableClipping_12B65C();
  }
  if ( word_19C7C4 > -1 && word_19C7C4 < 10 )
  {
    v14 = (_BYTE *)scoreScreenState_19C7C0;
    ++*(_BYTE *)(scoreScreenState_19C7C0 + 186);
    if ( !((uint8_t)v14[186] % 6) )
    {
      v14[184] += v14[185];
      if ( (char)v14[184] == -1 )
      {
        v14[185] = 1;
LABEL_40:
        v14[186] = 0;
        goto LABEL_41;
      }
      if ( v14[184] == 6 )
      {
        v14[185] = -1;
        goto LABEL_40;
      }
    }
  }
LABEL_41:
  *(_BYTE *)(scoreScreenState_19C7C0 + 107) = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D945 je epilog funkce */
}
// 19994C: using guessed type int16_t word_19994C;
// 199CAE: using guessed type char language_199CAE;
// 19C6C6: using guessed type int16_t word_19C6C6[];
// 19C7C0: using guessed type int scoreScreenState_19C7C0;
// 19C7C4: using guessed type int16_t word_19C7C4;


//----- (0009F286) --------------------------------------------------------
void HallOfFameScreen_9F286( int a1, int a2, int a3, int a4)
{
  int v4; // ebx
  char v5; // al
  int16_t v6; // ax
  int v7 = 0; // edx
  int v8; // eax
  int16_t v9; // cx
  uint16_t v10; // dx
  int v11; // eax
  int16_t v12; // si
  int v13; // eax

  word_19C7C4 = a1;
  strcpy(byte_19C7C6, (char *)GetEString_CDF5C(545));
  strcpy(byte_19C7D5, (char *)GetEString_CDF5C(280));
  strcpy(byte_19C7E4, (char *)GetEString_CDF5C(190));
  strcpy(byte_19C7F3, (char *)GetEString_CDF5C(318));
  v4 = 0;
  strcpy((char *)word_19C802, (char *)GetEString_CDF5C(328));
  if ( LoadHallOfFame_9F4AD() )   /* wave 182: 0x9F31F test al, al */
    v6 = word_19C5FC;
  else
    v6 = 0;
  if ( v6 != 130 )
    ResetHallOfFame_9F540();
  sub_113E92();
  DeactivateHelpList_1196F7();
  LoadHallOfFame_9F4AD();
  HIWORD(v7) = 0;
  AssignAutoFunction_1191CA((int)DrawHallOfFameScreen_9EE43, 1);
  LoadScoreGraphics_9EDE1();
  DrawHallOfFameList_9F981();
  *(_WORD *)(scoreScreenState_19C7C0 + 78) = -1000;
  while ( 1 )
  {
    v8 = scoreScreenState_19C7C0;
    LOWORD(v7) = *(_WORD *)(scoreScreenState_19C7C0 + 78);
    *(_WORD *)(scoreScreenState_19C7C0 + 82) = v7;
    v9 = GetInput_1171AB(v8, v7, v4, a4);
    v10 = (uint16_t)GetHoverField_114177();
    v11 = scoreScreenState_19C7C0;
    *(_WORD *)(scoreScreenState_19C7C0 + 78) = v10;
    if ( v10 != *(_WORD *)(v11 + 82) )
      *(_BYTE *)(v11 + 187) = -1;
    if ( v9 == *(_WORD *)(scoreScreenState_19C7C0 + 76) )
    {
      v4 = 1;
    }
    else if ( v9 == *(_WORD *)(scoreScreenState_19C7C0 + 80) )
    {
      ResetHallOfFame_9F540();
      word_19C7C4 = -1;
      *(_WORD *)(scoreScreenState_19C7C0 + 180) = 0;
      DrawHallOfFameList_9F981();
    }
    v7 = 0;
    do
    {
      a4 = 2 * (int16_t)v7;
      v12 = *(_WORD *)(scoreScreenState_19C7C0 + 78);
      if ( v12 == *(_WORD *)(a4 + scoreScreenState_19C7C0 + 84)
        && v12 == *(_WORD *)(scoreScreenState_19C7C0 + 82)
        && *(int16_t *)(scoreScreenState_19C7C0 + 180) > 1000 )
      {
        *(_BYTE *)(scoreScreenState_19C7C0 + 187) = v7;
      }
      ++v7;
    }
    while ( (int16_t)v7 < 10 );
    if ( (_WORD)v4 )
    {
      FadeOut_C5BB9();
      currentScreen_199A08 = returnScreen_199A10;
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      // vlna 58: `JUMPOUT` je NO-OP, takze se po kliknuti neodeslo zpet do
      // menu - smycka bezela dal a prekreslovala uz UVOLNENOU obrazovku
      // (FadeOut_C5BB9/ClearFields_11C2F0/DeactivateAutoFunction_119281 jsou uklid), coz uzivatel videl jako
      // CERNOU OBRAZOVKU. `loc_9D946` je jen epilog -> navrat.
      return;
    }
    SetPageOff_124D41();
    DrawHallOfFameScreen_9EE43();
    TogglePagesWithAudio_1077D(0, v7, v4, word_19C802);
  }
}
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 19C5FC: using guessed type int16_t word_19C5FC;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;
// 19C7C4: using guessed type int16_t word_19C7C4;
// 19C802: using guessed type int16_t word_19C802[8];


//----- (0009F447) --------------------------------------------------------
int sub_9F447(int16_t *a1, int16_t *a2)
{
  int v2; // ebx
  int v3; // ecx
  int v4; // esi
  int v5; // edx
  int result; // eax

  v2 = *a1;
  v3 = *a2;
  v4 = a1[1];
  v5 = a2[1];
  result = 0;
  if ( v2 > v3 )
    return -1;
  if ( v2 < v3 )
    return 1;
  if ( v2 == v3 )
  {
    if ( v4 > v5 )
      return -1;
    if ( v4 < v5 )
      return 1;
  }
  return result;
}


//----- (0009F47A) --------------------------------------------------------
int sub_9F47A(int16_t *a1, int16_t *a2)
{
  int v2; // ebx
  int v3; // ecx
  int v4; // esi
  int v5; // edx
  int result; // eax

  v2 = *a1;
  v3 = *a2;
  v4 = a1[1];
  v5 = a2[1];
  result = 0;
  if ( v2 > v3 )
    return 1;
  if ( v2 < v3 )
    return -1;
  if ( v2 == v3 )
  {
    if ( v4 > v5 )
      return 1;
    if ( v4 < v5 )
      return -1;
  }
  return result;
}


//----- (0009F4AD) --------------------------------------------------------
int8_t LoadHallOfFame_9F4AD()
{
  int v0; // eax
  int v1; // esi
  _BYTE v2[40]; // [esp+0h] [ebp-28h] BYREF

  // PORT (vlna 58): `unk_179BCD` NENI promenna, ale RETEZEC "rb" - IDA ho
  // nechala jako nepojmenovane bajty (asm: `unk_171BCD db 72h,62h,0` hned za
  // `word_171BCB`, viz Debug/diss/Orion2.exe.asm), takze v portu z nej vznikl
  // jednobajtovy `_UNKNOWN` placeholder s nulou. Do fopen se tim predaval
  // PRAZDNY mod -> Debug Assertion `*mode != 0` v fopen.cpp pri HALL OF FAME.
  // Sesterska funkce sub_9F505 ma na tomtez miste normalne `aWb_2` = "wb".
  v0 = fopen(aHofM2, "rb");
  v1 = v0;
  if ( v0 )
  {
    fread(&word_19C5FC, 452, 1, v0);
    fclose(v1);
    sub_9FBE9((int)v2);
    // vlna 58: asm dela `lea eax, [ebp+var_28]` znovu i pred timhle volanim -
    // sub_9FC27 dostava TENTYZ buffer (dekompilator ten argument zahodil).
    sub_9FC27((int)v2);
    return 1;   /* wave 182: 0x9F4FE mov al, 1 */
  }
  return 0;   /* wave 182: 0x9F4CA xor al, al */
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 19C5FC: using guessed type int16_t word_19C5FC;


//----- (0009F505) --------------------------------------------------------
int sub_9F505()
{
  int result; // eax
  int v1; // esi

  result = fopen(aHofM2, aWb_2);
  v1 = result;
  if ( result )
  {
    fwrite(&word_19C5FC, 452, 1, result);
    return fclose(v1);
  }
  return result;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 19C5FC: using guessed type int16_t word_19C5FC;


//----- (0009F540) --------------------------------------------------------
void ResetHallOfFame_9F540()
{
  int v0; // eax
  int v1; // ecx
  int16_t v2; // dx
  int16_t v3; // ax
  int v4; // ebx
  int16_t v5; // dx
  int16_t i; // dx
  char *v7; // ebx
  int16_t v8; // cx
  char *v9; // ecx
  int16_t v10; // dx
  int16_t v11; // ax
  int v12; // ebx
  int v13; // ecx
  int v14; // ebx
  char *v15; // esi
  _WORD v16[14]; // [esp+0h] [ebp-40h]
  char v17[20]; // [esp+1Ch] [ebp-24h] BYREF
  int v18; // [esp+30h] [ebp-10h]
  int v19; // [esp+34h] [ebp-Ch]
  int v20; // [esp+38h] [ebp-8h]
  int v21; // [esp+3Ch] [ebp-4h]

  v18 = fopen(aHofM2, aWb_2);
  v19 = 10;
  memset(&word_19C5FC, 0, 452);
  word_19C5FC = 130;
  v0 = 0;
  do
  {
    v16[(int16_t)v0] = v0;
    ++v0;
  }
  while ( (int16_t)v0 < 13 );
  v1 = 0;
  while ( 1 )
  {
    v2 = Random_1247A0(0xBu) + 1;
    v3 = Random_1247A0(0xBu) + 1;
    if ( v2 != v3 )
    {
      v4 = v2;
      v5 = v16[v2];
      v16[v4] = v16[v3];
      v16[v3] = v5;
    }
    if ( (int16_t)++v1 >= 10 )
    {
      for ( i = 2; i < 10; ++i )
      {
        v7 = &aMoise[20 * (int16_t)(Random_1247A0(8u) + 1)];
        v8 = Random_1247A0(8u) + 1;
        strcpy(v17, v7);
        v9 = &aMoise[20 * v8];
        strcpy(v7, v9);
        strcpy(v9, v17);
      }
      v21 = 0;
      v20 = 125 * v19 + 250;
      do
      {
        v10 = 15 * (Random_1247A0((int16_t)v19 + 1) - 1);
        v11 = Random_1247A0(5u);
        v12 = (int16_t)v21;
        word_19C6C6[(int16_t)v21] = v20 + v10 + 10 * v11;
        v13 = v12;
        byte_19C6EE[v12] = v12 % 5;
        v14 = 20 * v12;
        strcpy(&byte_19C5FE[v14], &aMoise[v14]);
        if ( (int16_t)v21 >= 2 )
          v15 = (char *)dword_192630[(int16_t)v16[v13]];
        else
          v15 = (char *)dword_192644[0];
        strcpy(&byte_19C6F8[v14], v15);
        v20 -= 125;
        ++v21;
        --v19;
      }
      while ( (int16_t)v21 < 10 );
      if ( v18 )
      {
        fwrite(&word_19C5FC, 452, 1, v18);
        fclose(v18);
      }
      // vlna 58: `JUMPOUT` je NO-OP, takze se rizeni vratilo na zacatek
      // `while (1)` a cely blok bezel znovu - `v19` se pritom uz nenastavuje
      // na 10, jen dal klesa, takze druhy pruchod zavolal
      // `Random_1247A0((int16_t)v19 + 1)` s nulou -> DELENI NULOU (0xC0000094).
      // `locret_9D945` je pritom jen epilog (`leave; pop ...; retn`).
      return;
    }
  }
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 192630: using guessed type int dword_192630[];
// 192644: using guessed type int dword_192644[];
// 19C5FC: using guessed type int16_t word_19C5FC;
// 19C6C6: using guessed type int16_t word_19C6C6[];


//----- (0009F712) --------------------------------------------------------
void GameOverScreen_9F712(int a1, int16_t *a2)
{
  int v2; // ecx
  int v3; // ebx
  int v4 = 0; // eax
  int16_t v5; // si
  int16_t v6; // dx
  int64_t v7; // rax
  int v8; // edx
  char *v9; // eax
  char *v10; // eax
  int v11; // edx
  int16_t v12; // si
  char *v13; // edi
  char *v14; // esi
  int v15; // ecx
  char *v16; // edi
  int v17; // [esp-4h] [ebp-31Eh]
  char v18[500]; // [esp+0h] [ebp-31Ah] BYREF
  _BYTE v19[200]; // [esp+1F4h] [ebp-126h] BYREF
  _BYTE v20[200]; // [esp+2BCh] [ebp-5Eh] BYREF
  int v21; // [esp+384h] [ebp+6Ah]
  int v22; // [esp+388h] [ebp+6Eh]
  int v23; // [esp+38Ch] [ebp+72h]
  int v24; // [esp+390h] [ebp+76h]
  int v25; // [esp+394h] [ebp+7Ah]
  char v26; // [esp+398h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  v3 = -1;
  LOWORD(v4) = FinalScoreScreen_9EA3B(a1, a2);
  v25 = v4;
  v26 = 0;
  AssignAutoFunction_1191CA((int)nullsub_15, 1);
  v5 = 0;
  scoreScreenState_19C7C0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 293);
  v6 = 0;
  while ( 1 )
  {
    if ( v5 < word_19C6C6[v6] )
      v5 = word_19C6C6[v6];
    if ( ++v6 >= 10 )
    {
      HIDWORD(v7) = 0;
      sub_9FBE9(scoreScreenState_19C7C0 + 253);
      while ( 1 )
      {
        v23 = 4 * SWORD2(v7);
        if ( (int16_t)v25 >= *(int16_t *)(v23 + scoreScreenState_19C7C0 + 253) )
          LOWORD(v3) = *(_WORD *)(v23 + scoreScreenState_19C7C0 + 255);
        ++HIDWORD(v7);
        if ( SWORD2(v7) >= 10 )
        {
          if ( (int16_t)v3 > -1 )
          {
            v8 = 3753 * (int16_t)v2;
            if ( *(_BYTE *)(v8 + (uint8_t*)players_197F98 + 3689) )
            {
              v3 = -1;
              CopyHString_8F6DF(0x17u, v18);
              HIDWORD(v7) = 1;
              sub_77433(v18);
              v26 = 1;
              SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
            }
            else
            {
              v17 = v8 + (uint8_t*)players_197F98 + 1;
              if ( v5 > (int16_t)v25 )
              {
                v10 = GetHString_7A990(0x28u);
                v7 = sprintf(v20, v10, v17);
                LODWORD(v7) = v20;
              }
              else
              {
                v9 = GetHString_7A990(0x27u);
                v7 = sprintf(v19, v9, v17);
                LODWORD(v7) = v19;
              }
              sub_77433(v7);
            }
            if ( !v26 )
            {
              v24 = 0;
              while ( (int16_t)v3 > (int16_t)v24 )
              {
                v11 = (int16_t)v24;
                v21 = 20 * ((int16_t)v24 + 1);
                v22 = 20 * (int16_t)v24;
                strcpy(&byte_19C5FE[v22], &byte_19C5FE[v21]);
                v12 = word_19C6C8[v11];
                ++v24;
                word_19C6C6[v11] = v12;
                v13 = &byte_19C6F8[v22];
                word_19C6DA[v11] = word_19C6DC[v11];
                v14 = &byte_19C6F8[v21];
                byte_19C6EE[v11] = byte_19C6EF[v11];
                strcpy(v13, v14);
              }
              v15 = 3753 * (int16_t)v2;
              HIDWORD(v7) = (int16_t)v3;
              v22 = 20 * (int16_t)v3;
              strcpy(&byte_19C5FE[v22], (char *)(v15 + (uint8_t*)players_197F98 + 1));
              word_19C6C6[(int16_t)v3] = v25;
              v2 = (uint8_t*)players_197F98 + v15;
              LOBYTE(v7) = difficulty_199CB0;
              v16 = &byte_19C6F8[v22];
              word_19C6DA[(int16_t)v3] = *(uint8_t *)(v2 + 37);
              byte_19C6EE[(int16_t)v3] = v7;
              strcpy(v16, (char *)(v2 + 21));
            }
          }
          if ( (int16_t)v3 > -1 && !v26 )
            sub_9F505();
          HallOfFameScreen_9F286(v3, SHIDWORD(v7), v3, v2);
          currentScreen_199A08 = 10;
          lastScreen_199F19 = 14;
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9DEEB je epilog funkce */
        }
      }
    }
  }
}
// 77433: using guessed type int sub_77433(_DWORD);
// FE8D4: using guessed type int nullsub_15(_DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199CB0: using guessed type char difficulty_199CB0;
// 199F19: using guessed type char lastScreen_199F19;
// 19C6C6: using guessed type int16_t word_19C6C6[];
// 19C6C8: using guessed type int16_t word_19C6C8[9];
// 19C6DA: using guessed type int16_t word_19C6DA[];
// 19C6DC: using guessed type int16_t word_19C6DC[9];
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009F981) --------------------------------------------------------
void DrawHallOfFameList_9F981()
{
  int v0; // eax
  int v1; // edx
  int v2; // eax
  int v3; // ecx
  int16_t v4; // bx
  int16_t v5; // di
  int v6; // esi
  int16_t v7; // dx
  int16_t v8; // ax
  int16_t v9; // dx
  int v10; // eax
  int16_t v11; // ax
  char *v12; // eax
  int16_t *v13; // edi
  int v14; // eax
  int v15 = 0; // eax
  void *v16; // eax
  int v17; // [esp-4h] [ebp-8h]
  int v18; // [esp+0h] [ebp-4h]

  ClearFields_11C2F0();
  v0 = scoreScreenState_19C7C0;
  *(_BYTE *)(scoreScreenState_19C7C0 + 187) = -2;
  v1 = 0;
  *(_BYTE *)(v0 + 107) = 1;
  do
  {
    v2 = (int16_t)v1;
    v3 = scoreScreenState_19C7C0;
    v4 = word_19C6C6[(int16_t)v1];
    *(_WORD *)(scoreScreenState_19C7C0 + 4 * (int16_t)v1 + 255) = v1;
    ++v1;
    *(_WORD *)(v3 + 4 * v2 + 253) = v4;
  }
  while ( (int16_t)v1 < 10 );
  v5 = 153;
  v18 = 131;
  v6 = 0;
  // vlna 58: dohledany komparator (asm DrawHallOfFameList_9F981: `mov ecx, offset sub_9F447`)
  qsort((void *)(uintptr_t)(v3 + 253), 10, 4,
        (int (*)(const void *, const void *))sub_9F447);
  do
  {
    v7 = v18;
    v18 += 29;
    v8 = AddHiddenField_11438B(139, v7, 155, v5, &unk_179BDA, 0);
    v5 += 29;
    v9 = v8;
    v10 = (int16_t)v6++;
    *(_WORD *)(scoreScreenState_19C7C0 + 2 * v10 + 84) = v9;
  }
  while ( (int16_t)v6 < 10 );
  v11 = AddHiddenField_11438B(0, 0, 639, 479, asc_179BAA, 41);
  byte_199F34 = -16;
  *(_WORD *)(scoreScreenState_19C7C0 + 76) = v11;
  v12 = BuildColorRamp_8E5C5(4u, 239, 244);
  v17 = scoreScreenState_19C7C0 + 110;
  qmemcpy((void *)(scoreScreenState_19C7C0 + 110), v12, 8u);
  v13 = (int16_t *)v17;
  v14 = scoreScreenState_19C7C0;
  *(_BYTE *)(scoreScreenState_19C7C0 + 184) = 3;
  *(_BYTE *)(v14 + 185) = 1;
  *(_BYTE *)(v14 + 186) = 0;
  *(_WORD *)(scoreScreenState_19C7C0 + 80) = sub_11ADB4((int)aC_3, 239);
  sub_1172D4();
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  FadeOut_C5BB9();
  SetPageOff_124D41();
  LOBYTE(v15) = Fill_128C32(0, 0, 639, 479, 0);
  TogglePagesWithAudio_1077D(0, 0, 639, v13);
  LoadPalette_1205E6(12, 0, 255);
  MarkPaletteChanged_1318D4(0, 255);
  ApplyPaletteChanges_131F7B();
  SetPaletteDarkness_132C80(100);
  strcpy(byte_19C7C6, (char *)GetEString_CDF5C(545));
  strcpy(byte_19C7D5, (char *)GetEString_CDF5C(280));
  strcpy(byte_19C7E4, (char *)GetEString_CDF5C(190));
  strcpy(byte_19C7F3, (char *)GetEString_CDF5C(318));
  strcpy((char *)word_19C802, (char *)GetEString_CDF5C(328));
  SetPageOff_124D41();
  DrawHallOfFameScreen_9EE43();
  ClearPaletteChanged_131922(0, 255);
  FadeIn_C5C44();
  v16 = CopyOffToBack_124DEC();
  TogglePagesWithAudio_1077D((int)v16, 255, 255, word_19C802);
  sub_1172FC();
  FlicUnpackIfNeeded_12B79D(*(_DWORD *)(scoreScreenState_19C7C0 + 72));
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D945 je epilog funkce */
}
// 199F34: using guessed type char byte_199F34;
// 19C6C6: using guessed type int16_t word_19C6C6[];
// 19C7C0: using guessed type int scoreScreenState_19C7C0;
// 19C802: using guessed type int16_t word_19C802[8];


//----- (0009FBE9) --------------------------------------------------------
int sub_9FBE9(int a1)
{
  int v2; // edx
  int v3; // eax
  int16_t v4; // bx

  v2 = 0;
  do
  {
    v3 = (int16_t)v2;
    v4 = word_19C6C6[(int16_t)v2];
    *(_WORD *)(a1 + 4 * (int16_t)v2 + 2) = v2;
    ++v2;
    *(_WORD *)(a1 + 4 * v3) = v4;
  }
  while ( (int16_t)v2 < 10 );
  // PORT (vlna 58): dekompilator ZAHODIL 4. argument qsort - porovnavaci
  // funkci, kterou Watcom predava v ECX (asm: `mov ecx, offset sub_9F47A`
  // tesne pred `call qsort_`). Volani se tremi argumenty se diky implicitni
  // deklaraci `int qsort()` prelozilo, ale CRT dostalo jako komparator smeti
  // -> `__debugbreak` v ucrtbased pri otevreni HALL OF FAME.
  // `a1` je v dekompilatu `int`, proto explicitni pretypovani na ukazatel -
  // implicitni deklarace by predala jen 32 bitu.
  qsort((void *)(uintptr_t)a1, 10, 4,
        (int (*)(const void *, const void *))sub_9F47A);
  return a1;
}
// 19C6C6: using guessed type int16_t word_19C6C6[];


//----- (0009FC27) --------------------------------------------------------
// PORT (vlna 58): funkce bere v EAX UKAZATEL na serazene pole, ktere pred ni
// naplnil `sub_9FBE9` - asm LoadHallOfFame_9F4AD dela dvakrat po sobe
// `lea eax, [ebp+var_28]` a vola nejdriv sub_9FBE9, pak sub_9FC27. Hex-Rays
// ten registrovy argument zahodila a nechala z nej NEINICIALIZOVANY lokal
// (`v6`, u nej i vlastni poznamka "variable 'v6' is possibly undefined"),
// takze se cetlo ze smeti -> pad na adrese 0x2 pri HALL OF FAME.
// V asm se argument uklada hned na zacatku (`push eax` za `enter`) do
// var_1D4 a smycka z nej cte `add eax, [ebp+82h+var_1D4]`.
// Navratovou hodnotu funkce nenastavuje (`al` si plni az volajici), proto 0.
char sub_9FC27(int a1)
{
  int v0; // edx
  int v1; // ecx
  int v2; // eax
  char *v3; // edi
  char *v4; // esi
  int v6 = a1; // [esp+0h] [ebp-152h] - vlna 58: byl to registrovy argument
  _WORD v7[226]; // [esp+4h] [ebp-14Eh] BYREF
  int v8; // [esp+1C8h] [ebp+76h]
  int v9; // [esp+1CCh] [ebp+7Ah]
  int v10; // [esp+1D0h] [ebp+7Eh]

  v10 = 0;
  v7[0] = word_19C5FC;
  do
  {
    v0 = (int16_t)v10;
    v1 = *(int16_t *)(v6 + 4 * (int16_t)v10 + 2);
    v8 = 20 * v1;
    v2 = 20 * (int16_t)v10++;
    v9 = v2;
    strcpy((char *)&v7[1] + v2, &byte_19C5FE[20 * v1]);
    LOWORD(v2) = word_19C6DA[v1];
    v7[v0 + 101] = word_19C6C6[v1];
    v3 = (char *)&v7[126] + v9;
    v7[v0 + 111] = v2;
    v4 = (char *)&unk_19C6F8 + v8;
    *((_BYTE *)&v7[121] + v0) = byte_19C6EE[v1];
    strcpy(v3, v4);
  }
  while ( (int16_t)v10 < 10 );
  qmemcpy(&word_19C5FC, v7, 0x1C4u);
  return 0;
}
// 19C5FC: using guessed type int16_t word_19C5FC;
// 19C6C6: using guessed type int16_t word_19C6C6[];
// 19C6DA: using guessed type int16_t word_19C6DA[];


//----- (0009FCF0) --------------------------------------------------------
void sub_9FCF0( int a1)
{
  int v3; // esi
  int16_t i; // bx
  int v5; // eax
  int16_t v6; // di
  int v7; // ebx
  int16_t v8; // si
  int v9; // edx
  uint16_t v10; // dx
  char *v11; // eax
  int v12; // eax
  int16_t k; // bx
  unsigned int v14; // edi
  int16_t v15; // dx
  int16_t v16; // cx
  char *v17; // eax
  int16_t v18; // si
  int v19; // edi
  int v20; // eax
  _WORD *v21; // ecx
  _WORD v22[14]; // [esp+0h] [ebp-38h] BYREF
  int v23; // [esp+1Ch] [ebp-1Ch]
  char v24; // [esp+20h] [ebp-18h]
  int v25; // [esp+24h] [ebp-14h]
  _DWORD *v26; // [esp+28h] [ebp-10h]
  int v27; // [esp+2Ch] [ebp-Ch]
  int16_t j; // [esp+30h] [ebp-8h]
  char v29; // [esp+34h] [ebp-4h]

  v29 = 0;
  v3 = 0;
  for ( i = 0; i < numColonies_199996; ++i )
  {
    v25 = 361 * i;
    v5 = v25 + (uint8_t*)colonies_192B18;
    if ( a1 == *(char *)(v25 + (uint8_t*)colonies_192B18) )
    {
      LOWORD(v5) = *(uint8_t *)(v5 + 10);
      v3 += v5;
    }
  }
  v27 = v3;
  memset(v22, 0, sizeof(v22));
  v6 = 0;
  MarkBlock_1112EC(mainPool_192ED4, 0);
  v7 = 5 * (int16_t)v3;
  v8 = 0;
  v9 = 0;
  v26 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  memset(v26, 0, v7);
  while ( v8 < numColonies_199996 && !v29 )
  {
    v9 = (uint8_t*)colonies_192B18;
    if ( (int8_t)colonies_192B18[v8].owner == a1 )
    {
      for ( j = 0; ; ++j )
      {
        v9 = 361 * v8;
        v12 = v9 + (uint8_t*)colonies_192B18;
        LOWORD(v9) = *(uint8_t *)(v9 + (uint8_t*)colonies_192B18 + 10);
        if ( (int16_t)v9 <= j || v29 )
          break;
        v10 = players_197F98[*(_DWORD *)(v12 + 4 * j + 12) & 0xF].picture;
        if ( v10 < 0xEu )
        {
          if ( v6 == (_WORD)v27 )
          {
            v29 = 1;
          }
          else
          {
            ++v22[(int16_t)v10];
            v11 = (char *)v26 + 5 * v6;
            *(_WORD *)v11 = v8;
            ++v6;
            v11[2] = v10;
            v11[3] = j;
          }
        }
      }
    }
    ++v8;
  }
  for ( k = 0; k < (int16_t)v27; ++k )
  {
    v14 = (int16_t)v27;
    v15 = Random_1247A0((int16_t)v27) - 1;
    v16 = Random_1247A0(v14) - 1;
    v17 = (char *)v26 + 5 * v15;
    v23 = *(_DWORD *)v17;
    v24 = v17[4];
    v9 = (int)v26 + 5 * v16;
    *(_DWORD *)v17 = *(_DWORD *)v9;
    v17[4] = *(_BYTE *)(v9 + 4);
    *(_DWORD *)v9 = v23;
    *(_BYTE *)(v9 + 4) = v24;
  }
  v18 = 0;
  while ( 1 )
  {
    if ( (int16_t)v22[v18] > 0 )
    {
      v19 = (160 * (int16_t)v22[v18] / (int16_t)v27 + 5) / 10;
      v20 = *(int16_t *)(scoreScreenState_19C7C0 + 158);
      v9 = v20 + v19;
      if ( v20 + v19 > 16 && v19 > 1 )
        v19 = 16 - v20;
      j = 0;
      while ( j < v19 && *(int16_t *)(scoreScreenState_19C7C0 + 158) < 16 )
      {
        v21 = (_WORD *)(scoreScreenState_19C7C0 + 189 + 4 * *(int16_t *)(scoreScreenState_19C7C0 + 158));
        v9 = v18;
        sub_9FF36((int)v26, v18, v27, v21, v21 + 1);
        ++j;
        ++*(_WORD *)(scoreScreenState_19C7C0 + 158);
      }
    }
    if ( ++v18 >= 14 )
    {
      ReleaseBlock_1113CC(mainPool_192ED4, v9);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9D945 je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009FF36) --------------------------------------------------------
int16_t sub_9FF36(int a1, int a2, int a3, _WORD *a4, int16_t *a5)
{
  int v5; // esi
  int16_t v6; // dx
  char v7; // bl
  int16_t v10; // [esp+4h] [ebp-14h]
  int16_t v11; // [esp+8h] [ebp-10h]
  int16_t v13; // [esp+10h] [ebp-8h]
  char v14; // [esp+14h] [ebp-4h]

  v5 = a1;
  v14 = 0;
  v13 = -1;
  v10 = -1;
  v6 = 0;
  v7 = 0;
  v11 = 0;
  while ( !v7 )
  {
    a1 = v5 + 5 * v6;
    if ( *(uint8_t *)(a1 + 2) == a2 )
    {
      if ( v13 == -1 )
      {
        v13 = *(_WORD *)a1;
        v10 = *(uint8_t *)(a1 + 3);
      }
      a1 = v5 + 5 * v6;
      if ( !*(_BYTE *)(a1 + 4) )
      {
        v14 = 1;
        v7 = 1;
        *a4 = *(_WORD *)a1;
        LOWORD(a1) = *(uint8_t *)(a1 + 3);
        v11 = v6;
        *a5 = a1;
      }
    }
    if ( ++v6 == a3 )
      v7 = 1;
  }
  if ( v14 )
  {
    a1 = 5 * v11;
    *(_BYTE *)(v5 + a1 + 4) = 1;
  }
  else if ( a4 == (_WORD *)-1 )
  {
    *(_WORD *)0xFFFFFFFF = v13;
    LOWORD(a1) = v10;
    *a5 = v10;
  }
  return a1;
}


//----- (0009FFEC) --------------------------------------------------------
int sub_9FFEC(uint8_t *a1, uint8_t *a2)
{
  return *a1 - *a2;
}


//----- (0009FFF5) --------------------------------------------------------
int sub_9FFF5(int a1)
{
  int16_t *v1; // ebx
  int result; // eax

  v1 = (int16_t *)a1;
  *(_WORD *)(a1 + 27) = *(_WORD *)a1;
  if ( *(_WORD *)(a1 + 8) >= *(_WORD *)(a1 + 10) )
    a1 = (*(int16_t *)(a1 + 10) * *(int16_t *)(a1 + 14) + *(int16_t *)(a1 + 10) - 1) / *(int16_t *)(a1 + 8);
  else
    LOWORD(a1) = *(_WORD *)(a1 + 14);
  v1[3] = a1;
  sub_A0125(v1);
  result = sub_A0040((int)v1);
  v1[6] = result;
  return result;
}


//----- (000A0040) --------------------------------------------------------
int sub_A0040(int a1)
{
  int v1; // esi
  int v3; // [esp+4h] [ebp-4h]

  v1 = 0;
  if ( *(int16_t *)(a1 + 8) > 0 )
  {
    v3 = *(int16_t *)(a1 + 14);
    v1 = 10
       * (v3 - (int16_t)(*(_WORD *)a1 + *(int16_t *)(a1 + 6) / 2))
       / (int16_t)(10 * v3 * *(uint8_t *)(a1 + 26) / *(int16_t *)(a1 + 8));
    if ( (int16_t)v1 + *(int16_t *)(a1 + 10) > *(int16_t *)(a1 + 8)
      || *(_WORD *)(a1 + 8) > *(_WORD *)(a1 + 10)
      && (int16_t)(*(_WORD *)(dword_1975C4 + 14) - (*(int16_t *)(dword_1975C4 + 6) / 2 + *(_WORD *)dword_1975C4))
       + *(int16_t *)(a1 + 6) >= v3 )
    {
      LOWORD(v1) = *(_WORD *)(a1 + 8) - *(_WORD *)(a1 + 10);
    }
    if ( (int16_t)v1 <= 0 )
      return 0;
    else
      return (int16_t)v1;
  }
  return v1;
}
// 1975C4: using guessed type int dword_1975C4;


