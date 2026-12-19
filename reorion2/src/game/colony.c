#include <stdarg.h>
#include "orion_common.h"

/* colony destruction, blockades (0xDC3E3 - 0xE0A14) */

//----- (000DC3E3) --------------------------------------------------------
int sub_DC3E3(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 6;
  for ( i = 138; i > 0 && *(_BYTE *)(a1 + word_17FE76[i] + 279) != 3; i -= 23 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}
// 17FE76: using guessed type int16_t word_17FE76[];


//----- (000DC416) --------------------------------------------------------
int sub_DC416(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 5;
  for ( i = 15; i > 0 && *(_BYTE *)(a1 + *(int16_t *)((char *)&word_14A88 + i) + 279) != 3; i -= 3 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}
// 14A88: using guessed type int16_t word_14A88;


//----- (000DC449) --------------------------------------------------------
int sub_DC449(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 1;
  for ( i = 3; i > 0 && *(_BYTE *)(a1 + *(int16_t *)((char *)&word_14A9A + i) + 279) != 3; i -= 3 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}
// 14A9A: using guessed type int16_t word_14A9A;


//----- (000DC47C) --------------------------------------------------------
int sub_DC47C(int a1)
{
  _BYTE *v2; // esi
  int v3; // edi
  int v4; // edx
  char v5; // al
  char v6; // al
  char v7; // al
  int16_t v8; // bx
  char v9; // al
  int v10; // eax
  int v11; // eax
  uint8_t v12; // dl
  int v13; // eax
  int16_t i; // bx
  int v15; // eax
  int v16; // eax
  uint8_t v17; // dl
  int v18; // eax
  int v19; // ebx
  int result; // eax
  _BYTE *v21; // ebx
  int v22; // eax
  int16_t v23; // si
  int v24 = 0; // edx
  int v25; // eax
  uint8_t *v26; // edx
  int v27; // edi
  int v28; // edi
  int v29; // edi
  int v30; // edi
  int v31; // edi
  int v32; // edi
  char v33; // al
  int v34; // edx
  char v35; // al
  int v36; // eax
  uint8_t v37; // al
  int v38; // eax
  int v39 = 0; // edi
  int v40; // eax
  _BOOL1 v41; // dl
  _BYTE v42[20]; // [esp+0h] [ebp-4Ch] BYREF
  int v43; // [esp+14h] [ebp-38h]
  unsigned int v44; // [esp+18h] [ebp-34h]
  int16_t v45; // [esp+1Ch] [ebp-30h]
  int16_t v46; // [esp+20h] [ebp-2Ch]
  int16_t v47; // [esp+24h] [ebp-28h]
  int16_t v48; // [esp+28h] [ebp-24h]
  int v49; // [esp+2Ch] [ebp-20h]
  int v50; // [esp+30h] [ebp-1Ch]
  int16_t v51; // [esp+34h] [ebp-18h]
  int16_t v52; // [esp+38h] [ebp-14h]
  int v53; // [esp+3Ch] [ebp-10h]
  int v54; // [esp+40h] [ebp-Ch]
  int v55; // [esp+44h] [ebp-8h]
  int16_t v56; // [esp+48h] [ebp-4h]

  memset(a1, 0, 168);
  v2 = (_BYTE *)(3753 * numPlayers_199998 + (uint8_t*)players_197F98);
  while ( (unsigned int)v2 > (uint8_t*)players_197F98 )
  {
    v2 -= 3753;
    if ( !v2[36] )
    {
      v3 = (int)((uint8_t*)v2 - (uint8_t*)players_197F98) / 3753;
      v4 = 21 * (int16_t)v3;
      *(_BYTE *)(a1 + v4) = sub_DC2F3((int)v2);
      v5 = sub_DC323((int)v2);
      *(_BYTE *)(a1 + v4 + 2) = v5;
      v6 = sub_DC34F((int)v2);
      *(_BYTE *)(a1 + v4 + 4) = v6;
      v7 = sub_DC37B((int)v2);
      *(_BYTE *)(a1 + v4 + 6) = v7;
      *(_BYTE *)(a1 + v4 + 7) = sub_DC3AA(v2);
      v8 = 1;
      v9 = sub_DC3E3((int)v2);
      *(_BYTE *)(a1 + v4 + 11) = v9;
      do
      {
        v10 = word_17F80D[14 * v8];
        if ( v2[v10 + 279] == 3 )
        {
          v11 = *(int *)((char *)&dword_17D916 + 23 * *(int16_t *)((char *)&word_17E07F + 13 * v10));
          v44 = 100;
          v12 = v11 / 100;
          v13 = a1 + 21 * (int16_t)v3;
          if ( v12 > *(_BYTE *)(v13 + 12) )
            *(_BYTE *)(v13 + 12) = v12;
        }
        ++v8;
      }
      while ( v8 <= 13 );
      for ( i = 14; i <= 20; ++i )
      {
        v15 = word_17F80D[14 * i];
        if ( v2[v15 + 279] == 3 )
        {
          v16 = *(int *)((char *)&dword_17D916 + 23 * *(int16_t *)((char *)&word_17E07F + 13 * v15));
          v44 = 100;
          v17 = v16 / 100;
          v18 = a1 + 21 * (int16_t)v3;
          if ( v17 > *(_BYTE *)(v18 + 14) )
            *(_BYTE *)(v18 + 14) = v17;
        }
      }
      sub_EC15C((int16_t)v3, v42, 1);
      v19 = 21 * (int16_t)v3;
      *(_WORD *)(a1 + v19 + 17) = v42[3] + v42[11] + v42[0] + v42[6] + v42[8] + v42[10] + v42[13];
      *(_WORD *)(a1 + v19 + 17) += v42[14] / 2;
      *(_WORD *)(a1 + v19 + 17) += (int)v42[1] >> 2;
      *(_BYTE *)(a1 + v19 + 16) = v42[2] + 4 * (v42[4] + v42[12] + 1);
    }
  }
  result = (uint8_t*)players_197F98;
  v21 = (_BYTE *)((uint8_t*)players_197F98 + 3753 * numPlayers_199998);
LABEL_81:
  while ( 2 )
  {
    if ( (unsigned int)v21 > (uint8_t*)players_197F98 )
    {
      v21 -= 3753;
      if ( v21[36] )
        continue;
      v22 = (int)((uint8_t*)v21 - (uint8_t*)players_197F98) / 3753;
      v23 = v22;
      LOWORD(v22) = numPlayers_199998;
      v49 = v22;
      while ( 1 )
      {
        HIWORD(v39) = 0;
        v40 = (int)((uint8_t*)v21 - (uint8_t*)players_197F98) / 3753;
        if ( (int16_t)v49 <= 0 )
        {
          v41 = v21[463] != 3 && (int16_t)sub_D8C79(v40) == -1;
          result = 21 * v23;
          *(_BYTE *)(a1 + result + 20) = v41;
          goto LABEL_81;
        }
        v43 = (int16_t)--v49;
        if ( v40 == (int16_t)v49 )
          goto LABEL_67;
        HIWORD(v24) = HIWORD(players_197F98);
        if ( players_197F98[(int16_t)v49].eliminated )
          goto LABEL_67;
        v25 = 21 * v43;
        LOWORD(v24) = *(uint8_t *)(a1 + 21 * v43);
        v54 = v24;
        v26 = (uint8_t *)(a1 + 21 * v23);
        LOWORD(v39) = *v26;
        v50 = v39;
        v27 = v54 - v39;
        v47 = v27;
        LOWORD(v27) = *(uint8_t *)(a1 + 21 * v43 + 2);
        v50 = v27;
        LOWORD(v27) = v26[2];
        v54 = v27;
        v28 = v50 - v27;
        v48 = v28;
        LOWORD(v28) = *(uint8_t *)(a1 + 21 * v43 + 4);
        v54 = v28;
        LOWORD(v28) = v26[4];
        v50 = v28;
        v29 = v54 - v28;
        v46 = v29;
        LOWORD(v29) = *(uint8_t *)(a1 + 21 * v43 + 7);
        v50 = v29;
        LOWORD(v29) = v26[7];
        v54 = v29;
        v30 = v50 - v29;
        v45 = v30;
        LOWORD(v30) = *(uint8_t *)(a1 + 21 * v43 + 12);
        v54 = v30;
        LOWORD(v30) = v26[12];
        v50 = v30;
        v31 = v54 - v30;
        v52 = v31;
        LOWORD(v31) = *(uint8_t *)(a1 + 21 * v43 + 14);
        v54 = v31;
        LOWORD(v31) = v26[14];
        v50 = v31;
        v32 = v54 - v31;
        v51 = v32;
        LOWORD(v32) = *(uint8_t *)(a1 + 21 * v43 + 16);
        v50 = v32;
        LOWORD(v32) = v26[16];
        LOWORD(v25) = *(_WORD *)(a1 + 21 * v43 + 17);
        v54 = v32;
        LOWORD(v25) = v25 - *(_WORD *)(v26 + 17);
        v53 = v25;
        v55 = v50 - v32;
        if ( v47 <= 0 )
        {
          if ( v47 )
            goto LABEL_27;
          v44 = Random_1247A0(2u);
          v33 = v44 - 1;
        }
        else if ( v21[v43 + 1412] )
        {
          v33 = 3 * v47;
        }
        else
        {
          v33 = v47;
        }
        v26[1] += v33;
LABEL_27:
        if ( v48 <= 0 )
        {
          if ( !v48 )
          {
            v44 = Random_1247A0(2u);
            *(_BYTE *)(a1 + 21 * v23 + 3) += v44 - 1;
          }
        }
        else if ( v21[(int16_t)v49 + 1412] )
        {
          *(_BYTE *)(a1 + 21 * v23 + 3) += 3 * v48;
        }
        else
        {
          *(_BYTE *)(a1 + 21 * v23 + 3) += v48;
        }
        if ( v46 <= 0 )
        {
          if ( !v46 )
          {
            v44 = Random_1247A0(2u);
            *(_BYTE *)(a1 + 21 * v23 + 5) += v44 - 1;
          }
        }
        else if ( v21[(int16_t)v49 + 1412] )
        {
          *(_BYTE *)(a1 + 21 * v23 + 5) += 3 * v46;
        }
        else
        {
          *(_BYTE *)(a1 + 21 * v23 + 5) += v46;
        }
        if ( v45 > 0 && v21[(int16_t)v49 + 1412] )
          *(_BYTE *)(a1 + 21 * v23 + 8) += v45;
        if ( v52 <= 0 )
        {
          if ( v52 )
            goto LABEL_49;
          v34 = a1 + 21 * v23;
          v44 = Random_1247A0(2u);
          v35 = v44 - 1;
        }
        else
        {
          if ( !v21[(int16_t)v49 + 1412] )
          {
            *(_BYTE *)(a1 + 21 * v23 + 13) += v52;
            goto LABEL_49;
          }
          v34 = a1 + 21 * v23;
          v35 = 3 * v52;
        }
        *(_BYTE *)(v34 + 13) += v35;
LABEL_49:
        if ( v51 <= 0 )
        {
          if ( !v51 )
          {
            v44 = Random_1247A0(2u);
            *(_BYTE *)(a1 + 21 * v23 + 15) += v44 - 1;
          }
        }
        else if ( v21[(int16_t)v49 + 1412] )
        {
          *(_BYTE *)(a1 + 21 * v23 + 15) += 3 * v51;
        }
        else
        {
          *(_BYTE *)(a1 + 21 * v23 + 15) += v51;
        }
        if ( v21[(int16_t)v49 + 1412] )
        {
          v56 = 1;
          ++*(_BYTE *)(a1 + 21 * v23 + 10);
          if ( (int16_t)v55 > 0 && (int16_t)v53 > 0 )
          {
            v36 = (int16_t)v53 * (int16_t)v55 / 20;
            goto LABEL_63;
          }
          if ( (int16_t)v55 > 0 )
          {
            v36 = (int)((int16_t)v55
                      - (__CFSHL__((uint64_t)(int16_t)v55 >> 32, 2)
                       + 4 * ((uint64_t)(int16_t)v55 >> 32))) >> 2;
            goto LABEL_63;
          }
          if ( (int16_t)v53 > 0 )
          {
            LOWORD(v36) = (int16_t)v53 / 5;
LABEL_63:
            v56 = v36;
          }
          if ( !v56 )
            v56 = 1;
          *(_BYTE *)(a1 + 21 * v23 + 19) += v56;
        }
LABEL_67:
        v37 = v21[40];
        if ( v37 )
        {
          if ( v37 <= 1u )
          {
            ++*(_BYTE *)(a1 + 21 * v23 + 1);
          }
          else if ( v37 != 3 )
          {
            goto LABEL_73;
          }
          ++*(_BYTE *)(a1 + 21 * v23 + 5);
        }
LABEL_73:
        if ( v21[39] == 2 )
        {
          v38 = 21 * v23;
          ++*(_BYTE *)(a1 + v38 + 1);
          ++*(_BYTE *)(a1 + v38 + 5);
        }
      }
    }
    return result;
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D916: using guessed type int dword_17D916;
// 17E07F: using guessed type int16_t word_17E07F;
// 17F80D: using guessed type int16_t word_17F80D[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000DCA69) --------------------------------------------------------
void sub_DCA69()
{
  uint8_t *v0; // ebx
  _BYTE v1[168]; // [esp+0h] [ebp-A8h] BYREF

  dword_1AA1D0 = (int)v1;
  sub_DC47C((int)v1);
  v0 = (uint8_t *)((uint8_t*)players_197F98 + 3753 * numPlayers_199998);
  while ( (unsigned int)v0 > (uint8_t*)players_197F98 )
  {
    v0 -= 3753;
    if ( !v0[36] && v0[40] != 100 )
    {
      sub_DC288(v0);
      if ( v0[341] == 3 && !v0[2269] )
        sub_5B0AA((int)((uint8_t*)v0 - (uint8_t*)players_197F98) / 3753);
    }
  }
  dword_1AA1D0 = 0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1AA1D0: using guessed type int dword_1AA1D0;


//----- (000DCAEE) --------------------------------------------------------
int sub_DCAEE( int a1)
{
  int v2; // edx
  int v3; // eax
  int v4; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 83;
  v3 = 1909;
  v4 = 0;
  do
  {
    --v2;
    v3 -= 23;
    if ( *(_BYTE *)(v2 + 3753 * a1 + (uint8_t*)players_197F98 + 196) == 3 && v4 < *(int *)((char *)&dword_17D916 + v3) )
      v4 = *(int *)((char *)&dword_17D916 + v3);
  }
  while ( v2 > 0 );
  return v4 / 25;
}
// 17D916: using guessed type int dword_17D916;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DCB47) --------------------------------------------------------
int sub_DCB47(int a1, int a2)
{
  int v2; // ecx
  unsigned int v3; // ebx
  uint8_t v4; // al
  int16_t v6; // [esp+0h] [ebp-Ch]

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  v6 = a1;   /* wave 181: v6 saved by the prologue (push eax) */
  v2 = 0;
  v3 = ((uint8_t*)stars_19306C) + 113 * numStars_19999A;
  while ( v3 > ((uint8_t*)stars_19306C) )
  {
    v4 = *(_BYTE *)(v3 - 57);
    v3 -= 113;
    if ( ((uint8_t)(1 << a2) & v4) != 0 )
    {
      if ( ((uint8_t)(1 << v6) & v4) != 0 )
      {
        v2 += 5;
      }
      else if ( IsStarInPlayerRange_FF666(v3, v6) )
      {
        ++v2;
      }
    }
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000DCBB0) --------------------------------------------------------
void sub_DCBB0()
{
  _BYTE *v0; // eax
  char *v1; // edx
  char *v2; // ebx
  char v3; // [esp+0h] [ebp-4h]

  v0 = (_BYTE *)(3753 * numPlayers_199998 + (uint8_t*)players_197F98);
  v1 = v0 + 2207;
  v2 = v0 + 2238;
  while ( (unsigned int)v0 > (uint8_t*)players_197F98 )
  {
    v0 -= 3753;
    v1 -= 3753;
    v2 -= 3753;
    if ( v0[2269] )
    {
      if ( !v0[2270] )
      {
        v3 = v0[2207];
        qmemcpy(v1, v2, 0x1Fu);
        v0[2270] = 1;
        v0[2207] = v3;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDCA62 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000DCC31) --------------------------------------------------------
char sub_DCC31(int a1, int a2)
{
  int16_t v3; // ax
  char v4; // cl
  int16_t v5; // si

  v3 = numPlayers_199998;
  v4 = 0;
  v5 = 0;
  while ( v3 > 0 )
  {
    if ( *(_BYTE *)(--v3 + a1 + 1583) )
      v5 += *(_WORD *)(2 * v3 + a1 + 1444);
  }
  if ( v5 >= 0 && (int16_t)CalcTradeTreatyBase_101B3C(a1, a2) < *(int16_t *)(a1 + 178) )
    return 1;
  return v4;
}
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000DCC83) --------------------------------------------------------
char sub_DCC83(int a1, int a2)
{
  int16_t v3; // ax
  int16_t v4; // si

  v3 = numPlayers_199998;
  v4 = 0;
  while ( v3 > 0 )
  {
    if ( *(_BYTE *)(--v3 + a1 + 1591) )
      v4 += *(_WORD *)(2 * v3 + a1 + 1478);
  }
  if ( v4 >= 0 )
  {
    /* wave 184: DCCC3 cmp ax, [ebx+0ACh]; jmp DCC78 (jge -> al = 0, else al = 1) */
    return sub_101C93(a1, a2) < *(int16_t *)(a1 + 172);
  }
  return 0;   /* DCCB7 jl DCC7C - cl = 0 */
}
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000DCCCC) --------------------------------------------------------
int sub_DCCCC(char *a1)
{
  int v2; // eax
  int v3; // edi
  int v4; // esi
  int v5; // ecx
  int v6; // eax
  int v7; // eax
  int v9; // [esp+4h] [ebp-14h]
  int v10; // [esp+8h] [ebp-10h]
  int v11; // [esp+Ch] [ebp-Ch]
  char v12; // [esp+14h] [ebp-4h]

  v11 = *a1;
  v2 = 113 * planets_1930D4[*((int16_t *)a1 + 1)].star;
  v3 = v2 + ((uint8_t*)stars_19306C);
  v4 = *(char *)(v2 + ((uint8_t*)stars_19306C) + v11 + 66);
  v10 = -1;
  if ( v4 != -1 )
  {
    v5 = v3 + 10;
    v12 = 0;
    v9 = v2 + ((uint8_t*)stars_19306C);
    do
    {
      v6 = *(int16_t *)(v5 + 72);
      v5 -= 2;
      if ( v6 != -1 )
      {
        v7 = planets_1930D4[v6].colony;
        if ( v7 != -1 && (int8_t)colonies_192B18[v7].owner == v11 && (int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361 != v7 )
          v12 = 1;
      }
    }
    while ( v5 != v9 );
    if ( !v12 )
    {
      if ( (int8_t)leaderTable_1930DC[v4].eta <= 0 )
      {
        DetachLeader_941C6(v4, v3);
        v10 = v4;
      }
      else
      {
        UnassignLeader_944A3(v4, v3);
      }
      *(_BYTE *)(v11 + v3 + 66) = -1;
    }
  }
  return v10;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;


//----- (000DCDAC) --------------------------------------------------------
void DestroyColony_DCDAC(char *a1, int a2)
{
  int16_t v3; // si
  _BYTE *v4; // eax
  /* wave 182: v5..v9 are one 18-byte record in the frame (ebp-18h) */
  _BYTE blkDCDAC_v5[18];
#define v5 (*(int *)(blkDCDAC_v5 + 0))
#define v6 (*(int *)(blkDCDAC_v5 + 4))
#define v7 (*(int *)(blkDCDAC_v5 + 8))
#define v8 (*(int *)(blkDCDAC_v5 + 12))
#define v9 (*(int16_t *)(blkDCDAC_v5 + 16))
  int v10; // [esp+14h] [ebp-4h]

  v10 = 113 * planets_1930D4[*((int16_t *)a1 + 1)].star + ((uint8_t*)stars_19306C);
  EndColonyEvents_2401F((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
  v3 = sub_DCCCC(a1);
  if ( a2 != -1 )
  {
    v5 = v6 = v7 = v8 = v9 = 0;   /* wave 184: was memset(&v5, 0, 18) - the 18-byte message is 5 separate locals here */
    LOBYTE(v5) = 7;
    HIWORD(v5) = *((_WORD *)a1 + 1);
    LOWORD(v6) = a2;
    HIWORD(v6) = v3;
    LOBYTE(v7) = a1[6];
    AddTurnMessage_EF629(v5, v6, v7, v8, v9, *a1);
  }
  if ( players_197F98[*a1].homePlayerId == *((_WORD *)a1 + 1) )
    sub_ECB65(*a1, (int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
  ClearBuildQueue_B20A1((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
  planets_1930D4[*((int16_t *)a1 + 1)].colony = -1;
  memset(a1, 0, 361);
  *a1 = -1;
  v4 = (_BYTE *)v10;
  *((_WORD *)a1 + 1) = -1;
  UpdateStarSummary_E5296(v4);
#undef v5
#undef v6
#undef v7
#undef v8
#undef v9
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DCEBD) --------------------------------------------------------
int sub_DCEBD(char *a1, char *a2, int a3)
{
  int v5; // edi
  int result; // eax
  int v7; // ebx
  char *v8; // edi
  signed int v9; // edx
  int v10; // edi
  int v11; // ebx
  char *v12; // eax
  signed int v13; // ebx
  int v14; // ebx
  int v15; // eax
  int v16; // ebx
  int v17; // eax
  int v18; // ebx
  _BYTE v19[52]; // [esp+0h] [ebp-44h]
  int v20; // [esp+34h] [ebp-10h]
  _BYTE *v21; // [esp+38h] [ebp-Ch]
  signed int v22; // [esp+3Ch] [ebp-8h]
  unsigned int v23; // [esp+40h] [ebp-4h]

  v20 = a3;
  v5 = 3753 * *a1;
  result = 0;
  v23 = 0;
  v21 = (_BYTE *)(v5 + (uint8_t*)players_197F98);
  v7 = 49;
  v22 = 0;
  v8 = a1 + 49;
  do
  {
    --v8;
    --v7;
    if ( v8[310] && v7 != 9   /* 1.50 DCF01, DCF06, DCF0B, DCF10: 1Ah, 1Bh, 2Ah, 2Fh -> 8 */
      && (g_orion150 || v7 != 26 && v7 != 27 && v7 != 42 && v7 != 47) && v7 != 8 && v7 != 40 && v7 != 41 )
    {
      v9 = v22++;
      v19[v9] = v7;
    }
  }
  while ( v7 > 0 );
  v10 = *((int16_t *)a1 + 152);
  v11 = *((int16_t *)a1 + 153);
  v23 += v22;
  v23 += v10 + v11;
  if ( *(_WORD *)(a1 + 293) )
    ++v23;
  if ( a1[10] == 1 )
  {
    if ( !v23 )
    {
      v12 = &a1[2 * (*((_DWORD *)a1 + 3) & 0xF)];
      if ( *((int16_t *)v12 + 90) > 100 )
      {
        *((_WORD *)v12 + 90) -= 100;
      }
      else
      {
        ++*((_WORD *)a2 + 6);
        *(_WORD *)&a1[2 * (*((_DWORD *)a1 + 3) & 0xF) + 180] = 0;
        a1[10] = 0;
        if ( a1[319] )
          RemoveColonyBuilding_145EA((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361, 9u, v10);
        a2[66] = 1;
        *(_WORD *)(3753 * *a1 + (uint8_t*)players_197F98 + 2 * *a2 + 1791) += 10;
      }
      result = 1;
      a2[65] = 1;
    }
  }
  else
  {
    v23 += (uint8_t)a1[10];
  }
  if ( !result && v23 )
  {
    v13 = Random_1247A0(v23) - 1;
    if ( v13 < v22 )
    {
      /* 1.50 0DD021, 0DD03B: sub_1E085C / 1E087B - the last building of an empty colony counts as
         the colony destroyed (loc_DCFBA) */
      int last150 = g_orion150 && !a1[10] && v22 == 1;

      RemoveColonyBuilding_145EA((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361, (uint8_t)v19[v13], (uint8_t)v19[v13]);
      a2[(uint8_t)v19[v13] + 14] = 1;
      if ( last150 )
      {
        a2[66] = 1;
        *(_WORD *)(3753 * *a1 + (uint8_t*)players_197F98 + 2 * *a2 + 1791) += 10;
      }
LABEL_46:
      result = 1;
      a2[65] = 1;
      return result;
    }
    v14 = v13 - v22;
    v15 = *((int16_t *)a1 + 152);
    if ( v14 >= v15 )
    {
      v16 = v14 - v15;
      v17 = *((int16_t *)a1 + 153);
      if ( v16 >= v17 )
      {
        v18 = v16 - v17;
        if ( v18 >= *(int16_t *)(a1 + 293) )
        {
          ++*((_WORD *)a2 + 6);
          *(_DWORD *)&a1[4 * v18 + 12] = *(_DWORD *)&a1[4 * (uint8_t)--a1[10] + 12];
          ++*(_WORD *)((uint8_t*)players_197F98 + 3753 * *a1 + 2 * *a2 + 1791);
        }
        else
        {
          *(_WORD *)(a2 + 67) = *(_WORD *)(a1 + 293);
          *(_WORD *)(a1 + 293) = 0;
        }
        goto LABEL_46;
      }
      result = 2;
      if ( v21[303] == 3 )
        result = 3;
      if ( v21[2218] )
        ++result;
      if ( result <= v20 )
      {
        --*((_WORD *)a1 + 153);
        a2[65] = 1;
        ++*((_WORD *)a2 + 5);
        return result;
      }
    }
    else
    {
      result = 1;
      if ( v21[423] == 3 )
        result = 2;
      if ( v21[2218] )
        ++result;
      if ( result <= v20 )
      {
        --*((_WORD *)a1 + 152);
        a2[65] = 1;
        ++*((_WORD *)a2 + 4);
        return result;
      }
    }
    return 0;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DD13E) --------------------------------------------------------
void sub_DD13E(char *a1, char *a2)
{
  int v3; // esi
  int v4; // edi
  char *v5; // ecx
  int v6; // eax
  signed int v7; // ecx
  signed int v8; // ecx
  signed int v9; // ecx
  int v10; // esi
  char v11; // cl
  char *v12; // eax
  int v13; // eax
  int v14; // [esp+0h] [ebp-4h]

  v3 = (uint8_t)a1[10];
  v14 = -1;
  v4 = 0;
  v5 = &a1[4 * v3];
  while ( v3 > 0 )
  {
    v6 = *((_DWORD *)v5 + 2);
    v5 -= 4;
    --v3;
    if ( (v6 & 0xF) != 8 && Random_1247A0(++v4) == 1 )
      v14 = v3;
  }
  if ( v14 >= 0 )
  {
    a2[65] = 1;
    if ( (uint8_t)a1[10] >= 2u )
    {
      v7 = (uint8_t)a1[10];
      if ( (int)Random_1247A0(v7 + *((int16_t *)a1 + 152) + *((int16_t *)a1 + 153)) <= v7 )
      {
        ++*((_WORD *)a2 + 6);
        ++*(_WORD *)(a2 + 63);
        *(_DWORD *)&a1[4 * v14 + 12] = *(_DWORD *)&a1[4 * (uint8_t)--a1[10] + 12];
        ++*(_WORD *)(3753 * *a1 + (uint8_t*)players_197F98 + 2 * *a2 + 1791);
        goto LABEL_25;
      }
      if ( *((_WORD *)a1 + 152) )
      {
        v8 = *((int16_t *)a1 + 152);
        if ( (int)Random_1247A0(v8 + *((int16_t *)a1 + 153)) <= v8 )
          goto LABEL_12;
      }
LABEL_13:
      --*((_WORD *)a1 + 153);
      ++*((_WORD *)a2 + 5);
      goto LABEL_25;
    }
    if ( *((_WORD *)a1 + 152) )
    {
      v9 = *((int16_t *)a1 + 152);
      if ( (int)Random_1247A0(v9 + *((int16_t *)a1 + 153)) <= v9 )
      {
LABEL_12:
        --*((_WORD *)a1 + 152);
        ++*((_WORD *)a2 + 4);
        goto LABEL_25;
      }
    }
    if ( *((_WORD *)a1 + 153) )
      goto LABEL_13;
    if ( *(int16_t *)&a1[2 * (*((_DWORD *)a1 + 3) & 0xF) + 180] > 100 )
    {
      v13 = *(_DWORD *)&a1[4 * v14 + 12] & 0xF;
      *(_WORD *)&a1[2 * v13 + 180] -= 100;
    }
    else
    {
      ++*((_WORD *)a2 + 6);
      ++*(_WORD *)(a2 + 63);
      v10 = 49;
      v11 = 0;
      *(_WORD *)&a1[2 * (*((_DWORD *)a1 + 3) & 0xF) + 180] = 0;
      v12 = a1 + 49;
      a1[10] = 0;
      do
      {
        if ( v10 <= 0 )
          goto LABEL_20;
        --v12;
        --v10;
      }
      while ( !v12[310] );
      v11 = 1;
LABEL_20:
      if ( !v11 )
      {
        a2[66] = 1;
        *(_WORD *)(3753 * *a1 + (uint8_t*)players_197F98 + 2 * *a2 + 1791) += 10;
      }
    }
  }
LABEL_25:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDCEB7 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DD2F2) --------------------------------------------------------
void sub_DD2F2(int a1)
{
  int v2; // edi
  int v3; // esi
  int v4; // eax
  char *v5; // [esp+0h] [ebp-4h]

  v2 = *(int16_t *)(a1 + 6);
  v5 = (char *)(361 * *(uint8_t *)(a1 + 1) + (uint8_t*)colonies_192B18);
  v3 = *(int16_t *)(a1 + 3);
  while ( v3 + v2 > 0 )
  {
    if ( v2 )
    {
      sub_DD13E(v5, (char *)a1);
      --v2;
    }
    else
    {
      v4 = sub_DCEBD(v5, (char *)a1, v3);
      if ( v4 )
      {
        v3 -= v4;
        *(_DWORD *)(a1 + 69) += v4;
      }
      else
      {
        v3 = 0;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDCDA5 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000DD351) --------------------------------------------------------
int sub_DD351( int a1, char *a2)
{
  int v3; // eax
  int result; // eax

  if ( *(_DWORD *)(dword_1AA250 + 1148) == 14 )
  {
    memmove(dword_1AA250, dword_1AA250 + 82, 1066);
    *(_DWORD *)(dword_1AA250 + 1148) = 13;
  }
  v3 = dword_1AA250;
  *(_BYTE *)(82 * *(_DWORD *)(dword_1AA250 + 1148) + dword_1AA250) = a1;
  strcpy((char *)(82 * *(_DWORD *)(v3 + 1148) + v3 + 1), a2);
  result = dword_1AA250;
  ++*(_DWORD *)(dword_1AA250 + 1148);
  return result;
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 1AA250: using guessed type int dword_1AA250;


//----- (000DD3B8) --------------------------------------------------------
int sub_DD3B8(char *a1)
{
  int result; // eax
  int v3; // eax
  int v4; // [esp+0h] [ebp-8h]
  int v5; // [esp+4h] [ebp-4h]

  v5 = numPlayers_199998;
  result = 3753 * numPlayers_199998;
  v4 = result;
  while ( v4 > 0 )
  {
    v4 -= 3753;
    result = v4 + (uint8_t*)players_197F98;
    --v5;
    if ( *(_BYTE *)(v4 + (uint8_t*)players_197F98 + 40) == 100 )
    {
      v3 = NetSendMessage_F6816(*(int16_t *)(v4 + (uint8_t*)players_197F98 + 43), 39, (int)a1, strlen(a1) + 1);
      result = ServiceAudioTick_FE8BE(v3, 0, 0, 0);
    }
  }
  return result;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000DD42A) --------------------------------------------------------
void sub_DD42A(char *a1)
{
  unsigned int v2; // kr04_4
  int16_t v3; // ax
  int v4; // eax
  int v5; // [esp+0h] [ebp-Ch]
  _BYTE *v6; // [esp+4h] [ebp-8h]
  int v7; // [esp+8h] [ebp-4h]

  v5 = numPlayers_199998;
  v6 = a1 + 80;
  v7 = 3753 * numPlayers_199998;
  while ( v7 > 0 )
  {
    v7 -= 3753;
    --v5;
    if ( *(_BYTE *)(v7 + (uint8_t*)players_197F98 + 40) == 100 )
    {
      v2 = strlen(a1) + 1;
      v3 = v2 - 1;
      if ( (int)(v2 - 1) > 80 )
      {
        v3 = 80;
        *v6 = 0;
      }
      v4 = NetSendMessage_F6816(*(int16_t *)(v7 + (uint8_t*)players_197F98 + 43), 45, (int)a1, v3 + 1);
      ServiceAudioTick_FE8BE(v4, 0, 0, 0);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDD423 je epilog funkce */
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000DD4FD) --------------------------------------------------------
unsigned int sub_DD4FD(char *a1)
{
  dword_1AA31C = (int)a1;
  dword_1AA32C = (int)&a1[strlen(a1) + 1];
  dword_1AA2FC = strlen((char *)dword_1AA32C) + 1 + dword_1AA32C;
  dword_1AA308 = strlen((char *)dword_1AA2FC) + 1 + dword_1AA2FC;
  dword_1AA320 = strlen((char *)dword_1AA308) + 1 + dword_1AA308;
  dword_1AA314 = strlen((char *)dword_1AA320) + 1 + dword_1AA320;
  dword_1AA30C = strlen((char *)dword_1AA314) + 1 + dword_1AA314;
  dword_1AA328 = strlen((char *)dword_1AA30C) + 1 + dword_1AA30C;
  dword_1AA324 = strlen((char *)dword_1AA328) + 1 + dword_1AA328;
  dword_1AA310 = strlen((char *)dword_1AA324) + 1 + dword_1AA324;
  dword_1AA304 = strlen((char *)dword_1AA310) + 1 + dword_1AA310;
  dword_1AA33C = strlen((char *)dword_1AA304) + 1 + dword_1AA304;
  dword_1AA318 = strlen((char *)dword_1AA33C) + 1 + dword_1AA33C;
  dword_1AA300 = strlen((char *)dword_1AA318) + 1 + dword_1AA318;
  dword_1AA2F4 = strlen((char *)dword_1AA300) + 1 + dword_1AA300;
  dword_1AA2F8 = strlen((char *)dword_1AA2F4) + 1 + dword_1AA2F4;
  dword_1AA330 = strlen((char *)dword_1AA2F8) + 1 + dword_1AA2F8;
  dword_1AA338 = strlen((char *)dword_1AA330) + 1 + dword_1AA330;
  dword_1AA334 = strlen((char *)dword_1AA338) + 1 + dword_1AA338;
  dword_1AA340 = strlen((char *)dword_1AA334) + 1 + dword_1AA334;
  dword_1AA2D0 = strlen((char *)dword_1AA340) + 1 + dword_1AA340;
  dword_1AA2E4 = strlen((char *)dword_1AA2D0) + 1 + dword_1AA2D0;
  dword_1AA290 = strlen((char *)dword_1AA2E4) + 1 + dword_1AA2E4;
  dword_1AA2CC = strlen((char *)dword_1AA290) + 1 + dword_1AA290;
  dword_1AA2EC = strlen((char *)dword_1AA2CC) + 1 + dword_1AA2CC;
  dword_1AA294 = strlen((char *)dword_1AA2EC) + 1 + dword_1AA2EC;
  dword_1AA2A8 = strlen((char *)dword_1AA294) + 1 + dword_1AA294;
  dword_1AA2BC = strlen((char *)dword_1AA2A8) + 1 + dword_1AA2A8;
  dword_1AA2C4 = strlen((char *)dword_1AA2BC) + 1 + dword_1AA2BC;
  dword_1AA2E8 = strlen((char *)dword_1AA2C4) + 1 + dword_1AA2C4;
  dword_1AA2C8 = strlen((char *)dword_1AA2E8) + 1 + dword_1AA2E8;
  dword_1AA2D4 = strlen((char *)dword_1AA2C8) + 1 + dword_1AA2C8;
  dword_1AA2B0 = strlen((char *)dword_1AA2D4) + 1 + dword_1AA2D4;
  dword_1AA2B8 = strlen((char *)dword_1AA2B0) + 1 + dword_1AA2B0;
  dword_1AA2A4 = strlen((char *)dword_1AA2B8) + 1 + dword_1AA2B8;
  dword_1AA298 = strlen((char *)dword_1AA2A4) + 1 + dword_1AA2A4;
  dword_1AA2AC = strlen((char *)dword_1AA298) + 1 + dword_1AA298;
  dword_1AA2D8 = strlen((char *)dword_1AA2AC) + 1 + dword_1AA2AC;
  dword_1AA29C = strlen((char *)dword_1AA2D8) + 1 + dword_1AA2D8;
  dword_1AA2C0 = strlen((char *)dword_1AA29C) + 1 + dword_1AA29C;
  dword_1AA2DC = strlen((char *)dword_1AA2C0) + 1 + dword_1AA2C0;
  dword_1AA2A0 = strlen((char *)dword_1AA2DC) + 1 + dword_1AA2DC;
  dword_1AA2E0 = strlen((char *)dword_1AA2A0) + 1 + dword_1AA2A0;
  dword_1AA2F0 = strlen((char *)dword_1AA2E0) + 1 + dword_1AA2E0;
  dword_1AA2B4 = strlen((char *)dword_1AA2F0) + 1 + dword_1AA2F0;
  dword_1AA260 = strlen((char *)dword_1AA2B4) + 1 + dword_1AA2B4;
  dword_1AA288 = strlen((char *)dword_1AA260) + 1 + dword_1AA260;
  dword_1AA258 = strlen((char *)dword_1AA288) + 1 + dword_1AA288;
  dword_1AA28C = strlen((char *)dword_1AA258) + 1 + dword_1AA258;
  dword_1AA270 = strlen((char *)dword_1AA28C) + 1 + dword_1AA28C;
  dword_1AA264 = strlen((char *)dword_1AA270) + 1 + dword_1AA270;
  dword_1AA274 = strlen((char *)dword_1AA264) + 1 + dword_1AA264;
  dword_1AA284 = strlen((char *)dword_1AA274) + 1 + dword_1AA274;
  dword_1AA254 = strlen((char *)dword_1AA284) + 1 + dword_1AA284;
  dword_1AA26C = strlen((char *)dword_1AA254) + 1 + dword_1AA254;
  dword_1AA280 = strlen((char *)dword_1AA26C) + 1 + dword_1AA26C;
  dword_1AA27C = strlen((char *)dword_1AA280) + 1 + dword_1AA280;
  dword_1AA268 = strlen((char *)dword_1AA27C) + 1 + dword_1AA27C;
  dword_1AA278 = strlen((char *)dword_1AA268) + 1 + dword_1AA268;
  dword_1AA25C = strlen((char *)dword_1AA278) + 1 + dword_1AA278;
  return dword_1AA25C + strlen((char *)dword_1AA25C) + 1;
}
// 1AA254: using guessed type int dword_1AA254;
// 1AA258: using guessed type int dword_1AA258;
// 1AA25C: using guessed type int dword_1AA25C;
// 1AA260: using guessed type int dword_1AA260;
// 1AA264: using guessed type int dword_1AA264;
// 1AA268: using guessed type int dword_1AA268;
// 1AA26C: using guessed type int dword_1AA26C;
// 1AA270: using guessed type int dword_1AA270;
// 1AA274: using guessed type int dword_1AA274;
// 1AA278: using guessed type int dword_1AA278;
// 1AA27C: using guessed type int dword_1AA27C;
// 1AA280: using guessed type int dword_1AA280;
// 1AA284: using guessed type int dword_1AA284;
// 1AA288: using guessed type int dword_1AA288;
// 1AA28C: using guessed type int dword_1AA28C;
// 1AA290: using guessed type int dword_1AA290;
// 1AA294: using guessed type int dword_1AA294;
// 1AA298: using guessed type int dword_1AA298;
// 1AA29C: using guessed type int dword_1AA29C;
// 1AA2A0: using guessed type int dword_1AA2A0;
// 1AA2A4: using guessed type int dword_1AA2A4;
// 1AA2A8: using guessed type int dword_1AA2A8;
// 1AA2AC: using guessed type int dword_1AA2AC;
// 1AA2B0: using guessed type int dword_1AA2B0;
// 1AA2B4: using guessed type int dword_1AA2B4;
// 1AA2B8: using guessed type int dword_1AA2B8;
// 1AA2BC: using guessed type int dword_1AA2BC;
// 1AA2C0: using guessed type int dword_1AA2C0;
// 1AA2C4: using guessed type int dword_1AA2C4;
// 1AA2C8: using guessed type int dword_1AA2C8;
// 1AA2CC: using guessed type int dword_1AA2CC;
// 1AA2D0: using guessed type int dword_1AA2D0;
// 1AA2D4: using guessed type int dword_1AA2D4;
// 1AA2D8: using guessed type int dword_1AA2D8;
// 1AA2DC: using guessed type int dword_1AA2DC;
// 1AA2E0: using guessed type int dword_1AA2E0;
// 1AA2E4: using guessed type int dword_1AA2E4;
// 1AA2E8: using guessed type int dword_1AA2E8;
// 1AA2EC: using guessed type int dword_1AA2EC;
// 1AA2F0: using guessed type int dword_1AA2F0;
// 1AA2F4: using guessed type int dword_1AA2F4;
// 1AA2F8: using guessed type int dword_1AA2F8;
// 1AA2FC: using guessed type int dword_1AA2FC;
// 1AA300: using guessed type int dword_1AA300;
// 1AA304: using guessed type int dword_1AA304;
// 1AA308: using guessed type int dword_1AA308;
// 1AA30C: using guessed type int dword_1AA30C;
// 1AA310: using guessed type int dword_1AA310;
// 1AA314: using guessed type int dword_1AA314;
// 1AA318: using guessed type int dword_1AA318;
// 1AA31C: using guessed type int dword_1AA31C;
// 1AA320: using guessed type int dword_1AA320;
// 1AA324: using guessed type int dword_1AA324;
// 1AA328: using guessed type int dword_1AA328;
// 1AA32C: using guessed type int dword_1AA32C;
// 1AA330: using guessed type int dword_1AA330;
// 1AA334: using guessed type int dword_1AA334;
// 1AA338: using guessed type int dword_1AA338;
// 1AA33C: using guessed type int dword_1AA33C;
// 1AA340: using guessed type int dword_1AA340;


//----- (000DD9F2) --------------------------------------------------------
int GetColonyLeader_DD9F2(char *a1)
{
  int result; // eax

  result = *(char *)(113 * planets_1930D4[*((int16_t *)a1 + 1)].star + ((uint8_t*)stars_19306C) + *a1 + 66);
  if ( result != -1 )
  {
    if ( leaderTable_1930DC[result].eta )
      return -1;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;


//----- (000DDA36) --------------------------------------------------------
char *FormatSignedFraction_DDA36(int a1, int a2)
{
  int v2; // ebx
  int v3; // esi
  int v4; // edi
  int i; // ebx
  char *v6; // [esp+4h] [ebp-4h]

  v2 = a1;
  if ( a1 >= 0 )
  {
    byte_1AA344 = 43;
  }
  else
  {
    byte_1AA344 = 45;
    v2 = -a1;
  }
  v6 = (char *)&unk_1AA345 + sprintf(&unk_1AA345, "%d", v2 / a2);
  v3 = v2 % a2;
  if ( v2 % a2 )
  {
    v4 = 1;
    for ( i = 10; a2 * (v3 * i / a2) != v3 * i && v4 < 5; i *= 10 )
      ++v4;
    if ( i )
      sprintf(v6, ".%d", v3 * i / a2);
  }
  return (char *)&byte_1AA344;   /* wave 184: DDACA mov eax, offset byte_1A2344 */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 1AA344: using guessed type char byte_1AA344;


//----- (000DDAD4) --------------------------------------------------------
int sub_DDAD4(int a1)
{
  int v1; // ebx
  int v2; // ecx
  int v3; // edx
  int v5; // eax
  int v6; // eax

  if ( *(_BYTE *)(a1 + 10) >= 2u && !*(_BYTE *)(a1 + 311) )
  {
    v1 = *(uint8_t *)(a1 + 10);
    v2 = -1;
    v3 = a1 + 4 * v1;
    while ( v1 > 0 )
    {
      v5 = *(_DWORD *)(v3 + 8);
      v3 -= 4;
      v6 = v5 & 0xF;
      --v1;
      if ( v6 < 8 )
      {
        if ( v2 == -1 )
        {
          v2 = v6;
        }
        else if ( v6 != v2 )
        {
          return -4;
        }
      }
    }
  }
  return 0;
}


//----- (000DDB25) --------------------------------------------------------
void sub_DDB25(char *a1, char *a2)
{
  int v4; // ecx
  unsigned int v5; // esi
  int v6; // eax
  int v7; // edx
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  char *v13; // edi
  char *v14; // edi
  char *v15; // edi
  char *v16; // [esp+0h] [ebp-2Ch]
  int v17; // [esp+8h] [ebp-24h]
  int v18; // [esp+Ch] [ebp-20h]
  int v19; // [esp+10h] [ebp-1Ch]
  int v20; // [esp+14h] [ebp-18h]
  int v21; // [esp+18h] [ebp-14h]
  int v22; // [esp+1Ch] [ebp-10h]
  int v23; // [esp+20h] [ebp-Ch]
  int v24; // [esp+24h] [ebp-8h]
  int v25; // [esp+28h] [ebp-4h]

  v4 = 3753 * *a1 + (uint8_t*)players_197F98;
  v17 = 0;
  v24 = 0;
  v19 = 0;
  v25 = 0;
  v23 = 0;
  v20 = 0;
  v21 = 0;
  v5 = *(char *)(v4 + 2207) / 2;
  v22 = 0;
  v18 = Hook150_1E2AE8((int)a1, (char *)(uintptr_t)v4);   /* 1.50 DDB8A: call sub_1E2AE8 */
  v16 = (char *)&unk_179F5F;
  a1[7] = byte_DD4C4[*(char *)(v4 + 2207)];
  if ( v5 == 3 )
    goto LABEL_31;
  v6 = GetColonyLeader_DD9F2(a1);
  if ( v6 != -1 )
  {
    v7 = 59 * v6 + leaders_1930DC;
    if ( *(char *)(v7 + 43) < 0 )
    {
      v8 = (3 * (int16_t)GetLeaderLevelForPlayer_94951(v6) + 4) / 2;
LABEL_7:
      v25 = v8;
      goto LABEL_8;
    }
    if ( (*(_BYTE *)(v7 + 43) & 0x40) != 0 )
    {
      v8 = (int16_t)GetLeaderLevelForPlayer_94951(v6) + 1;
      goto LABEL_7;
    }
  }
LABEL_8:
  if ( a1[330] )
    v9 = 4;
  else
    v9 = 0;
  v17 = v9;
  if ( *(_BYTE *)(v4 + 474) == 3 )
    v10 = 4;
  else
    v10 = 0;
  v24 = v10;
  if ( a1[341] )
    v11 = 6;
  else
    v11 = 0;
  v19 = v11;
  if ( players_197F98[*a1].traits[0] / 2 != 3 )
  {
    v12 = *(int16_t *)(v4 + 41);
    if ( v12 == -1 || !colonies_192B18[planets_1930D4[v12].colony].buildings[9] )
      v20 = byte_DD4CC[players_197F98[*a1].traits[0] / 2];
  }
  if ( v5 <= 1 && *(_BYTE *)(v4 + 426) == 3 )
    v23 = 2;
  if ( a1[332] )
  {
    v22 = (uint8_t)byte_DD4CF[*(char *)(v4 + 2207)];
  }
  else if ( a1[312] )
  {
    v21 = (uint8_t)byte_DD4CF[*(char *)(v4 + 2207)];
  }
  else if ( v5 <= 1 )
  {
    v16 = (char *)dword_1AA32C;
  }
  a1[7] += v18 + v25 + v19 + v24 + v17;
  a1[7] += v23;
  a1[7] += v22 + v21;
  a1[7] += v20;
LABEL_31:
  if ( a2 )
  {
    if ( v5 != 3 )
    {
      v13 = &a2[sprintf(a2, "%s", aT1565)];
      v14 = &v13[sprintf(v13, "%s", byte_179F6E)];
      v15 = &v14[sprintf(v14, "\t%+d%%\t%s%s\r", 5 * byte_DD4C4[*(char *)(v4 + 2207)], (char *)dword_1AA308, v16)];
      if ( v20 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v20, (char *)dword_1AA320);
      if ( v18 )
        v15 += sprintf(v15, "\t%d%%\t%s\r", 5 * v18, (char *)dword_1AA314);
      if ( v21 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v21, (char *)off_17EB63);
      if ( v22 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v22, (char *)off_17ECDF);
      if ( v23 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v23, (char *)(intptr_t)off_17E7F0);
      if ( v17 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v17, (char *)off_17ECB9);
      if ( v24 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v24, (char *)(intptr_t)off_17EA60);
      if ( v19 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v19, (char *)off_17ED8A);
      if ( v25 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v25, (char *)dword_1AA328);
      v15 += sprintf(v15, asc_179F93);
      sprintf(v15, "\t%+d%%\t%s\r", 5 * *(char *)(a1 + 7), (char *)(intptr_t)dword_1AA324);   /* wave 184: DDEF6 jmp DEB0E (aDS_4) */
      return;
    }
    strcpy(a2, (char *)dword_1AA2FC);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 17E7F0: using guessed type _UNKNOWN *off_17E7F0;
// 17EA60: using guessed type _UNKNOWN *off_17EA60;
// 17EB63: using guessed type _UNKNOWN *off_17EB63;
// 17ECB9: using guessed type _UNKNOWN *off_17ECB9;
// 17ECDF: using guessed type _UNKNOWN *off_17ECDF;
// 17ED8A: using guessed type _UNKNOWN *off_17ED8A;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA2FC: using guessed type int dword_1AA2FC;
// 1AA308: using guessed type int dword_1AA308;
// 1AA314: using guessed type int dword_1AA314;
// 1AA320: using guessed type int dword_1AA320;
// 1AA324: using guessed type int dword_1AA324;
// 1AA328: using guessed type int dword_1AA328;
// 1AA32C: using guessed type int dword_1AA32C;


//----- (000DDEFB) --------------------------------------------------------
int16_t sub_DDEFB( int a1)
{
  char v2[2000]; // [esp+0h] [ebp-7D0h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_DDB25((char *)(361 * a1 + (uint8_t*)colonies_192B18), v2);
  return ShowTitledMessage_A5EB2(dword_1AA310, (int)v2);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA310: using guessed type int dword_1AA310;


//----- (000DDF2C) --------------------------------------------------------
int sub_DDF2C(int a1, int a2, int a3)
{
  uint8_t v3; // al

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( *(_BYTE *)(a1 + 335) || a2 >= 8 )
    return 4;
  v3 = planets_1930D4[*(int16_t *)(a1 + 2)].gravity;
  if ( !v3 )
  {
    if ( (uint8_t)players_197F98[a2].traits[10] )
      return 4;
    return 3;
  }
  if ( v3 <= 1u )
  {
    if ( !(uint8_t)players_197F98[a2].traits[10] )
      return 4;
    return 3;
  }
  if ( v3 != 2 )
    return a3;
  if ( !(uint8_t)players_197F98[a2].traits[11] )
    return 2;
  return 4;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DDFD3) --------------------------------------------------------
/* wave 181: rewritten from the asm. Returns ebx through loc_E0B48 (`mov eax,
   ebx`); var_8 is a1 (0xDDFDB push eax), which sub_DDF2C gets in eax. For
   a3 == 0 the low word is halved (cwd / sub ax, dx / sar ax, 1). */
int sub_DDFD3(char *a1, int a2, int a3)
{
  int v3; // eax
  int v4; // ebx

  v3 = ((int (*)(char *, int16_t, int16_t, int))funcs_DDFF0[(int16_t)a3])(a1, *a1, *(_DWORD *)a2 & 0xF, 0);
  v4 = v3;
  if ( (int16_t)v3 > 0 )
  {
    if ( (*(_BYTE *)(a2 + 1) & 4) != 0 )
      v4 = 3 * v3;
    else
      v4 = 4 * v3;
    v4 *= sub_DDF2C((int)(intptr_t)a1, (int16_t)(*(_DWORD *)a2 & 0xF), v4);
  }
  if ( !(int16_t)a3 )
    v4 = (v4 & 0xFFFF0000) | (uint16_t)((int16_t)v4 / 2);
  return v4;
}
// 18355C: using guessed type int (*funcs_DDFF0[3])();


//----- (000DE03E) --------------------------------------------------------
int sub_DE03E(int a1, int a2, int a3)
{
  int v4; // edx
  int v5; // edx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 17 * *(int16_t *)(a1 + 2);
  LOWORD(v4) = *(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 11);
  v5 = g_orion150 ? v4 : 2 * v4;   /* 1.50 DE056: nop */
  if ( a3 )
    *(_DWORD *)a3 = (int16_t)v5;
  if ( !(_WORD)v5 && players_197F98[a2].techs[29] == 3 )
  {
    v5 = g_orion150 ? *Hook150_Eseg(0x23CDDD) : 2;   /* 1.50 0DE07E: sub_1E2C4D - byte 23CDDD */
    if ( a3 )
      *(_WORD *)(a3 + 82) = v5;
  }
  if ( (int16_t)v5 > 0 )
  {
    if ( *(_BYTE *)(a1 + 356) )
    {
      v5 += 4;
      if ( a3 )
        *(_WORD *)(a3 + 540) = 4;
    }
    if ( *(_BYTE *)(a1 + 314) )
    {
      int add = g_orion150 ? *Hook150_Eseg(0x23CDDF) : 2;   /* 1.50 0DE0B2: sub_1E2C86 - byte 23CDDF */

      v5 += add;
      if ( a3 )
        *(_WORD *)(a3 + 456) = add;
    }
  }
  return v5;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DE0C6) --------------------------------------------------------
int sub_DE0C6(char *a1, int a2, int a3, int a4)
{
  int16_t v6; // ax
  int16_t v7; // dx
  int v8; // ebx
  int v9; // esi
  uint8_t v10; // al
  int v11; // eax
  int v12; // ebx
  int v14 = 0; // [esp+0h] [ebp-8h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( *a1 != a2 || a4 )
    v6 = sub_DE03E((int)a1, a2, a4);
  else
    v6 = (uint8_t)a1[221];
  LOWORD(v14) = v6;
  if ( v6 > 0 )
  {
    if ( a1 != (char *)dword_183568 || (uint8_t)byte_18356C != a2 || a4 )
    {
      memset(byte_1AA358, 99, sizeof(byte_1AA358));
      dword_183568 = (int)a1;
      byte_18356C = a2;
    }
    if ( !g_orion150 && byte_1AA358[a3] != 99 )   /* 1.50 DE14B: nop */
    {
      LOWORD(v14) = byte_1AA358[a3];
      return v14;
    }
    v7 = 0;
    v8 = 0;
    if ( a3 >= 8 )
    {
      if ( a3 == 8 )
      {
        v7 = 6;
      }
      else if ( a3 == 9 )
      {
        v7 = 4;
      }
      goto LABEL_26;
    }
    v9 = 3753 * a3;
    v7 = *(char *)(v9 + (uint8_t*)players_197F98 + 2209);
    if ( *(_BYTE *)(v9 + (uint8_t*)players_197F98 + 2219) )
    {
      v10 = *(_BYTE *)(dword_183568 + 226);
      if ( v10 >= 5u )
      {
        if ( v10 <= 5u )
        {
LABEL_21:
          v11 = (uint8_t)byte_17D81C[*(uint8_t *)(dword_183568 + 226)];
          v12 = (uint8_t)byte_17D825;
          goto LABEL_20;
        }
        if ( v10 > 6u )
        {
          if ( v10 != 8 )
            goto LABEL_26;
          goto LABEL_21;
        }
LABEL_19:
        v11 = (uint8_t)byte_17D81C[*(uint8_t *)(dword_183568 + 226)];
        v12 = (uint8_t)byte_17D824;
LABEL_20:
        v8 = (g_orion150 ? 1 : 2) * (v12 - v11);   /* 1.50 DE1BC: nop */
        goto LABEL_26;
      }
      if ( v10 == 4 )
      {
        if ( g_orion150 && *Hook150_Eseg(0x23F0A2) == 1 )   /* 1.50 0DE18B: sub_1E441A - byte_17D822 */
        {
          v11 = (uint8_t)byte_17D81C[*(uint8_t *)(dword_183568 + 226)];
          v12 = (uint8_t)byte_17D81C[6];
          goto LABEL_20;
        }
        goto LABEL_19;
      }
    }
LABEL_26:
    if ( a4 )
    {
      *(_WORD *)(a4 + 2 * a3 + 4) = v7;
      *(_DWORD *)(a4 + 546) = v8;
    }
    LOWORD(v14) = v8 + v7 + v14;
    byte_1AA358[a3] = v14;
  }
  return v14;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D824: using guessed type char byte_17D824;
// 17D825: using guessed type char byte_17D825;
// 183568: using guessed type int dword_183568;
// 18356C: using guessed type char byte_18356C;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DE22C) --------------------------------------------------------
/* vlna 89j: VRACI vyrobu jedne pracovni jednotky kolonie. asm konec:
     cmp ax, word ptr [var_4]
     jge locret_DEE17      ; -> vrat EAX tak, jak ho dala funcs_DDFF0
     jmp loc_DEE14         ; loc_DEE14: mov eax, [var_4] -> vrat v6
   IDA z funkce udelala `void` (oba vystupy slila do NO-OP `JUMPOUT`), takze
   volajici `sub_DE280` bral misto vysledku NEINICIALIZOVANOU lokalku
   (`variable 'v13' is possibly undefined`) - akumulator jidla zustal nulovy
   a kolonii vychazela nulova vyroba potravin. */
int sub_DE22C(char *a1, _WORD *a2, int a3, int a4)
{
  int v5r;    // cele EAX z funcs_DDFF0
  int16_t v5; // ax
  int16_t v6; // [esp+4h] [ebp-4h]

  v6 = 0;
  v5r = ((int (*)(char *, int16_t, int16_t, int))funcs_DDFF0[a3])(a1, *a1, *a2 & 0xF, a4);
  v5 = (int16_t)v5r;
  if ( v5 <= 0 && (a3 || a1[221]) )
    v6 = 1;
  if ( v5 < v6 )
    return v6;
  return v5r;
}
// 18355C: using guessed type int (*funcs_DDFF0[3])();


//----- (000DE280) --------------------------------------------------------
int sub_DE280(char *a1, int a2, void *a3)
{
  int v4; // edi
  int v5; // ebx
  _BOOL1 v6; // cl
  int v7; // eax
  int v8; // eax
  _BOOL1 v9; // zf
  int v10; // edi
  char *v11; // edi
  _WORD *v12; // ecx
  int16_t v13; // ax
  int16_t v14; // dx
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int v19; // edx
  int v20; // eax
  int v21; // ebx
  /* wave 182: v23..v35 are one 598-byte record in the frame (ebp-4D4h) */
  _BYTE blkDE280_v23[598];
#define v23 ((_WORD *)(blkDE280_v23 + 0))
#define v24 (*(int *)(blkDE280_v23 + 550))
#define v25 (*(int *)(blkDE280_v23 + 554))
#define v26 (*(int *)(blkDE280_v23 + 558))
#define v27 (*(int *)(blkDE280_v23 + 562))
#define v28 (*(int *)(blkDE280_v23 + 566))
#define v29 (*(int *)(blkDE280_v23 + 570))
#define v30 (*(int *)(blkDE280_v23 + 574))
#define v31 (*(int *)(blkDE280_v23 + 578))
#define v32 (*(int *)(blkDE280_v23 + 582))
#define v33 (*(int *)(blkDE280_v23 + 586))
#define v34 (*(int *)(blkDE280_v23 + 590))
#define v35 (*(int *)(blkDE280_v23 + 594))
  _DWORD v36[150]; // [esp+258h] [ebp-27Ch] BYREF
  void *v37; // [esp+4B0h] [ebp-24h]
  char *v38; // [esp+4B4h] [ebp-20h]
  unsigned int v39; // [esp+4B8h] [ebp-1Ch]
  int v40; // [esp+4BCh] [ebp-18h]
  int v41; // [esp+4C0h] [ebp-14h]
  int v42; // [esp+4C4h] [ebp-10h]
  _BOOL1 v43; // [esp+4C8h] [ebp-Ch]
  _BOOL1 v44; // [esp+4CCh] [ebp-8h]
  char v45; // [esp+4D0h] [ebp-4h]

  v42 = a2;
  v37 = a3;
  v45 = ((int)stars_19306C[planets_1930D4[*((int16_t *)a1 + 1)].star].blockaded >> *a1)
      & 1;
  v4 = GetColonyLeader_DD9F2(a1);
  v39 = players_197F98[*a1].traits[0];
  v5 = 598;
  v6 = (int)v39 / 2 == 3;
  v41 = 0;
  memset(v36, 0, 598);
  if ( v4 == -1 )
    goto LABEL_17;
  v7 = 59 * v4 + leaders_1930DC;
  if ( !(_WORD)v42 )
  {
    if ( (*(_BYTE *)(v7 + 42) & 8) == 0 )
    {
      v9 = (*(_BYTE *)(v7 + 42) & 4) == 0;
      goto LABEL_9;
    }
LABEL_7:
    v8 = 3 * (GetLeaderLevelForPlayer_94951(v4) + 1);
LABEL_16:
    v41 = v8;
    goto LABEL_17;
  }
  if ( (uint16_t)v42 <= 1u )
  {
    if ( (*(_BYTE *)(v7 + 43) & 2) == 0 )
    {
      v9 = (*(_BYTE *)(v7 + 43) & 1) == 0;
LABEL_9:
      if ( !v9 )
        goto LABEL_15;
      goto LABEL_17;
    }
    goto LABEL_7;
  }
  if ( (_WORD)v42 != 2 )
    goto LABEL_17;
  if ( (*(_BYTE *)(v7 + 43) & 0x20) != 0 )
    goto LABEL_7;
  if ( (*(_BYTE *)(v7 + 43) & 0x10) != 0 )
  {
LABEL_15:
    v8 = 2 * (GetLeaderLevelForPlayer_94951(v4) + 1);
    goto LABEL_16;
  }
LABEL_17:
  v10 = 4 * (uint8_t)a1[10];
  v38 = a1 + 12;
  v11 = &a1[v10 + 12];
  v43 = !v6;
  while ( v11 > v38 )
  {
    v11 -= 4;
    if ( (v11[1] & 2) != 0 && *(_DWORD *)v11 << 23 >> 30 == (int16_t)v42 )
    {
      v40 = 4 - sub_DDF2C((int)a1, *(_WORD *)v11 & 0xF, v5);
      v44 = v43;
      memset(v23, 0, 598);
      if ( v37 )
        v12 = v23;
      else
        v12 = 0;
      /* vlna 89j: asm `call sub_DE22C / mov edx, eax` */
      v14 = sub_DE22C(a1, v11, v42, (int)v12);
      if ( v37 )
      {
        v36[0] += *(_DWORD *)v23;
        *((_WORD *)&v36[1] + (*(_DWORD *)v11 & 0xF)) += v23[(*(_DWORD *)v11 & 0xF) + 2];
        v15 = 204;
        do
        {
          --v15;
          *(_WORD *)((char *)&v36[6] + v15 * 2) += v23[v15 + 12];
        }
        while ( v15 * 2 );
        v16 = 49;
        do
        {
          --v16;
          *(_WORD *)((char *)&v36[112] + v16 * 2) += v23[v16 + 224];
        }
        while ( v16 * 2 );
        *(_DWORD *)((char *)&v36[136] + 2) += *(_DWORD *)&v23[273];
        *(_DWORD *)((char *)&v36[137] + 2) += v24;
        *(_DWORD *)((char *)&v36[138] + 2) += v25;
      }
      v26 = 20 * v14;
      *(_DWORD *)((char *)&v36[139] + 2) += v26;
      if ( (_WORD)v42 != 1 && (*(_DWORD *)v11 & 0xF) == 8 )
        v44 = 0;
      v5 = v14;
      v27 = -5 * v14 * (int16_t)v40;
      *(_DWORD *)((char *)&v36[140] + 2) += v27;
      v33 = (int16_t)v41 * v14;
      *(_DWORD *)((char *)&v36[146] + 2) += v33;
      if ( (v11[1] & 4) != 0 )
      {
        v28 = -5 * v14;
        *(_DWORD *)((char *)&v36[141] + 2) += v28;
      }
      if ( v44 )
      {
        v5 = a1[7];
        v30 = v5 * v14;
      }
      *(_DWORD *)((char *)&v36[143] + 2) += v30;
      if ( g_orion150 && !(_WORD)v42 && (v39 == 6 || v39 == 7) )   /* 1.50 0DE500: sub_1E1700 - bytes 23D0E6 / 23D0E7 */
      {
        v31 = v14 * *(int8_t *)Hook150_Eseg(v39 == 7 ? 0x23D0E7 : 0x23D0E6);
        goto LABEL_46;
      }
      if ( (uint16_t)v42 <= 1u )
      {
        if ( v39 < 6 )
          goto LABEL_46;
        if ( v39 <= 6 )
        {
          v17 = 10 * v14;
        }
        else
        {
          if ( v39 != 7 )
          {
LABEL_46:
            *(_DWORD *)((char *)&v36[144] + 2) += v31;
            if ( v45 )
            {
              v32 = -10 * v14;
              *(_DWORD *)((char *)&v36[145] + 2) += v32;
            }
            goto LABEL_60;
          }
          v17 = 20 * v14;
        }
        v31 = v17;
        goto LABEL_46;
      }
      if ( (_WORD)v42 == 2 )
      {
        if ( !v39 )
        {
          v18 = -10 * v14;
          goto LABEL_58;
        }
        if ( v39 > 1 )
        {
          if ( v39 >= 4 )
          {
            if ( v39 <= 4 )
            {
              v18 = 10 * v14;
            }
            else
            {
              if ( v39 != 5 )
                goto LABEL_59;
              v18 = 15 * v14;
            }
LABEL_58:
            v31 = v18;
          }
LABEL_59:
          *(_DWORD *)((char *)&v36[144] + 2) += v31;
          goto LABEL_60;
        }
        v18 = -5 * v14;
        goto LABEL_58;
      }
LABEL_60:
      if ( players_197F98[*a1].objective != 100 )
      {
        v34 = byte_DD4D7[(uint8_t)difficulty_199CB0];
        *(_DWORD *)((char *)&v36[147] + 2) += v34;
      }
      v19 = (g_orion150 ? 0 : v24) + v32 + v31 + v29 + v30 + v28 + v33 + v27 + v26 + v34;   /* 1.50 DE609: nop */
      v35 = v19;
      if ( v19 > 0 )
        *(_DWORD *)((char *)&v36[148] + 2) += v19;
    }
  }
  if ( v37 )
    qmemcpy(v37, v36, 0x256u);
  if ( (_WORD)v42 )
  {
    v20 = *(_DWORD *)((char *)&v36[148] + 2) + 10;
    v21 = 20;
  }
  else
  {
    v20 = *(_DWORD *)((char *)&v36[148] + 2) + 20;
    v21 = 40;
  }
  return v20 / v21;
#undef v23
#undef v24
#undef v25
#undef v26
#undef v27
#undef v28
#undef v29
#undef v30
#undef v31
#undef v32
#undef v33
#undef v28
#undef v29
#undef v30
#undef v31
#undef v32
#undef v33
#undef v34
#undef v35
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000DE664) --------------------------------------------------------
char sub_DE664(int a1, char *a2)
{
  int v2; // esi
  _DWORD *v3; // ebx
  char *v4; // edi
  char *v5; // edi
  int v6; // ebx
  int v7; // ecx
  char *v8; // eax
  int v9; // ebx
  int v10; // ecx
  int v11; // ebx
  int v12; // ecx
  char *v13; // eax
  char *v14; // eax
  char *v15; // eax
  char *v16; // eax
  char *v17; // eax
  char *v18; // eax
  char *v19; // eax
  char *v20; // eax
  char *v21; // edi
  char *v23; // [esp-8h] [ebp-268h]
  char *v24; // [esp-4h] [ebp-264h]
  char *v25; // [esp-4h] [ebp-264h]
  char *v26; // [esp-4h] [ebp-264h]
  char *v27; // [esp-4h] [ebp-264h]
  char *v28; // [esp-4h] [ebp-264h]
  char *v29; // [esp-4h] [ebp-264h]
  char *v30; // [esp-4h] [ebp-264h]
  char *v31; // [esp-4h] [ebp-264h]
  char *v32; // [esp-4h] [ebp-264h]
  /* wave 182: v33..v43 are one 598-byte record in the frame (ebp-260h) */
  _BYTE blkDE664_v33[598];
#define v33 ((_DWORD *)(blkDE664_v33 + 0))
#define v34 (*(int16_t *)(blkDE664_v33 + 20))
#define v35 (*(int16_t *)(blkDE664_v33 + 22))
#define v36 ((_BYTE *)(blkDE664_v33 + 24))
#define v37 (*(int *)(blkDE664_v33 + 546))
#define v38 (*(int *)(blkDE664_v33 + 562))
#define v39 (*(int *)(blkDE664_v33 + 566))
#define v40 (*(int *)(blkDE664_v33 + 574))
#define v41 (*(int *)(blkDE664_v33 + 578))
#define v42 (*(int *)(blkDE664_v33 + 582))
#define v43 (*(int *)(blkDE664_v33 + 586))
  int v44; // [esp+258h] [ebp-8h]
  int v45; // [esp+25Ch] [ebp-4h]

  v2 = a1;
  if ( *(_BYTE *)(a1 + 10) )
  {
    a1 = IsEvent25AtColony_2341E(((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
    if ( (_WORD)a1 )
    {
      *(_WORD *)(v2 + 231) = 0;
      if ( a2 )
        strcpy(a2, (char *)dword_1AA31C);
    }
    else
    {
      v44 = a1;
      v45 = a1;
      if ( *(_BYTE *)(v2 + 221) )
      {
        if ( a2 )
          v3 = v33;
        else
          v3 = 0;
        LOWORD(a1) = sub_DE280((char *)v2, 0, v3);
      }
      else
      {
        memset(v33, 0, 598);
        LOWORD(a1) = 0;
      }
      if ( *(_BYTE *)(v2 + 331) )
        v44 = 2;
      if ( *(_BYTE *)(v2 + 353) )
        v45 = 4;
      LOWORD(a1) = v44 + a1;
      *(_WORD *)(v2 + 231) = a1 + v45;
      if ( a2 )
      {
        v4 = &a2[sprintf(a2, "%s", aT1565)];
        v5 = &v4[sprintf(v4, "%s", byte_179F6E)];
        /* 1.50 0DE76F, 0DE794, 0DE854, 0DE881, 0DE8BF, 0DE901: sub_1E2C9D - the value as FormatSignedFraction_DDA36(v, 2), "\t%s\t%s\r" */
        if ( v33[0] )
          v5 += g_orion150 ? sprintf(v5, "\t%s\t%s\r", FormatSignedFraction_DDA36(v33[0], 2), (char *)dword_1AA304)
                           : sprintf(v5, "\t%+d\t%s\r", v33[0] / 2, (char *)dword_1AA304);
        if ( v37 )
          v5 += g_orion150 ? sprintf(v5, "\t%s\t%s\r", FormatSignedFraction_DDA36(v37, 2), (char *)dword_1AA33C)
                           : sprintf(v5, "\t%+d\t%s\r", v37 / 2, (char *)dword_1AA33C);
        v6 = 16;
        v7 = 30024;
        do
        {
          v6 -= 2;
          v7 -= 3753;
          if ( *(int16_t *)((char *)&v33[1] + v6) > 0 )
            v5 += sprintf(
                    v5,
                    "\t%+d\t%s %s\r",
                    *(int16_t *)((char *)&v33[1] + v6) / 2,
                    (char *)(v7 + (uint8_t*)players_197F98 + 21),
                    (char *)dword_1AA30C);
          if ( *(int16_t *)((char *)&v33[1] + v6) < 0 )
          {
            v24 = (char *)dword_1AA30C;
            v23 = (char *)(v7 + (uint8_t*)players_197F98 + 21);
            v8 = FormatSignedFraction_DDA36(*(int16_t *)((char *)&v33[1] + v6), 2);   /* returns byte_1AA344 */
            v5 += sprintf(v5, "\t%s\t%s %s\r", v8, v23, v24);
          }
        }
        while ( v6 );
        if ( v35 )
          v5 += g_orion150 ? sprintf(v5, "\t%s\t%s\r", FormatSignedFraction_DDA36(v35, 2), (char *)dword_1AA318)
                           : sprintf(v5, "\t%+d\t %s\r", v35 / 2, (char *)dword_1AA318);
        if ( v34 )
          v5 += g_orion150 ? sprintf(v5, "\t%s\t%s\r", FormatSignedFraction_DDA36(v34, 2), (char *)dword_1AA300)
                           : sprintf(v5, "\t%+d\t%s\r", v34 / 2, (char *)dword_1AA300);
        v9 = 408;
        v10 = 2652;
        do
        {
          v9 -= 2;
          v10 -= 13;
          if ( *(_WORD *)&v36[v9] )
            v5 += g_orion150
                ? sprintf(v5, "\t%s\t%s\r", FormatSignedFraction_DDA36(*(int16_t *)&v36[v9], 2), (char *)(intptr_t)*(int *)((char *)&off_17E079 + v10))
                : sprintf(v5, "\t%+d\t%s\r", *(int16_t *)&v36[v9] / 2, (char *)(intptr_t)*(int *)((char *)&off_17E079 + v10));
        }
        while ( v9 );
        v11 = 98;
        v12 = 931;
        do
        {
          v11 -= 2;
          v12 -= 19;
          if ( *(_WORD *)&v36[v11 + 424] )
            v5 += g_orion150
                ? sprintf(v5, "\t%s\t%s\r", FormatSignedFraction_DDA36(*(int16_t *)&v36[v11 + 424], 2), TECHNAME_AT(v12))
                : sprintf(
                    v5,
                    "\t%+d\t%s\r",
                    *(int16_t *)&v36[v11 + 424] / 2,
                    TECHNAME_AT(v12));
        }
        while ( v11 );
        if ( v38 )
        {
          v25 = (char *)dword_1AA2F8;
          v13 = FormatSignedFraction_DDA36(v38, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v13, v25);
        }
        if ( v39 )
        {
          v26 = (char *)dword_1AA330;
          v14 = FormatSignedFraction_DDA36(v39, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v14, v26);
        }
        if ( v42 )
        {
          v27 = (char *)dword_1AA338;
          v15 = FormatSignedFraction_DDA36(v42, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v15, v27);
        }
        if ( v40 > 0 )
        {
          v28 = (char *)dword_1AA334;
          v16 = FormatSignedFraction_DDA36(v40, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v16, v28);
        }
        if ( v40 < 0 )
        {
          v29 = (char *)dword_1AA340;
          v17 = FormatSignedFraction_DDA36(v40, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v17, v29);
        }
        if ( v41 > 0 )
        {
          v30 = (char *)dword_1AA2D0;
          v18 = FormatSignedFraction_DDA36(v41, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v18, v30);
        }
        if ( v41 < 0 )
        {
          v31 = (char *)dword_1AA2E4;
          v19 = FormatSignedFraction_DDA36(v41, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v19, v31);
        }
        if ( v43 )
        {
          v32 = (char *)dword_1AA328;
          v20 = FormatSignedFraction_DDA36(v43, 40);   /* returns byte_1AA344 */
          v5 += sprintf(v5, "\t%s\t%s\r", v20, v32);
        }
        if ( (_WORD)v44 )
          v5 += sprintf(v5, "\t%+d\t%s\r", (int16_t)v44, (char *)off_17ECCC);
        if ( (_WORD)v45 )
          v5 += sprintf(v5, "\t%+d\t%s\r", (int16_t)v45, (char *)off_17EE6E);
        if ( *(_BYTE *)(v2 + 276) )
        {
          v5 += sprintf(v5, "\t%+d\t%s\r", *(uint8_t *)(v2 + 276), (char *)off_17EC6D);
          *(_WORD *)(v2 + 231) += *(uint8_t *)(v2 + 276);
        }
        v21 = &v5[sprintf(v5, asc_179F93)];
        LOBYTE(a1) = sprintf(v21, "\t%+d\t%s\r", *(int16_t *)(v2 + 231), (char *)dword_1AA290);
      }
    }
  }
  else
  {
    *(_WORD *)(a1 + 231) = 0;
  }
  return a1;
#undef v33
#undef v28
#undef v29
#undef v30
#undef v31
#undef v32
#undef v33
#undef v34
#undef v35
#undef v36
#undef v37
#undef v38
#undef v39
#undef v40
#undef v41
#undef v42
#undef v43
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 17EC6D: using guessed type _UNKNOWN *off_17EC6D;
// 17ECCC: using guessed type _UNKNOWN *off_17ECCC;
// 17EE6E: using guessed type _UNKNOWN *off_17EE6E;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA290: using guessed type int dword_1AA290;
// 1AA2D0: using guessed type int dword_1AA2D0;
// 1AA2E4: using guessed type int dword_1AA2E4;
// 1AA2F8: using guessed type int dword_1AA2F8;
// 1AA300: using guessed type int dword_1AA300;
// 1AA304: using guessed type int dword_1AA304;
// 1AA30C: using guessed type int dword_1AA30C;
// 1AA318: using guessed type int dword_1AA318;
// 1AA31C: using guessed type int dword_1AA31C;
// 1AA328: using guessed type int dword_1AA328;
// 1AA330: using guessed type int dword_1AA330;
// 1AA334: using guessed type int dword_1AA334;
// 1AA338: using guessed type int dword_1AA338;
// 1AA33C: using guessed type int dword_1AA33C;
// 1AA340: using guessed type int dword_1AA340;


//----- (000DEB1D) --------------------------------------------------------
void sub_DEB1D( int a1)
{
  char v1[3000]; // [esp+0h] [ebp-BB8h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_DE664(361 * a1 + (uint8_t*)colonies_192B18, v1);
  ShowTitledMessage_A5EB2(dword_1AA2CC, (int)(intptr_t)v1);   /* wave 184: DEB46 jmp DDF24 */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA2CC: using guessed type int dword_1AA2CC;


//----- (000DEB4B) --------------------------------------------------------
void sub_DEB4B(uint8_t *a1)
{
  int16_t v2; // si
  uint8_t *v3; // edi
  int v4; // edx
  int v5; // eax
  char v6; // al
  int16_t v7; // [esp+4h] [ebp-4h]

  v7 = (char)*a1;
  if ( IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
  {
    a1[239] = 0;
  }
  else
  {
    memset(a1 + 260, 0, 8);
    a1[252] = 0;
    a1[255] = 0;
    v2 = 0;
    a1[254] = 0;
    v3 = a1 + 12;
    a1[253] = 0;
    while ( v2 < a1[10] )
    {
      v4 = *(_DWORD *)&v3[4 * v2] & 0xF;
      if ( (*(_WORD *)&v3[4 * v2] & 0xFu) >= 8 )
      {
        if ( (_WORD)v4 == 9 )
          a1[255] += 2;
      }
      else
      {
        v5 = (uint8_t*)players_197F98 + 3753 * (int16_t)v4;
        if ( *(_BYTE *)(v5 + 2224) )
        {
          v6 = 1;
        }
        else if ( *(_BYTE *)(v5 + 2225) )
        {
          v6 = 0;
        }
        else
        {
          v6 = 2;
        }
        if ( (_WORD)v4 == v7 )
        {
          a1[252] += v6;
        }
        else if ( (*(_WORD *)&v3[4 * v2] & 0x400) != 0 )
        {
          a1[254] += v6;
        }
        else
        {
          a1[253] += v6;
        }
        a1[(int16_t)v4 + 260] += v6;
      }
      ++v2;
    }
    a1[239] = ((int16_t)(a1[253] + a1[255] + a1[252] + a1[254]) + 1) / 2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DEC95) --------------------------------------------------------
int sub_DEC95_131(int a1, int a2, int a3)
{
  int v4; // edx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 17 * *(int16_t *)(a1 + 2);
  LOWORD(v4) = (uint8_t)byte_DD4B5[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 10)];
  if ( a3 )
    *(_DWORD *)a3 = (int16_t)v4;
  if ( *(_BYTE *)(a1 + 314) )
  {
    ++v4;
    if ( a3 )
      *(_WORD *)(a3 + 456) = 1;
  }
  if ( *(_BYTE *)(a1 + 317) )
  {
    ++v4;
    if ( a3 )
      *(_WORD *)(a3 + 462) = 1;
  }
  if ( *(_BYTE *)(a1 + 346) )
  {
    v4 += 2;
    if ( a3 )
      *(_WORD *)(a3 + 520) = 2;
  }
  if ( *(_BYTE *)(a1 + 322) )
  {
    v4 += 3;
    if ( a3 )
      *(_WORD *)(a3 + 472) = 3;
  }
  if ( players_197F98[a2].techs[108] == 3 )
  {
    ++v4;
    if ( a3 )
      *(_WORD *)(a3 + 240) = 1;
  }
  return v4;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DED47) --------------------------------------------------------
int sub_DED47(char *a1, int a2, int a3, int a4)
{
  int16_t v5; // ax
  int16_t v6; // ax
  int v8 = 0; // [esp+4h] [ebp-4h]
  int16_t v9; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( *a1 != a2 || a4 )
    v5 = sub_DEC95((int)a1, a2, a4);
  else
    v5 = (uint8_t)a1[222];
  v9 = v5;
  if ( a1 != (char *)dword_18356D || (uint8_t)byte_183571 != a2 || a4 )
  {
    memset(byte_1AA362, 99, sizeof(byte_1AA362));
    dword_18356D = (int)a1;
    byte_183571 = a2;
  }
  if ( g_orion150 || byte_1AA362[a3] == 99 )   /* 1.50 DEDC3: nop */
  {
    v6 = 0;
    if ( a3 >= 8 )
    {
      if ( a3 == 8 )
        v6 = 3;
    }
    else
    {
      v6 = players_197F98[a3].traits[3];
    }
    if ( a4 )
      *(_WORD *)(a4 + 2 * a3 + 4) = v6;
    LOWORD(v8) = v6 + v9;
    byte_1AA362[a3] = v8;
  }
  else
  {
    LOWORD(v8) = byte_1AA362[a3];
  }
  return v8;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 18356D: using guessed type int dword_18356D;
// 183571: using guessed type char byte_183571;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DEE1B) --------------------------------------------------------
char sub_DEE1B(char *a1, char *a2)
{
  char *v2; // esi
  int v4; // ecx
  _DWORD *v5; // ebx
  int v6; // ebx
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // ebx
  int v11; // eax
  int v12; // edx
  int v13; // ebx
  int v14; // eax
  char *v15; // edi
  char *v16; // edi
  int v17; // ebx
  int v18; // edx
  int v19; // ebx
  int v20; // edx
  int v21; // edx
  int v22; // ebx
  char *v23; // eax
  char *v24; // eax
  char *v25; // eax
  char *v26; // eax
  char *v27; // eax
  char *v28; // eax
  char *v29; // eax
  char *v30; // eax
  char *v31; // eax
  int v32; // eax
  char *v34; // [esp-4h] [ebp-272h]
  char *v35; // [esp-4h] [ebp-272h]
  char *v36; // [esp-4h] [ebp-272h]
  char *v37; // [esp-4h] [ebp-272h]
  char *v38; // [esp-4h] [ebp-272h]
  char *v39; // [esp-4h] [ebp-272h]
  char *v40; // [esp-4h] [ebp-272h]
  char *v41; // [esp-4h] [ebp-272h]
  char *v42; // [esp-4h] [ebp-272h]
  _DWORD v43[5]; // [esp+0h] [ebp-26Eh] BYREF
  int16_t v44; // [esp+14h] [ebp-25Ah]
  _BYTE v45[538]; // [esp+18h] [ebp-256h]
  int v46; // [esp+232h] [ebp-3Ch]
  int v47; // [esp+236h] [ebp-38h]
  int v48; // [esp+23Ah] [ebp-34h]
  int v49; // [esp+23Eh] [ebp-30h]
  int v50; // [esp+242h] [ebp-2Ch]
  int v51; // [esp+246h] [ebp-28h]
  int v52; // [esp+24Ah] [ebp-24h]
  char v53[100]; // [esp+258h] [ebp-16h] BYREF
  char *v54; // [esp+2BCh] [ebp+4Eh]
  int v55; // [esp+2C0h] [ebp+52h]
  int v56; // [esp+2C4h] [ebp+56h]
  int v57; // [esp+2C8h] [ebp+5Ah]
  int v58; // [esp+2CCh] [ebp+5Eh]
  int v59; // [esp+2D0h] [ebp+62h]
  int v60; // [esp+2D4h] [ebp+66h]
  int v61; // [esp+2D8h] [ebp+6Ah]
  int v62; // [esp+2DCh] [ebp+6Eh]
  int v63; // [esp+2E0h] [ebp+72h]
  int v64; // [esp+2E4h] [ebp+76h]
  int v65; // [esp+2E8h] [ebp+7Ah]
  int v66; // [esp+2ECh] [ebp+7Eh]

  v2 = a1;
  v4 = (uint8_t)a1[10];
  a1[251] = 0;
  if ( v4 )
  {
    LOWORD(a1) = IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
    if ( (_WORD)a1 )
    {
      *(_WORD *)(v2 + 233) = 0;
      if ( g_orion150 )   /* 1.50 0DEE63: sub_1E5063 */
      {
        *(_WORD *)(v2 + 8) = 0;
        *(_WORD *)(v2 + 243) = 0;
      }
      if ( a2 )
        strcpy(a2, (char *)dword_1AA31C);
    }
    else
    {
      if ( a2 )
        v5 = v43;
      else
        v5 = 0;
      v64 = 0;
      v6 = (int16_t)sub_DE280(v2, 1, v5);
      if ( v2[317] )
        v7 = 5;
      else
        v7 = 0;
      v60 = v7;
      if ( v2[346] )
        v8 = 10;
      else
        v8 = 0;
      v55 = v8;
      if ( v2[322] )
        v9 = 15;
      else
        v9 = 0;
      v65 = 0;
      v56 = v9;
      if ( v2[344] )
        v65 = (uint8_t)byte_DD4DC[planets_1930D4[*((int16_t *)v2 + 1)].minerals];
      if ( v2[343] )
      {
        v64 = g_orion150 ? v4 * *Hook150_Eseg(0x23CDCB) : v4;   /* 1.50 0DEF22: sub_1E2DB4 */
        v2[251] = v64;
      }
      v66 = 3753 * *v2;
      if ( *(_BYTE *)(v66 + (uint8_t*)players_197F98 + 40) != 100 )
        v2[251] += (v4 * (uint8_t)difficulty_199CB0
                  + 4
                  - (__CFSHL__((v4 * (uint8_t)difficulty_199CB0 + 4) >> 31, 3)
                   + 8 * ((v4 * (uint8_t)difficulty_199CB0 + 4) >> 31))) >> 3;
      v61 = v65 + v56 + v55 + v6 + v60 + v64;
      if ( v2[323] )
      {
        *((_WORD *)v2 + 4) = 0;
      }
      else
      {
        v63 = GetColonyLeader_DD9F2(v2);
        v58 = (uint8_t)byte_DD4E1[planets_1930D4[*((int16_t *)v2 + 1)].size];
        v10 = v65 + v6;
        if ( g_orion150 )   /* 1.50 0DEFD0: sub_1E116C - byte 23D106, words 23D104 / 23D102 */
        {
          if ( players_197F98[*v2].techs[113] == 3 )
            v58 *= *Hook150_Eseg(0x23D106);
          if ( v2[342] )
            v10 = (v10 * *(uint16_t *)Hook150_Eseg(0x23D104) + 99) / 100;
          if ( v2[315] )
            v10 = (v10 * *(uint16_t *)Hook150_Eseg(0x23D102) + 99) / 100;
        }
        else
        {
        if ( players_197F98[*v2].techs[113] == 3 )
          v58 *= 2;
        if ( v2[342] )
          v10 = (v10 + 1) / 2;
        if ( v2[315] )
          v10 = (v10 + 3 - (__CFSHL__((v10 + 3) >> 31, 2) + 4 * ((v10 + 3) >> 31))) >> 2;
        }
        if ( v63 != -1 )
        {
          v66 = 59 * v63;
          v11 = 59 * v63 + leaders_1930DC;
          v12 = 0;
          if ( (*(_BYTE *)(v11 + 42) & 2) != 0 )
          {
            v12 = 15 * ((int16_t)GetLeaderLevelForPlayer_94951(v63) + 1);
          }
          else if ( (*(_BYTE *)(v11 + 42) & 1) != 0 )
          {
            v12 = 10 * ((int16_t)GetLeaderLevelForPlayer_94951(v63) + 1);
          }
          v66 = 100;
          v10 -= v10 * v12 / 100;
        }
        v13 = (v10 - v58 + 1) / 2;
        if ( v13 > 0 )
        {
          v62 = 0;
          v57 = v4;
          v54 = &v2[4 * v4];
          while ( v57 > 0 )
          {
            v54 -= 4;
            v14 = *((_DWORD *)v54 + 3) & 0xF;
            --v57;
            v59 = v14;
            if ( v14 < 8 && (v66 = 3753 * v14, (uint8_t)players_197F98[v14].traits[23]) || v59 == 8 )
              ++v62;
          }
          if ( v62 )
            v13 = ((v4 - v62) * v13 + v4 / 2) / v4;
        }
        if ( v13 <= 0 )
        {
          LOWORD(v13) = 0;
        }
        else
        {
          v48 = -20 * v13;
          v61 -= v13;
        }
        *((_WORD *)v2 + 4) = v13;
      }
      LOBYTE(a1) = v61;
      *(_WORD *)(v2 + 233) = v61;
      if ( a2 )
      {
        v15 = &a2[sprintf(a2, "%s", aT1565)];
        v16 = &v15[sprintf(v15, "%s", byte_179F6E)];
        if ( v43[0] )
          v16 += sprintf(v16, "\t%+d\t%s\r", v43[0], (char *)dword_1AA2EC);
        v17 = 16;
        v18 = 30024;
        do
        {
          v17 -= 2;
          v18 -= 3753;
          if ( *(_WORD *)((char *)&v43[1] + v17) )
            v16 += sprintf(
                     v16,
                     "\t%+d\t%s %s\r",
                     *(int16_t *)((char *)&v43[1] + v17),
                     (char *)(v18 + (uint8_t*)players_197F98 + 21),
                     (char *)dword_1AA30C);
        }
        while ( v17 );
        if ( v44 )
          v16 += sprintf(v16, "\t%+d\t%s\r", v44, (char *)dword_1AA300);
        v19 = 408;
        v20 = 2652;
        do
        {
          v19 -= 2;
          v20 -= 13;
          if ( *(_WORD *)&v45[v19] )
            v16 += sprintf(v16, "\t%+d\t%s\r", *(int16_t *)&v45[v19], (char *)(intptr_t)*(int *)((char *)&off_17E079 + v20));
        }
        while ( v19 );
        v21 = 98;
        v22 = 931;
        do
        {
          v21 -= 2;
          v22 -= 19;
          if ( *(_WORD *)&v45[v21 + 424] )
            v16 += sprintf(v16, "\t%+d\t%s\r", *(int16_t *)&v45[v21 + 424], TECHNAME_AT(v22));
        }
        while ( v21 );
        if ( v46 )
        {
          v34 = (char *)dword_1AA2F8;
          v23 = FormatSignedFraction_DDA36(v46, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v23, v34);
        }
        if ( v47 )
        {
          v35 = (char *)dword_1AA330;
          v24 = FormatSignedFraction_DDA36(v47, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v24, v35);
        }
        if ( v51 )
        {
          v36 = (char *)dword_1AA338;
          v25 = FormatSignedFraction_DDA36(v51, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v25, v36);
        }
        if ( v49 > 0 )
        {
          v37 = (char *)dword_1AA334;
          v26 = FormatSignedFraction_DDA36(v49, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v26, v37);
        }
        if ( v49 < 0 )
        {
          v38 = (char *)dword_1AA340;
          v27 = FormatSignedFraction_DDA36(v49, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v27, v38);
        }
        if ( v50 > 0 )
        {
          v39 = (char *)dword_1AA2D0;
          v28 = FormatSignedFraction_DDA36(v50, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v28, v39);
        }
        if ( v50 < 0 )
        {
          v40 = (char *)dword_1AA2E4;
          v29 = FormatSignedFraction_DDA36(v50, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v29, v40);
        }
        if ( v52 )
        {
          v41 = (char *)dword_1AA328;
          v30 = FormatSignedFraction_DDA36(v52, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v30, v41);
        }
        if ( v64 )
          v16 += sprintf(v16, "\t%+d\t%s\r", v64, (char *)off_17EDB0);
        if ( v60 )
          v16 += sprintf(v16, "\t%+d\t%s\r", v60, (char *)off_17EBC2);
        if ( v55 )
          v16 += sprintf(v16, "\t%+d\t%s\r", v55, (char *)off_17EDE9);
        if ( v56 )
          v16 += sprintf(v16, "\t%+d\t%s\r", v56, (char *)off_17EC21);
        if ( v65 )
          v16 += sprintf(v16, "\t%+d\t%s %s\r", v65, (char *)off_17EDC3, (char *)dword_1AA294);
        if ( v48 )
        {
          v42 = (char *)dword_1AA2A8;
          v31 = FormatSignedFraction_DDA36(v48, 20);   /* returns byte_1AA344 */
          v16 += sprintf(v16, "\t%s\t%s\r", v31, v42);
        }
        if ( v2[276] )
        {
          sprintf(v53, (char *)dword_1AA2BC, (uint8_t)v2[276]);
          /* 1.50 0DF47D, 0DF496: sub_1E48B4 - byte 23CD1F instead of 2 */
          int mul150 = g_orion150 ? *Hook150_Eseg(0x23CD1F) : 2;

          v16 += sprintf(v16, "\t%d\t%s\r", -mul150 * (uint8_t)v2[276], v53);
          *(_WORD *)(v2 + 233) -= mul150 * (uint8_t)v2[276];
        }
        if ( *(_WORD *)(v2 + 295) )
        {
          v16 += sprintf(v16, "\t-%d\t%s\r", *(int16_t *)(v2 + 295), (char *)dword_1AA2C0);
          *(_WORD *)(v2 + 233) -= *(_WORD *)(v2 + 295);
        }
        v32 = sprintf(v16, asc_179F93);
        LOBYTE(a1) = sprintf(&v16[v32], "\t%+d\t%s\r", *(int16_t *)(v2 + 233), (char *)dword_1AA2E8);
      }
    }
  }
  else
  {
    *(_WORD *)(a1 + 233) = 0;
  }
  return (char)a1;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 17EBC2: using guessed type _UNKNOWN *off_17EBC2;
// 17EC21: using guessed type _UNKNOWN *off_17EC21;
// 17EDB0: using guessed type _UNKNOWN *off_17EDB0;
// 17EDC3: using guessed type _UNKNOWN *off_17EDC3;
// 17EDE9: using guessed type _UNKNOWN *off_17EDE9;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA294: using guessed type int dword_1AA294;
// 1AA2A8: using guessed type int dword_1AA2A8;
// 1AA2BC: using guessed type int dword_1AA2BC;
// 1AA2C0: using guessed type int dword_1AA2C0;
// 1AA2D0: using guessed type int dword_1AA2D0;
// 1AA2E4: using guessed type int dword_1AA2E4;
// 1AA2E8: using guessed type int dword_1AA2E8;
// 1AA2EC: using guessed type int dword_1AA2EC;
// 1AA2F8: using guessed type int dword_1AA2F8;
// 1AA300: using guessed type int dword_1AA300;
// 1AA30C: using guessed type int dword_1AA30C;
// 1AA31C: using guessed type int dword_1AA31C;
// 1AA328: using guessed type int dword_1AA328;
// 1AA330: using guessed type int dword_1AA330;
// 1AA334: using guessed type int dword_1AA334;
// 1AA338: using guessed type int dword_1AA338;
// 1AA340: using guessed type int dword_1AA340;


//----- (000DF518) --------------------------------------------------------
void sub_DF518( int a1)
{
  char v1[3000]; // [esp+0h] [ebp-BB8h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_DEE1B((char *)(361 * a1 + (uint8_t*)colonies_192B18), v1);
  ShowTitledMessage_A5EB2(dword_1AA2C8, (int)(intptr_t)v1);   /* wave 184: DF541 jmp DDF24 */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA2C8: using guessed type int dword_1AA2C8;


//----- (000DF546) --------------------------------------------------------
void sub_DF546(uint8_t *a1)
{
  uint8_t *v2; // edi
  int16_t i; // bx
  int v4; // edx
  char v5; // al
  int16_t v6; // [esp+0h] [ebp-8h]

  v6 = (char)*a1;
  if ( IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
  {
    a1[240] = 0;
  }
  else
  {
    memset(a1 + 268, 0, 8);
    a1[256] = 0;
    a1[257] = 0;
    a1[259] = 0;
    v2 = a1 + 12;
    a1[258] = 0;
    for ( i = 0; i < a1[10]; ++i )
    {
      v4 = *(_DWORD *)&v2[4 * i] & 0xF;
      if ( (*(_WORD *)&v2[4 * i] & 0xFu) >= 8 )
      {
        if ( (_WORD)v4 == 8 )
          a1[257] += 2;
      }
      else
      {
        v5 = (uint8_t)players_197F98[(int16_t)v4].traits[17] != 0;
        if ( (_WORD)v4 == v6 )
        {
          a1[256] += v5;
        }
        else if ( (*(_WORD *)&v2[4 * i] & 0x400) != 0 )
        {
          a1[259] += v5;
        }
        else
        {
          a1[258] += v5;
        }
        a1[(int16_t)v4 + 268] += v5;
      }
    }
    a1[240] = ((int16_t)(a1[259] + a1[257] + a1[256] + a1[258]) + 1) / 2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DF66F) --------------------------------------------------------
void sub_DF66F(int a1)
{
  int v2 = 0; // edi
  int v3 = 0; // ecx
  int16_t v4; // si
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int v10; // kr1C_4
  int v11; // eax
  int v12; // edx
  int v13; // eax
  int v14; // kr2C_4
  int16_t v15; // di
  int v16; // eax
  int v17; // eax
  int16_t v18; // ax
  int16_t v19; // [esp+Ch] [ebp-10h]
  int16_t v20; // [esp+10h] [ebp-Ch]
  int16_t v21; // [esp+14h] [ebp-8h]

  *(_BYTE *)(a1 + 276) = 0;
  if ( *(_BYTE *)(a1 + 326) )
  {
    LOWORD(v2) = 2 * *(_WORD *)(a1 + 233);
    LOWORD(v3) = 0;
    v4 = 2 * *(_WORD *)(a1 + 231);
    v19 = (int16_t)(v2 - *(uint8_t *)(a1 + 256)) / 2;
    if ( v19 > 0 )
    {
      v5 = ((int16_t)(*(uint8_t *)(a1 + 252) - v4) + 1) / 2;
      if ( (int16_t)v5 > 0 )
      {
        v6 = 2 * (int16_t)v5;
        if ( v6 > v19 )
          v6 = v19;
        v3 = 2 * (v6 / 2);
        v4 += v3;
        v2 = (int16_t)v2 - v3 / 2;
      }
      v21 = (int16_t)(v2
                    - *(uint8_t *)(a1 + 256)
                    - *(uint8_t *)(a1 + 257)
                    - *(uint8_t *)(a1 + 258))
          / 2;
      if ( v21 > 0 )
      {
        v7 = ((int16_t)(*(uint8_t *)(a1 + 252) + *(uint8_t *)(a1 + 253) - v4) + 1) / 2;
        if ( (int16_t)v7 > 0 )
        {
          v8 = 2 * (int16_t)v7;
          v9 = v21;
          if ( v21 >= v8 )
            v9 = v8;
          v10 = 2 * (v9 / 2);
          LOWORD(v3) = v10 + v3;
          v4 += v10;
          v2 = (int16_t)v2 - v10 / 2;
        }
        v20 = (int16_t)(v2
                      - *(uint8_t *)(a1 + 256)
                      - *(uint8_t *)(a1 + 257)
                      - *(uint8_t *)(a1 + 258)
                      - *(uint8_t *)(a1 + 259))
            / 2;
        if ( v20 > 0 )
        {
          v11 = ((int16_t)(*(uint8_t *)(a1 + 253)
                         + *(uint8_t *)(a1 + 252)
                         + *(uint8_t *)(a1 + 254)
                         - v4)
               + 1)
              / 2;
          if ( (int16_t)v11 > 0 )
          {
            v12 = 2 * (int16_t)v11;
            v13 = v20;
            if ( v20 >= v12 )
              v13 = v12;
            v14 = 2 * (v13 / 2);
            LOWORD(v3) = v14 + v3;
            v4 += v14;
            v2 = (int16_t)v2 - v14 / 2;
          }
          v15 = (int16_t)(v2
                        - *(uint8_t *)(a1 + 256)
                        - *(uint8_t *)(a1 + 257)
                        - *(uint8_t *)(a1 + 258)
                        - *(uint8_t *)(a1 + 259))
              / 2;
          if ( v15 > 0 )
          {
            v16 = ((int16_t)(*(uint8_t *)(a1 + 254)
                           + *(uint8_t *)(a1 + 252)
                           + *(uint8_t *)(a1 + 253)
                           + *(uint8_t *)(a1 + 255)
                           - v4)
                 + 1)
                / 2;
            if ( (int16_t)v16 > 0 )
            {
              v17 = 2 * (int16_t)v16;
              if ( v15 < v17 )
                v17 = v15;
              LOWORD(v3) = 2 * (v17 / 2) + v3;
            }
          }
        }
      }
    }
    if ( g_orion150 )   /* 1.50 0DF89D: sub_1E487C - byte 23CD1F per unit, capped by +E9h */
    {
      int half = (int16_t)v3 / 2, b = *Hook150_Eseg(0x23CD1F);
      int cap = b ? *(int16_t *)(a1 + 233) / b : *(int16_t *)(a1 + 233);

      if ( b && half >= cap )
        half = cap;
      *(_BYTE *)(a1 + 276) = half;
      *(_WORD *)(a1 + 233) -= half * b;
      *(_WORD *)(a1 + 231) += half;
      return;
    }
    *(_BYTE *)(a1 + 276) = (int16_t)v3 / 2;
    v18 = *(_WORD *)(a1 + 231);
    *(_WORD *)(a1 + 233) -= v3;
    *(_WORD *)(a1 + 231) = (int16_t)v3 / 2 + v18;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}


//----- (000DF8C1) --------------------------------------------------------
int IsColonyBlockaded_DF8C1(int a1)
{
  return ((int)stars_19306C[planets_1930D4[*(int16_t *)(a1 + 2)].star].blockaded >> *(_BYTE *)a1)
       & 1;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000DF8F0) --------------------------------------------------------
void sub_DF8F0( int a1, char *a2, int a3)
{
  int v3 = 0; // eax
  _WORD *v4; // ebx
  int v5; // esi
  int v6; // edi
  char *v7; // ecx
  int v8; // edx
  int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int16_t i; // cx
  int v15; // eax
  int16_t v16; // di
  int16_t v17; // cx
  int16_t v18; // cx
  int v19; // eax
  int16_t v20; // cx
  int v21; // eax
  int16_t v22; // cx
  int v23; // eax
  int16_t v24; // ax
  int16_t v25; // ax
  char v26; // dl
  int16_t j; // bx
  int v28; // esi
  int v29; // ecx
  _WORD v32[250]; // [esp+8h] [ebp-22Ch]
  int v33; // [esp+1FCh] [ebp-38h]
  int v34; // [esp+200h] [ebp-34h]
  int v35; // [esp+204h] [ebp-30h]
  int v36; // [esp+208h] [ebp-2Ch]
  int v37; // [esp+20Ch] [ebp-28h]
  int v38; // [esp+210h] [ebp-24h]
  int v39; // [esp+214h] [ebp-20h]
  int v40; // [esp+218h] [ebp-1Ch]
  int v41; // [esp+21Ch] [ebp-18h]
  int v42; // [esp+220h] [ebp-14h]
  int v43; // [esp+224h] [ebp-10h]
  int v44; // [esp+228h] [ebp-Ch]
  int v45; // [esp+22Ch] [ebp-8h]
  int v46; // [esp+230h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  HIWORD(v3) = HIWORD(players_197F98);
  v4 = (_WORD *)((uint8_t*)players_197F98 + 3753 * a1);
  LOWORD(a3) = 5 * v4[32];
  v37 = 0;
  v39 = 0;
  LOWORD(v3) = v4[27];
  v5 = 0;
  v46 = 0;
  v6 = v3 - a3;
  while ( (int16_t)v46 < numColonies_199996 )
  {
    v7 = (char *)((uint8_t*)colonies_192B18 + 361 * (int16_t)v46);
    if ( *v7 == a1 && !v7[6] )
    {
      v36 = 361;
      v8 = 361 * (int16_t)v46 % 361;
      v9 = IsEvent25AtColony_2341E(361 * (int16_t)v46 / 361);
      if ( !(_WORD)v9 )
      {
        LOWORD(v9) = (uint8_t)v7[239];
        LOWORD(v8) = *(_WORD *)(v7 + 231);
        v10 = v8 - v9;
        v44 = v10;
        if ( (v10 & 0x8000u) == 0 )
        {
          v12 = 17 * *((int16_t *)v7 + 1);
          *(_WORD *)(v7 + 243) = v10;
          v13 = (uint8_t*)planets_1930D4 + v12;
          *(_WORD *)(v7 + 243) = -*(_WORD *)(v7 + 243);
          if ( (((int)stars_19306C[*(uint8_t *)(v13 + 2)].blockaded >> *v7) & 1) == 0 )
            v5 += v44;
        }
        else
        {
          v11 = (uint8_t*)planets_1930D4 + 17 * *((int16_t *)v7 + 1);
          *(_WORD *)(v7 + 243) = 0;
          if ( (((int)stars_19306C[*(uint8_t *)(v11 + 2)].blockaded >> *v7) & 1) == 0 )
          {
            v32[(int16_t)v37++] = v46;
            v39 -= v44;
          }
        }
      }
    }
    ++v46;
  }
  v4[88] = v5 - v39;
  if ( (int16_t)v5 < (int16_t)v39 || (int16_t)v6 < (int16_t)v39 )
  {
    v40 = v6;
    v17 = 0;
    v41 = v5;
    v43 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v43 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0
        || (v33 = 361 * (int16_t)v32[v17],
            v35 = *(int16_t *)(v33 + (uint8_t*)colonies_192B18 + 243),
            v34 = *(int16_t *)(v33 + (uint8_t*)colonies_192B18 + 231),
            v35 = 2 * (v34 + v35),
            v34 = *(uint8_t *)(v33 + (uint8_t*)colonies_192B18 + 252),
            v35 >= v34) )
      {
        ++v43;
      }
      else
      {
        v43 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++*(_WORD *)(v33 + (uint8_t*)colonies_192B18 + 243);
      }
      if ( ++v17 == (_WORD)v37 )
        v17 = 0;
    }
    v18 = 0;
    v42 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v42 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0
        || (v19 = (uint8_t*)colonies_192B18 + 361 * (int16_t)v32[v18],
            v35 = *(int16_t *)(v19 + 243),
            v34 = *(int16_t *)(v19 + 231),
            v35 = 2 * (v34 + v35),
            v36 = *(uint8_t *)(v19 + 252),
            v34 = *(uint8_t *)(v19 + 253),
            v34 += v36,
            v35 >= v34) )
      {
        ++v42;
      }
      else
      {
        v42 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++*(_WORD *)(v19 + 243);
      }
      if ( ++v18 == (_WORD)v37 )
        v18 = 0;
    }
    v20 = 0;
    v38 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v38 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0 )
        goto LABEL_42;
      v21 = (uint8_t*)colonies_192B18 + 361 * (int16_t)v32[v20];
      v34 = *(uint8_t *)(v21 + 252);
      v35 = *(uint8_t *)(v21 + 253);
      v35 += v34;
      v34 = *(uint8_t *)(v21 + 254);
      v35 += v34;
      v34 = *(int16_t *)(v21 + 243);
      v36 = *(int16_t *)(v21 + 231);
      if ( 2 * (v36 + v34) >= v35 )
      {
LABEL_42:
        ++v38;
      }
      else
      {
        v38 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++*(_WORD *)(v21 + 243);
      }
      if ( ++v20 == (_WORD)v37 )
        v20 = 0;
    }
    v22 = 0;
    v45 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v45 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0
        || (v23 = (uint8_t*)colonies_192B18 + 361 * (int16_t)v32[v22],
            v36 = *(int16_t *)(v23 + 243),
            v35 = *(int16_t *)(v23 + 231),
            v35 += v36,
            v36 = *(uint8_t *)(v23 + 239),
            v35 >= v36) )
      {
        ++v45;
      }
      else
      {
        v45 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++*(_WORD *)(v23 + 243);
      }
      if ( ++v22 == (_WORD)v37 )
        v22 = 0;
    }
    v24 = v41 - v5;
    v4[31] = v41 - v5;
    if ( (_WORD)v6 )
    {
      v4[28] = v40 - v24;
    }
    else
    {
      if ( (int16_t)v39 >= (int16_t)v41 )
        v25 = v41;
      else
        v25 = v39;
      v4[28] = v25 - v4[31];
      v4[28] = -v4[28];
    }
  }
  else
  {
    for ( i = 0; i < (int16_t)v37; ++i )
    {
      v15 = (uint8_t*)colonies_192B18 + 361 * (int16_t)v32[i];
      *(_WORD *)(v15 + 243) = *(uint8_t *)(v15 + 239) - *(_WORD *)(v15 + 231);
    }
    v16 = v6 - v39;
    v4[31] = v39;
    v4[28] = v16;
  }
  if ( a2 )
  {
    v26 = 0;
    for ( j = 0; j < (int16_t)v37; ++j )
    {
      v28 = 361 * (int16_t)v32[j];
      v29 = v28 + (uint8_t*)colonies_192B18;
      sub_E1839((char *)(v28 + (uint8_t*)colonies_192B18));
      UpdateColonyMainOutput_E1E1F(v29);
      if ( (char *)(v28 + (uint8_t*)colonies_192B18) == a2 )
        v26 = 1;
    }
    if ( !v26 )
    {
      sub_E1839(a2);
      UpdateColonyMainOutput_E1E1F((int)a2);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000DFDC6) --------------------------------------------------------
int sub_DFDC6_131(int a1, int a2, int a3)
{
  int v3; // edx
  uint8_t v4; // al

  v3 = 3;
  if ( a3 )
    *(_DWORD *)a3 = 3;
  if ( *(_BYTE *)(a1 + 314) )
  {
    v3 = 4;
    if ( a3 )
      *(_WORD *)(a3 + 456) = 1;
  }
  if ( *(_BYTE *)(a1 + 340) )
  {
    v3 += 2;
    if ( a3 )
      *(_WORD *)(a3 + 508) = 2;
  }
  if ( *(_BYTE *)(a1 + 329) )
  {
    v3 += 3;
    if ( a3 )
      *(_WORD *)(a3 + 486) = 3;
  }
  if ( *(_BYTE *)(a1 + 345) )
  {
    ++v3;
    if ( a3 )
      *(_WORD *)(a3 + 518) = 1;
  }
  v4 = planets_1930D4[*(int16_t *)(a1 + 2)].special;
  if ( v4 >= 0xAu )
  {
    if ( v4 <= 0xAu )
    {
      v3 += 2;
      if ( a3 )
      {
        *(_DWORD *)(a3 + 550) += 2;
        return v3;
      }
    }
    else
    {
      if ( v4 != 11 )
        return v3;
      v3 += 5;
      if ( a3 )
        *(_DWORD *)(a3 + 550) += 5;
    }
  }
  return v3;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000DFE77) --------------------------------------------------------
int sub_DFE77(char *a1, int a2, int a3, int a4)
{
  char v5; // al
  int16_t v6; // dx
  int v7; // eax
  bool v8; // [esp+0h] [ebp-Ch]
  char v9; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( *a1 != a2 || a4 )
    v5 = sub_DFDC6((int)a1, a2, a4);
  else
    v5 = a1[223];
  v9 = v5;
  if ( a1 != (char *)dword_183572 || (uint8_t)byte_183576 != a2 || a4 )
  {
    memset(byte_1AA36C, 99, 10);
    dword_183572 = (int)a1;
    byte_183576 = a2;
  }
  if ( g_orion150 || byte_1AA36C[a3] == 99 )   /* 1.50 DFEF3: nop */
  {
    v6 = 0;
    v8 = 0;
    if ( a3 >= 8 )
    {
      if ( a3 == 8 )
        v6 = 3;
    }
    else
    {
      v7 = 3753 * a3 + (uint8_t*)players_197F98;
      v6 = *(char *)(v7 + 2211);
      if ( a3 == *a1 )
        v8 = *(_BYTE *)(v7 + 363) == 3;
    }
    if ( a4 )
    {
      *(_WORD *)(a4 + 2 * a3 + 4) = v6;
      *(_DWORD *)(a4 + 554) = v8;
    }
    LOWORD(v9) = v9 + v6 + v8;   /* wave 181: asm 0xDFF52 add word ptr [ebp+var_4], dx */
    byte_1AA36C[a3] = v9;
    return v9;   /* wave 181: tail loc_DEE14 `mov     eax, [ebp+var_4]` */
  }
  LOWORD(v9) = (char)byte_1AA36C[a3];   /* wave 181: loc_DFF67 movsx ax, byte_1A236C[eax] -> loc_DEE10 */
  return v9;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 183572: using guessed type int dword_183572;
// 183576: using guessed type char byte_183576;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DFF74) --------------------------------------------------------
void sub_DFF74(int a1, char *a2)
{
  _DWORD *v4; // ebx
  int16_t v5; // dx
  int v6; // eax
  int v7; // eax
  int v8; // ecx
  int v9; // eax
  char *v10; // edi
  char *v11; // edi
  int v12; // edx
  int v13; // ebx
  int v14; // edx
  int v15; // ebx
  int v16; // edx
  int v17; // ebx
  char *v18; // eax
  char *v19; // eax
  char *v20; // eax
  char *v21; // eax
  char *v22; // eax
  char *v23; // eax
  char *v24; // eax
  char *v25; // eax
  char *v26; // [esp-4h] [ebp-268h]
  char *v27; // [esp-4h] [ebp-268h]
  char *v28; // [esp-4h] [ebp-268h]
  char *v29; // [esp-4h] [ebp-268h]
  char *v30; // [esp-4h] [ebp-268h]
  char *v31; // [esp-4h] [ebp-268h]
  char *v32; // [esp-4h] [ebp-268h]
  char *v33; // [esp-4h] [ebp-268h]
  _DWORD v34[5]; // [esp+0h] [ebp-264h] BYREF
  int16_t v35; // [esp+14h] [ebp-250h]
  _BYTE v36[526]; // [esp+18h] [ebp-24Ch]
  int v37; // [esp+226h] [ebp-3Eh]
  int v38; // [esp+22Ah] [ebp-3Ah]
  int v39; // [esp+232h] [ebp-32h]
  int v40; // [esp+236h] [ebp-2Eh]
  int v41; // [esp+23Eh] [ebp-26h]
  int v42; // [esp+242h] [ebp-22h]
  int v43; // [esp+246h] [ebp-1Eh]
  int v44; // [esp+24Ah] [ebp-1Ah]
  int v45; // [esp+258h] [ebp-Ch]
  int v46; // [esp+25Ch] [ebp-8h]
  int v47; // [esp+260h] [ebp-4h]

  if ( *(_BYTE *)(a1 + 10) )
  {
    if ( IsEvent25AtColony_2341E(((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
    {
      *(_WORD *)(a1 + 235) = 0;
      if ( a2 )
        strcpy(a2, (char *)dword_1AA31C);
    }
    else
    {
      if ( a2 )
        v4 = v34;
      else
        v4 = 0;
      v5 = sub_DE280((char *)a1, 2, v4);
      if ( *(_BYTE *)(a1 + 345) )
        v6 = 5;
      else
        v6 = 0;
      v47 = v6;
      if ( *(_BYTE *)(a1 + 340) )
        v7 = 10;
      else
        v7 = 0;
      v45 = v7;
      if ( *(_BYTE *)(a1 + 329) )
        v8 = 15;
      else
        v8 = 0;
      if ( *(_BYTE *)(a1 + 316) )
        v9 = 30;
      else
        v9 = 0;
      v46 = v9;
      *(_WORD *)(a1 + 235) = v8 + v45 + v5 + v47 + v9;
      if ( a2 )
      {
        v10 = &a2[sprintf(a2, "%s", aT1565)];
        v11 = &v10[sprintf(v10, "%s", byte_179F6E)];
        if ( v34[0] )
          v11 += sprintf(v11, "\t%+d\t%s\r", v34[0], (char *)dword_1AA2D4);
        if ( v37 )
          v11 += sprintf(v11, "\t%+d\t%s\r", v37, (char *)dword_1AA2B0);
        if ( v38 )
          v11 += sprintf(v11, "\t%+d\t%s\r", v38, (char *)dword_1AA2B8);
        v12 = 16;
        v13 = 30024;
        while ( 1 )
        {
          v12 -= 2;
          v13 -= 3753;
          if ( *(_WORD *)((char *)&v34[1] + v12) )
            v11 += sprintf(
                     v11,
                     "\t%+d\t%s %s\r",
                     *(int16_t *)((char *)&v34[1] + v12),
                     (char *)(v13 + (uint8_t*)players_197F98 + 21),
                     (char *)dword_1AA30C);
          if ( !v12 )
          {
            if ( v35 )
              v11 += sprintf(v11, "\t%+d\t%s\r", v35, (char *)dword_1AA300);
            v14 = 408;
            v15 = 2652;
            while ( 1 )
            {
              v14 -= 2;
              v15 -= 13;
              if ( *(_WORD *)&v36[v14] )
                v11 += sprintf(v11, "\t%+d\t%s\r", *(int16_t *)&v36[v14], (char *)(intptr_t)*(int *)((char *)&off_17E079 + v15));
              if ( !v14 )
              {
                v16 = 98;
                v17 = 931;
                while ( 1 )
                {
                  v16 -= 2;
                  v17 -= 19;
                  if ( *(_WORD *)&v36[v16 + 424] )
                    v11 += sprintf(
                             v11,
                             "\t%+d\t%s\r",
                             *(int16_t *)&v36[v16 + 424],
                             TECHNAME_AT(v17));
                  if ( !v16 )
                  {
                    if ( v39 )
                    {
                      v26 = (char *)dword_1AA2F8;
                      v18 = FormatSignedFraction_DDA36(v39, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v18, v26);
                    }
                    if ( v40 )
                    {
                      v27 = (char *)dword_1AA330;
                      v19 = FormatSignedFraction_DDA36(v40, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v19, v27);
                    }
                    if ( v43 )
                    {
                      v28 = (char *)dword_1AA338;
                      v20 = FormatSignedFraction_DDA36(v43, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v20, v28);
                    }
                    if ( v41 > 0 )
                    {
                      v29 = (char *)dword_1AA334;
                      v21 = FormatSignedFraction_DDA36(v41, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v21, v29);
                    }
                    if ( v41 < 0 )
                    {
                      v30 = (char *)dword_1AA340;
                      v22 = FormatSignedFraction_DDA36(v41, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v22, v30);
                    }
                    if ( v42 > 0 )
                    {
                      v31 = (char *)dword_1AA2D0;
                      v23 = FormatSignedFraction_DDA36(v42, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v23, v31);
                    }
                    if ( v42 < 0 )
                    {
                      v32 = (char *)dword_1AA2E4;
                      v24 = FormatSignedFraction_DDA36(v42, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v24, v32);
                    }
                    if ( v44 )
                    {
                      v33 = (char *)dword_1AA328;
                      v25 = FormatSignedFraction_DDA36(v44, 20);   /* returns byte_1AA344 */
                      v11 += sprintf(v11, "\t%s\t%s\r", v25, v33);
                    }
                    if ( v47 )
                      v11 += sprintf(v11, "\t+%d\t%s\r", v47, (char *)off_17EDD6);
                    if ( v45 )
                      v11 += sprintf(v11, "\t+%d\t%s\r", v45, (char *)off_17ED77);
                    if ( v8 )
                      v11 += sprintf(v11, "\t+%d\t%s\r", v8, (char *)off_17ECA6);
                    if ( v46 )
                      v11 += sprintf(v11, "\t+%d\t%s\r", v46, (char *)off_17EBAF);
                    v11 += sprintf(v11, asc_179F93);
                    sprintf(v11, "\t%+d\t%s\r", *(int16_t *)(a1 + 235), (char *)(intptr_t)dword_1AA2A4);   /* wave 184: E03BE jmp DEB08 (aDS_6) */
                    return;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  else
  {
    *(_WORD *)(a1 + 235) = 0;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 17EBAF: using guessed type _UNKNOWN *off_17EBAF;
// 17ECA6: using guessed type _UNKNOWN *off_17ECA6;
// 17ED77: using guessed type _UNKNOWN *off_17ED77;
// 17EDD6: using guessed type _UNKNOWN *off_17EDD6;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA2A4: using guessed type int dword_1AA2A4;
// 1AA2B0: using guessed type int dword_1AA2B0;
// 1AA2B8: using guessed type int dword_1AA2B8;
// 1AA2D0: using guessed type int dword_1AA2D0;
// 1AA2D4: using guessed type int dword_1AA2D4;
// 1AA2E4: using guessed type int dword_1AA2E4;
// 1AA2F8: using guessed type int dword_1AA2F8;
// 1AA300: using guessed type int dword_1AA300;
// 1AA30C: using guessed type int dword_1AA30C;
// 1AA31C: using guessed type int dword_1AA31C;
// 1AA328: using guessed type int dword_1AA328;
// 1AA330: using guessed type int dword_1AA330;
// 1AA334: using guessed type int dword_1AA334;
// 1AA338: using guessed type int dword_1AA338;
// 1AA340: using guessed type int dword_1AA340;


//----- (000E03C3) --------------------------------------------------------
void sub_E03C3( int a1)
{
  char v1[3000]; // [esp+0h] [ebp-BB8h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_DFF74(361 * a1 + (uint8_t*)colonies_192B18, v1);
  ShowTitledMessage_A5EB2(dword_1AA298, (int)(intptr_t)v1);   /* wave 184: E03EC jmp DDF24 */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA298: using guessed type int dword_1AA298;


//----- (000E03F1) --------------------------------------------------------
void sub_E03F1(char *a1, char *a2)
{
  int v3; // ecx
  int v4; // ebx
  unsigned int v5; // eax
  int v6; // eax
  uint8_t v7; // al
  uint16_t v8; // ax
  int v9; // ebx
  uint8_t v10; // al
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // ebx
  char *v15; // edi
  char *v16; // edi
  int v17; // [esp+0h] [ebp-40h]
  int v18; // [esp+4h] [ebp-3Ch]
  int v19; // [esp+8h] [ebp-38h]
  int v20; // [esp+10h] [ebp-30h]
  int v21; // [esp+14h] [ebp-2Ch]
  int v22; // [esp+18h] [ebp-28h]
  char *v23; // [esp+1Ch] [ebp-24h]
  int v24; // [esp+20h] [ebp-20h]
  int v25; // [esp+24h] [ebp-1Ch]
  int v26; // [esp+28h] [ebp-18h]
  int v27; // [esp+2Ch] [ebp-14h]
  int v28; // [esp+30h] [ebp-10h]
  int v29; // [esp+34h] [ebp-Ch]
  int v30; // [esp+38h] [ebp-8h]
  int v31; // [esp+3Ch] [ebp-4h]

  if ( !a1[10] )
  {
    *(_WORD *)(a1 + 237) = 0;
    goto LABEL_76;
  }
  if ( IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
  {
    *(_WORD *)(a1 + 237) = 0;
    if ( a2 )
      strcpy(a2, (char *)dword_1AA31C);
    goto LABEL_76;
  }
  v3 = 0;
  v4 = 3753 * *a1 + (uint8_t*)players_197F98;
  v30 = 0;
  v25 = GetColonyLeader_DD9F2(a1);
  v27 = 0;
  v24 = 0;
  v26 = 0;
  v20 = 2 * *(char *)(v4 + 2212) + 4;
  v29 = 0;
  v28 = 0;
  v22 = 0;
  v21 = 0;
  v23 = &a1[4 * (uint8_t)a1[10] + 12];
  while ( a1 + 12 < v23 )
  {
    v23 -= 4;
    v5 = *(_DWORD *)v23 & 0xF;
    if ( v5 < 8 )
    {
      if ( (uint8_t)players_197F98[v5].traits[23] )
        ++v21;
      else
        ++v22;
    }
  }
  v18 = v21 + v22;
  if ( players_197F98[*a1].objective != 100 )
    v20 += (uint8_t)byte_DD4E6[(uint8_t)difficulty_199CB0];
  v17 = (v20 * v18 + 2 - (__CFSHL__((v20 * v18 + 2) >> 31, 2) + 4 * ((v20 * v18 + 2) >> 31))) >> 2;
  if ( v18 > 0 && players_197F98[((uint8_t*)v4 - (uint8_t*)players_197F98) / 3753].traits[0] / 2 != 3 )
  {
    v6 = v17 * a1[7];
    if ( v6 < 0 )
      v3 = (10 - v6) / -20;
    else
      v3 = (v6 + 10) / 20;
  }
  v7 = planets_1930D4[*((int16_t *)a1 + 1)].special;
  if ( v7 < 4u )
    goto LABEL_25;
  if ( v7 <= 4u )
  {
    v31 = 5;
    goto LABEL_26;
  }
  if ( v7 == 5 )
    v31 = 10;
  else
LABEL_25:
    v31 = 0;
LABEL_26:
  v8 = *(_WORD *)(a1 + 277);
  if ( v8 >= 0xFFDBu && (v8 <= 0xFFDBu || v8 >= 0xFFFEu) )
  {
    v19 = *(int16_t *)(a1 + 233);
    if ( v19 - (uint8_t)a1[240] > 0 )
    {
      if ( g_orion150 )   /* 1.50 0E0601, E0606: sub_1E2090 - words 23CE02 / 23CE00 in % */
        v30 = ((v19 - (uint8_t)a1[240])
               * *(uint16_t *)Hook150_Eseg(*(_BYTE *)(v4 + 2231) ? 0x23CE02 : 0x23CE00) + 99) / 100;
      else if ( *(_BYTE *)(v4 + 2231) )
        v30 = v19 - (uint8_t)a1[240];
      else
        v30 = (v19 - (uint8_t)a1[240] + 1) / 2;
    }
  }
  v9 = v31 + v17;
  if ( g_orion150 )   /* 1.50 0E0634, E0639: sub_1E2BFA - words 23CDE8 / 23CDE6 / 23CDE4 in % */
  {
    if ( players_197F98[*a1].techs[75] == 3 )
      v27 = v9 * *(uint16_t *)Hook150_Eseg(0x23CDE8) / 100;
    if ( a1[339] )
      v24 = v9 * *(uint16_t *)Hook150_Eseg(0x23CDE6) / 100;
    if ( a1[349] )
      v26 = v9 * *(uint16_t *)Hook150_Eseg(0x23CDE4) / 100;
  }
  else
  {
  if ( players_197F98[*a1].techs[75] == 3 )
    v27 = v9 / 2;
  if ( a1[339] )
    v24 = v31 + v17;
  if ( a1[349] )
    v26 = v9 / 2;
  }
  v10 = (uint8_t)players_197F98[*a1].traits[0];
  if ( v10 >= 4u )
  {
    if ( v10 <= 4u )
    {
      v11 = g_orion150 ? v9 * (5 * *(int8_t *)Hook150_Eseg(0x23D0E4)) / 100 : v9 / 2;   /* 1.50 0E0689: sub_1E1741 */
    }
    else
    {
      if ( v10 != 5 )
        goto LABEL_46;
      v11 = g_orion150 ? v9 * (5 * *(int8_t *)Hook150_Eseg(0x23D0E5)) / 100   /* 1.50 0E0692: sub_1E175B */
                       : (3 * v9 - (__CFSHL__((3 * v9) >> 31, 2) + 4 * ((3 * v9) >> 31))) >> 2;
    }
    v29 = v11;
  }
LABEL_46:
  if ( v25 == -1 )
    goto LABEL_52;
  v12 = leaders_1930DC + 59 * v25;
  if ( (*(_BYTE *)(v12 + 42) & 0x20) != 0 )
  {
    v13 = 3 * ((int16_t)GetLeaderLevelForPlayer_94951(v25) + 1) * v9 + 10;
    v14 = 20;
  }
  else
  {
    if ( (*(_BYTE *)(v12 + 42) & 0x10) == 0 )
      goto LABEL_52;
    v13 = v9 * ((int16_t)GetLeaderLevelForPlayer_94951(v25) + 1) + 5;
    v14 = 10;
  }
  v28 = v13 / v14;
LABEL_52:
  *(_WORD *)(a1 + 237) = *(_WORD *)(a1 + 295) + v29 + v26 + v24 + v27 + v30 + v31 + v3 + v17 + v28;
  if ( a2 )
  {
    v15 = &a2[sprintf(a2, "%s", aT1565)];
    v16 = &v15[sprintf(v15, "%s", byte_179F6E)];
    if ( v17 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v17, (char *)dword_1AA2AC);
    if ( v3 > 0 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v3, (char *)dword_1AA334);
    if ( v3 < 0 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v3, (char *)dword_1AA340);
    if ( v31 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v31, (char *)dword_1AA2D8);
    if ( v28 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v28, (char *)dword_1AA328);
    if ( v27 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v27, (char *)off_17EC93);
    if ( v24 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v24, (char *)off_17ED64);
    if ( v26 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v26, (char *)off_17EE22);
    if ( v29 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v29, (char *)dword_1AA2D0);
    if ( v30 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v30, (char *)dword_1AA29C);
    if ( *(_WORD *)(a1 + 295) )
      v16 += sprintf(v16, "\t%+d\t%s\r", *(int16_t *)(a1 + 295), (char *)dword_1AA2C0);
    v16 += sprintf(v16, asc_179F93);
    sprintf(v16, "\t%+d\t%s\r", *(int16_t *)(a1 + 237), (char *)(intptr_t)dword_1AA2DC);   /* wave 184: E08C3 jmp DEB08 (aDS_6) */
    return;
  }
LABEL_76:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 17EC93: using guessed type _UNKNOWN *off_17EC93;
// 17ED64: using guessed type _UNKNOWN *off_17ED64;
// 17EE22: using guessed type _UNKNOWN *off_17EE22;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA29C: using guessed type int dword_1AA29C;
// 1AA2AC: using guessed type int dword_1AA2AC;
// 1AA2C0: using guessed type int dword_1AA2C0;
// 1AA2D0: using guessed type int dword_1AA2D0;
// 1AA2D8: using guessed type int dword_1AA2D8;
// 1AA2DC: using guessed type int dword_1AA2DC;
// 1AA31C: using guessed type int dword_1AA31C;
// 1AA328: using guessed type int dword_1AA328;
// 1AA334: using guessed type int dword_1AA334;
// 1AA340: using guessed type int dword_1AA340;


//----- (000E08C8) --------------------------------------------------------
void sub_E08C8( int a1)
{
  char v1[3000]; // [esp+0h] [ebp-BB8h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_E03F1((char *)(361 * a1 + (uint8_t*)colonies_192B18), v1);
  ShowTitledMessage_A5EB2(dword_1AA2A0, (int)(intptr_t)v1);   /* wave 184: E08F1 jmp DDF24 */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA2A0: using guessed type int dword_1AA2A0;


//----- (000E08F6) --------------------------------------------------------
int sub_E08F6(char *a1)
{
  int result; // eax

  result = *(int16_t *)(a1 + 233) - (uint8_t)a1[240];
  if ( result > 0 )
  {
    result = result * players_197F98[*a1].taxRate / 100;
    *(_WORD *)(a1 + 295) = result;
    *(_WORD *)(a1 + 233) -= result;
  }
  else
  {
    *(_WORD *)(a1 + 295) = 0;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E094F) --------------------------------------------------------
void sub_E094F(int a1)
{
  int v2; // esi
  int16_t i; // dx

  if ( *(_BYTE *)(a1 + 10) )
  {
    if ( IsEvent25AtColony_2341E(((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
    {
      *(_BYTE *)(a1 + 242) = 0;
    }
    else
    {
      v2 = 0;
      for ( i = 0; i < 49; ++i )
      {
        if ( *(_BYTE *)(i + a1 + 310) )
          v2 += *(int16_t *)((char *)&word_17EB49 + 19 * i);
      }
      if ( g_orion150 )   /* 1.50 E09C2, E09CE, 0E09F1: sub_1E48C6 - +114h * byte 23CD1E after the bonus */
        *(_BYTE *)(a1 + 242) = ((*((uint8_t *)&word_DD4BA + *(uint8_t *)(a1 + 226)) + 100) * (100 * v2) + 5000) / 10000
                             + *(uint8_t *)(a1 + 276) * *Hook150_Eseg(0x23CD1E);
      else
      *(_BYTE *)(a1 + 242) = ((*((uint8_t *)&word_DD4BA + *(uint8_t *)(a1 + 226)) + 100)
                            * (100 * *(uint8_t *)(a1 + 276) + 100 * v2)
                            + 5000)
                           / 10000;
    }
  }
  else
  {
    *(_BYTE *)(a1 + 242) = 0;
  }
  *(_WORD *)(a1 + 249) = *(uint8_t *)(a1 + 242) - *(_WORD *)(a1 + 237);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}
// DD4BA: using guessed type int16_t word_DD4BA;
// 17EB49: using guessed type int16_t word_17EB49;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000E0A14) --------------------------------------------------------
int sub_E0A14(int a1)
{
  return 2 * (a1 + 1);
}


