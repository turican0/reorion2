#include <stdarg.h>
#include "orion_common.h"

/* build list and build queue (0xAF6DC - 0xB4733) */

//----- (000AF6DC) --------------------------------------------------------
int GetBuildingPicture_AF6DC( int a1, int a2, int a3)
{
  int v5; // ebx
  char *v6; // eax
  int v7; // ecx
  int v8; // edx
  _BYTE v10[28]; // [esp+0h] [ebp-20h] BYREF
  int v11; // [esp+1Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v5 = a3 - 1;
  v6 = (char *)GetEString_CDF5C(201);
  sprintf(v10, v6, v5 / 10);
  v11 = 10;
  v7 = lbxCachePool_193174;
  v8 = 36 * (v5 % 10) + (int16_t)sub_BC8A6(a1, a2);
  return LbxCacheLoad_127C27((int)v10, v8, v7);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 193174: using guessed type int lbxCachePool_193174;


//----- (000AF74F) --------------------------------------------------------
_DWORD *sub_AF74F()
{
  _DWORD *result; // eax

  word_1828BA = -1;
  result = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 2806);
  dword_19DE8C = (int)result;
  return result;
}
// 1828BA: using guessed type int16_t word_1828BA;
// 192ED4: using guessed type int mainPool_192ED4;
// 19DE8C: using guessed type int dword_19DE8C;


//----- (000AF76F) --------------------------------------------------------
int sub_AF76F( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = sub_AF7B4((int8_t)colonies_192B18[curColony_19F7A8].owner, a1, curColony_19F7A8);
  if ( (int16_t)result != -1 )
    ships_197F9C[(int16_t)result].status = 6;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F9C: using guessed type int ships_197F9C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000AF7B4) --------------------------------------------------------
int sub_AF7B4(int a1, int a2, int a3)
{
  int v3; // eax
  int16_t v4; // cx
  int v5; // eax
  int v6; // esi
  int v7; // eax
  int v8; // edx
  int v9; // ecx
  char *v10; // eax
  char *v11; // eax
  int v12; // edx
  int v14; // [esp-8h] [ebp-208h]
  int v15; // [esp-8h] [ebp-208h]
  int v16; // [esp-4h] [ebp-204h]
  int v17; // [esp-4h] [ebp-204h]
  int16_t v18; // [esp+0h] [ebp-200h]
  char v19[500]; // [esp+4h] [ebp-1FCh] BYREF
  int v20; // [esp+1F8h] [ebp-8h]
  int v21; // [esp+1FCh] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_200 (word ptr): read as a word */
  v18 = a1;   /* wave 181: v18 saved by the prologue (push eax) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  /* vlna 89g: `enter 1FCh, 0 / push eax` - ulozene EAX lezi na [ebp-200h],
     coz je var_200 = v18, tedy SPILLNUTY registrovy argument: VLASTNIK lodi.
     IDA ho nechala neinicializovany, takze hledani volneho slotu porovnavalo
     `ship[99] == v18` se smetim ze zasobniku, naslo slot daleko vzadu a
     `numShips_199994 = v21 + 1` vyskocilo na nesmyslne cislo.
     ZMERENO: po generovani bylo 61 lodi misto 15 (5 hracu po 3), vlastnici
     rozhozeni 15/3/13/13/13 misto 3/3/3/3/3, a hrac 0 tak platil 70 BC za
     nakladni lode -> prijem -206 misto +8. Reference z SAVE10.GAM (originalni
     ulozena hra, tez hvezdne datum 3500.0): 17 lodi, kazdy hrac 3, dve
     prisery s vlastnikem 9 a 10. */
  v18 = (int16_t)a1;
  v3 = 17 * colonies_192B18[a3].planet;
  v21 = 0;
  v4 = *(uint8_t *)((uint8_t*)planets_1930D4 + v3 + 2);
  while ( (int16_t)v21 < 500 )
  {
    v5 = 129 * (int16_t)v21 + ((uint8_t*)ships_197F9C);
    if ( *(char *)(v5 + 99) == v18 && (*(_BYTE *)(v5 + 100) == 5 || numShips_199994 <= (int16_t)v21) )
      break;
    ++v21;
  }
  if ( (int16_t)v21 >= 500 )
  {
    if ( g_orion150 )   /* 1.50 0AF9DD: sub_1E0FB4 */
      Hook150_1E0FB4(v18);
    return -1;
  }
  if ( numShips_199994 <= (int16_t)v21 )
    numShips_199994 = v21 + 1;
  v6 = 129 * (int16_t)v21;
  memset(v6 + ((uint8_t*)ships_197F9C), 0, 129);
  v20 = 3753 * v18;
  Hook150_1E0F84((_BYTE *)(v6 + ((uint8_t*)ships_197F9C)), (_BYTE *)(v20 + (uint8_t*)players_197F98 + 806 + 99 * a2), 0x63u, v20);   /* 1.50 AF895 */
  v7 = v6 + ((uint8_t*)ships_197F9C);
  *(_BYTE *)(v7 + 99) = v18;
  *(_BYTE *)(v7 + 93) = v18;
  v8 = 113 * v4;
  *(_WORD *)(v7 + 101) = v4;
  v9 = ((uint8_t*)stars_19306C);
  *(_BYTE *)(v7 + 100) = 0;
  *(_WORD *)(v7 + 103) = *(_WORD *)(v9 + v8 + 15);
  LOWORD(v8) = *(_WORD *)(v9 + v8 + 17);
  *(_WORD *)(v7 + 116) = -1;
  *(_WORD *)(v7 + 105) = v8;
  if ( byte_199CB4 )
  {
    v16 = *(int16_t *)(2 * *(uint8_t *)(v7 + 16) + v20 + (uint8_t*)players_197F98 + 1400);
    v14 = v7;
    v10 = (char *)GetEString_CDF5C(42);
    sprintf(v19, v10, (char *)(intptr_t)v14, v16);
    if ( strlen(v19) >= 0xF )
    {
      v17 = *(int16_t *)(v20 + (uint8_t*)players_197F98 + 2 * *(uint8_t *)(v6 + ((uint8_t*)ships_197F9C) + 16) + 1400);
      v15 = v6 + ((uint8_t*)ships_197F9C);
      v11 = (char *)GetEString_CDF5C(72);
      sprintf(v19, v11, (char *)(intptr_t)v15, v17);
      if ( strlen(v19) >= 0xF )
        strcpy(v19, (char *)(((uint8_t*)ships_197F9C) + v6));
    }
    v12 = 129 * (int16_t)v21;
    strcpy((char *)(v12 + ((uint8_t*)ships_197F9C)), v19);
    ++*(_WORD *)((uint8_t*)players_197F98 + 3753 * v18 + 2 * *(uint8_t *)(v12 + ((uint8_t*)ships_197F9C) + 16) + 1400);
  }
  return v21;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199CB4: using guessed type char byte_199CB4;


//----- (000AFA36) --------------------------------------------------------
char sub_AFA36( int a1)
{
  int16_t i; // ax

  for ( i = 0; i < 7; ++i )
  {
    if ( a1 == word_1828AC[i] )
      return 1;
  }
  return 0;
}
// 1828AC: using guessed type int16_t word_1828AC[];


//----- (000AFA5C) --------------------------------------------------------
int sub_AFA5C(int a1, int a2, int a3, int a4)
{
  SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
  SetFontCharSpacing_120E8C(1);
  sub_120E60(2);
  sub_AFAB9((int)byte_19DA6C, a4);
  PrintWrappedTextEx_103915(3, (int16_t)a1, (int16_t)a2, (int)byte_19DA6C, (int16_t)a3);   /* wave 182: 0xAFAA2 */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  return SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);


//----- (000AFAB9) --------------------------------------------------------
void sub_AFAB9(int a1, int a2)
{
  int v2; // ebx
  int v3; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 != word_1828BC )
  {
    word_1828BA = -1;
    v2 = dword_19DE8C;
    word_1828BC = a2;
    v3 = GetEString_CDF5C(368);
    strcpy(byte_19DA6C, (char *)LbxReloadRecords_126BDD(v3, a2, v2, 0, 1u, 600));
  }
}
// 1828BA: using guessed type int16_t word_1828BA;
// 1828BC: using guessed type int16_t word_1828BC;
// 19DE8C: using guessed type int dword_19DE8C;


//----- (000AFB0D) --------------------------------------------------------
/* wave 182: rewritten from the asm - text a4 of the help file at
   (a1, a2), width a3 (Hex-Rays saw 28 stack arguments). */
