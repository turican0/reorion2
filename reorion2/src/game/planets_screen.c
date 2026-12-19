#include <stdarg.h>
#include "orion_common.h"

/* planets screen (0x9A2BA - 0x9D94C) */

//----- (0009A2BA) --------------------------------------------------------
void BuildPlanetsList_9A2BA(int16_t *a1)
{
  int v2; // ebx
  int16_t v3; // si
  int v4; // edx
  int16_t *v5; // edi
  int v6; // eax
  int v7; // ebx
  int16_t v8; // ax
  int v9; // eax
  int v10; // edx
  int v11; // [esp+4h] [ebp-8h]
  int16_t v12; // [esp+8h] [ebp-4h]

  v12 = *a1;
  v2 = 10080;
  MarkBlock_1112EC(mainPool_192ED4, 10080);
  v3 = 0;
  v4 = -1;
  v5 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 10080);
  v6 = memset(v5, -1, 10080);
  *a1 = 0;
  while ( v3 < numPlanets_1999A2 )
  {
    ServiceAudioTick_FE8BE(v6, v4, v2, v5);
    v4 = (uint8_t*)planets_1930D4;
    v6 = (uint8_t*)planets_1930D4 + 17 * v3;
    LOBYTE(v2) = *(_BYTE *)(v6 + 4) == 3;
    if ( *(_BYTE *)(v6 + 4) == 3 )
    {
      LOBYTE(v6) = sub_9A9F8(v3);
      if ( (_BYTE)v6 )
        LOBYTE(v2) = 0;
    }
    if ( (_BYTE)v2 )
    {
      LOBYTE(v6) = sub_9AC0D(v3);
      if ( (_BYTE)v6 )
        LOBYTE(v2) = 0;
    }
    if ( (_BYTE)v2 )
    {
      LOBYTE(v6) = IsPlanetVisible_9A9AC(v3);
      if ( !(_BYTE)v6 )
        LOBYTE(v2) = 0;
    }
    if ( !(_BYTE)v2 )
      goto LABEL_31;
    v4 = v3;
    if ( !g_orion150 || word_18230E )   /* 1.50 09A35F: sub_1E421B - no test without word_18230E */
    {
      v6 = GetBit_1276F0((int)&byte_19C5B2, v3);
      if ( !(_WORD)v6 )
        goto LABEL_31;
    }
    if ( word_182310 )   /* vlna 127 */
    {
      LOBYTE(v6) = IsPlanetWithinExtendedRange_9AAC1(v3);
      if ( !(_BYTE)v6 )
        LOBYTE(v2) = 0;
    }
    if ( (_BYTE)v2 )
    {
      if ( word_182308 )
      {
        v4 = currentPlayer_19999C;
        LOBYTE(v6) = sub_9A98A(v3, currentPlayer_19999C);
        if ( (_BYTE)v6 )
          LOBYTE(v2) = 0;
      }
    }
    if ( (_BYTE)v2 )
    {
      if ( word_18230E )   /* vlna 127 */
      {
        v4 = currentPlayer_19999C;
        LOBYTE(v6) = sub_9AAED(v3);
        if ( (_BYTE)v6 )
          LOBYTE(v2) = 0;
      }
    }
    if ( (_BYTE)v2 )
    {
      if ( word_18230A )
      {
        LOBYTE(v6) = sub_9A9E2(v3);
        if ( (_BYTE)v6 )
          LOBYTE(v2) = 0;
      }
    }
    if ( (_BYTE)v2 )
    {
      if ( word_18230C )
      {
        v6 = v3;
        LOBYTE(v6) = sub_9ABEC(v3);
        if ( (_BYTE)v6 )
LABEL_31:
          LOBYTE(v2) = 0;
      }
    }
    if ( (_BYTE)v2 )
    {
      v7 = 17 * v3;
      /* PORT (vlna 126): navratova hodnota sub_E0B4F (maximalni populace)
         se zahazovala a do zaznamu se ukladala neinicializovana `v8` -
         na PLANETS z toho bylo "45 max pop" u obou radku. Stejny vzorec
         uz byl opraven ve `DrawSelectedColonyInfo_C3B3C` (vlna 91). */
      v8 = (int16_t)sub_E0B4F((int16_t *)(v7 + (uint8_t*)planets_1930D4), currentPlayer_19999C);
      v5[14 * *a1] = v8;
      v9 = v7 + (uint8_t*)planets_1930D4;
      v5[14 * *a1 + 1] = *(uint8_t *)(v7 + (uint8_t*)planets_1930D4 + 11);
      v10 = 28 * *a1;
      *(int16_t *)((char *)v5 + v10 + 4) = (uint8_t)byte_DD4B5[*(uint8_t *)(v9 + 10)];
      LOWORD(v10) = *(uint8_t *)(v9 + 8);
      v11 = v10;
      v4 = 28 * *a1;
      v2 = v11;
      *(int16_t *)((char *)v5 + v4 + 8) = v11;
      LOWORD(v4) = *(uint8_t *)(v9 + 10);
      v5[14 * *a1 + 3] = v4;
      v6 = 28 * *a1;
      *(int16_t *)((char *)v5 + v6 + 10) = v3;
      ++*a1;
    }
    ++v3;
  }
  if ( v12 != *a1 )
  {
    qmemcpy((void *)dword_19C5A0, v5, 0x2760u);
    sub_9BBED();
    word_1999BC = -1;
  }
  ReleaseBlock_1113CC(mainPool_192ED4, v4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
}
// 9A379: conditional instruction was optimized away because bl.1==1
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182308: using guessed type int16_t word_182308;
// 18230A: using guessed type int16_t word_18230A;
// 18230C: using guessed type int16_t word_18230C;
// 18230E: using guessed type void (*off_18230E)();
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1999BC: using guessed type int16_t word_1999BC;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5B2: using guessed type char byte_19C5B2;


//----- (0009A4F1) --------------------------------------------------------
_WORD *sub_9A4F1( int a1, _WORD *a2, _WORD *a3)
{
  int16_t *v5; // eax
  int16_t v6; // ax
  int16_t v7; // ax
  _BOOL1 v8; // dl
  _BOOL1 v9; // dh
  _WORD *result; // eax
  int16_t v12; // [esp+4h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = (int16_t *)(8 * a1 + dword_19C5A4);
  if ( *v5 >= v5[1] )
    v6 = *v5;
  else
    v6 = v5[1];
  v12 = v6;
  v7 = (uint16_t)ships_197F9C[v6].star;
  v8 = v7 >= 1000 && v7 < 1500;
  v9 = v8;
  if ( v7 >= 500 && v7 < 1000 )
  {
    result = sub_91151(*(_WORD *)(dword_19C5A4 + 8 * a1 + 4), 443, 17, 180, 116, a2, a3);
  }
  else
  {
    if ( v9 )
      v7 = FindStarAt_7A3E3(ships_197F9C[v12].x, ships_197F9C[v12].y);
    result = (_WORD *)sub_911D5(v7, 443, 17, 180, 116, 0, 0, 2, a2, a3);
  }
  *a2 += 2;
  return result;
}
// 197F9C: using guessed type int ships_197F9C;
// 19C5A4: using guessed type int dword_19C5A4;


//----- (0009A5E8) --------------------------------------------------------
int sub_9A5E8( int a1)
{
  int16_t v1; // si
  int v2; // ecx
  int16_t i; // dx
  int16_t *v4; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  v1 = -1;
  v2 = 0;
  for ( i = 0; i < *(int16_t *)(dword_1975C4 + 8) && v1 == -1; ++i )
  {
    v4 = (int16_t *)(28 * i + dword_19C5A0);
    if ( planets_1930D4[v4[5]].star == a1 )
    {
      if ( v4[8] >= v4[9] )
        v1 = v4[8];
      else
        v1 = v4[9];
    }
  }
  if ( v1 != -1 )
    return sub_79BEB(v1, a1);
  return v2;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009A66B) --------------------------------------------------------
_DWORD *sub_9A66B( int a1)
{
  int16_t v1; // dx
  _DWORD *v2; // edx

  v1 = a1 + 26;
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  v2 = LbxReloadNext_126B42((int)off_1822FA, v1, mainPool_192ED4);
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  return v2;
}
// 1822FA: using guessed type char *off_1822FA;
// 192ED4: using guessed type int mainPool_192ED4;


//----- (0009A6A0) --------------------------------------------------------
void sub_9A6A0(int16_t *a1)
{
  int v1; // edx
  int v2; // ebx
  _DWORD *v3; // ecx
  int v4; // eax

  v1 = 0;
  do
  {
    v2 = (int16_t)v1;
    v3 = sub_9A66B(v1);
    v4 = dword_19C594;
    ++v1;
    *(_DWORD *)(dword_19C594 + 4 * v2) = v3;
    ServiceAudioTick_FE8BE(v4, v1, v2, a1);
  }
  while ( (int16_t)v1 < 50 );
}
// 19C594: using guessed type int dword_19C594;


//----- (0009A6C9) --------------------------------------------------------
int sub_9A6C9()
{
  _DWORD *v0; // edx
  int result; // eax

  v0 = LbxReloadNext_126B42(
         (int)off_1822FA,
         (int16_t)(players_197F98[currentPlayer_19999C].color + 76),
         mainPool_192ED4);
  result = dword_19C598;
  *(_DWORD *)(dword_19C598 + 52) = v0;
  return result;
}
// 1822FA: using guessed type char *off_1822FA;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C598: using guessed type int dword_19C598;


//----- (0009A709) --------------------------------------------------------
int sub_9A709(int16_t *a1)
{
  _DWORD *v1; // eax
  int v2; // ebx
  _DWORD *v3; // eax
  int v4; // ebx
  _DWORD *v5; // eax
  int v6; // ebx
  _DWORD *v7; // edx
  int v8; // eax
  _DWORD *v9; // eax
  int v10; // ebx
  _DWORD *v11; // eax
  int v12; // ebx
  _DWORD *v13; // edx
  int v14; // eax
  _DWORD *v15; // eax
  int v16; // ebx
  _DWORD *v17; // eax
  int v18; // ebx
  int v19; // ebx
  _DWORD *v20; // edx
  int v21; // eax
  int16_t v22; // si
  int16_t v23; // cx
  int v24; // edx
  _DWORD *v25; // eax
  int v26; // ebx
  int v27; // eax

  GetRemainingBlockSpace_111499(mainPool_192ED4);
  v1 = LbxReloadNext_126B42((int)off_1822FA, 0, mainPool_192ED4);
  v2 = mainPool_192ED4;
  *(_DWORD *)dword_19C598 = v1;
  v3 = LbxReloadNext_126B42((int)off_1822FA, 1, v2);
  v4 = mainPool_192ED4;
  *(_DWORD *)(dword_19C598 + 4) = v3;
  v5 = LbxReloadNext_126B42((int)off_1822FA, 2, v4);
  v6 = mainPool_192ED4;
  *(_DWORD *)(dword_19C598 + 8) = v5;
  v7 = LbxReloadNext_126B42((int)off_1822FA, 3, v6);
  v8 = dword_19C598;
  *(_DWORD *)(dword_19C598 + 12) = v7;
  ServiceAudioTick_FE8BE(v8, (int)v7, v6, a1);
  v9 = LbxReloadNext_126B42((int)off_1822FA, 4, mainPool_192ED4);
  v10 = mainPool_192ED4;
  *(_DWORD *)(dword_19C598 + 16) = v9;
  *(_DWORD *)(dword_19C598 + 20) = LbxReloadNext_126B42((int)off_1822FA, 5, v10);
  v11 = LbxReloadNext_126B42((int)off_1822FA, 6, mainPool_192ED4);
  v12 = mainPool_192ED4;
  *(_DWORD *)(dword_19C598 + 24) = v11;
  v13 = LbxReloadNext_126B42((int)off_1822FA, 7, v12);
  v14 = dword_19C598;
  *(_DWORD *)(dword_19C598 + 28) = v13;
  ServiceAudioTick_FE8BE(v14, (int)v13, v12, a1);
  v15 = LbxReloadNext_126B42((int)off_1822FA, 8, mainPool_192ED4);
  v16 = mainPool_192ED4;
  *(_DWORD *)(dword_19C598 + 32) = v15;
  dword_1822FE = (int)LbxReloadNext_126B42((int)off_1822FA, 9, v16);
  dword_182302 = (int)LbxReloadNext_126B42((int)off_1822FA, 10, mainPool_192ED4);
  v17 = LbxReloadNext_126B42((int)off_1822FA, 11, mainPool_192ED4);
  v18 = mainPool_192ED4;
  *(_DWORD *)(dword_19C598 + 36) = v17;
  *(_DWORD *)(dword_19C598 + 40) = LbxReloadNext_126B42((int)off_1822FA, 12, v18);
  v19 = mainPool_192ED4;
  v20 = LbxReloadNext_126B42((int)off_1822FA, 13, mainPool_192ED4);
  v21 = dword_19C598;
  *(_DWORD *)(dword_19C598 + 48) = v20;
  ServiceAudioTick_FE8BE(v21, (int)v20, v19, a1);
  v22 = 15;
  *(_DWORD *)(dword_19C598 + 44) = LbxReloadNext_126B42((int)off_1822FA, 14, mainPool_192ED4);
  v23 = 0;
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  do
  {
    v24 = v22;
    v25 = LbxReloadNext_126B42((int)off_1822FA, v22++, mainPool_192ED4);
    v26 = (int)v25;
    v27 = v23++;
    dword_197588[v27] = v26;
    ServiceAudioTick_FE8BE(v27, v24, v26, a1);
  }
  while ( v23 < 11 );
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  *(_DWORD *)(dword_19C598 + 52) = LbxReloadNext_126B42(
                                     (int)off_1822FA,
                                     (int16_t)(players_197F98[currentPlayer_19999C].color + 76),
                                     mainPool_192ED4);
  MarkPaletteChanged_1318D4(0, 255);
  sub_13AAC1();
  return GetRemainingBlockSpace_111499(mainPool_192ED4);
}
// 1822FA: using guessed type char *off_1822FA;
// 1822FE: using guessed type int dword_1822FE;
// 182302: using guessed type int dword_182302;
// 192ED4: using guessed type int mainPool_192ED4;
// 197588: using guessed type int dword_197588[11];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C598: using guessed type int dword_19C598;


