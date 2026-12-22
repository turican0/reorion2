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
  result = computerTypes_17FDEC[(int16_t)GetBestComputer_5680D(a1)].strength;
  if ( a1 < 8 )
    result += (int8_t)players_197F98[v2].traits[7];
  return result;
}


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
    v3 = computerTypes_17FDEC[(int16_t)GetBestComputer_5680D(a2)].strength;
    if ( a2 < 8 )
      v3 += (int8_t)players_197F98[a2].traits[7];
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
      v8 = v24 + 5;
      LOWORD(v31) = 0;
      LOWORD(v9) = shipSizes_18001E[v8].unknown16;
      LOWORD(v10) = shipSizes_18001E[v8].unknown18;
      LOWORD(v27) = v9;
    }
    else
    {
      v11 = v24 + 5;
      v12 = shipSizes_18001E[v11].unknown2;
      WORD2(v12) = shipSizes_18001E[v11].unknown2;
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
    v14 = weaponTypes_17F803[v28].unknown22 - v13;
    if ( v14 < 0 )
      v14 = 0;
    v15 = v14 * (int16_t)v27 * v30 / 100;
    v16 = 3 * weaponTypes_17F803[v28].unknown22 / 2 - v13;
    if ( v16 < 0 )
      v16 = 0;
    v17 = v30 * (int16_t)v31 * v16 / 100 + v15;
    v18 = weaponTypes_17F803[v26].unknown22 - v13;
    if ( v18 < 0 )
      v18 = 0;
    v2 = (int16_t)v10 * v18 + v17;
    if ( !byte_199CB4 )
    {
      v19 = shipSizes_18001E[v24 + 5].unknown8;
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


//----- (0005EE27) --------------------------------------------------------
unsigned int sub_5EE27( unsigned int a1, int a2)
{
  int16_t v3; // ax
  unsigned int result; // eax

  v3 = 100;
  if ( (a2 & 2) != 0 )
    v3 = weaponMods_17FD0F[1].unknown8 + 100;
  if ( (a2 & 4) != 0 )
    v3 += weaponMods_17FD0F[2].unknown8;
  if ( (a2 & 0x20) != 0 )
    v3 += weaponMods_17FD0F[5].unknown8;
  if ( (a2 & 0x80u) != 0 )
    v3 += weaponMods_17FD0F[7].unknown8;
  if ( (a2 & 0x100) != 0 )
    v3 += weaponMods_17FD0F[8].unknown8;
  if ( (a2 & 0x200) != 0 )
    v3 += weaponMods_17FD0F[9].unknown8;
  if ( (a2 & 0x400) != 0 )
    v3 += weaponMods_17FD0F[10].unknown8;
  if ( (a2 & 0x800) != 0 )
    v3 += weaponMods_17FD0F[11].unknown8;
  if ( (a2 & 0x1000) != 0 )
    v3 += weaponMods_17FD0F[12].unknown8;
  if ( (a2 & 0x2000) != 0 )
    v3 += weaponMods_17FD0F[13].unknown8;
  if ( (a2 & 0x4000) != 0 )
    v3 += word_17FDE9;
  result = a1 * v3 / 100;
  if ( result > 0xFA00 )
    return 64000;
  return result;
}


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
    LOWORD(a2) = computerTypes_17FDEC[(int16_t)GetBestComputer_5680D(v4->owner)].strength;
    if ( v6 < 8 )
    {
      HIWORD(v7) = HIWORD(players_197F98);
      LOWORD(v7) = (int8_t)players_197F98[v6].traits[7];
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
    v12 = weaponTypes_17F803[v10].unknown22;
LABEL_30:
    v17 = v12 * v11;
    if ( v17 )
    {
      switch ( weaponTypes_17F803[v10].type )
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
        v25 = a1;
        v26 = sub_5F2F6(a1, v23, 100, 129 * v25);
        LOWORD(v26) = v26 - ships_197F9C[v25].structureDamage;
        if ( !byte_199CB4 )
          LOWORD(v26) = v26 - ships_197F9C[v25].armorDamage;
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
      LOWORD(v14) = weaponTypes_17F803[v10].unknown22;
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
    v4 = a1;
    v5 = ships_197F9C[v4].design.size;
    LOWORD(v5) = shipSizes_18001E[v5].unknown26;
    /* PORT (vlna 101): asm dela `call GetBestArmor_5685F / test ax, ax` a o kus dal
       `call GetBestArmor_5685F / ... 15 * ax`. IDA obe navratove hodnoty ZAHODILA a
       nechala neinicializovane `v6`/`v7`; s nimi vychazelo `v20 = 0` a
       volajici `sub_702EA` pak delil nulou (obrazovka FLEETS). */
    v6 = GetBestArmor_5685F(ships_197F9C[v4].owner);
    if ( v6 > 0 )
    {
      v7 = GetBestArmor_5685F(ships_197F9C[v4].owner);
      return (int16_t)v5 + (int16_t)v5 * armorTypes_17F638[v7].strength / 100;
    }
  }
  else
  {
    v9 = sub_58387(a1, a1, a3, a4);
    return CalcShipArmorPoints_58425(a1) + v9;
  }
  return v5;
}


//----- (0005F379) --------------------------------------------------------
_WORD *sub_5F379(int a1, uint16_t *a2)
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
  _WORD *result = 0; // eax
  _DWORD v19[4]; // [esp+0h] [ebp-2Ch]
  _DWORD v20[2]; // [esp+10h] [ebp-1Ch]
  int v21; // [esp+18h] [ebp-14h]
  unsigned int v22; // [esp+1Ch] [ebp-10h]
  uint16_t *v23; // [esp+20h] [ebp-Ch]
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
      v10 = 8 * i + (uint8_t *)&ships_197F9C[(int16_t)a1];
      if ( *(int16_t *)(v10 + 28) > 0 )
      {
        v11 = *(int16_t *)(v10 + 28);
        if ( weaponTypes_17F803[v11].type && weaponTypes_17F803[v11].type != 2 )
          v12 = weaponTypes_17F803[v11].unknown22;
        else
          v12 = weaponTypes_17F803[ships_197F9C[(int16_t)a1].design.weapons[i].type].unknown22 / 2;
        for ( j = 0; j < 4; ++j )
        {
          v24 = ships_197F9C[(int16_t)a1].design.weapons[i].workingCount;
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
    result = &v23[v21];
    if ( v19[v16] <= 0xFA00u )
      *result = v19[k];
    else
      *result = -1536;
  }
  return result;
}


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
  v4 = weaponTypes_17F803[v2].unknown22 - (int16_t)GetPlayerShieldStrength_5F871((int16_t)a2, v3);
  if ( v4 < 0 )
    v4 = 0;
  v4 = 2 * v4 * (int16_t)v3;
  if ( (uint32_t)v4 > 0xFA00 )
    v4 = 0xFA00;
  return v4;
}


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
  v5 = 3 * weaponTypes_17F803[v2].unknown22 / 2 - (int16_t)GetPlayerShieldStrength_5F871((int16_t)a2, Hook150_CodeDw(0x5F5E9, 225) % v3);
  if ( v5 < 0 )
    v5 = 0;
  v5 *= (int16_t)v4;
  if ( (weaponTypes_17F803[v2].unknown18 & 8) != 0 )
    v5 *= 3;
  if ( (uint32_t)v5 > 0xFA00 )
    v5 = 0xFA00;
  return v5;
}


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

  a1 = (int16_t)a1;
  v2 = sub_5699C(a1);
  v3 = GetBestKnownWeapon_56CA2(a1);
  v4 = GetPlayerShieldStrength_5F871((int16_t)a2, a1);   /* 0x5F674 edx = a1 */
  if ( byte_199CB4 == 1 )
    return 120;
  v5 = 0;
  v6 = 0;
  v7 = Hook150_CodeDw(0x5F69F, 10);
  if ( players_197F98[a1].techs[83] == 3 )
  {
    v5 = Hook150_CodeDw(0x5F6AD, 4);
    v7 = 0;
  }
  else if ( players_197F98[a1].techs[31] == 3 )
  {
    v6 = Hook150_CodeDw(0x5F6BD, 6);
    v7 = 0;
  }
  v8 = (int16_t)(4 * ((g_orion150 ? v5 + v6 : 2 * v5) + v7));   /* 1.50 5F6C6: add eax, edi */
  v9 = (int16_t)(4 * (3 * v5 / 2 + v6));
  v10 = weaponTypes_17F803[v2].unknown22 - v4;
  if ( v10 < 0 )
    v10 = 0;
  v11 = (uint32_t)(v10 * v8);
  v10 = weaponTypes_17F803[v3].unknown22 - v4;
  if ( v10 < 0 )
    v10 = 0;
  v11 = (uint16_t)v11 + (uint32_t)(v10 * v9);
  v11 = (v11 & 0xFFFF0000u) | ((uint16_t)v11 >> 1);   /* 0x5F72F shr bx, 1 */
  if ( (uint16_t)v11 > 0xFA00 )
    v11 = 0xFA00;
  return (int)v11;
}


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
    v5 = sub_5F524(v3->owner, a2);   /* wave 182: result was dropped */
    v4 = v5;
  }
  v6 = &colonies_192B18[a1];
  if ( (int8_t)v6->buildings[27] )
  {
    v7 = sub_5F5A3(v6->owner, a2);   /* wave 182: result was dropped */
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
    v9 = sub_5F64C(v8->owner, a2);   /* wave 182: result was dropped */
    v4 += v9;
  }
  if ( (uint16_t)v4 > 0xFA00u )
    return 64000;
  return v4;
}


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
  return sub_5EB72(v3, colonies_192B18[a1].owner, a2);   /* 5F85D mov ebx, ecx */
}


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
    v2 = (int16_t)GetBestShield_5679E(a1);
    LOWORD(v2) = shieldTypes_17F6A1[v2].strength;
    return v2;
  }
}
// 5F8A5: conditional instruction was optimized away because ax.2==8


