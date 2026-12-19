#include <stdarg.h>
#include "orion_common.h"

/* AI tactical combat (0x28836 - 0x2C555) */

//----- (00028836) --------------------------------------------------------
int sub_28836( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return Hook150_1E25C8(a1, *(_WORD *)(26 * a2 + combatMissiles_192B14 + 9), *(_WORD *)(26 * a2 + combatMissiles_192B14 + 11));   /* 1.50 028852 */
}
// 192B14: using guessed type int combatMissiles_192B14;


//----- (0002885A) --------------------------------------------------------
int sub_2885A( int a1, int a2)
{
  int v2; // ecx
  int v3; // eax
  int v4; // edi
  int16_t v5; // cx
  int16_t v6; // si
  int v7; // edx
  int16_t v8; // ax
  int16_t v9; // dx
  int v10 = 0; // ebx
  int v11; // ecx
  int16_t v12; // cx
  int v13 = 0; // ebx
  int v14; // esi
  int v15; // eax
  int v16; // eax
  int v17; // edx
  bool v18; // [esp+8h] [ebp-18h]
  int v19; // [esp+Ch] [ebp-14h]
  int v20; // [esp+10h] [ebp-10h]
  int16_t v21; // [esp+14h] [ebp-Ch]
  int16_t v22; // [esp+18h] [ebp-8h] BYREF
  int16_t v23; // [esp+1Ch] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* edx spilled to var_20 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 313 * a1;
  GetCombatUnitSize_49ED1(a1, &v22, &v23);
  v19 = 0;
  v3 = v2 + combatUnits_192864;
  v20 = 0;
  v4 = 0;
  v5 = *(uint8_t *)(v2 + combatUnits_192864 + 33);
  v6 = *(uint8_t *)(v3 + 34);
  v18 = v22 > 10;
  if ( v22 > 20 )
  {
    v19 = 1;
    ++v5;
    ++v6;
  }
  GetCombatUnitSize_49ED1(a2, &v22, &v23);
  v7 = combatUnits_192864 + 313 * a2;
  v8 = *(uint8_t *)(v7 + 33);
  v9 = *(uint8_t *)(v7 + 34);
  if ( v22 > 10 )
    v20 = 1;
  if ( v22 > 20 )
  {
    v4 = 1;
    ++v8;
    ++v9;
  }
  if ( v5 <= v8 )
  {
    LOWORD(v10) = v8;
    v11 = v18 + v5;
    if ( v11 <= v8 )
      LOWORD(v10) = v11;
  }
  else
  {
    v10 = v5 - v19;
    if ( v10 < v8 )
      LOWORD(v10) = v8;
  }
  v12 = v10;
  if ( v6 <= v9 )
  {
    LOWORD(v13) = v9;
    v14 = v18 + v6;
    if ( v14 <= v9 )
      LOWORD(v13) = v14;
  }
  else
  {
    v13 = v6 - v19;
    if ( v13 < v9 )
      LOWORD(v13) = v9;
  }
  if ( v8 <= v12 )
  {
    v15 = v20 + v8;
    if ( v15 > v12 )
      LOWORD(v15) = v12;
  }
  else
  {
    v15 = v8 - v4;
    if ( v15 < v12 )
      LOWORD(v15) = v12;
  }
  v21 = v15;
  if ( v9 <= (int16_t)v13 )
  {
    v16 = v20 + v9;
    if ( v16 > (int16_t)v13 )
      LOWORD(v16) = v13;
  }
  else
  {
    LOWORD(v16) = v13;
    v17 = v9 - v4;
    if ( v17 >= (int16_t)v13 )
      LOWORD(v16) = v17;
  }
  /* wave 184: 289AF - the distance in hexes, (d + 2) / 3 */
  v17 = ApproxDistance_134637(v12, (int16_t)v13, v21, (int16_t)v16);
  if ( g_orion150 && *(int8_t *)Hook150_Ecode(0x1E0C0B) >= 1 )   /* 1.50 0289B4, 0289B9: sub_1E0C54 - the distance itself */
    return v17;
  return ((int16_t)v17 + 2) / 3;
}
// 192864: using guessed type int combatUnits_192864;


//----- (000289C4) --------------------------------------------------------
//----- (001E4028) --------------------------------------------------------
/* 1.50: avg - def with the modifiers of 1.50 - avg less byte 23D0F3 % (sub_1E1295) when a3 has special 10,
   def + byte 23E2B2 when a3 has special 13, else def 0 when word_1998CA */
static int sub_1E4028(int a3, int avg, int def)
{
  avg = (int16_t)avg;   /* edx spilled to var_34 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  def = (int16_t)def;   /* wave 185: the original reads only the low word */
  if ( !g_orion150 )
    return avg - def;
  if ( (int16_t)CombatUnitHasWorkingSystem_4B0D3((int16_t)a3, 10) )
    avg -= avg * *Hook150_Eseg(0x23D0F3) / 100;
  if ( (int16_t)CombatUnitHasWorkingSystem_4B0D3((int16_t)a3, 13) )
    def += *Hook150_Eseg(0x23E2B2);
  else if ( word_1998CA )
    def = 0;
  return avg - def;
}

unsigned int sub_289C4( int a1, int a2, int a3, int a4, int a5)
{
  int v5; // eax
  int16_t v6; // di
  int16_t v7; // dx
  unsigned int v8; // esi
  int16_t v9; // ax
  int16_t v10; // ax
  int v11; // eax
  int v12; // eax
  int v13; // edx
  int v14; // eax
  int v15; // eax
  int v16; // eax
  char v21; // [esp+28h] [ebp-14h]
  int16_t v22; // [esp+2Ch] [ebp-10h]
  int16_t v23; // [esp+30h] [ebp-Ch]
  int16_t v24; // [esp+38h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = 313 * a1 + combatUnits_192864 + 11 * a2;
  v6 = *(_WORD *)(v5 + 82);
  v7 = *(_WORD *)(v5 + 86);
  v23 = *(uint8_t *)(v5 + 84);
  v8 = 0;
  v22 = (uint8_t)byte_17F80F[28 * v6];
  if ( v6 <= 0 || !(uint16_t)sub_389E8(v6, v7, a3, a4) )
    goto LABEL_56;
  if ( a5 )
  {
    if ( a4 )
    {
      v24 = a5;
      v9 = sub_329A4(a1, *(_WORD *)(combatMissiles_192B14 + 26 * a3 + 9), *(_WORD *)(combatMissiles_192B14 + 26 * a3 + 11));
      v21 = sub_32AD1(v9);
    }
    else
    {
      v10 = sub_32A20(a1, a3);
      v21 = sub_32AD1(v10);
      v24 = a5;
    }
    v23 = 0;
    if ( sub_4584C(a1, a2) )
    {
      v11 = combatUnits_192864 + 313 * a1 + 11 * a2;
      if ( (v21 & *(uint8_t *)(v11 + 85)) != 0
        && (v22 != 2 && *(_WORD *)(v11 + 88) || v22 == 2 && !*(_WORD *)(313 * a1 + combatUnits_192864 + 11 * a2 + 88)) )
      {
        if ( (uint16_t)sub_39F1D(a2, a1, a3, a4, v24) )
          v23 = *(uint8_t *)(313 * a1 + combatUnits_192864 + 11 * a2 + 91);
      }
    }
  }
  else
  {
    v24 = 1;
  }
  if ( v23 <= 0 )
    goto LABEL_56;
  if ( byte_17F80F[28 * v6] == 1 || byte_17F80F[28 * v6] == 4 || byte_17F80F[28 * v6] == 2 )
  {
    /* wave 184: 28BB1 eax = a3, edx = di, ebx = var_C, ecx = var_18, esi = 0 (28A02) */
    v12 = (int16_t)sub_28EAE(a3, v6, v23, v7, *(uint8_t *)(combatUnits_192864 + 313 * a1 + 32), 0);
LABEL_48:
    v8 = v12;
    goto LABEL_56;
  }
  if ( !byte_17F80F[28 * v6] || byte_17F80F[28 * v6] == 3 )
  {
    v12 = sub_290DA(a1, a2, a3, v23, v24, a4);
    goto LABEL_48;
  }
  if ( byte_17F80F[28 * v6] != 5 )
    goto LABEL_56;
  if ( (uint16_t)v6 < 0x24u )
  {
    if ( (uint16_t)v6 >= 0x21u )
    {
      if ( (uint16_t)v6 <= 0x21u )
      {
        if ( !a4 )
          goto LABEL_56;
        v13 = (int16_t)sub_3E095(
                         *(_WORD *)(combatMissiles_192B14 + 26 * a3),
                         g_orion150 ? *(uint16_t *)(combatMissiles_192B14 + 26 * a3 + 2)   /* 1.50 028CD0: the word +2 */
                                    : *(uint8_t *)(313 * *(int16_t *)(combatMissiles_192B14 + 26 * a3 + 4) + combatUnits_192864 + 32),
                         *(int16_t *)(combatMissiles_192B14 + 26 * a3 + 17),
                         HIBYTE(*(_WORD *)(combatMissiles_192B14 + 26 * a3 + 17)));
        v14 = (int16_t)((v23 * (70 - 10 * (v24 - 1)) + 50) / 100);
      }
      else
      {
        if ( (uint16_t)v6 > 0x22u )
          goto LABEL_50;
        v13 = (*(uint8_t *)(combatUnits_192864 + 313 * a3 + 37) + 1)
            * ((word_17F819[14 * v6] + word_17F817[14 * v6])
             / 2);
        v14 = v23;
      }
LABEL_47:
      v12 = v13 * v14;
      goto LABEL_48;
    }
    if ( (uint16_t)v6 < 0xDu )
      goto LABEL_56;
    if ( (uint16_t)v6 > 0xDu )
    {
      if ( v6 != 32 )
        goto LABEL_56;
      goto LABEL_53;
    }
    v13 = (word_17F819[14 * v6] + word_17F817[14 * v6]) / 2 * v23;
    v15 = *(uint8_t *)(313 * a3 + combatUnits_192864 + 37);
LABEL_46:
    v14 = v15 + 1;
    goto LABEL_47;
  }
  if ( (uint16_t)v6 <= 0x24u )
  {
    v16 = combatUnits_192864 + 313 * a3;
    v13 = sub_1E4028(a3, (word_17F819[14 * v6] + word_17F817[14 * v6]) / 2,   /* 1.50 028E35, 028E3A: sub_1E400A */
                     *(int16_t *)((char *)&word_17F6C1 + 59 * *(uint8_t *)(v16 + 38)))
        * v23;
    v15 = *(uint8_t *)(v16 + 37);
    goto LABEL_46;
  }
  if ( (uint16_t)v6 < 0x27u )
  {
    if ( (uint16_t)v6 > 0x25u )
      goto LABEL_50;
LABEL_53:
    v8 = 1000;
    goto LABEL_56;
  }
  if ( (uint16_t)v6 <= 0x27u )
  {
    if ( *(int16_t *)(combatUnits_192864 + 313 * a3 + 59) > 0 )
      v8 = 50;
    goto LABEL_56;
  }
  if ( (uint16_t)v6 < 0x2Cu )
    goto LABEL_56;
  if ( (uint16_t)v6 <= 0x2Cu )
  {
    v8 = 4
       * (*(uint8_t *)(combatUnits_192864 + 313 * a3 + 37) + 1)
       * sub_1E4028(a3, (word_17F819[14 * v6] + word_17F817[14 * v6]) / 2,   /* 1.50 028DE4, 028DE9: sub_1E400A */
                    *(int16_t *)((char *)&word_17F6C1 + 59 * *(uint8_t *)(combatUnits_192864 + 313 * a3 + 38)))
       * v23;
    goto LABEL_56;
  }
  if ( v6 == 45 )
  {
LABEL_50:
    v12 = 4
        * sub_1E4028(a3, (word_17F819[14 * v6] + word_17F817[14 * v6]) / 2,   /* 1.50 028D9A, 028D9F: sub_1E401A */
                     *(int16_t *)((char *)&word_17F6C1 + 59 * *(uint8_t *)(combatUnits_192864 + 313 * a3 + 38)))
        * v23;
    goto LABEL_48;
  }
LABEL_56:
  if ( CombatUnitHasWorkingSystem_4B0D3(a3, 7) )
  {
    if ( g_orion150 )   /* 1.50 028E7B: sub_1E12C6 */
      v8 = (int)v8 * *Hook150_Eseg(0x23D0F2) / 100;
    else
    v8 >>= 2;
  }
  if ( !byte_17F80F[28 * v6] || byte_17F80F[28 * v6] == 3 )
    return (v8 + 99) / 0x64;
  return v8;
}
// 17F6C1: using guessed type int16_t word_17F6C1;
// 17F817: using guessed type int16_t word_17F817[];
// 17F819: using guessed type int16_t word_17F819[];
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;


//----- (00028EAE) --------------------------------------------------------
/* wave 184: written from asm 28EAE-290D5 (Hex-Rays lost everything after 28EF1).
   a1 = eax target ship, a2 = edx weapon, a3 = ebx count, a4 = ecx weapon flags,
   a5 = stack owner (retn 4), a6 = the caller's esi (read for a type 4 weapon outside 28..31).
   Only the low words matter (the result is test si, si / movsx eax, si). */
