#include <stdarg.h>
#include "orion_common.h"

/* tech names and tables (0x5DF0A - 0x5EAE9) */

//----- (0005DF0A) --------------------------------------------------------
int LoadTechNames_5DF0A(int a1, int a2, int16_t *a3)
{
  int v3; // eax
  int v4; // esi
  _DWORD *v5; // ebx
  int v6; // edx
  _BYTE *v7; // eax
  int i; // esi
  _BYTE *v9; // eax
  int j; // eax
  _BYTE *v11; // esi
  int k; // eax
  char *v13; // esi
  int m; // esi
  _BYTE *v15; // eax
  int n; // esi
  char *v17; // eax
  int ii; // esi
  _BYTE *v19; // eax
  int jj; // esi
  _BYTE *v21; // eax
  int kk; // eax
  _BYTE *v23; // esi
  int mm; // eax
  _BYTE *v25; // esi
  int nn; // esi
  char *v27; // eax
  int i1; // esi
  _BYTE *v29; // eax
  int i2; // eax
  _BYTE *v31; // esi
  int i3; // esi
  _BYTE *v33; // eax
  int i4; // eax
  char *v35; // esi
  int result; // eax
  _BYTE *v37; // esi

  v3 = LoadRaceStrings_13652();
  ServiceAudioTick_FE8BE(v3, a1, a2, a3);
  v4 = 23;
  v5 = LbxReload_126AFD((int)aTechnameLbx, (uint8_t)language_199CAE, dword_193178);
  ServiceAudioTick_FE8BE((int)v5, (int)v5, (int)v5, a3);
  off_17D904 = v5;
  v6 = 0;
  do
  {
    while ( 1 )
    {
      v7 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v7 )
    {
      ++v7;
      ++v6;
    }
    v4 += 23;
    *(int *)((char *)&dword_17D8ED + v4) = (int)v7;
  }
  while ( v4 != 1909 );
  ServiceAudioTick_FE8BE((int)v7, v6, (int)v5, a3);
  for ( i = 0; i != 2756; *(int *)((char *)&dword_17E06C + i) = (int)v9 )
  {
    while ( 1 )
    {
      v9 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v9 )
    {
      ++v9;
      ++v6;
    }
    i += 13;
  }
  ServiceAudioTick_FE8BE((int)v9, v6, (int)v5, a3);
  /* vlna 89d: ukazatel do postranniho pole, viz TECHNAME_AT v orion_common.h */
  /* wave 180: asm 0x5DFB3 mov dword_176B2A[eax], esi - the slot in the table as well */
  for ( j = 0; j != 931; techName_17EB2A[j / 19] = v11, *(uint32_t *)(dseg + 0x6B2A + j) = (uint32_t)(uintptr_t)v11 )
  {
    while ( 1 )
    {
      v11 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v11 )
    {
      ++v11;
      ++v6;
    }
    j += 19;
  }
  ServiceAudioTick_FE8BE(931, v6, (int)v5, a3);
  for ( k = 0; k != 1880; *(uint32_t *)((char *)&off_17EEB1 + k) = (uint32_t)(uintptr_t)(v13))
  {
    while ( 1 )
    {
      v13 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v13 )
    {
      ++v13;
      ++v6;
    }
    k += 47;
  }
  ServiceAudioTick_FE8BE(1880, v6, (int)v5, a3);
  for ( m = 0; m != 105; *(int *)((char *)&dword_17F629 + m) = (int)v15 )
  {
    while ( 1 )
    {
      v15 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v15 )
    {
      ++v15;
      ++v6;
    }
    m += 15;
  }
  ServiceAudioTick_FE8BE((int)v15, v6, (int)v5, a3);
  for ( n = 0; n != 354; *(uint32_t *)((char *)&off_17F665 + n + 1) = (uint32_t)(uintptr_t)(v17))
  {
    while ( 1 )
    {
      v17 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v17 )
    {
      ++v17;
      ++v6;
    }
    n += 59;
  }
  ServiceAudioTick_FE8BE((int)v17, v6, (int)v5, a3);
  for ( ii = 0; ii != 322; dword_17F7E7[ii] = (int)v19 )
  {
    while ( 1 )
    {
      v19 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v19 )
    {
      ++v19;
      ++v6;
    }
    ii += 7;
  }
  ServiceAudioTick_FE8BE((int)v19, v6, (int)v5, a3);
  for ( jj = 0; jj != 132; *(int *)((char *)&dword_17FDD6 + jj) = (int)v21 )
  {
    while ( 1 )
    {
      v21 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v21 )
    {
      ++v21;
      ++v6;
    }
    jj += 22;
  }
  for ( kk = 0; kk != 322; *(_DWORD *)((char *)&unk_17FE42 + kk) = v23 )
  {
    while ( 1 )
    {
      v23 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v23 )
    {
      ++v23;
      ++v6;
    }
    kk += 46;
  }
  for ( mm = 0; mm != 12; dword_17FFA6[mm] = (int)v25 )
  {
    while ( 1 )
    {
      v25 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v25 )
    {
      ++v25;
      ++v6;
    }
    mm += 3;
  }
  ServiceAudioTick_FE8BE(48, v6, (int)v5, a3);
  for ( nn = 0; nn != 60; *(uint32_t *)((char *)&off_17FFD6 + nn + 2) = (uint32_t)(uintptr_t)(v27))
  {
    while ( 1 )
    {
      v27 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v27 )
    {
      ++v27;
      ++v6;
    }
    nn += 10;
  }
  for ( i1 = 0; i1 != 225; *(int *)((char *)&dword_17FCFC + i1) = (int)v29 )
  {
    while ( 1 )
    {
      v29 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v29 )
    {
      ++v29;
      ++v6;
    }
    i1 += 15;
  }
  ServiceAudioTick_FE8BE((int)v29, v6, (int)v5, a3);
  for ( i2 = 0; i2 != 225; *(int *)((char *)&dword_17FD00 + i2) = (int)v31 )
  {
    while ( 1 )
    {
      v31 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v31 )
    {
      ++v31;
      ++v6;
    }
    i2 += 15;
  }
  ServiceAudioTick_FE8BE(225, v6, (int)v5, a3);
  for ( i3 = 0; i3 != 322; dword_17F7EB[i3] = (int)v33 )
  {
    while ( 1 )
    {
      v33 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v33 )
    {
      ++v33;
      ++v6;
    }
    i3 += 7;
  }
  ServiceAudioTick_FE8BE((int)v33, v6, (int)v5, a3);
  // vlna 81: puvodne 8bajtovy zapis do 36bajtoveho zaznamu - viz orion_data.c
  /* wave 180: asm 0x5E1A7 mov (off_178014+2)[eax], esi - the slot in the table as well */
  for ( i4 = 0; i4 != 324; shipSizeNameA_18003A[i4 / 36 - 1] = v35, *(uint32_t *)(dseg + 0x8016 + i4) = (uint32_t)(uintptr_t)v35 )
  {
    while ( 1 )
    {
      v35 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v35 )
    {
      ++v35;
      ++v6;
    }
    i4 += 36;
  }
  ServiceAudioTick_FE8BE(324, v6, (int)v5, a3);
  // vlna 81: totez pro druhy ukazatel zaznamu (+4)
  /* wave 180: asm 0x5E1D2 mov dword_17801A[eax], esi (eax = 4 * result) - the slot as well */
  for ( result = 0; result != 81; shipSizeNameB_18003E[result / 9 - 1] = v37, *(uint32_t *)(dseg + 0x801A + 4 * result) = (uint32_t)(uintptr_t)v37 )
  {
    while ( 1 )
    {
      v37 = (char *)v5 + v6;
      if ( !*((_BYTE *)v5 + v6) )
        break;
      ++v6;
    }
    while ( !*v37 )
    {
      ++v37;
      ++v6;
    }
    result += 9;
  }
  return result * 4;
}
// 17D8ED: using guessed type int dword_17D8ED;
// 17D904: using guessed type _UNKNOWN *off_17D904;
// 17E06C: using guessed type int dword_17E06C;
// 17EB2A: using guessed type int dword_17EB2A;
// 17EEB1: using guessed type _UNKNOWN *off_17EEB1;
// 17F629: using guessed type int dword_17F629;
// 17F665: using guessed type _UNKNOWN *;
// 17F7E7: using guessed type int dword_17F7E7[];
// 17F7EB: using guessed type int dword_17F7EB[];
// 17FCFC: using guessed type int dword_17FCFC;
// 17FD00: using guessed type int dword_17FD00;
// 17FDD6: using guessed type int dword_17FDD6;
// 17FFA6: using guessed type int dword_17FFA6[];
// 17FFD6: using guessed type _UNKNOWN *;
// 180014: using guessed type _UNKNOWN *;
// 18001A: using guessed type int dword_18001A[];
// 193178: using guessed type int dword_193178;
// 199CAE: using guessed type char language_199CAE;


