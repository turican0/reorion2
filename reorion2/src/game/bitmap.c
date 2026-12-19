#include <stdarg.h>
#include "orion_common.h"

/* cursor, bitmaps, beam lines (0x12E332 - 0x13165C) */

//----- (0012E332) --------------------------------------------------------
char *ClearCursorImage_12E332( int a1)
{
  char *result; // eax

  result = (char *)(dword_1BB900 + 576 * a1);
  MemSet_127678(result, 0x240u, 0);
  return result;
}
// 1BB900: using guessed type int dword_1BB900;


//----- (0012E374) --------------------------------------------------------
int sub_12E374(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int result; // eax
  int v6; // [esp+Ch] [ebp-34h]
  int v7; // [esp+10h] [ebp-30h]
  int v8; // [esp+14h] [ebp-2Ch]
  int v9; // [esp+24h] [ebp-1Ch]
  _BYTE *v10; // [esp+28h] [ebp-18h]
  int v11; // [esp+2Ch] [ebp-14h]
  int16_t v12; // [esp+30h] [ebp-10h]
  int16_t v13; // [esp+34h] [ebp-Ch]
  int16_t v14; // [esp+38h] [ebp-8h]
  int16_t v15; // [esp+3Ch] [ebp-4h]

  v14 = a3;
  v13 = a4;
  curFlic_1BC2A8 = (int)a2;
  v15 = *a2;
  v12 = a2[1];
  v6 = a3 * *a2 / 100;
  v9 = v12 * a4 / 100;
  if ( v6 <= 0 || v9 <= 0 )
    return InitPictureHeader_12D943(1, 1, a1);
  v11 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  if ( a2 == a1 )
  {
    v10 = (_BYTE *)(curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16)));
  }
  else
  {
    InitPictureHeader_12D943(v6, v9, a1);
    v10 = a1 + 8;
  }
  v7 = a3;
  v8 = a4;
  if ( a3 < 100 && a4 > 100 )
    v14 = 100;
  if ( v14 > 100 && a4 < 100 )
    v13 = 100;
  if ( v14 > 100 || v13 > 100 )
    sub_147935(v11, v14, v13, (int)v10, v15, v12, v6, v9);
  if ( a3 > 100 )
    v7 = 100;
  if ( a4 > 100 )
    v8 = 100;
  if ( v7 < 100 || v8 < 100 )
    sub_147A12(v11, v14, v13, v10, v15, v12, v6, v9);
  result = (int)a2;
  if ( a2 == a1 )
  {
    *(_WORD *)curFlic_1BC2A8 = v6;
    result = v12 * a4 / 100;
    *(_WORD *)(curFlic_1BC2A8 + 2) = v9;
  }
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012E550) --------------------------------------------------------
int16_t *sub_12E550(int16_t *a1, int16_t *a2, int a3)
{
  int16_t *result; // eax
  int *v5; // [esp+Ch] [ebp-18h]
  int *v6; // [esp+10h] [ebp-14h]
  int16_t v7; // [esp+1Ch] [ebp-8h]
  int16_t v8; // [esp+20h] [ebp-4h]

  curFlic_1BC2A8 = (int)a2;
  v7 = *a2;
  v8 = a2[1];
  v5 = (int *)((char *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6]);
  if ( a2 == a1 )
  {
    v6 = (int *)((char *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6]);
  }
  else
  {
    InitPictureHeader_12D943(v7, v8, a1);
    v6 = (int *)(a1 + 8);
  }
  if ( a3 < 100 )
  {
    if ( a3 )
    {
      return (int16_t *)sub_147ABC(v5, a3, v6, v7, v8);
    }
    else
    {
      result = a2;
      if ( a2 != a1 )
        return (int16_t *)MemCopy_12779E(v6, v5, v8 * v7);
    }
  }
  else
  {
    result = a1;
    MemSet_127678((char *)a1, v8 * v7, 0);
  }
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012E64F) --------------------------------------------------------
char sub_12E64F(int16_t *a1, int16_t *a2, int a3, int a4)
{
  uint8_t *v6; // [esp+Ch] [ebp-1Ch]
  _BYTE *v7; // [esp+10h] [ebp-18h]
  int16_t v8; // [esp+24h] [ebp-4h]

  curFlic_1BC2A8 = (int)a2;
  v8 = *a2;
  v6 = (uint8_t *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6];
  if ( a2 == a1 )
  {
    v7 = (char *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6];
  }
  else
  {
    InitPictureHeader_12D943(v8, a2[1], a1);
    v7 = a1 + 8;
    sub_12E0B2((int)a1, a2);
  }
  if ( a4 )
    return sub_147C6A(v6, a3, v7, v8);
  else
    return sub_147B89((char *)v6, a3, v7, v8);
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012E8D4) --------------------------------------------------------
char sub_12E8D4(int16_t *a1, int16_t *a2, int a3)
{
  char *v5; // [esp+Ch] [ebp-18h]
  _BYTE *v6; // [esp+10h] [ebp-14h]
  int16_t v7; // [esp+1Ch] [ebp-8h]
  int16_t v8; // [esp+20h] [ebp-4h]

  curFlic_1BC2A8 = (int)a2;
  v7 = *a2;
  v8 = a2[1];
  v5 = (char *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6];
  if ( a2 == a1 )
  {
    v6 = (char *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6];
  }
  else
  {
    InitPictureHeader_12D943(v7, a2[1], a1);
    v6 = a1 + 8;
    sub_12E0B2((int)a1, a2);
  }
  return sub_147E23(v5, (int)&remapTables_1BA358[256 * a3], v6, v7, v8);
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012E9A1) --------------------------------------------------------
_DWORD *sub_12E9A1(int a1, int a2, int a3)
{
  int v3; // edx
  _DWORD *result; // eax
  int v5; // edx
  int j; // [esp+Ch] [ebp-30h]
  int i; // [esp+10h] [ebp-2Ch]
  int v9; // [esp+18h] [ebp-24h]
  int v10; // [esp+20h] [ebp-1Ch] BYREF
  int v11; // [esp+24h] [ebp-18h] BYREF
  int v12; // [esp+28h] [ebp-14h] BYREF
  char v13; // [esp+2Ch] [ebp-10h]
  char v14[4]; // [esp+30h] [ebp-Ch] BYREF
  char v15[4]; // [esp+34h] [ebp-8h] BYREF
  char v16[4]; // [esp+38h] [ebp-4h] BYREF

  v13 = a3;
  byte_1BC38C = a3;
  v3 = (a3 << 8) + 4;
  result = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)a1, v3);
  dword_1845E8 = (int)result;
  if ( !result )
    ExitWithMessage_126487(aNotEnoughSpace_0, v3);
  for ( i = 0; i < 256; ++i )
  {
    v5 = (uint8_t)byte_1BB35A[4 * i];
    sub_132137(byte_1BB359[4 * i], v5, byte_1BB35B[4 * i], &v12, &v11, &v10);
    for ( j = 0; v13 > j; ++j )
    {
      if ( *(char *)(j + a2) < 0 || *(char *)(j + a2) > 100 )
        ExitWithMessage_126487(aBrightenPerecn, v5);
      v9 = v11 * 10 * *(char *)(j + a2) / 1000 + v11;
      if ( v9 > 1000 )
        v9 = 1000;
      sub_13234E(v12, v9, v10, v14, v15, v16);
      v5 = sub_1338C9(v14[0], v15[0], v16[0]);
      *(_BYTE *)(dword_1845E8 + i + (j << 8)) = v5;
    }
    sub_1131F0(v13, v5);
    result = (_DWORD *)i;
  }
  return result;
}
// 1845E8: using guessed type int dword_1845E8;
// 1BC38C: using guessed type char byte_1BC38C;


