#include <stdarg.h>
#include "orion_common.h"

/* fleets screen and relocation (0x6FF08 - 0x761A5) */

//----- (0006FF08) --------------------------------------------------------
void sub_6FF08(int a1, int a2)
{
  int16_t v0; // ax
  int16_t v1; // ax
  int16_t v2; // ax
  int16_t v3; // di
  int16_t v4; // si
  int v5; // eax
  int v6; // eax
  int16_t v7; // dx
  int16_t v8; // bx
  int16_t v9; // ax
  int16_t v10; // ax
  int v11; // edx
  int16_t v12; // [esp+0h] [ebp-20h]
  int v13; // [esp+4h] [ebp-1Ch]
  int16_t v14; // [esp+10h] [ebp-10h]
  int16_t v15; // [esp+14h] [ebp-Ch]
  int16_t v16; // [esp+18h] [ebp-8h]
  int16_t i; // [esp+1Ch] [ebp-4h]

  v12 = a2;   /* wave 184: spilled by `push edx` after enter */
  v15 = -1;
  v16 = -1;
  v0 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  if ( v0 == word_199A06 )
  {
    v1 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
    v2 = sub_71465(v1);
    sub_71A37(v2);
    word_193026 = -1000;
    v3 = word_19301C;
    v4 = word_19301E;
    word_193022 = AddHiddenField_11438B(
                    word_19301C,
                    word_19301E,
                    word_19301C + *(_WORD *)dword_199BBE,
                    word_19301E + 35,
                    &unk_1792A6,
                    0);
    v5 = word_1999FE + word_1999FC;
    if ( word_199BB8 <= v5 )
      LOWORD(v5) = word_199BB8;
    v14 = v5;
    for ( i = word_1999FC; i < v14; ++i )
    {
      v6 = 9 * i;
      v7 = *(int16_t *)((char *)&word_197FBD + v6);
      v8 = *(int16_t *)((char *)&word_197FBF + v6);
      if ( v15 < 0 )
        v15 = *(int16_t *)((char *)&word_197FBD + 9 * i);
      if ( v16 < 0 )
        v16 = *(int16_t *)((char *)&word_197FBF + 9 * i);
      v13 = i;
      GetFleetFirstShip_78013(i);
      *(int16_t *)((char *)&word_197FC1 + 9 * v13) = AddHiddenField_11438B(v7, v8, v7 + 53, v8 + 53, &unk_1792A6, 41);
    }
    v9 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
    v10 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v9);
    if ( word_1992E8[0] == 2
      && v12
      && (v11 = v10, GetShipOwner_77FF5(v10) == currentPlayer_19999C)
      && sub_7843D(currentPlayer_19999C, 129 * v11 + ((uint8_t*)ships_197F9C)) )
    {
      word_199982 = sub_11C3C5(
                      v3 + 16 + (byte_199BC6 == 1),
                      (int16_t)(v4 + word_199BBC),
                      (int)&unk_1792A6,
                      (int16_t *)dword_19328C,
                      &unk_1792A6,
                      40);
    }
    else
    {
      word_199982 = -1000;
    }
    if ( word_199BB8 > 9 )
    {
      word_19994E = -1000;
      word_199950 = -1000;
      if ( v12 )
      {
        word_19994E = (uint16_t)AddButtonField_1151B0(
                                          v3 + 191,
                                          v4 + 42,
                                          (int)&unk_1792A6,
                                          (_WORD *)dword_193294,
                                          asc_1792A7,
                                          40);
        word_199950 = (uint16_t)AddButtonField_1151B0(
                                          v3 + 191,
                                          v4 + 174,
                                          (int)&unk_1792A6,
                                          (_WORD *)dword_1932A4,
                                          asc_1792A9,
                                          40);
      }
      word_199EE0 = word_19994E;
      word_199EE2 = word_199950;
      word_199A00 = sub_115478(v3 + 192, v4 + 66, 0, 102, 0, 102, 10, 102, (int)&word_199ED0, &unk_1792A6, 0);
    }
    word_1999CC = -1000;
    word_1999CE = -1000;
    word_1999DA = -1000;
    word_1999D6 = -1000;
    word_1999D4 = -1000;
    sub_6FD24(v3, v4);
    sub_905B8(2);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x6FF02 je epilog funkce */
}
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 193022: using guessed type int16_t word_193022;
// 193026: using guessed type int16_t word_193026;
// 19328C: using guessed type int dword_19328C;
// 193294: using guessed type int dword_193294;
// 1932A4: using guessed type int dword_1932A4;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 197FBD: using guessed type int16_t word_197FBD;
// 197FBF: using guessed type int16_t word_197FBF;
// 197FC1: using guessed type int16_t word_197FC1;
// 1992E8: using guessed type int16_t word_1992E8[5];
// 19994E: using guessed type int16_t word_19994E;
// 199950: using guessed type int16_t word_199950;
// 199982: using guessed type int16_t word_199982;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999CC: using guessed type int16_t word_1999CC;
// 1999CE: using guessed type int16_t word_1999CE;
// 1999D4: using guessed type int16_t word_1999D4;
// 1999D6: using guessed type int16_t word_1999D6;
// 1999DA: using guessed type int16_t word_1999DA;
// 1999FC: using guessed type int16_t word_1999FC;
// 1999FE: using guessed type int16_t word_1999FE;
// 199A00: using guessed type int16_t word_199A00;
// 199A06: using guessed type int16_t word_199A06;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BBC: using guessed type int16_t word_199BBC;
// 199BBE: using guessed type int dword_199BBE;
// 199BC6: using guessed type char byte_199BC6;
// 199ED0: using guessed type int16_t word_199ED0;
// 199EE0: using guessed type int16_t word_199EE0;
// 199EE2: using guessed type int16_t word_199EE2;


//----- (0007020A) --------------------------------------------------------
_BOOL1 sub_7020A(int a1)   /* wave 183: ax = ship filter for BuildPlayerShipList_7802A */
{
  _BYTE v1[1000]; // [esp+0h] [ebp-3E8h] BYREF

  return (int16_t)BuildPlayerShipList_7802A((int)v1, 500, (int16_t)a1) > 0;
}


//----- (0007022D) --------------------------------------------------------
_BOOL1 sub_7022D( int a1)
{
  _BOOL1 v2; // al

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1 > -1 && planets_1930D4[a1].colony == -1;
  return v2 && !sub_79C1D(a1);
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000702C5) --------------------------------------------------------
int sub_702C5()
{
  int result; // eax
  int v1; // edx

  result = 0;
  do
  {
    v1 = 5 * (int16_t)result;
    byte_199F08 = 0;
    ++result;
    byte_1975D8[v1] = 0;
  }
  while ( (int16_t)result < 500 );
  return result;
}
// 199F08: using guessed type char byte_199F08;


//----- (000702EA) --------------------------------------------------------
void sub_702EA( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v6; // ebx
  int v7; // edx
  int16_t v8; // cx
  int v9; // eax
  int16_t v10; // ax
  int v11; // edi
  int v12; // esi
  int v13; // esi
  int v14; // edi
  int16_t v15; // [esp+1Ch] [ebp-18h]
  int16_t v16; // [esp+20h] [ebp-14h]
  int16_t v17; // [esp+24h] [ebp-10h]
  int16_t v18; // [esp+28h] [ebp-Ch]
  int16_t v19; // [esp+2Ch] [ebp-8h]
  int16_t v20; // [esp+30h] [ebp-4h]

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  v19 = a1 + a5;
  v6 = a3 - 4;
  v20 = sub_5F2F6(a6, a2, v6, a4);
  v7 = a4 + a2;
  v8 = sub_5F2C3(a6, v7, v6, a4);
  v17 = v7 - 5;
  v9 = v8 * (int16_t)v6 / v20;
  if ( v9 <= 2 )
    LOWORD(v9) = 2;
  v16 = v9;
  v10 = v6 - v9;
  v15 = v10;
  if ( v8 != v20 )
  {
    if ( v10 == 1 )
    {
      v15 = 2;
      v16 = v6 - 2;
    }
    if ( v16 > 0 )
    {
      v11 = (int16_t)(v16 + v19);
      v12 = (int16_t)(v17 + 4);
      DrawLine_134D2D(v19, v17, v11, v17, 112);
      DrawLine_134D2D(v19, v17, v19, v12, 112);
      DrawLine_134D2D(v11, (int16_t)(v17 + 1), v11, v12, 114);
      DrawLine_134D2D(v11, v12, (int16_t)(v19 + 1), v12, 114);
      Fill_128C32((int16_t)(v19 + 1), (int16_t)(v17 + 1), (int16_t)(v16 + v19 - 1), (int16_t)(v17 + 3), 113);
    }
    if ( v15 > 1 )
    {
      v18 = v16 + v19 + 1;
      v13 = (int16_t)(v15 + v18);
      v14 = (int16_t)(v17 + 4);
      DrawLine_134D2D(v18, v17, v13, v17, 75);
      DrawLine_134D2D(v18, v17, v18, v14, 75);
      DrawLine_134D2D(v13, (int16_t)(v17 + 1), v13, v14, 78);
      DrawLine_134D2D(v13, v14, (int16_t)(v16 + v19 + 2), v14, 78);
      Fill_128C32((int16_t)(v16 + v19 + 2), (int16_t)(v17 + 1), (int16_t)(v15 + v16 + v19), (int16_t)(v17 + 3), 77);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x705FC je epilog funkce */
}


//----- (000704A6) --------------------------------------------------------
int16_t sub_704A6(int a1, int a2, int a3, int a4, int a5, int16_t *a6)
{
  int v7; // eax
  int v8; // edi
  int v9; // ecx
  int v10; // ebx
  int v11; // ebx
  int v12; // ebx
  int16_t result; // ax
  int16_t v14; // [esp+8h] [ebp-28h]
  int16_t v15; // [esp+18h] [ebp-18h]
  int16_t v16; // [esp+1Ch] [ebp-14h] BYREF
  int v17; // [esp+20h] [ebp-10h]
  int v18; // [esp+24h] [ebp-Ch]
  int v19; // [esp+28h] [ebp-8h]
  int v20; // [esp+2Ch] [ebp-4h]

  v7 = a3 + a1;
  v15 = v7;
  LOWORD(v7) = word_199BBA;
  v18 = v7;
  LOWORD(v7) = word_199BB2;
  v17 = v7;
  *a6 = a4 + a2;
  SaveWindowAndClipping_8FD71(&v16);
  if ( (int16_t)v18 + (int16_t)a4 + (int16_t)a2 <= 421 )
    v14 = v18 + a4 + a2;
  else
    v14 = 421;
  v8 = a3 + a1;
  v20 = a4 + a2;
  v19 = v8 + v17;
  SetWindow_128AB6(v8, a4 + a2, v8 + v17, v14);
  EnableClipping_12B634();
  Fill_128C32((int16_t)(v8 + 6), (int16_t)(v20 + 41), (int16_t)(v19 - 6), (int16_t)(v20 + 35 + v18 - 6), 0);
  RestoreWindowAndClipping_8FD56(v16);
  v9 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 51, lbxCachePool_193174);
  FlicDraw_12A478(v15, *a6, v9);
  v10 = lbxCachePool_193174;
  *a6 += *(_WORD *)(v9 + 2);
  dword_1932D4 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 53, v10);
  FlicDraw_12A478(v15, *a6, dword_1932D4);
  v11 = lbxCachePool_193174;
  *a6 += *(_WORD *)(dword_1932D4 + 2);
  v12 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 55, v11);
  FlicDraw_12A478(v15, *a6, v12);
  result = *(_WORD *)(v12 + 2);
  *a6 += result;
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 1932D4: using guessed type int dword_1932D4;
// 199BB2: using guessed type int16_t word_199BB2;
// 199BBA: using guessed type int16_t word_199BBA;


//----- (00070602) --------------------------------------------------------
int16_t sub_70602(int a1, int a2, int a3, int a4, int a5, int16_t *a6)
{
  int v24; // ecx - wave 164: sprite 56 from the shared tail loc_705D4
  int16_t result; // ax
  int v6; // eax
  int v7; // eax
  int16_t v8; // di
  int v9; // ebx
  int v10; // ecx
  int v11; // eax
  int v12; // eax
  int16_t v13; // dx
  int16_t v14; // di
  int16_t v15; // [esp+8h] [ebp-24h]
  int16_t v16; // [esp+Ch] [ebp-20h] BYREF
  int v17; // [esp+10h] [ebp-1Ch]
  int v18; // [esp+14h] [ebp-18h]
  int v19; // [esp+18h] [ebp-14h]
  int v20; // [esp+1Ch] [ebp-10h]
  int v21; // [esp+20h] [ebp-Ch]
  int v22; // [esp+24h] [ebp-8h]
  int v23; // [esp+28h] [ebp-4h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a2 = (int16_t)a2;   /* wave 184: 70652 movsx eax, di - garbage high halves pushed the clip */
  a4 = (int16_t)a4;   /* wave 184: 7064A movsx edx, cx    bottom to 421 (black box under the panel) */
  v17 = a1;
  v6 = (a5 - 1) / 3 + 1;
  if ( v6 > 3 )
    v6 = 3;
  v22 = v6;
  LOWORD(v6) = word_199BBA;
  v19 = v6;
  LOWORD(v6) = word_199BB2;
  v20 = v6;
  *a6 = a4 + a2;
  SaveWindowAndClipping_8FD71(&v16);
  v7 = a2 + a4 + (int16_t)v19;
  if ( v7 > 421 )
    LOWORD(v7) = 421;
  v18 = a3 + v17;
  v15 = v20 + a3 + v17;
  v8 = a3 + v17;
  SetWindow_128AB6(a3 + v17, a4 + a2, v15, (int16_t)v7);
  EnableClipping_12B634();
  Fill_128C32((int16_t)(v18 + 6), (int16_t)(a4 + a2 + 41), (int16_t)(v15 - 6), (int16_t)(a4 + a2 + 35 + v19 - 6), 0);
  RestoreWindowAndClipping_8FD56(v16);
  v21 = v18;
  v9 = lbxCachePool_193174;
  *a6 = a4 + a2;
  v10 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 52, v9);
  FlicDraw_12A478(v8, *a6, v10);
  *a6 += *(_WORD *)(v10 + 2);
  v11 = (int16_t)v22;
  LOWORD(v11) = sub_71198(v22);
  v23 = v11;
  v12 = *a6 + (int16_t)v11;
  if ( v12 >= 421 )
    LOWORD(v12) = 421;
  v13 = v12;
  v14 = v21;
  SaveWindowAndClipping_8FD71(&v16);
  SetWindow_128AB6(v14, *a6, v20 + v21, v13);
  EnableClipping_12B634();
  dword_1932BC = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 54, lbxCachePool_193174);
  FlicDraw_12A478(v14, *a6, dword_1932BC);
  RestoreWindowAndClipping_8FD56(v16);
  /* wave 164: shared tail loc_705D4 - the bottom frame of the panel. The
     asm loads index 56 into EDX back at 0x70779, i.e. BEFORE calling
     RestoreWindowAndClipping_8FD56, which is why the tail itself shows no index. */
  *a6 += (int16_t)v23;   /* asm `mov eax, [ebp+var_4]` + `add [esi], ax` */
  v24 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 56, lbxCachePool_193174);
  FlicDraw_12A478(v14, *a6, v24);
  result = *(_WORD *)(v24 + 2);
  *a6 += result;
  return result;
}
// 70786: PORT (wave 164): the JUMPOUT to 705D4 is the SHARED TAIL with
//        sub_704A6, not a no-op - inlined into the body above.
// 193174: using guessed type int lbxCachePool_193174;
// 1932BC: using guessed type int dword_1932BC;
// 199BB2: using guessed type int16_t word_199BB2;
// 199BBA: using guessed type int16_t word_199BBA;


//----- (0007078B) --------------------------------------------------------
int sub_7078B(int a1, int a2, int a3, int a4)
{
  int16_t v4; // si
  int16_t v5; // di
  int16_t v7; // [esp+4h] [ebp-18h]
  int16_t v8; // [esp+8h] [ebp-14h]
  int16_t v9; // [esp+Ch] [ebp-10h]
  int v10; // [esp+10h] [ebp-Ch]
  int16_t v11; // [esp+14h] [ebp-8h]
  uint8_t v12; // [esp+18h] [ebp-4h]

  v9 = word_199BAC;
  v8 = word_19302C;
  LOWORD(a1) = word_19302E;
  LOWORD(a4) = word_199BAE;
  v12 = 116;
  v4 = 0;
  v7 = word_199BAE + word_19302E;
  v5 = word_19302C + word_199BAC + 192;
  v10 = word_199EDE - (word_199ED0 + word_199ED6 / 2) + a4 + a1 + 67;
  v11 = word_199ED6 + v10;
  do
  {
    DrawLine_134D2D(v5, (int16_t)v10, v5, v11, v12);
    if ( !(v4 % 2) )
      --v12;
    ++v4;
    ++v5;
  }
  while ( v4 < 9 );
  dword_193270 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 57, lbxCachePool_193174);
  return FlicDraw_12A478(v8 + v9 + 189, v7 + 66, dword_193270);
}
// 19302C: using guessed type int16_t word_19302C;
// 19302E: using guessed type int16_t word_19302E;
// 193174: using guessed type int lbxCachePool_193174;
// 193270: using guessed type int dword_193270;
// 199BAC: using guessed type int16_t word_199BAC;
// 199BAE: using guessed type int16_t word_199BAE;
// 199ED0: using guessed type int16_t word_199ED0;
// 199ED6: using guessed type int16_t word_199ED6;
// 199EDE: using guessed type int16_t word_199EDE;