int sub_28EAE( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v14 = (int16_t)a1;   // [ebp-14h] push eax
  int16_t v_di = (int16_t)a2;  // edi
  int v4 = a3;                 // [ebp-4] ebx
  int v_cx = a4;               // ecx
  int16_t v_arg = (int16_t)a5; // arg_0
  int16_t v_bx = 0;            // ebx
  int16_t v_si = (int16_t)a6;  // esi
  int16_t v8;                  // [ebp-8]
  int16_t v_dx;                // edx
  uint8_t *v_s;
  uint8_t *v_r;

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_0 is read as a word */
  if ( v14 )
  {
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v14);
    /* 1.50 028ED0, 028ED5: sub_1E3EF3 ends with xor ebx, ebx - the jle after it always jumps, no armour */
    if ( !g_orion150 && *(int16_t *)(v_s + 308) > 0 )   /* 28ED0 */
      v_bx = *(int16_t *)((char *)&word_17F6C1 + 59 * v_s[38]);
    if ( (uint16_t)CombatUnitHasWorkingSystem_4B0D3(v14, 13) )
      v_bx += 3;
  }
  else if ( (int16_t)GetCombatColonyDefenseFlags_3A142(0, 0) )   /* 28F00 */
  {
    v_bx = *(int16_t *)(intptr_t)(combatUnits_192864 + 41);
  }
  else
  {
    v_bx = *(int16_t *)(intptr_t)(combatUnits_192864 + 43);
  }
  v8 = v_bx;   /* 28F26 */
  if ( byte_17F80F[28 * v_di] == 4 )
  {
    if ( (uint16_t)v_di == 28 )
      v_si = 100;   /* 28F78 */
    else if ( (uint16_t)v_di == 29 || (uint16_t)v_di == 30 )
      v_si = word_17F819[14 * word_199242[v_arg]];   /* 28F6A */
    else if ( (uint16_t)v_di == 31 )
      v_si = word_17F819[14 * word_199254[v_arg]];   /* 28F52 */
    v_si = (int16_t)(v_si * word_199224[v_arg] / 100);   /* 28F7D */
    v_si = (int16_t)(2 * (v_si - v8) * v4);
  }
  else
  {
    v_si = word_17F819[14 * v_di];   /* 28FA7 */
    if ( (v_cx & 0x4000) != 0 )
      v_si = (int16_t)(3 * v_si / 2);
    if ( (v_cx & 0x200) != 0 && !g_orion150 )   /* 1.50 028FC3: in sub_1E3F6B */
      v_si = (int16_t)(v_si << 2);
    v_si = (int16_t)(v_si * word_199224[v_arg] / 100);   /* 28FC8 */
    v_bx = *(int16_t *)(intptr_t)(combatUnits_192864 + 313 * v14 + 56);
    v_dx = v_bx - 40;
    if ( v_arg < 8 )
    {
      v_r = (uint8_t *)(intptr_t)(((uint8_t*)players_197F98) + 3753 * v_arg);
      if ( v_r[439] == 3 )   /* 2901A */
        v_bx -= 70;
      else if ( v_r[395] == 3 )
        v_bx = v_dx;
      else if ( v_r[460] == 3 )
        v_bx -= 20;
    }
    else
    {
      v_bx = v_dx;
    }
    if ( v_di == 40 )   /* 29041 */
      v_bx = 0;
    if ( v_bx < 0 )
      v_bx = 0;
    else if ( (v_cx & 0x400) != 0 )
      v_bx /= 2;
    if ( (v_di == 20 || v_di == 40) && (v_cx & 0x20) == 0 )   /* 29063 */
      v_si /= 2;
    if ( g_orion150 )   /* 1.50 029080, 029085: sub_1E3F6B; 0290A7, 0290AC: sub_1E3FE1 */
    {
      int s = v_si;
      int m = v4;
      int half;

      if ( !v14 && byte_17F80F[28 * v_di] == 2 )
        s >>= 1;
      if ( (int16_t)CombatUnitHasWorkingSystem_4B0D3(v14, 10) )
        s -= s * *Hook150_Eseg(0x23D0F3) / 100;
      half = *(_BYTE *)(combatUnits_192864 + 313 * v14 + 64) == 1;
      if ( *Hook150_Eseg(0x23E1EE) && half )
      {
        v_bx = (int16_t)(v_bx + *(int32_t *)Hook150_Eseg(0x23E1EE));   /* add ebx, dword 23E1EE */
        half = 0;
      }
      s -= v8;
      if ( (v_cx & 0x200) != 0 )
        m <<= 2;
      s = (100 - v_bx) * (int16_t)(s * m) / 100;
      if ( (v_cx & 0x100) != 0 )
        s <<= 2;
      if ( half )
        s = s * *(int8_t *)Hook150_Eseg(0x23E1EF) / 100;
      v_si = (int16_t)s;
    }
    else
    {
    v_si = (int16_t)((100 - v_bx) * (int16_t)((v_si - v8) * v4) / 100);   /* 29080 */
    if ( *(_BYTE *)(combatUnits_192864 + 313 * v14 + 64) == 1 )
      v_si /= 2;
    }
  }
  return v_si > 0 ? v_si : 0;   /* 290C6 */
}
// 192864: using guessed type int combatUnits_192864;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000290DA) --------------------------------------------------------
int sub_290DA( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v8; // edx
  int v9; // eax
  int16_t v10; // cx
  int16_t v11; // bx
  int v12; // eax
  int v13; // eax
  int v14; // ecx
  int v15; // eax
  int v16; // ecx
  int v17; // ebx
  int v18; // esi
  int v19; // edi
  int v20; // esi
  int v21; // edi
  int v22; // eax
  int v23; // eax
  int v25; // [esp+8h] [ebp-24h]
  int v26; // [esp+Ch] [ebp-20h]
  int16_t v27; // [esp+10h] [ebp-1Ch]
  int16_t v30; // [esp+1Ch] [ebp-10h]
  int v31; // [esp+20h] [ebp-Ch] BYREF
  int v32; // [esp+24h] [ebp-8h]
  int v33; // [esp+28h] [ebp-4h] BYREF

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v8 = 313 * a1 + combatUnits_192864;
  v9 = 11 * a2;
  v10 = 0;
  v33 = 0;
  v11 = *(_WORD *)(v8 + v9 + 86);
  LOWORD(v9) = *(_WORD *)(v8 + v9 + 82);
  v32 = 0;
  v30 = v9;
  v31 = 0;
  if ( a6 || !CombatUnitHasWorkingSystem_4B0D3(a3, 13) && (v11 & 0x40) != 0 && !g_orion150 )   /* 1.50 029133 */
  {
    v26 = 0;
  }
  else
  {
    if ( a3 )
    {
      v12 = 313 * a3 + combatUnits_192864;
      if ( *(int16_t *)(v12 + 308) > 0 )
        v10 = *(int16_t *)((char *)&word_17F6C1 + 59 * *(uint8_t *)(v12 + 38));
      if ( CombatUnitHasWorkingSystem_4B0D3(a3, 13) )
        v10 += 3;
      if ( g_orion150 )   /* 1.50 0291A8: sub_1E3EC4 */
      {
        if ( ((word_17F815[14 * v30] & 0x100) != 0 || (v11 & 0x40) != 0 || word_1998CA) && !CombatUnitHasWorkingSystem_4B0D3(a3, 13) )
          v10 = 0;
      }
      else
      if ( (word_17F815[14 * v30] & 0x100) != 0 || (v11 & 0x40) != 0 && !CombatUnitHasWorkingSystem_4B0D3(a3, 13) )
        v10 = 0;
    }
    else
    {
      v32 = 1;
      v10 = *(_WORD *)(combatUnits_192864 + 39);
    }
    v26 = v10;
  }
  if ( byte_17F80F[28 * v30] )
  {
    v31 = 0;
    v16 = 0;
    v33 = 100;
    v25 = 0;
  }
  else
  {
    sub_39434(
      a1,
      a5,
      *(_WORD *)(11 * a2 + combatUnits_192864 + 313 * a1 + 86),
      *(_WORD *)(11 * a2 + combatUnits_192864 + 313 * a1 + 82),
      &v31,
      &v33);
    v13 = 40 - (int16_t)v31;
    if ( v13 >= 95 )
      v13 = 95;
    v25 = v13;
    v14 = *(int16_t *)(combatUnits_192864 + 313 * a1 + 52);
    if ( a6 )
      v15 = (int16_t)sub_3DFE0(
                       *(_WORD *)(combatMissiles_192B14 + 26 * a3),
                       *(uint8_t *)(313 * *(int16_t *)(combatMissiles_192B14 + 26 * a3 + 4) + combatUnits_192864 + 32));
    else
      v15 = *(int16_t *)(combatUnits_192864 + 313 * a3 + 54);
    v16 = v14 - v15;
  }
  v17 = (((int16_t)v33 + word_199224[*(uint8_t *)(combatUnits_192864 + 313 * a1 + 32)] - 100) * word_17F817[14 * v30]
       + 50)
      / 100;
  if ( v17 <= 1 )
    v17 = 1;
  v18 = v17;
  if ( ((word_199224[*(uint8_t *)(313 * a1 + combatUnits_192864 + 32)] - 100 + (int16_t)v33) * word_17F819[14 * v30]
      + 50)
     / 100 >= v17 )
    v17 = ((word_199224[*(uint8_t *)(313 * a1 + combatUnits_192864 + 32)] - 100 + (int16_t)v33)
         * word_17F819[14 * v30]
         + 50)
        / 100;
  v19 = v17;
  if ( g_orion150 )   /* 1.50 029359, 029366, 029380: sub_1E407B */
  {
    if ( (_WORD)v32 )
    {
      v27 = GetBestShield_5679E(combatDefender_19988E);
      if ( !byte_17F80F[28 * v30] )
      {
        if ( (word_17F815[14 * v30] & 8) != 0 )
        {
          v18 = 0;
          v17 = 0;
        }
        v18 /= 2;
        v17 /= 2;
      }
      v22 = *(int16_t *)((char *)&word_17F6C1 + 59 * v27);
      v18 -= v22;
      v19 = v17 - v22;
      if ( v18 < 0 )
        v18 = 0;
      if ( v19 < 0 )
        v19 = 0;
    }
  }
  else
  if ( (_WORD)v32 && !byte_17F80F[28 * v30] )
  {
    v27 = GetBestShield_5679E(combatDefender_19988E);
    v20 = v18 / 2;
    v21 = v17 / 2;
    if ( v27 == 7 )
    {
      v18 = (v20 - (__CFSHL__(v20 >> 31, 2) + 4 * (v20 >> 31))) >> 2;
      v19 = (v21 - (__CFSHL__(v21 >> 31, 2) + 4 * (v21 >> 31))) >> 2;
    }
    else
    {
      v22 = *(int16_t *)((char *)&word_17F6C1 + 59 * v27);
      v18 = v20 - v22;
      v19 = v21 - v22;
    }
    if ( v18 < 0 )
      v18 = 0;
    if ( v19 < 0 )
      v19 = 0;
  }
  /* 1.50 293C6: call sub_1E3F2E with word [ebp-2Ch] - 1.50 0292AB (sub_1E3F24) sets it to esi = a3 on both paths */
    v23 = Hook150_1E3F2E(v18, v19, v25, v16, v26, (int16_t)a3);   /* 293CF imul eax, edx */
  return a4 * v23;
}
// 291B4: conditional instruction was optimized away because %arg_4.2==0
// 17F6C1: using guessed type int16_t word_17F6C1;
// 17F815: using guessed type int16_t word_17F815[];
// 17F817: using guessed type int16_t word_17F817[];
// 17F819: using guessed type int16_t word_17F819[];
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 199224: using guessed type int16_t word_199224[15];
// 19988E: using guessed type int16_t combatDefender_19988E;


