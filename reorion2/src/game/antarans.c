#include <stdarg.h>
#include "orion_common.h"

/* Antaran forces (0x63D92 - 0x645EC) */

//----- (00063D92) --------------------------------------------------------
/* wave 181: tests al of sub_63EDD and of LogAntaranShips_643A0 (0x63DBB / 0x63DCB). The
   original has no argument - eax is overwritten at once - and passes the eax
   of sub_63EDD on to LogAntaranShips_643A0; a1 is kept for the callers. */
void UpdateAntarans_63D92( int a1)
{
  int v1; // eax

  if ( stardate_192FD8 == 35000 )
    byte_19B89A = 0;
  sub_645EC();
  BuildAntaranOffensiveForce_63FCB();
  BuildAntaranDefensiveForce_63F9C();
  v1 = (uint8_t)sub_63EDD();
  if ( (char)v1 )
  {
    word_199174 = 0;
    if ( LogAntaranShips_643A0(v1) )
      dword_1991B1 = stardate_192FD8;
  }
}
// 192FD8: using guessed type int stardate_192FD8;
// 199174: using guessed type int16_t word_199174;
// 1991B1: using guessed type int dword_1991B1;
// 19B89A: using guessed type char byte_19B89A;


//----- (00063DDA) --------------------------------------------------------
int sub_63DDA()
{
  int v0; // ebx
  int v1; // edx
  int v2; // eax

  v0 = 0;
  v1 = 0;
  do
  {
    v2 = (int16_t)v1;
    LOWORD(v2) = word_19917A[(int16_t)v1] * (uint8_t)byte_181734[(int16_t)v1];
    ++v1;
    v0 += v2;
  }
  while ( (int16_t)v1 < 9 );
  return v0;
}
// 19917A: using guessed type int16_t word_19917A[4];


//----- (00063E4C) --------------------------------------------------------
int sub_63E4C_131()
{
  int result; // eax

  result = 0;
  if ( !byte_199CB5 )
    return 200;
  if ( (uint8_t)byte_199CB5 <= 1u )
    return 100;
  return result;
}
// 199CB5: using guessed type char byte_199CB5;


//----- (00063E73) --------------------------------------------------------
/* wave 181: returns ebx through loc_63E00 `mov eax, ebx`. */
int sub_63E73()
{
  int v0; // ebx
  int v1; // edx
  int v2; // eax

  v0 = 0;
  v1 = 0;
  do
  {
    v2 = (int16_t)v1;
    LOWORD(v2) = word_19918C[(int16_t)v1] * (uint8_t)byte_181734[(int16_t)v1];
    ++v1;
    v0 += v2;
  }
  while ( (int16_t)v1 < 9 );
  return v0;
}
// 19918C: using guessed type int16_t word_19918C[9];


//----- (00063E9E) --------------------------------------------------------
int16_t sub_63E9E()
{
  int16_t v0; // cx
  int v1; // eax
  int16_t v2; // dx
  int16_t v3; // ax

  v0 = 0;
  v1 = 0;
  do
  {
    v2 = word_19917A[(int16_t)v1] * (uint8_t)byte_181734[(int16_t)v1];
    ++v1;
    v0 += v2;
  }
  while ( (int16_t)v1 < 9 );
  v3 = sub_63E73();
  return antaranDefensiveForce_199178 + antaranOffensiveForce_199176 + v0 + v3;
}
// 199176: using guessed type int16_t antaranOffensiveForce_199176;
// 199178: using guessed type int16_t antaranDefensiveForce_199178;
// 19917A: using guessed type int16_t word_19917A[4];


//----- (00063EDD) --------------------------------------------------------
/* wave 181: rewritten from the asm - v3 (sub_63E73) and the result of
   Random_1247A0 were lost, and the function returns al: 0 (0x63F37) or bh
   (0x63F98). */
