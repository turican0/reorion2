#include <stdarg.h>
#include "orion_common.h"

/* ship lists, fleet heads (0x5D393 - 0x5DEFD) */

//----- (0005D393) --------------------------------------------------------
bool ShipHasWorkingSpecial_5D393( int a1, int a2)
{
  int v2; // esi
  int v3; // ecx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 129 * a1;
  v3 = 0;
  if ( (uint16_t)GetBit_1276F0(v2 + ((uint8_t*)ships_197F9C) + 23, a2) )
    return (uint16_t)GetBit_1276F0(v2 + ((uint8_t*)ships_197F9C) + 118, a2) == 0;
  return v3;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (0005D3DB) --------------------------------------------------------
char sub_5D3DB( int a1)
{
  char v2; // cl

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 0;
  if ( ShipHasWorkingSpecial_5D393(a1, 31) || ShipHasWorkingSpecial_5D393(a1, 6) || ShipHasWorkingSpecial_5D393(a1, 23) )
    return 1;
  return v2;
}


//----- (0005D41E) --------------------------------------------------------
void RebuildShipList_5D41E()
{
  int16_t v0; // bx
  _BYTE *v1; // eax
  int16_t i; // bx
  int16_t j; // bx
  int16_t k; // di
  int v5; // edx
  int v6; // eax
  int16_t m; // ax
  int16_t v8; // dx
  int v9; // eax
  int16_t v10; // dx
  int v11; // eax
  int16_t n; // dx
  _DWORD *v13; // [esp+0h] [ebp-10h]
  int16_t v14; // [esp+8h] [ebp-8h]
  char v15; // [esp+Ch] [ebp-4h]

  v0 = 0;
  v13 = (_DWORD*)AllocateFirstBlock_110CEE(dword_192EE8, 500);
  while ( v0 < numShips_199994 )
  {
    v1 = (char *)v13 + v0++;
    *v1 = 0;
  }
  numFleetHeads_199A02 = 0;
  word_1999F6 = 0;
  for ( i = 0; i < numShips_199994; ++i )
  {
    if ( (int8_t)ships_197F9C[i].status >= 3 )
      *((_BYTE *)v13 + i) = 1;
  }
  for ( j = 0; j < numShips_199994; ++j )
  {
    if ( *((_BYTE *)v13 + j) != 1 )
    {
      v15 = 0;
      for ( k = 0; k < numFleetHeads_199A02 && !v15; ++k )
      {
        v5 = ((uint8_t*)ships_197F9C) + 129 * j;
        v6 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[k]) + ((uint8_t*)ships_197F9C);
        if ( *(_WORD *)(v5 + 101) == *(_WORD *)(v6 + 101)
          && *(_WORD *)(v5 + 103) == *(_WORD *)(v6 + 103)
          && *(_WORD *)(v5 + 105) == *(_WORD *)(v6 + 105)
          && *(_BYTE *)(v5 + 99) == *(_BYTE *)(v6 + 99) )
        {
          for ( m = fleetHeads_192248[k]; m != -1; m = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * m) )
            v14 = m;
          v8 = word_1999F6;
          *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v14) = word_1999F6;
          v9 = 5 * v8;
          *(int16_t *)((char *)&shipListNext_1975D6 + v9) = -1;
          v15 = 1;
          byte_1975D8[v9] = 0;
          ++word_1999F6;
          *(int16_t *)((char *)&shipList_1975D4 + v9) = j;
        }
      }
      if ( !v15 )
      {
        v10 = word_1999F6;
        fleetHeads_192248[numFleetHeads_199A02] = word_1999F6;
        v11 = 5 * v10;
        *(int16_t *)((char *)&shipListNext_1975D6 + v11) = -1;
        ++word_1999F6;
        byte_1975D8[v11] = 0;
        ++numFleetHeads_199A02;
        *(int16_t *)((char *)&shipList_1975D4 + v11) = j;
      }
    }
  }
  if ( !(uint8_t)players_197F98[currentPlayer_19999C].traits[27] )
    sub_5D953();
  for ( n = 0; n < numFleetHeads_199A02; ++n )
    sub_5DDE0(fleetHeads_192248[n]);
}
// 5D52B: v14 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999F6: using guessed type int16_t word_1999F6;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0005D618) --------------------------------------------------------
void sub_5D618()
{
  int16_t i; // si
  int16_t j; // cx
  int v2; // edx
  int16_t v3; // ax
  int16_t v4; // di
  int v5; // ecx

  for ( i = 0; i < numFleetHeads_199A02; ++i )
  {
    for ( j = 0; j < 15; ++j )
    {
      v2 = j;
      DebugPrint_121CE5(15 * i, v2, (int)asc_178FA4);
    }
    v3 = fleetHeads_192248[i];
    v4 = 0;
    do
    {
      v5 = 5 * v3;
      sub_121D19(15 * i, v4, *(int16_t *)((char *)&shipList_1975D4 + v5), v5);
      v3 = *(int16_t *)((char *)&shipListNext_1975D6 + v5);
      ++v4;
    }
    while ( v3 != -1 && v4 < 20 );
  }
  DebugPause_6497C();
  return;   /* vlna 75: loc_5D612 = pop edi/esi/edx/ecx/ebx / retn */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0005D689) --------------------------------------------------------
