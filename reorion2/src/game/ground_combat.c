#include <stdarg.h>
#include "orion_common.h"

/* ground combat info (0xCED9B - 0xCF34C) */

//----- (000CED9B) --------------------------------------------------------
int16_t PrintGroundCombatBonuses_CED9B(int16_t *a1, _WORD *a2)
{
  int16_t *v2; // esi
  int16_t v4; // dx
  int v5; // eax
  int16_t v6; // dx
  int v7; // eax
  int16_t v8; // dx
  int v9; // eax
  int16_t v10; // dx
  int v11; // eax
  char v13[52]; // [esp+0h] [ebp-34h] BYREF

  v2 = a1;
  if ( *((_BYTE *)a1 + 47) )
  {
    v4 = *((char *)a1 + 47);
    v5 = GetEString_CDF5C(437);
    LOWORD(a1) = sub_CEC99(v5, v4, a2);
  }
  if ( *((_BYTE *)v2 + 49) )
  {
    v6 = *((char *)v2 + 49);
    v7 = GetEString_CDF5C(364);
    LOWORD(a1) = sub_CEC99(v7, v6, a2);
  }
  if ( *((_BYTE *)v2 + 50) )
  {
    v8 = *((uint8_t *)v2 + 50);
    v9 = GetEString_CDF5C(497);
    LOWORD(a1) = sub_CEC99(v9, v8, a2);
  }
  if ( g_orion150 ? *((char *)v2 + 51) != 0 : *((char *)v2 + 51) > 0 )   /* 1.50 CEE02: jz */
  {
    LOWORD(a1) = IsMemPoolReady_110B5C();
    if ( (_WORD)a1 )
    {
      v10 = *((char *)v2 + 51);
      v11 = GetEString_CDF5C(123);
      LOWORD(a1) = sub_CEC99(v11, v10, a2);
    }
  }
  if ( *((char *)v2 + 54) > 0 )
  {
    CopyLeaderTitle_97565(v13, *v2, *((char *)v2 + 54));
    LOWORD(a1) = sub_CEC99((int)v13, v2[26], a2);
  }
  return (int16_t)a1;
}


