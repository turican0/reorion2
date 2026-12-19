#include <stdarg.h>
#include "orion_common.h"

/* ship firepower and ratings (0x5EB39 - 0x616A5) */

//----- (0005EB39) --------------------------------------------------------
int16_t GetPlayerComputerRating_5EB39( int a1)
{
  int v2; // ebx
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  result = word_17FE00[11 * (int16_t)GetBestComputer_5680D(a1)];
  if ( a1 < 8 )
    result += players_197F98[v2].traits[7];
  return result;
}
// 17FE00: using guessed type int16_t word_17FE00[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005EB72) --------------------------------------------------------
int sub_5EB72( int a1, int a2, int a3)
{
  unsigned int v2; // esi
  int16_t v3; // ax
  int v4; // edi
  int16_t v5; // ax
  int16_t v6; // cx
  int16_t v7; // ax
  int v8; // eax
  int v9 = 0; // edx
  int v10 = 0; // ecx
  int v11; // ebx
  int64_t v12; // rax
  int16_t v13; // bx
  int v14; // eax
  int v15; // esi
  int v16; // eax
  int v17; // esi
  int v18; // eax
  int16_t v19; // bx
  int16_t v20; // ax
  unsigned int v21; // eax
  int16_t v23; // [esp+0h] [ebp-30h]
  int16_t v24; // [esp+4h] [ebp-2Ch]
  int v25; // [esp+14h] [ebp-1Ch]
  int16_t v26; // [esp+18h] [ebp-18h]
  int v27 = 0; // [esp+1Ch] [ebp-14h]
  int16_t v28; // [esp+20h] [ebp-10h]
  int16_t v29; // [esp+24h] [ebp-Ch]
  int16_t v30; // [esp+28h] [ebp-8h]
  int v31 = 0; // [esp+2Ch] [ebp-4h]

  a3 = (int16_t)a3;   /* ebx spilled to var_30 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v23 = a3;   /* wave 184: spilled by `push ebx` after enter */
  v24 = a1;   /* wave 181: v24 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 0;
  if ( a1 != -1 )
  {
    v3 = word_17FE00[11 * (int16_t)GetBestComputer_5680D(a2)];
    if ( a2 < 8 )
      v3 += players_197F98[a2].traits[7];
    v30 = v3 + 100 - sub_5EAE9(v23);
    if ( v30 < 10 )
      v30 = 10;
    if ( v30 > 100 )
      v30 = 100;
    v4 = a2;
    v5 = GetBestWeapon_568EB(a2);   /* wave 182: result was dropped */
    v6 = v5;
    v28 = v5;
    v7 = sub_56BFA(a2);   /* wave 182: result was dropped */
    v29 = v7;
    v26 = v7;
    if ( byte_199CB4 )
    {
      v8 = 18 * (v24 + 5);
      LOWORD(v31) = 0;
      LOWORD(v9) = word_18002E[v8];
      LOWORD(v10) = word_180030[v8];
      LOWORD(v27) = v9;
    }
    else
    {
      v11 = 18 * (v24 + 5);
      v12 = word_180020[v11];
      WORD2(v12) = word_180020[v11];
      v25 = HIDWORD(v12) - SWORD2(v12) / 2;
      if ( g_orion150 )   /* 1.50 05EC5D, 05EC90, 05ECD6, 5EC72, 5EC98, 5ECBB: sub_1EA2DF instead of / 4, / 2, ecx 10h */
      {
        int h = SWORD2(v12) / 2;
        int t;

        v27 = (int)Hook150_1EA2DF(h, 1) / CalcWeaponDamage_6EE8E(v4, v6, 1, 16, 0, 0);
        v31 = (int)Hook150_1EA2DF(h, 0) / CalcWeaponDamage_6EE8E(v4, v6, 1, 16, 0, 2);
        t = (int)Hook150_1EA2DF((int16_t)v25, 3);
        LODWORD(v12) = CalcWeaponDamage_6EE8E(v4, v29, 1, 16, 0x14u, 0);
        v9 = t % (int)v12;
        v10 = t / (int)v12;
      }
      else
      {
      v27 = ((int)(SWORD2(v12) / 2
                 - (__CFSHL__((uint64_t)(SWORD2(v12) / 2) >> 32, 2)
                  + 4 * ((uint64_t)(SWORD2(v12) / 2) >> 32))) >> 2)
          / CalcWeaponDamage_6EE8E(v4, v6, 1, 15, 0, 0);
      v31 = SWORD2(v12) / 2 / 2 / CalcWeaponDamage_6EE8E(v4, v6, 1, 15, 0, 2);
      LODWORD(v12) = CalcWeaponDamage_6EE8E(v4, v29, 1, 15, 0x14u, 0);
      v9 = (int16_t)v25 % (int)v12;
      v10 = (int16_t)v25 / (int)v12;
      }
    }
    v13 = GetPlayerShieldStrength_5F871(v23, (uint16_t)v9);
    v14 = word_17F819[14 * v28] - v13;
    if ( v14 < 0 )
      v14 = 0;
    v15 = v14 * (int16_t)v27 * v30 / 100;
    v16 = 3 * word_17F819[14 * v28] / 2 - v13;
    if ( v16 < 0 )
      v16 = 0;
    v17 = v30 * (int16_t)v31 * v16 / 100 + v15;
    v18 = word_17F819[14 * v26] - v13;
    if ( v18 < 0 )
      v18 = 0;
    v2 = (int16_t)v10 * v18 + v17;
    if ( !byte_199CB4 )
    {
      v19 = word_180026[18 * v24 + 90];
      if ( v19 > 100 )
        v20 = ((v19 - 100 - (__CFSHL__((v19 - 100) >> 31, 2) + 4 * ((v19 - 100) >> 31))) >> 2) + 100;
      else
        v20 = v19 + (100 - v19) / 10;
      if ( v2 * v20 / 0x64 <= 1 )
        v21 = 1;
      else
        v21 = v2 * (int16_t)sub_5EED4(v19) / 0x64;
      v2 = 75 * v21 / 0x64;
    }
    if ( v2 > 0xFA00 )
      return 64000;
  }
  return v2;
}
// 17F819: using guessed type int16_t word_17F819[];
// 17FE00: using guessed type int16_t word_17FE00[];
// 180020: using guessed type int16_t word_180020[];
// 180026: using guessed type int16_t word_180026[];
// 18002E: using guessed type int16_t word_18002E[];
// 180030: using guessed type int16_t word_180030[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005EE27) --------------------------------------------------------
unsigned int sub_5EE27( unsigned int a1, int a2)
{
  int16_t v3; // ax
  unsigned int result; // eax

  v3 = 100;
  if ( (a2 & 2) != 0 )
    v3 = word_17FD26 + 100;
  if ( (a2 & 4) != 0 )
    v3 += word_17FD35;
  if ( (a2 & 0x20) != 0 )
    v3 += word_17FD62;
  if ( (a2 & 0x80u) != 0 )
    v3 += word_17FD80;
  if ( (a2 & 0x100) != 0 )
    v3 += word_17FD8F;
  if ( (a2 & 0x200) != 0 )
    v3 += word_17FD9E;
  if ( (a2 & 0x400) != 0 )
    v3 += word_17FDAD;
  if ( (a2 & 0x800) != 0 )
    v3 += word_17FDBC;
  if ( (a2 & 0x1000) != 0 )
    v3 += word_17FDCB;
  if ( (a2 & 0x2000) != 0 )
    v3 += word_17FDDA;
  if ( (a2 & 0x4000) != 0 )
    v3 += word_17FDE9;
  result = a1 * v3 / 100;
  if ( result > 0xFA00 )
    return 64000;
  return result;
}
// 17FD26: using guessed type int16_t word_17FD26;
// 17FD35: using guessed type int16_t word_17FD35;
// 17FD62: using guessed type int16_t word_17FD62;
// 17FD80: using guessed type int16_t word_17FD80;
// 17FD8F: using guessed type int16_t word_17FD8F;
// 17FD9E: using guessed type int16_t word_17FD9E;
// 17FDAD: using guessed type int16_t word_17FDAD;
// 17FDBC: using guessed type int16_t word_17FDBC;
// 17FDCB: using guessed type int16_t word_17FDCB;
// 17FDDA: using guessed type int16_t word_17FDDA;
// 17FDE9: using guessed type int16_t word_17FDE9;


//----- (0005EED4) --------------------------------------------------------
int sub_5EED4( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 > 100 )
    return ((a1 - 100 - (__CFSHL__((a1 - 100) >> 31, 2) + 4 * ((a1 - 100) >> 31))) >> 2) + 100;
  else
    return a1 + (100 - a1) / 10;
}


//----- (0005EF09) --------------------------------------------------------
/* wave 181: movsx edx, dx / cwde, returns the result of CalcShipFirepower_5EF4B. */
unsigned int CalcShipRawFirepower_5EF09( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return CalcShipFirepower_5EF4B((int16_t)a1, (int16_t)a2, 0);
}


//----- (0005EF17) --------------------------------------------------------
/* wave 181: movsx edx, dx / movsx eax, cx, returns the result of CalcShipFirepower_5EF4B. */
unsigned int CalcShipFirepowerVsShields_5EF17( int a1, int a2)
{
  int16_t v3; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = GetPlayerShieldStrength_5F871((int16_t)a2, (int16_t)a2);
  return CalcShipFirepower_5EF4B((int16_t)a1, (int16_t)a2, v3);
}


//----- (0005EF4B) --------------------------------------------------------
/* wave 181: returns min(value, 0xFA00) - shared tail loc_5EE11 / loc_5EE13
   of sub_5EB72 (`mov esi, eax; cmp esi, 0FA00h; ...; mov eax, esi`). */
