#include <stdarg.h>
#include "orion_common.h"

/* races screen (0x10A0A7 - 0x10C8E0) */

//----- (0010A0A7) --------------------------------------------------------
int sub_10A0A7(int a1, int a2, int a3)
{
  int v3; // ecx
  unsigned int v4; // edx
  int16_t v5; // cx
  int16_t v6; // si
  int v7; // edi
  int v8; // esi
  int16_t v9; // cx
  int v10; // ecx
  int v11; // ecx
  int result; // eax
  unsigned int v13; // [esp+0h] [ebp-Ch]
  uint16_t v14; // [esp+4h] [ebp-8h]
  uint16_t v15; // [esp+8h] [ebp-4h]

  v14 = *(_WORD *)(a1 + 6);
  v3 = 158 * *(uint8_t *)(a1 + 21);
  *(_BYTE *)(a1 + 30) = 1;
  v4 = *(_DWORD *)(a1 + 22);
  *(_BYTE *)(a1 + 31) = 1;
  *(_DWORD *)(a1 + 26) = v4;
  LOWORD(a3) = *(_WORD *)(a1 + 2);
  v13 = v4 + v3;
  do
  {
    *(_WORD *)v4 = *(_WORD *)a1;
    *(_WORD *)(v4 + 74) = *(uint8_t *)(a1 + 38) + *(_WORD *)a1;
    v5 = *(uint8_t *)(a1 + 38);
    v6 = *(_WORD *)(a1 + 4) + *(_WORD *)a1;
    *(_BYTE *)(v4 + 5) = 0;
    *(_WORD *)(v4 + 2) = a3;
    v15 = 0;
    *(_WORD *)(v4 + 76) = v6 - v5;
    while ( 1 )
    {
      v7 = *(uint8_t *)(v4 + 73);
      v8 = 2 * v15;
      if ( v15 >= v7 )
        break;
      v9 = *(_WORD *)(*(_DWORD *)(a1 + 8) + 2 * v15++);
      *(_WORD *)(v4 + v8 + 78) = v9;
    }
    v10 = *(_DWORD *)(a1 + 8);
    LOWORD(v7) = *(uint8_t *)(a1 + 20);
    LOWORD(v10) = *(_WORD *)(v10 + 2 * v15);
    a3 += v7 + v10;
    if ( (uint16_t)a3 <= v14 )
    {
      *(_BYTE *)(v4 + 4) = 0;
    }
    else
    {
      *(_BYTE *)(v4 + 4) = 1;
      v11 = *(_DWORD *)(a1 + 8);
      LOWORD(a3) = *(_WORD *)(a1 + 2);
      ++*(_BYTE *)(a1 + 30);
      LOWORD(a3) = *(_WORD *)(v11 + 2 * v15) + a3;
      LOWORD(v11) = *(uint8_t *)(a1 + 20);
      a3 += v11;
      *(_WORD *)(v4 + 2) = *(_WORD *)(a1 + 2);
    }
    v4 += 158;
  }
  while ( v4 < v13 );
  result = *(_DWORD *)(a1 + 22);
  *(_BYTE *)(result + 4) = 1;
  return result;
}


//----- (0010A188) --------------------------------------------------------
int sub_10A188(int a1)
{
  unsigned int v2; // esi
  char v3; // al
  unsigned int v4; // [esp+0h] [ebp-10h]
  int v5; // [esp+8h] [ebp-8h]
  uint16_t i; // [esp+Ch] [ebp-4h]

  v2 = *(_DWORD *)(a1 + 26);
  v4 = 158 * *(uint8_t *)(a1 + 21) + *(_DWORD *)(a1 + 22);
  do
  {
    if ( v2 >= v4 )
      break;
    for ( i = 0; ; ++i )
    {
      v5 = i;
      if ( *(uint8_t *)(v2 + 73) <= (int)i )
        break;
      v3 = AddHiddenField_11438B(
             *(_WORD *)v2,
             *(_WORD *)(*(_DWORD *)(a1 + 12) + 2 * i) + *(_WORD *)(v2 + 2),
             *(_WORD *)(v2 + 76),
             *(_WORD *)(*(_DWORD *)(a1 + 16) + 2 * i) + *(_WORD *)(v2 + 2),
             byte_17A300,
             0);
      *(_BYTE *)(v5 + v2 + 110) = v3;
    }
    v2 += 158;
  }
  while ( !*(_BYTE *)(v2 + 4) );
  return GetFieldCount_113E65() - 1;   /* wave 183: 10A212 call GetFieldCount_113E65 / dec eax = last item id */
}
// 17A300: using guessed type _BYTE byte_17A300[4];


//----- (0010A21D) --------------------------------------------------------
void sub_10A21D(int a1, int a2)
{
  int16_t v4; // dx
  int v5; // edi
  int v6; // [esp+4h] [ebp-14h]
  int16_t v7; // [esp+Ch] [ebp-Ch]
  int16_t v8; // [esp+10h] [ebp-8h]
  int16_t v9; // [esp+14h] [ebp-4h]

  if ( a2 )
  {
    if ( a2 != -7 )
    {
      SetFontStyle_120BB5(*(uint8_t *)(a1 + 32), *(_DWORD *)(a1 + 40));
      PrintShrinkToFit_102F10(*(_WORD *)a2, *(_WORD *)(a2 + 2), a2 + 7, *(_WORD *)(a1 + 4));
      if ( *(_DWORD *)(a1 + 34) )
      {
        SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), *(_DWORD *)(a1 + 40));
        VCALL(a1 + 34, void (*)(_DWORD, _DWORD, _DWORD))(
          *(uint16_t *)(a2 + 74),
          (uint16_t)(*(_WORD *)(a2 + 2 * *(uint8_t *)(a2 + 6) + 78) + *(_WORD *)(a2 + 2)),
          *(uint8_t *)(*(uint8_t *)(a2 + 6) + a2 + 126));
        if ( *(_BYTE *)(a1 + 39) )
        {
          v7 = *(_WORD *)(a2 + 74) - 2;
          v4 = *(_WORD *)(a2 + 2 * *(uint8_t *)(a2 + 6) + 78) + *(_WORD *)(a2 + 2);
          v9 = *(_WORD *)(a2 + 74) - 5;
          v8 = *(uint8_t *)(a1 + 39);
          v6 = (int16_t)(*(_WORD *)a2 + 2);
          v5 = (int16_t)(v4 + 6);
          DrawLine_134D2D(v6, (int16_t)(*(_WORD *)(a2 + 78) + *(_WORD *)(a2 + 2) - 3), v6, v5, v8);
          DrawLine_134D2D(v6, v5, v7, v5, v8);
          DrawLine_134D2D(v9, (int16_t)(v4 + 3), v7, v5, v8);
          DrawLine_134D2D(v9, (int16_t)(v4 + 9), v7, v5, v8);
        }
      }
    }
  }
}


//----- (0010A345) --------------------------------------------------------
void sub_10A345(int a1, int a2)
{
  if ( a2 && a2 != -7 )
  {
    SetFontStyle_120BB5(*(uint8_t *)(a1 + 32), *(_DWORD *)(a1 + 40));
    PrintShrinkToFit_102F10(*(_WORD *)a2, *(_WORD *)(a2 + 2), a2 + 7, *(_WORD *)(a1 + 4));
    if ( *(_DWORD *)(a1 + 34) )
    {
      SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), *(_DWORD *)(a1 + 40));
      VCALL(a1 + 34, void (*)(_DWORD, _DWORD, _DWORD))(
        *(uint16_t *)(a2 + 74),
        (uint16_t)(*(_WORD *)(a2 + 2 * *(uint8_t *)(a2 + 6) + 78) + *(_WORD *)(a2 + 2)),
        *(uint8_t *)(a2 + *(uint8_t *)(a2 + 6) + 126));
    }
  }
}


//----- (0010A3AD) --------------------------------------------------------
void sub_10A3AD(int a1, int a2)
{
  uint16_t i; // cx
  int v5; // edx
  int v6; // [esp+4h] [ebp-4h]

  if ( a2 )
  {
    if ( a2 != -7 )
    {
      v6 = *(_DWORD *)(a1 + 4 * *(uint8_t *)(a2 + 72) + 44);
      SetFontStyle_120BB5(*(uint8_t *)(a1 + 32), v6);
      PrintShrinkToFit_102F10(*(_WORD *)a2, *(_WORD *)(a2 + 2), a2 + 7, *(_WORD *)(a1 + 4));
      if ( *(_DWORD *)(a1 + 34) )
      {
        SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), v6);
        for ( i = 0; i < (int)*(uint8_t *)(a2 + 73); ++i )
        {
          v5 = *(_DWORD *)(a1 + 4 * *(uint8_t *)(i + a2 + 142) + 44);
          if ( v5 != v6 )
          {
            v6 = *(_DWORD *)(a1 + 4 * *(uint8_t *)(i + a2 + 142) + 44);
            SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), v5);
          }
          SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), v6);
          if ( byte_183F42 == 1
            && *(_BYTE *)(*(uint8_t *)(i + a2 + 126) + 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 279) != 3 )
          {
            SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), *(_DWORD *)(a1 + 60));
          }
          if ( *(_DWORD *)(a1 + 34) )
            VCALL(a1 + 34, void (*)(_DWORD, _DWORD, _DWORD))(
              *(uint16_t *)(a2 + 74),
              (uint16_t)(*(_WORD *)(a2 + 2 * i + 78) + *(_WORD *)(a2 + 2)),
              *(uint8_t *)(a2 + i + 126));
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10A33F je epilog funkce */
}
// 183F42: using guessed type char byte_183F42;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010A4A7) --------------------------------------------------------
void sub_10A4A7(int a1)
{
  int v2; // ecx
  int v3; // esi
  int v4; // edx

  sub_10A4E2(a1);
  v2 = *(_DWORD *)(a1 + 26);
  v3 = 158 * *(uint8_t *)(a1 + 21) + *(_DWORD *)(a1 + 22);
  do
  {
    if ( v2 == v3 )
      break;
    v4 = v2;
    v2 += 158;
    sub_10A3AD(a1, v4);
  }
  while ( !*(_BYTE *)(v2 + 4) );
}