int sub_AFB0D(int a1, int a2, int a3, int a4)
{
  char v5[1332]; // [ebp-548h]
  char v6[20]; // [ebp-14h]

  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  GetHelpLbxName_A6547(v6);
  SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
  SetFontCharSpacing_120E8C(1);
  sub_120E60(2);
  if ( (int16_t)a4 != word_1828BA )
  {
    word_1828BA = a4;
    dword_19DD94 = (int)LbxReloadRecords_126BDD((int)v6, 0, dword_19DE8C, (int16_t)a4, 1u, 1403);
  }
  strcpy(v5, (char *)(intptr_t)(dword_19DD94 + 103));
  PrintWrappedTextEx_103915(3, (int16_t)a1, (int16_t)a2, (int)v5, (int16_t)a3);
  return SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 1828BA: using guessed type int16_t word_1828BA;
// 19DD94: using guessed type int dword_19DD94;
// 19DE8C: using guessed type int dword_19DE8C;


//----- (000AFBC1) --------------------------------------------------------
void sub_AFBC1()
{
  word_1828BA = -1;
}
// 1828BA: using guessed type int16_t word_1828BA;


//----- (000AFBCB) --------------------------------------------------------
char sub_AFBCB(char *a1, int a2)
{
  char result; // al
  char v4[20]; // [esp+0h] [ebp-14h] BYREF

  GetHelpLbxName_A6547(v4);
  if ( a2 != word_1828BA )
  {
    word_1828BA = a2;
    dword_19DD94 = (int)LbxReloadRecords_126BDD((int)v4, 0, dword_19DE8C, a2, 1u, 1403);
  }
  strcpy(a1, (char *)(dword_19DD94 + 103));
  return result;
}
// 1828BA: using guessed type int16_t word_1828BA;
// 19DD94: using guessed type int dword_19DD94;
// 19DE8C: using guessed type int dword_19DE8C;


//----- (000AFC6D) --------------------------------------------------------
int GetSpecialBuildItemName_AFC6D( int a1)
{
  int16_t v1; // ax
  int result; // eax

  switch ( a1 )
  {
    case -17:
      v1 = 405;
      goto LABEL_3;
    case -16:
      v1 = 271;
      goto LABEL_3;
    case -15:
      v1 = 301;
      goto LABEL_3;
    case -13:
      v1 = 250;
      goto LABEL_3;
    case -12:
      v1 = 230;
      goto LABEL_3;
    case -11:
      v1 = 542;
      goto LABEL_3;
    case -10:
      v1 = 136;
      goto LABEL_3;
    case -9:
    case -1:
    case 0:
      v1 = 12;
      goto LABEL_3;
    case -8:
      v1 = 445;
      goto LABEL_3;
    case -7:
      v1 = 492;
      goto LABEL_3;
    case -6:
      v1 = 177;
      goto LABEL_3;
    case -5:
      v1 = 178;
      goto LABEL_3;
    case -4:
      v1 = 176;
      goto LABEL_3;
    case -3:
      v1 = 322;
      goto LABEL_3;
    case -2:
      v1 = 541;
LABEL_3:
      result = GetEString_CDF5C(v1);
      break;
    default:
      if ( a1 <= -100 || a1 > -50 )
        result = -1;
      else
        result = 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner + (uint8_t*)players_197F98 + 806 - 99 * (a1 + 50);
      break;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000AFD42) --------------------------------------------------------
void sub_AFD42(int a1)
{
  int v0; // ebx
  int64_t v1; // rax
  char *v2; // eax
  int v3; // [esp-Ch] [ebp-208h]
  int v4; // [esp-8h] [ebp-204h]
  int v5; // [esp-8h] [ebp-204h]
  bool v6; // [esp-4h] [ebp-200h]
  int16_t v7; // [esp+0h] [ebp-1FCh]
  char v8[500]; // [esp+4h] [ebp-1F8h] BYREF
  int v9; // [esp+1F8h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_1FC (word ptr): read as a word */
  v7 = a1;   /* wave 184: spilled by `push eax` after enter */
  v0 = 0;
  WORD2(v1) = 0;
  while ( 1 )
  {
    v9 = 3753 * v7 + (uint8_t*)players_197F98;
    LODWORD(v1) = SWORD2(v1) + v9;
    if ( *(_BYTE *)((uint32_t)v1 + 279) == 3 )
    {
      v6 = *(_BYTE *)(v9 + *(int16_t *)((char *)&word_17EB43 + 19 * SWORD2(v1)) + 279) == 3;
      v4 = *(int *)((char *)&off_17E079 + 13 * SWORD2(v1));
      v3 = *(uint8_t *)((uint32_t)v1 + 279);
      v2 = (char *)GetEString_CDF5C(15);
      v1 = sprintf(v8, v2, v3, (char *)(intptr_t)v4, v6);
      v5 = (int16_t)v0++;
      _wcpp_1_unwind_leave(0, v5, v8);
    }
    ++WORD2(v1);
    if ( SWORD2(v1) >= 212 )
    {
      DebugPause_6497C();
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFDE2 je epilog funkce */
    }
  }
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17EB43: using guessed type int16_t word_17EB43;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000AFDE9) --------------------------------------------------------
int sub_AFDE9( int a1)
{
  int v2; // edx
  int16_t v3; // ax

  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    if ( a1 == word_1828AC[v3] )
      ++v2;
    if ( ++v3 >= 7 )
      return v2;   /* wave 181: tail loc_AF7AE `mov     eax, edx` */
  }
}
// 1828AC: using guessed type int16_t word_1828AC[];


//----- (000AFE0C) --------------------------------------------------------
int sub_AFE0C( int a1, int a2)
{
  int v4; // edx
  int16_t i; // ax

  v4 = 0;
  for ( i = 0; i < 7; ++i )
  {
    if ( a2 == (uint16_t)colonies_192B18[a1].buildQueue[i] )
      ++v4;
  }
  return v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000AFE48) --------------------------------------------------------
int sub_AFE48(int a1, int a2)
{
  int v4; // edx
  int16_t i; // ax

  v4 = 0;
  for ( i = 0; i < 7; ++i )
  {
    if ( a2 == *(_WORD *)(a1 + 2 * i + 277) )
      ++v4;
  }
  return v4;
}


//----- (000AFE6E) --------------------------------------------------------
int sub_AFE6E( int a1)
{
  int result; // eax
  int16_t i; // dx
  int16_t v4; // di
  int v5; // ebx

  result = 0;
  for ( i = 0; i < 5; ++i )
  {
    v4 = (uint16_t)stars_19306C[a1].planetIndex[i];
    if ( v4 != -1 )
    {
      v5 = planets_1930D4[v4].colony;
      if ( (v5 == -1 || colonies_192B18[v5].isOutpost
                        && (!g_orion150   /* 1.50 0AFEB8: sub_1E2619 - only the colonies of the current owner */
                         || *((uint8_t*)colonies_192B18 + 361 * v5) == *((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8)))
        && planets_1930D4[v4].type == 3 )
        ++result;
    }
  }
  return result;
}
// AFEAA: conditional instruction was optimized away because ebx.4 is in (<8000u|FFFF8000..FFFFFFFE)
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000AFEE0) --------------------------------------------------------
int CompareTechNames_AFEE0(int16_t *a1, int16_t *a2)
{
  char *v3; // edx   /* vlna 89d: retezce, ne inty */
  char *v4; // eax

  v3 = GetTechName_BB40D(*a2);
  v4 = GetTechName_BB40D(*a1);
  return strcmp(v4, v3);
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);


//----- (000AFEFC) --------------------------------------------------------
int sub_AFEFC(int a1, int a2, int a3)
{
  char v3; // al
  int v4; // eax

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  word_1827CE[0] = -2;
  word_1827D0 = -3;
  if ( g_orion150 && (stars_19306C[0].name[14] & 8) )   /* 1.50 AFF11..AFF14: call sub_16948F (cave) - dword 1827CE = 0FFFEFFFFh */
  {
    word_1827CE[0] = -1;
    word_1827D0 = -2;
  }
  a3 = 1;   /* wave 183: AFF11 mov ebx, 1 - no call here, a3 was a stale register (65535 -> crash) */
  word_18283A = 2;
  do
  {
    v3 = CanColonyBuild_E11BC((char *)(361 * curColony_19F7A8 + (uint8_t*)colonies_192B18), a3);   /* wave 182: result in al */
    if ( (word_18283A <= 54 && v3 == 1 || byte_182ACB) && a3 != 11 )
    {
      v4 = word_18283A++;
      word_1827CE[v4] = a3;
    }
    ++a3;
  }
  while ( a3 < 49 );
  return qsort(g_orion150 ? (void *)word_1827CE : (void *)&unk_1827D2, g_orion150 ? word_18283A : word_18283A - 2, 2, g_orion150 ? Hook150_1E4AC3 : CompareTechNames_AFEE0);   /* vlna 84: komparator z asm; 1.50 AFF78, AFF89, AFF8E */
}
// 1827CE: using guessed type int16_t word_1827CE[];
// 1827D0: using guessed type int16_t word_1827D0;
// 18283A: using guessed type int16_t word_18283A;
// 182ACB: using guessed type char byte_182ACB;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000AFF9E) --------------------------------------------------------
void sub_AFF9E()
{
  int16_t v0; // ax
  int16_t v1; // dx
  int16_t v2; // ax
  char v3; // al
  int v4; // eax
  char v5; // al
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  char *v10; // eax
  int v11; // eax
  int v12; // eax
  int16_t v13; // bx
  int16_t i; // cx
  _BYTE *v15; // edx
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int v19; // eax
  char v20; // al
  int v21; // eax
  char v22; // al
  int v23; // eax
  char v24; // al
  int v25; // eax
  char v26; // al
  int v27; // eax

  v0 = planets_1930D4[colonies_192B18[curColony_19F7A8].planet].star;
  word_1828A8 = 0;
  v1 = sub_AFE6E(v0);
  v2 = sub_AFDE9(11);
  if ( v1 > v2 )
  {
    v3 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8), 11);   /* wave 182: result in al */
    if ( v3 )
    {
      v4 = word_1828A8++;
      word_18283C[v4] = 11;
    }
  }
  if ( players_197F98[currentPlayer_19999C].techs[69] == 3 )
  {
    v5 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8), -15);   /* wave 182: result in al */
    if ( v5 )
    {
      v6 = word_1828A8++;
      word_18283C[v6] = -15;
    }
  }
  v7 = (uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner;
  if ( *(int16_t *)(v7 + 804) > 0 && *(_BYTE *)(v7 + 1440) )
  {
    if ( *(_BYTE *)(v7 + 320) == 3 )
    {
      v8 = word_1828A8++;
      word_18283C[v8] = -12;
    }
    if ( players_197F98[(int8_t)colonies_192B18[curColony_19F7A8].owner].techs[109] == 3 )
    {
      v9 = word_1828A8++;
      word_18283C[v9] = -17;
    }
    v10 = (char *)(361 * curColony_19F7A8 + (uint8_t*)colonies_192B18);
    if ( players_197F98[*v10].techs[189] == 3 && v10[332] )
    {
      v11 = word_1828A8++;
      word_18283C[v11] = -11;
    }
    if ( word_1828A8 )
    {
      v12 = word_1828A8++;
      word_18283C[v12] = -9;
    }
    v13 = -50;
    for ( i = 0; i < (g_orion150 ? 6 : 5); ++i )   /* 1.50 B0216: cmp cx, 6 */
    {
      v15 = GetBuildItemName_B2FFA(v13);
      v16 = GetEString_CDF5C(12);
      if ( strcmp(v16, v15)
        && (!byte_199CB4
         || (g_orion150   /* 1.50 B01CE: jl */
             ? *(int8_t *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 99 * i + 822) < 4
             : *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 99 * i + 822) != 4)
         || players_197F98[(int8_t)colonies_192B18[curColony_19F7A8].owner].techs[186] == 3
         || g_orion150   /* 1.50 0B01F1: sub_1E0F06 - +14Eh too */
            && players_197F98[(int8_t)colonies_192B18[curColony_19F7A8].owner].techs[55] == 3) )
      {
        v17 = word_1828A8++;
        word_18283C[v17] = v13;
      }
      --v13;
    }
    if ( players_197F98[(int8_t)colonies_192B18[curColony_19F7A8].owner].techs[55] == 3 && byte_199CB4
      && !g_orion150 )   /* 1.50 B024D: jmp */
    {
      v18 = word_1828A8++;
      word_18283C[v18] = -16;
    }
  }
  if ( word_1828A8 )
  {
    v19 = word_1828A8++;
    word_18283C[v19] = -9;
  }
  v20 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8), -4);   /* wave 182: result in al */
  if ( v20 )
  {
    v21 = word_1828A8++;
    word_18283C[v21] = -4;
  }
  v22 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8), -5);   /* wave 182: result in al */
  if ( v22 )
  {
    v23 = word_1828A8++;
    word_18283C[v23] = -5;
  }
  v24 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8), -6);   /* wave 182: result in al */
  if ( v24 )
  {
    v25 = word_1828A8++;
    word_18283C[v25] = -6;
  }
  v26 = CanColonyBuild_E11BC((char *)(361 * curColony_19F7A8 + (uint8_t*)colonies_192B18), -7);   /* wave 182: result in al */
  if ( v26 )
  {
    v27 = word_1828A8++;
    word_18283C[v27] = -7;
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 18283C: using guessed type int16_t word_18283C[54];
// 1828A8: using guessed type int16_t word_1828A8;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CB4: using guessed type char byte_199CB4;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B0397) --------------------------------------------------------
int sub_B0397(int result)
{
  int16_t *v1; // ecx
  int16_t v2; // si
  int v3; // edx
  int16_t j; // ax
  char v5; // al
  int16_t v6; // ax
  void *v7; // edx
  int16_t i; // ax
  char v9; // al
  _BYTE *v10; // eax
  int16_t v11; // dx

  v1 = (int16_t *)result;
  v2 = 0;
LABEL_28:
  if ( v2 < word_18283A )
  {
    while ( 1 )
    {
      v3 = word_1827CE[v2];
      if ( v3 == -3 || v3 == -2 || v3 == -10 )
      {
        for ( i = 0; i < 7; ++i )
        {
          if ( word_1827CE[v2] == word_1828AC[i] )
          {
            v9 = 1;
            goto LABEL_20;
          }
        }
        v9 = 0;
LABEL_20:
        if ( !v9 )
        {
          v6 = 4 - *v1;
          v7 = &unk_1827B5;
          goto LABEL_22;
        }
      }
      else
      {
        for ( j = 0; j < 7; ++j )
        {
          if ( word_1827CE[v2] == word_1828AC[j] )
          {
            v5 = 1;
            goto LABEL_11;
          }
        }
        v5 = 0;
LABEL_11:
        if ( !v5 )
        {
          v6 = 4 - *v1;
          v7 = &unk_1827B5;
          goto LABEL_22;
        }
      }
      v6 = 4 - *v1;
      v7 = &unk_1827AD;
LABEL_22:
      SetFontStyleShadow_120CCB(v6, (int)v7);
      v10 = GetBuildItemName_B2FFA(word_1827CE[v2]);
      result = MeasureTextWidth_103971(640, v10, 0);
      v11 = result;
      if ( (int16_t)result > 171 )
        ++*v1;
      if ( *v1 > 2 )
        v11 = 0;
      if ( v11 <= 171 )
      {
        ++v2;
        goto LABEL_28;
      }
    }
  }
  return result;
}
// 103971: using guessed type int MeasureTextWidth_103971(_DWORD, _DWORD, _DWORD);
// 1827CE: using guessed type int16_t word_1827CE[];
// 18283A: using guessed type int16_t word_18283A;
// 1828AC: using guessed type int16_t word_1828AC[];


//----- (000B0499) --------------------------------------------------------
int sub_B0499(int result)
{
  int16_t *v1; // ecx
  int16_t i; // si
  _BYTE *v3; // eax
  int16_t v4; // dx

  v1 = (int16_t *)result;
  for ( i = 0; i < word_1828A8; ++i )
  {
    do
    {
      SetFontStyleShadow_120CCB(4 - *v1, (int)&unk_1827AD);
      v3 = GetBuildItemName_B2FFA(word_18283C[i]);
      result = MeasureTextWidth_103971(640, v3, 0);
      v4 = result;
      if ( (int16_t)result > 138 )
        ++*v1;
      if ( *v1 > 2 )
        v4 = 0;
    }
    while ( v4 > 138 );
  }
  return result;
}
// 103971: using guessed type int MeasureTextWidth_103971(_DWORD, _DWORD, _DWORD);
// 18283C: using guessed type int16_t word_18283C[54];
// 1828A8: using guessed type int16_t word_1828A8;


//----- (000B04FD) --------------------------------------------------------
void sub_B04FD()
{
  int v0; // eax
  int16_t v1; // si
  int v2; // edx
  int16_t j; // ax
  char v4; // al
  int16_t v5; // ax
  void *v6; // edx
  int16_t i; // ax
  char v8; // dl
  _BYTE *v9; // eax
  int16_t v10; // dx
  int v11; // [esp+0h] [ebp-4h] BYREF

  sub_B4E64(13, 469, word_18283A, 19);
  v0 = 0;
  if ( word_182AB9 )
  {
    if ( word_182AB9 >= 5 )
      v0 = 3;
    else
      v0 = 2;
  }
  v11 = v0;
  sub_B0397((int)&v11);
  v1 = 0;
  SetFontStyleShadow_120CCB(4 - v11, (int)&unk_1827AD);
  while ( v1 < word_18283A )
  {
    v2 = word_1827CE[v1];
    if ( v2 == -3 || v2 == -2 || v2 == -10 )
    {
      for ( i = 0; i < 7; ++i )
      {
        if ( word_1827CE[v1] == word_1828AC[i] )
        {
          v8 = 1;
          goto LABEL_24;
        }
      }
      v8 = 0;
LABEL_24:
      v5 = 4 - v11;
      if ( v8 )
        v6 = &unk_1827AD;
      else
        v6 = &unk_1827B5;
    }
    else
    {
      for ( j = 0; j < 7; ++j )
      {
        if ( word_1827CE[v1] == word_1828AC[j] )
        {
          v4 = 1;
          goto LABEL_15;
        }
      }
      v4 = 0;
LABEL_15:
      if ( v4 )
      {
        v5 = 4 - v11;
        v6 = &unk_1827AD;
      }
      else
      {
        v5 = 4 - v11;
        v6 = &unk_1827B5;
      }
    }
    Hook150_1E4AB0(v5, (int)v6, v1);   /* 1.50 B0614 */
    v9 = GetBuildItemName_B2FFA(word_1827CE[v1]);
    v10 = v1 * (19 - word_182AB9) + 20;
    ++v1;
    PrintShrinkToFit_102F10(13, v10, (int)v9, 171);
  }
}
// 1827CE: using guessed type int16_t word_1827CE[];
// 18283A: using guessed type int16_t word_18283A;
// 1828AC: using guessed type int16_t word_1828AC[];
// 182AB9: using guessed type int16_t word_182AB9;


//----- (000B0663) --------------------------------------------------------
void sub_B0663()
{
  int v0; // eax
  int16_t v1; // si
  int v2; // eax
  _BYTE *v3; // eax
  int v4; // eax
  int v5; // edx
  char v6; // al
  int v7; // eax
  char v8; // al
  int16_t v9; // ax
  void *v10; // edx
  _BYTE *v11; // eax
  int16_t v12; // dx
  int v13; // [esp+0h] [ebp-4h] BYREF

  sub_B4E64(13, 308, word_1828A8, 19);
  v0 = 0;
  if ( word_182AB9 )
  {
    if ( word_182AB9 >= 5 )
      v0 = 3;
    else
      v0 = 2;
  }
  v13 = v0;
  sub_B0499((int)&v13);
  v1 = 0;
  SetFontStyleShadow_120CCB(4 - v13, (int)&unk_1827AD);
  while ( v1 < word_1828A8 )
  {
    v2 = word_18283C[v1];
    if ( v2 > -100
      && v2 <= -50
      && ((v3 = (_BYTE *)(361 * curColony_19F7A8 + (uint8_t*)colonies_192B18), v3[350]) || v3[351] || v3[318] ? (v4 = 0) : (v4 = 1),
          v4
       && *(_BYTE *)(-99 * (word_18283C[v1] + 50) + (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 822) >= 2u
       && byte_1827BF != 1)
      || byte_1827BF == 1
      && word_19DEAA == word_18283C[v1]
      && word_19DEAA > -100
      && word_19DEAA <= -50
      && (uint16_t)sub_C5D97(30, 2)
      || (v5 = word_18283C[v1], v5 > -100)
      && v5 <= -50
      && !(v6 = CanColonyBuild_E11BC((char *)(361 * curColony_19F7A8 + (uint8_t*)colonies_192B18), v5))
      && byte_1827BF != 1
      || ((v7 = word_18283C[v1], v7 == -11) || v7 == -12 || v7 == -13 || v7 == -17 || v7 == -16)
      && !(uint16_t)sub_B16F0(word_18283C[v1])
      && word_18283C[v1] == -16
      && !(v8 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8), -55)) )
    {
      v9 = 4 - v13;
      v10 = &unk_1827B5;
    }
    else
    {
      v9 = 4 - v13;
      v10 = &unk_1827AD;
    }
    SetFontStyleShadow_120CCB(v9, (int)v10);
    v11 = GetBuildItemName_B2FFA(word_18283C[v1]);
    v12 = v1 * (19 - word_182AB9) + 20;
    ++v1;
    PrintShrinkToFit_102F10(485, v12, (int)v11, 138);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFDE3 je epilog funkce */
}
// 1827BF: using guessed type char byte_1827BF;
// 18283C: using guessed type int16_t word_18283C[54];
// 1828A8: using guessed type int16_t word_1828A8;
// 182AB9: using guessed type int16_t word_182AB9;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19DEAA: using guessed type int16_t word_19DEAA;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B08CA) --------------------------------------------------------
int sub_B08CA()
{
  int result; // eax
  int16_t i; // si
  _BYTE *v2; // eax
  int16_t v3; // dx

  result = sub_B4E64(13, 469, word_18283A, 19);
  for ( i = 0; i < word_18283A; ++i )
  {
    v2 = (_BYTE *)GetEString_CDF5C(12);
    v3 = AddHiddenField_11438B(13, i * (19 - word_182AB9) + 20, 184, (19 - word_182AB9) * (i + 1) + 19, v2, 41);
    result = i;
    word_19DDB4[result] = v3;
  }
  return result;
}
// 18283A: using guessed type int16_t word_18283A;
// 182AB9: using guessed type int16_t word_182AB9;
// 19DDB4: using guessed type int16_t word_19DDB4[54];


//----- (000B094C) --------------------------------------------------------
int sub_B094C_131()
{
  int result; // eax
  int16_t i; // si
  _BYTE *v2; // eax
  int16_t v3; // dx

  result = sub_B4E64(13, 308, word_1828A8, 19);
  for ( i = 0; i < word_1828A8; ++i )
  {
    v2 = (_BYTE *)GetEString_CDF5C(12);
    v3 = AddHiddenField_11438B(485, i * (19 - word_182AB9) + 20, 623, (19 - word_182AB9) * (i + 1) + 19, v2, 41);
    result = i;
    word_19DE20[result] = v3;
  }
  return result;
}
// 1828A8: using guessed type int16_t word_1828A8;
// 182AB9: using guessed type int16_t word_182AB9;
// 19DE20: using guessed type int16_t word_19DE20[54];


//----- (000B09CE) --------------------------------------------------------
char sub_B09CE()
{
  int16_t v0; // cx
  char v1; // bl
  int16_t i; // ax
  int v3; // edx

  v0 = -1;
  v1 = 0;
  for ( i = 0; i < 7; ++i )
  {
    if ( v0 == -1 )
    {
      v3 = word_1828AC[i];
      if ( v3 != -1 && (v3 == -3 || v3 == -2 || v3 == -10) )
        v0 = i;
    }
    else if ( word_1828AC[i] != -1 )
    {
      v1 = 1;
    }
  }
  return v1;
}
// 1828AC: using guessed type int16_t word_1828AC[];


//----- (000B0A24) --------------------------------------------------------
_DWORD *LoadColonyBuildingGraphics_B0A24()
{
  int16_t i; // cx
  int v1; // esi
  _DWORD *v2; // eax
  _DWORD *result; // eax

  for ( i = 0; i < 7; ++i )
  {
    if ( i )
    {
      v1 = i;
      v2 = LbxReloadNext_126B42((int)aColbldgLbx, i, mainPool_192ED4);
    }
    else
    {
      v1 = 0;
      v2 = LbxReload_126AFD((int)aColbldgLbx, 0, mainPool_192ED4);
    }
    dword_19DD98[v1] = (int)v2;
  }
  dword_19DD8C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 8100);
  result = LbxReloadNext_126B42((int)aColsumLbx, 21, mainPool_192ED4);
  dword_19DD90 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19DD8C: using guessed type int dword_19DD8C;
// 19DD90: using guessed type int dword_19DD90;
// 19DD98: using guessed type int dword_19DD98[];


//----- (000B0A9C) --------------------------------------------------------
void sub_B0A9C( int a1)
{
  SetWindow_128AB6(203, 9, 285, 103);
  EnableClipping_12B634();
  sub_BD988(244, 93, a1, 5, 5);
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  DisableClipping_12B65C();
}


//----- (000B0AE3) --------------------------------------------------------
/* wave 182: rewritten from the asm (Hex-Rays: "call analysis failed"); the
   jmp to 0xB065D is the shared epilogue of DrawBuildItemInfo_B3328. */
void sub_B0AE3(int a1)
{
  int v1; // [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( byte_17EB4B[19 * (int16_t)a1] == 7 )
    FlicDrawCentered_C5CFF(244, 56, (int16_t *)(intptr_t)sub_BE306(a1));
  else
    sub_B0A9C(a1);
  if ( (int16_t)a1 == -1 )
    return;
  SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
  v1 = 0;
  PrintShrinkToFit_102F10(306, (int16_t)(13 * v1 + 21), (int)(intptr_t)GetTechName_BB40D((int16_t)a1), 156);
  v1 = 2;
  SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
  PrintBuildItemCosts_B3B56((int16_t)curColony_19F7A8, a1, (_WORD *)&v1);
  sub_AFB0D(209, 119, 248, *(int16_t *)((char *)word_17EB43 + 19 * (int16_t)a1));
}


//----- (000B0BAE) --------------------------------------------------------
/* wave 183: rewritten from asm - `enter 5E4h / push eax, edx / sub ebp, 662h`:
   Hex-Rays read the arguments as uninitialized locals (v4, v16, v17) and the
   bit test ran on garbage (crash). a1 = weapon slot (id, mod bits at +5),
   a2 = output buffer, a3 (bl) = list the other mods, a4 (cl) > 1 = 2nd name set. */
int64_t sub_B0BAE(int16_t *a1, int a2, int a3, unsigned int a4)
{
  char v18[500]; // [ebp-5E4h] other mods
  char v19[500]; // [ebp-3F0h] mods 1 and 2, each followed by " "
  char v20[500]; // [ebp-1FCh] weapon name
  int16_t i; // bx
  const char *v9;

  strcpy(v20, (uint8_t)a4 > 1u ? (char *)WEAPON_NAME(0x7807, *a1) : (char *)WEAPON_NAME(0x7803, *a1));
  strcpy(v19, (char *)GetEString_CDF5C(12));
  strcpy(v18, (char *)GetEString_CDF5C(12));
  for ( i = 0; i < 15; ++i )
  {
    if ( !(uint16_t)GetBit_1276F0((int)(intptr_t)a1 + 5, i) )   /* B0C3A */
      continue;
    v9 = (char *)(intptr_t)*(int *)((char *)&off_17FD0F + 15 * i);
    if ( i == 1 || i == 2 )
    {
      strcat(v19, v9);
      strcat(v19, asc_179D88);
    }
    else
    {
      strcat(v18, v9);
    }
  }
  return sprintf((char *)(intptr_t)a2, (char *)GetEString_CDF5C(81), v19, v20,
                 (char)a3 ? v18 : (char *)GetEString_CDF5C(12));   /* B0CC7 */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17F803: using guessed type _UNKNOWN *off_17F803;
// 17F807: using guessed type _UNKNOWN *off_17F807;
// 17FD0F: using guessed type _UNKNOWN *off_17FD0F;


//----- (000B0CF6) --------------------------------------------------------
char FormatShipDesignSpecs_B0CF6(uint8_t* a1, int a2, int a3)
{
  char *v4; // eax
  int64_t v5; // rax
  int v6; // eax
  int v7; // ebx
  int16_t v8; // ax
  char *v9; // eax
  int v10; // eax
  char *v11; // eax
  int v12; // eax
  char *v13; // eax
  int v14; // eax
  char *v15; // eax
  int v16; // eax
  char *v17; // eax
  int v18; // eax
  char *v19; // eax
  int v20; // eax
  char *v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // edx
  int v25; // eax
  int16_t v26; // ax
  char *v27; // eax
  int v28; // eax
  char *v29; // eax
  int v30; // eax
  int16_t i; // bx
  char *v32; // eax
  int v33; // eax
  char *v34; // eax
  int v35; // eax
  int v36; // eax
  int v37; // edx
  int16_t v38; // cx
  int64_t v39; // rax
  char *v40; // eax
  int v41; // eax
  char *v42; // esi
  int16_t v43; // ax
  char *v44; // eax
  char *v45; // eax
  int v46; // eax
  int v48; // [esp-Ch] [ebp-C90h]
  int16_t *v49; // [esp-8h] [ebp-C8Ch]
  int v50; // [esp-8h] [ebp-C8Ch]
  int v51; // [esp-8h] [ebp-C8Ch]
  char *v52; // [esp-4h] [ebp-C88h]
  int v53; // [esp-4h] [ebp-C88h]
  int v54; // [esp-4h] [ebp-C88h]
  int v55; // [esp-4h] [ebp-C88h]
  int v56; // [esp-4h] [ebp-C88h]
  int v57; // [esp-4h] [ebp-C88h]
  _BYTE *v58; // [esp-4h] [ebp-C88h]
  int v59; // [esp-4h] [ebp-C88h]
  _BYTE v61[1600]; // [esp+4h] [ebp-C80h] BYREF
  char v62[500]; // [esp+644h] [ebp-640h] BYREF
  char v63[500]; // [esp+838h] [ebp-44Ch] BYREF
  char v64[548]; // [esp+A2Ch] [ebp-258h] BYREF   /* wave 183: grown to the stack slot (was [532]) */
  char v65[13]; // [ebp-44h] - wave 183: one string, was int v65 + char v66[12]
  int v67; // [esp+C50h] [ebp-34h]
  int v68; // [esp+C54h] [ebp-30h]
  int v69; // [esp+C58h] [ebp-2Ch]
  char *v70; // [esp+C5Ch] [ebp-28h]
  char *v71; // [esp+C60h] [ebp-24h]
  int v72; // [esp+C64h] [ebp-20h]
  int v73; // [esp+C68h] [ebp-1Ch]
  int v74; // [esp+C6Ch] [ebp-18h]
  int v75; // [esp+C70h] [ebp-14h]
  int v76; // [esp+C74h] [ebp-10h]
  int v77; // [esp+C78h] [ebp-Ch]
  int v78; // [esp+C7Ch] [ebp-8h]
  char v79; // [esp+C80h] [ebp-4h]

  memcpy(v65, "\x17t\x07T0,5,124.", 13);   /* B0D06: 13 bytes from word_AF742 */
  v4 = (char *)GetEString_CDF5C(70);
  v79 = 0;
  v74 = 0;
  v5 = sprintf(a2, v4, v65);
  v75 = a2 + (int)v5;   /* wave 183: B0D2C add edx, eax - edx still holds the buffer a2 */
  v6 = 0;
  do
  {
    v7 = 200 * (int16_t)v6++;
    v61[v7] = 0;
  }
  while ( (int16_t)v6 < 8 );
  if ( a3 )
  {
    if ( *(int16_t *)(a1 + 116) > (g_orion150 ? -1 : 0) )   /* 1.50 B0D61: jge */
    {
      strcpy(v64, (char *)FormatLeaderTitle_97588(*(_WORD *)(a1 + 116), 0));
      strcpy(v63, (char *)sub_753F2((a1 - ((uint8_t*)ships_197F9C)) / 129));
      v52 = v63;
      v49 = (int16_t *)v64;
      v48 = a1;
      v8 = 78;
    }
    else
    {
      v52 = (char *)&unk_179D8A;
      v49 = sub_753F2((a1 - ((uint8_t*)ships_197F9C)) / 129);
      v48 = a1;
      v8 = 79;
    }
    v9 = (char *)GetEString_CDF5C(v8);
    v10 = sprintf(v75, v9, &unk_179D8D, v48, v49, v52);
    v75 += v10;
  }
  v53 = *(int16_t *)(a1 + 94);
  v11 = (char *)GetEString_CDF5C(99);
  v12 = sprintf(v75, v11, &unk_179D8D, &unk_179D90, v53);
  v75 += v12;
  v54 = *(int *)((char *)&off_17F6A1 + 59 * *(uint8_t *)(a1 + 18));
  v13 = (char *)GetEString_CDF5C(119);
  v14 = sprintf(v75, v13, &unk_179D8D, &unk_179D90, (char *)(intptr_t)v54);
  v75 += v14;
  v55 = *(int *)((char *)&off_17FDEC + 22 * *(uint8_t *)(a1 + 21));
  v15 = (char *)GetEString_CDF5C(98);
  v16 = sprintf(v75, v15, &unk_179D8D, &unk_179D90, (char *)(intptr_t)v55);
  v75 += v16;
  v56 = *(int *)((char *)&off_17F638 + 15 * *(uint8_t *)(a1 + 22));
  v17 = (char *)GetEString_CDF5C(91);
  v18 = sprintf(v75, v17, &unk_179D8D, &unk_179D90, (char *)(intptr_t)v56);
  v75 += v18;
  v57 = *(int *)((char *)&off_17FE70 + 46 * *(uint8_t *)(a1 + 19));
  v19 = (char *)GetEString_CDF5C(104);
  v20 = sprintf(v75, v19, &unk_179D8D, &unk_179D90, (char *)(intptr_t)v57);
  v75 += v20;
  v21 = (char *)GetEString_CDF5C(130);
  v22 = sprintf(v75, v21, &unk_179D8D);
  v75 += v22;
  v69 = a1 + 28;
  v72 = 4 * v74;
  v78 = 0;
  v76 = 0;
  v70 = &v61[200 * v74];
  do
  {
    v23 = 8 * (int16_t)v76;
    v73 = v23 + a1;
    if ( *(_WORD *)(v23 + a1 + 28) )
    {
      sub_B0BAE((int16_t *)(v69 + v23), (int)v62, 0, *(_BYTE *)(v23 + a1 + 30));
      if ( (int16_t)GetStringWidth_12066F((int)v62) <= 110 )
      {
        v50 = *(uint8_t *)(v73 + 30);
        if ( (int16_t)v78 % 2 )
          v26 = 88;
        else
          v26 = 87;
        v27 = (char *)GetEString_CDF5C(v26);
        v28 = sprintf(v75, v27, &unk_179D8D, v50, v62);
        v75 += v28;
        ++v78;
      }
      else
      {
        v24 = v72;
        strcpy(v70, v62);
        ++v74;
        v72 += 4;
        v25 = *(uint8_t *)(v73 + 30);
        v70 += 200;
        *(_DWORD *)&v64[v24 + 500] = v25;
      }
    }
    ++v76;
  }
  while ( (int16_t)v76 < 8 );
  if ( v74 > 0 )
  {
    if ( (int16_t)v78 % 2 )
    {
      v29 = (char *)GetEString_CDF5C(127);
      v30 = sprintf(v75, v29);
      v75 += v30;
    }
    for ( i = 0; i < v74; ++i )
    {
      v58 = &v61[200 * i];
      v51 = *(_DWORD *)&v64[4 * i + 500];
      v32 = (char *)GetEString_CDF5C(88);
      v33 = sprintf(v75, v32, &unk_179D8D, v51, v58);
      v75 += v33;
    }
  }
  if ( (int16_t)v78 % 2 == 1 )
  {
    v34 = (char *)GetEString_CDF5C(127);
    v35 = sprintf(v75, v34);
    v75 += v35;
  }
  v36 = 0;
  do
  {
    v37 = 200 * (int16_t)v36++;
    v61[v37] = 0;
  }
  while ( (int16_t)v36 < 8 );
  v67 = 0;
  v77 = 0;
  v68 = a1 + 23;
  v38 = 0;
  v71 = v61;
  do
  {
    LOWORD(v39) = GetBit_1276F0(v68, v38);
    if ( (_WORD)v39 )
    {
      if ( !v79 )
      {
        v40 = (char *)GetEString_CDF5C(129);
        v79 = 1;
        v41 = sprintf(v75, v40, &unk_179D8D);
        v75 += v41;
      }
      if ( (int16_t)GetStringWidth_12066F(*(int *)((char *)&off_17EEE0 + 47 * v38)) <= 115 )
      {
        v59 = *(int *)((char *)&off_17EEE0 + 47 * v38);
        if ( (int16_t)v77 % 2 )
          v43 = 90;
        else
          v43 = 89;
        v44 = (char *)GetEString_CDF5C(v43);
        LODWORD(v39) = sprintf(v75, v44, &unk_179D8D, v59);
        v75 += v39;
        ++v77;
      }
      else
      {
        v42 = ((char *)(intptr_t)*(int *)((char *)&off_17EEE0 + 47 * v38));
        ++v67;
        strcpy(v71, v42);
        v71 += 200;
      }
    }
    ++v38;
  }
  while ( v38 < 39 );
  if ( v67 > 0 )
  {
    if ( (int16_t)v77 % 2 )
    {
      v45 = (char *)GetEString_CDF5C(127);
      v46 = sprintf(v75, v45);
      v75 += v46;
    }
    WORD2(v39) = 0;
    while ( 1 )
    {
      LOBYTE(v39) = BYTE4(v39);
      if ( SWORD2(v39) >= v67 )
        break;
      LODWORD(v39) = GetEString_CDF5C(90);
      v39 = sprintf(v75, (char *)v39, &unk_179D8D, &v61[200 * SWORD2(v39)]);
      v75 += v39;
    }
  }
  return v39;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EEE0: using guessed type _UNKNOWN *off_17EEE0;
// 17F638: using guessed type _UNKNOWN *off_17F638;
// 17F6A1: using guessed type _UNKNOWN *off_17F6A1;
// 17FDEC: using guessed type _UNKNOWN *off_17FDEC;
// 17FE70: using guessed type _UNKNOWN *off_17FE70;
// 197F9C: using guessed type int ships_197F9C;


//----- (000B124A) --------------------------------------------------------
void sub_B124A(int a1)
{
  _BYTE v2[20000]; // [esp+0h] [ebp-4E20h] BYREF

  SetFontStyleShadow_120CCB(1, (int)&unk_1827AD);
  SetFontCharSpacing_120E8C(1);
  sub_120E60(2);
  FormatShipDesignSpecs_B0CF6(a1, (int)v2, 0);
  /* vlna 95: asm 0xB12A2 - eax=0D4h, edx=072h, ebx=0F8h, ecx=0BAh */
  sub_1031AA(212, 114, 248, 186, (int)v2, 0);
}


//----- (000B12AC) --------------------------------------------------------
void sub_B12AC(int a1)
{
  int16_t v1; // bx
  int v2; // esi
  int16_t v3; // cx
  int v4; // edi
  int16_t v5; // dx
  int v6; // [esp+0h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  v2 = -(a1 + 50);
  v3 = a1;
  if ( (int16_t)a1 > -100 && (int16_t)a1 <= -50 )
  {
    v6 = 0;
    SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
    if ( v1 != 4 )
    {
      v4 = 99 * (int16_t)v2;
      v5 = 13 * v6++ + 21;
      Print_1212B3(306, v5, v4 + (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 806);
      ++v6;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      SetFontCharSpacing_120E8C(1);
      sub_120E60(2);
      PrintBuildItemCosts_B3B56(curColony_19F7A8, v3, &v6);
      sub_B124A(v4 + (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 806);
    }
  }
  sub_BAC4C(244, 56, v2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFDE3 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B13A0) --------------------------------------------------------
void sub_B13A0(int a1)
{
  int v1; // edi
  int16_t v2; // cx
  int v3; // esi
  int v4; // [esp+0h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = -(a1 + 100);
  v2 = a1;
  if ( (int16_t)a1 <= -100 )
  {
    v3 = 129 * (int16_t)v1;
    SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
    Print_1212B3(306, 21, v3 + ((uint8_t*)ships_197F9C));
    v4 = 2;
    SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
    SetFontCharSpacing_120E8C(1);
    sub_120E60(2);
    PrintBuildItemCosts_B3B56(curColony_19F7A8, v2, &v4);
    sub_B124A(v3 + ((uint8_t*)ships_197F9C));
  }
  sub_BAAC5(244, 56, v1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFDE3 je epilog funkce */
}
// 197F9C: using guessed type int ships_197F9C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B1458) --------------------------------------------------------
void HighlightBuildListItem_B1458()
{
  int16_t v0; // si
  int16_t i; // si

  if ( word_1828AA[0] != -1 )
  {
    if ( word_1828AA[0] < 49 )
    {
      for ( i = 0; i < word_18283A; ++i )
      {
        if ( word_1828AA[0] == word_1827CE[i] )
          DrawFrame_1297C3(8, i * (19 - word_182AB9) + 18, 171, 19 - word_182AB9 - 1, 1, 100);
      }
    }
    else
    {
      v0 = word_1828AA[0] - 49;
      if ( (word_19DEAA == word_1828AC[(int16_t)(word_1828AA[0] - 49)]
         || word_1828AA[0] != 49 && word_1828AC[v0] == -10 && word_19DEAA == word_1828AA[v0]
         || v0 < 6 && word_1828AE[v0] == -10 && word_19DEAA == word_1828AE[v0])
        && word_1828BE >= word_1827C0[0]
        && word_1828BE <= word_1827CC
        && word_1828AC[v0] != -1 )
      {
        DrawFrame_1297C3(207, 20 * v0 + 332, 252, 16, 1, 239);
        if ( v0 && word_1828AC[v0] == -10 )
          DrawFrame_1297C3(207, 20 * (v0 - 1) + 332, 252, 16, 1, 239);
        if ( v0 < 6 && word_1828AE[v0] == -10 )
          DrawFrame_1297C3(207, 20 * (v0 + 1) + 332, 252, 16, 1, 239);
        ResetMouseCursor_C0AF4();
      }
      else
      {
        DrawFrame_1297C3(207, 20 * v0 + 332, 252, 16, 1, 100);
        if ( v0 && word_1828AC[v0] == -10 )
          DrawFrame_1297C3(207, 20 * (v0 - 1) + 332, 252, 16, 1, 100);
        if ( v0 < 6 && word_1828AE[v0] == -10 )
          DrawFrame_1297C3(207, 20 * (v0 + 1) + 332, 252, 16, 1, 100);
        SetMouseList_123E6C((int)unk_182765, 4);
      }
    }
  }
}
// 1827C0: using guessed type int16_t word_1827C0;
// 1827CC: using guessed type int16_t word_1827CC;
// 1827CE: using guessed type int16_t word_1827CE[];
// 18283A: using guessed type int16_t word_18283A;
// 1828AA: using guessed type int16_t word_1828AA[];
// 1828AC: using guessed type int16_t word_1828AC[];
// 1828AE: using guessed type int16_t word_1828AE[5];
// 1828BE: using guessed type int16_t word_1828BE;
// 182AB9: using guessed type int16_t word_182AB9;
// 19DEAA: using guessed type int16_t word_19DEAA;


//----- (000B16F0) --------------------------------------------------------
int sub_B16F0( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  switch ( a1 )
  {
    case -12:
      return 1;
    case -17:
      return 4;
    case -11:
      return 2;
  }
  return 0;
}


//----- (000B1715) --------------------------------------------------------
char AddToBuildQueue_B1715( int a1)
{
  int16_t i; // bx
  int16_t v3; // si
  int v5; // ebx
  int16_t v6; // ax
  int v7; // edx
  int16_t v8; // ax
  int v9; // edx
  int16_t v10; // ax
  int v11; // ebx
  int16_t v12; // ax
  int v13; // eax
  int16_t v14; // ax
  int16_t v15; // di
  int v16; // eax
  char v17; // al
  int v18; // eax
  int v19; // eax
  int16_t v20; // ax
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // eax
  char v25; // al
  int16_t v26; // ax
  int v27; // eax
  int v28; // eax
  int v29; // eax
  int v30; // eax

  for ( i = 0; i < 7; ++i )
  {
    if ( word_1828AC[i] == -1 )
      goto LABEL_6;
  }
  i = -1;
LABEL_6:
  v3 = i;
  if ( i == -1 )
  {
    if ( byte_1827BF )
    {
      byte_1827BF = 0;
      ResetMouseCursor_C0AF4();
    }
    return 0;
  }
  if ( a1 > 0 && a1 < 49 || a1 == -3 || a1 == -2 || a1 == -10 || a1 == -15 || a1 <= -100 )
  {
LABEL_17:
    word_1828AC[v3] = a1;
    goto LABEL_45;
  }
  if ( a1 == -6 || a1 == -4 || a1 == -5 || a1 == -7 )
  {
    if ( a1 != -7 )
    {
      v5 = colonies_192B18[curColony_19F7A8].population;
      v6 = sub_AFDE9(-6);
      v7 = v6;
      v8 = sub_AFDE9(-4);
      v9 = v8 + v5 + v7;
      v10 = sub_AFDE9(-5);
      v11 = v9 + v10;
      v12 = sub_E0B4F((int16_t *)((uint8_t*)planets_1930D4 + 17 * colonies_192B18[curColony_19F7A8].planet), currentPlayer_19999C);
      if ( v11 + 1 >= v12 )
      {
        v13 = GetEString_CDF5C(520);
        v14 = Hook150_1E25A0(v13);   /* 1.50 B183E; wave 182: YES/NO answer was dropped */
        if ( !v14 )
          goto LABEL_45;
      }
    }
    goto LABEL_17;
  }
  if ( a1 != -11 && a1 != -12 && a1 != -13 && a1 != -17 && a1 != -16 )
  {
    if ( a1 <= -100 || a1 > -50 )
    {
      v29 = GetEString_CDF5C(332);
      sub_C5B5F(v29);
      DeactivateAutoFunction_119281();
      v30 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
      sub_B3E75(v30);
      redrawBackground_182ACA = 1;
      return 0;
    }
    v25 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8), a1);   /* wave 182: result in al */
    if ( !v25 )
    {
      if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C - 99 * (a1 + 50) + 822) != 4
        || players_197F98[(int8_t)colonies_192B18[curColony_19F7A8].owner].techs[186] == 3 )
      {
        if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C - 99 * (a1 + 50) + 822) != 5
          || players_197F98[(int8_t)colonies_192B18[curColony_19F7A8].owner].techs[55] == 3 )
        {
          v26 = 567;
        }
        else
        {
          v26 = 581;
        }
      }
      else
      {
        v26 = 582;
      }
      v27 = GetEString_CDF5C(v26);
      sub_C5B5F(v27);
      DeactivateAutoFunction_119281();
      v28 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
      sub_B3E75(v28);
      redrawBackground_182ACA = 1;
      if ( g_orion150 )   /* 1.50 B1BBC: jmp loc_B1A15 */
        byte_1827BF = 0;
      goto LABEL_45;
    }
    v20 = sub_AF76F(-(int16_t)(a1 + 50));
    if ( v20 == -1 )
      goto LABEL_43;
    goto LABEL_44;
  }
  v15 = 4;
  if ( (uint16_t)sub_B16F0(a1) == 1 )
  {
    v15 = 5;
    CreateColonyShipDesign_564CD(
      (int8_t)colonies_192B18[curColony_19F7A8].owner,
      (uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner + 1301);
    goto LABEL_42;
  }
  if ( (uint16_t)sub_B16F0(a1) == 4 )
  {
    v15 = 5;
    CreateOutpostShipDesign_56586(
      (int8_t)colonies_192B18[curColony_19F7A8].owner,
      (uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner + 1301);
    goto LABEL_42;
  }
  if ( (uint16_t)sub_B16F0(a1) == 2 )
  {
    v15 = 5;
    CreateTransportDesign_5663E(
      (int8_t)colonies_192B18[curColony_19F7A8].owner,
      (uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner + 1301);
    goto LABEL_42;
  }
  if ( (uint16_t)sub_B16F0(a1) )
    goto LABEL_42;
  v16 = 361 * curColony_19F7A8;
  if ( a1 == -16 )
  {
    v15 = 5;
    v17 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + v16), -55);   /* wave 182: result in al */
    if ( !v17 )
    {
      v18 = GetEString_CDF5C(581);
      sub_C5B5F(v18);
      DeactivateAutoFunction_119281();
      v19 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
      sub_B3E75(v19);
      redrawBackground_182ACA = 1;
      return 1;
    }
LABEL_42:
    v20 = sub_AF76F(v15);
    if ( v20 == -1 )
    {
LABEL_43:
      v21 = GetEString_CDF5C(538);
      sub_C5B5F(v21);
      DeactivateAutoFunction_119281();
      v22 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
      sub_B3E75(v22);
      redrawBackground_182ACA = 1;
      byte_1827BF = 0;
      goto LABEL_45;
    }
LABEL_44:
    word_1828AC[i] = -(int16_t)(v20 + 100);
LABEL_45:
    if ( word_1828AA[0] != -1 && byte_1827BF != 2 )
    {
      sub_B230D(v3, word_1828AA[0] - 49);
      ResetMouseCursor_C0AF4();
    }
    if ( byte_1827BF == 2 )
    {
      byte_1827BF = 0;
      ResetMouseCursor_C0AF4();
      if ( a1 != -3 && a1 != -2 && a1 != -10 && !(uint8_t)AddToBuildQueue_B1715(-10) )
      {
        v23 = GetEString_CDF5C(392);
        sub_C5B5F(v23);
        DeactivateAutoFunction_119281();
        v24 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
        sub_B3E75(v24);
        redrawBackground_182ACA = 1;
        if ( byte_1827BF )
        {
          byte_1827BF = 0;
          ResetMouseCursor_C0AF4();
        }
      }
    }
    sub_B20BD();
    return 1;
  }
  byte_1827BD = 1;
  word_199838 = 4;
  *(_BYTE *)((uint8_t*)colonies_192B18 + v16 + 297) = word_19DEAC;
  return 1;
}
// B3E75: using guessed type int sub_B3E75(_DWORD);
// 1827BD: using guessed type char byte_1827BD;
// 1827BF: using guessed type char byte_1827BF;
// 1828AA: using guessed type int16_t word_1828AA[];
// 1828AC: using guessed type int16_t word_1828AC[];
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199838: using guessed type int16_t word_199838;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19DEAC: using guessed type int16_t word_19DEAC;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B1C5D) --------------------------------------------------------
int FindBuildQueueItem_B1C5D( int a1, int a2)
{
  int result; // eax
  int v4; // ebx

  a1 = (int16_t)a1;   /* wave 183: asm uses cx / dx only (callers pass a dirty high word) */
  a2 = (int16_t)a2;
  for ( result = 0; (int16_t)result < 7; ++result )
  {
    if ( a2 <= 0 || a2 >= 49 )
    {
      if ( a2 > -100 && a2 <= -50 )
        return -1;
      v4 = 2 * (int16_t)result + (uint8_t*)colonies_192B18 + 361 * a1;
      if ( *(int16_t *)(v4 + 277) > -100 )
      {
        if ( a2 < 49 )
        {
          if ( (a2 == -6 || a2 == -4 || a2 == -5 || a2 == -7 || a2 == -3 || a2 == -2 || a2 == -10 || a2 == -15)
            && a2 == colonies_192B18[a1].buildQueue[(int16_t)result] )
          {
            return result;
          }
        }
        else if ( a2 - 49 == (int16_t)result )
        {
          return result;
        }
      }
      else if ( a2 == *(int16_t *)(v4 + 277) )
      {
        return result;
      }
    }
    else if ( a2 == colonies_192B18[a1].buildQueue[(int16_t)result] )
    {
      return result;
    }
  }
  return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B1D57) --------------------------------------------------------
int sub_B1D57( int a1)
{
  int i; // edx

  a1 = (int16_t)a1;   /* wave 183: 16-bit compares in asm */
  for ( i = 0; (int16_t)i < 7; ++i )
  {
    if ( a1 <= 0 || a1 >= 49 )
    {
      if ( a1 > -100 && a1 <= -50 )
        return -1;
      if ( word_1828AC[(int16_t)i] > -100 )
      {
        if ( a1 < 49 )
        {
          if ( (a1 == -6 || a1 == -4 || a1 == -5 || a1 == -7 || a1 == -3 || a1 == -2 || a1 == -10 || a1 == -15)
            && a1 == word_1828AC[(int16_t)i] )
          {
            return i;
          }
        }
        else if ( a1 - 49 == (int16_t)i )
        {
          return i;
        }
      }
      else if ( a1 == word_1828AC[(int16_t)i] )
      {
        return i;
      }
    }
    else if ( a1 == word_1828AC[(int16_t)i] )
    {
      return i;
    }
  }
  return -1;
}
// 1828AC: using guessed type int16_t word_1828AC[];


//----- (000B1E19) --------------------------------------------------------
int16_t RemoveBuildQueueItem_B1E19_131( int a1, int a2)
{
  int16_t result; // ax
  int v4; // eax
  int v5; // ecx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = (uint16_t)colonies_192B18[a1].buildQueue[a2];
  if ( a2 != -1 )
  {
    if ( result <= -100 )
    {
      v4 = 129 * (int16_t)-(int16_t)(result + 100);
      v5 = ((uint8_t*)ships_197F9C);
      *(_BYTE *)(((uint8_t*)ships_197F9C) + v4 + 100) = 5;
      *(_WORD *)(v5 + v4 + 101) = -1;
    }
    return sub_B20ED(a1, a2);
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F9C: using guessed type int ships_197F9C;


//----- (000B1E77) --------------------------------------------------------
int16_t RemoveRefitFromQueue_B1E77( int a1)
{
  int16_t v1; // cx
  int v2; // esi
  int16_t result; // ax
  int v4; // eax
  int16_t v5; // ax
  int v6; // eax
  int v7; // edx
  int v8; // eax
  int v9; // eax
  int16_t v10; // si
  int v11; // eax
  int16_t v12; // ax
  int v13; // edx
  int v14; // eax
  int v15; // eax
  int16_t v16; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  v2 = a1;
  result = word_1828AC[a1];
  if ( v2 != -1 )
  {
    if ( result <= -100 )
    {
      if ( *(_BYTE *)(((uint8_t*)ships_197F9C) - 129 * (result + 100) + 100) == 4 )
      {
        v4 = GetEString_CDF5C(531);
        v5 = ConfirmDialog_77658(v4);   /* wave 182: YES/NO answer was dropped */
        if ( !v5 )
          goto LABEL_7;
      }
      if ( !WordArrayContains_C5A84(word_1828AC[v1], 361 * curColony_19F7A8 + (uint8_t*)colonies_192B18 + 277, 0xEu) )
      {
        v6 = 129 * (int16_t)-(int16_t)(word_1828AC[v1] + 100);
        v7 = ((uint8_t*)ships_197F9C);
        *(_BYTE *)(((uint8_t*)ships_197F9C) + v6 + 100) = 5;
        *(_WORD *)(v7 + v6 + 101) = -1;
      }
      DeactivateAutoFunction_119281();
      v9 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
      sub_B3E75(v9);
      redrawBackground_182ACA = 1;
    }
    if ( v1 && word_1828AC[v1] == -10 )
    {
      v10 = word_1828AC[--v1];
      if ( v10 <= -100 )
      {
        if ( *(_BYTE *)(((uint8_t*)ships_197F9C) - 129 * (v10 + 100) + 100) != 4 || (v11 = GetEString_CDF5C(531), v12 = ConfirmDialog_77658(v11), (int16_t)v12) )   /* wave 184: B1EC0 test ax, ax */
        {
          if ( !WordArrayContains_C5A84(v10, (uint8_t*)colonies_192B18 + 361 * curColony_19F7A8 + 277, 0xEu) )
          {
            v13 = 129 * (int16_t)-(int16_t)(v10 + 100);
            v14 = ((uint8_t*)ships_197F9C);
            *(_BYTE *)(v13 + ((uint8_t*)ships_197F9C) + 100) = 5;
            *(_WORD *)(v13 + v14 + 101) = -1;
          }
          DeactivateAutoFunction_119281();
          v15 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
          sub_B3E75(v15);
          redrawBackground_182ACA = 1;
          goto LABEL_20;
        }
LABEL_7:
        DeactivateAutoFunction_119281();
        v8 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
        result = sub_B3E75(v8);
        redrawBackground_182ACA = 1;
        return result;
      }
    }
    else if ( v1 >= 6 || word_1828AE[v1] != -10 )
    {
      v16 = v1;
      return ShiftBuildListItems_B2150(v16);
    }
LABEL_20:
    ShiftBuildListItems_B2150(v1 + 1);
    v16 = v1;
    return ShiftBuildListItems_B2150(v16);
  }
  return result;
}
// B3E75: using guessed type int sub_B3E75(_DWORD);
// 1828AC: using guessed type int16_t word_1828AC[];
// 1828AE: using guessed type int16_t word_1828AE[5];
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F9C: using guessed type int ships_197F9C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B206F) --------------------------------------------------------
void RemoveBuildItemFromQueue_B206F( int a1, int a2)
{
  int16_t i; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  for ( i = FindBuildQueueItem_B1C5D(a1, a2); i != -1; i = FindBuildQueueItem_B1C5D(a1, a2) )
    RemoveBuildQueueItem_B1E19(a1, i);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB1E73 je epilog funkce */
}


//----- (000B20A1) --------------------------------------------------------
int16_t ClearBuildQueue_B20A1( int a1)
{
  int16_t i; // bx
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  for ( i = 0; i < 7; ++i )
    result = RemoveBuildQueueItem_B1E19(a1, 0);
  return result;
}


//----- (000B20BD) --------------------------------------------------------
int sub_B20BD()
{
  int v0; // ebx
  int16_t i; // dx
  int result; // eax

  v0 = 0;
  do
  {
    for ( i = 0; i < 7; ++i )
    {
      result = word_1828AC[i];
      if ( result == -1 )
        result = ShiftBuildListItems_B2150(i);
    }
    ++v0;
  }
  while ( (int16_t)v0 < 2 );
  return result;
}
// 1828AC: using guessed type int16_t word_1828AC[];


//----- (000B20ED) --------------------------------------------------------
int sub_B20ED( int a1, int a2)
{
  int16_t i; // cx
  int v4; // eax
  int v5; // eax
  int result; // eax

  do
  {
    for ( i = a2; i < 6; ++i )
    {
      v4 = 2 * i;
      *(_WORD *)(361 * a1 + (uint8_t*)colonies_192B18 + v4 + 277) = *(_WORD *)(361 * a1 + (uint8_t*)colonies_192B18 + v4 + 279);
    }
    v5 = 361 * a1 + (uint8_t*)colonies_192B18;
    *(_WORD *)(v5 + 289) = -1;
    result = *(int16_t *)(v5 + 2 * a2 + 277);
  }
  while ( result == -10 );
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B2150) --------------------------------------------------------
int ShiftBuildListItems_B2150( int a1)
{
  int16_t i; // bx
  int v3; // eax
  int16_t v4; // cx
  int result; // eax

  do
  {
    for ( i = a1; i < 6; ++i )
    {
      v3 = i;
      v4 = word_1828AE[i];
      word_1828AC[v3] = v4;
    }
    word_1828B8 = -1;
    result = word_1828AC[a1];
  }
  while ( result == -10 );
  return result;
}
// 1828AC: using guessed type int16_t word_1828AC[];
// 1828AE: using guessed type int16_t word_1828AE[5];
// 1828B8: using guessed type int16_t word_1828B8;


//----- (000B2190) --------------------------------------------------------
void QueueShipRefit_B2190()
{
  int16_t v0; // si
  int v1; // ecx
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int64_t v5; // rax
  int v6; // eax
  int64_t v7; // rax
  int16_t v8; // [esp+4h] [ebp-4h]

  _BOOL1 ok;
  _BYTE *src;

  v0 = word_19DEA8;
  v1 = 129 * word_19DEA8;
  v8 = *(_WORD *)(v1 + ((uint8_t*)ships_197F9C) + 94);
  byte_199EF1 = 0;
  ok = AddToBuildQueue_B1715(-(int16_t)(word_19DEA8 + 100));
  src = (_BYTE *)((uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner + 1301);
  if ( g_orion150 )   /* 1.50 B21CF, B2238: jmp sub_1E104F (edi = ok, on at B2205), jmp sub_1E0FFA */
    *(uint32_t *)Hook150_Ecode(0x1E0FF6) = (uint32_t)(uintptr_t)src;
  if ( ok )
  {
    MemCopy_12779E(
      (_BYTE *)(v1 + ((uint8_t*)ships_197F9C)),
      src,
      0x63u);
    v4 = ((uint8_t*)ships_197F9C);
    *(_BYTE *)(v1 + ((uint8_t*)ships_197F9C) + 100) = 4;
    v5 = word_18001E[18 * *(uint8_t *)(v1 + v4 + 16)];
    if ( g_orion150 )   /* 1.50 B2296: call sub_1E05D8 */
      v6 = Hook150_1E05D8(
             (int)(v5 - (__CFSHL__(HIDWORD(v5), 2) + 4 * HIDWORD(v5))) >> 2,
             (int16_t)sub_6B577((int8_t)colonies_192B18[curColony_19F7A8].owner, (int)(intptr_t)src),
             v8);
    else if ( (int)(v5 - (__CFSHL__(HIDWORD(v5), 2) + 4 * HIDWORD(v5))) >> 2 >= 2
                                                                         * ((int16_t)sub_6B577(
                                                                                       (int8_t)colonies_192B18[curColony_19F7A8].owner,
                                                                                       3753
                                                                                     * (int8_t)colonies_192B18[curColony_19F7A8].owner
                                                                                     + (uint8_t*)players_197F98
                                                                                     + 1301)
                                                                          - v8) )
    {
      v7 = word_18001E[18 * *(uint8_t *)(v1 + ((uint8_t*)ships_197F9C) + 16)];
      v6 = (int)(v7 - (__CFSHL__(HIDWORD(v7), 2) + 4 * HIDWORD(v7))) >> 2;
    }
    else
    {
      v6 = 2
         * ((int16_t)sub_6B577(
                       (int8_t)colonies_192B18[curColony_19F7A8].owner,
                       (uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner + 1301)
          - v8);
    }
    ships_197F9C[v0].design.cost = v6;
  }
  else
  {
    v2 = GetEString_CDF5C(393);
    sub_C5B5F(v2);
    DeactivateAutoFunction_119281();
    v3 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
    sub_B3E75(v3);
    redrawBackground_182ACA = 1;
  }
  Hook150_1E1019();   /* 1.50 B2303: call sub_1E1019 */
  UpdateStarDisplayOwners_8A4C4();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFDE3 je epilog funkce */
}
// B3E75: using guessed type int sub_B3E75(_DWORD);
// 18001E: using guessed type int16_t word_18001E[];
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199EF1: using guessed type char byte_199EF1;
// 19DEA8: using guessed type int16_t word_19DEA8;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B230D) --------------------------------------------------------
void sub_B230D_131( int a1, int a2)
{
  int16_t v2; // bx
  int16_t v3; // si
  int16_t v4; // cx
  int v5; // eax
  int16_t v6; // di
  _BOOL2 v7; // si
  int16_t v8; // cx
  int v9; // eax
  int16_t v10; // bx
  int v11; // eax
  int16_t v12; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = word_1828AC[a1];
  v12 = word_1828AE[a1];
  if ( word_1828AC[a2] == -10 )
    --a2;
  if ( v3 == -10 )
  {
    v2 = a1 - 1;
    v3 = word_1828AC[(int16_t)(a1 - 1)];
    v12 = word_1828AE[(int16_t)(a1 - 1)];
  }
  v4 = 5;
  ShiftBuildListItems_B2150(v2);
  while ( v4 >= a2 )
  {
    v5 = v4;
    v6 = word_1828AC[v4--];
    word_1828AE[v5] = v6;
  }
  word_1828AC[a2] = v3;
  if ( v12 == -10 )
  {
    v7 = a2 <= v2;
    v8 = 5;
    ShiftBuildListItems_B2150(v2 + v7);
    while ( 1 )
    {
      v11 = v7 + a2;
      if ( v8 < v11 )
        break;
      v9 = v8;
      v10 = word_1828AC[v8--];
      word_1828AE[v9] = v10;
    }
    word_1828AC[v11] = v12;
  }
  if ( byte_1827BF != 2 )
    word_1828AA[0] = -1;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFC1F je epilog funkce */
}
// 1827BF: using guessed type char byte_1827BF;
// 1828AA: using guessed type int16_t word_1828AA;
// 1828AC: using guessed type int16_t word_1828AC[];
// 1828AE: using guessed type int16_t word_1828AE[5];


//----- (000B23FA) --------------------------------------------------------
int sub_B23FA( int a1, int a2, int a3)
{
  int16_t i; // bx
  int v5; // edx
  int result; // eax
  int v7; // edx
  int v8; // eax
  int v9; // edx
  int v10; // edx
  int v11; // eax

  for ( i = 0; i < 7; ++i )
  {
    if ( a1 )
    {
      v5 = i;
      LOWORD(v5) = (uint16_t)colonies_192B18[curColony_19F7A8].buildQueue[i];
      result = (int16_t)v5;
      if ( (int16_t)v5 <= -100 )
      {
        result = (int16_t)sub_B1D57(v5);
        if ( (int16_t)result == -1 )
        {
          a3 = -(v5 + 100);
          v7 = 129 * (int16_t)a3;
          v8 = *(int16_t *)(v7 + ((uint8_t*)ships_197F9C) + 116);
          if ( v8 != -1 )
          {
            UnassignLeader_944A3(v8, a2);
            *(_WORD *)(v7 + ((uint8_t*)ships_197F9C) + 116) = -1;
          }
          result = 129 * (int16_t)a3;
          v9 = ((uint8_t*)ships_197F9C);
LABEL_13:
          *(_BYTE *)(v9 + result + 100) = 5;
          *(_WORD *)(v9 + result + 101) = -1;
          continue;
        }
      }
    }
    else
    {
      result = i;
      LOWORD(a3) = word_1828AC[i];
      if ( (int16_t)a3 <= -100 )
      {
        result = (int16_t)FindBuildQueueItem_B1C5D(curColony_19F7A8, a3);
        if ( (int16_t)result == -1 )
        {
          v10 = -(a3 + 100);
          a3 = 129 * (int16_t)v10;
          v11 = *(int16_t *)(a3 + ((uint8_t*)ships_197F9C) + 116);
          if ( v11 != -1 )
          {
            UnassignLeader_944A3(v11, a2);
            *(_WORD *)(a3 + ((uint8_t*)ships_197F9C) + 116) = -1;
          }
          v9 = 129 * (int16_t)v10;
          result = ((uint8_t*)ships_197F9C);
          goto LABEL_13;
        }
      }
    }
  }
  return result;
}
// 1828AC: using guessed type int16_t word_1828AC[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F9C: using guessed type int ships_197F9C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B2501) --------------------------------------------------------
int16_t sub_B2501(int a1, int a2)
{
  int v2; // edx
  int v3; // eax
  int v4; // ebx
  int16_t result; // ax

  sub_B23FA(1, a1, a2);
  v2 = 0;
  do
  {
    v3 = (int16_t)v2;
    v4 = v3 * 2 + 361 * curColony_19F7A8 + (uint8_t*)colonies_192B18;
    result = word_1828AC[v3];
    ++v2;
    *(_WORD *)(v4 + 277) = result;
  }
  while ( (int16_t)v2 < 7 );
  return result;
}
// 1828AC: using guessed type int16_t word_1828AC[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B2542) --------------------------------------------------------
void HandleBuildListClick_B2542_131(int16_t *a1, int16_t *a2, int a3)
{
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // bx
  int16_t i; // dx
  int v9; // eax
  char *v10; // eax
  int16_t v11; // ax
  int16_t j; // dx
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int16_t v18; // ax
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int16_t v22; // ax
  int16_t v23; // bx
  int v24; // eax
  int16_t v25; // ax
  _BYTE *v26; // edx
  int v27; // eax
  int v28; // eax
  int v29; // eax
  int v30; // eax
  int16_t v31; // ax
  int16_t v32; // dx
  int16_t v33; // ax
  int v34; // eax
  int v35; // eax
  int16_t m; // bx
  int v37; // eax
  int16_t v38; // dx
  int16_t n; // ax
  char v40; // al
  int v41; // eax
  int v42; // eax
  int v43; // eax
  int v44; // eax
  int v45; // eax
  int16_t ii; // bx
  int v47; // eax
  int16_t v48; // dx
  int16_t v49; // ax
  int16_t v50; // ax
  int v51; // eax
  int v52; // eax
  int v53; // edx
  int16_t v54; // ax
  int16_t jj; // bx
  int v56; // edx
  int16_t v57; // ax
  int v58; // edx
  int v59; // edx
  int v61; // eax
  int v62; // eax
  int v63; // eax
  _BYTE *v64; // [esp-8h] [ebp-214h]
  _BYTE *v65; // [esp-4h] [ebp-210h]
  _BYTE v66[500]; // [esp+0h] [ebp-20Ch] BYREF
  int v67; // [esp+1F4h] [ebp-18h]
  int v68; // [esp+1F8h] [ebp-14h]
  int v69; // [esp+1FCh] [ebp-10h]
  int v70; // [esp+200h] [ebp-Ch]
  int k; // [esp+204h] [ebp-8h]
  char v72; // [esp+208h] [ebp-4h]

  v72 = 0;
  v5 = *a2;
  word_19DEAA = -1;
  word_1828BE = v5;
  if ( byte_1827BD || byte_1827BE )
  {
    byte_1827BD = 0;
    byte_1827BE = 0;
    byte_1827BF = 0;
    ResetMouseCursor_C0AF4();
    if ( g_orion150 )   /* 1.50 B2598, 0B25A1: nop, sub_1E1062 */
    {
      if ( byte_199EF1 && word_199838 )
        QueueShipRefit_B2190();
      else
        Hook150_1E1062();
      *Hook150_Ecode(0x1E0F83) = 0;
      byte_199EF1 = 0;
      goto LABEL_7;
    }
    if ( word_199838 )
    {
      if ( !byte_199EF1 )
        goto LABEL_7;
      QueueShipRefit_B2190();
    }
    byte_199EF1 = 0;
  }
LABEL_7:
  v6 = *a1;
  if ( *a1 == word_19DE96 )
  {
    byte_1827BF = 0;
    ResetMouseCursor_C0AF4();
    colonies_192B18[curColony_19F7A8].autobuild = word_19DEAC;
    while ( 1 )
    {
      if ( !Hook150_1E1EFC() )   /* 1.50 0B25E9 */
        goto LABEL_30;
      v7 = 0;
      for ( i = 0; ; ++i )
      {
        if ( i >= 7 )
          goto LABEL_18;
        v9 = word_1828AC[i];
        if ( v9 == -3 || v9 == -2 || v9 == -10 )
        {
          if ( sub_B09CE() )
            break;
        }
      }
      v7 = word_1828AC[i];
LABEL_18:
      a3 = v7;
      v65 = GetBuildItemName_B2FFA(v7);
      v64 = GetBuildItemName_B2FFA(v7);
      v10 = (char *)GetEString_CDF5C(59);
      sprintf(v66, v10, v64, v65);
      if ( !byte_199BE6 )
      {
        v11 = ConfirmDialog_77658((int)v66);   /* wave 182: YES/NO answer was dropped */
        if ( !v11 )
          break;
      }
      for ( j = 0; j < 7; ++j )
      {
        v13 = word_1828AC[j];
        if ( v13 == -3 || v13 == -2 || v13 == -10 )
        {
          if ( sub_B09CE() )
            ShiftBuildListItems_B2150(j);
        }
      }
      DeactivateAutoFunction_119281();
      v15 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
      sub_B3E75(v15);
      redrawBackground_182ACA = 1;
    }
    DeactivateAutoFunction_119281();
    v14 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
    sub_B3E75(v14);
    redrawBackground_182ACA = 1;
LABEL_30:
    sub_B2501(a3, (int)a2);
    goto LABEL_79;
  }
  if ( v6 == word_19DE90 || v6 == word_19DE92 )
  {
    if ( !byte_1827BF && word_1828AA[0] == -1 )
    {
      for ( k = 0; (int16_t)k < 7 && !v72; ++k )
      {
        v16 = word_1828AC[(int16_t)k];
        if ( v16 <= -100
          && !WordArrayContains_C5A84(v16, (uint8_t*)colonies_192B18 + 361 * curColony_19F7A8 + 277, 0xEu)
          && *(_BYTE *)(((uint8_t*)ships_197F9C) - 129 * (word_1828AC[(int16_t)k] + 100) + 100) == 4 )
        {
          v17 = GetEString_CDF5C(476);
          v18 = ConfirmDialog_77658(v17);   /* wave 182: YES/NO answer was dropped */
          if ( !v18 )
          {
            *a1 = 0;
            goto LABEL_156;
          }
          DeactivateAutoFunction_119281();
          v72 = 1;
          v19 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
          sub_B3E75(v19);
          redrawBackground_182ACA = 1;
        }
      }
      a3 = 0;
      do
      {
        v20 = word_1828AC[(int16_t)a3];
        if ( v20 <= -100 )
          WordArrayContains_C5A84(v20, (uint8_t*)colonies_192B18 + 361 * curColony_19F7A8 + 277, 0xEu);
        ++a3;
      }
      while ( (int16_t)a3 < 7 );
      sub_B23FA(0, a3, (int)a2);
    }
    else
    {
      byte_1827BF = 0;
      ResetMouseCursor_C0AF4();
      word_1828AA[0] = -1;
      *a1 = 0;
      ResetMouseCursor_C0AF4();
    }
    goto LABEL_79;
  }
  if ( v6 == word_19DE9A )
  {
    SetMouseList_123E6C((int)unk_1827A1, 1);
    byte_1827BF = 1;
  }
  else
  {
    if ( v6 != word_19DE9C )
    {
      if ( v6 == word_19DE98 )
      {
        v21 = (uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner;
        if ( *(_BYTE *)(v21 + 218) == 3 && *(_BYTE *)(v21 + (g_orion150 ? 251 : 219)) == 3 )   /* 1.50 B28D5: +0FBh */
        {
          byte_1827BF = 0;
          ResetMouseCursor_C0AF4();
          v22 = ChooseRefitShip_C187B((int16_t *)a3);
          a3 = v22;
          v23 = v22;
          if ( v22 != -1 )
          {
            DeactivateAutoFunction_119281();
            v24 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
            sub_B3E75(v24);
            redrawBackground_182ACA = 1;
            v25 = ChooseCustomRefitShip_C20AF(a3, (int16_t *)a3);
            if ( v25 == -3 )
            {
              byte_199EF1 = 1;
              byte_1827BE = 1;
              word_199838 = 1;
              word_19DEA8 = v23;
            }
            else if ( v25 == -2 )
            {
              v26 = (_BYTE *)(((uint8_t*)ships_197F9C) + 129 * a3);
              v27 = 3753 * (int8_t)colonies_192B18[curColony_19F7A8].owner;
              a3 = (uint8_t*)players_197F98;
              word_19DEA8 = v23;
              byte_199EF1 = 1;
              Hook150_1E10DC((_BYTE *)((uint8_t*)players_197F98 + v27 + 1301), v26, 0x63u);   /* 1.50 0B2998 */
              byte_1827BD = 1;
              word_199838 = 5;
            }
          }
          DeactivateAutoFunction_119281();
        }
        else
        {
          v29 = GetEString_CDF5C(580);
          sub_C5B5F(v29);
          DeactivateAutoFunction_119281();
        }
        v28 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
        sub_B3E75(v28);
      }
      else
      {
        if ( v6 == word_19DE94 )
          goto LABEL_79;
        if ( v6 == word_19DEA4 )
        {
          sub_B2501(a3, (int)a2);
          BuyProduction_BFC0B(curColony_19F7A8);
          DeactivateAutoFunction_119281();
          v30 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
          sub_B3E75(v30);
          redrawBackground_182ACA = 1;
          sub_119441();
          if ( g_orion150 )   /* 1.50 0B2A32: sub_1E2591 */
            word_1828AA[0] = -1;
          sub_117174(3);
          goto LABEL_79;
        }
        if ( v6 == word_19DEA0 )
        {
          v31 = sub_C01FC((int16_t)curColony_19F7A8, 0);
          byte_1827BF = 0;
          v32 = v31;
          ResetMouseCursor_C0AF4();
          a3 = (uint8_t*)colonies_192B18;
          colonies_192B18[curColony_19F7A8].autobuild = word_19DEAC;
          sub_B2501(a3, (int)a2);
          if ( v32 != curColony_19F7A8 )
            sub_C0257(v32, a3);
        }
        else if ( v6 == word_19DEA2 )
        {
          v33 = sub_C01FC((int16_t)curColony_19F7A8, 1);
          if ( v33 != curColony_19F7A8 )
            sub_C0257(v33, a3);
          byte_1827BF = 0;
          ResetMouseCursor_C0AF4();
          colonies_192B18[curColony_19F7A8].autobuild = word_19DEAC;
          sub_B2501(a3, (int)a2);
        }
        else
        {
          if ( v6 != word_19DE9E )
            goto LABEL_79;
          byte_182ACB = byte_182ACB == 0;
          v34 = GetEString_CDF5C(218);
          sub_C5B5F(v34);
          DeactivateAutoFunction_119281();
          v35 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
          sub_B3E75(v35);
        }
      }
      redrawBackground_182ACA = 1;
      goto LABEL_79;
    }
    byte_1827BF = 2;
    SetMouseList_123E6C((int)unk_182795, 1);
  }
LABEL_79:
  if ( byte_1827BF != 1 )
  {
    for ( m = 0; m < word_18283A; ++m )
    {
      if ( *a2 == word_19DDB4[m] )
        word_19DEAA = word_1827CE[m];
      v37 = 2 * m;
      if ( *a1 == *(int16_t *)((char *)word_19DDB4 + v37) )
      {
        LOWORD(v37) = word_1827CE[m];
        v70 = v37;
        v68 = v37;
        v38 = v37;
        for ( n = 0; ; ++n )
        {
          if ( n >= 7 )
          {
            v40 = 0;
            goto LABEL_90;
          }
          a3 = n;
          if ( v38 == word_1828AC[n] )
            break;
        }
        v40 = 1;
LABEL_90:
        if ( v40 )
        {
          v43 = sub_B1D57(v70);
          v69 = v43;
          v67 = 361 * curColony_19F7A8;
          if ( colonies_192B18[curColony_19F7A8].boughtProgress && !(_WORD)v43 )
          {
LABEL_95:
            v44 = GetEString_CDF5C(570);
            sub_C5B5F(v44);
            DeactivateAutoFunction_119281();
            v45 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
            sub_B3E75(v45);
            redrawBackground_182ACA = 1;
            word_1828AA[0] = -1;
LABEL_96:
            ResetMouseCursor_C0AF4();
            goto LABEL_156;
          }
          RemoveRefitFromQueue_B1E77(v69);
          if ( word_1828AA[0] >= 49 && word_1828AA[0] - 49 == (_WORD)v69 )
            word_1828AA[0] = -1;
        }
        else if ( !AddToBuildQueue_B1715(v70) )
        {
          v41 = GetEString_CDF5C(392);
          sub_C5B5F(v41);
          DeactivateAutoFunction_119281();
          v42 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
          sub_B3E75(v42);
          redrawBackground_182ACA = 1;
        }
      }
    }
  }
  for ( ii = 0; ; ++ii )
  {
    if ( ii >= word_1828A8 )
    {
      for ( jj = 0; jj < 7; ++jj )
      {
        if ( *a2 == word_1827C0[jj] )
          word_19DEAA = word_1828AC[jj];
        if ( *a1 == word_1827C0[jj] )
        {
          v56 = 361 * curColony_19F7A8;
          if ( word_1828AA[0] == -1 )
          {
            /* wave 183: B2F2D cmp word [colony+12Ch], 0 / test bx, bx (sub_169020 + v60 was an IDA artifact) */
            if ( *(_WORD *)(v56 + (uint8_t*)colonies_192B18 + 300)
              && (!jj || g_orion150 && jj == 1 && word_1828AE[0] == -10) )   /* 1.50 B2F2D..B2F41: call sub_169020 (cave) */
            {
              v61 = GetEString_CDF5C(570);
              sub_C5B5F(v61);
              DeactivateAutoFunction_119281();
              v62 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
              sub_B3E75(v62);
              redrawBackground_182ACA = 1;
              goto LABEL_156;
            }
            word_1828AA[0] = jj + 49   /* 1.50 0B2F76: sub_1E2571 */
                           - (g_orion150 && jj && word_1828AC[jj] == -10 ? 1 : 0);
          }
          else
          {
            v57 = word_1828AA[0] - 49;
            if ( *(_WORD *)(v56 + (uint8_t*)colonies_192B18 + 300)
              && (!jj || word_1828AA[0] == 49 || g_orion150 && jj != 1 && word_1828AC[jj] == -10) )   /* 1.50 0B2E7D: sub_1E2546 */
              goto LABEL_95;
            if ( v57 == jj
              || (word_1828AC[v57] == -10 && word_1828AA[0] != 49 && (a3 = jj, v57 - 1 == jj)
               || (a3 = word_1828AE[v57], a3 == -10) && (v58 = v57 + 1, v58 < 7) && (a3 = jj, v58 == jj)
                ? (v59 = 0)
                : (v59 = 1),
                  !v59) )
            {
              a3 = (uint8_t*)colonies_192B18 + 361 * curColony_19F7A8;
              if ( *(_WORD *)(a3 + 300) && !jj && word_1828AA[0] == 49 )
                goto LABEL_95;
              RemoveRefitFromQueue_B1E77(jj);
              word_1828AA[0] = -1;
            }
            else
            {
              sub_B230D(v57, jj);
              sub_B20BD();
            }
            ResetMouseCursor_C0AF4();
          }
          if ( byte_1827BF )
          {
            byte_1827BF = 0;
            ResetMouseCursor_C0AF4();
            word_1828AA[0] = -1;
            *a1 = 0;
            ResetMouseCursor_C0AF4();
          }
        }
      }
      if ( word_19994C )
      {
        DeactivateAutoFunction_119281();
        v63 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
        sub_B3E75(v63);
        redrawBackground_182ACA = 1;
        word_19994C = 0;
      }
      UpdateColony_E2A70(curColony_19F7A8, a3);
LABEL_156:
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFC1F je epilog funkce */
    }
    if ( *a2 == word_19DE20[ii] && word_18283C[ii] != -9 )
      word_19DEAA = word_18283C[ii];
    if ( *a1 == word_19DE20[ii] )
    {
      v47 = word_18283C[ii];
      if ( v47 != -9 )
      {
        if ( v47 == 11 )
        {
          if ( !g_orion150 )   /* 1.50 B2D21..B2D25: nop */
            sub_AFF9E();
          redrawBackground_182ACA = 1;
        }
        if ( word_18283C[ii] == 11 )
        {
          v48 = sub_AFE6E(planets_1930D4[colonies_192B18[curColony_19F7A8].planet].star);
          v49 = sub_AFDE9(11);
          if ( v48 <= v49 )
          {
            v50 = 562;
LABEL_113:
            v51 = GetEString_CDF5C(v50);
            sub_C5B5F(v51);
            DeactivateAutoFunction_119281();
            v52 = AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
            sub_B3E75(v52);
            redrawBackground_182ACA = 1;
            continue;
          }
        }
        if ( byte_1827BF == 1 )
        {
          v53 = word_18283C[ii];
          if ( v53 > -100 && v53 <= -50 )
          {
            v54 = word_18283C[ii];
            byte_1827BD = 1;
            word_199838 = -(int16_t)(v54 + 50);
            goto LABEL_96;
          }
        }
        else if ( !AddToBuildQueue_B1715(word_18283C[ii]) )
        {
          v50 = 392;
          goto LABEL_113;
        }
      }
    }
  }
}
// B3E75: using guessed type int sub_B3E75(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1827BD: using guessed type char byte_1827BD;
// 1827BE: using guessed type char byte_1827BE;
// 1827BF: using guessed type char byte_1827BF;
// 1827C0: using guessed type int16_t word_1827C0[6];
// 1827CE: using guessed type int16_t word_1827CE[];
// 18283A: using guessed type int16_t word_18283A;
// 18283C: using guessed type int16_t word_18283C[54];
// 1828A8: using guessed type int16_t word_1828A8;
// 1828AA: using guessed type int16_t word_1828AA[];
// 1828AC: using guessed type int16_t word_1828AC[];
// 1828AE: using guessed type int16_t word_1828AE[5];
// 1828BE: using guessed type int16_t word_1828BE;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACB: using guessed type char byte_182ACB;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199838: using guessed type int16_t word_199838;
// 19994C: using guessed type int16_t word_19994C;
// 199BE6: using guessed type char byte_199BE6;
// 199EF1: using guessed type char byte_199EF1;
// 19DDB4: using guessed type int16_t word_19DDB4[54];
// 19DE20: using guessed type int16_t word_19DE20[54];
// 19DE90: using guessed type int16_t word_19DE90;
// 19DE92: using guessed type int16_t word_19DE92;
// 19DE94: using guessed type int16_t word_19DE94;
// 19DE96: using guessed type int16_t word_19DE96;
// 19DE98: using guessed type int16_t word_19DE98;
// 19DE9A: using guessed type int16_t word_19DE9A;
// 19DE9C: using guessed type int16_t word_19DE9C;
// 19DE9E: using guessed type int16_t word_19DE9E;
// 19DEA0: using guessed type int16_t word_19DEA0;
// 19DEA2: using guessed type int16_t word_19DEA2;
// 19DEA4: using guessed type int16_t word_19DEA4;
// 19DEA8: using guessed type int16_t word_19DEA8;
// 19DEAA: using guessed type int16_t word_19DEAA;
// 19DEAC: using guessed type int16_t word_19DEAC;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B2FFA) --------------------------------------------------------
_BYTE *GetBuildItemName_B2FFA( int a1)
{
  _BYTE *result; // eax
  char *v2; // eax
  int v3; // [esp-Ch] [ebp-Ch]
  _BYTE *v4; // [esp-8h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 > 0 && a1 < 49 )
    return (_BYTE *)GetTechName_BB40D(a1);   /* vlna 89d: uz je to skutecny ukazatel */
  if ( a1 > -100 )
    return (_BYTE *)GetSpecialBuildItemName_AFC6D(a1);
  result = (_BYTE *)(((uint8_t*)ships_197F9C) - 129 * (a1 + 100));
  if ( result[100] == 4 )
  {
    word_1828BC = -1;
    v4 = result;
    word_1828BA = -1;
    v3 = GetSpecialBuildItemName_AFC6D(-8);
    v2 = (char *)GetEString_CDF5C(45);
    sprintf(&unk_19DA6C, v2, (char *)(intptr_t)v3, v4);
    return &unk_19DA6C;
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1828BA: using guessed type int16_t word_1828BA;
// 1828BC: using guessed type int16_t word_1828BC;
// 197F9C: using guessed type int ships_197F9C;


//----- (000B306F) --------------------------------------------------------
void sub_B306F()
{
  int16_t v0; // di
  int16_t v1; // si
  int16_t v2; // ax
  char *v3; // eax
  int64_t v4; // rax
  _BYTE *v5; // ebx
  _BYTE *v6; // [esp-4h] [ebp-1F8h]
  _BYTE v7[500]; // [esp+0h] [ebp-1F4h] BYREF

  v0 = 335;
  v1 = 0;
  while ( 1 )
  {
    if ( word_1828AA[0] < 49 )
      v2 = -1;
    else
      v2 = word_1828AA[0] - 49;
    if ( (v1 == v2 && word_19DEAA == word_1828AC[v2]
       || v1 == v2
       && (v2 < 6 && word_19DEAA == word_1828AE[v2] && word_1828AE[v2] == -10
        || v1 && word_19DEAA == word_1828AA[v2] && word_1828AC[v1] == -10)
       || v1
       && word_1828AC[v1] == -10
       && (word_19DEAA == word_1828AC[v1] || word_19DEAA == word_1828AA[v1])
       && (v2 == v1 - 1 || v1 == v2)
       || v1 < 6
       && word_1828AE[v1] == -10
       && (word_19DEAA == word_1828AC[v1] || word_19DEAA == word_1828AE[v1])
       && (v2 == v1 + 1 || v1 == v2))
      && word_1828BE >= word_1827C0[0]
      && word_1828BE <= word_1827CC
      && word_1828AC[v1] != -1 )
    {
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      v6 = GetBuildItemName_B2FFA(word_1828AC[v1]);
      v3 = (char *)GetEString_CDF5C(257);
      v4 = sprintf(v7, v3, v6);
      v5 = v7;
    }
    else
    {
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      v5 = GetBuildItemName_B2FFA(word_1828AC[v1]);
      WORD2(v4) = v0;
    }
    PrintShrinkToFitCentered_102F4F(332, v0, (int)v5, 251);   /* edx = the row in both branches */
    ++v1;
    v0 += 20;
    if ( v1 >= 7 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFDE3 je epilog funkce */
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1827C0: using guessed type int16_t word_1827C0;
// 1827CC: using guessed type int16_t word_1827CC;
// 1828AA: using guessed type int16_t word_1828AA[];
// 1828AC: using guessed type int16_t word_1828AC[];
// 1828AE: using guessed type int16_t word_1828AE[5];
// 1828BE: using guessed type int16_t word_1828BE;
// 19DEAA: using guessed type int16_t word_19DEAA;


//----- (000B325A) --------------------------------------------------------
void sub_B325A()
{
  int v0; // edi
  int v1; // esi
  int16_t v2; // cx
  _BYTE *v3; // eax
  int16_t v4; // dx
  int16_t v5; // dx
  int v6; // eax
  int v7; // [esp+0h] [ebp-4h]

  v0 = 329;
  v7 = 350;
  v1 = 0;
  do
  {
    v2 = v7;
    v3 = (_BYTE *)GetEString_CDF5C(12);
    v4 = v0;
    v7 += 20;
    v0 += 20;
    v5 = AddHiddenField_11438B(207, v4, 458, v2, v3, 41);
    v6 = (int16_t)v1++;
    word_1827C0[v6] = v5;
  }
  while ( (int16_t)v1 < 7 );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAFDE3 je epilog funkce */
}
// 1827C0: using guessed type int16_t word_1827C0[6];


//----- (000B32B4) --------------------------------------------------------
int sub_B32B4(int16_t *a1)
{
  return FlicDrawCentered_C5CFF(244, 56, a1);
}


//----- (000B32CA) --------------------------------------------------------
int sub_B32CA(int a1)
{
  return PrintCentered_1210FD(244, 56, a1);
}


//----- (000B3328) --------------------------------------------------------
void DrawBuildItemInfo_B3328()
{
  int16_t v0; // cx
  int16_t v1; // si
  _BYTE *v2; // eax
  int16_t v3; // dx
  int v4; // eax
  int16_t v5; // cx
  int16_t v6; // si
  _BYTE *v7; // eax
  int16_t v8; // dx
  _BYTE *v9; // eax
  int16_t v10; // dx
  char *v11; // eax
  int16_t v12; // dx
  _BYTE *v13; // eax
  _BYTE *v14; // eax
  int16_t v15; // dx
  int16_t *v16; // ebx
  _BYTE *v17; // eax
  int16_t *v18; // eax
  int v19; // eax
  int16_t v20; // dx
  _BYTE *v21; // ebx
  int16_t v22; // dx
  char *v23; // eax
  int16_t v24; // dx
  int v25; // eax
  int v26; // eax
  _BYTE *v27; // eax
  _BYTE *v28; // eax
  int16_t v29; // dx
  int16_t v30; // bx
  _BYTE *v31; // eax
  int16_t v32; // dx
  _BYTE *v33; // eax
  int16_t v34; // dx
  _BYTE *v35; // eax
  int16_t v36; // dx
  char *v37; // eax
  int v38; // [esp-8h] [ebp-200h]
  int v39; // [esp-8h] [ebp-200h]
  int v40; // [esp-4h] [ebp-1FCh]
  int v41; // [esp-4h] [ebp-1FCh]
  int v42; // [esp+0h] [ebp-1F8h] BYREF
  int v43; // [esp+4h] [ebp-1F4h]
  int v44; // [esp+8h] [ebp-1F0h]
  int v45; // [esp+Ch] [ebp-1ECh]
  int v46; // [esp+10h] [ebp-1E8h]
  int v47; // [esp+14h] [ebp-1E4h]
  int v48; // [esp+18h] [ebp-1E0h]
  int v49; // [esp+1Ch] [ebp-1DCh]
  int v50; // [esp+20h] [ebp-1D8h]
  int v51; // [esp+24h] [ebp-1D4h]
  int v52; // [esp+28h] [ebp-1D0h]
  int v53; // [esp+2Ch] [ebp-1CCh]
  int v54; // [esp+30h] [ebp-1C8h]
  int v55; // [esp+34h] [ebp-1C4h]
  int v56; // [esp+38h] [ebp-1C0h]
  int v57; // [esp+3Ch] [ebp-1BCh]
  int v58; // [esp+40h] [ebp-1B8h]
  int v59; // [esp+44h] [ebp-1B4h]
  int v60; // [esp+48h] [ebp-1B0h]
  int v61; // [esp+4Ch] [ebp-1ACh]
  int v62; // [esp+50h] [ebp-1A8h]
  int v63; // [esp+54h] [ebp-1A4h]
  int v64; // [esp+58h] [ebp-1A0h]
  int v65; // [esp+5Ch] [ebp-19Ch]
  int v66; // [esp+60h] [ebp-198h]
  int v67; // [esp+64h] [ebp-194h]
  int v68; // [esp+68h] [ebp-190h]
  int v69; // [esp+6Ch] [ebp-18Ch]
  int v70; // [esp+1F4h] [ebp-4h] BYREF

  v70 = 0;
  if ( word_19DEAA == -1 )
    v0 = word_1828AC[0];
  else
    v0 = word_19DEAA;
  switch ( v0 )
  {
    case -17:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v28 = GetBuildItemName_B2FFA(v0);
      v29 = 13 * v70++ + 21;
      PrintShrinkToFit_102F10(306, v29, (int)v28, 156);
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      PrintBuildItemCosts_B3B56(curColony_19F7A8, v0, &v70);
      sub_AFB0D(209, 119, 248, 109);   /* wave 182: text id = ecx */
      v30 = 46;
      goto LABEL_17;
    case -16:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v27 = GetBuildItemName_B2FFA(v0);
      PrintShrinkToFit_102F10(306, 13 * v70 + 21, (int)v27, 156);
      v70 += 2;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      v26 = -55;
      goto LABEL_14;
    case -15:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v33 = GetBuildItemName_B2FFA(v0);
      v34 = 13 * v70++ + 21;
      Print_1212B3(306, v34, (int)v33);
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      PrintBuildItemCosts_B3B56(curColony_19F7A8, v0, &v70);
      sub_AFB0D(209, 119, 248, 69);   /* wave 182: text id = ecx */
      v30 = 48;
      goto LABEL_17;
    case -13:
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      v26 = -54;
      goto LABEL_14;
    case -12:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v31 = GetBuildItemName_B2FFA(v0);
      v32 = 13 * v70++ + 21;
      PrintShrinkToFit_102F10(306, v32, (int)v31, 156);
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      PrintBuildItemCosts_B3B56(curColony_19F7A8, v0, &v70);
      sub_AFB0D(209, 119, 248, 41);   /* wave 182: text id = ecx */
      v30 = 45;
LABEL_17:
      sub_BABA4(244, 56, v30);
      break;
    case -11:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v35 = GetBuildItemName_B2FFA(v0);
      v36 = 13 * v70++ + 21;
      Print_1212B3(306, v36, (int)v35);
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      PrintBuildItemCosts_B3B56(curColony_19F7A8, v0, &v70);
      sub_BABA4(244, 56, 47);
      goto LABEL_10;
    case -10:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v9 = GetBuildItemName_B2FFA(v0);
      v10 = 13 * v70++ + 21;
      PrintShrinkToFit_102F10(306, v10, (int)v9, 156);
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      v40 = GetEString_CDF5C(490);
      v38 = GetEString_CDF5C(243);
      v11 = (char *)GetEString_CDF5C(84);
      v42 = 0;
      if ( !g_orion150 )   /* 1.50 B34DA: nop, the text stays unset */
        sprintf(&v42, v11, (char *)(intptr_t)v38, (char *)(intptr_t)v40);
      v12 = 13 * v70++ + 21;
      Print_1212B3(306, v12, (int)&v42);
      v13 = GetBuildItemName_B2FFA(v0);
      PrintCentered_1210FD(244, 56, (int)v13);
      break;
    case -8:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v19 = GetEString_CDF5C(445);
      v20 = 13 * v70++ + 21;
      Print_1212B3(306, v20, v19);
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      v21 = GetBuildItemName_B2FFA(v0);
      v22 = 13 * v70++ + 21;
      Print_1212B3(306, v22, (int)v21);
      v41 = GetEString_CDF5C(490);
      v39 = GetEString_CDF5C(243);
      v23 = (char *)GetEString_CDF5C(84);
      sprintf(&v42, v23, (char *)(intptr_t)v39, (char *)(intptr_t)v41);
      v24 = 13 * v70++ + 21;
      Print_1212B3(306, v24, (int)&v42);
      SetFontStyleShadow_120CCB(5, (int)&unk_1827AD);
      v25 = GetEString_CDF5C(125);
      PrintCentered_1210FD(244, 56, v25);
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      break;
    case -7:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v17 = GetBuildItemName_B2FFA(v0);
      Hook150_1E4561(306, 13 * v70 + 21, (int)v17);   /* 1.50 0B3731 */
      v70 += 2;
      PrintBuildItemCosts_B3B56(curColony_19F7A8, v0, &v70);
      sub_AFB0D(209, 119, 248, 166);   /* wave 182: text id = ecx */
      v18 = (int16_t *)(intptr_t)sub_BB382(players_197F98[currentPlayer_19999C].picture);   /* wave 182 */
      FlicDrawCentered_C5CFF(244, 56, v18);
      break;
    case -6:
    case -5:
    case -4:
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v14 = GetBuildItemName_B2FFA(v0);
      v15 = 13 * v70++ + 21;
      PrintShrinkToFit_102F10(306, v15, (int)v14, 156);
      ++v70;
      SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
      PrintBuildItemCosts_B3B56(curColony_19F7A8, v0, &v70);
      v16 = (int16_t *)GetColonistPicture_BB54D(0, 4u, players_197F98[currentPlayer_19999C].picture);
      FlicDrawCentered_C5CFF(244, 56, v16);
LABEL_10:
      sub_AFB0D(209, 119, 248, v0 == -11 ? 189 : v0 == -6 ? 7 : v0 == -5 ? 8 : 6);   /* wave 182: text id = ecx */
      break;
    case -3:
      v6 = v0;
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v7 = GetBuildItemName_B2FFA(v0);
      v8 = 13 * v70++ + 21;
      PrintShrinkToFit_102F10(306, v8, (int)v7, 156);
      ++v70;
      v5 = 13;
      if ( !g_orion150 )   /* 1.50 B344B: nop */
        PrintBuildItemCosts_B3B56(curColony_19F7A8, v6, &v70);
      sub_B0A9C(14);
      goto LABEL_6;
    case -2:
      v1 = v0;
      SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
      v2 = GetBuildItemName_B2FFA(v0);
      v3 = 13 * v70++ + 21;
      PrintShrinkToFit_102F10(306, v3, (int)v2, 156);
      ++v70;
      v4 = sub_BBC46(3, 1, 0);
      FlicDraw_12A478(235, 54, v4);
      v5 = 12;
      if ( !g_orion150 )   /* 1.50 B33DF: nop */
        PrintBuildItemCosts_B3B56(curColony_19F7A8, v1, &v70);
LABEL_6:
      sub_AFA5C(209, 119, 248, v5);
      break;
    case -1:
    case 0:
      break;
    default:
      if ( v0 <= 0 || v0 >= 49 )
      {
        v26 = v0;
        if ( v0 > -100 )
        {
          if ( v0 <= -50 )
          {
LABEL_14:
            sub_B12AC(v26);
          }
          else
          {
            v37 = (char *)GetEString_CDF5C(248);
            _wcpp_1_unwind_leave(0, 0, v37, v0);
            DebugPause_6497C();
          }
        }
        else
        {
          sub_B13A0(v0);
        }
      }
      else
      {
        sub_B0AE3(v0);
      }
      break;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB065D je epilog funkce */
}
// B0AE3: using guessed type int sub_B0AE3(_DWORD);
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1828AC: using guessed type int16_t word_1828AC[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19DEAA: using guessed type int16_t word_19DEAA;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B3B56) --------------------------------------------------------
void PrintBuildItemCosts_B3B56( int a1, int a2, _WORD *a3)
{
  char *v5; // eax
  char *v6; // eax
  char *v7; // eax
  int v8; // eax
  int16_t v9; // ax
  char *v10; // eax
  int v11; // [esp-4h] [ebp+7Ah]
  int v12; // [esp-4h] [ebp+7Ah]
  int v13; // [esp-4h] [ebp+7Ah]
  int v14; // [esp-4h] [ebp+7Ah]
  _BYTE v15[500]; // [esp+0h] [ebp+7Eh] BYREF
  int v16; // [esp+1F4h] [ebp+272h]
  int v17; // [esp+1F8h] [ebp+276h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v16 = a2;
  v11 = (int16_t)GetBuildItemCost_E0DD6((char *)((uint8_t*)colonies_192B18 + 361 * a1), a2);
  v5 = (char *)GetEString_CDF5C(242);
  sprintf(v15, v5, v11);
  Print_1212B3(306, 13 * *a3 + 21, (int)v15);
  ++*a3;
  if ( a2 > 0 && a2 < 49 )
  {
    v12 = *(int16_t *)((char *)&word_17EB49 + 19 * v16);
    v6 = (char *)GetEString_CDF5C(367);
    sprintf(v15, v6, v12);
    Print_1212B3(306, 13 * *a3 + 21, (int)v15);
    ++*a3;
  }
  v17 = a1;
  v13 = (int16_t)sub_BDBB9(a1, a2);
  v7 = (char *)GetEString_CDF5C(211);
  sprintf(v15, v7, v13);
  PrintShrinkToFit_102F10(306, 13 * *a3 + 21, (int)v15, 156);
  v8 = (uint8_t*)colonies_192B18 + 361 * v17;
  ++*a3;
  if ( (int16_t)a2 == *(int16_t *)(v8 + 277) )
  {
    v14 = (int16_t)GetColonyBuildTurns_BDC93(v17);
    v9 = 544;
  }
  else
  {
    if ( a2 != 25 )
      return;
    v14 = dword_192C74[planets_1930D4[*(int16_t *)(v8 + 2)].gravity];
    v9 = 314;
  }
  v10 = (char *)GetEString_CDF5C(v9);
  sprintf(v15, v10, v14);
  PrintShrinkToFit_102F10(306, 13 * *a3 + 21, (int)v15, 156);
  ++*a3;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EB49: using guessed type int16_t word_17EB49;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192C74: using guessed type int dword_192C74[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000B3CF7) --------------------------------------------------------
void DrawBuildListScreen_B3CF7()
{
  int v0; // eax
  char *v1; // eax
  int64_t v2; // rax
  int16_t *v3; // [esp-4h] [ebp-CCh]
  _BYTE v4[200]; // [esp+0h] [ebp-C8h] BYREF

  if ( redrawBackground_182ACA )
  {
    Fill_128C32(0, 0, 640, 479, 0);
    v0 = LoadColonyGraphic_BBA8E(0);
    FlicDraw_12A478(0, 0, v0);
    DrawColonyRoads_B6255();
    sub_BEBDC();
    sub_1382BF(246, 9, 244, 10, 0);
    FlicUnpackIfNeeded_12B79D(dword_19DD98[0]);
    MarkPaletteChanged_1318D4(0, 255);
    sub_133237();
    ShadeRect_1298DE(202, 304, 463, 470);
    FlicDraw_12A478(0, 0, dword_19DD98[0]);
    v3 = GetPlanetName_77B28((uint16_t)colonies_192B18[curColony_19F7A8].planet);
    v1 = (char *)GetEString_CDF5C(210);
    v2 = sprintf(v4, v1, v3);
    SetFontStyleShadow_120CCB(3, (int)&unk_1827AD);
    /* vlna 122: asm DrawBuildListScreen_B3CF7 - eax=0EBh, edx=135h, ebx=0C2h, ecx=11h */
    sub_1031C6(235, 309, 194, 17, (int)v4, 2);
    if ( lastScreen_199F19 == 20 || word_19DEA6 == 20 )
    {
      FlicUnpackIfNeeded_12B79D(dword_19DD98[0]);
      sub_133237();
      FlicUnpackIfNeeded_12B79D(dword_19DD90);
    }
    else
    {
      sub_133237();
    }
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
  SetFontCharSpacing_120E8C(1);
  sub_B04FD();
  sub_B0663();
  sub_B306F();
  DrawBuildItemInfo_B3328();
  HighlightBuildListItem_B1458();
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199F19: using guessed type char lastScreen_199F19;
// 19DD90: using guessed type int dword_19DD90;
// 19DD98: using guessed type int dword_19DD98[];
// 19DEA6: using guessed type int16_t word_19DEA6;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B3E7A) --------------------------------------------------------
int sub_B3E7A()
{
  _WORD *v0; // ecx
  int v1; // eax
  _WORD *v2; // ecx
  int v3; // eax
  _BYTE *v4; // eax
  _BYTE *v5; // eax
  _BYTE *v6; // eax
  _BYTE *v7; // eax
  _WORD *v8; // ecx
  int v9; // eax
  _WORD *v10; // ecx
  int v11; // eax
  _WORD *v12; // ecx
  int v13; // eax
  _WORD *v14; // ecx
  int v15; // eax
  uint16_t v16; // ax
  _BYTE *v18; // [esp-10h] [ebp-14h]
  _BYTE *v19; // [esp-10h] [ebp-14h]
  _BYTE *v20; // [esp-10h] [ebp-14h]
  _BYTE *v21; // [esp-10h] [ebp-14h]
  _BYTE *v22; // [esp-10h] [ebp-14h]

  v18 = (_BYTE *)GetEString_CDF5C(12);
  v0 = (_WORD *)dword_19DD9C;
  v1 = GetEString_CDF5C(12);
  word_19DE90 = (uint16_t)AddButtonField_1151B0(493, 447, v1, v0, v18, 40);
  v19 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E0220) : (_BYTE *)GetEString_CDF5C(12);   /* 1.50 B3EBD: " " */
  v2 = (_WORD *)dword_19DDA4;
  v3 = GetEString_CDF5C(12);
  word_19DE96 = (uint16_t)AddButtonField_1151B0(560, 447, v3, v2, v19, 40);
  v4 = (_BYTE *)GetEString_CDF5C(135);
  word_19DE92 = AddHotKey_114C72(v4, 447);
  v5 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E021C) : (_BYTE *)GetEString_CDF5C(139);   /* 1.50 B3EFF: "," */
  word_19DEA0 = AddHotKey_114C72(v5, 447);
  v6 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E021E) : (_BYTE *)GetEString_CDF5C(140);   /* 1.50 B3F14: "." */
  word_19DEA2 = AddHotKey_114C72(v6, 447);
  v7 = (_BYTE *)GetEString_CDF5C(193);
  word_19DEA4 = AddHotKey_114C72(v7, 447);
  v20 = (_BYTE *)GetEString_CDF5C(12);
  v8 = (_WORD *)dword_19DDA0;
  v9 = GetEString_CDF5C(12);
  word_19DE94 = AddToggleButtonField_11523B(490, 342, v9, v8, (int)&word_19DEAC, v20, 41);
  if ( byte_199CB4 )
  {
    word_19DE98 = -1000;
    word_19DE9A = -1000;
  }
  else
  {
    v21 = (_BYTE *)GetEString_CDF5C(436);
    v10 = (_WORD *)dword_19DDA8;
    v11 = GetEString_CDF5C(12);
    word_19DE98 = (uint16_t)AddButtonField_1151B0(492, 379, v11, v10, v21, 40);
    v22 = (_BYTE *)GetEString_CDF5C(251);
    v12 = (_WORD *)dword_19DDAC;
    v13 = GetEString_CDF5C(12);
    word_19DE9A = (uint16_t)AddButtonField_1151B0(561, 379, v13, v12, v22, 40);
  }
  v14 = (_WORD *)dword_19DDB0;
  v15 = GetEString_CDF5C(12);
  v16 = (uint16_t)AddButtonField_1151B0(503, 411, v15, v14, byte_179D92, 40);
  word_19DE9E = -1000;
  word_19DE9C = v16;
  sub_B325A();
  sub_B08CA();
  return sub_B094C();
}
// 179D92: using guessed type _BYTE byte_179D92[2];
// 199CB4: using guessed type char byte_199CB4;
// 19DD9C: using guessed type int dword_19DD9C;
// 19DDA0: using guessed type int dword_19DDA0;
// 19DDA4: using guessed type int dword_19DDA4;
// 19DDA8: using guessed type int dword_19DDA8;
// 19DDAC: using guessed type int dword_19DDAC;
// 19DDB0: using guessed type int dword_19DDB0;
// 19DE90: using guessed type int16_t word_19DE90;
// 19DE92: using guessed type int16_t word_19DE92;
// 19DE94: using guessed type int16_t word_19DE94;
// 19DE96: using guessed type int16_t word_19DE96;
// 19DE98: using guessed type int16_t word_19DE98;
// 19DE9A: using guessed type int16_t word_19DE9A;
// 19DE9C: using guessed type int16_t word_19DE9C;
// 19DE9E: using guessed type int16_t word_19DE9E;
// 19DEA0: using guessed type int16_t word_19DEA0;
// 19DEA2: using guessed type int16_t word_19DEA2;
// 19DEA4: using guessed type int16_t word_19DEA4;
// 19DEAC: using guessed type int16_t word_19DEAC;


//----- (000B4041) --------------------------------------------------------
void BuildListScreen_B4041( int a1, int16_t *a2)
{
  int v2; // ecx
  int v3; // eax
  int v4; // eax
  char *v5; // edx
  int v6 = 0; // eax
  int v7; // eax
  int v8; // eax
  int v9; // esi
  int v10; // edx
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int16_t v14; // ax
  int v15; // [esp+0h] [ebp-8h] BYREF
  char *v16; // [esp+4h] [ebp-4h] BYREF

  v15 = 0;
  v2 = GetRandomSeed_12484C();
  SetRandomSeed_124820(curColony_19F7A8);
  curColonyStar_19F7B8 = word_199830;
  curColonyOrbit_19F7C8 = word_199832;
  curColonyPlanet_19F7BC = GetStarPlanet_79C54(word_199830, word_199832);
  word_1828BA = -1;
  v3 = planets_1930D4[curColonyPlanet_19F7BC].colony;
  byte_182ACE = 1;
  curColony_19F7A8 = v3;
  if ( byte_199CB4 )
  {
    v4 = (int8_t)colonies_192B18[v3].owner;
    a1 = 3753 * v4;
    sub_56460(v4, (char *)(3753 * v4 + (uint8_t*)players_197F98 + 1301));
  }
  if ( currentScreen_199A08 != returnScreen_199A10 && !byte_1827BD )
    word_19DEA6 = returnScreen_199A10;
  dword_19F82C = curColonyStar_19F7B8;
  sub_AFBC1();
  v5 = (char *)&unk_1827AD;
  dword_19DE8C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 2806);
  SetFontStyleShadow_120CCB(4, (int)&unk_1827AD);
  LOWORD(v6) = SetFontCharSpacing_120E8C(1);
  v7 = sub_BB954(v6, (int)&unk_1827AD);
  nullsub_7(v7, &unk_1827AD);
  sub_CDB3C();
  if ( !byte_1827BD )
  {
    v5 = 0;
    v9 = 361 * curColony_19F7A8;
    do
    {
      v8 = (int16_t)v5;
      a1 = *(_WORD *)(v9 + (uint8_t*)colonies_192B18 + 2 * (int16_t)v5++ + 277);
      word_1828AC[v8] = a1;
    }
    while ( (int16_t)v5 < 7 );
  }
  if ( !byte_1827BD )
    word_1828AA[0] = -1;
  sub_AFEFC(0, (int)v5, a1);
  sub_AFF9E();
  if ( !byte_1827BD )
    word_19DEAC = colonies_192B18[curColony_19F7A8].autobuild;
  sub_BC30B((int16_t)curColony_19F7A8, 0);
  if ( sub_C5C85() )
  {
    FadeOut_C5BB9();
    LoadColonyPalette_BF55A();
  }
  ClearFields_11C2F0();
  sub_B3E7A();
  redrawBackground_182ACA = 1;
  AssignAutoFunction_1191CA((int)DrawBuildListScreen_B3CF7, 1);
  sub_CDB3C();
  v10 = 255;
  ClearPaletteChanged_131922(0, 255);
  DrawBuildListScreen_B3CF7();
  FadeIn_C5C44();
  sub_124C08();
  do
  {
    DrawBuildListScreen_B3CF7();
    v12 = TogglePagesWithAudio_1077D(0, v10, a1, a2);
    v13 = GetInput_1171AB(v12, v10, a1, v2);
    v10 = (int)&v16;
    v15 = v13;
    v16 = GetHoverField_114177();
    HandleBuildListClick_B2542((int16_t *)&v15, (int16_t *)&v16, (int)a2);
  }
  while ( (_WORD)v15 != word_19DE96
       && (_WORD)v15 != word_19DE90
       && (_WORD)v15 != word_19DE92
       && !byte_1827BD
       && (_WORD)v15 != word_19DEA2
       && (_WORD)v15 != word_19DEA0 );
  ClearFields_11C2F0();
  if ( word_1828AA[0] != -1 )
    ResetMouseCursor_C0AF4();
  SetFontCharSpacing_120E8C(3);
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  CopyBackToOff_124E36();
  if ( (_WORD)v15 != word_19DEA2 && (_WORD)v15 != word_19DEA0 )
  {
    if ( byte_1827BD )
    {
      byte_199EF2 = 1;
      v14 = currentScreen_199A08;
      currentScreen_199A08 = 3;
LABEL_31:
      returnScreen_199A10 = v14;
      goto LABEL_32;
    }
    if ( currentScreen_199A08 == returnScreen_199A10 )
    {
      v14 = word_19DEA6;
      currentScreen_199A08 = word_19DEA6;
      goto LABEL_31;
    }
    currentScreen_199A08 = returnScreen_199A10;
  }
LABEL_32:
  SetRandomSeed_124820(v2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB065D je epilog funkce */
}
// BB9FD: using guessed type int nullsub_7(_DWORD, _DWORD);
// 1827BD: using guessed type char byte_1827BD;
// 1828AA: using guessed type int16_t word_1828AA[];
// 1828AC: using guessed type int16_t word_1828AC[];
// 1828BA: using guessed type int16_t word_1828BA;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACE: using guessed type char byte_182ACE;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199CB4: using guessed type char byte_199CB4;
// 199EF2: using guessed type char byte_199EF2;
// 19DE8C: using guessed type int dword_19DE8C;
// 19DE90: using guessed type int16_t word_19DE90;
// 19DE92: using guessed type int16_t word_19DE92;
// 19DE96: using guessed type int16_t word_19DE96;
// 19DEA0: using guessed type int16_t word_19DEA0;
// 19DEA2: using guessed type int16_t word_19DEA2;
// 19DEA6: using guessed type int16_t word_19DEA6;
// 19DEAC: using guessed type int16_t word_19DEAC;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7B8: using guessed type int curColonyStar_19F7B8;
// 19F7BC: using guessed type int curColonyPlanet_19F7BC;
// 19F7C8: using guessed type int curColonyOrbit_19F7C8;
// 19F82C: using guessed type int dword_19F82C;


//----- (000B432D) --------------------------------------------------------
unsigned int sub_B432D()
{
  _BYTE *v0; // eax
  unsigned int result; // eax

  v0 = (_BYTE *)GetEString_CDF5C(12);
  result = AddHiddenField_11438B(0, 0, 639, 479, v0, 0);
  word_19DEBE = result;
  return result;
}
// 19DEBE: using guessed type int16_t word_19DEBE;


//----- (000B435A) --------------------------------------------------------
_DWORD *sub_B435A()
{
  _DWORD *result; // eax

  result = LbxReloadNext_126B42((int)aColonyLbx, 1, mainPool_192ED4);
  dword_19DEB0 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19DEB0: using guessed type int dword_19DEB0;


//----- (000B4379) --------------------------------------------------------
void sub_B4379()
{
  ClearFields_11C2F0();
  sub_B432D();   /* wave 184: B4381 jmp B4330 */
}


//----- (000B4383) --------------------------------------------------------
_BYTE *sub_B4383( int a1)
{
  _BYTE *result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = RemoveArrayItem_1331D2(a1, (int)&dword_19DEC0, 15, 25);
  --word_19DEBC;
  return result;
}
// 19DEBC: using guessed type int16_t word_19DEBC;
// 19DEC0: using guessed type int dword_19DEC0;


//----- (000B43A6) --------------------------------------------------------
unsigned int sub_B43A6()
{
  int16_t v0; // cx
  unsigned int result; // eax
  int16_t v2; // dx
  char v3; // bl
  char v4; // bh
  int16_t i; // si
  char v6; // [esp+4h] [ebp-4h]

  v0 = -1;
  result = dword_19DEB8;
  v6 = 0;
  v2 = 0;
  v3 = 0;
  v4 = 0;
  if ( *(int16_t *)(dword_19DEB8 + 3) + *(int16_t *)(dword_19DEB8 + 6) )
  {
    if ( *(int16_t *)(dword_19DEB8 + 3) > 0 )
    {
      for ( i = 0; i < 49; ++i )
      {
        if ( *(_BYTE *)(dword_19DEB8 + i + 14) )
        {
          if ( Random_1247A0(++v2) == 1 )
          {
            v6 = 1;
            v3 = 0;
            v0 = i;
            v4 = 0;
          }
        }
        if ( !*(_WORD *)(dword_19DEB8 + 3) )
          break;
      }
      if ( *(int16_t *)(dword_19DEB8 + 8) > 0 && Random_1247A0(++v2) == 1 )
      {
        v0 = 22;
        v3 = 0;
        v6 = 0;
        v4 = 1;
      }
      if ( *(int16_t *)(dword_19DEB8 + 10) > 0 && Random_1247A0(++v2) == 1 )
      {
        v0 = 2;
        v3 = 0;
        v6 = 0;
        v4 = 2;
      }
      if ( *(int16_t *)(dword_19DEB8 + 12) > 0 && Random_1247A0(++v2) == 1 )
      {
        v0 = 14;
        v3 = 0;
        v6 = 0;
        v4 = 0;
      }
    }
    result = dword_19DEB8;
    if ( *(int16_t *)(dword_19DEB8 + 6) > 0 )
    {
      result = Random_1247A0(++v2);
      if ( result == 1 )
      {
        v0 = -1;
        v3 = 1;
        v6 = 0;
        v4 = 3;
      }
    }
    if ( v2 > 0 )
      return sub_B4733(v0, v6, v3, v4);
  }
  return result;
}
// 19DEB8: using guessed type int dword_19DEB8;


//----- (000B44EB) --------------------------------------------------------
unsigned int sub_B44EB( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  RemoveArrayItem_1331D2(a1, (int)&dword_19DEC0, 15, 25);
  --word_19DEBC;
  return sub_B43A6();
}
// 19DEBC: using guessed type int16_t word_19DEBC;
// 19DEC0: using guessed type int dword_19DEC0;


//----- (000B4523) --------------------------------------------------------
int sub_B4523( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  result = 15 * a1;
  switch ( byte_19DECD[result] )
  {
    case 0:
      if ( *(int16_t *)((char *)&word_19DECB + result) == 3
        || *(int16_t *)((char *)&word_19DECB + result) == 14
        || *(int16_t *)((char *)&word_19DECB + result) == 40
        || *(int16_t *)((char *)&word_19DECB + result) == 41 )
      {
        --*(_WORD *)(dword_19DEB8 + 12);
      }
      if ( byte_19DECA[15 * a1] )
        *(_BYTE *)(*(int16_t *)((char *)&word_19DECB + 15 * a1) + dword_19DEB8 + 14) = 0;
      result = dword_19DEB8;
      goto LABEL_10;
    case 1:
      result = dword_19DEB8;
      --*(_WORD *)(dword_19DEB8 + 8);
      goto LABEL_10;
    case 2:
      result = dword_19DEB8;
      --*(_WORD *)(dword_19DEB8 + 10);
LABEL_10:
      --*(_WORD *)(result + 3);
      break;
    case 3:
      result = dword_19DEB8;
      --*(_WORD *)(dword_19DEB8 + 6);
      break;
    default:
      return result;
  }
  return result;
}
// 19DEB8: using guessed type int dword_19DEB8;
// 19DECB: using guessed type int16_t word_19DECB;


//----- (000B45D4) --------------------------------------------------------
int sub_B45D4( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 15 * a1;
  if ( !byte_19DECD[result] )
  {
    if ( byte_19DECA[result] )
      LOWORD(result) = sub_BB39F(*(int16_t *)((char *)&word_19DECB + result));
  }
  return result;
}
// 19DECB: using guessed type int16_t word_19DECB;


//----- (000B4606) --------------------------------------------------------
void sub_B4606( int a1)
{
  int v2; // esi
  int16_t v3; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 15 * a1;
  v3 = *(_WORD *)(*(int *)((char *)&dword_19DEC0 + v2) + 6);
  if ( byte_19DECE[v2] )
  {
    if ( *(int16_t *)((char *)&word_19DEC8 + 15 * a1) >= v3 )
    {
      sub_B4383(a1);
      sub_B43A6();
    }
    else
    {
      FlicSetFrame_12B753(*(int *)((char *)&dword_19DEC0 + 15 * a1), ++*(int16_t *)((char *)&word_19DEC8 + 15 * a1));
      SetWindow_128AB6(0, 0, 639, 479);
      EnableClipping_12B634();
      FlicDraw_12A478(
        *(int16_t *)((char *)&word_19DEC4 + v2),
        *(int16_t *)((char *)&word_19DEC6 + v2),
        *(int *)((char *)&dword_19DEC0 + v2));
      DisableClipping_12B65C();
    }
  }
  else if ( Random_1247A0(5u) == 1 )
  {
    byte_19DECE[v2] = 1;
  }
  if ( *(int16_t *)((char *)&word_19DEC8 + 15 * a1) > v3 - 1 )
    sub_B45D4(a1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB44D8 je epilog funkce */
}
// 19DEC0: using guessed type int dword_19DEC0;
// 19DEC4: using guessed type int16_t word_19DEC4;
// 19DEC6: using guessed type int16_t word_19DEC6;
// 19DEC8: using guessed type int16_t word_19DEC8;


//----- (000B46CF) --------------------------------------------------------
void sub_B46CF()
{
  int16_t v0; // bx
  int v1; // eax
  int16_t v2; // cx
  int16_t i; // dx
  int16_t j; // dx

  if ( word_19DEBC < 1 )
  {
    v0 = *(_WORD *)(dword_19DEB8 + 6) + *(_WORD *)(dword_19DEB8 + 3);
    v1 = v0 / 2;
    if ( v1 >= 25 )
      LOWORD(v1) = 25;
    v2 = v1;
    if ( v0 < 8 )
      v2 = *(_WORD *)(dword_19DEB8 + 6) + *(_WORD *)(dword_19DEB8 + 3);
    for ( i = 0; i < v2; ++i )
      sub_B43A6();
  }
  for ( j = 0; j < word_19DEBC; ++j )
    sub_B4606(j);
}
// 19DEB8: using guessed type int dword_19DEB8;
// 19DEBC: using guessed type int16_t word_19DEBC;


//----- (000B4733) --------------------------------------------------------
int sub_B4733( int a1, int a2, int a3, int a4)
{
  _BOOL2 v5; // di
  int16_t v6; // dx
  int v7; // eax
  int v8; // eax
  int result; // eax
  int16_t v10; // [esp+0h] [ebp-10h] BYREF
  int16_t v11; // [esp+4h] [ebp-Ch] BYREF
  char v12; // [esp+8h] [ebp-8h]
  char v13; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v13 = a2;
  v12 = a3;
  v5 = sub_BBD37(a1, &v10, &v11);
  *(int16_t *)((char *)&word_19DEC4 + 15 * word_19DEBC) = sub_BC866(v10, v11, 0) - 563;
  v6 = sub_BC866(v10, v11, 1);
  v7 = 15 * word_19DEBC;
  *(int16_t *)((char *)&word_19DEC6 + v7) = v6 - 432;
  if ( v5 )
    byte_19DECA[v7] = v13;
  v8 = 15 * word_19DEBC;
  *(int16_t *)((char *)&word_19DEC8 + v8) = 0;
  byte_19DECE[v8] = 0;
  *(int16_t *)((char *)&word_19DECB + v8) = a1;
  byte_19DECD[v8] = a4;
  *(int *)((char *)&dword_19DEC0 + v8) = dword_19DEB0;
  result = sub_B4523(word_19DEBC);
  ++word_19DEBC;
  return result;
}
// 19DEB0: using guessed type int dword_19DEB0;
// 19DEBC: using guessed type int16_t word_19DEBC;
// 19DEC0: using guessed type int dword_19DEC0;
// 19DEC4: using guessed type int16_t word_19DEC4;
// 19DEC6: using guessed type int16_t word_19DEC6;
// 19DEC8: using guessed type int16_t word_19DEC8;
// 19DECB: using guessed type int16_t word_19DECB;


