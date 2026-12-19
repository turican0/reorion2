#include <stdarg.h>
#include "orion_common.h"

/* relations and treaties (0x4D141 - 0x54D4D) */

//----- (0004D141) --------------------------------------------------------
void sub_4D141()
{
  int16_t i; // bx
  int16_t j; // cx

  if ( word_199182 < 1 )
    word_199182 = 1;
  for ( i = 0; i < 5; ++i )
  {
    for ( j = 0; j < word_19917A[i]; ++j )
    {
      sub_4D10E(numCombatUnits_1998C0, i);
      ++numCombatUnits_1998C0;
    }
  }
  sub_4D18E();
}
// 19917A: using guessed type int16_t word_19917A[4];
// 199182: using guessed type int16_t word_199182;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004D18E) --------------------------------------------------------
void sub_4D18E()
{
  char *v0; // edi
  char *v1; // esi
  int v2; // ebx
  int16_t v3; // ax
  int16_t v4; // ax
  int16_t v5; // ax
  int16_t v6; // di
  int v7; // ebx
  int v8; // edx
  int v9; // eax
  int16_t v10; // bx
  _BYTE *v11; // eax
  int v12; // ebx
  int v13; // ebx
  int16_t v14; // si
  int16_t v15; // bx
  int v16; // edx
  int v17; // eax
  int v18; // eax
  int v19; // edx
  int v20; // eax
  int16_t v21; // si
  int v22; // ebx
  int16_t v23; // bx
  int v24; // edx
  int v25; // eax
  int v26; // eax
  int v27; // edx
  int v28; // eax
  int16_t v29; // si
  int v30; // ebx
  int v31; // eax
  int v32; // esi
  int v33; // eax
  int v34; // ebx
  char v35; // dl
  int v36; // eax
  int v37; // edi
  int16_t v38; // [esp+4h] [ebp-4h]
  int16_t v39; // [esp+4h] [ebp-4h]
  int16_t v40; // [esp+4h] [ebp-4h]
  int16_t v41; // [esp+4h] [ebp-4h]

  v0 = (char *)(313 * numCombatUnits_1998C0 + combatUnits_192864);
  v0[50] = 5;
  v1 = (char *)off_18015A;
  v0[51] = 6;
  strcpy(v0, v1);
  v2 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
  v3 = word_180146 + word_180146 * *(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v2 + 51)) / 100;
  *(_WORD *)(v2 + 170) = v3;
  *(_WORD *)(v2 + 170) = 3 * v3;
  v4 = word_180144 + word_180144 * *(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v2 + 51)) / 100;
  *(_WORD *)(v2 + 194) = v4;
  *(_WORD *)(v2 + 194) = 3 * v4;
  v5 = (int16_t)((5 * word_180140 - (__CFSHL__((5 * word_180140) >> 31, 2) + 4 * ((5 * word_180140) >> 31))) >> 2) / 2;
  if ( g_orion150 )   /* 1.50 4D24A: word 23CD52 / 2 */
    v5 = *(uint16_t *)Hook150_Eseg(0x23CD52) >> 1;
  *(_BYTE *)(v2 + 37) = g_orion150 ? 8 : 4;   /* 1.50 4D256 */
  *(_WORD *)(v2 + 196) = 5;
  *(_WORD *)(v2 + 30) = -1;
  *(_BYTE *)(v2 + 49) = 0;
  *(_BYTE *)(v2 + 38) = 0;
  *(_BYTE *)(v2 + 36) = 0;
  v6 = v5;
  LOBYTE(v5) = combatDefender_19988E;
  *(_BYTE *)(v2 + 32) = combatDefender_19988E;
  *(_BYTE *)(v2 + 312) = v5;
  v7 = 0;
  do
  {
    v8 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
    v9 = (int16_t)v7;
    *(_BYTE *)(v8 + (int16_t)v7++ + 76) = 0;
    *(_BYTE *)(v8 + v9 + 178) = 0;
  }
  while ( (int16_t)v7 < 5 );
  SetBit_127712(v8 + 76, 5u);
  SetBit_127712(313 * numCombatUnits_1998C0 + combatUnits_192864 + 76, 7u);
  SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x18u);
  SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x1Au);
  SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0xEu);
  SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x1Bu);
  SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x1Du);
  v10 = 0;
  SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x20u);
  do
  {
    v11 = (_BYTE *)(11 * v10++ + combatUnits_192864 + 313 * numCombatUnits_1998C0 + 82);
    MemClear_127776(v11, 0xBu);
  }
  while ( v10 < 8 );
  v12 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
  *(_WORD *)(v12 + 82) = 11;
  *(_BYTE *)(v12 + 90) = 1;
  *(_WORD *)(v12 + 88) = -1;
  *(_BYTE *)(v12 + 85) = 15;
  *(_WORD *)(v12 + 86) = 2;
  v38 = v6 / 2 / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v12 + 82), 1, 1, 0, 2);
  if ( v38 > 99 )
    LOBYTE(v38) = 99;
  v13 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
  *(_BYTE *)(v13 + 84) = v38;
  v14 = 1;
  *(_BYTE *)(v13 + 91) = v38;
  v13 += 11;
  *(_WORD *)(v13 + 82) = 4;
  *(_BYTE *)(v13 + 90) = 1;
  *(_WORD *)(v13 + 88) = -1;
  *(_BYTE *)(v13 + 85) = 15;
  *(_WORD *)(v13 + 86) = 0;
  v39 = ((int)(v6 - (__CFSHL__((uint64_t)v6 >> 32, 2) + 4 * ((uint64_t)v6 >> 32))) >> 2)
      / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v13 + 82), 1, 1, 0, 0);
  if ( v39 > 198 )
    v39 = 198;
  while ( 1 )
  {
    v15 = v14 + 1;
    if ( v39 <= 99 )
      break;
    v16 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
    v17 = 11 * v14;
    *(_BYTE *)(v16 + v17 + 84) = 99;
    *(_BYTE *)(v16 + v17 + 91) = 99;
    v18 = 11 * v15;
    *(_WORD *)(v16 + v18 + 82) = 4;
    *(_BYTE *)(v16 + v18 + 90) = 1;
    *(_WORD *)(v16 + v18 + 88) = -1;
    v39 -= 99;
    *(_BYTE *)(v16 + v18 + 85) = 15;
    ++v14;
    *(_WORD *)(v16 + v18 + 86) = 0;
  }
  v19 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
  v20 = 11 * v14;
  v21 = v14 + 1;
  *(_BYTE *)(v19 + v20 + 84) = v39;
  *(_BYTE *)(v19 + v20 + 91) = v39;
  v22 = v19 + 11 * v15;
  *(_WORD *)(v22 + 82) = 4;
  *(_BYTE *)(v22 + 90) = 1;
  *(_WORD *)(v22 + 88) = -1;
  *(_BYTE *)(v22 + 85) = 15;
  *(_WORD *)(v22 + 86) = 4;
  v40 = ((int)(v6 - (__CFSHL__((uint64_t)v6 >> 32, 2) + 4 * ((uint64_t)v6 >> 32))) >> 2)
      / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v22 + 82), 1, 1, 0, 4);
  if ( v40 > 198 )
    v40 = 198;
  while ( 1 )
  {
    v23 = v21 + 1;
    if ( v40 <= 99 )
      break;
    v24 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
    v25 = 11 * v21;
    *(_BYTE *)(v24 + v25 + 84) = 99;
    *(_BYTE *)(v24 + v25 + 91) = 99;
    v26 = 11 * v23;
    *(_WORD *)(v24 + v26 + 82) = 4;
    *(_BYTE *)(v24 + v26 + 90) = 1;
    *(_WORD *)(v24 + v26 + 88) = -1;
    v40 -= 99;
    *(_BYTE *)(v24 + v26 + 85) = 15;
    ++v21;
    *(_WORD *)(v24 + v26 + 86) = 4;
  }
  v27 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
  v28 = 11 * v21;
  v29 = v21 + 1;
  *(_BYTE *)(v27 + v28 + 84) = v40;
  *(_BYTE *)(v27 + v28 + 91) = v40;
  v30 = v27 + 11 * v23;
  *(_WORD *)(v30 + 82) = 4;
  *(_BYTE *)(v30 + 90) = 1;
  *(_WORD *)(v30 + 88) = -1;
  *(_BYTE *)(v30 + 85) = 15;
  *(_WORD *)(v30 + 86) = 2;
  v41 = v6 / 2 / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v30 + 82), 1, 1, 0, 2);
  if ( v41 > 99 )
    LOBYTE(v41) = 99;
  v31 = 313 * numCombatUnits_1998C0 + combatUnits_192864 + 11 * v29;
  *(_BYTE *)(v31 + 84) = v41;
  v32 = 0;
  *(_BYTE *)(v31 + 91) = v41;
  do
  {
    v33 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
    v34 = (int16_t)v32++;
    *(_BYTE *)(v34 + v33 + 184) = 1;
  }
  while ( (int16_t)v32 < 8 );
  *(_BYTE *)(v33 + 172) = 3;
  *(_WORD *)(v33 + 173) = 66;
  *(_WORD *)(v33 + 59) = 0;
  *(_WORD *)(v33 + 192) = 0;
  v35 = byte_180142;
  *(_BYTE *)(v33 + 75) = 0;
  *(_BYTE *)(v33 + 175) = v35;
  CalcDesignCombatStats_36470(v33);
  *(_WORD *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 39) = 0;
  if ( g_orion150 )   /* 1.50 04D739: sub_1E145B */
    *(_BYTE *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 37) = *Hook150_Eseg(0x23F09F) ? 5 : 4;
  v36 = 0;
  do
  {
    v37 = (int16_t)v36++;
    *(_WORD *)(313 * numCombatUnits_1998C0 + combatUnits_192864 + 2 * v37 + 41) = *(_WORD *)(313 * numCombatUnits_1998C0 + combatUnits_192864 + 39);
  }
  while ( (int16_t)v36 < 4 );
  ++numCombatUnits_1998C0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// 17F642: using guessed type int16_t word_17F642;
// 180140: using guessed type int16_t word_180140;
// 180142: using guessed type char byte_180142;
// 180144: using guessed type int16_t word_180144;
// 180146: using guessed type int16_t word_180146;
// 18015A: using guessed type _UNKNOWN *off_18015A;
// 192864: using guessed type int combatUnits_192864;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004D78E) --------------------------------------------------------
int sub_4D78E( int a1)
{
  int16_t i; // di
  int v2; // ebx
  char v3; // dl
  int v4; // edx
  int v5; // eax
  int v6; // edx
  int result; // eax
  int16_t v8; // dx
  type_player *v9; // ecx
  int16_t v10; // [esp+14h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v10 = 0;
    while ( v10 < numPlayers_199998 )
    {
      v2 = (uint8_t*)players_197F98 + 3753 * i;
      v3 = byte_180ED4[28 * *(uint8_t *)(v2 + 37) + 2 * players_197F98[v10].picture];
      *(_BYTE *)(v2 + v10 + 1575) = 0;
      *(_BYTE *)(v2 + v10 + 1583) = 0;
      *(_BYTE *)(v2 + v10 + 1591) = 0;
      *(_BYTE *)(v2 + v10 + 1559) = v3;
      *(_BYTE *)(v2 + v10 + 1567) = v3;
      v4 = v10;
      *(_BYTE *)(v2 + v10 + 1551) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1631) = 0;
      *(_BYTE *)(v2 + v10 + 1615) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1647) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1663) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1679) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1695) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1711) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1727) = 0;
      *(_BYTE *)(v2 + v10 + 1551) = 0;
      *(_BYTE *)(v2 + v10 + 1743) = 0;
      *(_BYTE *)(v2 + v10 + 1751) = 0;
      *(_BYTE *)(v2 + v10 + 1823) = 0;
      *(_BYTE *)(v2 + v10 + 2030) = 0;
      *(_BYTE *)(v2 + v10 + 2038) = -1;
      *(_BYTE *)(v2 + v10 + 2191) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1996) = 0;
      *(_BYTE *)(v2 + v10 + 2012) = 0;
      *(_BYTE *)(v2 + v10 + 2020) = -1;
      *(_BYTE *)(v2 + v10 + 1839) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1599) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1775) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1791) = 0;
      *(_BYTE *)(v2 + v10 + 1807) = 0;
      *(_BYTE *)(v2 + v10 + 1815) = 0;
      *(_BYTE *)(v2 + v10 + 1831) = 0;
      *(_BYTE *)(v2 + v10 + 1871) = 0;
      *(_BYTE *)(v2 + v10 + 1623) = 0;
      *(_BYTE *)(v2 + v10 + 1879) = 0;
      *(_BYTE *)(v2 + v10 + 1887) = 0;
      *(_BYTE *)(v2 + v10 + 1895) = 0;
      *(_BYTE *)(v2 + v10 + 1903) = 0;
      *(_WORD *)(v2 + 2 * v10 + 1911) = 0;
      *(_BYTE *)(v2 + v10 + 1927) = 0;
      *(_WORD *)(v2 + 2 * v10++ + 2103) = -1;
      *(_BYTE *)(v2 + v4 + 2199) = -1;
      *(_BYTE *)(v2 + 2070) = 0;
      sub_27507(i, v4);
    }
    v5 = 3753 * i;
    v6 = (uint8_t*)players_197F98;
    *(_BYTE *)((uint8_t*)players_197F98 + v5 + 3697) = -1;
    *(_BYTE *)(v6 + v5 + 1995) = -1;
    *(_WORD *)(v6 + v5 + 1991) = -1;
    *(_BYTE *)(v6 + v5 + 1993) = 0;
    *(_WORD *)(v6 + v5 + 3699) = 0;
  }
  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    if ( players_197F98[(int16_t)result].objective != 100 )
    {
      v8 = result;
      while ( ++v8 < numPlayers_199998 )
      {
        if ( players_197F98[v8].objective == 100 )
        {
          switch ( players_197F98[(int16_t)result].personality )
          {
            case 0:
              a1 = -3;
              break;
            case 1:
              a1 = -2;
              break;
            case 2:
            case 3:
              a1 = 0;
              break;
            case 4:
              a1 = 2;
              break;
            case 5:
              a1 = 5;
              break;
            default:
              break;
          }
          v9 = players_197F98;
          *(_WORD *)(2 * v8 + (uint8_t*)players_197F98 + 3753 * (int16_t)result + 2087) = a1;
          *(_WORD *)(3753 * v8 + ((int)(intptr_t)v9) + 2 * (int16_t)result + 2087) = a1;
        }
      }
    }
  }
  word_19A0E2 = 0;
  word_19A0E0 = -1;
  nextCouncilStardate_19A0E4 = 25;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19A0E0: using guessed type int16_t word_19A0E0;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19A0E4: using guessed type int16_t nextCouncilStardate_19A0E4;


//----- (0004DAB2) --------------------------------------------------------
void sub_4DAB2()
{
  int16_t i; // dx
  int16_t j; // bx
  int v2; // esi
  int v3; // eax
  char v4; // cl
  int16_t k; // dx
  type_player *v6; // eax
  int16_t m; // dx
  int16_t n; // bx
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int16_t ii; // bx
  type_player *v14; // eax
  int16_t jj; // bx
  int16_t kk; // dx
  type_player *v17; // eax
  int v18; // eax
  int v19; // eax
  int16_t mm; // si
  int16_t nn; // bx
  int v22; // eax
  type_player *v23; // [esp+0h] [ebp-8h]

  sub_52602();
  sub_277CF();
  sub_1FEF5();
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = 3753 * i + (uint8_t*)players_197F98;
      v3 = j;
      v4 = *(_BYTE *)(v2 + j + 1575);
      *(_BYTE *)(v2 + v3 + 1871) = v4;
    }
  }
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    v6 = &players_197F98[k];
    if ( v6->surplusFood < 0 )
      ++*(_WORD *)(((int)(intptr_t)v6) + 2028);
    else
      *(_WORD *)(((int)(intptr_t)v6) + 2028) = 0;
  }
  for ( m = 0; m < numPlayers_199998; ++m )
  {
    for ( n = 0; n < numPlayers_199998; ++n )
    {
      v9 = 3753 * m + (uint8_t*)players_197F98 + 2 * n;
      *(_WORD *)(v9 + 1679) += 10;
      *(_WORD *)(v9 + 1695) += 10;
      *(_WORD *)(v9 + 1711) += 10;
      *(_WORD *)(v9 + 1727) += 10;
      if ( *(int16_t *)(v9 + 1679) > 0 )
        *(_WORD *)(v9 + 1679) = 0;
      v10 = 3753 * m + (uint8_t*)players_197F98 + 2 * n;
      if ( *(int16_t *)(v10 + 1695) > 0 )
        *(_WORD *)(v10 + 1695) = 0;
      v11 = 3753 * m + (uint8_t*)players_197F98 + 2 * n;
      if ( *(int16_t *)(v11 + 1711) > 0 )
        *(_WORD *)(v11 + 1711) = 0;
      v12 = 2 * n + (uint8_t*)players_197F98 + 3753 * m;
      if ( *(int16_t *)(v12 + 1727) > 0 )
        *(_WORD *)(v12 + 1727) = 0;
    }
  }
  for ( ii = 0; ii < numPlayers_199998; ++ii )
  {
    v14 = &players_197F98[ii];
    if ( v14->unknown1599[471] )
      --v14->unknown1599[471];
  }
  for ( jj = 0; jj < numPlayers_199998; ++jj )
  {
    for ( kk = 0; kk < numPlayers_199998; ++kk )
    {
      v17 = &players_197F98[jj];
      if ( v17->objective != 100
        && players_197F98[kk].objective == 100
        && *(_BYTE *)(kk + ((int)(intptr_t)v17) + 1412) )
      {
        v18 = 2 * kk + ((int)(intptr_t)v17);
        if ( *(int16_t *)(v18 + 2071) < 250 )
          ++*(_WORD *)(v18 + 2071);
        v19 = kk + 3753 * jj + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v19 + 2191) < 0xFAu )
          ++*(_BYTE *)(v19 + 2191);
      }
    }
  }
  for ( mm = 0; mm < numPlayers_199998; ++mm )
  {
    for ( nn = 0; nn < numPlayers_199998; ++nn )
    {
      v23 = players_197F98;
      v22 = nn + 3753 * mm + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v22 + 1575) == 3 && 3753 * mm + (uint8_t*)players_197F98 == -1839 )
      {
        *(_BYTE *)(v22 + 1575) = 0;
        *(_BYTE *)(mm + ((int)(intptr_t)v23) + 3753 * nn + 1575) = 0;
        sub_EF81F(mm, nn);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0004DD6B) --------------------------------------------------------
void sub_4DD6B()
{
  int i; // edi
  int v1; // esi
  int v2; // eax
  int v3; // eax
  int v4; // edx
  int16_t v5; // ax
  int v6; // eax
  int v7; // edx
  int16_t v8; // ax
  int v9; // eax
  int v10; // edx
  int16_t v11; // ax
  int16_t v12; // ax
  int v13; // edx
  int16_t v14; // ax
  int v15; // edx
  int16_t v16; // ax
  int v17; // eax
  int v18; // eax
  int j; // edi
  int v20; // esi
  int v21; // eax
  int v22; // eax
  int v23; // edi
  int v24; // esi
  int v25; // ebx
  signed int v26; // ecx
  int64_t v27; // rax
  int v28; // edx
  int v29; // eax
  int v30; // ecx
  int v31; // edx
  int v32; // eax
  int v33; // eax
  type_player *v34; // edx
  int v35; // eax
  int v36; // edi
  int v37; // eax
  int v38; // esi
  int v39; // edx
  int k; // edi
  int v41; // esi
  int v42; // edx
  int v43; // eax
  int v44; // eax
  int v45; // edi
  int v46; // edx
  int v47; // esi
  int v48; // eax
  int v49; // ebx
  int v50; // [esp+8h] [ebp-34h]
  int v51; // [esp+Ch] [ebp-30h]
  int v52; // [esp+10h] [ebp-2Ch]
  int v53; // [esp+14h] [ebp-28h]
  int v54; // [esp+18h] [ebp-24h] BYREF
  unsigned int v55; // [esp+1Ch] [ebp-20h]
  int v56; // [esp+20h] [ebp-1Ch] BYREF
  int v57; // [esp+24h] [ebp-18h] BYREF
  int v58; // [esp+28h] [ebp-14h]
  type_player *v59; // [esp+2Ch] [ebp-10h]
  int v60; // [esp+30h] [ebp-Ch]
  int v61; // [esp+34h] [ebp-8h]
  int v62; // [esp+38h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = i + 1;
    v61 = 3753 * i;
    v50 = 2 * (i + 1);
    v62 = 3753 * (i + 1);
    while ( v1 < numPlayers_199998 )
    {
      if ( *(_BYTE *)((uint8_t*)players_197F98 + v61 + 40) != 100 || *(_BYTE *)((uint8_t*)players_197F98 + v62 + 40) != 100 )
      {
        if ( Random_1247A0(2u) == 1 )
        {
          v2 = v1 + v61 + (uint8_t*)players_197F98;
          if ( *(char *)(v2 + 1559) < -50 && *(char *)(v2 + 1839) > 0 )
            AddRelationEvent_4E3B5(1, i, v1, 0, 0, 0);
        }
        v3 = v1 + v61 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v3 + 1575) == 1 )
        {
          v4 = 100 - *(char *)(v3 + 1559);
          if ( (int)Random_1247A0(0x64u) <= v4 )
          {
            v5 = Random_1247A0(3u);
            AddRelationEvent_4E3B5(v5, i, v1, 0, 0, 0);
          }
        }
        v6 = v1 + v61 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v6 + 1583) == 1 )
        {
          v7 = 100 - *(char *)(v6 + 1559);
          if ( (int)Random_1247A0(0x64u) <= v7 )
          {
            v8 = Random_1247A0(3u);
            AddRelationEvent_4E3B5(v8, i, v1, 12, 0, 0);
          }
        }
        v9 = v1 + v61 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v9 + 1591) == 1 )
        {
          v10 = 100 - *(char *)(v9 + 1559);
          if ( (int)Random_1247A0(0x64u) <= v10 )
          {
            v11 = Random_1247A0(3u);
            AddRelationEvent_4E3B5(v11, i, v1, 13, 0, 0);
          }
        }
        if ( *(_BYTE *)(v1 + v61 + (uint8_t*)players_197F98 + 1575) == 2 )
        {
          v12 = Random_1247A0(5u);
          AddRelationEvent_4E3B5(v12, i, v1, 0, 0, 0);
        }
        if ( *(_WORD *)(v61 + (uint8_t*)players_197F98 + v50 + 1599) == 1 )
        {
          v13 = 100 - *(char *)(v61 + (uint8_t*)players_197F98 + v1 + 1559);
          if ( (int)Random_1247A0(0x64u) <= v13 )
          {
            v14 = Random_1247A0(3u);
            AddRelationEvent_4E3B5(v14, i, v1, 14, 0, 0);
          }
        }
        if ( *(_WORD *)(v61 + (uint8_t*)players_197F98 + v50 + 1599) == 2 )
        {
          v15 = 100 - *(char *)(v61 + (uint8_t*)players_197F98 + v1 + 1559);
          if ( (int)Random_1247A0(0x64u) <= v15 )
          {
            v16 = Random_1247A0(8u);
            AddRelationEvent_4E3B5(v16, i, v1, 14, 0, 0);
          }
        }
        v17 = v1 + v61 + (uint8_t*)players_197F98;
        if ( *(char *)(v17 + 1559) > 100 )
          *(_BYTE *)(v17 + 1559) = 100;
        v18 = i + v62 + (uint8_t*)players_197F98;
        if ( *(char *)(v18 + 1559) > 100 )
          *(_BYTE *)(v18 + 1559) = 100;
      }
      v50 += 2;
      v62 += 3753;
      ++v1;
    }
  }
  for ( j = 0; j < numPlayers_199998; ++j )
  {
    v20 = 0;
    v51 = 0;
    v58 = 3753 * j;
    while ( v20 < numPlayers_199998 )
    {
      if ( *(_BYTE *)((uint8_t*)players_197F98 + v58 + 40) == 100
        && *(_BYTE *)(v51 + (uint8_t*)players_197F98 + 40) != 100
        && *(_BYTE *)(v20 + (uint8_t*)players_197F98 + v58 + 1575) != 2 )
      {
        v57 = -1;
        sub_DBCC8(j, v20, (int)&v57, &v56, &v54);
        if ( v54 != -1 )
        {
          v21 = planets_1930D4[v54].colony;
          if ( v21 != -1 )
          {
            v22 = 361 * v21;
            if ( v57 != -1 && *(uint8_t *)((uint8_t*)colonies_192B18 + v22 + 10) > 4u && v56 > 100 )
              AddRelationEvent_4E3B5(
                (int16_t)-(int16_t)(*(uint8_t *)((uint8_t*)colonies_192B18 + v22 + 10) - 4 + v56 / 50),
                j,
                v20,
                5,
                v57,
                0);
          }
        }
      }
      v51 += 3753;
      ++v20;
    }
  }
  v23 = 0;
