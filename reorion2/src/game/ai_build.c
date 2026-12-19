#include <stdarg.h>
#include "orion_common.h"

/* AI build choices (0xCF398 - 0xD0D2F) */

//----- (000CF398) --------------------------------------------------------
char *GetBuildItemNameAI_CF398( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  if ( a1 == -37 )
    return aAiTradeGoods;
  else
    return GetBuildItemName_B2FFA(a1);
}


//----- (000CF3BD) --------------------------------------------------------
int sub_CF3BD( int a1)
{
  int v1; // ebx
  int v2; // edx
  int v3; // eax
  int v4; // edx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  v2 = (uint8_t*)players_197F98 + 3753 * a1;
  v3 = 3 * a1;
  LOWORD(v2) = *(_WORD *)(v2 + 56);
  LOWORD(v3) = (uint8_t)byte_1A7236[v3];
  v4 = v2 - v3;
  byte_1A724C[v1] = 0;
  result = v4;
  if ( (v4 & 0x8000u) != 0 )
  {
    result = (4 - (int16_t)v4) / 5;
    byte_1A724C[v1] = result;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000CF40D) --------------------------------------------------------
int sub_CF40D( int a1)
{
  int v2; // ecx
  int v3; // eax
  int v4; // esi
  int v5; // edi
  int v6; // edx
  int v7; // eax
  int16_t *v8; // eax
  int v9; // ecx
  int v10; // ecx
  int v11; // edx
  int v12; // edx
  int v13; // eax
  int v14; // ecx
  int v15; // eax
  int64_t v16; // rax
  int v17; // eax
  int v18; // edi
  int v19; // eax
  int v20; // eax
  int v21; // edx
  signed int v22; // esi
  int v23; // eax
  _BOOL1 v24; // cl
  int v26; // [esp+0h] [ebp-54h]
  int v27; // [esp+4h] [ebp-50h]
  int v28; // [esp+14h] [ebp-40h]
  int v29; // [esp+18h] [ebp-3Ch]
  int v30; // [esp+1Ch] [ebp-38h]
  int v31; // [esp+20h] [ebp-34h]
  int v32; // [esp+24h] [ebp-30h]
  int v33; // [esp+28h] [ebp-2Ch]
  int v34; // [esp+2Ch] [ebp-28h]
  int v35; // [esp+30h] [ebp-24h]
  int v36; // [esp+34h] [ebp-20h]
  int v37; // [esp+38h] [ebp-1Ch]
  int v38; // [esp+3Ch] [ebp-18h]
  int v39; // [esp+40h] [ebp-14h]
  int v40; // [esp+44h] [ebp-10h]
  int v41; // [esp+48h] [ebp-Ch]
  _BOOL1 v42; // [esp+4Ch] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = numPlayers_199998;
  v42 = players_197F98[a1].objective == 1;
  v28 = 3753 * numPlayers_199998;
  v3 = 3 * numPlayers_199998;
  v41 = 0;
  v34 = 0;
  v27 = 0;
  v38 = 0;
  v33 = 0;
  v29 = 0;
  v40 = 0;
  v37 = 0;
  v35 = numPlayers_199998;
  v31 = 0;
  v36 = 2 * numPlayers_199998;
  v4 = 14 * numPlayers_199998;
  while ( v2 > 0 )
  {
    v28 -= 3753;
    --v35;
    v36 -= 2;
    v3 -= 3;
    --v2;
    v4 -= 14;
    if ( v2 != a1
      && (!*(_WORD *)(58 * a1 + dword_1AA204 + 12) && *(_BYTE *)(v28 + (uint8_t*)players_197F98 + 40) == 100
       || *(_BYTE *)(v2 + dword_1AA204 + 58 * a1 + 14)) )
    {
      v32 = (uint8_t)byte_1A7274[v36];
      v27 += v32;
      ++v41;
      if ( v34 < v32 )
        v34 = (uint8_t)byte_1A7274[v36];
      v33 += dword_1A7454[v3];
      if ( v38 < dword_1A7454[v3] )
        v38 = dword_1A7454[v3];
      if ( v29 < dword_1A7254[v35] )
        v29 = dword_1A7254[v35];
      if ( v40 < (uint8_t)byte_1A7284[v36] )
        v40 = (uint8_t)byte_1A7284[v36];
      if ( v37 < dword_1A72C8[v4] )
        v37 = dword_1A72C8[v4];
      v39 = 9;
      v5 = v4 * 4 + 36;
      do
      {
        v5 -= 4;
        --v39;
        if ( *(int *)((char *)&dword_1A7294 + v5) && v31 < v39 )
          v31 = v39;
      }
      while ( v39 > 0 );
    }
  }
  dword_1A72B8[14 * a1] = v31 + 1;
  if ( v38 < dword_1A7454[3 * a1] || !*(_WORD *)(dword_1AA204 + 58 * a1 + 12) )
    dword_1A72B8[14 * a1] += Random_1247A0(2u) - 1 + v42;
  if ( !v41 )
    v41 = 1;
  v6 = (uint8_t*)players_197F98;
  byte_1A7275[2 * a1] = 0;
  if ( *(_BYTE *)(v6 + 3753 * a1 + 468) == 3 && dword_1A72C8[14 * a1] > 1 )
  {
    v30 = (*(int16_t *)(dword_1AA204 + 58 * a1) + 2) / 3;
    v7 = (v34 + v27 / v41 + 1) / 2;
    if ( (uint8_t)byte_1A7274[2 * a1] < v7 )
      byte_1A7275[2 * a1] = v7 - byte_1A7274[2 * a1];
    v8 = (int16_t *)(dword_1AA204 + 58 * a1);
    if ( v8[6] > 0 )
    {
      v9 = v42 + v8[6];
      v10 = ISqrt_134C92(*v8) + v9;
      v11 = (uint8_t)byte_1A7274[2 * a1];
      if ( v11 < v10 )
      {
        v12 = v10 - v11;
        if ( (uint8_t)byte_1A7275[2 * a1] < v12 )
          byte_1A7275[2 * a1] = v12;
      }
    }
    if ( (uint8_t)byte_1A7274[2 * a1] < 0x14u )
    {
      if ( (uint8_t)byte_1A7275[2 * a1] > v30 )
      {
        byte_1A7275[2 * a1] = v30;
        if ( !*(_WORD *)(58 * a1 + dword_1AA204 + 12) )
          byte_1A7275[2 * a1] = (int)(uint8_t)byte_1A7275[2 * a1] >> 2;
      }
    }
    else
    {
      byte_1A7275[2 * a1] = 0;
    }
    if ( (uint8_t)byte_1A7275[2 * a1] > 1u
      && players_197F98[a1].commandPoints < (uint16_t)players_197F98[a1].usedCommandPoints )
    {
      byte_1A7275[2 * a1] = 1;
    }
  }
  if ( v42 )
    v13 = v38;
  else
    v13 = (v38 + v33 / v41 + 1) / 2;
  v14 = 3 * a1;
  dword_1A745C[v14] = 0;
  if ( v13 > dword_1A7454[v14] )
  {
    dword_1A745C[3 * a1] = v13 - dword_1A7454[3 * a1];
    if ( !*(_WORD *)(58 * a1 + dword_1AA204 + 12) )
      dword_1A745C[3 * a1] /= 2;
  }
  if ( dword_1A745C[3 * a1] && (v15 = 3753 * a1 + (uint8_t*)players_197F98, *(_WORD *)(v15 + 58) <= *(_WORD *)(v15 + 60)) )
  {
    if ( *(int *)(v15 + 50) >= 50 && *(int16_t *)(v15 + 178) >= 50 )
    {
      if ( *(int16_t *)(v15 + 178) < 1024 )
      {
        v16 = dword_1A745C[3 * a1] * ISqrt_134C92(*(int16_t *)(v15 + 178));
        dword_1A745C[3 * a1] = (int)(v16 - (__CFSHL__(HIDWORD(v16), 5) + 32 * HIDWORD(v16))) >> 5;
        if ( !(uint16_t)sub_D1006(a1) )
        {
          v17 = ISqrt_134C92(dword_1A745C[3 * a1]);
          dword_1A745C[3 * a1] = (v17 - (__CFSHL__(v17 >> 31, 4) + 16 * (v17 >> 31))) >> 4;
        }
      }
    }
    else
    {
      dword_1A745C[3 * a1] = 0;
    }
  }
  else if ( *(int16_t *)(dword_1AA204 + 58 * a1 + 12) > 0 && Random_1247A0(10 - v42) == 1 )
  {
    dword_1A745C[3 * a1] += 4 * v42 + 1;
  }
  v18 = (uint8_t*)players_197F98 + 3753 * a1;
  if ( *(int16_t *)(v18 + 178) < 1024 )
  {
    if ( v37 < dword_1A72C8[14 * a1] )
    {
      v20 = v37 * dword_1A745C[3 * a1] / dword_1A72C8[14 * a1];
LABEL_68:
      dword_1A745C[3 * a1] = v20;
    }
  }
  else if ( dword_1A745C[3 * a1] < 10 && dword_1A72C4[14 * a1] )
  {
    v19 = dword_1A7458[3 * a1] / dword_1A72C4[14 * a1];
    v26 = *(int16_t *)(v18 + 58);
    if ( dword_1A72C0[14 * a1] >= v26 )
      v20 = *(int16_t *)(v18 + 178) * v19 / 15;
    else
      v20 = (v26 - dword_1A72C0[14 * a1]) * v19;
    goto LABEL_68;
  }
  byte_1A7285[2 * a1] = 0;
  if ( dword_1A7454[3 * a1] > 0 )
  {
    v21 = 63 - sub_1026CF(a1, a1);
    if ( *(int16_t *)(dword_1AA204 + 58 * a1 + 10) > 0 && v21 > 0 )
    {
      if ( (uint8_t)byte_1A7284[2 * a1] < v40 )
        byte_1A7285[2 * a1] = v40 - byte_1A7284[2 * a1];
      if ( (uint8_t)byte_1A7284[2 * a1] < v40 + 2 )
      {
        v22 = players_197F98[a1].traits[9];
        if ( (int)Random_1247A0(0x64u) <= v22 )
          ++byte_1A7285[2 * a1];
      }
      if ( !players_197F98[a1].objective && Random_1247A0(2u) == 1 )
        ++byte_1A7285[2 * a1];
      if ( byte_1A7285[2 * a1] )
      {
        v23 = 3753 * a1 + (uint8_t*)players_197F98;
        if ( *(int16_t *)(58 * a1 + dword_1AA204 + 10) * (2 * (*(_BYTE *)(v23 + 2216) > 0) + 2) < (uint8_t)byte_1A7284[2 * a1] )
        {
          if ( (uint8_t)byte_1A7285[2 * a1] <= 1u )
          {
            v24 = *(char *)(v23 + 2216) > 0 || Random_1247A0(4u) == 1;
            byte_1A7285[2 * a1] = v24;
          }
          else
          {
            byte_1A7285[2 * a1] = ISqrt_134C92((uint8_t)byte_1A7285[2 * a1]);
          }
        }
      }
      if ( v21 < (uint8_t)byte_1A7285[2 * a1] )
        byte_1A7285[2 * a1] = v21;
    }
  }
  if ( !byte_1A7234[3 * a1] )
    byte_1A7235[3 * a1] = 1;
  return sub_CF3BD(a1);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1A7254: using guessed type int dword_1A7254[];
// 1A7294: using guessed type int dword_1A7294;
// 1A72B8: using guessed type int dword_1A72B8[];
// 1A72C0: using guessed type int dword_1A72C0[];
// 1A72C4: using guessed type int dword_1A72C4[];
// 1A72C8: using guessed type int dword_1A72C8[99];
// 1A7454: using guessed type int dword_1A7454[];
// 1A7458: using guessed type int dword_1A7458[];
// 1A745C: using guessed type int dword_1A745C[22];
// 1AA204: using guessed type int dword_1AA204;


//----- (000CFAE5) --------------------------------------------------------
int16_t sub_CFAE5(uint8_t* a1)
{
  int v2;   /* 0xCFB0E edx = 16 * ship index */
  int v3;
  int v4;
  uint32_t v5;
  uint32_t v6;
  uint32_t v7;
  uint32_t v8;
  uint32_t v9;
  uint32_t v10;
  uint32_t v11;
  uint32_t v12;
  uint8_t *v13;

  v2 = 16 * (int)((a1 - (uint8_t *)(intptr_t)ships_197F9C) / 129);
  v4 = *(char *)(a1 + 99);
  if ( !*(_WORD *)(dword_1AA204 + 58 * v4 + 12) )
  {
    /* no war: mean over the players at "100" (0xCFB49) */
    v5 = 0;
    v6 = 0;
    for ( v3 = numPlayers_199998 - 1; v3 >= 0; --v3 )
    {
      if ( v3 == v4 )
        continue;
      v13 = (uint8_t *)players_197F98 + 3753 * v3;
      if ( !v13[36] && v13[40] == 100 )
      {
        ++v5;
        v6 += *(uint16_t *)(dword_1AA1DC + v2 + 2 * v3);
      }
    }
    return v5 ? (int16_t)(v6 / v5) : 0;
  }
  v7 = 0;            /* var_34 sum at 100 */
  v8 = 0xFFFFFFFF;   /* var_C min at 100 */
  v9 = 0;            /* var_4 count at 100 */
  v10 = 0;           /* var_20 sum of the others */
  v11 = 0xFFFFFFFF;  /* var_24 min of the others */
  v12 = 0;           /* var_8 count of the others */
  for ( v3 = numPlayers_199998 - 1; v3 >= 0; --v3 )
  {
    if ( v3 == v4 )
      continue;
    v13 = (uint8_t *)players_197F98 + 3753 * v3;
    if ( v13[36] || !*(_BYTE *)(dword_1AA204 + 58 * v4 + v3 + 14) )
      continue;
    v5 = *(uint16_t *)(dword_1AA1DC + v2 + 2 * v3);
    if ( v13[40] == 100 )
    {
      v7 += v5;
      if ( v5 < v8 )
        v8 = v5;
      ++v9;
    }
    else
    {
      v10 += v5;
      if ( v5 < v11 )
        v11 = v5;
      ++v12;
    }
  }
  if ( !v9 )
    return v12 ? (int16_t)(v10 / v12) : 0;
  if ( !v12 )
    return (int16_t)(v7 / v9);
  if ( v11 < v8 )
    return (int16_t)v11;
  v5 = (uint8_t)byte_CF38A[(uint8_t)difficulty_199CB0];   /* 0xCFC97 */
  return (int16_t)((v8 * v5 + v11) / (v5 + 1));
}
// CFC74: conditional instruction was optimized away because %var_4.4!=0
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1DC: using guessed type int dword_1AA1DC;
// 1AA204: using guessed type int dword_1AA204;


//----- (000CFCB6) --------------------------------------------------------
int sub_CFCB6(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // edx
  int v5; // eax
  _BYTE *v6; // ebx
  int v7; // edx
  int16_t v8; // ax
  int v9; // edx
  int16_t v10; // ax
  int v11; // ebx
  int v12; // edx
  int v13; // eax
  int16_t v14; // si
  int16_t v15; // cx
  int result; // eax
  int16_t i; // cx

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  memset(dword_1A7454, 0, 96);
  memset(dword_1A7294, 0, 448);
  memset(dword_1A7254, 0, 32);
  memset(byte_1A7234, 0, 24);
  v4 = 0;
  memset(byte_1A7274, 0, 16);
  v5 = 129 * numShips_199994;
  v6 = (_BYTE *)(v5 + ((uint8_t*)ships_197F9C));
  while ( (unsigned int)v6 > ((uint8_t*)ships_197F9C) )
  {
    v6 -= 129;
    if ( ((char)v6[100] < 5 || v6[100] == 6) && (char)v6[99] < 8 )
    {
      LOBYTE(v5) = v6[17];
      if ( (_BYTE)v5 )
      {
        if ( (uint8_t)v5 <= 1u )
        {
          v5 = 3 * (char)v6[99];
          ++byte_1A7234[v5];
          if ( v6[100] == 2 || v6[100] == 1 )
          {
            v5 = 3 * (char)v6[99];
            ++byte_1A7236[v5];
          }
        }
        else if ( (uint8_t)v5 <= 2u )
        {
          v5 = (char)v6[99];
          ++byte_1A7274[2 * v5];
        }
      }
      else
      {
        v7 = 3 * (char)v6[99];
        v8 = sub_CFAE5(v6);   /* wave 182: result was dropped */
        dword_1A7454[v7] += v8;
        if ( v6[100] != 6 )
        {
          v9 = 3 * (char)v6[99];
          v10 = sub_CFAE5(v6);   /* wave 182: result was dropped */
          dword_1A7458[v9] += v10;
        }
        ++dword_1A7294[14 * (char)v6[99] + (uint8_t)v6[16]];
        dword_1A72C8[14 * (char)v6[99]] += (uint8_t)byte_CF38F[(uint8_t)v6[16]];
        v4 = (uint8_t)v6[16] + 1;
        dword_1A72C0[14 * (char)v6[99]] += v4;
        v5 = 56 * (char)v6[99];
        ++*(int *)((char *)&dword_1A72BC + v5);
        if ( v6[100] != 6 )
        {
          v5 = 56 * (char)v6[99];
          v4 = (uint8_t)v6[16] + 1;
          *(int *)((char *)dword_1A72C4 + v5) += v4;
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(v5, v4, (int)v6, a4);
  v11 = 16;
  v12 = 0;
  v13 = memset(byte_1A7284, 0, 16);
  v14 = numPlayers_199998;
  while ( v14 > 0 )
  {
    v15 = numPlayers_199998;
    --v14;
    while ( v15 > 0 )
    {
      v12 = --v15;
      v11 = v14;
      LOWORD(v13) = sub_1026CF(v14, v15);
      byte_1A7284[2 * v14] += v13;
    }
  }
  ServiceAudioTick_FE8BE(v13, v12, v11, a4);
  for ( i = numPlayers_199998; i > 0; result = sub_CF40D(i) )
    --i;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199998: using guessed type int16_t numPlayers_199998;
// 1A7254: using guessed type int dword_1A7254[];
// 1A7294: using guessed type int dword_1A7294[];
// 1A72BC: using guessed type int dword_1A72BC;
// 1A72C0: using guessed type int dword_1A72C0[];
// 1A72C4: using guessed type int dword_1A72C4[];
// 1A72C8: using guessed type int dword_1A72C8[99];
// 1A7454: using guessed type int dword_1A7454[];
// 1A7458: using guessed type int dword_1A7458[];


//----- (000CFEAB) --------------------------------------------------------
void BuildCanBuildTable_CFEAB(char *a1, int a2)
{
  int16_t i; // bx
  char v4; // al

  for ( i = 1; i < 49; ++i )
  {
    v4 = CanColonyBuild_E11BC(a1, i);   /* wave 182: result in al */
    if ( v4 == 1 )
      *(_WORD *)(a2 + 2 * i) = 1;
  }
}


//----- (000CFEDC) --------------------------------------------------------
int sub_CFEDC(int a1)
{
  return *(int16_t *)(a1 + 233) + ((int)*(uint8_t *)(a1 + 10) >> 3) - *(uint8_t *)(a1 + 240);
}


//----- (000CFF02) --------------------------------------------------------
char sub_CFF02(char *a1)
{
  char *v1; // edx
  unsigned int v3; // ebx
  int v4; // ebx
  uint8_t v5; // bl

  v1 = &a1[4 * (uint8_t)a1[10] + 12];
  while ( 1 )
  {
    if ( a1 + 12 >= v1 )
      return 0;
    v1 -= 4;
    v3 = *(_DWORD *)v1 & 0xF;
    if ( v3 < 8 && v3 != *a1 )
    {
      v4 = 3753 * v3 + (uint8_t*)players_197F98;
      if ( !*(_BYTE *)(v4 + 36) )
      {
        v5 = *(_BYTE *)(*a1 + v4 + 1575);
        if ( v5 >= 4u && v5 <= 6u )
          break;
      }
    }
  }
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000D0036) --------------------------------------------------------
int sub_D0036(char *a1, int a2)
{
  int v3; // edi
  char v4; // al
  int v5; // ebx
  int v6; // eax
  uint8_t *v7; // esi
  _BOOL1 v8; // al
  _BOOL1 v9; // ah
  int v10; // ebx
  int v11; // eax
  _BOOL1 v12; // zf
  int v13; // eax
  int v14; // ebx
  int v15; // eax
  _BOOL1 v16; // zf
  int v17; // ebx
  int v18; // ebx
  int v19; // eax
  int v20; // ebx
  int v21; // eax
  int v22; // eax
  bool v23; // ebx
  int v24; // ebx
  char v25; // al
  int v26; // ecx
  int16_t v27; // ax
  _BOOL1 v28; // zf
  int v29; // ebx
  int v30; // eax
  int v31; // eax
  int v32; // eax
  char v33; // al
  char v34; // cl
  int v36; // [esp+4h] [ebp-40h]
  bool v37; // [esp+8h] [ebp-3Ch]
  int v38; // [esp+Ch] [ebp-38h]
  int v39; // [esp+10h] [ebp-34h]
  bool v40; // [esp+18h] [ebp-2Ch]
  int v41; // [esp+1Ch] [ebp-28h]
  int v42; // [esp+20h] [ebp-24h]
  int v43; // [esp+24h] [ebp-20h]
  bool v44; // [esp+28h] [ebp-1Ch]
  int v45; // [esp+2Ch] [ebp-18h]
  int v46; // [esp+30h] [ebp-14h]
  char v47; // [esp+3Ch] [ebp-8h]
  uint8_t v48; // [esp+40h] [ebp-4h]

  v41 = *a1;
  v46 = (int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361;
  v3 = (uint8_t*)players_197F98 + 3753 * v41;
  v4 = *(_BYTE *)(v3 + 40);
  v5 = 0;
  v44 = v4 == 5;
  v40 = v4 == 4;
  v43 = v4 == 1;
  v37 = v4 == 3;
  if ( *(int *)(v3 + 50) >= 1500 )
    v6 = ISqrt_134C92((int)(*(int16_t *)(v3 + 178)
                        - (__CFSHL__((uint64_t)*(int16_t *)(v3 + 178) >> 32, 6)
                         + ((uint64_t)*(int16_t *)(v3 + 178) >> 32 << 6))) >> 6);
  else
    v6 = 0;
  v45 = v6;
  v39 = planets_1930D4[*((int16_t *)a1 + 1)].star;
  v38 = 17 * *((int16_t *)a1 + 1) + (uint8_t*)planets_1930D4;
  v7 = (uint8_t *)(dword_1AA1F8 + 49 * v39 + 1 + 6 * v41);
  v48 = *(_BYTE *)(7 * v46 + dword_1AA1EC + 4) + *(_BYTE *)(7 * v46 + dword_1AA1EC + 3);
  v42 = 7 * v46 + dword_1AA1EC;
  v8 = !a1[317] && *(_BYTE *)(v3 + 301) == 3 && *(_BYTE *)(v38 + 10) <= 2u;
  v47 = 0;
  if ( v45 > 10 )
    v45 = 10;
  if ( (unsigned int)(players_197F98[v41].traits[0] / 2) <= 1
    && (!a1[332] && *(_BYTE *)(v3 + 382) == 3 || !a1[312] && *(_BYTE *)(v3 + 293) == 3) )
  {
    v47 = 1;
  }
  v9 = v8 || v47;
  v36 = 7 * v46;
  switch ( a2 )
  {
    case 2:
      if ( (uint8_t)a1[10] >= 3u || v45 )
      {
        v5 = v7[1] + 2 * *(uint8_t *)(7 * v46 + dword_1AA1EC + 5) + *v7 + 3 * v7[2] + v7[3];
        if ( v5 )
          v5 += v43;
      }
      if ( !a1[332] && (unsigned int)(players_197F98[v41].traits[0] / 2) <= 1 )
        v5 += 6;
      if ( sub_CFF02(a1) )
        ++v5;
      goto LABEL_87;
    case 3:
      if ( v9 && !*(_BYTE *)(dword_1AA1EC + 7 * v46 + 5) )
        goto LABEL_61;
      if ( (((int)stars_19306C[v39].hasWarpFieldInterdictor >> v41) & 1) != 0 )
        goto LABEL_87;
      v20 = v7[1] + *v7 + 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5);
      v21 = 3 * v7[2];
      goto LABEL_85;
    case 4:
      v5 = 5;
      goto LABEL_61;
    case 5:
    case 32:
      goto LABEL_116;
    case 6:
      if ( !v9 && !*(_BYTE *)(v3 + 1437) )
        v5 = 4 * v37 + 11;
      goto LABEL_61;
    case 7:
      v23 = v40;
      v22 = (uint8_t)a1[10] + 13;
      goto LABEL_107;
    case 8:
      if ( v9 && !*(_BYTE *)(dword_1AA1EC + 7 * v46 + 5) )
        goto LABEL_61;
      v11 = 3 * *v7 + 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5) + 6 * v7[1];
      v10 = 12 * v7[2];
      goto LABEL_25;
    case 9:
      if ( players_197F98[v41].traits[0] / 2 != 3 && *(_WORD *)(v3 + 41) == *((_WORD *)a1 + 1) )
        v5 = 100;
      goto LABEL_61;
    case 10:
      if ( v9 )
        goto LABEL_61;
      if ( *(char *)(v3 + 2208) < 0 )
        v5 = v44;
      goto LABEL_87;
    case 12:
      v5 = 4 * v40;
      v22 = (uint8_t)a1[10] + 12;
      goto LABEL_173;
    case 13:
      if ( v9 )
        goto LABEL_61;
LABEL_116:
      if ( !v48 )
        goto LABEL_61;
      if ( *((int16_t *)a1 + 4) <= 5 )
        goto LABEL_61;
      v5 = v44;
      if ( *((int16_t *)a1 + 4) <= 10 )
        goto LABEL_61;
      v22 = ISqrt_134C92(*((int16_t *)a1 + 4));
      goto LABEL_173;
    case 15:
      if ( !v9 )
        v5 = v44 + 18;
      goto LABEL_61;
    case 16:
      if ( *(_BYTE *)(v42 + 2) )
      {
        if ( *(int16_t *)(v3 + 176) >= 0 )
          v24 = 4;
        else
          v24 = 8;
        v5 = v44 + v24;
      }
      goto LABEL_61;
    case 17:
      v5 = v44;
      goto LABEL_60;
    case 19:
      if ( !v9 && !*(_BYTE *)(v3 + 1437) )
        v5 = 11;
      goto LABEL_61;
    case 20:
      if ( players_197F98[v41].traits[0] / 2 != 3
        && ((uint8_t)a1[10] >= 3u || v45 && (uint8_t)a1[10] >= 2u) )
      {
        v5 = 10;
      }
      goto LABEL_61;
    case 21:
      if ( !*(_BYTE *)(v42 + 2) )
        goto LABEL_61;
      v25 = a1[221];
      if ( v25 )
      {
        if ( (uint8_t)v25 <= 1u )
        {
          v5 = 11;
        }
        else if ( v25 == 2 )
        {
          v5 = 10;
        }
        else
        {
          v5 = 6;
        }
      }
      else
      {
        v5 = 12;
      }
      if ( *(int16_t *)(v3 + 176) < 0 )
        v5 -= *(int16_t *)(v3 + 176);
      v22 = 4 * v44;
      goto LABEL_173;
    case 22:
      if ( (uint8_t)a1[10] >= 2u || v45 )
      {
        v5 = 2 * v7[3] + 6 * v7[2] + 3 * v7[1] + *v7 + 5 * *(uint8_t *)(7 * v46 + dword_1AA1EC + 5);
        if ( v5 )
          v5 += v43;
      }
      if ( !a1[312] && (unsigned int)(players_197F98[v41].traits[0] / 2) <= 1 )
        v5 += 12;
      if ( sub_CFF02(a1) )
        v5 += 3;
      goto LABEL_60;
    case 23:
      if ( v9 && !*(_BYTE *)(7 * v46 + dword_1AA1EC + 5) )
        goto LABEL_61;
      v14 = 12 * v7[2] + 4 * v7[1] + *v7 + 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5);
      v13 = 2 * v7[3];
      goto LABEL_55;
    case 24:
      if ( v9 && !*(_BYTE *)(7 * v46 + dword_1AA1EC + 5) )
        goto LABEL_61;
      v13 = 4 * v7[1] + 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5) + *v7 + 12 * v7[2];
      v14 = 2 * v7[3];
      goto LABEL_55;
    case 25:
      v26 = 17 * *((int16_t *)a1 + 1);
      v27 = *(uint8_t *)(v26 + (uint8_t*)planets_1930D4 + 6);
      if ( *(_BYTE *)(v3 + 2218) )
      {
        if ( *(_BYTE *)(v26 + (uint8_t*)planets_1930D4 + 6) )
          goto LABEL_61;
        goto LABEL_144;
      }
      if ( *(_BYTE *)(v3 + 2217) )
        v28 = v27 == 1;
      else
        v28 = v27 == 0;
      if ( v28 )
      {
LABEL_144:
        v5 = v44 + 3;
        goto LABEL_61;
      }
      if ( v27 == 2 )
        v5 = v44 + 6;
LABEL_61:
      if ( v5 <= 0 )
        return 0;
      if ( v5 > 1000 )
        return 1000;
      return v5;
    case 26:
      if ( v9 && !*(_BYTE *)(dword_1AA1EC + 7 * v46 + 5) )
        goto LABEL_61;
      v17 = 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5);
      goto LABEL_78;
    case 27:
    case 42:
      if ( !v9 )
        goto LABEL_77;
      v16 = *(_BYTE *)(dword_1AA1EC + 7 * v46 + 5) == 0;
      goto LABEL_76;
    case 28:
      if ( v9 && !*(_BYTE *)(7 * v46 + dword_1AA1EC + 5) )
        goto LABEL_61;
      v13 = 8 * v7[1] + 4 * *v7 + 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5) + 12 * v7[2];
      v14 = 4 * v7[3];
LABEL_55:
      v5 = v13 + v14;
      if ( v5 )
        v5 += v43;
      if ( *(_BYTE *)(v38 + 8) != 1 )
        goto LABEL_60;
      v15 = 2 * v44;
      goto LABEL_59;
    case 29:
      if ( v9 || (uint8_t)a1[10] < 5u )
        goto LABEL_61;
      v29 = (uint8_t)a1[10];
      v30 = *(uint8_t *)(v42 + 1);
      goto LABEL_154;
    case 30:
      if ( !v9 && !*(_BYTE *)(v3 + 1437) )
        v5 = 3 * v37 + 8;
      goto LABEL_61;
    case 31:
      if ( players_197F98[v41].traits[0] / 2 != 3
        && ((uint8_t)a1[10] >= 3u || v45 && (uint8_t)a1[10] >= 2u) )
      {
        v5 = 16;
      }
      goto LABEL_61;
    case 33:
      v5 = (2 * (uint8_t)a1[10] + *(uint8_t *)(v42 + 1)) / 3;
      v32 = v40 + v44 + v48;
      goto LABEL_172;
    case 34:
      v5 = 2 * v40 + 12;
      goto LABEL_61;
    case 35:
      if ( !v9 && !*(_BYTE *)(v3 + 1437) )
        v5 = 2 * v37 + 5;
      goto LABEL_61;
    case 36:
      v23 = v40;
      v22 = (uint8_t)a1[10] + 5;
LABEL_107:
      v5 = 2 * v23;
      goto LABEL_173;
    case 37:
      if ( v9 || !*(_BYTE *)(v42 + 2) || !a1[221] )
        goto LABEL_61;
      if ( *(int16_t *)(v3 + 176) < 0 )
        goto LABEL_169;
      v5 = 3;
      goto LABEL_171;
    case 38:
      if ( v9 || *(int16_t *)(a1 + 233) < 17 && (uint8_t)a1[10] < 5u && !v45 )
        goto LABEL_61;
      v31 = ISqrt_134C92(*(int16_t *)(a1 + 233) - 15);
      goto LABEL_155;
    case 39:
      if ( v9 || (uint8_t)a1[10] < 3u )
        goto LABEL_61;
      v30 = (uint8_t)a1[10];
      v29 = *(uint8_t *)(v42 + 1);
LABEL_154:
      v31 = (v40 + v29 + v30) / 3;
LABEL_155:
      v5 = v31;
      goto LABEL_61;
    case 40:
      if ( v9 && !*(_BYTE *)(dword_1AA1EC + 7 * v46 + 5) )
        goto LABEL_61;
      v10 = 8 * v7[1] + 4 * *v7 + 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5);
      v11 = 16 * v7[2];
      goto LABEL_25;
    case 41:
      if ( v9 && !*(_BYTE *)(dword_1AA1EC + 7 * v46 + 5) )
        goto LABEL_61;
      v10 = 6 * v7[1] + 3 * *v7 + 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5);
      v11 = 12 * v7[2];
LABEL_25:
      v5 = 3 * v7[3] + v11 + v10;
      if ( *(_WORD *)(v3 + 58) <= *(_WORD *)(v3 + 60) )
        v5 += *(int16_t *)(v3 + 60) + 1 - *(int16_t *)(v3 + 58);
      v12 = v5 == 0;
      goto LABEL_79;
    case 43:
      if ( v9 || !*(_BYTE *)(v42 + 2) )
        goto LABEL_61;
      v33 = a1[221];
      if ( v33 )
      {
        if ( (uint8_t)v33 <= 1u )
        {
          v5 = 12;
        }
        else if ( v33 == 2 )
        {
          v5 = 10;
        }
        else
        {
          v5 = 7;
        }
      }
      else
      {
        v5 = 13;
      }
      if ( *(int16_t *)(v3 + 176) < 0 )
        v5 -= *(int16_t *)(v3 + 176);
      v22 = 3 * v44;
      goto LABEL_173;
    case 44:
      if ( v9 )
        goto LABEL_61;
      v34 = 1;
      switch ( *(_BYTE *)(v38 + 8) )
      {
        case 2:
          v5 = 2;
          break;
        case 3:
        case 7:
          goto LABEL_198;
        case 4:
          if ( *(_BYTE *)(v3 + 2219) )
LABEL_198:
            v5 = 1;
          break;
        case 5:
          if ( !*(_BYTE *)(v3 + 2219) )
            v5 = 4;
          break;
        case 6:
          if ( !*(_BYTE *)(v3 + 2219) )
            v5 = 6;
          break;
        default:
          v34 = 0;
          break;
      }
      if ( v34 )
      {
        v15 = 3 * v44;
LABEL_59:
        v5 += v15;
      }
      goto LABEL_60;
    case 45:
      if ( v9 && !*(_BYTE *)(v36 + dword_1AA1EC + 5) )
        goto LABEL_61;
      if ( (((int)stars_19306C[v39].hasWarpFieldInterdictor >> v41) & 1) == 0 )
      {
        v20 = 3 * v7[1] + 2 * *v7 + 5 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5);
        v21 = 4 * v7[2];
LABEL_85:
        v5 = v20 + v21 + v7[3];
        if ( v5 )
          v5 += v43;
      }
LABEL_87:
      v22 = v45 / 2;
      goto LABEL_173;
    case 46:
      if ( v9 || !*(_BYTE *)(v42 + 2) || !a1[221] )
        goto LABEL_61;
      if ( *(int16_t *)(v3 + 176) >= 0 )
LABEL_169:
        v5 = 5;
      else
        v5 = 10;
LABEL_171:
      v32 = v44;
LABEL_172:
      v22 = 2 * v32;
LABEL_173:
      v5 += v22;
      goto LABEL_61;
    case 47:
      if ( !v9 )
        goto LABEL_77;
      v16 = *(_BYTE *)(v36 + dword_1AA1EC + 5) == 0;
LABEL_76:
      if ( !v16 )
      {
LABEL_77:
        v17 = 10 * *(uint8_t *)(dword_1AA1EC + 7 * v46 + 5);
LABEL_78:
        v18 = 16 * v7[2] + 8 * v7[1] + 4 * *v7 + v17;
        v19 = 4 * v7[3];
        v12 = v19 + v18 == 0;
        v5 = v19 + v18;
LABEL_79:
        if ( !v12 )
          v5 += v43;
LABEL_60:
        v5 += v45;
      }
      goto LABEL_61;
    default:
      goto LABEL_61;
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA1EC: using guessed type int dword_1AA1EC;
// 1AA1F8: using guessed type int dword_1AA1F8;


//----- (000D0B08) --------------------------------------------------------
void sub_D0B08(char *a1)
{
  int16_t v2; // si
  int16_t v3; // bx
  char v4; // al
  int16_t *v5; // ebx
  int v6; // edi
  int16_t v7; // ax
  int16_t *v8; // eax
  int v9; // edi
  int v10; // edx
  int v11; // eax
  int16_t v12; // ax
  int16_t v13; // bx
  int16_t v14[51]; // [esp+0h] [ebp-70h] BYREF - wave 182: one table, [49] = var_E, [50] = var_C (was split into v14/v15/v16)
  char *v17; // [esp+68h] [ebp-8h]
  int16_t *v18; // [esp+6Ch] [ebp-4h]

  memset(v14, 0, 102);
  v17 = a1;
  v2 = 0;
  v3 = 1;
  v18 = v14;
  while ( 1 )
  {
    v4 = CanColonyBuild_E11BC(v17, v3);   /* wave 182: result in al */
    if ( v4 == 1 )
      v18[v3] = 1;
    if ( ++v3 >= 49 )
    {
      v5 = v14 + 49;   /* 0xD0B58 lea ebx, [ebp+var_E] */
      v6 = 98;
      while ( v5 > v14 )
      {
        --v5;
        v6 -= 2;
        if ( *v5 > 0 )
        {
          v7 = sub_D0036(a1, v6 >> 1);
          *v5 = v7;
          if ( v2 < v7 )
            v2 = v7;
        }
      }
      v14[50] = 1;   /* 0xD0B8A var_C */
      if ( v2 < 1 )
        v2 = 1;
      v8 = v14 + 51;   /* 0xD0B9B lea eax, [ebp+var_A] */
      while ( v8 > v14 )
      {
        v9 = (uint8_t)difficulty_199CB0;
        --v8;
        if ( players_197F98[*a1].objective == 100 )
          v9 = 4;
        if ( *v8 * (6 - v9) < v2 )
          *v8 = 0;
      }
      v10 = *(uint8_t *)(7 * ((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) + dword_1AA1EC + 1);
      v11 = (uint8_t)a1[10];
      if ( 3 * v11 <= v10 )
        v14[49] = ISqrt_134C92(3 * (v10 - v11));
      v12 = RandomWeightedIndex_FE92D((const uint16_t *)v14, 51);
      v13 = v12;
      if ( v12 >= 49 )
      {
        if ( v12 == 49 )
        {
          *(_WORD *)(a1 + 277) = -3;
        }
        else if ( v12 == 50 )
        {
          *(_WORD *)(a1 + 277) = -2;
        }
      }
      else
      {
        RemoveBuildItemFromQueue_B206F((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361, v12);
        *(_WORD *)(a1 + 277) = v13;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xCFADE je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1EC: using guessed type int dword_1AA1EC;


//----- (000D0C7F) --------------------------------------------------------
int sub_D0C7F(uint8_t *a1, uint8_t *a2)
{
  return (int16_t)(colonies_192B18[*a1].netIndustry
                 + ((int)colonies_192B18[*a1].population >> 3)
                 - colonies_192B18[*a1].industryConsumption)
       - (int16_t)(((int)colonies_192B18[*a2].population >> 3)
                 + colonies_192B18[*a2].netIndustry
                 - colonies_192B18[*a2].industryConsumption);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D0CF2) --------------------------------------------------------
int sub_D0CF2(int a1, int a2, _DWORD *a3, int a4)
{
  uint8_t *v5; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v5 = (uint8_t *)(a2 + a1);
  colonies_192B18[*v5].buildQueue[0] = a4;
  return memmove(v5, a1 + a2 + 1, --*a3 - a2);
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D0D2F) --------------------------------------------------------
void sub_D0D2F(int16_t *a1)
{
  int v2 = 0; // edx
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // esi
  int v7 = 0; // ebx
  int16_t *v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // ecx
  int v15; // edx
  int v16; // eax
  _WORD v17[250]; // [esp+0h] [ebp-214h] BYREF
  int v18; // [esp+1F4h] [ebp-20h]
  int v19; // [esp+1F8h] [ebp-1Ch]
  int v20; // [esp+1FCh] [ebp-18h]
  int v21; // [esp+200h] [ebp-14h]
  int v22; // [esp+204h] [ebp-10h]
  int v23; // [esp+208h] [ebp-Ch]
  int v24; // [esp+20Ch] [ebp-8h]
  char v25; // [esp+210h] [ebp-4h]

  HIWORD(v2) = HIWORD(players_197F98);
  v3 = (uint8_t*)players_197F98 + 3753 * (int16_t)a1;
  LOWORD(v2) = *(_WORD *)(v3 + 180);
  v4 = 3 * *(_DWORD *)(v3 + 50);
  v24 = v2;
  v5 = (v4 - (__CFSHL__(v4 >> 31, 2) + 4 * (v4 >> 31))) >> 2;
  v6 = v5;
  if ( v5 <= 1500 )
  {
    if ( v5 < 50 )
      v6 = 50;
  }
  else
  {
    v6 = 1500;
  }
  while ( 1 )
  {
    v25 = 0;
    v23 = 0;
    HIWORD(v7) = 0;
    v22 = 0;
    memset(v17, 0, sizeof(v17));
    LOWORD(v7) = numColonies_199996;
    while ( (int16_t)v7 > 0 )
    {
      v8 = (int16_t *)((uint8_t*)colonies_192B18 + 361 * (int16_t)--v7);
      if ( *(char *)v8 == (_WORD)a1
        && !v8[150]
        && (((int)stars_19306C[planets_1930D4[v8[1]].star].blockaded >> (char)a1)
          & 1) == 0
        && *(uint16_t *)((char *)v8 + 277) < 0xFFFDu )
      {
        v9 = GetColonyBuyCost_E1085((int)((uint8_t*)colonies_192B18 + 361 * (int16_t)v7));   /* wave 182: 0xD0E2F */
        v21 = v9;
        v19 = v9;
        if ( v9 > 0 )
        {
          v10 = (uint8_t*)players_197F98 + 3753 * (int16_t)a1;
          v20 = (int16_t)v24;
          if ( (int16_t)v24 + v21 < *(_DWORD *)(v10 + 50)
            && (*(_BYTE *)(dword_1AA1EC + 7 * (int16_t)v7 + 5) || v6 <= *(_DWORD *)(v10 + 50) - v21 - v20) )
          {
            v11 = (int16_t)CanCompleteBuildItem_E0FA4((uint8_t*)colonies_192B18 + 361 * (int16_t)v7);
            if ( (unsigned int)(int16_t)v11 > 0x32 )
              v11 = 50;
            v12 = 1000 * v11 * v11 / (v19 * v19);
            if ( (unsigned int)(v12 + 1) >= 0xFFFF )
              v17[(int16_t)v7] = -1;
            else
              v17[(int16_t)v7] = v12 + 1;
            v13 = 2 * (int16_t)v7;
            if ( *(_BYTE *)(dword_1AA1EC + 7 * (int16_t)v7 + 5) )
            {
              v25 = 1;
              if ( (uint16_t)v23 < v17[(int16_t)v7] )
              {
                LOWORD(v13) = v17[(int16_t)v7];
                v23 = v13;
              }
            }
            else if ( (uint16_t)v22 < v17[(int16_t)v7] )
            {
              LOWORD(v13) = v17[(int16_t)v7];
              v22 = v13;
            }
          }
        }
      }
    }
    if ( (_WORD)v22 || (_WORD)v23 )
    {
      LOWORD(v7) = numColonies_199996;
      v14 = dword_1AA1EC;
      while ( (int16_t)v7 > 0 )
      {
        if ( v17[(int16_t)--v7] )
        {
          if ( v25 )
          {
            if ( !*(_BYTE *)(v14 + 7 * (int16_t)v7 + 5)
              || 4 * (uint16_t)v17[(int16_t)v7] < 3 * (uint16_t)v23 )
            {
              v17[(int16_t)v7] = 0;
            }
          }
          else
          {
            v18 = 4 * (uint16_t)v17[(int16_t)v7];
            if ( 3 * (uint16_t)v22 > v18 )
              v17[(int16_t)v7] = 0;
          }
        }
      }
    }
    v15 = RandomWeightedIndex_FE92D((const uint16_t *)v17, numColonies_199996);
    v16 = (int16_t)v15;
    if ( (int16_t)v15 != -1 )
      v16 = BuyColonyProduction_E109D(v15);
    ServiceAudioTick_FE8BE(v16, v15, v7, a1);
    if ( (int16_t)v15 == -1 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xCFADE je epilog funkce */
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 1AA1EC: using guessed type int dword_1AA1EC;