//----- (000293D8) --------------------------------------------------------
int sub_293D8(int a1)
{
  int16_t v2; // di
  int16_t *v3; // eax
  int16_t v4; // ax
  int16_t v5; // [esp+0h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  for ( v5 = 0; v5 < 300; ++v5 )
  {
    v3 = (int16_t *)(intptr_t)(26 * v5 + combatMissiles_192B14);
    if ( (_WORD)a1 == v3[3] && (_WORD)a1 != v3[2] && *v3 > 0 )
      /* wave 184: 29433 edx = type, ebx = +0Fh, ecx = +11h, push owner, esi = a1 */
      v2 += (int16_t)sub_28EAE(
                       (int16_t)a1,
                       v3[0],
                       *(int16_t *)((char *)v3 + 15),
                       *(int16_t *)((char *)v3 + 17),
                       *(uint8_t *)(313 * v3[2] + combatUnits_192864 + 32),
                       a1);
  }
  if ( (_WORD)a1 )
  {
    v4 = sub_2BB06((int16_t)a1, a1);
    return v2 > v4;   /* wave 184: 29452 cmp di, ax */
  }
  v4 = sub_2BB06(0, a1);
  return v2 > 3 * v4 / 2;   /* wave 184: 29461 */
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;


//----- (00029480) --------------------------------------------------------
int sub_29480( int a1)
{
  int v1; // edx
  int16_t i; // bx
  int v3; // ecx

  v1 = 0;
  for ( i = 0; i < 300 && !(_WORD)v1; ++i )
  {
    v3 = 26 * i;
    if ( a1 == *(_WORD *)(v3 + combatMissiles_192B14 + 4) && byte_17F80F[28 * *(int16_t *)(v3 + combatMissiles_192B14)] == 4 )
      v1 = 1;
  }
  return v1;
}
// 192B14: using guessed type int combatMissiles_192B14;


//----- (000294DF) --------------------------------------------------------
int sub_294DF( int a1)
{
  int v2; // ebx
  int16_t i; // dx
  int v4; // esi
  int v5; // eax
  int16_t v6; // cx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 1;
  if ( g_orion150 && *(int16_t *)(combatUnits_192864 + 313 * a1 + 173) > -1 )   /* 1.50 0294EB: sub_1E4F16 */
    return 0;
  if ( CombatUnitHasWorkingSystem_4B0D3(a1, 37) || CombatUnitHasWorkingSystem_4B0D3(a1, 38) )
    return 0;
  for ( i = 0; i < 8 && (_WORD)v2 == 1; ++i )
  {
    v4 = combatUnits_192864 + 313 * a1;
    v5 = v4 + 11 * i;
    v6 = *(_WORD *)(v5 + 82);
    if ( v6 && *(_BYTE *)(v5 + 84) )
    {
      switch ( byte_17F80F[28 * v6] )
      {
        case 0:
        case 2:
          goto LABEL_13;
        case 1:
          goto LABEL_9;
        case 3:
          if ( *(int16_t *)(v5 + 88) > 0 && *(uint8_t *)(v4 + 32) == combatAttacker_1998AC )
            goto LABEL_13;
          continue;
        case 4:
          if ( *(int16_t *)(v5 + 88) > 0 )
            goto LABEL_13;
          LOWORD(v2) = (uint16_t)sub_29480(a1) == 0;
          continue;
        case 5:
          if ( v6 != 33 )
            goto LABEL_13;
LABEL_9:
          if ( *(int16_t *)(v5 + 88) > 0 )
LABEL_13:
            v2 = 0;
          break;
        default:
          continue;
      }
    }
  }
  return v2;
}
// 192864: using guessed type int combatUnits_192864;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;


//----- (000295D0) --------------------------------------------------------
int sub_295D0( int a1)
{
  _BOOL2 v2; // dx
  int16_t i; // bx
  int v4; // eax

  v2 = 0;
  for ( i = 0; i < 300 && !v2; ++i )
  {
    v4 = 26 * i + combatMissiles_192B14;
    if ( a1 == *(_WORD *)(v4 + 6) && !*(_BYTE *)(v4 + 8) )
      v2 = a1 != *(_WORD *)(v4 + 4);
  }
  return v2;   /* wave 181: tail loc_294C0 `mov     eax, edx` */
}
// 192B14: using guessed type int combatMissiles_192B14;


//----- (00029616) --------------------------------------------------------
int sub_29616()
{
  int result; // eax
  int16_t v1; // dx
  int v2; // eax
  int *v3; // ebx
  int v4; // eax
  int v5; // ebx
  int v6; // [esp+0h] [ebp-8h] BYREF
  int v7; // [esp+4h] [ebp-4h] BYREF

  result = combatUnits_192864 + 313 * curCombatUnit_1998F8;
  v7 = 0;
  v6 = 1;
  v1 = *(uint8_t *)(result + 32);
  if ( v1 == combatAttacker_1998AC )
  {
    if ( v1 == currentPlayer_19999C || gameMode_199F3A == 1 )
    {
      word_192B10[0] = 0;
      word_199900 = 0;
      word_1998E0 = 0;
      if ( !word_1998CE )
        return result;
      v2 = (int16_t)players_197F98[combatDefender_19988E].networkPlayerId;
      v3 = &v7;
      return NetSendMessage_F6816(v2, 1002, (int)v3, 2u);
    }
    word_192B12 = 0;
    word_1998E0 = 0;
    if ( !word_1998CE )
      return result;
    v4 = 3753 * *(uint8_t *)(result + 32);
    v5 = (uint8_t*)players_197F98;
    goto LABEL_8;
  }
  if ( v1 == currentPlayer_19999C || gameMode_199F3A == 1 )
  {
    word_192B12 = 0;
    word_199900 = 0;
    word_1998E0 = 0;
    if ( !word_1998CE )
      return result;
    v5 = 3753 * combatAttacker_1998AC;
    v4 = (uint8_t*)players_197F98;
LABEL_8:
    v2 = *(int16_t *)(v5 + v4 + 43);
    v3 = &v6;
    return NetSendMessage_F6816(v2, 1002, (int)v3, 2u);
  }
  word_192B10[0] = 0;
  word_1998E0 = 0;
  if ( !word_1998CE )
    return result;
  v2 = (int16_t)players_197F98[*(uint8_t *)(result + 32)].networkPlayerId;
  v3 = &v7;
  return NetSendMessage_F6816(v2, 1002, (int)v3, 2u);
}
// 192864: using guessed type int combatUnits_192864;
// 192B10: using guessed type int16_t word_192B10[];
// 192B12: using guessed type int16_t word_192B12;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;
// 199900: using guessed type int16_t word_199900;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (00029790) --------------------------------------------------------
void sub_29790( int a1)
{
  int v2; // esi
  uint8_t *v3; // eax
  char *v4; // esi
  char *v5; // edi
  int v6 = 0; // eax
  char *v7; // [esp-4h] [ebp-54h] BYREF
  char v8[80]; // [esp+0h] [ebp-50h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 )
  {
    v2 = 313 * a1;
    v3 = (uint8_t *)(v2 + combatUnits_192864);
    if ( !*(_BYTE *)(v2 + combatUnits_192864 + 36) && !v3[175] )
    {
      sub_38312(a1, (int16_t)(20 * v3[33]), 20 * v3[34]);
      *(_BYTE *)(v2 + combatUnits_192864 + 176) = 0;
      LoadKenText_58F1E(76, v8, 80);
      v4 = (char *)(combatUnits_192864 + v2);
      /* vlna 73: puvodne `v7 = v8; v5 = (char *)&v7 + 3;` -
         v asm lezi v7 tesne pred bufferem v8, takze &v7+4 je
         v8[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
         8 B, takze &v7+3 miri DOVNITR ukazatele. */
      v5 = (char *)v8;
      while ( *v5 )
        ++v5;
      strcpy(v5, v4);
      ApplyPaletteChanges_131F7B();
      LOWORD(v6) = ShowMessage_77423((int)v8);
      RedrawCombatScreen_2C601(0, (int)v8);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x2BAFF je epilog funkce */
}
// 192864: using guessed type int combatUnits_192864;


//----- (00029837) --------------------------------------------------------
/* wave 184: rewritten from asm 29837-29F16 - the AI turn of ship curCombatUnit_1998F8 in tactical combat
   (no register arguments; the old version lost the results of most callees) */
#define SHIP_29837(n) ((uint8_t *)(intptr_t)(combatUnits_192864 + 313 * (n)))
void sub_29837(void)
{
  char v4;        // [ebp-4]
  int16_t vC;     // [ebp-0Ch]
  int16_t v14;    // [ebp-14h] last target
  _WORD v10;      // [ebp-10h]
  _WORD v18;      // [ebp-18h]
  int16_t v8;     // [ebp-8]
  int16_t v_si;   // esi - weapon slot
  int16_t v_di;   // edi - target
  int16_t v_cx;   // ecx
  int v_t, v_r, i;
  uint8_t *v_s;
  uint8_t *v_w;   // weapon slot record

  v4 = 0;
  if ( IsCombatUnitPresent_3E563(curCombatUnit_1998F8) )
    return;
  if ( !(int16_t)GetCombatUnitScreenPos_339A7(curCombatUnit_1998F8, 0, 0) )
    CenterCombatView_49D09(SHIP_29837(curCombatUnit_1998F8)[33], SHIP_29837(curCombatUnit_1998F8)[34]);
  if ( (int16_t)sub_294DF(curCombatUnit_1998F8) || byte_199B4B[SHIP_29837(curCombatUnit_1998F8)[32]] == -1 )   /* 2988B */
  {
    v_s = SHIP_29837(curCombatUnit_1998F8);
    if ( v_s[49] && !(int16_t)sub_42A61(v_s[32]) && v_s[32] < 8u && word_1998C8 == 1 )
    {
      v_s[75] = 1;
      v_s[71] = -1;
    }
  }
  sub_2864A(SHIP_29837(curCombatUnit_1998F8)[32]);   /* 29929 */
  sub_46CC8(curCombatUnit_1998F8, 0);
  do
  {
    vC = 0;   /* 2993A */
    v_t = sub_2A4E8(curCombatUnit_1998F8);
    if ( (int16_t)GetInput_1171AB(0, 0, 0, 0) == word_199898 )
      sub_29616();
    if ( (int16_t)v_t != -1 )
    {
      {
        uint8_t v177 = (uint8_t)sub_2A545(curCombatUnit_1998F8, (int16_t)v_t);

        if ( g_orion150 )   /* 1.50 02998D, 029992: sub_1E2490 - the old byte into byte 1E248C for sub_1E24A8 */
          *Hook150_Ecode(0x1E248C) = SHIP_29837(curCombatUnit_1998F8)[177];
        SHIP_29837(curCombatUnit_1998F8)[177] = v177;   /* 2998D */
      }
      vC = (int16_t)sub_2A9A5(curCombatUnit_1998F8, (int16_t)v_t);
          Hook150_1E24A8();   /* 1.50 29998: call sub_1E24A8 */
      if ( vC )
        v4 = 0;
      else
      {
        v4 = 1 - v4;   /* 299A5 */
        word_1998DA = 2;
      }
    }
    else
    {
      v4 = 0;
    }
    if ( (int16_t)GetInput_1171AB(0, 0, 0, 0) == word_199898 )   /* 299BC */
      sub_29616();
    v_s = SHIP_29837(curCombatUnit_1998F8);
    if ( !v_s[36] && !v_s[176] )
    {
      for ( i = 0; i < 8; ++i )
        SHIP_29837(curCombatUnit_1998F8)[11 * i + 90] = -1;
      v14 = -1;
      v_si = 0;
      do
      {
        v_w = SHIP_29837(curCombatUnit_1998F8) + 11 * v_si;   /* 29A2D */
        if ( *(int16_t *)(v_w + 82) == 13 && sub_27F26(curCombatUnit_1998F8)
          || (*(int16_t *)(v_w + 82) == 36 || *(int16_t *)(v_w + 82) == 13) && !sub_27F9F(curCombatUnit_1998F8)
          || *(int16_t *)(v_w + 82) == 32 && (int16_t)sub_2864A(SHIP_29837(curCombatUnit_1998F8)[32]) < 2 )
        {
          v_di = -1;   /* 29A5B */
        }
        else
        {
          SHIP_29837(curCombatUnit_1998F8)[11 * v_si + 90] = 1;   /* 29AEC */
          v_di = (int16_t)sub_2B09E(curCombatUnit_1998F8, v14);
          if ( !SHIP_29837(curCombatUnit_1998F8)[63] )
          {
            if ( v_di != -1 )
              v14 = v_di;
            v_r = (int16_t)sub_2C129(curCombatUnit_1998F8, v_di);   /* 29B2D */
            if ( v_r )
            {
              sub_2BF73(curCombatUnit_1998F8, v_di, v_r);
              v_di = (int16_t)sub_2B09E(curCombatUnit_1998F8, v_di);
            }
          }
          if ( v_di != -1 )   /* 29B58 */
          {
            v_w = SHIP_29837(curCombatUnit_1998F8) + 11 * v_si;
            if ( !byte_17F80F[28 * *(int16_t *)(v_w + 82)]
              && (v_w[86] & 2) == 0
              && ((v_w[86] & 4) == 0 || !(int16_t)sub_295D0(curCombatUnit_1998F8)) )
            {
              v10 = 0;
              v18 = 0;
              if ( SHIP_29837(curCombatUnit_1998F8)[63] )   /* 29BD5 */
                v_r = Hook150_1E25C8(   /* 1.50 029BFB */
                        curCombatUnit_1998F8,
                        *(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_di + 9),
                        *(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_di + 11));
              else
                v_r = sub_2885A(curCombatUnit_1998F8, v_di);
              v_w = SHIP_29837(curCombatUnit_1998F8) + 11 * v_si;
              sub_39434(curCombatUnit_1998F8, (int16_t)v_r, *(int16_t *)(v_w + 86), *(int16_t *)(v_w + 82), &v10, &v18);
              /* 29C5D: var_10 += a race bonus - var_10 is not read again */
            }
          }
        }
        if ( v_di != -1 )   /* 29C7E */
        {
          v_s = SHIP_29837(curCombatUnit_1998F8);
          if ( v_s[63] == 1 )
          {
            vC = (int16_t)sub_38B5E(
                            curCombatUnit_1998F8,
                            (int16_t)(20 * v_s[33]),
                            (int16_t)(20 * v_s[34]),
                            v_di,
                            *(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_di + 9),
                            *(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_di + 11),
                            1);
          }
          else
          {
            vC = (int16_t)sub_38B5E(
                            curCombatUnit_1998F8,
                            (int16_t)(20 * v_s[33]),
                            (int16_t)(20 * v_s[34]),
                            v_di,
                            (int16_t)(20 * SHIP_29837(v_di)[33]),
                            (int16_t)(20 * SHIP_29837(v_di)[34]),
                            0);
            if ( SHIP_29837(curCombatUnit_1998F8)[32] == 11 )
              sub_29790(v_di);
          }
        }
        else
        {
          SHIP_29837(curCombatUnit_1998F8)[11 * v_si + 90] = -1;   /* 29D4F */
          ++v_si;
        }
        SetPageOff_124D41();   /* 29D6F */
        CombatAnimationTick_2F4EE();
        TogglePagesWithAudio_1077D(0, 0, 0, 0);
        sub_2864A(SHIP_29837(curCombatUnit_1998F8)[32]);
      }
      while ( v_si < 8 && !(int16_t)sub_3897A(curCombatUnit_1998F8) );
      for ( i = 0; i < 8; ++i )   /* 29DB6 */
        SHIP_29837(curCombatUnit_1998F8)[11 * i + 90] = 1;
    }
  }
  while ( *(int16_t *)(SHIP_29837(curCombatUnit_1998F8) + 61) > 0 && (vC || v4) );   /* 29DDF */
  if ( (int16_t)sub_42A27(curCombatUnit_1998F8) )   /* 29E0F */
  {
    for ( v_cx = 0; v_cx < numCombatUnits_1998C0; ++v_cx )
    {
      v_r = (int16_t)sub_2C129(curCombatUnit_1998F8, v_cx);
      if ( v_r )
        sub_2BF73(curCombatUnit_1998F8, v_cx, v_r);
    }
  }
  if ( (int16_t)GetInput_1171AB(0, 0, 0, 0) == word_199898 )
    sub_29616();
  if ( !sub_28168(curCombatUnit_1998F8) )   /* 29E68 */
    return;
  v_s = SHIP_29837(curCombatUnit_1998F8);
  *(int16_t *)(v_s + 256) = 0;
  v8 = v_s[49];
  v_s[49] = 1;
  v_r = (int16_t)sub_3897A(curCombatUnit_1998F8);
  v_s = SHIP_29837(curCombatUnit_1998F8);
  if ( g_orion150 )   /* 1.50 029ECE: sub_1E0D69 - byte +31h back before sub_39E15 */
    v_s[49] = (uint8_t)v8;
  sub_39E15(curCombatUnit_1998F8, (int16_t)(20 * v_s[33]), (int16_t)(20 * v_s[34]), v_r);   /* 29EE6 */
  SHIP_29837(curCombatUnit_1998F8)[49] = (uint8_t)v8;
  word_19296C[word_1998D8] = -1;
}
#undef SHIP_29837
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2BF73: using guessed type int sub_2BF73(_DWORD, _DWORD, _DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 192864: using guessed type int combatUnits_192864;
// 19296C: using guessed type int16_t word_19296C[];
// 192B14: using guessed type int combatMissiles_192B14;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199898: using guessed type int16_t word_199898;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998C8: using guessed type int16_t word_1998C8;
// 1998D8: using guessed type int16_t word_1998D8;
// 1998DA: using guessed type int16_t word_1998DA;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (00029F1B) --------------------------------------------------------
int sub_29F1B( int a1, int a2, int a3)
{
  int16_t v4; // si
  int16_t v5; // dx
  int v6; // esi
  uint16_t *v7; // ebx
  uint16_t v8; // bx
  int v9; // ebx
  int16_t v10; // bx
  int16_t v11; // bx
  int16_t v12; // si
  int v14; // [esp+4h] [ebp-14h]
  int16_t v16; // [esp+10h] [ebp-8h]
  int v17; // [esp+14h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 0;
  if ( a3 <= 0 )
  {
    v16 = 0;
  }
  else
  {
    v16 = Hook150_1E25C8(a1, *(_WORD *)(26 * a2 + combatMissiles_192B14 + 9), *(_WORD *)(26 * a2 + combatMissiles_192B14 + 11));   /* 1.50 029F4D */
    if ( v16 < 1 )
      v16 = 1;
  }
  v17 = 0;
  do
  {
    v5 = v17++;
    v4 += sub_289C4(a1, v5, a2, 1, v16);
  }
  while ( (int16_t)v17 < 8 );
  v6 = v4
     / (int16_t)sub_3E095(
                  *(_WORD *)(26 * a2 + combatMissiles_192B14),
                  g_orion150 ? *(uint16_t *)(26 * a2 + combatMissiles_192B14 + 2)   /* 1.50 029FBC: the word +2 */
                             : *(uint8_t *)(313 * *(int16_t *)(26 * a2 + combatMissiles_192B14 + 4) + combatUnits_192864 + 32),
                  26 * a2,
                  HIBYTE(*(_WORD *)(26 * a2 + combatMissiles_192B14 + 17)));
  if ( (int16_t)v6 > *(int16_t *)(26 * a2 + combatMissiles_192B14 + 15) )
    LOWORD(v6) = *(_WORD *)(26 * a2 + combatMissiles_192B14 + 15);
  v7 = (uint16_t *)(26 * a2 + combatMissiles_192B14);
  if ( byte_17F80F[28 * (int16_t)*v7] == 4 )
  {
    v8 = *v7;
    if ( v8 >= 0x1Du )
    {
      if ( v8 <= 0x1Eu )
      {
        v9 = word_199242[*(uint8_t *)(313 * a1 + combatUnits_192864 + 32)];
      }
      else
      {
        if ( v8 != 31 )
        {
LABEL_20:
          v10 = 0;
          goto LABEL_22;
        }
        v9 = word_199254[*(uint8_t *)(313 * a1 + combatUnits_192864 + 32)];
      }
      v10 = word_17F819[14 * v9];
      goto LABEL_22;
    }
    if ( v8 == 28 )
    {
      v10 = 100;
      goto LABEL_22;
    }
    goto LABEL_20;
  }
  v10 = word_17F819[14 * (int16_t)*v7];
LABEL_22:
  if ( a1 )
    v11 = v10 - *(int16_t *)((char *)&word_17F6C1 + 59 * *(uint8_t *)(combatUnits_192864 + 313 * a1 + 38));
  else
    v11 = v10 - *(_WORD *)(combatUnits_192864 + 41);
  if ( CombatUnitHasWorkingSystem_4B0D3(a1, 7) )
  {
    if ( g_orion150 )   /* 1.50 02A0CC, 02A0D1: sub_1E12AC */
      v6 = (uint16_t)v6 * *Hook150_Eseg(0x23D0F2) / 100;
    else
    LOWORD(v6) = (int16_t)(v6 - (__CFSHL__((int16_t)v6 >> 15, 2) + 4 * ((int16_t)v6 >> 15))) >> 2;
  }
  v12 = v11 * v6;
  if ( byte_17F80F[28 * *(int16_t *)(combatMissiles_192B14 + 26 * a2)] != 4 )
    v12 /= 2;
  v14 = v12;
  if ( v12 <= 0 )
    v14 = -10000;
  if ( !sub_2AED2(*(_WORD *)(combatMissiles_192B14 + 26 * a2 + 6), a2) )
    return -10000;
  return v14;
}
// 17F6C1: using guessed type int16_t word_17F6C1;
// 17F819: using guessed type int16_t word_17F819[];
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 199242: using guessed type int16_t word_199242[9];
// 199254: using guessed type int16_t word_199254[42];


//----- (0002A145) --------------------------------------------------------
void sub_2A145(int a1)
{
  int16_t v0; // di
  int v1; // ecx
  int16_t v2; // bx
  int16_t *v3; // eax
  int v4; // ebx
  int16_t v5; // [esp+0h] [ebp-14h]
  int16_t v6; // [esp+8h] [ebp-Ch] BYREF
  int v7; // [esp+Ch] [ebp-8h]
  int v8; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  v5 = a1;   /* wave 184: spilled by `push eax` after enter */
  v7 = -5000;
  v8 = 0;
  while ( 1 )
  {
    v0 = v8;
    v1 = 26 * (int16_t)v8;
    v2 = Hook150_1E25C8(v5, *(_WORD *)(v1 + combatMissiles_192B14 + 9), *(_WORD *)(v1 + combatMissiles_192B14 + 11));   /* 1.50 02A180 */
    v3 = (int16_t *)(v1 + combatMissiles_192B14);
    if ( *(int16_t *)(v1 + combatMissiles_192B14) > 0
      && byte_17F80F[28 * *v3] != 2
      && *(int16_t *)((char *)v3 + 15) > 0
      && v2 < 30
      && *(_BYTE *)(combatUnits_192864 + 313 * v3[2] + 32) != *(_BYTE *)(313 * v5 + combatUnits_192864 + 32)
      && sub_2AED2(v3[3], v0) )
    {
      if ( (uint16_t)sub_2A810(v5, v0, 1, &v6) )
      {
        v4 = sub_29F1B(v5, v0, 0);
        if ( v4 > (int16_t)v7 )
          v7 = v4;
      }
    }
    if ( (int16_t)++v8 >= 300 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x2BAFF je epilog funkce */
  }
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;


//----- (0002A239) --------------------------------------------------------
int sub_2A239( int a1, int a2, int a3)
{
  int16_t v4; // ax
  int16_t v5; // ax
  int16_t v6; // dx
  int16_t v7; // bx
  signed int v8; // esi
  int v9; // ebx
  int16_t v10; // ax
  int v11; // ebx
  int v12; // eax
  int16_t v13; // ax
  int16_t v14; // ax
  int16_t v16; // [esp+0h] [ebp-28h]
  int16_t v17; // [esp+10h] [ebp-18h]
  int16_t i; // [esp+14h] [ebp-14h]
  int16_t v20; // [esp+1Ch] [ebp-Ch]
  int16_t v21; // [esp+20h] [ebp-8h]
  int v22; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_28 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v17 = 0;
  v22 = 0;
  v16 = (int16_t)a3;   /* wave 182: eax (push eax at 0x2A240) */
  v21 = sub_2BB06((int16_t)a1, (int16_t)a1);   /* wave 182: 0x2A246 eax = edx = (int16)dx; 2A25E result */
  if ( IsCombatUnitPresent_3E563(a1) )
    return -20000;
  if ( a2 <= 0 )
  {
    v20 = 0;
  }
  else
  {
    v5 = sub_2885A(v16, a1);   /* wave 184: 2A27B result */
    v20 = v5;
    if ( v5 < 1 )
      v20 = 1;
  }
  for ( i = 0; i < 8; ++i )
  {
    v6 = sub_289C4(v16, i, a1, 0, v20);
    v7 = v6;
    if ( a1 && byte_17F80F[28 * *(int16_t *)(11 * i + combatUnits_192864 + 313 * v16 + 82)] == 4 )
      v7 = 2 * v6;
    v17 += v7;
    if ( !*(_BYTE *)(combatUnits_192864 + 313 * a1 + 176) )
      v22 += sub_289C4(a1, i, v16, 0, 0);
  }
  if ( !v17 )
    return -10000;
  v8 = 3 * (int16_t)v22 * v17 / (unsigned int)v21;
  if ( a2 )
  {
    if ( a1 )
    {
      v9 = 313 * a1;
      if ( *(int16_t *)(combatUnits_192864 + v9 + 308) > 0 )
      {
        v10 = sub_32A20(a1, v16);
        v11 = 2 * (int16_t)AngleToQuadrant_39DE0(v10) + combatUnits_192864 + v9;
        if ( v17 >= (int)(*(int16_t *)(v11 + 41)
                        - (__CFSHL__((uint64_t)*(int16_t *)(v11 + 41) >> 32, 2)
                         + 4 * ((uint64_t)*(int16_t *)(v11 + 41) >> 32))) >> 2 )
        {
          if ( v17 < *(int16_t *)(v11 + 41) )
          {
            v8 /= 2;
            if ( v8 < 2 )
              v8 = 2;
          }
        }
        else
        {
          v8 = 1;
        }
      }
    }
  }
  if ( a1 )
  {
    if ( v17 > v21 / 3 )
    {
      v12 = 5 * (int16_t)v22;
      goto LABEL_28;
    }
  }
  else if ( v17 > v21 )
  {
    v12 = 3 * (int16_t)v22;
LABEL_28:
    v8 += v12;
  }
  if ( sub_3E57C(a1) )
    v8 /= 2;
  v13 = sub_293D8(a1);   /* wave 184: 2A430 cmp ax, 1 */
  if ( v13 == 1 )
    v8 -= 1000;
  if ( !(_WORD)v22 )
    v8 -= 2000;
  v14 = sub_388CE((int16_t)a1);   /* 2A454 */
  if ( v14 )
    v8 -= 5000;
  return v8;
}
// 192864: using guessed type int combatUnits_192864;


//----- (0002A46A) --------------------------------------------------------
int sub_2A46A(int a1)
{
  int16_t i; // cx
  _BYTE *v1; // eax
  int v2; // eax
  int16_t v3; // [esp+0h] [ebp-Ch]
  int v4; // [esp+4h] [ebp-8h]

  int v5; // [ebp-4h] - the best target

  v3 = a1;   /* 2A473 push eax - var_C */
  v5 = -1;
  v4 = -5000;
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    v1 = (_BYTE *)(combatUnits_192864 + 313 * i);
    if ( !v1[36] && v1[32] != *(_BYTE *)(313 * v3 + combatUnits_192864 + 32) && v1[64] != 4 && !IsCombatUnitPresent_3E563(i) )
    {
      v2 = sub_2A239(i, 0, v3);   /* 2A4C5 eax = ship (a3), edx = target (a1), ebx = 0 (a2) */
      if ( v2 > v4 )
      {
        v5 = i;
        v4 = v2;
      }
    }
  }
  return v5;   /* wave 184: 2A4E3 jmp 29478 (mov eax, [var_4]) */
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0002A4E8) --------------------------------------------------------
int sub_2A4E8( int a1)
{
  int v1; // ebx
  int v2; // eax
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 313 * a1;
  *(_BYTE *)(v1 + combatUnits_192864 + 63) = 0;
  v2 = sub_2A46A(a1);   /* 2A4FF */
  v3 = v2;
  if ( (int16_t)v2 == -1
    && !*(_BYTE *)(combatUnits_192864 + 36)
    && *(uint8_t *)(v1 + combatUnits_192864 + 32) == combatAttacker_1998AC )
  {
    return 0;
  }
  return v3;
}
// 192864: using guessed type int combatUnits_192864;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;


//----- (0002A545) --------------------------------------------------------
int sub_2A545( int a1, int a2)
{
  int v2; // edi
  int16_t v3; // ax
  int16_t v4; // ax
  int v5; // ebx
  unsigned int v6; // eax
  int v8; // [esp+8h] [ebp-1Ch]
  int v9; // [esp+10h] [ebp-14h]
  int v10; // [esp+14h] [ebp-10h]
  int v11; // [esp+18h] [ebp-Ch]
  int16_t v12; // [esp+1Ch] [ebp-8h]
  int16_t v13; // [esp+20h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  v12 = 0;
  v11 = 0;
  v10 = 0;
  v13 = 0;
  v2 = a1;
  while ( 1 )
  {
    v3 = *(_WORD *)(313 * v2 + combatUnits_192864 + 11 * v13 + 82);
    if ( v3 )
    {
      switch ( byte_17F80F[28 * v3] )
      {
        case 0:
          v8 = (int16_t)sub_289C4(v2, v13, a2, 0, 1);
          v9 = (int16_t)sub_289C4(v2, v13, a2, 0, 5);
          v5 = (int16_t)sub_289C4(v2, v13, a2, 0, 12);
          if ( v5 <= v9 / 2 )
          {
            if ( v8 / 2 >= v9 )
            {
              v4 = v8;
LABEL_21:
              v12 += v4;
              break;
            }
            v6 = v9;
            goto LABEL_13;
          }
          v10 += v5;
          break;
        case 1:
          if ( word_199890 == 1 )
            goto LABEL_12;
          goto LABEL_14;
        case 2:
          if ( v3 == 20 || v3 == 40 )
            goto LABEL_17;
          if ( v3 != 19 )
            goto LABEL_14;
LABEL_12:
          v6 = sub_289C4(v2, v13, a2, 0, 5);
          goto LABEL_13;
        case 3:
          if ( a2 )
            break;
          v4 = sub_289C4(v2, v13, 0, 0, 0);
          goto LABEL_21;
        case 4:
          goto LABEL_20;
        case 5:
          if ( v3 == 36 || v3 == 44 || v3 == 32 || v3 == 13 )
          {
LABEL_17:
            v4 = sub_289C4(a1, v13, a2, 0, 1);
            goto LABEL_21;
          }
          if ( v3 == 34 || v3 == 45 || v3 == 37 || v3 == 35 )
          {
            v6 = sub_289C4(a1, v13, a2, 0, 1);
LABEL_13:
            v11 += v6;
            break;
          }
          if ( v3 != 38 )
          {
            if ( v3 != 39 )
              break;
LABEL_20:
            v4 = sub_289C4(v2, v13, a2, 0, 1);
            goto LABEL_21;
          }
LABEL_14:
          v10 += sub_289C4(v2, v13, a2, 0, 12);
          break;
        default:
          break;
      }
    }
    if ( ++v13 >= 8 )
      break;
  }
  /* wave 184: 2A70A - the tail Hex-Rays lost; the sums are compared as words */
  v3 = *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32);
  if ( !byte_199B4B[v3] || byte_199B4B[v3] == 1 )
    v12 <<= 1;
  v5 = 3 * v12 / 2;
  if ( (int16_t)v10 >= v5 )
    return (int16_t)v10 >= 3 * (int16_t)v11 / 2 ? 2 : 1;
  return (int16_t)v11 >= v5 ? 1 : 0;
}
// 192864: using guessed type int combatUnits_192864;
// 199890: using guessed type int16_t word_199890;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (0002A77D) --------------------------------------------------------
int sub_2A77D(
        int a1, int a2, unsigned int a3, int a4,
        int a5,
        int16_t *a6,
        _WORD *a7,
        _WORD *a8,
        int a9)
{
  int16_t v9; // si

  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  if ( a3 )
  {
    if ( a3 <= 1u )
    {
      a5 = 15;
    }
    else if ( a3 == 2 )
    {
      a5 = 50;
    }
  }
  else
  {
    a5 = 3;
  }
  v9 = a1 - a5;
  if ( (int16_t)(a1 - a5) >= 0 )
  {
    if ( v9 < (int16_t)a9 )
    {
      *a6 = 0;
      a7[*a6] = a2;
      a8[*a6] = a4;
      a9 = a1 - a5;
LABEL_14:
      ++*a6;
      return a9;
    }
    if ( v9 == (_WORD)a9 && *a6 < 20 )
    {
      a7[*a6] = a2;
      a8[*a6] = a4;
      goto LABEL_14;
    }
  }
  return a9;
}


//----- (0002A810) --------------------------------------------------------
int sub_2A810( int a1, int a2, int a3, int16_t *a4)
{
  int v5; // eax
  int16_t v6; // dx
  int16_t v7; // ax
  int16_t v8; // dx
  int16_t v9; // ax
  int v10; // eax
  int16_t v11; // bx
  int16_t v12; // dx
  int16_t v13; // ax
  int v14; // ecx
  int v16; // [esp+4h] [ebp-14h]
  int16_t v17; // [esp+8h] [ebp-10h]
  int16_t v18; // [esp+Ch] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v16 = 1;
  v17 = -1;
  *a4 = *(uint8_t *)(combatUnits_192864 + 313 * a1 + 35);
  do
  {
    v5 = 313 * a1 + combatUnits_192864 + 11 * ++v17;
    v6 = *(uint8_t *)(v5 + 85);
    v18 = v6;
  }
  while ( (uint16_t)sub_389E8(*(_WORD *)(v5 + 82), *(_WORD *)(v5 + 86), a2, a3) && v17 < 8 );
  if ( v6 != 15 )
  {
    v7 = a3
       ? sub_329A4(a1, *(_WORD *)(combatMissiles_192B14 + 26 * a2 + 9), *(_WORD *)(combatMissiles_192B14 + 26 * a2 + 11))
       : sub_32A20(a1, a2);
    v8 = v7;
    if ( ((char)v18 & (uint8_t)sub_32AD1(v7)) == 0 )
    {
      if ( v18 == 2 )
        v9 = 60;
      else
        v9 = 0;
      if ( v8 >= 180 )
      {
        v10 = (2 * (300 - v9 - v8) + 44) / 45;
        v11 = -1;
      }
      else
      {
        v10 = (2 * (v8 - (v9 + 60)) + 44) / 45;
        v11 = 1;
      }
      v12 = v10;
      v13 = v10 * v11 + *(uint8_t *)(combatUnits_192864 + 313 * a1 + 35);
      *a4 = v13;
      if ( v13 < 0 )
        *a4 += 16;
      if ( *a4 > 15 )
        *a4 -= 16;
      v14 = *(int16_t *)(313 * a1 + combatUnits_192864 + 61);
      if ( (int16_t)sub_3F923(a1) * v12 > v14 )
        return 0;
    }
  }
  return v16;
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;


//----- (0002A9A5) --------------------------------------------------------
/* wave 184: rewritten from asm 2A9A5-2ACF4 - a1 = eax ship, a2 = edx target (ship or missile);
   returns var_14 (1 = the ship moved) */
int sub_2A9A5( int a1, int a2)
{
  int16_t v29 = (int16_t)a1;   // [ebp-74h] push eax
  int16_t v_t = (int16_t)a2;   // esi
  int16_t v_di = (int16_t)a1;  // edi - the caller's edi is the ship too (29978)
  int v4; // cx
  int16_t v36; // [ebp-10h] count of the best hexes
  int v35; // [ebp-14h]
  _WORD v30[20]; // [ebp-70h] rows
  _WORD v31[20]; // [ebp-48h] columns
  uint8_t *v8;
  a1 = (int16_t)a1;   /* eax spilled to var_74 (word ptr): read as a word */
  int16_t v_x, v_y, v38, v39;
  int v16, v37, v23;
  int16_t v24;

  v8 = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * curCombatUnit_1998F8);
  v4 = 0;
  v36 = 0;
  v35 = 0;
  if ( byte_199B4B[v8[32]] == -1 )
    v8[177] = 2;
  if ( !v8[63] && (byte_199B4B[v8[32]] == 3 || byte_199B4B[v8[32]] == 2) )   /* 2A9F4 */
    v4 = word_199890 != 1 || byte_17F80F[28 * *(int16_t *)(v8 + 82)] != 1;
  word_1998C2 = 0;
  if ( !v4 )
  {
    if ( v8[63] == 1 )   /* 2AA6D: the target is a missile */
    {
      v_x = (int16_t)(*(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_t + 9) / 20);
      v_y = (int16_t)(*(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_t + 11) / 20);
    }
    else
    {
      v_x = *(uint8_t *)(combatUnits_192864 + 313 * v_t + 33);
      v_y = *(uint8_t *)(combatUnits_192864 + 313 * v_t + 34);
    }
    v16 = ApproxDistance_134637(v8[33], v8[34], v_x, v_y);
    switch ( v8[177] )   /* 2AAF0 */
    {
      case 0:
        v_di = (int16_t)(v16 - 3);
        break;
      case 1:
        v_di = (int16_t)(v16 - 15);
        break;
      case 2:
        v_di = (int16_t)(v16 - 50);
        break;
    }
    if ( v_di > 0 )
    {
      for ( v38 = 0; v38 < 81; ++v38 )
      {
        for ( v39 = 0; v39 < 68; ++v39 )
        {
          if ( word_18C9A8[68 * v38 + v39] != 2000 )
            continue;
          v37 = ApproxDistance_134637(v38, v39, v_x, v_y);   /* 2ABB9 */
          v_di = (int16_t)sub_2A77D(
                            (int16_t)v37,
                            v38,
                            *(uint8_t *)(combatUnits_192864 + 313 * v29 + 177),
                            v39,
                            v_di,
                            &v36,
                            v30,
                            v31,
                            v_di);
        }
      }
    }
    if ( v36 > 0 )   /* 2AC18 */
    {
      v23 = (int16_t)(Random_1247A0(v36) - 1);
      sub_3F95F(curCombatUnit_1998F8, (int16_t)v30[v23], (int16_t)v31[v23]);   /* 2AC3D (cx for 3EE0F, which overwrites cl) */
      v24 = (int16_t)sub_3EE0F(curCombatUnit_1998F8, (int16_t)v30[v23], (int16_t)v31[v23]);
      if ( v24 > 0 )
      {
        v35 = 1;
        *(_WORD *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 61) -= v24;
        if ( g_orion150 && *(int16_t *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 61) < 0 )   /* 1.50 02AC7F: sub_1E3B28 */
          *(_WORD *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 61) = 0;
      }
    }
  }
  if ( *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 63) )   /* 2AC84 */
  {
    v_x = (int16_t)(*(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_t + 9) / 20);
    v_y = (int16_t)(*(int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * v_t + 11) / 20);
  }
  else
  {
    v_x = *(uint8_t *)(combatUnits_192864 + 313 * v_t + 33);
    v_y = *(uint8_t *)(combatUnits_192864 + 313 * v_t + 34);
  }
  sub_3FA61(curCombatUnit_1998F8, v_x, v_y);
  word_1998C2 = 0;
  return v35;   /* wave 184: 2ACF1 mov eax, [var_14] */
}
// 18C9A8: using guessed type int16_t word_18C9A8[4979];
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 199890: using guessed type int16_t word_199890;
// 1998C2: using guessed type int16_t word_1998C2;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (0002ACF9) --------------------------------------------------------
int sub_2ACF9( int a1, int a2, int a3, int *a4, int a5)
{
  _BYTE *v6; // ebx
  int16_t *v7; // ebx
  int16_t v8; // ax
  int v9; // eax
  int v10; // ebx
  int v13; // [esp+Ch] [ebp-18h]
  char v14; // [esp+10h] [ebp-14h]
  int16_t v15; // [esp+14h] [ebp-10h]
  int16_t v16; // [esp+18h] [ebp-Ch]
  int v17; // [esp+1Ch] [ebp-8h]
  int16_t i; // [esp+20h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  v17 = -1;
  v13 = -5000;
  LOWORD(a5) = (uint16_t)GetCombatColonyDefenseFlags_3A142(a3, a5) == 0;
  while ( (int16_t)a5 < numCombatUnits_1998C0 )
  {
    v6 = (_BYTE *)(combatUnits_192864 + 313 * (int16_t)a5);
    if ( !v6[36] && v6[32] != *(_BYTE *)(313 * a1 + combatUnits_192864 + 32) && v6[64] != 4 && !IsCombatUnitPresent_3E563(a5) )
    {
      v16 = 0;
      for ( i = 0; i < 8 && !v16; ++i )
      {
        v7 = (int16_t *)(11 * i + 313 * a1 + combatUnits_192864 + 82);
        if ( *v7 )
        {
          v8 = sub_32A20(a1, a5);
          v14 = sub_32AD1(v8);
          v15 = (uint8_t)byte_17F80F[28 * *v7];
          if ( sub_4584C(a1, i)
            && *((_BYTE *)v7 + 9)
            && (v14 & *((uint8_t *)v7 + 3)) != 0
            && (v15 != 2 && v7[3] || v15 == 2 && !v7[3]) )
          {
            if ( (uint16_t)sub_39F1D(i, a1, a5, 0, 0) )
              v16 = 1;
          }
        }
      }
      if ( v16 == 1 )
      {
        v9 = sub_2A239((int16_t)a5, 1, a1);   /* 2AE4E eax = var_20 (a1), edx = si, ebx = 1 */
        v10 = v9;
        if ( (_WORD)a5 == a2 && v9 > 0 )
        {
          if ( v9 <= 6000 )
            v10 = 10 * v9;
          else
            v10 = 60000;
        }
        if ( (_WORD)a5 == word_19B540 && v10 > 0 )
        {
          if ( v10 <= 12000 )
            v10 *= 5;
          else
            v10 = 60000;
        }
        if ( v10 > v13 )
        {
          v13 = v10;
          v17 = a5;
        }
      }
    }
    ++a5;
  }
  if ( (int16_t)v17 == -1 )
    *a4 = -20000;
  else
    *a4 = v13;
  return v17;
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 19B540: using guessed type int16_t word_19B540;


//----- (0002AED2) --------------------------------------------------------
_BOOL2 sub_2AED2_131( int a1, int a2)
{
  uint16_t *v3; // eax
  uint16_t v4; // cx
  int16_t v5; // bx
  int v6; // ebx
  int v7; // eax
  int16_t v8; // ax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (uint16_t *)(combatMissiles_192B14 + 26 * a2);
  v4 = *v3;
  v5 = 0;
  if ( byte_17F80F[28 * (int16_t)*v3] != 4 )
  {
    v5 = word_17F819[14 * (int16_t)*v3];
    goto LABEL_13;
  }
  if ( v4 >= 0x1Du )
  {
    if ( v4 <= 0x1Eu )
    {
      v6 = word_199242[*(uint8_t *)(combatUnits_192864 + 313 * (int16_t)v3[2] + 32)];
    }
    else
    {
      if ( v4 != 31 )
        goto LABEL_13;
      v6 = word_199254[*(uint8_t *)(combatUnits_192864 + 313 * (int16_t)v3[2] + 32)];
    }
    v5 = word_17F819[14 * v6];
    goto LABEL_13;
  }
  if ( v4 == 28 )
    v5 = 100;
LABEL_13:
  v7 = combatUnits_192864 + 313 * a1;
  if ( *(int16_t *)(v7 + 308) <= 0 )
    v8 = 0;
  else
    v8 = *(int16_t *)((char *)&word_17F6C1 + 59 * *(uint8_t *)(v7 + 38));
  return v5 > v8;
}
// 17F6C1: using guessed type int16_t word_17F6C1;
// 17F819: using guessed type int16_t word_17F819[];
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 199242: using guessed type int16_t word_199242[9];
// 199254: using guessed type int16_t word_199254[42];


//----- (0002AFA9) --------------------------------------------------------
int sub_2AFA9( int a1, int *a2)
{
  int v2; // edi
  int v3; // esi
  int v4; // eax
  int v5; // eax
  int16_t v7; // [esp+0h] [ebp-18h]
  int v8; // [esp+10h] [ebp-8h]
  int v9; // [esp+14h] [ebp-4h]

  v7 = a1;   /* wave 181: v7 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v9 = -5000;
  v2 = -1;
  v3 = 0;
  *(_BYTE *)(combatUnits_192864 + 313 * a1 + 63) = 0;
  do
  {
    v8 = 26 * (int16_t)v3;
    v4 = v8 + combatMissiles_192B14;
    if ( *(int16_t *)(v8 + combatMissiles_192B14) > 0
      && *(int16_t *)(v4 + 15) > 0
      && (g_orion150 ? (uint8_t)sub_3BB3D(v3)   /* 1.50 02B022, 02B027: sub_1E1116 */
                     : *(_BYTE *)(combatUnits_192864 + 313 * *(int16_t *)(v4 + 4) + 32)) != *(_BYTE *)(313 * v7 + combatUnits_192864 + 32)
      && sub_2AED2(v7, v3)
      && (byte_17F80F[28 * *(int16_t *)(v8 + combatMissiles_192B14)] == 1
       || byte_17F80F[28 * *(int16_t *)(v8 + combatMissiles_192B14)] == 4) )
    {
      v5 = sub_29F1B(v7, v3, 1);
      if ( v5 > v9 )
      {
        v2 = v3;
        v9 = v5;
      }
    }
    ++v3;
  }
  while ( (int16_t)v3 < 300 );
  if ( (int16_t)v2 == -1 )
    *a2 = -20000;
  else
    *a2 = v9;
  return v2;
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;


//----- (0002B09E) --------------------------------------------------------
int sub_2B09E( int a1, int a2)
{
  int v3; // ecx
  int v4; // esi
  int v5; // eax
  int v6; // ebx - sub_2ACF9 target
  int v9; // esi/edi - sub_2AFA9 target
  int v7; // [esp+0h] [ebp-8h] BYREF
  int v8; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = (int16_t)a1;
  v4 = 313 * v3;
  v5 = *(uint8_t *)(v4 + combatUnits_192864 + 32);
  if ( byte_199B4B[v5] == 1 || byte_199B4B[v5] == 3 )
  {
    v6 = sub_2ACF9(v3, (int16_t)a2, v3, &v8, v4);
    v9 = sub_2AFA9(v3, &v7);
    if ( v7 / 2 > v8 )
    {
      *(_BYTE *)(v4 + combatUnits_192864 + 63) = 1;
      return v9;   /* wave 184: 2B104 mov eax, esi */
    }
    *(_BYTE *)(v4 + combatUnits_192864 + 63) = 0;
    return v6;   /* wave 184: 2B113 mov eax, ebx */
  }
  v9 = sub_2AFA9(v3, &v7);
  v6 = sub_2ACF9(v3, -1, v3, &v8, v4);
  if ( v8 / 2 > v7 )
  {
    *(_BYTE *)(v4 + combatUnits_192864 + 63) = 0;
    return v6;   /* wave 184: 2B153 mov eax, ebx */
  }
  *(_BYTE *)(v4 + combatUnits_192864 + 63) = 1;
  return v9;   /* wave 184: 2B096 mov eax, edi */
}
// 192864: using guessed type int combatUnits_192864;


//----- (0002B191) --------------------------------------------------------
int sub_2B191( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a1 )
  {
    case 0:
      result = 14;
      break;
    case 1:
      result = 15;
      break;
    case 2:
      result = 16;
      break;
    case 3:
      result = 17;
      break;
    case 4:
      result = 29;
      break;
    case 5:
      result = 30;
      break;
    case 6:
      result = 31;
      break;
    case 7:
      result = 18;
      break;
    case 8:
      a2 = 20;
      goto LABEL_12;
    case 9:
      result = 38;
      break;
    default:
LABEL_12:
      result = a2;
      break;
  }
  return result;
}


//----- (0002B1FD) --------------------------------------------------------
int sub_2B1FD(int a1, _WORD *a2)
{
  int16_t v2; // ax
  int v3; // eax
  int16_t v4; // bx
  int16_t i; // dx
  uint8_t *v6; // eax
  int16_t v7; // si
  int v8; // ecx
  int v9; // edi
  int16_t v10; // si
  int v11; // edx
  int v12 = 0; // eax
  int16_t j; // si
  int v14; // eax
  int v15; // ebx
  int v16; // ecx
  int v17; // edi
  int v18; // eax
  int16_t v19; // ax
  uint8_t *v20; // edx
  int v21; // ecx
  int16_t v22; // bx
  int64_t v23; // rax
  int v24; // eax
  int v25; // edx
  int16_t v27; // [esp+4h] [ebp-44h]
  int16_t v28a[11]; // [esp+8h] [ebp-40h] BYREF - v28..v36 of the frame, adjacent (the code indexes them, 2B263 zeroes 16h bytes)
  int v37; // [esp+20h] [ebp-28h]
  int v38; // [esp+24h] [ebp-24h]
  int v39; // [esp+28h] [ebp-20h]
  int v40; // [esp+2Ch] [ebp-1Ch]
  int v41; // [esp+30h] [ebp-18h]
  int v42; // [esp+34h] [ebp-14h]
  int v43; // [esp+38h] [ebp-10h]
  int k; // [esp+3Ch] [ebp-Ch]
  int v45; // [esp+40h] [ebp-8h]
  int v46; // [esp+44h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v27 = a1;
  if ( (_WORD)a1 == combatAttacker_1998AC )
    LOWORD(a1) = combatDefender_19988E;
  else
    LOWORD(a1) = combatAttacker_1998AC;
  v41 = a1;
  v2 = GetBestShield_5679E(a1);
  if ( v2 == 7 )
  {
    v42 = 100;
  }
  else
  {
    v3 = 59 * v2;
    LOWORD(v3) = *(int16_t *)((char *)&word_17F6C1 + v3);
    v42 = v3;
  }
  v4 = 0;
  *a2 = 0;
  v43 = 0;
  MemClear_127776(v28a, 0x16u);
  for ( i = 0; ; ++i )
  {
    if ( i >= numCombatUnits_1998C0 )
    {
      v10 = 0;
      while ( 1 )
      {
        HIWORD(v12) = HIWORD(combatMissiles_192B14);
        v11 = combatMissiles_192B14 + 26 * v10;
        LOWORD(v12) = *(_WORD *)v11;
        if ( *(int16_t *)v11 <= 0
          || byte_17F80F[28 * (int16_t)v12] != 4
          || *(uint8_t *)(313 * *(int16_t *)(v11 + 4) + combatUnits_192864 + 32) != v27 )
        {
          goto LABEL_60;
        }
        if ( (uint16_t)v12 >= 0x1Eu )
          break;
        if ( (_WORD)v12 == 29 )
        {
          LOWORD(v12) = *(_WORD *)(v11 + 15);
          v28a[4] += v12;
LABEL_59:
          v4 += *(_WORD *)(v11 + 15);
        }
LABEL_60:
        ++v10;
        ServiceAudioTick_FE8BE(v12, 0, 0, 0);
        if ( v10 >= 300 )
        {
          if ( v4 <= 0 )
          {
            v11 = (int)a2;
            *a2 = sub_2BA5E(v41);
          }
          else
          {
            for ( j = 0; !*(v28a + j) && j <= 6; ++j )
              ;
            v38 = 0;
            v39 = sub_2B191(j, v11);
            while ( (int16_t)v38 < numCombatUnits_1998C0 && j <= 6 )
            {
              v11 = combatUnits_192864;
              v14 = combatUnits_192864 + 313 * (int16_t)v38;
              if ( !*(_BYTE *)(v14 + 36) && !*(_BYTE *)(v14 + 176) )
              {
                LOWORD(v14) = *(uint8_t *)(v14 + 32);
                if ( (_WORD)v14 != v27 )
                {
                  for ( k = 0; (int16_t)k < 8 && j <= 6; ++k )
                  {
                    v15 = 313 * (int16_t)v38;
                    v16 = 11 * (int16_t)k;
                    LOWORD(v11) = *(_WORD *)(v16 + v15 + combatUnits_192864 + 82);
                    v40 = v11;
                    v46 = 0;
                    v17 = (int16_t)v11;
                    v11 = *(int16_t *)(v16 + v15 + combatUnits_192864 + 86);
                    if ( (uint16_t)sub_3A7AA(v17, v11) && !byte_17F80F[28 * v17] )
                    {
                      v18 = v15 + combatUnits_192864;
                      LOWORD(v18) = *(uint8_t *)(v16 + v15 + combatUnits_192864 + 84);
                      v46 = v18;
                      do
                      {
                        v19 = sub_2B7CC(v38, k, *(v28a + j), v39, (int16_t *)&v46, -1);   /* wave 184: 2B69E result */
                        *(v28a + j) -= v19;
                        while ( !*(v28a + j) && j <= 6 )
                          ++j;
                        v11 = j;
                        v39 = sub_2B191(j, j);
                      }
                      while ( *(v28a + j) && j <= 6 && (int16_t)v46 > 0 );
                    }
                    v14 = 28 * (int16_t)v40;
                    if ( !byte_17F80F[v14] )
                    {
                      HIWORD(v20) = HIWORD(v46);
                      LOWORD(v20) = word_17F819[14 * (int16_t)v40] * v46;
                      v14 = (int)v20;
                      v11 = (int)a2;
                      *a2 += v14;
                    }
                  }
                }
              }
              ServiceAudioTick_FE8BE(v14, 0, 0, 0);
              ++v38;
            }
          }
          v21 = (int16_t)v42;
          v22 = 0;
          while ( 1 )
          {
            if ( (_WORD)v42 == 100 )
            {
              v23 = word_17F819[14 * (int16_t)sub_2B191(v22, v11)];
              v24 = (int)(v23 - (__CFSHL__(HIDWORD(v23), 2) + 4 * HIDWORD(v23))) >> 2;
              v25 = *(v28a + v22);
            }
            else
            {
              if ( word_17F819[14 * (int16_t)sub_2B191(v22, v22)] - v21 <= 0 )
                v25 = 0;
              else
                v25 = word_17F819[14 * (int16_t)sub_2B191(v22, v22)] - v21;
              v24 = *(v28a + v22);
            }
            v11 = v24 * v25;
            v43 = v11 + (int16_t)v43;
            if ( ++v22 > 9 )
              return v43;   /* wave 184: 2B7C4 mov eax, [var_10] */
          }
        }
      }
      if ( (uint16_t)v12 <= 0x1Eu )
      {
        LOWORD(v12) = *(_WORD *)(v11 + 15);
        v28a[5] += v12;
      }
      else
      {
        if ( (_WORD)v12 != 31 )
          goto LABEL_60;
        LOWORD(v12) = *(_WORD *)(v11 + 15);
        v28a[6] += v12;
      }
      goto LABEL_59;
    }
    v6 = (uint8_t *)(combatUnits_192864 + 313 * i);
    if ( !v6[36] && !v6[176] )
    {
      LOWORD(v6) = v6[32];
      if ( (_WORD)v6 == v27 )
        break;
    }
LABEL_45:
    ServiceAudioTick_FE8BE(v6, 0, 0, 0);
  }
  v6 = 0;
  while ( 1 )
  {
    v8 = 11 * (int16_t)v6;
    v7 = *(_WORD *)(v8 + 313 * i + combatUnits_192864 + 82);
    v37 = v8 + 313 * i + combatUnits_192864;
    LOWORD(v8) = (uint8_t)byte_17F80F[28 * v7];
    v45 = v8;
    if ( v7 <= 0
      || !*(_BYTE *)(v37 + 84)
      || (_WORD)v8 != 1 && (_WORD)v8 != 2 && (_WORD)v8 != 4
      || ((_WORD)v45 != 1 && (_WORD)v45 != 4 || *(int16_t *)(11 * (int16_t)v6 + 313 * i + combatUnits_192864 + 88) <= 0)
      && (_WORD)v45 != 2 )
    {
      goto LABEL_44;
    }
    if ( (uint16_t)v7 < 0x12u )
    {
      if ( (uint16_t)v7 >= 0xFu )
      {
        if ( (uint16_t)v7 <= 0xFu )
        {
          v9 = 11 * (int16_t)v6 + 313 * i + combatUnits_192864;
          v28a[1] += *(uint8_t *)(v9 + 84);
        }
        else
        {
          v9 = 11 * (int16_t)v6 + combatUnits_192864 + 313 * i;
          if ( (uint16_t)v7 <= 0x10u )
            v28a[2] += *(uint8_t *)(v9 + 84);
          else
            v28a[3] += *(uint8_t *)(v9 + 84);
        }
        goto LABEL_43;
      }
      if ( v7 == 14 )
      {
        v9 = 11 * (int16_t)v6 + combatUnits_192864 + 313 * i;
        v28a[0] += *(uint8_t *)(v9 + 84);
LABEL_43:
        v4 += *(uint8_t *)(v9 + 84);
      }
    }
    else
    {
      if ( (uint16_t)v7 > 0x12u )
      {
        if ( (uint16_t)v7 < 0x1Du )
        {
          if ( v7 == 20 )
            v28a[8] += *(uint8_t *)(11 * (int16_t)v6 + combatUnits_192864 + 313 * i + 84);
          goto LABEL_44;
        }
        if ( (uint16_t)v7 <= 0x1Du )
        {
          v9 = 11 * (int16_t)v6 + 313 * i + combatUnits_192864;
          v28a[4] += 4 * *(uint8_t *)(v9 + 84);
        }
        else if ( (uint16_t)v7 <= 0x1Eu )
        {
          v9 = 11 * (int16_t)v6 + 313 * i + combatUnits_192864;
          v28a[5] += 4 * *(uint8_t *)(v9 + 84);
        }
        else
        {
          if ( v7 != 31 )
            goto LABEL_44;
          v9 = 11 * (int16_t)v6 + 313 * i + combatUnits_192864;
          v28a[6] += 4 * *(uint8_t *)(v9 + 84);
        }
        goto LABEL_43;
      }
      v28a[7] += *(uint8_t *)(11 * (int16_t)v6 + combatUnits_192864 + 313 * i + 84);
    }
LABEL_44:
    if ( (int16_t)++v6 >= 8 )
      goto LABEL_45;
  }
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 17F6C1: using guessed type int16_t word_17F6C1;
// 17F819: using guessed type int16_t word_17F819[];
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0002B7CC) --------------------------------------------------------
int sub_2B7CC( int a1, int a2, int a3, int a4, int16_t *a5, int a6)
{
  int v8; // eax
  int16_t v9; // dx
  int v10; // ebx
  int v11; // ebx
  int v12; // ecx
  int64_t v13; // rax
  int16_t v14; // bx
  int v15; // eax
  int v16; // ebx
  int v17; // [esp+0h] [ebp-24h]
  int16_t v18; // [esp+4h] [ebp-20h]
  int v19; // [esp+8h] [ebp-1Ch]
  int16_t v20; // [esp+Ch] [ebp-18h]
  int16_t v22; // [esp+14h] [ebp-10h]
  int16_t v23; // [esp+18h] [ebp-Ch]
  int16_t v25; // [esp+20h] [ebp-4h]

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v8 = combatUnits_192864 + 313 * a1 + 11 * a2;
  v22 = *(_WORD *)(v8 + 86);
  v20 = *(_WORD *)(v8 + 82);
  if ( a6 <= -1 )
    v25 = 2;
  else
    v25 = Hook150_1E25C8(a1, *(_WORD *)(combatMissiles_192B14 + 26 * a6 + 9), *(_WORD *)(combatMissiles_192B14 + 26 * a6 + 11));   /* 1.50 02B827 */
  if ( *(uint8_t *)(combatUnits_192864 + 313 * a1 + 32) == combatAttacker_1998AC )
    v9 = combatDefender_19988E;
  else
    v9 = combatAttacker_1998AC;
  v23 = *a5;
  if ( byte_17F80F[28 * a4] != 2 )
  {
    v10 = 2 * v25;
    v17 = 40 - *(int16_t *)((char *)word_17D855 + v10);
    v19 = 313 * a1;
    if ( (int16_t)sub_3DFE0(a4, v9) + v17 - *(int16_t *)(v19 + combatUnits_192864 + 52) >= 95 )
    {
      v18 = 95;
    }
    else
    {
      v11 = 40 - word_17D855[v25];
      v10 = (int16_t)sub_3DFE0(a4, v9) + v11 - *(int16_t *)(v19 + combatUnits_192864 + 52);
      v18 = v10;
    }
    LOWORD(v10) = word_17F819[14 * v20] + word_17F817[14 * v20];
    v12 = 5 * v10;
    if ( (v22 & 0x20) == 0 && (word_17F815[14 * v20] & 4) == 0 && !CombatUnitHasWorkingSystem_4B0D3(a1, 15) )
    {
      v13 = word_17D867[v25];
      v12 = (int16_t)v12 - (int)((int16_t)v12 * ((HIDWORD(v13) ^ v13) - HIDWORD(v13))) / 100;
    }
    v14 = 10 * sub_3E095(a4, 0, v12, 0);
    v15 = (100 - v18) * (int16_t)v12 / 100;
    if ( (int16_t)v15 <= v14 )
    {
      if ( (_WORD)v15 )
        v16 = ((int16_t)v15 + v14 - 1) / (int16_t)v15;
      else
        LOWORD(v16) = 1000;
    }
    else
    {
      LOWORD(v16) = 1;
    }
    if ( (int16_t)(v23 / (int16_t)v16) <= a3 )
    {
      *a5 = 0;
      return v23 / (int16_t)v16;   /* wave 184: 2B9B8 mov edi, eax */
    }
    *a5 = v23 - a3 * v16;
    return a3;   /* wave 184: 2B9CC mov edi, [var_8] */
  }
  return 0;   /* wave 184: 2B7F8 xor edi, edi */
}
// 17D855: using guessed type int16_t word_17D855[9];
// 17D867: using guessed type int16_t word_17D867[9];
// 17F815: using guessed type int16_t word_17F815[];
// 17F817: using guessed type int16_t word_17F817[];
// 17F819: using guessed type int16_t word_17F819[];
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;


//----- (0002B9E3) --------------------------------------------------------
int16_t sub_2B9E3( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  return *(uint8_t *)(11 * a2 + combatUnits_192864 + 313 * a1 + 84);
}
// 192864: using guessed type int combatUnits_192864;


//----- (0002BA5E) --------------------------------------------------------
int sub_2BA5E( int a1)
{
  int v2; // esi
  int16_t i; // bx
  int v4; // eax
  int16_t j; // cx
  int16_t v7; // [esp+4h] [ebp-4h]

  v2 = 0;
  for ( i = 0; i < numCombatUnits_1998C0; ++i )
  {
    v4 = 313 * i + combatUnits_192864;
    if ( !*(_BYTE *)(v4 + 36) && !*(_BYTE *)(v4 + 176) )
    {
      LOWORD(v4) = *(uint8_t *)(v4 + 32);
      if ( (_WORD)v4 == a1 )
      {
        for ( j = 0; j < 8; ++j )
        {
          v7 = *(_WORD *)(combatUnits_192864 + 313 * i + 11 * j + 82);
          v4 = 28 * v7;
          if ( !byte_17F80F[v4] || v7 == 19 )
          {
            LOWORD(v4) = sub_2B9E3(i, j);
            v2 += v4;
          }
        }
      }
    }
    ServiceAudioTick_FE8BE(v4, 0, 0, 0);
  }
  return v2;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0002BB06) --------------------------------------------------------
int sub_2BB06( int a1, int a2)
{
  int v2; // ebx
  int16_t v4; // ax
  int v5; // edi
  int16_t v6; // si
  int16_t i; // ax
  int v7; // ecx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 0;
  if ( a1 )
  {
    v7 = 313 * a1 + combatUnits_192864;   /* wave 184: 2BB1D, the 16-bit sums on bx */
    v2 = (int16_t)((int16_t)sub_36B64(a1) + *(int16_t *)(v7 + 194) + *(int16_t *)(v7 + 170)
                 - *(int16_t *)(v7 + 192));
    v2 += sub_494A8(a1, a2);   /* wave 184: 2BB48 add ebx, eax */
  }
  else
  {
    v4 = GetBestArmor_5685F(*(uint8_t *)(combatUnits_192864 + 32));
    v5 = (g_orion150 ? *(int16_t *)Hook150_Eseg(0x23CD3E) : 100)   /* 1.50 02BB65, 02BB6A: sub_1E4ACB */
       * (*(int16_t *)((char *)&word_17F642 + 15 * v4) + 100) / 100;
    v6 = GetCombatColonyDefenseFlags_3A142(100, a2);
    for ( i = 0; i < 4; ++i )
    {
      if ( ((1 << i) & v6) != 0 )
        v2 += v5;
    }
  }
  return v2;   /* wave 184: 2BB9A mov eax, ebx */
}
// 17F642: using guessed type int16_t word_17F642;
// 192864: using guessed type int combatUnits_192864;


//----- (0002BBA1) --------------------------------------------------------
int sub_2BBA1( int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax
  int i; // esi
  int v6; // eax
  int16_t v7; // ax
  int16_t v8; // bx
  int16_t j; // di
  int v10; // eax
  int k; // esi
  _BYTE *v12; // eax
  int16_t v13; // dx
  int v14; // eax
  int v15; // ebx
  unsigned int v16; // eax
  int16_t v17; // [esp+0h] [ebp-1D0h]
  _WORD v18[210]; // [esp+4h] [ebp-1CCh]
  int v19; // [esp+1A8h] [ebp-28h]
  int v20; // [esp+1ACh] [ebp-24h]
  int v21; // [esp+1B0h] [ebp-20h]
  int v22; // [esp+1B4h] [ebp-1Ch]
  int v23; // [esp+1B8h] [ebp-18h]
  int v24; // [esp+1BCh] [ebp-14h]
  int v25; // [esp+1C0h] [ebp-10h]
  int v26; // [esp+1C4h] [ebp-Ch]
  int v27; // [esp+1C8h] [ebp-8h]
  int v28; // [esp+1CCh] [ebp-4h]

  v17 = a1;   /* wave 181: v17 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v27 = 0;
  v23 = 0;
  v21 = 0;
  v22 = 0;
  v20 = 0;
  if ( a1 < 8 && players_197F98[a1].objective != 100 && word_1998C8 == 1 )
  {
    v4 = sub_42A61(a1);   /* wave 184: 2BC06 test ax, ax */
    if ( !v4 )
    {
      for ( i = 0; (int16_t)i < numCombatUnits_1998C0; ++i )
      {
        if ( (_WORD)i || (uint16_t)GetCombatColonyDefenseFlags_3A142(a4, i) )
        {
          v6 = combatUnits_192864 + 313 * (int16_t)i;
          if ( !*(_BYTE *)(v6 + 36) && !*(_BYTE *)(v6 + 176) )
          {
            v7 = sub_2BB06(i, i);   /* wave 184: 2BC4C result */
            v8 = v7;
            v18[(int16_t)i] = v7;
            if ( !(_WORD)i )
              v8 = 3 * v7;
            if ( *(uint8_t *)(313 * (int16_t)i + combatUnits_192864 + 32) == v17 )
              v20 += v8;
            else
              v21 += v8;
          }
        }
      }
      for ( j = 0; j < numCombatUnits_1998C0; ++j )
      {
        v10 = combatUnits_192864 + 313 * j;
        if ( !*(_BYTE *)(v10 + 36) && !*(_BYTE *)(v10 + 176) )
        {
          v24 = 0;
          v26 = -1;
          for ( k = 0; (int16_t)k < numCombatUnits_1998C0; ++k )
          {
            if ( (_WORD)k || (uint16_t)GetCombatColonyDefenseFlags_3A142(a4, k) )
            {
              v12 = (_BYTE *)(combatUnits_192864 + 313 * (int16_t)k);
              if ( !v12[36] && !v12[176] && v12[32] != *(_BYTE *)(combatUnits_192864 + 313 * j + 32) )
              {
                v25 = 0;
                v28 = 0;
                do
                {
                  v13 = v28;
                  v19 = (int16_t)k;
                  a4 = 0;
                  ++v28;
                  v25 += sub_289C4(j, v13, k, 0, 0);
                }
                while ( (int16_t)v28 < 8 );
                v14 = 2 * v19;
                if ( (int16_t)v25 > (int16_t)v18[v19] )
                {
                  LOWORD(v14) = v18[v19];
                  v25 = v14;
                }
                if ( (int16_t)v25 > (int16_t)v24 )
                {
                  v24 = v25;
                  v26 = k;
                }
              }
            }
          }
          if ( (int16_t)v24 > 0 )
          {
            v18[(int16_t)v26] -= v24;
            if ( *(uint8_t *)(313 * j + combatUnits_192864 + 32) == v17 )
              v22 += (int16_t)v24;
            else
              v23 += (int16_t)v24;
          }
        }
      }
      if ( v21 )
        v15 = 100 * v22 / v21;
      else
        v15 = -1294967296;
      if ( v20 )
        v16 = 100 * v23 / v20;
      else
        v16 = -1294967296;
      if ( (unsigned int)v16 > (unsigned int)(5 * v15) )   /* wave 184: 2BE14 jbe */
        v27 = 1;
    }
  }
  return v27;   /* wave 184: 2BE1D mov eax, [var_8] */
}
// 192864: using guessed type int combatUnits_192864;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998C8: using guessed type int16_t word_1998C8;