LABEL_72:
  if ( v23 >= numPlayers_199998 )
  {
    v36 = 0;
    v37 = 0;
    while ( v36 < numPlayers_199998 )
    {
      v38 = 0;
      v39 = 0;
      while ( v38 < numPlayers_199998 )
      {
        if ( v36 == v38 )
        {
          *(_BYTE *)(v38 + v37 + (uint8_t*)players_197F98 + 1559) = 0;
        }
        else
        {
          v59 = players_197F98;
          *(_BYTE *)(v38 + v37 + (uint8_t*)players_197F98 + 1559) = *(_BYTE *)(v36 + v39 + (uint8_t*)players_197F98 + 1559);
        }
        v39 += 3753;
        ++v38;
      }
      v37 += 3753;
      ++v36;
    }
    for ( k = 0; k < numPlayers_199998; ++k )
    {
      v41 = 0;
      v42 = 3753 * k;
      while ( v41 < numPlayers_199998 )
      {
        v43 = v41 + v42 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v43 + 2054) )
          --*(_BYTE *)(v43 + 2054);
        v44 = v41 + v42 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v44 + 2062) )
          --*(_BYTE *)(v44 + 2062);
        ++v41;
      }
    }
    if ( word_19A0E2 == 3 )
    {
      v45 = 0;
      v46 = 0;
      while ( v45 < numPlayers_199998 )
      {
        v47 = 0;
        v60 = 0;
        while ( v47 < numPlayers_199998 )
        {
          if ( v45 != v47 )
          {
            v48 = (uint8_t*)players_197F98 + v46;
            v49 = v60 + (uint8_t*)players_197F98;
            *(_BYTE *)(v47 + v48 + 1575) = 6;
            *(_BYTE *)(v45 + v49 + 1575) = 6;
            *(_BYTE *)(v47 + v48 + 1559) = -100;
            *(_BYTE *)(v45 + v49 + 1559) = -100;
          }
          v60 += 3753;
          ++v47;
        }
        v46 += 3753;
        ++v45;
      }
    }
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
  }
  v24 = 0;
  v52 = 0;
  v53 = 0;
  v25 = 3753 * v23;
  while ( 1 )
  {
    if ( v24 >= numPlayers_199998 )
    {
      ++v23;
      goto LABEL_72;
    }
    v26 = Random_1247A0(0x69u);
    v27 = *(char *)(v24 + v25 + (uint8_t*)players_197F98 + 1559);
    if ( v26 > (int)((HIDWORD(v27) ^ v27) - HIDWORD(v27)) && Random_1247A0(4u) == 1 )
      v55 = Random_1247A0(2u) - 1;
    else
      v55 = 0;
    if ( v24 != v23 )
    {
      v28 = v25 + (uint8_t*)players_197F98;
      if ( !*(_WORD *)(v25 + (uint8_t*)players_197F98 + v52 + 1847) )
        break;
    }
LABEL_66:
    v34 = players_197F98;
    v35 = v24 + (uint8_t*)players_197F98 + v25;
    if ( *(char *)(v35 + 1575) >= 4 && *(char *)(v35 + 1559) > -90 )
    {
      *(_BYTE *)(v35 + 1559) = -90;
      *(_BYTE *)(v23 + ((int)(intptr_t)v34) + v53 + 1559) = -90;
    }
    v52 += 2;
    v53 += 3753;
    ++v24;
  }
  v29 = v28 + v24;
  v30 = *(char *)(v28 + v24 + 1559);
  v31 = *(char *)(v28 + v24 + 1567);
  if ( v31 <= v30 )
  {
    *(_BYTE *)(v29 + 1559) -= v55;
    if ( v31 > *(char *)(v29 + 1559) )
LABEL_61:
      *(_BYTE *)(v29 + 1559) = v31;
  }
  else
  {
    *(_BYTE *)(v29 + 1559) += v55;
    if ( v31 < *(char *)(v29 + 1559) )
      goto LABEL_61;
  }
  v32 = v24 + v25 + (uint8_t*)players_197F98;
  if ( *(char *)(v32 + 1559) < -100 )
    *(_BYTE *)(v32 + 1559) = -100;
  v33 = v24 + v25 + (uint8_t*)players_197F98;
  if ( *(char *)(v33 + 1559) > 100 )
    *(_BYTE *)(v33 + 1559) = 100;
  goto LABEL_66;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (0004E3B5) --------------------------------------------------------
char AddRelationEvent_4E3B5(int a1, int a2, int a3, int a4, int a5, int a6)
{
  type_player *v8; // ebx
  int v9; // ebx
  int v10; // ebx
  int16_t v11; // dx
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int v16; // eax
  type_player *v17; // ecx
  int v18; // ebx
  int v19; // edx
  int v20; // eax
  int v21; // eax
  type_player *v22; // eax
  int v23; // ebx
  int v24; // ecx
  int v25; // eax
  int v26; // ebx
  int v27; // edx
  int v28; // eax
  int v29; // eax
  int v30; // eax
  int16_t v32; // [esp+0h] [ebp-20h]
  int16_t v33; // [esp+0h] [ebp-20h]
  int v34; // [esp+14h] [ebp-Ch]
  char v35; // [esp+18h] [ebp-8h]
  int16_t v36; // [esp+1Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v32 = a1;   /* wave 181: v32 saved by the prologue (push eax) */
  v35 = a4;
  if ( a2 >= 8 )
    return a1;
  if ( a3 >= 8 )
    return a1;
  if ( a2 > numPlayers_199998 )
    return a1;
  if ( a3 > numPlayers_199998 )
    return a1;
  if ( a2 == a3 )
    return a1;
  if ( !(_WORD)a1 )
    return a1;
  v34 = a3;
  a1 = (uint8_t*)players_197F98 + 3753 * a3;
  if ( *(_BYTE *)(a1 + 40) == 100 )
    return a1;
  v8 = &players_197F98[a2];
  if ( v8->eliminated == 1 )
    return a1;
  if ( *(_BYTE *)(a1 + 36) == 1 )
    return a1;
  v9 = v34 + ((int)(intptr_t)v8);
  if ( !*(_BYTE *)(v9 + 1412) || !*(_BYTE *)(a2 + a1 + 1412) || *(_BYTE *)(v9 + 1575) == 6 )
    return a1;
  if ( a4 == 10 )
    sub_4EA03(v32, a2, v34, a5, a6);
  if ( v32 == -10000 )
  {
    a1 = 3753 * a2;
    if ( *(_BYTE *)((uint8_t*)players_197F98 + a1 + 40) == 100 && a4 > 0 )
    {
      v10 = 3753 * a3 + (uint8_t*)players_197F98;
      a1 = v10 + 2 * a2;
      *(_WORD *)(a1 + 1631) = 10000;
      *(_BYTE *)(v10 + a2 + 1615) = a4;
      *(_WORD *)(a1 + 1647) = a6;
      *(_WORD *)(a1 + 1663) = a5;
    }
    return a1;
  }
  v11 = 2 * v32;
  if ( v32 <= 0 )
  {
    v14 = a2 + 3753 * a3 + (uint8_t*)players_197F98;
    if ( *(char *)(v14 + 1559) > 0 )
    {
LABEL_23:
      v33 = v11;
      goto LABEL_30;
    }
    v13 = *(char *)(v14 + 1559) / -25 + 1;
    if ( !(_WORD)v13 )
      LOWORD(v13) = 1;
  }
  else
  {
    v12 = a2 + (uint8_t*)players_197F98 + 3753 * a3;
    if ( *(char *)(v12 + 1559) < 0 )
    {
      v33 = 2 * v32;
      if ( *(char *)(v12 + 1559) + v11 <= 10 )
        goto LABEL_30;
      v11 = 10 - *(char *)(v12 + 1559);
      goto LABEL_23;
    }
    v13 = *(char *)(v12 + 1559) / 25 + 1;
    if ( !(_WORD)v13 )
      LOWORD(v13) = 1;
  }
  v33 = v32 / (int16_t)v13;
LABEL_30:
  if ( players_197F98[a3].personality == 4 && v33 < 0 )
    v33 *= 2;
  if ( !players_197F98[a3].personality && v33 < 0 )
    v33 = 3 * v33 / 2;
  if ( !players_197F98[a3].personality && v33 > 0 )
    v33 = (3 * v33 - (__CFSHL__((3 * v33) >> 31, 2) + 4 * ((3 * v33) >> 31))) >> 2;
  v36 = v33;
  if ( (uint8_t)players_197F98[a2].traits[20] == 1 )
  {
    if ( v33 <= 0 )
      v33 /= 2;
    else
      v33 *= 2;
  }
  v15 = (uint8_t*)players_197F98 + 3753 * a3 + a2;
  if ( (*(_BYTE *)(v15 + 1575) == 4 || *(_BYTE *)(v15 + 1575) == 5) && a4 >= 1 && a4 <= 9 && v33 < 0 )
  {
    v16 = 3753 * a3 + (uint8_t*)players_197F98 + a2;
    if ( *(_BYTE *)(v16 + 1575) == 4 || *(_BYTE *)(v16 + 1575) == 5 )
    {
      v17 = &players_197F98[a2];
      if ( v17->objective == 100 )
      {
        v18 = (uint8_t*)players_197F98 + 3753 * a3 + 2 * a2;
        v19 = (int)(v33 - (__CFSHL__((uint64_t)v33 >> 32, 2) + 4 * ((uint64_t)v33 >> 32))) >> 2;
        *(_WORD *)(v18 + 1727) += v19;
        LOBYTE(a1) = a3;
        *(_WORD *)(((int)(intptr_t)v17) + 2 * a3 + 1727) -= v19;
        return a1;
      }
    }
    v33 = 0;
  }
  a1 = (uint8_t*)players_197F98 + 3753 * a3;
  if ( *(char *)(a2 + a1 + 1575) < 4 )
  {
    if ( players_197F98[a2].objective != 100
      && *(_BYTE *)(a1 + 40) != 100
      && v33 > 0
      && stardate_192FD8 - 35000 > 100 )
    {
      v33 *= 2;
    }
    if ( players_197F98[a2].objective != 100
      && players_197F98[a3].objective != 100
      && v33 < 0
      && stardate_192FD8 - 35000 > 100 )
    {
      v33 /= (uint8_t)difficulty_199CB0 / 2 + 1;
    }
    if ( v33 )
    {
      v20 = a2 + (uint8_t*)players_197F98 + 3753 * a3;
      if ( g_orion150 )   /* 1.50 4E810, 4E83B: the sum in 16 bits, clamped to -100..100 */
      {
        int16_t r = (int16_t)(*(char *)(v20 + 1559) + (int16_t)v33);

        *(_BYTE *)(v20 + 1559) = (uint8_t)(r < -100 ? -100 : r > 100 ? 100 : r);
      }
      else
      {
        *(_BYTE *)(v20 + 1559) += v33;
        if ( *(char *)(v20 + 1559) < -100 )
          *(_BYTE *)(v20 + 1559) = -100;
      }
      v21 = a2 + (uint8_t*)players_197F98 + 3753 * a3;
      if ( *(char *)(v21 + 1559) > 100 )
        *(_BYTE *)(v21 + 1559) = 100;
      v22 = players_197F98;
      v23 = 2 * a2 + (uint8_t*)players_197F98 + 3753 * a3;
      *(_WORD *)(v23 + 1679) += v33;
      *(_WORD *)(v23 + 1695) += v33;
      *(_WORD *)(v23 + 1711) += v33;
      v24 = 3753 * a2 + ((int)(intptr_t)v22) + 2 * a3;
      *(_WORD *)(v24 + 1679) = *(_WORD *)(v23 + 1679);
      *(_WORD *)(v24 + 1695) = *(_WORD *)(v23 + 1695);
      *(_WORD *)(v24 + 1711) = *(_WORD *)(v23 + 1711);
      if ( v36 >= 0 )
      {
        *(_WORD *)(v23 + 1727) += v36;
      }
      else
      {
        v25 = (int)(v36 - (__CFSHL__((uint64_t)v36 >> 32, 2) + 4 * ((uint64_t)v36 >> 32))) >> 2;
        *(_WORD *)(v24 + 1727) -= v25;
        *(_WORD *)(v23 + 1727) += v25;
      }
      v26 = 3753 * a3;
      if ( abs16(*(_WORD *)(2 * a2 + v26 + (uint8_t*)players_197F98 + 1631)) < (int)abs16(v33) )
      {
        v27 = v26 + (uint8_t*)players_197F98;
        v28 = v26 + (uint8_t*)players_197F98 + 2 * a2;
        *(_WORD *)(v28 + 1631) = v33;
        *(_BYTE *)(a2 + v27 + 1615) = v35;
        *(_WORD *)(v28 + 1647) = a6;
        *(_WORD *)(v28 + 1663) = a5;
      }
    }
    v29 = a2 + 3753 * a3 + (uint8_t*)players_197F98;
    if ( *(char *)(v29 + 1575) >= 4 && *(char *)(v29 + 1559) > -25 )
      *(_BYTE *)(v29 + 1559) = -25;
    v30 = 3753 * a3 + (uint8_t*)players_197F98 + a2;
    if ( *(_BYTE *)(v30 + 1575) != 2 && *(char *)(v30 + 1559) > 65 )
      *(_BYTE *)(v30 + 1559) = 65;
    LOBYTE(a1) = *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a3 + 1559);
    *(_BYTE *)(a3 + (uint8_t*)players_197F98 + 3753 * a2 + 1559) = a1;
  }
  return a1;
}
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (0004EA03) --------------------------------------------------------
void sub_4EA03(int a1, int a2, int a3, int a4, int a5)
{
  int16_t i; // si
  int v6; // eax

  a2 = (int16_t)a2;   /* edx spilled to var_C (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_14 (word ptr): read as a word */
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != a2 && i != a3 )
    {
      v6 = (uint8_t*)players_197F98 + 3753 * i + a2;
      if ( *(char *)(v6 + 2020) == a3 )
        ((char (*)())(void*)AddRelationEvent_4E3B5)(a4, *(char *)(v6 + 2020));
    }
  }
}
// 4E3B5: using guessed type _DWORD AddRelationEvent_4E3B5(_DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0004EB06) --------------------------------------------------------
void sub_4EB06()
{
  int16_t v0; // cx
  int16_t i; // si
  type_player *v2; // ebx
  _BYTE *v3; // eax
  type_player *v4; // edi
  type_player *v5; // ebx
  _BYTE *v6; // eax
  signed int v7; // ebx
  int64_t v8; // rax
  uint8_t v9; // dl
  int16_t v10; // ax
  _BYTE *v11; // eax
  int v12; // eax
  type_player *v13; // edi
  int16_t v14; // ax
  _BYTE *v15; // eax
  int v16; // eax
  type_player *v17; // edx
  char v18; // dl
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax
  type_player *v23; // edx

  sub_50AD1();
  v0 = 0;
LABEL_89:
  if ( v0 >= numPlayers_199998 )
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
  for ( i = 0; ; ++i )
  {
    if ( i >= numPlayers_199998 )
    {
      ++v0;
      goto LABEL_89;
    }
    v2 = &players_197F98[v0];
    v3 = (_BYTE *)(((int)(intptr_t)v2) + i);
    if ( v3[1412] == 1 && !v3[1623] && v2->objective != 100 )
    {
      v4 = &players_197F98[i];
      if ( v4->objective == 100
        && !v4->eliminated
        && !v2->eliminated
        && (v3[1575] != 6 || v3[1871] != 6) )
      {
        v5 = &players_197F98[v0];
        v6 = (_BYTE *)(((int)(intptr_t)v5) + i);
        if ( v6[1412] == 1 )
          break;
      }
    }
LABEL_86:
    ;
  }
  if ( word_19A0E2 == 3 )
  {
    if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * v0 + i + 1615) )
    {
      if ( *(_BYTE *)(i + 3753 * v0 + (uint8_t*)players_197F98 + 1615) <= 0xBu )
      {
        v7 = Random_1247A0(0x64u);
        v8 = *(int16_t *)(3753 * v0 + (uint8_t*)players_197F98 + 2 * i + 1631) / 10;
        if ( v7 <= (int)((HIDWORD(v8) ^ v8) - HIDWORD(v8)) )
          *(_BYTE *)(3753 * v0 + (uint8_t*)players_197F98 + i + 1623) = 123;
      }
    }
LABEL_77:
    v20 = i + 3753 * v0 + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v20 + 1623) >= 0x13u && *(_BYTE *)(v20 + 1623) <= 0x38u
      || (v21 = i + 3753 * v0 + (uint8_t*)players_197F98, *(_BYTE *)(v21 + 1623) >= 0x56u) && *(_BYTE *)(v21 + 1623) <= 0x6Bu
      || (v22 = i + (uint8_t*)players_197F98 + 3753 * v0, *(_BYTE *)(v22 + 1623) >= 0x7Cu) && *(_BYTE *)(v22 + 1623) <= 0x7Du )
    {
      if ( (uint8_t)players_197F98[v0].traits[19] == 1 || (uint8_t)players_197F98[i].traits[19] == 1 )
      {
        v23 = players_197F98;
        *(_BYTE *)(i + (uint8_t*)players_197F98 + 3753 * v0 + 1623) = 0;
        *(_BYTE *)(v0 + ((int)(intptr_t)v23) + 3753 * i + 1623) = 0;
      }
    }
    goto LABEL_86;
  }
  v9 = v6[1615];
  if ( v9 >= 0x11u )
  {
    if ( v9 <= 0x11u )
    {
      v18 = v5->personality + 1;
    }
    else
    {
      if ( v9 >= 0x14u )
      {
        if ( v9 <= 0x14u )
        {
          v6[1623] = 108;
        }
        else if ( v9 < 0x16u )
        {
          v6[1623] = 82;
        }
        else if ( v9 <= 0x16u )
        {
          v6[1623] = 80;
        }
        else if ( v9 == 23 )
        {
          v6[1623] = 111;
        }
        goto LABEL_68;
      }
      if ( v9 > 0x12u )
      {
        v6[1623] = 70;
        goto LABEL_68;
      }
      if ( (char)v6[1559] >= 0 || (char)v6[1575] >= 4 )
      {
        *(_BYTE *)(i + (uint8_t*)players_197F98 + 3753 * v0 + 1623) = players_197F98[v0].personality + 13;
        goto LABEL_68;
      }
      v18 = v5->personality + 7;
    }
    v6[1623] = v18;
    goto LABEL_68;
  }
  if ( v9 < 0xAu )
  {
    if ( v9 )
      sub_4F0DC(v0, i);
    goto LABEL_68;
  }
  if ( v9 <= 0xAu )
  {
    if ( (char)v6[1575] >= 4 )
      goto LABEL_68;
    if ( v5->personality == 4 && v6[1831] == 1 )
      v10 = 6;
    else
      v10 = players_197F98[v0].personality;
    if ( v10 == 4
      && ((v11 = (_BYTE *)(i + 3753 * v0 + (uint8_t*)players_197F98), v11[1575] == 1) || v11[1575] == 2 || v11[1583] || v11[1591]) )
    {
      v12 = i + (uint8_t*)players_197F98 + 3753 * v0;
      v13 = &players_197F98[i];
      *(_BYTE *)(v12 + 1831) = 1;
      *(_BYTE *)(v0 + ((int)(intptr_t)v13) + 1831) = 1;
      *(_BYTE *)(v12 + 1623) = 66;
    }
    else
    {
      *(_BYTE *)((uint8_t*)players_197F98 + 3753 * v0 + i + 1623) = 80;
    }
  }
  else
  {
    if ( v9 > 0xBu )
    {
      sub_4FE25(v0, i);
      goto LABEL_68;
    }
    if ( (char)v6[1575] >= 4 )
    {
LABEL_68:
      v19 = i + 3753 * v0 + (uint8_t*)players_197F98;
      if ( !*(_BYTE *)(v19 + 1623) && *(char *)(v19 + 1575) >= 4 )
        sub_4F694(v0, i);
      if ( !*(_BYTE *)(i + (uint8_t*)players_197F98 + 3753 * v0 + 1623) )
        sub_4FD30(v0, i);
      if ( !*(_BYTE *)(i + 3753 * v0 + (uint8_t*)players_197F98 + 1623) )
        sub_2689D(v0, i);
      if ( !*(_BYTE *)(i + 3753 * v0 + (uint8_t*)players_197F98 + 1623) )
        sub_501CA(v0, i);
      goto LABEL_77;
    }
    if ( v5->personality == 4 && v6[1831] == 1 )
      v14 = 6;
    else
      v14 = players_197F98[v0].personality;
    if ( v14 == 4
      && ((v15 = (_BYTE *)(3753 * v0 + (uint8_t*)players_197F98 + i), v15[1575] == 1) || v15[1575] == 2 || v15[1583] || v15[1591]) )
    {
      v16 = i + (uint8_t*)players_197F98 + 3753 * v0;
      v17 = &players_197F98[i];
      *(_BYTE *)(v16 + 1831) = 1;
      *(_BYTE *)(((int)(intptr_t)v17) + v0 + 1831) = 1;
      *(_BYTE *)(v16 + 1623) = 66;
    }
    else
    {
      *(_BYTE *)(3753 * v0 + (uint8_t*)players_197F98 + i + 1623) = 81;
    }
  }
  DeclareWar_51078(i, v0);
  goto LABEL_68;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (0004F0DC) --------------------------------------------------------