//----- (0005E1E3) --------------------------------------------------------
void InitTechTables_5E1E3(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // eax
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // edx
  int v13; // eax
  int v14; // edx
  int v15; // eax
  int v16; // edx
  int v17; // eax
  int v18; // edx
  int v19; // eax
  int v20; // edx
  int v21; // ecx
  int v22; // eax
  int16_t v23; // si
  int16_t i; // dx
  char *v25; // edi
  int v26; // eax
  int v27; // eax
  char *v28; // [esp-4h] [ebp-30h] BYREF
  char v29[40]; // [esp+0h] [ebp-2Ch] BYREF
  int v30; // [esp+28h] [ebp-4h]

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  ServiceAudioTick_FE8BE(0, a2, a3, a4);
  v5 = 1;
  do
  {
    v6 = 13 * *(int16_t *)((char *)&word_17EB43 + 19 * (int16_t)v5++);
    byte_17E085[v6] = 1;
  }
  while ( (int16_t)v5 < 49 );
  ServiceAudioTick_FE8BE(v5, v6, a3, a4);
  v7 = 1;
  do
  {
    v8 = 13 * *(int16_t *)((char *)&word_17EEE6 + 47 * (int16_t)v7++);
    byte_17E085[v8] = 9;
  }
  while ( (int16_t)v7 < 40 );
  ServiceAudioTick_FE8BE(v7, v8, a3, a4);
  v9 = 1;
  do
  {
    v10 = 13 * *(int16_t *)((char *)&word_17F63E + 15 * (int16_t)v9++);
    byte_17E085[v10] = 7;
  }
  while ( (int16_t)v9 < 7 );
  ServiceAudioTick_FE8BE(v9, v10, a3, a4);
  v11 = 1;
  do
  {
    v12 = 13 * *(int16_t *)((char *)&word_17F6A7 + 59 * (int16_t)v11++);
    byte_17E085[v12] = 2;
  }
  while ( (int16_t)v11 < 6 );
  ServiceAudioTick_FE8BE(v11, v12, a3, a4);
  v13 = 1;
  do
  {
    v14 = 13 * word_17F80D[14 * (int16_t)v13++];
    byte_17E085[v14] = 3;
  }
  while ( (int16_t)v13 < 46 );
  ServiceAudioTick_FE8BE(v13, v14, a3, a4);
  v15 = 1;
  do
  {
    v16 = 13 * word_17FDF2[11 * (int16_t)v15++];
    byte_17E085[v16] = 8;
  }
  while ( (int16_t)v15 < 6 );
  v17 = 1;
  do
  {
    v18 = 13 * word_17FE76[23 * (int16_t)v17++];
    byte_17E085[v18] = 5;
  }
  while ( (int16_t)v17 < 7 );
  v19 = 1;
  do
  {
    v20 = 13 * word_17FFE8[5 * (int16_t)v19++];
    byte_17E085[v20] = 4;
  }
  while ( (int16_t)v19 < 6 );
  ServiceAudioTick_FE8BE(v19, v20, a3, a4);
  v21 = 0;
  do
  {
    v22 = 13 * (int16_t)v21;
    LOWORD(v22) = *(int16_t *)((char *)&word_17E07F + v22);
    if ( (_WORD)v22 )
    {
      v20 = (int16_t)v22;
      if ( (int16_t)v22 != -1 && (_WORD)v22 != 74 )
      {
        v23 = -1;
        for ( i = 0; i < 4 && v23 == -1; ++i )
        {
          v30 = 23 * (int16_t)v22;
          if ( !*(int16_t *)((char *)&word_17D90E[i] + v30) )
            v23 = i;
        }
        v20 = v23;
        if ( v23 == -1 )
        {
          itoa((int16_t)v21, v29, 10, v21);
          /* vlna 73: puvodne `v28 = v29; v25 = (char *)&v28 + 3;` -
             v asm lezi v28 tesne pred bufferem v29, takze &v28+4 je
             v29[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
             8 B, takze &v28+3 miri DOVNITR ukazatele. */
          v25 = (char *)v29;
          while ( *v25 )
            ++v25;
          strcpy(v25, aTechHasTooMany);
          ExitWithMessage_126487(v29, (int)v29);
        }
        a3 = 23 * (int16_t)v22;
        v22 = v23;
        *(int16_t *)((char *)&word_17D90E[v23] + a3) = v21;
      }
    }
    ++v21;
    ServiceAudioTick_FE8BE(v22, v20, a3, a4);
  }
  while ( (int16_t)v21 < 212 );
  ServiceAudioTick_FE8BE(0, v20, a3, a4);
  v27 = 0;
  if ( !g_orion150 || Hook150_1E0638() )   /* 1.50 5E3EE: call sub_1E0638 */
    v27 = LoadTechNames_5DF0A(v20, a3, a4);
  ServiceAudioTick_FE8BE(v27, v20, a3, a4);
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 17D90E: using guessed type int16_t word_17D90E[4];
// 17E07F: using guessed type int16_t word_17E07F;
// 17EB43: using guessed type int16_t word_17EB43;
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17F63E: using guessed type int16_t word_17F63E;
// 17F6A7: using guessed type int16_t word_17F6A7;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17FDF2: using guessed type int16_t word_17FDF2[];
// 17FE76: using guessed type int16_t word_17FE76[];
// 17FFE8: using guessed type int16_t word_17FFE8[];


//----- (0005E3FF) --------------------------------------------------------
int sub_5E3FF( int a1, int a2, int a3)
{
  int result; // eax
  int16_t v5; // dx
  _BOOL2 v6; // [esp+0h] [ebp-4h]

  v6 = 0;
  for ( result = 0; (int16_t)result < a3 && !v6; ++result )
    v6 = *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)(a2 + 2 * (int16_t)result) + 279) != 0;
  if ( !v6 )
  {
    v5 = *(_WORD *)(a2 + 2 * Random_1247A0(a3) - 2);
    result = (uint8_t*)players_197F98 + 3753 * a1;
    *(_BYTE *)(v5 + result + 279) = 1;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005E481) --------------------------------------------------------
