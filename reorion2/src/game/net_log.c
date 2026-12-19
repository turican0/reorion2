#include <stdarg.h>
#include "orion_common.h"

/* network log (0x13E186 - 0x13F59A) */

//----- (0013E186) --------------------------------------------------------
int NetLog_13E186(int a1, int a2)
{
  int result; // eax
  char v3[500]; // [esp+0h] [ebp-1F8h] BYREF
  char *v4; // [esp+1F4h] [ebp-4h] BYREF

  v4 = &a2;
  if ( !dword_1849E6 )
    dword_1849E6 = fopen(aLownetLog, aA);
  vsprintf(v3, a1, &v4);
  if ( fprintf(dword_1849E6, "%s", v3) == -1 )
    ExitWithMessage_126487(aLownetLogError, a1);
  fclose(dword_1849E6);
    result = fopen(aLownetLog, aA);
  dword_1849E6 = result;
  return result;
}
// 12697A: using guessed type int fclose(_DWORD);
// 13C8F0: using guessed type int vsprintf(_DWORD, _DWORD, _DWORD);
// 153DFA: using guessed type _DWORD fprintf(_DWORD, _DWORD, ...);
// 1849E6: using guessed type int dword_1849E6;


//----- (0013E47F) --------------------------------------------------------
int sub_13E47F(int a1, uint8_t *a2, int a3, int a4)
{
  uint8_t *v4; // eax
  uint8_t *v5; // eax
  uint8_t v6; // al
  int16_t v8; // [esp+10h] [ebp-58h]
  int16_t v9; // [esp+18h] [ebp-50h]
  int v10; // [esp+20h] [ebp-48h]
  int v11; // [esp+24h] [ebp-44h]
  int16_t i; // [esp+28h] [ebp-40h]
  int v13; // [esp+30h] [ebp-38h]
  int16_t v15; // [esp+38h] [ebp-30h]
  int16_t v16; // [esp+3Ch] [ebp-2Ch]
  int v17; // [esp+40h] [ebp-28h]
  int v18; // [esp+44h] [ebp-24h]
  int v19; // [esp+4Ch] [ebp-1Ch]
  int v20 = 0; // [esp+50h] [ebp-18h]
  int16_t v21; // [esp+54h] [ebp-14h]
  int16_t v22; // [esp+60h] [ebp-8h]
  int16_t v23; // [esp+64h] [ebp-4h]

  v8 = a1;
  v13 = 0;
  word_1C0E34 = 0;
  v21 = -1;
  v9 = HIWORD(fontHeight_1B3E82);
  LOWORD(a1) = fontCharSpacing_1B3EA6;
  v10 = a1;
  LOWORD(a1) = fontLineSpacing_1B3EA2;
  v11 = a1;
  while ( *(_BYTE *)(a4 + (int16_t)v13) )
  {
    v16 = 0;
    if ( v21 == -1 )
    {
      v23 = v8;
      v15 = a3 + v8 - 1;
    }
    else
    {
      v23 = v21;
      v15 = a3 + v8 - 1;
      v21 = -1;
    }
    for ( i = 0; i < word_1849EE && !v16; ++i )
    {
      if ( (int16_t)a2 >= word_1C0B04[i] && (int16_t)a2 <= word_1C0B0C[i]
        || (int16_t)a2 + (int16_t)v11 >= *(int *)((char *)&unk_1C0B02 + 2 * i) >> 16
        && (int16_t)a2 + v9 <= *(int *)((char *)&unk_1C0B0A + 2 * i) >> 16 )
      {
        if ( v23 < word_1C0AFC[i] && v15 > word_1C0AF4[i] )
        {
          if ( v23 >= word_1C0AF4[i] )
            v23 = word_1C0AFC[i] + 1;
          else
            v15 = word_1C0AF4[i] - 1;
        }
        if ( v23 >= v15 )
          v16 = 1;
      }
    }
    if ( !v16 )
    {
      LOWORD(v20) = v15 - v23 + 1;
      v17 = -1;
      v22 = -1;
      v18 = v13;
      while ( (int16_t)v20 >= -(int16_t)v10 )
      {
        if ( *(uint8_t *)(a4 + (int16_t)v18) < 0x20u )
        {
          if ( *(_BYTE *)(a4 + (int16_t)v18) == 20
            || *(_BYTE *)(a4 + (int16_t)v18) == 13
            || !*(_BYTE *)(a4 + (int16_t)v18)
            || *(_BYTE *)(a4 + (int16_t)v18) == 25
            || *(_BYTE *)(a4 + (int16_t)v18) == 29 )
          {
            v20 = -v10 - 1;
            v22 = *(uint8_t *)(a4 + (int16_t)v18);
          }
        }
        else
        {
          LOWORD(v20) = v20 - (v10 + (uint8_t)byte_1B3EA8[*(uint8_t *)(a4 + (int16_t)v18)]);
          if ( *(_BYTE *)(a4 + (int16_t)v18) == 32 )
            v17 = v18;
        }
        ++v18;
      }
      if ( !v22 )
        --v18;
      if ( v22 == -1 )
      {
        *((_WORD *)&dword_1C0BDA + (int)word_1C0E34 + 1) = v23;
        *((_WORD *)&dword_1C0D6A + (int)word_1C0E34 + 1) = v15;
        *((_WORD *)&dword_1C0B12 + (int)word_1C0E34 + 1) = (_WORD)a2;
        *((_WORD *)&dword_1C0CA2 + (int)word_1C0E34 + 1) = v13;
        ++word_1C0E34;
        if ( (int16_t)v17 != -1 )
        {
          *(_BYTE *)(a4 + (int16_t)v17) = 21;
          v13 = v17 + 1;
        }
      }
      else
      {
        *((_WORD *)&dword_1C0BDA + (int)word_1C0E34 + 1) = v23;
        *((_WORD *)&dword_1C0D6A + (int)word_1C0E34 + 1) = v15;
        *((_WORD *)&dword_1C0B12 + (int)word_1C0E34 + 1) = (_WORD)a2;
        *((_WORD *)&dword_1C0CA2 + (int)word_1C0E34 + 1) = v13;
        ++word_1C0E34;
        if ( v22 == 25 )
        {
          v4 = (uint8_t *)(a4 + (int16_t)v18);
          LOWORD(v4) = *v4;
          v19 = 10 * (_DWORD)(v4 - 48);
          v5 = (uint8_t *)(a4 + (int16_t)v18);
          LOWORD(v5) = *v5;
          a2 = &v5[v19 - 48 - v11];
          v18 += 2;
        }
        if ( v22 == 29 )
        {
          v6 = *(_BYTE *)(a4 + (int16_t)v18);
          a2 -= v11;
          v21 = 11 * (v6 - 48);
          v18 += 2;
        }
        v13 = v18;
      }
    }
    if ( v15 >= v8 + a3 - 1 )
      a2 += v11;
    else
      v21 = v15 + 1;
  }
  return 0;
}
// 1849EE: using guessed type int16_t word_1849EE;
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1C0AF4: using guessed type int16_t word_1C0AF4[4];
// 1C0AFC: using guessed type int16_t word_1C0AFC[3];
// 1C0B04: using guessed type int16_t word_1C0B04[3];
// 1C0B0C: using guessed type int16_t word_1C0B0C[3];
// 1C0B12: using guessed type int dword_1C0B12;
// 1C0BDA: using guessed type int dword_1C0BDA;
// 1C0CA2: using guessed type int dword_1C0CA2;
// 1C0D6A: using guessed type int dword_1C0D6A;
// 1C0E34: using guessed type int16_t word_1C0E34;


