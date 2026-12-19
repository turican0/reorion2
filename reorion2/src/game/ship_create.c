#include <stdarg.h>
#include "orion_common.h"

/* ship ratings, Antaran and default designs, upgrades (0x54D80 - 0x589D6) */

//----- (00054D80) --------------------------------------------------------
/* wave 182: the original gets the 99-byte ship record by value (25 stack
   dwords, fields at &a6 + 3 = byte 23 ...); on x64 the arguments are not one
   block, so the port passes the record's address. */
int16_t *CalcDesignCombatRatings_54D80(const uint8_t *a1, int16_t *a26, _WORD *a27, int16_t *a28)
{
  int16_t v28; // si
  int16_t v29; // bx
  int16_t v30; // cx
  int16_t v31; // cx
  int v32; // flag bits at +23

  v32 = (int)(intptr_t)(a1 + 23);
  v28 = word_17FE00[11 * a1[21]];
  v29 = 0;
  if ( (uint16_t)GetBit_1276F0(v32, 5u) )
    v28 += 50;
  v30 = a1[96];   /* 0x54DB4 movzx cx, byte [ebp+arg_60] */
  if ( (uint16_t)GetBit_1276F0(v32, 2u) )
    v30 += 5;
  v31 = 5 * v30;
  if ( (uint16_t)GetBit_1276F0(v32, 9u) )
    v29 = 70;
  if ( (uint16_t)GetBit_1276F0(v32, 0x11u) )
  {
    v31 += 100;
    v29 += 50;
  }
  if ( (uint16_t)GetBit_1276F0(v32, 0x12u) )
  {
    v31 += 50;
    v29 += 25;
  }
  if ( (uint16_t)GetBit_1276F0(v32, 0x15u) )
    v29 += 100;
  if ( (uint16_t)GetBit_1276F0(v32, 0x26u) )
    v29 += 130;
  *a27 = v31;
  *a28 = v29;
  *a26 = v28;
  return a26;
}
// 17FE00: using guessed type int16_t word_17FE00[];