char sub_4F0DC(int a1, int a2)
{
  int16_t v2; // si
  int v4; // edx
  int v5; // edx
  int v6; // ecx
  int16_t v7; // bx
  int16_t v8; // ax
  type_player *v9; // edx
  int16_t v10; // bx
  int v11; // eax
  _BYTE *v12; // eax
  int16_t v13; // bx
  int v14; // eax
  _BYTE *v15; // eax
  int v16; // edx
  int v17; // ecx
  type_player *v18; // esi
  int v19; // eax
  type_player *v20; // edx
  char v21; // dl
  int16_t v22; // ax
  int16_t v23; // dx
  int v24; // ebx
  int16_t v26; // [esp+8h] [ebp-10h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  v26 = a1;
  v4 = 3753 * (int16_t)a1;
  LOBYTE(a1) = a2;
  v5 = (uint8_t*)players_197F98 + v4;
  if ( *(_WORD *)(v5 + 2 * a2 + 1631) )
  {
    if ( *(char *)(v5 + a2 + 1575) < 4 )
    {
      if ( (uint8_t)players_197F98[a2].traits[19] != 1 && *(_BYTE *)(v5 + 2226) != 1
        || (a1 = *(int16_t *)(3753 * v2 + (uint8_t*)players_197F98 + 2 * a2 + 1631), a1 == -10000) )
      {
        v6 = 3753 * v2;
        v7 = abs32(2 * *(int16_t *)(v6 + (uint8_t*)players_197F98 + 2 * a2 + 1631));
        if ( *(_BYTE *)(v6 + (uint8_t*)players_197F98 + 39) == 4 && *(_BYTE *)(a2 + v6 + (uint8_t*)players_197F98 + 1831) == 1 )
          v8 = 6;
        else
          v8 = players_197F98[v2].personality;
        v9 = &players_197F98[v2];
        v10 = v7 - word_180CCC[v8] - *(char *)(((int)(intptr_t)v9) + a2 + 1751) - *(char *)(((int)(intptr_t)v9) + a2 + 2030);
        if ( *(_BYTE *)(((int)(intptr_t)v9) + a2 + 1615) == 9 && (int8_t)v9->unknown1599[396] == a2 )
        {
          v10 = 100;
          v9->unknown1599[396] = -1;
        }
        v11 = a2 + 3753 * v2 + (uint8_t*)players_197F98;
        if ( *(char *)(v11 + 1559) < 0 )
          v10 -= *(char *)(v11 + 1559);
        if ( (int)Random_1247A0(0x64u) <= v10 )
          ++*(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * v2 + 1823);
        if ( (int)Random_1247A0(0x64u) <= v10 / 2 )
          ++*(_BYTE *)(3753 * v2 + (uint8_t*)players_197F98 + a2 + 1823);
        if ( (int)Random_1247A0(0x64u) <= (int)(v10
                                           - (__CFSHL__((uint64_t)v10 >> 32, 2)
                                            + 4 * ((uint64_t)v10 >> 32))) >> 2 )
          ++*(_BYTE *)(3753 * v2 + (uint8_t*)players_197F98 + a2 + 1823);
        v12 = (_BYTE *)(3753 * v2 + (uint8_t*)players_197F98 + a2);
        v13 = 0;
        if ( v12[1575] == 1 || v12[1575] == 2 || v12[1583] || v12[1591] )
          v13 = 1;
        v14 = a2 + 3753 * v2 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v14 + 1615) && *(_BYTE *)(v14 + 1615) <= 9u )
          *(_BYTE *)(v14 + 1743) = *(_BYTE *)(v14 + 1615);
        if ( *(char *)(a2 + (uint8_t*)players_197F98 + 3753 * v2 + 1823) > 0
          && sub_53E96(v2, a2) == 4
          && ((v15 = (_BYTE *)(a2 + 3753 * v2 + (uint8_t*)players_197F98), v15[1575] == 1)
           || v15[1575] == 2
           || v15[1583]
           || v15[1591]) )
        {
          v16 = v2;
          v17 = 3753 * v2;
          v18 = players_197F98;
          *(_BYTE *)(a2 + (uint8_t*)players_197F98 + v17 + 1831) = 1;
          *(_BYTE *)(v16 + ((int)(intptr_t)v18) + 3753 * a2 + 1831) = 1;
          DeclareWar_51078(a2, v16);
          LOBYTE(a1) = v17 + (uint8_t*)players_197F98;
          *(_BYTE *)(a2 + v17 + (uint8_t*)players_197F98 + 1623) = 66;
        }
        else
        {
          v19 = a2 + (uint8_t*)players_197F98 + 3753 * v2;
          if ( *(char *)(v19 + 1823) < 3 && (*(char *)(v19 + 1823) < 2 || v13) )
          {
            v20 = &players_197F98[v2];
            a1 = ((int)(intptr_t)v20) + a2;
            if ( *(_BYTE *)(a1 + 1823) == 1 )
            {
              if ( v13 == 1 )
                v21 = *(_BYTE *)(a1 + 1615) + 38;
              else
                v21 = *(_BYTE *)(a1 + 1615) + 18;
              *(_BYTE *)(a1 + 1623) = v21;
            }
            else if ( *(_BYTE *)(a1 + 1823) == 2 && v13 == 1 )
            {
              if ( v20->personality == 4 && *(_BYTE *)(a1 + 1831) == 1 )
                v22 = 6;
              else
                v22 = players_197F98[v2].personality;
              v23 = word_180D54[v22];
              if ( (int)Random_1247A0(0x64u) <= v23 && (uint16_t)sub_4F93B(v2, a2, 6, 1, 1, 1, 1) == 1 )
              {
                *(_BYTE *)(a2 + 3753 * v2 + (uint8_t*)players_197F98 + 1623) = *(_BYTE *)(a2 + 3753 * v2 + (uint8_t*)players_197F98 + 1615) + 27;
                LOBYTE(a1) = sub_54CC0(v2, a2);
              }
              else
              {
                BreakTreaty_5138E(a2, v2);
                CancelResearchTreaty_5175B(a2, v2);
                CancelTradeTreaty_519AC(a2, v2);
                v24 = (uint8_t*)players_197F98 + 3753 * v2 + a2;
                LOBYTE(a1) = *(_BYTE *)(v24 + 1615) + 47;
                *(_BYTE *)(v24 + 1623) = a1;
              }
            }
          }
          else
          {
            LOBYTE(a1) = sub_4F59B(v2, a2, *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * v2 + 1615));
          }
        }
      }
    }
    else
    {
      LOBYTE(a1) = sub_4F694(v26, a2);
    }
  }
  return a1;
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 180D54: using guessed type int16_t word_180D54[40];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0004F59B) --------------------------------------------------------
int sub_4F59B( int a1, int a2, int a3)
{
  int result; // eax
  int v5; // edi
  int v6; // [esp+4h] [ebp-Ch]
  int16_t v7; // [esp+8h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v6 = 3753 * a1;
  v7 = *(_WORD *)((uint8_t*)players_197F98 + v6 + 2 * a2 + 2103);
  if ( v7 == -1 || *(int *)((uint8_t*)players_197F98 + v6 + 4 * a2 + 2135) < 200 || sub_53E96(a1, a2) == 4 )
  {
    v5 = 3753 * a1;
    result = 100
           * (*(_DWORD *)(4 * a2 + (uint8_t*)players_197F98 + v5 + 1516) + 1)
           / (*(_DWORD *)((uint8_t*)players_197F98 + 3753 * a2 + 4 * a1 + 1516) + 1);
    if ( result > 66 )
    {
      DeclareWar_51078(a2, a1);
      result = v5 + (uint8_t*)players_197F98;
      *(_BYTE *)(a2 + v5 + (uint8_t*)players_197F98 + 1623) = a3 + 56;
    }
  }
  else
  {
    result = v6 + (uint8_t*)players_197F98;
    *(_WORD *)(result + 1991) = v7;
    *(_BYTE *)(result + 1993) = a3 + 70;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0004F694) --------------------------------------------------------
signed int sub_4F694( int a1, int a2)
{
  int v4; // ecx
  signed int result; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int16_t v9; // ax
  int16_t v10; // ax
  int16_t v11; // cx
  int v12; // ebx
  int v13; // eax
  int v14; // edx
  int16_t v15; // dx
  int v16; // eax
  int v17; // eax
  int v18; // edx
  int v19; // edx
  int v20; // [esp+0h] [ebp-20h]
  int v21; // [esp+0h] [ebp-20h]
  int v22; // [esp+0h] [ebp-20h]
  int v23; // [esp+0h] [ebp-20h]
  int v24; // [esp+0h] [ebp-20h]
  int v25; // [esp+8h] [ebp-18h]
  int v26; // [esp+10h] [ebp-10h]
  int v27; // [esp+1Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = a1;
  v25 = 3753 * a1;
  result = a2 + v25 + (uint8_t*)players_197F98;
  if ( *(_BYTE *)(result + 1815) >= 0xAu )
  {
    LOWORD(result) = *(uint8_t *)(result + 1815);
    v27 = result - 9;
    v20 = 5 * (int16_t)sub_50028(v4, a2);
    v21 = v20 - 5 * (int16_t)sub_50028(a2, v4);
    v6 = sub_500CF(v4, a2);   /* wave 184: the result was dropped */
    v22 = v6 / 10 + v21;
    v7 = sub_DBDB8(v4, a2);   /* wave 184: the result was dropped */
    v23 = 40 * v7 + v22 - 10;
    v8 = sub_DBDB8(a2, v4);   /* wave 184: the result was dropped */
    v24 = *(char *)(a2 + v25 + (uint8_t*)players_197F98 + 1751) / 2 + *(char *)(a2 + v25 + (uint8_t*)players_197F98 + 2030) + v23 - 20 * v8;
    v9 = sub_51F0F(v4, a2);   /* wave 184: the result was dropped */
    v26 = v9 / 10 + v24;
    v10 = sub_53E96(v4, a2);
    v11 = 0;
    v12 = v26 - word_180CCC[v10] / 5;
    while ( v11 < numPlayers_199998 )
    {
      if ( v11 != a1 && v11 != a2 )
      {
        v13 = sub_DBDB8(v11, a2);   /* wave 184: the result was dropped */
        v12 += 20 * v13;
      }
      ++v11;
    }
    v14 = (v12 & 0x8000u) == 0 ? (int16_t)v27 / ISqrt_134C92((int16_t)v12 + 3) : v27 * -v12;
    result = Random_1247A0(0x64u);
    if ( result <= (int16_t)v14 )
    {
      if ( (int16_t)v12 >= -10 )
      {
        if ( (int16_t)v12 <= 10 )
        {
          result = (uint8_t*)players_197F98 + 3753 * a1;
          v18 = a2;
          *(_BYTE *)(a2 + result + 1623) = 83;
          goto LABEL_23;
        }
        v19 = 3753 * a1;
        if ( (uint16_t)sub_4F93B(a1, a2, ((int16_t)v12 - 10) / 5 + 2, 1, 1, 1, 1) == 1 )
        {
          *(_BYTE *)(a2 + v19 + (uint8_t*)players_197F98 + 1623) = 84;
          sub_54CC0(a1, a2);
          goto LABEL_17;
        }
        v17 = a2 + v19 + (uint8_t*)players_197F98;
      }
      else
      {
        v15 = sub_4F93B(a2, a1, (-(int16_t)v12 - 10) / 5 + 2, 1, 1, 1, 1);
        v16 = 3753 * a1;
        if ( v15 == 1 )
        {
          *(_BYTE *)(a2 + (uint8_t*)players_197F98 + v16 + 1623) = 85;
          sub_54CC0(a1, a2);
LABEL_17:
          result = 3753 * a1 + (uint8_t*)players_197F98;
          v18 = a2;
LABEL_23:
          *(_BYTE *)(v18 + result + 1815) = 0;
          return result;
        }
        v17 = a2 + (uint8_t*)players_197F98 + v16;
      }
      *(_BYTE *)(v17 + 1623) = 83;
      goto LABEL_17;
    }
  }
  return result;
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0004F93B) --------------------------------------------------------
int sub_4F93B( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int16_t v8; // si
  int v9; // ebx
  int v10; // eax
  unsigned int v11; // ebx
  int v12; // edx
  int v13; // ebx
  int v14; // ecx
  int result; // eax
  unsigned int v16; // ebx
  int v17; // ebx
  type_player *v18; // eax
  int v19; // ebx
  int v20; // edx
  int16_t v21; // ax
  int v22[25]; // [esp+0h] [ebp-3CEh] BYREF
  hr_int128_t v23; // [esp+64h] [ebp-36Ah]
  char v24[212]; // [esp+350h] [ebp-7Eh] BYREF
  unsigned int v25; // [esp+424h] [ebp+56h]
  unsigned int v26; // [esp+428h] [ebp+5Ah]
  int v27; // [esp+42Ch] [ebp+5Eh] BYREF
  int v28; // [esp+430h] [ebp+62h]
  int v29; // [esp+434h] [ebp+66h]
  int16_t v30; // [esp+438h] [ebp+6Ah]
  unsigned int v31; // [esp+43Ch] [ebp+6Eh]
  int v32; // [esp+440h] [ebp+72h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v32 = a2;
  v8 = a3;
  v29 = a4;
  byte_19B584 = 0;
  byte_19B587 = 0;
  word_19B580 = 0;
  word_19B582 = -1;
  if ( a3 > 10 )
    v8 = 10;
  v27 = 0;
  if ( a5 == 1 )
  {
    v26 = 1;
    v25 = 1;
    GetTradeableTechs_27094(a1, v32, 0, 0xC343CB00, v24, v22, (int16_t *)&v27, 1);
    v9 = 0;
    v10 = 0;
    do
    {
      if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + v9 + 279) == 3
        && (uint8_t)byte_17D91A[23 * *(int16_t *)((char *)&word_17E07F + v10)] > v26 )
      {
        v26 = (uint8_t)byte_17D91A[23 * *(int16_t *)((char *)&word_17E07F + v10)];
      }
      if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * (int16_t)v32 + v9 + 279) == 3
        && (uint8_t)byte_17D91A[23 * *(int16_t *)((char *)&word_17E07F + v10)] > v25 )
      {
        v25 = (uint8_t)byte_17D91A[23 * *(int16_t *)((char *)&word_17E07F + v10)];
      }
      ++v9;
      v10 += 13;
    }
    while ( v9 < 204 );
    if ( v25 < v26 )
      v31 = 10 * v25 / v26;
    else
      v31 = 10;
    if ( (int16_t)v31 < 1 )
      v31 = 1;
  }
  if ( a6 == 1 )
  {
    v11 = (uint32_t)players_197F98[a1].totalMaintenance;
    if ( v11 < 0xA )
      v11 = 10;
    v12 = 3753 * (int16_t)v32;
    if ( *(_DWORD *)(v12 + (uint8_t*)players_197F98 + 50) )
      v28 = *(_DWORD *)(v12 + (uint8_t*)players_197F98 + 50) / (int)v11 / 10;
    else
      v28 = 0;
    if ( (int16_t)v28 > 10 )
      v28 = 10;
  }
  if ( !v8 )
    return 0;
  if ( v8 > 6 )
    v29 = 0;
  if ( v8 > (int16_t)v31 )
    a5 = 0;
  if ( !(_WORD)v27 )
    a5 = 0;
  if ( v8 > (int16_t)v28 )
    a6 = 0;
  if ( v8 < 6 )
    a7 = 0;
  v13 = a6 + a5 + (int16_t)v29;
  if ( !(v13 + a7) )
    return 0;
  v14 = 0;
  if ( a7 == 1 && (Random_1247A0(3u) == 1 || !v13) )
  {
    v14 = 3;
  }
  else if ( a5 == 1 && (Random_1247A0(3u) == 1 || !(a6 + (int16_t)v29)) )
  {
    v14 = 2;
  }
  else if ( (_WORD)v29 == 1 && (Random_1247A0(2u) == 1 || !a6) )
  {
    v14 = 4;
  }
  else if ( a6 )
  {
    v14 = 1;
  }
  if ( v14 == 4 )
  {
    byte_19B584 = (v8 >= 3) + 1;
    return 1;
  }
  if ( v14 != 1 )
  {
    if ( v14 == 3 )
    {
      v30 = sub_E5BE3(v32, a1, v8 > 6);   /* wave 184: 4FC89 ebx = si > 6 */
      if ( v30 != -1 && CanGiveStarSystem_E4A09(v30, (int16_t)v32, a1) == 1 )
      {
        word_19B582 = (char)v30;
        return 1;
      }
    }
    if ( v14 == 2 )
    {
      v20 = v8 * (int16_t)v27 / (int16_t)v31;
      v21 = v27 - 1 - (Random_1247A0(3u) + v20 - 2);
      if ( v21 < 0 )
        v21 = 0;
      if ( v21 >= (int16_t)v27 )
        v21 = v27 - 1;
      byte_19B587 = v24[v21];
      return 1;
    }
    return 0;
  }
  v16 = (uint32_t)players_197F98[a1].totalMaintenance;
  if ( v16 < 0xA )
    v16 = 10;
  v17 = 10 * v8 * v16;
  v18 = &players_197F98[(int16_t)v32];
  if ( v17 > (uint32_t)v18->bc )
    v17 = (uint32_t)v18->bc;
  v19 = v17 >= 100 ? 100 * (v17 / 100) : 10 * (v17 / 10);
  if ( !v19 )
    return 0;
  if ( v19 > 32000 )
    LOWORD(v19) = 32000;
  result = 1;
  word_19B580 = v19;
  return result;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19B580: using guessed type int16_t word_19B580;
// 19B582: using guessed type int16_t word_19B582;
// 19B584: using guessed type char byte_19B584;
// 19B587: using guessed type char byte_19B587;


