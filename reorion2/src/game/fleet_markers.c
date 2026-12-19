#include <stdarg.h>
#include "orion_common.h"

/* scroll bar, fleet markers (0xA00F1 - 0xA20EC) */

//----- (000A00F1) --------------------------------------------------------
int16_t GetScrollThumbPos_A00F1(_WORD *a1)
{
  *(_WORD *)((char *)a1 + 27) = *a1;
  if ( a1[4] >= a1[5] )
    return ((int16_t)a1[5] * (int16_t)a1[7] + (int16_t)a1[5] - 1) / (int16_t)a1[4];
  else
    LOWORD(a1) = a1[7];
  return (int16_t)a1;
}


//----- (000A0125) --------------------------------------------------------
char sub_A0125(int16_t *a1)
{
  int v2; // eax
  int v3; // esi
  int v4; // edx

  v2 = a1[3] / 2;
  v3 = *a1;
  v4 = a1[7];
  if ( v3 + v2 <= v4 )
  {
    if ( v3 - v2 < 0 )
    {
      *a1 = v2;
      return 1;   /* wave 184: A0154 mov cl, 1 */
    }
    return 0;
  }
  *a1 = v4 - v2;
  return 1;   /* wave 184: A0147 mov cl, 1 */
}


//----- (000A015D) --------------------------------------------------------
int16_t ScrollBarUp_A015D(int16_t *a1)
{
  int16_t result; // ax
  int v3; // ecx

  result = a1[4];
  if ( result > a1[5] )
  {
    v3 = a1[4];
    a1[6] += *((uint8_t *)a1 + 26);
    if ( a1[6] <= v3 - a1[5] )
    {
      *a1 -= *((uint8_t *)a1 + 26) * (uint16_t)(a1[7] / v3);
    }
    else
    {
      a1[6] = a1[4] - a1[5];
      *a1 = a1[3] / 2;
    }
    result = *a1;
    a1[1] = *a1;
    a1[2] = result;
  }
  return result;
}


//----- (000A01C6) --------------------------------------------------------
int16_t ScrollBarDown_A01C6(int16_t *a1)
{
  int16_t result; // ax
  int v3; // kr00_4
  int16_t v4; // dx

  result = a1[4];
  if ( result > a1[5] )
  {
    a1[6] -= *((uint8_t *)a1 + 26);
    if ( a1[6] > 0 )
    {
      *a1 += a1[7] / a1[4] * *((uint8_t *)a1 + 26);
    }
    else
    {
      v3 = a1[3];
      v4 = a1[7];
      a1[6] = 0;
      *a1 = v4 + v3 / 2;
    }
    result = *a1;
    a1[1] = *a1;
    a1[2] = result;
  }
  return result;
}


//----- (000A0226) --------------------------------------------------------
_BOOL1 UpdateScrollBar_A0226(int16_t *a1, void (*a2)(_DWORD))
{
  int16_t v3; // ax
  int16_t v4; // di
  int16_t v5; // si
  int v6; // eax
  int64_t v7; // rax
  int16_t v8; // ax
  char v9; // al
  int16_t v10; // ax

  v3 = GetMouseButtons_124075();
  *((_BYTE *)a1 + 25) = 0;
  v4 = v3;
  *(int16_t *)((char *)a1 + 27) = *a1;
  v5 = a1[6];
  if ( a1[4] >= a1[5] )
    v6 = (a1[5] * a1[7] + a1[5] - 1) / a1[4];
  else
    LOWORD(v6) = a1[7];
  a1[3] = v6;
  if ( a1[1] == -1 )
    goto LABEL_8;
  if ( a1[1] != *a1 )
  {
    v7 = *a1 - a1[2];
    if ( (int)((HIDWORD(v7) ^ v7) - HIDWORD(v7)) > a1[3] / 2 )
    {
      a1[3] = GetScrollThumbPos_A00F1(a1);
      sub_A0125(a1);
      a1[6] = sub_A0040((int)a1);
LABEL_8:
      v8 = *a1;
      a1[1] = *a1;
      a1[2] = v8;
    }
  }
  v9 = sub_A0125(a1);   /* wave 184: A02C8 result */
  if ( v9 )
  {
    a1[6] = sub_A0040((int)a1);
    v10 = *a1;
    a1[1] = *a1;
    a1[2] = v10;
  }
  a2(a2);
  if ( v4 == 1 )
    ++*((_BYTE *)a1 + 25);
  return v5 != a1[6];
}