//----- (0009A98A) --------------------------------------------------------
_BOOL1 sub_9A98A( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return (int16_t)sub_9AF07(a2, planets_1930D4[a1].gravity) > 0;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0009A9AC) --------------------------------------------------------
_BOOL1 IsPlanetVisible_9A9AC( int a1)
{
  char v1; // dl
  _BOOL1 result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = IsStarExploredBy_79E32(currentPlayer_19999C, planets_1930D4[a1].star);
  result = IsPlayerOmniscient_79E06(currentPlayer_19999C);
  if ( result || v1 )
    return 1;
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0009A9E2) --------------------------------------------------------
_BOOL1 sub_9A9E2( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return planets_1930D4[a1].foodbase == 0;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0009A9F8) --------------------------------------------------------
_BOOL1 sub_9A9F8( int a1)
{
  int v1; // eax
  int16_t v2; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = planets_1930D4[a1].colony;
  v2 = -1;
  if ( v1 != -1 )
    v2 = (int8_t)colonies_192B18[v1].owner;
  return v2 == currentPlayer_19999C;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0009AA2E) --------------------------------------------------------
int sub_9AA2E( int a1)
{
  int v2; // edx
  int i; // eax

  v2 = -1;
  for ( i = 0; (int16_t)i < *(int16_t *)(dword_1975C4 + 8) && (int16_t)v2 == -1; ++i )
  {
    if ( planets_1930D4[*(int16_t *)(dword_19C5A0 + 28 * (int16_t)i + 10)].star == a1 )
      v2 = i;
  }
  return v2;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009AA83) --------------------------------------------------------
int sub_9AA83( int a1)
{
  int16_t v2; // dx
  int16_t i; // ax

  v2 = -1;
  for ( i = 0; i < *(int16_t *)(dword_1975C4 + 8) && v2 == -1; ++i )
  {
    if ( *(_WORD *)(dword_19C5A0 + 28 * i + 10) == a1 )
      v2 = i;
  }
  return v2;   /* wave 181: tail loc_9AA7C `mov     eax, edx` */
}
// 1975C4: using guessed type int dword_1975C4;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009AAC1) --------------------------------------------------------
char IsPlanetWithinExtendedRange_9AAC1( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return IsStarWithinExtendedRange_FF68A(((uint8_t*)stars_19306C) + 113 * planets_1930D4[a1].star, currentPlayer_19999C);
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0009AAED) --------------------------------------------------------
_BOOL1 sub_9AAED( int a1)
{
  _BOOL1 v1; // dl
  int16_t i; // ax
  int v3; // ebx
  int v4; // ebx
  int16_t j; // bx
  char v6; // dh
  int16_t v7; // si
  int v8; // ecx
  int16_t v10; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 0;
  v10 = planets_1930D4[a1].star;
  for ( i = 0; i < 5 && !v1; ++i )
  {
    v3 = stars_19306C[v10].planetIndex[i];
    if ( v3 > -1 )
    {
      v4 = planets_1930D4[v3].colony;
      if ( v4 > -1 )
        v1 = (int8_t)colonies_192B18[v4].owner != currentPlayer_19999C;
    }
  }
  if ( !v1 )
  {
    for ( j = 0; j < numFleetHeads_199A02; ++j )
    {
      v6 = 0;
      v7 = fleetHeads_192248[j];
      while ( !v6 )
      {
        if ( v7 == -1 )
        {
          v6 = 1;
        }
        else
        {
          v8 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v7);
          if ( (uint16_t)ships_197F9C[v8].star == v10 && GetShipOwner_77FF5(v8) != currentPlayer_19999C )
          {
            v6 = 1;
            v1 = 1;
          }
          v7 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v7);
        }
      }
    }
  }
  return v1;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0009ABEC) --------------------------------------------------------
_BOOL1 sub_9ABEC( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return planets_1930D4[a1].minerals <= 1u;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0009AC0D) --------------------------------------------------------
char sub_9AC0D( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = planets_1930D4[a1].colony;
  if ( v1 <= -1 )
    return 0;
  else
    return colonies_192B18[v1].isOutpost;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0009AC37) --------------------------------------------------------
int sub_9AC37( int a1)
{
  int16_t v2; // dx
  int16_t i; // ax

  v2 = -1;
  for ( i = 0; i < *(int16_t *)(dword_1975C4 + 8) && v2 == -1; ++i )
  {
    if ( a1 == *(_WORD *)(28 * i + dword_19C5A0 + 10) )
      v2 = i;
  }
  return v2;   /* wave 181: tail loc_9AA7C `mov     eax, edx` */
}
// 1975C4: using guessed type int dword_1975C4;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009AC79) --------------------------------------------------------
char sub_9AC79(int a1, int a2, int a3, int a4, int a5)
{
  int16_t v5; // dx
  int16_t v6; // ax
  int v7; // esi
  char result; // al
  int16_t v9; // si
  int v10; // ecx
  int16_t v11; // ax
  int *v12; // edx
  void *v13; // ebx
  int16_t v14; // dx
  int16_t v15; // ax
  int v16; // ecx
  int16_t v17; // ax
  int16_t v18; // bx
  int16_t v19; // cx
  int v20; // edx
  int16_t v21; // ax
  int v22; // edx
  int16_t v23; // ax
  int16_t v25; // [esp+0h] [ebp-2Ch]
  int16_t v27; // [esp+4h] [ebp-28h]
  char b9AC79[16]; // [esp+8h] [ebp-24h] BYREF - colour ramps: v29[v6 - 4] reads the bytes of v28
#define v28 (*(int *)b9AC79)
#define v29 (b9AC79 + 4)
  int v30; // [esp+18h] [ebp-14h]
  int v31; // [esp+1Ch] [ebp-10h]
  int v32; // [esp+20h] [ebp-Ch]
  int v33; // [esp+24h] [ebp-8h]
  char v34; // [esp+28h] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v25 = a2;   /* wave 181: v25 saved by the prologue (push edx) */
  v27 = a1;   /* wave 181: v27 saved by the prologue (push eax) */
  v34 = a4;
  v5 = 1;
  v28 = 1127889408;
  strcpy(v29, "BA??");
  do
  {
    v6 = v5 + *(_WORD *)(dword_19C5A0 + 23);
    if ( v6 < 1 )
      v6 = 1;
    if ( v6 > 7 )
      v6 = 7;
    v7 = v5;
    result = v29[v6 - 4];
    ++v5;
    v29[v7 + 4] = result;
  }
  while ( v5 < 8 );
  if ( a5 && v34 )
  {
    v27 = a1 + 3;
    result = word_1999BC;
    v25 = a2 - 1;
    if ( word_1999BC <= -1 || word_1999BC >= 1000 || (uint16_t)word_19C5AC > 1u )
    {
      v13 = &unk_179B8D;
      SetFontStyle_120BB5(0, (int)&v28);
      v14 = v25;
      v15 = v27;
    }
    else
    {
      if ( word_19C5AC == 1 )
      {
        SetFontStyle_120BB5(0, (int)&v29[4]);
        v9 = v25;
        v10 = (int16_t)(v25 + GetFontHeight_122259());
        v11 = GetStringWidth_12066F((int)&unk_179B8D);
        Fill_128C32(v27, v25, (int16_t)(v27 + v11), v10, 1);
        Print_1212B3(v27, v25, (int)&unk_179B90);
        v12 = &v28;
      }
      else
      {
        if ( word_19C5AC )
          return result;
        SetFontStyle_120BB5(0, (int)&v28);
        v9 = v25;
        v16 = (int16_t)(v25 + GetFontHeight_122259());
        v17 = GetStringWidth_12066F((int)&unk_179B8D);
        Fill_128C32(v27, v25, (int16_t)(v27 + v17), v16, 1);
        Print_1212B3(v27, v25, (int)&unk_179B90);
        v12 = (int *)&v29[4];
      }
      SetFontStyle_120BB5(0, (int)v12);
      v13 = &unk_179B92;
      v14 = v9;
      v15 = v27 + GetStringWidth_12066F((int)&unk_179B90);
    }
  }
  else
  {
    v18 = a2 - 1;
    v19 = a1 + 6;
    if ( a5 )
    {
      v30 = a1 + 6;
      v31 = a2 - 1;
      if ( word_1999BC <= -1 || word_1999BC >= 1000 )
      {
        SetFontStyle_120BB5(0, (int)&v28);
      }
      else
      {
        SetFontStyle_120BB5(0, (int)&v29[4]);
        v20 = (int16_t)(v18 + GetFontHeight_122259());
        v21 = GetStringWidth_12066F((int)&unk_179B90);
        Fill_128C32(v19, v18, (int16_t)(v19 + v21), v20, 1);
      }
      v14 = v31;
      v15 = v30;
      v13 = &unk_179B90;
    }
    else
    {
      if ( !v34 )
        return result;
      v33 = a1 + 6;
      v32 = a2 - 1;
      if ( word_1999BC <= -1 || word_1999BC >= 1000 )
      {
        SetFontStyle_120BB5(0, (int)&v28);
      }
      else
      {
        SetFontStyle_120BB5(0, (int)&v29[4]);
        v22 = (int16_t)(v18 + GetFontHeight_122259());
        v23 = GetStringWidth_12066F((int)&unk_179B92);
        Fill_128C32(v19, v18, (int16_t)(v19 + v23), v22, 1);
      }
      v14 = v32;
      v15 = v33;
      v13 = &unk_179B92;
    }
  }
  return Print_1212B3(v15, v14, (int)v13);
}
#undef v28
#undef v29
// 1999BC: using guessed type int16_t word_1999BC;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5AC: using guessed type int16_t word_19C5AC;


//----- (0009AF07) --------------------------------------------------------
int sub_9AF07( int a1, int a2)
{
  int v2; // eax
  char v3; // bl
  char v4; // ah
  _BOOL1 v5; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 3753 * a1 + (uint8_t*)players_197F98;
  v3 = *(_BYTE *)(v2 + 2217);
  v4 = *(_BYTE *)(v2 + 2218);
  v5 = !v3 && !v4;
  if ( v3 && a2 == 2 || v5 && a2 == 2 || v4 && !a2 && !g_orion150 )   /* 1.50 9AF46: jmp */
    return 50;
  if ( v3 && a2 == 1 || (g_orion150 ? !v3 : v5) && !a2 )   /* 1.50 9AF5F: test bl, bl / jnz */
    return 25;
  return 0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0009AF72) --------------------------------------------------------
void sub_9AF72()
{
  int16_t v0; // cx
  int16_t i; // ax
  int16_t j; // bx
  int16_t *v3; // eax
  int v4; // edx
  int v5; // eax
  int v6; // edx

  if ( word_19C5AC )
    v0 = 4;
  else
    v0 = 1;
  for ( i = 0; i < *(int16_t *)(dword_1975C4 + 8); ++i )
  {
    if ( v0 == 1 )
      *(_WORD *)(28 * i + dword_19C5A0 + 12) = 9999;
    else
      *(_WORD *)(dword_19C5A0 + 28 * i + 14) = 9999;
  }
  for ( j = 0; j < word_19C5B0; ++j )
  {
    if ( v0 == 1 && (v3 = (int16_t *)(dword_19C5A4 + 8 * j), v4 = *v3, v4 > -1) && *v3 < numShips_199994 )
    {
      sub_9B7F1(j, v4);
    }
    else if ( v0 == 4 )
    {
      v5 = dword_19C5A4 + 8 * j;
      v6 = *(int16_t *)(v5 + 2);
      if ( v6 > -1 && *(int16_t *)(v5 + 2) < numShips_199994 )
        sub_9B998(j, v6);
    }
  }
}
// 9AFAF: conditional instruction was optimized away because cx.2==4
// 1975C4: using guessed type int dword_1975C4;
// 199994: using guessed type int16_t numShips_199994;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5A4: using guessed type int dword_19C5A4;
// 19C5AC: using guessed type int16_t word_19C5AC;
// 19C5B0: using guessed type int16_t word_19C5B0;