char sub_63EDD()
{
  int v0; // edx
  int16_t v2; // si
  int16_t v6; // di
  int16_t i; // dx
  char v9; // bl
  char v10; // bh

  v0 = sub_63DDA();
  v6 = (int16_t)(sub_63E73() + v0);
  v9 = 0;
  v10 = 0;
  v6 += antaranOffensiveForce_199176;
  v6 += antaranDefensiveForce_199178;
  v2 = 0;
  for ( i = 0; i < 9; ++i )
    v2 += (int16_t)((uint8_t)byte_181734[i] * word_19918C[i]);
  if ( 4 * v2 < v6 )
    return 0;
  for ( i = 0; i < 9 && !v9; ++i )
  {
    if ( word_19918C[i] - word_19919E[i] > 0 )
      v9 = 1;
  }
  if ( v9 )
    ++word_199174;
  if ( word_199174 > 0 && (int16_t)(Random_1247A0(0xC8u) - 1) < word_199174 + 1 )
    v10 = 1;
  return v10;
}
// 199174: using guessed type int16_t word_199174;
// 199176: using guessed type int16_t antaranOffensiveForce_199176;
// 199178: using guessed type int16_t antaranDefensiveForce_199178;
// 19918C: using guessed type int16_t word_19918C[9];
// 19919E: using guessed type int16_t word_19919E[9];


//----- (00063F9C) --------------------------------------------------------
int16_t BuildAntaranDefensiveForce_63F9C()
{
  strcpy((char *)&textBuffer_18FF78, "defensive");
  return BuildAntaranForce_63FF0(&antaranDefensiveForce_199178, (int)word_19917A, (int)byte_181746, 0);
}
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 199178: using guessed type int16_t antaranDefensiveForce_199178;
// 19917A: using guessed type int16_t word_19917A[4];


//----- (00063FCB) --------------------------------------------------------
/* wave 181: shared tail loc_63FBC - copies "offensive" to textBuffer_18FF78 and
   calls BuildAntaranForce_63FF0 (like BuildAntaranDefensiveForce_63F9C with the offensive counters). */
int16_t BuildAntaranOffensiveForce_63FCB()
{
  strcpy((char *)&textBuffer_18FF78, "offensive");
  return BuildAntaranForce_63FF0(&antaranOffensiveForce_199176, (int)word_19918C, g_orion150 ? (int)(intptr_t)Hook150_Eseg(0x23FC62) : (int)byte_18173D, 1);   /* 1.50 63FD5 */
}


