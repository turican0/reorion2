#include <stdarg.h>
#include "orion_common.h"

/* Windows detection, LBX cache (0x127880 - 0x1286BB) */

//----- (00127880) --------------------------------------------------------
int DetectWindows_127880()
{
  /* asm: int     2Fh; - Multiplex - MS WINDOWS - MS Windows 3.1 - IDENTIFY WINDOWS VERSION AND TYPE - DOS/BIOS level, not needed in the port (wave 184) */;
  return 0;
}


//----- (001278A3) --------------------------------------------------------
int sub_1278A3()
{
  int i; // [esp+4h] [ebp-Ch]
  int j; // [esp+8h] [ebp-8h]

  for ( i = 0; i < 50; ++i )
  {
    for ( j = 0; j < 410; ++j )
      *(_DWORD *)(11 * j + 4530 * i + dword_1BC28C + 19) = 0;
  }
  dword_184580 = 0;
  return 1;
}
// 184580: using guessed type int dword_184580;
// 1BC28C: using guessed type int dword_1BC28C;


//----- (00127969) --------------------------------------------------------
int sub_127969()
{
  int result; // eax

  if ( dword_1BC280 )
  {
    nfree(dword_1BC280);
    result = nfree(dword_1BC28C);
    dword_1BC280 = 0;
  }
  return result;
}
// 13CAF6: using guessed type int nfree(_DWORD);
// 1BC280: using guessed type int dword_1BC280;
// 1BC28C: using guessed type int dword_1BC28C;


//----- (001279AF) --------------------------------------------------------
_DWORD *sub_1279AF(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-1Ch]
  _DWORD *v4; // [esp+4h] [ebp-18h]
  int v5; // [esp+Ch] [ebp-10h]
  int i; // [esp+10h] [ebp-Ch]
  int j; // [esp+14h] [ebp-8h]

  if ( a1 - 226488 <= 0 )
    ExitWithMessage_126487(aNotEnoughSpace, a2);
  v3 = a1 - 226500;
  v5 = a1 - 226500;
  if ( ((a1 - 226500) & 3) != 0 )
    v5 = 4 * (v3 >> 2) + 4;
  v4 = PoolRawAlloc_110DFE(v5 + 12);
  if ( !v4 )
    PoolAllocAbort_110EC3(v3);       // noreturn - dale se nepokracuje
  *v4 = 0;
  v4[1] = v3;
  v4[2] = 0;
  // POZOR: dword_1BC28C drzi adresu jako int (viz pouziti nize v teto
  // funkci) - stejny predexistujici vzorec jako u dword_1BC280/1BC284/
  // 1BC288 tady i jinde v souboru; mimo rozsah teto opravy.
  dword_1BC28C = (int)(intptr_t)PoolRawAlloc_110DFE(226500);
  if ( !dword_1BC28C )
    PoolAllocAbort_110EC3(226500);  // noreturn
  word_1BC290 = 0;
  for ( i = 0; i < 50; ++i )
  {
    for ( j = 0; j < 410; ++j )
    {
      *(_BYTE *)(11 * j + 4530 * i + dword_1BC28C + 16) = 0;
      *(_DWORD *)(11 * j + dword_1BC28C + 4530 * i + 19) = 0;
      *(_WORD *)(4530 * i + dword_1BC28C + 11 * j + 17) = 0;
    }
    *(_DWORD *)(dword_1BC28C + 4530 * i + 4526) = 0;
  }
  dword_1BC280 = (int)v4;
  dword_1BC288 = (int)(v4 + 3);
  dword_1BC284 = v3;
  return v4 + 3;
}
// 1BC280: using guessed type int dword_1BC280;
// 1BC284: using guessed type int dword_1BC284;
// 1BC288: using guessed type int dword_1BC288;
// 1BC28C: using guessed type int dword_1BC28C;
// 1BC290: using guessed type int16_t word_1BC290;


