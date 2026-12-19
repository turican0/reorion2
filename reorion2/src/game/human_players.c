#include <stdarg.h>
#include "orion_common.h"

/* human players screen (0x625CA - 0x63D0A) */

//----- (000625CA) --------------------------------------------------------
_DWORD *LoadHumanPlayersGraphics_625CA()
{
  _DWORD *result; // eax

  dword_19B87C = (int)LbxReload_126AFD((int)off_17CF22, 0, mainPool_192ED4);
  dword_19B874 = (int)LbxReloadNext_126B42((int)off_17CF22, 11, mainPool_192ED4);
  dword_19B878 = (int)LbxReloadNext_126B42((int)off_17CF22, 12, mainPool_192ED4);
  dword_19B86C = (int)LbxReloadNext_126B42((int)off_17CF22, 13, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)off_17CF22, 14, mainPool_192ED4);
  dword_19B870 = (int)result;
  return result;
}
// 17CF22: using guessed type char *off_17CF22;
// 192ED4: using guessed type int mainPool_192ED4;
// 19B86C: using guessed type int dword_19B86C;
// 19B870: using guessed type int dword_19B870;
// 19B874: using guessed type int dword_19B874;
// 19B878: using guessed type int dword_19B878;
// 19B87C: using guessed type int dword_19B87C;


//----- (0006264E) --------------------------------------------------------
void *sub_6264E(int16_t *a1)
{
  int v1; // ebx
  int v2; // eax

  FadeOut_C5BB9();
  LoadPalette_1205E6(11, 0, 255);
  MarkPaletteChanged_1318D4(0, 255);
  ApplyPaletteChanges_131F7B();
  SetPaletteDarkness_132C80(100);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  SetPageOff_124D41();
  v1 = dword_19B87C;
  FlicDraw_12A478(0, 0, dword_19B87C);
  v2 = ClearPaletteChanged_131922(0, 255);
  TogglePagesWithAudio_1077D(v2, 255, v1, a1);
  FadeIn_C5C44();
  SetPageBack_124D7A();
  FlicDraw_12A478(0, 0, dword_19B87C);
  return CopyBackToOff_124E36();
}
// 19B87C: using guessed type int dword_19B87C;


//----- (000626D6) --------------------------------------------------------
int16_t DrawHumanPlayersScreen_626D6()
{
  int v0; // eax
  int v1; // ebx
  int v2; // edi
  int v3; // esi
  int v4; // ecx
  int v5; // edi
  int i; // esi
  _BYTE *v7; // edx
  int16_t result; // ax
  _BYTE v9[8]; // [esp+0h] [ebp-28h]
  _BYTE v10[8]; // [esp+8h] [ebp-20h] BYREF
  _BYTE v11[8]; // [esp+10h] [ebp-18h] BYREF
  int v12; // [esp+18h] [ebp-10h]
  int v13; // [esp+1Ch] [ebp-Ch]
  int v14; // [esp+20h] [ebp-8h]
  int v15; // [esp+24h] [ebp-4h]

  v14 = (640 - *(int16_t *)dword_19B874) / 2;
  v13 = (480 - *(int16_t *)(dword_19B874 + 2)) / 2;
  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    v9[v1] = -89;
  }
  while ( (int16_t)v0 < 8 );
  FlicDraw_12A478(v14, v13, dword_19B874);
  qmemcpy(v11, BuildColorRamp_8E5C5(1u, 154, 156), sizeof(v11));
  qmemcpy(v10, BuildColorRamp_8E5C5(1u, 154, 159), sizeof(v10));
  v2 = v14;
  v3 = v13;
  SetFontStyleShadow_120CCB(1, (int)v10);
  v4 = 0;
  v5 = v2 + 14;
  for ( i = v3 + 70; ; i += 9 )
  {
    result = (uint8_t)optNumPlayers_199CB1;
    if ( (int16_t)v4 >= (uint8_t)optNumPlayers_199CB1 )
      break;
    v15 = v5;
    v12 = i;
    if ( (int16_t)v4 >= word_19B880 )
      v7 = v11;
    else
      v7 = v10;
    SetFontStyleShadow_120CCB(1, (int)v7);
    PrintNumber_12102B((int16_t)v15, (int16_t)v12, (int16_t)v4 + 1, v4);
    ++v4;
  }
  return result;
}
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 19B874: using guessed type int dword_19B874;
// 19B880: using guessed type int16_t word_19B880;


//----- (000627DD) --------------------------------------------------------
int sub_627DD(_WORD *a1, int16_t *a2, _WORD *a3)
{
  int v4; // eax
  int v6; // [esp+4h] [ebp-8h]
  int16_t v7; // [esp+8h] [ebp-4h]

  LoadHumanPlayersGraphics_625CA();
  if ( word_19B880 > 0 )
    sub_6264E(a2);
  ClearFields_11C2F0();
  v6 = (640 - *(int16_t *)dword_19B874) / 2;
  v4 = (480 - *(int16_t *)(dword_19B874 + 2)) / 2;
  v7 = v4;
  if ( word_19B880 >= 8 )
    *a1 = -1000;
  else
    *a1 = (uint16_t)AddButtonField_1151B0(v6 + 125, v4 + 99, (int)&unk_178FD8, (_WORD *)dword_19B878, &unk_178FD8, 40);
  *a2 = (uint16_t)AddButtonField_1151B0(v6 + 125, v7 + 136, (int)&unk_178FD8, (_WORD *)dword_19B86C, &unk_178FD8, 40);
  *a3 = (uint16_t)AddButtonField_1151B0(v6 + 140, v7 + 200, (int)&unk_178FD8, (_WORD *)dword_19B870, asc_178FD9, 40);
  return AssignAutoFunction_1191CA((int)DrawHumanPlayersScreen_626D6, 2);
}
// 19B86C: using guessed type int dword_19B86C;
// 19B870: using guessed type int dword_19B870;
// 19B874: using guessed type int dword_19B874;
// 19B878: using guessed type int dword_19B878;
// 19B880: using guessed type int16_t word_19B880;