//----- (0010A4E2) --------------------------------------------------------
int sub_10A4E2(int result)
{
  char v1; // bl
  unsigned int v2; // edx
  unsigned int v3; // ecx

  v1 = *(_BYTE *)(result + 31);
  *(_BYTE *)(result + 31) = 1;
  if ( !v1 )
    v1 = 1;
  v2 = *(_DWORD *)(result + 22);
  v3 = v2 + 158 * *(uint8_t *)(result + 21);
  while ( v2 < v3 )
  {
    if ( (uint8_t)v1 <= 1u )
      goto LABEL_9;
    v2 += 158;
    if ( *(_BYTE *)(v2 + 4) )
    {
      --v1;
      ++*(_BYTE *)(result + 31);
    }
  }
  v2 = *(_DWORD *)(result + 22);
LABEL_9:
  *(_DWORD *)(result + 26) = v2;
  return result;
}


//----- (0010A527) --------------------------------------------------------
char ScrollListNext_10A527(int a1)
{
  if ( *(_BYTE *)(a1 + 31) >= *(_BYTE *)(a1 + 30) )
    return 0;
  ++*(_BYTE *)(a1 + 31);
  sub_10A4E2(a1);
  return 1;
}


//----- (0010A540) --------------------------------------------------------
char ScrollListPrev_10A540(int a1)
{
  if ( *(_BYTE *)(a1 + 31) <= 1u )
    return 0;
  --*(_BYTE *)(a1 + 31);
  sub_10A4E2(a1);
  return 1;
}


//----- (0010A554) --------------------------------------------------------
void sub_10A554(int a1, int a2)
{
  int v3; // edx
  uint16_t v4; // bx
  char v5; // cl
  int v6; // [esp+4h] [ebp-4h]

  v3 = *(_DWORD *)(a1 + 22);
  v4 = 0;
  v5 = 0;
  while ( 1 )
  {
    if ( v4 >= (int)*(uint8_t *)(a1 + 21) )
      goto LABEL_8;
    if ( *(_BYTE *)(v3 + 4) )
    {
      v6 = v3;
      ++v5;
    }
    if ( v3 == a2 )
      break;
    v3 += 158;
    ++v4;
  }
  *(_BYTE *)(a1 + 31) = v5;
  *(_DWORD *)(a1 + 26) = v6;
LABEL_8:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10A33F je epilog funkce */
}
// 10A589: v6 (stack slot) is unset on one path - the original reads the same uninitialized slot there


//----- (0010A5A3) --------------------------------------------------------
int sub_10A5A3(int a1, int a2)
{
  int v3; // ebx
  uint16_t v4; // dx
  int v5; // edi

  v3 = *(_DWORD *)(a1 + 22);
  v4 = 0;
  while ( 1 )
  {
    v5 = *(_DWORD *)(a1 + 22);
    if ( a2 == *(_BYTE *)(v5 + 158 * v4 + 71) )
      break;
    if ( *(uint8_t *)(a1 + 21) <= (int)++v4 )
      goto LABEL_5;
  }
  v3 = v5 + 158 * v4;
LABEL_5:
  *(_BYTE *)(v3 + 5) = 1;
  sub_10A554(a1, v3);
  return v3;
}


//----- (0010A5E3) --------------------------------------------------------
void sub_10A5E3(int a1, int a2)
{
  int v3; // edx
  _BYTE *v4; // eax
  uint16_t i; // bx
  int v6; // [esp+4h] [ebp-8h]
  char v7; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v7 = 1;
  v6 = 158 * *(uint8_t *)(a1 + 21);
  v3 = *(_DWORD *)(a1 + 22);
  v4 = (_BYTE *)(intptr_t)*(uint32_t *)(a1 + 26);
  do
  {
    if ( (unsigned int)v4 >= v3 + v6 )
      break;
    v4[5] = 0;
    if ( v7 )
    {
      for ( i = 0; i < (int)(uint8_t)v4[73]; ++i )
      {
        if ( (char)v4[i + 110] == a2 )
        {
          v7 = 0;
          v4[5] = 1;
          v4[6] = i;
        }
      }
    }
    v4 += 158;
  }
  while ( !v4[4] );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10A33F je epilog funkce */
}


//----- (0010A659) --------------------------------------------------------
unsigned int sub_10A659(int a1)
{
  int v1; // ebx
  int v2; // edx
  unsigned int result; // eax
  unsigned int v4; // ebx

  v1 = 158 * *(uint8_t *)(a1 + 21);
  v2 = *(_DWORD *)(a1 + 22);
  result = *(_DWORD *)(a1 + 26);
  v4 = v2 + v1;
  do
  {
    if ( result >= v4 )
      break;
    if ( *(_BYTE *)(result + 5) )
      return result;
    result += 158;
  }
  while ( !*(_BYTE *)(result + 4) );
  return 0;
}


//----- (0010A689) --------------------------------------------------------
int16_t sub_10A689(int a1, int a2, int a3)
{
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( *(_BYTE *)(a1 + 31) < *(_BYTE *)(a1 + 30) )
    sub_1173DC(a3);
  else
    sub_117324(a3);
  if ( *(_BYTE *)(a1 + 31) > 1u )
    return sub_1173DC(a2);
  else
    return (uint16_t)sub_117324(a2);
}


//----- (0010A6C0) --------------------------------------------------------
int DrawRaceRelations_10A6C0( int a1, int a2, char *a3)
{
  int v3; // edx
  int v4; // eax
  int v5; // ebx
  int v6; // edx
  int v7; // esi
  _WORD *v8; // ecx
  int v9; // ebx
  _DWORD *v10; // edx
  int v11; // eax
  int v12 = 0; // eax
  char *v13; // ebx
  int v14; // edx
  int v15; // eax
  uint16_t v16; // si
  char *v17; // esi
  char *v18; // edi
  char *v19; // edi
  char *v20; // esi
  char *v21; // edi
  char *v22; // edi
  char *v23; // edi
  char *v24; // edi
  int v25 = 0; // eax
  uint16_t v26; // ax
  int v27; // esi
  int v28; // eax
  int v29; // eax
  int v30; // edx
  _DWORD *v31; // eax
  int result; // eax
  char *v33; // [esp-4h] [ebp-2AEh]
  int16_t v34; // [esp+0h] [ebp-2AAh]
  _BYTE v35[256]; // [esp+4h] [ebp-2A6h] BYREF
  char v36[127]; // [esp+104h] [ebp-1A6h] BYREF
  char v37; // [esp+183h] [ebp-127h] BYREF
  char v38[127]; // [esp+184h] [ebp-126h] BYREF
  char v39; // [esp+203h] [ebp-A7h] BYREF
  char v40[128]; // [esp+204h] [ebp-A6h] BYREF
  int v41[10]; // [esp+284h] [ebp-26h] - the 10 RACERPRT pictures; v42 [esp+28Ch] is v41[2..9]
  char v43[40]; // [esp+2ACh] [ebp+2h] BYREF
  char v44[40]; // [esp+2D4h] [ebp+2Ah] BYREF
  _BYTE v45[32]; // [esp+2FCh] [ebp+52h] BYREF
  char v46[4]; // [esp+31Ch] [ebp+72h] BYREF
  _DWORD *v47; // [esp+320h] [ebp+76h]
  int v48; // [esp+324h] [ebp+7Ah]
  int v49; // [esp+328h] [ebp+7Eh]

  v34 = a1;   /* wave 181: v34 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 3753 * a1 + (uint8_t*)players_197F98;
  curPlayerPtr_192BD8 = v3;
  if ( *(_BYTE *)(v3 + 40) == 100 )
  {
    strcpy(v36, (char *)dword_197FA0[*(uint8_t *)(v3 + 39)]);
    a3 = v36;
  }
  else
  {
    sprintf(
      v36,
      "%s\r%s",
      (char *)dword_197FA0[*(uint8_t *)(v3 + 39)],
      (char *)dword_192210[*(uint8_t *)(v3 + 40)]);
  }
  sub_103C23(0, (int)v46);
  ClearFields_11C2F0();
  sub_103AB7();
  sub_1172FC();
  ServiceAudioTick_FE8BE(0, (int)v46, a2, (int16_t *)a3);
  v47 = LbxReload_126AFD((int)aRacesLbx_0, (int16_t)(*(uint8_t *)(curPlayerPtr_192BD8 + 37) + 32), mainPool_192ED4);
  v5 = mainPool_192ED4;
  v6 = (int16_t)(players_197F98[v34].picture + 46);
  v7 = 0;
  v8 = LbxReloadNext_126B42((int)aRacesLbx_0, v6, mainPool_192ED4);
  ServiceAudioTick_FE8BE((int)v8, v6, v5, (int16_t *)a3);
  do
  {
    v9 = mainPool_192ED4;
    v10 = LbxReloadNext_126B42((int)aRacerprtLbx, (int16_t)v7, mainPool_192ED4);
    v11 = (uint16_t)v7++;
    v41[v11] = (int)v10;
    ServiceAudioTick_FE8BE(v11, (int)v10, v9, (int16_t *)a3);
  }
  while ( (uint16_t)v7 < 0xAu );
  LOWORD(v12) = sub_1026CF(v34, currentPlayer_19999C);
  v48 = v12;
  sub_10CE64((int)v45, (int)&unk_183F43, v12, v8, 0);
  v38[0] = 0;
  v40[0] = 0;
  v13 = 0;
  v14 = 0;
  v49 = 0;
  while ( 1 )
  {
    v15 = (uint16_t)v13;
    if ( (uint16_t)v13 >= numPlayers_199998 )
      break;
    if ( (uint16_t)v13 == v34 )
      goto LABEL_20;
    a3 = (char *)(3753 * (uint16_t)v13);
    v16 = *(char *)(curPlayerPtr_192BD8 + (uint16_t)v13 + 1575);
    if ( v16 == 2 )
    {
      v17 = (char*)((uint8_t*)players_197F98 + 21 + (intptr_t)a3);
      v18 = (char *)v38 - 1;   /* vlna 124: cil je sousedni buffer v38, ne &v37 */
      do
        ++v18;
      while ( *v18 );
      strcpy(v18, v17);
      v19 = v38;
      ++v14;
    }
    else
    {
      if ( v16 < 4u )
        goto LABEL_20;
      v20 = (char*)((uint8_t*)players_197F98 + 21 + (intptr_t)a3);
      v21 = (char *)v40 - 1;   /* vlna 124: cil je sousedni buffer v40, ne &v39 */
      do
        ++v21;
      while ( *v21 );
      strcpy(v21, v20);
      v19 = v40;
      ++v49;
    }
    v33 = v19;
    v22 = v19 - 1;
    do
      ++v22;
    while ( *v22 );
    strcpy(v22, asc_17A31B);
    a3 = v33;