//----- (00063FF0) --------------------------------------------------------
int16_t BuildAntaranForce_63FF0(int16_t *a1, int a2, int a3, int a4)
{
  char v5; // cl
  int64_t v6; // rax
  int16_t v7; // si
  int16_t v8; // bx
  _BOOL1 v9; // al
  char *v10; // eax
  int16_t *v11; // edi
  int64_t v12; // rax
  char *v13; // edi
  int16_t *v14; // edi
  int64_t v15; // rax
  char *v16; // edi
  int64_t v17; // rax
  int16_t *v18; // edi
  char *v19; // edi
  int64_t v20; // rax
  _WORD *v21; // eax
  int v22; // esi
  int v23; // ebx
  int16_t *v25; // [esp-4h] [ebp-58h]
  int16_t *v26; // [esp-4h] [ebp-58h]
  int16_t *v27; // [esp-4h] [ebp-58h]
  char v31[20]; // [esp+Ch] [ebp-48h] BYREF
  char v32[20]; // [esp+20h] [ebp-34h] BYREF
  char v33[20]; // [esp+34h] [ebp-20h] BYREF
  int v34; // [esp+48h] [ebp-Ch]
  int v35; // [esp+4Ch] [ebp-8h]
  char v36; // [esp+50h] [ebp-4h]
  /* 1.50 64017, 64076, 64083, 6421D, 6428C, 642FB: working copy of byte_181734, sub_1FBEDB fills it */
  char *cost = g_orion150 ? (char *)Hook150_Eseg(0x23FC6E) : byte_181734;
  /* 1.50 64272, 6427F: working copy of byte_18173D */
  char *max_off = g_orion150 ? (char *)Hook150_Eseg(0x23FC62) : byte_18173D;

  HIDWORD(v6) = stardate_192FD8;
  v5 = 0;
  v34 = HIDWORD(v6) - 35000 - (int16_t)sub_63E4C();
  HIWORD64(v6) = HIWORD(a1);
  LOWORD(v6) = (uint8_t)cost[0];
  v36 = 0;
  if ( (uint8_t)cost[0] > *a1 )
LABEL_2:
    v5 = 1;
  while ( !v5 )
  {
    v7 = -1;
    v8 = byte_199CB5 == 2;
    do
    {
      v9 = (v8 || (int16_t)sub_647D7() >= v34) && (v8 != 1 || (int16_t)sub_6481B() >= v34);
      if ( v9
        && cost[v8]
        && (WORD2(v6) = (uint8_t)cost[v8], v35 = HIDWORD(v6),
                                                          HIWORD64(v6) = HIWORD(a1),
                                                          *a1 >= (int16_t)v35)
        && (HIDWORD(v6) = a2 + 2 * v8, *(uint8_t *)(a3 + v8) > (int16_t)*(_WORD *)HIDWORD(v6)) )
      {
        if ( !v36 )
        {
          v36 = 1;
          if ( a4 )
            v10 = aOffensive_0;
          else
            v10 = aDefensive_0;
          sprintf(&textBuffer_18FF78, "\n(%4d.%d) Building Antaran %s ships:", stardate_192FD8 / 10, stardate_192FD8 % 10, v10);
          if ( a4 )
          {
            v14 = &textBuffer_18FF78;
            v15 = sprintf(&textBuffer_18FF78, aCurrentOffShip);
            HIDWORD(v15) = 0;   /* xor edx, edx before the call */
            do
            {
              sprintf(v31, "%2d ", word_19918C[SWORD2(v15)]);
              ++HIDWORD(v15);   /* inc edx: sprintf_ keeps edx (the counter) */
              v26 = v14;
              v16 = (char *)v14 - 1;
              do
                ++v16;
              while ( *v16 );
              strcpy(v16, v31);
              v14 = v26;
            }
            while ( SWORD2(v15) < 9 );
            v17 = sprintf(v26, aOffShipsDeploy);
            HIDWORD(v17) = 0;   /* xor edx, edx before the call */
            v18 = &textBuffer_18FF78;
            do
            {
              sprintf(v32, "%2d ", word_19919E[SWORD2(v17)]);
              ++HIDWORD(v17);   /* inc edx: sprintf_ keeps edx (the counter) */
              v27 = v18;
              v19 = (char *)v18 - 1;
              do
                ++v19;
              while ( *v19 );
              strcpy(v19, v32);
              v18 = v27;
            }
            while ( SWORD2(v17) < 9 );
          }
          else
          {
            v11 = &textBuffer_18FF78;
            v12 = sprintf(&textBuffer_18FF78, aCurrentDefShip);
            HIDWORD(v12) = 0;   /* xor edx, edx before the call */
            do
            {
              sprintf(v33, "%2d ", word_19917A[SWORD2(v12)]);
              ++HIDWORD(v12);   /* inc edx: sprintf_ keeps edx (the counter) */
              v25 = v11;
              v13 = (char *)v11 - 1;
              do
                ++v13;
              while ( *v13 );
              strcpy(v13, v33);
              v11 = v25;
            }
            while ( SWORD2(v12) < 9 );
          }
        }
        v20 = sprintf(
                &textBuffer_18FF78,
                "-------- building size %d, resources = %d, n_ships[%d] = %d",
                v8,
                *a1,
                v8,
                *(int16_t *)(a2 + 2 * v8));
        v7 = v8;
        v6 = sprintf(
               &textBuffer_18FF78,
               "-------- n_max_ships[%d] = %d, cost = %d",
               HIDWORD(v20),
               *(uint8_t *)(HIDWORD(v20) + a3),
               (uint8_t)cost[HIDWORD(v20)]);
      }
      else
      {
        ++v8;
      }
      LOWORD(v6) = v7;
    }
    while ( v7 == -1 && v8 < 9 );
    HIDWORD(v6) = v7;
    if ( v7 == -1 )
      goto LABEL_2;
    v21 = (_WORD *)(a2 + 2 * v7);
    ++*v21;
    if ( v7 <= 2 && (uint8_t)max_off[v7] == *v21 )
      max_off[v7] = 0;
    *a1 -= (uint8_t)cost[v7];
    v6 = sprintf(
           &textBuffer_18FF78,
           "-------- after build: resources = %3d, n_ships[%d] = %2d",
           *a1,
           v7,
           *(int16_t *)(a2 + 2 * v7));
    if ( v7 == 4 && !byte_19B89A && (uint8_t)difficulty_199CB0 > 2u )
    {
      byte_19B89A = 1;
      v22 = 0;
      do
      {
        v23 = (int16_t)v22;
        LODWORD(v6) = 90 * (uint8_t)byte_181734[(int16_t)v22] / 100;
        HIDWORD(v6) = 90 * (uint8_t)byte_181734[(int16_t)v22++] % 100;
        cost[v23] = v6;
      }
      while ( (int16_t)v22 < 9 );
    }
  }
  return v6;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 192FD8: using guessed type int stardate_192FD8;
// 19917A: using guessed type int16_t word_19917A[4];
// 19918C: using guessed type int16_t word_19918C[9];
// 19919E: using guessed type int16_t word_19919E[9];
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB5: using guessed type char byte_199CB5;
// 19B89A: using guessed type char byte_19B89A;


//----- (00064311) --------------------------------------------------------
int sub_64311( int a1, int a2, int16_t *a3)
{
  int16_t i; // cx
  int16_t j; // di
  int16_t v7; // dx
  int16_t v8; // ax
  int16_t v9; // cx
  int result; // eax

  *a3 = 0;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    if ( sub_7826A(i, a1) )
      *(_WORD *)(a2 + 2 * (*a3)++) = i;
  }
  for ( j = 0; ; ++j )
  {
    result = *a3 / 2;
    if ( result <= j )
      break;
    v7 = Random_1247A0(*a3) - 1;
    v8 = Random_1247A0(*a3) - 1;
    if ( v7 != v8 )
    {
      v9 = *(_WORD *)(a2 + 2 * v7);
      *(_WORD *)(a2 + 2 * v7) = *(_WORD *)(a2 + 2 * v8);
      *(_WORD *)(a2 + 2 * v8) = v9;
    }
  }
  return result;
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00064395) --------------------------------------------------------
int sub_64395()
{
  return stardate_192FD8 - 35000;
}
// 192FD8: using guessed type int stardate_192FD8;