//----- (0012EB23) --------------------------------------------------------
char sub_12EB23(int a1, int a2, _WORD *a3, int *a4, unsigned int a5)
{
  int v5; // eax
  int v8; // [esp+18h] [ebp-5Ch]
  int v9; // [esp+24h] [ebp-50h]
  int v10; // [esp+3Ch] [ebp-38h]
  int v11; // [esp+40h] [ebp-34h]
  int v12; // [esp+44h] [ebp-30h]
  int v13; // [esp+44h] [ebp-30h]
  int v14; // [esp+48h] [ebp-2Ch]
  char *v15; // [esp+4Ch] [ebp-28h]
  int v16; // [esp+50h] [ebp-24h]
  int v17; // [esp+54h] [ebp-20h]
  char *v18; // [esp+58h] [ebp-1Ch]
  char *v19; // [esp+60h] [ebp-14h]
  char *v20; // [esp+60h] [ebp-14h]
  char *v21; // [esp+68h] [ebp-Ch]
  int16_t v22; // [esp+6Ch] [ebp-8h]
  int16_t v23; // [esp+70h] [ebp-4h]

  dword_1BC358 = a5;
  curFlic_1BC2A8 = (int)a4;
  v10 = *(int16_t *)a4;
  v11 = *a4 >> 16;
  v19 = (char *)a4 + a4[(*(int *)((char *)a4 + 2) >> 16) + 3];
  if ( a1 >= 0 || (v5 = -a1, -a1 < v10) )
  {
    if ( a2 >= 0 || (v5 = -a2, -a2 < v11) )
    {
      v15 = (char *)a4 + a4[(*(int *)((char *)a4 + 2) >> 16) + 3];
      if ( a1 >= 0 && a2 >= 0 )
      {
        v18 = (char *)a4 + a4[(*(int *)((char *)a4 + 2) >> 16) + 3];
      }
      else if ( a1 >= 0 )
      {
        v18 = &v19[v10 * -a2];
      }
      else
      {
        v18 = a2 >= 0 ? &v19[-a1] : &v19[v10 * -a2 - a1];
      }
      curFlic_1BC2A8 = (int)a3;
      v23 = *a3;
      LOWORD(v5) = a3[1];
      v22 = v5;
      v20 = (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6];
      if ( (int16_t)v5 >= a2 )
      {
        LOBYTE(v5) = *a3;
        if ( v23 >= a1 )
        {
          if ( a1 < 0 && a2 < 0 )
          {
            v21 = (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6];
          }
          else if ( a1 < 0 )
          {
            v21 = &v20[a2 * v23];
          }
          else if ( a2 < 0 )
          {
            v21 = &v20[a1];
          }
          else
          {
            v21 = &v20[a1 + a2 * v23];
          }
          if ( a1 >= 0 )
            v12 = 0;
          else
            v12 = -a1;
          if ( v10 + a1 > v23 )
            v12 += v10 + a1 - v23;
          v9 = v12;
          if ( a1 < 0 )
            v13 = 0;
          else
            v13 = a1;
          if ( v10 + a1 < v23 )
            v13 += v23 - a1 - v10;
          if ( a1 >= 0 )
            v14 = a1;
          else
            v14 = 0;
          if ( v10 + a1 >= v23 )
            v16 = v23;
          else
            v16 = v10 + a1;
          if ( a2 >= 0 )
            v8 = a2;
          else
            v8 = 0;
          if ( v10 + a2 >= v22 )
            v17 = v22;
          else
            v17 = v11 + a2;
          if ( v18 < v15 )
            v18 = v15;
          if ( v21 < (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6] )
            v21 = (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6];
          LOBYTE(v5) = sub_147F7B(v18, v9, v13, v21, v16 - v14, v17 - v8);
        }
      }
    }
  }
  return v5;
}
// 12EB23: could not find valid save-restore pair for ebx
// 1BC2A8: using guessed type int curFlic_1BC2A8;
// 1BC358: using guessed type int dword_1BC358;


//----- (0012EEE7) --------------------------------------------------------
int sub_12EEE7(int16_t *a1, int16_t *a2, int a3, int a4)
{
  int v6; // [esp+Ch] [ebp-20h]
  int v7; // [esp+10h] [ebp-1Ch]
  int v8; // [esp+14h] [ebp-18h]
  int16_t v9; // [esp+24h] [ebp-8h]
  int16_t v10; // [esp+28h] [ebp-4h]

  v8 = GetRandomSeed_12484C();
  curFlic_1BC2A8 = (int)a2;
  v9 = *a2;
  v10 = a2[1];
  v6 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  if ( a2 == a1 )
  {
    v7 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  }
  else
  {
    InitPictureHeader_12D943(v9, v10, a1);
    v7 = (int)(a1 + 8);
    sub_12E0B2((int)a1, a2);
  }
  sub_147E9F(v6, a4, a3, v7, v9, v10);
  return SetRandomSeed_124820(v8);
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012EFBD) --------------------------------------------------------
char sub_12EFBD(int a1, int a2, _WORD *a3, int *a4, int a5)
{
  int16_t v5; // ax
  int v8; // [esp+10h] [ebp-5Ch]
  int v9; // [esp+14h] [ebp-58h]
  int v10; // [esp+18h] [ebp-54h]
  int v11; // [esp+1Ch] [ebp-50h]
  int v12; // [esp+34h] [ebp-38h]
  int v13; // [esp+38h] [ebp-34h]
  int v14; // [esp+3Ch] [ebp-30h]
  int v15; // [esp+3Ch] [ebp-30h]
  int v16; // [esp+40h] [ebp-2Ch]
  char *v17; // [esp+44h] [ebp-28h]
  int v18; // [esp+48h] [ebp-24h]
  int v19; // [esp+4Ch] [ebp-20h]
  char *v20; // [esp+50h] [ebp-1Ch]
  char *v21; // [esp+58h] [ebp-14h]
  char *v22; // [esp+58h] [ebp-14h]
  char *v23; // [esp+60h] [ebp-Ch]
  int16_t v24; // [esp+64h] [ebp-8h]
  int16_t v25; // [esp+68h] [ebp-4h]

  curFlic_1BC2A8 = (int)a4;
  v12 = *(int16_t *)a4;
  v13 = *a4 >> 16;
  v21 = (char *)a4 + a4[(*(int *)((char *)a4 + 2) >> 16) + 3];
  v17 = v21;
  if ( a1 >= 0 && a2 >= 0 )
  {
    v20 = (char *)a4 + a4[(*(int *)((char *)a4 + 2) >> 16) + 3];
  }
  else if ( a1 >= 0 )
  {
    v20 = &v21[v12 * -a2];
  }
  else if ( a2 >= 0 )
  {
    v20 = &v21[-a1];
  }
  else
  {
    v20 = &v21[v12 * -a2 - a1];
  }
  curFlic_1BC2A8 = (int)a3;
  v25 = *a3;
  v5 = a3[1];
  v24 = v5;
  v22 = (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6];
  if ( v5 >= a2 )
  {
    LOBYTE(v5) = *a3;
    if ( v25 >= a1 )
    {
      if ( a1 < 0 && a2 < 0 )
      {
        v23 = (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6];
      }
      else if ( a1 < 0 )
      {
        v23 = &v22[a2 * v25];
      }
      else if ( a2 < 0 )
      {
        v23 = &v22[a1];
      }
      else
      {
        v23 = &v22[a1 + a2 * v25];
      }
      if ( a1 >= 0 )
        v14 = 0;
      else
        v14 = -a1;
      if ( v12 + a1 > v25 )
        v14 += v12 + a1 - v25;
      v11 = v14;
      if ( a1 < 0 )
        v15 = 0;
      else
        v15 = a1;
      if ( v12 + a1 < v25 )
        v15 += v25 - a1 - v12;
      if ( a1 >= 0 )
        v16 = a1;
      else
        v16 = 0;
      if ( v12 + a1 >= v25 )
        v18 = v25;
      else
        v18 = v12 + a1;
      v9 = v18 - v16;
      if ( a2 >= 0 )
        v8 = a2;
      else
        v8 = 0;
      if ( v12 + a2 >= v24 )
        v19 = v24;
      else
        v19 = v13 + a2;
      v10 = v19 - v8;
      if ( a5 == 1 )
      {
        if ( v20 < v17 )
          v20 = v17;
        if ( v23 < v22 )
          v23 = (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6];
        LOBYTE(v5) = sub_147FDF(v20, v11, v15, v23, v9, v10);
      }
      else
      {
        if ( v20 < v17 )
          v20 = v17;
        if ( v23 < v22 )
          v23 = (char *)a3 + *(_DWORD *)&a3[2 * (*(int *)(a3 + 1) >> 16) + 6];
        LOBYTE(v5) = sub_147F3E(v20, v11, v15, v23, v9, v10);
      }
    }
  }
  return v5;
}
// 12EFBD: could not find valid save-restore pair for ebx
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012F2A2) --------------------------------------------------------
int sub_12F2A2(int16_t *a1, int a2, int a3)
{
  curFlic_1BC2A8 = (int)a1;
  return sub_14801C(
           (int *)(curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16))),
           a2,
           a3,
           *a1,
           a1[1]);
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012F498) --------------------------------------------------------
char sub_12F498(int16_t *a1, int a2, int a3, int a4, int a5)
{
  int i; // [esp+30h] [ebp-4Ch]
  char *v7; // [esp+4Ch] [ebp-30h]
  int16_t v8; // [esp+74h] [ebp-8h]
  int16_t v9; // [esp+78h] [ebp-4h]

  curFlic_1BC2A8 = (int)a1;
  v8 = *a1;
  v9 = a1[1];
  v7 = (char *)(curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16)));
  dword_1BD09C = (int)byte_1BC89C;
  sub_1380E0(a3, a5);
  for ( i = 0; i < 256; ++i )
    *(_BYTE *)(i + dword_1BD09C) = *(_BYTE *)(a4 + *(uint8_t *)(i + dword_1BD09C));
  return sub_147E61(v7, dword_1BD09C, v8, v8, v9);
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;
// 1BD09C: using guessed type int dword_1BD09C;