LABEL_20:
    ++v13;
  }
  if ( !(_WORD)v14 )
  {
    v13 = v38;
    v14 = 29;
    LoadLbxMessage_249F9(aBilltextLbx_1, 29, v38, 40);
    v23 = (char *)v38 - 1;   /* vlna 124: cil je sousedni buffer v38, ne &v37 */
    do
      ++v23;
    while ( *v23 );
    strcpy(v23, asc_17A31B);
    a3 = v38;
  }
  if ( !(_WORD)v49 )
  {
    v13 = v40;
    v14 = 30;
    LoadLbxMessage_249F9(aBilltextLbx_1, 30, v40, 40);
    v24 = (char *)v40 - 1;   /* vlna 124: cil je sousedni buffer v40, ne &v39 */
    do
      ++v24;
    while ( *v24 );
    strcpy(v24, asc_17A31B);
    a3 = v40;
  }
  ServiceAudioTick_FE8BE(0, v14, (int)v13, (int16_t *)a3);
  LoadLbxMessage_249F9(aBilltextLbx_1, 31, v43, 40);
  LOBYTE(v25) = LoadLbxMessage_249F9(aBilltextLbx_1, 32, v44, 40);
  ServiceAudioTick_FE8BE(0, 32, (int)v44, (int16_t *)a3);
  sprintf(v35, "%s\n%s\n%s\n%s", v43, v38, v44, v40);
  v26 = (uint16_t)AddButtonField_1151B0(534, 433, (int)&unk_17A32C, (_WORD *)v41[1], asc_17A32A, 40);
  byte_199F00 = 1;
  word_1AD204 = v26;
  do
  {
    if ( word_19994C == 1 )
      RestoreFieldCount_119400(word_1AD204);
    word_19994C = 0;
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    sub_129130(212, 23, 620, 457, 178, 179, 179);
    FlicDraw_12A478(0, 0, v41[0]);
    if ( byte_199F00 )
      ResetPaletteDarkness_102CDF();
    v27 = 3753 * v34;
    FlicDraw_12A478(70, 28, (int)v47);
    v28 = DrawFrame_1297C3(70, 28, 76, 88, 1, (uint8_t)byte_1840B7[*(uint8_t *)(v27 + (uint8_t*)players_197F98 + 38)]);
    ServiceAudioTick_FE8BE(v28, 28, 76, (int16_t *)a3);
    DrawFrame_1297C3(71, 29, 74, 86, 1, (uint8_t)byte_1840BF[*(uint8_t *)(v27 + (uint8_t*)players_197F98 + 38)]);
    SetFontStyle_120BB5(3, (int)&unk_183F3A);
    /* vlna 122: asm 0x10AF0E - eax=2Ah, edx=87h, ebx=80h, ecx=1Ah */
    sub_1031C6(42, 135, 128, 26, curPlayerPtr_192BD8 + 1, 2);
    SetFontStyle_120BB5(4, (int)&unk_183F3A);
    /* vlna 122: asm 0x10AF2E - eax=18h, edx=0A7h, ebx=0A4h, ecx=2Ah */
    sub_1031C6(24, 167, 164, 42, (int)v36, 2);
    if ( (_WORD)v48 )
    {
      sub_10CFD7((int)v45);
      SetFontStyle_120BB5(2, (int)&unk_183F3A);
      if ( (uint16_t)v48 <= 1u )
      {
        LoadLbxMessage_249F9(aBilltextLbx_1, 75, v43, 40);
      }
      else
      {
        LoadLbxMessage_249F9(aBilltextLbx_1, 74, v43, 40);
        DecodeMsgNum_24E08(v43, (int16_t)v48, 40);
      }
    }
    else
    {
      SetFontStyle_120BB5(3, (int)&unk_183F3A);
      LoadLbxMessage_249F9(aBilltextLbx_1, 28, v43, 40);
    }
    PrintShrinkToFitAlign2_102FA8(24, 222, (int)v43, 164);   /* vlna 130: asm 0x10ABDE */
    ServiceAudioTick_FE8BE(0, 222, (int)v43, (int16_t *)a3);
    SetFontStyle_120BB5(4, (int)&unk_183F3A);
    /* vlna 121: asm 0x10ABF6 - eax=18h, edx=123h, ebx=0A4h, ecx=0AAh
       (ecx zustava z `mov ecx, 0AAh` pred SetFontStyle_120BB5) */
    sub_10323B(24, 291, 164, 170, (int)v35, 2);
    CopyOffToBack_124DEC();
    FadeIn_C5C44();
    byte_199F00 = 0;
    byte_183F42 = 1;
    Hook150_1E1F26(mainPool_192ED4);   /* 1.50 10AC36 */
    v30 = DrawTechReview_108073((int)&v41[2], word_1AD204 + 1, v34);
    v31 = Hook150_1E1F37(mainPool_192ED4);   /* 1.50 10AC5B */
    ServiceAudioTick_FE8BE((int)v31, v30, v34, (int16_t *)a3);
    byte_183F42 = 0;
  }
  while ( (_WORD)v30 != word_1AD204 );
  FadeOut_C5BB9();
  result = 3753 * currentPlayer_19999C;
  curPlayerPtr_192BD8 = result + (uint8_t*)players_197F98;
  return result;
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183F42: using guessed type char byte_183F42;
// 192210: using guessed type int dword_192210[];
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197FA0: using guessed type int dword_197FA0[];
// 19994C: using guessed type int16_t word_19994C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F00: using guessed type char byte_199F00;
// 1AD204: using guessed type int16_t word_1AD204;