//----- (00054E5B) --------------------------------------------------------
int CalcShipCombatRatings_54E5B(int a1, _WORD *a2, _WORD *a3, _WORD *a4)
{
  int v4; // ebx
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // ebx
  int v9; // eax
  int v10; // eax
  int result; // eax
  int v12[28]; // [esp-70h] [ebp-8Ch] BYREF
  _WORD *v13; // [esp+0h] [ebp-1Ch]
  _WORD *v14; // [esp+4h] [ebp-18h]
  _WORD *v15; // [esp+8h] [ebp-14h]
  int v16; // [esp+Ch] [ebp-10h]
  int v17; // [esp+10h] [ebp-Ch] BYREF
  int v18; // [esp+14h] [ebp-8h] BYREF
  int v19; // [esp+18h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v16 = a1;
  v15 = a2;
  v14 = a3;
  v13 = a4;
  v4 = 129 * (int16_t)a1;
  v17 = 0;
  v18 = 0;
  v19 = 0;
  qmemcpy(v12, (void *)(v4 + ((uint8_t*)ships_197F9C)), 0x63u);
  CalcDesignCombatRatings_54D80((const uint8_t *)v12, (int16_t *)&v19, (_WORD *)&v17, (int16_t *)&v18);   /* wave 182 */
  v5 = *(int16_t *)(v4 + ((uint8_t*)ships_197F9C) + 116);
  if ( v5 > -1 )
  {
    v6 = sub_3677D(v5);
    v17 += v6;
    v18 = (int16_t)v6 / 2 + (int16_t)v18;
    v7 = sub_367AE(*(_WORD *)(v4 + ((uint8_t*)ships_197F9C) + 116));
    v19 += v7;
  }
  v8 = 129 * (int16_t)v16 + ((uint8_t*)ships_197F9C);
  v17 += (uint16_t)word_17D172[4 * *(uint8_t *)(v8 + 113)];
  v18 = word_17D172[4 * *(uint8_t *)(v8 + 113)] / 2 + (int16_t)v18;
  v19 += (uint16_t)word_17D170[4 * *(uint8_t *)(v8 + 113)];
  if ( *(char *)(v8 + 99) < 8 )
  {
    v9 = 3753 * *(char *)(v8 + 99);
    LOWORD(v9) = *(char *)((uint8_t*)players_197F98 + v9 + 2213);
    v17 += v9;
    v18 = players_197F98[*(char *)(v8 + 99)].traits[6] / (g_orion150 ? 1 : 2) + (int16_t)v18;   /* 1.50 54F62: nop */
    v10 = 3753 * *(char *)(v8 + 99);
    LOWORD(v10) = *(char *)((uint8_t*)players_197F98 + v10 + 2214);
    v19 += v10;
    if ( g_orion150 && *(_BYTE *)(v8 + 17) )   /* 1.50 054F8C: sub_1E157B */
    {
      v17 = 0;
      v18 = 0;
    }
    else if ( g_orion150 && byte_199CB4 == 1 )
      v17 += 10 * (GetBestDrive_56726(*(char *)(v8 + 99)) - 1) + word_180036[18 * *(char *)(v8 + 16)];
    else if ( (uint8_t)players_197F98[*(char *)(v8 + 99)].traits[29] )
      v17 += 20;
  }
  *v15 = v17;
  *v14 = v18;
  result = v19;
  *v13 = v19;
  return result;
}
// 54E5B: could not find valid save-restore pair for ebx
// 17D170: using guessed type int16_t word_17D170[];
// 17D172: using guessed type int16_t word_17D172[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (00054FBF) --------------------------------------------------------
void sub_54FBF( int a1)
{
  bool v2; // ecx
  int16_t i; // cx
  int v4; // ebx
  int16_t v5; // dx
  int16_t v6; // di
  int16_t v7; // bx
  int v8; // edx
  int v9; // [esp+4h] [ebp-Ch]
  int v10; // [esp+8h] [ebp-8h]
  int v11; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = byte_199CB5 != 2 && players_197F98[a1].objective == 100;
  if ( byte_199CB4 == 1 )
  {
    for ( i = 0; i < 6; ++i )
    {
      v4 = 99 * i;
      v9 = 3753 * a1;
      MemClear_127776((_BYTE *)(v4 + v9 + (uint8_t*)players_197F98 + 806), 0x63u);
      v5 = i;
      InitShipDesign_57871(a1, v5, v9 + (uint8_t*)players_197F98 + 806 + v4);
    }
  }
  else
  {
    combatViewX_1998F0 = -1000;
    v6 = 1;
    v11 = 1 - v2;
    sub_616A5(a1, 3753 * a1 + (uint8_t*)players_197F98 + 806, 0);
    combatViewX_1998F0 = 0;
    do
    {
      v10 = 3753 * a1;
      v7 = v11++;
      v8 = 99 * v6++ + (uint8_t*)players_197F98 + v10 + 806;
      sub_616A5(a1, v8, v7);
    }
    while ( v6 < (g_orion150 ? 6 : 5) );   /* 1.50 550C9: cmp di, 6 */
    if ( *(_BYTE *)(v10 + (uint8_t*)players_197F98 + 40) == 100 )
    {
      if ( !g_orion150 )   /* 1.50 550E6: nop */
        MemClear_127776((_BYTE *)(v10 + (uint8_t*)players_197F98 + 1301), 0x63u);
    }
    else
    {
      sub_616A5(a1, v10 + (uint8_t*)players_197F98 + 1301, 5);
      GetShipName_6C897(
        *(uint8_t *)(v10 + (uint8_t*)players_197F98 + 37),
        *(uint8_t *)(v10 + (uint8_t*)players_197F98 + 1317),
        *(char *)(v10 + (uint8_t*)players_197F98 + 1393) % 8,
        (char *)(v10 + (uint8_t*)players_197F98 + 1301));
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56A34 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;


//----- (0005514C) --------------------------------------------------------
char CreateAntaranDesign_5514C(int a1, int a2)
{
  int v2; // ebx
  int v3; // ecx
  unsigned int v4; // edx
  int v5; // ebx
  unsigned int v6; // edx
  int v7; // ecx
  unsigned int v8; // edx
  unsigned int v9; // edx

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a2 )
  {
    case 0:
      v2 = a1;
      MemClear_127776((_BYTE *)a1, 0x63u);
      strcpy((char *)a1, "Raider");
      *(_BYTE *)(a1 + 17) = 0;
      *(_BYTE *)(a1 + 18) = 0;
      *(_BYTE *)(a1 + 21) = 5;
      *(_BYTE *)(a1 + 16) = 0;
      *(_BYTE *)(a1 + 22) = 6;
      *(_BYTE *)(a1 + 20) = 1;
      *(_BYTE *)(a1 + 19) = 5;
      *(_WORD *)(a1 + 28) = 4;
      *(_BYTE *)(a1 + 32) = 1;
      *(_WORD *)(a1 + 33) = 0;
      *(_BYTE *)(a1 + 35) = 0;
      *(_BYTE *)(a1 + 30) = 2;
      *(_BYTE *)(a1 + 31) = 2;
      *(_WORD *)(a1 + 36) = 24;
      *(_BYTE *)(a1 + 40) = Hook150_CodeByte(0x553C1, 15);
      *(_WORD *)(a1 + 41) = 0;
      *(_BYTE *)(a1 + 43) = 0;
      *(_BYTE *)(a1 + 38) = 1;
      *(_BYTE *)(a1 + 39) = 1;
      SetBit_127712(a1 + 23, 7u);
      SetBit_127712(v2 + 23, 0x18u);
      if ( (uint8_t)difficulty_199CB0 > 2u )
        SetBit_127712(v2 + 23, 9u);
      a1 = 46 * *(uint8_t *)(v2 + 19);
      *(_BYTE *)(v2 + 92) = 0;
      goto LABEL_5;
    case 1:
      v2 = a1;
      MemClear_127776((_BYTE *)a1, 0x63u);
      strcpy((char *)a1, "Marauder");
      *(_BYTE *)(a1 + 17) = 0;
      *(_BYTE *)(a1 + 18) = 0;
      *(_BYTE *)(a1 + 21) = 5;
      *(_BYTE *)(a1 + 16) = 1;
      *(_BYTE *)(a1 + 22) = 6;
      *(_BYTE *)(a1 + 20) = 1;
      *(_BYTE *)(a1 + 19) = 5;
      *(_WORD *)(a1 + 28) = 4;
      *(_BYTE *)(a1 + 32) = 1;
      *(_WORD *)(a1 + 33) = 0;
      *(_BYTE *)(a1 + 35) = 0;
      *(_BYTE *)(a1 + 30) = 3;
      *(_BYTE *)(a1 + 31) = 3;
      *(_WORD *)(a1 + 36) = 4;
      *(_BYTE *)(a1 + 40) = 1;
      *(_WORD *)(a1 + 41) = 2;
      *(_BYTE *)(a1 + 43) = 0;
      *(_BYTE *)(a1 + 38) = 1;
      *(_BYTE *)(a1 + 39) = 1;
      *(_WORD *)(a1 + 44) = 24;
      *(_BYTE *)(a1 + 48) = Hook150_CodeByte(0x556D5, 15);
      *(_WORD *)(a1 + 49) = 0;
      *(_BYTE *)(a1 + 51) = 10;
      *(_BYTE *)(a1 + 46) = 1;
      *(_BYTE *)(a1 + 47) = 1;
      SetBit_127712(a1 + 23, 7u);
      SetBit_127712(v2 + 23, 0x18u);
      if ( (uint8_t)difficulty_199CB0 <= 3u )
      {
        if ( (uint8_t)difficulty_199CB0 <= 2u )
          goto LABEL_11;
        v4 = 9;
      }
      else
      {
        v4 = 21;
      }
      SetBit_127712(v2 + 23, v4);
LABEL_11:
      a1 = 46 * *(uint8_t *)(v2 + 19);
      *(_BYTE *)(v2 + 92) = 1;
LABEL_5:
      v3 = *(uint8_t *)(v2 + 16);
      *(_BYTE *)(v2 + 93) = 8;
      LOBYTE(v3) = byte_17FE90[v3 + a1];
      *(_WORD *)(v2 + 94) = 500;
      *(_BYTE *)(v2 + 96) = v3;
      return a1;
    case 2:
      v5 = a1;
      MemClear_127776((_BYTE *)a1, 0x63u);
      strcpy((char *)a1, "Intruder");
      *(_BYTE *)(a1 + 17) = 0;
      *(_BYTE *)(a1 + 18) = 0;
      *(_BYTE *)(a1 + 21) = 5;
      *(_BYTE *)(a1 + 16) = 2;
      *(_BYTE *)(a1 + 22) = 6;
      *(_BYTE *)(a1 + 20) = 1;
      *(_BYTE *)(a1 + 19) = 5;
      *(_WORD *)(a1 + 28) = 4;
      *(_BYTE *)(a1 + 32) = 1;
      *(_WORD *)(a1 + 33) = 0;
      *(_BYTE *)(a1 + 35) = 0;
      *(_BYTE *)(a1 + 30) = 4;
      *(_BYTE *)(a1 + 31) = 4;
      *(_WORD *)(a1 + 36) = 4;
      *(_BYTE *)(a1 + 40) = 1;
      *(_WORD *)(a1 + 41) = 2;
      *(_BYTE *)(a1 + 43) = 0;
      *(_BYTE *)(a1 + 38) = 2;
      *(_BYTE *)(a1 + 39) = 2;
      *(_WORD *)(a1 + 44) = 24;
      *(_BYTE *)(a1 + 48) = Hook150_CodeByte(0x55A54, 15);
      *(_WORD *)(a1 + 49) = 0;
      *(_BYTE *)(a1 + 51) = 10;
      *(_BYTE *)(a1 + 46) = 5;
      *(_BYTE *)(a1 + 47) = 5;
      *(_WORD *)(a1 + 52) = 13;
      *(_BYTE *)(a1 + 56) = Hook150_CodeByte(0x55A70, 15);
      *(_WORD *)(a1 + 57) = 0;
      *(_BYTE *)(a1 + 59) = 0;
      *(_BYTE *)(a1 + 54) = 2;
      *(_BYTE *)(a1 + 55) = 2;
      *(_WORD *)(a1 + 60) = 31;
      *(_BYTE *)(a1 + 64) = Hook150_CodeByte(0x55A8C, 15);
      *(_WORD *)(a1 + 65) = 0;
      *(_BYTE *)(a1 + 67) = 0;
      *(_BYTE *)(a1 + 62) = 3;
      *(_BYTE *)(a1 + 63) = 3;
      Hook150_1E495D(a1 + 23, 7u);   /* 1.50 55AA9 */
      SetBit_127712(v5 + 23, 0x18u);
      if ( (uint8_t)difficulty_199CB0 < 2u )
        goto LABEL_21;
      if ( (uint8_t)difficulty_199CB0 <= 2u )
      {
        v6 = 9;
      }
      else if ( (uint8_t)difficulty_199CB0 <= 3u )
      {
        v6 = 21;
      }
      else
      {
        if ( difficulty_199CB0 != 4 )
          goto LABEL_21;
        v6 = 38;
      }
      SetBit_127712(v5 + 23, v6);
LABEL_21:
      a1 = 46 * *(uint8_t *)(v5 + 19);
      *(_BYTE *)(v5 + 92) = 2;
      goto LABEL_22;
    case 3:
      v5 = a1;
      MemClear_127776((_BYTE *)a1, 0x63u);
      strcpy((char *)a1, "Interdictor");
      *(_BYTE *)(a1 + 17) = 0;
      *(_BYTE *)(a1 + 18) = 0;
      *(_BYTE *)(a1 + 21) = 5;
      *(_BYTE *)(a1 + 16) = 3;
      *(_BYTE *)(a1 + 22) = 6;
      *(_BYTE *)(a1 + 20) = 1;
      *(_BYTE *)(a1 + 19) = 5;
      *(_WORD *)(a1 + 28) = 4;
      *(_BYTE *)(a1 + 32) = 1;
      *(_WORD *)(a1 + 33) = 0;
      *(_BYTE *)(a1 + 35) = 0;
      *(_BYTE *)(a1 + 30) = 10;
      *(_BYTE *)(a1 + 31) = 10;
      *(_WORD *)(a1 + 36) = 4;
      *(_BYTE *)(a1 + 40) = 1;
      *(_WORD *)(a1 + 41) = 2;
      *(_BYTE *)(a1 + 43) = 0;
      *(_BYTE *)(a1 + 38) = 4;
      *(_BYTE *)(a1 + 39) = 4;
      *(_WORD *)(a1 + 44) = 24;
      *(_BYTE *)(a1 + 48) = Hook150_CodeByte(0x55E8E, 1);
      *(_WORD *)(a1 + 49) = 0;
      *(_BYTE *)(a1 + 51) = 10;
      *(_BYTE *)(a1 + 46) = 15;
      *(_BYTE *)(a1 + 47) = 15;
      *(_WORD *)(a1 + 52) = 13;
      *(_BYTE *)(a1 + 56) = Hook150_CodeByte(0x55EAA, 15);
      *(_WORD *)(a1 + 57) = 0;
      *(_BYTE *)(a1 + 59) = 0;
      *(_BYTE *)(a1 + 54) = 2;
      *(_BYTE *)(a1 + 55) = 2;
      *(_WORD *)(a1 + 60) = 4;
      *(_BYTE *)(a1 + 64) = 1;
      *(_WORD *)(a1 + 65) = 4;
      *(_BYTE *)(a1 + 67) = 0;
      *(_BYTE *)(a1 + 62) = 10;
      *(_BYTE *)(a1 + 63) = 10;
      *(_WORD *)(a1 + 68) = 11;
      *(_BYTE *)(a1 + 72) = 1;
      *(_WORD *)(a1 + 73) = 0;
      *(_BYTE *)(a1 + 75) = 0;
      *(_BYTE *)(a1 + 70) = 4;
      *(_BYTE *)(a1 + 71) = 4;
      SetBit_127712(a1 + 23, 7u);
      SetBit_127712(v5 + 23, 0x18u);
      SetBit_127712(v5 + 23, 0x21u);
      SetBit_127712(v5 + 23, 0x1Au);
      if ( !difficulty_199CB0 )
        goto LABEL_32;
      if ( (uint8_t)difficulty_199CB0 <= 1u )
      {
        v8 = 9;
      }
      else if ( (uint8_t)difficulty_199CB0 <= 2u )
      {
        v8 = 21;
      }
      else
      {
        if ( (uint8_t)difficulty_199CB0 > 4u )
          goto LABEL_32;
        v8 = 38;
      }
      SetBit_127712(v5 + 23, v8);
LABEL_32:
      a1 = 46 * *(uint8_t *)(v5 + 19);
      *(_BYTE *)(v5 + 92) = 3;
      goto LABEL_22;
    case 4:
      v5 = a1;
      MemClear_127776((_BYTE *)a1, 0x63u);
      strcpy((char *)a1, "Harbinger");
      *(_BYTE *)(a1 + 17) = 0;
      *(_BYTE *)(a1 + 18) = 0;
      *(_BYTE *)(a1 + 21) = 5;
      *(_BYTE *)(a1 + 16) = 4;
      *(_BYTE *)(a1 + 22) = 6;
      *(_BYTE *)(a1 + 20) = 1;
      *(_BYTE *)(a1 + 19) = 5;
      *(_WORD *)(a1 + 28) = 4;
      *(_BYTE *)(a1 + 32) = 1;
      *(_WORD *)(a1 + 33) = 0;
      *(_BYTE *)(a1 + 35) = 0;
      *(_BYTE *)(a1 + 30) = 20;
      *(_BYTE *)(a1 + 31) = 20;
      *(_WORD *)(a1 + 36) = 4;
      *(_BYTE *)(a1 + 40) = 1;
      *(_WORD *)(a1 + 41) = 2;
      *(_BYTE *)(a1 + 43) = 0;
      *(_BYTE *)(a1 + 38) = 5;
      *(_BYTE *)(a1 + 39) = 5;
      *(_WORD *)(a1 + 44) = 24;
      *(_BYTE *)(a1 + 48) = Hook150_CodeByte(0x5634F, 1);
      *(_WORD *)(a1 + 49) = 0;
      *(_BYTE *)(a1 + 51) = 10;
      *(_BYTE *)(a1 + 46) = 30;
      *(_BYTE *)(a1 + 47) = 30;
      *(_WORD *)(a1 + 52) = 13;
      *(_BYTE *)(a1 + 56) = Hook150_CodeByte(0x5636B, 15);
      *(_WORD *)(a1 + 57) = 0;
      *(_BYTE *)(a1 + 59) = 0;
      *(_BYTE *)(a1 + 54) = 3;
      *(_BYTE *)(a1 + 55) = 3;
      *(_WORD *)(a1 + 60) = 4;
      *(_BYTE *)(a1 + 64) = 1;
      *(_WORD *)(a1 + 65) = 4;
      *(_BYTE *)(a1 + 67) = 0;
      *(_BYTE *)(a1 + 62) = 20;
      *(_BYTE *)(a1 + 63) = 20;
      *(_WORD *)(a1 + 68) = 11;
      *(_BYTE *)(a1 + 72) = 1;
      *(_WORD *)(a1 + 73) = 2;
      *(_BYTE *)(a1 + 75) = 0;
      *(_BYTE *)(a1 + 70) = 5;
      *(_BYTE *)(a1 + 71) = 5;
      *(_WORD *)(a1 + 76) = 37;
      *(_BYTE *)(a1 + 80) = Hook150_CodeByte(0x563BF, 15);
      *(_WORD *)(a1 + 81) = 0;
      *(_BYTE *)(a1 + 83) = 0;
      *(_BYTE *)(a1 + 78) = Hook150_CodeByte(0x563CD, 1);
      *(_BYTE *)(a1 + 79) = Hook150_CodeByte(0x563D1, 1);
      *(_WORD *)(a1 + 84) = Hook150_CodeWord(0x563D6, 37);
      *(_BYTE *)(a1 + 88) = Hook150_CodeByte(0x563DB, 15);
      *(_WORD *)(a1 + 89) = 0;
      *(_BYTE *)(a1 + 91) = 0;
      *(_BYTE *)(a1 + 86) = 12;
      *(_BYTE *)(a1 + 87) = 12;
      Hook150_1E4988(a1 + 23, 7u);   /* 1.50 563F8 */
      SetBit_127712(v5 + 23, 0x18u);
      SetBit_127712(v5 + 23, 0x21u);
      SetBit_127712(v5 + 23, 0x1Au);
      if ( difficulty_199CB0 )
      {
        if ( (uint8_t)difficulty_199CB0 <= 1u )
        {
          v9 = 21;
        }
        else
        {
          if ( (uint8_t)difficulty_199CB0 > 4u )
            goto LABEL_41;
          v9 = 38;
        }
      }
      else
      {
        v9 = 9;
      }
      SetBit_127712(v5 + 23, v9);
LABEL_41:
      a1 = 46 * *(uint8_t *)(v5 + 19);
      *(_BYTE *)(v5 + 92) = 4;
LABEL_22:
      v7 = *(uint8_t *)(v5 + 16);
      *(_BYTE *)(v5 + 93) = 8;
      LOBYTE(a1) = byte_17FE90[v7 + a1];
      *(_WORD *)(v5 + 94) = 500;
      *(_BYTE *)(v5 + 96) = a1;
      return a1;
    default:
      return a1;
  }
}
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00055161) --------------------------------------------------------
void CreateAntaranRaider_55161( int a1)
{
  int v2; // eax
  int v3; // esi
  int v4; // ebx
  int v5; // eax
  int16_t v6; // bx
  int v7; // esi
  _BYTE *v8; // eax
  int v9; // ebx
  int v10; // eax
  int v11; // edx
  int v12; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = combatUnits_192864 + 313 * a1;
  strcpy((char *)v2, "Raider");
  *(_BYTE *)(v2 + 32) = 8;
  *(_BYTE *)(v2 + 312) = 8;
  *(_WORD *)(v2 + 30) = g_orion150 ? -257 : -1;   /* 1.50 55192: 0FEFFh */
  *(_BYTE *)(v2 + 38) = 0;
  *(_BYTE *)(v2 + 50) = 5;
  *(_BYTE *)(v2 + 49) = 5;
  *(_BYTE *)(v2 + 37) = 0;
  *(_BYTE *)(v2 + 36) = 0;
  v3 = 0;
  do
  {
    v4 = (int16_t)v3;
    v5 = combatUnits_192864 + 313 * a1;
    *(_BYTE *)((int16_t)v3++ + v5 + 76) = 0;
    *(_BYTE *)(v4 + v5 + 178) = 0;
  }
  while ( (int16_t)v3 < 5 );
  *(_WORD *)(v5 + 82) = 4;
  *(_BYTE *)(v5 + 84) = 2;
  *(_BYTE *)(v5 + 85) = 1;
  *(_WORD *)(v5 + 86) = 0;
  *(_WORD *)(v5 + 88) = -1;
  *(_BYTE *)(v5 + 90) = 1;
  *(_BYTE *)(v5 + 91) = 2;
  *(_BYTE *)(v5 + 92) = 0;
  *(_WORD *)(v5 + 93) = 24;
  *(_BYTE *)(v5 + 95) = 1;
  *(_BYTE *)(v5 + 96) = 15;
  *(_WORD *)(v5 + 97) = 0;
  *(_WORD *)(v5 + 99) = Hook150_CodeWord(0x5520F, -1);
  *(_BYTE *)(v5 + 101) = 1;
  *(_BYTE *)(v5 + 102) = 1;
  v6 = g_orion150 ? 2 : 1;   /* 1.50 5521A: the second slot stays */
  *(_BYTE *)(v5 + 103) = 0;
  do
  {
    v7 = 313 * a1;
    v8 = (_BYTE *)(11 * v6++ + v7 + combatUnits_192864 + 82);
    MemClear_127776(v8, 0xBu);
  }
  while ( v6 < 8 );
  SetBit_127712(v7 + combatUnits_192864 + 76, 7u);
  SetBit_127712(v7 + combatUnits_192864 + 76, 0x18u);
  if ( (uint8_t)difficulty_199CB0 > 2u )
    SetBit_127712(v7 + combatUnits_192864 + 76, 9u);
  v9 = 313 * a1 + combatUnits_192864;
  v10 = 36 * *(uint8_t *)(v9 + 37);
  *(_BYTE *)(v9 + 172) = 3;
  *(_WORD *)(v9 + 173) = -1;
  LOBYTE(v10) = byte_180022[v10];
  *(_BYTE *)(v9 + 51) = 6;
  *(_BYTE *)(v9 + 175) = v10;
  *(_WORD *)(v9 + 170) = (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v9 + 51)) + 100)
                       * word_180026[18 * *(uint8_t *)(v9 + 37)]
                       / 100;
  *(_WORD *)(v9 + 194) = word_180024[18 * *(uint8_t *)(v9 + 37)]
                       * (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v9 + 51)) + 100)
                       / 100;
  v11 = 46 * *(uint8_t *)(v9 + 49);
  v12 = *(uint8_t *)(v9 + 37);
  *(_WORD *)(v9 + 192) = 0;
  LOBYTE(v12) = byte_17FE90[v11 + v12];
  *(_WORD *)(v9 + 196) = 0;
  *(_BYTE *)(v9 + 58) = v12;
  *(_BYTE *)(v9 + 75) = 0;
  CalcDesignCombatStats_36470(v9);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x55B0C je epilog funkce */
}
// 17F642: using guessed type int16_t word_17F642;
// 180024: using guessed type int16_t word_180024[];
// 180026: using guessed type int16_t word_180026[];
// 192864: using guessed type int combatUnits_192864;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (0005542C) --------------------------------------------------------
void CreateAntaranMarauder_5542C( int a1)
{
  int v2; // eax
  int v3; // esi
  int v4; // ebx
  int v5; // eax
  int16_t v6; // si
  int v7; // ebx
  _BYTE *v8; // eax
  int v9; // eax
  unsigned int v10; // edx
  int v11; // ebx
  int v12; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = combatUnits_192864 + 313 * a1;
  strcpy((char *)v2, "Marauder");
  *(_BYTE *)(v2 + 32) = 8;
  *(_BYTE *)(v2 + 312) = 8;
  *(_WORD *)(v2 + 30) = g_orion150 ? -257 : -1;   /* 1.50 5545C: 0FEFFh */
  *(_BYTE *)(v2 + 38) = 0;
  *(_BYTE *)(v2 + 50) = 5;
  *(_BYTE *)(v2 + 49) = 5;
  *(_BYTE *)(v2 + 37) = 1;
  *(_BYTE *)(v2 + 36) = 0;
  v3 = 0;
  do
  {
    v4 = (int16_t)v3;
    v5 = combatUnits_192864 + 313 * a1;
    *(_BYTE *)((int16_t)v3++ + v5 + 76) = 0;
    *(_BYTE *)(v4 + v5 + 178) = 0;
  }
  while ( (int16_t)v3 < 5 );
  *(_WORD *)(v5 + 82) = 4;
  *(_BYTE *)(v5 + 84) = 3;
  *(_BYTE *)(v5 + 85) = 1;
  *(_WORD *)(v5 + 86) = 0;
  *(_WORD *)(v5 + 88) = -1;
  *(_BYTE *)(v5 + 90) = 1;
  *(_BYTE *)(v5 + 91) = 3;
  *(_BYTE *)(v5 + 92) = 0;
  *(_WORD *)(v5 + 93) = 4;
  *(_BYTE *)(v5 + 95) = 1;
  *(_BYTE *)(v5 + 96) = 1;
  *(_WORD *)(v5 + 97) = 2;
  *(_WORD *)(v5 + 99) = -1;
  *(_BYTE *)(v5 + 101) = 1;
  *(_BYTE *)(v5 + 102) = 1;
  *(_BYTE *)(v5 + 103) = 0;
  *(_WORD *)(v5 + 104) = 24;
  *(_BYTE *)(v5 + 106) = 1;
  *(_BYTE *)(v5 + 107) = 15;
  *(_WORD *)(v5 + 108) = 0;
  *(_WORD *)(v5 + 110) = 10;
  *(_BYTE *)(v5 + 112) = 1;
  *(_BYTE *)(v5 + 113) = 1;
  v6 = 3;
  *(_BYTE *)(v5 + 114) = 0;
  do
  {
    v7 = 313 * a1;
    v8 = (_BYTE *)(combatUnits_192864 + v7 + 82 + 11 * v6++);
    MemClear_127776(v8, 0xBu);
  }
  while ( v6 < 8 );
  SetBit_127712(v7 + combatUnits_192864 + 76, 7u);
  SetBit_127712(v7 + combatUnits_192864 + 76, 0x18u);
  if ( (uint8_t)difficulty_199CB0 <= 3u )
  {
    if ( (uint8_t)difficulty_199CB0 <= 2u )
    {
LABEL_10:
      v11 = combatUnits_192864 + 313 * a1;
      v12 = 36 * *(uint8_t *)(v11 + 37);
      *(_BYTE *)(v11 + 172) = 3;
      *(_WORD *)(v11 + 173) = -1;
      LOBYTE(v12) = byte_180022[v12];
      *(_BYTE *)(v11 + 51) = 6;
      *(_BYTE *)(v11 + 175) = v12;
      *(_WORD *)(v11 + 170) = (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v11 + 51)) + 100)
                            * word_180026[18 * *(uint8_t *)(v11 + 37)]
                            / 100;
      *(_WORD *)(v11 + 194) = word_180024[18 * *(uint8_t *)(v11 + 37)]
                            * (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v11 + 51)) + 100)
                            / 100;
      *(_WORD *)(v11 + 192) = 0;
      *(_WORD *)(v11 + 196) = 1;
      /* wave 184: jmp 55351 - shared tail */
      *(_BYTE *)(v11 + 58) = ((char *)byte_17FE90)[46 * *(uint8_t *)(v11 + 49) + *(uint8_t *)(v11 + 37)];
      *(_BYTE *)(v11 + 75) = 0;
      CalcDesignCombatStats_36470(v11);
      return;
    }
    v9 = v7 + combatUnits_192864;
    v10 = 9;
  }
  else
  {
    v9 = v7 + combatUnits_192864;
    v10 = 21;
  }
  SetBit_127712(v9 + 76, v10);
  goto LABEL_10;
}
// 17F642: using guessed type int16_t word_17F642;
// 180024: using guessed type int16_t word_180024[];
// 180026: using guessed type int16_t word_180026[];
// 192864: using guessed type int combatUnits_192864;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00055738) --------------------------------------------------------
void CreateAntaranIntruder_55738( int a1)
{
  int v2; // eax
  int v3; // esi
  int v4; // ebx
  int v5; // eax
  int16_t v6; // si
  int v7; // ebx
  _BYTE *v8; // eax
  int v9; // eax
  unsigned int v10; // edx
  int v11; // ebx
  int v12; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = combatUnits_192864 + 313 * a1;
  strcpy((char *)v2, "Intruder");
  *(_BYTE *)(v2 + 32) = 8;
  *(_BYTE *)(v2 + 312) = 8;
  *(_WORD *)(v2 + 30) = g_orion150 ? -257 : -1;   /* 1.50 55768: 0FEFFh */
  *(_BYTE *)(v2 + 38) = 0;
  *(_BYTE *)(v2 + 50) = 5;
  *(_BYTE *)(v2 + 49) = 5;
  *(_BYTE *)(v2 + 37) = 2;
  *(_BYTE *)(v2 + 36) = 0;
  v3 = 0;
  do
  {
    v4 = (int16_t)v3;
    v5 = combatUnits_192864 + 313 * a1;
    *(_BYTE *)((int16_t)v3++ + v5 + 76) = 0;
    *(_BYTE *)(v4 + v5 + 178) = 0;
  }
  while ( (int16_t)v3 < 5 );
  *(_WORD *)(v5 + 82) = 4;
  *(_BYTE *)(v5 + 84) = 4;
  *(_BYTE *)(v5 + 85) = 1;
  *(_WORD *)(v5 + 86) = 0;
  *(_WORD *)(v5 + 88) = -1;
  *(_BYTE *)(v5 + 90) = 1;
  *(_BYTE *)(v5 + 91) = 4;
  *(_BYTE *)(v5 + 92) = 0;
  *(_WORD *)(v5 + 93) = 4;
  *(_BYTE *)(v5 + 95) = 2;
  *(_BYTE *)(v5 + 96) = 1;
  *(_WORD *)(v5 + 97) = 2;
  *(_WORD *)(v5 + 99) = -1;
  *(_BYTE *)(v5 + 101) = 1;
  *(_BYTE *)(v5 + 102) = 2;
  *(_BYTE *)(v5 + 103) = 0;
  *(_WORD *)(v5 + 104) = 24;
  *(_BYTE *)(v5 + 106) = 5;
  *(_BYTE *)(v5 + 107) = 15;
  *(_WORD *)(v5 + 108) = 0;
  *(_WORD *)(v5 + 110) = 10;
  *(_BYTE *)(v5 + 112) = 1;
  *(_BYTE *)(v5 + 113) = 5;
  *(_BYTE *)(v5 + 114) = 0;
  *(_WORD *)(v5 + 115) = 13;
  *(_BYTE *)(v5 + 117) = 2;
  *(_BYTE *)(v5 + 118) = 15;
  *(_WORD *)(v5 + 119) = 0;
  *(_WORD *)(v5 + 121) = -1;
  *(_BYTE *)(v5 + 123) = 1;
  *(_BYTE *)(v5 + 124) = 2;
  *(_BYTE *)(v5 + 125) = 0;
  *(_WORD *)(v5 + 126) = 31;
  *(_BYTE *)(v5 + 128) = 3;
  *(_BYTE *)(v5 + 129) = 15;
  *(_WORD *)(v5 + 130) = 0;
  *(_WORD *)(v5 + 132) = Hook150_CodeWord(0x55863, -1);
  *(_BYTE *)(v5 + 134) = 1;
  *(_BYTE *)(v5 + 135) = 3;
  v6 = g_orion150 ? 5 : 4;   /* 1.50 55874: the fifth slot stays */
  *(_BYTE *)(v5 + 136) = 0;
  do
  {
    v7 = 313 * a1;
    v8 = (_BYTE *)(combatUnits_192864 + v7 + 82 + 11 * v6++);
    MemClear_127776(v8, 0xBu);
  }
  while ( v6 < 8 );
  Hook150_1E4941(v7 + combatUnits_192864 + 76, 7u);   /* 1.50 0558BB */
  SetBit_127712(v7 + combatUnits_192864 + 76, 0x18u);
  if ( (uint8_t)difficulty_199CB0 >= 2u )
  {
    if ( (uint8_t)difficulty_199CB0 <= 2u )
    {
      v9 = v7 + combatUnits_192864;
      v10 = 9;
    }
    else if ( (uint8_t)difficulty_199CB0 <= 3u )
    {
      v9 = v7 + combatUnits_192864;
      v10 = 21;
    }
    else
    {
      if ( difficulty_199CB0 != 4 )
        goto LABEL_14;
      v9 = v7 + combatUnits_192864;
      v10 = 38;
    }
    SetBit_127712(v9 + 76, v10);
  }
LABEL_14:
  v11 = 313 * a1 + combatUnits_192864;
  v12 = 36 * *(uint8_t *)(v11 + 37);
  *(_BYTE *)(v11 + 172) = 3;
  *(_WORD *)(v11 + 173) = -1;
  LOBYTE(v12) = byte_180022[v12];
  *(_BYTE *)(v11 + 51) = 6;
  *(_BYTE *)(v11 + 175) = v12;
  *(_WORD *)(v11 + 170) = word_180026[18 * *(uint8_t *)(v11 + 37)]
                        * (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v11 + 51)) + 100)
                        / 100;
  *(_WORD *)(v11 + 194) = word_180024[18 * *(uint8_t *)(v11 + 37)]
                        * (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v11 + 51)) + 100)
                        / 100;
  *(_WORD *)(v11 + 192) = 0;
  *(_WORD *)(v11 + 196) = 2;
  /* wave 184: jmp 55351 - shared tail */
  *(_BYTE *)(v11 + 58) = ((char *)byte_17FE90)[46 * *(uint8_t *)(v11 + 49) + *(uint8_t *)(v11 + 37)];
  *(_BYTE *)(v11 + 75) = 0;
  CalcDesignCombatStats_36470(v11);
  return;
}
// 17F642: using guessed type int16_t word_17F642;
// 180024: using guessed type int16_t word_180024[];
// 180026: using guessed type int16_t word_180026[];
// 192864: using guessed type int combatUnits_192864;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00055B12) --------------------------------------------------------
void CreateAntaranInterdictor_55B12( int a1)
{
  int v2; // eax
  int v3; // esi
  int v4; // ebx
  int v5; // eax
  int16_t v6; // si
  int v7; // ebx
  _BYTE *v8; // eax
  int v9; // eax
  unsigned int v10; // edx
  int v11; // ebx
  int v12; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = combatUnits_192864 + 313 * a1;
  strcpy((char *)v2, "Interdictor");
  *(_BYTE *)(v2 + 32) = 8;
  *(_BYTE *)(v2 + 312) = 8;
  *(_WORD *)(v2 + 30) = g_orion150 ? -257 : -1;   /* 1.50 55B42: 0FEFFh */
  *(_BYTE *)(v2 + 38) = 0;
  *(_BYTE *)(v2 + 50) = 5;
  *(_BYTE *)(v2 + 49) = 5;
  *(_BYTE *)(v2 + 37) = 3;
  *(_BYTE *)(v2 + 36) = 0;
  v3 = 0;
  do
  {
    v4 = (int16_t)v3;
    v5 = combatUnits_192864 + 313 * a1;
    *(_BYTE *)((int16_t)v3++ + v5 + 76) = 0;
    *(_BYTE *)(v4 + v5 + 178) = 0;
  }
  while ( (int16_t)v3 < 5 );
  *(_WORD *)(v5 + 82) = 4;
  *(_BYTE *)(v5 + 84) = 6;
  *(_BYTE *)(v5 + 85) = 1;
  *(_WORD *)(v5 + 86) = 0;
  *(_WORD *)(v5 + 88) = -1;
  *(_BYTE *)(v5 + 90) = 1;
  *(_BYTE *)(v5 + 91) = 6;
  *(_BYTE *)(v5 + 92) = 0;
  *(_WORD *)(v5 + 93) = 4;
  *(_BYTE *)(v5 + 95) = 2;
  *(_BYTE *)(v5 + 96) = 1;
  *(_WORD *)(v5 + 97) = 2;
  *(_WORD *)(v5 + 99) = -1;
  *(_BYTE *)(v5 + 101) = 1;
  *(_BYTE *)(v5 + 102) = 2;
  *(_BYTE *)(v5 + 103) = 0;
  *(_WORD *)(v5 + 104) = 24;
  *(_BYTE *)(v5 + 106) = 15;
  *(_BYTE *)(v5 + 107) = 15;
  *(_WORD *)(v5 + 108) = 0;
  *(_WORD *)(v5 + 110) = 10;
  *(_BYTE *)(v5 + 112) = 1;
  *(_BYTE *)(v5 + 113) = 15;
  *(_BYTE *)(v5 + 114) = 0;
  *(_WORD *)(v5 + 115) = 13;
  *(_BYTE *)(v5 + 117) = 2;
  *(_BYTE *)(v5 + 118) = 15;
  *(_WORD *)(v5 + 119) = 0;
  *(_WORD *)(v5 + 121) = -1;
  *(_BYTE *)(v5 + 123) = 1;
  *(_BYTE *)(v5 + 124) = 2;
  *(_BYTE *)(v5 + 125) = 0;
  *(_WORD *)(v5 + 126) = 4;
  *(_BYTE *)(v5 + 128) = 8;
  *(_BYTE *)(v5 + 129) = 1;
  *(_WORD *)(v5 + 130) = 4;
  *(_WORD *)(v5 + 132) = -1;
  *(_BYTE *)(v5 + 134) = 1;
  *(_BYTE *)(v5 + 135) = 8;
  *(_BYTE *)(v5 + 136) = 0;
  *(_WORD *)(v5 + 137) = 11;
  *(_BYTE *)(v5 + 139) = 2;
  *(_BYTE *)(v5 + 140) = 1;
  *(_WORD *)(v5 + 141) = 0;
  *(_WORD *)(v5 + 143) = -1;
  *(_BYTE *)(v5 + 145) = 1;
  *(_BYTE *)(v5 + 146) = 2;
  v6 = 6;
  *(_BYTE *)(v5 + 147) = 0;
  do
  {
    v7 = 313 * a1;
    v8 = (_BYTE *)(combatUnits_192864 + v7 + 82 + 11 * v6++);
    MemClear_127776(v8, 0xBu);
  }
  while ( v6 < 8 );
  SetBit_127712(v7 + combatUnits_192864 + 76, 7u);
  SetBit_127712(v7 + combatUnits_192864 + 76, 0x18u);
  SetBit_127712(v7 + combatUnits_192864 + 76, 0x21u);
  SetBit_127712(v7 + combatUnits_192864 + 76, 0x1Au);
  if ( difficulty_199CB0 )
  {
    if ( (uint8_t)difficulty_199CB0 <= 1u )
    {
      v9 = v7 + combatUnits_192864;
      v10 = 9;
    }
    else if ( (uint8_t)difficulty_199CB0 <= 2u )
    {
      v9 = v7 + combatUnits_192864;
      v10 = 21;
    }
    else
    {
      if ( (uint8_t)difficulty_199CB0 > 4u )
        goto LABEL_14;
      v9 = v7 + combatUnits_192864;
      v10 = 38;
    }
    SetBit_127712(v9 + 76, v10);
  }
LABEL_14:
  v11 = 313 * a1 + combatUnits_192864;
  v12 = 36 * *(uint8_t *)(v11 + 37);
  *(_BYTE *)(v11 + 172) = 3;
  *(_WORD *)(v11 + 173) = -1;
  LOBYTE(v12) = byte_180022[v12];
  *(_BYTE *)(v11 + 51) = 6;
  *(_BYTE *)(v11 + 175) = v12;
  *(_WORD *)(v11 + 170) = word_180026[18 * *(uint8_t *)(v11 + 37)]
                        * (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v11 + 51)) + 100)
                        / 100;
  *(_WORD *)(v11 + 194) = (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v11 + 51)) + 100)
                        * word_180024[18 * *(uint8_t *)(v11 + 37)]
                        / 100;
  *(_WORD *)(v11 + 192) = 0;
  *(_WORD *)(v11 + 196) = 3;
  /* wave 184: jmp 55351 - shared tail */
  *(_BYTE *)(v11 + 58) = ((char *)byte_17FE90)[46 * *(uint8_t *)(v11 + 49) + *(uint8_t *)(v11 + 37)];
  *(_BYTE *)(v11 + 75) = 0;
  CalcDesignCombatStats_36470(v11);
  return;
}
// 17F642: using guessed type int16_t word_17F642;
// 180024: using guessed type int16_t word_180024[];
// 180026: using guessed type int16_t word_180026[];
// 192864: using guessed type int combatUnits_192864;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00055F67) --------------------------------------------------------
void CreateAntaranHarbinger_55F67( int a1)
{
  int v1; // eax
  int v2; // esi
  int v3; // ebx
  int v4; // edx
  int v5; // eax
  int v6; // eax
  unsigned int v7; // edx
  int v8; // ebx
  int v9; // eax
  int v10; // edx
  int v11; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = combatUnits_192864 + 313 * a1;
  strcpy((char *)v1, "Harbinger");
  *(_BYTE *)(v1 + 32) = 8;
  *(_BYTE *)(v1 + 312) = 8;
  *(_WORD *)(v1 + 30) = g_orion150 ? -257 : -1;   /* 1.50 55F9A: 0FEFFh */
  *(_BYTE *)(v1 + 38) = 0;
  *(_BYTE *)(v1 + 50) = 5;
  *(_BYTE *)(v1 + 49) = 5;
  *(_BYTE *)(v1 + 37) = 4;
  *(_BYTE *)(v1 + 36) = 0;
  v2 = 0;
  do
  {
    v3 = 313 * a1;
    v4 = (int16_t)v2;
    v5 = v3 + combatUnits_192864;
    *(_BYTE *)((int16_t)v2++ + v5 + 76) = 0;
    *(_BYTE *)(v4 + v5 + 178) = 0;
  }
  while ( (int16_t)v2 < 5 );
  *(_WORD *)(v5 + 82) = 4;
  *(_BYTE *)(v5 + 84) = 10;
  *(_BYTE *)(v5 + 85) = 1;
  *(_WORD *)(v5 + 86) = 0;
  *(_WORD *)(v5 + 88) = -1;
  *(_BYTE *)(v5 + 90) = 1;
  *(_BYTE *)(v5 + 91) = 10;
  *(_BYTE *)(v5 + 92) = 0;
  *(_WORD *)(v5 + 93) = 4;
  *(_BYTE *)(v5 + 95) = 2;
  *(_BYTE *)(v5 + 96) = 1;
  *(_WORD *)(v5 + 97) = 2;
  *(_WORD *)(v5 + 99) = -1;
  *(_BYTE *)(v5 + 101) = 1;
  *(_BYTE *)(v5 + 102) = 2;
  *(_BYTE *)(v5 + 103) = 0;
  *(_WORD *)(v5 + 104) = 24;
  *(_BYTE *)(v5 + 106) = 20;
  *(_BYTE *)(v5 + 107) = 15;
  *(_WORD *)(v5 + 108) = 0;
  *(_WORD *)(v5 + 110) = 10;
  *(_BYTE *)(v5 + 112) = 1;
  *(_BYTE *)(v5 + 113) = 20;
  *(_BYTE *)(v5 + 114) = 0;
  *(_WORD *)(v5 + 115) = 13;
  *(_BYTE *)(v5 + 117) = 3;
  *(_BYTE *)(v5 + 118) = 15;
  *(_WORD *)(v5 + 119) = 0;
  *(_WORD *)(v5 + 121) = -1;
  *(_BYTE *)(v5 + 123) = 1;
  *(_BYTE *)(v5 + 124) = 3;
  *(_BYTE *)(v5 + 125) = 0;
  *(_WORD *)(v5 + 126) = 4;
  *(_BYTE *)(v5 + 128) = 15;
  *(_BYTE *)(v5 + 129) = 1;
  *(_WORD *)(v5 + 130) = 4;
  *(_WORD *)(v5 + 132) = -1;
  *(_BYTE *)(v5 + 134) = 1;
  *(_BYTE *)(v5 + 135) = 15;
  *(_BYTE *)(v5 + 136) = 0;
  *(_WORD *)(v5 + 137) = 11;
  *(_BYTE *)(v5 + 139) = 2;
  *(_BYTE *)(v5 + 140) = 1;
  *(_WORD *)(v5 + 141) = 2;
  *(_WORD *)(v5 + 143) = -1;
  *(_BYTE *)(v5 + 145) = 1;
  *(_BYTE *)(v5 + 146) = 2;
  *(_BYTE *)(v5 + 147) = 0;
  *(_WORD *)(v5 + 148) = 37;
  *(_BYTE *)(v5 + 150) = 1;
  *(_BYTE *)(v5 + 151) = 15;
  *(_WORD *)(v5 + 152) = 0;
  *(_WORD *)(v5 + 154) = -1;
  *(_BYTE *)(v5 + 156) = 1;
  *(_BYTE *)(v5 + 157) = 1;
  *(_BYTE *)(v5 + 158) = 0;
  *(_WORD *)(v5 + 159) = 31;
  *(_BYTE *)(v5 + 161) = 6;
  *(_BYTE *)(v5 + 162) = 15;
  *(_WORD *)(v5 + 163) = 0;
  *(_WORD *)(v5 + 165) = Hook150_CodeWord(0x5614F, -1);
  *(_BYTE *)(v5 + 167) = 1;
  *(_BYTE *)(v5 + 168) = 6;
  *(_BYTE *)(v5 + 169) = 0;
  if ( g_orion150 )   /* 1.50 56170 */
    Hook150_1E4971(v3);
  else
    MemClear_127776((_BYTE *)(v5 + 159), 0xBu);
  SetBit_127712(v3 + combatUnits_192864 + 76, 7u);
  SetBit_127712(v3 + combatUnits_192864 + 76, 0x18u);
  SetBit_127712(v3 + combatUnits_192864 + 76, 0x21u);
  SetBit_127712(v3 + combatUnits_192864 + 76, 0x1Au);
  if ( difficulty_199CB0 )
  {
    if ( (uint8_t)difficulty_199CB0 <= 1u )
    {
      v6 = v3 + combatUnits_192864;
      v7 = 21;
    }
    else
    {
      if ( (uint8_t)difficulty_199CB0 > 4u )
        goto LABEL_11;
      v6 = v3 + combatUnits_192864;
      v7 = 38;
    }
  }
  else
  {
    v6 = v3 + combatUnits_192864;
    v7 = 9;
  }
  SetBit_127712(v6 + 76, v7);
LABEL_11:
  v8 = 313 * a1 + combatUnits_192864;
  v9 = 36 * *(uint8_t *)(v8 + 37);
  *(_BYTE *)(v8 + 172) = 3;
  *(_WORD *)(v8 + 173) = -1;
  LOBYTE(v9) = byte_180022[v9];
  *(_BYTE *)(v8 + 51) = 6;
  *(_BYTE *)(v8 + 175) = v9;
  *(_WORD *)(v8 + 170) = (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v8 + 51)) + 100)
                       * word_180026[18 * *(uint8_t *)(v8 + 37)]
                       / 100;
  *(_WORD *)(v8 + 194) = (*(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v8 + 51)) + 100)
                       * word_180024[18 * *(uint8_t *)(v8 + 37)]
                       / 100;
  v10 = 46 * *(uint8_t *)(v8 + 49);
  v11 = *(uint8_t *)(v8 + 37);
  *(_WORD *)(v8 + 192) = 0;
  LOBYTE(v11) = byte_17FE90[v10 + v11];
  *(_WORD *)(v8 + 196) = 4;
  *(_BYTE *)(v8 + 58) = v11;
  *(_BYTE *)(v8 + 75) = 0;
  CalcDesignCombatStats_36470(v8);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56A34 je epilog funkce */
}
// 17F642: using guessed type int16_t word_17F642;
// 180024: using guessed type int16_t word_180024[];
// 180026: using guessed type int16_t word_180026[];
// 192864: using guessed type int combatUnits_192864;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00056460) --------------------------------------------------------
char sub_56460( int a1, char *a2)
{
  char result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  Hook150_1E10F7(a1, (int)a2, 5);   /* 1.50 05646B */
  strcpy(a2, (char *)off_1800EE);
  return result;
}
// 1800EE: using guessed type _UNKNOWN *off_1800EE;


