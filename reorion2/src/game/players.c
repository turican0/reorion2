#include <stdarg.h>
#include "orion_common.h"

/* techs, players, star summaries (0xE412B - 0xE5CD4) */

//----- (000E412B) --------------------------------------------------------
char IsTechAvailable_E412B(int a1, unsigned int a2)
{
  _BOOL1 v2; // bl
  _BOOL1 v3; // zf

  v2 = *(_BYTE *)(a2 + a1 + 279) != 3;
  if ( *(_BYTE *)(a2 + a1 + 279) == 3 )
    return v2;
  if ( a2 < 0x34 )
  {
    if ( a2 < 0x20 || g_orion150 && a2 == 0x20 )   /* 1.50 E4164: jbe loc_E416F */
    {
      if ( a2 )
        goto LABEL_23;
    }
    else if ( a2 > 0x20 )
    {
      if ( a2 == 42 )
      {
        v3 = *(_BYTE *)(a1 + 2207) == 0;
        goto LABEL_17;
      }
      goto LABEL_23;
    }
    return 0;
  }
  if ( a2 <= 0x34 )
    return byte_199CAF;
  if ( a2 < 0x4D )
  {
    if ( a2 == 65 )
    {
      v3 = *(_BYTE *)(a1 + 2207) == 4;
      goto LABEL_17;
    }
LABEL_23:
    if ( byte_199CB4 && !byte_17E084[13 * a2] || (int)a2 >= 204 || *(int16_t *)((char *)&word_17E07F + 13 * a2) == -1 )
      return 0;
    return v2;
  }
  if ( a2 <= 0x4D )
  {
    v3 = *(_BYTE *)(a1 + 2207) == 6;
  }
  else
  {
    if ( a2 != 92 )
      goto LABEL_23;
    v3 = *(_BYTE *)(a1 + 2207) == 2;
  }
LABEL_17:
  if ( !v3 )
    return 0;
  return v2;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 199CAF: using guessed type char byte_199CAF;
// 199CB4: using guessed type char byte_199CB4;


//----- (000E41DB) --------------------------------------------------------
char sub_E41DB(unsigned int a1)
{
  if ( a1 < 0x1C )
    return a1 >= 0x16 && a1 <= 0x17;
  if ( a1 <= 0x1D )
    return 1;
  if ( a1 >= 0x37 )
    return a1 <= 0x37 || a1 == 57;
  return 0;
}


//----- (000E4204) --------------------------------------------------------
char GivePlayerTech_E4204(int a1, unsigned int a2, int a3)
{
  _BOOL1 v5; // zf
  _BYTE *i; // edx
  int j; // eax
  unsigned int v8; // edx
  int v9; // esi
  int v11; // [esp+0h] [ebp-8h]
  char v12; // [esp+4h] [ebp-4h]

  *(_BYTE *)(a1 + (int16_t)a2 + 279) = 3;
  *(_BYTE *)(a1 + 803) = 1;
  if ( a2 >= 0x5Cu )
  {
    if ( a2 <= 0x5Cu )
    {
      *(_BYTE *)(a1 + 2207) = 3;
      goto LABEL_29;
    }
    if ( a2 < 0xAAu )
    {
      v5 = a2 == 99;
LABEL_8:
      if ( !v5 )
        goto LABEL_28;
      goto LABEL_23;
    }
    if ( a2 <= 0xAAu )
    {
LABEL_23:
      for ( i = (_BYTE *)(113 * numStars_19999A + ((uint8_t*)stars_19306C)); (unsigned int)i > ((uint8_t*)stars_19306C); UpdateStarSummary_E5296(i) )
        i -= 113;
      goto LABEL_29;
    }
    if ( a2 >= 0xB0u )
    {
      if ( a2 > 0xB0u )
      {
        v5 = a2 == 180;
        goto LABEL_8;
      }
      goto LABEL_23;
    }
LABEL_28:
    sub_57112(((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753);
    UpdatePlayerDriveSpeeds_10038C();
    goto LABEL_29;
  }
  if ( a2 < 0x2Au )
  {
    if ( a2 != 24 )
      goto LABEL_28;
    if ( IsTechAvailable_E412B(a1, 0xEu) )
      GivePlayerTech_E4204(a1, 14, a2);
  }
  else
  {
    if ( a2 <= 0x2Au )
    {
      *(_BYTE *)(a1 + 2207) = 1;
      goto LABEL_29;
    }
    if ( a2 < 0x41u )
      goto LABEL_28;
    if ( a2 <= 0x41u )
    {
      *(_BYTE *)(a1 + 2207) = 5;
    }
    else
    {
      if ( a2 != 77 )
        goto LABEL_28;
      *(_BYTE *)(a1 + 2207) = 7;
    }
  }
LABEL_29:
  UpdatePlayerColonies_E2D72((int16_t)(((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753), a3);
  LOWORD(j) = *(uint8_t *)(a1 + 802);
  if ( a2 == (_WORD)j && (v8 = *(uint8_t *)(a1 + 801), *(_BYTE *)(a1 + v8 + 196) == 2) )
  {
    v12 = 1;
    if ( g_orion150 && (*(_BYTE *)(a1 + 2229) || *Hook150_Eseg(0x23F0DC)) )   /* 1.50 0E4351: sub_1E2876 */
    {
      if ( *(_BYTE *)(a1 + 2228) )
        sub_E408F(a1, v8);
      j = 1;
    }
    if ( g_orion150 ? (*(_BYTE *)(a1 + 2229) || *Hook150_Eseg(0x23F0DC) || (LOBYTE(j) = sub_E41DB(v8), (_BYTE)j))
                    : (*(_BYTE *)(a1 + 2229) || (LOBYTE(j) = sub_E41DB(v8), (_BYTE)j)) )
    {
      for ( j = 0; j != 8; j += 2 )
      {
        v11 = *(int16_t *)((char *)&word_17D90E + 23 * *(uint8_t *)(a1 + 801) + j);
        if ( (int16_t)a2 != v11 && *(_BYTE *)(a1 + v11 + 279) == 1 )
        {
          v12 = 0;
          *(_BYTE *)(a1 + 802) = v11;
        }
      }
    }
    if ( v12 && g_orion150 )   /* 1.50 0E43B9, 0E43BE: sub_1E4833 / 1E285E - a1[801] is kept */
    {
      if ( *(uint8_t *)(a1 + 801) )
        LOBYTE(j) = sub_E401D(a1, *(uint8_t *)(a1 + 801), 1);
      *(_BYTE *)(a1 + 48) = 1;
      if ( !*Hook150_Eseg(0x23F0DC) )
        *(_DWORD *)(a1 + 491) = 0;
    }
    else if ( v12 )
    {
      LOBYTE(j) = sub_E401D(a1, *(uint8_t *)(a1 + 801), 1);
      *(_BYTE *)(a1 + 801) = 0;
      *(_DWORD *)(a1 + 491) = 0;
    }
  }
  else
  {
    v9 = *(int16_t *)((char *)&word_17E07F + 13 * (int16_t)a2);
    if ( *(_BYTE *)(a1 + 2228) )
      LOBYTE(j) = sub_E408F(a1, *(int16_t *)((char *)&word_17E07F + 13 * (int16_t)a2));
    if ( *(_BYTE *)(a1 + v9 + 196) == 2 )
      LOBYTE(j) = sub_E401D(a1, v9, 1);
  }
  return j;
}
// 17D90E: using guessed type int16_t word_17D90E;
// 17E07F: using guessed type int16_t word_17E07F;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000E4410) --------------------------------------------------------
void sub_E4410(int a1, unsigned int a2, int a3, int a4)
{
  _BOOL1 v5; // al
  char v6; // bl
  int v7; // esi
  int v8; // edi
  int v9; // eax

  if ( (int)a2 < 75 )
    sub_E401D(a1, a2, 0);
  else
  {
    ++*(_BYTE *)(a1 + a2 + 465);
    if ( g_orion150 )   /* 1.50 0E4423: sub_1E40D2 */
      *(_BYTE *)(a1 + 803) = 1;
  }
  if ( (int)a2 >= 75 )
    return;
  v5 = *(_BYTE *)(a1 + 2229) || a3;
  v6 = 0;
  if ( a2 < 0x1C )
  {
    if ( a2 < 0x16 )
      goto LABEL_21;
    if ( a2 <= 0x16 )
      goto LABEL_19;
    if ( a2 != 23 )
      goto LABEL_21;
LABEL_20:
    v5 = 1;
    goto LABEL_21;
  }
  if ( a2 <= 0x1D )
    goto LABEL_20;
  if ( a2 >= 0x37 && (a2 <= 0x37 || a2 == 57) )
  {
LABEL_19:
    v6 = 1;
    goto LABEL_20;
  }
LABEL_21:
  if ( v5 )
  {
    v7 = 23 * a2;
    v8 = 23 * a2 + 8;
    do
    {
      v9 = *(int16_t *)((char *)&word_17D90E + v7);
      if ( v9 > 0 && *(_BYTE *)(a1 + v9 + 279) == 1 )
        GivePlayerTech_E4204(a1, v9, v8);
      v7 += 2;
    }
    while ( v7 != v8 );
    if ( v6 )
      sub_54FBF(((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753);
  }
  else
  {
    GivePlayerTech_E4204(a1, *(uint8_t *)(a1 + 802), a4);
  }
}
// 17D90E: using guessed type int16_t word_17D90E;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E44E0) --------------------------------------------------------
void sub_E44E0(int a1, int a2)
{
  signed int v3; // edx
  int v4; // eax

  v3 = *(uint8_t *)(a1 + 801);
  if ( g_orion150 && !v3 )   /* 1.50 0E44E5: sub_1E1DCD - the points are kept without a target */
    *(_DWORD *)(a1 + 491) += *(int16_t *)(a1 + 172);
  if ( *(_BYTE *)(a1 + 801) )
  {
    v4 = sub_E1EF4(a1);
    if ( !g_orion150 )   /* 1.50 E44F5: nop */
      *(_BYTE *)(a1 + 48) = 0;
    *(_DWORD *)(a1 + 491) += *(int16_t *)(a1 + 172);
    if ( v3 > 0 && (int)Random_1247A0(0x64u) <= v4 )
    {
      *(_BYTE *)(a1 + 48) = 1;
      if ( g_orion150 && *Hook150_Eseg(0x23F0DD) )   /* 1.50 0E4522: sub_1E28A8 - the rest is kept */
      {
        int rest = *(int32_t *)(a1 + 491) - 2 * GetResearchFieldCost_E1E96(a1, v3);

        *(_DWORD *)(a1 + 491) = rest < 0 ? 0 : rest;
      }
      else
      *(_DWORD *)(a1 + 491) = 0;
      sub_E4410(a1, v3, 0, a2);
    }
  }
}


//----- (000E4535) --------------------------------------------------------
void sub_E4535(int a1)
{
  int16_t v2; // cx
  int16_t v3; // si
  int16_t v4; // ax
  int16_t v5; // dx
  int16_t v6; // ax
  int16_t v7; // [esp+4h] [ebp-4h]

  v2 = 75;
  *(_DWORD *)(a1 + 548) = 0;
  while ( 1 )
  {
    --v2;
    v3 = 1;
    v7 = *(_BYTE *)(a1 + v2 + 196) == 3;
    v4 = 4;
    do
    {
      v5 = *(int16_t *)((char *)&word_17D90E + 23 * v2 + 2 * --v4);
      if ( v5 > 0 )
      {
        ++v3;
        if ( *(_BYTE *)(v5 + a1 + 279) == 3 )
          ++v7;
      }
    }
    while ( v4 > 0 );
    *(_DWORD *)(a1 + 548) += v7 * *(int *)((char *)&dword_17D916 + 23 * v2) / v3;
    if ( v2 <= 0 )
    {
      v6 = 75;
      while ( 1 )
      {
        if ( *(_BYTE *)(v6 + a1 + 465) )
          *(_DWORD *)(a1 + 548) += 10000 * (*(uint8_t *)(v6 + a1 + 465) - 1)
                                 + *(int *)((char *)&dword_17D916 + 23 * v6);
        if ( ++v6 >= 83 )
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
      }
    }
  }
}
// 17D90E: using guessed type int16_t word_17D90E;
// 17D916: using guessed type int dword_17D916;


//----- (000E45FF) --------------------------------------------------------
void sub_E45FF(int a1)
{
  int v2; // edi
  int v3; // eax
  int v4; // ebx
  char *v5; // ebx
  int v6; // ebx
  int v7; // eax
  int v8; // esi
  uint8_t* v9; // esi
  int16_t v10; // ax
  int v11; // esi
  int v12; // eax
  int v13; // ebx
  unsigned int v14; // eax
  int v15; // [esp+0h] [ebp-14h]
  int v16; // [esp+4h] [ebp-10h]
  int v17; // [esp+8h] [ebp-Ch]

  v2 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v3 = 361 * numColonies_199996;
  v4 = (uint8_t*)colonies_192B18;
  *(_BYTE *)(a1 + 36) = 1;
  v5 = (char *)(v3 + v4);
  while ( (unsigned int)v5 > (uint8_t*)colonies_192B18 )
  {
    v5 -= 361;
    if ( *v5 == (_WORD)v2 && v5[6] )
      DestroyColony_DCDAC(v5, -1);
  }
  v6 = 3953;
  while ( 1 )
  {
    v6 -= 59;
    v7 = v6 + leaders_1930DC;
    if ( *(char *)(v6 + leaders_1930DC + 58) == (_WORD)v2 )
    {
      *(_BYTE *)(v7 + 57) = -2;
      v8 = *(int16_t *)(v7 + 53);
      *(_BYTE *)(v7 + 55) = 0;
      if ( v8 != -1 )
      {
        if ( *(_BYTE *)(v7 + 35) )
          *(_BYTE *)(((uint8_t*)stars_19306C) + 113 * v8 + (int16_t)v2 + 66) = -1;
        else
          ships_197F9C[v8].officer = -1;
        *(_WORD *)(v6 + leaders_1930DC + 53) = -1;
      }
      *(_BYTE *)(v6 + leaders_1930DC + 58) = -1;
    }
    if ( !v6 )
    {
      v9 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
      while ( v9 > ((uint8_t*)ships_197F9C) )
      {
        v10 = *(char *)(v9 - 30);
        v9 -= 129;
        if ( v10 == (_WORD)v2 )
          DestroyShip_A163A((int)(v9 - ((uint8_t*)ships_197F9C)) / 129, v2);
      }
      UpdateStarDisplayOwners_8A4C4();
      v11 = numPlayers_199998;
      v15 = 2 * numPlayers_199998;
      v16 = 3753 * numPlayers_199998;
      while ( v11 > 0 )
      {
        v15 -= 2;
        v16 -= 3753;
        sub_10278D(v2, --v11, 0);
        if ( v11 != (int16_t)v2 )
          sub_1019F0(v11, v2);
        v17 = (uint8_t*)players_197F98;
        v12 = v16 + (uint8_t*)players_197F98;
        *(_BYTE *)((int16_t)v2 + v12 + 1575) = 0;
        *(_BYTE *)((int16_t)v2 + v12 + 1583) = 0;
        *(_BYTE *)((int16_t)v2 + v12 + 1591) = 0;
        v13 = v17 + 3753 * (int16_t)v2;
        *(_WORD *)(v12 + 2 * (int16_t)v2 + 1599) = 0;
        *(_BYTE *)(v11 + v13 + 1575) = 0;
        *(_BYTE *)(v11 + v13 + 1583) = 0;
        *(_BYTE *)(v11 + v13 + 1591) = 0;
        *(_WORD *)(v13 + v15 + 1599) = 0;
      }
      *(_WORD *)(a1 + 54) = 0;
      *(_WORD *)(a1 + 64) = 0;
      v14 = *(char *)(a1 + 516);
      *(_DWORD *)(a1 + 50) = 0;
      if ( v14 < 8 )
        *(_WORD *)(3753 * *(char *)(a1 + 516) + (uint8_t*)players_197F98 + 2 * (int16_t)v2 + 498) = stardate_192FD8;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FD8: using guessed type int stardate_192FD8;
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E481F) --------------------------------------------------------
int sub_E481F(char *a1, int a2, int a3)
{
  int v5; // esi
  int v6; // eax
  char *v7; // eax
  int v8; // eax
  char *v9; // edx
  int v10; // eax
  int v11; // edx
  int result; // eax

  v5 = *a1;
  if ( a1[319] )
    a1[319] = 0;
  a1[297] = 0;
  v6 = (uint8_t)a1[10];
  *a1 = a2;
  v7 = &a1[4 * v6 + 12];
  while ( v7 > a1 + 12 )
  {
    v7 -= 4;
    if ( *(_DWORD *)v7 << 25 >> 29 == v5 )
    {
      *v7 &= 0x8Fu;
      *(_DWORD *)v7 |= 16 * (a2 & 7);
    }
  }
  UpdateStarSummary_E5296((_BYTE *)(((uint8_t*)stars_19306C) + 113 * planets_1930D4[*((int16_t *)a1 + 1)].star));
  if ( a1[355] )
    sub_10041C(-1);
  UpdateColonyClimate_E1CED(a1);
  UpdateColonyRaces_EC97C(a1);
  ClearBuildQueue_B20A1((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
  v8 = 361 * (int16_t)((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
  v9 = (char *)(v8 + (uint8_t*)colonies_192B18);
  if ( !*(_BYTE *)(v8 + (uint8_t*)colonies_192B18 + 6) )
    RecalculateColonyFull_E1E84((char *)(v8 + (uint8_t*)colonies_192B18), a3);
  RecalcPlayerTotals_E2710(3753 * *v9 + (uint8_t*)players_197F98);
  v10 = 17 * *((int16_t *)a1 + 1);
  v11 = (uint8_t*)planets_1930D4;
  a1[220] = 0;
  result = ((uint8_t*)stars_19306C) + 113 * *(uint8_t *)(v11 + v10 + 2);
  *(_BYTE *)(result + 51) |= 1 << a2;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E493A) --------------------------------------------------------
int sub_E493A( int a1, int a2, int a3, int a4)
{
  int v5; // ecx
  int v6; // eax
  int v7; // eax
  char *v8; // eax
  int v9; // edx
  _BYTE *v10; // eax
  char v11; // bl
  int v12; // eax
  int v13; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v5 = 10;
  do
  {
    v6 = *(int16_t *)(v5 + ((uint8_t*)stars_19306C) + 113 * a1 + 72);
    v5 -= 2;
    if ( v6 != -1 )
    {
      v7 = planets_1930D4[v6].colony;
      if ( v7 != -1 )
      {
        v8 = (char *)((uint8_t*)colonies_192B18 + 361 * v7);
        if ( *v8 == a2 )
          sub_E481F(v8, a3, a4);
      }
    }
  }
  while ( v5 );
  v9 = 113 * a1;
  v10 = (_BYTE *)(v9 + ((uint8_t*)stars_19306C));
  v10[56] &= ~(1 << a2);
  v11 = 1 << a3;
  v10[56] |= v11;
  v10[51] |= v11;
  UpdateStarSummary_E5296(v10);
  v12 = v9 + ((uint8_t*)stars_19306C);
  *(_BYTE *)(v12 + 55) = -1;
  v13 = *(char *)(a2 + v12 + 66);
  if ( v13 != -1 )
  {
    UnassignLeader_944A3(v13, a4);
    *(_BYTE *)(a2 + v9 + ((uint8_t*)stars_19306C) + 66) = -1;
  }
  result = a2;
  *(_BYTE *)(((uint8_t*)stars_19306C) + 113 * a1 + a2 + 103) = -1;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E4A09) --------------------------------------------------------
char CanGiveStarSystem_E4A09(int a1, int a2, int a3)
{
  int v4; // eax
  char result; // al
  int v6; // ecx
  int v7; // eax
  char v8; // dl
  unsigned int v9; // eax
  int v10; // ebx
  char v11; // [esp+0h] [ebp-4h]

  v11 = a2;
  v4 = (int16_t)players_197F98[a2].homePlayerId;
  if ( v4 != -1 && planets_1930D4[v4].star == a1 )
    return 0;
  v6 = 113 * a1;
  v7 = v6 + ((uint8_t*)stars_19306C);
  if ( *(char *)(a3 + v6 + ((uint8_t*)stars_19306C) + 103) == a2 || *(char *)(a2 + v7 + 103) != -1 )
    return 0;
  result = IsStarInPlayerRange_FF666(v7, a3);
  if ( result )
  {
    v8 = 0;
    v9 = ((uint8_t*)stars_19306C) + 113 * numStars_19999A;
    while ( v9 > ((uint8_t*)stars_19306C) )
    {
      v10 = (int)*(uint8_t *)(v9 - 57) >> v11;
      v9 -= 113;
      if ( (v10 & 1) != 0 && v9 != v6 + ((uint8_t*)stars_19306C) )
        v8 = 1;
    }
    return v8;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000E4AB3) --------------------------------------------------------
void sub_E4AB3( int a1, int a2, int a3)
{
  int v5; // edx
  int v6; // eax
  int v7; // esi
  int v8; // edi
  int16_t i; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  *(_BYTE *)(a2 + ((uint8_t*)stars_19306C) + 113 * a1 + 103) = a3;
  v5 = numPlayers_199998;
  while ( v5 > 0 )
  {
    v6 = --v5 + 113 * a1 + ((uint8_t*)stars_19306C);
    if ( a2 == *(char *)(v6 + 103) )
      *(_BYTE *)(v6 + 103) = a3;
  }
  if ( *(char *)(a3 + 113 * a1 + ((uint8_t*)stars_19306C) + 103) != -1 )
  {
    v7 = numPlayers_199998;
    while ( v7 > 0 )
    {
      --v7;
      v8 = 113 * a1 + ((uint8_t*)stars_19306C);
      if ( a3 == *(char *)(v8 + v7 + 103) )
        *(_BYTE *)(v8 + v7 + 103) = *(_BYTE *)(*(char *)(v8 + v7 + 103) + v8 + 103);
    }
  }
  for ( i = numPlayers_199998; i > 0; --i )
    ;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE44DB je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E4B5F) --------------------------------------------------------
void sub_E4B5F_131( int a1, int a2)
{
  int v2; // esi
  int v3; // ecx
  unsigned int v4; // edx
  int16_t v5; // ax
  int v6; // eax
  int v7; // ebx
  int v8; // edi
  char *v9; // ebx
  int16_t v10; // ax
  int v11; // edi
  int v12; // ebx
  int v13; // ebx
  int v16; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = (uint8_t*)players_197F98 + 3753 * a1;
  v3 = 3753 * a2 + (uint8_t*)players_197F98;
  v4 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
  while ( v4 > ((uint8_t*)ships_197F9C) )
  {
    v5 = *(char *)(v4 - 30);
    v4 -= 129;
    if ( v5 == a1 )
    {
      *(_BYTE *)(v4 + 99) = a2;
      v6 = *(int16_t *)(v4 + 116);
      if ( v6 != -1 )
      {
        sub_933F2(v6);
        *(_WORD *)(v4 + 116) = -1;
      }
    }
  }
  v7 = g_orion150 ? 204 : 83;   /* 1.50 E4BCF: 0CCh */
  UpdateStarDisplayOwners_8A4C4();
  v8 = v2 + v7;
  while ( 1 )
  {
    --v8;
    --v7;
    if ( *(_BYTE *)(v8 + 279) == 3 && IsTechAvailable_E412B(v3, v7) )
      GivePlayerTech_E4204(v3, v7, v8);
    if ( v7 <= 0 )
    {
      v9 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
      while ( (unsigned int)v9 > (uint8_t*)colonies_192B18 )
      {
        v9 -= 361;
        if ( *v9 == a1 )
        {
          sub_E481F(v9, a2, v8);
          UpdateStarSummary_E5296((_BYTE *)(((uint8_t*)stars_19306C) + 113 * planets_1930D4[*((int16_t *)v9 + 1)].star));
        }
      }
      v16 = 0;
      v10 = sub_1026CF(a2, a2);
      v11 = numPlayers_199998;
      v12 = v10;
      while ( v11 > 0 )
        v16 += sub_1026CF(a1, --v11);
      v13 = v16 + v12;
      if ( v13 >= 63 )
        LOBYTE(v13) = 63;
      sub_10278D(a2, a2, v13);
      *(_WORD *)(v3 + 54) += *(_WORD *)(v2 + 54);
      *(_DWORD *)(v3 + 50) += *(_DWORD *)(v2 + 50);
      *(_BYTE *)(v2 + 3698) = -1;
      sub_E45FF(v2);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E4CD2) --------------------------------------------------------
_BOOL1 IsIndependentOf_E4CD2(int a1, int a2)
{
  return (int8_t)players_197F98[a2].unknown3680[18] != a1 && (int8_t)players_197F98[a1].unknown3680[18] == -1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E4D06) --------------------------------------------------------
void SubmitToPlayer_E4D06( int a1, int a2)
{
  int v2; // esi
  int v3; // ebx
  int v4; // esi
  int v5; // ebx
  int16_t i; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = numPlayers_199998;
  players_197F98[a1].unknown3680[18] = a2;
  v3 = 3753 * v2;
  while ( v3 > 0 )
  {
    v3 -= 3753;
    --v2;
    if ( a1 == *(char *)(v3 + (uint8_t*)players_197F98 + 3698) )
      *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 3698) = a2;
  }
  if ( (int8_t)players_197F98[a2].unknown3680[18] != -1 )
  {
    v4 = numPlayers_199998;
    v5 = 3753 * numPlayers_199998;
    while ( v5 > 0 )
    {
      v5 -= 3753;
      --v4;
      if ( a2 == *(char *)((uint8_t*)players_197F98 + v5 + 3698) )
        *(_BYTE *)((uint8_t*)players_197F98 + v5 + 3698) = players_197F98[*(char *)((uint8_t*)players_197F98 + v5 + 3698)].unknown3680[18];
    }
  }
  for ( i = numPlayers_199998; i > 0; --i )
    ;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDF513 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E4DC9) --------------------------------------------------------
void sub_E4DC9()
{
  int v0; // esi
  int v1; // edi
  int v2; // ecx
  int v3; // ebx
  int v4; // ecx
  int v5; // edi
  int v6; // edx

  v0 = numStars_19999A;
  v1 = 113 * numStars_19999A;
  while ( v0 > 0 )
  {
    v2 = numPlayers_199998;
    v1 -= 113;
    --v0;
    while ( v2 > 0 )
    {
      v3 = *(char *)(v2 + v1 + ((uint8_t*)stars_19306C) + 102);
      --v2;
      if ( v3 != -1 )
        sub_E493A(v0, v2, v3, v1);
    }
  }
  v4 = numPlayers_199998;
  v5 = 3753 * numPlayers_199998;
  while ( v4 > 0 )
  {
    v5 -= 3753;
    v6 = *(char *)(v5 + (uint8_t*)players_197F98 + 3698);
    --v4;
    if ( v6 != -1 )
      sub_E4B5F(v4, v6);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000E4E54) --------------------------------------------------------
int sub_E4E54()
{
  int v0; // esi
  int i; // ecx
  int v2; // esi
  int result; // eax

  v0 = numStars_19999A;
  for ( i = 113 * numStars_19999A; i > 0; memset(i + ((uint8_t*)stars_19306C) + 103, -1, numPlayers_199998) )
  {
    i -= 113;
    --v0;
  }
  v2 = numPlayers_199998;
  for ( result = 3753 * numPlayers_199998; result > 0; *(_BYTE *)((uint8_t*)players_197F98 + result + 3698) = -1 )
  {
    result -= 3753;
    --v2;
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000E4EB3) --------------------------------------------------------
char sub_E4EB3()
{
  char *v0; // eax
  unsigned int v1; // edx
  int v2; // edx
  int v3; // ecx
  int v4; // ebx
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  memset(v6, 0, sizeof(v6));
  v0 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
  while ( (unsigned int)v0 > (uint8_t*)colonies_192B18 )
  {
    v0 -= 361;
    v1 = *v0;
    if ( v1 < 8 && !v0[6] )
      v6[v1] = 1;
  }
  v2 = numPlayers_199998;
  v3 = 3753 * numPlayers_199998;
  while ( v2 > 0 )
  {
    v3 -= 3753;
    v4 = v3 + (uint8_t*)players_197F98;
    --v2;
    if ( !*(_BYTE *)(v3 + (uint8_t*)players_197F98 + 36) )
    {
      if ( !v6[v2] )
      {
        sub_E45FF(v3 + (uint8_t*)players_197F98);
        LOBYTE(v0) = sub_233AB(v2);
      }
      *(_BYTE *)(v4 + 516) = -1;
    }
  }
  return (char)v0;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E4F49) --------------------------------------------------------
void sub_E4F49(int16_t *a1)
{
  int v1; // ecx
  int16_t v2; // [esp-6h] [ebp-22h] BYREF
  /* wave 182: v3..v7 are one 18-byte record in the frame (ebp-1Ch) */
  _BYTE blkE4F49_v3[18];
#define v3 (*(int *)(blkE4F49_v3 + 0))
#define v4 (*(int *)(blkE4F49_v3 + 4))
#define v5 (*(int *)(blkE4F49_v3 + 8))
#define v6 (*(int *)(blkE4F49_v3 + 12))
#define v7 (*(int16_t *)(blkE4F49_v3 + 16))
  int v8; // [esp+14h] [ebp-8h]
  int v9; // [esp+18h] [ebp-4h]

  v8 = numPlayers_199998;
  v9 = 3753 * numPlayers_199998;
  while ( v8 > 0 )
  {
    v9 -= 3753;
    v1 = v9 + (uint8_t*)players_197F98;
    --v8;
    if ( !*(_BYTE *)(v9 + (uint8_t*)players_197F98 + 36) )
    {
      sub_EE0B0(v9 + (uint8_t*)players_197F98, (int)a1);
      *(_DWORD *)(v1 + 50) += *(int16_t *)(v1 + 178);
      RecalcPlayerTotals_E2710(v1);
      sub_E44E0(v1, (int)a1);
      sub_E4535(v1);
      if ( *(int16_t *)(v1 + 178) < 0 && *(int *)(v1 + 50) < 50 )
      {
        v3 = v4 = v5 = v6 = v7 = 0;   /* wave 184: was memset(&v3, 0, 18) - the 18-byte message is 5 separate locals here */
        LOBYTE(v3) = 4;
        HIWORD(v3) = *(_WORD *)(v1 + 50);
        LOWORD(v4) = *(_WORD *)(v1 + 178);
        a1 = &v2;
        AddTurnMessage_EF629(v3, v4, v5, v6, v7, v8);
      }
      if ( *(int16_t *)(v1 + 176) < 0 || *(int16_t *)(v1 + 56) < 0 )
        byte_1AB124[v8] = 1;
    }
  }
  if ( !g_orion150 )   /* 1.50 E5020: nop */
    sub_100828();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
#undef v3
#undef v4
#undef v5
#undef v6
#undef v7
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E502A) --------------------------------------------------------
int CountAlivePlayers_E502A()
{
  int v0; // edx
  unsigned int v1; // eax

  v0 = 0;
  v1 = (uint8_t*)players_197F98 + 3753 * numPlayers_199998;
  while ( v1 > (uint8_t*)players_197F98 )
  {
    v1 -= 3753;
    if ( !*(_BYTE *)(v1 + 36) )
      ++v0;
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E505E) --------------------------------------------------------
int CountAliveHumans_E505E()
{
  int v0; // edx
  unsigned int v1; // eax

  v0 = 0;
  v1 = 3753 * numPlayers_199998 + (uint8_t*)players_197F98;
  while ( v1 > (uint8_t*)players_197F98 )
  {
    v1 -= 3753;
    if ( !*(_BYTE *)(v1 + 36) && *(_BYTE *)(v1 + 40) == 100 )
      ++v0;
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E5097) --------------------------------------------------------
void UpdateStarBlockades_E5097()
{
  unsigned int v0; // esi
  unsigned int v1; // ecx
  unsigned int v2; // eax
  int v3; // edx
  int v4; // ebx
  int v5; // esi
  uint8_t v6; // cl
  uint8_t* v7; // esi
  unsigned int v8; // edi
  int16_t v9; // ax
  int16_t v10; // [esp-8h] [ebp-24h]
  int v11; // [esp+0h] [ebp-1Ch]
  int v12; // [esp+8h] [ebp-14h]
  int v13; // [esp+14h] [ebp-8h]

  v0 = 113 * numStars_19999A + ((uint8_t*)stars_19306C);
  v1 = v0 + 43;
  while ( v0 > ((uint8_t*)stars_19306C) )
  {
    v1 -= 113;
    *(_BYTE *)(v0 - 71) = 0;
    v0 -= 113;
    memset(v1, 0, 8);
  }
  v2 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  while ( v2 > ((uint8_t*)ships_197F9C) )
  {
    v2 -= 129;
    if ( !*(_BYTE *)(v2 + 100) && *(int16_t *)(v2 + 101) < 72 && !*(_BYTE *)(v2 + 17) )
    {
      v3 = ((uint8_t*)stars_19306C) + 113 * *(int16_t *)(v2 + 101);
      if ( *(char *)(v2 + 99) >= 8 )
      {
        *(_BYTE *)(v3 + 42) = *(_BYTE *)(v3 + 56);
      }
      else
      {
        v11 = *(char *)(v2 + 99);
        v4 = numPlayers_199998;
        v5 = numPlayers_199998 + v3;
        while ( v4 > 0 )
        {
          --v4;
          --v5;
          if ( v4 != v11 && (((int)*(uint8_t *)(v3 + 56) >> v4) & 1) != 0 )
          {
            v6 = *(_BYTE *)(3753 * v11 + (uint8_t*)players_197F98 + v4 + 1575);
            if ( v6 >= 4u && v6 <= 6u )
            {
              *(_BYTE *)(v3 + 42) |= 1 << v4;
              *(_BYTE *)(v5 + 43) |= 1 << v11;
            }
          }
        }
      }
    }
  }
  v7 = 113 * numStars_19999A + ((uint8_t*)stars_19306C);
  while ( v7 > ((uint8_t*)stars_19306C) )
  {
    v7 -= 113;
    if ( *(_BYTE *)(v7 + 42) )
    {
      v13 = numPlayers_199998;
      v8 = numPlayers_199998 + v7;
      while ( v13 > 0 )
      {
        --v13;
        --v8;
        if ( (((int)*(uint8_t *)(v7 + 42) >> v13) & 1) != 0 )
        {
          v12 = numPlayers_199998;
          while ( v12 > 0 )
          {
            if ( (((int)*(uint8_t *)(v8 + 43) >> --v12) & 1) != 0
              && (((int)*(uint8_t *)(v7 + 56) >> v12) & 1) == 0 )
            {
              v10 = (int)(v7 - ((uint8_t*)stars_19306C)) / 113;
              v9 = Random_1247A0(5u);
              AddRelationEvent_4E3B5((int16_t)-v9, v12, v13, 7, v10, 0);
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000E5275) --------------------------------------------------------
_BOOL1 sub_E5275(_BYTE *a1)
{
  return a1[350] || a1[318] || a1[351];
}


//----- (000E5296) --------------------------------------------------------
void UpdateStarSummary_E5296(_BYTE *a1)
{
  int16_t v1; // si
  int v2; // edx
  int v3; // edx
  char *v4; // edx
  char v5; // bl
  _BYTE *v6; // edx
  int16_t v7; // [esp+4h] [ebp-4h]

  a1[56] = 0;
  a1[57] = 0;
  a1[62] = 0;
  a1[61] = 0;
  a1[59] = 0;
  a1[60] = 0;
  a1[63] = 0;
  v1 = 5;
  a1[64] = 0;
  while ( 1 )
  {
    v2 = *(int16_t *)&a1[2 * --v1 + 74];
    if ( v2 != -1 )
    {
      v3 = planets_1930D4[v2].colony;
      if ( v3 != -1 )
      {
        v4 = (char *)((uint8_t*)colonies_192B18 + 361 * v3);
        v7 = *v4;
        v5 = 1 << v7;
        v6 = v4 + 310;
        a1[56] |= 1 << v7;
        if ( v6[45] )
          a1[57] |= v5;
        if ( v6[40] || v6[8] || v6[41] )
        {
          if ( players_197F98[v7].techs[180] == 3 )
            a1[59] |= v5;
          if ( players_197F98[v7].techs[176] == 3 )
            a1[60] |= v5;
        }
        if ( v6[3] )
          a1[63] |= v5;
        if ( v6[14] )
          a1[64] |= v5;
        if ( players_197F98[v7].techs[99] == 3 )
          a1[62] |= v5;
        if ( players_197F98[v7].techs[170] == 3 )
          a1[61] |= v5;
      }
    }
    if ( v1 <= 0 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E53CD) --------------------------------------------------------
int sub_E53CD(int a1)
{
  UpdateStarSummary_E5296((_BYTE *)(113 * planets_1930D4[*(int16_t *)(a1 + 2)].star + ((uint8_t*)stars_19306C)));
  if ( *(_BYTE *)(a1 + 355) )
    sub_10041C(-1);
  return nullsub_12();
}
// E5407: using guessed type int nullsub_12(void);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E5408) --------------------------------------------------------
void UpdateAllStarSummaries_E5408()
{
  _BYTE *i; // edx

  for ( i = (_BYTE *)(((uint8_t*)stars_19306C) + 113 * numStars_19999A); (unsigned int)i > ((uint8_t*)stars_19306C); UpdateStarSummary_E5296(i) )
    i -= 113;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000E5430) --------------------------------------------------------
uint8_t sub_E5430(_BYTE *a1, _BYTE *a2, _WORD *a3)
{
  uint8_t v4; // al
  int16_t v5; // ax
  uint8_t v6; // al
  uint8_t result; // al

  memset(a3, 0, 14);
  *a3 = (char)a1[2208];
  if ( g_orion150 || !a1[2230] )   /* 1.50 E5459: nop */
    a3[1] += *((uint8_t *)&word_DD4BA + (uint8_t)a2[8]);
  v4 = a2[6];
  if ( !v4 )
  {
    if ( a1[2217] )
      goto LABEL_13;
LABEL_8:
    a3[3] = -25;
    goto LABEL_13;
  }
  if ( v4 <= 1u )
  {
    if ( !a1[2217] )
      goto LABEL_13;
    goto LABEL_8;
  }
  if ( v4 == 2 && !a1[2218] )
    a3[3] = -50;
LABEL_13:
  v5 = (uint8_t)a2[11];
  a3[4] = g_orion150 ? v5 : 2 * v5;   /* 1.50 E54AE: nop */
  /* without the add 1.50 E54B5 tests the zero flag left by the cmp of a2[6] above */
  if ( (g_orion150 ? (v4 <= 1u ? !a1[2217] : v4 == 2 && !a1[2218]) : !(2 * v5)) && a1[308] == 3 )
    a3[4] = g_orion150 ? a3[4] + *Hook150_Eseg(0x23CDDD) : 2;   /* 1.50 0E54C0: sub_1E2C69 */
  if ( (int16_t)a3[4] > 0 )
  {
    a3[4] += (char)a1[2209];
    if ( !a1[2219] )
      goto LABEL_26;
    v6 = a2[8];
    if ( v6 < 5u )
    {
      if ( v6 != 4 )
        goto LABEL_26;
      if ( g_orion150 && *Hook150_Eseg(0x23F0A2) == 1 )   /* 1.50 0E54E9: sub_1E445F - byte_17D822 */
      {
        a3[4] += (g_orion150 ? 1 : 2) * ((uint8_t)byte_17D81C[6] - (uint8_t)byte_17D81C[(uint8_t)a2[8]]);
        goto LABEL_26;
      }
    }
    else
    {
      if ( v6 <= 5u )
        goto LABEL_25;
      if ( v6 > 6u )
      {
        if ( v6 != 8 )
        {
LABEL_26:
          if ( (int16_t)a3[4] <= 0 )
            a3[4] = 1;
          goto LABEL_28;
        }
LABEL_25:
        a3[4] += (g_orion150 ? 1 : 2) * ((uint8_t)byte_17D825 - (uint8_t)byte_17D81C[(uint8_t)a2[8]]);   /* 1.50 E5533: nop */
        goto LABEL_26;
      }
    }
    a3[4] += (g_orion150 ? 1 : 2) * ((uint8_t)byte_17D824 - (uint8_t)byte_17D81C[(uint8_t)a2[8]]);   /* 1.50 E5513: nop */
    goto LABEL_26;
  }
LABEL_28:
  a3[5] = (uint8_t)byte_DD4B5[(uint8_t)a2[10]];
  if ( a1[387] == 3 )
    a3[5] += g_orion150 ? *Hook150_Eseg(0x23CDCE) : 1;   /* 1.50 0E555D: sub_1E2DA5 */
  a3[5] += (char)a1[2210];
  if ( (int16_t)a3[5] <= 0 )
    a3[5] = 1;
  a3[6] = 3;
  a3[6] += (char)a1[2211];
  if ( a1[363] == 3 )
    a3[6] += g_orion150 ? *Hook150_Eseg(0x23CDD8) : 1;   /* 1.50 0E5595: sub_1E2CDF */
  result = a2[15];
  if ( result >= 0xAu )
  {
    if ( result <= 0xAu )
    {
      a3[6] += 2;
    }
    else if ( result == 11 )
    {
      a3[6] += 5;
    }
  }
  return result;
}
// DD4BA: using guessed type int16_t;
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D824: using guessed type char byte_17D824;
// 17D825: using guessed type char byte_17D825;


//----- (000E55BE) --------------------------------------------------------
void sub_E55BE(char *a1, int16_t *a2)
{
  char *v3; // edx
  int v4; // esi
  int v5; // edi
  unsigned int v6; // esi
  char *i; // eax
  int v8; // eax
  char *v9; // edx
  int16_t v10; // ax
  _WORD *j; // ecx
  _WORD *v12; // ecx
  int v13; // ecx
  int v14; // eax
  uint8_t v15; // bl
  int v16; // ecx
  int v17; // eax
  int v18; // edx
  int v19; // edx
  int v20; // esi

  v3 = a1 + 12;
  v4 = (uint8_t)a1[10];
  ServiceAudioTick_FE8BE((int)a1, (int)(a1 + 12), (int)a1, a2);
  v5 = (int)v3;
  v6 = (unsigned int)&v3[4 * v4];
  for ( i = &v3[4 * (uint8_t)a1[10]]; v3 < i; i[1] |= 1u )
  {
    i -= 4;
    *(_WORD *)i &= 0xFE7Fu;
  }
  v8 = 113 * planets_1930D4[*((int16_t *)a1 + 1)].star + ((uint8_t*)stars_19306C);
  *(_BYTE *)(v8 + 53) |= 1 << *a1;
  RecalculateColony_E1D59(a1);
  v9 = a1;
  v10 = *a1;
  for ( j = (_WORD *)v5; ; j += 2 )
  {
    sub_DF8F0(v10, v9, v5);
    if ( (unsigned int)j >= v6 || (uint8_t)a1[240] <= *(int16_t *)(a1 + 233) )
      break;
    *j &= 0xFE7Fu;
    v9 = a1;
    *(_BYTE *)j |= 0x80u;
    RecalculateColony_E1D59(a1);
    v10 = *a1;
  }
  if ( a1[221] )
  {
    while ( (unsigned int)j < v6 && (uint8_t)a1[239] > *(int16_t *)(a1 + 231) )
    {
      *j &= 0xFE7Fu;
      RecalculateColony_E1D59(a1);
      j += 2;
      sub_DF8F0(*a1, a1, v5);
    }
  }
  while ( (unsigned int)j < v6 && *(_WORD *)(a1 + 233) < *(_WORD *)(a1 + 235) )
  {
    *j &= 0xFE7Fu;
    *(_BYTE *)j |= 0x80u;
    RecalculateColony_E1D59(a1);
    j += 2;
    sub_DF8F0(*a1, a1, v5);
  }
  if ( *(_WORD *)(a1 + 235) <= *(_WORD *)(a1 + 233) )
  {
    v12 = j - 2;
    *v12 &= 0xFE7Fu;
    *((_BYTE *)v12 + 1) |= 1u;
    RecalculateColony_E1D59(a1);
    sub_DF8F0(*a1, a1, v5);
  }
  v13 = planets_1930D4[*((int16_t *)a1 + 1)].star;
  v14 = 113 * v13 + ((uint8_t*)stars_19306C);
  v15 = *(_BYTE *)(v14 + 40);
  if ( v15 < 6u )
  {
    if ( v15 >= 2u && v15 <= 3u )
      *(_BYTE *)(v14 + 40) = 0;
  }
  else if ( v15 <= 7u )
  {
    v16 = 113 * v13;
    *(_BYTE *)(v14 + 40) = 0;
    v17 = 10;
    do
    {
      v18 = *(int16_t *)(v16 + ((uint8_t*)stars_19306C) + v17 + 72);
      v17 -= 2;
      if ( v18 != -1 )
        planets_1930D4[v18].special = 0;
    }
    while ( v17 );
  }
  else if ( v15 < 9u )
  {
    v19 = 67;
    v20 = 3953;
    do
    {
      v20 -= 59;
      --v19;
      if ( *(_BYTE *)(v20 + leaders_1930DC + 57) == 5 && *(int16_t *)(v20 + leaders_1930DC + 53) == v13 )
        sub_933F2(v19);
    }
    while ( v19 > 0 );
    stars_19306C[v13].special = 0;
  }
  else if ( v15 == 10 )
  {
    *(_BYTE *)(v14 + 112) = 1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F98 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;


//----- (000E57D0) --------------------------------------------------------
void sub_E57D0(int a1)
{
  int v2; // eax
  int i; // ebx

  v2 = 0;
  for ( i = 0; *(char *)((uint8_t*)colonies_192B18 + i) != a1; i += 361 )
    ++v2;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE4F45 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000E57F4) --------------------------------------------------------
char sub_E57F4(int a1)
{
  unsigned int v2; // eax

  v2 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  do
  {
    if ( v2 <= ((uint8_t*)ships_197F9C) )
      return 0;
    v2 -= 129;
  }
  while ( *(char *)(v2 + 99) < 8 || *(int16_t *)(v2 + 101) != a1 );
  return 1;
}
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000E5832) --------------------------------------------------------
void sub_E5832(int a1, int a2, int a3, int16_t *a4)
{
  int v4 = 0; // eax
  char *i; // ebx
  int v6 = 0; // eax
  unsigned int v7; // ebx
  unsigned int v8; // esi
  int j; // eax
  int v10; // ebx
  int64_t v11; // rax
  uint8_t* v12; // ebx
  uint8_t v13; // al
  uint8_t v14; // al
  int v15; // ebx
  int16_t v16; // cx
  int v17; // ebx
  int v18; // edx
  int v19; // ecx
  int16_t v20; // [esp+4h] [ebp-18h]
  int v21; // [esp+8h] [ebp-14h]
  int v22; // [esp+Ch] [ebp-10h]
  int v23; // [esp+10h] [ebp-Ch]
  int v24; // [esp+14h] [ebp-8h]

  LOWORD(v4) = sub_EB192(a1);
  ServiceAudioTick_FE8BE(0, a2, a3, a4);
  v22 = 30000;
  for ( i = (char *)((uint8_t*)colonies_192B18 + 361 * numColonies_199996); (unsigned int)i > (uint8_t*)colonies_192B18; sub_E55BE(i, a4) )
    i -= 361;
  LOWORD(v6) = UpdatePlayerDriveSpeeds_10038C();
  RecalculateAllColonies_E2B31(0, (int)a4);
  v7 = (uint8_t*)players_197F98 + 3753 * numPlayers_199998;
  while ( v7 > (uint8_t*)players_197F98 )
  {
    v7 -= 3753;
    stars_19306C[planets_1930D4[*(int16_t *)(v7 + 41)].star].colonizePlayer = (int)((uint8_t*)v7 - (uint8_t*)players_197F98) / 3753;
    if ( *(int16_t *)(v7 + 58) < v22 )
      v22 = *(int16_t *)(v7 + 58);
  }
  if ( byte_199CB5 == 2 )
  {
    v8 = 3753 * numPlayers_199998 + (uint8_t*)players_197F98;
    j = (v22 - 2) / 2;
    v24 = j;
    while ( v8 > (uint8_t*)players_197F98 )
    {
      v8 -= 3753;
      v23 = (int)((uint8_t*)v8 - (uint8_t*)players_197F98) / 3753;
      ServiceAudioTick_FE8BE(v23, (int)((uint8_t*)v8 - (uint8_t*)players_197F98) % 3753, 3753, a4);
      v10 = ((uint8_t*)stars_19306C);
      stars_19306C[planets_1930D4[*(int16_t *)(v8 + 41)].star].colonizePlayer = v23;
      v11 = 400 * (*(char *)(v8 + 2212) + 2);
      *(_DWORD *)(v8 + 50) = (int)(v11 - (__CFSHL__(HIDWORD(v11), 2) + 4 * HIDWORD(v11))) >> 2;
      v12 = 113 * numStars_19999A + v10;
      while ( v12 > ((uint8_t*)stars_19306C) )
      {
        v13 = *(_BYTE *)(v12 - 73);
        v12 -= 113;
        if ( v13 < 7u || v13 > 8u )
        {
          if ( IsStarInPlayerRange_FF666(v12, v23) )
          {
            v14 = *(_BYTE *)(v12 + 40);
            *(_BYTE *)(v12 + 51) |= 1 << v23;
            if ( v14 >= 2u && v14 <= 3u && !sub_E57F4((int)(v12 - ((uint8_t*)stars_19306C)) / 113) )
              *(_BYTE *)(v12 + 40) = 0;
          }
        }
      }
      v15 = 10;
      if ( *(int16_t *)(v8 + 56) < 0 )
        v15 = 10 - *(int16_t *)(v8 + 56);
      if ( *(int16_t *)(v8 + 176) < 0 )
        v15 -= *(int16_t *)(v8 + 176);
      *(_WORD *)(v8 + 54) = 5 * ((v15 + 4) / 5);
      v16 = 0;
      v17 = (uint8_t*)colonies_192B18;
      v21 = (int)((uint8_t*)v8 - (uint8_t*)players_197F98) / 3753;
      for ( j = 0; ; j += 361 )
      {
        v18 = *(char *)((uint8_t*)colonies_192B18 + j);
        if ( v18 == (int)((uint8_t*)v8 - (uint8_t*)players_197F98) / 3753 )
          break;
        ++v16;
      }
      v20 = v16;
      v19 = (v22 - 2) / 2;
      a4 = (int16_t *)v22;
      if ( v24 >= 0 )
      {
        if ( v24 >= 4 )
        {
          if ( *(_BYTE *)(v8 + 465) == 3 )
            v19 = 4;
          else
            v19 = 3;
        }
      }
      else
      {
        v19 = 0;
      }
      do
      {
        ServiceAudioTick_FE8BE(j, v18, v17, a4);
        if ( a4 )
        {
          if ( (int)a4 - 1 < v19 )
            v19 = (int)a4 - 1;
          v17 = v20;
          ships_197F9C[numShips_199994].owner = (int)((uint8_t*)v8 - (uint8_t*)players_197F98) / 3753;
          v18 = (int16_t)v19;
          sub_57112(v21);
          sub_AF7B4((int16_t)v21, v19, v20);
          j = v19 + 1;
          a4 = (int16_t *)((char *)a4 - v19 - 1);
        }
      }
      while ( a4 );
    }
    RecalculateAllColonies_E2B31(j, (int)a4);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB5: using guessed type char byte_199CB5;


//----- (000E5AE7) --------------------------------------------------------
int sub_E5AE7(_BYTE *a1)
{
  if ( a1[333] )
    return 3;
  if ( a1[334] )
    return 2;
  return a1[338] != 0;
}


//----- (000E5B17) --------------------------------------------------------
int sub_E5B17( int a1)
{
  int v2; // ecx
  char *v3; // ebx

  v2 = 0;
  v3 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
  while ( (unsigned int)v3 > (uint8_t*)colonies_192B18 )
  {
    v3 -= 361;
    if ( *v3 == a1 && !v3[6] )
      v2 += (int16_t)sub_E0C1D(v3, a1);
  }
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000E5B69) --------------------------------------------------------
int GetPopulationAtStar_E5B69( int a1, int a2)
{
  int v4; // ebx
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = 10;
  v5 = 0;
  while ( 1 )
  {
    v4 -= 2;
    v6 = *(int16_t *)(v4 + ((uint8_t*)stars_19306C) + 113 * a2 + 74);
    if ( v6 != -1 )
    {
      v7 = planets_1930D4[v6].colony;
      if ( v7 != -1 )
      {
        v8 = 361 * v7 + (uint8_t*)colonies_192B18;
        if ( (int16_t)a1 == *(char *)v8 )
          v5 += *(uint8_t *)(v8 + 10);   /* E5BC6: only ax is used by the callers */
      }
    }
    if ( !v4 )
      return (int16_t)v5;   /* wave 184: E5BD1 mov eax, edx */
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E5BD8) --------------------------------------------------------
int sub_E5BD8(int a1, int a2)
{
  return *(uint8_t *)(a1 + 1) - *(uint8_t *)(a2 + 1);
}


//----- (000E5BE3) --------------------------------------------------------
/* wave 184: rewritten from asm E5BE3-E5CD3 (moved-ebp frame: enter 0E0h; push eax/ebx;
   sub ebp, 82h). a1 = eax player, a2 = edx, a3 = ebx (1 = take from the best half).
   Picks a star from sub_E5CD4's list by the player's colonies there (random). */
int sub_E5BE3(int a1, int a2, int a3)
{
  int16_t v62 = (int16_t)a1;  // [ebp-62h] push eax
  int16_t v66 = (int16_t)a3;  // [ebp-66h] push ebx
  uint8_t v_list[80];         // [ebp+32h] stars from sub_E5CD4
  uint8_t v_pairs[94];        // [ebp-5Eh] (star, score) pairs
  int v_n, v_i, v_k, v_idx;
  int v_star, v_pl, v_col;
  char *v_c;

  v_n = (int16_t)sub_E5CD4(v62, (int16_t)a2, (int)(intptr_t)v_list);
  if ( !v_n )
    return -1;   /* E5C08 */
  for ( v_i = v_n; v_i > 0; )   /* E5C18 */
  {
    v_star = v_list[v_i - 1];
    --v_i;
    v_pairs[2 * v_i] = (uint8_t)v_star;
    v_pairs[2 * v_i + 1] = 0;
    for ( v_k = 10; v_k > 0; )   /* E5C38: the five planet slots, +4Ah */
    {
      v_k -= 2;
      v_pl = *(int16_t *)(intptr_t)(((uint8_t*)stars_19306C) + 113 * v_star + v_k + 74);
      if ( v_pl == -1 )
        continue;
      v_col = *(int16_t *)(intptr_t)((uint8_t*)planets_1930D4 + 17 * v_pl);
      if ( v_col == -1 )
        continue;
      v_c = (char *)(intptr_t)(((uint8_t*)colonies_192B18) + 361 * v_col);
      if ( (int16_t)*v_c == v62 )
        v_pairs[2 * v_i + 1] += (uint8_t)v_c[10];
    }
  }
  qsort(v_pairs, v_n, 2, sub_E5BD8);   /* E5C9C */
  if ( v66 )
    v_idx = v_n - Random_1247A0((v_n + 1) / 2);   /* E5CB0 */
  else
    v_idx = Random_1247A0((v_n + 1) / 2) - 1;
  return v_pairs[2 * v_idx];
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E5CD4) --------------------------------------------------------
int sub_E5CD4( int a1, int a2, int a3)
{
  int v3; // edi
  uint8_t* v4; // esi
  int v5; // eax
  unsigned int v6; // edx
  char v7; // bl
  int v8; // eax
  int v9; // eax
  char *v10; // eax
  int v15; // [esp+14h] [ebp-Ch]
  int16_t v16; // [esp+18h] [ebp-8h]
  int16_t v17; // [esp+1Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_18 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v17 = *(_WORD *)((uint8_t*)players_197F98 + 3753 * a2 + 804);
  v16 = 0;
  v3 = 0;
  v4 = 113 * numStars_19999A + ((uint8_t*)stars_19306C);
  while ( v4 > ((uint8_t*)stars_19306C) )
  {
    v5 = (int)*(uint8_t *)(v4 - 57) >> a1;
    v4 -= 113;
    if ( (v5 & 1) != 0 )
    {
      ++v16;
      if ( IsStarWithinRange_FF5F8(v4, a2, v17) )
      {
        v15 = 5;
        v6 = v4 + 10;
        v7 = 0;
        do
        {
          --v15;
          v8 = *(int16_t *)(v6 + 72);
          v6 -= 2;
          if ( v8 != -1 )
          {
            v9 = planets_1930D4[v8].colony;
            if ( v9 != -1 )
            {
              v10 = (char *)(361 * v9 + (uint8_t*)colonies_192B18);
              if ( *v10 == a1 )
              {
                if ( v10[319] )
                  v7 = 1;
              }
            }
          }
        }
        while ( v15 > 0 && !v7 );
        if ( !v7 )
        {
          if ( a3 )
            *(_BYTE *)(a3 + (int16_t)v3) = (int)(v4 - ((uint8_t*)stars_19306C)) / 113;
          ++v3;
        }
      }
    }
  }
  if ( v16 == 1 )
    return 0;
  return v3;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;