int16_t sub_5D689( int a1, int a2, int a3)
{
  int16_t v3; // si
  int16_t i; // dx
  int v5; // eax
  int16_t v6; // ax
  int v7; // ebx
  int16_t v8; // dx
  int16_t v9; // di
  int16_t v10; // si
  int v11; // ebx
  int v12; // ecx
  int v13; // ebx
  int v14; // ecx
  int16_t v19; // [esp+Ch] [ebp-8h]
  int16_t v20; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_14 (word ptr): read as a word */
  v3 = -1;
  for ( i = 0; i < a3; ++i )
  {
    v19 = 1;
    v5 = a1;
    v20 = -1;
LABEL_3:
    v6 = fleetHeads_192248[v5];
    while ( v6 != -1 && v19 == 1 )
    {
      if ( v6 == *(_WORD *)(a2 + 2 * i) )
      {
        v19 = 0;
        if ( v6 == fleetHeads_192248[a1] )
          fleetHeads_192248[a1] = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v6);
        else
          *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v20) = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v6);
        if ( v3 == -1 )
        {
          v3 = v6;
          fleetHeads_192248[numFleetHeads_199A02] = v6;
        }
        else
        {
          v7 = 5 * v3;
          v3 = v6;
          *(int16_t *)((char *)&shipListNext_1975D6 + v7) = v6;
        }
        *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v6) = -1;
        if ( v20 == -1 )
        {
          v5 = a1;
          goto LABEL_3;
        }
        v6 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v20);
      }
      else
      {
        v20 = v6;
        v6 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v6);
      }
    }
  }
  if ( v3 == -1 )
    return -1;
  v8 = fleetHeads_192248[numFleetHeads_199A02];
  v9 = -1;
  v10 = v8;
  while ( v8 != -1 )
  {
    v9 = v8;
    v10 = -1;
    v8 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v8);
  }
  while ( v8 != -1 )
  {
    v11 = numFleetHeads_199A02;
    if ( v10 == fleetHeads_192248[v11] )
    {
      v12 = 5 * v9;
      *(int16_t *)((char *)&shipListNext_1975D6 + v12) = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v8);
      *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v8) = fleetHeads_192248[v11];
      fleetHeads_192248[v11] = v8;
      v10 = v8;
      v8 = *(int16_t *)((char *)&shipListNext_1975D6 + v12);
    }
    else
    {
      v13 = 5 * v9;
      *(int16_t *)((char *)&shipListNext_1975D6 + v13) = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v8);
      v14 = 5 * v10;
      *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v8) = *(int16_t *)((char *)&shipListNext_1975D6 + v14);
      *(int16_t *)((char *)&shipListNext_1975D6 + v14) = v8;
      v10 = v8;
      v8 = *(int16_t *)((char *)&shipListNext_1975D6 + v13);
    }
  }
  return numFleetHeads_199A02++;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0005D87C) --------------------------------------------------------