//----- (0012F578) --------------------------------------------------------
int DrawPictureToBitmap_12F578(int a1, int a2)
{
  int result; // eax
  int16_t v3; // ax
  int v5; // [esp+8h] [ebp-A4h]
  int i; // [esp+28h] [ebp-84h]
  int v7; // [esp+68h] [ebp-44h]
  int v8; // [esp+70h] [ebp-3Ch]
  int v9; // [esp+74h] [ebp-38h]
  int v10; // [esp+80h] [ebp-2Ch]
  int v11; // [esp+84h] [ebp-28h]
  int v12; // [esp+8Ch] [ebp-20h]
  int16_t v13; // [esp+90h] [ebp-1Ch]
  int16_t v14; // [esp+94h] [ebp-18h]
  int v15; // [esp+A4h] [ebp-8h]
  int16_t v16; // [esp+A8h] [ebp-4h]

  curFlic_1BC2A8 = a2;
  v13 = *(_WORD *)a2;
  v14 = *(_WORD *)(a2 + 2);
  CreateBlankPicture_12D8F5(*(_WORD *)a2, v14, a1);
  curFlic_1BC2A8 = a2;
  if ( (*(_BYTE *)(a2 + 11) & 3) == 1 )
    return (int)MemCopy_12779E(
                  (_BYTE *)(a1 + 16),
                  (_BYTE *)(curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16))),
                  v14 * v13);
  if ( *(_BYTE *)(curFlic_1BC2A8 + 9) )
    v15 = *(uint8_t *)(curFlic_1BC2A8 + 9)
        * ((*(int *)(curFlic_1BC2A8 + 2) >> 16)
         / *(uint8_t *)(curFlic_1BC2A8 + 9));
  else
    LOWORD(v15) = 0;
  for ( i = (int16_t)v15; ; ++i )
  {
    result = *(int *)(curFlic_1BC2A8 + 2) >> 16;
    if ( result < i )
      break;
    v7 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * i);
    v5 = *(uint16_t *)(v7 + 2);
    v8 = v13 * v5;
    v10 = v8;
    v12 = 2;
    while ( v14 > v5 )
    {
      v16 = *(_WORD *)(v7 + 2 * v12);
      v3 = *(_WORD *)(v7 + 2 * v12 + 2);
      v12 += 2;
      if ( v16 )
      {
        v10 += v3;
        v9 = 2 * v12;
        v11 = v16 + v10;
        while ( v10 < v11 )
        {
          *(_BYTE *)(v10 + a1 + 16) = *(_BYTE *)(v9 + v7);
          ++v9;
          ++v10;
        }
        v12 += (v16 + 1) / 2;
      }
      else
      {
        v5 += v3;
        v8 += v3 * v13;
        v10 = v8;
      }
    }
  }
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012F7E6) --------------------------------------------------------
int AddPictureToBitmap_12F7E6(int result, int a2, int16_t *a3, int16_t *a4)
{
  int16_t v4; // ax
  int16_t v5; // ax
  int v6; // [esp+4h] [ebp-F8h]
  int i; // [esp+10h] [ebp-ECh]
  int v8; // [esp+10h] [ebp-ECh]
  int v9; // [esp+10h] [ebp-ECh]
  int v10; // [esp+20h] [ebp-DCh]
  int j; // [esp+28h] [ebp-D4h]
  int v12; // [esp+34h] [ebp-C8h]
  int v13; // [esp+38h] [ebp-C4h]
  int v14; // [esp+70h] [ebp-8Ch]
  int v15; // [esp+74h] [ebp-88h]
  int v16; // [esp+78h] [ebp-84h]
  int v17; // [esp+7Ch] [ebp-80h]
  int v18; // [esp+7Ch] [ebp-80h]
  int v19; // [esp+80h] [ebp-7Ch]
  int v20; // [esp+88h] [ebp-74h]
  int v21; // [esp+88h] [ebp-74h]
  int v22; // [esp+94h] [ebp-68h]
  int v23; // [esp+94h] [ebp-68h]
  int v24; // [esp+98h] [ebp-64h]
  int v25; // [esp+A0h] [ebp-5Ch]
  int v26; // [esp+A8h] [ebp-54h]
  int16_t v27; // [esp+B8h] [ebp-44h]
  int v28; // [esp+BCh] [ebp-40h]
  int16_t v29; // [esp+D0h] [ebp-2Ch]
  int16_t v30; // [esp+D4h] [ebp-28h]
  int16_t v31; // [esp+D8h] [ebp-24h]
  int v32; // [esp+E8h] [ebp-14h]
  int v33; // [esp+ECh] [ebp-10h]
  int16_t v34; // [esp+F0h] [ebp-Ch]
  int16_t v35; // [esp+F4h] [ebp-8h]
  int16_t v36; // [esp+F8h] [ebp-4h]

  v28 = result;
  curFlic_1BC2A8 = (int)a4;
  v12 = *a4;
  v13 = *(int *)a4 >> 16;
  if ( (*((_BYTE *)a4 + 11) & 3) != 1 )
    ExitWithMessage_126487(aAddPictureToBi, a2);
  curFlic_1BC2A8 = (int)a3;
  v27 = *a3;
  v29 = *a3 + result - 1;
  v30 = a3[1] + a2 - 1;
  result = (int16_t)result;
  if ( (int16_t)v28 < v12 )
  {
    result = (int16_t)a2;
    if ( (int16_t)a2 < v13 && v29 >= 0 && v30 >= 0 )
    {
      v16 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
      if ( (v28 & 0x8000u) != 0 )
      {
        v32 = -v28;
        v10 = 0;
      }
      else
      {
        LOWORD(v32) = 0;
        v10 = (int16_t)v28;
      }
      if ( (a2 & 0x8000u) != 0 )
      {
        v33 = -a2;
        v34 = 0;
      }
      else
      {
        LOWORD(v33) = 0;
        v34 = a2;
      }
      if ( v29 >= v12 - 1 )
        v35 = v12 - v10;
      else
        v35 = *a3 + v28 - v10;
      if ( v30 >= v13 - 1 )
        v36 = v13 - v34;
      else
        v36 = a3[1] + a2 - v34;
      if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 3) == 1 )
      {
        v17 = (int16_t)v33 * v27 + (int16_t)v32;
        v22 = v12 * v34 + v10;
        for ( i = 0; ; ++i )
        {
          result = v36;
          if ( v36 <= i )
            break;
          for ( j = 0; v35 > j; ++j )
          {
            if ( *(_BYTE *)(v17 + v16) )
              *((_BYTE *)a4 + v22 + 16) = *(_BYTE *)(v17 + v16);
            ++v17;
            ++v22;
          }
          v17 += v27 - v35;
          v22 += v12 - v35;
        }
      }
      else
      {
        v6 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
        v8 = *(uint16_t *)(v6 + 2);
        v24 = (int16_t)v28 + v34 * v12;
        v23 = v24;
        v19 = 2;
        while ( (int16_t)v33 > v8 )
        {
          v4 = *(_WORD *)(v6 + 2 * v19);
          if ( v4 )
            v19 += (v4 + 1) / 2;
          else
            v8 += *(uint16_t *)(v6 + 2 * v19 + 2);
          v19 += 2;
        }
        if ( (int16_t)v33 < v8 )
        {
          v24 += v12 * (v8 - (int16_t)v33);
          v23 = v24;
        }
        v9 = v8 - (int16_t)v33;
        v14 = (int16_t)v32 + v24;
        v15 = v35 + (int16_t)v32 + v24;
        while ( 1 )
        {
          result = v36;
          if ( v36 <= v9 )
            break;
          v31 = *(_WORD *)(v6 + 2 * v19);
          v5 = *(_WORD *)(v6 + 2 * v19 + 2);
          v19 += 2;
          if ( v31 )
          {
            v23 += v5;
            v18 = 2 * v19;
            v20 = v31 + v23;
            if ( v23 < v15 )
            {
              if ( v23 < v14 )
              {
                v26 = v14 - v23;
                if ( v31 < v14 - v23 )
                  v26 = v31;
                v18 += v26;
                v23 += v26;
              }
              v25 = v15 - v23;
              if ( v15 >= v20 )
                v25 = v20 - v23;
              v21 = v25 + v23;
              while ( v23 < v21 )
              {
                *((_BYTE *)a4 + v23 + 16) = *(_BYTE *)(v18 + v6);
                ++v18;
                ++v23;
              }
            }
            v19 += (v31 + 1) / 2;
          }
          else
          {
            v9 += v5;
            v24 += v12 * v5;
            v23 = v24;
            v14 = (int16_t)v32 + v24;
            v15 = v35 + (int16_t)v32 + v24;
          }
        }
      }
    }
  }
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012FDFF) --------------------------------------------------------
int sub_12FDFF( int a1, int a2, int a3,
        int16_t *a4,
        int16_t *a5,
        int16_t *a6,
        int16_t *a7,
        int16_t *a8,
        int16_t *a9,
        int16_t *a10,
        int16_t *a11)
{
  int16_t v11; // bx
  int16_t v12; // bx
  int16_t v13; // bx
  int16_t v14; // bx
  int16_t v15; // bx
  int16_t v16; // bx
  int16_t v17; // bx
  int v18; // ebx
  int result; // eax
  int v21; // [esp+10h] [ebp-20h]
  int v22; // [esp+14h] [ebp-1Ch]
  int16_t v23; // [esp+2Ch] [ebp-4h]
  int16_t v24; // [esp+2Ch] [ebp-4h]
  int16_t v25; // [esp+2Ch] [ebp-4h]
  int16_t v26; // [esp+2Ch] [ebp-4h]

  v21 = *a4 + a2 / 2;
  v22 = *a5 + a3 / 2;
  *a6 = a2 + *a4 - 1;
  *a7 = *a5;
  *a8 = a2 + *a4 - 1;
  *a9 = a3 + *a5 - 1;
  *a10 = *a4;
  *a11 = a3 + *a5 - 1;
  v23 = *a4;
  v11 = CosScale_138776(a1, *a4 - (int16_t)v21) + v21;
  *a4 = v11 - SinScale_138615(a1, *a5 - (int16_t)v22);
  v12 = CosScale_138776(a1, *a5 - (int16_t)v22) + v22;
  *a5 = SinScale_138615(a1, v23 - (int16_t)v21) + v12;
  v24 = *a6;
  v13 = CosScale_138776(a1, *a6 - (int16_t)v21) + v21;
  *a6 = v13 - SinScale_138615(a1, *a7 - (int16_t)v22);
  v14 = CosScale_138776(a1, *a7 - (int16_t)v22) + v22;
  *a7 = SinScale_138615(a1, v24 - (int16_t)v21) + v14;
  v25 = *a8;
  v15 = CosScale_138776(a1, *a8 - (int16_t)v21) + v21;
  *a8 = v15 - SinScale_138615(a1, *a9 - (int16_t)v22);
  v16 = CosScale_138776(a1, *a9 - (int16_t)v22) + v22;
  *a9 = SinScale_138615(a1, v25 - (int16_t)v21) + v16;
  v26 = *a10;
  v17 = CosScale_138776(a1, *a10 - (int16_t)v21) + v21;
  *a10 = v17 - SinScale_138615(a1, *a11 - (int16_t)v22);
  v18 = CosScale_138776(a1, *a11 - (int16_t)v22) + v22;
  result = SinScale_138615(a1, v26 - (int16_t)v21);
  *a11 = result + v18;
  return result;
}