//----- (0002BE25) --------------------------------------------------------
int sub_2BE25( int a1)
{
  int v1; // esi
  int16_t i; // bx
  int v3; // eax
  int16_t j; // cx
  int16_t v6; // [esp+Ch] [ebp-8h]
  int16_t v7; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  v1 = 0;
  for ( i = 0; i < numCombatUnits_1998C0; ++i )
  {
    v3 = combatUnits_192864 + 313 * i;
    if ( !*(_BYTE *)(v3 + 36) && !*(_BYTE *)(v3 + 176) )
    {
      LOWORD(v3) = *(uint8_t *)(v3 + 32);
      if ( (_WORD)v3 == a1 )
      {
        for ( j = 0; j < 8; ++j )
        {
          v6 = *(_WORD *)(11 * j + 313 * i + combatUnits_192864 + 82);
          v3 = 28 * v6;
          if ( !byte_17F80F[v3] || v6 == 19 )
          {
            v7 = 0;
            if ( (word_17F815[14 * *(int16_t *)(11 * j + 313 * i + combatUnits_192864 + 82)] & 4) != 0
              || CombatUnitHasWorkingSystem_4B0D3(i, 15)
              || (*(_BYTE *)(11 * j + 313 * i + combatUnits_192864 + 86) & 0x20) != 0 )
            {
              v7 = 1;
            }
            if ( v7 && CombatUnitHasWorkingSystem_4B0D3(i, 25)
              || (v3 = 11 * j, (*(_BYTE *)(combatUnits_192864 + 313 * i + v3 + 86) & 2) != 0)
              || v6 == 19 )
            {
              LOWORD(v3) = sub_2B9E3(i, j);
              v1 += v3;
            }
          }
        }
      }
    }
    ServiceAudioTick_FE8BE(v3, 0, 0, 0);
  }
  return v1;   /* wave 181: tail loc_2BAFD `mov     eax, esi` */
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 17F815: using guessed type int16_t word_17F815[];
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0002BF73) --------------------------------------------------------
/* wave 184: written from asm 2BF73-2C128 (Hex-Rays failed) - a1 = eax ship, a2 = edx target,
   a3 = ebx action (1 = sub_37308, 2 = sub_37DA8) */