//----- (00056484) --------------------------------------------------------
void TranslateShipNames_56484()
{
  int i; // edx

  for ( i = 0; i != 64500; i += 129 )
  {
    if ( *(_BYTE *)(i + ((uint8_t*)ships_197F9C) + 17) )
      strcpy(
        (char *)(i + ((uint8_t*)ships_197F9C)),
        &aCombatShips[96 * *(uint8_t *)(i + ((uint8_t*)ships_197F9C) + 17) + 16 * (uint8_t)language_199CAE]);
  }
}
// 197F9C: using guessed type int ships_197F9C;
// 199CAE: using guessed type char language_199CAE;


//----- (000564CD) --------------------------------------------------------
char CreateColonyShipDesign_564CD( int a1, int a2)
{
  int16_t v4; // ax
  char v5; // dl
  int v6; // edx
  char result; // al

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  Hook150_1E10BF((_BYTE *)a2, 0x63u);   /* 1.50 0564E0 */
  strcpy((char *)a2, &aColonyShip[16 * (uint8_t)language_199CAE]);
  *(_BYTE *)(a2 + 16) = 0;
  *(_BYTE *)(a2 + 17) = 1;
  *(_BYTE *)(a2 + 18) = 0;
  *(_BYTE *)(a2 + 19) = GetBestDrive_56726(a1);
  *(_BYTE *)(a2 + 21) = 0;
  v4 = GetBestArmor_5685F(a1);
  v5 = v4;
  if ( v4 > 1 && !g_orion150 )   /* 1.50 56535: nop */
    v5 = v4 - 1;
  *(_BYTE *)(a2 + 22) = v5;
  Hook150_1E0E59(a2 + 23, 0xBu, a1, 0x23F0ED);   /* 1.50 56541 */
  v6 = 23 * *(uint8_t *)(a2 + 19);
  *(_BYTE *)(a2 + 92) = 45;
  *(_BYTE *)(a2 + 20) = driveSpeedTable_17FE9C[v6];
  *(_WORD *)(a2 + 94) = sub_E0D98(1u, a1);
  result = byte_17FE90[46 * *(uint8_t *)(a2 + 19) + *(uint8_t *)(a2 + 16)];
  *(_BYTE *)(a2 + 96) = result;
  return result;
}
// 17FE9C: using guessed type int16_t driveSpeedTable_17FE9C[];
// 199CAE: using guessed type char language_199CAE;