//----- (0010ACBA) --------------------------------------------------------
void RacesScreen_10ACBA(int16_t *a1)
{
  int v1; // eax
  int v2 = 0; // eax
  int v3 = 0; // eax
  int v4 = 0; // eax
  int v5 = 0; // eax
  int v6 = 0; // eax
  int v7 = 0; // eax
  int v8 = 0; // eax
  int v9 = 0; // eax
  int v10 = 0; // eax
  int v11 = 0; // eax
  int v12 = 0; // eax
  int v13 = 0; // eax
  int v14 = 0; // eax
  int v15 = 0; // eax
  int v16 = 0; // eax
  int v17 = 0; // eax
  int v18 = 0; // eax
  int v19 = 0; // eax
  int v20 = 0; // eax
  int v21 = 0; // eax
  int v22 = 0; // eax
  int v23 = 0; // eax
  int v24 = 0; // eax
  int v25 = 0; // eax
  int v26 = 0; // eax
  int v27 = 0; // eax
  int v28; // ebx
  int v29; // edx
  int v30 = 0; // eax
  int v31; // eax
  int v32; // edx
  int v33; // ebx
  int v34; // ebx
  int v35; // eax
  int v36; // eax
  int v37 = 0; // eax
  int v38; // eax
  int v39; // eax
  int v40; // eax
  int v41; // eax
  _DWORD *v42; // eax
  int v43; // eax
  int16_t v44; // cx
  int v45; // ecx
  int v46; // eax
  int v47; // eax
  int v48; // eax
  int v49; // esi
  int v50; // eax
  int16_t v51; // dx
  int v52; // eax
  int v53; // edx
  char v54; // al
  unsigned int v55; // eax
  int v56; // eax
  int v57; // eax
  char v58; // al
  int v59; // eax
  unsigned int v60; // eax
  int v61; // eax
  int v62; // eax
  int v63; // eax
  char v64; // ah
  int v65; // eax
  int v66; // eax
  _DWORD *v67; // ecx
  int v68; // eax
  int v69; // ebx
  int16_t *v70; // edi
  int v71; // ebx
  int v72; // ebx
  int v73; // eax
  int16_t *v74; // edi
  int v75; // eax
  int16_t v76[294]; // [esp+0h] [ebp-2AEh] BYREF
  char v77[80]; // [esp+24Ch] [ebp-62h] BYREF
  _WORD v78[10]; // [esp+29Ch] [ebp-12h] BYREF
  int v79; // [esp+2B0h] [ebp+2h]
  _DWORD *v80; // [esp+2B4h] [ebp+6h]
  int (*v81)(); // [esp+2B8h] [ebp+Ah]
  _BYTE v82[32]; // [esp+2BCh] [ebp+Eh] BYREF
  int v83; // [esp+2DCh] [ebp+2Eh] BYREF
  int v84; // [esp+2E0h] [ebp+32h]
  int16_t *v85; // [esp+2E4h] [ebp+36h]
  int v86; // [esp+2E8h] [ebp+3Ah] BYREF
  int v87; // [esp+2ECh] [ebp+3Eh]
  int v88; // [esp+2F0h] [ebp+42h] BYREF
  int16_t v89; // [esp+2F4h] [ebp+46h] BYREF
  int v90; // [esp+2F8h] [ebp+4Ah]
  int v91; // [esp+2FCh] [ebp+4Eh] BYREF
  int16_t v92; // [esp+300h] [ebp+52h] BYREF
  int16_t v93; // [esp+304h] [ebp+56h] BYREF
  int16_t v94; // [esp+308h] [ebp+5Ah] BYREF
  int v95; // [esp+30Ch] [ebp+5Eh] BYREF
  int v96; // [esp+310h] [ebp+62h] BYREF
  unsigned int v97; // [esp+314h] [ebp+66h]
  int16_t v98; // [esp+318h] [ebp+6Ah] BYREF
  int v99; // [esp+31Ch] [ebp+6Eh]
  int v100; // [esp+320h] [ebp+72h]
  char v101; // [esp+324h] [ebp+76h]
  char v102; // [esp+328h] [ebp+7Ah]
  char v103; // [esp+32Ch] [ebp+7Eh]

  GetAutoFunction_107AF(&v83);
  SavePalette_131970();
  sub_1172D4();
  ServiceAudioTick_FE8BE(0, 33, (int)byte_1AD494, a1);
  LOBYTE(v2) = LoadLbxMessage_249F9(aBilltextLbx_0, 33, byte_1AD494, 15);
  ServiceAudioTick_FE8BE(0, 33, (int)byte_1AD494, a1);
  LOBYTE(v3) = LoadLbxMessage_249F9(aBilltextLbx_0, 34, byte_1AD4A3, 15);
  ServiceAudioTick_FE8BE(0, 34, (int)byte_1AD4A3, a1);
  LOBYTE(v4) = LoadLbxMessage_249F9(aBilltextLbx_0, 35, byte_1AD4B2, 15);
  ServiceAudioTick_FE8BE(0, 35, (int)byte_1AD4B2, a1);
  LOBYTE(v5) = LoadLbxMessage_249F9(aBilltextLbx_0, 36, byte_1AD4C1, 15);
  ServiceAudioTick_FE8BE(0, 36, (int)byte_1AD4C1, a1);
  v100 = -1;
  LOBYTE(v6) = LoadLbxMessage_249F9(aBilltextLbx_0, 37, byte_1AD4D0, 15);
  ServiceAudioTick_FE8BE(0, 37, (int)byte_1AD4D0, a1);
  v90 = -1;
  LOBYTE(v7) = LoadLbxMessage_249F9(aBilltextLbx_0, 38, byte_1AD4DF, 15);
  ServiceAudioTick_FE8BE(0, 38, (int)byte_1AD4DF, a1);
  LOBYTE(v8) = LoadLbxMessage_249F9(aBilltextLbx_0, 39, byte_1AD4EE, 15);
  ServiceAudioTick_FE8BE(0, 39, (int)byte_1AD4EE, a1);
  LOBYTE(v9) = LoadLbxMessage_249F9(aBilltextLbx_0, 40, byte_1AD4FD, 15);
  ServiceAudioTick_FE8BE(0, 40, (int)byte_1AD4FD, a1);
  LOBYTE(v10) = LoadLbxMessage_249F9(aBilltextLbx_0, 41, byte_1AD50C, 15);
  ServiceAudioTick_FE8BE(0, 41, (int)byte_1AD50C, a1);
  LOBYTE(v11) = LoadLbxMessage_249F9(aBilltextLbx_0, 42, byte_1AD51B, 15);
  ServiceAudioTick_FE8BE(0, 42, (int)byte_1AD51B, a1);
  LOBYTE(v12) = LoadLbxMessage_249F9(aBilltextLbx_0, 43, byte_1AD52A, 15);
  ServiceAudioTick_FE8BE(0, 43, (int)byte_1AD52A, a1);
  LOBYTE(v13) = LoadLbxMessage_249F9(aBilltextLbx_0, 44, byte_1AD539, 15);
  ServiceAudioTick_FE8BE(0, 44, (int)byte_1AD539, a1);
  LOBYTE(v14) = LoadLbxMessage_249F9(aBilltextLbx_0, 45, byte_1AD548, 15);
  ServiceAudioTick_FE8BE(0, 45, (int)byte_1AD548, a1);
  LOBYTE(v15) = LoadLbxMessage_249F9(aBilltextLbx_0, 46, byte_1AD557, 15);
  ServiceAudioTick_FE8BE(0, 46, (int)byte_1AD557, a1);
  LOBYTE(v16) = LoadLbxMessage_249F9(aBilltextLbx_0, 47, byte_1AD566, 15);
  ServiceAudioTick_FE8BE(0, 47, (int)byte_1AD566, a1);
  LOBYTE(v17) = LoadLbxMessage_249F9(aBilltextLbx_0, 48, byte_1AD575, 15);
  ServiceAudioTick_FE8BE(0, 48, (int)byte_1AD575, a1);
  LOBYTE(v18) = LoadLbxMessage_249F9(aBilltextLbx_0, 49, byte_1AD584, 15);
  ServiceAudioTick_FE8BE(0, 49, (int)byte_1AD584, a1);
  LOBYTE(v19) = LoadLbxMessage_249F9(aBilltextLbx_0, 50, byte_1AD404, 20);
  ServiceAudioTick_FE8BE(0, 50, (int)byte_1AD404, a1);
  LOBYTE(v20) = LoadLbxMessage_249F9(aBilltextLbx_0, 51, byte_1AD418, 20);
  ServiceAudioTick_FE8BE(0, 51, (int)byte_1AD418, a1);
  LOBYTE(v21) = LoadLbxMessage_249F9(aBilltextLbx_0, 52, byte_1AD440, 20);
  ServiceAudioTick_FE8BE(0, 52, (int)byte_1AD440, a1);
  LOBYTE(v22) = LoadLbxMessage_249F9(aBilltextLbx_0, 53, byte_1AD42C, 20);
  ServiceAudioTick_FE8BE(0, 53, (int)byte_1AD42C, a1);
  LOBYTE(v23) = LoadLbxMessage_249F9(aBilltextLbx_0, 57, byte_1AD472, 30);
  ServiceAudioTick_FE8BE(0, 57, (int)byte_1AD472, a1);
  LoadLbxMessage_249F9(aBilltextLbx_0, 58, byte_1AD454, 30);
  LOBYTE(v24) = LoadLbxMessage_249F9(aBilltextLbx_0, 59, byte_1AD2D4, 80);
  ServiceAudioTick_FE8BE(0, 59, (int)byte_1AD2D4, a1);
  LOBYTE(v25) = LoadLbxMessage_249F9(aBilltextLbx_0, 60, byte_1AD284, 80);
  ServiceAudioTick_FE8BE(0, 60, (int)byte_1AD284, a1);
  LOBYTE(v26) = LoadLbxMessage_249F9(aBilltextLbx_0, 76, byte_1AD3A0, 100);
  ServiceAudioTick_FE8BE(0, 76, (int)byte_1AD3A0, a1);
  LOBYTE(v27) = LoadLbxMessage_249F9(aBilltextLbx_0, 77, byte_1AD334, 100);
  ServiceAudioTick_FE8BE(0, 77, (int)byte_1AD334, a1);
  v28 = (int)byte_1AD20C;
  v29 = 26;
  LOBYTE(v30) = LoadLbxMessage_249F9(aBilltex2Lbx_0, 26, byte_1AD20C, 120);
  ServiceAudioTick_FE8BE(0, 26, (int)byte_1AD20C, a1);
  FadeOut_C5BB9();
  while ( 1 )
  {
    while ( 1 )
    {
LABEL_88:
      word_19994C = 0;
      ServiceAudioTick_FE8BE(v31, v29, v28, a1);
      curPlayerPtr_192BD8 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
      dword_1AD330 = (int)v76;
      dword_1AD398 = (int)v82;
      dword_1AD39C = (int)v78;
      ServiceAudioTick_FE8BE((int)v78, 25, v28, a1);
      sub_103AA2();
      ClearFields_11C2F0();
      SetPageOff_124D41();
      sub_124C08();
      ServiceAudioTick_FE8BE(0, 25, v28, a1);
      v66 = GetPictureBufferSize_12DAA4(187, 25);
      v67 = (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, v66);
      v68 = CreateBlankPicture_12D8F5(187, 25, (int)v67);
      ServiceAudioTick_FE8BE(v68, 25, (int)v67, a1);
      v69 = mainPool_192ED4;
      v70 = (int16_t *)LbxReloadNext_126B42((int)aRacesLbx, 0, mainPool_192ED4);
      ServiceAudioTick_FE8BE((int)v70, 1, v69, v70);
      v71 = mainPool_192ED4;
      dword_1AD32C = (int)LbxReloadNext_126B42((int)aRacesLbx, 1, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1AD32C, 4, v71, v70);
      v72 = mainPool_192ED4;
      dword_1AD328 = (int)LbxReloadNext_126B42((int)aRacesLbx, 4, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1AD328, 4, v72, v70);
      switch ( language_199CAE )
      {
        case 0:
        case 3:
          v32 = 5;
          break;
        case 1:
          v32 = 61;
          break;
        case 2:
          v32 = 62;
          break;
        case 4:
          v32 = 63;
          break;
        default:
          v32 = 5;
          break;
      }
      v33 = mainPool_192ED4;
      v85 = (int16_t *)LbxReloadNext_126B42((int)aRacesLbx, v32, mainPool_192ED4);
      ServiceAudioTick_FE8BE((int)v85, v32, v33, v70);
      v34 = mainPool_192ED4;
      dword_1AD324 = (int)LbxReloadNext_126B42((int)aRacesLbx, 59, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1AD324, 59, v34, v70);
      sub_24E96(dword_1AD328);
      v35 = sub_102597(0, 0);
      ServiceAudioTick_FE8BE(v35, 0, v34, v70);
      sub_10BA3D((int)v76, (int)v82);
      ServiceAudioTick_FE8BE(0, (int)v82, v34, v70);
      v78[0] = word_184099;
      v78[1] = word_18409B;
      v78[6] = 0;
      v78[2] = word_18409D;
      v78[8] = 0;
      v78[3] = word_18409F;
      v79 = 0;
      v78[4] = word_1840A1;
      v80 = v67;
      v81 = off_1840A3;
      LOWORD(v37) = sub_10CDD8(v78);
      ServiceAudioTick_FE8BE(0, 0, 639, v70);
      Fill_128C32(0, 0, 639, 479, 0);
      v38 = FlicDraw_12A478(0, 0, (int)v70);
      ServiceAudioTick_FE8BE(v38, 0, (int)v70, v70);
      if ( GetFadeStart_C5BB0() > 0 )
        ResetPaletteDarkness_102CDF();
      sub_131B34();
      ServiceAudioTick_FE8BE(0, 177, (int)v70, v70);
      SetFontEffectColors_120DED(177, 177);
      sub_10BDED((int)v76);
      ServiceAudioTick_FE8BE(0, 177, (int)v70, v70);
      sub_10BFBD((int)v76);
      ServiceAudioTick_FE8BE(0, 0, (int)v70, v70);
      sub_10248B(0, 0);
      v42 = LoadRacesScreenGraphics_10BD50((int)v76);
      ServiceAudioTick_FE8BE((int)v42, 0, (int)v70, v70);
      CopyOffToBack_124DEC();
      v43 = sub_10C4E9((int)&v94, &v93, &v86, &v92, &v91, &v98, &v95, &v89, &v88);
      v44 = v43;
      v87 = v43;
      ServiceAudioTick_FE8BE(v43, (int)&v93, (int)&v86, v70);
      v47 = sub_10C670((int)v76, v44);
      v28 = 639;
      v45 = 479;
      v97 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
      v46 = AssignAutoFunction_1191CA((int)DrawRacesScreen_10C8E0, 2);
      ServiceAudioTick_FE8BE(v46, 2, 639, v70);
      DrawRacesScreen_10C8E0();
      ServiceAudioTick_FE8BE(v47, 2, 639, v70);
      v29 = 255;
      a1 = 0;
      v48 = ClearPaletteChanged_131922(0, 255);
      TogglePagesWithAudio_1077D(v48, 255, 639, 0);
      FadeIn_C5C44();
      byte_1AD594 = 0;
      byte_1AD595 = 0;
LABEL_10:
      v31 = GetInput_1171AB(v31, v29, v28, v45);
      v49 = v31;
      if ( !word_19994C )
        break;
      if ( byte_1AD594 )
        sub_10CCC5((int)a1);
      v31 = sub_10C88D(v76);
    }
    if ( (v31 & 0x8000u) != 0 )
      v49 = -v31;
    if ( !(_WORD)v49 )
    {
      MarkTime_12C2A0();
      DrawRacesScreen_10C8E0();
      TogglePagesWithAudio_1077D(0, v29, v28, a1);
      v31 = ReleaseTime_12C2C6(2);
      goto LABEL_38;
    }
    if ( (_WORD)v49 == v94 )
      goto LABEL_38;
    if ( (int16_t)v49 <= (int16_t)v87 )
    {
      if ( byte_1AD594 )
      {
        sub_10CCC5((int)a1);
        if ( a1 != (int16_t *)v82 )
          v76[42 * (int16_t)v100 + 22] = v90;
        if ( !*(_WORD *)(dword_1AD39C + 12) )
          byte_1AD594 = 0;
      }
      if ( !byte_1AD595 )
      {
        if ( (_WORD)v49 == v98 )
        {
          v86 = 0;
          v91 = 0;
          goto LABEL_32;
        }
        if ( (_WORD)v49 != v92 )
        {
          if ( (_WORD)v49 == v93 )
          {
            v91 = 0;
            goto LABEL_31;
          }
          if ( (_WORD)v49 == v89 )
          {
            v91 = 0;
            v95 = 0;
            v86 = 0;
          }
          goto LABEL_37;
        }
        if ( (stars_19306C[0].name[14] & 4) == 0 )
        {
          v86 = 0;
LABEL_31:
          v95 = 0;
LABEL_32:
          v88 = 0;
LABEL_37:
          sub_1172FC();
          sub_11E718();
          sub_1172D4();
          sub_117493();
          CopyOffToBack_124DEC();
          sub_10C7F6((int)v76, v87);
          v45 = 479;
          v28 = 639;
          v29 = 0;
          v97 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
          v99 = v49;
          LOWORD(v31) = PictureToMouseSimple_C0A5F(v85);
          byte_1AD595 = 1;
          goto LABEL_38;
        }
      }
      v51 = v87;
      v45 = 479;
      sub_24E96(dword_1AD328);
      v86 = 0;
      v91 = 0;
      v95 = 0;
      v88 = 0;
      v31 = sub_10C670((int)v76, v51);
      v28 = 639;
      v29 = 0;
      v99 = 0;
      v31 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
      byte_1AD595 = 0;
      v97 = v31;
LABEL_38:
      if ( (_WORD)v49 == v94 )
      {
        if ( byte_1AD594 )
        {
          sub_10CCC5((int)a1);
          if ( a1 != (int16_t *)v82 )
            v76[42 * (int16_t)v100 + 22] = v90;
        }
        sub_10C88D(v76);
        FadeOut_C5BB9();
        SetAutoFunction_107BA(&v83);
        DeactivateHelpList_1196F7();
        ResetMouseCursor_C0AF4();
        MarkPaletteChanged_1318D4(0, 255);
        RestorePalette_1319A3();
        ResetPaletteDarkness_102CDF();
        sub_1172FC();
        currentScreen_199A08 = 0;
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10BDE7 je epilog funkce */
      }
      goto LABEL_10;
    }
    if ( !byte_1AD595 )
    {
      v86 = 0;
      v91 = 0;
      v95 = 0;
      v88 = 0;
      v73 = sub_10CBDF(v49, (int16_t *)&v96);
      v45 = v73;
      if ( byte_1AD594 )
      {
        if ( !v73 )
        {
          v73 = (int)a1;
          if ( a1 != (int16_t *)v82 )
          {
            v45 = 84 * (int16_t)v100;
            *(int16_t *)((char *)&v76[22] + v45) = v90;
          }
        }
        sub_10CCC5(v73);
        if ( !*(_WORD *)(dword_1AD39C + 12) )
        {
          byte_1AD594 = 0;
          a1 = 0;
        }
      }
      else if ( v73 && *(_WORD *)(v73 + 12) )
      {
        v28 = (uint16_t)word_1AD492;
        v74 = (int16_t *)dword_1AD32C;
        sub_10CEBE(v73, dword_1AD39C, word_1AD492);
        sub_10CC4D(v74);
        v100 = v96;
        v75 = 84 * (int16_t)v96;
        byte_1AD594 = 1;
        LOWORD(v75) = *(int16_t *)((char *)&v76[22] + v75);
        a1 = (int16_t *)v45;
        v90 = v75;
      }
      v31 = dword_1AD330;
      v29 = dword_1AD330 + 84 * word_199934;
      while ( v31 != v29 )
      {
        if ( !*(_WORD *)(v31 + 44) )
          *(_WORD *)(v31 + 44) = 3;
        v31 += 84;
      }
      goto LABEL_38;
    }
    if ( (_WORD)v49 == (_WORD)v97 )
      goto LABEL_88;
    v100 = v49 - v87 - 1;
    v29 = (int)&v76[42 * (int16_t)v100];
    v31 = v99;
    v84 = v29;
    if ( (_WORD)v99 == v98 )
    {
      v31 = curPlayerPtr_192BD8;
      LOBYTE(v29) = 1 << *(_BYTE *)(v29 + 2);
      *(_BYTE *)(curPlayerPtr_192BD8 + 3680) ^= v29;
      goto LABEL_88;
    }
    if ( (_WORD)v99 == v92 )
    {
      sub_24E96(dword_1AD328);
      FadeOut_C5BB9();
      sub_10C88D(v76);
      v52 = DrawRaceRelations_10A6C0(*(_WORD *)(v29 + 2), v28, (char *)a1);
      ServiceAudioTick_FE8BE(v52, v29, v28, a1);
      goto LABEL_88;
    }
    if ( (_WORD)v99 == v89 )
    {
      sub_10C88D(v76);
      v31 = *(int16_t *)(v29 + 2);
      v29 = curPlayerPtr_192BD8;
      if ( *(char *)(curPlayerPtr_192BD8 + v31 + 1575) < 4 )
      {
        v53 = v84;
        v28 = 120;
        strcpy(v77, byte_1AD20C);
        a1 = (int16_t *)v77;
        v29 = *(int16_t *)(v53 + 2);
        DecodeMsgPlayer_24D30(v77, v29, v28);   /* wave 182: 0x10B571 */
        v31 = ConfirmDialog_77658((int)v77);   /* wave 182: YES/NO answer was dropped */
        if ( (_WORD)v31 == 1 )
        {
          v29 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
          v31 = *(int16_t *)(v84 + 2);
          *(_BYTE *)(v29 + v31 + 2199) = 0;
        }
      }
    }
    else
    {
      if ( (_WORD)v99 != v93 )
        goto LABEL_88;
      sub_10C88D(v76);
      v29 = (uint8_t*)players_197F98;
      LOBYTE(v29) = ~(1 << *(_BYTE *)(v84 + 2));
      players_197F98[currentPlayer_19999C].unknown3680[0] &= v29;
      if ( gameMode_199F3A != 2 && gameMode_199F3A != 3 )
      {
        DiplomacyScreen_16C4E(*(_WORD *)(v84 + 2), a1);
        goto LABEL_88;
      }
      v29 = (uint8_t*)players_197F98;
      if ( players_197F98[*(int16_t *)(v84 + 2)].objective == 100 )
      {
        v102 = 0;
        v101 = 0;
        v58 = *(_BYTE *)(v84 + 2);
        byte_1AD593 = 1;
        v59 = sub_FA3F6(v58);   /* 10B71C - sub_FA521 gets its ah */
        while ( !v102 && !sub_FA521(SBYTE1(v59)) && !v101 && !sub_FA5A3(*(int16_t *)(v84 + 2)) )
        {
          MarkTime_12C2A0();
          ClearFields_11C2F0();
          v28 = 639;
          v29 = 0;
          v60 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
          if ( (uint16_t)GetInput_1171AB(v60, 0, 639, 479) && sub_FA54B() )
            v101 = 1;
          if ( sub_FA5B9() )
            byte_1AD593 = 2;
          if ( sub_FA79B() )
            v102 = 1;
          DrawRacesScreen_10C8E0();
          v62 = TogglePagesWithAudio_1077D(0, 0, 639, a1);
          ServiceAudioTick_FE8BE(v62, 0, 639, a1);
          v59 = ReleaseTime_12C2C6(2);
        }
        v63 = *(int16_t *)(v84 + 2);
        byte_1AD593 = 0;
        if ( sub_FA5A3(v63) )
        {
          v28 = (int)v77;
          v29 = 55;
          goto LABEL_86;
        }
        if ( v102 )
        {
          v28 = (int)v77;
          v29 = 56;
LABEL_86:
          LoadLbxMessage_249F9(aBilltextLbx_0, v29, v77, 80);
          ShowMessage_77423((int)v77);
        }
        else
        {
          if ( !sub_FA521(0) )   /* wave 184: 10B905 movzx eax, al cleared ah */
          {
            LOBYTE(v31) = sub_FA556();
            goto LABEL_88;
          }
          DiplomacyScreen_16C4E(*(_WORD *)(v84 + 2), a1);
        }
        sub_FA5AA();
        goto LABEL_88;
      }
      v103 = 0;
      v54 = *(_BYTE *)(v84 + 2);
      byte_1AD593 = 1;
      sub_FA270(v54);
      while ( !sub_FA2A9() && !v103 && !sub_FA3DC() )
      {
        MarkTime_12C2A0();
        ClearFields_11C2F0();
        v28 = 639;
        v29 = 0;
        v55 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
        if ( (uint16_t)GetInput_1171AB(v55, 0, 639, 479) )
          v103 = 1;
        DrawRacesScreen_10C8E0();
        v57 = TogglePagesWithAudio_1077D(0, 0, 639, a1);
        ServiceAudioTick_FE8BE(v57, 0, 639, a1);
        ReleaseTime_12C2C6(2);
      }
      byte_1AD593 = 0;
      if ( v103 )
      {
        sub_FA38F();
        while ( 1 )
        {
          LOBYTE(v31) = sub_FA3D1();
          if ( (_BYTE)v31 )
            break;
          ServiceAudioTick_FE8BE(v31, v29, v28, a1);
        }
      }
      else if ( sub_FA3DC() )
      {
        v28 = (int)v77;
        v29 = 27;
        LoadLbxMessage_249F9(aBilltex2Lbx_0, 27, v77, 80);
        LOWORD(v31) = ShowMessage_77423((int)v77);
      }
      else
      {
        DiplomacyScreen_16C4E(*(_WORD *)(v84 + 2), a1);
        LOBYTE(v31) = sub_FA2C5();
      }
    }
  }
}
// 184099: using guessed type int16_t word_184099;
// 18409B: using guessed type int16_t word_18409B;
// 18409D: using guessed type int16_t word_18409D;
// 18409F: using guessed type int16_t word_18409F;
// 1840A1: using guessed type int16_t word_1840A1;
// 1840A3: using guessed type int (*off_1840A3)();
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199CAE: using guessed type char language_199CAE;
// 199F3A: using guessed type char gameMode_199F3A;
// 1AD324: using guessed type int dword_1AD324;
// 1AD328: using guessed type int dword_1AD328;
// 1AD32C: using guessed type int dword_1AD32C;
// 1AD330: using guessed type int dword_1AD330;
// 1AD398: using guessed type int dword_1AD398;
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;
// 1AD593: using guessed type char byte_1AD593;
// 1AD594: using guessed type char byte_1AD594;
// 1AD595: using guessed type char byte_1AD595;