//----- (000628E2) --------------------------------------------------------
void HumanPlayersScreen_628E2(int16_t *a1)
{
  int16_t *v1; // ebx
  int v2; // eax
  int v3; // ecx
  int64_t v4; // rax
  char *v5; // eax
  int16_t v6; // ax
  uint16_t v7; // ax
  char *v8; // eax
  int16_t v9; // ax
  int16_t v10; // bx
  int v11; // esi
  int v12; // [esp-10h] [ebp-120h]
  int v13; // [esp-8h] [ebp-118h]
  _BYTE v14[200]; // [esp+0h] [ebp-110h] BYREF
  char v15[20]; // [esp+C8h] [ebp-48h] BYREF
  char v16[20]; // [esp+DCh] [ebp-34h] BYREF
  _BYTE *v17; // [esp+F0h] [ebp-20h]
  int v18; // [esp+F4h] [ebp-1Ch] BYREF
  int16_t v19; // [esp+F8h] [ebp-18h] BYREF
  int v20; // [esp+FCh] [ebp-14h]
  int v21; // [esp+100h] [ebp-10h]
  int v22; // [esp+104h] [ebp-Ch]
  int16_t v23; // [esp+108h] [ebp-8h] BYREF
  int v24; // [esp+10Ch] [ebp-4h]

  word_1999AA = 3;
  sub_627DD(&v18, &v23, &v19);
  v1 = (int16_t *)dword_19B874;
  v20 = (640 - *(int16_t *)dword_19B874) / 2;
  v2 = (480 - *(int16_t *)(dword_19B874 + 2)) / 2;
  v21 = 0;
  word_19B880 = 0;
  v24 = v2;
  MarkBlock_1112EC((uint8_t*)dword_192EE8, 3753);
  v3 = 0;
  LODWORD(v4) = (_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 3753);
  v17 = (_BYTE *)v4;
  HIDWORD(v4) = MemClear_127776((_BYTE *)v4, 0xEA9u);
  while ( 1 )
  {
    if ( (_WORD)v3 )
    {
      ClearFields_11C2F0();
      ReleaseBlock_1113CC((uint8_t*)dword_192EE8, SHIDWORD(v4));
      DeactivateAutoFunction_119281();
      if ( (_WORD)v3 == 2 )
      {
        InitNewGame_12479((uint8_t)difficulty_199CB0, (uint8_t)galaxySize_199CB2,
                     (uint8_t)galaxyAge_199CB3, (uint8_t)optNumPlayers_199CB1,
                     (uint8_t)byte_199CB4, (uint8_t)byte_199CB5);
        currentScreen_199A08 = 17;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x627D6 je epilog funkce */
    }
    v22 = GetInput_1171AB(v4, SHIDWORD(v4), (int)v1, v3);
    if ( !word_19B880 )
      v22 = v18;
    if ( (_WORD)v22 == v19 )
    {
      currentScreen_199A08 = 15;
      v3 = 1;
    }
    if ( (_WORD)v22 == v23 )
    {
      if ( word_19B880 == 1 )
      {
        v5 = GetHString_7A990(0xA2u);
        v6 = ConfirmDialog_77658((int)v5);   /* wave 182: YES/NO answer was dropped */
        if ( v6 )
        {
          gameMode_199F3A = 0;
LABEL_11:
          v3 = 2;
          goto LABEL_17;
        }
      }
      else
      {
        strcpy(v15, GetHString_7A990(0xA5u));
        if ( (uint8_t)optNumPlayers_199CB1 - word_19B880 == 1 )
          v7 = 164;
        else
          v7 = 165;
        strcpy(v16, GetHString_7A990(v7));
        a1 = (int16_t *)v16;
        v13 = (uint8_t)optNumPlayers_199CB1 - word_19B880;
        v12 = word_19B880;
        v8 = GetHString_7A990(0xA3u);
        v4 = sprintf(v14, v8, v12, v15, v13, v16);
        v4 = ConfirmDialog_77658((int)v14);   /* wave 182: YES/NO answer was dropped */
        if ( (_WORD)v4 )
          goto LABEL_11;
      }
      SetPageBack_124D7A();
      v1 = (int16_t *)dword_19B87C;
      HIDWORD(v4) = 0;
      FlicDraw_12A478(0, 0, dword_19B87C);
      CopyBackToOff_124E36();
    }
LABEL_17:
    LODWORD(v4) = v22;
    if ( (_WORD)v22 == (_WORD)v18 )
    {
      currentPlayer_19999C = v21;
      /* vlna 69: asm HumanPlayersScreen_628E2 predava alokovany zaznam (0EA9h = 3753 B) */
      v9 = RaceSelectScreen_5C510((int)(intptr_t)v17, a1);   /* wave 184: 62AAF mov eax, [var_20] - the allocated record */
      v10 = v9;
      sub_6FB88(v20, v24);   /* 62ABD movsx eax, [var_14]; edx = [var_4] */
      if ( v10 )
      {
        v11 = 3753 * (int16_t)v21;
        MemCopy_12779E((_BYTE *)(v11 + (uint8_t*)players_197F98), v17, 0xEA9u);
        ++v21;
        ++word_19B880;
        *(_BYTE *)(v11 + (uint8_t*)players_197F98 + 40) = 100;
      }
      else if ( !word_19B880 )
      {
        v3 = 1;
        currentScreen_199A08 = 15;
      }
      v1 = &v19;
      v4 = __PAIR64__(&v23, sub_627DD(&v18, &v23, &v19));
      LOWORD(v4) = (uint8_t)optNumPlayers_199CB1;
      if ( (uint8_t)optNumPlayers_199CB1 == word_19B880 )
        v3 = 2;
    }
    if ( !(_WORD)v3 )
    {
      SetPageOff_124D41();
      LOWORD(v4) = DrawHumanPlayersScreen_626D6();
      LODWORD(v4) = TogglePagesWithAudio_1077D(v4, SHIDWORD(v4), (int)v1, a1);
    }
  }
}
// 62AFF: conditional instruction was optimized away because bx.2==0
// 12479: using guessed type _DWORD InitNewGame_12479(_DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999AA: using guessed type int16_t word_1999AA;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 199CB2: using guessed type char galaxySize_199CB2;
// 199CB3: using guessed type char galaxyAge_199CB3;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;
// 199F3A: using guessed type char gameMode_199F3A;
// 19B874: using guessed type int dword_19B874;
// 19B87C: using guessed type int dword_19B87C;
// 19B880: using guessed type int16_t word_19B880;


//----- (00062BB7) --------------------------------------------------------
int sub_62BB7()
{
  return (10 * (numStars_19999A / 2) / numPlayers_199998 + 9) / 10 - 1;
}
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00062BE1) --------------------------------------------------------
/* wave 182: loc_62BE1 - qsort comparator of sub_63156 (dword at +3) */
int sub_62BE1(const void *a1, const void *a2)
{
  return *(const int *)((const char *)a2 + 3) - *(const int *)((const char *)a1 + 3);
}