//----- (00130098) --------------------------------------------------------
int DrawBeamLine_130098(int a1, int a2, int a3, int a4, int a5)
{
  int result; // eax
  int16_t v6; // ax
  int v7; // [esp+0h] [ebp-88h]
  int v8; // [esp+4h] [ebp-84h]
  int v9; // [esp+8h] [ebp-80h]
  int v10; // [esp+Ch] [ebp-7Ch]
  int v11; // [esp+10h] [ebp-78h]
  int v12; // [esp+14h] [ebp-74h]
  int v13; // [esp+18h] [ebp-70h]
  int v14; // [esp+1Ch] [ebp-6Ch]
  int j; // [esp+20h] [ebp-68h] BYREF
  int i; // [esp+24h] [ebp-64h] BYREF
  int v17; // [esp+28h] [ebp-60h] BYREF
  int v18; // [esp+2Ch] [ebp-5Ch] BYREF
  int v19; // [esp+30h] [ebp-58h]
  int v20; // [esp+34h] [ebp-54h]
  int v21; // [esp+38h] [ebp-50h]
  int v22; // [esp+3Ch] [ebp-4Ch]
  int v23; // [esp+40h] [ebp-48h]
  int v24; // [esp+44h] [ebp-44h]
  int v25; // [esp+48h] [ebp-40h]
  int v26; // [esp+4Ch] [ebp-3Ch]
  int *v27; // [esp+50h] [ebp-38h]
  int v28; // [esp+54h] [ebp-34h]
  int v29; // [esp+58h] [ebp-30h]
  int v30; // [esp+5Ch] [ebp-2Ch]
  int v31; // [esp+60h] [ebp-28h]
  _BYTE *v32; // [esp+64h] [ebp-24h]
  int v33; // [esp+68h] [ebp-20h]
  int v34; // [esp+6Ch] [ebp-1Ch]
  int v35; // [esp+70h] [ebp-18h]
  int v36; // [esp+74h] [ebp-14h]
  int v37; // [esp+78h] [ebp-10h]
  int v38; // [esp+7Ch] [ebp-Ch]
  uint8_t v39; // [esp+80h] [ebp-8h]
  char v40; // [esp+84h] [ebp-4h]

  v38 = a1;
  v35 = a2;
  v36 = a3;
  v37 = a4;
  v11 = 639;
  v12 = 479;
  v13 = 0;
  v14 = 0;
  v33 = drawPage_1BB904;
  v25 = ISqrt_134C92(
          ((int16_t)a3 - (int16_t)a1) * ((int16_t)a3 - (int16_t)a1)
        + ((int16_t)v37 - (int16_t)a2) * ((int16_t)v37 - (int16_t)a2));
  v27 = (int *)a5;
  v28 = a5 + 12;
  v34 = *(uint8_t *)(a5 + 12 + (*(int *)(a5 + 2) >> 16)) + a5;
  v40 = *(_BYTE *)(a5 + 11) & 8;
  if ( (_WORD)v38 != (_WORD)a3 || (result = v35, (_WORD)v35 != (_WORD)v37) )
  {
    v19 = ((int16_t)v36 + (int16_t)v38) / 2;
    v20 = ((int16_t)v35 + (int16_t)v37) / 2;
    v21 = v19 - *(int16_t *)v27 / 2;
    v22 = v20 - (*v27 >> 16) / 2;
    v23 = *(int16_t *)v27 / 2 + v19;
    v24 = (*v27 >> 16) / 2 + v20;
    while ( v23 - v21 >= *(int16_t *)v27 )
      --v23;
    while ( v24 - v22 >= *v27 >> 16 )
      --v24;
    v6 = GetAngleDegrees_1384B9((int16_t)v36 - (int16_t)v38, (int16_t)v37 - (int16_t)v35);
    v31 = -v6;
    v29 = v21 - (v25 - *(int16_t *)v27) / 2;
    v30 = (v25 - *(int16_t *)v27) / 2 + v23;
    v26 = 100 * v25 / *(int16_t *)v27;
    j = v29 - v19;
    i = v22 - v20;
    sub_1387B2(-v6, &j, &i);
    j += v19;
    i += v20;
    if ( j < 639 )
      v11 = j;
    if ( i < 479 )
      v12 = i;
    if ( j > 0 )
      v13 = j;
    if ( i > 0 )
      v14 = i;
    j = v29 - v19;
    i = v24 - v20;
    sub_1387B2(v31, &j, &i);
    j += v19;
    i += v20;
    if ( j < v11 )
      v11 = j;
    if ( i < v12 )
      v12 = i;
    if ( j > v13 )
      v13 = j;
    if ( i > v14 )
      v14 = i;
    j = v30 - v19;
    i = v22 - v20;
    sub_1387B2(v31, &j, &i);
    j += v19;
    i += v20;
    if ( j < v11 )
      v11 = j;
    if ( i < v12 )
      v12 = i;
    if ( j > v13 )
      v13 = j;
    if ( i > v14 )
      v14 = i;
    j = v30 - v19;
    i = v24 - v20;
    sub_1387B2(v31, &j, &i);
    j += v19;
    i += v20;
    if ( j < v11 )
      v11 = j;
    if ( i < v12 )
      v12 = i;
    if ( j > v13 )
      v13 = j;
    if ( i > v14 )
      v14 = i;
    j = v29 - v19;
    i = v22 - v20;
    sub_1387B2(-(int16_t)v31, &j, &i);
    j += v19;
    i += v20;
    if ( j < v11 )
      v11 = j;
    if ( i < v12 )
      v12 = i;
    if ( j > v13 )
      v13 = j;
    if ( i > v14 )
      v14 = i;
    j = v29 - v19;
    i = v24 - v20;
    sub_1387B2(-(int16_t)v31, &j, &i);
    j += v19;
    i += v20;
    if ( j < v11 )
      v11 = j;
    if ( i < v12 )
      v12 = i;
    if ( j > v13 )
      v13 = j;
    if ( i > v14 )
      v14 = i;
    j = v30 - v19;
    i = v22 - v20;
    sub_1387B2(-(int16_t)v31, &j, &i);
    j += v19;
    i += v20;
    if ( j < v11 )
      v11 = j;
    if ( i < v12 )
      v12 = i;
    if ( j > v13 )
      v13 = j;
    if ( i > v14 )
      v14 = i;
    j = v30 - v19;
    i = v24 - v20;
    sub_1387B2(-(int16_t)v31, &j, &i);
    j += v19;
    i += v20;
    if ( j < v11 )
      v11 = j;
    if ( i < v12 )
      v12 = i;
    if ( j > v13 )
      v13 = j;
    if ( i > v14 )
      v14 = i;
    if ( dword_1BBA4A >> 16 >= v11 )
      v10 = dword_1BBA4A >> 16;
    else
      v10 = v11;
    if ( dword_1BBA4E >> 16 >= v12 )
      v9 = dword_1BBA4E >> 16;
    else
      v9 = v12;
    if ( (int16_t)dword_1BBA4E <= v13 )
      v8 = (int16_t)dword_1BBA4E;
    else
      v8 = v13;
    if ( (int16_t)dword_1BBA52 <= v14 )
      v7 = (int16_t)dword_1BBA52;
    else
      v7 = v14;
    sub_138CEE(v10, v9, v8, v7);
    if ( v40 )
    {
      for ( i = v9; ; ++i )
      {
        result = i;
        if ( i > v7 )
          break;
        for ( j = v10; j <= v8; ++j )
        {
          v17 = j - v19;
          v18 = i - v20;
          sub_1387B2(v31, &v17, &v18);
          v17 += v19;
          v18 += v20;
          if ( v17 >= v29 && v17 <= v30 && v18 >= v22 && v18 <= v24 )
          {
            v17 = 100 * (v17 - v19) / v26 + v19;
            v39 = *(_BYTE *)(v17 + v34 + *(int16_t *)v27 * (v18 - v22) - v21);
            if ( v39 )
            {
              if ( v39 >= 0xF0u )
              {
                v32 = (_BYTE *)(v33 + 640 * i + j);
                *v32 = byte_1AB358[256 * v39 + (uint8_t)*v32];
              }
              else
              {
                *(_BYTE *)(j + v33 + 640 * i) = v39;
              }
            }
          }
        }
      }
    }
    else
    {
      for ( i = v9; ; ++i )
      {
        result = i;
        if ( i > v7 )
          break;
        for ( j = v10; j <= v8; ++j )
        {
          v17 = j - v19;
          v18 = i - v20;
          sub_1387B2(v31, &v17, &v18);
          v17 += v19;
          v18 += v20;
          if ( v17 >= v29 && v17 <= v30 && v18 >= v22 && v18 <= v24 )
          {
            v17 = 100 * (v17 - v19) / v26 + v19;
            v39 = *(_BYTE *)(v17 + v34 + *(int16_t *)v27 * (v18 - v22) - v21);
            if ( v39 )
              *(_BYTE *)(j + v33 + 640 * i) = v39;
          }
        }
      }
    }
  }
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;


//----- (001308A1) --------------------------------------------------------
int sub_1308A1(
        int a1,
        int a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9, int a10, int a11)
{
  int v11 = 0; // eax
  int v12 = 0; // eax
  int v13 = 0; // eax
  int v14 = 0; // eax
  int16_t v16; // [esp+0h] [ebp-4Ch] BYREF
  _WORD v17[3]; // [esp+2h] [ebp-4Ah]
  int64_t v18; // [esp+8h] [ebp-44h] BYREF
  _WORD v19[4]; // [esp+10h] [ebp-3Ch] BYREF
  _WORD v20[4]; // [esp+18h] [ebp-34h] BYREF
  int v21; // [esp+20h] [ebp-2Ch]
  int v22; // [esp+24h] [ebp-28h]
  int v23; // [esp+28h] [ebp-24h]
  int v24; // [esp+2Ch] [ebp-20h]
  int i; // [esp+30h] [ebp-1Ch]
  int j; // [esp+34h] [ebp-18h]
  int v27; // [esp+38h] [ebp-14h]
  int v28; // [esp+3Ch] [ebp-10h]
  int v29; // [esp+40h] [ebp-Ch]
  int v30; // [esp+44h] [ebp-8h]
  int v31; // [esp+48h] [ebp-4h]

  v22 = a1;
  v23 = a2;
  v21 = a3;
  v24 = a4;
  v28 = a1;
  v30 = a1;
  if ( (int16_t)a3 < (int16_t)a1 )
    v28 = v21;
  if ( (int16_t)v21 > (int16_t)v30 )
    v30 = v21;
  if ( (int16_t)a5 < (int16_t)v28 )
    v28 = a5;
  if ( (int16_t)a5 > (int16_t)v30 )
    v30 = a5;
  if ( (int16_t)a7 < (int16_t)v28 )
    v28 = a7;
  if ( (int16_t)a7 > (int16_t)v30 )
    v30 = a7;
  v29 = v23;
  v31 = v23;
  if ( (int16_t)v24 < (int16_t)v23 )
    v29 = v24;
  if ( (int16_t)v24 > (int16_t)v31 )
    v31 = v24;
  if ( (int16_t)a6 < (int16_t)v29 )
    v29 = a6;
  if ( (int16_t)a6 > (int16_t)v31 )
    v31 = a6;
  if ( (int16_t)a8 < (int16_t)v29 )
    v29 = a8;
  if ( (int16_t)a8 > (int16_t)v31 )
    v31 = a8;
  HIWORD(v11) = HIWORD(v28);
  if ( (int16_t)v28 < SHIWORD(dword_1BBA4A) )
  {
    LOWORD(v11) = HIWORD(dword_1BBA4A);
    v28 = v11;
  }
  HIWORD(v12) = HIWORD(v30);
  if ( (int16_t)v30 > (int16_t)dword_1BBA4E )
  {
    LOWORD(v12) = dword_1BBA4E;
    v30 = v12;
  }
  HIWORD(v13) = HIWORD(v29);
  if ( (int16_t)v29 < SHIWORD(dword_1BBA4E) )
  {
    LOWORD(v13) = HIWORD(dword_1BBA4E);
    v29 = v13;
  }
  HIWORD(v14) = HIWORD(v31);
  if ( (int16_t)v31 > (int16_t)dword_1BBA52 )
  {
    LOWORD(v14) = dword_1BBA52;
    v31 = v14;
  }
  if ( dword_1BBA28 >= 2 )
    sub_138CEE((int16_t)v28, (int16_t)v29, (int16_t)v30, (int16_t)v31);
  v16 = v22;
  LOWORD(v18) = v23;
  v19[0] = 0;
  v20[0] = 0;
  v17[0] = v21;
  WORD1(v18) = v24;
  v19[1] = a11 - 1;
  v20[1] = 0;
  v17[1] = a5;
  WORD2(v18) = a6;
  v19[2] = a11 - 1;
  v20[2] = a10 - 1;
  v17[2] = a7;
  HIWORD64(v18) = a8;
  v19[3] = 0;
  v20[3] = a10 - 1;
  for ( i = 0; (int16_t)i < 3; ++i )
  {
    for ( j = 0; (int16_t)j < 3; ++j )
    {
      if ( v19[(int16_t)j - 3] >= v19[(int16_t)j - 4] )
      {
        if ( v19[(int16_t)j - 3] == v19[(int16_t)j - 4] && (int16_t)v17[(int16_t)j] < v17[(int16_t)j - 1] )
        {
          SwapWord_133111(&v19[(int16_t)j - 3], &v19[(int16_t)j - 4]);
          SwapWord_133111(&v17[(int16_t)j], &v17[(int16_t)j - 1]);
          SwapWord_133111(&v19[(int16_t)j + 1], &v19[(int16_t)j]);
          SwapWord_133111(&v20[(int16_t)j + 1], &v20[(int16_t)j]);
        }
      }
      else
      {
        SwapWord_133111(&v19[(int16_t)j - 3], &v19[(int16_t)j - 4]);
        SwapWord_133111(&v17[(int16_t)j], &v17[(int16_t)j - 1]);
        SwapWord_133111(&v19[(int16_t)j + 1], &v19[(int16_t)j]);
        SwapWord_133111(&v20[(int16_t)j + 1], &v20[(int16_t)j]);
      }
    }
  }
  if ( (_WORD)v18 == WORD1(v18) )
  {
    sub_130E33(0, 2, 1, 3, v18, (int)&v16, (int)&v18, (int)v19, (int)v20);
    return sub_1311D5(SWORD2(qword_184530), drawPage_1BB904, HIWORD64(v18) - WORD1(v18) + 1, v18, a9, a11);
  }
  else if ( WORD1(v18) == WORD2(v18) )
  {
    sub_130E33(0, 1, 0, 2, v18, (int)&v16, (int)&v18, (int)v19, (int)v20);
    v27 = *(_DWORD *)((char *)&v18 + 2) - v18 + 1;
    sub_1311D5(SWORD2(qword_184530), drawPage_1BB904, v27, v18, a9, a11);
    sub_130E33(1, 3, 2, 3, SWORD1(v18), (int)&v16, (int)&v18, (int)v19, (int)v20);
    return sub_1311D5(SWORD2(qword_184530), drawPage_1BB904, HIWORD64(v18) - WORD1(v18) + 1, SWORD1(v18), a9, a11);
  }
  else
  {
    sub_130E33(0, 1, 0, 2, v18, (int)&v16, (int)&v18, (int)v19, (int)v20);
    v27 = *(_DWORD *)((char *)&v18 + 2) - v18 + 1;
    sub_1311D5(SWORD2(qword_184530), drawPage_1BB904, v27, v18, a9, a11);
    sub_130E33(1, 3, 0, 2, SWORD1(v18), (int)&v16, (int)&v18, (int)v19, (int)v20);
    v27 = HIDWORD(v18) - *(_DWORD *)((char *)&v18 + 2) + 1;
    sub_1311D5(SWORD2(qword_184530), drawPage_1BB904, v27, SWORD1(v18), a9, a11);
    sub_130E33(1, 3, 2, 3, SWORD2(v18), (int)&v16, (int)&v18, (int)v19, (int)v20);
    return sub_1311D5(SWORD2(qword_184530), drawPage_1BB904, HIWORD64(v18) - WORD2(v18) + 1, SWORD2(v18), a9, a11);
  }
}
// 184530: using guessed type int64_t qword_184530;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00130E33) --------------------------------------------------------
int sub_130E33(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
{
  int v9; // eax
  int result; // eax
  int v11; // [esp+4h] [ebp-18h]
  int v12; // [esp+8h] [ebp-14h]
  int v13; // [esp+Ch] [ebp-10h] BYREF
  int v14; // [esp+10h] [ebp-Ch] BYREF
  int v15; // [esp+14h] [ebp-8h] BYREF
  int v16; // [esp+18h] [ebp-4h] BYREF

  v16 = a1;
  v14 = a2;
  v15 = a3;
  v13 = a4;
  if ( (_WORD)a1 == (_WORD)a3 )
  {
    if ( *(_WORD *)(a6 + 2 * (int16_t)v13) < *(_WORD *)(a6 + 2 * (int16_t)v14) )
    {
      SwapWord_133111((int16_t *)&v16, (int16_t *)&v15);
      SwapWord_133111((int16_t *)&v14, (int16_t *)&v13);
    }
  }
  else if ( *(_WORD *)(a6 + 2 * (int16_t)v15) < *(_WORD *)(a6 + 2 * (int16_t)v16) )
  {
    SwapWord_133111((int16_t *)&v16, (int16_t *)&v15);
    SwapWord_133111((int16_t *)&v14, (int16_t *)&v13);
  }
  v11 = *(int16_t *)(a7 + 2 * (int16_t)v14) - *(int16_t *)(a7 + 2 * (int16_t)v16);
  dword_1BC374 = ((*(int16_t *)(a8 + 2 * (int16_t)v14) - *(int16_t *)(a8 + 2 * (int16_t)v16)) << 16) / v11;
  dword_1BC380 = ((*(int16_t *)(2 * (int16_t)v14 + a9) - *(int16_t *)(a9 + 2 * (int16_t)v16)) << 16) / v11;
  dword_1BC378 = ((*(int16_t *)(2 * (int16_t)v14 + a6) - *(int16_t *)(a6 + 2 * (int16_t)v16)) << 16) / v11;
  if ( *(_WORD *)(a7 + 2 * (int16_t)v16) == a5 )
  {
    dword_1BC364 = *(int16_t *)(a8 + 2 * (int16_t)v16);
    dword_1BC368 = *(int16_t *)(a9 + 2 * (int16_t)v16);
    v9 = *(int16_t *)(a6 + 2 * (int16_t)v16);
  }
  else
  {
    dword_1BC364 = (dword_1BC374 * (a5 - *(int16_t *)(a7 + 2 * (int16_t)v16))
                  + (*(int16_t *)(a8 + 2 * (int16_t)v16) << 16)) >> 16;
    dword_1BC368 = (dword_1BC380 * (a5 - *(int16_t *)(a7 + 2 * (int16_t)v16))
                  + (*(int16_t *)(a9 + 2 * (int16_t)v16) << 16)) >> 16;
    v9 = ((a5 - *(int16_t *)(a7 + 2 * (int16_t)v16)) * dword_1BC378 + (*(int16_t *)(a6 + 2 * (int16_t)v16) << 16)) >> 16;
  }
  dword_1BC370 = v9;
  v12 = *(int16_t *)(a7 + 2 * (int16_t)v13) - *(int16_t *)(a7 + 2 * (int16_t)v15);
  dword_1BC360 = ((*(int16_t *)(a8 + 2 * (int16_t)v13) - *(int16_t *)(a8 + 2 * (int16_t)v15)) << 16) / v12;
  dword_1BC388 = ((*(int16_t *)(2 * (int16_t)v13 + a9) - *(int16_t *)(a9 + 2 * (int16_t)v15)) << 16) / v12;
  dword_1BC36C = ((*(int16_t *)(2 * (int16_t)v13 + a6) - *(int16_t *)(a6 + 2 * (int16_t)v15)) << 16) / v12;
  if ( *(_WORD *)(a7 + 2 * (int16_t)v15) == a5 )
  {
    dword_1BC37C = *(int16_t *)(a8 + 2 * (int16_t)v15);
    dword_1BC35C = *(int16_t *)(a9 + 2 * (int16_t)v15);
    result = *(int16_t *)(a6 + 2 * (int16_t)v15);
  }
  else
  {
    dword_1BC37C = (dword_1BC360 * (a5 - *(int16_t *)(a7 + 2 * (int16_t)v15))
                  + (*(int16_t *)(a8 + 2 * (int16_t)v15) << 16)) >> 16;
    dword_1BC35C = (dword_1BC388 * (a5 - *(int16_t *)(a7 + 2 * (int16_t)v15))
                  + (*(int16_t *)(a9 + 2 * (int16_t)v15) << 16)) >> 16;
    result = ((a5 - *(int16_t *)(a7 + 2 * (int16_t)v15)) * dword_1BC36C + (*(int16_t *)(a6 + 2 * (int16_t)v15) << 16)) >> 16;
  }
  dword_1BC384 = result;
  return result;
}
// 1BC35C: using guessed type int dword_1BC35C;
// 1BC360: using guessed type int dword_1BC360;
// 1BC364: using guessed type int dword_1BC364;
// 1BC368: using guessed type int dword_1BC368;
// 1BC36C: using guessed type int dword_1BC36C;
// 1BC370: using guessed type int dword_1BC370;
// 1BC374: using guessed type int dword_1BC374;
// 1BC378: using guessed type int dword_1BC378;
// 1BC37C: using guessed type int dword_1BC37C;
// 1BC380: using guessed type int dword_1BC380;
// 1BC384: using guessed type int dword_1BC384;
// 1BC388: using guessed type int dword_1BC388;


//----- (001311D5) --------------------------------------------------------
int sub_1311D5( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  int v7; // [esp+0h] [ebp-5Ch]
  int v8; // [esp+0h] [ebp-5Ch]
  int v9; // [esp+8h] [ebp-54h]
  int v10; // [esp+8h] [ebp-54h]
  int v11; // [esp+8h] [ebp-54h]
  int v12; // [esp+Ch] [ebp-50h]
  int v13; // [esp+Ch] [ebp-50h]
  int v14; // [esp+10h] [ebp-4Ch]
  int v15; // [esp+14h] [ebp-48h]
  int v16; // [esp+18h] [ebp-44h]
  int v17; // [esp+24h] [ebp-38h]
  int v18; // [esp+24h] [ebp-38h]
  int v19; // [esp+28h] [ebp-34h]
  int v20; // [esp+2Ch] [ebp-30h]
  int v21; // [esp+30h] [ebp-2Ch]
  int v22; // [esp+38h] [ebp-24h]
  int16_t v23; // [esp+3Ch] [ebp-20h]
  int j; // [esp+44h] [ebp-18h]
  int i; // [esp+44h] [ebp-18h]
  int16_t v27; // [esp+4Ch] [ebp-10h]
  int16_t v28; // [esp+4Ch] [ebp-10h]
  int16_t v29; // [esp+4Ch] [ebp-10h]
  int16_t v30; // [esp+54h] [ebp-8h]
  int16_t v31; // [esp+58h] [ebp-4h]

  v23 = a3;
  v9 = a4 * a1 + dword_1BC370;
  v20 = 0;
  v21 = (dword_1BC384 - dword_1BC370) << 16;
  v14 = dword_1BC364 << 16;
  v19 = dword_1BC368 << 16;
  v15 = (dword_1BC37C << 16) + 32000;
  v16 = (dword_1BC35C << 16) + 32000;
  if ( clippingEnabled_1845D8 )
  {
    if ( a4 >= SHIWORD(dword_1BBA4E) )
      v31 = 0;
    else
      v31 = HIWORD(dword_1BBA4E) - a4;
    if ( a3 + a4 > (int16_t)dword_1BBA52 )
      v23 = dword_1BBA52 - a4;
    for ( i = 0; ; ++i )
    {
      result = i;
      if ( (int16_t)i >= v23 )
        break;
      v13 = v9;
      v11 = (v20 >> 16) + v9;
      v28 = ((unsigned int)(v21 - v20) >> 16) + 1;
      if ( (int16_t)i >= v31 )
      {
        v22 = (v20 + (dword_1BC370 << 16)) >> 16;
        if ( (int16_t)((unsigned int)(v20 + (dword_1BC370 << 16)) >> 16) >= SHIWORD(dword_1BBA4A) )
          v30 = 0;
        else
          v30 = HIWORD(dword_1BBA4A) - v22;
        if ( v28 == 1 )
        {
          v18 = 0;
          v8 = 0;
        }
        else
        {
          v18 = (v15 - v14) / (v28 - 1);
          v8 = (v16 - v19) / (v28 - 1);
        }
        if ( v28 + (int16_t)v22 > (int16_t)dword_1BBA4E )
          v28 = dword_1BBA4E - v22;
        v29 = v28 - v30;
        if ( v29 > 0 )
          sub_13165C(v29, a6, v30 * v18 + v14, v30 * v8 + v19, v15, v16, v11 + v30, a2, a5, v18, v8);
      }
      v20 += dword_1BC378;
      v21 += dword_1BC36C;
      v14 += dword_1BC374;
      v15 += dword_1BC360;
      v19 += dword_1BC380;
      v16 += dword_1BC388;
      v9 = a1 + v13;
    }
  }
  else
  {
    for ( j = 0; ; ++j )
    {
      result = j;
      if ( (int16_t)j >= a3 )
        break;
      v12 = v9;
      v10 = (v20 >> 16) + v9;
      v27 = ((unsigned int)(v21 - v20) >> 16) + 1;
      if ( v27 == 1 )
      {
        v17 = 0;
        v7 = 0;
      }
      else
      {
        v17 = (v15 - v14) / (v27 - 1);
        v7 = (v16 - v19) / (v27 - 1);
      }
      sub_13165C(v27, a6, v14, v19, v15, v16, v10, a2, a5, v17, v7);
      v20 += dword_1BC378;
      v21 += dword_1BC36C;
      v14 += dword_1BC374;
      v15 += dword_1BC360;
      v19 += dword_1BC380;
      v16 += dword_1BC388;
      v9 = a1 + v12;
    }
  }
  return result;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC35C: using guessed type int dword_1BC35C;
// 1BC360: using guessed type int dword_1BC360;
// 1BC364: using guessed type int dword_1BC364;
// 1BC368: using guessed type int dword_1BC368;
// 1BC36C: using guessed type int dword_1BC36C;
// 1BC370: using guessed type int dword_1BC370;
// 1BC374: using guessed type int dword_1BC374;
// 1BC378: using guessed type int dword_1BC378;
// 1BC37C: using guessed type int dword_1BC37C;
// 1BC380: using guessed type int dword_1BC380;
// 1BC384: using guessed type int dword_1BC384;
// 1BC388: using guessed type int dword_1BC388;


//----- (00131528) --------------------------------------------------------
_WORD *sub_131528(_WORD *a1, int16_t *a2, int16_t *a3, _WORD *a4, _WORD *a5)
{
  _WORD *result; // eax
  int16_t v6; // [esp+18h] [ebp-1Ch]
  int16_t v7; // [esp+1Ch] [ebp-18h]
  int16_t v8; // [esp+20h] [ebp-14h]
  int16_t j; // [esp+24h] [ebp-10h]
  int16_t i; // [esp+28h] [ebp-Ch]
  int16_t v11; // [esp+2Ch] [ebp-8h]
  int16_t v12; // [esp+30h] [ebp-4h]

  curFlic_1BC2A8 = (int)a1;
  v6 = *a1;
  v12 = a1[1];
  *a2 = 1000;
  *a3 = 1000;
  v8 = 0;
  v7 = 0;
  v11 = 0;
  for ( i = 0; i < v12; ++i )
  {
    for ( j = 0; j < v6; ++j )
    {
      if ( *((_BYTE *)a1 + v11 + 16) )
      {
        if ( j < *a2 )
          *a2 = j;
        if ( i < *a3 )
          *a3 = i;
        if ( v8 < j )
          v8 = j;
        if ( v7 < i )
          v7 = i;
      }
      ++v11;
    }
  }
  *a5 = v7 - *a3 + 1;
  result = a4;
  *a4 = v8 - *a2 + 1;
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0013165C) --------------------------------------------------------
void sub_13165C( int a1, int a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11)
{
  unsigned int v11; // [esp+8h] [ebp-18h]
  int v12; // [esp+Ch] [ebp-14h]
  unsigned int v13; // [esp+10h] [ebp-10h]
  int v14; // [esp+44h] [ebp+24h]

  if ( a10 < 0 )
    v11 = (unsigned int)sub_10000 - (uint16_t)a3;
  else
    v11 = (uint16_t)a3;
  if ( a11 < 0 )
    v13 = (unsigned int)sub_10000 - (uint16_t)a4;
  else
    v13 = (uint16_t)a4;
  v12 = (a4 >> 16) * a2 + (a3 >> 16);
  if ( a10 >= 0 )
  {
    if ( a11 >= 0 )
      sub_148086(v13, v11, (_BYTE *)(v12 + a9), a1, a10, a11, (_BYTE *)(a7 + a8), a2);
    else
      sub_14810A(v13, v11, (_BYTE *)(v12 + a9), a1, a10, -a11, (_BYTE *)(a7 + a8), a2);
  }
  else
  {
    v14 = -a10;
    if ( a11 >= 0 )
      sub_1480C8(v13, v11, (_BYTE *)(v12 + a9), a1, v14, a11, (_BYTE *)(a7 + a8), a2);
    else
      sub_14814C(v13, v11, (_BYTE *)(v12 + a9), a1, v14, -a11, (_BYTE *)(a7 + a8), a2);
  }
}
// 10000: using guessed type void sub_10000();