//----- (0004FD30) --------------------------------------------------------
unsigned int sub_4FD30( int a1, int a2)
{
  unsigned int result; // eax
  int16_t i; // dx
  _BYTE *v6; // eax
  int16_t v7; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  result = (uint8_t*)players_197F98 + 3753 * a1;
  if ( *(_BYTE *)(a2 + result + 1575) == 2 )
  {
    result = Random_1247A0(0xAu);
    if ( result == 1 )
    {
      v7 = -1;
      for ( i = 0; i < numPlayers_199998; ++i )
      {
        if ( i != a1 && i != a2 && *(char *)(a1 + (uint8_t*)players_197F98 + 3753 * i + 1575) >= 4 )
        {
          v6 = (_BYTE *)(i + (uint8_t*)players_197F98 + 3753 * a2);
          if ( v6[1412] == 1 && v6[1429] == 1 && (char)v6[1575] < 4 )
            v7 = i;
        }
      }
      result = v7;
      if ( v7 != -1 )
      {
        result = (uint8_t*)players_197F98 + 3753 * a1;
        *(_BYTE *)(a2 + result + 1623) = 86;
        *(_BYTE *)(a2 + result + 1927) = v7;
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0004FE25) --------------------------------------------------------
int sub_4FE25( int a1, int a2)
{
  int16_t v2; // si
  int result; // eax
  char v4; // dl
  int v5; // edx
  int v6; // edx
  int v7; // eax
  int16_t v8; // dx
  int v11; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 3;
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1615) == 15 )
    v2 = 10;
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1615) == 16 )
    v2 = 20;
  result = Random_1247A0(0x64u);
  if ( result <= v2 )
  {
    v11 = 3753 * a1;
    result = a2 + v11 + (uint8_t*)players_197F98;
    v4 = *(_BYTE *)(result + 1615) - 12;
    *(_BYTE *)(result + 1823) = 0;
    switch ( v4 )
    {
      case 0:
        *(_BYTE *)(result + 1623) = 89;
        break;
      case 1:
        *(_BYTE *)(result + 1623) = 90;
        break;
      case 2:
        *(_BYTE *)(result + 1623) = 91;
        break;
      case 3:
        if ( *(char *)(result + 2020) == -1 )
        {
          v5 = *(char *)(result + 1559);
          if ( (int)(v5 + Random_1247A0(0x64u)) < 75 )
          {
            if ( Random_1247A0(3u) == 1 && (uint16_t)sub_4F93B(a2, a1, 4, 0, 1, 1, 0) == 1 )
            {
              v6 = v11 + (uint8_t*)players_197F98;
              *(_WORD *)(v6 + 2 * a2 + 1996) = word_19B580;
              v7 = v6 + a2;
              LOBYTE(v6) = byte_19B587;
              *(_BYTE *)(v7 + 1623) = 93;
              *(_BYTE *)(v7 + 2012) = v6;
              v8 = a2;
              goto LABEL_17;
            }
            result = (uint8_t*)players_197F98 + 3753 * a1;
            *(_BYTE *)(a2 + result + 1623) = 92;
          }
          else
          {
            result = v11 + (uint8_t*)players_197F98;
            *(_BYTE *)(a2 + v11 + (uint8_t*)players_197F98 + 1623) = 94;
          }
        }
        else
        {
          *(_BYTE *)(result + 2020) = -1;
          *(_BYTE *)(result + 1623) = 93;
        }
        break;
      case 4:
        if ( Random_1247A0(4u) == 1 && (uint16_t)sub_4F93B(a2, a1, 4, 0, 1, 1, 0) == 1 )
        {
          v8 = a2;
          *(_BYTE *)(a2 + v11 + (uint8_t*)players_197F98 + 1623) = 96;
LABEL_17:
          result = sub_54CC0(a1, v8);
        }
        else
        {
          result = a2;
          *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1623) = 95;
        }
        break;
      default:
        return result;
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19B580: using guessed type int16_t word_19B580;
// 19B587: using guessed type char byte_19B587;


//----- (00050028) --------------------------------------------------------
int sub_50028( int a1, int a2)
{
  int v3; // edx
  int16_t i; // ax

  v3 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != a1 && i != a2 && *(char *)(i + (uint8_t*)players_197F98 + 3753 * a1 + 1575) >= 4 )
    {
      if ( players_197F98[i].objective == 100 )
        ++v3;
      ++v3;
    }
  }
  return v3;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0005008B) --------------------------------------------------------
int sub_5008B( int a1)
{
  int v2; // edx
  int16_t i; // ax

  v2 = 1;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != a1 && *(_BYTE *)(i + 3753 * a1 + (uint8_t*)players_197F98 + 1412) == 1 )
      ++v2;
  }
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000500CF) --------------------------------------------------------
unsigned int sub_500CF( int a1, int a2)
{
  unsigned int v4; // eax
  unsigned int i; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 100
     * (*(_DWORD *)(4 * a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1516) + 1)
     / (unsigned int)(*(_DWORD *)(3753 * a2 + (uint8_t*)players_197F98 + 4 * a1 + 1516) + 1);
  if ( v4 > 0x320 )
    v4 = 800;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != a1 && i != a2 && *(char *)((uint8_t*)players_197F98 + 3753 * a1 + i + 1575) >= 4 )
      v4 >>= 1;
  }
  return v4;   /* wave 184: eax at 5015F */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00050164) --------------------------------------------------------
unsigned int sub_50164( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  return 100
       * *(int16_t *)((uint8_t*)players_197F98 + 3753 * a1 + 1512)
       / (unsigned int)(*(int16_t *)((uint8_t*)players_197F98 + 3753 * a2 + 1512) + 1)
       + 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005019E) --------------------------------------------------------
unsigned int sub_5019E(int a1, int a2)
{
  /* wave 184: 501AD imul ebx, [rec+0B4h], 64h; jmp 50196 (div ecx; inc eax) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (unsigned int)(100 * players_197F98[(int16_t)a1].totalMaintenance)
       / (unsigned int)(players_197F98[(int16_t)a2].totalMaintenance + 1)
       + 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000501CA) --------------------------------------------------------
void sub_501CA( int a1, int a2)
{
  int v4; // ebx
  int16_t v5; // ax
  int v6; // ecx
  unsigned int v7; // eax
  int v8; // eax
  int v9; // eax
  int16_t v10; // cx
  int16_t v11; // dx
  int16_t v12; // ax
  signed int v13; // eax
  signed int v14; // eax
  type_player *v15; // ecx
  int16_t v16; // dx
  type_player *v17; // ecx
  int16_t v18; // dx
  int16_t i; // dx
  _BYTE *v20; // eax
  int v21; // ebx
  int v22; // eax
  int v23; // eax
  int v24; // edx
  _BYTE *v25; // eax
  int v26; // edx
  _WORD v27[21]; // [esp+0h] [ebp-7Ah]
  unsigned int v28; // [esp+2Ah] [ebp-50h]
  unsigned int v29; // [esp+2Eh] [ebp-4Ch]
  unsigned int v30; // [esp+32h] [ebp-48h]
  int v31; // [esp+36h] [ebp-44h]
  int v32; // [esp+3Ah] [ebp-40h]
  int v33; // [esp+3Eh] [ebp-3Ch]
  int v34; // [esp+42h] [ebp-38h]
  int v35; // [esp+46h] [ebp-34h]
  int v36; // [esp+4Ah] [ebp-30h]
  int v37; // [esp+4Eh] [ebp-2Ch]
  int v38; // [esp+52h] [ebp-28h]
  int v39; // [esp+56h] [ebp-24h]
  type_player *v40; // [esp+5Ah] [ebp-20h]
  int v41; // [esp+5Eh] [ebp-1Ch]
  int v42; // [esp+62h] [ebp-18h]
  int v43; // [esp+66h] [ebp-14h]
  int v44; // [esp+6Ah] [ebp-10h]
  int v45; // [esp+6Eh] [ebp-Ch]
  int v46; // [esp+72h] [ebp-8h]
  int16_t v47; // [esp+76h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( *(char *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) >= 4 || (v5 = sub_2736E(a1, a2), v4 = 0, !v5) )   /* wave 184: 501F6 call / test ax, ax */
LABEL_74:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
  v6 = 0;
  do
  {
    v7 = Random_1247A0(0x14u);
    if ( v7 < 0xA )
    {
      if ( v7 )
      {
        if ( v7 > 5 )
        {
          if ( !*(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1575) )
            v4 = 2;
        }
        else
        {
          v4 = 5;
        }
      }
    }
    else if ( v7 <= 0xC )
    {
      v32 = 3753 * a1;
      v8 = a2 + v32 + (uint8_t*)players_197F98;
      if ( *(char *)(v8 + 1559) >= 0 && !*(_BYTE *)(v8 + 1583) )
        v4 = 1;
    }
    else if ( v7 < 0x10 )
    {
      v9 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
      if ( *(char *)(v9 + 1559) >= 0 && !*(_BYTE *)(v9 + 1591) )
        v4 = 4;
    }
    else if ( v7 <= 0x12 )
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1575) == 1 )
        v4 = 3;
    }
    else if ( v7 <= 0x14 )
    {
      v36 = 3753 * a1;
      if ( *(_BYTE *)(a2 + v36 + (uint8_t*)players_197F98 + 1575) != 2
        && Random_1247A0(3u) == 1
        && *(char *)(a2 + v36 + (uint8_t*)players_197F98 + 1559) >= 0 )
      {
        v4 = 6;
      }
    }
    ++v6;
  }
  while ( (int16_t)v6 < 3 );
  if ( v4 == 5 && (v10 = a1, v37 = a2, sub_2720F(a1, a2), *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1623)) )
  {
    v11 = v37;
  }
  else if ( v4 == 2
         && (v10 = a1,
             v41 = a2,
             v13 = sub_500CF(a1, a2),   /* wave 184: the result was dropped */
             v29 = v13,
             v34 = 3753 * a1,
             v28 = 2 * word_180CCC[*(uint8_t *)(v34 + (uint8_t*)players_197F98 + 39)],
             (int)Random_1247A0(v28 + 500 - 50 * (uint8_t)difficulty_199CB0) >= v13) )
  {
    v11 = v41;
    *(_BYTE *)(v41 + v34 + (uint8_t*)players_197F98 + 1623) = 97;
  }
  else
  {
    if ( v4 != 3
      || (v10 = a1,
          v39 = a2,
          v14 = sub_500CF(a1, a2),   /* wave 184: the result was dropped */
          v29 = v14,
          v33 = 3753 * a1,
          v28 = 2 * word_180CCC[*(uint8_t *)(v33 + (uint8_t*)players_197F98 + 39)],
          (int)Random_1247A0(v28 + 350 - 50 * (uint8_t)difficulty_199CB0) < v14) )
    {
      if ( v4 != 4 )
        goto LABEL_50;
      v15 = &players_197F98[a1];
      v29 = 100 * *(int16_t *)(((int)(intptr_t)v15) + 1512);
      v30 = a2;
      v28 = v29 / (*(int16_t *)(3753 * a2 + (uint8_t*)players_197F98 + 1512) + 1) + 1;
      v46 = 2 * (uint16_t)word_180CCC[v15->personality];
      v16 = 50 * (uint8_t)difficulty_199CB0 + v28 - v46;
      if ( *(_BYTE *)(a2 + ((int)(intptr_t)v15) + 1575) == 1 )
        v16 -= 25;
      v28 = 3753 * a1;
      if ( *(_BYTE *)((uint8_t*)players_197F98 + v28 + a2 + 1575) == 2 )
        v16 -= 50;
      if ( v16 <= (int)Random_1247A0(0x12Cu) )
      {
        v12 = a1;
        v11 = a2;
        *(_BYTE *)(a2 + 3753 * a1 + (uint8_t*)players_197F98 + 1623) = 100;
      }
      else
      {
LABEL_50:
        if ( v4 != 1 )
          goto LABEL_77;
        v17 = &players_197F98[a1];
        v29 = 100 * (uint32_t)v17->totalMaintenance;
        v28 = a2;
        v30 = (uint32_t)players_197F98[a2].totalMaintenance + 1;
        v29 = v29 / v30 + 1;
        v18 = v29 + 50 * (uint8_t)difficulty_199CB0 - 2 * word_180CCC[v17->personality];
        if ( *(_BYTE *)(a2 + ((int)(intptr_t)v17) + 1575) == 1 )
          v18 -= 25;
        if ( *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) == 2 )
          v18 -= 50;
        if ( v18 <= (int)Random_1247A0(0x12Cu) )
        {
          v12 = a1;
          v11 = a2;
          *(_BYTE *)(a2 + 3753 * a1 + (uint8_t*)players_197F98 + 1623) = 99;
        }
        else
        {
LABEL_77:
          if ( v4 == 1 )
          {
            v45 = 0;
            for ( i = 0; i < numPlayers_199998; ++i )
            {
              if ( i != a1 && i != a2 )
              {
                v31 = a1;
                v38 = (uint8_t*)players_197F98;
                v43 = i;
                v20 = (_BYTE *)(i + 3753 * a1 + (uint8_t*)players_197F98);
                v40 = &players_197F98[a1];
                if ( v20[1412] == 1 )
                {
                  v21 = v43 + v38 + 3753 * a2;
                  if ( *(_BYTE *)(v21 + 1412) == 1 && *(char *)(v21 + 1575) < 4 && (char)v20[1559] <= -50 )
                  {
                    v35 = 2 * v43 + ((int)(intptr_t)v40);
                    if ( *(_WORD *)(v35 + 1775) > *(_WORD *)(v38 + 3753 * v43 + 2 * v31 + 1775)
                      && v40->personality
                      && v20[1815] >= 0x14u
                      && *(int16_t *)(v35 + 1775) > 0 )
                    {
                      v22 = (int16_t)v45++;
                      v27[v22 + 1] = i;
                    }
                  }
                }
              }
            }
            if ( (int16_t)v45 > 0 )
            {
              v47 = v27[Random_1247A0((int16_t)v45)];
              v30 = a1;
              v28 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * i + 2 * a1 + 1775);
              v23 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * a1 + 2 * i + 1775) / (int)(v28 + 1);
              if ( (int16_t)v23 > 6 )
                LOWORD(v23) = 6;
              v42 = a1;
              v44 = a2;
              if ( (uint16_t)sub_4F93B(a2, a1, v23, 0, 1, 1, 0) == 1 )
              {
                v24 = (uint8_t*)players_197F98 + 3753 * v42;
                v25 = (_BYTE *)(v24 + v44);
                v26 = 2 * v44 + v24;
                v25[1623] = 125;
                *(_WORD *)(v26 + 1996) = word_19B580;
                v25[2012] = byte_19B587;
                v25[2020] = v47;
                sub_27507(v42, v44);
                sub_54CC0(v42, v44);
                goto LABEL_74;
              }
            }
          }
          v11 = a2;
          v12 = a1;
        }
      }
      goto LABEL_73;
    }
    v11 = v39;
    *(_BYTE *)(v39 + v33 + (uint8_t*)players_197F98 + 1623) = 98;
  }
  v12 = v10;
LABEL_73:
  sub_27507(v12, v11);
  goto LABEL_74;
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;
// 19B580: using guessed type int16_t word_19B580;
// 19B587: using guessed type char byte_19B587;