//----- (00062BEA) --------------------------------------------------------
int sub_62BEA(int a1)
{
  int16_t i; // cx
  int result; // eax
  int16_t j; // bx
  int v5; // eax
  int v6; // edx

  for ( i = 0; i < 72; ++i )
  {
    result = memset(a1 + 288 * i, -1, 288);
    if ( i < numStars_19999A )
    {
      for ( j = 0; j < numStars_19999A; ++j )
      {
        if ( i == j )
        {
          result = a1 + 288 * j;
          *(_DWORD *)(result + 4 * j) = 0;
        }
        else
        {
          v5 = CalcStarDistance_EBEB7(i, j);   /* wave 182: result was dropped */
          v6 = v5;
          result = a1 + 288 * i;
          *(_DWORD *)(result + 4 * j) = v6;
        }
      }
    }
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00062C70) --------------------------------------------------------
void sub_62C70(int a1, int16_t *a2)
{
  int v2; // ebx
  int v3; // eax
  int i; // edx
  int v5; // eax
  int v6; // eax
  int v7; // esi
  int v8; // ebx
  int v9; // esi
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int j; // ebx
  int16_t *v17; // [esp+0h] [ebp-4h]

  SetRandomSeed_124820(dword_199CB6);
  GetRandomSeed_12484C();
  MarkBlock_1112EC(mainPool_192ED4, 34048);
  dword_19B888 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 34048);
  dword_19B884 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 20736);
  dword_19B894 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 360);
  dword_19B890 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 72);
  dword_19B88C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 968);
  memset(dword_19B888, 0, 34048);
  memset(dword_19B884, 0, 20736);
  memset(dword_19B894, -1, 360);
  memset(dword_19B890, -1, 72);
  v2 = 968;
  v3 = memset(dword_19B88C, -1, 968);
  for ( i = 0; (int16_t)i < numPlayers_199998; ++i )
  {
    a1 = 3753 * (int16_t)i;
    LOWORD(a1) = *(_WORD *)(a1 + (uint8_t*)players_197F98 + 41);
    v5 = 17 * (int16_t)a1;
    LOWORD(v5) = *(uint8_t *)((uint8_t*)planets_1930D4 + v5 + 2);
    v17 = (int16_t *)v5;
    v6 = 0;
    do
    {
      v7 = 10 * (int16_t)v6++;
      *(_WORD *)(v7 + dword_19B888 + 4256 * (int16_t)i + 663) = -1;
    }
    while ( (int16_t)v6 < 360 );
    v8 = 0;
    do
    {
      v9 = 4256 * (int16_t)i + dword_19B888;
      v10 = (int16_t)v8;
      *(_WORD *)(v9 + 4 * (int16_t)v8++ + 370) = 9999;
      *(_WORD *)(v9 + 4 * v10 + 368) = -1;
    }
    while ( (int16_t)v8 < 72 );
    v2 = (int16_t)v17;
    a2 = v17;
    *(_WORD *)(v9 + 4 * (int16_t)v17 + 368) = (_WORD)v17;
    *(_BYTE *)((int16_t)v17 + dword_19B890) = i;
    v3 = 10 * (int16_t)a1;
    *(_BYTE *)(v9 + v3 + 656) = 1;
    *(_BYTE *)(v9 + v3 + 665) = 1;
    *(_DWORD *)(v9 + v3 + 659) = -32766;
    *(_WORD *)(v9 + v3 + 663) = a1;
  }
  ServiceAudioTick_FE8BE(v3, i, v2, a2);
  v11 = sub_62BEA(dword_19B884);
  ServiceAudioTick_FE8BE(v11, i, v2, a2);
  sub_63577(0, i, v2, a1);
  ServiceAudioTick_FE8BE(0, i, v2, a2);
  sub_638A9();
  ServiceAudioTick_FE8BE(0, i, v2, a2);
  for ( j = 0; (int16_t)j < numPlanets_1999A2; ++j )
  {
    LOWORD(i) = *(char *)((int16_t)j + dword_19B894);
    v15 = *(char *)((int16_t)j + dword_19B894);
    if ( v15 != -1 )
    {
      i = *(char *)((int16_t)j + dword_19B894);
      sub_13FB8((int16_t)j, i);   /* 62E73 mov eax, ecx */
    }
  }
  ServiceAudioTick_FE8BE(0, i, j, a2);
  ReleaseBlock_1113CC(mainPool_192ED4, i);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x62C69 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 199CB6: using guessed type int dword_199CB6;