//----- (0009B04D) --------------------------------------------------------
int sub_9B04D( int a1, int a2, _WORD *a3)
{
  int v4; // edx
  int v5; // eax
  int v6; // edx
  int16_t i; // cx
  int v8 = 0; // eax
  int v9; // ebx
  int v10; // eax
  _WORD *v11; // eax
  int v12; // edx
  int16_t v13; // ax
  int16_t v14; // ax
  int v15; // eax
  int16_t v16; // dx
  int16_t v17; // ax
  int v18; // eax
  int v19; // eax
  int result; // eax
  int16_t v23[2]; // [esp+Ch] [ebp-18h] BYREF
  int v24; // [esp+10h] [ebp-14h]
  int v25; // [esp+14h] [ebp-10h]
  int v26; // [esp+18h] [ebp-Ch]
  int v27; // [esp+1Ch] [ebp-8h]
  int v28; // [esp+20h] [ebp-4h]

  v4 = *(int16_t *)(dword_1975C4 + 12);
  v5 = v4 + *(int16_t *)(dword_1975C4 + 8);
  v6 = v4 + 8;
  if ( v6 <= v5 )
    v5 = v6;
  byte_19C5E4 = 0;
  byte_19C5E8 = -1;
  v26 = v5;
  for ( i = 0; ; ++i )
  {
    result = *(int16_t *)(dword_1975C4 + 12);
    if ( (int16_t)v26 - result <= i )
      break;
    v25 = i + result;
    HIWORD(v8) = HIWORD(dword_19C5A0);
    LOWORD(v8) = *(_WORD *)(28 * v25 + dword_19C5A0 + 10);
    v9 = (int16_t)v8;
    v27 = v8;
    if ( (int16_t)v8 == -1 )
      continue;
    v10 = 17 * (int16_t)v8 + (uint8_t*)planets_1930D4;
    LOWORD(v10) = *(uint8_t *)(v10 + 2);
    v28 = v10;
    v24 = 2 * i;
    v11 = (_WORD *)(v24 + dword_19C598);
    if ( a2 == *(_WORD *)(v24 + dword_19C598 + 76) )
    {
      if ( (uint16_t)word_19C5AC <= 1u )
      {
        v12 = (int16_t)v27;
        v13 = sub_9AC37(v27);
        if ( sub_9B287(v13) > -1 )
        {
          SendColonyShipToPlanet_9B2C7(v12);
LABEL_11:
          sub_9A07B();
          sub_9AF72();
          continue;
        }
      }
    }
    else
    {
      /* vlna 89: asm ma DVE vetve s ruznym EDX (loc_9B113 -> 1, loc_9B134 -> 4)
         a EAX = ebx = id z [ebx+eax+0Ah]; IDA je slila a argumenty zahodila */
      if ( a2 == v11[46] )
      {
        sub_9CD24((int16_t)v9, 1);
        goto LABEL_11;
      }
      if ( a2 == v11[54] )
      {
        sub_9CD24((int16_t)v9, 4);
        goto LABEL_11;
      }
      if ( a1 == v11[38] && *(int16_t *)(dword_1975C4 + 8) > v25 )
      {
        byte_19C5E8 = i;
        if ( v9 > -1 )
        {
          v14 = sub_9AC37(v9);
          if ( sub_9B287(v14) != -1 && (uint16_t)word_19C5AC <= 1u )
            byte_19C5E4 = 1;
        }
        if ( a1 != *a3 )
        {
          word_1999BC = v28 + 1000;
          if ( word_19C5AC )
          {
            if ( word_19C5AC == 1 )
            {
              v18 = 28 * (*(int16_t *)(dword_1975C4 + 12) + i) + dword_19C5A0;
              if ( *(int16_t *)(v18 + 18) != -1 )
              {
                v16 = v28;
                v17 = *(_WORD *)(v18 + 18);
LABEL_26:
                v23[0] = v17;
                v23[1] = -1;
                CalcFleetTravel_FF799(v23, v16, &byte_1992A8);
                word_1999BC = v28;
              }
            }
          }
          else
          {
            v15 = 28 * (*(int16_t *)(dword_1975C4 + 12) + i) + dword_19C5A0;
            if ( *(int16_t *)(v15 + 16) != -1 )
            {
              v16 = v28;
              v17 = *(_WORD *)(v15 + 16);
              goto LABEL_26;
            }
          }
          *a3 = a1;
          continue;
        }
      }
      else
      {
        v19 = 2 * i + dword_19C598;
        if ( a1 == *(_WORD *)(v19 + 92) || a1 == *(_WORD *)(v19 + 108) )
          byte_19C5E4 = 1;
      }
    }
  }
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 1992A8: using guessed type char byte_1992A8;
// 1999BC: using guessed type int16_t word_1999BC;
// 19C598: using guessed type int dword_19C598;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5AC: using guessed type int16_t word_19C5AC;
// 19C5E4: using guessed type char byte_19C5E4;
// 19C5E8: using guessed type char byte_19C5E8;


//----- (0009B281) --------------------------------------------------------
char sub_9B281()
{
  return byte_19C5EA;
}
// 19C5EA: using guessed type char byte_19C5EA;


//----- (0009B287) --------------------------------------------------------
int16_t sub_9B287( int a1)
{
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  result = -1;
  if ( !word_19C5AC )
    return *(_WORD *)(28 * a1 + dword_19C5A0 + 16);
  if ( word_19C5AC == 1 )
    return *(_WORD *)(28 * a1 + dword_19C5A0 + 18);
  return result;
}
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5AC: using guessed type int16_t word_19C5AC;


//----- (0009B2C7) --------------------------------------------------------
void SendColonyShipToPlanet_9B2C7(int a1)
{
  int v2; // eax
  int v3; // ebx
  int v4; // ecx
  int16_t v5; // ax
  int16_t v6; // bx
  int v7 = 0; // edx
  int v8; // eax
  int16_t v9; // ax
  int16_t v10; // cx
  int16_t v11; // di
  char *v12; // eax
  char v13; // al
  char v14; // al
  char *v15; // eax
  char *v16; // eax
  uint16_t v17; // ax
  char *v18; // eax
  char *v19; // eax
  char v20; // al
  int16_t v21; // cx
  int v22; // edi
  char v23; // bl
  char v24; // al
  uint16_t v25; // ax
  char *v26; // eax
  char v27; // al
  int v28; // edi
  int v29; // eax
  uint16_t v30; // ax
  char *v31; // eax
  int v32; // edx
  int v33; // eax
  char *v34; // eax
  int v35; // [esp-Ch] [ebp-56h]
  int v36; // [esp-Ch] [ebp-56h]
  int v37; // [esp-8h] [ebp-52h]
  int v38; // [esp-8h] [ebp-52h]
  int v39; // [esp-8h] [ebp-52h]
  int v40; // [esp-8h] [ebp-52h]
  int v41; // [esp-8h] [ebp-52h]
  int v42; // [esp-4h] [ebp-4Eh]
  int v43; // [esp-4h] [ebp-4Eh]
  int v44; // [esp-4h] [ebp-4Eh]
  int v45; // [esp-4h] [ebp-4Eh]
  int v46; // [esp-4h] [ebp-4Eh]
  int v47; // [esp-4h] [ebp-4Eh]
  _BYTE v48[120]; // [esp+0h] [ebp-4Ah] BYREF
  char v49[20]; // [esp+78h] [ebp+2Eh] BYREF
  _BYTE v50[16]; // [esp+8Ch] [ebp+42h] BYREF - the 16-byte record of CalcFleetTravel_FF799 / SetShipsDestination_FFD08 (v51, v52, v53 = its bytes 4, 5, 13)
#define v51 (*(uint8_t *)(v50 + 4))
#define v52 (*(char *)(v50 + 5))
#define v53 (*(char *)(v50 + 13))
  int v54; // [esp+9Ch] [ebp+52h] BYREF
  int v55; // [esp+A0h] [ebp+56h]
  int v56; // [esp+A4h] [ebp+5Ah]
  int v57; // [esp+A8h] [ebp+5Eh]
  int v58; // [esp+ACh] [ebp+62h]
  int v59; // [esp+B0h] [ebp+66h]
  int16_t v60; // [esp+B4h] [ebp+6Ah] BYREF
  int v61; // [esp+B8h] [ebp+6Eh]
  char v62; // [esp+BCh] [ebp+72h]
  _BOOL1 v63; // [esp+C0h] [ebp+76h]
  char v64; // [esp+C4h] [ebp+7Ah]
  char v65; // [esp+C8h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v54 = -1;
  v2 = 17 * (int16_t)a1;
  v64 = 1;
  v3 = -1;
  LOWORD(v2) = *(uint8_t *)((uint8_t*)planets_1930D4 + v2 + 2);
  v58 = a1;
  v61 = v2;
  v4 = 0;
  v63 = IsPlayerOmniscient_79E06(currentPlayer_19999C);
  while ( (int16_t)v4 < *(int16_t *)(dword_1975C4 + 8) && (int16_t)v3 == -1 )
  {
    if ( *(_WORD *)(dword_19C5A0 + 28 * (int16_t)v4 + 10) == (_WORD)v58 )
      v3 = v4;
    ++v4;
  }
  v5 = -1;
  v59 = v3;
  if ( word_19C5AC )
  {
    if ( word_19C5AC == 1 )
      v5 = *(_WORD *)(dword_19C5A0 + 28 * (int16_t)v3 + 18);
  }
  else
  {
    v5 = *(_WORD *)(dword_19C5A0 + 28 * (int16_t)v3 + 16);
  }
  v6 = v5;
  HIWORD(v7) = HIWORD(ships_197F9C);
  v8 = ((uint8_t*)ships_197F9C) + 129 * v5;
  LOWORD(v7) = *(uint8_t *)(v8 + 17);
  v57 = v7;
  v9 = DecodeShipLocation_78E07(*(int16_t *)(v8 + 101));
  v10 = planets_1930D4[(int16_t)a1].star;
  v11 = v9;
  if ( v9 != v10 && (_WORD)v57 == 1 && *(char *)(dword_19C5A0 + 28 * (int16_t)v59 + 26) > 0
    || (_WORD)v57 == 4 && *(char *)(dword_19C5A0 + 28 * (int16_t)v59 + 27) > 0 )
  {
    v42 = ((uint8_t*)stars_19306C) + 113 * planets_1930D4[(int16_t)a1].star;
    v12 = GetHString_7A990(0x134u);
    sprintf(v48, v12, v42);
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
    v13 = ConfirmDialog_77658((int)v48);   /* wave 182: YES/NO answer was dropped */
    v64 = v13;
    *(_BYTE *)(dword_19C598 + 274) = 1;
    if ( !v13 )
      goto LABEL_56;
  }
  if ( v6 <= -1 || (v55 = 129 * v6, *(int16_t *)(v55 + ((uint8_t*)ships_197F9C) + 101) < 500) )
  {
    if ( v6 == -1 )
      v64 = 0;
    goto LABEL_38;
  }
  v65 = IsStarExploredBy_79E32(currentPlayer_19999C, v11);
  v62 = v65;
  v56 = v10;
  v14 = IsStarExploredBy_79E32(currentPlayer_19999C, v10);
  if ( v11 == v10 )
  {
    v43 = ((uint8_t*)stars_19306C) + 113 * v56;
    v37 = v55 + ((uint8_t*)ships_197F9C);
    v15 = GetHString_7A990(0x138u);
    sprintf(v48, v15, v37, v43);
    ShowMessage_77423((int)v48);
LABEL_55:
    *(_BYTE *)(dword_19C598 + 274) = 1;
    goto LABEL_56;
  }
  if ( v63 || v14 && v65 )
  {
    v44 = ((uint8_t*)stars_19306C) + 113 * v10;
    v38 = 113 * v11 + ((uint8_t*)stars_19306C);
    v35 = ((uint8_t*)ships_197F9C) + 129 * v6;
    v16 = GetHString_7A990(0x139u);
    sprintf(v48, v16, v35, v38, v44);
  }
  else
  {
    if ( !v14 || v62 )
    {
      if ( v14 || !v62 )
      {
        if ( !v14 && !v62 )
        {
          v46 = ((uint8_t*)ships_197F9C) + 129 * v6;
          v19 = GetHString_7A990(0x13Au);
          sprintf(v48, v19, v46);
        }
        goto LABEL_35;
      }
      v45 = ((uint8_t*)stars_19306C) + 113 * v11;
      v39 = ((uint8_t*)ships_197F9C) + 129 * v6;
      v17 = 313;
    }
    else
    {
      v45 = ((uint8_t*)stars_19306C) + 113 * v10;
      v39 = ((uint8_t*)ships_197F9C) + 129 * v6;
      v17 = 314;
    }
    v18 = GetHString_7A990(v17);
    sprintf(v48, v18, v39, v45);
  }
LABEL_35:
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  v20 = ConfirmDialog_77658((int)v48);   /* wave 182: YES/NO answer was dropped */
  v64 = v20;
  *(_BYTE *)(dword_19C598 + 274) = 1;
LABEL_38:
  if ( !v64 )
    goto LABEL_56;
  if ( word_19C5AC == 1 )
    v21 = *(_WORD *)(dword_19C5A0 + 28 * (int16_t)v59 + 18);
  else
    v21 = *(_WORD *)(dword_19C5A0 + 28 * (int16_t)v59 + 16);
  HIWORD(v54) = -1;
  v22 = (int16_t)v61;
  LOWORD(v54) = v21;
  CalcFleetTravel_FF799((int16_t *)&v54, v61, v50);
  if ( !v52 )
  {
    if ( !v53 )
      goto LABEL_56;
    v34 = GetHString_7A990(0x13Fu);
    sub_77433(v34);
    goto LABEL_55;
  }
  v23 = 1;
  v24 = sub_7A47A(v22, &v60);   /* 9B697 */
  if ( v24 )
  {
    GetPlayerName_784A0(v60, v49);
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
    v40 = ((uint8_t*)stars_19306C) + 113 * v22;
    if ( word_19C5AC )
      v25 = 315;
    else
      v25 = 316;
    v26 = GetHString_7A990(v25);
    sprintf(v48, v26, v40, v49);
    v27 = ConfirmDialog_77658((int)v48);   /* wave 182: YES/NO answer was dropped */
    v23 = v27;
  }
  if ( v23 )
  {
    v28 = (int16_t)v61;
    SetShipsDestination_FFD08((int16_t *)&v54, v61, v50);
    v29 = 113 * v28;
    if ( v51 == 1 )
    {
      v47 = 1;
      v41 = ((uint8_t*)stars_19306C) + v29;
      v36 = ((uint8_t*)ships_197F9C) + 129 * v21;
      v30 = 317;
    }
    else
    {
      v47 = v51;
      v41 = ((uint8_t*)stars_19306C) + v29;
      v36 = 129 * v21 + ((uint8_t*)ships_197F9C);
      v30 = 318;
    }
    v31 = GetHString_7A990(v30);
    sprintf(v48, v31, v36, v41, v47);
    v32 = 129 * v21;
    ShowMessage_77423((int)v48);
    word_19C5AA = v21;
    *(_BYTE *)(dword_19C598 + 274) = 1;
    sub_9CFA8();
    v33 = ((uint8_t*)ships_197F9C);
    *(_WORD *)(v32 + ((uint8_t*)ships_197F9C) + 36) = 1;
    *(_WORD *)(v32 + v33 + 28) = a1;
  }
LABEL_56:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A69 je epilog funkce */
}
#undef v51
#undef v52
#undef v53
// 77433: using guessed type int sub_77433(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C598: using guessed type int dword_19C598;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5AA: using guessed type int16_t word_19C5AA;
// 19C5AC: using guessed type int16_t word_19C5AC;


//----- (0009B7EB) --------------------------------------------------------
char sub_9B7EB()
{
  return byte_19C5E9;
}
// 19C5E9: using guessed type char byte_19C5E9;


//----- (0009B7F1) --------------------------------------------------------
void sub_9B7F1( int a1, int a2)
{
  int16_t v2; // ax
  _BOOL1 v3; // dl
  _BOOL1 v4; // al
  int16_t v5; // si
  int16_t v6; // ax
  int v7; // eax
  int v8; // edi
  int16_t v9; // dx
  int v10; // eax
  int16_t i; // cx
  int v12; // eax
  int j; // eax
  int v14; // eax
  int v15; // eax
  _BYTE v18[16]; // [esp+8h] [ebp-2Ch] BYREF
  int16_t v19[2]; // [esp+18h] [ebp-1Ch] BYREF
  int v20; // [esp+1Ch] [ebp-18h]
  int v21; // [esp+20h] [ebp-14h]
  int v22; // [esp+24h] [ebp-10h]
  int v23; // [esp+28h] [ebp-Ch]
  _BOOL1 v24; // [esp+2Ch] [ebp-8h]
  _BOOL1 v25; // [esp+30h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = (uint16_t)ships_197F9C[a2].star;
  v3 = v2 >= 1000 && v2 < 1500;
  v24 = v3;
  v4 = v2 >= 500 && v2 < 1000;
  v25 = v4;
  v5 = 0;
  v6 = *(_WORD *)(dword_19C5A4 + 8 * a1);
  v19[1] = -1;
  v19[0] = v6;
  while ( 1 )
  {
    v7 = sub_9BF1C(v5);
    v8 = (int16_t)v7;
    v23 = v7;
    if ( (int16_t)v7 != -1 )
    {
      CalcFleetTravel_FF799(v19, v5, v18);
      if ( v18[5] )
      {
        v9 = v18[4];
        byte_19C54C[v5] = 1;
        if ( v24 )
        {
          v9 += 1000;
        }
        else if ( v25 )
        {
          v9 += 2000;
        }
        v10 = dword_19C5A0 + 28 * (int16_t)v23;
        if ( *(int16_t *)(v10 + 12) == -1 || v9 < *(int16_t *)(v10 + 12) )
        {
          for ( i = 0; i < 5; ++i )
          {
            v12 = 2 * i + 113 * v5 + ((uint8_t*)stars_19306C);
            if ( *(int16_t *)(v12 + 74) > -1 )
            {
              LOWORD(v12) = *(_WORD *)(v12 + 74);
              v22 = -1;
              v21 = v12;
              for ( j = 0; (int16_t)j < *(int16_t *)(dword_1975C4 + 8) && (int16_t)v22 == -1; ++j )
              {
                v20 = 28 * (int16_t)j;
                if ( *(_WORD *)(v20 + dword_19C5A0 + 10) == (_WORD)v21 )
                  v22 = j;
              }
              if ( (int16_t)v22 > -1 )
              {
                v14 = 28 * (int16_t)v22 + dword_19C5A0;
                *(_BYTE *)(v14 + 20) = 0;
                *(_WORD *)(v14 + 12) = v9;
                *(_WORD *)(v14 + 16) = a2;
                *(_WORD *)(v14 + 21) = a1;
              }
            }
          }
        }
      }
      else if ( v18[0] )
      {
        v15 = dword_19C5A0 + 28 * v8;
        if ( *(int16_t *)(v15 + 12) == -1 )
          *(_BYTE *)(v15 + 20) = 1;
      }
    }
    if ( ++v5 >= 72 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9ABE6 je epilog funkce */
  }
}
// 19306C: using guessed type int stars_19306C;
// 1975C4: using guessed type int dword_1975C4;
// 197F9C: using guessed type int ships_197F9C;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5A4: using guessed type int dword_19C5A4;


//----- (0009B998) --------------------------------------------------------
void sub_9B998( int a1, int a2)
{
  int16_t v2; // ax
  _BOOL1 v3; // dl
  _BOOL1 v4; // al
  int16_t v5; // si
  int16_t v6; // ax
  int v7; // eax
  int v8; // edi
  int16_t v9; // dx
  int v10; // eax
  int16_t i; // cx
  int v12; // eax
  int j; // eax
  int v14; // eax
  int v15; // eax
  _BYTE v18[16]; // [esp+8h] [ebp-2Ch] BYREF
  int16_t v19[2]; // [esp+18h] [ebp-1Ch] BYREF
  int v20; // [esp+1Ch] [ebp-18h]
  int v21; // [esp+20h] [ebp-14h]
  int v22; // [esp+24h] [ebp-10h]
  int v23; // [esp+28h] [ebp-Ch]
  _BOOL1 v24; // [esp+2Ch] [ebp-8h]
  _BOOL1 v25; // [esp+30h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = (uint16_t)ships_197F9C[a2].star;
  v3 = v2 >= 1000 && v2 < 1500;
  v24 = v3;
  v4 = v2 >= 500 && v2 < 1000;
  v25 = v4;
  v5 = 0;
  v6 = *(_WORD *)(dword_19C5A4 + 8 * a1 + 2);
  v19[1] = -1;
  v19[0] = v6;
  while ( 1 )
  {
    v7 = sub_9BF1C(v5);
    v8 = (int16_t)v7;
    v23 = v7;
    if ( (int16_t)v7 != -1 )
    {
      CalcFleetTravel_FF799(v19, v5, v18);
      if ( v18[5] )
      {
        v9 = v18[4];
        byte_19C54C[v5] = 1;
        if ( v24 )
        {
          v9 += 1000;
        }
        else if ( v25 )
        {
          v9 += 2000;
        }
        v10 = dword_19C5A0 + 28 * (int16_t)v23;
        if ( *(int16_t *)(v10 + 14) == -1 || v9 < *(int16_t *)(v10 + 14) )
        {
          for ( i = 0; i < 5; ++i )
          {
            v12 = 2 * i + 113 * v5 + ((uint8_t*)stars_19306C);
            if ( *(int16_t *)(v12 + 74) > -1 )
            {
              LOWORD(v12) = *(_WORD *)(v12 + 74);
              v22 = -1;
              v21 = v12;
              for ( j = 0; (int16_t)j < *(int16_t *)(dword_1975C4 + 8) && (int16_t)v22 == -1; ++j )
              {
                v20 = 28 * (int16_t)j;
                if ( *(_WORD *)(v20 + dword_19C5A0 + 10) == (_WORD)v21 )
                  v22 = j;
              }
              if ( (int16_t)v22 > -1 )
              {
                v14 = 28 * (int16_t)v22 + dword_19C5A0;
                *(_BYTE *)(v14 + 20) = 0;
                *(_WORD *)(v14 + 14) = v9;
                *(_WORD *)(v14 + 18) = a2;
                *(_WORD *)(v14 + 21) = a1;
              }
            }
          }
        }
      }
      else if ( v18[0] )
      {
        v15 = dword_19C5A0 + 28 * v8;
        if ( *(int16_t *)(v15 + 14) == -1 )
          *(_BYTE *)(v15 + 20) = 1;
      }
    }
    if ( ++v5 >= 72 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9ABE6 je epilog funkce */
  }
}
// 19306C: using guessed type int stars_19306C;
// 1975C4: using guessed type int dword_1975C4;
// 197F9C: using guessed type int ships_197F9C;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5A4: using guessed type int dword_19C5A4;


//----- (0009BB40) --------------------------------------------------------
char sub_9BB40()
{
  int v0; // ebx
  int v1; // eax
  int16_t i; // bx

  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    byte_19C5B2[v1] = 0;
  }
  while ( (int16_t)v0 < 45 );
  for ( i = 0; i < numPlanets_1999A2; ++i )
  {
    LOBYTE(v1) = Hook150_1E41EE(planets_1930D4[i].star, currentPlayer_19999C);   /* 1.50 9BB72 */
    if ( (_BYTE)v1 )
      LOBYTE(v1) = SetBit_127712((int)byte_19C5B2, i);
  }
  return v1;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0009BB95) --------------------------------------------------------
_BOOL1 sub_9BB95(_WORD *a1)
{
  _BOOL1 v1; // dl
  _BOOL1 v2; // dh
  _BOOL1 v3; // dl
  int16_t v4; // ax

  v1 = *(int16_t *)((char *)a1 + 101) > -1 && *(int16_t *)((char *)a1 + 101) < 500;
  v2 = v1;
  v3 = *(int16_t *)((char *)a1 + 101) >= 1000 && *(int16_t *)((char *)a1 + 101) < 1500;
  if ( a1[18] == 1 )
    v4 = a1[14];
  else
    v4 = -1;
  return v2 || v3 && v4 == -1;
}


//----- (0009BBED) --------------------------------------------------------
int16_t sub_9BBED()
{
  int16_t result; // ax
  int v1; // eax

  /* wave 182: comparators from the asm (ecx at 0x9BC12 / 0x9BC1E / 0x9BC2A):
     0 = climate (+8), 1 = minerals (+4), 2 = size (+0) */
  result = word_182306;
  if ( (uint16_t)word_182306 > 2u )
    return result;
  v1 = dword_1975C4;
  qsort((void *)(intptr_t)dword_19C5A0, *(int16_t *)(v1 + 8), 28,
        word_182306 == 0 ? sub_9CCFF : word_182306 == 1 ? sub_9CD17 : sub_9CD0C);
  return result;
}
// 182306: using guessed type int16_t word_182306;
// 1975C4: using guessed type int dword_1975C4;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009BC46) --------------------------------------------------------
void sub_9BC46( int a1)
{
  int16_t v1; // ax
  char v2; // cl
  int16_t v3; // si
  int16_t v4; // bx
  int16_t v5; // [esp+0h] [ebp-34h]
  _DWORD v6[2]; // [esp+4h] [ebp-30h] BYREF
  int v7; // [esp+Ch] [ebp-28h] BYREF
  int v8; // [esp+10h] [ebp-24h] BYREF
  int v9; // [esp+14h] [ebp-20h] BYREF
  int v10; // [esp+18h] [ebp-1Ch] BYREF
  int v11; // [esp+1Ch] [ebp-18h]
  int v12; // [esp+20h] [ebp-14h]
  int v13; // [esp+24h] [ebp-10h]
  char v14; // [esp+28h] [ebp-Ch]
  char v15; // [esp+2Ch] [ebp-8h]
  _BOOL1 v16; // [esp+30h] [ebp-4h]

  v5 = a1;   /* wave 181: v5 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v12 = 0;
  v13 = 0;
  v11 = 0;
  v1 = sub_9BF1C(a1);
  v2 = 0;
  v14 = 0;
  v15 = byte_19C5EA;
  v6[0] = -437984286;
  v6[1] = -488381468;
  if ( v1 != -1 && (byte_19C5EA || byte_19C5E9) )
  {
    if ( byte_19C5E0 != 1 && (byte_19C5E2 == 1 || !v15 && byte_19C5E9) )
      v14 = 1;
    else
      v2 = 1;
    v3 = v2 ? *(_WORD *)(28 * v1 + dword_19C5A0 + 16) : *(_WORD *)(28 * v1 + dword_19C5A0 + 18);
    v4 = *(_WORD *)(dword_19C5A0 + 28 * v1 + 21);
    if ( v3 != -1 )
    {
      v16 = ships_197F9C[v3].status == 1;
      sub_9A4F1(v4, &v10, &v8);
      if ( v2 )
      {
        if ( v3 > -1 )
        {
          if ( byte_19C54C[v5] )
          {
            if ( !v16 )
            {
              sub_911D5(v5, 443, 17, 180, 116, v12, v13, v11, &v7, &v9);
              if ( (int16_t)ApproxDistance_134637(v10, v8, v7 + 4, v9 + 3) > 10 )
              {
                sub_A11C0(v10 + 7, v8 + 2, v7 + 2, v9 + 2, (int)v6, mapAnimFrame_19995E);
                mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
              }
            }
          }
        }
      }
      if ( v14 && v3 > -1 && byte_19C54C[v5] && !v16 )
      {
        sub_911D5(v5, 443, 17, 180, 116, v12, v13, v11, &v7, &v9);
        if ( (int16_t)ApproxDistance_134637(v10, v8, v7 + 4, v9 + 3) > 10 )
        {
          sub_A11C0(v10 + 8, v8 + 2, v7 + 2, v9 + 2, (int)v6, mapAnimFrame_19995E);
          mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
}
// 99510: using guessed type int[3];
// 197F9C: using guessed type int ships_197F9C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5E0: using guessed type char byte_19C5E0;
// 19C5E2: using guessed type char byte_19C5E2;
// 19C5E9: using guessed type char byte_19C5E9;
// 19C5EA: using guessed type char byte_19C5EA;


//----- (0009BF1C) --------------------------------------------------------
int sub_9BF1C( int a1)
{
  int16_t v2; // dx
  int16_t i; // ax

  v2 = -1;
  for ( i = 0; i < *(int16_t *)(dword_1975C4 + 8) && v2 == -1; ++i )
  {
    if ( planets_1930D4[*(int16_t *)(28 * i + dword_19C5A0 + 10)].star == a1 )
      v2 = i;
  }
  return v2;   /* wave 181: tail loc_9AA7C `mov     eax, edx` */
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009BF70) --------------------------------------------------------
void DrawPlanetsListRow_9BF70()
{
  int v0; // ebx
  int v1; // eax
  int v2; // eax
  _WORD *v3; // eax
  int v4 = 0; // edx
  int16_t v5; // si
  int v6; // edx
  int v7; // ebx
  uint8_t v8; // al
  int v9; // ecx
  int v10; // eax
  _BOOL1 v11; // al
  _BOOL1 v12; // cl
  int v13; // eax
  int16_t v14; // ax
  char *v15; // esi
  char *v16; // eax
  int16_t v17; // cx
  int16_t v18; // ax
  int16_t v19; // cx
  int16_t v20; // si
  char *v21; // eax
  char v22; // al
  int16_t v23; // ax
  int v24; // esi
  int16_t v25; // cx
  char *v26; // eax
  int64_t v27; // rax
  int16_t v28; // bx
  char *v29; // esi
  int16_t v30; // di
  int16_t v31; // si
  int16_t v32; // dx
  int16_t v33; // ax
  int16_t v34; // cx
  char *v35; // eax
  int v36; // edi
  int v37; // esi
  int v38; // esi
  int v39 = 0; // eax
  int16_t v40; // cx
  char *v41; // eax
  int v42 = 0; // eax
  int16_t v43; // cx
  char *v44; // eax
  int v45 = 0; // eax
  int v46; // [esp-4h] [ebp-B6h]
  int v47; // [esp-4h] [ebp-B6h]
  int v48; // [esp-4h] [ebp-B6h]
  char v49[100]; // [esp+0h] [ebp-B2h] BYREF
  char v50[80]; // [esp+64h] [ebp-4Eh] BYREF
  char v51[32]; // [esp+B4h] [ebp+2h] BYREF
  char v52[20]; // [esp+D4h] [ebp+22h] BYREF
  _BYTE v53[8]; // [esp+E8h] [ebp+36h] BYREF
  int v54; // [esp+F0h] [ebp+3Eh]
  int v55; // [esp+F4h] [ebp+42h] BYREF
  int v56; // [esp+F8h] [ebp+46h]
  int v57; // [esp+FCh] [ebp+4Ah]
  _WORD *v58; // [esp+100h] [ebp+4Eh]
  _WORD *v59; // [esp+104h] [ebp+52h]
  int v60; // [esp+108h] [ebp+56h]
  int v61; // [esp+10Ch] [ebp+5Ah]
  int v62; // [esp+110h] [ebp+5Eh]
  int v63; // [esp+114h] [ebp+62h]
  int v64; // [esp+118h] [ebp+66h]
  int v65; // [esp+11Ch] [ebp+6Ah]
  int v66; // [esp+120h] [ebp+6Eh]
  int v67; // [esp+124h] [ebp+72h]
  int v68; // [esp+128h] [ebp+76h]
  int v70_fontH;   /* vlna 127: vyska fontu z GetFontHeight_122259 (asm: mov edi, eax) */
  int v69; // [esp+12Ch] [ebp+7Ah]
  _BOOL1 v70; // [esp+130h] [ebp+7Eh]

  v55 = -1;
  v0 = *(int16_t *)(dword_1975C4 + 12);
  v1 = v0 + 8;
  if ( v0 + 8 > v0 + *(int16_t *)(dword_1975C4 + 8) )
    v1 = v0 + *(int16_t *)(dword_1975C4 + 8);
  v69 = 0;
  v60 = v1;
  while ( 1 )
  {
    HIWORD(v45) = HIWORD(dword_1975C4);
    if ( (int16_t)v69 >= (int16_t)v60 - *(int16_t *)(dword_1975C4 + 12) )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9B7DF je epilog funkce */
    LOWORD(v45) = *(_WORD *)(dword_1975C4 + 12);
    v2 = v69 + v45;
    v65 = v2;
    LOWORD(v2) = word_1822B8[(int16_t)v69];
    v57 = v2 + 39;
    HIWORD(v4) = HIWORD(dword_19C5A0);
    v3 = (_WORD *)(dword_19C5A0 + 28 * (int16_t)v65);
    LOWORD(v4) = v3[5];
    v5 = 0;
    v66 = v4;
    v68 = 0;
    if ( (int16_t)v4 != -1 )
      break;
LABEL_40:
    ++v69;
  }
  v6 = 17 * (int16_t)v4;
  v7 = v6 + (uint8_t*)planets_1930D4;
  LOWORD(v6) = *(uint8_t *)(v6 + (uint8_t*)planets_1930D4 + 2);
  v64 = v6;
  LOWORD(v6) = v3[3];
  LOWORD(v3) = v3[4];
  v59 = v3;
  LOWORD(v3) = *(uint8_t *)(v7 + 6);
  v61 = v6;
  v58 = v3;
  v8 = 0;
  if ( (uint16_t)word_19C5AC > 1u )
  {
    if ( byte_19C5E8 != (_WORD)v69 )
      goto LABEL_12;
  }
  else if ( byte_19C5E8 != (_WORD)v69 || !byte_19C5E4 )
  {
    if ( byte_19C5E8 == (_WORD)v69 )
      v8 = 2;
LABEL_12:
    v9 = 17 * (int16_t)v66;
    sub_9A04B((char *)*(int16_t *)(v9 + (uint8_t*)planets_1930D4), v53, v8);
    v70 = *(int16_t *)(v9 + (uint8_t*)planets_1930D4) != -1;
    SetWindow_128AB6(v68 + 18, v57, v68 + 104, (int16_t)(word_1822BA[(int16_t)v69] + v57));
    EnableClipping_12B634();
    SetFontStyle_120BB5(1, (int)v53);
    v10 = 113 * (int16_t)v64 + ((uint8_t*)stars_19306C);
    if ( *(char *)(v10 + 40) > 0 && *(_BYTE *)(v10 + 40) != 11 )
      v5 = *(char *)(v10 + 40);
    v5 = Hook150_1E4308((int16_t)v66, v5);   /* 1.50 9C0F8: call sub_1E4308 */
        v11 = sub_78C5B(v5);
    v12 = v11;
    if ( v5 > 0 && v11 )
    {
      v13 = ((uint8_t*)stars_19306C) + 113 * (int16_t)v64;
      if ( *(_BYTE *)(v13 + 40) == 9 )
      {
        v14 = sub_7A352(v13);
        if ( v14 == -1 )
        {
          if ( v5 == 10 )
            v15 = GetHString_7A990(0x140u);
          else
            v15 = (char *)dword_18F9B8[v5];
        }
        else
        {
          v15 = (char *)(129 * v14 + ((uint8_t*)ships_197F9C));
        }
        strcpy(v50, v15);
        goto LABEL_27;
      }
      if ( v12 && (int8_t)planets_1930D4[(int16_t)v66].special == v5 )
      {
        strcpy(v50, (char *)dword_18F9B8[v5]);
LABEL_27:
        PrintCentered_1210FD(v68 + 61, v57, (int)v50);
      }
    }
    SetFontStyle_120BB5(2, (int)v53);
    v62 = (50 - 2 * GetFontHeight_122259()) / 2 - 4;
    v54 = (int16_t)v66;
    /* vlna 89: asm `movsx eax, word ptr [var_14] / mov [var_44], eax /
       call GetPlanetNameRaw_77B42` - tyz index, ktery se uklada do v54 */
    v16 = GetPlanetNameRaw_77B42((int16_t)v66);
    strcpy(v51, v16);
    FitFontToWidth_8FDA1((int)v51, (int)v53, 2, 2, 0, 86, 1);
    v17 = v57;
    v18 = GetFontHeight_122259();
    v19 = v17 + 50;
    v20 = v68 + 61;
    PrintCentered_1210FD(v68 + 61, v19 - 2 * v18, (int)v51);
    if ( v70 )
    {
      v21 = (char *)(3753 * (int8_t)colonies_192B18[planets_1930D4[v54].colony].owner
                         + (uint8_t*)players_197F98
                         + 21);
    }
    else
    {
      v22 = sub_7A47A(v64, &v55);   /* vlna 127: navratova hodnota se zahazovala */
      if ( !v22 )
      {
LABEL_33:
        DisableClipping_12B65C();
        ResetWindow_128BE7();
        v24 = (int16_t)v59;
        v56 = v68 + 140;
        v67 = v62 + v57;
        FitFontToWidth_8FDA1(dword_18F990[(int16_t)v59], (int)v53, 2, 2, -1, 65, 1);
        /* PORT (vlna 127): asm `call GetFontHeight_122259 / mov edi, eax` - vyska fontu
           se schovava do EDI a o par instrukci dal z ni vznika y druheho
           radku sloupce CLIMATE (`add edi, var_10` = v67, pak `add edi, 4`,
           `movsx edx, di`). IDA hodnotu zahodila a y vzala ze `SWORD2` navratu
           `sprintf` - stejny artefakt jako u seznamu na INFO (vlna 123).
           Dusledek: "2 Food" / "0 Food" se kreslilo mimo radek. */
        v70_fontH = GetFontHeight_122259();
        v25 = v56;
        PrintCentered_1210FD(v56, v67, dword_18F990[v24]);
        SetFontStyle_120BB5(1, (int)v53);
        v46 = *(int16_t *)(28 * (int16_t)v65 + dword_19C5A0 + 2);
        if ( g_orion150 )   /* 1.50 09C34B: sub_1E1630 - sub_1E841B prints halves (x.5) */
          sub_1E841B((int)(intptr_t)v49, (uint16_t)v46);
        else
        {
          v26 = GetHString_7A990(0x141u);
          v27 = sprintf(v49, v26, v46);
        }
        PrintCentered_1210FD(v25, (int16_t)(v67 + v70_fontH + 4), (int)v49);   /* vlna 127 */
        v28 = (int16_t)v58;
        v29 = (char *)dword_192C74[(int16_t)v58];
        v56 = v68 + 217;
        strcpy(v49, v29);
        SetFontStyle_120BB5(2, (int)v53);
        v30 = v67 + GetFontHeight_122259() + 4;
        v31 = sub_9AF07(currentPlayer_19999C, v28);
        if ( v31 )
        {
          v34 = v56;
          PrintCentered_1210FD(v56, v67, (int)v49);
          SetFontStyle_120BB5(1, (int)v53);
          v35 = GetHString_7A990(0x142u);
          sprintf(v49, v35, v31);
          v32 = v30;
          v33 = v34;
        }
        else
        {
          v32 = v67 + GetFontHeight_122259() / 2;
          v33 = v56;
        }
        PrintCentered_1210FD(v33, v32, (int)v49);
        v36 = 28 * (int16_t)v65;
        v37 = v57;
        SetFontStyle_120BB5(2, (int)v53);
        v38 = v62 + v37;
        LOWORD(v39) = GetFontHeight_122259();
        v63 = v38 + v39 + 4;
        v40 = v68 + 311;
        PrintCentered_1210FD(v68 + 311, v38, dword_192BF4[(int16_t)v61]);
        SetFontStyle_120BB5(1, (int)v53);
        v47 = *(int16_t *)(v36 + dword_19C5A0 + 4);
        v41 = GetHString_7A990(0x152u);
        sprintf(v49, v41, v47);
        PrintCentered_1210FD(v40, v63, (int)v49);
        SetFontStyle_120BB5(2, (int)v53);
        LOWORD(v42) = GetFontHeight_122259();
        v63 = v38 + v42 + 4;
        v43 = v68 + 386;
        PrintCentered_1210FD(v68 + 386, v38, dword_192BE0[planets_1930D4[(int16_t)v66].size]);
        SetFontStyle_120BB5(1, (int)v53);
        v48 = *(int16_t *)(v36 + dword_19C5A0);
        v44 = GetHString_7A990(0x143u);
        sprintf(v49, v44, v48);
        PrintCentered_1210FD(v43, v63, (int)v49);
        if ( *(char *)(v36 + dword_19C5A0 + 26) >= 0 )
          FlicDraw_12A478(
            102 - *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 52),
            word_1822B8[(int16_t)v69] + 84 - *(_WORD *)(*(_DWORD *)(dword_19C598 + 52) + 2),
            *(_DWORD *)(dword_19C598 + 52));
        if ( *(char *)(dword_19C5A0 + 28 * (int16_t)v65 + 27) >= 0 )
          FlicDraw_12A478(
            18,
            word_1822B8[(int16_t)v69] + 84 - *(_WORD *)(*(_DWORD *)(dword_19C598 + 52) + 2),
            *(_DWORD *)(dword_19C598 + 52));
        goto LABEL_40;
      }
      GetPlayerName_784A0(v55, v52);
      v21 = v52;
    }
    sprintf(v49, "(%s)", v21);
    SetFontStyle_120BB5(1, (int)v53);
    v23 = GetFontHeight_122259();
    PrintCentered_1210FD(v20, v19 - v23 - 2, (int)v49);
    goto LABEL_33;
  }
  v8 = 1;
  goto LABEL_12;
}
// 9C175: conditional instruction was optimized away because si.2 is in (1..7F)
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1822B8: using guessed type int16_t word_1822B8[];
// 1822BA: using guessed type int16_t word_1822BA[32];
// 18F990: using guessed type int dword_18F990[];
// 18F9B8: using guessed type int dword_18F9B8[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192BE0: using guessed type int dword_192BE0[];
// 192BF4: using guessed type int dword_192BF4[];
// 192C74: using guessed type int dword_192C74[];
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C598: using guessed type int dword_19C598;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5AC: using guessed type int16_t word_19C5AC;
// 19C5E4: using guessed type char byte_19C5E4;
// 19C5E8: using guessed type char byte_19C5E8;


//----- (0009C600) --------------------------------------------------------
void DrawPlanetEta_9C600()
{
  int16_t v0; // bx
  int v1; // edx
  int16_t v2; // ax
  char v3; // cl
  char *v4; // eax
  int16_t v5; // dx
  int16_t v6; // ax
  _BOOL1 v7; // dl
  uint16_t v8; // ax
  char *v9; // esi
  int16_t v10; // ax
  uint16_t v11; // ax
  char *v12; // eax
  int16_t v13; // ax
  uint16_t v14; // ax
  char *v15; // eax
  void *v16; // edx
  _BOOL1 v17; // al
  char v18; // cl
  uint16_t v19; // ax
  char *v20; // eax
  char *v21; // eax
  int v22; // [esp-8h] [ebp-52h]
  int v23; // [esp-4h] [ebp-4Eh]
  int v24; // [esp-4h] [ebp-4Eh]
  int v25; // [esp-4h] [ebp-4Eh]
  int v26; // [esp-4h] [ebp-4Eh]
  int v27; // [esp-4h] [ebp-4Eh]
  char v28[200]; // [esp+0h] [ebp-4Ah] BYREF
  char v29[100]; // [esp+C8h] [ebp+7Eh] BYREF
  char v30[100]; // [esp+12Ch] [ebp+E2h] BYREF
  int v31; // [esp+190h] [ebp+146h]
  int v32; // [esp+194h] [ebp+14Ah]

  v0 = word_1999BC;
  v1 = word_1999BC;
  v2 = sub_9BF1C(word_1999BC);
  v31 = 533;
  v32 = 143;
  v3 = 0;
  if ( *(_BYTE *)(28 * v2 + dword_19C5A0 + 20) == 1 )
  {
    v23 = 113 * v1 + ((uint8_t*)stars_19306C);
    v4 = GetHString_7A990(0x144u);
    sprintf(v28, v4, v23);
    SetFontStyle_120BB5(1, (int)&unk_1822A8);
    v5 = GetFontHeight_122259() / 2 + 143;
    v6 = 533;
LABEL_55:
    PrintCentered_1210FD(v6, v5, (int)v28);
LABEL_56:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9B7E5 je epilog funkce */
  }
  if ( v0 < 1000 || v1 >= numStars_19999A + 1000 )
  {
    if ( (uint16_t)word_19C5AC > 1u )
      goto LABEL_56;
    if ( IsStarExploredBy_79E32(currentPlayer_19999C, v0) || (v17 = IsPlayerOmniscient_79E06(currentPlayer_19999C)) )
      v17 = 1;
    if ( byte_1992AD )
    {
      v18 = 2;
      if ( v17 )
      {
        v26 = ((uint8_t*)stars_19306C) + 113 * v0;
        if ( byte_1992AC == 1 )
        {
          v22 = 1;
          v19 = 105;
        }
        else
        {
          v22 = (uint8_t)byte_1992AC;
          v19 = 106;
        }
        v20 = GetHString_7A990(v19);
        sprintf(v28, v20, v22, v26);
      }
      else
      {
        v27 = (uint8_t)byte_1992AC;
        v21 = GetHString_7A990(0x14Cu);
        sprintf(v28, v21, v27);
      }
    }
    else
    {
      v18 = 1;
      strcpy(v28, GetHString_7A990(0x148u));
    }
    if ( (uint8_t)v18 <= 1u )
      v16 = &unk_1822A8;
    else
      v16 = &unk_1822B0;
    goto LABEL_54;
  }
  v7 = IsStarExploredBy_79E32(currentPlayer_19999C, v0 - 1000) || IsPlayerOmniscient_79E06(currentPlayer_19999C);
  if ( stars_19306C[v0 - 1000].spectralClass == 6 )
  {
    v8 = 325;
  }
  else
  {
    if ( v7 )
    {
      strcpy(v29, (char *)(((uint8_t*)stars_19306C) + 113 * (v0 - 1000)));
      v30[0] = 0;
      if ( (uint16_t)word_19C5AC <= 1u )
      {
        if ( *((_BYTE *)&word_19C164 + v0) )
        {
          v10 = sub_9A5E8(v0 - 1000);
          if ( v10 > 0 )
          {
            if ( v10 == 1 )
            {
              v24 = 1;
              v11 = 336;
            }
            else
            {
              v24 = v10;
              v11 = 337;
            }
            v12 = GetHString_7A990(v11);
            sprintf(v30, v12, v24);
          }
          v3 = 2;
        }
        else
        {
          v3 = 1;
          strcpy(v30, GetHString_7A990(0x146u));
        }
      }
      sprintf(v28, "%s%s", v30, v29);
      goto LABEL_34;
    }
    if ( (uint16_t)word_19C5AC > 1u )
    {
      v9 = GetHString_7A990(0x94u);
      goto LABEL_33;
    }
    if ( *((_BYTE *)&word_19C164 + v0) )
    {
      v13 = sub_9A5E8(v0 - 1000);
      if ( v13 > 0 )
      {
        if ( v13 == 1 )
        {
          v25 = 1;
          v14 = 331;
        }
        else
        {
          v25 = v13;
          v14 = 332;
        }
        v15 = GetHString_7A990(v14);
        sprintf(v28, v15, v25);
      }
      v3 = 2;
      goto LABEL_34;
    }
    v8 = 327;
  }
  v9 = GetHString_7A990(v8);
  v3 = 1;
LABEL_33:
  strcpy(v28, v9);
LABEL_34:
  if ( v3 )
  {
    if ( (uint8_t)v3 <= 1u )
      v16 = &unk_1822A8;
    else
      v16 = &unk_1822B0;
  }
  else
  {
    v16 = &unk_1822A0;
  }
LABEL_54:
  SetFontStyle_120BB5(2, (int)v16);
  v5 = v32 + (GetFontHeight_122259() + 2) / 2;
  v6 = v31;
  goto LABEL_55;
}
// 9C865: conditional instruction was optimized away because cl.1==2
// 9C999: conditional instruction was optimized away because cl.1 is in (1..2)
// 9C9A0: conditional instruction was optimized away because cl.1==2
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1992AC: using guessed type char byte_1992AC;
// 1992AD: using guessed type char byte_1992AD;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999BC: using guessed type int16_t word_1999BC;
// 19C164: using guessed type int16_t word_19C164;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5AC: using guessed type int16_t word_19C5AC;


//----- (0009C9F2) --------------------------------------------------------
int sub_9C9F2( int a1)
{
  int v2; // ebx
  int i; // edx
  _WORD *v4; // eax

  v2 = -1;
  for ( i = 0; (int16_t)i < word_19C5B0 && (int16_t)v2 == -1; ++i )
  {
    v4 = (_WORD *)(8 * (int16_t)i + dword_19C5A4);
    if ( a1 == *v4 || a1 == v4[1] )
      v2 = i;
  }
  return v2;
}
// 19C5A4: using guessed type int dword_19C5A4;
// 19C5B0: using guessed type int16_t word_19C5B0;


//----- (0009CA34) --------------------------------------------------------
int sub_9CA34(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return FlicDraw_12A478(
           102 - *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 52),
           word_1822B8[a2] + 84 - *(_WORD *)(*(_DWORD *)(dword_19C598 + 52) + 2),
           *(_DWORD *)(dword_19C598 + 52));
}
// 1822B8: using guessed type int16_t word_1822B8[];
// 19C598: using guessed type int dword_19C598;