//----- (0013EBFE) --------------------------------------------------------
int sub_13EBFE(int a1)
{
  int result; // eax
  int i; // [esp+4h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i + a1;
    if ( !*(_BYTE *)(i + a1) )
      break;
    if ( *(_BYTE *)(i + a1) == 21 )
      *(_BYTE *)(i + a1) = 32;
  }
  return result;
}


//----- (0013EE7E) --------------------------------------------------------
int sub_13EE7E( int a1, int a2, int a3, int a4, int a5)
{
  int result; // eax
  int16_t i; // [esp+10h] [ebp-8h]
  int16_t j; // [esp+14h] [ebp-4h]

  result = a5;
  if ( a5 >= 1 )
  {
    sub_124B98();
    sub_124CCE();
    for ( i = 0; i < a5; ++i )
    {
      sub_125CE1();
      for ( j = i + a2; j <= a4; j += a5 )
        sub_138CEE(a1, j, a3, j);
      TogglePages_124ECB();
    }
    return sub_124BCF();
  }
  return result;
}


//----- (0013F1D8) --------------------------------------------------------
void sub_13F1D8()
{
  word_184A34 = __SS__;
}
// 184A34: using guessed type int16_t word_184A34;


//----- (0013F486) --------------------------------------------------------
bool sub_13F486()
{
  bool result; // eax

  if ( !dword_184A54 )
  {
    sub_15421D((unsigned int)sub_13F486, (unsigned int)sub_144305);
    sub_1543A1((unsigned int)&ailLogEnabled_1C0E54, 4);
    sub_1543A1((unsigned int)&ailLogNested_1C0E58, 4);
    sub_1543A1((unsigned int)&ailLogFile_1C0E50, 4);
    sub_1543A1((unsigned int)&dword_1C0E38, 4);
    sub_1543A1((unsigned int)&dword_1C0E48, 4);
    sub_1543A1((unsigned int)&dword_1C0E44, 4);
    sub_1543A1((unsigned int)&dword_1C0E4C, 4);
    result = sub_1543A1((unsigned int)&dword_1C0E3C, 4);
    dword_184A54 = 1;
  }
  return result;
}
// 184A54: using guessed type int dword_184A54;
// 1C0E38: using guessed type int dword_1C0E38;
// 1C0E3C: using guessed type int dword_1C0E3C;
// 1C0E44: using guessed type int dword_1C0E44;
// 1C0E48: using guessed type int dword_1C0E48;
// 1C0E4C: using guessed type int dword_1C0E4C;
// 1C0E50: using guessed type int ailLogFile_1C0E50;
// 1C0E54: using guessed type int ailLogEnabled_1C0E54;
// 1C0E58: using guessed type int ailLogNested_1C0E58;


