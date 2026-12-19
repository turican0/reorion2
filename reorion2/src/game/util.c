#include <stdarg.h>
#include "orion_common.h"

/* random, shuffle, ranges, fleet travel (0xFE8BE - 0x10130A) */

//----- (000FE8BE) --------------------------------------------------------
/* wave 185: FE8BE call sub_1131F0 / jmp sub_F69FE - the result is the eax both leave
   (callers read it: sound off = a1 back) */
int ServiceAudioTick_FE8BE(int a1, int a2, int a3, int16_t *a4)
{
  return sub_F69FE(sub_1131F0(a1, a2), a2, a3, a4);   /* 1.50 FE8BE: call sub_1E010C - nullsub_41 first, the same */
}


//----- (000FE8C8) --------------------------------------------------------
int sub_FE8C8(int a1, int a2)
{
  _DWORD *v2; // eax

  v2 = (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)a1, 1);
  return nullsub_15(v2, a2);
}
// FE8D4: using guessed type int nullsub_15(_DWORD, _DWORD);


//----- (000FE8DA) --------------------------------------------------------
// PORT (vlna 83): a1 je UKAZATEL (asm `mov ecx, eax` a pak `[ecx+ebx]`),
// ne `int` - volajici predavali `(int)pole`, coz na x64 orezalo adresu
// zasobniku a funkce cetla smeti. Stejna trida jako `RandomWeightedIndex_FE92D` ve vlne 82.
int RandomWeightedIndexBytes_FE8DA(const uint8_t *a1, int a2)
{
  unsigned int v4; // eax
  int16_t i; // dx
  int v6; // ebx
  uint16_t v8; // bx
  int j; // edx
  uint8_t *v10; // eax

  v4 = 0;
  for ( i = 0; i < a2; ++i )
  {
    v6 = a1[i];
    v4 += v6;
  }
  if ( !v4 )
    return -1;
  v8 = Random_1247A0(v4);
  for ( j = 0; ; ++j )
  {
    v10 = (uint8_t *)&a1[(int16_t)j];
    if ( *v10 >= (int)v8 )
      break;
    v8 -= *v10;
  }
  return j;
}


//----- (000FE92D) --------------------------------------------------------
// PORT (vlna 82): a1 je UKAZATEL (asm `mov ecx, eax` a pak
// `movzx ebx, word ptr [ecx+ebx*2]`), ne `int` - na x64 se 64bitovy ukazatel
// orezaval na 32 bitu a funkce cetla z nesmyslne adresy. Navic
// `JUMPOUT(0xFE929)` byl NO-OP: `loc_FE929` je `pop esi/ecx/ebx / retn`
// a v EAX je v tu chvili index `j`, takze funkce ma vratit `j`. Bez toho
// vracela vzdy -1 a volajici (`sub_8C099`) s tim indexoval mimo buffer
// (zmereno: SEH 0xC0000005, zapis na 0x2_1906F39A).
int RandomWeightedIndex_FE92D(const uint16_t *a1, int a2)
{
  unsigned int v4; // eax
  int16_t i; // dx
  int v6; // ebx
  unsigned int v8; // edx
  int16_t j; // ax
  unsigned int v10; // ebx

  v4 = 0;
  for ( i = 0; i < a2; ++i )
  {
    v6 = a1[i];
    v4 += v6;
  }
  if ( v4 )
  {
    v8 = Random_1247A0(v4);
    for ( j = 0; ; ++j )
    {
      v10 = a1[j];
      if ( v10 >= v8 )
        break;
      v8 -= v10;
    }
    return j;   /* vlna 82: asm `jnb loc_FE929` s indexem v EAX */
  }
  return -1;
}


//----- (000FE96F) --------------------------------------------------------
int sub_FE96F(int a1, int a2)
{
  unsigned int v4; // eax
  int16_t i; // dx
  int v6; // ebx
  unsigned int v8; // ebx
  int j; // edx
  unsigned int *v10; // eax

  v4 = 0;
  for ( i = 0; i < a2; ++i )
  {
    v6 = i;
    v4 += *(_DWORD *)(a1 + 4 * v6);
  }
  if ( !v4 )
    return -1;
  v8 = Random_1247A0(v4);
  for ( j = 0; ; ++j )
  {
    v10 = (unsigned int *)(a1 + 4 * (int16_t)j);
    if ( v8 <= *v10 )
      break;
    v8 -= *v10;
  }
  return j;
}


//----- (000FE9B5) --------------------------------------------------------
_BYTE *ShuffleByteArray_FE9B5(_BYTE *result, int a2)
{
  _BYTE *v2; // esi
  int i; // ebx
  char v4; // ch
  unsigned int v5; // [esp+0h] [ebp-4h]

  v2 = result;
  for ( i = 0; (int16_t)i < a2; ++i )
  {
    v5 = i + Random_1247A0(a2 - (int16_t)i) - 1;
    result = &v2[(int16_t)i];
    v4 = *result;
    *result = v2[(int16_t)v5];
    v2[(int16_t)v5] = v4;
  }
  return result;
}