//----- (00070875) --------------------------------------------------------
void sub_70875()
{
  char v0; // dl
  int v1; // eax
  int v2; // eax
  int16_t v3; // ax
  int16_t v4; // ax
  int v5; // ebx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  char *v9; // eax
  int16_t v10; // di
  int16_t v11; // dx
  int v12; // eax
  int16_t v13; // bx
  int v14; // eax
  int v15; // eax
  int16_t v16; // di
  int v17; // ebx
  int v18; // eax
  int v19; // eax
  int v20; // esi
  int v21; // ecx
  int v22; // edx
  int v23; // ebx
  int16_t v24; // si
  int v25; // eax
  int16_t v26; // cx
  int v27; // eax
  int v28; // ebx
  int16_t v29; // cx
  int v30; // edx
  int16_t v31; // ax
  int v32; // eax
  int v33; // edx
  int v34; // eax
  char v35[120]; // [esp+0h] [ebp-9Eh] BYREF
  char v36[88]; // [esp+78h] [ebp-26h] BYREF
  char v37[8]; // [esp+D0h] [ebp+32h] BYREF
  int v38; // [esp+D8h] [ebp+3Ah]
  int v39; // [esp+DCh] [ebp+3Eh]
  int v40; // [esp+E0h] [ebp+42h]
  int v41; // [esp+E4h] [ebp+46h]
  int v42; // [esp+E8h] [ebp+4Ah]
  int16_t v43; // [esp+ECh] [ebp+4Eh] BYREF
  int v44; // [esp+F0h] [ebp+52h]
  int v45; // [esp+F4h] [ebp+56h]
  int v46; // [esp+F8h] [ebp+5Ah]
  int v47; // [esp+FCh] [ebp+5Eh]
  int v48; // [esp+100h] [ebp+62h]
  int v49; // [esp+104h] [ebp+66h]
  int v50; // [esp+108h] [ebp+6Ah]
  int v51; // [esp+10Ch] [ebp+6Eh]
  int v52 = 0; // [esp+110h] [ebp+72h]
  int v53; // [esp+114h] [ebp+76h]
  int v54; // [esp+118h] [ebp+7Ah]
  char v55; // [esp+11Ch] [ebp+7Eh]

  LOWORD(v52) = 0;
  v0 = 113;
  do
  {
    v1 = (int16_t)v52;
    v36[(int16_t)v52 + 80] = 108;
    if ( (_WORD)v52 )
      v37[v1] = v0;
    else
      v37[v1] = 110;
    LOWORD(v52) = v52 + 1;
    ++v0;
  }
  while ( (int16_t)v52 < 8 );
  LOWORD(v1) = word_19302C;
  v47 = v1;
  LOWORD(v1) = word_19302E;
  v48 = v1;
  v2 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  v49 = v2;
  v46 = v2;
  if ( (_WORD)v2 == word_199A06 )
  {
    v55 = 0;
  }
  else
  {
    v3 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
    v4 = sub_71465(v3);
    v5 = v4;
    sub_71A37(v4);
    v6 = (v5 + 2) / 3;
    if ( v6 <= 1 )
      LOWORD(v6) = 1;
    word_199EDA = 3;
    word_199EDE = 102;
    word_199ED8 = v6;
    word_199EDC = 0;
    word_199ED6 = GetScrollThumbPos_A00F1(&word_199ED0);
    v55 = 1;
    word_199ED2 = -1;
    byte_199EE8 = 2;
    byte_199EEA = 1;
    dword_1975C4 = (int)&word_199ED0;
    word_199ED0 = word_199EDE - word_199ED6 / 2;
    sub_77BF1();
  }
  v7 = GetShipListOwner_77FE9(v49);
  v40 = v7;
  if ( (_WORD)v7 != word_199966 )
    word_199966 = v7;
  v8 = sub_72590();
  LOWORD(v8) = word_199BAC;
  v51 = v8;
  LOWORD(v8) = word_199BAE;
  v50 = v8;
  LOWORD(v8) = word_199BB2;
  v54 = v8;
  if ( !byte_199F23 )
  {
    if ( byte_199BC6 )
      sub_70602((int16_t)v51, v50, (int16_t)v47, v48, word_199BB8, &v43);
    else
      sub_704A6((int16_t)v51, (int16_t)v50, (int16_t)v47, (int16_t)v48, word_199BB8, &v43);
    sub_70F02(v47 + v51, v48 + v50);
    if ( (int16_t)v40 >= 9 )
    {
      CopyColorRamp_8F6F8(4u, 75, 78, v37);
      strcpy(v35, (char *)(129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * (int16_t)v46) + ((uint8_t*)ships_197F9C)));
      StrUpper_132F5C((int)v35);
      SetFontStyleOutline_120D79(4, (int)v37);
      SetFontEffectColors_120DED(2, 1);
    }
    else
    {
      byte_199F34 = 113;
      CopyColorRamp_8F6F8(4u, 111, 115, v37);
      GetPlayerName_784A0(v40, v36);
      v9 = GetHString_7A990(0x66u);
      sprintf(v35, v9, v36);
      SetFontStyleOutline_120D79(4, (int)v37);
      SetFontEffectColors_120DED(2, 1);
      SetFontCharSpacing_120E8C(1);
    }
    PrintCentered_1210FD(v51 + v47 + (int16_t)v54 / 2, v48 + v50 + 14, (int)v35);
  }
  if ( word_199A06 != (_WORD)v46 || word_199A06 == -1 )
  {
    memset(&unk_197FBC, 0, 4500);
    word_1999FE = 0;
  }
  v10 = 0;
  v11 = 0;
  word_1999FC = 3 * word_199EDC;
  while ( !v10 && word_199A06 != (_WORD)v46 )
  {
    if ( (int16_t)v49 == -1 || v11 >= 500 )
      v10 = 1;
    if ( word_1999FE < 9 )
      ++word_1999FE;
    if ( v11 >= 500 )
      break;
    v12 = 9 * v11;
    v13 = v49;
    *(int16_t *)((char *)&word_197FC1 + v12) = -1000;
    *(int16_t *)((char *)&word_197FC3 + v12) = v13;
    v14 = 5 * v13;
    LOWORD(v14) = *(int16_t *)((char *)&shipListNext_1975D6 + v14);
    v49 = v14;
    ++v11;
    if ( (int16_t)v14 == -1 )
      v10 = 1;
  }
  if ( byte_199F00 && byte_199BE1 && (_WORD)v40 == currentPlayer_19999C )
    sub_7229E(1, 1);
  if ( v55 )
    sub_77B4E();
  v15 = word_199BB8;
  v16 = 0;
  if ( word_199BB8 > word_1999FE + word_1999FC )
    v15 = word_1999FE + word_1999FC;
  v39 = v15;
  LOWORD(v52) = word_1999FC;
  v44 = v47 + v51;
  v42 = v48 + v50;
  while ( (int16_t)v52 < (int16_t)v39 && !byte_199F23 )
  {
    v17 = 9 * (int16_t)v52;
    v18 = 5 * *(int16_t *)((char *)&word_197FC3 + v17);
    LOWORD(v18) = *(int16_t *)((char *)&shipList_1975D4 + v18);
    v53 = v18;
    word_1996AC[v16] = v52;   /* wave 183: 70CE4 word_1916AC[ecx*2] = fleet slot -> list index, not a save slot */
    v19 = 129 * (int16_t)v53;
    v20 = v44 + 58 * (v16 % 3) + 14;
    v41 = 2;
    *(int16_t *)((char *)&word_197FBD + v17) = v20;
    v21 = v42 + 56 * (v16 / 3) + 38;
    v22 = ((uint8_t*)ships_197F9C);
    *(int16_t *)((char *)&word_197FBF + v17) = v21;
    v45 = 2;
    if ( *(_BYTE *)(v22 + v19 + 16) == 5 )
      v45 = 0;
    v23 = (int16_t)v52;
    if ( sub_77F5D(v52) == 1 )
    {
      v38 = dword_19340C;
      FlicDraw_12A478(v20 + (byte_199BC6 == 1), v21, dword_19340C);
      v24 = v41 + v20;
      v25 = *(int16_t *)((char *)&word_197FC3 + 9 * (int16_t)v52);
      v26 = v45 + v21;
    }
    else
    {
      v26 = v45 + v21;
      v25 = *(int16_t *)((char *)&word_197FC3 + 9 * v23);
      v24 = v41 + v20;
    }
    v27 = GetShipPictureOf_58678(*(int16_t *)((char *)&shipList_1975D4 + 5 * v25));
    FlicDraw_12A478(v24, v26, v27);
    if ( (_WORD)v40 == currentPlayer_19999C )
    {
      v28 = (int16_t)v52;
      v29 = GetFleetFirstShip_78013(v52);
      if ( sub_78182(v29) )
        sub_702EA(
          *(int16_t *)((char *)&word_197FBD + 9 * v28) - 1,
          *(int16_t *)((char *)&word_197FBF + 9 * v28),
          53,
          53,
          4,
          v29);
    }
    LOWORD(v52) = v52 + 1;
    ++v16;
  }
  v30 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * (int16_t)v46);
  LoadShipColorPalette_585E0(*(char *)(v30 + ((uint8_t*)ships_197F9C) + 99), v30);
  word_199A06 = v46;
  if ( !byte_199F23 )
  {
    DrawFleetDestinationInfo_71506();
    if ( word_199BB8 > 9 )
      UpdateScrollBar_A0226(&word_199ED0, (void (*)(_DWORD))sub_7078B);
  }
  byte_199F00 = 0;
  if ( byte_199F23 )
  {
    v31 = sub_78800(word_199A06);   /* vlna 147: asm `cwde; imul eax, 0Ch` */
    v32 = 6 * v31;
    v33 = (int16_t)(word_1906CA[v32] + 3);
    v34 = (int16_t)(word_1906C8[v32] + 3);
    byte_199F23 = 0;
    sub_83EFD(v34, v33, word_19301C, word_19301E, word_19301A, word_193018, 2);
    sub_70875();
  }
  if ( !byte_199F1B )
  {
    byte_199F1B = -1;
    sub_6F280();
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7086F je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 193018: using guessed type int16_t word_193018;
// 19301A: using guessed type int16_t word_19301A;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 19302C: using guessed type int16_t word_19302C;
// 19302E: using guessed type int16_t word_19302E;
// 19340C: using guessed type int dword_19340C;
// 1975C4: using guessed type int dword_1975C4;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 197FBD: using guessed type int16_t word_197FBD;
// 197FBF: using guessed type int16_t word_197FBF;
// 197FC1: using guessed type int16_t word_197FC1;
// 197FC3: using guessed type int16_t word_197FC3;
// 1996AC: using guessed type int16_t word_1996AC[9];
// 199966: using guessed type int16_t word_199966;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999FC: using guessed type int16_t word_1999FC;
// 1999FE: using guessed type int16_t word_1999FE;
// 199A06: using guessed type int16_t word_199A06;
// 199BAC: using guessed type int16_t word_199BAC;
// 199BAE: using guessed type int16_t word_199BAE;
// 199BB2: using guessed type int16_t word_199BB2;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BC6: using guessed type char byte_199BC6;
// 199BE1: using guessed type char byte_199BE1;
// 199ED0: using guessed type int16_t word_199ED0;
// 199ED2: using guessed type int16_t word_199ED2;
// 199ED6: using guessed type int16_t word_199ED6;
// 199ED8: using guessed type int16_t word_199ED8;
// 199EDA: using guessed type int16_t word_199EDA;
// 199EDC: using guessed type int16_t word_199EDC;
// 199EDE: using guessed type int16_t word_199EDE;
// 199EE8: using guessed type char byte_199EE8;
// 199EEA: using guessed type char byte_199EEA;
// 199F00: using guessed type char byte_199F00;
// 199F1B: using guessed type char byte_199F1B;
// 199F23: using guessed type char byte_199F23;
// 199F34: using guessed type char byte_199F34;


//----- (00070F02) --------------------------------------------------------
void sub_70F02( int a1, int a2)
{
  int v2; // ebx
  int16_t v3; // si
  int16_t v4; // di
  int16_t v5; // cx
  int16_t v6; // dx
  int16_t v7; // dx
  int16_t v8; // dx
  int v9; // [esp+0h] [ebp-24h]
  int v10; // [esp+4h] [ebp-20h]
  int v11; // [esp+8h] [ebp-1Ch]
  int v12; // [esp+Ch] [ebp-18h]
  int v13; // [esp+10h] [ebp-14h]
  int16_t v14; // [esp+14h] [ebp-10h]
  int16_t v15; // [esp+20h] [ebp-4h]

  v14 = word_199BBA;
  v2 = dword_193278;
  v3 = *(_WORD *)(dword_193278 + 2);
  if ( word_199BB8 <= 9 )
  {
    v10 = dword_1932C4;
    v9 = dword_1932B8;
    v12 = dword_193280;
    v11 = dword_193288;
    v13 = dword_19329C;
    v2 = dword_1931B8;
  }
  else
  {
    v10 = dword_193284;
    v9 = dword_1932A0;
    v12 = dword_193290;
    v11 = dword_1932B4;
    v13 = dword_1932C0;
  }
  v4 = a1 + 2;
  sub_12B726(v2);
  v15 = v14 + a2 - v3;
  v5 = v3;
  FlicDraw_12A478(v4, v15, v2);
  if ( byte_199BCC )
  {
    sub_12B726(v11);
    v5 = 2 * v3;
    FlicDraw_12A478(v4, v14 + a2, v11);
  }
  if ( byte_199BCA )
  {
    sub_12B726(v9);
    v6 = v5 + v15;
    v5 += v3;
    FlicDraw_12A478(v4, v6, v9);
  }
  if ( byte_199BC9 )
  {
    sub_12B726(v13);
    v7 = v5 + v15;
    v5 += v3;
    FlicDraw_12A478(v4, v7, v13);
  }
  if ( byte_199BCB )
  {
    sub_12B726(v12);
    v8 = v5 + v15;
    v5 += v3;
    FlicDraw_12A478(v4, v8, v12);
  }
  if ( byte_199BC8 )
  {
    sub_12B726(v10);
    FlicDraw_12A478(v4, v15 + v5, v10);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x6FF02 je epilog funkce */
}
// 1931B8: using guessed type int dword_1931B8;
// 193278: using guessed type int dword_193278;
// 193280: using guessed type int dword_193280;
// 193284: using guessed type int dword_193284;
// 193288: using guessed type int dword_193288;
// 193290: using guessed type int dword_193290;
// 19329C: using guessed type int dword_19329C;
// 1932A0: using guessed type int dword_1932A0;
// 1932B4: using guessed type int dword_1932B4;
// 1932B8: using guessed type int dword_1932B8;
// 1932C0: using guessed type int dword_1932C0;
// 1932C4: using guessed type int dword_1932C4;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BBA: using guessed type int16_t word_199BBA;
// 199BC8: using guessed type char byte_199BC8;
// 199BC9: using guessed type char byte_199BC9;
// 199BCA: using guessed type char byte_199BCA;
// 199BCB: using guessed type char byte_199BCB;
// 199BCC: using guessed type char byte_199BCC;


//----- (0007109B) --------------------------------------------------------
int sub_7109B()
{
  int v0; // ebx
  char v1; // cl
  int i; // edx

  v0 = 0;
  v1 = 0;
  for ( i = 0; (int16_t)i < word_199BB8 && !v1; ++i )
  {
    if ( !sub_77F5D(i) )
    {
      v1 = 1;
      v0 = i;
    }
  }
  return v0;
}
// 199BB8: using guessed type int16_t word_199BB8;


//----- (00071198) --------------------------------------------------------
int16_t sub_71198( unsigned int a1)
{
  int16_t result; // ax

  result = 0;
  if ( a1 < 2u )
  {
    if ( a1 == 1 )
      return 56;
  }
  else if ( a1 <= 2u )
  {
    return 112;
  }
  else if ( a1 == 3 )
  {
    dword_1932BC = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 54, lbxCachePool_193174);
    return *(_WORD *)(dword_1932BC + 2);
  }
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 1932BC: using guessed type int dword_1932BC;


//----- (000711E6) --------------------------------------------------------
/* wave 161: RETURNS THE PANEL HEIGHT. The port was missing not only the
   return value but the whole computation - the asm adds up four things:
       000712C7  call sub_71198
       000712CC  add  eax, ecx          ; height of the first sprite
       000712CE  add  eax, edi          ; height of the second sprite
       000712D0  add  eax, [ebp+var_4]  ; height of dword_193278
   Without it `word_199BB0` (the height) stayed garbage, and so did
   `word_199BAE` (the panel y) - the top of the fleet panel landed on
   top of the buttons. */
int16_t sub_711E6( int a1)
{
  int v2; // eax
  int v3; // eax
  int v_ecx; // ecx - height of the first sprite
  int v_edi; // edi - height of the second sprite
  int var_4; // [ebp-4h] - height of dword_193278

  var_4 = *(int16_t *)(dword_193278 + 2);   /* asm `mov ax, [eax+2]` */
  if ( byte_199BC6 )
  {
    dword_1932B0 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 52, lbxCachePool_193174);
    dword_199BBE = dword_1932B0;
    v_ecx = *(int16_t *)(dword_1932B0 + 2);   /* asm `mov cx, [eax+2]` */
    v2 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 56, lbxCachePool_193174);
    dword_1932AC = v2;
  }
  else
  {
    dword_193298 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 51, lbxCachePool_193174);
    dword_199BBE = dword_193298;
    v_ecx = *(int16_t *)(dword_193298 + 2);
    v2 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 55, lbxCachePool_193174);
    dword_1932CC = v2;
  }
  dword_199BC2 = v2;
  v_edi = *(int16_t *)(v2 + 2);   /* asm `mov di, [eax+2]` at loc_71282 */
  if ( a1 <= 9 )
  {
    v3 = (a1 - 1) / 3 + 1;
    if ( v3 > 3 )
      v3 = 3;
    v3 = sub_71198(v3) + v_ecx;
  }
  else
  {
    dword_1932D4 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 53, lbxCachePool_193174);
    v3 = v_ecx + *(int16_t *)(dword_1932D4 + 2);   /* asm `add cx, [eax+2]` */
  }
  return (int16_t)(v3 + v_edi + var_4);   /* asm loc_712CE */
}
// 193174: using guessed type int lbxCachePool_193174;
// 193278: using guessed type int dword_193278;
// 193298: using guessed type int dword_193298;
// 1932AC: using guessed type int dword_1932AC;
// 1932B0: using guessed type int dword_1932B0;
// 1932CC: using guessed type int dword_1932CC;
// 1932D4: using guessed type int dword_1932D4;
// 199BBE: using guessed type int dword_199BBE;
// 199BC2: using guessed type int dword_199BC2;
// 199BC6: using guessed type char byte_199BC6;


//----- (000712D8) --------------------------------------------------------
int16_t sub_712D8()
{
  return *(_WORD *)dword_199BBE;
}
// 199BBE: using guessed type int dword_199BBE;


//----- (000712E1) --------------------------------------------------------
int sub_712E1()
{
  int v0; // edx
  int16_t i; // ax

  v0 = 0;
  for ( i = 0; i < word_199BB8; ++i )
  {
    if ( byte_1975D8[5 * *(int16_t *)((char *)&word_197FC3 + 9 * i)] )
      ++v0;
  }
  return v0;
}
// 197FC3: using guessed type int16_t word_197FC3;
// 199BB8: using guessed type int16_t word_199BB8;


//----- (00071315) --------------------------------------------------------
int16_t sub_71315( int a1, int16_t *a2, int16_t *a3, _WORD *a4)
{
  int16_t v5; // ax
  int16_t result; // ax
  int v7; // [esp+4h] [ebp-8h]
  int16_t v8; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v7 = 129 * a1;
  v5 = DecodeShipLocation_78E07(*(int16_t *)(v7 + ((uint8_t*)ships_197F9C) + 101));
  v8 = v5;
  if ( v5 == numStars_19999A || IsStarExploredBy_79E32(currentPlayer_19999C, v5) )
  {
    *a2 = ships_197F9C[a1].eta;
    result = v8;
    *a3 = v8;
    *a4 = 2;
  }
  else
  {
    result = *(uint8_t *)(v7 + ((uint8_t*)ships_197F9C) + 109);
    *a2 = result;
    *a4 = 3;
  }
  return result;
}
// 197F9C: using guessed type int ships_197F9C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0007139F) --------------------------------------------------------
int sub_7139F( int a1, _WORD *a2, _WORD *a3)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  *a2 = 58 * (a1 % 3) + 14;
  result = 56 * (a1 / 3) + 38;
  *a3 = result;
  return result;
}


//----- (000713CE) --------------------------------------------------------
void sub_713CE(char *a1)
{
  int16_t v2; // dx
  int16_t v3; // ax
  int v4; // esi
  int16_t v5; // bx

  *a1 = 0;
  if ( word_1999CA > -1 )
  {
    v2 = GetFleetFirstShip_78013(word_1999CA);
    v3 = GetShipOwner_77FF5(v2);
    v4 = 129 * v2 + ((uint8_t*)ships_197F9C);
    v5 = *(uint8_t *)(v4 + 16);
    if ( v3 != currentPlayer_19999C )
    {
      if ( v3 <= 8 && sub_78182(v2) )
      {
        sprintf(a1, "%s", shipSizeNameA_18003A[v5]);   /* vlna 81 */
        goto LABEL_8;
      }
      v4 = 129 * v2 + ((uint8_t*)ships_197F9C);
    }
    strcpy(a1, (char *)v4);
  }
LABEL_8:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7086F je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999CA: using guessed type int16_t word_1999CA;


//----- (00071465) --------------------------------------------------------
int sub_71465( int a1)
{
  int i; // ebx
  int v2; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  for ( i = 1; ; ++i )
  {
    v2 = 5 * a1;
    if ( *(int16_t *)((char *)&shipListNext_1975D6 + v2) == -1 || (int16_t)i >= 500 )
      break;
    GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * a1));
    a1 = *(int16_t *)((char *)&shipListNext_1975D6 + v2);
  }
  return i;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;


//----- (000714A1) --------------------------------------------------------
char sub_714A1( int a1)
{
  char v1; // dl
  int16_t *v2; // eax
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 0;
  if ( a1 > -1 )
  {
    v2 = (int16_t *)(17 * a1 + (uint8_t*)planets_1930D4);
    if ( *((_BYTE *)v2 + 4) == 3 )
    {
      v3 = *v2;
      if ( v3 == -1 || colonies_192B18[v3].isOutpost )
        return 1;
    }
  }
  return v1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00071506) --------------------------------------------------------
void DrawFleetDestinationInfo_71506()
{
  int16_t v0; // si
  int v1 = 0; // eax
  _BOOL1 v2; // bl
  int v3; // ecx
  int v4; // edx
  int v5 = 0; // edx
  int v6; // eax
  int v7; // eax
  uint16_t v8; // ax
  char *v9; // eax
  char *v10; // esi
  uint16_t v11; // ax
  char *v12; // eax
  uint16_t v13; // ax
  uint16_t v14; // ax
  char *v15; // eax
  char *v16; // eax
  char *v17; // eax
  int16_t v18; // bx
  int16_t v19; // dx
  uint16_t v20; // ax
  int16_t v21; // ax
  int v22; // [esp-8h] [ebp-Ah]
  int v23; // [esp-8h] [ebp-Ah]
  int v24; // [esp-4h] [ebp-6h]
  int v25; // [esp-4h] [ebp-6h]
  int v26; // [esp-4h] [ebp-6h]
  int v27; // [esp-4h] [ebp-6h]
  char v28[80]; // [esp+0h] [ebp-2h] BYREF
  char v29[8]; // [esp+50h] [ebp+4Eh] BYREF
  char v30[8]; // [esp+58h] [ebp+56h] BYREF
  int v31; // [esp+60h] [ebp+5Eh] BYREF
  int v32; // [esp+64h] [ebp+62h] BYREF
  int v33; // [esp+68h] [ebp+66h] BYREF
  int v34; // [esp+6Ch] [ebp+6Ah]
  int v35; // [esp+70h] [ebp+6Eh]
  int v36; // [esp+74h] [ebp+72h]
  int v37; // [esp+78h] [ebp+76h]
  int v38; // [esp+7Ch] [ebp+7Ah]
  char v39; // [esp+80h] [ebp+7Eh]

  v31 = -1;
  v32 = -1;
  v39 = 1;
  v36 = 3;
  v34 = 2;
  v0 = GetFleetFirstShip_78013(0);
  v33 = 9;
  v2 = sub_72617();
  if ( byte_199BC6 )
    v3 = 56;
  else
    v3 = 66;
  if ( word_199BB8 <= 9 )
  {
    HIWORD(v1) = HIWORD(dword_199BBE);
    HIWORD(v5) = HIWORD(dword_199BBE);
    LOWORD(v5) = word_199BB4 + *(_WORD *)(dword_199BBE + 2);
    v38 = 112;
    v4 = v5 + 10;
  }
  else
  {
    v38 = 132;
    v4 = 214;
  }
  LOWORD(v1) = word_19302C + word_199BAC;
  v6 = v3 + v1 + 72;
  v35 = v6;
  LOWORD(v6) = word_19302E + word_19301E;
  v37 = v4 + v6;
  if ( word_19995C == -1 && word_1999CA != -1 )
  {
    v33 = 0;
    goto LABEL_44;
  }
  if ( word_19995C == -1 && !v2 )
  {
    if ( word_1999CA == -1 && word_19C186 != -1 )
      word_1999CA = word_19C186;
    if ( word_1999CA == -1 )
    {
      v7 = ((uint8_t*)ships_197F9C) + 129 * v0;
      if ( !*(_BYTE *)(v7 + 100) )
      {
        LOWORD(v7) = *(_WORD *)(v7 + 101);
LABEL_18:
        v33 = 1;
LABEL_19:
        v31 = v7;
        goto LABEL_44;
      }
LABEL_20:
      sub_71315(v0, (int16_t *)&v31, (int16_t *)&v32, &v33);
    }
LABEL_44:
    switch ( (int16_t)v33 )
    {
      case 0:
        sub_713CE(v28);
        goto LABEL_71;
      case 1:
        v24 = ((uint8_t*)stars_19306C) + 113 * (int16_t)v31;
        v8 = 103;
        goto LABEL_47;
      case 2:
        if ( (_WORD)v32 == numStars_19999A )
        {
          v10 = GetHString_7A990(0x68u);
LABEL_59:
          strcpy(v28, v10);
        }
        else
        {
          v25 = ((uint8_t*)stars_19306C) + 113 * (int16_t)v32;
          if ( (_WORD)v31 == 1 )
          {
            v22 = 1;
            v11 = 105;
          }
          else
          {
            v22 = (int16_t)v31;
            v11 = 106;
          }
          v12 = GetHString_7A990(v11);
          sprintf(v28, v12, v22, v25);
        }
LABEL_71:
        if ( v28[0] )
        {
          FitFontToWidth_8FDA1((int)v28, (int)v29, v36, v34, 0, v38, 1);
          if ( v39 )
          {
            v18 = 115;
            v19 = 112;
            v20 = HIWORD(fontIndex_1B61E4);
            byte_199F34 = 113;
          }
          else
          {
            v18 = 80;
            v19 = 75;
            v20 = HIWORD(fontIndex_1B61E4);
          }
          CopyColorRamp_8F6F8(v20, v19, v18, v30);
          sub_8FE0A((int)v30);
          if ( HIWORD(fontIndex_1B61E4) == 1 )
            v37 += 2;
          v21 = GetStringWidth_12066F((int)v28);
          if ( v21 <= (int16_t)v38 )
            PrintCentered_1210FD(v35, v37, (int)v28);
          else
            PrintWrappedCenteredV_C5F14((int16_t)v35 - (int16_t)v38 / 2, (int16_t)v37 - 6, v38, 20, (int)v28);
        }
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x70EF6 je epilog funkce */
      case 3:
        if ( (_WORD)v31 == 1 )
        {
          v24 = 1;
          v8 = 107;
        }
        else
        {
          v24 = (int16_t)v31;
          v8 = 108;
        }
LABEL_47:
        v9 = GetHString_7A990(v8);
        sprintf(v28, v9, v24);
        goto LABEL_71;
      case 4:
        v13 = 109;
        goto LABEL_58;
      case 5:
        v13 = 110;
        goto LABEL_58;
      case 6:
        v26 = ((uint8_t*)stars_19306C) + 113 * (int16_t)v32;
        if ( (_WORD)v31 == 1 )
        {
          v23 = 1;
          v14 = 111;
        }
        else
        {
          v23 = (int16_t)v31;
          v14 = 112;
        }
        v15 = GetHString_7A990(v14);
        sprintf(v28, v15, v23, v26);
        goto LABEL_65;
      case 7:
        if ( (_WORD)v31 )
        {
          v27 = (int16_t)v31;
          v17 = GetHString_7A990(0xEBu);
          sprintf(v28, v17, v27);
        }
        else
        {
          v16 = GetHString_7A990(0x71u);
          sprintf(v28, v16);
        }
LABEL_65:
        v39 = 0;
        goto LABEL_71;
      case 8:
        v13 = 115;
LABEL_58:
        v10 = GetHString_7A990(v13);
        v39 = 0;
        goto LABEL_59;
      case 9:
        v28[0] = 0;
        goto LABEL_71;
      default:
        goto LABEL_71;
    }
  }
  v7 = word_19995C;
  if ( word_19995C == -1 && v2 )
  {
    v7 = ((uint8_t*)ships_197F9C) + 129 * v0;
    if ( !*(_BYTE *)(v7 + 100) )
    {
      v33 = 1;
      LOWORD(v7) = *(_WORD *)(v7 + 101);
      goto LABEL_19;
    }
    goto LABEL_20;
  }
  if ( word_19995C <= -1 || !v2 )
    goto LABEL_44;
  if ( byte_1992AD )
  {
    if ( !byte_1992AC )
    {
      LOWORD(v7) = word_19995C;
      goto LABEL_18;
    }
    if ( !IsStarExploredBy_79E32(currentPlayer_19999C, word_19995C) )
    {
      LOWORD(v7) = (uint8_t)byte_1992AC;
      v33 = 3;
      goto LABEL_19;
    }
    LOWORD(v7) = (uint8_t)byte_1992AC;
    v31 = v7;
    LOWORD(v7) = word_19995C;
    v33 = 2;
  }
  else
  {
    if ( byte_1992A8 )
    {
      v33 = 4;
      goto LABEL_44;
    }
    if ( byte_1992AA )
    {
      v33 = 5;
      goto LABEL_44;
    }
    if ( !byte_1992AE )
    {
      if ( byte_1992B5 )
        v33 = 8;
      goto LABEL_44;
    }
    if ( !IsStarExploredBy_79E32(currentPlayer_19999C, word_19995C) )
    {
      LOWORD(v7) = (uint8_t)byte_1992B1;
      v33 = 7;
      goto LABEL_19;
    }
    LOWORD(v7) = (uint8_t)byte_1992B1;
    v31 = v7;
    LOWORD(v7) = word_19995C;
    v33 = 6;
  }
  v32 = v7;
  goto LABEL_44;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19301E: using guessed type int16_t word_19301E;
// 19302C: using guessed type int16_t word_19302C;
// 19302E: using guessed type int16_t word_19302E;
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 1992A8: using guessed type char byte_1992A8;
// 1992AA: using guessed type char byte_1992AA;
// 1992AC: using guessed type char byte_1992AC;
// 1992AD: using guessed type char byte_1992AD;
// 1992AE: using guessed type char byte_1992AE;
// 1992B1: using guessed type char byte_1992B1;
// 1992B5: using guessed type char byte_1992B5;
// 19995C: using guessed type int16_t word_19995C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999CA: using guessed type int16_t word_1999CA;
// 199BAC: using guessed type int16_t word_199BAC;
// 199BB4: using guessed type int16_t word_199BB4;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BBE: using guessed type int dword_199BBE;
// 199BC6: using guessed type char byte_199BC6;
// 199F34: using guessed type char byte_199F34;
// 19C186: using guessed type int16_t word_19C186;
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (00071A17) --------------------------------------------------------
int16_t sub_71A17()
{
  int16_t v0; // ax
  int16_t v1; // ax

  if ( !sub_780D3() )
    return ResetMapFields_91A40();
  v0 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  v1 = sub_71465(v0);
  return sub_71A37(v1);
}
// 1999B8: using guessed type int16_t word_1999B8;


//----- (00071A37) --------------------------------------------------------
int16_t sub_71A37( int a1)
{
  int16_t v1; // ax
  int16_t result; // ax
  int16_t v4; // ax
  int16_t v5; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( byte_199F00 )
  {
    byte_199F20 = 0;
    byte_199BC7 = 0;
  }
  if ( a1 <= 9 )
  {
    byte_199BC6 = 1;
    dword_1932AC = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 56, lbxCachePool_193174);
    dword_199BC2 = dword_1932AC;
    dword_1932B0 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 52, lbxCachePool_193174);
    dword_199BBE = dword_1932B0;
    sub_7226A(a1);
    word_199BAC = word_19301C;
    word_199BAE = word_19301E;
    word_199BB2 = *(_WORD *)dword_199BBE;
    word_199BB0 = sub_711E6(a1);   /* wave 161: asm `mov word_191BB0, ax` */
    word_199BB4 = word_199962;
    v5 = word_199962 + *(_WORD *)(dword_199BBE + 2);
  }
  else
  {
    byte_199BC6 = 0;
    dword_1932CC = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 55, lbxCachePool_193174);
    dword_199BC2 = dword_1932CC;
    dword_193298 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 51, lbxCachePool_193174);
    dword_199BBE = dword_193298;
    word_199BAC = word_19301C;
    word_199BB2 = *(_WORD *)dword_193298;
    word_199BAE = word_19301E;
    word_199BB0 = sub_711E6(a1);   /* wave 161: asm 0x71ADA */
    dword_1932D4 = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 53, lbxCachePool_193174);
    word_199BB4 = *(_WORD *)(dword_1932D4 + 2);
    v5 = word_199BB4 + *(_WORD *)(dword_199BBE + 2);
  }
  word_199BBC = v5 + 4;
  result = word_199BB0;
  word_199BB8 = a1;
  word_199BBA = word_199BB0;
  if ( !byte_199BC7 )
    return sub_71C01();
  return result;
}
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 193174: using guessed type int lbxCachePool_193174;
// 193298: using guessed type int dword_193298;
// 1932AC: using guessed type int dword_1932AC;
// 1932B0: using guessed type int dword_1932B0;
// 1932CC: using guessed type int dword_1932CC;
// 1932D4: using guessed type int dword_1932D4;
// 199962: using guessed type int16_t word_199962;
// 199BAC: using guessed type int16_t word_199BAC;
// 199BAE: using guessed type int16_t word_199BAE;
// 199BB0: using guessed type int16_t word_199BB0;
// 199BB2: using guessed type int16_t word_199BB2;
// 199BB4: using guessed type int16_t word_199BB4;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BBA: using guessed type int16_t word_199BBA;
// 199BBC: using guessed type int16_t word_199BBC;
// 199BBE: using guessed type int dword_199BBE;
// 199BC2: using guessed type int dword_199BC2;
// 199BC6: using guessed type char byte_199BC6;
// 199BC7: using guessed type char byte_199BC7;
// 199F00: using guessed type char byte_199F00;
// 199F20: using guessed type char byte_199F20;