//----- (0005F8D1) --------------------------------------------------------
/* the best level of the techs of one kind; the original ignores the player and reads player 0 */
int sub_5F8D1(int playerId, int kind)
{
  int best = 0;
  int i;

  (void)playerId;
  for ( i = 0; i < 212; ++i )
  {
    if ( techs_17E079[i].unknown9 == kind && players_197F98[0].techs[i] == 3 )
    {
      int level = techFields_17D904[techs_17E079[i].field].unknown22;

      if ( level > best )
        best = level;
    }
  }
  return best;
}


static int FirstPlayerAlive(void)
{
  int i;

  for ( i = 0; players_197F98[i].eliminated; ++i )
    ;
  return i;
}


//----- (0005F927) --------------------------------------------------------
_BOOL1 sub_5F927()
{
  int playerId = FirstPlayerAlive();

  return sub_5F8D1(playerId, 26) >= sub_5F8D1(playerId, 21);
}


//----- (0005F968) --------------------------------------------------------
static bool KnowsFighters_5F968(const type_player *player)
{
  return player->techs[66] == 3 || player->techs[31] == 3 || player->techs[83] == 3;
}


//----- (0005F9A0) --------------------------------------------------------
static bool sub_5F9A0(const type_player *player)
{
  return player->techs[80] == 3
      || player->techs[60] == 3
      || player->techs[30] == 3
      || player->techs[174] == 3
      || player->techs[140] == 3;
}


