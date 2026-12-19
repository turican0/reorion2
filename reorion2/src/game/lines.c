#include <stdarg.h>
#include "orion_common.h"

/* lines (0x134D2D - 0x1380E0) */

//----- (00134D2D) --------------------------------------------------------
int DrawLine_134D2D(int a1, int a2, int a3, int a4, int a5)
{
  int result; // eax
  _BYTE *v6; // [esp+0h] [ebp-48h] BYREF
  int v7; // [esp+4h] [ebp-44h] BYREF
  int v8; // [esp+8h] [ebp-40h] BYREF
  int16_t v9[4]; // [esp+Ch] [ebp-3Ch] BYREF
  int v10; // [esp+14h] [ebp-34h]
  int v11; // [esp+18h] [ebp-30h]
  int v12; // [esp+1Ch] [ebp-2Ch] BYREF
  int v13; // [esp+20h] [ebp-28h]
  int v14; // [esp+24h] [ebp-24h]
  int v15; // [esp+28h] [ebp-20h]
  int v16; // [esp+2Ch] [ebp-1Ch]
  int v17; // [esp+30h] [ebp-18h]
  int v18; // [esp+34h] [ebp-14h]
  int i; // [esp+38h] [ebp-10h]
  int j; // [esp+3Ch] [ebp-Ch]
  int v21; // [esp+40h] [ebp-8h]
  int v22; // [esp+44h] [ebp-4h]

  v8 = a1;
  v7 = a2;
  *(_DWORD *)v9 = a3;
  v12 = a4;
  if ( clippingEnabled_1845D8 != 1
    || (result = (int16_t)sub_135357((int16_t *)&v8, (int16_t *)&v7, v9, (int16_t *)&v12), (int16_t)result != 1) )
  {
    if ( (int16_t)v7 > (int16_t)v12 )
    {
      SwapWord_133111((int16_t *)&v7, (int16_t *)&v12);
      SwapWord_133111((int16_t *)&v8, v9);
    }
    v6 = (_BYTE *)((int16_t)v7 * HIDWORD(qword_184530) + (int16_t)v8 + drawPage_1BB904);
    v14 = *(_DWORD *)v9 - v8;
    if ( (int16_t)(v9[0] - v8) >= 0 )
    {
      v13 = 1;
    }
    else
    {
      v13 = -1;
      v14 = -v14;
    }
    v15 = v12 - v7;
    if ( (_WORD)v14 )
    {
      if ( (_WORD)v15 )
      {
        if ( (_WORD)v14 == (_WORD)v15 )
        {
          for ( i = 0; ; ++i )
          {
            result = i;
            if ( (int16_t)i > (int16_t)v14 )
              break;
            *v6 = a5;
            v6 += HIDWORD(qword_184530) + (int16_t)v13;
          }
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v8 >= v9[0] )
            {
              for ( i = v7; ; ++i )
              {
                result = i;
                if ( (int16_t)i > (int16_t)v12 )
                  break;
                sub_125E13((int16_t)v8 - ((int16_t)i - (int16_t)v7), (int16_t)i);
              }
            }
            else
            {
              for ( i = v7; ; ++i )
              {
                result = i;
                if ( (int16_t)i > (int16_t)v12 )
                  break;
                sub_125E13((int16_t)i - (int16_t)v7 + (int16_t)v8, (int16_t)i);
              }
            }
          }
        }
        else if ( (int16_t)v14 < (int16_t)v15 )
        {
          v16 = (int16_t)v15 / (int16_t)v14;
          v10 = 2 * ((int16_t)v15 % (int16_t)v14);
          v11 = 2 * v14;
          v22 = (int16_t)v15 % (int16_t)v14 - 2 * (int16_t)v14;
          v17 = ((int16_t)v16 >> 1) + 1;
          v18 = v17;
          if ( !(_WORD)v10 && (v16 & 1) == 0 )
            --v17;
          if ( (v16 & 1) != 0 )
            v22 += v14;
          sub_135806(&v6, v13, v17, a5);
          if ( dword_1BBA28 >= 2 )
          {
            for ( i = 0; (int16_t)i < (int16_t)v17; ++i )
              sub_125E13((int16_t)v8, (int16_t)v7 + (int16_t)i);
            v7 += v17;
            v8 += v13;
          }
          for ( i = 0; (int16_t)i < (int16_t)v14 - 1; ++i )
          {
            v21 = v16;
            v22 += v10;
            if ( (int16_t)v22 > 0 )
            {
              ++v21;
              v22 -= v11;
            }
            sub_135806(&v6, v13, v21, a5);
            if ( dword_1BBA28 >= 2 )
            {
              for ( j = 0; (int16_t)j < (int16_t)v21; ++j )
                sub_125E13((int16_t)v8, (int16_t)v7 + (int16_t)j);
              v7 += v21;
              v8 += v13;
            }
          }
          result = (int)sub_135806(&v6, v13, v18, a5);
          if ( dword_1BBA28 >= 2 )
          {
            for ( i = 0; (int16_t)i < (int16_t)v18; ++i )
              sub_125E13((int16_t)v8, (int16_t)v7 + (int16_t)i);
            v7 += v18;
            result = v13;
            v8 += v13;
          }
        }
        else
        {
          v16 = (int16_t)v14 / (int16_t)v15;
          v10 = 2 * ((int16_t)v14 % (int16_t)v15);
          v11 = 2 * v15;
          v22 = (int16_t)v14 % (int16_t)v15 - 2 * (int16_t)v15;
          v17 = ((int16_t)v16 >> 1) + 1;
          v18 = v17;
          if ( !(_WORD)v10 && (v16 & 1) == 0 )
            --v17;
          if ( (v16 & 1) != 0 )
            v22 += v15;
          sub_13579C(&v6, v13, v17, a5);
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v13 <= 0 )
            {
              sub_138CEE((int16_t)v8 - (int16_t)v17, (int16_t)v7, (int16_t)v8, (int16_t)v7);
              v8 -= v17;
            }
            else
            {
              sub_138CEE((int16_t)v8, (int16_t)v7, (int16_t)v17 + (int16_t)v8, (int16_t)v7);
              v8 += v17;
            }
            ++v7;
          }
          for ( i = 0; (int16_t)i < (int16_t)v15 - 1; ++i )
          {
            v21 = v16;
            v22 += v10;
            if ( (int16_t)v22 > 0 )
            {
              ++v21;
              v22 -= v11;
            }
            sub_13579C(&v6, v13, v21, a5);
            if ( dword_1BBA28 >= 2 )
            {
              if ( (int16_t)v13 <= 0 )
              {
                sub_138CEE((int16_t)v8 - (int16_t)v21, (int16_t)v7, (int16_t)v8, (int16_t)v7);
                v8 -= v21;
              }
              else
              {
                sub_138CEE((int16_t)v8, (int16_t)v7, (int16_t)v21 + (int16_t)v8, (int16_t)v7);
                v8 += v21;
              }
              ++v7;
            }
          }
          result = (int)sub_13579C(&v6, v13, v18, a5);
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v13 <= 0 )
              return sub_138CEE((int16_t)v8 - (int16_t)v18, (int16_t)v7, (int16_t)v8, (int16_t)v7);
            else
              return sub_138CEE((int16_t)v8, (int16_t)v7, (int16_t)v18 + (int16_t)v8, (int16_t)v7);
          }
        }
      }
      else
      {
        for ( i = 0; ; ++i )
        {
          result = i;
          if ( (int16_t)i > (int16_t)v14 )
            break;
          *v6 = a5;
          v6 += (int16_t)v13;
        }
        if ( dword_1BBA28 >= 2 )
        {
          if ( v9[0] < (int16_t)v8 )
            SwapWord_133111((int16_t *)&v8, v9);
          return sub_138CEE((int16_t)v8, (int16_t)v7, v9[0], (int16_t)v7);
        }
      }
    }
    else
    {
      for ( i = 0; ; ++i )
      {
        result = i;
        if ( (int16_t)i > (int16_t)v15 )
          break;
        *v6 = a5;
        v6 += HIDWORD(qword_184530);
      }
      if ( dword_1BBA28 >= 2 )
      {
        for ( i = v7; ; ++i )
        {
          result = i;
          if ( (int16_t)i > (int16_t)v12 )
            break;
          sub_125E13((int16_t)v8, (int16_t)i);
        }
      }
    }
  }
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00135357) --------------------------------------------------------
int sub_135357(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4)
{
  int v5; // [esp+10h] [ebp-24h]
  int16_t v6; // [esp+14h] [ebp-20h]
  int16_t v7; // [esp+14h] [ebp-20h]
  int16_t v8; // [esp+14h] [ebp-20h]
  int16_t v9; // [esp+18h] [ebp-1Ch]
  int16_t v10; // [esp+18h] [ebp-1Ch]
  int16_t v11; // [esp+18h] [ebp-1Ch]
  int v12; // [esp+28h] [ebp-Ch]
  int v13; // [esp+28h] [ebp-Ch]
  int v14; // [esp+2Ch] [ebp-8h]
  int v15; // [esp+2Ch] [ebp-8h]

  v5 = 0;
  if ( *a1 == *a3 )
  {
    if ( *a1 >= SHIWORD(dword_1BBA4A) && *a3 <= (int16_t)dword_1BBA4E )
    {
      if ( *a4 < *a2 )
      {
        v9 = *a4;
        *a4 = *a2;
        *a2 = v9;
      }
      if ( *a4 >= SHIWORD(dword_1BBA4E) && *a2 <= (int16_t)dword_1BBA52 )
      {
        if ( *a2 < SHIWORD(dword_1BBA4E) )
          *a2 = HIWORD(dword_1BBA4E);
        if ( *a4 > (int16_t)dword_1BBA52 )
          *a4 = dword_1BBA52;
      }
      else
      {
        v5 = 1;
      }
    }
    else
    {
      v5 = 1;
    }
  }
  else
  {
    if ( *a3 < *a1 )
    {
      v6 = *a3;
      *a3 = *a1;
      *a1 = v6;
      v10 = *a4;
      *a4 = *a2;
      *a2 = v10;
    }
    v14 = *a4 - *a2;
    v12 = *a3 - *a1;
    if ( *a1 < SHIWORD(dword_1BBA4A) )
    {
      *a2 += v14 * ((dword_1BBA4A >> 16) - *a1) / v12;
      *a1 = HIWORD(dword_1BBA4A);
    }
    if ( *a1 <= *a3 )
    {
      if ( *a3 > (int16_t)dword_1BBA4E )
      {
        *a4 = *a2 + v14 * (((int16_t)dword_1BBA4E) - *a1) / v12;
        *a3 = dword_1BBA4E;
      }
      if ( *a3 < *a1 )
        v5 = 1;
    }
    else
    {
      v5 = 1;
    }
  }
  if ( *a2 == *a4 )
  {
    if ( *a2 >= SHIWORD(dword_1BBA4E) && *a4 <= (int16_t)dword_1BBA52 )
    {
      if ( *a3 < *a1 )
      {
        v7 = *a3;
        *a3 = *a1;
        *a1 = v7;
      }
      if ( *a3 >= SHIWORD(dword_1BBA4A) && *a1 <= (int16_t)dword_1BBA4E )
      {
        if ( *a1 < SHIWORD(dword_1BBA4A) )
          *a1 = HIWORD(dword_1BBA4A);
        if ( *a3 > (int16_t)dword_1BBA4E )
          *a3 = dword_1BBA4E;
      }
      else
      {
        return 1;
      }
    }
    else
    {
      return 1;
    }
  }
  else
  {
    if ( *a4 < *a2 )
    {
      v11 = *a4;
      *a4 = *a2;
      *a2 = v11;
      v8 = *a3;
      *a3 = *a1;
      *a1 = v8;
    }
    v13 = *a3 - *a1;
    v15 = *a4 - *a2;
    if ( *a2 < SHIWORD(dword_1BBA4E) )
    {
      *a1 += v13 * ((dword_1BBA4E >> 16) - *a2) / v15;
      *a2 = HIWORD(dword_1BBA4E);
    }
    if ( *a2 <= *a4 )
    {
      if ( *a4 > (int16_t)dword_1BBA52 )
      {
        *a3 = *a1 + v13 * (((int16_t)dword_1BBA52) - *a2) / v15;
        *a4 = dword_1BBA52;
      }
      if ( *a4 < *a2 )
        return 1;
    }
    else
    {
      return 1;
    }
  }
  return v5;
}
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0013579C) --------------------------------------------------------
_BYTE *sub_13579C(_BYTE **a1, int a2, int a3, int a4)
{
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v7; // [esp+8h] [ebp-10h]

  v7 = *a1;
  for ( i = 0; a3 > i; ++i )
  {
    *v7 = a4;
    v7 += a2;
  }
  result = &v7[HIDWORD(qword_184530)];
  *a1 = &v7[HIDWORD(qword_184530)];
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (00135806) --------------------------------------------------------
_BYTE *sub_135806(_BYTE **a1, int a2, int a3, int a4)
{
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v7; // [esp+8h] [ebp-10h]

  v7 = *a1;
  for ( i = 0; a3 > i; ++i )
  {
    *v7 = a4;
    v7 += HIDWORD(qword_184530);
  }
  result = &v7[a2];
  *a1 = result;
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (00135870) --------------------------------------------------------
int DrawPatternLine_135870(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  _BYTE *v7; // [esp+0h] [ebp-48h] BYREF
  int v8; // [esp+4h] [ebp-44h] BYREF
  int v9; // [esp+8h] [ebp-40h] BYREF
  int16_t v10[4]; // [esp+Ch] [ebp-3Ch] BYREF
  int v11; // [esp+14h] [ebp-34h]
  int v12; // [esp+18h] [ebp-30h] BYREF
  int v13; // [esp+1Ch] [ebp-2Ch]
  int v14; // [esp+20h] [ebp-28h]
  int v15; // [esp+24h] [ebp-24h]
  int v16; // [esp+28h] [ebp-20h]
  int v17; // [esp+2Ch] [ebp-1Ch]
  int v18; // [esp+30h] [ebp-18h]
  int v19; // [esp+34h] [ebp-14h]
  int i; // [esp+38h] [ebp-10h]
  int j; // [esp+3Ch] [ebp-Ch]
  int v22; // [esp+40h] [ebp-8h]
  int v23; // [esp+44h] [ebp-4h]

  v8 = a1;
  v12 = a2;
  *(_DWORD *)v10 = a3;
  v9 = a4;
  if ( clippingEnabled_1845D8 != 1
    || (result = (int16_t)sub_135357((int16_t *)&v8, (int16_t *)&v12, v10, (int16_t *)&v9), (int16_t)result != 1) )
  {
    if ( (int16_t)v12 > (int16_t)v9 )
    {
      SwapWord_133111((int16_t *)&v12, (int16_t *)&v9);
      SwapWord_133111((int16_t *)&v8, v10);
    }
    v7 = (_BYTE *)((int16_t)v12 * HIDWORD(qword_184530) + (int16_t)v8 + drawPage_1BB904);
    v15 = *(_DWORD *)v10 - v8;
    if ( (int16_t)(v10[0] - v8) >= 0 )
    {
      v14 = 1;
    }
    else
    {
      v14 = -1;
      v15 = -v15;
    }
    v16 = v9 - v12;
    if ( (_WORD)v15 )
    {
      if ( (_WORD)v16 )
      {
        if ( (_WORD)v15 == (_WORD)v16 )
        {
          for ( i = 0; ; ++i )
          {
            result = i;
            if ( (int16_t)i > (int16_t)v15 )
              break;
            *v7 = *(_BYTE *)(a5 + (a6++ & 7));
            v7 += HIDWORD(qword_184530) + (int16_t)v14;
          }
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v8 >= v10[0] )
            {
              for ( i = v12; ; ++i )
              {
                result = i;
                if ( (int16_t)i > (int16_t)v9 )
                  break;
                sub_125E13((int16_t)v8 - ((int16_t)i - (int16_t)v12), (int16_t)i);
              }
            }
            else
            {
              for ( i = v12; ; ++i )
              {
                result = i;
                if ( (int16_t)i > (int16_t)v9 )
                  break;
                sub_125E13((int16_t)i - (int16_t)v12 + (int16_t)v8, (int16_t)i);
              }
            }
          }
        }
        else if ( (int16_t)v15 < (int16_t)v16 )
        {
          v17 = (int16_t)v16 / (int16_t)v15;
          v11 = 2 * ((int16_t)v16 % (int16_t)v15);
          v23 = 2 * v15;
          v13 = (int16_t)v16 % (int16_t)v15 - 2 * (int16_t)v15;
          v18 = ((int16_t)v17 >> 1) + 1;
          v19 = v18;
          if ( !(_WORD)v11 && (v17 & 1) == 0 )
            --v18;
          if ( (v17 & 1) != 0 )
            v13 += v15;
          sub_135F5D(&v7, v14, v18, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            for ( i = 0; (int16_t)i < (int16_t)v18; ++i )
              sub_125E13((int16_t)v8, (int16_t)v12 + (int16_t)i);
            v12 += v18;
            v8 += v14;
          }
          for ( i = 0; (int16_t)i < (int16_t)v15 - 1; ++i )
          {
            v22 = v17;
            v13 += v11;
            if ( (int16_t)v13 > 0 )
            {
              ++v22;
              v13 -= v23;
            }
            sub_135F5D(&v7, v14, v22, a5, &a6);
            if ( dword_1BBA28 >= 2 )
            {
              for ( j = 0; (int16_t)j < (int16_t)v22; ++j )
                sub_125E13((int16_t)v8, (int16_t)v12 + (int16_t)j);
              v12 += v22;
              v8 += v14;
            }
          }
          result = (int)sub_135F5D(&v7, v14, v19, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            for ( i = 0; (int16_t)i < (int16_t)v19; ++i )
              sub_125E13((int16_t)v8, (int16_t)v12 + (int16_t)i);
            v12 += v19;
            result = v14;
            v8 += v14;
          }
        }
        else
        {
          v17 = (int16_t)v15 / (int16_t)v16;
          v11 = 2 * ((int16_t)v15 % (int16_t)v16);
          v23 = 2 * v16;
          v13 = (int16_t)v15 % (int16_t)v16 - 2 * (int16_t)v16;
          v18 = ((int16_t)v17 >> 1) + 1;
          v19 = v18;
          if ( !(_WORD)v11 && (v17 & 1) == 0 )
            --v18;
          if ( (v17 & 1) != 0 )
            v13 += v16;
          sub_135EDD(&v7, v14, v18, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v14 <= 0 )
            {
              sub_138CEE((int16_t)v8 - (int16_t)v18, (int16_t)v12, (int16_t)v8, (int16_t)v12);
              v8 -= v18;
            }
            else
            {
              sub_138CEE((int16_t)v8, (int16_t)v12, (int16_t)v18 + (int16_t)v8, (int16_t)v12);
              v8 += v18;
            }
            ++v12;
          }
          for ( i = 0; (int16_t)i < (int16_t)v16 - 1; ++i )
          {
            v22 = v17;
            v13 += v11;
            if ( (int16_t)v13 > 0 )
            {
              ++v22;
              v13 -= v23;
            }
            sub_135EDD(&v7, v14, v22, a5, &a6);
            if ( dword_1BBA28 >= 2 )
            {
              if ( (int16_t)v14 <= 0 )
              {
                sub_138CEE((int16_t)v8 - (int16_t)v22, (int16_t)v12, (int16_t)v8, (int16_t)v12);
                v8 -= v22;
              }
              else
              {
                sub_138CEE((int16_t)v8, (int16_t)v12, (int16_t)v22 + (int16_t)v8, (int16_t)v12);
                v8 += v22;
              }
              ++v12;
            }
          }
          result = (int)sub_135EDD(&v7, v14, v19, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v14 <= 0 )
              return sub_138CEE((int16_t)v8 - (int16_t)v19, (int16_t)v12, (int16_t)v8, (int16_t)v12);
            else
              return sub_138CEE((int16_t)v8, (int16_t)v12, (int16_t)v19 + (int16_t)v8, (int16_t)v12);
          }
        }
      }
      else
      {
        for ( i = 0; ; ++i )
        {
          result = i;
          if ( (int16_t)i > (int16_t)v15 )
            break;
          *v7 = *(_BYTE *)(a5 + (a6++ & 7));
          v7 += (int16_t)v14;
        }
        if ( dword_1BBA28 >= 2 )
        {
          if ( v10[0] < (int16_t)v8 )
            SwapWord_133111((int16_t *)&v8, v10);
          return sub_138CEE((int16_t)v8, (int16_t)v12, v10[0], (int16_t)v12);
        }
      }
    }
    else
    {
      for ( i = 0; ; ++i )
      {
        result = i;
        if ( (int16_t)i > (int16_t)v16 )
          break;
        *v7 = *(_BYTE *)(a5 + (a6++ & 7));
        v7 += HIDWORD(qword_184530);
      }
      if ( dword_1BBA28 >= 2 )
      {
        for ( i = v12; ; ++i )
        {
          result = i;
          if ( (int16_t)i > (int16_t)v9 )
            break;
          sub_125E13((int16_t)v8, (int16_t)i);
        }
      }
    }
  }
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00135EDD) --------------------------------------------------------
_BYTE *sub_135EDD(_BYTE **a1, int a2, int a3, int a4, _WORD *a5)
{
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v8; // [esp+Ch] [ebp-Ch]

  v8 = *a1;
  for ( i = 0; a3 > i; ++i )
  {
    *v8 = *(_BYTE *)(a4 + ((*a5)++ & 7));
    v8 += a2;
  }
  result = &v8[HIDWORD(qword_184530)];
  *a1 = &v8[HIDWORD(qword_184530)];
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (00135F5D) --------------------------------------------------------
_BYTE *sub_135F5D(_BYTE **a1, int a2, int a3, int a4, _WORD *a5)
{
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v8; // [esp+Ch] [ebp-Ch]

  v8 = *a1;
  for ( i = 0; a3 > i; ++i )
  {
    *v8 = *(_BYTE *)(a4 + ((*a5)++ & 7));
    v8 += HIDWORD(qword_184530);
  }
  result = &v8[a2];
  *a1 = result;
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (00136631) --------------------------------------------------------
_BYTE *sub_136631(_BYTE **a1, int a2, int a3, int a4, int a5)
{
  _BYTE *v5; // edx
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v9; // [esp+8h] [ebp-10h]

  v5 = *a1;
  *v5 = a5;
  v9 = &v5[a2];
  for ( i = 1; a3 > i; ++i )
  {
    *v9 = a4;
    v9 += a2;
  }
  result = &v9[HIDWORD(qword_184530)];
  *a1 = &v9[HIDWORD(qword_184530)];
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (001366AC) --------------------------------------------------------
_BYTE *sub_1366AC(_BYTE **a1, int a2, int a3, int a4, int a5)
{
  _BYTE *v5; // edx
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v9; // [esp+8h] [ebp-10h]

  v5 = *a1;
  *v5 = a5;
  v9 = &v5[HIDWORD(qword_184530)];
  for ( i = 1; a3 > i; ++i )
  {
    *v9 = a4;
    v9 += HIDWORD(qword_184530);
  }
  result = &v9[a2];
  *a1 = result;
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (00136728) --------------------------------------------------------
int sub_136728( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  int result; // eax
  int j; // [esp+0h] [ebp-1Ch]
  int i; // [esp+4h] [ebp-18h]
  char v12; // [esp+18h] [ebp-4h]

  sub_1368D8(a6, a7, a8);
  for ( i = 0; ; ++i )
  {
    result = a5;
    if ( a5 <= i )
      break;
    DrawLongPatternLine_136A2F(i + a1, i + a2, a1 + a3 - 1 - i, i + a2, (int)byte_1BC89C, 0);
    DrawLongPatternLine_136A2F(a1 + a3 - 1 - i, i + a2, a1 + a3 - 1 - i, a2 + a4 - 1 - i, (int)byte_1BC89C, a3);
    for ( j = 0; j < 511; ++j )
    {
      v12 = byte_1BC89C[j];
      byte_1BC89C[j] = byte_1BC89C[1022 - j];
      byte_1BC89C[1022 - j] = v12;
    }
    DrawLongPatternLine_136A2F(i + a1, i + a2, i + a1, a4 + a2 - 1 - i, (int)byte_1BC89C, a3 + a4);
    DrawLongPatternLine_136A2F(i + a1, a2 + a4 - 1 - i, a1 + a3 - 1 - i, a2 + a4 - 1 - i, (int)byte_1BC89C, a3 + a3 + a4);
  }
  return result;
}


//----- (001368D8) --------------------------------------------------------
int sub_1368D8(int a1, int a2, int a3)
{
  char v3; // al
  int v5; // [esp+0h] [ebp-24h]
  int i; // [esp+8h] [ebp-1Ch]
  int j; // [esp+8h] [ebp-1Ch]
  char v8; // [esp+14h] [ebp-10h]
  char v9; // [esp+18h] [ebp-Ch]
  char v10; // [esp+1Ch] [ebp-8h]
  char v11; // [esp+20h] [ebp-4h]

  v5 = GetRandomSeed_12484C();
  byte_1BC89C[0] = a2 & 7;
  v3 = Random_1247A0(4u);
  v8 = v3 - 1;
  if ( v3 == 1 )
    v9 = -1;
  else
    v9 = 1;
  for ( i = 1; i < 1023; ++i )
  {
    v11 = byte_1BC89B[i];
    if ( Random_1247A0(4u) == 1 )
    {
      v8 = 1 - v8;
      if ( v8 )
        v9 = 1;
      else
        v9 = -1;
    }
    v10 = v11;
    if ( Random_1247A0(4u) == 1 )
    {
      v10 = v9 + v11;
      if ( Random_1247A0(4u) == 1 )
      {
        v10 += v9;
        if ( Random_1247A0(4u) == 1 )
          v10 += v9;
      }
    }
    if ( v10 < 0 )
      v10 = 0;
    if ( v10 > 7 )
      v10 = 7;
    byte_1BC89C[i] = v10;
  }
  for ( j = 1; j < 1023; ++j )
    byte_1BC89C[j] = *(_BYTE *)(a3 + (uint8_t)byte_1BC89C[j]);
  return SetRandomSeed_124820(v5);
}


//----- (00136A2F) --------------------------------------------------------
int DrawLongPatternLine_136A2F(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  _BYTE *v7; // [esp+0h] [ebp-48h] BYREF
  int v8; // [esp+4h] [ebp-44h] BYREF
  int v9; // [esp+8h] [ebp-40h] BYREF
  int16_t v10[4]; // [esp+Ch] [ebp-3Ch] BYREF
  int v11; // [esp+14h] [ebp-34h]
  int v12; // [esp+18h] [ebp-30h] BYREF
  int v13; // [esp+1Ch] [ebp-2Ch]
  int v14; // [esp+20h] [ebp-28h]
  int v15; // [esp+24h] [ebp-24h]
  int v16; // [esp+28h] [ebp-20h]
  int v17; // [esp+2Ch] [ebp-1Ch]
  int v18; // [esp+30h] [ebp-18h]
  int v19; // [esp+34h] [ebp-14h]
  int i; // [esp+38h] [ebp-10h]
  int j; // [esp+3Ch] [ebp-Ch]
  int v22; // [esp+40h] [ebp-8h]
  int v23; // [esp+44h] [ebp-4h]

  v8 = a1;
  v12 = a2;
  *(_DWORD *)v10 = a3;
  v9 = a4;
  if ( clippingEnabled_1845D8 != 1
    || (result = (int16_t)sub_135357((int16_t *)&v8, (int16_t *)&v12, v10, (int16_t *)&v9), (int16_t)result != 1) )
  {
    if ( (int16_t)v12 > (int16_t)v9 )
    {
      SwapWord_133111((int16_t *)&v12, (int16_t *)&v9);
      SwapWord_133111((int16_t *)&v8, v10);
    }
    v7 = (_BYTE *)((int16_t)v12 * HIDWORD(qword_184530) + (int16_t)v8 + drawPage_1BB904);
    v15 = *(_DWORD *)v10 - v8;
    if ( (int16_t)(v10[0] - v8) >= 0 )
    {
      v14 = 1;
    }
    else
    {
      v14 = -1;
      v15 = -v15;
    }
    v16 = v9 - v12;
    if ( (_WORD)v15 )
    {
      if ( (_WORD)v16 )
      {
        if ( (_WORD)v15 == (_WORD)v16 )
        {
          for ( i = 0; ; ++i )
          {
            result = i;
            if ( (int16_t)i > (int16_t)v15 )
              break;
            *v7 = *(_BYTE *)(a5 + (a6++ & 0x3FF));
            v7 += HIDWORD(qword_184530) + (int16_t)v14;
          }
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v8 >= v10[0] )
            {
              for ( i = v12; ; ++i )
              {
                result = i;
                if ( (int16_t)i > (int16_t)v9 )
                  break;
                sub_125E13((int16_t)v8 - ((int16_t)i - (int16_t)v12), (int16_t)i);
              }
            }
            else
            {
              for ( i = v12; ; ++i )
              {
                result = i;
                if ( (int16_t)i > (int16_t)v9 )
                  break;
                sub_125E13((int16_t)i - (int16_t)v12 + (int16_t)v8, (int16_t)i);
              }
            }
          }
        }
        else if ( (int16_t)v15 < (int16_t)v16 )
        {
          v17 = (int16_t)v16 / (int16_t)v15;
          v11 = 2 * ((int16_t)v16 % (int16_t)v15);
          v23 = 2 * v15;
          v13 = (int16_t)v16 % (int16_t)v15 - 2 * (int16_t)v15;
          v18 = ((int16_t)v17 >> 1) + 1;
          v19 = v18;
          if ( !(_WORD)v11 && (v17 & 1) == 0 )
            --v18;
          if ( (v17 & 1) != 0 )
            v13 += v15;
          sub_137121(&v7, v14, v18, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            for ( i = 0; (int16_t)i < (int16_t)v18; ++i )
              sub_125E13((int16_t)v8, (int16_t)v12 + (int16_t)i);
            v12 += v18;
            v8 += v14;
          }
          for ( i = 0; (int16_t)i < (int16_t)v15 - 1; ++i )
          {
            v22 = v17;
            v13 += v11;
            if ( (int16_t)v13 > 0 )
            {
              ++v22;
              v13 -= v23;
            }
            sub_137121(&v7, v14, v22, a5, &a6);
            if ( dword_1BBA28 >= 2 )
            {
              for ( j = 0; (int16_t)j < (int16_t)v22; ++j )
                sub_125E13((int16_t)v8, (int16_t)v12 + (int16_t)j);
              v12 += v22;
              v8 += v14;
            }
          }
          result = (int)sub_137121(&v7, v14, v19, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            for ( i = 0; (int16_t)i < (int16_t)v19; ++i )
              sub_125E13((int16_t)v8, (int16_t)v12 + (int16_t)i);
            v12 += v19;
            result = v14;
            v8 += v14;
          }
        }
        else
        {
          v17 = (int16_t)v15 / (int16_t)v16;
          v11 = 2 * ((int16_t)v15 % (int16_t)v16);
          v23 = 2 * v16;
          v13 = (int16_t)v15 % (int16_t)v16 - 2 * (int16_t)v16;
          v18 = ((int16_t)v17 >> 1) + 1;
          v19 = v18;
          if ( !(_WORD)v11 && (v17 & 1) == 0 )
            --v18;
          if ( (v17 & 1) != 0 )
            v13 += v16;
          sub_1370A3(&v7, v14, v18, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v14 <= 0 )
            {
              sub_138CEE((int16_t)v8 - (int16_t)v18, (int16_t)v12, (int16_t)v8, (int16_t)v12);
              v8 -= v18;
            }
            else
            {
              sub_138CEE((int16_t)v8, (int16_t)v12, (int16_t)v18 + (int16_t)v8, (int16_t)v12);
              v8 += v18;
            }
            ++v12;
          }
          for ( i = 0; (int16_t)i < (int16_t)v16 - 1; ++i )
          {
            v22 = v17;
            v13 += v11;
            if ( (int16_t)v13 > 0 )
            {
              ++v22;
              v13 -= v23;
            }
            sub_1370A3(&v7, v14, v22, a5, &a6);
            if ( dword_1BBA28 >= 2 )
            {
              if ( (int16_t)v14 <= 0 )
              {
                sub_138CEE((int16_t)v8 - (int16_t)v22, (int16_t)v12, (int16_t)v8, (int16_t)v12);
                v8 -= v22;
              }
              else
              {
                sub_138CEE((int16_t)v8, (int16_t)v12, (int16_t)v22 + (int16_t)v8, (int16_t)v12);
                v8 += v22;
              }
              ++v12;
            }
          }
          result = (int)sub_1370A3(&v7, v14, v19, a5, &a6);
          if ( dword_1BBA28 >= 2 )
          {
            if ( (int16_t)v14 <= 0 )
              return sub_138CEE((int16_t)v8 - (int16_t)v19, (int16_t)v12, (int16_t)v8, (int16_t)v12);
            else
              return sub_138CEE((int16_t)v8, (int16_t)v12, (int16_t)v19 + (int16_t)v8, (int16_t)v12);
          }
        }
      }
      else
      {
        for ( i = 0; ; ++i )
        {
          result = i;
          if ( (int16_t)i > (int16_t)v15 )
            break;
          *v7 = *(_BYTE *)(a5 + (a6++ & 0x3FF));
          v7 += (int16_t)v14;
        }
        if ( dword_1BBA28 >= 2 )
        {
          if ( v10[0] < (int16_t)v8 )
            SwapWord_133111((int16_t *)&v8, v10);
          return sub_138CEE((int16_t)v8, (int16_t)v12, v10[0], (int16_t)v12);
        }
      }
    }
    else
    {
      for ( i = 0; ; ++i )
      {
        result = i;
        if ( (int16_t)i > (int16_t)v16 )
          break;
        *v7 = *(_BYTE *)(a5 + (a6++ & 0x3FF));
        v7 += HIDWORD(qword_184530);
      }
      if ( dword_1BBA28 >= 2 )
      {
        for ( i = v12; ; ++i )
        {
          result = i;
          if ( (int16_t)i > (int16_t)v9 )
            break;
          sub_125E13((int16_t)v8, (int16_t)i);
        }
      }
    }
  }
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (001370A3) --------------------------------------------------------
_BYTE *sub_1370A3(_BYTE **a1, int a2, int a3, int a4, _WORD *a5)
{
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v8; // [esp+Ch] [ebp-Ch]

  v8 = *a1;
  for ( i = 0; a3 > i; ++i )
  {
    *v8 = *(_BYTE *)(a4 + ((*a5)++ & 0x3FF));
    v8 += a2;
  }
  result = &v8[HIDWORD(qword_184530)];
  *a1 = &v8[HIDWORD(qword_184530)];
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (00137121) --------------------------------------------------------
_BYTE *sub_137121(_BYTE **a1, int a2, int a3, int a4, _WORD *a5)
{
  _BYTE *result; // eax
  int i; // [esp+4h] [ebp-14h]
  _BYTE *v8; // [esp+Ch] [ebp-Ch]

  v8 = *a1;
  for ( i = 0; a3 > i; ++i )
  {
    *v8 = *(_BYTE *)(a4 + ((*a5)++ & 0x3FF));
    v8 += HIDWORD(qword_184530);
  }
  result = &v8[a2];
  *a1 = result;
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (0013719F) --------------------------------------------------------
int sub_13719F(int a1, int a2, int a3)
{
  int result; // eax
  int16_t v4; // ax
  uint8_t v5; // [esp+0h] [ebp-8Ch]
  int v6; // [esp+Ch] [ebp-80h]
  int v7; // [esp+24h] [ebp-68h]
  int v8; // [esp+24h] [ebp-68h]
  int v9; // [esp+24h] [ebp-68h]
  int v10; // [esp+38h] [ebp-54h]
  int v11; // [esp+40h] [ebp-4Ch]
  int k; // [esp+48h] [ebp-44h]
  int n; // [esp+48h] [ebp-44h]
  int j; // [esp+4Ch] [ebp-40h]
  int v15; // [esp+54h] [ebp-38h]
  int v16; // [esp+58h] [ebp-34h]
  int16_t v17; // [esp+6Ch] [ebp-20h]
  int16_t v18; // [esp+74h] [ebp-18h]
  int i; // [esp+78h] [ebp-14h]
  int16_t v20; // [esp+7Ch] [ebp-10h]
  int16_t v21; // [esp+7Ch] [ebp-10h]
  int16_t v22; // [esp+7Ch] [ebp-10h]
  int16_t m; // [esp+80h] [ebp-Ch]

  curFlic_1BC2A8 = a1;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= *(int16_t *)(curFlic_1BC2A8 + 6) )
      break;
    v6 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (int16_t)i);
    v5 = *(_BYTE *)(curFlic_1BC2A8 + 11) & 3;
    switch ( v5 )
    {
      case 0u:
        v17 = *(_WORD *)(curFlic_1BC2A8 + 2);
        v11 = *(uint16_t *)(v6 + 2);
        v15 = 2;
        while ( v17 > v11 )
        {
          v20 = *(_WORD *)(v6 + 2 * v15);
          v4 = *(_WORD *)(v6 + 2 * v15 + 2);
          v15 += 2;
          if ( v20 )
          {
            v7 = 2 * v15;
            for ( j = 0; v20 > j; ++j )
            {
              if ( *(uint8_t *)(v7 + v6) == a2 )
                *(_BYTE *)(v7 + v6) = a3;
              ++v7;
            }
            v15 += (v20 + 1) / 2;
          }
          else
          {
            v11 += v4;
          }
        }
        break;
      case 1u:
        v10 = (*(int *)curFlic_1BC2A8 >> 16) * *(int16_t *)curFlic_1BC2A8;
        for ( k = 0; k < v10; ++k )
        {
          if ( *(_BYTE *)(k + v6) == (_BYTE)a2 )
            *(_BYTE *)(k + v6) = a3;
        }
        break;
      case 2u:
        v8 = 0;
        for ( m = 0; m < 5; ++m )
        {
          v18 = *(_WORD *)(v8 + v6);
          v21 = *(_WORD *)(v8 + v6 + 4);
          v8 += 8;
          while ( v21 || v18 )
          {
            v16 = v8 + v6;
            v22 = 4 * v21;
            for ( n = 0; v22 > n; ++n )
            {
              if ( *(uint8_t *)(n + v16) == a2 )
                *(_BYTE *)(n + v16) = a3;
            }
            v9 = v22 + v8;
            v18 = *(_WORD *)(v9 + v6);
            v21 = *(_WORD *)(v9 + v6 + 4);
            v8 = v9 + 8;
          }
        }
        break;
      case 3u:
        sub_1376CF(v5, curFlic_1BC2A8);
      default:
        continue;
    }
  }
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0013743E) --------------------------------------------------------
int sub_13743E(int a1, int a2)
{
  int result; // eax
  int16_t v3; // ax
  uint8_t v4; // [esp+0h] [ebp-88h]
  int v5; // [esp+8h] [ebp-80h]
  int v6; // [esp+20h] [ebp-68h]
  int v7; // [esp+34h] [ebp-54h]
  int v8; // [esp+3Ch] [ebp-4Ch]
  int k; // [esp+44h] [ebp-44h]
  int n; // [esp+44h] [ebp-44h]
  int v11; // [esp+50h] [ebp-38h]
  int v12; // [esp+54h] [ebp-34h]
  int v13; // [esp+54h] [ebp-34h]
  int v14; // [esp+54h] [ebp-34h]
  int j; // [esp+58h] [ebp-30h]
  int16_t v16; // [esp+68h] [ebp-20h]
  int16_t v17; // [esp+70h] [ebp-18h]
  int i; // [esp+74h] [ebp-14h]
  int16_t v19; // [esp+78h] [ebp-10h]
  int16_t v20; // [esp+78h] [ebp-10h]
  int16_t v21; // [esp+78h] [ebp-10h]
  int16_t m; // [esp+7Ch] [ebp-Ch]

  curFlic_1BC2A8 = a1;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= *(int16_t *)(curFlic_1BC2A8 + 6) )
      break;
    v5 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (int16_t)i);
    v4 = *(_BYTE *)(curFlic_1BC2A8 + 11) & 3;
    switch ( v4 )
    {
      case 0u:
        v16 = *(_WORD *)(curFlic_1BC2A8 + 2);
        v8 = *(uint16_t *)(v5 + 2);
        v6 = 2;
        while ( v16 > v8 )
        {
          v19 = *(_WORD *)(v5 + 2 * v6);
          v3 = *(_WORD *)(v5 + 2 * v6 + 2);
          v6 += 2;
          if ( v19 )
          {
            v12 = 2 * v6;
            for ( j = 0; v19 > j; ++j )
            {
              if ( *(_BYTE *)(v12 + v5) )
                *(_BYTE *)(v12 + v5) = a2;
              ++v12;
            }
            v6 += (v19 + 1) / 2;
          }
          else
          {
            v8 += v3;
          }
        }
        break;
      case 1u:
        v7 = (*(int *)curFlic_1BC2A8 >> 16) * *(int16_t *)curFlic_1BC2A8;
        for ( k = 0; k < v7; ++k )
        {
          if ( *(_BYTE *)(k + v5) )
            *(_BYTE *)(k + v5) = a2;
        }
        break;
      case 2u:
        v13 = 0;
        for ( m = 0; m < 5; ++m )
        {
          v17 = *(_WORD *)(v13 + v5);
          v20 = *(_WORD *)(v13 + v5 + 4);
          v13 += 8;
          while ( v20 || v17 )
          {
            v11 = v13 + v5;
            v21 = 4 * v20;
            for ( n = 0; v21 > n; ++n )
            {
              if ( *(_BYTE *)(n + v11) )
                *(_BYTE *)(n + v11) = a2;
            }
            v14 = v21 + v13;
            v17 = *(_WORD *)(v14 + v5);
            v20 = *(_WORD *)(v14 + v5 + 4);
            v13 = v14 + 8;
          }
        }
        break;
      case 3u:
        sub_1376CF(v4, curFlic_1BC2A8);
      default:
        continue;
    }
  }
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (001376CF) --------------------------------------------------------
void sub_1376CF(int a1, int a2)
{
  ExitWithMessage_126487(aCannotColorRep, a2);   /* 1.50 1376ED: sub_16957E - Hook150_Exit inside ExitWithMessage_126487 */
}


