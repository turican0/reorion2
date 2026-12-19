#include <stdarg.h>
#include "orion_common.h"

/* low level fill and remap (0x14736A - 0x147FDF) */

//----- (0014736A) --------------------------------------------------------
int sub_14736A()
{
  return dword_184A00;
}
// 184A00: using guessed type int dword_184A00;


//----- (0014759C) --------------------------------------------------------
char sub_14759C( int result, char *a2, unsigned int a3, int a4)
{
  unsigned int v6; // edx

  v6 = HIDWORD(qword_184530) - a3;
  do
  {
    memset(a2, result, a3);
    a2 += v6 + a3;
    --a4;
  }
  while ( a4 );
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (001475BB) --------------------------------------------------------
int sub_1475BB(int a1, char *a2, int a3, int a4)
{
  int16_t v4; // si
  int result; // eax
  unsigned int v8; // ebx
  unsigned int v9; // edx
  unsigned int v10; // ebx

  BYTE1(a1) = a1;
  v4 = a1;
  result = a1 << 16;
  LOWORD(result) = v4;
  v8 = 4 * a3;
  v9 = HIDWORD(qword_184530) - v8;
  v10 = v8 >> 2;
  do
  {
    memset32(a2, result, v10);
    a2 += 4 * v10 + v9;
    --a4;
  }
  while ( a4 );
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (001475EB) --------------------------------------------------------
char sub_1475EB( int a1, char *a2, unsigned int a3, int a4)
{
  unsigned int v6; // edx
  char v7; // t0

  v6 = HIDWORD(qword_184530) - a3;
  do
  {
    memset(a2, a1, a3);
    a2 += v6 + a3;
    v7 = BYTE1(a1);
    BYTE1(a1) = a1;
    LOBYTE(a1) = v7;
    --a4;
  }
  while ( a4 );
  return a1;
}
// 184532: using guessed type int dword_184532;


//----- (0014760C) --------------------------------------------------------
int sub_14760C(int a1, char *a2, int a3, int a4)
{
  int16_t v4; // si
  int32_t v5; // eax
  int32_t v6; // eax
  int16_t v7; // si
  int result; // eax
  unsigned int v11; // ebx
  unsigned int v12; // edx
  unsigned int v13; // ebx

  dword_188FC4 = a1;
  BYTE1(a1) = a1;
  v4 = a1;
  v5 = a1 << 16;
  LOWORD(v5) = v4;
  v6 = _InterlockedExchange(&dword_188FC4, v5);
  LOBYTE(v6) = BYTE1(v6);
  v7 = v6;
  v6 <<= 16;
  LOWORD(v6) = v7;
  result = _InterlockedExchange(&dword_188FC4, v6);
  v11 = 4 * a3;
  v12 = HIDWORD(qword_184530) - v11;
  v13 = v11 >> 2;
  do
  {
    memset32(a2, result, v13);
    a2 += 4 * v13 + v12;
    result = _InterlockedExchange(&dword_188FC4, result);
    --a4;
  }
  while ( a4 );
  return result;
}
// 184532: using guessed type int dword_184532;
// 188FC4: using guessed type int dword_188FC4;


//----- (0014765E) --------------------------------------------------------
int sub_14765E(int result, char *a2, unsigned int a3, int a4)
{
  unsigned int v6; // edx
  char *v7; // edi
  int v8; // esi
  char *v9; // edi
  int v10; // esi

  v6 = HIDWORD(qword_184530) - a3;
  do
  {
    memset(a2, result, a3);
    v7 = &a2[a3 + v6];
    result = __ROR4__(result, 8);
    v8 = a4 - 1;
    if ( !v8 )
      break;
    memset(v7, result, a3);
    v9 = &v7[a3 + v6];
    result = __ROR4__(result, 8);
    v10 = v8 - 1;
    if ( !v10 )
      break;
    memset(v9, result, a3);
    a2 = &v9[a3 + v6];
    result = __ROR4__(result, 16);
    a4 = v10 - 1;
  }
  while ( a4 );
  return result;
}
// 184532: using guessed type int dword_184532;


//----- (00147698) --------------------------------------------------------
int sub_147698(int result, char *a2, int a3, int a4)
{
  int v5; // esi
  unsigned int v6; // ebx
  unsigned int v7; // edx
  unsigned int v8; // ebx
  char *v9; // edi
  int v10; // esi
  int v11; // eax
  char *v12; // edi
  int v13; // esi
  int v14; // eax

  dword_188FC4 = result;
  v5 = a4;
  v6 = 4 * a3;
  v7 = HIDWORD(qword_184530) - v6;
  v8 = v6 >> 2;
  do
  {
    result = (uint8_t)result;
    BYTE1(result) = result;
    LOWORD(a4) = result;
    memset32(a2, (a4 << 16) | result, v8);
    v9 = &a2[4 * v8 + v7];
    dword_188FC4 = __ROR4__(dword_188FC4, 8);
    result = dword_188FC4;
    v10 = v5 - 1;
    if ( !v10 )
      break;
    v11 = (uint8_t)dword_188FC4;
    BYTE1(v11) = dword_188FC4;
    memset32(v9, (v11 << 16) | v11, v8);
    v12 = &v9[4 * v8 + v7];
    dword_188FC4 = __ROR4__(dword_188FC4, 8);
    result = dword_188FC4;
    v13 = v10 - 1;
    if ( !v13 )
      break;
    v14 = (uint8_t)dword_188FC4;
    BYTE1(v14) = dword_188FC4;
    memset32(v12, (v14 << 16) | v14, v8);
    HIWORD(a4) = 0;
    a2 = &v12[4 * v8 + v7];
    dword_188FC4 = __ROR4__(dword_188FC4, 16);
    result = dword_188FC4;
    v5 = v13 - 1;
  }
  while ( v5 );
  return result;
}
// 184532: using guessed type int dword_184532;
// 188FC4: using guessed type int dword_188FC4;


//----- (00147723) --------------------------------------------------------
char sub_147723(int a1, _BYTE *a2, int a3, int a4)
{
  _BYTE *v4; // edi
  _BYTE *v5; // esi
  int v6; // edx
  int v8; // eax
  int v9; // ecx

  v4 = a2;
  v5 = a2;
  dword_188FBC = a4;
  v6 = HIDWORD(qword_184530) - a3;
  dword_188FC0 = a3;
  v8 = 0;
  do
  {
    v9 = dword_188FC0;
    do
    {
      LOBYTE(v8) = *v5++;
      LOBYTE(v8) = *(_BYTE *)(a1 + v8);
      *v4++ = v8;
      --v9;
    }
    while ( v9 );
    v4 += v6;
    v5 += v6;
    --dword_188FBC;
  }
  while ( dword_188FBC );
  return v8;
}
// 184532: using guessed type int dword_184532;
// 188FBC: using guessed type int dword_188FBC;
// 188FC0: using guessed type int dword_188FC0;


//----- (00147760) --------------------------------------------------------
char sub_147760(int a1, _BYTE *a2, int a3, int a4)
{
  _BYTE *v4; // edi
  _BYTE *v5; // esi
  unsigned int v6; // ebx
  unsigned int v7; // edx
  int v9; // eax
  int v10; // ecx
  _BYTE *v11; // esi
  _BYTE *v12; // edi

  v4 = a2;
  v5 = a2;
  dword_188FBC = a4;
  v6 = 4 * a3;
  v7 = HIDWORD(qword_184530) - v6;
  dword_188FC0 = v6 >> 2;
  v9 = 0;
  do
  {
    v10 = dword_188FC0;
    do
    {
      LOBYTE(v9) = *v5;
      v11 = v5 + 1;
      *v4 = *(_BYTE *)(a1 + v9);
      v12 = v4 + 1;
      LOBYTE(v9) = *v11++;
      *v12++ = *(_BYTE *)(a1 + v9);
      LOBYTE(v9) = *v11++;
      *v12++ = *(_BYTE *)(a1 + v9);
      LOBYTE(v9) = *v11;
      v5 = v11 + 1;
      LOBYTE(v9) = *(_BYTE *)(a1 + v9);
      *v12 = v9;
      v4 = v12 + 1;
      --v10;
    }
    while ( v10 );
    v4 += v7;
    v5 += v7;
    --dword_188FBC;
  }
  while ( dword_188FBC );
  return v9;
}
// 184532: using guessed type int dword_184532;
// 188FBC: using guessed type int dword_188FBC;
// 188FC0: using guessed type int dword_188FC0;


//----- (001477B4) --------------------------------------------------------
char *sub_1477B4(char *result, int a2, int a3)
{
  unsigned int v3; // ebx

  v3 = -a3;
  qmemcpy(result, &result[v3], a2 - v3);
  memset(&result[a2 - v3], 0, v3);
  return result;
}
// 1477B4: could not find valid save-restore pair for ebx
// 1477B4: could not find valid save-restore pair for edi
// 1477B4: could not find valid save-restore pair for esi


//----- (001477CF) --------------------------------------------------------
int sub_1477CF(int result, int a2, int a3)
{
  _BYTE *v3; // edi
  _BYTE *v4; // esi
  int i; // ecx
  int j; // ecx

  v3 = (_BYTE *)(a2 + result - 1);
  v4 = &v3[-a3];
  for ( i = a2 - a3; i; --i )
    *v3-- = *v4--;
  for ( j = a3; j; --j )
    *v3-- = 0;
  return result;
}
// 1477CF: could not find valid save-restore pair for edi
// 1477CF: could not find valid save-restore pair for esi


//----- (001477ED) --------------------------------------------------------
int sub_1477ED(_BYTE *a1, int a2, int a3, int a4)
{
  int v4; // ebx
  _BYTE *v5; // edi
  _BYTE *v6; // esi
  int result; // edx
  int v8; // ecx
  int v9; // ecx

  v4 = -a3;
  v5 = a1;
  v6 = a1;
  result = a2 - 1;
  v8 = a4 - v4;
  do
  {
    *v5 = *v6;
    v6 += result + 1;
    v5 += result + 1;
    --v8;
  }
  while ( v8 );
  v9 = v4;
  do
  {
    *v5 = 0;
    v5 += result + 1;
    --v9;
  }
  while ( v9 );
  return result;
}
// 1477ED: could not find valid save-restore pair for ebx
// 1477ED: could not find valid save-restore pair for edi
// 1477ED: could not find valid save-restore pair for esi


//----- (00147826) --------------------------------------------------------
int64_t sub_147826(int64_t a1, int a2, int a3)
{
  uint16_t v3; // kr00_2
  _BYTE *v4; // edi
  _BYTE *v5; // esi
  int v6; // ecx
  int v7; // edx
  int v8; // ecx
  int v10; // [esp-2Ch] [ebp-2Ch]
  int64_t v11; // [esp-20h] [ebp-20h]

  v11 = a1;
  v10 = HIDWORD(a1);
  HIDWORD(a1) = WORD2(a1);
  v3 = a3 * WORD2(a1);
  WORD2(a1) = ((uint16_t)a3 * (unsigned int)WORD2(a1)) >> 16;
  v4 = (_BYTE *)((HIDWORD(a1) << 16) + v3 - v10 + a1);
  v5 = &v4[-(uint16_t)(v10 * a2) + -65536 * (((uint16_t)v10 * (unsigned int)(uint16_t)a2) >> 16)];
  v6 = a3 - a2;
  v7 = v10 - 1;
  do
  {
    *v4 = *v5;
    v4 -= v10;
    v5 -= v10;
    --v6;
  }
  while ( v6 );
  v8 = a2;
  do
  {
    *v4 = 0;
    v4 = &v4[-v7 + 1];
    v5 -= v7;
    --v8;
  }
  while ( v8 );
  return v11;
}
// 147826: could not find valid save-restore pair for edi
// 147826: could not find valid save-restore pair for esi


//----- (0014787E) --------------------------------------------------------
_BYTE *sub_14787E(_BYTE *a1, unsigned int a2, int a3)
{
  _BYTE *v3; // esi
  _BYTE *v4; // edi
  unsigned int v5; // ecx
  char v6; // ah
  _BYTE *v8; // [esp-30h] [ebp-30h]
  _BYTE *v9; // [esp-2Ch] [ebp-2Ch]

  v3 = a1;
  v4 = &a1[a2 - 1];
  do
  {
    v5 = a2 >> 1;
    v9 = v4;
    v8 = v3;
    do
    {
      v6 = *v4;
      *v4 = *v3++;
      *(v3 - 1) = v6;
      --v4;
      --v5;
    }
    while ( v5 );
    v4 = &v9[a2];
    v3 = &v8[a2];
    --a3;
  }
  while ( a3 );
  return a1;
}
// 14787E: could not find valid save-restore pair for edi
// 14787E: could not find valid save-restore pair for esi


//----- (001478A6) --------------------------------------------------------
_BYTE *sub_1478A6(_BYTE *result, int a2, int a3, int a4)
{
  _BYTE *v4; // esi
  _BYTE *v5; // edi
  int v6; // ecx

  v4 = result;
  v5 = (_BYTE *)(a2 + a4 - 1);
  do
  {
    v6 = a2;
    do
    {
      *v5-- = *v4++;
      --v6;
    }
    while ( v6 );
    v5 += a2 + a2;
    --a3;
  }
  while ( a3 );
  return result;
}
// 1478A6: could not find valid save-restore pair for edi
// 1478A6: could not find valid save-restore pair for esi


//----- (001478C3) --------------------------------------------------------
_BYTE *sub_1478C3(_BYTE *a1, int a2, unsigned int a3)
{
  _BYTE *v3; // esi
  _BYTE *v4; // edi
  unsigned int v5; // ebx
  int v6; // ecx
  char v7; // ah
  _BYTE *v9; // [esp-30h] [ebp-30h]
  _BYTE *v10; // [esp-2Ch] [ebp-2Ch]

  v3 = a1;
  v4 = &a1[a2 * a3 - a2];
  v5 = a3 >> 1;
  do
  {
    v10 = v4;
    v9 = v3;
    v6 = a2;
    do
    {
      v7 = *v4;
      *v4++ = *v3++;
      *(v3 - 1) = v7;
      --v6;
    }
    while ( v6 );
    v3 = &v9[a2];
    v4 = &v10[-a2];
    --v5;
  }
  while ( v5 );
  return a1;
}
// 1478C3: could not find valid save-restore pair for ebx
// 1478C3: could not find valid save-restore pair for edi
// 1478C3: could not find valid save-restore pair for esi


//----- (001478EF) --------------------------------------------------------
int sub_1478EF(int result, unsigned int a2, int a3, char *a4)
{
  char *v4; // esi
  char *v6; // edi
  char *v7; // esi
  unsigned int v8; // ecx

  v4 = (char *)(a2 * a3 - a2 + result);
  do
  {
    qmemcpy(a4, v4, 4 * (a2 >> 2));
    v7 = &v4[4 * (a2 >> 2)];
    v6 = &a4[4 * (a2 >> 2)];
    v8 = a2 & 3;
    qmemcpy(v6, v7, v8);
    a4 = &v6[v8];
    v4 = &v7[(int)(v8 - a2 - a2)];   /* 147910 sub esi, edx (x2) */
    --a3;
  }
  while ( a3 );
  return result;
}
// 1478EF: could not find valid save-restore pair for ebx
// 1478EF: could not find valid save-restore pair for edi
// 1478EF: could not find valid save-restore pair for esi


//----- (0014791B) --------------------------------------------------------
char *sub_14791B(char *result, unsigned int a2, int a3, char *a4)
{
  char *v5; // esi

  v5 = result;
  do
  {
    qmemcpy(a4, v5, a2);
    a4 += a2;
    v5 += HIDWORD(qword_184530);
    --a3;
  }
  while ( a3 );
  return result;
}
// 14791B: could not find valid save-restore pair for edi
// 14791B: could not find valid save-restore pair for esi
// 184532: using guessed type int dword_184532;


//----- (00147935) --------------------------------------------------------
unsigned int sub_147935(int a1, int a2, int a3, int a4, int a5, unsigned int a6, int a7, int a8)
{
  int v9; // edx
  int v10; // eax
  _BYTE *v11; // esi
  _BYTE *v12; // edi
  unsigned int v13; // edx
  int v14; // ecx
  unsigned int v15; // ebx
  unsigned int result; // eax
  int v17; // ecx
  _BYTE *v18; // [esp-4h] [ebp-Ch]

  dword_188FE0 = a2;
  dword_188FE4 = a3;
  LOWORD(a2) = (a6 * (unsigned int)(uint16_t)a5) >> 16;
  v9 = a2 << 16;
  v10 = v9 + (uint16_t)(a6 * a5) - 1;
  v11 = (_BYTE *)(v10 + a1);
  word_188FC8 = 0x6400u / (uint16_t)dword_188FE0;
  LOWORD(v10) = 0x6400u / (uint16_t)a3;
  dword_188FD8 = v10;
  LOWORD(v9) = ((uint16_t)a8 * (unsigned int)(uint16_t)a7) >> 16;
  v12 = (_BYTE *)((v9 << 16) + (uint16_t)(a8 * a7) - 1 + a4);
  word_188FCE = a7;
  dword_188FD4 = 0;
  v13 = 0x6400u / (uint16_t)dword_188FE0;
  do
  {
    v18 = v11;
    v14 = a7;
    v15 = 0;
    do
    {
      *v12-- = *v11;
      v15 += v13;
      result = v15 >> 8;
      v11 -= v15 >> 8;
      v15 = (uint8_t)v15;
      --v14;
    }
    while ( v14 );
    v11 = v18;
    v17 = dword_188FD8 + dword_188FD4;
    if ( (uint16_t)(dword_188FD8 + dword_188FD4) >> 8 )
    {
      v11 = &v18[-a5];
      BYTE1(v17) = 0;
    }
    dword_188FD4 = v17;
    --a8;
  }
  while ( a8 );
  return result;
}
// 188FC8: using guessed type int16_t word_188FC8;
// 188FCE: using guessed type int16_t word_188FCE;
// 188FD4: using guessed type int dword_188FD4;
// 188FD8: using guessed type int dword_188FD8;
// 188FE0: using guessed type int dword_188FE0;
// 188FE4: using guessed type int dword_188FE4;


//----- (00147A12) --------------------------------------------------------
int16_t sub_147A12(int a1, int a2, int a3, _BYTE *a4, int a5, int a6, int a7, int a8)
{
  _BYTE *v8; // esi
  unsigned int v10; // edx
  int v11; // ecx
  unsigned int v12; // ebx
  int v13; // ecx
  int v14 = 0; // eax
  _BYTE *v16; // [esp-4h] [ebp-Ch]

  v8 = (_BYTE *)a1;
  dword_188FE0 = a2;
  dword_188FE4 = a3;
  word_188FC8 = 0x6400u / (uint16_t)a2;
  LOWORD(a1) = 0x6400u / (uint16_t)a3;
  dword_188FD8 = a1;
  word_188FCE = a7;
  dword_188FD4 = 0;
  v10 = 0x6400u / (uint16_t)a2;
  do
  {
    v16 = v8;
    v11 = a7;
    v12 = 0;
    do
    {
      *a4++ = *v8;
      v12 += v10;
      v8 += v12 >> 8;
      v12 = (uint8_t)v12;
      --v11;
    }
    while ( v11 );
    v13 = dword_188FD8 + dword_188FD4;
    HIWORD(v14) = HIWORD(a5);
    LOWORD(v14) = (uint8_t)((uint16_t)(dword_188FD8 + dword_188FD4) >> 8) * (uint8_t)a5;
    v8 = &v16[v14];
    BYTE1(v13) = 0;
    dword_188FD4 = v13;
    --a8;
  }
  while ( a8 );
  return v14;
}
// 188FC8: using guessed type int16_t word_188FC8;
// 188FCE: using guessed type int16_t word_188FCE;
// 188FD4: using guessed type int dword_188FD4;
// 188FD8: using guessed type int dword_188FD8;
// 188FE0: using guessed type int dword_188FE0;
// 188FE4: using guessed type int dword_188FE4;


//----- (00147ABC) --------------------------------------------------------
int sub_147ABC(int *a1, int a2, int *a3, unsigned int a4, unsigned int a5)
{
  int v7; // eax
  unsigned int v8; // eax
  unsigned int v9; // ecx
  int v10; // ebx
  int v11; // eax
  int v12; // edx
  int v13; // eax
  int v14; // edx
  int v15; // eax
  int v16; // edx
  int v17; // eax
  int result; // eax
  _BOOL1 v19; // tt
  _BOOL1 v20; // zf

  dword_188FDC = a2;
  v7 = ((uint16_t)Random_1247A0(0x3E8u) - 1) & 0xFFFE;
  dword_188FF0 = v7;
  LOWORD(a2) = ((uint16_t)a4 * (unsigned int)a5) >> 16;
  LOWORD(v7) = a4 * a5;
  v8 = (a2 << 16) + v7;
  v9 = v8 >> 2;
  if ( (v8 & 3) != 0 )
    ++v9;
  dword_188FE8 = a4 >> 2;
  dword_188FEC = a4 >> 2;
  v10 = dword_188FF0 & 0xFE;
  do
  {
    v11 = *a1++;
    v12 = *(int *)((char *)&dword_189024 + v10);
    v10 = (uint8_t)(v10 + 4);
    if ( (uint8_t)v12 < (uint8_t)dword_188FDC )
      LOBYTE(v11) = 0;
    v13 = __ROR4__(v11, 8);
    v14 = __ROR4__(v12, 8);
    if ( (uint8_t)v14 < (uint8_t)dword_188FDC )
      LOBYTE(v13) = 0;
    v15 = __ROR4__(v13, 8);
    v16 = __ROR4__(v14, 8);
    if ( (uint8_t)v16 < (uint8_t)dword_188FDC )
      LOBYTE(v15) = 0;
    v17 = __ROR4__(v15, 8);
    if ( (uint8_t)__ROR4__(v16, 8) < (uint8_t)dword_188FDC )
      LOBYTE(v17) = 0;
    v19 = __CFSHR__(v17, 8);
    result = __ROR4__(v17, 8);
    *a3++ = result;
    v20 = dword_188FEC-- == 1;
    if ( v19 || v20 )
    {
      dword_188FEC = dword_188FE8;
      result = v9 * v9;
      v10 = ((_BYTE)v9 * (_BYTE)v9 + (_BYTE)v10) & 0xFE;
    }
    --v9;
  }
  while ( v9 );
  return result;
}
// 188FDC: using guessed type int dword_188FDC;
// 188FE8: using guessed type int dword_188FE8;
// 188FEC: using guessed type int dword_188FEC;
// 188FF0: using guessed type int dword_188FF0;
// 189024: using guessed type int dword_189024;


//----- (00147B89) --------------------------------------------------------
char sub_147B89(char *a1, int a2, _BYTE *a3, int a4)
{
  char *v4; // esi
  _BYTE *v5; // edi
  int v6; // ecx
  int v7; // edx
  char v8; // ah
  int16_t v9; // bx
  char v10; // al
  _BYTE *v11; // edi
  char *v12; // esi
  int v13; // ecx
  char v14; // ah
  int16_t v15; // bx
  char result; // al
  _BYTE *v17; // esi

  v4 = a1;
  v5 = a3;
  dword_188FF4 = a2;
  dword_188FF8 = a4 * a4;
  dword_188FFC = 0;
  v6 = a4 * a4;
  v7 = a4;
  v8 = dword_188FF4;
  v9 = 0;
  do
  {
    v10 = *v4++;
    if ( !v10 || v10 == v8 )
    {
      if ( (_BYTE)v9 )
        *v5 = v8;
      v9 = 256;
    }
    else
    {
      if ( HIBYTE(v9) )
        *(v5 - 1) = v8;
      v9 = 1;
    }
    ++v5;
    if ( !--v7 )
    {
      v7 = a4;
      v9 = 0;
    }
    --v6;
  }
  while ( v6 );
  v11 = a3;
  v12 = a1;
  dword_188FF8 = a4 * a4;
  dword_189000 = (int)&a1[a4 * a4];
  v13 = a4 * a4;
  v14 = dword_188FF4;
  v15 = 0;
  do
  {
    result = *v12;
    v17 = v12 + 1;
    if ( !result || result == v14 )
    {
      if ( (_BYTE)v15 )
        *v11 = v14;
      v15 = 256;
    }
    else
    {
      if ( HIBYTE(v15) )
        v11[-a4] = v14;
      v15 = 1;
    }
    v12 = &v17[a4 - 1];
    v11 += a4;
    if ( (int)&v12[-dword_189000] >= 0 )
    {
      v12 = &v12[-dword_188FF8 + 1];
      v11 = &v11[-dword_188FF8 + 1];
      v15 = 0;
    }
    --v13;
  }
  while ( v13 );
  return result;
}
// 188FF4: using guessed type int dword_188FF4;
// 188FF8: using guessed type int dword_188FF8;
// 188FFC: using guessed type int dword_188FFC;
// 189000: using guessed type int dword_189000;


//----- (00147C6A) --------------------------------------------------------
uint8_t sub_147C6A(uint8_t *a1, int a2, _BYTE *a3, int a4)
{
  uint8_t *v4; // esi
  _BYTE *v5; // edi
  int v6; // ecx
  int v7; // edx
  char v8; // ah
  int16_t v9; // bx
  uint8_t v10; // al
  _BYTE *v11; // edi
  uint8_t *v12; // esi
  int v13; // ecx
  char v14; // ah
  int16_t v15; // bx
  uint8_t result; // al
  _BYTE *v17; // esi

  v4 = a1;
  v5 = a3;
  dword_188FF4 = a2;
  dword_188FF8 = a4 * a4;
  dword_188FFC = 0;
  v6 = a4 * a4;
  v7 = a4;
  v8 = dword_188FF4;
  v9 = 0;
  do
  {
    v10 = *v4++;
    if ( !v10 || v10 == v8 || v10 >= 0xF0u )
    {
      if ( (_BYTE)v9 )
        *v5 = v8;
      v9 = 256;
    }
    else
    {
      if ( HIBYTE(v9) )
        *(v5 - 1) = v8;
      v9 = 1;
    }
    ++v5;
    if ( !--v7 )
    {
      v7 = a4;
      v9 = 0;
    }
    --v6;
  }
  while ( v6 );
  v11 = a3;
  v12 = a1;
  dword_188FF8 = a4 * a4;
  dword_189000 = (int)&a1[a4 * a4];
  v13 = a4 * a4;
  v14 = dword_188FF4;
  v15 = 0;
  do
  {
    result = *v12;
    v17 = v12 + 1;
    if ( !result || result == v14 || result >= 0xF0u )
    {
      if ( (_BYTE)v15 )
        *v11 = v14;
      v15 = 256;
    }
    else
    {
      if ( HIBYTE(v15) )
        v11[-a4] = v14;
      v15 = 1;
    }
    v12 = &v17[a4 - 1];
    v11 += a4;
    if ( (int)&v12[-dword_189000] >= 0 )
    {
      v12 = &v12[-dword_188FF8 + 1];
      v11 = &v11[-dword_188FF8 + 1];
      v15 = 0;
    }
    --v13;
  }
  while ( v13 );
  return result;
}
// 188FF4: using guessed type int dword_188FF4;
// 188FF8: using guessed type int dword_188FF8;
// 188FFC: using guessed type int dword_188FFC;
// 189000: using guessed type int dword_189000;


//----- (00147D53) --------------------------------------------------------
char sub_147D53(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6, int a7)
{
  int v9; // ebx
  char v10; // ah
  int v11; // ecx
  unsigned int v12; // edx
  char result; // al

  dword_188FF4 = a2;
  dword_189004 = a3;
  dword_188FF8 = a6 * a5;
  v9 = dword_189004;
  v10 = a2;
  v11 = a6 * a5;
  v12 = a7 & 0xFFFF0707;
  do
  {
    result = *a1++;
    if ( result == v10 )
    {
      result = BYTE1(v12);
      BYTE1(v12) = 0;
      *a4 = *(_BYTE *)(v9 + v12);
      BYTE1(v12) = result;
    }
    ++a4;
    LOBYTE(v12) = BYTE1(v12) + v12;
    ++BYTE1(v12);
    LOWORD(v12) = v12 & 0x707;
    --v11;
  }
  while ( v11 );
  return result;
}
// 188FF4: using guessed type int dword_188FF4;
// 188FF8: using guessed type int dword_188FF8;
// 189004: using guessed type int dword_189004;


//----- (00147DB0) --------------------------------------------------------
int sub_147DB0(_BYTE *a1, int a2, int a3, int a4)
{
  int result; // eax
  int v6; // edx
  _BYTE *v7; // edi
  int v8; // ecx

  result = a3 * a4;
  dword_188FF8 = a3 * a4;
  v6 = a4;
  v7 = (_BYTE *)(a3 + a2 - 1);
  do
  {
    v8 = a3;
    do
    {
      *v7 = *a1++;
      v7 += a3;
      --v8;
    }
    while ( v8 );
    v7 = &v7[-dword_188FF8 - 1];
    --v6;
  }
  while ( v6 );
  return result;
}
// 188FF8: using guessed type int dword_188FF8;


//----- (00147DE7) --------------------------------------------------------
int sub_147DE7(_BYTE *a1, int a2, int a3, int a4)
{
  int result; // eax
  _BYTE *v6; // edi
  int v7; // edx
  int v8; // ecx

  result = a3 * a4;
  dword_188FF8 = a3 * a4;
  v6 = (_BYTE *)(a3 * a4 + a2 - a3);
  v7 = a4;
  do
  {
    v8 = a3;
    do
    {
      *v6 = *a1++;
      v6 -= a3;
      --v8;
    }
    while ( v8 );
    v6 += dword_188FF8 + 1;
    --v7;
  }
  while ( v7 );
  return result;
}
// 188FF8: using guessed type int dword_188FF8;


//----- (00147E23) --------------------------------------------------------
char sub_147E23(char *a1, int a2, _BYTE *a3, int a4, int a5)
{
  int v7; // ecx
  int v9; // edx
  char result; // al

  dword_189004 = a2;
  dword_188FF8 = a4 * a5;
  v7 = a4 * a5;
  v9 = 0;
  do
  {
    result = *a1++;
    if ( result )
    {
      LOBYTE(v9) = result;
      result = *(_BYTE *)(a2 + v9);
    }
    *a3++ = result;
    --v7;
  }
  while ( v7 );
  return result;
}
// 188FF8: using guessed type int dword_188FF8;
// 189004: using guessed type int dword_189004;


//----- (00147E61) --------------------------------------------------------
char sub_147E61(char *a1, int a2, int a3, int a4, int a5)
{
  char *v5; // esi
  char *v6; // edi
  int v8; // edx
  int v9; // ecx
  char v10; // al
  char result; // al

  v5 = a1;
  v6 = a1;
  dword_188FD8 = a3;
  dword_189004 = a2;
  dword_189008 = a4;
  v8 = 0;
  do
  {
    v9 = dword_189008;
    do
    {
      v10 = *v5++;
      LOBYTE(v8) = v10;
      result = *(_BYTE *)(a2 + v8);
      *v6++ = result;
      --v9;
    }
    while ( v9 );
    --a5;
  }
  while ( a5 );
  return result;
}
// 188FD8: using guessed type int dword_188FD8;
// 189004: using guessed type int dword_189004;
// 189008: using guessed type int dword_189008;


//----- (00147E9F) --------------------------------------------------------
int64_t sub_147E9F(int a1, int a2, int a3, int a4, int a5, int a6)
{
  uint32_t v6; // ecx
  uint8_t *v7; // esi
  uint8_t *v8; // edi
  uint32_t v9; // ebx
  int32_t v10; // edx
  uint8_t v11; // al
  uint8_t v12; // ah

  /* wave 182: rewritten from the asm - edx is a signed offset (`neg edx`,
     `[esi+edx-1]`); as an unsigned 32-bit index it jumped 4 GB on x64 */
  dword_188FDC = a3;
  dword_18900C = a2;
  dword_188FF0 = (uint8_t)(Random_1247A0(0x3E8u) - 1);
  v6 = (uint32_t)a5 * (uint32_t)a6 - 2 * dword_18900C - 2;
  v7 = (uint8_t *)(intptr_t)(a1 + dword_18900C + 1);
  v8 = (uint8_t *)(intptr_t)(a4 + dword_18900C + 1);
  v9 = dword_188FF0;
  v12 = (uint8_t)dword_188FDC;
  do
  {
    v11 = *v7++;
    v10 = *((uint8_t *)&dword_189024 + v9);
    if ( (uint8_t)v10 < v12 )
    {
      v10 &= dword_18900C;
      v10 = (v10 & ~0xFF) | (uint8_t)(v10 + 1);   /* 0x147F12 inc dl */
      if ( dword_189010 )
        v10 = -v10;
      *v8 = v7[v10 - 1];
      v8[v10] = v11;
      dword_189010 = ~dword_189010;
    }
    v9 = (v9 + 1) & 0xFF;
    ++v8;
  }
  while ( --v6 );
  return v11;
}
// 188FDC: using guessed type int dword_188FDC;
// 188FF0: using guessed type int dword_188FF0;
// 18900C: using guessed type int dword_18900C;
// 189010: using guessed type int dword_189010;
// 189024: using guessed type int dword_189024;


//----- (00147F3E) --------------------------------------------------------
char sub_147F3E(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6)
{
  int v9; // edx
  int v10; // ecx
  char result; // al

  dword_189014 = a2;
  dword_189018 = a3;
  v9 = dword_189018;
  do
  {
    v10 = a5;
    do
    {
      result = *a1++;
      if ( result )
      {
        result = 0;
        *a4 = 0;
      }
      ++a4;
      --v10;
    }
    while ( v10 );
    a1 += a2;
    a4 += v9;
    --a6;
  }
  while ( a6 );
  return result;
}
// 189014: using guessed type int dword_189014;
// 189018: using guessed type int dword_189018;


//----- (00147F7B) --------------------------------------------------------
char sub_147F7B(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6)
{
  int v9; // edx
  int v10; // ecx
  char result; // al

  dword_189014 = a2;
  dword_189018 = a3;
  v9 = dword_189018;
  do
  {
    v10 = a5;
    do
    {
      result = *a1++;
      if ( result )
      {
        if ( *a4 )
        {
          result = *(_BYTE *)(dword_1845E8 + (uint8_t)*a4 + ((uint8_t)(result - dword_1BC358) << 8));
          *a4 = result;
        }
      }
      ++a4;
      --v10;
    }
    while ( v10 );
    a1 += a2;
    a4 += v9;
    --a6;
  }
  while ( a6 );
  return result;
}
// 1845E8: using guessed type int dword_1845E8;
// 189014: using guessed type int dword_189014;
// 189018: using guessed type int dword_189018;
// 1BC358: using guessed type int dword_1BC358;


//----- (00147FDF) --------------------------------------------------------
char sub_147FDF(char *a1, int a2, int a3, _BYTE *a4, int a5, int a6)
{
  int v9; // edx
  int v10; // ecx
  char result; // al

  dword_189014 = a2;
  dword_189018 = a3;
  v9 = dword_189018;
  do
  {
    v10 = a5;
    do
    {
      result = *a1++;
      if ( !result )
      {
        result = 0;
        *a4 = 0;
      }
      ++a4;
      --v10;
    }
    while ( v10 );
    a1 += a2;
    a4 += v9;
    --a6;
  }
  while ( a6 );
  return result;
}
// 189014: using guessed type int dword_189014;
// 189018: using guessed type int dword_189018;


