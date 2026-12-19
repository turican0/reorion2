#include <stdarg.h>
#include "orion_common.h"

/* distances, colony races, scrapping (0xEBA3A - 0xEEC02) */

//----- (000EBA3A) --------------------------------------------------------
_BOOL1 sub_EBA3A( int a1, int a2)
{
  _BOOL1 v3; // cl
  int16_t i; // si

  v3 = 0;
  for ( i = 0; !v3 && i < (uint8_t)byte_199F0D; ++i )
    v3 = sub_EB9C8(a1, a2, i);
  return v3;
}
// 199F0D: using guessed type char byte_199F0D;


//----- (000EBA7C) --------------------------------------------------------
_BOOL1 sub_EBA7C(int a1)
{
  return sub_EBA3A(stars_19306C[a1].x, stars_19306C[a1].y);
}
// 19306C: using guessed type int stars_19306C;


//----- (000EBA96) --------------------------------------------------------
int sub_EBA96()
{
  int v0; // edx
  int v1; // ebx
  _BOOL1 v2; // cl
  int result; // eax

  v0 = numStars_19999A;
  v1 = 113 * numStars_19999A;
  while ( v0 > 0 )
  {
    --v0;
    v1 -= 113;
    v2 = sub_EBA7C(v0);
    result = ((uint8_t*)stars_19306C);
    *(_BYTE *)(v1 + ((uint8_t*)stars_19306C) + 111) = v2;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000EBAC3) --------------------------------------------------------
_BOOL1 sub_EBAC3( int a1, int a2, int a3, int a4)
{
  char v5; // bh
  int v6; // edx
  int v7; // esi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v5 = 0;
  if ( (*(_BYTE *)(a4 + 57) & (uint8_t)~(1 << a3)) != 0 )
  {
    v6 = a1 - *(int16_t *)(a4 + 15);
    v7 = a2 - *(int16_t *)(a4 + 17);
    return v6 * v6 + v7 * v7 <= 8100;
  }
  return v5;
}


//----- (000EBB0C) --------------------------------------------------------
_BOOL1 sub_EBB0C( int a1, int a2, int a3,
        int a4, int a5,
        int16_t *a6,
        int16_t *a7,
        _BYTE *a8,
        _BYTE *a9)
{
  int v9; // eax
  _BOOL1 result; // al
  int16_t v11; // ax
  int v12; // eax
  int v13; // [esp+0h] [ebp-38h]
  int v14; // [esp+8h] [ebp-30h]
  int v15; // [esp+Ch] [ebp-2Ch]
  int v16; // [esp+14h] [ebp-24h]
  int v17; // [esp+18h] [ebp-20h]
  int16_t v18; // [esp+1Ch] [ebp-1Ch]
  int16_t v19; // [esp+24h] [ebp-14h]
  char v21; // [esp+30h] [ebp-8h]
  char v22; // [esp+34h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v9 = ((uint8_t*)stars_19306C) + 113 * a4;
  v15 = *(int16_t *)(v9 + 17);
  v14 = *(int16_t *)(v9 + 15);
  v17 = v14 - a2;
  v16 = v15 - a3;
  v22 = 0;
  v21 = 0;
  v13 = ISqrt_134C92(v16 * v16 + v17 * v17);
  v19 = a5;
  if ( !a5 )
    v19 = 1;
  result = (char)a9;
  v18 = 1;
  *a9 = 0;
  while ( !a8 || !v21 )
  {
    result = (char)a9;
    if ( *a9 )
      break;
    if ( v22 )
      break;
    result = v18;
    if ( v18 > v19 )
      break;
    if ( v18 * 900 * v18 >= (v15 - a3) * (v15 - a3) + v17 * v17 )
    {
      *a6 = v14;
      v11 = v15;
      v22 = 1;
LABEL_12:
      *a7 = v11;
      goto LABEL_13;
    }
    v12 = 30 * v18;
    if ( v17 >= 0 )
      *a6 = a2 + (v13 + v17 * v12 - 1) / v13;
    else
      *a6 = a2 - (v13 + (a2 - v14) * v12 - 1) / v13;
    if ( v16 >= 0 )
    {
      v11 = a3 + (v13 + v16 * 30 * v18 - 1) / v13;
      goto LABEL_12;
    }
    *a7 = a3 - (v13 + 30 * v18 * (a3 - v15) - 1) / v13;
LABEL_13:
    if ( a8 && (result = sub_EBA3A(*a6, *a7)) )
    {
      v21 = 1;
    }
    else
    {
      result = sub_EBAC3(*a6, *a7, a1, 113 * a4 + ((uint8_t*)stars_19306C));
      if ( result )
      {
        result = (char)a9;
        *a9 = 1;
      }
    }
    ++v18;
  }
  if ( v21 )
  {
    result = (char)a8;
    *a8 = 1;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;


//----- (000EBCB2) --------------------------------------------------------
_BOOL1 sub_EBCB2( int a1, int a2, int a3)
{
  int16_t v3; // si
  int16_t v5; // dx
  int16_t v6; // bx
  int16_t *v7; // eax
  int16_t *v8; // eax
  int v9; // edi
  int16_t *v10; // eax
  int16_t v11; // di
  int v13; // [esp+0h] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = a1;
  v5 = a1;
  v6 = a2;
  while ( 1 )
  {
    v13 = 2 * v5;
    if ( *(int16_t *)(v13 + dword_1AA3EC) < 0 )
      break;
    v5 = *(_WORD *)(v13 + dword_1AA3EC);
  }
  while ( 1 )
  {
    v7 = (int16_t *)(dword_1AA3EC + 2 * v6);
    if ( *v7 < 0 )
      break;
    v6 = *v7;
  }
  while ( 1 )
  {
    v8 = (int16_t *)(dword_1AA3EC + 2 * v3);
    if ( *v8 < 0 )
      break;
    v9 = v3;
    v3 = *v8;
    *(_WORD *)(dword_1AA3EC + 2 * v9) = v5;
  }
  while ( 1 )
  {
    v10 = (int16_t *)(dword_1AA3EC + 2 * a2);
    if ( *v10 < 0 )
      break;
    v11 = a2;
    a2 = *v10;
    *(_WORD *)(dword_1AA3EC + 2 * v11) = v6;
  }
  if ( a3 && v5 != v6 )
  {
    if ( Random_1247A0(2u) == 1 )
      *(_WORD *)(dword_1AA3EC + 2 * v5) = v6;
    else
      *(_WORD *)(dword_1AA3EC + 2 * v6) = v5;
  }
  return v5 == v6;
}
// 1AA3EC: using guessed type int dword_1AA3EC;


//----- (000EBD80) --------------------------------------------------------
char sub_EBD80()
{
  int16_t v0; // si
  int v1; // ebx
  int16_t i; // si
  int v3; // ecx
  int16_t v4; // di
  int v5; // eax
  int v6; // edx
  int16_t j; // cx
  char v8[0x90]; // [esp+0h] [ebp-16h] BYREF
  int v9; // [esp+90h] [ebp+7Ah]
  int v10; // [esp+94h] [ebp+7Eh]

  v0 = 0;
  dword_1AA3EC = (int)(intptr_t)v8;   /* wave 183: var_98..var_8 buffer, was 1 byte */
  while ( v0 < numStars_19999A )
  {
    v1 = 2 * v0++;
    *(_WORD *)(v1 + dword_1AA3EC) = -1;
  }
  for ( i = 0; i < numStars_19999A; ++i )
  {
    v3 = 113 * i + ((uint8_t*)stars_19306C);
    if ( *(_BYTE *)(v3 + 22) != 6 )
    {
      v4 = i + 1;
      v9 = v3 + 31;
      while ( v4 < numStars_19999A )
      {
        if ( stars_19306C[v4].spectralClass != 6 && !(uint16_t)GetBit_1276F0(v9, v4) )
        {
          v10 = i;
          v5 = CalcStarDistance_EBEB7(i, v4);   /* wave 182: result was dropped */
          if ( v5 <= 8 )
            sub_EBCB2(v10, v4, 1);
        }
        ++v4;
      }
    }
  }
  v6 = 0;
  for ( j = 0; j < numStars_19999A; ++j )
  {
    if ( stars_19306C[j].spectralClass != 6 && *(int16_t *)(dword_1AA3EC + 2 * j) == -1 )
      ++v6;
  }
  dword_1AA3EC = 0;
  return (int16_t)v6 == 1;   /* wave 184: EBE6D cmp dx, 1; setz al */
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA3EC: using guessed type int dword_1AA3EC;


//----- (000EBE79) --------------------------------------------------------
int CalcDistanceParsecs_EBE79( int a1, int a2, int a3, int a4)
{
  unsigned int v4; // ebx
  int i; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  v4 = (a1 - a3) * (a1 - a3) + (a2 - a4) * (a2 - a4);
  for ( i = ISqrt_134C92(v4 / 0x384); 900 * i * i < v4; ++i )
    ;
  return i;   /* wave 182: 0xEBEAE eax = distance in parsecs */
}// EBEAE: control flows out of bounds to EBD7F


//----- (000EBEB7) --------------------------------------------------------
int CalcStarDistance_EBEB7( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return CalcDistanceParsecs_EBE79(   /* wave 182: tail call, result in eax */
    stars_19306C[a1].x,
    stars_19306C[a1].y,
    stars_19306C[a2].x,
    stars_19306C[a2].y);
}
// 19306C: using guessed type int stars_19306C;


//----- (000EBEEB) --------------------------------------------------------
int sub_EBEEB(int a1, int a2, int *a3, int *a4, int *a5)
{
  int v6; // ebx
  int v7; // eax
  int v8; // eax
  int result; // eax
  int v10; // [esp+4h] [ebp-8h]
  int v11; // [esp+8h] [ebp-4h]

  v10 = 5311 * (stardate_192FD8 + 7 * a1) / (a1 + 100 * a2 + 150) % 360;
  v11 = CosScale_138776(v10, word_EB4C5[2 * a2]) + 5;
  v6 = SinScale_138615(v10, word_EB4C7[2 * a2]) - 5;
  if ( v11 < 0 )
    v7 = (5 - v11) / -10;
  else
    v7 = (v11 + 5) / 10;
  *a3 = v7;
  if ( v6 < 0 )
    v8 = (5 - v6) / -10;
  else
    v8 = (v6 + 5) / 10;
  *a4 = v8;
  *a4 = -*a4;
  result = (32 * v10 + 192) / 360;
  *a5 = result;
  if ( result == 32 )
    *a5 = 0;
  return result;
}
// EB4C5: using guessed type int16_t word_EB4C5[];
// EB4C7: using guessed type int16_t word_EB4C7[];
// 192FD8: using guessed type int stardate_192FD8;


//----- (000EBFCB) --------------------------------------------------------
/* wave 184: returns var_C (EC0D6) - the nearest of the 7 points: esi - 1 when 0 < esi < 6,
   else -1; the callers (sub_899AB) use it as the orbit under the cursor */
int sub_EBFCB(int a1, int a2)
{
  int v2; // edi
  int v3; // ebx
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  unsigned int v8; // eax
  int v9; // [esp+0h] [ebp-1Ch]
  int v10; // [esp+4h] [ebp-18h]
  int v11; // [esp+8h] [ebp-14h]
  int16_t v12; // [esp+Ch] [ebp-10h]
  unsigned int v13; // [esp+14h] [ebp-8h]
  int v14; // esi
  int v15; // [ebp-Ch]

  v9 = a1;   /* wave 181: v9 saved by the prologue (push eax) */
  v15 = -1;
  if ( a1 || a2 )
  {
    v14 = -1;
    v13 = -1;
    v2 = 7;
    v3 = 14;
    do
    {
      v10 = csegTable_EB4C1[v3 - 2];   /* wave 181: 0xEB4BD + 2 * v3, data in the code segment */
      v12 = GetAngleDegrees_1384B9(csegTable_EB4C1[v3 - 1] * v9, -a2 * v10);   /* wave 181: 0xEB4BF + 2 * v3 */
      v3 -= 2;
      v4 = CosScale_138776(v12, v10) + 5;
      --v2;
      if ( v4 < 0 )
        v5 = (5 - v4) / -10;
      else
        v5 = (v4 + 5) / 10;
      v11 = v5;
      v6 = SinScale_138615(v12, word_EB4C3[v3]) - 5;
      if ( v6 < 0 )
        v7 = (5 - v6) / -10;
      else
        v7 = (v6 + 5) / 10;
      v8 = (v11 - v9) * (v11 - v9) + (v7 + a2) * (v7 + a2);
      if ( v8 < v13 )
      {
        v13 = v8;
        v14 = v2;   /* EC0BF mov esi, edi */
      }
    }
    while ( v2 > 0 );
    if ( v14 > 0 && v14 < 6 )
      v15 = v14 - 1;   /* EC0D2 dec esi */
  }
  return v15;
}
// EB4C3: using guessed type int16_t word_EB4C3[];


//----- (000EC0DE) --------------------------------------------------------
int sub_EC0DE(int a1, int a2, int a3, int a4, int a5)
{
  int v6; // ecx
  int i; // ebx
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v12; // [esp+8h] [ebp-8h]

  v6 = 0;
  if ( a2 > a5 )
  {
    v12 = a2 + 1 - a1;
    for ( i = 0; i < 100; ++i )
    {
      if ( i + 1 >= 96 || (v8 = a4 + i + 1, v8 > 100) )
        v8 = 100;
      if ( v8 >= a3 )
      {
        if ( v8 == 100 )
        {
          v9 = a2;
        }
        else if ( a1 >= a2 )
        {
          v9 = a1;
        }
        else
        {
          v9 = a1 + v12 * (v8 - a3) / (100 - a3);
        }
        v10 = v9 - a5;
        if ( v10 > 0 )
          v6 += v10;
      }
    }
  }
  return v6;   /* wave 184: EC155 mov eax, ecx */
}


//----- (000EC15C) --------------------------------------------------------
char sub_EC15C(int a1, _BYTE *a2, int a3)
{
  _BYTE *v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  char result; // al

  memset(a2, 0, 19);
  if ( a1 >= 8 )
  {
    *a2 = 10;
    a2[1] = 10;
    a2[2] = 1;
    a2[3] = 10;
    a2[4] = 1;
    a2[5] = byte_17F698;
    a2[6] = byte_17F69B;
    a2[9] = -118;
    a2[10] = 30;
    a2[7] = 124;
    a2[8] = 20;
    result = 2 * difficulty_199CB0 - 4;
  }
  else
  {
    v5 = (_BYTE *)((uint8_t*)players_197F98 + 3753 * a1);
    if ( v5[288] == 3 )
      *a2 = 10;
    if ( v5[303] == 3 )
    {
      a2[1] = 10;
      a2[2] = 1;
    }
    if ( v5[423] == 3 )
    {
      a2[3] = 10;
      a2[4] = 1;
    }
    v6 = sub_DC323((int)v5);
    v6 *= 15;
    a2[5] = *((_BYTE *)&word_17F63E + v6);
    a2[6] = byte_17F641[v6];
    v7 = sub_DC416((int)v5);
    v7 *= 3;
    a2[9] = *((_BYTE *)&word_14A88 + v7);
    a2[10] = byte_14A8A[v7];
    v8 = sub_DC449((int)v5);
    v8 *= 3;
    a2[7] = *((_BYTE *)&word_14A9A + v8);
    a2[8] = byte_14A9C[v8];
    a2[11] = v5[2215];
    if ( v5[2218] )
    {
      a2[12] = 1;
    }
    else if ( v5[2217] )
    {
      a2[13] = -10;
    }
    if ( v5[2220] && a3 )
      a2[14] = 10;
    if ( v5[40] == 100 )
      result = 0;
    else
      result = difficulty_199CB0 - 2;
  }
  a2[15] = result;
  return result;
}
// 14A88: using guessed type int16_t word_14A88;
// 14A9A: using guessed type int16_t word_14A9A;
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17F63E: using guessed type int16_t word_17F63E;
// 17F698: using guessed type char byte_17F698;
// 17F69B: using guessed type char byte_17F69B;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000EC2AF) --------------------------------------------------------
char sub_EC2AF(char *a1, int a2)
{
  int v3; // eax
  int v4; // ecx

  v3 = GetColonyLeader_DD9F2(a1);
  if ( v3 == -1 )
    return v3;
  v4 = 59 * v3 + leaders_1930DC;
  if ( (*(_BYTE *)(v4 + 38) & 8) != 0 )
  {
    v3 = 3 * (Hook150_1E490B(v3) + 1);   /* 1.50 0EC2CF */
  }
  else
  {
    if ( (*(_BYTE *)(v4 + 38) & 4) == 0 )
      goto LABEL_7;
    v3 = 2 * (Hook150_1E48F4(v3) + 1);   /* 1.50 0EC2E0 */
  }
  *(_WORD *)(a2 + 16) = v3;
LABEL_7:
  if ( *(int16_t *)(a2 + 16) > 0 )
  {
    LOBYTE(v3) = g_orion150 ? (char)GetColonyLeader_DD9F2(a1) : a1[4];   /* 1.50 EC2B2, EC2F3: ebx = leader index */
    *(_BYTE *)(a2 + 18) = v3;
  }
  return v3;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (000EC2FD) --------------------------------------------------------
char sub_EC2FD(int a1, int a2, int a3)
{
  int v4; // ecx
  int v5; // esi
  int v6; // eax
  int v8; // [esp+0h] [ebp-Ch]
  int16_t v9; // [esp+8h] [ebp-4h]

  v8 = a1;
  while ( a2 > 0 )
  {
    a1 = 129 * *(int16_t *)(v8 + 2 * --a2);
    v4 = a1 + ((uint8_t*)ships_197F9C);
    if ( *(int16_t *)(a1 + ((uint8_t*)ships_197F9C) + 116) >= 0 )
    {
      v5 = *(int16_t *)(v4 + 116);
      a1 = 59 * v5 + leaders_1930DC;
      if ( !*(_BYTE *)(a1 + 55) )
      {
        v9 = 0;
        if ( (*(_BYTE *)(a1 + 38) & 8) != 0 )
        {
          v6 = g_orion150 && *Hook150_Eseg(0x23F08A) == 1   /* 1.50 0EC359: sub_1E4926 */
             ? ((int16_t)GetLeaderLevelForPlayer_94951(v5) + 1) * 3
             : (15 * (int16_t)GetLeaderLevelForPlayer_94951(v5) + 16) / 2;
LABEL_8:
          v9 = v6;
          goto LABEL_9;
        }
        if ( (*(_BYTE *)(a1 + 38) & 4) != 0 )
        {
          v6 = 5 * (GetLeaderLevelForPlayer_94951(v5) + 1);
          goto LABEL_8;
        }
LABEL_9:
        LOWORD(a1) = *(_WORD *)(a3 + 16);
        if ( (int16_t)a1 < v9 )
        {
          *(_WORD *)(a3 + 16) = v9;
          LOBYTE(a1) = *(_BYTE *)(v4 + 116);
          *(_BYTE *)(a3 + 18) = a1;
        }
      }
    }
  }
  return a1;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (000EC3CE) --------------------------------------------------------
int sub_EC3CE(int a1, uint8_t *a2, uint8_t *a3)
{
  int16_t v5; // bx
  int v6; // eax
  int v7; // eax
  int v8; // ebx
  uint8_t v9; // al
  int result; // eax
  int16_t v11; // [esp+0h] [ebp-Ch]
  int16_t v12; // [esp+4h] [ebp-8h]
  int16_t v13; // [esp+8h] [ebp-4h]

  v11 = a2[10] + a2[8] + *a2 + a2[6];
  v12 = 4;
  v13 = a2[14] + (char)a2[13] + (char)a2[11] + (char)a2[15] + *((_WORD *)a2 + 8);
  do
  {
    if ( --v12 == 3 )
    {
      if ( !a3 )
      {
        *(_WORD *)(a1 + 8) = 0;
        goto LABEL_8;
      }
      v5 = a3[10] + a3[8] + *a3 + a3[6];
      v6 = 3;
    }
    else
    {
      v6 = v12;
      v5 = v11;
    }
    *(_WORD *)(a1 + 2 * v6 + 2) = v5;
LABEL_8:
    v7 = a1 + 2 * v12;
    *(_WORD *)(v7 + 2) += v13;
    v8 = a1 + v12;
    *(_BYTE *)(v8 + 18) = a2[12] + 1;
    switch ( v12 )
    {
      case 0:
        *(_WORD *)(v7 + 2) += 10;
        ++*(_BYTE *)(v8 + 18);
        *(_WORD *)(v7 + 2) += a2[1];
        v9 = a2[2];
        goto LABEL_10;
      case 1:
        *(_WORD *)(v7 + 2) += a2[3];
        v9 = a2[4];
LABEL_10:
        *(_BYTE *)(v8 + 18) += v9;
        break;
      case 2:
        *(_WORD *)(v7 + 2) -= 10;
        break;
      case 3:
        *(_WORD *)(v7 + 2) -= 20;
        break;
      default:
        break;
    }
  }
  while ( v12 > 0 );
  *(_BYTE *)(a1 + 22) = 0;
  *(_BYTE *)(a1 + 24) = -1;
  *(_BYTE *)(a1 + 25) = -1;
  while ( 1 )
  {
    result = *(uint8_t *)(a1 + 22);
    if ( *(_WORD *)(a1 + 2 * result + 10) || *(_BYTE *)(a1 + 22) >= 4u )
      break;
    ++*(_BYTE *)(a1 + 22);
  }
  *(_BYTE *)(a1 + 23) = 0;
  return result;
}


//----- (000EC4FE) --------------------------------------------------------
char sub_EC4FE(uint8_t *a1, uint8_t *a2)
{
  uint8_t *v3; // ecx
  int16_t v4; // si
  uint8_t *v5; // ecx
  int v6 = 0; // eax
  uint8_t v7; // al
  uint8_t v8; // al
  int16_t v10; // [esp+0h] [ebp-4h]

  v3 = &a1[2 * a1[22]];
  v4 = Random_1247A0(0x64u) + *((_WORD *)v3 + 1);
  v5 = &a2[2 * a2[22]];
  LOWORD(v6) = Random_1247A0(0x64u);
  LOWORD(v5) = *((_WORD *)v5 + 1);
  a1[24] = -1;
  a1[25] = -1;
  v10 = v6 + (_WORD)v5;
  if ( v4 <= (int16_t)(v6 + (_WORD)v5) )
  {
    if ( ++a1[23] == a1[a1[22] + 18] )
    {
      v7 = a1[22];
      a1[25] = v7;
      --*(_WORD *)&a1[2 * v7 + 10];
      v6 = a1[22];
      a1[23] = 0;
      if ( !*(_WORD *)&a1[2 * v6 + 10] )
      {
        while ( 1 )
        {
          v6 = a1[22];
          if ( *(_WORD *)&a1[2 * v6 + 10] || a1[22] >= 4u )
            break;
          ++a1[22];
        }
        a1[23] = 0;
      }
    }
    else
    {
      LOBYTE(v6) = a1[22];
      a1[24] = v6;
    }
  }
  a2[24] = -1;
  a2[25] = -1;
  if ( v4 >= v10 )
  {
    if ( ++a2[23] == a2[a2[22] + 18] )
    {
      v8 = a2[22];
      a2[25] = v8;
      --*(_WORD *)&a2[2 * v8 + 10];
      v6 = a2[22];
      a2[23] = 0;
      if ( !*(_WORD *)&a2[2 * v6 + 10] )
      {
        while ( 1 )
        {
          v6 = a2[22];
          if ( *(_WORD *)&a2[2 * v6 + 10] || a2[22] >= 4u )
            break;
          ++a2[22];
        }
        a2[23] = 0;
      }
    }
    else
    {
      LOBYTE(v6) = a2[22];
      a2[24] = v6;
    }
  }
  return v6;
}


//----- (000EC601) --------------------------------------------------------
void sub_EC601(uint8_t *a1, uint8_t *a2)
{
  while ( a1[22] < 4u && a2[22] < 4u )
    sub_EC4FE(a1, a2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xEC5FE je epilog funkce */
}


//----- (000EC61E) --------------------------------------------------------
int sub_EC61E(int a1)
{
  unsigned int v1; // ebx
  unsigned int v2; // eax
  int v3; // edx

  v1 = a1 + 12;
  v2 = a1 + 12 + 4 * *(uint8_t *)(a1 + 10);
  v3 = 0;
  while ( v1 < v2 )
  {
    v2 -= 4;
    if ( (*(_DWORD *)v2 & 0xFu) < 8 && (*(_BYTE *)(v2 + 1) & 4) == 0 )
      ++v3;
  }
  return v3 / 5;
}


//----- (000EC65A) --------------------------------------------------------
int sub_EC65A( int a1, int a2, char *a3, int16_t *a4, int a5)
{
  int16_t v5; // ax
  int16_t v6; // ax
  int v7; // eax

  memset(a4, 0, 55);
  *a4 = a1;
  a4[17] = *a3;
  v5 = (int)((uint8_t*)a3 - (uint8_t*)colonies_192B18) / 361;
  *((_DWORD *)a4 + 7) = 0;
  a4[13] = v5;
  a4[8] = a2;
  a4[16] = 0;
  memset(a5, 0, 55);
  *(_WORD *)a5 = *a3;
  *(_WORD *)(a5 + 34) = *a4;
  v6 = (int)((uint8_t*)a3 - (uint8_t*)colonies_192B18) / 361;
  *(_DWORD *)(a5 + 28) = 0;
  *(_WORD *)(a5 + 32) = 0;
  *(_WORD *)(a5 + 26) = v6;
  *(_WORD *)(a5 + 10) = *((_WORD *)a3 + 153);
  *(_WORD *)(a5 + 12) = *((_WORD *)a3 + 152);
  *(_WORD *)(a5 + 14) = sub_EC61E((int)a3);
  sub_EC15C(*a4, (_BYTE *)a4 + 36, 0);
  v7 = a4[17];
  a4[26] = 0;
  sub_EC15C(v7, (_BYTE *)(a5 + 36), 1);
  sub_EC2AF(a3, a5 + 36);
  sub_EC3CE((int)a4, (uint8_t *)a4 + 36, (uint8_t *)(a5 + 36));
  return sub_EC3CE(a5, (uint8_t *)(a5 + 36), (uint8_t *)a4 + 36);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000EC767) --------------------------------------------------------
int sub_EC767( int a1, int a2, int a3, int a4, int a5, int a6, int16_t *a7, int a8)
{
  memset(a7, 0, 55);
  a7[13] = -1;
  *((_DWORD *)a7 + 7) = 0;
  a7[16] = 0;
  *a7 = a1;
  a7[6] = a2;
  a7[17] = a4;
  memset(a8, 0, 55);
  *(_WORD *)(a8 + 26) = -1;
  *(_DWORD *)(a8 + 28) = 0;
  *(_WORD *)(a8 + 32) = 0;
  *(_WORD *)a8 = a4;
  *(_WORD *)(a8 + 34) = a1;
  *(_WORD *)(a8 + 12) = a5;
  sub_EC15C(*a7, (_BYTE *)a7 + 36, 0);
  a7[26] = a3;
  sub_EC15C(a7[17], (_BYTE *)(a8 + 36), 0);
  *(_WORD *)(a8 + 52) = a6;
  sub_EC3CE((int)a7, (uint8_t *)a7 + 36, (uint8_t *)(a8 + 36));
  return sub_EC3CE(a8, (uint8_t *)(a8 + 36), (uint8_t *)a7 + 36);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (000EC831) --------------------------------------------------------
void sub_EC831(int16_t *a1, int a2, char *a3, int16_t *a4, int a5)
{
  int16_t v5; // ax

  memset(a4, 0, 55);
  *a4 = ships_197F9C[*a1].owner;
  a4[17] = *a3;
  a4[13] = (int)((uint8_t*)a3 - (uint8_t*)colonies_192B18) / 361;
  *((_DWORD *)a4 + 7) = a1;
  v5 = a2;
  a4[16] = a2;
  while ( v5 > 0 )
  {
    if ( ships_197F9C[a1[--v5]].design.type == 2 )
      a4[6] += 4;
  }
  memset(a5, 0, 55);
  *(_WORD *)a5 = *a3;
  *(_WORD *)(a5 + 34) = *a4;
  *(_WORD *)(a5 + 26) = (int)((uint8_t*)a3 - (uint8_t*)colonies_192B18) / 361;
  *(_DWORD *)(a5 + 28) = a1;
  *(_WORD *)(a5 + 32) = a2;
  *(_WORD *)(a5 + 10) = *((_WORD *)a3 + 153);
  *(_WORD *)(a5 + 12) = *((_WORD *)a3 + 152);
  *(_WORD *)(a5 + 14) = sub_EC61E((int)a3);
  sub_EC15C(*a4, (_BYTE *)a4 + 36, 0);
  sub_EC2FD((int)a1, a2, (int)(a4 + 18));
  sub_EC15C(a4[17], (_BYTE *)(a5 + 36), 1);
  sub_EC2AF(a3, a5 + 36);
  sub_EC3CE((int)a4, (uint8_t *)a4 + 36, (uint8_t *)(a5 + 36));
  sub_EC3CE(a5, (uint8_t *)(a5 + 36), (uint8_t *)a4 + 36);   /* wave 184: EC977 jmp EC75A */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F9C: using guessed type int ships_197F9C;


//----- (000EC97C) --------------------------------------------------------
int UpdateColonyRaces_EC97C(char *a1)
{
  _BYTE *v2; // esi
  _DWORD *v3; // ebx
  int v4; // edx
  int i; // eax
  int v6; // edx
  _DWORD *v7; // ebx
  int v8; // edx
  int v9; // edx
  _DWORD *v10; // ebx
  int result; // eax
  _DWORD *v12; // ecx
  _BYTE v13[44]; // [esp+0h] [ebp-74h] BYREF
  _WORD v14[10]; // [esp+2Ch] [ebp-48h] BYREF
  _WORD v15[10]; // [esp+40h] [ebp-34h] BYREF
  _DWORD *v16; // [esp+54h] [ebp-20h]
  int v17; // [esp+58h] [ebp-1Ch]
  _DWORD *v18; // [esp+5Ch] [ebp-18h]
  _DWORD *v19; // [esp+60h] [ebp-14h]
  _DWORD *v20; // [esp+64h] [ebp-10h]
  _DWORD *v21; // [esp+68h] [ebp-Ch]
  int v22; // [esp+6Ch] [ebp-8h]
  char v23; // [esp+70h] [ebp-4h]

  v2 = a1 + 12;
  memset(v13, 0, 42);
  memset(v14, 0, sizeof(v14));
  memset(v15, -1, sizeof(v15));
  v3 = &v2[4 * (uint8_t)a1[10]];
  while ( v2 < (_BYTE *)v3 )
  {
    ++v14[*--v3 & 0xF];
    v4 = *v3 & 0xF;
    if ( (int16_t)v15[v4] == -1 )
    {
      v15[*v3 & 0xF] = sub_E0C1D(a1, v4);
      v13[(int16_t)v15[*v3 & 0xF]] = 1;
    }
  }
  sub_FEA82(v2, 4u, (uint8_t)a1[10]);
  for ( i = 1; i < 42; ++i )
  {
    if ( v13[i] )
    {
      v23 = 0;
      do
      {
        v20 = 0;
        v18 = 0;
        v21 = 0;
        v16 = 0;
        v6 = (uint8_t)a1[10];
        v19 = 0;
        v17 = 0;
        v7 = &v2[4 * v6];
        while ( v2 < (_BYTE *)v7 )
        {
          v22 = *--v7 & 0xF;
          if ( (int16_t)v15[v22] <= i )
          {
            ++v17;
            if ( v22 == 9 )
            {
              v20 = v7;
            }
            else if ( v22 == 8 )
            {
              v16 = v7;
            }
            else
            {
              v8 = *a1;
              if ( v8 == v22 )
              {
                v19 = v7;
              }
              else if ( v8 == *v7 << 25 >> 29 )
              {
                v21 = v7;
              }
              else
              {
                v18 = v7;
              }
            }
          }
        }
        if ( i < v17 )
        {
          --a1[10];
          if ( v20 )
          {
            v9 = (uint8_t)a1[10];
            v10 = v20;
          }
          else if ( v18 )
          {
            v9 = (uint8_t)a1[10];
            v10 = v18;
          }
          else if ( v21 )
          {
            v9 = (uint8_t)a1[10];
            v10 = v21;
          }
          else
          {
            v9 = (uint8_t)a1[10];
            if ( v16 )
              v10 = v16;
            else
              v10 = v19;
          }
          *v10 = *(_DWORD *)&v2[4 * v9];
        }
        else
        {
          v23 = 1;
        }
      }
      while ( !v23 );
    }
  }
  result = sub_DE03E((int)a1, *a1, 0);
  if ( !(_WORD)result )
  {
    result = 4 * (uint8_t)a1[10];
    v12 = &v2[result];
    while ( v2 < (_BYTE *)v12 )
    {
      if ( (*(_WORD *)--v12 & 0x180) == 0 )
      {
        result = *v12 & 0xF;
        if ( result != 8 )
        {
          *(_WORD *)v12 &= 0xFE7Fu;
          *(_BYTE *)v12 |= 0x80u;
        }
      }
    }
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (000ECB65) --------------------------------------------------------
int sub_ECB65(int a1, int a2)
{
  int v3; // ecx
  int v4; // eax
  int v5; // ebx
  int result; // eax
  int v7; // [esp+4h] [ebp-4h]

  v3 = -1;
  v4 = numColonies_199996;
  v7 = 0;
  v5 = 361 * numColonies_199996;
  while ( v4 > 0 )
  {
    --v4;
    v5 -= 361;
    if ( v4 != a2 && a1 == *(char *)(v5 + (uint8_t*)colonies_192B18) && *(uint8_t *)(v5 + (uint8_t*)colonies_192B18 + 10) >= v7 )
    {
      v7 = *(uint8_t *)(v5 + (uint8_t*)colonies_192B18 + 10);
      v3 = v4;
    }
  }
  result = 3753 * a1;
  if ( v3 == -1 )
    *(_WORD *)((uint8_t*)players_197F98 + result + 41) = -1;
  else
    *(_WORD *)((uint8_t*)players_197F98 + result + 41) = (uint16_t)colonies_192B18[v3].planet;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000ECBF7) --------------------------------------------------------
void sub_ECBF7_131(int a1, int a2)
{
  int v3; // edi
  char *v4; // ebx
  int v5; // eax
  int v6; // edi
  int v7; // eax
  int v8; // eax
  int v9; // edi
  int v10; // eax
  unsigned int v11; // eax
  int v12; // edi
  int v13; // edi
  int v14; // ecx
  int v15; // eax

  v3 = 361 * a1;
  v4 = (char *)(361 * a1 + (uint8_t*)colonies_192B18);
  sub_DCCCC(v4);
  v6 = 3753 * *(char *)(v3 + (uint8_t*)colonies_192B18) + (uint8_t*)players_197F98;
  v5 = v6 + 2 * a2;
  LOWORD(v6) = (uint8_t)v4[10];
  *(_WORD *)(v5 + 1791) += v6;
  if ( v4[319] )
    RemoveColonyBuilding_145EA(a1, 9u, v6);
  v7 = *v4;
  if ( players_197F98[v7].homePlayerId == *((_WORD *)v4 + 1) )
    sub_ECB65(v7, a1);
  *v4 = a2;
  sub_E53CD((int)v4);
  v8 = (uint8_t*)players_197F98 + 3753 * a2;
  if ( *(int16_t *)(v8 + 41) == -1 )
    *(_WORD *)(v8 + 41) = *((_WORD *)v4 + 1);
  v9 = 3753 * a2;
  v10 = (uint8_t*)players_197F98;
  v4[297] = 0;
  if ( *(char *)(3753 * a2 + v10 + 2207) / 2 == 3 )
  {
    if ( v4[330] )
    {
      RemoveColonyBuilding_145EA(a1, 0x14u, v9);
      *(_DWORD *)((uint8_t*)players_197F98 + v9 + 50) += dword_17ECC1 / 2;
    }
    if ( v4[341] )
    {
      RemoveColonyBuilding_145EA(a1, 0x1Fu, 3753 * a2);
      players_197F98[a2].bc += dword_17ED92 / 2;
    }
  }
  v11 = (unsigned int)&v4[4 * (uint8_t)v4[10] + 12];
  while ( 1 )
  {
    if ( v11 <= (unsigned int)(v4 + 12) )
    {
      UpdateColonyClimate_E1CED(v4);
      UpdateColonyRaces_EC97C(v4);
      ClearBuildQueue_B20A1(a1);
      v14 = 17 * *((int16_t *)v4 + 1);
      *(_WORD *)(v4 + 293) = 0;
      *(_WORD *)(v4 + 291) = -40;
      v4[302] = 0;
      if ( g_orion150 )   /* 1.50 0ECDCA: sub_1E1A74 - dword +12Ch = 0 */
        *(_WORD *)(v4 + 300) = 0;
      v4[303] = 4;
      v15 = (uint8_t*)planets_1930D4;
      v4[321] = 0;
      UpdateStarSummary_E5296((_BYTE *)(((uint8_t*)stars_19306C) + 113 * *(uint8_t *)(v14 + v15 + 2)));
      v4[220] = 0;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xECBF1 je epilog funkce */
    }
    v11 -= 4;
    v12 = *(_DWORD *)v11 & 0xF;
    if ( v12 == a2 )
      break;
    if ( v12 == 8 || v12 == 9 )
    {
      v13 = 16 * (a2 & 7);
      *(_BYTE *)v11 &= 0x8Fu;
LABEL_15:
      *(_DWORD *)v11 |= v13;
    }
    else if ( *(_DWORD *)v11 << 25 >> 29 == a2 )
    {
      *(_BYTE *)(v11 + 1) &= ~4u;
    }
    else
    {
      if ( (uint8_t)players_197F98[a2].traits[25] )
        break;
      *(_BYTE *)(v11 + 1) |= 4u;
    }
  }
  v13 = 16 * (a2 & 7);
  *(_WORD *)v11 &= 0xFB8Fu;
  goto LABEL_15;
}
// 17ECC1: using guessed type int dword_17ECC1;
// 17ED92: using guessed type int dword_17ED92;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000ECE05) --------------------------------------------------------
void sub_ECE05(
        int a1,
        int a2,
        int a3, int a4,
        int a5,
        int a6,
        int a7,
        int a8, int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14)
{
  int v14; // esi
  int v15; // ebx
  int16_t *v16; // ecx
  int16_t v17; // ax
  int v18; // [esp+0h] [ebp-4h]
  int16_t v19; // [esp+2Ch] [ebp+28h]

  a14 = (int16_t)a14;   /* wave 185: the stack word arg_20 is read as a word */
  v14 = a9;
  v19 = a4 - 1;
  v15 = 361 * SHIWORD(a7) + (uint8_t*)colonies_192B18;
  v16 = (int16_t *)(a8 + 2 * a9);
  v17 = sub_ED59D((char *)v15);
  *(_WORD *)(v15 + 304) = 1;
  v18 = v17;
  while ( v14 > 0 )
  {
    --v16;
    --v14;
    if ( ships_197F9C[*v16].design.type == 2 )
    {
      if ( v19 < 4 )
        DestroyShip_A163A(129 * *v16 / 129, 129);
      else
        v19 -= 4;
    }
  }
  *(_WORD *)(v15 + 304) += v19;
  if ( *(int16_t *)(v15 + 304) >= v18 )
    *(_WORD *)(v15 + 304) = v18;
  UpdateStarSummary_E5296((_BYTE *)(((uint8_t*)stars_19306C) + 113 * planets_1930D4[*(int16_t *)(v15 + 2)].star));
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (000ECECA) --------------------------------------------------------
void sub_ECECA(
        int a1,
        int a2,
        int a3,
        int a4, int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14)
{
  int v14; // edx
  int v15; // ebx

  v14 = 361 * SHIWORD(a7) + (uint8_t*)colonies_192B18;
  v15 = (int16_t)sub_ED59D((char *)v14);
  if ( a5 >= 4 )
    *(_WORD *)(v14 + 304) = 4;
  else
    *(_WORD *)(v14 + 304) = a5;
  if ( v15 <= *(int16_t *)(v14 + 304) )
    *(_WORD *)(v14 + 304) = v15;
  UpdateStarSummary_E5296((_BYTE *)(((uint8_t*)stars_19306C) + 113 * planets_1930D4[*(int16_t *)(v14 + 2)].star));
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000ECF41) --------------------------------------------------------
int16_t sub_ECF41(char *a1, int a2, int a3, int a4)
{
  int v5; // eax
  int v6; // ebx
  int v7; // esi
  int v8; // edi
  int v9; // edx
  uint16_t v10; // dx
  int v11; // edi
  int v12; // esi
  signed int v13; // ebx
  int v14; // ebx
  int v15; // esi
  int v16; // edx
  int16_t v17; // ax
  int v18; // edx
  int16_t v19; // ax
  int v21; // [esp+0h] [ebp-1E8h]
  _WORD v22[212]; // [esp+4h] [ebp-1E4h] BYREF
  _BYTE v23[8]; // [esp+1ACh] [ebp-3Ch] BYREF
  int v24; // [esp+1B4h] [ebp-34h]
  int v25; // [esp+1B8h] [ebp-30h]
  int v26; // [esp+1BCh] [ebp-2Ch]
  int v27; // [esp+1C0h] [ebp-28h]
  int v28; // [esp+1C4h] [ebp-24h]
  int v29; // [esp+1C8h] [ebp-20h]
  int v30; // [esp+1CCh] [ebp-1Ch]
  int v31; // [esp+1D0h] [ebp-18h]
  int v32; // [esp+1D4h] [ebp-14h]
  int v33; // [esp+1D8h] [ebp-10h]
  int v34; // [esp+1DCh] [ebp-Ch]
  unsigned int v35; // [esp+1E0h] [ebp-8h]
  int v36; // [esp+1E4h] [ebp-4h]

  v21 = a1;   /* wave 181: v21 saved by the prologue (push eax) */
  v24 = a3;
  v31 = *a1;
  *(_WORD *)((uint8_t*)players_197F98 + 3753 * v31 + 2 * a2 + 1791) += 10;
  sub_ECBF7(((uint8_t*)v21 - (uint8_t*)colonies_192B18) / 361, a2);
  if ( *(_BYTE *)(v21 + 312) )
    RemoveColonyBuilding_145EA(((uint8_t*)v21 - (uint8_t*)colonies_192B18) / 361, 2u, a4);
  if ( *(_BYTE *)(v21 + 332) )
    RemoveColonyBuilding_145EA(((uint8_t*)v21 - (uint8_t*)colonies_192B18) / 361, 0x16u, a4);
  if ( *(_BYTE *)(v21 + 311) )
    RemoveColonyBuilding_145EA(((uint8_t*)v21 - (uint8_t*)colonies_192B18) / 361, 1u, a4);
  *(_BYTE *)(v21 + 308) = 0;
  *(_BYTE *)(v21 + 309) = 0;
  *(_WORD *)(v21 + 304) = 0;
  *(_WORD *)(v21 + 306) = 0;
  v5 = 3753 * a2 + (uint8_t*)players_197F98;
  *(_WORD *)(v5 + 514) += *(uint8_t *)(v21 + 10);
  if ( v24 )
  {
    v36 = 0;
    v30 = 125;
    if ( *(_BYTE *)(v5 + 40) != 100 )
      v30 = 5 * (uint8_t)difficulty_199CB0 + 115;
    memset(v23, 0, sizeof(v23));
    v6 = 931;
    v7 = v21 + 49;
    v8 = 2 * v36;
    v33 = 3753 * a2;
    while ( v6 > 0 )
    {
      --v7;
      v6 -= 19;
      if ( *(_BYTE *)(v7 + 310) )
      {
        v35 = *(int16_t *)((char *)&word_17EB43 + v6);
        if ( IsTechAvailable_E412B(v33 + (uint8_t*)players_197F98, v35) )
        {
          v34 = v36 + 1;
          v9 = v30 / (v36 + 1);
          if ( (int)Random_1247A0(0x3E8u) <= v9 )
          {
            v10 = v35;
            *(_WORD *)&v23[v8] = v35;
            v25 = (uint8_t*)players_197F98;
            v36 = v34;
            v8 += 2;
            GivePlayerTech_E4204(v33 + (uint8_t*)players_197F98, v10, v8);
            if ( v34 == 4 )
              break;
          }
        }
      }
    }
    if ( v36 < 4 )
    {
      v32 = 65;
      v11 = *(uint8_t *)(v21 + 10);
      if ( players_197F98[a2].objective != 100 )
        v32 = 5 * (uint8_t)difficulty_199CB0 + 55;
      memset(v22, 0, sizeof(v22));
      v26 = 3753 * a2;
      v12 = 204;
      v13 = 204;
      v28 = 3753 * v31;
      do
      {
        --v13;
        v29 = (uint8_t*)players_197F98;
        --v12;
        if ( *(_BYTE *)(v13 + v28 + (uint8_t*)players_197F98 + 279) == 3 && IsTechAvailable_E412B(v26 + v29, v13) )
          v22[v12] = 1;
      }
      while ( v13 > 0 );
      v14 = 2 * v36;
      v27 = 3753 * a2;
      do
      {
        v15 = v36 + 1;
        v16 = v32 / (v36 + 1);
        if ( (int)Random_1247A0(0x3E8u) <= v16 )
        {
          v17 = RandomWeightedIndex_FE92D((const uint16_t *)v22, 204);
          if ( v17 == -1 )
          {
            v11 = 0;
          }
          else
          {
            v22[v17] = 0;
            *(_WORD *)&v23[v14] = v17;
            v14 += 2;
            v36 = v15;
            GivePlayerTech_E4204(v27 + (uint8_t*)players_197F98, v17, v11);
          }
        }
        --v11;
      }
      while ( v11 > 0 && v36 < 4 );
    }
    v18 = v24;
    v19 = v36;
    qmemcpy((void *)(v24 + 114), v23, 2 * v36);
    *(_WORD *)(v18 + 538) = v19;
    LOWORD(v5) = *(_WORD *)(v21 + 2);
    *(_WORD *)(v18 + 540) = v5;
  }
  return v5;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17EB43: using guessed type int16_t word_17EB43;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000ED260) --------------------------------------------------------
// bad sp value at call has been detected, the output may be wrong!
void sub_ED260(int a1)
{
  int v1; // esi
  signed int v2; // ecx
  char *v3; // eax
  int v4; // edx
  int v5; // edx
  _BYTE v6[56]; // [esp-38h] [ebp-52h] BYREF
  char *v7; // [esp+0h] [ebp-1Ah]
  int16_t v8[28]; // [esp+4h] [ebp-16h] BYREF
  uint8_t v9[56]; // [esp+3Ch] [ebp+22h] BYREF
  /* wave 182: v10..v14 are one 18-byte record in the frame (ebp+5Ah) */
  _BYTE blkED260_v10[18];
#define v10 (*(int *)(blkED260_v10 + 0))
#define v11 (*(int *)(blkED260_v10 + 4))
#define v12 (*(int *)(blkED260_v10 + 8))
#define v13 (*(int *)(blkED260_v10 + 12))
#define v14 (*(int16_t *)(blkED260_v10 + 16))
  _BYTE v15[8]; // [esp+88h] [ebp+6Eh] BYREF
  int v16; // [esp+90h] [ebp+76h]
  unsigned int v17; // [esp+94h] [ebp+7Ah]
  int v18; // [esp+98h] [ebp+7Eh]

  v7 = a1;   /* wave 181: v7 saved by the prologue (push eax) */
  if ( *(_BYTE *)(a1 + 303) != 4 )
  {
    memset(v15, 0, sizeof(v15));
    v1 = (uint8_t)v7[10];
    v2 = 0;
    v3 = &v7[4 * v1 + 12];
    while ( v1 > 0 )
    {
      v3 -= 4;
      --v1;
      if ( (v3[1] & 4) != 0 )
      {
        v4 = *(_DWORD *)v3 & 0xF;
        v16 = 3753 * v4;
        if ( !players_197F98[v4].eliminated )
        {
          ++v2;
          ++v15[v4];
        }
      }
    }
    if ( v2 > 0 )
    {
      v5 = 10 * v2;
      v18 = (int16_t)RandomWeightedIndexBytes_FE8DA((const uint8_t *)v15, numPlayers_199998);
      if ( players_197F98[*v7].objective == 100 && players_197F98[v18].objective != 100 )
        v5 += 4 * (uint8_t)difficulty_199CB0 - 8;
      if ( v7[311] )
        v5 /= 2;
      if ( !v7[303] )
        v5 *= 2;
      if ( (int)Random_1247A0(0x3E8u) <= v5 )
      {
        v17 = Random_1247A0(v2);
        sub_EC65A(v18, v17, v7, v8, (int)v9);
        v10 = v11 = v12 = v13 = v14 = 0;   /* wave 184: was memset(&v10, 0, 18) - the 18-byte message is 5 separate locals here */
        LOBYTE(v10) = 0;
        BYTE2(v10) = v7[2];
        LOBYTE(v11) = v18;
        HIBYTE(v10) = 9;
        BYTE1(v11) = v17;
        while ( LOBYTE(v8[11]) < 4u && v9[22] < 4u )
          sub_EC4FE((uint8_t *)v8, v9);
        BYTE2(v11) = v17 - LOBYTE(v8[8]);
        AddTurnMessage_EF629(v10, v11, v12, v13, v14, *v7);
        AddTurnMessage_EF629(v10, v11, v12, v13, v14, v18);
        if ( LOBYTE(v8[11]) < 4u )
        {
          sub_ECF41(v7, v8[0], 0, (int)&v6[50]);
          qmemcpy(v6, v8, 0x37u);
          sub_ECECA(
            *(int *)v6,
            *(int *)&v6[4],
            *(int *)&v6[8],
            *(int *)&v6[12],
            *(int16_t *)&v6[16],
            *(int *)&v6[20],
            *(int *)&v6[24],
            *(int *)&v6[28],
            *(int *)&v6[32],
            *(int *)&v6[36],
            *(int *)&v6[40],
            *(int *)&v6[44],
            *(int *)&v6[48],
            *(int *)&v6[52]);
          *(_WORD *)(v7 + 291) = -41;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xECB5F je epilog funkce */
#undef v10
#undef v11
#undef v12
#undef v13
#undef v14
}
// ED41E: bad sp value at call
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000ED44A) --------------------------------------------------------
unsigned int sub_ED44A()
{
  char *i; // edx
  unsigned int result; // eax

  for ( i = (char *)colonies_192B18; ; i += 361 )
  {
    result = (uint8_t*)colonies_192B18 + 361 * numColonies_199996;
    if ( (unsigned int)i >= result )
      break;
    if ( *i != -1 && !i[6] )
      sub_ED260((int)i);
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000ED48B) --------------------------------------------------------
/* wave 184: rewritten from asm ED48B-ED59C (moved-ebp frame: enter 74h; push eax/edx/ecx;
   sub ebp, 82h). a1 = eax ship list, a2 = edx count, a3 = ebx colony (((uint8_t*)colonies_192B18) record),
   a4 = ecx output (two 37h-byte combatant records + state). */
int sub_ED48B(int16_t *a1, int a2, int a3, char *a4)
{
  uint8_t v_A[56];   // [ebp+46h] combatant A (word +0, byte +16h)
  uint8_t v_B[56];   // [ebp+0Eh] combatant B (dword +0Ah, byte +16h)
  char *v_rec;       // [ebp+7Eh]
  int16_t v_bx;
  int v_idx;

  v_rec = (char *)(intptr_t)(((uint8_t*)colonies_192B18) + 361 * (int16_t)a3);
  sub_EC831(a1, (int16_t)a2, v_rec, (int16_t *)v_A, (int)(intptr_t)v_B);   /* ED4C5 */
  memcpy(a4, v_A, 55);
  memcpy(a4 + 55, v_B, 55);
  *(int16_t *)(a4 + 538) = 0;   /* ED4EC */
  *(int *)(a4 + 110) = GetRandomSeed_12484C();
  while ( v_A[22] < 4u && v_B[22] < 4u )   /* ED4FB */
    sub_EC4FE(v_A, v_B);
  if ( v_A[22] < 4u )   /* ED512 */
  {
    sub_ECF41(v_rec, *(int16_t *)v_A, (int)(intptr_t)a4, 55);
    sub_ECE05(   /* ED52C: A passed by value (38h bytes) */
      *(int *)v_A,
      *(int *)&v_A[4],
      *(int *)&v_A[8],
      *(int16_t *)&v_A[12],
      *(int *)&v_A[16],
      *(int *)&v_A[20],
      *(int *)&v_A[24],
      *(int *)&v_A[28],
      *(int16_t *)&v_A[32],
      *(int *)&v_A[36],
      *(int *)&v_A[40],
      *(int *)&v_A[44],
      *(int *)&v_A[48],
      *(int *)&v_A[52]);
  }
  else
  {
    *(int16_t *)(v_rec + 306) = *(int16_t *)&v_B[10];   /* ED53D */
    *(int16_t *)(v_rec + 304) = *(int16_t *)&v_B[12];
    for ( v_bx = (int16_t)a2; v_bx > 0; )
    {
      v_idx = a1[--v_bx];
      if ( *(uint8_t *)(intptr_t)(((uint8_t*)ships_197F9C) + 129 * v_idx + 17) == 2 )
        DestroyShip_A163A(v_idx, 0);   /* ED584 */
    }
  }
  return UpdateStarDisplayOwners_8A4C4();
}
// ED48B: variables would overlap: ^C2.2 and ^C2.4
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F9C: using guessed type int ships_197F9C;


//----- (000ED59D) --------------------------------------------------------
int sub_ED59D(char *a1)
{
  int v1; // ebx

  v1 = (uint8_t)byte_17D806[planets_1930D4[*((int16_t *)a1 + 1)].size];
  if ( !(uint8_t)players_197F98[*a1].traits[30] )
    v1 /= 2;
  if ( !v1 )
    return 1;
  return v1;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000ED5E7) --------------------------------------------------------
int sub_ED5E7(char *a1)
{
  int v1; // ebx

  v1 = (uint8_t)a1[10];
  if ( !(uint8_t)players_197F98[*a1].traits[30] )
    v1 /= 2;
  if ( !v1 )
    return 1;
  return v1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000ED61D) --------------------------------------------------------
int sub_ED61D(char *a1)
{
  int v1; // ebx
  int v2; // eax
  int v3; // ebx

  v1 = (uint8_t)byte_17D806[planets_1930D4[*((int16_t *)a1 + 1)].size];
  if ( (uint8_t)players_197F98[*a1].traits[30] )
    v2 = v1 / 2;
  else
    v2 = (v1 - (__CFSHL__(v1 >> 31, 2) + 4 * (v1 >> 31))) >> 2;
  v3 = v2;
  if ( !v2 )
    return 1;
  return v3;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000ED674) --------------------------------------------------------
int sub_ED674(char *a1)
{
  int v1; // eax
  int v2; // ebx

  if ( (uint8_t)players_197F98[*a1].traits[30] )
    v1 = (uint8_t)a1[10] / 2;
  else
    v1 = (int)(uint8_t)a1[10] >> 2;
  v2 = v1;
  if ( !v1 )
    return 1;
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000ED6B7) --------------------------------------------------------
int sub_ED6B7(char *a1, int16_t *a2, int a3)
{
  int v6; // edx
  int v8; // [esp+0h] [ebp-4h]

  v6 = 0;
  v8 = (int16_t)sub_ED59D(a1);
  while ( *((int16_t *)a1 + 152) < v8 && v6 < a3 )
  {
    DestroyShip_A163A(*a2, a3);
    ++v6;
    ++a2;
    *((_WORD *)a1 + 152) += 4;
  }
  RecalcPlayerTotals_E2710((uint8_t*)players_197F98 + 3753 * *a1);
  return v6;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000ED713) --------------------------------------------------------
int sub_ED713(char *a1, int a2)
{
  int16_t v3; // ax

  memset(a2, 0, 55);
  *(_WORD *)a2 = *a1;
  v3 = (int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361;
  *(_WORD *)(a2 + 34) = -1;
  *(_DWORD *)(a2 + 28) = 0;
  *(_WORD *)(a2 + 32) = 0;
  *(_WORD *)(a2 + 26) = v3;
  *(_WORD *)(a2 + 10) = *((_WORD *)a1 + 153);
  *(_WORD *)(a2 + 12) = *((_WORD *)a1 + 152);
  *(_WORD *)(a2 + 14) = sub_EC61E((int)a1);
  if ( g_orion150 )   /* 1.50 ED77D..ED790: sub_EC15C before sub_EC2AF */
  {
    sub_EC15C(*a1, (_BYTE *)(a2 + 36), 1);
    sub_EC2AF(a1, a2 + 36);
  }
  else
  {
  sub_EC2AF(a1, a2 + 36);
  sub_EC15C(*a1, (_BYTE *)(a2 + 36), 1);
  }
  return sub_EC3CE(a2, (uint8_t *)(a2 + 36), 0);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000ED7A3) --------------------------------------------------------
char sub_ED7A3(int a1, int a2, int a3)
{
  int v4; // eax
  int v5; // ecx
  int v6; // esi
  int v7; // edi
  _BYTE *v9; // [esp+0h] [ebp-14h]
  int16_t v10; // [esp+8h] [ebp-Ch]
  int v11; // [esp+Ch] [ebp-8h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v11 = *(int16_t *)(3753 * a3 + (uint8_t*)players_197F98 + 804);
  v4 = (3 * v11 + 1) / 2;
  v5 = numStars_19999A;
  v9 = (_BYTE *)(numStars_19999A + a2);
  v6 = numStars_19999A + a1;
  v7 = 113 * numStars_19999A;
  v10 = v4;
  while ( v7 > 0 )
  {
    v7 -= 113;
    *(_BYTE *)--v6 = IsStarWithinRange_FF5F8(v7 + ((uint8_t*)stars_19306C), a3, v11);
    --v9;
    LOBYTE(v4) = IsStarWithinRange_FF5F8(v7 + ((uint8_t*)stars_19306C), a3, v10);
    --v5;
    *v9 = v4;
  }
  return v4;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000ED82F) --------------------------------------------------------
int16_t sub_ED82F(int a1, int a2, int a3)
{
  int v5; // eax
  unsigned int v6; // ebx
  int v7; // ecx
  int v9; // [esp+4h] [ebp-8h]

  v5 = 129 * numShips_199994;
  v6 = v5 + ((uint8_t*)ships_197F9C);
  v7 = v5 + ((uint8_t*)ships_197F9C) + 23;
  while ( v6 > ((uint8_t*)ships_197F9C) )
  {
    v6 -= 129;
    v7 -= 129;
    if ( !*(_BYTE *)(v6 + 100) )
    {
      LOWORD(v5) = *(char *)(v6 + 99);
      if ( (_WORD)v5 == a3 )
      {
        v9 = *(int16_t *)(v6 + 101);
        LOWORD(v5) = v9 + a2;
        if ( !*(_BYTE *)(v9 + a2)
          || (LOWORD(v5) = *(_WORD *)(v6 + 101), !*(_BYTE *)(a1 + v9))
          && (LOWORD(v5) = GetBit_1276F0(v7, 0xBu), !(_WORD)v5) )
        {
          *(_BYTE *)(v6 + 100) = 9;
        }
      }
    }
  }
  return v5;
}
// ED8B3: conditional instruction was optimized away because %var_4.1==0
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000ED8BF) --------------------------------------------------------
void sub_ED8BF(int a1)
{
  int16_t v1; // cx
  _BYTE v2[72]; // [esp+0h] [ebp-90h] BYREF
  _BYTE v3[72]; // [esp+48h] [ebp-48h] BYREF

  v1 = numPlayers_199998;
  while ( v1 > 0 )
  {
    sub_ED7A3((int)v3, (int)v2, --v1);
    sub_ED82F((int)v3, (int)v2, v1);
    sub_E6E52(a1);
  }
}
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000ED908) --------------------------------------------------------
int sub_ED908(int a1, int a2)
{
  int result; // eax
  char v4; // dl
  char *v5; // ecx
  int v6; // esi
  int v7; // [esp+0h] [ebp-10h]
  int v8; // [esp+4h] [ebp-Ch]

  v8 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  result = 361 * numColonies_199996;
  v4 = 0;
  v5 = (char *)(result + (uint8_t*)colonies_192B18);
  while ( (unsigned int)v5 > (uint8_t*)colonies_192B18 )
  {
    v5 -= 361;
    result = *v5;
    if ( result == v8 )
    {
      v6 = 4;
      do
      {
        a2 = *((uint8_t *)&locret_ED903 + v6--);
        if ( v5[a2 + 310] )
        {
          v7 = *(int *)((char *)&dword_17EB45 + 19 * a2) / 2;
          RemoveColonyBuilding_145EA((int)((uint8_t*)v5 - (uint8_t*)colonies_192B18) / 361, a2, a2);
          *(_DWORD *)(a1 + 50) += v7;
          v4 = 1;
          if ( *(_BYTE *)(a1 + 40) != 100 )
            *(_DWORD *)(a1 + 50) += (uint8_t)difficulty_199CB0;
        }
        result = *(int16_t *)(v5 + 277);
        if ( a2 == result )
          *(_WORD *)(v5 + 277) = -2;
      }
      while ( v6 > 0 );
    }
  }
  if ( v4 )
    return UpdatePlayerColonies_E2D72((int16_t)v8, a2);
  return result;
}
// 17EB45: using guessed type int dword_17EB45;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000ED9EC) --------------------------------------------------------
int sub_ED9EC(char *a1, unsigned int a2)
{
  int v3; // ebx
  int v4; // eax

  v3 = *(int *)((char *)&dword_17EB45 + 19 * (int16_t)a2);
  if ( a2 < 0x14u )
  {
    if ( a2 >= 7u )
    {
      v4 = 8 * v3;
      if ( a2 > 7u )
      {
        if ( a2 < 0xCu )
          return v3;
        if ( a2 <= 0xCu )
        {
LABEL_26:
          v3 *= 7;
          return v3;
        }
        if ( a2 != 15 )
          return v3;
      }
      return v4;
    }
    if ( a2 != 2 )
      return v3;
LABEL_19:
    if ( (unsigned int)(players_197F98[*a1].traits[0] / 2) > 1 )
      return v3;
    v4 = 8 * v3;
    if ( !(a2 == 22 ? a1[312] == 0 : a1[332] == 0) )
      return v3;
    return v4;
  }
  if ( a2 > 0x14u )
  {
    if ( a2 < 0x16u )
    {
      v3 *= 6;
      return v3;
    }
    if ( a2 > 0x16u )
    {
      if ( a2 < 0x19u )
        return v3;
      if ( a2 <= 0x19u )
      {
        v3 *= 4;
        return v3;
      }
      if ( a2 != 31 )
        return v3;
      goto LABEL_25;
    }
    goto LABEL_19;
  }
LABEL_25:
  if ( players_197F98[*a1].traits[0] / 2 != 3 )
    goto LABEL_26;
  return v3;
}
// 17EB45: using guessed type int dword_17EB45;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000EDAE2) --------------------------------------------------------
_BOOL1 sub_EDAE2( int a1)
{
  int v2; // eax
  _BOOL1 result; // al
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 19 * a1;
  result = 0;
  if ( *(int16_t *)((char *)&word_17EB49 + v2) > 0 )
  {
    v4 = 13 * *(int16_t *)((char *)&word_17EB43 + v2);
    if ( byte_17E082[v4] != 3 && byte_17E082[v4] != 1 && a1 != 9 )
      return 1;
  }
  return result;
}
// 17EB43: using guessed type int16_t word_17EB43;
// 17EB49: using guessed type int16_t word_17EB49;


//----- (000EDB1D) --------------------------------------------------------
_BOOL1 sub_EDB1D( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return *(int16_t *)((char *)&word_17EB49 + 19 * a1) > 0;
}
// 17EB49: using guessed type int16_t word_17EB49;


//----- (000EDB2D) --------------------------------------------------------
/* wave 184: IDA took the bytes 66 3D 09 00 for `dd offset loc_93D66`; the code is
   EDB2D cmp ax, 9 / setnz al / retn (ORION2.EXE file offset 0x173181) */
_BOOL1 sub_EDB2D( int a1)
{
  return (int16_t)a1 != 9;
}


//----- (000EDB35) --------------------------------------------------------
int sub_EDB35(int a1, uint8_t (*a2)(_DWORD))
{
  int result; // eax
  char *v4; // esi
  char *v5; // ebx
  int v6; // edi
  int v7; // eax
  int v8; // edi
  /* wave 182: v9..v13 are one 18-byte record in the frame (ebp-34h) */
  _BYTE blkEDB35_v9[18];
#define v9 (*(int *)(blkEDB35_v9 + 0))
#define v10 (*(int *)(blkEDB35_v9 + 4))
#define v11 (*(int *)(blkEDB35_v9 + 8))
#define v12 (*(int *)(blkEDB35_v9 + 12))
#define v13 (*(int16_t *)(blkEDB35_v9 + 16))
  unsigned int v14; // [esp+14h] [ebp-20h]
  int v15; // [esp+18h] [ebp-1Ch]
  int v16; // [esp+1Ch] [ebp-18h]
  uint8_t (*v17)(_DWORD); // [esp+20h] [ebp-14h]
  int v18; // [esp+24h] [ebp-10h]
  char *v19; // [esp+28h] [ebp-Ch]
  int v20; // [esp+2Ch] [ebp-8h]
  char v21; // [esp+30h] [ebp-4h]

  v17 = a2;
  v21 = 0;
  v20 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  while ( 1 )
  {
    result = *(_DWORD *)(a1 + 50) + *(int16_t *)(a1 + 178);
    if ( result >= 0 || v21 )
      return result;
    v16 = 0x7FFF;
    v4 = 0;
    v18 = 0;
    v14 = 0;
    v5 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
LABEL_15:
    while ( (unsigned int)v5 > (uint8_t*)colonies_192B18 )
    {
      v5 -= 361;
      if ( *v5 == (_WORD)v20 )
      {
        v6 = 49;
        v19 = v5 + 49;
        while ( 1 )
        {
          --v19;
          --v6;
          if ( !v19[310] || !v17((int16_t)v6) )
            goto LABEL_14;
          v7 = sub_ED9EC(v5, v6);
          if ( v7 >= v16 )
          {
            if ( v7 != v16 )
              goto LABEL_14;
            if ( Random_1247A0(++v14) != 1 )
              goto LABEL_14;
          }
          else
          {
            v14 = 1;
            v16 = v7;
          }
          v4 = v5;
          v18 = v6;
LABEL_14:
          if ( v6 <= 0 )
            goto LABEL_15;
        }
      }
    }
    if ( v4 )
    {
      v8 = *(int *)((char *)&dword_17EB45 + 19 * v18) / 2;
      v15 = 361;
      RemoveColonyBuilding_145EA((int)((uint8_t*)v4 - (uint8_t*)colonies_192B18) / 361, v18, v8);
      *(_DWORD *)(a1 + 50) += v8;
      if ( *(_BYTE *)(a1 + 40) != 100 )
        *(_DWORD *)(a1 + 50) += (uint8_t)difficulty_199CB0;
      UpdateColony_E2A70((int)((uint8_t*)v4 - (uint8_t*)colonies_192B18) / 361, v8);
      v9 = v10 = v11 = v12 = v13 = 0;   /* wave 184: was memset(&v9, 0, 18) - the 18-byte message is 5 separate locals here */
      LOBYTE(v9) = 0;
      HIWORD(v9) = (uint8_t)v4[2];
      LOWORD(v10) = v18;
      HIWORD(v10) = v8;
      AddTurnMessage_EF629(v9, v10, v11, v12, v13, v20);
    }
    else
    {
      v21 = 1;
    }
  }
#undef v9
#undef v10
#undef v11
#undef v12
#undef v13
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17EB45: using guessed type int dword_17EB45;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000EDCBF) --------------------------------------------------------
void sub_EDCBF(int a1)
{
  int v1; // edi
  int v2; // edi
  int v3; // eax
  char v4; // bl
  int v5; // [esp+0h] [ebp-10h]
  int v6; // [esp+4h] [ebp-Ch]
  int v7; // [esp+8h] [ebp-8h]
  int v8; // [esp+Ch] [ebp-4h]

  v1 = *(_DWORD *)(a1 + 50) + *(int16_t *)(a1 + 178);
  if ( v1 < 0 )
  {
    v8 = 0;
    v7 = 0;
    v6 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
    v2 = -v1;
    while ( numPlayers_199998 > v8 && v2 )
    {
      if ( !*(_BYTE *)(v7 + (uint8_t*)players_197F98 + 36) )
      {
        v3 = sub_1026CF(v6, v8);
        v5 = v3;
        if ( (_WORD)v3 )
        {
          if ( v2 < (int16_t)v3 )
          {
            v4 = v3 - v2;
            v2 = 0;
            sub_10278D(v6, v8, v4);
          }
          else
          {
            sub_10278D(v6, v8, 0);
            v2 -= v5;
          }
        }
      }
      v7 += 3753;
      ++v8;
    }
    RecalcPlayerColonies_E2D09(v6, v2);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xED9E5 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000EDD73) --------------------------------------------------------
char IsShipScrappable_EDD73(int a1)
{
  uint8_t v2; // al
  char v3; // bl

  v2 = *(_BYTE *)(a1 + 100);
  v3 = 0;
  if ( v2 < 2u )
  {
    if ( v2 )
      return v3;
    goto LABEL_6;
  }
  if ( v2 > 2u )
  {
    if ( v2 != 4 )
      return v3;
LABEL_6:
    if ( (((int)stars_19306C[*(int16_t *)(a1 + 101)].hasColony >> *(_BYTE *)(a1 + 99)) & 1) != 0 )
      return 1;
    return v3;
  }
  if ( (((int)stars_19306C[(int16_t)FindStarAt_7A3E3(*(_WORD *)(a1 + 103), *(_WORD *)(a1 + 105))].hasColony >> *(_BYTE *)(a1 + 99))
      & 1) != 0 )
    return 1;
  return v3;
}
// 19306C: using guessed type int stars_19306C;


//----- (000EDDD8) --------------------------------------------------------
int GetShipScrapValue_EDDD8(int a1)
{
  if ( IsShipScrappable_EDD73(a1) )
    return (int)(*(int16_t *)(a1 + 94)
               - (__CFSHL__((uint64_t)*(int16_t *)(a1 + 94) >> 32, 2)
                + 4 * ((uint64_t)*(int16_t *)(a1 + 94) >> 32))) >> 2;
  else
    return 0;
}


//----- (000EDDF7) --------------------------------------------------------
// bad sp value at call has been detected, the output may be wrong!
int sub_EDDF7(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int16_t v5; // di
  uint8_t* v6; // ecx
  _BYTE *v7; // ebx
  int16_t v8; // ax
  int v9; // eax
  int v10; // ebx
  int16_t v11; // si
  int16_t v12; // di
  int v13; // eax
  int16_t v14; // [esp-6h] [ebp-32h] BYREF
  int v15; // [esp+0h] [ebp-2Ch]
  /* wave 182: v16..v20 are one 18-byte record in the frame (ebp-28h) */
  _BYTE blkEDDF7_v16[18];
#define v16 (*(int *)(blkEDDF7_v16 + 0))
#define v17 (*(int *)(blkEDDF7_v16 + 4))
#define v18 (*(int *)(blkEDDF7_v16 + 8))
#define v19 (*(int *)(blkEDDF7_v16 + 12))
#define v20 (*(int16_t *)(blkEDDF7_v16 + 16))
  int v21; // [esp+18h] [ebp-14h]
  int v22; // [esp+1Ch] [ebp-10h]
  char v23; // [esp+20h] [ebp-Ch]
  char v24; // [esp+24h] [ebp-8h]
  char v25; // [esp+28h] [ebp-4h]

  v15 = a1;   /* wave 181: v15 saved by the prologue (push eax) */
  v24 = a2;
  v25 = a3;
  v21 = a4;
  v23 = 0;
  v22 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  while ( 1 )
  {
    result = *(_DWORD *)(v15 + 50) + *(int16_t *)(v15 + 178);
    if ( result >= 0 || v23 )
      break;
    v5 = 0x7FFF;
    v6 = 0;
    v7 = (_BYTE *)(129 * numShips_199994 + ((uint8_t*)ships_197F9C));
    while ( (unsigned int)v7 > ((uint8_t*)ships_197F9C) )
    {
      v8 = (char)*(v7 - 30);
      v7 -= 129;
      if ( v8 == (_WORD)v22
        && (uint8_t)v7[17] == (_WORD)v21
        && (char)v7[100] < 3
        && (!v24 || IsShipScrappable_EDD73((int)v7))
        && (!v25 || !v7[127] || v7[127] == 3 || v7[127] == 7)
        && *(int16_t *)(dword_1AA3F0 + 4 * ((int)(v7 - ((uint8_t*)ships_197F9C)) / 129)) < v5 )
      {
        v5 = *(_WORD *)(dword_1AA3F0 + 4 * ((int)(v7 - ((uint8_t*)ships_197F9C)) / 129));
        v6 = (int)v7;
      }
    }
    if ( v6 )
    {
      if ( IsShipScrappable_EDD73(v6) )
        v9 = (int)(*(int16_t *)(v6 + 94)
                 - (__CFSHL__((uint64_t)*(int16_t *)(v6 + 94) >> 32, 2)
                  + 4 * ((uint64_t)*(int16_t *)(v6 + 94) >> 32))) >> 2;
      else
        v9 = 0;
      v10 = v15;
      *(_DWORD *)(v15 + 50) += v9;
      v11 = v9;
      if ( *(_BYTE *)(v10 + 40) != 100 )
        *(_DWORD *)(v10 + 50) += (uint8_t)difficulty_199CB0;
      v12 = v22;
      if ( g_orion150 )   /* 1.50 0EDF1E: sub_1E39A1 */
        *(_BYTE *)(v6 + 100) = 7;
      RecalcPlayerColonies_E2D09(v22, (int16_t)v22);
      v16 = v17 = v18 = v19 = v20 = 0;   /* wave 184: was memset(&v16, 0, 18) - the 18-byte message is 5 separate locals here */
      LOBYTE(v16) = 6;
      HIWORD(v16) = *(_WORD *)(v6 + 101);
      LOWORD(v17) = v11;
      HIWORD(v17) = (v6 - ((uint8_t*)ships_197F9C)) / 129;
      AddTurnMessage_EF629(v16, v17, v18, v19, v20, v12);
      v13 = *(int16_t *)(v6 + 116);
      *(_BYTE *)(v6 + 100) = 7;
      if ( v13 != -1 )
      {
        if ( g_orion150 )   /* 1.50 EDF79: sub_1E39CC - first sub_D7078 (D710F takes the first ship), UnassignLeader_944A3 only if none */
        {
          *(uint8_t *)Hook150_Ecode(0x1E39AB) = 1;
          sub_D7078((int16_t)v22, v13);
          if ( *(uint8_t *)Hook150_Ecode(0x1E39AB) )
          {
            *(uint8_t *)Hook150_Ecode(0x1E39AB) = 0;
            UnassignLeader_944A3(v13, (int)&v14);
          }
        }
        else
        UnassignLeader_944A3(v13, (int)&v14);
        *(_WORD *)(v6 + 116) = -1;
      }
      UpdateStarDisplayOwners_8A4C4();
    }
    else
    {
      v23 = 1;
    }
  }
  return result;
#undef v16
#undef v17
#undef v18
#undef v19
#undef v20
}
// EDF79: bad sp value at call
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA3F0: using guessed type int dword_1AA3F0;


//----- (000EDF92) --------------------------------------------------------
void DestroyScrappedShips_EDF92(int a1)
{
  uint8_t* v1; // ebx

  if ( g_orion150 )   /* 1.50 0EDFA8: sub_1E3896 */
    sub_1EA007();
  v1 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
  while ( v1 > ((uint8_t*)ships_197F9C) )
  {
    v1 -= 129;
    if ( *(_BYTE *)(v1 + 100) == 7 || *(_BYTE *)(v1 + 100) == 8 )
      DestroyShip_A163A((int)(v1 - ((uint8_t*)ships_197F9C)) / 129, a1);
  }
}
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000EDFE0) --------------------------------------------------------
void sub_EDFE0(int a1)
{
  int v2; // edi
  int16_t v3; // si
  int v4; // eax
  int16_t v5; // bx
  /* wave 182: v6..v7 are one 18-byte record in the frame (ebp-20h) */
  _BYTE blkEDFE0_v6[18];
#define v6 ((int *)(blkEDFE0_v6 + 0))
#define v7 (*(int16_t *)(blkEDFE0_v6 + 16))
  int v8; // [esp+14h] [ebp-Ch]
  int v9; // [esp+18h] [ebp-8h]
  char v10; // [esp+1Ch] [ebp-4h]

  v10 = 0;
  v8 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  while ( 1 )
  {
LABEL_2:
    if ( *(int32_t *)(a1 + 50) + *(int16_t *)(a1 + 178) >= 0 || v10 )   /* wave 182: 0xEE00C jge */
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xED9E5 je epilog funkce */
    v10 = 1;
    v9 = 67;
    v2 = 3953;
    v3 = v8;
    while ( 1 )
    {
      if ( v9 <= 0 )
        goto LABEL_2;
      --v9;
      v4 = *(char *)(v2 + leaders_1930DC - 1);
      v2 -= 59;
      if ( v4 == v8 )
      {
        v5 = v9;
        if ( (int16_t)GetLeaderUpkeep_94A9D(v3, v9) > 0 )
          break;
      }
    }
    sub_933F2(v5);
    UpdatePlayerColonies_E2D72((int16_t)(((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753), v2);
    memset(v6, 0, 18);
    LOBYTE(v6[0]) = 22;
    BYTE2(v6[0]) = v9;
    v10 = 0;
    AddTurnMessage_EF629(v6[0], v6[1], v6[2], v6[3], v7, v3);
  }
#undef v6
#undef v7
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000EE0B0) --------------------------------------------------------
void sub_EE0B0(int a1, int a2)
{
  int v3; // ecx
  int v4; // ebx
  int v5; // edi
  int v6; // eax
  int v7; // ebx
  int v8; // edi
  int v9; // ebx
  int v10; // eax
  int v11; // edi
  int v12; // edi
  int v13; // ebx
  int v14; // ebx
  uint16_t v15; // ax
  int v16; // eax
  _BYTE v17[2000]; // [esp+0h] [ebp-7F4h] BYREF
  _BYTE v18[8]; // [esp+7D0h] [ebp-24h] BYREF
  int v19; // [esp+7D8h] [ebp-1Ch]
  int v20; // [esp+7DCh] [ebp-18h]
  int v21; // [esp+7E0h] [ebp-14h]
  int v22; // [esp+7E4h] [ebp-10h]
  int v23; // [esp+7E8h] [ebp-Ch]
  int v24; // [esp+7ECh] [ebp-8h]
  int v25; // [esp+7F0h] [ebp-4h]

  if ( *(_BYTE *)(a1 + 1437) )
    sub_ED908(a1, a2);
  if ( *(int32_t *)(a1 + 50) + *(int16_t *)(a1 + 178) < 0 )   /* wave 182: 0xEE0D5 jge */
  {
    memset(v17, 0, sizeof(v17));
    dword_1AA3F0 = (int)v17;
    memset(v18, 0, sizeof(v18));
    v3 = 0;
    v4 = numPlayers_199998;
    v5 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
    v6 = numPlayers_199998 + a1;
    while ( v4 > 0 )
    {
      --v4;
      --v6;
      if ( v4 != v5 && *(_BYTE *)(v6 + 1412) )
      {
        ++v3;
        v18[v4] = 1;
      }
    }
    if ( !v3 )
    {
      v7 = numPlayers_199998;
      v24 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
      v8 = 3753 * numPlayers_199998;
      while ( v7 > 0 )
      {
        --v7;
        v8 -= 3753;
        if ( v7 != v24 && !*(_BYTE *)(v8 + (uint8_t*)players_197F98 + 36) && *(_BYTE *)(v8 + (uint8_t*)players_197F98 + 40) == 100 )
        {
          ++v3;
          v18[v7] = 1;
        }
      }
      if ( !v3 )
      {
        v9 = numPlayers_199998;
        v22 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
        v10 = (uint8_t*)players_197F98;
        v11 = 3753 * numPlayers_199998;
        while ( v9 > 0 )
        {
          --v9;
          v11 -= 3753;
          if ( v9 != v22 && !*(_BYTE *)(v11 + v10 + 36) )
          {
            ++v3;
            v18[v9] = 1;
          }
        }
      }
    }
    if ( v3 )
    {
      v12 = numShips_199994;
      v20 = 4 * numShips_199994;
      v21 = 129 * numShips_199994;
      while ( v12 > 0 )
      {
        v21 -= 129;
        v13 = v21 + ((uint8_t*)ships_197F9C);
        v23 = *(char *)(v21 + ((uint8_t*)ships_197F9C) + 99);
        v25 = 3753;
        v20 -= 4;
        --v12;
        if ( ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753 == v23 && *(char *)(v13 + 100) < 5 && !*(_BYTE *)(v13 + 17) )
        {
          v14 = numPlayers_199998;
          v19 = v20;
          while ( v14 > 0 )
          {
            if ( v18[--v14] )
            {
              v25 = dword_1AA3F0 + v19;
              v15 = (uint16_t)CalcShipFirepowerVsShields_5EF17(v12, v14);   /* wave 181: movzx eax, ax */
              *(_DWORD *)v25 += v15;
            }
          }
          v16 = *(_DWORD *)(v19 + dword_1AA3F0);
          v25 = (*(uint8_t *)(v21 + ((uint8_t*)ships_197F9C) + 16) + 1) * v3;
          *(_DWORD *)(v19 + dword_1AA3F0) = v16 / v25;
        }
      }
    }
    if ( 4 * *(int16_t *)(a1 + 58) / 3 < *(int16_t *)(a1 + 60) )
    {
      sub_EDDF7(a1, 1, 1, 4);
      sub_EDDF7(a1, 1, 0, 4);
      sub_EDDF7(a1, 1, 1, 2);
      sub_EDDF7(a1, 1, 1, 0);
      sub_EDDF7(a1, 0, 1, 4);
      sub_EDDF7(a1, 0, 0, 4);
      sub_EDDF7(a1, 0, 1, 2);
      sub_EDDF7(a1, 0, 1, 0);
    }
    sub_EDB35(a1, (uint8_t (*)(_DWORD))sub_EDAE2);
    sub_EDDF7(a1, 1, 1, 4);
    sub_EDDF7(a1, 1, 0, 4);
    sub_EDDF7(a1, 0, 1, 4);
    sub_EDDF7(a1, 0, 0, 4);
    sub_EDDF7(a1, 1, 1, 2);
    sub_EDDF7(a1, 1, 1, 0);
    sub_EDDF7(a1, 0, 1, 2);
    sub_EDDF7(a1, 0, 1, 0);
    sub_EDB35(a1, (uint8_t (*)(_DWORD))sub_EDB1D);
    sub_EDDF7(a1, 1, 0, 2);
    sub_EDDF7(a1, 0, 0, 2);
    sub_EDDF7(a1, 1, 1, 1);
    sub_EDDF7(a1, 0, 1, 1);
    sub_EDDF7(a1, 1, 0, 1);
    sub_EDDF7(a1, 0, 0, 1);
    sub_EDCBF(a1);
    sub_EDDF7(a1, 1, 0, 0);
    sub_EDDF7(a1, 0, 0, 0);
    sub_EDFE0(a1);
    sub_EDB35(a1, (uint8_t (*)(_DWORD))sub_EDB2D);   /* wave 184: was the data label off_EDB2D */
    dword_1AA3F0 = 0;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xED9E5 je epilog funkce */
}
// EDB2D: using guessed type _UNKNOWN *off_EDB2D;
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199998: using guessed type int16_t numPlayers_199998;
// 1AA3F0: using guessed type int dword_1AA3F0;


//----- (000EE4A1) --------------------------------------------------------
unsigned int sub_EE4A1(char *a1)
{
  /* wave 180: the entries the decompiler typed as arrays (NAME[0]) are read back
     as NAME[0] - `(char *)NAME` was the address of the table, not the string. */
  dword_1AAC50 = (int)a1;
  dword_1AAC28 = (int)&a1[strlen(a1) + 1];
  dword_1AABFC = strlen((char *)dword_1AAC28) + 1 + dword_1AAC28;
  dword_1AAC38 = strlen((char *)dword_1AABFC) + 1 + dword_1AABFC;
  dword_1AAC24 = strlen((char *)dword_1AAC38) + 1 + dword_1AAC38;
  dword_1AABF8 = strlen((char *)dword_1AAC24) + 1 + dword_1AAC24;
  dword_1AAC40 = strlen((char *)dword_1AABF8) + 1 + dword_1AABF8;
  dword_1AA404[0] = strlen((char *)dword_1AAC40) + 1 + dword_1AAC40;
  dword_1AA408 = strlen((char *)(intptr_t)dword_1AA404[0]) + 1 + dword_1AA404[0];
  dword_1AAC34 = strlen((char *)dword_1AA408) + 1 + dword_1AA408;
  dword_1AAC0C = strlen((char *)dword_1AAC34) + 1 + dword_1AAC34;
  dword_1AAC44 = strlen((char *)dword_1AAC0C) + 1 + dword_1AAC0C;
  dword_1AAC3C = strlen((char *)dword_1AAC44) + 1 + dword_1AAC44;
  dword_1AABF0 = strlen((char *)dword_1AAC3C) + 1 + dword_1AAC3C;
  dword_1AAC10 = strlen((char *)dword_1AABF0) + 1 + dword_1AABF0;
  dword_1AAC2C = strlen((char *)dword_1AAC10) + 1 + dword_1AAC10;
  dword_1AAC04 = strlen((char *)dword_1AAC2C) + 1 + dword_1AAC2C;
  dword_1AAC20 = strlen((char *)dword_1AAC04) + 1 + dword_1AAC04;
  dword_1AAC18 = strlen((char *)dword_1AAC20) + 1 + dword_1AAC20;
  dword_1AAC30 = strlen((char *)dword_1AAC18) + 1 + dword_1AAC18;
  dword_1AAC1C = strlen((char *)dword_1AAC30) + 1 + dword_1AAC30;
  dword_1AABF4 = strlen((char *)dword_1AAC1C) + 1 + dword_1AAC1C;
  dword_1AAC4C = strlen((char *)dword_1AABF4) + 1 + dword_1AABF4;
  dword_1AAC14 = strlen((char *)dword_1AAC4C) + 1 + dword_1AAC4C;
  dword_1AAC08 = strlen((char *)dword_1AAC14) + 1 + dword_1AAC14;
  dword_1AAC48 = strlen((char *)dword_1AAC08) + 1 + dword_1AAC08;
  dword_1AAC00 = strlen((char *)dword_1AAC48) + 1 + dword_1AAC48;
  dword_1AABB0 = strlen((char *)dword_1AAC00) + 1 + dword_1AAC00;
  dword_1AABC4 = strlen((char *)dword_1AABB0) + 1 + dword_1AABB0;
  dword_1AABE0 = strlen((char *)dword_1AABC4) + 1 + dword_1AABC4;
  dword_1AABEC = strlen((char *)dword_1AABE0) + 1 + dword_1AABE0;
  dword_1AABC0 = strlen((char *)dword_1AABEC) + 1 + dword_1AABEC;
  dword_1AABA8 = strlen((char *)dword_1AABC0) + 1 + dword_1AABC0;
  dword_1AAB98 = strlen((char *)dword_1AABA8) + 1 + dword_1AABA8;
  dword_1AABE4 = strlen((char *)dword_1AAB98) + 1 + dword_1AAB98;
  dword_1AABD0 = strlen((char *)dword_1AABE4) + 1 + dword_1AABE4;
  dword_1AABD4 = strlen((char *)dword_1AABD0) + 1 + dword_1AABD0;
  dword_1AAB8C = strlen((char *)dword_1AABD4) + 1 + dword_1AABD4;
  dword_1AAB9C = strlen((char *)dword_1AAB8C) + 1 + dword_1AAB8C;
  dword_1AABAC = strlen((char *)dword_1AAB9C) + 1 + dword_1AAB9C;
  dword_1AABE8 = strlen((char *)dword_1AABAC) + 1 + dword_1AABAC;
  dword_1AABB8 = strlen((char *)dword_1AABE8) + 1 + dword_1AABE8;
  dword_1AAB94 = strlen((char *)dword_1AABB8) + 1 + dword_1AABB8;
  dword_1AABB4 = strlen((char *)dword_1AAB94) + 1 + dword_1AAB94;
  dword_1AABD8 = strlen((char *)dword_1AABB4) + 1 + dword_1AABB4;
  dword_1AABBC = strlen((char *)dword_1AABD8) + 1 + dword_1AABD8;
  dword_1AAB90 = strlen((char *)dword_1AABBC) + 1 + dword_1AABBC;
  dword_1AABC8 = strlen((char *)dword_1AAB90) + 1 + dword_1AAB90;
  dword_1AABCC = strlen((char *)dword_1AABC8) + 1 + dword_1AABC8;
  dword_1AABA4 = strlen((char *)dword_1AABCC) + 1 + dword_1AABCC;
  dword_1AABDC = strlen((char *)dword_1AABA4) + 1 + dword_1AABA4;
  dword_1AABA0 = strlen((char *)dword_1AABDC) + 1 + dword_1AABDC;
  dword_1AAB84 = strlen((char *)dword_1AABA0) + 1 + dword_1AABA0;
  dword_1AAB38 = strlen((char *)dword_1AAB84) + 1 + dword_1AAB84;
  dword_1AAB30 = strlen((char *)dword_1AAB38) + 1 + dword_1AAB38;
  dword_1AAB3C = strlen((char *)dword_1AAB30) + 1 + dword_1AAB30;
  dword_1AAB6C = strlen((char *)dword_1AAB3C) + 1 + dword_1AAB3C;
  dword_1AAB88 = strlen((char *)dword_1AAB6C) + 1 + dword_1AAB6C;
  dword_1AAB7C = strlen((char *)dword_1AAB88) + 1 + dword_1AAB88;
  dword_1AAB48[0] = strlen((char *)dword_1AAB7C) + 1 + dword_1AAB7C;
  dword_1AAB4C = strlen((char *)(intptr_t)dword_1AAB48[0]) + 1 + dword_1AAB48[0];
  dword_1AAB50 = strlen((char *)dword_1AAB4C) + 1 + dword_1AAB4C;
  dword_1AAB54 = strlen((char *)dword_1AAB50) + 1 + dword_1AAB50;
  dword_1AAB58 = strlen((char *)dword_1AAB54) + 1 + dword_1AAB54;
  dword_1AAB34 = strlen((char *)dword_1AAB58) + 1 + dword_1AAB58;
  dword_1AAB80 = strlen((char *)dword_1AAB34) + 1 + dword_1AAB34;
  dword_1AAB40 = strlen((char *)dword_1AAB80) + 1 + dword_1AAB80;
  dword_1AAB2C = strlen((char *)dword_1AAB40) + 1 + dword_1AAB40;
  dword_1AAB44 = strlen((char *)dword_1AAB2C) + 1 + dword_1AAB2C;
  dword_1AAB5C[0] = strlen((char *)dword_1AAB44) + 1 + dword_1AAB44;
  dword_1AAB60 = strlen((char *)(intptr_t)dword_1AAB5C[0]) + 1 + dword_1AAB5C[0];
  dword_1AAB64 = strlen((char *)dword_1AAB60) + 1 + dword_1AAB60;
  dword_1AAB68 = strlen((char *)dword_1AAB64) + 1 + dword_1AAB64;
  dword_1AAB70[0] = strlen((char *)dword_1AAB68) + 1 + dword_1AAB68;
  dword_1AAB74 = strlen((char *)(intptr_t)dword_1AAB70[0]) + 1 + dword_1AAB70[0];
  dword_1AAB78 = strlen((char *)dword_1AAB74) + 1 + dword_1AAB74;
  dword_1AA3F4[0] = strlen((char *)dword_1AAB78) + 1 + dword_1AAB78;
  dword_1AA3F8 = strlen((char *)(intptr_t)dword_1AA3F4[0]) + 1 + dword_1AA3F4[0];
  dword_1AA3FC = strlen((char *)dword_1AA3F8) + 1 + dword_1AA3F8;
  dword_1AA400 = strlen((char *)dword_1AA3FC) + 1 + dword_1AA3FC;
  return dword_1AA400 + strlen((char *)dword_1AA400) + 1;
}
// 1AA3F4: using guessed type int dword_1AA3F4;
// 1AA3F8: using guessed type int dword_1AA3F8;
// 1AA3FC: using guessed type int dword_1AA3FC;
// 1AA400: using guessed type int dword_1AA400;
// 1AA404: using guessed type int dword_1AA404;
// 1AA408: using guessed type int dword_1AA408;
// 1AAB2C: using guessed type int dword_1AAB2C;
// 1AAB30: using guessed type int dword_1AAB30;
// 1AAB34: using guessed type int dword_1AAB34;
// 1AAB38: using guessed type int dword_1AAB38;
// 1AAB3C: using guessed type int dword_1AAB3C;
// 1AAB40: using guessed type int dword_1AAB40;
// 1AAB44: using guessed type int dword_1AAB44;
// 1AAB48: using guessed type int dword_1AAB48;
// 1AAB4C: using guessed type int dword_1AAB4C;
// 1AAB50: using guessed type int dword_1AAB50;
// 1AAB54: using guessed type int dword_1AAB54;
// 1AAB58: using guessed type int dword_1AAB58;
// 1AAB5C: using guessed type int dword_1AAB5C;
// 1AAB60: using guessed type int dword_1AAB60;
// 1AAB64: using guessed type int dword_1AAB64;
// 1AAB68: using guessed type int dword_1AAB68;
// 1AAB6C: using guessed type int dword_1AAB6C;
// 1AAB70: using guessed type int dword_1AAB70;
// 1AAB74: using guessed type int dword_1AAB74;
// 1AAB78: using guessed type int dword_1AAB78;
// 1AAB7C: using guessed type int dword_1AAB7C;
// 1AAB80: using guessed type int dword_1AAB80;
// 1AAB84: using guessed type int dword_1AAB84;
// 1AAB88: using guessed type int dword_1AAB88;
// 1AAB8C: using guessed type int dword_1AAB8C;
// 1AAB90: using guessed type int dword_1AAB90;
// 1AAB94: using guessed type int dword_1AAB94;
// 1AAB98: using guessed type int dword_1AAB98;
// 1AAB9C: using guessed type int dword_1AAB9C;
// 1AABA0: using guessed type int dword_1AABA0;
// 1AABA4: using guessed type int dword_1AABA4;
// 1AABA8: using guessed type int dword_1AABA8;
// 1AABAC: using guessed type int dword_1AABAC;
// 1AABB0: using guessed type int dword_1AABB0;
// 1AABB4: using guessed type int dword_1AABB4;
// 1AABB8: using guessed type int dword_1AABB8;
// 1AABBC: using guessed type int dword_1AABBC;
// 1AABC0: using guessed type int dword_1AABC0;
// 1AABC4: using guessed type int dword_1AABC4;
// 1AABC8: using guessed type int dword_1AABC8;
// 1AABCC: using guessed type int dword_1AABCC;
// 1AABD0: using guessed type int dword_1AABD0;
// 1AABD4: using guessed type int dword_1AABD4;
// 1AABD8: using guessed type int dword_1AABD8;
// 1AABDC: using guessed type int dword_1AABDC;
// 1AABE0: using guessed type int dword_1AABE0;
// 1AABE4: using guessed type int dword_1AABE4;
// 1AABE8: using guessed type int dword_1AABE8;
// 1AABEC: using guessed type int dword_1AABEC;
// 1AABF0: using guessed type int dword_1AABF0;
// 1AABF4: using guessed type int dword_1AABF4;
// 1AABF8: using guessed type int dword_1AABF8;
// 1AABFC: using guessed type int dword_1AABFC;
// 1AAC00: using guessed type int dword_1AAC00;
// 1AAC04: using guessed type int dword_1AAC04;
// 1AAC08: using guessed type int dword_1AAC08;
// 1AAC0C: using guessed type int dword_1AAC0C;
// 1AAC10: using guessed type int dword_1AAC10;
// 1AAC14: using guessed type int dword_1AAC14;
// 1AAC18: using guessed type int dword_1AAC18;
// 1AAC1C: using guessed type int dword_1AAC1C;
// 1AAC20: using guessed type int dword_1AAC20;
// 1AAC24: using guessed type int dword_1AAC24;
// 1AAC28: using guessed type int dword_1AAC28;
// 1AAC2C: using guessed type int dword_1AAC2C;
// 1AAC30: using guessed type int dword_1AAC30;
// 1AAC34: using guessed type int dword_1AAC34;
// 1AAC38: using guessed type int dword_1AAC38;
// 1AAC3C: using guessed type int dword_1AAC3C;
// 1AAC40: using guessed type int dword_1AAC40;
// 1AAC44: using guessed type int dword_1AAC44;
// 1AAC48: using guessed type int dword_1AAC48;
// 1AAC4C: using guessed type int dword_1AAC4C;
// 1AAC50: using guessed type int dword_1AAC50;


//----- (000EEB3A) --------------------------------------------------------
int sub_EEB3A()
{
  int v0; // esi
  int v1; // ebx
  int v2; // ecx
  int v3; // ecx
  int v4; // ebx
  int v5; // edi
  int v6; // eax
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  v0 = 0;
  v1 = 0;
  v2 = 0;
  while ( v1 < numPlayers_199998 )
  {
    if ( !*(_BYTE *)(v2 + (uint8_t*)players_197F98 + 36) )
      ++v0;
    v2 += 3753;
    ++v1;
  }
  memset(byte_1AA40C, 0, sizeof(byte_1AA40C));
  memset(byte_1AAB24, 0, sizeof(byte_1AAB24));
  v3 = 100;
  memset(&byte_1AAB1C, 0, 8);
  v4 = 0;
  v5 = 0;
  for ( i = 0; ; i += 3753 )
  {
    result = numPlayers_199998;
    if ( v4 >= numPlayers_199998 )
      break;
    if ( !*(_BYTE *)(i + (uint8_t*)players_197F98 + 36) )
    {
      byte_1AA40C[v4] = v5 / v0;
      v6 = v3 / v0;
      v5 += 100;
      v3 += 100;
      byte_1AAB24[v4] = v6 - byte_1AA40C[v4];
    }
    ++v4;
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1AAB1C: using guessed type char byte_1AAB1C;


//----- (000EEBF8) --------------------------------------------------------
int16_t sub_EEBF8( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return (uint8_t)byte_1AA40C[a1];
}


//----- (000EEC02) --------------------------------------------------------
int16_t sub_EEC02( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return (uint8_t)byte_1AAB1C[a1];
}