//----- (0010BA3D) --------------------------------------------------------
void sub_10BA3D(int a1, int a2)
{
  int v2; // ecx
  int v4; // esi
  int v5; // edx
  int v6; // eax
  int v7; // ebx
  int16_t v8; // ax
  char *v9; // eax
  _DWORD *v10; // eax
  int v11; // ebx
  _DWORD *v12; // eax
  int v13; // ebx
  int16_t v14; // ax
  _DWORD *v15; // [esp+0h] [ebp-38h]
  _DWORD *v16; // [esp+8h] [ebp-30h]
  _DWORD *v17; // [esp+Ch] [ebp-2Ch]
  int16_t v18; // [esp+18h] [ebp-20h]
  int16_t v19; // [esp+1Ch] [ebp-1Ch]
  int16_t v20; // [esp+20h] [ebp-18h]
  uint16_t v21; // [esp+24h] [ebp-14h]
  int16_t v22; // [esp+28h] [ebp-10h]
  int16_t v23; // [esp+2Ch] [ebp-Ch]
  int16_t v24; // [esp+30h] [ebp-8h]
  uint16_t v25; // [esp+34h] [ebp-4h]

  v2 = a1;
  memset(a1, 0, 588);
  v25 = 0;
  v22 = 24;
  v23 = 17;
  v17 = LbxReloadNext_126B42(
          (int)aRacesLbx,
          (int16_t)(players_197F98[currentPlayer_19999C].picture + 46),
          mainPool_192ED4);
  v19 = 10;
  v16 = LbxReloadNext_126B42((int)aRacesLbx, 2, mainPool_192ED4);
  v4 = v2 + 12;
  v15 = LbxReloadNext_126B42((int)aRacesLbx, 31, mainPool_192ED4);
  while ( 1 )
  {
    v5 = word_199934;
    *(_DWORD *)(v2 + 64) = v16;
    if ( v25 < v5 )
    {
      v6 = (uint8_t)byte_199BA3[v25];
      v18 = (uint8_t)byte_199BA3[v25];
      v7 = (uint8_t*)players_197F98 + 3753 * v6;
      v21 = 0;
      v20 = *(char *)(curPlayerPtr_192BD8 + v6 + 1559) + 100;
      while ( v20 > (uint8_t)byte_183F7E[v21] )
        ++v21;
      *(_DWORD *)(v2 + 50) = (char *)&unk_1AD494 + 15 * v21;
      v8 = (uint8_t)byte_183F64[(int16_t)(v20 - (__CFSHL__(v20 >> 15, 3) + 8 * (v20 >> 15))) >> 3];
      *(_DWORD *)(v2 + 4) = v7;
      *(_WORD *)v2 = v25;
      *(_WORD *)(v2 + 2) = v18;
      *(_DWORD *)(v2 + 56) = v7 + 1;
      *(_WORD *)(v2 + 8) = *(uint8_t *)(v7 + 37);
      *(_WORD *)(v2 + 46) = v8 + word_18400F[2 * v25] - 6;
      *(_DWORD *)(v2 + 68) = v15;
      if ( *(_BYTE *)(v7 + 36) )
      {
        *(_BYTE *)(v2 + 11) = 1;
      }
      else
      {
        v24 = sub_102711(v18);
        *(_WORD *)(v2 + 44) = sub_102739(v18) + 1;
        v9 = (char *)&unk_183F8F + 14 * v25;
        *(_WORD *)v4 = *(_WORD *)v9;
        *(_WORD *)(v4 + 2) = *((_WORD *)v9 + 1);
        *(_WORD *)(v4 + 4) = *((_WORD *)v9 + 2);
        *(_WORD *)(v4 + 6) = *((_WORD *)v9 + 3);
        *(_WORD *)(v4 + 8) = *((_WORD *)v9 + 4);
        *(_DWORD *)(v4 + 28) = *(_DWORD *)(v9 + 10);
        *(_WORD *)(v4 + 12) = v24;
        if ( v17 )
          *(_WORD *)(v4 + 16) = *(_WORD *)v17;
        else
          *(_WORD *)(v4 + 16) = 0;
        *(_DWORD *)(v4 + 20) = v17;
        *(_DWORD *)(v4 + 24) = 0;
        sub_10CDD8((_WORD *)v4);
        v10 = LbxReloadNext_126B42((int)aRacesLbx, v19, mainPool_192ED4);
        v11 = mainPool_192ED4;
        *(_DWORD *)(v2 + 72) = v10;
        v12 = LbxReloadNext_126B42((int)aRacesLbx, v23, v11);
        v13 = mainPool_192ED4;
        *(_DWORD *)(v2 + 76) = v12;
        *(_DWORD *)(v2 + 80) = LbxReloadNext_126B42((int)aRacesLbx, v22, v13);
      }
      *(_DWORD *)(v2 + 60) = LbxReloadNext_126B42((int)aRacesLbx, (int16_t)(*(_WORD *)(v2 + 8) + 32), mainPool_192ED4);
    }
    else
    {
      *(_BYTE *)(v2 + 10) = 1;
    }
    ++v22;
    ++v23;
    ++v19;
    ++v25;
    v4 += 84;
    v2 += 84;
    if ( v25 >= 7u )
    {
      v14 = sub_10275F();   /* vlna 130: asm 0x10BD1A `mov edx, eax` */
      *(_WORD *)a2 = word_18408B;
      *(_WORD *)(a2 + 2) = word_18408D;
      *(_WORD *)(a2 + 4) = word_18408F;
      *(_WORD *)(a2 + 6) = word_184091;
      *(_WORD *)(a2 + 8) = word_184093;
      *(_DWORD *)(a2 + 28) = dword_184095;
      *(_WORD *)(a2 + 12) = v14;
      if ( v17 )
        *(_WORD *)(a2 + 16) = *(_WORD *)v17;
      else
        *(_WORD *)(a2 + 16) = 0;
      *(_DWORD *)(a2 + 20) = v17;
      *(_DWORD *)(a2 + 24) = 0;
      sub_10CDD8((_WORD *)a2);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10C887 je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 18400F: using guessed type int16_t word_18400F[13];
// 18408B: using guessed type int16_t word_18408B;
// 18408D: using guessed type int16_t word_18408D;
// 18408F: using guessed type int16_t word_18408F;
// 184091: using guessed type int16_t word_184091;
// 184093: using guessed type int16_t word_184093;
// 184095: using guessed type int dword_184095;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010BD50) --------------------------------------------------------
_DWORD *LoadRacesScreenGraphics_10BD50(int a1)
{
  uint16_t v2; // di
  int v3; // ebx
  int v4; // edx
  _DWORD *v6; // [esp+0h] [ebp-4h]

  MarkBlock_1112EC(mainPool_192ED4, 3);
  v2 = 0;
  v6 = LbxReloadNext_126B42((int)aRacesLbx, 3, mainPool_192ED4);
  do
  {
    if ( v2 >= word_199934 )
    {
      v3 = *(_DWORD *)(a1 + 64);
      v4 = (int16_t)(word_18400F[2 * v2] + 75);
    }
    else
    {
      FlicDraw_12A478(word_18400D[2 * v2], word_18400F[2 * v2], (int)v6);
      v3 = *(_DWORD *)(a1 + 64);
      v4 = *(int16_t *)(a1 + 46);
    }
    FlicDraw_12A478(word_184029[v2++], v4, v3);
    a1 += 84;
  }
  while ( v2 != 7 );
  return ReleaseBlock_1113CC(mainPool_192ED4, v4);
}
// 18400D: using guessed type int16_t word_18400D[];
// 18400F: using guessed type int16_t word_18400F[13];
// 184029: using guessed type int16_t word_184029[7];
// 192ED4: using guessed type int mainPool_192ED4;
// 199934: using guessed type int16_t word_199934;


//----- (0010BDED) --------------------------------------------------------
void sub_10BDED(int a1)
{
  int v2; // esi
  char v3; // bl
  uint16_t i; // [esp+0h] [ebp-4h]

  for ( i = 0; i < word_199934; ++i )
  {
    FlicDraw_12A478(word_183FF1[2 * i], word_183FF3[2 * i], *(_DWORD *)(a1 + 60));
    if ( *(_BYTE *)(a1 + 11) )
      FlicDraw_12A478(word_183FF1[2 * i], word_183FF3[2 * i], *(_DWORD *)(a1 + 68));
    v2 = 2 * i;
    DrawFrame_1297C3(
      word_183FF1[v2],
      word_183FF3[v2],
      76,
      88,
      1,
      (uint8_t)byte_1840B7[players_197F98[*(int16_t *)(a1 + 2)].color]);
    DrawFrame_1297C3(
      word_183FF1[v2] + 1,
      word_183FF3[v2] + 1,
      74,
      86,
      1,
      (uint8_t)byte_1840BF[players_197F98[*(int16_t *)(a1 + 2)].color]);
    PutPixel_12972D(
      word_183FF1[v2],
      word_183FF3[v2],
      byte_1840C7[players_197F98[*(int16_t *)(a1 + 2)].color]);
    PutPixel_12972D(
      word_183FF1[v2] + 75,
      word_183FF3[v2],
      byte_1840C7[players_197F98[*(int16_t *)(a1 + 2)].color]);
    PutPixel_12972D(
      word_183FF1[v2],
      word_183FF3[v2] + 87,
      byte_1840C7[players_197F98[*(int16_t *)(a1 + 2)].color]);
    v3 = byte_1840C7[players_197F98[*(int16_t *)(a1 + 2)].color];
    a1 += 84;
    PutPixel_12972D(word_183FF1[v2] + 75, word_183FF3[v2] + 87, v3);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10BDE6 je epilog funkce */
}
// 183FF1: using guessed type int16_t word_183FF1[];
// 183FF3: using guessed type int16_t word_183FF3[13];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;


//----- (0010BFBD) --------------------------------------------------------
void sub_10BFBD(int a1)
{
  int v1; // ecx
  int16_t v2; // ax
  int v3; // edx
  int v4; // edx
  char *v5; // esi
  char *v6; // edi
  int v7; // edx
  int v8; // eax
  char *v9; // edi
  char *v10; // edi
  int v11; // edx
  char *v12; // edi
  char *v13; // edi
  int v14; // [esp+0h] [ebp-4Eh] BYREF
  char v15[200]; // [esp+4h] [ebp-4Ah] BYREF
  char v16[64]; // [esp+CCh] [ebp+7Eh] BYREF
  char v17[4]; // [esp+10Ch] [ebp+BEh] BYREF
  int16_t v18; // [esp+110h] [ebp+C2h] BYREF
  int v19; // [esp+114h] [ebp+C6h]
  int v20; // [esp+118h] [ebp+CAh]
  int v21; // [esp+11Ch] [ebp+CEh]
  int16_t v22; // [esp+120h] [ebp+D2h] BYREF

  /* PORT (vlna 122): asm ma `enter 120h, 0` a hned za nim `push eax`, tedy
     REGISTROVY ARGUMENT SPILLNUTY do var_124 - a to je prave `v14`. IDA to
     zahodila (`variable 'a1' is possibly undefined`) a `v14` se cetla
     neinicializovana uz na prvnim radku smycky (`*(_BYTE *)(v14 + 10)`).
     Slot se pouziva jako ukazatel na zaznam rasy a posouva se o 84 B
     (`v14 += 84`), takze `a1` sam nestaci - v tele funkce se prepisuje jako
     pracovni promenna. */
  v14 = a1;
  v20 = 0;
  while ( 1 )
  {
    LOWORD(a1) = word_184037[2 * (uint16_t)v20];
    v19 = a1;
    LOWORD(a1) = word_184039[2 * (uint16_t)v20];
    v21 = a1;
    if ( *(_BYTE *)(v14 + 10)
      || IsPlayerOmniscient_79E06(currentPlayer_19999C) && !*(_BYTE *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + *(int16_t *)(v14 + 2) + 1412) )
    {
      SetFontStyle_120BB5(4, (int)&unk_1840A7);
      v1 = (uint16_t)v20;
      PrintCentered_1210FD(v19 + 91, v21 + 10, (int)&unk_1AD418);
      a1 = word_199934;
      if ( v1 < word_199934 )
      {
        a1 = currentPlayer_19999C;
        if ( IsPlayerOmniscient_79E06(currentPlayer_19999C) )
        {
          a1 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
          if ( !*(_BYTE *)(*(int16_t *)(v14 + 2) + a1 + 1412) )
          {
            SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
            PrintShrinkToFitAlign2_102FA8(word_183FF1[2 * (uint16_t)v20], (int16_t)(word_183FF3[2 * (uint16_t)v20] + 76), *(_DWORD *)(v14 + 56), 76);   /* vlna 130: asm 0x10C0F8 */
          }
        }
      }
      goto LABEL_54;
    }
    SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
    PrintShrinkToFitAlign2_102FA8(word_183FF1[2 * (uint16_t)v20], (int16_t)(word_183FF3[2 * (uint16_t)v20] + 76), *(_DWORD *)(v14 + 56), 76);   /* vlna 130: asm 0x10C139 */
    HIWORD(a1) = HIWORD(v14);
    if ( *(_BYTE *)(v14 + 11) )
      goto LABEL_54;
    v2 = *(char *)(*(int16_t *)(v14 + 2) + curPlayerPtr_192BD8 + 1575);
    v15[0] = byte_17A356;
    if ( v2 > 0 )
    {
      if ( v2 >= 6 )
        v2 = 5;
      strcpy(v15, (char *)dword_199150[v2]);
      strupr(v15);
    }
    v3 = *(int16_t *)(v14 + 2);
    if ( *(_BYTE *)(v3 + curPlayerPtr_192BD8 + 1591) )
    {
      v4 = *(int16_t *)(curPlayerPtr_192BD8 + 2 * v3 + 1478);
      switch ( language_199CAE )
      {
        case 0:
        case 2:
        case 3:
          if ( v4 < 0 )
            goto LABEL_17;
          goto LABEL_24;
        case 1:
          if ( v4 < 0 )
            v5 = aMc_0;
          else
            v5 = aFp_1;
          break;
        case 4:
          if ( v4 < 0 )
LABEL_17:
            v5 = aBc_0;
          else
            v5 = aPr_1;
          break;
        default:
          if ( v4 < 0 )
            v5 = aBc_0;
          else
LABEL_24:
            v5 = aRp_0;
          break;
      }
      strcpy(v17, v5);
      sprintf(v16, "\r%s%i%s", byte_1AD472, v4, v17);
      v6 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
      do
        ++v6;
      while ( *v6 );
      strcpy(v6, v16);
    }
    v7 = *(int16_t *)(v14 + 2);
    if ( *(_BYTE *)(v7 + curPlayerPtr_192BD8 + 1583) )
    {
      v8 = curPlayerPtr_192BD8 + 2 * v7;
      if ( language_199CAE == 1 )
        sprintf(v16, "\r%s%iMC", &unk_1AD454, *(int16_t *)(v8 + 1444));
      else
        sprintf(v16, "\r%s%iBC", &unk_1AD454, *(int16_t *)(v8 + 1444));
      v9 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
      do
        ++v9;
      while ( *v9 );
      strcpy(v9, v16);
    }
    if ( *(_WORD *)(curPlayerPtr_192BD8 + 2 * *(int16_t *)(v14 + 2) + 1599) )
      break;
    if ( *(_WORD *)((uint8_t*)players_197F98 + 3753 * *(int16_t *)(v14 + 2) + 2 * currentPlayer_19999C + 1599) )
    {
      v12 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
      do
        ++v12;
      while ( *v12 );
      strcpy(v12, (char *)&off_17A37E);
      strcpy(v16, byte_1AD284);
      if ( *(_WORD *)(3753 * *(int16_t *)(v14 + 2) + (uint8_t*)players_197F98 + 2 * currentPlayer_19999C + 1599) == 1 )
        v11 = 5;
      else
        v11 = 10;
      goto LABEL_48;
    }
LABEL_51:
    if ( !strlen(v15) )
      strcpy(v15, (char *)dword_199150[0]);
    SetFontStyle_120BB5(2, (int)&unk_1840A7);
    /* vlna 122: asm loc_10C405 - eax=var_10(=v19), edx=var_8(=v21), ebx=0B6h, ecx=2Bh.
       Bez nich se s sirkou 0 nekreslilo nic - odtud chybejici "NO CONTACT" na RACES. */
    a1 = sub_1031C6((int16_t)v19, (int16_t)v21, 182, 43, (int)v15, 2);
LABEL_54:
    ++v20;
    v14 += 84;
    if ( (uint16_t)v20 >= 7u )
    {
      SetFontStyle_120BB5(3, (int)&unk_1840A7);
      sub_100A83((_BYTE *)curPlayerPtr_192BD8, &v22, &v18);
      sprintf(v16, "%s%hi%%", byte_1AD440, v22);
      PrintShrinkToFitAlign2_102FA8(417, 372, (int)v16, 98);   /* vlna 130: asm 0x10C4A4 */
      sprintf(v16, "%s%hi%%", byte_1AD42C, v18);
      PrintShrinkToFitAlign2_102FA8(519, 372, (int)v16, 97);   /* vlna 130: asm 0x10C4D9 */
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10B49B je epilog funkce */
    }
  }
  v10 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
  do
    ++v10;
  while ( *v10 );
  strcpy(v10, (char *)&off_17A37E);
  strcpy(v16, byte_1AD2D4);
  if ( *(_WORD *)(curPlayerPtr_192BD8 + 2 * *(int16_t *)(v14 + 2) + 1599) == 1 )
    v11 = 5;
  else
    v11 = 10;
LABEL_48:
  DecodeMsgNum_24E08(v16, v11, 64);
  v13 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
  do
    ++v13;
  while ( *v13 );
  strcpy(v13, v16);
  goto LABEL_51;
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 13EE59: using guessed type int strupr(_DWORD);
// 17A356: using guessed type char byte_17A356;
// 17A37E: using guessed type _UNKNOWN *off_17A37E;
// 184037: using guessed type int16_t word_184037[];
// 184039: using guessed type int16_t word_184039[13];
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199150: using guessed type int dword_199150[];
// 199934: using guessed type int16_t word_199934;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CAE: using guessed type char language_199CAE;


//----- (0010C4E9) --------------------------------------------------------
int sub_10C4E9(
        int a1,
        _WORD *a2,
        _WORD *a3,
        _WORD *a4,
        _WORD *a5,
        _WORD *a6,
        _WORD *a7,
        _WORD *a8,
        _WORD *a9)
{
  _WORD *v9; // eax
  _WORD *v10; // eax
  _WORD *v11; // eax
  int16_t v12; // ax
  int v13; // ebx
  _WORD *v14; // eax
  int16_t v15; // ax
  int v16; // ebx
  _WORD *v17; // eax
  int v18 = 0; // eax
  _WORD *v20; // [esp+0h] [ebp-8h]

  v20 = a1;   /* wave 181: v20 saved by the prologue (push eax) */
  /* PORT (vlna 122): dalsi spillnuty registrovy argument - asm ma
     `enter 4, 0` + `push eax`, takze var_8 je prvni registrovy argument.
     `mov ebx, [ebp+var_8] / mov [ebx], ax` = zapis navratove hodnoty pres
     nej. IDA nechala `v20` neinicializovanou a zapis do ni hru shodil. */
  v20 = (_WORD *)(intptr_t)a1;
  ClearFields_11C2F0();
  v9 = LbxReloadNext_126B42((int)aRacesLbx, 9, mainPool_192ED4);
  *v20 = (uint16_t)AddButtonField_1151B0(535, 433, (int)&byte_17A356, v9, (_BYTE *)&off_17A37E + 2, 40);
  *a3 = 0;
  *a5 = 0;
  *a7 = 0;
  *a9 = 0;
  if ( word_199934 <= 0 )
  {
    *a6 = 0;
    *a4 = 0;
    *a2 = 0;
    *a8 = 0;
  }
  else
  {
    v10 = LbxReloadNext_126B42((int)aRacesLbx, 6, mainPool_192ED4);
    *a6 = AddToggleButtonField_11523B(429, 444, (int)&byte_17A356, v10, (int)a7, byte_17A382, 40);
    v11 = LbxReloadNext_126B42((int)aRacesLbx, 7, mainPool_192ED4);
    v12 = Hook150_1E4C28(429, 423, (int)&byte_17A356, v11, (int)a5, aRad, 40);   /* 1.50 10C5CD */
    v13 = mainPool_192ED4;
    *a4 = v12;
    v14 = LbxReloadNext_126B42((int)aRacesLbx, 8, v13);
    v15 = AddToggleButtonField_11523B(334, 423, (int)&byte_17A356, v14, (int)a3, &aRad[1], 40);
    v16 = mainPool_192ED4;
    *a2 = v15;
    v17 = LbxReloadNext_126B42((int)aRacesLbx, 60, v16);
    *a8 = AddToggleButtonField_11523B(334, 444, (int)&byte_17A356, v17, (int)a9, &aRad[2], 40);
  }
  LOWORD(v18) = GetFieldCount_113E65();
  return v18 - 1;
}
// 17A356: using guessed type char byte_17A356;
// 17A37E: using guessed type _UNKNOWN *off_17A37E;
// 17A382: using guessed type _BYTE byte_17A382[2];
// 17A384: using guessed type wchar_t aRad[4];
// 192ED4: using guessed type int mainPool_192ED4;
// 199934: using guessed type int16_t word_199934;


//----- (0010C670) --------------------------------------------------------
char sub_10C670(int a1, int a2)
{
  int v3; // esi
  int16_t v4; // [esp+0h] [ebp-10h]
  int v5; // [esp+4h] [ebp-Ch]
  int16_t v6; // [esp+8h] [ebp-8h]
  uint16_t v7; // [esp+Ch] [ebp-4h]

  if ( word_199934 > 0 )
  {
    RestoreFieldCount_119400(a2);
    word_1AD490 = AddHiddenField_11438B(328, 386, 613, 415, &byte_17A356, 0);
    v7 = 0;
    v5 = a1 + 44;
    while ( v7 < word_199934 )
    {
      v3 = 2 * v7;
      v6 = word_18406F[v3];
      v4 = word_184071[v3];
      AddMultiButtonField_115383(v6, v4, (int)&byte_17A356, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 72), v5, 1, &byte_17A356, 41);
      AddMultiButtonField_115383(v6 + 76, v4, (int)&byte_17A356, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 76), v5, 2, &byte_17A356, 41);
      AddMultiButtonField_115383(v6 + 149, v4, (int)&byte_17A356, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 80), v5, 3, &byte_17A356, 41);
      *(_WORD *)(a1 + 54) = AddHiddenField_11438B(
                              word_184053[v3],
                              word_184055[v3] - 6,
                              word_184053[v3] + 187,
                              word_184055[v3] + 25,
                              &byte_17A356,
                              0);
      v5 += 84;
      a1 += 84;
      ++v7;
      *(_WORD *)(a1 - 36) = AddHiddenField_11438B(
                              word_18400D[v3] - 6,
                              word_18400F[v3] - 6,
                              word_18400D[v3] + 8,
                              word_18400F[v3] + 88,
                              &byte_17A356,
                              0);
    }
    return 1;   /* wave 181: tail loc_10C885 `mov     al, 1` */
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10C887 je epilog funkce */
}
// 17A356: using guessed type char byte_17A356;
// 18400D: using guessed type int16_t word_18400D[];
// 18400F: using guessed type int16_t word_18400F[13];
// 184053: using guessed type int16_t word_184053[];
// 184055: using guessed type int16_t word_184055[];
// 18406F: using guessed type int16_t word_18406F[];
// 184071: using guessed type int16_t word_184071[];
// 199934: using guessed type int16_t word_199934;
// 1AD490: using guessed type int16_t word_1AD490;


//----- (0010C7F6) --------------------------------------------------------
char sub_10C7F6(int a1, int a2)
{
  uint16_t i; // di
  int16_t v5; // cx
  int16_t v6; // dx
  int16_t v7; // [esp+0h] [ebp-4h]

  if ( word_199934 <= 0 )
    return 0;
  v7 = 0;
  RestoreFieldCount_119400(a2);
  for ( i = 0; i < word_199934; ++i )
  {
    if ( i == 4 )
      v7 = 320;
    v5 = word_183FF3[2 * i] + 88;
    a1 += 84;
    v6 = word_183FF3[2 * i];
    *(_WORD *)(a1 - 30) = AddHiddenField_11438B(v7, v6, v7 + 319, v5, &byte_17A356, 0);
  }
  word_1AD490 = 9999;
  return 1;
}
// 17A356: using guessed type char byte_17A356;
// 183FF3: using guessed type int16_t word_183FF3[13];
// 199934: using guessed type int16_t word_199934;
// 1AD490: using guessed type int16_t word_1AD490;


//----- (0010C88D) --------------------------------------------------------
int sub_10C88D(int16_t *a1)
{
  int16_t *v1; // ebx
  int16_t *v2; // ecx

  v1 = a1;
  v2 = &a1[42 * word_199934];
  while ( v1 != v2 )
  {
    if ( v1[22] > 0 )
      sub_10280D(v1[1], v1[22] - 1);   /* 10C8AE dec eax; movsx edx, ax */
    sub_1027D9(v1[1], v1[12]);
    v1 += 42;
  }
  return sub_10283D(*(_WORD *)(dword_1AD398 + 12));
}
// 199934: using guessed type int16_t word_199934;
// 1AD398: using guessed type int dword_1AD398;


//----- (0010C8E0) --------------------------------------------------------
void DrawRacesScreen_10C8E0()
{
  uint16_t *v0; // esi
  int v1; // eax
  int16_t *v2; // edi
  int v3; // eax
  int v4 = 0; // eax
  char v5[100]; // [esp+0h] [ebp-78h] BYREF
  int v6; // [esp+64h] [ebp-14h]
  int v7; // [esp+68h] [ebp-10h]
  int v8; // [esp+6Ch] [ebp-Ch]
  char *v9; // [esp+70h] [ebp-8h]
  int v10; // [esp+74h] [ebp-4h]

  v0 = (uint16_t *)dword_1AD330;
  v6 = dword_1AD330 + 84 * word_199934;
  v9 = GetHoverField_114177();
  v1 = GetMouseX_123ABA();   /* only ax is set (GetMouseX_123ABA) - no junk high word in the port */
  v2 = (int16_t *)(v0 + 6);
  v8 = v1;
  v3 = GetMouseY_123AE7();
  v10 = v3;
  sub_1172FC();
  sub_11E718();
  sub_1172D4();
  while ( v0 != (uint16_t *)v6 )
  {
    LOWORD(v4) = *v0;
    v7 = v4;
    sub_10CFD7((int)v2);
    if ( byte_1AD595 )
    {
      if ( v0[27] == (_WORD)v9 )
        DrawFrame_1297C3(word_183FF1[2 * (uint16_t)v7], word_183FF3[2 * (uint16_t)v7], 76, 88, 1, 255);
    }
    else if ( v0[27] == (_WORD)v9 )
    {
      if ( byte_1AD594 || v0[12] )
      {
        SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
        word_1AD492 = sub_10CEF6(v2, v8, 255, 1);
      }
    }
    else if ( v0[24] == (_WORD)v9 )
    {
      SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
      PrintCentered_1210FD(word_18400D[2 * (uint16_t)v7] + 4, v0[23] + 1, *(_DWORD *)(v0 + 25));
    }
    v4 = *(uint8_t *)(curPlayerPtr_192BD8 + 3680);
    if ( ((1 << v0[1]) & v4) != 0 )
    {
      SetFontStyleOutline_120D79(1, (int)&unk_1840AF);
      v4 = PrintCentered_1210FD(word_183FF1[2 * *v0] + 37, word_183FF3[2 * *v0] + 66, (int)&unk_1AD404);
    }
    v2 += 42;
    v0 += 42;
  }
  sub_10CFD7(dword_1AD398);
  if ( word_1AD490 == (_WORD)v9 && (*(_WORD *)(dword_1AD398 + 12) || byte_1AD594) )
  {
    SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
    word_1AD492 = sub_10CEF6((int16_t *)dword_1AD398, v8, 255, 1);
  }
  if ( *(_WORD *)(dword_1AD39C + 12) )
  {
    EnableClipping_12B634();
    FlicDraw_12A478(v8 + 3, v10 + 2, *(_DWORD *)(dword_1AD39C + 24));
    DisableClipping_12B65C();
  }
  sub_131B5D(255, 10, 20, 5, 40, 60, 10, 7);
  SetFontStyleOutline_120D79(4, (int)&unk_1840AF);
  if ( byte_1AD593 )
  {
    if ( (uint8_t)byte_1AD593 <= 1u )
    {
      FlicDraw_12A478(133, 191, dword_1AD324);
      strcpy(v5, byte_1AD3A0);
      DecodeMsgPlayer_24D30(v5, (int16_t)sub_FA5C6(), 100);   /* wave 182: 0x10CB72 */
      PrintWrappedTextAltEx_103BC4(0x8Fu, 0xDAu, 350, (int)v5, 2);
    }
    else if ( byte_1AD593 == 2 )
    {
      FlicDraw_12A478(133, 191, dword_1AD324);
      strcpy(v5, byte_1AD334);
      DecodeMsgPlayer_24D30(v5, (int16_t)sub_FA5C6(), 100);   /* wave 182: 0x10CB72 */
      PrintWrappedTextAltEx_103BC4(0x8Fu, 0xD1u, 350, (int)v5, 2);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10BDE6 je epilog funkce */
}
// 183FF1: using guessed type int16_t word_183FF1[];
// 183FF3: using guessed type int16_t word_183FF3[13];
// 18400D: using guessed type int16_t word_18400D[];
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 199934: using guessed type int16_t word_199934;
// 1AD324: using guessed type int dword_1AD324;
// 1AD330: using guessed type int dword_1AD330;
// 1AD398: using guessed type int dword_1AD398;
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD490: using guessed type int16_t word_1AD490;
// 1AD492: using guessed type int16_t word_1AD492;
// 1AD593: using guessed type char byte_1AD593;
// 1AD594: using guessed type char byte_1AD594;
// 1AD595: using guessed type char byte_1AD595;