//----- (00071B0E) --------------------------------------------------------
int sub_71B0E( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  result = LoadShipColorPalette_585E0(a1, a2);
  byte_199F1D = 2;
  return result;
}
// 199F1D: using guessed type char byte_199F1D;


//----- (00071B1C) --------------------------------------------------------
char sub_71B1C()
{
  int16_t v0; // ax
  int v1; // ebx
  int16_t v2; // ax
  int16_t i; // cx
  unsigned int v4; // esi

  v0 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  v1 = (int16_t)GetShipListOwner_77FE9(v0);
  LOBYTE(v2) = currentPlayer_19999C;
  if ( v1 == currentPlayer_19999C )
  {
    for ( i = 0; i < 500; ++i )
    {
      v4 = *(int16_t *)((char *)&shipList_1975D4 + 5 * i);
      v2 = GetBit_1276F0((int)byte_199E05, v4);
      byte_1975D8[5 * i] = v2 && (LOBYTE(v2) = sub_8A16A(v4), (_BYTE)v2);
    }
  }
  return v2;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (00071B91) --------------------------------------------------------
int sub_71B91()
{
  int16_t v0; // ax
  int result; // eax
  int16_t i; // bx
  int v3; // eax
  int16_t v4; // dx

  v0 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  result = GetShipListOwner_77FE9(v0);
  if ( (_WORD)result == currentPlayer_19999C )
  {
    for ( i = 0; i < word_199BB8; ++i )
    {
      result = *(int16_t *)((char *)&word_197FC3 + 9 * i);
      if ( result != -1 )
      {
        v3 = 5 * result;
        v4 = *(int16_t *)((char *)&shipList_1975D4 + v3);
        if ( byte_1975D8[v3] )
          result = SetBit_127712((int)byte_199E05, v4);
        else
          result = ClearBit_12772A((int)byte_199E05, v4);
      }
    }
  }
  return result;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197FC3: using guessed type int16_t word_197FC3;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 199BB8: using guessed type int16_t word_199BB8;


//----- (00071C01) --------------------------------------------------------
int16_t sub_71C01()
{
  int16_t v0; // dx
  char v1; // al
  char v2; // al
  char v3; // al
  char v4; // al
  char v5; // al

  byte_19BEBC = 1;
  v1 = sub_71F35(word_199BB8);   /* wave 163: asm `mov byte_191BCA, al` */
  v0 = 0;
  byte_199BCA = v1;
  if ( v1 )
  {
    ++byte_19BEBC;
    v0 = *(_WORD *)(dword_1932A0 + 2);
  }
  v2 = sub_72346(word_199BB8);   /* wave 163 */
  byte_199BCB = v2;
  if ( v2 )
  {
    ++byte_19BEBC;
    v0 += *(_WORD *)(dword_193290 + 2);
  }
  v3 = sub_71DD8(word_199BB8);   /* wave 163 */
  byte_199BCC = v3;
  if ( v3 )
  {
    ++byte_19BEBC;
    v0 += *(_WORD *)(dword_1932B4 + 2);
  }
  v4 = sub_7209D(word_199BB8);   /* wave 163 */
  byte_199BC9 = v4;
  if ( v4 )
  {
    ++byte_19BEBC;
    v0 += *(_WORD *)(dword_1932C0 + 2);
  }
  v5 = sub_71CE7();   /* wave 163 */
  byte_199BC8 = v5;
  if ( v5 )
  {
    ++byte_19BEBC;
    v0 += *(_WORD *)(dword_193284 + 2);
  }
  word_199BB0 = word_199BBA + v0;
  return sub_721EB();
}
// 193284: using guessed type int dword_193284;
// 193290: using guessed type int dword_193290;
// 1932A0: using guessed type int dword_1932A0;
// 1932B4: using guessed type int dword_1932B4;
// 1932C0: using guessed type int dword_1932C0;
// 199BB0: using guessed type int16_t word_199BB0;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BBA: using guessed type int16_t word_199BBA;
// 199BC8: using guessed type char byte_199BC8;
// 199BC9: using guessed type char byte_199BC9;
// 199BCA: using guessed type char byte_199BCA;
// 199BCB: using guessed type char byte_199BCB;
// 199BCC: using guessed type char byte_199BCC;
// 19BEBC: using guessed type char byte_19BEBC;


//----- (00071CE7) --------------------------------------------------------
/* wave 163: RETURNS CH - asm `xor ch,ch` on entry, `mov ch, al` after
   sub_79D40 and `mov al, ch` before the jump to the shared epilogue
   at 0x7086E. */
char sub_71CE7()
{
  char result; // ch
  _BOOL1 v0; // cl
  int16_t i; // bx
  int v2; // esi
  int v3; // edi
  int16_t v4; // [esp+0h] [ebp-8h]
  int16_t v5; // [esp+4h] [ebp-4h]

  result = 0;   /* asm `xor ch, ch` */
  if ( word_1999B8 != -1 )
  {
    v5 = *(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[word_1999B8]);
    v4 = FindStarAt_7A3E3(ships_197F9C[v5].x, ships_197F9C[v5].y);
    if ( v4 != -1 )
    {
      v0 = 0;
      for ( i = 0; i < numShips_199994 && !v0; ++i )
      {
        v2 = 129 * i;
        if ( *(char *)(v2 + ((uint8_t*)ships_197F9C) + 100) < 3 && sub_78182(v5) )
        {
          v3 = 129 * v5;
          if ( (uint16_t)DecodeShipLocation_78E07(*(int16_t *)(v3 + ((uint8_t*)ships_197F9C) + 101)) != numStars_19999A
            && *(_WORD *)(((uint8_t*)ships_197F9C) + v2 + 103) == *(_WORD *)(v3 + ((uint8_t*)ships_197F9C) + 103) )
          {
            v0 = *(_WORD *)(((uint8_t*)ships_197F9C) + v2 + 105) == *(_WORD *)(v3 + ((uint8_t*)ships_197F9C) + 105);
          }
        }
      }
      if ( v0 )
        result = g_orion150   /* 1.50 071DBC, 71DCA: sub_1E15F8 edi = the player of leader v5, sub_1E1611 = sub_79D50(edi, eax) */
               ? sub_79D50((int)(intptr_t)((uint8_t*)players_197F98 + 3753 * ships_197F9C[v5].owner), 113 * v4 + ((uint8_t*)stars_19306C))
               : sub_79D40(113 * v4 + ((uint8_t*)stars_19306C));   /* asm `mov ch, al` */
    }
  }
  return result;   /* wave 163: asm `mov al, ch` at loc_71DD1 */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19306C: using guessed type int stars_19306C;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (00071DD8) --------------------------------------------------------
/* wave 163: RETURNS [ebp+var_4] (= v12), or zero when `word_1999B8 == -1`
   (asm `xor al,al` at 0x71DEE). */
char sub_71DD8( int a1)
{
  int16_t v1; // bx
  int v2; // edx
  int16_t v3; // cx
  int16_t v4; // dx
  _BOOL1 v5; // al
  _BOOL1 v6; // al
  int16_t i; // si
  int16_t j; // cx
  _BOOL1 v10; // [esp+8h] [ebp-Ch]
  char v11; // [esp+Ch] [ebp-8h]
  char v12; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  v12 = 0;   /* asm `xor al, al` on the early branch at 0x71DEE */
  if ( word_1999B8 != -1 )
  {
    v1 = fleetHeads_192248[word_1999B8];
    v2 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
    v3 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * v1));
    v4 = (uint16_t)ships_197F9C[v2].star;
    v12 = 0;
    v5 = v4 > -1 && v4 < 500;
    v10 = v5;
    v6 = v4 > 1000 && v4 < 1072;
    if ( v6 )
      v4 -= 1000;
    if ( v3 == currentPlayer_19999C && (v10 || v6 && !g_orion150) && stars_19306C[v4].colonizePlayer == currentPlayer_19999C )   /* 1.50 71E78: nop / jmp */
    {
      for ( i = 0; i < a1 && !v12 && v1 > -1; ++i )
      {
        if ( ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + 5 * v1)].design.type == 4 )
        {
          v11 = 0;
          for ( j = 0; j < 5 && !v11; ++j )
          {
            if ( sub_7022D((uint16_t)stars_19306C[v4].planetIndex[j]) )
            {
              v11 = 1;
              v12 = 1;
            }
          }
        }
        v1 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v1);
      }
    }
  }
  return v12;   /* wave 163: asm `mov al, [ebp+var_4]` at loc_71F2D */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19306C: using guessed type int stars_19306C;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (00071F35) --------------------------------------------------------
/* wave 163: RETURNS [ebp+var_8] (= v13), or zero when `word_1999B8 == -1`
   (asm `xor dl,dl` at 0x71F4B, then `mov al, dl`). */
char sub_71F35( int a1)
{
  int16_t v1; // bx
  int v2; // edx
  int16_t v3; // cx
  int16_t v4; // dx
  _BOOL1 v5; // al
  _BOOL1 v6; // ah
  _BOOL1 v7; // al
  int16_t i; // si
  int v9; // ecx
  int16_t j; // cx
  char v12; // [esp+8h] [ebp-Ch]
  char v13; // [esp+Ch] [ebp-8h]

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  v13 = 0;   /* asm `xor dl, dl` on the early branch at 0x71F4B */
  if ( word_1999B8 != -1 )
  {
    v1 = fleetHeads_192248[word_1999B8];
    v2 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
    v3 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * v1));
    v4 = (uint16_t)ships_197F9C[v2].star;
    v13 = 0;
    v5 = v4 > -1 && v4 < 500;
    v6 = v5;
    v7 = v4 > 1000 && v4 < 1072;
    if ( v7 )
      v4 -= 1000;
    if ( v3 == currentPlayer_19999C && (v6 || v7) && stars_19306C[v4].colonizePlayer == currentPlayer_19999C )
    {
      for ( i = 0; i < a1 && !v13 && v1 > -1; ++i )
      {
        v9 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
        GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * v1));
        if ( ships_197F9C[v9].design.type == 1 )
        {
          v12 = 0;
          for ( j = 0; j < 5 && !v12; ++j )
          {
            if ( sub_714A1((uint16_t)stars_19306C[v4].planetIndex[j]) )
            {
              v12 = 1;
              v13 = 1;
            }
          }
        }
        v1 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v1);
      }
    }
  }
  return v13;   /* wave 163: asm `mov dl, [ebp+var_8]` at loc_72093 */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19306C: using guessed type int stars_19306C;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (0007209D) --------------------------------------------------------
/* wave 163: RETURNS [ebp+var_8]. The port was also missing the WHOLE
   trailing block (0x721BD - 0x721DF) and the return value of FindStarAt_7A3E3
   (asm `mov edx, eax` at 0x72140). */
char sub_7209D( int a1)
{
  char result; // [ebp-8h]
  _BOOL1 v1; // bl
  int16_t v2; // cx
  int16_t v3; // si
  int16_t v4; // di
  int16_t v5; // dx
  _BOOL1 v6; // al
  _BOOL1 v7; // bh
  _BOOL1 v8; // al
  int16_t i; // di
  int v10; // esi
  int v11; // eax
  _BOOL1 v13; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_10 (word ptr): read as a word */
  v1 = 0;
  result = 0;   /* asm `xor al,al` on the early branch at 0x720B5 */
  if ( word_1999B8 != -1 )
  {
    v2 = fleetHeads_192248[word_1999B8];
    v3 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v2);
    v4 = GetShipOwner_77FF5(v3);
    v5 = (uint16_t)ships_197F9C[v3].star;
    result = v1;   /* asm `mov [ebp+var_8], bl` at 0x720F1 */
    v6 = v5 > -1 && v5 < 500;
    v7 = v6;
    v8 = v5 > 1000 && v5 < 1072;
    v13 = v8;
    if ( v8 )
      v5 = FindStarAt_7A3E3(ships_197F9C[v3].x, ships_197F9C[v3].y);   /* asm `mov edx, eax` */
    if ( v4 == currentPlayer_19999C && (v7 || v13) )
    {
      for ( i = 0; i < a1 && !v1 && v2 > -1; ++i )
      {
        v10 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v2);
        v11 = 129 * v10 + ((uint8_t*)ships_197F9C);
        if ( !*(_BYTE *)(v11 + 17) && *(char *)(v11 + 100) < 3 )
          v1 = GetShipOwner_77FF5(v10) == currentPlayer_19999C;
        v2 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v2);
      }
      /* wave 163: block 0x721BD - 0x721DF that the port was missing */
      if ( v1 && ((stars_19306C[v5].ignoreCombatShips >> currentPlayer_19999C) & 1) != 0 )
        result = 1;
    }
  }
  return result;   /* wave 163: asm `mov al, [ebp+var_8]` at loc_721E3 */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19306C: using guessed type int stars_19306C;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (000721EB) --------------------------------------------------------
int16_t sub_721EB()
{
  int v0; // eax

  word_19301A = word_199BB2;
  word_193018 = word_199BB0;
  if ( word_199BAC + word_199BB2 > 527 )
  {
    word_199BAC = 527 - word_199BB2;
    word_19301C = 527 - word_199BB2;
  }
  v0 = word_199BAE + word_199BB0;
  if ( v0 > 421 )
  {
    LOWORD(v0) = word_199BB0;
    word_199BAE = 421 - word_199BB0;
    word_19301E = 421 - word_199BB0;
  }
  return v0;
}
// 193018: using guessed type int16_t word_193018;
// 19301A: using guessed type int16_t word_19301A;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 199BAC: using guessed type int16_t word_199BAC;
// 199BAE: using guessed type int16_t word_199BAE;
// 199BB0: using guessed type int16_t word_199BB0;
// 199BB2: using guessed type int16_t word_199BB2;


//----- (0007226A) --------------------------------------------------------
void sub_7226A( int a1)
{
  int v2; // eax
  int16_t v3; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = (a1 - 1) / 3 + 1;
  if ( v2 > 3 )
    LOWORD(v2) = 3;
  word_199962 = sub_71198(v2);
  word_193018 = sub_711E6(a1);   /* wave 161: asm `mov word_18B018, ax` */
}
// 193018: using guessed type int16_t word_193018;
// 199962: using guessed type int16_t word_199962;


//----- (0007229E) --------------------------------------------------------
void sub_7229E( int a1, int a2)
{
  int16_t i; // cx
  int v4; // edx
  int16_t v5; // di
  int16_t v6; // [esp+0h] [ebp-8h]

  for ( i = 0; ; ++i )
  {
    if ( i >= word_199BB8 )
    {
      byte_199F08 = a1;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x6FF02 je epilog funkce */
    }
    v4 = 5 * *(int16_t *)((char *)&word_197FC3 + 9 * i);
    v5 = *(int16_t *)((char *)&shipList_1975D4 + v4);
    v6 = *(int16_t *)((char *)&word_197FC3 + 9 * i);
    if ( GetShipOwner_77FF5(v5) == currentPlayer_19999C )
    {
      if ( !a1 )
      {
        byte_1975D8[v4] = 0;
        continue;
      }
      if ( a1 == 1 && a2 && sub_724CF(v5) )
        goto LABEL_12;
      if ( a1 == 1 && !a2 && sub_8A16A(v5) )
        break;
    }
LABEL_13:
    ;
  }
  v4 = 5 * v6;
LABEL_12:
  byte_1975D8[v4] = 1;
  goto LABEL_13;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197FC3: using guessed type int16_t word_197FC3;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BB8: using guessed type int16_t word_199BB8;
// 199F08: using guessed type char byte_199F08;


//----- (00072346) --------------------------------------------------------
/* wave 163: RETURNS [ebp+var_C] (= v13), or zero when `word_1999B8 == -1`
   (asm `xor al,al` at 0x7235C). */
char sub_72346( int a1)
{
  int16_t v1; // cx
  int16_t v2; // bx
  int16_t v3; // si
  int16_t v4; // dx
  _BOOL1 v5; // al
  int16_t i; // si
  int v8; // ebx
  int16_t j; // bx
  int v10; // eax
  int16_t *v11; // eax
  char v13; // [esp+8h] [ebp-Ch]
  _BOOL1 v14; // [esp+Ch] [ebp-8h]
  char v15; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  v13 = 0;   /* asm `xor al, al` on the early branch at 0x7235C */
  if ( word_1999B8 != -1 )
  {
    v1 = fleetHeads_192248[word_1999B8];
    v2 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
    v3 = GetShipOwner_77FF5(v2);
    v4 = (uint16_t)ships_197F9C[v2].star;
    v13 = 0;
    v5 = v4 > -1 && v4 < 500;
    v14 = v5;
    if ( v4 > 1000 && v4 < 1072 )
      v4 = FindStarAt_7A3E3(ships_197F9C[v2].x, ships_197F9C[v2].y);
    if ( v3 == currentPlayer_19999C && v14 )
    {
      for ( i = 0; i < a1 && !v13 && v1 > -1; ++i )
      {
        v8 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
        GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * v1));
        if ( ships_197F9C[v8].design.type == 2 )
        {
          v15 = 0;
          for ( j = 0; j < 5 && !v15; ++j )
          {
            v10 = stars_19306C[v4].planetIndex[j];
            if ( v10 != -1 )
            {
              v11 = (int16_t *)(17 * v10 + (uint8_t*)planets_1930D4);
              if ( *v11 != -1 && (int8_t)colonies_192B18[*v11].owner == currentPlayer_19999C )
              {
                v15 = 1;
                v13 = 1;
              }
            }
          }
        }
        v1 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v1);
      }
    }
  }
  return v13;   /* wave 163: asm `mov al, [ebp+var_C]` at loc_724C7 */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (000724CF) --------------------------------------------------------
_BOOL1 sub_724CF( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return sub_8A16A(a1) && !byte_199F33;
}
// 199F33: using guessed type char byte_199F33;


//----- (000724E8) --------------------------------------------------------
int sub_724E8(int a1, int a2)
{
  int16_t v3; // ax
  int result; // eax
  int16_t v5; // dx

  *(_WORD *)(a1 + 10) = 3;
  *(_WORD *)(a1 + 14) = 102;
  *(_WORD *)(a1 + 12) = 0;
  *(_WORD *)(a1 + 8) = a2;
  v3 = GetScrollThumbPos_A00F1((_WORD *)a1);
  *(_WORD *)(a1 + 6) = v3;
  result = v3 / 2;
  *(_WORD *)(a1 + 2) = -1;
  *(_BYTE *)(a1 + 24) = 2;
  v5 = *(_WORD *)(a1 + 14);
  *(_BYTE *)(a1 + 26) = 1;
  dword_1975C4 = a1;
  *(_WORD *)a1 = v5 - result;
  return result;
}
// 1975C4: using guessed type int dword_1975C4;


//----- (0007252F) --------------------------------------------------------
char sub_7252F( int a1)
{
  int v2; // eax
  char v3; // bl
  int16_t i; // dx

  v2 = word_1999FE + word_1999FC;
  v3 = 0;
  if ( word_199BB8 <= v2 )
    LOWORD(v2) = word_199BB8;
  for ( i = word_1999FC; i < (int16_t)v2; ++i )
  {
    if ( a1 == *(int16_t *)((char *)&word_197FC1 + 9 * i) )
      return byte_1975D8[5 * *(int16_t *)((char *)&word_197FC3 + 9 * i)];
  }
  return v3;
}
// 197FC1: using guessed type int16_t word_197FC1;
// 197FC3: using guessed type int16_t word_197FC3;
// 1999FC: using guessed type int16_t word_1999FC;
// 1999FE: using guessed type int16_t word_1999FE;
// 199BB8: using guessed type int16_t word_199BB8;