//----- (00056586) --------------------------------------------------------
void CreateOutpostShipDesign_56586( int a1, int a2)
{
  int16_t v4; // ax
  char v5; // dl
  int v6; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  Hook150_1E10BF((_BYTE *)a2, 0x63u);   /* 1.50 056599 */
  strcpy((char *)a2, &aOutpostShip[16 * (uint8_t)language_199CAE]);
  *(_BYTE *)(a2 + 16) = 0;
  *(_BYTE *)(a2 + 17) = 4;
  *(_BYTE *)(a2 + 18) = 0;
  *(_BYTE *)(a2 + 19) = GetBestDrive_56726(a1);
  *(_BYTE *)(a2 + 21) = 0;
  v4 = GetBestArmor_5685F(a1);
  v5 = v4;
  if ( v4 > 1 && !g_orion150 )   /* 1.50 565EE: nop */
    v5 = v4 - 1;
  *(_BYTE *)(a2 + 22) = v5;
  Hook150_1E0E59(a2 + 23, 0xBu, a1, 0x23F0EE);   /* 1.50 565FA */
  v6 = 23 * *(uint8_t *)(a2 + 19);
  *(_BYTE *)(a2 + 92) = 46;
  *(_BYTE *)(a2 + 20) = driveSpeedTable_17FE9C[v6];
  *(_BYTE *)(a2 + 96) = byte_17FE90[46 * *(uint8_t *)(a2 + 19) + *(uint8_t *)(a2 + 16)];
  *(_WORD *)(a2 + 94) = sub_E0D98(4u, a1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56580 je epilog funkce */
}
// 17FE9C: using guessed type int16_t driveSpeedTable_17FE9C[];
// 199CAE: using guessed type char language_199CAE;


//----- (0005663E) --------------------------------------------------------
int CreateTransportDesign_5663E( int a1, int a2)
{
  int16_t v3; // ax
  char v4; // dl
  int v5; // eax
  int v6; // edx
  int v7; // edx
  int v8; // eax
  int v9; // eax
  int result; // eax

  Hook150_1E10BF((_BYTE *)a2, 0x63u);   /* 1.50 05664E */
  strcpy((char *)a2, &aTransport[16 * (uint8_t)language_199CAE]);
  *(_BYTE *)(a2 + 16) = 0;
  *(_BYTE *)(a2 + 17) = 2;
  *(_BYTE *)(a2 + 18) = 0;
  *(_BYTE *)(a2 + 19) = GetBestDrive_56726(a1);
  *(_BYTE *)(a2 + 21) = 0;
  v3 = GetBestArmor_5685F(a1);
  v4 = v3;
  if ( v3 > 1 && !g_orion150 )   /* 1.50 5669D: nop */
    v4 = v3 - 1;
  v5 = 0;
  *(_BYTE *)(a2 + 22) = v4;
  do
  {
    v6 = (int16_t)v5++;
    *(_BYTE *)(v6 + a2 + 23) = 0;
  }
  while ( (int16_t)v5 < 5 );
  v7 = 0;
  do
  {
    v8 = (int16_t)v7;
    *(_WORD *)(a2 + 8 * (int16_t)v7++ + 28) = 0;
    *(_BYTE *)(a2 + 8 * v8 + 30) = 0;
  }
  while ( (int16_t)v7 < 8 );
  if ( g_orion150 && *Hook150_Eseg(0x23F099) == 1 )   /* 1.50 0566CA: sub_1E44F2 */
    SetBit_127712(a2 + 23, 11);
  v9 = 23 * *(uint8_t *)(a2 + 19);
  *(_BYTE *)(a2 + 92) = 47;
  *(_BYTE *)(a2 + 20) = driveSpeedTable_17FE9C[v9];
  *(_BYTE *)(a2 + 96) = byte_17FE90[46 * *(uint8_t *)(a2 + 19) + *(uint8_t *)(a2 + 16)];
  if ( g_orion150 && *Hook150_Eseg(0x23F0EF) == 1 )   /* 1.50 0566F7: sub_1E0E6F */
    Hook150_1E0E8B(a2 + 23, a1);
  result = sub_E0D98(2u, a1);
  *(_WORD *)(a2 + 94) = result;
  return result;
}
// 17FE9C: using guessed type int16_t driveSpeedTable_17FE9C[];
// 199CAE: using guessed type char language_199CAE;


//----- (00056726) --------------------------------------------------------
int GetBestDrive_56726( int a1)
{
  int result; // eax
  int v3; // edx

  result = 0;
  if ( a1 >= 8 )
  {
    switch ( a1 )
    {
      case 8:
      case 12:
      case 13:
        result = 6;
        break;
      case 9:
      case 11:
        result = 4;
        break;
      case 10:
      case 14:
        result = 2;
        break;
      default:
        return result;
    }
  }
  else
  {
    v3 = 1;
    do
    {
      if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + word_17FE76[23 * (int16_t)v3] + 279) == 3 )
        result = v3;
      ++v3;
    }
    while ( (int16_t)v3 < 7 );
  }
  return result;
}
// 17FE76: using guessed type int16_t word_17FE76[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005679E) --------------------------------------------------------
int GetBestShield_5679E( int a1)
{
  int result; // eax
  int v3; // ebx

  result = 0;
  if ( a1 >= 8 )
  {
    if ( (uint16_t)a1 <= 8u )
    {
      return 7;
    }
    else if ( a1 == 9 )
    {
      return 3;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    v3 = 1;
    do
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)((char *)&word_17F6A7 + 59 * (int16_t)v3) + 279) == 3 )
        result = v3;
      ++v3;
    }
    while ( (int16_t)v3 < 6 );
  }
  return result;
}
// 567ED: conditional instruction was optimized away because dx.2>=8
// 17F6A7: using guessed type int16_t word_17F6A7;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005680D) --------------------------------------------------------
int GetBestComputer_5680D( int a1)
{
  int v2; // edx
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  if ( a1 >= 8 )
    return 5;
  v3 = 1;
  do
  {
    if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + word_17FDF2[11 * (int16_t)v3] + 279) == 3 )
      v2 = v3;
    ++v3;
  }
  while ( (int16_t)v3 < 6 );
  return v2;
}
// 17FDF2: using guessed type int16_t word_17FDF2[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005685F) --------------------------------------------------------
/* PORT (vlna 101): IDA to vzdala ("conditional instruction was optimized away")
   a nechala tu prazdnou smycku ve `void` funkci. Rekonstruovano z asm 0x5685F:

     ebx = 1
     cmp ax, 8 / jge loc_568AF
       edx = 2
     loc_56877:
       ecx = 0EA9h * ax                 ; 3753 * hrac
       esi = dword_18FF98 + ecx
       ecx = 0Fh * dx
       esi = word_17763E[ecx] + esi     ; bajtovy offset, krok 15
       cmp byte [esi+117h], 3 / jnz / mov ebx, edx
       inc edx / cmp dx, 7 / jl loc_56877
     loc_568AF:
       jb konec / cmp ax, 9 / jbe -> ebx = 6
                  cmp ax, 0Eh / jbe -> ebx = 0
     konec: mov eax, ebx

   Vraci tedy index (v EAX). Ze byla `void`, se projevilo az na obrazovce FLEETS:
   volajici `sub_5F2F6` z ni dela delitele a s neinicializovanou lokalkou vyslo 0
   -> deleni nulou v `sub_702EA`. */
int16_t GetBestArmor_5685F(int a1)
{
  int16_t result = 1;
  int16_t i;

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( (int16_t)a1 < 8 )
  {
    for ( i = 2; i < 7; ++i )
    {
      if ( *((uint8_t*)players_197F98 + 3753 * (int16_t)a1
             + *(int16_t *)((char *)word_17F63E + 15 * i) + 279) == 3 )
        result = i;
    }
  }
  else if ( (uint16_t)a1 <= 9 )
    result = 6;
  else if ( (uint16_t)a1 <= 0xE )
    result = 0;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000568EB) --------------------------------------------------------
int16_t GetBestWeapon_568EB(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* 0x56995 mov eax, edx: result register */

  a1 = (int16_t)a1;
  v3 = 3;
  v2 = 0;
  if ( a1 >= 8 )
  {
    /* wave 182: monster players 8..14 get a fixed weapon */
    switch ( a1 )
    {
    case 8:
      return 11;
    case 9:
      return 4;
    case 10:
    case 13:
      return 1;
    case 11:
      return 42;
    case 12:
      return 9;
    case 14:
      return 43;
    default:
      return 3;
    }
  }
  for ( i = 0; i < 40; ++i )
  {
    int16_t d = g_orion150 && byte_199CB4 == 1 ? (uint8_t)byte_17F80F[28 * i + 13] : word_17F819[14 * i];   /* 1.50 056945: sub_1E3ACE */

    if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + word_17F80D[14 * i] + 279) == 3
      && !(g_orion150 && *Hook150_Ecode(0x1E3D7F) && !(word_17F81D[14 * i] & 2))   /* 1.50 05692C: sub_1E3D94 */
      && (!byte_17F80F[28 * i])
      && d > v2 )
    {
      v3 = i;
      v2 = d;
    }
  }
  return v3;
}
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F819: using guessed type int16_t word_17F819[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005699C) --------------------------------------------------------
int16_t sub_5699C(int a1)
{
  int16_t i;
  int v2;
  int16_t v4;
  int16_t v5;
  int16_t v6;
  int16_t v7;   /* wave 182: esi result, 0x56A32 mov eax, esi */

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = a1;   /* wave 181: v4 saved by the prologue (push eax) */
  v7 = 3;
  v6 = 0;
  if ( v4 >= 8 )
    return 4;
  for ( i = 0; i < 40; ++i )
  {
    v2 = word_17F80D[14 * i];
    if ( *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 3753 * v4 + 279) == 3
      && !(g_orion150 && (byte_17F80F[28 * i + 6] & 1))   /* 1.50 0569DF: sub_1E0932 */
      && (word_17F81D[14 * i] & 4) != 0
      && !byte_17F80F[28 * i] )
    {
      v5 = (uint8_t)byte_17FD32;
      if ( CountKnownTechPrereqs_6D048(v4, v2) >= v5 && word_17F819[14 * i] > v6 )
      {
        v7 = i;
        v6 = word_17F819[14 * i];
      }
    }
  }
  return v7;
}
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F819: using guessed type int16_t word_17F819[];
// 17F81D: using guessed type int16_t word_17F81D[];
// 17FD32: using guessed type char byte_17FD32;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056A3A) --------------------------------------------------------
int sub_56A3A( int a1, int a2)
{
  int v2; // esi
  int v3; // edi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v2 = 14 * a1;
  v3 = 100 * word_17F819[v2];
  return word_17F819[v2] + v3 / CalcWeaponDamage_6EE8E(a2, a1, 1, 1, 1u, 4);
}
// 17F819: using guessed type int16_t word_17F819[];


//----- (00056A78) --------------------------------------------------------
int16_t sub_56A78_131(int a1)
{
  int16_t v1;
  int v2;
  int16_t v3;
  int16_t v5;
  int16_t v6;
  int16_t v7;
  int16_t v8;   /* wave 182: esi result, 0x56A32 mov eax, esi */

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v6 = a1;   /* wave 181: v6 saved by the prologue (push eax) */
  v8 = 3;
  v7 = 0;
  if ( v6 >= 8 )
    return 4;
  for ( v1 = 0; v1 < 40; ++v1 )
  {
    v2 = word_17F80D[14 * v1];
    if ( *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 3753 * v6 + 279) == 3
      && (word_17F81D[14 * v1] & 4) != 0
      && !byte_17F80F[28 * v1] )
    {
      v3 = (uint8_t)byte_17FD32;
      if ( CountKnownTechPrereqs_6D048(v6, v2) >= v3 )
      {
        v5 = sub_56A3A(v1, v6);
        if ( v5 >= v7 )   /* 0x56AF2 jl - ties take the later entry */
        {
          v8 = v1;
          v7 = v5;
        }
      }
    }
  }
  return v8;
}
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F81D: using guessed type int16_t word_17F81D[];
// 17FD32: using guessed type char byte_17FD32;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056B26) --------------------------------------------------------
int16_t sub_56B26(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* 0x56B26 eax: result register */

  a1 = (int16_t)a1;
  v3 = 14;
  v2 = 0;
  if ( a1 >= 8 )
  {
    /* wave 182: monster players 8..14 get a fixed weapon */
    switch ( a1 )
    {
    case 8:
    case 10:
    case 11:
    case 13:
    case 14:
      return 17;
    case 9:
      return 20;
    case 12:
      return 40;
    default:
      return 14;
    }
  }
  for ( i = 0; i < 40; ++i )
  {
    if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + word_17F80D[14 * i] + 279) == 3
      && (byte_17F80F[28 * i] == 1 || byte_17F80F[28 * i] == 2)
      && (g_orion150 && byte_199CB4 == 1 ? (uint8_t)byte_17F80F[28 * i + 13] : word_17F819[14 * i]) > v2 )   /* 1.50 056B90: sub_1E3AEF */
    {
      v3 = i;
      v2 = g_orion150 && byte_199CB4 == 1 ? (uint8_t)byte_17F80F[28 * i + 13] : word_17F819[14 * i];
    }
  }
  return v3;
}
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F819: using guessed type int16_t word_17F819[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056BFA) --------------------------------------------------------
int16_t sub_56BFA_131(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* 0x56995 mov eax, edx: result register */

  a1 = (int16_t)a1;
  v3 = 14;
  v2 = 0;
  if ( a1 >= 8 )
  {
    /* wave 182: monster players 8..14 get a fixed weapon */
    switch ( a1 )
    {
    case 8:
    case 10:
    case 11:
    case 13:
    case 14:
      return 17;
    case 9:
      return 20;
    case 12:
      return 40;
    default:
      return 14;
    }
  }
  for ( i = 0; i < 40; ++i )
  {
    if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + word_17F80D[14 * i] + 279) == 3
      && (byte_17F80F[28 * i] == 1)
      && word_17F819[14 * i] > v2 )
    {
      v3 = i;
      v2 = word_17F819[14 * i];
    }
  }
  return v3;
}
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F819: using guessed type int16_t word_17F819[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056CA2) --------------------------------------------------------
int GetBestKnownWeapon_56CA2( int a1)
{
  int v1; // ebx
  int v2; // edx
  int16_t v4; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = 21;
  v4 = 0;
  if ( a1 >= 8 )
    return 24;
  v2 = 0;
  do
  {
    if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + word_17F80D[14 * (int16_t)v2] + 279) == 3
      && byte_17F80F[28 * (int16_t)v2] == 3
      && (g_orion150 && byte_199CB4 == 1 ? (uint8_t)byte_17F80F[28 * (int16_t)v2 + 13] : word_17F819[14 * (int16_t)v2]) > v4 )   /* 1.50 056CFD: sub_1E3AAD */
    {
      v1 = v2;
      v4 = g_orion150 && byte_199CB4 == 1 ? (uint8_t)byte_17F80F[28 * (int16_t)v2 + 13] : word_17F819[14 * (int16_t)v2];
    }
    ++v2;
  }
  while ( (int16_t)v2 < 40 );
  return v1;
}
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F819: using guessed type int16_t word_17F819[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056D3A) --------------------------------------------------------
int sub_56D3A( int a1, int a2)
{
  int v2; // ebx
  int v3; // edx
  int16_t v5; // [esp+4h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  v5 = 0;
  if ( a1 >= 8 )
  {
    switch ( a1 )
    {
      case 8:
        v2 = 37;
        break;
      case 9:
      case 11:
      case 12:
      case 14:
        v2 = 0;
        break;
      case 10:
        v2 = 45;
        break;
      case 13:
        v2 = 44;
        break;
      default:
        return v2;
    }
  }
  else
  {
    v3 = 0;
    do
    {
      if ( ((_WORD)v3 != 37 || a2 >= 4)
        && ((_WORD)v3 != 38 || a2 >= 5)
        && *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + word_17F80D[14 * (int16_t)v3] + 279) == 3
        && (byte_17F80F[28 * (int16_t)v3] == 5 || byte_17F80F[28 * (int16_t)v3] == 4)
        && (uint8_t)byte_17F81C[28 * (int16_t)v3] > v5 )
      {
        v2 = v3;
        v5 = (uint8_t)byte_17F81C[28 * (int16_t)v3];
      }
      ++v3;
    }
    while ( (int16_t)v3 < 40 );
  }
  return v2;
}
// 17F80D: using guessed type int16_t word_17F80D[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056E04) --------------------------------------------------------
int16_t sub_56E04(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* wave 182: ebx/edx result, returned via 0x56D16 / 0x56995 */

  a1 = (int16_t)a1;
  v3 = 0;
  v2 = 0;
  if ( a1 < 8 )
  {
    for ( i = 0; i < 39; ++i )
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)((char *)&word_17EEE6 + 47 * i) + 279) == 3
        && (byte_17EF0C[47 * i] == 1)
        && *(int16_t *)((char *)&word_17EF0D + 47 * i) > v2 )
      {
        v3 = i;
        v2 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
      }
    }
  }
  return v3;
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17EF0D: using guessed type int16_t word_17EF0D;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056E72) --------------------------------------------------------
int16_t sub_56E72(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* wave 182: ebx/edx result, returned via 0x56D16 / 0x56995 */

  a1 = (int16_t)a1;
  v3 = 0;
  v2 = 0;
  if ( a1 < 8 )
  {
    for ( i = 0; i < 39; ++i )
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)((char *)&word_17EEE6 + 47 * i) + 279) == 3
        && (byte_17EF0C[47 * i] == 2 || byte_17EF0C[47 * i] == 7)
        && *(int16_t *)((char *)&word_17EF0D + 47 * i) > v2 )
      {
        v3 = i;
        v2 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
      }
    }
  }
  return v3;
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17EF0D: using guessed type int16_t word_17EF0D;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056EF0) --------------------------------------------------------
int16_t sub_56EF0(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* wave 182: ebx/edx result, returned via 0x56D16 / 0x56995 */

  a1 = (int16_t)a1;
  v3 = 0;
  v2 = 0;
  if ( a1 < 8 )
  {
    for ( i = 0; i < 39; ++i )
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)((char *)&word_17EEE6 + 47 * i) + 279) == 3
        && (byte_17EF0C[47 * i] == 3 || byte_17EF0C[47 * i] == 6)
        && *(int16_t *)((char *)&word_17EF0D + 47 * i) > v2 )
      {
        v3 = i;
        v2 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
      }
    }
  }
  return v3;
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17EF0D: using guessed type int16_t word_17EF0D;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056F6E) --------------------------------------------------------
int16_t sub_56F6E(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* wave 182: ebx/edx result, returned via 0x56D16 / 0x56995 */

  a1 = (int16_t)a1;
  v3 = 0;
  v2 = 0;
  if ( a1 < 8 )
  {
    for ( i = 0; i < 39; ++i )
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)((char *)&word_17EEE6 + 47 * i) + 279) == 3
        && (byte_17EF0C[47 * i] == 4 || byte_17EF0C[47 * i] == 6)
        && *(int16_t *)((char *)&word_17EF0D + 47 * i) > v2 )
      {
        v3 = i;
        v2 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
      }
    }
  }
  return v3;
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17EF0D: using guessed type int16_t word_17EF0D;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00056FEC) --------------------------------------------------------
int16_t sub_56FEC(int a1)
{
  int16_t i;
  int16_t v2;
  int16_t v3;   /* wave 182: ebx/edx result, returned via 0x56D16 / 0x56995 */

  a1 = (int16_t)a1;
  v3 = 0;
  v2 = 0;
  if ( a1 < 8 )
  {
    for ( i = 0; i < 39; ++i )
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + *(int16_t *)((char *)&word_17EEE6 + 47 * i) + 279) == 3
        && (byte_17EF0C[47 * i] == 5 || byte_17EF0C[47 * i] == 7)
        && *(int16_t *)((char *)&word_17EF0D + 47 * i) > v2 )
      {
        v3 = i;
        v2 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
      }
    }
  }
  if ( v3 == 34 )   /* 0x57061 cmp dx, 22h */
    v3 = 0;
  return v3;
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17EF0D: using guessed type int16_t word_17EF0D;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00057072) --------------------------------------------------------
int sub_57072( int a1)
{
  int result; // eax

  result = 0;
  if ( a1 < 8 && players_197F98[a1].techs[81] == 3 )
    return 13;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005709F) --------------------------------------------------------