//----- (00050827) --------------------------------------------------------
void sub_50827( int a1, int a2, int a3, int a4)
{
  type_player *v6; // eax
  int v7; // eax
  type_player *v8; // eax
  int16_t v9; // dx
  int v10; // eax
  type_player *v11; // ebx
  int v12; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v6 = &players_197F98[a1];
  if ( v6->personality != 4
    || (v7 = a2 + ((int)(intptr_t)v6), *(_BYTE *)(v7 + 1831))
    || *(_BYTE *)(v7 + 1575) != 1 && *(_BYTE *)(v7 + 1575) != 2 )
  {
    sub_50028(a1, a2);
    v8 = &players_197F98[a1];
    v9 = *(_WORD *)(((int)(intptr_t)v8) + 2 * a2 + 2103);
    if ( v9 == -1 || v8->personality == 4 && *(_BYTE *)(a2 + ((int)(intptr_t)v8) + 1831) != 1 )
    {
      v12 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
      if ( *(_BYTE *)(v12 + 1429) == 1 )
      {
        *(_BYTE *)(v12 + 1623) = a4;
        DeclareWar_51078(a1, a2);
      }
    }
    else
    {
      v10 = 3753 * a1;
      v11 = players_197F98;
      *(_WORD *)((uint8_t*)players_197F98 + v10 + 1991) = v9;
      *(_BYTE *)(((int)(intptr_t)v11) + v10 + 1993) = a3;
    }
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005090C) --------------------------------------------------------
void sub_5090C()
{
  int16_t i; // si
  int16_t j; // bx
  int v2; // ecx
  int v3; // edx
  int16_t v4; // di
  int16_t k; // dx
  int16_t v6; // bx
  int v7; // eax
  int v8; // eax
  type_player *v9; // esi
  int v10; // eax
  int16_t m; // dx
  int16_t v12; // bx
  int v13; // eax
  int v14; // eax

  sub_50DAC();
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = (uint8_t*)players_197F98 + 3753 * i;
      v3 = j;
      v4 = *(_WORD *)(v2 + 2 * j + 1631);
      *(_WORD *)(v2 + 2 * j + 1631) = 0;
      *(_WORD *)(v2 + 2 * j + 1847) = v4;
      *(_BYTE *)(v2 + j + 1615) = 0;
      *(_BYTE *)(v2 + j + 1879) = 0;
      *(_BYTE *)(v2 + j + 1887) = 0;
      *(_BYTE *)(v2 + j + 1895) = 0;
      *(_BYTE *)(v2 + j + 1903) = 0;
      *(_WORD *)(v2 + 2 * j + 1911) = 0;
      *(_BYTE *)(v2 + v3 + 1623) = 0;
    }
  }
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    v6 = k;
    while ( ++v6 < numPlayers_199998 )
    {
      v7 = (uint8_t*)players_197F98 + 3753 * k + v6;
      if ( *(char *)(v7 + 1839) > 0 )
        --*(_BYTE *)(v7 + 1839);
      v8 = (uint8_t*)players_197F98 + 3753 * v6 + k;
      if ( *(char *)(v8 + 1839) > 0 )
        --*(_BYTE *)(v8 + 1839);
      v9 = players_197F98;
      v10 = v6 + (uint8_t*)players_197F98 + 3753 * k;
      if ( !*(_BYTE *)(v10 + 1839) && *(_BYTE *)(v10 + 1575) == 3 )
      {
        *(_BYTE *)(v10 + 1575) = 0;
        *(_BYTE *)(k + ((int)(intptr_t)v9) + 3753 * v6 + 1575) = 0;
      }
    }
  }
  for ( m = 0; m < numPlayers_199998; ++m )
  {
    v12 = m;
    while ( ++v12 < numPlayers_199998 )
    {
      v13 = 3753 * m + (uint8_t*)players_197F98 + v12;
      if ( *(char *)(v13 + 1575) >= 4 )
      {
        if ( *(_BYTE *)(v13 + 1815) < 0xFAu )
          ++*(_BYTE *)(v13 + 1815);
        v14 = m + (uint8_t*)players_197F98 + 3753 * v12;
        if ( *(_BYTE *)(v14 + 1815) < 0xFAu )
          ++*(_BYTE *)(v14 + 1815);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00050AD1) --------------------------------------------------------
int sub_50AD1()
{
  int result; // eax
  int16_t i; // bx
  int v2; // edx
  int v3; // edx

  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( (_WORD)result != i )
      {
        v2 = 3753 * (int16_t)result + (uint8_t*)players_197F98 + 2 * i;
        if ( *(int16_t *)(v2 + 1679) > 120 )
          *(_WORD *)(v2 + 1679) = 120;
        v3 = (uint8_t*)players_197F98 + 3753 * (int16_t)result + 2 * i;
        if ( *(int16_t *)(v3 + 1679) < -200 )
          *(_WORD *)(v3 + 1679) = -200;
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00050B57) --------------------------------------------------------
void sub_50B57()
{
  int16_t i; // si
  int16_t j; // di
  _BYTE *v2; // ebx
  _BYTE *v3; // eax
  char *v4; // edx
  int16_t v5; // dx
  type_player *v6; // ebx
  int v7; // eax
  int v8; // eax
  int16_t v9; // bx
  type_player *v10; // edx
  int v11; // eax
  type_player *v12; // [esp+8h] [ebp-10h]
  type_player *v13; // [esp+14h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( players_197F98[i].objective == 100 )
    {
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        v2 = (_BYTE *)((uint8_t*)players_197F98 + 3753 * i);
        v3 = &v2[j];
        if ( v3[1412] == 1 )
        {
          v12 = &players_197F98[j];
          v4 = (char *)(i + ((int)(intptr_t)v12));
          if ( v3[1551] )
          {
            if ( (((int)(uint8_t)v2[1420] >> j) & 1) != 0 )
            {
              if ( v2[40] == 100 && v12->objective == 100 )
              {
                if ( word_19A0E2 != 3 )
                {
                  if ( v4[1559] < 0 && v4[1575] < 4 )
                    v4[1623] = v12->personality + 7;
                  else
                    *(_BYTE *)(i + 3753 * j + (uint8_t*)players_197F98 + 1623) = players_197F98[j].personality + 13;
                }
              }
              else
              {
                AddRelationEvent_4E3B5(-10000, i, j, 18, 0, 0);
              }
            }
          }
          else
          {
            v3[1551] = 1;
            v3[1575] = 0;
            v4[1575] = 0;
            if ( v2[39] == 4 && v3[1831] == 1 )
              v5 = 6;
            else
              v5 = players_197F98[i].personality;
            v6 = players_197F98;
            v7 = j + (uint8_t*)players_197F98 + 3753 * i;
            *(_BYTE *)(v7 + 1839) += 2 * LOBYTE(word_18105C[v5]);
            v8 = ((int)(intptr_t)v6) + 3753 * j;
            if ( *(_BYTE *)(v8 + 39) == 4 && *(_BYTE *)(i + v8 + 1831) == 1 )
              v9 = 6;
            else
              v9 = players_197F98[j].personality;
            v13 = players_197F98;
            v10 = &players_197F98[j];
            v11 = ((int)(intptr_t)v10) + i;
            *(_BYTE *)(v11 + 1839) += 2 * LOBYTE(word_18105C[v9]);
            if ( *(_BYTE *)(((int)(intptr_t)v13) + 3753 * i + 40) == 100 && v10->objective == 100 )
            {
              if ( word_19A0E2 != 3 )
                *(_BYTE *)(v11 + 1623) = v10->personality + 1;
            }
            else
            {
              AddRelationEvent_4E3B5(-10000, i, j, 17, 0, 0);
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
}
// 18105C: using guessed type int16_t word_18105C[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (00050DAC) --------------------------------------------------------
void sub_50DAC()
{
  int16_t i; // bx
  int16_t j; // dx
  int v2; // edi
  int v3; // ecx
  int v4; // ecx
  int v5; // ecx
  int v6; // ecx
  int v7; // ecx
  int v8; // ecx
  int v9; // ecx
  int v10; // ecx
  int v11; // ecx
  int v12; // ecx

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = 3753 * i + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v2 + j + 1575) != 6 )
      {
        v3 = v2 + 2 * j;
        if ( *(int16_t *)(v3 + 1679) < 0 )
          *(_WORD *)(v3 + 1679) += Random_1247A0(5u);
        v4 = 3753 * i + (uint8_t*)players_197F98 + 2 * j;
        if ( *(int16_t *)(v4 + 1679) < 50 )
          *(_WORD *)(v4 + 1679) += Random_1247A0(5u);
        v5 = 2 * j + 3753 * i + (uint8_t*)players_197F98;
        if ( *(int16_t *)(v5 + 1695) < 0 )
          *(_WORD *)(v5 + 1695) += Random_1247A0(5u);
        v6 = 2 * j + 3753 * i + (uint8_t*)players_197F98;
        if ( *(int16_t *)(v6 + 1695) < 50 )
          *(_WORD *)(v6 + 1695) += Random_1247A0(5u);
        v7 = 2 * j + (uint8_t*)players_197F98 + 3753 * i;
        if ( *(int16_t *)(v7 + 1711) < 0 )
          *(_WORD *)(v7 + 1711) += Random_1247A0(5u);
        v8 = (uint8_t*)players_197F98 + 3753 * i + 2 * j;
        if ( *(int16_t *)(v8 + 1711) < 50 )
          *(_WORD *)(v8 + 1711) += Random_1247A0(5u);
        v9 = 2 * j + 3753 * i + (uint8_t*)players_197F98;
        if ( *(int16_t *)(v9 + 1727) < 0 )
          *(_WORD *)(v9 + 1727) += Random_1247A0(5u);
        v10 = 3753 * i + (uint8_t*)players_197F98 + 2 * j;
        if ( *(int16_t *)(v10 + 1727) < 50 )
          *(_WORD *)(v10 + 1727) += Random_1247A0(5u);
        v11 = 2 * j + 3753 * i + (uint8_t*)players_197F98;
        if ( *(int16_t *)(v11 + 1727) < -200 )
          *(_WORD *)(v11 + 1727) = -200;
        v12 = 2 * j + 3753 * i + (uint8_t*)players_197F98;
        if ( *(int16_t *)(v12 + 1727) > 200 )
          *(_WORD *)(v12 + 1727) = 200;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAC je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00050FDF) --------------------------------------------------------
int GetPlayerRelation_50FDF( int a1, int a2)
{
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // eax

  if ( word_19A0E2 == 3 )
    return 0;
  v6 = 3753 * a1 + (uint8_t*)players_197F98;
  v5 = v6 + 2 * a2;
  LOWORD(v6) = *(_WORD *)(v5 + 1679);
  if ( (int16_t)v6 > *(int16_t *)(v5 + 1695) )
    LOWORD(v6) = *(_WORD *)(v5 + 1695);
  v7 = (uint8_t*)players_197F98 + 3753 * a1 + 2 * a2;
  if ( (int16_t)v6 > *(int16_t *)(v7 + 1711) )
    LOWORD(v6) = *(_WORD *)(v7 + 1711);
  v8 = 2 * a2 + (uint8_t*)players_197F98 + 3753 * a1;
  if ( (int16_t)v6 > *(int16_t *)(v8 + 1727) )
    LOWORD(v6) = *(_WORD *)(v8 + 1727);
  return v6;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (00051078) --------------------------------------------------------
void DeclareWar_51078( int a1, int a2)
{
  type_player *v4; // eax
  int v5; // eax
  type_player *v6; // eax
  int v7; // eax
  char *v8; // eax
  int v9; // edx
  int v10; // eax
  type_player *v11; // edx
  type_player *v12; // edx
  type_player *v13; // ebx
  int v14; // edx
  int v15; // ecx
  int v16; // edi
  int v17; // esi
  int v18; // ebx
  _BYTE *v19; // ebx
  int v20; // [esp+0h] [ebp-24h]
  int v21; // [esp+4h] [ebp-20h]
  int v22; // [esp+8h] [ebp-1Ch]
  int v23; // [esp+Ch] [ebp-18h]
  type_player *v24; // [esp+Ch] [ebp-18h]
  int v25; // [esp+10h] [ebp-14h]
  int v26; // [esp+18h] [ebp-Ch]
  int v27; // [esp+1Ch] [ebp-8h]
  char v28; // [esp+20h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = &players_197F98[a1];
  if ( v4->objective == 100 )
  {
    v5 = a2 + ((int)(intptr_t)v4);
    if ( !*(_BYTE *)(v5 + 1551) )
      *(_BYTE *)(v5 + 1551) = 1;
  }
  v6 = &players_197F98[a2];
  if ( v6->objective == 100 )
  {
    v7 = a1 + ((int)(intptr_t)v6);
    if ( !*(_BYTE *)(v7 + 1551) )
      *(_BYTE *)(v7 + 1551) = 1;
  }
  if ( a1 < numPlayers_199998 && a2 < numPlayers_199998 )
  {
    v27 = 3753 * a1;
    v25 = v27 + (uint8_t*)players_197F98;
    v8 = (char *)(a2 + v27 + (uint8_t*)players_197F98);
    if ( v8[1575] < 4 )
    {
      v26 = 3753 * a2;
      v20 = v26 + (uint8_t*)players_197F98;
      v8[1823] = 0;
      v21 = a1 + v20;
      *(_BYTE *)(v21 + 1823) = 0;
      v22 = 2 * a2 + v25;
      *(_WORD *)(v22 + 1775) = 0;
      v23 = 2 * a1 + v20;
      *(_WORD *)(v23 + 1775) = 0;
      *(_WORD *)(v22 + 1791) = 0;
      *(_WORD *)(v23 + 1791) = 0;
      v8[1807] = 0;
      *(_BYTE *)(v21 + 1807) = 0;
      CancelTradeTreaty_519AC(a1, a2);
      CancelResearchTreaty_5175B(a1, a2);
      CancelTribute_51C02(a1, a2);
      BreakTreaty_5138E(a1, a2);
      v9 = v26 + (uint8_t*)players_197F98;
      *(_BYTE *)(a2 + (uint8_t*)players_197F98 + v27 + 1567) -= 10;
      *(_BYTE *)(a1 + v9 + 1567) -= 10;
      v28 = -75 - Random_1247A0(0x19u);
      v24 = players_197F98;
      v10 = v27 + (uint8_t*)players_197F98;
      *(_BYTE *)(a2 + v10 + 1559) = v28;
      *(_BYTE *)(v26 + ((int)(intptr_t)v24) + a1 + 1559) = *(_BYTE *)(a2 + v10 + 1559);
      if ( *(_BYTE *)(v10 + 40) == 100 || (v11 = players_197F98, players_197F98[a2].objective == 100) )
      {
        if ( (uint8_t)difficulty_199CB0 >= 3u )
        {
          v13 = players_197F98;
          *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) = 6;
          *(_BYTE *)(a1 + 3753 * a2 + ((int)(intptr_t)v13) + 1575) = 6;
        }
        else
        {
          v12 = players_197F98;
          *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) = 5;
          *(_BYTE *)(a1 + ((int)(intptr_t)v12) + 3753 * a2 + 1575) = 5;
        }
      }
      else
      {
        *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) = 4;
        *(_BYTE *)(a1 + 3753 * a2 + ((int)(intptr_t)v11) + 1575) = 4;
      }
      v14 = a1;
      v15 = a2;
      v16 = (uint8_t*)players_197F98 + 3753 * a1;
      v17 = (uint8_t*)players_197F98 + 3753 * a2;
      v18 = v17 + 2 * v14;
      *(_WORD *)(v16 + 2 * v15 + 1679) = -200;
      *(_WORD *)(v18 + 1679) = -200;
      *(_WORD *)(v16 + 2 * v15 + 1695) = -200;
      *(_WORD *)(v18 + 1695) = -200;
      *(_WORD *)(v16 + 2 * v15 + 1711) = -200;
      *(_WORD *)(v18 + 1711) = -200;
      *(_WORD *)(v16 + 2 * v15 + 1727) = -130;
      *(_WORD *)(v18 + 1727) = -130;
      v19 = (_BYTE *)(v16 + v15);
      v19[2020] = -1;
      *(_BYTE *)(v14 + v17 + 2020) = -1;
      v19[1815] = 0;
      *(_BYTE *)(v14 + v17 + 1815) = 0;
      v19[1839] = 0;
      *(_BYTE *)(v14 + v17 + 1839) = 0;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (0005138E) --------------------------------------------------------
void BreakTreaty_5138E( int a1, int a2)
{
  int v2; // edi
  int v4; // esi
  _BYTE *v5; // eax
  char v6; // cl
  int16_t i; // ax
  int v8; // esi
  int v9; // eax
  int v10; // esi
  int v11; // eax
  char v12; // cl
  int v13; // eax
  _BYTE *v14; // eax
  int v15; // esi
  _BYTE *v16; // eax
  int v17; // esi
  int v18; // eax
  int v19; // eax
  int v20; // [esp+0h] [ebp-18h]
  int v21; // [esp+8h] [ebp-10h]
  int16_t v22; // [esp+14h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = (uint8_t*)players_197F98;
  if ( a2 < numPlayers_199998 && a1 < numPlayers_199998 )
  {
    v4 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
    if ( *(_BYTE *)(v4 + 1575) )
    {
      v5 = (_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2);
      if ( (char)v5[1575] < 4 )
      {
        v5[1831] = 1;
        v6 = v5[1575];
        ++v5[1823];
        v5[1759] = v6;
        *(_BYTE *)(v4 + 1839) = 0;
        v5[1839] = 0;
        v22 = 0;
        if ( *(_BYTE *)(v4 + 1575) == 1 )
          v22 = -20;
        if ( *(_BYTE *)(v2 + 3753 * a1 + a2 + 1575) == 2 )
          v22 = -40;
        if ( *(_BYTE *)(v2 + 3753 * a1 + a2 + 1575) == 3 )
          v22 = -40;
        if ( *(_BYTE *)(v2 + 3753 * a1 + 39) == 4 )
          v22 *= 3;
        *(_BYTE *)(v2 + 3753 * a1 + a2 + 1751) -= v22;
        for ( i = 0; i < numPlayers_199998; ++i )
        {
          if ( i != a1
            && i != a2
            && !*(_BYTE *)(v2 + 3753 * i + 36)
            && (*(_BYTE *)(i + v2 + 3753 * a1 + 1412) == 1 || *(_BYTE *)(i + v2 + 3753 * a2 + 1412) == 1) )
          {
            v8 = v2 + 3753 * i;
            if ( *(_BYTE *)(v8 + 39) == 4 )
              *(_BYTE *)(a1 + v8 + 2030) -= 20;
            else
              *(_BYTE *)(a1 + v8 + 2030) -= 10;
            v20 = a1 + v2 + 3753 * i;
            *(_BYTE *)(v20 + 2038) = a2;
            *(_BYTE *)(v20 + 2046) = *(_BYTE *)(v2 + 3753 * a1 + a2 + 1575);
          }
        }
        v9 = v2 + 3753 * a2;
        if ( *(_BYTE *)(v9 + 39) == 4 )
          *(_BYTE *)(a1 + v9 + 2030) -= 20;
        else
          *(_BYTE *)(a1 + v9 + 2030) -= 10;
        v10 = a1 + v2 + 3753 * a2;
        v11 = a2 + v2 + 3753 * a1;
        *(_BYTE *)(v10 + 2038) = a2;
        v12 = *(_BYTE *)(v11 + 1575);
        *(_BYTE *)(v10 + 2046) = v12;
        if ( v12 == 2 )
        {
          if ( *(char *)(v11 + 1567) - v22 >= -100 )
            *(_BYTE *)(v11 + 1567) -= v22;
          else
            *(_BYTE *)(v11 + 1567) = -100;
          v13 = v2 + 3753 * a1 + a2;
          if ( *(char *)(v13 + 1567) < -100 )
            *(_BYTE *)(v13 + 1567) = -100;
          *(_BYTE *)(a1 + v2 + 3753 * a2 + 1567) = *(_BYTE *)(a2 + v2 + 3753 * a1 + 1567);
        }
        if ( v22 )
        {
          v14 = (_BYTE *)(a2 + v2 + 3753 * a1);
          v14[1863] = v14[1575];
          v15 = a1 + v2 + 3753 * a2;
          *(_BYTE *)(v15 + 1863) = v14[1575];
          *(_BYTE *)(v15 + 1559) = v14[1559];
        }
        v16 = (_BYTE *)(a2 + v2 + 3753 * a1);
        v17 = a1 + v2 + 3753 * a2;
        v16[1575] = 0;
        *(_BYTE *)(v17 + 1575) = 0;
        v16[2020] = 0;
        *(_BYTE *)(v17 + 2020) = 0;
        if ( (char)v16[1559] < -100 )
          v16[1559] = -100;
        v21 = v2 + 3753 * a1;
        *(_BYTE *)(a1 + v2 + 3753 * a2 + 1559) = *(_BYTE *)(v21 + a2 + 1559);
        v18 = v21 + 2 * a2;
        *(_WORD *)(v18 + 1679) = -200;
        *(_WORD *)(v18 + 1695) = -200;
        *(_WORD *)(v18 + 1711) = -200;
        *(_WORD *)(v18 + 1727) = -200;
        v19 = v2 + 3753 * a2 + 2 * a1;
        *(_WORD *)(v19 + 1679) = -200;
        *(_WORD *)(v19 + 1695) = -200;
        *(_WORD *)(v19 + 1711) = -200;
        *(_WORD *)(v19 + 1727) = -200;
      }
    }
  }
  players_197F98 = v2;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0005175B) --------------------------------------------------------
void CancelResearchTreaty_5175B( int a1, int a2)
{
  int v4; // edx
  int v5; // eax
  type_player *v6; // edi
  _BYTE *v7; // eax
  _BYTE *v8; // edx
  int16_t v9; // dx
  int16_t v10; // dx
  int v11; // eax
  int v12; // eax
  int16_t v13; // cx
  int v14; // eax
  int v15; // eax
  int16_t i; // ax
  int v17; // [esp+4h] [ebp-14h]
  int16_t v18; // [esp+14h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a2 < numPlayers_199998 && a1 < numPlayers_199998 )
  {
    v4 = a1;
    v5 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
    if ( *(_BYTE *)(v5 + 1591) )
    {
      *(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + v4 + 1759) = 8;
      v18 = *(uint8_t *)(v5 + 1591);
      if ( *(char *)(v5 + 1559) < -100 )
        *(_BYTE *)(v5 + 1559) = -100;
      v6 = &players_197F98[a1];
      v7 = (_BYTE *)(((int)(intptr_t)v6) + a2);
      v8 = (_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2);
      v8[1559] = v7[1559];
      v7[1591] = 0;
      v8[1591] = 0;
      v7[2020] = 0;
      v8[2020] = 0;
      if ( (char)v8[1575] < 4 && v18 == 1 )
      {
        if ( v6->personality == 4 )
          v7[1751] -= 15;
        else
          v7[1751] -= 5;
        v9 = Random_1247A0(0x14u);
        v10 = Random_1247A0(0x14u) + v9;
        v11 = (uint8_t*)players_197F98 + 3753 * a1 + a2;
        if ( *(char *)(v11 + 1559) - v10 >= -100 )
          *(_BYTE *)(v11 + 1559) -= v10;
        else
          *(_BYTE *)(v11 + 1559) = -100;
        v12 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
        if ( *(char *)(v12 + 1559) < -100 )
          *(_BYTE *)(v12 + 1559) = -100;
        v17 = 3753 * a1;
        *(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + a1 + 1559) = *(_BYTE *)(a2 + v17 + (uint8_t*)players_197F98 + 1559);
        v13 = Random_1247A0(0x14u);
        v14 = a2 + v17 + (uint8_t*)players_197F98;
        if ( *(char *)(v14 + 1567) - v13 >= -100 )
          *(_BYTE *)(v14 + 1567) -= v13;
        else
          *(_BYTE *)(v14 + 1567) = -100;
        v15 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
        *(_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2 + 1567) = *(_BYTE *)(v15 + 1567);
        *(_BYTE *)(v15 + 1863) = 8;
        for ( i = 0; i < numPlayers_199998; ++i )
        {
          if ( i != a1 && i != a2 )
            *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + i + 1751) -= 5;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000519AC) --------------------------------------------------------
void CancelTradeTreaty_519AC( int a1, int a2)
{
  int v4; // eax
  type_player *v5; // edi
  _BYTE *v6; // eax
  _BYTE *v7; // edx
  int16_t v8; // dx
  int16_t v9; // dx
  int v10; // eax
  int v11; // eax
  int16_t v12; // cx
  int v13; // eax
  int v14; // eax
  int16_t i; // dx
  int v16; // [esp+14h] [ebp-8h]
  int16_t v17; // [esp+18h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a2 < numPlayers_199998 && a1 < numPlayers_199998 )
  {
    v16 = a1;
    v4 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
    if ( *(_BYTE *)(v4 + 1583) )
    {
      *(_BYTE *)(v16 + 3753 * a2 + (uint8_t*)players_197F98 + 1759) = 7;
      v17 = *(uint8_t *)(v4 + 1583);
      if ( *(char *)(v4 + 1559) < -100 )
        *(_BYTE *)(v4 + 1559) = -100;
      v5 = &players_197F98[a1];
      v6 = (_BYTE *)(((int)(intptr_t)v5) + a2);
      v7 = (_BYTE *)(a1 + 3753 * a2 + (uint8_t*)players_197F98);
      v7[1559] = v6[1559];
      v6[1583] = 0;
      v7[1583] = 0;
      v6[2020] = 0;
      v7[2020] = 0;
      if ( (char)v7[1575] < 4 && v17 == 1 )
      {
        if ( v5->personality == 4 )
          v6[1751] -= 15;
        else
          v6[1751] -= 5;
        v8 = Random_1247A0(0x14u);
        v9 = Random_1247A0(0x14u) + v8;
        v10 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
        if ( *(char *)(v10 + 1559) - v9 >= -100 )
          *(_BYTE *)(v10 + 1559) -= v9;
        else
          *(_BYTE *)(v10 + 1559) = -100;
        v11 = (uint8_t*)players_197F98 + 3753 * a1 + a2;
        if ( *(char *)(v11 + 1559) < -100 )
          *(_BYTE *)(v11 + 1559) = -100;
        *(_BYTE *)(a1 + 3753 * a2 + (uint8_t*)players_197F98 + 1559) = *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + a2 + 1559);
        v12 = Random_1247A0(0x14u);
        v13 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
        if ( *(char *)(v13 + 1567) - v12 >= -100 )
          *(_BYTE *)(v13 + 1567) -= v12;
        else
          *(_BYTE *)(v13 + 1567) = -100;
        v14 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
        *(_BYTE *)(a1 + 3753 * a2 + (uint8_t*)players_197F98 + 1567) = *(_BYTE *)(v14 + 1567);
        *(_BYTE *)(v14 + 1863) = 7;
        for ( i = 0; i < numPlayers_199998; ++i )
        {
          if ( i != a1 && i != a2 )
            *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + i + 1751) -= 5;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00051C02) --------------------------------------------------------
void CancelTribute_51C02( int a1, int a2)
{
  int v4; // edx
  int v5; // eax
  type_player *v6; // edi
  _BYTE *v7; // eax
  _BYTE *v8; // edx
  int16_t v9; // dx
  int16_t v10; // dx
  int v11; // eax
  int v12; // eax
  type_player *v13; // [esp+4h] [ebp-14h]
  int16_t v14; // [esp+14h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a2 < numPlayers_199998 && a1 < numPlayers_199998 )
  {
    v4 = (uint8_t*)players_197F98 + 3753 * a1;
    if ( v4 != -1599 )
    {
      ++*(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + a1 + 1823);
      v14 = *(_WORD *)(v4 + 2 * a2 + 1599);
      v5 = v4 + a2;
      if ( *(char *)(v5 + 1559) < -100 )
        *(_BYTE *)(v5 + 1559) = -100;
      v6 = &players_197F98[a1];
      v7 = (_BYTE *)(((int)(intptr_t)v6) + a2);
      v8 = (_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2);
      v13 = &players_197F98[a2];
      v8[1559] = v7[1559];
      *(_WORD *)(((int)(intptr_t)v6) + 2 * a2 + 1599) = 0;
      *(_WORD *)(2 * a1 + ((int)(intptr_t)v13) + 1599) = 0;
      v7[2020] = 0;
      v8[2020] = 0;
      if ( (char)v8[1575] < 4 && v14 > 0 )
      {
        if ( v6->personality == 4 )
          v7[1751] -= 20;
        else
          v7[1751] -= 10;
        v9 = Random_1247A0(0x32u);
        v10 = Random_1247A0(0x32u) + v9;
        v11 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
        if ( *(char *)(v11 + 1559) - v10 >= -100 )
          *(_BYTE *)(v11 + 1559) -= v10;
        else
          *(_BYTE *)(v11 + 1559) = -100;
        v12 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
        if ( *(char *)(v12 + 1559) < -100 )
          *(_BYTE *)(v12 + 1559) = -100;
        *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a2 + a1 + 1559) = *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1559);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00051DCE) --------------------------------------------------------
int sub_51DCE( int a1, int a2)
{
  int v2; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v2 = 100
     * (*(_DWORD *)((uint8_t*)players_197F98 + 3753 * a1 + 4 * a2 + 1516) + 1)
     / (*(_DWORD *)((uint8_t*)players_197F98 + 3753 * a2 + 4 * a1 + 1516) + 1);
  if ( v2 < 100 )
    result = -100 / (v2 + 1);
  else
    result = v2 + 1;
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    return -300;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00051E3B) --------------------------------------------------------
int sub_51E3B( int a1, int a2)
{
  int result; // eax
  int v5; // ebx
  int v6; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( !(uint16_t)sub_DCAEE(a1) )
    return 300;
  v5 = (int16_t)sub_DCAEE(a2);
  v6 = 100 * (v5 - (int16_t)sub_DCAEE(a1));
  result = v6 / (int16_t)sub_DCAEE(a1);
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    return -300;
  return result;
}


//----- (00051E98) --------------------------------------------------------
int sub_51E98( int a1, int a2)
{
  type_player *v2; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = &players_197F98[a1];
  if ( !v2->totalPop )
    return 300;
  result = 100 * ((int16_t)v2->totalPop - (int16_t)players_197F98[a2].totalPop) / (int16_t)v2->totalPop;
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    result = -300;
  if ( result )
  {
    if ( result >= 0 )
      return Random_1247A0(result);
    else
      return -Random_1247A0(-result);
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00051F0F) --------------------------------------------------------
int sub_51F0F(int a1, int a2)
{
  int v3; // ebx
  int v4; // ecx
  int v5; // eax
  int v6; // edx
  int v7; // [esp+4h] [ebp-8h]

  v3 = 0;
  v4 = 0;
  v5 = 0;
  v7 = 0;
  while ( v4 < numPlayers_199998 )
  {
    if ( *(_BYTE *)(v7 + (uint8_t*)players_197F98 + 40) != 100 )
    {
      v6 = 3753 * a2;
      if ( *(char *)(v4 + v6 + (uint8_t*)players_197F98 + 1575) >= 4 )
        v3 += *(int16_t *)(v6 + (uint8_t*)players_197F98 + v5 + 1775);
    }
    v7 += 3753;
    v5 += 2;
    ++v4;
  }
  /* wave 184: 51F7A - the ratio Hex-Rays lost, clamped to -300..300 */
  if ( v3 < 10 )
    v3 = 10;
  v6 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * (int16_t)a1 + 2 * (int16_t)a2 + 1775);
  if ( v6 < 10 )
    v6 = 10;
  if ( v6 > v3 )
    v6 = 100 - 100 * v6 / v3;
  else
    v6 = 100 * v3 / v6 - 100;
  if ( v6 > 300 )
    v6 = 300;
  if ( v6 < -300 )
    v6 = -300;
  return v6;   /* wave 184: 51FDE mov eax, ecx */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00051FE5) --------------------------------------------------------
int sub_51FE5( int a1, int a2)
{
  int v2; // ecx
  int v3; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = (uint8_t*)players_197F98 + 3753 * a1 + 2 * a2;
  if ( !*(_WORD *)(v3 + 1775) )
    return -300;
  result = 100
         * (*(int16_t *)((uint8_t*)players_197F98 + 3753 * a2 + 2 * v2 + 1775) - *(int16_t *)(v3 + 1775))
         / *(int16_t *)(v3 + 1775);
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    return -300;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00052049) --------------------------------------------------------
int sub_52049( int a1, int a2, int a3)
{
  type_player *v5; // edx
  int v6; // eax
  int16_t v7; // dx
  int v8; // eax
  int v9; // eax
  int16_t v10; // dx
  int result; // eax
  int v12; // [esp+0h] [ebp-Ch]
  type_player *v13; // [esp+4h] [ebp-8h]
  type_player *v14; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v12 = a1;
  v13 = players_197F98;
  v5 = &players_197F98[a1];
  *(_WORD *)(((int)(intptr_t)v5) + 2 * a2 + 1599) = a3;
  v6 = ((int)(intptr_t)v5) + a2;
  *(_BYTE *)(v6 + 1823) = 0;
  *(_BYTE *)(v12 + ((int)(intptr_t)v13) + 3753 * a2 + 1823) = 0;
  if ( v5->personality == 4 && *(_BYTE *)(v6 + 1831) == 1 )
    v7 = 6;
  else
    v7 = players_197F98[a1].personality;
  v14 = players_197F98;
  v8 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  *(_BYTE *)(v8 + 1839) += 2 * LOBYTE(word_18105C[v7]);
  v9 = ((int)(intptr_t)v14) + 3753 * a2;
  if ( *(_BYTE *)(v9 + 39) == 4 && *(_BYTE *)(a1 + v9 + 1831) == 1 )
    v10 = 6;
  else
    v10 = players_197F98[a2].personality;
  result = a1;
  *(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + a1 + 1839) += 2 * LOBYTE(word_18105C[v10]);
  return result;
}
// 18105C: using guessed type int16_t word_18105C[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00052150) --------------------------------------------------------
void SignResearchTreaty_52150( int a1, int a2)
{
  type_player *v4; // eax
  int16_t v5; // cx
  type_player *v6; // edi
  int v7; // eax
  int v8; // eax
  type_player *v9; // edi
  int16_t v10; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = &players_197F98[a1];
  if ( v4->personality == 4 && *(_BYTE *)(a2 + ((int)(intptr_t)v4) + 1831) == 1 )
    v5 = 6;
  else
    v5 = players_197F98[a1].personality;
  v6 = players_197F98;
  v7 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  *(_BYTE *)(v7 + 1839) += LOBYTE(word_18105C[v5]);
  v8 = ((int)(intptr_t)v6) + 3753 * a2;
  if ( *(_BYTE *)(v8 + 39) == 4 && *(_BYTE *)(a1 + v8 + 1831) == 1 )
    v10 = 6;
  else
    v10 = players_197F98[a2].personality;
  v9 = players_197F98;
  *(_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2 + 1839) += LOBYTE(word_18105C[v10]);
  StartResearchTreaty_101F82(((int)(intptr_t)v9) + 3753 * a1, a2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 18105C: using guessed type int16_t word_18105C[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005223F) --------------------------------------------------------
void SignTradeTreaty_5223F( int a1, int a2)
{
  type_player *v4; // eax
  int16_t v5; // cx
  type_player *v6; // edi
  int v7; // eax
  int v8; // eax
  type_player *v9; // edi
  int16_t v10; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = &players_197F98[a1];
  if ( v4->personality == 4 && *(_BYTE *)(a2 + ((int)(intptr_t)v4) + 1831) == 1 )
    v5 = 6;
  else
    v5 = players_197F98[a1].personality;
  v6 = players_197F98;
  v7 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  *(_BYTE *)(v7 + 1839) += LOBYTE(word_18105C[v5]);
  v8 = ((int)(intptr_t)v6) + 3753 * a2;
  if ( *(_BYTE *)(v8 + 39) == 4 && *(_BYTE *)(a1 + v8 + 1831) == 1 )
    v10 = 6;
  else
    v10 = players_197F98[a2].personality;
  v9 = players_197F98;
  *(_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2 + 1839) += LOBYTE(word_18105C[v10]);
  StartTradeTreaty_101EE3(((int)(intptr_t)v9) + 3753 * a1, a2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 18105C: using guessed type int16_t word_18105C[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005232E) --------------------------------------------------------
int sub_5232E( int a1, int a2, int a3)
{
  type_player *v4; // esi
  type_player *v5; // edi
  _BYTE *v6; // eax
  int v7; // esi
  int16_t v8; // si
  type_player *v9; // eax
  int result; // eax
  int16_t v11; // di
  int v12; // kr00_4
  int v13; // ebx
  int v14; // [esp+0h] [ebp-14h]
  type_player *v15; // [esp+4h] [ebp-10h]
  type_player *v16; // [esp+8h] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v14 = a1;
  v4 = players_197F98;
  v5 = &players_197F98[a1];
  v6 = (_BYTE *)(((int)(intptr_t)v5) + a2);
  v6[1575] = a3;
  v7 = v14 + 3753 * a2 + ((int)(intptr_t)v4);
  *(_BYTE *)(v7 + 1575) = a3;
  v6[1823] = 0;
  *(_BYTE *)(v7 + 1823) = 0;
  if ( v5->personality == 4 && v6[1831] == 1 )
    v8 = 6;
  else
    v8 = players_197F98[a1].personality;
  v9 = &players_197F98[a2];
  if ( v9->personality == 4 && (result = a1 + ((int)(intptr_t)v9), *(_BYTE *)(result + 1831) == 1) )
  {
    v11 = 6;
  }
  else
  {
    result = (uint8_t*)players_197F98;
    v11 = players_197F98[a2].personality;
  }
  if ( a3 == 1 )
  {
    v15 = players_197F98;
    v12 = word_18105C[v8];
    *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1839) += v12 / 2 + v12;
    v13 = a1 + 3753 * a2 + ((int)(intptr_t)v15);
    result = word_18105C[v11] / 2 + word_18105C[v11] + *(char *)(v13 + 1839);
    *(_BYTE *)(v13 + 1839) = result;
  }
  else if ( a3 == 2 )
  {
    v16 = players_197F98;
    *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1839) += 2 * LOBYTE(word_18105C[v8]);
    result = a1 + 3753 * a2 + ((int)(intptr_t)v16);
    *(_BYTE *)(result + 1839) += 2 * LOBYTE(word_18105C[v11]);
  }
  return result;
}
// 18105C: using guessed type int16_t word_18105C[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000524C3) --------------------------------------------------------
int LowerRelations_524C3( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = 3753 * a1 + (uint8_t*)players_197F98;
  *(_WORD *)(result + 2 * a2 + 1695) -= 10;
  *(_WORD *)(result + 2 * a2 + 1679) -= 10;
  *(_WORD *)(result + 2 * a2 + 1711) -= 10;
  *(_WORD *)(result + 2 * a2 + 1727) -= 10;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000524FB) --------------------------------------------------------
void MakePeace_524FB( int a1, int a2)
{
  int v3; // ecx
  int v4; // eax
  type_player *v5; // esi
  type_player *v6; // ecx
  int v7; // esi
  int v8; // edi
  int v9; // edx

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  v4 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  v5 = &players_197F98[a2];
  *(_BYTE *)(v4 + 1575) = 3;
  *(_BYTE *)(v3 + ((int)(intptr_t)v5) + 1575) = 3;
  *(_BYTE *)(v4 + 1559) += 50;
  if ( *(char *)(v4 + 1559) > 0 )
    *(_BYTE *)(v4 + 1559) = 0;
  v6 = players_197F98;
  *(_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2 + 1559) = *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1559);
  v7 = a2;
  *(_BYTE *)(3753 * a1 + ((int)(intptr_t)v6) + a2 + 1839) = 30;
  v8 = (uint8_t*)players_197F98 + 3753 * a2;
  v9 = (uint8_t*)players_197F98 + 3753 * a1;
  *(_BYTE *)(a1 + v8 + 1839) = 30;
  *(_BYTE *)(v9 + v7 + 1823) = 0;
  *(_BYTE *)(a1 + v8 + 1823) = 0;
  *(_WORD *)(v9 + 2 * v7 + 1775) = 0;
  *(_WORD *)(v8 + 2 * a1 + 1775) = 0;
  *(_WORD *)(v9 + 2 * v7 + 1791) = 0;
  *(_WORD *)(v8 + 2 * a1 + 1791) = 0;
  *(_BYTE *)(a1 + v8 + 1807) = 0;
  *(_BYTE *)(v9 + v7 + 1807) = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00052602) --------------------------------------------------------
void sub_52602()
{
  int16_t i; // dx
  int16_t j; // bx
  int v2; // esi
  _BYTE *v3; // eax

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = (uint8_t*)players_197F98 + 3753 * i;
      v3 = (_BYTE *)(v2 + j);
      if ( !v3[1412] )
      {
        *(_WORD *)(v2 + 2 * j + 1695) = 0;
        v3[1583] = 0;
        v3[1591] = 0;
      }
    }
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0005265E) --------------------------------------------------------
int CanProposeTreaty_5265E( int a1, int a2, unsigned int a3)
{
  char *v3; // eax
  _BOOL1 v4; // zf

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (char *)(a2 + 3753 * a1 + (uint8_t*)players_197F98);
  if ( v3[1575] == a3 )
    return 0;
  if ( a3 < 3u )
  {
    if ( !a3 )
      return 1;
    if ( a3 > 1u )
      return v3[1575] == 1;
    if ( v3[1575] < 4 )
    {
      v4 = v3[1575] == 2;
      return !v4;
    }
    return 0;
  }
  if ( a3 <= 3u )
    return v3[1575] >= 4;
  if ( a3 < 7u )
    return 1;
  if ( a3 > 7u )
  {
    if ( a3 != 8 )
      return 1;
    if ( v3[1575] < 4 )
    {
      v4 = v3[1591] == 1;
      return !v4;
    }
    return 0;
  }
  if ( v3[1575] >= 4 )
    return 0;
  v4 = v3[1583] == 1;
  return !v4;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005272D) --------------------------------------------------------
int sub_5272D(
        int a1, int a2, unsigned int a3,
        _WORD *a4,
        _WORD *a5,
        _WORD *a6,
        _WORD *a7,
        _WORD *a8,
        _WORD *a9)
{
  type_player *v11; // eax
  int v12; // eax
  int16_t v13; // ax
  type_player *v14; // eax
  int v15; // eax
  int v16; // edx
  int v17; // edx
  int v18; // eax
  int v19; // eax
  int v20; // edx
  int v21; // eax
  int v22; // edx
  type_player *v23; // eax
  int v24; // eax
  int v25; // edx
  type_player *v26; // eax
  int v27; // ecx
  int v28; // ebx
  int v29; // eax
  int v30; // ebx
  int16_t v31; // ax
  int16_t v32; // ax
  int16_t v33; // ax
  type_player *v34; // eax
  int16_t v36; // [esp+0h] [ebp-40h]
  int v37; // [esp+18h] [ebp-28h]
  int v38; // [esp+24h] [ebp-1Ch]
  int16_t v39; // [esp+38h] [ebp-8h]
  int v40; // [esp+3Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_40 (word ptr): read as a word */
  v36 = a1;   /* wave 181: v36 saved by the prologue (push eax) */
  v40 = 0;
  v39 = 4;
  *a5 = 0;
  if ( a3 < 3u )
  {
    if ( !a3 )
      return v40;
    if ( a3 > 1u )
    {
      v40 = sub_53146(v36, a2, (int16_t)(*(char *)(a2 + (uint8_t*)players_197F98 + 3753 * v36 + 1751) + 125), 0);
      if ( *(char *)(3753 * v36 + (uint8_t*)players_197F98 + a2 + 1559) < 50 )
        v40 = 0;
      switch ( (int16_t)v40 )
      {
        case 0:
          if ( Random_1247A0(4u) == 1 && *(_BYTE *)(3753 * v36 + (uint8_t*)players_197F98 + a2 + 1759) )
            goto LABEL_12;
          if ( Random_1247A0(4u) == 1 )
          {
            v14 = &players_197F98[v36];
            if ( v14->personality == 4 )
            {
              if ( *(_BYTE *)(a2 + ((int)(intptr_t)v14) + 1831) )
                goto LABEL_16;
            }
          }
          if ( Random_1247A0(4u) != 1 )
            goto LABEL_55;
          v15 = 3753 * v36;
          v16 = (uint8_t*)players_197F98;
LABEL_53:
          v17 = v15 + v16;
          v18 = a2;
          goto LABEL_54;
        case 1:
          goto LABEL_60;
        case 2:
          v39 = 8;
LABEL_60:
          if ( Random_1247A0(4u) != 1 || (uint16_t)sub_4F93B(v36, a2, v39, 0, 1, 1, 0) != 1 )
            goto LABEL_35;
          if ( !byte_19B584 )
            goto LABEL_29;
          *a5 = 3;
          *a9 = byte_19B584;
          v13 = v36;
          break;
        case 3:
          if ( Random_1247A0(4u) == 1 && *(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + v36 + 1767) )
            goto LABEL_41;
          *a4 = 132;
          return v40;
        default:
          return v40;
      }
    }
    else
    {
      v40 = sub_53146(v36, a2, 75, 0);
      switch ( (int16_t)v40 )
      {
        case 0:
          if ( Random_1247A0(4u) == 1 && *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * v36 + 1759) )
            goto LABEL_12;
          if ( Random_1247A0(4u) == 1 )
          {
            v11 = &players_197F98[v36];
            if ( v11->personality == 4 )
            {
              if ( *(_BYTE *)(a2 + ((int)(intptr_t)v11) + 1831) )
                goto LABEL_16;
            }
          }
          if ( Random_1247A0(4u) == 1 && *(_BYTE *)(3753 * v36 + (uint8_t*)players_197F98 + a2 + 2030) )
            goto LABEL_19;
          if ( Random_1247A0(4u) == 1 )
          {
            v12 = (uint8_t*)players_197F98 + 3753 * v36 + a2;
            if ( *(_BYTE *)(v12 + 1743) )
              goto LABEL_22;
          }
          goto LABEL_58;
        case 1:
          goto LABEL_24;
        case 2:
          v39 = 8;
LABEL_24:
          if ( Random_1247A0(2u) != 1 || (uint16_t)sub_4F93B(v36, a2, v39, 0, 1, 1, 0) != 1 )
            goto LABEL_35;
          if ( !byte_19B584 )
            goto LABEL_29;
          *a5 = 3;
          *a9 = byte_19B584;
          v13 = v36;
          break;
        case 3:
          if ( Random_1247A0(3u) == 1 && *(_BYTE *)(3753 * v36 + (uint8_t*)players_197F98 + a2 + 1575) == 2 )
            goto LABEL_38;
          if ( Random_1247A0(4u) == 1 && *(_BYTE *)(v36 + (uint8_t*)players_197F98 + 3753 * a2 + 1767) )
            goto LABEL_41;
          *a4 = 131;
          return v40;
        default:
          return v40;
      }
    }
    goto LABEL_28;
  }
  if ( a3 <= 3u )
  {
    v37 = a2;
    v27 = 100 - 25 * (int16_t)sub_50028(v36, a2);
    v28 = (int16_t)sub_50028(a2, v36);
    v29 = sub_500CF(v36, a2);   /* wave 184: the result was dropped */
    v30 = (v29 - 100) / 2 + v27 + 25 * v28;
    v31 = sub_DBDB8(v36, a2);   /* wave 184: the result was dropped */
    LOWORD(v30) = 100 * v31 + v30;
    v32 = sub_DBDB8(a2, v36);   /* wave 184: the result was dropped */
    v38 = 3753 * v36;
    LOWORD(v30) = v30
                - 50 * v32
                - *(char *)(v37 + v38 + (uint8_t*)players_197F98 + 2030)
                - *(char *)(v37 + v38 + (uint8_t*)players_197F98 + 1751);
    v33 = sub_51F0F(v36, a2);   /* wave 184: the result was dropped */
    v40 = sub_53146(
            v36,
            v37,
            (int16_t)(*(char *)(v37 + v38 + (uint8_t*)players_197F98 + 1559)
                    + v30
                    - v33
                    - (*(uint8_t *)(v37 + v38 + (uint8_t*)players_197F98 + 1815)
                     - 9)),
            g_orion150 && *Hook150_Eseg(0x23F0CF) == 1 ? 3 : 0);   /* 1.50 052FAD: sub_1E36C9 */
    if ( *(_BYTE *)(a2 + v38 + (uint8_t*)players_197F98 + 1815) < 0xAu )
      v40 = 0;
    switch ( (int16_t)v40 )
    {
      case 0:
        if ( Random_1247A0(4u) == 1 && *(_BYTE *)(3753 * v36 + (uint8_t*)players_197F98 + a2 + 1759) )
          goto LABEL_12;
        if ( Random_1247A0(4u) == 1 )
        {
          v34 = &players_197F98[v36];
          if ( v34->personality == 4 )
          {
            if ( *(_BYTE *)(a2 + ((int)(intptr_t)v34) + 1831) )
              goto LABEL_16;
          }
        }
        if ( Random_1247A0(4u) != 1 )
          goto LABEL_55;
        v16 = 3753 * v36;
        v15 = (uint8_t*)players_197F98;
        goto LABEL_53;
      case 1:
        goto LABEL_113;
      case 2:
        v39 = 8;
LABEL_113:
        if ( (uint16_t)sub_4F93B(v36, a2, v39, 1, 1, 1, 1) != 1 )
          goto LABEL_35;
        if ( !byte_19B584 )
          goto LABEL_29;
        *a5 = 3;
        *a9 = byte_19B584;
        v13 = v36;
        break;
      case 3:
        if ( Random_1247A0(4u) == 1 && *(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + v36 + 1767) )
          goto LABEL_41;
        *a4 = 135;
        return v40;
      default:
        return v40;
    }
LABEL_28:
    *a4 = 170;
    sub_54CC0(v13, a2);
LABEL_29:
    if ( word_19B580 )
    {
      *a5 = 1;
      *a7 = word_19B580;
      *a4 = 170;
      sub_54CC0(v36, a2);
    }
    if ( word_19B582 != -1 )
    {
      *a5 = 2;
      *a8 = word_19B582;
      *a4 = 170;
      sub_54CC0(v36, a2);
    }
    if ( byte_19B587 )
    {
      *a5 = 4;
      *a6 = (uint8_t)byte_19B587;
      *a4 = 170;
      sub_54CC0(v36, a2);
    }
    return v40;
  }
  if ( a3 < 7u )
    return v40;
  if ( a3 > 7u )
  {
    if ( a3 != 8 )
      return v40;
    v24 = sub_53146(v36, a2, 40, g_orion150 && *Hook150_Eseg(0x23F0CF) == 1);   /* 1.50 052DB5: sub_1E36A1 */
    v25 = 3753 * v36;
    v40 = v24;
    if ( (_WORD)v24 )
    {
      if ( (uint16_t)v24 > 2u )
      {
        if ( (_WORD)v24 != 3 )
          return v40;
        if ( Random_1247A0(3u) != 1 || *(_BYTE *)(a2 + v25 + (uint8_t*)players_197F98 + 1575) != 2 )
        {
          if ( Random_1247A0(4u) != 1 || !*(_BYTE *)(v36 + 3753 * a2 + (uint8_t*)players_197F98 + 1767) )
          {
            *a4 = 134;
            return v40;
          }
LABEL_41:
          *a4 = 137;
          return v40;
        }
LABEL_38:
        *a4 = 136;
        return v40;
      }
LABEL_35:
      v40 = 0;
LABEL_58:
      *a4 = 138;
      return v40;
    }
    if ( Random_1247A0(4u) != 1 || !*(_BYTE *)(a2 + v25 + (uint8_t*)players_197F98 + 1759) )
    {
      if ( Random_1247A0(4u) != 1
        || (v26 = &players_197F98[v36], v26->personality != 4)
        || !*(_BYTE *)(a2 + ((int)(intptr_t)v26) + 1831) )
      {
        if ( Random_1247A0(4u) != 1 )
          goto LABEL_55;
        v18 = (uint8_t*)players_197F98 + 3753 * v36;
        v17 = a2;
LABEL_54:
        if ( !*(_BYTE *)(v17 + v18 + 2030) )
        {
LABEL_55:
          if ( Random_1247A0(4u) != 1 )
            goto LABEL_58;
          v19 = 3753 * v36;
          v20 = (uint8_t*)players_197F98;
          goto LABEL_57;
        }
LABEL_19:
        *a4 = 141;
        return v40;
      }
LABEL_16:
      *a4 = 140;
      return v40;
    }
LABEL_12:
    *a4 = 139;
    return v40;
  }
  v21 = sub_53146(v36, a2, 60, g_orion150 && *Hook150_Eseg(0x23F0CF) == 1);   /* 1.50 052C42: sub_1E36B5 */
  v22 = 3753 * v36;
  v40 = v21;
  if ( (_WORD)v21 )
  {
    if ( (uint16_t)v21 <= 2u )
      return 0;
    if ( (_WORD)v21 != 3 )
      return v40;
    if ( Random_1247A0(3u) != 1 || *(_BYTE *)(a2 + v22 + (uint8_t*)players_197F98 + 1575) != 2 )
    {
      if ( Random_1247A0(4u) != 1 || !*(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + v36 + 1767) )
      {
        *a4 = 133;
        return v40;
      }
      goto LABEL_41;
    }
    goto LABEL_38;
  }
  if ( Random_1247A0(4u) == 1 && *(_BYTE *)(a2 + v22 + (uint8_t*)players_197F98 + 1759) )
    goto LABEL_12;
  if ( Random_1247A0(4u) == 1 )
  {
    v23 = &players_197F98[v36];
    if ( v23->personality == 4 )
    {
      if ( *(_BYTE *)(a2 + ((int)(intptr_t)v23) + 1831) )
        goto LABEL_16;
    }
  }
  if ( Random_1247A0(4u) == 1 && *(_BYTE *)(3753 * v36 + (uint8_t*)players_197F98 + a2 + 2030) )
    goto LABEL_19;
  if ( Random_1247A0(4u) != 1 )
    goto LABEL_58;
  v20 = 3753 * v36;
  v19 = (uint8_t*)players_197F98;
LABEL_57:
  v12 = v19 + v20 + a2;
  if ( !*(_BYTE *)(v12 + 1743) )
    goto LABEL_58;
LABEL_22:
  *a4 = *(uint8_t *)(v12 + 1743) + 141;
  return v40;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19B580: using guessed type int16_t word_19B580;
// 19B582: using guessed type int16_t word_19B582;
// 19B584: using guessed type char byte_19B584;
// 19B587: using guessed type char byte_19B587;


//----- (00053146) --------------------------------------------------------
int sub_53146( int a1, int a2, int a3, int a4)
{
  int v6; // edx
  int v7; // eax
  type_player *v8; // eax
  char *v9; // ebx
  int v10; // eax
  int v11; // edx
  int v12; // edx
  int v13; // edx
  int v14; // edx
  int v15; // edx
  type_player *v16; // eax
  int16_t v17; // ax
  int16_t v18; // bx
  int v20; // [esp+0h] [ebp-18h]
  char *v21; // [esp+Ch] [ebp-Ch]
  int v22; // [esp+10h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v6 = 3753 * a1 + (uint8_t*)players_197F98;
  v7 = v6 + a2;
  v20 = v6;
  LOWORD(v6) = *(char *)(v7 + 1751);
  v22 = v6;
  LOWORD(v6) = *(char *)(v7 + 1559);
  LOWORD(v7) = *(char *)(v7 + 2030);
  v21 = (char *)(v7 + v6 + v22);
  if ( *(_BYTE *)(v20 + 39) == 4 )
    v21 += v7;
  v8 = &players_197F98[a1];
  if ( v8->personality == 4 && *(_BYTE *)(a2 + ((int)(intptr_t)v8) + 1831) == 1 )
    LOWORD(a3) = a3 - word_180CD8;
  else
    LOWORD(a3) = a3 - word_180CCC[players_197F98[a1].personality];
  v9 = &v21[Random_1247A0(0x64u) - a3];
  switch ( a4 )
  {
    case 0:
      LOWORD(v9) = *(_WORD *)((uint8_t*)players_197F98 + 3753 * a1 + 2 * a2 + 1679) + (_WORD)v9;
      break;
    case 1:
      LOWORD(v9) = *(_WORD *)((uint8_t*)players_197F98 + 3753 * a1 + 2 * a2 + 1695) + (_WORD)v9;
      break;
    case 2:
      LOWORD(v9) = *(_WORD *)(2 * a2 + 3753 * a1 + (uint8_t*)players_197F98 + 1711) + (_WORD)v9;
      break;
    case 3:
      LOWORD(v9) = *(_WORD *)(2 * a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1727) + (_WORD)v9;
      break;
    default:
      break;
  }
  LowerRelations_524C3(a1, a2);
  v10 = 2 * a2;
  v11 = 3753 * a1;
  switch ( a4 )
  {
    case 0:
      v12 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v12 + 1679) -= Random_1247A0(0x1Eu) + 20;
      break;
    case 1:
      v13 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v13 + 1695) -= Random_1247A0(0x1Eu) + 20;
      break;
    case 2:
      v14 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v14 + 1711) -= Random_1247A0(0x32u) + 20;
      break;
    case 3:
      v15 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v15 + 1727) -= Random_1247A0(0x32u) + 50;
      break;
    default:
      break;
  }
  v16 = &players_197F98[a2];
  if ( (uint8_t)v16->traits[20] )
  {
    LOWORD(v9) = (_WORD)v9 + 50;
  }
  else if ( (uint8_t)v16->traits[19] )
  {
    LOWORD(v9) = (_WORD)v9 - 50;
  }
  if ( (uint8_t)players_197F98[a2].traits[25] )
    LOWORD(v9) = (_WORD)v9 + 25;
  if ( players_197F98[a2].techs[200] == 3 )
    LOWORD(v9) = (_WORD)v9 + 30;
  v17 = sub_E5E09(a2);
  v18 = v17 + (_WORD)v9;
  if ( v18 < -75 )
    return 0;
  if ( v18 < -50 )
    return 2;
  if ( v18 >= 0 )
    return 3;
  return 1;
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 180CD8: using guessed type int16_t word_180CD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000533F4) --------------------------------------------------------
int sub_533F4( int a1, int a2, _WORD *a3)
{
  int v5; // ecx
  unsigned int v6; // edx
  type_player *v7; // ebx
  int result; // eax
  signed int v10; // [esp+4h] [ebp-8h]
  int v11; // [esp+8h] [ebp-4h]
  unsigned int v12; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = a2;
  v11 = sub_51DCE(a2, a1);
  v12 = Random_1247A0(0xC8u) - v11;
  v6 = v12 - 50 * sub_50028(a2, a1);
  v10 = word_180DB8[players_197F98[v5].personality];
  if ( (int)Random_1247A0(0x64u) <= v10 && (int16_t)v6 > 100 )
  {
    DeclareWar_51078(a1, v5);
    *a3 = 155;
  }
  *a3 = (players_197F98[a2].personality == 4) + 153;
  v7 = players_197F98;
  result = (uint8_t*)players_197F98 + 3753 * a1;
  *(_BYTE *)(a2 + result + 1831) = 1;
  *(_BYTE *)(a1 + 3753 * a2 + ((int)(intptr_t)v7) + 1831) = 1;
  return result;
}
// 180DB8: using guessed type int16_t word_180DB8[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000534C9) --------------------------------------------------------
void sub_534C9( int a1, int a2, _WORD *a3)
{
  int v4; // ecx
  int v5; // esi
  unsigned int v6; // edx
  int v7; // eax
  signed int v9; // [esp+4h] [ebp-8h]
  int v10; // [esp+8h] [ebp-4h]
  unsigned int v11; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = a1;
  v10 = sub_51DCE(a2, a1);
  v11 = Random_1247A0(0xC8u) - v10;
  v5 = 3753 * a2;
  v6 = v11 - 50 * sub_50028(a2, v4);
  v9 = word_180DB8[*(uint8_t *)(v5 + (uint8_t*)players_197F98 + 39)];
  if ( (int)Random_1247A0(0x64u) <= v9 && (int16_t)v6 > 100 )
  {
    v7 = v4 + v5 + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v7 + 1575) == 1 || *(_BYTE *)(v7 + 1575) == 2 )
    {
      BreakTreaty_5138E(a1, a2);
      *a3 = 159;
    }
  }
  *a3 = 158;
}
// 180DB8: using guessed type int16_t word_180DB8[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005356C) --------------------------------------------------------
void sub_5356C( int a1, int a2, _WORD *a3)
{
  int v4; // ecx
  int v5; // esi
  unsigned int v6; // edx
  int v7; // eax
  signed int v9; // [esp+4h] [ebp-8h]
  int v10; // [esp+8h] [ebp-4h]
  unsigned int v11; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = a1;
  v10 = sub_51DCE(a2, a1);
  v11 = Random_1247A0(0xC8u) - v10;
  v5 = 3753 * a2;
  v6 = v11 - 50 * sub_50028(a2, v4);
  v9 = word_180DB8[*(uint8_t *)(v5 + (uint8_t*)players_197F98 + 39)];
  if ( (int)Random_1247A0(0x64u) <= v9 && (int16_t)v6 > 100 )
  {
    v7 = v4 + v5 + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v7 + 1575) == 1 || *(_BYTE *)(v7 + 1575) == 2 )
    {
      BreakTreaty_5138E(a1, a2);
      *a3 = 157;
    }
  }
  *a3 = 156;
}
// 180DB8: using guessed type int16_t word_180DB8[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005360F) --------------------------------------------------------
int sub_5360F( int a1, int a2, _WORD *a3)
{
  int v6; // ebx
  int v7; // edx
  unsigned int v8; // edx
  int v9; // eax
  int result; // eax
  signed int v11; // [esp+0h] [ebp-8h]
  unsigned int v12; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v6 = a2;
  v7 = sub_51DCE(a2, a1);
  v12 = Random_1247A0(0xC8u) - v7;
  v8 = v12 - 50 * sub_50028(v6, a1);
  v11 = word_180DB8[players_197F98[v6].personality];
  if ( (int)Random_1247A0(0x96u) <= v11 && (int16_t)v8 > 75 )
  {
    DeclareWar_51078(a1, v6);
    *a3 = 173;
  }
  v9 = 3753 * a2;
  LOWORD(v9) = *(_BYTE *)((uint8_t*)players_197F98 + v9 + 39) == 4;
  result = v9 + 171;
  *a3 = result;
  return result;
}
// 180DB8: using guessed type int16_t word_180DB8[10];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000536BC) --------------------------------------------------------
int sub_536BC( int a1, int a2, _WORD *a3)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = (uint8_t*)players_197F98 + 3753 * a2;
  if ( *(_BYTE *)(result + 39) == 4
    && !*(_BYTE *)(a2 + 3753 * a1 + (uint8_t*)players_197F98 + 1831)
    && ((result += a1, *(_BYTE *)(result + 1575) == 1) || *(_BYTE *)(result + 1575) == 2) )
  {
    *a3 = 66;
  }
  else
  {
    *a3 = 160;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00053723) --------------------------------------------------------
void sub_53723( int a1, int a2, int a3, int a4, _WORD *a5)
{
  int v7; // ebx
  int v8; // ebx
  int v9; // eax
  int16_t v10; // ax
  int v11; // ecx
  int v12; // ecx
  unsigned int v13; // edx
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // ebx
  int v19; // eax
  type_player *v20; // [esp+0h] [ebp-20h]
  int v21; // [esp+4h] [ebp-1Ch]
  type_player *v22; // [esp+Ch] [ebp-14h]
  int v23; // [esp+14h] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v20 = players_197F98;
  *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a2 + a1 + 1767) = a3;
  v7 = 0;
  switch ( a3 )
  {
    case 1:
      *a5 = 163;
      v8 = *(_DWORD *)(((int)(intptr_t)v20) + 3753 * a1 + 180);
      if ( v8 < 10 )
        v8 = 10;
      v7 = a4 / v8 / 10;
      if ( v7 > 8 )
        v7 = 8;
      break;
    case 2:
      v7 = 2;
      *a5 = 162;
      break;
    case 3:
      v23 = 1;
      v21 = 0;
      *a5 = 161;
      v9 = 0;
      do
      {
        if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + v21 + 279) == 3
          && (uint8_t)byte_17D91A[23 * *(int16_t *)((char *)&word_17E07F + v9)] > v23 )
        {
          v23 = (uint8_t)byte_17D91A[23 * *(int16_t *)((char *)&word_17E07F + v9)];
        }
        ++v21;
        v9 += 13;
      }
      while ( v21 < 204 );
      v7 = 5 * (uint8_t)byte_17D91A[23 * *(int16_t *)((char *)&word_17E07F + 13 * a4)] / v23;
      break;
    case 4:
      *a5 = 164;
      v10 = (int16_t)GetPopulationAtStar_E5B69(a1, a4);   /* 53851 cwde */
      v7 = v10 / 2 + 1;
      break;
    default:
      break;
  }
  if ( v7 )
  {
    v22 = players_197F98;
    v11 = 2 * a2 + (uint8_t*)players_197F98 + 3753 * a1;
    *(int16_t *)(v11 + 2071) /= (int16_t)v7;
    v12 = 2 * a1 + ((int)(intptr_t)v22) + 3753 * a2;
    *(int16_t *)(v12 + 2071) /= (int16_t)v7;
  }
  v13 = (Random_1247A0(4u) + 4) * v7;
  v14 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  if ( (int)(v13 + *(char *)(v14 + 1559)) <= 100 )
    *(_BYTE *)(v14 + 1559) += v13;
  else
    *(_BYTE *)(v14 + 1559) = 100;
  v15 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  if ( *(char *)(v15 + 1559) > 100 )
    *(_BYTE *)(v15 + 1559) = 100;
  v16 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  if ( v7 + *(char *)(v16 + 1567) <= 100 )
    *(_BYTE *)(v16 + 1567) += v7;
  else
    *(_BYTE *)(v16 + 1567) = 100;
  v17 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
  if ( *(char *)(v17 + 1567) > 100 )
    *(_BYTE *)(v17 + 1567) = 100;
  v18 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  v19 = a1 + 3753 * a2 + (uint8_t*)players_197F98;
  *(_BYTE *)(v19 + 1567) = *(_BYTE *)(v18 + 1567);
  *(_BYTE *)(v19 + 1559) = *(_BYTE *)(v18 + 1559);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4EB00 je epilog funkce */
}
// 17E07F: using guessed type int16_t word_17E07F;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000539D9) --------------------------------------------------------
void sub_539D9( int a1, int a2, int a3, int a4, _WORD *a5, _WORD *a6)
{
  int v6; // edi
  int v7; // ebx
  int v8; // ebx
  int v9; // edx
  unsigned int v10; // ebx
  int v11; // ebx
  int16_t v12; // ax
  int v13; // eax
  int16_t v14; // bx
  int v15; // ebx
  int16_t v16; // ax
  int v17; // eax
  int v18 = 0; // eax
  int v19; // eax
  int16_t v20; // ax
  int v21; // eax
  int v22; // eax
  type_player *v23; // edx
  int v24; // eax
  int v25; // edx
  int v26; // ebx
  int v27; // eax
  int v28; // eax
  int v29; // edi
  char v30; // dl
  int v31; // [esp+0h] [ebp-38h]
  int v32; // [esp+14h] [ebp-24h]
  int v33; // [esp+18h] [ebp-20h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v6 = a2;
  v33 = a1;
  v7 = (int16_t)sub_51DCE(a1, a2);
  v8 = sub_51E98(v33, a2) + v7;
  v9 = (v8 + (int16_t)sub_51E3B(v33, a2)) / 3;
  v10 = v9 + Random_1247A0(0xC8u);
  v11 = GetPlayerRelation_50FDF(v33, v6) + v10;
  if ( players_197F98[v6].personality == 4 && *(_BYTE *)(3753 * v33 + (uint8_t*)players_197F98 + v6 + 1831) == 1 )
    v12 = word_180CD8;
  else
    v12 = word_180CCC[players_197F98[a2].personality];
  LOWORD(v11) = 2 * v12 + v11;
  switch ( a3 )
  {
    case 0:
      v13 = a4 + 3753 * a2 + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v13 + 1575) == 1 )
      {
        v14 = v11 - 75;
      }
      else if ( *(_BYTE *)(v13 + 1575) == 2 )
      {
        v14 = v11 - 150;
      }
      else
      {
        v14 = v11 - 25;
      }
      v15 = v14 - *(char *)(a4 + (uint8_t*)players_197F98 + 3753 * a2 + 1559) / 2;
      v16 = sub_51DCE(a2, a4);
      v11 = (int16_t)v15
          - ((int)(v16 - (__CFSHL__((uint64_t)v16 >> 32, 2) + 4 * ((uint64_t)v16 >> 32))) >> 2);
      if ( players_197F98[a4].objective != 100 )
        LOWORD(v11) = v11 - 25;
      break;
    case 1:
      v17 = 3753 * a4;
      LOWORD(v11) = v11 - (word_180CCC[*(uint8_t *)((uint8_t*)players_197F98 + v17 + 39)] + 80);
      if ( *(_BYTE *)((uint8_t*)players_197F98 + v17 + 40) == 100 )
        LOWORD(v11) = 0;
      break;
    case 2:
      LOWORD(v18) = 2 * *(char *)((uint8_t*)players_197F98 + 3753 * a2 + a4 + 1559);
      goto LABEL_16;
    case 3:
    case 5:
    case 8:
      LOWORD(v11) = v11 - 50;
      break;
    case 4:
      LOWORD(v11) = v11 - 150;
      break;
    case 6:
      v19 = sub_FC845(a1, a4);   /* wave 182: 0x53BB8 */
      v18 = 100 * v19 / (int16_t)sub_DCAEE(a1);
      goto LABEL_16;
    case 7:
      v31 = (int16_t)players_197F98[a2].totalPop;
      v20 = (int16_t)GetPopulationAtStar_E5B69(a2, a4);   /* 53BFA cwde */
      v18 = 1000 * v20 / v31;
      if ( (int16_t)v18 > 300 )
        LOWORD(v18) = 300;
LABEL_16:
      LOWORD(v11) = v11 - v18;
      break;
    default:
      break;
  }
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  v21 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
  if ( *(_BYTE *)(v21 + 1575) == 1 || *(_BYTE *)(v21 + 1575) == 2 )
  {
    if ( (int16_t)v11 < -100 || sub_53E96(a2, a1) == 6 )
    {
LABEL_26:
      *a6 = 165;
      DeclareWar_51078(a1, a2);
LABEL_36:
      *a5 = 0;
      goto LABEL_46;
    }
    v32 = 3753 * a2;
    v22 = 3753 * a1;
    if ( (int16_t)v11 < -50 )
    {
      v23 = players_197F98;
      ++*(_BYTE *)(a2 + (uint8_t*)players_197F98 + v22 + 1823);
      ++*(_BYTE *)(a1 + ((int)(intptr_t)v23) + v32 + 1823);
      *a6 = 166;
      BreakTreaty_5138E(a1, a2);
      CancelResearchTreaty_5175B(a1, a2);
      CancelTradeTreaty_519AC(a1, a2);
      goto LABEL_36;
    }
    if ( (int16_t)v11 < -25 )
    {
      v24 = a2 + (uint8_t*)players_197F98 + v22;
      v25 = v32 + (uint8_t*)players_197F98;
      ++*(_BYTE *)(v24 + 1823);
      ++*(_BYTE *)(v25 + a1 + 1823);
      *(_BYTE *)(v24 + 1567) -= 10;
      if ( *(char *)(v24 + 1567) < -100 )
        *(_BYTE *)(v24 + 1567) = -100;
      v26 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
      v27 = a1 + (uint8_t*)players_197F98 + 3753 * a2;
LABEL_33:
      *(_BYTE *)(v27 + 1567) = *(_BYTE *)(v26 + 1567);
      *a6 = 167;
      goto LABEL_36;
    }
    if ( (v11 & 0x8000u) != 0 )
      goto LABEL_35;
  }
  else
  {
    if ( (int16_t)v11 < -150 || sub_53E96(a2, a1) == 6 )
      goto LABEL_26;
    if ( (int16_t)v11 < -75 )
    {
      v28 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
      v29 = a1 + (uint8_t*)players_197F98 + 3753 * a2;
      ++*(_BYTE *)(v28 + 1823);
      ++*(_BYTE *)(v29 + 1823);
      *(_BYTE *)(v28 + 1567) -= 10;
      if ( *(char *)(v28 + 1567) < -100 )
        *(_BYTE *)(v28 + 1567) = -100;
      v26 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
      v27 = 3753 * a2 + (uint8_t*)players_197F98 + a1;
      goto LABEL_33;
    }
    if ( (v11 & 0x8000u) != 0 )
    {
LABEL_35:
      *a6 = 168;
      goto LABEL_36;
    }
    if ( (int16_t)v11 <= 0 )
    {
LABEL_46:
      if ( *a5 == 1 && a3 == 5 )
      {
        v30 = Random_1247A0(0x32u) + 10;
        *(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + a4 + 2054) = Random_1247A0(0x32u) + v30;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4E9FD je epilog funkce */
    }
  }
  *a6 = 169;
  *a5 = 1;
  goto LABEL_46;
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 180CD8: using guessed type int16_t word_180CD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00053E96) --------------------------------------------------------
int16_t sub_53E96( int a1, int a2)
{
  type_player *v3; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = &players_197F98[a1];
  if ( v3->personality == 4 && *(_BYTE *)(a2 + ((int)(intptr_t)v3) + 1831) == 1 )
    return 6;
  else
    return players_197F98[a1].personality;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00053EDB) --------------------------------------------------------
void sub_53EDB()
{
  int16_t i; // si
  type_player *v1; // eax
  int16_t v2; // dx
  int v3; // edx
  int v4; // edx
  int v5; // ebx
  int v6; // eax
  type_player *v7; // edx
  _BYTE *v8; // eax
  int v9; // edi
  int16_t v10; // ax
  int v11; // edi
  int v12; // ebx
  signed int v13; // edx
  int v14; // ebx
  int v15; // edx
  type_player *v16; // edi
  int v17; // eax
  int v18; // edx
  int16_t k; // bx
  signed int v20; // edx
  int16_t j; // bx
  int v22; // ebx
  unsigned int v23; // edx
  int v24; // eax
  int v25; // edi
  char v26; // cl
  int v27; // eax
  int16_t v28; // dx
  int16_t v29; // ax
  int v30; // eax
  int v31; // edi
  int v32; // ecx
  int v33; // edi
  int v34; // edi
  _WORD v35[32]; // [esp+0h] [ebp-6Ch] BYREF
  int v36; // [esp+40h] [ebp-2Ch]
  int v37; // [esp+44h] [ebp-28h]
  int v38; // [esp+48h] [ebp-24h]
  int v39; // [esp+4Ch] [ebp-20h]
  int v40; // [esp+50h] [ebp-1Ch]
  int v41; // [esp+54h] [ebp-18h]
  int v42; // [esp+58h] [ebp-14h]
  int v43; // [esp+5Ch] [ebp-10h]
  int v44; // [esp+60h] [ebp-Ch]
  int v45 = 0; // [esp+64h] [ebp-8h]
  int v46; // [esp+68h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    if ( i >= numPlayers_199998 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
    v1 = &players_197F98[i];
    if ( v1->objective != 100 && !v1->eliminated )
    {
      v2 = 0;
      v46 = 0;
      LOWORD(v45) = 0;
      while ( (int16_t)v45 < numPlayers_199998 )
      {
        if ( *(char *)((int16_t)v45 + (uint8_t*)players_197F98 + 3753 * i + 1575) >= 4 )
        {
          if ( players_197F98[(int16_t)v45].objective == 100 )
            ++v2;
          else
            ++v46;
        }
        LOWORD(v45) = v45 + 1;
      }
      if ( *(int16_t *)((uint8_t*)players_197F98 + 3753 * i + 1991) == -1 && v2 <= 0 )
      {
        LOWORD(v45) = 0;
        while ( (int16_t)v45 < numPlayers_199998 )
        {
          v4 = (int16_t)v45;
          v5 = 3753 * i + (uint8_t*)players_197F98;
          v6 = v5 + 2 * (int16_t)v45;
          if ( *(int16_t *)(v6 + 2103) == -1 )
          {
            *(_WORD *)(v6 + 2119) = 0;
            *(_DWORD *)(v5 + 4 * v4 + 2135) = 0;
          }
          LOWORD(v45) = v45 + 1;
        }
        LOWORD(v45) = 0;
        while ( (int16_t)v45 < numPlayers_199998 )
        {
          v41 = (int16_t)v45;
          v7 = &players_197F98[(int16_t)v45];
          if ( v7->objective != 100
            || (v42 = i, v8 = (_BYTE *)(v41 + 3753 * i + (uint8_t*)players_197F98), (char)v8[1575] >= 4)
            || v8[1429] != 1
            || v8[1412] != 1
            || v7->eliminated
            || v8[1871] == 1
            || v8[1871] == 2
            || v8[1871] == 3 )
          {
            v35[(int16_t)v45] = 0;
          }
          else
          {
            v9 = v41;
            v10 = sub_544A1(v42, v41, &v35[v41 + 24], &v35[v41 + 8], (int)&v35[v41 + 16]);   /* wave 184: 54092 result */
            v35[v9] = v10;
          }
          LOWORD(v45) = v45 + 1;
        }
        LOWORD(v45) = 0;
LABEL_68:
        if ( (int16_t)v45 >= numPlayers_199998 )
          continue;
        v11 = 3753 * i;
        v12 = (int16_t)v45;
        if ( *(_BYTE *)(v11 + (uint8_t*)players_197F98 + (int16_t)v45 + 1839) )
        {
          v13 = word_181070[sub_53E96(i, v45)];
          if ( (int)Random_1247A0(0x64u) > v13 )
          {
            if ( v35[v12] )
            {
              *(_BYTE *)(v11 + (uint8_t*)players_197F98 + 2070) = Random_1247A0(0x14u) + 20;
LABEL_67:
              LOWORD(v45) = v45 + 1;
              goto LABEL_68;
            }
          }
        }
        v44 = (int16_t)v45;
        v14 = (int16_t)v45;
        if ( v35[v14] == 2 )
        {
          v39 = i;
          if ( sub_53E96(i, v44) != 4 )
          {
            v15 = v44;
            v16 = players_197F98;
            v43 = 3753 * v39;
            v17 = (uint8_t*)players_197F98 + 3753 * v39;
            *(_BYTE *)(v44 + v17 + 2191) = 0;
            *(_BYTE *)(v39 + ((int)(intptr_t)v16) + 3753 * v15 + 2191) = 0;
            v18 = v17 + v14 * 2;
            if ( *(int16_t *)(v17 + v14 * 2 + 2103) == -1
              || (v40 = (int16_t)v35[v14 + 24], *(_DWORD *)(v17 + 4 * v44 + 2135) <= v40) )
            {
              players_197F98[i].unknown1599[471] = Random_1247A0(0x14u) + 20;
              if ( (int16_t)v46 > 0 )
              {
                v20 = (uint8_t)difficulty_199CB0;
                if ( (int)Random_1247A0(4u) < v20 )
                {
                  for ( j = 0; j < numPlayers_199998; ++j )
                  {
                    if ( players_197F98[j].objective != 100
                      && *(char *)(j + 3753 * i + (uint8_t*)players_197F98 + 1575) >= 4 )
                    {
                      MakePeace_524FB(i, j);
                    }
                  }
                }
              }
            }
            else if ( *(int16_t *)(v18 + 2119) > 0 )
            {
              *(_WORD *)(v17 + 1991) = *(_WORD *)(v18 + 2103);
              *(_BYTE *)(v17 + 1993) = v35[v14 + 8];
              *(_BYTE *)(v43 + (uint8_t*)players_197F98 + 2070) = Random_1247A0(0x14u) + 20;
              if ( (int16_t)v46 > 0 )
              {
                for ( k = 0; k < numPlayers_199998; ++k )
                {
                  if ( players_197F98[k].objective != 100
                    && *(char *)(k + (uint8_t*)players_197F98 + 3753 * i + 1575) >= 4 )
                  {
                    MakePeace_524FB(i, k);
                  }
                }
              }
            }
            goto LABEL_67;
          }
        }
        v22 = (int16_t)v45;
        v23 = 2 * (int16_t)v45;
        v37 = 3753 * (int16_t)v45;
        if ( v35[v23 / 2] == 1 )
        {
          v38 = i;
          v40 = 3753 * i;
          v24 = (uint8_t*)players_197F98 + v40;
          v25 = i + v37 + (uint8_t*)players_197F98;
          *(_BYTE *)((int16_t)v45 + v24 + 2191) = 0;
          *(_BYTE *)(v25 + 2191) = 0;
          *(_BYTE *)(v22 + v24 + 2183) = v35[v23 / 2 + 8];
          v26 = Random_1247A0(0x14u);
          v27 = v40 + (uint8_t*)players_197F98;
          *(_BYTE *)(v27 + 2070) = v26 + 20;
          *(_WORD *)(v23 + v27 + 1631) = 10000;
          *(_BYTE *)(v22 + v27 + 1615) = 0;
          v28 = v22;
          *(_BYTE *)(v22 + v27 + 1623) = 106;
          v29 = v38;
        }
        else if ( v35[(int16_t)v45] == 3 )
        {
          v38 = i;
          v36 = 3753 * i;
          v30 = (uint8_t*)players_197F98 + v36;
          v31 = i + v37 + (uint8_t*)players_197F98;
          *(_BYTE *)((int16_t)v45 + v30 + 2191) = 0;
          *(_BYTE *)(v31 + 2191) = 0;
          *(_WORD *)(v30 + v23 + 1631) = 10000;
          *(_BYTE *)(v22 + v30 + 1615) = 0;
          *(_BYTE *)(v22 + v30 + 1623) = 105;
          *(_BYTE *)(v36 + (uint8_t*)players_197F98 + 2070) = Random_1247A0(0x14u) + 10;
          v29 = v38;
          v28 = v22;
        }
        else
        {
          if ( v35[(int16_t)v45] != 4 )
            goto LABEL_67;
          v36 = i;
          v40 = 3753 * i;
          v38 = (uint8_t*)players_197F98 + v40;
          v32 = (uint8_t*)players_197F98 + v40;
          v33 = v37 + (uint8_t*)players_197F98;
          *(_BYTE *)(v32 + 1995) = v45;
          v34 = v36 + v33;
          *(_BYTE *)(v22 + v32 + 2191) = 0;
          *(_BYTE *)(v34 + 2191) = 0;
          *(_WORD *)(v32 + v23 + 1631) = 10000;
          *(_BYTE *)(v22 + v32 + 1615) = 0;
          *(_BYTE *)(v22 + v32 + 1623) = 124;
          *(_BYTE *)(v40 + (uint8_t*)players_197F98 + 2070) = Random_1247A0(0x14u) + 20;
          v29 = v36;
          v28 = v22;
        }
        sub_54CC0(v29, v28);
        goto LABEL_67;
      }
      v3 = 3753 * i;
      if ( !*(_BYTE *)(v3 + (uint8_t*)players_197F98 + 2070) )
        *(_WORD *)(v3 + (uint8_t*)players_197F98 + 1991) = -1;
    }
  }
}
// 181070: using guessed type int16_t word_181070[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000544A1) --------------------------------------------------------
int sub_544A1( int a1, int a2, int16_t *a3, int16_t *a4, int a5)
{
  int v_ret = 0; // ebx - wave 184: the answer (54B2B xor ebx, ebx)
  int v7; // eax
  int v8; // eax
  int v9; // ebx
  int v10; // ebx
  int v11; // eax
  type_player *v12; // eax
  int v13; // ecx
  int v14; // edx
  signed int v15; // edx
  int v16; // eax
  int v17; // eax
  int v18; // eax
  signed int v19; // edx
  int v20; // ecx
  int v21; // eax
  int v22; // ebx
  int v23; // eax
  int v24; // eax
  int v25; // eax
  int v26; // eax
  int16_t i; // dx
  type_player *v28; // eax
  int16_t v29; // ax
  int16_t v30; // dx
  int v31; // eax
  type_player *v32; // eax
  int16_t v33; // ax
  int v34; // eax
  int v35; // ebx
  int v36; // ebx
  int v37; // edx
  int v38; // edx
  int v39; // eax
  int v40; // eax
  int v41; // edx
  int16_t j; // ax
  int16_t *v43; // edx
  int16_t v44; // ax
  signed int v45; // edx
  int v46; // [esp+0h] [ebp-50h]
  int v47; // [esp+8h] [ebp-48h]
  int v48; // [esp+10h] [ebp-40h]
  int v49; // [esp+14h] [ebp-3Ch]
  int16_t v52; // [esp+20h] [ebp-30h]
  int v53; // [esp+24h] [ebp-2Ch]
  int16_t v54; // [esp+28h] [ebp-28h]
  int16_t v55; // [esp+2Ch] [ebp-24h]
  int v56; // [esp+30h] [ebp-20h]
  int16_t v57; // [esp+34h] [ebp-1Ch]
  unsigned int v58; // [esp+3Ch] [ebp-14h]
  int16_t v59; // [esp+40h] [ebp-10h]
  int16_t v60; // [esp+44h] [ebp-Ch]
  int16_t v61; // [esp+48h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v7 = (uint8_t*)players_197F98 + 3753 * a1 + a2;
  if ( *(char *)(v7 + 1559) > 49 )
  {
    v8 = *(char *)(v7 + 1559);
    v9 = 5;
  }
  else
  {
    v8 = *(char *)(v7 + 1559);
    v9 = 10;
  }
  v53 = v8 / v9;
  v10 = v8 / v9;
  v47 = 3753 * a1;
  v11 = a2 + v47 + (uint8_t*)players_197F98;
  v54 = 67;
  v61 = 200;
  if ( *(char *)(v11 + 1823) > 0 && *(_BYTE *)(v11 + 1743) )
  {
    v49 = -10 * *(char *)(v11 + 1823);
    v46 = word_180CF0[sub_53E96(a1, a2)];
    if ( (int16_t)(v49 / v46) < (int16_t)v10 )
    {
      v53 = v49 / v46;
      v54 = *(uint8_t *)(v47 + (uint8_t*)players_197F98 + a2 + 1743) + 70;
    }
    v10 += v49 / v46;
  }
  v12 = &players_197F98[a1];
  if ( v12->unknown1420[130] == 1 )
  {
    if ( v12->objective == 2 || (v13 = (int16_t)v12->totalPop, v13 > (int16_t)sub_E5B17(a2) / 2) )
    {
      LOWORD(v53) = -150;
      v10 = -150;
      v54 = 114;
    }
  }
  if ( players_197F98[a1].personality == 3 )
  {
    v14 = (uint8_t)difficulty_199CB0 + 1;
    if ( (int)Random_1247A0(0xC8u) <= v14 )
    {
      LOWORD(v53) = -150;
      v10 = -150;
      v54 = 109;
      v61 = 100;
    }
  }
  v15 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * a1 + 2028);
  if ( (int)Random_1247A0(0x64u) < v15 )
  {
    LOWORD(v53) = -150;
    v10 = -150;
    v54 = 119;
  }
  v48 = 3753 * a1;
  if ( *(_BYTE *)(v48 + (uint8_t*)players_197F98 + 39) == 1 )
  {
    v16 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
    if ( v16 >= 100 )
    {
      v17 = (uint8_t*)players_197F98 + v48 + 4 * a2;
      if ( *(int *)(v17 + 2135) >= 200 && *(int16_t *)((uint8_t*)players_197F98 + v48 + 2 * a2 + 2103) != -1 )
      {
        v18 = -*(_DWORD *)(v17 + 2135) / 20;
        if ( (int16_t)v18 < (int16_t)v53 )
        {
          v54 = 115;
          LOWORD(v53) = v18;
        }
        v10 += v18;
      }
    }
  }
  if ( !players_197F98[a1].personality )
  {
    v19 = (int16_t)sub_DCB47(a1, a2);
    if ( (int)Random_1247A0(0x190u) <= v19 )
    {
      LOWORD(v53) = -150;
      v10 = -150;
      v54 = 121;
    }
  }
  v20 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
  v21 = 3 * *(char *)(v20 + 2030) / 5;
  if ( (int16_t)v21 < (int16_t)v53 && *(char *)(v20 + 2038) != -1 )
  {
    LOWORD(v53) = 3 * *(char *)(v20 + 2030) / 5;
    if ( *(char *)(v20 + 2038) == a1 )
      v54 = 177;
    else
      v54 = 176;
  }
  v22 = v21 + v10;
  v23 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
  if ( v23 >= 300 || (v24 = (int16_t)players_197F98[a1].totalPop, 2 * v24 >= 3 * v24) )
  {
    if ( players_197F98[a1].personality != 5 )
    {
      v25 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
      v26 = -v25 / 40;
      if ( (int16_t)v26 < (int16_t)v53 )
      {
        v54 = 112;
        LOWORD(v53) = v26;
      }
      v61 = 150;
      v22 += v26;
    }
  }
  v60 = 0;
  v52 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v28 = &players_197F98[i];
    if ( v28->objective != 100 && !v28->eliminated )
    {
      ++v60;
      if ( i != a1 && v52 < (int16_t)v28->totalPop )
        v52 = v28->totalPop;
    }
  }
  if ( v60 < 3 && (int16_t)players_197F98[a1].totalPop > v52 || v60 == 1 )
  {
    if ( (int16_t)v53 > -10 )
    {
      v54 = 178;
      LOWORD(v53) = -10;
    }
    v61 = 150;
    v22 -= 10;
  }
  v29 = stardate_192FD8 + 30535;
  if ( (int16_t)(stardate_192FD8 + 30535) >= 100 )
  {
    v59 = v29 < 350 ? stardate_192FD8 + 30495 : 309;
    v57 = *(uint8_t *)((uint8_t*)players_197F98 + 3753 * a1 + v29 + 2971)
        - *(uint8_t *)(v59 + (uint8_t*)players_197F98 + 3753 * a1 + 2971);
    v30 = *(uint8_t *)(v29 + 3753 * a2 + (uint8_t*)players_197F98 + 2971)
        - *(uint8_t *)(v59 + 3753 * a2 + (uint8_t*)players_197F98 + 2971);
    if ( v30 > v57 )
    {
      v31 = (v57 - v30) / 2;
      if ( (int16_t)v31 < (int16_t)v53 )
      {
        v54 = 117;
        LOWORD(v53) = (v57 - v30) / 2;
      }
      v22 += v31;
    }
  }
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1575) == 1 )
    v22 += 10;
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1575) == 2 )
    v22 += 20;
  v32 = &players_197F98[a1];
  if ( v32->personality == 4 && *(_BYTE *)(a2 + ((int)(intptr_t)v32) + 1831) == 1 )
    v33 = 6;
  else
    v33 = players_197F98[a1].personality;
  LOWORD(v22) = word_181080[v33] + v22;
  if ( players_197F98[a2].techs[200] == 3 )
    v22 += 5;
  if ( (uint8_t)players_197F98[a2].traits[20] == 1 )
    v22 += 10;
  v34 = sub_E5E09(a2);
  v35 = v34 + v22;
  LOWORD(v34) = (uint8_t)difficulty_199CB0;
  v36 = v35 + 15 - v34;
  if ( (v36 & 0x8000u) != 0 )
  {
    v38 = 3753 * a1 + (uint8_t*)players_197F98;
    LOWORD(v38) = *(uint8_t *)(a2 + v38 + 2191);
    v56 = -v36 * v38;
  }
  else
  {
    v37 = *(uint8_t *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 2191);
    v56 = v37 / ISqrt_134C92((int16_t)v36 * (int16_t)v36 * (int16_t)v36 + 5);
  }
  v39 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
  if ( (*(_BYTE *)(v39 + 1575) == 1 || *(_BYTE *)(v39 + 1575) == 2) && sub_53E96(a1, a2) == 4 )
    LOWORD(v56) = 0;
  v40 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
  v58 = v40 / 40 + Random_1247A0(3u) - 1;
  if ( (int16_t)v58 < 1 )
    LOWORD(v58) = 1;
  if ( !(uint16_t)sub_4F93B(a1, a2, v58, 1, 1, 1, 1) )
    LOWORD(v58) = 0;
  if ( (int)Random_1247A0(0x64u) <= (int16_t)v56 && *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 2191) >= 0xAu )
  {
    v41 = (uint8_t)difficulty_199CB0;
    if ( (int)(v41 + Random_1247A0(0x10u)) >= 16 || (int16_t)v58 <= 0 || (int16_t)v53 == -150 )
    {
      v_ret = 2;   /* wave 184: 54CB1 */
      *a3 = v61;
      v43 = a4;
      v44 = v54;
      goto LABEL_106;
    }
    v55 = 1;
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      if ( players_197F98[a1].totalPop < players_197F98[j].totalPop && j != a1 )
        v55 = 0;
    }
    if ( (int)Random_1247A0(4u) <= 3 && v55 == 1 && word_19A0E2 == 1 && (int16_t)v58 > 3 )
    {
      v_ret = 4;   /* wave 184: 54C20 */
      *a3 = v61;
      v43 = a4;
      v44 = v54;
LABEL_106:
      *v43 = v44;
      goto LABEL_107;
    }
    if ( !(uint8_t)players_197F98[a1].traits[19] && !(uint8_t)players_197F98[a2].traits[19] )
    {
      v45 = Random_1247A0(4u);
      if ( v45 <= ISqrt_134C92((int16_t)v58 + 4) )
      {
        v_ret = 1;   /* wave 184: 54C9B */
        *a3 = v61;
        v43 = a4;
        v44 = v54;
      }
      else
      {
        v_ret = 3;   /* wave 184: 54C85 */
        *a3 = v61;
        v43 = a4;
        v44 = v54;
      }
      goto LABEL_106;
    }
  }