int sub_2BF73(int a1, int a2, int a3)
{
  int16_t vC = (int16_t)a1;   // [ebp-0Ch] push eax
  int16_t v_di = (int16_t)a2; // edi
  int16_t v_si = (int16_t)a3; // esi
  int v4;                     // [ebp-4]
  int v8;                     // [ebp-8] (sub_37308 gets its address)
  int16_t v_cx;               // cx
  uint8_t *v_s;

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( !v_si )
    return a1;   /* 2BF82 jz locret_2C124 (eax = a1) */
  v4 = Hook150_1E0C69(vC, v_di);   /* 1.50 02BF90 */
  v_cx = CombatUnitHasWorkingSystem_4B0D3(vC, 35) ? Hook150_CodeDw(0x2BFAA, 4) : Hook150_CodeDw(0x2BFB1, 1);   /* 2BF9F */
  v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * vC);
  v8 = (int16_t)(v_s[175] / 2);
  if ( !(int16_t)v8 )
    v8 = 1;
  v_s[175] -= (uint8_t)v8;   /* 2BFF7 */
  if ( v_cx == Hook150_CodeByte(0x2C000, 4)
    && ((g_orion150 ? (int16_t)v4 > Hook150_CodeByte(0x2C007, 1) : (int16_t)v4 != 1) || *(int16_t *)(intptr_t)(combatUnits_192864 + 313 * v_di + 59) > 0)   /* 1.50 02C008 */
    && (uint16_t)CombatUnitHasWorkingSystem_4B0D3(v_di, 7) )
  {
    v8 = (int16_t)((int16_t)v8 / 3);   /* 2C035 cwd; idiv bx */
    if ( (int16_t)v8 <= 0 )
      v_si = 0;
  }
  if ( word_1998CE && (v_si == 1 || v_si == 2) && word_199908 != currentPlayer_19999C )   /* 2C045 */
    sub_42B0F(word_199908, 10015, v_di, (int16_t)v8, v_si);
  if ( v_si == 1 )
  {
    sub_388B8(vC);
    sub_37308(vC, v_di, (int)(intptr_t)&v8, 0);   /* 2C0A5 ebx = &var_8 */
    *(uint8_t *)(intptr_t)(combatUnits_192864 + 313 * vC + 175) += (uint8_t)v8;
  }
  else if ( v_si == 2 )
  {
    sub_388B8(vC);
    sub_388E7(v_di);   /* 2C0D2 eax = edx = di */
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_di);
    sub_37DA8(vC, v_di, (int16_t)v8, (int16_t)(20 * v_s[33]), (int16_t)(20 * v_s[34]));
  }
  word_1998E8 = 0;
  if ( word_1998CE )
    return sub_3FBFE(1);
  return 0;
}