//----- (00072590) --------------------------------------------------------
int sub_72590()
{
  int result; // eax

  if ( byte_199BC6 )
  {
    dword_1932AC = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 56, lbxCachePool_193174);
    dword_199BC2 = dword_1932AC;
    result = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 52, lbxCachePool_193174);
    dword_1932B0 = result;
  }
  else
  {
    dword_1932CC = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 55, lbxCachePool_193174);
    dword_199BC2 = dword_1932CC;
    result = LbxCacheLoad_127C27((int)aBuffer0Lbx_0, 51, lbxCachePool_193174);
    dword_193298 = result;
  }
  dword_199BBE = result;
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 193298: using guessed type int dword_193298;
// 1932AC: using guessed type int dword_1932AC;
// 1932B0: using guessed type int dword_1932B0;
// 1932CC: using guessed type int dword_1932CC;
// 199BBE: using guessed type int dword_199BBE;
// 199BC2: using guessed type int dword_199BC2;
// 199BC6: using guessed type char byte_199BC6;


//----- (00072617) --------------------------------------------------------
_BOOL1 sub_72617()
{
  _BYTE v1[1000]; // [esp+0h] [ebp-3E8h] BYREF

  return sub_918D5(2) && (int16_t)BuildPlayerShipList_7802A((int)v1, 500, 0xFF) > 0;
}


//----- (00072651) --------------------------------------------------------
_BOOL1 IsFleetOwnedByCurrentPlayer_72651( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return (uint16_t)GetShipListOwner_77FE9(*(int16_t *)((char *)&word_197FC3 + 9 * a1)) == (uint16_t)currentPlayer_19999C;
}
// 197FC3: using guessed type int16_t word_197FC3;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0007267D) --------------------------------------------------------
int64_t sub_7267D(
        _WORD *a1,
        _WORD *a2,
        _WORD *a3,
        uint16_t *a4,
        _WORD *a5,
        _WORD *a6,
        uint16_t *a7,
        uint16_t *a8,
        _WORD *a9,
        int16_t *a10)
{
  uint16_t v12; // ax
  _WORD *v13; // ecx
  uint16_t v14; // ax
  _WORD *v15; // ecx
  int v16; // eax
  uint16_t v17; // ax
  uint16_t *v18; // edx
  int16_t v20; // [esp+8h] [ebp-14h] BYREF
  int v21; // [esp+Ch] [ebp-10h]
  int v22; // [esp+10h] [ebp-Ch]
  int v23; // [esp+14h] [ebp-8h]
  int v24; // [esp+18h] [ebp-4h]

  v24 = 605;
  v23 = 86;
  v21 = 14;
  v22 = 234;
  if ( word_199912 <= 0 || word_199932 != currentPlayer_19999C || byte_19BED1 == 1 )
  {
    byte_199EF9 = 0;
    *a2 = -1000;
  }
  else
  {
    byte_199EF9 = 1;
    *a2 = (uint16_t)AddButtonField_1151B0(549, 380, (int)&unk_1792C8, (_WORD *)dword_192B20, aS_32, 40);
  }
  if ( word_19992E <= 0 || word_199932 != currentPlayer_19999C || byte_19BED1 == 1 )
  {
    byte_199EFB = 0;
    *a9 = -1000;
  }
  else
  {
    byte_199EFB = 1;
    *a9 = (uint16_t)AddButtonField_1151B0(348, 380, (int)&unk_1792C8, (_WORD *)dword_192B48, &off_1792C9, 40);
  }
  *a3 = (uint16_t)AddButtonField_1151B0(556, 430, (int)&unk_1792C8, (_WORD *)dword_192B4C, (_BYTE *)&off_1792C9 + 2, 40);
  *a4 = -1000;
  *a5 = -1000;
  *a7 = -1000;
  *a6 = -1000;
  if ( g_orion150 ? word_19BECE >= 0 : word_19BECE > 0 )   /* 1.50 727B7: jl */
  {
    if ( word_19992E > 20 )
    {
      v12 = (uint16_t)AddButtonField_1151B0(606, 59, (int)&unk_1792C8, (_WORD *)dword_192B5C, byte_1792CD, 40);
      v13 = (_WORD *)dword_192B34;
      *a4 = v12;
      *a5 = (uint16_t)AddButtonField_1151B0(605, 325, (int)&unk_1792C8, v13, byte_1792CF, 40);
    }
    v14 = (uint16_t)AddButtonField_1151B0(19, 249, (int)&unk_1792C8, (_WORD *)dword_192B64, byte_1792D1, 40);
    v15 = (_WORD *)dword_192B3C;
    *a7 = v14;
    *a6 = (uint16_t)AddButtonField_1151B0(283, 249, (int)&unk_1792C8, v15, byte_1792D3, 40);
  }
  v16 = dword_1975C4;
  *(_WORD *)(dword_1975C4 + 18) = *a5;
  *(_WORD *)(v16 + 16) = *a4;
  if ( byte_19BED1 == 2 )
  {
    byte_19BED1 = 2;
    *a1 = 0;
  }
  else
  {
    *a1 = AddHiddenField_11438B(441, 380, *(_WORD *)dword_192B2C + 441, *(_WORD *)(dword_192B2C + 2) + 380, byte_1792D5, 41);
  }
  if ( sub_74F14() )
  {
    v17 = (uint16_t)AddButtonField_1151B0(342, 430, (int)&unk_1792C8, (_WORD *)dword_192B58, byte_1792D7, 40);
    v18 = a8;
    byte_199EF7 = 1;
  }
  else
  {
    v17 = AddHiddenField_11438B(342, 430, *(_WORD *)dword_192B58 + 342, *(_WORD *)(dword_192B58 + 2) + 430, &unk_1792C8, 41);
    v18 = a8;
    byte_199EF7 = 0;
  }
  *v18 = v17;
  sub_755D2_131();   /* 1.50 72940: not hooked */
  if ( word_1999D8 > -1 )
  {
    sub_75B80(a10, v24, v23, v21, v22);
    *(_WORD *)(dword_1975C4 + 8) = (uint8_t)byte_199EFC;
  }
  sub_9023B(15, 52, 305, 182, 0, 0, 0, 0, 1, &v20, (int)word_190178, &word_19997A);
  word_19C18C = AddHiddenField_11438B(0, 470, 10, 479, &unk_1792C8, 41);
  if ( !g_orion150 && word_19BECE <= 0 )   /* 1.50 729D7: nop */
  {
    word_19BEC8 = -1000;
    word_19BECA = -1000;
  }
  else
  {
    word_19BEC8 = AddToggleButtonField_11523B(425, 435, (int)&unk_1792C8, (_WORD *)dword_19BEC4, (int)&word_19990C, byte_1792D9, 41);
    word_19BECA = AddToggleButtonField_11523B(487, 435, (int)&unk_1792C8, (_WORD *)dword_19BEC0, (int)&word_19990A, byte_1792DB, 41);
  }
  return AddHiddenField_11438B(0, 0, 639, 479, &unk_1792C8, 0);
}
// 1792C9: using guessed type _UNKNOWN *off_1792C9;
// 1792CD: using guessed type _BYTE byte_1792CD[2];
// 1792CF: using guessed type _BYTE byte_1792CF[2];
// 1792D1: using guessed type _BYTE byte_1792D1[2];
// 1792D3: using guessed type _BYTE byte_1792D3[2];
// 1792D5: using guessed type _BYTE byte_1792D5[2];
// 1792D7: using guessed type _BYTE byte_1792D7[2];
// 1792D9: using guessed type _BYTE byte_1792D9[2];
// 1792DB: using guessed type _BYTE byte_1792DB[2];
// 190178: using guessed type int16_t word_190178[72];
// 192B20: using guessed type int dword_192B20;
// 192B2C: using guessed type int dword_192B2C;
// 192B34: using guessed type int dword_192B34;
// 192B3C: using guessed type int dword_192B3C;
// 192B48: using guessed type int dword_192B48;
// 192B4C: using guessed type int dword_192B4C;
// 192B58: using guessed type int dword_192B58;
// 192B5C: using guessed type int dword_192B5C;
// 192B64: using guessed type int dword_192B64;
// 1975C4: using guessed type int dword_1975C4;
// 19990A: using guessed type int16_t word_19990A;
// 19990C: using guessed type int16_t word_19990C;
// 199912: using guessed type int16_t word_199912;
// 19992E: using guessed type int16_t word_19992E;
// 199932: using guessed type int16_t word_199932;
// 19997A: using guessed type int16_t word_19997A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999D8: using guessed type int16_t word_1999D8;
// 199EF7: using guessed type char byte_199EF7;
// 199EF9: using guessed type char byte_199EF9;
// 199EFB: using guessed type char byte_199EFB;
// 199EFC: using guessed type char byte_199EFC;
// 19BEC0: using guessed type int dword_19BEC0;
// 19BEC4: using guessed type int dword_19BEC4;
// 19BEC8: using guessed type int16_t word_19BEC8;
// 19BECA: using guessed type int16_t word_19BECA;
// 19BECE: using guessed type int16_t word_19BECE;
// 19BED1: using guessed type char byte_19BED1;
// 19C18C: using guessed type int16_t word_19C18C;


//----- (00072A65) --------------------------------------------------------
int sub_72A65()
{
  /* vlna 154: adresa z alokatoru, ne int - drive `(int)` orezavalo na x64 */  dword_192B24 = (intptr_t)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3250);
  dword_192B68 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 250);
  dword_192B6C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 500);
  dword_193188 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 134);
  dword_1975C4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 29);
  memset(dword_1975C4, 0, 29);
  return GetRemainingBlockSpace_111499(mainPool_192ED4);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B24: using guessed type int dword_192B24;
// 192B68: using guessed type int dword_192B68;
// 192B6C: using guessed type int dword_192B6C;
// 192ED4: using guessed type int mainPool_192ED4;
// 193188: using guessed type int dword_193188;
// 1975C4: using guessed type int dword_1975C4;


//----- (00072AE4) --------------------------------------------------------
int16_t sub_72AE4(intptr_t a1, _WORD *a2)
{
  intptr_t v2; // esi   /* vlna 154: drzi ukazatel na buffer */
  int16_t i; // bx

  v2 = a1;
  *a2 = 0;
  for ( i = 0; i < word_19992E; ++i )
  {
    a1 = dword_192B24 + 13 * i;
    if ( *(int16_t *)(a1 + 11) > -1 && *(int16_t *)(a1 + 11) < 500 && *(_BYTE *)(a1 + 4) )
    {
      LOWORD(a1) = *(_WORD *)(a1 + 11);
      *(_WORD *)(v2 + 2 * (int16_t)(*a2)++) = a1;
    }
  }
  return a1;
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;


//----- (00072B33) --------------------------------------------------------
char sub_72B33(int a1, int a2, int a3)
{
  int16_t v4; // ax
  int16_t v5; // ax
  int16_t v6; // si
  int16_t v7; // bx
  int v8; // eax
  int v9; // ebx
  int v10; // eax
  int16_t i; // di
  int v12; // ebx
  int v13; // eax
  int16_t v14; // di
  int v15 = 0; // eax
  unsigned int v16; // eax
  int v17; // ebx
  int v18; // eax
  int16_t v19; // dx
  int16_t j; // dx
  int v21; // ebx
  int v22; // edi
  int16_t v23; // ax
  int v24; // ebx
  char *v25; // edi
  char *v26; // edi
  char *v27; // esi
  char *v28; // edi
  char *v29; // edi
  int16_t *v31; // [esp-4h] [ebp-2BEh] BYREF
  _BYTE v32[500]; // [esp+0h] [ebp-2BAh] BYREF
  char v33[200]; // [esp+1F4h] [ebp-C6h] BYREF
  _WORD v34[26]; // [esp+2BCh] [ebp+2h] BYREF
  _WORD v35[26]; // [esp+2F0h] [ebp+36h] BYREF
  int v36; // [esp+324h] [ebp+6Ah]
  int v37; // [esp+328h] [ebp+6Eh]
  int v38; // [esp+32Ch] [ebp+72h]
  unsigned int v39; // [esp+330h] [ebp+76h]
  int k; // [esp+334h] [ebp+7Ah]
  char v41; // [esp+338h] [ebp+7Eh]

  v38 = a2;
  v41 = a3;
  memset(v34, -1, 50);
  memset(v35, 0, 50);
  v4 = *(char *)(a1 + 99);
  v37 = 0;
  v5 = sub_5709F(v4);   /* vlna 150: asm `movsx edx, ax; cmp edx, -1` */
  v6 = 0;
  if ( v5 > -1 && v5 < 6 )
  {
    v7 = word_17FFE8[5 * v5];
    if ( !sub_78457(v7, v38) )
    {
      v6 = 1;
      v34[0] = v7;
    }
  }
  if ( g_orion150 && *(char *)(a1 + 18) > 0 )   /* 1.50 072BAC: sub_1E2E0D - the crew tech too */
  {
    int16_t t = *(int16_t *)((char *)&word_17F6A7 + 59 * *(uint8_t *)(a1 + 18));

    if ( !sub_78457(t, v38) )
      v34[v6++] = t;
  }
  if ( (!g_orion150 || *(char *)(a1 + 19) > 0) && !sub_78457(word_17FE76[23 * *(uint8_t *)(a1 + 19)], v38) )
  {
    v8 = v6++;
    v34[v8] = word_17FE76[23 * *(uint8_t *)(a1 + 19)];
  }
  if ( (!g_orion150 || *(char *)(a1 + 21) > 0) && !sub_78457(word_17FDF2[11 * *(uint8_t *)(a1 + 21)], v38) )   /* 1.50 072BDE: sub_1E2E52 */
  {
    v9 = v6++;
    v34[v9] = word_17FDF2[11 * *(uint8_t *)(a1 + 21)];
  }
  if ( (!g_orion150 || *(char *)(a1 + 22) > 0)   /* 1.50 072C10: sub_1E2E68 */
    && !sub_78457(*(int16_t *)((char *)&word_17F63E + 15 * *(uint8_t *)(a1 + 22)), v38) )
  {
    v10 = v6++;
    v34[v10] = *(int16_t *)((char *)&word_17F63E + 15 * *(uint8_t *)(a1 + 22));
  }
  for ( i = 0; i < 8; ++i )
  {
    v12 = a1 + 8 * i;
    if ( *(int16_t *)(v12 + 28) > 0 && !sub_78457(word_17F80D[14 * *(int16_t *)(v12 + 28)], v38) )
    {
      v13 = v6++;
      v34[v13] = word_17F80D[14 * *(int16_t *)(v12 + 28)];
    }
  }
  v14 = 1;
  v36 = a1 + 23;
  do
  {
    LOWORD(v15) = GetBit_1276F0(v36, v14);
    if ( (_WORD)v15 )
    {
      LOBYTE(v15) = sub_78457(*(int16_t *)((char *)&word_17EEE6 + 47 * v14), v38);
      if ( !(_BYTE)v15 )
      {
        v15 = v6++;
        v34[v15] = *(int16_t *)((char *)&word_17EEE6 + 47 * v14);
      }
    }
    ++v14;
  }
  while ( v14 < 39 );
  if ( v6 > 0 )
  {
    CopyHString_8F6DF(0x74u, v33);
    sprintf(v32, v33, a1);
    v16 = Random_1247A0(v6);
    v39 = v16 - 1;
    v17 = (int16_t)(v16 - 1);
    v18 = (int16_t)v37;
    v19 = v34[v17];
    ++v37;
    v35[v18] = v19;
    for ( j = 0; j < v6; ++j )
    {
      if ( j != (_WORD)v39 )
      {
        v21 = (int16_t)v37;
        v22 = 25 - 5 * ((int16_t)v37 - 1);
        if ( (int)(Random_1247A0(0x64u) - 1) < v22 )
        {
          v23 = v34[j];
          ++v37;
          v35[v21] = v23;
        }
      }
    }
    for ( k = 0; (int16_t)k < (int16_t)v37; ++k )
    {
      if ( v35[(int16_t)k] && !(g_orion150 && Hook150_InList(v35, (int16_t)k, v35[(int16_t)k])) )   /* 1.50 072D79: sub_1E2E7E - no doubles */
      {
        v24 = 13 * (int16_t)v35[(int16_t)k];
        GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * (int16_t)v38, v35[(int16_t)k], (int)v32);
        v31 = (int16_t *)v32;
        v25 = (char *)v32 - 1;   /* vlna 124: cil je sousedni buffer v32, ne &v31 */
        do
          ++v25;
        while ( *v25 );
        strcpy(v25, byte_1792DD);
        v31 = (int16_t *)v32;
        v26 = (char *)v32 - 1;   /* vlna 124: cil je sousedni buffer v32, ne &v31 */
        do
          ++v26;
        while ( *v26 );
        strcpy(v26, "^ ");
        v27 = (char *)(intptr_t)*(int *)((char *)&off_17E079 + v24);
        v31 = (int16_t *)v32;
        v28 = (char *)v32 - 1;   /* vlna 124: cil je sousedni buffer v32, ne &v31 */
        do
          ++v28;
        while ( *v28 );
        strcpy(v28, v27);
        v31 = (int16_t *)v32;
        v29 = (char *)v32 - 1;   /* vlna 124: cil je sousedni buffer v32, ne &v31 */
        do
          ++v29;
        while ( *v29 );
        strcpy(v29, "\n");
      }
    }
    v31 = &textBuffer_18FF78;
    strcpy((char *)&textBuffer_18FF78, (char *)a1);
    if ( v41 )
      LOBYTE(v15) = ShowMessageByType_7A25F(&byte_199EFE, (int)v32, 2);
  }
  return v15;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17F63E: using guessed type int16_t word_17F63E;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17FDF2: using guessed type int16_t word_17FDF2[];
// 17FE76: using guessed type int16_t word_17FE76[];
// 17FFE8: using guessed type int16_t word_17FFE8[];
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199EFE: using guessed type char byte_199EFE;


//----- (00072E61) --------------------------------------------------------
int GetSelectedShipsScrapValue_72E61()
{
  int v0; // ebx
  int16_t i; // dx
  int v2; // ecx

  v0 = 0;
  for ( i = 0; i < word_19992E; ++i )
  {
    v2 = 13 * i;
    if ( *(_BYTE *)(v2 + dword_192B24 + 4) )
      v0 += GetShipScrapValue_EDDD8(((uint8_t*)ships_197F9C) + 129 * *(int16_t *)(v2 + dword_192B24 + 11));
  }
  return v0;
}
// 192B24: using guessed type int dword_192B24;
// 197F9C: using guessed type int ships_197F9C;
// 19992E: using guessed type int16_t word_19992E;


//----- (00072EA6) --------------------------------------------------------
int sub_72EA6(int a1)
{
  int16_t v2; // ax
  int result; // eax
  int16_t v4; // dx

  *(_WORD *)(a1 + 10) = 5;
  *(_WORD *)(a1 + 14) = 234;
  v2 = GetScrollThumbPos_A00F1((_WORD *)a1);
  *(_WORD *)(a1 + 6) = v2;
  result = v2 / 2;
  *(_WORD *)(a1 + 2) = -1;
  *(_BYTE *)(a1 + 24) = 0;
  v4 = *(_WORD *)(a1 + 14);
  *(_BYTE *)(a1 + 26) = 1;
  *(_WORD *)a1 = v4 - result;
  return result;
}


//----- (00072EDF) --------------------------------------------------------
int ShowCannotReceiveOrders_72EDF(int a1)
{
  char *v1; // eax
  int64_t v2; // rax
  int result; // eax
  _BYTE v5[80]; // [esp+0h] [ebp-50h] BYREF

  v1 = GetHString_7A990(0x75u);
  v2 = sprintf(v5, v1, a1);
  result = ShowMessageByType_7A25F(&byte_199EFE, (int)(intptr_t)v5, 0);
  word_19BECC = -1;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199EFE: using guessed type char byte_199EFE;
// 19BECC: using guessed type int16_t word_19BECC;


//----- (00072F19) --------------------------------------------------------
int sub_72F19()
{
  int16_t v0; // dx
  int16_t v1; // ax
  int v2; // ebx
  int result; // eax

  v0 = fleetHeads_192248[word_1999D8];
  v1 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * v0));
  if ( v1 >= 8 )
    v2 = dword_192B70[(int16_t)(v1 - 8)];
  else
    v2 = dword_18F948[players_197F98[v1].color];
  result = (int16_t)sub_74F51(v0);
  if ( (int16_t)result != -1 )
    return FlicDraw_12A478(word_1906C8[6 * (int16_t)result], word_1906CA[6 * (int16_t)result], v2);
  return result;
}
// 18F948: using guessed type int dword_18F948[8];
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B70: using guessed type int dword_192B70[7];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1999D8: using guessed type int16_t word_1999D8;


//----- (00072F92) --------------------------------------------------------
int DrawFleetsScreen_72F92( int a1)
{
  void (*v1)(); // edx
  int v2; // ebx
  int16_t v3; // cx
  intptr_t v4; // eax   /* vlna 154 */
  char v5; // cl
  int v6; // ebx
  int result; // eax
  char v8; // [esp+4h] [ebp-4h]

  if ( byte_199EFE || word_19994C )
  {
    ResetWindow_128BE7();
    Fill_128C32(0, 0, 639, 479, 0);
    FlicDraw_12A478(0, 0, dword_192B1C);
    sub_737A2();
    CopyOffToBack_124DEC();
    if ( byte_199EFE )
      byte_199EFE = 0;
    if ( word_19994C )
      word_19994C = 0;
  }
  if ( selectedStar_199960 > -1 )
    DrawFleetLocationInfo_761A5();
  if ( word_19991C > -1 && word_19991C < 250 && currentScreen_199A08 == 4 )
  {
    SetWindow_128AB6(15, 282, 320, 465);
    EnableClipping_12B634();
    DrawShipDetails_7670E(*(_WORD *)(dword_192B24 + 13 * word_19991C + 11));
    DisableClipping_12B65C();
    ResetWindow_128BE7();
  }
  sub_7527A(4);
  sub_734F1(4);
  v1 = 0;
  DrawGalaxyMinimap_90C4F(52, 15, a1, 305, 182, 0, 0, 0, 0, 1, -1, 0);
  if ( byte_19BED1 != 1 && GetMouseButtons_124075() == 1 )
  {
    v8 = 0;
    v2 = 0;
    LOWORD(v1) = *(_WORD *)(dword_1975C4 + 12) * (uint8_t)byte_199F14;
    while ( (int16_t)v1 < word_19992E && !v8 )
    {
      v3 = sub_113F8C();
      v4 = 13 * (int16_t)v1 + dword_192B24;
      a1 = (int16_t)v1;
      if ( v3 == *(_WORD *)(v4 + 9) )
      {
        if ( byte_19C195 == -1 )
          byte_19C195 = *(_BYTE *)(v4 + 4) == 0;
        v5 = byte_19C195;
        *(_BYTE *)(13 * (int16_t)v1 + dword_192B24 + 4) = byte_19C195;
        if ( !v5 )
          byte_199F28 = 1;
        sub_734A9((int16_t)v1);
      }
      if ( (int16_t)++v2 >= (uint8_t)byte_199F14 * (uint8_t)byte_199F10 )
        v8 = 1;
      v1 = (void (*)())((char *)v1 + 1);
    }
  }
  if ( word_19990E > -1 )
    DrawFleetInfoPanel_957E3(word_19990E);
  if ( word_1999D8 > -1 )
    sub_72F19();
  if ( word_19992E > 0 )
  {
    v1 = sub_73873;
    if ( UpdateScrollBar_A0226((int16_t *)dword_1975C4, (void (*)(_DWORD))sub_73873) )
      word_19991C = -1;
  }
  if ( word_199932 <= -1 || byte_199EFA || word_1999D8 <= -1 )
    byte_199EFA = 0;
  else
    sub_732D6(4, (int)v1, a1);
  if ( byte_19BED1 == 2 )
  {
    v6 = dword_192B30;
  }
  else
  {
    if ( byte_19BED1 )
      FlicSetFrame_12B753(dword_192B2C, 1);
    else
      sub_12B726(dword_192B2C);
    v6 = dword_192B2C;
  }
  FlicDraw_12A478(441, 380, v6);
  if ( !byte_199EF9 )
    FlicDraw_12A478(549, 380, dword_192B40);
  if ( !byte_199EFB )
    FlicDraw_12A478(348, 380, dword_192B50);
  if ( !byte_199EF7 )
    FlicDraw_12A478(342, 430, dword_192B38);
  result = (mapAnimFrame_19995E + 1) / 8;
  mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
  return result;
}
// 192B1C: using guessed type int dword_192B1C;
// 192B24: using guessed type int dword_192B24;
// 192B2C: using guessed type int dword_192B2C;
// 192B30: using guessed type int dword_192B30;
// 192B38: using guessed type int dword_192B38;
// 192B40: using guessed type int dword_192B40;
// 192B50: using guessed type int dword_192B50;
// 1975C4: using guessed type int dword_1975C4;
// 19990E: using guessed type int16_t word_19990E;
// 19991C: using guessed type int16_t word_19991C;
// 19992E: using guessed type int16_t word_19992E;
// 199932: using guessed type int16_t word_199932;
// 19994C: using guessed type int16_t word_19994C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 199960: using guessed type int16_t selectedStar_199960;
// 1999D8: using guessed type int16_t word_1999D8;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199EF7: using guessed type char byte_199EF7;
// 199EF9: using guessed type char byte_199EF9;
// 199EFA: using guessed type char byte_199EFA;
// 199EFB: using guessed type char byte_199EFB;
// 199EFE: using guessed type char byte_199EFE;
// 199F10: using guessed type char byte_199F10;
// 199F14: using guessed type char byte_199F14;
// 199F28: using guessed type char byte_199F28;
// 19BED1: using guessed type char byte_19BED1;
// 19C195: using guessed type char byte_19C195;