void sub_5D87C( int a1, int a2)
{
  int16_t i; // ax
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  for ( i = fleetHeads_192248[a1]; i != -1; i = *(int16_t *)((char *)&shipListNext_1975D6 + v3) )
  {
    v3 = 5 * i;
    ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + v3)].star = a2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x5D615 je epilog funkce */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;


//----- (0005D953) --------------------------------------------------------
void sub_5D953_131()
{
  int i; // esi
  int16_t v1; // di
  int v2; // eax
  int v3; // ebx
  int16_t v4; // ax
  int16_t v5; // ax
  int v6; // eax
  int v7; // eax
  int16_t v8; // bx
  int16_t m; // cx
  int v10; // eax
  int v11; // ecx
  int v12; // edx
  int v13; // ebx
  int v14; // ebx
  int16_t v15; // bx
  _BYTE *v16; // ebx
  int v17; // [esp+Ch] [ebp-20h]
  int16_t v18; // [esp+10h] [ebp-1Ch]
  int16_t k; // [esp+14h] [ebp-18h]
  int16_t v20; // [esp+18h] [ebp-14h]
  int16_t j; // [esp+1Ch] [ebp-10h]
  int16_t v22; // [esp+20h] [ebp-Ch]
  int16_t v23; // [esp+28h] [ebp-4h]

  v20 = 2;
  if ( g_orion150 && players_197F98[currentPlayer_19999C].techs[157] == 3 )   /* 1.50 05D975: sub_1E483D */
    v20 = *Hook150_Eseg(0x23CC11);
  if ( players_197F98[currentPlayer_19999C].techs[181] == 3 )
    v20 = 4;
  if ( players_197F98[currentPlayer_19999C].techs[116] == 3 )
    v20 = 6;
  if ( players_197F98[currentPlayer_19999C].techs[160] == 3 )
    v20 = 9;
  for ( i = 0; ; ++i )
  {
    if ( (int16_t)i >= numFleetHeads_199A02 )
    {
      // PORT (vlna 75): `JUMPOUT(0x5D611)` je NO-OP, takze se `for (i = 0; ; ++i)`
      // nikdy neukoncil - `fleetHeads_192248[i]` se cetlo mimo pole a generovani
      // vesmiru spadlo. `locret_5D611` je `leave / pop edi/esi/edx/ecx/ebx /
      // retn`, tedy navrat.
      return;
    }
    v23 = *(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[(int16_t)i]);
    if ( ships_197F9C[v23].owner != currentPlayer_19999C )
      break;
LABEL_61:
    ;
  }
  v1 = -300;
  for ( j = 0; j < numColonies_199996; ++j )
  {
    v17 = 361 * j;
    if ( *(char *)(v17 + (uint8_t*)colonies_192B18) == currentPlayer_19999C )
    {
      v2 = 113 * planets_1930D4[*(int16_t *)(v17 + (uint8_t*)colonies_192B18 + 2)].star;
      v3 = ((int16_t)ApproxDistance_134637(
                       ships_197F9C[v23].x,
                       ships_197F9C[v23].y,
                       *(_WORD *)(((uint8_t*)stars_19306C) + v2 + 15),
                       *(_WORD *)(((uint8_t*)stars_19306C) + v2 + 17))
          + 29)
         / 30;
      if ( (_WORD)v3 )
      {
        v4 = v20;
        if ( *(_BYTE *)(v17 + (uint8_t*)colonies_192B18 + 350) )
          v4 = v20 + (g_orion150 ? *(uint16_t *)Hook150_Eseg(0x23CC0C) : 2);   /* 1.50 05D9D0: sub_1E0465 */
        if ( colonies_192B18[j].buildings[8] )
          v4 += 4;
        if ( colonies_192B18[j].buildings[41] )
          v4 += 6;
        v5 = v4 - v3;
        if ( v5 > v1 )
          v1 = v5;
      }
      else
      {
        v1 = Hook150_CodeDw(0x5DAA0, 1000);
      }
    }
  }
  for ( k = 0; k < numShips_199994; ++k )
  {
    v6 = ((uint8_t*)ships_197F9C) + 129 * k;
    if ( *(char *)(v6 + 99) == currentPlayer_19999C && *(char *)(v6 + 100) < 3 )
    {
      v7 = ((int16_t)ApproxDistance_134637(
                       ships_197F9C[v23].x,
                       ships_197F9C[v23].y,
                       *(_WORD *)(v6 + 103),
                       *(_WORD *)(v6 + 105))
          + 29)
         / 30;
      if ( (_WORD)v7 )
      {
        v8 = v20 - v7;
        if ( ShipHasWorkingSpecial_5D393(k, 5) )
          v8 += g_orion150 ? *(uint16_t *)Hook150_Eseg(0x23CC08) : 2;   /* 1.50 05DB9C: sub_1E0476 */
        if ( g_orion150 && ShipHasWorkingSpecial_5D393(k, 28) )
          v8 += *(uint16_t *)Hook150_Eseg(0x23CC0A);
        if ( v8 > v1 )
          v1 = v8;
      }
      else
      {
        v1 = Hook150_CodeDw(0x5DB82, 1000);
      }
    }
  }
  v22 = -1;
  for ( m = fleetHeads_192248[(int16_t)i]; ; m = *(int16_t *)((char *)&shipListNext_1975D6 + v11) )
  {
    if ( m == -1 )
    {
      if ( fleetHeads_192248[(int16_t)i] == -1 )
      {
        RemoveArrayItem_1331D2(i--, (int)fleetHeads_192248, 2, numFleetHeads_199A02);
        --numFleetHeads_199A02;
      }
      goto LABEL_61;
    }
    v18 = *(int16_t *)((char *)&shipList_1975D4 + 5 * m);
    v10 = 129 * v18 + ((uint8_t*)ships_197F9C);
    if ( *(char *)(v10 + 99) > 8 && !*(_BYTE *)(v10 + 20) )
      break;
    if ( g_orion150 )   /* 1.50 05DC41: sub_1E0455 - the value by sub_1E901F */
    {
      v13 = Hook150_1E0455(v18);
      goto LABEL_5DD1E;
    }
    v12 = 129 * v18;
    if ( *(_BYTE *)(v12 + ((uint8_t*)ships_197F9C) + 99) == 8 )
    {
      LOWORD(v13) = -5;
    }
    else if ( *(char *)(v12 + ((uint8_t*)ships_197F9C) + 99) < 8   /* 1.50 5DC67, 5DC6D: loc_F4D5C / 169357 - not reached */
           && ((uint8_t)players_197F98[*(char *)(v12 + ((uint8_t*)ships_197F9C) + 99)].traits[28] == 1
            || (v16 = (_BYTE *)(((uint8_t*)ships_197F9C) + 129 * v18), (char)v16[26] < 0)
            || (v16[23] & 0x40) != 0
            || (char)v16[25] < 0) )
    {
      LOWORD(v13) = 500;
    }
    else
    {
      v14 = ((uint8_t*)ships_197F9C) + 129 * v18;
      if ( *(_BYTE *)(v14 + 100) == 1 )
      {
        LOWORD(v14) = *(uint8_t *)(v14 + 16);
        v13 = -v14;
      }
      else
      {
        LOWORD(v13) = 0;
      }
    }
    if ( (uint16_t)GetBit_1276F0(((uint8_t*)ships_197F9C) + 129 * v18 + 118, 0x1Fu) )
      LOWORD(v13) = v13 + 500;
    if ( (uint16_t)GetBit_1276F0(((uint8_t*)ships_197F9C) + 129 * v18 + 118, 6u) )
      LOWORD(v13) = v13 + 500;
    if ( (uint16_t)GetBit_1276F0(((uint8_t*)ships_197F9C) + 129 * v18 + 118, 0x17u) )
      LOWORD(v13) = v13 + 500;
LABEL_5DD1E:
    if ( (int16_t)v13 <= v1 )
    {
      v22 = m;
LABEL_40:
      v11 = 5 * m;
      continue;
    }
    v15 = m;
    v11 = 5 * m;
    sub_5DDA9(i, v22, v15);
  }
  if ( !IsStarExploredBy_79E32(currentPlayer_19999C, *(_WORD *)(v10 + 101)) )
    sub_5DDA9(i, v22, m);
  goto LABEL_40;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0005DD84) --------------------------------------------------------