// 19B884: using guessed type int dword_19B884;
// 19B888: using guessed type int dword_19B888;
// 19B88C: using guessed type int dword_19B88C;
// 19B890: using guessed type int dword_19B890;
// 19B894: using guessed type int dword_19B894;


//----- (00062E98) --------------------------------------------------------
void sub_62E98()
{
  int16_t v0; // si
  int16_t i; // bx
  int16_t j; // cx
  int16_t *v3; // eax
  int16_t v4; // cx
  int16_t k; // dx
  int16_t v6; // ax
  int16_t v7; // di
  int v8; // eax

  v0 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    *(_WORD *)(4256 * i + dword_19B888) = 0;
    for ( j = 1; j < 72; ++j )
    {
      v3 = (int16_t *)(4 * j
                     + 288 * planets_1930D4[(int16_t)players_197F98[i].homePlayerId].star
                     + dword_19B884);
      if ( v0 < *(_DWORD *)v3 )
        v0 = *v3;
    }
    v4 = 1;
    *(_WORD *)(dword_19B888 + 4256 * i + 6) = v0;
    do
    {
      if ( v4 < numStars_19999A && stars_19306C[v4].special != 9 && sub_633FE(i, v4) )
      {
        for ( k = 1; k < numStars_19999A; ++k )
        {
          v6 = *(_WORD *)(4 * k + dword_19B884 + 288 * v4);
          if ( v6 <= 9 && stars_19306C[k].special != 9 )
          {
            v7 = *(_WORD *)(4 * k + 4256 * i + dword_19B888 + 370);
            if ( v7 > v6 )
              v7 = *(_WORD *)(4 * k + dword_19B884 + 288 * v4);
            v8 = 4 * k + 4256 * i + dword_19B888;
            *(_WORD *)(v8 + 370) = v7;
            *(_WORD *)(v8 + 368) = k;
          }
        }
      }
      ++v4;
    }
    while ( v4 < 72 );
  }
  sub_63035();
  sub_63156();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x62C69 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19B884: using guessed type int dword_19B884;
// 19B888: using guessed type int dword_19B888;