/* vlna 150: PRAZDNY THUNK. asm (cseg01:0005709F) drzi vysledek v `ebx`
   (`xor ebx, ebx`, pri lepsim nalezu `mov ebx, edx`) a vraci ho sdilenym
   epilogem `loc_56D16: mov eax, ebx / leave / retn`. IDA z toho skoku
   udelala JUMPOUT, takze funkce v portu NEVRACELA NIC a vsech pet
   volajicich cetlo neinicializovanou promennou.
   POZOR: vraci se INDEX polozky (0..5), ne nalezeny dosah `v2` - ten je
   v asm jen `var_4` a slouzi k porovnavani. Volajici si dosah dohleda sam
   jako word_17FFEA[5 * index]. */
int16_t sub_5709F( int a1)
{
  int16_t i; // dx
  int16_t v3; // ebx - vlna 150: index nejlepsi polozky
  int16_t v2; // [esp+4h] [ebp-4h]

  v3 = 0;
  v2 = word_17FFEA[0];
  if ( a1 < 8 )
  {
    for ( i = 0; i < 6; ++i )
    {
      if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + word_17FFE8[5 * i] + 279) == 3 && word_17FFEA[5 * i] > v2 )
      {
        v3 = i;   /* vlna 150: asm `mov ebx, edx` */
        v2 = word_17FFEA[5 * i];
      }
    }
  }
  return v3;   /* vlna 150: asm `loc_56D16: mov eax, ebx` */
}
// 17FFE8: using guessed type int16_t word_17FFE8[];
// 17FFEA: using guessed type int16_t word_17FFEA[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00057112) --------------------------------------------------------
void sub_57112( int a1)
{
  int16_t i; // cx
  int16_t v4; // bx
  int v5; // edi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( byte_199CB4 == 1 )
  {
    sub_574A1(a1);   /* wave 184: 57126 cwde / call sub_574A1 */
  }
  else if ( players_197F98[a1].objective == 100 )
  {
    sub_572AB(a1);
    sub_57197(a1);
  }
  else
  {
    sub_57197(a1);
    for ( i = 0; i <= (g_orion150 ? 5 : 4); ++i )   /* 1.50 5718F: cmp cx, 5 */
    {
      v4 = i;
      v5 = 99 * i;
      sub_616A5(a1, v5 + 3753 * a1 + (uint8_t*)players_197F98 + 806, v4);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56A34 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB4: using guessed type char byte_199CB4;


//----- (00057197) --------------------------------------------------------
void sub_57197( int a1)
{
  char v3; // al
  int16_t v4; // bx
  int v5; // eax
  int v6; // esi
  uint8_t *v7; // eax
  char v8; // di
  uint8_t *v9; // eax
  char v10; // [esp+8h] [ebp-Ch]
  int16_t v11; // [esp+Ch] [ebp-8h]
  uint8_t v12; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( !players_197F98[a1].eliminated )
  {
    v3 = GetBestArmor_5685F(a1);
    v10 = v3;
    v4 = 0;
    v11 = GetBestDrive_56726(a1);
    while ( v4 < numShips_199994 )
    {
      v5 = ((uint8_t*)ships_197F9C) + 129 * v4;
      if ( *(char *)(v5 + 99) == a1 && (*(_BYTE *)(v5 + 100) == 4 || *(_BYTE *)(v5 + 100) == 6) )
      {
        v6 = 129 * v4;
        v7 = (uint8_t *)(v6 + ((uint8_t*)ships_197F9C));
        if ( *(uint8_t *)(v6 + ((uint8_t*)ships_197F9C) + 19) != v11 )
        {
          v8 = v7[96] - byte_17FE90[46 * v7[19] + v7[16]];
          v7[19] = v11;
          v12 = GetDriveSpeed_575D6(a1, v11);
          v9 = (uint8_t *)(v6 + ((uint8_t*)ships_197F9C));
          v9[20] = v12;
          v9[96] = byte_17FE90[46 * v9[19] + v9[16]] + v8;
        }
        ships_197F9C[v4].design.armor = v10;
      }
      ++v4;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56A34 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000572AB) --------------------------------------------------------
void sub_572AB( int a1)
{
  uint8_t v3; // al
  int16_t v4; // bx
  uint8_t *v5; // eax
  char v6; // di
  uint8_t *v7; // eax
  int v8; // esi
  int v9; // esi
  int v10; // [esp+4h] [ebp-18h]
  uint8_t v11; // [esp+10h] [ebp-Ch]
  uint8_t v12; // [esp+14h] [ebp-8h]
  int16_t v13; // [esp+18h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = GetBestArmor_5685F(a1);
  v12 = v3;
  v4 = 0;
  v13 = GetBestDrive_56726(a1);
  while ( 1 )
  {
    v10 = 3753 * a1;
    v5 = (uint8_t *)(99 * v4 + v10 + (uint8_t*)players_197F98);
    v5[828] = v12;
    if ( v5[825] != v13 )
    {
      v6 = v5[902] - byte_17FE90[46 * v5[825] + v5[822]];
      v5[825] = v13;
      v11 = GetDriveSpeed_575D6(a1, v13);
      v7 = (uint8_t *)(99 * v4 + v10 + (uint8_t*)players_197F98);
      v8 = 46 * v7[825];
      v7[826] = v11;
      v7[902] = byte_17FE90[v7[822] + v8] + v6;
    }
    v9 = 99 * v4++;
    *(_WORD *)((uint8_t*)players_197F98 + 3753 * a1 + v9 + 900) = Hook150_1E01B0(a1, v9 + 3753 * a1 + (uint8_t*)players_197F98 + 806);   /* 1.50 0573A1 */
    if ( v4 >= 6 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56A34 je epilog funkce */
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000573C7) --------------------------------------------------------
void sub_573C7()
{
  int16_t i; // si
  int16_t j; // cx
  int v2; // ebx
  int v3; // eax
  int16_t v4; // [esp+Ch] [ebp-4h]
  int16_t v5; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < 6; ++j )
    {
      v2 = 99 * j;
      v4 = *(char *)(v2 + (uint8_t*)players_197F98 + 3753 * i + 898);
      MemClear_127776((_BYTE *)(v2 + (uint8_t*)players_197F98 + 3753 * i + 806), 0x63u);
      InitShipDesign_57871(i, j, 3753 * i + (uint8_t*)players_197F98 + 806 + v2);
      if ( j == 5 )
      {
        LOBYTE(v5) = 43;
      }
      else
      {
        v5 = v4 + 1;
        if ( v5 == 8 * j + 8 )
          LOBYTE(v5) = 8 * j;
      }
      v3 = 3753 * i + (uint8_t*)players_197F98 + 99 * j;
      *(_BYTE *)(v3 + 898) = v5;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56A34 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000574A1) --------------------------------------------------------
void sub_574A1(int a1)   /* wave 184: 574AA push eax / movsx edi, [ebp+var_10] - the player was lost */
{
  int16_t v0; // cx
  int v1; // ebx
  int v2; // eax
  int16_t v3; // [esp+0h] [ebp-10h]
  int16_t v4; // [esp+Ch] [ebp-4h]
  int16_t v5; // [esp+Ch] [ebp-4h]

  v3 = (int16_t)a1;
  v0 = 0;
  while ( 1 )
  {
    v1 = 99 * v0;
    v4 = *(char *)(v1 + (uint8_t*)players_197F98 + 3753 * v3 + 898);
    MemClear_127776((_BYTE *)(v1 + (uint8_t*)players_197F98 + 3753 * v3 + 806), 0x63u);
    InitShipDesign_57871(v3, v0, 3753 * v3 + (uint8_t*)players_197F98 + 806 + v1);
    if ( v0 == 5 )
    {
      LOBYTE(v5) = 43;
    }
    else
    {
      v5 = v4 + 1;
      if ( v5 == 8 * v0 + 8 )
        LOBYTE(v5) = 8 * v0;
    }
    v2 = (uint8_t*)players_197F98 + 3753 * v3 + 99 * v0++;
    *(_BYTE *)(v2 + 898) = v5;
    if ( v0 >= 6 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56A34 je epilog funkce */
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00057566) --------------------------------------------------------
int sub_57566( int a1, int a2)
{
  int v3; // [esp+0h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 3 * word_18001E[18 * *(uint8_t *)(a2 + 16)] / 2;
  sub_6E1A0(a1, &v3);
  return v3;
}
// 18001E: using guessed type int16_t word_18001E[];


//----- (00057597) --------------------------------------------------------
int16_t GetPlayerDriveSpeed_57597( int a1)
{
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  result = 1;
  if ( a1 < 8 )
  {
    result = driveSpeedTable_17FE9C[23 * (int16_t)GetBestDrive_56726(a1)];
    if ( (uint8_t)players_197F98[a1].traits[29] )
      result += g_orion150 ? *Hook150_Eseg(0x23DD63) : 2;   /* 1.50 0575C7: sub_1E043F */
  }
  return result;
}
// 17FE9C: using guessed type int16_t driveSpeedTable_17FE9C[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000575D6) --------------------------------------------------------
int16_t GetDriveSpeed_575D6( int a1, int a2)
{
  int16_t result; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a1 >= 8 )
    return a2 > 0;
  result = driveSpeedTable_17FE9C[23 * a2];
  if ( (uint8_t)players_197F98[a1].traits[29] )
    result += g_orion150 ? *Hook150_Eseg(0x23DD63) : 2;   /* 1.50 0575FD: sub_1E043F */
  return result;
}
// 17FE9C: using guessed type int16_t driveSpeedTable_17FE9C[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00057617) --------------------------------------------------------
int16_t sub_57617( int a1, int a2)
{
  int v3 = 0; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  LOWORD(v3) = word_18002E[18 * a2];
  if ( a1 < 8 && players_197F98[a1].techs[89] == 3 )   /* 1.50 057647: sub_1E13F9, word 23D0F8 % more */
    return g_orion150 ? (int16_t)v3 * (*(uint16_t *)Hook150_Eseg(0x23D0F8) + 100) / 100 : 3 * (int16_t)v3 / 2;
  return v3;
}
// 18002E: using guessed type int16_t word_18002E[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00057651) --------------------------------------------------------
int16_t sub_57651( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return word_180030[18 * a1];
}
// 180030: using guessed type int16_t word_180030[];


//----- (0005765D) --------------------------------------------------------
int16_t sub_5765D( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return word_180032[18 * a1];
}
// 180032: using guessed type int16_t word_180032[];


//----- (00057675) --------------------------------------------------------
void AddDefaultWeapons_57675(int a1, int a2, int a3)
{
  int16_t v7; // ax
  int16_t v8; // bx
  int16_t v9; // ax
  int16_t v10; // ax
  int v11; // eax
  int v12; // eax
  int16_t v13; // dx
  int16_t v14; // ax
  int16_t v15; // ax
  int16_t v16; // ax
  int16_t v17; // ax
  int16_t v18; // ax
  int16_t v19; // ax
  int16_t v21; // [esp+4h] [ebp-10h]
  int16_t v22; // [esp+8h] [ebp-Ch]
  int16_t v23; // [esp+8h] [ebp-Ch]
  int16_t v24; // [esp+8h] [ebp-Ch]
  int16_t v25; // [esp+Ch] [ebp-8h]
  int16_t v26; // [esp+10h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v7 = GetBestWeapon_568EB(a2);   /* wave 182: result was dropped */
  v26 = v7;
  v8 = 0;
  v9 = sub_57617(a2, a3);
  if ( v26 > 0 && v9 > 0 )
  {
    *(_BYTE *)(a1 + 32) = 16;
    *(_BYTE *)(a1 + 35) = 5;
    *(_WORD *)(a1 + 33) = 0;
    *(_WORD *)(a1 + 28) = v26;
    *(_BYTE *)(a1 + 30) = v9;
    v8 = 1;
    *(_BYTE *)(a1 + 31) = v9;
  }
  v10 = sub_56B26(a2);   /* wave 182: result was dropped */
  v25 = v10;
  v22 = word_180030[18 * a3];
  if ( v10 > 0 && word_180030[18 * a3] > 0 )
  {
    v11 = v8;
    *(_BYTE *)(a1 + 8 * v8 + 32) = 16;
    *(_WORD *)(a1 + 8 * v8 + 33) = 0;
    *(_BYTE *)(a1 + 8 * v8 + 35) = 5;
    *(_WORD *)(a1 + 8 * v8 + 28) = v25;
    *(_BYTE *)(a1 + 8 * v8++ + 30) = v22;
    *(_BYTE *)(a1 + 8 * v11 + 31) = v22;
  }
  v21 = sub_56D3A(a2, a3);
  v23 = word_180032[18 * a3];
  if ( v21 > 0 && word_180032[18 * a3] > 0 )
  {
    v12 = v8;
    *(_BYTE *)(a1 + 8 * v8 + 32) = 16;
    *(_WORD *)(a1 + 8 * v8 + 33) = 0;
    *(_BYTE *)(a1 + 8 * v8 + 35) = 5;
    *(_WORD *)(a1 + 8 * v8 + 28) = v21;
    *(_BYTE *)(a1 + 8 * v8++ + 30) = v23;
    *(_BYTE *)(a1 + 8 * v12 + 31) = v23;
  }
  v13 = GetBestKnownWeapon_56CA2(a2);
  v24 = word_180034[18 * a3];
  if ( v13 > 0 && word_180034[18 * a3] > 0 )
  {
    *(_BYTE *)(a1 + 8 * v8 + 32) = 16;
    *(_WORD *)(a1 + 8 * v8 + 33) = 0;
    *(_BYTE *)(a1 + 8 * v8 + 35) = 10;
    *(_WORD *)(a1 + 8 * v8 + 28) = v13;
    *(_BYTE *)(a1 + 8 * v8 + 30) = v24;
    *(_BYTE *)(a1 + 8 * v8 + 31) = v24;
  }
  v14 = sub_56E04(a2);   /* wave 182: result was dropped */
  if ( v14 > 0 )
    SetBit_127712(a1 + 23, v14);
  v15 = sub_56E72(a2);   /* wave 182: result was dropped */
  if ( v15 > 0 )
    SetBit_127712(a1 + 23, v15);
  v16 = sub_56FEC(a2);   /* wave 182: result was dropped */
  if ( v16 > 0 )
    SetBit_127712(a1 + 23, v16);
  v17 = 0;
  if ( a2 < 8 && players_197F98[a2].techs[81] == 3 )
    v17 = 13;
  if ( v17 > 0 )
    SetBit_127712(a1 + 23, v17);
  v18 = sub_56EF0(a2);   /* wave 182: result was dropped */
  if ( v18 > 0 )
    SetBit_127712(a1 + 23, v18);
  v19 = sub_56F6E(a2);   /* wave 182: result was dropped */
  if ( v19 > 0 )
    SetBit_127712(a1 + 23, v19);
}
// 180030: using guessed type int16_t word_180030[];
// 180032: using guessed type int16_t word_180032[];
// 180034: using guessed type int16_t word_180034[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00057871) --------------------------------------------------------
int16_t InitShipDesign_57871( int a1, int a2, int a3)
{
  char v3; // al
  int16_t v4; // dx
  int16_t result; // ax
  int v7; // [esp+8h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  strcpy((char *)a3, shipSizeNameA_18003A[a2]);   /* vlna 81 */
  *(_BYTE *)(a3 + 16) = a2;
  *(_BYTE *)(a3 + 19) = GetBestDrive_56726(a1);
  *(_BYTE *)(a3 + 18) = GetBestShield_5679E(a1);
  *(_BYTE *)(a3 + 21) = GetBestComputer_5680D(a1);
  v3 = GetBestArmor_5685F(a1);
  *(_BYTE *)(a3 + 22) = v3;
  v7 = 3 * word_18001E[18 * *(uint8_t *)(99 * a2 + (uint8_t*)players_197F98 + 3753 * a1 + 806 + 16)] / 2;
  sub_6E1A0(a1, &v7);
  *(_WORD *)(a3 + 94) = v7;
  AddDefaultWeapons_57675(a3, a1, a2);
  if ( a2 == 5 )
    *(_BYTE *)(a3 + 92) = 43;
  else
    *(_BYTE *)(a3 + 92) = 8 * a2;
  v4 = *(uint8_t *)(a3 + 19);
  *(_BYTE *)(a3 + 93) = a1;
  *(_BYTE *)(a3 + 20) = GetDriveSpeed_575D6(a1, v4);
  result = stardate_192FD8;
  *(_WORD *)(a3 + 97) = stardate_192FD8;
  return result;
}
// 18001E: using guessed type int16_t word_18001E[];
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005794B) --------------------------------------------------------
void UpgradeShipToBestParts_5794B( int a1)
{
  int v1; // ebx
  int16_t v2; // cx
  uint8_t v3; // al
  char v4; // al
  char v5; // dl
  int v6; // eax
  int16_t v7; // bx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 129 * a1;
  if ( *(char *)(v1 + ((uint8_t*)ships_197F9C) + 99) < 8 )
  {
    if ( byte_199CB4 )
    {
      v2 = *(char *)(v1 + ((uint8_t*)ships_197F9C) + 99);
      v3 = GetBestDrive_56726(v2);
      *(_BYTE *)(v1 + ((uint8_t*)ships_197F9C) + 19) = v3;
      *(_BYTE *)(v1 + ((uint8_t*)ships_197F9C) + 20) = GetDriveSpeed_575D6(v2, v3);
      *(_BYTE *)(v1 + ((uint8_t*)ships_197F9C) + 18) = GetBestShield_5679E(v2);
      *(_BYTE *)(v1 + ((uint8_t*)ships_197F9C) + 21) = GetBestComputer_5680D(v2);
      v4 = GetBestArmor_5685F(v2);
      v5 = v4;
      v6 = v1 + ((uint8_t*)ships_197F9C);
      v7 = *(uint8_t *)(v1 + ((uint8_t*)ships_197F9C) + 16);
      *(_BYTE *)(v6 + 22) = v5;
      AddDefaultWeapons_57675(v6, v2, v7);
    }
  }
}
// 197F9C: using guessed type int ships_197F9C;
// 199CB4: using guessed type char byte_199CB4;


//----- (00057A02) --------------------------------------------------------
int sub_57A02(uint8_t *a1, int a2)
// PORT (vlna 87): a1 je UKAZATEL na 100bajtovou sablonu lodi na ZASOBNIKU
// (asm `mov ebx, eax` a pak zapisy pres nej). Volajici `sub_A16BF` ho
// predaval jako `(int)v10`, coz na x64 orezalo adresu zasobniku - zapisy
// pak trefovaly HERNI ARENU a prepisovaly zaznamy lodi (zmereno: po
// `sub_122CC` mela lod c. 1 vlastnika 0x20). Sablona `v10` navic zustala
// neinicializovana, takze se do pole lodi kopirovalo smeti.
{
  int result; // eax
  char v5; // dl

  MemClear_127776((_BYTE *)a1, 0x63u);
  strcpy((char *)a1, (char *)dword_192674);
  *(_BYTE *)(a1 + 17) = 0;
  *(_BYTE *)(a1 + 18) = 0;
  *(_BYTE *)(a1 + 21) = 5;
  if ( a2 )
  {
    *(_BYTE *)(a1 + 16) = 4;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 20) = 1;
    result = GetBestDrive_56726(12);
    *(_WORD *)(a1 + 28) = 41;
    *(_BYTE *)(a1 + 32) = 15;
    *(_WORD *)(a1 + 33) = 4;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 20;
    *(_BYTE *)(a1 + 31) = 20;
    *(_BYTE *)(a1 + 19) = result;
    *(_WORD *)(a1 + 36) = 40;
    *(_BYTE *)(a1 + 40) = 15;
    *(_WORD *)(a1 + 41) = 0x4000;
    *(_BYTE *)(a1 + 43) = 0;
    *(_BYTE *)(a1 + 38) = 1;
    *(_BYTE *)(a1 + 39) = 1;
    if ( g_orion150 )   /* 1.50 057A8B: sub_1E4A69 - a third weapon from 23E10E */
      Hook150_Slot(a1 + 44, 0x23E10E);
    v5 = byte_17FE90[46 * *(uint8_t *)(a1 + 19) + *(uint8_t *)(a1 + 16)] + 4;
    *(_BYTE *)(a1 + 92) = 10;
  }
  else
  {
    *(_BYTE *)(a1 + 16) = 2;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 20) = 0;
    *(_WORD *)(a1 + 28) = 41;
    *(_BYTE *)(a1 + 32) = 15;
    *(_WORD *)(a1 + 33) = 4;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 8;
    *(_BYTE *)(a1 + 31) = 8;
    *(_WORD *)(a1 + 36) = 40;
    *(_BYTE *)(a1 + 40) = 15;
    *(_BYTE *)(a1 + 43) = 0;
    *(_BYTE *)(a1 + 39) = 1;
    *(_BYTE *)(a1 + 38) = 1;
    *(_WORD *)(a1 + 41) = 0;
    if ( g_orion150 )   /* 1.50 057AE4: sub_1E4A26 - mods word 23E0F6, a third weapon from 23E0FA */
    {
      *(_WORD *)(a1 + 41) = *(_WORD *)Hook150_Eseg(0x23E0F6);
      Hook150_Slot(a1 + 44, 0x23E0FA);
    }
    result = GetBestDrive_56726(12);
    v5 = byte_17FE90[46 * (int16_t)result + *(uint8_t *)(a1 + 16)] + 4;
    *(_BYTE *)(a1 + 92) = 22;
  }
  *(_BYTE *)(a1 + 96) = v5;
  *(_BYTE *)(a1 + 93) = 12;
  *(_WORD *)(a1 + 94) = 0;
  return result;
}
// 192674: using guessed type int dword_192674;


//----- (00057B1C) --------------------------------------------------------
int sub_57B1C(uint8_t *a1, int a2)
// PORT (vlna 87): a1 je UKAZATEL na 100bajtovou sablonu lodi na ZASOBNIKU
// (asm `mov ebx, eax` a pak zapisy pres nej). Volajici `sub_A16BF` ho
// predaval jako `(int)v10`, coz na x64 orezalo adresu zasobniku - zapisy
// pak trefovaly HERNI ARENU a prepisovaly zaznamy lodi (zmereno: po
// `sub_122CC` mela lod c. 1 vlastnika 0x20). Sablona `v10` navic zustala
// neinicializovana, takze se do pole lodi kopirovalo smeti.
{
  int v4; // esi
  int v5; // eax
  char v6; // al
  char v7; // al
  int result; // eax

  MemClear_127776((_BYTE *)a1, 0x63u);
  strcpy((char *)a1, (char *)dword_19267C);
  *(_BYTE *)(a1 + 17) = 0;
  *(_BYTE *)(a1 + 18) = 0;
  *(_BYTE *)(a1 + 21) = 2;
  if ( a2 )
  {
    *(_BYTE *)(a1 + 16) = 4;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 19) = GetBestDrive_56726(14);
    v4 = 46 * *(uint8_t *)(a1 + 19);
    *(_BYTE *)(a1 + 20) = 1;
    *(_WORD *)(a1 + 28) = 43;
    *(_BYTE *)(a1 + 32) = 15;
    *(_WORD *)(a1 + 33) = 2;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 5;
    v5 = *(uint8_t *)(a1 + 16);
    *(_BYTE *)(a1 + 31) = 5;
    v6 = byte_17FE90[v4 + v5];
    *(_BYTE *)(a1 + 92) = 12;
  }
  else
  {
    *(_BYTE *)(a1 + 16) = 2;
    v7 = GetBestArmor_5685F(14);   /* wave 182: result was dropped */
    *(_BYTE *)(a1 + 20) = 0;
    *(_WORD *)(a1 + 28) = 43;
    *(_BYTE *)(a1 + 32) = 15;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 3;
    *(_BYTE *)(a1 + 31) = 3;
    *(_BYTE *)(a1 + 22) = v7;
    *(_WORD *)(a1 + 33) = g_orion150 ? *(_WORD *)Hook150_Eseg(0x23E11C) : 0;   /* 1.50 057BC9: sub_1E4A16 */
    v6 = byte_17FE90[46 * (int16_t)GetBestDrive_56726(14) + *(uint8_t *)(a1 + 16)];
    *(_BYTE *)(a1 + 92) = 24;
  }
  *(_BYTE *)(a1 + 96) = v6;
  result = SetBit_127712(a1 + 23, 0xAu);
  *(_WORD *)(a1 + 94) = 0;
  *(_BYTE *)(a1 + 93) = 14;
  return result;
}
// 19267C: using guessed type int dword_19267C;


//----- (00057C0B) --------------------------------------------------------
int sub_57C0B(uint8_t *a1, int a2)
// PORT (vlna 87): a1 je UKAZATEL na 100bajtovou sablonu lodi na ZASOBNIKU
// (asm `mov ebx, eax` a pak zapisy pres nej). Volajici `sub_A16BF` ho
// predaval jako `(int)v10`, coz na x64 orezalo adresu zasobniku - zapisy
// pak trefovaly HERNI ARENU a prepisovaly zaznamy lodi (zmereno: po
// `sub_122CC` mela lod c. 1 vlastnika 0x20). Sablona `v10` navic zustala
// neinicializovana, takze se do pole lodi kopirovalo smeti.
{
  int v4; // esi
  int v5; // eax
  int result; // eax

  MemClear_127776((_BYTE *)a1, 0x63u);
  strcpy((char *)a1, (char *)dword_19266C);
  if ( a2 )
  {
    *(_BYTE *)(a1 + 16) = 3;
    *(_BYTE *)(a1 + 17) = 0;
    *(_BYTE *)(a1 + 18) = 0;
    *(_BYTE *)(a1 + 19) = GetBestDrive_56726(10);
    v4 = 46 * *(uint8_t *)(a1 + 19);
    *(_BYTE *)(a1 + 21) = 2;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 20) = 1;
    *(_WORD *)(a1 + 28) = 45;
    *(_BYTE *)(a1 + 32) = 15;
    *(_WORD *)(a1 + 33) = 0;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 2;
    *(_BYTE *)(a1 + 31) = 2;
    *(_WORD *)(a1 + 36) = 23;
    *(_BYTE *)(a1 + 40) = 15;
    *(_WORD *)(a1 + 41) = 0;
    *(_BYTE *)(a1 + 43) = 10;
    *(_BYTE *)(a1 + 38) = 5;
    *(_BYTE *)(a1 + 39) = 5;
    v5 = *(uint8_t *)(a1 + 16);
    *(_BYTE *)(a1 + 92) = 8;
  }
  else
  {
    *(_BYTE *)(a1 + 16) = 2;
    *(_BYTE *)(a1 + 17) = 0;
    *(_BYTE *)(a1 + 18) = 0;
    *(_BYTE *)(a1 + 21) = 2;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 19) = 0;
    *(_BYTE *)(a1 + 20) = 0;
    *(_WORD *)(a1 + 28) = 45;
    *(_BYTE *)(a1 + 32) = 15;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 1;
    *(_BYTE *)(a1 + 31) = 1;
    *(_BYTE *)(a1 + 92) = 20;
    *(_WORD *)(a1 + 33) = 0;
    if ( g_orion150 )   /* 1.50 057CD8: sub_1E499C - mods word 23E16E, a second weapon from 23E172 */
    {
      *(_WORD *)(a1 + 33) = *(_WORD *)Hook150_Eseg(0x23E16E);
      Hook150_Slot(a1 + 36, 0x23E172);
    }
    v5 = 46 * (int16_t)GetBestDrive_56726(10);
    v4 = *(uint8_t *)(a1 + 16);
  }
  *(_BYTE *)(a1 + 96) = byte_17FE90[v4 + v5];
  result = SetBit_127712(a1 + 23, 0x27u);
  *(_WORD *)(a1 + 94) = 0;
  *(_BYTE *)(a1 + 93) = 10;
  return result;
}
// 19266C: using guessed type int dword_19266C;


//----- (00057D14) --------------------------------------------------------
void sub_57D14(uint8_t *a1, int a2)
// PORT (vlna 87): a1 je UKAZATEL na 100bajtovou sablonu lodi na ZASOBNIKU
// (asm `mov ebx, eax` a pak zapisy pres nej). Volajici `sub_A16BF` ho
// predaval jako `(int)v10`, coz na x64 orezalo adresu zasobniku - zapisy
// pak trefovaly HERNI ARENU a prepisovaly zaznamy lodi (zmereno: po
// `sub_122CC` mela lod c. 1 vlastnika 0x20). Sablona `v10` navic zustala
// neinicializovana, takze se do pole lodi kopirovalo smeti.
{
  char v3; // al
  int v4; // esi
  int v5; // ecx
  char v6; // cl

  MemClear_127776((_BYTE *)a1, 0x63u);
  strcpy((char *)a1, (char *)dword_192678);
  *(_BYTE *)(a1 + 17) = 0;
  *(_BYTE *)(a1 + 18) = 0;
  *(_BYTE *)(a1 + 21) = 4;
  if ( a2 )
  {
    *(_BYTE *)(a1 + 16) = 3;
    v3 = GetBestDrive_56726(13);
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 19) = v3;
    *(_BYTE *)(a1 + 20) = 1;
    SetBit_127712(a1 + 23, 0x13u);
    v4 = 46 * *(uint8_t *)(a1 + 19);
    *(_WORD *)(a1 + 28) = 44;
    *(_BYTE *)(a1 + 32) = 15;
    *(_WORD *)(a1 + 33) = 0;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 2;
    v5 = *(uint8_t *)(a1 + 16);
    *(_BYTE *)(a1 + 31) = 2;
    v6 = byte_17FE90[v5 + v4] + 8;
    *(_BYTE *)(a1 + 92) = 11;
  }
  else
  {
    *(_BYTE *)(a1 + 16) = 2;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 19) = 0;
    *(_BYTE *)(a1 + 20) = 0;
    SetBit_127712(a1 + 23, 0x13u);
    *(_WORD *)(a1 + 28) = 44;
    *(_BYTE *)(a1 + 32) = 15;
    *(_WORD *)(a1 + 33) = 0;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 1;
    *(_BYTE *)(a1 + 31) = 1;
    v6 = byte_17FE90[46 * (int16_t)GetBestDrive_56726(13) + *(uint8_t *)(a1 + 16)] + 8;
    *(_BYTE *)(a1 + 92) = 23;
  }
  *(_BYTE *)(a1 + 96) = v6;
  *(_WORD *)(a1 + 94) = 0;
  *(_BYTE *)(a1 + 93) = 13;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56580 je epilog funkce */
}
// 192678: using guessed type int dword_192678;