unsigned int CalcShipFirepower_5EF4B( int a1, int a2, int a3)
{
  int v3; // edi
  type_ship *v4; // eax
  int v5; // esi
  int16_t v6; // bx
  int v7 = 0; // eax
  int16_t v8; // di
  int v9; // eax
  int16_t v10; // bx
  int v11 = 0; // ecx
  int v12; // eax
  int16_t v13; // ax
  int v14; // eax
  int v15; // eax
  int v16; // eax
  unsigned int v17; // ecx
  int16_t v18; // ax
  int16_t v19; // bx
  int16_t v20; // ax
  int16_t v21; // dx
  unsigned int v22; // eax
  unsigned int v23; // edx
  unsigned int v24; // esi
  int v25; // ecx
  int v26; // ebx
  int16_t v27; // ax
  int16_t v29; // [esp+4h] [ebp-30h]
  int v31; // [esp+14h] [ebp-20h]
  int16_t v32; // [esp+1Ch] [ebp-18h] BYREF
  int v33; // [esp+20h] [ebp-14h] BYREF
  int16_t v34; // [esp+24h] [ebp-10h] BYREF
  int v35; // [esp+28h] [ebp-Ch]
  int v36; // [esp+2Ch] [ebp-8h]
  int v37; // [esp+30h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_30 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_34 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v29 = a2;
  v3 = a1;
  HIWORD(a2) = HIWORD(ships_197F9C);
  v4 = &ships_197F9C[a1];
  v5 = 0;
  v31 = ((int)(intptr_t)v4);
  v6 = v4->owner;
  if ( byte_199CB4 )
  {
    LOWORD(a2) = word_17FE00[11 * (int16_t)GetBestComputer_5680D(v4->owner)];
    if ( v6 < 8 )
    {
      HIWORD(v7) = HIWORD(players_197F98);
      LOWORD(v7) = players_197F98[v6].traits[7];
      a2 += v7;
    }
    v33 = a2;
    UpgradeShipToBestParts_5794B(a1);
  }
  else
  {
    CalcShipCombatRatings_54E5B(v3, &v32, &v34, &v33);
  }
  v8 = 0;
  v36 = sub_5EAE9(v29);
  while ( 1 )
  {
    v9 = v31 + 8 * v8;
    v10 = *(_WORD *)(v9 + 28);
    if ( v10 <= 0 )
      goto LABEL_43;
    LOWORD(v11) = *(uint8_t *)(v9 + 31);
    if ( (*(_BYTE *)(v9 + 33) & 0x40) == 0 && v10 != 34 && v10 != 13 )
      break;
    v11 = *(uint8_t *)(v9 + 31);
    v12 = word_17F819[14 * v10];
LABEL_30:
    v17 = v12 * v11;
    if ( v17 )
    {
      switch ( byte_17F80F[28 * v10] )
      {
        case 0:
          v18 = v33 + 50 - v36;
          if ( 16 * *(int16_t *)(v31 + 8 * v8 + 33) )
            v18 += 25;
          if ( v18 < 10 )
            v18 = 10;
          if ( v18 > 100 )
            v18 = 100;
          v17 = v17 * v18 / 0x64;
          break;
        case 1:
          if ( *(_BYTE *)(v31 + 8 * v8 + 35) == 2 )
            goto LABEL_33;
          break;
        case 2:
LABEL_33:
          v17 = (3 * v17) >> 2;
          break;
        case 3:
          LOWORD(v17) = 0;
          break;
        default:
          break;
      }
    }
    v5 += (uint16_t)sub_5EE27(v17, *(_WORD *)(v31 + 8 * v8 + 33));
LABEL_43:
    if ( ++v8 >= 8 )
    {
      v19 = GetBestShield_5679E(ships_197F9C[a1].owner) - ships_197F9C[a1].design.shield;
      v20 = 100;
      if ( v19 < 0 )
        v20 = 100 - 10 * abs16(v19);
      if ( v20 <= 10 )
        v21 = 10;
      else
        v21 = v20;
      v22 = v5 * v21 / 0x64u;
      v23 = v5 * v21 % 0x64u;
      v24 = v22;
      if ( !byte_199CB4 )
      {
        v25 = 129 * a1;
        v26 = sub_5F2F6(a1, v23, 100, v25);
        LOWORD(v26) = v26 - *(_WORD *)(v25 + (uint8_t*)ships_197F9C + 125);
        if ( !byte_199CB4 )
          LOWORD(v26) = v26 - *(_WORD *)(v25 + (uint8_t*)ships_197F9C + 123);
        v37 = v26;
        if ( (int16_t)v26 > 100 )
          v27 = (((int16_t)v26 - 100 - (__CFSHL__(((int16_t)v26 - 100) >> 31, 2) + 4 * (((int16_t)v26 - 100) >> 31))) >> 2)
              + 100;
        else
          v27 = v26 + (100 - (int16_t)v26) / 10;
        /* asm 0x5F295: ecx = (v24 != 0); ecx < v24 * v27 / 100 ? sub_5EED4 * v24 / 100 : ecx */
        if ( (v24 != 0) < v24 * v27 / 0x64 )
          v24 = (int16_t)sub_5EED4((int16_t)v37) * v24 / 0x64;
        else
          v24 = v24 != 0;
      }
      return v24 > 0xFA00 ? 0xFA00 : v24;   /* loc_5EE11 / loc_5EE13 */
    }
  }
  if ( v10 == 31 )
  {
    LOWORD(v11) = 3 * v11;
    v13 = sub_5699C(ships_197F9C[a1].owner);   /* wave 182: result was dropped */
  }
  else
  {
    if ( v10 != 30 && v10 != 29 )
    {
      if ( v10 == 28 )
      {
        v10 = 27;
        LOWORD(v11) = 3 * v11;
      }
      else if ( v10 == 36 )
      {
        LOWORD(v11) = 3 * v11;
      }
LABEL_22:
      v14 = 28 * v10;
      LOWORD(v14) = *(int16_t *)((char *)word_17F819 + v14);
      v35 = v14;
      v15 = v31 + 8 * v8;
      if ( (*(_BYTE *)(v15 + 33) & 2) != 0 )
      {
        v16 = (int16_t)v35 + (50 * (int16_t)v35 + 50) / 100;
      }
      else
      {
        if ( (*(_BYTE *)(v15 + 33) & 4) == 0 )
        {
LABEL_27:
          v12 = (int16_t)v35 - a3;
          if ( v12 < 0 )
            v12 = 0;
          v11 = (int16_t)v11;
          goto LABEL_30;
        }
        v16 = (50 * (int16_t)v35 + 50) / 100;
      }
      v35 = v16;
      goto LABEL_27;
    }
    LOWORD(v11) = 3 * v11;
    v13 = GetBestKnownWeapon_56CA2(ships_197F9C[a1].owner);
  }
  v10 = v13;
  goto LABEL_22;
}
// 5F07F: conditional instruction was optimized away because bx.2 is in (1..C|E..1B|20..21|>=23)
// 5F085: conditional instruction was optimized away because bx.2 is in (1..C|E..1B|20..21|>=23)
// 17F819: using guessed type int16_t word_17F819[];
// 17FE00: using guessed type int16_t word_17FE00[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F2C3) --------------------------------------------------------
int sub_5F2C3( int a1, int a2, int a3, int a4)
{
  int v4; // edx
  int v5; // ebx
  int v6; // eax
  int v7 = 0; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 129 * a1;
  v5 = sub_5F2F6(a1, v4, a3, a4);
  v6 = v4 + (uint8_t*)ships_197F9C;
  HIWORD(v7) = HIWORD(v5);
  LOWORD(v7) = v5 - *(_WORD *)(v6 + 125);
  if ( !byte_199CB4 )
    LOWORD(v7) = v7 - *(_WORD *)(v6 + 123);
  return v7;
}
// 197F9C: using guessed type int ships_197F9C;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F2F6) --------------------------------------------------------
int sub_5F2F6( int a1, int a2, int a3, int a4)
{
  int v4; // ebx
  int v5; // edx
  int16_t v6; // ax
  int16_t v7; // ax
  int v9; // ebx

  a1 = (int16_t)a1;   /* 05F302 movsx ebx, ax / 05F35C movsx edx, ax */
  if ( byte_199CB4 )
  {
    v4 = 129 * a1;
    v5 = 36 * *(uint8_t *)(v4 + (uint8_t*)ships_197F9C + 16);
    LOWORD(v5) = *(int16_t *)((char *)word_180038 + v5);
    /* PORT (vlna 101): asm dela `call GetBestArmor_5685F / test ax, ax` a o kus dal
       `call GetBestArmor_5685F / ... 15 * ax`. IDA obe navratove hodnoty ZAHODILA a
       nechala neinicializovane `v6`/`v7`; s nimi vychazelo `v20 = 0` a
       volajici `sub_702EA` pak delil nulou (obrazovka FLEETS). */
    v6 = GetBestArmor_5685F(*(char *)(v4 + (uint8_t*)ships_197F9C + 99));
    if ( v6 > 0 )
    {
      v7 = GetBestArmor_5685F(*(char *)(v4 + (uint8_t*)ships_197F9C + 99));
      return (int16_t)v5 + (int16_t)v5 * *(int16_t *)((char *)&word_17F642 + 15 * v7) / 100;
    }
  }
  else
  {
    v9 = sub_58387(a1, a1, a3, a4);
    return CalcShipArmorPoints_58425(a1) + v9;
  }
  return v5;
}
// 17F642: using guessed type int16_t word_17F642;
// 180038: using guessed type int16_t word_180038[];
// 197F9C: using guessed type int ships_197F9C;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F379) --------------------------------------------------------
_WORD *sub_5F379(int a1, int a2)
{
  int v3; // eax
  int v4; // edx
  int v5; // edi
  int v6; // ebx
  unsigned int v7; // edx
  int v8; // eax
  int16_t i; // bx
  int v10; // eax
  unsigned int v11; // eax
  int16_t v12; // si
  int16_t j; // dx
  int v14; // eax
  int16_t k; // si
  int v16; // ebx
  unsigned int v17; // edi
  _WORD *result; // eax
  _DWORD v19[4]; // [esp+0h] [ebp-2Ch]
  _DWORD v20[2]; // [esp+10h] [ebp-1Ch]
  int v21; // [esp+18h] [ebp-14h]
  unsigned int v22; // [esp+1Ch] [ebp-10h]
  int v23; // [esp+20h] [ebp-Ch]
  int v24; // [esp+24h] [ebp-8h]
  int v25; // [esp+28h] [ebp-4h]

  v23 = a2;
  v3 = 0;
  v20[0] = 0x70002;   /* wave 181: off_5EAE1 = words 2, 7, 12, 22 (no relocation) */
  v20[1] = 0x16000C;
  do
  {
    v4 = (int16_t)v3++;
    v19[v4] = 0;
  }
  while ( (int16_t)v3 < 4 );
  if ( byte_199CB4 == 1 )
  {
    v5 = 10
       * ships_197F9C[(int16_t)a1].design.size
       * ships_197F9C[(int16_t)a1].design.size;
    v6 = 1;
    v19[0] = v5;
    do
    {
      v7 = (v5 + (int16_t)v6 - 1) / (unsigned int)(int16_t)v6;
      v8 = (int16_t)v6++;
      v19[v8] = v7;
    }
    while ( (int16_t)v6 < 4 );
  }
  else
  {
    for ( i = 0; i < 8; ++i )
    {
      v10 = 8 * i + (uint8_t*)ships_197F9C + 129 * (int16_t)a1;
      if ( *(int16_t *)(v10 + 28) > 0 )
      {
        v11 = 28 * *(int16_t *)(v10 + 28);
        if ( byte_17F80F[v11] && byte_17F80F[v11] != 2 )
          v12 = word_17F819[v11 / 2];
        else
          v12 = word_17F819[14 * *(int16_t *)(129 * (int16_t)a1 + (uint8_t*)ships_197F9C + 8 * i + 28)] / 2;
        for ( j = 0; j < 4; ++j )
        {
          v24 = *(uint8_t *)(129 * (int16_t)a1 + (uint8_t*)ships_197F9C + 8 * i + 31);
          if ( v24 * (v12 - *((int16_t *)v20 + j)) <= 0 )
            v25 = 0;
          else
            v25 = v24 * (v12 - *((int16_t *)v20 + j));
          v14 = j;
          v19[v14] += v25;
        }
      }
    }
  }
  for ( k = 0; k < 4; ++k )
  {
    v21 = k;
    v16 = k;
    v17 = (int16_t)sub_5F2C3(a1, (int16_t)a1, v16 * 4, a1) * v19[v16];
    v22 = (int16_t)sub_5F2F6(a1, (int16_t)a1, v16 * 4, a1);
    v19[v16] = v17 / v22;
    result = (_WORD *)(v23 + 2 * v21);
    if ( v19[v16] <= 0xFA00u )
      *result = v19[k];
    else
      *result = -1536;
  }
  return result;
}
// 16000C: using guessed type int close(_DWORD);
// 17F819: using guessed type int16_t word_17F819[];
// 197F9C: using guessed type int ships_197F9C;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F524) --------------------------------------------------------
int sub_5F524(int a1, int a2)
{
  int16_t v2;
  int v3;
  int v4;

  if ( byte_199CB4 == 1 )
    return 90;
  a1 = (int16_t)a1;
  v2 = sub_56BFA(a1);
  v3 = 300 / CalcWeaponDamage_6EE8E(a1, v2, 1, 16, 5u, 0);
  /* 0x5F57D: edx survives GetPlayerShieldStrength_5F871, so the factor is the quotient */
  v4 = word_17F819[14 * v2] - (int16_t)GetPlayerShieldStrength_5F871((int16_t)a2, v3);
  if ( v4 < 0 )
    v4 = 0;
  v4 = 2 * v4 * (int16_t)v3;
  if ( (uint32_t)v4 > 0xFA00 )
    v4 = 0xFA00;
  return v4;
}
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F5A3) --------------------------------------------------------
int sub_5F5A3(int a1, int a2)
{
  int16_t v2;
  int v3;
  int v4;
  int v5;

  if ( byte_199CB4 == 1 )
    return 120;
  a1 = (int16_t)a1;
  v2 = Hook150_1E3D80(a1);   /* 1.50 05F5CB */
  v3 = CalcWeaponDamage_6EE8E(a1, v2, 1, g_orion150 ? 16 : 1, 1u, 2);   /* 1.50 05F5DA: sub_1E3CC0 */
  v4 = Hook150_CodeDw(0x5F5E9, 225) / v3;   /* 0x5F5F2 ebx = quotient, edx = remainder is the 2nd arg */
  v5 = 3 * word_17F819[14 * v2] / 2 - (int16_t)GetPlayerShieldStrength_5F871((int16_t)a2, Hook150_CodeDw(0x5F5E9, 225) % v3);
  if ( v5 < 0 )
    v5 = 0;
  v5 *= (int16_t)v4;
  if ( (word_17F815[14 * v2] & 8) != 0 )
    v5 *= 3;
  if ( (uint32_t)v5 > 0xFA00 )
    v5 = 0xFA00;
  return v5;
}
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F64C) --------------------------------------------------------
int sub_5F64C(int a1, int a2)
{
  int16_t v2;
  int16_t v3;
  int16_t v4;
  int16_t v5;
  int16_t v6;
  int v7;
  int16_t v8;
  int16_t v9;
  int v10;
  uint32_t v11;
  uint8_t *v12;

  a1 = (int16_t)a1;
  v2 = sub_5699C(a1);
  v3 = GetBestKnownWeapon_56CA2(a1);
  v4 = GetPlayerShieldStrength_5F871((int16_t)a2, a1);   /* 0x5F674 edx = a1 */
  if ( byte_199CB4 == 1 )
    return 120;
  v5 = 0;
  v6 = 0;
  v7 = Hook150_CodeDw(0x5F69F, 10);
  v12 = (uint8_t *)players_197F98 + 3753 * a1;
  if ( v12[362] == 3 )
  {
    v5 = Hook150_CodeDw(0x5F6AD, 4);
    v7 = 0;
  }
  else if ( v12[310] == 3 )
  {
    v6 = Hook150_CodeDw(0x5F6BD, 6);
    v7 = 0;
  }
  v8 = (int16_t)(4 * ((g_orion150 ? v5 + v6 : 2 * v5) + v7));   /* 1.50 5F6C6: add eax, edi */
  v9 = (int16_t)(4 * (3 * v5 / 2 + v6));
  v10 = word_17F819[14 * v2] - v4;
  if ( v10 < 0 )
    v10 = 0;
  v11 = (uint32_t)(v10 * v8);
  v10 = word_17F819[14 * v3] - v4;
  if ( v10 < 0 )
    v10 = 0;
  v11 = (uint16_t)v11 + (uint32_t)(v10 * v9);
  v11 = (v11 & 0xFFFF0000u) | ((uint16_t)v11 >> 1);   /* 0x5F72F shr bx, 1 */
  if ( (uint16_t)v11 > 0xFA00 )
    v11 = 0xFA00;
  return (int)v11;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F747) --------------------------------------------------------