//----- (0002C129) --------------------------------------------------------
int sub_2C129_131( int a1, int a2)
{
  int v4; // ebx
  int v5; // eax
  int v6; // edx
  int v7; // esi
  char v8; // bl
  int v9; // eax
  int16_t v10; // ax
  int16_t v11; // ax
  int16_t v12; // ax
  int16_t v13; // dx
  int16_t v14; // ax
  int v15; // eax
  int v16; // edx
  int v17 = 0; // eax
  int v18; // eax
  int v19; // edx
  int v20; // eax
  int v21; // edx
  _BYTE v23[56]; // [esp+0h] [ebp-2Ah] BYREF - the 55-byte record sub_EC767 fills (a7); v24 = its dword 1
  _BYTE v25[56]; // [esp+38h] [ebp+Eh] BYREF - the other record (a8); v26 = its dword 1
  int v27; // [esp+70h] [ebp+46h]
  int v28; // [esp+74h] [ebp+4Ah]
  int v29; // [esp+78h] [ebp+4Eh]
  int v30; // [esp+7Ch] [ebp+52h]
  int v31; // [esp+80h] [ebp+56h]
  int v32; // [esp+84h] [ebp+5Ah]
  int v33; // [esp+88h] [ebp+5Eh]
  int v34; // [esp+8Ch] [ebp+62h]
  int v35; // [esp+90h] [ebp+66h]
  int v36; // [esp+94h] [ebp+6Ah]
  int v37; // [esp+98h] [ebp+6Eh]
  int v38; // [esp+9Ch] [ebp+72h]
  int v39; // [esp+A0h] [ebp+76h]
  int v40; // [esp+A4h] [ebp+7Ah]
  int v41; // [esp+A8h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v36 = a1;
  v4 = 313 * a1;
  v5 = a2;
  v6 = v4 + combatUnits_192864;
  v7 = 0;
  LOWORD(v6) = *(uint8_t *)(v4 + combatUnits_192864 + 32);
  v8 = 1;
  v41 = v6;
  if ( v5 != -1 )
  {
    v9 = Hook150_1E0C69(v36, v5);   /* 1.50 02C16C; wave 184: 2C16C result */
    v38 = v9;
    if ( CombatUnitHasWorkingSystem_4B0D3(v36, 35) )
      v40 = Hook150_CodeDw(0x2C189, 4);
    else
      v40 = Hook150_CodeDw(0x2C192, 1);
    v37 = 313 * a2;
    v27 = combatUnits_192864;
    if ( *(_BYTE *)(v37 + combatUnits_192864 + 32) > 8u )
      goto LABEL_21;
    v33 = a1;
    v29 = 313 * a1;
    if ( *(_BYTE *)(v29 + v27 + 32) > 8u )
      goto LABEL_21;
    if ( !sub_42A27(a2) )
      goto LABEL_21;
    if ( *(_BYTE *)(v37 + combatUnits_192864 + 64) == 4 )
      goto LABEL_21;
    v10 = sub_388A2(v33);   /* 2C203 */
    if ( v10 )
      goto LABEL_21;
    if ( !a2 )
      goto LABEL_21;
    v29 = combatUnits_192864;
    v30 = v37 + combatUnits_192864;
    v31 = 313 * curCombatUnit_1998F8 + combatUnits_192864;
    if ( *(_BYTE *)(v37 + combatUnits_192864 + 32) == *(_BYTE *)(v31 + 32) )
      goto LABEL_21;
    if ( (int16_t)v38 > (int16_t)v40 )
      goto LABEL_21;
    if ( (int16_t)v40 != Hook150_CodeByte(0x2C25C, 4) )
    {
      v11 = GetCombatUnitSpeed_4528F(a2);   /* wave 184: 2C261 result */
      if ( v11 > 0 )
        goto LABEL_21;
    }
    if ( !*(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 175)
      || (int16_t)v40 == Hook150_CodeByte(0x2C290, 4)
      && ((g_orion150 ? (int16_t)v38 > Hook150_CodeByte(0x2C297, 1) : (_WORD)v38 != 1) || *(int16_t *)(combatUnits_192864 + 313 * a2 + 59) > 0)   /* 1.50 02C298 */
      && ((v32 = a2,
           v31 = 313 * a2 + combatUnits_192864,
           v12 = sub_32A20(a2, a1),
           *(int16_t *)(v31 + 2 * (int16_t)AngleToQuadrant_39DE0(v12) + 41) > 0)
       || CombatUnitHasWorkingSystem_4B0D3(v32, 13)) )
    {
LABEL_21:
      v8 = 0;
    }
    if ( v8 )
    {
      if ( (_WORD)v41 == combatAttacker_1998AC )
        v13 = combatDefender_19988E;
      else
        v13 = combatAttacker_1998AC;
      if ( combatAttacker_1998AC > 8 )
        return 0;
      if ( combatDefender_19988E > 8 )
        return 0;
      v35 = a1;
      v14 = sub_388A2(v35);   /* 2C33A */
      if ( v14 )
      {
        return 0;
      }
      else if ( (_WORD)v41 == 8 )
      {
        return 1;
      }
      else
      {
        v31 = v13;
        v28 = (int16_t)v41;
        sub_EC767(v41, 1, 0, v13, 1, 0, (int16_t *)v23, (int)v25);
        v15 = sub_35FDA(v28);
        v16 = v15;
        LOWORD(v17) = sub_35CAD(v35);
        v39 = v16 + v17 + *(int *)&v23[4];
        v18 = sub_35FDA(v31);
        v19 = v18;
        v20 = sub_360AA(v31);
        v21 = 20 * CombatUnitHasWorkingSystem_4B0D3(a2, 29) + v20 + v19;
        v34 = (int16_t)(*(int *)&v25[4] + v21 + sub_35CAD(a2));
        if ( (int16_t)v39 > v34 - 20 )
        {
          if ( (uint8_t)players_197F98[v28].traits[25] )
            return 2;
          v7 = 1;
          if ( *(_BYTE *)(313 * v35 + combatUnits_192864 + 175) >= *(_BYTE *)(combatUnits_192864 + 313 * a2 + 175)
            && (int16_t)v39 > v34 - 10 )
          {
            return 2;
          }
        }
      }
    }
  }
  return v7;
}
// 192864: using guessed type int combatUnits_192864;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (0002C43A) --------------------------------------------------------
/* wave 184: rewritten from asm 2C43A-2C548 - the combat decision of side a1 (eax):
   0FFh, 0 .. 3 (Hex-Rays lost everything after the calls) */