//----- (00127C27) --------------------------------------------------------
int LbxCacheLoad_127C27(int a1, int a2, int a3)
{
  int v3; // edx
  int v6; // [esp+4h] [ebp-1Ch]
  int i; // [esp+Ch] [ebp-14h]
  int j; // [esp+Ch] [ebp-14h]
  uint8_t v10; // [esp+18h] [ebp-8h]
  char v11; // [esp+1Ch] [ebp-4h]

  v6 = a2;
  if ( a3 != dword_1BC288 )
    ExitWithMessage_126487(aErrorCacheCorr, a2);
  if ( *(_DWORD *)(a3 - 12 + 4) != dword_1BC284 )
    ExitWithMessage_126487(aErrorCacheCorr, a2);
  v11 = 0;
  // PORT (vlna 59): pocet polozek cache se cetl vyrazem
  // `*(int *)((char *)&dword_1BC28C + 2) >> 16`, coz je znamenkove rozsirene
  // 16bitove slovo na adrese dword_1BC28C+4, tedy `word_1BC290` (asm
  // LbxCacheLoad_127C27: `mov eax, dword_1B428C+2 / sar eax, 10h`). V originale ty dva
  // globaly lezi za sebou, v portu je `dword_1BC28C` samostatny int, takze se
  // cetla SMETI za nim -> mez smycky vysla obrovska a `stricmp` sahlo mimo
  // pamet (pad pri MULTI PLAYER). `word_1BC290` se pritom spravne nuluje
  // i inkrementuje, jen ho do ted NIKDO NECETL. Opraveno na vsech 19 mistech
  // v tomhle souboru. Stejna trida jako 37 oprav ve vlne 55.
  for ( i = 0; (int16_t)word_1BC290 > i; ++i )
  {
    a2 = 4530 * i + dword_1BC28C;
    if ( !stricmp(a1, a2) )
    {
      v11 = 1;
      v10 = i;
      break;
    }
  }
  if ( v11 == 1 )
  {
    for ( j = 0; j < *(_DWORD *)(4530 * v10 + dword_1BC28C + 4526); ++j )
    {
      if ( *(int *)(4530 * v10 + dword_1BC28C + 11 * j + 15) >> 16 == v6 )
      {
        if ( *(_BYTE *)(4530 * v10 + dword_1BC28C + 11 * j + 16) == 1 )
        {
          *(_DWORD *)(dword_1BC28C + 4530 * v10 + 11 * j + 19) = ++dword_184580;
        }
        else
        {
          *(_DWORD *)(11 * j + 4530 * v10 + dword_1BC28C + 19) = ++dword_184580;
          *(_DWORD *)(11 * j + 4530 * v10 + dword_1BC28C + 23) = sub_12816C(a1, v6, a3, (int *)2);
          *(_BYTE *)(4530 * v10 + dword_1BC28C + 11 * j + 16) = 1;
        }
        return *(_DWORD *)(4530 * v10 + dword_1BC28C + 11 * j + 23);
      }
    }
    v3 = 4530 * v10;
    if ( *(_DWORD *)(v3 + dword_1BC28C + 4526) + 1 >= 410 )
      ExitWithMessage_126487(aMaxBufferSegsW, v3);
    ++dword_184580;
    *(_WORD *)(4530 * v10 + dword_1BC28C + 11 * *(_DWORD *)(4530 * v10 + dword_1BC28C + 4526) + 17) = v6;
    *(_DWORD *)(11 * *(_DWORD *)(dword_1BC28C + 4530 * v10 + 4526) + dword_1BC28C + 4530 * v10 + 19) = dword_184580;
    *(_DWORD *)(4530 * v10 + dword_1BC28C + 11 * *(_DWORD *)(dword_1BC28C + 4530 * v10 + 4526) + 23) = sub_12816C(a1, v6, a3, (int *)2);
    *(_BYTE *)(11 * *(_DWORD *)(4530 * v10 + dword_1BC28C + 4526) + dword_1BC28C + 4530 * v10 + 16) = 1;
    return *(_DWORD *)(11 * (*(_DWORD *)(dword_1BC28C + 4530 * v10 + 4526))++ + dword_1BC28C + 4530 * v10 + 23);
  }
  else
  {
    if ( ((int16_t)word_1BC290) + 1 >= 50 )
      ExitWithMessage_126487(aMaxFileBufferC, a2);
    ++dword_184580;
    strcpy(4530 * ((int16_t)word_1BC290) + dword_1BC28C, a1);
    *(_DWORD *)(dword_1BC28C + 4530 * ((int16_t)word_1BC290) + 4526) = 0;
    *(_WORD *)(4530 * ((int16_t)word_1BC290)
             + dword_1BC28C
             + 11 * *(_DWORD *)(dword_1BC28C + 4530 * ((int16_t)word_1BC290) + 4526)
             + 17) = v6;
    *(_DWORD *)(4530 * ((int16_t)word_1BC290)
              + dword_1BC28C
              + 11 * *(_DWORD *)(dword_1BC28C + 4530 * ((int16_t)word_1BC290) + 4526)
              + 19) = dword_184580;
    *(_DWORD *)(11 * *(_DWORD *)(dword_1BC28C + 4530 * ((int16_t)word_1BC290) + 4526)
              + 4530 * ((int16_t)word_1BC290)
              + dword_1BC28C
              + 23) = sub_12816C(a1, v6, a3, (int *)2);
    *(_BYTE *)(11 * (*(_DWORD *)(dword_1BC28C + 4530 * ((int16_t)word_1BC290) + 4526))++
             + dword_1BC28C
             + 4530 * ((int16_t)word_1BC290)
             + 16) = 1;
    ++word_1BC290;
    return *(_DWORD *)(11
                     * (*(_DWORD *)(4530 * (((int16_t)word_1BC290) - 1) + dword_1BC28C + 4526) - 1)
                     + dword_1BC28C
                     + 4530 * (((int16_t)word_1BC290) - 1)
                     + 23);
  }
}
// 127CDE: v10 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184580: using guessed type int dword_184580;
// 1BC284: using guessed type int dword_1BC284;
// 1BC288: using guessed type int dword_1BC288;
// 1BC28C: using guessed type int dword_1BC28C;
// 1BC290: using guessed type int16_t word_1BC290;