int sub_5E481( int a1, int a2)
{
  int v3; // ecx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = 3753 * a1;
  LOWORD(result) = 1;
  if ( *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 2207) == 6 && (a2 == 86 || a2 == 195 || a2 == 141) )
    LOWORD(result) = 0;
  if ( g_orion150 && (uint8_t)players_197F98[a1].traits[17] && (int16_t)a2 == 4 )   /* 1.50 05E4C9: sub_1E22E1 */
    LOWORD(result) = 0;
  if ( (uint8_t)players_197F98[a1].traits[23] && (a2 == 142 || a2 == 19 || a2 == 50 || a2 == 113) )
    LOWORD(result) = 0;
  if ( (uint8_t)players_197F98[a1].traits[18]
    && (a2 == 6 || a2 == 29 || a2 == 68 || a2 == 87 || a2 == 162 || a2 == 178) )
  {
    LOWORD(result) = 0;
  }
  if ( byte_199CB4 == 1 && !byte_17E084[13 * a2] )
    LOWORD(result) = 0;
  if ( a2 == 52 && !byte_199CAF )
    LOWORD(result) = 0;
  return (int16_t)result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CAF: using guessed type char byte_199CAF;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005E55F) --------------------------------------------------------
void sub_5E55F( int a1)
{
  int v2; // edx
  int v3; // eax
  int16_t v4; // cx
  int v5; // edx
  int16_t i; // ax
  int v7; // edx
  type_player *v8; // eax
  uint8_t v9; // cl
  int16_t v10; // cx
  int v11; // eax
  int16_t v12; // si
  int16_t j; // ax
  int v14; // edx
  int16_t v15; // ax
  int v16; // edi
  int16_t v17; // si
  int v18; // eax
  int v19; // edx
  int16_t k; // si
  int v21; // edx
  int16_t v22; // di
  int v23; // ecx
  int v24; // edi
  int v25; // eax
  int16_t m; // di
  int v27; // ecx
  int v28; // edx
  int16_t v29; // [esp+Ch] [ebp-1Ch]
  int16_t v30; // [esp+10h] [ebp-18h]
  int16_t v31; // [esp+18h] [ebp-10h]
  int16_t v32; // [esp+1Ch] [ebp-Ch]
  int16_t v33; // [esp+20h] [ebp-8h]
  int16_t v34; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 3753 * a1;
  v3 = (uint8_t*)players_197F98;
  *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 214) = 2;
  *(_BYTE *)(v2 + v3 + 251) = 2;
  *(_BYTE *)(v2 + v3 + 253) = 2;
  *(_BYTE *)(v2 + v3 + 225) = 2;
  *(_BYTE *)(v2 + v3 + 203) = 2;
  *(_BYTE *)(v2 + v3 + 218) = 2;
  *(_BYTE *)(v2 + v3 + 224) = 2;
  *(_BYTE *)(v2 + v3 + 206) = 2;
  v34 = 0;
  if ( byte_199CB5 )
  {
    if ( (uint8_t)byte_199CB5 <= 1u )
    {
      v30 = 6;
    }
    else if ( byte_199CB5 == 2 )
    {
      v30 = 25;
    }
  }
  else
  {
    v30 = 1;
  }
  v4 = 1;
  players_197F98[a1].researchTopics[0] = 3;
  while ( 1 )
  {
    if ( *(int16_t *)((char *)&word_17E07F + 13 * v4) != 6 )
    {
      if ( *(int16_t *)((char *)&word_17E07F + 13 * v4) )
      {
        if ( (!(uint8_t)players_197F98[a1].traits[21]
           || g_orion150 && sub_E41DB(*(int16_t *)((char *)&word_17E07F + 13 * v4)) == 1   /* 1.50 05E652: sub_1E27C6 */
           || (v5 = *(int16_t *)((char *)&word_17E07F + 13 * v4), v5 == -1)
           || *(int *)((char *)&dword_17D916 + 23 * v5) == 50
           || *(int16_t *)((char *)&word_17E07F + 13 * v4) == 23)
          && sub_5E481(a1, v4) )
        {
          *(_BYTE *)(v4 + (uint8_t*)players_197F98 + 3753 * a1 + 279) = 1;
        }
        else
        {
          *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + v4 + 279) = 0;
        }
      }
      else
      {
        *(_BYTE *)(v4 + (uint8_t*)players_197F98 + 3753 * a1 + 279) = 3;
      }
      if ( v4 == 52 && !byte_199CAF )
        players_197F98[a1].techs[52] = 0;
    }
    if ( ++v4 >= 212 )
    {
      for ( i = 0; i < 4 && word_17D998[i] > 0; ++i )
      {
        v7 = word_17D998[i];
        *(_BYTE *)(v7 + 3753 * a1 + (uint8_t*)players_197F98 + 279) = 0;
      }
      v8 = &players_197F98[a1];
      v9 = (uint8_t)v8->traits[0];
      if ( v9 < 2u )
      {
        if ( !v9 )
          v8->techs[42] = 1;
      }
      else if ( v9 <= 2u )
      {
        v8->techs[92] = 1;
      }
      else if ( v9 >= 4u )
      {
        if ( v9 <= 4u )
        {
          v8->techs[65] = 1;
        }
        else if ( v9 == 6 )
        {
          v8->techs[77] = 1;
          v8->techs[86] = 0;
          v8->techs[141] = 0;
          v8->techs[195] = 0;
        }
      }
      v10 = 1;
      players_197F98[a1].techs[0] = 0;
      while ( 1 )
      {
        v11 = 3753 * a1 + (uint8_t*)players_197F98 + v10;
        if ( !*(_BYTE *)(v11 + 196) )
          *(_BYTE *)(v11 + 196) = 1;
        v29 = 0;
        v33 = 0;
        v12 = 1;
        for ( j = 0; j < 4 && v12; ++j )
        {
          v12 = *(int16_t *)((char *)word_17D90E + 23 * v10 + 2 * j);
          if ( *(_BYTE *)(v12 + (uint8_t*)players_197F98 + 3753 * a1 + 279) )
          {
            v33 = 1;
          }
          else if ( v12 )
          {
            ++v29;
          }
        }
        if ( !v33 && g_orion150 )   /* 1.50 05E843, 5E848: sub_1E4BEC - sub_1EB12F instead of the random pick */
          Hook150_1E4BEC(a1, v10);
        else if ( !v33 )
        {
          do
          {
            v14 = 23 * v10;
            v15 = Random_1247A0(v29) - 1;
            v16 = *(int16_t *)((char *)&word_17D90E[v15] + v14);
          }
          while ( !sub_5E481(a1, *(int16_t *)((char *)&word_17D90E[v15] + v14)) );
          *(_BYTE *)(v16 + 3753 * a1 + (uint8_t*)players_197F98 + 279) = 1;
        }
        if ( ++v10 >= 74 )
        {
          v17 = 75;
          players_197F98[a1].researchTopics[74] = 0;
          while ( 1 )
          {
            v18 = (uint8_t*)players_197F98 + 3753 * a1 + v17;
            if ( !*(_BYTE *)(v18 + 196) )
              *(_BYTE *)(v18 + 196) = 1;
            if ( ++v17 >= 83 )
            {
              v19 = 3753 * a1;
              if ( *(_BYTE *)(v19 + (uint8_t*)players_197F98 + 40) == 100 )
              {
                v34 = 1;
                *(_BYTE *)(v19 + (uint8_t*)players_197F98 + 40) = 1;
              }
              for ( k = 0; k < v30; ++k )
              {
                if ( k >= 6 )
                {
                  v24 = (int16_t)sub_FD335(a1);
                  v31 = *(int16_t *)((char *)&word_17E07F + 13 * v24);
                  v25 = (uint8_t*)players_197F98 + 3753 * a1;
                  *(_BYTE *)(v31 + v25 + 196) = 3;
                  *(_BYTE *)(*(int16_t *)((char *)&word_17D90C + 23 * v31) + v25 + 196) = 2;
                  if ( *(_BYTE *)(v25 + 2229) )
                  {
                    for ( m = 0; m < 4; ++m )
                    {
                      v27 = 2 * m + 23 * v31;
                      if ( !*(int16_t *)((char *)word_17D90E + v27) )
                        break;
                      if ( sub_5E481(a1, *(int16_t *)((char *)word_17D90E + v27)) )
                        *(_BYTE *)(*(int16_t *)((char *)word_17D90E + v27) + (uint8_t*)players_197F98 + 3753 * a1 + 279) = 3;
                    }
                  }
                  else
                  {
                    *(_BYTE *)(v24 + v25 + 279) = 3;
                  }
                  if ( v31 == 6 )
                    ++players_197F98[a1].traits[0];
                }
                else
                {
                  v32 = word_18111C[k];
                  v21 = 3753 * a1 + (uint8_t*)players_197F98;
                  *(_BYTE *)(v21 + v32 + 196) = 3;
                  v22 = 0;
                  *(_BYTE *)(v21 + *(int16_t *)((char *)&word_17D90C + 23 * v32) + 196) = 2;
                  while ( v22 < 4 )
                  {
                    v23 = 2 * v22 + 23 * v32;
                    if ( !*(int16_t *)((char *)word_17D90E + v23) )
                      break;
                    if ( sub_5E481(a1, *(int16_t *)((char *)word_17D90E + v23)) )
                      *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)((char *)word_17D90E + v23) + 279) = 3;
                    ++v22;
                  }
                }
              }
              if ( v34 )
                players_197F98[a1].objective = 100;
              v28 = 3753 * a1;
              *(_BYTE *)(v28 + (uint8_t*)players_197F98 + 1439) = GetBestDrive_56726(a1);
              *(_BYTE *)(v28 + (uint8_t*)players_197F98 + 1440) = GetPlayerDriveSpeed_57597(a1);
              return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x5E3F8 je epilog funkce */
            }
          }
        }
      }
    }
  }
}
// 5EA83: v30 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 17D90C: using guessed type int16_t word_17D90C;
// 17D90E: using guessed type int16_t word_17D90E[];
// 17D916: using guessed type int dword_17D916;
// 17D998: using guessed type int16_t word_17D998[];
// 17E07F: using guessed type int16_t word_17E07F;
// 18111C: using guessed type int16_t word_18111C[6];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CAF: using guessed type char byte_199CAF;
// 199CB5: using guessed type char byte_199CB5;


//----- (0005EAE9) --------------------------------------------------------
int sub_5EAE9(int a1)
{
  int v1; // ebx
  int v2; // ecx
  int v3; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  v2 = (int16_t)a1;
  v3 = GetBestDrive_56726(a1);
  LOWORD(v3) = byte_17FE92[46 * (int16_t)v3];
  result = 5 * v3;
  if ( (int16_t)v1 < 8 )
  {
    LOWORD(v1) = players_197F98[v2].traits[6];
    result += v1;
    if ( (uint8_t)players_197F98[v2].traits[29] )
      result += 20;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