int sub_5F747( int a1, int a2)
{
  type_colony *v3; // eax
  int v4; // ebx
  int v5; // eax
  type_colony *v6; // eax
  int v7; // eax
  type_colony *v8; // eax
  int v9; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = &colonies_192B18[a1];
  v4 = 0;
  if ( (int8_t)v3->buildings[26] )
  {
    v5 = sub_5F524((int8_t)v3->owner, a2);   /* wave 182: result was dropped */
    v4 = v5;
  }
  v6 = &colonies_192B18[a1];
  if ( (int8_t)v6->buildings[27] )
  {
    v7 = sub_5F5A3((int8_t)v6->owner, a2);   /* wave 182: result was dropped */
    v4 += v7;
  }
  if ( colonies_192B18[a1].buildings[42] )
  {
    if ( byte_199CB4 == 1 )
      v4 += 200;
    else
      v4 += 500;
  }
  v8 = &colonies_192B18[a1];
  if ( (int8_t)v8->buildings[47] )
  {
    v9 = sub_5F64C((int8_t)v8->owner, a2);   /* wave 182: result was dropped */
    v4 += v9;
  }
  if ( (uint16_t)v4 > 0xFA00u )
    return 64000;
  return v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199CB4: using guessed type char byte_199CB4;


//----- (0005F804) --------------------------------------------------------
int sub_5F804( int a1, int a2)
{
  type_colony *v2; // eax
  int16_t v3; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 184: edx -> ecx -> ebx of sub_5EB72 */
  v2 = &colonies_192B18[a1];
  v3 = -1;
  if ( v2->buildings[40] )
  {
    v3 = 1;
  }
  else if ( v2->buildings[8] )
  {
    v3 = 2;
  }
  else if ( v2->buildings[41] )
  {
    v3 = 3;
  }
  return sub_5EB72(v3, (int8_t)colonies_192B18[a1].owner, a2);   /* 5F85D mov ebx, ecx */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (0005F871) --------------------------------------------------------
int GetPlayerShieldStrength_5F871( int a1, int a2)
{
  int v2; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 >= 8 )
  {
    if ( (uint16_t)a1 < 9u )
    {
      return 6;
    }
    else if ( (uint16_t)a1 <= 9u )
    {
      return 8;
    }
    else if ( (uint16_t)a1 <= 0xEu )
    {
      return 0;
    }
    else
    {
      return a2;
    }
  }
  else
  {
    v2 = 59 * (int16_t)GetBestShield_5679E(a1);
    LOWORD(v2) = *(int16_t *)((char *)&word_17F6C1 + v2);
    return v2;
  }
}
// 5F8A5: conditional instruction was optimized away because ax.2==8
// 17F6C1: using guessed type int16_t word_17F6C1;


//----- (0005F8D1) --------------------------------------------------------
int sub_5F8D1(int a1, int a2)
{
  int v3; // edx
  int16_t i; // bx
  int v5; // eax

  v3 = 0;
  for ( i = 0; i < 212; ++i )
  {
    if ( a2 == (uint8_t)byte_17E082[13 * i] && *(_BYTE *)((uint8_t*)players_197F98 + i + 279) == 3 )
    {
      v5 = 23 * *(int16_t *)((char *)&word_17E07F + 13 * i);
      LOWORD(v5) = (uint8_t)byte_17D91A[v5];
      if ( (int16_t)v5 > (int16_t)v3 )
        v3 = v5;
    }
  }
  return v3;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005F927) --------------------------------------------------------
_BOOL1 sub_5F927()
{
  int16_t i; // dx
  uint16_t v1; // cx

  for ( i = 0; players_197F98[i].eliminated; ++i )
    ;
  v1 = sub_5F8D1(i, 26);
  return v1 >= (uint16_t)sub_5F8D1(i, 21);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005F968) --------------------------------------------------------
int sub_5F968( int a1)
{
  type_player *v1; // eax
  int v2; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = &players_197F98[a1];
  v2 = 0;
  if ( v1->techs[66] == 3 || v1->techs[31] == 3 || v1->techs[83] == 3 )
    return 1;
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005F9A0) --------------------------------------------------------
int sub_5F9A0( int a1)
{
  type_player *v1; // eax
  int v2; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = &players_197F98[a1];
  v2 = 0;
  if ( v1->techs[80] == 3 || v1->techs[60] == 3 || v1->techs[30] == 3 || v1->techs[174] == 3 || v1->techs[140] == 3 )
    return 1;
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005F9EA) --------------------------------------------------------
int sub_5F9EA( int a1)
{
  int v1; // edx
  int16_t i; // bx

  v1 = 0;
  for ( i = 0; i < 12 && !(_WORD)v1; ++i )
  {
    if ( word_1811DE[2 * i] )
    {
      if ( *(_BYTE *)(word_17F80D[14 * word_1811DC[2 * i]] + (uint8_t*)players_197F98 + 3753 * a1 + 279) != 3 )
        continue;
    }
    else if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a1 + *(int16_t *)((char *)&word_17EEE6 + 47 * word_1811DC[2 * i]) + 279) != 3 )
    {
      continue;
    }
    v1 = 1;
  }
  return v1;
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17F80D: using guessed type int16_t word_17F80D[];
// 1811DC: using guessed type int16_t word_1811DC[];
// 1811DE: using guessed type int16_t word_1811DE[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005FA87) --------------------------------------------------------
/* wave 183: rewritten from asm - Hex-Rays dropped the result (edx -> shared
   tail loc_5FA7E `mov eax, edx`), sub_616A5 used an undefined value. */
int sub_5FA87( int a1)
{
  int16_t v1; // esi
  int16_t v2; // cx
  int16_t v3; // di
  int16_t v4; // [ebp-8h]
  uint8_t v5; // al
  uint16_t r; // ax
  int d; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = (int16_t)a1;
  v2 = sub_5F968(v1);
  v3 = sub_5F9A0(v1);
  v4 = sub_5F9EA(v1);
  if ( combatViewX_1998F0 == -1000 )
    return 7;
#define L5FB78() ( *((uint8_t*)players_197F98 + 3753 * v1 + 379) == 3 ? 0 : 3 )   /* 5FB78 */
#define L5FC66() ( v2 ? 1 : 2 )                                                  /* 5FC66 */
  v5 = *((uint8_t*)players_197F98 + 3753 * v1 + 517);
  if ( v5 == 0 || v5 == 100 )
  {
    r = (uint16_t)Random_1247A0(0x14u);   /* 5FAFD */
    if ( r < 1 ) return 0;
    if ( r < 14 ) return L5FB78();
    if ( r == 14 ) return 3;
    if ( r == 15 ) return v2 ? 4 : L5FB78();
    if ( r == 16 ) return v2 ? 1 : L5FB78();
    if ( r == 17 ) return 2;
    if ( r <= 19 ) return v3 ? 6 : L5FB78();
    if ( r == 20 ) return v4 ? 5 : L5FB78();
    return 0;
  }
  if ( v5 == 1 )
  {
    r = (uint16_t)Random_1247A0(0x14u);   /* 5FBDA */
    if ( r < 1 ) return 0;
    if ( r == 1 ) return L5FB78();
    if ( r == 2 ) return 3;
    if ( r <= 15 ) return v2 ? 4 : L5FB78();
    if ( r <= 18 ) return L5FC66();
    if ( r == 19 ) return v3 ? 6 : L5FC66();
    if ( r == 20 ) return v4 ? 5 : L5FC66();
    return 0;
  }
  if ( v5 > 3 )
    return 0;
  d = 0;
  if ( v5 == 2 )
  {
    r = (uint16_t)Random_1247A0(0x14u);   /* 5FC8C: only consumes a draw, d is overwritten below */
    if ( r < 1 ) d = 0;
    else if ( r == 1 ) d = L5FB78();
    else if ( r < 15 ) d = 3;
    else if ( r == 15 ) d = v2 ? 4 : 3;
    else if ( r <= 18 ) d = 2;
    else if ( r == 19 ) d = v3 ? 6 : 2;
    else if ( r == 20 ) d = v4 ? 5 : 2;
  }
  r = (uint16_t)Random_1247A0(0x14u);     /* 5FCF7 */
  if ( r < 1 ) return d;
  if ( r == 1 ) return L5FB78();
  if ( r == 2 ) return 3;
  if ( r == 3 ) return v2 ? 4 : L5FB78();
  if ( r <= 5 ) return L5FC66();
  if ( r <= 7 ) return 2;
  if ( r <= 11 ) return v3 ? 6 : L5FC66();
  if ( r <= 15 ) return v3 ? 6 : 2;
  if ( r <= 17 ) return v4 ? 5 : L5FC66();
  if ( r <= 20 ) return v4 ? 5 : 2;
  return d;
#undef L5FB78
#undef L5FC66
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1998F0: using guessed type int16_t combatViewX_1998F0;


//----- (0005FD8C) --------------------------------------------------------
int sub_5FD8C(int a1, int a2)
{
  int v3; // esi
  int16_t v4; // bx
  int v6; // [esp+0h] [ebp-Ch]
  int16_t i; // [esp+8h] [ebp-4h]

  v3 = 1;
  v4 = 0;
  v6 = a1 + 23;
  while ( (_WORD)v3 == 1 && v4 < 39 )
  {
    if ( (uint16_t)GetBit_1276F0(v6, v4) )
    {
      for ( i = 0; i < 6; ++i )
      {
        if ( a2 == *(int16_t *)((char *)&word_17EF00 + 47 * v4 + 2 * i) )
          v3 = 0;
      }
    }
    ++v4;
  }
  if ( !*(_BYTE *)(a1 + 18) && (a2 == 13 || a2 == 20 || a2 == 30) )
    return 0;
  return v3;
}
// 17EF00: using guessed type int16_t word_17EF00;


//----- (0005FE14) --------------------------------------------------------
int sub_5FE14(int a1, int a2, int a3, int a4, int a5, int16_t *a6)
{
  int16_t *v7; // eax
  int16_t v8; // ax
  int16_t v9; // bx
  int16_t i; // ax
  int v11; // eax
  int v12; // edx
  int16_t v13; // bx
  int v14; // edx
  unsigned int v15; // ecx
  int16_t v16; // ax
  int v17; // ebx
  char v19; // [esp+8h] [ebp-2Ch]
  int v20; // [esp+Ch] [ebp-28h]
  int v22; // [esp+14h] [ebp-20h]
  int16_t v23; // [esp+18h] [ebp-1Ch]
  int16_t v24; // [esp+1Ch] [ebp-18h]
  int v26; // [esp+24h] [ebp-10h]
  int16_t v27; // [esp+28h] [ebp-Ch]
  int16_t v28; // [esp+2Ch] [ebp-8h]

  v22 = 0;
  v23 = 0;
  v28 = 0;
  v20 = a4 + 23;
  while ( v28 < a2 )
  {
    v7 = (int16_t *)(a1 + 4 * v28);
    if ( v7[1] )
    {
      v8 = *v7;
      v26 = 0;
      v27 = v8;
      if ( *a6 < 8 )
      {
        v9 = word_17F80D[14 * v8];
        if ( v8 == 33 )
        {
          for ( i = 0; i < *a6; ++i )
          {
            if ( *(_WORD *)(a4 + 8 * i + 28) == 33 )
              v23 = 1;
          }
        }
        if ( *(_BYTE *)(3753 * a3 + (uint8_t*)players_197F98 + v9 + 279) == 3 && !v23 )
        {
          v11 = (int16_t)a5 / CalcWeaponDamage_6EE8E(a3, v27, 1, 16, 1u, 0);
          if ( v27 == 33 && (int16_t)v11 > 10 * *(uint8_t *)(a4 + 16) )
          {
            LOWORD(v11) = *(uint8_t *)(a4 + 16);
            v11 *= 10;
          }
          if ( (int16_t)v11 > 0 )
          {
            *(_WORD *)(a4 + 8 * *a6 + 28) = v27;
            *(_BYTE *)(a4 + 8 * *a6 + 32) = 16;
            *(_WORD *)(a4 + 8 * *a6 + 33) = 0;
            v12 = *a6;
LABEL_17:
            *(_BYTE *)(a4 + 8 * v12 + 35) = 1;
            while ( (int16_t)v11 > 99 && *a6 < 8 )
            {
              *(_BYTE *)(a4 + 8 * *a6 + 30) = 99;
              *(_BYTE *)(a4 + 8 * *a6 + 31) = 99;
              v26 += 99;
              ++*a6;
              v11 -= 99;
              if ( *a6 < 8 )
              {
                *(_WORD *)(a4 + 8 * *a6 + 28) = v27;
                *(_BYTE *)(a4 + 8 * *a6 + 32) = 16;
                *(_WORD *)(a4 + 8 * *a6 + 33) = 0;
                v12 = *a6;
                goto LABEL_17;
              }
            }
            if ( *a6 < 8 )
            {
              *(_BYTE *)(a4 + 8 * *a6 + 30) = v11;
              v26 += v11;
              *(_BYTE *)(a4 + 8 * *a6 + 31) = v11;
            }
            ++*a6;
          }
          v22 += v26 * CalcWeaponDamage_6EE8E(a3, v27, 1, 16, 1u, 0);
          a5 -= v26 * CalcWeaponDamage_6EE8E(a3, v27, 1, 16, 1u, 0);
        }
      }
    }
    else
    {
      v13 = *v7;
      v14 = *v7;
      v24 = *(int16_t *)((char *)&word_17EEE6 + 47 * v14);
      if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a3 + v24 + 279) == 3
        && (uint16_t)sub_5FD8C(a4, v14)
        && (!(uint8_t)players_197F98[a3].traits[28] || v13 != 31) )
      {
        v19 = sub_6F11C(v24);
        v15 = v13;
        v16 = TechLevel_6E70A(a3, v24);   /* wave 182: result was dropped */
        v17 = sub_6E60E(*(int16_t *)((char *)&word_17EEE8 + 47 * v13 + 2 * *(uint8_t *)(a4 + 16)), v16, v19);
        if ( (int16_t)v17 < (int16_t)a5 )
        {
          SetBit_127712(v20, v15);
          v22 += v17;
          a5 -= v17;
        }
      }
    }
    ++v28;
  }
  return v22;
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17EEE8: using guessed type int16_t word_17EEE8;
// 17F80D: using guessed type int16_t word_17F80D[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000600BF) --------------------------------------------------------
int sub_600BF(int a1, int a2, int a3, int16_t *a4)
{
  uint8_t v5; // cl
  int result; // eax
  void *v7; // eax
  int v8; // edi
  void *v9; // eax
  int16_t *v10; // [esp-4h] [ebp-Ch]
  int16_t v11; // [esp+0h] [ebp-8h]

  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  v5 = players_197F98[v11].unknown495[23];
  result = 0;
  if ( v5 >= 3u )
  {
    if ( v5 <= 3u )
      return sub_5FE14((int)&unk_18116C, 8, v11, a2, a3, a4);
    if ( v5 < 5u )
    {
      v10 = a4;
      v8 = a3;
      v9 = &unk_181150;
    }
    else if ( v5 <= 5u )
    {
      v10 = a4;
      v8 = a3;
      v9 = &unk_18118C;
    }
    else
    {
      if ( v5 > 6u )
      {
        if ( v5 != 100 )
          return result;
        return sub_5FE14((int)&unk_18116C, 8, v11, a2, a3, a4);
      }
      v10 = a4;
      v8 = a3;
      v9 = &unk_181198;
    }
    return sub_5FE14((int)v9, 3, v11, a2, v8, v10);
  }
  if ( !v5 )
    return sub_5FE14((int)&unk_18115C, 4, v11, a2, a3, a4);
  if ( v5 <= 1u )
    v7 = &unk_18113C;
  else
    v7 = &unk_181128;
  return sub_5FE14((int)v7, 5, v11, a2, a3, a4);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000601AC) --------------------------------------------------------