//----- (000CEE50) --------------------------------------------------------
int64_t sub_CEE50(int a1, int a2, int16_t *a3)
{
  int v3; // eax
  int v4; // esi
  char *v5; // eax
  int64_t v6; // rax
  int16_t v7; // ax
  char *v8; // eax
  int64_t v9; // rax
  int16_t *v10; // esi
  int v11; // eax
  char *v12; // eax
  int64_t result; // rax
  int v14; // [esp-8h] [ebp-22Ch]
  int v15; // [esp-4h] [ebp-228h]
  int v16; // [esp-4h] [ebp-228h]
  int v17; // [esp-4h] [ebp-228h]
  int v18; // [esp-4h] [ebp-228h]
  int16_t v19; // [esp+0h] [ebp-224h]
  _BYTE v20[500]; // [esp+4h] [ebp-220h] BYREF
  int v21; // [esp+1F8h] [ebp-2Ch]
  int v22; // [esp+1FCh] [ebp-28h]
  int v23; // [esp+200h] [ebp-24h]
  int v24; // [esp+204h] [ebp-20h]
  int v25; // [esp+208h] [ebp-1Ch]
  int v26; // [esp+20Ch] [ebp-18h]
  int v27; // [esp+210h] [ebp-14h]
  int v28; // [esp+214h] [ebp-10h]
  int v29; // [esp+218h] [ebp-Ch]
  int v30; // [esp+21Ch] [ebp-8h]
  int v31; // [esp+220h] [ebp-4h]

  v19 = a1;   /* wave 181: v19 saved by the prologue (push eax) */
  v30 = 0;
  v31 = 0;
  v3 = 0;
  do
  {
    ++v3;
    ++v31;
  }
  while ( (int16_t)v3 < 3 );
  v29 = 0;
  do
  {
    v4 = (int16_t)v29;
    v26 = GetJobIcon_BB723(*a3, v29, players_197F98[*a3].picture);
    SetPlayerColorFont_BAF3C(1u, *(_BYTE *)a3);
    v15 = a3[v4 + 1] - (g_orion150 ? 0 : *((char *)a3 + 51));   /* 1.50 CEEB7: nop */
    v5 = (char *)GetEString_CDF5C(13);
    v6 = sprintf(v20, v5, v15);
    LODWORD(v6) = *(int16_t *)LbxCacheLoad_127C27((int)aColgcbtLbx, 21, lbxCachePool_193174);
    v28 = (int16_t)v31 + 1;
    v22 = (int16_t)v30 + 1;
    v27 = v19;
    PrintCentered_1210FD(v19 + (v30 + 1) * ((int)v6 / v28), 465, (int)v20);
    v16 = *((uint8_t *)a3 + v4 + 18);
    if ( *((_BYTE *)a3 + v4 + 18) <= 1u )
      v7 = 22;
    else
      v7 = 23;
    v8 = (char *)GetEString_CDF5C(v7);
    v9 = sprintf(v20, v8, v16);
    LODWORD(v9) = LbxCacheLoad_127C27((int)aColgcbtLbx, 21, lbxCachePool_193174);
    PrintCentered_1210FD(v27 + v22 * (*(int16_t *)v9 / v28), 456, (int)v20);
    v23 = *a3;
    v10 = &a3[(int16_t)v29];
    v17 = GetTroopTypeName_BB695(v23, v29);
    v14 = v10[5];
    LODWORD(v9) = GetEString_CDF5C(14);
    sprintf(v20, (char *)v9, v14, v17);
    v25 = 447;
    v11 = *(int16_t *)LbxCacheLoad_127C27((int)aColgcbtLbx, 21, lbxCachePool_193174);
    v23 = (int16_t)v31 + 1;
    v21 = (int16_t)v30 + 1;
    v24 = v19;
    PrintCentered_1210FD(v19 + (v30 + 1) * (v11 / v23), v25, (int)v20);
    /* wave 182: 0xCF06D - edi = 3 after the text line */
    DrawPictureBottomCenter_C5D55(v24 + v21 * (*(int16_t *)(intptr_t)LbxCacheLoad_127C27((int)aColgcbtLbx, 21, lbxCachePool_193174) / v23), 446, (int16_t *)(intptr_t)v26);
    v18 = v10[5];
    v12 = (char *)GetEString_CDF5C(124);
    ++v30;
    ++v29;
    result = sprintf(v20, v12, v18);
  }
  while ( (int16_t)v29 < 3 );
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000CF0AC) --------------------------------------------------------
unsigned int sub_CF0AC()
{
  CountPlayerColonies_C5560(currentPlayer_19999C);
  return AddHiddenField_11438B(0, 0, 639, 479, byte_179F46, 0);
}
// 179F46: using guessed type _BYTE byte_179F46[2];
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000CF0D9) --------------------------------------------------------
void *DrawGroundCombatInfo_CF0D9()
{
  void *result; // eax
  _WORD *v1; // eax
  int16_t v2; // ax
  int16_t v3[28]; // [esp+0h] [ebp-3Ch] BYREF
  int v4; // [esp+38h] [ebp-4h] BYREF

  result = (void *)SetColonyShadowFont_BAEFE();
  if ( redrawBackground_182ACA )
  {
    redrawBackground_182ACA = 1;
    CallStoredFunction_107C2(dword_1A722C);
    v1 = (_WORD *)LbxCacheLoad_127C27((int)aColgcbtLbx, 21, lbxCachePool_193174);
    ShadeRect_1298DE(3, 330, *v1 + 1, 473);
    dword_183550 = LbxCacheLoad_127C27((int)aColgcbtLbx, 21, lbxCachePool_193174);
    FlicDraw_12A478(2, 329, dword_183550);
    v4 = 0;
    v2 = GetStarPlanet_79C54(word_199830, word_199832);
    sub_ED713((char *)(361 * planets_1930D4[v2].colony + (uint8_t*)colonies_192B18), (int)v3);
    sub_CED16((int)v3, &v4);
    PrintGroundCombatBonuses_CED9B(v3, &v4);
    sub_CEE50(2, (int16_t)(11 * ++v4 + 339), v3);
    ++v4;
    result = CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 183550: using guessed type int dword_183550;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 1A722C: using guessed type int (*dword_1A722C[2])(void);


//----- (000CF1E0) --------------------------------------------------------
int sub_CF1E0(int a1, int a2, int16_t *a3)
{
  int v3; // edx
  unsigned int v4; // eax
  int v5; // eax
  unsigned int v6; // eax

  redrawBackground_182ACA = 1;
  SetFontStyleShadow_120CCB(1, (int)&unk_182C2E);
  v3 = 1;
  GetAutoFunction_107AF(dword_1A722C);
  DeactivateAutoFunction_119281();
  AssignAutoFunction_1191CA((int)DrawGroundCombatInfo_CF0D9, 1);
  sub_CDB4E();
  DrawGroundCombatInfo_CF0D9();
  sub_124C08();
  ClearFields_11C2F0();
  v4 = sub_CF0AC();
  v5 = TogglePagesWithAudio_1077D(v4, 1, a2, a3);
  do
  {
    v3 = GetInput_1171AB(v5, v3, a2, a1);
    DrawGroundCombatInfo_CF0D9();
    ClearFields_11C2F0();
    v6 = sub_CF0AC();
    v5 = TogglePagesWithAudio_1077D(v6, v3, a2, a3);
  }
  while ( !(_WORD)v3 );
  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  return SetAutoFunction_107BA((int *)dword_1A722C);
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1A722C: using guessed type int (*dword_1A722C[2])(void);


//----- (000CF26E) --------------------------------------------------------
_BOOL1 sub_CF26E( int a1, int16_t *a2, int a3, char *a4)
{
  int v5; // eax
  uint8_t *v6; // edi
  uint8_t *v7; // esi
  int16_t v8; // bx
  uint8_t v10[56]; // [esp+0h] [ebp-66h] BYREF
  _BYTE v11[56]; // [esp+38h] [ebp-2Eh] BYREF
  _BYTE v12[55]; // [esp+70h] [ebp+Ah] BYREF
  int16_t v13[28]; // [esp+A8h] [ebp+42h] BYREF
  int v14; // [esp+E0h] [ebp+7Ah]
  char v15; // [esp+E4h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  sub_EC831(a2, a3, a4, v13, (int)v10);
  v5 = 11 * a1 + dword_1AA3E0;
  v15 = 0;
  if ( *(int16_t *)(v5 + 8) > 0 )
  {
    v13[6] += 4 * *(_WORD *)(v5 + 8);
    LOBYTE(v13[11]) = 1;
    v13[6] -= 2;
  }
  if ( v13[6] > 0 )
  {
    qmemcpy(v12, v13, sizeof(v12));
    v6 = v11;
    v7 = v10;
    v14 = 10;
    v8 = 0;
    while ( 1 )
    {
      qmemcpy(v6, v7, 0x37u);
      if ( (int16_t)v14 <= 0 || v8 >= 7 || v8 + (int16_t)v14 < 7 )
        break;
      --v14;
      sub_EC601((uint8_t *)v13, v10);
      if ( LOBYTE(v13[11]) < 4u )
        ++v8;
      qmemcpy(v13, v12, 0x37u);
      v6 = v10;
      v7 = v11;
    }
    return v8 >= 7;
  }
  return v15;
}
// 1AA3E0: using guessed type int dword_1AA3E0;


//----- (000CF34C) --------------------------------------------------------
char sub_CF34C(int a1, int16_t *a2, int a3, int a4)
{
  _BYTE v5[56]; // [esp+0h] [ebp-74h] BYREF
  int16_t v6[28]; // [esp+38h] [ebp-3Ch] BYREF
  char v7; // [esp+70h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v7 = 0;
  sub_EC831(a2, a3, (char *)(361 * a4 + (uint8_t*)colonies_192B18), v6, (int)v5);
  if ( v6[6] )
    return 1;
  return v7;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