_BYTE *RemoveFleetHead_5DD84( int a1)
{
  _BYTE *result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = RemoveArrayItem_1331D2(a1, (int)fleetHeads_192248, 2, numFleetHeads_199A02);
  --numFleetHeads_199A02;
  return result;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0005DDA9) --------------------------------------------------------
int16_t sub_5DDA9( int result, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( a2 == -1 )
  {
    fleetHeads_192248[result] = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * a3);
  }
  else
  {
    result = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * a3);
    *(int16_t *)((char *)&shipListNext_1975D6 + 5 * a2) = result;
  }
  return result;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D6: using guessed type int16_t shipListNext_1975D6;


//----- (0005DDE0) --------------------------------------------------------
int sub_5DDE0( int a1)
{
  int16_t v1; // si
  int result; // eax
  int16_t i; // dx
  int v4; // ebx
  _WORD v5[1000]; // [esp+0h] [ebp-7D4h] BYREF
  int16_t v6; // [esp+7D0h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  result = sub_5DE49(a1, (int)v5, &v6);
  if ( v6 > 1 )
  {
    result = qsort(v5, v6, 4, sub_5DEFD);
    for ( i = 0; i < v6; ++i )
    {
      v4 = i;
      result = 5 * v1;
      v1 = *(int16_t *)((char *)&shipListNext_1975D6 + result);
      *(int16_t *)((char *)&shipList_1975D4 + result) = v5[2 * v4];
    }
  }
  return result;
}
// 133EF4: using guessed type int qsort(_DWORD, _DWORD, _DWORD, _DWORD);
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;