//----- (0005F9EA) --------------------------------------------------------
static bool sub_5F9EA(const type_player *player)
{
  int i;

  for ( i = 0; i < 12; ++i )
  {
    int item = designPicks_1811DC[i].item;
    int tech = designPicks_1811DC[i].isWeapon ? weaponTypes_17F803[item].tech : specialDevices_17EEE0[item].tech;

    if ( player->techs[tech] == 3 )
      return true;
  }
  return false;
}


//----- (0005FA87) --------------------------------------------------------
/* the kind of a design: a row of designShares_1812B0, 7 = the row 0 with a device more */
static int ChooseDesignKind_5FA87(int playerId)
{
  const type_player *player = &players_197F98[playerId];
  bool fighters = KnowsFighters_5F968(player);
  bool kind6 = sub_5F9A0(player);
  bool kind5 = sub_5F9EA(player);
  int basic = player->techs[100] == 3 ? 0 : 3;   /* 5FB78 */
  int carrier = fighters ? 1 : 2;                /* 5FC66 */
  int style = player->unknown495[22];
  int roll;

  if ( combatViewX_1998F0 == -1000 )
    return 7;
  if ( style == 0 || style == 100 )
  {
    roll = (uint16_t)Random_1247A0(20u);   /* 5FAFD */
    if ( roll < 14 )
      return basic;
    if ( roll == 14 )
      return 3;
    if ( roll == 15 )
      return fighters ? 4 : basic;
    if ( roll == 16 )
      return fighters ? 1 : basic;
    if ( roll == 17 )
      return 2;
    if ( roll <= 19 )
      return kind6 ? 6 : basic;
    return kind5 ? 5 : basic;
  }
  if ( style == 1 )
  {
    roll = (uint16_t)Random_1247A0(20u);   /* 5FBDA */
    if ( roll == 1 )
      return basic;
    if ( roll == 2 )
      return 3;
    if ( roll <= 15 )
      return fighters ? 4 : basic;
    if ( roll <= 18 )
      return carrier;
    if ( roll == 19 )
      return kind6 ? 6 : carrier;
    return kind5 ? 5 : carrier;
  }
  if ( style > 3 )
    return 0;
  if ( style == 2 )
    Random_1247A0(20u);   /* 5FC8C: the original rolls, but the second roll decides */
  roll = (uint16_t)Random_1247A0(20u);   /* 5FCF7 */
  if ( roll == 1 )
    return basic;
  if ( roll == 2 )
    return 3;
  if ( roll == 3 )
    return fighters ? 4 : basic;
  if ( roll <= 5 )
    return carrier;
  if ( roll <= 7 )
    return 2;
  if ( roll <= 11 )
    return kind6 ? 6 : carrier;
  if ( roll <= 15 )
    return kind6 ? 6 : 2;
  if ( roll <= 17 )
    return kind5 ? 5 : carrier;
  return kind5 ? 5 : 2;
}


//----- (0005FD8C) --------------------------------------------------------
static bool DeviceAllowed_5FD8C(const type_ship_design *design, int device)
{
  int i;
  int j;

  for ( i = 0; i < 39; ++i )
  {
    if ( !GetBit_1276F0((uint8_t *)design->specials, i) )
      continue;
    for ( j = 0; j < 6; ++j )
    {
      if ( specialDevices_17EEE0[i].excludes[j] == device )
        return false;
    }
  }
  return design->shield || device != 13 && device != 20 && device != 30;   /* these need a shield */
}


/* mounts `number` weapons in stacks of at most `stack`; returns how many found a slot */
static int MountWeapons(
        type_ship_design *design, int16_t *slot, int weapon, int arc, int mods, int ammo, int number, int stack)
{
  int mounted = 0;

  while ( number > 0 && *slot < 8 )
  {
    type_ship_weapon *mount = &design->weapons[*slot];
    int count = number > stack ? stack : number;

    mount->type = weapon;
    mount->arc = arc;
    mount->mods = mods;
    mount->ammo = ammo;
    mount->maxCount = count;
    mount->workingCount = count;
    mounted += count;
    number -= count;
    ++*slot;
  }
  return mounted;
}