//----- (00057E1B) --------------------------------------------------------
char sub_57E1B(uint8_t *a1, int a2)
// PORT (vlna 87): a1 je UKAZATEL na 100bajtovou sablonu lodi na ZASOBNIKU
// (asm `mov ebx, eax` a pak zapisy pres nej). Volajici `sub_A16BF` ho
// predaval jako `(int)v10`, coz na x64 orezalo adresu zasobniku - zapisy
// pak trefovaly HERNI ARENU a prepisovaly zaznamy lodi (zmereno: po
// `sub_122CC` mela lod c. 1 vlastnika 0x20). Sablona `v10` navic zustala
// neinicializovana, takze se do pole lodi kopirovalo smeti.
{
  int v4; // esi
  int v5; // eax
  char result; // al

  MemClear_127776((_BYTE *)a1, 0x63u);
  strcpy((char *)a1, (char *)dword_192670);
  *(_BYTE *)(a1 + 17) = 0;
  *(_BYTE *)(a1 + 18) = 0;
  *(_BYTE *)(a1 + 21) = 5;
  if ( a2 )
  {
    *(_BYTE *)(a1 + 16) = 4;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 19) = GetBestDrive_56726(11);
    v4 = 46 * *(uint8_t *)(a1 + 19);
    *(_BYTE *)(a1 + 20) = 1;
    *(_WORD *)(a1 + 28) = 42;
    *(_BYTE *)(a1 + 32) = 15;
    *(_WORD *)(a1 + 33) = 2;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 1;
    *(_BYTE *)(a1 + 31) = 1;
    *(_WORD *)(a1 + 36) = 26;
    *(_BYTE *)(a1 + 40) = 15;
    *(_WORD *)(a1 + 41) = 0;
    *(_BYTE *)(a1 + 43) = 10;
    *(_BYTE *)(a1 + 38) = 5;
    v5 = *(uint8_t *)(a1 + 16);
    *(_BYTE *)(a1 + 39) = 5;
    result = byte_17FE90[v4 + v5];
    *(_BYTE *)(a1 + 92) = 9;
  }
  else
  {
    *(_BYTE *)(a1 + 16) = 2;
    *(_BYTE *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 19) = 0;
    *(_BYTE *)(a1 + 20) = 0;
    *(_WORD *)(a1 + 28) = 42;
    *(_BYTE *)(a1 + 32) = 15;
    *(_BYTE *)(a1 + 35) = 0;
    *(_BYTE *)(a1 + 30) = 1;
    *(_BYTE *)(a1 + 31) = 1;
    *(_WORD *)(a1 + 36) = 25;
    *(_BYTE *)(a1 + 40) = 15;
    *(_BYTE *)(a1 + 43) = 10;
    *(_BYTE *)(a1 + 38) = 5;
    *(_BYTE *)(a1 + 39) = 5;
    *(_WORD *)(a1 + 33) = g_orion150 ? *(_WORD *)Hook150_Eseg(0x23E130) : 0;   /* 1.50 057EF5: sub_1E49DD */
    *(_WORD *)(a1 + 41) = g_orion150 ? *(_WORD *)Hook150_Eseg(0x23E136) : 0;
    result = byte_17FE90[46 * (int16_t)GetBestDrive_56726(11) + *(uint8_t *)(a1 + 16)];
    *(_BYTE *)(a1 + 92) = 21;
  }
  *(_BYTE *)(a1 + 96) = result;
  if ( g_orion150 && *Hook150_Eseg(0x23CC4C) )   /* 1.50 057F1D: sub_1E49F7 */
    SetBit_127712(a1 + 23, *Hook150_Eseg(0x23CC4C));
  *(_WORD *)(a1 + 94) = 0;
  *(_BYTE *)(a1 + 93) = 11;
  return result;
}
// 192670: using guessed type int dword_192670;


