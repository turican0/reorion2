#include <stdarg.h>
#include "orion_common.h"

/* picture colors and remapping (0x133BAE - 0x1344B0) */

//----- (00133BAE) --------------------------------------------------------
_BYTE *GetPictureColor_133BAE(int a1, int a2, _BYTE *a3, _BYTE *a4, _BYTE *a5)
{
  int v5; // edx
  _BYTE *result; // eax
  int v8; // [esp+10h] [ebp-Ch]
  int v9; // [esp+14h] [ebp-8h]
  int v10; // [esp+18h] [ebp-4h]

  curFlic_1BC2A8 = a1;
  if ( (*(_BYTE *)(a1 + 11) & 0x10) == 0 )
    ExitWithMessage_126487(aGetPictureColo, a2);
  v5 = 4 * (*(int *)(curFlic_1BC2A8 + 4) >> 16);
  dword_1BC2A4 = v5 + curFlic_1BC2A8 + 16;
  v8 = *(int16_t *)(v5 + curFlic_1BC2A8 + 16);
  v10 = v5 + curFlic_1BC2A8 + 16 + 4;
  if ( v8 > a2 || (v5 = *(int *)dword_1BC2A4 >> 16, v5 + *(int16_t *)dword_1BC2A4 <= a2) )
    ExitWithMessage_126487(aErrorGetcolorC, v5);
  v9 = 4 * (a2 - v8);
  *a3 = *(_BYTE *)(v9 + v10 + 1);
  *a4 = *(_BYTE *)(v9 + v10 + 2);
  result = a5;
  *a5 = *(_BYTE *)(v9 + v10 + 3);
  return result;
}
// 1BC2A4: using guessed type int dword_1BC2A4;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (00133C9C) --------------------------------------------------------
int RemapPicture_133C9C(int a1, int a2)
{
  curFlic_1BC2A8 = a1;
  if ( (*(_BYTE *)(a1 + 11) & 0x10) == 0 )
    ExitWithMessage_126487(aRemappedPictur, a2);
  dword_1BC2A4 = 4 * (*(int *)(curFlic_1BC2A8 + 4) >> 16) + curFlic_1BC2A8 + 16;
  return sub_133D16(dword_1BC2A4 + 4, (int)byte_1BC79C);
}
// 1BC2A4: using guessed type int dword_1BC2A4;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (00133D16) --------------------------------------------------------
int sub_133D16(int a1, int a2)
{
  int result; // eax
  int i; // [esp+10h] [ebp-10h]
  int j; // [esp+10h] [ebp-10h]

  sub_13372A();
  for ( i = 0; i < 256; ++i )
    *(_BYTE *)(i + a2) = i;
  for ( j = 0; ; ++j )
  {
    result = *(int *)dword_1BC2A4 >> 16;
    if ( result <= j )
      break;
    *(_BYTE *)(a2 + j + *(int16_t *)dword_1BC2A4) = sub_1338C9(
                                                      *(_BYTE *)(4 * j + a1 + 1),
                                                      *(_BYTE *)(4 * j + a1 + 2),
                                                      *(_BYTE *)(4 * j + a1 + 3));
  }
  return result;
}
// 1BC2A4: using guessed type int dword_1BC2A4;


//----- (00133DE1) --------------------------------------------------------
char GetRemapColor_133DE1( unsigned int a1)
{
  return byte_1BC79C[a1];
}


//----- (0013432D) --------------------------------------------------------
int16_t sub_13432D(int16_t *a1, int16_t *a2, int a3, int a4, int a5)
{
  int v5; // eax
  int16_t *v7; // [esp+0h] [ebp-1Ch]
  int16_t v9; // [esp+10h] [ebp-Ch]
  int16_t v10; // [esp+14h] [ebp-8h]
  int16_t v11; // [esp+18h] [ebp-4h]

  v7 = a1;
  if ( a5 > 0 )
  {
    if ( *a1 != a3 || (LOWORD(a1) = *a2, *a2 != a4) )
    {
      v9 = a3 - *v7;
      v10 = a4 - *a2;
      v5 = abs(v9);
      if ( v5 <= 255 && (int)abs(v10) <= 255 )
        v11 = GetAngleDegrees_1384B9(v9, v10);
      else
        v11 = GetAngleDegrees_1384B9(v9 / 2, v10 / 2);
      if ( *v7 >= a3 )
      {
        *v7 += CosScale_138776(v11, a5);
        if ( *v7 < a3 )
          *v7 = a3;
      }
      else
      {
        *v7 += CosScale_138776(v11, a5);
        if ( *v7 > a3 )
          *v7 = a3;
      }
      if ( *a2 >= a4 )
      {
        *a2 += SinScale_138615(v11, a5);
        LOWORD(a1) = *a2;
        if ( *a2 < a4 )
        {
          LOWORD(a1) = a4;
          *a2 = a4;
        }
      }
      else
      {
        *a2 += SinScale_138615(v11, a5);
        LOWORD(a1) = *a2;
        if ( *a2 > a4 )
        {
          LOWORD(a1) = a4;
          *a2 = a4;
        }
      }
    }
  }
  return (int16_t)a1;
}
// 14D139: using guessed type int64_t abs(_DWORD);


//----- (001344B0) --------------------------------------------------------
int16_t sub_1344B0(int16_t *a1, int16_t *a2, int a3, int a4, int a5, int a6, int a7)
{
  int16_t *v8; // [esp+0h] [ebp-1Ch]
  int16_t v9; // [esp+10h] [ebp-Ch]
  int16_t v10; // [esp+14h] [ebp-8h]

  a3 = (int16_t)a3;   /* the original reads words only */
  a4 = (int16_t)a4;
  a5 = (int16_t)a5;
  a6 = (int16_t)a6;
  a7 = (int16_t)a7;
  v8 = a1;
  if ( a7 > 0 )
  {
    if ( *a1 != a5 || (LOWORD(a1) = *a2, *a2 != a6) )
    {
      v9 = a5 - a3;
      if ( (int16_t)(a5 - a3) < 0 )
        v9 = a3 - a5;
      v10 = a6 - a4;
      if ( (int16_t)(a6 - a4) < 0 )
        v10 = a4 - a6;
      if ( v9 <= v10 )
      {
        if ( a6 <= a4 )
        {
          *a2 -= a7;
          if ( *a2 < a6 )
            *a2 = a6;
        }
        else
        {
          *a2 += a7;
          if ( *a2 > a6 )
            *a2 = a6;
        }
        LOWORD(a1) = (a5 - a3) * (*a2 - a4) / (a6 - a4) + a3;
        *v8 = (int16_t)a1;
      }
      else
      {
        if ( a5 <= a3 )
        {
          *v8 -= a7;
          if ( *v8 < a5 )
            *v8 = a5;
        }
        else
        {
          *v8 += a7;
          if ( *v8 > a5 )
            *v8 = a5;
        }
        LOWORD(a1) = (a6 - a4) * (*v8 - a3) / (a5 - a3) + a4;
        *a2 = (int16_t)a1;
      }
    }
  }
  return (int16_t)a1;
}


