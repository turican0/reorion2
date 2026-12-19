#include <stdarg.h>
#include "orion_common.h"

/* trade and research treaties (0x101483 - 0x102D94) */

//----- (00101483) --------------------------------------------------------
int sub_101483(int a1)
{
  if ( a1 <= 5 )
    return 2 * a1;
  if ( a1 > 10 )
    return (a1 - 10) / 2 + 15;
  return a1 + 5;
}


//----- (001014A4) --------------------------------------------------------
void sub_1014A4(int a1)
{
  type_player *v1; // esi
  int v2; // edi
  int v3; // esi
  int v4; // ebx
  unsigned int v5; // ecx
  unsigned int v6; // ebx
  int v7; // ebx
  uint16_t v8; // ax
  char v9; // al
  unsigned int v10; // esi
  unsigned int v11; // edx
  unsigned int v12; // ecx
  int v13; // ebx
  int16_t v14; // cx
  int v15; // esi
  int16_t v16; // cx
  int v17; // esi
  int v18; // [esp+0h] [ebp-5Ch]
  /* wave 182: v19..v20 are one 18-byte record in the frame (ebp-58h) */
  _BYTE blk1014A4_v19[18];
#define v19 ((int *)(blk1014A4_v19 + 0))
#define v20 (*(int16_t *)(blk1014A4_v19 + 16))
  /* wave 182: v21..v22 are one 18-byte record in the frame (ebp-44h) */
  _BYTE blk1014A4_v21[18];
#define v21 ((int *)(blk1014A4_v21 + 0))
#define v22 (*(int16_t *)(blk1014A4_v21 + 16))
  int v23; // [esp+2Ch] [ebp-30h]
  int v24; // [esp+30h] [ebp-2Ch]
  unsigned int v25; // [esp+34h] [ebp-28h]
  int v26; // [esp+38h] [ebp-24h]
  int v27; // [esp+3Ch] [ebp-20h]
  unsigned int v28; // [esp+40h] [ebp-1Ch]
  int v29; // [esp+44h] [ebp-18h]
  int v30; // [esp+48h] [ebp-14h]
  int v31; // [esp+4Ch] [ebp-10h]
  int v32; // [esp+50h] [ebp-Ch]
  unsigned int v33; // [esp+54h] [ebp-8h]
  int v34; // [esp+58h] [ebp-4h] BYREF

  v18 = a1;   /* wave 181: v18 saved by the prologue (push eax) */
  v27 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v30 = sub_1026CF(v27, v27);
  v24 = sub_101483(v30);
  v29 = numPlayers_199998;
  v28 = 4 * v27;
  v32 = 3753 * numPlayers_199998;
  v31 = 0;
  v33 = 4 * numPlayers_199998;
  while ( v29 > 0 )
  {
    --v29;
    v32 -= 3753;
    v33 -= 4;
    if ( v29 != v27 )
    {
      v1 = players_197F98;
      v2 = sub_1026CF(v29, v27);
      v3 = v32 + ((int)(intptr_t)v1);
      v4 = sub_101483(v2);
      v23 = v4;
      if ( v2 )
      {
        v5 = Random_1247A0(0x64u);
        v25 = Random_1247A0(0x64u);
        v26 = word_1ACE78[v33 / 2];
        v6 = v26 + v5 + v4;
        v26 = word_1ACE7A[v28 / 2];
        v7 = v6 - (v24 + v26 + v25);
        if ( *(_BYTE *)(v3 + 40) != 100 && *(_BYTE *)(v18 + 40) == 100 )
          v7 += (uint8_t)difficulty_199CB0 - 2;
        v8 = sub_1026F1(v29, v27);
        if ( v8 )
        {
          if ( v8 <= 1u && (v7 >= 70 || v5 == 100) )
          {
            v34 = v29;
            if ( v7 >= 90 || v5 == 100 )
              sub_100BC5(v29, v27, &v34, -1);
            sub_10130A(v29, v27, (int16_t)v34);
          }
        }
        else if ( (v7 >= Hook150_CodeByte(0x1015DB, 60) || v5 == 100) && (v7 >= 80 || v5 == 100) )
        {
          v9 = 0;
          if ( v7 >= 90 || v5 == 100 )
            v9 = 1;
          sub_10119C(v3, v18, v9);
        }
        v10 = Random_1247A0(0x64u);
        v11 = v33;
        v12 = Random_1247A0(0x64u);
        v13 = v23 + *(int16_t *)((char *)word_1ACE78 + v11) + v10 - (v24 + word_1ACE7A[v28 / 2] + v12 + 20);
        if ( (uint16_t)sub_1026F1(v29, v27) == 2 )
          v13 += 20;
        if ( v13 >= 80 || v10 == 100 )
          ++v31;
        if ( v13 <= -80 || v12 == 100 )
        {
          v14 = v29;
          sub_10278D(v29, v27, v2 - 1);
          memset(v21, 0, 18);
          LOBYTE(v21[0]) = 10;
          HIWORD(v21[0]) = v27;
          AddTurnMessage_EF629(v21[0], v21[1], v21[2], v21[3], v22, v14);
        }
      }
    }
  }
  if ( v31 > 0 )
  {
    v15 = v30 - v31;
    if ( v30 - v31 < 0 )
      v15 = 0;
    v16 = v27;
    sub_10278D(v27, v27, v15);
    v17 = v30 - v15;
    if ( v17 > 0 )
    {
      memset(v19, 0, 18);
      HIWORD(v19[0]) = v17;
      LOBYTE(v19[0]) = 11;
      AddTurnMessage_EF629(v19[0], v19[1], v19[2], v19[3], v20, v16);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x101195 je epilog funkce */
#undef v21
#undef v22
#undef v19
#undef v20
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;
// 1ACE78: using guessed type int16_t word_1ACE78[];
// 1ACE7A: using guessed type int16_t word_1ACE7A[];


//----- (00101768) --------------------------------------------------------
void sub_101768(int a1)
{
  int v1; // esi
  int v2; // ebx
  unsigned int v3; // edi
  int16_t v4; // ax
  int16_t v5; // ax
  char v6; // al
  int v7; // [esp+0h] [ebp-28h]
  int v8 = 0; // [esp+4h] [ebp-24h]
  int v9 = 0; // [esp+8h] [ebp-20h]
  int v10; // [esp+Ch] [ebp-1Ch]
  int v11; // [esp+10h] [ebp-18h]
  int16_t v12; // [esp+14h] [ebp-14h]
  int16_t v13; // [esp+18h] [ebp-10h]
  int v14; // [esp+1Ch] [ebp-Ch]
  unsigned int v15; // [esp+20h] [ebp-8h]
  int v16; // [esp+24h] [ebp-4h]

  v7 = a1;   /* wave 181: v7 saved by the prologue (push eax) */
  v1 = numPlayers_199998;
  v2 = *(char *)(a1 + 58);
  v16 = -1;
  v3 = 0;
  v13 = -1;
  v15 = 0;
  v14 = 3753 * numPlayers_199998;
  while ( v1 > 0 )
  {
    --v1;
    v14 -= 3753;
    if ( v1 != v2 && !*(_BYTE *)(v14 + (uint8_t*)players_197F98 + 36) )
    {
      v4 = sub_1026CF(v1, v2);
      if ( v4 > 0 )
      {
        v3 += v4;
        if ( (int)Random_1247A0(v3) <= v4 )
        {
          v16 = v1;
          v13 = v2;
        }
      }
      if ( !v3 && sub_1026CF(v2, v1) > 0 )
      {
        v5 = sub_1026CF(v1, v1);
        if ( v5 > 0 )
        {
          v15 += v5;
          if ( (int)Random_1247A0(v15) <= v5 )
          {
            v16 = v1;
            v13 = v1;
          }
        }
      }
    }
  }
  if ( v16 != -1 )
  {
    BYTE2(v8) = v16;
    HIBYTE(v8) = v13;
    LOBYTE(v9) = (v7 - leaders_1930DC) / 59;
    LOBYTE(v8) = 15;
    BYTE1(v9) = v2;
    AddTurnMessage_EF629(v8, v9, v10, v11, v12, v2);
    AddTurnMessage_EF629(v8, v9, v10, v11, v12, v16);
    v6 = sub_1026CF(v16, v13);
    sub_10278D(v16, v13, v6 - 1);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x101195 je epilog funkce */
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (001018A3) --------------------------------------------------------
void sub_1018A3()
{
  unsigned int v0; // ebx
  int v1; // eax
  int v2; // ecx

  v0 = leaders_1930DC + 3953;
  while ( v0 > leaders_1930DC )
  {
    v1 = *(char *)(v0 - 1);
    v0 -= 59;
    if ( v1 != -1 && *(_BYTE *)(v0 + 57) <= 1u )
    {
      v2 = 0;
      if ( (*(_BYTE *)(v0 + 38) & (g_orion150 ? 1 : 2)) != 0 )   /* 1.50 1018F7: test 1 */
        v2 = 3 * ((int16_t)GetLeaderLevelForPlayer_94951((int)(v0 - leaders_1930DC) / 59) + 1);
      if ( v2 )
      {
        if ( (int)Random_1247A0(0x64u) <= v2 )
          sub_101768(v0);
      }
    }
  }
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (0010192B) --------------------------------------------------------
void sub_10192B()
{
  int16_t v0; // cx
  _BYTE *v1; // eax
  int16_t v2; // cx
  type_player *v3; // eax
  int16_t v4; // cx
  _BYTE v5[8]; // [esp+0h] [ebp-Ch] BYREF
  uint8_t v6; // [esp+8h] [ebp-4h]

  sub_1018A3();
  v6 = 0;
  v0 = numPlayers_199998;
  while ( v0 > 0 )
  {
    v1 = (_BYTE *)((uint8_t*)players_197F98 + 3753 * --v0);
    if ( !v1[36] )
    {
      v5[v6++] = v0;
      sub_100A83(v1, &word_1ACE78[2 * v0], &word_1ACE78[2 * v0 + 1]);
    }
  }
  v2 = v6;
  ShuffleByteArray_FE9B5(v5, v6);
  while ( v2 > 0 )
  {
    v3 = &players_197F98[(uint8_t)v5[--v2]];
    if ( v3->objective != 100 )
      sub_100D19(((_BYTE *)v3));
  }
  v4 = v6;
  ShuffleByteArray_FE9B5(v5, v6);
  while ( v4 > 0 )
    sub_1014A4(3753 * (uint8_t)v5[--v4] + (uint8_t*)players_197F98);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1ACE78: using guessed type int16_t word_1ACE78[];


//----- (001019F0) --------------------------------------------------------
int16_t sub_1019F0( int a1, int a2)
{
  int16_t result; // ax
  int v5; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  result = sub_1026CF(a1, a2);
  if ( result )
  {
    v5 = sub_1026CF(a1, a1) + result;
    if ( v5 > 63 )
      LOBYTE(v5) = 63;
    sub_10278D(a1, a1, v5);
    return sub_10278D(a1, a2, 0);
  }
  return result;
}


//----- (00101A42) --------------------------------------------------------
char *sub_101A42()
{
  unsigned int i; // eax
  char *result; // eax
  char *v2; // ebx
  int16_t v3; // si
  int v4; // ecx
  char *v5; // edx
  type_player *v6; // edi
  unsigned int v7; // [esp+4h] [ebp-8h]

  for ( i = (uint8_t*)players_197F98 + 3753 * numPlayers_199998; i > (uint8_t*)players_197F98; i -= 3753 )
  {
    *(_WORD *)(i - 2311) = 0;
    *(_WORD *)(i - 2277) = 0;
  }
  result = (char *)((uint8_t*)colonies_192B18 + 361 * numColonies_199996);
  v2 = result + 12;
  while ( (unsigned int)result > (uint8_t*)colonies_192B18 )
  {
    result -= 361;
    v2 -= 361;
    if ( *result != -1 )
    {
      v3 = 0;
      v4 = 0;
      v5 = &v2[4 * (uint8_t)result[10]];
      while ( v5 > v2 )
      {
        v5 -= 4;
        v7 = *(_DWORD *)v5 & 0xF;
        if ( v7 >= 8 )
        {
          if ( (*(_DWORD *)v5 & 0x180) == 0x100 && v7 == 8 )
            ++v4;
        }
        else
        {
          ++v3;
          ++v4;
        }
      }
      v6 = players_197F98;
      *(_WORD *)(3753 * *result + (uint8_t*)players_197F98 + 1442) += v3;
      *(_WORD *)(3753 * *result + ((int)(intptr_t)v6) + 1476) += v4;
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00101B3C) --------------------------------------------------------
int CalcTradeTreatyBase_101B3C(int a1, int a2)
{
  int v3; // ebx
  int v4; // eax
  int v5; // ebx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = *(int16_t *)(a1 + 1442);
  v4 = *(int16_t *)(3753 * a2 + (uint8_t*)players_197F98 + 1442);
  if ( v3 < v4 )
    v4 = v3;
  v5 = v4 / 2;
  if ( sub_2346E(((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753) || sub_2346E(a2) )
    v5 /= 2;
  return v5;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00101BA4) --------------------------------------------------------
/* wave 184: returns AX (101C7B..101C8C) - IDA dropped the result and the
   race / leader multiplier behind the shared epilog 101F7C */
int CalcTradeTreatyIncome_101BA4(int a1, int a2)
{
  unsigned int v3; // ebx
  int v4; // edx
  int v5; // eax
  int v6; // eax
  int v7; // [esp+0h] [ebp-Ch]
  int16_t v8; // [esp+8h] [ebp-4h]
  int base_v; // edi
  int mult; // esi

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  base_v = (int16_t)CalcTradeTreatyBase_101B3C(a1, a2);   /* 101BB6 movsx edi, ax */
  mult = 100;
  if ( *(uint8_t *)(a1 + 2207) == 4 )   /* 101BB9 [ecx+89Fh] */
    mult = 150;
  else if ( *(uint8_t *)(a1 + 2207) == 5 )
    mult = 175;
  if ( *(_BYTE *)(a1 + 2231) )   /* 101BDC [ecx+8B7h] */
    mult += 50;
  v8 = 0;
  v3 = leaders_1930DC + 3953;
  while ( 1 )
  {
    do
    {
      if ( v3 <= leaders_1930DC )
        return base_v * (mult + v8) / 100;   /* 101C7B..101C8C */
      v4 = *(char *)(v3 - 1);
      v3 -= 59;
    }
    while ( ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753 != v4 || *(_BYTE *)(v3 + 57) >= 3u );
    v5 = (int)(v3 - leaders_1930DC) / 59;
    v7 = 0;
    if ( (*(_BYTE *)(v3 + 40) & 8) != 0 )
      break;
    if ( (*(_BYTE *)(v3 + 40) & 4) != 0 )
    {
      v6 = 10 * ((int16_t)GetLeaderLevelForPlayer_94951(v5) + 1);
      goto LABEL_8;
    }
LABEL_9:
    if ( v8 < v7 )
      v8 = v7;
  }
  v6 = 15 * ((int16_t)GetLeaderLevelForPlayer_94951(v5) + 1);
LABEL_8:
  v7 = v6;
  goto LABEL_9;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00101C93) --------------------------------------------------------
int16_t sub_101C93(int a1, int a2)
{
  int16_t v3; // dx
  int16_t v4; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = *(_WORD *)(a1 + 1476);
  v4 = *(_WORD *)((uint8_t*)players_197F98 + 3753 * a2 + 1476);
  if ( v3 < v4 )
    v4 = v3;
  return v4 / 2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00101CC5) --------------------------------------------------------
int CalcResearchTreatyBonus_101CC5(int a1, int a2)
{
  int v3; // ecx
  int v4 = 0; // eax
  int16_t v5; // cx
  int v6; // edx
  uint8_t v7; // al
  int v9; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = 3753 * (int16_t)a2;
  HIWORD(v4) = HIWORD(players_197F98);
  LOWORD(a2) = *(_WORD *)(a1 + 1476);
  LOWORD(v4) = *(_WORD *)(v3 + (uint8_t*)players_197F98 + 1476);
  if ( (int16_t)a2 < (int16_t)v4 )
    v4 = a2;
  LOWORD(v4) = (int16_t)v4 / 2;
  v5 = v4;
  v6 = v4;
  v7 = *(_BYTE *)(a1 + 2207);
  if ( !v7 )
  {
    v9 = v5;
    return v9 / 2;
  }
  if ( v7 <= 1u )
    return (3 * v5 - (__CFSHL__((3 * v5) >> 31, 2) + 4 * ((3 * v5) >> 31))) >> 2;
  if ( v7 >= 4u )
  {
    if ( v7 > 4u )
    {
      if ( v7 != 5 )
        return v6;
      return (7 * v5 - (__CFSHL__((7 * v5) >> 31, 2) + 4 * ((7 * v5) >> 31))) >> 2;
    }
    v9 = 3 * v5;
    return v9 / 2;
  }
  return v6;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00101D53) --------------------------------------------------------
void sub_101D53(int a1, int a2)
{
  int16_t v4; // ax
  int16_t v5; // di
  int16_t v6; // cx
  int v7 = 0; // edx
  bool v8; // [esp+0h] [ebp-8h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = CalcTradeTreatyIncome_101BA4(a1, a2);   /* wave 184: 101D64 call / mov ecx, eax - result was dropped */
  v5 = *(_WORD *)(a1 + 2 * a2 + 1444);
  v6 = v4;
  if ( v5 >= v4 )
  {
    LOWORD(v7) = v4;
  }
  else
  {
    if ( v4 % 5 )
      v8 = v4 % 5 >= (int)Random_1247A0(5u);
    else
      v8 = 0;
    v7 = v8 + v5 + v6 / 5;
    if ( v6 < (int16_t)v7 )
      LOWORD(v7) = v6;
  }
  *(_WORD *)(a1 + 2 * a2 + 1460) = v6;
  *(_WORD *)(a1 + 2 * a2 + 1444) = v7;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x101F7C je epilog funkce */
}


//----- (00101DE5) --------------------------------------------------------
void sub_101DE5(int a1, int a2)
{
  int16_t v4; // ax
  int16_t v5; // di
  int16_t v6; // cx
  int v7 = 0; // edx
  bool v8; // [esp+0h] [ebp-8h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = CalcResearchTreatyBonus_101CC5(a1, a2);
  v5 = *(_WORD *)(a1 + 2 * a2 + 1478);
  v6 = v4;
  if ( v5 >= v4 )
  {
    LOWORD(v7) = v4;
  }
  else
  {
    if ( v4 % 5 )
      v8 = v4 % 5 >= (int)Random_1247A0(5u);
    else
      v8 = 0;
    v7 = v8 + v5 + v6 / 5;
    if ( v6 < (int16_t)v7 )
      LOWORD(v7) = v6;
  }
  *(_WORD *)(a1 + 2 * a2 + 1494) = v6;
  *(_WORD *)(a1 + 2 * a2 + 1478) = v7;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x101F7C je epilog funkce */
}


//----- (00101E77) --------------------------------------------------------
char *sub_101E77()
{
  unsigned int v0; // ebx
  int16_t v1; // cx

  v0 = 3753 * numPlayers_199998 + (uint8_t*)players_197F98;
  while ( v0 > (uint8_t*)players_197F98 )
  {
    v1 = numPlayers_199998;
    v0 -= 3753;
    while ( v1 > 0 )
    {
      if ( *(_BYTE *)(--v1 + v0 + 1583) )
        sub_101D53(v0, v1);
      if ( *(_BYTE *)(v1 + v0 + 1591) )
        sub_101DE5(v0, v1);
    }
  }
  return sub_101A42();
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00101EE3) --------------------------------------------------------
void StartTradeTreaty_101EE3(int a1, int a2)
{
  int v3; // eax
  int v4; // edi
  int16_t v5; // ax
  int16_t v6; // ax
  int v7; // [esp+0h] [ebp-8h]
  int v8; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = CalcTradeTreatyBase_101B3C(a1, a2);
  v8 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  *(_BYTE *)(a2 + a1 + 1583) = 1;
  v7 = -v3;
  v4 = 3753 * a2 + (uint8_t*)players_197F98;
  *(_WORD *)(a1 + 2 * a2 + 1444) = -(int16_t)v3;
  v5 = CalcTradeTreatyIncome_101BA4(a1, a2);   /* wave 184: result was dropped */
  *(_WORD *)(a1 + 2 * a2 + 1460) = v5;
  *(_BYTE *)((int16_t)v8 + v4 + 1583) = 1;
  *(_WORD *)(v4 + 2 * (int16_t)v8 + 1444) = v7;
  v6 = CalcTradeTreatyIncome_101BA4(v4, v8);   /* wave 184: result was dropped */
  *(_WORD *)(v4 + 2 * (int16_t)v8 + 1460) = v6;
  RecalcPlayerTotals_E2710(a1);
  RecalcPlayerTotals_E2710(v4);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00101F82) --------------------------------------------------------
void StartResearchTreaty_101F82(int a1, int a2)
{
  int16_t v3; // cx
  int v4 = 0; // eax
  int v5; // edi
  type_player *v6; // eax
  int v7; // edi
  int v8; // esi
  int v9; // ecx
  int v10; // [esp+0h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = a2;
  LOWORD(a2) = *(_WORD *)(a1 + 1476);
  HIWORD(v4) = HIWORD(players_197F98);
  LOWORD(v4) = *(_WORD *)(3753 * v3 + (uint8_t*)players_197F98 + 1476);
  if ( (int16_t)a2 < (int16_t)v4 )
    v4 = a2;
  LOWORD(v4) = (int16_t)v4 / 2;
  v10 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v5 = v4;
  v6 = players_197F98;
  v7 = -v5;
  *(_BYTE *)(v3 + a1 + 1591) = 1;
  v8 = v3;
  v9 = ((int)(intptr_t)v6) + 3753 * v3;
  *(_WORD *)(a1 + 2 * v8 + 1478) = v7;
  *(_WORD *)(a1 + 2 * v8 + 1494) = CalcResearchTreatyBonus_101CC5(a1, v8);
  *(_BYTE *)(v9 + (int16_t)v10 + 1591) = 1;
  *(_WORD *)(v9 + 2 * (int16_t)v10 + 1478) = v7;
  *(_WORD *)(v9 + 2 * (int16_t)v10 + 1494) = CalcResearchTreatyBonus_101CC5(v9, (int16_t)v10);
  RecalcPlayerTotals_E2710(a1);
  RecalcPlayerTotals_E2710(v9);   /* wave 184: 102030 mov eax, ecx; jmp 101F77 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00102037) --------------------------------------------------------
void sub_102037()
{
  word_17D634 = 2;
  word_17D638 = 1;
  word_17D63A = 1;
  word_17D63C = 1;
  word_17D63E = 1;
  word_17D636 = 0;
}
// 17D634: using guessed type int16_t word_17D634;
// 17D636: using guessed type int16_t word_17D636;
// 17D638: using guessed type int16_t word_17D638;
// 17D63A: using guessed type int16_t word_17D63A;
// 17D63C: using guessed type int16_t word_17D63C;
// 17D63E: using guessed type int16_t word_17D63E;


//----- (0010206E) --------------------------------------------------------
unsigned int sub_10206E()
{
  uint16_t i; // dx
  unsigned int v1; // eax
  unsigned int result; // eax

  if ( (uint8_t)difficulty_199CB0 < 2u )
    sub_10A036(4);
  memset(&word_1838F7, 0, 22);
  memset(&word_1ACF18, 0, 94);
  for ( i = 0; i < 0x10u; ++i )
  {
    v1 = i;
    result = sub_104B6B(v1);
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1838F7: using guessed type int16_t word_1838F7;
// 199CB0: using guessed type char difficulty_199CB0;
// 1ACF18: using guessed type int16_t word_1ACF18;


//----- (0010208A) --------------------------------------------------------
int sub_10208A()
{
  int v0 = 0; // eax
  uint16_t v1; // si
  uint16_t v2; // di
  int16_t i; // dx
  type_ship *v4; // eax
  int16_t j; // cx
  type_player *v6; // ebx
  int16_t k; // cx
  int v8; // ebx
  unsigned int v9; // eax
  int16_t m; // cx
  uint8_t *v11; // ebx
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int v15; // eax
  _BYTE *v16; // eax
  char v17; // dl
  int result; // eax
  _DWORD v19[350]; // [esp+0h] [ebp-1610h]
  _DWORD v20[1050]; // [esp+578h] [ebp-1098h] BYREF
  _DWORD v21[8]; // [esp+15E0h] [ebp-30h] BYREF
  int v22; // [esp+1600h] [ebp-10h]
  int v23; // [esp+1604h] [ebp-Ch]
  int v24; // [esp+1608h] [ebp-8h]
  int v25; // [esp+160Ch] [ebp-4h]

  sub_E2671((int)v21);
  if ( !word_17D638 )
    word_17D638 = 1;
  if ( !word_17D63A )
    word_17D63A = 1;
  if ( !word_17D63C )
    word_17D63C = 1;
  if ( !word_17D63E )
    word_17D63E = 1;
  LOWORD(v0) = word_17D638;
  v1 = word_17D63A;
  v23 = v0;
  LOWORD(v0) = word_17D63E;
  v25 = v0;
  v2 = word_17D63C;
  memset(v20, 0, 1400);
  for ( i = 0; i < numShips_199994; ++i )
  {
    v4 = &ships_197F9C[i];
    if ( (char)v4->status <= 1 )
      v20[(char)(uint8_t)v4->owner] += 10 * (1 << (v4->design.size + 1));
  }
  for ( j = 0; j < numPlayers_199998; ++j )
  {
    v6 = &players_197F98[j];
    v20[j + 700] = (int16_t)v6->totalPop + (g_orion150 ? (int16_t)v6->settlersFreighted : 0);   /* 1.50 102171: sub_1E511C */
    v20[j + 350] = v21[j];
    v19[j] = *(_DWORD *)(((int)(intptr_t)v6) + 548);
    while ( v20[j + 700] / (unsigned int)(uint16_t)v23 > 0xFA )
      ++v23;
    while ( v20[j + 350] / (unsigned int)v1 > 0xFA )
      ++v1;
    while ( v19[j] / (unsigned int)(uint16_t)v25 > 0xFA )
      ++v25;
    while ( v20[j] / (unsigned int)v2 > 0xFA )
      ++v2;
  }
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    v8 = k;
    v22 = (uint16_t)v23;
    v20[k + 700] /= (unsigned int)(uint16_t)v23;
    v22 = v1;
    v20[k + 350] /= (unsigned int)v1;
    v22 = (uint16_t)v25;
    v19[k] /= (unsigned int)(uint16_t)v25;
    v22 = v2;
    v9 = v20[k] / (unsigned int)v2;
    v20[v8] = v9;
  }
  for ( m = 0; m < numPlayers_199998; ++m )
  {
    if ( (_WORD)v23 != word_17D638 || v1 != word_17D63A || v2 != word_17D63C || (_WORD)v25 != word_17D63E )
    {
      v24 = 0;
      do
      {
        v11 = (uint8_t *)(3753 * m + (uint8_t*)players_197F98 + (int16_t)v24);
        v22 = v11[2971];
        v12 = v22 * (uint16_t)word_17D638;
        v22 = (uint16_t)v23;
        v11[2971] = v12 / (uint16_t)v23;
        v22 = v11[3321];
        v13 = v22 * (uint16_t)word_17D63A;
        v22 = v1;
        v11[3321] = v13 / v1;
        v22 = v11[2621];
        v14 = v22 * (uint16_t)word_17D63E;
        v22 = (uint16_t)v25;
        v11[2621] = v14 / (uint16_t)v25;
        v22 = v11[2271];
        v15 = v22 * (uint16_t)word_17D63C;
        v22 = v2;
        ++v24;
        v11[2271] = v15 / v2;
      }
      while ( (int16_t)v24 < 350 );
    }
    v22 = 3753 * m;
    v16 = (_BYTE *)((uint16_t)word_17D636 + v22 + (uint8_t*)players_197F98);
    v16[2971] = v20[m + 700];
    v16[3321] = v20[m + 350];
    v16[2621] = v19[m];
    v17 = v20[m];
    v16[2271] = v17;
  }
  ++word_17D636;
  word_17D63A = v1;
  word_17D638 = v23;
  result = v25;
  word_17D63C = v2;
  word_17D63E = v25;
  if ( (uint16_t)word_17D636 >= 0x15Eu )
    word_17D636 = 0;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D636: using guessed type int16_t word_17D636;
// 17D638: using guessed type int16_t word_17D638;
// 17D63A: using guessed type int16_t word_17D63A;
// 17D63C: using guessed type int16_t word_17D63C;
// 17D63E: using guessed type int16_t word_17D63E;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00102428) --------------------------------------------------------
int sub_102428( int a1, int a2)
{
  int v2 = 0; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  HIWORD(v2) = HIWORD(players_197F98);
  LOWORD(v2) = players_197F98[a1].unknown3680[0];
  return (1 << a2) & v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010244D) --------------------------------------------------------
int sub_10244D( int a1, int a2)
{
  int v2; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 3753 * a1;
  result = (uint8_t*)players_197F98;
  *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 3680) &= ~(1 << a2);
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010248B) --------------------------------------------------------
int sub_10248B(int a1, int a2)
{
  int result; // eax
  int v4; // esi
  int v5; // edx

  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    if ( (_WORD)result != currentPlayer_19999C
      && !players_197F98[(int16_t)result].eliminated
      && *(_BYTE *)((int16_t)result + 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 1412) )
    {
      byte_199BA2[++a1] = result;
    }
  }
  if ( a2 )
  {
    v4 = (uint8_t*)players_197F98;
    for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
    {
      if ( (_WORD)result != currentPlayer_19999C && !*(_BYTE *)(3753 * (int16_t)result + v4 + 36) )
      {
        v5 = (int16_t)result + v4 + 3753 * currentPlayer_19999C;
        if ( !*(_BYTE *)(v5 + 1412) )
        {
          if ( *(_BYTE *)(v5 + 1421) )
            byte_199BA2[++a1] = result;
        }
      }
    }
  }
  word_199934 = a1;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102547) --------------------------------------------------------
int sub_102547(int a1, int a2)
{
  int result; // eax
  int16_t v3; // bx

  sub_10248B(a1, a2);
  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    if ( (_WORD)result != currentPlayer_19999C )
    {
      if ( players_197F98[(int16_t)result].eliminated )
      {
        v3 = word_199934 + 1;
        byte_199BA3[word_199934] = result;
        word_199934 = v3;
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102597) --------------------------------------------------------
int sub_102597(int a1, int a2)
{
  int result; // eax
  int16_t i; // dx
  _BOOL2 v4; // cx
  int16_t v5; // bx

  result = sub_10248B(a1, a2);
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != currentPlayer_19999C )
    {
      if ( IsPlayerOmniscient_79E06(currentPlayer_19999C) || (result = 3753 * i, *(_BYTE *)((uint8_t*)players_197F98 + result + 36)) )
      {
        v4 = 0;
        for ( result = 0; (int16_t)result < word_199934 && !v4; ++result )
          v4 = i == (uint8_t)byte_199BA3[(int16_t)result];
        if ( !v4 )
        {
          result = word_199934;
          v5 = word_199934 + 1;
          byte_199BA3[word_199934] = i;
          word_199934 = v5;
        }
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102633) --------------------------------------------------------
int sub_102633(int a1, int a2)
{
  int result; // eax
  int16_t i; // dx
  _BOOL2 v4; // cx
  int16_t v5; // bx

  result = sub_10248B(a1, a2);
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != currentPlayer_19999C )
    {
      result = currentPlayer_19999C;
      LOBYTE(result) = IsPlayerOmniscient_79E06(currentPlayer_19999C);
      if ( (_BYTE)result == 1 )
      {
        result = 3753 * i;
        if ( !*(_BYTE *)((uint8_t*)players_197F98 + result + 36) )
        {
          v4 = 0;
          for ( result = 0; (int16_t)result < word_199934 && !v4; ++result )
            v4 = i == (uint8_t)byte_199BA3[(int16_t)result];
          if ( !v4 )
          {
            result = word_199934;
            v5 = word_199934 + 1;
            byte_199BA3[word_199934] = i;
            word_199934 = v5;
          }
        }
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (001026CF) --------------------------------------------------------
int16_t sub_1026CF( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 3671) & 0x3F;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (001026F1) --------------------------------------------------------
int sub_1026F1( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return (int)*(uint8_t *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 3671) >> 6;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00102711) --------------------------------------------------------
int16_t sub_102711( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + a1 + 3671) & 0x3F;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102739) --------------------------------------------------------
int sub_102739( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return (int)*(uint8_t *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + a1 + 3671) >> 6;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010275F) --------------------------------------------------------
/* PORT (vlna 130): thunk do tela sub_102711 (loc_102727). asm dava do eax
   `word_19199C` (C: currentPlayer_19999C), tedy index vlastni rasy. */
int16_t sub_10275F()
{
  return sub_102711(currentPlayer_19999C);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102776) --------------------------------------------------------
/* PORT (vlna 130): thunk do tela sub_102739 (loc_10274F) - tentyz bajt,
   ale horni dva bity. */
int sub_102776()
{
  return sub_102739(currentPlayer_19999C);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010278D) --------------------------------------------------------
int sub_10278D( int a1, int a2, int a3)
{
  int v3; // ecx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (uint8_t*)players_197F98 + 3753 * a1;
  result = a2;
  *(_BYTE *)(v3 + a2 + 3671) &= 0xC0u;
  *(_BYTE *)(v3 + a2 + 3671) |= a3 & 0x3F;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (001027B5) --------------------------------------------------------
void sub_1027B5( int a1, int a2, int a3)
{
  uint8_t *v1;

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
  *(_BYTE *)(v1 + 3671) = (*(_BYTE *)(v1 + 3671) & 0x3F) | (uint8_t)(a3 << 6);   /* wave 184: 1027D7 jmp 1027AC */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (001027D9) --------------------------------------------------------
int sub_1027D9( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + a1;
  *(_BYTE *)(result + 3671) &= 0xC0u;
  *(_BYTE *)(result + 3671) |= a2 & 0x3F;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010280D) --------------------------------------------------------
void sub_10280D( int a1, int a2)
{
  uint8_t *v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + a1;
  *(_BYTE *)(v1 + 3671) = (*(_BYTE *)(v1 + 3671) & 0x3F) | (uint8_t)(a2 << 6);   /* wave 184: 10283B jmp 102804 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010283D) --------------------------------------------------------
int sub_10283D( int a1)
{
  int result; // eax

  result = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + currentPlayer_19999C;
  *(_BYTE *)(result + 3671) &= 0xC0u;
  *(_BYTE *)(result + 3671) |= a1 & 0x3F;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102872) --------------------------------------------------------
void sub_102872(int a1)
{
  uint8_t *v1; // eax

  v1 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + currentPlayer_19999C;
  *(_BYTE *)(v1 + 3671) = (*(_BYTE *)(v1 + 3671) & 0x3F) | (uint8_t)(a1 << 6);   /* wave 184: 1028A0 jmp 102868 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (001028A2) --------------------------------------------------------
int sub_1028A2( int a1, int a2)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  if ( (*(_BYTE *)(v2 + 3671) & 0x3F) == 0 )
    return 0;
  --*(_BYTE *)(v2 + 3671);
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (001028D5) --------------------------------------------------------
int sub_1028D5( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + a1;
  if ( (*(_BYTE *)(v1 + 3671) & 0x3F) == 0 )
    return 0;
  --*(_BYTE *)(v1 + 3671);
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102912) --------------------------------------------------------
int sub_102912()
{
  int v0; // eax

  v0 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + currentPlayer_19999C;
  if ( (*(_BYTE *)(v0 + 3671) & 0x3F) == 0 )
    return 0;
  --*(_BYTE *)(v0 + 3671);
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010294B) --------------------------------------------------------
int sub_10294B( int a1, int a2)
{
  int v2; // eax
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 3753 * a1 + (uint8_t*)players_197F98 + (int16_t)a2;
  LOWORD(a2) = *(_BYTE *)(v2 + 3671) & 0x3F;
  v3 = a2 + 1;
  if ( (int16_t)v3 > 63 )
    return 0;
  *(_BYTE *)(v2 + 3671) = v3;
  return v3;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00102994) --------------------------------------------------------
int sub_102994()
{
  int v0; // edx
  int v1; // eax
  int v2; // edx

  v0 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
  v1 = v0 + currentPlayer_19999C;
  LOWORD(v0) = *(_BYTE *)(v1 + 3671) & 0x3F;
  v2 = v0 + 1;
  if ( (int16_t)v2 > 63 )
    return 0;
  *(_BYTE *)(v1 + 3671) = v2;
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (001029D1) --------------------------------------------------------
int16_t sub_1029D1(_WORD *a1)
{
  if ( (int16_t)(stardate_192FD8 + 30536) <= 350 )
  {
    *a1 = stardate_192FD8 + 30536;
    return 0;
  }
  else
  {
    *a1 = 350;
    return word_17D636;
  }
}
// 17D636: using guessed type int16_t word_17D636;
// 192FD8: using guessed type int stardate_192FD8;


//----- (001029FA) --------------------------------------------------------
void sub_1029FA(int a1)
{
  int16_t v2; // di
  int16_t i; // ax
  int v4; // ecx
  int16_t v5; // ax
  int16_t v6; // cx
  int16_t v7; // si
  int16_t v8; // si
  int16_t v9; // cx
  int16_t v10; // dx
  _WORD *v11; // ecx
  int16_t v12; // dx
  int16_t *v13; // eax
  int16_t v14; // cx
  int v15; // edx
  int v16; // eax
  int16_t v17; // si
  int v18; // edi
  int v19; // eax
  int16_t j; // [esp+4h] [ebp-8h]
  int16_t v21; // [esp+8h] [ebp-4h]

  if ( *(int16_t *)(a1 + 28) > 0 )
  {
    sub_117324(*(_WORD *)(a1 + 28));
    sub_117324(*(_WORD *)(a1 + 28) + 1);
  }
  *(_WORD *)(*(_DWORD *)a1 + 2 * *(int16_t *)(a1 + 8)) = 0;
  if ( !*(_WORD *)(a1 + 8) )
LABEL_70:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x102421 je epilog funkce */
  v2 = sub_113F8C();
  if ( v2 == *(_WORD *)(a1 + 28) && *(int16_t *)(a1 + 16) > 0 )
  {
    *(_WORD *)(a1 + 16) -= *(_WORD *)(a1 + 14);
    if ( *(int16_t *)(a1 + 16) < 0 )
      *(_WORD *)(a1 + 16) = 0;
    for ( i = *(_WORD *)(a1 + 16); (*(_BYTE *)(*(_DWORD *)a1 + 2 * i + 1) & 0x40) != 0 && i >= 0; --i )
      ;
    if ( i < 0 )
      goto LABEL_30;
  }
  else
  {
    if ( v2 != *(int16_t *)(a1 + 28) + 1 )
      goto LABEL_30;
    v4 = *(int16_t *)(a1 + 8);
    if ( *(int16_t *)(a1 + 18) >= v4 - 1 )
      goto LABEL_30;
    v5 = *(_WORD *)(a1 + 14) + *(_WORD *)(a1 + 16);
    if ( v5 + *(int16_t *)(a1 + 12) >= v4 )
    {
      v6 = *(_WORD *)(a1 + 8);
      v7 = *(_WORD *)(a1 + 22);
      do
      {
        if ( --v6 <= *(int16_t *)(a1 + 16) )
          break;
        v7 -= (*(_BYTE *)(*(_DWORD *)a1 + 2 * v6 + 1) & 0x40) != 0
            ? *(_WORD *)(a1 + 26)
            : *(_WORD *)(a1 + 24) + *(int16_t *)(a1 + 26) / 2;
      }
      while ( v7 >= *(int16_t *)(a1 + 20) );
      *(_WORD *)(a1 + 16) = v6 + 1;
    }
    else
    {
      *(_WORD *)(a1 + 16) = v5;
    }
    for ( i = *(_WORD *)(a1 + 16); (*(_BYTE *)(*(_DWORD *)a1 + 2 * i + 1) & 0x40) != 0; ++i )
      ;
    if ( i >= *(int16_t *)(a1 + 8) )
      goto LABEL_30;
  }
  *(_WORD *)(a1 + 16) = i;
LABEL_30:
  *(_WORD *)(intptr_t)*(uint32_t *)(a1 + 4) = *(_WORD *)(a1 + 20);
  v8 = 0;
  v9 = *(_WORD *)(a1 + 12);
  v21 = v9 + *(_WORD *)(a1 + 16);
  if ( v21 > *(int16_t *)(a1 + 8) )
    v21 = *(_WORD *)(a1 + 8) + 1;
  for ( j = *(_WORD *)(a1 + 16); j < v21; ++j )
  {
    if ( (*(_BYTE *)(*(_DWORD *)a1 + 2 * j + 1) & 0x40) != 0 )
    {
      v10 = *(_WORD *)(a1 + 26) + *(_WORD *)(2 * v8 + *(_DWORD *)(a1 + 4));
    }
    else
    {
      if ( v8 )
      {
        v11 = (_WORD *)(2 * v8 + *(_DWORD *)(a1 + 4));
        *v11 += *(int16_t *)(a1 + 26) / 2;
      }
      v9 = v8;
      v10 = *(_WORD *)(a1 + 24) + *(_WORD *)(*(_DWORD *)(a1 + 4) + 2 * v8);
    }
    *(_WORD *)(2 * ++v8 + *(_DWORD *)(a1 + 4)) = v10;
    if ( v10 > *(int16_t *)(a1 + 22) )
      break;
  }
  if ( v8 >= *(int16_t *)(a1 + 8) )
    v9 = *(_WORD *)(a1 + 8);
  if ( v9 > 0 )
    --v9;
  if ( !v2 )
    v2 = (uint16_t)GetHoverField_114177();
  if ( v2 == *(int16_t *)(a1 + 28) + 2 && *(int16_t *)(a1 + 10) >= 0 )
  {
    v12 = GetMouseY_123AE7();
    for ( *(_WORD *)(a1 + 10) = 0; v9 > *(int16_t *)(a1 + 10); ++*(_WORD *)(a1 + 10) )
    {
      v13 = (int16_t *)(2 * *(int16_t *)(a1 + 10) + *(_DWORD *)(a1 + 4));
      if ( v12 >= *v13 && v12 < v13[1] )
        break;
    }
    *(_WORD *)(a1 + 10) += *(_WORD *)(a1 + 16);
  }
  v14 = *(_WORD *)(a1 + 16) + v9;
  *(_WORD *)(a1 + 18) = v14;
  if ( *(int16_t *)(a1 + 10) >= 0 )
  {
    v15 = *(int16_t *)(a1 + 10);
    v16 = 2 * v15 + *(_DWORD *)a1;
    if ( (*(_BYTE *)(v16 + 1) & 0x40) == 0 && (*(_BYTE *)(v16 + 3) & 0x40) != 0 && v15 + 1 <= v14 )
      ++*(_WORD *)(a1 + 10);
  }
  v17 = *(_WORD *)(a1 + 16);
  v18 = 0;
  while ( v17 <= v14 )
  {
    v19 = 2 * (int16_t)v18++;
    VCALL(a1 + 30, void (*)(_DWORD, _DWORD))(v17++, *(int16_t *)(*(_DWORD *)(a1 + 4) + v19));
  }
  if ( *(int16_t *)(a1 + 28) > 0 )
  {
    if ( *(_WORD *)(a1 + 16) )
      sub_1173DC(*(_WORD *)(a1 + 28));
    if ( *(int16_t *)(a1 + 18) < *(int16_t *)(a1 + 8) - 1 )
      sub_1173DC(*(_WORD *)(a1 + 28) + 1);
  }
  if ( *(int16_t *)(a1 + 10) < 0 )
    *(_WORD *)(a1 + 10) = 0;
  goto LABEL_70;
}


//----- (00102CDF) --------------------------------------------------------
int ResetPaletteDarkness_102CDF()
{
  SetPaletteDarkness_132C80(100);
  return ClearPaletteChanged_131922(0, 255);
}


//----- (00102CF9) --------------------------------------------------------
int16_t sub_102CF9()
{
  int16_t result; // ax
  int16_t v1; // dx
  int16_t v2; // bx

  result = GetFieldCount_113E65();
  v1 = 1;
  v2 = result - 1;
  while ( v1 <= v2 )
    result = (uint16_t)sub_117324(v1++);
  return result;
}


//----- (00102D1B) --------------------------------------------------------
int16_t sub_102D1B()
{
  int16_t result; // ax
  int16_t v1; // dx
  int16_t v2; // bx

  result = GetFieldCount_113E65();
  v1 = 1;
  v2 = result - 1;
  while ( v1 <= v2 )
    result = sub_1173DC(v1++);
  return result;
}


//----- (00102D3D) --------------------------------------------------------
char *sub_102D3D(char *result)
{
  int16_t v1; // bx
  int16_t v2; // dx
  int16_t v3; // cx
  int16_t i; // dx

  v1 = (int16_t)result;
  if ( (int16_t)result >= 1 )
  {
    v2 = 1;
    v3 = (int16_t)result;
    while ( v2 <= v3 )
      sub_1173DC(v2++);
    result = (char *)sub_11E718();
    for ( i = 1; i <= v1; ++i )
      result = sub_117324(i);
  }
  return result;
}


//----- (00102D7D) --------------------------------------------------------
char *sub_102D7D(char *result, int a2)
{
  int16_t i; // dx

  for ( i = (int16_t)result; i <= a2; ++i )
    result = sub_117324(i);
  return result;
}


//----- (00102D94) --------------------------------------------------------
int16_t sub_102D94( int result, int a2)
{
  int16_t i; // dx

  for ( i = result; i <= a2; ++i )
    result = sub_1173DC(i);
  return result;
}