//----- (0005FE14) --------------------------------------------------------
/* adds what the player knows and what fits, in the order of the list; returns the space used (as all Add functions) */
static int AddPicks_5FE14(
        const type_design_pick *picks, int count, int playerId, type_ship_design *design, int space, int16_t *slot)
{
  const type_player *player = &players_197F98[playerId];
  int left = space;
  bool hasRockets = false;
  int i;
  int j;

  for ( i = 0; i < count; ++i )
  {
    int item = picks[i].item;

    if ( picks[i].isWeapon )
    {
      int weaponSpace;
      int number;

      if ( *slot >= 8 )
        continue;
      if ( item == 33 )
      {
        for ( j = 0; j < *slot; ++j )
        {
          if ( design->weapons[j].type == 33 )
            hasRockets = true;
        }
      }
      if ( player->techs[weaponTypes_17F803[item].tech] != 3 || hasRockets )
        continue;
      weaponSpace = CalcWeaponDamage_6EE8E(playerId, item, 1, 16, 1u, 0);
      number = left / weaponSpace;
      if ( item == 33 && number > 10 * design->size )
        number = 10 * design->size;
      left -= weaponSpace * MountWeapons(design, slot, item, 16, 0, 1, number, 99);
    }
    else
    {
      int tech = specialDevices_17EEE0[item].tech;
      int deviceSpace;

      if ( player->techs[tech] != 3 || !DeviceAllowed_5FD8C(design, item) || player->traits[28] && item == 31 )
        continue;
      deviceSpace = sub_6E60E(
                      specialDevices_17EEE0[item].unknown8[design->size],
                      TechLevel_6E70A(playerId, tech),
                      sub_6F11C(tech));
      if ( deviceSpace < left )
      {
        SetBit_127712(design->specials, item);
        left -= deviceSpace;
      }
    }
  }
  return space - left;
}

/* a list of designPicks and its length */
#define PICKS(list) (list), sizeof(list) / sizeof((list)[0])


//----- (000600BF) --------------------------------------------------------
static int AddStylePicks_600BF(int playerId, type_ship_design *design, int space, int16_t *slot)
{
  switch ( players_197F98[playerId].unknown495[23] )
  {
    case 0:
      return AddPicks_5FE14(PICKS(designPicks_18115C), playerId, design, space, slot);
    case 1:
      return AddPicks_5FE14(PICKS(designPicks_18113C), playerId, design, space, slot);
    case 2:
      return AddPicks_5FE14(PICKS(designPicks_181128), playerId, design, space, slot);
    case 3:
    case 100:
      return AddPicks_5FE14(PICKS(designPicks_18116C), playerId, design, space, slot);
    case 4:
      return AddPicks_5FE14(PICKS(designPicks_181150), playerId, design, space, slot);
    case 5:
      return AddPicks_5FE14(PICKS(designPicks_18118C), playerId, design, space, slot);
    case 6:
      return AddPicks_5FE14(PICKS(designPicks_181198), playerId, design, space, slot);
    default:
      return 0;
  }
}


//----- (000601AC) --------------------------------------------------------
/* fighters: weapon 29, 30 or 31, the first one known that fits */
static int AddFighters_601AC(int playerId, type_ship_design *design, int space, int16_t *slot)
{
  const type_player *player = &players_197F98[playerId];
  int weapon = 31;
  int number;

  if ( player->techs[83] == 3 && space / CalcWeaponDamage_6EE8E(playerId, 29, 1, 16, 1u, 0) > 0 )
    weapon = 29;
  else if ( player->techs[31] == 3 && space / CalcWeaponDamage_6EE8E(playerId, 30, 1, 16, 1u, 0) > 0 )
    weapon = 30;
  number = MountWeapons(
             design, slot, weapon, 16, 0, 1, space / CalcWeaponDamage_6EE8E(playerId, weapon, 1, 16, 1u, 0), 20);
  return number * CalcWeaponDamage_6EE8E(playerId, g_orion150 ? weapon : 31, 1, 16, 1u, 0);   /* 1.50 60345 */
}


/* weapons the player knows, from the lowest tech level */
typedef struct
{
  int16_t count;
  int16_t weapon[40];
  int16_t level[40];
} type_known_weapons;

static void AddKnownWeapon(type_known_weapons *known, int playerId, int weapon)
{
  int tech = weaponTypes_17F803[weapon].tech;
  int level;
  int i;

  if ( players_197F98[playerId].techs[tech] != 3 )
    return;
  level = techFields_17D904[techs_17E079[tech].field].unknown22;
  for ( i = known->count; i > 0 && known->level[i - 1] > level; --i )
  {
    known->weapon[i] = known->weapon[i - 1];
    known->level[i] = known->level[i - 1];
  }
  known->weapon[i] = weapon;
  known->level[i] = level;
  ++known->count;
}

/* how far the player is behind the tech of the weapon, 5 at most: smaller weapons and more modifications */
static int WeaponRefinement(int playerId, int weapon)
{
  int count = CountKnownTechPrereqs_6D048(playerId, weaponTypes_17F803[weapon].tech);

  return count > 5 ? 5 : count;
}