LABEL_107:
  return v_ret;   /* wave 184: 54CB9 mov eax, ebx */
}
// 180CF0: using guessed type int16_t word_180CF0[50];
// 181080: using guessed type int16_t word_181080[8];
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (00054CC0) --------------------------------------------------------
int sub_54CC0( int a1, int a2)
{
  int v2; // ebx
  type_player *v3; // edi
  int v4; // esi
  char v5; // cl
  int v6; // eax
  int v7; // edi
  char v8; // dl
  int result; // eax
  int16_t v10; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = players_197F98;
  v4 = (uint8_t*)players_197F98 + 3753 * a1;
  *(_BYTE *)(a2 + v4 + 1887) = byte_19B584;
  v5 = byte_19B587;
  *(_BYTE *)(a2 + v4 + 1895) = byte_19B587;
  v6 = v4 + 2 * a2;
  *(_WORD *)(v6 + 1911) = word_19B580;
  LOWORD(v4) = word_19B582;
  v7 = 3753 * a2 + ((int)(intptr_t)v3);
  *(_WORD *)(v6 + 1975) = word_19B582;
  v8 = byte_19B584;
  *(_BYTE *)(v7 + v2 + 1895) = v5;
  result = v2;
  *(_BYTE *)(v7 + v2 + 1887) = v8;
  v10 = word_19B580;
  *(_WORD *)(v7 + 2 * v2 + 1975) = v4;
  *(_WORD *)(v7 + 2 * v2 + 1911) = v10;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19B580: using guessed type int16_t word_19B580;
// 19B582: using guessed type int16_t word_19B582;
// 19B584: using guessed type char byte_19B584;
// 19B587: using guessed type char byte_19B587;


//----- (00054D4D) --------------------------------------------------------
int sub_54D4D( int a1, int a2)
{
  int v3; // ecx
  type_player *v4; // edx
  int result; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  v4 = players_197F98;
  *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 2191) = 0;
  result = ((int)(intptr_t)v4) + 3753 * a2;
  *(_BYTE *)(v3 + result + 2191) = 0;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