//----- (000643A0) --------------------------------------------------------
/* wave 181: rewritten from the asm. The two "%2d " loops count in dx; Hex-Rays
   had merged the counter with sprintf's return and the loops never ended
   (textBuffer_18FF78 overflowed -> __fastfail on TURN). The second sprintf really
   overwrites the first line (edi is reset to textBuffer_18FF78). Returns al:
   0 when sub_A1762 finds no ship (0x644D0), 1 otherwise (0x64596). */
char LogAntaranShips_643A0(int a1)
{
  int16_t v1; // ax (cwde after sub_22F5C)
  int16_t i; // dx
  int16_t v8; // si
  int16_t v11; // cx
  int v12; // edx
  uint8_t *v16; // eax
  _BYTE v21[100]; // [ebp-B8h] BYREF
  char v22[20]; // [ebp-54h] BYREF
  char v23[20]; // [ebp-40h] BYREF
  _BYTE v24[16]; // [ebp-2Ch] BYREF
  int16_t v25[2]; // [ebp-1Ch] BYREF
  int v26; // [ebp-18h]
  int v27; // [ebp-14h]
  int v28; // [ebp-10h]
  int v29; // [ebp-Ch]
  int v30; // [ebp-8h]
  char v31; // [ebp-4h]

  v1 = sub_22F5C(a1);
  v31 = 0;
  v29 = sub_645A4(v1);
  v30 = 0;
  sprintf((char *)&textBuffer_18FF78, aShipsBySize);
  for ( i = 0; i < 9; ++i )
  {
    sprintf(v23, "%2d ", word_19918C[i]);
    strcat((char *)&textBuffer_18FF78, v23);
  }
  sprintf((char *)&textBuffer_18FF78, aShipsDeployedB);
  for ( i = 0; i < 9; ++i )
  {
    sprintf(v22, "%2d ", word_19919E[i]);
    strcat((char *)&textBuffer_18FF78, v22);
  }
  v26 = v29 + 500;
  while ( !v31 )
  {
    memset(v25, -1, 4);
    v8 = sub_6478D();
    if ( v8 < 0 )
    {
      v31 = 1;
      continue;
    }
    CreateAntaranDesign_5514C((int)v21, v8);
    if ( (int16_t)v30 )
    {
      v11 = (int16_t)sub_100010(8, v21, (int16_t)v27, (int16_t)v28);
    }
    else
    {
      v11 = (int16_t)sub_A1762((int16_t)v29, 8, v21, 1);
      if ( v11 == -1 )
        return 0;
      v12 = 129 * v11;
      v27 = *(int16_t *)(((uint8_t*)ships_197F9C) + v12 + 103);
      v28 = *(int16_t *)(((uint8_t*)ships_197F9C) + v12 + 105);
    }
    if ( v11 == -1 )
    {
      v31 = 1;
    }
    else
    {
      ++word_19919E[v8];
      v25[0] = v11;
      CalcFleetTravel_FF799(v25, (int16_t)v29, v24);
      if ( v24[5] )
      {
        SetShipsDestination_FFD08(v25, (int16_t)v29, v24);
        v16 = ((uint8_t*)ships_197F9C) + 129 * v11;
        *(_BYTE *)(v16 + 100) = 1;
        *(_WORD *)(v16 + 101) = v26;
        *(_BYTE *)(v16 + 113) = 2;
        *(_WORD *)(v16 + 114) = word_17D17E + 1;
      }
    }
    if ( (int16_t)v30 >= 5 || v11 == -1 )
      v31 = 1;
    ++v30;
  }
  return 1;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D17E: using guessed type int16_t word_17D17E;
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 197F9C: using guessed type int ships_197F9C;
// 19918C: using guessed type int16_t word_19918C[9];
// 19919E: using guessed type int16_t word_19919E[9];


//----- (000645A4) --------------------------------------------------------
int sub_645A4( int a1)
{
  int v1; // ecx
  int16_t i; // dx
  _BYTE v4[144]; // [esp+0h] [ebp-94h] BYREF
  int16_t v5; // [esp+90h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = -1;
  sub_64311(a1, (int)v4, &v5);
  for ( i = 0; i < v5; ++i )
  {
    if ( Random_1247A0(i + 1) == 1 )
    {
      v1 = 2 * i;
      LOWORD(v1) = *(_WORD *)&v4[v1];
    }
  }
  return v1;
}


//----- (000645EC) --------------------------------------------------------
char sub_645EC()
{
  int v0; // edx
  int v1 = 0; // eax
  int v2; // edx
  int v3; // ebx
  int16_t v4; // ax
  int16_t v5; // si
  int v6; // ecx

  v0 = stardate_192FD8;
  LOWORD(v1) = sub_63E4C();
  v2 = v0 - 35000 - (int16_t)v1;
  if ( v2 > 0 )
  {
    v1 = v2 / 25;
    if ( !(v2 % 25) )
    {
      v3 = v2 / 25;
      v4 = 100;
      if ( difficulty_199CB0 == 3 )
      {
        v4 = 150;
      }
      else if ( difficulty_199CB0 == 4 )
      {
        v4 = 200;
      }
      v5 = 100;
      if ( difficulty_199CB0 == 3 )
      {
        v5 = 150;
      }
      else if ( difficulty_199CB0 == 4 )
      {
        v5 = 200;
      }
      antaranOffensiveForce_199176 += (v3 * v4 + 99) / 100;
      v6 = (v3 * v5 + 99) / 100;
      LOBYTE(v1) = sub_646BD();
      if ( (_BYTE)v1 )
        antaranOffensiveForce_199176 += v6;
      else
        antaranDefensiveForce_199178 += v6;
    }
  }
  return v1;
}
// 192FD8: using guessed type int stardate_192FD8;
// 199176: using guessed type int16_t antaranOffensiveForce_199176;
// 199178: using guessed type int16_t antaranDefensiveForce_199178;
// 199CB0: using guessed type char difficulty_199CB0;


