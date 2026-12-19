#include <stdarg.h>
#include "orion_common.h"

/* string and array helpers (0x132F5C - 0x1338C9) */

//----- (00132F5C) --------------------------------------------------------
int StrUpper_132F5C(int a1)
{
  int result; // eax
  int i; // [esp+4h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i + a1;
    if ( !*(_BYTE *)(i + a1) )
      break;
    if ( *(uint8_t *)(i + a1) >= 0x61u && *(uint8_t *)(i + a1) <= 0x7Fu )
      *(_BYTE *)(i + a1) -= 32;
  }
  return result;
}


//----- (00132FCD) --------------------------------------------------------
int StrLower_132FCD(int a1)
{
  int result; // eax
  int i; // [esp+4h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i + a1;
    if ( !*(_BYTE *)(i + a1) )
      break;
    if ( *(uint8_t *)(i + a1) >= 0x41u && *(uint8_t *)(i + a1) <= 0x5Au )
      *(_BYTE *)(i + a1) += 32;
  }
  return result;
}


//----- (0013303E) --------------------------------------------------------
int TrimString_13303E(int a1)
{
  int result; // eax
  int i; // [esp+8h] [ebp-8h]
  int j; // [esp+Ch] [ebp-4h]
  int k; // [esp+Ch] [ebp-4h]

  for ( i = 0; *(_BYTE *)(i + a1) == 32; ++i )
    ;
  strcpy(a1, i + a1);
  for ( j = 0; ; ++j )
  {
    result = j + a1;
    if ( !*(_BYTE *)(j + a1) )
      break;
  }
  for ( k = j - 1; k >= 0; --k )
  {
    result = *(uint8_t *)(k + a1);
    if ( result != 32 )
      break;
    result = k + a1;
    *(_BYTE *)(k + a1) = 0;
  }
  return result;
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);


//----- (001330D2) --------------------------------------------------------
int SwapInt_1330D2(int *a1, int *a2)
{
  int result; // eax
  int v3; // [esp+8h] [ebp-4h]

  v3 = *a1;
  *a1 = *a2;
  result = v3;
  *a2 = v3;
  return result;
}


//----- (00133111) --------------------------------------------------------
int16_t SwapWord_133111(int16_t *a1, int16_t *a2)
{
  int16_t result; // ax

  result = *a1;
  *a1 = *a2;
  *a2 = result;
  return result;
}


//----- (00133154) --------------------------------------------------------
char SwapByte_133154(char *a1, char *a2)
{
  char result; // al
  char v3; // [esp+8h] [ebp-4h]

  v3 = *a1;
  *a1 = *a2;
  result = v3;
  *a2 = v3;
  return result;
}


//----- (001331D2) --------------------------------------------------------
_BYTE *RemoveArrayItem_1331D2( int a1, int a2, int a3, int a4)
{
  _BYTE *result; // eax

  result = (_BYTE *)(a4 - 1);
  if ( a1 < (int)result )
    return MemCopy_12779E((_BYTE *)(a2 + a3 * a1), (_BYTE *)(a2 + (a1 + 1) * a3), (a4 - a1 - 1) * a3);
  return result;
}


//----- (00133237) --------------------------------------------------------
char sub_133237()
{
  char result; // al
  uint64_t v1; // rax
  int i; // [esp+0h] [ebp-20h]
  int j; // [esp+4h] [ebp-1Ch]

  byte_1BA318[0] = 50;
  byte_1BA319[0] = 0;
  byte_1BA31A[0] = 0;
  byte_1BA31B[0] = 0;
  result = sub_13372A();
  for ( i = 0; i < 256; ++i )
  {
    for ( j = 0; j < 16; ++j )
    {
      if ( byte_1BA318[4 * j] && byte_1BA318[4 * j] != 100 )
      {
        v1 = __PAIR64__(
               (100 - (uint8_t)byte_1BA318[4 * j]) * (unsigned int)(uint8_t)byte_1BB35B[4 * i],
               ((uint8_t)byte_1BA318[4 * j] * (uint8_t)byte_1BA31A[4 * j]
              + (100 - (uint8_t)byte_1BA318[4 * j]) * (uint8_t)byte_1BB35A[4 * i])
             / 100);
        remapTables_1BA358[256 * j + i] = sub_1338C9(
                                     ((uint8_t)byte_1BA318[4 * j] * (uint8_t)byte_1BA319[4 * j]
                                    + (100 - (uint8_t)byte_1BA318[4 * j]) * (uint8_t)byte_1BB359[4 * i])
                                   / 100,
                                     v1,
                                     ((uint8_t)byte_1BA318[4 * j] * (uint8_t)byte_1BA31B[4 * j]
                                    + HIDWORD(v1))
                                   / 100);
      }
      else
      {
        if ( !byte_1BA318[4 * j] )
          remapTables_1BA358[256 * j + i] = i;
        if ( byte_1BA318[4 * j] == 100 )
          remapTables_1BA358[256 * j + i] = sub_1338C9(byte_1BA319[4 * j], byte_1BA31A[4 * j], byte_1BA31B[4 * j]);
      }
    }
    result = i;
  }
  return result;
}