//----- (000FE9F5) --------------------------------------------------------
void ShuffleWordArray_FE9F5(int a1, int a2)
{
  int i; // ebx
  int16_t v5; // dx
  unsigned int v6; // [esp+4h] [ebp-4h]

  for ( i = 0; (int16_t)i < a2; ++i )
  {
    v6 = i + Random_1247A0(a2 - (int16_t)i) - 1;
    v5 = *(_WORD *)(a1 + 2 * (int16_t)i);
    *(_WORD *)(a1 + 2 * (int16_t)i) = *(_WORD *)(a1 + 2 * (int16_t)v6);
    *(_WORD *)(a1 + 2 * (int16_t)v6) = v5;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xFE9EF je epilog funkce */
}


//----- (000FEA3C) --------------------------------------------------------
void ShuffleDwordArray_FEA3C(int a1, int a2)
{
  int i; // ebx
  int v4; // [esp+0h] [ebp-8h]
  unsigned int v5; // [esp+4h] [ebp-4h]

  for ( i = 0; (int16_t)i < a2; ++i )
  {
    v5 = i + Random_1247A0(a2 - (int16_t)i) - 1;
    v4 = *(_DWORD *)(a1 + 4 * (int16_t)i);
    *(_DWORD *)(a1 + 4 * (int16_t)i) = *(_DWORD *)(a1 + 4 * (int16_t)v5);
    *(_DWORD *)(a1 + 4 * (int16_t)v5) = v4;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xFE9EF je epilog funkce */
}


//----- (000FEA82) --------------------------------------------------------
void sub_FEA82(_BYTE *a1, unsigned int a2, int a3)
{
  int i; // ebx
  void *v4; // esi
  int16_t v5; // [esp+82h] [ebp-12h]
  int v6; // [esp+86h] [ebp-Eh]
  _BYTE v7[136]; // [esp+8Ah] [ebp-Ah] BYREF   /* wave 183: grown to the stack slot (was [10]) */
  unsigned int v8; // [esp+112h] [ebp+7Eh]

  v5 = a3;   /* wave 181: v5 saved by the prologue (push ebx) */
  v6 = a1;   /* wave 181: v6 saved by the prologue (push eax) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 < 2u )
  {
    if ( a2 == 1 )
    {
      ShuffleByteArray_FE9B5(a1, a3);
      return;
    }
  }
  else
  {
    if ( a2 <= 2u )
    {
      ShuffleWordArray_FE9F5((int)a1, a3);
      return;
    }
    if ( a2 == 4 )
    {
      ShuffleDwordArray_FEA3C((int)a1, a3);
      return;
    }
  }
  for ( i = 0; (int16_t)i < v5; ++i )
  {
    v8 = i + Random_1247A0(v5 - (int16_t)i) - 1;
    if ( (_WORD)i != (_WORD)v8 )
    {
      qmemcpy(v7, (void *)((int16_t)a2 * (int16_t)i + v6), (int16_t)a2);
      v4 = (void *)((int16_t)a2 * (int16_t)v8 + v6);
      qmemcpy((void *)((int16_t)a2 * (int16_t)i + v6), v4, (int16_t)a2);
      qmemcpy(v4, v7, (int16_t)a2);
    }
  }
}


//----- (000FEB40) --------------------------------------------------------
int sub_FEB40( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return a1 % 5 + 1;
}


//----- (000FEB51) --------------------------------------------------------
char *GetStarNameOrAntares_FEB51(int a1)
{
  if ( a1 >= numStars_19999A )
    return aAntares_1;
  else
    return (char *)(113 * a1 + ((uint8_t*)stars_19306C));
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000FEB70) --------------------------------------------------------
int sub_FEB70(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4)
{
  int v6; // ecx
  int v7; // edx
  int v9; // [esp+0h] [ebp-10h]

  v6 = 2;
  do
  {
    if ( !a1 )
    {
      v6 = -(a3 != 0);
      continue;
    }
    if ( a3 )
    {
      if ( a1 >= a2 )
      {
        if ( a4 <= a3 )
        {
          if ( a3 / a4 > a1 / a2 )
            goto LABEL_8;
          if ( a3 / a4 >= a1 / a2 )
          {
            a1 %= a2;
            v7 = a3 % a4;
            goto LABEL_11;
          }
        }
      }
      else
      {
        if ( a3 >= a4 || a2 / a1 > a4 / a3 )
        {
LABEL_8:
          v6 = -1;
          continue;
        }
        if ( a2 / a1 >= a4 / a3 )
        {
          v9 = a4 % a3;
          v7 = a2 % a1;
          a4 = a1;
          a2 = a3;
          a1 = v9;
LABEL_11:
          a3 = v7;
          continue;
        }
      }
    }
    v6 = 1;
  }
  while ( v6 == 2 );
  return v6;
}


//----- (000FEC20) --------------------------------------------------------
int sub_FEC20(int a1, int a2)
{
  char *v3; // ebx

  players_197F98[a1].objective = Random_1247A0(5u);
  sub_57112(a1);
  v3 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
  while ( (unsigned int)v3 > (uint8_t*)colonies_192B18 )
  {
    v3 -= 361;
    if ( *v3 == a1 )
      ClearBuildQueue_B20A1((int)((uint8_t*)v3 - (uint8_t*)colonies_192B18) / 361);
  }
  return UpdatePlayerColonies_E2D72((int16_t)a1, a2);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000FEC99) --------------------------------------------------------
int16_t CheatGiveCurrentPlayer_FEC99(int a1)
{
  int16_t result; // ax

  if ( gameMode_199F3A )
    return ShowMessage_77423((int)aThisIsnTASingl);
  result = currentPlayer_19999C;
  cheatUsed_1ACE74 = 1;
  if ( players_197F98[currentPlayer_19999C].objective == 100 )
    return sub_FEC20(currentPlayer_19999C, a1);
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;
// 1ACE74: using guessed type char cheatUsed_1ACE74;


//----- (000FECDA) --------------------------------------------------------
unsigned int LoadRStrings_FECDA()
{
  char *v0; // eax
  char *v1; // eax
  char *v2; // eax
  char *v3; // eax
  char *v4; // eax
  char *v5; // eax
  _BYTE v7[20]; // [esp+0h] [ebp-14h] BYREF

  sprintf(v7, "rstring%d.lbx", (uint8_t)language_199CAE);
  LbxLoadRecordsTo_126C91((int)v7, 0, (int)rStringsData_1AB510, 0, 1u, 6500);
  v0 = (char *)sub_DD4FD(rStringsData_1AB510);
  v1 = (char *)sub_E6828(v0);
  v2 = (char *)sub_EE4A1(v1);
  v3 = (char *)sub_F5883(v2);
  v4 = (char *)sub_FA991(v3);
  v5 = (char *)sub_FBFAF(v4);
  return sub_FD5EE(v5);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199CAE: using guessed type char language_199CAE;


//----- (000FED3F) --------------------------------------------------------
int sub_FED3F(int a1, int a2, int a3)
{
  int v3;
  int v4;

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  /* wave 182: rewritten from the asm - turns to fly, speed at player +5A0h */
  v3 = CalcStarDistance_EBEB7((int16_t)a2, (int16_t)a3);
  if ( !v3 )
    return 0;
  v4 = *(uint8_t *)(a1 + 1440);
  if ( v4 < 2 )
    v4 = 2;
  v3 = (v3 + v4 - 1) / v4;
  return v3 > 15 ? 15 : v3;
}


//----- (000FED77) --------------------------------------------------------
_BOOL1 sub_FED77_131(char *a1, int a2, int a3)
{
  int v4; // esi
  char *v5; // ebx
  int v6; // edi
  int v7; // ebx
  int v9; // [esp+0h] [ebp-14h]
  int v10; // [esp+4h] [ebp-10h]
  int v11; // [esp+Ch] [ebp-8h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v11 = 3753 * *a1 + (uint8_t*)players_197F98;
  v4 = 0;
  v10 = (int16_t)sub_E0C1D(a1, a2);
  v5 = &a1[4 * (uint8_t)a1[10] + 12];
  while ( a1 + 12 < v5 )
  {
    v5 -= 4;
    if ( (int16_t)sub_E0C1D(a1, *(_WORD *)v5 & 0xF) <= v10 )
      ++v4;
  }
  if ( a3 )
  {
    v6 = *(int16_t *)(v11 + 64);
    v7 = v11 + 4 * v6;
    while ( v6 > 0 )
    {
      v9 = planets_1930D4[*(_DWORD *)(v7 + 62) << 16 >> 24].colony;
      v7 -= 4;
      --v6;
      if ( (int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361 == v9
        && (int16_t)sub_E0C1D(a1, (uint16_t)(*(_DWORD *)(v7 + 66) >> 4) >> 12) <= v10 )
      {
        ++v4;
      }
    }
  }
  return v4 < v10;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FEE4C) --------------------------------------------------------
void sub_FEE4C(char *a1, int a2, int a3, _BYTE *a4)
{
  char v5; // al
  int v6; // [esp+0h] [ebp-14h]
  int16_t v7; // [esp+Ch] [ebp-8h]
  int16_t v8; // [esp+10h] [ebp-4h]

  v6 = 3753 * *a1 + (uint8_t*)players_197F98;
  v7 = planets_1930D4[*((int16_t *)a1 + 1)].star;
  v8 = planets_1930D4[*(int16_t *)(a3 + 2)].star;
  memset(a4, 0, 15);
  if ( *a1 == *(_BYTE *)a3 )
  {
    if ( (((int)stars_19306C[v7].blockaded >> *a1) & 1) != 0 )
    {
      a4[2] = 1;
    }
    else if ( IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
    {
      a4[3] = 1;
    }
    else if ( IsEvent16AtColony_234B8((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
    {
      a4[8] = 1;
    }
    else if ( *(_BYTE *)(a3 + 6) )
    {
      a4[4] = 1;
    }
    else if ( a1[10] == 1 )
    {
      a4[5] = 1;
    }
    else if ( (a1[4 * a2 + 13] & 4) != 0 )
    {
      a4[14] = 1;
    }
    else if ( a1 == (char *)a3 )
    {
      *a4 = 1;
    }
    else if ( v7 == v8 || *(int16_t *)(v6 + 54) >= 5 * (*(int16_t *)(v6 + 64) + 1) )
    {
      if ( v7 == v8 || (g_orion150 ? *(uint16_t *)(v6 + 64) < *(uint16_t *)Hook150_Eseg(0x23CC4E)   /* 1.50 0FEF89, FEF8E: sub_1E4B85 - word 23CC4E */
                                   : *(_WORD *)(v6 + 64) != 25) )
      {
        if ( !sub_FED77((char *)a3, *(_WORD *)&a1[4 * a2 + 12] & 0xF, 1) )
          a4[9] = 1;
        if ( (((int)stars_19306C[v8].blockaded >> *(_BYTE *)a3) & 1) != 0 )
          a4[11] = 1;
        if ( IsEvent25AtColony_2341E(((uint8_t*)a3 - (uint8_t*)colonies_192B18) / 361) )
          a4[12] = 1;
        v5 = sub_FED3F(v6, v7, v8);   /* wave 182: result was dropped */
        *a4 = 1;
        a4[13] = v5;
      }
      else
      {
        a4[7] = 1;
      }
    }
    else
    {
      a4[6] = 1;
    }
  }
  else
  {
    a4[1] = 1;
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FF015) --------------------------------------------------------
_BOOL1 sub_FF015(unsigned int a1, int a2)
{
  unsigned int v2; // esi
  int v4; // ebx
  _DWORD *v5; // eax
  _DWORD *v6; // edx
  _BYTE *v7; // eax
  unsigned int v9; // [esp+0h] [ebp-8h]
  char v10; // [esp+4h] [ebp-4h]

  v2 = a1;
  v10 = 0;
  if ( sub_FED77((char *)a2, (uint16_t)(a1 >> 4) >> 12, 0) )
  {
    if ( (v2 & 0x3000000) == 0 )
    {
      v4 = 0;
      v5 = 0;
      v9 = a2 + 12;
      v6 = (_DWORD *)(a2 + 12 + 4 * *(uint8_t *)(a2 + 10));
      while ( (unsigned int)v6 > v9 )
      {
        if ( (*(_WORD *)--v6 & 0x180) == 0 )
        {
          ++v4;
          if ( !v5 && (*v6 & 0xFu) < 8 )
            v5 = v6;
        }
      }
      if ( *(uint8_t *)(a2 + 224) <= v4 )
      {
        if ( (v2 & 0xF0000) >= 0x80000u ) // PORT (wave 25q): asm `cmp edx, offset loc_80000` = constant 0x80000
        {
          if ( v5 )
          {
            *(_WORD *)v5 &= 0xFE7Fu;
            *((_BYTE *)v5 + 1) |= 1u;
          }
        }
        else
        {
          v2 = v2 & 0xFCFFFFFF | 0x2000000;
        }
      }
    }
  }
  else
  {
    v10 = 1;
  }
  if ( !v10 )
  {
    v7 = (_BYTE *)(a2 + 12 + 4 * *(uint8_t *)(a2 + 10));
    *v7 &= 0xF0u;
    *(_DWORD *)v7 |= (uint8_t)(v2 << 12 >> 24) >> 4;
    *v7 &= 0x8Fu;
    *(_DWORD *)v7 |= 16 * ((v2 << 12 >> 28) & 7);
    *(_WORD *)v7 &= 0xFE7Fu;
    *(_DWORD *)v7 |= (uint8_t)(v2 << 6 >> 24) >> 6 << 7;
    v7[1] |= 2u;
    v7[1] &= ~4u;
    ++*(_BYTE *)(a2 + 10);
  }
  return v10 == 0;
}


//----- (000FF116) --------------------------------------------------------
char *sub_FF116(char *result, int a2, int a3, int a4)
{
  char *v4; // esi
  int v5; // edi
  int16_t v6; // ax
  unsigned int v7; // ecx
  char v8; // al
  unsigned int v9; // ecx
  int v10; // ecx
  int16_t v11; // [esp+Ch] [ebp-4h]

  v4 = result;
  if ( result != (char *)a3 )
  {
    v5 = (uint8_t*)players_197F98 + 3753 * *result;
    v11 = planets_1930D4[*((int16_t *)result + 1)].star;
    v6 = planets_1930D4[*(int16_t *)(a3 + 2)].star;
    v7 = ((uint8_t)(*(_DWORD *)&v4[4 * a2 + 12] << 23 >> 24) >> 6 << 24)
       | ((*(_DWORD *)&v4[4 * a2 + 12] & 0xF) << 16) & 0xFCFFFFFF
       | a4 & 0xFCF0FFFF;
    if ( v6 == v11 )
    {
      sub_FF015(v7, a3);
    }
    else
    {
      v8 = sub_FED3F(v5, v11, v6);   /* wave 182: result was dropped */
      v9 = ((v8 & 0xF) << 20) | v7 & 0xFF0FFFFF;
      LOBYTE(v9) = 0;
      v10 = (uint8_t)((int)((uint8_t*)v4 - (uint8_t*)colonies_192B18) / 361) | v9;
      BYTE1(v10) = 0;
      if ( g_orion150 )   /* 1.50 0FF1F1: sub_1E4B5A - the list is in the table 23F9FE (sub_1FA3DB) */
      {
        sub_1FA3DB(v5, *(int16_t *)(v5 + 64), ((uint8_t)*(_WORD *)(a3 + 2) << 8) | v10);
        ++*(_WORD *)(v5 + 64);
      }
      else
      *(_DWORD *)(v5 + 4 * (int16_t)(*(_WORD *)(v5 + 64))++ + 66) = ((uint8_t)*(_WORD *)(a3 + 2) << 8) | v10;
    }
    result = *(char **)&v4[4 * (uint8_t)--v4[10] + 12];
    *(_DWORD *)&v4[4 * a2 + 12] = result;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FF212) --------------------------------------------------------
int sub_FF212()
{
  int v0; // edi
  unsigned int v1; // esi
  int v2; // eax
  int v3; // ebx
  int v4; // eax
  int v5; // eax
  char *v6; // ecx
  unsigned int v7; // eax
  int result; // eax
  _BYTE v9[360]; // [esp+0h] [ebp-310h] BYREF
  _BYTE v10[380]; // [esp+168h] [ebp-1A8h] BYREF   /* wave 183: grown to the stack slot (was [360]) */
  /* wave 182: v11..v15 are one 18-byte record in the frame (ebp-40h) */
  _BYTE blkFF212_v11[18];
#define v11 (*(int *)(blkFF212_v11 + 0))
#define v12 (*(int *)(blkFF212_v11 + 4))
#define v13 (*(int *)(blkFF212_v11 + 8))
#define v14 (*(int *)(blkFF212_v11 + 12))
#define v15 (*(int16_t *)(blkFF212_v11 + 16))
  int v16; // [esp+2E4h] [ebp-2Ch]
  unsigned int v17; // [esp+2E8h] [ebp-28h]
  unsigned int v18; // [esp+2ECh] [ebp-24h]
  int v19; // [esp+2F0h] [ebp-20h]
  int v20; // [esp+2F4h] [ebp-1Ch]
  int v21; // [esp+2F8h] [ebp-18h]
  int v22; // [esp+2FCh] [ebp-14h]
  unsigned int v23; // [esp+300h] [ebp-10h]
  unsigned int v24; // [esp+304h] [ebp-Ch]
  int v25; // [esp+308h] [ebp-8h]
  char v26; // [esp+30Ch] [ebp-4h]

  v18 = 3753 * numPlayers_199998 + (uint8_t*)players_197F98;
  v24 = v18 + 66;
  while ( 1 )
  {
    result = (uint8_t*)players_197F98;
    if ( (uint8_t*)players_197F98 >= v18 )
      break;
    v24 -= 3753;
    v18 -= 3753;
    memset(v9, 0, sizeof(v9));
    v26 = 0;
    memset(v10, 0, sizeof(v10));
    v0 = 0;
    v17 = v24;
    v1 = v18;
    v23 = v24 + 4;
    if ( g_orion150 )   /* 1.50 0FF279: sub_1E4B6C - the list from the table 23F9FE (sub_1EE083) */
    {
      v17 = (unsigned int)(uintptr_t)Hook150_RaceList((uint8_t *)(uintptr_t)v18);
      v1 = v17 - 66;
      v23 = v17 + 4;
    }
    while ( v0 < *(int16_t *)(v18 + 64) )
    {
      v2 = ((*(_DWORD *)(v1 + 66) << 8 >> 28) - 1) & 0xF;
      *(_BYTE *)(v1 + 68) &= 0xFu;
      *(_DWORD *)(v1 + 66) |= v2 << 20;
      *(_BYTE *)(v1 + 66) = 0;
      *(_BYTE *)(v1 + 66) |= 0xFAu;
      if ( (*(_BYTE *)(v1 + 68) & 0xF0) != 0 )
      {
        v17 += 4;
        v23 += 4;
        v1 += 4;
        ++v0;
      }
      else
      {
        v3 = *(_DWORD *)(v1 + 66) << 16 >> 24;
        v20 = 17 * v3;
        v4 = 17 * v3 + (uint8_t*)planets_1930D4;
        ++v9[v3];
        v22 = *(uint8_t *)(v4 + 2);
        v19 = stars_19306C[v22].blockaded;
        v26 = 1;
        if ( ((v19 >> ((int)((uint8_t*)v18 - (uint8_t*)players_197F98) / 3753)) & 1) == 0 && !IsEvent25AtStar_242CF(v22) )
        {
          v5 = *(int16_t *)(v20 + (uint8_t*)planets_1930D4);
          if ( v5 != -1 )
          {
            v6 = (char *)(361 * v5 + (uint8_t*)colonies_192B18);
            if ( !v6[6] )
            {
              v19 = *v6;
              v21 = 3753;
              if ( (int)((uint8_t*)v18 - (uint8_t*)players_197F98) / 3753 == v19 && !sub_FF015(*(_DWORD *)(v1 + 66), (int)v6) )
                ++v10[v3];
            }
          }
        }
        v7 = v18;
        --*(_WORD *)(v18 + 64);
        memmove(v17, v23, 4 * (*(int16_t *)(v7 + 64) - v0));
      }
    }
    if ( v26 )
    {
      v25 = 360;
      v16 = 6120;
      do
      {
        --v25;
        v16 -= 17;
        if ( v9[v25] )
        {
          v11 = v12 = v13 = v14 = v15 = 0;   /* wave 184: was memset(&v11, 0, 18) - the 18-byte message is 5 separate locals here */
          BYTE2(v11) = v25;
          LOBYTE(v12) = v9[v25];
          BYTE1(v12) = v10[v25];
          LOBYTE(v11) = 0;
          HIBYTE(v11) = 5;
          BYTE2(v12) = ((int)stars_19306C[*(uint8_t *)(v16 + (uint8_t*)planets_1930D4 + 2)].blockaded >> ((int)((uint8_t*)v18 - (uint8_t*)players_197F98) / 3753))
                     & 1;
          AddTurnMessage_EF629(v11, v12, v13, v14, v15, (int)((uint8_t*)v18 - (uint8_t*)players_197F98) / 3753);
        }
      }
      while ( v25 > 0 );
    }
  }
  return result;
#undef v11
#undef v12
#undef v13
#undef v14
#undef v15
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000FF477) --------------------------------------------------------
int sub_FF477( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return (int16_t)players_197F98[a1].totalFreighters - 5 * (int16_t)players_197F98[a1].settlersFreighted;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FF496) --------------------------------------------------------
int GetShipSpeed_FF496(int a1)
{
  int v2; // ebx

  if ( *(char *)(a1 + 99) >= 8 )
    return 255;
  v2 = 3753 * *(char *)(a1 + 99);
  LOWORD(v2) = *(_WORD *)((uint8_t*)players_197F98 + v2 + 804);
  if ( (uint16_t)GetBit_1276F0(a1 + 23, 0xBu) )
    return (3 * (int16_t)v2 + 1) / 2;
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FF4E9) --------------------------------------------------------
char sub_FF4E9(uint8_t* a1, int a2, int a3)
{
  int v4; // edx
  char v5; // ch
  unsigned int v6; // ebx
  int v7; // edi
  int v8; // edx
  int v10; // [esp+0h] [ebp-14h]
  int v11; // [esp+8h] [ebp-Ch]
  int v12; // [esp+Ch] [ebp-8h]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v12 = (a1 - ((uint8_t*)stars_19306C)) / 113;
  v4 = a3 * 900 * a3;
  v5 = 0;
  v6 = 113 * numStars_19999A + ((uint8_t*)stars_19306C);
  v11 = v4;
  v7 = v6 + 31;
  while ( v6 > ((uint8_t*)stars_19306C) )
  {
    v7 -= 113;
    v8 = (int)*(uint8_t *)(v6 - 57) >> a2;
    v6 -= 113;
    if ( (v8 & 1) != 0 && !(uint16_t)GetBit_1276F0(v7, (int16_t)v12) )
    {
      v10 = *(int16_t *)(a1 + 15) - *(int16_t *)(v6 + 15);
      if ( v10 * v10 + (*(int16_t *)(a1 + 17) - *(int16_t *)(v6 + 17)) * (*(int16_t *)(a1 + 17) - *(int16_t *)(v6 + 17)) <= v11 )
        return 1;
    }
  }
  return v5;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000FF593) --------------------------------------------------------
/* vlna 149: DVOJITY JUMPOUT THUNK. asm (cseg01:000FF593) drzi vysledek
   v `ch` (`xor ch, ch` / `mov ch, 1`) a sdili epilog se sousedni
   sub_FF4E9: `loc_FF58C: mov al, ch / leave / retn`. IDA z obou skoku
   udelala JUMPOUT, takze funkce byla v portu `void` a NEVRACELA NIC -
   volajici IsStarWithinRange_FF5F8 pak cetla smeti ze zasobniku. Dusledek: kazda
   dvojice risi byla "na dosah", vsichni se znali od prvniho tahu a na
   galakticke mape byla videt jmena vsech domovin souperu. */
char IsStarInOwnRange_FF593(int a1, int a2, int a3)
{
  int v4; // eax
  int v5; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( (((int)*(uint8_t *)(a1 + 56) >> a2) & 1) != 0
    || sub_FF4E9(a1, a2, a3)
    || (v4 = *(char *)(a1 + 41), v4 != -1)
    && (v5 = ((uint8_t*)stars_19306C) + 113 * v4, (((int)*(uint8_t *)(v5 + 51) >> a2) & 1) != 0)
    && sub_FF4E9(v5, a2, a3) )
  {
    return 1;   /* vlna 149: asm `loc_FF58A: mov ch, 1` */
  }
  return 0;   /* vlna 149: asm `loc_FF58C` s ch == 0 */
}
// 19306C: using guessed type int stars_19306C;


//----- (000FF5F8) --------------------------------------------------------
/* vlna 149: asm dvakrat dela `call IsStarInOwnRange_FF593 / test al, al` - port obe
   navratove hodnoty zahodil a vetvil se na neinicializovanych v4/v6. */
char IsStarWithinRange_FF5F8(int a1, int a2, int a3)
{
  int v5; // ecx
  char v8; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v8 = 0;
  if ( IsStarInOwnRange_FF593(a1, a2, a3) )
    return 1;
  v5 = numPlayers_199998;
  while ( v5 > 0 )
  {
    if ( --v5 != a2 && *(_BYTE *)(v5 + (uint8_t*)players_197F98 + 3753 * a2 + 1575) == 2 )
    {
      if ( IsStarInOwnRange_FF593(a1, v5, a3) )
        return 1;
    }
  }
  return v8;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000FF666) --------------------------------------------------------
char IsStarInPlayerRange_FF666(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return IsStarWithinRange_FF5F8(a1, a2, *(_WORD *)(3753 * a2 + (uint8_t*)players_197F98 + 804));
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FF68A) --------------------------------------------------------
char IsStarWithinExtendedRange_FF68A(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  int v = *(int16_t *)((uint8_t*)players_197F98 + 3753 * a2 + 804);

  return IsStarWithinRange_FF5F8(a1, a2, g_orion150 ? (3 * v + 1) >> 1 : 3 * v / 2);   /* 1.50 FF6A6: lea eax, [eax+eax*2+1], no cdq / sub */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FF6BE) --------------------------------------------------------
char sub_FF6BE(int a1)
{
  uint8_t v2; // al
  _BYTE *v3; // edi
  unsigned int v4; // edi
  int16_t v5; // dx
  int16_t v6; // ax
  int v7; // eax
  uint8_t v9; // [esp+0h] [ebp-8h]
  char v10; // [esp+4h] [ebp-4h]

  v10 = 0;
  if ( *(char *)(a1 + 99) < numPlayers_199998 )
  {
    v2 = *(_BYTE *)(a1 + 100);
    if ( !v2 )
      return 1;
    if ( v2 <= 1u )
    {
      v3 = (_BYTE *)(3753 * *(char *)(a1 + 99) + (uint8_t*)players_197F98);
      if ( v3[370] == 3 )
        return 1;
      if ( v3[459] == 3 || v3[455] == 3 )
      {
        v9 = 1 << *(_BYTE *)(a1 + 99);
        v4 = 113 * numStars_19999A + ((uint8_t*)stars_19306C);
        while ( v4 > ((uint8_t*)stars_19306C) )
        {
          v5 = *(_WORD *)(v4 - 96);
          v6 = *(_WORD *)(v4 - 98);
          v4 -= 113;
          v7 = CalcDistanceParsecs_EBE79(v6, v5, *(_WORD *)(a1 + 103), *(_WORD *)(a1 + 105));   /* wave 182: result was dropped */
          if ( v7 <= Hook150_CodeByte(0xFF767, 5) && ((v9 & *(_BYTE *)(v4 + 60)) != 0 || v7 <= Hook150_CodeByte(0xFF778, 2) && (v9 & *(_BYTE *)(v4 + 59)) != 0) )
            return 1;
        }
      }
    }
    else if ( v2 == 2 )
    {
      return 1;
    }
  }
  return v10;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000FF799) --------------------------------------------------------
char CalcFleetTravel_FF799(int16_t *a1, int a2, _BYTE *a3)
{
  int v4; // edi
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v9 = 0; // eax
  int v10; // eax
  int16_t *v11; // ebx
  int v12; // eax
  int v13; // edx
  int v14; // eax
  int v15; // eax
  int16_t v16; // ax
  int v17; // eax
  int16_t v18; // ax
  char v19; // al
  int v20; // eax
  char *v21; // eax
  int16_t *v25; // [esp+8h] [ebp-54h]
  int v26; // [esp+Ch] [ebp-50h]
  int16_t v27; // [esp+10h] [ebp-4Ch]
  int v28; // [esp+14h] [ebp-48h]
  int v29; // [esp+18h] [ebp-44h]
  int v30; // [esp+1Ch] [ebp-40h]
  int v31; // [esp+20h] [ebp-3Ch]
  char v32; // [esp+24h] [ebp-38h]
  int v33; // [esp+28h] [ebp-34h]
  int v34; // [esp+2Ch] [ebp-30h]
  int v35; // [esp+30h] [ebp-2Ch]
  int v36; // [esp+34h] [ebp-28h]
  int v37; // [esp+38h] [ebp-24h]
  int v38; // [esp+3Ch] [ebp-20h]
  int v39; // [esp+40h] [ebp-1Ch] BYREF
  int v40; // [esp+44h] [ebp-18h]
  int v41; // [esp+48h] [ebp-14h]
  int v42; // [esp+4Ch] [ebp-10h] BYREF
  char v43; // [esp+50h] [ebp-Ch]
  char v44; // [esp+54h] [ebp-8h] BYREF
  _BYTE v45[4]; // [esp+58h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 181: asm 0xFF7A4 movsx eax, dx - callers pass garbage in the high word */
  v4 = 113 * a2 + ((uint8_t*)stars_19306C);
  v5 = 129 * *a1;
  v28 = 0;
  v29 = 0;
  v43 = 0;
  v36 = 0;
  v6 = *(char *)(((uint8_t*)ships_197F9C) + v5 + 99);
  v26 = 30000;
  v35 = v6;
  if ( v6 >= 8 )
    v7 = 1;
  else
  {
    v7 = players_197F98[v6].unknown1420[20];
    if ( g_orion150 && *(uint8_t *)(((uint8_t*)ships_197F9C) + v5 + 100) == 1 )   /* 1.50 0FF7FD: sub_1E374C */
    {
      v7 = *(uint8_t *)(((uint8_t*)ships_197F9C) + v5 + 108) - *(uint8_t *)(((uint8_t*)ships_197F9C) + v5 + 107);
      if ( *(uint8_t *)(((uint8_t*)ships_197F9C) + v5 + 118) & 1 )
        v7 -= *Hook150_Eseg(0x23E1D6);
    }
  }
  v33 = v7;
  LOBYTE(v27) = -1;
  memset(a3, 0, 14);
  v37 = 0;
  if ( a2 != numStars_19999A
    && !(g_orion150 && *(uint8_t *)(((uint8_t*)ships_197F9C) + v5 + 100) == 1)   /* 1.50 0FF830, FF82E: sub_1E3786 */
    && v35 < 8 && !(uint8_t)players_197F98[v35].traits[29] )
  {
    LOWORD(v9) = IsEvent9Active_233FA();
    if ( (_WORD)v9 )
    {
      a3[13] = 1;
      return v9;
    }
  }
  v25 = a1;
  do
  {
    ++v36;
    v10 = *v25++;
    v34 = v10;
    if ( v10 == -1 )
      continue;
    v11 = (int16_t *)(129 * v10 + ((uint8_t*)ships_197F9C));
    v12 = GetShipSpeed_FF496((int)v11);
    v13 = v11[58];
    v40 = v12;
    if ( v13 != -1 )
    {
      v14 = leaders_1930DC + 59 * v13;
      if ( !*(_BYTE *)(v14 + 55) )
      {
        v41 = 0;
        if ( (*(_BYTE *)(v14 + 43) & 2) != 0 )
        {
          v15 = (int16_t)GetLeaderLevelForPlayer_94951(v13) / 3;
        }
        else
        {
          if ( (*(_BYTE *)(v14 + 43) & 1) == 0 )
            goto LABEL_21;
          v16 = GetLeaderLevelForPlayer_94951(v13);
          v15 = (int)(v16 - (__CFSHL__((uint64_t)v16 >> 32, 2) + 4 * ((uint64_t)v16 >> 32))) >> 2;
        }
        v41 = v15 + 1;
LABEL_21:
        if ( (int16_t)v41 > v37 )
          v37 = (int16_t)v41;
      }
    }
    if ( !v43 )
    {
      v28 = *(int16_t *)((char *)v11 + 103);
      v17 = *(int16_t *)((char *)v11 + 105);
      v43 = 1;
      v29 = v17;
    }
    if ( (int16_t)v40 < v26 )
      v26 = (int16_t)v40;
  }
  while ( v34 != -1 );
  v38 = (int16_t)FindStarAt_7A3E3(v28, v29);
  if ( a2 == numStars_19999A && v38 != -1 )
  {
    v9 = (int)stars_19306C[v38].hasDimensionalPortal >> (uint8_t)ships_197F9C[*a1].owner;
    if ( (v9 & 1) != 0 )
    {
      a3[4] = 1;
      goto LABEL_32;
    }
  }
  if ( v35 < 8 && !IsStarWithinRange_FF5F8(v4, ships_197F9C[*a1].owner, v26)
    && !(g_orion150 && ships_197F9C[*a1].status == 1   /* 1.50 0FF9DF: sub_1E37A6 */
         && ships_197F9C[*a1].star - 500 == a2) )
  {
    v18 = sub_E6BCD(ships_197F9C[*a1].owner, a2);   /* 1E37C3 eax = ship owner, FF9E4 edx = ebx (star) */
    if ( v18 != -1 )
    {
      v19 = CalcStarDistance_EBEB7(v18, a2);   /* wave 182: result was dropped */
      a3[9] = v19;
    }
    a3[6] = 1;
  }
  if ( v35 < 8 )
  {
    if ( v38 < 0 )
    {
      if ( Hook150_1E37E4(sub_EB7FD(v28, v29, *(int16_t *)(v4 + 15), *(int16_t *)(v4 + 17)), a1, a2, a3) )   /* 1.50 FFAA1: call sub_1E37E4 */
        goto LABEL_55;
    }
    else
    {
      v20 = ((uint8_t*)stars_19306C) + 113 * v38;
      if ( *(char *)(v20 + 41) == a2 )
        a3[10] = 1;
      if ( (((int)*(uint8_t *)(v20 + 61) >> v35) & 1) != 0
        && (((int)*(uint8_t *)(v4 + 61) >> v35) & 1) != 0 )
      {
        a3[12] = 1;
      }
      if ( (((int)*(uint8_t *)(v20 + 62) >> v35) & 1) != 0
        && (((int)*(uint8_t *)(v4 + 62) >> v35) & 1) != 0 )
      {
        a3[11] = 1;
      }
      if ( (uint16_t)GetBit_1276F0(v20 + 31, a2) && !v37 && !a3[10] && !a3[12] && !a3[11] )
LABEL_55:
        *a3 = 1;
    }
  }
  if ( a3[12] || a3[10] )
  {
    a3[4] = a2 != v38;
  }
  else if ( v33 <= 0 )
  {
    a3[2] = 1;
  }
  else
  {
    v30 = *(int16_t *)(v4 + 15);
    v31 = *(int16_t *)(v4 + 17);
    v39 = v28;
    v42 = v29;
    v32 = 0;
    v27 = v37 + v33;
    if ( a3[11] )
      v27 += 3;
    while ( (int16_t)v39 != v30 || (int16_t)v42 != v31 )
    {
      if ( v37 )
        v21 = 0;
      else if ( g_orion150 && *Hook150_Eseg(0x23F0B1) == 1   /* 1.50 0FFB28: sub_1E37F9 */
                && (a3[11] || sub_1E9EAF(a1, a2)) )
        v21 = 0;
      else
        v21 = &v44;
      ++v32;
      sub_EBB0C(v35, v39, v42, a2, v27, (int16_t *)&v39, (int16_t *)&v42, v21, v45);
    }
    a3[4] = v32;
  }
  LOBYTE(v9) = g_orion150 ? (uint8_t)v37 : v37 > 0;   /* 1.50 FFB69..FFB6F: mov eax, [ebp-24h] */
  a3[7] = (uint8_t)v9;
  if ( (!*a3 || a3[11] || a3[12] || (uint8_t)v9)
    && !a3[6]
    && (v33 || (v9 = *(int16_t *)(v4 + 15), v9 == v28) && (v9 = *(int16_t *)(v4 + 17), v9 == v29)) )
  {
    if ( a3[12] || a3[10] )
    {
LABEL_32:
      a3[8] = -1;
      a3[5] = 1;
    }
    else
    {
      LOBYTE(v9) = v27;
      a3[5] = 1;
      a3[8] = v27;
    }
  }
  else
  {
    a3[4] = -1;
    a3[5] = 0;
  }
  return v9;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000FFBD6) --------------------------------------------------------
int sub_FFBD6( int a1, int a2, int a3)
{
  int v4; // ebx
  int v5; // esi
  int v6; // esi
  int v7; // eax
  char v8; // ch
  int v9; // eax
  int v12; // [esp+8h] [ebp-1Ch] BYREF
  int v13; // [esp+Ch] [ebp-18h]
  int v14; // [esp+10h] [ebp-14h]
  int v15; // [esp+14h] [ebp-10h]
  int v16; // [esp+18h] [ebp-Ch] BYREF
  _BYTE v17[4]; // [esp+1Ch] [ebp-8h] BYREF
  _BYTE v18[4]; // [esp+20h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_24 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v4 = ((uint8_t*)stars_19306C) + 113 * a2;
  v5 = 113 * a3 + ((uint8_t*)stars_19306C);
  if ( a2 == a3 )
    return 0;
  if ( (((int)*(uint8_t *)(v4 + 61) >> a1) & 1) != 0 && (((int)*(uint8_t *)(v5 + 61) >> a1) & 1) != 0
    || *(char *)(v4 + 41) == a3 )
  {
    return 1;
  }
  v7 = 3753 * a1;
  LOWORD(v7) = *(uint8_t *)((uint8_t*)players_197F98 + v7 + 1440);
  v13 = v7;
  v8 = 0;
  v9 = a1;
  if ( (((int)*(uint8_t *)(v4 + 62) >> a1) & 1) != 0 )
  {
    v9 = (int)*(uint8_t *)(v5 + 62) >> a1;
    if ( (v9 & 1) != 0 )
    {
      v8 = 1;
      v13 += 3;
    }
  }
  if ( !v8 )
  {
    v9 = GetBit_1276F0(v4 + 31, a3);
    if ( (_WORD)v9 )
      return -1;
  }
  if ( !(_WORD)v13 )
    return -1;
  LOWORD(v9) = *(_WORD *)(v4 + 15);
  v12 = v9;
  LOWORD(v9) = *(_WORD *)(v4 + 17);
  v16 = v9;
  LOWORD(v9) = *(_WORD *)(v5 + 15);
  v15 = v9;
  LOWORD(v9) = *(_WORD *)(v5 + 17);
  v14 = v9;
  v6 = 0;
  while ( (_WORD)v12 != (_WORD)v15 || (_WORD)v16 != (_WORD)v14 )
  {
    ++v6;
    sub_EBB0C(a1, v12, v16, a3, v13, (int16_t *)&v12, (int16_t *)&v16, v18, v17);
  }
  return v6;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FFD08) --------------------------------------------------------
int SetShipsDestination_FFD08(int16_t *a1, int a2, _BYTE *a3)
{
  int16_t v4; // si
  int v5; // eax
  int16_t v6; // si
  int16_t v7; // si
  int16_t v8; // ax
  int v9; // eax
  int result; // eax
  int16_t v11; // [esp+0h] [ebp-Ch]
  int16_t v12; // [esp+4h] [ebp-8h]
  char v13; // [esp+8h] [ebp-4h]

  v12 = 0;
  v13 = 0;
  if ( a3[4] )
  {
    v5 = 129 * *a1 + ((uint8_t*)ships_197F9C);
    if ( *(int16_t *)(v5 + 101) >= 72 && *(int16_t *)(v5 + 101) < 1000 )
    {
      v7 = a2;
      LOBYTE(a2) = 1;
      v4 = v7 + 500;
    }
    else
    {
      v6 = a2;
      LOBYTE(a2) = 2;
      v4 = v6 + 1000;
    }
  }
  else
  {
    v4 = a2;
    LOBYTE(a2) = 0;
  }
  do
  {
    v8 = a1[v12];
    v11 = v8;
    if ( v8 != -1 )
    {
      v9 = ((uint8_t*)ships_197F9C) + 129 * v8;
      if ( !v13 && (*(_BYTE *)(v9 + 17) == 1 || *(_BYTE *)(v9 + 17) == 4) )
        v13 = 1;
      if ( g_orion150 )   /* 1.50 0FFD92: sub_1E3878 */
        sub_1E9F4F(v9, v4, (int)(intptr_t)a3, (int)(intptr_t)a3);
      *(_WORD *)(v9 + 101) = v4;
      *(_BYTE *)(v9 + 109) = a3[4];
      *(_BYTE *)(v9 + 107) = a3[7];
      BYTE1(a2) = a3[8];
      *(_BYTE *)(v9 + 108) = BYTE1(a2);   /* wave 183: FFDA5/FFDA8 mov [eax+6Ch], dh / mov [eax+64h], dl (sub_16915C was an IDA artifact) */
      if ( !g_orion150 || *(_BYTE *)(v9 + 100) != 5 )   /* 1.50 FFDA5: call sub_16915C (cave) - status 5 is kept */
        *(_BYTE *)(v9 + 100) = (uint8_t)a2;
    }
    result = v11;
    ++v12;
  }
  while ( v11 != -1 );
  if ( v13 )
    return sub_A1C0D((int)a1);
  return result;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000FFDDA) --------------------------------------------------------
int sub_FFDDA(int a1, int a2)
{
  int v3; // ecx
  int result; // eax
  int v5; // esi
  int v6; // eax
  int v7; // esi

  *(_BYTE *)(a1 + 100) = 0;
  *(_WORD *)(a1 + 101) = a2;
  v3 = ((uint8_t*)stars_19306C);
  result = ((uint8_t*)stars_19306C) + 113 * a2;
  *(_WORD *)(a1 + 103) = *(_WORD *)(result + 15);
  *(_WORD *)(a1 + 105) = *(_WORD *)(result + 17);
  v5 = 113 * *(int16_t *)(a1 + 101);
  *(_BYTE *)(a1 + 127) = 0;
  if ( g_orion150 )   /* 1.50 0FFE12: sub_1E388C */
    *(_BYTE *)(a1 + 118) &= 0xFEu;
  *(_BYTE *)(v3 + v5 + 54) = 0;
  if ( *(char *)(a1 + 99) >= 8 )
  {
    if ( *(_BYTE *)(a1 + 99) == 13 )
      *(_WORD *)(a1 + 97) = 0;
  }
  else
  {
    if ( *(_BYTE *)(result + 40) == 11 && !*(_BYTE *)(result + 51) )
      sub_233B8(*(_BYTE *)(a1 + 99));
    if ( *(_BYTE *)(a1 + 17) == 1 || *(_BYTE *)(a1 + 17) == 4 )
    {
      v6 = 113 * *(int16_t *)(a1 + 101) + ((uint8_t*)stars_19306C);
      *(_BYTE *)(v6 + 53) &= ~(1 << *(_BYTE *)(a1 + 99));
    }
    v7 = ((uint8_t*)stars_19306C);
    result = ((uint8_t*)stars_19306C) + 113 * *(int16_t *)(a1 + 101);
    if ( (((int)*(uint8_t *)(result + 51) >> *(_BYTE *)(a1 + 99)) & 1) == 0 )
    {
      *(_BYTE *)(result + 51) |= 1 << *(_BYTE *)(a1 + 99);
      result = 113 * *(int16_t *)(a1 + 101);
      *(_BYTE *)(v7 + result + 52) |= 1 << *(_BYTE *)(a1 + 99);
    }
  }
  if ( *(char *)(a1 + 99) < 8 )
  {
    byte_1AB124[*(char *)(a1 + 99)] = 1;
    result = 3753 * *(char *)(a1 + 99);
    if ( *(_BYTE *)((uint8_t*)players_197F98 + result + 40) == 100 )
    {
      result = 113 * a2;
      stars_19306C[a2].unknown100[2] = 0;
    }
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000FFEEA) --------------------------------------------------------
void sub_FFEEA()
{
  unsigned int i; // eax
  int16_t j; // di
  int v2; // esi
  uint8_t v3; // al
  int v5; // eax
  uint16_t v6; // dx
  uint16_t v7; // ax
  char *v8; // eax
  uint16_t v9; // ax
  uint16_t v10; // [esp+4h] [ebp-10h]
  int16_t v11; // [esp+8h] [ebp-Ch]
  char v12; // [esp+Ch] [ebp-8h] BYREF
  _BYTE v13[4]; // [esp+10h] [ebp-4h] BYREF

  if ( (uint8_t)gameMode_199F3A >= 2u && (uint8_t)gameMode_199F3A <= 3u )
  {
    for ( i = ((uint8_t*)stars_19306C) + 113 * numStars_19999A; i > ((uint8_t*)stars_19306C); i -= 113 )
      *(_BYTE *)(i - 61) = 0;
  }
  for ( j = 0; j < numShips_199994; ++j )
  {
    v2 = 129 * j + ((uint8_t*)ships_197F9C);
    v3 = *(_BYTE *)(v2 + 100);
    if ( v3 && v3 <= 2u )
    {
      if ( *(int16_t *)(v2 + 101) >= 1000 )
        *(_WORD *)(v2 + 101) -= 500;
      v11 = *(_WORD *)(v2 + 101) - 500;
      v5 = 113 * v11 + ((uint8_t*)stars_19306C);
      v6 = *(_WORD *)(v5 + 15);
      v7 = *(_WORD *)(v5 + 17);
      v10 = v7;
      if ( *(_BYTE *)(v2 + 108) == 0xFF )
      {
        *(_WORD *)(v2 + 103) = v6;
        *(_WORD *)(v2 + 105) = v7;
      }
      else
      {
        if ( *(_BYTE *)(v2 + 107)
          || g_orion150 && *Hook150_Eseg(0x23F0B1) == 1 && (*(_BYTE *)(v2 + 118) & 1) )   /* 1.50 0FFFA0: sub_1E382C */
          v8 = 0;
        else
          v8 = &v12;
        sub_EBB0C(
          *(_BYTE *)(v2 + 99),
          *(_WORD *)(v2 + 103),
          *(_WORD *)(v2 + 105),
          v11,
          *(uint8_t *)(v2 + 108),
          (int16_t *)(v2 + 103),
          (int16_t *)(v2 + 105),
          v8,
          v13);
      }
      v9 = *(_WORD *)(v2 + 103);
      --*(_BYTE *)(v2 + 109);
      if ( __PAIR32__(*(_WORD *)(v2 + 105), v9) == __PAIR32__(v10, v6) )
        sub_FFDDA(v2, v11);
      else
        *(_BYTE *)(v2 + 100) = 1;
    }
    else
    {
      *(_BYTE *)(v2 + 127) = 0;
    }
  }
  UpdateStarDisplayOwners_8A4C4();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xFF792 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (00100010) --------------------------------------------------------
int sub_100010(int a1, void *a2, int a3, int a4)
{
  int v4; // eax
  int v5; // ecx
  int v6; // esi
  int v7; // eax
  int16_t v8; // cx
  int v9; // eax
  char v11; // [esp+0h] [ebp-10h]
  int16_t i; // [esp+8h] [ebp-8h]

  a1 = (int8_t)a1;   /* eax spilled to var_10 (byte ptr): read as a byte */
  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  // PORT (vlna 87): `v11` ([ebp-10h]) je SPILLNUTE EAX, tedy `a1` - VLASTNIK
  // lodi. asm: `enter 0Ch, 0 / push eax`. IDA z nej udelala neinicializovanou
  // lokalku, takze se do zaznamu lodi na +99 (vlastnik) a +93 zapisovalo smeti
  // a hra pak skoncila vlastni kontrolou `GetShipOwner_77FF5`:
  // "Memory Corruption! val == 3, ship_id == 63, owner == -37".
  // Zmereno kontrolou vsech 500 zaznamu po kazde fazi `InitNewGame_12479`: pole bylo
  // v poradku az do `sub_122CC`, ktera lodi vytvari.
  v11 = (char)a1;
  for ( i = 0; i < 500; ++i )
  {
    v4 = 129 * i + ((uint8_t*)ships_197F9C);
    if ( *(_BYTE *)(v4 + 99) == 8 && (*(_BYTE *)(v4 + 100) == 5 || numShips_199994 <= i) )
      break;
  }
  if ( i == 500 )
  {
    return -1;
  }
  else
  {
    if ( numShips_199994 <= i )
      numShips_199994 = i + 1;
    v5 = 129 * i;
    memset(v5 + ((uint8_t*)ships_197F9C), 0, 129);
    if ( a2 )
      qmemcpy((void *)(v5 + ((uint8_t*)ships_197F9C)), a2, 0x63u);
    v6 = 129 * i;
    v7 = ((uint8_t*)ships_197F9C);
    *(_BYTE *)(v6 + ((uint8_t*)ships_197F9C) + 100) = 0;
    *(_BYTE *)(v6 + v7 + 99) = v11;
    *(_BYTE *)(v6 + v7 + 93) = v11;
    v8 = FindStarAt_7A3E3(a3, a4);
    v9 = ((uint8_t*)ships_197F9C);
    *(_WORD *)(v6 + ((uint8_t*)ships_197F9C) + 116) = -1;
    *(_WORD *)(v6 + v9 + 101) = v8;
    *(_WORD *)(v6 + v9 + 103) = a3;
    *(_WORD *)(v6 + v9 + 105) = a4;
    *(_WORD *)(v6 + v9 + 97) = stardate_192FD8;
  }
  return i;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192FD8: using guessed type int stardate_192FD8;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (0010011B) --------------------------------------------------------
void sub_10011B()
{
  int v0; // eax
  int v1; // ecx
  int v2; // esi
  int v3; // edx
  int v4; // ecx
  int v5; // edx
  int v6; // edx
  int v7; // eax
  int v8; // ebx
  int v9; // edx
  int v10; // ecx
  int v11; // ebx
  int v12; // eax
  int v13; // ecx
  _BYTE v14[2000]; // [esp+0h] [ebp-838h]
  _DWORD v15[8]; // [esp+7D0h] [ebp-68h] BYREF
  _DWORD v16[8]; // [esp+7F0h] [ebp-48h] BYREF
  int v17; // [esp+810h] [ebp-28h]
  int v18; // [esp+814h] [ebp-24h]
  int v19; // [esp+818h] [ebp-20h]
  int v20; // [esp+81Ch] [ebp-1Ch]
  int v21; // [esp+820h] [ebp-18h]
  int v22; // [esp+824h] [ebp-14h]
  int v23; // [esp+828h] [ebp-10h]
  int v24; // [esp+82Ch] [ebp-Ch]
  int v25; // [esp+830h] [ebp-8h]
  int v26; // [esp+834h] [ebp-4h]

  v0 = 9;
  v1 = 0;
  v2 = 0;
  v21 = 0;
  v26 = 0;
  v17 = 0;
  do
  {
    v3 = word_19918A[v0--];
    v1 += v3;
  }
  while ( v0 * 2 );
  if ( v1 <= 20 )
    v4 = v1 + 2;
  else
    v4 = 20;
  v23 = 0;
  memset(v16, 0, sizeof(v16));
  v5 = 0;
  while ( numColonies_199996 > v23 )
  {
    if ( *(char *)(v5 + (uint8_t*)colonies_192B18) != -1 && !*(_BYTE *)(v5 + (uint8_t*)colonies_192B18 + 6) )
    {
      v19 = 14;
      v20 = v5;
      do
      {
        v19 -= 2;
        if ( *(int16_t *)(v19 + v20 + (uint8_t*)colonies_192B18 + 277) > -100 )
          ++v16[*(char *)(v20 + (uint8_t*)colonies_192B18)];
      }
      while ( v19 );
    }
    ++v23;
    v5 += 361;
  }
  if ( !gameMode_199F3A )
  {
    v26 = v16[currentPlayer_19999C];
    if ( v26 > 20 )
      v26 = 20;
  }
  v6 = 0;
  v7 = 0;
  v24 = 0;
  while ( 1 )
  {
    if ( numShips_199994 <= v6 || *(_BYTE *)(((uint8_t*)ships_197F9C) + v7 + 100) == 5 )
    {
      if ( v4 <= v21 )
      {
        if ( v17 >= v26 )
        {
          v8 = v24;
          ++v2;
          v24 += 4;
          *(_DWORD *)&v14[v8] = v6;
        }
        else
        {
          ++v17;
          *(_BYTE *)(((uint8_t*)ships_197F9C) + v7 + 99) = currentPlayer_19999C;
        }
      }
      else
      {
        ++v21;
        *(_BYTE *)(((uint8_t*)ships_197F9C) + v7 + 99) = 8;
      }
    }
    ++v6;
    v7 += 129;
    if ( v6 >= 500 )
    {
      memset(v15, 0, sizeof(v15));
      v15[currentPlayer_19999C] = v17;
      v9 = stardate_192FD8 % numPlayers_199998;
      v10 = 0;
      v11 = 0;
      v25 = 0;
      v22 = 4 * v2;
      while ( v10 < v22 && numPlayers_199998 > v25 )
      {
        if ( v15[v9] >= v16[v9] )
        {
          ++v25;
        }
        else
        {
          v18 = 129 * *(_DWORD *)&v14[v10];
          v25 = 0;
          v10 += 4;
          ++v11;
          *(_BYTE *)(v18 + ((uint8_t*)ships_197F9C) + 99) = v9;
          ++v15[v9];
        }
        if ( ++v9 == numPlayers_199998 )
          v9 ^= numPlayers_199998;
      }
      v12 = 4 * v11;
      while ( v12 < 4 * v2 )
      {
        if ( !players_197F98[v9].eliminated )
        {
          v13 = ((uint8_t*)ships_197F9C) + 129 * *(_DWORD *)&v14[v12];
          v12 += 4;
          ++v11;
          *(_BYTE *)(v13 + 99) = v9;
          ++v15[v9];
        }
        if ( ++v9 == numPlayers_199998 )
          v9 ^= numPlayers_199998;
      }
      // PORT (vlna 79): `JUMPOUT(0xFF792)` byl NO-OP, takze se vnejsi
      // `while (1)` nikdy neukoncil - `v6`/`v7` rostly dal a zapis
      // `*(_BYTE *)(ships_197F9C + v7 + 99)` utekl za konec 64500bajtoveho
      // bufferu (zmereno: SEH 0xC0000005, zapis na 0x18155865, tesne pod
      // sousedni alokaci). `locret_FF792` je pritom jen `leave / pop
      // edi,esi,edx,ecx,ebx / retn`, tedy navrat; v asm je to jediny vystup
      // funkce (`cmp eax, edi / jge locret_FF792` v posledni smycce).
      return;
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19918A: using guessed type int16_t word_19918A[];
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (0010034D) --------------------------------------------------------
int16_t sub_10034D(int a1)
{
  int v2; // eax
  int v3; // ebx

  v2 = 60;
  while ( v2 > 10 )
  {
    v3 = *(int16_t *)((char *)&word_17FFDE + v2);
    v2 -= 10;
    if ( *(_BYTE *)(a1 + v3 + 279) == 3 )
    {
      LOWORD(v2) = *(int16_t *)((char *)word_17FFEA + v2);
      *(_WORD *)(a1 + 804) = v2;
      return v2;
    }
  }
  *(_WORD *)(a1 + 804) = 0;
  return v2;
}
// 17FFDE: using guessed type int16_t word_17FFDE;
// 17FFEA: using guessed type int16_t word_17FFEA[];


//----- (0010038C) --------------------------------------------------------
int16_t UpdatePlayerDriveSpeeds_10038C()
{
  int v0; // eax
  unsigned int i; // ebx

  v0 = 3753 * numPlayers_199998;
  for ( i = v0 + (uint8_t*)players_197F98; i > (uint8_t*)players_197F98; *(_BYTE *)(i + 1440) = v0 )
  {
    i -= 3753;
    sub_10034D(i);
    *(_BYTE *)(i + 1439) = GetBestDrive_56726((int)((uint8_t*)i - (uint8_t*)players_197F98) / 3753);
    LOWORD(v0) = GetPlayerDriveSpeed_57597((int)((uint8_t*)i - (uint8_t*)players_197F98) / 3753);
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (001003F2) --------------------------------------------------------
int sub_1003F2(int a1, int a2)
{
  uint8_t v2; // al

  LOWORD(a2) = *(_WORD *)(a1 + 101);
  v2 = *(_BYTE *)(a1 + 100);
  if ( v2 )
  {
    if ( v2 <= 1u )
      return a2 - 500;
    if ( v2 != 2 )
      return a2;
    a2 -= 1000;
  }
  return a2;
}


//----- (0010041C) --------------------------------------------------------
void sub_10041C( int a1)
{
  unsigned int v1; // esi
  uint8_t v2; // dl
  int16_t v3; // ax
  int v4; // edi
  int v5; // eax
  int v6; // edx
  int v7; // eax
  char *v8; // eax
  char v9; // al
  int16_t v10; // [esp-14h] [ebp-34h]
  char *v11; // [esp-8h] [ebp-28h]
  int v13; // [esp+8h] [ebp-18h]
  int v14; // [esp+Ch] [ebp-14h] BYREF
  int i; // [esp+10h] [ebp-10h] BYREF
  int16_t v16; // [esp+14h] [ebp-Ch]
  _BYTE v17[4]; // [esp+18h] [ebp-8h] BYREF
  char v18; // [esp+1Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  v1 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
  while ( v1 > ((uint8_t*)ships_197F9C) )
  {
    v1 -= 129;
    if ( (*(_BYTE *)(v1 + 100) == 2 || *(_BYTE *)(v1 + 100) == 1) && *(char *)(v1 + 99) != a1 )
    {
      v2 = *(_BYTE *)(v1 + 100);
      v3 = *(_WORD *)(v1 + 101);
      if ( v2 )
      {
        if ( v2 <= 1u )
        {
          v3 -= 500;
        }
        else if ( v2 == 2 )
        {
          v3 -= 1000;
        }
      }
      v4 = v3;
      v5 = ((uint8_t*)stars_19306C) + 113 * v3;
      v6 = *(int16_t *)(v5 + 15);
      v7 = *(int16_t *)(v5 + 17);
      v13 = v7;
      LOWORD(v7) = *(_WORD *)(v1 + 103);
      v14 = v7;
      v16 = 0;
      LOWORD(v7) = *(_WORD *)(v1 + 105);
      for ( i = v7;
            (int16_t)v14 != v6 || (int16_t)i != v13;
            sub_EBB0C(v9, v14, i, v4, v10, (int16_t *)&v14, (int16_t *)&i, v11, v17) )
      {
        if ( *(_BYTE *)(v1 + 107)
          || g_orion150 && *Hook150_Eseg(0x23F0B1) == 1 && (*(_BYTE *)(v1 + 118) & 1) )   /* 1.50 1004CE: sub_1E3852 */
          v8 = 0;
        else
          v8 = &v18;
        v11 = v8;
        v10 = *(uint8_t *)(v1 + 108);
        v9 = *(_BYTE *)(v1 + 99);
        ++v16;
      }
      *(_BYTE *)(v1 + 109) = v16;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xFF792 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (00100519) --------------------------------------------------------
void sub_100519(int a1, int a2)
{
  unsigned int v2; // esi
  int v3; // edi
  unsigned int v4; // ebx
  int v5; // eax
  int v6; // eax
  int v7; // ebx
  unsigned int v8; // ebx
  int v9; // eax
  int v11; // [esp+4h] [ebp-Ch]
  int v12; // [esp+8h] [ebp-8h]
  int v13; // [esp+Ch] [ebp-4h]

  memset(a2, 0, 9);
  v2 = 0;
  v3 = 0;
  v4 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
  while ( v4 > ((uint8_t*)ships_197F9C) )
  {
    v5 = *(char *)(v4 - 30);
    v4 -= 129;
    if ( v5 == a1 && *(_BYTE *)(v4 + 100) == 1 && *(_BYTE *)(v4 + 109) != (g_orion150 ? 0 : 1) && Random_1247A0(++v3) == 1 )   /* 1.50 100565: 0 */
      v2 = v4;
  }
  if ( v2 )
  {
    v13 = *(int16_t *)(v2 + 101);
    v11 = *(int16_t *)(v2 + 103);
    v12 = *(int16_t *)(v2 + 105);
    v6 = 129 * numShips_199994;
    *(_BYTE *)a2 = 1;
    v7 = ((uint8_t*)ships_197F9C);
    *(_DWORD *)(a2 + 5) = v13 - 500;
    v8 = v6 + v7;
    while ( v8 > ((uint8_t*)ships_197F9C) )
    {
      v9 = *(char *)(v8 - 30);
      v8 -= 129;
      if ( v9 == a1
        && *(_BYTE *)(v8 + 100) == 1
        && *(int16_t *)(v8 + 103) == v11
        && *(int16_t *)(v8 + 105) == v12
        && *(int16_t *)(v8 + 101) == v13
        && *(_BYTE *)(v8 + 108) == *(_BYTE *)(v2 + 108) )
      {
        sub_FFDDA(v8, v13 - 500);
        ++*(_DWORD *)(a2 + 1);
      }
    }
  }
  UpdateStarDisplayOwners_8A4C4();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xFFEE4 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (00100618) --------------------------------------------------------
void sub_100618(int a1, int a2)
{
  uint8_t* v2; // ebx
  int v3; // ecx
  unsigned int v4; // edx
  int v5; // eax
  uint8_t* v6; // edx
  char v7; // cl
  unsigned int v8; // eax
  int v9; // ecx
  int v10; // eax
  int v11; // edx
  int i; // edx
  int v13; // [esp+0h] [ebp-28h]
  int v14 = 0; // [esp+4h] [ebp-24h]
  int v15 = 0; // [esp+8h] [ebp-20h]
  int v16; // [esp+Ch] [ebp-1Ch]
  int v17; // [esp+10h] [ebp-18h]
  int16_t v18; // [esp+14h] [ebp-14h]
  int v19; // [esp+24h] [ebp-4h]

  v13 = a1;   /* wave 181: v13 saved by the prologue (push eax) */
  LOBYTE(v14) = 9;
  v2 = 0;
  if ( a1 != -1 )
  {
    v3 = 0;
    v4 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
    while ( v4 > ((uint8_t*)ships_197F9C) )
    {
      v5 = *(char *)(v4 - 30);
      v4 -= 129;
      if ( v5 == v13 && *(_BYTE *)(v4 + 100) == 1 && Random_1247A0(++v3) == 1 )
        v2 = v4;
    }
  }
  if ( !v2 )
  {
    HIWORD(v14) = -1;
LABEL_36:
    for ( i = numPlayers_199998; i > 0; AddTurnMessage_EF629(v14, v15, v16, v17, v18, i) )
      HIBYTE(v15) = --i == v13;
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xFF792 je epilog funkce */
  }
  v19 = *(int16_t *)(v2 + 116);
  HIWORD(v14) = (int)(v2 - ((uint8_t*)ships_197F9C)) / 129;
  LOBYTE(v15) = *(_BYTE *)(v2 + 101) + 12;
  BYTE1(v15) = *(_WORD *)(v2 + 116);
  if ( v19 == -1 )
  {
LABEL_35:
    UpdateStarDisplayOwners_8A4C4();
    *(_BYTE *)(v2 + 100) = 8;
    goto LABEL_36;
  }
  UnassignLeader_944A3(v19, a2);
  if ( (int8_t)leaderTable_1930DC[v19].eta > 0 )
    goto LABEL_12;
  if ( players_197F98[*(char *)(v2 + 99)].techs[179] == 3 )
  {
    a2 = ((uint8_t*)ships_197F9C);
    v6 = 0;
    v7 = 0;
    v8 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
    while ( v8 > ((uint8_t*)ships_197F9C) )
    {
      a2 = *(char *)(v8 - 30);
      v8 -= 129;
      if ( a2 == v13 && *(_BYTE *)(v8 + 100) == *(_BYTE *)(v2 + 100) )
      {
        a2 = *(int16_t *)(v8 + 103);
        if ( a2 == *(int16_t *)(v2 + 103) )
        {
          a2 = *(int16_t *)(v8 + 105);
          if ( a2 == *(int16_t *)(v2 + 105) && v8 != v2 )
          {
            a2 = *(int16_t *)(v8 + 101);
            if ( a2 == *(int16_t *)(v2 + 101) && *(_BYTE *)(v8 + 108) == *(_BYTE *)(v2 + 108) )
            {
              a2 = *(int16_t *)(v8 + 116);
              v7 = 1;
              if ( a2 == -1 && (!v6 || *(_BYTE *)(v6 + 16) < *(_BYTE *)(v8 + 16)) && !*(_BYTE *)(v8 + 17) )
                v6 = v8;
            }
          }
        }
      }
    }
    if ( v6 )
    {
      *(_WORD *)(v6 + 116) = v19;
      v9 = (int)(v6 - ((uint8_t*)ships_197F9C)) / 129;
      v10 = 59 * v19;
      v11 = leaders_1930DC;
      *(_BYTE *)(leaders_1930DC + v10 + 57) = 1;
      BYTE2(v15) = 2;
      *(_WORD *)(v11 + v10 + 53) = v9;
    }
    else
    {
      if ( v7 )
      {
LABEL_12:
        BYTE2(v15) = 1;
        goto LABEL_33;
      }
      BYTE2(v15) = 0;
    }
  }
  else
  {
    BYTE2(v15) = 0;
  }
LABEL_33:
  if ( !BYTE2(v15) )
    DetachLeader_941C6(v19, a2);
  goto LABEL_35;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00100828) --------------------------------------------------------
unsigned int sub_100828()
{
  unsigned int result; // eax

  result = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  while ( result > ((uint8_t*)ships_197F9C) )
  {
    result -= 129;
    if ( *(char *)(result + 99) < 8 && players_197F98[*(char *)(result + 99)].objective != 100 )
      *(_BYTE *)(result + 128) = 0;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (0010087D) --------------------------------------------------------
void sub_10087D()
{
  int v0; // esi
  int v1; // ebx
  int v2; // eax
  int v3; // esi
  int v4; // ebx
  int v5; // eax
  int v6; // edx
  int v7; // ebx
  int v8; // esi
  int v9; // edx
  _WORD v10[72]; // [esp+0h] [ebp-1Eh] BYREF
  int v11; // [esp+90h] [ebp+72h]
  int v12; // [esp+94h] [ebp+76h]
  int v13; // [esp+98h] [ebp+7Ah]
  int v14; // [esp+9Ch] [ebp+7Eh]

  memset(v10, 0, sizeof(v10));
  v0 = numShips_199994;
  v1 = 129 * numShips_199994;
  while ( v1 > 0 )
  {
    v1 -= 129;
    v2 = v1 + ((uint8_t*)ships_197F9C);
    --v0;
    if ( *(char *)(v1 + ((uint8_t*)ships_197F9C) + 99) != -1 && !*(_BYTE *)(v2 + 100) )
      v10[*(int16_t *)(v2 + 101)] |= 1 << *(_BYTE *)(v2 + 99);
  }
  v3 = numColonies_199996;
  v4 = 361 * numColonies_199996;
  while ( v4 > 0 )
  {
    v4 -= 361;
    v5 = v4 + (uint8_t*)colonies_192B18;
    --v3;
    if ( *(char *)(v4 + (uint8_t*)colonies_192B18) != -1 )
    {
      v6 = planets_1930D4[*(int16_t *)(v5 + 2)].star;
      v10[v6] |= 1 << *(_BYTE *)v5;
    }
  }
  v7 = numStars_19999A;
  v11 = 113 * numStars_19999A;
  v8 = 2 * numStars_19999A;
  while ( v8 > 0 )
  {
    v11 -= 113;
    v8 -= 2;
    --v7;
    if ( *(_BYTE *)(v11 + ((uint8_t*)stars_19306C) + 54) )
    {
      v9 = numPlayers_199998;
      v14 = v8;
      v12 = v11;
      while ( v9 > 0 )
      {
        v13 = *(uint8_t *)(v12 + ((uint8_t*)stars_19306C) + 54);
        if ( ((v13 >> --v9) & 1) != 0 )
        {
          v13 = *(uint16_t *)((char *)v10 + v14);
          if ( (~(1 << v9) & v13) == 0 )
            *(_BYTE *)(v12 + ((uint8_t*)stars_19306C) + 54) &= ~(1 << v9);
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xFF793 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (001009C3) --------------------------------------------------------
char sub_1009C3(int a1, int a2)
{
  unsigned int v3; // eax
  int v5; // edx

  v3 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  do
  {
    if ( v3 <= ((uint8_t*)ships_197F9C) )
      return 0;
    v5 = *(char *)(v3 - 30);
    v3 -= 129;
  }
  while ( v5 != a1
       || *(_BYTE *)(v3 + 100)
       || (((int)stars_19306C[*(int16_t *)(v3 + 101)].hasColony >> a2) & 1) == 0
       || (((int)stars_19306C[*(int16_t *)(v3 + 101)].hasColony >> a1) & 1) != 0 );
  return 1;
}
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (00100A3E) --------------------------------------------------------
int sub_100A3E(_BYTE *a1)
{
  int v1; // edx

  v1 = 0;
  if ( a1[322] == 3 )
    v1 = 10;
  if ( a1[393] == 3 )
    v1 += 10;
  if ( a1[426] == 3 )
    v1 += 10;
  if ( a1[452] == 3 )
    v1 += 10;
  if ( g_orion150 && a1[479] == 3 )   /* 1.50 100A73: sub_1E4C79 - byte 23CC45 */
    v1 += *Hook150_Eseg(0x23CC45);
  if ( a1[461] == 3 )
    v1 += 5;
  return v1;
}


//----- (00100A83) --------------------------------------------------------
_BYTE *sub_100A83(_BYTE *a1, _WORD *a2, _WORD *a3)
{
  int v4; // ebx
  int v5; // edi
  _BYTE *v6; // ebx
  int v7; // edi
  int v8; // eax
  int v9; // edi
  int v10; // eax
  int v11; // eax
  _BYTE *result; // eax
  int v13; // [esp+0h] [ebp-18h]
  int v14; // [esp+4h] [ebp-14h]
  int v16; // [esp+Ch] [ebp-Ch]
  int v17; // [esp+10h] [ebp-8h]

  v4 = 10 * (char)a1[2232];
  v5 = (char)a1[2216];
  v14 = 0;
  v17 = 0;
  v13 = v4 + v5 + (int16_t)sub_100A3E(a1);
  v6 = (_BYTE *)(leaders_1930DC + 3953);
  while ( (unsigned int)v6 > leaders_1930DC )
  {
    v7 = (char)*(v6 - 1);
    v6 -= 59;
    if ( v7 == (int)((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753 && v6[57] < 3u && !IsLeaderBlockedByEvent_E1F9E((int)v6) )
    {
      v8 = (int)&v6[-leaders_1930DC] / 59;
      v9 = 0;
      v16 = 0;
      if ( (char)v6[39] >= 0 )
      {
        if ( (v6[39] & 0x40) != 0 )
          v9 = 2 * (int16_t)GetLeaderLevelForPlayer_94951(v8) + 2;
      }
      else
      {
        v9 = 3 * ((int16_t)GetLeaderLevelForPlayer_94951(v8) + 1);
      }
      if ( v9 > v14 )
        v14 = v9;
      v10 = (int)&v6[-leaders_1930DC] / 59;
      if ( (v6[40] & 2) != 0 )
      {
        v11 = 3 * ((int16_t)GetLeaderLevelForPlayer_94951(v10) + (g_orion150 ? 1 : 0));   /* 1.50 100B69: inc eax */
LABEL_15:
        v16 = v11;
        goto LABEL_16;
      }
      if ( (v6[40] & 1) != 0 )
      {
        v11 = 2 * ((int16_t)GetLeaderLevelForPlayer_94951(v10) + (g_orion150 ? 1 : 0));   /* 1.50 100B7A: inc eax */
        goto LABEL_15;
      }
LABEL_16:
      if ( v17 < v16 )
        v17 = v16;
    }
  }
  *a2 = v14 + v13;
  LOWORD(v6) = byte_100A36[(char)a1[2207]];
  result = &v6[v17 + v13];
  *a3 = (_WORD)result;
  return result;
}
// 100A83: could not find valid save-restore pair for ebx
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00100BC5) --------------------------------------------------------
_BOOL1 sub_100BC5( int a1, int a2, _WORD *a3, int a4)
{
  int v5; // ebx
  int v6; // edx
  int v7; // edx
  unsigned int v8; // eax
  int16_t v9; // ax
  _BYTE v13[16]; // [esp+8h] [ebp-1Ch] BYREF   /* wave 183: grown to the stack slot (was [8]) */
  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  /* wave 182: v14..v20 are one 7-byte record in the frame (ebp-14h) */
  _BYTE blk100BC5_v14[7];
#define v14 (*(char *)(blk100BC5_v14 + 0))
#define v15 (*(char *)(blk100BC5_v14 + 1))
#define v16 (*(char *)(blk100BC5_v14 + 2))
#define v17 (*(char *)(blk100BC5_v14 + 3))
#define v18 (*(char *)(blk100BC5_v14 + 4))
#define v19 (*(char *)(blk100BC5_v14 + 5))
#define v20 (*(char *)(blk100BC5_v14 + 6))
  int v21; // [esp+18h] [ebp-Ch]
  int v22; // [esp+1Ch] [ebp-8h]
  int v23; // [esp+20h] [ebp-4h]

  memset(v13, 0, 7);
  memset(&v14, -1, 7);
  v5 = numPlayers_199998;
  v23 = 0;
  v22 = 3753 * numPlayers_199998;
  while ( v5 > 0 )
  {
    --v5;
    v22 -= 3753;
    if ( v5 != a1 )
    {
      v21 = a2;
      if ( v5 != a2 )
      {
        v6 = v22 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v22 + (uint8_t*)players_197F98 + a1 + 1412) )
        {
          if ( *(_BYTE *)(v6 + v21 + 1412) && (a4 == -1 || *(_BYTE *)(v6 + a4 + 279) != 3) )
          {
            v7 = *(uint8_t *)(3753 * a1 + (uint8_t*)players_197F98 + v5 + 1575);
            v8 = (uint8_t)++v13[v7];
            ++v23;
            if ( Random_1247A0(v8) == 1 )
              *(&v14 + v7) = v5;
          }
        }
      }
    }
  }
  if ( v20 != -1 )
  {
    v9 = v20;
LABEL_25:
    *a3 = v9;
    return v23 > 0;
  }
  if ( v19 != -1 )
  {
    v9 = v19;
    goto LABEL_25;
  }
  if ( v18 != -1 )
  {
    v9 = v18;
    goto LABEL_25;
  }
  if ( v14 != -1 )
  {
    v9 = v14;
    goto LABEL_25;
  }
  if ( v15 != -1 )
  {
    v9 = v15;
    goto LABEL_25;
  }
  if ( v17 != -1 )
  {
    v9 = v17;
    goto LABEL_25;
  }
  if ( v16 != -1 )
  {
    v9 = v16;
    goto LABEL_25;
  }
  return v23 > 0;
#undef v14
#undef v15
#undef v16
#undef v17
#undef v18
#undef v19
#undef v20
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00100D19) --------------------------------------------------------
void sub_100D19(_BYTE *a1)
{
  int v2; // esi
  int v3 = 0; // eax
  int v4; // edi
  int v5; // eax
  int v6; // eax
  int v7; // esi
  int v8; // eax
  unsigned int v9; // ebx
  int v10; // eax
  int v11 = 0; // eax
  unsigned int v12; // ebx
  unsigned int v13; // ebx
  unsigned int v14; // edx
  int v15; // ecx
  int v16; // eax
  char v17; // bl
  int16_t v18; // dx
  int16_t v19; // ax
  _DWORD v20[8]; // [esp+0h] [ebp-64h] BYREF
  int v21; // [esp+20h] [ebp-44h]
  int v22; // [esp+24h] [ebp-40h]
  unsigned int v23; // [esp+28h] [ebp-3Ch]
  int v24; // [esp+2Ch] [ebp-38h]
  int v25; // [esp+30h] [ebp-34h]
  unsigned int v26; // [esp+34h] [ebp-30h]
  int v27; // [esp+38h] [ebp-2Ch]
  int v28; // [esp+3Ch] [ebp-28h]
  int v29; // [esp+40h] [ebp-24h]
  int v30; // [esp+44h] [ebp-20h]
  int v31; // [esp+48h] [ebp-1Ch]
  int v32; // [esp+4Ch] [ebp-18h]
  int v33; // [esp+50h] [ebp-14h]
  int v34; // [esp+54h] [ebp-10h]
  int v35; // [esp+58h] [ebp-Ch]
  int v36; // [esp+5Ch] [ebp-8h]
  int v37; // [esp+60h] [ebp-4h]

  if ( a1[36] || !difficulty_199CB0 )
    return;
  v33 = (int)((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v28 = numPlayers_199998;
  v2 = 0;
  v25 = 0;
  v30 = 0;
  v27 = 3753 * numPlayers_199998;
  while ( v28 > 0 )
  {
    v22 = (int16_t)--v28;
    LOWORD(v3) = sub_1026CF(v28, v33);
    v32 = v3;
    v2 += sub_1026CF(v33, v28);
    v27 -= 3753;
    sub_10278D(v33, v28, 0);
    if ( (int16_t)v32 > 0 && (int16_t)v33 != v28 )
    {
      if ( *(_BYTE *)(v27 + (uint8_t*)players_197F98 + 40) == 100 )
      {
        if ( (int16_t)v32 > v30 )
          v30 = (int16_t)v32;
      }
      else if ( (int16_t)v32 > v25 )
      {
        v25 = (int16_t)v32;
      }
    }
  }
  if ( v2 || *(int16_t *)(dword_1AA204 + 58 * ((int)((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753) + 10) <= 0 || stardate_192FD8 <= 35030 )
    goto LABEL_33;
  if ( difficulty_199CB0 == 4 )
  {
    if ( a1[40] )
      Random_1247A0(8u);
    if ( (char)a1[2216] > 0 )
      Random_1247A0(5u);
  }
  else if ( difficulty_199CB0 == 3 )
  {
    if ( (a1[40] || Random_1247A0(7u) != 1) && Random_1247A0(0x19u) != 1 && ((char)a1[2216] <= 0 || Random_1247A0(6u) != 1) )
      goto LABEL_33;
  }
  else if ( difficulty_199CB0 != 2 || (a1[40] || Random_1247A0(0xDu) != 1) && ((char)a1[2216] <= 0 || Random_1247A0(0xDu) != 1) )
  {
    goto LABEL_33;
  }
  v2 = 1;
LABEL_33:
  if ( v2 <= 0 )
    return;
  if ( word_1ACE78[2 * (int16_t)v33] < 0 )
    goto LABEL_41;
  if ( (uint8_t)difficulty_199CB0 <= 2u )
  {
    v5 = v30;
    if ( v30 <= v25 )
      v5 = v25;
    v4 = v5;
    if ( v2 >= v5 )
      goto LABEL_42;
    goto LABEL_41;
  }
  v4 = v30;
  if ( v2 < v30 )
LABEL_41:
    v4 = v2;
LABEL_42:
  if ( v4 > 63 )
    v4 = 63;
  sub_10278D(v33, v33, v4);
  if ( v4 < v2 )
  {
    v26 = 0;
    v6 = memset(v20, 0, sizeof(v20));
    LOWORD(v6) = numPlayers_199998;
    v7 = v2 - v4;
    v34 = v6;
    while ( (int16_t)v34 > 0 )
    {
      if ( (_WORD)--v34 != (_WORD)v33 )
      {
        v8 = (int16_t)v34 + (uint8_t*)players_197F98 + 3753 * (int16_t)v33;
        if ( *(_BYTE *)(v8 + 1412) )
        {
          if ( !*(_BYTE *)(v8 + 2054) )
          {
            v31 = 0;
            v9 = 0;
            v29 = sub_1026CF(v34, v34);
            do
            {
              v10 = (int16_t)v31 + (uint8_t*)players_197F98 + 3753 * (int16_t)v34;
              v24 = (int16_t)v31;
              if ( *(_BYTE *)(v10 + 279) == 3 )
              {
                if ( IsTechAvailable_E412B((int)a1, (int16_t)v31) )
                {
                  v10 = 13 * v24;
                  LOWORD(v10) = *(int16_t *)((char *)&word_17E07F + 13 * v24);
                  if ( (_WORD)v10 )
                  {
                    v10 = *(int *)((char *)&dword_17D916 + 23 * (int16_t)v10);
                    v9 += v10;
                  }
                }
              }
              ++v31;
            }
            while ( (int16_t)v31 < 204 );
            if ( v9 )
            {
              if ( v29 > 0 )
              {
                LOWORD(v10) = numPlayers_199998;
                v36 = 0;
                v37 = v10;
                while ( (int16_t)v37 > 0 )
                {
                  if ( (_WORD)--v37 != (_WORD)v34 )
                  {
                    LOWORD(v11) = sub_1026CF(v37, v34);
                    v36 += v11;
                  }
                }
                if ( (int16_t)v36 > 0 )
                  v9 = v9 * (v7 + (int16_t)v36) / v7;
                v23 = 4 * (int16_t)v34;
                v21 = word_1ACE7A[v23 / 2];
                v12 = v9 * (100 - v21) / 0x64;
                if ( word_1ACE7A[v23 / 2] >= 25 )
                  v12 = v12 * (125 - v21) / 0x64;
                v9 = v12 / v29;
              }
              if ( v7 > v29 )
                v9 *= v7 - v29;
              v13 = v9 + 1;
              v14 = v26;
              v20[(int16_t)v34] = v13;
              if ( v14 < v13 )
                v26 = v13;
            }
          }
        }
      }
    }
    v15 = (int16_t)v33;
    do
    {
      v16 = sub_FE96F((int)v20, numPlayers_199998);
      v35 = v16;
      if ( (int16_t)v16 == -1 )
      {
        if ( v4 + v7 >= 63 )
          v17 = 63;
        else
          v17 = v4 + v7;
        sub_10278D(v33, v33, v17);
        v7 = 0;
      }
      else
      {
        if ( v7 > 63 )
        {
          sub_10278D(v33, v16, 63);
          v7 -= 63;
        }
        else
        {
          sub_10278D(v33, v16, v7);
          v7 = 0;
        }
        if ( players_197F98[v15].personality == 3 && Random_1247A0(8u) == 1 )
        {
          v18 = v35;
          v19 = v15;
          sub_1027B5(v19, v18, 1);   /* 101178 mov ebx, eax (= 1) */
        }
        else
        {
          v18 = v35;
          v19 = v33;
          sub_1027B5(v19, v18, 0);   /* 101186 xor ebx, ebx */
        }
      }
    }
    while ( v7 > 0 );
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D916: using guessed type int dword_17D916;
// 17E07F: using guessed type int16_t word_17E07F;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA204: using guessed type int dword_1AA204;
// 1ACE78: using guessed type int16_t word_1ACE78[];
// 1ACE7A: using guessed type int16_t word_1ACE7A[];


//----- (0010119C) --------------------------------------------------------
char sub_10119C(int a1, int a2, int a3)
{
  int v4; // edi
  int v5; // esi
  signed int v6; // eax
  int v7; // edx
  int16_t v8; // dx
  int16_t v9; // cx
  int v10; // eax
  char v11; // al
  char v13; // [esp+0h] [ebp-38h] BYREF
  int16_t v14; // [esp+1h] [ebp-37h]
  char v15; // [esp+3h] [ebp-35h]
  int16_t v16; // [esp+4h] [ebp-34h]
  int16_t v17; // [esp+6h] [ebp-32h]
  int v18; // [esp+14h] [ebp-24h]
  signed int v19; // [esp+18h] [ebp-20h]
  int v20; // [esp+1Ch] [ebp-1Ch]
  int v21; // [esp+20h] [ebp-18h]
  unsigned int v22; // [esp+24h] [ebp-14h]
  unsigned int v23; // [esp+28h] [ebp-10h]
  int v24; // [esp+2Ch] [ebp-Ch] BYREF
  int v25; // [esp+30h] [ebp-8h]
  char v26; // [esp+34h] [ebp-4h]

  v18 = a2;
  v26 = a3;
  v4 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v22 = 0;
  v5 = -1;
  v25 = 0;
  v20 = ((uint8_t*)a2 - (uint8_t*)players_197F98) / 3753;
  do
  {
    LOBYTE(v6) = v18;
    if ( *(_BYTE *)((int16_t)v25 + v18 + 279) == 3 )
    {
      LOBYTE(v6) = IsTechAvailable_E412B(a1, (int16_t)v25);
      if ( (_BYTE)v6 )
      {
        v6 = *(int16_t *)((char *)&word_17E07F + 13 * (int16_t)v25);
        v19 = v6;
        if ( v6 )
        {
          v6 = *(uint8_t *)(a1 + 801);
          if ( v6 != v19 )
          {
            v7 = *(int *)((char *)&dword_17D916 + 23 * v19);
            if ( v7 > 0 )
            {
              v22 += v7;
              v6 = Random_1247A0(v22);
              if ( v6 <= v7 )
                v5 = (int16_t)v25;
            }
          }
        }
      }
    }
    ++v25;
  }
  while ( (int16_t)v25 < 204 );
  if ( v5 >= 0 )
  {
    v24 = v4;
    GivePlayerTech_E4204(a1, v5, v4);
    if ( v26 )
      sub_100BC5(v4, v20, &v24, v5);
    v8 = v24;
    v9 = ((int16_t)v24 != v4) + 1;
    v21 = (int16_t)v20;
    v23 = -Random_1247A0(0xFu);
    v10 = (int16_t)(v23 - Random_1247A0(5u));
    AddRelationEvent_4E3B5(v10, v8, v20, v9, 0, v5);
    v13 = 1;
    HIBYTE(v16) = v20;
    v11 = v24;
    v14 = v4;
    if ( (int16_t)v24 == v4 )
      v11 = -1;
    v15 = 0;
    LOBYTE(v16) = v11;
    v17 = v5;
    sub_FD846((int)&v13);
    v13 = 2;
    v14 = v20;
    v15 = 0;
    v16 = v24;
    v17 = v5;
    LOBYTE(v6) = sub_FD846((int)&v13);
  }
  return v6;
}
// 17D916: using guessed type int dword_17D916;
// 17E07F: using guessed type int16_t word_17E07F;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010130A) --------------------------------------------------------
int sub_10130A( int a1, int a2, int a3)
{
  int v4; // edi
  int v5; // ebx
  int v6; // ecx
  int v7; // edx
  signed int v8; // eax
  int result; // eax
  char v10; // al
  int v11; // edi
  int16_t v12; // [esp-8h] [ebp-44h]
  char v15; // [esp+8h] [ebp-34h] BYREF
  int16_t v16; // [esp+9h] [ebp-33h]
  char v17; // [esp+Bh] [ebp-31h]
  int16_t v18; // [esp+Ch] [ebp-30h]
  char v19; // [esp+Eh] [ebp-2Eh]
  char v20; // [esp+Fh] [ebp-2Dh]
  signed int v21; // [esp+1Ch] [ebp-20h]
  unsigned int v22; // [esp+20h] [ebp-1Ch]
  int v23; // [esp+24h] [ebp-18h]
  int v24; // [esp+28h] [ebp-14h]
  int v25; // [esp+2Ch] [ebp-10h]
  int v26; // [esp+30h] [ebp-Ch]
  unsigned int v27; // [esp+34h] [ebp-8h]
  unsigned int v28; // [esp+38h] [ebp-4h]

  v4 = -1;
  v22 = 0;
  v24 = 0;
  v26 = 0;
  v23 = -1;
  while ( 1 )
  {
    result = numColonies_199996;
    if ( numColonies_199996 <= v24 )
      break;
    v5 = v26 + (uint8_t*)colonies_192B18;
    if ( *(char *)(v26 + (uint8_t*)colonies_192B18) == a2 )
    {
      v6 = 0;
      v7 = 0;
      do
      {
        if ( v6 != 9 )
        {
          if ( *(_BYTE *)(v5 + 310) )
          {
            v8 = *(int *)((char *)&dword_17EB45 + v7);
            v22 += v8;
            v21 = v8;
            if ( (int)Random_1247A0(v22) <= v8 )
            {
              v4 = v24;
              v23 = v6;
            }
          }
        }
        ++v5;
        ++v6;
        v7 += 19;
      }
      while ( v6 < 49 );
    }
    v26 += 361;
    ++v24;
  }
  if ( v4 >= 0 )
  {
    RemoveColonyBuilding_145EA(v4, v23, v4);
    v12 = (uint16_t)colonies_192B18[v4].planet;
    v25 = a1;
    v28 = -Random_1247A0(0xFu);
    v27 = Random_1247A0(5u);
    AddRelationEvent_4E3B5((int16_t)(v28 - v27), a3, a2, (a3 != a1) + 3, v12, v23);
    v16 = a1;
    v15 = 1;
    HIBYTE(v18) = a2;
    if ( a3 == a1 )
      v10 = -1;
    else
      v10 = a3;
    v11 = 361 * v4;
    LOBYTE(v18) = v10;
    v17 = 1;
    v19 = *(_BYTE *)(v11 + (uint8_t*)colonies_192B18 + 2);
    v20 = v23;
    sub_FD846((int)&v15);
    v15 = 2;
    v16 = a2;
    v17 = 1;
    v18 = a3;
    v19 = *(_BYTE *)(v11 + (uint8_t*)colonies_192B18 + 2);
    v20 = v23;
    return sub_FD846((int)&v15);
  }
  return result;
}
// 17EB45: using guessed type int dword_17EB45;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