//----- (000732D6) --------------------------------------------------------
int sub_732D6( int a1, int a2, int a3)
{
  int16_t v3; // di
  int result; // eax
  int i; // esi
  _WORD *v6; // eax
  int16_t v7; // dx
  int16_t v8; // ax
  int16_t v9; // dx
  int16_t v10; // ax
  int v11; // ecx
  int v12; // eax
  int v13; // [esp+0h] [ebp-30h]
  /* vlna 102: `sub_76028` zapisuje pres `_WORD *` (dva bajty) - jako `int`
     zustavala horni pulka neinicializovana a do blitu sly souradnice typu
     y = 19731 (zachytila je brzda v sub_14852C). */
  int16_t v14; // [esp+8h] [ebp-28h] BYREF
  _WORD *v15; // [esp+Ch] [ebp-24h]
  int v16; // [esp+10h] [ebp-20h]
  int v17; // [esp+14h] [ebp-1Ch]
  int v18; // [esp+18h] [ebp-18h]
  int v19; // [esp+1Ch] [ebp-14h]
  int v20; // [esp+20h] [ebp-10h]
  int v21; // [esp+24h] [ebp-Ch]
  int16_t v22; // [esp+28h] [ebp-8h] BYREF
  char v23; // [esp+2Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v23 = 0;
  v3 = 0;
  if ( a1 == 29 )
  {
    v18 = 57;
    v17 = 57;
    v20 = 3;
  }
  else
  {
    v18 = 56;
    v17 = 57;
    v20 = 1;
  }
  result = dword_1975C4;
  LOWORD(a2) = (uint8_t)byte_199F14;
  LOWORD(a3) = *(_WORD *)(dword_1975C4 + 12);
  for ( i = a2 * a3; (int16_t)i < word_19992E && !v23; ++i )
  {
    v13 = 13 * (int16_t)i;
    v6 = (_WORD *)GetShipPictureOf_58678(*(_WORD *)(v13 + dword_192B24 + 11));
    v7 = *v6;
    LOWORD(v6) = v6[1];
    v15 = v6;
    sub_76028(v3, &v14, &v22);
    v21 = (57 - v7) / 2;
    v16 = (57 - (int16_t)v15) / 2;
    v8 = *(_WORD *)(v13 + dword_192B24 + 11);
    v19 = i;
    GetShipOwner_77FF5(v8);
    if ( (_WORD)i == word_19991C && currentScreen_199A08 == 4 )
      sub_734A9(i);
    if ( *(_BYTE *)(dword_192B24 + 13 * (int16_t)v19 + 4) )
    {
      if ( currentScreen_199A08 == 4 )
      {
        v9 = v22 + 1;
        v10 = v14 - 2;
      }
      else
      {
        v9 = v22 - 1;
        v10 = v14 - 1;
      }
      FlicDraw_12A478(v10, v9, dword_192B28);
    }
    v11 = 13 * (int16_t)v19;
    v12 = GetShipPictureOf_58678(*(_WORD *)(v11 + dword_192B24 + 11));
    FlicDraw_12A478(v21 + v14 + 1, v16 + v22 + 2, v12);
    if ( sub_78182(*(_WORD *)(v11 + dword_192B24 + 11)) )
      sub_702EA(v14, (int16_t)v22, (int16_t)v18, (int16_t)v17, v20, *(_WORD *)(v11 + dword_192B24 + 11));
    result = (uint8_t)byte_199F10 * (uint8_t)byte_199F14;
    if ( ++v3 >= result )
      v23 = 1;
  }
  return result;
}
// 192B24: using guessed type int dword_192B24;
// 192B28: using guessed type int dword_192B28;
// 1975C4: using guessed type int dword_1975C4;
// 19991C: using guessed type int16_t word_19991C;
// 19992E: using guessed type int16_t word_19992E;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F10: using guessed type char byte_199F10;
// 199F14: using guessed type char byte_199F14;


//----- (000734A9) --------------------------------------------------------
int sub_734A9( int a1)
{
  int v1; // eax
  int16_t v2; // dx
  int16_t v3; // ax
  int16_t v4; // ax
  int16_t v5; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 13 * a1;
  v2 = *(_WORD *)(dword_192B24 + v1 + 5);
  v3 = *(_WORD *)(dword_192B24 + v1 + 7);
  if ( currentScreen_199A08 == 4 )
  {
    v4 = v3 - 1;
    v5 = v2 - 3;
  }
  else
  {
    v4 = v3 - 2;
    v5 = v2 - 2;
  }
  return FlicDraw_12A478(v5, v4, dword_192B44);
}
// 192B24: using guessed type int dword_192B24;
// 192B44: using guessed type int dword_192B44;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000734F1) --------------------------------------------------------
void sub_734F1( int a1)
{
  _BOOL1 v1; // dl
  _BYTE *v2; // esi
  int v3; // eax
  int v4; // edx
  char v5; // bl
  int16_t v6; // cx
  int v7; // edx
  _BYTE *v8; // esi
  _BYTE v9[8]; // [esp+0h] [ebp-44h] BYREF
  _BYTE v10[8]; // [esp+8h] [ebp-3Ch] BYREF
  _BYTE v11[8]; // [esp+10h] [ebp-34h] BYREF
  int v12; // [esp+18h] [ebp-2Ch]
  int v13; // [esp+1Ch] [ebp-28h] BYREF
  int v14; // [esp+20h] [ebp-24h] BYREF
  int v15; // [esp+24h] [ebp-20h]
  int i; // [esp+28h] [ebp-1Ch]
  int v17; // [esp+2Ch] [ebp-18h]
  int16_t v18; // [esp+30h] [ebp-14h] BYREF
  int v19; // [esp+34h] [ebp-10h]
  int v20; // [esp+38h] [ebp-Ch]
  int v21; // [esp+3Ch] [ebp-8h]
  int v22; // [esp+40h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v17 = 0;
  v12 = -1;
  qmemcpy(v9, &unk_182135, sizeof(v9));
  v1 = 0;
  qmemcpy(v11, &unk_18213D, sizeof(v11));
  if ( a1 == 4 )
  {
    if ( (g_orion150 && byte_19BED1 == 1 ? -1 : word_1999D8) > -1   /* 1.50 073538: sub_1E34C9 */
      && (int16_t)sub_74ED8() != -1 && selectedStar_199960 > -1 && selectedStar_199960 < numStars_19999A )
    {
      v12 = sub_74F51(fleetHeads_192248[word_1999D8]);
      v1 = (int16_t)v12 > -1;
    }
    v20 = 15;
    v21 = 52;
    v19 = 305;
    v22 = 182;
  }
  else
  {
    v20 = 306;
    v21 = 235;
    v19 = 318;
    v22 = 169;
  }
  if ( v1 )
  {
    if ( !byte_1992AD || stars_19306C[selectedStar_199960].spectralClass == 6 )
      v2 = v11;
    else
      v2 = v9;
    qmemcpy(v10, v2, sizeof(v10));
    sub_911D5(selectedStar_199960, v20, v21, v19, v22, 0, 0, 1, &v14, &v13);
    sub_A1299(v14 + 3, v13 + 3, word_1906C8[6 * (int16_t)v12], v17 + word_1906CA[6 * (int16_t)v12], (int)v10);
  }
  for ( i = 0; ; ++i )
  {
    if ( (int16_t)i >= word_1999F8 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x734A2 je epilog funkce */
    /* PORT (vlna 101): asm dela
         call sub_78889 / movsx edx, ax / mov [ebp+var_20], eax
         mov eax, edx / call GetShipOwner_77FF5
       tedy do `GetShipOwner_77FF5` jde ZNAMENKOVE ROZSIRENA dolni pulka (`v4`),
       ne cely `v3` s neinicializovanou horni pulkou. S tou smetim vychazelo
       `129 * a1` mimo tabulku lodi a kontrola `GetShipOwner_77FF5` spadla na cteni
       (zmereno: SEH GetShipOwner_77FF5+0xca <- sub_734F1+0x284). */
    v3 = (uint16_t)sub_78889(i);
    v4 = (int16_t)v3;
    v15 = v3;
    v5 = 0;
    v6 = GetShipOwner_77FF5(v4);
    if ( v6 != currentPlayer_19999C
      || (v7 = 129 * v4, (uint16_t)DecodeShipLocation_78E07(*(int16_t *)(v7 + ((uint8_t*)ships_197F9C) + 101)) == numStars_19999A)
      || *(int16_t *)(v7 + ((uint8_t*)ships_197F9C) + 101) < 500
      || *(int16_t *)(v7 + ((uint8_t*)ships_197F9C) + 101) >= 1500 )
    {
      if ( v6 == currentPlayer_19999C || !sub_A1341(word_1906C2[6 * (int16_t)i]) )
        goto LABEL_25;
      v8 = v11;
    }
    else
    {
      v8 = v9;
    }
    v5 = 1;
    qmemcpy(v10, v8, sizeof(v10));
LABEL_25:
    if ( v5 )
    {
      sub_78E2D((uint16_t)ships_197F9C[(int16_t)v15].star, &v18);
      sub_911D5(v18, v20, v21, v19, v22, 0, 0, 1, &v14, &v13);
      sub_A1299(v14 + 3, v17 + v13 + 3, word_1906C8[6 * (int16_t)i], v17 + word_1906CA[6 * (int16_t)i], (int)v10);
    }
  }
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 1992AD: using guessed type char byte_1992AD;
// 199960: using guessed type int16_t selectedStar_199960;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999D8: using guessed type int16_t word_1999D8;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (000737A2) --------------------------------------------------------
void sub_737A2()
{
  int16_t v0; // cx
  int16_t v1; // ax
  int v2; // eax
  int16_t v3; // si
  int v4; // ebx
  int16_t v5; // ax
  int16_t v6; // dx
  int v7; // ebx

  v0 = word_1999F8;
  while ( --v0 > -1 )
  {
    v1 = GetShipListOwner_77FE9(word_1906C2[6 * v0]);
    if ( v1 >= 8 )
    {
      v7 = ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + 5 * word_1906C2[6 * v0])].owner - 8;
      sub_12B726(dword_192B8C[v7]);
      v4 = dword_192B8C[v7];
      v6 = word_1906CA[6 * v0];
      v5 = word_1906C8[6 * v0];
    }
    else
    {
      v2 = 3753 * v1;
      v3 = *(uint8_t *)((uint8_t*)players_197F98 + v2 + 38);
      sub_12B726(dword_18F928[*(uint8_t *)((uint8_t*)players_197F98 + v2 + 38)]);
      v4 = dword_18F928[v3];
      v5 = word_1906C8[6 * v0];
      v6 = word_1906CA[6 * v0];
    }
    FlicDraw_12A478(v5, v6, v4);
  }
}
// 18F928: using guessed type int dword_18F928[8];
// 1906C2: using guessed type int16_t word_1906C2[];
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 192B8C: using guessed type int dword_192B8C[15];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (00073873) --------------------------------------------------------
void sub_73873()
{
  int16_t v0; // si
  int v1; // edi
  int v2; // ecx
  int16_t v3; // dx
  int v4; // edi
  int16_t v5; // ax
  int16_t v6; // di
  int16_t v7; // [esp+0h] [ebp-20h]
  int16_t v8; // [esp+4h] [ebp-1Ch]
  int16_t v9; // [esp+8h] [ebp-18h]
  int16_t v10; // [esp+Ch] [ebp-14h]
  int16_t v11; // [esp+14h] [ebp-Ch]
  int16_t v12; // [esp+18h] [ebp-8h]
  int16_t v13; // [esp+1Ch] [ebp-4h]

  v10 = *(_WORD *)(dword_1975C4 + 6);
  if ( currentScreen_199A08 == 4 )
  {
    v0 = 606;
    v1 = 86;
    v13 = 12;
    v12 = 166;
    v8 = 605;
  }
  else
  {
    v0 = g_orion150 ? 615 : 613;   /* 1.50 738CC, 738D8, 738E6: 267h, 6, 266h */
    v1 = 45;
    v13 = g_orion150 ? 6 : 10;
    v12 = 175;
    v8 = g_orion150 ? 614 : 612;
  }
  v9 = v1;
  v2 = (int16_t)(v1 + *(_WORD *)(dword_1975C4 + 14));
  v3 = v1;
  v4 = *(int16_t *)(dword_1975C4 + 14) - (*(int16_t *)dword_1975C4 + *(int16_t *)(dword_1975C4 + 6) / 2) + v1;
  SetWindow_128AB6(v0, v3, v0 + v13, v2);
  EnableClipping_12B634();
  v11 = 0;
  v5 = v4 + 1;
  v6 = v10 + v4;
  v7 = v5;
  while ( v11 < v13 )
  {
    DrawLine_134D2D(v0, v7, v0, v6, v12);
    if ( !(v11 % 2) )
      --v12;
    ++v11;
    ++v0;
  }
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  Hook150_1E3488(v8, v9, dword_192B60);   /* 1.50 073976 */
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x734A2 je epilog funkce */
}
// 192B60: using guessed type int dword_192B60;
// 1975C4: using guessed type int dword_1975C4;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (00073980) --------------------------------------------------------
void FleetsScreen_73980(int a1, int16_t *a2, char *a3)
{
  int v3; // eax
  int v4; // ebx
  int16_t v5; // ax
  int v6; // edx
  int v7; // edx
  int16_t v8; // ax
  int v9; // ebx
  int v10; // eax
  int64_t v11; // rax
  int16_t v12; // bx
  int16_t v13; // dx
  void *v14; // eax
  _BYTE *v15; // edi
  char v16; // al
  int16_t v17; // ax
  int16_t v18; // ax
  char *v19; // eax
  char *v20; // eax
  int16_t v21; // ax
  int16_t v22; // bx
  char *v23; // eax
  int v24; // edx
  int v25; // ebx
  int16_t v26; // ax
  int16_t v27; // ax
  _BYTE *v28; // edi
  char v29; // al
  _BOOL1 v30; // zf
  int v31; // eax
  _BOOL1 v32; // zf
  int16_t v33; // ax
  int v34; // eax
  int16_t v35; // ax
  int v36; // edx
  int16_t v37; // ax
  int v38; // eax
  int v39; // [esp-4h] [ebp-646h]
  int v40; // [esp-4h] [ebp-646h]
  int16_t v41[500]; // [esp+0h] [ebp-642h] BYREF - wave 182: ship list, 1000 bytes up to v68
  _BYTE v68[200]; // [esp+3E8h] [ebp-25Ah] BYREF
  _BYTE v69[200]; // [esp+4B0h] [ebp-192h] BYREF
  _BYTE v70[80]; // [esp+578h] [ebp-CAh] BYREF
  _BYTE v71[80]; // [esp+5C8h] [ebp-7Ah] BYREF
  _BYTE v72[80]; // [esp+618h] [ebp-2Ah] BYREF
  int16_t v73; // [esp+668h] [ebp+26h] BYREF
  int v74; // [esp+66Ch] [ebp+2Ah] BYREF
  uint16_t v75; // [esp+670h] [ebp+2Eh] BYREF
  int v76; // [esp+674h] [ebp+32h] BYREF
  int v77; // [esp+678h] [ebp+36h] BYREF
  int16_t v78; // [esp+67Ch] [ebp+3Ah] BYREF
  int v79; // [esp+680h] [ebp+3Eh] BYREF
  int16_t v80; // [esp+684h] [ebp+42h] BYREF
  int16_t v81; // [esp+688h] [ebp+46h] BYREF
  int16_t v82; // [esp+68Ch] [ebp+4Ah] BYREF
  int v83; // [esp+690h] [ebp+4Eh]
  int16_t v84; // [esp+694h] [ebp+52h] BYREF
  int16_t v85; // [esp+698h] [ebp+56h] BYREF
  int16_t v86; // [esp+69Ch] [ebp+5Ah] BYREF
  uint16_t v87; // [esp+6A0h] [ebp+5Eh] BYREF
  int16_t v88; // [esp+6A4h] [ebp+62h] BYREF
  int v89; // [esp+6A8h] [ebp+66h]
  char *v90; // [esp+6ACh] [ebp+6Ah]
  int v91; // [esp+6B0h] [ebp+6Eh]
  int16_t v92; // [esp+6B4h] [ebp+72h] BYREF
  uint16_t v93; // [esp+6B8h] [ebp+76h] BYREF
  char v94; // [esp+6BCh] [ebp+7Ah]
  char v95; // [esp+6C0h] [ebp+7Eh]

  v77 = -1;
  v74 = -1;
  LOWORD(a1) = mapScale_199992;
  v89 = a1;
  sub_A20CD();
  dword_1975C4 = 0;
  word_1999A4 = 347;
  word_1999A8 = 53;
  byte_199F14 = 4;
  byte_199F10 = 5;
  byte_199F0E = 20;
  byte_19BED1 = 0;
  sub_7464A();
  AssignAutoFunction_1191CA((int)DrawFleetsScreen_72F92, 1);
  byte_199F13 = 0;
  word_1999F2 = -1;
  word_1999F4 = -1;
  byte_182ACE = 0;
  word_19992C = 0;
  word_19992E = 0;
  byte_199EFC = 0;
  word_199912 = 0;
  word_19990E = -1;
  word_19991C = -1;
  byte_199F29 = 0;
  word_19BECE = sub_79B73(currentPlayer_19999C);
  /* vlna 101: eax=0Fh, edx=34h, ebx=131h, ecx=0B6h (asm 0x73A78) */
  v3 = sub_77048(15, 52, 305, 182);
  sub_772BF(v3, 52, 305, 182);
  word_1999BE = -1;
  byte_199F09 = 0;
  byte_199EFA = 1;
  word_19BECC = -1;
  ClearFields_11C2F0();
  v94 = 0;
  v83 = 0;
  v95 = 0;
  sub_7267D(&v86, &v92, &v82, &v93, &v81, &v80, &v75, &v87, &v88, &v85);
  v4 = dword_1975C4;
  *(_WORD *)(dword_1975C4 + 10) = 5;
  *(_WORD *)(v4 + 14) = 234;
  v5 = GetScrollThumbPos_A00F1((_WORD *)v4);
  *(_WORD *)(v4 + 6) = v5;
  *(_WORD *)(v4 + 2) = -1;
  *(_BYTE *)(v4 + 24) = 0;
  v6 = *(int16_t *)(v4 + 14);
  *(_BYTE *)(v4 + 26) = 1;
  v7 = v6 - v5 / 2;
  v8 = word_19992C;
  *(_WORD *)v4 = v7;
  sub_6F88F(v8);
  sub_1172D4();
  byte_199F05 = 2;
  v9 = 255;
  sub_124C08();
  byte_199EFE = 1;
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  FadeOut_C5BB9();
  LoadPalette_1205E6(8, 0, 255);
  MarkPaletteChanged_1318D4(0, 255);
  if ( g_orion150 || word_19BECE > 0 )   /* 1.50 73B76: nop */
    LoadShipColorPalette_585E0(
      ships_197F9C[*(int16_t *)(dword_192B24 + 11)].owner,
      129 * *(int16_t *)(dword_192B24 + 11));
  SetPaletteDarkness_132C80(100);
  SetPageOff_124D41();
  DrawFleetsScreen_72F92((int16_t)a3);
  if ( g_orion150 || word_19BECE > 0 )   /* 1.50 73BB2: nop */
  {
    FlicSetFrame_12B753(dword_19BEC4, 1);
    FlicDraw_12A478(425, 435, dword_19BEC4);
    FlicSetFrame_12B753(dword_19BEC0, 1);
    v9 = dword_19BEC0;
    FlicDraw_12A478(487, 435, dword_19BEC0);
  }
  v10 = ClearPaletteChanged_131922(0, 255);
  TogglePagesWithAudio_1077D(v10, 255, v9, a2);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  FadeIn_C5C44();
  sub_1172FC();
  while ( 1 )
  {
    if ( (_WORD)v83 )
    {
      if ( sub_918D5(2) )
      {
        word_1999B8 = word_1999D8;
        if ( word_1999D8 == -1 )
        {
          sub_77BF1();
          ResetMapFields_91A40();
        }
      }
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      byte_199F38 = 0;
      mapScale_199992 = v89;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x734A3 je epilog funkce */
    }
    byte_19C195 = -1;
    if ( !g_orion150 )   /* 1.50 073C32: sub_1E3498 jumps to 73C66; 73C38..73C61 run from 743B0 */
    {
      ClearFields_11C2F0();
      v11 = sub_7267D(&v86, &v92, &v82, &v93, &v81, &v80, &v75, &v87, &v88, &v85);
    }
    MarkTime_12C2A0();
    byte_199F1E = 0;
    LODWORD(v11) = GetInput_1171AB(0, SHIDWORD(v11), (int)&v82, (int)&v93);
    v12 = v11;
    v91 = v11;
    v90 = GetHoverField_114177();
    if ( v12 < 0 && byte_19BED1 == 1 )
      break;
    if ( (int16_t)v91 != -1105 )
    {
      if ( (int16_t)v91 != -1005 )
        goto LABEL_19;
      if ( byte_19BED0 )
      {
        byte_19BED1 = 0;
        v13 = 1;
        v14 = defaultMouseList_17CF00;
        byte_19BED0 = 0;
      }
      else
      {
        byte_19BED1 = 2;
        v13 = 4;
        v14 = &unk_182048;
        byte_19BED0 = 1;
      }
      goto LABEL_18;
    }
    v15 = v68;
    sub_77BB1(currentPlayer_19999C);
    a3 = GetHString_7A990(0x76u);
    do
    {
      v16 = *a3++;
      *v15++ = v16;
    }
    while ( v16 );
    a2 = (int16_t *)v68;
    ShowMessageByType_7A25F(&byte_199EFE, (int)v68, 0);
LABEL_19:
    if ( word_199932 == currentPlayer_19999C )
    {
      v17 = sub_76F22((int16_t)v90, v91, (int16_t *)&v76, &v78);
      if ( (int16_t)v76 > -1 )
      {
        selectedStar_199960 = -1;
        word_19990E = -1;
        if ( g_orion150 )   /* 1.50 073D7D: sub_1E33D1 */
          Hook150_1E33D1();
        word_19991C = v76;
      }
      if ( v17 == 1 )
      {
        DeactivateHelpList_1196F7();
        ShipInfoScreen_31F25(*(_WORD *)(dword_192B24 + 13 * v78 + 11));
        sub_6F88F(word_19992C);
        byte_199EFE = 1;
      }
    }
    v18 = sub_890EF((int16_t)v90, v91, (int16_t *)&v79, &v73);
    if ( (int16_t)v79 > -1 )
    {
      word_19990E = -1;
      selectedStar_199960 = v79;
    }
    if ( v18 == 1 && byte_19BED1 == 1 )
    {
      CancelShipRelocation_7522B(v73);
    }
    else if ( !v18 )
    {
      if ( byte_19BED0 )
      {
        byte_19BED0 = 0;
        SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
        byte_19BED1 = 0;
        RedirectAllRelocations_785EC(v73, currentPlayer_19999C);
        v39 = 113 * v73 + ((uint8_t*)stars_19306C);
        v19 = GetHString_7A990(0x77u);
        sprintf(v70, v19, v39);
        ShowMessageByType_7A25F(&byte_199EFE, (int)v70, 0);
        v77 = -1;
        v74 = -1;
      }
      else if ( byte_19BED1 == 1 )
      {
        SelectRelocationStar_75180((int16_t *)&v77, (int16_t *)&v74, v73);
      }
      else if ( stars_19306C[v73].spectralClass == 6 )
      {
        v20 = GetHString_7A990(0x78u);
        sprintf(v72, v20);
        ShowMessageByType_7A25F(&byte_199EFE, (int)v72, 3);
      }
      else
      {
        v21 = sub_74ED8();
        v22 = v21;
        if ( v21 > -1 && sub_7843D(currentPlayer_19999C, 129 * v21 + ((uint8_t*)ships_197F9C)) )
        {
          SendFleetToStar_75D48(v73);
        }
        else if ( v22 > -1 )
        {
          v40 = 129 * v22 + ((uint8_t*)ships_197F9C);
          v23 = GetHString_7A990(0x75u);
          sprintf(v71, v23, v40);
          ShowMessageByType_7A25F(&byte_199EFE, (int)v71, 0);
          word_19BECC = -1;
        }
      }
    }
    v24 = (int16_t)v91;
    v25 = (int)&v76;
    v26 = sub_749F0((int16_t)v90, v91, &v76, &v78);
    if ( v26 )
    {
      if ( v26 == 4 && (int16_t)v76 > -1 )
      {
        selectedStar_199960 = -1;
        word_19990E = v76;
      }
    }
    else
    {
      LOWORD(v24) = *(_WORD *)(dword_1975C4 + 14);
      byte_199EFE = 1;
      *(_WORD *)dword_1975C4 = v24;
      if ( word_1999D8 != word_1999BE )
      {
        if ( word_1999BE != -1 )
        {
          v24 = word_1999D8;
          if ( word_1999D8 != -1 )
          {
            v24 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999BE]);
            if ( (uint16_t)GetShipListOwner_77FE9(fleetHeads_192248[word_1999D8]) != (_WORD)v24 )
LABEL_48:
              byte_199EFA = 1;
            word_19991C = -1;
            goto LABEL_53;
          }
        }
        byte_199EFE = 1;
        goto LABEL_48;
      }
    }