//----- (00057F2C) --------------------------------------------------------
void sub_57F2C(uint8_t *a1)
// PORT (vlna 87): a1 je UKAZATEL na 100bajtovou sablonu lodi na ZASOBNIKU
// (asm `mov ebx, eax` a pak zapisy pres nej). Volajici `sub_A16BF` ho
// predaval jako `(int)v10`, coz na x64 orezalo adresu zasobniku - zapisy
// pak trefovaly HERNI ARENU a prepisovaly zaznamy lodi (zmereno: po
// `sub_122CC` mela lod c. 1 vlastnika 0x20). Sablona `v10` navic zustala
// neinicializovana, takze se do pole lodi kopirovalo smeti.
{
  int v_lvl;   /* wave 184: AX of GetBestDrive_56726(9) */

  MemClear_127776((_BYTE *)a1, 0x63u);
  strcpy((char *)a1, (char *)dword_192668);
  *(_BYTE *)(a1 + 17) = 0;
  *(_BYTE *)(a1 + 18) = 3;
  *(_BYTE *)(a1 + 21) = 5;
  *(_BYTE *)(a1 + 16) = 4;
  *(_BYTE *)(a1 + 22) = 6;
  *(_BYTE *)(a1 + 19) = 0;
  *(_BYTE *)(a1 + 20) = 0;
  *(_WORD *)(a1 + 28) = 11;
  *(_BYTE *)(a1 + 32) = 15;
  *(_WORD *)(a1 + 33) = 2;
  *(_BYTE *)(a1 + 35) = 0;
  *(_BYTE *)(a1 + 30) = 2;
  *(_BYTE *)(a1 + 31) = 2;
  *(_WORD *)(a1 + 36) = 4;
  *(_BYTE *)(a1 + 40) = 15;
  *(_WORD *)(a1 + 41) = 4;
  *(_BYTE *)(a1 + 43) = 0;
  *(_BYTE *)(a1 + 38) = 10;
  *(_BYTE *)(a1 + 39) = 10;
  *(_WORD *)(a1 + 44) = 20;
  *(_BYTE *)(a1 + 48) = 15;
  *(_WORD *)(a1 + 49) = 17664;
  *(_BYTE *)(a1 + 51) = 0;
  *(_BYTE *)(a1 + 46) = 1;
  *(_BYTE *)(a1 + 47) = 1;
  *(_WORD *)(a1 + 52) = 20;
  *(_BYTE *)(a1 + 56) = 15;
  *(_WORD *)(a1 + 57) = 17664;
  *(_BYTE *)(a1 + 59) = 0;
  *(_BYTE *)(a1 + 54) = 1;
  *(_BYTE *)(a1 + 55) = 1;
  *(_WORD *)(a1 + 60) = 13;
  *(_BYTE *)(a1 + 64) = 15;
  *(_WORD *)(a1 + 65) = 0;
  *(_BYTE *)(a1 + 67) = 0;
  *(_BYTE *)(a1 + 62) = 2;
  *(_BYTE *)(a1 + 63) = 2;
  SetBit_127712(a1 + 23, 3u);
  SetBit_127712(a1 + 23, 0xDu);
  SetBit_127712(a1 + 23, 1u);
  SetBit_127712(a1 + 23, 5u);
  SetBit_127712(a1 + 23, 0x19u);
  SetBit_127712(a1 + 23, 0x13u);
  SetBit_127712(a1 + 23, 0x15u);
  SetBit_127712(a1 + 23, 0x12u);
  /* wave 184: 5805A..58083 + shared tail 55B09 `mov [ebx+60h], al` - the JUMPOUT
     no-op dropped the Guardian's +96 */
  v_lvl = (int16_t)GetBestDrive_56726(9);
  *(_BYTE *)(a1 + 92) = 7;
  *(_WORD *)(a1 + 94) = 0;
  *(_BYTE *)(a1 + 93) = 9;
  *(_BYTE *)(a1 + 96) = byte_17FE90[46 * v_lvl + *(uint8_t *)(a1 + 16)];
}
// 192668: using guessed type int dword_192668;