//----- (00137D86) --------------------------------------------------------
int sub_137D86(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int16_t v5; // ax
  uint8_t v6; // [esp+0h] [ebp-98h]
  int v7; // [esp+10h] [ebp-88h]
  int v8; // [esp+28h] [ebp-70h]
  int v9; // [esp+28h] [ebp-70h]
  int v10; // [esp+28h] [ebp-70h]
  int j; // [esp+2Ch] [ebp-6Ch]
  int v12; // [esp+40h] [ebp-58h]
  int v13; // [esp+48h] [ebp-50h]
  int k; // [esp+50h] [ebp-48h]
  int n; // [esp+50h] [ebp-48h]
  int v16; // [esp+54h] [ebp-44h]
  int v17; // [esp+58h] [ebp-40h]
  int16_t v18; // [esp+68h] [ebp-30h]
  int i; // [esp+70h] [ebp-28h]
  int16_t v20; // [esp+74h] [ebp-24h]
  int16_t v21; // [esp+74h] [ebp-24h]
  int16_t v22; // [esp+74h] [ebp-24h]
  int16_t v23; // [esp+78h] [ebp-20h]
  int16_t v24; // [esp+78h] [ebp-20h]
  int16_t v25; // [esp+78h] [ebp-20h]
  int16_t v26; // [esp+7Ch] [ebp-1Ch]
  int16_t v27; // [esp+84h] [ebp-14h]
  int16_t m; // [esp+8Ch] [ebp-Ch]

  v27 = a4 + a3 - 1;
  curFlic_1BC2A8 = a1;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= *(int16_t *)(curFlic_1BC2A8 + 6) )
      break;
    v7 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (int16_t)i);
    v6 = *(_BYTE *)(curFlic_1BC2A8 + 11) & 3;
    switch ( v6 )
    {
      case 0u:
        v18 = *(_WORD *)(curFlic_1BC2A8 + 2);
        v13 = *(uint16_t *)(v7 + 2);
        v17 = 2;
        while ( v18 > v13 )
        {
          v23 = *(_WORD *)(v7 + 2 * v17);
          v5 = *(_WORD *)(v7 + 2 * v17 + 2);
          v17 += 2;
          if ( v23 )
          {
            v8 = 2 * v17;
            for ( j = 0; v23 > j; ++j )
            {
              if ( *(_BYTE *)(v8 + v7) )
              {
                v20 = *(uint8_t *)(v8 + v7);
                if ( v20 >= a3 && v20 <= v27 )
                  *(_BYTE *)(v8 + v7) = *(_BYTE *)(a2 + *(uint8_t *)(v8 + v7) - a3);
              }
              ++v8;
            }
            v17 += (v23 + 1) / 2;
          }
          else
          {
            v13 += v5;
          }
        }
        break;
      case 1u:
        v12 = (*(int *)curFlic_1BC2A8 >> 16) * *(int16_t *)curFlic_1BC2A8;
        for ( k = 0; k < v12; ++k )
        {
          if ( *(_BYTE *)(k + v7) )
          {
            v21 = *(uint8_t *)(k + v7);
            if ( v21 >= a3 && v21 <= v27 )
              *(_BYTE *)(k + v7) = *(_BYTE *)(a2 + *(uint8_t *)(k + v7) - a3);
          }
        }
        break;
      case 2u:
        v9 = 0;
        for ( m = 0; m < 5; ++m )
        {
          v26 = *(_WORD *)(v9 + v7);
          v24 = *(_WORD *)(v9 + v7 + 4);
          v9 += 8;
          while ( v24 || v26 )
          {
            v16 = v9 + v7;
            v25 = 4 * v24;
            for ( n = 0; v25 > n; ++n )
            {
              if ( *(_BYTE *)(n + v16) )
              {
                v22 = *(uint8_t *)(n + v16);
                if ( v22 >= a3 && v22 <= v27 )
                  *(_BYTE *)(n + v16) = *(_BYTE *)(a2 + *(uint8_t *)(n + v16) - a3);
              }
            }
            v10 = v25 + v9;
            v26 = *(_WORD *)(v10 + v7);
            v24 = *(_WORD *)(v10 + v7 + 4);
            v9 = v10 + 8;
          }
        }
        break;
      case 3u:
        sub_1376CF(v6, curFlic_1BC2A8);
      default:
        continue;
    }
  }
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (001380E0) --------------------------------------------------------
int sub_1380E0(int result, int a2)
{
  int i; // [esp+0h] [ebp-10h]
  int16_t v3; // [esp+8h] [ebp-8h]

  v3 = result;
  dword_1BD09C = (int)&byte_1BC89C;
  for ( i = 0; i < 256; ++i )
  {
    *(_BYTE *)(i + dword_1BD09C) = (uint8_t)(byte_1BB35A[4 * i]
                                                   + byte_1BB359[4 * i]
                                                   + ((int)(uint8_t)byte_1BB35B[4 * i] >> 1))
                                 * v3
                                 / 158;
    if ( a2 == 1 )
      *(_BYTE *)(i + dword_1BD09C) = v3 - 1 - *(_BYTE *)(i + dword_1BD09C);
    result = i;
  }
  return result;
}
// 1BC89C: using guessed type char byte_1BC89C;
// 1BD09C: using guessed type int dword_1BD09C;