LABEL_53:
    if ( (_WORD)v91 == v88 && word_19992E > 0 && GetShipOwner_77FF5(*(_WORD *)(dword_192B24 + 11)) == currentPlayer_19999C )
      sub_74E04(word_199912 != word_19992E);
    if ( (_WORD)v91 == v82 )
    {
      currentScreen_199A08 = 0;
      v83 = 1;
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      selectedStar_199960 = -1;
      sub_94376();
    }
    if ( (_WORD)v91 == v92 )
    {
      sub_72AE4((intptr_t)&v41, &v84);   /* vlna 154 */
      v25 = v84;
      v24 = (int)&v41;
      LOBYTE(v24) = ConfirmScrapShip_74AFE(currentPlayer_19999C, v41, v84, 1);   /* wave 182: 0x740D6 */
      v27 = sub_75398();
      word_1999BE = -1;
      byte_199EFE = 1;
      if ( v27 == word_19992E && (_BYTE)v24 )
      {
        word_19992E = 0;
        selectedStar_199960 = -1;
        v25 = 305;
        v24 = 52;
        BuildFleetMarkers_A0305();
        sub_77048(15, 52, 305, 182);
        sub_772C4(0);
      }
      word_19991C = -1;
      word_19BECE = sub_79B73(currentPlayer_19999C);
    }
    if ( (_WORD)v91 == v87 )
    {
      if ( byte_199EF7 )
      {
        currentScreen_199A08 = 29;
        returnScreen_199A10 = 4;
        v83 = 1;
        word_199838 = word_1999C6;
      }
      else
      {
        v28 = v69;
        v24 = (int)v69;
        a3 = GetHString_7A990(0x79u);
        v25 = 0;
        do
        {
          v29 = *a3++;
          *v28++ = v29;
        }
        while ( v29 );
        a2 = (int16_t *)v69;
        ShowMessageByType_7A25F(&byte_199EFE, (int)v69, 0);
      }
    }
    if ( (_WORD)v91 == v81 )
    {
      ScrollBarUp_A015D((int16_t *)dword_1975C4);
    }
    else if ( (_WORD)v91 == v93 )
    {
      ScrollBarDown_A01C6((int16_t *)dword_1975C4);
    }
    if ( (_WORD)v91 == v86 && byte_19BED1 != 2 )
    {
      if ( byte_19BED1 )
      {
        if ( byte_19BED1 == 1 )
        {
          v24 = 1;
          SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
          byte_19BED1 = 0;
          v77 = -1;
          v74 = -1;
        }
      }
      else
      {
        v24 = 4;
        SetMouseList_123E6C((int)unk_181FE8, 4);
        byte_19BED1 = 1;
      }
    }
    if ( (_WORD)v91 == v80 || (int16_t)v91 == -1002 )
    {
      LOWORD(v24) = word_1999D8;
      sub_74502();
      v30 = (_WORD)v24 == (uint16_t)word_1999D8;
      if ( (_WORD)v24 != word_1999D8 )
      {
        byte_199EFA = 1;
        *(_WORD *)dword_1975C4 = -1;
        word_19991C = -1;
        byte_199EFE = 1;
        if ( !v30 )
          word_19991C = -1;
        v94 = 1;
      }
    }
    v31 = v91;
    if ( (_WORD)v91 == v75 || (v31 = (int16_t)v91, (int16_t)v91 == -1001) )
    {
      LOWORD(v24) = word_1999D8;
      sub_745A5(v31, v24);
      v32 = (_WORD)v24 == (uint16_t)word_1999D8;
      if ( (_WORD)v24 != word_1999D8 )
      {
        word_19991C = -1;
        *(_WORD *)dword_1975C4 = -1;
        byte_199EFA = 1;
        byte_199EFE = 1;
        if ( !v32 )
          word_19991C = -1;
        v94 = 1;
      }
    }
    if ( (_WORD)v91 == word_19BEC8 || (_WORD)v91 == word_19BECA )
    {
      if ( (_WORD)v91 == word_19BEC8 && !word_19990C && !word_19990A )
        word_19990A = 1;
      if ( (_WORD)v91 == word_19BECA && !word_19990C )
        word_19990C = word_19990A == 0;
      if ( word_1999D8 > -1 && word_1999D8 < numFleetHeads_199A02 )
      {
        v33 = sub_75EE8(fleetHeads_192248[word_1999D8]);   /* 74382 test ax, ax */
        if ( !v33 )
          sub_74502();
      }
      v34 = dword_1975C4;
      LOWORD(v24) = *(_WORD *)(dword_1975C4 + 14);
      v95 = 1;
      *(_WORD *)dword_1975C4 = v24;
      byte_199EFA = 1;
      byte_199EFE = 1;
      *(_WORD *)(v34 + 12) = -1;
      if ( g_orion150 )   /* 1.50 0743AA: sub_1E34DF */
        word_19991C = -1;
    }
    if ( g_orion150 )   /* 1.50 743B0: jmp 73C38, 73C61: sub_1E34A4 (sub_7267D, then the test of v94) */
    {
      ClearFields_11C2F0();
      v11 = sub_7267D(&v86, &v92, &v82, &v93, &v81, &v80, &v75, &v87, &v88, &v85);
    }
    if ( v94 )
    {
      v25 = dword_1975C4;
      *(_WORD *)(dword_1975C4 + 10) = 5;
      *(_WORD *)(v25 + 14) = 234;
      v35 = GetScrollThumbPos_A00F1((_WORD *)v25);
      *(_WORD *)(v25 + 6) = v35;
      *(_WORD *)(v25 + 2) = -1;
      *(_BYTE *)(v25 + 24) = 0;
      v36 = *(int16_t *)(v25 + 14);
      *(_BYTE *)(v25 + 26) = 1;
      v24 = v36 - v35 / 2;
      v94 = 0;
      *(_WORD *)v25 = v24;
    }
    sub_6F88F(word_19992C);
    if ( byte_199F1E )
    {
      v37 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[word_1999D8]));
      sub_75B5F(v37, v24, v25, a2, (int16_t)a3);
    }
    if ( !(_WORD)v83 )
    {
      if ( word_1999D8 > -1 )
        word_199912 = sub_74E4A();
      if ( v95 )
      {
        v95 = 0;
      }
      else
      {
        SetPageOff_124D41();
        v38 = DrawFleetsScreen_72F92((int16_t)a3);
        TogglePagesWithAudio_1077D(v38, v24, v25, a2);
      }
    }
    ReleaseTime_12C2C6(1);
  }
  v77 = -1;
  v74 = -1;
  v13 = 1;
  v14 = defaultMouseList_17CF00;
  byte_19BED1 = 0;
LABEL_18:
  SetMouseList_123E6C((int)v14, v13);
  goto LABEL_19;
}
// 772BF: using guessed type int sub_772BF(_DWORD, _DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACE: using guessed type char byte_182ACE;
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B24: using guessed type int dword_192B24;
// 19306C: using guessed type int stars_19306C;
// 1975C4: using guessed type int dword_1975C4;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 199838: using guessed type int16_t word_199838;
// 19990A: using guessed type int16_t word_19990A;
// 19990C: using guessed type int16_t word_19990C;
// 19990E: using guessed type int16_t word_19990E;
// 199912: using guessed type int16_t word_199912;
// 19991C: using guessed type int16_t word_19991C;
// 19992C: using guessed type int16_t word_19992C;
// 19992E: using guessed type int16_t word_19992E;
// 199932: using guessed type int16_t word_199932;
// 199960: using guessed type int16_t selectedStar_199960;
// 199992: using guessed type int16_t mapScale_199992;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A4: using guessed type int16_t word_1999A4;
// 1999A8: using guessed type int16_t word_1999A8;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999BE: using guessed type int16_t word_1999BE;
// 1999C6: using guessed type int16_t word_1999C6;
// 1999D8: using guessed type int16_t word_1999D8;
// 1999F2: using guessed type int16_t word_1999F2;
// 1999F4: using guessed type int16_t word_1999F4;
// 199A02: using guessed type int16_t numFleetHeads_199A02;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199EF7: using guessed type char byte_199EF7;
// 199EFA: using guessed type char byte_199EFA;
// 199EFC: using guessed type char byte_199EFC;
// 199EFE: using guessed type char byte_199EFE;
// 199F05: using guessed type char byte_199F05;
// 199F09: using guessed type char byte_199F09;
// 199F0E: using guessed type char byte_199F0E;
// 199F10: using guessed type char byte_199F10;
// 199F13: using guessed type char byte_199F13;
// 199F14: using guessed type char byte_199F14;
// 199F1E: using guessed type char byte_199F1E;
// 199F29: using guessed type char byte_199F29;
// 199F38: using guessed type char byte_199F38;
// 19BEC0: using guessed type int dword_19BEC0;
// 19BEC4: using guessed type int dword_19BEC4;
// 19BEC8: using guessed type int16_t word_19BEC8;
// 19BECA: using guessed type int16_t word_19BECA;
// 19BECC: using guessed type int16_t word_19BECC;
// 19BECE: using guessed type int16_t word_19BECE;
// 19BED0: using guessed type char byte_19BED0;
// 19BED1: using guessed type char byte_19BED1;
// 19C195: using guessed type char byte_19C195;


//----- (000744CD) --------------------------------------------------------
_DWORD *sub_744CD(int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v4 = leaderTable_1930DC[a2].picture + 45;
  if ( a4 )
    return LbxReload_126AFD((int)off_181FE4, v4, a3);
  else
    return LbxReloadNext_126B42((int)off_181FE4, v4, a3);
}
// 181FE4: using guessed type char *off_181FE4;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00074502) --------------------------------------------------------
void sub_74502_131()
{
  int16_t v0; // cx
  char v1; // bl
  int16_t v2; // si
  int16_t v3; // dx
  int16_t v4; // ax
  int16_t v5; // ax

  v0 = word_1999D8;
  v1 = 0;
  v2 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999D8]);
  v3 = word_1999D8 + 1;
  do
  {
    if ( v3 >= numFleetHeads_199A02 )
      v3 = 0;
    v4 = GetShipListOwner_77FE9(fleetHeads_192248[v3]);
    if ( v4 == currentPlayer_19999C && v2 == v4
      || (uint16_t)GetShipListOwner_77FE9(fleetHeads_192248[v3]) != currentPlayer_19999C && v2 != currentPlayer_19999C )
    {
      v5 = sub_75EE8(fleetHeads_192248[v3]);   /* 74586 test ax, ax */
      if ( v5 > 0 )
      {
        v1 = 1;
        word_1999D8 = v3;
        if ( g_orion150 )   /* 1.50 07458F: sub_1E33F7 */
          Hook150_1E33D1();
      }
    }
    if ( v3 == v0 )
      v1 = 1;
    ++v3;
  }
  while ( !v1 );
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999D8: using guessed type int16_t word_1999D8;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (000745A5) --------------------------------------------------------
void sub_745A5_131(int a1, int a2)
{
  int16_t v2; // cx
  char v3; // bl
  int16_t v4; // ax
  int16_t v5; // si
  int v6; // edx
  int16_t v7; // ax
  int16_t v8; // ax

  v2 = word_1999D8;
  v3 = 0;
  v4 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999D8]);
  LOWORD(a2) = word_1999D8;
  v5 = v4;
  v6 = a2 - 1;
  do
  {
    if ( (v6 & 0x8000u) != 0 )
    {
      LOWORD(v6) = numFleetHeads_199A02;
      --v6;
    }
    v7 = GetShipListOwner_77FE9(fleetHeads_192248[(int16_t)v6]);
    if ( v7 == currentPlayer_19999C && v5 == v7
      || (uint16_t)GetShipListOwner_77FE9(fleetHeads_192248[(int16_t)v6]) != currentPlayer_19999C && v5 != currentPlayer_19999C )
    {
      v8 = sub_75EE8(fleetHeads_192248[(int16_t)v6]);   /* 7462B test ax, ax */
      if ( v8 > 0 )
      {
        v3 = 1;
        word_1999D8 = v6;
        if ( g_orion150 )   /* 1.50 074634: sub_1E33F7 */
          Hook150_1E33D1();
      }
    }
    if ( (_WORD)v6 == v2 )
      v3 = 1;
    --v6;
  }
  while ( !v3 );
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999D8: using guessed type int16_t word_1999D8;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0007464A) --------------------------------------------------------
void sub_7464A()
{
  int v0; // edi
  int16_t v1; // si
  _BYTE *v2; // eax
  int v3; // ebx
  int16_t v4; // si
  int v5; // ecx
  _DWORD *v6; // eax
  int v7; // edx
  int v8; // eax

  AllocMainScreenBuffers_82348();
  dword_192B1C = (int)LbxReloadNext_126B42((int)off_181FE4, 0, mainPool_192ED4);
  dword_192B60 = (int)LbxReloadNext_126B42((int)off_181FE4, 1, mainPool_192ED4);
  dword_192B5C = (int)LbxReloadNext_126B42((int)off_181FE4, 2, mainPool_192ED4);
  dword_192B64 = (int)LbxReloadNext_126B42((int)off_181FE4, 3, mainPool_192ED4);
  dword_192B3C = (int)LbxReloadNext_126B42((int)off_181FE4, 4, mainPool_192ED4);
  dword_192B34 = (int)LbxReloadNext_126B42((int)off_181FE4, 5, mainPool_192ED4);
  v0 = 0;
  dword_192B48 = (int)LbxReloadNext_126B42((int)off_181FE4, 6, mainPool_192ED4);
  dword_192B2C = (int)LbxReloadNext_126B42((int)off_181FE4, 7, mainPool_192ED4);
  dword_192B20 = (int)LbxReloadNext_126B42((int)off_181FE4, 8, mainPool_192ED4);
  dword_19BEC4 = (int)LbxReloadNext_126B42((int)off_181FE4, 9, mainPool_192ED4);
  dword_19BEC0 = (int)LbxReloadNext_126B42((int)off_181FE4, 10, mainPool_192ED4);
  dword_192B58 = (int)LbxReloadNext_126B42((int)off_181FE4, 11, mainPool_192ED4);
  dword_192B4C = (int)LbxReloadNext_126B42((int)off_181FE4, 12, mainPool_192ED4);
  dword_192B50 = (int)LbxReloadNext_126B42((int)off_181FE4, 13, mainPool_192ED4);
  dword_192B30 = (int)LbxReloadNext_126B42((int)off_181FE4, 14, mainPool_192ED4);
  dword_192B40 = (int)LbxReloadNext_126B42((int)off_181FE4, 15, mainPool_192ED4);
  dword_192B38 = (int)LbxReloadNext_126B42((int)off_181FE4, 16, mainPool_192ED4);
  dword_192B28 = (int)LbxReloadNext_126B42((int)off_181FE4, 17, mainPool_192ED4);
  dword_192B44 = (int)LbxReloadNext_126B42((int)off_181FE4, 18, mainPool_192ED4);
  v1 = 0;
  dword_193108 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 67);
  sub_72A65();
  while ( 1 )
  {
    v2 = (_BYTE *)(59 * v1 + leaders_1930DC);
    if ( (char)v2[58] == currentPlayer_19999C && v2[57] == 1 && !v2[35] )
    {
      v3 = (int16_t)v0;
      *(_DWORD *)(4 * (int16_t)v0++ + dword_193108) = sub_744CD(currentPlayer_19999C, v1, mainPool_192ED4, 0);
      *(_WORD *)(dword_193188 + 2 * v3) = v1;
    }
    if ( ++v1 >= 67 )
    {
      sub_74937();
      v4 = 34;
      v5 = 0;
      do
      {
        v6 = LbxReloadNext_126B42((int)off_181FE4, v4++, mainPool_192ED4);
        v7 = (int)v6;
        v8 = (int16_t)v5++;
        dword_1932E0[v8] = v7;
      }
      while ( (int16_t)v5 < 11 );
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x734A2 je epilog funkce */
    }
  }
}
// 181FE4: using guessed type char *off_181FE4;
// 192B1C: using guessed type int dword_192B1C;
// 192B20: using guessed type int dword_192B20;
// 192B28: using guessed type int dword_192B28;
// 192B2C: using guessed type int dword_192B2C;
// 192B30: using guessed type int dword_192B30;
// 192B34: using guessed type int dword_192B34;
// 192B38: using guessed type int dword_192B38;
// 192B3C: using guessed type int dword_192B3C;
// 192B40: using guessed type int dword_192B40;
// 192B44: using guessed type int dword_192B44;
// 192B48: using guessed type int dword_192B48;
// 192B4C: using guessed type int dword_192B4C;
// 192B50: using guessed type int dword_192B50;
// 192B58: using guessed type int dword_192B58;
// 192B5C: using guessed type int dword_192B5C;
// 192B60: using guessed type int dword_192B60;
// 192B64: using guessed type int dword_192B64;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930DC: using guessed type int leaders_1930DC;
// 193108: using guessed type int dword_193108;
// 193188: using guessed type int dword_193188;
// 1932E0: using guessed type int dword_1932E0[11];
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19BEC0: using guessed type int dword_19BEC0;
// 19BEC4: using guessed type int dword_19BEC4;


//----- (00074900) --------------------------------------------------------
int sub_74900()
{
  int16_t v0; // si
  int v1; // ecx
  _DWORD *v2; // eax
  int v3; // edx
  int result; // eax

  v0 = 34;
  v1 = 0;
  do
  {
    v2 = LbxReloadNext_126B42((int)off_181FE4, v0++, mainPool_192ED4);
    v3 = (int)v2;
    result = (int16_t)v1++;
    dword_1932E0[result] = v3;
  }
  while ( (int16_t)v1 < 11 );
  return result;
}
// 181FE4: using guessed type char *off_181FE4;
// 192ED4: using guessed type int mainPool_192ED4;
// 1932E0: using guessed type int dword_1932E0[11];


//----- (00074937) --------------------------------------------------------
void sub_74937()
{
  int v0; // esi
  int v1; // ecx
  _DWORD *v2; // eax
  int v3; // ebx
  int v4; // edx
  int16_t i; // di
  int v6; // ecx
  int v7; // edx
  _DWORD *v8; // eax
  int v9; // ebx
  int v10; // [esp+0h] [ebp-8h]
  int v11; // [esp+4h] [ebp-4h]

  v0 = 19;
  v11 = 0;
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  do
  {
    v1 = (int16_t)v11++;
    v2 = LbxReloadNext_126B42((int)off_181FE4, (int16_t)v0, mainPool_192ED4);
    v3 = mainPool_192ED4;
    v4 = (int16_t)v0;
    dword_18F928[v1] = (int)v2;
    ++v0;
    dword_18F948[v1] = (int)LbxReloadNext_126B42((int)off_181FE4, v4, v3);
  }
  while ( (int16_t)v11 < 8 );
  for ( i = 0; i < 7; ++i )
  {
    v10 = (int16_t)v0;
    v6 = i;
    v7 = (int16_t)v0++;
    v8 = LbxReloadNext_126B42((int)off_181FE4, v7, mainPool_192ED4);
    v9 = mainPool_192ED4;
    dword_192B8C[i] = (int)v8;
    dword_192B70[v6] = (int)LbxReloadNext_126B42((int)off_181FE4, v10, v9);
  }
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x734A2 je epilog funkce */
}
// 181FE4: using guessed type char *off_181FE4;
// 18F928: using guessed type int dword_18F928[8];
// 18F948: using guessed type int dword_18F948[8];
// 192B70: using guessed type int dword_192B70[7];
// 192B8C: using guessed type int dword_192B8C[15];
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000749F0) --------------------------------------------------------
int sub_749F0(int a1, int a2, _WORD *a3, _WORD *a4)
{
  int v6; // edx
  char v7; // bl
  int16_t v8; // ax
  char v9; // cl
  int16_t v11; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h] BYREF

  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  v6 = -1;
  *a3 = -1;
  *a4 = -1;
  v7 = 0;
  for ( i = 0; (int16_t)i < word_1999F8 && !v7; ++i )
  {
    if ( a2 == fleetMarkers_1906C0[6 * (int16_t)i] )
    {
      sub_A0FA8((int16_t *)&i, 7, 4);
      v8 = i;
      *a4 = i;
      v6 = 0;
      word_1999D8 = sub_78ABA(v8);
      if ( word_1999D8 != word_1999BE )
        word_1999BE = -1;
      v7 = 1;
    }
  }
  if ( (int16_t)v6 == -1 )
  {
    i = 0;
    v9 = 0;
    while ( (int16_t)i < word_1999F8 && !v9 )
    {
      if ( v11 == fleetMarkers_1906C0[6 * (int16_t)i] )
      {
        v6 = 4;
        v9 = 1;
        *a3 = i;
      }
      ++i;
    }
  }
  return v6;
}
// 1906C0: using guessed type int16_t fleetMarkers_1906C0[];
// 1999BE: using guessed type int16_t word_1999BE;
// 1999D8: using guessed type int16_t word_1999D8;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (00074AB4) --------------------------------------------------------
char sub_74AB4(int a1, int a2, int a3)
{
  int v3; // esi
  int16_t i; // cx

  v3 = a1;
  for ( i = 0; i < a2; ++i )
  {
    a1 = 129 * *(int16_t *)(v3 + 2 * i) + ((uint8_t*)ships_197F9C);
    if ( *(_BYTE *)(a1 + 93) != *(_BYTE *)(a1 + 99) )
      LOBYTE(a1) = sub_72B33(a1, currentPlayer_19999C, a3);
  }
  return a1;
}
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00074AFE) --------------------------------------------------------
/* wave 182: rewritten from the asm - scrap the selected ships (FLEETS).
   After `enter 2C4h / push eax, edx, ebx / sub ebp, 342h` IDA took the saved
   registers and the function's own locals for stack arguments of the caller
   (STACK[0x602], a27, a28) and SCRAP crashed.
   a1 = player (eax), a2 = ship list (edx), a3 = count (ebx), a4 = ask (cl). */