//----- (0005DE49) --------------------------------------------------------
int sub_5DE49( int a1, int a2, int16_t *a3)
{
  int result; // eax
  int16_t v5; // cx
  uint8_t v6; // cl
  int16_t v7; // di
  int16_t v8; // cx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  *a3 = 0;
  do
  {
    result = 5 * a1;
    v5 = *(int16_t *)((char *)&shipList_1975D4 + result);
    if ( v5 > -1 )
    {
      *(_WORD *)(a2 + 4 * *a3) = v5;
      result = ((uint8_t*)ships_197F9C) + 129 * v5;
      v6 = *(_BYTE *)(result + 17);
      if ( v6 )
      {
        if ( v6 <= 1u )
        {
          result = *a3;
          *(_WORD *)(a2 + 4 * result + 2) = -1;
        }
        else if ( v6 <= 2u )
        {
          result = *a3;
          *(_WORD *)(a2 + 4 * result + 2) = -2;
        }
        else if ( v6 == 4 )
        {
          result = *a3;
          *(_WORD *)(a2 + 4 * result + 2) = -3;
        }
      }
      else
      {
        v7 = *(uint8_t *)(result + 16);
        v8 = *(char *)(result + 92);
        result = *a3;
        *(_WORD *)(a2 + 4 * result + 2) = 50 * v7 + v8;
      }
      ++*a3;
    }
    a1 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * a1);
  }
  while ( a1 > 0 && a1 < 500 );
  return result;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;


//----- (0005DEFD) --------------------------------------------------------
int sub_5DEFD(int a1, int a2)
{
  return *(int16_t *)(a2 + 2) - *(int16_t *)(a1 + 2);
}