//----- (00060362) --------------------------------------------------------
/* the best missile or torpedo; *weapon is 0 when there is none */
static void ChooseMissile_60362(int playerId, int size, int space, int16_t *weapon, uint16_t *mods, int *ammo)
{
  type_known_weapons known = { 0 };
  uint16_t weaponMods[40];
  int minNumber = word_1812A4[size];
  int enemy;
  int shield;
  int jammer;
  int i;

  *weapon = 0;
  *mods = 0;
  for ( i = 1; i < 40; ++i )
  {
    if ( weaponTypes_17F803[i].type == 1 || weaponTypes_17F803[i].type == 2 )
      AddKnownWeapon(&known, playerId, i);
  }
  if ( !known.count )
    return;
  if ( (uint8_t)difficulty_199CB0 < 2u )
  {
    *weapon = known.weapon[known.count - 1];
    if ( weaponTypes_17F803[*weapon].unknown22 < (int16_t)GetPlayerShieldStrength_5F871(FirstPlayerAlive(), 28) + 4 )
      *weapon = 0;
    return;
  }
  enemy = FirstPlayerAlive();
  shield = (int16_t)GetPlayerShieldStrength_5F871(enemy, 28);
  jammer = sub_5F8D1(enemy, 28);
  for ( i = 0; i < known.count; ++i )
  {
    const type_weapon_type *type = &weaponTypes_17F803[known.weapon[i]];
    int refinement;

    weaponMods[i] = 0;
    if ( type->unknown22 < shield + 4 )   /* does no damage */
    {
      known.weapon[i] = 0;
      continue;
    }
    refinement = WeaponRefinement(playerId, known.weapon[i]);
    if ( refinement >= 1 )
      weaponMods[i] |= jammer > 0 ? 0x5C20 : 0x5820;
    if ( refinement >= 2 )
      weaponMods[i] |= players_197F98[playerId].techs[59] == 3 ? 0x2300 : 0x300;
    weaponMods[i] &= type->flags;
  }
  if ( known.count == 1 )
  {
    *weapon = known.weapon[0];
    *mods = weaponMods[0];
  }
  else
  {
    int bestScore = 0;
    int best = 0;

    for ( i = 0; i < known.count; ++i )
    {
      int score;

      if ( !known.weapon[i] )
        continue;
      score = 10 * (weaponTypes_17F803[known.weapon[i]].unknown22 - shield)
            / CalcWeaponDamage_6EE8E(playerId, known.weapon[i], 1, 1, 5u, 0);
      if ( score > bestScore )
      {
        bestScore = score;
        best = i;
      }
    }
    *weapon = known.weapon[best];
    *mods = weaponMods[best] & 0x7FF9;
  }
  /* too few of them fit: less ammo, then without two of the modifications */
  if ( space / CalcWeaponDamage_6EE8E(playerId, *weapon, 1, 1, *ammo, *mods) >= minNumber )   /* 6066B */
    return;
  if ( *ammo > 5 )
  {
    *ammo = 5;
    if ( g_orion150 && space / CalcWeaponDamage_6EE8E(playerId, *weapon, 1, 1, *ammo, *mods) >= minNumber )
      return;   /* 1.50 0606B2: sub_1E4CD8 - again from 6066B */
  }
  if ( g_orion150 && *ammo == 5 && *Hook150_Eseg(0x23F079) == 1 )
    *ammo = 3;
  if ( space / CalcWeaponDamage_6EE8E(playerId, *weapon, 1, 1, *ammo, *mods) >= minNumber )
    return;
  *mods &= ~0x800;
  if ( space / CalcWeaponDamage_6EE8E(playerId, *weapon, 1, 1, *ammo, *mods) >= minNumber )
    return;
  *mods &= ~0x1000;
}


//----- (00060779) --------------------------------------------------------
static int AddMissiles_60779(int playerId, type_ship_design *design, int space, int16_t *slot, int ammo)
{
  int16_t weapon;
  uint16_t mods;
  int weaponSpace;

  ChooseMissile_60362(playerId, design->size, space, &weapon, &mods, &ammo);
  if ( !weapon )
    return 0;
  weaponSpace = CalcWeaponDamage_6EE8E(playerId, weapon, 1, 1, ammo, mods);
  return weaponSpace * MountWeapons(design, slot, weapon, 16, mods, ammo, space / weaponSpace, 20);
}


//----- (000608AF) --------------------------------------------------------
static int ChooseBomb_608AF(int playerId)
{
  type_known_weapons known = { 0 };
  int enemy;
  int needed;
  int i;

  for ( i = 1; i < 40; ++i )
  {
    if ( weaponTypes_17F803[i].type == 3 && !(weaponTypes_17F803[i].unknown18 & 0x80) )
      AddKnownWeapon(&known, playerId, i);
  }
  if ( !known.count )
    return 0;
  enemy = FirstPlayerAlive();
  needed = (2 * sub_5F8D1(enemy, 33) + 2) / 3 + sub_5F8D1(enemy, 10);
  for ( i = 0; i < known.count; ++i )
  {
    if ( WeaponRefinement(playerId, known.weapon[i]) + known.level[i] >= needed )
      return known.weapon[i];
  }
  return known.weapon[known.count - 1];
}


//----- (00060A5D) --------------------------------------------------------
static int AddBombs_60A5D(int playerId, type_ship_design *design, int space, int16_t *slot)
{
  int weapon = ChooseBomb_608AF(playerId);
  int weaponSpace;

  if ( !weapon )
    return 0;
  weaponSpace = CalcWeaponDamage_6EE8E(playerId, weapon, 1, 1, 0, 0);
  return weaponSpace * MountWeapons(design, slot, weapon, 16, 0, 10, space / weaponSpace, 99);
}


/* the three ways to use beam weapons */
enum
{
  BEAM_POINT_DEFENCE,   /* modification 4 */
  BEAM_NORMAL,
  BEAM_HEAVY,           /* modification 2 */
  BEAM_COUNT
};

typedef struct
{
  int16_t weapon;
  int16_t arc;
  int16_t mods;
} type_beam_choice;