//----- (0013372A) --------------------------------------------------------
char sub_13372A()
{
  char result; // al
  int i; // [esp+0h] [ebp-14h]
  int j; // [esp+0h] [ebp-14h]
  int k; // [esp+0h] [ebp-14h]
  int m; // [esp+4h] [ebp-10h]
  int v5; // [esp+8h] [ebp-Ch]
  int v6; // [esp+Ch] [ebp-8h]
  char v7; // [esp+10h] [ebp-4h]
  char v8; // [esp+10h] [ebp-4h]

  v5 = 0;
  while ( v5 != 255 )
  {
    v7 = 0;
    v6 = v5;
    for ( i = 0; i < v5 && v7 != 1; ++i )
    {
      if ( (uint8_t)byte_1BB359[4 * (uint8_t)byte_1BB758[i]] > (uint8_t)byte_1BB359[4 * v5] )
      {
        v6 = i;
        v7 = 1;
      }
    }
    if ( v6 == v5 )
    {
      result = v5;
      byte_1BB758[v6] = v5++;
    }
    else
    {
      for ( j = v5; j >= v6; --j )
        byte_1BB759[j] = byte_1BB758[j];
      result = v5;
      byte_1BB758[v6] = v5++;
    }
  }
  dword_1BB914[0] = (int)byte_1BB758;
  for ( k = 1; k < 64; ++k )
  {
    v8 = 0;
    for ( m = 0; m < 256 && v8 != 1; ++m )
    {
      if ( (uint8_t)byte_1BB359[4 * (uint8_t)byte_1BB758[m]] == k )
      {
        v8 = 1;
        dword_1BB914[k] = (int)&byte_1BB758[m];
      }
    }
    if ( !v8 )
      dword_1BB914[k] = videoPage_1BB910[k];
    result = k;
  }
  dword_1BBA14 = (int)&unk_1BB857;
  return result;
}
// 1BB910: using guessed type int videoPage_1BB910[];
// 1BB914: using guessed type int dword_1BB914[64];
// 1BBA14: using guessed type int dword_1BBA14;