//----- (000A0305) --------------------------------------------------------
int BuildFleetMarkers_A0305()
{
  _DWORD *v0; // ecx
  int16_t v1; // bx
  int16_t v2; // di
  int v3; // edx
  int16_t v4; // di
  int16_t v5; // ax
  int v6; // edx
  char *v7; // edx
  int16_t v8; // ax
  uint8_t *v9; // edx
  int v10; // edx
  char *v11; // esi
  int16_t v12; // dx
  int v13; // edx
  int v14; // esi
  char *v15; // edx
  int16_t v16; // dx
  int v17; // edx
  int v18; // edx
  int16_t v19; // si
  int v20; // esi
  char *v21; // edx
  int result; // eax
  char v23; // [esp+0h] [ebp-3Ch]
  _DWORD *v24; // [esp+8h] [ebp-34h]
  int16_t v25; // [esp+Ch] [ebp-30h]
  int16_t v26; // [esp+18h] [ebp-24h]
  int v27; // [esp+1Ch] [ebp-20h]
  int16_t v28; // [esp+20h] [ebp-1Ch]
  int16_t v29; // [esp+24h] [ebp-18h]
  int16_t v30; // [esp+28h] [ebp-14h]
  int16_t v31; // [esp+30h] [ebp-Ch]
  int16_t i; // [esp+34h] [ebp-8h]
  char v33; // [esp+38h] [ebp-4h]

  RebuildShipList_5D41E();
  SaveBlockUsage_11127C((uint8_t*)dword_192EE8);
  v24 = (_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 360);
  v0 = (_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 288);
  RestoreBlockUsage_1112B4((uint8_t*)dword_192EE8);
  memset(v0, 2, 288);
  v33 = 0;
  memset(&fleetMarkers_1906C0, -1, 6864);
  v27 = 0;
  memset(v24, -1, 360);
  word_1999F8 = 0;
  while ( 1 )
  {
    result = v27;
    if ( (int16_t)v27 >= numFleetHeads_199A02 )
      break;
    v1 = fleetHeads_192248[(int16_t)v27];
    v31 = sub_78BB2(v1);
    v2 = sub_78BCF(v1);
    v26 = GetShipListOwner_77FE9(v1);
    v3 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
    v4 = FindStarAt_7A3E3(v31, v2);
    v5 = sub_78B93(v1);
    v29 = v5;
    v28 = word_1999F8 + 1;
    if ( *(_BYTE *)(v3 + ((uint8_t*)ships_197F9C) + 100) == 1 )
    {
      v6 = 6 * word_1999F8;
      word_1906C6[v6] = 5;
      v33 = 1;
LABEL_4:
      word_1906C4[v6] = v5;
      word_1906C2[v6] = v1;
      word_1999F8 = v28;
      goto LABEL_43;
    }
    if ( v5 > -1 && v5 < 500 )
    {
      v7 = (char *)v24 + 5 * v5;
      if ( *v7 == -1 )
      {
        *(_WORD *)(v7 + 1) = v1;
        *v7 = v26;
        v8 = word_1999F8;
        *(_WORD *)(v7 + 3) = word_1999F8;
        v6 = 6 * v8;
        v5 = v29;
        word_1906C6[v6] = 0;
        goto LABEL_4;
      }
      if ( *v7 != currentPlayer_19999C && v26 == currentPlayer_19999C )
      {
        v30 = *(_WORD *)(v7 + 3);
        v9 = (uint8_t *)v0 + v5;
        word_1906C6[6 * v30] = *v9;
        v10 = *v9 + 1;
        if ( v10 >= 3 )
          v23 = 3;
        else
          v23 = v10;
        v11 = (char *)v24 + 5 * v5;
        *((_BYTE *)v0 + v5) = v23;
        *v11 = currentPlayer_19999C;
        v12 = word_1999F8;
        *(_WORD *)(v11 + 3) = word_1999F8;
        v13 = 6 * v12;
        *(_WORD *)(v11 + 1) = v1;
        word_1906C6[v13] = 0;
        goto LABEL_42;
      }
      v14 = v5;
      v15 = (char *)v24 + 5 * v5;
      if ( *v15 == -1
        || (v16 = *v15, v16 == v26)
        || v26 != stars_19306C[v5].owner
        || v16 != currentPlayer_19999C
        || v26 == v16 )
      {
        v17 = 6 * word_1999F8;
        word_1906C2[v17] = v1;
        v14 = v5;
      }
      else
      {
        v17 = 6 * word_1999F8;
        word_1906C2[v17] = v1;
      }
      word_1906C4[v17] = v5;
LABEL_22:
      word_1906C6[v17] = *((uint8_t *)v0 + v14);
      v18 = *((uint8_t *)v0 + v14) + 1;
      if ( v18 >= 3 )
        LOBYTE(v18) = 3;
      ++word_1999F8;
      *((_BYTE *)v0 + v5) = v18;
      goto LABEL_43;
    }
    if ( v4 != v5 - 1000 )
    {
      if ( v5 >= 1000 && v4 > -1 )
      {
        v13 = 6 * word_1999F8;
        word_1906C6[v13] = 1;
LABEL_42:
        word_1906C2[v13] = v1;
        ++word_1999F8;
        word_1906C4[v13] = v5;
        goto LABEL_43;
      }
      if ( v5 != v4 )
      {
        v13 = 6 * word_1999F8;
        word_1906C6[v13] = 5;
        v33 = 1;
        goto LABEL_42;
      }
      v17 = 6 * word_1999F8;
      word_1906C2[v17] = v1;
      v14 = v4;
      word_1906C4[v17] = v4;
      goto LABEL_22;
    }
    v19 = 0;
    v25 = -1;
    for ( i = 0; i < word_1999F8 && !v19; ++i )
    {
      if ( word_1906C6[6 * i] == 1 && v1 == word_1906C2[6 * i] && v5 == word_1906C4[6 * i] )
      {
        v19 = 1;
        v25 = i;
      }
    }
    v20 = 6 * v25;
    v21 = (char *)v24 + 5 * v5;
    *v21 = v26;
    *(_WORD *)(v21 + 1) = word_1906C2[v20];
    word_1906C6[v20] = 0;
LABEL_43:
    ++v27;
  }
  if ( word_1999F8 > 0 )
  {
    if ( v33 )
      return qsort(&fleetMarkers_1906C0, word_1999F8, 12, sub_A162D);
  }
  return result;
}
// A162D: using guessed type int sub_A162D();
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 133EF4: using guessed type int qsort(_DWORD, _DWORD, _DWORD, _DWORD);
// 1906C0: using guessed type int16_t fleetMarkers_1906C0;
// 1906C2: using guessed type int16_t word_1906C2[];
// 1906C4: using guessed type int16_t word_1906C4[];
// 1906C6: using guessed type int16_t word_1906C6[];
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 19306C: using guessed type int stars_19306C;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999F8: using guessed type int16_t word_1999F8;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (000A070F) --------------------------------------------------------
void sub_A070F( int a1)
{
  int16_t v1; // ax
  int v2; // eax
  int16_t v3; // si
  int16_t v4; // ax
  int v5; // edx
  int v6; // ebx
  int v7; // [esp+0h] [ebp-10h] BYREF
  int v8; // [esp+4h] [ebp-Ch] BYREF
  int v9; // [esp+8h] [ebp-8h]
  char v10; // [esp+Ch] [ebp-4h]

  v10 = a1;
  v9 = -1;
  if ( sub_918D5(2) )
  {
    v1 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
    v2 = sub_78800(v1);   /* vlna 147: asm `mov [ebp+var_8], eax` */
    v9 = v2;
  }
  v3 = word_1999F8;
  while ( --v3 > -1 )
  {
    GetFleetMarkerPos_A0A5C(v3, &v8, (int16_t *)&v7);
    v4 = sub_78879(v3);
    v5 = 6 * v3;
    v6 = LoadFleetIcon_A0D78(v4, 0);
    word_1906C8[v5] = v8;
    word_1906CA[v5] = v7;
    if ( v3 != (_WORD)v9 && v3 != word_19C180 || v10 )
    {
      sub_12B726(v6);
      FlicDraw_12A478(v8, v7, v6);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA0708 je epilog funkce */
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1999B8: using guessed type int16_t word_1999B8;
// 1999F8: using guessed type int16_t word_1999F8;
// 19C180: using guessed type int16_t word_19C180;


//----- (000A07C8) --------------------------------------------------------
int UpdateFleetMarkerPositions_A07C8()
{
  int16_t i; // si
  int v1; // edx
  int result; // eax
  int v3; // [esp+0h] [ebp-8h] BYREF
  int v4; // [esp+4h] [ebp-4h] BYREF

  for ( i = word_1999F8 - 1; i > -1; --i )
  {
    GetFleetMarkerPos_A0A5C(i, &v4, (int16_t *)&v3);
    v1 = 6 * i;
    word_1906C8[v1] = v4;
    result = v3;
    word_1906CA[v1] = v3;
  }
  return result;
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1999F8: using guessed type int16_t word_1999F8;


//----- (000A080D) --------------------------------------------------------
void sub_A080D()
{
  int16_t v0; // si
  int v1; // edx
  int16_t v2; // di
  int16_t v3; // ax
  _BOOL1 v4; // ch
  _BOOL1 v5; // al
  _BOOL1 v6; // al
  _BOOL1 v7; // cl
  int16_t v8; // ax
  _BOOL1 v9; // al
  int v10; // edx
  int v11; // eax
  int16_t v12; // ax
  int v13; // eax
  int16_t v14; // bx
  int16_t v15; // ax
  int16_t v16; // [esp+0h] [ebp-18h] BYREF
  int16_t v17; // [esp+4h] [ebp-14h] BYREF
  int16_t v18; // [esp+8h] [ebp-10h] BYREF
  int v19; // [esp+Ch] [ebp-Ch]
  int16_t v20; // [esp+10h] [ebp-8h] BYREF
  _BOOL1 v21; // [esp+14h] [ebp-4h]

  v0 = word_1999F8;
  while ( --v0 > -1 )
  {
    v1 = 12 * v0;
    v2 = sub_78889(v0);
    LOWORD(v1) = *(int16_t *)((char *)word_1906C2 + v1);
    v3 = GetShipOwner_77FF5(v2);
    v19 = v1;
    v4 = v3 != currentPlayer_19999C;
    v5 = GetShipOwner_77FF5(v2) == currentPlayer_19999C
      && (uint16_t)DecodeShipLocation_78E07(ships_197F9C[v2].star) != numStars_19999A;
    v21 = v5;
    v6 = v4 && ships_197F9C[v2].status && Hook150_1E4544(word_1906C2[6 * v0]);   /* 1.50 A08AA */
    v7 = v6;
    v9 = 0;
    if ( sub_918D5(2) )
    {
      v8 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
      if ( v8 == (_WORD)v19 )
        v9 = 1;
    }
    if ( v21 || v7 || v9 )
    {
      v10 = 129 * v2;
      v11 = v10 + ((uint8_t*)ships_197F9C);
      if ( *(int16_t *)(v10 + ((uint8_t*)ships_197F9C) + 101) >= 500
        && *(int16_t *)(v11 + 101) < 1500
        && (uint16_t)DecodeShipLocation_78E07(*(int16_t *)(v11 + 101)) != numStars_19999A )
      {
        v12 = DecodeShipLocation_78E07(*(int16_t *)(v10 + ((uint8_t*)ships_197F9C) + 101));
        GetStarMapPosition_85B93(v12, &v17, &v20);
        GetFleetMarkerPos_A0A5C(v0, &v16, &v18);
        if ( v7 || v4 )
          sub_A1299(v17, v20, v16, v18, (int)&unk_18213D);
        else
          sub_A1299(v17, v20, v16, v18, (int)&unk_182135);
        v13 = 129 * v2 + ((uint8_t*)ships_197F9C);
        if ( *(int16_t *)(v13 + 101) >= 500 && *(int16_t *)(v13 + 101) < 1000 )
        {
          v14 = v16;
          v15 = GetMapZoomIndex_79917();
          sub_A13B0(word_1906C2[6 * v0], v15, v14, v18);   /* A09A4 ecx = var_10 */
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA0708 je epilog funkce */
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 197F9C: using guessed type int ships_197F9C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (000A09D8) --------------------------------------------------------
void AddFleetMarkerFields_A09D8()
{
  int16_t i; // di
  int v1; // esi
  int16_t v2; // ax
  _WORD *v3; // eax
  int v4; // [esp+0h] [ebp-8h] BYREF
  int v5; // [esp+4h] [ebp-4h] BYREF

  for ( i = 0; i < word_1999F8; ++i )
  {
    GetFleetMarkerPos_A0A5C(i, &v4, (int16_t *)&v5);
    v1 = 6 * i;
    v2 = sub_78879(i);
    v3 = (_WORD *)LoadFleetIcon_A0D78(v2, 0);
    fleetMarkers_1906C0[v1] = AddHiddenFieldClipped_114A00(v4, v5, *v3 + v4, v3[1] + v5, &unk_179BE0, 0);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA0708 je epilog funkce */
}
// 1906C0: using guessed type int16_t fleetMarkers_1906C0[];
// 1999F8: using guessed type int16_t word_1999F8;


//----- (000A0A5C) --------------------------------------------------------
int16_t GetFleetMarkerPos_A0A5C( int a1, _WORD *a2, int16_t *a3)
{
  _WORD *v3; // esi
  int v4; // ecx
  int16_t v5; // ax
  int16_t result; // ax
  int v7; // eax
  _WORD v9[4]; // [esp+4h] [ebp-2Ch] BYREF
  _WORD v10[4]; // [esp+Ch] [ebp-24h] BYREF
  unsigned int v11; // [esp+14h] [ebp-1Ch]
  int v12; // [esp+18h] [ebp-18h]
  int v13; // [esp+1Ch] [ebp-14h] BYREF
  _WORD *v14; // [esp+20h] [ebp-10h]
  int v15; // [esp+24h] [ebp-Ch] BYREF
  int v16; // [esp+28h] [ebp-8h] BYREF
  int v17; // [esp+2Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a2;
  v4 = a1;
  sub_788AE(a1);   /* wave 182: 0xA0A6B */
  v11 = 12 * v4;
  v12 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * word_1906C2[6 * v4]);
  LOWORD(a2) = *(char *)(v12 + ((uint8_t*)ships_197F9C) + 99);
  v14 = a2;
  v5 = FindStarAt_7A3E3(*(_WORD *)(v12 + ((uint8_t*)ships_197F9C) + 103), *(_WORD *)(v12 + ((uint8_t*)ships_197F9C) + 105));
  if ( *(_BYTE *)(v12 + ((uint8_t*)ships_197F9C) + 100) == 1 )
    return sub_A0CD5(v4, v3, a3);
  sub_A0BB0(v5, *(char *)(v12 + ((uint8_t*)ships_197F9C) + 99), &v16, &v13, &v17, &v15, v10, v9);
  result = word_1906C6[v11 / 2];
  switch ( result )
  {
    case 0:
      *v3 = v16;
      result = v13;
      goto LABEL_5;
    case 1:
      *v3 = v17;
      result = v15;
      *a3 = v15;
      if ( (int16_t)v14 > 9 && (mapScale_199992 == 10 || mapScale_199992 == 15) )
        *v3 -= 2;
      return result;
    case 2:
    case 3:
    case 4:
      v7 = word_1906C6[6 * a1] - 2;
      if ( v7 >= 2 )
        LOWORD(v7) = 2;
      *v3 = v10[(int16_t)v7];
      result = v9[(int16_t)v7];
      goto LABEL_5;
    case 5:
      *v3 = ScaleToMapScale_7926C(*(_WORD *)(v12 + ((uint8_t*)ships_197F9C) + 103));
      result = ScaleToMapScale_7926C(*(_WORD *)(v12 + ((uint8_t*)ships_197F9C) + 105));
LABEL_5:
      *a3 = result;
      break;
    default:
      return result;
  }
  return result;
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 1906C6: using guessed type int16_t word_1906C6[];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 199992: using guessed type int16_t mapScale_199992;


//----- (000A0BB0) --------------------------------------------------------
_WORD *sub_A0BB0(int a1, int a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, _WORD *a8)
{
  int v8; // ebx
  int v9 = 0; // edx
  _WORD *result; // eax
  int v11; // [esp+0h] [ebp-2Ch]
  int16_t v12; // [esp+4h] [ebp-28h]
  int16_t v13; // [esp+4h] [ebp-28h]
  int v15; // [esp+14h] [ebp-18h] BYREF
  int v16; // [esp+18h] [ebp-14h]
  int v17; // [esp+1Ch] [ebp-10h] BYREF
  int v18; // [esp+20h] [ebp-Ch]
  int v19; // [esp+24h] [ebp-8h]
  char v20; // [esp+28h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v19 = a1;
  v11 = *(int16_t *)LoadFleetIcon_A0D78(a2, 0);
  v18 = GetMapZoomIndex_79917();
  v20 = 1 - v18;
  v12 = v19;
  GetStarMapPosition_85B93(v19, &v17, &v15);
  v8 = sub_85B71(v12);
  v17 = (int16_t)v17 - v8 / 2;
  v15 = (int16_t)v15 - v8 / 2;
  v16 = 1 - v18 + 10;
  v13 = v20;
  HIWORD(v9) = (unsigned int)((int16_t)v17 + v8 - v11 / 2 + v20) >> 16;
  *a3 = v17 + v8 - v11 / 2 + v20;
  LOWORD(v9) = v20;
  v18 = v9;
  *a4 = v20 + (_WORD)v15 - 1;
  *a5 = v17 - v11 / 2 - v13 + 2;
  *a6 = v18 + v15 - 2;
  *a7 = *a5 - 1;
  *a8 = v16 + *a6;
  a7[1] = *a5 - 1;
  a8[1] = 2 * v16 + *a6;
  a7[2] = *a5 - 1;
  result = a8;
  a8[2] = 3 * v16 + *a6;
  return result;
}
// A0BB0: could not find valid save-restore pair for ebx


//----- (000A0CD5) --------------------------------------------------------
int sub_A0CD5( int a1, _WORD *a2, _WORD *a3)
{
  int16_t v4; // ax
  int v5; // ecx
  int16_t v6; // dx
  int v7; // ecx
  int result; // eax
  int v9; // [esp+0h] [ebp-8h]
  int16_t v10; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v10 = sub_78889(a1);
  v4 = GetMapZoomIndex_79917();
  v5 = v4;
  sub_A1BC9(v4, &byte_192E80[v4], &byte_192ECC[v4]);
  v6 = (uint8_t)byte_192E80[v5] / 2;
  v9 = 129 * v10;
  *a2 = ScaleToMapScale_7926C(*(_WORD *)(v9 + ((uint8_t*)ships_197F9C) + 103) - mapOriginX_19998C) + 21 - v6;
  v7 = (uint8_t)byte_192ECC[v5] / 2;
  result = (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v9 + ((uint8_t*)ships_197F9C) + 105) - mapOriginY_199990) + 21 - v7;
  *a3 = result;
  return result;
}
// 197F9C: using guessed type int ships_197F9C;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;


//----- (000A0D78) --------------------------------------------------------
int LoadFleetIcon_A0D78( int a1, int a2)
{
  int16_t v3; // dx
  int16_t v4; // cx
  int16_t v5; // di
  int result; // eax
  int16_t v7; // cx
  int v8; // esi
  int v9; // eax
  int v10; // ecx
  int v11; // edx
  int16_t v12; // ax
  int v13; // esi
  int v14; // ecx

  v3 = 1;
  v4 = GetMapZoomIndex_79917();
  v5 = v4;
  result = 0;
  if ( v4 == 3 )
  {
    v3 = 0;
  }
  else if ( v4 != 2 )
  {
    if ( v4 == 1 )
    {
      v3 = 2;
    }
    else if ( !v4 )
    {
      v3 = 3;
    }
  }
  if ( a1 < 8 )
  {
    v7 = players_197F98[a1].color;
    GetMapZoomIndex_79917();
    v8 = v7;
    v9 = 4 * v7;
    v10 = v3;
    v11 = LbxCacheLoad_127C27((int)aBuffer0Lbx_3, v3 + v9 + 205, lbxCachePool_193174);
    if ( a2 )
      dword_1905F8[4 * v8 + v10] = v11;
    else
      dword_18FEF8[4 * v8 + v10] = v11;
    return v11;
  }
  if ( a1 != 8 )
  {
    if ( a1 > 14 )
      return result;
    v12 = a1 - 9;
    if ( a2 )
    {
      v13 = 4 * v12;
      v11 = LbxCacheLoad_127C27((int)aBuffer0Lbx_3, v4 + 4 * v12 + 241, lbxCachePool_193174);
      dword_190518[v4 + v13] = v11;
    }
    else
    {
      v14 = 4 * v12;
      v11 = LbxCacheLoad_127C27((int)aBuffer0Lbx_3, v5 + 4 * v12 + 241, lbxCachePool_193174);
      dword_190598[v5 + v14] = v11;
    }
    return v11;
  }
  result = LbxCacheLoad_127C27((int)aBuffer0Lbx_3, v3 + 237, lbxCachePool_193174);
  if ( a2 )
    dword_1906B0[v3] = result;
  else
    dword_190678[v3] = result;
  return result;
}
// A0EA7: conditional instruction was optimized away because bx.2>=9
// 18FEF8: using guessed type int dword_18FEF8[32];
// 190518: using guessed type int dword_190518[32];
// 190598: using guessed type int dword_190598[24];
// 1905F8: using guessed type int dword_1905F8[32];
// 190678: using guessed type int dword_190678[4];
// 1906B0: using guessed type int dword_1906B0[];
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000A0F2A) --------------------------------------------------------
int16_t sub_A0F2A(int16_t *a1, int a2, int16_t *a3)
{
  int16_t v3; // si
  int16_t i; // cx
  int v5; // edx
  int16_t v8; // [esp+4h] [ebp-4h]

  v3 = (int16_t)a1;
  *a3 = 0;
  for ( i = 0; i < numFleetHeads_199A02; ++i )
  {
    v8 = fleetHeads_192248[i];
    a1 = (int16_t *)(((uint8_t*)ships_197F9C) + 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * v8));
    v5 = ((uint8_t*)stars_19306C) + 113 * v3;
    if ( *(int16_t *)((char *)a1 + 103) == *(_WORD *)(v5 + 15) )
    {
      LOWORD(a1) = *(int16_t *)((char *)a1 + 105);
      if ( (_WORD)a1 == *(_WORD *)(v5 + 17) )
      {
        a1 = (int16_t *)(a2 + 2 * *a3);
        *a1 = v8;
        ++*a3;
      }
    }
  }
  return (int16_t)a1;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19306C: using guessed type int stars_19306C;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (000A0FA8) --------------------------------------------------------
int sub_A0FA8(int16_t *a1, int a2, int a3)
{
  int64_t v4; // rax
  int64_t v5; // rax
  int v6; // eax
  int16_t v7; // dx
  int16_t v8; // di
  int16_t i; // bx
  int64_t v10; // rax
  int v11; // eax
  int v12; // esi
  int v13; // eax
  int v14; // esi
  int16_t v15; // dx
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  /* vlna 151: [ebp-78h] je 100bajtovy BUFFER - asm ma `enter 78h, 0` a hned
     `MemSet_127678(&var_78, 64h, 0)`, a cte ho jako pole slov
     (`movsx eax, word ptr [esi+ebp-78h]`). IDA z nej pojmenovala jen prvni
     dva sloty (var_78 = 8 B, var_70 = 4 B) a zbylych 88 B nechala bez jmena,
     takze port memsetem 100 B prepsal cely zbytek ramce vcetne ULOZENEHO RBP
     volajiciho; sub_831B1 pak cetla svou lokalku pres nulovy rbp a padala.
     Projevilo se to az pri DVOJKLIKU na flotilu - prvni klik jde s a2 = 0
     a tuhle vetev preskoci. */
  int16_t v17[50]; // [esp+0h] [ebp-78h] BYREF - 100 B
  int v19; // [esp+64h] [ebp-14h]
  int v20; // [esp+68h] [ebp-10h]
  int v21; // [esp+6Ch] [ebp-Ch]
  int v22; // [esp+70h] [ebp-8h]
  int v23; // [esp+74h] [ebp-4h]

  v19 = a2;
  v21 = a3;
  v4 = word_1999F2 - word_1906C8[6 * *a1];
  if ( (int)((HIDWORD(v4) ^ v4) - HIDWORD(v4)) <= (int16_t)v19
    && (v5 = word_1999F4 - word_1906CA[6 * *a1], (int)((HIDWORD(v5) ^ v5) - HIDWORD(v5)) <= (int16_t)a3) )
  {
    v22 = 0;
    v20 = 0;
    MemSet_127678((char *)v17, 0x64u, 0);
    v8 = 0;
    sub_788AE(*a1);   /* wave 182: 0xA104A movsx eax, word ptr [ecx] */
    for ( i = 0; i < word_1999F8 && !(_WORD)v20; ++i )
    {
      v10 = word_1906C8[6 * i] - word_1906C8[6 * *a1];
      if ( (int)((HIDWORD(v10) ^ v10) - HIDWORD(v10)) < (int16_t)v19
        && (int)abs32(word_1906CA[6 * i] - word_1906CA[6 * *a1]) < (int16_t)v21 )
      {
        v11 = v8++;
        *((_WORD *)v17 + v11) = i;
        if ( v8 >= 50 )
          v20 = 1;
      }
    }
    if ( v8 > 0 )
    {
      v23 = 0;
      while ( (int16_t)v23 < v8 - 1 )
      {
        v12 = 2 * (int16_t)v23;
        v13 = *(int16_t *)((char *)v17 + v12 + 2);
        v14 = *(int16_t *)((char *)v17 + v12);
        /* vlna 152: asm prohodi 12bajtovy zaznam flotily v fleetMarkers_1906C0:
             movsx edx, word ptr [esi+ebp-76h] / imul edx, 0Ch
             movsx eax, word ptr [esi+ebp-78h] / imul eax, 0Ch
             mov ebx, 0Ch / add edx/eax, offset word_1886C0 / call MemSwap_1277DE
           Port sem posilal prvnich osm bajtu razeneho bufferu, takze se
           zaznam flotily neprohodil vubec. Cteni v13/v14 je presunute pred
           volani (v asm je az za nim) - prohazuje se fleetMarkers_1906C0 a
           fleetHeads_192248, nikoli buffer v17, ze ktereho se ctou. */
        MemSwap_1277DE((char *)fleetMarkers_1906C0 + 12 * v14, (char *)fleetMarkers_1906C0 + 12 * v13, 12);
        v15 = fleetHeads_192248[v13];
        fleetHeads_192248[v13] = fleetHeads_192248[v14];
        ++v23;
        fleetHeads_192248[v14] = v15;
      }
      v22 = 1;
      *a1 = v17[0];
    }
  }
  else
  {
    v6 = 12 * *a1;
    v22 = 0;
    v7 = *(int16_t *)((char *)word_1906C8 + v6);
    LOWORD(v6) = *(int16_t *)((char *)word_1906CA + v6);
    word_1999F2 = v7;
    word_1999F4 = v6;
  }
  return v22;
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1999F2: using guessed type int16_t word_1999F2;
// 1999F4: using guessed type int16_t word_1999F4;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (000A1157) --------------------------------------------------------
void sub_A1157(int a1, int a2)
{
  int v4; // edx
  int v5; // ebx
  int16_t v6; // [esp+0h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  memset(a1, -1, 1000);
  v4 = 0;
  GetShipListOwner_77FE9(a2);
  v6 = 0;
  while ( !v6 )
  {
    v5 = (int16_t)v4++;
    *(_WORD *)(a1 + 2 * v5) = *(int16_t *)((char *)&shipList_1975D4 + 5 * a2);
    if ( (int16_t)v4 < 500 )
    {
      a2 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * a2);
      if ( a2 != -1 )
        continue;
    }
    v6 = 1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA0F24 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;


//----- (000A11C0) --------------------------------------------------------
int sub_A11C0( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v7; // dx
  char v9; // dl
  int v10; // edi
  char v11; // dl
  int v12; // edi
  _BYTE v13[8]; // [esp+0h] [ebp-20h] BYREF
  int v14; // [esp+8h] [ebp-18h]
  int v15; // [esp+Ch] [ebp-14h]
  int v16; // [esp+10h] [ebp-10h]
  int v17; // [esp+14h] [ebp-Ch]
  int v18; // [esp+18h] [ebp-8h]
  int v19; // [esp+1Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  v7 = 7 - a6;
  if ( 7 - (int16_t)a6 <= 0 )
    v7 = 0;
  v18 = a6;
  if ( a3 <= a1 )
  {
    if ( a4 > a2 )
      return DrawPatternLine_135870(a1, a2, a3, a4, a5, v7);
    v17 = 7;
    v16 = 0;
    do
    {
      v14 = (int16_t)v17;
      v11 = *(_BYTE *)(a5 + (int16_t)v16);
      v12 = (int16_t)v17--;
      ++v16;
      v13[v12] = v11;
    }
    while ( (int16_t)v16 < 8 );
  }
  else
  {
    if ( a4 >= a2 )
      return DrawPatternLine_135870(a1, a2, a3, a4, a5, v7);
    v19 = 7;
    v15 = 0;
    do
    {
      v14 = (int16_t)v19;
      v9 = *(_BYTE *)(a5 + (int16_t)v15);
      v10 = (int16_t)v19--;
      ++v15;
      v13[v10] = v9;
    }
    while ( (int16_t)v15 < 8 );
  }
  return DrawPatternLine_135870(a1, a2, a3, a4, (int)v13, (int16_t)v18);
}


//----- (000A1299) --------------------------------------------------------
int sub_A1299( int a1, int a2, int a3, int a4, int a5)
{
  int v6; // eax
  int v7; // ecx
  int v8; // edi
  int v9; // esi

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_8 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v6 = 3 - (int16_t)GetMapZoomIndex_79917();
  if ( v6 <= 0 )
    LOWORD(v6) = 0;
  if ( !currentScreen_199A08 || currentScreen_199A08 == 39 || currentScreen_199A08 == 12 )
  {
    v7 = (int16_t)v6;
    sub_A1BC9(v6, &byte_192E80[(int16_t)v6], &byte_192ECC[(int16_t)v6]);
    v8 = a3 + (uint8_t)byte_192E80[v7] / 2;
    v9 = a4 + (uint8_t)byte_192ECC[v7] / 2;
  }
  else
  {
    LOWORD(v8) = a3 + 4;
    LOWORD(v9) = a4 + 4;
  }
  return sub_A11C0(v8, v9, a1, a2, a5, mapAnimFrame_19995E);
}
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000A1341) --------------------------------------------------------
char sub_A1341( int a1)
{
  int v1; // ebx
  char v2; // cl
  int v3; // eax
  int16_t v4; // bx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = *(int16_t *)((char *)&shipList_1975D4 + 5 * a1);
  v2 = 0;
  if ( GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * a1)) != currentPlayer_19999C )
  {
    v3 = ((uint8_t*)ships_197F9C) + 129 * v1;
    if ( *(_BYTE *)(v3 + 100) )
    {
      v4 = DecodeShipLocation_78E07(*(int16_t *)(v3 + 101));
      if ( HasColonyAtStar_79D1C(currentPlayer_19999C, v4) || sub_79D86(currentPlayer_19999C, v4) )
        return 1;
    }
  }
  return v2;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000A13B0) --------------------------------------------------------
int sub_A13B0( int a1, int a2, int a3, int a4)
{
  int16_t v3; // di
  int16_t v5; // bx
  uint16_t *v6; // eax
  uint16_t v7; // dx
  char *v8; // eax
  int16_t v9; // si
  int64_t v10; // rax
  int v12; // [esp-4h] [ebp-68h]
  _BYTE v13[80]; // [esp+0h] [ebp-64h] BYREF
  _BYTE v14[8]; // [esp+50h] [ebp-14h] BYREF
  int v15; // [esp+58h] [ebp-Ch]
  uint16_t *v16; // [esp+5Ch] [ebp-8h]
  int v17; // [esp+60h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a2;
  LOWORD(a2) = *(int16_t *)((char *)&shipList_1975D4 + 5 * a1);
  v5 = GetShipListOwner_77FE9(a1);
  v17 = a2;
  v6 = (uint16_t *)LoadFleetIcon_A0D78(v5, 0);
  v7 = *v6;
  LOWORD(v6) = v6[1];
  v15 = v7;
  v16 = v6;
  SetMapLabelFont_7A00A(v5, 0, v5);
  GetFontCurrentColors_8F625((int)v14);
  SetFontStyle_120BB5(v3 <= 1, (int)v14);
  v12 = ships_197F9C[(int16_t)v17].eta;
  v8 = GetHString_7A990(0x133u);
  v9 = v15 + a3;
  v10 = sprintf(v13, v8, v12);
  return PrintRight_1210B7(v9, (int16_t)(a4 + (int)(intptr_t)v16), (int)v13);   /* A143E movsx edx, cx */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (000A1455) --------------------------------------------------------
void sub_A1455()
{
  int16_t v0; // ax
  int v1; // edx
  int16_t v2; // ax
  char v3; // dl
  int16_t v4; // ax
  int16_t v5; // di
  int16_t v6; // ax
  int16_t m; // cx
  int16_t n; // si
  int v9; // eax
  int16_t i; // cx
  char v11; // al
  int16_t j; // si
  int16_t k; // cx
  int v14; // edx
  int v15; // eax
  int16_t v16; // [esp+Ch] [ebp-8h]
  int16_t v17; // [esp+10h] [ebp-4h]

  v0 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  v1 = v0;
  sub_78800(v0);
  v2 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
  v3 = 0;
  v4 = GetShipOwner_77FF5(v2);
  v5 = v4;
  if ( v4 < 8 )
    v5 = players_197F98[v4].color;
  v6 = GetMapZoomIndex_79917();
  v17 = v6;
  switch ( v6 )
  {
    case 3:
      v16 = 0;
      break;
    case 2:
      v16 = 1;
      break;
    case 1:
      v16 = 2;
      break;
    case 0:
      v16 = 3;
      break;
  }
  if ( v5 >= 8 )
  {
    if ( v5 == 8 )
    {
      for ( i = 0; i < 4; ++i )
      {
        if ( i == v17 )
        {
          dword_193414 = LbxCacheLoad_127C27((int)aBuffer0Lbx_3, i + 237, lbxCachePool_193174);
          dword_1906B0[i] = dword_193414;
        }
      }
    }
    else
    {
      v11 = 0;
      for ( j = 0; j < 6 && !v11; ++j )
      {
        for ( k = 0; k < 4 && !v11; ++k )
        {
          v14 = v5 - 9;
          if ( v14 == j && k == v17 )
          {
            v15 = LbxCacheLoad_127C27((int)aBuffer0Lbx_3, 4 * v14 + 241 + k, lbxCachePool_193174);
            dword_190518[4 * j + k] = v15;
            dword_193414 = v15;
            v11 = 1;
          }
        }
      }
    }
  }
  else
  {
    for ( m = 0; m < 8 && !v3; ++m )
    {
      for ( n = 0; n < 4 && !v3; ++n )
      {
        if ( m == v5 && n == v16 )
        {
          v9 = LbxCacheLoad_127C27((int)aBuffer0Lbx_3, n + 4 * v5 + 205, lbxCachePool_193174);
          dword_1905F8[4 * v5 + n] = v9;
          v3 = 1;
          dword_193414 = v9;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA0708 je epilog funkce */
}
// A14FD: v16 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 190518: using guessed type int dword_190518[32];
// 1905F8: using guessed type int dword_1905F8[32];
// 1906B0: using guessed type int dword_1906B0[];
// 193174: using guessed type int lbxCachePool_193174;
// 193414: using guessed type int dword_193414;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (000A163A) --------------------------------------------------------
void DestroyShip_A163A( int a1, int a2)
{
  char v3; // cl
  int16_t i; // dx
  int v5; // eax
  int v6; // eax
  int v7; // esi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  GetShipOwner_77FF5(a1);
  v3 = 0;
  for ( i = 0; i < 67 && !v3; ++i )
  {
    v5 = 59 * i + leaders_1930DC;
    if ( !*(_BYTE *)(v5 + 35) && a1 == *(_WORD *)(v5 + 53) && *(char *)(v5 + 55) > 0 )
    {
      v3 = 1;
      UnassignLeader_944A3(i, a2);
    }
  }
  v6 = 129 * a1;
  v7 = ((uint8_t*)ships_197F9C);
  *(_WORD *)(((uint8_t*)ships_197F9C) + v6 + 101) = -1;
  *(_BYTE *)(v7 + v6 + 100) = 5;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA0807 je epilog funkce */
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (000A16BF) --------------------------------------------------------
int sub_A16BF( int a1, int a2, unsigned int a3)
{
  int16_t v5; // dx
  int16_t v6; // si
  int v7; // eax
  int v8; // ecx
  int result; // eax
  _BYTE v10[100]; // [esp+0h] [ebp-64h] BYREF

  switch ( a1 )
  {
    case 9:
      sub_57F2C(v10);
      goto LABEL_8;
    case 10:
      sub_57C0B(v10, a3);
      goto LABEL_8;
    case 11:
      sub_57E1B(v10, a3);
      goto LABEL_8;
    case 12:
      sub_57A02(v10, a3);
      goto LABEL_8;
    case 13:
      sub_57D14(v10, a3);
      goto LABEL_8;
    case 14:
      sub_57B1C(v10, a3);
LABEL_8:
      v5 = a1;
      v6 = a2;
      v7 = sub_A1762(a2, v5, v10, a3);
      v8 = v7;
      if ( (int16_t)v7 > -1 )
        SendMonsterToStar_A1A23(v6, v7, a3);
      result = v8;
      break;
    default:
      result = -1;
      break;
  }
  return result;
}


//----- (000A1762) --------------------------------------------------------
int sub_A1762( int a1, int a2, void *a3, int a4)
{
  int16_t v5; // si
  int v6; // ebx
  int v7; // ecx
  int16_t v8; // ax
  int16_t v9; // cx
  int16_t v10; // bx
  int16_t v11; // di
  int16_t v12; // bx
  int v13; // esi
  int16_t v14; // ax
  int16_t v15; // ax
  int v18; // [esp+Ch] [ebp-3Ch]
  int v19; // [esp+20h] [ebp-28h]
  int v20; // [esp+28h] [ebp-20h]
  int16_t v21; // [esp+30h] [ebp-18h]
  unsigned int v22; // [esp+34h] [ebp-14h]
  int v23; // [esp+38h] [ebp-10h]
  _BOOL1 v25; // [esp+40h] [ebp-8h]
  _BOOL1 v26; // [esp+44h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v23 = ScaleToMapScale_7926C(30);
  v22 = Random_1247A0(5u) + 1;
  v18 = 113 * a1;
  v21 = ScaleToMapScale_7926C(*(_WORD *)(v18 + ((uint8_t*)stars_19306C) + 15));
  v5 = ScaleToMapScale_7926C(*(_WORD *)(v18 + ((uint8_t*)stars_19306C) + 17));
  v6 = 0;
  v7 = 0;
  v8 = v22 * v23 + 10;
  if ( !a4 )
  {
    v9 = *(_WORD *)(v18 + ((uint8_t*)stars_19306C) + 15);
    v10 = *(_WORD *)(v18 + ((uint8_t*)stars_19306C) + 17);
    return sub_100010(a2, a3, v9, v10);
  }
  v25 = v8 + v5 < 420;
  v26 = v5 - v8 > 21;
  if ( v8 + v21 < 526 && v21 - v8 > 21 )
  {
    if ( Random_1247A0(2u) != 1 )
    {
LABEL_6:
      v6 = 1;
      goto LABEL_12;
    }
    goto LABEL_11;
  }
  if ( v8 + v21 < 526 && v21 - v8 <= 21 )
    goto LABEL_6;
  if ( v21 - v8 > 21 && v8 + v21 >= 526 )
LABEL_11:
    v6 = -1;
LABEL_12:
  if ( v25 && v26 )
  {
    if ( Random_1247A0(2u) != 1 )
    {
LABEL_15:
      v7 = 1;
      goto LABEL_21;
    }
  }
  else
  {
    if ( v25 && !v26 )
      goto LABEL_15;
    if ( !v26 || v25 )
      goto LABEL_21;
  }
  v7 = -1;
LABEL_21:
  v20 = v6 * v23;
  v11 = 1;
  v19 = v7 * v23;
  while ( v11 < (int16_t)v22 )
  {
    ++v11;
    v20 += v6 * Random_1247A0((int16_t)v23);
    v19 += v7 * Random_1247A0((int16_t)v23);
  }
  v12 = v5 + v19;
  v13 = (int16_t)(v20 + v21);
  /* wave 182: the clamped values were dropped and ScaleFromMapScale_7927F lost its
     arguments (0xA1966..0xA1A07) */
  if ( v13 < word_19996E / 2 + 22 )
    v13 = word_19996E / 2 + 22;
  else if ( v13 > (int16_t)ScaleToMapScale_7926C(mapMaxX_199A0C) - word_19996E / 2 )
    v13 = (int16_t)((int16_t)ScaleToMapScale_7926C(mapMaxX_199A0C) - word_19996E / 2);
  if ( v12 < word_199954 / 2 + 22 )
    v12 = word_199954 / 2 + 22;
  else if ( v12 > (int16_t)ScaleToMapScale_7926C(mapMaxY_199A0A) - word_199954 )
    v12 = (int16_t)ScaleToMapScale_7926C(mapMaxY_199A0A) - word_199954;
  v14 = ScaleFromMapScale_7927F((int16_t)v13);
  v9 = v14;
  v15 = ScaleFromMapScale_7927F(v12);
  v10 = v15;
  return sub_100010(a2, a3, v9, v10);
}
// 19306C: using guessed type int stars_19306C;
// 199954: using guessed type int16_t word_199954;
// 19996E: using guessed type int16_t word_19996E;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;


//----- (000A1A23) --------------------------------------------------------
void SendMonsterToStar_A1A23( int a1, int a2, int a3)
{
  int v5; // esi
  int v6; // eax
  int v7; // eax
  int v8; // edx
  _BYTE v9[16]; // [esp+0h] [ebp-14h] BYREF
  int16_t v10[2]; // [esp+10h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v10[1] = -1;
  v10[0] = a2;
  if ( a3 )
  {
    v5 = a1;
    CalcFleetTravel_FF799(v10, a1, v9);
    if ( v9[5] )
    {
      SetShipsDestination_FFD08(v10, v5, v9);
    }
    else
    {
      _wcpp_1_unwind_leave(
        0,
        1,
        "Monster (ship id: %d) cannot move to %s (%d)!",
        a2,
        (char *)(113 * v5 + ((uint8_t*)stars_19306C)),
        v5);
      DebugPause_6497C();
    }
    v6 = ((uint8_t*)ships_197F9C) + 129 * a2;
    *(_BYTE *)(v6 + 100) = 1;
    *(_WORD *)(v6 + 101) = a1 + 500;
  }
  else
  {
    v7 = 129 * a2;
    v8 = ((uint8_t*)ships_197F9C);
    *(_BYTE *)(((uint8_t*)ships_197F9C) + v7 + 100) = 0;
    *(_WORD *)(v8 + v7 + 101) = a1;
  }
  CalcDistanceParsecs_EBE79(
    stars_19306C[a1].x,
    stars_19306C[a1].y,
    ships_197F9C[a2].x,
    ships_197F9C[a2].y);
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;


//----- (000A1AFA) --------------------------------------------------------
int sub_A1AFA()
{
  int v0; // ecx
  int16_t i; // dx
  int v2; // eax
  int16_t v4[500]; // [esp+0h] [ebp-3F8h] BYREF
  _BYTE v5[16]; // [esp+3E8h] [ebp-10h] BYREF

  memset(v4, -1, sizeof(v4));
  v0 = 0;
  for ( i = fleetHeads_192248[word_1999B8]; i != -1; i = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * i) )
  {
    if ( byte_1975D8[5 * i] )
    {
      v2 = (int16_t)v0++;
      v4[v2] = *(int16_t *)((char *)&shipList_1975D4 + 5 * i);
    }
  }
  CalcFleetTravel_FF799(v4, numStars_19999A, v5);
  SetShipsDestination_FFD08(v4, numStars_19999A, v5);
  return v0;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (000A1B8E) --------------------------------------------------------
int sub_A1B8E( int a1, int a2, int a3)
{
  int16_t i; // dx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  for ( i = 0; i < 500; ++i )
  {
    result = ((uint8_t*)ships_197F9C) + 129 * i;
    if ( a1 == *(_WORD *)(result + 103) && a2 == *(_WORD *)(result + 105) && *(_BYTE *)(result + 100) == 10 )
      *(_BYTE *)(result + 100) = a3;
  }
  return result;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000A1BC9) --------------------------------------------------------
char sub_A1BC9( int a1, _BYTE *a2, _BYTE *a3)
{
  _BYTE *v3; // eax
  char result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (_BYTE *)LbxCacheLoad_127C27((int)aBuffer0Lbx_3, a1 + 205, lbxCachePool_193174);
  *a2 = *v3;
  result = v3[2];
  *a3 = result;
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000A1BF4) --------------------------------------------------------
int sub_A1BF4(int result)
{
  if ( *(_BYTE *)(result + 17) == 1 || *(_BYTE *)(result + 17) == 4 )
  {
    *(_WORD *)(result + 28) = -1;
    *(_WORD *)(result + 36) = 0;
  }
  return result;
}


//----- (000A1C0D) --------------------------------------------------------
int sub_A1C0D(int a1)
{
  int16_t i; // bx
  int result; // eax
  int v4; // eax

  for ( i = 0; ; ++i )
  {
    result = *(int16_t *)(a1 + 2 * i);
    if ( result == -1 )
      break;
    v4 = 129 * result + ((uint8_t*)ships_197F9C);
    if ( (*(_BYTE *)(v4 + 17) == 1 || *(_BYTE *)(v4 + 17) == 4)
      && !(g_orion150 && Hook150_1E3DC7(v4)) )   /* 1.50 0A1C3B: sub_1E3DC7 - not while at the target's star */
    {
      *(_WORD *)(v4 + 28) = -1;
      *(_WORD *)(v4 + 36) = 0;
    }
  }
  return result;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000A1C74) --------------------------------------------------------
unsigned int sub_A1C74(
        unsigned int result, int a2, int a3, int a4, int a5, int a6, int a7,
        _WORD *a8,
        _WORD *a9,
        _WORD *a10)
{
  int16_t i; // si
  int16_t v11; // dx
  int v12; // eax
  int16_t v13; // di
  int16_t v14; // bx
  int v15; // kr00_4
  int v16; // edx
  int16_t j; // di
  int16_t v18; // cx
  int16_t v19; // dx
  _WORD *v20; // eax
  int16_t v21; // dx
  int16_t v22; // bx
  int v23; // eax
  int v24; // esi
  int16_t v25; // si
  int16_t v26; // di
  int16_t v27; // dx
  int16_t v28; // di
  int16_t v29; // si
  int16_t v30; // cx
  int16_t v31; // dx
  int16_t v32; // ax
  int64_t v33; // [esp-Ch] [ebp-2Ch]
  int16_t v37; // [esp+Ch] [ebp-14h]
  int v38; // [esp+10h] [ebp-10h] BYREF
  int v39; // [esp+14h] [ebp-Ch] BYREF
  int v40; // [esp+18h] [ebp-8h] BYREF
  int v41; // [esp+1Ch] [ebp-4h]

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  v37 = result;
  result = (int16_t)result;
  if ( (int16_t)result > -1 && (int16_t)result < numStars_19999A && !byte_19D32F )
  {
    sub_A200E(result);   /* vlna 132: asm 0xA1CAC - eax = (int16_t)result */
    if ( a9 )
    {
      *a9 = sub_11C3C5(
              a4 + a2 + 263,
              (int16_t)(a5 + a3 + 236),
              (int)&unk_179C1E,
              (int16_t *)dword_193080,
              asc_179C1C,
              40);
      *a8 = AddHiddenField_11438B(a4 + a2, a5 + a3, a4 + a2 + word_192FE2[0], a5 + a3 + 47, &unk_179C1E, 0);
    }
    else
    {
      *a8 = -1000;
    }
    for ( i = 4; i > -1; --i )
    {
      v11 = *(_WORD *)(dword_193184 + 14 * i);
      if ( v11 <= -1 || (v12 = (uint8_t*)planets_1930D4 + 17 * v11, *(_BYTE *)(v12 + 4) == 1) )
      {
        word_1992D4[i] = -1000;
      }
      else
      {
        v13 = *(uint8_t *)(v12 + 5);
        if ( *(_BYTE *)(v12 + 4) == 2 )
          v13 = 4;
        sub_EBEEB(v37, planets_1930D4[v11].orbit, &v39, &v38, &v40);
        v14 = (uint8_t)byte_199EC2[v13];
        v15 = (uint8_t)byte_199EC2[v13];
        v41 = a3;
        v16 = a2 + a4 + a6 + 161 + v39 - v15 / 2;
        word_1992D4[i] = AddHiddenField_11438B(
                           v16,
                           v38 + a5 + a3 + a7 + 90 - v15 / 2,
                           v16 + v14,
                           v14 + v38 + a5 + a3 + a7 + 90 - v15 / 2,
                           &unk_179C1E,
                           41);
      }
    }
    for ( j = 0; j < 15; ++j )
    {
      if ( word_1931C2[6 * j] > -1 )
      {
        v18 = word_1931BC[6 * j];
        v19 = word_1931BE[6 * j];
        v20 = (_WORD *)LoadFleetBanner_A5844(j);
        dword_1931C4[3 * j] = (int)v20;
        v21 = a5 + a3 + v19;
        v22 = v21 + v20[1];
        LOWORD(v20) = *v20;
        v41 = v22;
        word_1931C0[6 * j] = AddHiddenField_11438B(a4 + a2 + v18, v21, a4 + a2 + v18 + (_WORD)v20, v22, &unk_179C1E, 41);
      }
    }
    v23 = 0;
    do
    {
      v24 = (int16_t)v23++;
      word_190490[v24] = -1000;
    }
    while ( (int16_t)v23 < 4 );
    v25 = a4 + a2 + 233;
    v26 = a5 + a3 + 243;
    if ( currentScreen_199A08 == 29 )
    {
      v25 = a4 + a2 + 293;
      v26 = a5 + a3 + 167;
    }
    if ( sub_79D48(113 * v37 + ((uint8_t*)stars_19306C)) )
    {
      v27 = v25 + 3;
      v25 -= 12;
      word_190496 = AddHiddenField_11438B(v25, v26, v27, v26 + 15, &unk_179C1E, 0);
    }
    if ( sub_79D40(113 * v37 + ((uint8_t*)stars_19306C)) )
      word_190490[0] = AddHiddenField_11438B(v25 - 12, v26, v25 + 3, v26 + 15, &unk_179C1E, 0);
    v28 = a4 + a2;
    v29 = a5 + a3;
    if ( currentScreen_199A08 == 29 )
    {
      v30 = v29 + 180;
      v31 = a5 + a3;
      v32 = v28 + 318;
    }
    else
    {
      HIDWORD(v33) = &unk_1999B0;
      LODWORD(v33) = &unk_1999AE;
      word_1999B2 = sub_114DCA(v28 + 13, v29 + 47, 1, 1, 320, 183, v33, 0);
      v30 = v29 + word_192FE0[0];
      v31 = a5 + a3;
      v32 = v28 + word_192FE2[0];
    }
    result = AddHiddenField_11438B(v28, v31, v32, v30, &unk_179C1E, 0);
    *a10 = result;
  }
  return result;
}
// 190490: using guessed type int16_t word_190490[3];
// 190496: using guessed type int16_t word_190496;
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 19306C: using guessed type int stars_19306C;
// 193080: using guessed type int dword_193080;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193184: using guessed type int dword_193184;
// 1931BC: using guessed type int16_t word_1931BC[];
// 1931BE: using guessed type int16_t word_1931BE[];
// 1931C0: using guessed type int16_t word_1931C0[];
// 1931C2: using guessed type int16_t word_1931C2[];
// 1931C4: using guessed type int dword_1931C4[43];
// 1992D4: using guessed type int16_t word_1992D4[10];
// 19999A: using guessed type int16_t numStars_19999A;
// 1999B2: using guessed type int16_t word_1999B2;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 19D32F: using guessed type char byte_19D32F;


//----- (000A200E) --------------------------------------------------------
void sub_A200E(int a1)
{
  int v0; // edi
  int16_t v1; // si
  int16_t v2; // bx
  int v3; // eax
  int16_t v4; // dx
  int v5; // eax
  int16_t v6; // [esp+0h] [ebp-Ch]
  int v7; // [esp+8h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  v6 = a1;   /* wave 181: v6 saved by the prologue (push eax) */
  /* PORT (vlna 132): asm 0xA200E - za `enter 8, 0` je `push eax`, tedy prvni
     argument na [ebp-0Ch]. IDA z nej udelala lokalku `v6`, kterou uz nikdo
     neinicializoval ("variable v6 is possibly undefined"), a je to pritom
     index hvezdy, proti kteremu se porovnavaji flotily. Bez nej neprosla ani
     jedna a tabulka 0x1931BC zustala cela -1 - v pohledu na soustavu na
     LEADERS proto chybela ikona flotily. */
  v6 = (int16_t)a1;
  v7 = 0;
  sub_A20EC();
  v0 = 0;
  v1 = 0;
  byte_199F26 = 0;
  while ( v1 < word_1999F8 )
  {
    v2 = word_1906C2[6 * v1];
    v3 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * v2) + ((uint8_t*)ships_197F9C);
    if ( *(_WORD *)(v3 + 101) == v6 && *(char *)(v3 + 100) < 3 )
    {
      v4 = *(char *)(v3 + 99);
      word_1931C2[6 * *(char *)(v3 + 99)] = v2;
      if ( v4 == currentPlayer_19999C )
        byte_199F26 = 1;
      v5 = (int16_t)v0++;
      sub_A3E3D(v5, v4, &word_1931BC[6 * v4], &word_1931BC[6 * v4 + 1], &v7);
    }
    ++v1;
  }
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 1931BC: using guessed type int16_t word_1931BC[];
// 1931C2: using guessed type int16_t word_1931C2[];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999F8: using guessed type int16_t word_1999F8;
// 199F26: using guessed type char byte_199F26;


//----- (000A20CD) --------------------------------------------------------
int sub_A20CD()
{
  int result; // eax

  if ( dword_193274 )
    return memset(dword_193274, 0, 20);
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 193274: using guessed type int dword_193274;


//----- (000A20EC) --------------------------------------------------------
int sub_A20EC()
{
  int v0; // edx
  int result; // eax

  memset(blok_1931BC, 0, 180);   /* vlna 132: cely blok, ne jeden pohled */
  v0 = 0;
  do
  {
    result = 6 * (int16_t)v0;
    word_1931C0[result] = -1000;
    ++v0;
    word_1931C2[result] = -1;
  }
  while ( (int16_t)v0 < 15 );
  return result * 2;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1931BC: using guessed type int16_t word_1931BC;
// 1931C0: using guessed type int16_t word_1931C0[];
// 1931C2: using guessed type int16_t word_1931C2[];