/* the modifications of the beams that suit the fight with the enemy */
static void ChooseBeamMods(int playerId, int weapon, int hitChance, uint16_t mods[BEAM_COUNT])
{
  int flags = weaponTypes_17F803[weapon].flags;
  int refinement = WeaponRefinement(playerId, weapon);
  int defence = 0;
  int attack = 0;

  if ( weaponMods_17FD0F[4].unknown5 <= refinement )
  {
    defence |= 0x10;
    if ( hitChance < 50 )
    {
      hitChance += 25;
      attack |= 0x10;
    }
  }
  if ( hitChance > 0 && weaponMods_17FD0F[5].unknown5 <= refinement )
    attack |= 0x20;
  if ( hitChance >= 0 && weaponMods_17FD0F[7].unknown5 <= refinement )
  {
    if ( hitChance > 30 )
      defence |= 0x80;
    attack |= 0x80;
  }
  if ( weaponMods_17FD0F[3].unknown5 <= refinement )
    attack |= 8;
  if ( weaponMods_17FD0F[6].unknown5 <= refinement )
    attack |= 0x40;
  if ( weaponMods_17FD0F[8].unknown5 <= refinement )
    attack |= 0x100;
  mods[BEAM_POINT_DEFENCE] = flags & 4 ? (defence | 4) & flags : 0;
  mods[BEAM_NORMAL] = attack & flags;
  mods[BEAM_HEAVY] = flags & 2 ? (attack | 2) & flags : 0;
}

/* damage for the space, better for some properties of the weapon */
static int BeamScore(int playerId, int weapon, int shield, bool heavy)
{
  const type_weapon_type *type = &weaponTypes_17F803[weapon];
  int damage = heavy ? 3 * type->unknown22 / 2 : type->unknown22;
  int score;

  if ( !(type->unknown18 & 0x100) )
    damage -= shield;
  score = 10 * damage / CalcWeaponDamage_6EE8E(playerId, weapon, 1, 1, 1u, heavy ? 2 : 0);
  if ( type->unknown18 & 0x20 )   /* 1.50 061123, 061296: sub_1E124A, word 23D0FC % more */
    score = g_orion150 ? score + score * *(uint16_t *)Hook150_Eseg(0x23D0FC) / 100 : 3 * score / 2;
  if ( type->unknown18 & 4 )
    score = 5 * score / 4;
  if ( type->unknown18 & 0x400 )
    score = 5 * score / 4;
  if ( type->unknown18 & 0x200 )
    score *= 2;
  if ( (type->unknown18 & 0x10) && players_197F98[playerId].unknown495[23] == 1 && (!heavy || g_orion150) )
    score *= 2;   /* 1.50 0612EB: sub_1E3E05 for the heavy ones too */
  return score;
}

/* an arc of 16 or 2 instead of 1; dearer modifications make it more probable */
static bool RollWiderArc(int chance, int mods)
{
  int bit;

  for ( bit = 8; bit < 512; bit *= 2 )
  {
    if ( mods & bit )
      chance += 20;
  }
  return (int)Random_1247A0(100u) < chance;
}


//----- (00060B59) --------------------------------------------------------
static void ChooseBeams_60B59(int playerId, int size, type_beam_choice beams[BEAM_COUNT])
{
  const type_player *player = &players_197F98[playerId];
  type_known_weapons known = { 0 };
  uint16_t mods[40][BEAM_COUNT];
  type_beam_choice *pointDefence = &beams[BEAM_POINT_DEFENCE];
  type_beam_choice *normal = &beams[BEAM_NORMAL];
  type_beam_choice *heavy = &beams[BEAM_HEAVY];
  int hitChance;
  int shield;
  int chance;
  int i;

  for ( i = 1; i < 40; ++i )
  {
    if ( !weaponTypes_17F803[i].type )
      AddKnownWeapon(&known, playerId, i);
  }
  if ( !known.count )
    return;
  hitChance = (int8_t)player->traits[7] + computerTypes_17FDEC[(int16_t)GetBestComputer_5680D(playerId)].strength;
  if ( player->objective == 100 )
  {
    shield = 1;
    hitChance -= driveTypes_17FE70[2].combatSpeed[2] + 20;
  }
  else
  {
    int enemy = FirstPlayerAlive();

    shield = (int16_t)GetPlayerShieldStrength_5F871(enemy, enemy);
    hitChance -= 5 * driveTypes_17FE70[(int16_t)GetBestDrive_56726(enemy)].combatSpeed[2]
               + (int8_t)players_197F98[enemy].traits[6];
  }
  for ( i = 0; i < known.count; ++i )
    ChooseBeamMods(playerId, known.weapon[i], hitChance, mods[i]);
  if ( (uint8_t)difficulty_199CB0 < 2u )
  {
    /* the newest ones, without modifications */
    for ( i = 0; i < known.count; ++i )
    {
      int flags = weaponTypes_17F803[known.weapon[i]].flags;

      normal->weapon = known.weapon[i];
      if ( flags & 4 )
      {
        pointDefence->weapon = known.weapon[i];
        pointDefence->mods = 4;
      }
      if ( flags & 2 )
      {
        heavy->weapon = known.weapon[i];
        heavy->mods = 2;
      }
    }
  }
  else
  {
    int defenceWeapon = known.count == 1 ? known.weapon[0] : sub_56A78_131(playerId);   /* 1.50 61034: not hooked */
    int bestNormal = 0;
    int bestHeavy = g_orion150 ? -1 : 0;   /* 1.50 61205 */
    int normalScore = 0;
    int heavyScore = bestHeavy;

    if ( known.count == 1 )
    {
      if ( !(weaponTypes_17F803[known.weapon[0]].flags & 4) )
        defenceWeapon = 0;
      bestHeavy = weaponTypes_17F803[known.weapon[0]].flags & 2 ? 0 : -1;
    }
    for ( i = 0; i < known.count; ++i )
    {
      int score;

      if ( known.weapon[i] == defenceWeapon )
      {
        pointDefence->weapon = known.weapon[i];
        pointDefence->mods = mods[i][BEAM_POINT_DEFENCE] & 0x7FFD;
      }
      if ( known.count == 1 )
        continue;
      score = BeamScore(playerId, known.weapon[i], shield, false);
      if ( score > normalScore )
      {
        normalScore = score;
        bestNormal = i;
      }
      if ( g_orion150 && !(weaponTypes_17F803[known.weapon[i]].flags & 2) )   /* 1.50 061224: sub_1E3E42 */
        continue;
      score = BeamScore(playerId, known.weapon[i], shield, true);
      if ( score > heavyScore )
      {
        heavyScore = score;
        bestHeavy = i;
      }
    }
    normal->weapon = known.weapon[bestNormal];
    normal->mods = mods[bestNormal][BEAM_NORMAL] & 0x7FF9;
    if ( bestHeavy >= 0 )   /* 1.50 061315: sub_1E3E62 */
    {
      heavy->weapon = known.weapon[bestHeavy];
      heavy->mods = mods[bestHeavy][BEAM_HEAVY] & 0x7FFB;
    }
  }
  chance = size * (20 - sub_5F8D1(playerId, 18));
  pointDefence->arc = 1;
  normal->arc = 1;
  heavy->arc = 1;
  if ( RollWiderArc(chance, pointDefence->mods) )
    pointDefence->arc = RollWiderArc(chance / 2, pointDefence->mods) ? 16 : 2;
  if ( RollWiderArc(chance / 2, normal->mods) )
    normal->arc = 2;
  if ( RollWiderArc(chance / 4, heavy->mods) )
    heavy->arc = 2;
}