//----- (00063035) --------------------------------------------------------
void sub_63035()
{
  int16_t i; // cx
  int16_t j; // si
  _WORD *v2; // eax
  _WORD *v3; // edx
  int16_t v4; // ax
  int v5; // edx
  int16_t *v6; // eax
  int v7; // edi
  int v8; // eax
  int v9; // [esp+4h] [ebp-14h]
  int16_t v10; // [esp+Ch] [ebp-Ch]
  int16_t v11; // [esp+10h] [ebp-8h]
  int16_t v12; // [esp+14h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < 72; ++j )
    {
      v2 = (_WORD *)(4256 * i + dword_19B888);
      v3 = &v2[2 * j];
      if ( (int16_t)v3[185] <= 9 )
      {
        v11 = v3[184];
        if ( v11 > 0 )
        {
          v12 = 0;
          ++*v2;
          do
          {
            v4 = (uint16_t)stars_19306C[v11].planetIndex[v12];
            v10 = v4;
            v5 = 4256 * i + dword_19B888;
            v9 = 4256 * i;
            if ( v4 > -1 )
            {
              v6 = (int16_t *)((uint8_t*)planets_1930D4 + 17 * v4);
              if ( *((_BYTE *)v6 + 4) == 3 && !*(_BYTE *)(v5 + v10 + 8) && *v6 == -1 )
              {
                v7 = 10 * *(int16_t *)(v5 + 2);
                memset(v7 + v5 + 656, 0, 10);
                v8 = v9 + dword_19B888;
                *(_WORD *)(v9 + dword_19B888 + v7 + 663) = v10;
                ++*(_WORD *)(v8 + 2);
                *(_BYTE *)(v10 + v8 + 8) = 1;
              }
            }
            ++v12;
          }
          while ( v12 < 5 );
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x62C69 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199998: using guessed type int16_t numPlayers_199998;
// 19B888: using guessed type int dword_19B888;


//----- (00063156) --------------------------------------------------------
void sub_63156()
{
  int16_t i; // si
  int v1; // eax
  int16_t v2; // di
  int16_t v3; // dx
  int v4; // edx
  int v5; // eax
  int v6; // [esp+0h] [ebp-10h] BYREF
  int v7; // [esp+4h] [ebp-Ch]
  int v8; // [esp+8h] [ebp-8h] BYREF
  _BYTE v9[4]; // [esp+Ch] [ebp-4h] BYREF

  v8 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = 4256 * i;
    LOWORD(v1) = *(_WORD *)(dword_19B888 + v1 + 2);
    v2 = 0;
    v7 = v1;
    while ( v2 < (int16_t)v7 )
    {
      v3 = *(_WORD *)(10 * v2 + 4256 * i + dword_19B888 + 663);
      v6 = 0;
      v9[0] = 0;
      v8 = 0;
      if ( *(char *)(v3 + dword_19B894) == -1 )
        sub_63259(i, v3, &v6, v9, (int16_t *)&v8);
      v4 = 4256 * i + dword_19B888 + 10 * v2;
      *(_DWORD *)(v4 + 659) = v6;
      *(_BYTE *)(v4 + 656) = v9[0];
      ++v2;
      *(_WORD *)(v4 + 657) = v8;
    }
    v5 = dword_19B888 + 4256 * i + 656;
    // vlna 84: komparator je v asm navesti `loc_62BE1` UVNITR jine funkce
    // (IDA ho nepojmenovala jako proc), takze v portu zatim neexistuje -
    // toto volani zustava bez komparatoru a musi se dodelat rucne.
    qsort(v5, 360, 10, sub_62BE1);   /* wave 182: ecx = offset loc_62BE1 */
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x62C69 je epilog funkce */
}
// 199998: using guessed type int16_t numPlayers_199998;
// 19B888: using guessed type int dword_19B888;
// 19B894: using guessed type int dword_19B894;


//----- (00063259) --------------------------------------------------------
int sub_63259(int result, int a2, int *a3, _BYTE *a4, int16_t *a5)
{
  int v5; // eax
  int16_t v6; // ax
  int v7; // edi
  int16_t v8; // [esp+8h] [ebp-8h]
  int16_t v9; // [esp+Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v9 = result;
  *a5 = 0;
  *a3 = 0;
  *a4 = 0;
  if ( a2 <= -1 )
  {
    *a3 = -1;
  }
  else
  {
    v5 = 17 * a2 + (uint8_t*)planets_1930D4;
    v8 = *(uint8_t *)(v5 + 2);
    *a3 = (uint16_t)sub_D27A7(v5, (_BYTE *)(3753 * v9 + (uint8_t*)players_197F98));
    v6 = sub_63312(v9, a2);
    v7 = dword_19B890;
    *a5 = *a3 * v6 / 100;
    if ( *(char *)(v7 + v8) == v9 )
    {
      *a3 = 67 * *a3 / 100;
      *a4 = 1;
    }
    result = *a5;
    *a3 += result;
  }
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19B890: using guessed type int dword_19B890;


//----- (00063312) --------------------------------------------------------
int sub_63312( int a1, int a2)
{
  int16_t v3; // bx
  int result; // eax
  int16_t v5; // si
  int v6; // edx
  int16_t v7; // [esp+0h] [ebp-8h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 0;
  v7 = planets_1930D4[a2].star;
  result = 0;
  while ( v3 < numStars_19999A )
  {
    v5 = *(_WORD *)(4256 * a1 + dword_19B888 + 4 * v3 + 368);
    if ( *(char *)(dword_19B890 + v5) == a1 )
    {
      v6 = v7;
      LOWORD(v6) = *(_WORD *)(dword_19B884 + 288 * v5 + 4 * v7);
      if ( (int16_t)v6 <= 9 )
      {
        if ( (uint16_t)v6 < 3u )
        {
          if ( (_WORD)v6 )
            result += 20;
        }
        else if ( (uint16_t)v6 <= 4u )
        {
          result += 10;
        }
        else if ( (_WORD)v6 == 5 )
        {
          result += v6;
        }
      }
    }
    ++v3;
  }
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999A: using guessed type int16_t numStars_19999A;
// 19B884: using guessed type int dword_19B884;
// 19B888: using guessed type int dword_19B888;
// 19B890: using guessed type int dword_19B890;


//----- (000633D5) --------------------------------------------------------
_BOOL1 sub_633D5( int a1, int a2)
{
  char *v3; // eax
  char v4; // dl

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = (char *)(dword_19B890 + a2);
  v4 = 0;
  if ( *v3 > -1 )
    return *v3 != a1;
  return v4;
}
// 19B890: using guessed type int dword_19B890;


//----- (000633FE) --------------------------------------------------------
_BOOL1 sub_633FE( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return *(char *)(a2 + dword_19B890) == a1;
}
// 19B890: using guessed type int dword_19B890;


//----- (0006341C) --------------------------------------------------------
int sub_6341C( int a1, int a2)
{
  _WORD *v3; // eax
  int16_t v4; // bx
  int v5; // eax
  int16_t i; // dx
  int v7; // eax
  int v8; // eax
  int v9; // esi
  int16_t v11; // [esp+4h] [ebp-18h]
  int16_t v12; // [esp+8h] [ebp-14h]
  int16_t v13; // [esp+14h] [ebp-8h]
  _BOOL1 v14; // [esp+18h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v13 = planets_1930D4[(int16_t)players_197F98[a1].homePlayerId].star;
  v3 = (_WORD *)(dword_19B888 + 4256 * a1);
  v4 = -1;
  if ( (int16_t)((10 * (numStars_19999A / 2) / numPlayers_199998 + 9) / 10 - 1) > (int16_t)v3[2] )
  {
    v12 = v3[1];
    v5 = 4 * (int16_t)v3[3] / 10;
    if ( (uint8_t)galaxySize_199CB2 + 9 >= v5 )
      LOWORD(v5) = (uint8_t)galaxySize_199CB2 + 9;
    v11 = v5;
    for ( i = 0; i < v12 && v4 == -1; ++i )
    {
      v7 = *(int16_t *)(4256 * a1 + dword_19B888 + 10 * i + 663);
      if ( v7 > -1 && *(char *)(a2 + v7) == -1 )
      {
        v8 = 17 * v7 + (uint8_t*)planets_1930D4;
        v9 = *(uint8_t *)(v8 + 2);
        v14 = 0;
        if ( *(char *)(dword_19B890 + v9) > -1 )
          v14 = *(char *)(dword_19B890 + *(uint8_t *)(v8 + 2)) != a1;
        if ( !v14 && *(int16_t *)(288 * v13 + dword_19B884 + 4 * v9) <= v11 )
          v4 = i;
      }
    }
  }
  return v4;   /* wave 184: 63570 mov eax, ebx */
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB2: using guessed type char galaxySize_199CB2;
// 19B884: using guessed type int dword_19B884;
// 19B888: using guessed type int dword_19B888;
// 19B890: using guessed type int dword_19B890;


//----- (00063577) --------------------------------------------------------
void sub_63577(int a1, int a2, int a3, int a4)
{
  int16_t i; // ax
  int16_t v5; // si
  int v6; // eax
  int16_t v7; // ax
  int v8; // ebx
  int16_t v9; // ax
  int16_t v10; // dx
  int16_t v11; // bx
  int16_t v12; // bx
  int16_t j; // dx
  int16_t k; // dx
  int v15; // esi
  int v16; // eax
  char *v17; // eax
  int v18; // ebx
  int v19; // eax
  int v20; // esi
  int v21; // ebx
  int v22; // esi
  int16_t m; // dx
  int16_t v24; // ax
  int16_t n; // ax
  _WORD v26[8]; // [esp+0h] [ebp-3Ch] BYREF
  _WORD v27[8]; // [esp+10h] [ebp-2Ch] BYREF
  int v28; // [esp+20h] [ebp-1Ch]
  int v29; // [esp+24h] [ebp-18h]
  int v30; // [esp+28h] [ebp-14h]
  int v31; // [esp+2Ch] [ebp-10h]
  int v32; // [esp+30h] [ebp-Ch]
  int v33; // [esp+34h] [ebp-8h]
  int16_t v34; // [esp+38h] [ebp-4h]

  v31 = (10 * (numStars_19999A / 2) / numPlayers_199998 + 9) / 10 - 1;
  LOWORD(a4) = numPlayers_199998;
  memset(v27, -1, sizeof(v27));
  for ( i = 0; i < numPlayers_199998; ++i )
    v27[i] = i;
  while ( 1 )
  {
    memset(v26, -1, sizeof(v26));
    sub_62E98();
    v5 = 0;
    sub_79F26((int)v27, 8, 0);
    do
    {
      v6 = 2 * v5;
      if ( *(int16_t *)((char *)v27 + v6) != -1 )
      {
        v7 = v27[v5];
        v8 = v7;
        v34 = v7;
        v9 = sub_6341C(v7, dword_19B894);   /* wave 184: 63626 result */
        v10 = v9;
        v29 = v9;
        v6 = 2 * v8;
        if ( v29 == -1 )
        {
          --a4;
          v27[v8] = -1;
        }
        else
        {
          v28 = *(int16_t *)(10 * v29 + dword_19B888 + 4256 * v8 + 663);
          v11 = planets_1930D4[v28].star;
          *(_WORD *)((char *)v26 + v6) = v10;
          *(_BYTE *)(v28 + dword_19B894) = v34;
          v6 = dword_19B890 + v11;
          *(_BYTE *)v6 = v34;
        }
      }
      ++v5;
    }
    while ( v5 < 8 );
    v12 = 0;
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v6 = (int16_t)v26[j];
      if ( v6 != -1 )
        ++v12;
    }
    if ( v12 == numPlayers_199998 )
    {
      for ( k = 0; k < numPlayers_199998; ++k )
      {
        LOWORD(v6) = v26[k];
        v33 = v6;
        if ( (int16_t)v6 != -1 )
        {
          v15 = 10 * (int16_t)v6;
          v28 = 4256 * k;
          v16 = v28 + dword_19B888;
          LOWORD(v15) = *(_WORD *)(v15 + v28 + dword_19B888 + 663);
          LOWORD(v16) = *(_WORD *)(v28 + dword_19B888 + 2);
          v32 = v16;
          v17 = (char *)(121 * k + dword_19B88C);
          v30 = v15;
          if ( *v17 < 0 )
            *v17 = 0;
          v18 = 121 * k + dword_19B88C + 6 * *v17;
          v28 = 121 * k + dword_19B88C;
          *(_WORD *)(v18 + 1) = v30;
          *(_DWORD *)(v28 + 6 * (*v17)++ + 3) = *(_DWORD *)(dword_19B888 + 4256 * k + 10 * (int16_t)v33 + 659);
          if ( *v17 >= 20 )
            *v17 = 19;
          v19 = dword_19B888 + 4256 * k;
          v20 = v19 + 10 * (int16_t)v33;
          ++*(_WORD *)(v19 + 4);
          *(_BYTE *)(v20 + 665) = 1;
          *(_DWORD *)(v20 + 659) = -32766;
          if ( (int16_t)v32 > 1 )
          {
            v21 = 10 * ((int16_t)v32 - 1);
            *(_DWORD *)(v20 + 656) = *(_DWORD *)(v21 + v19 + 656);
            *(_DWORD *)(v20 + 660) = *(_DWORD *)(v21 + v19 + 660);
            *(_WORD *)(v20 + 664) = *(_WORD *)(v21 + v19 + 664);
          }
          v6 = 4256 * k;
          v22 = dword_19B888;
          --*(_WORD *)(dword_19B888 + v6 + 2);
          if ( *(int16_t *)(v22 + v6 + 4) >= (int16_t)v31 )
          {
            --a4;
            v27[k] = -1;
          }
        }
      }
    }
    else
    {
      for ( m = 0; m < numPlayers_199998; ++m )
      {
        v24 = v26[m];
        if ( v24 > -1 && v24 < 360 )
          *(_BYTE *)(v24 + dword_19B894) = -1;
      }
      a4 = 0;
    }
    for ( n = 0; n < numPlayers_199998; ++n )
      ;
    if ( (int16_t)a4 <= 0 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x62C69 je epilog funkce */
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19B888: using guessed type int dword_19B888;
// 19B88C: using guessed type int dword_19B88C;
// 19B890: using guessed type int dword_19B890;
// 19B894: using guessed type int dword_19B894;


//----- (00063848) --------------------------------------------------------
int sub_63848()
{
  int16_t i; // dx
  int result; // eax

  for ( i = 0; i < numPlayers_199998; ++i )
    result = nullsub_2(i);
  return result;
}
// 13FB7: using guessed type int nullsub_2(_DWORD);
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00063861) --------------------------------------------------------
int sub_63861( int a1, int a2)
{
  int v4; // edx
  int16_t i; // bx
  int v6; // eax

  v4 = 0;
  for ( i = 0; i < 20 && !v4; ++i )
  {
    v6 = dword_19B88C + 121 * a1 + 6 * i;
    if ( a2 == *(_WORD *)(v6 + 1) )
      v4 = *(_DWORD *)(v6 + 3);
  }
  return v4;   /* wave 184: 638A2 mov eax, edx */
}
// 19B88C: using guessed type int dword_19B88C;


//----- (000638A9) --------------------------------------------------------
void sub_638A9()
{
  int v0; // edi
  int v1; // ebx
  int v2; // eax
  int16_t i; // di
  int16_t j; // dx
  int16_t v5; // ax
  int16_t k; // di
  int16_t m; // si
  int v8; // eax
  int v9; // edx
  char v10; // al
  uint8_t *v11; // eax
  int v12; // eax
  int v13; // edx
  int16_t v14; // ax
  int16_t n; // cx
  int16_t v16; // ax
  _WORD v17[8]; // [esp+0h] [ebp-38h] BYREF
  int v18; // [esp+10h] [ebp-28h]
  int v19; // [esp+14h] [ebp-24h]
  _BYTE v20[4]; // [esp+18h] [ebp-20h] BYREF
  int v21; // [esp+1Ch] [ebp-1Ch]
  int v22; // [esp+20h] [ebp-18h]
  int16_t v23; // [esp+24h] [ebp-14h] BYREF
  int v24; // [esp+28h] [ebp-10h]
  char v25[4]; // [esp+2Ch] [ebp-Ch] BYREF
  char v26; // [esp+30h] [ebp-8h]
  char v27; // [esp+34h] [ebp-4h]

  v21 = 0;
  v24 = 0;
  memset(v17, 0, sizeof(v17));
  v0 = 0;
  byte_182247 = 0;
  while ( (int16_t)v0 < numPlayers_199998 )
  {
    v1 = (int16_t)v21;
    v2 = sub_63CA0(v0);   /* 638E1 */
    if ( v2 > v1 )
    {
      v21 = v2;
      v24 = v0;
    }
    ++v0;
  }
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlanets_1999A2; ++j )
    {
      if ( *(char *)(j + dword_19B894) == i )
      {
        v5 = (int8_t)planets_1930D4[j].special;
        if ( v5 == 5 || v5 == 4 || v5 == 10 )
          ++v17[i];
      }
    }
  }
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    if ( k != (_WORD)v24 )
    {
      v27 = 0;
      for ( m = 0; m < numPlanets_1999A2 && !v27; ++m )
      {
        if ( *(char *)(m + dword_19B894) == k )
        {
          v8 = 17 * m + (uint8_t*)planets_1930D4;
          v20[0] = 4 - *(_BYTE *)(v8 + 5);
          v9 = 8 - *(uint8_t *)(v8 + 8);
          v26 = 0;
          v10 = v9;
          if ( v9 <= 0 )
            v10 = 0;
          v20[1] = v10;
          v11 = (uint8_t *)(17 * m + (uint8_t*)planets_1930D4);
          v20[2] = 4 - v11[10];
          v18 = k;
          if ( v17[k] < v17[(int16_t)v24] && !v11[15] && !stars_19306C[v11[2]].special )
          {
            v12 = 3753 * v18 + (uint8_t*)players_197F98;
            v22 = 0;
            if ( m == *(_WORD *)(v12 + 41) && *(_BYTE *)(v12 + 2223) )
            {
              v25[0] = 0;
            }
            else
            {
              do
              {
                sub_8C840(planets_1930D4[m].star, &v23, v25, 0, 0);
                if ( v25[0] == 5 || v25[0] == 4 || v25[0] == 10 )
                  v22 = 100;
                else
                  v25[0] = 0;
                ++v22;
              }
              while ( (int16_t)v22 < 100 );
            }
            if ( v25[0] > 0 )
            {
              v13 = (uint8_t*)planets_1930D4 + 17 * m;
              *(_BYTE *)(v13 + 15) = v25[0];
              ++v17[k];
              stars_19306C[*(uint8_t *)(v13 + 2)].special = v25[0];
            }
            v14 = sub_63CA0(k);   /* 63AAE */
            if ( v14 >= 90 * (int16_t)v21 / 100 )
              v27 = 1;
          }
          for ( n = 0; n < 6 && !v27 && !v26; ++n )
          {
            v26 = sub_63B8F(m, (int)v20);
            sub_8C6C0(planets_1930D4[m].star, m);
            v16 = sub_63CA0(k);   /* 63AFC */
            v19 = 100;
            if ( v16 >= 90 * (int16_t)v21 / 100 )
              v27 = 1;
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x62C69 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182247: using guessed type char byte_182247;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19B894: using guessed type int dword_19B894;


//----- (00063B5A) --------------------------------------------------------
void sub_63B5A()
{
  int16_t i; // bx

  for ( i = 0; i < numPlanets_1999A2; ++i )
  {
    if ( *(char *)(i + dword_19B894) != -1 )
      sub_13FB8(i, *(char *)(i + dword_19B894));   /* 63B7A mov eax, ecx */
  }
}
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19B894: using guessed type int dword_19B894;


//----- (00063B8F) --------------------------------------------------------
char sub_63B8F( int a1, int a2)
{
  uint16_t v3; // ax
  int v5; // esi
  int v6; // esi
  char v7; // [esp+0h] [ebp-10h]
  char v8; // [esp+4h] [ebp-Ch]
  char v9; // [esp+8h] [ebp-8h]

  v3 = RandomWeightedIndexBytes_FE8DA((const uint8_t *)(intptr_t)a2, 3);   /* vlna 83 */
  if ( (int16_t)v3 == -1 )
    return 1;
  if ( v3 )
  {
    if ( v3 <= 1u )
    {
      if ( planets_1930D4[a1].climate + 1 <= 9 )
        v8 = planets_1930D4[a1].climate + 1;
      else
        v8 = 9;
      planets_1930D4[a1].climate = v8;
    }
    else
    {
      if ( v3 != 2 )
        return 0;
      v6 = 17 * a1;
      if ( *(uint8_t *)(v6 + (uint8_t*)planets_1930D4 + 10) + 1 <= 4 )
        v9 = *(_BYTE *)(v6 + (uint8_t*)planets_1930D4 + 10) + 1;
      else
        v9 = 4;
      planets_1930D4[a1].minerals = v9;
    }
  }
  else
  {
    v5 = 17 * a1;
    if ( *(uint8_t *)(v5 + (uint8_t*)planets_1930D4 + 5) + 1 <= 4 )
      v7 = *(_BYTE *)(v5 + (uint8_t*)planets_1930D4 + 5) + 1;
    else
      v7 = 4;
    planets_1930D4[a1].size = v7;
  }
  --*(_BYTE *)(a2 + (int16_t)v3);
  return 0;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00063CA0) --------------------------------------------------------
int sub_63CA0( int a1)
{
  int16_t i; // si
  int v3; // [esp+0h] [ebp-10h] BYREF
  int v4; // [esp+4h] [ebp-Ch]
  int16_t v5; // [esp+8h] [ebp-8h] BYREF
  _BYTE v6[4]; // [esp+Ch] [ebp-4h] BYREF

  v4 = 0;
  for ( i = 0; i < numPlanets_1999A2; ++i )
  {
    if ( *(char *)(i + dword_19B894) == a1 )
    {
      sub_63259(a1, i, &v3, v6, &v5);
      v4 += v3;
    }
  }
  /* wave 184: 63CEA - 10 * sum / [rec+4], rec = dword_193888 + 10A0h * a1 */
  return 10 * v4 / *(int16_t *)(dword_19B888 + 4256 * (int16_t)a1 + 4);
}
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19B888: using guessed type int dword_19B888;
// 19B894: using guessed type int dword_19B894;


//----- (00063D0A) --------------------------------------------------------
int sub_63D0A(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int v5; // edx
  char v7[7]; // [esp+0h] [ebp-34h] BYREF
  char v8[20]; // [esp+14h] [ebp-20h] BYREF   /* wave 183: grown to the stack slot (was [7]) */
  int v9; // [esp+28h] [ebp-Ch] BYREF
  int16_t v10; // [esp+2Ch] [ebp-8h] BYREF
  _BYTE v11[4]; // [esp+30h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( a4 )
  {
    v4 = sub_63861(a2, a3);   /* wave 184: 63D20 result */
    v9 = v4;
  }
  else
  {
    sub_63259(a2, a3, &v9, v11, &v10);
  }
  v5 = 17 * a3;
  strcpy(v8, (char *)dword_18F990[*(uint8_t *)(v5 + (uint8_t*)planets_1930D4 + 8)]);
  strcpy(v7, (char *)dword_192BF4[*(uint8_t *)(v5 + (uint8_t*)planets_1930D4 + 10)]);
  return v9;
}
// 18F990: using guessed type int dword_18F990[];
// 192BF4: using guessed type int dword_192BF4[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