int sub_2C43A( int a1, int a2)
{
  int16_t v3; // cx - the other side
  int16_t v6; // [ebp-10h]
  int v7; // [ebp-0Ch]
  int v8; // [ebp-8]
  int16_t v9; // [ebp-4]
  int v18, v14, v_di, v_r, v_t;

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( (int16_t)a1 == combatAttacker_1998AC )
    v3 = combatDefender_19988E;
  else
    v3 = combatAttacker_1998AC;
  if ( (int16_t)sub_2BBA1((int16_t)a1, a2, (int16_t)a1, v3) )   /* 2C463 */
    return 255;
  v18 = sub_2B1FD((int16_t)a1, (_WORD *)&v9);
  v7 = sub_2BE25((int16_t)a1);
  v_di = sub_2B1FD(v3, (_WORD *)&v6);
  v14 = sub_2BA5E((int16_t)a1);
  v8 = sub_2BA5E(v3);
  v_r = (int16_t)sub_2BE25(v3);   /* 2C4C3 */
  if ( v_r + (int16_t)v_di < (int16_t)v18 + (int16_t)v7
    && byte_199B4B[(int16_t)a1] != 1
    && byte_199B4B[(int16_t)a1] != 0 )
  {
    v_t = 3 * (int16_t)v8 / 4;   /* 2C4EA */
    if ( v6 > v_t )
    {
      if ( (int16_t)a1 == combatAttacker_1998AC && v6 > 50 )
        return 0;
      return 2;
    }
    return 3;
  }
  if ( (int16_t)v14 > 3 * (int16_t)v8 / 2 )   /* 2C52F */
    return 0;
  return 1;
}
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;


//----- (0002C555) --------------------------------------------------------
int sub_2C555()
{
  int v0; // eax
  void *v1; // eax
  int result; // eax

  word_1998E0 = 0;
  v0 = SetPageOff_124D41();
  DrawCombatScreen_2C6BA(v0);
  if ( word_1998D6 )
    sub_2E98D();
  else
    sub_2E2CD(-1, -1);
  sub_128EDE(401, 362, 489, 374, 0, 199);
  sub_128EDE(401, 379, 488, 467, 0, 199);
  sub_3459E(401, 379);
  word_1998F4 = 666;
  CombatAnimationTick_2F4EE();
  sub_11E718();
  v1 = CopyOffToBack_124DEC();
  result = TogglePagesWithAudio_1077D(v1, 0, 0, 0);
  word_1998E0 = 1;
  return result;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(void);
// 1998D6: using guessed type int16_t word_1998D6;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F4: using guessed type int16_t word_1998F4;