//----- (001338C9) --------------------------------------------------------
int sub_1338C9( unsigned int a1, unsigned int a2, unsigned int a3)
{
  int v4; // [esp+200h] [ebp-60h]
  int v5; // [esp+204h] [ebp-5Ch]
  int j; // [esp+208h] [ebp-58h]
  int v7; // [esp+214h] [ebp-4Ch]
  int v8; // [esp+218h] [ebp-48h]
  int v9; // [esp+21Ch] [ebp-44h]
  int i; // [esp+224h] [ebp-3Ch]
  int v11; // [esp+228h] [ebp-38h]
  int v12; // [esp+22Ch] [ebp-34h]
  int v13; // [esp+230h] [ebp-30h]
  int v14; // [esp+234h] [ebp-2Ch]
  int v15; // [esp+238h] [ebp-28h]
  int v16; // [esp+23Ch] [ebp-24h]

  /* PORT (vlna 104): argumenty jsou BAJTY. asm prologu:
       mov [ebp+var_4], al / mov [ebp+var_C], dl / mov [ebp+var_10], bl
       xor eax, eax / mov al, [ebp+var_4] / mov [ebp+var_38], eax
     tedy `al`/`dl`/`bl` a NULOVE rozsireni do 32bitovych lokalek. Port je
     mel jako `unsigned int` a bral cele, takze cokoliv nad 255 letelo do
     indexu tabulky kosu `dword_1BB914[v11]` (65 prvku) a cetlo se pres
     nesmyslny ukazatel - pad na obrazovce LEADERS.
     ZACHRANNA BRZDA (ne oprava): i po maskovani chodi hodnoty jako 252, tedy
     8bitove barevne slozky misto 6bitovych - viz PROGRESS.md vlna 104, kde je
     stopa k `sub_131ACB` a oblasti orion_part_03.c ~12275. Do te doby radeji
     jednou nahlasit a vratit 0 nez cist tabulku kosu mimo rozsah. */
  v11 = (uint8_t)a1;
  v8 = (uint8_t)a1;
  v4 = (uint8_t)a2;
  v5 = (uint8_t)a2;
  v15 = (uint8_t)a3;
  v13 = (uint8_t)a3;
  /* Prah je 74, ne 64: prvni pouziti indexu je az PO `v11 -= 10`, takze
     hodnota 74 da index 64 - a to je posledni platny prvek tabulky kosu
     (65 prvku, `if (v8 >= 53) v8 = 64` to potvrzuje). Zmereno: bezne chodi
     73/74, coz je V PORADKU; problem jsou az 127/232/252. */
  if ( (uint8_t)a1 > 74 || (uint8_t)a2 > 74 || (uint8_t)a3 > 74 )
  {
    static int rep = 0;
    if ( rep < 5 )
    {
      ++rep;
      PortDebug_CrashLog("sub_1338C9: mimo rozsah a1=%u a2=%u a3=%u",
                         (unsigned)(uint8_t)a1, (unsigned)(uint8_t)a2, (unsigned)(uint8_t)a3);
      PortDebug_Backtrace("sub_1338C9", 5);
      /* DOCASNE (vlna 105): kde vznikaji ty velke hodnoty - v michaci tabulce,
         nebo uz v palete? byte_1BA318 = (vaha, R, G, B) po 4 B, byte_1BB358
         = paleta po 4 B. Obe maji byt 0..63 (resp. vaha 0..100). */
      PortDebug_CrashLog("  michani j=0..3: (%u,%u,%u,%u) (%u,%u,%u,%u) (%u,%u,%u,%u) (%u,%u,%u,%u)",
        (unsigned)(uint8_t)byte_1BA318[0], (unsigned)(uint8_t)byte_1BA318[1], (unsigned)(uint8_t)byte_1BA318[2], (unsigned)(uint8_t)byte_1BA318[3],
        (unsigned)(uint8_t)byte_1BA318[4], (unsigned)(uint8_t)byte_1BA318[5], (unsigned)(uint8_t)byte_1BA318[6], (unsigned)(uint8_t)byte_1BA318[7],
        (unsigned)(uint8_t)byte_1BA318[8], (unsigned)(uint8_t)byte_1BA318[9], (unsigned)(uint8_t)byte_1BA318[10], (unsigned)(uint8_t)byte_1BA318[11],
        (unsigned)(uint8_t)byte_1BA318[12], (unsigned)(uint8_t)byte_1BA318[13], (unsigned)(uint8_t)byte_1BA318[14], (unsigned)(uint8_t)byte_1BA318[15]);
      PortDebug_CrashLog("  paleta i=0..3: (%u,%u,%u,%u) (%u,%u,%u,%u) (%u,%u,%u,%u) (%u,%u,%u,%u)",
        (unsigned)(uint8_t)byte_1BB358[0], (unsigned)(uint8_t)byte_1BB358[1], (unsigned)(uint8_t)byte_1BB358[2], (unsigned)(uint8_t)byte_1BB358[3],
        (unsigned)(uint8_t)byte_1BB358[4], (unsigned)(uint8_t)byte_1BB358[5], (unsigned)(uint8_t)byte_1BB358[6], (unsigned)(uint8_t)byte_1BB358[7],
        (unsigned)(uint8_t)byte_1BB358[8], (unsigned)(uint8_t)byte_1BB358[9], (unsigned)(uint8_t)byte_1BB358[10], (unsigned)(uint8_t)byte_1BB358[11],
        (unsigned)(uint8_t)byte_1BB358[12], (unsigned)(uint8_t)byte_1BB358[13], (unsigned)(uint8_t)byte_1BB358[14], (unsigned)(uint8_t)byte_1BB358[15]);
    }
    return 0;
  }
  for ( i = 0; i < 25; ++i )
  {
    if ( v11 <= 10 )
      v11 = 0;
    else
      v11 -= 10;
    if ( v8 >= 53 )
      v8 = 64;
    else
      v8 += 10;
    if ( v4 <= 10 )
      v4 = 0;
    else
      v4 -= 10;
    if ( v5 >= 53 )
      v5 = 63;
    else
      v5 += 10;
    if ( v15 <= 10 )
      v15 = 0;
    else
      v15 -= 10;
    if ( v13 >= 53 )
      v13 = 63;
    else
      v13 += 10;
    v14 = 13000;
    v16 = -1;
    for ( j = 0; (int16_t)(LOWORD(dword_1BB914[v8]) - LOWORD(dword_1BB914[v11])) > j; ++j )
    {
      if ( (uint8_t)byte_1BB35A[4 * *(uint8_t *)(j + dword_1BB914[v11])] >= v4
        && (uint8_t)byte_1BB35A[4 * *(uint8_t *)(j + dword_1BB914[v11])] <= v5
        && (uint8_t)byte_1BB35B[4 * *(uint8_t *)(j + dword_1BB914[v11])] >= v15
        && (uint8_t)byte_1BB35B[4 * *(uint8_t *)(j + dword_1BB914[v11])] <= v13 )
      {
        v7 = (uint8_t)byte_1BB359[4 * *(uint8_t *)(j + dword_1BB914[v11])] - a1;
        v12 = (uint8_t)byte_1BB35A[4 * *(uint8_t *)(j + dword_1BB914[v11])] - a2;
        v9 = (uint8_t)byte_1BB35B[4 * *(uint8_t *)(j + dword_1BB914[v11])] - a3;
        if ( v9 * v9 + v12 * v12 + v7 * v7 < v14 )
        {
          if ( *(_BYTE *)(j + dword_1BB914[v11]) )
          {
            v14 = v9 * v9 + v12 * v12 + v7 * v7;
            v16 = *(uint8_t *)(j + dword_1BB914[v11]);
          }
        }
      }
    }
    if ( v16 != -1 )
      return v16;
  }
  return 0;
}
// 133927: conditional instruction was optimized away because %var_8.1==0
// 1BB914: using guessed type int dword_1BB914[64];