char ConfirmScrapShip_74AFE(int a1, int16_t *a2, int a3, int a4)
{
  char v5[300]; // [ebp+7Eh] message
  char v6[200]; // [ebp+1AAh]
  char v7[200]; // [ebp+272h] officer name
  int16_t i; // [ebp+33Ah]
  char v8; // [ebp+33Eh] the fleet is not at a friendly colony
  char v9; // ch - some ship has an officer
  uint8_t *v10;
  int v11;
  int v12; // edi (1.50 keeps all 32 bits: 74CFF test eax, eax; 74D0F, 74D18 nop cwde; 74D66 mov edx, edi)
  int v13; // edi at the DestroyShip_A163A calls
  char *v14;
  int v15;

  a1 = (int16_t)a1;
  a3 = (int16_t)a3;
  v9 = 0;
  v10 = (uint8_t *)ships_197F9C + 129 * a2[0];
  v8 = 1;
  v11 = (int16_t)FindStarAt_7A3E3(*(int16_t *)(v10 + 103), *(int16_t *)(v10 + 105));
  if ( v11 == -1 || !HasColonyAtStar_79D1C(a1, v11) )
  {
    v8 = 0;
    if ( (char)a4 )
    {
      v14 = (char *)((uint8_t *)players_197F98 + 3753 * a1 + 21);
      if ( a3 == 1 )
        v15 = sub_8F8DC(*(uint8_t *)v14) ? 0x7B : 0x7A;
      else
        v15 = sub_8F8DC(*(uint8_t *)v14) ? 0x7D : 0x7C;
      sprintf(v5, GetHString_7A990(v15), v14);
      if ( !(char)ShowMessageByType_7A25F((_BYTE *)&byte_199EFE, (int)(intptr_t)v5, 1) )
        goto LABEL_NO;
    }
  }
  for ( i = 0; i < a3; ++i )
  {
    v10 = (uint8_t *)ships_197F9C + 129 * a2[i];
    if ( *(int16_t *)(v10 + 116) > -1 )
    {
      if ( (char)a4 )
      {
        if ( g_orion150 )   /* 1.50 074C7B: sub_1E3953 - word 1E3951 = the officer */
          *(uint16_t *)Hook150_Ecode(0x1E3951) = *(int16_t *)(v10 + 116);
        strcpy(v7, (char *)FormatLeaderTitle_97588(*(int16_t *)(v10 + 116), 1));
        sprintf(v5, GetHString_7A990(0x7Eu), (char *)v10, v7);
        if ( !(char)Hook150_1E395F((_BYTE *)&byte_199EFE, (int)(intptr_t)v5, 1) )   /* 1.50 074CCB */
          goto LABEL_NO;
      }
      v9 = 1;
    }
  }
  v12 = g_orion150 ? GetSelectedShipsScrapValue_72E61() : (int16_t)GetSelectedShipsScrapValue_72E61();
  v13 = v12;
  if ( (char)a4 && v12 > 0 )
  {
    sprintf(v5, GetHString_7A990(a3 == 1 ? 0x80u : 0x81u), (int)v12);
    if ( !(char)ShowMessageByType_7A25F((_BYTE *)&byte_199EFE, (int)(intptr_t)v5, 1) )
      goto LABEL_NO;
    if ( v8 )
    {
      players_197F98[a1].bc += v12;
      sub_74AB4((int)(intptr_t)a2, a3, (uint8_t)a4);
    }
  }
  if ( v9 )
  {
    for ( i = 0; i < a3; ++i )
    {
      v10 = (uint8_t *)ships_197F9C + 129 * a2[i];
      if ( *(int16_t *)(v10 + 116) > -1 )
      {
        v11 = 59 * *(int16_t *)(v10 + 116);
        v13 = leaders_1930DC;
        *(_BYTE *)(leaders_1930DC + v11 + 57) = 0;
        *(int16_t *)(leaders_1930DC + v11 + 53) = -1;
        *(_BYTE *)(leaders_1930DC + v11 + 55) = 0;
        *(int16_t *)(v10 + 116) = -1;
      }
    }
  }
  for ( i = 0; i < a3; ++i )
    DestroyShip_A163A(a2[i], v13);
  UpdatePlayerColonies_E2D72(a1, i);
  return 1;

LABEL_NO:
  strcpy(v6, GetHString_7A990(0x7Fu));
  ShowMessageByType_7A25F((_BYTE *)&byte_199EFE, (int)(intptr_t)v6, 3);
  return 0;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199EFE: using guessed type char byte_199EFE;


//----- (00074E04) --------------------------------------------------------
int sub_74E04(int result)
{
  int v1; // ebx
  int v2; // edx

  if ( (_WORD)result )
  {
    for ( result = 0; (int16_t)result < word_19992E; ++result )
    {
      v1 = 13 * (int16_t)result;
      *(_BYTE *)(dword_192B24 + v1 + 4) = 1;
    }
  }
  else
  {
    while ( (int16_t)result < word_19992E )
    {
      v2 = 13 * (int16_t)result++;
      *(_BYTE *)(v2 + dword_192B24 + 4) = 0;
    }
  }
  return result;
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;


//----- (00074E4A) --------------------------------------------------------
int sub_74E4A()
{
  int v0; // edx
  int16_t i; // bx
  intptr_t v2; // eax   /* vlna 154 */
  char v3; // cl

  v0 = 0;
  if ( GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[word_1999D8])) == currentPlayer_19999C )
  {
    for ( i = 0; i < word_19992E; ++i )
    {
      v2 = dword_192B24 + 13 * i;
      v3 = *(_BYTE *)(v2 + 4);
      *(_BYTE *)(dword_192B68 + i) = v3;
      if ( v3 )
      {
        if ( !(_WORD)v0 )
          word_199836 = *(_WORD *)(v2 + 11);
        if ( (_WORD)v0 == 1 )
          word_199838 = *(_WORD *)(13 * i + dword_192B24 + 11);
        ++v0;
      }
    }
  }
  return v0;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B24: using guessed type int dword_192B24;
// 192B68: using guessed type int dword_192B68;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 199836: using guessed type int16_t word_199836;
// 199838: using guessed type int16_t word_199838;
// 19992E: using guessed type int16_t word_19992E;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999D8: using guessed type int16_t word_1999D8;


//----- (00074ED8) --------------------------------------------------------
int sub_74ED8()
{
  int v0; // edx
  int16_t i; // bx
  intptr_t v2; // eax   /* vlna 154 */

  v0 = -1;
  for ( i = 0; i < word_19992E && (int16_t)v0 == -1; ++i )
  {
    v2 = dword_192B24 + 13 * i;
    if ( *(_BYTE *)(v2 + 4) )
      LOWORD(v0) = *(_WORD *)(v2 + 11);
  }
  return v0;
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;


//----- (00074F14) --------------------------------------------------------
_BOOL1 sub_74F14()
{
  _BOOL1 v0; // dl
  int16_t i; // bx
  int v2; // eax

  v0 = 0;
  for ( i = 0; i < 67 && !v0; ++i )
  {
    v2 = 59 * i + leaders_1930DC;
    if ( *(char *)(v2 + 58) == currentPlayer_19999C )
      v0 = *(_BYTE *)(v2 + 57) >= 0;
  }
  return v0;
}
// 1930DC: using guessed type int leaders_1930DC;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00074F51) --------------------------------------------------------
int sub_74F51( int a1)
{
  int v2; // ebx
  char v3; // cl
  int i; // eax

  v2 = -1;
  v3 = 0;
  for ( i = 0; (int16_t)i < word_1999F8 && !v3; ++i )
  {
    if ( a1 == word_1906C2[6 * (int16_t)i] )
    {
      v3 = 1;
      v2 = i;
    }
  }
  return v2;
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 1999F8: using guessed type int16_t word_1999F8;


//----- (00074F8A) --------------------------------------------------------
char sub_74F8A( int a1)
{
  char v1; // bl

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = CanRelocateToStar_75035(a1, 0);
  SetMouseList_123E6C((int)unk_181FE8, 4);
  return v1;
}


//----- (00074FAA) --------------------------------------------------------
char CanRelocateBetweenStars_74FAA( int a1, int a2)
{
  char v3; // cl
  int v4; // esi
  char *v5; // eax
  int64_t v6; // rax
  int v8; // [esp-8h] [ebp-6Ch]
  int v9; // [esp-4h] [ebp-68h]
  _BYTE v10[100]; // [esp+0h] [ebp-64h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = CanRelocateToStar_75035(a2, 1);
  SetMouseList_123E6C((int)unk_182018, 4);
  if ( v3 )
  {
    v4 = 113 * a1;
    if ( (uint16_t)GetBit_1276F0(v4 + ((uint8_t*)stars_19306C) + 31, a2) )
    {
      v9 = ((uint8_t*)stars_19306C) + 113 * a2;
      v8 = v4 + ((uint8_t*)stars_19306C);
      v5 = GetHString_7A990(0x82u);
      v6 = sprintf(v10, v5, v8, v9);
      v3 = 0;
      ShowMessageByType_7A25F(&byte_199EFE, (int)(intptr_t)v10, 3);
    }
  }
  return v3;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 199EFE: using guessed type char byte_199EFE;


//----- (00075035) --------------------------------------------------------
char CanRelocateToStar_75035( int a1, int a2)
{
  int v3; // esi
  char v4; // cl
  uint16_t v5; // ax
  char v6; // al
  char *v7; // eax
  char *v8; // eax
  int v10; // [esp-8h] [ebp-66h]
  int v11; // [esp-4h] [ebp-62h]
  _BYTE v12[120]; // [esp+0h] [ebp-5Eh] BYREF
  char v13[80]; // [esp+78h] [ebp+1Ah] BYREF
  char v14[20]; // [esp+C8h] [ebp+6Ah] BYREF
  int v15; // [esp+DCh] [ebp+7Eh] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 113 * a1;
  v15 = 0;
  v13[0] = 0;
  v4 = 1;
  if ( *(_BYTE *)(v3 + ((uint8_t*)stars_19306C) + 22) == 6 )
  {
    v4 = 0;
    if ( a2 )
      v5 = 131;
    else
      v5 = 132;
LABEL_4:
    strcpy(v13, GetHString_7A990(v5));
    goto LABEL_17;
  }
  if ( !IsStarExploredBy_79E32(currentPlayer_19999C, a1) )
  {
    v4 = 0;
    if ( a2 )
      v5 = 133;
    else
      v5 = 134;
    goto LABEL_4;
  }
  v6 = sub_7A47A(a1, &v15);   /* 750C1 */
  if ( v6 )
  {
    GetPlayerName_784A0(v15, v14);
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
    if ( a2 )
    {
      v10 = v3 + ((uint8_t*)stars_19306C);
      v7 = GetHString_7A990(0x87u);
      sprintf(v12, v7, v10, v14);
      v4 = ShowMessageByType_7A25F(&byte_199EFE, (int)v12, 1);
    }
    else
    {
      v4 = 0;
    }
  }
  else if ( !a2 && !sub_78D71(currentPlayer_19999C, a1) )
  {
    v11 = ((uint8_t*)stars_19306C) + v3;
    v8 = GetHString_7A990(0x88u);
    v4 = 0;
    sprintf(v13, v8, v11);
  }
LABEL_17:
  if ( !v4 && v13[0] )
    ShowMessageByType_7A25F(&byte_199EFE, (int)v13, 3);
  return v4;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199EFE: using guessed type char byte_199EFE;


//----- (00075180) --------------------------------------------------------
char SelectRelocationStar_75180(int16_t *a1, int16_t *a2, int a3)
{
  int v4; // eax
  char result; // al
  char v6; // [esp+0h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v4 = *a1;
  if ( v4 == -1 )
  {
    v6 = CanRelocateToStar_75035(a3, 0);
    result = SetMouseList_123E6C((int)unk_181FE8, 4);
    if ( v6 )
    {
      *a1 = a3;
      return SetMouseList_123E6C((int)unk_182018, 4);
    }
  }
  else
  {
    result = CanRelocateBetweenStars_74FAA(v4, a3);
    if ( result )
    {
      *a2 = a3;
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      if ( *a2 == *a1 )
        CancelShipRelocation_7522B(*a2);
      else
        sub_787EA(*a1, currentPlayer_19999C, a3);
      result = SetMouseList_123E6C((int)unk_181FE8, 4);
      *a1 = -1;
      *a2 = -1;
    }
  }
  return result;
}
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0007522B) --------------------------------------------------------
int CancelShipRelocation_7522B( int a1)
{
  char *v2; // eax
  int v4; // [esp-4h] [ebp-68h]
  _BYTE v5[100]; // [esp+0h] [ebp-64h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 113 * a1 + ((uint8_t*)stars_19306C);
  v2 = GetHString_7A990(0x89u);
  sprintf(v5, v2, v4);
  sub_77C07(a1, currentPlayer_19999C);
  return ShowMessageByType_7A25F(&byte_199EFE, (int)v5, 3);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199EFE: using guessed type char byte_199EFE;


//----- (0007527A) --------------------------------------------------------
void sub_7527A( int a1)
{
  int16_t v1; // di
  int16_t v2; // si
  int v3 = 0; // eax
  _DWORD v4[2]; // [esp+0h] [ebp-3Ch] BYREF
  int v5; // [esp+8h] [ebp-34h]
  int v6; // [esp+Ch] [ebp-30h]
  int v7; // [esp+10h] [ebp-2Ch]
  int v8; // [esp+14h] [ebp-28h]
  int v9; // [esp+18h] [ebp-24h]
  int16_t v10; // [esp+1Ch] [ebp-20h] BYREF
  int v11; // [esp+20h] [ebp-1Ch]
  int v12; // [esp+24h] [ebp-18h]
  int v13; // [esp+28h] [ebp-14h]
  int v14; // [esp+2Ch] [ebp-10h]
  int v15; // [esp+30h] [ebp-Ch] BYREF
  int v16; // [esp+34h] [ebp-8h] BYREF
  int16_t v17; // [esp+38h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4[0] = 134678278;
  v4[1] = 168364296;
  if ( a1 == 4 )
  {
    v8 = 15;
    v11 = 52;
    v12 = 305;
    v13 = 182;
  }
  else
  {
    v8 = 306;
    v11 = 235;
    v12 = 318;
    v13 = 169;
  }
  v14 = 0;
  v1 = v8;
  while ( (int16_t)v14 < numStars_19999A )
  {
    v2 = v14;
    if ( sub_78C94(v14, currentPlayer_19999C) )
    {
      LOWORD(v3) = sub_784F0(v2, currentPlayer_19999C);
      v9 = v3;
      v5 = (int16_t)v13;
      v6 = (int16_t)v12;
      v7 = (int16_t)v11;
      sub_911D5(v2, v1, v11, v12, v13, 0, 0, 1, &v10, &v17);
      sub_911D5(v9, v1, v7, v6, v5, 0, 0, 1, &v16, &v15);
      sub_A1299(v16 + 3, v15 + 3, v10, v17, (int)v4);
    }
    ++v14;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x734A2 je epilog funkce */
}
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00075398) --------------------------------------------------------
int sub_75398()
{
  int v0; // edx
  int16_t i; // ax

  v0 = 0;
  for ( i = (uint8_t)byte_199F14 * *(_WORD *)(dword_1975C4 + 12); i < word_19992E; ++i )
  {
    if ( *(_BYTE *)(dword_192B24 + 13 * i + 4) )
      ++v0;
  }
  return v0;   /* wave 181: tail loc_74F0E `mov     eax, edx` */
}
// 192B24: using guessed type int dword_192B24;
// 1975C4: using guessed type int dword_1975C4;
// 19992E: using guessed type int16_t word_19992E;
// 199F14: using guessed type char byte_199F14;


//----- (000753F2) --------------------------------------------------------
int16_t *sub_753F2( int a1)
{
  char v1; // al
  uint16_t v2; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = ships_197F9C[a1].crewLevel;
  LOBYTE(textBuffer_18FF78) = 0;
  switch ( v1 )
  {
    case 0:
      v2 = 138;
      goto LABEL_7;
    case 1:
      v2 = 139;
      goto LABEL_7;
    case 2:
      v2 = 140;
      goto LABEL_7;
    case 3:
      v2 = 141;
      goto LABEL_7;
    case 4:
      v2 = 142;
LABEL_7:
      strcpy((char *)&textBuffer_18FF78, GetHString_7A990(v2));
      break;
    default:
      return &textBuffer_18FF78;
  }
  return &textBuffer_18FF78;
}
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 197F9C: using guessed type int ships_197F9C;


//----- (0007545C) --------------------------------------------------------
void sub_7545C( int a1)
{
  int v2; // edx
  int v3; // eax
  int16_t v4; // ax
  int v5; // edi
  intptr_t v6; // edx   /* vlna 154 */
  int16_t v7; // [esp+4h] [ebp-20h]
  int16_t v8; // [esp+Ch] [ebp-18h]
  int16_t v9; // [esp+1Ch] [ebp-8h]
  int16_t v10; // [esp+20h] [ebp-4h]

  if ( currentScreen_199A08 == 4 )
    v8 = 58;
  else
    v8 = 57;
  v2 = 0;
  do
    v3 = *(int16_t *)(dword_192B24 + 13 * (a1 + (int16_t)v2++) + 11);
  while ( v3 == -1 );
  v4 = GetShipOwner_77FF5(v3);
  word_19992C = 0;
  v10 = v4;
  while ( (uint8_t)byte_199F0E > word_19992C && word_19992C < word_19992E && a1 + word_19992C < word_19992E )
  {
    v7 = word_1999A4 + 62 * (word_19992C % (uint8_t)byte_199F14);
    v5 = 13 * (int16_t)(a1 + word_19992C);
    v9 = word_1999A8 + 60 * (word_19992C / (uint8_t)byte_199F14);
    v6 = v5 + dword_192B24;
    *(_WORD *)(v6 + 5) = v7;
    *(_WORD *)(v6 + 7) = v9;
    if ( v10 == currentPlayer_19999C )
      *(_WORD *)(v5 + dword_192B24 + 9) = AddHiddenField_11438B(v7, v9, v8 + v7, v9 + 57, &unk_1792E8, 41);
    else
      *(_WORD *)(v6 + 9) = -1000;
    ++word_19992C;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x75B59 je epilog funkce */
}
// 192B24: using guessed type int dword_192B24;
// 19992C: using guessed type int16_t word_19992C;
// 19992E: using guessed type int16_t word_19992E;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A4: using guessed type int16_t word_1999A4;
// 1999A8: using guessed type int16_t word_1999A8;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F0E: using guessed type char byte_199F0E;
// 199F14: using guessed type char byte_199F14;


//----- (000755D2) --------------------------------------------------------
void sub_755D2_131()
{
  int16_t i; // di
  int v1; // esi
  /* PORT (vlna 102): `sub_773B7` zapisuje pres `_WORD *`, tedy jen DVA BAJTY.
     Dokud tu byly `int`y, zustala horni pulka neinicializovana a `v3 + x`
     vychazelo treba -65526 (0xFFFF000A - dolni pulka 10 je spravna sirka).
     Hra to sama odchytila: `ERROR: Bad Rect in Add_Hidden_Field` s obdelnikem
     (-10,-6265)-(-65536,-6256) na obrazovce FLEETS. */
  int16_t v2; // [esp+0h] [ebp-8h] BYREF
  int16_t v3; // [esp+4h] [ebp-4h] BYREF

  for ( i = 0; i < word_1999F8; ++i )
  {
    v1 = 6 * i;
    sub_773B7(i, &v3, &v2);
    fleetMarkers_1906C0[v1] = AddHiddenField_11438B(
                        word_1906C8[v1],
                        word_1906CA[v1],
                        v3 + word_1906C8[v1],
                        v2 + word_1906CA[v1],
                        &unk_1792E8,
                        41);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x75B59 je epilog funkce */
}
// 1906C0: using guessed type int16_t fleetMarkers_1906C0[];
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1999F8: using guessed type int16_t word_1999F8;


//----- (0007563F) --------------------------------------------------------
int16_t sub_7563F( int a1)
{
  int16_t v1; // si
  int16_t v2; // cx
  int16_t v3; // di
  int16_t i; // bx
  int v5; // edx
  int v6; // eax
  int v7; // edx
  int16_t v8; // bx
  int v9; // eax
  int16_t j; // cx
  int v11; // edi
  int16_t result; // ax
  _WORD v13[250]; // [esp+0h] [ebp-1FCh] BYREF
  int v14; // [esp+1F4h] [ebp-8h]
  int v15; // [esp+1F8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v15 = -1;
  v1 = 0;
  word_19992C = 0;
  v2 = fleetHeads_192248[a1];
  memset(v13, -1, sizeof(v13));
  v3 = word_19992E;
  for ( i = 0; i < v3; ++i )
  {
    v14 = 13 * i;
    if ( *(_BYTE *)(v14 + dword_192B24 + 4) )
    {
      v5 = v1++;
      v13[v5] = *(_WORD *)(v14 + dword_192B24 + 11);
    }
  }
  memset((void *)dword_192B24, 0, 3250);   /* vlna 154 */
  v6 = 0;
  do
  {
    v7 = 13 * (int16_t)v6++;
    *(_WORD *)(v7 + dword_192B24 + 9) = -1000;
  }
  while ( (int16_t)v6 < 250 );
  word_19992E = 0;
  while ( v2 > -1 && word_19992E < 250 )   /* 1.50 756EB: jle - the 1.40 source already has > -1 */
  {
    v8 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v2);
    if ( sub_76127(v8) && (int8_t)ships_197F9C[v8].status < 3 )
    {
      *(_WORD *)(dword_192B24 + 13 * word_19992E + 11) = v8;
      v9 = word_19C53C;
      if ( word_19C53C != -1 && v8 == word_19C53C )
      {
        LOWORD(v9) = word_19992E;
        v15 = v9;
      }
      ++word_19992E;
    }
    v2 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v2);
  }
  for ( j = 0; j < word_19992E; ++j )
  {
    v11 = 13 * j;
    if ( WordArrayContains_C5A84(*(_WORD *)(v11 + dword_192B24 + 11), (int)v13, v1) )
      *(_BYTE *)(v11 + dword_192B24 + 4) = 1;
  }
  if ( (int16_t)v15 != -1 && word_19992E > 1 )
    sub_75802((int16_t)v15);
  result = word_1999D8;
  word_199932 = -1;
  if ( word_1999D8 > -1 )
  {
    result = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[word_1999D8]));
    word_199932 = result;
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B24: using guessed type int dword_192B24;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19992C: using guessed type int16_t word_19992C;
// 19992E: using guessed type int16_t word_19992E;
// 199932: using guessed type int16_t word_199932;
// 1999D8: using guessed type int16_t word_1999D8;
// 19C53C: using guessed type int16_t word_19C53C;


//----- (00075802) --------------------------------------------------------
int sub_75802(int result)
{
  _BYTE v1[13]; // [esp+0h] [ebp-10h] BYREF

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( word_19992E > 1 )
  {
    result = 13 * (int16_t)result;
    qmemcpy(v1, (void *)dword_192B24, sizeof(v1));
    qmemcpy((void *)dword_192B24, (void *)(dword_192B24 + result), 0xDu);
    qmemcpy((void *)(result + dword_192B24), v1, 0xDu);
  }
  word_19C53C = -1;
  return result;
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;
// 19C53C: using guessed type int16_t word_19C53C;


//----- (0007585D) --------------------------------------------------------
int sub_7585D_131(int a1)
{
  int v0; // edx
  int16_t v1; // cx
  int16_t v2; // si
  intptr_t v3; // eax   /* vlna 154 */
  _WORD *v4; // ebx
  int v6; // [esp+0h] [ebp-8h]
  int16_t v7; // [esp+4h] [ebp-4h]

  v6 = a1;   /* wave 184: spilled by `push eax` after enter */
  v0 = 1;
  v1 = 0;
  v2 = 0;
  v7 = 0;
  while ( v2 < word_19992E && !v7 )
  {
    v3 = dword_192B24 + 13 * v2;
    if ( *(_BYTE *)(v3 + 4) )
    {
      v4 = (_WORD *)(v6 + 2 * v1++);
      *v4 = *(_WORD *)(v3 + 11);
      if ( v1 >= 250 )
      {
        v7 = 1;
        ShowMessageByType_7A25F(&byte_199EFE, (int)aTooManyShipsIn, 0);
        v0 = 0;
      }
    }
    ++v2;
  }
  if ( !v1 )
    return 0;
  return v0;
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;
// 199EFE: using guessed type char byte_199EFE;


//----- (000758D9) --------------------------------------------------------
void sub_758D9( int a1)
{
  int16_t i; // bx
  _BOOL2 v2; // [esp+0h] [ebp-4h]

  v2 = 0;
  for ( i = 0; i < word_1999F8 && !v2; ++i )
  {
    if ( i != a1 && word_1906C8[6 * i] == word_1906C8[6 * a1] )
      v2 = word_1906CA[6 * i] == word_1906CA[6 * a1];
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7593D je epilog funkce */
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1999F8: using guessed type int16_t word_1999F8;


//----- (00075943) --------------------------------------------------------
int sub_75943( int a1)
{
  int v1; // ecx
  intptr_t result; // eax   /* vlna 154 */

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 13 * a1;
  memset((void *)(v1 + dword_192B24), -1, 13);   /* vlna 154 */
  result = dword_192B24;
  *(_BYTE *)(v1 + dword_192B24 + 4) = 0;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B24: using guessed type int dword_192B24;


//----- (00075970) --------------------------------------------------------
int sub_75970( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return 100 * a2 / word_17CF38[ships_197F9C[a1].design.size];
}
// 17CF38: using guessed type int16_t word_17CF38[];
// 197F9C: using guessed type int ships_197F9C;


//----- (00075999) --------------------------------------------------------
int sub_75999( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 < 20 )
    return 0;
  if ( a1 < 60 )
    return 1;
  if ( a1 < 120 )
    return 2;
  if ( a1 < 500 )
    return 3;
  return a2;
}


//----- (000759D3) --------------------------------------------------------
int sub_759D3()
{
  return 30;
}


//----- (000759D9) --------------------------------------------------------
char sub_759D9( int a1)
{
  int16_t v2; // bx
  int16_t v3; // si
  int v4; // edx
  int v5; // eax
  _WORD *v6; // eax
  int16_t *v7; // eax
  int16_t v8; // di
  uint8_t *v9; // eax
  int16_t v10; // cx
  int16_t v11; // bx
  _BYTE v13[80]; // [esp+0h] [ebp-2h] BYREF
  _DWORD v14[2]; // [esp+50h] [ebp+4Eh] BYREF
  int v15; // [esp+58h] [ebp+56h]
  int v16; // [esp+5Ch] [ebp+5Ah]
  int v17; // [esp+60h] [ebp+5Eh]
  int v18; // [esp+64h] [ebp+62h]
  int v19; // [esp+68h] [ebp+66h]
  _WORD *v20; // [esp+6Ch] [ebp+6Ah]
  int v21; // [esp+70h] [ebp+6Eh]
  int v22; // [esp+74h] [ebp+72h]
  _WORD *v23; // [esp+78h] [ebp+76h]
  int v24; // [esp+7Ch] [ebp+7Ah]
  char v25; // [esp+80h] [ebp+7Eh]

  v19 = 242;
  v21 = 284;
  v24 = 240;
  v22 = 282;
  v25 = 0;
  v2 = 0;
  v3 = 0;
  v4 = 0;
  qmemcpy(v14, "LMNO?@AB", sizeof(v14));
  while ( (int16_t)v4 < 67 && !v25 )
  {
    v5 = leaders_1930DC + 59 * (int16_t)v4;
    if ( *(char *)(v5 + 58) == currentPlayer_19999C && *(_BYTE *)(v5 + 57) == 1 && !*(_BYTE *)(v5 + 35) )
    {
      if ( a1 == *(_WORD *)(v5 + 53) )
      {
        v25 = 1;
        v3 = v4;
      }
      else
      {
        ++v2;
      }
    }
    ++v4;
  }
  if ( v25 )
  {
    v15 = 4 * v2;
    v6 = ((_WORD *)(uintptr_t)*(uint32_t *)(v15 + dword_193108));
    LOWORD(v4) = *v6;
    v18 = v4;
    LOWORD(v6) = v6[1];
    v23 = v6;
    v7 = FormatLeaderTitle_97588(v3, 1);
    sprintf(v13, "%s", (char *)v7);
    SetFontStyle_120BB5(0, (int)&byte_182078);
    v8 = v19;
    v16 = (int16_t)v21;
    PrintWrappedCenteredVEx_C5ED3((int16_t)v19 - 69, (int16_t)v21 + 3, 66, (uint16_t)v23, (int)v13, 2);
    FlicDraw_12A478(v8, v16, *(_DWORD *)(v15 + dword_193108));
    v17 = v18 + 2;
    v20 = v23 + 1;
    if ( (int8_t)leaderTable_1930DC[v3].eta <= 0 )
    {
      v9 = (uint8_t *)&v14[1];
      v11 = v17;
      v10 = (_WORD)v23 + 2;
    }
    else
    {
      DrawLeaderEta_956E2(v3, v8, v16, v18);
      v9 = (uint8_t *)v14;
      v10 = (int16_t)v20;
      v11 = v17;
    }
    sub_8F0BD(v24, v22, v11, v10, v9);
  }
  return v25;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182078: using guessed type char byte_182078;
// 1930DC: using guessed type int leaders_1930DC;
// 193108: using guessed type int dword_193108;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00075B5F) --------------------------------------------------------
int sub_75B5F( int a1, int a2, int a3, int16_t *a4, int a5)
{
  int v5; // eax

  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  LoadShipColorPalette_585E0(a1, a2);
  byte_199EFA = 1;
  SetPageOff_124D41();
  v5 = DrawFleetsScreen_72F92(a5);
  TogglePagesWithAudio_1077D(v5, a2, a3, a4);
  return ApplyPaletteChanges_131F7B();
}
// 199EFA: using guessed type char byte_199EFA;


//----- (00075B80) --------------------------------------------------------
int16_t sub_75B80(int16_t *a1, int a2, int a3, int a4, int a5)
{
  int v6; // edx
  int16_t v7; // ax
  int16_t i; // dx
  int16_t result; // ax
  char v11; // [esp+Ch] [ebp-4h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  if ( word_1999D8 <= -1
    || word_1999BE == word_1999D8 && word_19992A == *(_WORD *)(dword_1975C4 + 12) && word_19992A != -1 )
  {
    if ( word_19C53C > -1 && word_19992E > 1 )
    {
      v11 = 0;
      for ( i = 0; i < word_19992E && !v11; ++i )
      {
        if ( *(_WORD *)(13 * i + dword_192B24 + 11) == word_19C53C )
        {
          sub_75802(i);
          v11 = 1;
        }
      }
    }
  }
  else
  {
    word_1999BE = word_1999D8;
    word_19992A = *(_WORD *)(dword_1975C4 + 12);
    v6 = word_19992A;
    sub_7563F(word_1999D8);
    v7 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999D8]);
    LoadShipColorPalette_585E0(v7, v6);
  }
  if ( word_19992E > 0 )
  {
    byte_199EFC = word_19992E / (uint8_t)byte_199F14;
    if ( word_19992E % (int)(uint8_t)byte_199F14 > 0 )
      ++byte_199EFC;
  }
  if ( word_19992E <= 0 )
  {
    *(_WORD *)(dword_1975C4 + 12) = 0;
  }
  else
  {
    if ( *(_WORD *)(dword_1975C4 + 12) >= 0x1F4u )
      *(_WORD *)(dword_1975C4 + 12) = 0;
    sub_7545C(*(_WORD *)(dword_1975C4 + 12) * (uint8_t)byte_199F14);
  }
  if ( (uint8_t)byte_199EFC <= *(int16_t *)(dword_1975C4 + 12) )
    *(_WORD *)(dword_1975C4 + 12) = 0;
  result = (uint8_t)byte_199F14;
  *a1 = -1000;
  if ( result < word_19992E )
  {
    result = sub_115478(a2, a3, 0, a5, 0, a5, a4, a5, dword_1975C4, &unk_1792E8, 0);
    *a1 = result;
  }
  return result;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B24: using guessed type int dword_192B24;
// 1975C4: using guessed type int dword_1975C4;
// 19992A: using guessed type int16_t word_19992A;
// 19992E: using guessed type int16_t word_19992E;
// 1999BE: using guessed type int16_t word_1999BE;
// 1999D8: using guessed type int16_t word_1999D8;
// 199EFC: using guessed type char byte_199EFC;
// 199F14: using guessed type char byte_199F14;
// 19C53C: using guessed type int16_t word_19C53C;


//----- (00075D48) --------------------------------------------------------
void SendFleetToStar_75D48( int a1)
{
  int v2; // ecx
  char *v3; // eax
  int v4; // [esp-4h] [ebp-4Eh]
  int v5[25]; // [esp+0h] [ebp-4Ah] BYREF
  int64_t v6; // [esp+64h] [ebp+1Ah]
  int v7; // [esp+6Ch] [ebp+22h]
  char v8[100]; // [esp+C8h] [ebp+7Eh] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  memset(dword_192B6C, -1, 500);
  if ( (uint16_t)sub_7585D_131(dword_192B6C) )   /* 1.50 75D72: not hooked;  75D6D mov eax, dword_18AB6C */
  {
    CalcFleetTravel_FF799((int16_t *)dword_192B6C, a1, &byte_1992A8);
    if ( byte_1992AD )
    {
      SetShipsDestination_FFD08((int16_t *)dword_192B6C, a1, &byte_1992A8);
      Hook150_1E373F();   /* 1.50 075DAE */
      sub_77048(15, 52, 305, 182);
      word_1999BE = -1;
      byte_199EFE = 1;
      sub_74E04(0);
      goto LABEL_14;
    }
    if ( byte_1992A8 )
    {
      v2 = 113 * a1;
      strcpy(v8, GetHString_7A990(0x21u));
      sprintf(v5, "%s to %s", v8, (char *)(v2 + ((uint8_t*)stars_19306C)));
    }
    else if ( byte_1992AE )
    {
      if ( IsStarExploredBy_79E32(currentPlayer_19999C, a1) || IsPlayerOmniscient_79E06(currentPlayer_19999C) )
      {
        v4 = 113 * a1 + ((uint8_t*)stars_19306C);
        v3 = GetHString_7A990(0x90u);
        sprintf(v5, v3, v4);
      }
      else
      {
        strcpy((char *)v5, GetHString_7A990(0x91u));
      }
    }
    else
    {
      if ( !byte_1992B5 )
        goto LABEL_14;
      strcpy((char *)v5, GetHString_7A990(0x24u));
    }
    ShowMessageByType_7A25F(&byte_199EFE, (int)v5, 3);
  }
LABEL_14:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x75B58 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B6C: using guessed type int dword_192B6C;
// 19306C: using guessed type int stars_19306C;
// 1992A8: using guessed type char byte_1992A8;
// 1992AD: using guessed type char byte_1992AD;
// 1992AE: using guessed type char byte_1992AE;
// 1992B5: using guessed type char byte_1992B5;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999BE: using guessed type int16_t word_1999BE;
// 199EFE: using guessed type char byte_199EFE;


//----- (00075EE8) --------------------------------------------------------
int sub_75EE8( int a1)
{
  int16_t v2; // cx
  int16_t v3; // bx
  int16_t v4; // ax
  _BYTE v5[12]; // [esp+0h] [ebp-1Ch] BYREF
  int v6; // [esp+Ch] [ebp-10h] BYREF
  int v7; // [esp+10h] [ebp-Ch] BYREF
  int v8; // [esp+14h] [ebp-8h] BYREF
  int v9; // [esp+18h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = sub_78BB2(a1);
  v3 = sub_78BCF(a1);
  if ( g_orion150 )   /* 1.50 75F05: mov ebx, edx */
    v3 = a1;
  v4 = GetShipListOwner_77FE9(a1);
  sub_A432F(v2, v3, v4, &v9, &v6, &v8, &v7, (int)v5);
  /* wave 184: 75F32 - esi by the sub_75FE2 mode, then 7593B mov eax, esi */
  switch ( (uint16_t)sub_75FE2() )
  {
    case 0:
      return v9;
    case 1:
      return v6 + v7 + v8;
    case 2:
      return v9 - (v6 + v7 + v8);
    default:
      return 0;
  }
}


//----- (00075F79) --------------------------------------------------------
char sub_75F79(_WORD *a1, _WORD *a2)
{
  int16_t v3; // di
  int16_t v4; // si
  intptr_t v5; // eax   /* vlna 154 */
  int16_t v7; // [esp+4h] [ebp-4h]

  v3 = 0;
  v4 = 0;
  *a1 = 0;
  v7 = 0;
  *a2 = 0;
  while ( v4 < word_19992E && !v7 )
  {
    v5 = 13 * v4 + dword_192B24;
    if ( *(_BYTE *)(v5 + 4) )
    {
      if ( v3 )
      {
        if ( v3 == 1 )
        {
          v7 = 1;
          *a2 = *(_WORD *)(v5 + 11);
        }
      }
      else
      {
        *a1 = *(_WORD *)(v5 + 11);
      }
      ++v3;
    }
    ++v4;
  }
  return v7;
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;


//----- (00075FE2) --------------------------------------------------------
int sub_75FE2()
{
  int result; // eax

  result = -1;
  if ( currentScreen_199A08 == 29 || word_19990A == 1 && word_19990C == 1 )
    return 0;
  if ( word_19990A == 1 )
    return 2;
  if ( word_19990C == 1 )
    return 1;
  return result;
}
// 19990A: using guessed type int16_t word_19990A;
// 19990C: using guessed type int16_t word_19990C;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (00076028) --------------------------------------------------------
int sub_76028( int a1, _WORD *a2, _WORD *a3)
{
  int result; // eax
  int v4; // [esp+0h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = (uint8_t)byte_199F14;
  *a2 = 62 * (a1 % (uint8_t)byte_199F14) + word_1999A4;
  result = 60 * (a1 / v4) + word_1999A8;
  *a3 = result;
  return result;
}
// 1999A4: using guessed type int16_t word_1999A4;
// 1999A8: using guessed type int16_t word_1999A8;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F14: using guessed type char byte_199F14;


//----- (000760D1) --------------------------------------------------------
int sub_760D1( int a1, int a2, int a3, int a4)
{
  int v4; // esi
  int v5; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 129 * a1;
  LOWORD(a4) = word_17CF38[*(uint8_t *)(v4 + ((uint8_t*)ships_197F9C) + 16)];
  v5 = a4;
  if ( (uint16_t)GetBit_1276F0(v4 + ((uint8_t*)ships_197F9C) + 23, 0x24u)
    && !(uint16_t)GetBit_1276F0(v4 + ((uint8_t*)ships_197F9C) + 118, 0x24u) )
  {
    return 2 * a4;
  }
  return v5;
}
// 17CF38: using guessed type int16_t word_17CF38[];
// 197F9C: using guessed type int ships_197F9C;


//----- (00076127) --------------------------------------------------------
char sub_76127( int a1)
{
  int16_t v1; // dx
  uint16_t v2; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = ships_197F9C[a1].design.type;
  v2 = sub_75FE2();
  if ( !v2 )
    return 1;
  if ( v2 <= 1u )
    return v1 == 2 || v1 == 1 || v1 == 4;
  return v2 == 2 && v1 == 0;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000761A5) --------------------------------------------------------
void DrawFleetLocationInfo_761A5()
{
  int v0; // eax
  char *v1; // eax
  uint16_t v2; // ax
  char *v3; // eax
  char *v4; // esi
  uint16_t v5; // ax
  char *v6; // eax
  uint16_t v7; // ax
  int16_t v8; // ax
  int v9; // edx
  int16_t v10; // ax
  uint16_t v11; // ax
  char *v12; // eax
  char *v13; // eax
  int v14; // eax
  int v15; // esi
  int16_t v16; // di
  int v17; // eax
  uint16_t v18; // ax
  char *v19; // eax
  int v20; // [esp-Ch] [ebp-88h]
  int v21; // [esp-8h] [ebp-84h]
  int v22; // [esp-8h] [ebp-84h]
  int v23; // [esp-8h] [ebp-84h]
  int v24; // [esp-4h] [ebp-80h]
  int v25; // [esp-4h] [ebp-80h]
  int v26; // [esp-4h] [ebp-80h]
  int v27; // [esp-4h] [ebp-80h]
  int v28; // [esp-4h] [ebp-80h]
  int v29; // [esp-4h] [ebp-80h]
  char v30[80]; // [esp+0h] [ebp-7Ch] BYREF
  _BYTE v31[8]; // [esp+50h] [ebp-2Ch] BYREF
  int v32; // [esp+58h] [ebp-24h]
  int v33; // [esp+5Ch] [ebp-20h]
  int v34; // [esp+60h] [ebp-1Ch]
  int v35; // [esp+64h] [ebp-18h]
  int v36; // [esp+68h] [ebp-14h]
  int v37; // [esp+6Ch] [ebp-10h]
  char v38; // [esp+70h] [ebp-Ch]
  char v39; // [esp+74h] [ebp-8h]
  char v40; // [esp+78h] [ebp-4h]

  v34 = -1;
  v36 = -1;
  v37 = 0;
  v35 = 0;
  v32 = 3;
  v33 = 2;
  v40 = IsStarExploredBy_79E32(currentPlayer_19999C, selectedStar_199960);
  v39 = v40;
  memset(dword_192B6C, -1, 500);
  qmemcpy(v31, &byte_182078, sizeof(v31));
  v38 = 0;
  if ( (uint16_t)sub_7585D(dword_192B6C) )   /* 76216 mov eax, dword_18AB6C */
  {
    v38 = 1;
    CalcFleetTravel_FF799((int16_t *)dword_192B6C, selectedStar_199960, &byte_1992A8);
  }
  else
  {
    v0 = memset(&byte_1992A8, 0, 14);
    if ( v40
      || (v0 = currentPlayer_19999C, (uint8_t)players_197F98[currentPlayer_19999C].traits[27])
      || GetPlayerSeeAllFlag_94877(currentPlayer_19999C)
      || StarHasContactedColony_78F4B(selectedStar_199960) )
    {
      LOWORD(v0) = selectedStar_199960;
      v36 = 7;
      v37 = v0;
    }
    else
    {
      v36 = 8;
    }
  }
  if ( byte_1992A8 )
    goto LABEL_10;
  if ( byte_1992AA )
  {
    v36 = 4;
    goto LABEL_28;
  }
  if ( byte_1992AE )
  {
    if ( !v39 )
    {
      LOWORD(v0) = (uint8_t)byte_1992B1;
      v36 = 6;
LABEL_27:
      v37 = v0;
      goto LABEL_28;
    }
    LOWORD(v0) = (uint8_t)byte_1992B1;
    v37 = v0;
    LOWORD(v0) = selectedStar_199960;
    v36 = 5;
  }
  else
  {
    if ( byte_1992B5 )
    {
      v36 = 9;
      goto LABEL_28;
    }
    if ( !byte_1992AD )
    {
LABEL_28:
      switch ( (int16_t)v36 )
      {
        case 0:
          v24 = ((uint8_t*)stars_19306C) + 113 * (int16_t)v37;
          v1 = GetHString_7A990(0x67u);
          sprintf(v30, v1, v24);
          goto LABEL_34;
        case 1:
          v25 = 113 * (int16_t)v35 + ((uint8_t*)stars_19306C);
          if ( (_WORD)v37 == 1 )
          {
            v21 = 1;
            v2 = 105;
          }
          else
          {
            v21 = (int16_t)v37;
            v2 = 106;
          }
          v3 = GetHString_7A990(v2);
          sprintf(v30, v3, v21, v25);
          goto LABEL_34;
        case 2:
          if ( (_WORD)v37 == 1 )
          {
            v26 = 1;
            v5 = 107;
          }
          else
          {
            v26 = (int16_t)v37;
            v5 = 108;
          }
          v6 = GetHString_7A990(v5);
          sprintf(v30, v6, v26);
LABEL_34:
          v4 = &byte_182078;
          goto LABEL_42;
        case 3:
          v7 = 33;
          goto LABEL_40;
        case 4:
          v7 = 110;
          goto LABEL_40;
        case 5:
          v27 = ((uint8_t*)stars_19306C) + 113 * (int16_t)v35;
          if ( (_WORD)v37 == 1 )
          {
            v22 = 1;
            v11 = 111;
          }
          else
          {
            v22 = (int16_t)v37;
            v11 = 112;
          }
          v12 = GetHString_7A990(v11);
          sprintf(v30, v12, v22, v27);
          goto LABEL_41;
        case 6:
          v28 = (int16_t)v37;
          v13 = GetHString_7A990(0xEBu);
          sprintf(v30, v13, v28);
          goto LABEL_41;
        case 7:
          v14 = 113 * selectedStar_199960;
          LOWORD(v14) = *(char *)(((uint8_t*)stars_19306C) + v14 + 20);
          v34 = v14;
          if ( (uint16_t)v14 >= 8u )
          {
            v34 = -1;
            qmemcpy(v31, &unk_182088, sizeof(v31));
          }
          v15 = 113 * (int16_t)v37;
          v16 = *(char *)(currentPlayer_19999C + v15 + ((uint8_t*)stars_19306C) + 66);
          if ( *(char *)(currentPlayer_19999C + v15 + ((uint8_t*)stars_19306C) + 66) == -1 || !HasColonyAtStar_79D1C(currentPlayer_19999C, v37) )
          {
            strcpy(v30, (char *)(113 * (int16_t)v37 + ((uint8_t*)stars_19306C)));
          }
          else
          {
            v17 = leaders_1930DC + 59 * v16;
            if ( *(char *)(v17 + 55) <= 0 )
            {
              sprintf(v30, "%s (%s)", (char *)(v15 + ((uint8_t*)stars_19306C)), (char *)(leaders_1930DC + 59 * v16));
            }
            else
            {
              v29 = *(char *)(v17 + 55);
              v23 = leaders_1930DC + 59 * v16;
              v20 = ((uint8_t*)stars_19306C) + v15;
              if ( *(_BYTE *)(v17 + 55) == 1 )
                v18 = 146;
              else
                v18 = 147;
              v19 = GetHString_7A990(v18);
              sprintf(v30, v19, v20, v23, v29);
            }
          }
          break;
        case 8:
          v7 = 148;
          goto LABEL_40;
        case 9:
          v7 = 115;
LABEL_40:
          strcpy(v30, GetHString_7A990(v7));
LABEL_41:
          v4 = (char *)&unk_182088;
LABEL_42:
          qmemcpy(v31, v4, sizeof(v31));
          break;
        default:
          break;
      }
      FitFontToWidth_8FDA1((int)v30, (int)v31, v32, v33, 0, 189, 1);
      if ( (int16_t)v34 != -1 && !v38 )
      {
        v8 = (uint8_t)byte_10010[players_197F98[(int16_t)v34].color];
        if ( v8 == 32 )
          v8 = 15;
        qmemcpy(v31, BuildColorRamp_8E5C5(HIWORD(fontIndex_1B61E4), v8, v8 + 6), sizeof(v31));
        sub_8FE0A((int)v31);
      }
      v9 = 166 - (int16_t)GetStringWidth_12066F((int)v30) / 2;
      v10 = GetFontHeight_122259();
      Print_1212B3(v9 + 3, (21 - v10 + 2) / 2 + 248, (int)v30);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x75B59 je epilog funkce */
    }
    v0 = ((uint8_t*)stars_19306C) + 113 * selectedStar_199960;
    if ( *(_BYTE *)(v0 + 22) == 6 )
    {
LABEL_10:
      v36 = 3;
      goto LABEL_28;
    }
    LOWORD(v0) = *(char *)(v0 + 20);
    v34 = v0;
    if ( !byte_1992AC )
    {
      LOWORD(v0) = selectedStar_199960;
      v36 = 0;
      goto LABEL_27;
    }
    if ( !v39 )
    {
      LOWORD(v0) = (uint8_t)byte_1992AC;
      v36 = 2;
      goto LABEL_27;
    }
    LOWORD(v0) = (uint8_t)byte_1992AC;
    v37 = v0;
    LOWORD(v0) = selectedStar_199960;
    v36 = 1;
  }
  v35 = v0;
  goto LABEL_28;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182078: using guessed type char byte_182078;
// 192B6C: using guessed type int dword_192B6C;
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1992A8: using guessed type char byte_1992A8;
// 1992AA: using guessed type char byte_1992AA;
// 1992AC: using guessed type char byte_1992AC;
// 1992AD: using guessed type char byte_1992AD;
// 1992AE: using guessed type char byte_1992AE;
// 1992B1: using guessed type char byte_1992B1;
// 1992B5: using guessed type char byte_1992B5;
// 199960: using guessed type int16_t selectedStar_199960;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1B61E4: using guessed type int fontIndex_1B61E4;