//----- (0012816C) --------------------------------------------------------
_DWORD *sub_12816C_131(int a1, int a2, int a3, int *a4)
{
  _BYTE v5[60]; // [esp+0h] [ebp-8Ch] BYREF
  int v6; // [esp+3Ch] [ebp-50h]
  int v7; // [esp+40h] [ebp-4Ch]
  int *v8; // [esp+44h] [ebp-48h]
  int v9; // [esp+48h] [ebp-44h]
  int v10; // [esp+4Ch] [ebp-40h]
  int v11; // [esp+50h] [ebp-3Ch]
  int v12; // [esp+54h] [ebp-38h]
  _DWORD *v13; // [esp+58h] [ebp-34h]
  int v14; // [esp+5Ch] [ebp-30h]
  int v15; // [esp+60h] [ebp-2Ch] BYREF
  int v16; // [esp+64h] [ebp-28h] BYREF
  int v17; // [esp+68h] [ebp-24h] BYREF
  int v18; // [esp+6Ch] [ebp-20h] BYREF
  int v19; // [esp+70h] [ebp-1Ch]
  unsigned int v20; // [esp+74h] [ebp-18h]
  int i; // [esp+78h] [ebp-14h]
  int j; // [esp+7Ch] [ebp-10h]
  int v23; // [esp+80h] [ebp-Ch]
  int *v24; // [esp+84h] [ebp-8h]

  v6 = a1;
  v12 = a2;
  v7 = a3;
  v8 = a4;
  if ( a2 < 0 )
    LbxError_1273DC(v6, 4u, v12, (int)a4);
  if ( !dword_184576 || stricmp(v6, LBX_LAST_NAME) )
  {
    if ( dword_184576 )
      fclose(dword_1BC26C);
    strcpy(LBX_LAST_NAME,v6);
    dword_1BC26C = fopen(v6, aRb_4);
    if ( !dword_1BC26C )
    {
      if ( !byte_184544[0] )
        LbxError_1273DC(v6, 1u, v12, (int)a4);
      strcpy(v5, byte_184544);
      strcat(v5, LBX_LAST_NAME);
      dword_1BC26C = fopen(v5, aRb_4);
      if ( !dword_1BC26C )
        LbxError_1273DC(v6, 1u, v12, (int)a4);
    }
    a4 = (int *)dword_1BC26C;
    fread(&unk_1BBA6C, 2048, 1, dword_1BC26C);
    if ( (uint16_t)word_1BBA6E != 65197 )
      LbxError_1273DC(v6, 7u, v12, (int)a4);
    dword_184576 = 1;
  }
  if ( (int)unk_1BBA6A >> 16 <= v12 )
    LbxError_1273DC(v6, 8u, v12, (int)a4);
  v9 = dword_1BBA74[v12];
  v10 = dword_1BBA78[v12];
  v11 = v10 - v9;
  fseek(dword_1BC26C, v9, SEEK_SET);
  v13 = 0;
  v14 = 0;
  v24 = (int *)(v7 - 12);
  v13 = TryAllocateNextBlock_1111D6(v7, v11);
  while ( !v13 && *v24 > 0 )
  {
    v13 = TryAllocateNextBlock_1111D6(v7, v11);
    if ( !v13 )
    {
      ++v14;
      sub_1286BB(&v15, &v16);
      a4 = &v18;
      sub_12857C(v15, v16, &v17, &v18, v7);
      v24 = (int *)(v7 - 12);
      v23 = v7;
      v23 = *(_DWORD *)(v7 - 12) + v7;
      if ( v17 == 1000 )
        v19 = v23 - *(_DWORD *)(11 * v16 + dword_1BC28C + 4530 * v15 + 23);
      else
        v19 = *(_DWORD *)(4530 * v17 + dword_1BC28C + 11 * v18 + 23)
            - *(_DWORD *)(dword_1BC28C + 4530 * v15 + 11 * v16 + 23);
      if ( v17 == 1000 )
        v20 = 0;
      else
        v20 = v23 - *(_DWORD *)(11 * v18 + dword_1BC28C + 4530 * v17 + 23);
      if ( v17 != 1000 )
      {
        a4 = (int *)(dword_1BC28C + 4530 * v15);
        MemCopy_12779E(((_BYTE *)(uintptr_t)*(uint32_t *)((char *)a4 + 11 * v16 + 23)), ((_BYTE *)(uintptr_t)*(uint32_t *)(4530 * v17 + dword_1BC28C + 11 * v18 + 23)), v20);
        for ( i = 0; (int16_t)word_1BC290 > i; ++i )
        {
          for ( j = 0; j < *(_DWORD *)(dword_1BC28C + 4530 * i + 4526); ++j )
          {
            if ( *(_BYTE *)(4530 * i + dword_1BC28C + 11 * j + 16) == 1
              && *(_DWORD *)(dword_1BC28C + 4530 * v15 + 11 * v16 + 23) < *(_DWORD *)(dword_1BC28C
                                                                                    + 4530 * i
                                                                                    + 11 * j
                                                                                    + 23) )
            {
              *(_DWORD *)(11 * j + dword_1BC28C + 4530 * i + 23) -= v19;
            }
          }
        }
      }
      *(_BYTE *)(4530 * v15 + dword_1BC28C + 11 * v16 + 16) = 0;
      *v24 -= v19;
    }
  }
  if ( !v13 )
    LbxError_1273DC(v6, 5u, v12, (int)a4);
  fread(v13, v11, 1, dword_1BC26C);
  return v13;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184576: using guessed type int dword_184576;
// 1BBA6E: using guessed type int16_t word_1BBA6E;
// 1BBA74: using guessed type int dword_1BBA74[];
// 1BBA78: using guessed type int dword_1BBA78[509];
// 1BC26C: using guessed type int dword_1BC26C;
// 1BC28C: using guessed type int dword_1BC28C;


//----- (0012857C) --------------------------------------------------------
int sub_12857C(int a1, int a2, int *a3, _DWORD *a4, int a5)
{
  int result; // eax
  int i; // [esp+10h] [ebp-10h]
  int j; // [esp+14h] [ebp-Ch]
  int v9; // [esp+18h] [ebp-8h]

  v9 = *(_DWORD *)(a5 - 12) + a5;
  *a3 = 1000;
  for ( i = 0; ; ++i )
  {
    result = (int16_t)word_1BC290;
    if ( (int16_t)word_1BC290 <= i )
      break;
    for ( j = 0; j < *(_DWORD *)(dword_1BC28C + 4530 * i + 4526); ++j )
    {
      if ( *(_BYTE *)(4530 * i + dword_1BC28C + 11 * j + 16) == 1
        && *(_DWORD *)(dword_1BC28C + 4530 * a1 + 11 * a2 + 23) < *(_DWORD *)(dword_1BC28C + 4530 * i + 11 * j + 23)
        && *(_DWORD *)(11 * j + 4530 * i + dword_1BC28C + 23) < v9 )
      {
        v9 = *(_DWORD *)(4530 * i + dword_1BC28C + 11 * j + 23);
        *a3 = i;
        *a4 = j;
      }
    }
  }
  return result;
}
// 1BC28C: using guessed type int dword_1BC28C;


//----- (001286BB) --------------------------------------------------------
int sub_1286BB(int *a1, _DWORD *a2)
{
  int result; // eax
  int i; // [esp+8h] [ebp-10h]
  int j; // [esp+Ch] [ebp-Ch]
  unsigned int v6; // [esp+10h] [ebp-8h]

  v6 = -1;
  for ( i = 0; ; ++i )
  {
    result = (int16_t)word_1BC290;
    if ( (int16_t)word_1BC290 <= i )
      break;
    for ( j = 0; j < *(_DWORD *)(dword_1BC28C + 4530 * i + 4526); ++j )
    {
      if ( v6 >= *(_DWORD *)(11 * j + dword_1BC28C + 4530 * i + 19)
        && *(_BYTE *)(4530 * i + dword_1BC28C + 11 * j + 16) == 1 )
      {
        *a1 = i;
        *a2 = j;
        v6 = *(_DWORD *)(4530 * i + dword_1BC28C + 11 * j + 19);
      }
    }
  }
  return result;
}
// 1BC28C: using guessed type int dword_1BC28C;