//----- (00058088) --------------------------------------------------------
void sub_58088( int a1)
{
  int v1; // ecx
  int16_t v2; // di
  int16_t v3; // dx
  int16_t v4; // ax
  int16_t v5; // si

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 129 * a1;
  v2 = *(char *)(v1 + ((uint8_t*)ships_197F9C) + 99);
  v3 = *(uint8_t *)(v1 + ((uint8_t*)ships_197F9C) + 22);
  v4 = GetBestArmor_5685F(v2);   /* wave 182: result was dropped */
  if ( v3 == v4 )
  {
    v5 = *(uint8_t *)(v1 + ((uint8_t*)ships_197F9C) + 21);
    if ( v5 == (uint16_t)GetBestComputer_5680D(v2) )
      GetBestShield_5679E(v2);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x55B0C je epilog funkce */
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000580F5) --------------------------------------------------------
void UpgradeShipDrives_580F5()
{
  int16_t i; // dx
  int v1; // ecx
  int16_t v2; // ax
  int16_t j; // bx
  _BYTE *v4; // eax
  uint8_t v5; // dl
  int16_t v6; // cx
  int16_t v7; // si
  int16_t v8; // si
  int v9; // ecx
  int v10; // edx
  int v11; // eax
  int v12; // edx
  _WORD v13[10]; // [esp+0h] [ebp-14h]

  for ( i = 0; i < 8; ++i )
  {
    v1 = i;
    v2 = GetBestDrive_56726(i);
    v13[v1] = v2;
  }
  for ( j = 0; j < numShips_199994; ++j )
  {
    v4 = (_BYTE *)(129 * j + ((uint8_t*)ships_197F9C));
    if ( (char)v4[99] < 8 && !v4[100] && (uint8_t)v4[19] != v13[(char)v4[99]] )
    {
      v5 = v13[(char)v4[99]];
      v6 = byte_17FE90[46 * (uint8_t)v4[19] + (uint8_t)v4[16]];
      v7 = (uint8_t)v4[96];
      v4[19] = v5;
      v8 = v7 - v6;
      v9 = 46 * v5;
      v10 = (uint8_t)v4[16];
      v13[8] = v8;
      v4[96] = byte_17FE90[v9 + v10] + v8;
    }
    v11 = ((uint8_t*)ships_197F9C) + 129 * j;
    if ( *(char *)(v11 + 99) <= 8 )
    {
      if ( *(int16_t *)(v11 + 101) >= 72 )
        continue;
      if ( *(_BYTE *)(v11 + 100) )
        continue;
      v12 = *(int16_t *)(v11 + 101);
      if ( v12 <= -1
        || *(_BYTE *)(v11 + 17)
        || !(uint16_t)GetBit_1276F0(113 * v12 + ((uint8_t*)stars_19306C) + 56, *(char *)(v11 + 99)) )
      {
        continue;
      }
    }
    sub_581F3(j);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x56807 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000581F3) --------------------------------------------------------
int sub_581F3( int a1)
{
  int v2; // eax
  int v3; // ebx
  int v4; // ebx
  int v5; // eax
  int result; // eax
  int v7; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 129 * a1;
  v3 = ((uint8_t*)ships_197F9C);
  *(_WORD *)(((uint8_t*)ships_197F9C) + v2 + 125) = 0;
  *(_BYTE *)(v3 + v2 + 111) = 0;
  *(_BYTE *)(v3 + v2 + 110) = 0;
  *(_BYTE *)(v3 + v2 + 112) = 0;
  *(_WORD *)(v3 + v2 + 123) = 0;
  v4 = 0;
  do
  {
    v5 = 8 * (int16_t)v4++ + ((uint8_t*)ships_197F9C) + 129 * a1;
    *(_BYTE *)(v5 + 31) = *(_BYTE *)(v5 + 30);
  }
  while ( (int16_t)v4 < 8 );
  result = 0;
  do
  {
    v7 = (int16_t)result++;
    *(_BYTE *)(129 * a1 + ((uint8_t*)ships_197F9C) + v7 + 118) = 0;
  }
  while ( (int16_t)result < 5 );
  return result;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (00058270) --------------------------------------------------------
int sub_58270( int a1, int a2)
{
  _BOOL2 v4; // dx
  int16_t i; // ax

  v4 = 0;
  for ( i = 0; i < 8 && !v4; ++i )
    v4 = (int16_t)a2 == *(int16_t *)(((uint8_t*)ships_197F9C) + 129 * (int16_t)a1 + 8 * i + 28);
  return v4;   /* wave 184: 582B8 mov eax, edx */
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000582BF) --------------------------------------------------------
/* The original gets the 99-byte ship record by value (25 stack dwords, flag bits
   at &a6 + 3 = byte 23); on x64 the arguments are not one block, so the port
   passes the record's address (same as CalcDesignCombatRatings_54D80). */
int16_t sub_582BF(const uint8_t *a1)
{
  int16_t v25; // cx
  int v26 = 0; // eax
  int v27; // ebx

  v25 = GetBit_1276F0((int)(intptr_t)(a1 + 23), 0x1Bu);
  if ( byte_199CB4 )
  {
    LOWORD(v26) = word_180038[18 * a1[16]];
  }
  else
  {
    v27 = word_180026[18 * a1[16]];
    v26 = v27 + v27 * *(int16_t *)((char *)&word_17F642 + 15 * a1[22]) / 100;
    if ( v25 )
      LOWORD(v26) = 3 * v26;
  }
  return v26;
}
// 17F642: using guessed type int16_t word_17F642;
// 180026: using guessed type int16_t word_180026[];
// 180038: using guessed type int16_t word_180038[];
// 199CB4: using guessed type char byte_199CB4;


//----- (00058330) --------------------------------------------------------
int CalcArmorPoints_58330( int a1, int a2, int a3)
{
  int16_t v4; // ax
  int v5; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v4 = GetBestArmor_5685F(a3);
  v5 = word_180026[18 * a1];
  result = v5 + v5 * *(int16_t *)((char *)&word_17F642 + 15 * v4) / 100;
  if ( a2 )
    result *= 3;
  return result;
}
// 17F642: using guessed type int16_t word_17F642;
// 180026: using guessed type int16_t word_180026[];


//----- (00058387) --------------------------------------------------------
int sub_58387( int a1, int a2, int a3, int a4)
{
  _BYTE *v4; // esi
  int v5; // eax
  _BYTE v7[100]; // [esp-64h] [ebp-70h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = (_BYTE *)(129 * a1 + ((uint8_t*)ships_197F9C));
  if ( (char)v4[g_orion150 ? 93 : 99] <= 9 )   /* 1.50 5839B, 583A5: byte +5Dh */
  {
    qmemcpy(v7, v4, 0x63u);
    return sub_582BF(v7);   /* 05841D mov ecx, eax */
  }
  else
  {
    switch ( v4[g_orion150 ? 93 : 99] )
    {
      case 0xA:
        if ( v4[19] )
          return 750;
        else
          return 400;
      case 0xB:
        if ( v4[19] )
          goto LABEL_4;
        goto LABEL_5;
      case 0xC:
        if ( !v4[19] )
          goto LABEL_5;
LABEL_4:
        a4 = 2500;
        break;
      case 0xD:
        if ( v4[19] )
          return 1000;
        else
          return 300;
      case 0xE:
        if ( v4[19] )
          a4 = 1500;
        else
LABEL_5:
          a4 = 500;
        break;
      default:
        return a4;
    }
  }
  return a4;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (00058425) --------------------------------------------------------
int CalcShipArmorPoints_58425( int a1)
{
  int v1; // ebx
  int16_t v2; // si
  int16_t v3; // cx
  int v4; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 129 * a1;
  if ( g_orion150 && byte_199CB4 )   /* 1.50 05842C: sub_1E153C */
    return 0;
  v2 = *(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v1 + ((uint8_t*)ships_197F9C) + 22));
  v3 = GetBit_1276F0(v1 + ((uint8_t*)ships_197F9C) + 23, 0xEu);
  v4 = word_180024[18 * *(uint8_t *)(v1 + ((uint8_t*)ships_197F9C) + 16)];
  result = v4 + v4 * v2 / 100;
  if ( v3 )
    result *= 3;
  return result;
}
// 17F642: using guessed type int16_t word_17F642;
// 180024: using guessed type int16_t word_180024[];
// 197F9C: using guessed type int ships_197F9C;


//----- (00058487) --------------------------------------------------------
void CreateAvengerDesign_58487(int a1)
{
  MemClear_127776((_BYTE *)a1, 0x63u);
  strcpy((char *)a1, "Avenger");
  *(_BYTE *)(a1 + 17) = 0;
  *(_BYTE *)(a1 + 18) = 0;
  *(_BYTE *)(a1 + 21) = 5;
  *(_BYTE *)(a1 + 16) = 3;
  *(_BYTE *)(a1 + 22) = 6;
  *(_BYTE *)(a1 + 20) = 8;
  *(_BYTE *)(a1 + 19) = 6;
  *(_WORD *)(a1 + 28) = 4;
  *(_BYTE *)(a1 + 32) = 1;
  *(_WORD *)(a1 + 33) = 2;
  *(_BYTE *)(a1 + 35) = 0;
  *(_BYTE *)(a1 + 30) = 4;
  *(_BYTE *)(a1 + 31) = 4;
  *(_WORD *)(a1 + 36) = 11;
  *(_BYTE *)(a1 + 40) = 1;
  *(_WORD *)(a1 + 41) = 2;
  *(_BYTE *)(a1 + 43) = 0;
  *(_BYTE *)(a1 + 38) = 2;
  *(_BYTE *)(a1 + 39) = 2;
  *(_WORD *)(a1 + 44) = 4;
  *(_BYTE *)(a1 + 48) = 1;
  *(_WORD *)(a1 + 49) = 0;
  *(_BYTE *)(a1 + 51) = 0;
  *(_BYTE *)(a1 + 46) = 10;
  *(_BYTE *)(a1 + 47) = 10;
  *(_WORD *)(a1 + 52) = 13;
  *(_BYTE *)(a1 + 56) = Hook150_CodeByte(0x58523, 15);
  *(_WORD *)(a1 + 57) = 0;
  *(_BYTE *)(a1 + 59) = 0;
  *(_BYTE *)(a1 + 54) = 2;
  *(_BYTE *)(a1 + 55) = 2;
  *(_WORD *)(a1 + 60) = 4;
  *(_BYTE *)(a1 + 64) = 1;
  *(_WORD *)(a1 + 65) = 4;
  *(_BYTE *)(a1 + 67) = 0;
  *(_BYTE *)(a1 + 62) = 10;
  *(_BYTE *)(a1 + 63) = 10;
  *(_WORD *)(a1 + 68) = 24;
  *(_BYTE *)(a1 + 72) = Hook150_CodeByte(0x58561, 1);
  *(_WORD *)(a1 + 73) = 0;
  *(_BYTE *)(a1 + 75) = 10;
  *(_BYTE *)(a1 + 70) = 15;
  *(_BYTE *)(a1 + 71) = 15;
  SetBit_127712(a1 + 23, 7u);
  SetBit_127712(a1 + 23, 0x18u);
  SetBit_127712(a1 + 23, 0x21u);
  *(_BYTE *)(a1 + 92) = 44;
  *(_BYTE *)(a1 + 93) = 8;
  *(_WORD *)(a1 + 94) = 500;
  /* wave 184: 5859B..585BD + shared tail 55B09 `mov [ebx+60h], al` (was a JUMPOUT no-op) */
  *(_BYTE *)(a1 + 96) = byte_17FE90[46 * *(uint8_t *)(a1 + 19) + *(uint8_t *)(a1 + 16)] + 2;
}


//----- (000585E0) --------------------------------------------------------
int LoadShipColorPalette_585E0( int a1, int a2)
{
  int v2; // edx
  int v3; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 >= 8 )
  {
    switch ( a1 )
    {
      case 8:
        v2 = 413;
        goto LABEL_5;
      case 9:
        v2 = 419;
        goto LABEL_5;
      case 10:
        v2 = 417;
        goto LABEL_5;
      case 11:
        v2 = 416;
        goto LABEL_5;
      case 12:
        v2 = 414;
        goto LABEL_5;
      case 13:
        v2 = 415;
        goto LABEL_5;
      case 14:
        v2 = 418;
LABEL_5:
        v3 = lbxCachePool_193174;
        goto LABEL_6;
      default:
        goto LABEL_7;
    }
  }
  v2 = 50 * players_197F98[a1].color + 49;
  v3 = lbxCachePool_193174;
LABEL_6:
  a2 = LbxCacheLoad_127C27((int)aShipsLbx, v2, v3);
LABEL_7:
  FlicUnpackIfNeeded_12B79D(a2);
  result = ApplyPaletteChanges_131F7B();
  byte_199F38 = 1;
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F38: using guessed type char byte_199F38;


//----- (00058678) --------------------------------------------------------
int GetShipPictureOf_58678( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return GetShipPicture_5869B((int8_t)ships_197F9C[a1].design.builder, (int8_t)ships_197F9C[a1].design.picture);
}
// 197F9C: using guessed type int ships_197F9C;


//----- (00058697) --------------------------------------------------------
int sub_58697( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return GetShipPicture_5869B(a1, a2);
}
// 5869B: using guessed type int GetShipPicture_5869B(_DWORD, _DWORD);


//----- (0005869B) --------------------------------------------------------
int GetShipPicture_5869B( int a1, int a2)
{
  uint8_t v2; // al
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 < 8 )
    v2 = players_197F98[a1].color;
  else
    v2 = 8;
  v3 = LbxCacheLoad_127C27((int)aShipsLbx, 50 * v2 + a2, lbxCachePool_193174);
  /* PORT (vlna 101): `nullsub_3` je JEDNOBAJTOVA funkce (`retn`) HNED ZA
     `GetShipPicture_5869B` - asm konci `call LbxCacheLoad_127C27 / pop ebx` a propadne do ni,
     takze se vraci EAX ze `LbxCacheLoad_127C27`, tedy UKAZATEL NA SPRITE LODI.
     IDA z toho udelala `return nullsub_3(v3)`, cimz se ukazatel zahodil a
     volajici (`sub_732D6`) dereferencoval NULL - zmereno na obrazovce FLEETS
     (SEH sub_732D6+0xf8, cteni z 0x0). */
  return v3;
}
// 586D3: using guessed type int nullsub_3(_DWORD);
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000586D4) --------------------------------------------------------
int sub_586D4(uint16_t *a1, int a2)
{
  uint16_t *v3; // ebx
  unsigned int v4; // eax
  int i; // edi
  _WORD *v6; // ebx
  int j; // edi
  int result; // eax
  signed int v9; // ebx

LABEL_1:
  v3 = a1;
  v4 = 0;
  for ( i = 0; i < a2; ++i )
  {
    v4 += *v3;
    if ( v4 >= 0x200 )
    {
      v6 = a1;
      for ( j = 0; j < a2; ++j )
      {
        *v6 = (uint16_t)*v6 / 2;
        ++v6;
      }
      goto LABEL_1;
    }
    ++v3;
  }
  if ( !v4 )
    return 0;
  v9 = Random_1247A0(v4) - *a1;
  for ( result = 0; v9 > 0 && result < a2 - 1; ++result )
    v9 -= *++a1;
  return result;
}


//----- (0005874B) --------------------------------------------------------
int sub_5874B(_DWORD *a1, int a2)
{
  _DWORD *v4; // ebx
  signed int v5; // eax
  int i; // edx
  int *v7; // ebx
  int j; // edi
  signed int v10; // ebx
  int k; // eax

LABEL_1:
  v4 = a1;
  v5 = 0;
  for ( i = 0; i < a2; ++i )
  {
    v5 += *v4;
    if ( v5 >= 512 )
    {
      v7 = a1;
      for ( j = 0; j < a2; ++j )
        *v7++ /= 2;
      goto LABEL_1;
    }
    ++v4;
  }
  if ( v5 )
  {
    v10 = Random_1247A0(v5);
    for ( k = 0; ; ++k )
    {
      v10 -= *a1;
      if ( v10 <= 0 || k >= a2 - 1 )
        break;
      ++a1;
    }
    return;   /* wave 184: 58746 is the epilogue */
  }
  return 0;
}


//----- (000587B3) --------------------------------------------------------
int sub_587B3(uint16_t *a1, int a2, int a3)
{
  _WORD *v6; // edx
  int i; // ebx
  int v8; // edx
  uint16_t *v9; // eax
  int v10; // edi
  int v11; // ebx

  v6 = a1;
  for ( i = 0; i < a2; ++i )
  {
    if ( *v6 )
      *v6 += Random_1247A0(a3);
    ++v6;
  }
  v8 = 1;
  v9 = a1 + 1;
  v10 = *a1;
  v11 = 0;
  while ( v8 < a2 )
  {
    if ( *v9 > v10 )
    {
      v11 = v8;
      v10 = *v9;
    }
    ++v9;
    ++v8;
  }
  return v11;
}


//----- (00058807) --------------------------------------------------------
int sub_58807(_DWORD *a1, int a2, int a3)
{
  _DWORD *v6; // edx
  int i; // ebx
  int v8; // edx
  int *v9; // eax
  int v10; // edi

  v6 = a1;
  for ( i = 0; i < a2; ++i )
  {
    if ( *v6 )
      *v6 += Random_1247A0(a3);
    ++v6;
  }
  v8 = 1;
  v9 = a1 + 1;
  v10 = *a1;
  while ( v8 < a2 )
  {
    if ( v10 < *v9 )
      v10 = *v9;
    ++v9;
    ++v8;
  }
  return i;   /* wave 181: tail loc_58801 `mov     eax, ebx` */
}


//----- (00058853) --------------------------------------------------------
_WORD *sub_58853( int a1, int a2, int16_t *a3)
{
  int16_t v3; // si
  int16_t i; // dx
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t j; // dx
  int16_t v8; // ax
  _WORD *result; // eax
  int v12; // [esp+8h] [ebp-14h]
  int16_t v13; // [esp+Ch] [ebp-10h]
  int16_t v14; // [esp+10h] [ebp-Ch]
  int16_t v15; // [esp+14h] [ebp-8h]
  int16_t v16; // [esp+18h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_18 (word ptr): read as a word */
  v16 = 0;
  v3 = 3;
  *a3 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v5 = GetBestShield_5679E(i);
    if ( v5 > v16 )
      v16 = v5;
    v6 = GetBestWeapon_568EB(i);   /* wave 182: result was dropped */
    if ( word_17F819[14 * v6] > word_17F819[14 * v3] )
      v3 = v6;
  }
  v15 = *(int16_t *)((char *)&word_17F6A7 + 59 * v16);
  if ( *(int16_t *)((char *)&word_17E07F + 13 * word_17F80D[14 * v3]) == 74 )
    v3 = 10;
  v14 = 200;
  for ( j = 1; j < 40; ++j )
  {
    if ( !byte_17F80F[28 * j] )
    {
      v12 = word_17F80D[14 * j];
      if ( *(int16_t *)((char *)&word_17E07F + 13 * v12) != 74 )
      {
        v8 = word_17F819[14 * j] - word_17F819[14 * v3];
        if ( v8 >= 0 && v8 <= v14 && v8 <= 50 && *(_BYTE *)(v12 + (uint8_t*)players_197F98 + 3753 * a1 + 279) != 3 )
        {
          v13 = j;
          if ( j == v3 )
            v14 = 1;
          else
            v14 = word_17F819[14 * j] - word_17F819[14 * v3];
        }
      }
    }
  }
  if ( v14 < 200 )
    *(_WORD *)(a2 + 2 * (*a3)++) = word_17F80D[14 * v13];
  result = (_WORD *)v15;
  if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + v15 + 279) != 3 )
  {
    result = (_WORD *)(a2 + 2 * *a3);
    *result = v15;
    ++*a3;
  }
  return result;
}
// 58985: v13 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 17E07F: using guessed type int16_t word_17E07F;
// 17F6A7: using guessed type int16_t word_17F6A7;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F819: using guessed type int16_t word_17F819[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000589D6) --------------------------------------------------------
int sub_589D6()
{
  int v0; // edi
  int i; // ebx
  signed int v2; // eax
  int v3; // ecx
  int v4; // eax
  signed int v5; // esi
  int j; // eax
  int k; // ecx
  int v8; // eax
  unsigned int v9; // eax
  char v10; // cl
  int v11; // eax
  int m; // esi
  int v13; // eax
  signed int v14; // esi
  int n; // eax
  int ii; // ecx
  int v17; // eax
  unsigned int v18; // eax
  char v19; // cl
  int v20; // eax
  int jj; // esi
  signed int v22; // esi
  int kk; // eax
  int mm; // ecx
  int v25; // eax
  unsigned int v26; // eax
  char v27; // cl
  int v28; // eax
  int nn; // esi
  int result; // eax
  /* [ebp-68h..ebp-4] is one table of 26 dwords: v31 = 0..16, v40 = 19, v41..v46 = 20..25 - the weight loops walk
     v41..v46 through v40 + 4.. and &v41 + k, so they must be adjacent (was separate locals) */
  int f589D6[26];
#define v31 f589D6
#define v40 ((_BYTE *)&f589D6[19])
#define v41 f589D6[20]
#define v42 f589D6[21]
#define v43 f589D6[22]
#define v44 f589D6[23]
#define v45 f589D6[24]
#define v46 f589D6[25]
  _DWORD savedregs[6]; // [esp+68h] [ebp+0h] BYREF

  v0 = 0;
  for ( i = 0; ; *(_BYTE *)(i + (uint8_t*)players_197F98 - 3235) = v27 )
  {
    result = numPlayers_199998;
    if ( v0 >= numPlayers_199998 )
      break;
    v2 = Random_1247A0(0xAu) + 1 - (uint8_t)difficulty_199CB0;
    v3 = v2;
    if ( v2 >= 0 )
    {
      if ( v2 > 9 )
        v3 = 9;
    }
    else
    {
      v3 = 0;
    }
    v4 = (uint8_t*)players_197F98;
    *(_BYTE *)(i + (uint8_t*)players_197F98 + 39) = byte_181090[10 * *(uint8_t *)(i + (uint8_t*)players_197F98 + 37) + v3];
    v41 = 1;
    v42 = 2;
    v43 = 1;
    v44 = 2;
    v45 = 2;
    v46 = 1;
    v31[1 + 0] = 1;
    v31[0] = 2;
    v31[1 + 1] = 2;
    v31[1 + 2] = 1;
    v31[10] = 2;
    v31[11] = 2;
    v31[12] = 1;
    v31[13] = 2;
    v31[14] = 1;
    v31[15] = 2;
    v31[16] = 3;
    if ( *(_BYTE *)(i + v4 + 2208) == 50 )
    {
      v46 = 11;
      v43 = 11;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2208) == 100 )
    {
      v46 += 100;
      v43 += 100;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2209) == Hook150_CodeByte(0x58ADA, 1) )
    {
      v46 += 3;
      v45 += 3;
      v44 += 3;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2209) == Hook150_CodeByte(0x58AF5, 2) )
    {
      v46 += 100;
      v45 += 100;
      v44 += 100;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2210) == 1 )
    {
      v46 += 3;
      v45 += 3;
      v44 += 3;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2210) == 2 )
    {
      v46 += 10;
      v45 += 10;
      v44 += 10;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2211) == 1 )
    {
      v45 += 3;
      v44 += 10;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2211) == 2 )
    {
      v45 += 10;
      v44 += 100;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2213) == Hook150_CodeByte(0x58B74, 20) )
    {
      v42 += 10;
      v31[13] += 100;
      v31[1 + 0] += 10;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2213) == Hook150_CodeByte(0x58B8F, 40) )
    {
      v42 += 100;
      v31[13] += 1000;
      v31[1 + 0] += 100;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2214) == Hook150_CodeByte(0x58BAD, 25) )
    {
      v42 += 10;
      v31[14] += 3;
      v31[0] += 100;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2214) == 50 )
    {
      v42 += 100;
      v31[14] += 10;
      v31[0] += 1000;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2215) == 10 )
    {
      v43 += 10;
      v31[11] += 100;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2215) == 20 )
    {
      v43 += 100;
      v31[11] += 1000;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2216) == 10 )
      v41 += 3;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2216) == 20 )
      v41 += 10;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2217) == 1 )
    {
      v45 += 10;
      v46 += 3;
      v44 += 3;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2218) == 1 )
    {
      v43 += 10;
      v31[11] += 1000;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2219) == 1 )
    {
      v45 += 3;
      v46 += 3;
      v44 += 3;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2220) == 1 )
    {
      v45 += 10;
      v46 += 3;
      v44 += 3;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2221) == 1 )
    {
      v45 += 3;
      v46 += 10;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2222) == 1 )
      v45 += 10;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2224) == 1 )
    {
      v45 += 3;
      v31[15] += 1000;
      v31[0] += 10;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2225) == 1 )
    {
      v45 += 3;
      v43 += 10;
      v44 += 3;
    }
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2227) == 1 )
      v41 += 100;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2229) == 1 )
      v44 += 1000;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2230) == 1 )
      v45 += 100;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2231) == 1 )
      v41 += 100;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2235) == 1 )
      v42 += 100;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2237) == 1 )
      v43 += 10;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 2236) == 1 )
    {
      v43 += 10;
      v42 += 13;
      v31[13] += 100;
    }
    if ( difficulty_199CB0 == 3 )
    {
      v45 += 3;
      v43 += 3;
      v44 += 3;
    }
    if ( difficulty_199CB0 == 4 )
    {
      v45 += 10;
      v43 += 10;
      v44 += 10;
    }
    if ( !*(_BYTE *)(i + (uint8_t*)players_197F98 + 39) )
      v31[12] += 3;
    v5 = 0;
    for ( j = 0; j != 24; v5 += *(_DWORD *)&v40[j] )
      j += 4;
    while ( v5 > 1000 )
    {
      v5 = 0;
      for ( k = 0; k < 24; *(_DWORD *)&v40[k] = v8 )
      {
        v8 = *(int *)((char *)&v41 + k) / 2;
        k += 4;
        v5 += v8;
      }
    }
    v9 = Random_1247A0(v5);
    v10 = 0;
    v11 = v9 - v41;
    for ( m = 0; v11 > 0 && m < 24; m += 4 )
    {
      ++v10;
      v11 -= *(int *)((char *)&v42 + m);
    }
    v13 = i + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 40) == 100 )
      *(_BYTE *)(v13 + 40) = 100;
    else
      *(_BYTE *)(v13 + 40) = v10;
    v14 = 0;
    for ( n = 0; n != 4; v14 += v31[n - 1] )
      ++n;
    while ( v14 > 1000 )
    {
      v14 = 0;
      for ( ii = 0; ii < 4; v31[ii - 1] = v17 )
      {
        v17 = v31[1 + ii++ - 1] / 2;
        v14 += v17;
      }
    }
    v18 = Random_1247A0(v14);
    v19 = 0;
    v20 = v18 - v31[0];
    for ( jj = 0; v20 > 0 && jj < 4; ++jj )
    {
      ++v19;
      v20 -= v31[1 + jj];
    }
    v22 = 0;
    *(_BYTE *)(i + (uint8_t*)players_197F98 + 517) = v19;
    for ( kk = 0; kk != 7; v22 += v31[1 + kk + 8] )
      ++kk;
    while ( v22 > 1000 )
    {
      v22 = 0;
      for ( mm = 0; mm < 7; v31[1 + mm + 8] = v25 )
      {
        v25 = v31[10 + mm] / 2;
        ++mm;
        v22 += v25;
      }
    }
    v26 = Random_1247A0(v22);
    v27 = 0;
    v28 = v26 - v31[10];
    for ( nn = 0; v28 > 0 && nn < 28; nn += 4 )
    {
      ++v27;
      v28 -= *(int *)((char *)&v31[11] + nn);
    }
    i += 3753;
    ++v0;
  }
  return result;
#undef v31
#undef v40
#undef v41
#undef v42
#undef v43
#undef v44
#undef v45
#undef v46
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