//----- (0006147F) --------------------------------------------------------
static int AddBeams_6147F(int playerId, type_ship_design *design, int space, int16_t *slot, int use)
{
  type_beam_choice beams[BEAM_COUNT] = { { 0 } };
  const type_beam_choice *beam = &beams[use];
  int weaponSpace;

  ChooseBeams_60B59(playerId, design->size, beams);
  if ( !beam->weapon )
    return 0;
  beams[BEAM_POINT_DEFENCE].mods |= 4;   /* 614E5 */
  beams[BEAM_HEAVY].mods |= 2;           /* 614E9 */
  weaponSpace = CalcWeaponDamage_6EE8E(playerId, beam->weapon, 1, beam->arc, 0, beam->mods);
  return weaponSpace * MountWeapons(design, slot, beam->weapon, beam->arc, beam->mods, 0, space / weaponSpace, 99);
}


/* columns of designShares_1812B0: percent of the space for one part of the ship, -1 = not used */
enum
{
  SHARE_STYLE,
  SHARE_PICKS_1,
  SHARE_PICKS_2,
  SHARE_PICKS_3,
  SHARE_PICKS_4,
  SHARE_PICKS_5,
  SHARE_FIGHTERS,
  SHARE_MISSILES,
  SHARE_HEAVY_BEAMS,
  SHARE_BEAMS,
  SHARE_POINT_DEFENCE,
  SHARE_BOMBS,
  SHARE_END
};

static int AddShare(int share, int kind, int playerId, type_ship_design *design, int space, int16_t *slot)
{
  switch ( share )
  {
    case SHARE_STYLE:
      return AddStylePicks_600BF(playerId, design, space, slot);
    case SHARE_PICKS_1:
      return AddPicks_5FE14(PICKS(designPicks_1811A4), playerId, design, space, slot);
    case SHARE_PICKS_2:
      return AddPicks_5FE14(PICKS(designPicks_1811C0), playerId, design, space, slot);
    case SHARE_PICKS_3:
      if ( sub_5F927() )
        return AddPicks_5FE14(PICKS(designPicks_181258), playerId, design, space, slot);
      return AddPicks_5FE14(PICKS(designPicks_18120C), playerId, design, space, slot);
    case SHARE_PICKS_4:
      return AddPicks_5FE14(PICKS(designPicks_1811C8), playerId, design, space, slot);
    case SHARE_PICKS_5:
      return AddPicks_5FE14(PICKS(designPicks_1811DC), playerId, design, space, slot);
    case SHARE_FIGHTERS:
      return AddFighters_601AC(playerId, design, space, slot);
    case SHARE_MISSILES:
      return AddMissiles_60779(playerId, design, space, slot, kind == 2 ? 5 : kind == 3 ? 10 : 2);
    case SHARE_HEAVY_BEAMS:
      return AddBeams_6147F(playerId, design, space, slot, BEAM_HEAVY);
    case SHARE_BEAMS:
      return AddBeams_6147F(playerId, design, space, slot, BEAM_NORMAL);
    case SHARE_POINT_DEFENCE:
      return AddBeams_6147F(playerId, design, space, slot, BEAM_POINT_DEFENCE);
    case SHARE_BOMBS:
      return AddBombs_60A5D(playerId, design, space, slot);
    default:
      return 0;
  }
}

