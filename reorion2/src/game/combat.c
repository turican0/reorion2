#include <stdarg.h>
#include "orion_common.h"

/* tactical combat loop (0x40148 - 0x4D10E) */

//----- (00040148) --------------------------------------------------------
int RunTacticalCombat_40148(int16_t *a1, int a2, int16_t *a3, int a4, int a5, int a6, char *a7, _DWORD *a8)
{
  int v10; // eax
  int v11; // edx
  int16_t v12; // ax
  int16_t i; // dx
  int v14; // esi
  int16_t j; // dx
  char v16; // al
  char *v17; // eax
  int16_t k; // bx
  int16_t v19; // cx
  int16_t v20; // cx
  int16_t m; // bx
  int n; // ebx
  int v23; // eax
  uint8_t v24; // al
  uint16_t v25; // dx
  uint8_t *v26; // eax
  int v27; // edx
  int v28; // eax
  int v29; // edx
  int v30; // eax
  int v31; // eax
  int16_t *v32; // ecx
  int v33; // eax
  int v34; // edx
  uint8_t *v35; // eax
  uint8_t *v36; // eax
  int v37; // edx
  int v38; // edx
  int16_t v39; // ax
  uint8_t *v40; // eax
  int v41; // edx
  int v42; // ebx
  int16_t v43; // bx
  int v44; // ecx
  int v45; // edx
  int16_t v46; // ax
  int16_t kk; // dx
  _BYTE *v48; // eax
  int v49; // eax
  int v50; // eax
  int16_t v51; // ax
  int16_t mm; // dx
  int16_t v53; // bx
  _WORD v55[28]; // [esp+0h] [ebp-3Eh] BYREF
  int v56; // [esp+38h] [ebp-6h]
  int v57; // [esp+3Ch] [ebp-2h]
  int v58; // [esp+40h] [ebp+2h] BYREF
  int v59; // [esp+44h] [ebp+6h]
  int v60; // [esp+48h] [ebp+Ah]
  int v61; // [esp+4Ch] [ebp+Eh]
  int v62; // [esp+50h] [ebp+12h]
  int v63; // [esp+54h] [ebp+16h]
  int v64; // [esp+58h] [ebp+1Ah]
  int v65; // [esp+5Ch] [ebp+1Eh] BYREF
  int v66; // [esp+60h] [ebp+22h]
  int v67; // [esp+64h] [ebp+26h]
  int v68; // [esp+68h] [ebp+2Ah] BYREF
  char *v69; // [esp+6Ch] [ebp+2Eh]
  int v70; // [esp+70h] [ebp+32h]
  int jj; // [esp+74h] [ebp+36h]
  int v72; // [esp+78h] [ebp+3Ah]
  int v73; // [esp+7Ch] [ebp+3Eh] BYREF
  int v74; // [esp+80h] [ebp+42h] BYREF
  int v75; // [esp+84h] [ebp+46h]
  int ii; // [esp+88h] [ebp+4Ah]
  int v77; // [esp+8Ch] [ebp+4Eh] BYREF
  int v78; // [esp+90h] [ebp+52h] BYREF
  int v79; // [esp+94h] [ebp+56h]
  int v80; // [esp+98h] [ebp+5Ah] BYREF
  int v81; // [esp+9Ch] [ebp+5Eh]
  int v82; // [esp+A0h] [ebp+62h] BYREF
  char v83; // [esp+A4h] [ebp+66h]
  char v84; // [esp+A8h] [ebp+6Ah]
  char v85; // [esp+ACh] [ebp+6Eh]

  v67 = a2;
  v75 = a4;
  v66 = 0;
  v70 = 0;
  v79 = 0;
  v84 = 0;
  v69 = 0;
  v10 = 0;
  do
  {
    v11 = (int16_t)v10++;
    v55[v11] = 0;
  }
  while ( (int16_t)v10 < 20 );
  GetAutoFunction_107AF(&v58);
  AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
  combatColony_199878 = a6;
  word_199890 = 0;
  dword_192844 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 16501);
  MemClear_127776((_BYTE *)dword_192844, 0x4095u);
  combatAttacker_1998AC = ships_197F9C[*a1].owner;
  if ( a5 == numStars_19999A )
  {
    combatDefender_19988E = 8;
  }
  else
  {
    if ( (_WORD)v75 )
      v12 = ships_197F9C[*a3].owner;
    else
      v12 = (int8_t)colonies_192B18[combatColony_199878].owner;
    combatDefender_19988E = v12;
  }
  if ( combatAttacker_1998AC == 9 && combatDefender_19988E >= 8 )
  {
    for ( i = 0; i < (int16_t)v75; ++i )
      DestroyShip_A163A(a3[i], (int)a3);
    return 1;
  }
  if ( combatDefender_19988E == 9 && combatAttacker_1998AC >= 8 )
  {
    for ( j = 0; j < (int16_t)v67; ++j )
      DestroyShip_A163A(a1[j], (int)a3);
    return -1;
  }
  numCombatUnits_1998C0 = 1;
  byte_199EF6 = 0;
  v65 = 0;
  v80 = 0;
  v78 = 0;
  v61 = (int16_t)v67;
  v82 = 0;
  sub_40034((int)a1, v67, (int16_t *)&v65, (int16_t *)&v80, &v55[combatAttacker_1998AC], (int16_t *)&v78, (int16_t *)&v82);
  sub_416CF(a1, v61, v65, v80, v78, (int16_t)v82);
  word_1998A2 = numCombatUnits_1998C0 - 1;
  if ( combatDefender_19988E < 8 && a5 < numStars_19999A )
  {
    if ( (uint8_t)sub_79CF9((uint8_t*)players_197F98 + 3753 * combatDefender_19988E, ((uint8_t*)stars_19306C) + 113 * a5) )
    {
      v16 = Hook150_1E011D(&v79);   /* 1.50 40378: call sub_1E011D; 4037D mov [var_8], al */
      v84 = v16;
      if ( v16 )
        v79 = -1;
    }
  }
  if ( !v84 )
  {
    if ( a5 == numStars_19999A )
    {
      v17 = (char *)sub_3FEF2();
    }
    else
    {
      v77 = 0;
      v74 = 0;
      v68 = 0;
      v61 = (int16_t)v75;
      v73 = 0;
      sub_40034((int)a3, v75, (int16_t *)&v77, (int16_t *)&v74, &v55[combatDefender_19988E], (int16_t *)&v68, (int16_t *)&v73);
      v17 = sub_416CF(a3, v61, v77, v74, v68, (int16_t)v73);
    }
    word_1998BE = numCombatUnits_1998C0 - word_1998A2;
    if ( !byte_199EF6 )
      --word_1998BE;
    Hook150_1EA783();   /* 1.50 040433, 040436: sub_1E2D82 */
    LOWORD(v17) = (uint8_t)byte_199EF6;
    v69 = v17;
    while ( word_1998A2 > 0 && word_1998BE > 0 && word_199890 < 50 )
    {
      ++word_199890;
      for ( k = 0; k < numCombatUnits_1998C0; ++k )
      {
        if ( *(_BYTE *)(dword_192844 + 33 * k + 6) != 2 )
        {
          v19 = sub_41E88(k);
          if ( v19 != -1 )
          {
            if ( !k && (byte_199EF6 & 4) != 0 )
            {
              v20 = 0;
              v81 = sub_41F20(0);
              do
              {
                ++v20;
                sub_40C2A(v81, g_orion150 ? dseg[0x17FC44 - 0x178000] : word_17FC41);   /* 1.50 0404C0: the byte 17FC44 */
              }
              while ( v20 < 4 );
              v19 = sub_41E88(0);
            }
            if ( v19 != -1 && (word_199890 < 4 || *(_BYTE *)(dword_192844 + 33 * k + 1) > 5u || !k) )
            {
              v59 = k;
              if ( *(_BYTE *)(dword_192844 + 33 * k) == 8 )
                sub_4221F(v59, v19);
              else
                sub_41F80(v59, v19);
            }
            if ( v19 != -1 && (word_199890 > 2 || !k) )
              sub_4215C(k, v19);
            if ( v19 != -1 && (word_199890 > 2 || !k) )
              sub_4221F(k, v19);
            if ( word_199890 > 3 )
            {
              v60 = k;
              if ( *(uint8_t *)(33 * k + dword_192844) == combatAttacker_1998AC
                && !*(_BYTE *)(dword_192844 + 6)
                && combatColony_199878 != -1 )
              {
                sub_420C0(v60);
              }
            }
          }
        }
      }
      sub_423F6((int)a3);
      for ( m = 0; m < numCombatUnits_1998C0; ++m )
      {
        v17 = (char *)(33 * m + dword_192844);
        if ( v17[6] == 1 )
        {
          v17[6] = 2;
          if ( (uint8_t)*v17 == combatAttacker_1998AC )
            --word_1998A2;
          else
            --word_1998BE;
        }
      }
    }
    if ( word_199890 >= 50 )
    {
      if ( word_1998BE <= 0 )
        v79 = 0;
      else
        v79 = -1;
    }
    else
    {
      LOWORD(v17) = word_1998A2 - word_1998BE;
      if ( g_orion150 )   /* 1.50 040629: add */
        v79 += (int)v17;
      else
      v79 = (int)v17;
    }
  }
  for ( n = 0; (int16_t)n < numCombatUnits_1998C0; ++n )
  {
    v23 = 33 * (int16_t)n + dword_192844;
    if ( *(_BYTE *)(v23 + 6) && *(_BYTE *)(v23 + 1) > 4u && a5 != numStars_19999A )
    {
      v24 = *(_BYTE *)(v23 + 1);
      if ( v24 < 7u )
      {
        if ( v24 != 6 )
          goto LABEL_91;
        v25 = 40;
        goto LABEL_90;
      }
      if ( v24 <= 7u )
      {
        v25 = 8;
LABEL_90:
        RemoveColonyBuilding_145EA(combatColony_199878, v25, (int)a3);
        goto LABEL_91;
      }
      if ( v24 == 8 )
      {
        v25 = 41;
        goto LABEL_90;
      }
    }
LABEL_91:
    v26 = (uint8_t *)(dword_192844 + 33 * (int16_t)n);
    if ( *((int16_t *)v26 + 1) != -1 )
    {
      v27 = *v26;
      if ( (int16_t)v55[v27] > 0
        || *v26 < 8u && ((v28 = (uint8_t*)players_197F98 + 3753 * v27, *(_BYTE *)(v28 + 283) == 3) || *(_BYTE *)(v28 + 2224)) )
      {
        v29 = 33 * (int16_t)n;
        v30 = dword_192844;
        *(_WORD *)(v29 + dword_192844 + 31) = 0;
        ships_197F9C[*(int16_t *)(v29 + v30 + 2)].structureDamage = 0;
      }
      else if ( byte_199CB4 == 1 )
      {
        v31 = dword_192844 + 33 * (int16_t)n;
        v61 = 129 * *(int16_t *)(v31 + 2);
        *(_WORD *)(v61 + ((uint8_t*)ships_197F9C) + 125) = *(_WORD *)(v31 + 31);
      }
      else
      {
        v32 = (int16_t *)(33 * (int16_t)n + dword_192844);
        v61 = 33 * (int16_t)n;
        v33 = 100 * *(int16_t *)((char *)v32 + 31);
        v62 = *(int16_t *)((char *)v32 + 29);
        v34 = v33 / v62;
        v72 = v34 * (int16_t)sub_58387(v32[1], v33 / v62, n, (int)v32) / 100;
        ships_197F9C[*(int16_t *)(v61 + dword_192844 + 2)].structureDamage = v72;
      }
    }
    v35 = (uint8_t *)(33 * (int16_t)n + dword_192844);
    if ( v35[6] && *((int16_t *)v35 + 1) != -1 )
    {
      if ( *v35 != combatAttacker_1998AC )
      {
        LOWORD(v35) = v35[1];
        v70 += (int)(v35 + 1);
      }
      v63 = 33 * (int16_t)n;
      v36 = (uint8_t *)(v63 + dword_192844);
      v37 = *(int16_t *)(v63 + dword_192844 + 7);
      v64 = v37;
      if ( v37 > -1 )
      {
        if ( (int8_t)leaderTable_1930DC[v37].eta <= 0 )
        {
          if ( players_197F98[*v36].techs[179] == 3 )
          {
            v38 = (int16_t)v66;
            v39 = *(_WORD *)(v36 + 7);
            ++v66;
            v55[v38 + 20] = v39;
          }
          else
          {
            DetachLeader_941C6(v64, (int)a3);
          }
        }
        else
        {
          UnassignLeader_944A3(v64, (int)a3);
          ships_197F9C[*(int16_t *)(v63 + dword_192844 + 2)].officer = -1;
        }
      }
    }
  }
  if ( combatAttacker_1998AC < 8 && combatDefender_19988E < 8 )
  {
    if ( combatColony_199878 != -1 )
      AddRelationEventOrSend_F975C(-10000, combatAttacker_1998AC, combatDefender_19988E, 10, a5, 1);
    AddRelationEventOrSend_F975C(-15 * v70, combatAttacker_1998AC, combatDefender_19988E, 11, a5, 0);
  }
  if ( (_WORD)v66 )
  {
    for ( ii = 0; (int16_t)ii < (int16_t)v66; ++ii )
    {
      v83 = 0;
      v85 = 0;
      for ( jj = 1; (int16_t)jj < numCombatUnits_1998C0 && !v83; ++jj )
      {
        v40 = (uint8_t *)(33 * (int16_t)jj + dword_192844);
        if ( !v40[6] )
        {
          v56 = *((int16_t *)v40 + 1);
          if ( v56 != -1 )
          {
            v41 = (int16_t)ii;
            v42 = 59 * (int16_t)v55[v41 + 20];
            v57 = leaders_1930DC;
            if ( *(char *)(leaders_1930DC + v42 + 58) == *v40 )
            {
              if ( *(int16_t *)(v40 + 7) == -1 )
              {
                v61 = ((uint8_t*)ships_197F9C);
                v43 = v55[(int16_t)ii + 20];
                ships_197F9C[v56].officer = v43;
                v44 = v57 + 59 * v43;
                *(_WORD *)(v40 + 7) = v43;
                *(_WORD *)(v61 + 129 * *(int16_t *)(v44 + 53) + 116) = -1;
                v45 = 59 * (int16_t)v55[v41 + 20];
                v46 = *((_WORD *)v40 + 1);
                v83 = 1;
                *(_WORD *)(v57 + v45 + 53) = v46;
              }
              v85 = 1;
            }
          }
        }
      }
      if ( !v83 )
      {
        if ( v85 )
          UnassignLeader_944A3(v55[(int16_t)ii + 20], (int)a3);
        else
          DetachLeader_941C6(v55[(int16_t)ii + 20], (int)a3);
      }
    }
  }
  for ( kk = 0; kk < numCombatUnits_1998C0; ++kk )
  {
    if ( a5 == numStars_19999A && (v48 = (_BYTE *)(33 * kk + dword_192844), *v48 == 8) && v48[6] && v48[1] <= 5u )
    {
      sub_646F9((uint8_t)v48[1]);
    }
    else
    {
      v49 = dword_192844 + 33 * kk;
      if ( *(_BYTE *)(v49 + 6) && *(int16_t *)(v49 + 2) != -1 )
      {
        if ( *(_BYTE *)v49 == 8 )
          sub_6474B(*(uint8_t *)(v49 + 1));
        v50 = ships_197F9C[*(int16_t *)(33 * kk + dword_192844 + 2)].officer;
        if ( v50 > -1 )
          UnassignLeader_944A3(v50, (int)a3);
        DestroyShip_A163A(*(_WORD *)(33 * kk + dword_192844 + 2), (int)a3);
      }
    }
  }
  if ( (int16_t)v79 >= 1 && combatAttacker_1998AC < 8 && combatDefender_19988E >= 10 && ships_197F9C[*a3].design.drive )
  {
    v79 = 1;
    sub_F9711(combatDefender_19988E, -1, combatAttacker_1998AC);
  }
  if ( (int16_t)v79 <= -1 && combatDefender_19988E < 8 && combatAttacker_1998AC >= 10 && ships_197F9C[*a1].design.drive )
  {
    v79 = -1;
    sub_F9711(combatAttacker_1998AC, -1, combatDefender_19988E);
  }
  sub_40D40(a7, a8, a5, (int16_t)v69, v79);
  if ( combatColony_199878 != -1 && !colonies_192B18[combatColony_199878].population )
  {
    v51 = 0;
    for ( mm = 0; mm < 49 && !v51; ++mm )
    {
      v53 = *(uint8_t *)(361 * combatColony_199878 + (uint8_t*)colonies_192B18 + mm + 310);
      v51 = v53;
    }
    if ( !v51 )
      DestroyColony_DCDAC((char *)((uint8_t*)colonies_192B18 + 361 * combatColony_199878), 1);
  }
  v14 = v79;
  SetAutoFunction_107BA(&v58);
  return v14;
}
// 17FC41: using guessed type int16_t word_17FC41;
// 192844: using guessed type int dword_192844;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199878: using guessed type int16_t combatColony_199878;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 199890: using guessed type int16_t word_199890;
// 1998A2: using guessed type int16_t word_1998A2;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998BE: using guessed type int16_t word_1998BE;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB4: using guessed type char byte_199CB4;
// 199EF6: using guessed type char byte_199EF6;


//----- (00040C2A) --------------------------------------------------------
int sub_40C2A( int a1, int a2)
{
  int v3; // ecx
  int16_t v4; // dx
  int v5; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 33 * a1;
  if ( *(_WORD *)(v3 + dword_192844 + 9) == 7 )
    v4 = (int16_t)(a2 - (__CFSHL__(a2 >> 15, 2) + 4 * (a2 >> 15))) >> 2;
  else
    v4 = a2 - *(int16_t *)((char *)&word_17F6C1 + 59 * *(int16_t *)(v3 + dword_192844 + 9));
  if ( v4 < 0 )
    v4 = 0;
  v5 = dword_192844 + 33 * a1;
  *(_WORD *)(v5 + 31) += v4;
  if ( *(int16_t *)(v5 + 31) > 30000 )
    *(_WORD *)(v5 + 31) = 30000;
  result = dword_192844 + 33 * a1;
  if ( *(_WORD *)(result + 31) >= *(_WORD *)(result + 29) )
    *(_BYTE *)(result + 6) = 1;
  return result;
}
// 17F6C1: using guessed type int16_t word_17F6C1;
// 192844: using guessed type int dword_192844;


//----- (00040CC3) --------------------------------------------------------
char GetMonsterName_40CC3( int a1, char *a2)
{
  char *v2; // esi
  char result; // al
  char *v4; // esi
  char *v5; // esi
  _DWORD v6[5]; // [esp+0h] [ebp-14h] BYREF

  switch ( a1 )
  {
    case 8:
      v2 = aAntaran;
      goto LABEL_3;
    case 9:
      strcpy((char *)v6, "Guardian");
      break;
    case 10:
      v4 = aAmoeba;
      goto LABEL_7;
    case 11:
      v2 = aCrystal;
LABEL_3:
      v6[0] = *(_DWORD *)v2;
      v6[1] = *((_DWORD *)v2 + 1);
      break;
    case 12:
      v4 = aDragon;
LABEL_7:
      v6[0] = *(_DWORD *)v4;
      v5 = v4 + 4;
      LOWORD(v6[1]) = *(_WORD *)v5;
      BYTE2(v6[1]) = v5[2];
      break;
    case 13:
      strcpy((char *)v6, "Eel");
      break;
    case 14:
      strcpy((char *)v6, "Hydra");
      break;
    default:
      break;
  }
  strcpy(a2, (char *)v6);
  return result;
}


//----- (00040D40) --------------------------------------------------------
char sub_40D40(char *a1, _DWORD *a2, int a3, int a4, int a5)
{
  int v7; // edx
  int v8; // eax
  int16_t i; // dx
  int v10 = 0; // ebx
  uint8_t *v11; // eax
  int v12; // edx
  int v13; // eax
  int16_t v14; // cx
  char *v15; // esi
  char *v16; // edi
  _DWORD *v17; // edi
  char *v18; // edi
  char *v19; // edi
  char *v20; // edi
  char *v21; // edi
  char *v22; // edi
  char *v23; // edi
  char *v24; // edi
  char *v25; // edi
  char *v26; // edi
  char *v27; // edi
  char *v28; // edi
  int v29; // ecx
  char *v30; // edi
  char *v31; // edi
  char *v32; // esi
  char *v33; // edi
  char *v34; // edi
  char *v35; // esi
  char *v36; // edi
  char *v37; // edi
  char *v38; // edi
  char *v39; // edi
  char *v40; // esi
  char *v41; // edi
  char *v42; // edi
  char *v43; // esi
  char *v44; // edi
  char *v45; // edi
  int v46; // edx
  char *v47; // edi
  char *v48; // edi
  char *v49; // edi
  char *v50; // edi
  char *v51; // edi
  char *v52; // esi
  char *v53; // edi
  char *v54; // edi
  char *v55; // edi
  char *v56; // edi
  char *v57; // edi
  char *v58; // edi
  char *v59; // edi
  char *v60; // esi
  char *v61; // edi
  char *v62; // edi
  char *v63; // edi
  char *v64; // edi
  char *v65; // edi
  char *v66; // edi
  char *v67; // edi
  char *v68; // esi
  char *v69; // edi
  char *v70; // edi
  char *v71; // edi
  char *v72; // edi
  char *v73; // edi
  char *v74; // edi
  char *v75; // edi
  char *v76; // esi
  char *v77; // edi
  char *v78; // edi
  char *v79; // edi
  char *v80; // edi
  char *v81; // edi
  char *v82; // edi
  char *v83; // edi
  char *v84; // esi
  char *v85; // edi
  char *v86; // edi
  char *v87; // edi
  char *v88; // edi
  _DWORD *v89; // edi
  int v90; // eax
  char *v91; // edi
  char *v92; // edi
  char *v93; // edi
  char *v94; // edi
  char *v95; // edi
  char result; // al
  _DWORD *v97; // [esp-4h] [ebp-4Ah]
  _DWORD *v98; // [esp-4h] [ebp-4Ah]
  _DWORD *v99; // [esp-4h] [ebp-4Ah]
  _DWORD *v100; // [esp-4h] [ebp-4Ah]
  _DWORD *v101; // [esp-4h] [ebp-4Ah]
  _DWORD *v102; // [esp-4h] [ebp-4Ah]
  _DWORD *v103; // [esp-4h] [ebp-4Ah]
  _DWORD *v104; // [esp-4h] [ebp-4Ah]
  _DWORD *v105; // [esp-4h] [ebp-4Ah]
  _DWORD *v106; // [esp-4h] [ebp-4Ah]
  _DWORD *v107; // [esp-4h] [ebp-4Ah]
  _DWORD *v108; // [esp-4h] [ebp-4Ah]
  _DWORD *v109; // [esp-4h] [ebp-4Ah]
  char v110[80]; // [esp+0h] [ebp-46h] BYREF
  char v111[20]; // [esp+50h] [ebp+Ah] BYREF
  char v112[68]; // [esp+64h] [ebp+1Eh] BYREF
  _BYTE v113[12]; // [esp+A8h] [ebp+62h] BYREF
  _DWORD *v114; // [esp+B4h] [ebp+6Eh]
  int v115; // [esp+B8h] [ebp+72h]
  int v116; // [esp+BCh] [ebp+76h]
  int16_t v117; // [esp+C0h] [ebp+7Ah]

  v114 = a2;
  v117 = a4;
  v115 = -1;
  v116 = 1;
  v7 = 0;
  do
  {
    v8 = (int16_t)v7++;
    *(_WORD *)&v112[2 * v8 + 56] = 0;
    *(_WORD *)&v112[2 * v8 + 32] = 0;
    *(_WORD *)&v112[2 * v8 + 44] = 0;
    *(_WORD *)&v112[2 * v8 + 20] = 0;
  }
  while ( (int16_t)v7 <= 5 );
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    HIWORD(v10) = HIWORD(dword_192844);
    v11 = (uint8_t *)(dword_192844 + 33 * i);
    if ( v11[1] > 5u )
    {
      LOWORD(v10) = v11[1];
      v115 = v10;
      LOWORD(v11) = v11[6] == 0;
      v116 = (int)v11;
    }
    else if ( *v11 == combatAttacker_1998AC )
    {
      if ( v11[6] )
        ++*(_WORD *)&v112[2 * v11[1] + 32];
      else
        ++*(_WORD *)&v112[2 * v11[1] + 56];
    }
    else if ( v11[6] )
    {
      ++*(_WORD *)&v112[2 * v11[1] + 20];
    }
    else
    {
      ++*(_WORD *)&v112[2 * v11[1] + 44];
    }
  }
  v12 = 0;
  do
  {
    v13 = (int16_t)v12;
    *(_WORD *)&v112[2 * (int16_t)v12 + 56] += *(_WORD *)&v112[2 * (int16_t)v12 + 32];
    v14 = *(_WORD *)&v112[2 * (int16_t)v12++ + 20];
    *(_WORD *)&v112[2 * v13 + 44] += v14;
  }
  while ( (int16_t)v12 <= 5 );
  LoadKenText_58F1E(98, a1, 80);
  if ( a3 == numStars_19999A )
  {
    v15 = aAntares;
  }
  else if ( combatColony_199878 == -1 )
  {
    v15 = (char *)(113 * a3 + ((uint8_t*)stars_19306C));
  }
  else
  {
    v15 = (char *)GetPlanetName_77B28((uint16_t)colonies_192B18[combatColony_199878].planet);
  }
  v16 = a1 - 1;
  do
    ++v16;
  while ( *v16 );
  strcpy(v16, v15);
  if ( combatAttacker_1998AC >= 8 )
    GetMonsterName_40CC3(combatAttacker_1998AC, v112);
  else
    strcpy(v112, (char *)((uint8_t*)players_197F98 + 3753 * combatAttacker_1998AC + 21));
  if ( combatDefender_19988E >= 8 )
    GetMonsterName_40CC3(combatDefender_19988E, v111);
  else
    strcpy(v111, (char *)(3753 * combatDefender_19988E + (uint8_t*)players_197F98 + 21));
  v17 = v114;
  *v114 = *(_DWORD *)aX35;
  *((_WORD *)v17 + 2) = *(_WORD *)&aX35[4];
  v97 = v114;
  v18 = (char *)v114 - 1;
  do
    ++v18;
  while ( *v18 );
  strcpy(v18, v112);
  v19 = (char *)v97 - 1;
  do
    ++v19;
  while ( *v19 );
  strcpy(v19, aX255);
  v20 = (char *)v97 - 1;
  do
    ++v20;
  while ( *v20 );
  strcpy(v20, v111);
  v21 = (char *)v97 - 1;
  do
    ++v21;
  while ( *v21 );
  strcpy(v21, asc_178DD6);
  LoadKenText_58F1E(99, v110, 80);
  v22 = (char *)v97 - 1;
  do
    ++v22;
  while ( *v22 );
  strcpy(v22, v110);
  v23 = (char *)v97 - 1;
  do
    ++v23;
  while ( *v23 );
  strcpy(v23, aX25);
  LoadKenText_58F1E(100, v110, 80);
  v24 = (char *)v97 - 1;
  do
    ++v24;
  while ( *v24 );
  strcpy(v24, v110);
  v25 = (char *)v97 - 1;
  do
    ++v25;
  while ( *v25 );
  strcpy(v25, aX227);
  LoadKenText_58F1E(99, v110, 80);
  v26 = (char *)v97 - 1;
  do
    ++v26;
  while ( *v26 );
  strcpy(v26, v110);
  v27 = (char *)v97 - 1;
  do
    ++v27;
  while ( *v27 );
  strcpy(v27, aX21);
  LoadKenText_58F1E(100, v110, 80);
  v28 = (char *)v97 - 1;
  do
    ++v28;
  while ( *v28 );
  strcpy(v28, v110);
  v29 = 0;
  v30 = (char *)v97 - 1;
  do
    ++v30;
  while ( *v30 );
  strcpy(v30, asc_178DD6);
  do
  {
    if ( *(int16_t *)&v112[2 * (int16_t)v29 + 44] + *(int16_t *)&v112[2 * (int16_t)v29 + 56] > 0 )
    {
      v98 = v114;
      v31 = (char *)v114 - 1;
      do
        ++v31;
      while ( *v31 );
      strcpy(v31, aX18);
      if ( *(_WORD *)&v112[2 * (int16_t)v29 + 56] )
      {
        v32 = v113;
        itoa(*(int16_t *)&v112[2 * (int16_t)v29 + 56], v113, 10, v29);
      }
      else
      {
        v32 = asc_178DF3;
      }
      v33 = (char *)v98 - 1;
      do
        ++v33;
      while ( *v33 );
      strcpy(v33, v32);
      v99 = v114;
      v34 = (char *)v114 - 1;
      do
        ++v34;
      while ( *v34 );
      strcpy(v34, aX80);
      if ( *(_WORD *)&v112[2 * (int16_t)v29 + 32] )
      {
        v35 = v113;
        itoa(*(int16_t *)&v112[2 * (int16_t)v29 + 32], v113, 10, v29);
      }
      else
      {
        v35 = asc_178DF3;
      }
      v36 = (char *)v99 - 1;
      do
        ++v36;
      while ( *v36 );
      strcpy(v36, v35);
      v100 = v114;
      v37 = (char *)v114 - 1;
      do
        ++v37;
      while ( *v37 );
      strcpy(v37, aX120);
      v38 = (char *)v100 - 1;
      do
        ++v38;
      while ( *v38 );
      strcpy(v38, shipSizeNameB_18003E[(int16_t)v29]);   /* vlna 81 */
      v39 = (char *)v100 - 1;
      do
        ++v39;
      while ( *v39 );
      strcpy(v39, aX250);
      if ( *(_WORD *)&v112[2 * (int16_t)v29 + 44] )
      {
        v40 = v113;
        itoa(*(int16_t *)&v112[2 * (int16_t)v29 + 44], v113, 10, v29);
      }
      else
      {
        v40 = asc_178DF3;
      }
      v41 = (char *)v100 - 1;
      do
        ++v41;
      while ( *v41 );
      strcpy(v41, v40);
      v101 = v114;
      v42 = (char *)v114 - 1;
      do
        ++v42;
      while ( *v42 );
      strcpy(v42, aX312);
      if ( *(_WORD *)&v112[2 * (int16_t)v29 + 20] )
      {
        v43 = v113;
        itoa(*(int16_t *)&v112[2 * (int16_t)v29 + 20], v113, 10, v29);
      }
      else
      {
        v43 = asc_178DF3;
      }
      v44 = (char *)v101 - 1;
      do
        ++v44;
      while ( *v44 );
      strcpy(v44, v43);
      v45 = (char *)v114 - 1;
      do
        ++v45;
      while ( *v45 );
      strcpy(v45, asc_178DD6);
    }
    ++v29;
  }
  while ( (int16_t)v29 <= 5 );
  v46 = (int16_t)v115;
  if ( (int16_t)v115 > -1 )
  {
    v102 = v114;
    v47 = (char *)v114 - 1;
    do
      ++v47;
    while ( *v47 );
    strcpy(v47, aX120);
    v48 = (char *)v102 - 1;
    do
      ++v48;
    while ( *v48 );
    strcpy(v48, shipSizeNameA_18003A[v46]);   /* vlna 81 */
    v49 = (char *)v102 - 1;
    do
      ++v49;
    while ( *v49 );
    strcpy(v49, aX250);
    v50 = (char *)v102 - 1;
    do
      ++v50;
    while ( *v50 );
    strcpy(v50, a1_0);
    v51 = (char *)v102 - 1;
    do
      ++v51;
    while ( *v51 );
    strcpy(v51, aX312);
    if ( (_WORD)v116 )
      v52 = asc_178DF3;
    else
      v52 = a1_0;
    v53 = (char *)v102 - 1;
    do
      ++v53;
    while ( *v53 );
    strcpy(v53, v52);
    v54 = (char *)v114 - 1;
    do
      ++v54;
    while ( *v54 );
    strcpy(v54, asc_178DD6);
  }
  if ( (v117 & 1) != 0 )
  {
    v103 = v114;
    v55 = (char *)v114 - 1;
    do
      ++v55;
    while ( *v55 );
    strcpy(v55, aX120);
    v56 = (char *)v103 - 1;
    do
      ++v56;
    while ( *v56 );
    strcpy(v56, (char *)off_17ED2B);
    v57 = (char *)v103 - 1;
    do
      ++v57;
    while ( *v57 );
    strcpy(v57, aX250);
    v58 = (char *)v103 - 1;
    do
      ++v58;
    while ( *v58 );
    strcpy(v58, a1_0);
    v59 = (char *)v103 - 1;
    do
      ++v59;
    while ( *v59 );
    strcpy(v59, aX312);
    if ( (byte_199EF6 & 1) != 0 )
      v60 = asc_178DF3;
    else
      v60 = a1_0;
    v61 = (char *)v103 - 1;
    do
      ++v61;
    while ( *v61 );
    strcpy(v61, v60);
    v62 = (char *)v114 - 1;
    do
      ++v62;
    while ( *v62 );
    strcpy(v62, asc_178DD6);
  }
  if ( (v117 & 2) != 0 )
  {
    v104 = v114;
    v63 = (char *)v114 - 1;
    do
      ++v63;
    while ( *v63 );
    strcpy(v63, aX120);
    v64 = (char *)v104 - 1;
    do
      ++v64;
    while ( *v64 );
    strcpy(v64, (char *)off_17ED3E);
    v65 = (char *)v104 - 1;
    do
      ++v65;
    while ( *v65 );
    strcpy(v65, aX250);
    v66 = (char *)v104 - 1;
    do
      ++v66;
    while ( *v66 );
    strcpy(v66, a1_0);
    v67 = (char *)v104 - 1;
    do
      ++v67;
    while ( *v67 );
    strcpy(v67, aX312);
    if ( (byte_199EF6 & 2) != 0 )
      v68 = asc_178DF3;
    else
      v68 = a1_0;
    v69 = (char *)v104 - 1;
    do
      ++v69;
    while ( *v69 );
    strcpy(v69, v68);
    v70 = (char *)v114 - 1;
    do
      ++v70;
    while ( *v70 );
    strcpy(v70, asc_178DD6);
  }
  if ( (v117 & 8) != 0 )
  {
    v105 = v114;
    v71 = (char *)v114 - 1;
    do
      ++v71;
    while ( *v71 );
    strcpy(v71, aX120);
    v72 = (char *)v105 - 1;
    do
      ++v72;
    while ( *v72 );
    strcpy(v72, (char *)off_17EEBA);
    v73 = (char *)v105 - 1;
    do
      ++v73;
    while ( *v73 );
    strcpy(v73, aX250);
    v74 = (char *)v105 - 1;
    do
      ++v74;
    while ( *v74 );
    strcpy(v74, a1_0);
    v75 = (char *)v105 - 1;
    do
      ++v75;
    while ( *v75 );
    strcpy(v75, aX312);
    if ( (byte_199EF6 & 8) != 0 )
      v76 = asc_178DF3;
    else
      v76 = a1_0;
    v77 = (char *)v105 - 1;
    do
      ++v77;
    while ( *v77 );
    strcpy(v77, v76);
    v78 = (char *)v114 - 1;
    do
      ++v78;
    while ( *v78 );
    strcpy(v78, asc_178DD6);
  }
  if ( (v117 & 4) != 0 )
  {
    v106 = v114;
    v79 = (char *)v114 - 1;
    do
      ++v79;
    while ( *v79 );
    strcpy(v79, aX120);
    v80 = (char *)v106 - 1;
    do
      ++v80;
    while ( *v80 );
    strcpy(v80, (char *)off_17EE5B);
    v81 = (char *)v106 - 1;
    do
      ++v81;
    while ( *v81 );
    strcpy(v81, aX250);
    v82 = (char *)v106 - 1;
    do
      ++v82;
    while ( *v82 );
    strcpy(v82, a1_0);
    v83 = (char *)v106 - 1;
    do
      ++v83;
    while ( *v83 );
    strcpy(v83, aX312);
    if ( (byte_199EF6 & 4) != 0 )
      v84 = asc_178DF3;
    else
      v84 = a1_0;
    v85 = (char *)v106 - 1;
    do
      ++v85;
    while ( *v85 );
    strcpy(v85, v84);
    v86 = (char *)v114 - 1;
    do
      ++v86;
    while ( *v86 );
    strcpy(v86, asc_178DD6);
  }
  if ( a5 <= 0 )
  {
    if ( a5 >= 0 )
    {
      v109 = v114;
      v93 = (char *)v114 - 1;
      do
        ++v93;
      while ( *v93 );
      strcpy(v93, asc_178E12);
      v94 = (char *)v109 - 1;
      do
        ++v94;
      while ( *v94 );
      strcpy(v94, byte_178E15);
      v89 = v109;
      v90 = 103;
    }
    else
    {
      v108 = v114;
      v91 = (char *)v114 - 1;
      do
        ++v91;
      while ( *v91 );
      strcpy(v91, asc_178E12);
      v92 = (char *)v108 - 1;
      do
        ++v92;
      while ( *v92 );
      strcpy(v92, byte_178E15);
      v89 = v108;
      v90 = 102;
    }
  }
  else
  {
    v107 = v114;
    v87 = (char *)v114 - 1;
    do
      ++v87;
    while ( *v87 );
    strcpy(v87, asc_178E12);
    v88 = (char *)v107 - 1;
    do
      ++v88;
    while ( *v88 );
    strcpy(v88, byte_178E15);
    v89 = v107;
    v90 = 101;
  }
  LoadKenText_58F1E(v90, v110, 80);
  v95 = (char *)v89 - 1;
  do
    ++v95;
  while ( *v95 );
  strcpy(v95, v110);
  return result;
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 17ED2B: using guessed type _UNKNOWN *off_17ED2B;
// 17ED3E: using guessed type _UNKNOWN *off_17ED3E;
// 17EE5B: using guessed type _UNKNOWN *off_17EE5B;
// 17EEBA: using guessed type _UNKNOWN *off_17EEBA;
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 18003E: using guessed type _UNKNOWN *off_18003E;
// 192844: using guessed type int dword_192844;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199878: using guessed type int16_t combatColony_199878;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 19999A: using guessed type int16_t numStars_19999A;
// 199EF6: using guessed type char byte_199EF6;


//----- (000416CF) --------------------------------------------------------
char *sub_416CF(int16_t *a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v6; // di
  int16_t v7; // cx
  int16_t v8; // ax
  int16_t v9; // ax
  int16_t v10; // si
  char *v11; // eax
  int16_t v12; // ax
  int16_t v13; // bx
  int v14; // ebx
  char v15; // al
  int v16 = 0; // eax
  int v17; // eax
  int16_t v18; // bx
  int16_t i; // bx
  int v20; // eax
  int v21; // eax
  int v22; // ebx
  int16_t v23; // di
  int v24; // eax
  int v25; // ebx
  int v26; // edx
  int16_t v27; // ax
  _WORD *v28; // ebx
  int v29; // eax
  int v30; // edx
  int16_t v31; // ax
  int v32; // ebx
  int16_t v33; // ax
  int v34; // ebx
  int16_t v35; // ax
  int v36; // edx
  int v37; // eax
  int v38; // ebx
  char *result; // eax
  int16_t v40; // cx
  int v41; // ebx
  char v42; // al
  int v43; // eax
  int16_t v44; // ax
  char v45; // al
  int v46; // eax
  char v47; // al
  int v48; // eax
  int v52; // [esp+10h] [ebp-48h]
  int v53; // [esp+14h] [ebp-44h]
  int16_t v54; // [esp+20h] [ebp-38h]
  int v55; // [esp+24h] [ebp-34h]
  char *v56; // [esp+28h] [ebp-30h]
  int16_t v57; // [esp+2Ch] [ebp-2Ch]
  int16_t v58; // [esp+30h] [ebp-28h]
  int16_t v59; // [esp+34h] [ebp-24h]
  int16_t v60; // [esp+38h] [ebp-20h]
  int16_t v61; // [esp+3Ch] [ebp-1Ch]
  int16_t v62; // [esp+40h] [ebp-18h]
  int16_t v63; // [esp+44h] [ebp-14h]
  int16_t v64; // [esp+48h] [ebp-10h]
  int16_t v65; // [esp+4Ch] [ebp-Ch]
  int16_t v66; // [esp+50h] [ebp-8h]
  int16_t v67; // [esp+54h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v60 = 0;
  v67 = 0;
  v64 = 0;
  v66 = 0;
  v6 = 0;
  if ( a2 )
    v7 = ships_197F9C[*a1].owner;
  else
    v7 = (int8_t)colonies_192B18[combatColony_199878].owner;
  v8 = sub_56B26(v7);   /* wave 182: result was dropped */
  v59 = v8;
  v9 = GetBestWeapon_568EB(v7);   /* wave 182: result was dropped */
  v10 = v9;
  v57 = GetBestKnownWeapon_56CA2(v7);
  v58 = GetBestShield_5679E(v7);
  LOWORD(v11) = GetPlayerComputerRating_5EB39(v7);
  v56 = v11;
  v55 = 10 * (GetBestDrive_56726(v7) - 1);
  if ( v7 < 8 )
    LOWORD(v55) = players_197F98[v7].traits[6] + (_WORD)v55;
  v12 = GetBestArmor_5685F(v7);   /* wave 182: result was dropped */
  v63 = 0;
  v62 = *(int16_t *)((char *)&word_17F642 + 15 * v12);
  while ( v63 < a2 )
  {
    v13 = a1[v63];
    v61 = v13;
    v53 = 129 * v13;
    if ( !*(_BYTE *)(v53 + ((uint8_t*)ships_197F9C) + 17) )
    {
      v65 = *(uint8_t *)(v53 + ((uint8_t*)ships_197F9C) + 16);
      v54 = sub_56D3A(v7, v65);
      UpgradeShipToBestParts_5794B(v13);
      v14 = dword_192844 + 33 * numCombatUnits_1998C0;
      v15 = *(_BYTE *)(v53 + ((uint8_t*)ships_197F9C) + 99);
      *(_BYTE *)(v14 + 6) = 0;
      *(_WORD *)(v14 + 4) = -1;
      *(_BYTE *)v14 = v15;
      *(_WORD *)(v14 + 13) = v10;
      *(_WORD *)(v14 + 2) = v61;
      *(_BYTE *)(v14 + 1) = v65;
      *(_WORD *)(v14 + 11) = v59;
      *(_WORD *)(v14 + 15) = v57;
      *(_WORD *)(v14 + 17) = v54;
      *(_WORD *)(v14 + 9) = v58;
      if ( *(_BYTE *)v14 > 9u )
        LOWORD(v16) = word_180038[18 * v65];
      else
        v16 = word_180038[18 * v65] * (v62 + 100) / 100;
      *(_WORD *)(v14 + 29) = v16;
      v17 = 33 * numCombatUnits_1998C0 + dword_192844;
      *(_WORD *)(v17 + 19) = 0;
      v18 = word_180036[18 * v65];
      *(_WORD *)(v17 + 27) = 0;
      *(_WORD *)(v17 + 25) = 0;
      *(_WORD *)(v17 + 23) = (_WORD)v56;
      *(_WORD *)(v17 + 21) = v55 + v18;
      for ( i = 0; i < 39; ++i )
      {
        v52 = 129 * v61;
        if ( (uint16_t)GetBit_1276F0(v52 + ((uint8_t*)ships_197F9C) + 23, i)
          && !(uint16_t)GetBit_1276F0(v52 + ((uint8_t*)ships_197F9C) + 118, i) )
        {
          v20 = 47 * i;
          switch ( byte_17EF0C[v20] )
          {
            case 1:
              if ( *(int16_t *)((char *)&word_17EF0D + 47 * i) > v60 )
                v60 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
              continue;
            case 2:
              goto LABEL_51;
            case 3:
              if ( *(int16_t *)((char *)&word_17EF0D + 47 * i) > v66 )
                v66 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
              continue;
            case 4:
              goto LABEL_44;
            case 5:
              if ( *(int16_t *)((char *)&word_17EF0D + 47 * i) > v64 )
                v64 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
              continue;
            case 6:
              if ( *(int16_t *)((char *)&word_17EF0D + 47 * i) > v66 )
                v66 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
              v20 = 47 * i;
LABEL_44:
              if ( v6 < *(int16_t *)((char *)&word_17EF0D + v20) )
                v6 = *(int16_t *)((char *)&word_17EF0D + v20);
              break;
            case 7:
              if ( *(int16_t *)((char *)&word_17EF0D + 47 * i) > v64 )
                v64 = *(int16_t *)((char *)&word_17EF0D + 47 * i);
              v20 = 47 * i;
LABEL_51:
              if ( *(int16_t *)((char *)&word_17EF0D + v20) > v67 )
                v67 = *(int16_t *)((char *)&word_17EF0D + v20);
              break;
            default:
              continue;
          }
        }
      }
      v21 = 33 * numCombatUnits_1998C0 + dword_192844;
      *(_WORD *)(v21 + 21) += a3 + v66;
      *(_WORD *)(v21 + 27) += a4 + v64;
      *(_WORD *)(v21 + 23) += a5 + v60;
      *(_WORD *)(v21 + 25) += a4 + v67;
      v22 = 129 * v61 + ((uint8_t*)ships_197F9C);
      *(_WORD *)(v21 + 19) += v6;
      *(_WORD *)(v21 + 7) = *(_WORD *)(v22 + 116);
      LOWORD(v22) = *(_WORD *)(v22 + 125);
      ++numCombatUnits_1998C0;
      *(_WORD *)(v21 + 31) = v22;
    }
    ++v63;
  }
  v23 = sub_56D3A(v7, 5);
  v24 = dword_192844;
  *(_BYTE *)(dword_192844 + 1) = 4;
  *(_WORD *)(v24 + 2) = -1;
  *(_WORD *)(v24 + 4) = -1;
  *(_WORD *)(v24 + 31) = 0;
  *(_WORD *)(v24 + 29) = 0;
  *(_WORD *)(v24 + 11) = 0;
  *(_WORD *)(v24 + 13) = 0;
  *(_WORD *)(v24 + 15) = 0;
  *(_WORD *)(v24 + 17) = 0;
  *(_WORD *)(v24 + 19) = 0;
  v25 = combatColony_199878;
  *(_WORD *)(v24 + 21) = 0;
  if ( v25 == -1 || v7 != combatDefender_19988E )
  {
    result = (char *)dword_192844;
    *(_BYTE *)(dword_192844 + 6) = 2;
  }
  else
  {
    v26 = (uint8_t*)colonies_192B18;
    LOBYTE(v26) = colonies_192B18[v25].owner;
    *(_BYTE *)v24 = v26;
    v27 = sub_42371(v24, v26);
    v28 = (_WORD *)dword_192844;
    *(_WORD *)(dword_192844 + 29) = v27;
    v29 = 361 * combatColony_199878;
    v30 = (uint8_t*)colonies_192B18;
    v28[1] = -1;
    if ( *(_BYTE *)(v30 + v29 + 338) )
    {
      v31 = 10 * *(_WORD *)((char *)v28 + 21);
      *(_WORD *)((char *)v28 + 19) += 10;
      *(_WORD *)((char *)v28 + 21) = v31;
    }
    if ( colonies_192B18[combatColony_199878].buildings[23] )
    {
      v32 = dword_192844;
      v33 = 30 * *(_WORD *)(dword_192844 + 21);
      *(_WORD *)(dword_192844 + 19) += 30;
      *(_WORD *)(v32 + 21) = v33;
    }
    if ( colonies_192B18[combatColony_199878].buildings[24] )
    {
      v34 = dword_192844;
      v35 = 20 * *(_WORD *)(dword_192844 + 21);
      *(_WORD *)(dword_192844 + 19) += 20;
      *(_WORD *)(v34 + 21) = v35;
    }
    v36 = 361 * combatColony_199878;
    v37 = dword_192844;
    v38 = (uint8_t*)colonies_192B18;
    *(_WORD *)(dword_192844 + 11) = 0;
    if ( *(_BYTE *)(v36 + v38 + 336) )
    {
      ++byte_199EF6;
      *(_WORD *)(v37 + 11) = v59;
    }
    if ( colonies_192B18[combatColony_199878].buildings[47] )
    {
      byte_199EF6 += 8;
      *(_WORD *)(dword_192844 + 17) = v23;
    }
    if ( colonies_192B18[combatColony_199878].buildings[27] )
    {
      byte_199EF6 += 2;
      *(_WORD *)(dword_192844 + 13) = v10;
    }
    if ( colonies_192B18[combatColony_199878].buildings[42] )
      byte_199EF6 += 4;
    if ( byte_199EF6 )
      *(_BYTE *)(dword_192844 + 6) = 0;
    else
      *(_BYTE *)(dword_192844 + 6) = 2;
    result = (char *)((uint8_t*)colonies_192B18 + 361 * combatColony_199878);
    v40 = numCombatUnits_1998C0 + 1;
    if ( result[350] )
    {
      v41 = dword_192844 + 33 * numCombatUnits_1998C0;
      v42 = *result;
      *(_WORD *)(v41 + 2) = -1;
      *(_BYTE *)(v41 + 1) = 6;
      *(_BYTE *)(v41 + 6) = 0;
      *(_WORD *)(v41 + 4) = -1;
      *(_BYTE *)v41 = v42;
      *(_WORD *)(v41 + 13) = v10;
      *(_WORD *)(v41 + 17) = v23;
      *(_WORD *)(v41 + 11) = v59;
      *(_WORD *)(v41 + 15) = v57;
      *(_WORD *)(v41 + 9) = v58;
      v43 = word_180110 * (v62 + 100) / 100;
      *(_WORD *)(v41 + 19) = 0;
      *(_WORD *)(v41 + 29) = v43;
      v44 = word_18010E;
LABEL_56:
      *(_WORD *)(v41 + 31) = 0;
      *(_WORD *)(v41 + 21) = v44;
      result = v56;
      numCombatUnits_1998C0 = v40;
      *(_WORD *)(v41 + 23) = (_WORD)v56;
      return result;
    }
    if ( result[318] )
    {
      v41 = dword_192844 + 33 * numCombatUnits_1998C0;
      v45 = *result;
      *(_WORD *)(v41 + 2) = -1;
      *(_BYTE *)(v41 + 1) = 7;
      *(_BYTE *)(v41 + 6) = 0;
      *(_WORD *)(v41 + 4) = -1;
      *(_BYTE *)v41 = v45;
      *(_WORD *)(v41 + 13) = v10;
      *(_WORD *)(v41 + 17) = v23;
      *(_WORD *)(v41 + 11) = v59;
      *(_WORD *)(v41 + 15) = v57;
      *(_WORD *)(v41 + 9) = v58;
      v46 = word_180134 * (v62 + 100) / 100;
      *(_WORD *)(v41 + 19) = 0;
      *(_WORD *)(v41 + 29) = v46;
      v44 = word_180132;
      goto LABEL_56;
    }
    if ( result[351] )
    {
      v41 = dword_192844 + 33 * numCombatUnits_1998C0;
      v47 = *result;
      *(_WORD *)(v41 + 2) = -1;
      *(_BYTE *)(v41 + 1) = 8;
      *(_BYTE *)(v41 + 6) = 0;
      *(_WORD *)(v41 + 4) = -1;
      *(_BYTE *)v41 = v47;
      *(_WORD *)(v41 + 13) = v10;
      *(_WORD *)(v41 + 17) = v23;
      *(_WORD *)(v41 + 11) = v59;
      *(_WORD *)(v41 + 15) = v57;
      *(_WORD *)(v41 + 9) = v58;
      v48 = word_180158 * (v62 + 100) / 100;
      *(_WORD *)(v41 + 19) = 0;
      *(_WORD *)(v41 + 29) = v48;
      v44 = word_180156;
      goto LABEL_56;
    }
  }
  return result;
}
// 17EF0D: using guessed type int16_t word_17EF0D;
// 17F642: using guessed type int16_t word_17F642;
// 180036: using guessed type int16_t word_180036[];
// 180038: using guessed type int16_t word_180038[];
// 18010E: using guessed type int16_t word_18010E;
// 180110: using guessed type int16_t word_180110;
// 180132: using guessed type int16_t word_180132;
// 180134: using guessed type int16_t word_180134;
// 180156: using guessed type int16_t word_180156;
// 180158: using guessed type int16_t word_180158;
// 192844: using guessed type int dword_192844;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199878: using guessed type int16_t combatColony_199878;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 199EF6: using guessed type char byte_199EF6;


//----- (00041E22) --------------------------------------------------------
void sub_41E22(int a1)
{
  int16_t v0; // bx
  int16_t v1; // di
  int16_t v2; // [esp+0h] [ebp-8h]

  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  v2 = a1;   /* wave 184: spilled by `push eax` after enter */
  v0 = 1;
  v1 = 0;
  while ( 1 )
  {
    if ( *(_BYTE *)(*(int16_t *)((char *)&word_17F63E + 15 * v0) + (uint8_t*)players_197F98 + 3753 * v2 + 279) == 3
      && (uint8_t)byte_17F646[15 * v0] > v1 )
    {
      v1 = (uint8_t)byte_17F646[15 * v0];
    }
    v0 += 2;
    if ( v0 >= 7 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x41E82 je epilog funkce */
  }
}
// 17F63E: using guessed type int16_t word_17F63E;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00041E88) --------------------------------------------------------
int16_t sub_41E88( int a1)
{
  int16_t v1; // bx
  int16_t v2; // si
  int16_t i; // dx
  uint8_t *v4; // eax
  int v5; // eax
  _WORD v7[503]; // [esp+0h] [ebp-3EEh]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 0;
  v2 = *(uint8_t *)(dword_192844 + 33 * a1);
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    v4 = (uint8_t *)(33 * i + dword_192844);
    if ( *v4 != v2 && !v4[6] )
    {
      v5 = v1++;
      v7[v5 + 1] = i;
    }
  }
  if ( v1 )
    return v7[Random_1247A0(v1)];
  if ( v2 != combatAttacker_1998AC || combatColony_199878 == -1 || *(_BYTE *)(dword_192844 + 6) )
    return -1;
  return 0;
}
// 192844: using guessed type int dword_192844;
// 199878: using guessed type int16_t combatColony_199878;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (00041F20) --------------------------------------------------------
int sub_41F20( int a1)
{
  int v1; // ecx
  int v2; // edx
  int16_t v3; // si
  int16_t v4; // di
  uint8_t *v5; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = -1;
  v2 = 1;
  v3 = 0;
  v4 = *(uint8_t *)(dword_192844 + 33 * a1);
  while ( (int16_t)v2 < numCombatUnits_1998C0 )
  {
    v5 = (uint8_t *)(33 * (int16_t)v2 + dword_192844);
    if ( *v5 != v4 && !v5[6] && (int16_t)(*(_WORD *)(v5 + 29) - *(_WORD *)(v5 + 31)) > v3 )
    {
      v1 = v2;
      v3 = *(_WORD *)(v5 + 29) - *(_WORD *)(v5 + 31);
    }
    ++v2;
  }
  return v1;
}
// 192844: using guessed type int dword_192844;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (00041F80) --------------------------------------------------------
void sub_41F80( int a1, int a2)
{
  int16_t v3; // cx
  int v4; // ebx
  int v5; // edx
  int16_t v6; // bx
  int16_t v7; // di
  int v8 = 0; // eax
  int v9; // edi
  _BYTE *v10; // eax
  int v11; // eax
  int v12; // [esp+4h] [ebp-10h]
  int v13; // [esp+Ch] [ebp-8h]
  int16_t v14; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = a2;
  v4 = 33 * a2;
  v5 = 33 * a1;
  v6 = *(_WORD *)(v4 + dword_192844 + 19);
  v7 = *(_WORD *)(v5 + dword_192844 + 11);
  LOWORD(v8) = sub_57651(*(uint8_t *)(v5 + dword_192844 + 1));
  v13 = v8;
  if ( v7 > 0 && (int16_t)v8 > 0 )
  {
    if ( g_orion150 )   /* 1.50 041FCC: the byte +0Dh of the weapon (ground combat) */
      v9 = (uint8_t)byte_17F80F[28 * v7 + 13];
    else
    LOWORD(v9) = word_17F819[14 * v7];
    if ( *(int16_t *)(v5 + dword_192844 + 27) > 0 )
      v9 = (int16_t)v9 * (*(int16_t *)(v5 + dword_192844 + 27) + 100) / 100;
    v12 = 33 * a1;
    if ( *(_BYTE *)(v12 + dword_192844) >= 8u )
    {
      v6 -= 70;
    }
    else
    {
      v10 = (_BYTE *)((uint8_t*)players_197F98 + 3753 * *(uint8_t *)(v12 + dword_192844));
      if ( v10[439] == 3 )
      {
        v6 -= 70;
      }
      else if ( v10[395] == 3 )
      {
        v6 -= 40;
      }
      else if ( v10[460] == 3 )
      {
        v6 -= 20;
      }
    }
    do
    {
      v14 = Random_1247A0(0x64u);
      if ( v14 > 95 )
        v14 = 1000;
      if ( v6 <= v14 )
      {
        sub_40C2A(v3, v9);
        v11 = dword_192844 + 33 * v3;
        if ( *(_WORD *)(v11 + 31) >= *(_WORD *)(v11 + 29) )
        {
          *(_BYTE *)(v11 + 6) = 1;
          v3 = sub_41E88(a1);
        }
      }
      --v13;
    }
    while ( (int16_t)v13 > 0 && v3 != -1 );
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x3FEEC je epilog funkce */
}
// 17F819: using guessed type int16_t word_17F819[];
// 192844: using guessed type int dword_192844;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000420C0) --------------------------------------------------------
int sub_420C0( int a1)
{
  int result; // eax
  int16_t v2; // dx
  int v3; // ebx
  int v4; // eax
  int16_t v5; // cx
  int16_t v6; // si
  int16_t v7; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = dword_192844 + 33 * a1;
  v3 = 36 * *(uint8_t *)(result + 1);
  v2 = *(_WORD *)(result + 15);
  LOWORD(v3) = *(int16_t *)((char *)word_180034 + v3);
  if ( v2 > 0 && (int16_t)v3 > 0 )
  {
    v4 = 14 * v2;
    v5 = g_orion150 ? (uint8_t)byte_17F80F[2 * v4 + 12] : word_17F817[v4];   /* 1.50 0420F2: bytes +0Ch, +0Dh */
    v6 = g_orion150 ? (uint8_t)byte_17F80F[2 * v4 + 13] : word_17F819[v4];   /* 1.50 0420F9 */
    do
    {
      v7 = Random_1247A0(v6 - v5 + 1);
      sub_40C2A(0, v5 + v7 - 1);
      result = dword_192844;
      if ( *(_WORD *)(dword_192844 + 31) >= *(_WORD *)(dword_192844 + 29) )
        *(_BYTE *)(dword_192844 + 6) = 1;
      --v3;
    }
    while ( (int16_t)v3 > 0 );
  }
  return result;
}
// 17F817: using guessed type int16_t word_17F817[];
// 17F819: using guessed type int16_t word_17F819[];
// 180034: using guessed type int16_t word_180034[];
// 192844: using guessed type int dword_192844;


//----- (0004213B) --------------------------------------------------------
int sub_4213B( int a1)
{
  int16_t i; // bx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  for ( i = 0; i < 4; ++i )
    result = sub_40C2A(a1, word_17FC41);
  return result;
}
// 17FC41: using guessed type int16_t word_17FC41;


//----- (0004215C) --------------------------------------------------------
void sub_4215C( int a1, int a2)
{
  int v4; // edx
  int16_t v5; // cx
  int v6 = 0; // eax
  int v7; // ebx
  int v8; // eax
  int v9; // eax
  int16_t v10; // ax
  int v11; // [esp+0h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = 33 * a1;
  v5 = *(_WORD *)(v4 + dword_192844 + 17);
  LOWORD(v6) = sub_5765D(*(uint8_t *)(v4 + dword_192844 + 1));
  v7 = v6;
  if ( v5 == 37 )
  {
    v8 = ((int16_t)v6 + 1) / 2;
  }
  else
  {
    if ( v5 != 38 )
    {
LABEL_6:
      if ( v5 > 0 && (int16_t)v7 > 0 )
      {
        do
        {
          v9 = 14 * v5;
          v11 = g_orion150 ? (uint8_t)byte_17F80F[2 * v9 + 12] : word_17F817[v9];   /* 1.50 0421BF: bytes +0Ch, +0Dh */
          v10 = Random_1247A0((g_orion150 ? (uint8_t)byte_17F80F[2 * v9 + 13] : word_17F819[v9]) - v11 + 1);   /* 1.50 0421C6 */
          sub_40C2A(a2, v11 + v10 - 1);
          if ( *(_BYTE *)(33 * a2 + dword_192844 + 6) == 1 )
            a2 = sub_41E88(a1);
          --v7;
        }
        while ( (int16_t)v7 > 0 && a2 != -1 );
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x3FEEC je epilog funkce */
    }
    v8 = ((int16_t)v6 + 3 - (__CFSHL__(((int16_t)v6 + 3) >> 31, 2) + 4 * (((int16_t)v6 + 3) >> 31))) >> 2;
  }
  v7 = v8;
  goto LABEL_6;
}
// 17F817: using guessed type int16_t word_17F817[];
// 17F819: using guessed type int16_t word_17F819[];
// 192844: using guessed type int dword_192844;


//----- (0004221F) --------------------------------------------------------
void sub_4221F( int a1, int a2)
{
  int16_t v3; // bx
  int v4; // eax
  int16_t v5; // dx
  int v6; // edi
  int v7; // eax
  int v8; // ecx
  int v9; // eax
  int16_t v10; // ax
  int v11; // [esp+8h] [ebp-Ch]
  int v12; // [esp+8h] [ebp-Ch]
  int v13; // [esp+Ch] [ebp-8h]
  int16_t v14; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = a2;
  v4 = dword_192844 + 33 * a1;
  v6 = 36 * *(uint8_t *)(v4 + 1);
  v11 = 33 * a2;
  v5 = *(_WORD *)(v4 + 13);
  v14 = 40 - (*(_WORD *)(v4 + 23) - *(_WORD *)(v11 + dword_192844 + 21));
  LOWORD(v6) = *(int16_t *)((char *)word_18002E + v6);
  if ( v14 > 95 )
    v14 = 95;
  if ( v5 > 0 && (int16_t)v6 > 0 )
  {
    v7 = 14 * v5;
    v8 = g_orion150 ? (uint8_t)byte_17F80F[2 * v7 + 12] : word_17F817[v7];   /* 1.50 042293: bytes +0Ch, +0Dh */
    v13 = g_orion150 ? (uint8_t)byte_17F80F[2 * v7 + 13] : word_17F819[v7];   /* 1.50 04229A */
    v9 = dword_192844 + 33 * a1;
    if ( *(int16_t *)(v9 + 25) > 0 )
    {
      v12 = *(int16_t *)(v9 + 25) + 100;
      v8 = v8 * v12 / 100;
      v13 = v12 * v13 / 100;
    }
    do
    {
      if ( (int16_t)Random_1247A0(0x64u) >= v14 )
      {
        v10 = Random_1247A0(v13 - v8 + 1);
        sub_40C2A(v3, v8 + v10 - 1);
        if ( *(_BYTE *)(33 * v3 + dword_192844 + 6) == 1 )
          v3 = sub_41E88(a1);
      }
      --v6;
    }
    while ( (int16_t)v6 > 0 && v3 != -1 );
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x3FEEC je epilog funkce */
}
// 17F817: using guessed type int16_t word_17F817[];
// 17F819: using guessed type int16_t word_17F819[];
// 18002E: using guessed type int16_t word_18002E[];
// 192844: using guessed type int dword_192844;


//----- (00042371) --------------------------------------------------------
int sub_42371(int a1, int a2)
{
  int16_t i; // ax
  _BOOL2 v3; // bx

  LOWORD(a2) = colonies_192B18[combatColony_199878].tanks
             + colonies_192B18[combatColony_199878].soldiers
             + colonies_192B18[combatColony_199878].population;
  for ( i = 0; i < 49; ++i )
  {
    if ( *(_BYTE *)(361 * combatColony_199878 + (uint8_t*)colonies_192B18 + i + 310) )
    {
      v3 = (_BYTE)i == 8;
      if ( (_BYTE)i == 40 )
        v3 = 1;
      if ( (_BYTE)i == 41 )
        v3 = 1;
      if ( !v3 )
        ++a2;
    }
  }
  return 40 * a2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199878: using guessed type int16_t combatColony_199878;


//----- (000423F6) --------------------------------------------------------
void sub_423F6(int a1)
{
  int v1; // eax
  int v2; // ebx
  _BYTE v3[76]; // [esp+0h] [ebp-4Ch] BYREF

  MemClear_127776(v3, 0x49u);
  if ( *(_BYTE *)(dword_192844 + 6) <= 1u && *(int16_t *)(dword_192844 + 31) / 40 > 0 && combatColony_199878 != -1 )
  {
    v3[1] = combatColony_199878;
    v3[0] = combatAttacker_1998AC;
    if ( *(int16_t *)(dword_192844 + 31) / 40 > 0 && (byte_199EF6 & 4) != 0 )
    {
      byte_199EF6 ^= 4u;
      RemoveColonyBuilding_145EA(combatColony_199878, 0x2Au, a1);
      *(_WORD *)(dword_192844 + 31) -= 40;
    }
    if ( *(int16_t *)(dword_192844 + 31) / 40 > 0 && (byte_199EF6 & 1) != 0 )
    {
      byte_199EF6 ^= 1u;
      RemoveColonyBuilding_145EA(combatColony_199878, 0x1Au, a1);
      *(_WORD *)(dword_192844 + 31) -= 40;
    }
    if ( *(int16_t *)(dword_192844 + 31) / 40 > 0 && (byte_199EF6 & 2) != 0 )
    {
      byte_199EF6 ^= 2u;
      RemoveColonyBuilding_145EA(combatColony_199878, 0x1Bu, a1);
      v1 = dword_192844;
      *(_WORD *)(dword_192844 + 19) -= 10;
      *(_WORD *)(v1 + 31) -= 40;
    }
    if ( *(int16_t *)(dword_192844 + 31) / 40 > 0 && (byte_199EF6 & 8) != 0 )
    {
      byte_199EF6 ^= 8u;
      RemoveColonyBuilding_145EA(combatColony_199878, 0x2Fu, a1);
      *(_WORD *)(dword_192844 + 31) -= 40;
    }
    v2 = dword_192844;
    *(int16_t *)(dword_192844 + 31) %= 40;
    if ( !byte_199EF6 && !*(_BYTE *)(v2 + 6) )
      *(_BYTE *)(v2 + 6) = 1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x41F1A je epilog funkce */
}
// 192844: using guessed type int dword_192844;
// 199878: using guessed type int16_t combatColony_199878;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 199EF6: using guessed type char byte_199EF6;


//----- (0004257E) --------------------------------------------------------
int sub_4257E(int16_t *a1, int a2, int a3)
{
  int16_t i; // cx
  int16_t j; // bx

  combatColony_199878 = a3;
  dword_192844 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 16501);
  combatAttacker_1998AC = ships_197F9C[*a1].owner;
  word_1998BE = 0;
  numCombatUnits_1998C0 = 1;
  word_1998A2 = a2;
  combatDefender_19988E = (int8_t)colonies_192B18[combatColony_199878].owner;
  byte_199EF6 = 0;
  sub_416CF(a1, a2, 0, 0, 0, 0);
  sub_416CF(a1, 0, 0, 0, 0, 0);
  for ( i = 0; i < 3; ++i )
  {
    for ( j = 1; j < numCombatUnits_1998C0; ++j )
    {
      sub_41F80(j, 0);
      sub_4221F(j, 0);
      sub_420C0(j);
      if ( *(int16_t *)(dword_192844 + 31) > 30000 )
      {
        i = 6;
        break;
      }
    }
  }
  return *(int16_t *)(dword_192844 + 31) / 40;
}
// 192844: using guessed type int dword_192844;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F9C: using guessed type int ships_197F9C;
// 199878: using guessed type int16_t combatColony_199878;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998A2: using guessed type int16_t word_1998A2;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998BE: using guessed type int16_t word_1998BE;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 199EF6: using guessed type char byte_199EF6;


//----- (0004267B) --------------------------------------------------------
void sub_4267B(int a1)
{
  int16_t v2; // si
  int16_t v3; // dx
  int16_t v4; // bx
  _BYTE *v5; // eax
  int v6; // eax
  int16_t v7; // ax
  int16_t v8[500]; // [esp+0h] [ebp-3ECh] BYREF
  int v9; // [esp+3E8h] [ebp-4h]

  MemClear_127776(byte_199B5A, 0x49u);
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    v4 = planets_1930D4[colonies_192B18[*(uint8_t *)(a1 + 1)].planet].star;
    v9 = 129 * v2;
    v5 = (_BYTE *)(v9 + ((uint8_t*)ships_197F9C));
    if ( v4 == *(_WORD *)(v9 + ((uint8_t*)ships_197F9C) + 101) && !v5[17] && !v5[100] && v5[99] == *(_BYTE *)a1 )
    {
      v6 = v3++;
      v8[v6] = v2;
    }
    if ( ++v2 >= 500 )
    {
      if ( byte_199CB4 == 1 )
      {
        v7 = sub_4257E(v8, v3, *(uint8_t *)(a1 + 1));
        *(_BYTE *)(a1 + 2) = 1;
        *(_BYTE *)(a1 + 5) = 0;
        *(_WORD *)(a1 + 6) = 0;
        *(_WORD *)(a1 + 3) = v7;
      }
      else
      {
        sub_42781(v8, v3, a1);
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x41F1A je epilog funkce */
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199B5A: using guessed type _BYTE byte_199B5A[2];
// 199CB4: using guessed type char byte_199CB4;


//----- (00042744) --------------------------------------------------------
int sub_42744(int16_t *a1, int16_t *a2)
{
  int v3; // eax
  uint8_t v4; // bl

  v3 = ((uint8_t*)ships_197F9C) + 129 * *a2;
  v4 = ships_197F9C[*a1].design.size;
  if ( v4 == *(_BYTE *)(v3 + 16) )
    return 0;
  if ( v4 >= *(_BYTE *)(v3 + 16) )
    return -1;
  return 1;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (00042781) --------------------------------------------------------
_DWORD *sub_42781(int16_t *a1, int a2, int a3)
{
  int16_t v5; // ax
  int16_t i; // bx
  int v7; // edx
  int v8; // eax
  int v9; // eax
  int16_t v10; // di
  int16_t v11; // bx
  int v12; // ecx
  int16_t v13; // ax
  int16_t v14; // ax
  int16_t v15; // ax
  int16_t j; // bx
  int16_t k; // dx
  int v18; // eax
  char v19; // cl
  int16_t m; // di
  int v21; // eax
  int v22; // edx
  int v24; // [esp+0h] [ebp-8h]

  word_1998F6 = 0;
  v5 = *(uint8_t *)(a3 + 1);
  numCombatUnits_1998C0 = 1;
  combatColony_199878 = v5;
  MarkBlock_1112EC(mainPool_192ED4, 65730);
  combatUnits_192864 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 65730);
  MemClear_127776((_BYTE *)combatUnits_192864, 0x100C2u);
  combatMissiles_192B14 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 7800);
  MemClear_127776((_BYTE *)combatMissiles_192B14, 0x1E78u);
  if ( g_orion150 )   /* 1.50 042804, 042808: the byte 0 of a3, then sub_1E4282 */
    Hook150_1E4282(*(char *)(intptr_t)a3);
  else
  combatAttacker_1998AC = ships_197F9C[*a1].owner;
  combatDefender_19988E = (int8_t)colonies_192B18[combatColony_199878].owner;
  qsort(a1, a2, 2, sub_42744);   /* vlna 84: komparator z asm */
  for ( i = 0; i < a2; ++i )
  {
    if ( !ships_197F9C[a1[i]].design.type )
    {
      sub_4954A(a1[i], numCombatUnits_1998C0);
      v7 = 313 * numCombatUnits_1998C0;
      v8 = combatUnits_192864;
      *(_BYTE *)(v7 + combatUnits_192864 + 33) = 0;
      ++numCombatUnits_1998C0;
      *(_BYTE *)(v7 + v8 + 34) = 0;
    }
  }
  sub_4AA36(combatColony_199878, 0);
  sub_35F0A();
  v9 = combatUnits_192864;
  *(_BYTE *)(combatUnits_192864 + 33) = 0;
  v10 = 0;
  *(_BYTE *)(v9 + 34) = 0;
  while ( v10 < numCombatUnits_1998C0 )
  {
    v11 = v10;
    v12 = 313 * v10;
    v13 = sub_366DD(v10);   /* wave 184: 428C8 result */
    *(_WORD *)(v12 + combatUnits_192864 + 52) = v13;
    v14 = sub_35D0D(v10, 0);   /* wave 184: 428DD result */
    *(_WORD *)(v12 + combatUnits_192864 + 54) = v14;
    v15 = sub_35D0D(v10++, 1);   /* wave 184: 428F5 result */
    *(_WORD *)(combatUnits_192864 + v12 + 56) = v15;
    sub_4C9F6(v11);
  }
  v24 = 0;
  do
  {
    for ( j = 0; j < numCombatUnits_1998C0; ++j )
    {
      for ( k = 0; k < 8; ++k )
      {
        v18 = 313 * j + combatUnits_192864 + 11 * k;
        v19 = *(_BYTE *)(v18 + 84);
        *(_BYTE *)(v18 + 90) = 1;
        *(_BYTE *)(v18 + 91) = v19;
        if ( *(int16_t *)(v18 + 82) > 0
          && (g_orion150 ? byte_17F80F[28 * *(int16_t *)(v18 + 82)] == 2 : byte_17F80F[28 * *(int16_t *)(v18 + 82)] != 1)   /* 1.50 04295C */
          && *(int16_t *)(v18 + 88) > 0 )
          --*(_WORD *)(v18 + 88);
      }
    }
    for ( m = 1; m < numCombatUnits_1998C0; ++m )
    {
      v21 = m;
      sub_38B5E(v21, 0, 0, 0, 0, 0, 0);
    }
    ++v24;
  }
  while ( (int16_t)v24 < 10 );
  v22 = *(int16_t *)(combatUnits_192864 + 170) % (g_orion150 ? Hook150_1E42BC() : 100);   /* 1.50 0429B9: sub_1E42FE */
  *(_WORD *)(a3 + 3) = *(int16_t *)(combatUnits_192864 + 170) / (g_orion150 ? Hook150_1E42BC() : 100);
  *(_BYTE *)(a3 + 2) = byte_199B5C;
  *(_BYTE *)(a3 + 5) = byte_199B5F;
  *(_WORD *)(a3 + 6) = word_199B60;
  return ReleaseBlock_1113CC(mainPool_192ED4, v22);
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F9C: using guessed type int ships_197F9C;
// 199878: using guessed type int16_t combatColony_199878;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998F6: using guessed type int16_t word_1998F6;
// 199B5C: using guessed type char byte_199B5C;
// 199B5F: using guessed type char byte_199B5F;
// 199B60: using guessed type int16_t word_199B60;


//----- (000429EE) --------------------------------------------------------
int sub_429EE( int a1)
{
  int16_t v2; // dx
  int result; // eax

  v2 = 1;
  result = 0;
  while ( v2 < numCombatUnits_1998C0 )
  {
    if ( *(uint8_t *)(combatUnits_192864 + 313 * v2 + 74) == a1 )
      ++result;
    ++v2;
  }
  return result;
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (00042A27) --------------------------------------------------------
bool sub_42A27( int a1)
{
  int v2; // eax
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 313 * a1 + combatUnits_192864;
  v3 = 0;
  if ( !*(_BYTE *)(v2 + 36) && !*(_BYTE *)(v2 + 176) )
    return !IsCombatUnitPresent_3E563(a1);
  return v3;
}
// 192864: using guessed type int combatUnits_192864;


//----- (00042A61) --------------------------------------------------------
int sub_42A61(int a1)
{
  int16_t i; // bx
  int v2; // ecx
  uint8_t *v3; // eax

  v2 = 0;
  for ( i = 0; i < numCombatUnits_1998C0; ++i )
  {
    if ( !(uint16_t)Hook150_1E22FC(i, 37) )   /* 1.50 042A78 */
      continue;
    v3 = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * i);
    if ( !v3[176] && !v3[36] && (uint16_t)v3[32] != (uint16_t)a1 )   /* wave 184: 42A90 */
      v2 = 1;
  }
  return v2;   /* wave 184: 42AB8 mov eax, ecx */
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (00042ABF) --------------------------------------------------------
int sub_42ABF( int a1)
{
  int16_t v1; // ax
  int v2; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = *(uint8_t *)(combatUnits_192864 + 313 * a1 + 32);
  v2 = 0;
  if ( (v1 >= 8 || players_197F98[v1].objective != 100 || word_199900 == 1) && !word_1998C6 )
    return 1;
  return v2;
}
// 192864: using guessed type int combatUnits_192864;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1998C6: using guessed type int16_t word_1998C6;
// 199900: using guessed type int16_t word_199900;


//----- (00042B0F) --------------------------------------------------------
int sub_42B0F( int a1, int a2, int a3, int a4, int a5)
{
  _WORD v7[2]; // [esp+0h] [ebp-10h] BYREF
  int v8; // [esp+4h] [ebp-Ch]
  int16_t v9; // [esp+8h] [ebp-8h]
  int16_t v10; // [esp+Ah] [ebp-6h]
  int16_t v11; // [esp+Ch] [ebp-4h]
  int16_t v12; // [esp+Eh] [ebp-2h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v7[0] = combatViewX_1998F0;
  v7[1] = combatViewY_1998F2;
  v8 = GetRandomSeed_12484C();
  v12 = a5;
  v9 = a2;
  v10 = a3;
  v11 = a4;
  return NetSendMessage_F6816((int16_t)players_197F98[a1].networkPlayerId, 1000, (int)v7, 0x10u);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;


//----- (00042B70) --------------------------------------------------------
int sub_42B70( int a1)
{
  int v2; // esi
  int16_t v3; // ax
  int v4; // eax
  int result; // eax
  int v6; // ecx
  int v7; // edx
  int16_t v8; // ax
  int16_t v9; // cx
  int16_t v10; // di
  int16_t v11; // ax
  int16_t v12; // cx
  int v13; // eax
  int v14; // eax
  int16_t v15; // cx
  int v16; // eax
  char v17; // dl
  int v18; // eax
  int v19; // eax
  int v20; // eax
  char v21; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 313 * a1;
  v3 = sub_388CE((int16_t)a1);   /* 42B91 */
  v21 = v3;
  *(_BYTE *)(combatUnits_192864 + v2 + 72) = 0;
  if ( v3 )
    sub_388E7((int16_t)a1);
  v4 = combatUnits_192864 + 313 * a1;
  *(_BYTE *)(v4 + 73) = 0;
  if ( g_orion150 || *(_BYTE *)(v4 + 75) != 1 )   /* 1.50 042BBF: jmp loc_42BEC */
  {
    if ( *(_BYTE *)(v4 + 176) == 1 )
    {
      *(_WORD *)(v4 + 61) = 0;
      *(_BYTE *)(v4 + 64) = 2;
      v6 = 0;
      do
      {
        result = 313 * a1 + combatUnits_192864;
        v7 = 11 * (int16_t)v6;
        *(_BYTE *)(v7 + result + 91) = 0;
        ++v6;
        *(_BYTE *)(v7 + result + 92) = 0;
      }
      while ( (int16_t)v6 < 8 );
      return result;
    }
    v8 = 1;
    v9 = 0;
    while ( v8 < numCombatUnits_1998C0 )
    {
      if ( *(uint8_t *)(combatUnits_192864 + 313 * v8 + 74) == a1 )
        ++v9;
      ++v8;
    }
    v10 = v9;
    v11 = GetCombatUnitSpeed_4528F(a1);   /* wave 184: 42C65 result */
    v12 = v11;
    v13 = combatUnits_192864 + 313 * a1;
    *(_WORD *)(v13 + 59) = v12;
    *(_WORD *)(v13 + 61) = v12;
    if ( g_orion150 && *(int8_t *)(v13 + 64) < 4 && *(_BYTE *)(v13 + 65) && (int16_t)CombatUnitHasWorkingSystem_4B0D3(a1, 23) )   /* 1.50 042C7C, 042C81: sub_1E1E9F */
      *(_BYTE *)(v13 + 64) = 6;
    if ( *(_BYTE *)(v13 + 64) == 2 )
      *(_BYTE *)(v13 + 64) = 3;
    v14 = combatUnits_192864 + 313 * a1;
    if ( *(_BYTE *)(v14 + 64) == 6 )
      *(_BYTE *)(v14 + 64) = 7;
    v15 = 0;
    while ( 1 )
    {
      v16 = 11 * v15 + combatUnits_192864 + 313 * a1;
      if ( *(_WORD *)(v16 + 82) != 32 )
        break;
      if ( *(uint8_t *)(v16 + 84) >= v10 )
      {
        if ( g_orion150 )   /* 1.50 042CD5: sub dx, di / xor edi, edi */
        {
          v17 = *(_BYTE *)(v16 + 84) - (char)v10;
          v10 = 0;
        }
        else
        v17 = *(_BYTE *)(v16 + 84) - v21;
LABEL_27:
        *(_BYTE *)(v16 + 91) = v17;
        goto LABEL_28;
      }
      *(_BYTE *)(v16 + 91) = 0;
      v10 -= *(uint8_t *)(v16 + 84);
LABEL_28:
      v18 = 11 * v15 + 313 * a1 + combatUnits_192864;
      if ( *(char *)(v18 + 90) != -1 )
        *(_BYTE *)(v18 + 90) = 1;
      if ( CombatUnitHasWorkingSystem_4B0D3(a1, 16) )
      {
        v19 = 11 * v15 + combatUnits_192864 + 313 * a1;
        if ( !byte_17F80F[28 * *(int16_t *)(v19 + 82)] && *(_BYTE *)(v19 + 92) != 1 )
          *(_BYTE *)(v19 + 92) = 2;
      }
      if ( CombatUnitHasWorkingSystem_4B0D3(a1, 12) )
      {
        v20 = 11 * v15 + 313 * a1 + combatUnits_192864;
        if ( byte_17F80F[28 * *(int16_t *)(v20 + 82)] == 1 && *(_BYTE *)(v20 + 92) != 1 )
          *(_BYTE *)(v20 + 92) = 2;
      }
      result = combatUnits_192864 + 313 * a1 + 11 * v15;
      if ( *(int16_t *)(result + 82) > 0
        && byte_17F80F[28 * *(int16_t *)(result + 82)] == 2
        && *(int16_t *)(result + 88) > 0 )
      {
        --*(_WORD *)(result + 88);
      }
      if ( ++v15 >= 8 )
        return result;
    }
    v17 = *(_BYTE *)(v16 + 84);
    goto LABEL_27;
  }
  if ( word_1998CE )
  {
    if ( word_17D853 )
      sub_3FBFE(1);
  }
  return sub_45964(a1);
}
// 17D853: using guessed type int16_t word_17D853;
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998CE: using guessed type int16_t word_1998CE;


//----- (00042DE8) --------------------------------------------------------
void sub_42DE8()
{
  int16_t i; // cx
  int v1; // esi
  int16_t v2; // ax
  int16_t v3; // ax
  int16_t v4; // ax

  for ( i = 0; i < numCombatUnits_1998C0; ++i )
  {
    if ( i || combatColony_199878 != -1 )
    {
      v1 = 313 * i;
      if ( !*(_BYTE *)(v1 + combatUnits_192864 + 36) )
      {
        v2 = sub_366DD(i);   /* wave 184: 42E1A result */
        *(_WORD *)(v1 + combatUnits_192864 + 52) = v2;
        v3 = sub_35D0D(i, 0);   /* wave 184: 42E2F result */
        *(_WORD *)(v1 + combatUnits_192864 + 54) = v3;
        v4 = sub_35D0D(i, 1);   /* wave 184: 42E47 result */
        *(_WORD *)(v1 + combatUnits_192864 + 56) = v4;
      }
    }
  }
}
// 192864: using guessed type int combatUnits_192864;
// 199878: using guessed type int16_t combatColony_199878;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (00042E66) --------------------------------------------------------
int sub_42E66( int a1)
{
  int v1; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = -5;
  if ( a1 != -1 )
    return *(int16_t *)(313 * a1 + combatUnits_192864 + 52) / 10 + *(int16_t *)(313 * a1 + combatUnits_192864 + 59);
  return v1;
}
// 192864: using guessed type int combatUnits_192864;


//----- (00042E9C) --------------------------------------------------------
int sub_42E9C(int16_t *a1, int16_t *a2)
{
  int v3; // eax
  int16_t v4; // si
  int v6; // eax
  int16_t v7; // cx

  v3 = *a1;
  v4 = -5;
  if ( v3 != -1 )
    v4 = *(int16_t *)(combatUnits_192864 + 313 * v3 + 52) / 10 + *(_WORD *)(combatUnits_192864 + 313 * v3 + 59);
  if ( v4 == (uint16_t)sub_42E66(*a2) )
    return 0;
  v6 = *a1;
  v7 = -5;
  if ( v6 != -1 )
    v7 = *(int16_t *)(combatUnits_192864 + 313 * v6 + 52) / 10 + *(_WORD *)(combatUnits_192864 + 313 * v6 + 59);
  if ( v7 <= (int16_t)sub_42E66(*a2) )
    return 1;
  else
    return -1;
}
// 192864: using guessed type int combatUnits_192864;


//----- (00044C5E) --------------------------------------------------------
/* the first player loop at the end of TacticalCombatLoop_42F7F; 1.50 runs it in sub_4A575 too (04A577) */
static void sub_44C5E(int a1)
{
  int16_t k;
  _BOOL2 v109;
  int v145;

  for ( k = 0; k < numCombatUnits_1998C0; ++k )
  {
    v145 = 313 * k;
    v109 = 0;
    if ( !*(_BYTE *)(v145 + combatUnits_192864 + 36) && !*(_BYTE *)(v145 + combatUnits_192864 + 176) )
      v109 = !Hook150_1E1A7F(k);   /* 1.50 044C85; 44C67, 44C6F: esi instead of the local, same result */
    if ( v109 && (g_orion150 ? !word_17D853 && *(uint8_t *)(combatUnits_192864 + 313 * k + 32) == (_WORD)a1   /* 1.50 044CA0 */
                             : word_17D853 || *(uint8_t *)(combatUnits_192864 + 313 * k + 32) == (_WORD)a1) )
      *(_WORD *)(313 * k + combatUnits_192864 + 69) = 0;
  }
}

//----- (00044CF1) --------------------------------------------------------
/* the second player loop at the end of TacticalCombatLoop_42F7F; 1.50 44E5A: sub_1E1D2C goes back to sub_4A575 after it */
/* 1.50: the states of one ship m in the second loop (44D79..44E37) */
static void sub_44CF1_150(int16_t m)
{
  uint8_t *s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * m);
  int16_t i;

  /* sub_1E1E11: only ships with special 6, 23 or (byte 23E213) 31 */
  if ( !(int16_t)CombatUnitHasWorkingSystem_4B0D3(m, 6) && !(int16_t)CombatUnitHasWorkingSystem_4B0D3(m, 23)
    && !(*Hook150_Eseg(0x23E213) && (int16_t)CombatUnitHasWorkingSystem_4B0D3(m, 31)) )
    return;
  if ( s[64] == 3 )
  {
    sub_ACB4A(m, 1u);
    s[64] = 1;
  }
  if ( s[64] == 4 && (int8_t)s[65] <= 0 )   /* sub_1E1E5F: no decrement */
    goto LABEL_44DBB;
  if ( *Hook150_Eseg(0x23F097) == 1 ? s[64] != 6 : s[64] != 7 )   /* sub_1E1E6E */
    return;
  if ( (int8_t)s[65] <= 0 )
  {
LABEL_44DBB:
    sub_ACB4A(m, 5u);
    sub_ACB4A(m, 1u);
    s[64] = 1;
    return;
  }
  sub_ACB4A(m, 4u);
  s[64] = 4;   /* sub_1E17F8 */
  s[66] = 0xFF;
  for ( i = 0; ; )   /* sub_1E180F: [66] was just set, only the loop over the ships */
  {
    uint8_t *t = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * i);

    if ( t[66] == m )
      t[66] = 0xFF;
    Hook150_1E0DC1(m);   /* sub_1F9EFF(cx) */
    if ( ++i >= numCombatUnits_1998C0 )
      break;
  }
  RedrawCombatScreen_2C601(0, 0);
  for ( i = 0; i < 300; ++i )
  {
    int16_t *v121 = (int16_t *)(combatMissiles_192B14 + 26 * i);

    if ( *v121 > 0 && m == v121[3] && m != v121[2] )
      RetargetMissile_3DDD8(i);
  }
}

static void sub_44CF1(int a1)
{
  int16_t m;
  int16_t n;
  int v111;
  _BOOL2 v112;
  int v114;
  int v115;
  int v116;
  int v117;
  int v119;
  int16_t v120;
  int16_t *v121;
  char v122;

  for ( m = 0; m < numCombatUnits_1998C0; ++m )
  {
    v111 = combatUnits_192864 + 313 * m;
    v112 = 0;
    if ( !*(_BYTE *)(v111 + 36) && !*(_BYTE *)(v111 + 176) )
      v112 = !Hook150_1E1A7F(m);   /* 1.50 044D15 */
    if ( v112 && (g_orion150 || *(uint8_t *)(v111 + 32) == (uint16_t)a1) )   /* 44D35: byte +20h == di; 1.50 044D44: nop */
    {
      for ( n = 0; n < 8; ++n )
      {
        v114 = 11 * n + combatUnits_192864 + 313 * m;
        if ( *(_BYTE *)(v114 + 92) == 2 )
          *(_BYTE *)(v114 + 92) = 1;
      }
      if ( g_orion150 )   /* 1.50 044D79, 044DB6, 044DEC, 044E04: sub_1E1E11, sub_1E1E5F, sub_1E1E6E, sub_1E17F8 */
      {
        sub_44CF1_150(m);
        goto LABEL_44E38;
      }
      v115 = 313 * m;
      if ( *(_BYTE *)(combatUnits_192864 + v115 + 64) == 3 )
      {
        sub_ACB4A(m, 1u);
        *(_BYTE *)(v115 + combatUnits_192864 + 64) = 1;
      }
      v116 = 313 * m;
      v117 = v116 + combatUnits_192864;
      if ( *(_BYTE *)(v116 + combatUnits_192864 + 64) == 4 && (*(_BYTE *)(v117 + 65))-- == 1 )
      {
        sub_ACB4A(m, 5u);
        sub_ACB4A(m, 1u);
        *(_BYTE *)(v116 + combatUnits_192864 + 64) = 1;
      }
      v119 = 313 * m;
      if ( *(_BYTE *)(combatUnits_192864 + v119 + 64) == 7 )
      {
        sub_ACB4A(m, 4u);
        v120 = 0;
        *(_BYTE *)(v119 + combatUnits_192864 + 64) = 4;
        do
        {
          v121 = (int16_t *)(combatMissiles_192B14 + 26 * v120);
          if ( *v121 > 0 && m == v121[3] && m != v121[2] )
            RetargetMissile_3DDD8(v120);
          ++v120;
        }
        while ( v120 < 300 );
      }
LABEL_44E38:
      v122 = sub_37173(m);   /* wave 184: 44E3D result */
      *(_BYTE *)(combatUnits_192864 + 313 * m + 177) = v122;
    }
  }
}


//----- (00042F7F) --------------------------------------------------------
void TacticalCombatLoop_42F7F(int a1, int a2, int a3)
{
  int v4; // eax
  char v5; // al
  int v6; // eax
  int v7; // edx
  int16_t i; // cx
  int j; // ecx
  int v10; // edx
  int v11; // eax
  int16_t v12; // bx
  int v13; // eax
  int v14; // eax
  int v15; // edx
  int v16; // eax
  int16_t v17; // dx
  int v18; // eax
  int v19; // eax
  int v20; // ebx
  int v21; // eax
  int v22; // edx
  int v23; // eax
  int v24; // eax
  int v25; // eax
  int v26; // eax
  int v27; // eax
  int v28; // eax
  int16_t v29; // si
  int v30; // eax
  int16_t v31; // bx
  int16_t v32; // ax
  int16_t v33; // si
  int v34; // edx
  int v35; // eax
  int16_t v36; // ax
  int v37; // edx
  unsigned int v38; // ebx
  int v39; // eax
  unsigned int v40; // edx
  int v41; // eax
  int16_t v42; // ax
  int v43; // eax
  int v44; // eax
  int16_t v45; // ax
  int v46; // eax
  int v47; // eax
  int v48; // eax
  int v49; // eax
  int16_t v50; // si
  int v51; // eax
  int16_t v52; // si
  int v53; // ebx
  int v54; // eax
  int v55; // eax
  int16_t v56; // bx
  int v57; // eax
  int v58; // eax
  unsigned int v59; // edx
  int16_t ii; // si
  int v61; // eax
  int16_t v62; // ax
  int16_t v63; // ax
  int v64; // eax
  int16_t v65; // dx
  int v66; // eax
  int16_t v67; // bx
  int v68; // eax
  int16_t v69; // dx
  int v70; // eax
  int v71; // eax
  int16_t v72; // ax
  int v73; // eax
  int v74; // eax
  int v75; // eax
  int16_t v76; // ax
  int v77; // eax
  int v78; // eax
  int v79; // eax
  int16_t v80; // ax
  int v81 = 0; // eax
  int v82; // eax
  int v83; // eax
  int v84; // eax
  int v85; // eax
  int16_t v86; // si
  int v87; // edx
  int16_t v88; // dx
  int v89; // ebx
  int v90; // ebx
  int16_t v91; // ax
  int16_t v92; // si
  int16_t v93; // ax
  int v94; // eax
  int16_t v95; // ax
  int v96; // eax
  int v97; // eax
  int v98; // eax
  int v99; // eax
  int v100; // eax
  unsigned int v101; // edx
  int v102; // eax
  int v103; // eax
  int v104; // eax
  int v105; // eax
  int v106; // eax
  int v107; // eax
  int16_t k; // cx
  _BOOL2 v109; // si
  int16_t m; // cx
  int v111; // eax
  _BOOL2 v112; // si
  int16_t n; // bx
  int v114; // eax
  int v115; // esi
  int v116; // esi
  int v117; // eax
  int v119; // esi
  int16_t v120; // dx
  int16_t *v121; // eax
  char v122; // al
  int16_t v123; // [esp-Ch] [ebp-2Ah]
  int16_t v124; // [esp-Ch] [ebp-2Ah]
  int16_t v125; // [esp-Ch] [ebp-2Ah]
  int16_t v126; // [esp-8h] [ebp-26h]
  int16_t v127; // [esp-8h] [ebp-26h]
  int16_t v128; // [esp-8h] [ebp-26h]
  int16_t v129; // [esp-4h] [ebp-22h]
  char v130[80]; // [esp+0h] [ebp-1Eh] BYREF - the 80-byte text buffer of LoadKenText_58F1E (over the unused v131..v143)
  int v131; // [esp+4h] [ebp-1Ah]
  int v132; // [esp+8h] [ebp-16h]
  int v133; // [esp+Ch] [ebp-12h]
  int v134; // [esp+10h] [ebp-Eh]
  int v135; // [esp+14h] [ebp-Ah]
  int v136; // [esp+18h] [ebp-6h]
  int v137; // [esp+1Ch] [ebp-2h]
  int v138; // [esp+20h] [ebp+2h]
  int v139; // [esp+24h] [ebp+6h]
  int v140; // [esp+28h] [ebp+Ah]
  int v141; // [esp+2Ch] [ebp+Eh]
  hr_int128_t v142; // [esp+30h] [ebp+12h]
  int v143; // [esp+40h] [ebp+22h]
  hr_int128_t v144; // [esp+44h] [ebp+26h]
  int64_t v145; // [esp+54h] [ebp+36h]
  int64_t v146; // [esp+5Ch] [ebp+3Eh]
  _BYTE v147[12]; // [esp+64h] [ebp+46h]
  int v148; // [esp+70h] [ebp+52h]
  int v149; // [esp+74h] [ebp+56h]
  int v150; // [esp+78h] [ebp+5Ah]
  int v151; // [esp+7Ch] [ebp+5Eh]
  int16_t v152; // [esp+80h] [ebp+62h]
  int v153; // [esp+84h] [ebp+66h]
  int v154; // [esp+88h] [ebp+6Ah]
  int v155; // [esp+8Ch] [ebp+6Eh]
  int v156; // [esp+90h] [ebp+72h]
  bool v157; // [esp+94h] [ebp+76h]
  int v158; // [esp+98h] [ebp+7Ah]
  int16_t v159; // [esp+9Ch] [ebp+7Eh] BYREF

  v148 = a2;
  v4 = sub_2C43A(combatAttacker_1998AC, a2);   /* wave 184: 42F99 result */
  byte_199B4B[combatAttacker_1998AC] = v4;
  v5 = sub_2C43A(combatDefender_19988E, v4);   /* wave 184: 42FB4 result */
  byte_199B4B[combatDefender_19988E] = v5;
  v6 = 0;
  do
  {
    v7 = (int16_t)v6++;
    word_199206[v7] = 0;
  }
  while ( (int16_t)v6 < 15 );
  for ( i = 0; i < numCombatUnits_1998C0; ++i )
  {
    v6 = combatUnits_192864 + 313 * i;
    v157 = 0;
    if ( !*(_BYTE *)(v6 + 36) && !*(_BYTE *)(v6 + 176) )
    {
      LOBYTE(v6) = IsCombatUnitPresent_3E563(i);
      v157 = (_BYTE)v6 == 0 || g_orion150 && word_17D853;   /* 1.50 0430B7: sub_1E1775 */
    }
    if ( v157 )
    {
      if ( !(_WORD)v148 || (v6 = CombatUnitHasWorkingSystem_4B0D3(i, 34), (_WORD)v6) )
      {
        if ( word_17D853
          || (v6 = 313 * i, LOWORD(v6) = *(uint8_t *)(combatUnits_192864 + v6 + 32), (_WORD)v6 == (_WORD)a1) )
        {
          v6 = sub_42B70(i);
                Hook150_1E0CD0(i);   /* 1.50 43065: call sub_1E0CD0 */
        }
      }
    }
  }
  Hook150_1E1A24(v6, 0, 0, 0, a1);   /* 1.50 43078 */
  v153 = 0;
  v155 = 0;
  for ( j = 0; (int16_t)j < numCombatUnits_1998C0; ++j )
  {
    if ( !*(_BYTE *)(combatUnits_192864 + 313 * (int16_t)j + 36)
      && !IsCombatUnitPresent_3E563(j)
      && (!(_WORD)v148 || CombatUnitHasWorkingSystem_4B0D3(j, 34))
      && (word_17D853 || *(uint8_t *)(combatUnits_192864 + 313 * (int16_t)j + 32) == (_WORD)a1) )
    {
      if ( *(_BYTE *)(combatUnits_192864 + 313 * (int16_t)j + 176) )
      {
        ++v155;
        word_19296C[(int16_t)v153] = -1;
      }
      else
      {
        word_19296C[(int16_t)v153] = j;
      }
      ++v153;
    }
  }
  v10 = (int16_t)v153 - (int16_t)v155;
  if ( (int16_t)v153 != (int16_t)v155 )
  {
    if ( word_17D853 )
    {
      v10 = (int16_t)v153;
      j = (int)sub_42E9C;
      qsort(word_19296C, (int16_t)v153, 2, g_orion150 ? Hook150_1E17F0 : sub_42E9C);   /* 1.50 4315F: sub_1E17F0 */
    }
    v11 = (int16_t)v153;
    v12 = v153 + 1;
    word_19296C[(int16_t)v153] = -10;
    while ( v12 < 210 )
    {
      v11 = v12++;
      word_19296C[v11] = -1;
    }
    Hook150_1E1788(v11, 0, 0, 0, &v147[4]);   /* 1.50 4319C */
    word_1998D8 = -1;
    word_19B578 = 1;
    v13 = Hook150_1E17BD((int16_t)a1, v10);   /* 1.50 0431B6; wave 184: 455A4 result -> var_38 */
    *(_DWORD *)&v147[4] = v13;
    if ( (_WORD)v13 != 1 )
    {
      v151 = 1;
      v14 = AssignAutoFunction_1191CA((int)CombatAnimationTick_2F4EE, 2);
      word_1998D4 = 0;
      word_1998E8 = 0;
      ServiceAudioTick_FE8BE(v14, 0, 0, 0);
      while ( (int16_t)v151 < numCombatUnits_1998C0 )
      {
        HIDWORD(v144) = (int16_t)v151;
        v15 = 313 * (int16_t)v151;
        if ( (g_orion150 ? *(_BYTE *)(v15 + combatUnits_192864 + 31) == 0xFF : !*(_BYTE *)(v15 + combatUnits_192864 + 49))   /* 1.50 4320B: byte +1Fh == FFh */
          && !*(_BYTE *)(v15 + combatUnits_192864 + 36) && !Hook150_1E1AAF(SWORD6(v144), a1) )   /* 1.50 4321A */
        {
          v16 = v15 + combatUnits_192864;
          j = (int16_t)(20 * (*(uint8_t *)(v15 + combatUnits_192864 + 34) - combatViewY_1998F2));
          v17 = 20 * (*(uint8_t *)(v15 + combatUnits_192864 + 33) - combatViewX_1998F0);
          v18 = *(uint8_t *)(v16 + 35);
          LODWORD(v146) = 16;
          sub_3F628(SWORD6(v144), (v18 + 2) % 16, v17, j);
        }
        ++v151;
      }
      word_19B578 = 0;
      while ( 1 )
      {
        if ( word_19296C[word_1998D8] < 0 || *(_WORD *)&v147[4] )
        {
          if ( !g_orion150 )
          {
            sub_44C5E(a1);
            if ( !(_WORD)v148 )
              sub_44EA4(a1);
            sub_44CF1(a1);
          }
          else if ( word_17D853 == 1 )   /* 1.50 44C59, 44CEC: sub_1E1D04, sub_1E1CF1 - the loops run in sub_4A575 */
            sub_44EA4(a1);
          else   /* 1.50 44CDB sub_1E1D17: sub_44EA4 without the var_30 check */
          {
            sub_44C5E(a1);
            sub_44EA4(a1);
            sub_44CF1(a1);
          }
          if ( word_1998CE && (_WORD)a1 != currentPlayer_19999C )
            word_1998C4 = word_1998D0;
          if ( word_1998CE )
            sub_3FBFE(1);
          return;
        }
        MarkTime_12C2A0();
        v19 = 313 * curCombatUnit_1998F8;
        v20 = combatUnits_192864;
        LOWORD(v19) = *(_WORD *)(combatUnits_192864 + v19 + 61);
        v156 = v19;
        v21 = 313 * curCombatUnit_1998F8;
        word_19994C = 0;
        LOWORD(v21) = *(uint8_t *)(combatUnits_192864 + v21 + 32);
        v22 = 0;
        if ( (int16_t)v21 >= 8
          || (v20 = 3753 * (int16_t)v21, v21 = (uint8_t*)players_197F98, *(_BYTE *)(v20 + (uint8_t*)players_197F98 + 40) != 100)
          || word_199900 == 1 )
        {
          if ( !word_1998C6 )
            v22 = 1;
        }
        if ( (_WORD)v22 )
        {
          if ( !word_1998CE
            || (v21 = 313 * curCombatUnit_1998F8,
                v22 = combatUnits_192864,
                LOWORD(v21) = *(uint8_t *)(combatUnits_192864 + v21 + 32),
                (_WORD)v21 == currentPlayer_19999C) )
          {
            if ( word_1998CE )
            {
              LOWORD(v21) = word_199908;
              if ( word_199908 != currentPlayer_19999C )
              {
                v22 = 10001;
                j = 0;
                v20 = 0;
                v21 = sub_42B0F(word_199908, 10001, 0, 0, 0);
              }
            }
            sub_29837();
            if ( word_19994C )
            {
              SetupCombatControls_465D0();
              sub_46CC8(curCombatUnit_1998F8, v22);
              RedrawCombatScreen_2C601(0, v22);
            }
            word_19296C[word_1998D8] = -1;
            v24 = Hook150_1E17BD((int16_t)a1, v22);   /* 1.50 0433AF; wave 184: 455A4 result -> var_38 */
            *(_DWORD *)&v147[4] = v24;
            if ( word_1998CE )
              sub_3FBFE(1);
            goto LABEL_353;
          }
        }
        curCombatUnit_1998F8 = word_19296C[word_1998D8];
        if ( IsCombatUnitPresent_3E563(curCombatUnit_1998F8) )
        {
          word_19296C[word_1998D8] = -1;
          v103 = Hook150_1E17BD((int16_t)a1, v22);   /* 1.50 044B6B; wave 184: 455A4 result -> var_38 */
          *(_DWORD *)&v147[4] = v103;
          goto LABEL_341;
        }
        if ( !word_17D853 )
        {
          v22 = combatUnits_192864;
          if ( *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) != (_WORD)a1 )
            goto LABEL_341;
        }
        if ( word_1998CE )
        {
          v22 = combatUnits_192864;
          if ( *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) != currentPlayer_19999C )
          {
            *(_DWORD *)&v147[8] = 0;
            do
            {
              if ( word_1999AC )
              {
                LOWORD(v20) = word_190460;
                v20 += 16;
                v159 = 0;
                CenterCombatView_49D09((int16_t)v20, (int16_t)(word_190462 + 9));
                LOWORD(j) = word_19046A;
                v29 = word_19046E;
                v159 = word_19046C;
                LOWORD(v20) = word_190468;
                SetRandomSeed_124820(dword_190464);
                v22 = MemClear_127776(&word_190460, 0x10u);
                if ( g_orion150 )   /* 1.50 4350C: call sub_1E512C */
                  v20 = Hook150_1E512C(v20);
                *(_DWORD *)&v147[8] = 1;
                switch ( (int16_t)v20 )
                {
                  case 10000:
                    *(_WORD *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 256) = 0;
                    v152 = *(uint8_t *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 49);
                    *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 49) = 1;
                    v45 = sub_3897A(curCombatUnit_1998F8);
                    j = v45;
                    if ( g_orion150 )   /* 1.50 04395F: sub_1E0D7E restores byte +31h first */
                      *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 49) = v152;
                    v20 = (int16_t)(20 * *(uint8_t *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 34));
                    sub_39E15(curCombatUnit_1998F8, 20 * *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 33), v20, v45);
                    v22 = 313 * curCombatUnit_1998F8;
                    v46 = v22 + combatUnits_192864;
                    LOBYTE(v22) = v152;
                    *(_BYTE *)(v46 + 49) = v152;
                    word_19296C[word_1998D8] = -1;
                    v47 = (int16_t)a1;
                    word_1999AC = 10000;
                    goto LABEL_109;
                  case 10001:
                    sub_29837();
                    goto LABEL_107;
                  case 10004:
                    goto LABEL_107;
                  case 10005:
                    v30 = 313 * curCombatUnit_1998F8;
                    LOWORD(v30) = *(uint8_t *)(combatUnits_192864 + v30 + 32);
                    *(_DWORD *)v147 = v30;
                    v31 = sub_3F95F(curCombatUnit_1998F8, j, v159);
                    if ( *(int16_t *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 61) < 0 )
                      *(_WORD *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 61) = 0;
                    v32 = sub_38876((int16_t)curCombatUnit_1998F8);   /* 435E6 */
                    v33 = v32;
                    v34 = (int16_t)j;
                    LODWORD(v146) = v159;
                    j = v31;
                    v20 = v159;
                    v22 = sub_3EE0F(curCombatUnit_1998F8, v34, v159);
                    v35 = sub_38876((int16_t)curCombatUnit_1998F8);   /* 43614 */
                    if ( v33 == (_WORD)v35 )
                    {
                      v35 = 313 * curCombatUnit_1998F8;
                      v20 = combatUnits_192864;
                      *(_WORD *)(combatUnits_192864 + v35 + 61) -= v22;
                      if ( g_orion150 && *(int16_t *)(combatUnits_192864 + v35 + 61) < 0 )   /* 1.50 043629: sub_1E3B3D */
                        *(_WORD *)(combatUnits_192864 + v35 + 61) = 0;
                    }
                    RedrawCombatScreen_2C601(v35, v22);
LABEL_43633:
                    v36 = sub_4590D();   /* 43633 */
                    if ( v36 )
                      goto LABEL_107;
                    v22 = 313 * curCombatUnit_1998F8;
                    if ( *(uint8_t *)(v22 + combatUnits_192864 + 32) != *(_WORD *)v147 )
                    {
                      if ( !g_orion150 )
                        goto LABEL_107;
                      if ( *Hook150_Eseg(0x23CF00) == 2 )   /* 1.50 043663: sub_1E1FCA, jmp loc_439E5 */
                        word_1998D8 = -1;
                      goto LABEL_108;
                    }
                    goto LABEL_133;
                  case 10006:
                    if ( v159 )
                    {
                      v129 = v159;
                      v126 = *(_WORD *)(combatMissiles_192B14 + 26 * (int16_t)j + 11);
                      v123 = *(_WORD *)(combatMissiles_192B14 + 26 * (int16_t)j + 9);
                      v37 = combatUnits_192864;
                      v38 = (int16_t)(20 * *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 34));
                      v39 = 313 * curCombatUnit_1998F8;
                    }
                    else
                    {
                      v129 = 0;
                      v126 = 20 * *(uint8_t *)(313 * (int16_t)j + combatUnits_192864 + 34);
                      v123 = 20 * *(uint8_t *)(combatUnits_192864 + 313 * (int16_t)j + 33);
                      v37 = 313 * curCombatUnit_1998F8;
                      v38 = (int16_t)(20 * *(uint8_t *)(combatUnits_192864 + v37 + 34));
                      v39 = combatUnits_192864;
                    }
                    j = (int16_t)j;
                    v40 = (int16_t)(20 * *(uint8_t *)(v37 + v39 + 33));
                    sub_38B5E(curCombatUnit_1998F8, v40, v38, j, v123, v126, v129);
                    SetupCombatControls_465D0();
                    sub_46CC8(curCombatUnit_1998F8, v40);
                    v22 = 0;
                    do
                    {
                      v20 = 313 * curCombatUnit_1998F8 + combatUnits_192864;
                      v41 = v20 + 11 * (int16_t)v22;
                      if ( !*(_BYTE *)(v41 + 90) )
                        *(_BYTE *)(v41 + 90) = 1;
                      ++v22;
                    }
                    while ( (int16_t)v22 < 8 );
                    goto LABEL_133;
                  case 10007:
                    v20 = 3;
                    v22 = (word_1998DA + 1) % 3;
                    word_1998DA = v22;
                    SetupCombatControls_465D0();
                    sub_46CC8(curCombatUnit_1998F8, v22);
                    goto LABEL_133;
                  case 10008:
                    ClearFields_11C2F0();
                    j = 479;
                    v20 = 639;
                    word_199898 = AddHiddenField_11438B(0, 0, 639, 479, &unk_178E18, 0);
                    v22 = 313 * curCombatUnit_1998F8;
                    if ( *(uint8_t *)(v22 + combatUnits_192864 + 32) == combatAttacker_1998AC )
                    {
                      v42 = 1 - word_192B10[0];
                      word_192B10[0] = 1 - word_192B10[0];
                    }
                    else
                    {
                      v42 = 1 - word_192B12;
                      word_192B12 = 1 - word_192B12;
                    }
                    word_199900 = v42;
                    goto LABEL_133;
                  case 10009:
                    goto LABEL_108;
                  case 10010:
                    v43 = 11 * (int16_t)j + combatUnits_192864 + 313 * curCombatUnit_1998F8;
                    if ( (char)--*(_BYTE *)(v43 + 90) < -1 )
                      *(_BYTE *)(v43 + 90) = 1;
                    v22 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
                    v44 = v22 + 11 * (int16_t)j;
                    if ( *(_BYTE *)(v44 + 90) != 1 && *(_WORD *)(v44 + 82) == 39 && !g_orion150 )   /* 1.50 043889: nop */
                      *(_BYTE *)(v22 + 66) = -1;
                    goto LABEL_133;
                  case 10011:
                    v22 = 313 * curCombatUnit_1998F8;
                    *(_BYTE *)(v22 + combatUnits_192864 + 75) = 1;
LABEL_107:
                    word_19296C[word_1998D8] = -1;
                    goto LABEL_108;
                  case 10012:
                    v20 = v159;
                    v22 = (int16_t)j;
                    Hook150_1E1FF4(curCombatUnit_1998F8, j, v159, (int *)v147);   /* 1.50 438BC */
                    if ( g_orion150 )   /* 1.50 0438C1: jmp loc_43633 */
                      goto LABEL_43633;
                    goto LABEL_133;
                  case 10013:
                    sub_3AFB3(j);
                    goto LABEL_133;
                  case 10014:
                    if ( !word_17D853 )
                      sub_45507(j, j, v29);
                    goto LABEL_133;
                  case 10015:
                    if ( v29 == 1 )
                    {
                      v49 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
                      if ( *(_BYTE *)(v49 + 64) == 1 )
                      {
                        if ( word_1998F6 == 1 && !word_1998E0 )
                          sub_ACB4A(curCombatUnit_1998F8, 2u);
                        *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 64) = 2;
                        Hook150_1F9EC7(combatUnits_192864 + 313 * curCombatUnit_1998F8);   /* 1.50 043A4C: sub_1E1923 */
                      }
                      else if ( *(_BYTE *)(v49 + 64) == 4 )
                      {
                        if ( word_1998F6 == 1 && !word_1998E0 )
                          sub_ACB4A(curCombatUnit_1998F8, 5u);
                        *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 64) = 6;
                      }
                      sub_388B8((int16_t)curCombatUnit_1998F8);
                      v50 = curCombatUnit_1998F8;
                      v20 = (int)&v159;
                      *(_BYTE *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 175) -= v159;
                      sub_37308(v50, (int16_t)j, (int)(intptr_t)&v159, 0);   /* wave 184: 43AC2 edx = cx, ebx = &var_4 */
                      v22 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
                      *(_BYTE *)(v22 + 175) += v159;
                    }
                    else
                    {
                      v51 = 313 * curCombatUnit_1998F8 + combatUnits_192864;
                      if ( *(_BYTE *)(v51 + 64) == 1 )
                      {
                        if ( word_1998F6 == 1 && !word_1998E0 )
                          sub_ACB4A(curCombatUnit_1998F8, 2u);
                        *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 64) = 2;
                        Hook150_1F9EC7(combatUnits_192864 + 313 * curCombatUnit_1998F8);   /* 1.50 043B36: sub_1E1923 */
                      }
                      else if ( *(_BYTE *)(v51 + 64) == 4 )
                      {
                        if ( word_1998F6 == 1 && !word_1998E0 )
                          sub_ACB4A(curCombatUnit_1998F8, 5u);
                        *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 64) = 6;
                      }
                      sub_388B8((int16_t)curCombatUnit_1998F8);
                      v52 = curCombatUnit_1998F8;
                      v53 = combatUnits_192864;
                      *(_BYTE *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 175) -= v159;
                      v22 = (int16_t)j;
                      v54 = v53 + 313 * (int16_t)j;
                      j = (int16_t)(20 * *(uint8_t *)(v54 + 33));
                      v20 = v159;
                      sub_37DA8(   /* wave 184: 43BCC eax = ship, edx = target, ebx = var_4 */
                        v52,
                        v22,
                        (int16_t)v159,
                        (int16_t)(20 * *(uint8_t *)(v54 + 33)),
                        (int16_t)(20 * *(uint8_t *)(v54 + 34)));
                    }
                    goto LABEL_133;
                  case 10016:
                    if ( word_17D853 )
                    {
                      v22 = combatUnits_192864;
                      {
                        int16_t o = *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32);

                        Hook150_1E16F3(o);   /* 1.50 043552 */
                        word_199206[o] = 1;
                      }
LABEL_108:
                      v47 = (int16_t)a1;
LABEL_109:
                      v48 = Hook150_1E17C7(v47, v22);   /* 1.50 0439E8; wave 184: 455A4 result -> var_38 */
                      *(_DWORD *)&v147[4] = v48;
                    }
                    else
                    {
                      *(_DWORD *)&v147[4] = 1;
                    }
LABEL_133:
                    word_1999AC = 0;
                    sub_3FBFE(1);
                    break;
                  default:
                    goto LABEL_133;
                }
              }
              else
              {
                MarkTime_12C2A0();
                if ( word_1998CE && (uint16_t)Hook150_1E0249(0, v22, v20, j) == word_199898 )   /* 1.50 043477 */
                  sub_29616();
                v26 = SetPageOff_124D41();
                v27 = CombatAnimationTick_2F4EE();
                v28 = TogglePagesWithAudio_1077D(v27, 0, 0, 0);
                Hook150_1E0249(v28, v22, v20, j);   /* 1.50 043499 */
                ReleaseTime_12C2C6(1);
              }
            }
            while ( !*(_WORD *)&v147[8] );
            goto LABEL_135;
          }
        }
        v55 = sub_3897A(curCombatUnit_1998F8);
        a3 = (_WORD)v55 ? word_19989A : Hook150_1E0249(v55, v22, v20, j);   /* 1.50 043C10 */
        HIDWORD(v146) = 0;
        do
        {
          v56 = WORD2(v146);
          if ( a3 == word_18F510[SWORD2(v146)] )
          {
            HIWORD(v22) = HIWORD(combatUnits_192864);
            LOWORD(v22) = *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32);
            if ( sub_3BB3D(SWORD2(v146)) != (_WORD)v22 )
            {
              if ( word_1998CE && word_199908 != currentPlayer_19999C )
                sub_42B0F(word_199908, 10006, v56, 1, 0);
              j = SWORD2(v146);
              v57 = 26 * SWORD2(v146) + combatMissiles_192B14;
              v127 = *(_WORD *)(v57 + 11);
              v124 = *(_WORD *)(v57 + 9);
              v58 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
              v59 = (int16_t)(20 * *(uint8_t *)(v58 + 33));
              sub_38B5E(curCombatUnit_1998F8, v59, (int16_t)(20 * *(uint8_t *)(v58 + 34)), SWORD2(v146), v124, v127, 1);
              SetupCombatControls_465D0();
              sub_46CC8(curCombatUnit_1998F8, v59);
              for ( ii = 0; ii < 8; ++ii )
              {
                v22 = 313 * curCombatUnit_1998F8 + combatUnits_192864;
                v61 = v22 + 11 * ii;
                if ( !*(_BYTE *)(v61 + 90) )
                  *(_BYTE *)(v61 + 90) = 1;
              }
              if ( word_1998CE )
                sub_3FBFE(1);
              a3 = 0;
            }
          }
          ++HIDWORD(v146);
        }
        while ( SWORD2(v146) < 300 );
        if ( a3 == word_1998B6 )
        {
          word_1998C4 = 1 - word_1998C4;
          word_199906 = word_1998C4;
          if ( word_1998CE )
          {
            j = 2;
            v22 = 1003;
            NetSendMessage_F6816((int16_t)players_197F98[word_199908].networkPlayerId, 1003, (int)&word_1998C4, 2u);
          }
          a3 = 0;
        }
        if ( a3 == word_1998A6 )
        {
          a3 = 0;
          word_19987E = 1 - word_19987E;
        }
        if ( a3 == word_1998A4 )
        {
          a3 = 0;
          word_1998E4 = 1 - word_1998E4;
          RedrawCombatScreen_2C601((uint16_t)word_1998E4, v22);
        }
        if ( a3 == word_1998B2 )
        {
          a3 = 0;
          word_1998EE = 1 - word_1998EE;
          RedrawCombatScreen_2C601((uint16_t)word_1998EE, v22);
        }
        if ( a3 == word_1998A8 )
        {
          a3 = 0;
          word_1998CC = 1 - word_1998CC;
        }
        if ( a3 == word_1998DE )
        {
          v22 = combatUnits_192864;
          v62 = *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32);
          word_1998E0 = 1;
          if ( v62 == combatAttacker_1998AC )
          {
            v63 = 1 - word_192B10[0];
            word_192B10[0] = 1 - word_192B10[0];
          }
          else
          {
            v63 = 1 - word_192B12;
            word_192B12 = 1 - word_192B12;
          }
          word_199900 = v63;
          sub_2C555();
        }
        if ( a3 == word_1998AE )
          break;
LABEL_181:
        if ( a3 == word_1998B0 )
        {
          if ( word_1998CE && word_199908 != currentPlayer_19999C )
          {
            j = 0;
            sub_42B0F(word_199908, 10007, 0, 0, 0);
          }
          v22 = (word_1998DA + 1) % 3;
          word_1998DA = v22;
          if ( word_1998CE )
            sub_3FBFE(1);
          SetupCombatControls_465D0();
          sub_46CC8(curCombatUnit_1998F8, v22);
          a3 = 0;
        }
        if ( a3 == word_199898 )
        {
          if ( word_1998CE && word_199908 != currentPlayer_19999C )
            sub_42B0F(word_199908, 10008, 0, 0, 0);
          if ( *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) == combatAttacker_1998AC )
          {
            v72 = 1 - word_192B10[0];
            word_192B10[0] = 1 - word_192B10[0];
          }
          else
          {
            v72 = 1 - word_192B12;
            word_192B12 = 1 - word_192B12;
          }
          word_199900 = v72;
          if ( !v72 )
            word_1998E0 = 0;
          ClearFields_11C2F0();
          j = 479;
          v22 = 0;
          a3 = 0;
          word_199898 = AddHiddenField_11438B(0, 0, 639, 479, &unk_178E18, 0);
          if ( word_1998CE )
            sub_3FBFE(1);
        }
        if ( a3 == word_1998B8 )
        {
          word_1998F4 = -1;
          sub_4602A();
        }
        if ( a3 == word_19989C )
        {
          word_1998F4 = -1;
          sub_4602A();
        }
        if ( a3 == word_1998A0 )
        {
          if ( word_1998CE && word_199908 != currentPlayer_19999C )
          {
            v22 = 10009;
            j = 0;
            sub_42B0F(word_199908, 10009, 0, 0, 0);
          }
          v73 = Hook150_1E17C7((int16_t)a1, v22);   /* 1.50 044177; wave 184: 455A4 result -> var_38 */
          a3 = 0;
          *(_DWORD *)&v147[4] = v73;
          if ( word_1998CE )
            sub_3FBFE(1);
        }
        v150 = 0;
        do
        {
          if ( a3 == word_18F500[(int16_t)v150] )
          {
            if ( !word_1998D6 )
            {
              if ( word_1998CE && word_199908 != currentPlayer_19999C )
              {
                j = 0;
                sub_42B0F(word_199908, 10010, v150, 0, 0);
              }
              v74 = combatUnits_192864 + 313 * curCombatUnit_1998F8 + 11 * (int16_t)v150;
              if ( (char)--*(_BYTE *)(v74 + 90) < -1 )
                *(_BYTE *)(v74 + 90) = 1;
              v22 = 313 * curCombatUnit_1998F8 + combatUnits_192864;
              v75 = v22 + 11 * (int16_t)v150;
              if ( *(_BYTE *)(v75 + 90) != 1 && *(_WORD *)(v75 + 82) == 39 && !g_orion150 )   /* 1.50 04423C: nop */
                *(_BYTE *)(v22 + 66) = -1;
              if ( word_1998CE )
                sub_3FBFE(1);
              word_1998F4 = -1;
            }
            a3 = 0;
          }
          ++v150;
        }
        while ( (int16_t)v150 < 8 );
        if ( a3 == word_1998BC )
        {
          a3 = 0;
          word_199876 = 1 - word_199876;
          sub_34C42((uint16_t)word_199876, v22);
        }
        if ( a3 == word_1998E6 )
        {
          word_1998E8 = 0;
          sub_46CC8(curCombatUnit_1998F8, v22);
          a3 = 0;
        }
        if ( a3 == word_199896 )
        {
          v22 = 0;
          if ( !*(_BYTE *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 75) )
          {
            v76 = sub_42A61(*(uint8_t *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 32));   /* wave 184: 442E5 test ax, ax */
            if ( v76 )
            {
              v77 = 58;
              goto LABEL_237;
            }
            v78 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
            if ( g_orion150 ? *(_BYTE *)(v78 + 31) == 0xFF : !*(_BYTE *)(v78 + 49) )   /* 1.50 4430E: byte +1Fh == FFh */
            {
              v77 = 59;
              goto LABEL_237;
            }
            if ( *(int16_t *)(v78 + 59) <= 0 )
            {
              v77 = 79;
LABEL_237:
              LoadKenText_58F1E(v77, (char *)&v130, 80);
              ApplyPaletteChanges_131F7B();
              v22 = 1;
              LOWORD(v78) = ShowMessage_77423((int)&v130);
            }
            if ( (_WORD)v22 )
            {
              RedrawCombatScreen_2C601(0, v22);
            }
            else
            {
              if ( word_1998CE && word_199908 != currentPlayer_19999C )
              {
                j = 0;
                sub_42B0F(word_199908, 10011, 0, 0, 0);
              }
              v22 = combatUnits_192864;
              *(_BYTE *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 75) = 1;
              word_19296C[word_1998D8] = -1;
              v79 = Hook150_1E17BD((int16_t)a1, v22);   /* 1.50 0443AD; wave 184: 455A4 result -> var_38 */
              *(_DWORD *)&v147[4] = v79;
              if ( word_1998CE )
                sub_3FBFE(1);
            }
          }
          a3 = 0;
        }
        if ( a3 == word_1998EC )
        {
          word_1998D4 = 0;
          v80 = sub_388A2((int16_t)curCombatUnit_1998F8);   /* 443F3 */
          if ( v80 )
          {
            v22 = (int)&v130;
            LoadKenText_58F1E(60, (char *)&v130, 80);
            ApplyPaletteChanges_131F7B();
            LOWORD(v81) = ShowMessage_77423((int)&v130);
            RedrawCombatScreen_2C601(0, (int)&v130);
            word_1998E8 = 0;
          }
          else
          {
            SetupCombatControls_465D0();
            sub_46CC8(curCombatUnit_1998F8, v22);
          }
          a3 = 0;
        }
        if ( a3 == word_1998B4 )
        {
          j = 3;
          v22 = (int16_t)(2 * word_199894 / 3);
          a3 = 0;
          CenterCombatView_49D09((int16_t)(2 * word_199892 / 3), v22);
        }
        if ( GetMouseX_123ABA() < 5 && combatViewX_1998F0 > 0
          || GetMouseX_123ABA() > 635 && combatViewX_1998F0 < 49
          || GetMouseY_123AE7() < 5 && combatViewY_1998F2 > 0
          || GetMouseY_123AE7() > 475 && combatViewY_1998F2 < 50 )
        {
          ScrollCombatViewByMouse_49A41(v22, a1);
        }
        if ( a3 == word_199888 )
          CenterCombatView_49D09(
            *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 33),
            *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 34));
        v22 = -word_1998BA;
        if ( a3 == v22 )
        {
          if ( word_1998CE && word_199908 != currentPlayer_19999C )
          {
            j = (int16_t)(combatViewY_1998F2 + word_19989E / 2);
            sub_42B0F(word_199908, 10012, combatViewX_1998F0 + word_1998AA / 2, j, 0);
          }
          v22 = (int16_t)(combatViewX_1998F0 + word_1998AA / 2);
          Hook150_1E1FF4(curCombatUnit_1998F8, v22, combatViewY_1998F2 + word_19989E / 2, &v158);   /* 1.50 4459A */
          if ( g_orion150 )   /* 1.50 0445A7: jmp loc_448C4 */
            goto LABEL_448C4;
          if ( word_1998CE )
            sub_3FBFE(1);
          a3 = 0;
        }
        if ( a3 == dword_19B574 )
        {
          if ( word_1998CE && word_199908 != currentPlayer_19999C )
          {
            v22 = 10016;
            j = combatViewY_1998F2;
            sub_42B0F(word_199908, 10016, combatViewX_1998F0, combatViewY_1998F2, 0);
          }
          if ( word_17D853 )
          {
            v22 = combatUnits_192864;
            {
              int16_t o = *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32);

              Hook150_1E16F3(o);   /* 1.50 044615 */
              word_199206[o] = 1;
            }
            v82 = Hook150_1E17BD((int16_t)a1, v22);   /* 1.50 044627; wave 184: 455A4 result -> var_38 */
            *(_DWORD *)&v147[4] = v82;
          }
          else
          {
            *(_DWORD *)&v147[4] = 1;
          }
          a3 = 0;
          if ( word_1998CE )
            sub_3FBFE(1);
        }
        if ( a3 != word_1998BA )
          goto LABEL_341;
        if ( sub_124039() >= 4 && sub_124039() <= 11 && (v83 = combatUnits_192864 + 313 * curCombatUnit_1998F8, *(_BYTE *)(v83 + 37)) )
        {
          if ( *(_BYTE *)(v83 + 37) <= 2u )
          {
            v149 = combatViewX_1998F0 + (word_1998AA + 1) / 2 - 1;
            v84 = word_19989E + 1;
          }
          else
          {
            v149 = combatViewX_1998F0 + word_1998AA / 2 - 1;
            v84 = word_19989E;
          }
          v85 = combatViewY_1998F2 + v84 / 2 - 1;
        }
        else
        {
          v149 = combatViewX_1998F0 + word_1998AA / 2;
          v85 = combatViewY_1998F2 + word_19989E / 2;
        }
        v154 = v85;
        v86 = word_18C9A8[68 * (int16_t)v149 + (int16_t)v85];
        LODWORD(v146) = word_1998D4;
        v22 = word_1998D4 + word_1998E8;
        if ( v22 <= 0 )
        {
          if ( v86 == 2000 )
          {
            v87 = 313 * curCombatUnit_1998F8;
            LOWORD(v87) = *(uint8_t *)(combatUnits_192864 + v87 + 32);
            v158 = v87;
            if ( word_1998CE && word_199908 != currentPlayer_19999C )
              sub_42B0F(word_199908, 10005, v149, v85, 0);
            v88 = sub_3F95F(curCombatUnit_1998F8, v149, (int16_t)v154);
            v89 = 313 * curCombatUnit_1998F8;
            if ( *(int16_t *)(v89 + combatUnits_192864 + 61) < 0 )
              *(_WORD *)(v89 + combatUnits_192864 + 61) = 0;
            v90 = (int16_t)v154;
            v91 = sub_38876((int16_t)curCombatUnit_1998F8);   /* 4487A */
            j = v88;
            v92 = v91;
            v22 = sub_3EE0F(curCombatUnit_1998F8, (int16_t)v149, v90);
            v93 = sub_38876((int16_t)curCombatUnit_1998F8);   /* 44899 */
            if ( v92 == v93 )
            {
              *(_WORD *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 61) -= v22;
              if ( g_orion150 && *(int16_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 61) < 0 )   /* 1.50 0448AE: sub_1E3B3D */
                *(_WORD *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 61) = 0;
            }
            sub_46CC8(curCombatUnit_1998F8, v22);
            RedrawCombatScreen_2C601(0, v22);
LABEL_448C4:
            v95 = sub_4590D();   /* 448C4 */
            if ( v95 || (v22 = combatUnits_192864, *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) != (_WORD)v158) )
            {
              if ( !g_orion150 )
                word_19296C[word_1998D8] = -1;
              else if ( *Hook150_Eseg(0x23CF00) == 2 )   /* 1.50 0448F7: sub_1E1FE1 */
                word_1998D8 = -1;
              v96 = Hook150_1E17BD((int16_t)a1, v22);   /* 1.50 044901; wave 184: 455A4 result -> var_38 */
              *(_DWORD *)&v147[4] = v96;
            }
LABEL_311:
            if ( word_1998CE )
              sub_3FBFE(1);
            goto LABEL_135;
          }
          HIDWORD(v145) = v86;
          if ( v86 > -1 && v86 < numCombatUnits_1998C0 )
          {
            v22 = combatUnits_192864;
            v97 = combatUnits_192864 + 313 * v86;
            if ( !*(_BYTE *)(v97 + 36) )
            {
              j = 313 * curCombatUnit_1998F8;
              v22 = j + combatUnits_192864;
              if ( *(_BYTE *)(v97 + 32) == *(_BYTE *)(j + combatUnits_192864 + 32) )
              {
                if ( !word_17D853 )
                {
                  if ( word_1998CE && word_199908 != currentPlayer_19999C )
                  {
                    v22 = 10014;
                    j = 0;
                    sub_42B0F(word_199908, 10014, SWORD2(v145), 0, 0);
                  }
                  sub_45507(v86, j, v86);
                  goto LABEL_311;
                }
              }
              else
              {
                if ( IsCombatUnitPresent_3E563(SWORD2(v145)) )
                {
                  LoadKenText_58F1E(61, (char *)&v130, 80);
                  j = 0;
                  v22 = 32;
                  sub_1319E4(144, 32, 0, 0, 0, 0, 0, 0);
                  ApplyPaletteChanges_131F7B();
                  v98 = ConfirmDialog_77658((int)&v130);   /* wave 182: YES/NO answer was dropped */
                  if ( (_WORD)v98 )
                  {
                    if ( word_1998CE && word_199908 != currentPlayer_19999C )
                    {
                      v22 = 10013;
                      j = 0;
                      sub_42B0F(word_199908, 10013, SWORD2(v145), 0, 0);
                    }
                    v98 = sub_3AFB3(v86);
                    if ( word_1998CE )
                      v98 = sub_3FBFE(1);
                  }
                }
                else
                {
                  if ( *(_BYTE *)(313 * v86 + combatUnits_192864 + 64) != 4 )
                  {
                    if ( word_1998CE && word_199908 != currentPlayer_19999C )
                      sub_42B0F(word_199908, 10006, SWORD2(v145), 0, 0);
                    j = v86;
                    v99 = 313 * v86;
                    v128 = 20 * *(uint8_t *)(combatUnits_192864 + v99 + 34);
                    v125 = 20 * *(uint8_t *)(combatUnits_192864 + v99 + 33);
                    v100 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
                    v101 = (int16_t)(20 * *(uint8_t *)(v100 + 33));
                    sub_38B5E(curCombatUnit_1998F8, v101, (int16_t)(20 * *(uint8_t *)(v100 + 34)), v86, v125, v128, 0);
                    SetupCombatControls_465D0();
                    sub_46CC8(curCombatUnit_1998F8, v101);
                    v22 = 0;
                    do
                    {
                      v102 = 313 * curCombatUnit_1998F8 + combatUnits_192864 + 11 * (int16_t)v22;
                      if ( !*(_BYTE *)(v102 + 90) )
                        *(_BYTE *)(v102 + 90) = 1;
                      ++v22;
                    }
                    while ( (int16_t)v22 < 8 );
                    goto LABEL_311;
                  }
                  v22 = (int)&v130;
                  LoadKenText_58F1E(80, (char *)&v130, 80);
                  ApplyPaletteChanges_131F7B();
                  LOWORD(v98) = ShowMessage_77423((int)&v130);
                }
                RedrawCombatScreen_2C601(v98, v22);
              }
            }
          }
        }
        else if ( !word_1998D4
               || v86 <= -1
               || v86 >= numCombatUnits_1998C0
               || (v22 = 313 * v86, *(_BYTE *)(v22 + combatUnits_192864 + 36)) )
        {
          if ( word_1998E8 )
          {
            v22 = v86;
            if ( v86 > -1 && v86 < numCombatUnits_1998C0 && !*(_BYTE *)(combatUnits_192864 + 313 * v86 + 36) )
              sub_459E7(curCombatUnit_1998F8, v86);   /* wave 184: 447CE edx = target */
          }
        }
        else
        {
          SelectCombatUnit_33C05(v86);
        }
LABEL_135:
        a3 = 0;
LABEL_341:
        if ( a3 == word_19989A )
        {
          if ( word_1998CE && word_199908 != currentPlayer_19999C )
          {
            v22 = 10004;
            j = 0;
            sub_42B0F(word_199908, 10004, 0, 0, 0);
          }
          sub_38858(curCombatUnit_1998F8);
          word_19296C[word_1998D8] = -1;
          v104 = Hook150_1E17BD((int16_t)a1, v22);   /* 1.50 044BCA; wave 184: 455A4 result -> var_38 */
          *(_DWORD *)&v147[4] = v104;
          if ( word_1998CE )
            sub_3FBFE(1);
          sub_117174(3);
          a3 = 0;
        }
        if ( !*(_WORD *)&v147[4] )
        {
          if ( !word_19994C && (v22 = v156, (_WORD)v156 == *(_WORD *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 61)) )
          {
            v106 = SetPageOff_124D41();
            v107 = CombatAnimationTick_2F4EE();
            TogglePagesWithAudio_1077D(v107, 0, 0, 0);
          }
          else
          {
            SetupCombatControls_465D0();
            sub_46CC8(curCombatUnit_1998F8, v22);
            RedrawCombatScreen_2C601(0, v22);
          }
        }
LABEL_353:
        ReleaseTime_12C2C6(1);
      }
      if ( curCombatUnit_1998F8 )
      {
        v22 = (int)&v130;
        LoadKenText_58F1E(57, (char *)&v130, 80);
        ApplyPaletteChanges_131F7B();
        v64 = ConfirmDialog_77658((int)&v130);   /* wave 182: YES/NO answer was dropped */
        if ( (_WORD)v64 )
        {
          word_199876 = 1 - word_199876;
          sub_34C42((uint16_t)word_199876, (int)&v130);
          if ( word_1998CE && word_199908 != currentPlayer_19999C )
            sub_42B0F(word_199908, 10000, 0, 0, 0);
          v65 = curCombatUnit_1998F8;
          v66 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
          *(_WORD *)(v66 + 256) = 0;
          v67 = *(uint8_t *)(v66 + 49);
          *(_BYTE *)(v66 + 49) = 1;
          j = (int16_t)sub_3897A(v65);
          if ( g_orion150 )   /* 1.50 043F5B: sub_1E0D75 restores byte +31h first */
            *(_BYTE *)(v66 + 49) = v67;
          v68 = 313 * curCombatUnit_1998F8 + combatUnits_192864;
          v69 = 20 * *(uint8_t *)(v68 + 34);
          LOWORD(v68) = *(uint8_t *)(v68 + 33);
          v152 = v67;
          sub_39E15(curCombatUnit_1998F8, 20 * v68, v69, j);
          v22 = 313 * curCombatUnit_1998F8;
          v70 = v22 + combatUnits_192864;
          LOBYTE(v22) = v152;
          *(_BYTE *)(v70 + 49) = v152;
          word_19296C[word_1998D8] = -1;
          v71 = Hook150_1E17BD((int16_t)a1, v22);   /* 1.50 043FAA; wave 184: 455A4 result -> var_38 */
          *(_DWORD *)&v147[4] = v71;
          if ( word_1998CE )
            sub_3FBFE(1);
          goto LABEL_180;
        }
      }
      else
      {
        v22 = (int)&v130;
        LoadKenText_58F1E(56, (char *)&v130, 80);
        ApplyPaletteChanges_131F7B();
        LOWORD(v64) = ShowMessage_77423((int)&v130);
      }
      RedrawCombatScreen_2C601(v64, (int)&v130);
LABEL_180:
      a3 = 0;
      goto LABEL_181;
    }
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 459E7: using guessed type int sub_459E7(_DWORD);
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 133EF4: using guessed type int qsort(_DWORD, _DWORD, _DWORD, _DWORD);
// 17D853: using guessed type int16_t word_17D853;
// 18C9A8: using guessed type int16_t word_18C9A8[4979];
// 18F500: using guessed type int16_t word_18F500[];
// 18F510: using guessed type int16_t word_18F510[300];
// 190460: using guessed type int16_t word_190460;
// 190462: using guessed type int16_t word_190462;
// 190464: using guessed type int dword_190464;
// 190468: using guessed type int16_t word_190468;
// 19046A: using guessed type int16_t word_19046A;
// 19046C: using guessed type int16_t word_19046C;
// 19046E: using guessed type int16_t word_19046E;
// 192864: using guessed type int combatUnits_192864;
// 19296C: using guessed type int16_t word_19296C[];
// 192B10: using guessed type int16_t word_192B10[];
// 192B12: using guessed type int16_t word_192B12;
// 192B14: using guessed type int combatMissiles_192B14;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199206: using guessed type int16_t word_199206[15];
// 199876: using guessed type int16_t word_199876;
// 19987E: using guessed type int16_t word_19987E;
// 199888: using guessed type int16_t word_199888;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 199892: using guessed type int16_t word_199892;
// 199894: using guessed type int16_t word_199894;
// 199896: using guessed type int16_t word_199896;
// 199898: using guessed type int16_t word_199898;
// 19989A: using guessed type int16_t word_19989A;
// 19989C: using guessed type int16_t word_19989C;
// 19989E: using guessed type int16_t word_19989E;
// 1998A0: using guessed type int16_t word_1998A0;
// 1998A4: using guessed type int16_t word_1998A4;
// 1998A6: using guessed type int16_t word_1998A6;
// 1998A8: using guessed type int16_t word_1998A8;
// 1998AA: using guessed type int16_t word_1998AA;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998AE: using guessed type int16_t word_1998AE;
// 1998B0: using guessed type int16_t word_1998B0;
// 1998B2: using guessed type int16_t word_1998B2;
// 1998B4: using guessed type int16_t word_1998B4;
// 1998B6: using guessed type int16_t word_1998B6;
// 1998B8: using guessed type int16_t word_1998B8;
// 1998BA: using guessed type int16_t word_1998BA;
// 1998BC: using guessed type int16_t word_1998BC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998C4: using guessed type int16_t word_1998C4;
// 1998C6: using guessed type int16_t word_1998C6;
// 1998CC: using guessed type int16_t word_1998CC;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998D0: using guessed type int16_t word_1998D0;
// 1998D4: using guessed type int16_t word_1998D4;
// 1998D6: using guessed type int16_t word_1998D6;
// 1998D8: using guessed type int16_t word_1998D8;
// 1998DA: using guessed type int16_t word_1998DA;
// 1998DE: using guessed type int16_t word_1998DE;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998E4: using guessed type int16_t word_1998E4;
// 1998E6: using guessed type int16_t word_1998E6;
// 1998E8: using guessed type int16_t word_1998E8;
// 1998EC: using guessed type int16_t word_1998EC;
// 1998EE: using guessed type int16_t word_1998EE;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F4: using guessed type int16_t word_1998F4;
// 1998F6: using guessed type int16_t word_1998F6;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;
// 199900: using guessed type int16_t word_199900;
// 199906: using guessed type int16_t word_199906;
// 199908: using guessed type int16_t word_199908;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999AC: using guessed type int16_t word_1999AC;
// 19B574: using guessed type int dword_19B574;
// 19B578: using guessed type int16_t word_19B578;


//----- (00044EA4) --------------------------------------------------------
void sub_44EA4_131( int a1)
{
  int16_t i; // si
  int v3; // eax
  int16_t v4; // dx
  int v5; // eax
  int16_t v6; // cx
  int v7 = 0; // edx
  int v8; // eax
  int v9; // eax
  int v10; // edx
  int16_t v11; // bx
  int v12; // edx
  int16_t *v13; // eax
  int v14; // eax
  int v15; // edx
  int v16; // eax
  int v17; // eax
  int16_t j; // cx
  int v19; // eax
  int v20; // edx
  int v21; // edx
  int16_t v22; // si
  int v23; // eax
  int16_t v24; // ax
  int v25; // esi
  int *v26; // edx
  int v27 = 0; // eax
  int16_t v28; // si
  int v29 = 0; // edx
  int16_t *v30; // eax
  int16_t v31; // dx
  int v32; // eax
  _WORD v33[600]; // [esp+0h] [ebp-4D4h]
  int v34; // [esp+4B0h] [ebp-24h]
  int v35; // [esp+4B4h] [ebp-20h]
  int v36; // [esp+4B8h] [ebp-1Ch]
  _DWORD v37[2]; // [esp+4BCh] [ebp-18h] BYREF
  int v38; // [esp+4C4h] [ebp-10h]
  int v39; // [esp+4C8h] [ebp-Ch]
  int v40; // [esp+4CCh] [ebp-8h]
  int v41; // [esp+4D0h] [ebp-4h] BYREF

  v40 = 0;
  while ( !Hook150_1E1C4F((_WORD)v40) )   /* 1.50 044EBB */
  {
    v40 = 1;
    v38 = 0;
    v36 = 0;
    for ( i = 0; i < 300; ++i )
    {
      v3 = combatMissiles_192B14 + 26 * i;
      v4 = *(_WORD *)(v3 + 6);
      if ( *(int16_t *)v3 > 0 && *(int16_t *)(v3 + 19) > 0 && Hook150_1E1C33(v3) )   /* 1.50 044F03 */
      {
        if ( word_17D853 && Hook150_1E1C76(v3)   /* 1.50 044F13 */
          || !word_17D853
          && (*(uint8_t *)(combatUnits_192864 + 313 * v4 + 32) == a1
           || a1 == combatDefender_19988E
           && (v5 = combatMissiles_192B14 + 26 * i, v6 = *(_WORD *)(v5 + 4), v6 == *(_WORD *)(v5 + 6))
           && *(uint8_t *)(combatUnits_192864 + 313 * v6 + 32) != a1) )
        {
          if ( *(_BYTE *)(combatMissiles_192B14 + 26 * i + 8) )
          {
            v9 = 26 * v4;
            v10 = combatMissiles_192B14 + v9;
            LOWORD(v9) = *(_WORD *)(combatMissiles_192B14 + v9 + 9);
            v41 = v9;
            LOWORD(v9) = *(_WORD *)(v10 + 11);
            v37[0] = v9;
          }
          else
          {
            GetCombatUnitSize_49ED1(v4, &v41, v37);
            HIWORD(v7) = HIWORD(combatUnits_192864);
            v8 = combatUnits_192864 + 313 * v4;
            LOWORD(v7) = *(uint8_t *)(v8 + 33);
            v41 += 20 * v7;
            LOWORD(v8) = *(uint8_t *)(v8 + 34);
            v37[0] += 20 * v8;
          }
          v34 = i;
          v11 = (uint8_t)sub_3CEB7(i, v41, SLOWORD(v37[0]), *(uint8_t *)(combatMissiles_192B14 + 26 * i + 22));
          if ( sub_3CE4F(v34) )
            v36 = 1;
          v12 = combatMissiles_192B14 + 26 * i;
          if ( (_WORD)v41 != *(_WORD *)(v12 + 9) || LOWORD(v37[0]) != *(_WORD *)(v12 + 11) )
            v40 = 0;
          if ( v11 == 1 )
          {
            v13 = (int16_t *)(combatMissiles_192B14 + 26 * i);
            if ( byte_17F80F[28 * *v13] != 4 || *((_BYTE *)v13 + 25) == 1 )
            {
              v14 = (int16_t)v38;
              v15 = combatMissiles_192B14;
              v33[(int16_t)v38] = i;
              LOWORD(v15) = *(_WORD *)(v15 + 26 * i + 6);
              ++v38;
              v33[v14 + 300] = v15;
            }
          }
        }
      }
    }
    if ( (_WORD)v36 )
    {
      v16 = SetPageOff_124D41();
      v17 = CombatAnimationTick_2F4EE();
      TogglePagesWithAudio_1077D(v17, 0, 0, 0);
    }
    for ( j = 0; j < (int16_t)v38; ++j )
    {
      v21 = j;
      v35 = (int16_t)v33[v21];
      v22 = *(_WORD *)(26 * v35 + combatMissiles_192B14 + 6);
      if ( v22 == v33[v21 + 300] )
      {
        v23 = combatUnits_192864 + 313 * v22;
        if ( !(g_orion150 && *(_BYTE *)(combatMissiles_192B14 + 26 * v35 + 8) == 1)   /* 1.50 04512C: sub_1E1CD2 */
          && (*(_BYTE *)(v23 + 36)
          || (LOWORD(v23) = *(uint8_t *)(v23 + 32), v37[1] = v23, sub_3BB3D(v35) == (_WORD)v23)
          && v22 != *(_WORD *)(combatMissiles_192B14 + 26 * (int16_t)v33[j] + 4)) )
        {
          RemoveMissile_3BC80(v33[j]);
        }
        else
        {
          if ( *(_BYTE *)(combatMissiles_192B14 + 26 * j + 8) )
          {
            v19 = 26 * v22;
            v20 = v19 + combatMissiles_192B14;
            LOWORD(v19) = *(_WORD *)(v19 + combatMissiles_192B14 + 9);
            v41 = v19;
            LOWORD(v19) = *(_WORD *)(v20 + 11);
            v37[0] = v19;
          }
          else
          {
            v24 = v22;
            v25 = 313 * v22;
            v26 = &v41;
            GetCombatUnitSize_49ED1(v24, &v41, v37);
            HIWORD(v27) = HIWORD(combatUnits_192864);
            LOWORD(v26) = *(uint8_t *)(v25 + combatUnits_192864 + 33);
            v41 += 20 * (_DWORD)v26;
            LOWORD(v27) = *(uint8_t *)(v25 + combatUnits_192864 + 34);
            v37[0] += 20 * v27;
          }
          sub_3D2DF((int16_t)v33[j], (int16_t)v41, SLOWORD(v37[0]));
        }
      }
    }
  }
  v28 = 0;
  while ( 1 )
  {
    HIWORD(v29) = HIWORD(combatMissiles_192B14);
    v30 = (int16_t *)(combatMissiles_192B14 + 26 * v28);
    LOWORD(v29) = v30[3];
    v39 = v29;
    if ( *v30 <= 0 || byte_17F80F[28 * *v30] == 4 || *((_BYTE *)v30 + 23) == 0xFF || *((_BYTE *)v30 + 8) )
    {
      v32 = combatMissiles_192B14 + 26 * v28;
      if ( *(_BYTE *)(v32 + 23) == 0xFF )
        *(_BYTE *)(v32 + 23) = 0;
    }
    else if ( word_17D853 ? Hook150_1E1CB2()   /* 1.50 04520A */
           : *(uint8_t *)(combatUnits_192864 + 313 * (int16_t)v39 + 32) == a1
           || a1 == combatDefender_19988E
           && (v31 = v30[2], v31 == (_WORD)v39)
           && *(uint8_t *)(combatUnits_192864 + 313 * v31 + 32) != a1 )
    {
      ++*(_BYTE *)(combatMissiles_192B14 + 26 * v28 + 23);
    }
    if ( ++v28 >= 300 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x42DE1 je epilog funkce */
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 17D853: using guessed type int16_t word_17D853;
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 19988E: using guessed type int16_t combatDefender_19988E;


//----- (0004528F) --------------------------------------------------------
int GetCombatUnitSpeed_4528F( int a1)
{
  int v2; // ecx
  int v3 = 0; // ebx
  int16_t v4; // bx
  int v5; // ecx
  int v6; // eax
  int v7; // eax
  int16_t i; // cx
  int16_t j; // dx
  int v10; // eax
  int v11; // edi
  int16_t v12; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 313 * a1;
  if ( (g_orion150 ? *(_BYTE *)(v2 + combatUnits_192864 + 31) == 0xFF : !*(_BYTE *)(v2 + combatUnits_192864 + 49))   /* 1.50 452A8: byte +1Fh == FFh */
    || sub_3E57C(a1) )
  {
LABEL_3:
    LOWORD(v3) = 0;
    goto LABEL_28;
  }
  v4 = *(uint8_t *)(v2 + combatUnits_192864 + 58);
  if ( (uint16_t)GetBit_1276F0(v2 + combatUnits_192864 + 76, 2u) == 1
    && !(uint16_t)GetBit_1276F0(v2 + combatUnits_192864 + 178, 2u) )
  {
    v4 += 5;
  }
  v5 = combatUnits_192864 + 313 * a1;
  if ( *(_BYTE *)(v5 + 32) > 9u )
    v6 = *(int16_t *)(v5 + 256) * v4 / *(int16_t *)(v5 + 202);
  else if ( g_orion150 && !*(_BYTE *)(v5 + 49) )   /* 1.50 045314: sub_1E14B6 */
    v6 = 0;
  else
    v6 = v4
       * (*(int16_t *)(v5 + 256) - *(int16_t *)(v5 + 202) / 2)
       / (*(int16_t *)(v5 + 202) - *(int16_t *)(v5 + 202) / 2);
  LOWORD(v3) = v6;
  if ( (v6 & 0x8000u) != 0 )
    LOWORD(v3) = 0;
  v7 = combatUnits_192864 + 313 * a1;
  if ( *(_BYTE *)(v7 + 32) < 8u && (uint8_t)players_197F98[*(uint8_t *)(v7 + 32)].traits[29] )
    LOWORD(v3) = v3 + 4;
  if ( (int16_t)v3 > 0 )
  {
    v12 = 0;
    for ( i = 0; i < numCombatUnits_1998C0; ++i )
    {
      if ( *(uint8_t *)(combatUnits_192864 + 313 * i + 66) == a1 && sub_42A27(i) )
      {
        for ( j = 0; j < 8; ++j )
        {
          v10 = 11 * j + combatUnits_192864 + 313 * i;
          if ( *(_WORD *)(v10 + 82) == 39 )
            v12 += *(uint8_t *)(v10 + 84);
        }
      }
    }
    v11 = *(uint8_t *)(combatUnits_192864 + 313 * a1 + 37) + 1;
    if ( g_orion150 )   /* 1.50 045411: sub_1E03ED, table 23DD84 */
      v11 = *Hook150_Eseg(0x23DD84 + *(uint8_t *)(combatUnits_192864 + 313 * a1 + 37));
    if ( v12 >= v11 )
      goto LABEL_3;
    v3 = (int16_t)v3 - (int16_t)v3 * v12 / v11;
    if ( (int16_t)v3 < 1 )
      LOWORD(v3) = 1;
  }
LABEL_28:
  if ( (int16_t)v3 <= 0 && !g_orion150 )   /* 1.50 4543E: jmp */
    *(_BYTE *)(combatUnits_192864 + 313 * a1 + 75) = 0;
  return (int16_t)v3;   /* wave 184: 45454 mov eax, ebx */
}
// 192864: using guessed type int combatUnits_192864;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004545B) --------------------------------------------------------
int sub_4545B(int a1, int a2)
{
  int16_t v2; // di
  int16_t v3; // bx
  int16_t i; // si
  uint8_t *v5; // eax
  int v6; // edx

  v2 = 0;
  v3 = 0;
  if ( *(_BYTE *)(combatUnits_192864 + 36) != 5 )
    v3 = (uint16_t)GetCombatColonyDefenseFlags_3A142(a1, a2) != 0;
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    v5 = (uint8_t *)(combatUnits_192864 + 313 * i);
    if ( v5[36] != 5 && !v5[176] )
    {
      if ( v5[32] == combatAttacker_1998AC )
        ++v2;
      else
        ++v3;
    }
  }
  /* wave 184: 454C3 - the result Hex-Rays lost (edx) */
  v6 = 0;
  if ( word_199890 > 50 )
    v6 = v3 > 0 ? -1 : 666;
  if ( v2 <= 0 )
    return v3 > 0 ? -1 : 666;
  if ( v3 <= 0 )
    return 1;
  return v6;
}
// 192864: using guessed type int combatUnits_192864;
// 199890: using guessed type int16_t word_199890;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (00045507) --------------------------------------------------------
void sub_45507( int a1, int a2, int a3)
{
  int v4; // edx
  int i; // ecx
  int v6; // eax
  int j; // ecx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a1 || (int16_t)GetCombatColonyDefenseFlags_3A142(a2, a3) > 0 )
  {
    v4 = -1;
    for ( i = 0; (int16_t)i < numCombatUnits_1998C0 && word_19296C[(int16_t)i] != -10; ++i )
    {
      if ( a1 == word_19296C[(int16_t)i] )
        v4 = i;
    }
    v6 = (int16_t)v4;
    if ( (int16_t)v4 == -1 )
    {
      v4 = -1;
      for ( j = 0; (int16_t)j < numCombatUnits_1998C0; ++j )
      {
        v6 = (int16_t)v4;
        if ( (int16_t)v4 != -1 )
          break;
        v6 = 2 * (int16_t)j;
        if ( *(int16_t *)((char *)word_19296C + v6) == -1 )
        {
          v4 = j;
          word_19296C[(int16_t)j] = a1;
        }
      }
    }
    word_1998D8 = v4;
    curCombatUnit_1998F8 = a1;
    RedrawCombatScreen_2C601(v6, v4);
  }
}
// 19296C: using guessed type int16_t word_19296C[];
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998D8: using guessed type int16_t word_1998D8;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (000455A4) --------------------------------------------------------
int sub_455A4(int a1, int a2)
{
  int16_t v2; // bx
  int v3; // ecx
  int16_t v4; // ax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int16_t v8; // ax
  int16_t v9; // ax
  int16_t v10; // [esp+0h] [ebp-4h]
  int v11 = 0; // edx - wave 184: 1 = no ship left to move

  v2 = word_1998D8;
  v3 = 0;
  v10 = curCombatUnit_1998F8;
  v4 = Hook150_1E079A(0, word_1998D8);   /* 1.50 0455C1; wave 184: 455BC result */
  if ( !v4 )
  {
    while ( 1 )
    {
      if ( word_19296C[++word_1998D8] == -10 )
      {
        if ( (uint16_t)word_1998D8 > 1u )
          word_1998D8 = 0;
        else
          word_1998D8 = v2;
      }
      if ( !word_19296C[word_1998D8] && (uint16_t)GetCombatColonyDefenseFlags_3A142(v3, v2) )
        v3 = 1;
      if ( v2 == word_1998D8 )
        break;
      if ( word_19296C[word_1998D8] || (_WORD)v3 )
      {
        v5 = word_19296C[word_1998D8];
        if ( v5 != -1 )
        {
          a2 = *(uint8_t *)(combatUnits_192864 + 313 * v5 + 32);
          if ( !word_199206[a2] && sub_42A27(v5) )
            break;
        }
      }
    }
    if ( word_1998D8 >= 0 )
      curCombatUnit_1998F8 = word_19296C[word_1998D8];
    else
      curCombatUnit_1998F8 = -1;
    if ( curCombatUnit_1998F8 < 0 )
    {
      word_1998D8 = v2;
      curCombatUnit_1998F8 = v10;
      v11 = 1;   /* wave 184: 45818 mov edx, 1 */
    }
    else
    {
      if ( word_17D853 || !(uint16_t)GetCombatUnitScreenPos_339A7(curCombatUnit_1998F8, a2, v2) && word_19B578 )
      {
        v6 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
        a2 = *(uint8_t *)(v6 + 34);
        CenterCombatView_49D09(*(uint8_t *)(v6 + 33), a2);
      }
      SetupCombatControls_465D0();
      sub_46CC8(curCombatUnit_1998F8, a2);
      RedrawCombatScreen_2C601(0, a2);
      if ( *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) == combatAttacker_1998AC )
        v8 = word_192B10[0];
      else
        v8 = word_192B12;
      word_199900 = v8;
      if ( word_1998CE )
      {
        if ( *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) == combatAttacker_1998AC )
          v9 = combatDefender_19988E;
        else
          v9 = combatAttacker_1998AC;
        word_199908 = v9;
        if ( *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) == currentPlayer_19999C )
        {
          word_1998C4 = word_199906;
          NetSendMessage_F6816((int16_t)players_197F98[word_199908].networkPlayerId, 1003, (int)&word_1998C4, 2u);
        }
        sub_3FBFE(1);
      }
    }
    word_1998DA = 0;
    if ( word_1998E0 )
      sub_2C555();
  }
  return v4 ? 1 : v11;   /* wave 184: 455CB / 45845 mov eax, edx */
}
// 17D853: using guessed type int16_t word_17D853;
// 192864: using guessed type int combatUnits_192864;
// 19296C: using guessed type int16_t word_19296C[];
// 192B10: using guessed type int16_t word_192B10[];
// 192B12: using guessed type int16_t word_192B12;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199206: using guessed type int16_t word_199206[15];
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C4: using guessed type int16_t word_1998C4;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998D8: using guessed type int16_t word_1998D8;
// 1998DA: using guessed type int16_t word_1998DA;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;
// 199900: using guessed type int16_t word_199900;
// 199906: using guessed type int16_t word_199906;
// 199908: using guessed type int16_t word_199908;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19B578: using guessed type int16_t word_19B578;


//----- (0004584C) --------------------------------------------------------
_BOOL1 sub_4584C( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(313 * a1 + combatUnits_192864 + 11 * a2 + 90) == 1;
}
// 192864: using guessed type int combatUnits_192864;


//----- (0004586C) --------------------------------------------------------
_BOOL1 sub_4586C( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(313 * a1 + combatUnits_192864 + 11 * a2 + 90) != 1;
}
// 192864: using guessed type int combatUnits_192864;


//----- (0004588C) --------------------------------------------------------
int sub_4588C(int result)
{
  int16_t v1; // bx
  int16_t i; // dx
  int v3; // eax

  v1 = result;
  for ( i = 0; i < numCombatUnits_1998C0; ++i )
  {
    if ( *(uint8_t *)(313 * i + combatUnits_192864 + 74) == v1 )
      sub_3AFB3(i);
    v3 = 313 * i + combatUnits_192864;
    if ( *(uint8_t *)(v3 + 311) == v1 && !(g_orion150 && *Hook150_Eseg(0x23FCDE + i) == 1) )   /* 1.50 0458D2: sub_1E1DB5 */
    {
      *(_BYTE *)(v3 + 310) = 0;
      *(_BYTE *)(v3 + 311) = -1;
    }
    result = 313 * i + combatUnits_192864;
    if ( *(uint8_t *)(result + 66) == v1 )
      *(_BYTE *)(result + 66) = -1;
    if ( g_orion150 )   /* 1.50 0458F8: sub_1E0CEE - the same for ship v1 against ship i, then sub_1F9EFF(i) */
    {
      uint8_t *r = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v1);

      r[66] = 0xFF;
      if ( r[311] == i )
      {
        r[310] = 0;
        r[311] = 0xFF;
      }
      Hook150_1E0DC1(i);
    }
  }
  if ( g_orion150 )   /* 1.50 045906: sub_1E0D2E */
  {
    Hook150_1E0DC1(v1);
    if ( *Hook150_Eseg(0x23F0F1) == 1 )
      sub_35F0A();
  }
  return result;
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004590D) --------------------------------------------------------
int sub_4590D()
{
  int16_t i; // ax
  int v1; // edx
  int v2; // ecx

  if ( g_orion150 )   /* 1.50 04590D: xor eax, eax; retn */
    return 0;
  /* wave 184: 4595F jmp 42A5B (mov eax, edx) */
  v2 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
  v1 = *(int16_t *)(v2 + 61) <= 0;
  for ( i = 0; i < 8; ++i )
  {
    if ( *(uint8_t *)(v2 + 11 * i + 91) )
      v1 = 0;
  }
  return v1;
}
// 192864: using guessed type int combatUnits_192864;


//----- (00045964) --------------------------------------------------------
int sub_45964( int a1)
{
  int v2; // edx
  int16_t v3; // ax
  int result; // eax
  int v5; // ecx
  int v6; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    v2 = a1;
    v3 = sub_33B19(a1);   /* wave 184: 45987 test ax, ax */
    if ( !v3 )
      CenterCombatView_49D09(*(uint8_t *)(combatUnits_192864 + 313 * v2 + 33), *(uint8_t *)(combatUnits_192864 + 313 * v2 + 34));
    sub_32D94(a1);
  }
  result = Hook150_1E19E2(a1);   /* 1.50 0459B6 */
  if ( !(_WORD)result )
  {
    v5 = 313 * a1;
    v6 = combatUnits_192864;
    *(_BYTE *)(v5 + combatUnits_192864 + 36) = 5;
    *(_BYTE *)(v5 + v6 + 75) = 2;
    sub_3891E(a1);
    return sub_4588C(a1);
  }
  return result;
}
// 192864: using guessed type int combatUnits_192864;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F6: using guessed type int16_t word_1998F6;


//----- (000459E7) --------------------------------------------------------
/* wave 184: written from asm 459E7-45EA6 (Hex-Rays failed) - the player's boarding / assault order:
   a1 = eax own ship, a2 = edx target ship */
void sub_459E7_131(int a1, int a2)
{
  int16_t v60 = (int16_t)a1;  // [ebp-60h] push eax
  int16_t v_si = (int16_t)a2; // esi
  int16_t vC;                 // [ebp-0Ch] distance
  int16_t v8;                 // [ebp-8] 4 = transporters, 1 = marines
  int v4;                     // [ebp-4] troops (sub_37308 gets its address)
  char v5C[80];               // [ebp-5Ch] message
  char v_cl;                  // cl - 1 = go on
  int16_t v_di;               // edi - sub_372BD choice
  int16_t v_ax;
  int v_msg;
  uint8_t *v_t;
  uint8_t *v_s;

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  vC = (int16_t)Hook150_1E0C69(v60, v_si);   /* 1.50 0459FA */
  v_cl = 1;
  v8 = CombatUnitHasWorkingSystem_4B0D3(v60, 35) ? Hook150_CodeDw(0x45A18, 4) : Hook150_CodeDw(0x45A21, 1);   /* 45A0B */
  v_t = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_si);
  v_msg = 0;
  if ( v_t[32] > 8u )
    v_msg = 62;   /* 45A3C */
  else if ( !v_si )
    v_msg = 63;
  else if ( v_t[32] == *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) )
    v_msg = v_t[176] ? 65 : 64;   /* 45A8D own side */
  else if ( vC > v8 )
    v_msg = 66;   /* 45AC3 too far */
  else if ( v8 != Hook150_CodeByte(0x45AE2, 4) && (int16_t)GetCombatUnitSpeed_4528F(v_si) > 0 )
    v_msg = 67;   /* 45AE7 */
  else if ( !*(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 175) )
    v_msg = 68;   /* 45B03 no marines */
  if ( v_msg )
  {
    LoadKenText_58F1E(v_msg, v5C, 80);
    ApplyPaletteChanges_131F7B();
    sub_77433((int)(intptr_t)v5C);
    RedrawCombatScreen_2C601(0, 0);   /* 45BDB */
    return;   /* 45BE0 cl = 0 */
  }
  if ( v8 == Hook150_CodeByte(0x45B36, 4) && (vC > Hook150_CodeByte(0x45B41, 1) || *(int16_t *)(v_t + 59) > 0) )   /* 45B32 */
  {
    v_ax = (int16_t)AngleToQuadrant_39DE0((int16_t)sub_32A20(v_si, v60));
    if ( *(int16_t *)(v_t + 2 * v_ax + 41) > 0 )   /* 45B7A shields in that direction */
    {
      LoadKenText_58F1E(69, v5C, 80);
      ApplyPaletteChanges_131F7B();
      sub_77433((int)(intptr_t)v5C);
      RedrawCombatScreen_2C601(0, 0);
      v_cl = 0;
    }
    if ( (uint16_t)CombatUnitHasWorkingSystem_4B0D3(v_si, 13) )   /* 45BA8 */
    {
      LoadKenText_58F1E(70, v5C, 80);
      ApplyPaletteChanges_131F7B();
      sub_77433((int)(intptr_t)v5C);
      RedrawCombatScreen_2C601(0, 0);
      v_cl = 0;
    }
  }
  if ( !v_cl )
    return;
  v_di = (int16_t)sub_372BD(curCombatUnit_1998F8, (_WORD *)&v4);   /* 45BF2 */
  if ( !v_di )
    return;
  *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 175) -= (uint8_t)v4;
  if ( v8 == Hook150_CodeByte(0x45C23, 4) && ((g_orion150 ? vC > Hook150_CodeByte(0x45C2A, 1) : vC != 1) || *(int16_t *)(intptr_t)(combatUnits_192864 + 313 * v_si + 59) > 0) )   /* 45C1F; 1.50 45C2B: jg */
  {
    if ( (uint16_t)CombatUnitHasWorkingSystem_4B0D3(v_si, 7) )
      v4 = (v4 & ~0xFFFF) | (uint16_t)((int16_t)v4 / 3);   /* 45C58 cwd; idiv bx */
    if ( (int16_t)v4 <= 0 && !g_orion150 )   /* 1.50 45C68: nop */
      v_di = 0;
  }
  if ( word_1998CE && (v_di == 1 || v_di == 2) )   /* 45C6A */
  {
    v_ax = *(uint8_t *)(combatUnits_192864 + 313 * v60 + 32) == (uint16_t)combatAttacker_1998AC ? combatDefender_19988E : combatAttacker_1998AC;
    if ( v_ax != currentPlayer_19999C )
      sub_42B0F(v_ax, 10015, v_si, (int16_t)v4, v_di);
  }
  if ( v_di == 1 || v_di == 2 )
  {
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * curCombatUnit_1998F8);
    if ( v_s[64] == 1 )   /* 45CEB */
    {
      if ( word_1998F6 == 1 && !word_1998E0 )
        sub_ACB4A(curCombatUnit_1998F8, 2);
      *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 64) = 2;
      Hook150_1F9EC7(combatUnits_192864 + 313 * curCombatUnit_1998F8);   /* 1.50 045D22, 045DFC: sub_1E1923 */
    }
    else if ( v_s[64] == 4 )
    {
      if ( word_1998F6 == 1 && !word_1998E0 )
        sub_ACB4A(curCombatUnit_1998F8, 5);
      *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 64) = 6;
    }
    if ( v_di == 1 )
    {
      sub_388B8(curCombatUnit_1998F8);   /* 45D66 */
      sub_37308(curCombatUnit_1998F8, v_si, (int)(intptr_t)&v4, 0);
      *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 175) += (uint8_t)v4;
    }
    else
    {
      sub_388B8(curCombatUnit_1998F8);   /* 45E40 */
      v_t = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_si);
      sub_37DA8(curCombatUnit_1998F8, v_si, (int16_t)v4, (int16_t)(20 * v_t[33]), (int16_t)(20 * v_t[34]));
    }
  }
  word_1998E8 = 0;   /* 45E84 */
  if ( word_1998CE )
    sub_3FBFE(1);
}


//----- (00045EA7) --------------------------------------------------------
void sub_45EA7()
{
  int16_t v0; // si
  int16_t *v1; // ebx
  int16_t v2; // bx
  int16_t v3; // ax
  _WORD *v4; // eax
  int v5; // ebx
  int v6; // eax
  int v7; // [esp+4h] [ebp-18h]
  int16_t v8; // [esp+8h] [ebp-14h]
  int16_t v9; // [esp+14h] [ebp-8h]

  word_1998FA = 0;
  SetWindow_128AB6(0, 0, 639, 350);
  EnableClipping_12B634();
  v0 = 0;
  while ( 1 )
  {
    v1 = (int16_t *)(26 * v0 + combatMissiles_192B14);
    v7 = 26 * v0;
    if ( *v1 > 0 && IsInCombatView_3D259((*(int16_t *)((char *)v1 + 9) - 8) / 20, (*(int16_t *)((char *)v1 + 11) - 8) / 20) )
    {
      v2 = *(_WORD *)(v7 + combatMissiles_192B14 + 9) - 20 * combatViewX_1998F0;
      v3 = *(_WORD *)(v7 + combatMissiles_192B14 + 11);
      v8 = v3 - 20 * combatViewY_1998F2 - 8;
      v9 = v3 - 20 * combatViewY_1998F2 - 16;
      word_18F510[v0] = AddHiddenFieldClipped_114A00(v2 - 16, v9, v2 - 8, v8, &unk_178E18, 0);
      v4 = (_WORD *)(12 * (v0 + 577) + dword_19287C);
      v4[1] = 0;
      *v4 = 12;
      v4[2] = v2 - 16;
      v4[4] = v2 - 8;
      v4[3] = v9;
      ++word_1998FA;
      v4[5] = v8;
    }
    else
    {
      v5 = v0 + 577;
      word_18F08E[v5] = -1000;
      v5 *= 12;
      v6 = dword_19287C;
      *(_WORD *)(v5 + dword_19287C + 4) = 0;
      *(_WORD *)(v5 + v6 + 8) = 0;
      *(_WORD *)(v5 + v6 + 6) = 0;
      *(_WORD *)(v5 + v6 + 10) = 0;
      *(_WORD *)(v5 + v6 + 2) = 0;
      *(_WORD *)(v5 + v6) = 0;
    }
    if ( ++v0 >= 300 )
    {
      DisableClipping_12B65C();
      ResetWindow_128BE7();
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x42DE1 je epilog funkce */
    }
  }
}
// 18F08E: using guessed type int16_t word_18F08E[529];
// 18F510: using guessed type int16_t word_18F510[300];
// 19287C: using guessed type int dword_19287C;
// 192B14: using guessed type int combatMissiles_192B14;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998FA: using guessed type int16_t word_1998FA;


//----- (0004602A) --------------------------------------------------------
void sub_4602A()
{
  int16_t v0; // bx
  int v1; // eax
  int16_t v2; // bx
  int v3; // eax
  int v4; // eax
  int16_t v5; // bx
  int16_t k; // si
  int16_t v7; // dx
  int16_t v8; // cx
  int16_t i; // si
  int v10; // eax
  int16_t j; // dx
  int v12; // eax
  int v13; // eax
  int16_t v14; // bx
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax

  if ( word_199876 == 1 )
  {
    word_192C80[0] = 617;
    word_192C82[0] = 292;
    word_192C84[0] = 446;
    word_192C86[0] = 374;
    word_192C88[0] = 472;
    word_192C8A = 623;
    word_192C8C = 271;
    word_192C8E = 362;
    word_192C90 = 330;
    word_192C92 = 386;
    word_192C94 = 624;
    word_192C96 = 332;
    word_192C98 = 362;
    word_192C9A = 394;
    word_192C9C = 386;
    word_192C9E = 625;
    word_192CA0 = 271;
    word_192CA2 = 389;
    word_192CA4 = 330;
    word_192CA6 = 414;
    word_192CA8 = 626;
    word_192CAA = 333;
    word_192CAC = 389;
    word_192CAE = 394;
    word_192CB0 = 414;
    word_192CB2 = 627;
    word_192CB4 = 271;
    word_192CB6 = 418;
    word_192CB8 = 330;
    word_192CBA = 441;
    word_192CBC = 628;
    word_192CBE = 333;
    word_192CC0 = 418;
    word_192CC2 = 394;
    word_192CC4 = 441;
    v0 = 7;
  }
  else
  {
    word_192C80[0] = 695;
    word_192C82[0] = 282;
    word_192C84[0] = 350;
    word_192C86[0] = 384;
    word_192C88[0] = 371;
    word_192C8A = 696;
    word_192C8C = 264;
    word_192C8E = 383;
    word_192C90 = 407;
    word_192C92 = 396;
    word_192C94 = 697;
    word_192C96 = 264;
    word_192C98 = 399;
    word_192C9A = 407;
    word_192C9C = 412;
    word_192C9E = 698;
    word_192CA0 = 264;
    word_192CA2 = 415;
    word_192CA4 = 407;
    word_192CA6 = 428;
    word_192CA8 = 699;
    word_192CAA = 264;
    word_192CAC = 431;
    word_192CAE = 407;
    word_192CB0 = 444;
    word_192CB2 = 700;
    word_192CB4 = 264;
    word_192CB6 = 447;
    word_192CB8 = 407;
    word_192CBA = 460;
    v0 = 6;
  }
  v1 = 5 * v0;
  word_192C80[v1] = 618;
  word_192C82[v1] = 10;
  word_192C84[v1] = 360;
  word_192C86[v1] = 106;
  v2 = v0 + 1;
  word_192C88[v1] = 471;
  v3 = 5 * v2;
  word_192C82[v3] = 502;
  word_192C84[v3] = 360;
  word_192C86[v3] = 626;
  word_192C88[v3] = 471;
  ++v2;
  word_192C80[v3] = (word_1998DA == 1) + 620;
  v4 = 5 * v2;
  word_192C80[v4] = 622;
  word_192C82[v4] = 399;
  word_192C84[v4] = 360;
  word_192C86[v4] = 495;
  v5 = v2 + 1;
  word_192C88[v4] = 471;
  if ( word_1998D6 )
  {
    v8 = 0;
    for ( i = 0; i < 39; ++i )
    {
      if ( (uint16_t)GetBit_1276F0(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 76, i) == 1 )
      {
        v10 = 5 * (v8++ + v5);
        word_192C80[v10] = *(int16_t *)((char *)&word_17EEE6 + 47 * i);
      }
    }
    for ( j = v5 + v8; j < v5 + v8 + 8; ++j )
    {
      v12 = 5 * j;
      word_192C80[v12] = -1;
    }
  }
  else
  {
    for ( k = v5; k < v5 + 8; ++k )
    {
      v7 = word_17F80D[14 * *(int16_t *)(11 * (k - v5) + combatUnits_192864 + 313 * curCombatUnit_1998F8 + 82)];
      word_192C80[5 * k] = v7;
      if ( !v7 )
        word_192C80[5 * k] = -1;
    }
  }
  v13 = 5 * v5;
  word_192C82[v13] = 114;
  word_192C84[v13] = 379;
  word_192C86[v13] = 264;
  v14 = v5 + 1;
  word_192C88[v13] = 389;
  v15 = 5 * v14;
  word_192C82[v15] = 114;
  word_192C84[v15] = 390;
  word_192C86[v15] = 264;
  ++v14;
  word_192C88[v15] = 400;
  v16 = 5 * v14;
  word_192C82[v16] = 114;
  word_192C84[v16] = 401;
  word_192C86[v16] = 264;
  ++v14;
  word_192C88[v16] = 411;
  v17 = 5 * v14;
  word_192C82[v17] = 114;
  word_192C84[v17] = 412;
  word_192C86[v17] = 264;
  ++v14;
  word_192C88[v17] = 422;
  v18 = 5 * v14;
  word_192C82[v18] = 114;
  word_192C84[v18] = 423;
  word_192C86[v18] = 264;
  ++v14;
  word_192C88[v18] = 433;
  v19 = 5 * v14;
  word_192C82[v19] = 114;
  word_192C84[v19] = 434;
  word_192C86[v19] = 264;
  ++v14;
  word_192C88[v19] = 444;
  v20 = 5 * v14;
  word_192C82[v20] = 114;
  word_192C84[v20] = 445;
  word_192C86[v20] = 264;
  ++v14;
  word_192C88[v20] = 455;
  v21 = 5 * v14;
  word_192C82[v21] = 114;
  word_192C84[v21] = 456;
  word_192C86[v21] = 264;
  word_192C88[v21] = 467;
  v22 = 5 * (int16_t)(v14 + 1);
  word_192C80[v22] = 629;
  word_192C82[v22] = 113;
  word_192C84[v22] = 360;
  word_192C86[v22] = 265;
  word_192C88[v22] = 471;
  SetHelpList_1196B8((int)word_192C80, (int16_t)(v14 + 2));
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x42DE1 je epilog funkce */
}
// 17EEE6: using guessed type int16_t word_17EEE6;
// 17F80D: using guessed type int16_t word_17F80D[];
// 192864: using guessed type int combatUnits_192864;
// 192C80: using guessed type int16_t word_192C80[];
// 192C82: using guessed type int16_t word_192C82[];
// 192C84: using guessed type int16_t word_192C84[];
// 192C86: using guessed type int16_t word_192C86[];
// 192C88: using guessed type int16_t word_192C88[];
// 192C8A: using guessed type int16_t word_192C8A;
// 192C8C: using guessed type int16_t word_192C8C;
// 192C8E: using guessed type int16_t word_192C8E;
// 192C90: using guessed type int16_t word_192C90;
// 192C92: using guessed type int16_t word_192C92;
// 192C94: using guessed type int16_t word_192C94;
// 192C96: using guessed type int16_t word_192C96;
// 192C98: using guessed type int16_t word_192C98;
// 192C9A: using guessed type int16_t word_192C9A;
// 192C9C: using guessed type int16_t word_192C9C;
// 192C9E: using guessed type int16_t word_192C9E;
// 192CA0: using guessed type int16_t word_192CA0;
// 192CA2: using guessed type int16_t word_192CA2;
// 192CA4: using guessed type int16_t word_192CA4;
// 192CA6: using guessed type int16_t word_192CA6;
// 192CA8: using guessed type int16_t word_192CA8;
// 192CAA: using guessed type int16_t word_192CAA;
// 192CAC: using guessed type int16_t word_192CAC;
// 192CAE: using guessed type int16_t word_192CAE;
// 192CB0: using guessed type int16_t word_192CB0;
// 192CB2: using guessed type int16_t word_192CB2;
// 192CB4: using guessed type int16_t word_192CB4;
// 192CB6: using guessed type int16_t word_192CB6;
// 192CB8: using guessed type int16_t word_192CB8;
// 192CBA: using guessed type int16_t word_192CBA;
// 192CBC: using guessed type int16_t word_192CBC;
// 192CBE: using guessed type int16_t word_192CBE;
// 192CC0: using guessed type int16_t word_192CC0;
// 192CC2: using guessed type int16_t word_192CC2;
// 192CC4: using guessed type int16_t word_192CC4;
// 199876: using guessed type int16_t word_199876;
// 1998D6: using guessed type int16_t word_1998D6;
// 1998DA: using guessed type int16_t word_1998DA;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (000465D0) --------------------------------------------------------
void SetupCombatControls_465D0()
{
  int v0 = 0; // edx
  int v1; // eax
  int v2; // edx
  int v3; // eax
  int v4; // edx
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // ax
  int v8; // edx
  uint16_t v9; // ax
  int v10; // eax
  int v11; // edx
  int16_t v12; // ax
  uint16_t v13; // ax
  int16_t v14; // di
  int v15; // esi
  int16_t v16; // dx
  int16_t v17; // ax
  int v18; // edx
  int64_t v19; // [esp-Ch] [ebp-10h]
  int64_t v20; // [esp-Ch] [ebp-10h]
  int64_t v21; // [esp-Ch] [ebp-10h]
  int v22; // [esp+0h] [ebp-4h]

  LOWORD(v0) = curCombatUnit_1998F8 > -1 && *(uint8_t *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 32) != combatAttacker_1998AC;
  v0 = (int16_t)v0;
  sub_4602A();
  if ( word_192B10[(int16_t)v0] != 1
    && (gameMode_199F3A == 1
     || (v0 = curCombatUnit_1998F8, curCombatUnit_1998F8 <= -1)
     || (v0 = 313 * curCombatUnit_1998F8, *(uint8_t *)(combatUnits_192864 + v0 + 32) == currentPlayer_19999C)
     || word_1998C6) )
  {
    ClearFields_11C2F0();
    if ( word_199876 == 1 )
    {
      sub_45EA7();
      HIDWORD(v19) = &word_19989E;
      LODWORD(v19) = &word_1998AA;
      word_1998DC = AddHotKey_114C72(byte_178E19, v0);
      word_1998BA = sub_114DCA(0, 0, 10, 10, 64, 36, v19, 0);
      if ( word_1998DA == 1 )
      {
        v5 = AddHiddenField_11438B(505, 370, 622, 464, &unk_178E18, 0);
        word_1998B4 = -1000;
        word_1998B0 = v5;
      }
      else
      {
        HIDWORD(v20) = &word_199894;
        LODWORD(v20) = &word_199892;
        v6 = sub_114DCA(500, 364, 1, 1, 121, 102, v20, 0);
        word_1998B0 = -1000;
        word_1998B4 = v6;
      }
      word_1998B8 = AddMultiButtonField_115383(114, 361, (int)&unk_178E18, (_WORD *)dword_192818, (int)&word_1998D6, 0, &unk_178E18, 41);
      word_19989C = AddMultiButtonField_115383(187, 361, (int)&unk_178E18, (_WORD *)dword_192848, (int)&word_1998D6, 1, &unk_178E18, 41);
      word_199898 = AddToggleButtonField_11523B(273, 364, (int)&unk_178E18, (_WORD *)dword_19286C, (int)&word_199902, byte_178E1B, 40);
      word_1998E6 = AddToggleButtonField_11523B(337, 364, (int)&unk_178E18, (_WORD *)dword_192874, (int)&word_1998D4, byte_178E1D, 40);
      word_1998EC = AddToggleButtonField_11523B(273, 392, (int)&unk_178E18, (_WORD *)dword_192860, (int)&word_1998E8, byte_178E1F, 40);
      word_199896 = (uint16_t)AddButtonField_1151B0(337, 392, (int)&unk_178E18, (_WORD *)dword_192870, byte_178E21, 40);
      word_1998A0 = (uint16_t)Hook150_1E17D1(273, 420, (int)&unk_178E18, (_WORD *)dword_192838, byte_178E23, 40);   /* 1.50 46936 */
      word_19989A = (uint16_t)AddButtonField_1151B0(337, 420, (int)&unk_178E18, (_WORD *)dword_192830, byte_178E25, 40);
      v7 = Hook150_1E0238(byte_178E27, 420);   /* 1.50 04696D */
      word_1998B2 = -100;
      word_1998B6 = -100;
      word_1998A6 = -100;
      word_1998A8 = -100;
      word_1998A4 = -100;
      v8 = v7;
      word_1998AE = -100;
      dword_19B574 = v7;
      if ( combatAttacker_1998AC < 8
        && (v8 = 3753 * combatAttacker_1998AC, *(_BYTE *)((uint8_t*)players_197F98 + v8 + 40) == 100)
        && combatDefender_19988E < 8
        && (v8 = 3753 * combatDefender_19988E, *(_BYTE *)((uint8_t*)players_197F98 + v8 + 40) == 100)
        || combatAttacker_1998AC < 8
        && (v8 = players_197F98[combatAttacker_1998AC].objective != 100,
            players_197F98[combatAttacker_1998AC].objective == 100)
        && combatDefender_19988E < 8
        && (v8 = players_197F98[combatDefender_19988E].objective != 100,
            players_197F98[combatDefender_19988E].objective == 100) )
      {
        word_1998DE = -1000;
      }
      else
      {
        word_1998DE = AddHotKey_114C72(byte_178E29, v8);
      }
      v9 = (uint16_t)AddButtonField_1151B0(298, 448, (int)&unk_178E18, (_WORD *)dword_192828, &off_178E2B, 40);
    }
    else
    {
      v10 = 0;
      do
      {
        v11 = (int16_t)v10++;
        word_18F510[v11] = -1000;
      }
      while ( (int16_t)v10 < 300 );
      HIDWORD(v21) = &word_199894;
      LODWORD(v21) = &word_199892;
      word_1998DC = -100;
      word_1998BA = -100;
      v12 = sub_114DCA(500, 364, 1, 1, 121, 102, v21, 0);
      word_1998B0 = -100;
      word_1998B8 = -100;
      word_1998B4 = v12;
      word_19989C = -100;
      word_1998B6 = AddHiddenField_11438B(264, 383, 407, 396, &unk_178E18, 41);
      word_1998A6 = AddHiddenField_11438B(264, 399, 407, 412, &unk_178E18, 41);
      word_1998B2 = AddHiddenField_11438B(264, 415, 407, 428, &unk_178E18, 41);
      word_1998A8 = AddHiddenField_11438B(264, 431, 407, 444, &unk_178E18, 41);
      word_1998A4 = AddHiddenField_11438B(264, 447, 407, 460, &unk_178E18, 41);
      v13 = (uint16_t)AddButtonField_1151B0(283, 348, (int)&unk_178E18, (_WORD *)dword_19281C, &unk_178E18, 40);
      word_199898 = -100;
      word_1998E6 = -100;
      word_1998EC = -100;
      word_199896 = -100;
      word_1998A0 = -100;
      word_19989A = -100;
      dword_19B574 = -100;
      word_1998AE = v13;
      word_1998DE = -1000;
      v9 = (uint16_t)AddButtonField_1151B0(298, 301, (int)&unk_178E18, (_WORD *)dword_192828, (_BYTE *)&off_178E2B + 2, 40);
    }
    word_1998BC = v9;
    v22 = 379;
    v14 = 389;
    v15 = 0;
    do
    {
      v16 = v22;
      v22 += 11;
      v17 = AddHiddenField_11438B(120, v16, 255, v14, &unk_178E18, 41);
      v14 += 11;
      v18 = (int16_t)v15++;
      word_18F500[v18] = v17;
    }
    while ( (int16_t)v15 < 8 );
    word_199888 = AddHiddenField_11438B(15, 379, 100, 460, byte_178E2F, 41);
  }
  else
  {
    v1 = 0;
    do
    {
      v2 = (int16_t)v1++;
      word_18F510[v2] = -1000;
    }
    while ( (int16_t)v1 < 300 );
    word_1998DC = -1000;
    word_1998BA = -1000;
    word_1998B4 = -1000;
    word_1998B0 = -1000;
    word_1998A6 = -100;
    word_1998B2 = -100;
    word_1998B6 = -100;
    word_1998AE = -100;
    word_1998A8 = -100;
    word_1998A4 = -100;
    word_1998E6 = -100;
    word_1998EC = -100;
    word_199896 = -100;
    word_1998A0 = -100;
    word_19989A = -100;
    dword_19B574 = -100;
    v3 = 0;
    do
    {
      v4 = (int16_t)v3++;
      word_18F500[v4] = -1000;
    }
    while ( (int16_t)v3 < 8 );
    word_199888 = -1000;
    word_1998B8 = -1000;
    word_19989C = -1000;
    word_1998BC = -1000;
    word_1998DE = -1000;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x42DE1 je epilog funkce */
}
// 178E19: using guessed type _BYTE byte_178E19[2];
// 178E1B: using guessed type _BYTE byte_178E1B[2];
// 178E1D: using guessed type _BYTE byte_178E1D[2];
// 178E1F: using guessed type _BYTE byte_178E1F[2];
// 178E21: using guessed type _BYTE byte_178E21[2];
// 178E23: using guessed type _BYTE byte_178E23[2];
// 178E25: using guessed type _BYTE byte_178E25[2];
// 178E27: using guessed type _BYTE byte_178E27[2];
// 178E29: using guessed type _BYTE byte_178E29[2];
// 178E2B: using guessed type _UNKNOWN *off_178E2B;
// 178E2F: using guessed type _BYTE byte_178E2F[5];
// 18F500: using guessed type int16_t word_18F500[];
// 18F510: using guessed type int16_t word_18F510[300];
// 192818: using guessed type int dword_192818;
// 19281C: using guessed type int dword_19281C;
// 192828: using guessed type int dword_192828;
// 192830: using guessed type int dword_192830;
// 192838: using guessed type int dword_192838;
// 192848: using guessed type int dword_192848;
// 192860: using guessed type int dword_192860;
// 192864: using guessed type int combatUnits_192864;
// 19286C: using guessed type int dword_19286C;
// 192870: using guessed type int dword_192870;
// 192874: using guessed type int dword_192874;
// 192B10: using guessed type int16_t word_192B10[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199876: using guessed type int16_t word_199876;
// 199888: using guessed type int16_t word_199888;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 199892: using guessed type int16_t word_199892;
// 199894: using guessed type int16_t word_199894;
// 199896: using guessed type int16_t word_199896;
// 199898: using guessed type int16_t word_199898;
// 19989A: using guessed type int16_t word_19989A;
// 19989C: using guessed type int16_t word_19989C;
// 19989E: using guessed type int16_t word_19989E;
// 1998A0: using guessed type int16_t word_1998A0;
// 1998A4: using guessed type int16_t word_1998A4;
// 1998A6: using guessed type int16_t word_1998A6;
// 1998A8: using guessed type int16_t word_1998A8;
// 1998AA: using guessed type int16_t word_1998AA;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998AE: using guessed type int16_t word_1998AE;
// 1998B0: using guessed type int16_t word_1998B0;
// 1998B2: using guessed type int16_t word_1998B2;
// 1998B4: using guessed type int16_t word_1998B4;
// 1998B6: using guessed type int16_t word_1998B6;
// 1998B8: using guessed type int16_t word_1998B8;
// 1998BA: using guessed type int16_t word_1998BA;
// 1998BC: using guessed type int16_t word_1998BC;
// 1998C6: using guessed type int16_t word_1998C6;
// 1998D4: using guessed type int16_t word_1998D4;
// 1998D6: using guessed type int16_t word_1998D6;
// 1998DA: using guessed type int16_t word_1998DA;
// 1998DC: using guessed type int16_t word_1998DC;
// 1998DE: using guessed type int16_t word_1998DE;
// 1998E6: using guessed type int16_t word_1998E6;
// 1998E8: using guessed type int16_t word_1998E8;
// 1998EC: using guessed type int16_t word_1998EC;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;
// 199902: using guessed type int16_t word_199902;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;
// 19B574: using guessed type int dword_19B574;


//----- (00046CC8) --------------------------------------------------------
void sub_46CC8( int a1, int a2)
{
  int16_t i; // bx
  int v3; // eax
  int v4; // ecx
  int16_t j; // bx
  uint8_t *v6; // eax
  int16_t n; // si
  int v8; // eax
  int16_t ii; // cx
  int v10; // kr04_4
  int16_t k; // si
  int v12; // ecx
  int v13; // eax
  int16_t m; // cx
  int v15; // esi
  int v16; // eax

  for ( i = 0; i < 81; ++i )
  {
    v3 = 0;
    do
    {
      v4 = (int16_t)v3++;
      word_18C9A8[68 * i + v4] = -1;
    }
    while ( (int16_t)v3 < 68 );
  }
  if ( word_199876 == 1 )
  {
    for ( j = 0; j < numCombatUnits_1998C0; ++j )
    {
      v6 = (uint8_t *)(combatUnits_192864 + 313 * j);
      if ( !v6[36] )
      {
        word_18C9A8[68 * v6[33] + v6[34]] = j;
        if ( j != a1 || word_1998D4 == 1 || word_1998E8 == 1 )
        {
          if ( j )
          {
            v10 = *(uint8_t *)(combatUnits_192864 + 313 * j + 37) + 1;
            a2 = v10 / 2;
            if ( (uint16_t)(v10 / 2) )
            {
              if ( (uint16_t)(v10 / 2) <= 1u )
              {
                for ( k = 0; k < 2; ++k )
                {
                  v12 = 0;
                  do
                  {
                    v13 = 136 * (k + *(uint8_t *)(combatUnits_192864 + 313 * j + 33))
                        + 2 * ((int16_t)v12++ + *(uint8_t *)(combatUnits_192864 + 313 * j + 34));
                    *(int16_t *)((char *)word_18C9A8 + v13) = j;
                  }
                  while ( (int16_t)v12 < 2 );
                }
              }
              else if ( (uint16_t)(v10 / 2) <= 3u )
              {
                for ( m = 0; m < 3; ++m )
                {
                  v15 = 0;
                  do
                  {
                    v16 = 136 * (m + *(uint8_t *)(313 * j + combatUnits_192864 + 33))
                        + 2 * (*(uint8_t *)(313 * j + combatUnits_192864 + 34) + (int16_t)v15++);
                    *(int16_t *)((char *)word_18C9A8 + v16) = j;
                  }
                  while ( (int16_t)v15 < 3 );
                }
              }
            }
          }
          else
          {
            if ( combatColony_199878 != -1 )
            {
              switch ( planets_1930D4[colonies_192B18[combatColony_199878].planet].size )
              {
                case 0:
                  LOWORD(a2) = 3;
                  goto LABEL_19;
                case 1:
                  LOWORD(a2) = 4;
                  goto LABEL_19;
                case 2:
                  break;
                case 3:
                  LOWORD(a2) = 7;
                  goto LABEL_19;
                case 4:
                  LOWORD(a2) = 8;
                  goto LABEL_19;
                default:
                  goto LABEL_19;
              }
            }
            LOWORD(a2) = 6;
LABEL_19:
            for ( n = 0; n < (int16_t)a2; ++n )
            {
              for ( ii = 0; ii < (int16_t)a2; ++ii )
              {
                v8 = *(uint8_t *)(combatUnits_192864 + 34) + ii;
                word_18C9A8[68 * n + 68 * *(uint8_t *)(combatUnits_192864 + 33) + v8] = 0;
              }
            }
          }
        }
      }
    }
  }
  if ( a1 == curCombatUnit_1998F8 )
  {
    sub_4752F(a1, *(_WORD *)(313 * a1 + combatUnits_192864 + 61), 1);
    sub_46F42();
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x42DE1 je epilog funkce */
}
// 18C9A8: using guessed type int16_t word_18C9A8[4979];
// 192864: using guessed type int combatUnits_192864;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199876: using guessed type int16_t word_199876;
// 199878: using guessed type int16_t combatColony_199878;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998D4: using guessed type int16_t word_1998D4;
// 1998E8: using guessed type int16_t word_1998E8;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (00046F42) --------------------------------------------------------
void sub_46F42()
{
  int16_t v0; // dx
  int16_t *v1; // eax
  int16_t v2; // bx
  int16_t i; // dx
  int16_t v4; // di
  int16_t v5; // si
  _WORD *v6; // eax
  int16_t v7; // cx
  int v8; // eax
  int16_t v9; // si
  int16_t v10; // di
  int v11; // eax
  int v12; // eax
  int v13; // edx
  int v14; // eax
  int v15; // eax
  int16_t v16; // dx
  int v17; // ebx
  int v18; // eax
  int v19; // eax
  _WORD *v20; // eax
  int16_t v21; // dx
  _WORD *v22; // eax
  int16_t v23; // di
  int16_t v24; // dx
  _WORD *v25; // eax
  int16_t *v26; // eax
  int v27; // ebx
  int v28; // eax
  int16_t *v29; // eax
  int v30; // eax
  int v31; // ebx
  int16_t *v32; // eax
  int v33; // ebx
  int v34; // eax
  _WORD *v35; // eax
  int16_t v36; // [esp+28h] [ebp-34h]
  int16_t v37; // [esp+2Ch] [ebp-30h]
  int16_t v38; // [esp+38h] [ebp-24h]
  int16_t v39; // [esp+44h] [ebp-18h]
  int16_t v40; // [esp+48h] [ebp-14h]
  int16_t v41; // [esp+4Ch] [ebp-10h]
  int16_t v42; // [esp+50h] [ebp-Ch]
  int16_t v43; // [esp+54h] [ebp-8h]

  if ( gameMode_199F3A != 1 && *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 32) != currentPlayer_19999C )
  {
    v0 = 1;
    word_17CF82[0] = word_19987C;
    v1 = word_17CF82;
    goto LABEL_69;
  }
  if ( word_199876 != 1 )
  {
    v0 = 1;
    v1 = (int16_t *)defaultMouseList_17CF00;
    goto LABEL_69;
  }
  v41 = 1;
  v2 = 19;
  for ( i = 0; i < 32; ++i )
  {
    v4 = 0;
    v5 = 0;
    do
    {
      v6 = (_WORD *)(12 * v41 + dword_19287C);
      v6[2] = 20 * i;
      v6[3] = v5;
      v6[4] = v2;
      if ( v4 == 17 )
        v7 = v5 + 22;
      else
        v7 = v5 + 19;
      v6[5] = v7;
      ++v41;
      ++v4;
      v5 += 20;
    }
    while ( v4 < 18 );
    v2 += 20;
  }
  v8 = combatUnits_192864 + 313 * curCombatUnit_1998F8;
  if ( *(_BYTE *)(v8 + 37) )
  {
    if ( *(_BYTE *)(v8 + 37) <= 2u )
      v40 = 10;
    else
      v40 = 20;
  }
  else
  {
    v40 = 0;
  }
  v9 = 31;
LABEL_18:
  v10 = 17;
  while ( 1 )
  {
    if ( word_1998D4 == 1 )
    {
      v11 = 2 * (v10 + combatViewY_1998F2) + 136 * (v9 + combatViewX_1998F0);
      if ( *(int16_t *)((char *)word_18C9A8 + v11) < 0 || *(int16_t *)((char *)word_18C9A8 + v11) >= numCombatUnits_1998C0 )
      {
        v12 = 12 * (18 * v9 + v10 + 1);
        v13 = dword_19287C;
        *(_WORD *)(dword_19287C + v12) = 14;
      }
      else
      {
        v12 = 12 * (18 * v9 + v10 + 1);
        v13 = dword_19287C;
        *(_WORD *)(dword_19287C + v12) = 13;
      }
      goto LABEL_31;
    }
    if ( word_1998E8 == 1 )
    {
      v14 = 136 * (v9 + combatViewX_1998F0) + 2 * (v10 + combatViewY_1998F2);
      if ( *(int16_t *)((char *)word_18C9A8 + v14) < 0
        || *(_BYTE *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 32) == *(_BYTE *)(combatUnits_192864
                                                                         + 313 * *(int16_t *)((char *)word_18C9A8 + v14)
                                                                         + 32)
        || *(int16_t *)((char *)word_18C9A8 + v14) >= numCombatUnits_1998C0 )
      {
        v13 = 12 * (v10 + 18 * v9 + 1);
LABEL_30:
        v12 = dword_19287C;
        *(_WORD *)(v13 + dword_19287C) = 2;
        goto LABEL_31;
      }
      v13 = 12 * (v10 + 18 * v9 + 1);
      v12 = dword_19287C;
      *(_WORD *)(v13 + dword_19287C) = 3;
    }
    else
    {
      v15 = 136 * (v9 + combatViewX_1998F0) + 2 * (v10 + combatViewY_1998F2);
      if ( *(int16_t *)((char *)word_18C9A8 + v15) < 0
        || (v16 = *(int16_t *)((char *)word_18C9A8 + v15), v16 >= numCombatUnits_1998C0) )
      {
        v19 = 136 * (v9 + combatViewX_1998F0) + 2 * (v10 + combatViewY_1998F2);
        if ( *(int16_t *)((char *)word_18C9A8 + v19) >= 0 )
        {
          if ( *(int16_t *)((char *)word_18C9A8 + v19) == 2000 )
          {
            v21 = (int16_t)GetDirection16_3F5F1(
                             *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 33),
                             *(uint8_t *)(combatUnits_192864 + 313 * curCombatUnit_1998F8 + 34),
                             v9 + combatViewX_1998F0,
                             v10 + combatViewY_1998F2)
                / 2;
            v22 = (_WORD *)(12 * (18 * v9 + v10 + 1) + dword_19287C);
            v22[1] = 12;
            *v22 = v21 + 4;
          }
        }
        else
        {
          v20 = (_WORD *)(12 * (18 * v9 + v10 + 1) + dword_19287C);
          *v20 = 2;
          v20[1] = 12;
        }
        goto LABEL_43;
      }
      v17 = combatUnits_192864 + 313 * v16;
      v13 = 12 * (18 * v9 + v10 + 1);
      if ( *(_BYTE *)(v17 + 32) == *(_BYTE *)(313 * curCombatUnit_1998F8 + combatUnits_192864 + 32) )
      {
        if ( *(int16_t *)((char *)word_18C9A8 + v15) != curCombatUnit_1998F8 )
          goto LABEL_36;
        goto LABEL_30;
      }
      if ( IsCombatUnitPresent_3E563(*(int16_t *)((char *)word_18C9A8 + v15)) )
      {
LABEL_36:
        v18 = dword_19287C;
        *(_WORD *)(v13 + dword_19287C) = 1;
        *(_WORD *)(v13 + v18 + 2) = 0;
        goto LABEL_43;
      }
      v12 = dword_19287C;
      *(_WORD *)(v13 + dword_19287C) = 12;
    }
LABEL_31:
    *(_WORD *)(v13 + v12 + 2) = 12;
LABEL_43:
    if ( --v10 < 0 )
    {
      if ( --v9 < 0 )
      {
        if ( v40 > 0 )
        {
          v43 = v40 + 639;
          v37 = v40 + 620;
          v39 = 31;
          v42 = 558;
          do
          {
            v23 = 17;
            v36 = v40 + 359;
            v24 = v42 + 18;
            v38 = v40 + 340;
            do
            {
              v25 = (_WORD *)(dword_19287C + 12 * v24);
              if ( (int16_t)*v25 >= 4 && (int16_t)*v25 <= 11 )
              {
                if ( v40 == 20 && v39 < 31 && v23 < 17 )
                {
                  *(_WORD *)(dword_19287C + 12 * (v24 + 19)) = *v25;
                }
                else if ( v40 == 10 )
                {
                  v26 = (int16_t *)(12 * (v24 + 19) + dword_19287C);
                  if ( *v26 < 4 || *v26 > 11 )
                  {
                    v27 = 12 * (v24 + 19);
                    v28 = dword_19287C;
                    *(_WORD *)(v27 + dword_19287C + 4) = 0;
                    *(_WORD *)(v27 + v28 + 8) = 0;
                    *(_WORD *)(v27 + v28 + 6) = 0;
                    *(_WORD *)(v27 + v28 + 10) = 0;
                  }
                  v29 = (int16_t *)(12 * (v24 + 1) + dword_19287C);
                  if ( *v29 < 4 || *v29 > 11 )
                  {
                    v30 = 12 * (v24 + 1);
                    v31 = dword_19287C;
                    *(_WORD *)(dword_19287C + v30 + 4) = 0;
                    *(_WORD *)(v31 + v30 + 8) = 0;
                    *(_WORD *)(v31 + v30 + 6) = 0;
                    *(_WORD *)(v31 + v30 + 10) = 0;
                  }
                  v32 = (int16_t *)(dword_19287C + 12 * (v24 + 18));
                  if ( *v32 < 4 || *v32 > 11 )
                  {
                    v33 = 12 * (v24 + 18);
                    v34 = dword_19287C;
                    *(_WORD *)(v33 + dword_19287C + 4) = 0;
                    *(_WORD *)(v33 + v34 + 8) = 0;
                    *(_WORD *)(v33 + v34 + 6) = 0;
                    *(_WORD *)(v33 + v34 + 10) = 0;
                  }
                }
                v35 = (_WORD *)(12 * v24 + dword_19287C);
                v35[2] = v37;
                v35[4] = v43;
                v35[3] = v38;
                v35[5] = v36;
              }
              v36 -= 20;
              v38 -= 20;
              --v23;
              --v24;
            }
            while ( v23 >= 0 );
            v42 -= 18;
            v43 -= 20;
            --v39;
            v37 -= 20;
          }
          while ( v39 >= 0 );
        }
        v0 = 878;
        v1 = (int16_t *)dword_19287C;
LABEL_69:
        SetMouseList_123E6C((int)v1, v0);
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x42DE1 je epilog funkce */
      }
      goto LABEL_18;
    }
  }
}
// 17CF82: using guessed type int16_t word_17CF82;
// 18C9A8: using guessed type int16_t word_18C9A8[4979];
// 192864: using guessed type int combatUnits_192864;
// 19287C: using guessed type int dword_19287C;
// 199876: using guessed type int16_t word_199876;
// 19987C: using guessed type int16_t word_19987C;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998D4: using guessed type int16_t word_1998D4;
// 1998E8: using guessed type int16_t word_1998E8;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (0004752F) --------------------------------------------------------
void sub_4752F( int a1, int a2, int a3)
{
  int16_t v5; // ax
  int v6; // eax
  int16_t v7; // si
  int v8; // eax
  int16_t v9; // cx
  int v10; // ebx
  int16_t i; // bx
  int v12; // eax
  int v13; // eax
  int16_t m; // bx
  int v15; // eax
  int v16; // eax
  int v17; // edx
  int16_t v18; // ax
  int v19; // [esp+8h] [ebp-4Ch]
  int v20; // [esp+18h] [ebp-3Ch]
  int v21; // [esp+1Ch] [ebp-38h]
  int v22; // [esp+28h] [ebp-2Ch]
  int16_t v23; // [esp+2Ch] [ebp-28h]
  int16_t v24; // [esp+30h] [ebp-24h]
  int16_t v25; // [esp+38h] [ebp-1Ch]
  int16_t v26; // [esp+3Ch] [ebp-18h]
  uint16_t v27; // [esp+40h] [ebp-14h]
  int16_t j; // [esp+44h] [ebp-10h]
  int16_t k; // [esp+48h] [ebp-Ch]
  int16_t v31; // [esp+50h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v26 = a2;
  if ( CombatUnitHasWorkingSystem_4B0D3(a1, 33) || CombatUnitHasWorkingSystem_4B0D3(a1, 22) )
  {
    v5 = sub_38876((int16_t)a1);   /* 4756E test ax, ax */
    if ( !v5 && (g_orion150 ? !(int16_t)CombatUnitHasWorkingSystem_4B0D3(a1, 22) && (int16_t)CombatUnitHasWorkingSystem_4B0D3(a1, 33) : a2 < 20) )   /* 1.50 047570: sub_1E0BDD */
      v26 = 20;
  }
  v6 = (*(uint8_t *)(313 * a1 + combatUnits_192864 + 37) + 1) / 2;
  if ( v6 >= 2 )
    LOWORD(v6) = 2;
  v27 = v6;
  v7 = 0;
  v8 = combatUnits_192864 + 313 * a1;
  v31 = 0;
  v25 = *(uint8_t *)(v8 + 33);
  v23 = *(uint8_t *)(v8 + 34);
  do
  {
    v9 = 0;
    v24 = 0;
    do
    {
      v10 = 136 * v7 + 2 * v9;
      if ( *(int16_t *)((char *)word_18C9A8 + v10) == -1 && (int)abs32(v25 - v7) <= v26 && (int)abs32(v23 - v9) <= v26 )
      {
        *(int16_t *)((char *)word_18C9A8 + v10) = 2000;
        if ( v27 )
        {
          if ( v27 <= 1u )
          {
            for ( i = 0; i < 2; ++i )
            {
              for ( j = 0; j < 2; ++j )
              {
                v19 = i + v7;
                if ( v19 < 81 )
                {
                  v12 = j + v9;
                  if ( v12 < 68 )
                  {
                    v13 = 136 * v19 + 2 * v12;
                    if ( *(int16_t *)((char *)word_18C9A8 + v13) == -1
                      || *(int16_t *)((char *)word_18C9A8 + v13) == 2000
                      || a1 == *(int16_t *)((char *)word_18C9A8 + v13) )
                    {
                      continue;
                    }
                  }
                }
                word_18C9A8[68 * v7 + v9] = -1;
              }
            }
          }
          else if ( v27 == 2 )
          {
            for ( k = 0; k <= 2; ++k )
            {
              for ( m = 0; m <= 2; ++m )
              {
                v22 = v7 + k;
                if ( v22 < 81 )
                {
                  v15 = m + v9;
                  if ( v15 < 68 )
                  {
                    v16 = 136 * v22 + 2 * v15;
                    if ( *(int16_t *)((char *)word_18C9A8 + v16) == -1
                      || *(int16_t *)((char *)word_18C9A8 + v16) == 2000
                      || a1 == *(int16_t *)((char *)word_18C9A8 + v16) )
                    {
                      continue;
                    }
                  }
                }
                word_18C9A8[68 * v7 + v9] = -1;
              }
            }
          }
        }
        if ( 81 - (int16_t)v27 < v7 || v9 > 68 - (int16_t)v27 )
          word_18C9A8[68 * v7 + v9] = -1;
        v21 = 136 * v7 + 2 * v9;
        if ( *(int16_t *)((char *)word_18C9A8 + v21) == 2000 && a3 == 1 )
        {
          v17 = 313 * a1 + combatUnits_192864;
          if ( (int16_t)sub_3F95F(a1, v7, v9) > *(int16_t *)(v17 + 61) )
            *(int16_t *)((char *)word_18C9A8 + v21) = -1;
          if ( CombatUnitHasWorkingSystem_4B0D3(a1, 33) )
          {
            v20 = 2 * v9 + 136 * v7;
            if ( g_orion150 || *(int16_t *)((char *)word_18C9A8 + v20) == -1 )   /* 1.50 47831: nop */
            {
              v18 = sub_38876((int16_t)a1);
              if ( !v18 && sub_3B004(a1, 33) == 1 && (int16_t)Hook150_1E0C29(a1, v31, v24, v20) <= 20 )   /* 1.50 4785C */
                *(int16_t *)((char *)word_18C9A8 + v20) = 2000;
            }
          }
        }
      }
      ++v9;
      v24 += 20;
    }
    while ( v9 < 68 );
    ++v7;
    v31 += 20;
  }
  while ( v7 < 81 );
}
// 18C9A8: using guessed type int16_t word_18C9A8[4979];
// 192864: using guessed type int combatUnits_192864;


//----- (000478A3) --------------------------------------------------------
char sub_478A3( int a1)
{
  _BYTE *v1; // eax
  char v2; // dl

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = (_BYTE *)((uint8_t*)colonies_192B18 + 361 * a1);
  v2 = 0;
  if ( v1[350] || v1[357] || v1[318] || v1[351] || v1[336] || v1[337] || v1[352] )
    return 1;
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000478FC) --------------------------------------------------------
int sub_478FC(int16_t *a1, int16_t *a2)
{
  int v3; // eax
  uint8_t v4; // bl

  v3 = ((uint8_t*)ships_197F9C) + 129 * *a2;
  v4 = ships_197F9C[*a1].design.size;
  if ( v4 == *(_BYTE *)(v3 + 16) )
    return 0;
  if ( v4 >= *(_BYTE *)(v3 + 16) )
    return -1;
  return 1;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (00047939) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
/* wave 184: the frame above the moved ebp (Hex-Rays made it arguments a5..a28) */
#pragma pack(push, 1)
typedef struct {
  int a5;
  int a6;
  int64_t a7;
  int a8;
  int a9;
  int a10;
  int a11;
  int a12;
  int a13;
  int a14;
  int a15;
  int a16;
  int a17;
  int a18;
  int a19;
  int a20;
  int a21;
  int a22;
  int a23;
  int a24;
  int a25;
  int a26;
  int a27;
  int a28;
} frame47939_t;
#pragma pack(pop)
int sub_47939_131(int a1, int a2, int a3, int a4, int a29, int a30, int a31)
{
  int v31; // esi
  int16_t v32; // di
  int16_t v33; // ax
  char *v34; // eax
  int16_t v35; // dx
  int16_t i; // bx
  int v37; // ecx
  int v38; // eax
  int16_t j; // dx
  uint16_t v40; // ax
  _BOOL1 v41; // zf
  char v42; // al
  int v43; // eax
  int16_t k; // ax
  int v45; // eax
  _BYTE *v46; // eax
  int16_t v47; // cx
  _DWORD *v48; // eax
  int16_t v49; // cx
  _DWORD *v50; // eax
  int v51; // edx
  int v52; // eax
  int v53; // eax
  int v54; // eax
  int v55; // eax
  int16_t v56; // cx
  _DWORD *v57; // edx
  int v58; // eax
  _WORD *v59; // eax
  int16_t v60; // bx
  int v61; // edx
  int v62; // eax
  int16_t v63; // cx
  frame47939_t frm47939;
  memset(&frm47939, 0, sizeof(frm47939));
#define a5 (frm47939.a5)
#define a6 (frm47939.a6)
#define a7 (frm47939.a7)
#define a8 (frm47939.a8)
#define a9 (frm47939.a9)
#define a10 (frm47939.a10)
#define a11 (frm47939.a11)
#define a12 (frm47939.a12)
#define a13 (frm47939.a13)
#define a14 (frm47939.a14)
#define a15 (frm47939.a15)
#define a16 (frm47939.a16)
#define a17 (frm47939.a17)
#define a18 (frm47939.a18)
#define a19 (frm47939.a19)
#define a20 (frm47939.a20)
#define a21 (frm47939.a21)
#define a22 (frm47939.a22)
#define a23 (frm47939.a23)
#define a24 (frm47939.a24)
#define a25 (frm47939.a25)
#define a26 (frm47939.a26)
#define a27 (frm47939.a27)
#define a28 (frm47939.a28)
  int (*v64)(int16_t *, int16_t *); // ecx
  int16_t v65; // ax
  int16_t v66; // bx
  int16_t v67; // ax
  int16_t v68; // dx
  int16_t v69; // ax
  int16_t v70; // bx
  int16_t v71; // ax
  int16_t v72; // dx
  _BYTE *v73; // eax
  int16_t v74; // bx
  int v75; // eax
  int16_t v76; // dx
  uint16_t v77; // ax
  _BOOL1 v78; // zf
  int v79; // eax
  int v80; // eax
  int v81; // eax
  int16_t v82; // si
  int16_t v83; // ax
  int v84; // edx
  int v85 = 0; // eax
  int v86; // eax
  int16_t v87; // si
  _BYTE *v88; // eax
  int v89; // eax
  int v90; // eax
  int16_t v91; // ax
  char v92; // cl
  char v93; // bl
  char v94; // dl
  int v95; // esi
  int v96; // edx
  int16_t v97; // ax
  int v98; // ecx
  char v99; // bl
  char v100; // dl
  _BYTE *v101; // eax
  char v102; // bl
  char v103; // dl
  int16_t v104; // ax
  int v105; // eax
  int v106; // eax
  int16_t v107; // ax
  char v108; // cl
  char v109; // bl
  char v110; // dl
  int v111; // eax
  int v112; // eax
  int16_t v113; // ax
  char v114; // bl
  char v115; // dl
  int v116 = 0; // eax
  int v117; // edi
  int v118; // eax
  int16_t v119; // ax
  char v120; // cl
  char v121; // bl
  char v122; // dl
  int v123; // eax
  int v124; // eax
  int v125; // eax
  int v126; // eax
  int16_t v127; // dx
  _BYTE *v128; // eax
  int v129; // eax
  int v130; // eax
  int v131 = 0; // eax
  int16_t v132; // di
  int16_t v133; // ax
  int v134; // eax
  int m; // ecx
  int16_t v136; // ax
  int16_t v137; // ax
  int16_t v138; // ax
  int16_t v139; // ax
  int16_t v140; // dx
  int16_t n; // dx
  int v142; // eax
  int v143; // eax
  int16_t v144; // ax
  int16_t v145; // ax
  int16_t v146; // ax
  int v147; // eax
  char v149; // [esp-4h] [ebp-D4h]
  char v150; // [esp-4h] [ebp-D4h]
  char v151; // [esp-4h] [ebp-D4h]
  char v152; // [esp-4h] [ebp-D4h]
  char v153; // [esp-4h] [ebp-D4h]
  char v154; // [esp-4h] [ebp-D4h]
  char v155; // [esp-4h] [ebp-D4h]
  int16_t v156; // [esp+66h] [ebp-6Ah]
  int16_t *v157; // [esp+6Ah] [ebp-66h]
  int16_t v158; // [esp+6Eh] [ebp-62h]
  int16_t *v159; // [esp+72h] [ebp-5Eh]
  char v160[108]; // [esp+76h] [ebp-5Ah] BYREF   /* wave 183: grown to the stack slot (was [80]) */
  _DWORD varA[4]; // [esp+C6h] [ebp-Ah] BYREF
  _BYTE *vars6; // [esp+D6h] [ebp+6h]
  _BYTE varsA[4]; // [esp+DAh] [ebp+Ah] BYREF - GetAutoFunction_107AF stores a dword here
  int vE; // [ebp+Eh] - was *(&retaddr + 2): a dword local of the frame
  char v165; // [esp+E2h] [ebp+12h]
  int16_t v166; // [esp+E6h] [ebp+16h]
  int16_t v167; // [esp+EAh] [ebp+1Ah]
  _BOOL2 v168; // [esp+EEh] [ebp+1Eh]
  int16_t v169; // [esp+F2h] [ebp+22h]
  int16_t v170; // [esp+F6h] [ebp+26h]
  int16_t v171; // [esp+FEh] [ebp+2Eh]
  int16_t v172; // [esp+106h] [ebp+36h]
  int16_t v173; // [esp+10Ah] [ebp+3Ah]
  int v174; // [esp+10Eh] [ebp+3Eh]
  char v175; // [esp+112h] [ebp+42h]
  int16_t v176; // [esp+116h] [ebp+46h]
  int16_t v177; // [esp+11Ah] [ebp+4Ah]
  int16_t v178; // [esp+11Eh] [ebp+4Eh]
  int16_t v179; // [esp+122h] [ebp+52h]
  int16_t v180; // [esp+126h] [ebp+56h]
  int16_t v181; // [esp+12Ah] [ebp+5Ah]
  char v182; // [esp+12Eh] [ebp+5Eh]
  char v183; // [esp+132h] [ebp+62h]
  char v184; // [esp+136h] [ebp+66h]
  char v185; // [esp+13Ah] [ebp+6Ah]
  char v186; // [esp+142h] [ebp+72h]
  v159 = a1;   /* wave 184: push eax in the prologue */
  v158 = a2;   /* wave 184: push edx in the prologue */
  v157 = a3;   /* wave 184: push ebx in the prologue */
  v156 = a4;   /* wave 184: push ecx in the prologue */

  v177 = 0;
  v186 = 0;
  v168 = 1;
  varA[0] = 0;
  varA[1] = 0;
  varA[2] = 31392383;
  v31 = 0;
  v32 = 0;
  v167 = 0;
  v166 = 0;
  v165 = 0;
  if ( (uint16_t)a29 == numStars_19999A )
  {
    PlayDimensionalFinale_C657B();
    v168 = 0;
  }
  word_199890 = 0;
  word_19987C = 15;
  word_1998E2 = 0;
  word_1998F4 = -2;
  combatViewX_1998F0 = 0;
  combatViewY_1998F2 = 0;
  word_1998D6 = 0;
  word_1998FC = -1;
  word_199904 = 1;
  word_199876 = 1;
  word_1998E0 = 0;
  byte_19B57C = 0;
  word_1998C6 = 0;
  word_1998F6 = 1;
  word_1998DA = 0;
  word_19987A = 0;
  word_199880 = 0;
  word_1998C8 = (uint16_t)a31;
  word_199886 = 0;
  word_1998CC = (uint8_t)byte_199C93;
  word_19988C = 0;
  word_19987E = (uint8_t)byte_199C90;
  word_199882 = 0;
  word_1998C4 = (uint8_t)byte_199C92;
  word_199906 = (uint8_t)byte_199C92;
  word_199884 = 0;
  word_1998EE = (uint8_t)byte_199C91;
  word_19988A = 0;
  word_1998E4 = (uint8_t)byte_199C94;
  word_1998CE = 0;
  word_17D853 = g_orion150 ? *Hook150_Ecode(0x1E1B40) : (uint8_t)byte_199BE9;   /* 1.50 047AA4: byte 1E1B40 (sub_1E1B05) */
  combatColony_199878 = (uint16_t)a30;
  numCombatUnits_1998C0 = 1;
  combatUnits_192864 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 65730);
  MemClear_127776((_BYTE *)combatUnits_192864, 0x100C2u);
  combatAttacker_1998AC = ships_197F9C[*v159].owner;
  if ( (uint16_t)a29 == numStars_19999A )
  {
    combatDefender_19988E = 8;
    v178 = 0;
  }
  else
  {
    if ( combatColony_199878 == -1 )
    {
      v33 = ships_197F9C[*v157].owner;
      v178 = 0;
    }
    else
    {
      v34 = (char *)((uint8_t*)colonies_192B18 + 361 * combatColony_199878);
      v35 = (uint8_t)v34[10];
      v33 = *v34;
      v178 = v35;
    }
    combatDefender_19988E = v33;
  }
  v171 = 0;
  word_1998CA = (uint16_t)a29 != numStars_19999A
             && sub_EBA3A(
                  stars_19306C[(int16_t)a29].x,
                  stars_19306C[(int16_t)a29].y);
  qsort(v159, v158, 2, sub_478FC);   /* vlna 84: komparator z asm */
  for ( i = 0; i < v158; ++i )
  {
    v37 = v159[i];
    v38 = ((uint8_t*)ships_197F9C) + 129 * v37;
    if ( *(_BYTE *)(v38 + 17) )
      goto LABEL_36;
    if ( ++v171 >= 100 )
      goto LABEL_36;
    sub_4954A(v37, numCombatUnits_1998C0);
    for ( j = 0; j < 8; ++j )
    {
      v40 = *(_WORD *)(313 * numCombatUnits_1998C0 + combatUnits_192864 + 11 * j + 82);
      if ( v40 < 0x25u )
      {
        if ( v40 <= 0x20u )
          continue;
        v41 = v40 == 35;
      }
      else
      {
        if ( v40 <= 0x25u )
        {
          v167 = 1;
          continue;
        }
        if ( v40 < 0x27u )
        {
          v32 = 1;
          continue;
        }
        if ( v40 <= 0x27u )
        {
          v177 = 1;
          continue;
        }
        v41 = v40 == 45;
      }
      if ( v41 )
        v166 = 1;
    }
    if ( CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 23) || (byte_19B57C = 1, (uint16_t)CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 6)) )
      v31 = 1;
    CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 10);
    v38 = CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 26);
    if ( (_WORD)v38 )
      v165 = 1;
    ++numCombatUnits_1998C0;
LABEL_36:
    ServiceAudioTick_FE8BE(v38, 0, 0, 0);
  }
  if ( combatDefender_19988E < 8
    && (int16_t)a29 < numStars_19999A
    && (uint8_t)sub_79CF9((uint8_t*)players_197F98 + 3753 * combatDefender_19988E, 113 * (int16_t)a29 + ((uint8_t*)stars_19306C)) )
  {
    v42 = sub_3868F(0);   /* wave 184: 47D4D mov [arg_62], al */
    v186 = v42;
    if ( v42 )
      v43 = 82;
    else
      v43 = 83;
    LoadKenText_58F1E(v43, v160, 80);
    ApplyPaletteChanges_131F7B();
    ShowMessage_77423((int)v160);
    *(_DWORD *)((char *)&a7 + 2) = -1;
  }
  for ( k = 0; k < v156 && v168; ++k )
    v168 = ships_197F9C[v157[k]].design.type != 0;
  if ( v168 && !v186 && (uint16_t)a29 != numStars_19999A && ((int16_t)a30 == -1 || !sub_478A3((int16_t)a30)) )
  {
    v186 = 1;
    *(_DWORD *)((char *)&a7 + 2) = 1;
  }
  if ( v186 )
    goto LABEL_181;
  GetAutoFunction_107AF(varsA);
  ResetWindow_128BE7();
  v45 = PlayRandomCombatMusic_2496C();
  ServiceAudioTick_FE8BE(v45, 0, 0, 0);
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  SetMouseList_123E6C((int)varA, 1);
  sub_8A159();
  FadeOut_C5BB9();
  LoadPalette_1205E6(3, 0, 255);
  SetFadeStart_C5B94(0);
  v46 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 7800);
  combatMissiles_192B14 = (int)v46;
  MemClear_127776(v46, 0x1E78u);
  ServiceAudioTick_FE8BE(v46, 0, 0, 0);
  dword_1928A8 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 42, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_1928A8, 0, 0, 0);
  dword_192874 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 1, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192874, 0, 0, 0);
  dword_192860 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 51, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192860, 0, 0, 0);
  dword_19286C = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 50, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19286C, 0, 0, 0);
  dword_192870 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 53, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192870, 0, 0, 0);
  dword_192830 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 54, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192830, 0, 0, 0);
  dword_192838 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 52, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192838, 0, 0, 0);
  dword_192828 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 10, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192828, 0, 0, 0);
  dword_19282C = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 2, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19282C, 0, 0, 0);
  dword_19281C = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 3, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19281C, 0, 0, 0);
  v47 = 0;
  dword_192818 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 7, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192818, 0, 0, 0);
  do
  {
    vE = (int)(intptr_t)v47;
    v48 = LbxReloadNext_126B42((int)aCmbtmislLbx, v47++, mainPool_192ED4);
    dword_18F768[vE] = (int)v48;
    ServiceAudioTick_FE8BE((_UNKNOWN *)(intptr_t)vE, 0, 0, 0);
  }
  while ( v47 < 112 );
  dword_19287C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 10536);
  dword_192848 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 8, mainPool_192ED4);
  dword_192884 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 4, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192884, 0, 0, 0);
  v172 = 32;
  dword_192850 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 37, mainPool_192ED4);
  v49 = 0;
  dword_192854 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 38, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192854, 0, 0, 0);
  do
  {
    v50 = LbxReloadNext_126B42((int)aCombatLbx_2, v172++, mainPool_192ED4);
    v51 = (int)v50;
    v52 = v49++;
    dword_19291C[v52] = v51;
    ServiceAudioTick_FE8BE(v52, 0, 0, 0);
  }
  while ( v49 < 3 );
  v53 = GetPictureBufferSize_12DAA4(98, 98);
  dword_192840 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v53);
  v54 = GetPictureBufferSize_12DAA4(98, 98);
  dword_19283C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v54);
  v55 = GetPictureBufferSize_12DAA4(98, 98);
  dword_192824 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v55);
  ServiceAudioTick_FE8BE(dword_192824, 0, 0, 0);
  dword_18F4B0[0] = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 14, mainPool_192ED4);
  dword_18F4B4 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 15, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_18F4B4, 0, 0, 0);
  v56 = 0;
  dword_18F4B8 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 12, mainPool_192ED4);
  v173 = 0;
  dword_18F4BC = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 13, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_18F4BC, 0, 0, 0);
  do
  {
    v169 = 0;
    v180 = v173 + 16;
    do
    {
      v57 = LbxReloadNext_126B42((int)aCombatLbx_2, v180, mainPool_192ED4);
      v58 = 16 * v56 + 4 * v169;
      ++v180;
      ++v169;
      *(int *)((char *)dword_18F4C0 + v58) = (int)v57;
    }
    while ( v169 < 4 );
    ServiceAudioTick_FE8BE(v58, 0, 0, 0);
    ++v56;
    v173 += 4;
  }
  while ( v56 < 4 );
  v59 = (_WORD *)dword_19287C;
  *(_WORD *)(dword_19287C + 4) = 0;
  v59[4] = 639;
  v59[3] = 0;
  v179 = 1;
  v59[5] = 350;
  v181 = 19;
  v59[1] = 12;
  v60 = 0;
  *v59 = 2;
  do
  {
    v170 = 0;
    v174 = 19;
    do
    {
      v61 = 12 * v179;
      v62 = dword_19287C;
      *(_WORD *)(v61 + dword_19287C + 4) = 20 * v60;
      *(_WORD *)(v61 + v62 + 8) = v181;
      v63 = 20 * v170;
      *(_WORD *)(v61 + v62 + 2) = 0;
      ++v179;
      *(_WORD *)(v61 + v62) = 0;
      ++v170;
      *(_WORD *)(v61 + v62 + 6) = v63;
      v64 = (int (*)(int16_t *, int16_t *))v174;
      v174 += 20;
      *(_WORD *)(v61 + v62 + 10) = (_WORD)v64;
    }
    while ( v170 < 18 );
    ++v60;
    v181 += 20;
  }
  while ( v60 < 32 );
  *(_WORD *)(v62 + 10528) = 0;
  *(_WORD *)(v62 + 10532) = 639;
  *(_WORD *)(v62 + 10530) = 351;
  *(_WORD *)(v62 + 10534) = 479;
  *(_WORD *)(v62 + 10526) = 0;
  *(_WORD *)(v62 + 10524) = 1;
  if ( (uint8_t)gameMode_199F3A >= 2u )
  {
    LOWORD(v62) = combatAttacker_1998AC;
    if ( combatAttacker_1998AC < numPlayers_199998 )
    {
      v62 = 3753 * combatAttacker_1998AC;
      if ( *(_BYTE *)((uint8_t*)players_197F98 + v62 + 40) == 100 )
      {
        LOWORD(v62) = combatDefender_19988E;
        if ( combatDefender_19988E < numPlayers_199998 )
        {
          v62 = 3753 * combatDefender_19988E;
          if ( *(_BYTE *)((uint8_t*)players_197F98 + v62 + 40) == 100 )
            word_1998CE = 1;
        }
      }
    }
  }
  if ( combatAttacker_1998AC <= 8 )
  {
    v65 = sub_5699C(combatAttacker_1998AC);   /* wave 182: result was dropped */
    v66 = v65;
    v67 = combatAttacker_1998AC;
    word_199254[combatAttacker_1998AC] = v66;
    v68 = GetBestKnownWeapon_56CA2(v67);
    v62 = combatAttacker_1998AC;
    word_199242[combatAttacker_1998AC] = v68;
  }
  if ( combatDefender_19988E <= 8 )
  {
    v69 = sub_5699C(combatDefender_19988E);   /* wave 182: result was dropped */
    v70 = v69;
    v71 = combatDefender_19988E;
    word_199254[combatDefender_19988E] = v70;
    v72 = GetBestKnownWeapon_56CA2(v71);
    v62 = combatDefender_19988E;
    word_199242[combatDefender_19988E] = v72;
  }
  ServiceAudioTick_FE8BE(v62, 0, 0, 0);
  vars6 = sub_132065(mainPool_192ED4);
  v73 = sub_13209C(vars6);
  ServiceAudioTick_FE8BE(v73, 0, 0, 0);
  if ( (uint16_t)a29 == numStars_19999A )
  {
    sub_4D141();
    SetupAntaresCombatPlanet_4A8D3();
    v167 = 1;
    v165 = 1;
    goto LABEL_107;
  }
  v64 = sub_478FC;
  v176 = 0;
  qsort(v157, v156, 2, sub_478FC);   /* vlna 84: komparator z asm */
  v74 = 0;
LABEL_105:
  if ( v74 < v156 )
  {
    v75 = v157[v74];
    v64 = (int (*)(int16_t *, int16_t *))((uint8_t*)ships_197F9C);
    if ( ships_197F9C[v75].design.type )
      goto LABEL_104;
    if ( ++v176 >= 100 )
      goto LABEL_104;
    sub_4954A(v75, numCombatUnits_1998C0);
    v76 = 0;
    while ( 1 )
    {
      v64 = (int (*)(int16_t *, int16_t *))(combatUnits_192864 + 313 * numCombatUnits_1998C0);
      v77 = *(_WORD *)((char *)v64 + 11 * v76 + 82);
      if ( v77 < 0x25u )
      {
        if ( v77 > 0x20u )
        {
          v78 = v77 == 35;
LABEL_89:
          if ( v78 )
            v166 = 1;
        }
      }
      else if ( v77 <= 0x25u )
      {
        v167 = 1;
      }
      else if ( v77 < 0x27u )
      {
        v32 = 1;
      }
      else
      {
        if ( v77 > 0x27u )
        {
          v78 = v77 == 45;
          goto LABEL_89;
        }
        v177 = 1;
      }
      if ( ++v76 >= 8 )
      {
        if ( CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 6) || CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 23) )
          v31 = 1;
        CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 10);
        v75 = CombatUnitHasWorkingSystem_4B0D3(numCombatUnits_1998C0, 26);
        if ( (_WORD)v75 )
          v165 = 1;
        ++numCombatUnits_1998C0;
LABEL_104:
        ServiceAudioTick_FE8BE(v75, 0, 0, 0);
        ++v74;
        goto LABEL_105;
      }
    }
  }
  sub_4A9E9((int16_t)a30, v32);
LABEL_107:
  v79 = GetCombatColonyDefenseFlags_3A142((int)v64, v31);
  if ( (v79 & 4) != 0 )
    v32 = 1;
  ServiceAudioTick_FE8BE(v79, 0, 0, 0);
  sub_49F99(combatAttacker_1998AC);   /* 4855E movsx eax, word_1918AC */
  ServiceAudioTick_FE8BE(v80, 0, 0, 0);
  sub_49F99(combatDefender_19988E);   /* 4856F movsx eax, word_19188E */
  ServiceAudioTick_FE8BE(v81, 0, 0, 0);
  if ( (_WORD)v31 || g_orion150 )   /* 1.50 48583: nop */
  {
    dword_192820 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, 49, mainPool_192ED4);
    ServiceAudioTick_FE8BE(dword_192820, 0, 0, 0);
    sub_34286();
  }
  v82 = 1;
  LoadCombatBeamGraphics_A7518(v165);
  v175 = 23;
  dword_192950 = (int)sub_132065(mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_192950, 0, 0, 0);
  do
  {
    v83 = v82;
    v84 = 2 * v82;
    varA[3] = v84 + 13;
    ++v82;
    v149 = v175;
    v175 += 3;
    LOBYTE(v85) = sub_131ACB(v83, v84 + 13, v84 + 30, 63, v149);
  }
  while ( v82 < 16 );
  ServiceAudioTick_FE8BE(v85, 0, 0, 0);
  sub_1319E4(144, 32, 0, 0, 0, 0, 0, 0);
  v86 = MarkPaletteChanged_1318D4(0, 255);
  ServiceAudioTick_FE8BE(v86, 0, 0, 0);
  sub_133237();
  v87 = 1;
  v88 = sub_13209C((_BYTE *)dword_192950);
  ServiceAudioTick_FE8BE(v88, 0, 0, 0);
  dword_192928 = (int)sub_132065(mainPool_192ED4);
  v182 = 53;
  v89 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_1, 52, lbxCachePool_193174);
  v90 = FlicUnpackIfNeeded_12B79D(v89);
  ServiceAudioTick_FE8BE(v90, 0, 0, 0);
  do
  {
    v150 = v182;
    v91 = v87;
    v182 += 3;
    v92 = byte_1BB59B[4 * v87];
    v93 = byte_1BB59A[4 * v87];
    v94 = byte_1BB599[4 * v87++];
    sub_131ACB(v91, v94, v93, v92, v150);
  }
  while ( v87 < 16 );
  MarkPaletteChanged_1318D4(0, 255);
  sub_133237();
  sub_13209C((_BYTE *)dword_192928);
  dword_1928C4 = (int)sub_132065(mainPool_192ED4);
  v95 = 1;
  v96 = LbxCacheLoad_127C27((int)aSphersfxLbx_0, 0, lbxCachePool_193174);
  ServiceAudioTick_FE8BE(v96, 0, 0, 0);
  v183 = 53;
  FlicUnpackIfNeeded_12B79D(v96);
  do
  {
    v151 = v183;
    v97 = v95;
    v183 += 3;
    v98 = (uint8_t)byte_1BB59B[4 * (int16_t)v95];
    v99 = byte_1BB59A[4 * (int16_t)v95];
    v100 = byte_1BB599[4 * (int16_t)v95++];
    sub_131ACB(v97, v100, v99, v98, v151);
  }
  while ( (int16_t)v95 < 16 );
  MarkPaletteChanged_1318D4(0, 255);
  sub_133237();
  v101 = sub_13209C((_BYTE *)dword_1928C4);
  ServiceAudioTick_FE8BE(v101, 0, 0, 0);
  if ( v177 )
  {
    v95 = 1;
    dword_192948 = (int)LbxReloadNext_126B42((int)aCmbtsfxLbx_1, 2, mainPool_192ED4);
    ServiceAudioTick_FE8BE(dword_192948, 0, 0, 0);
    v184 = 23;
    dword_192944 = (int)sub_132065(mainPool_192ED4);
    do
    {
      v152 = v184;
      LOWORD(vE) = v95;   /* the word at [ebp+Eh] */
      v184 += 3;
      v98 = (uint8_t)byte_1BB49B[4 * ((int16_t)v95 / 2)];
      v102 = byte_1BB49A[4 * ((int16_t)v95 / 2)];
      v103 = byte_1BB499[4 * ((int16_t)v95 / 2)];
      v104 = v95++;
      sub_131ACB(v104, v103, v102, v98, v152);
    }
    while ( (int16_t)v95 < 16 );
    v105 = MarkPaletteChanged_1318D4(0, 255);
    ServiceAudioTick_FE8BE(v105, 0, 0, 0);
    sub_133237();
    sub_13209C((_BYTE *)dword_192944);
  }
  dword_19294C = dword_192950;
  if ( v167 )
  {
    v185 = 60;
    dword_1928DC = (int)sub_132065(mainPool_192ED4);
    v95 = 0;
    v106 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_1, 46, lbxCachePool_193174);
    FlicUnpackIfNeeded_12B79D(v106);
    do
    {
      v153 = v185;
      v107 = v95;
      v185 += 2;
      v108 = byte_1BB59B[4 * (int16_t)v95];
      v109 = byte_1BB59A[4 * (int16_t)v95];
      v110 = byte_1BB599[4 * (int16_t)v95++];
      sub_131ACB(v107, v110, v109, v108, v153);
    }
    while ( (int16_t)v95 < 16 );
    v98 = 0;
    sub_1319E4(144, 32, 0, 0, 0, 0, 0, 0);
    v111 = MarkPaletteChanged_1318D4(0, 255);
    ServiceAudioTick_FE8BE(v111, 0, 0, 0);
    sub_133237();
    sub_13209C((_BYTE *)dword_1928DC);
  }
  if ( v166 )
  {
    v95 = 1;
    dword_192954 = (int)sub_132065(mainPool_192ED4);
    do
    {
      v112 = 6 * (int16_t)v95 + 30;
      if ( v112 > 100 )
        LOBYTE(v112) = 100;
      v154 = v112;
      v113 = v95;
      v98 = (uint8_t)byte_1BB61B[4 * (int16_t)v95];
      v114 = byte_1BB61A[4 * (int16_t)v95];
      v115 = byte_1BB619[4 * (int16_t)v95++];
      LOBYTE(v116) = sub_131ACB(v113, v115, v114, v98, v154);
    }
    while ( (int16_t)v95 < 16 );
    ServiceAudioTick_FE8BE(v116, 0, 0, 0);
    MarkPaletteChanged_1318D4(0, 255);
    sub_133237();
    sub_13209C((_BYTE *)dword_192954);
  }
  if ( v32 )
  {
    v95 = 1;
    dword_1928AC = (int)sub_132065(mainPool_192ED4);
    ServiceAudioTick_FE8BE(dword_1928AC, 0, 0, 0);
    v117 = 53;
    v118 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_1, 40, lbxCachePool_193174);
    FlicUnpackIfNeeded_12B79D(v118);
    do
    {
      v155 = v117;
      v119 = v95;
      v117 += 3;
      v120 = byte_1BB59B[8 * (int16_t)v95];
      v121 = byte_1BB59A[8 * (int16_t)v95];
      v122 = byte_1BB599[8 * (int16_t)v95++];
      sub_131ACB(v119, v122, v121, v120, v155);
    }
    while ( (int16_t)v95 < 16 );
    v123 = MarkPaletteChanged_1318D4(0, 255);
    ServiceAudioTick_FE8BE(v123, 0, 0, 0);
    sub_133237();
    sub_13209C((_BYTE *)dword_1928AC);
    v98 = 0;
    sub_1319E4(144, 32, 0, 0, 0, 0, 0, 0);
  }
  v124 = sub_35F0A();
  ServiceAudioTick_FE8BE(v124, 0, 0, 0);
  sub_4A12A(combatAttacker_1998AC);   /* 489D7 movsx eax, word_1918AC */
  ServiceAudioTick_FE8BE(v125, 0, 0, 0);
  sub_4A12A(combatDefender_19988E);   /* 489E8 movsx eax, word_19188E */
  ServiceAudioTick_FE8BE(v126, 0, 0, 0);
  v127 = 0;
  sub_1320E9((_BYTE *)dword_192950);
  while ( v127 < numCombatUnits_1998C0 )
    sub_4C9F6(v127++);
  v128 = sub_49043();
  ServiceAudioTick_FE8BE(v128, 0, 0, 0);
  word_192B10[0] = 0;
  word_192B12 = 0;
  word_1998D4 = 0;
  SetupCombatControls_465D0();
  ServiceAudioTick_FE8BE(v129, 0, 0, 0);
  v130 = sub_4545B(v98, v95);   /* wave 184: 48A48 result */
  *(_DWORD *)((char *)&a7 + 2) = v130;
  AssignAutoFunction_1191CA((int)CombatAnimationTick_2F4EE, 1);
  LOWORD(v131) = SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  if ( combatDefender_19988E == 8 )
  {
    LOWORD(v95) = 8;
    v132 = combatAttacker_1998AC;
  }
  else
  {
    LOWORD(v95) = combatAttacker_1998AC;
    v132 = combatDefender_19988E;
  }
  if ( word_1998CE )
  {
    MemClear_127776(&word_190460, 0x10u);
    if ( currentPlayer_19999C == combatAttacker_1998AC )
      v133 = combatDefender_19988E;
    else
      v133 = combatAttacker_1998AC;
    NetSendMessage_F6816((int16_t)players_197F98[v133].networkPlayerId, 1005, (int)&word_17D853, 2u);
    v131 = sub_3FBFE(0);
  }
  v134 = ServiceAudioTick_FE8BE(v131, 0, 0, 0);
  while ( !WORD1(a7) )
  {
    for ( m = 0; (int16_t)m < numCombatUnits_1998C0; ++m )
    {
      if ( !(_WORD)m )
      {
        v134 = combatColony_199878;
        if ( combatColony_199878 == -1 )
          continue;
      }
      if ( g_orion150 && *Hook150_Ecode(0x1E1B04) == 1 && !(int16_t)CombatUnitHasWorkingSystem_4B0D3(m, 34) )   /* 1.50 048B21: sub_1E1BCA */
        continue;
      v136 = GetCombatUnitSpeed_4528F(m);   /* wave 184: 48B26 result */
      vE = 313 * (int16_t)m;
      *(_WORD *)((char *)(intptr_t)vE + combatUnits_192864 + 59) = v136;
      v137 = sub_366DD(m);   /* wave 184: 48B46 result */
      *(_WORD *)((char *)(intptr_t)vE + combatUnits_192864 + 52) = v137;
      v138 = sub_35D0D(m, 0);   /* wave 184: 48B5D result */
      *(_WORD *)((char *)(intptr_t)vE + combatUnits_192864 + 54) = v138;
      v139 = sub_35D0D(m, 1);   /* wave 184: 48B77 result */
      v140 = v139;
      v134 = vE + combatUnits_192864;
      *(_WORD *)((char *)(intptr_t)vE + combatUnits_192864 + 56) = v140;
    }
    ServiceAudioTick_FE8BE(v134, 0, 0, 0);
    for ( n = 0; n < 300 && !(g_orion150 && *Hook150_Ecode(0x1E1B04) == 1); ++n )   /* 1.50 048BA5: sub_1E1C1B */
    {
      v142 = 26 * n + combatMissiles_192B14;
      if ( *(int16_t *)v142 > 0 )
      {
        if ( !*(_WORD *)(v142 + 19) )
          *(_WORD *)(v142 + 19) = 20 * *(uint8_t *)(v142 + 22);
        v142 = combatMissiles_192B14;
        *(_BYTE *)(26 * n + combatMissiles_192B14 + 25) = 1;
      }
    }
    ServiceAudioTick_FE8BE(v142, 0, 0, 0);
    word_19B540 = -1;
    if ( word_17D853 )
    {
      if ( g_orion150 )
        Hook150_1E1B41(v95, v95);   /* 1.50 48BF9: jmp 1E1B41 */
      else
      {
        TacticalCombatLoop_42F7F(0, 0, v95);
        sub_4A5CE(v95);    /* wave 183: 48C01 movsx eax, si / call sub_4A5CE (sub_1694B9 was an IDA artifact) */
        sub_4A5CE(v132);   /* 48C09 movsx eax, di; 1.50 48C01, 48C0E call sub_1694B9 - not reached, 48BF9 jumps over */
        TacticalCombatLoop_42F7F(0, 1, v95);
      }
      v143 = sub_4545B(m, v95);   /* wave 184: 48C15 result */
      *(_DWORD *)((char *)&a7 + 2) = v143;
      if ( word_1998E0 )
        sub_2C555();
    }
    else
    {
      TacticalCombatLoop_42F7F((int16_t)v95, 0, v95);
      sub_4545B(m, v95);
      sub_4A5CE(v132);   /* wave 183: 48C49 movsx eax, di */
      if ( word_1998E0 )
        sub_2C555();
      v144 = sub_4545B(m, v95);   /* wave 184: 48C5B result */
      if ( !v144 )
      {
        word_19B540 = -1;
        TacticalCombatLoop_42F7F(v132, 0, v95);
        sub_4545B(m, v95);
      }
      sub_4A5CE(v95);    /* wave 183: 48C82 movsx eax, si */
      if ( word_1998E0 )
        sub_2C555();
      v145 = sub_4545B(m, v95);   /* wave 184: 48C94 result */
      if ( !v145 )
      {
        word_19B540 = -1;
        if ( g_orion150 )   /* 1.50 048CA6: sub_1E1D6E */
          *Hook150_Ecode(0x1E1B04) = 1;
        TacticalCombatLoop_42F7F((int16_t)v95, 1, v95);
        sub_4A4E4(v95);
      }
      if ( word_1998E0 )
        sub_2C555();
      v146 = sub_4545B(m, v95);   /* wave 184: 48CCC result */
      if ( !v146 )
      {
        word_19B540 = -1;
        TacticalCombatLoop_42F7F(v132, 1, v95);
        sub_4A4E4(v132);
      }
      if ( word_1998E0 )
        sub_2C555();
      v147 = sub_4545B(m, v95);   /* wave 184: 48D04 result */
      *(_DWORD *)((char *)&a7 + 2) = v147;
    }
    if ( g_orion150 )   /* 1.50 048D13: sub_1E1D7B */
    {
      if ( word_17D853 != 1 )
        *Hook150_Ecode(0x1E1B04) = 0;
      if ( *Hook150_Ecode(0x1E1B04) != 1 )
        ++word_199890;
    }
    else
      ++word_199890;
    v134 = sub_4A575(v132);
  }
  if ( combatColony_199878 != -1 )
    v178 -= colonies_192B18[combatColony_199878].population;
LABEL_181:
  sub_4B184((int16_t)a29, v178, SWORD1(a7));
  if ( (WORD1(a7) == 1 || WORD1(a7) == 666)
    && combatAttacker_1998AC < 8
    && combatDefender_19988E >= 10
    && *(_BYTE *)(((uint8_t*)ships_197F9C) + 129 * *v157 + (g_orion150 ? 20 : 19)) )   /* 1.50 48D8C: +14h */
  {
    sub_F9711(combatDefender_19988E, -1, combatAttacker_1998AC);
  }
  if ( (SWORD1(a7) == -1 || WORD1(a7) == 666)
    && combatDefender_19988E < 8
    && combatAttacker_1998AC >= 10
    && *(_BYTE *)(129 * *v159 + ((uint8_t*)ships_197F9C) + (g_orion150 ? 20 : 19)) )   /* 1.50 48DE1: +14h */
  {
    sub_F9711(combatAttacker_1998AC, -1, combatDefender_19988E);
  }
  if ( !v186 )
  {
    ClearFields_11C2F0();
    DeactivateAutoFunction_119281();
    DeactivateHelpList_1196F7();
    SetMouseList_123E6C((int)varA, 1);
    FadeOut_C5BB9();
    sub_1319E4(160, 95, 0, 0, 0, 0, 0, 0);
    SetAutoFunction_107BA((int *)varsA);
    if ( g_orion150 )   /* 1.50 048E4F: sub_1E3D70 */
      word_1998E0 = 0;
    sub_112C96(-1, 30);
    PlayRandomMapMusic_2484F();
    UpdateStarDisplayOwners_8A4C4();
    sub_1320E9(vars6);
    BeginScreen_8F1C4((void (*)(int, int))DrawMainScreen_84E9D, &byte_199F28, 0);
  }
  AllocMainScreenBuffers_82348();
  byte_199C93 = word_1998CC;
  byte_199C90 = word_19987E;
  byte_199C92 = word_1998C4;
  byte_199C91 = word_1998EE;
  byte_199C94 = word_1998E4;
  if ( WORD1(a7) == 666 )
    *(_DWORD *)((char *)&a7 + 2) = 0;
  word_19994C = word_1998CE;
  return *(_DWORD *)((char *)&a7 + 2);
#undef a5
#undef a6
#undef a7
#undef a8
#undef a9
#undef a10
#undef a11
#undef a12
#undef a13
#undef a14
#undef a15
#undef a16
#undef a17
#undef a18
#undef a19
#undef a20
#undef a21
#undef a22
#undef a23
#undef a24
#undef a25
#undef a26
#undef a27
#undef a28
}
// 47939: variables would overlap: ^EC.4(retaddr) and ^EE.4
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 17D853: using guessed type int16_t word_17D853;
// 18F4B0: using guessed type int dword_18F4B0[];
// 18F4B4: using guessed type int dword_18F4B4;
// 18F4B8: using guessed type int dword_18F4B8;
// 18F4BC: using guessed type int dword_18F4BC;
// 18F4C0: using guessed type int dword_18F4C0[];
// 18F768: using guessed type int dword_18F768[112];
// 190460: using guessed type int16_t word_190460;
// 192818: using guessed type int dword_192818;
// 19281C: using guessed type int dword_19281C;
// 192820: using guessed type int dword_192820;
// 192824: using guessed type int dword_192824;
// 192828: using guessed type int dword_192828;
// 19282C: using guessed type int dword_19282C;
// 192830: using guessed type int dword_192830;
// 192838: using guessed type int dword_192838;
// 19283C: using guessed type int dword_19283C;
// 192840: using guessed type int dword_192840;
// 192848: using guessed type int dword_192848;
// 192850: using guessed type int dword_192850;
// 192854: using guessed type int dword_192854;
// 192860: using guessed type int dword_192860;
// 192864: using guessed type int combatUnits_192864;
// 19286C: using guessed type int dword_19286C;
// 192870: using guessed type int dword_192870;
// 192874: using guessed type int dword_192874;
// 19287C: using guessed type int dword_19287C;
// 192884: using guessed type int dword_192884;
// 1928A8: using guessed type int dword_1928A8;
// 1928AC: using guessed type int dword_1928AC;
// 1928C4: using guessed type int dword_1928C4;
// 1928DC: using guessed type int dword_1928DC;
// 19291C: using guessed type int dword_19291C[];
// 192928: using guessed type int dword_192928;
// 192944: using guessed type int dword_192944;
// 192948: using guessed type int dword_192948;
// 19294C: using guessed type int dword_19294C;
// 192950: using guessed type int dword_192950;
// 192954: using guessed type int dword_192954;
// 192B10: using guessed type int16_t word_192B10[];
// 192B12: using guessed type int16_t word_192B12;
// 192B14: using guessed type int combatMissiles_192B14;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199242: using guessed type int16_t word_199242[9];
// 199254: using guessed type int16_t word_199254[42];
// 199876: using guessed type int16_t word_199876;
// 199878: using guessed type int16_t combatColony_199878;
// 19987A: using guessed type int16_t word_19987A;
// 19987C: using guessed type int16_t word_19987C;
// 19987E: using guessed type int16_t word_19987E;
// 199880: using guessed type int16_t word_199880;
// 199882: using guessed type int16_t word_199882;
// 199884: using guessed type int16_t word_199884;
// 199886: using guessed type int16_t word_199886;
// 19988A: using guessed type int16_t word_19988A;
// 19988C: using guessed type int16_t word_19988C;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 199890: using guessed type int16_t word_199890;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998C4: using guessed type int16_t word_1998C4;
// 1998C6: using guessed type int16_t word_1998C6;
// 1998C8: using guessed type int16_t word_1998C8;
// 1998CA: using guessed type int16_t word_1998CA;
// 1998CC: using guessed type int16_t word_1998CC;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998D4: using guessed type int16_t word_1998D4;
// 1998D6: using guessed type int16_t word_1998D6;
// 1998DA: using guessed type int16_t word_1998DA;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998E2: using guessed type int16_t word_1998E2;
// 1998E4: using guessed type int16_t word_1998E4;
// 1998EE: using guessed type int16_t word_1998EE;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F4: using guessed type int16_t word_1998F4;
// 1998F6: using guessed type int16_t word_1998F6;
// 1998FC: using guessed type int16_t word_1998FC;
// 199904: using guessed type int16_t word_199904;
// 199906: using guessed type int16_t word_199906;
// 19994C: using guessed type int16_t word_19994C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BE9: using guessed type char byte_199BE9;
// 199C90: using guessed type char byte_199C90;
// 199C91: using guessed type char byte_199C91;
// 199C92: using guessed type char byte_199C92;
// 199C93: using guessed type char byte_199C93;
// 199C94: using guessed type char byte_199C94;
// 199F28: using guessed type char byte_199F28;
// 199F3A: using guessed type char gameMode_199F3A;
// 19B540: using guessed type int16_t word_19B540;
// 19B57C: using guessed type char byte_19B57C;


//----- (00048EDF) --------------------------------------------------------
int sub_48EDF(int a1, int a2)
{
  uint8_t v2; // bl

  v2 = *(_BYTE *)(a1 + 37);
  if ( v2 == *(_BYTE *)(a2 + 37) )
    return 0;
  if ( v2 >= *(_BYTE *)(a2 + 37) )
    return -1;
  return 1;
}


//----- (00048F49) --------------------------------------------------------
char sub_48F49( int a1, int a2, int a3, int a4)
{
  char v6; // dl
  int v7; // eax
  int v8; // eax
  int v9; // ecx
  int v10; // ebx
  int v12; // [esp+4h] [ebp-Ch]

  v6 = 1;
  if ( combatColony_199878 != -1 )
  {
    switch ( planets_1930D4[colonies_192B18[combatColony_199878].planet].size )
    {
      case 0:
        a4 = 3;
        break;
      case 1:
        a4 = 4;
        break;
      case 2:
        a4 = 6;
        break;
      case 3:
        a4 = 7;
        break;
      case 4:
        a4 = 8;
        break;
      default:
        break;
    }
    v12 = *(uint8_t *)(combatUnits_192864 + 33);
    if ( a1 + 2 >= v12 && a1 <= a4 + v12 )
    {
      v7 = *(uint8_t *)(combatUnits_192864 + 34);
      if ( a2 <= v7 + a4 && a2 + 2 >= v7 )
        v6 = 0;
    }
    if ( a3 > -1 )
    {
      v8 = combatUnits_192864 + 313 * a3;
      v9 = *(uint8_t *)(v8 + 33);
      if ( v9 <= a1 + 2 && a1 <= v9 + 3 )
      {
        v10 = *(uint8_t *)(v8 + 34);
        if ( a2 <= v10 + 3 && a2 + 2 >= v10 )
          return 0;
      }
    }
  }
  return v6;
}
// 192864: using guessed type int combatUnits_192864;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199878: using guessed type int16_t combatColony_199878;


//----- (00049043) --------------------------------------------------------
/* the column step of a ship by its size byte +25h (0 -> 1, 1-2 -> 2, 3-5 -> 3, else 0) */
static int16_t sub_49043_step(uint8_t size)
{
  if ( !size )
    return 1;
  if ( size <= 2u )
    return 2;
  if ( size <= 5u )
    return 3;
  return 0;
}

/* 1.50 490FC, 49155, 49186, 049137, 0491D6, 049220, 049261, 049320, 049373, 0493B3, 493BD, 49443: sub_49043 */
/* byte +1Fh == FFh instead of byte +31h == 0; 049137 sub_1E01CA ship 0 size
   5 (2 with byte 23F09F); the attacker's ships go up the column until it is full, then down (0491D6 sub_1E3321,
   049220 sub_1E3395, 049261 sub_1E3383 - a new column only when both halves are full); the defender's ships take
   the first place sub_48F49 allows (049320 sub_1E333B, 049373 sub_1E33A7, 0493B3 sub_1E3380, 493BD je 49320) and
   the downward half checks its own row (49443) */
static _BYTE *sub_49043_150(void)
{
  uint8_t *ship0 = (uint8_t *)(intptr_t)combatUnits_192864;
  uint8_t *s;
  _BYTE *result;
  int16_t i;
  int16_t v0 = -1;    // di
  int16_t v1 = 0;     // si - defender ships
  int16_t v33 = 0;    // [ebp-4] attacker ships
  int16_t v24, v30;   // [ebp-28h] / [ebp-10h] attacker / defender column
  int16_t v32 = 34, v25 = 34, v29 = 34, v27 = 34;   // [ebp-8], [ebp-24h], [ebp-14h], [ebp-1Ch] rows
  char v26, v28;      // [ebp-20h] / [ebp-18h] facing
  char v31 = 0;       // [ebp-0Ch]
  char ok;

  if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE == 1 )
  {
    v24 = 25;
    v30 = 55;
    v28 = 0;
    v26 = 8;
    ship0[33] = 65;
  }
  else
  {
    v24 = 55;
    v30 = 25;
    v28 = 8;
    v26 = 0;
    ship0[33] = 10;
  }
  ship0[37] = 100;
  ship0[34] = 34;
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * i);
    if ( s[31] == 0xFF )
    {
      v31 = s[37];
      s[37] = 99;
    }
  }
  qsort(combatUnits_192864, numCombatUnits_1998C0, 313, sub_48EDF);
  ship0 = (uint8_t *)(intptr_t)combatUnits_192864;
  result = ship0;
  ship0[37] = *Hook150_Eseg(0x23F09F) == 1 ? 2 : 5;
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * i);
    if ( s[31] == 0xFF )
      s[37] = v31;
  }
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * i);
    if ( s[31] == 0xFF )
    {
      s[33] = v30 >= 40 ? ship0[33] - 4 : ship0[33] + 11;
      result = ship0;
      v0 = i;
      s[34] = ship0[34] + 1;
      continue;
    }
    if ( s[32] == combatAttacker_1998AC )
    {
      if ( !(v33 & 1) && v32 > 64 )
        ++v33;
      if ( !(v33 & 1) )
      {
        s[33] = (uint8_t)v24;
        s[34] = (uint8_t)v32;
        v32 += sub_49043_step(s[37]) + 1;
        if ( v32 > 64 && v25 < 4 )
        {
          if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE )
            v24 -= 3;
          else
            v24 += 3;
          v25 = 34;
          v32 = 34;
        }
      }
      else
      {
        if ( v25 < 4 && v32 > 64 )
        {
          if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE )
            v24 -= 3;
          else
            v24 += 3;
          v25 = 34;
          v32 = 34;
        }
        v25 -= sub_49043_step(s[37]) + 1;
        s[33] = (uint8_t)v24;
        s[34] = (uint8_t)v25;
      }
      s[35] = v28;
      ++v33;
    }
    else
    {
      for ( ;; )
      {
        if ( v1 & 1 )
        {
          do
          {
            if ( v27 < 4 )
            {
              if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE )
                v30 += 3;
              else
                v30 -= 3;
              v27 = 34;
              v29 = 34;
            }
            v27 -= sub_49043_step(s[37]) + 1;
          }
          while ( !sub_48F49(v30, v27, v0, i) );
          s[33] = (uint8_t)v30;
          s[34] = (uint8_t)v27;
          break;
        }
        if ( v29 > 64 )
        {
          ++v1;
          continue;
        }
        ok = sub_48F49(v30, v29, v0, i) != 0;
        if ( ok )
        {
          s[33] = (uint8_t)v30;
          s[34] = (uint8_t)v29;
        }
        v29 += sub_49043_step(s[37]) + 1;
        if ( v29 > 64 && v27 < 4 )
        {
          if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE )
            v30 += 3;
          else
            v30 -= 3;
          v27 = 34;
          v29 = 34;
        }
        if ( ok )
          break;
      }
      s[35] = v26;
      ++v1;
    }
    result = s;
  }
  return result;
}

_BYTE *sub_49043()
{
  int16_t v0; // di
  char v1; // si
  int v2; // eax
  char v3; // dl
  int v4; // eax
  int16_t v5; // cx
  int v6; // eax
  _BYTE *result; // eax
  int16_t v8; // cx
  int16_t i; // cx
  uint8_t *v10; // eax
  uint8_t v11; // dl
  int16_t v12; // dx
  uint16_t v13; // ax
  int16_t v14; // dx
  uint16_t v15; // ax
  int16_t v16; // dx
  int v17; // eax
  char v18; // dl
  uint16_t v19; // dx
  int16_t v20; // ax
  uint16_t v21; // dx
  int16_t v22; // ax
  int v23; // eax
  int16_t v24; // [esp+0h] [ebp-28h]
  int16_t v25; // [esp+4h] [ebp-24h]
  char v26; // [esp+8h] [ebp-20h]
  int16_t v27; // [esp+Ch] [ebp-1Ch]
  char v28; // [esp+10h] [ebp-18h]
  int16_t v29; // [esp+14h] [ebp-14h]
  int16_t v30; // [esp+18h] [ebp-10h]
  char v31; // [esp+1Ch] [ebp-Ch]
  int16_t v32; // [esp+20h] [ebp-8h]
  char v33; // [esp+24h] [ebp-4h]

  if ( g_orion150 )
    return sub_49043_150();
  v33 = 0;
  v0 = -1;
  v1 = 0;
  if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE == 1 )
  {
    v24 = 25;
    v30 = 55;
    v28 = 0;
    v2 = combatUnits_192864;
    v3 = 65;
    v26 = 8;
  }
  else
  {
    v24 = 55;
    v30 = 25;
    v28 = 8;
    v2 = combatUnits_192864;
    v3 = 10;
    v26 = 0;
  }
  *(_BYTE *)(v2 + 33) = v3;
  v32 = 34;
  v25 = 34;
  v29 = 34;
  v4 = combatUnits_192864;
  v27 = 34;
  *(_BYTE *)(combatUnits_192864 + 37) = 100;
  v5 = 1;
  *(_BYTE *)(v4 + 34) = 34;
  while ( v5 < numCombatUnits_1998C0 )
  {
    v6 = combatUnits_192864 + 313 * v5;
    if ( !*(_BYTE *)(v6 + 49) )
    {
      v31 = *(_BYTE *)(v6 + 37);
      *(_BYTE *)(v6 + 37) = 99;
    }
    ++v5;
  }
  qsort(combatUnits_192864, numCombatUnits_1998C0, 313, sub_48EDF);
  result = (_BYTE *)combatUnits_192864;
  v8 = 1;
  *(_BYTE *)(combatUnits_192864 + 37) = 3;
  while ( v8 < numCombatUnits_1998C0 )
  {
    result = (_BYTE *)(combatUnits_192864 + 313 * v8);
    if ( !result[49] )
      result[37] = v31;
    ++v8;
  }
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    v10 = (uint8_t *)(combatUnits_192864 + 313 * i);
    if ( v10[49] )
    {
      v12 = v10[32];
      if ( v12 == combatAttacker_1998AC )
      {
        if ( (v33 & 1) != 0 )
        {
          if ( v25 < 4 )
          {
            if ( v12 == currentPlayer_19999C || word_1998CE )
              v24 -= 3;
            else
              v24 += 3;
            v25 = 34;
            v32 = 34;
          }
          v15 = *(uint8_t *)(combatUnits_192864 + 313 * i + 37);
          v16 = 0;
          if ( *(_BYTE *)(combatUnits_192864 + 313 * i + 37) )
          {
            if ( v15 <= 2u )
            {
              v16 = 2;
            }
            else if ( v15 <= 5u )
            {
              v16 = 3;
            }
          }
          else
          {
            v16 = 1;
          }
          v25 -= v16 + 1;
          v17 = combatUnits_192864 + 313 * i;
          *(_BYTE *)(v17 + 33) = v24;
          *(_BYTE *)(v17 + 34) = v25;
        }
        else
        {
          v10[33] = v24;
          v10[34] = v32;
          v13 = v10[37];
          v14 = 0;
          if ( v13 )
          {
            if ( v13 <= 2u )
            {
              v14 = 2;
            }
            else if ( v13 <= 5u )
            {
              v14 = 3;
            }
          }
          else
          {
            v14 = 1;
          }
          v32 += v14 + 1;
          if ( v32 > 64 )
          {
            if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE )
              v24 -= 3;
            else
              v24 += 3;
            v25 = 34;
            v32 = 34;
          }
        }
        result = (_BYTE *)(combatUnits_192864 + 313 * i);
        v18 = v28;
        ++v33;
      }
      else
      {
        if ( (v1 & 1) != 0 )
        {
          do
          {
            if ( v27 < 4 )
            {
              if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE )
                v30 += 3;
              else
                v30 -= 3;
              v27 = 34;
              v29 = 34;
            }
            v21 = *(uint8_t *)(313 * i + combatUnits_192864 + 37);
            v22 = 0;
            if ( *(_BYTE *)(313 * i + combatUnits_192864 + 37) )
            {
              if ( v21 <= 2u )
              {
                v22 = 2;
              }
              else if ( v21 <= 5u )
              {
                v22 = 3;
              }
            }
            else
            {
              v22 = 1;
            }
            v27 -= v22 + 1;
          }
          while ( !sub_48F49(v30, v29, v0, i) );
          v23 = combatUnits_192864 + 313 * i;
          *(_BYTE *)(v23 + 33) = v30;
          *(_BYTE *)(v23 + 34) = v27;
        }
        else
        {
          v10[33] = v30;
          v10[34] = v29;
          do
          {
            v19 = *(uint8_t *)(313 * i + combatUnits_192864 + 37);
            v20 = 0;
            if ( *(_BYTE *)(313 * i + combatUnits_192864 + 37) )
            {
              if ( v19 <= 2u )
              {
                v20 = 2;
              }
              else if ( v19 <= 5u )
              {
                v20 = 3;
              }
            }
            else
            {
              v20 = 1;
            }
            v29 += v20 + 1;
            if ( v29 > 64 )
            {
              if ( combatAttacker_1998AC == currentPlayer_19999C || word_1998CE )
                v30 += 3;
              else
                v30 -= 3;
              v27 = 34;
              v29 = 34;
            }
          }
          while ( !sub_48F49(v30, v29, v0, i) );
        }
        result = (_BYTE *)(313 * i + combatUnits_192864);
        v18 = v26;
        ++v1;
      }
      result[35] = v18;
    }
    else
    {
      if ( v30 >= 40 )
        v11 = *(_BYTE *)(combatUnits_192864 + 33) - 4;
      else
        v11 = *(_BYTE *)(combatUnits_192864 + 33) + 11;
      v10[33] = v11;
      result = (_BYTE *)combatUnits_192864;
      v0 = i;
      *(_BYTE *)(313 * i + combatUnits_192864 + 34) = *(_BYTE *)(combatUnits_192864 + 34) + 1;
    }
  }
  return result;
}
// 4915C: v31 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 133EF4: using guessed type int qsort(_DWORD, _DWORD, _DWORD, _DWORD);
// 192864: using guessed type int combatUnits_192864;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998CE: using guessed type int16_t word_1998CE;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000494A8) --------------------------------------------------------
int sub_494A8( int a1, int a2)
{
  int v3; // eax
  int v4; // ebx
  int v5; // ebx
  int v6; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = combatUnits_192864 + 313 * a1;
  v4 = 0;
  LOWORD(a2) = *(uint8_t *)(v3 + 37);
  if ( *(_BYTE *)(v3 + 38) )
  {
    if ( g_orion150 )   /* 1.50 494CE, 0494CF: push ecx, sub_1E84A3 - word table 23CF08 by size (+3 / +4 with word +1Eh == -1) */
    {
      uint16_t idx = (uint16_t)(int8_t)*(_BYTE *)(v3 + 37);

      if ( *(int16_t *)(v3 + 30) == -1 )
        idx += *Hook150_Eseg(0x23F09F) ? 3 : 4;
      v4 = *(uint16_t *)((char *)&word_17F6C1 + 59 * (uint16_t)(int8_t)*(_BYTE *)(v3 + 38))
         * *(uint16_t *)Hook150_Eseg(0x23CF08 + 2 * idx);
    }
    else
    {
      if ( *(_BYTE *)(v3 + 37) >= 5u )
        v5 = a2 + 2;
      else
        v5 = a2 + 1;
      v6 = 59 * *(uint8_t *)(v3 + 38);
      LOWORD(v6) = 5 * *(int16_t *)((char *)&word_17F6C1 + v6);
      v4 = v6 * v5;
    }
    if ( word_1998CA && !CombatUnitHasWorkingSystem_4B0D3(a1, 13) )
      v4 = 0;
    if ( CombatUnitHasWorkingSystem_4B0D3(a1, 20) )   /* 1.50 049521: sub_1E11CB, word 23D100 % more */
      return g_orion150 ? (int16_t)v4 * (*(uint16_t *)Hook150_Eseg(0x23D100) + 100) / 100 : 3 * (int16_t)v4 / 2;
  }
  return v4;
}
// 17F6C1: using guessed type int16_t word_17F6C1;
// 192864: using guessed type int combatUnits_192864;
// 1998CA: using guessed type int16_t word_1998CA;


//----- (0004954A) --------------------------------------------------------
int sub_4954A( int a1, int a2)
{
  int v3; // ecx
  _BYTE *v4; // ecx
  int v5; // eax
  char v6; // dl
  int v7; // ecx
  _BYTE *v8; // eax
  char v9; // dl
  int v10; // esi
  int v11; // eax
  int v12; // ecx
  int16_t i; // si
  int v14; // ecx
  int v15; // eax
  int v16; // eax
  int v17; // ecx
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int v21; // ecx
  int v22; // esi
  int v23; // eax
  int v24; // esi
  int v25; // eax
  int v26; // ecx
  int v27; // eax
  int v28; // edi
  int v29; // edx
  int v30; // esi
  int v31; // eax
  int v32; // ecx
  int v33; // eax
  int v34; // eax
  uint8_t *v35; // esi
  int16_t *v36; // ecx
  int v37; // ecx
  int v38; // eax
  int v39; // esi
  int16_t v41; // [esp+0h] [ebp-10h]
  int v42; // [esp+8h] [ebp-8h]
  int v43; // [esp+Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v41 = a1;   /* wave 181: v41 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 129 * a1;
  v43 = 313 * (int16_t)a2;
  strcpy((char *)(v43 + combatUnits_192864), (char *)(v3 + ((uint8_t*)ships_197F9C)));
  v4 = (_BYTE *)(((uint8_t*)ships_197F9C) + v3);
  v5 = v43 + combatUnits_192864;
  *(_BYTE *)(v5 + 32) = v4[99];
  *(_BYTE *)(v5 + 312) = v4[93];
  *(_WORD *)(v5 + 30) = v41;
  *(_BYTE *)(v5 + 38) = v4[18];
  *(_BYTE *)(v5 + 50) = v4[21];
  if ( *(_BYTE *)(v5 + 32) < 8u )
  {
    v6 = v4[19];
  }
  else
  {
    v6 = GetBestDrive_56726(*(uint8_t *)(v5 + 32));
    v5 = v43 + combatUnits_192864;
  }
  *(_BYTE *)(v5 + 49) = v6;
  v7 = 129 * v41 + ((uint8_t*)ships_197F9C);
  v8 = (_BYTE *)(combatUnits_192864 + 313 * (int16_t)a2);
  v8[58] = *(_BYTE *)(v7 + 96);
  v9 = *(_BYTE *)(v7 + 16);
  v8[36] = 0;
  v10 = 0;
  v8[37] = v9;
  do
  {
    v11 = (int16_t)v10 + 129 * v41 + ((uint8_t*)ships_197F9C);
    v12 = combatUnits_192864 + 313 * (int16_t)a2 + (int16_t)v10;
    *(_BYTE *)(v12 + 76) = *(_BYTE *)(v11 + 23);
    ++v10;
    *(_BYTE *)(v12 + 178) = *(_BYTE *)(v11 + 118);
  }
  while ( (int16_t)v10 < 5 );
  for ( i = 0; i < 8; ++i )
  {
    v14 = 129 * v41 + ((uint8_t*)ships_197F9C) + 8 * i;
    v15 = combatUnits_192864 + 313 * (int16_t)a2 + 11 * i;
    *(_WORD *)(v15 + 82) = *(_WORD *)(v14 + 28);
    *(_BYTE *)(v15 + 84) = *(_BYTE *)(v14 + 31);
    *(_BYTE *)(v15 + 85) = *(_BYTE *)(v14 + 32);
    *(_WORD *)(v15 + 86) = *(_WORD *)(v14 + 33);
    *(_WORD *)(v15 + 88) = *(uint8_t *)(v14 + 35);
    if ( *(_BYTE *)(v15 + 85) == 16 )
      *(_BYTE *)(v15 + 85) = 15;
    v16 = 313 * (int16_t)a2 + combatUnits_192864 + 11 * i;
    v17 = 28 * *(int16_t *)(v16 + 82);
    *(_BYTE *)(v16 + 90) = 1;
    *(_BYTE *)(v16 + 91) = *(_BYTE *)(v16 + 84);
    if ( byte_17F80F[v17] == 2 )
    {
      *(_WORD *)(v16 + 88) = 0;
    }
    else if ( byte_17F80F[v17] != 1 )
    {
      *(_WORD *)(v16 + 88) = (uint8_t)byte_17F810[v17];
    }
    v18 = 313 * (int16_t)a2 + combatUnits_192864 + 11 * i;
    if ( *(_WORD *)(v18 + 82) == 33 )
      *(_WORD *)(v18 + 88) *= *(uint8_t *)(v18 + 84);
    v19 = 11 * i;
    *(_BYTE *)(combatUnits_192864 + 313 * (int16_t)a2 + v19 + 92) = 0;
  }
  v20 = 0;
  do
  {
    v21 = combatUnits_192864 + 313 * (int16_t)a2;
    v22 = (int16_t)v20++;
    *(_BYTE *)(v21 + v22 + 184) = 1;
  }
  while ( (int16_t)v20 < 8 );
  v23 = 129 * v41 + ((uint8_t*)ships_197F9C);
  *(_BYTE *)(v21 + 172) = g_orion150 ? Hook150_1E2D19(v23) : *(_BYTE *)(v23 + 113);   /* 1.50 04978C */
  v24 = *(int16_t *)(v23 + 116);
  if ( v24 <= -1 || leaderTable_1930DC[v24].eta )
    *(_WORD *)(combatUnits_192864 + 313 * (int16_t)a2 + 173) = -1;
  else
    *(_WORD *)(v21 + 173) = *(_WORD *)(v23 + 116);
  v25 = ((uint8_t*)ships_197F9C) + 129 * v41;
  if ( *(_BYTE *)(v25 + 17) || *(char *)(v25 + 99) > 8 )
  {
    *(_BYTE *)(combatUnits_192864 + 313 * (int16_t)a2 + 175) = -1;
  }
  else
  {
    v26 = 313 * (int16_t)a2;
    v27 = v26 + combatUnits_192864 + 76;
    *(_BYTE *)(v27 + 99) = byte_180022[36 * *(uint8_t *)(v26 + combatUnits_192864 + 37)];
    if ( (uint16_t)GetBit_1276F0(v27, 0x24u) == 1 && !(uint16_t)GetBit_1276F0(v26 + combatUnits_192864 + 178, 0x24u) )
      *(_BYTE *)(v26 + combatUnits_192864 + 175) *= 2;
  }
  v28 = 313 * (int16_t)a2;
  v29 = 129 * v41;
  *(_WORD *)(v28 + combatUnits_192864 + 170) = sub_58387(v41, v29, a2, v41);
  v30 = ((uint8_t*)ships_197F9C);
  LOWORD(v30) = CalcShipArmorPoints_58425(v41) - *(_WORD *)(v29 + v30 + 123);
  v31 = v28 + combatUnits_192864;
  v32 = v29 + ((uint8_t*)ships_197F9C);
  *(_WORD *)(v31 + 194) = v30;
  *(_BYTE *)(v31 + 51) = *(_BYTE *)(v32 + 22);
  LOWORD(v29) = *(_WORD *)(v32 + 125);
  *(_WORD *)(v31 + 192) = v29;
  if ( (int16_t)v29 > *(int16_t *)(v31 + 170) )
    *(_WORD *)(v31 + 192) = *(_WORD *)(v31 + 170) - 1;
  v33 = combatUnits_192864 + 313 * (int16_t)a2;
  if ( *(_BYTE *)(v33 + 37) == 5 && (g_orion150 ? *(int8_t *)(v33 + 312) < 8 : *(_BYTE *)(v33 + 32) < 8u) )   /* 1.50 0498F5: sub_1E3273 byte +138h */
    *(_WORD *)(v33 + 196) = 43;
  else
    *(_WORD *)(313 * (int16_t)a2 + combatUnits_192864 + 196) = (int8_t)ships_197F9C[v41].design.picture;
  v42 = 313 * (int16_t)a2;
  v34 = v42 + combatUnits_192864;
  *(_BYTE *)(v34 + 75) = 0;
  CalcDesignCombatStats_36470(v34);
  v35 = (uint8_t *)(129 * v41 + ((uint8_t*)ships_197F9C));
  v36 = (int16_t *)(v42 + combatUnits_192864);
  v36[154] = *(int16_t *)(v42 + combatUnits_192864 + 254) * (100 - v35[110]) / 100;
  v36[128] = v36[101] * (100 - v35[111]) / 100;
  v36[129] = v36[102] - v35[112];
  *(_WORD *)(v42 + combatUnits_192864 + 39) = sub_494A8(a2, (int)v35);
  v37 = 0;
  do
  {
    v38 = combatUnits_192864 + 313 * (int16_t)a2;
    v39 = (int16_t)v37++;
    *(_WORD *)(v38 + 2 * v39 + 41) = *(_WORD *)(v38 + 39);
  }
  while ( (int16_t)v37 < 4 );
  if ( *(_BYTE *)(v38 + 32) > 8u && !*(_BYTE *)(v38 + 49) )
  {
    switch ( *(_BYTE *)(v38 + 32) )
    {
      case 9:
      case 0xB:
        *(_BYTE *)(v38 + 49) = 4;
        break;
      case 0xA:
      case 0xE:
        *(_BYTE *)(v38 + 49) = 2;
        break;
      case 0xC:
      case 0xD:
        *(_BYTE *)(v38 + 49) = 6;
        break;
      default:
        return sub_4C9F6(a2);
    }
  }
  return sub_4C9F6(a2);
}
// 192864: using guessed type int combatUnits_192864;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (00049A41) --------------------------------------------------------
void ScrollCombatViewByMouse_49A41(int a1, int a2)
{
  int16_t v2; // si
  int16_t v3; // bx
  int v4; // ecx
  int16_t v5; // si
  int16_t v6; // ax
  int16_t v7; // si
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int16_t v13; // [esp+0h] [ebp-4h]

  v13 = 0;
  while ( GetMouseX_123ABA() < 5 || GetMouseX_123ABA() > 635 || GetMouseY_123AE7() < 5 || GetMouseY_123AE7() > 475 )
  {
    a1 = 1;
    v2 = combatViewX_1998F0;
    LOWORD(a2) = combatViewY_1998F2;
    v3 = combatViewX_1998F0;
    ++v13;
    v4 = a2;
    if ( v13 > 2 )
      a1 = 2;
    if ( v13 > 4 )
      a1 = 3;
    if ( Hook150_1E07A4() )   /* 1.50 49AB3: call sub_1E07A4 */
      continue;
    if ( GetMouseX_123ABA() < 5 )
      v3 = combatViewX_1998F0 - a1;
    if ( GetMouseX_123ABA() > 635 )
      v3 = a1 + combatViewX_1998F0;
    if ( GetMouseY_123AE7() < 5 )
    {
      LOWORD(v4) = combatViewY_1998F2;
      v4 -= a1;
    }
    if ( GetMouseY_123AE7() > 475 )
    {
      LOWORD(v4) = combatViewY_1998F2;
      v4 += a1;
    }
    if ( v3 < 0 )
      v3 = 0;
    if ( v3 > 49 )
      v3 = 49;
    if ( (v4 & 0x8000u) != 0 )
      v4 = 0;
    if ( (int16_t)v4 > 50 )
      v4 = 50;
    v5 = v2 - v3;
    a2 -= v4;
    if ( v5 >= 0 )
    {
      if ( v5 <= 0 )
        v6 = 0;
      else
        v6 = -1;
    }
    else
    {
      v6 = 1;
    }
    if ( (a2 & 0x8000u) == 0 )
    {
      if ( (int16_t)a2 <= 0 )
        v7 = 0;
      else
        v7 = -1;
    }
    else
    {
      v7 = 1;
    }
    if ( v3 != combatViewX_1998F0 )
    {
      word_19988C -= 80 * v6;
      word_199886 -= 40 * v6;
      v8 = 20 * v6 / 2;
      a1 = word_199880 - v8;
      word_199880 -= v8;
    }
    if ( (_WORD)v4 != combatViewY_1998F2 )
    {
      word_19988A -= 80 * v7;
      word_199884 -= 40 * v7;
      v9 = 20 * v7 / 2;
      a1 = word_199882 - v9;
      word_199882 -= v9;
    }
    word_19988C += word_19988C < 0 ? 0x280 : 0;
    word_19988A += word_19988A < 0 ? 0x1E0 : 0;
    word_199886 += word_199886 < 0 ? 0x280 : 0;
    word_199884 += word_199884 < 0 ? 0x1E0 : 0;
    word_199880 += word_199880 < 0 ? 0x280 : 0;
    word_199882 += word_199882 < 0 ? 0x1E0 : 0;
    word_19988C %= 640;
    word_19988A %= 480;
    word_199886 %= 640;
    word_199884 %= 480;
    word_199880 %= 640;
    LOWORD(a1) = word_199882 % 480;
    combatViewX_1998F0 = v3;
    combatViewY_1998F2 = v4;
    word_199882 %= 480;
    SetPageOff_124D41();
    DrawCombatBackground_33543();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
  }
  sub_46CC8(curCombatUnit_1998F8, a1);
  SetupCombatControls_465D0();
  RedrawCombatScreen_2C601(0, a1);
  word_1998F4 = -1;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 33543: using guessed type int DrawCombatBackground_33543(_DWORD);
// 199880: using guessed type int16_t word_199880;
// 199882: using guessed type int16_t word_199882;
// 199884: using guessed type int16_t word_199884;
// 199886: using guessed type int16_t word_199886;
// 19988A: using guessed type int16_t word_19988A;
// 19988C: using guessed type int16_t word_19988C;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F4: using guessed type int16_t word_1998F4;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (00049D09) --------------------------------------------------------
void CenterCombatView_49D09(int a1, int a2)
{
  int16_t v2; // bx
  int v3; // ecx
  int16_t v4; // bx
  int v5; // edx
  int16_t v6; // si
  int v7; // edx
  int v8; // eax

  v2 = a2;
  LOWORD(a2) = combatViewX_1998F0;
  v3 = a1 - 16;
  v4 = v2 - 9;
  if ( (int16_t)(a1 - 16) < 0 )
    v3 = 0;
  if ( (int16_t)v3 > 49 )
    v3 = 49;
  if ( v4 < 0 )
    v4 = 0;
  if ( v4 > 50 )
    v4 = 50;
  v5 = a2 - v3;
  word_19988C -= 160 * v5;
  word_19988A -= 160 * (combatViewY_1998F2 - v4);
  v6 = 80 * v5;
  v7 = 20 * v5;
  word_199886 -= v6;
  word_199880 -= v7;
  word_199884 -= 80 * (combatViewY_1998F2 - v4);
  word_199882 -= 20 * (combatViewY_1998F2 - v4);
  while ( word_19988C < 0 )
    word_19988C += 640;
  while ( word_19988A < 0 )
    word_19988A += 480;
  while ( word_199886 < 0 )
    word_199886 += 640;
  while ( word_199884 < 0 )
    word_199884 += 480;
  while ( word_199880 < 0 )
    word_199880 += 640;
  while ( word_199882 < 0 )
    word_199882 += 480;
  word_19988C %= 640;
  word_19988A %= 480;
  word_199886 %= 640;
  word_199884 %= 480;
  word_199880 %= 640;
  combatViewX_1998F0 = v3;
  combatViewY_1998F2 = v4;
  word_199882 %= 480;
  LOWORD(v7) = word_199882;
  SetupCombatControls_465D0();
  sub_46CC8(curCombatUnit_1998F8, v7);
  RedrawCombatScreen_2C601(0, v7);
}
// 199880: using guessed type int16_t word_199880;
// 199882: using guessed type int16_t word_199882;
// 199884: using guessed type int16_t word_199884;
// 199886: using guessed type int16_t word_199886;
// 19988A: using guessed type int16_t word_19988A;
// 19988C: using guessed type int16_t word_19988C;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (00049ED1) --------------------------------------------------------
int GetCombatUnitSize_49ED1( int a1, _WORD *a2, _WORD *a3)
{
  int64_t v5; // rax
  uint8_t v6; // cl

  a1 = (int16_t)a1;   /* 49EDC test di, di */
  v5 = 0;
  if ( a1 )
  {
    v6 = *(_BYTE *)(combatUnits_192864 + 313 * a1 + 37);
    if ( !v6 )
    {
      LODWORD(v5) = 10;
      goto LABEL_4;
    }
    if ( v6 <= 2u )
    {
      LODWORD(v5) = 20;
      goto LABEL_4;
    }
    if ( v6 <= 5u )
    {
      LODWORD(v5) = 30;
      WORD2(v5) = 30;
    }
  }
  else
  {
    if ( combatColony_199878 == -1 )
    {
LABEL_3:
      LODWORD(v5) = 60;
LABEL_4:
      WORD2(v5) = v5;
      goto LABEL_17;
    }
    switch ( planets_1930D4[colonies_192B18[combatColony_199878].planet].size )
    {
      case 0:
        LODWORD(v5) = 30;
        goto LABEL_4;
      case 1:
        LODWORD(v5) = 40;
        goto LABEL_4;
      case 2:
        goto LABEL_3;
      case 3:
        LODWORD(v5) = 70;
        goto LABEL_4;
      case 4:
        LODWORD(v5) = 80;
        goto LABEL_4;
      default:
        break;
    }
  }
LABEL_17:
  *a2 = v5;
  *a3 = WORD2(v5);
  return v5;
}
// 192864: using guessed type int combatUnits_192864;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199878: using guessed type int16_t combatColony_199878;


//----- (00049F99) --------------------------------------------------------
void sub_49F99(int a1)
{
  int v0; // eax
  char v1; // cl
  char v2; // ch
  int v3; // ebx
  int v4; // edx
  int v5; // esi
  int v6; // eax
  int16_t v7; // cx
  int16_t v8; // dx
  int v9; // edx
  int v10; // eax
  int16_t v11; // [esp+0h] [ebp-54h]
  _BYTE v12[32]; // [esp+4h] [ebp-50h]
  _BYTE v13[32]; // [esp+24h] [ebp-30h] BYREF
  char v14[16]; // [esp+44h] [ebp-10h] BYREF

  v11 = a1;   /* wave 184: spilled by `push eax` after enter */
  v0 = 0;
  v1 = 96;
  v2 = 32;
  do
  {
    v12[(int16_t)v0] = v2;
    v13[(int16_t)v0++] = v1++;
    ++v2;
  }
  while ( (int16_t)v0 < 32 );
  if ( v11 >= 8 )
  {
    v3 = lbxCachePool_193174;
    v4 = v11 + 5;
    strcpy(v14, "monster.lbx");
  }
  else
  {
    strcpy(v14, "cmbtshp.lbx");
    v3 = lbxCachePool_193174;
    v4 = 45 * players_197F98[v11].color + 44;
  }
  v5 = LbxCacheLoad_127C27((int)v14, v4, v3);
  if ( v11 == combatDefender_19988E && v11 <= 8 )
  {
    v6 = combatColony_199878;
    if ( combatColony_199878 > -1 || v11 == 8 )
    {
      if ( v11 == 8 )
      {
        v7 = 2;
        v8 = 2;
      }
      else
      {
        v8 = players_197F98[v11].color;
        v6 = 17 * colonies_192B18[combatColony_199878].planet;
        v7 = *(uint8_t *)((uint8_t*)planets_1930D4 + v6 + 5);
      }
      if ( v7 > 0 )
      {
        v6 = (int)LbxReloadNext_126B42((int)aCombatLbx_2, (int16_t)(v7 + 4 * v8 + 55 - 1), mainPool_192ED4);
        dword_1928A4 = v6;
      }
      ServiceAudioTick_FE8BE(v6, 0, 0, 0);
      if ( v7 > 0 )
      {
        ShiftPaletteRange_1381B5(v5, 96);
        FlicUnpackIfNeeded_12B79D(v5);
        sub_137D86(dword_1928A4, (int)v13, 80, 16);
      }
    }
  }
  if ( combatAttacker_1998AC == v11 )
    v9 = 32;
  else
    v9 = 96;
  ShiftPaletteRange_1381B5(v5, v9);
  v10 = FlicUnpackIfNeeded_12B79D(v5);
  ServiceAudioTick_FE8BE(v10, 0, 0, 0);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 1928A4: using guessed type int dword_1928A4;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199878: using guessed type int16_t combatColony_199878;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;


//----- (0004A12A) --------------------------------------------------------
void sub_4A12A(int a1)
{
  char v0; // dh
  char v1; // dl
  int v2; // eax
  int v3; // eax
  int v4; // ecx
  _DWORD *v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int16_t v11; // cx
  _DWORD *v12; // edx
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int16_t v19; // bx
  int v20; // eax
  int v21; // ecx
  _DWORD *v22; // edx
  int v23; // eax
  int v24; // eax
  int v25; // [esp+0h] [ebp-10Ch]
  _DWORD v26[45]; // [esp+4h] [ebp-108h]
  _BYTE v27[32]; // [esp+B8h] [ebp-54h] BYREF
  _BYTE v28[32]; // [esp+D8h] [ebp-34h] BYREF
  char v29[16]; // [esp+F8h] [ebp-14h] BYREF
  int v30 = 0; // [esp+108h] [ebp-4h]

  v25 = (int16_t)a1;   /* wave 184: spilled by `push eax` after enter */
  LOWORD(v30) = 0;
  v0 = 96;
  v1 = 32;
  do
  {
    v2 = (int16_t)v30;
    v27[(int16_t)v30] = v1;
    v28[v2] = v0++;
    LOWORD(v30) = v30 + 1;
    ++v1;
  }
  while ( (int16_t)v30 < 32 );
  LOWORD(v30) = 0;
  do
  {
    v3 = (int16_t)v30;
    LOWORD(v30) = v30 + 1;
    v26[v3] = 0;
  }
  while ( (int16_t)v30 < 45 );
  if ( (int16_t)v25 >= 8 )
  {
    if ( (_WORD)v25 == 8 )
    {
      LOWORD(v30) = 0;
      v11 = 64;
      do
      {
        v12 = LbxReloadNext_126B42((int)aCmbtfgtrLbx, v11++, mainPool_192ED4);
        v13 = (int16_t)v30;
        LOWORD(v30) = v30 + 1;
        dword_18B2A8[v13 + 512] = (int)v12;
        ServiceAudioTick_FE8BE(v13, 0, 0, 0);
      }
      while ( (int16_t)v30 < 16 );
      if ( combatAttacker_1998AC == 8 )
      {
        LOWORD(v30) = 0;
        do
        {
          v14 = dword_18B2A8[(int16_t)v30 + 512];
          LOWORD(v30) = v30 + 1;
          v15 = sub_137D86(v14, (int)v27, 80, 16);
          ServiceAudioTick_FE8BE(v15, 0, 0, 0);
        }
        while ( (int16_t)v30 < 16 );
      }
      else
      {
        LOWORD(v30) = 0;
        do
        {
          v16 = dword_18B2A8[(int16_t)v30 + 512];
          LOWORD(v30) = v30 + 1;
          v17 = sub_137D86(v16, (int)v28, 80, 16);
          ServiceAudioTick_FE8BE(v17, 0, 0, 0);
        }
        while ( (int16_t)v30 < 16 );
      }
    }
  }
  else
  {
    LOWORD(v30) = 0;
    do
    {
      v4 = (int16_t)v30;
      v5 = LbxReloadNext_126B42((int)aCmbtfgtrLbx, (int16_t)v30, mainPool_192ED4);
      v6 = (int16_t)v25 << 8;
      LOWORD(v30) = v30 + 1;
      *(int *)((char *)&dword_18B2A8[v4] + v6) = (int)v5;
      ServiceAudioTick_FE8BE(v6, 0, 0, 0);
    }
    while ( (int16_t)v30 < 64 );
    if ( (_WORD)v25 == combatAttacker_1998AC )
    {
      LOWORD(v30) = 0;
      do
      {
        v7 = dword_18B2A8[64 * (int16_t)v25 + (int16_t)v30];
        LOWORD(v30) = v30 + 1;
        v8 = sub_137D86(v7, (int)v27, 80, 16);
        ServiceAudioTick_FE8BE(v8, 0, 0, 0);
      }
      while ( (int16_t)v30 < 64 );
    }
    else
    {
      LOWORD(v30) = 0;
      do
      {
        v9 = dword_18B2A8[64 * (int16_t)v25 + (int16_t)v30];
        LOWORD(v30) = v30 + 1;
        v10 = sub_137D86(v9, (int)v28, 80, 16);
        ServiceAudioTick_FE8BE(v10, 0, 0, 0);
      }
      while ( (int16_t)v30 < 64 );
    }
  }
  LOWORD(v30) = 1;
  while ( (int16_t)v30 < numCombatUnits_1998C0 )
  {
    v18 = 313 * (int16_t)v30 + combatUnits_192864;
    if ( *(uint8_t *)(v18 + 32) == (_WORD)v25 )
    {
      if ( *(uint8_t *)(v18 + 312) >= 8u || *(_WORD *)(v18 + 196) == 44 )
      {
        v20 = 313 * (int16_t)v30 + combatUnits_192864;
        strcpy(v29, "monster.lbx");
        if ( *(_WORD *)(v20 + 196) == 44 )
          v19 = 25;
        else
          v19 = *(_WORD *)(v20 + 196);
      }
      else
      {
        strcpy(v29, "cmbtshp.lbx");
        v19 = *(_WORD *)(v18 + 196) + 45 * *(uint8_t *)((uint8_t*)players_197F98 + 3753
            * (g_orion150 && (int16_t)v25 > 8 ? *(int8_t *)(v18 + 312) : (int16_t)v25) + 38);   /* 1.50 04A37D: sub_1E32CD */
      }
      v21 = 313 * (int16_t)v30;
      if ( v26[*(int16_t *)(v21 + combatUnits_192864 + 196)] )
      {
        *(_DWORD *)(v21 + combatUnits_192864 + 198) = v26[*(int16_t *)(v21 + combatUnits_192864 + 196)];
      }
      else if ( GetRemainingBlockSpace_111499(mainPool_192ED4) <= 0x30D40u ) // PORT (wave 25q): asm `cmp eax, offset loc_30D40` = constant 200000
      {
        *(_DWORD *)(v21 + combatUnits_192864 + 198) = 0;
      }
      else
      {
        v22 = LbxReloadNext_126B42((int)v29, v19, mainPool_192ED4);
        v23 = *(int16_t *)(v21 + combatUnits_192864 + 196);
        v26[v23] = v22;
        ServiceAudioTick_FE8BE(v23, 0, 0, 0);
        v24 = v25;
        if ( (_WORD)v25 == combatDefender_19988E )
          v24 = sub_137D86(v26[*(int16_t *)(v21 + combatUnits_192864 + 196)], (int)v28, 32, 32);
        ServiceAudioTick_FE8BE(v24, 0, 0, 0);
        *(_DWORD *)(combatUnits_192864 + 313 * (int16_t)v30 + 198) = v26[*(int16_t *)(combatUnits_192864 + 313 * (int16_t)v30 + 196)];
      }
    }
    LOWORD(v30) = v30 + 1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 18B2A8: using guessed type int dword_18B2A8[960];
// 192864: using guessed type int combatUnits_192864;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004A4E4) --------------------------------------------------------
void sub_4A4E4( int a1)
{
  int16_t i; // di
  int v2; // edx
  uint8_t *v3; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    v2 = 313 * i;
    if ( !*(_BYTE *)(v2 + combatUnits_192864 + 36)
      && *(uint8_t *)(v2 + combatUnits_192864 + 32) == a1
      && !IsCombatUnitPresent_3E563(i)
      && sub_3E57C(i) )
    {
      v3 = (uint8_t *)(v2 + combatUnits_192864);
      if ( ++v3[310] == 3 )
      {
        if ( g_orion150 )   /* 1.50 04A554: sub_1E29A4 */
          curCombatUnit_1998F8 = i;
        sub_39E15(i, 20 * v3[33], 20 * v3[34], 1);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004A575) --------------------------------------------------------
/* di = the caller's edi (sub_47939: v132), read by the loops 1.50 runs here */
int sub_4A575(int di)
{
  int result; // eax
  int16_t i; // dx
  int eax150;

  if ( g_orion150 && word_17D853 == 1 )   /* 1.50 04A577: sub_1E1D52 - pusha, ecx = 0, the loops from 44CD2, back by 1E1D2C */
  {
    sub_44C5E(di);
    sub_44CF1(di);
  }
  sub_4A790();
  eax150 = sub_4CFE7();
  result = combatUnits_192864;
  if ( g_orion150 )   /* 1.50 04A581: sub_1E1BF6 */
  {
    if ( word_17D853 == 0 )
      result = eax150;   /* the jump skips mov eax, dword_18A864 */
    else if ( *(uint8_t *)Hook150_Ecode(0x1E1B04) == 1 )
      return result;
  }
  if ( !Hook150_Byte(result + 36) )
  {
    result = word_199890 / 10;
    if ( !(word_199890 % 10) )
    {
      for ( i = 0; i < 8; ++i )
      {
        result = 11 * i + combatUnits_192864;
        if ( byte_17F80F[28 * *(int16_t *)(result + 82)] == 4 )
        {
          if ( g_orion150 )   /* 1.50 04A5BE: sub_1E316D */
            Hook150_1E316D(i);
          else
            *(_WORD *)(result + 88) = 1;
        }
      }
    }
  }
  return result;
}
// 192864: using guessed type int combatUnits_192864;
// 199890: using guessed type int16_t word_199890;


//----- (0004A5CE) --------------------------------------------------------
void sub_4A5CE(int a1)
{
  int16_t i; // si
  int v1; // eax
  int v2; // eax
  int v3; // ebx
  int16_t v4; // ax
  int v5; // eax
  int16_t v6; // [esp+0h] [ebp-1Ch]
  int v7; // [esp+8h] [ebp-14h] BYREF
  int v8; // [esp+Ch] [ebp-10h]
  int v9; // [esp+10h] [ebp-Ch]
  int v10; // [esp+14h] [ebp-8h] BYREF
  int v11; // [esp+18h] [ebp-4h]

  v6 = (int16_t)a1;   /* wave 183: 4A5D7 push eax = var_1C (player) */
  v7 = 0;
  v10 = 0;
  for ( i = 0; i < numCombatUnits_1998C0; ++i )
  {
    v1 = 313 * i + combatUnits_192864;
    if ( !*(_BYTE *)(v1 + 36) && *(int16_t *)(v1 + 67) > 0
      && (g_orion150 && word_17D853 == 1 || *(uint8_t *)(v1 + 32) == v6)   /* 1.50 04A612: sub_1E1BAC */
      && !Hook150_1E1B65(i) )   /* 1.50 04A623 */
    {
      v9 = 0;
      v11 = 0;
      v8 = 0;
      do
      {
        v2 = 313 * i + combatUnits_192864;
        LOWORD(v2) = *(_WORD *)(v2 + 67);
        v7 = v2;
        sub_39985(i, (int16_t *)&v7, (int16_t *)&v10, (int16_t)v8, 0, 0, 0, 0, 0);
        v9 += v7;
        ++v8;
        v11 += v10;
      }
      while ( (int16_t)v8 < 4 );
      if ( word_1998F6 == 1 && !word_1998E0 )
      {
        if ( !(uint16_t)GetCombatUnitScreenPos_339A7(i, (int)&v7, (int)&v10) )
          CenterCombatView_49D09(
            *(uint8_t *)(313 * i + combatUnits_192864 + 33),
            *(uint8_t *)(313 * i + combatUnits_192864 + 34));
        if ( g_orion150 )   /* 1.50 04A703: sub_1E29A4 */
          curCombatUnit_1998F8 = i;
        sub_A93AA(
          (int16_t)(20 * (*(uint8_t *)(combatUnits_192864 + 313 * i + 33) - combatViewX_1998F0)),
          (int16_t)(20 * (*(uint8_t *)(combatUnits_192864 + 313 * i + 34) - combatViewY_1998F2)),
          i,
          1,
          v9,
          v11);
        sub_A94A1();
      }
      v3 = 313 * i;
      v4 = sub_3897A(i);
      if ( v4 )
      {
        sub_39E15(
          i,
          20 * *(uint8_t *)(v3 + combatUnits_192864 + 33),
          20 * *(uint8_t *)(v3 + combatUnits_192864 + 34),
          v4);
      }
      else
      {
        v5 = *(int16_t *)(v3 + combatUnits_192864 + 67) - 5;
        if ( v5 < 0 )
          LOWORD(v5) = 0;
        *(_WORD *)(combatUnits_192864 + 313 * i + 67) = v5;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F6: using guessed type int16_t word_1998F6;


//----- (0004A790) --------------------------------------------------------
void sub_4A790()
{
  int16_t i; // cx
  int v1; // edx
  int v2; // ebx
  int v3; // ebx
  int16_t j; // si
  int v5; // edx
  int v6; // eax
  int16_t v7; // [esp+0h] [ebp-4h]

  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    v1 = 313 * i;
    if ( *(_BYTE *)(v1 + combatUnits_192864 + 38) && !Hook150_1E1B65(i) && *(int16_t *)(v1 + combatUnits_192864 + 308) > 0 )   /* 1.50 04A7BE */
    {
      v2 = 3;
      if ( CombatUnitHasWorkingSystem_4B0D3(i, 30) )
        v2 = 10;
      v7 = 1;
      v3 = v2 * *(int16_t *)(combatUnits_192864 + 313 * i + 39) / 10;
      while ( v3 > 0 && v7 )
      {
        v7 = 0;
        for ( j = 0; j < 4; ++j )
        {
          v5 = 313 * i + combatUnits_192864;
          v6 = v5 + 2 * j;
          if ( *(_WORD *)(v6 + 41) < *(_WORD *)(v5 + 39) && v3 > 0 )
          {
            v7 = 1;
            --v3;
            ++*(_WORD *)(v6 + 41);
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004A884) --------------------------------------------------------
int sub_4A884( int a1)
{
  _BYTE *v1; // eax
  int v2; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = (_BYTE *)((uint8_t*)colonies_192B18 + 361 * a1);
  v2 = -1;
  if ( v1[350] )
    return 6;
  if ( v1[318] )
    return 7;
  if ( v1[351] )
    return 8;
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (0004A8D3) --------------------------------------------------------
int SetupAntaresCombatPlanet_4A8D3()
{
  int v0; // eax
  int v1; // edi
  int v2; // edx
  int v3; // eax
  int v4; // ebx
  int v5; // edx
  int v6; // ebx
  int v7; // eax
  int v8; // eax
  int v9; // ebx
  int v10; // eax

  MemClear_127776((_BYTE *)combatUnits_192864, 0x139u);
  v0 = combatUnits_192864;
  v1 = combatUnits_192864;
  *(_DWORD *)combatUnits_192864 = *(_DWORD *)aAntares_0;
  *(_DWORD *)(v1 + 4) = *(_DWORD *)&aAntares_0[4];
  *(_WORD *)(v0 + 30) = -1;
  *(_WORD *)(v0 + 173) = -1;
  *(_BYTE *)(v0 + 37) = 5;
  *(_BYTE *)(v0 + 36) = 0;
  *(_BYTE *)(v0 + 32) = 8;
  *(_BYTE *)(v0 + 312) = 8;
  *(_BYTE *)(v0 + 49) = 0;
  *(_BYTE *)(v0 + 75) = 0;
  *(_BYTE *)(v0 + 38) = 0;
  v2 = 0;
  *(_WORD *)(v0 + 39) = 0;
  do
  {
    v3 = combatUnits_192864;
    v4 = 2 * (int16_t)v2++;
    *(_WORD *)(v4 + combatUnits_192864 + 41) = 0;
  }
  while ( (int16_t)v2 < 4 );
  *(_BYTE *)(v3 + 50) = 5;
  *(_BYTE *)(v3 + 51) = 6;
  v5 = 0;
  do
  {
    v6 = combatUnits_192864;
    v7 = (int16_t)v5;
    *(_BYTE *)(combatUnits_192864 + (int16_t)v5++ + 76) = 0;
    *(_BYTE *)(v6 + v7 + 178) = 0;
  }
  while ( (int16_t)v5 < 5 );
  CalcDesignCombatStats_36470(v6);
  v8 = combatUnits_192864;
  *(_WORD *)(combatUnits_192864 + 254) = 0;
  v9 = lbxCachePool_193174;
  *(_WORD *)(v8 + 308) = 0;
  v10 = LbxCacheLoad_127C27((int)aCmbtplntLbx, 62, v9);
  FlicUnpackIfNeeded_12B79D(v10);
  ApplyPaletteChanges_131F7B();
  dword_19285C = (int)LbxReloadNext_126B42((int)aCmbtplntLbx, 60, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19285C, 0, 0, 0);
  dword_19288C = (int)LbxReloadNext_126B42((int)aCmbtplntLbx, 61, mainPool_192ED4);
  return ServiceAudioTick_FE8BE(dword_19288C, 0, 0, 0);
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 19285C: using guessed type int dword_19285C;
// 192864: using guessed type int combatUnits_192864;
// 19288C: using guessed type int dword_19288C;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (0004A9E9) --------------------------------------------------------
void sub_4A9E9( int a1, int a2)
{
  int16_t v2; // ax
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 <= -1 )
  {
    v3 = combatUnits_192864;
    *(_BYTE *)(combatUnits_192864 + 32) = 8;
    *(_BYTE *)(v3 + 312) = 8;
    *(_WORD *)(v3 + 30) = -1;
    *(_BYTE *)(v3 + 36) = 5;
  }
  else
  {
    sub_4AA36(a1, 1);
    v2 = sub_4A884(combatColony_199878);
    if ( v2 != -1 )
    {
      sub_4BBD5(v2, a2);
      ++numCombatUnits_1998C0;
    }
  }
}
// 192864: using guessed type int combatUnits_192864;
// 199878: using guessed type int16_t combatColony_199878;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004AA36) --------------------------------------------------------
void sub_4AA36( int a1, int a2)
{
  int v2; // edx
  char *v3; // eax
  char *v4; // edx
  int v5; // eax
  int16_t v6; // bx
  int v7; // eax
  int v8; // edx
  int v9; // edx
  char v10; // al
  int v11; // eax
  int v12; // edx
  int v13; // eax
  int v14; // ebx
  int v15; // eax
  int v16; // edx
  int v17; // edx
  int16_t v18; // si
  int16_t v19; // ax
  int16_t v20; // di
  int16_t v21; // ax
  char v22; // dl
  int v23; // eax
  int16_t v24; // ax
  int16_t v25; // di
  int16_t v26; // ax
  int v27; // edx
  int v28; // eax
  int v29; // eax
  int v30; // edx
  char *v31; // eax
  int v32; // eax
  int16_t v33; // bx
  char v34; // dl
  int v35; // edi
  int v36; // eax
  int v37; // edx
  int16_t v38; // ax
  int16_t v39; // di
  int16_t v40; // ax
  int v41; // eax
  char v42; // bl
  int v43; // eax
  int v44; // edx
  int v45; // eax
  int v46; // eax
  int v47; // eax
  int16_t v50; // [esp+8h] [ebp-14h]
  char v51; // [esp+Ch] [ebp-10h]
  int16_t v52; // [esp+10h] [ebp-Ch]
  int16_t v53; // [esp+10h] [ebp-Ch]
  int16_t v54; // [esp+10h] [ebp-Ch]
  int16_t v55; // [esp+10h] [ebp-Ch]
  int16_t v56; // [esp+14h] [ebp-8h]
  int16_t v57; // [esp+18h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 361 * a1;
  /* vlna 89: asm `movsx edx, ax / imul edx, 169h / mov eax, dword_18AB18 /
     movsx eax, word ptr [edx+eax+2] / call GetPlanetNameRaw_77B42` - argument i navratovou
     hodnotu IDA zahodila, v3 bylo neinicializovane */
  v3 = GetPlanetNameRaw_77B42(*(int16_t *)((uint8_t*)colonies_192B18 + v2 + 2));
  strcpy((char *)combatUnits_192864, v3);
  v4 = (char *)((uint8_t*)colonies_192B18 + v2);
  v51 = *v4;
  v5 = combatUnits_192864;
  *(_WORD *)(combatUnits_192864 + 30) = -1;
  *(_BYTE *)(v5 + 49) = 0;
  *(_WORD *)(v5 + 173) = -1;
  *(_BYTE *)(v5 + 75) = 0;
  *(_BYTE *)(v5 + 32) = v51;
  *(_BYTE *)(v5 + 312) = v51;
  v6 = 0;
  if ( v4[338] )
  {
    v6 = 5;
    *(_BYTE *)(v5 + 38) = 28;
  }
  else if ( v4[333] )
  {
    v6 = 20;
    *(_BYTE *)(v5 + 38) = 23;
  }
  else if ( v4[334] )
  {
    v6 = 10;
    *(_BYTE *)(v5 + 38) = 24;
  }
  else
  {
    *(_BYTE *)(v5 + 38) = 0;
  }
  *(_WORD *)(combatUnits_192864 + 39) = v6;
  v7 = 0;
  do
  {
    v8 = (int16_t)v7++;
    *(_WORD *)(combatUnits_192864 + 2 * v8 + 41) = v6;
  }
  while ( (int16_t)v7 < 4 );
  *(_WORD *)(combatUnits_192864 + 41) += *(int16_t *)((char *)&word_17F6C1 + 59 * (int16_t)GetBestShield_5679E(combatDefender_19988E));
  v9 = 361 * a1;
  *(_BYTE *)(combatUnits_192864 + 50) = GetBestComputer_5680D(*(char *)(v9 + (uint8_t*)colonies_192B18));
  v10 = GetBestArmor_5685F(*(char *)(v9 + (uint8_t*)colonies_192B18));
  LOBYTE(v9) = v10;
  v11 = combatUnits_192864;
  *(_BYTE *)(combatUnits_192864 + 37) = 5;
  *(_BYTE *)(v11 + 36) = 0;
  *(_BYTE *)(v11 + 51) = v9;
  v12 = 0;
  do
  {
    v13 = combatUnits_192864;
    v14 = (int16_t)v12;
    *(_BYTE *)((int16_t)v12++ + combatUnits_192864 + 76) = 0;
    *(_BYTE *)(v14 + v13 + 178) = 0;
  }
  while ( (int16_t)v12 < 5 );
  v15 = 0;
  do
  {
    v16 = 11 * (int16_t)v15++;
    *(_WORD *)(v16 + combatUnits_192864 + 82) = 0;
  }
  while ( (int16_t)v15 < 8 );
  v17 = 361 * a1;
  v18 = 0;
  if ( *(_BYTE *)(v17 + (uint8_t*)colonies_192B18 + 337) )
  {
    v19 = Hook150_1E3D80(*(char *)(v17 + (uint8_t*)colonies_192B18));   /* 1.50 04ABCF; wave 182: result was dropped */
    v20 = v19;
    v21 = CountKnownTechPrereqs_6D048(combatDefender_19988E, word_17F80D[14 * v19]);   /* wave 182: result was dropped */
    v52 = 2;
    if ( v21 >= (uint8_t)byte_17FD41 )
      v52 = 10;
    if ( v21 >= (uint8_t)byte_17FD50 )
      LOBYTE(v52) = v52 | 0x10;
    if ( v21 >= (uint8_t)byte_17FD6E )
      LOBYTE(v52) = v52 | 0x40;
    if ( v21 >= (uint8_t)byte_17FD5F )
      LOBYTE(v52) = v52 | 0x20;
    v53 = g_orion150 ? Hook150_1EDD23(v21, v20, 0) : word_17F81D[14 * v20] & v52;   /* 1.50 04AC39: sub_1E3C37 */
    v22 = Hook150_CodeDw(0x4AC67, 225) / CalcWeaponDamage_6EE8E(combatDefender_19988E, v20, 1, g_orion150 ? 16 : 1, 1u, v53);   /* 1.50 04AC5A, 4AC58: sub_1E3CB3 */
    v23 = combatUnits_192864;
    *(_BYTE *)(combatUnits_192864 + 85) = 15;
    *(_WORD *)(v23 + 88) = -1;
    *(_BYTE *)(v23 + 90) = 1;
    *(_BYTE *)(v23 + 92) = 0;
    *(_WORD *)(v23 + 82) = v20;
    *(_BYTE *)(v23 + 84) = v22;
    *(_BYTE *)(v23 + 91) = v22;
    *(_WORD *)(v23 + 86) = v53;
    v24 = sub_56A78((int8_t)colonies_192B18[a1].owner);   /* wave 182: result was dropped */
    v25 = v24;
    v54 = 4;
    v26 = CountKnownTechPrereqs_6D048(combatDefender_19988E, word_17F80D[14 * v24]);   /* wave 182: result was dropped */
    if ( v26 >= (uint8_t)byte_17FD50 )
      v54 = 20;
    if ( v26 >= (uint8_t)byte_17FD6E )
      LOBYTE(v54) = v54 | 0x40;
    v55 = g_orion150 ? Hook150_1EDD23(v26, v25, 2) : word_17F81D[14 * v25] & v54;   /* 1.50 04ACFF: sub_1E3C4D */
    v27 = Hook150_CodeDw(0x4AD2D, 75) / CalcWeaponDamage_6EE8E(combatDefender_19988E, v25, 1, g_orion150 ? 16 : 1, 1u, v55);   /* 1.50 04AD20, 4AD1E: sub_1E3CB3 */
    v28 = combatUnits_192864 + 11;
    *(_BYTE *)(combatUnits_192864 + 96) = 15;
    *(_WORD *)(v28 + 88) = -1;
    *(_BYTE *)(v28 + 90) = 1;
    *(_BYTE *)(v28 + 92) = 0;
    *(_WORD *)(v28 + 82) = v25;
    *(_BYTE *)(v28 + 84) = v27;
    *(_BYTE *)(v28 + 91) = v27;
    v18 = 2;
    *(_WORD *)(v28 + 86) = v55;
  }
  if ( colonies_192B18[a1].buildings[42] )
  {
    v29 = 11 * v18;
    v30 = combatUnits_192864;
    *(_WORD *)(combatUnits_192864 + v29 + 82) = 38;
    *(_BYTE *)(v30 + v29 + 84) = 1;
    *(_BYTE *)(v30 + v29 + 85) = 15;
    *(_WORD *)(v30 + v29 + 86) = 0;
    *(_WORD *)(v30 + v29 + 88) = -1;
    *(_BYTE *)(v30 + v29 + 90) = 1;
    *(_BYTE *)(v30 + v29 + 92) = 0;
    ++v18;
    *(_BYTE *)(v30 + v29 + 91) = 1;
  }
  v31 = (char *)((uint8_t*)colonies_192B18 + 361 * a1);
  if ( v31[357] )
  {
    v32 = (uint8_t*)players_197F98 + 3753 * *v31;
    v33 = 31;
    v34 = 5;
    if ( *(_BYTE *)(v32 + 362) == 3 )
    {
      v33 = 29;
      v34 = 2;
    }
    else if ( *(_BYTE *)(v32 + 310) == 3 )
    {
      v33 = 30;
      v34 = 3;
    }
    v35 = 0;
    do
    {
      v36 = combatUnits_192864 + 11 * v18;
      *(_BYTE *)(v36 + 85) = 15;
      *(_WORD *)(v36 + 86) = 0;
      *(_BYTE *)(v36 + 92) = 0;
      *(_WORD *)(v36 + 88) = 1;
      *(_BYTE *)(v36 + 90) = 1;
      ++v35;
      *(_WORD *)(v36 + 82) = v33;
      *(_BYTE *)(v36 + 84) = v34;
      ++v18;
      *(_BYTE *)(v36 + 91) = v34;
    }
    while ( (int16_t)v35 < 2 );
  }
  v37 = 361 * a1;
  if ( *(_BYTE *)(v37 + (uint8_t*)colonies_192B18 + 336) )
  {
    v38 = sub_56BFA(*(char *)(v37 + (uint8_t*)colonies_192B18));   /* wave 182: result was dropped */
    v39 = v38;
    v57 = 0;
    v40 = CountKnownTechPrereqs_6D048(combatDefender_19988E, word_17F80D[14 * v38]);   /* wave 182: result was dropped */
    if ( v40 >= (uint8_t)byte_17FDC8 )
      v57 = 4096;
    if ( v40 >= (uint8_t)byte_17FDB9 )
      HIBYTE(v57) |= 8u;
    if ( g_orion150 )   /* 1.50 04AEC7: sub_1E3C1D */
      v57 = Hook150_1EDD23(v40, v39, 3);
    v41 = 300 / CalcWeaponDamage_6EE8E(combatDefender_19988E, v39, 1, 16, 5u, g_orion150 ? v57 & ~0x400 : v57);
    v42 = v41;
    if ( (int16_t)v41 > 10 )
    {
      v56 = 2;
      v42 = (int16_t)v41 / 2;
    }
    else
    {
      v56 = 1;
    }
    HIBYTE(v57) |= 4u;
    v50 = 0;
    while ( v50 < v56 )
    {
      v43 = combatUnits_192864 + 11 * v18;
      *(_WORD *)(v43 + 86) = v57;
      *(_BYTE *)(v43 + 85) = 15;
      *(_BYTE *)(v43 + 92) = 0;
      *(_WORD *)(v43 + 82) = v39;
      *(_BYTE *)(v43 + 84) = v42;
      if ( byte_17F80F[28 * v39] == 1 )
        *(_WORD *)(v43 + 88) = 125;
      else
        *(_WORD *)(v43 + 88) = 0;
      v44 = 11 * v18;
      v45 = combatUnits_192864;
      ++v50;
      *(_BYTE *)(v44 + combatUnits_192864 + 90) = 1;
      ++v18;
      *(_BYTE *)(v44 + v45 + 91) = v42;
    }
  }
  if ( v18 > 0 )
  {
    if ( g_orion150 )   /* 1.50 04AF7E, 04AF95: sub_1E4717, sub_1E1F52 */
      Hook150_1E4717(a1);
    if ( players_197F98[combatDefender_19988E].techs[26] == 3 )
      SetBit_127712(combatUnits_192864 + 76, 5u);
  }
  v46 = combatUnits_192864;
  *(_WORD *)(combatUnits_192864 + 170) = 0;
  *(_BYTE *)(v46 + 172) = 1;
  if ( g_orion150 && *Hook150_Eseg(0x23F0D1) && Hook150_1E2CF9(*(int8_t *)(v46 + 32)) )   /* 1.50 04AFBF: sub_1E2D5C */
    ++*(_BYTE *)(v46 + 172);
  *(_WORD *)(v46 + 173) = -1;
  *(_BYTE *)(v46 + 175) = 0;
  *(_WORD *)(v46 + 192) = 0;
  *(_WORD *)(v46 + 59) = 0;
  CalcDesignCombatStats_36470(v46);
  v47 = combatUnits_192864;
  *(_WORD *)(combatUnits_192864 + 254) = 0;
  *(_WORD *)(v47 + 308) = 0;
  if ( a2 )
    LoadCombatPlanetPicture_4B01A(a1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x49A3B je epilog funkce */
}
// 17F6C1: using guessed type int16_t word_17F6C1;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17F81D: using guessed type int16_t word_17F81D[];
// 17FD41: using guessed type char byte_17FD41;
// 17FD50: using guessed type char byte_17FD50;
// 17FD5F: using guessed type char byte_17FD5F;
// 17FD6E: using guessed type char byte_17FD6E;
// 17FDB9: using guessed type char byte_17FDB9;
// 17FDC8: using guessed type char byte_17FDC8;
// 192864: using guessed type int combatUnits_192864;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19988E: using guessed type int16_t combatDefender_19988E;


//----- (0004B01A) --------------------------------------------------------
int LoadCombatPlanetPicture_4B01A( int a1)
{
  int v1; // ecx
  int16_t v2; // si
  int v3; // eax
  int v4; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 17 * colonies_192B18[a1].planet;
  v2 = 6 * *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 8) + *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 5);
  v3 = LbxCacheLoad_127C27((int)aCmbtplntLbx, 6 * *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 8) + 5, lbxCachePool_193174);
  v4 = FlicUnpackIfNeeded_12B79D(v3);
  ServiceAudioTick_FE8BE(v4, 0, 0, 0);
  dword_19285C = (int)LbxReloadNext_126B42((int)aCmbtplntLbx, v2, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19285C, 0, 0, 0);
  if ( *(_BYTE *)(v1 + (uint8_t*)planets_1930D4 + 5) )
  {
    dword_19288C = (int)LbxReloadNext_126B42(
                          (int)aCmbtplntLbx,
                          (int16_t)(6 * *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 8)),
                          mainPool_192ED4);
    return ServiceAudioTick_FE8BE(dword_19288C, 0, 0, 0);
  }
  else
  {
    result = dword_19285C;
    dword_19288C = dword_19285C;
  }
  return result;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 19285C: using guessed type int dword_19285C;
// 19288C: using guessed type int dword_19288C;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (0004B0D3) --------------------------------------------------------
bool CombatUnitHasWorkingSystem_4B0D3( int a1, int a2)
{
  int v2; // esi
  int v3; // ecx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 313 * a1;
  v3 = 0;
  if ( (uint16_t)GetBit_1276F0(v2 + combatUnits_192864 + 76, a2) == 1 )
    return (uint16_t)GetBit_1276F0(v2 + combatUnits_192864 + 178, a2) == 0;
  return v3;
}
// 192864: using guessed type int combatUnits_192864;


//----- (0004B11E) --------------------------------------------------------
char sub_4B11E( int a1, int a2, int a3)
{
  int16_t v3; // di
  int16_t i; // si
  int16_t v5; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = a1;
  if ( a1 < 8 )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      LOBYTE(a1) = (uint8_t*)players_197F98;
      if ( players_197F98[i].objective != 100 && i != v3 )
      {
        v5 = Random_1247A0(0xAu);
        LOBYTE(a1) = AddRelationEventOrSend_F975C(-v5, v3, i, 6, a2, a3);
      }
    }
  }
  return a1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0004B184) --------------------------------------------------------
void sub_4B184( int a1, int a2, int a3)
{
  int v3; // edi
  int16_t v4; // si
  int16_t i; // bx
  uint8_t *v6; // eax
  int v7; // eax
  uint16_t v8; // dx
  int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // ecx
  int v13; // eax
  uint8_t v14; // cl
  int v15; // eax
  int v16; // edx
  int v17; // eax
  int v18; // ecx
  int v19; // eax
  int v20; // eax
  int v21; // edx
  int v22; // eax
  int v23; // ecx
  int v24; // edx
  int v25; // eax
  int v26; // eax
  int v27; // eax
  int v28; // eax
  int v29; // eax
  int v30; // eax
  int v31; // ecx
  int v32; // eax
  int v33; // edx
  int v34; // edx
  int16_t v35; // bx
  int v36; // edx
  int v37; // eax
  int v38; // eax
  int v39; // eax
  int16_t n; // bx
  _BYTE *v41; // eax
  int v42; // eax
  int v43; // eax
  int v44; // eax
  int v45; // eax
  int v46; // edx
  int v47; // eax
  int16_t v48; // si
  int16_t ii; // dx
  int16_t v50; // ax
  _WORD v53[8]; // [esp+8h] [ebp-54h]
  int v54; // [esp+18h] [ebp-44h]
  int v55; // [esp+1Ch] [ebp-40h]
  int v56; // [esp+20h] [ebp-3Ch]
  int v57; // [esp+24h] [ebp-38h]
  int v58; // [esp+28h] [ebp-34h]
  int v59; // [esp+2Ch] [ebp-30h]
  int v60; // [esp+30h] [ebp-2Ch]
  int v61; // [esp+34h] [ebp-28h]
  int v62; // [esp+38h] [ebp-24h]
  int v63; // [esp+3Ch] [ebp-20h]
  int v64; // [esp+40h] [ebp-1Ch]
  int k; // [esp+44h] [ebp-18h]
  int m; // [esp+48h] [ebp-14h]
  int v67; // [esp+4Ch] [ebp-10h]
  int j; // [esp+50h] [ebp-Ch]
  int v69; // [esp+54h] [ebp-8h]
  int v70; // [esp+58h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_5C (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v64 = 0;
  v55 = 0;
  v3 = 0;
  v54 = 0;
  v63 = 0;
  if ( a3 >= 0 )
  {
    if ( a3 == 666 )
      v4 = -1;
    else
      v4 = combatAttacker_1998AC;
  }
  else
  {
    v4 = combatDefender_19988E;
  }
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    sub_4C9F6(i);
    v6 = (uint8_t *)(313 * i + combatUnits_192864);
    if ( (g_orion150 ? v6[31] != 0xFF : v6[49])   /* 1.50 4B1EB: byte +1Fh != FFh */
      || v6[36] != 5 && (g_orion150 ? Hook150_1E193B(v6[32], v4) : v6[32] == combatDefender_19988E) )   /* 1.50 04B1FB */
    {
      v9 = combatUnits_192864 + 313 * i;
      if ( (*(_BYTE *)(v9 + 36) != 5 || *(_BYTE *)(v9 + 75) == 2)
        && ((v10 = 313 * i, !*(_BYTE *)(v10 + combatUnits_192864 + 176)) || *(uint8_t *)(v10 + combatUnits_192864 + 32) == v4)
        && ((v11 = 313 * i + combatUnits_192864, *(_BYTE *)(v11 + 32) < 8u)
         || (g_orion150 ? Hook150_1E3285(v11) : *(_BYTE *)(v11 + 32) == *(_BYTE *)(v11 + 312))) )   /* 1.50 04B2CC */
      {
        if ( CombatUnitHasWorkingSystem_4B0D3(i, 3)
          || (v18 = 313 * i, (int16_t)sub_35E0C(*(uint8_t *)(v18 + combatUnits_192864 + 32)) > 0)
          || *(_BYTE *)(v18 + combatUnits_192864 + 32) < 8u
          && ((v19 = 3753 * *(uint8_t *)(v18 + combatUnits_192864 + 32) + (uint8_t*)players_197F98, *(_BYTE *)(v19 + 283) == 3)
           || *(_BYTE *)(v19 + 2224)) )
        {
          v67 = 0;
          sub_35C3A(combatUnits_192864 + 313 * i);
          do
          {
            v59 = 313 * i;
            v20 = v59 + combatUnits_192864;
            v21 = (int16_t)v67++;
            *(_BYTE *)(v21 + v59 + combatUnits_192864 + 178) = 0;
          }
          while ( (int16_t)v67 < 5 );
          *(_WORD *)(v20 + 192) = 0;
          v22 = *(int16_t *)(v20 + 30);
          if ( g_orion150 ? v22 > -1 : v22 != -1 )   /* 1.50 4B48B: jle */
            *(_WORD *)(v59 + combatUnits_192864 + 194) = CalcShipArmorPoints_58425(v22);
        }
        sub_4B9E1(i);
      }
      else
      {
        v13 = 313 * i;
        v12 = v13 + combatUnits_192864;
        LOWORD(v13) = *(uint8_t *)(v13 + combatUnits_192864 + 32);
        *(_BYTE *)(v12 + 36) = 5;
        if ( (_WORD)v13 == combatAttacker_1998AC )
        {
          v14 = *(_BYTE *)(v12 + 37);
          LOWORD(v13) = v14;
          v63 += v13 + 1;
          v55 += 1 << (v14 + 1);
        }
        else
        {
          LOWORD(v13) = *(uint8_t *)(v12 + 37);
          v3 += v13 + 1;
          v54 += 1 << (*(_BYTE *)(v12 + 37) + 1);
        }
        v15 = 313 * i + combatUnits_192864;
        if ( g_orion150 ? *(int16_t *)(v15 + 30) > -1 : *(int16_t *)(v15 + 30) != -1 )   /* 1.50 4B343: jle */
        {
          v16 = *(int16_t *)(v15 + 173);
          v58 = v16;
          if ( v16 > -1 )
          {
            if ( (int8_t)leaderTable_1930DC[v16].eta <= 0 )
            {
              if ( players_197F98[*(uint8_t *)(v15 + 32)].techs[179] == 3 )
              {
                v53[(int16_t)v64] = *(_WORD *)(v15 + 173);
                v17 = 129 * *(int16_t *)(v15 + 30);
                ++v64;
                *(_WORD *)(((uint8_t*)ships_197F9C) + v17 + 116) = -1;
              }
              else
              {
                DetachLeader_941C6(v58, v3);
              }
            }
            else
            {
              UnassignLeader_944A3(v58, v3);
            }
          }
        }
      }
    }
    else
    {
      if ( a1 == numStars_19999A )
        continue;
      v56 = 361 * combatColony_199878;
      v7 = v56 + (uint8_t*)colonies_192B18;
      if ( *(_BYTE *)(v56 + (uint8_t*)colonies_192B18 + 350) )
      {
        v8 = 40;
LABEL_13:
        Hook150_1E1971(combatColony_199878, v8, v3);   /* 1.50 04B241 */
        continue;
      }
      if ( *(_BYTE *)(v7 + 318) )
      {
        v8 = 8;
        goto LABEL_13;
      }
      if ( *(_BYTE *)(v7 + 351) )
      {
        v8 = 41;
        goto LABEL_13;
      }
    }
  }
  if ( combatAttacker_1998AC < 8 )
  {
    if ( word_1998E2 )
      sub_4B11E(combatAttacker_1998AC, a1, a2);
    if ( combatDefender_19988E < 8 )
    {
      v60 = combatAttacker_1998AC;
      v23 = 3753 * combatDefender_19988E;
      v24 = (uint8_t*)players_197F98;
      v25 = 2 * combatDefender_19988E + (uint8_t*)players_197F98 + 3753 * combatAttacker_1998AC;
      *(_WORD *)(v25 + 1775) += v55;
      *(_WORD *)(2 * v60 + v24 + v23 + 1775) += v54;
      if ( (int16_t)v3 <= 0 )
        v3 = 1;
      if ( a2 > 0 && byte_19B57C )
        AddRelationEventOrSend_F975C(-10000, combatAttacker_1998AC, combatDefender_19988E, 10, a1, a2);
      if ( byte_19B57C )
        AddRelationEventOrSend_F975C(-15 * v3, combatAttacker_1998AC, combatDefender_19988E, 11, a1, 0);
    }
  }
  for ( j = 1; (int16_t)j < numCombatUnits_1998C0; ++j )
  {
    v26 = 313 * (int16_t)j + combatUnits_192864;
    if ( !*(_BYTE *)(v26 + 36) || *(_BYTE *)(v26 + 75) == 2 )
    {
      v27 = combatUnits_192864 + 313 * (int16_t)j;
      if ( *(int16_t *)(v27 + 173) != -1 && *(uint8_t *)(v27 + 32) == v4 && *(int16_t *)(v27 + 30) != -1 )
      {
        if ( v4 == combatAttacker_1998AC )
          v28 = (int16_t)v3;
        else
          v28 = (int16_t)v63;
        v29 = v28 / 2;
        if ( (int16_t)v29 < 1 )
          LOWORD(v29) = 1;
        sub_97C64(v4, *(_WORD *)(combatUnits_192864 + 313 * (int16_t)j + 173), v29);
      }
    }
  }
  if ( (_WORD)v64 )
  {
    for ( k = 0; (int16_t)k < (int16_t)v64; ++k )
    {
      v70 = 0;
      v69 = 0;
      for ( m = 1; (int16_t)m < numCombatUnits_1998C0 && !(_WORD)v70; ++m )
      {
        v30 = combatUnits_192864 + 313 * (int16_t)m;
        if ( *(_BYTE *)(v30 + 36) != 5 || *(_BYTE *)(v30 + 75) == 2 )
        {
          v31 = 313 * (int16_t)m + combatUnits_192864;
          v61 = *(int16_t *)(v31 + 30);
          if ( g_orion150 ? v61 > -1 : v61 != -1 )   /* 1.50 4B6C7: jle */
          {
            v32 = (int16_t)k;
            v33 = 59 * (int16_t)v53[v32];
            v62 = leaders_1930DC;
            if ( *(char *)(leaders_1930DC + v33 + 58) == *(uint8_t *)(v31 + 32) )
            {
              v34 = ((uint8_t*)ships_197F9C) + 129 * v61;
              v57 = ((uint8_t*)ships_197F9C);
              if ( *(int16_t *)(v34 + 116) == -1 )
              {
                v35 = v53[(int16_t)k];
                *(_WORD *)(v34 + 116) = v35;
                v36 = v62 + 59 * v35;
                *(_WORD *)(v31 + 173) = v35;
                *(_WORD *)(v57 + 129 * *(int16_t *)(v36 + 53) + 116) = -1;
                v37 = 59 * (int16_t)v53[v32];
                LOWORD(v36) = *(_WORD *)(v31 + 30);
                v70 = 1;
                *(_WORD *)(v62 + v37 + 53) = v36;
              }
              v69 = 1;
            }
          }
        }
      }
      if ( ((_WORD)v70 || (_WORD)v69) && leaderTable_1930DC[(int16_t)v53[(int16_t)k]].playerIndex == v4 )
      {
        if ( v4 == combatAttacker_1998AC )
          v38 = (int16_t)v3;
        else
          v38 = (int16_t)v63;
        v39 = v38 / 2;
        if ( (int16_t)v39 < 1 )
          LOWORD(v39) = 1;
        sub_97C64(v4, v53[(int16_t)k], v39);
      }
      if ( !(_WORD)v70 )
      {
        if ( (_WORD)v69 == 1 )
          UnassignLeader_944A3(v53[(int16_t)k], v3);
        else
          DetachLeader_941C6(v53[(int16_t)k], v3);
      }
    }
  }
  for ( n = 1; n < numCombatUnits_1998C0; ++n )
  {
    if ( a1 == numStars_19999A && (v41 = (_BYTE *)(combatUnits_192864 + 313 * n), v41[g_orion150 ? 312 : 32] == 8)   /* 1.50 04B837: sub_1E15D4 */
      && v41[36] == 5 && v41[49] )
    {
      sub_646F9((uint8_t)v41[37]);
    }
    else
    {
      v42 = combatUnits_192864 + 313 * n;
      if ( *(_BYTE *)(v42 + 36) != 5
        || (g_orion150 ? *(int16_t *)(v42 + 30) <= -1 : *(int16_t *)(v42 + 30) == -1)   /* 1.50 4B875: jle */
        || *(_BYTE *)(v42 + 75) == 2 )
      {
        v44 = combatUnits_192864 + 313 * n;
        if ( *(uint8_t *)(v44 + 32) == v4
          && (g_orion150 ? *(int16_t *)(v44 + 30) > -1 : *(int16_t *)(v44 + 30) != -1) )   /* 1.50 4B8F8: jle */
        {
          if ( v4 == combatAttacker_1998AC )
            v45 = (int16_t)v3;
          else
            v45 = (int16_t)v63;
          v46 = v45 / 2;
          if ( (int16_t)(v45 / 2) < 1 )
            LOWORD(v46) = 1;
          v60 = 313 * n;
          v60 = 129 * *(int16_t *)(v60 + combatUnits_192864 + 30);
          *(_WORD *)(v60 + ((uint8_t*)ships_197F9C) + 114) += v46;
        }
      }
      else
      {
        if ( *(_BYTE *)(v42 + (g_orion150 ? 312 : 32)) == 8 )   /* 1.50 04B87D: sub_1E15E6 */
          sub_6474B(*(uint8_t *)(v42 + 37));
        v43 = ships_197F9C[*(int16_t *)(313 * n + combatUnits_192864 + 30)].officer;
        if ( v43 > -1 )
          UnassignLeader_944A3(v43, v3);
        DestroyShip_A163A(*(_WORD *)(313 * n + combatUnits_192864 + 30), v3);
      }
    }
  }
  if ( combatColony_199878 != -1 )
  {
    v47 = (uint8_t*)colonies_192B18 + 361 * combatColony_199878;
    if ( !*(_BYTE *)(v47 + 6) && !*(_BYTE *)(v47 + 10) )
    {
      v48 = 0;
      for ( ii = 0; ii < 49 && !v48; ++ii )
      {
        v50 = *(uint8_t *)(361 * combatColony_199878 + (uint8_t*)colonies_192B18 + ii + 310);
        v48 = v50;
      }
      if ( !v48 )
        DestroyColony_DCDAC((char *)((uint8_t*)colonies_192B18 + 361 * combatColony_199878), 1);
    }
  }
}
// 192864: using guessed type int combatUnits_192864;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199878: using guessed type int16_t combatColony_199878;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998E2: using guessed type int16_t word_1998E2;
// 19999A: using guessed type int16_t numStars_19999A;
// 19B57C: using guessed type char byte_19B57C;


//----- (0004B9E1) --------------------------------------------------------
void sub_4B9E1( int a1)
{
  int16_t v2; // si
  int v3; // edi
  int v4; // eax
  int16_t v5; // ax
  int v6; // eax
  int v7; // ebx
  char v8; // dl
  int v9; // ebx
  int v10; // eax
  char v11; // dl
  int v12; // edi
  int16_t v13; // ax
  int v14; // ebx
  int v15; // eax
  int v16; // eax
  int v17; // [esp+8h] [ebp-10h]
  int v18; // [esp+10h] [ebp-8h]
  int v19; // [esp+14h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = *(_WORD *)(313 * a1 + combatUnits_192864 + 30);
  if ( g_orion150 ? v2 > -1 : v2 != -1 )   /* 1.50 4BA05: jle */
  {
    if ( g_orion150 && !*(_BYTE *)(((uint8_t*)ships_197F9C) + 129 * v2 + 0x60) )   /* 1.50 04BA0E: sub_1E2B6E */
    {
      v4 = 313 * a1 + combatUnits_192864;
      *(_WORD *)(v4 + 256) = *(_WORD *)(v4 + 202);
    }
    else
    {
      while ( 1 )
      {
        v3 = 313 * a1;
        v4 = v3 + combatUnits_192864;
        if ( *(int16_t *)(v3 + combatUnits_192864 + 59) >= 1 )
          break;
        ++*(_WORD *)(v4 + 256);
        v5 = GetCombatUnitSpeed_4528F(a1);   /* wave 184: 4BA2B result */
        *(_WORD *)(v3 + combatUnits_192864 + 59) = v5;
      }
      if ( *(_WORD *)(v4 + 256) > *(_WORD *)(v4 + 202) )
        *(_WORD *)(v4 + 256) = *(_WORD *)(v4 + 202);
    }
    ships_197F9C[v2].owner = *(_BYTE *)(313 * a1 + combatUnits_192864 + 32);
    v6 = 0;
    do
    {
      v7 = 129 * v2 + ((uint8_t*)ships_197F9C) + 8 * (int16_t)v6;
      v8 = *(_BYTE *)(313 * a1 + combatUnits_192864 + 11 * (int16_t)v6++ + 84);
      *(_BYTE *)(v7 + 31) = v8;
    }
    while ( (int16_t)v6 < 8 );
    v19 = 0;
    do
    {
      v17 = 313 * a1;
      v9 = v17 + combatUnits_192864;
      v18 = 129 * v2;
      v10 = v18 + ((uint8_t*)ships_197F9C);
      v11 = *(_BYTE *)((int16_t)v19 + v17 + combatUnits_192864 + 178);
      v12 = v18 + ((uint8_t*)ships_197F9C) + (int16_t)v19++;
      *(_BYTE *)(v12 + 118) = v11;
    }
    while ( (int16_t)v19 < 5 );
    *(_WORD *)(v10 + 125) = *(_WORD *)(v9 + 192);
    v13 = CalcShipArmorPoints_58425(v2) - *(_WORD *)(v9 + 194);
    v14 = v18 + ((uint8_t*)ships_197F9C);
    *(_WORD *)(v14 + 123) = v13;
    if ( g_orion150 )   /* 1.50 04BB4B: sub_1E1DE9 - sub_1E8CC7(ship, leader) instead of the bytes +70h..+6Fh */
    {
      Hook150_1E1DE9(a1, v2);
      return;
    }
    v15 = v17 + combatUnits_192864;
    *(_BYTE *)(v14 + 112) = 0;
    if ( *(int16_t *)(v15 + 254) > 0 )
      *(_BYTE *)(v14 + 110) = 100 - 100 * *(int16_t *)(v15 + 308) / *(int16_t *)(v15 + 254);
    v16 = combatUnits_192864 + 313 * a1;
    if ( *(int16_t *)(v16 + 202) > 0 )
      ships_197F9C[v2].driveDamage = 100 - 100 * *(int16_t *)(v16 + 256) / *(int16_t *)(v16 + 202);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// 192864: using guessed type int combatUnits_192864;
// 197F9C: using guessed type int ships_197F9C;


//----- (0004BBD5) --------------------------------------------------------
void sub_4BBD5( unsigned int a1, int a2)
{
  uint8_t v2; // al
  uint8_t v3; // dl
  char *v4; // eax
  int v5; // ebx
  int v6; // eax
  int v7; // edx
  int v8; // ebx
  int v9; // eax
  int v10; // edx
  int v11; // ebx
  int v12; // eax
  int v13; // edx
  int v14; // eax
  char v15; // dl
  int16_t v16; // si
  char v17; // dl
  int v18; // eax
  int v19; // ebx
  int v20; // ebx
  int v21; // edx
  int v22; // eax
  int16_t v23; // bx
  int v24; // eax
  unsigned int v25; // edx
  int16_t v26; // cx
  int16_t i; // bx
  _BYTE *v28; // eax
  int v29; // ebx
  int16_t v30; // ax
  int v31; // eax
  int v32; // esi
  int v33; // ebx
  int16_t v34; // ax
  int16_t v35; // bx
  int v36; // edx
  int v37; // eax
  int v38; // ebx
  int16_t v39; // ax
  int v40; // eax
  int v41; // eax
  int v42; // esi
  int v43; // ebx
  int16_t v44; // ax
  int v45; // eax
  int v46; // ebx
  int16_t v47; // ax
  int v48; // ecx
  int v49; // eax
  int v50; // eax
  int16_t v51; // ax
  int16_t v52; // di
  int v53; // esi
  int16_t v54; // ax
  int v55; // eax
  int v56; // ebx
  int v57; // eax
  int v58; // ebx
  int v59; // eax
  int v60; // eax
  int v61; // ebx
  int v62; // eax
  char v63; // al
  char v64; // al
  int v65; // ebx
  int v66; // eax
  int v67; // ecx
  char v68; // dl
  int v69; // edx
  int v70; // ebx
  int v71; // eax
  int v72; // ecx
  int16_t v74; // [esp+0h] [ebp-18h]
  int16_t v75; // [esp+8h] [ebp-10h]
  int16_t v76; // [esp+8h] [ebp-10h]
  int16_t v77; // [esp+8h] [ebp-10h]
  int16_t v78; // [esp+8h] [ebp-10h]
  int16_t v79; // [esp+Ch] [ebp-Ch]
  int16_t v80; // [esp+10h] [ebp-8h]
  int16_t v81; // [esp+14h] [ebp-4h]
  int st150 = -1;     // 1.50 [ebp-14h] of sub_1E3D13
  int16_t cx150 = 0;  // 1.50 cx of sub_1E3D13

  a1 = (int16_t)a1;   /* eax spilled to var_18 (word ptr): read as a word */
  v74 = a1;   /* wave 181: v74 saved by the prologue (push eax) */
  *(_BYTE *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 50) = GetBestComputer_5680D(combatDefender_19988E);
  v2 = GetBestArmor_5685F(combatDefender_19988E);
  v3 = v2;
  v4 = (char *)(combatUnits_192864 + 313 * numCombatUnits_1998C0);
  v4[51] = v3;
  v79 = *(int16_t *)((char *)&word_17F642 + 15 * v3);
  if ( a1 < 7u )
  {
    if ( a1 == 6 )
    {
      strcpy(v4, (char *)off_180112);
      v5 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
      *(_WORD *)(v5 + 170) = word_1800FE;
      *(_WORD *)(v5 + 194) = word_1800FC
                           + word_1800FC * *(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v5 + 51)) / 100;
      LOWORD(v5) = word_1800F8;
      if ( players_197F98[combatDefender_19988E].techs[89] == 3 )
        v5 = (5 * word_1800F8 - (__CFSHL__((5 * word_1800F8) >> 31, 2) + 4 * ((5 * word_1800F8) >> 31))) >> 2;
      a2 = (int16_t)v5 / 2;
      v6 = 313 * numCombatUnits_1998C0;
      v7 = combatUnits_192864;
      *(_BYTE *)(combatUnits_192864 + v6 + 37) = g_orion150 ? 6 : 2;   /* 1.50 4BD13 */
      v80 = v5 - (int16_t)v5 / 2;
      if ( g_orion150 )   /* 1.50 04BCE1: sub_1E13DC */
        Hook150_1E13DC(word_1800F8, players_197F98[combatDefender_19988E].techs[89] == 3, &a2, &v80);
      *(_WORD *)(v7 + v6 + 196) = 40;
    }
  }
  else if ( a1 <= 7u )
  {
    strcpy(v4, (char *)off_180136);
    v8 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
    *(_WORD *)(v8 + 170) = word_180122;
    *(_WORD *)(v8 + 194) = word_180120
                         + word_180120 * *(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v8 + 51)) / 100;
    LOWORD(v8) = word_18011C;
    if ( players_197F98[combatDefender_19988E].techs[89] == 3 )
      v8 = (5 * word_18011C - (__CFSHL__((5 * word_18011C) >> 31, 2) + 4 * ((5 * word_18011C) >> 31))) >> 2;
    a2 = (int16_t)v8 / 2;
    v9 = 313 * numCombatUnits_1998C0;
    v10 = combatUnits_192864;
    *(_BYTE *)(combatUnits_192864 + v9 + 37) = g_orion150 ? 7 : 3;   /* 1.50 4BDDB */
    v80 = v8 - (int16_t)v8 / 2;
    if ( g_orion150 )   /* 1.50 04BDA9: sub_1E13DC */
      Hook150_1E13DC(word_18011C, players_197F98[combatDefender_19988E].techs[89] == 3, &a2, &v80);
    *(_WORD *)(v10 + v9 + 196) = 41;
  }
  else if ( a1 == 8 )
  {
    strcpy(v4, (char *)off_18015A);
    v11 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
    *(_WORD *)(v11 + 170) = word_180146;
    *(_WORD *)(v11 + 194) = word_180144
                          + word_180144 * *(int16_t *)((char *)&word_17F642 + 15 * *(uint8_t *)(v11 + 51)) / 100;
    LOWORD(v11) = word_180140;
    if ( players_197F98[combatDefender_19988E].techs[89] == 3 )
      v11 = (5 * word_180140 - (__CFSHL__((5 * word_180140) >> 31, 2) + 4 * ((5 * word_180140) >> 31))) >> 2;
    a2 = (int16_t)v11 / 2;
    v12 = 313 * numCombatUnits_1998C0;
    v13 = combatUnits_192864;
    *(_BYTE *)(combatUnits_192864 + v12 + 37) = g_orion150 ? 8 : 4;   /* 1.50 4BEA3 */
    v80 = v11 - (int16_t)v11 / 2;
    if ( g_orion150 )   /* 1.50 04BE71: sub_1E13DC */
      Hook150_1E13DC(word_180140, players_197F98[combatDefender_19988E].techs[89] == 3, &a2, &v80);
    *(_WORD *)(v13 + v12 + 196) = 42;
  }
  v14 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
  *(_WORD *)(v14 + 30) = -1;
  v15 = combatDefender_19988E;
  *(_BYTE *)(v14 + 49) = 0;
  *(_BYTE *)(v14 + 32) = v15;
  v16 = combatDefender_19988E;
  *(_BYTE *)(v14 + 312) = v15;
  v17 = GetBestShield_5679E(v16);
  v18 = 313 * numCombatUnits_1998C0;
  v19 = combatUnits_192864;
  *(_BYTE *)(combatUnits_192864 + v18 + 36) = 0;
  *(_BYTE *)(v19 + v18 + 38) = v17;
  v20 = 0;
  do
  {
    v21 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
    v22 = (int16_t)v20;
    *(_BYTE *)(v21 + (int16_t)v20++ + 76) = 0;
    *(_BYTE *)(v21 + v22 + 178) = 0;
  }
  while ( (int16_t)v20 < 5 );
  v23 = 0;
  if ( players_197F98[v16].techs[82] == 3 )
  {
    SetBit_127712(v21 + 76, 0xEu);
    v23 = 1;
    *(_WORD *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 194) *= 3;
  }
  if ( players_197F98[v16].techs[56] == 3 )
  {
    ++v23;
    SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x1Bu);
  }
  if ( players_197F98[v16].techs[161] == 3 && v23 < 8 )
  {
    ++v23;
    SetBit_127712(313 * numCombatUnits_1998C0 + combatUnits_192864 + 76, 0x1Eu);
  }
  if ( players_197F98[v16].techs[81] == 3 && v23 < 8 )
  {
    ++v23;
    SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0xDu);
  }
  if ( players_197F98[v16].techs[112] == 3 && v23 < 8 )
  {
    ++v23;
    SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x14u);
  }
  if ( players_197F98[v16].techs[199] == 3 && v23 < 8 )
  {
    v24 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
    v25 = 38;
  }
  else if ( players_197F98[v16].techs[111] == 3 && v23 < 8 )
  {
    v24 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
    v25 = 21;
  }
  else
  {
    if ( players_197F98[v16].techs[57] != 3 || v23 >= 8 )
    {
LABEL_40:
      if ( g_orion150 )   /* 1.50 04C14F: sub_1E4598 - the first of the specials 23E1A3..23E1A5 the player has */
        v23 = Hook150_1E4598(v16, v23);
      else if ( players_197F98[v16].techs[196] == 3 && v23 < 8 )
      {
        ++v23;
        SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x25u);
      }
      if ( players_197F98[v16].techs[159] == 3 && v23 < 8 )
      {
        ++v23;
        SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x1Du);
      }
      if ( players_197F98[v16].techs[26] == 3 && v23 < 8 )
      {
        ++v23;
        SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 5u);
      }
      if ( players_197F98[v16].techs[85] == 3 && v23 < 8 )
      {
        ++v23;
        SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0xFu);
      }
      if ( players_197F98[v16].techs[175] == 3 && v23 < 8 )
      {
        ++v23;
        SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x20u);
      }
      if ( players_197F98[v16].techs[1] == 3 && v23 < 8 )
      {
        ++v23;
        SetBit_127712(313 * numCombatUnits_1998C0 + combatUnits_192864 + 76, 1u);
      }
      if ( players_197F98[v16].techs[151] == 3 && v23 < 8 )
      {
        ++v23;
        SetBit_127712(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 76, 0x19u);
      }
      if ( g_orion150 )   /* 1.50 04C31C: sub_1E4615 - special 23E1AC */
        v23 = Hook150_1E4615(v16, v23);
      if ( players_197F98[v16].techs[190] == 3 && v23 < 8 )
        SetBit_127712(313 * numCombatUnits_1998C0 + combatUnits_192864 + 76, 0x23u);
      v26 = numCombatUnits_1998C0;
      *(_WORD *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 170) += *(int16_t *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 170)
                                                          * v79
                                                          / 100;
      if ( CombatUnitHasWorkingSystem_4B0D3(v26, 27) )
        *(_WORD *)(313 * numCombatUnits_1998C0 + combatUnits_192864 + 170) *= 3;
      for ( i = 0; i < 8; ++i )
      {
        v28 = (_BYTE *)(11 * i + 313 * numCombatUnits_1998C0 + combatUnits_192864 + 82);
        MemClear_127776(v28, 0xBu);
      }
      v30 = Hook150_1E3D80(combatDefender_19988E);   /* 1.50 04C3FA; wave 182: result was dropped */
      v29 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
      *(_WORD *)(v29 + 82) = v30;
      *(_BYTE *)(v29 + 90) = 1;
      *(_WORD *)(v29 + 88) = -1;
      *(_BYTE *)(v29 + 85) = 15;
      *(_WORD *)(v29 + 86) = 2;
      if ( g_orion150 )   /* 1.50 04C41B, 4C42C, 04C437: sub_1E3C65, ecx 10h, sub_1E3BAC */
      {
        *(_WORD *)(v29 + 86) = Hook150_1EDE3B(*(_WORD *)(v29 + 82), 0);
        v75 = (int)Hook150_1EA2DF((int16_t)a2, 0) / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v29 + 82), 1, 16, 0, *(_WORD *)(v29 + 86));
      }
      else
        v75 = a2 / 2 / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v29 + 82), 1, 15, 0, 2);
      if ( v75 < 1 )
        v75 = 1;
      if ( v75 > 99 )
        LOBYTE(v75) = 99;
      v31 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
      *(_BYTE *)(v31 + 84) = v75;
      *(_BYTE *)(v31 + 91) = v75;
      v34 = GetBestWeapon_568EB(combatDefender_19988E);   /* wave 182: result was dropped */
      v32 = 1;
      v33 = combatUnits_192864 + 313 * numCombatUnits_1998C0 + 11;
      *(_WORD *)(v33 + 82) = v34;
      *(_BYTE *)(v33 + 90) = 1;
      *(_WORD *)(v33 + 88) = -1;
      *(_BYTE *)(v33 + 85) = 15;
      *(_WORD *)(v33 + 86) = 0;
      if ( g_orion150 )   /* 1.50 04C4D6, 4C4E7, 04C4F2: sub_1E3C70, ecx 10h, sub_1E3BC9 */
      {
        *(_WORD *)(v33 + 86) = Hook150_1EDE3B(*(_WORD *)(v33 + 82), 1);
        v76 = (int)Hook150_1EA2DF((int16_t)a2, 1) / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v33 + 82), 1, 16, 0, *(_WORD *)(v33 + 86));
      }
      else
        v76 = ((int)(a2 - (__CFSHL__((uint64_t)a2 >> 32, 2) + 4 * ((uint64_t)a2 >> 32))) >> 2)
            / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v33 + 82), 1, 15, 0, 0);
      if ( v76 < 1 )
        v76 = 1;
      if ( v76 > 198 )
        v76 = 198;
      while ( 1 )
      {
        v35 = v32 + 1;
        if ( v76 <= 99 )
          break;
        v36 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
        v37 = 11 * (int16_t)v32++;
        v38 = 11 * v35;
        *(_BYTE *)(v36 + v37 + 84) = 99;
        *(_BYTE *)(v36 + v37 + 91) = 99;
        v39 = GetBestWeapon_568EB(combatDefender_19988E);   /* wave 182: result was dropped */
        LOWORD(v36) = v39;
        v40 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
        *(_BYTE *)(v38 + v40 + 90) = 1;
        *(_WORD *)(v38 + v40 + 88) = -1;
        *(_BYTE *)(v38 + v40 + 85) = 15;
        v76 -= 99;
        *(_WORD *)(v38 + v40 + 86) = g_orion150 ? *(_WORD *)(v38 + v40 + 75) : 0;   /* 1.50 04C5A6: sub_1E3BE6, the previous slot */
        *(_WORD *)(v38 + v40 + 82) = v36;
      }
      v41 = combatUnits_192864 + 313 * numCombatUnits_1998C0 + 11 * (int16_t)v32;
      *(_BYTE *)(v41 + 84) = v76;
      *(_BYTE *)(v41 + 91) = v76;
      v44 = sub_56A78(combatDefender_19988E);   /* wave 182: result was dropped */
      v42 = v32 + 1;
      v43 = combatUnits_192864 + 313 * numCombatUnits_1998C0 + 11 * v35;
      *(_WORD *)(v43 + 82) = v44;
      *(_BYTE *)(v43 + 90) = 1;
      *(_WORD *)(v43 + 88) = -1;
      *(_BYTE *)(v43 + 85) = 15;
      *(_WORD *)(v43 + 86) = 4;
      if ( g_orion150 )   /* 1.50 04C616, 4C62D, 04C632: sub_1E3C7B, ecx 10h, sub_1E3BF3 */
      {
        *(_WORD *)(v43 + 86) = Hook150_1EDE3B(*(_WORD *)(v43 + 82), 2);
        v77 = (int)Hook150_1EA2DF((int16_t)a2, 2) / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v43 + 82), 1, 16, 0, *(_WORD *)(v43 + 86));
      }
      else
        v77 = ((int)(a2 - (__CFSHL__((uint64_t)a2 >> 32, 2) + 4 * ((uint64_t)a2 >> 32))) >> 2)
            / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v43 + 82), 1, 15, 0, 4);
      if ( v77 < 1 )
        v77 = 1;
      if ( v77 > 198 )
        v77 = 198;
      while ( v77 > 99 )
      {
        v45 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
        v46 = 11 * (int16_t)v42;
        *(_BYTE *)(v46 + v45 + 84) = 99;
        *(_BYTE *)(v46 + v45 + 91) = 99;
        v47 = sub_56A78(combatDefender_19988E);   /* wave 182: result was dropped */
        LOWORD(v46) = v47;
        v48 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
        v49 = 11 * (int16_t)(v42 + 1);
        *(_BYTE *)(v48 + v49 + 90) = 1;
        *(_WORD *)(v48 + v49 + 88) = -1;
        *(_BYTE *)(v48 + v49 + 85) = 15;
        v77 -= 99;
        *(_WORD *)(v48 + v49 + 86) = g_orion150 ? *(_WORD *)(v48 + v49 + 75) : 4;   /* 1.50 04C6E2: sub_1E3C10, the previous slot */
        ++v42;
        *(_WORD *)(v48 + v49 + 82) = v46;
      }
      v50 = 313 * numCombatUnits_1998C0 + combatUnits_192864 + 11 * (int16_t)v42;
      *(_BYTE *)(v50 + 84) = v77;
      *(_BYTE *)(v50 + 91) = v77;
      v51 = sub_56BFA(combatDefender_19988E);   /* wave 182: result was dropped */
      v52 = v51;
      v53 = v42 + 1;
      v81 = 0;
      v54 = CountKnownTechPrereqs_6D048(combatDefender_19988E, word_17F80D[14 * v51]);   /* wave 182: result was dropped */
      if ( v54 >= (uint8_t)byte_17FDC8 )
        v81 = 4096;
      if ( v54 >= (uint8_t)byte_17FDB9 )
        HIBYTE(v81) |= 8u;
      if ( g_orion150 )   /* 1.50 04C76D, 4C76B: sub_1E3B7E */
        v81 = (int16_t)Hook150_1EDD23(v54, v52, 3);
      v55 = 11 * (int16_t)v53 + combatUnits_192864 + 313 * numCombatUnits_1998C0;
      *(_WORD *)(v55 + 82) = v52;
      v56 = 28 * *(int16_t *)(v55 + 82);
      *(_BYTE *)(v55 + 90) = 1;
      if ( g_orion150 )   /* 1.50 4C797: and 0FBh */
        HIBYTE(v81) &= ~4u;
      else
        HIBYTE(v81) |= 4u;
      if ( byte_17F80F[v56] == 1 )
        *(_WORD *)(v55 + 88) = 20;
      else
        *(_WORD *)(v55 + 88) = 0;
      v57 = 313 * numCombatUnits_1998C0 + combatUnits_192864 + 11 * (int16_t)v53;
      *(_BYTE *)(v57 + 85) = 15;
      if ( g_orion150 )   /* 1.50 04C7D1, 04C7FA: sub_1E3B99 (a6 without 400h, then 400h), sub_1E3C86 */
      {
        int16_t a6 = v81;

        HIBYTE(v81) |= 4u;
        *(_WORD *)(v57 + 86) = v81;
        v78 = (int)Hook150_1EA2DF(v80, 3) / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v57 + 82), 1, 16, 0x14u, a6);
      }
      else
      {
        *(_WORD *)(v57 + 86) = v81;
        v78 = v80 / CalcWeaponDamage_6EE8E(combatDefender_19988E, *(_WORD *)(v57 + 82), 1, 15, 0x14u, 0);
      }
      if ( v78 < 1 )
        v78 = 1;
      if ( g_orion150 )   /* 1.50 04C811: sub_1E3CF5 */
      {
        st150 = -1;
        if ( v78 > 297 )
          v78 = 297;
      }
      else if ( v78 > 90 )
        v78 = 90;
      while ( (g_orion150 ? v78 > Hook150_1E3D13(v78, &st150, &cx150) : v78 > 30) && (int16_t)v53 < 8 )   /* 1.50 04C81E: sub_1E3D13 */
      {
        v58 = 313 * numCombatUnits_1998C0 + combatUnits_192864;
        v59 = 11 * (int16_t)v53;
        *(_BYTE *)(v58 + v59 + 84) = g_orion150 ? (uint8_t)cx150 : 30;   /* 1.50 4C84E, 4C854: cl */
        ++v53;
        *(_BYTE *)(v58 + v59 + 91) = g_orion150 ? (uint8_t)cx150 : 30;
        v60 = v58 + 11 * (int16_t)v53;
        *(_WORD *)(v60 + 82) = v52;
        v61 = 28 * *(int16_t *)(v60 + 82);
        *(_BYTE *)(v60 + 90) = 1;
        v78 -= g_orion150 ? cx150 : 30;   /* 1.50 4C870: sub cx */
        if ( byte_17F80F[v61] == 1 )
          *(_WORD *)(v60 + 88) = 20;
        else
          *(_WORD *)(v60 + 88) = 0;
        v62 = combatUnits_192864 + 313 * numCombatUnits_1998C0 + 11 * (int16_t)v53;
        *(_BYTE *)(v62 + 85) = 15;
        *(_WORD *)(v62 + 86) = v81;
      }
      if ( v78 >= (g_orion150 ? 99 : 30) )   /* 1.50 4C8B8, 4C8C5: 63h */
        v63 = g_orion150 ? 99 : 30;
      else
        v63 = v78;
      *(_BYTE *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 11 * (int16_t)v53 + 84) = v63;
      if ( v78 >= (g_orion150 ? 99 : 30) )   /* 1.50 4C8EA, 4C8F7: 63h */
        v64 = g_orion150 ? 99 : 30;
      else
        v64 = v78;
      *(_BYTE *)(313 * numCombatUnits_1998C0 + combatUnits_192864 + 11 * (int16_t)v53 + 91) = v64;
      v65 = 0;
      do
      {
        v66 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
        v67 = (int16_t)v65++;
        *(_BYTE *)(v67 + v66 + 184) = 1;
      }
      while ( (int16_t)v65 < 8 );
      *(_BYTE *)(v66 + 172) = 1;
      if ( g_orion150 && *Hook150_Eseg(0x23F0D1) && Hook150_1E2CF9(*(int8_t *)(v66 + 32)) )   /* 1.50 04C94D: sub_1E2D5C */
        ++*(_BYTE *)(v66 + 172);
      *(_WORD *)(v66 + 173) = -1;
      v68 = byte_180022[36 * v74];
      *(_WORD *)(v66 + 59) = 0;
      *(_WORD *)(v66 + 192) = 0;
      *(_BYTE *)(v66 + 75) = 0;
      *(_BYTE *)(v66 + 175) = v68;
      CalcDesignCombatStats_36470(v66);
      v69 = 313 * numCombatUnits_1998C0;
      if ( g_orion150 )   /* 1.50 04C993: sub_1E142B */
        Hook150_1E142B(numCombatUnits_1998C0);
      if ( *(_BYTE *)(v69 + combatUnits_192864 + 38) )
        *(_WORD *)(combatUnits_192864 + 313 * numCombatUnits_1998C0 + 39) = sub_494A8(numCombatUnits_1998C0, v53);
      else
        *(_WORD *)(v69 + combatUnits_192864 + 39) = 0;
      v70 = 0;
      do
      {
        v71 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
        v72 = v71 + 2 * (int16_t)v70++;
        *(_WORD *)(v72 + 41) = *(_WORD *)(v71 + 39);
      }
      while ( (int16_t)v70 < 4 );
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
    }
    v24 = combatUnits_192864 + 313 * numCombatUnits_1998C0;
    v25 = 9;
  }
  ++v23;
  SetBit_127712(v24 + 76, v25);
  goto LABEL_40;
}
// 4BFAD: conditional instruction was optimized away because bx.2<2u
// 4C7FF: v80 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 17F642: using guessed type int16_t word_17F642;
// 17F80D: using guessed type int16_t word_17F80D[];
// 17FDB9: using guessed type char byte_17FDB9;
// 17FDC8: using guessed type char byte_17FDC8;
// 1800F8: using guessed type int16_t word_1800F8;
// 1800FC: using guessed type int16_t word_1800FC;
// 1800FE: using guessed type int16_t word_1800FE;
// 180112: using guessed type _UNKNOWN *off_180112;
// 18011C: using guessed type int16_t word_18011C;
// 180120: using guessed type int16_t word_180120;
// 180122: using guessed type int16_t word_180122;
// 180136: using guessed type _UNKNOWN *off_180136;
// 180140: using guessed type int16_t word_180140;
// 180144: using guessed type int16_t word_180144;
// 180146: using guessed type int16_t word_180146;
// 18015A: using guessed type _UNKNOWN *off_18015A;
// 192864: using guessed type int combatUnits_192864;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004C9F6) --------------------------------------------------------
int sub_4C9F6( int a1)
{
  int v3; // esi
  int v4; // eax
  int v5; // eax
  int16_t i; // cx
  int v7; // eax
  int result; // eax
  int16_t j; // cx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 313 * a1;
  v4 = combatUnits_192864;
  if ( g_orion150 )   /* 1.50 04CA3C: sub_1E21D7 - the state bytes by sub_1E915F */
  {
    *(_BYTE *)(v3 + combatUnits_192864 + 74) = -1;
    *(_BYTE *)(v3 + v4 + 311) = -1;
    *(_WORD *)(v3 + v4 + 69) = 0;
    *(_BYTE *)(v3 + v4 + 310) = 0;
    *(_BYTE *)(v3 + v4 + 72) = 0;
    *(_BYTE *)(v3 + v4 + 73) = 0;
    *(_WORD *)(v3 + v4 + 67) = 0;
    *(_BYTE *)(v3 + v4 + 66) = -1;
    Hook150_1E21D7(a1);
    goto LABEL_4CA8A;
  }
  *(_BYTE *)(v3 + combatUnits_192864 + 74) = -1;
  *(_BYTE *)(v3 + v4 + 311) = -1;
  *(_WORD *)(v3 + v4 + 69) = 0;
  *(_BYTE *)(v3 + v4 + 310) = 0;
  *(_BYTE *)(v3 + v4 + 72) = 0;
  *(_BYTE *)(v3 + v4 + 73) = 0;
  *(_WORD *)(v3 + v4 + 67) = 0;
  *(_BYTE *)(v3 + v4 + 66) = -1;
  *(_BYTE *)(v3 + v4 + 65) = 0;
  if ( CombatUnitHasWorkingSystem_4B0D3(a1, 6) )
  {
    *(_BYTE *)(v3 + combatUnits_192864 + 64) = 1;
  }
  else if ( CombatUnitHasWorkingSystem_4B0D3(a1, 23) )
  {
    v5 = combatUnits_192864;
    *(_BYTE *)(v3 + combatUnits_192864 + 64) = 4;
    *(_BYTE *)(v3 + v5 + 65) = 10;
  }
  else
  {
    *(_BYTE *)(v3 + combatUnits_192864 + 64) = 0;
  }
LABEL_4CA8A:
  if ( CombatUnitHasWorkingSystem_4B0D3(a1, 16) )
  {
    for ( i = 0; i < 8; ++i )
    {
      v7 = combatUnits_192864 + 313 * a1 + 11 * i;
      if ( !byte_17F80F[28 * *(int16_t *)(v7 + 82)] )
        *(_BYTE *)(v7 + 92) = 1;
    }
  }
  result = CombatUnitHasWorkingSystem_4B0D3(a1, 12);
  if ( (_WORD)result )
  {
    for ( j = 0; j < 8; ++j )
    {
      result = 11 * j + combatUnits_192864 + 313 * a1;
      if ( byte_17F80F[28 * *(int16_t *)(result + 82)] == 1 )
        *(_BYTE *)(result + 92) = 1;
    }
  }
  return result;
}
// 192864: using guessed type int combatUnits_192864;


//----- (0004CB1E) --------------------------------------------------------
void PrepareShipInfoUnit_4CB1E(int a1, int a2, int a3, int a4)
{
  int v5; // edx
  _BYTE *v6; // eax
  int v7; // esi
  int v8; // edx
  int v9; // eax
  int16_t v10; // si
  int v11; // edx
  int v12; // eax
  int v13; // edx
  int v14; // eax
  int v15; // edx
  int v16; // eax
  int v17; // edx
  int v18; // eax
  int v19; // esi
  int v20; // ecx
  uint8_t *v21; // ecx
  int16_t v22; // dx
  int v23; // eax
  int v24; // edx
  int v25; // ecx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( byte_199CB4 == 1 )
    UpgradeShipToBestParts_5794B(a1);
  v5 = 129 * (int16_t)a1;
  strcpy(byte_199A12, (char *)(v5 + ((uint8_t*)ships_197F9C)));
  v6 = (_BYTE *)(v5 + ((uint8_t*)ships_197F9C));
  byte_199A32 = *(_BYTE *)(v5 + ((uint8_t*)ships_197F9C) + 99);
  LOBYTE(v5) = *(_BYTE *)(v5 + ((uint8_t*)ships_197F9C) + 93);
  byte_199A36 = 0;
  byte_199B4A = v5;
  LOBYTE(v5) = v6[18];
  word_199A30 = a1;
  byte_199A38 = v5;
  v7 = 0;
  byte_199A44 = v6[21];
  LOBYTE(v5) = v6[19];
  LOBYTE(v6) = v6[16];
  byte_199A43 = v5;
  byte_199A37 = (char)v6;
  do
  {
    v8 = 129 * (int16_t)a1 + ((uint8_t*)ships_197F9C);
    v9 = (int16_t)v7;
    LOBYTE(a4) = *(_BYTE *)(v8 + (int16_t)v7 + 23);
    byte_199A5E[(int16_t)v7] = a4;
    LOBYTE(v8) = *(_BYTE *)(v8 + (int16_t)v7++ + 118);
    byte_199AC4[v9] = v8;
  }
  while ( (int16_t)v7 < 5 );
  v10 = 0;
  while ( 1 )
  {
    v11 = 129 * (int16_t)a1 + ((uint8_t*)ships_197F9C);
    if ( *(_BYTE *)(v11 + 17) )
    {
      *(int16_t *)((char *)&word_199A64 + 11 * v10) = 0;
    }
    else
    {
      v12 = 11 * v10;
      v13 = 8 * v10 + v11;
      *(int16_t *)((char *)&word_199A64 + v12) = *(_WORD *)(v13 + 28);
      byte_199A66[v12] = *(_BYTE *)(v13 + 31);
      byte_199A67[v12] = *(_BYTE *)(v13 + 32);
      a4 = *(_WORD *)(v13 + 33);
      *(int16_t *)((char *)&word_199A68 + v12) = a4;
      *(int16_t *)((char *)&word_199A6A + v12) = *(uint8_t *)(v13 + 35);
      if ( byte_199A67[v12] == 16 )
        byte_199A67[11 * v10] = 15;
      v14 = 11 * v10;
      byte_199A6D[v14] = byte_199A66[v14];
      v15 = 28 * *(int16_t *)((char *)&word_199A64 + v14);
      byte_199A6C[v14] = 1;
      if ( byte_17F80F[v15] == 2 )
      {
        *(int16_t *)((char *)&word_199A6A + 11 * v10) = 0;
      }
      else if ( byte_17F80F[v15] != 1 )
      {
        *(int16_t *)((char *)&word_199A6A + 11 * v10) = (uint8_t)byte_17F810[v15];
      }
      if ( *(int16_t *)((char *)&word_199A64 + 11 * v10) == 33 )
      {
        a4 = (uint8_t)byte_199A66[11 * v10] * *(int16_t *)((char *)&word_199A6A + 11 * v10);
        *(int16_t *)((char *)&word_199A6A + 11 * v10) = a4;
      }
      byte_199A6E[11 * v10] = 0;
    }
    if ( ++v10 >= 8 )
    {
      v16 = 0;
      do
      {
        v17 = (int16_t)v16++;
        byte_199ACA[v17] = 1;
      }
      while ( (int16_t)v16 < 8 );
      v18 = ((uint8_t*)ships_197F9C) + 129 * (int16_t)a1;
      byte_199ABE = *(_BYTE *)(v18 + 113);
      word_199ABF = *(_WORD *)(v18 + 116);
      if ( *(_BYTE *)(v18 + 17) || *(char *)(v18 + 99) > 8 )
      {
        byte_199AC1 = -1;
      }
      else
      {
        byte_199AC1 = g_orion150 && byte_199CB4 ? -1 : byte_180022[36 * (uint8_t)byte_199A37];   /* 1.50 04CD32: sub_1E1567 */
        if ( (uint16_t)GetBit_1276F0((int)byte_199A5E, 0x24u) == 1
          && !(uint16_t)GetBit_1276F0((int)byte_199AC4, 0x24u) )
        {
          byte_199AC1 *= 2;
        }
      }
      v19 = 129 * (int16_t)a1;
      word_199ABC = Hook150_1E1526(a1, (int16_t)a1, a1, a4);   /* 1.50 04CD7A */
      v20 = ((uint8_t*)ships_197F9C);
      word_199AD4 = CalcShipArmorPoints_58425(a1) - *(_WORD *)(v20 + v19 + 123);
      byte_199A45 = *(_BYTE *)(v19 + ((uint8_t*)ships_197F9C) + 22);
      word_199AD2 = *(_WORD *)(v19 + ((uint8_t*)ships_197F9C) + 125);
      if ( byte_199A37 == 5 )
        word_199AD6 = 43;
      else
        word_199AD6 = *(char *)(v19 + ((uint8_t*)ships_197F9C) + 92);
      byte_199A5D = 0;
      CalcDesignCombatStats_36470((int)byte_199A12);
      v21 = (uint8_t *)(129 * (int16_t)a1 + ((uint8_t*)ships_197F9C));
      word_199B46 = word_199B10 * (100 - v21[110]) / 100;
      word_199B12 = word_199ADC * (100 - v21[111]) / 100;
      word_199B14 = word_199ADE - v21[112];
      if ( byte_199A38 )
      {
        if ( g_orion150 )   /* 1.50 04CE57: sub_1E1651, sub_1E84FB */
          Hook150_1E84FB();
        else
        {
          if ( (uint8_t)byte_199A37 >= 5u )
            v22 = (uint8_t)byte_199A37 + 1;
          else
            v22 = (uint8_t)byte_199A37;
          word_199A39 = (v22 + 1) * 5 * *(int16_t *)((char *)&word_17F6C1 + 59 * (uint8_t)byte_199A38);
        }
        if ( (uint16_t)GetBit_1276F0((int)byte_199A5E, 0x14u)
          && !(uint16_t)GetBit_1276F0((int)byte_199AC4, 0x14u) )
        {
          if ( g_orion150 )   /* 1.50 04CEC5: sub_1E11CB, word 23D100 % more */
            word_199A39 = (int16_t)word_199A39 * (*(uint16_t *)Hook150_Eseg(0x23D100) + 100) / 100;
          else
            word_199A39 = 3 * word_199A39 / 2;
        }
        word_199A39 = (word_199B10 + word_199A39 * word_199B46 - 1) / word_199B10;
      }
      else
      {
        word_199A39 = 0;
      }
      v23 = 0;
      do
      {
        v24 = (int16_t)v23++;
        word_199A3B[v24] = word_199A39;
      }
      while ( (int16_t)v23 < 4 );
      v25 = 129 * (int16_t)a1;
      if ( g_orion150 && (byte_199CB4 == 1 || *(_BYTE *)(v25 + ((uint8_t*)ships_197F9C) + 17)) )   /* 1.50 04CF2D: sub_1E0BAB */
      {
        if ( byte_199CB4 != 1 )
          word_199A3B[0] = 1;
        word_199A4D = 0;
        return;
      }
      word_199A4D = *(uint8_t *)(v25 + ((uint8_t*)ships_197F9C) + 96);
      if ( (uint16_t)GetBit_1276F0(v25 + ((uint8_t*)ships_197F9C) + 23, 2u) == 1
        && !(uint16_t)GetBit_1276F0(v25 + ((uint8_t*)ships_197F9C) + 118, 2u) )
      {
        word_199A4D += 5;
      }
      if ( !g_orion150 )
        word_199A4D = (word_199B12 - 2 * word_199ADC / 3) * word_199A4D / (word_199ADC - 2 * word_199ADC / 3);
      else if ( !byte_199A43 )   /* 1.50 04CF77: sub_1E0B92 - halves instead of thirds, 0 without byte_199A43 */
        word_199A4D = 0;
      else
        word_199A4D = (word_199B12 - word_199ADC / 2) * word_199A4D / (word_199ADC - word_199ADC / 2);
      if ( word_199A4D < 0 )
        word_199A4D = 0;
      if ( (uint8_t)byte_199A32 < 8u )
      {
        if ( (uint8_t)players_197F98[(uint8_t)byte_199A32].traits[29] )
          word_199A4D += 4;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A2 je epilog funkce */
    }
  }
}
// 17F6C1: using guessed type int16_t word_17F6C1;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199A30: using guessed type int16_t word_199A30;
// 199A32: using guessed type char byte_199A32;
// 199A36: using guessed type char byte_199A36;
// 199A37: using guessed type char byte_199A37;
// 199A38: using guessed type char byte_199A38;
// 199A39: using guessed type int16_t word_199A39;
// 199A3B: using guessed type int16_t word_199A3B[4];
// 199A43: using guessed type char byte_199A43;
// 199A44: using guessed type char byte_199A44;
// 199A45: using guessed type char byte_199A45;
// 199A4D: using guessed type int16_t word_199A4D;
// 199A5D: using guessed type char byte_199A5D;
// 199A64: using guessed type int16_t word_199A64;
// 199A68: using guessed type int16_t word_199A68;
// 199A6A: using guessed type int16_t word_199A6A;
// 199ABC: using guessed type int16_t word_199ABC;
// 199ABE: using guessed type char byte_199ABE;
// 199ABF: using guessed type int16_t word_199ABF;
// 199AC1: using guessed type char byte_199AC1;
// 199AD2: using guessed type int16_t word_199AD2;
// 199AD4: using guessed type int16_t word_199AD4;
// 199AD6: using guessed type int16_t word_199AD6;
// 199ADC: using guessed type int16_t word_199ADC;
// 199ADE: using guessed type int16_t word_199ADE;
// 199B10: using guessed type int16_t word_199B10;
// 199B12: using guessed type int16_t word_199B12;
// 199B14: using guessed type int16_t word_199B14;
// 199B46: using guessed type int16_t word_199B46;
// 199B4A: using guessed type char byte_199B4A;
// 199CB4: using guessed type char byte_199CB4;


//----- (0004CFE7) --------------------------------------------------------
/* 1.50: returns eax at the end - sub_4A575 reads byte [eax+24h] with it (04A581) */
int sub_4CFE7()
{
  int eax150 = 0;
  int v0; // ebx
  int v1; // edi
  int i; // ecx
  int v3; // eax
  int v4; // ebx
  int v5; // ebx
  int v6; // [esp+4h] [ebp-4h]

  v0 = sub_35E0C(combatAttacker_1998AC);
  v6 = v0;
  v1 = sub_35E0C(combatDefender_19988E);
  if ( combatAttacker_1998AC < 8 && (uint8_t)players_197F98[combatAttacker_1998AC].traits[17] )
    v6 = v0 + 10;
  if ( combatDefender_19988E < 8 && (uint8_t)players_197F98[combatDefender_19988E].traits[17] )
    v1 += 10;
  for ( i = 0; (int16_t)i < numCombatUnits_1998C0; ++i )
  {
    v3 = 313 * (int16_t)i + combatUnits_192864;
    v4 = 0;
    eax150 = v3;
    if ( !*(_BYTE *)(v3 + 36) && !*(_BYTE *)(v3 + 176) )
    {
      eax150 = 1;   /* al of sub_1E1B65 */
      if ( !Hook150_1E1B65(i) )   /* 1.50 04D093 */
      {
        if ( CombatUnitHasWorkingSystem_4B0D3(i, 3) )
          v4 = 20;
        if ( g_orion150 && *Hook150_Eseg(0x23F09B) == 1 && (int16_t)CombatUnitHasWorkingSystem_4B0D3(i, 39) )   /* 1.50 4D0B2: sub_1E44C1 */
          v4 += *Hook150_Eseg(0x23CF03);
        eax150 = *(uint8_t *)(combatUnits_192864 + 313 * (int16_t)i + 32);
        if ( *(uint8_t *)(combatUnits_192864 + 313 * (int16_t)i + 32) == combatAttacker_1998AC )
          v5 = v6 + v4;
        else
          v5 = v1 + v4;
        if ( (int16_t)v5 > 0 )
        {
          sub_35821(i, v5, v5, i);
          eax150 = (int16_t)i;
        }
      }
    }
  }
  return eax150;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x494A1 je epilog funkce */
}
// 192864: using guessed type int combatUnits_192864;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0004D10E) --------------------------------------------------------
void sub_4D10E( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a2 )
  {
    case 0:
      CreateAntaranRaider_55161(a1);
      break;
    case 1:
      CreateAntaranMarauder_5542C(a1);
      break;
    case 2:
      CreateAntaranIntruder_55738(a1);
      break;
    case 3:
      CreateAntaranInterdictor_55B12(a1);
      break;
    case 4:
      CreateAntaranHarbinger_55F67(a1);
      break;
    default:
      break;   /* 4CB1D: retn */
  }
}