//----- (0009CA6F) --------------------------------------------------------
int sub_9CA6F(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return FlicDraw_12A478(
           18,
           word_1822B8[a2] + 84 - *(_WORD *)(*(_DWORD *)(dword_19C598 + 52) + 2),
           *(_DWORD *)(dword_19C598 + 52));
}
// 1822B8: using guessed type int16_t word_1822B8[];
// 19C598: using guessed type int dword_19C598;


//----- (0009CAA0) --------------------------------------------------------
void sub_9CAA0()
{
  int16_t v0; // si
  int16_t v1; // dx
  int16_t v2; // ax
  int v3; // eax
  int16_t i; // si
  int16_t *v5; // eax
  _BOOL1 v6; // al
  char v7; // cl
  int v8; // eax
  _BOOL1 v9; // al
  char v10; // ch
  int v11; // eax
  int v12; // [esp+8h] [ebp-20h] BYREF
  int v13; // [esp+Ch] [ebp-1Ch]
  int v14; // [esp+10h] [ebp-18h] BYREF
  int v15; // [esp+14h] [ebp-14h]
  int v16; // [esp+18h] [ebp-10h]
  int v17; // [esp+1Ch] [ebp-Ch]
  int v18; // [esp+20h] [ebp-8h]
  int v19; // [esp+24h] [ebp-4h]

  v18 = 0;
  v19 = 0;
  v16 = 0;
  v13 = 0;
  v15 = 2;
  v17 = -1;
  SetWindow_128AB6(443, 17, 623, 133);
  EnableClipping_12B634();
  v0 = 226;
  if ( word_1999BC == -1 )
    goto LABEL_13;
  v1 = word_1999BC;
  if ( word_1999BC >= 1000 )
  {
    if ( word_1999BC >= numStars_19999A + 1000 )
      goto LABEL_7;
    v2 = word_1999BC - 1000;
  }
  else
  {
    v2 = word_1999BC;
  }
  sub_9BC46(v2);
LABEL_7:
  if ( v1 >= 1000 && v1 < numStars_19999A + 1000 )
    v1 -= 1000;
  sub_911D5(v1, 443, 17, 180, 116, v18, v19, v15, &v14, &v12);
  v3 = stars_19306C[v1].owner;
  if ( v3 > -1 )
    v0 = 6 * players_197F98[v3].color + 212;
  DrawFrame_1297C3(v14 - 1, v12 - 1, 9, 9, 1, v0);
LABEL_13:
  for ( i = 0; i < word_19C5B0; ++i )
  {
    v5 = (int16_t *)(8 * i + dword_19C5A4);
    v6 = *v5 != -1 && *((_BYTE *)v5 + 6);
    v7 = v6;
    v8 = dword_19C5A4 + 8 * i;
    v9 = *(int16_t *)(v8 + 2) != -1 && *(_BYTE *)(v8 + 7);
    v10 = v9;
    if ( v7 || v9 )
    {
      sub_9A4F1(i, &v14, &v12);
      sub_9AC79((int16_t)v14, (int16_t)v12, i, v7, v10);
    }
  }
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  DrawGalaxyMinimap_90C4F(17, 443, i, 180, 116, v18, v19, v16, (int16_t)v13, v15, v17, 0);   /* wave 184: 9CCAB eax = var_28 = 0 */
  v11 = dword_19C5A0;
  *(_WORD *)(dword_19C5A0 + 23) += 2 * *(char *)(dword_19C5A0 + 25);
  if ( *(char *)(v11 + 25) > 0 && *(int16_t *)(v11 + 23) >= 3
    || *(char *)(dword_19C5A0 + 25) < 0 && *(int16_t *)(dword_19C5A0 + 23) <= 0 )
  {
    *(_BYTE *)(dword_19C5A0 + 25) = -*(_BYTE *)(dword_19C5A0 + 25);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999BC: using guessed type int16_t word_1999BC;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5A4: using guessed type int dword_19C5A4;
// 19C5B0: using guessed type int16_t word_19C5B0;


//----- (0009CCFF) --------------------------------------------------------
int sub_9CCFF(const void *a1, const void *a2)
{
  return *(const int16_t *)((const char *)a2 + 8) - *(const int16_t *)((const char *)a1 + 8);
}


//----- (0009CD0C) --------------------------------------------------------
int sub_9CD0C(const void *a1, const void *a2)
{
  return *(const int16_t *)a2 - *(const int16_t *)a1;
}


//----- (0009CD17) --------------------------------------------------------
/* wave 182: loc_9CD17 - the minerals comparator of sub_9BBED (no proc in IDA) */
int sub_9CD17(const void *a1, const void *a2)
{
  return *(const int16_t *)((const char *)a2 + 4) - *(const int16_t *)((const char *)a1 + 4);
}


//----- (0009CD24) --------------------------------------------------------
/* vlna 89: `enter 1C0h,0 / push eax / push edx` - var_1C4 (=v20) a var_1C8 (=v19)
   jsou SPILLNUTE registrove argumenty, ktere IDA nechala neinicializovane. */
int16_t sub_9CD24( int16_t a1, int16_t a2)
{
  int16_t v0; // cx
  char v1; // bl
  int64_t v2; // rax
  _WORD *v3; // eax
  uint16_t v4; // ax
  int v5; // eax
  int v6 = 0; // eax
  uint16_t v7; // ax
  char *v8; // eax
  _BYTE *v9; // eax
  int v10; // edx
  int v11; // eax
  _BYTE *v12; // eax
  int v13; // eax
  char v14; // al
  int v16; // [esp-8h] [ebp-14Eh]
  int v17; // [esp-4h] [ebp-14Ah]
  _BYTE *v18; // [esp-4h] [ebp-14Ah]
  int16_t v19; // [esp+0h] [ebp-146h]
  int16_t v20; // [esp+4h] [ebp-142h]
  _BYTE v21[200]; // [esp+8h] [ebp-13Eh] BYREF
  char v22[200]; // [esp+D0h] [ebp-76h] BYREF
  _BYTE v23[40]; // [esp+198h] [ebp+52h] BYREF
  int v24; // [esp+1C0h] [ebp+7Ah] BYREF
  int v25; // [esp+1C4h] [ebp+7Eh]

  v20 = a1;   /* vlna 89: var_1C4 = spillnute EAX */
  v19 = a2;   /* vlna 89: var_1C8 = spillnute EDX */
  v0 = -1;
  v1 = 0;
  WORD2(v2) = 0;
  v24 = -1;
  while ( SWORD2(v2) < *(int16_t *)(dword_1975C4 + 8) && !v1 )
  {
    v3 = (_WORD *)(dword_19C5A0 + 28 * SWORD2(v2));
    if ( v3[5] == v20 )
    {
      if ( v19 == 1 )
        v0 = v3[8];
      else
        v0 = v3[9];
      if ( !sub_8A16A(v0) )
      {
        if ( v19 == 1 )
          v4 = 329;
        else
          v4 = 330;
        strcpy(v22, GetHString_7A990(v4));
        /* vlna 89: asm `movsx eax, [var_1C4] / call GetPlanetNameRaw_77B42 / push eax` */
        v5 = GetPlanetNameRaw_77B42(v20);
        v2 = sprintf(v21, v22, v5);
        sub_77433(v21);
      }
      v1 = 1;
    }
    ++WORD2(v2);
  }
  LOWORD(v6) = v0;
  if ( v0 != -1 )
  {
    v6 = FindStarAt_7A3E3(ships_197F9C[v0].x, ships_197F9C[v0].y);
    if ( (int16_t)v6 == -1 )
    {
      LOWORD(v24) = v0;
      v6 = sub_78D86((int)(intptr_t)&v24);   /* wave 184: 9CE22 lea eax, [var_8] */
      v25 = v6;
      if ( (int16_t)v6 != -1 )
        goto LABEL_20;
      v6 = 17 * (int16_t)players_197F98[currentPlayer_19999C].homePlayerId;
      LOWORD(v6) = *(uint8_t *)((uint8_t*)planets_1930D4 + v6 + 2);
    }
    v25 = v6;
LABEL_20:
    if ( (int16_t)v25 != -1 )
    {
      LOWORD(v24) = v0;
      CalcFleetTravel_FF799((int16_t *)&v24, v25, &byte_1992A8);
      if ( byte_1992AC == 1 )
      {
        v17 = 1;
        v7 = 331;
      }
      else
      {
        v17 = (uint8_t)byte_1992AC;
        v7 = 332;
      }
      v8 = GetHString_7A990(v7);
      sprintf(v23, v8, v17);
      if ( v19 == 1 )
      {
        strcpy(v22, GetHString_7A990(0x14Du));
        if ( byte_1992AC )
          v9 = v23;
        else
          v9 = &unk_179B78;
        v18 = v9;
        v10 = 113 * (int16_t)v25;
        v11 = ((uint8_t*)stars_19306C);
      }
      else
      {
        strcpy(v22, GetHString_7A990(0x14Eu));
        if ( byte_1992AC )
          v12 = v23;
        else
          v12 = &unk_179B78;
        v18 = v12;
        v11 = 113 * (int16_t)v25;
        v10 = ((uint8_t*)stars_19306C);
      }
      v16 = v10 + v11;
      /* vlna 89: asm `movsx eax, [var_1C4] / call GetPlanetNameRaw_77B42 / push eax` */
      v13 = GetPlanetNameRaw_77B42(v20);
      sprintf(v21, v22, v13, v16, v18);
      v14 = ConfirmDialog_77658((int)v21);   /* wave 182: YES/NO answer was dropped */
      if ( v14 )
      {
        SetShipsDestination_FFD08((int16_t *)&v24, v25, &byte_1992A8);
        sub_9CFA8();
        sub_A1BF4(129 * v0 + ((uint8_t*)ships_197F9C));
      }
      LOWORD(v6) = dword_19C598;
      *(_BYTE *)(dword_19C598 + 274) = 1;
    }
  }
  return v6;
}
// 77433: using guessed type int sub_77433(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 1992A8: using guessed type char byte_1992A8;
// 1992AC: using guessed type char byte_1992AC;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C598: using guessed type int dword_19C598;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009CFA8) --------------------------------------------------------
void sub_9CFA8()
{
  int16_t i; // bx
  int v1; // eax
  int v2; // edx
  int16_t j; // bx
  int v4; // esi
  int16_t v5; // cx
  int16_t v6; // di
  int v7; // eax
  int16_t v8; // ax
  int16_t v9; // ax
  int v10; // eax
  char v11; // [esp+4h] [ebp-4h]

  for ( i = 0; i < *(int16_t *)(dword_1975C4 + 8); ++i )
  {
    v1 = 28 * i;
    v2 = dword_19C5A0;
    *(_BYTE *)(dword_19C5A0 + v1 + 26) = -1;
    *(_BYTE *)(v2 + v1 + 27) = -1;
  }
  for ( j = 0; j < numShips_199994; ++j )
  {
    v4 = 129 * j;
    v5 = DecodeShipLocation_78E07(*(int16_t *)(v4 + ((uint8_t*)ships_197F9C) + 101));
    v6 = -1;
    if ( GetShipOwner_77FF5(j) == currentPlayer_19999C
      && v5 > -1
      && (*(_BYTE *)(v4 + ((uint8_t*)ships_197F9C) + 17) == 1 || *(_BYTE *)(v4 + ((uint8_t*)ships_197F9C) + 17) == 4) )
    {
      v11 = sub_79BEB(j, v5);
      v7 = ((uint8_t*)ships_197F9C) + 129 * j;
      if ( *(_WORD *)(v7 + 36) == 1 )
        v8 = *(_WORD *)(v7 + 28);
      else
        v8 = -1;
      if ( v8 > -1 )
      {
        v9 = sub_9AA83(v8);
        v6 = v9;
      }
      if ( v6 > -1 )
      {
        v10 = 28 * v6 + dword_19C5A0;
        if ( ships_197F9C[j].design.type == 1 )
          *(_BYTE *)(v10 + 26) = v11;
        else
          *(_BYTE *)(v10 + 27) = v11;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
}
// 1975C4: using guessed type int dword_1975C4;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009D0C6) --------------------------------------------------------
int DrawPlanetsScreen_9D0C6()
{
  int16_t i; // dx
  int16_t v1; // bx
  int v2; // eax
  int result; // eax

  if ( word_19994C )
  {
    SetPageBack_124D7A();
    Fill_128C32(0, 0, 639, 479, 0);
    FlicDraw_12A478(0, 0, *(_DWORD *)dword_19C598);
    CopyBackToOff_124E36();
    word_19994C = 0;
    SetPageOff_124D41();
  }
  Fill_128C32(0, 0, 639, 479, 0);
  FlicDraw_12A478(0, 0, *(_DWORD *)dword_19C598);
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  if ( sub_113F8C() == word_19C5AE )
    byte_19C5E7 = 1;
  sub_9A125();
  sub_9CAA0();
  UpdateScrollBar_A0226((int16_t *)dword_1975C4, (void (*)(_DWORD))sub_9A1F0);
  DrawPlanetsListRow_9BF70();
  if ( word_1999BC > -1 )
    DrawPlanetEta_9C600();
  for ( i = 0; i < word_19C5B0 && !byte_19C5E5; ++i )
  {
    v1 = *(int16_t *)((char *)&shipList_1975D4 + 5 * word_1906C2[6 * *(int16_t *)(dword_19C5A4 + 8 * i + 4)]);
    v2 = 129 * v1 + ((uint8_t*)ships_197F9C);
    if ( *(int16_t *)(v2 + 101) >= 500 && (*(_BYTE *)(v2 + 17) == 1 || *(_BYTE *)(v2 + 17) == 4) )
      sub_9BC46((uint16_t)ships_197F9C[v1].star);
  }
  FlicSetFrame_12B753(dword_1822FE, (uint8_t)byte_19C5E0);
  FlicDraw_12A478(454, 386, dword_1822FE);
  FlicSetFrame_12B753(dword_182302, (uint8_t)byte_19C5E2);
  result = FlicDraw_12A478(454, 413, dword_182302);
  byte_19C5E3 = 0;
  return result;
}
// 1822FE: using guessed type int dword_1822FE;
// 182302: using guessed type int dword_182302;
// 1906C2: using guessed type int16_t word_1906C2[];
// 1975C4: using guessed type int dword_1975C4;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19994C: using guessed type int16_t word_19994C;
// 1999BC: using guessed type int16_t word_1999BC;
// 19C598: using guessed type int dword_19C598;
// 19C5A4: using guessed type int dword_19C5A4;
// 19C5AE: using guessed type int16_t word_19C5AE;
// 19C5B0: using guessed type int16_t word_19C5B0;
// 19C5E0: using guessed type char byte_19C5E0;
// 19C5E2: using guessed type char byte_19C5E2;
// 19C5E3: using guessed type char byte_19C5E3;
// 19C5E5: using guessed type char byte_19C5E5;
// 19C5E7: using guessed type char byte_19C5E7;


//----- (0009D252) --------------------------------------------------------
void PlanetsScreen_9D252()
{
  int v0; // edi
  int v1; // eax
  _WORD *v2; // eax
  int16_t v3; // ax
  int v4; // ebx
  int16_t v5; // dx
  int16_t v6; // dx
  int v7; // eax
  int *v8; // ebx
  int v9; // edx
  _DWORD *v10; // ecx
  int v11; // eax
  int v12 = 0; // eax
  int16_t v13; // si
  int v14; // eax
  int16_t v15; // dx
  char *v16; // ebx
  int v17; // eax
  _WORD *v18; // ebx
  int16_t v19; // ax
  int16_t i; // si
  int16_t v21; // ax
  _WORD *v22; // ebx
  char *v23; // eax
  char *v24; // eax
  char *v25; // eax
  int v26; // eax
  int v27; // [esp-4h] [ebp-78h]
  _BYTE v28[100]; // [esp+0h] [ebp-74h] BYREF
  int v29; // [esp+64h] [ebp-10h]
  char *v30; // [esp+68h] [ebp-Ch]
  int v31; // [esp+6Ch] [ebp-8h] BYREF
  char v32; // [esp+70h] [ebp-4h]

  AllocMainScreenBuffers_82348();
  v0 = 0;
  byte_19C5E5 = 1;
  sub_11946A(215);
  sub_6F52D();
  byte_182ACE = 0;
  byte_19C5E1 = 0;
  byte_19C5E7 = 0;
  word_19C5AC = -1;
  word_1999BC = -1;
  v31 = -1;
  byte_199F29 = 0;
  word_19C5AA = -1;
  dword_19C59C = 0;
  byte_19B995 = 1;
  byte_19C5DF = 0;
  byte_19C5E3 = 0;
  byte_19C5E4 = 0;
  byte_19C5E0 = 0;
  byte_19C5E2 = 0;
  word_19C5B0 = 0;
  mapAnimFrame_19995E = 0;
  sub_124B65();
  sub_99E07();
  if ( byte_19C5EA )
    byte_19C5E0 = 1;
  if ( byte_19C5E9 )
    byte_19C5E2 = 1;
  AssignAutoFunction_1191CA((int)DrawPlanetsScreen_9D0C6, 1);
  ClearFields_11C2F0();
  FadeOutAndClear_8F26E(0);
  LoadPalette_1205E6(6, 0, 254);
  sub_99A6F();
  sub_9A709(0);
  sub_995D1();
  v1 = dword_19C5A0;
  *(_WORD *)(dword_19C5A0 + 23) = 0;
  *(_BYTE *)(v1 + 25) = 1;
  sub_9BB40();
  BuildPlanetsList_9A2BA((int16_t *)(dword_1975C4 + 8));
  v2 = (_WORD *)dword_1975C4;
  *(_WORD *)dword_1975C4 = 407;
  v2[5] = 8;
  v2[7] = 407;
  v3 = GetScrollThumbPos_A00F1(v2);
  v4 = dword_1975C4;
  *(_WORD *)(dword_1975C4 + 6) = v3;
  *(_WORD *)(v4 + 2) = -1;
  v5 = *(_WORD *)(v4 + 14);
  *(_BYTE *)(v4 + 24) = 2;
  v6 = v5 - v3 / 2;
  v7 = mainPool_192ED4;
  *(_WORD *)v4 = v6;
  *(_BYTE *)(v4 + 26) = 1;
  v8 = 0;
  dword_19C594 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)v7, 200);
  do
  {
    v9 = (int16_t)v8;
    v10 = sub_9A66B((int16_t)v8);
    v11 = dword_19C594;
    v8 = (int *)((char *)v8 + 1);
    *(_DWORD *)(dword_19C594 + 4 * v9) = v10;
    ServiceAudioTick_FE8BE(v11, v9, (int)v8, 0);
  }
  while ( (int16_t)v8 < 50 );
  LOBYTE(v12) = sub_9A07B();
  while ( 1 )
  {
    if ( (_WORD)v0 )
    {
      ClearFields_11C2F0();
      sub_1172D4();
      sub_124C08();
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      FadeOutAndClear_8F26E((int16_t *)v0);
      sub_1172FC();
      dword_1975C4 = 0;
      if ( sub_918D5(2) && word_19C5AA != -1 )
        word_199A06 = -1;
      DrawMainScreen_84E9D();
      sub_11946A(10);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
    }
    v13 = word_182306;
    v14 = GetInput_1171AB(0, v9, (int)v8, (int)v10);
    v15 = v14;
    v10 = (_DWORD *)v14;
    v16 = GetHoverField_114177();
    v17 = dword_19C598;
    *(_WORD *)(dword_19C598 + 275) = (_WORD)v16;
    v30 = v16;
    if ( v15 == *(_WORD *)(v17 + 128) )
    {
      currentScreen_199A08 = 0;
      v0 = 1;
    }
    if ( v13 != word_182306
      && ((_WORD)v10 == *(_WORD *)(dword_19C598 + 56)
       || (_WORD)v10 == *(_WORD *)(dword_19C598 + 58)
       || (_WORD)v10 == *(_WORD *)(dword_19C598 + 60)) )
    {
      sub_9BBED();
      word_1999BC = -1;
    }
    if ( (_WORD)v10 == *(_WORD *)(dword_19C598 + 62)
      || (_WORD)v10 == *(_WORD *)(dword_19C598 + 64)
      || (_WORD)v10 == *(_WORD *)(dword_19C598 + 66)
      || (_WORD)v10 == *(_WORD *)(dword_19C598 + 68)
      || (_WORD)v10 == *(_WORD *)(dword_19C598 + 70) )
    {
      BuildPlanetsList_9A2BA((int16_t *)(dword_1975C4 + 8));
      v18 = (_WORD *)dword_1975C4;
      v31 = -1;
      if ( *(int16_t *)(dword_1975C4 + 8) >= (g_orion150 ? 1 : 8) )   /* 1.50 9D4B5: 1 */
      {
        if ( g_orion150 || *(int16_t *)(dword_1975C4 + 12) + 8 > *(int16_t *)(dword_1975C4 + 8) )   /* 1.50 9D4D3..9D4D5: nop, xor eax */
        {
          v19 = g_orion150 ? 0 : *(_WORD *)(dword_1975C4 + 8) - 8;
          *(_WORD *)(dword_1975C4 + 12) = v19;
          *v18 = 407 - 407 * (1000 * v19 / (int16_t)v18[4]) / 1000;
        }
      }
      else
      {
        *(_WORD *)(dword_1975C4 + 12) = 0;
      }
      if ( byte_19C5EA || sub_9B7EB() )
        sub_99AFA();
    }
    if ( (_WORD)v10 == *(_WORD *)(dword_19C598 + 124) && *(int16_t *)(dword_1975C4 + 8) > 8 )
    {
      ScrollBarDown_A01C6((int16_t *)dword_1975C4);
      v31 = -1;
    }
    if ( (_WORD)v10 == *(_WORD *)(dword_19C598 + 126) && *(int16_t *)(dword_1975C4 + 8) > 8 )
    {
      ScrollBarUp_A015D((int16_t *)dword_1975C4);
      v31 = -1;
    }
    if ( (_WORD)v10 == word_19C5AE )
    {
      byte_19C5E7 = 1;
      v31 = -1;
    }
    v32 = 0;
    for ( i = 0; i < numStars_19999A && !v32; ++i )
    {
      if ( (_WORD)v10 == *(_WORD *)(dword_19C598 + 2 * i + 130) && *(int16_t *)(dword_1975C4 + 8) > 8 )
      {
        v21 = sub_9AA2E(i);
        if ( v21 <= -1 )
        {
          v27 = ((uint8_t*)stars_19306C) + 113 * i;
          v23 = GetHString_7A990(0x14Fu);
          sprintf(v28, v23, v27);
          sub_77433(v28);
        }
        else
        {
          v22 = (_WORD *)dword_1975C4;
          *(_WORD *)(dword_1975C4 + 12) = v21;
          v29 = (int16_t)v22[4];
          *v22 = 407 - v22[6] * (407 / v29 + 1);
        }
        v32 = 1;
      }
      if ( (_WORD)v30 == *(_WORD *)(2 * i + dword_19C598 + 130) )
      {
        v32 = 1;
        word_1999BC = i + 1000;
      }
    }
    v8 = &v31;
    v9 = (int16_t)v10;
    sub_9B04D((int16_t)v30, (int16_t)v10, &v31);
    if ( (_WORD)v10 == *(_WORD *)(dword_19C598 + 72) && byte_19C5E0 )
    {
      if ( IsEvent9Active_233FA() )
      {
        v24 = GetHString_7A990(0x13Fu);
        sub_77433(v24);
      }
      else if ( byte_19C5E0 != 2 )
      {
        byte_19C5E0 = 2;
        byte_19C5E2 = 1;
        word_19C5AC = 0;
        goto LABEL_55;
      }
      byte_19C5E0 = 1;
      word_19C5AC = -1;
    }
LABEL_55:
    if ( (_WORD)v10 == *(_WORD *)(dword_19C598 + 74) && byte_19C5E2 )
    {
      if ( IsEvent9Active_233FA() )
      {
        v25 = GetHString_7A990(0x13Fu);
        sub_77433(v25);
LABEL_59:
        byte_19C5E2 = 1;
        word_19C5AC = -1;
        goto LABEL_62;
      }
      if ( byte_19C5E2 == 2 )
        goto LABEL_59;
      byte_19C5E2 = 2;
      byte_19C5E0 = 1;
      word_19C5AC = 1;
    }
LABEL_62:
    v12 = dword_19C598;
    if ( *(_BYTE *)(dword_19C598 + 274) )
    {
      ClearFields_11C2F0();
      sub_995D1();
      v12 = dword_19C598;
      *(_BYTE *)(dword_19C598 + 274) = 0;
    }
    if ( !(_WORD)v0 )
    {
      if ( byte_19C5E5 )
      {
        SetPageOff_124D41();
        DrawPlanetsScreen_9D0C6();
        CopyOffToBack_124DEC();
        FadeIn_C5C44();
        byte_19C5E5 = 0;
      }
      else
      {
        SetPageOff_124D41();
        v26 = DrawPlanetsScreen_9D0C6();
        v12 = TogglePagesWithAudio_1077D(v26, (int16_t)v10, (int)&v31, (int16_t *)v0);
      }
    }
  }
}
// 77433: using guessed type int sub_77433(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182306: using guessed type int16_t word_182306;
// 182ACE: using guessed type char byte_182ACE;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1975C4: using guessed type int dword_1975C4;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999BC: using guessed type int16_t word_1999BC;
// 199A06: using guessed type int16_t word_199A06;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F29: using guessed type char byte_199F29;
// 19B995: using guessed type char byte_19B995;
// 19C594: using guessed type int dword_19C594;
// 19C598: using guessed type int dword_19C598;
// 19C59C: using guessed type int dword_19C59C;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5AA: using guessed type int16_t word_19C5AA;
// 19C5AC: using guessed type int16_t word_19C5AC;
// 19C5AE: using guessed type int16_t word_19C5AE;
// 19C5B0: using guessed type int16_t word_19C5B0;
// 19C5DF: using guessed type char byte_19C5DF;
// 19C5E0: using guessed type char byte_19C5E0;
// 19C5E1: using guessed type char byte_19C5E1;
// 19C5E2: using guessed type char byte_19C5E2;
// 19C5E3: using guessed type char byte_19C5E3;
// 19C5E4: using guessed type char byte_19C5E4;
// 19C5E5: using guessed type char byte_19C5E5;
// 19C5E7: using guessed type char byte_19C5E7;
// 19C5E9: using guessed type char byte_19C5E9;
// 19C5EA: using guessed type char byte_19C5EA;


//----- (0009D7EA) --------------------------------------------------------
int sub_9D7EA()
{
  int16_t v0; // dx
  int result; // eax

  v0 = AddHiddenField_11438B(0, 0, 639, 479, asc_179BAA, 41);
  result = scoreScreenState_19C7C0;
  *(_WORD *)(scoreScreenState_19C7C0 + 76) = v0;
  return result;
}
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009D816) --------------------------------------------------------
int sub_9D816( int a1)
{
  int16_t v2; // di
  int16_t i; // ax
  int16_t v4; // ax
  int16_t v5; // bx
  int16_t v6; // ax
  _WORD v8[8]; // [esp+0h] [ebp-14h] BYREF
  int v9; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v9 = GetRandomSeed_12484C();
  v2 = 0;
  memset(v8, 0, sizeof(v8));
  for ( i = 0; i < 8; ++i )
  {
    if ( i != a1 && *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + i + 1551) == 1 )
      v8[i] = 2;
    if ( *(_WORD *)(2 * i + (uint8_t*)players_197F98 + 3753 * a1 + 498) )
      v8[i] = 5;
  }
  if ( *(int16_t *)(scoreScreenState_19C7C0 + 140) >= 16 )
    v4 = 16;
  else
    v4 = *(_WORD *)(scoreScreenState_19C7C0 + 140);
  v5 = 0;
  *(_WORD *)(scoreScreenState_19C7C0 + 138) = v4;
  while ( v5 < *(int16_t *)(scoreScreenState_19C7C0 + 138) )
  {
    v6 = RandomWeightedIndex_FE92D((const uint16_t *)v8, 8);
    if ( v6 > -1 && v6 < numPlayers_199998 && v6 != a1 )
    {
      ++v2;
      *(_BYTE *)(v5 + scoreScreenState_19C7C0 + 142) = players_197F98[v6].picture;
    }
    ++v5;
  }
  qsort(scoreScreenState_19C7C0 + 142, 16, 1, sub_9FFEC);   /* vlna 84: komparator z asm */
  *(_WORD *)(scoreScreenState_19C7C0 + 138) = v2;
  return SetRandomSeed_124820(v9);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19C7C0: using guessed type int scoreScreenState_19C7C0;


//----- (0009D94C) --------------------------------------------------------
int sub_9D94C( int a1)
{
  int16_t i; // ax
  int v3; // edx

  for ( i = 0; i < numColonies_199996; ++i )
    ;
  v3 = GetRandomSeed_12484C();
  sub_9FCF0(a1);
  return SetRandomSeed_124820(v3);
}
// 199996: using guessed type int16_t numColonies_199996;