/* the space is divided in this order; what one part leaves is for the next one */
static void FillDesign(int kind, int playerId, type_ship_design *design, int space)
{
  static const uint8_t order[7][8] = {
    { SHARE_STYLE, SHARE_PICKS_3, SHARE_PICKS_1, SHARE_MISSILES, SHARE_HEAVY_BEAMS, SHARE_BEAMS, SHARE_BOMBS, SHARE_END },
    { SHARE_STYLE, SHARE_PICKS_3, SHARE_FIGHTERS, SHARE_HEAVY_BEAMS, SHARE_BEAMS, SHARE_BOMBS, SHARE_END },
    { SHARE_STYLE, SHARE_PICKS_3, SHARE_MISSILES, SHARE_HEAVY_BEAMS, SHARE_BEAMS, SHARE_BOMBS, SHARE_END },
    { SHARE_STYLE, SHARE_PICKS_3, SHARE_PICKS_2, SHARE_MISSILES, SHARE_BEAMS, SHARE_POINT_DEFENCE, SHARE_BOMBS, SHARE_END },
    { SHARE_STYLE, SHARE_PICKS_3, SHARE_FIGHTERS, SHARE_BEAMS, SHARE_POINT_DEFENCE, SHARE_BOMBS, SHARE_END },
    { SHARE_STYLE, SHARE_PICKS_5, SHARE_PICKS_3, SHARE_HEAVY_BEAMS, SHARE_BEAMS, SHARE_BOMBS, SHARE_END },
    { SHARE_STYLE, SHARE_PICKS_3, SHARE_PICKS_4, SHARE_BEAMS, SHARE_HEAVY_BEAMS, SHARE_POINT_DEFENCE, SHARE_BOMBS, SHARE_END }
  };
  int row = kind == 7 ? 0 : kind;
  int left = 0;
  int16_t slot = 0;
  int i;

  for ( i = 0; order[row][i] != SHARE_END; ++i )
  {
    int share = order[row][i];
    int percent = designShares_1812B0[row][design->size][share];
    int rounding = share == SHARE_BEAMS || share == SHARE_POINT_DEFENCE ? 50 : 0;

    if ( percent == -1 )
      continue;
    left += (space * percent + rounding) / 100;
    left -= AddShare(share, kind, playerId, design, left, &slot);
  }
}

static int DesignSpace(int playerId, type_ship_design *design)
{
  const type_player *player = &players_197F98[playerId];
  int hull = shipSizes_18001E[design->size].unknown2;
  int space = hull;

  if ( g_orion150 )   /* 1.50 061836: sub_1E0994 */
    byte_19B9B8 = 0;
  if ( player->techs[25] == 3 )
  {
    if ( g_orion150 )   /* 1.50 061843: sub_1E09F4 */
      space = hull - specialDevices_17EEE0[4].unknown8[design->size];
    else
      space = hull + hull / 2;
    SetBit_127712(design->specials, 4u);
  }
  if ( g_orion150 && player->techs[89] == 3 )   /* 1.50 06185E: sub_1E09B0 */
    space += hull * (*(uint16_t *)Hook150_Eseg(0x23D0FA) + 100) / 100 - hull;
  return space - (int16_t)sub_6E38E(design->shield, design->size, playerId);
}


//----- (000616A5) --------------------------------------------------------
/* a warship designed by the computer */
int16_t sub_616A5(int playerId, type_ship_design *design, int size)
{
  const type_player *player;
  int kind;
  int space;

  playerId = (int16_t)playerId;
  size = (int16_t)size;
  player = &players_197F98[playerId];
  kind = ChooseDesignKind_5FA87(playerId);
  if ( size == 5 && player->techs[174] == 3 && (int)Random_1247A0(4u) < 4 )
    kind = 6;
  if ( player->techs[30] == 3 && size > 3 && (int)Random_1247A0(4u) < 4 )
    kind = 6;
  memset(design, 0, sizeof(*design));
  design->picture = size == 5 ? 43 : 8 * size + Random_1247A0(8u) - 1;
  if ( size == 5 && !g_orion150 )   /* 1.50 61760: nop - the name generator for the base too */
    strcpy(design->name, (char *)(uintptr_t)off_1800EE);
  else
    GetShipName_6C897(player->picture, size, design->picture % 8, design->name);
  if ( kind == 7 )
    LoadKenText_58F1E(84, design->name, 15);
  design->size = size;
  design->shield = GetBestShield_5679E(playerId);
  design->drive = GetBestDrive_56726(playerId);
  design->speed = GetDriveSpeed_575D6(playerId, design->drive);
  design->computer = GetBestComputer_5680D(playerId);
  design->armor = GetBestArmor_5685F(playerId);
  space = DesignSpace(playerId, design);
  if ( kind == 7 && player->techs[63] == 3 )
  {
    SetBit_127712(design->specials, 11u);
    space -= sub_6E60E(
               specialDevices_17EEE0[11].unknown8[g_orion150 ? design->size : 0],   /* 1.50 618E8: sub_1E0A09 */
               CountKnownTechPrereqs_6D048(playerId, 63),
               sub_6F11C(63));
  }
  FillDesign(kind, playerId, design, space);
  design->baseCombatSpeed = driveTypes_17FE70[design->drive].combatSpeed[design->size];
  design->builder = playerId;
  design->cost = Hook150_1E01B0(playerId, design);   /* 1.50 061B36 */
  design->buildDate = stardate_192FD8;
  if ( g_orion150 )   /* 1.50 061B48: sub_1E097B - byte 1E0969 */
    design->baseCombatSpeed = *Hook150_Ecode(0x1E0969);
  return stardate_192FD8;
}