//----- (0013F52E) --------------------------------------------------------
int sub_13F52E()
{
  int result; // eax

  if ( (dword_1C0E38 != 99 || dword_1C0E48 != 59 || dword_1C0E44 != 59 || dword_1C0E38 != dword_1C0E4C)
    && ++dword_1C0E4C == 100 )
  {
    result = 0;
    dword_1C0E4C = 0;
    if ( ++dword_1C0E44 == 60 )
    {
      dword_1C0E44 = 0;
      if ( ++dword_1C0E48 == 60 )
      {
        dword_1C0E48 = 0;
        ++dword_1C0E38;
      }
    }
  }
  return result;
}
// 1C0E38: using guessed type int dword_1C0E38;
// 1C0E44: using guessed type int dword_1C0E44;
// 1C0E48: using guessed type int dword_1C0E48;
// 1C0E4C: using guessed type int dword_1C0E4C;


//----- (0013F59A) --------------------------------------------------------
int sub_13F59A()
{
  int v0; // ebp
  int v1; // edi
  int v2; // esi
  unsigned int i; // edx
  unsigned int j; // edx
  int v6; // [esp+0h] [ebp-1Ch]

  sub_154D80();
  v6 = dword_1C0E38;
  v0 = dword_1C0E48;
  v1 = dword_1C0E44;
  v2 = dword_1C0E4C;
  sub_154D8D();
  if ( ailCallDepth_1C0E40 == 1 )
  {
    fprintf(ailLogFile_1C0E50, "[%.02u:%.02u:%.02u.%.02u] ", v6, v0, v1, v2);
  }
  else
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(ailLogFile_1C0E50, " ");
  }
  for ( j = 1; j < ailCallDepth_1C0E40; ++j )
    fprintf(ailLogFile_1C0E50, &unk_17B145);
  return 1;
}
// 153DFA: using guessed type _DWORD fprintf(_DWORD, _DWORD, ...);
// 1C0E38: using guessed type int dword_1C0E38;
// 1C0E40: using guessed type int ailCallDepth_1C0E40;
// 1C0E44: using guessed type int dword_1C0E44;
// 1C0E48: using guessed type int dword_1C0E48;
// 1C0E4C: using guessed type int dword_1C0E4C;
// 1C0E50: using guessed type int ailLogFile_1C0E50;