int sub_601AC( int a1, int a2, int16_t *a3, int a4)
{
  int v5; // eax
  int v6; // edx
  int16_t v8; // [esp+0h] [ebp-1Ch]
  int v9; // [esp+Ch] [ebp-10h]
  int v10; // [esp+10h] [ebp-Ch]
  int16_t v11; // [esp+14h] [ebp-8h]

  v8 = a1;   /* wave 181: v8 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v9 = 0;
  v10 = 0;
  if ( players_197F98[a1].techs[83] == 3 && a4 / CalcWeaponDamage_6EE8E(a1, 29, 1, 16, 1u, 0) > 0 )
  {
    v11 = 29;
  }
  else if ( players_197F98[v8].techs[31] == 3 && a4 / CalcWeaponDamage_6EE8E(v8, 30, 1, 16, 1u, 0) > 0 )
  {
    v11 = 30;
  }
  else
  {
    v11 = 31;
  }
  v5 = a4 / CalcWeaponDamage_6EE8E(v8, v11, 1, 16, 1u, 0);
  if ( (int16_t)v5 > 0 && *a3 < 8 )
  {
    *(_WORD *)(a2 + 8 * *a3 + 28) = v11;
    *(_BYTE *)(a2 + 8 * *a3 + 32) = 16;
    *(_WORD *)(a2 + 8 * *a3 + 33) = 0;
    v6 = *a3;
LABEL_11:
    *(_BYTE *)(a2 + 8 * v6 + 35) = 1;
    while ( (int16_t)v5 > 20 && *a3 < 8 )
    {
      *(_BYTE *)(a2 + 8 * *a3 + 30) = 20;
      *(_BYTE *)(a2 + 8 * *a3 + 31) = 20;
      v9 += 20;
      ++*a3;
      v5 -= 20;
      if ( *a3 < 8 )
      {
        *(_WORD *)(a2 + 8 * *a3 + 28) = v11;
        *(_BYTE *)(a2 + 8 * *a3 + 32) = 16;
        *(_WORD *)(a2 + 8 * *a3 + 33) = 0;
        v6 = *a3;
        goto LABEL_11;
      }
    }
    if ( *a3 < 8 )
    {
      *(_BYTE *)(a2 + 8 * *a3 + 30) = v5;
      v9 += v5;
      *(_BYTE *)(a2 + 8 * *a3 + 31) = v5;
    }
    ++*a3;
    return CalcWeaponDamage_6EE8E(v8, g_orion150 ? v11 : 31, 1, 16, 1u, 0) * v9;   /* 1.50 60345: edx = [ebp-8] */
  }
  return v10;
}
// 60299: conditional instruction was optimized away because %var_8.2 is in (1D..1F)
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00060362) --------------------------------------------------------
int16_t sub_60362(int a1, int16_t *a2, int a3, int a4, int a5, uint16_t *a6)
{
  int16_t i; // bx
  int v9; // eax
  int v10; // eax
  int v11; // edx
  int16_t v12; // dx
  int16_t j; // bx
  int v14; // eax
  int16_t v15; // cx
  int16_t v16; // dx
  int16_t v17; // dx
  int16_t k; // ax
  int v19; // ebx
  int16_t m; // bx
  int v21; // edx
  int16_t v22; // ax
  int16_t v23; // dx
  int v24 = 0; // ecx
  int v25; // edx
  int16_t v26; // ax
  int v27; // eax
  int v28; // eax
  int v29; // eax
  int v30; // edx
  int v31; // edx
  int v32; // edx
  int16_t v34; // [esp+0h] [ebp-32h]
  _DWORD v35[20]; // [esp+4h] [ebp-2Eh]
  _WORD v36[20]; // [esp+54h] [ebp+22h]
  int v37; // [esp+7Ch] [ebp+4Ah]
  int v38; // [esp+80h] [ebp+4Eh]
  int v39; // [esp+84h] [ebp+52h]
  int v40; // [esp+88h] [ebp+56h]
  unsigned int v41; // [esp+8Ch] [ebp+5Ah]
  int v42; // [esp+90h] [ebp+5Eh]
  int v43; // [esp+94h] [ebp+62h]
  int v44; // [esp+98h] [ebp+66h]
  int v45; // [esp+9Ch] [ebp+6Ah]
  int v46; // [esp+A0h] [ebp+6Eh]
  int v47; // [esp+A4h] [ebp+72h]
  int v48; // [esp+A8h] [ebp+76h]

  v34 = a1;   /* wave 181: v34 saved by the prologue (push eax) */
  v45 = a4;
  v43 = 0;
  for ( i = 1; i < 40; ++i )
  {
    v9 = 28 * i;
    if ( byte_17F80F[v9] == 1 || byte_17F80F[28 * i] == 2 )
    {
      v10 = 28 * i;
      LOWORD(v10) = *(int16_t *)((char *)word_17F80D + v10);
      v47 = v10;
      v9 = (uint8_t*)players_197F98 + 3753 * v34;
      if ( *(_BYTE *)((int16_t)v47 + v9 + 279) == 3 )
      {
        v11 = 23 * *(int16_t *)((char *)&word_17E07F + 13 * (int16_t)v47);
        v9 = (int16_t)v43++;
        *((_WORD *)v35 + v9) = 0;
        LOWORD(v11) = (uint8_t)byte_17D91A[v11];
        v36[v9] = i;
        *((_WORD *)&v35[10] + v9) = v11;
      }
    }
  }
  if ( (_WORD)v43 )
  {
    v12 = 1;
    while ( v12 == 1 )
    {
      v12 = 0;
      for ( j = 0; ; ++j )
      {
        v37 = (int16_t)v43;
        if ( j >= (int16_t)v43 - 1 )
          break;
        v14 = 2 * j;
        v15 = *(_WORD *)((char *)&v35[10] + v14 + 2);
        if ( v15 < *(int16_t *)((char *)&v35[10] + v14) )
        {
          v16 = *((_WORD *)&v35[10] + j);
          *((_WORD *)&v35[10] + j) = v15;
          *((_WORD *)&v35[10] + j + 1) = v16;
          v17 = v36[j];
          v36[j] = v36[j + 1];
          v36[j + 1] = v17;
          v12 = 1;
        }
      }
    }
    for ( k = 0; ; ++k )
    {
      v19 = k;
      if ( !players_197F98[k].eliminated )
        break;
    }
    v46 = GetPlayerShieldStrength_5F871(k, 28);
    v42 = sub_5F8D1(v19, 28);
    for ( m = 0; m < (int16_t)v43; ++m )
    {
      v21 = 14 * (int16_t)v36[m];
      v37 = word_17F819[v21];
      v38 = (int16_t)v46 + 4;
      if ( v37 >= v38 )
      {
        v22 = CountKnownTechPrereqs_6D048(v34, word_17F80D[v21]);   /* wave 182: result was dropped */
        v23 = v22;
        if ( v22 > 5 )
          v23 = 5;
        if ( (int16_t)v42 > 0 && v23 >= 1 )
          *((_BYTE *)v35 + 2 * m + 1) += 4;
        if ( v23 >= 1 )
          *((_WORD *)v35 + m) += 22560;
        if ( v23 >= 2 )
          *((_BYTE *)v35 + 2 * m + 1) += 3;
        HIWORD(v24) = HIWORD(players_197F98);
        if ( players_197F98[v34].techs[59] == 3 && v23 >= 2 )
          *((_BYTE *)v35 + 2 * m + 1) += 32;
        v25 = 28 * (int16_t)v36[m];
        LOWORD(v24) = *((_WORD *)v35 + m);
        v44 = v24;
        LOWORD(v25) = *(int16_t *)((char *)word_17F81D + v25);
        v44 = v25 & v24;
        *((_WORD *)v35 + m) = v25 & v24;
      }
      else
      {
        v36[m] = 0;
        *((_WORD *)&v35[10] + m) = 0;
        *(_WORD *)(a3 + 2 * m) = 0;
      }
    }
    if ( (uint8_t)difficulty_199CB0 >= 2u )
    {
      if ( (_WORD)v43 == 1 )
      {
        *a2 = v36[0];
        v26 = v35[0];
      }
      else
      {
        v39 = 0;
        v48 = 0;
        v40 = 0;
        v41 = 0;
        while ( (int16_t)v43 > v40 )
        {
          if ( v36[v41 / 2] )
          {
            v27 = CalcWeaponDamage_6EE8E(v34, v36[v41 / 2], 1, 1, 5u, 0);
            v28 = 10 * (word_17F819[14 * (int16_t)v36[v41 / 2]] - (int16_t)v46) / v27;
            if ( v28 > v39 )
            {
              v39 = v28;
              v48 = v40;
            }
          }
          v41 += 2;
          ++v40;
        }
        v29 = (int16_t)v48;
        *a2 = v36[(int16_t)v48];
        v26 = *((_WORD *)v35 + v29) & 0x7FF9;
      }
      *(_WORD *)a3 = v26;
LABEL_6066B:
      v30 = a5 / CalcWeaponDamage_6EE8E(v34, *a2, 1, 1, *a6, *(_WORD *)a3);
      LOWORD(v9) = v45;
      if ( (int16_t)v30 < word_1812A4[(int16_t)v45] )
      {
        if ( (int16_t)*a6 > 5 )
        {
          *a6 = 5;
          if ( g_orion150 )   /* 1.50 0606B2: sub_1E4CD8 - again from 6066B */
            goto LABEL_6066B;
        }
        else if ( g_orion150 && (int16_t)*a6 == 5 && *Hook150_Eseg(0x23F079) == 1 )
          *a6 = 3;
        v31 = a5 / CalcWeaponDamage_6EE8E(v34, *a2, 1, 1, *a6, *(_WORD *)a3);
        LOWORD(v9) = v45;
        if ( (int16_t)v31 < word_1812A4[(int16_t)v45] )
        {
          if ( (*(_BYTE *)(a3 + 1) & 8) != 0 )
            *(_BYTE *)(a3 + 1) ^= 8u;
          v32 = a5 / CalcWeaponDamage_6EE8E(v34, *a2, 1, 1, *a6, *(_WORD *)a3);
          LOWORD(v9) = v45;
          if ( (int16_t)v32 < word_1812A4[(int16_t)v45] )
          {
            if ( (*(_BYTE *)(a3 + 1) & 0x10) != 0 )
              *(_BYTE *)(a3 + 1) ^= 0x10u;
            LOWORD(v9) = CalcWeaponDamage_6EE8E(v34, *a2, 1, 1, *a6, *(_WORD *)a3);
          }
        }
      }
    }
    else
    {
      LOWORD(v9) = v36[(int16_t)v43 - 1];   /* word [v35 + 4Eh + 2 * (v43 + 1)] is past v35 (50h B): v36 follows it in the frame */
      *a2 = v9;
      *(_WORD *)a3 = 0;
    }
  }
  else
  {
    *a2 = 0;
  }
  return v9;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F819: using guessed type int16_t word_17F819[];
// 17F81D: using guessed type int16_t word_17F81D[];
// 1812A4: using guessed type int16_t word_1812A4[6];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00060779) --------------------------------------------------------
int sub_60779(int a1, int a2, int16_t *a3, int a4, unsigned int a5)
{
  int16_t v6; // ax
  int v7; // edx
  int16_t v9; // [esp+0h] [ebp-18h]
  int v10; // [esp+Ch] [ebp-Ch]
  int v11; // [esp+10h] [ebp-8h] BYREF
  int v12; // [esp+14h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_18 (word ptr): read as a word */
  v9 = a1;   /* wave 181: v9 saved by the prologue (push eax) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v10 = 0;
  v6 = *(uint8_t *)(a2 + 16);
  v12 = 0;
  v11 = 0;
  sub_60362(v9, (int16_t *)&v12, (int)&v11, v6, a4, &a5);
  if ( !(_WORD)v12 )
    return 0;
  v7 = a4 / CalcWeaponDamage_6EE8E(v9, v12, 1, 1, a5, v11);
  if ( (int16_t)v7 <= 0 || *a3 >= 8 )
    return 0;
  *(_WORD *)(a2 + 8 * *a3 + 28) = v12;
LABEL_5:
  *(_BYTE *)(a2 + 8 * *a3 + 32) = 16;
  *(_WORD *)(a2 + 8 * *a3 + 33) = v11;
  *(_BYTE *)(a2 + 8 * *a3 + 35) = a5;
  while ( (int16_t)v7 > 20 && *a3 < 8 )
  {
    *(_BYTE *)(a2 + 8 * *a3 + 30) = 20;
    *(_BYTE *)(a2 + 8 * *a3 + 31) = 20;
    v10 += 20;
    ++*a3;
    v7 -= 20;
    if ( *a3 < 8 )
    {
      *(_WORD *)(a2 + 8 * *a3 + 28) = v12;
      goto LABEL_5;
    }
  }
  if ( *a3 < 8 )
  {
    *(_BYTE *)(a2 + 8 * *a3 + 30) = v7;
    v10 += v7;
    *(_BYTE *)(a2 + 8 * *a3 + 31) = v7;
  }
  ++*a3;
  return v10 * CalcWeaponDamage_6EE8E(v9, v12, 1, 1, a5, v11);
}


//----- (000608AF) --------------------------------------------------------
int16_t sub_608AF(int a1, _WORD *a2)
{
  int16_t v3; // si
  int16_t v4; // cx
  int v5; // eax
  int v6; // edi
  int v7; // edx
  int16_t v8; // si
  int16_t i; // dx
  int v10; // eax
  int16_t v11; // di
  int16_t v12; // si
  int16_t v13; // si
  int16_t j; // di
  int v15; // esi
  int v16; // edi
  uint16_t v17; // ax
  int16_t v18; // si
  int16_t v19; // ax
  int16_t v20; // dx
  int16_t v22; // [esp+0h] [ebp-2h]
  _WORD v23[61]; // [esp+2h] [ebp+0h]
  int v24; // [esp+7Ch] [ebp+7Ah]
  int v25; // [esp+80h] [ebp+7Eh]

  v22 = a1;   /* wave 181: v22 saved by the prologue (push eax) */
  v3 = 1;
  v4 = 0;
  do
  {
    v5 = 28 * v3;
    if ( byte_17F80F[v5] == 3 && SLOBYTE(word_17F815[14 * v3]) >= 0 )
    {
      v6 = word_17F80D[14 * v3];
      v5 = 3753 * v22 + (uint8_t*)players_197F98;
      if ( *(_BYTE *)((int16_t)v6 + v5 + 279) == 3 )
      {
        v7 = 23 * *(int16_t *)((char *)&word_17E07F + 13 * v6);
        v5 = v4++;
        v23[v5 + 21] = 0;
        LOWORD(v7) = (uint8_t)byte_17D91A[v7];
        v23[v5 + 1] = v3;
        v23[v5 + 41] = v7;
      }
    }
    ++v3;
  }
  while ( v3 < 40 );
  if ( v4 )
  {
    v8 = 1;
    while ( v8 == 1 )
    {
      v8 = 0;
      for ( i = 0; ; ++i )
      {
        v24 = v4;
        if ( i >= v4 - 1 )
          break;
        v10 = i;
        v11 = v23[v10 + 42];
        if ( v11 < (int16_t)v23[v10 + 41] )
        {
          v12 = v23[i + 41];
          v23[i + 41] = v11;
          v23[i + 42] = v12;
          v13 = v23[i + 1];
          v23[i + 1] = v23[i + 2];
          v23[i + 2] = v13;
          v8 = 1;
        }
      }
    }
    for ( j = 0; ; ++j )
    {
      v15 = j;
      if ( !players_197F98[j].eliminated )
        break;
    }
    v16 = (2 * (uint16_t)sub_5F8D1(j, 33) + 2) / 3;
    v17 = sub_5F8D1(v15, 10);
    v18 = 0;
    v25 = v16 + v17;
    while ( v18 < v4 )
    {
      v19 = CountKnownTechPrereqs_6D048(v22, word_17F80D[14 * (int16_t)v23[v18 + 1]]);   /* wave 182: result was dropped */
      v20 = v19;
      if ( v19 > 5 )
        v20 = 5;
      v24 = (int16_t)v23[v18 + 41];
      if ( v20 + v24 >= (int16_t)v25 )
        break;
      ++v18;
    }
    if ( v18 == v4 )
      LOWORD(v5) = v23[v4];
    else
      LOWORD(v5) = v23[v18 + 1];
    *a2 = v5;
  }
  else
  {
    *a2 = 0;
  }
  return v5;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F815: using guessed type int16_t word_17F815[];
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00060A5D) --------------------------------------------------------
int sub_60A5D( int a1, int a2, int16_t *a3, int a4)
{
  int v6; // eax
  int v7; // edx
  char v8; // bl
  int v9; // eax
  int16_t v11; // [esp+0h] [ebp-18h]
  int v12; // [esp+4h] [ebp-14h]
  int v13; // [esp+8h] [ebp-10h] BYREF
  int v14; // [esp+Ch] [ebp-Ch]
  int16_t v15; // [esp+10h] [ebp-8h]
  int v16; // [esp+14h] [ebp-4h]

  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v14 = a4;
  v13 = 0;
  v12 = a1;
  sub_608AF(a1, &v13);
  v6 = CalcWeaponDamage_6EE8E(v12, v13, 1, 1, 0, 0);
  v16 = 0;
  v15 = 99;
  v7 = (int16_t)v14 / v6;
  if ( (int16_t)v7 > 0 && *a3 < 8 && (_WORD)v13 )
  {
LABEL_4:
    *(_WORD *)(a2 + 8 * *a3 + 28) = v13;
    *(_BYTE *)(a2 + 8 * *a3 + 32) = 16;
    *(_WORD *)(a2 + 8 * *a3 + 33) = 0;
    *(_BYTE *)(a2 + 8 * *a3 + 35) = 10;
    while ( (int16_t)v7 > 99 && *a3 < 8 )
    {
      v8 = v15;
      *(_BYTE *)(a2 + 8 * *a3 + 30) = v15;
      *(_BYTE *)(a2 + 8 * *a3 + 31) = v8;
      v16 += 99;
      ++*a3;
      v7 -= 99;
      if ( *a3 < 8 )
        goto LABEL_4;
    }
    if ( *a3 < 8 )
    {
      *(_BYTE *)(a2 + 8 * *a3 + 30) = v7;
      v9 = *a3;
      v16 += v7;
      *(_BYTE *)(a2 + 8 * v9 + 31) = v7;
    }
    ++*a3;
  }
  return v16 * CalcWeaponDamage_6EE8E(v11, v13, 1, 1, 0, 0);
}


//----- (00060B59) --------------------------------------------------------
signed int sub_60B59(
        int a1,
        int a2,
        _WORD *a3,
        int16_t *a4,
        _WORD *a5,
        _WORD *a6,
        int16_t *a7,
        _WORD *a8,
        _WORD *a9,
        int16_t *a10,
        _WORD *a11)
{
  int16_t i; // dx
  int v13; // esi
  int v14; // esi
  int v15; // eax
  signed int result; // eax
  int16_t j; // si
  int16_t v18; // dx
  int16_t v19; // dx
  int16_t k; // si
  int v21; // edx
  int v22; // esi
  int v23; // eax
  int v24; // ecx
  int v25; // esi
  int v26; // eax
  int v27; // eax
  int v28; // edx
  int v29; // eax
  int16_t v30; // si
  int v31; // eax
  int16_t v32; // dx
  unsigned int v33; // eax
  int v34; // edx
  unsigned int v35; // eax
  int v36; // edx
  int v37; // esi
  int n; // eax
  int v39; // edx
  int v40; // edx
  int ii; // eax
  _WORD *v42; // eax
  int16_t v43; // ax
  int16_t v44; // ax
  int v45; // esi
  int m; // eax
  int16_t v47; // ax
  int v48; // esi
  int v49; // ebx
  int v50; // eax
  int v51; // eax
  int v52; // eax
  int v53; // esi
  int v54; // ebx
  int v55; // eax
  int v56; // eax
  int v57; // eax
  int v58; // esi
  int16_t v59; // ax
  int16_t v60; // si
  int16_t v61; // ax
  int16_t v62; // cx
  int16_t v63; // ax
  int16_t v64; // bx
  int v65; // edi
  int16_t v66; // [esp+0h] [ebp-A6h]
  int16_t v67; // [esp+4h] [ebp-A2h]
  _DWORD v68[10]; // [esp+8h] [ebp-9Eh]
  _WORD v69[20]; // [esp+30h] [ebp-76h]
  _DWORD v70[20]; // [esp+58h] [ebp-4Eh]
  _DWORD v71[10]; // [esp+A8h] [ebp+2h]
  signed int v72; // [esp+D0h] [ebp+2Ah]
  int v73; // [esp+D4h] [ebp+2Eh]
  int v74; // [esp+D8h] [ebp+32h]
  int v75; // [esp+DCh] [ebp+36h]
  int v76; // [esp+E0h] [ebp+3Ah]
  int v77; // [esp+E4h] [ebp+3Eh]
  int v78; // [esp+E8h] [ebp+42h]
  int v79; // [esp+ECh] [ebp+46h]
  int v80; // [esp+F0h] [ebp+4Ah]
  int v81; // [esp+F4h] [ebp+4Eh]
  int v82; // [esp+F8h] [ebp+52h]
  int v83; // [esp+FCh] [ebp+56h]
  int v84; // [esp+100h] [ebp+5Ah]
  int v85; // [esp+104h] [ebp+5Eh]
  int v86; // [esp+108h] [ebp+62h]

  a1 = (int16_t)a1;   /* eax spilled to var_108 (word ptr): read as a word */
  v66 = a2;   /* wave 181: v66 saved by the prologue (push edx) */
  v67 = a1;   /* wave 181: v67 saved by the prologue (push eax) */
  v79 = 0;
  for ( i = 1; i < 40; ++i )
  {
    if ( !byte_17F80F[28 * i] )
    {
      v13 = word_17F80D[14 * i];
      if ( *(_BYTE *)(v13 + (uint8_t*)players_197F98 + 3753 * v67 + 279) == 3 )
      {
        v14 = 23 * *(int16_t *)((char *)&word_17E07F + 13 * v13);
        v15 = (int16_t)v79++;
        *((_WORD *)v70 + v15) = 0;
        *((_WORD *)v68 + v15) = 0;
        *((_WORD *)v71 + v15) = 0;
        LOWORD(v14) = (uint8_t)byte_17D91A[v14];
        v69[v15] = i;
        *((_WORD *)&v70[10] + v15) = v14;
      }
    }
  }
  if ( !(_WORD)v79 )
  {
    *a9 = 0;
    result = (signed int)a6;
    *a6 = 0;
    *a3 = 0;
    return result;
  }
  v77 = 1;
  while ( (_WORD)v77 == 1 )
  {
    v77 = 0;
    for ( j = 0; j < (int16_t)v79 - 1; ++j )
    {
      if ( *((_WORD *)&v70[10] + j + 1) < *((_WORD *)&v70[10] + j) )
      {
        v18 = *((_WORD *)&v70[10] + j);
        *((_WORD *)&v70[10] + j) = *((_WORD *)&v70[10] + j + 1);
        *((_WORD *)&v70[10] + j + 1) = v18;
        v19 = v69[j];
        v69[j] = v69[j + 1];
        v77 = 1;
        v69[j + 1] = v19;
      }
    }
  }
  for ( k = 0; ; ++k )
  {
    v21 = k;
    v76 = 3753 * k;
    if ( !*(_BYTE *)(v76 + (uint8_t*)players_197F98 + 36) )
      break;
  }
  v24 = 3753 * v67;
  v22 = 22 * (int16_t)GetBestComputer_5680D(v67);
  v23 = v24 + (uint8_t*)players_197F98;
  LOWORD(v24) = *(char *)(v24 + (uint8_t*)players_197F98 + 2214);
  LOWORD(v22) = *(int16_t *)((char *)word_17FE00 + v22);
  v25 = v24 + v22;
  if ( *(_BYTE *)(v23 + 40) == 100 )
  {
    LOWORD(v23) = byte_17FEEE;
    v82 = 1;
    v26 = v23 + 20;
  }
  else
  {
    v82 = GetPlayerShieldStrength_5F871(v21, v21);
    v27 = 46 * (int16_t)GetBestDrive_56726(v21);
    LOWORD(v27) = byte_17FE92[v27];
    v28 = v76 + (uint8_t*)players_197F98;
    LOWORD(v28) = *(char *)(v76 + (uint8_t*)players_197F98 + 2213);
    v26 = v28 + 5 * v27;
  }
  v80 = v25 - v26;
  v29 = v25 - v26 + 25;
  v30 = 0;
  v86 = v29;
  while ( v30 < (int16_t)v79 )
  {
    v31 = CountKnownTechPrereqs_6D048(v67, word_17F80D[14 * (int16_t)v69[v30]]);   /* wave 182: result was dropped */
    v78 = v31;
    if ( (int16_t)v31 > 5 )
      v78 = 5;
    v32 = v80;
    if ( (uint8_t)byte_17FD50 <= (int16_t)v78 )
    {
      *((_WORD *)v71 + v30) += 16;
      if ( v32 < 50 )
      {
        v32 = v86;
        *((_WORD *)v70 + v30) += 16;
        *((_WORD *)v68 + v30) += 16;
      }
    }
    if ( v32 > 0 && (uint8_t)byte_17FD5F <= (int16_t)v78 )
    {
      *((_WORD *)v70 + v30) += 32;
      *((_WORD *)v68 + v30) += 32;
    }
    if ( v32 >= 0 && (uint8_t)byte_17FD7D <= (int16_t)v78 )
    {
      if ( v32 > 30 )
        *((_WORD *)v71 + v30) += 128;
      *((_WORD *)v70 + v30) += 128;
      *((_WORD *)v68 + v30) += 128;
    }
    v33 = 2 * v30;
    v34 = 28 * (int16_t)v69[v33 / 2];
    *(_WORD *)((char *)v71 + v33) += 4;
    LOWORD(v24) = *(_WORD *)((char *)v71 + v33);
    v81 = v24;
    LOWORD(v34) = *(int16_t *)((char *)word_17F81D + v34);
    v81 = v34 & v24;
    *(_WORD *)((char *)v71 + v33) = v34 & v24;
    if ( (*((_BYTE *)v71 + v33) & 4) == 0 )
      *((_WORD *)v71 + v30) = 0;
    if ( (uint8_t)byte_17FD41 <= (int16_t)v78 )
    {
      *((_WORD *)v70 + v30) += 8;
      *((_WORD *)v68 + v30) += 8;
    }
    if ( (uint8_t)byte_17FD6E <= (int16_t)v78 )
    {
      *((_WORD *)v70 + v30) += 64;
      *((_WORD *)v68 + v30) += 64;
    }
    if ( (uint8_t)byte_17FD8C <= (int16_t)v78 )
    {
      ++*((_BYTE *)v70 + 2 * v30 + 1);
      ++*((_BYTE *)v68 + 2 * v30 + 1);
    }
    v35 = 2 * v30;
    v36 = 28 * (int16_t)v69[v35 / 2];
    LOWORD(v24) = *(_WORD *)((char *)v70 + v35);
    v81 = v24;
    LOWORD(v24) = *(int16_t *)((char *)word_17F81D + v36);
    v81 &= v24;
    v24 = v81;
    *(_WORD *)((char *)v68 + v35) += 2;
    *(_WORD *)((char *)v70 + v35) = v24;
    LOWORD(v24) = *(_WORD *)((char *)v68 + v35);
    LOWORD(v36) = *(int16_t *)((char *)word_17F81D + v36);
    v81 = v36 & v24;
    *(_WORD *)((char *)v68 + v35) = v36 & v24;
    if ( (*((_BYTE *)v68 + v35) & 2) == 0 )
      *((_WORD *)v68 + v30) = 0;
    ++v30;
  }
  if ( (uint8_t)difficulty_199CB0 >= 2u )
  {
    if ( (_WORD)v79 == 1 )
    {
      if ( (word_17F81D[14 * v69[0]] & 4) != 0 )
      {
        *a3 = v69[0];
        *a4 = v71[0] & 0x7FFD;
      }
      else
      {
        *a3 = 0;
      }
      *a6 = v69[0];
      *a7 = v70[0] & 0x7FF9;
      if ( (word_17F81D[14 * v69[0]] & 2) == 0 )
      {
        v42 = a9;
        goto LABEL_62;
      }
      *a9 = v69[0];
      v43 = v68[0];
    }
    else
    {
      v74 = 0;
      v44 = sub_56A78_131(v67);   /* 1.50 61034: not hooked;  wave 182: result was dropped */
      v45 = v44;
      for ( m = 0; (int16_t)v79 > v74 && (int16_t)v69[m] != v45; ++m )
        ++v74;
      v47 = v74;
      if ( (int16_t)v74 < (int16_t)v79 )
      {
        *a3 = v69[(int16_t)v74];
        *a4 = *((_WORD *)v71 + v47) & 0x7FFD;
      }
      else
      {
        *a3 = 0;
      }
      if ( (int16_t)(v79 - 1) >= 0 )
      {
        if ( (_WORD)v79 == 1 )
        {
          v85 = v79 - 1;
        }
        else
        {
          v75 = 0;
          v85 = 0;
          v74 = 0;
          v48 = 0;
          while ( (int16_t)v79 > v74 )
          {
            if ( v69[v48] )
            {
              v49 = CalcWeaponDamage_6EE8E(v67, v69[v48], 1, 1, 1u, 0);
              if ( (word_17F815[14 * (int16_t)v69[v48]] & 0x100) != 0 )
                v50 = word_17F819[14 * (int16_t)v69[v48]];
              else
                v50 = word_17F819[14 * (int16_t)v69[v48]] - (int16_t)v82;
              v51 = 10 * v50 / v49;
              if ( (word_17F815[14 * (int16_t)v69[v48]] & 0x20) != 0 )   /* 1.50 061123: sub_1E124A, word 23D0FC % more */
                v51 = g_orion150 ? v51 + v51 * *(uint16_t *)Hook150_Eseg(0x23D0FC) / 100 : 3 * v51 / 2;
              if ( (word_17F815[14 * (int16_t)v69[v48]] & 4) != 0 )
                v51 = (5 * v51 - (__CFSHL__((5 * v51) >> 31, 2) + 4 * ((5 * v51) >> 31))) >> 2;
              if ( (word_17F815[14 * (int16_t)v69[v48]] & 0x400) != 0 )
                v51 = (5 * v51 - (__CFSHL__((5 * v51) >> 31, 2) + 4 * ((5 * v51) >> 31))) >> 2;
              if ( (word_17F815[14 * (int16_t)v69[v48]] & 0x200) != 0 )
                v51 *= 2;
              if ( (word_17F815[14 * (int16_t)v69[v48]] & 0x10) != 0 && players_197F98[v67].unknown495[23] == 1 )
                v51 *= 2;
              if ( v51 > v75 )
              {
                v75 = v51;
                v85 = v74;
              }
            }
            ++v74;
            ++v48;
          }
        }
        v52 = (int16_t)v85;
        *a6 = v69[(int16_t)v85];
        *a7 = *((_WORD *)v70 + v52) & 0x7FF9;
      }
      else
      {
        *a6 = 0;
      }
      if ( (int16_t)(v79 - 1) < 0 )
      {
        v42 = a6;
        goto LABEL_62;
      }
      if ( (_WORD)v79 == 1 && !g_orion150 )   /* 1.50 611F8: jmp */
      {
        v84 = v79 - 1;
      }
      else
      {
        v73 = g_orion150 ? -1 : 0;   /* 1.50 61205: -1 */
        v84 = 0;
        v74 = 0;
        v53 = 0;
        while ( (int16_t)v79 > v74 )
        {
          if ( v69[v53] && (!g_orion150 || (word_17F81D[14 * (int16_t)v69[v53]] & 2)) )   /* 1.50 061224: sub_1E3E42 */
          {
            v54 = CalcWeaponDamage_6EE8E(v67, v69[v53], 1, 1, 1u, 2);
            if ( (word_17F815[14 * (int16_t)v69[v53]] & 0x100) != 0 )
              v55 = 3 * word_17F819[14 * (int16_t)v69[v53]] / 2;
            else
              v55 = 3 * word_17F819[14 * (int16_t)v69[v53]] / 2 - (int16_t)v82;
            v56 = 10 * v55 / v54;
            if ( (word_17F815[14 * (int16_t)v69[v53]] & 0x20) != 0 )   /* 1.50 061296: sub_1E124A */
              v56 = g_orion150 ? v56 + v56 * *(uint16_t *)Hook150_Eseg(0x23D0FC) / 100 : 3 * v56 / 2;
            if ( (word_17F815[14 * (int16_t)v69[v53]] & 4) != 0 )
              v56 = (5 * v56 - (__CFSHL__((5 * v56) >> 31, 2) + 4 * ((5 * v56) >> 31))) >> 2;
            if ( (word_17F815[14 * (int16_t)v69[v53]] & 0x400) != 0 )
              v56 = (5 * v56 - (__CFSHL__((5 * v56) >> 31, 2) + 4 * ((5 * v56) >> 31))) >> 2;
            if ( (word_17F815[14 * (int16_t)v69[v53]] & 0x200) != 0 )
              v56 *= 2;
            if ( g_orion150 && (word_17F815[14 * (int16_t)v69[v53]] & 0x10) != 0
              && players_197F98[v67].unknown495[23] == 1 )   /* 1.50 0612EB: sub_1E3E05 */
              v56 *= 2;
            if ( v56 > v73 )
            {
              v73 = v56;
              v84 = v74;
            }
          }
          ++v74;
          ++v53;
        }
      }
      if ( g_orion150 && v73 < 0 )   /* 1.50 061315: sub_1E3E62 - nothing found */
      {
        *a9 = 0;
        goto LABEL_126;
      }
      v57 = (int16_t)v84;
      *a9 = v69[(int16_t)v84];
      v43 = *((_WORD *)v68 + v57);
    }
    *a10 = v43 & 0x7FFB;
  }
  else
  {
    v37 = (int16_t)v79 - 1;
    for ( n = v37; (word_17F81D[14 * (int16_t)v69[n]] & 4) == 0 && n >= 0; --n )
      --v37;
    if ( v37 >= 0 )
    {
      *a3 = v69[v37];
      *a4 = 4;
    }
    else
    {
      *a3 = 0;
      *a4 = 0;
    }
    v39 = (int16_t)v79;
    *a6 = v69[(int16_t)v79 - 1];   /* word [v68 + 24h + 2 * (v79 + 1)] is past v68 (28h B): v69 follows it in the frame */
    v40 = v39 - 1;
    *a7 = 0;
    for ( ii = v40; (word_17F81D[14 * (int16_t)v69[ii]] & 2) == 0 && ii >= 0; --ii )
      --v40;
    if ( v40 < 0 )
    {
      *a9 = 0;
      v42 = a10;
LABEL_62:
      *v42 = 0;
      goto LABEL_126;
    }
    *a9 = v69[v40];
    *a10 = 2;
  }
LABEL_126:
  *a8 = 1;
  *a11 = 1;
  *a5 = 1;
  v83 = 0;
  v58 = 20 - sub_5F8D1(v67, 18);
  v59 = 8;
  v60 = v66 * v58;
  while ( v59 < 512 )
  {
    if ( (v59 & *a4) != 0 )
      ++v83;
    v59 *= 2;
  }
  v61 = 8;
  v62 = 0;
  while ( v61 < 512 )
  {
    if ( (v61 & *a7) != 0 )
      ++v62;
    v61 *= 2;
  }
  v63 = 8;
  v64 = 0;
  while ( v63 < 512 )
  {
    v72 = *a10;
    if ( (v63 & v72) != 0 )
      ++v64;
    v63 *= 2;
  }
  v65 = 20 * (int16_t)v83;
  v72 = v60 + v65;
  if ( (int)Random_1247A0(0x64u) < v72 )
  {
    if ( (int)Random_1247A0(0x64u) >= v60 / 2 + v65 )
      *a5 = 2;
    else
      *a5 = 16;
  }
  if ( (int)Random_1247A0(0x64u) < v60 / 2 + 20 * v62 )
    *a8 = 2;
  result = Random_1247A0(0x64u);
  if ( result < ((int)(v60 - (__CFSHL__((uint64_t)v60 >> 32, 2) + 4 * ((uint64_t)v60 >> 32))) >> 2)
              + 20 * v64 )
  {
    result = (signed int)a11;
    *a11 = 2;
  }
  return result;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F815: using guessed type int16_t word_17F815[];
// 17F819: using guessed type int16_t word_17F819[];
// 17F81D: using guessed type int16_t word_17F81D[];
// 17FD41: using guessed type char byte_17FD41;
// 17FD50: using guessed type char byte_17FD50;
// 17FD5F: using guessed type char byte_17FD5F;
// 17FD6E: using guessed type char byte_17FD6E;
// 17FD7D: using guessed type char byte_17FD7D;
// 17FD8C: using guessed type char byte_17FD8C;
// 17FE00: using guessed type int16_t word_17FE00[];
// 17FEEE: using guessed type char byte_17FEEE;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (0006147F) --------------------------------------------------------
int sub_6147F( int a1, int a2, int16_t *a3, int a4, int a5)
{
  a4 = (int16_t)a4;   /* ecx spilled to var_30 (word ptr): read as a word */
  /* wave 183: rewritten from asm 6147F-61680; ebp-18/-20/-10 are 3-word arrays (movsd+movsw),
     the result (CalcWeaponDamage_6EE8E * used) is subtracted by sub_616A5 */
  int16_t w18[3] = { 0, 0, 0 };
  int16_t w20[3] = { 0, 0, 0 };
  int16_t w10[3] = { 0, 0, 0 };
  int16_t left;
  int used = 0;
  uint8_t *slot;

  a1 = (int16_t)a1;
  a5 = (int16_t)a5;
  sub_60B59(a1, *(uint8_t *)(a2 + 16), (_WORD *)&w18[0], &w20[0], (_WORD *)&w10[0],
            (_WORD *)&w18[1], (int16_t *)&w20[1], (_WORD *)&w10[1], &w18[2], &w20[2], &w10[2]);
  *(uint8_t *)&w20[0] |= 4;   /* 614E5 or byte ptr [ebp+var_20], 4 */
  *(uint8_t *)&w20[2] |= 2;   /* 614E9 or byte ptr [ebp+var_1C], 2 */
  left = (int16_t)(a4 / CalcWeaponDamage_6EE8E(a1, w18[a5], 1, w10[a5], 0, w20[a5]));
  if ( left <= 0 || *a3 >= 8 || !w18[a5] )
    return 0;   /* loc_608A7 xor eax, eax */
  slot = (uint8_t *)a2 + 8 * *a3;
  *(int16_t *)(slot + 28) = w18[a5];
  slot[32] = (uint8_t)w10[a5];
  *(int16_t *)(slot + 33) = w20[a5];
  for ( ;; )
  {
    slot = (uint8_t *)a2 + 8 * *a3;
    slot[35] = 0;   /* loc_61581 */
    if ( left <= 99 || *a3 >= 8 )   /* loc_61591 */
      break;
    slot[30] = 99;
    slot[31] = 99;
    left -= 99;
    ++*a3;
    used += 99;
    if ( *a3 >= 8 )
      break;
    slot = (uint8_t *)a2 + 8 * *a3;
    *(int16_t *)(slot + 28) = w18[a5];
    slot[32] = (uint8_t)w10[a5];
    *(int16_t *)(slot + 33) = w20[a5];
  }
  if ( *a3 < 8 )   /* loc_61625 */
  {
    slot = (uint8_t *)a2 + 8 * *a3;
    slot[30] = (uint8_t)left;
    slot[31] = (uint8_t)left;
    used += left;
  }
  ++*a3;   /* loc_61652 */
  return CalcWeaponDamage_6EE8E(a1, w18[a5], 1, w10[a5], 0, w20[a5]) * used;
}


//----- (000616A5) --------------------------------------------------------
int16_t sub_616A5( int a1, int a2, int a3)
{
  int v3; // edx
  int v4; // eax (wave 183: result of sub_5FA87)
  uint8_t v5; // al
  char v6; // al
  int v7 = 0; // edi
  int16_t v8; // si
  int16_t v9; // ax
  int16_t v10; // di
  char v11; // bl
  int16_t v12; // ax
  int v13; // eax
  int v14; // eax
  int v15; // esi
  int v16; // ebx
  uint16_t v17; // cx
  int16_t v18; // ax
  int v19; // eax
  int v20; // esi
  int v21; // eax
  int v22; // esi
  int v23; // eax
  int v24; // esi
  int16_t v25; // ax
  int v26; // eax
  int v27; // esi
  int16_t v28; // ax
  int v29; // eax
  int16_t result; // ax
  int v31; // eax
  int v32; // eax
  int v33; // esi
  int16_t j; // dx
  uint16_t v35; // cx
  int16_t v36; // ax
  int v37; // eax
  int v38; // esi
  int v39; // eax
  int v40; // esi
  int16_t v41; // ax
  int v42; // eax
  int v43; // esi
  int16_t v44; // ax
  int v45; // eax
  int v46; // eax
  int v47; // esi
  int16_t i; // dx
  uint16_t v49; // cx
  int16_t v50; // ax
  int v51; // eax
  int v52; // esi
  int v53; // eax
  int v54; // esi
  int16_t v55; // ax
  int v56; // eax
  int v57; // esi
  int16_t v58; // ax
  int v59; // eax
  int v60; // eax
  int v61; // esi
  int16_t m; // dx
  uint16_t v63; // cx
  int16_t v64; // ax
  int v65; // eax
  int v66; // esi
  int v67; // eax
  int v68; // esi
  int16_t v69; // ax
  int v70; // eax
  int v71; // esi
  int16_t v72; // ax
  int v73; // eax
  int v74; // eax
  int v75; // esi
  int16_t ii; // dx
  uint16_t v77; // cx
  int16_t v78; // ax
  int v79; // eax
  int v80; // esi
  int v81; // eax
  int v82; // esi
  int16_t v83; // ax
  int v84; // eax
  int v85; // esi
  int16_t v86; // ax
  int v87; // eax
  int v88; // esi
  int16_t v89; // ax
  int v90; // eax
  int v91; // eax
  int v92; // esi
  int v93; // eax
  int v94; // esi
  int16_t n; // dx
  uint16_t v96; // cx
  int16_t v97; // ax
  int v98; // eax
  int v99; // esi
  int16_t v100; // ax
  int v101; // eax
  int v102; // esi
  int16_t v103; // ax
  int v104; // eax
  int v105; // eax
  int v106; // esi
  int16_t k; // ax
  int v108; // ebx
  uint16_t v109; // cx
  int16_t v110; // ax
  int v111; // eax
  int v112; // esi
  int v113; // eax
  int v114; // esi
  int v115; // eax
  int v116; // esi
  int16_t v117; // ax
  int v118; // eax
  int v119; // esi
  int16_t v120; // ax
  char v124[16]; // [esp+Ch] [ebp-20h] BYREF
  int v125; // [esp+1Ch] [ebp-10h]
  int v126; // [esp+20h] [ebp-Ch]
  int v127; // [esp+24h] [ebp-8h]
  int v128; // [esp+28h] [ebp-4h] BYREF

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  v4 = sub_5FA87(a1);
  v127 = v4;
  if ( a3 == 5 && players_197F98[v3].techs[174] == 3 && (int)Random_1247A0(4u) < 4 )
    v127 = 6;
  if ( players_197F98[a1].techs[30] == 3 && a3 > 3 && (int)Random_1247A0(4u) < 4 )
    v127 = 6;
  MemClear_127776((_BYTE *)a2, 0x63u);
  if ( a3 == 5 )
    *(_BYTE *)(a2 + 92) = 43;
  else
    *(_BYTE *)(a2 + 92) = 8 * a3 + Random_1247A0(8u) - 1;
  if ( a3 == 5 && !g_orion150 )   /* 1.50 61760: nop - the name generator for the base too */
    strcpy((char *)a2, (char *)off_1800EE);
  else
    GetShipName_6C897(players_197F98[a1].picture, a3, *(char *)(a2 + 92) % 8, (char *)a2);
  if ( (_WORD)v127 == 7 )
  {
    LoadKenText_58F1E(84, v124, 15);
    strcpy((char *)a2, v124);
  }
  *(_WORD *)(a2 + 16) = (uint8_t)a3;
  *(_BYTE *)(a2 + 18) = GetBestShield_5679E(a1);
  v5 = GetBestDrive_56726(a1);
  *(_BYTE *)(a2 + 19) = v5;
  *(_BYTE *)(a2 + 20) = GetDriveSpeed_575D6(a1, v5);
  *(_BYTE *)(a2 + 21) = GetBestComputer_5680D(a1);
  v6 = GetBestArmor_5685F(a1);
  *(_BYTE *)(a2 + 22) = v6;
  LOWORD(v7) = word_180020[18 * a3];
  if ( g_orion150 )   /* 1.50 061836: sub_1E0994 */
    byte_19B9B8 = 0;
  if ( players_197F98[a1].techs[25] == 3 )
  {
    if ( g_orion150 )   /* 1.50 061843: sub_1E09F4 - minus word table 17EFA4 by size */
      v7 = word_180020[18 * a3] - *(int16_t *)(dseg + 0x6FA4 + 2 * *(uint8_t *)(a2 + 16));
    else
      v7 = (int16_t)v7 + (int16_t)v7 / 2;
    SetBit_127712(a2 + 23, 4u);
  }
  if ( g_orion150 && players_197F98[a1].techs[89] == 3 )   /* 1.50 06185E: sub_1E09B0 */
    v7 += word_180020[18 * a3] * (*(uint16_t *)Hook150_Eseg(0x23D0FA) + 100) / 100 - word_180020[18 * a3];
  v125 = a1;
  v8 = 0;
  v9 = sub_6E38E(*(uint8_t *)(a2 + 18), *(uint8_t *)(a2 + 16), a1);
  v128 = 0;
  v10 = v7 - v9;
  switch ( (int16_t)v127 )
  {
    case 0:
      goto LABEL_22;
    case 1:
      v45 = word_181340[12 * a3];
      if ( v45 != -1 )
        v8 = v10 * v45 / 100 - sub_600BF(v125, a2, v10 * v45 / 100, (int16_t *)&v128);
      v46 = word_181346[12 * a3];
      if ( v46 != -1 )
      {
        v47 = v10 * v46 / 100 + v8;
        for ( i = 0; players_197F98[i].eliminated; ++i )
          ;
        v49 = sub_5F8D1(i, 26);
        if ( v49 < (uint16_t)sub_5F8D1(i, 21) )
          v50 = sub_5FE14((int)&unk_18120C, 19, a1, a2, (int16_t)v47, (int16_t *)&v128);
        else
          v50 = sub_5FE14((int)&unk_181258, 19, a1, a2, (int16_t)v47, (int16_t *)&v128);
        v8 = v47 - v50;
      }
      v51 = word_18134C[12 * a3];
      if ( v51 != -1 )
      {
        v52 = v10 * v51 / 100 + v8;
        v8 = v52 - sub_601AC(a1, a2, (int16_t *)&v128, v52);
      }
      v53 = word_181350[12 * a3];
      if ( v53 != -1 )
      {
        v54 = v10 * v53 / 100 + v8;
        v55 = sub_6147F(a1, a2, (int16_t *)&v128, v54, 2);
        v8 = v54 - v55;
      }
      v56 = word_181352[12 * a3];
      if ( v56 != -1 )
      {
        v57 = (v10 * v56 + 50) / 100 + v8;
        v58 = sub_6147F(a1, a2, (int16_t *)&v128, v57, 1);
        v8 = v57 - v58;
      }
      v29 = word_181356[12 * a3];
      goto LABEL_41;
    case 2:
      v31 = word_1813D0[12 * a3];
      if ( v31 != -1 )
        v8 = v10 * v31 / 100 - sub_600BF(v125, a2, v10 * v31 / 100, (int16_t *)&v128);
      v32 = word_1813D6[12 * a3];
      if ( v32 != -1 )
      {
        v33 = v10 * v32 / 100 + v8;
        for ( j = 0; players_197F98[j].eliminated; ++j )
          ;
        v35 = sub_5F8D1(j, 26);
        if ( v35 < (uint16_t)sub_5F8D1(j, 21) )
          v36 = sub_5FE14((int)&unk_18120C, 19, a1, a2, (int16_t)v33, (int16_t *)&v128);
        else
          v36 = sub_5FE14((int)&unk_181258, 19, a1, a2, (int16_t)v33, (int16_t *)&v128);
        v8 = v33 - v36;
      }
      v37 = word_1813DE[12 * a3];
      if ( v37 != -1 )
      {
        v38 = v10 * v37 / 100 + v8;
        v8 = v38 - sub_60779(a1, a2, (int16_t *)&v128, v38, 5u);
      }
      v39 = word_1813E0[12 * a3];
      if ( v39 != -1 )
      {
        v40 = v10 * v39 / 100 + v8;
        v41 = sub_6147F(a1, a2, (int16_t *)&v128, v40, 2);
        v8 = v40 - v41;
      }
      v42 = word_1813E2[12 * a3];
      if ( v42 != -1 )
      {
        v43 = (v10 * v42 + 50) / 100 + v8;
        v44 = sub_6147F(a1, a2, (int16_t *)&v128, v43, 1);
        v8 = v43 - v44;
      }
      v29 = word_1813E6[12 * a3];
      goto LABEL_41;
    case 3:
      v104 = word_181460[12 * a3];
      if ( v104 != -1 )
        v8 = v10 * v104 / 100 - sub_600BF(v125, a2, v10 * v104 / 100, (int16_t *)&v128);
      v105 = word_181466[12 * a3];
      if ( v105 != -1 )
      {
        v106 = v10 * v105 / 100 + v8;
        for ( k = 0; ; ++k )
        {
          v108 = k;
          if ( !players_197F98[k].eliminated )
            break;
        }
        v109 = sub_5F8D1(k, 26);
        if ( v109 < (uint16_t)sub_5F8D1(v108, 21) )
          v110 = sub_5FE14((int)&unk_18120C, 19, a1, a2, (int16_t)v106, (int16_t *)&v128);
        else
          v110 = sub_5FE14((int)&unk_181258, 19, a1, a2, (int16_t)v106, (int16_t *)&v128);
        v8 = v106 - v110;
      }
      v111 = word_181464[12 * a3];
      if ( v111 != -1 )
      {
        v112 = v10 * v111 / 100 + v8;
        v8 = v112 - sub_5FE14((int)&unk_1811C0, 2, a1, a2, (int16_t)v112, (int16_t *)&v128);
      }
      v113 = word_18146E[12 * a3];
      if ( v113 != -1 )
      {
        v114 = v10 * v113 / 100 + v8;
        v8 = v114 - sub_60779(a1, a2, (int16_t *)&v128, v114, 0xAu);
      }
      v115 = word_181472[12 * a3];
      if ( v115 != -1 )
      {
        v116 = (v10 * v115 + 50) / 100 + v8;
        v117 = sub_6147F(a1, a2, (int16_t *)&v128, v116, 1);
        v8 = v116 - v117;
      }
      v118 = word_181474[12 * a3];
      if ( v118 != -1 )
      {
        v119 = (v10 * v118 + 50) / 100 + v8;
        v120 = sub_6147F(a1, a2, (int16_t *)&v128, v119, 0);
        v8 = v119 - v120;
      }
      v29 = word_181476[12 * a3];
      goto LABEL_41;
    case 4:
      v59 = word_1814F0[12 * a3];
      if ( v59 != -1 )
        v8 = v10 * v59 / 100 - sub_600BF(v125, a2, v10 * v59 / 100, (int16_t *)&v128);
      v60 = word_1814F6[12 * a3];
      if ( v60 != -1 )
      {
        v61 = v10 * v60 / 100 + v8;
        for ( m = 0; players_197F98[m].eliminated; ++m )
          ;
        v63 = sub_5F8D1(m, 26);
        if ( v63 < (uint16_t)sub_5F8D1(m, 21) )
          v64 = sub_5FE14((int)&unk_18120C, 19, a1, a2, (int16_t)v61, (int16_t *)&v128);
        else
          v64 = sub_5FE14((int)&unk_181258, 19, a1, a2, (int16_t)v61, (int16_t *)&v128);
        v8 = v61 - v64;
      }
      v65 = word_1814FC[12 * a3];
      if ( v65 != -1 )
      {
        v66 = v10 * v65 / 100 + v8;
        v8 = v66 - sub_601AC(a1, a2, (int16_t *)&v128, v66);
      }
      v67 = word_181502[12 * a3];
      if ( v67 != -1 )
      {
        v68 = (v10 * v67 + 50) / 100 + v8;
        v69 = sub_6147F(a1, a2, (int16_t *)&v128, v68, 1);
        v8 = v68 - v69;
      }
      v70 = word_181504[12 * a3];
      if ( v70 != -1 )
      {
        v71 = (v10 * v70 + 50) / 100 + v8;
        v72 = sub_6147F(a1, a2, (int16_t *)&v128, v71, 0);
        v8 = v71 - v72;
      }
      v29 = word_181506[12 * a3];
      goto LABEL_41;
    case 5:
      v90 = word_181580[12 * a3];
      if ( v90 != -1 )
        v8 = v10 * v90 / 100 - sub_600BF(v125, a2, v10 * v90 / 100, (int16_t *)&v128);
      v91 = word_18158A[12 * a3];
      if ( v91 != -1 )
      {
        v92 = v10 * v91 / 100 + v8;
        v8 = v92 - sub_5FE14((int)word_1811DC, 12, a1, a2, (int16_t)v92, (int16_t *)&v128);
      }
      v93 = word_181586[12 * a3];
      if ( v93 != -1 )
      {
        v94 = v10 * v93 / 100 + v8;
        for ( n = 0; players_197F98[n].eliminated; ++n )
          ;
        v96 = sub_5F8D1(n, 26);
        if ( v96 < (uint16_t)sub_5F8D1(n, 21) )
          v97 = sub_5FE14((int)&unk_18120C, 19, a1, a2, (int16_t)v94, (int16_t *)&v128);
        else
          v97 = sub_5FE14((int)&unk_181258, 19, a1, a2, (int16_t)v94, (int16_t *)&v128);
        v8 = v94 - v97;
      }
      v98 = word_181590[12 * a3];
      if ( v98 != -1 )
      {
        v99 = v10 * v98 / 100 + v8;
        v100 = sub_6147F(a1, a2, (int16_t *)&v128, v99, 2);
        v8 = v99 - v100;
      }
      v101 = word_181592[12 * a3];
      if ( v101 != -1 )
      {
        v102 = (v10 * v101 + 50) / 100 + v8;
        v103 = sub_6147F(a1, a2, (int16_t *)&v128, v102, 1);
        v8 = v102 - v103;
      }
      v29 = word_181596[12 * a3];
      goto LABEL_41;
    case 6:
      v73 = word_181610[12 * a3];
      if ( v73 != -1 )
        v8 = v10 * v73 / 100 - sub_600BF(v125, a2, v10 * v73 / 100, (int16_t *)&v128);
      v74 = word_181616[12 * a3];
      if ( v74 != -1 )
      {
        v75 = v10 * v74 / 100 + v8;
        for ( ii = 0; players_197F98[ii].eliminated; ++ii )
          ;
        v77 = sub_5F8D1(ii, 26);
        if ( v77 < (uint16_t)sub_5F8D1(ii, 21) )
          v78 = sub_5FE14((int)&unk_18120C, 19, a1, a2, (int16_t)v75, (int16_t *)&v128);
        else
          v78 = sub_5FE14((int)&unk_181258, 19, a1, a2, (int16_t)v75, (int16_t *)&v128);
        v8 = v75 - v78;
      }
      v79 = word_181618[12 * a3];
      if ( v79 != -1 )
      {
        v80 = v10 * v79 / 100 + v8;
        v8 = v80 - sub_5FE14((int)&off_1811C8, 5, a1, a2, (int16_t)v80, (int16_t *)&v128);
      }
      v81 = word_181622[12 * a3];
      if ( v81 != -1 )
      {
        v82 = (v10 * v81 + 50) / 100 + v8;
        v83 = sub_6147F(a1, a2, (int16_t *)&v128, v82, 1);
        v8 = v82 - v83;
      }
      v84 = word_181620[12 * a3];
      if ( v84 != -1 )
      {
        v85 = v10 * v84 / 100 + v8;
        v86 = sub_6147F(a1, a2, (int16_t *)&v128, v85, 2);
        v8 = v85 - v86;
      }
      v87 = word_181624[12 * a3];
      if ( v87 != -1 )
      {
        v88 = (v10 * v87 + 50) / 100 + v8;
        v89 = sub_6147F(a1, a2, (int16_t *)&v128, v88, 0);
        v8 = v88 - v89;
      }
      v29 = word_181626[12 * a3];
      goto LABEL_41;
    case 7:
      if ( players_197F98[v125].techs[63] == 3 )
      {
        SetBit_127712(a2 + 23, 0xBu);
        v11 = sub_6F11C(63);
        v12 = CountKnownTechPrereqs_6D048(v125, 63);   /* wave 182: result was dropped */
        v10 -= sub_6E60E(Hook150_1E0A09(a2), v12, v11);   /* 1.50 618E8 */
      }
LABEL_22:
      v13 = word_1812B0[12 * a3];
      if ( v13 != -1 )
        v8 = v10 * v13 / 100 - sub_600BF(a1, a2, v10 * v13 / 100, (int16_t *)&v128);
      v14 = word_1812B6[12 * a3];
      if ( v14 != -1 )
      {
        v126 = 0;
        v15 = v10 * v14 / 100 + v8;
        while ( 1 )
        {
          v16 = (int16_t)v126;
          if ( !players_197F98[(int16_t)v126].eliminated )
            break;
          ++v126;
        }
        v17 = sub_5F8D1((int16_t)v126, 26);
        if ( v17 < (uint16_t)sub_5F8D1(v16, 21) )
          v18 = sub_5FE14((int)&unk_18120C, 19, a1, a2, (int16_t)v15, (int16_t *)&v128);
        else
          v18 = sub_5FE14((int)&unk_181258, 19, a1, a2, (int16_t)v15, (int16_t *)&v128);
        v8 = v15 - v18;
      }
      v19 = word_1812B2[12 * a3];
      if ( v19 != -1 )
      {
        v20 = v10 * v19 / 100 + v8;
        v8 = v20 - sub_5FE14((int)&unk_1811A4, 7, a1, a2, (int16_t)v20, (int16_t *)&v128);
      }
      v21 = word_1812BE[12 * a3];
      if ( v21 != -1 )
      {
        v22 = v10 * v21 / 100 + v8;
        v8 = v22 - sub_60779(a1, a2, (int16_t *)&v128, v22, 2u);
      }
      v23 = word_1812C0[12 * a3];
      if ( v23 != -1 )
      {
        v24 = v10 * v23 / 100 + v8;
        v25 = sub_6147F(a1, a2, (int16_t *)&v128, v24, 2);
        v8 = v24 - v25;
      }
      v26 = word_1812C2[12 * a3];
      if ( v26 != -1 )
      {
        v27 = (v10 * v26 + 50) / 100 + v8;
        v28 = sub_6147F(a1, a2, (int16_t *)&v128, v27, 1);
        v8 = v27 - v28;
      }
      v29 = word_1812C6[12 * a3];
LABEL_41:
      if ( v29 != -1 )
        sub_60A5D(a1, a2, (int16_t *)&v128, (int16_t)(v10 * v29 / 100 + v8));
      break;
    default:
      break;
  }
  *(_BYTE *)(a2 + 96) = byte_17FE90[46 * *(uint8_t *)(a2 + 19) + *(uint8_t *)(a2 + 16)];
  *(_BYTE *)(a2 + 93) = a1;
  *(_WORD *)(a2 + 94) = Hook150_1E01B0(a1, a2);   /* 1.50 061B36 */
  result = stardate_192FD8;
  *(_WORD *)(a2 + 97) = stardate_192FD8;
  if ( g_orion150 )   /* 1.50 061B48: sub_1E097B - byte 1E0969 */
    *(_BYTE *)(a2 + 96) = *Hook150_Ecode(0x1E0969);
  return result;
}
// 17F0ED: using guessed type int16_t word_17F0ED;
// 180020: using guessed type int16_t word_180020[];
// 1800EE: using guessed type _UNKNOWN *off_1800EE;
// 1811C8: using guessed type _UNKNOWN *off_1811C8;
// 1811DC: using guessed type int16_t word_1811DC[];
// 1812B0: using guessed type int16_t word_1812B0[];
// 1812B2: using guessed type int16_t word_1812B2[];
// 1812B6: using guessed type int16_t word_1812B6[];
// 1812BE: using guessed type int16_t word_1812BE[];
// 1812C0: using guessed type int16_t word_1812C0[];
// 1812C2: using guessed type int16_t word_1812C2[];
// 1812C6: using guessed type int16_t word_1812C6[61];
// 181340: using guessed type int16_t word_181340[];
// 181346: using guessed type int16_t word_181346[];
// 18134C: using guessed type int16_t word_18134C[];
// 181350: using guessed type int16_t word_181350[];
// 181352: using guessed type int16_t word_181352[];
// 181356: using guessed type int16_t word_181356[61];
// 1813D0: using guessed type int16_t word_1813D0[];
// 1813D6: using guessed type int16_t word_1813D6[];
// 1813DE: using guessed type int16_t word_1813DE[];
// 1813E0: using guessed type int16_t word_1813E0[];
// 1813E2: using guessed type int16_t word_1813E2[];
// 1813E6: using guessed type int16_t word_1813E6[61];
// 181460: using guessed type int16_t word_181460[];
// 181464: using guessed type int16_t word_181464[];
// 181466: using guessed type int16_t word_181466[];
// 18146E: using guessed type int16_t word_18146E[];
// 181472: using guessed type int16_t word_181472[];
// 181474: using guessed type int16_t word_181474[];
// 181476: using guessed type int16_t word_181476[61];
// 1814F0: using guessed type int16_t word_1814F0[];
// 1814F6: using guessed type int16_t word_1814F6[];
// 1814FC: using guessed type int16_t word_1814FC[];
// 181502: using guessed type int16_t word_181502[];
// 181504: using guessed type int16_t word_181504[];
// 181506: using guessed type int16_t word_181506[61];
// 181580: using guessed type int16_t word_181580[];
// 181586: using guessed type int16_t word_181586[];
// 18158A: using guessed type int16_t word_18158A[];
// 181590: using guessed type int16_t word_181590[];
// 181592: using guessed type int16_t word_181592[];
// 181596: using guessed type int16_t word_181596[61];
// 181610: using guessed type int16_t word_181610[];
// 181616: using guessed type int16_t word_181616[];
// 181618: using guessed type int16_t word_181618[];
// 181620: using guessed type int16_t word_181620[];
// 181622: using guessed type int16_t word_181622[];
// 181624: using guessed type int16_t word_181624[];
// 181626: using guessed type int16_t word_181626[135];
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;


