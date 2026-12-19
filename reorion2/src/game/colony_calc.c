#include <stdarg.h>
#include "orion_common.h"

/* colony output, costs, player totals (0xE0A18 - 0xE408F) */

//----- (000E0A18) --------------------------------------------------------
int sub_E0A18(int a1, int a2, unsigned int a3)
{
  int v3; // ecx
  int v4; // eax

  v3 = (uint8_t)byte_17D806[a1];
  v4 = 25 * a3 + (uint8_t)byte_DD4EB[a2];
  if ( v4 > 100 )
    v4 = 100;
  return (v3 * v4 + 50) / 100;
}


//----- (000E0A49) --------------------------------------------------------
int sub_E0A49(int a1, unsigned int a2)
{
  int result; // eax

  result = a2;
  if ( a1 < 8 && (uint8_t)players_197F98[a1].traits[12] )
  {
    if ( a2 < 5 )
    {
      if ( a2 != 4 )
        return result;
    }
    else
    {
      if ( a2 <= 5 )
        return 9;
      if ( a2 > 6 )
      {
        if ( a2 != 8 )
          return result;
        return 9;
      }
    }
    return 8;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E0A93) --------------------------------------------------------
int sub_E0A93(int a1, unsigned int a2, int a3)
{
  _BOOL1 v5; // al
  int v6; // eax
  int v7; // eax
  int v8; // ebx
  uint8_t v10; // [esp+0h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v5 = a3 < 8 && (uint8_t)players_197F98[a3].traits[23] || a3 == 8;
  v10 = v5;
  v6 = a2;
  if ( a3 < 8 && (uint8_t)players_197F98[a3].traits[12] )
  {
    if ( a2 >= 5 )
    {
      if ( a2 <= 5 )
      {
LABEL_15:
        v6 = 9;
        goto LABEL_16;
      }
      if ( a2 > 6 )
      {
        if ( a2 != 8 )
          goto LABEL_16;
        goto LABEL_15;
      }
      goto LABEL_14;
    }
    if ( a2 == 4 )
    {
      if ( g_orion150 && *Hook150_Eseg(0x23F0A2) == 1 )   /* 1.50 0E0AEC: sub_1E43E4 */
        v6 = 6;
      else
LABEL_14:
        v6 = 8;
    }
  }
LABEL_16:
  v7 = sub_E0A18(a1, v6, v10);
  v8 = v7;
  if ( a3 < 8 && (uint8_t)players_197F98[a3].traits[13] )
    return v7 + (g_orion150 ? (int16_t)Hook150_Eseg(0x23CD44)[a1]   /* 1.50 0E0B3E: sub_1E432A */
                            : (int16_t)(2 * (a1 + 1)));
  return v8;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E0B4F) --------------------------------------------------------
int sub_E0B4F_131(int16_t *a1, int a2)
{
  int v3; // edx
  int v4; // edx
  int v5; // ecx
  char *v6; // edi
  int v7; // edx
  int v8; // esi
  int v9; // eax
  int v10; // ecx
  int v11; // ecx
  int16_t v12; // ax
  _BYTE v13[12]; // [esp+0h] [ebp-Ch] BYREF
  int result = 0; // ecx  (vlna 91)

  v3 = *a1;
  if ( v3 == -1 || (v4 = 361 * v3, v5 = v4 + (uint8_t*)colonies_192B18, *(_BYTE *)(v4 + (uint8_t*)colonies_192B18 + 6)) )
  {
    // PORT (vlna 91): funkce VRACI hodnotu (sirku/max. populaci), IDA ji
    // zahodila a udelala z funkce `void`. asm (loc_E0B75):
    //   call sub_E0A93 / movsx ecx, ax
    //   imul eax, esi, 0EA9h / cmp byte [dword_18FF98+eax+11Ah], 3
    //   jnz loc_E0C16 / add ecx, 5      ; loc_E0C16: mov eax, ecx / retn
    // Volajici `DrawSelectedColonyInfo_C3B3C` z ni bere `%d` do hlasky o kolonii - do vlny 91
    // tam sla neinicializovana lokalka (`variable 'v7' is possibly undefined`).
    result = (int16_t)sub_E0A93(*((uint8_t *)a1 + 5), *((uint8_t *)a1 + 8), a2);
    if ( *((uint8_t*)players_197F98 + 3753 * a2 + 282) == 3 )
      result += 5;
  }
  else
  {
    v6 = (char *)(v4 + (uint8_t*)colonies_192B18);
    if ( *(_BYTE *)(v5 + 10) )
    {
      memset(v13, 0, 10);
      v7 = *(uint8_t *)(v5 + 10);
      v8 = 0;
      v9 = v5 + 4 * v7;
      while ( v7 > 0 )
      {
        v10 = *(_DWORD *)(v9 + 8) & 0xF;
        v9 -= 4;
        --v7;
        v13[v10] = 1;
      }
      v11 = 10;
      do
      {
        if ( v13[--v11] )
        {
          v12 = sub_E0C1D(v6, v11);
          if ( v8 < v12 )
            v8 = v12;
        }
      }
      while ( v11 > 0 );
      result = v8;   /* vlna 91: asm `mov ecx, esi` pred loc_E0C16 */
    }
    else
    {
      result = (int16_t)sub_E0C1D((char *)v5, a2);   /* vlna 91: asm `movsx ecx, ax` */
    }
  }
  return result;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce;
                      vlna 91: v EAX se vraci ECX */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E0C1D) --------------------------------------------------------
int sub_E0C1D_131(char *a1, int a2)
{
  int result; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = (int16_t)sub_E0A93(
                      planets_1930D4[*((int16_t *)a1 + 1)].size,
                      (uint8_t)a1[226],
                      a2);
  if ( players_197F98[*a1].techs[3] == 3 )
    result = (int16_t)result + 5;
  if ( a1[325] )
    result += g_orion150 ? *Hook150_Eseg(0x23CF1A) : 2;   /* 1.50 0E0C5F: sub_1E161B */
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E0C6E) --------------------------------------------------------
int sub_E0C6E(int a1, int a2)
{
  unsigned int v3; // ecx
  int v4; // edx
  _DWORD *v5; // eax

  v3 = a1 + 12;
  v4 = 0;
  v5 = (_DWORD *)(a1 + 12 + 4 * *(uint8_t *)(a1 + 10));
  while ( v3 < (unsigned int)v5 )
  {
    if ( (*--v5 & 0xF) == a2 )
      ++v4;
  }
  return v4;
}


//----- (000E0C9B) --------------------------------------------------------
int8_t sub_E0C9B_131(int a1, int a2)
{
  unsigned int v3; // edi
  int16_t v4; // ax
  int v5; // eax
  _DWORD *v6; // ebx
  int i; // eax
  int v8; // ebx
  int v9; // ecx
  _BYTE v10[44]; // [esp+0h] [ebp-6h] BYREF
  _DWORD v11[10]; // [esp+2Ch] [ebp+26h] BYREF
  _DWORD v12[10]; // [esp+54h] [ebp+4Eh] BYREF
  int v13; // [esp+7Ch] [ebp+76h]
  int v14; // [esp+80h] [ebp+7Ah]
  char v15; // [esp+84h] [ebp+7Eh]

  v3 = a1 + 12;
  memset(v10, 0, 42);
  memset(v12, 0, sizeof(v12));
  memset(v11, -1, sizeof(v11));
  v4 = sub_E0C1D((char *)a1, a2);
  v10[v4] = 1;
  v11[a2] = v4;
  v5 = 4 * *(uint8_t *)(a1 + 10);
  v15 = 0;
  v6 = (_DWORD *)(v3 + v5);
  while ( v3 < (unsigned int)v6 )
  {
    ++v12[*--v6 & 0xF];
    v14 = *v6 & 0xF;
    if ( v11[v14] == -1 )
    {
      v13 = (int16_t)sub_E0C1D((char *)a1, v14);
      v11[*v6 & 0xF] = v13;
      v10[v11[*v6 & 0xF]] = 1;
    }
  }
  for ( i = v11[a2]; i < 42; ++i )
  {
    if ( v10[i] )
    {
      v8 = 10;
      v9 = 0;
      do
      {
        if ( (int)v12[--v8] > 0 && i >= v11[v8] )
          v9 += v12[v8];
      }
      while ( v8 * 4 );
      if ( i <= v9 )
        v15 = 1;
    }
  }
  return v15 == 0;   /* wave 182: 0xE0D8C setz al */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (000E0D98) --------------------------------------------------------
int sub_E0D98(unsigned int a1, int a2)
{
  int v3; // [esp+0h] [ebp-4h] BYREF

  v3 = Hook150_CodeDw(0xE0D9F, 0);
  if ( a1 < 2 )
  {
    if ( a1 == 1 )
      v3 = 500;
  }
  else if ( a1 <= 2 || a1 == 4 && !g_orion150 )   /* 1.50 E0DAE: 4 -> loc_E0DC6 */
  {
    v3 = 100;
  }
  sub_6E1A0(a2, &v3);
  return v3;
}


//----- (000E0DD6) --------------------------------------------------------
int GetBuildItemCost_E0DD6(char *a1, int a2)
{
  int v2; // ebx
  int16_t v3; // ax
  int16_t v4; // ax
  int16_t v5; // ax
  int v7; // [esp+0h] [ebp-Ch] BYREF
  int v8; // [esp+4h] [ebp-8h] BYREF
  int v9; // [esp+8h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 0;
  if ( a2 <= 0 || a2 >= 49 )
  {
    if ( a2 <= -100 )
      return *(int16_t *)(-129 * (a2 + 100) + (uint8_t*)ships_197F9C + 94);
    if ( a2 <= -50 )
      return *(int16_t *)(-99 * (a2 + 50) + 3753 * *a1 + (uint8_t*)players_197F98 + 900);
    if ( (uint16_t)a2 < 0xFFF4u )
    {
      if ( (uint16_t)a2 < 0xFFEFu )
        return v2;
      if ( (uint16_t)a2 <= 0xFFEFu )
      {
        v5 = *a1;
        v9 = 100;
        sub_6E1A0(v5, &v9);
        return v9;
      }
      if ( a2 != -15 )
        return v2;
    }
    else
    {
      if ( (uint16_t)a2 <= 0xFFF4u )
      {
        v4 = *a1;
        v8 = 500;
        sub_6E1A0(v4, &v8);
        return v8;
      }
      if ( (uint16_t)a2 < 0xFFF9u )
      {
        if ( a2 == -11 )
        {
          v3 = *a1;
          v7 = 100;
          sub_6E1A0(v3, &v7);
          return v7;
        }
        return v2;
      }
      if ( (uint16_t)a2 <= 0xFFF9u )
        return 100;
      if ( (uint16_t)a2 > 0xFFFCu )
        return v2;
      if ( g_orion150 )   /* 1.50 0E0F15: sub_1E1121 - words 23E1DA[-a2 - 4] */
        return ((uint16_t *)Hook150_Eseg(0x23E1DA))[-a2 - 4];
    }
    if ( g_orion150 )   /* 1.50 0E0F8A, E0DD9: sub_1E4576 - word 23E1D8, through sub_1E88EF if byte 23F095 */
    {
      int v10 = *(uint16_t *)Hook150_Eseg(0x23E1D8);

      if ( *Hook150_Eseg(0x23F095) == 1 )
        sub_1E88EF(*a1, (_DWORD *)&v10);
      return v10;
    }
    return 50;
  }
  v2 = *(int *)((char *)&dword_17EB45 + 19 * a2);
  if ( (uint16_t)a2 < 0x17u )
  {
    if ( a2 != 8 )
      return v2;
LABEL_16:
    if ( a1[350] )
      v2 -= dword_17EE3D;
    return v2;
  }
  if ( (uint16_t)a2 <= 0x17u )
  {
    if ( a1[334] )
    {
      v2 -= dword_17ED0D;
      return v2;
    }
  }
  else
  {
    if ( (uint16_t)a2 >= 0x29u )
    {
      if ( (uint16_t)a2 > 0x29u )
      {
        if ( a2 == 44 )
          v2 += 250 * planets_1930D4[*((int16_t *)a1 + 1)].terraforms;
        return v2;
      }
      if ( a1[318] )
      {
        v2 -= dword_17EBDD;
        return v2;
      }
      goto LABEL_16;
    }
    if ( a2 != 24 )
      return v2;
  }
  if ( a1[338] )
    v2 -= dword_17ED59;
  return v2;
}
// 17EB45: using guessed type int dword_17EB45;
// 17EBDD: using guessed type int dword_17EBDD;
// 17ED0D: using guessed type int dword_17ED0D;
// 17ED59: using guessed type int dword_17ED59;
// 17EE3D: using guessed type int dword_17EE3D;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (000E0F95) --------------------------------------------------------
int GetCurrentBuildCost_E0F95(int a1)
{
  return GetBuildItemCost_E0DD6((char *)a1, *(_WORD *)(a1 + 277));
}


//----- (000E0FA4) --------------------------------------------------------
int CanCompleteBuildItem_E0FA4(int a1)
{
  int16_t v2; // ax
  int result; // eax
  int16_t v4; // cx

  v2 = GetBuildItemCost_E0DD6((char *)a1, *(_WORD *)(a1 + 277));
  if ( v2 <= *(int16_t *)(a1 + 293) )
    return 1;
  v4 = *(_WORD *)(a1 + 233) - *(uint8_t *)(a1 + 240);
  if ( v4 <= 0 )
    return -1;
  result = (v4 + v2 - *(int16_t *)(a1 + 293) - 1) / v4;
  if ( (int16_t)result <= 0 )
    return 1;
  return result;
}


//----- (000E1002) --------------------------------------------------------
int CalcBuyCost_E1002(char *a1, unsigned int a2, int a3)
{
  int v3; // esi
  int half; // edi
  int tenth; // eax
  int result; // ebx

  /* wave 182: the result (ebx) came back through the shared tail
     0xE0B46 `add ebx, eax` / 0xE0B48 `mov eax, ebx` - the port returned
     nothing, so every build cost was garbage (AI colony choice, BUY). */
  result = 0;
  if ( a2 < 0xFFFFFFDA || a2 > 0xFFFFFFDB && a2 < 0xFFFFFFFD )
  {
    v3 = (int16_t)GetBuildItemCost_E0DD6(a1, (int16_t)a2);
    half = v3 / 2;
    tenth = v3 / 10;
    if ( v3 > a3 )
    {
      if ( half <= a3 )
      {
        result = 2 * (v3 - a3);   /* 0xE1051 */
      }
      else
      {
        result = 2 * (v3 - half);   /* 0xE105D */
        if ( tenth <= a3 )
          result += 5 * (half - a3);   /* 0xE1068 */
        else
          result += 5 * (half - tenth) + 10 * (tenth - a3);   /* 0xE1074 */
      }
    }
  }
  return result;
}


//----- (000E1085) --------------------------------------------------------
int GetColonyBuyCost_E1085(int a1)
{
  return CalcBuyCost_E1002((char *)a1, *(int16_t *)(a1 + 277), *(int16_t *)(a1 + 293));   /* wave 182: eax passes through */
}


//----- (000E109D) --------------------------------------------------------
int BuyColonyProduction_E109D( int a1)
{
  type_colony *v1; // ebx
  int v2; // edx
  int v3; // eax
  int v4; // edx
  int v5; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = &colonies_192B18[a1];
  v2 = 3753 * (int8_t)v1->owner + (uint8_t*)players_197F98;
  v3 = GetColonyBuyCost_E1085((int)(intptr_t)v1);   /* wave 182: 0xE10C1 - BUY paid garbage */
  *(_DWORD *)(v2 + 50) -= v3;
  v4 = v1->buildQueue[0];
  v5 = GetBuildItemCost_E0DD6(((char *)v1), v4);
  LOWORD(v4) = v1->buildProgress;
  result = v5 - v4;
  v1->boughtProgress = result;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E10EA) --------------------------------------------------------
_BOOL1 sub_E10EA( int a1)
{
  type_colony *v1; // ecx
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = &colonies_192B18[a1];
  v2 = CalcBuyCost_E1002(((char *)v1), v1->buildQueue[0], (int16_t)v1->buildProgress);   /* wave 184: E1120 cmp eax - the cost was dropped */
  return v2 <= players_197F98[*((char *)v1)].bc;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E112B) --------------------------------------------------------
char sub_E112B(int a1)
{
  int v1; // eax
  int16_t *v2; // esi
  char v3; // dl
  int16_t *v4; // eax
  int v5; // ebx
  uint8_t v6; // bl

  v1 = 113 * a1 + (uint8_t*)stars_19306C;
  v2 = (int16_t *)(v1 + 74);
  v3 = 0;
  v4 = (int16_t *)(v1 + 84);
  do
  {
    v5 = *--v4;
    if ( v5 != -1 )
    {
      v6 = planets_1930D4[v5].type;
      if ( v6 )
      {
        if ( v6 <= 2u )
          v3 = 1;
      }
    }
  }
  while ( v4 != v2 );
  return v3;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E116F) --------------------------------------------------------
void sub_E116F(int a1)
{
  int v2; // ebx
  int v3; // ecx
  int16_t *v4; // ebx
  int v5; // eax
  int v6; // eax

  if ( !sub_E112B(a1) )
  {
    v2 = 113 * a1;
    v3 = v2 + (uint8_t*)stars_19306C + 74;
    v4 = (int16_t *)(v2 + (uint8_t*)stars_19306C + 84);
    do
    {
      v5 = *--v4;
      if ( v5 != -1 )
      {
        v6 = planets_1930D4[v5].colony;
        if ( v6 != -1 )
          RemoveBuildItemFromQueue_B206F(v6, 48);
      }
    }
    while ( v4 != (int16_t *)v3 );
  }
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E11BC) --------------------------------------------------------
int8_t CanColonyBuild_E11BC(char *a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  /* wave 182: rewritten from the asm (0xE11BC..0xE1834). Can colony a1 build
     item a2: 0 = no, 1 = yes, 2 = not now (already there / not needed).
     Hex-Rays had lost the whole decision tree and the result (al). */
  int16_t id = (int16_t)a2;
  uint8_t *pl = (uint8_t *)players_197F98 + 3753 * a1[0];
  uint8_t *p17 = (uint8_t *)planets_1930D4 + 17 * *(int16_t *)(a1 + 2);
  uint8_t *star;
  int8_t r = 0;
  int i;

  if ( id > 0 && id < 49 )
  {
    /* 0xE11ED: the technology must be known and the building not built yet */
    if ( pl[*(int16_t *)((char *)&word_17EB43 + 19 * id) + 0x117] != 3 )
      return 0;
    if ( a1[id + 0x136] )
      return 0;
    switch ( id )
    {
      case 1:   /* 0xE15F9: all population units of one race */
      {
        uint32_t *p = (uint32_t *)(a1 + 12) + (uint8_t)a1[10];
        int first = -1;
        while ( p > (uint32_t *)(a1 + 12) )
        {
          --p;
          if ( ((uint8_t *)p)[1] & 4 )
            return 1;
          if ( (*p & 0xF) >= 8 )
            continue;
          if ( first == -1 )
            first = *p & 0xF;
          else if ( first != (int)(*p & 0xF)
                 && !(g_orion150 && *Hook150_Eseg(0x23F0D9) == 1   /* 1.50 0E164B: sub_1E4EB2 */
                      && *((char *)players_197F98 + 3753 * a1[0] + 0x89F) == 5)
                 && *((char *)players_197F98 + 3753 * a1[0] + 0x89F) / 2 != 3 )
            return 1;
        }
        return 2;
      }
      case 14:  /* 1.50 E12CE: jbe loc_E14DE (1.31: loc_E137F) */
        if ( !g_orion150 )
          return 1;
        /* fall through */
      case 3:   /* 0xE14DE: every own colony in the system has it or can get it */
        star = (uint8_t *)stars_19306C + 113 * p17[2];
        r = 1;
        for ( i = 4; i >= 0; --i )
        {
          int16_t slot = *(int16_t *)(star + 0x4A + 2 * i);
          int16_t col;
          uint8_t *other;
          if ( slot == -1 )
            continue;
          col = planets_1930D4[slot].colony;
          if ( col == -1 )
            continue;
          other = (uint8_t *)colonies_192B18 + 361 * col;
          if ( other[0] != (uint8_t)a1[0] )
            continue;
          if ( other[id + 0x136] || (int16_t)sub_AFE0C(col, g_orion150 ? id : 3) >= 1 )   /* 1.50 0E1504, E1550: edx = id */
            r = 2;
        }
        return r;
      case 5:
      case 32:  /* 0xE14D2 */
        return a1[0x143] ? 0 : 1;
      case 8:   /* 0xE14AD */
        return a1[0x15F] ? 0 : 1;
      case 9:   /* 0xE1330 */
        if ( *((char *)players_197F98 + 3753 * a1[0] + 0x89F) / 2 == 3 )
          return 0;
        if ( g_orion150 && *(int16_t *)(pl + 0x29) == -1 )   /* 1.50 0E1355: sub_1E4BCB */
          return 1;
        return *((uint8_t *)colonies_192B18 + 361 * planets_1930D4[*(int16_t *)(pl + 0x29)].colony + 0x13F) ? 0 : 1;
      case 11:  /* 0xE1394: a free (unowned) orbit in the system */
      {
        int8_t seen = 0;
        star = (uint8_t *)stars_19306C + 113 * p17[2];
        for ( i = 4; i >= 0; --i )
        {
          int16_t slot = *(int16_t *)(star + 0x4A + 2 * i);
          uint8_t *o;
          if ( slot == -1 )
            continue;
          o = (uint8_t *)planets_1930D4 + 17 * slot;
          if ( o[4] != 3 )
            continue;
          seen = 1;
          if ( *(int16_t *)o == -1 )
            return 1;
        }
        return seen ? 2 : 0;
      }
      case 17:  /* 0xE1425 */
        return (uint8_t)a1[0xE2] == 8 ? 1 : 0;
      case 18:  /* 0xE12E6 */
        return 0;
      case 20:
      case 31:  /* 0xE1477 */
        return *((char *)players_197F98 + 3753 * a1[0] + 0x89F) / 2 == 3 ? 0 : 1;
      case 24:  /* 0xE14C6 */
        return a1[0x14D] ? 0 : 1;
      case 25:  /* 0xE156D: a race of the population that needs it */
      {
        uint32_t *p = (uint32_t *)(a1 + 12) + (uint8_t)a1[10];
        uint8_t kind = p17[6];
        r = 2;
        while ( p > (uint32_t *)(a1 + 12) )
        {
          uint8_t *race;
          --p;
          if ( (*p & 0xF) >= 8 )
            continue;
          race = (uint8_t *)players_197F98 + 3753 * (*p & 0xF);
          if ( kind == 0 && !race[0x8A9] )
            r = 1;
          else if ( kind == 1 && race[0x8A9] )
            r = 1;
          else if ( kind == 2 && !race[0x8AA] )
            r = 1;
        }
        return r;
      }
      case 28:  /* 0xE14B9 */
        if ( a1[0x14E] )
          return 0;
        return a1[0x14D] ? 0 : 1;
      case 37:  /* 0xE1432 */
        if ( p17[0x10] & 2 )
          return 0;
        return (uint8_t)a1[0xE2] >= 3 && (uint8_t)a1[0xE2] <= 9 ? 1 : 0;
      case 40:  /* 0xE14A0 */
        if ( a1[0x13E] )
          return 0;
        return a1[0x15F] ? 0 : 1;
      case 44:  /* 0xE1465 */
        return (uint8_t)a1[0xE2] >= 2 && (uint8_t)a1[0xE2] <= 7 ? 1 : 0;
      case 46:  /* 0xE1386 */
        if ( g_orion150 )   /* 1.50 0E1386: sub_1E2EAF - byte 23F0D8 is the climate limit */
        {
          int8_t lim = *(int8_t *)Hook150_Eseg(0x23F0D8);

          if ( !a1[0xDD] )
            return 2;
          if ( lim == 1 )
            return (int8_t)a1[0xE2] == lim ? 2 : 1;
          return (int8_t)a1[0xE2] < lim ? 2 : 1;
        }
        return a1[0xDD] ? 1 : 2;
      case 48:  /* 0xE1407 */
        return sub_E112B(p17[2]);
      default:  /* 0xE137F */
        return 1;
    }
  }
  if ( id <= -50 )
  {
    /* 0xE1681: ship designs (-100..-51 = player designs, <= -100 = ships) */
    uint8_t *rec;
    if ( !*(int16_t *)(pl + 0x324) || !pl[0x5A0] )
      return 0;
    if ( id > -100 )
      rec = pl + 0x326 + -99 * (id + 50);
    else
      rec = (uint8_t *)ships_197F9C + -129 * (id + 100);
    switch ( rec[0x11] )
    {
      case 0:   /* 0xE16F0 */
        if ( rec[0x10] < 2 )
          return 1;
        if ( !a1[0x15E] && !a1[0x13E] && !a1[0x15F] )
          return 0;
        if ( rec[0x10] == 4 )
          return pl[0x1D1] == 3;
        if ( rec[0x10] == 5 )
          return pl[0x14E] == 3;
        return 1;
      case 1:   /* 0xE1757 */
        return pl[0x140] == 3;
      case 2:   /* 0xE1760 */
        return a1[0x14C] && pl[0x1D4] == 3 ? 1 : 0;
      case 4:   /* 0xE177D */
        return pl[0x184] == 3;
      default:
        return 0;
    }
  }
  /* 0xE1786: special items (unsigned 16-bit compare of the id) */
  switch ( id )
  {
    case -7:   /* 1.50 0E178C: sub_1E29C4 */
      if ( g_orion150 )
        return pl[0x1BD] == 3;
      return 1;
    case -38:
    case -37:
    case -3:
    case -2:
    case -1:
      return 1;
    case -15:  /* 0xE17DF */
      return pl[0x15C] == 3;
    case -6:   /* 0xE1813 */
      if ( pl[0x11E] != 3 )
        return 0;
      return sub_E0C9B((int)a1, 8) ? 1 : 2;
    case -5:   /* 0xE180A */
      if ( pl[0x11F] != 3 )
        return 0;
      return sub_E0C9B((int)a1, 8) ? 1 : 2;
    case -4:   /* 0xE17EB */
      if ( pl[0x11D] != 3 )
        return 0;
      return sub_E0C9B((int)a1, 8) ? 1 : 2;
    default:
      return 0;
  }
}
// 17EB43: using guessed type int16_t word_17EB43;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (000E1839) --------------------------------------------------------
void sub_E1839(char *a1)
{
  char *v2; // eax
  _BOOL1 v3; // al
  int v4; // ebx
  int v5; // edx
  int v6; // edi
  int v7; // esi
  int v8; // eax
  int v9; // ebx
  int v10; // eax
  int v11; // edi
  int v12; // eax
  char *v13; // edi
  char *v14; // esi
  int v15; // ebx
  char *v16; // eax
  int i; // ebx
  int v18; // edi
  char *v19; // ebx
  int v20; // eax
  int v21; // ebx
  char *j; // edi
  int v23; // esi
  type_player *v24; // eax
  char v25; // zf
  int v26; // eax
  int v27; // eax
  _BYTE v28[12]; // [esp+0h] [ebp-58h] BYREF
  _BYTE v29[12]; // [esp+Ch] [ebp-4Ch] BYREF
  int v30; // [esp+18h] [ebp-40h]
  int v31; // [esp+1Ch] [ebp-3Ch]
  int v32; // [esp+20h] [ebp-38h]
  int v33; // [esp+24h] [ebp-34h]
  int v34; // [esp+28h] [ebp-30h]
  int v35; // [esp+2Ch] [ebp-2Ch]
  int v36; // [esp+30h] [ebp-28h]
  int v37; // [esp+34h] [ebp-24h]
  int v38; // [esp+38h] [ebp-20h]
  int v39; // [esp+3Ch] [ebp-1Ch]
  int v40; // [esp+40h] [ebp-18h]
  int v41; // [esp+44h] [ebp-14h]
  int v42; // [esp+48h] [ebp-10h]
  int v43; // [esp+4Ch] [ebp-Ch]
  _BOOL1 v44; // [esp+50h] [ebp-8h]
  _BOOL1 v45; // [esp+54h] [ebp-4h]

  v43 = (uint8_t)a1[10];
  if ( !v43 )
  {
    memset(a1 + 200, 0, 20);
    v2 = a1 + 180;
LABEL_3:
    memset(v2, 0, 20);
LABEL_88:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
  }
  if ( IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
  {
    v2 = a1 + 200;
    goto LABEL_3;
  }
  v45 = IsEvent17AtColony_23509((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
  v3 = IsEvent16AtColony_234B8((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361);
  v4 = *(int16_t *)(a1 + 231) + *(int16_t *)(a1 + 243);
  v5 = (uint8_t)a1[252];
  v44 = v3;
  v33 = v5;
  v6 = (uint8_t)a1[256];
  v32 = (uint8_t)a1[253];
  v7 = (uint8_t)a1[257];
  v40 = (uint8_t)a1[254];
  v8 = *(int16_t *)(a1 + 233);
  v34 = (uint8_t)a1[255];
  v9 = 2 * v4;
  v42 = (uint8_t)a1[258];
  v10 = 2 * v8;
  v41 = (uint8_t)a1[259];
  while ( v9 > 0 && v33 > 0 )
  {
    --v33;
    --v9;
  }
  while ( v9 > 0 && v32 > 0 )
  {
    --v32;
    --v9;
  }
  while ( v9 > 0 && v40 > 0 )
  {
    --v40;
    --v9;
  }
  while ( v9 > 0 && v34 > 0 )
  {
    --v34;
    --v9;
  }
  while ( v10 > 0 && v6 > 0 )
  {
    --v10;
    --v6;
  }
  while ( v10 > 1 && v7 > 1 )
  {
    v10 -= 2;
    v7 -= 2;
  }
  while ( v10 > 0 && v42 > 0 )
  {
    --v42;
    --v10;
  }
  while ( v10 > 0 && v41 > 0 )
  {
    --v41;
    --v10;
  }
  v11 = v33 + v6;
  memset(a1 + 200, 0, 20);
  if ( v11 <= 0 )
    *(_WORD *)&a1[2 * *a1 + 200] = 0;
  else
    *(_WORD *)&a1[2 * *a1 + 200] = -25 * v11;
  if ( v7 <= 0 )
    *((_WORD *)a1 + 108) = 0;
  else
    *((_WORD *)a1 + 108) = -500 * v7;
  v12 = v42 + v41 + v32 + v40;
  if ( v12 <= 0 )
  {
    v16 = a1;
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( i != *a1 )
        *((_WORD *)v16 + 100) = 0;
      v16 += 2;
    }
  }
  else
  {
    v13 = a1;
    v14 = a1;
    v15 = 0;
    v37 = -25 * v12;
    while ( v15 < numPlayers_199998 )
    {
      if ( v15 != *a1 )
      {
        v36 = v37
            * ((uint8_t)v13[260] + (uint8_t)v13[268])
            / ((uint8_t)a1[258] + (uint8_t)a1[259] + (uint8_t)a1[253] + (uint8_t)a1[254]);
        *((_WORD *)v14 + 100) += v36;
      }
      ++v13;
      v14 += 2;
      ++v15;
    }
  }
  if ( v34 <= 0 )
    *((_WORD *)a1 + 109) = 0;
  else
    *((_WORD *)a1 + 109) = -25 * v34;
  memset(v28, 0, 10);
  v18 = v43;
  memset(v29, 0, 10);
  v19 = &a1[4 * v18];
  while ( v18 > 0 )
  {
    v20 = *((_DWORD *)v19 + 2) & 0xF;
    v19 -= 4;
    ++v28[v20];
    --v18;
    if ( (v19[13] & 4) != 0 )
      ++v29[*((_DWORD *)v19 + 3) & 0xF];
  }
  v21 = numPlayers_199998;
  v38 = 3753 * numPlayers_199998;
  for ( j = &a1[2 * numPlayers_199998]; ; *((_WORD *)j + 100) += v30 )
  {
    do
    {
      if ( v21 <= 0 )
        goto LABEL_88;
      --v21;
      v38 -= 3753;
      j -= 2;
    }
    while ( !v28[v21] );
    v35 = (int16_t)sub_E0C1D(a1, v21);
    if ( v35 <= v43 )
    {
      v30 = 0;
      continue;
    }
    v39 = GetColonyLeader_DD9F2(a1);
    v23 = *(char *)((uint8_t*)players_197F98 + v38 + 2208) + 100;
    v24 = &players_197F98[*a1];
    v31 = 0;
    /* wave 183: sub_16946E() removed - IDA artifact, not in the original */
    if ( g_orion150 )   /* 1.50 E1B98: call sub_16946E (cave) - add esi, imm at 169482 set by the config (1F689E) */
      v23 += Hook150_CodeDword(0x169482);
    if ( v24->techs[193] == 3 )   /* wave 184: E1B98 cmp byte [eax+1D8h], 3 - v25 was never set */
    {
      v23 += 50;
    }
    else if ( v24->techs[107] == 3 )
    {
      v23 += 25;
    }
    if ( v39 != -1 )
    {
      v26 = leaders_1930DC + 59 * v39;
      if ( (*(_BYTE *)(v26 + 43) & 8) != 0 )
      {
        v27 = 15 * ((int16_t)GetLeaderLevelForPlayer_94951(v39) + 1);
LABEL_69:
        v23 += v27;
        goto LABEL_70;
      }
      if ( (*(_BYTE *)(v26 + 43) & 4) != 0 )
      {
        v27 = 10 * ((int16_t)GetLeaderLevelForPlayer_94951(v39) + 1);
        goto LABEL_69;
      }
    }
LABEL_70:
    if ( a1[320] )
      v31 += 100 * (uint8_t)v28[v21] / v43;
    if ( v45 )
      v23 += 100;
    if ( v44 )
      v23 -= 200;
    if ( *(int16_t *)(a1 + 277) == -3 )
    {
      v36 = *(int16_t *)(a1 + 233);
      v23 += 40 * (v36 - (uint8_t)a1[240]) / v43;
    }
    if ( v21 == *a1 || !v29[v21] )
    {
      v36 = 3753 * *a1;
      if ( *(_BYTE *)(v36 + (uint8_t*)players_197F98 + 40) != 100 )
        v23 += (uint8_t)difficulty_199CB0;
    }
    else if ( v23 > 0 && !a1[303] )
    {
      v36 = (uint8_t)v28[v21];
      v23 = v23 * (v36 - (uint8_t)v29[v21]) / v36;
    }
    v30 = v23 * ISqrt_134C92(2000 * (uint8_t)v28[v21] * (v35 - v43) / v35) / 100 + v31;
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000E1CED) --------------------------------------------------------
int UpdateColonyClimate_E1CED(char *a1)
{
  char v2; // al
  int result; // eax

  v2 = planets_1930D4[*((int16_t *)a1 + 1)].climate;
  a1[226] = v2;
  if ( v2 == 1 && (a1[333] || a1[334] || a1[338]) )
    a1[226] = 2;
  if ( g_orion150 )   /* 1.50 0E1D32: sub_1E40E1 - byte 23F0B8 = building that makes a climate 0 planet 2 */
  {
    uint8_t b = *Hook150_Eseg(0x23F0B8);

    if ( b && !v2 && a1[0x136 + b] )
      a1[226] = 2;
  }
  result = sub_DE03E((int)a1, *a1, 0);
  if ( (_WORD)result )
    a1[224] = -1;
  else
    a1[224] = 0;
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E1D59) --------------------------------------------------------
void RecalculateColony_E1D59(char *a1)
{
  char v2; // al
  int v3; // edx
  int16_t v4; // ax

  memset(a1 + 239, 0, 4);
  a1[221] = sub_DE03E((int)a1, *a1, 0);
  UpdateColonyClimate_E1CED(a1);
  v2 = sub_DEC95((int)a1, *a1, 0);
  v3 = *a1;
  a1[222] = v2;
  a1[223] = sub_DFDC6((int)a1, v3, 0);
  sub_DDB25(a1, 0);
  sub_DF546((uint8_t *)a1);
  sub_DEE1B(a1, 0);
  sub_DE664((int)a1, 0);
  sub_DEB4B((uint8_t *)a1);
  sub_DF66F((int)a1);
  v4 = (uint8_t)a1[240];
  if ( v4 >= *(int16_t *)(a1 + 233) )
    v4 = *(_WORD *)(a1 + 233);
  *(_WORD *)(a1 + 245) = v4;
  sub_DFF74((int)a1, 0);
  sub_E08F6(a1);
  sub_E03F1(a1, 0);
  sub_E094F((int)a1);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (000E1E1F) --------------------------------------------------------
char UpdateColonyMainOutput_E1E1F(int a1)
{
  int16_t v2; // dx
  int16_t v3; // cx
  int16_t v4; // ax
  int16_t v5; // si
  int v6; // eax
  char v8; // [esp+0h] [ebp-4h]

  v2 = 0;
  v3 = 0;
  v4 = 0;
  v8 = 0;
  do
  {
    v5 = *(_WORD *)(a1 + 2 * v4 + 231);
    v2 += v5;
    if ( v3 < v5 )
    {
      v8 = v4;
      v3 = *(_WORD *)(a1 + 2 * v4 + 231);
    }
    ++v4;
  }
  while ( v4 < 3 );
  v6 = v2 / 2;
  if ( v6 >= v3 )
  {
    *(_BYTE *)(a1 + 11) = -1;
  }
  else
  {
    LOBYTE(v6) = v8;
    *(_BYTE *)(a1 + 11) = v8;
  }
  return v6;
}


//----- (000E1E84) --------------------------------------------------------
void RecalculateColonyFull_E1E84(char *a1, int a2)
{
  RecalculateColony_E1D59(a1);
  sub_DF8F0(*a1, a1, a2);
}


//----- (000E1E96) --------------------------------------------------------
int GetResearchFieldCost_E1E96(int a1, int a2)
{
  int result; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = 0;
  if ( a2 > 0 )
  {
    result = *(int *)((char *)&dword_17D916 + 23 * a2);
    if ( a2 >= 75 )
      result += 10000 * *(uint8_t *)(a1 + a2 + 465);
  }
  return result;
}
// 17D916: using guessed type int dword_17D916;


//----- (000E1EC6) --------------------------------------------------------
int sub_E1EC6(int a1, int a2, int a3)
{
  int result; // eax

  result = 0;
  if ( a3 > 0 && a3 < a1 )
  {
    result = 100 * (a1 - a3) / a3;
    if ( result <= 100 )
    {
      if ( !result )
        return 1;
    }
    else
    {
      return 100;
    }
  }
  return result;
}


//----- (000E1EF4) --------------------------------------------------------
int sub_E1EF4(int a1)
{
  int v2; // eax

  v2 = GetResearchFieldCost_E1E96(a1, *(uint8_t *)(a1 + 801));
  return sub_E1EC6(*(int16_t *)(a1 + 172) + *(_DWORD *)(a1 + 491), *(int16_t *)(a1 + 172), v2);
}


//----- (000E1F24) --------------------------------------------------------
int sub_E1F24(int a1)
{
  int v2; // edx
  int v3; // esi
  int v4; // edi
  int v5; // eax
  int v6; // ecx
  int v8; // [esp+0h] [ebp-8h]
  int v9; // [esp+4h] [ebp-4h]

  v2 = *(uint8_t *)(a1 + 801);
  if ( *(_BYTE *)(v2 + a1 + 196) == 3 )
    return 0;
  v4 = *(int16_t *)(a1 + 172);
  v5 = GetResearchFieldCost_E1E96(a1, v2);
  v8 = v5;
  v6 = *(_DWORD *)(a1 + 491);
  if ( !v4 && v6 <= v5 )
    return -1;
  v9 = 0;
  v3 = 0;
  while ( v6 <= v5 && !g_orion150 )   /* 1.50 E1F74: jmp loc_E1F7B */
  {
    ++v3;
    v6 += v4;
  }
  while ( v9 < 100 )
  {
    v6 += v4;
    ++v3;
    v9 += sub_E1EC6(v6, v4, v8);
  }
  return v3;
}


//----- (000E1F9E) --------------------------------------------------------
_BOOL1 IsLeaderBlockedByEvent_E1F9E(int a1)
{
  char v1; // dl

  v1 = 0;
  if ( *(_BYTE *)(a1 + 57) == 1 && !*(_BYTE *)(a1 + 55) && *(_BYTE *)(a1 + 35) == 1 )
    return IsEvent25AtStar_242CF(*(_WORD *)(a1 + 53));
  return v1;
}


//----- (000E1FC7) --------------------------------------------------------
int CalcTribute_E1FC7(int a1, int a2)
{
  int result; // eax

  result = (players_197F98[a2].bcProduced - *(_DWORD *)((uint8_t*)players_197F98 + 3753 * a2 + 3704))
         * *(int16_t *)((uint8_t*)players_197F98 + 3753 * a2 + 2 * a1 + 1599)
         / 20;
  if ( result < 0 )
    return 0;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E2000) --------------------------------------------------------
void CalcPlayerExpenses_E2000(int a1, int a2)
{
  int v4; // eax
  unsigned int v5; // ebx
  int16_t v6; // ax
  int v7; // eax
  int v8; // edi
  int v9; // ebx
  int v10; // edi
  type_colony *v11; // eax
  int16_t v12; // dx
  int v13; // esi
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // edi
  _BYTE *v19; // eax
  int v20; // edx
  int v21; // ebx
  int v22; // edi
  int v23; // eax
  int v24; // eax
  char *v25; // eax
  int v26; // esi
  int16_t v27; // ax
  int v28; // edx
  int v29; // eax
  int16_t i; // si
  int16_t v31; // ax
  int v32; // ebx
  int v33; // esi
  int v34; // esi
  int v35; // eax
  _DWORD v36[9]; // [esp+0h] [ebp-58h] BYREF
  int v37; // [esp+24h] [ebp-34h]
  int v38; // [esp+28h] [ebp-30h]
  int v39; // [esp+2Ch] [ebp-2Ch]
  int v40; // [esp+30h] [ebp-28h]
  int v41; // [esp+34h] [ebp-24h]
  int v42; // [esp+38h] [ebp-20h]
  int v43; // [esp+3Ch] [ebp-1Ch]
  int v44; // [esp+40h] [ebp-18h]
  int v45; // [esp+44h] [ebp-14h]
  int v46; // [esp+48h] [ebp-10h]
  int v47; // [esp+4Ch] [ebp-Ch]
  int v48; // [esp+50h] [ebp-8h]
  int v49; // [esp+54h] [ebp-4h]

  v4 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v42 = -1;
  *(_WORD *)(a1 + 58) = 0;
  v49 = v4;
  *(_WORD *)(a1 + 60) = 0;
  memset(a1 + 184, 0, 12);
  v41 = 0;
  v5 = leaders_1930DC + 3953;
  while ( v5 > leaders_1930DC )
  {
    v6 = *(char *)(v5 - 1);
    v5 -= 59;
    if ( v6 == (_WORD)v49 && *(_BYTE *)(v5 + 57) < 3u && !IsLeaderBlockedByEvent_E1F9E(v5) )
    {
      v47 = 59;
      *(_WORD *)(a1 + 194) += GetLeaderUpkeep_94A9D(v49, (int)(v5 - leaders_1930DC) / 59);
      v47 = 59;
      v7 = (int)(v5 - leaders_1930DC) / 59;
      v8 = 0;
      if ( (*(_BYTE *)(v5 + 39) & 8) != 0 )
      {
        v8 = 3 * ((int16_t)GetLeaderLevelForPlayer_94951(v7) + 1);
      }
      else if ( (*(_BYTE *)(v5 + 39) & 4) != 0 )
      {
        v8 = 2 * (int16_t)GetLeaderLevelForPlayer_94951(v7) + 2;
      }
      if ( v8 > v41 )
      {
        v47 = 59;
        v41 = v8;
        v42 = (int)(v5 - leaders_1930DC) / 59;
      }
    }
  }
  v45 = -1;
  v9 = 0;
  v10 = 0;
  v39 = 0;
  v40 = 0;
  v38 = 0;
  v44 = 0;
  v11 = &colonies_192B18[numColonies_199996];
  while ( v11 > colonies_192B18 )
  {
    --v11;
    if ( (int8_t)v11->owner == (_WORD)v49 && !(int8_t)v11->isOutpost )
    {
      *(_WORD *)(a1 + 184) += (uint8_t)(int8_t)v11->upkeep;
      if ( *(_BYTE *)(a1 + 2237) )
        v44 += 2;
      if ( (int8_t)v11->buildings[40] )
      {
        ++v9;
      }
      else if ( (int8_t)v11->buildings[8] )
      {
        ++v39;
      }
      else if ( (int8_t)v11->buildings[41] )
      {
        ++v10;
      }
    }
  }
  if ( *(_BYTE *)(a1 + 370) == 3 )
  {
    v45 = 91;
    v40 = 3;
  }
  else if ( *(_BYTE *)(a1 + 455) == 3 )
  {
    v45 = 176;
    v40 = 2;
  }
  else if ( *(_BYTE *)(a1 + 459) == 3 )
  {
    v45 = 180;
    v40 = 1;
  }
  v40 *= v10 + v9 + v39;
  v48 = v9 + 5;
  if ( g_orion150 )   /* 1.50 0E21FF: sub_1E185D - (v9 + 5 - F8) * F9 + F8 + v39 * FA (bytes 23CEF8..FA) */
  {
    int f8 = *(int8_t *)Hook150_Eseg(0x23CEF8);

    v12 = v41 + v40 + (int16_t)((v9 + 5 - f8) * *(int8_t *)Hook150_Eseg(0x23CEF9) + f8)
        + v39 * *(int8_t *)Hook150_Eseg(0x23CEFA) + 3 * v10 + v44;
  }
  else
  v12 = v41 + v40 + 2 * v39 + v9 + 5 + 3 * v10 + v44;
  *(_WORD *)(a1 + 58) = v12;
  if ( *(_BYTE *)(a1 + 2207) == 3 )
  {
    v38 = v12 / 2;
    *(_WORD *)(a1 + 58) += v12 / 2;
  }
  if ( a2 )
  {
    v13 = sprintf(a2, "%d %s\n", 5, (char *)dword_1AA2E0) + a2;
    if ( v9 )
    {
      if ( v9 == 1 )
        v14 = sprintf(v13, (char *)dword_1AA2B4, Hook150_Mul8(1, 1, 0x23CEF9));   /* 1.50 E2266 */
      else
        v14 = sprintf(v13, (char *)dword_1AA2F0, Hook150_Mul8(v9, v9, 0x23CEF9), v9);   /* 1.50 E2279 */
      v13 += v14;
    }
    if ( v39 )
    {
      if ( v39 == 1 )
        v15 = sprintf(v13, (char *)dword_1AA288, 2);
      else
        v15 = sprintf(v13, (char *)dword_1AA260, Hook150_Mul8(2 * v39, (int)((uint32_t)(2 * v39) >> 1), 0x23CEFA), v39);   /* 1.50 E22B2 */
      v13 += v15;
    }
    if ( v10 )
    {
      if ( v10 == 1 )
        v16 = sprintf(v13, (char *)dword_1AA28C, 3);
      else
        v16 = sprintf(v13, (char *)dword_1AA258, Hook150_Mul8(3 * v10, v10, 0x23CEFB), v10);   /* 1.50 E22E4 */
      v13 += v16;
    }
    if ( v40 )
      v13 += sprintf(v13, "%d : %s\n", v40, (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * v45));
    if ( v41 )
      v13 += sprintf(v13, "%d : %s\n", v41, (char *)(59 * v42 + leaders_1930DC));
    if ( v44 )
      v13 += sprintf(v13, "%d %s\n", v44, (char *)dword_1AA270);
    if ( v38 )
      v13 += sprintf(v13, "%d %s\n", v38, (char *)dword_1AA264);
    if ( *(int16_t *)(a1 + 58) > 5 )
      v13 += sprintf(v13, "%d %s\n", *(int16_t *)(a1 + 58), (char *)dword_1AA274);
    a2 = sprintf(v13, asc_179FF1) + v13;
  }
  if ( *(int16_t *)(a1 + 56) > 0 )
    v17 = *(int16_t *)(a1 + 54) - *(int16_t *)(a1 + 56);
  else
    v17 = *(int16_t *)(a1 + 54);
  *(_WORD *)(a1 + 186) = v17 / 2;
  v46 = 0;
  v37 = 0;
  memset(v36, 0, sizeof(v36));
  v18 = 0;
  while ( numShips_199994 > v37 )
  {
    v19 = (_BYTE *)(v18 + (uint8_t*)ships_197F9C);
    if ( *(char *)(v18 + (uint8_t*)ships_197F9C + 99) == (_WORD)v49 && (char)v19[100] <= 2 && !v19[128] )
    {
      if ( v19[17] )
        ++v46;
      else
        ++v36[(uint8_t)v19[16]];
      *(_WORD *)(a1 + 60) += g_orion150 ? Hook150_Eseg(0x23CDF0)[(uint8_t)v19[16]]   /* 1.50 0E241E: sub_1E18D8 */
                                        : (uint8_t)v19[16] + 1;
    }
    ++v37;
    v18 += 129;
  }
  if ( a2 )
  {
    v20 = 0;
    v21 = 0;
    v22 = 0;
    do
    {
      if ( v36[v21] )
      {
        v43 = g_orion150 ? Hook150_Eseg(0x23CDF0)[v20] : v20 + 1;   /* 1.50 0E2452: sub_1E18E4 */
        if ( v36[v21] == 1 )
          v23 = sprintf(a2, (char *)dword_1AA284, v43, shipSizeNameA_18003A[v22 / 36]);   /* vlna 81 */
        else
          v23 = sprintf(
                  a2,
                  (char *)dword_1AA254,
                  v43 * v36[v21],
                  v36[v21],
                  shipSizeNameB_18003E[v22 / 36]);   /* vlna 81 */
        a2 += v23;
      }
      ++v21;
      ++v20;
      v22 += 36;
    }
    while ( v20 < 9 );
    if ( v46 )
    {
      if ( v46 == 1 )
        v24 = sprintf(a2, (char *)dword_1AA26C, Hook150_1E18EF(1, v46));   /* 1.50 E24BD */
      else
        v24 = sprintf(a2, (char *)dword_1AA280, Hook150_1E18EF(v46, v46), v46);   /* 1.50 E24D4 */
      a2 += v24;
    }
    if ( *(_WORD *)(a1 + 60) == 1 )
      v25 = (char *)dword_1AA27C;
    else
      v25 = (char *)dword_1AA268;
    v26 = sprintf(a2, "%d %s\n", *(int16_t *)(a1 + 60), v25) + a2;
    a2 = sprintf(v26, asc_179FF1) + v26;
  }
  if ( *(_WORD *)(a1 + 60) )
  {
    v27 = *(_WORD *)(a1 + 60);
    if ( v27 > *(int16_t *)(a1 + 58) )
    {
      v28 = v27 - *(int16_t *)(a1 + 58);
      if ( *(_BYTE *)(a1 + 40) == 100 )
        v29 = 10;
      else
        v29 = 12 - (uint8_t)difficulty_199CB0;
      *(_WORD *)(a1 + 188) = v28 * v29;
      if ( a2 )
        sprintf(
          a2,
          "(%s %d * %d + %d * %d : %d BC)\n",
          (char *)dword_1AA278,
          0,
          *(int16_t *)(a1 + 58),
          v29,
          v28,
          (int16_t)(v28 * v29));
    }
    else
    {
      *(_WORD *)(a1 + 188) = 0;
      if ( a2 )
        sprintf(a2, "(%s 0 BC)\n", (char *)dword_1AA278);
    }
  }
  else
  {
    *(_WORD *)(a1 + 188) = 0;
  }
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v31 = sub_1026CF(v49, i);
    *(_WORD *)(a1 + 190) += v31;
  }
  v32 = numPlayers_199998;
  v33 = 2 * numPlayers_199998;
  *(_WORD *)(a1 + 192) = 0;
  v34 = a1 + v33;
  while ( v32 > 0 )
  {
    v34 -= 2;
    --v32;
    if ( *(_WORD *)(v34 + 1599) )
      *(_WORD *)(a1 + 192) += CalcTribute_E1FC7(v32, ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753);
  }
  v35 = 6;
  *(_DWORD *)(a1 + 180) = 0;
  do
    *(_DWORD *)(a1 + 180) += *(int16_t *)(a1 + 2 * (int16_t)--v35 + 184);
  while ( (int16_t)v35 > 0 );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 18003E: using guessed type _UNKNOWN *off_18003E;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA254: using guessed type int dword_1AA254;
// 1AA258: using guessed type int dword_1AA258;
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
// 1AA2B4: using guessed type int dword_1AA2B4;
// 1AA2E0: using guessed type int dword_1AA2E0;
// 1AA2F0: using guessed type int dword_1AA2F0;


//----- (000E2644) --------------------------------------------------------
void sub_E2644(int a1)
{
  _BYTE v1[3000]; // [esp+0h] [ebp-BB8h] BYREF

  CalcPlayerExpenses_E2000(3753 * a1 + (uint8_t*)players_197F98, (int)v1);
  ShowTitledMessage_A5EB2(dword_1AA25C, (int)(intptr_t)v1);   /* wave 184: E266C jmp DDF24 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA25C: using guessed type int dword_1AA25C;


//----- (000E2671) --------------------------------------------------------
void sub_E2671(int a1)
{
  type_colony *v2; // eax
  int v3; // ebx
  char *v4; // ecx

  memset(a1, 0, 32);
  v2 = &colonies_192B18[numColonies_199996];
  while ( v2 > colonies_192B18 )
  {
    --v2;
    if ( (int8_t)v2->owner != -1 && !(int8_t)v2->isOutpost )
    {
      v3 = 931;
      v4 = ((char *)v2) + 49;
      do
      {
        --v4;
        v3 -= 19;
        if ( v4[310] )
          *(_DWORD *)(a1 + 4 * (int8_t)v2->owner) += *(int *)((char *)&dword_17EB45 + v3);
      }
      while ( v3 > 0 );
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F98 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17EB45: using guessed type int dword_17EB45;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000E26E0) --------------------------------------------------------
_BOOL1 sub_E26E0(int a1, int a2)
{
  return *(char *)(a2 + 58) == ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753 && *(_BYTE *)(a2 + 57) <= 1u;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E2710) --------------------------------------------------------
void RecalcPlayerTotals_E2710(int a1)
{
  int v2; // edi
  type_colony *v3; // esi
  int16_t v4; // dx
  type_ship *v5; // esi
  int v6; // eax
  unsigned int v7; // ecx
  int v8; // edx
  _BOOL1 v9; // al
  int v10; // eax
  int v11; // eax
  int v12; // ecx
  int v13; // esi
  int v14; // eax
  int v15; // esi
  int16_t v16; // ax
  int v17; // edi
  int16_t v18; // ax
  int16_t v19; // [esp+0h] [ebp-34h]
  int16_t v20; // [esp+4h] [ebp-30h]
  int v21; // [esp+Ch] [ebp-28h]
  int v22; // [esp+10h] [ebp-24h]
  int v23; // [esp+14h] [ebp-20h]
  int16_t v24; // [esp+18h] [ebp-1Ch]
  int v25; // [esp+1Ch] [ebp-18h]
  int v26; // [esp+20h] [ebp-14h]
  int16_t v27; // [esp+24h] [ebp-10h]
  int16_t v28; // [esp+28h] [ebp-Ch]
  int v29; // [esp+30h] [ebp-4h]

  v19 = 0;
  v20 = 0;
  v28 = 0;
  v2 = 0;
  v29 = 0;
  v24 = 0;
  v22 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v27 = 0;
  v3 = &colonies_192B18[numColonies_199996];
  while ( v3 > colonies_192B18 )
  {
    --v3;
    if ( (int8_t)v3->owner == v22 && !(int8_t)v3->isOutpost )
    {
      v19 += (uint8_t)(int8_t)v3->population;
      v4 = v3->totalFood;
      v20 += v4;
      if ( (((int)stars_19306C[planets_1930D4[v3->planet].star].blockaded >> (int8_t)v3->owner)
          & 1) == 0 )
      {
        v24 += v4;
        v27 += (uint8_t)(int8_t)v3->foodConsumption;
      }
      v28 += v3->netIndustry;
      if ( !IsColonyResearchBlocked_23DFE((int)(v3 - colonies_192B18)) )
        v29 += (int16_t)v3->totalResearch;
      v2 += (int16_t)v3->totalRevenue;
    }
  }
  v5 = &ships_197F9C[numShips_199994];
  v25 = ((unsigned int)(intptr_t)v5) + 23;
  while ( v5 > ships_197F9C )
  {
    v25 -= 129;
    v6 = *(char *)(((unsigned int)(intptr_t)v5) - 30);
    --v5;
    if ( v6 == v22 && (uint16_t)GetBit_1276F0(v25, 0x1Cu) && (int8_t)v5->status < 4 )
      v29 += g_orion150 ? Hook150_Eseg(0x23D0EC)[v5->design.size]   /* 1.50 E2861..E2867: byte 23D0EC[size] */
                        : 1 << v5->design.size;
  }
  v7 = leaders_1930DC + 3953;
  while ( 1 )
  {
    do
    {
      if ( v7 <= leaders_1930DC )
      {
        v12 = numPlayers_199998;
        v13 = 2 * numPlayers_199998;
        v26 = numPlayers_199998 + a1;
        v14 = 3753 * numPlayers_199998;
        *(_DWORD *)(a1 + 3704) = 0;
        v15 = a1 + v13;
        v21 = v14;
        while ( v12 > 0 )
        {
          --v26;
          v21 -= 3753;
          v15 -= 2;
          --v12;
          if ( *(_BYTE *)(v26 + 1583) )
            v2 += *(int16_t *)(v15 + 1444);
          if ( *(_BYTE *)(v26 + 1591) )
          {
            v16 = *(_WORD *)(v15 + 1478);
            if ( v16 < 0 )
              v2 += v16;
            else
              v29 += v16;
          }
          v23 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
          if ( *(_WORD *)((uint8_t*)players_197F98 + v21 + 2 * v23 + 1599) )
            *(_DWORD *)(a1 + 3704) += CalcTribute_E1FC7(v23, v12);
        }
        *(_WORD *)(a1 + 166) = v19;
        *(_WORD *)(a1 + 168) = v20;
        v17 = *(_DWORD *)(a1 + 3704) + v2;
        *(_WORD *)(a1 + 170) = v28;
        if ( v29 <= 0x7FFF )
          *(_WORD *)(a1 + 172) = v29;
        else
          *(_WORD *)(a1 + 172) = 0x7FFF;
        v18 = v24 - v27;
        *(_WORD *)(a1 + 176) = v24 - v27;
        if ( (int16_t)(v24 - v27) > 0 )
        {
          if ( !*(_BYTE *)(a1 + 2231) )
            v18 /= 2;
          v17 += v18;
        }
        if ( v17 > 0x7FFF )
          LOWORD(v17) = 0x7FFF;
        *(_WORD *)(a1 + 174) = v17;
        CalcPlayerExpenses_E2000(a1, 0);
        *(_WORD *)(a1 + 178) = v17 - *(_WORD *)(a1 + 180);
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
      }
      v8 = *(char *)(v7 - 1);
      v7 -= 59;
      v9 = v8 == ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753 && *(_BYTE *)(v7 + 57) <= 1u;
    }
    while ( !v9 || IsLeaderBlockedByEvent_E1F9E(v7) );
    if ( (*(_BYTE *)(v7 + 39) & 2) != 0 )
    {
      v2 += 15;
    }
    else if ( (*(_BYTE *)(v7 + 39) & 1) != 0 )
    {
      v2 += 10;
    }
    v10 = (int)(v7 - leaders_1930DC) / 59;
    if ( (*(_BYTE *)(v7 + 39) & 0x20) != 0 )
      break;
    if ( (*(_BYTE *)(v7 + 39) & 0x10) != 0 )
    {
      v11 = 5 * ((int16_t)GetLeaderLevelForPlayer_94951(v10) + 1);
LABEL_31:
      v29 += v11;
    }
  }
  v11 = 75 * ((int16_t)GetLeaderLevelForPlayer_94951(v10) + 1) / 10;
  goto LABEL_31;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E2A70) --------------------------------------------------------
void UpdateColony_E2A70( int a1, int a2)
{
  int v2; // eax
  char *v3; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 361 * a1;
  v3 = (char *)(v2 + (uint8_t*)colonies_192B18);
  if ( !*(_BYTE *)(v2 + (uint8_t*)colonies_192B18 + 6) )
  {
    RecalculateColony_E1D59((char *)(v2 + (uint8_t*)colonies_192B18));
    sub_DF8F0(*v3, v3, a2);
  }
  RecalcPlayerTotals_E2710((uint8_t*)players_197F98 + 3753 * *v3);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E2AB1) --------------------------------------------------------
void RecalcPlayerColoniesAtStar_E2AB1( int a1, int a2, int a3)
{
  int v5; // ebx
  int v6; // edx
  int v7; // eax
  type_colony *v8; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v5 = 10;
  do
  {
    v6 = *(int16_t *)(113 * a1 + (uint8_t*)stars_19306C + v5 + 72);
    v5 -= 2;
    if ( v6 != -1 )
    {
      v7 = planets_1930D4[v6].colony;
      if ( v7 != -1 )
      {
        v8 = &colonies_192B18[v7];
        if ( (int8_t)v8->owner == a2 && !(int8_t)v8->isOutpost )
        {
          RecalculateColony_E1D59(((char *)v8));
          sub_DF8F0((int8_t)v8->owner, ((char *)v8), a3);
        }
      }
    }
  }
  while ( v5 );
  RecalcPlayerTotals_E2710(3753 * a2 + (uint8_t*)players_197F98);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E2B31) --------------------------------------------------------
_BYTE *RecalculateAllColonies_E2B31(int a1, int a2)
{
  type_colony *v2; // edx
  int16_t i; // cx
  type_colony *v4; // edx
  int16_t j; // cx
  type_player *v6; // eax
  int16_t k; // cx
  int v8; // edx
  int v9; // eax
  int v10; // edx
  type_player *v11; // eax
  type_colony *v12; // eax
  _BYTE *result; // eax
  type_player *v14; // edx

  nullsub_14(a1);
  v2 = &colonies_192B18[numColonies_199996];
  while ( v2 > colonies_192B18 )
  {
    --v2;
    if ( (int8_t)v2->owner != -1 && !(int8_t)v2->isOutpost )
      RecalculateColony_E1D59(((char *)v2));
  }
  for ( i = 0; i < numPlayers_199998; ++i )
    sub_DF8F0(i, 0, a2);
  v4 = &colonies_192B18[numColonies_199996];
  while ( v4 > colonies_192B18 )
  {
    --v4;
    if ( (int8_t)v4->owner != -1 && !(int8_t)v4->isOutpost )
    {
      sub_E1839(((char *)v4));
      UpdateColonyMainOutput_E1E1F((int)(intptr_t)v4);
    }
  }
  for ( j = 0; j < numPlayers_199998; ++j )
  {
    v6 = &players_197F98[j];
    RecalcPlayerTotals_E2710(((int)(intptr_t)v6));
  }
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    *(_WORD *)((uint8_t*)players_197F98 + 3753 * k + 1512) = 0;
    v8 = 83;
    do
    {
      --v8;
      v9 = 3753 * k + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v8 + v9 + 196) == 3 )
        ++*(_WORD *)(v9 + 1512);
    }
    while ( v8 > 0 );
    v10 = 3753 * k;
    v11 = players_197F98;
    *(_WORD *)(v10 + (uint8_t*)players_197F98 + 1514) = 0;
    *(_WORD *)(v10 + ((int)(intptr_t)v11) + 1548) = 0;
  }
  v12 = &colonies_192B18[numColonies_199996];
  while ( v12 > colonies_192B18 )
  {
    --v12;
    if ( (int8_t)v12->owner >= 0 && (uint8_t)(int8_t)v12->population >= 5u )
      ++*(_WORD *)(3753 * (int8_t)v12->owner + (uint8_t*)players_197F98 + 1548);
  }
  result = (_BYTE *)((uint8_t*)ships_197F9C + 129 * numShips_199994);
  while ( (unsigned int)result > (uint8_t*)ships_197F9C )
  {
    result -= 129;
    if ( (char)result[99] < 8 && (char)result[100] < 5 && !result[17] )
    {
      v14 = &players_197F98[(char)result[99]];
      *(_WORD *)(((int)(intptr_t)v14) + 1514) += 1 << result[16];
    }
  }
  return result;
}
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E2D09) --------------------------------------------------------
void RecalcPlayerColonies_E2D09( int a1, int a2)
{
  type_colony *v3; // edx
  int v4 = 0; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  sub_DF8F0(a1, 0, a2);
  v3 = &colonies_192B18[numColonies_199996];
  while ( v3 > colonies_192B18 )
  {
    --v3;
    if ( (int8_t)v3->owner == a1 && !(int8_t)v3->isOutpost )
    {
      sub_E1839(((char *)v3));
      LOBYTE(v4) = UpdateColonyMainOutput_E1E1F((int)(intptr_t)v3);
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
    }
  }
  /* wave 183: E2D6D jmp loc_E2AA9 = call RecalcPlayerTotals_E2710(player) - the player totals
     (command points +60 etc.) were never recomputed after scrapping a ship */
  RecalcPlayerTotals_E2710((int)((uint8_t *)players_197F98 + 3753 * (int16_t)a1));
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000E2D72) --------------------------------------------------------
int UpdatePlayerColonies_E2D72(int a1, int a2)
{
  int16_t v2; // bx
  type_colony *v3; // edx
  int v4; // eax
  int v5; // eax

  v2 = a1;
  ServiceAudioTick_FE8BE(a1, 0, 0, 0);
  v3 = &colonies_192B18[numColonies_199996];
  while ( v3 > colonies_192B18 )
  {
    --v3;
    if ( (int8_t)v3->owner == v2 && !(int8_t)v3->isOutpost )
    {
      RecalculateColony_E1D59(((char *)v3));
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
    }
  }
  RecalcPlayerColonies_E2D09(v2, a2);
  return ServiceAudioTick_FE8BE(0, 0, 0, 0);
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000E2DCA) --------------------------------------------------------
void sub_E2DCA(char *a1)
{
  int16_t v2; // di
  unsigned int v3; // esi
  unsigned int v4; // eax
  int16_t i; // dx
  int v6; // eax
  int v7; // edx
  int16_t v8; // bx
  int16_t v9; // dx
  int16_t v10; // si
  int16_t v11; // dx
  char *v12; // eax
  int16_t v13; // bx
  char *v14; // esi
  int16_t v15; // di
  int j; // esi
  char *v17; // eax
  int16_t v18; // bx
  char v19; // al
  int16_t k; // dx
  int16_t v21; // dx
  int16_t v22; // di
  int v23; // eax
  char *v24; // esi
  int v25; // esi
  type_player *v26; // eax
  char *v27; // eax
  char v28; // dl
  int16_t v29; // ax
  int16_t m; // dx
  int v31; // eax
  int v32; // eax
  int v33; // edx
  _WORD v34[10]; // [esp+0h] [ebp-22h] BYREF
  int16_t v35[9]; // [esp+14h] [ebp-Eh]
  int16_t v36[9]; // [esp+16h] [ebp-Ch] BYREF
  /* wave 182: v37..v41 are one 18-byte record in the frame (ebp+6h) */
  _BYTE blkE2DCA_v37[18];
#define v37 (*(int *)(blkE2DCA_v37 + 0))
#define v38 (*(int *)(blkE2DCA_v37 + 4))
#define v39 (*(int *)(blkE2DCA_v37 + 8))
#define v40 (*(int *)(blkE2DCA_v37 + 12))
#define v41 (*(int16_t *)(blkE2DCA_v37 + 16))
  /* wave 182: v42..v46 are one 18-byte record in the frame (ebp+1Ah) */
  _BYTE blkE2DCA_v42[18];
#define v42 (*(int *)(blkE2DCA_v42 + 0))
#define v43 (*(int *)(blkE2DCA_v42 + 4))
#define v44 (*(int *)(blkE2DCA_v42 + 8))
#define v45 (*(int *)(blkE2DCA_v42 + 12))
#define v46 (*(int16_t *)(blkE2DCA_v42 + 16))
  _DWORD v47[3]; // [esp+50h] [ebp+2Eh] BYREF
  _BYTE v48[12]; // [esp+5Ch] [ebp+3Ah] BYREF
  char *v49; // [esp+68h] [ebp+46h]
  char *v50; // [esp+6Ch] [ebp+4Ah]
  _DWORD *v51; // [esp+70h] [ebp+4Eh]
  char *v52; // [esp+74h] [ebp+52h]
  int v53; // [esp+78h] [ebp+56h]
  int v54; // [esp+7Ch] [ebp+5Ah]
  type_player *v55; // [esp+80h] [ebp+5Eh]
  int16_t v56; // [esp+84h] [ebp+62h]
  int v57; // [esp+88h] [ebp+66h]
  int v58; // [esp+8Ch] [ebp+6Ah]
  int v59; // [esp+90h] [ebp+6Eh]
  int v60; // [esp+94h] [ebp+72h]
  int v61; // [esp+98h] [ebp+76h]
  int16_t v62; // [esp+9Ch] [ebp+7Ah]
  char v63; // [esp+A0h] [ebp+7Eh]

  if ( !IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) && a1[10] )
  {
    if ( !a1[303] )
    {
      v51 = 0;
      v2 = 0;
      v3 = (unsigned int)&a1[4 * (uint8_t)a1[10] + 12];
      while ( (unsigned int)(a1 + 12) < v3 )
      {
        v3 -= 4;
        v4 = *(_DWORD *)v3 & 0xF;
        if ( (v4 == 9 || v4 < 8 && v4 != *a1 && (*(_BYTE *)(v3 + 1) & 4) != 0) && Random_1247A0(++v2) == 1 )
          v51 = (_DWORD *)v3;
      }
      if ( v2 )
      {
        if ( v2 == 1 )
        {
          a1[303] = 4;
          v37 = v38 = v39 = v40 = v41 = 0;   /* wave 184: was memset(&v37, 0, 18) - the 18-byte message is 5 separate locals here */
          LOBYTE(v37) = 0;
          BYTE2(v37) = a1[2];
          HIBYTE(v37) = 2;
          LOBYTE(v38) = *v51 & 0xF;
          AddTurnMessage_EF629(v37, v38, v39, v40, v41, *a1);
        }
        *v51 = *(_DWORD *)&a1[4 * (uint8_t)--a1[10] + 12];
      }
      else
      {
        a1[303] = 4;
      }
    }
    if ( a1[10] )
    {
      v55 = &players_197F98[*a1];
      v63 = 0;
      memset(v34, 0, sizeof(v34));
      for ( i = 0; i < (uint8_t)a1[10]; ++i )
      {
        v6 = *(_DWORD *)&a1[4 * i + 12] & 0xF;
        ++v34[v6];
      }
      memset(v48, 0, 10);
      v7 = *a1;
      if ( (int16_t)v34[v7] <= 0 )
      {
        v8 = -1;
        v9 = numPlayers_199998;
        v10 = 0;
        while ( v9 > 0 )
        {
          if ( v10 < (int16_t)v34[--v9] )
          {
            v8 = v9;
            v10 = v34[v9];
          }
        }
        if ( v8 == -1 )
        {
          if ( v34[8] <= 0 )
            v48[9] = 1;
          else
            v48[8] = 1;
        }
        else
        {
          v48[v8] = 1;
        }
      }
      else
      {
        v48[v7] = 1;
      }
      v11 = 0;
      v50 = a1 + 12;
      do
      {
        if ( v11 < numPlayers_199998 || v11 == 8 || v11 == 9 )
        {
          v12 = &a1[2 * v11];
          if ( *((int16_t *)v12 + 100) < 0 )
          {
            v13 = *((_WORD *)v12 + 100);
            v63 = 1;
            *((_WORD *)v12 + 90) += v13;
            while ( 1 )
            {
              v14 = &a1[2 * v11];
              if ( *((int16_t *)v14 + 90) >= 0 )
                break;
              if ( (uint8_t)v48[v11] < (int16_t)v34[v11]
                || g_orion150   /* 1.50 0E2EDF, 0E2FE4: sub_1E08D8 / 1E08A9 - byte 23F0F3, race +28h == 100 */
                   && *(int8_t *)Hook150_Eseg(0x23F0F3) >= 1
                   && *((uint8_t *)(intptr_t)((int)(intptr_t)v55) + 40) == 100
                   && (uint8_t)v48[v11] == (int16_t)v34[v11] )
              {
                v60 = -1;
                v58 = 0;
                v59 = -1;
                v15 = 0;
                for ( j = 0; (int16_t)j < (uint8_t)a1[10]; ++j )
                {
                  v17 = &v50[4 * (int16_t)j];
                  v53 = *(_DWORD *)v17 & 0xF;
                  v54 = v11;
                  if ( v53 == v11 )
                  {
                    if ( (*(_WORD *)v17 & 0x180) != 0 )
                    {
                      if ( Random_1247A0(++v15) == 1 )
                        v59 = j;
                    }
                    else if ( Random_1247A0((int16_t)++v58) == 1 )
                    {
                      v60 = j;
                    }
                  }
                }
                if ( v15 <= 0 )
                  v18 = v60;
                else
                  v18 = v59;
                --v34[v11];
                *(_DWORD *)&a1[4 * v18 + 12] = *(_DWORD *)&a1[4 * (uint8_t)--a1[10] + 12];
                *(_WORD *)&a1[2 * v11 + 180] += 1000;
              }
              else
              {
                *((_WORD *)v14 + 90) = 0;
              }
            }
          }
        }
        ++v11;
      }
      while ( v11 < 10 );
      if ( v63 )
      {
        v62 = (uint8_t)a1[239] - *(_WORD *)(a1 + 231) - *(_WORD *)(a1 + 243);
        v56 = (uint8_t)a1[240] - *(_WORD *)(a1 + 233);
        v42 = v43 = v44 = v45 = v46 = 0;   /* wave 184: was memset(&v42, 0, 18) - the 18-byte message is 5 separate locals here */
        LOBYTE(v42) = 0;
        v19 = a1[2];
        HIBYTE(v42) = 4;
        BYTE2(v42) = v19;
        if ( v62 > 0 )
          LOBYTE(v43) = v62;
        if ( v56 > 0 )
          BYTE1(v43) = v56;
        if ( v62 > 0 || v56 > 0 )
          AddTurnMessage_EF629(v42, v43, v44, v45, v46, *a1);
      }
      for ( k = 0; k < numPlayers_199998; ++k )
        v35[k] = k;
      v21 = v35[0];
      v35[0] = v35[*a1];
      v35[*a1] = v21;
      ShuffleWordArray_FE9F5((int)v36, numPlayers_199998 - 1);
      v52 = a1 + 12;
      v61 = 0;
      v49 = a1 + 361;
      while ( (int16_t)v61 < numPlayers_199998 )
      {
        v22 = v35[(int16_t)v61];
        v23 = (int)&a1[2 * v22];
        if ( *(int16_t *)(v23 + 200) > 0 )
        {
          *(_WORD *)(v23 + 180) += *(_WORD *)(v23 + 200);
          while ( 1 )
          {
            v24 = &a1[2 * v22];
            if ( *((int16_t *)v24 + 90) < 1000 )
              break;
            LOWORD(v23) = (uint8_t)a1[10];
            v57 = v23;
            v23 = sub_E0C1D(a1, v22);
            if ( (int16_t)v23 <= (int16_t)v57 )
            {
              *((_WORD *)v24 + 90) = 999;
            }
            else
            {
              v25 = -1;
              if ( a1[221]
                && !(g_orion150 && *Hook150_Eseg(0x23F09D) == 1 && (uint8_t)a1[277] == 0xFD) )   /* 1.50 0E31F4: sub_1E449D */
              {
                v54 = (uint8_t)a1[252];
                if ( (uint8_t)a1[253]
                   + v54
                   + (uint8_t)a1[255]
                   + (uint8_t)a1[254]
                   - 2 * *(int16_t *)(a1 + 231) > 0
                  || (uint8_t)a1[253] + v54 + (uint8_t)a1[255] + (uint8_t)a1[254] == 2 * *(int16_t *)(a1 + 231)
                  && !(uint8_t)players_197F98[v22].traits[18] )
                {
                  goto LABEL_88;
                }
                if ( (uint8_t)a1[253]
                   + v54
                   + (uint8_t)a1[255]
                   + (uint8_t)a1[254]
                   - 2 * *(int16_t *)(a1 + 231) == -1 )
                {
                  v26 = &players_197F98[v22];
                  if ( !(uint8_t)v26->traits[18] && !(uint8_t)v26->traits[17] )
                    goto LABEL_88;
                }
                if ( v55->surplusFood < 0 )
                  goto LABEL_88;
                if ( !(uint16_t)v55->surplusFood && !(uint8_t)v55->traits[18] )
                {
                  v27 = v49;
                  v28 = 0;
                  while ( 1 )
                  {
                    v54 = 361 * numColonies_199996;
                    if ( (unsigned int)v27 >= v54 + (uint8_t*)colonies_192B18 )
                      goto LABEL_87;
                    if ( *v27 == *a1 && !v27[6] )
                      break;
                    v27 += 361;
                  }
                  v28 = 1;
LABEL_87:
                  if ( v28 )
LABEL_88:
                    v25 = 0;
                }
              }
              if ( v25 == -1 )
              {
                v29 = (uint8_t)a1[240];
                if ( v29 > *(int16_t *)(a1 + 233)
                  || v29 == *(_WORD *)(a1 + 233)
                  && (uint8_t)players_197F98[v22].traits[17]
                  && !(((uint8_t)a1[259]
                      + (uint8_t)a1[257]
                      + (uint8_t)a1[256]
                      + (uint8_t)a1[258])
                     % 2) )
                {
                  v25 = 1;
                }
              }
              if ( v25 == -1 && IsColonyResearchBlocked_23DFE((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
                v25 = 2;
              if ( v25 == -1 )
              {
                memset(v47, 0, sizeof(v47));
                for ( m = 0; m < (int16_t)v57; ++m )
                {
                  v31 = *(_DWORD *)&v52[4 * m] << 23 >> 30;
                  ++v47[v31];
                }
                if ( v47[2] + v47[1] )
                {
                  v47[0] = 0;
                  LOBYTE(v25) = sub_FE96F((int)v47, 3);
                }
                else
                {
                  LOBYTE(v25) = 1;
                }
              }
              v54 = 4 * (int16_t)v57;
              memset(&v52[v54], 0, 4);
              v32 = v54;
              *(_WORD *)&a1[v54 + 12] &= 0xFE7Fu;
              *(_DWORD *)&a1[v32 + 12] |= (v25 & 3) << 7;
              a1[v32 + 13] |= 2u;
              a1[v32 + 12] &= 0xF0u;
              *(_DWORD *)&a1[v32 + 12] |= v22 & 0xF;
              v33 = *a1 & 7;
              a1[v32 + 12] &= 0x8Fu;
              *(_DWORD *)&a1[v32 + 12] |= 16 * v33;
              v23 = v22;
              ++a1[10];
              *(_WORD *)&a1[2 * v22 + 180] -= 1000;
            }
          }
        }
        ++v61;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F98 je epilog funkce */
#undef v37
#undef v38
#undef v39
#undef v40
#undef v41
#undef v42
#undef v43
#undef v44
#undef v45
#undef v46
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E3456) --------------------------------------------------------
void sub_E3456(char *a1)
{
  int v2; // edx
  int v3; // eax
  int v4; // edx
  char *v5; // eax
  int v6; // edi
  type_player *v7; // eax
  int16_t v8; // dx
  int i; // ebx
  char *v10; // eax
  int v11; // eax
  int v12; // edx
  /* wave 182: v13..v17 are one 18-byte record in the frame (ebp-24h) */
  _BYTE blkE3456_v13[18];
#define v13 (*(int *)(blkE3456_v13 + 0))
#define v14 (*(int *)(blkE3456_v13 + 4))
#define v15 (*(int *)(blkE3456_v13 + 8))
#define v16 (*(int *)(blkE3456_v13 + 12))
#define v17 (*(int16_t *)(blkE3456_v13 + 16))
  char *v18; // [esp+14h] [ebp-10h]
  char *v19; // [esp+18h] [ebp-Ch]
  unsigned int v20; // [esp+1Ch] [ebp-8h]
  int v21; // [esp+20h] [ebp-4h]

  if ( !IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) && a1[303] == 3 )
  {
    v20 = (uint8_t)a1[302];
    v2 = players_197F98[*a1].traits[0];
    v3 = (uint8_t)a1[10];
    v18 = a1 + 12;
    v4 = (uint8_t)byte_DD4F5[v2];
    v5 = &a1[4 * v3 + 12];
    while ( v5 > v18 )
    {
      v5 -= 4;
      if ( !(uint8_t)players_197F98[*(_DWORD *)v5 << 25 >> 29].traits[0] )
      {
        v6 = *a1 & 7;
        *v5 &= 0x8Fu;
        *(_DWORD *)v5 |= 16 * v6;
      }
    }
    if ( a1[311] )
      v4 = 120;
    v7 = &players_197F98[*a1];
    if ( (uint8_t)v7->traits[20] )
    {
      v4 *= 2;
    }
    else if ( (uint8_t)v7->traits[19] )
    {
      v4 /= 2;
    }
    v20 += v4;
    v19 = a1 + 12;
    while ( v20 >= 0xF0 )
    {
      v21 = -1;
      v8 = 0;
      for ( i = 0; (int16_t)i < (uint8_t)a1[10]; ++i )
      {
        v10 = &v19[4 * (int16_t)i];
        if ( (v10[1] & 4) != 0 && (*(_DWORD *)v10 & 0xFu) < 8 && Random_1247A0(++v8) == 1 )
          v21 = i;
      }
      if ( v8 )
      {
        if ( v8 == 1 )
        {
          a1[303] = 4;
          v13 = v14 = v15 = v16 = v17 = 0;   /* wave 184: was memset(&v13, 0, 18) - the 18-byte message is 5 separate locals here */
          LOBYTE(v13) = 0;
          BYTE2(v13) = a1[2];
          HIBYTE(v13) = 3;
          LOBYTE(v14) = *(_DWORD *)&a1[4 * (int16_t)v21 + 12] & 0xF;
          AddTurnMessage_EF629(v13, v14, v15, v16, v17, *a1);
        }
        v11 = (int16_t)v21;
        a1[4 * (int16_t)v21 + 13] &= ~4u;
        v12 = *a1 & 7;
        a1[4 * v11 + 12] &= 0x8Fu;
        *(_DWORD *)&a1[4 * v11 + 12] |= 16 * v12;
      }
      v20 -= 240;
    }
    a1[302] = v20;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
#undef v13
#undef v14
#undef v15
#undef v16
#undef v17
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000E3616) --------------------------------------------------------
char *sub_E3616_131(char *result)
{
  char *v1; // edx

  v1 = result;
  if ( result[332] )
  {
    result = (char *)sub_ED5E7(result);
    if ( (int16_t)result <= *((int16_t *)v1 + 152) )
    {
      result = (char *)sub_ED59D(v1);
      if ( (int16_t)result < *((int16_t *)v1 + 152) )
        --*((_WORD *)v1 + 152);
    }
    else if ( ++v1[309] == 5 )
    {
      v1[309] = 0;
      ++*((_WORD *)v1 + 152);
    }
  }
  if ( v1[312] )
  {
    result = (char *)sub_ED674(v1);
    if ( (int16_t)result <= *((int16_t *)v1 + 153) )
    {
      result = (char *)sub_ED61D(v1);
      if ( (int16_t)result < *((int16_t *)v1 + 153) )
        --*((_WORD *)v1 + 153);
    }
    else if ( ++v1[308] == 5 )
    {
      v1[308] = 0;
      ++*((_WORD *)v1 + 153);
    }
  }
  return result;
}


//----- (000E36B7) --------------------------------------------------------
_BOOL1 sub_E36B7(char *a1)
{
  int16_t v1; // cx
  int16_t v2; // ax

  v1 = (uint8_t)a1[10];
  v2 = sub_E0B4F((int16_t *)(17 * *((int16_t *)a1 + 1) + (uint8_t*)planets_1930D4), *a1);   /* wave 182: 0xE36D0 cmp cx, ax */
  return v1 == v2;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000E36DF) --------------------------------------------------------
void sub_E36DF_131(char *a1, int a2)
{
  type_player *v2; // ecx
  char *v3; // eax
  uint16_t v4; // ax
  int16_t v5; // cx
  int16_t v6; // ax
  char *v7; // eax
  char *v8; // eax
  int v9; // eax
  unsigned int v10; // ebx
  int v11; // eax
  char *v12; // ecx
  char v13; // al
  char v14; // al
  _BYTE *v15; // edx
  uint8_t v16; // al
  char *v17; // eax
  int16_t v18; // ax
  int v19; // edx
  char *v20; // eax
  int16_t v21; // ax
  _WORD *v22; // eax
  type_star *v23; // eax
  uint16_t v24; // ax
  int16_t v25; // ax
  int v26; // ebx
  char v27; // al
  char *v28; // edx
  char *v29; // ecx
  int v30; // eax
  char *v31; // eax
  int v32; // ebx
  char *v33; // eax
  char *v34; // ecx
  char *v35; // eax
  int v36; // eax
  uint16_t v37; // ax
  char *v38; // eax
  _BYTE v39[2]; // [esp-6h] [ebp-6Ah] BYREF
  int v40; // [esp-4h] [ebp-68h]
  char *v41; // [esp+0h] [ebp-64h]
  /* wave 182: v42..v43 are one 18-byte record in the frame (ebp-60h) */
  _BYTE blkE36DF_v42[18];
#define v42 ((int *)(blkE36DF_v42 + 0))
#define v43 (*(int16_t *)(blkE36DF_v42 + 16))
  /* wave 182: v44..v48 are one 18-byte record in the frame (ebp-4Ch) */
  _BYTE blkE36DF_v44[18];
#define v44 (*(int *)(blkE36DF_v44 + 0))
#define v45 (*(int *)(blkE36DF_v44 + 4))
#define v46 (*(int *)(blkE36DF_v44 + 8))
#define v47 (*(int *)(blkE36DF_v44 + 12))
#define v48 (*(int16_t *)(blkE36DF_v44 + 16))
  /* wave 182: v49..v53 are one 18-byte record in the frame (ebp-38h) */
  _BYTE blkE36DF_v49[18];
#define v49 (*(int *)(blkE36DF_v49 + 0))
#define v50 (*(int *)(blkE36DF_v49 + 4))
#define v51 (*(int *)(blkE36DF_v49 + 8))
#define v52 (*(int *)(blkE36DF_v49 + 12))
#define v53 (*(int16_t *)(blkE36DF_v49 + 16))
  char *v54; // [esp+40h] [ebp-24h]
  char *v55; // [esp+44h] [ebp-20h]
  int v56; // [esp+48h] [ebp-1Ch]
  char *v57; // [esp+4Ch] [ebp-18h]
  int v58; // [esp+50h] [ebp-14h]
  char *v59; // [esp+54h] [ebp-10h]
  _WORD *v60; // [esp+58h] [ebp-Ch]
  char v61; // [esp+5Ch] [ebp-8h]
  char v62; // [esp+60h] [ebp-4h]

  v41 = a1;   /* wave 181: v41 saved by the prologue (push eax) */
  v2 = &players_197F98[*a1];
  v62 = 0;
  if ( IsEvent25AtColony_2341E((int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361) )
    goto LABEL_102;
  if ( v41[297] && *(_WORD *)(v41 + 277) >= 0xFFFDu )
    sub_D2783(v41, a2);
  v58 = (int16_t)GetBuildItemCost_E0DD6(v41, *(_WORD *)(v41 + 277));
  v3 = v41;
  *(_WORD *)(v41 + 291) = -1;
  v4 = *(_WORD *)(v3 + 277);
  if ( v4 >= 0xFFFDu )
  {
    if ( v4 <= 0xFFFDu )
    {
      v5 = (uint8_t)v41[10];
      v6 = sub_E0B4F((int16_t *)((uint8_t*)planets_1930D4 + 17 * *((int16_t *)v41 + 1)), *v41);   /* wave 182: 0xE379C cmp cx, ax */
      if ( v5 == v6 )
      {
        v7 = v41;
        *(_WORD *)(v41 + 291) = -3;
        *(_WORD *)(v7 + 277) = -1;
        PurgeColonyBuildQueue_BAA3B((int)((uint8_t*)v7 - (uint8_t*)colonies_192B18) / 361);
      }
    }
LABEL_102:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
  }
  v56 = *((int16_t *)v41 + 150) + *(int16_t *)(v41 + 293);
  v8 = v41;
  *((_WORD *)v41 + 150) = 0;
  if ( (uint8_t)v8[240] < *(int16_t *)(v41 + 233) )
    v56 += *(int16_t *)(v41 + 233) - (uint8_t)v41[240];
  if ( g_orion150 && v58 <= v56 && *(uint16_t *)(v41 + 277) < 0xFFFEu )   /* 1.50 0E3833: sub_1E437B - byte 23FA46 */
    *Hook150_Eseg(0x23FA46) = 1;
  if ( v58 > v56 )
  {
LABEL_99:
    if ( v56 < 0x7FFF )
      *(_WORD *)(v41 + 293) = v56;
    else
      *(_WORD *)(v41 + 293) = 0x7FFF;
    goto LABEL_102;
  }
  v49 = v50 = v51 = v52 = v53 = 0;   /* wave 184: was memset(&v49, 0, 18) - the 18-byte message is 5 separate locals here */
  LOBYTE(v49) = 0;
  BYTE2(v49) = v41[2];
  HIBYTE(v49) = 1;
  LOWORD(v50) = *(_WORD *)(v41 + 277);
  if ( *(int16_t *)(v41 + 277) <= -100 )
  {
    v9 = (uint8_t*)ships_197F9C + 129 * (int16_t)-(int16_t)(*(_WORD *)(v41 + 277) + 100);
    if ( *(_BYTE *)(v9 + 100) == 4 )
    {
      LOBYTE(v51) = 1;
    }
    else if ( v41[348] )
    {
      *(_WORD *)(v9 + 114) = word_17D16E[4 * (uint8_t)++*(_BYTE *)(v9 + 113)];
    }
  }
  if ( *(int16_t *)(v41 + 279) == -1 )
    *(_WORD *)(v41 + 291) = *(_WORD *)(v41 + 277);
  if ( *(int16_t *)(v41 + 277) > 0 && *(int16_t *)(v41 + 277) < 49 )
  {
    v10 = *(int16_t *)(v41 + 277);
    a2 = (int16_t)v10;
    sub_13FD9((int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361, v10);
    if ( !g_orion150 )   /* 1.50 E392E: nop */
      v2->bc += *(int16_t *)((char *)&word_17EB49 + 19 * v10);
    if ( *(int16_t *)(v41 + 279) != -10 )
      goto LABEL_25;
    v11 = 361 * (int16_t)((int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361);
    v12 = (char *)(v11 + (uint8_t*)colonies_192B18);
    if ( !*(_BYTE *)(v11 + (uint8_t*)colonies_192B18 + 6) )
      RecalculateColonyFull_E1E84((char *)(v11 + (uint8_t*)colonies_192B18), (int16_t)v10);
    RecalcPlayerTotals_E2710(3753 * *v12 + (uint8_t*)players_197F98);
    v13 = CanColonyBuild_E11BC(v41, *(_WORD *)(v41 + 277));   /* wave 182: result in al */
    if ( !v13 )
LABEL_25:
      *(_WORD *)(v41 + 277) = -1;
    if ( v10 >= 0x2C )
    {
      if ( v10 <= 0x2C )
      {
        v14 = CanColonyBuild_E11BC(v41, 44);   /* wave 182: result in al */
        if ( !v14 )
          RemoveBuildItemFromQueue_B206F((int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361, 44);
      }
      else if ( v10 == 48 )
      {
        sub_E116F(planets_1930D4[colonies_192B18[(int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361].planet].star);
      }
    }
LABEL_95:
    v56 -= v58;
    PurgeColonyBuildQueue_BAA3B((int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361);
    if ( *(int16_t *)(v41 + 277) == -1 && v41[297] )
    {
      sub_D2783(v41, a2);
      BYTE1(v51) = 1;
    }
    HIWORD(v50) = *(_WORD *)(v41 + 277);
    AddTurnMessage_EF629(v49, v50, v51, v52, v53, *v41);
    goto LABEL_99;
  }
  if ( *(int16_t *)(v41 + 277) > -100 )
  {
    v24 = *(_WORD *)(v41 + 277);
    if ( v24 < 0xFFF9u )
    {
      if ( v24 == 0xFFF1 )
      {
        players_197F98[*v41].totalFreighters += 5;
        v2->bc += Hook150_CodeByte(0xE3B99, 5);
      }
    }
    else if ( v24 <= 0xFFF9u )
    {
      if ( !(uint16_t)sub_10294B(*v41, *v41) )
      {
        v25 = (int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361;
        v2->bc += g_orion150 ? *(uint16_t *)Hook150_Eseg(0x23E1E0) >> 1 : 100;   /* 1.50 0E3BC7: sub_1E19D3 */
        RemoveBuildItemFromQueue_B206F(v25, -7);
      }
      if ( !g_orion150 )   /* 1.50 E3BD1: nop */
        ++v2->bc;
    }
    else if ( v24 <= 0xFFFCu )
    {
      v26 = (int16_t)sub_E0C1D(v41, 8);
      v61 = 1;
      if ( v26 > sub_E0C6E((int)v41, 8) )
      {
        v27 = sub_E0C9B((int)v41, 8);   /* wave 182: result in al */
        if ( !v27 )
        {
          v28 = 0;
          v29 = 0;
          v59 = 0;
          v54 = 0;
          v55 = 0;
          v30 = 4 * (uint8_t)v41[10];
          v57 = v41 + 12;
          v31 = &v41[v30 + 12];
          while ( v31 > v57 )
          {
            v31 -= 4;
            v32 = *(_DWORD *)v31 & 0xF;
            if ( v32 == 9 )
            {
              v28 = v31;
            }
            else if ( v32 != 8 )
            {
              if ( (v31[1] & 4) != 0 )
              {
                v59 = v31;
              }
              else if ( v32 == *v41 )
              {
                v55 = v31;
              }
              else
              {
                v54 = v31;
              }
            }
          }
          if ( v28 )
          {
            v29 = v28;
          }
          else if ( v59 )
          {
            v29 = v59;
          }
          else if ( v54 )
          {
            v29 = v54;
          }
          else if ( v55 )
          {
            v29 = v55;
          }
          else
          {
            v61 = 0;
          }
          if ( v29 )
          {
            v44 = v45 = v46 = v47 = v48 = 0;   /* wave 184: was memset(&v44, 0, 18) - the 18-byte message is 5 separate locals here */
            LOBYTE(v44) = 0;
            HIBYTE(v44) = 11;
            BYTE2(v44) = v41[2];
            LOBYTE(v45) = *(_DWORD *)v29 & 0xF;
            a2 = (int)v39;
            AddTurnMessage_EF629(v44, v45, v46, v47, v48, *v41);
            v33 = v41;
            --v41[10];
            *(_DWORD *)v29 = *(_DWORD *)&v41[4 * (uint8_t)v33[10] + 12];
          }
          v62 = 1;
        }
      }
      else
      {
        v61 = 0;
      }
      if ( v61 )
      {
        v34 = &v41[4 * (uint8_t)v41[10] + 12];
        memset(v34, 0, 4);
        *(_WORD *)v34 &= 0xFDF0u;
        v35 = v41;
        *(_WORD *)v34 |= 0x208u;
        v36 = *v35 & 7;
        *v34 &= 0x8Fu;
        *(_DWORD *)v34 |= 16 * v36;
        v37 = *(_WORD *)(v41 + 277);
        if ( v37 < 0xFFFBu )
        {
          if ( v37 == 0xFFFA )
          {
            *(_WORD *)v34 &= 0xFE7Fu;
            v34[1] |= 1u;
          }
        }
        else if ( v37 <= 0xFFFBu )
        {
          *(_WORD *)v34 &= 0xFE7Fu;
          *v34 |= 0x80u;
        }
        else if ( v37 == 0xFFFC )
        {
          *(_WORD *)v34 &= 0xFE7Fu;
        }
        ++v41[10];
      }
      else
      {
        memset(v42, 0, 18);
        LOBYTE(v42[0]) = 0;
        HIBYTE(v42[0]) = 10;
        BYTE2(v42[0]) = v41[2];
        a2 = (int)v39;
        AddTurnMessage_EF629(v42[0], v42[1], v42[2], v42[3], v43, *v41);
        v56 += v58;
      }
    }
    if ( *(int16_t *)(v41 + 279) == -10 )
    {
      if ( v62 )
      {
        v38 = v41;
        *(_WORD *)(v41 + 277) = -1;
        *(_WORD *)(v38 + 279) = -1;
      }
    }
    else
    {
      *(_WORD *)(v41 + 277) = -1;
    }
    goto LABEL_95;
  }
  v15 = (_BYTE *)(129 * (int16_t)-(int16_t)(*(_WORD *)(v41 + 277) + 100) + (uint8_t*)ships_197F9C);
  v16 = v15[100];
  v60 = v15;
  if ( v16 >= 4u )
  {
    if ( v16 <= 4u )
    {
      v20 = v41;
      v15[100] = 0;
      v21 = Hook150_1E01B0(*v20, (int)v15);   /* 1.50 0E3AEC */
      v60[47] = v21;
      goto LABEL_41;
    }
    if ( v16 == 6 )
    {
      v17 = v41;
      v15[100] = 0;
      if ( *(int16_t *)(v17 + 279) == -10 )
      {
        v18 = sub_AF7B4(*v41, 0, (int)((uint8_t*)v41 - (uint8_t*)colonies_192B18) / 361);
        if ( v18 != -1 )
        {
          v19 = 129 * v18;
          v40 = v19 + (uint8_t*)ships_197F9C;
          qmemcpy((void *)(v19 + (uint8_t*)ships_197F9C), v60, 0x63u);
          a2 = v40;
          *(_BYTE *)(v19 + (uint8_t*)ships_197F9C + 100) = 6;
          *(_WORD *)(v41 + 277) = -(int16_t)(v18 + 100);
          goto LABEL_42;
        }
      }
LABEL_41:
      *(_WORD *)(v41 + 277) = -1;
    }
  }
LABEL_42:
  v22 = v60;
  *((_BYTE *)v60 + 128) = 1;
  stars_19306C[*(int16_t *)((char *)v22 + 101)].ignoreCombatShips = 0;
  if ( *((_BYTE *)v60 + 17) == 1 || *((_BYTE *)v60 + 17) == 4 )
  {
    v23 = &stars_19306C[*(int16_t *)((char *)v60 + 101)];
    v23->ignoreColonyShips |= 1 << *((_BYTE *)v60 + 99);
  }
  goto LABEL_95;
#undef v49
#undef v50
#undef v51
#undef v52
#undef v53
#undef v44
#undef v45
#undef v46
#undef v47
#undef v48
#undef v42
#undef v43
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17D16E: using guessed type int16_t word_17D16E[];
// 17EB49: using guessed type int16_t word_17EB49;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (000E3E9A) --------------------------------------------------------
void sub_E3E9A(int a1)
{
  int v2; // esi
  int v3; // edi
  int v4; // ecx
  char v5; // dl
  type_player *v6; // eax
  int v7; // esi
  unsigned int v8; // ecx
  int v9; // [esp+0h] [ebp-8h]

  v2 = 49;
  v3 = 0;
  v4 = a1 + 49;
  while ( 1 )
  {
    --v4;
    --v2;
    if ( *(_BYTE *)(v4 + 310) )
    {
      if ( Random_1247A0(0xAu) == 1 )
        RemoveColonyBuilding_145EA(((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361, v2, v3);
      else
        ++v3;
    }
    if ( v2 <= 0 )
    {
      if ( !v3 && g_orion150 )   /* 1.50 0E3F01: sub_1E4C1A - sub_1EB293, jmp loc_E3F69 */
      {
        sub_1EB293(a1);
        return;
      }
      if ( !v3 )
      {
        v5 = 0;
        v6 = &players_197F98[numPlayers_199998];
        while ( v6 > players_197F98 )
        {
          v7 = *(int16_t *)(((unsigned int)(intptr_t)v6) - 3689);
          --v6;
          v8 = ((unsigned int)(intptr_t)v6) + 4 * v7;
          while ( v7 > 0 )
          {
            v9 = *(_DWORD *)(v8 + 62) << 16 >> 24;
            v8 -= 4;
            --v7;
            if ( v9 == *(int16_t *)(a1 + 2) )
              v5 = 1;
          }
        }
        if ( !v5 )
          DestroyColony_DCDAC((char *)a1, 3);
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000E3F6E) --------------------------------------------------------
void sub_E3F6E(char *a1, int a2)
{
  if ( !IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
  {
    if ( a1[303] == 4 )
      a1[303] = 3;
    if ( a1[220] != -1 )
      ++a1[220];
    if ( a1[10] )
    {
      sub_E2DCA(a1);
      sub_E3456(a1);
      sub_E3616(a1);
      sub_E36DF(a1, a2);
    }
    else
    {
      sub_E3E9A((int)a1);
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000E3FDC) --------------------------------------------------------
unsigned int sub_E3FDC(int a1)
{
  char *i; // edx
  unsigned int result; // eax

  for ( i = (char *)colonies_192B18; ; i += 361 )
  {
    result = (uint8_t*)colonies_192B18 + 361 * numColonies_199996;
    if ( (unsigned int)i >= result )
      break;
    if ( *i != -1 && !i[6] )
      sub_E3F6E(i, a1);
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000E401D) --------------------------------------------------------
int sub_E401D_131(int a1, int a2, int a3)
{
  int v4; // edi
  int result; // eax
  int v6; // esi
  int v7; // [esp+4h] [ebp-8h]

  v7 = 0;
  v4 = 0;
  do
  {
    if ( !a3 || v7 )
    {
      *(_BYTE *)(a1 + a2 + 196) = 3;
      a2 = *(int16_t *)((char *)&word_17D90C + 23 * a2);
      *(_BYTE *)(a1 + a2 + 196) = 2;
    }
    result = 23 * a2 + 8;
    do
    {
      v6 = *(int16_t *)((char *)&word_17D90C + result);
      result -= 2;
      if ( v6 > 0 && *(_BYTE *)(a1 + v6 + 279) == 1 )
        ++v4;
    }
    while ( result != 23 * a2 );
    ++v7;
  }
  while ( !v4 && a2 < 75 );
  return result;
}
// 17D90C: using guessed type int16_t word_17D90C;


//----- (000E408F) --------------------------------------------------------
unsigned int sub_E408F(int a1, int a2)
{
  unsigned int result; // eax
  int v3; // edi
  int v4; // edx
  int v5; // ebx
  int v6; // esi
  int v9; // [esp+8h] [ebp-8h]
  unsigned int v10; // [esp+Ch] [ebp-4h]

  result = 23 * a2;
  v9 = -1;
  v3 = 0;
  v4 = 23 * a2 + 8;
  v5 = 0;
  v10 = result;
  do
  {
    v6 = *(int16_t *)((char *)&word_17D90C + v4);
    v4 -= 2;
    if ( v6 > 0 )
    {
      result = v6 + a1;
      if ( *(_BYTE *)(v6 + a1 + 279) == 1 )
      {
        ++v3;
      }
      else if ( !*(_BYTE *)(result + 279) && (byte_199CAF || v6 != 52) && a2 != 6 )
      {
        if ( !byte_199CB4 || (result = 13 * v6, byte_17E084[13 * v6]) )
        {
          result = Random_1247A0(++v5);
          if ( result == 1 )
            v9 = v6;
        }
      }
    }
  }
  while ( v4 != v10 );
  if ( !v3 && v5 > 0 )
  {
    result = v9 + a1;
    *(_BYTE *)(v9 + a1 + 279) = 1;
  }
  return result;
}
// 17D90C: using guessed type int16_t word_17D90C;
// 199CAF: using guessed type char byte_199CAF;
// 199CB4: using guessed type char byte_199CB4;


