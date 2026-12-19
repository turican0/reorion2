#include <stdarg.h>
#include "orion_common.h"

/* AI player turn (0xD1006 - 0xDC3AA) */

//----- (000D1006) --------------------------------------------------------
int sub_D1006( int a1)
{
  int16_t v2; // bx
  int result; // eax
  int v4; // edx
  uint8_t v5; // dl

  v2 = numPlayers_199998;
  result = 0;
  while ( v2 > 0 )
  {
    if ( a1 != --v2 )
    {
      v4 = v2 + (uint8_t*)players_197F98 + 3753 * a1;
      if ( *(_BYTE *)(v4 + 1412) )
      {
        v5 = *(_BYTE *)(v4 + 1575);
        if ( v5 < 5u )
        {
          if ( v5 == 4 && (int16_t)result < 1 )
            result = 1;
        }
        else if ( v5 <= 5u )
        {
          if ( (int16_t)result < 2 )
            result = 2;
        }
        else if ( v5 == 6 && (int16_t)result < 3 )
        {
          result = 3;
        }
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000D108B) --------------------------------------------------------
int sub_D108B_131( int a1, int a2, int a3)
{
  int v3; // ebx
  int v5; // [esp+0h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = word_18001E[18 * *(uint8_t *)(a3 + 16)] / 2;
  v3 = 2 * (*(int16_t *)(a3 + 94) - *(int16_t *)(a2 + 94));
  sub_6E1A0(a1, &v5);
  if ( v3 < v5 )
    return v5;
  return v3;
}
// 18001E: using guessed type int16_t word_18001E[];


//----- (000D10EE) --------------------------------------------------------
void sub_D10EE( int a1, int16_t *a2)
{
  int v2; // edx
  int v3; // ecx
  int v4; // ebx
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // ebx
  int v9; // esi
  uint8_t* v10; // edi
  int v11; // ecx
  bool v12; // eax
  int v13; // eax
  uint16_t v14; // ax
  uint16_t v15; // ax
  _BOOL1 v16; // zf
  int v17; // eax
  bool v18; // eax
  int v19 = 0; // eax
  int v20; // ecx
  char v21; // al
  int v22; // edx
  uint8_t *v23; // eax
  int v24; // ebx
  char v25; // al
  int v26; // edx
  uint8_t *v27; // esi
  uint8_t *v28; // edx
  int v29; // eax
  int v30; // esi
  int v31; // esi
  char v32; // al
  int v33; // ebx
  int v34; // ebx
  char v35; // al
  char v36; // al
  int v37; // edx
  int v38; // esi
  uint8_t *v39; // ebx
  uint8_t *v40; // edx
  char v41; // al
  char v42; // al
  char v43; // al
  int v44; // eax
  int v45; // ebx
  int v46; // ecx
  int v47; // edx
  int v48; // ecx
  int v49; // ebx
  int v50; // edx
  int v51; // eax
  uint8_t *v52; // eax
  int v53; // edx
  int v54; // eax
  uint8_t *v55; // eax
  int v56; // ebx
  int v57; // ebx
  _BYTE *v58; // edx
  int v59; // edx
  uint8_t *v60; // eax
  unsigned int v61; // eax
  int v62; // edx
  int v63; // eax
  int v64; // eax
  int16_t v65; // ax
  int (*v66)(uint8_t *, uint8_t *); // kr04_4
  int v67; // edx
  int16_t v68; // ax
  int v69; // esi
  int v70; // edx
  unsigned int v71; // eax
  int16_t v72; // ax
  int16_t v73; // ax
  int16_t v74; // ax
  int16_t v75; // ax
  int v76; // eax
  int v77; // ebx
  uint8_t *v78; // eax
  int v79; // eax
  int16_t v80; // ax
  int v81; // eax
  int v82; // esi
  int v83; // edx
  uint8_t *v84; // eax
  int v85; // ebx
  int v86; // ebx
  uint8_t *v87; // eax
  int v88; // eax
  int v89; // edx
  int v90; // ebx
  uint8_t *v91; // eax
  int v92; // ebx
  uint8_t *v93; // eax
  int v94; // ebx
  uint8_t *v95; // eax
  int v96; // edx
  int v97; // eax
  uint8_t v98; // al
  int16_t *v99; // esi
  int v100; // eax
  int16_t v101; // ax
  int v102; // ebx
  int v103; // esi
  uint8_t *v104; // eax
  int v105; // ecx
  int16_t *v106; // eax
  int v107; // esi
  uint8_t *v108; // eax
  int v109; // edx
  int (*v110)(uint8_t *, uint8_t *); // ebx
  int v111; // eax
  int v112; // edx
  uint8_t *v113; // eax
  int v114; // ebx
  int (*v115)(uint8_t *, uint8_t *); // ebx
  int v116; // ebx
  uint8_t *v117; // eax
  int v118; // edx
  int v119; // [esp+0h] [ebp-1D6h]
  uint8_t v120[252]; // [esp+4h] [ebp-1D2h] BYREF
  _WORD v121[72]; // [esp+100h] [ebp-D6h] BYREF   /* wave 183: grown to the stack slot (was [50]) */
  /* wave 182: var_72 (6 dwords) and var_5A (9 words) are the weight tables of
     sub_FE96F / RandomWeightedIndex_FE92D - they must be real arrays (split scalars get
     reordered by the compiler, the sum matches but the pick does not). */
  int wD10EE_72[6];
  int16_t wD10EE_5A[9];
#define v122 wD10EE_72[0]
#define v123 (*(unsigned int *)&wD10EE_72[1])
#define v124 wD10EE_72[2]
#define v125 wD10EE_72[3]
#define v126 (*(unsigned int *)&wD10EE_72[4])
#define v127 wD10EE_72[5]
#define v128 wD10EE_5A[0]
#define v129 wD10EE_5A[1]
#define v130 wD10EE_5A[2]
#define v131 wD10EE_5A[3]
#define v132 wD10EE_5A[4]
#define v133 wD10EE_5A[5]
#define v134 wD10EE_5A[6]
#define v135 wD10EE_5A[7]
#define v136 wD10EE_5A[8]
  int v137; // [esp+190h] [ebp-46h]
  int v138; // [esp+194h] [ebp-42h]
  int v139; // [esp+198h] [ebp-3Eh]
  int v140; // [esp+19Ch] [ebp-3Ah]
  int16_t *v141; // [esp+1A0h] [ebp-36h]
  int v142; // [esp+1A4h] [ebp-32h]
  int v143; // [esp+1A8h] [ebp-2Eh]
  int v144; // [esp+1ACh] [ebp-2Ah]
  int16_t *v145; // [esp+1B0h] [ebp-26h]
  int v146; // [esp+1B4h] [ebp-22h]
  _BYTE *v147; // [esp+1B8h] [ebp-1Eh]
  int v148; // [esp+1BCh] [ebp-1Ah]
  int v149; // [esp+1C0h] [ebp-16h]
  int v150; // [esp+1C4h] [ebp-12h]
  int v151; // [esp+1C8h] [ebp-Eh]
  unsigned int v152; // [esp+1CCh] [ebp-Ah]
  int v153; // [esp+1D0h] [ebp-6h]
  int v154; // [esp+1D4h] [ebp-2h]
  int v155; // [esp+1D8h] [ebp+2h]
  int v156; // [esp+1DCh] [ebp+6h]
  int v157; // [esp+1E0h] [ebp+Ah]
  int v158; // [esp+1E4h] [ebp+Eh]
  int v159; // [esp+1E8h] [ebp+12h]
  int v160; // [esp+1ECh] [ebp+16h]
  int v161; // [esp+1F0h] [ebp+1Ah]
  int v162; // [esp+1F4h] [ebp+1Eh]
  int v163; // [esp+1F8h] [ebp+22h]
  int16_t *v164; // [esp+1FCh] [ebp+26h]
  int v165; // [esp+200h] [ebp+2Ah]
  int v166; // [esp+204h] [ebp+2Eh]
  int v167; // [esp+208h] [ebp+32h]
  int v168; // [esp+20Ch] [ebp+36h]
  int16_t *v169; // [esp+210h] [ebp+3Ah]
  int v170; // [esp+214h] [ebp+3Eh]
  int v171; // [esp+218h] [ebp+42h]
  int v172; // [esp+21Ch] [ebp+46h]
  int16_t *v173; // [esp+220h] [ebp+4Ah]
  int v174; // [esp+224h] [ebp+4Eh]
  int v175; // [esp+228h] [ebp+52h]
  int v176; // [esp+22Ch] [ebp+56h]
  int v177; // [esp+230h] [ebp+5Ah]
  int v178; // [esp+234h] [ebp+5Eh]
  char v179; // [esp+238h] [ebp+62h]
  char v180; // [esp+23Ch] [ebp+66h]
  char v181; // [esp+240h] [ebp+6Ah]
  char v182; // [esp+244h] [ebp+6Eh]
  char v183; // [esp+248h] [ebp+72h]
  char v184; // [esp+24Ch] [ebp+76h]
  char v185; // [esp+250h] [ebp+7Ah]
  _BOOL1 v186; // [esp+254h] [ebp+7Eh]

  v119 = a1;   /* wave 181: v119 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 3753 * a1;
  v142 = v2 + (uint8_t*)players_197F98;
  v4 = 3002 * a1;
  v139 = 0;
  v3 = dword_1AA1C4;
  v140 = (int16_t)sub_D1006(a1);
  v185 = 0;
  v141 = (int16_t *)(v4 + v3);
  LOBYTE(v4) = *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 40) == 1;
  v5 = *(int16_t *)(v142 + 178);
  v6 = v5 + *(_DWORD *)(v142 + 50);
  LOBYTE(v6) = v6 < *(_DWORD *)(v142 + 180);
  v184 = v6;
  if ( (_BYTE)v6 || *(int *)(v142 + 50) < 1500 )
  {
    v7 = 0;
  }
  else
  {
    v6 = v5 >> 31 << 6;
    v7 = ISqrt_134C92((v5 - (__CFSHL__(v5 >> 31, 6) + v6)) >> 6);
  }
  v138 = v7;
  if ( v7 > 10 )
    v138 = 10;
  ServiceAudioTick_FE8BE(v7, v6, v4, a2);
  if ( *(_BYTE *)(v142 + 2070) && !v140 )
    v140 = (uint8_t)v4 + 1;
  v8 = numColonies_199996;
  v9 = 361 * numColonies_199996;
  v10 = 7 * numColonies_199996;
  while ( 1 )
  {
    while ( 1 )
    {
      if ( v8 <= 0 )
      {
        if ( v185 )
          UpdatePlayerColonies_E2D72((int16_t)v119, v10);
        if ( v139 <= 0 )
LABEL_253:
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xCFADF je epilog funkce */
        v18 = !*(_WORD *)(v142 + 804) || !*(_BYTE *)(v142 + 1440);
        v186 = v18;
        v144 = 0;
        v176 = sub_D8C79(v119);
        HIWORD(v19) = HIWORD(v142);
        v143 = 0;
        v182 = 0;
        v20 = 0;
        LOWORD(v19) = *(_BYTE *)(v142 + 40) == 2;
        v121[47] = 0;
        v178 = v19;
        while ( v20 < v139 )
        {
          v29 = 361 * v120[v20];
          v8 = v29 + (uint8_t*)colonies_192B18;
          ServiceAudioTick_FE8BE(v29, v6, v29 + (uint8_t*)colonies_192B18, (int16_t *)v10);
          if ( v140
            && (v6 = dword_1AA1D8,
                *(_BYTE *)(dword_1AA1D8
                         + 10
                         * planets_1930D4[colonies_192B18[((uint8_t*)v8 - (uint8_t*)colonies_192B18) / 361].planet].star
                         + 9))
            || sub_CFF02((char *)v8) )
          {
            v30 = v139;
            v32 = CanColonyBuild_E11BC((char *)v8, 26);   /* wave 182: result in al */
            v31 = v30 - 1;
            if ( v32 )
            {
              v22 = (int16_t)v20;
              v23 = &v120[(int16_t)v20];
              v33 = 361 * *v23;
              v10 = (uint8_t*)colonies_192B18;
              v139 = v31;
              *(_WORD *)((uint8_t*)colonies_192B18 + v33 + 277) = 26;
              goto LABEL_58;
            }
            v21 = CanColonyBuild_E11BC((char *)v8, 27);   /* wave 182: result in al */
            if ( v21 )
            {
              v22 = (int16_t)v20;
              v23 = &v120[(int16_t)v20];
              v24 = 361 * *v23;
              v10 = (uint8_t*)colonies_192B18;
              v139 = v31;
              *(_WORD *)((uint8_t*)colonies_192B18 + v24 + 277) = 27;
LABEL_58:
              v34 = v31;
              v27 = v120;
              v8 = v34 - v22;
              v28 = (uint8_t *)(v22 + 1);
              goto LABEL_50;
            }
            v25 = CanColonyBuild_E11BC((char *)v8, 40);   /* wave 182: result in al */
            if ( v25 )
            {
              v26 = (int16_t)v20;
              v23 = &v120[(int16_t)v20];
              v10 = (uint8_t*)colonies_192B18;
              colonies_192B18[*v23].buildQueue[0] = 40;
              goto LABEL_49;
            }
            v35 = CanColonyBuild_E11BC((char *)v8, 8);   /* wave 182: result in al */
            if ( v35 )
            {
              v26 = (int16_t)v20;
              v23 = &v120[(int16_t)v20];
              v165 = 361 * *v23;
              *(_WORD *)(v165 + (uint8_t*)colonies_192B18 + 277) = 8;
              goto LABEL_49;
            }
            v36 = CanColonyBuild_E11BC((char *)v8, 41);   /* wave 182: result in al */
            if ( v36 )
            {
              v23 = &v120[(int16_t)v20];
              v37 = 361 * *v23;
              v10 = (uint8_t*)colonies_192B18;
              v139 = v31;
              v38 = v31 - (int16_t)v20;
              v39 = (uint8_t *)((int16_t)v20 + 1);
              *(_WORD *)((uint8_t*)colonies_192B18 + v37 + 277) = 41;
              v40 = v120;
              goto LABEL_63;
            }
            v41 = CanColonyBuild_E11BC((char *)v8, 28);   /* wave 182: result in al */
            if ( v41 )
            {
              v23 = &v120[(int16_t)v20];
              v165 = 361 * *v23;
              v139 = v31;
              v38 = v31 - (int16_t)v20;
              *(_WORD *)(v165 + (uint8_t*)colonies_192B18 + 277) = 28;
              v40 = (uint8_t *)((int16_t)v20 + 1);
              v39 = v120;
LABEL_63:
              v6 = (int)&v40[(_DWORD)v39];
              v8 = v38;
LABEL_51:
              memmove(v23, v6, v8);
              continue;
            }
            v42 = CanColonyBuild_E11BC((char *)v8, 24);   /* wave 182: result in al */
            if ( v42 )
            {
              v26 = (int16_t)v20;
              v23 = &v120[(int16_t)v20];
              v10 = (uint8_t*)colonies_192B18;
              colonies_192B18[*v23].buildQueue[0] = 24;
              goto LABEL_49;
            }
            v6 = 23;
            v43 = CanColonyBuild_E11BC((char *)v8, 23);   /* wave 182: result in al */
            if ( v43 )
            {
              v26 = (int16_t)v20;
              v23 = &v120[(int16_t)v20];
              v10 = (uint8_t*)colonies_192B18;
              colonies_192B18[*v23].buildQueue[0] = 23;
LABEL_49:
              v139 = v31;
              v8 = v31 - v26;
              v27 = (uint8_t *)(v26 + 1);
              v28 = v120;
LABEL_50:
              v6 = (int)&v28[(_DWORD)v27];
              goto LABEL_51;
            }
          }
          ++v20;
        }
        v44 = (int16_t)v176;
        if ( (int16_t)v176 != -1 )
        {
          if ( (v6 = (int16_t)v119, v8 = dword_1AA204, !*(_WORD *)(dword_1AA204 + 58 * (int16_t)v119 + 10))
            || !v140 && dword_1A7454[3 * (int16_t)v119] > 0
            || (v44 = 12 * (int16_t)v119, *(int *)((char *)dword_1A745C + v44) < 10)
            || v138 > 1 )
          {
            v44 = v142;
            if ( *(_BYTE *)(v142 + 320) == 3 && !v186 )
            {
              v45 = *((uint16_t *)off_183558 + 360 * (int16_t)v119 + (int16_t)v176);
              if ( v140 > 0 )
                v45 = (v45 - __CFSHL__(v45 >> 31, 2)) >> 2;
              v46 = 10 * *(int16_t *)(dword_1AA204 + 58 * (int16_t)v119 + 2);
              if ( v45 / 2 < v46 )
                v46 = v45 / 2;
              v8 = v46 + v45;
              if ( (_WORD)v178 )
                v47 = 100;
              else
                v47 = 200;
              v6 = Random_1247A0(0x2BCu) + v47;
              v44 = v8 * (v138 + 64);
              if ( v6 < v44 )
                v182 = 1;
            }
          }
        }
        ServiceAudioTick_FE8BE(v44, v6, v8, (int16_t *)v10);
        v48 = (int)sub_D0C7F;
        v49 = 1;
        v50 = v139;
        qsort(v120, v139, 1, sub_D0C7F);   /* vlna 84: komparator z asm */
        v51 = v142;
        if ( *(_BYTE *)(v142 + 319) == 3 )
        {
          v48 = v139;
          while ( v182 )
          {
            v51 = v48--;
            if ( v51 <= 0 )
              break;
            v50 = (uint8_t*)colonies_192B18;
            v51 = IsColonyBlockaded_DF8C1((uint8_t*)colonies_192B18 + 361 * v120[v48]);
            if ( !(_BYTE)v51 )
            {
              v10 = (uint8_t*)colonies_192B18;
              v49 = (uint8_t*)colonies_192B18 + 361 * v120[v48];
              v51 = *(uint8_t *)(v49 + 240);
              v50 = ((int)*(uint8_t *)(v49 + 10) >> 3) + *(int16_t *)(v49 + 233) - v51;
              if ( (int16_t)v50 >= 13 )
              {
                v50 = 17 * (int16_t)v176;
                v51 = v50 + (uint8_t*)planets_1930D4;
                LOBYTE(v50) = planets_1930D4[*(int16_t *)(v49 + 2)].star;
                if ( (_BYTE)v50 == *(_BYTE *)(v51 + 2) )
                {
                  if ( *(_BYTE *)(v49 + 321) == 1 )
                  {
                    v182 = 0;
                  }
                  else
                  {
                    v52 = &v120[(int16_t)v48];
                    v53 = 361 * *v52;
                    --v139;
                    *(_WORD *)(v53 + (uint8_t*)colonies_192B18 + 277) = 11;
                    v49 = v139 - (int16_t)v48;
                    v50 = (int)&v120[(int16_t)v48 + 1];
                    v182 = 0;
                    v51 = memmove(v52, v50, v49);
                  }
                }
              }
            }
          }
        }
        ServiceAudioTick_FE8BE(v51, v50, v49, (int16_t *)v10);
        if ( v182 )
        {
          v54 = v142;
          if ( *(_BYTE *)(v142 + 320) == 3 )
          {
            v50 = (_WORD)v178 && Random_1247A0(5u) == 1;
            v54 = (uint8_t)byte_1A7234[3 * (int16_t)v119];
            if ( v50 >= v54 )
            {
              v48 = v139;
              v10 = v142 + 1301;
              while ( v182 )
              {
                v54 = v48--;
                if ( v54 <= 0 )
                  break;
                v50 = 361 * v120[v48];
                v54 = IsColonyBlockaded_DF8C1(v50 + (uint8_t*)colonies_192B18);
                if ( !(_BYTE)v54 )
                {
                  v49 = 361 * v120[v48] + (uint8_t*)colonies_192B18;
                  v54 = *(uint8_t *)(v49 + 240);
                  v50 = ((int)*(uint8_t *)(v49 + 10) >> 3) + *(int16_t *)(v49 + 233) - v54;
                  if ( (int16_t)v50 >= 20 )
                  {
                    v50 = *(int16_t *)(dword_1AA204 + 58 * (int16_t)v119 + 2) + 50;
                    v54 = Random_1247A0(0x64u);
                    if ( v54 > v50 )
                    {
                      CreateColonyShipDesign_564CD(v119, v10);
                      v49 = v120[v48];
                      v54 = sub_AF7B4((int16_t)v119, 5, v49);
                      v50 = (int16_t)v54;
                      if ( (int16_t)v54 == -1 )
                      {
                        v186 = 1;
                      }
                      else
                      {
                        v177 = -(v54 + 100);
                        ships_197F9C[(int16_t)v54].status = 6;
                        v55 = &v120[(int16_t)v48];
                        v56 = (uint8_t*)colonies_192B18 + 361 * *v55;
                        --v139;
                        *(_WORD *)(v56 + 277) = v177;
                        v49 = v139 - (int16_t)v48;
                        v165 = (int16_t)v48 + 1;
                        v50 = (int)&v120[v165];
                        v54 = memmove(v55, &v120[v165], v49);
                      }
                      v182 = 0;
                    }
                  }
                }
              }
            }
          }
        }
        ServiceAudioTick_FE8BE(0, v50, v49, (int16_t *)v10);
        v164 = (int16_t *)(v142 + 1301);
        v163 = 2 * v140 + 48;
        v158 = 2 * v140 + 35;
        v157 = 2 * v140 + 33;
        v173 = v141 + 1;
        v153 = v140 + 10;
        v170 = v142 + 806;
        v57 = 350 - 100 * v140;
        v152 = v140 * v140;
        v151 = 100 * v144;
        v162 = v163;
        v161 = 2 * v140 + 55;
        v160 = 2 * v140 + 45;
        v156 = 2 * v140 + 31;
        v171 = v57;
        v155 = v157;
        v154 = 2 * v140 + 30;
        while ( 1 )
        {
LABEL_116:
          if ( v139 <= 0 )
            goto LABEL_253;
          v150 = v139;
          v149 = v139 - 1;
          v148 = v120[v139 - 1];
          v58 = (_BYTE *)(361 * v148 + (uint8_t*)colonies_192B18);
          ServiceAudioTick_FE8BE(361 * v148, (int)v58, v57, (int16_t *)v10);
          v147 = v58;
          if ( v139 <= 0
            || *(_DWORD *)(v142 + 50) + *(int16_t *)(v142 + 178) >= *(_DWORD *)(v142 + 180)
            || *(int16_t *)(v142 + 178) >= 0
            || (uint8_t)v147[240] >= *(int16_t *)(v147 + 233) )
          {
            break;
          }
          v59 = (int16_t)v149;
          v60 = &v120[(int16_t)v149];
          colonies_192B18[*v60].buildQueue[0] = -37;
          v48 = (int)v120;
          v139 = v149;
          v57 = v149 - v59;
          memmove(v60, &v120[v59 + 1], v149 - v59);
          UpdateColony_E2A70(v148, v10);
        }
        v57 = 24;
        memset(&v122, 0, 24);
        if ( dword_1A745C[3 * (int16_t)v119] > 0 )
        {
          if ( *(_WORD *)(v142 + 804) )
          {
            if ( *(_BYTE *)(v142 + 1440) )
            {
              if ( !v186 )
              {
                v57 = dword_1A745C[3 * (int16_t)v119] + dword_1A7454[3 * (int16_t)v119];
                v122 = 1000 * dword_1A745C[3 * (int16_t)v119] / v57;
                if ( v140 > 0 )
                  v122 *= 2;
              }
            }
          }
        }
        if ( !*(_BYTE *)(7 * v148 + dword_1AA1EC + 5) )
        {
          if ( byte_1A724C[(int16_t)v119] )
          {
            if ( v143 <= 1 && *(_BYTE *)(v142 + 348) == 3 )
            {
              v123 = 100 * ((uint8_t)byte_1A724C[(int16_t)v119] + 5) - 200 * v143;
              if ( v140 > 0 )
                v123 /= v152;
            }
          }
        }
        if ( !*(_BYTE *)(dword_1AA1EC + 7 * v148 + 5) )
        {
          if ( byte_1A7285[2 * (int16_t)v119] )
          {
            if ( v144 < 8 )
            {
              v61 = 100 * ((uint8_t)byte_1A7285[2 * (int16_t)v119] + 10) - v151;
              v125 = v61;
              if ( v140 > 0 )
                v125 = v61 / v152;
            }
          }
        }
        v62 = 7 * v148;
        if ( !*(_BYTE *)(7 * v148 + dword_1AA1EC + 5) )
        {
          if ( byte_1A7275[2 * (int16_t)v119] )
          {
            v62 = v142;
            if ( *(_BYTE *)(v142 + 468) == 3 && !v186 )
            {
              v63 = 100 * ((uint8_t)byte_1A7275[2 * (int16_t)v119] + 5);
              v126 = v63;
              if ( v140 > 0 )
                v126 = (unsigned int)(3 * v63) >> 1;
            }
          }
        }
        if ( v140 )
          v127 = v171;
        else
          v127 = 333;
        v146 = 7 * v148;
        v159 = 7 * v149;
        v64 = 361 * v148;
        v168 = 361 * v148;
        while ( 2 )
        {
          ServiceAudioTick_FE8BE(v64, v62, v57, (int16_t *)v10);
          v62 = 6;
          v65 = sub_FE96F((int)&v122, 6);
          v66 = (int (*)(uint8_t *, uint8_t *))v48;
          v48 = v139 - 1;
          switch ( v65 )
          {
            case -1:
            case 5:
              --v139;
              goto LABEL_249;
            case 0:
              v48 = 6 * (int16_t)v119
                  + dword_1AA1F8
                  + 49 * planets_1930D4[*((int16_t *)v147 + 1)].star
                  + 1;
              v67 = ((int)(uint8_t)v147[10] >> 3) + *(int16_t *)(v147 + 233);
              v180 = 0;
              v181 = 0;
              v68 = (uint8_t)v147[240];
              v183 = 0;
              v69 = (int16_t)(v67 - v68);
              if ( *(int16_t *)(v142 + 178) > 5 && *(int *)(v142 + 50) > 50 )
              {
                v70 = ISqrt_134C92(*(int16_t *)(v142 + 178));
                v71 = ISqrt_134C92(*(_DWORD *)(v142 + 50));
                v69 += v70 + ISqrt_134C92(v71);
              }
              v57 = 18;
              memset(&v128, 0, 18);
              if ( *(int16_t *)(v142 + 900) <= v69 * v154 )
              {
                v128 = 2;
                if ( *(int16_t *)(v142 + 999) <= v69 * v155 )
                {
                  v129 = 16;
                  v128 = 1;
                  if ( !v147[351] )
                  {
                    if ( *(_BYTE *)(v142 + 448) == 3 )
                    {
                      v57 = v69 * v156;
                      if ( (int16_t)GetBuildItemCost_E0DD6((char *)colonies_192B18, 41) <= v57 )
                      {
                        v136 = 8 * *(uint8_t *)(v159 + dword_1AA1EC + 5)
                             + 8 * *(uint8_t *)(v48 + 2)
                             + 4 * *(uint8_t *)(v48 + 1)
                             + 2 * *(uint8_t *)v48
                             + 8;
                        v72 = *(_WORD *)(v142 + 58);
                        v183 = 1;
                        if ( v72 < *(int16_t *)(v142 + 60) )
                          v136 += 2 * (*(_WORD *)(v142 + 60) - *(_WORD *)(v142 + 58));
                      }
                    }
                    if ( !v147[318] )
                    {
                      if ( *(_BYTE *)(v142 + 306) == 3 )
                      {
                        v57 = v69 * v157;
                        if ( (int16_t)GetBuildItemCost_E0DD6((char *)colonies_192B18, 8) <= v57 )
                        {
                          v135 = 10 * *(uint8_t *)(v159 + dword_1AA1EC + 5)
                               + 10 * *(uint8_t *)(v48 + 2)
                               + 3 * *(uint8_t *)v48
                               + 10
                               + 5 * *(uint8_t *)(v48 + 1);
                          v73 = *(_WORD *)(v142 + 58);
                          v181 = 1;
                          if ( v73 < *(int16_t *)(v142 + 60) )
                            v135 += 2 * (*(_WORD *)(v142 + 60) - *(_WORD *)(v142 + 58));
                        }
                      }
                      if ( !v147[350] && *(_BYTE *)(v142 + 447) == 3 )
                      {
                        v57 = v69 * v158;
                        if ( (int16_t)GetBuildItemCost_E0DD6((char *)colonies_192B18, 40) <= v57 )
                        {
                          v134 = 10 * *(uint8_t *)(v159 + dword_1AA1EC + 5)
                               + 10 * *(uint8_t *)(v48 + 2)
                               + 6 * *(uint8_t *)(v48 + 1)
                               + 4 * *(uint8_t *)v48
                               + 12;
                          v74 = *(_WORD *)(v142 + 58);
                          v180 = 1;
                          if ( v74 < *(int16_t *)(v142 + 60) )
                            v134 += 2 * (*(_WORD *)(v142 + 60) - *(_WORD *)(v142 + 58));
                        }
                      }
                    }
                  }
                }
              }
              if ( sub_E5275(v147) )
              {
                v57 = 56 * (int16_t)v119;
                if ( *(int *)((char *)dword_1A72B8 + v57) >= 2 && v69 * v160 >= *(int16_t *)(v142 + 1098) )
                {
                  v10 = 5;
                  v130 = 32;
                  v129 = (uint16_t)v129 / 5u;
                  if ( dword_1A72B8[14 * (int16_t)v119] >= 3 && v69 * v161 >= *(int16_t *)(v142 + 1197) )
                  {
                    v131 = 64;
                    v130 = 5;
                    if ( *(_BYTE *)(v142 + 465) == 3
                      && dword_1A72B8[14 * (int16_t)v119] >= 4
                      && *(int16_t *)(v142 + 1296) <= v69 * v162 )
                    {
                      v132 = 100;
                    }
                    if ( *(_BYTE *)(v142 + 334) == 3 )
                    {
                      v57 = 56 * (int16_t)v119;
                      if ( *(int *)((char *)dword_1A72B8 + v57) >= 5 )
                      {
                        if ( !v121[47] )
                          sub_56460(v119, (char *)v121);
                        if ( v121[47] <= v163 * v69 )
                          v133 = 150;
                      }
                    }
                  }
                }
              }
              else
              {
                if ( v180 )
                  v134 += 7 * *(uint8_t *)(v146 + dword_1AA1EC + 5) + 2;
                if ( v181 )
                  v135 += 6 * *(uint8_t *)(v146 + dword_1AA1EC + 5) + 2;
                if ( v183 )
                  v136 += 5 * *(uint8_t *)(v146 + dword_1AA1EC + 5) + 2;
              }
              if ( dword_1A7454[3 * (int16_t)v119] && Random_1247A0(5u) == 1 )
                v128 = 0;
              v75 = RandomWeightedIndex_FE92D((const uint16_t *)&v128, 9);
              v62 = v139 - 1;
              v166 = v139 - 1;
              if ( v75 < 5 )
              {
                if ( v75 < -1 )
                  goto LABEL_249;
                if ( v75 <= -1 )
                  goto LABEL_203;
                v62 = v75;
                v76 = sub_AF7B4((int16_t)v119, v75, v148);
                v10 = (int16_t)v76;
                v57 = v76;
                if ( (int16_t)v76 != -1 )
                {
                  v10 = (uint8_t*)(intptr_t)(129 * (int16_t)v76);
                  *(_BYTE *)((intptr_t)v10 + ((uint8_t*)ships_197F9C) + 100) = 6;
                  v177 = -(v76 + 100);
                  v77 = (int16_t)v149;
                  v78 = &v120[(int16_t)v149];
                  colonies_192B18[*v78].buildQueue[0] = v177;
                  v139 = v166;
                  v48 = (int)&v120[v77 + 1];
                  v62 = v48;
                  memmove(v78, v48, v166 - v77);
                  v57 = 12 * (int16_t)v119;
                  v79 = (int)((intptr_t)v10 + ((uint8_t*)ships_197F9C));
LABEL_206:
                  v80 = sub_CFAE5((uint8_t *)(intptr_t)v79);   /* wave 182: result was dropped */
                  *(int *)((char *)dword_1A745C + v57) -= v80;
                  goto LABEL_249;
                }
              }
              else
              {
                if ( v75 > 5 )
                {
                  if ( v75 < 7 )
                  {
                    v86 = (int16_t)v149;
                    v87 = &v120[(int16_t)v149];
                    colonies_192B18[*v87].buildQueue[0] = 40;
                    v139 = v166;
                    memmove(v87, &v120[v86 + 1], v166 - v86);
                    v88 = 3 * (int16_t)v119;
                    v57 = *(uint8_t *)(v48 + 1) + *(uint8_t *)v48;
                    v89 = 2 * *(uint8_t *)(v48 + 2);
                  }
                  else if ( v75 <= 7 )
                  {
                    v90 = (int16_t)v149;
                    v91 = &v120[(int16_t)v149];
                    colonies_192B18[*v91].buildQueue[0] = 8;
                    v139 = v166;
                    memmove(v91, &v120[v90 + 1], v166 - v90);
                    v88 = 3 * (int16_t)v119;
                    v57 = 2 * *(uint8_t *)(v48 + 1) + *(uint8_t *)v48;
                    v89 = 3 * *(uint8_t *)(v48 + 2);
                  }
                  else
                  {
                    if ( v75 != 8 )
                    {
LABEL_249:
                      v64 = v139;
                      if ( v139 != v150 )
                        goto LABEL_116;
                      continue;
                    }
                    v92 = (int16_t)v149;
                    v93 = &v120[(int16_t)v149];
                    colonies_192B18[*v93].buildQueue[0] = 41;
                    v139 = v166;
                    memmove(v93, &v120[v92 + 1], v166 - v92);
                    v88 = 3 * (int16_t)v119;
                    v57 = *(uint8_t *)v48 + 4 * *(uint8_t *)(v48 + 1);
                    v89 = 6 * *(uint8_t *)(v48 + 2);
                  }
                  v62 = v57 + v89;
                  dword_1A745C[v88] -= v62;
                  goto LABEL_249;
                }
                v57 = (int16_t)v148;
                v119 = (int)v164;
                qmemcpy(v164, v121, 0x63u);
                v10 = v119;
                v48 = (int16_t)v119;
                v81 = sub_AF7B4((int16_t)v119, 5, v57);
                v62 = v81;
                if ( (int16_t)v81 != -1 )
                {
                  v82 = 129 * (int16_t)v81;
                  v10 = -(v81 + 100);
                  *(_BYTE *)(v82 + ((uint8_t*)ships_197F9C) + 100) = 6;
                  v83 = (int16_t)v149;
                  v84 = &v120[(int16_t)v149];
                  v165 = 361 * *v84;
                  *(_WORD *)(v165 + (uint8_t*)colonies_192B18 + 277) = v10;
                  v139 = v166;
                  v85 = v166 - v83;
                  v165 = v83 + 1;
                  v62 = (int)&v120[v83 + 1];
                  memmove(v84, v62, v85);
                  v57 = 12 * (int16_t)v119;
                  v79 = v82 + ((uint8_t*)ships_197F9C);
                  goto LABEL_206;
                }
              }
              v186 = 1;
LABEL_203:
              v122 = 0;
              goto LABEL_249;
            case 1:
              if ( (uint8_t)IsColonyBlockaded_DF8C1((int)v147) || (int16_t)sub_CFEDC((int)v147) < 12 )
              {
                v123 = 0;
              }
              else
              {
                v94 = (int16_t)v149;
                v95 = &v120[(int16_t)v149];
                v96 = 361 * *v95;
                v139 = v48;
                v48 -= (int16_t)v149;
                *(_WORD *)(v96 + (uint8_t*)colonies_192B18 + 277) = -15;
                v62 = (int)&v120[v94 + 1];
                v57 = v48;
                memmove(v95, v62, v48);
                ++v143;
                --byte_1A724C[(int16_t)v119];
              }
              goto LABEL_249;
            case 2:
              v137 = planets_1930D4[*(int16_t *)(v168 + (uint8_t*)colonies_192B18 + 2)].star;
              v167 = *v141 - 1;
              v145 = &v141[3 * v167];
              v62 = (int)&v173[3 * v167];
              LOBYTE(v48) = 0;
              v172 = v62;
              v174 = (int)&v173[3 * v167 + 3];
              while ( !(_BYTE)v48 && v167 >= 0 )
              {
                HIWORD(v62) = HIWORD(v145);
                LOWORD(v62) = v145[1];
                v97 = ((uint8_t*)ships_197F9C) + 129 * (int16_t)v62;
                v57 = *(int16_t *)(v97 + 101);
                if ( v57 == v137 && (*(_BYTE *)(v97 + 16) < 2u || sub_E5275(v147)) )
                {
                  v169 = (int16_t *)(129 * (int16_t)v62 + ((uint8_t*)ships_197F9C));
                  v98 = *((_BYTE *)v169 + 16);
                  if ( v98 == 5 )
                  {
                    if ( !v121[47] )
                      sub_56460(v119, (char *)v121);
                    v99 = v121;
                  }
                  else
                  {
                    v99 = (int16_t *)(99 * v98 + v170);
                  }
                  v62 = (int)v169;
                  v57 = sub_D108B(v119, (int)v169, (int)v99);
                  v175 = v57;
                  if ( (int16_t)v57 <= v99[47] )
                  {
                    v62 = (int16_t)v57;
                    if ( (int16_t)v57 <= v153
                                       * (int16_t)(((int)(uint8_t)v147[10] >> 3)
                                                 + *(_WORD *)(v147 + 233)
                                                 - (uint8_t)v147[240]) )
                    {
                      v100 = v169[58];
                      if ( v100 != -1 )
                      {
                        UnassignLeader_944A3(v100, v10);
                        v169[58] = -1;
                      }
                      v101 = v175;
                      v119 = (int)v169;
                      qmemcpy(v169, v99, 0x63u);
                      v10 = v119;
                      *(_WORD *)(v119 + 94) = v101;
                      v102 = (int16_t)v149;
                      v103 = -((v10 - ((uint8_t*)ships_197F9C)) / 129 + 100);
                      v104 = &v120[(int16_t)v149];
                      *(_BYTE *)(v10 + 100) = 4;
                      v105 = 361 * *v104;
                      --v139;
                      *(_WORD *)(v105 + (uint8_t*)colonies_192B18 + 277) = v103;
                      v48 = v139 - v102;
                      memmove(v104, &v120[v102 + 1], v139 - v102);
                      v106 = v141;
                      --*v141;
                      v57 = 6 * (*v106 - v167);
                      v62 = v174;
                      LOBYTE(v48) = 1;
                      memmove(v172, v174, v57);
                    }
                  }
                }
                v145 -= 3;
                v172 -= 6;
                v174 -= 6;
                --v167;
              }
              if ( !(_BYTE)v48 )
                v124 = 0;
              goto LABEL_249;
            case 3:
              if ( (uint8_t)IsColonyBlockaded_DF8C1((int)v147) || (int16_t)sub_CFEDC((int)v147) < 15 )
              {
                v125 = 0;
              }
              else
              {
                v107 = (int16_t)v149;
                v108 = &v120[(int16_t)v149];
                v109 = 361 * *v108;
                v139 = v48;
                *(_WORD *)(v109 + (uint8_t*)colonies_192B18 + 277) = -7;
                v110 = (int (*)(uint8_t *, uint8_t *))v48;
                v48 = (int)v120;
                v57 = (int)v110 - v107;
                v62 = (int)&v120[v107 + 1];
                memmove(v108, v62, v57);
                --byte_1A7285[2 * (int16_t)v119];
              }
              goto LABEL_249;
            case 4:
              if ( (uint8_t)IsColonyBlockaded_DF8C1((int)v147) || (int16_t)sub_CFEDC((int)v147) < 14 )
                goto LABEL_247;
              if ( v147[332] )
              {
                v57 = (int16_t)v148;
                CreateTransportDesign_5663E(v119, (int)v164);
                v111 = sub_AF7B4((int16_t)v119, 5, v57);
                v62 = v111;
                if ( (int16_t)v111 == -1 )
                {
                  v186 = 1;
LABEL_247:
                  v126 = 0;
                }
                else
                {
                  ships_197F9C[(int16_t)v111].status = 6;
                  v177 = -(v111 + 100);
                  v112 = (int16_t)v149;
                  v113 = &v120[(int16_t)v149];
                  v114 = (uint8_t*)colonies_192B18 + 361 * *v113;
                  v10 = v177;
                  v139 = v48;
                  *(_WORD *)(v114 + 277) = v177;
                  v115 = (int (*)(uint8_t *, uint8_t *))v48;
                  v48 = (int)v120;
                  v57 = (int)v115 - v112;
                  v62 = (int)&v120[v112 + 1];
                  memmove(v113, v62, v57);
                  --byte_1A7275[2 * (int16_t)v119];
                }
              }
              else
              {
                v116 = (int16_t)v149;
                v117 = &v120[(int16_t)v149];
                v118 = 361 * *v117;
                v139 = v48;
                v48 -= (int16_t)v149;
                *(_WORD *)(v118 + (uint8_t*)colonies_192B18 + 277) = 22;
                v62 = (int)&v120[v116 + 1];
                v57 = v48;
                memmove(v117, v62, v48);
                --byte_1A7275[2 * (int16_t)v119];
              }
              goto LABEL_249;
            default:
              v48 = (int)v66;
              goto LABEL_249;
          }
        }
      }
      v9 -= 361;
      v11 = (uint8_t*)colonies_192B18 + v9;
      v10 -= 7;
      LOWORD(v6) = *(char *)((uint8_t*)colonies_192B18 + v9);
      --v8;
      if ( (_WORD)v6 == (_WORD)v119 && !*(_BYTE *)(v11 + 6) )
      {
        if ( *(_BYTE *)(v11 + 10) )
        {
          v165 = 361;
          v6 = v9 % 361;
          v12 = IsEvent25AtColony_2341E(v9 / 361);
          if ( !v12 )
            break;
        }
      }
    }
    ServiceAudioTick_FE8BE(v12, v6, v8, (int16_t *)v10);
    if ( (uint8_t)IsColonyBlockaded_DF8C1(v11) || *(_BYTE *)(v10 + dword_1AA1EC + 5) || v184 )
      break;
LABEL_28:
    v15 = *(_WORD *)(v11 + 277);
    if ( v15 < 0xFFFEu )
    {
      v16 = v15 == 0xFFFD;
      goto LABEL_31;
    }
    if ( v15 == 0xFFFF )
    {
      v16 = 1;
LABEL_31:
      if ( v16 )
        goto LABEL_35;
    }
    else
    {
      v185 = 1;
LABEL_35:
      v17 = v139;
      *(_WORD *)(v11 + 277) = -38;
      ++v139;
      v120[v17] = v8;
    }
  }
  v13 = *(int16_t *)(v11 + 277);
  v179 = 0;
  if ( v13 > -100 )
  {
    v14 = *(_WORD *)(v11 + 277);
    if ( v14 < 0xFFF9u )
      goto LABEL_26;
    if ( v14 > 0xFFFCu )
    {
      if ( v14 != 0xFFFE )
        goto LABEL_26;
      v185 = 1;
    }
  }
  else
  {
    v6 = ((uint8_t*)ships_197F9C);
    if ( !*(_BYTE *)(((uint8_t*)ships_197F9C) - 129 * (v13 + 100) + 17) )
      goto LABEL_26;
  }
  v179 = 1;
LABEL_26:
  if ( v179 )
  {
    v6 = 0;
    RemoveBuildQueueItem_B1E19(v8, 0);
  }
  goto LABEL_28;
}
#undef v122
#undef v123
#undef v124
#undef v125
#undef v126
#undef v127
#undef v128
#undef v129
#undef v130
#undef v131
#undef v132
#undef v133
#undef v134
#undef v135
#undef v136
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 183558: using guessed type _UNKNOWN *off_183558;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199996: using guessed type int16_t numColonies_199996;
// 1A72B8: using guessed type int dword_1A72B8[];
// 1A7454: using guessed type int dword_1A7454[];
// 1A745C: using guessed type int dword_1A745C[22];
// 1AA1C4: using guessed type int dword_1AA1C4;
// 1AA1D8: using guessed type int dword_1AA1D8;
// 1AA1EC: using guessed type int dword_1AA1EC;
// 1AA1F8: using guessed type int dword_1AA1F8;
// 1AA204: using guessed type int dword_1AA204;


//----- (000D2754) --------------------------------------------------------
void sub_D2754(int a1)
{
  uint16_t v1; // dx

  if ( !*(_BYTE *)(a1 + 6) )
  {
    if ( *(_BYTE *)(a1 + 10) )
    {
      v1 = *(_WORD *)(a1 + 277);
      if ( v1 >= 0xFFDAu && (v1 <= 0xFFDAu || v1 >= 0xFFFDu) )
        sub_D0B08((char *)a1);
    }
  }
}


//----- (000D2783) --------------------------------------------------------
void sub_D2783(char *a1, int a2)
{
  if ( !g_orion150 )   /* 1.50 D2797: nop */
    UpdateColony_E2A70((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361, a2);
  sub_D0B08(a1);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D27A7) --------------------------------------------------------
int sub_D27A7(int a1, _BYTE *a2)
{
  int v4; // ebx
  int16_t v5; // di
  int16_t v6; // ax
  int16_t v7; // di
  int16_t v8; // ax
  int v9; // eax
  int16_t v10; // di
  _BOOL1 v11; // al
  int16_t v12; // dx
  uint8_t v13; // al
  int v14; // eax
  int v15; // ebx
  int v16; // eax
  uint8_t v17; // al
  int v18; // eax
  int v19; // eax
  uint8_t v20; // al
  int v21; // eax
  int v22; // ebx
  int v23; // ebx
  int v25; // [esp+4h] [ebp-10h]
  int16_t v26; // [esp+8h] [ebp-Ch]
  _BOOL1 v27; // [esp+Ch] [ebp-8h]
  _BOOL1 v28; // [esp+10h] [ebp-4h]

  v4 = 0;
  if ( *(_BYTE *)(a1 + 4) != 3 )
    goto LABEL_58;
  if ( a2[282] == 3 )
    v5 = 5;
  else
    v5 = 0;
  v6 = (int16_t)sub_E0B4F((int16_t *)a1, (int)((uint8_t*)a2 - (uint8_t*)players_197F98) / 3753);   /* wave 182: 0xD27E8 cwde / add edi, eax */
  v7 = v6 + v5;
  if ( a2[2220] || g_orion150 )   /* 1.50 D27F7: jmp */
    v8 = sub_E0A14(*(uint8_t *)(a1 + 5));
  else
    v8 = 0;
  v26 = v7 + v8;
  v9 = *(uint8_t *)(a1 + 10);
  v10 = (uint8_t)byte_DD4B5[v9];
  v25 = v26 * ((uint8_t)byte_DD4B5[v9] + 1) / 3;
  v11 = *(_BYTE *)(a1 + 8) == 5 || *(_BYTE *)(a1 + 8) == 6;
  v28 = v11;
  v12 = *(uint8_t *)(a1 + 11);
  v27 = a2[410] == 3;
  if ( !*(_BYTE *)(a1 + 11) )
    v12 = a2[308] == 3;
  if ( g_orion150 && v12 && !*(_BYTE *)(a1 + 11) )   /* 1.50 0D286A: sub_1E2C61 - byte 23CDDD */
    v12 = *Hook150_Eseg(0x23CDDD);
  v13 = a2[2208];
  if ( v13 >= 0x32u )
  {
    if ( v13 <= 0x32u )
    {
      v15 = 70 * v10;
      v14 = 3 * (int16_t)v25;
    }
    else
    {
      if ( v13 < 0x64u )
        goto LABEL_27;
      if ( v13 <= 0x64u )
      {
        v15 = 65 * v10;
        v14 = 4 * (int16_t)v25;
      }
      else
      {
        if ( v13 != 0xCE )
          goto LABEL_27;
        v14 = 80 * v10;
        v15 = (int16_t)v25;
      }
    }
LABEL_26:
    v4 = v14 + v15;
    goto LABEL_27;
  }
  if ( !v13 )
  {
    v15 = 75 * v10;
    v14 = 2 * (int16_t)v25;
    goto LABEL_26;
  }
LABEL_27:
  if ( !a2[2225] )
  {
    if ( a2[2224] )
      v16 = (g_orion150 ? 38 : 75) * v12;   /* 1.50 D28DC: 26h */
    else
      v16 = (g_orion150 ? 75 : 150) * v12;   /* 1.50 D28E4: 4Bh */
    v4 += v16;
  }
  v17 = *(_BYTE *)(a1 + 15);
  if ( v17 < 6u )
  {
    if ( v17 >= 4u )
    {
      if ( v17 > 4u )
        v4 += 2560;
      else
        v4 += 1280;
    }
  }
  else if ( v17 >= 0xAu )
  {
    if ( v17 <= 0xAu )
    {
      v4 += 640;
    }
    else if ( v17 == 11 )
    {
      v4 += 1600;
    }
  }
  v18 = v26 * v4 * ((uint8_t)byte_DD4B5[*(uint8_t *)(a1 + 10)] + 7) / 10;
  v4 = v18;
  if ( !v28 || !a2[2219] )
  {
    v19 = v18 * (100 - ((int)*((uint8_t *)&word_DD4BA + *(uint8_t *)(a1 + 8)) >> 2)) / 100;
    v4 = v19;
    if ( v28 )
      v4 = (3 * v19 - (__CFSHL__((3 * v19) >> 31, 2) + 4 * ((3 * v19) >> 31))) >> 2;
  }
  v20 = *(_BYTE *)(a1 + 6);
  if ( !v20 )
  {
    if ( a2[2217] )
      goto LABEL_58;
LABEL_52:
    v21 = v4 * (v27 + 18);
    v22 = 20;
LABEL_57:
    v4 = v21 / v22;
    goto LABEL_58;
  }
  if ( v20 <= 1u )
  {
    if ( !a2[2217] )
      goto LABEL_58;
    goto LABEL_52;
  }
  if ( v20 == 2 && !a2[2218] )
  {
    v21 = v4 * (v27 + 4);
    v22 = 6;
    goto LABEL_57;
  }
LABEL_58:
  v23 = (v4 - (__CFSHL__(v4 >> 31, 6) + (v4 >> 31 << 6))) >> 6;
  if ( v23 >= 0xFFFF )
    return 0xFFFF;
  return v23;
}
// DD4BA: using guessed type int16_t word_DD4BA;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000D2A08) --------------------------------------------------------
int16_t sub_D2A08(uint8_t *a1)
{
  int16_t v2; // di
  int16_t v3; // si
  unsigned int v4; // eax
  int16_t v5; // si
  int16_t v6; // ax
  int v8; // edx
  _BYTE v9[8]; // [esp+0h] [ebp-8h] BYREF

  memset(v9, 0, sizeof(v9));
  v2 = 0;
  v3 = a1[10];
  while ( v3 > 0 )
  {
    v4 = *(_DWORD *)&a1[4 * --v3 + 12] & 0xF;
    if ( v4 < 8 )
    {
      ++v2;
      ++v9[v4];
    }
  }
  v5 = numPlayers_199998 - 1;
  v6 = numPlayers_199998 - 1;
  while ( v6 > 0 )
  {
    if ( v9[v5] < v9[--v6] )
      v5 = v6;
  }
  if ( v2 < 2 * (uint8_t)v9[v5] )
    return v5;
  v8 = (char)*a1;
  if ( v2 >= 3 * (uint8_t)v9[v8] && v9[v5] && v9[v5] != v9[v8] )
    return v5;
  else
    return (char)*a1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000D2AA9) --------------------------------------------------------
char sub_D2AA9( int a1, int a2, int a3)
{
  char v5; // cl
  int v6; // eax
  int v7; // eax
  int v8; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = 0;
  v6 = CalcStarDistance_EBEB7(a2, a1);   /* wave 182: result was dropped */
  if ( v6 <= a3 )
    return 1;
  v7 = stars_19306C[a2].wormhole;
  if ( v7 != -1 )
  {
    v8 = CalcStarDistance_EBEB7(v7, a1);   /* wave 182: result was dropped */
    if ( v8 <= a3 )
      return 1;
  }
  return v5;
}
// 19306C: using guessed type int stars_19306C;


//----- (000D2AEA) --------------------------------------------------------
int sub_D2AEA(char *a1, int a2)
{
  int v3; // edi
  int v4; // ebx
  int v5; // eax
  int v6; // edx
  int v7; // [esp+0h] [ebp-2Ch]
  int v8; // [esp+4h] [ebp-28h]
  int v9; // [esp+8h] [ebp-24h]
  int v10; // [esp+14h] [ebp-18h]
  int v11; // [esp+18h] [ebp-14h]
  int v12; // [esp+1Ch] [ebp-10h]
  int v13; // [esp+20h] [ebp-Ch]
  int v14; // [esp+24h] [ebp-8h]
  int v15; // [esp+28h] [ebp-4h]

  v3 = 0;
  if ( difficulty_199CB0 )
  {
    v4 = *a1;
    v5 = (uint8_t*)players_197F98 + 3753 * v4;
    if ( *(_BYTE *)(v5 + 284) != 3 )
    {
      v10 = *(int16_t *)(v5 + 804);
      v7 = planets_1930D4[*((int16_t *)a1 + 1)].star;
      if ( v4 == ((uint8_t*)a2 - (uint8_t*)players_197F98) / 3753 )
      {
        v15 = numStars_19999A;
        v9 = 113 * numStars_19999A;
        v11 = 49 * numStars_19999A;
        while ( v15 > 0 )
        {
          v9 -= 113;
          v11 -= 49;
          --v15;
          if ( *(_BYTE *)(v9 + ((uint8_t*)stars_19306C) + 22) != 6 && sub_D2AA9(v15, v7, v10) )
          {
            if ( (~(1 << *a1) & *(uint8_t *)(v9 + ((uint8_t*)stars_19306C) + 56)) != 0 )
              v6 = 120;
            else
              v6 = 80;
            v3 = v6 / *(uint8_t *)(dword_1AA1F8 + v11 + 6 * *a1 + 5) + (uint16_t)v3;
          }
        }
      }
      else
      {
        v8 = numStars_19999A;
        v12 = 113 * numStars_19999A;
        v13 = 10000;
        v14 = 49 * numStars_19999A;
        while ( v8 > 0 )
        {
          v12 -= 113;
          --v8;
          v14 -= 49;
          if ( sub_D2AA9(v8, v7, v10) )
          {
            if ( (((int)*(uint8_t *)(v12 + ((uint8_t*)stars_19306C) + 56) >> (((uint8_t*)a2 - (uint8_t*)players_197F98) / 3753)) & 1) != 0 )
            {
              v3 = 100 / *(uint8_t *)(v14 + dword_1AA1F8 + 6 * *a1 + 5) + (uint16_t)v3;
              if ( *(uint8_t *)(v14 + dword_1AA1F8 + 6 * *a1 + 5) < v13 )
                v13 = *(uint8_t *)(v14 + dword_1AA1F8 + 6 * *a1 + 5);
            }
          }
        }
        if ( (uint16_t)v3 )   /* D2C84 test di, di / 400 / var_C */
          v3 = 400 / v13 + (uint16_t)v3;
      }
    }
  }
  return (uint16_t)v3;   /* wave 183: D2C97 mov eax, edi (was dropped) */
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1F8: using guessed type int dword_1AA1F8;


//----- (000D2CAE) --------------------------------------------------------
/* wave 183: rewritten from asm D2CAE-D3029 - Hex-Rays kept only the calls and
   dropped the whole value formula; the result (colony value for player a2,
   0..0xFFFF) fills off_183554 in sub_D302E and through it the AI star choice */
int sub_D2CAE(int a1, int a2)
{
  uint8_t *col = (uint8_t *)(intptr_t)a1;                                       /* esi */
  uint8_t *pl = (uint8_t *)(intptr_t)a2;                                        /* var_24 */
  int pidx = (int)(((uint8_t*)a2 - (uint8_t*)players_197F98) / 3753);             /* var_8 */
  uint8_t *planet = (uint8_t*)planets_1930D4 + 17 * *(int16_t *)(col + 2);        /* edi */
  int owner = *(uint8_t *)(7 * (((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) + dword_1AA1EC);   /* bx */
  uint8_t *opl = (uint8_t*)players_197F98 + 3753 * owner;                          /* var_C */
  int m1, m2, avg, gas, r1, r2, r3, v, w = 0, s;
  int8_t ah;

  m1 = (int16_t)sub_E0B4F((int16_t *)planet, owner);
  m2 = (int16_t)sub_E0B4F((int16_t *)planet, pidx);
  avg = (m1 + m2 + 1) / 2;                                                       /* var_10 */
  gas = planet[8] == 5 || planet[8] == 6;                                        /* var_4 */
  if ( col[6] )
    return (uint16_t)sub_D2AEA((char *)col, a2);   /* D2D63, eax of sub_D2AEA */
  r1 = (int16_t)sub_DE0C6((char *)col, pidx, owner, 0) / 2;                      /* var_18 */
  r2 = (int16_t)sub_DED47((char *)col, pidx, owner, 0);                          /* var_14 */
  r3 = (int16_t)sub_DFE77((char *)col, pidx, owner, 0);
  v = r2 + r3;
  if ( opl[0x8B1] )
    v *= 6;
  else if ( opl[0x8B0] )
    v = (r3 + r1 + r2) * 4;
  else
    v = 3 * v + 6 * r1;
  switch ( pl[0x8A0] )   /* var_28 stays as it was for other values (uninitialized in the original) */
  {
    case 0:    w = col[10] * 90 + avg * 10; break;
    case 50:   w = col[10] * 85 + avg * 15; break;
    case 100:  w = col[10] * 80 + avg * 20; break;
    case 0xCE: w = col[10] * 95 + avg * 5;  break;
    default: break;
  }
  v *= w;
  v = (avg + 100 - col[10]) * v / 100;
  if ( !gas || !opl[0x8AB] )
  {
    v = (100 - ((uint8_t *)&word_DD4BA)[planet[8]] / 4) * v / 100;
    if ( gas )
      v = 3 * v / 4;
  }
  if ( (int16_t)(int8_t)col[0] != (int16_t)pidx || !col[0x14F] )
  {
    ah = pl[0x19A] == 3;
    if ( planet[6] == 0 ? !opl[0x8A9] : planet[6] == 1 ? opl[0x8A9] != 0 : 0 )
      v = (ah + 12) * v / 16;
    else if ( planet[6] == 2 && !opl[0x8AA] )
      v = (ah + 6) * v / 12;
  }
  if ( col[0x13F] )
  {
    switch ( *(int8_t *)((uint8_t*)players_197F98 + 3753 * (int8_t)col[0] + 0x89F) / 2 )
    {
      case 0: v = 3 * v / 2; break;
      case 1: v = 4 * v / 3; break;
      case 2: v = 6 * v / 5; break;
      default: break;
    }
  }
  if ( planet[15] == 4 )
    v += 1000;
  else if ( planet[15] == 5 )
    v += 2000;
  v /= 64;
  if ( (uint8_t)difficulty_199CB0 >= 2u )
  {
    s = (uint16_t)sub_D2AEA((char *)col, a2);
    v += s / 8;
    if ( v < s )
      v = s;
  }
  if ( v >= 0xFFFF )
    v = 0xFFFF;
  return v;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1EC: using guessed type int dword_1AA1EC;


//----- (000D302E) --------------------------------------------------------
void sub_D302E()
{
  int v0 = 0; // ebx
  int16_t v1; // si
  _WORD *v2; // eax
  int v3; // edx
  int v4; // ecx
  int16_t v5; // dx
  int v6; // eax
  int16_t v7; // ax
  int v8; // [esp+8h] [ebp-4h]

  HIWORD(v0) = 0;
  memset(off_183554, 0, 5760);
  LOWORD(v0) = numPlayers_199998;
  while ( (int16_t)v0 > 0 )
  {
    v1 = numPlanets_1999A2;
    --v0;
    while ( v1 > 0 )
    {
      v8 = 17 * --v1;
      v2 = (_WORD *)(v8 + (uint8_t*)planets_1930D4);
      v3 = (int)*(uint8_t *)(dword_1AA200 + *(uint8_t *)(v8 + (uint8_t*)planets_1930D4 + 2)) >> v0;
      if ( (v3 & 1) != 0 )
      {
        LOWORD(v3) = *v2;
        ServiceAudioTick_FE8BE((int)v2, v3, v0, (int16_t *)v1);
        if ( (int16_t)v3 == -1 )
        {
          v4 = 720 * (int16_t)v0;
          v5 = sub_D27A7(v8 + (uint8_t*)planets_1930D4, (_BYTE *)(3753 * (int16_t)v0 + (uint8_t*)players_197F98));
          v6 = (int)off_183554;
        }
        else
        {
          v7 = (int16_t)sub_D2CAE((int)(intptr_t)(361 * (int16_t)v3 + (uint8_t*)colonies_192B18), (int)(intptr_t)((uint8_t*)players_197F98 + 3753 * (int16_t)v0));   /* wave 183: D30F9 mov edx, eax */
          v5 = v7;
          v6 = 720 * (int16_t)v0;
          v4 = (int)off_183554;
        }
        *(_WORD *)(2 * v1 + v4 + v6) = v5;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD2AA2 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 183554: using guessed type _UNKNOWN *off_183554;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1AA200: using guessed type int dword_1AA200;


//----- (000D3125) --------------------------------------------------------
void sub_D3125()
{
  int v0; // ebx
  int16_t *v1; // edi
  int v2; // esi
  int v3; // ecx
  int v4; // edx
  int v5; // edx
  int v6; // eax
  int16_t *v7; // edx
  int v8; // ecx
  _WORD *v9; // ecx
  int16_t v10; // ax
  int v11; // [esp+0h] [ebp-34h]
  int v12; // [esp+4h] [ebp-30h]
  int v13; // [esp+Ch] [ebp-28h]
  int v14; // [esp+10h] [ebp-24h]
  int v15; // [esp+14h] [ebp-20h]
  int v16; // [esp+18h] [ebp-1Ch]
  int v17; // [esp+1Ch] [ebp-18h]
  int v18; // [esp+20h] [ebp-14h]
  int v19; // [esp+28h] [ebp-Ch]

  memset(off_183558, 0, 5760);
  v19 = numPlayers_199998;
LABEL_22:
  if ( v19 <= 0 )
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD2AA2 je epilog funkce */
  --v19;
  v0 = 720 * v19;
  v1 = (int16_t *)numPlanets_1999A2;
  v17 = 17 * numPlanets_1999A2;
  v2 = 2 * numPlanets_1999A2;
  while ( 1 )
  {
    while ( 1 )
    {
      do
      {
        if ( (int)v1 <= 0 )
          goto LABEL_22;
        v2 -= 2;
        v17 -= 17;
        v1 = (int16_t *)((char *)v1 - 1);
      }
      while ( !*(_WORD *)((char *)off_183554 + v0 + v2) );
      v3 = 113 * *(uint8_t *)(v17 + (uint8_t*)planets_1930D4 + 2);
      v16 = 0;
      v18 = 0;
      v4 = ((uint8_t*)stars_19306C);
      v12 = *(int16_t *)(v17 + (uint8_t*)planets_1930D4);
      ServiceAudioTick_FE8BE(v12, ((uint8_t*)stars_19306C), v0, v1);
      v5 = v3 + v4;
      v15 = 0;
      *(_WORD *)((char *)off_183558 + v0 + v2) = *(_WORD *)((char *)off_183554 + v0 + v2);
      v6 = v5 + 10;
      v14 = 0;
      v11 = v5;
      while ( v6 != v11 )
      {
        v7 = (int16_t *)*(int16_t *)(v6 + 72);
        v6 -= 2;
        if ( v7 != (int16_t *)-1 && v1 != v7 )
        {
          v8 = planets_1930D4[(_DWORD)v7].colony;
          if ( v8 == -1 )
          {
            v16 += *(uint16_t *)((char *)off_183554 + 2 * (_DWORD)v7 + v0);
          }
          else if ( (int8_t)colonies_192B18[v8].owner == v19 )
          {
            ++v14;
            v15 += *(uint16_t *)((char *)off_183554 + 2 * (_DWORD)v7 + v0);
          }
          else
          {
            ++v18;
          }
        }
      }
      v13 = (v16 - (__CFSHL__(v16 >> 31, 3) + 8 * (v16 >> 31))) >> 3;
      if ( v12 == -1 )
        break;
      v9 = (_WORD *)((char *)off_183558 + v0 + v2);
      *v9 += v13;
      v10 = ((v15 - (__CFSHL__(v15 >> 31, 2) + 4 * (v15 >> 31))) >> 2) + *v9;
LABEL_20:
      *v9 = v10;
    }
    if ( v14 <= 0 )
      *(_WORD *)((char *)off_183558 + v0 + v2) += v13;
    else
      *(_WORD *)((char *)off_183558 + v0 + v2) = *(uint16_t *)((char *)off_183558 + v0 + v2)
                                               * (*(uint8_t *)(v17 + (uint8_t*)planets_1930D4 + 5) + 1)
                                               / 10;
    if ( v18 > 0 )
    {
      v9 = (_WORD *)((char *)off_183558 + v0 + v2);
      v10 = *v9 / (uint16_t)(v18 + 2);
      goto LABEL_20;
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 183554: using guessed type _UNKNOWN *off_183554;
// 183558: using guessed type _UNKNOWN *off_183558;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199998: using guessed type int16_t numPlayers_199998;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (000D3318) --------------------------------------------------------
int sub_D3318(int16_t *a1, int16_t *a2)
{
  int v2; // ebx
  int v3; // ecx
  int16_t v4; // di
  int16_t v5; // si
  int16_t v7; // si
  int16_t v8; // bx
  int v9; // eax
  int v10; // edx
  int16_t v11; // cx
  int16_t v12; // bx
  int16_t v13; // ax
  int16_t v14; // dx

  v2 = ((uint8_t*)ships_197F9C) + 129 * *a1;
  v3 = 129 * *a2 + ((uint8_t*)ships_197F9C);
  v4 = *(char *)(v2 + 99);
  v5 = *(char *)(v3 + 99);
  if ( v4 < v5 )
    return -1;
  if ( v5 < v4 )
    return 1;
  v7 = *(_WORD *)(v2 + 101);
  v8 = *(_WORD *)(v3 + 101);
  if ( v7 < v8 && v7 < 72 )
    return -1;
  if ( v8 < v7 && v8 < 72 )
    return 1;
  if ( v7 < 72 && v8 < 72 )
    return 0;
  v9 = ((uint8_t*)ships_197F9C) + 129 * *a1;
  v10 = ((uint8_t*)ships_197F9C) + 129 * *a2;
  v11 = *(_WORD *)(v9 + 103);
  v12 = *(_WORD *)(v10 + 103);
  if ( v11 < v12 )
    return -1;
  if ( v12 < v11 )
    return 1;
  v13 = *(_WORD *)(v9 + 105);
  v14 = *(_WORD *)(v10 + 105);
  if ( v13 < v14 )
    return -1;
  return v14 < v13;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000D33D1) --------------------------------------------------------
/* wave 184: rewritten from asm - returns ebx (D3568, the caller keeps it, D4E64);
   a2 = the caller's edx (2 * word_1AA218): idiv at D34A3 has no cdq, edx:eax is
   divided with edx = (a2 & ~0xFF) | [a1+22] (D3443 mov dl), then the remainder. */
int sub_D33D1(int a1, int a2)
{
  int16_t v2; // cx
  int v3; // ebx
  uint8_t *v4; // eax
  uint8_t v5; // dl
  int v6; // eax
  uint8_t v7; // dl
  int v8; // eax
  uint8_t v9; // dl
  int16_t v10; // ax
  int v11; // edi
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int16_t v15; // [esp+4h] [ebp-Ch]
  uint8_t v16; // [esp+8h] [ebp-8h]
  uint8_t v17; // [esp+Ch] [ebp-4h]
  int64_t v18; // edx:eax

  v2 = *(char *)(a1 + 99);
  v3 = 0;
  if ( *(char *)(a1 + 93) == v2 )
  {
    v4 = (uint8_t *)(dword_1AA1D0 + 21 * *(char *)(a1 + 99));
    v5 = *(_BYTE *)(a1 + 18);
    if ( v5 < *v4 )
      v3 = 10 * (*v4 - v5);
    v6 = dword_1AA1D0 + 21 * v2;
    v7 = *(_BYTE *)(a1 + 21);
    if ( v7 < *(_BYTE *)(v6 + 4) )
      v3 += 7 * (*(uint8_t *)(v6 + 4) - v7);
    v8 = dword_1AA1D0 + 21 * v2;
    v9 = *(_BYTE *)(a1 + 22);
    if ( v9 < *(_BYTE *)(v8 + 2) )
      v3 += 5 * (*(uint8_t *)(v8 + 2) - v9);
    a2 = (a2 & ~0xFF) | v9;   /* D3443 mov dl, [esi+16h] */
    v16 = 0;
    v17 = 0;
    v15 = 8;
    do
    {
      v10 = *(_WORD *)(a1 + 8 * --v15 + 28);
      if ( v10 )
      {
        v11 = 14 * v10;
        /* D34A3 idiv dword 100 without cdq: edx:eax */
        v18 = ((int64_t)a2 << 32) | (uint32_t)*(int *)((char *)&dword_17D916 + 23 * *(int16_t *)((char *)&word_17E07F + 13 * word_17F80D[v11]));
        v12 = (int)(v18 / 100);
        a2 = (int)(v18 % 100);
        BYTE1(v12) = byte_17F80F[v11 * 2];
        if ( BYTE1(v12) )
        {
          if ( BYTE1(v12) <= 2u && (uint8_t)v12 > v17 )
            v17 = v12;
        }
        else if ( (uint8_t)v12 > v16 )
        {
          v16 = v12;
        }
      }
    }
    while ( v15 > 0 );
    if ( v16 )
    {
      v13 = dword_1AA1D0 + 21 * v2;
      if ( v16 < *(_BYTE *)(v13 + 12) )
        v3 += 8 * (*(uint8_t *)(v13 + 12) - v16);
    }
    if ( v17 )
    {
      v14 = dword_1AA1D0 + 21 * v2;
      if ( v17 < *(_BYTE *)(v14 + 14) )
        v3 += 6 * (*(uint8_t *)(v14 + 14) - v17);
    }
    if ( v3 )
    {
      /* D3559 repe cmpsb: same as the player's design -> 0 */
      if ( *(_BYTE *)(a1 + 16) < 5u
        && !memcmp(
              (char *)a1,
              (char *)((uint8_t*)players_197F98 + 3753 * v2 + 806 + 99 * *(uint8_t *)(a1 + 16)),
              99) )
        v3 = 0;
    }
  }
  return v3;
}
// 17D916: using guessed type int dword_17D916;
// 17E07F: using guessed type int16_t word_17E07F;
// 17F80D: using guessed type int16_t word_17F80D[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA1D0: using guessed type int dword_1AA1D0;


//----- (000D356F) --------------------------------------------------------
int sub_D356F(int a1, int a2)
{
  return *(_DWORD *)(a1 + 2) - *(_DWORD *)(a2 + 2);
}


//----- (000D3576) --------------------------------------------------------
int16_t sub_D3576( int a1, int a2, int a3, _WORD *a4, int a5)
{
  int v6; // ecx
  uint8_t *v7; // ebx
  _BYTE *v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  _BYTE *v12; // edx
  int v13; // edx
  int16_t v14; // ax
  int v19; // [esp+18h] [ebp-20h]
  int v20; // [esp+2Ch] [ebp-Ch]
  int v21; // [esp+30h] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v6 = a3;
  v7 = (uint8_t *)(32 * a3 + dword_1AA1B8 + 2304 * a2 + 4 * a1);
  if ( v7[1] == 0xFF )
  {
    v8 = (_BYTE *)(3753 * a1 + (uint8_t*)players_197F98);
    if ( v8[1440] )
    {
      if ( v8[378] != 3
        && v8[449] != 3
        && stars_19306C[a2].wormhole == -1
        && stars_19306C[v6].wormhole == -1
        && *(_BYTE *)(a1 + 8 * v6 + 576 * a2 + dword_1AA1E8) != 0xFF )
      {
        v9 = CalcStarDistance_EBEB7(a2, v6);   /* wave 182: result was dropped */
        v10 = (v9 + players_197F98[a1].unknown1420[20] - 1)
            / players_197F98[a1].unknown1420[20];
        if ( *(uint8_t *)(a1 + 8 * v6 + 576 * a2 + dword_1AA1E8) <= v10 )
        {
          if ( (((int)*(uint8_t *)(v6 + dword_1AA214) >> a1) & 1) != 0 )
          {
            *v7 = v10;
            v7[1] = a3;
          }
          else
          {
            v7[1] = 72;
          }
          v7[2] = v10;
          v7[3] = a3;
        }
      }
    }
    if ( v7[1] == 0xFF )
    {
      v11 = numStars_19999A - 1;
      v19 = 113 * v11;
      v21 = 576 * v11;
      v20 = 8 * v11;
      while ( *v7 > 1u && v11 >= 0 )
      {
        if ( (((int)*(uint8_t *)(dword_1AA200 + v11) >> a1) & 1) != 0 )
        {
          v12 = (_BYTE *)(v19 + ((uint8_t*)stars_19306C));
          if ( v11 == a3
            || v12[22] != 6 && v12[40] != 9 && ((((int)(uint8_t)v12[56] >> a1) & 1) != 0 || !v12[56]) )
          {
            v13 = *(uint8_t *)(a1 + v20 + dword_1AA1E8 + 576 * a2)
                + *(uint8_t *)(a1 + v21 + dword_1AA1E8 + 8 * a3);
            if ( (((int)*(uint8_t *)(dword_1AA214 + v11) >> a1) & 1) != 0 && v13 < *v7 )
            {
              *v7 = v13;
              if ( v11 == a2 )
                v7[1] = a3;
              else
                v7[1] = v11;
            }
            if ( v13 < v7[2] )
            {
              v7[2] = v13;
              if ( v11 == a2 )
                v7[3] = a3;
              else
                v7[3] = v11;
            }
          }
        }
        v19 -= 113;
        v21 -= 576;
        v20 -= 8;
        --v11;
      }
    }
    if ( v7[1] == 0xFF )
    {
      v7[1] = 72;
      if ( v7[3] == 0xFF )
        v7[3] = 72;
    }
  }
  if ( a4 )
  {
    if ( a5 && v7[3] < 0x48u )
    {
      v14 = v7[3];
LABEL_40:
      *a4 = v14;
      goto LABEL_45;
    }
    if ( !a5 && v7[1] < 0x48u )
    {
      v14 = v7[1];
      goto LABEL_40;
    }
    *a4 = -1;
  }
LABEL_45:
  if ( a5 )
    return v7[2];
  else
    return *v7;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA1B8: using guessed type int dword_1AA1B8;
// 1AA1E8: using guessed type int dword_1AA1E8;
// 1AA200: using guessed type int dword_1AA200;
// 1AA214: using guessed type int dword_1AA214;


//----- (000D383F) --------------------------------------------------------
int16_t sub_D383F( int a1, int a2, _WORD *a3)
{
  int v4; // ebx
  uint8_t *v5; // esi
  int v6; // eax
  int v7; // eax
  int16_t v8; // ax
  _BYTE *v9; // eax
  int v10; // eax
  int v13; // [esp+8h] [ebp-1Ch]
  int v14; // [esp+Ch] [ebp-18h]
  int v15; // [esp+14h] [ebp-10h]
  int v16; // [esp+18h] [ebp-Ch]
  int v17; // [esp+1Ch] [ebp-8h]
  char v18; // [esp+20h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 129 * a1;
  v5 = (uint8_t *)(dword_1AA1C0 + 144 * a1 + 2 * a2);
  v18 = GetBit_1276F0(v4 + ((uint8_t*)ships_197F9C) + 23, 0xBu);
  if ( v5[1] == 0xFF )
  {
    v6 = v4 + ((uint8_t*)ships_197F9C);
    if ( *(int16_t *)(v4 + ((uint8_t*)ships_197F9C) + 101) >= 72 && *(int16_t *)(v6 + 101) < 1000 )
    {
      v13 = *(char *)(v6 + 99);
      v16 = numStars_19999A - 1;
      v17 = 113 * v16;
      v14 = *(int16_t *)(v6 + 101) - 500;
      v15 = 576 * v16;
      while ( *v5 > 1u && v16 >= 0 )
      {
        if ( (((int)*(uint8_t *)(v16 + dword_1AA214) >> v13) & 1) != 0
          || (((int)*(uint8_t *)(v16 + dword_1AA200) >> v13) & 1) != 0 && v18 )
        {
          v9 = (_BYTE *)(v17 + ((uint8_t*)stars_19306C));
          if ( (a2 == v16
             || v16 == v14
             || v9[22] != 6 && v9[40] != 9 && ((((int)(uint8_t)v9[56] >> v13) & 1) != 0 || !v9[56]))
            && !sub_EB7FD(
                  (int16_t)ships_197F9C[a1].x,
                  (int16_t)ships_197F9C[a1].y,
                  *(int16_t *)(v17 + ((uint8_t*)stars_19306C) + 15),
                  *(int16_t *)(v17 + ((uint8_t*)stars_19306C) + 17)) )
          {
            v10 = *(uint8_t *)(v13 + dword_1AA1E8 + v15 + 8 * a2)
                + *(uint8_t *)(v16 + dword_1AA1B4 + 72 * a1);
            if ( v10 < *v5 )
            {
              *v5 = v10;
              v5[1] = v16;
            }
          }
        }
        v17 -= 113;
        v15 -= 576;
        --v16;
      }
      if ( v5[1] == 0xFF )
        v5[1] = 72;
    }
    else
    {
      v7 = ((uint8_t*)ships_197F9C) + 129 * a1;
      if ( *(int16_t *)(v7 + 101) >= 72 )
        v8 = FindStarAt_7A3E3(*(_WORD *)(v7 + 103), *(_WORD *)(v7 + 105));
      else
        v8 = *(_WORD *)(v7 + 101);
      *v5 = sub_D3576(ships_197F9C[a1].owner, v8, a2, a3, v18);
      v5[1] = *(_BYTE *)a3;
    }
  }
  if ( a3 )
  {
    if ( v5[1] >= 0x48u )
      *a3 = -1;
    else
      *a3 = v5[1];
  }
  return *v5;
}
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA1B4: using guessed type int dword_1AA1B4;
// 1AA1C0: using guessed type int dword_1AA1C0;
// 1AA1E8: using guessed type int dword_1AA1E8;
// 1AA200: using guessed type int dword_1AA200;
// 1AA214: using guessed type int dword_1AA214;


//----- (000D3A68) --------------------------------------------------------
char *sub_D3A68( int a1, int a2, int a3)
{
  int v5 = 0; // edx
  int v6; // eax
  int16_t i; // si
  int v8; // eax
  int v9; // eax
  char *result; // eax
  int v11; // edx
  int v12; // ebx
  int v13; // esi
  int v14; // esi
  int v15; // ebx
  _DWORD v16[16]; // [esp+0h] [ebp-54h]
  int v17; // [esp+40h] [ebp-14h]
  int v18; // [esp+44h] [ebp-10h]
  int v19; // [esp+48h] [ebp-Ch]
  int v20; // [esp+4Ch] [ebp-8h]
  int v21; // [esp+50h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  HIWORD(v5) = HIWORD(stars_19306C);
  v6 = ((uint8_t*)stars_19306C) + 113 * a1;
  LOWORD(v5) = *(_WORD *)(v6 + 15);
  LOWORD(v6) = *(_WORD *)(v6 + 17);
  v20 = v5;
  v21 = v6;
  memset(a2, 0, 8);
  memset(a3, 0, 8);
  for ( i = numPlayers_199998; i > 0; v16[i + 8] = (9 * v9 - (__CFSHL__((9 * v9) >> 31, 2) + 4 * ((9 * v9) >> 31))) >> 2 )
  {
    v8 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * --i + 804);
    v9 = 900 * v8 * v8;
    v16[i] = v9;
  }
  result = (char *)((uint8_t*)colonies_192B18 + 361 * numColonies_199996);
  while ( (unsigned int)result > (uint8_t*)colonies_192B18 )
  {
    result -= 361;
    v11 = *result;
    if ( v11 != -1 && !*(_BYTE *)(a2 + v11) )
    {
      v18 = 17 * *((int16_t *)result + 1);
      v18 = 113 * *(uint8_t *)(v18 + (uint8_t*)planets_1930D4 + 2);
      v19 = *(int16_t *)(v18 + ((uint8_t*)stars_19306C) + 15);
      v12 = *(int16_t *)(v18 + ((uint8_t*)stars_19306C) + 17);
      v18 = (int16_t)v20;
      v13 = v19;
      v19 = v12;
      v17 = v13 - (int16_t)v20;
      v14 = (v12 - (int16_t)v21) * (v12 - (int16_t)v21) + v17 * v17;
      if ( v14 <= v16[v11 + 8] )
      {
        *(_BYTE *)(v11 + a3) = 1;
        v15 = *result;
        if ( v14 <= v16[v15] )
          *(_BYTE *)(a2 + v15) = 1;
      }
    }
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000D3BA0) --------------------------------------------------------
void sub_D3BA0()
{
  int v0; // esi
  int v1; // edi
  int v2; // ecx
  int v3; // edx
  int v4; // eax
  int v5; // ebx
  int v6; // eax
  int v7; // eax
  _BYTE *v8; // eax
  uint8_t v9; // dl
  _BYTE v10[8]; // [esp+0h] [ebp-38h] BYREF
  _BYTE v11[8]; // [esp+8h] [ebp-30h] BYREF
  int v12; // [esp+10h] [ebp-28h]
  int v13; // [esp+14h] [ebp-24h]
  int v14; // [esp+18h] [ebp-20h]
  int v15; // [esp+1Ch] [ebp-1Ch]
  int v16; // [esp+20h] [ebp-18h]
  _BYTE *v17; // [esp+24h] [ebp-14h]
  int v18; // [esp+28h] [ebp-10h]
  int v19; // [esp+2Ch] [ebp-Ch]
  int v20; // [esp+30h] [ebp-8h]
  int v21; // [esp+34h] [ebp-4h]

  v0 = numStars_19999A;
  v20 = 49 * numStars_19999A;
  v19 = 113 * numStars_19999A;
  while ( v0 > 0 )
  {
    v20 -= 49;
    v19 -= 113;
    v1 = numColonies_199996;
    --v0;
    v18 = v20 + dword_1AA1F8 + 1;
    v2 = 361 * numColonies_199996;
    while ( v2 > 0 )
    {
      v2 -= 361;
      v3 = *(char *)(v2 + (uint8_t*)colonies_192B18);
      --v1;
      v12 = v3;
      if ( v3 != -1 )
      {
        v4 = 17 * *(int16_t *)(v2 + (uint8_t*)colonies_192B18 + 2);
        v15 = 3753 * v3;
        v15 = *(int16_t *)(3753 * v3 + (uint8_t*)players_197F98 + 804);
        if ( sub_D2AA9(v0, *(uint8_t *)((uint8_t*)planets_1930D4 + v4 + 2), v15) )
          ++*(_BYTE *)(v18 + 6 * v12 + 4);
      }
    }
    sub_D3A68(v0, (int)v10, (int)v11);
    v5 = numPlayers_199998;
    v14 = v19;
    v13 = 3753 * numPlayers_199998;
    v17 = (_BYTE *)(v18 + 6 * numPlayers_199998);
    while ( v5 > 0 )
    {
      v13 -= 3753;
      --v5;
      v6 = *(uint8_t *)(v14 + ((uint8_t*)stars_19306C) + 56);
      v17 -= 6;
      v7 = v6 >> v5;
      v16 = (uint8_t*)players_197F98 + v13;
      if ( (v7 & 1) != 0 )
      {
        LOWORD(v7) = numPlayers_199998;
        v21 = v7;
        v8 = v17;
        while ( (int16_t)v21 > 0 )
        {
          if ( (int16_t)--v21 != v5 && !players_197F98[(int16_t)v21].eliminated )
          {
            if ( v10[(int16_t)v21] )
            {
              v9 = *(_BYTE *)(v16 + (int16_t)v21 + 1575);
              if ( v9 )
              {
                if ( v9 <= 3u )
                {
                  ++*v8;
                }
                else if ( v9 <= 6u )
                {
                  ++v8[2];
                }
              }
              else
              {
                ++v8[1];
              }
            }
            else if ( v11[(int16_t)v21] )
            {
              ++v8[3];
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD2AA2 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA1F8: using guessed type int dword_1AA1F8;


//----- (000D3D34) --------------------------------------------------------
void sub_D3D34(int a1, int a2)
{
  int v2; // eax
  uint8_t* v3; // ebx
  int v4; // edx
  int v5; // eax
  int v6; // eax
  int v7; // ecx
  uint8_t v8; // dl
  int v9; // esi
  int16_t v10; // ax
  int16_t v11; // dx
  _WORD *v12; // eax
  int16_t v13; // ax
  _WORD *v14; // eax
  int v15; // eax
  int v16; // ecx
  int i; // esi
  int v18; // eax
  int v19; // esi
  int v20; // edx
  int v21; // eax
  int v22; // esi
  int v23; // ecx
  int16_t j; // cx
  int v25; // eax
  int v26; // edx
  int v27; // eax
  int v28; // edx
  int v29; // eax
  _BYTE *v30; // ebx
  int v31; // eax
  int v32; // eax
  int16_t v33; // dx
  int v34; // ebx
  int v35; // edx
  int16_t *v36; // edi
  int v37; // eax
  int v38; // esi
  char v39; // cl
  _BYTE *v40; // eax
  char *v41; // ebx
  int v42; // edx
  int v43; // esi
  int v44; // edi
  int v45; // eax
  int v46; // eax
  char v47; // cl
  int v48; // ecx
  int v49; // eax
  uint8_t *v50; // ecx
  uint8_t *v51; // esi
  int v52; // eax
  uint8_t *v53; // ebx
  uint8_t *v54; // eax
  uint8_t v55; // al
  int v56; // edx
  int v57; // eax
  int v58; // ebx
  int v59; // eax
  int v60; // ecx
  int v61; // esi
  int v62; // edx
  int v63; // ebx
  int v64; // esi
  int v65; // edx
  int v66; // eax
  int v67; // eax
  int v68; // eax
  int v69; // ebx
  int v70; // eax
  unsigned int v71; // edx
  int v72; // eax
  int v73; // eax
  int v74; // esi
  int v75; // edx
  char *v76; // eax
  int v77; // esi
  int v78; // ebx
  int v79; // ecx
  int v80; // eax
  int v81; // ebx
  int k; // edx
  int v83; // eax
  int v84; // eax
  int v85; // eax
  int v86; // edx
  int v87; // eax
  uint8_t* v88; // ebx
  int v89; // eax
  int v90; // ecx
  _DWORD *v91; // eax
  int v92; // ecx
  int16_t *v93; // edx
  int16_t v94; // si
  int16_t *v95; // eax
  int v96; // edx
  int v97; // eax
  int m; // ebx
  int v99; // eax
  int v100; // ebx
  int v101; // edx
  int n; // eax
  int v103; // ecx
  int v104; // eax
  int v105; // eax
  int16_t v106; // dx
  int16_t v107; // ax
  int v108; // esi
  int v109; // ebx
  int v110; // edx
  int v111; // eax
  int v112; // ecx
  int v113; // edx
  int v114; // ebx
  int16_t *v115; // edi
  int v116; // ecx
  int v117; // eax
  int v118; // edx
  int v119; // eax
  int v120; // edx
  int v121; // esi
  int v122; // edx
  int v123; // eax
  int v124; // ecx
  int v125; // eax
  int16_t *v126; // ecx
  int v127; // esi
  int v128; // ebx
  int v129; // edx
  int v130; // eax
  int v131 = 0; // eax
  int16_t v132; // ax
  int v133; // ebx
  int v134 = 0; // eax
  int v135; // eax
  int16_t ii; // si
  int v137; // esi
  int v138; // eax
  int v139; // ecx
  int v140; // edx
  int v141; // edi
  int v142; // edi
  unsigned int jj; // ecx
  int v144; // [esp-4h] [ebp-ACEh]
  int16_t v145[576]; // [esp+0h] [ebp-ACAh] BYREF
  int16_t v146[576]; // [esp+480h] [ebp-64Ah] BYREF
  _BYTE v147[128]; // [esp+900h] [ebp-1CAh] BYREF
  char v148[16]; // [esp+980h] [ebp-14Ah] BYREF - the 16-byte record CalcFleetTravel_FF799 fills (v149 = its byte 4)
  int v150; // [esp+990h] [ebp-13Ah]
  int v151; // [esp+994h] [ebp-136h]
  int v152; // [esp+998h] [ebp-132h]
  int v153; // [esp+99Ch] [ebp-12Eh]
  int v154; // [esp+9A0h] [ebp-12Ah]
  int v155; // [esp+9A4h] [ebp-126h]
  int v156; // [esp+9A8h] [ebp-122h]
  int v157; // [esp+9ACh] [ebp-11Eh]
  int v158; // [esp+9B0h] [ebp-11Ah]
  int v159; // [esp+9B4h] [ebp-116h]
  int v160; // [esp+9B8h] [ebp-112h]
  int v161; // [esp+9BCh] [ebp-10Eh]
  int v162; // [esp+9C0h] [ebp-10Ah]
  int v163; // [esp+9C4h] [ebp-106h]
  int v164; // [esp+9C8h] [ebp-102h]
  int v165; // [esp+9CCh] [ebp-FEh]
  int v166; // [esp+9D0h] [ebp-FAh]
  int v167; // [esp+9D4h] [ebp-F6h]
  int v168; // [esp+9D8h] [ebp-F2h]
  int v169; // [esp+9DCh] [ebp-EEh]
  _DWORD *v170; // [esp+9E0h] [ebp-EAh]
  int v171; // [esp+9E4h] [ebp-E6h]
  int v172; // [esp+9E8h] [ebp-E2h]
  int v173; // [esp+9ECh] [ebp-DEh]
  int v174; // [esp+9F0h] [ebp-DAh]
  int v175; // [esp+9F4h] [ebp-D6h]
  int v176; // [esp+9F8h] [ebp-D2h]
  int v177; // [esp+9FCh] [ebp-CEh]
  int v178; // [esp+A00h] [ebp-CAh]
  int v179; // [esp+A04h] [ebp-C6h]
  int v180; // [esp+A08h] [ebp-C2h]
  int v181; // [esp+A0Ch] [ebp-BEh]
  int v182; // [esp+A10h] [ebp-BAh]
  int v183; // [esp+A14h] [ebp-B6h]
  unsigned int v184; // [esp+A18h] [ebp-B2h]
  unsigned int v185; // [esp+A1Ch] [ebp-AEh]
  int v186; // [esp+A20h] [ebp-AAh]
  int v187; // [esp+A24h] [ebp-A6h]
  int v188; // [esp+A28h] [ebp-A2h]
  int16_t v189[2]; // [esp+A2Ch] [ebp-9Eh] BYREF
  int v190; // [esp+A30h] [ebp-9Ah]
  int v191; // [esp+A34h] [ebp-96h]
  int v192; // [esp+A38h] [ebp-92h]
  int v193; // [esp+A3Ch] [ebp-8Eh]
  int v194; // [esp+A40h] [ebp-8Ah]
  int v195; // [esp+A44h] [ebp-86h]
  int v196; // [esp+A48h] [ebp-82h]
  int v197; // [esp+A4Ch] [ebp-7Eh]
  int v198; // [esp+A50h] [ebp-7Ah]
  int v199; // [esp+A54h] [ebp-76h]
  int v200; // [esp+A58h] [ebp-72h]
  int v201; // [esp+A5Ch] [ebp-6Eh]
  int v202; // [esp+A60h] [ebp-6Ah]
  int v203; // [esp+A64h] [ebp-66h]
  int v204; // [esp+A68h] [ebp-62h]
  int v205; // [esp+A6Ch] [ebp-5Eh]
  int v206; // [esp+A70h] [ebp-5Ah]
  int v207; // [esp+A74h] [ebp-56h]
  unsigned int v208; // [esp+A78h] [ebp-52h]
  int v209; // [esp+A7Ch] [ebp-4Eh]
  int v210; // [esp+A80h] [ebp-4Ah]
  int v211; // [esp+A84h] [ebp-46h]
  int v212; // [esp+A88h] [ebp-42h]
  int v213; // [esp+A8Ch] [ebp-3Eh]
  int v214; // [esp+A90h] [ebp-3Ah]
  int v215; // [esp+A94h] [ebp-36h]
  int v216; // [esp+A98h] [ebp-32h]
  int v217; // [esp+A9Ch] [ebp-2Eh]
  int v218; // [esp+AA0h] [ebp-2Ah]
  int v219; // [esp+AA4h] [ebp-26h]
  int v220; // [esp+AA8h] [ebp-22h]
  int v221; // [esp+AACh] [ebp-1Eh]
  int v222; // [esp+AB0h] [ebp-1Ah]
  int v223; // [esp+AB4h] [ebp-16h]
  int v224; // [esp+AB8h] [ebp-12h]
  int v225; // [esp+ABCh] [ebp-Eh]
  int v226; // [esp+AC0h] [ebp-Ah]
  int v227; // [esp+AC4h] [ebp-6h]
  int v228; // [esp+AC8h] [ebp-2h]
  int v229; // [esp+ACCh] [ebp+2h]
  int v230; // [esp+AD0h] [ebp+6h]
  int v231; // [esp+AD4h] [ebp+Ah]
  int v232; // [esp+AD8h] [ebp+Eh]
  int v233; // [esp+ADCh] [ebp+12h]
  int v234; // [esp+AE0h] [ebp+16h]
  int v235; // [esp+AE4h] [ebp+1Ah]
  int v236; // [esp+AE8h] [ebp+1Eh]
  int v237; // [esp+AECh] [ebp+22h]
  int v238; // [esp+AF0h] [ebp+26h]
  int v239; // [esp+AF4h] [ebp+2Ah]
  int v240; // [esp+AF8h] [ebp+2Eh]
  int v241; // [esp+AFCh] [ebp+32h]
  int v242; // [esp+B00h] [ebp+36h]
  int v243; // [esp+B04h] [ebp+3Ah]
  int v244; // [esp+B08h] [ebp+3Eh]
  int v245; // [esp+B0Ch] [ebp+42h]
  int v246; // [esp+B10h] [ebp+46h]
  int v247; // [esp+B14h] [ebp+4Ah]
  int v248; // [esp+B18h] [ebp+4Eh]
  int v249; // [esp+B1Ch] [ebp+52h]
  int v250; // [esp+B20h] [ebp+56h]
  int v251; // [esp+B24h] [ebp+5Ah]
  int v252; // [esp+B28h] [ebp+5Eh]
  int v253; // [esp+B2Ch] [ebp+62h]
  int v254; // [esp+B30h] [ebp+66h]
  int v255; // [esp+B34h] [ebp+6Ah]
  int v256; // [esp+B38h] [ebp+6Eh]
  int v257; // [esp+B3Ch] [ebp+72h]
  char v258; // [esp+B40h] [ebp+76h]
  char v259; // [esp+B44h] [ebp+7Ah]
  uint8_t v260; // [esp+B48h] [ebp+7Eh]
  uint8_t v261; // [esp+B4Ch] [ebp+82h]
  char v262; // [esp+B50h] [ebp+86h]
  char v263; // [esp+B54h] [ebp+8Ah]
  char v264; // [esp+B58h] [ebp+8Eh]
  char v265; // [esp+B5Ch] [ebp+92h]
  char v266; // [esp+B60h] [ebp+96h]

  nullsub_14(a1);
  MarkBlock_1112EC(mainPool_192ED4, 8000);
  dword_1AA1DC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 8000);
  dword_1AA1F4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 8000);
  dword_1AA1FC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 4000);
  dword_1AA1BC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 5760);
  dword_1AA210 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 2304);
  dword_1AA1E0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 2304);
  dword_1AA1E8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 41472);
  dword_1AA1B8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 0x28800);
  dword_1AA1B4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 36000);
  dword_1AA1C0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 72000);
  dword_1AA208 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 0x2D000);
  dword_1AA1EC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1750);
  dword_1AA204 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 464);
  dword_1AA1F8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3528);
  dword_1AA214 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 72);
  dword_1AA200 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 72);
  dword_1AA1F0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 0x2D000);
  dword_1AA1E4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 5760);
  dword_1AA1D8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 720);
  dword_1AA20C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 576);
  dword_1AA1D4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1000);
  off_183554 = &unk_1A8B34;
  dword_1AA1C8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1168);
  dword_1AA1D0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 168);
  dword_1AA1C4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 24016);
  dword_1AA1CC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 2000);
  v2 = memset(dword_1AA204, 0, 464);
  ServiceAudioTick_FE8BE(v2, 0, 464, (int16_t *)a2);
  memset(dword_1AA1DC, 0, 8000);
  memset(dword_1AA1F4, 0, 8000);
  memset(dword_1AA1FC, 0, 4000);
  memset(dword_1AA1F0, 0, 0x2D000);   /* wave 181: number, not loc_2D000 */
  memset(dword_1AA1E4, 0, 5760);
  memset(dword_1AA1D8, 0, 720);
  v3 = 576;
  v4 = 0;
  v5 = memset(dword_1AA20C, 0, 576);
  LOWORD(v5) = numShips_199994;
  v255 = v5;
  while ( (int16_t)v255 > 0 )
  {
    v3 = 129 * (int16_t)--v255 + ((uint8_t*)ships_197F9C);
    if ( *(char *)(v3 + 100) < 3 )
    {
      v6 = -1;
      v7 = *(char *)(v3 + 99);
      v8 = *(_BYTE *)(v3 + 100);
      v9 = -1;
      if ( v8 )
      {
        if ( v8 <= 1u )
        {
          v9 = *(uint8_t *)(v3 + 109);
          v6 = *(int16_t *)(v3 + 101) - 500;
        }
        else if ( v8 == 2 )
        {
          v9 = 0;
          v6 = (int16_t)FindStarAt_7A3E3(*(_WORD *)(v3 + 103), *(_WORD *)(v3 + 105));
        }
      }
      else
      {
        v6 = *(int16_t *)(v3 + 101);
        v9 = 0;
      }
      v4 = numStars_19999A;
      if ( v6 < numStars_19999A )
      {
        v266 = stars_19306C[v6].inNebula;
        if ( v7 < 8 && v9 < 10 && players_197F98[v7].objective == 100 )
          *(_BYTE *)(dword_1AA1D8 + 10 * v6 + v9) = 1;
        v217 = 8 * v6;
        v174 = 3753 * v7;
        v172 = 80 * v6;
        v4 = 10 * v7;
        v167 = 2560 * v6;
        v168 = 320 * v7;
        v169 = 4 * v9;
        a2 = numPlayers_199998;
        v166 = 58 * v7;
        v157 = 3753 * numPlayers_199998;
        v222 = 4 * numPlayers_199998;
        v223 = 40 * numPlayers_199998;
        v173 = 10 * v7;
        v158 = 2 * numPlayers_199998;
        while ( a2 > 0 )
        {
          v157 -= 3753;
          v222 -= 4;
          v223 -= 40;
          --a2;
          v158 -= 2;
          if ( a2 != v7 && !*(_BYTE *)(v157 + (uint8_t*)players_197F98 + 36) )
          {
            if ( !*(_BYTE *)(v3 + 17) )
            {
              v164 = (int16_t)a2;
              v165 = (int16_t)v255;
              v11 = CalcShipFirepowerVsShields_5EF17((int16_t)v255, a2);   /* wave 181: asm 0xD4181 mov edx, eax */
              v207 = 16 * (int16_t)v255;
              v12 = (_WORD *)(v158 + v207 + dword_1AA1DC);
              *v12 = v11;
              *(_DWORD *)(v222 + v166 + dword_1AA204 + 26) += (uint16_t)*v12;
              v13 = CalcShipRawFirepower_5EF09(v165, v164);   /* wave 181: asm 0xD41C6 mov edx, eax */
              *(_WORD *)(v158 + v207 + dword_1AA1F4) = v13;
              v4 = dword_1AA1FC + 8 * v165;
              v14 = sub_5F379(v165, v4);
              ServiceAudioTick_FE8BE((int)v14, v4, v3, (int16_t *)a2);
              if ( v7 < 8 && v9 < 10 )
              {
                v170 = (_DWORD *)(v223 + v168 + v167 + dword_1AA1F0 + v169);
                if ( v266 )
                  v15 = dword_1AA1F4;
                else
                  v15 = dword_1AA1DC;
                v171 = v15;
                v4 = (int)v170;
                *v170 += *(uint16_t *)(v158 + v15 + 16 * (int16_t)v255);
              }
            }
            if ( v7 < 8 )
            {
              if ( v9 < 10 )
                *(_BYTE *)(v9 + v173 + v172 + dword_1AA1E4) = 1;
              if ( !*(_BYTE *)(v174 + (uint8_t*)players_197F98 + 2235) && !*(_BYTE *)(v7 + v217 + dword_1AA20C) )
              {
                v207 = 129;
                v4 = (v3 - ((uint8_t*)ships_197F9C)) % 129;
                if ( !sub_5D3DB((v3 - ((uint8_t*)ships_197F9C)) / 129) )
                  *(_BYTE *)(v7 + v217 + dword_1AA20C) = 1;
              }
            }
          }
        }
      }
    }
  }
  v16 = numPlayers_199998;
  for ( i = 3753 * numPlayers_199998; i > 0; memset(i + (uint8_t*)players_197F98 + 1516, 0, 32) )
  {
    i -= 3753;
    v3 = 32;
    v4 = 0;
    --v16;
  }
  v176 = numShips_199994;
  v18 = 129 * numShips_199994;
  v19 = 16 * numShips_199994;
  v160 = v18;
  while ( v19 > 0 )
  {
    v160 -= 129;
    --v176;
    v18 = *(char *)(v160 + ((uint8_t*)ships_197F9C) + 99);
    v19 -= 16;
    if ( v18 < 8 )
    {
      v4 = numPlayers_199998;
      v3 = 2 * numPlayers_199998;
      v177 = 3753 * v18;
      v18 = 4 * numPlayers_199998;
      v178 = v19;
      v159 = v18;
      while ( v3 > 0 )
      {
        v159 -= 4;
        v3 -= 2;
        v18 = v159 + v177 + (uint8_t*)players_197F98;
        --v4;
        *(_DWORD *)(v18 + 1516) += *(uint16_t *)(v178 + dword_1AA1DC + v3);
      }
    }
  }
  ServiceAudioTick_FE8BE(v18, v4, v3, (int16_t *)a2);
  v20 = numStars_19999A;
  v226 = 80 * numStars_19999A;
  v21 = 2560 * numStars_19999A;
  v227 = v21;
  v22 = 10 * numStars_19999A;
  while ( v22 > 0 )
  {
    v226 -= 80;
    v227 -= 2560;
    v22 -= 10;
    --v20;
    v3 = 0;
    v218 = v22;
    v180 = v227;
    v225 = 0;
    v154 = v226;
    do
    {
      v23 = numPlayers_199998;
      v182 = v225;
      v162 = 10 * numPlayers_199998;
      v224 = 320 * numPlayers_199998;
      while ( v224 > 0 )
      {
        v224 -= 320;
        v179 = numPlayers_199998;
        v162 -= 10;
        v181 = v224;
        v155 = v162;
        --v23;
        v161 = 40 * numPlayers_199998;
        while ( v161 > 0 )
        {
          v161 -= 40;
          *(_DWORD *)(v182 + v161 + v181 + v180 + dword_1AA1F0 + 4) += *(_DWORD *)(v182
                                                                                 + v161
                                                                                 + v181
                                                                                 + v180
                                                                                 + dword_1AA1F0);
          a2 = v3 + v154 + dword_1AA1E4 + v155;
          --v179;
          if ( *(_BYTE *)a2 )
            *(_BYTE *)(a2 + 1) = 1;
        }
      }
      v21 = v3 + v218 + dword_1AA1D8;
      if ( *(_BYTE *)v21 )
        *(_BYTE *)(v21 + 1) = 1;
      ++v3;
      v225 += 4;
    }
    while ( v3 < 9 );
  }
  ServiceAudioTick_FE8BE(v21, v20, v3, (int16_t *)a2);
  for ( j = numPlayers_199998; j > 0; *(_DWORD *)&v147[4 * j + 96] = v27 / 2 * (v27 / 2) )
  {
    v25 = 30 * *(int16_t *)((uint8_t*)players_197F98 + 3753 * --j + 804);
    v26 = v25 * v25;
    v27 = 90 * *(int16_t *)((uint8_t*)players_197F98 + 3753 * j + 804);
    *(_DWORD *)&v147[4 * j + 64] = v26;
  }
  memset(dword_1AA214, 0, 72);
  v28 = 0;
  memset(dword_1AA200, 0, 72);
  v29 = 361 * numColonies_199996;
  v30 = (_BYTE *)(v29 + (uint8_t*)colonies_192B18);
  while ( (unsigned int)v30 > (uint8_t*)colonies_192B18 )
  {
    v29 = *(int16_t *)(v30 - 359);
    v30 -= 361;
    if ( v29 != -1 )
    {
      HIWORD(v28) = HIWORD(stars_19306C);
      v31 = ((uint8_t*)stars_19306C) + 113 * planets_1930D4[v29].star;
      LOWORD(v28) = *(_WORD *)(v31 + 15);
      v29 = v31 + 31;
      LOWORD(a2) = numStars_19999A;
      v257 = v28;
      LOWORD(v28) = *(_WORD *)(v29 - 14);
      v219 = v29;
      v256 = v28;
      while ( (int16_t)a2 > 0 )
      {
        v32 = 113 * (int16_t)--a2 + ((uint8_t*)stars_19306C);
        v33 = v256 - *(_WORD *)(v32 + 17);
        v207 = (int16_t)(v257 - *(_WORD *)(v32 + 15)) * (int16_t)(v257 - *(_WORD *)(v32 + 15));
        v28 = v33 * v33 + v207;
        v29 = (char)*v30;
        v183 = v28;
        if ( v28 <= *(_DWORD *)&v147[4 * v29 + 96] )
        {
          v28 = (int16_t)a2;
          v29 = GetBit_1276F0(v219, (int16_t)a2);
          if ( !(_WORD)v29 )
          {
            *(_BYTE *)((int16_t)a2 + dword_1AA200) |= 1 << *v30;
            v29 = (char)*v30;
            v28 = v183;
            if ( v183 <= *(_DWORD *)&v147[4 * v29 + 64] )
            {
              v28 = (int16_t)a2;
              v29 = GetBit_1276F0(v219, (int16_t)a2);
              if ( !(_WORD)v29 )
              {
                v29 = dword_1AA214;
                LOBYTE(v29) = 1 << *v30;
                *(_BYTE *)(dword_1AA214 + (int16_t)a2) |= v29;
              }
            }
          }
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(v29, v28, (int)v30, (int16_t *)a2);
  memset(dword_1AA1E8, 255, 41472);
  v34 = 0x28800;
  v35 = 255;
  memset(dword_1AA1B8, 255, 0x28800);   /* wave 181: number, not loc_28800 */
  v36 = (int16_t *)numStars_19999A;
  v37 = 576 * numStars_19999A;
  v229 = v37;
  while ( (int)v36 > 0 )
  {
    v229 -= 576;
    v186 = numPlayers_199998;
    v37 = v229;
    v36 = (int16_t *)((char *)v36 - 1);
    v187 = v229;
    while ( v186 > 0 )
    {
      v37 = (int)*((uint8_t *)v36 + dword_1AA200) >> --v186;
      if ( (v37 & 1) != 0 )
      {
        v38 = numStars_19999A;
        v37 = 8 * numStars_19999A;
        v39 = v186;
        v228 = v37;
        while ( v38 > 0 )
        {
          v37 = (int)*(uint8_t *)(--v38 + dword_1AA200) >> v39;
          v228 -= 8;
          if ( (v37 & 1) != 0 )
          {
            v34 = (int16_t)v38;
            v35 = sub_FFBD6(v186, (int16_t)v36, v38);
            v40 = (_BYTE *)(v186 + v228 + v187 + dword_1AA1E8);
            *v40 = v35;
            ServiceAudioTick_FE8BE((int)v40, v35, (int16_t)v38, v36);
          }
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(v37, v35, v34, v36);
  memset(dword_1AA1B4, 255, 36000);
  v41 = (_BYTE *)(intptr_t)0x11940;   /* wave 181: the number 72000, not loc_1193F + 1 */
  v42 = 255;
  memset(dword_1AA1C0, 255, 72000);
  v43 = numShips_199994;
  v44 = 129 * numShips_199994;
  v45 = 72 * numShips_199994;
  v230 = v45;
  while ( v43 > 0 )
  {
    v44 -= 129;
    v45 = v44 + ((uint8_t*)ships_197F9C);
    v230 -= 72;
    --v43;
    if ( *(char *)(v44 + ((uint8_t*)ships_197F9C) + 100) < 5 && *(_BYTE *)(v45 + 100) == 1 )
    {
      v188 = (int16_t)sub_1003F2(v45, v42);
      v46 = v44 + ((uint8_t*)ships_197F9C);
      v42 = v188 + v230 + dword_1AA1B4;
      LOBYTE(v41) = *(_BYTE *)(v44 + ((uint8_t*)ships_197F9C) + 109);
      *(_BYTE *)v42 = (_BYTE)v41;
      LOBYTE(v45) = sub_FF6BE(v46);
      if ( (_BYTE)v45 )
      {
        v47 = *(_BYTE *)(((uint8_t*)ships_197F9C) + v44 + 99);
        v189[1] = -1;
        v189[0] = v43;
        v260 = 1 << v47;
        v45 = v230;
        v48 = numStars_19999A;
        v190 = v230;
        while ( v48 > 0 )
        {
          v42 = *(uint8_t *)(--v48 + dword_1AA200);
          v45 = v260;
          if ( (v260 & (uint8_t)v42) != 0 && v48 != v188 )
          {
            v41 = v148;
            CalcFleetTravel_FF799(v189, v48, v148);
            v49 = v190 + dword_1AA1B4;
            v42 = v190 + dword_1AA1B4 + v48;
            LOBYTE(v49) = v148[4];
            *(_BYTE *)v42 = v148[4];
            ServiceAudioTick_FE8BE(v49, v42, (int)v148, (int16_t *)v44);
          }
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(v45, v42, (int)v41, (int16_t *)v44);
  memset(dword_1AA1EC, 0, 1750);
  v50 = (uint8_t *)((uint8_t*)colonies_192B18 + 361 * numColonies_199996);
  v51 = v50 + 12;
  while ( (unsigned int)v50 > (uint8_t*)colonies_192B18 )
  {
    v50 -= 361;
    v51 -= 361;
    if ( (char)*v50 != -1 )
    {
      v52 = 7 * ((int)((uint8_t*)v50 - (uint8_t*)colonies_192B18) / 361);
      v53 = (uint8_t *)(v52 + dword_1AA1EC);
      ServiceAudioTick_FE8BE(v52, (int)((uint8_t*)v50 - (uint8_t*)colonies_192B18) % 361, v52 + dword_1AA1EC, (int16_t *)v44);
      v53[6] = 0;
      v54 = &v51[4 * v50[10]];
      while ( v51 < v54 )
      {
        v54 -= 4;
        if ( (v54[1] & 4) != 0 )
          ++v53[6];
      }
      v55 = sub_D2A08(v50);
      *v53 = v55;
      v53[1] = sub_E0C1D((char *)v50, v55);
      v44 = (uint8_t*)players_197F98 + 3753 * *v53;
      if ( !*(_BYTE *)(v44 + 2225) || !(uint8_t)players_197F98[(char)*v50].traits[18] )
        v53[2] = 1;
      if ( !*(_BYTE *)(v44 + 2230) )
        v53[4] = 1;
    }
  }
  v56 = numColonies_199996;
  v57 = 361 * numColonies_199996;
  v231 = v57;
  v58 = 7 * numColonies_199996;
  while ( v58 > 0 )
  {
    v231 -= 361;
    v57 = v231 + (uint8_t*)colonies_192B18;
    v58 -= 7;
    --v56;
    v191 = *(char *)(v231 + (uint8_t*)colonies_192B18);
    if ( v191 != -1 )
    {
      v59 = 17 * *(int16_t *)(v57 + 2);
      v60 = 80 * *(uint8_t *)((uint8_t*)planets_1930D4 + v59 + 2);
      v265 = 0;
      v175 = v58;
      ServiceAudioTick_FE8BE(v59, v56, v58, (int16_t *)v44);
      v57 = numPlayers_199998;
      v192 = v60;
      v61 = 10 * numPlayers_199998;
      do
      {
        --v57;
        v61 -= 10;
        if ( v57 != v191 && *(_BYTE *)(v192 + dword_1AA1E4 + v61 + 9) )
        {
          v44 = v175 + dword_1AA1EC;
          v265 = 1;
          *(_BYTE *)(v175 + dword_1AA1EC + 5) = 1;
        }
      }
      while ( v57 > 0 && !v265 );
    }
  }
  ServiceAudioTick_FE8BE(v57, v56, v58, (int16_t *)v44);
  v62 = 0;
  memset(dword_1AA1F8, 0, 3528);
  v63 = numStars_19999A;
  v235 = 113 * numStars_19999A;
  v236 = 80 * numStars_19999A;
  v64 = 49 * numStars_19999A;
  while ( v63 > 0 )
  {
    v235 -= 113;
    v236 -= 80;
    v65 = 10;
    v64 -= 49;
    --v63;
    v193 = v235;
    do
    {
      v66 = *(int16_t *)(v65 + v193 + ((uint8_t*)stars_19306C) + 72);
      v65 -= 2;
      if ( v66 != -1 )
        ++*(_BYTE *)(v64 + dword_1AA1F8);
    }
    while ( v65 );
    v67 = numPlayers_199998;
    v194 = v236;
    v233 = 3753 * numPlayers_199998;
    v62 = 6 * numPlayers_199998;
    v195 = v64;
    v234 = v62;
LABEL_122:
    while ( v67 > 0 )
    {
      v233 -= 3753;
      v234 -= 6;
      --v67;
      v62 = *(_BYTE *)(v233 + (uint8_t*)players_197F98 + 40) != 100;
      if ( *(_BYTE *)(v233 + (uint8_t*)players_197F98 + 40) != 100 && !*(_BYTE *)(v233 + (uint8_t*)players_197F98 + 36) )
      {
        v62 = (int)*(uint8_t *)(dword_1AA200 + v63) >> v67;
        if ( (v62 & 1) != 0 )
        {
          v62 = numPlayers_199998;
          v232 = 10 * numPlayers_199998;
          while ( 1 )
          {
            --v62;
            v232 -= 10;
            if ( v62 != v67 )
            {
              v44 = v232;
              if ( *(_BYTE *)(v194 + dword_1AA1E4 + v232 + 9) )
                break;
            }
            if ( v62 <= 0 )
              goto LABEL_122;
          }
          v62 = v234 + v195 + dword_1AA1F8;
          *(_BYTE *)(v62 + 6) = 1;
        }
      }
    }
  }
  sub_D3BA0();
  ServiceAudioTick_FE8BE(0, v62, v63, (int16_t *)v44);
  v69 = numPlayers_199998;
  v70 = 3753 * numPlayers_199998;
  v238 = v70;
  while ( v69 > 0 )
  {
    ServiceAudioTick_FE8BE(v70, v62, v69--, (int16_t *)v44);
    v44 = 58 * v69;
    v238 -= 3753;
    v71 = 113 * numStars_19999A + ((uint8_t*)stars_19306C);
    while ( v71 > ((uint8_t*)stars_19306C) )
    {
      v72 = (int)*(uint8_t *)(v71 - 57) >> v69;
      v71 -= 113;
      if ( (v72 & 1) != 0 )
      {
        v73 = v44 + dword_1AA204;
        ++*(_WORD *)(v44 + dword_1AA204 + 6);
        if ( (((int)*(uint8_t *)(v71 + 42) >> v69) & 1) != 0 )
          ++*(_WORD *)(v73 + 8);
      }
    }
    v74 = 58 * v69;
    v262 = 1 << v69;
    v70 = v238;
    v62 = numPlayers_199998;
    v196 = v238;
    while ( v62 > 0 )
    {
      if ( --v62 != v69 )
      {
        v264 = 0;
        if ( *(_BYTE *)(v62 + v196 + (uint8_t*)players_197F98 + 1412) )
        {
          v70 = dword_1AA204;
          v264 = 1;
          ++*(_WORD *)(v74 + dword_1AA204 + 10);
        }
        else
        {
          v261 = (1 << v62) | v262;
          v70 = numStars_19999A;
          v237 = 49 * numStars_19999A;
          while ( 1 )
          {
            if ( v70 <= 0 )
              goto LABEL_136;
            v237 -= 49;
            v44 = v237 + dword_1AA1F8;
            --v70;
            if ( *(_BYTE *)(v237 + dword_1AA1F8) )
            {
              v207 = *(uint8_t *)(dword_1AA200 + v70);
              v44 = (uint8_t)(v261 & v207);
              if ( v261 == v44 )
                break;
            }
          }
          v264 = 1;
        }
LABEL_136:
        if ( v264 )
        {
          v70 = v74 + dword_1AA204;
          ++*(_WORD *)(v70 + 12);
          *(_BYTE *)(v62 + v70 + 14) = 1;
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(v70, v62, v69, (int16_t *)v44);
  v75 = (uint8_t*)colonies_192B18;
  v76 = (char *)((uint8_t*)colonies_192B18 + 361 * numColonies_199996);
  while ( (unsigned int)v76 > (uint8_t*)colonies_192B18 )
  {
    v76 -= 361;
    v75 = *v76;
    if ( v75 != -1 )
    {
      v77 = dword_1AA204;
      ++*(_WORD *)(58 * v75 + dword_1AA204);
      v69 = ((uint8_t*)stars_19306C);
      v75 = (int)stars_19306C[planets_1930D4[*((int16_t *)v76 + 1)].star].blockaded >> *v76;
      if ( (v75 & 1) != 0 )
      {
        v75 = 58 * *v76;
        ++*(_WORD *)(v75 + v77 + 4);
      }
    }
  }
  ServiceAudioTick_FE8BE((int)v76, v75, v69, (int16_t *)v44);
  v78 = numPlayers_199998;
  v79 = 0;
  v80 = 58 * numPlayers_199998;
  while ( v80 > 0 )
  {
    v80 -= 58;
    --v78;
    if ( v79 < *(int16_t *)(dword_1AA204 + v80) )
      v79 = *(int16_t *)(dword_1AA204 + v80);
  }
  v81 = numPlayers_199998;
  for ( k = 58 * numPlayers_199998; k > 0; *(_WORD *)(k + dword_1AA204 + 2) = v79 - *(_WORD *)(k + dword_1AA204) )
  {
    v80 = dword_1AA204;
    k -= 58;
    --v81;
  }
  ServiceAudioTick_FE8BE(v80, k, v81, (int16_t *)v44);
  sub_D302E();
  ServiceAudioTick_FE8BE(0, k, v81, (int16_t *)v44);
  sub_D3125();
  ServiceAudioTick_FE8BE(0, k, v81, (int16_t *)v44);
  v85 = sub_DC47C(dword_1AA1D0);
  ServiceAudioTick_FE8BE(v85, k, 24016, (int16_t *)v44);
  word_1AA218 = 0;
  memset(dword_1AA1C4, 0, 24016);
  v86 = 0;
  memset(dword_1AA1CC, 0, 2000);
  v87 = 129 * numShips_199994;
  v88 = v87 + ((uint8_t*)ships_197F9C);
  while ( v88 > ((uint8_t*)ships_197F9C) )
  {
    v88 -= 129;
    if ( !*(_BYTE *)(v88 + 17) )
    {
      LOWORD(v87) = *(char *)(v88 + 99);
      if ( (int16_t)v87 < numPlayers_199998 && *(char *)(v88 + 100) < 3 && *(_BYTE *)(v88 + 127) != 4 )
      {
        v87 = dword_1AA1D4;
        v86 = 2 * word_1AA218;
        *(_WORD *)(v86 + dword_1AA1D4) = (int)(v88 - ((uint8_t*)ships_197F9C)) / 129;
        ++word_1AA218;
        if ( !*(_BYTE *)(v88 + 100) )
        {
          ServiceAudioTick_FE8BE(v87, v86, v88, (int16_t *)v44);
          v90 = sub_D33D1(v88, v86);   /* wave 184: D4E64 mov ecx, eax; edx = 2 * word_1AA218 */
          v44 = (int)(v88 - ((uint8_t*)ships_197F9C)) / 129;
          v91 = (_DWORD *)(dword_1AA1CC + 4 * v44);
          *v91 = v90;
          v92 = dword_1AA1C4;
          v93 = (int16_t *)(dword_1AA1C4 + 3002 * *(char *)(v88 + 99));
          *(_DWORD *)&v93[3 * *v93 + 2] = *v91;
          v87 = v92 + 3002 * *(char *)(v88 + 99);
          v86 = v87 + 6 * *(int16_t *)v87;
          if ( *(_DWORD *)(v86 + 4) )
          {
            *(_WORD *)(v86 + 2) = v44;
            v87 = 3002 * *(char *)(v88 + 99);
            ++*(_WORD *)(v92 + v87);
          }
        }
      }
    }
  }
  v94 = numPlayers_199998;
  while ( v94 > 0 )
  {
    --v94;
    ServiceAudioTick_FE8BE(v87, v86, v88, (int16_t *)v44);
    v95 = (int16_t *)(3002 * v94 + dword_1AA1C4);
    v88 = 6;
    v86 = *v95;
    v87 = qsort(v95 + 1, v86, 6, sub_D356F);   /* vlna 84: komparator z asm */
  }
  ServiceAudioTick_FE8BE(v87, v86, v88, (int16_t *)v44);
  memset(dword_1AA1C8, -1, 1168);
  v96 = word_1AA218;
  v97 = qsort(dword_1AA1D4, word_1AA218, 2, sub_D3318);   /* vlna 84: komparator z asm */
  for ( m = 0; ; ++m )
  {
    if ( (int16_t)m >= word_1AA218 )
    {
      ServiceAudioTick_FE8BE(v97, v96, m, (int16_t *)v44);
      v100 = 0x2D000;
      v101 = 0;
      memset(dword_1AA208, 0, 0x2D000);   /* wave 181: number, not loc_2D000 */
      v198 = word_1AA218;
      n = 2 * word_1AA218;
      v242 = n;
      while ( v242 > 0 )
      {
        v242 -= 2;
        v103 = *(int16_t *)(v242 + dword_1AA1D4);
        v100 = 129 * v103;
        v258 = GetBit_1276F0(129 * v103 + ((uint8_t*)ships_197F9C) + 23, 0xBu);
        v44 = ships_197F9C[v103].star;
        v104 = ships_197F9C[v103].owner;
        v199 = v104;
        ServiceAudioTick_FE8BE(v104, 11, 129 * v103, (int16_t *)v44);
        v105 = 129 * v103 + ((uint8_t*)ships_197F9C);
        --v198;
        if ( *(_BYTE *)(v105 + 100) == 10 || v44 < numStars_19999A )
        {
          v200 = 0;
        }
        else if ( v44 < 1000 )
        {
          v44 -= 500;
          v200 = *(uint8_t *)(v105 + 109);
        }
        else
        {
          v106 = *(_WORD *)(v105 + 105);
          v107 = *(_WORD *)(v105 + 103);
          v200 = 0;
          v44 = (int16_t)FindStarAt_7A3E3(v107, v106);
        }
        v101 = ((uint8_t*)stars_19306C);
        v259 = stars_19306C[v44].inNebula;
        v201 = numPlayers_199998;
        v151 = 320 * v199;
        v240 = 40 * numPlayers_199998;
        n = 2 * numPlayers_199998;
        v203 = 16 * v103;
        v241 = n;
        while ( v201 > 0 )
        {
          v240 -= 40;
          --v201;
          n = v199;
          v241 -= 2;
          if ( v199 != v201 )
          {
            v204 = v241;
            v108 = numStars_19999A;
            v202 = v240;
            n = 2560 * numStars_19999A;
            v239 = n;
            while ( v108 > 0 )
            {
              n = (int)*(uint8_t *)(--v108 + dword_1AA200) >> v201;
              v239 -= 2560;
              if ( (n & 1) != 0 || v108 == v44 )
              {
                v100 = (int16_t)v108;
                v101 = sub_D3576(v199, v44, v108, 0, v258) + v200;
                v112 = v239;
                v150 = v101;
                for ( n = 4 * v101; n < 40; n += 4 )
                {
                  v100 = v202 + v151 + v112 + dword_1AA208 + n;
                  if ( v259 )
                    v113 = dword_1AA1F4;
                  else
                    v113 = dword_1AA1DC;
                  ++v150;
                  v101 = *(uint16_t *)(v204 + v203 + v113);
                  *(_DWORD *)v100 += v101;
                }
              }
            }
          }
        }
      }
      ServiceAudioTick_FE8BE(n, v101, v100, (int16_t *)v44);
      v109 = 5760;
      v110 = 0;
      v111 = memset(dword_1AA1BC, 0, 5760);
      LOWORD(v111) = numPlanets_1999A2;
      while ( (int16_t)v111 > 0 )
      {
        --v111;
        v109 = (uint8_t*)planets_1930D4;
        v110 = planets_1930D4[(int16_t)v111].colony;
        if ( v110 != -1 )
        {
          v109 = (int8_t)colonies_192B18[v110].owner;
          v110 = (int)off_183554 + 720 * v109 + 2 * (int16_t)v111;
          LOWORD(v110) = *(_WORD *)v110;
          *(_WORD *)(dword_1AA1BC + 16 * (int16_t)v111 + 2 * v109) = v110;
        }
      }
      ServiceAudioTick_FE8BE(v111, v110, v109, (int16_t *)v44);
      memset(dword_1AA1E0, 0, 2304);
      memset(dword_1AA210, 0, 2304);
      memset(v146, -1, sizeof(v146));
      memset(v145, 0, sizeof(v145));
      v114 = 64;
      memset(v147, 0, 64);
      v115 = (int16_t *)numPlayers_199998;
      v244 = 3753 * numPlayers_199998;
      v116 = 4 * numPlayers_199998;
      while ( (int)v115 > 0 )
      {
        v244 -= 3753;
        v117 = numPlayers_199998;
        v205 = v244;
        v263 = 0;
        v116 -= 4;
        v115 = (int16_t *)((char *)v115 - 1);
        v156 = v116 * 2;
        v243 = 3753 * numPlayers_199998;
        v118 = numPlayers_199998 + v116 * 2;
        while ( v117 > 0 )
        {
          v243 -= 3753;
          --v118;
          --v117;
          if ( *(_BYTE *)(v243 + (uint8_t*)players_197F98 + 40) == 100 )
            v147[v118] = 1;
          v114 = v205 + (uint8_t*)players_197F98;
          LOBYTE(v114) = *(_BYTE *)(v205 + (uint8_t*)players_197F98 + v117 + 1575);
          if ( (uint8_t)v114 >= 4u && (uint8_t)v114 <= 6u )
            v263 = 1;
        }
        if ( !v263 )
        {
          v114 = 8;
          memset(&v147[v156], 1, 8);
        }
        v147[(_DWORD)&v115[v116]] = 0;
      }
      LOWORD(v115) = numStars_19999A;
      while ( (int16_t)v115 > 0 )
      {
        v115 = (int16_t *)((char *)v115 - 1);
        v119 = 113 * (int16_t)v115;
        v120 = v119 + ((uint8_t*)stars_19306C);
        if ( *(_BYTE *)(v119 + ((uint8_t*)stars_19306C) + 56) )
        {
          v121 = v120 + 10;
          ServiceAudioTick_FE8BE(v119, v120, v114, v115);
          v245 = v120;
          do
          {
            v122 = *(int16_t *)(v121 + 72);
            v121 -= 2;
            if ( v122 != -1 )
            {
              v114 = (uint8_t*)planets_1930D4;
              v123 = planets_1930D4[v122].colony;
              if ( v123 != -1 )
              {
                v124 = 2 * (int8_t)colonies_192B18[v123].owner;
                v125 = v124 + 16 * (int16_t)v115;
                v207 = *(int16_t *)((char *)v145 + v125);
                v206 = 16 * v122;
                v126 = (int16_t *)(16 * v122 + dword_1AA1BC + v124);
                v164 = (uint16_t)*v126;
                v114 = v207;
                if ( v207 < v164 )
                {
                  *(int16_t *)((char *)v146 + v125) = v122;
                  *(int16_t *)((char *)v145 + v125) = *v126;
                }
              }
            }
          }
          while ( v121 != v245 );
          v127 = numPlayers_199998;
          v250 = 8 * numPlayers_199998;
          v251 = 58 * numPlayers_199998;
          v211 = 40 * numPlayers_199998;
          v252 = 2 * numPlayers_199998;
          v197 = 4 * numPlayers_199998;
          while ( v127 > 0 )
          {
            v250 -= 8;
            v252 -= 2;
            v251 -= 58;
            v211 -= 40;
            v197 -= 4;
            --v127;
            if ( v146[8 * (int16_t)v115 + v252 / 2u] != -1 )
            {
              v209 = v146[8 * (int16_t)v115 + v252 / 2u];
              v210 = numPlayers_199998;
              v153 = v211;
              v213 = v251;
              v246 = v250 + numPlayers_199998;
              v247 = 58 * numPlayers_199998;
              v184 = 0;
              v208 = 0;
              v220 = 320 * numPlayers_199998;
              while ( v210 > 0 )
              {
                --v246;
                v247 -= 58;
                v220 -= 320;
                --v210;
                if ( v147[v246] )
                {
                  v128 = dword_1AA204 + v247;
                  v129 = 5 * *(int16_t *)(dword_1AA204 + v247 + 6);
                  v130 = *(int16_t *)(dword_1AA204 + v213 + 6);
                  v212 = 8;
                  if ( v129 < v130 )
                  {
                    if ( *(_WORD *)(v128 + 6) == 1 )
                      v212 = 1;
                    else
                      v212 = 4;
                  }
                  ServiceAudioTick_FE8BE(v130, v129, v128, v115);
                  LOWORD(v131) = numStars_19999A;
                  v254 = v131;
                  v215 = v220;
                  while ( (int16_t)v254 > 0 )
                  {
                    v214 = (int16_t)--v254;
                    v185 = *(_DWORD *)(v153 + v215 + dword_1AA208 + 2560 * (int16_t)v254);
                    if ( v185 )
                    {
                      v132 = sub_D3576(v210, v214, (int16_t)v115, 0, 1);
                      if ( v132 < v212 )
                        v184 += v185 / (v132 + 1);
                    }
                  }
                }
              }
              v152 = numPlanets_1999A2;
              v221 = v252;
              v248 = 17 * numPlanets_1999A2;
              v249 = 16 * numPlanets_1999A2;
              while ( v152 > 0 )
              {
                --v152;
                v248 -= 17;
                v249 -= 16;
                if ( v152 != v209 )
                {
                  v144 = 0;
                  v133 = *(uint8_t *)(v248 + (uint8_t*)planets_1930D4 + 2);
                  LOWORD(v134) = sub_D3576(v127, (int16_t)v115, v133, 0, v144);
                  if ( (int16_t)v134 <= 2 )
                  {
                    ServiceAudioTick_FE8BE(0, (int16_t)v115, v133, v115);
                    v208 += *(uint16_t *)(v221 + v249 + dword_1AA1BC);
                  }
                }
              }
              v135 = *(int16_t *)((char *)&v145[8 * (int16_t)v115] + v221) + (v208 >> 4);
              v114 = 32 * (int16_t)v115;
              *(_DWORD *)(v197 + v114 + dword_1AA210) = v135;
              v184 = (v184 + 7) >> 3;
              *(_DWORD *)(v197 + v114 + dword_1AA1E0) = ((unsigned int)(v135 + 7) >> 3) * v184;
            }
          }
        }
      }
      for ( ii = numPlayers_199998; ii > 0; sub_DBE84(ii) )
        --ii;
      v137 = numPlayers_199998;
      v138 = 3753 * numPlayers_199998;
      v253 = v138;
      while ( v137 > 0 )
      {
        v253 -= 3753;
        v139 = numStars_19999A;
        v216 = v253;
        v138 = 113 * numStars_19999A;
        --v137;
        v163 = v138;
        while ( v139 > 0 )
        {
          v163 -= 113;
          v138 = v137 + v163 + ((uint8_t*)stars_19306C);
          --v139;
          if ( *(char *)(v138 + 103) >= 8 )
          {
            v140 = (uint8_t*)players_197F98;
            v141 = *(char *)(v138 + 103);
            *(_BYTE *)(v138 + 103) = -1;
            v138 = v216;
            v142 = v141 - 8;
            if ( !*(_BYTE *)(v140 + v216 + 36) )
            {
              v138 = 3753 * v142;
              if ( !*(_BYTE *)(v140 + 3753 * v142 + 36) )
              {
                LOBYTE(v138) = CanGiveStarSystem_E4A09(v139, v137, v142);
                if ( (_BYTE)v138 )
                  sub_E4AB3(v139, v137, v142);
              }
            }
          }
        }
      }
      nullsub_14(v138);
      for ( jj = 113 * numStars_19999A + ((uint8_t*)stars_19306C); jj > ((uint8_t*)stars_19306C); jj -= 113 )
        *(_BYTE *)(jj - 61) = 0;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD2AA3 je epilog funkce */
    }
    v99 = 129 * *(int16_t *)(dword_1AA1D4 + 2 * (int16_t)m) + ((uint8_t*)ships_197F9C);
    if ( *(int16_t *)(v99 + 101) >= 72 )
    {
      v96 = 2 * numStars_19999A + 146 * *(char *)(v99 + 99) + dword_1AA1C8;
      v97 = *(int16_t *)v96;
      if ( v97 != -1 )
        continue;
    }
    else
    {
      v96 = 146 * *(char *)(v99 + 99) + dword_1AA1C8 + 2 * *(int16_t *)(v99 + 101);
      v97 = *(int16_t *)v96;
      if ( v97 != -1 )
        continue;
    }
    *(_WORD *)v96 = m;
  }
}
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 183554: using guessed type _UNKNOWN *off_183554;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1AA1B4: using guessed type int dword_1AA1B4;
// 1AA1B8: using guessed type int dword_1AA1B8;
// 1AA1BC: using guessed type int dword_1AA1BC;
// 1AA1C0: using guessed type int dword_1AA1C0;
// 1AA1C4: using guessed type int dword_1AA1C4;
// 1AA1C8: using guessed type int dword_1AA1C8;
// 1AA1CC: using guessed type int dword_1AA1CC;
// 1AA1D0: using guessed type int dword_1AA1D0;
// 1AA1D4: using guessed type int dword_1AA1D4;
// 1AA1D8: using guessed type int dword_1AA1D8;
// 1AA1DC: using guessed type int dword_1AA1DC;
// 1AA1E0: using guessed type int dword_1AA1E0;
// 1AA1E4: using guessed type int dword_1AA1E4;
// 1AA1E8: using guessed type int dword_1AA1E8;
// 1AA1EC: using guessed type int dword_1AA1EC;
// 1AA1F0: using guessed type int dword_1AA1F0;
// 1AA1F4: using guessed type int dword_1AA1F4;
// 1AA1F8: using guessed type int dword_1AA1F8;
// 1AA1FC: using guessed type int dword_1AA1FC;
// 1AA200: using guessed type int dword_1AA200;
// 1AA204: using guessed type int dword_1AA204;
// 1AA208: using guessed type int dword_1AA208;
// 1AA20C: using guessed type int dword_1AA20C;
// 1AA210: using guessed type int dword_1AA210;
// 1AA214: using guessed type int dword_1AA214;
// 1AA218: using guessed type int16_t word_1AA218;


//----- (000D574D) --------------------------------------------------------
_DWORD *sub_D574D(int a1, int a2)
{
  nullsub_14(a1);
  return ReleaseBlock_1113CC(mainPool_192ED4, a2);
}
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000D5761) --------------------------------------------------------
int CompareColoniesByBlockade_D5761(uint8_t *a1, uint8_t *a2)
{
  int v2; // ebx
  int v3; // edx

  v2 = (uint8_t*)colonies_192B18 + 361 * *a1;
  v3 = (uint8_t)IsColonyBlockaded_DF8C1(361 * *a2 + (uint8_t*)colonies_192B18);
  return v3 - (uint8_t)IsColonyBlockaded_DF8C1(v2);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D5795) --------------------------------------------------------
int sub_D5795()
{
  char *v0; // ebx
  int result; // eax

  word_1AA238 = 0;
  word_1AA23A = 0;
  word_1AA236 = 0;
  memset(dword_1AA22C, 0, 13 * numColonies_199996);
  v0 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
  while ( (unsigned int)v0 > (uint8_t*)colonies_192B18 )
  {
    v0 -= 361;
    if ( *v0 == word_1AA234 && !IsEvent25AtColony_2341E((int)((uint8_t*)v0 - (uint8_t*)colonies_192B18) / 361) && !v0[6] )
    {
      *(_BYTE *)(dword_1AA22C + 13 * word_1AA238) = (int)((uint8_t*)v0 - (uint8_t*)colonies_192B18) / 361;
      if ( (uint8_t)IsColonyBlockaded_DF8C1((int)v0) )
        ++word_1AA23A;
      else
        ++word_1AA236;
      ++word_1AA238;
    }
  }
  qsort(dword_1AA22C, word_1AA238, 13, CompareColoniesByBlockade_D5761);   /* vlna 84: komparator z asm */
  dword_1AA220 = dword_1AA22C;
  result = 13 * word_1AA23A + dword_1AA22C;
  dword_1AA230 = result;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;
// 1AA220: using guessed type int dword_1AA220;
// 1AA22C: using guessed type int dword_1AA22C;
// 1AA230: using guessed type int dword_1AA230;
// 1AA234: using guessed type int16_t word_1AA234;
// 1AA236: using guessed type int16_t word_1AA236;
// 1AA238: using guessed type int16_t word_1AA238;
// 1AA23A: using guessed type int16_t word_1AA23A;


//----- (000D589B) --------------------------------------------------------
void sub_D589B()
{
  uint8_t *i; // edx

  for ( i = (uint8_t *)(13 * word_1AA238 + dword_1AA22C);
        (unsigned int)i > dword_1AA22C;
        sub_D2754(361 * *i + (uint8_t*)colonies_192B18) )
  {
    i -= 13;
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA22C: using guessed type int dword_1AA22C;
// 1AA238: using guessed type int16_t word_1AA238;


//----- (000D58D4) --------------------------------------------------------
int16_t sub_D58D4( int a1)
{
  int v1; // eax
  uint8_t *v2; // esi
  int v3; // ecx
  int v4; // eax
  int v5; // edx
  uint8_t v6; // dl
  int16_t v7; // bx
  /* wave 182: v9..v21 are one 50-byte record in the frame (ebp-38h) */
  _BYTE blkD58D4_v9[50];
#define v9 ((_BYTE *)(blkD58D4_v9 + 0))
#define v10 (*(char *)(blkD58D4_v9 + 25))
#define v11 (*(char *)(blkD58D4_v9 + 29))
#define v12 (*(char *)(blkD58D4_v9 + 30))
#define v13 (*(char *)(blkD58D4_v9 + 31))
#define v14 (*(char *)(blkD58D4_v9 + 32))
#define v15 (*(char *)(blkD58D4_v9 + 33))
#define v16 (*(char *)(blkD58D4_v9 + 34))
#define v17 (*(char *)(blkD58D4_v9 + 35))
#define v18 (*(char *)(blkD58D4_v9 + 36))
#define v19 (*(char *)(blkD58D4_v9 + 39))
#define v20 (*(char *)(blkD58D4_v9 + 43))
#define v21 (*(char *)(blkD58D4_v9 + 49))
  char v22; // [esp+34h] [ebp-4h]

  v22 = a1;
  v1 = 13 * word_1AA238;
  v2 = (uint8_t *)(v1 + dword_1AA22C);
  while ( (unsigned int)v2 > dword_1AA22C )
  {
    v2 -= 13;
    v3 = 361 * *v2 + (uint8_t*)colonies_192B18;
    if ( !v22 )
    {
      v4 = *(int16_t *)(v3 + 277);
      if ( v4 != -1 )
      {
        v1 = v4 != -3 && v4 != -2 && v4 != -10;
        if ( v1 )
          continue;
      }
    }
    v1 = *(int16_t *)(v3 + 277);
    if ( v1 <= -100 )
    {
      v5 = -129 * (v1 + 100);
      LOWORD(v1) = ((uint8_t*)ships_197F9C);
      if ( *(_BYTE *)(v5 + ((uint8_t*)ships_197F9C) + 100) == 4 )
        return v1;
    }
    memset(v9, 0, 50);
    v21 = 55;
    if ( *(_BYTE *)(v3 + 10) >= 5u && *(_BYTE *)(dword_1AA21C + 443) == 3 && !*(_BYTE *)(v3 + 349) )
      v19 = *(_BYTE *)(v3 + 10) + 25;
    if ( *(_BYTE *)(v3 + 10) >= 5u && *(_BYTE *)(dword_1AA21C + 414) == 3 && !*(_BYTE *)(v3 + 339) )
      v11 = *(_BYTE *)(v3 + 10) + 20;
    if ( *(_BYTE *)(dword_1AA21C + 457) == 3 && !*(_BYTE *)(v3 + 353) )
      v20 = 20;
    if ( *(_BYTE *)(dword_1AA21C + 366) == 3 && !*(_BYTE *)(v3 + 331) )
      v9[21] = 20;
    if ( *(_BYTE *)(dword_1AA21C + 301) == 3 && !*(_BYTE *)(v3 + 317) )
      v9[7] = 35;
    if ( *(_BYTE *)(dword_1AA21C + 435) == 3 && !*(_BYTE *)(v3 + 346) )
      v18 = 20;
    if ( *(_BYTE *)(dword_1AA21C + 328) == 3 && !*(_BYTE *)(v3 + 322) )
      v9[12] = 10;
    if ( *(_BYTE *)(dword_1AA21C + 433) == 3 && !*(_BYTE *)(v3 + 344) )
      v16 = 7;
    if ( *(_BYTE *)(v3 + 10) >= 5u && *(_BYTE *)(dword_1AA21C + 431) == 3 && !*(_BYTE *)(v3 + 343) )
      v15 = *(_BYTE *)(v3 + 10) + 15;
    if ( *(_BYTE *)(v3 + 10) >= 5u && !*(_BYTE *)(dword_1AA21C + 1437) )
    {
      if ( *(_BYTE *)(dword_1AA21C + 434) == 3 && !*(_BYTE *)(v3 + 345) )
        v17 = 20;
      if ( *(_BYTE *)(dword_1AA21C + 415) == 3 && !*(_BYTE *)(v3 + 340) )
        v12 = 10;
    }
    if ( players_197F98[((uint8_t*)dword_1AA21C - (uint8_t*)players_197F98) / 3753].traits[0] / 2 != 3 )
    {
      if ( (unsigned int)(players_197F98[((uint8_t*)dword_1AA21C - (uint8_t*)players_197F98) / 3753].traits[0] / 2) <= 1 )
      {
        if ( *(_BYTE *)(dword_1AA21C + 382) == 3 && !*(_BYTE *)(v3 + 332) && !*(_BYTE *)(v3 + 312) )
          v9[22] = 37;
        if ( *(_BYTE *)(dword_1AA21C + 293) == 3 && !*(_BYTE *)(v3 + 312) && !*(_BYTE *)(v3 + 332) )
          v9[2] = 10;
      }
      if ( *(_BYTE *)(v3 + 10) >= 3u && *(_BYTE *)(dword_1AA21C + 365) == 3 && !*(_BYTE *)(v3 + 330) )
        v9[20] = *(_BYTE *)(v3 + 10) + 25;
      if ( *(_BYTE *)(v3 + 10) >= 3u && *(_BYTE *)(dword_1AA21C + 420) == 3 && !*(_BYTE *)(v3 + 341) )
        v13 = *(_BYTE *)(v3 + 10) + 10;
    }
    if ( *(_BYTE *)(dword_1AA21C + 340) == 3 && !*(_BYTE *)(v3 + 325) )
      v9[15] = 30;
    if ( *(int16_t *)(v3 + 8) >= 5 && !v2[12] )
    {
      if ( *(_BYTE *)(dword_1AA21C + 329) == 3 && !*(_BYTE *)(v3 + 323) )
        v9[13] = ISqrt_134C92(*(int16_t *)(v3 + 8)) + 8;
      if ( *(_BYTE *)(dword_1AA21C + 298) == 3 && !*(_BYTE *)(v3 + 315) )
        v9[5] = ISqrt_134C92(*(int16_t *)(v3 + 8)) + 8;
      if ( *(_BYTE *)(dword_1AA21C + 421) == 3 && !*(_BYTE *)(v3 + 342) )
        v14 = 10;
    }
    if ( *(_BYTE *)(dword_1AA21C + 410) == 3 && !*(_BYTE *)(v3 + 335) )
    {
      v6 = planets_1930D4[*(int16_t *)(v3 + 2)].gravity;
      if ( v6 )
      {
        if ( v6 <= 1u )
        {
          if ( !*(_BYTE *)(dword_1AA21C + 2217) )
            goto LABEL_94;
LABEL_89:
          v10 = 10;
          goto LABEL_94;
        }
        if ( v6 == 2 && !*(_BYTE *)(dword_1AA21C + 2218) )
          v10 = 20;
      }
      else if ( !*(_BYTE *)(dword_1AA21C + 2217) )
      {
        goto LABEL_89;
      }
    }
LABEL_94:
    LOWORD(v1) = RandomWeightedIndexBytes_FE8DA((const uint8_t *)v9, 50);
    v7 = v1;
    if ( (int16_t)v1 < 49 )
    {
      LOWORD(v1) = ClearBuildQueue_B20A1(((uint8_t*)v3 - (uint8_t*)colonies_192B18) / 361);
      *(_WORD *)(v3 + 277) = v7;
    }
  }
  return v1;
#undef v9
#undef v10
#undef v11
#undef v12
#undef v13
#undef v14
#undef v15
#undef v16
#undef v17
#undef v18
#undef v19
#undef v20
#undef v21
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 1AA21C: using guessed type int dword_1AA21C;
// 1AA22C: using guessed type int dword_1AA22C;
// 1AA238: using guessed type int16_t word_1AA238;


//----- (000D5CEE) --------------------------------------------------------
void sub_D5CEE()
{
  uint8_t *v0; // ebx
  int v1; // eax
  uint8_t *v2; // edi
  char *v3; // esi
  char v4[94]; // [esp+0h] [ebp-64h] BYREF
  int16_t v5; // [esp+5Eh] [ebp-6h]

  v5 = 0;
  v0 = (uint8_t *)(13 * word_1AA238 + dword_1AA22C);
  while ( (unsigned int)v0 > dword_1AA22C )
  {
    v0 -= 13;
    v1 = colonies_192B18[*v0].buildQueue[0];
    if ( v1 <= -100 )
    {
      v2 = (uint8_t *)(-129 * (v1 + 100) + ((uint8_t*)ships_197F9C));
      if ( !v2[17] )
      {
        if ( v2[16] >= 5u )
        {
          if ( !v5 )
            sub_56460(word_1AA234, v4);
          v3 = v4;
        }
        else
        {
          v3 = (char *)(dword_1AA21C + 806 + 99 * v2[16]);
        }
        qmemcpy(v2, v3, 0x63u);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F9C: using guessed type int ships_197F9C;
// 1AA21C: using guessed type int dword_1AA21C;
// 1AA22C: using guessed type int dword_1AA22C;
// 1AA234: using guessed type int16_t word_1AA234;
// 1AA238: using guessed type int16_t word_1AA238;


//----- (000D5D99) --------------------------------------------------------
_WORD *sub_D5D99(int a1)
{
  _WORD *result; // eax
  int v3; // edx
  int v4; // ebx

  result = (_WORD *)((uint8_t*)players_197F98 + 3753 * a1);
  if ( (int16_t)result[28] < 0 || (int16_t)result[88] < 0 )
  {
    v3 = 3753 * a1;
    v4 = 1 - *(int16_t *)(v3 + (uint8_t*)players_197F98 + 56) * (uint8_t)difficulty_199CB0;
    if ( (int)Random_1247A0(0x32u) > v4 )
    {
      result = (_WORD *)(v3 + (uint8_t*)players_197F98);
      if ( !*(_WORD *)(v3 + (uint8_t*)players_197F98 + 54) )
      {
        if ( difficulty_199CB0 )
          result[27] = 5;
      }
    }
    else
    {
      result = (_WORD *)(uint8_t*)players_197F98;
      *(_WORD *)(v3 + (uint8_t*)players_197F98 + 54) += 5;
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000D5E19) --------------------------------------------------------
void sub_D5E19()
{
  int16_t *v0; // edx
  unsigned int v1; // edx
  int v2; // eax
  int v3; // ebx
  int v4; // [esp+0h] [ebp-18h]
  int16_t *v5; // [esp+4h] [ebp-14h]
  int v6; // [esp+8h] [ebp-10h]
  int v7; // [esp+Ch] [ebp-Ch]
  int v8; // [esp+10h] [ebp-8h]
  int16_t *v9; // [esp+14h] [ebp-4h]

  v0 = (int16_t *)(3002 * word_1AA234 + dword_1AA1C4);
  v9 = v0;
  v8 = *v0;
  if ( stardate_192FD8 > 35035 && *v0 )
  {
    v1 = 2 * (*(_DWORD *)&v0[3 * *v0 - 1] + (uint8_t)byte_D575C[(uint8_t)difficulty_199CB0]);
    v7 = Random_1247A0(0x384u) <= v1;
    if ( *(int16_t *)(58 * word_1AA234 + dword_1AA204) < 2
      || (int)Random_1247A0((int16_t)players_197F98[word_1AA234].totalPop) <= 8 )
    {
      v7 = 0;
    }
    v5 = &v9[3 * v8];
    v4 = (int)&v9[3 * v8 + 1];
    v6 = (int)&v9[3 * v8 + 4];
    while ( v8 && v7 )
    {
      v5 -= 3;
      v2 = ((uint8_t*)ships_197F9C) + 129 * v5[1];
      v3 = *(int16_t *)(v2 + 101);
      v4 -= 6;
      v6 -= 6;
      --v8;
      if ( !*(_BYTE *)(10 * v3 + dword_1AA1D8 + 3)
        && (~(1 << word_1AA234) & stars_19306C[v3].hasColony) == 0 )
      {
        if ( *(_BYTE *)(v2 + 16) >= 5u )
          sub_56460(word_1AA234, (char *)v2);
        else
          qmemcpy((void *)v2, (void *)(99 * *(uint8_t *)(v2 + 16) + dword_1AA21C + 806), 0x63u);
        --*v9;
        --v7;
        memmove(v4, v6, 6 * (*v9 - v8));
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 192FD8: using guessed type int stardate_192FD8;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1C4: using guessed type int dword_1AA1C4;
// 1AA1D8: using guessed type int dword_1AA1D8;
// 1AA204: using guessed type int dword_1AA204;
// 1AA21C: using guessed type int dword_1AA21C;
// 1AA234: using guessed type int16_t word_1AA234;


//----- (000D5FA9) --------------------------------------------------------
/* wave 183: qsort comparator - (b is type 8/9) - (a is type 8/9), tail loc_D578F `sub edx, eax` */
int sub_D5FA9(const void *a, const void *b)
{
  const uint32_t ta = *(const uint32_t *)a & 0xF;
  const uint32_t tb = *(const uint32_t *)b & 0xF;
  return (tb == 8 || tb == 9) - (ta == 8 || ta == 9);
}


//----- (000D5FE1) --------------------------------------------------------
void sub_D5FE1(uint8_t *a1)
{
  char *v2; // edi
  char v3; // al
  int16_t v4; // dx
  unsigned int v5; // eax
  int v6; // ebx
  unsigned int v7; // ebx
  unsigned int v8; // ebx
  char v9; // bl
  int v10; // eax
  int v11; // edx
  uint8_t v12; // al
  char *v13; // [esp+0h] [ebp-8h]
  char v14; // [esp+4h] [ebp-4h]

  v2 = (char *)(361 * *a1 + (uint8_t*)colonies_192B18);
  v3 = players_197F98[*v2].unknown1420[17];
  a1[3] = 0;
  v14 = v3;
  a1[1] = 0;
  a1[2] = 0;
  v13 = v2 + 12;
  v4 = 0;
  v5 = (unsigned int)&v2[4 * (uint8_t)v2[10] + 12];
  while ( 1 )
  {
    if ( v5 <= (unsigned int)v13 )
    {
      if ( 2 * v4 < (uint8_t)v2[10] )
      {
        v10 = 3753 * *v2 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v10 + 2225) )
        {
          if ( *(int16_t *)(v10 + 176) >= 0 )
            a1[12] = 1;
        }
      }
      v11 = (uint8_t)v2[10];
      dword_1AA224 = (int)v2;
      qsort(v13, v11, 4, sub_D5FA9);   /* vlna 84: komparator z asm */
      a1[4] = a1[3];
      v12 = v2[10];
      a1[5] = v12;
      a1[6] = v12;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
    }
    v5 -= 4;
    v6 = *(_DWORD *)v5 & 0xF;
    if ( v6 == 8 || v6 == 9 )
    {
      ++a1[3];
      v7 = *(_DWORD *)v5 << 23 >> 30;
      if ( !v7 )
      {
        ++a1[1];
        goto LABEL_12;
      }
      if ( v7 <= 1 )
      {
        ++a1[2];
        goto LABEL_12;
      }
      if ( v7 != 2 || !v14 )
        goto LABEL_12;
    }
    *(_BYTE *)(v5 + 1) &= ~2u;
LABEL_12:
    v8 = *(_DWORD *)v5 & 0xF;
    if ( v8 < 8 && !(uint8_t)players_197F98[v8].traits[23] )
    {
      if ( (*(_BYTE *)(v5 + 1) & 4) == 0 || (v9 = v2[303], (uint8_t)v9 >= 2u) && (uint8_t)v9 <= 3u )
        ++v4;
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA224: using guessed type int dword_1AA224;


//----- (000D6125) --------------------------------------------------------
int sub_D6125(char *a1, int a2)
{
  int v3; // eax
  int v4; // edi
  int v5; // eax

  v3 = sub_DDFD3(a1, a2, 0);
  v4 = v3;
  v5 = sub_DDFD3(a1, a2, 1);
  return v4 - v5;
}


//----- (000D614D) --------------------------------------------------------
int sub_D614D(int a1, int a2)
{
  char *v3; // edi
  int16_t v4; // ax
  int16_t v5; // ax
  char *v6; // edi
  int16_t v7; // ax
  int16_t v8; // ax
  int16_t v9; // ax
  int v10; // ecx
  int16_t v11; // ax
  int16_t v13; // [esp+0h] [ebp-8h]
  int16_t v14; // [esp+4h] [ebp-4h]
  int16_t v15; // [esp+4h] [ebp-4h]

  v3 = (char *)dword_1AA224;
  v4 = sub_DDFD3((char *)dword_1AA224, a1, 0);
  v14 = v4;
  v5 = sub_DDFD3(v3, a1, 1);
  v13 = v14 - v5;
  v6 = (char *)dword_1AA224;
  v7 = sub_DDFD3((char *)dword_1AA224, a2, 0);
  v15 = v7;
  v8 = sub_DDFD3(v6, a2, 1);
  if ( v15 - v8 != v13 )
    return (int16_t)(v15 - v8) - v13;
  v9 = sub_DDFD3((char *)dword_1AA224, a1, 0);
  v10 = v9;
  v11 = sub_DDFD3((char *)dword_1AA224, a2, 0);
  return v10 - v11;
}
// 1AA224: using guessed type int dword_1AA224;


//----- (000D61E7) --------------------------------------------------------
void sub_D61E7(uint8_t *a1)
{
  int v2; // edi
  int v3; // eax
  char v4; // al
  int v5; // edx
  uint8_t v6; // al

  v2 = 361 * *a1 + (uint8_t*)colonies_192B18;
  sub_D5FE1(a1);
  dword_1AA224 = v2;
  qsort(v2 + 12 + 4 * a1[3], *(uint8_t *)(v2 + 10) - a1[3], 4, sub_D614D);   /* vlna 84: komparator z asm */
  if ( *(_BYTE *)(v2 + 221) )
  {
    while ( 1 )
    {
      RecalculateColony_E1D59((char *)v2);
      if ( a1[4] >= a1[5] )
        break;
      if ( 2 * *(int16_t *)(v2 + 231) >= *(uint8_t *)(v2 + 254)
                                       + *(uint8_t *)(v2 + 253)
                                       + *(uint8_t *)(v2 + 252)
                                       + *(uint8_t *)(v2 + 255) )
      {
        v3 = --a1[5];
        *(_WORD *)(v2 + 4 * v3 + 12) &= 0xFE7Fu;
        *(_BYTE *)(v2 + 4 * v3 + 12) |= 0x80u;
        *(_BYTE *)(v2 + 4 * a1[5] + 13) |= 2u;
      }
      else if ( a1[1] < *(_BYTE *)(v2 + 224) )
      {
        *(_WORD *)(v2 + 4 * a1[4] + 12) &= 0xFE7Fu;
        *(_BYTE *)(v2 + 4 * a1[4] + 13) |= 2u;
        ++a1[1];
        ++a1[4];
      }
      else if ( g_orion150 && !*(_BYTE *)(v2 + 221) )   /* 1.50 D6286: jnb loc_D622D */
      {
        goto LABEL_D62C4;
      }
    }
  }
  else
  {
LABEL_D62C4:
    if ( IsColonyResearchBlocked_23DFE(*a1) )
      v4 = 2;
    else
      v4 = 1;
    v5 = (v4 & 3) << 7;
    while ( 1 )
    {
      v6 = a1[4];
      if ( v6 >= a1[5] )
        break;
      *(_WORD *)(v2 + 4 * v6 + 12) &= 0xFE7Fu;
      *(_DWORD *)(v2 + 4 * v6 + 12) |= v5;
      *(_BYTE *)(v2 + 4 * a1[4]++ + 13) |= 2u;
    }
  }
  RecalculateColony_E1D59((char *)v2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE8 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA224: using guessed type int dword_1AA224;


//----- (000D6315) --------------------------------------------------------
/* wave 181: qsort comparator, rewritten from the asm (the result goes
   through loc_D61D2 `sub ecx, eax; mov eax, ecx`). */
int sub_D6315(int a1, int a2)
{
  int v2; // [ebp-4h] D(a1, 1)
  int v3; // edi     D(a2, 1)
  int v4; // [ebp-8h] D(a1, 2)
  int v5; // eax     D(a2, 2)
  int v6; // edx

  v2 = sub_DDFD3((char *)dword_1AA224, a1, 1);
  v3 = sub_DDFD3((char *)dword_1AA224, a2, 1);
  v4 = sub_DDFD3((char *)dword_1AA224, a1, 2);
  v5 = sub_DDFD3((char *)dword_1AA224, a2, 2);
  v5 -= v3;
  v6 = v4 - v2;
  if ( (int16_t)v6 != (int16_t)v5 )
    return (int16_t)v5 - (int16_t)v6;
  if ( (int16_t)v3 != (int16_t)v2 )
    return (int16_t)v2 - (int16_t)v3;
  return (*(_DWORD *)a1 & 0xF) - (*(_DWORD *)a2 & 0xF);
}
// 1AA224: using guessed type int dword_1AA224;


//----- (000D63A6) --------------------------------------------------------
/* wave 181: qsort comparator, rewritten from the asm - it compared nothing
   and returned garbage. */
int sub_D63A6(int a1, int a2)
{
  int v2; // edi     D(a1, 0)
  int v3; // [ebp-8h] D(a1, 1)
  int v4; // [ebp-Ch] score of a1
  int v5; // [ebp-4h] D(a2, 0)
  int v6; // [ebp-10h] D(a2, 1)
  int v7; // eax     score of a2

  if ( !*(_BYTE *)(dword_1AA224 + 221) )
    return sub_D6315(a1, a2);
  v2 = sub_DDFD3((char *)dword_1AA224, a1, 0);
  v3 = sub_DDFD3((char *)dword_1AA224, a1, 1);
  v4 = v2 + sub_DDFD3((char *)dword_1AA224, a1, 2) - 2 * v3;
  v5 = sub_DDFD3((char *)dword_1AA224, a2, 0);
  v6 = sub_DDFD3((char *)dword_1AA224, a2, 1);
  v7 = sub_DDFD3((char *)dword_1AA224, a2, 2) + v5 - 2 * v6;
  if ( (int16_t)v7 != (int16_t)v4 )
    return (int16_t)v7 - (int16_t)v4;
  if ( (int16_t)v2 != (int16_t)v5 )
    return (int16_t)v5 - (int16_t)v2;
  if ( (int16_t)v3 != (int16_t)v6 )
    return (int16_t)v3 - (int16_t)v6;
  return (*(_DWORD *)a1 & 0xF) - (*(_DWORD *)a2 & 0xF);
}
// 1AA224: using guessed type int dword_1AA224;


//----- (000D648A) --------------------------------------------------------
void sub_D648A(uint8_t *a1)
{
  char *v2; // esi
  uint8_t v3; // al
  int v4; // edi
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // ax
  int16_t v8; // ax
  int v9; // [esp+0h] [ebp-8h]
  int16_t v10; // [esp+4h] [ebp-4h]

  v2 = (char *)(361 * *a1 + (uint8_t*)colonies_192B18);
  v3 = a1[4];
  if ( v3 >= a1[5] )
  {
    *((_WORD *)a1 + 4) = -32767;
    *((_WORD *)a1 + 5) = 0x7FFF;
  }
  else
  {
    v4 = (int)&v2[4 * v3 + 12];
    v9 = (int)&v2[4 * a1[5] + 8];
    v5 = sub_DDFD3(v2, v4, 2);
    v10 = v5;
    v6 = sub_DDFD3(v2, v4, 1);
    *((_WORD *)a1 + 4) = v10 - v6;
    v7 = sub_DDFD3(v2, v9, 2);
    LOWORD(v4) = v7;
    v8 = sub_DDFD3(v2, v9, 1);
    *((_WORD *)a1 + 5) = v4 - v8;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D652C) --------------------------------------------------------
void sub_D652C(uint8_t *a1)
{
  int v2; // edi
  char *v3; // eax
  int v4; // eax
  int v5; // [esp+0h] [ebp-4h]

  v2 = 361 * *a1 + (uint8_t*)colonies_192B18;
  v5 = (*(uint8_t *)(v2 + 10) + 4) / 5;
  sub_D5FE1(a1);
  dword_1AA224 = v2;
  qsort(v2 + 12 + 4 * a1[3], *(uint8_t *)(v2 + 10) - a1[3], 4, sub_D63A6);   /* vlna 84: komparator z asm */
  if ( IsColonyResearchBlocked_23DFE(*a1) )
    v5 = 0;
  v3 = (char *)v2;
  while ( 1 )
  {
    RecalculateColony_E1D59(v3);
    if ( a1[4] >= a1[6]
      || a1[2] >= v5
      && 2 * *(int16_t *)(v2 + 233) >= *(uint8_t *)(v2 + 259)
                                     + *(uint8_t *)(v2 + 258)
                                     + *(uint8_t *)(v2 + 256)
                                     + *(uint8_t *)(v2 + 257) )
    {
      break;
    }
    v4 = --a1[6];
    *(_WORD *)(v2 + 4 * v4 + 12) &= 0xFE7Fu;
    *(_BYTE *)(v2 + 4 * v4 + 12) |= 0x80u;
    *(_BYTE *)(v2 + 4 * a1[6] + 13) |= 2u;
    v3 = (char *)v2;
    ++a1[2];
  }
  a1[5] = a1[6];
  a1[7] = *(_BYTE *)(v2 + 8);
  dword_1AA224 = v2;
  qsort(4 * a1[3] + v2 + 12, a1[5] - a1[4], 4, sub_D6315);   /* vlna 84: komparator z asm */
  sub_D648A(a1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA224: using guessed type int dword_1AA224;


//----- (000D664B) --------------------------------------------------------
void sub_D664B(uint8_t *a1)
{
  int v1; // edx
  int v2; // ebx
  int v3; // ebx
  int v4; // edx

  v1 = 361 * *a1;
  v2 = (uint8_t*)colonies_192B18;
  --a1[5];
  v3 = v1 + v2;
  v4 = a1[5];
  *(_WORD *)(v3 + 4 * v4 + 12) &= 0xFE7Fu;
  *(_BYTE *)(v3 + 4 * v4 + 12) |= 0x80u;
  *(_BYTE *)(v3 + 4 * a1[5] + 13) |= 2u;
  sub_D648A(a1);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D6682) --------------------------------------------------------
void sub_D6682(uint8_t *a1)
{
  int v1; // ebx
  int v2; // edx

  v1 = 361 * *a1 + (uint8_t*)colonies_192B18;
  v2 = a1[4];
  *(_WORD *)(v1 + 4 * v2 + 12) &= 0xFE7Fu;
  *(_BYTE *)(v1 + 4 * v2 + 13) |= 1u;
  *(_BYTE *)(v1 + 4 * a1[4]++ + 13) |= 2u;
  sub_D648A(a1);   /* wave 184: D66B1 jmp D667A */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D66B3) --------------------------------------------------------
void sub_D66B3(int a1)
{
  int v1; // ebx
  int v2; // ecx
  unsigned int v3; // eax
  uint8_t *v4; // edx
  int16_t v5; // si
  int v6; // esi
  int v7; // eax
  uint8_t *v8; // eax
  int v9; // edi
  int16_t v10; // si
  unsigned int v11; // eax
  int v12; // esi
  int v13; // eax
  int v14; // esi
  int v15; // eax
  char v16; // [esp+0h] [ebp-4h]

  v1 = 10;
  v2 = 18;
  v16 = 0;
  if ( *(int16_t *)(dword_1AA21C + 178) < 0 )
    v2 = ISqrt_134C92(-*(int16_t *)(dword_1AA21C + 178)) + 18;
  if ( *(_BYTE *)(dword_1AA21C + 1437) )
  {
    v1 = 0;
  }
  else if ( *(_BYTE *)(dword_1AA21C + 40) == 3 )
  {
    v1 = 12;
  }
  else if ( *(_BYTE *)(dword_1AA21C + 40) == 4 )
  {
    v2 += 2;
  }
  UpdatePlayerColonies_E2D72(word_1AA234, a1);
  while ( 1 )
  {
    while ( 1 )
    {
      if ( v16 )
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
      if ( v2 * *(int16_t *)(dword_1AA21C + 172) >= (unsigned int)(v1 * *(int16_t *)(dword_1AA21C + 170)) )
        break;
      v5 = -32767;
      v9 = dword_1AA230;
      v4 = 0;
      v3 = dword_1AA230 + 13 * word_1AA236;
      while ( v3 > dword_1AA230 )
      {
        v3 -= 13;
        if ( v5 < *(int16_t *)(v3 + 8) )
        {
          v4 = (uint8_t *)v3;
          v5 = *(_WORD *)(v3 + 8);
        }
      }
      if ( !v4 )
        goto LABEL_14;
      v6 = 361 * *v4 + (uint8_t*)colonies_192B18;
      v7 = v4[4];
      *(_WORD *)(v6 + 4 * v7 + 12) &= 0xFE7Fu;
      *(_BYTE *)(v6 + 4 * v7 + 13) |= 1u;
      *(_BYTE *)(v6 + 4 * v4[4] + 13) |= 2u;
      v8 = v4;
      ++v4[4];
LABEL_16:
      sub_D648A(v8);
      UpdateColony_E2A70(*v4, v9);
    }
    v10 = 0x7FFF;
    v9 = dword_1AA230;
    v4 = 0;
    v11 = dword_1AA230 + 13 * word_1AA236;
    while ( v11 > dword_1AA230 )
    {
      v11 -= 13;
      if ( v10 > *(int16_t *)(v11 + 10) )
      {
        v4 = (uint8_t *)v11;
        v10 = *(_WORD *)(v11 + 10);
      }
    }
    if ( v4 )
    {
      v12 = 361 * *v4;
      v13 = (uint8_t*)colonies_192B18;
      --v4[5];
      v14 = v13 + v12;
      v15 = v4[5];
      *(_WORD *)(v14 + 4 * v15 + 12) &= 0xFE7Fu;
      *(_BYTE *)(v14 + 4 * v15 + 12) |= 0x80u;
      *(_BYTE *)(v14 + 4 * v4[5] + 13) |= 2u;
      v8 = v4;
      goto LABEL_16;
    }
LABEL_14:
    v16 = 1;
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA21C: using guessed type int dword_1AA21C;
// 1AA230: using guessed type int dword_1AA230;
// 1AA234: using guessed type int16_t word_1AA234;
// 1AA236: using guessed type int16_t word_1AA236;


//----- (000D682A) --------------------------------------------------------
int sub_D682A(uint8_t *a1, _DWORD *a2)
{
  int16_t v3; // ax
  int v4; // edi
  int16_t v5; // ax
  int v6; // edi
  int result; // eax
  int16_t v8; // ax

  v3 = sub_DDFD3((char *)((uint8_t*)colonies_192B18 + 361 * *a1), (int)a2, 0);
  v4 = v3;
  if ( (*a2 & 0x180) == 0x80 )
  {
    v5 = sub_DDFD3((char *)(361 * *a1 + (uint8_t*)colonies_192B18), (int)a2, 1);
    v6 = v4 - v5;
    result = v6;
    if ( a1[7] < (int16_t)colonies_192B18[*a1].pollution )
      return v6 + 1000;
  }
  else
  {
    v8 = sub_DDFD3((char *)(361 * *a1 + (uint8_t*)colonies_192B18), (int)a2, 2);
    return v4 - v8;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000D68CB) --------------------------------------------------------
/* wave 181: qsort comparator, rewritten from the asm. */
int sub_D68CB(_DWORD *a1, _DWORD *a2)
{
  int v2; // [ebp-Ch]
  int v3; // [ebp-8h]
  int v4; // edi
  int v5; // eax
  unsigned int v6; // eax
  unsigned int v7; // edx

  v2 = (int16_t)sub_DDFD3((char *)dword_1AA224, (int)(intptr_t)a1, 0);
  v3 = (int16_t)sub_DDFD3((char *)dword_1AA224, (int)(intptr_t)a2, 0);
  if ( (*a1 & 0x180) == 0x80 )
  {
    v4 = v2 - (int16_t)sub_DDFD3((char *)dword_1AA224, (int)(intptr_t)a1, 1);
    if ( *(uint8_t *)(dword_1AA228 + 7) < *(int16_t *)(dword_1AA224 + 8) )
      v4 += 1000;
  }
  else
  {
    v4 = v2 - (int16_t)sub_DDFD3((char *)dword_1AA224, (int)(intptr_t)a1, 2);
  }
  if ( (*a2 & 0x180) == 0x80 )
  {
    v5 = v3 - (int16_t)sub_DDFD3((char *)dword_1AA224, (int)(intptr_t)a2, 1);
    if ( *(uint8_t *)(dword_1AA228 + 7) < *(int16_t *)(dword_1AA224 + 8) )
      v5 += 1000;
  }
  else
  {
    v5 = v3 - (int16_t)sub_DDFD3((char *)dword_1AA224, (int)(intptr_t)a2, 2);
  }
  if ( v4 != v5 )
    return v5 - v4;
  if ( v2 != v3 )
    return v2 - v3;
  v6 = (*a1 << 23) >> 30;
  v7 = (*a2 << 23) >> 30;
  if ( v6 == v7 )
  {
    v6 = *a1 & 0xF;
    v7 = *a2 & 0xF;
  }
  return v6 - v7;
}
// 1AA224: using guessed type int dword_1AA224;
// 1AA228: using guessed type int dword_1AA228;


//----- (000D6A00) --------------------------------------------------------
void sub_D6A00(uint8_t *a1)
{
  int v2; // edi
  int v3; // edx
  int v4; // eax
  int v5; // edx

  v2 = 361 * *a1 + (uint8_t*)colonies_192B18;
  v3 = *(int16_t *)(v2 + 8);
  *(_WORD *)(v2 + 4 * a1[4] + 12) &= 0xFE7Fu;
  *(_BYTE *)(v2 + 4 * a1[4]++ + 13) |= 2u;
  ++a1[1];
  RecalculateColony_E1D59((char *)v2);
  if ( *(int16_t *)(v2 + 8) < v3 )
  {
    dword_1AA224 = 361 * *a1 + (uint8_t*)colonies_192B18;
    v4 = a1[4];
    v5 = a1[5] - v4;
    dword_1AA228 = (int)a1;
    qsort(dword_1AA224 + 12 + 4 * v4, v5, 4, sub_D68CB);   /* vlna 84: komparator z asm */
  }
  if ( a1[1] >= *(_BYTE *)(v2 + 224) || a1[4] >= *(_BYTE *)(v2 + 10) )
    *((_WORD *)a1 + 4) = -32767;
  else
    *((_WORD *)a1 + 4) = sub_D682A(a1, (_DWORD *)((uint8_t*)colonies_192B18 + 361 * *a1 + 12 + 4 * a1[4]));
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE8 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA224: using guessed type int dword_1AA224;
// 1AA228: using guessed type int dword_1AA228;


//----- (000D6AD4) --------------------------------------------------------
void sub_D6AD4()
{
  int v0; // edi
  uint8_t *v1; // esi
  int v2; // edx
  int v3; // ebx
  int v4; // eax
  int v5; // eax
  int v6; // ebx
  int v7; // eax
  int v8; // edx
  int v9; // esi
  int v10; // esi
  int v11; // ebx
  uint8_t *v12; // eax
  int v13; // esi
  uint8_t *v14; // esi
  signed int v15; // edx
  _DWORD v16[250]; // [esp+0h] [ebp-400h] BYREF
  int v17; // [esp+3E8h] [ebp-18h]
  int v18; // [esp+3ECh] [ebp-14h]
  int v19; // [esp+3F0h] [ebp-10h]
  int v20; // [esp+3F4h] [ebp-Ch]
  char v21; // [esp+3F8h] [ebp-8h]
  char v22; // [esp+3FCh] [ebp-4h]
  _DWORD savedregs[6]; // [esp+400h] [ebp+0h] BYREF

  v22 = 0;
  v21 = 0;
  if ( word_1AA236 > 0 )
  {
    v0 = 0;
    v19 = 0;
    v1 = (uint8_t *)(13 * word_1AA236 + dword_1AA230);
    while ( (unsigned int)v1 > dword_1AA230 )
    {
      v1 -= 13;
      v2 = 361 * *v1 + (uint8_t*)colonies_192B18;
      v1[4] = v1[3];
      v1[5] = v1[6];
      if ( v1[4] < v1[5] && v1[1] < *(_BYTE *)(v2 + 224) && *(_BYTE *)(v2 + 221) )
      {
        v3 = v1[5];
        v4 = v1[4];
        dword_1AA224 = v2;
        v17 = v3 - v4;
        v18 = v2 + 12;
        dword_1AA228 = (int)v1;
        qsort(v2 + 12 + 4 * v4, v3 - v4, 4, sub_D68CB);   /* vlna 84: komparator z asm */
        *((_WORD *)v1 + 4) = sub_D682A(v1, (_DWORD *)(4 * v1[4] + v18));
        v5 = v19;
        ++v0;
        v19 += 4;
        *(_DWORD *)((char *)v16 + v5) = v1;
      }
    }
    RecalcPlayerColonies_E2D09(word_1AA234, v0);
    while ( (*(int16_t *)(dword_1AA21C + 176) < 0 || *(int16_t *)(dword_1AA21C + 56) < 0) && v0 > 0 && !v21 )
    {
      if ( *(int16_t *)(dword_1AA21C + 56) <= 0 )
      {
        v8 = -1;
        v22 = 1;
        v20 = v0;
        v11 = v0;
        while ( v20 > 0 )
        {
          v12 = (uint8_t *)(intptr_t)v16[v11 - 1];   /* wave 181: savedregs[v11 - 257] = [ebp-404h + 4*v11] */
          v13 = (uint8_t*)colonies_192B18 + 361 * *v12;
          v18 = *(uint8_t *)(v13 + 252);
          v17 = *(uint8_t *)(v13 + 253);
          v18 += v17;
          v17 = *(uint8_t *)(v13 + 254);
          --v20;
          v17 += v18;
          --v11;
          v18 = *(uint8_t *)(v13 + 255);
          if ( 2 * *(int16_t *)(v13 + 231) < v18 + v17 && (v8 == -1 || *(int16_t *)(v16[v8] + 8) < *((int16_t *)v12 + 4)) )   /* D6CC3 cmp si, [eax+8] / jge (signed) */
            v8 = v20;
        }
      }
      else
      {
        v6 = v0;
        v7 = v0;
        v8 = 0;
        while ( 1 )
        {
          v10 = v6;
          --v7;
          --v6;
          if ( v10 <= 1 )
            break;
          v9 = v16[v8];
          v17 = v16[v7];
          if ( *(int16_t *)(v9 + 8) < *(int16_t *)(v17 + 8) )   /* D6C1D cmp cx, [esi+8] / jge (signed) */
            v8 = v6;
        }
      }
      if ( v8 == -1 )
      {
        v21 = 1;
      }
      else
      {
        v14 = (uint8_t *)v16[v8];
        sub_D6A00(v14);
        UpdateColony_E2A70(*v14, v0);
        if ( v14[4] >= v14[5] || v14[1] >= (uint8_t)colonies_192B18[*v14].maxFarms )
          memmove(&v16[v8], &v16[v8 + 1], 4 * (--v0 - v8));
      }
    }
  }
  if ( v22 )
  {
    v15 = (uint8_t)difficulty_199CB0;
    if ( (int)Random_1247A0(0xAu) <= v15 )
      *(_WORD *)(dword_1AA21C + 54) += 5;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA21C: using guessed type int dword_1AA21C;
// 1AA224: using guessed type int dword_1AA224;
// 1AA228: using guessed type int dword_1AA228;
// 1AA230: using guessed type int dword_1AA230;
// 1AA234: using guessed type int16_t word_1AA234;
// 1AA236: using guessed type int16_t word_1AA236;


//----- (000D6D80) --------------------------------------------------------
void sub_D6D80(int a1)
{
  uint8_t *v1; // edx
  int v2; // ebx
  int v3; // ecx
  int i; // eax

  v1 = (uint8_t *)(dword_1AA230 + 13 * word_1AA236);
  while ( (unsigned int)v1 > dword_1AA230 )
  {
    v1 -= 13;
    v2 = 361 * *v1 + (uint8_t*)colonies_192B18;
    if ( *(int16_t *)(v2 + 277) == -2 && !*(_BYTE *)(dword_1AA21C + 1437) || IsColonyResearchBlocked_23DFE(*v1) )
    {
      v3 = v1[6] - 1;
      for ( i = v2 + 4 * v3; v1[3] <= v3 && (*(_DWORD *)(i + 12) & 0x180) == 0x80; *(_BYTE *)(i + 17) |= 1u )
      {
        i -= 4;
        *(_WORD *)(i + 16) &= 0xFE7Fu;
        --v3;
      }
      UpdateColony_E2A70(*v1, a1);
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA21C: using guessed type int dword_1AA21C;
// 1AA230: using guessed type int dword_1AA230;
// 1AA236: using guessed type int16_t word_1AA236;


//----- (000D6E1D) --------------------------------------------------------
void sub_D6E1D(int16_t *a1)
{
  uint8_t *i; // edx
  uint8_t *j; // edx
  uint8_t *k; // edx

  for ( i = (uint8_t *)(dword_1AA220 + 13 * word_1AA23A); (unsigned int)i > dword_1AA220; sub_D61E7(i) )
    i -= 13;
  for ( j = (uint8_t *)(dword_1AA230 + 13 * word_1AA236); (unsigned int)j > dword_1AA230; sub_D652C(j) )
    j -= 13;
  sub_D66B3((int)a1);
  sub_D10EE(word_1AA234, a1);
  for ( k = (uint8_t *)(13 * word_1AA238 + dword_1AA22C);
        (unsigned int)k > dword_1AA22C;
        sub_D2754(361 * *k + (uint8_t*)colonies_192B18) )
  {
    k -= 13;
  }
  sub_D6D80((int)a1);
  if ( word_1AA236 <= 0 )
    RecalcPlayerColonies_E2D09(word_1AA234, (int)a1);
  else
    sub_D6AD4();
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1AA220: using guessed type int dword_1AA220;
// 1AA22C: using guessed type int dword_1AA22C;
// 1AA230: using guessed type int dword_1AA230;
// 1AA234: using guessed type int16_t word_1AA234;
// 1AA236: using guessed type int16_t word_1AA236;
// 1AA238: using guessed type int16_t word_1AA238;
// 1AA23A: using guessed type int16_t word_1AA23A;


//----- (000D6ED4) --------------------------------------------------------
void sub_D6ED4( int a1, int a2, int16_t *a3)
{
  int v3; // edx
  int v4; // eax
  char v5[0xCB4]; // [esp+0h] [ebp-CB4h] BYREF - wave 182: enter 0CB4h, the AI work area (was one char)

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  word_1AA234 = a1;
  v3 = 3753 * a1;
  dword_1AA21C = v3 + (uint8_t*)players_197F98;
  dword_1AA22C = (int)v5;
  sub_D5795();
  if ( difficulty_199CB0 && (int16_t)sub_D1006(word_1AA234) < 3 )
    sub_D58D4(*(_BYTE *)(dword_1AA21C + 803));
  sub_D5CEE();
  sub_D5D99(word_1AA234);
  sub_D5E19();
  sub_D0D2F((int16_t *)word_1AA234);
  sub_D6E1D(a3);
  ServiceAudioTick_FE8BE(0, v3, a2, a3);
  dword_1AA22C = 0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA21C: using guessed type int dword_1AA21C;
// 1AA22C: using guessed type int dword_1AA22C;
// 1AA234: using guessed type int16_t word_1AA234;


//----- (000D6F67) --------------------------------------------------------
unsigned int sub_D6F67(int a1, int16_t *a2)
{
  int v2; // edx
  int v3; // ebx
  unsigned int result; // eax
  int v5; // edx

  v2 = numPlayers_199998;
  v3 = 3753 * numPlayers_199998;
  while ( v2 > 0 )
  {
    a1 = (uint8_t*)players_197F98;
    v3 -= 3753;
    --v2;
    if ( *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 40) != 100 )
    {
      ServiceAudioTick_FE8BE((uint8_t*)players_197F98, v2, v3, a2);
      sub_D6ED4(v2, v3, a2);
    }
  }
  ServiceAudioTick_FE8BE(0, v2, v3, a2);
  result = (uint8_t*)colonies_192B18 + 361 * numColonies_199996;
  while ( result > (uint8_t*)colonies_192B18 )
  {
    v5 = *(int16_t *)(result - 84);
    result -= 361;
    if ( v5 == -37 )
      *(_WORD *)(result + 277) = -2;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000D6FDA) --------------------------------------------------------
unsigned int sub_D6FDA(int a1, int a2)
{
  int v4; // ebx
  unsigned int result; // eax
  int v6; // edx

  v4 = 0;
  result = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  while ( result > ((uint8_t*)ships_197F9C) )
  {
    v6 = *(char *)(result - 30);
    result -= 129;
    if ( v6 == a1
      && *(char *)(result + 100) <= 2
      && !*(_BYTE *)(result + 17)
      && *(int16_t *)(result + 116) == -1
      && (!v4
       || *(_BYTE *)(v4 + 16) <= *(_BYTE *)(result + 16)
       && *(_BYTE *)(v4 + 18) <= *(_BYTE *)(result + 18)
       && *(_BYTE *)(v4 + 22) <= *(_BYTE *)(result + 22)
       && *(_BYTE *)(v4 + 21) <= *(_BYTE *)(result + 21)
       && *(_WORD *)(v4 + 114) < *(_WORD *)(result + 114)) )
    {
      v4 = result;
    }
  }
  if ( v4 )
    return sub_98C23(3753 * a1 + (uint8_t*)players_197F98, leaders_1930DC + 59 * a2, v4);
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000D7078) --------------------------------------------------------
char sub_D7078(int a1, int a2)
{
  int v3; // eax
  int v4; // ecx
  uint8_t* v5; // ebx
  int v7; // [esp+0h] [ebp-10h]
  int v8; // [esp+Ch] [ebp-4h]

  v8 = leaderTable_1930DC[a2].location;
  v3 = 129 * numShips_199994;
  v7 = ((uint8_t*)ships_197F9C) + 129 * v8;
  v4 = v7;
  v5 = v3 + ((uint8_t*)ships_197F9C);
  while ( v5 > ((uint8_t*)ships_197F9C) )
  {
    v3 = *(char *)(v5 - 30);
    v5 -= 129;
    if ( v3 == a1 && *(char *)(v5 + 100) <= 2 && !*(_BYTE *)(v5 + 17) )
    {
      v3 = *(int16_t *)(v5 + 116);
      if ( v3 == -1 )
      {
        LOWORD(v3) = sub_97287((int)(v5 - ((uint8_t*)ships_197F9C)) / 129, v8);
        if ( (_WORD)v3 && g_orion150 && *(uint8_t *)Hook150_Ecode(0x1E39AB) )   /* 1.50 D710F: called from sub_1E39CC - the first ship */
        {
          *(uint8_t *)Hook150_Ecode(0x1E39AB) = 0;
          v4 = v5;
        }
        else if ( (_WORD)v3 )
        {
          LOBYTE(v3) = *(_BYTE *)(v4 + 16);
          if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 16) )
          {
            LOBYTE(v3) = *(_BYTE *)(v4 + 18);
            if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 18) )
            {
              LOBYTE(v3) = *(_BYTE *)(v4 + 22);
              if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 22) )
              {
                LOBYTE(v3) = *(_BYTE *)(v4 + 21);
                if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 21) )
                {
                  LOWORD(v3) = *(_WORD *)(v4 + 114);
                  if ( (int16_t)v3 < *(int16_t *)(v5 + 114) )
                    v4 = v5;
                }
              }
            }
          }
        }
      }
    }
  }
  if ( v4 != v7 )
    LOBYTE(v3) = sub_98C23((uint8_t*)players_197F98 + 3753 * a1, leaders_1930DC + 59 * a2, v4);
  return v3;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000D7171) --------------------------------------------------------
void sub_D7171(int a1, int a2)
{
  int v2; // ecx
  char *v3; // ebx
  int v4; // edi
  int v5; // esi
  int v6; // edx
  int v7; // edi
  int v8; // ecx
  int i; // ebx
  int v11; // [esp+4h] [ebp-130h]
  _DWORD v12[72]; // [esp+8h] [ebp-12Ch] BYREF
  int v13; // [esp+128h] [ebp-Ch]
  int v14; // [esp+12Ch] [ebp-8h]
  int v15; // [esp+130h] [ebp-4h]

  v11 = a1;
  v2 = leaderTable_1930DC[a2].specialSkills;
  memset(v12, 0, sizeof(v12));
  v14 = 6 * v11;
  v3 = (char *)((uint8_t*)colonies_192B18 + 361 * numColonies_199996);
  v4 = 361 * numColonies_199996;
  v13 = 3753 * v11;
  while ( (unsigned int)v3 > (uint8_t*)colonies_192B18 )
  {
    v3 -= 361;
    v4 -= 361;
    if ( *v3 == v11 && !v3[6] )
    {
      v5 = planets_1930D4[*((int16_t *)v3 + 1)].star;
      if ( *(char *)(v11 + ((uint8_t*)stars_19306C) + 113 * v5 + 66) == -1 )
      {
        if ( (v2 & 1) != 0 || (v2 & 2) != 0 )
        {
          v15 = 7 * (v4 / 361);
          if ( *(_BYTE *)(v15 + dword_1AA1EC + 4) )
            v12[v5] += *((int16_t *)v3 + 4);
        }
        if ( ((v2 & 4) != 0 || (v2 & 8) != 0) && v3[221] )
          v12[v5] += *(int16_t *)(v3 + 231);
        if ( (v2 & 0x10) != 0 || (v2 & 0x20) != 0 )
          v12[v5] += (uint8_t)v3[10];
        if ( (v2 & 0x100) != 0 || (v2 & 0x200) != 0 )
          v12[v5] += *(int16_t *)(v3 + 233);
        if ( (v2 & 0x1000) != 0 || (v2 & 0x2000) != 0 )
          v12[v5] += *(int16_t *)(v3 + 235);
        if ( ((v2 & 0x4000) != 0 || (v2 & 0x8000) != 0) && *(char *)(v13 + (uint8_t*)players_197F98 + 2207) / 2 != 3 )
          v12[v5] += (uint8_t)v3[10];
        if ( (v2 & 0x400) != 0 || (v2 & 0x800) != 0 )
        {
          v15 = 361;
          v15 = *(uint8_t *)(dword_1AA1EC + 7 * (v4 / 361) + 1);
          v6 = v15 - (uint8_t)v3[10];
          if ( v6 > 0 )
            v12[v5] += v6;
        }
        if ( (0x10000 & v2) != 0 || (0x20000 & v2) != 0 )
          v12[v5] += *(uint8_t *)(v14 + 49 * v5 + dword_1AA1F8 + 2)
                   + *(uint8_t *)(v14 + 49 * v5 + dword_1AA1F8 + 3);
      }
    }
  }
  v7 = numStars_19999A - 1;
  v8 = numStars_19999A - 2;
  for ( i = v8; ; --i )
  {
    if ( v12[v7] < v12[i] )
      v7 = v8;
    if ( --v8 < 0 )
    {
      if ( v12[v7] )
        sub_98C87((uint8_t*)players_197F98 + 3753 * v11, 59 * a2 + leaders_1930DC, ((uint8_t*)stars_19306C) + 113 * v7);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD716B je epilog funkce */
    }
  }
}
// 10000: using guessed type void sub_10000();
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA1EC: using guessed type int dword_1AA1EC;
// 1AA1F8: using guessed type int dword_1AA1F8;


//----- (000D73D4) --------------------------------------------------------
void sub_D73D4(int a1)
{
  int v2; // ebx
  int v3; // esi
  int v4; // eax
  char v5; // dl

  v2 = 67;
  v3 = 3953;
  do
  {
    v3 -= 59;
    v4 = v3 + leaders_1930DC;
    --v2;
    if ( *(char *)(v3 + leaders_1930DC + 58) == a1 )
    {
      v5 = *(_BYTE *)(v4 + 57);
      if ( v5 )
      {
        if ( v5 == 1 && !*(_BYTE *)(v4 + 35) )
          sub_D7078(a1, v2);
      }
      else if ( *(_BYTE *)(v4 + 35) )
      {
        sub_D7171(a1, v2);
      }
      else
      {
        sub_D6FDA(a1, v2);
      }
    }
  }
  while ( v2 > 0 );
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (000D7439) --------------------------------------------------------
void sub_D7439()
{
  int v0; // ecx
  int v1; // edi
  int v2; // esi
  int v3; // ebx
  _BYTE *v4; // eax
  int v5; // esi
  unsigned int v6; // esi
  int v7; // ecx
  int v8; // ecx
  int v9; // ebx
  int16_t v10; // [esp+0h] [ebp-Ch] BYREF
  char v11; // [esp+4h] [ebp-8h]
  char v12; // [esp+8h] [ebp-4h]

  v0 = numPlayers_199998;
  v1 = 3753 * numPlayers_199998;
  while ( v0 > 0 )
  {
    v1 -= 3753;
    v2 = v1 + (uint8_t*)players_197F98;
    --v0;
    if ( *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 40) != 100 )
    {
      v3 = *(char *)(v2 + 1441);
      if ( v3 != -1 )
      {
        v12 = 0;
        v4 = (_BYTE *)(leaders_1930DC + 59 * v3);
        v11 = 0;
        if ( (v4[39] & 2) != 0
          || (v4[39] & 1) != 0
          || (v4[39] & 0x20) != 0 && !*(_BYTE *)(v2 + 1437)
          || (v4[39] & 0x10) != 0 && !*(_BYTE *)(v1 + (uint8_t*)players_197F98 + 1437)
          || (char)v4[39] < 0
          || (v4[39] & 0x40) != 0
          || (v4[40] & 2) != 0
          || (v4[40] & 1) != 0
          || (v4[38] & 2) != 0
          || (v4[38] & 1) != 0
          || (char)v4[38] < 0
          || (v4[38] & 0x40) != 0
          || (v4[39] & 8) != 0
          || (v4[39] & 4) != 0
          || (v4[40] & 8) != 0 && !*(_BYTE *)(v1 + (uint8_t*)players_197F98 + 2226)
          || (v4[40] & 4) != 0 && !*(_BYTE *)(v1 + (uint8_t*)players_197F98 + 2226)
          || !v4[35] && ((char)v4[43] < 0 || (v4[43] & 0x40) != 0 || (char)v4[42] < 0 || (v4[42] & 0x40) != 0) )
        {
          v12 = 1;
        }
        if ( v12 )
        {
          v5 = (int16_t)sub_97A29(v0, v3);
          if ( v5 + 50 < *(_DWORD *)(v1 + (uint8_t*)players_197F98 + 50) )
          {
            v11 = 1;
            *(_DWORD *)(v1 + (uint8_t*)players_197F98 + 50) -= v5;
          }
        }
        sub_9718F(v3, v0, v11, v1);
      }
      *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 1441) = -1;
    }
  }
  v6 = 113 * numStars_19999A + ((uint8_t*)stars_19306C);
  while ( v6 > ((uint8_t*)stars_19306C) )
  {
    v6 -= 113;
    if ( *(char *)(v6 + 40) >= 80 && *(char *)(v6 + 40) < 90 )
    {
      v7 = *(char *)(v6 + 40) - 80;
      if ( players_197F98[v7].objective != 100 )
        sub_97F8D(&v10, v7, v1, (int16_t)(((intptr_t)v6 - (intptr_t)stars_19306C) / 113));   /* wave 175: asm 0xD760A-0xD7620 */
    }
  }
  v8 = numPlayers_199998;
  v9 = 3753 * numPlayers_199998;
  while ( v8 > 0 )
  {
    v9 -= 3753;
    --v8;
    if ( *(_BYTE *)(v9 + (uint8_t*)players_197F98 + 40) != 100 )
      sub_D73D4(v8);
  }
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000D7662) --------------------------------------------------------
int sub_D7662(int a1, int a2)
{
  return *(_DWORD *)(a1 + 2) - *(_DWORD *)(a2 + 2);
}


//----- (000D7669) --------------------------------------------------------
_BOOL1 sub_D7669( int a1, int a2)
{
  char v2; // bl
  _BYTE *v3; // eax
  uint8_t v4; // al

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 0;
  if ( a1 != a2 )
  {
    v3 = (_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2);
    if ( !v3[2062] && !v3[1583] && !v3[1591] )
    {
      v4 = v3[1575];
      if ( v4 >= 4u )
        return v4 <= 6u;
    }
  }
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000D76B8) --------------------------------------------------------
int sub_D76B8(int a1, int16_t *a2)
{
  int result; // eax
  int v5; // esi
  int16_t *v6; // esi
  int v7; // eax
  int v8; // edx

  result = 17 * numPlanets_1999A2;
  v5 = (uint8_t*)planets_1930D4;
  *a2 = 0;
  v6 = (int16_t *)(result + v5);
  while ( (uint8_t*)v6 > (uint8_t*)planets_1930D4 )
  {
    v6 = (int16_t *)((char *)v6 - 17);
    result = *v6;
    if ( result == -1 && *((_BYTE *)v6 + 4) == 3 )
    {
      result = 1 << word_1AA24C;
      if ( ((1 << word_1AA24C) & *(uint8_t *)(*((uint8_t *)v6 + 2) + dword_1AA200)) != 0 )
      {
        v7 = (int)((uint8_t*)v6 - (uint8_t*)planets_1930D4) / 17;
        *(_WORD *)(6 * *a2 + a1) = v7;
        v8 = *((uint16_t *)off_183558 + 360 * word_1AA24C + v7);
        result = 6 * *a2;
        *(_DWORD *)(a1 + result + 2) = v8;
        ++*a2;
      }
    }
  }
  return result;
}
// 183558: using guessed type _UNKNOWN *off_183558;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1AA200: using guessed type int dword_1AA200;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D7764) --------------------------------------------------------
void sub_D7764(int a1, int16_t *a2)
{
  unsigned int v3; // esi
  int16_t v4; // ax
  int16_t *v5; // eax
  char *v6; // esi
  int16_t *v7; // eax
  int16_t v8; // [esp+8h] [ebp-14h]
  int16_t v9; // [esp+Ch] [ebp-10h]
  int16_t v10; // [esp+10h] [ebp-Ch]
  char v11; // [esp+18h] [ebp-4h]

  if ( *(_BYTE *)(dword_1AA248 + 370) != 3 )
  {
    v3 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
LABEL_11:
    while ( v3 > ((uint8_t*)ships_197F9C) )
    {
      v4 = *(char *)(v3 - 30);
      v3 -= 129;
      if ( v4 == word_1AA24C && *(_BYTE *)(v3 + 17) == 1 && *(_BYTE *)(v3 + 100) == 1 && !sub_FF6BE(v3) )
      {
        v8 = *a2;
        do
        {
          if ( v8 <= 0 )
            goto LABEL_11;
          v5 = (int16_t *)(a1 + 6 * --v8);
        }
        while ( planets_1930D4[*v5].star != *(_WORD *)(v3 + 101) - 500 );
        memmove(v5, a1 + 6 * (v8 + 1), 6 * (--*a2 - v8));
      }
    }
  }
  if ( players_197F98[word_1AA24C].objective != 100 )
  {
    v6 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
    while ( (unsigned int)v6 > (uint8_t*)colonies_192B18 )
    {
      v6 -= 361;
      if ( *v6 == word_1AA24C && *(_WORD *)(v6 + 277) == 11 )
      {
        v10 = planets_1930D4[*((int16_t *)v6 + 1)].star;
        v11 = 0;
        v9 = *a2;
        while ( v9 > 0 && !v11 )
        {
          v7 = (int16_t *)(a1 + 6 * --v9);
          if ( planets_1930D4[*v7].star == v10 )
          {
            --*a2;
            v11 = 1;
            memmove(v7, a1 + 6 * (v9 + 1), 6 * (*a2 - v9));
          }
        }
        if ( !v11 )
          *(_WORD *)(v6 + 277) = -2;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD775E je epilog funkce */
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199996: using guessed type int16_t numColonies_199996;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D7923) --------------------------------------------------------
int sub_D7923(int16_t *a1, int a2, _WORD *a3, int16_t *a4)
{
  int v6 = 0; // edx
  int v7; // eax
  int result; // eax
  int v9; // eax
  int v10 = 0; // eax
  int16_t v11; // bx
  int v12; // edx
  int v13; // eax
  int16_t *v14; // eax
  int v15; // edx
  int v16; // eax
  int v17; // eax
  int v18; // edx
  char v19[16]; // [esp+0h] [ebp-40h] BYREF - the 16-byte record CalcFleetTravel_FF799 fills (v20, v21 = its bytes 4, 5)
  char *v22; // [esp+10h] [ebp-30h]
  int v23; // [esp+14h] [ebp-2Ch]
  int v24; // [esp+18h] [ebp-28h]
  int v25; // [esp+1Ch] [ebp-24h]
  int v26; // [esp+20h] [ebp-20h]
  int v27; // [esp+24h] [ebp-1Ch]
  int v28; // [esp+28h] [ebp-18h]
  int v29; // [esp+2Ch] [ebp-14h]
  int v30; // [esp+30h] [ebp-10h]
  int v31; // [esp+34h] [ebp-Ch]
  int v32; // [esp+38h] [ebp-8h]
  int v33; // [esp+3Ch] [ebp-4h]

  v30 = a2;
  HIWORD(v6) = HIWORD(ships_197F9C);
  v7 = ((uint8_t*)ships_197F9C) + 129 * *a1;
  LOWORD(v6) = *(_WORD *)(v7 + 101);
  v29 = v6;
  LOWORD(v6) = *(_WORD *)(v7 + 103);
  v27 = v6;
  LOWORD(v7) = *(_WORD *)(v7 + 105);
  LOWORD(v6) = v30;
  v25 = v7;
  *a3 = -1;
  *a4 = 0x7FFF;
  CalcFleetTravel_FF799(a1, v6, v19);
  if ( ((uint8_t)v19[5]) )
  {
    *a4 = ((uint8_t)v19[4]);
    result = v30;
LABEL_22:
    *a3 = result;
    return result;
  }
  v26 = 0x7FFF;
  v32 = -1;
  v22 = (char *)(361 * numColonies_199996 + (uint8_t*)colonies_192B18);
  while ( (uint8_t*)colonies_192B18 < (unsigned int)v22 )
  {
    v22 -= 361;
    if ( *v22 == word_1AA24C )
    {
      v9 = 17 * *((int16_t *)v22 + 1);
      LOWORD(v9) = *(uint8_t *)((uint8_t*)planets_1930D4 + v9 + 2);
      v31 = v9;
      if ( (_WORD)v9 != (_WORD)v29 && (_WORD)v9 != (_WORD)v30 )
      {
        CalcFleetTravel_FF799(a1, v9, v19);
        if ( ((uint8_t)v19[5]) )
        {
          if ( ((uint8_t)v19[5]) < (int16_t)v26 )
          {
            LOWORD(v10) = ((uint8_t)v19[4]);
            v28 = 0;
            v33 = v10;
            while ( 1 )
            {
              v14 = &a1[(int16_t)v28];
              v15 = *v14;
              if ( v15 == -1 )
                break;
              v23 = ((uint8_t*)ships_197F9C);
              v11 = v31;
              ships_197F9C[v15].star = v31;
              v12 = 129 * *v14;
              v24 = 113 * v11 + ((uint8_t*)stars_19306C);
              *(_WORD *)(v12 + v23 + 103) = *(_WORD *)(v24 + 15);
              v13 = 129 * *v14;
              ++v28;
              *(_WORD *)(v23 + v13 + 105) = *(_WORD *)(v24 + 17);
            }
            CalcFleetTravel_FF799(a1, v30, v19);
            while ( (int16_t)v28 > 0 )
            {
              v17 = (int16_t)--v28;
              v18 = ((uint8_t*)ships_197F9C) + 129 * a1[(int16_t)v28];
              v24 = ((uint8_t*)ships_197F9C);
              *(_WORD *)(v18 + 101) = v29;
              *(_WORD *)(v24 + 129 * a1[v17] + 103) = v27;
              v16 = v24 + 129 * a1[v17];
              *(_WORD *)(v16 + 105) = v25;
            }
            if ( ((uint8_t)v19[5]) )
            {
              LOWORD(v16) = ((uint8_t)v19[4]);
              v33 += v16;
              if ( (int16_t)v33 < (int16_t)v26 )
              {
                v26 = v33;
                v32 = v31;
              }
            }
          }
        }
      }
    }
  }
  result = (int16_t)v32;
  if ( (int16_t)v32 != -1 )
  {
    result = v26;
    if ( (int16_t)v26 < *a4 )
    {
      *a4 = v26;
      result = v32;
      goto LABEL_22;
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199996: using guessed type int16_t numColonies_199996;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D7B48) --------------------------------------------------------
/* wave 181: a4 is EAX (0xD7B51 push eax = var_30 = v6) - the caller passes
   lea eax, var_4AC, the ship list v21 of sub_D896F; IDA missed it. */
int16_t sub_D7B48(_WORD *a1, int a2, int a3, int a4)
{
  int16_t result; // ax
  int16_t *v4; // ecx
  int16_t v5; // di
  int v6; // [esp+0h] [ebp-30h]
  _BYTE v7[16]; // [esp+4h] [ebp-2Ch] BYREF
  int16_t v8[2]; // [esp+14h] [ebp-1Ch] BYREF
  int v9; // [esp+18h] [ebp-18h]
  int v10; // [esp+1Ch] [ebp-14h]
  int v11; // [esp+20h] [ebp-10h] BYREF
  int v12; // [esp+24h] [ebp-Ch] BYREF
  int v13; // [esp+28h] [ebp-8h]
  int v14; // [esp+2Ch] [ebp-4h]

  v6 = a4;
  v13 = a2;
  v10 = 0x7FFF;
  v14 = -1;
  v8[1] = -1;
  v9 = -1;
  LOWORD(a3) = *a1;
  while ( (int16_t)a3 > 0 )
  {
    v8[0] = *(_WORD *)(v6 + 2 * (int16_t)--a3);
    sub_D7923(v8, (int16_t)v13, &v11, (int16_t *)&v12);
    if ( (int16_t)v11 != -1 && (int16_t)v12 < (int16_t)v10 )
    {
      v10 = v12;
      v14 = a3;
      v9 = v11;
    }
  }
  result = v14;
  if ( (int16_t)v14 != -1 )
  {
    v4 = (int16_t *)(2 * (int16_t)v14 + v6);
    v5 = v9;
    v8[0] = *v4;
    CalcFleetTravel_FF799(v8, v9, v7);
    SetShipsDestination_FFD08(v8, v5, v7);
    result = *(_WORD *)(v6 + 2 * (int16_t)--*a1);
    *v4 = result;
  }
  return result;
}


//----- (000D7C04) --------------------------------------------------------
_DWORD *sub_D7C04( int a1, _DWORD *a2, _DWORD *a3)
{
  uint8_t* v4; // ebx
  int16_t v5; // ax
  int16_t v6; // ax
  int v7; // esi
  _DWORD *v8; // esi
  int v9; // eax
  int v10; // ebx
  int v11; // esi
  _DWORD *result; // eax
  int16_t v13; // [esp+0h] [ebp-10h]
  char v14; // [esp+Ch] [ebp-4h]

  v13 = a1;   /* wave 181: v13 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v14 = stars_19306C[a1].inNebula;
  memset(a2, 0, 40);
  v4 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
  while ( v4 > ((uint8_t*)ships_197F9C) )
  {
    v5 = *(char *)(v4 - 30);
    v4 -= 129;
    if ( v5 != word_1AA24C && *(char *)(v4 + 100) < 3 )
    {
      v6 = *(_WORD *)(v4 + 101);
      if ( v6 == v13 )
      {
        if ( v14 )
          v7 = dword_1AA1F4;
        else
          v7 = dword_1AA1DC;
        *a2 += *(uint16_t *)(16 * ((int)(v4 - ((uint8_t*)ships_197F9C)) / 129) + v7 + 2 * word_1AA24C);
      }
      else if ( (v6 == v13 + 500 || v6 == v13 + 1000) && *(_BYTE *)(v4 + 109) < 0xAu )
      {
        if ( v14 )
          v9 = dword_1AA1F4;
        else
          v9 = dword_1AA1DC;
        v8 = &a2[*(uint8_t *)(v4 + 109)];
        *v8 += *(uint16_t *)(16 * ((int)(v4 - ((uint8_t*)ships_197F9C)) / 129) + v9 + 2 * word_1AA24C);
      }
    }
  }
  v10 = 1;
  *a3 = *a2;
  do
  {
    v11 = (int16_t)v10;
    result = &a3[v11];
    ++v10;
    a3[v11] = a2[v11] + a3[v11 - 1];
  }
  while ( (int16_t)v10 < 10 );
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 1AA1DC: using guessed type int dword_1AA1DC;
// 1AA1F4: using guessed type int dword_1AA1F4;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D7D53) --------------------------------------------------------
int sub_D7D53( int a1, int a2)
{
  int v3; // eax
  unsigned int v4; // ebx
  int v5; // edx
  int v6; // ecx
  unsigned int v7; // ecx
  int v8; // ecx
  unsigned int v9; // ecx
  int v10; // [esp+Ch] [ebp-1Ch]
  unsigned int v11; // [esp+10h] [ebp-18h]
  int v12; // [esp+14h] [ebp-14h]
  int v13; // [esp+18h] [ebp-10h]
  int v14; // [esp+1Ch] [ebp-Ch]
  char v16; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 182: movsx si */
  a2 = (int16_t)a2;
  v16 = stars_19306C[a2].inNebula;
  v3 = numPlayers_199998;
  v4 = -1;
  v12 = 0;
  v11 = -1;
  v5 = 0;
  v13 = 3753 * numPlayers_199998;
  v10 = 0;
  v14 = 2 * numPlayers_199998;
  while ( v3 > 0 )
  {
    v13 -= 3753;
    --v3;
    v14 -= 2;
    if ( v3 != word_1AA24C )
    {
      if ( (((int)*(uint8_t *)(a2 + dword_1AA200) >> v3) & 1) != 0
        && ((((int)*(uint8_t *)(a2 + dword_1AA214) >> v3) & 1) != 0 || *(_BYTE *)(v13 + (uint8_t*)players_197F98 + 40) == 100) )
      {
        v6 = v16 ? dword_1AA1F4 : dword_1AA1DC;
        ++v5;
        v7 = *(uint16_t *)(v14 + 16 * a1 + v6);
        v12 += v7;
        if ( v7 < v4 )
          v4 = v7;
      }
      if ( *(_BYTE *)(dword_1AA204 + 58 * word_1AA24C + v3 + 14) )
      {
        v8 = v16 ? dword_1AA1F4 : dword_1AA1DC;
        v9 = *(uint16_t *)(v14 + 16 * a1 + v8);
        v10 += v9;
        if ( v9 < v11 )
          v11 = v9;
      }
    }
  }
  if ( *(_BYTE *)(a2 + dword_1AA23C) )
  {
    /* wave 182: 0xD7EB7 - the known garrison caps the estimate */
    if ( v16 )
      v7 = (uint16_t)CalcShipRawFirepower_5EF09(a1, *(uint8_t *)(a2 + dword_1AA23C));
    else
      v7 = (uint16_t)CalcShipFirepowerVsShields_5EF17(a1, *(uint8_t *)(a2 + dword_1AA23C));
    if ( v7 < v4 )
      v4 = v7;
    return v4;
  }
  if ( v5 > 0 )   /* 0xD7ECC */
    return ((v4 + 2) * v5 + v12 - 1) / (unsigned int)(2 * v5);
  v8 = *(int16_t *)(dword_1AA204 + 58 * word_1AA24C + 12);
  if ( v8 > 0 )   /* 0xD7EE5 */
    return ((v11 + 2) * v8 + v10 - 1) / (unsigned int)(2 * v8);
  return ships_197F9C[a1].design.size + 1;   /* 0xD7F18 */
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199998: using guessed type int16_t numPlayers_199998;
// 1AA1DC: using guessed type int dword_1AA1DC;
// 1AA1F4: using guessed type int dword_1AA1F4;
// 1AA200: using guessed type int dword_1AA200;
// 1AA204: using guessed type int dword_1AA204;
// 1AA214: using guessed type int dword_1AA214;
// 1AA23C: using guessed type int dword_1AA23C;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D7F34) --------------------------------------------------------
int sub_D7F34(int a1, unsigned int a2, int a3)
{
  int16_t v3; // di
  int v4; // esi
  int v5; // ebx
  int v6; // eax
  int v7; // edx
  int v8; // edx
  int i; // ebx
  uint16_t v10; // ax
  int v12; // [esp+0h] [ebp-10h]
  char v14; // [esp+Ch] [ebp-4h]

  v3 = a1;
  v4 = 0x7FFF;
  v14 = stars_19306C[a3].inNebula;
  if ( (_BYTE)a2 )
  {
    v5 = numPlayers_199998;
    v12 = 16 * a1;
    v6 = 2 * numPlayers_199998;
    while ( v5 > 0 )
    {
      --v5;
      v6 -= 2;
      if ( (((int)a2 >> v5) & 1) != 0 )
      {
        v7 = v14 ? dword_1AA1F4 : dword_1AA1DC;
        v8 = *(uint16_t *)(v12 + v7 + v6);
        if ( v8 < (int16_t)v4 )
          v4 = v8;
      }
    }
  }
  if ( BYTE1(a2) )
  {
    for ( i = 8; i < 15; ++i )
    {
      if ( (((int)a2 >> i) & 1) != 0 )
      {
        if ( v14 )
          v10 = ((int (*)(_DWORD, _DWORD))CalcShipRawFirepower_5EF09)(v3, (int16_t)i);
        else
          v10 = ((int (*)(_DWORD, _DWORD))CalcShipFirepowerVsShields_5EF17)(v3, (int16_t)i);
        if ( v10 < (int16_t)v4 )
          v4 = v10;
      }
    }
  }
  return v4;
}
// 19306C: using guessed type int stars_19306C;
// 199998: using guessed type int16_t numPlayers_199998;
// 1AA1DC: using guessed type int dword_1AA1DC;
// 1AA1F4: using guessed type int dword_1AA1F4;


//----- (000D7FF7) --------------------------------------------------------
char sub_D7FF7(int a1, int16_t *a2, int a3, int a4)
{
  int v6; // ebx
  uint8_t v7; // al
  int i; // eax
  int v9 = 0; // eax
  int v10; // ecx
  int v11; // ecx
  _BOOL1 v12; // al
  int16_t v13; // bx
  int v14; // eax
  int16_t v15; // ax
  uint8_t* v16; // ebx
  int16_t v17; // ax
  unsigned int v18; // edx
  int v19; // edx
  int v20; // eax
  _BOOL1 v21; // bl
  int16_t v22; // ax
  int v23; // ecx
  uint8_t* v24; // ebx
  int16_t v25; // ax
  int v26; // eax
  int16_t v27; // ax
  int v28; // eax
  int v29; // ebx
  int16_t v30; // bx
  int v31; // eax
  int16_t v32; // ax
  char v33; // bl
  int16_t v34; // ax
  int v35; // edi
  uint8_t* v36; // ebx
  int16_t v37; // ax
  int v38; // eax
  int v39; // eax
  int v40; // eax
  int v41; // edx
  int v42; // ebx
  _WORD *v43; // ecx
  int v44; // eax
  _WORD *v45; // eax
  int16_t v46; // cx
  int16_t v47; // dx
  int v49; // [esp+0h] [ebp-48Eh]
  int16_t v50[502]; // [esp+4h] [ebp-48Ah] BYREF
  _DWORD v51[10]; // [esp+3F0h] [ebp-9Eh] BYREF
  _DWORD v52[10]; // [esp+418h] [ebp-76h] BYREF
  _DWORD v53[10]; // [esp+440h] [ebp-4Eh] BYREF
  _BYTE v54[16]; // [esp+468h] [ebp-26h] BYREF
  int v55; // [esp+478h] [ebp-16h]
  int v56; // [esp+47Ch] [ebp-12h]
  unsigned int v57; // [esp+480h] [ebp-Eh]
  int v58; // [esp+484h] [ebp-Ah]
  int v59; // [esp+488h] [ebp-6h]
  int v60; // [esp+48Ch] [ebp-2h]
  int v61; // [esp+490h] [ebp+2h]
  int v62; // [esp+494h] [ebp+6h]
  int v63; // [esp+498h] [ebp+Ah]
  int v64; // [esp+49Ch] [ebp+Eh]
  int v65; // [esp+4A0h] [ebp+12h]
  unsigned int v66; // [esp+4A4h] [ebp+16h]
  int v67; // [esp+4A8h] [ebp+1Ah]
  int v68; // [esp+4ACh] [ebp+1Eh]
  int v69; // [esp+4B0h] [ebp+22h]
  int v70; // [esp+4B4h] [ebp+26h]
  int16_t *v71; // [esp+4B8h] [ebp+2Ah]
  int v72; // [esp+4BCh] [ebp+2Eh]
  int v73; // [esp+4C0h] [ebp+32h]
  int v74; // [esp+4C4h] [ebp+36h]
  int v75; // [esp+4C8h] [ebp+3Ah]
  int v76; // [esp+4CCh] [ebp+3Eh]
  unsigned int v77; // [esp+4D0h] [ebp+42h]
  int16_t v78; // [esp+4D4h] [ebp+46h] BYREF
  int v79; // [esp+4D8h] [ebp+4Ah]
  int v80; // [esp+4DCh] [ebp+4Eh]
  int v81; // [esp+4E0h] [ebp+52h]
  int v82; // [esp+4E4h] [ebp+56h]
  int v83; // [esp+4E8h] [ebp+5Ah] BYREF
  int v84; // [esp+4ECh] [ebp+5Eh]
  int v85; // [esp+4F0h] [ebp+62h] BYREF
  int16_t v86; // [esp+4F4h] [ebp+66h] BYREF
  char v87; // [esp+4F8h] [ebp+6Ah]
  char v88; // [esp+4FCh] [ebp+6Eh]
  _BOOL1 v89; // [esp+500h] [ebp+72h]
  char v90; // [esp+504h] [ebp+76h]
  char v91; // [esp+508h] [ebp+7Ah]
  char v92; // [esp+50Ch] [ebp+7Eh]

  v49 = a1;   /* wave 181: v49 saved by the prologue (push eax) */
  v76 = a4;
  memset(v51, 0, sizeof(v51));
  sub_D7C04(a3, v53, v52);
  v6 = numPlayers_199998;
  v63 = 2560 * a3;
  v70 = 3753 * numPlayers_199998;
  v87 = 0;
  v65 = 0x7FFF;
  v64 = -1;
  v92 = -1;
  v75 = -1;
  v58 = -1;
  v72 = -1;
  v62 = 320 * numPlayers_199998;
  while ( v6 > 0 )
  {
    v70 -= 3753;
    --v6;
    v62 -= 320;
    if ( v6 != word_1AA24C )
    {
      v7 = *(_BYTE *)(v6 + dword_1AA248 + 1575);
      if ( !v7 || v7 > 3u || *(_BYTE *)(v70 + (uint8_t*)players_197F98 + 40) == 100 )
      {
        v55 = v62;
        for ( i = 10; i > 0; v51[i] += *(_DWORD *)(v63 + dword_1AA208 + v55 + 40 * word_1AA24C + i * 4) )
          --i;
      }
    }
  }
  v67 = *a2;
  v71 = (int16_t *)(v49 + 2 * v67);
  while ( v67 > 0 )
  {
    --v71;
    HIWORD(v9) = HIWORD(v71);
    LOWORD(v9) = *v71;
    v10 = 129 * *v71;
    --v67;
    v69 = 0;
    v11 = ((uint8_t*)ships_197F9C) + v10;
    v50[0] = v9;
    v73 = 1;
    if ( *(int16_t *)(v11 + 101) >= 72 )
    {
      v77 = 0;
      v23 = 1;
      v24 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
      while ( v24 > ((uint8_t*)ships_197F9C) )
      {
        v25 = *(char *)(v24 - 30);
        v24 -= 129;
        if ( v25 == word_1AA24C )
        {
          v61 = ((uint8_t*)ships_197F9C);
          v26 = ((uint8_t*)ships_197F9C) + 129 * v50[0];
          if ( *(_WORD *)(v24 + 101) == *(_WORD *)(v26 + 101)
            && *(char *)(v24 + 100) < 3
            && *(_WORD *)(v24 + 103) == *(_WORD *)(v26 + 103)
            && *(_WORD *)(v24 + 105) == *(_WORD *)(v26 + 105) )
          {
            v59 = (int16_t)a3;
            v74 = 129;
            v27 = sub_D7D53((int)(v24 - v61) / 129, a3);   /* wave 182: result was dropped */
            v77 += v27;
            v74 = 129;
            ++v23;
            ++v73;
            v50[v23 - 1] = (int)(v24 - ((uint8_t*)ships_197F9C)) / 129;
          }
        }
      }
      v50[v23] = -1;
      v28 = ((uint8_t*)ships_197F9C) + 129 * v50[0];
      if ( *(int16_t *)(v28 + 101) - 500 == a3 )
      {
        if ( *(_BYTE *)(v28 + 109) < 0xAu )
        {
          v29 = *(uint8_t *)(v28 + 109);
          if ( v29 <= v76 && v29 < v65 && v52[v29] < v77 )
          {
            v90 = 1;
            v30 = *(uint8_t *)(v28 + 109);
LABEL_65:
            ++v30;
            while ( v30 < 10 && v90 )
            {
              if ( v77 > v53[v30] )
                goto LABEL_65;
              v90 = 0;
            }
            if ( v90 )
            {
              v65 = *(uint8_t *)(v28 + 109);
              v64 = v67;
              v92 = 0;
              v31 = v73 - 1;
              v75 = a3;
              goto LABEL_85;
            }
          }
        }
      }
      else
      {
        sub_D7923(v50, (int16_t)a3, &v78, (int16_t *)&v83);
        if ( v78 != -1 && (int16_t)v83 < 10 && (int16_t)v83 <= v76 && (int16_t)v83 < v65 && v52[(int16_t)v83] < v77 )
        {
          v32 = v83;
          v33 = 1;
LABEL_78:
          ++v32;
          while ( v32 < 10 && v33 )
          {
            if ( v77 > v53[v32] )
              goto LABEL_78;
            v33 = 0;
          }
          if ( v33 )
          {
            v65 = (int16_t)v83;
            v64 = v67;
            v75 = v78;
            v31 = v73 - 1;
            v92 = 1;
LABEL_85:
            v58 = v31;
            v72 = v31;
          }
        }
      }
    }
    else
    {
      LOWORD(v9) = *(_WORD *)(v11 + 101);
      v82 = v9;
      v9 = (int16_t)v9;
      LOWORD(v9) = *(_WORD *)(146 * word_1AA24C + dword_1AA1C8 + 2 * (int16_t)v9);
      v79 = v9;
      if ( (int16_t)v9 != -1 )
      {
        v57 = 0;
        v56 = 0;
        v12 = v76 < 10 || v52[9];
        v88 = 0;
        v13 = v79;
        v89 = v12;
        while ( !v88 )
        {
          if ( v13 < word_1AA218
            && (v14 = ((uint8_t*)ships_197F9C) + 129 * *(int16_t *)(dword_1AA1D4 + 2 * v13),
                v60 = ((uint8_t*)ships_197F9C),
                *(char *)(v14 + 99) == word_1AA24C)
            && *(_WORD *)(v14 + 101) == (_WORD)v82 )
          {
            v74 = 129;
            ++v69;
            v15 = sub_D7D53((v14 - v60) / 129, a3);   /* wave 182: result was dropped */
            ++v13;
            v56 += v15;
          }
          else
          {
            v88 = 1;
          }
        }
        v81 = v79;
        v66 = 2 * v73;
        v91 = 0;
        v68 = v73 - 1;
        while ( !v91 )
        {
          if ( word_1AA218 > (int16_t)v81 )
          {
            v16 = ((uint8_t*)ships_197F9C) + 129 * *(int16_t *)(2 * (int16_t)v81 + dword_1AA1D4);
            if ( *(char *)(v16 + 99) == word_1AA24C && *(_WORD *)(v16 + 101) == (_WORD)v82 )
            {
              v59 = (int16_t)a3;
              v17 = sub_D7D53((v16 - ((uint8_t*)ships_197F9C)) / 129, a3);   /* wave 182: result was dropped */
              v57 += v17;
              ++v81;
              v18 = v66;
              v66 += 2;
              *(int16_t *)((char *)v50 + v18) = (v16 - ((uint8_t*)ships_197F9C)) / 129;
              v19 = v59;
              v50[v66 / 2] = -1;
              ++v68;
              sub_D7923(v50, v19, &v86, (int16_t *)&v85);
              ++v73;
              if ( v86 != -1 && (int16_t)v85 <= v76 )
              {
                if ( !v89 && (int)(2 * v57) < v56 )
                  continue;
                if ( (int16_t)v85 >= 10 || (int16_t)v85 >= v65 )
                {
                  v91 = 1;
                }
                else
                {
                  v20 = (int16_t)v85 + 2;
                  if ( v20 >= 10 )
                    v20 = 9;
                  if ( v52[v20] < v57 )
                  {
                    v21 = 1;
                    v22 = v85 + 1;
                    if ( v57 < v51[(int16_t)v85] )
                      v21 = (int)v57 >= v56;
                    while ( v22 < 10 && v21 )
                    {
                      if ( v57 >= v53[v22] )
                        ++v22;
                      else
                        v21 = 0;
                    }
                    if ( v21 )
                    {
                      v65 = (int16_t)v85;
                      v64 = v67;
                      v75 = v86;
                      v58 = v68;
                      v92 = 2;
                      v72 = v69;
                    }
                  }
                }
                if ( v89 || (int)(2 * v57) < v56 )
                  continue;
              }
            }
          }
          v91 = 1;
        }
      }
    }
  }
  if ( v64 != -1 )
  {
    v34 = *(_WORD *)(v49 + 2 * v64);
    v50[0] = v34;
    if ( v92 )
    {
      if ( (uint8_t)v92 <= 1u )
      {
        v35 = 1;
        v36 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
        while ( v36 > ((uint8_t*)ships_197F9C) )
        {
          v37 = *(char *)(v36 - 30);
          v36 -= 129;
          if ( v37 == word_1AA24C )
          {
            v38 = ((uint8_t*)ships_197F9C) + 129 * v50[0];
            if ( *(_WORD *)(v36 + 101) == *(_WORD *)(v38 + 101)
              && *(char *)(v36 + 100) < 3
              && *(_WORD *)(v36 + 103) == *(_WORD *)(v38 + 103)
              && *(_WORD *)(v36 + 105) == *(_WORD *)(v38 + 105) )
            {
              v39 = (int)(v36 - ((uint8_t*)ships_197F9C)) / 129;
              ++v35;
              *(_BYTE *)(v36 + 127) = 4;
              v50[v35 - 1] = v39;
            }
          }
        }
        v50[v35] = -1;
      }
      else if ( v92 == 2 )
      {
        v40 = 129 * v34;
        LOWORD(v40) = *(_WORD *)(((uint8_t*)ships_197F9C) + v40 + 101);
        v84 = v40;
        v41 = (int16_t)v40;
        v42 = 0;
        v43 = (_WORD *)(2 * *(int16_t *)(dword_1AA1C8 + 146 * word_1AA24C + 2 * (int16_t)v40) + dword_1AA1D4);
        v44 = 1;
        while ( v42 < v58 )
        {
          LOWORD(v41) = *v43;
          v80 = v41;
          ++v44;
          ++v42;
          ships_197F9C[(int16_t)v41].mission = 4;
          HIWORD(v41) = HIWORD(v80);
          ++v43;
          v50[v44 - 1] = v80;
        }
        v50[v44] = -1;
        if ( v58 >= v72 )
        {
          *(_WORD *)(146 * word_1AA24C + dword_1AA1C8 + 2 * (int16_t)v84) = -1;
        }
        else
        {
          v45 = (_WORD *)(146 * word_1AA24C + dword_1AA1C8 + 2 * (int16_t)v84);
          *v45 += v58;
        }
      }
    }
    if ( v92 )
    {
      v46 = v75;
      CalcFleetTravel_FF799(v50, v75, v54);
      SetShipsDestination_FFD08(v50, v46, v54);
    }
    v47 = *(_WORD *)(2 * --*a2 + v49);
    v87 = 1;
    *(_WORD *)(v49 + 2 * v64) = v47;
  }
  return v87;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199998: using guessed type int16_t numPlayers_199998;
// 1AA1C8: using guessed type int dword_1AA1C8;
// 1AA1D4: using guessed type int dword_1AA1D4;
// 1AA208: using guessed type int dword_1AA208;
// 1AA218: using guessed type int16_t word_1AA218;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D87BB) --------------------------------------------------------
int sub_D87BB(int a1, int a2, int a3)
{
  int v5; // ebx
  int v6; // edx
  int v7; // esi
  int v9; // [esp+0h] [ebp-Ch]
  int16_t v10; // [esp+4h] [ebp-8h]
  int16_t v11; // [esp+8h] [ebp-4h]

  v9 = a1;   /* wave 181: v9 saved by the prologue (push eax) */
  v5 = -1;
  v11 = 0x7FFF;
  while ( (int16_t)a2 > 0 )
  {
    v10 = *(_WORD *)(v9 + 2 * (int16_t)--a2);
    v6 = 129 * v10 + ((uint8_t*)ships_197F9C);
    if ( (int16_t)a3 == *(int16_t *)(v6 + 101) )   /* wave 181: cmp cx, [edx+65h] - a word compare */
      return a2;
    v7 = *(int16_t *)(v6 + 101);
    if ( (a3 == v7 - 500 || v7 - 1000 == a3) && ships_197F9C[v10].eta < v11 )
    {
      v11 = ships_197F9C[v10].eta;
      v5 = a2;
    }
  }
  return v5;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000D8847) --------------------------------------------------------
void sub_D8847(uint8_t *a1, uint8_t *a2)
{
  unsigned int v3; // esi
  int16_t v4; // ax
  unsigned int v5; // edx
  unsigned int *v6; // ebx
  unsigned int *v7; // ebx
  int v9; // [esp+8h] [ebp-4h]

  v3 = -1;
  v4 = numPlayers_199998;
  v5 = -1;
  while ( v4 > 0 )
  {
    if ( --v4 != word_1AA24C )
    {
      v9 = *a1;
      if ( (((int)*(uint8_t *)(v9 + dword_1AA214) >> v4) & 1) != 0 )
      {
        v6 = (unsigned int *)(2560 * v9 + dword_1AA208 + 320 * word_1AA24C + 40 * v4);
        if ( v3 > *v6 )
          v3 = *v6;
        v7 = (unsigned int *)(320 * word_1AA24C + 2560 * *a2 + dword_1AA208 + 40 * v4);
        if ( v5 > *v7 )
          v5 = *v7;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD775E je epilog funkce */
}
// 199998: using guessed type int16_t numPlayers_199998;
// 1AA208: using guessed type int dword_1AA208;
// 1AA214: using guessed type int dword_1AA214;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D892B) --------------------------------------------------------
char sub_D892B(int a1)
{
  unsigned int v2; // eax

  v2 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  do
  {
    if ( v2 <= ((uint8_t*)ships_197F9C) )
      return 0;
    v2 -= 129;
  }
  while ( *(char *)(v2 + 99) < 8 || *(int16_t *)(v2 + 101) != a1 || *(_BYTE *)(v2 + 100) );
  return 1;
}
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000D896F) --------------------------------------------------------
char sub_D896F(int a1, int16_t *a2)
{
  int v3; // esi
  _BYTE *v4; // ebx
  int v5; // eax
  int v6; // eax
  int v7 = 0; // edx
  int v8; // eax
  int v9; // eax
  int16_t v10; // dx
  int16_t v11; // dx
  unsigned int v12; // ebx
  int16_t v13; // di
  int v14; // esi
  char v15; // cl
  int v16; // edx
  int16_t v17; // cx
  int16_t v18; // dx
  int v20; // [esp+0h] [ebp-42Eh]
  _WORD v21[500]; // [esp+4h] [ebp-42Ah] BYREF
  _BYTE v22[72]; // [esp+3ECh] [ebp-42h] BYREF
  _BYTE v23[72]; // [esp+434h] [ebp+6h] BYREF
  _BYTE v24[16]; // [esp+47Ch] [ebp+4Eh] BYREF
  int16_t v25[2]; // [esp+48Ch] [ebp+5Eh] BYREF
  int v26; // [esp+490h] [ebp+62h]
  int v27; // [esp+494h] [ebp+66h] BYREF
  int v28; // [esp+498h] [ebp+6Ah]
  int v29; // [esp+49Ch] [ebp+6Eh]
  int v30; // [esp+4A0h] [ebp+72h]
  int v31; // [esp+4A4h] [ebp+76h]
  int v32; // [esp+4A8h] [ebp+7Ah]
  int16_t v33; // [esp+4ACh] [ebp+7Eh]

  v27 = 0;
  v20 = a1;   /* wave 181: var_4B0 = eax (push eax after enter) */
  v3 = (int)(intptr_t)&v21[500];   /* wave 181: lea esi, var_C4 = the end of v21 (var_4AC) */
  v4 = (_BYTE *)(129 * numShips_199994 + ((uint8_t*)ships_197F9C));
  while ( (unsigned int)v4 > ((uint8_t*)ships_197F9C) )
  {
    v4 -= 129;
    if ( v4[17] == 1 )
    {
      if ( (char)v4[99] == word_1AA24C && sub_FF6BE((int)v4) )
      {
        v5 = (int16_t)v27++;
        v21[v5] = (int)(v4 - ((uint8_t*)ships_197F9C)) / 129;
      }
      else if ( (char)v4[100] < 3 )
      {
        v3 -= 2;
        *(_WORD *)v3 = (int)(v4 - ((uint8_t*)ships_197F9C)) / 129;
      }
    }
  }
  v6 = ((int)(intptr_t)&v21[500] - v3) >> 1;
  v30 = v6;
  while ( *a2 > 0 && (int16_t)v27 > 0 )
  {
    HIWORD(v7) = HIWORD(planets_1930D4);
    v8 = (uint8_t*)planets_1930D4 + 17 * *(int16_t *)(v20 + 6 * (*a2 - 1));
    LOWORD(v7) = *(uint8_t *)(v8 + 2);
    v31 = v7;
    if ( (~(1 << word_1AA24C) & *(uint8_t *)(dword_1AA200 + *(uint8_t *)(v8 + 2))) != 0
      || *(_BYTE *)(dword_1AA1F8 + 49 * (int16_t)v31 + 6 * word_1AA24C + 6)
      || sub_D892B((int16_t)v31) )
    {
      v9 = sub_D87BB(v3, (int16_t)v30, v31);
      v29 = v9;
      if ( (int16_t)v9 == -1 )
        v10 = 0x7FFF;
      else
        v10 = ships_197F9C[*(int16_t *)(v3 + 2 * (int16_t)v9)].eta;
      LOBYTE(v6) = sub_D7FF7((int)v21, (int16_t *)&v27, (int16_t)v31, v10);
      if ( !(_BYTE)v6 )
      {
        LOBYTE(v6) = v29;
        if ( (int16_t)v29 != -1 )
        {
          v11 = *(_WORD *)v3;
          --v30;
          *(_WORD *)(v3 + 2 * (int16_t)v29) = v11;
          v3 += 2;
        }
      }
    }
    else if ( (uint8_t)difficulty_199CB0 >= 2u
           || difficulty_199CB0 && *(_BYTE *)(dword_1AA248 + 40) == 2
           || (v6 = (int)*(uint8_t *)((int16_t)v31 + dword_1AA214) >> word_1AA24C, (v6 & 1) != 0) )
    {
      LOBYTE(v6) = sub_D7B48(&v27, (int16_t)v31, (int)a2, (int)(intptr_t)v21);
    }
    --*a2;
  }
  if ( (int16_t)v27 > 0 )
  {
    v25[1] = -1;
    memset(v22, 0, sizeof(v22));
    v12 = ((uint8_t*)stars_19306C) + 113 * numStars_19999A;
    v13 = 0;
    v14 = 113 * numStars_19999A;
    while ( v12 > ((uint8_t*)stars_19306C) )
    {
      v26 = *(uint8_t *)(v12 - 48);
      v14 -= 113;
      v12 -= 113;
      if ( ((v26 >> word_1AA24C) & 1) != 0 && (((int)*(uint8_t *)(v12 + 42) >> word_1AA24C) & 1) == 0 )
      {
        v33 = v14 / 113;
        if ( !v22[v33] )
        {
          v15 = v33;
          v16 = v13;
          v22[v33] = 1;
          ++v13;
          v23[v16] = v15;
        }
      }
    }
    LOBYTE(v6) = v27;
    v28 = v27;
LABEL_37:
    while ( (int16_t)v28 > 0 )
    {
      ShuffleByteArray_FE9B5(v23, v13);
      --v28;
      v6 = qsort(v23, v13, 1, sub_D8847);   /* vlna 84: komparator z asm */
      v17 = v13;
      while ( v17 > 0 )
      {
        LOWORD(v6) = (uint8_t)v23[--v17];
        v32 = v6;
        v18 = (uint8_t)v23[v17];
        v25[0] = v21[(int16_t)v28];
        LOBYTE(v6) = CalcFleetTravel_FF799(v25, v18, v24);
        if ( v24[5] )
        {
          --v13;
          SetShipsDestination_FFD08(v25, v32, v24);
          LOBYTE(v6) = v23[v13];
          v23[v17] = v6;
          goto LABEL_37;
        }
      }
    }
  }
  return v6;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1F8: using guessed type int dword_1AA1F8;
// 1AA200: using guessed type int dword_1AA200;
// 1AA214: using guessed type int dword_1AA214;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D8C79) --------------------------------------------------------
int sub_D8C79( int a1)
{
  int v1; // esi
  _BYTE v3[2160]; // [esp+0h] [ebp-870h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  word_1AA24C = a1;
  dword_1AA248 = 3753 * a1 + (uint8_t*)players_197F98;
  dword_1AA244 = (int)v3;
  sub_D76B8((int)v3, &word_1AA24E);
  qsort(dword_1AA244, word_1AA24E, 6, sub_D7662);   /* vlna 84: komparator z asm */
  v1 = -1;
  sub_D7764(dword_1AA244, &word_1AA24E);
  if ( word_1AA24E > 0 )
    v1 = *(int16_t *)(dword_1AA244 + 6 * (word_1AA24E - 1));
  dword_1AA244 = 0;
  return v1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA244: using guessed type int dword_1AA244;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;
// 1AA24E: using guessed type int16_t word_1AA24E;


//----- (000D8D11) --------------------------------------------------------
int sub_D8D11(int a1, int a2)
{
  uint8_t *v2;
  int v3;
  int v4;
  int v5;
  int v6;
  uint16_t *v7;

  /* wave 182: rewritten from the asm - Hex-Rays lost the whole body */
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  v2 = (uint8_t *)colonies_192B18 + 361 * a1;
  v3 = *(char *)v2;
  switch ( *((uint8_t *)players_197F98 + 3753 * a2 + 1575 + v3) )   /* 0xD8D2F [edx+ebx+627h] */
  {
    case 4:
      v4 = 2;
      v5 = 4;
      break;
    case 6:
      v4 = 0;
      v5 = 6;
      break;
    default:
      v4 = 1;
      v5 = 5;
      break;
  }
  if ( *((uint8_t *)players_197F98 + 3753 * a2 + 2232) && !*((uint8_t *)players_197F98 + 3753 * v3 + 2232) )
  {
    ++v4;
    --v5;
  }
  v6 = *(int16_t *)(v2 + 2);
  v7 = (uint16_t *)off_183554;
  return (v7[360 * v3 + v6] * v5 + v7[360 * a2 + v6] * v4) / 6;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000D8DE1) --------------------------------------------------------
char sub_D8DE1(int a1, int a2)
{
  uint8_t v3; // dl
  char result; // al
  uint8_t v5; // dl

  v3 = *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1575);
  result = 2;
  if ( v3 >= 4u && v3 <= 6u )
    result = 1;
  if ( result == 2 )
  {
    v5 = players_197F98[a1].personality;
    if ( v5 <= 3u )
    {
      result = 1;
    }
    else if ( v5 <= 5u )
    {
      result = 0;
    }
  }
  if ( result == 2 && players_197F98[a1].objective == 1 )
    result = 1;
  if ( result == 2 )
    return 1;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000D8E52) --------------------------------------------------------
int sub_D8E52(int a1, int a2, int a3)
{
  int v3; // ebx
  int v4; // edi
  int v5; // esi
  int v6; // eax
  int v7; // eax
  int v10; // [esp+8h] [ebp-8h]
  int v11; // [esp+Ch] [ebp-4h]

  a2 = (int8_t)a2;   /* edx spilled to var_C (byte ptr): read as a byte */
  a3 = (int16_t)a3;   /* ebx spilled to var_10 (word ptr): read as a word */
  v3 = numStars_19999A;
  v4 = 0;
  v10 = 3753 * a1;
  v5 = 113 * numStars_19999A;
  while ( v3 > 0 )
  {
    v6 = *(uint8_t *)(((uint8_t*)stars_19306C) + v5 - 57);
    v5 -= 113;
    --v3;
    if ( ((v6 >> a2) & 1) != 0 )
    {
      v11 = *(int16_t *)(v10 + (uint8_t*)players_197F98 + 804);
      v7 = CalcStarDistance_EBEB7(v3, a3);   /* wave 182: result was dropped */
      if ( v7 <= v11 && !(uint16_t)GetBit_1276F0(v5 + ((uint8_t*)stars_19306C) + 31, a3) )
        ++v4;
    }
  }
  return v4;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000D8ED2) --------------------------------------------------------
int sub_D8ED2( int a1, int a2, int a3, _BYTE *a4, _BYTE *a5, _WORD *a6, int a7)
{
  char *v7; // edi
  int v8; // ecx
  unsigned int v9; // esi
  unsigned int v10; // ebx
  char v11; // al
  int v12; // ecx
  int v13; // eax
  char *v14; // ecx
  int16_t v15; // ax
  int v16; // edx
  unsigned int v17; // ecx
  int v18; // ecx
  signed int v19; // edx
  uint16_t v20; // ax
  int v21; // eax
  int v22; // ebx
  uint16_t v23; // ax
  int v24; // eax
  int v25; // ecx
  unsigned int v26; // edi
  unsigned int v27; // ecx
  int v29; // eax
  int v30; // eax
  int v31; // edx
  int v33; // eax
  int v38; // [esp+14h] [ebp-54h]
  int v39; // [esp+18h] [ebp-50h]
  char *v40; // [esp+1Ch] [ebp-4Ch]
  int v41; // [esp+24h] [ebp-44h]
  int v42; // [esp+28h] [ebp-40h]
  int v43; // [esp+2Ch] [ebp-3Ch]
  int v44; // [esp+30h] [ebp-38h]
  int v45; // [esp+34h] [ebp-34h]
  int v46; // [esp+38h] [ebp-30h]
  int v47; // [esp+38h] [ebp-30h]
  unsigned int v48; // [esp+40h] [ebp-28h]
  unsigned int v49; // [esp+44h] [ebp-24h]
  int16_t v50; // [esp+48h] [ebp-20h]
  int16_t v51; // [esp+4Ch] [ebp-1Ch]
  int16_t v52; // [esp+50h] [ebp-18h]
  int16_t v53; // [esp+54h] [ebp-14h]
  int16_t v54; // [esp+58h] [ebp-10h]
  char v55; // [esp+5Ch] [ebp-Ch]
  uint8_t v56; // [esp+60h] [ebp-8h]
  char v57; // [esp+64h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v7 = (char *)(361 * a1 + (uint8_t*)colonies_192B18);
  v52 = *v7;
  v53 = *((_WORD *)v7 + 1);
  v8 = 17 * v53 + (uint8_t*)planets_1930D4;
  v54 = *(uint8_t *)(v8 + 2);
  v49 = 0;
  v57 = 1;
  v9 = 0;
  v10 = 0;
  v55 = stars_19306C[*(uint8_t *)(v8 + 2)].inNebula;
  v48 = 0;
  v11 = sub_D8DE1(word_1AA24C, *v7);
  v12 = (uint8_t)v7[10];
  v56 = v11;
  if ( v12 < a7 && !v7[6] && *(_BYTE *)(dword_1AA248 + 39) != 1 )
  {
    v13 = (uint8_t)v7[10];
    v14 = &v7[4 * v12];
    while ( v13 > 0 )
    {
      v38 = *((_DWORD *)v14 + 2) & 0xF;
      v14 -= 4;
      --v13;
      if ( v38 == word_1AA24C )
        v57 = 0;
    }
  }
  if ( v57 )
  {
    v51 = 0;
    v50 = sub_E5AE7(v7);
    while ( 1 )
    {
      v15 = *(_WORD *)(a2 + 2 * v51);
      if ( v15 == -1 )
        break;
      if ( v55 )
        v16 = dword_1AA1F4;
      else
        v16 = dword_1AA1DC;
      v9 += *(uint16_t *)(v16 + 16 * v15 + 2 * v52);
      v48 += *(uint16_t *)(2 * v50 + dword_1AA1FC + 8 * v15);
      ++v51;
      v10 += 1 << ships_197F9C[v15].design.size;
    }
    if ( !a6 && v10 > 0x96 )
    {
      v17 = v9;
      v9 = v10 * (__PAIR64__(v15 != -1, v9) / 0x96);
      if ( v9 < v17 )
        v9 = v17;
    }
    v46 = *(_DWORD *)(40 * word_1AA24C + dword_1AA208 + 2560 * v54 + 320 * (int8_t)colonies_192B18[a1].owner + 4 * a3);
    v45 = 0;
    v42 = 0;
    v44 = 0;
    v40 = v7;
    v18 = *(int16_t *)(v7 + 293);
    v43 = (uint32_t)players_197F98[v52].bc;
    while ( v42 < 7 && v18 + v43 > 0 && a3 > v44 )
    {
      v19 = *(int16_t *)(v40 + 277);
      if ( v19 <= -100 )
      {
        v41 = -(v19 + 100);
        if ( !*(_BYTE *)(((uint8_t*)ships_197F9C) - 129 * (v19 + 100) + 17) )
        {
          if ( *(int16_t *)(-129 * (v19 + 100) + ((uint8_t*)ships_197F9C) + 94) > v18 )
          {
            v21 = CalcBuyCost_E1002(v7, v19, v18);   /* wave 182: result was dropped */
            v22 = v21;
            if ( v21 <= v43 )
            {
              v23 = (uint16_t)CalcShipFirepowerVsShields_5EF17(v41, word_1AA24C);   /* wave 181: asm 0xD9188 movzx eax, ax */
              v43 -= v22;
              v45 += v23;
              v18 = 0;
              ++v44;
            }
          }
          else
          {
            v20 = (uint16_t)CalcShipFirepowerVsShields_5EF17(v41, word_1AA24C);   /* wave 181: asm 0xD914F movzx eax, ax */
            v45 += v20;
            ++v44;
            v18 -= *(int16_t *)(-129 * (v19 + 100) + ((uint8_t*)ships_197F9C) + 94);
          }
        }
      }
      v40 += 2;
      ++v42;
    }
    v47 = v45 + v46;
    if ( !(v9 + v48) || 4 * v47 > 3 * v9 )
    {
      v33 = a3;
      *a5 = 1;
      while ( v33 < 10 )
        *(_BYTE *)(10 * v54 + dword_1AA240 + v33++) = 1;
LABEL_67:
      if ( v49 > 0xFFFF )
        return 0xFFFF;
      return v49;
    }
    v24 = sub_D8D11(a1, word_1AA24C);   /* wave 182: 0xD91DD eax = var_5C, edx = word_1A224C */
    v39 = v24;
    v25 = (uint16_t)sub_5F804(a1, word_1AA24C);   /* D91DB movsx edx, word_1A224C */
    v26 = (uint16_t)sub_5F747(a1, word_1AA24C);
    v27 = v47 + v25;
    if ( v27 >= v9 + v56 || v26 >= v48 + v56 )
    {
      *a4 = 2;
      if ( 3 * v47 >= v9 )
      {
        if ( !v9 )
        {
          v9 = 1;
          v47 = 1;
        }
      }
      else
      {
        v9 = 3;
        v47 = 1;
      }
      v49 = v9 * v39 / (2 * v47);
      v30 = ((uint8_t*)stars_19306C) + 113 * v54;
      if ( (((int)*(uint8_t *)(v30 + 42) >> v52) & 1) == 0 )
        goto LABEL_65;
      v31 = *(uint8_t *)(v52 + v30 + 43);
      if ( (~(1 << word_1AA24C) & v31) == 0 && ((v31 >> word_1AA24C) & 1) != 0 )
        goto LABEL_65;
      goto LABEL_64;
    }
    *a4 = 1;
    if ( 3 * v27 >= v9 )
    {
      if ( !v9 )
      {
        v9 = 1;
        v27 = 1;
      }
    }
    else
    {
      v9 = 3;
      v27 = 1;
    }
    if ( 3 * v26 >= v48 )
    {
      if ( v48 )
      {
LABEL_46:
        if ( !a6 && v9 == 3 && v27 == 1 )
          *a4 = 6;
        if ( v27 >= (unsigned int)sub_10000 )
        {
          v9 >>= 8;
          v27 >>= 8;
        }
        if ( v26 >= (unsigned int)sub_10000 )
        {
          v48 >>= 8;
          v26 >>= 8;
        }
        v29 = sub_D8E52(word_1AA24C, v52, v54);
        v49 = v48 * (v9 * v39 / v27) / v26 * ISqrt_134C92(100 * v29) / 0xA;
        if ( !a6 )
          goto LABEL_65;
        a6[4] = v48 * (100 * v9 / v27) / v26;
        if ( a6[1] < a6[4] )
        {
          a6[2] = v53;
          a6[3] = v39;
          goto LABEL_65;
        }
LABEL_64:
        v49 = 0;
LABEL_65:
        if ( a3 <= 1 )
          v49 += v49 / 6;
        goto LABEL_67;
      }
      v48 = 1;
    }
    else
    {
      v48 = 3;
    }
    v26 = 1;
    goto LABEL_46;
  }
  return v49;
}
// 10000: using guessed type void sub_10000();
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 1AA1DC: using guessed type int dword_1AA1DC;
// 1AA1F4: using guessed type int dword_1AA1F4;
// 1AA1FC: using guessed type int dword_1AA1FC;
// 1AA208: using guessed type int dword_1AA208;
// 1AA240: using guessed type int dword_1AA240;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D93F8) --------------------------------------------------------
int sub_D93F8( int a1, int a2, _WORD *a3)
{
  int16_t v4; // dx
  int v5; // eax
  int v6; // eax
  int result; // eax
  int16_t v8; // [esp+0h] [ebp-10h]
  int v9; // [esp+4h] [ebp-Ch]
  int16_t v10; // [esp+8h] [ebp-8h]
  char v11; // [esp+Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v8 = a1;   /* wave 181: v8 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = *(_WORD *)(146 * a1 + dword_1AA1C8 + 2 * a2);
  v11 = 0;
  v10 = 1;
  *a3 = *(_WORD *)(dword_1AA1D4 + 2 * v4);
  while ( !v11 )
  {
    if ( ++v4 != word_1AA218
      && (v9 = *(int16_t *)(dword_1AA1D4 + 2 * v4), v5 = ((uint8_t*)ships_197F9C) + 129 * v9, *(char *)(v5 + 99) == v8)
      && a2 == *(_WORD *)(v5 + 101) )
    {
      if ( a2 == *(char *)(dword_1AA248 + 1438) || *(_BYTE *)(v5 + 127) != 5 )
      {
        v6 = v10++;
        a3[v6] = v9;
      }
    }
    else
    {
      v11 = 1;
    }
  }
  result = v10;
  a3[v10] = -1;
  return result;
}
// 197F9C: using guessed type int ships_197F9C;
// 1AA1C8: using guessed type int dword_1AA1C8;
// 1AA1D4: using guessed type int dword_1AA1D4;
// 1AA218: using guessed type int16_t word_1AA218;
// 1AA248: using guessed type int dword_1AA248;


//----- (000D94B3) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
/* wave 184: the frame above the moved ebp (Hex-Rays made it arguments a5..a26) */
#pragma pack(push, 1)
typedef struct {
  int a5;
  int a6;
  int a7;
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
  hr_int128_t a23;
  int64_t a24;
  int64_t a25;
  int64_t a26;
} frameD94B3_t;
#pragma pack(pop)
/* the frame fields are 8 and 16 bytes wide: Hex-Rays HIWORD is their top word, not the second word */
#pragma push_macro("HIWORD")
#pragma push_macro("SHIWORD")
#undef HIWORD
#undef SHIWORD
#define HIWORD(x)  (*((unsigned short*)&(x) + sizeof(x) / 2 - 1))
#define SHIWORD(x) (*((short*)&(x) + sizeof(x) / 2 - 1))
void sub_D94B3(int a1, int a2, int a3, int a4)
{
  _WORD *v26; // edi
  int v27; // esi
  int v28; // ebx
  int16_t v29; // ax
  uint8_t v30; // al
  int v31 = 0; // eax
  int v32 = 0; // eax
  int16_t v33; // ax
  int16_t v34; // ax
  char v35; // cl
  int16_t v36; // dx
  int v37; // [esp+72h] [ebp-6FAh]
  int v38; // [esp+76h] [ebp-6F6h]
  int16_t *v39; // [esp+7Ah] [ebp-6F2h]
  int16_t v40; // [esp+7Eh] [ebp-6EEh]
  int16_t v41[502]; // [esp+82h] [ebp-6EAh] BYREF
  _BYTE v42[752]; // [esp+46Eh] [ebp-2FEh] BYREF
  /* wave 182: v43..v43 are one 72-byte record in the frame (ebp-Eh) */
  _BYTE blkD94B3_v43[72];
#define v43 ((_BYTE *)(blkD94B3_v43 + 0))

  frameD94B3_t frmD94B3;
  memset(&frmD94B3, 0, sizeof(frmD94B3));
#define a5 (frmD94B3.a5)
#define a6 (frmD94B3.a6)
#define a7 (frmD94B3.a7)
#define a8 (frmD94B3.a8)
#define a9 (frmD94B3.a9)
#define a10 (frmD94B3.a10)
#define a11 (frmD94B3.a11)
#define a12 (frmD94B3.a12)
#define a13 (frmD94B3.a13)
#define a14 (frmD94B3.a14)
#define a15 (frmD94B3.a15)
#define a16 (frmD94B3.a16)
#define a17 (frmD94B3.a17)
#define a18 (frmD94B3.a18)
#define a19 (frmD94B3.a19)
#define a20 (frmD94B3.a20)
#define a21 (frmD94B3.a21)
#define a22 (frmD94B3.a22)
#define a23 (frmD94B3.a23)
#define a24 (frmD94B3.a24)
#define a25 (frmD94B3.a25)
#define a26 (frmD94B3.a26)
  v37 = a4;   /* wave 181: v37 saved by the prologue (push ecx) */
  v38 = a3;   /* wave 181: v38 saved by the prologue (push ebx) */
  v39 = a2;   /* wave 181: v39 saved by the prologue (push edx) */
  v40 = a1;   /* wave 181: v40 saved by the prologue (push eax) */
  BYTE6(a26) = 0;
  *(_DWORD *)((char *)&a25 + 6) = 0;
  v26 = 0;
  if ( a2 )
  {
    *(_DWORD *)((char *)&a23 + 2) = *(_DWORD *)a2;
    *(_DWORD *)((char *)&a23 + 6) = *(_DWORD *)(a2 + 4);
    WORD5(a23) = *(_WORD *)(a2 + 8);
    v26 = (_WORD *)&a23 + 1;
  }
  memset(v43, 0, 72);
  memset(v42, 0, 500);
  *(_DWORD *)((char *)&a26 + 2) = sub_D93F8(word_1AA24C, v40, v41);
  *(_DWORD *)((char *)&a24 + 6) = numColonies_199996;
  *(_DWORD *)((char *)&a24 + 2) = 361 * numColonies_199996;
  v27 = 2 * numColonies_199996;
  *(_DWORD *)((char *)&a25 + 2) = &v42[numColonies_199996 + 500];
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        if ( *(int *)((char *)&a24 + 6) <= 0 )
        {
          if ( BYTE6(a26) && !v39 )
          {
            v33 = 250;
            do
            {
              if ( 3 * *(uint16_t *)&v42[2 * --v33] < 2 * HIWORD(a25) )
                *(_WORD *)&v42[2 * v33] = 0;
            }
            while ( v33 > 0 );
            v34 = RandomWeightedIndex_FE92D((const uint16_t *)v42, 250);
            v35 = v42[v34 + 500];
            v36 = planets_1930D4[colonies_192B18[v34].planet].star;
            *(_WORD *)(dword_1AA1C8 + 146 * word_1AA24C + 2 * v40) = -1;
            CalcFleetTravel_FF799(v41, v36, (_BYTE *)&a19 + 2);
            SetShipsDestination_FFD08(v41, v36, (_BYTE *)&a19 + 2);
            while ( SWORD1(a26) > 0 )
            {
              --*(_DWORD *)((char *)&a26 + 2);
              ships_197F9C[v41[SWORD1(a26)]].mission = v35;
            }
          }
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD87B1 je epilog funkce */
        }
        *(_DWORD *)((char *)&a24 + 2) -= 361;
        --*(_DWORD *)((char *)&a25 + 2);
        --*(_DWORD *)((char *)&a24 + 6);
        v28 = *(char *)(*(_DWORD *)((char *)&a24 + 2) + (uint8_t*)colonies_192B18);
        v27 -= 2;
        if ( v28 != -1 && (v39 || sub_D7669(word_1AA24C, v28)) && (!v39 || *v39 == v28) )
        {
          *(_DWORD *)((char *)&a23 + 14) = *(uint8_t *)(17
                                                              * *(int16_t *)(*(_DWORD *)((char *)&a24 + 2)
                                                                           + (uint8_t*)colonies_192B18
                                                                           + 2)
                                                              + (uint8_t*)planets_1930D4
                                                              + 2);
          if ( !v43[*(_DWORD *)((char *)&a23 + 14)]
            && (((int)*(uint8_t *)(*(_DWORD *)((char *)&a23 + 14) + dword_1AA214) >> word_1AA24C) & 1) != 0 )
          {
            CalcFleetTravel_FF799(v41, SHIWORD(a23), (_BYTE *)&a15 + 2);
            if ( HIBYTE(a16) )
            {
              if ( BYTE2(a16) < 0xAu )
              {
                v29 = sub_D8ED2(
                        SHIWORD(a24),
                        (int)v41,
                        BYTE2(a16),
                        (_BYTE *)(uintptr_t)*(uint32_t *)((char *)&a25 + 2),   /* 32-bit slot of the frame */
                        &v43[*(_DWORD *)((char *)&a23 + 14)],
                        v26,
                        v37);
                *(_WORD *)&v42[v27] = v29;
                if ( v29 )
                  break;
              }
            }
          }
        }
      }
      v30 = v42[*(_DWORD *)((char *)&a24 + 6) + 500];
      if ( v30 >= 2u )
        break;
      if ( v30 == 1 )
      {
        if ( v38 != 1 )
          goto LABEL_30;
        HIWORD(v32) = a26;
        if ( HIWORD(a25) < *(_WORD *)&v42[v27] )
        {
          LOWORD(v32) = *(_WORD *)&v42[v27];
          *(_DWORD *)((char *)&a25 + 6) = v32;
          if ( v26 )
          {
            if ( (int16_t)v26[2] != -1 )
            {
              v39[2] = v26[2];
              v39[3] = v26[3];
              v39[4] = v26[4];
            }
          }
        }
LABEL_23:
        BYTE6(a26) = 1;
      }
    }
    if ( v30 <= 2u )
      break;
    if ( v30 == 6 )
    {
      if ( v38 == 6 )
        goto LABEL_21;
LABEL_30:
      *(_WORD *)&v42[v27] = 0;
    }
  }
  if ( v38 != 2 )
    goto LABEL_30;
LABEL_21:
  HIWORD(v31) = a26;
  if ( HIWORD(a25) < *(_WORD *)&v42[v27] )
  {
    LOWORD(v31) = *(_WORD *)&v42[v27];
    *(_DWORD *)((char *)&a25 + 6) = v31;
  }
  goto LABEL_23;
#undef v43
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
}
// D95BC: inconsistent variable size for '^7E0.16'
// D95BF: inconsistent variable size for '^7E0.16'
// D95CF: inconsistent variable size for '^7E0.16'
// D9626: inconsistent variable size for '^7E0.16'
// D9524: inconsistent variable size for '^7F0.8'
// D9558: inconsistent variable size for '^7F0.8'
// D9644: inconsistent variable size for '^7F0.8'
// D96F7: inconsistent variable size for '^7F0.8'
// D94C7: inconsistent variable size for '^7F8.8'
// D9689: inconsistent variable size for '^7F8.8'
// D96B0: inconsistent variable size for '^7F8.8'
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199996: using guessed type int16_t numColonies_199996;
// 1AA1C8: using guessed type int dword_1AA1C8;
// 1AA214: using guessed type int dword_1AA214;
// 1AA24C: using guessed type int16_t word_1AA24C;


#pragma pop_macro("HIWORD")
#pragma pop_macro("SHIWORD")

//----- (000D97EE) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - sub_D94B3(star, 0, a1, a2) for every star with an
   entry in the word_1AA24C row of dword_1AA1C8 (146 bytes per player); shared epilogue D775E */
int sub_D97EE(int a1, int a2)
{
  int16_t v3; // si

  for ( v3 = numStars_19999A; v3 > 0; )
  {
    --v3;
    if ( *(int16_t *)(dword_1AA1C8 + 146 * word_1AA24C + 2 * v3) != -1 )
      sub_D94B3(v3, 0, a1, a2);
  }
  return 0;
}


//----- (000D983F) --------------------------------------------------------
int sub_D983F(int a1, int *a2, int a3, _DWORD *a4, int a5)
{
  int *v6; // edi
  int v7; // edx
  unsigned int *v8; // eax
  _BYTE *v9; // eax
  int result; // eax
  int v11; // [esp+0h] [ebp-40h]
  unsigned int v12; // [esp+8h] [ebp-38h]
  int v13; // [esp+Ch] [ebp-34h]
  int v14; // [esp+10h] [ebp-30h]
  int v15; // [esp+14h] [ebp-2Ch]
  int v16; // [esp+1Ch] [ebp-24h]
  unsigned int v17; // [esp+20h] [ebp-20h]
  int v18; // [esp+24h] [ebp-1Ch]
  int v19; // [esp+28h] [ebp-18h]
  char *v20; // [esp+2Ch] [ebp-14h]
  int v21; // [esp+30h] [ebp-10h]
  int v22; // [esp+34h] [ebp-Ch]
  int v23; // [esp+38h] [ebp-8h]
  char v24; // [esp+3Ch] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  *a4 = 0;
  v22 = *a2;
  v6 = (int *)(63 * *a2 + v11);
  v16 = v11 + 63 * *a2 + 63;
  while ( 1 )
  {
    result = v22;
    v16 -= 63;
    v6 = (int *)((char *)v6 - 63);
    --v22;
    if ( result <= 0 )
      break;
    v18 = *v6;
    v24 = 0;
    v13 = 0;
    v23 = 2560 * *v6;
    while ( !v24 && v13 < 10 )
    {
      v7 = numPlayers_199998;
      v14 = 4 * v13;
      v20 = (char *)v6 + 2 * numPlayers_199998;
      v19 = 40 * numPlayers_199998;
      v12 = -1;
      v17 = 0;
      v21 = 320 * numPlayers_199998;
      while ( v7 > 0 )
      {
        v20 -= 2;
        v19 -= 40;
        v21 -= 320;
        --v7;
        if ( v20[47] )
        {
          v8 = (unsigned int *)(v14 + v19 + dword_1AA208 + v23 + 320 * word_1AA24C);
          if ( *v8 < v12 )
            v12 = *v8;
          v17 += *(_DWORD *)(v14 + v23 + dword_1AA1F0 + v21 + 40 * word_1AA24C);
        }
      }
      if ( v17 < v12 )
        v24 = 1;
      ++v13;
    }
    if ( !v24 && (!a5 || *a2 > 1) )
    {
      memmove(v6, v16, 63 * (--*a2 - v22));
      *(_BYTE *)(*a4 + a3) = v18;
      v15 = 0;
      ++*a4;
      do
      {
        v9 = (_BYTE *)(v15 + 10 * v18 + dword_1AA240);
        ++v15;
        *v9 = 1;
      }
      while ( v15 < 10 );
    }
  }
  return result;
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 199998: using guessed type int16_t numPlayers_199998;
// 1AA1F0: using guessed type int dword_1AA1F0;
// 1AA208: using guessed type int dword_1AA208;
// 1AA240: using guessed type int dword_1AA240;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D99D8) --------------------------------------------------------
int sub_D99D8(int a1, _DWORD *a2, int a3)
{
  int result; // eax
  int v3; // ebx
  int v4; // esi
  int v5; // ecx
  int v6; // [esp+0h] [ebp-Ch]
  int v7; // [esp+4h] [ebp-8h]
  int v8; // [esp+8h] [ebp-4h]

  v7 = a1;   /* wave 181: v7 saved by the prologue (push eax) */
  v6 = a3;   /* wave 182: 0xD99E0 push ebx - the caller's byte table */
  result = word_1AA218;
  *a2 = 0;
  v8 = result;
  v3 = 2 * result;
  while ( v3 > 0 )
  {
    v3 -= 2;
    v4 = *(int16_t *)(v3 + dword_1AA1D4);
    v5 = 129 * v4;
    result = 129 * v4 + ((uint8_t*)ships_197F9C);
    --v8;
    if ( *(char *)(result + 99) == word_1AA24C )
    {
      if ( sub_FF6BE(result) )
      {
        result = ((uint8_t*)ships_197F9C);
        LOBYTE(result) = *(_BYTE *)(v5 + ((uint8_t*)ships_197F9C) + 127);
        switch ( (char)result )
        {
          case 0:
          case 2:
          case 3:
          case 5:
          case 7:
            result = v7 + 2 * *a2;
            *(_WORD *)result = v4;
            ++*a2;
            break;
          default:
            continue;
        }
      }
      else
      {
        result = *(char *)(v6 + (int16_t)sub_1003F2(v5 + ((uint8_t*)ships_197F9C), (int)a2));
        if ( result != -1 )
        {
          result = v7 + 2 * *a2;
          *(_WORD *)result = v4;
          ++*a2;
        }
      }
    }
  }
  return result;
}
// 197F9C: using guessed type int ships_197F9C;
// 1AA1D4: using guessed type int dword_1AA1D4;
// 1AA218: using guessed type int16_t word_1AA218;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D9A7E) --------------------------------------------------------
void sub_D9A7E(int a1, int a2, int a3, int a4)
{
  int16_t *v4; // edi
  int v5; // ebx
  int v6; // eax
  int v7; // esi
  char v8; // al
  uint16_t v9; // dx
  int16_t v10; // ax
  int16_t v11; // ax
  int v12; // eax
  int v13; // edx
  int i; // eax
  int v15; // edx
  int v16; // eax
  int v17; // edx
  unsigned int v18; // ecx
  int v19; // ebx
  int v20; // ecx
  int v21; // edx
  int v22; // eax
  int v23; // esi
  int j; // esi
  uint8_t v25; // cl
  int v26; // edx
  int v27; // [esp+0h] [ebp-1672h]
  /* [ebp-166Eh..ebp+0Eh] is one block: v28 (2880), v29 (1000, the ship list), v30 (1000), v31 (788), v32 (72),
     v33 (the 16-byte record of CalcFleetTravel_FF799 / SetShipsDestination_FFD08, v34 = its byte 4). D9F2E reads the ships as
     v28[j + 2878] = v29[j - 2], so they must be adjacent (were separate locals) */
  _BYTE blkD9A7E[2880 + 1000 + 1000 + 788 + 72 + 16];
#define v28 (blkD9A7E)
#define v29 (blkD9A7E + 2880)
#define v30 (blkD9A7E + 3880)
#define v31 (blkD9A7E + 4880)
#define v32 (blkD9A7E + 5668)
#define v33 (blkD9A7E + 5740)
#define v34 (*(uint8_t *)(v33 + 4))
  int v35; // [esp+1680h] [ebp+Eh] BYREF
  int v36; // [esp+1684h] [ebp+12h] BYREF
  int v37; // [esp+1688h] [ebp+16h]
  int v38; // [esp+168Ch] [ebp+1Ah]
  signed int v39; // [esp+1690h] [ebp+1Eh]
  int16_t v40[2]; // [esp+1694h] [ebp+22h] BYREF
  unsigned int v41; // [esp+1698h] [ebp+26h]
  int v42; // [esp+169Ch] [ebp+2Ah]
  int v43; // [esp+16A0h] [ebp+2Eh]
  int v44; // [esp+16A4h] [ebp+32h]
  _DWORD *v45; // [esp+16A8h] [ebp+36h]
  int v46; // [esp+16ACh] [ebp+3Ah]
  _DWORD *v47; // [esp+16B0h] [ebp+3Eh]
  int v48; // [esp+16B4h] [ebp+42h]
  int v49; // [esp+16B8h] [ebp+46h]
  int v50; // [esp+16BCh] [ebp+4Ah]
  int v51; // [esp+16C0h] [ebp+4Eh]
  int v52; // [esp+16C4h] [ebp+52h]
  int v53; // [esp+16C8h] [ebp+56h]
  int v54; // [esp+16CCh] [ebp+5Ah]
  int v55; // [esp+16D0h] [ebp+5Eh]
  int v56; // [esp+16D4h] [ebp+62h]
  int16_t v57; // [esp+16D8h] [ebp+66h] BYREF
  char v58; // [esp+16DCh] [ebp+6Ah]
  char v59; // [esp+16E0h] [ebp+6Eh]
  char v60; // [esp+16E4h] [ebp+72h]
  char v61; // [esp+16E8h] [ebp+76h]
  char v62; // [esp+16ECh] [ebp+7Ah]
  char v63; // [esp+16F0h] [ebp+7Eh]

  v27 = a1;   /* wave 181: v27 saved by the prologue (push eax) */
  v4 = (int16_t *)a2;
  v61 = a4;
  sub_D99D8((int)v29, &v36, a3);   /* wave 182: ebx passes through */
  v5 = (int)v32;
  v59 = 0;
  v6 = sub_D983F(v27, (int *)a2, (int)v32, &v35, a4);
  while ( !v59 && *(int *)v4 > 0 )
  {
    ServiceAudioTick_FE8BE(v6, a2, v5, v4);
    memset(v31, -1, 500);
    memset(v30, -1, 500);
    v5 = 2880;
    memset(v28, 0, 2880);
    v52 = 2 * v36;
    while ( v52 > 0 )
    {
      v52 -= 2;
      v7 = *(int16_t *)&v29[v52];
      v5 = 129 * v7;
      v8 = GetBit_1276F0(129 * v7 + ((uint8_t*)ships_197F9C) + 23, 0xBu);
      v30[v7 + 500] = 10;
      v58 = v8;
      v42 = *(_DWORD *)v4;
      v37 = -1;
      v44 = 129 * v7;
      v38 = v27 + 63 * v42;
      while ( v42 > 0 )
      {
        v38 -= 63;
        v9 = *(_WORD *)(v38 + 4);
        v53 = *(_DWORD *)v38;
        v10 = sub_D7F34(v7, v9, v53);
        *(_WORD *)&v31[2 * v53 + 500] = v10;
        --v42;
        if ( *(int16_t *)(v44 + ((uint8_t*)ships_197F9C) + 101) >= 72 )
        {
          v5 = (int)&v57;
          v11 = sub_D383F(v7, v53, &v57);
        }
        else
        {
          v5 = (int16_t)v53;
          v11 = sub_D3576(word_1AA24C, *(_WORD *)(v44 + ((uint8_t*)ships_197F9C) + 101), v53, &v57, v58);
        }
        v43 = v11;
        if ( v11 < 10 )
        {
          v12 = (uint8_t)v30[v7 + 500];
          v60 = 0;
          if ( v12 > v43 )
            goto LABEL_20;
          if ( v12 == v43 )
          {
            if ( v37 == -1 )
              goto LABEL_20;
            v13 = v12;
            v46 = 63 * v37 + v27;
            for ( i = v38 + 4 * v12; ; i += 4 )
            {
              v5 = 4 * v13;
              if ( *(_DWORD *)(i + 7) )
                break;
              v5 += v46;
              if ( *(_DWORD *)(v5 + 7) )
                break;
              ++v13;
            }
            v15 = 4 * v13;
            v16 = v15 + v38;
            v50 = v15;
            if ( *(_DWORD *)(v15 + v38 + 7) )
            {
              v5 = v27 + 63 * v37;
              v17 = v5 + v15;
              if ( !*(_DWORD *)(v17 + 7)
                || (v18 = *(_DWORD *)(v17 + 7),
                    v39 = *(_DWORD *)&v28[40 * *(_DWORD *)v5 + v50],
                    v5 = v39,
                    sub_FEB70(*(_DWORD *)&v28[40 * v53 + v50], *(_DWORD *)(v16 + 7), v39, v18) < 0) )
              {
LABEL_20:
                v60 = 1;
              }
            }
          }
          if ( v60 )
          {
            v37 = v42;
            v30[v7 + 500] = v43;
            v31[v7] = *(_BYTE *)v38;
            v30[v7] = v57;
          }
        }
      }
      if ( v37 != -1 )
      {
        v19 = *(_DWORD *)(v27 + 63 * v37);
        v20 = 40 * v19;
        v21 = (uint8_t)v30[v7 + 500];
        v5 = 2 * v19;
        v22 = v20 + 4 * v21;
        while ( v21 < 10 )
        {
          v22 += 4;
          ++v21;
          *(_DWORD *)&v28[v22 - 4] += *(int16_t *)&v31[v5 + 500];
        }
      }
    }
    v6 = *(_DWORD *)v4;
    v51 = v6;
    v62 = 0;
    a2 = v27 + 63 * v6;
    while ( v51 > 0 )
    {
      --v51;
      v63 = 0;
      a2 -= 63;
      v5 = 0;
      v45 = (_DWORD *)a2;
      v47 = (_DWORD *)a2;
      v48 = a2;
      v6 = *(_DWORD *)a2;
      v55 = a2;
      v54 = a2;
      v31[v6 + 644] = 10;
      while ( v31[v6 + 644] == 10 && v5 < 10 )
      {
        if ( *(_DWORD *)(v54 + 4 * v5 + 7) || !*(_DWORD *)(v54 + 43) )
        {
          v39 = 40 * *v47;
          if ( *(_DWORD *)(v48 + 7) <= *(_DWORD *)&v28[4 * v5 + v39] )
          {
            if ( !v63 )
              v31[v6 + 716] = v5;
            v39 = 4 * v5;
            v41 = 4 * (*(_DWORD *)(v55 + 7) + 2);
            v23 = 4 * v5 + 40 * *v45;
            v63 = 1;
            if ( v41 < *(_DWORD *)&v28[v23] )
              v31[v6 + 644] = v5;
          }
        }
        v48 += 4;
        v55 += 4;
        ++v5;
      }
      if ( !v63 && !v61 )
      {
        v62 = 1;
        v31[v6 + 716] = -1;
      }
    }
    if ( v62 )
    {
      --*(_DWORD *)v4;
    }
    else
    {
      v59 = 1;
      v40[1] = -1;
      for ( j = 2 * v36; j > 0; j -= 2 )
      {
        v40[0] = *(_WORD *)&v28[j + 2878];
        v6 = v40[0];
        a2 = (char)v30[v40[0]];
        if ( a2 != -1 )
        {
          a2 = ((uint8_t*)ships_197F9C);
          LOBYTE(v6) = sub_FF6BE(((uint8_t*)ships_197F9C) + 129 * v40[0]);
          if ( (_BYTE)v6 )
          {
            CalcFleetTravel_FF799(v40, (char)v30[v40[0]], v33);
            v6 = v40[0];
            v5 = (char)v31[(char)v31[v40[0]] + 644];
            a2 = v34;
            if ( v5 >= v34 )
            {
              v49 = (int16_t)FindStarAt_7A3E3(
                               ships_197F9C[v40[0]].x,
                               ships_197F9C[v40[0]].y);
              v26 = ((uint8_t*)ships_197F9C);
              ships_197F9C[v40[0]].mission = 5;
              v6 = v40[0];
              v56 = v26;
              a2 = (char)v31[v40[0]];
              v39 = (char)v31[a2 + 716];
              v41 = v34;
              v5 = -1;
              if ( v39 > v34 )
              {
                a2 = v56 + 129 * v40[0];
                v25 = *(_BYTE *)(a2 + 100);
                if ( v25 )
                {
                  if ( v25 <= 1u )
                  {
                    v5 = (char)v30[v40[0]];
                  }
                  else if ( v25 == 2 )
                  {
                    *(_WORD *)(a2 + 101) = v49;
                    v6 = v56 + 129 * v40[0];
                    *(_BYTE *)(v6 + 100) = 0;
                  }
                }
              }
              else
              {
                v5 = a2;
              }
              if ( v5 != -1 )
              {
                v5 = (int)v33;
                SetShipsDestination_FFD08(v40, (char)v30[v40[0]], v33);
                a2 = 146 * word_1AA24C + dword_1AA1C8;
                v6 = v49;
                *(_WORD *)(a2 + 2 * v49) = -1;
              }
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD87B1 je epilog funkce */
}
#undef v28
#undef v29
#undef v30
#undef v31
#undef v32
#undef v33
#undef v34
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F9C: using guessed type int ships_197F9C;
// 1AA1C8: using guessed type int dword_1AA1C8;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000D9F85) --------------------------------------------------------
void sub_D9F85(int16_t *a1)
{
  int v1; // ebx
  int v2; // eax
  int v3; // edx
  _BYTE *v4; // eax
  _BYTE *v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // ecx
  int i; // esi
  int v10; // eax
  int v11; // ecx
  char *v12; // eax
  char v13; // cl
  int v14; // esi
  int v15; // esi
  int j; // edx
  int v17; // eax
  char v18; // ch
  uint8_t* v19; // ebx
  uint8_t v20; // al
  int v21; // edx
  _BYTE *v22; // ecx
  uint16_t v23; // ax
  _BOOL1 v24; // zf
  int v25; // eax
  uint8_t *v26; // ecx
  uint16_t v27; // ax
  uint8_t v28; // al
  int v29; // esi
  int v30; // ebx
  int v31; // ecx
  char v32; // al
  int v33; // eax
  uint8_t v34; // dl
  int v35; // eax
  int v36; // edi
  int v37; // eax
  /* wave 182: v38..v41 are one block in the frame (ebp-1B9Ah..ebp+3Eh); the
     code indexes across them (v41[v29 - 7123] is a v38 record, v39[35*s - 40]
     reaches back into v38), so they must stay adjacent like in the original. */
  _BYTE blkD9F85[7128];
#define v38 ((_DWORD *)blkD9F85)
#define v39 (blkD9F85 + 4536)
#define v40 (blkD9F85 + 7056)
#define v41 (blkD9F85 + 7066)
  int v42; // [esp+1BD8h] [ebp+3Eh]
  int v43; // [esp+1BDCh] [ebp+42h] BYREF
  int v44; // [esp+1BE0h] [ebp+46h]
  int v45; // [esp+1BE4h] [ebp+4Ah]
  int v46; // [esp+1BE8h] [ebp+4Eh]
  int v47; // [esp+1BECh] [ebp+52h]
  int v48; // [esp+1BF0h] [ebp+56h]
  int v49; // [esp+1BF4h] [ebp+5Ah]
  int v50; // [esp+1BF8h] [ebp+5Eh]
  int v51; // [esp+1BFCh] [ebp+62h]
  int v52; // [esp+1C00h] [ebp+66h]
  int v53; // [esp+1C04h] [ebp+6Ah]
  int v54; // [esp+1C08h] [ebp+6Eh]
  int v55; // [esp+1C0Ch] [ebp+72h]
  int v56; // [esp+1C10h] [ebp+76h]
  int16_t v57; // [esp+1C14h] [ebp+7Ah]
  int v58; // [esp+1C18h] [ebp+7Eh]

  v43 = 0;
  v38[0] = -1;
  memset(v38, 0, 4536);
  memset(v40, -1, 72);
  v1 = numStars_19999A;
  v42 = 113 * numStars_19999A;
  v55 = 8 * numStars_19999A;
  v54 = 2560 * numStars_19999A;
  while ( v1 > 0 )
  {
    v42 -= 113;
    v55 -= 8;
    v2 = *(uint8_t *)(v42 + ((uint8_t*)stars_19306C) + 56);
    v54 -= 2560;
    --v1;
    if ( ((v2 >> word_1AA24C) & 1) != 0 )
    {
      v50 = v54;
      v56 = 80 * v1;
      v3 = numPlayers_199998;
      v49 = v55;
      v45 = 10 * numPlayers_199998;
      v46 = 320 * numPlayers_199998;
      v52 = 2 * numPlayers_199998;
LABEL_19:
      while ( v3 > 0 )
      {
        v45 -= 10;
        v46 -= 320;
        --v3;
        v52 -= 2;
        if ( v3 != word_1AA24C )
        {
          v4 = (_BYTE *)(v45 + v56 + dword_1AA1E4);
          if ( v4[9] )
          {
            if ( *v4 || *(_BYTE *)(v3 + v49 + dword_1AA20C) )
            {
              v51 = 0;
              while ( 1 )
              {
                v5 = (_BYTE *)(v51 + v45 + v56 + dword_1AA1E4);
                if ( *v5 )
                  break;
                if ( ++v51 >= 10 )
                  goto LABEL_19;
              }
              ServiceAudioTick_FE8BE((int)v5, v3, v1, a1);
              if ( (char)v40[v1] == -1 )
              {
                v6 = 63 * v43;
                *((_BYTE *)&v38[1] + v6 + 2) = -1;
                *(_DWORD *)((char *)v38 + v6) = v1;
                LOBYTE(v6) = v43++;
                v40[v1] = v6;
              }
              v7 = 63 * (char)v40[v1];
              v8 = *((uint8_t *)&v38[1] + v7 + 2);
              *(_WORD *)((char *)&v38[1] + v7) |= 1 << v3;
              if ( v8 > v51 )
                *((_BYTE *)&v38[1] + v7 + 2) = v51;
              v48 = v46;
              for ( i = 4 * v51; i < 40; i += 4 )
              {
                a1 = (int16_t *)(40 * word_1AA24C);
                v10 = i + 63 * (char)v40[v1];
                v11 = *(_DWORD *)((char *)a1 + v48 + v50 + dword_1AA1F0 + i);
                *(_DWORD *)((char *)&v38[1] + v10 + 3) += v11;
              }
              v12 = (char *)&v38[11] + 63 * (char)v40[v1] + v52 + 3;
              v13 = v51;
              *v12 = 1;
              v12[1] = v13;
            }
          }
        }
      }
      v14 = (char)v40[v1];
      if ( v14 != -1 )
      {
        v15 = *((uint8_t *)&v38[1] + 63 * v14 + 2);
        for ( j = 4 * v15; j < 40; j += 4 )
        {
          v17 = j + 63 * (char)v40[v1];
          if ( !*(_DWORD *)((char *)&v38[1] + v17 + 3) )
            *(_DWORD *)((char *)&v38[1] + v17 + 3) = 1;
          ++v15;
        }
      }
    }
  }
  memset(v39, 0, 2520);
  v18 = 0;
  v19 = 129 * numShips_199994 + ((uint8_t*)ships_197F9C);
  while ( v19 > ((uint8_t*)ships_197F9C) )
  {
    v19 -= 129;
    if ( *(char *)(v19 + 99) >= 8 && *(_BYTE *)(v19 + 20) )
    {
      v20 = *(_BYTE *)(v19 + 100);
      if ( v20 )
      {
        if ( v20 <= 2u )
        {
          v25 = v20 == 1 ? *(int16_t *)(v19 + 101) - 500 : *(int16_t *)(v19 + 101) - 1000;
          if ( (((int)stars_19306C[v25].hasColony >> word_1AA24C) & 1) != 0 )
          {
            v26 = &v39[35 * v25 - 40 + 5 * *(char *)(v19 + 99)];
            v27 = (uint16_t)CalcShipFirepowerVsShields_5EF17((int)(v19 - ((uint8_t*)ships_197F9C)) / 129, word_1AA24C);   /* wave 181: movzx eax, ax */
            v24 = v27 + *(_DWORD *)(v26 + 1) == 0;
            *(_DWORD *)(v26 + 1) += v27;
            if ( v24 )
              *(_DWORD *)(v26 + 1) = 1;
            v28 = *(_BYTE *)(v19 + 109);
            if ( v28 < *v26 )
              *v26 = v28;
            goto LABEL_45;
          }
        }
      }
      else
      {
        v21 = *(int16_t *)(v19 + 101);
        if ( (((int)stars_19306C[v21].hasColony >> word_1AA24C) & 1) != 0 )
        {
          v22 = &v39[35 * v21 - 40 + 5 * *(char *)(v19 + 99)];
          v23 = (uint16_t)CalcShipFirepowerVsShields_5EF17((int)(v19 - ((uint8_t*)ships_197F9C)) / 129, word_1AA24C);   /* wave 181: movzx eax, ax */
          v24 = v23 + *(_DWORD *)(v22 + 1) == 0;
          *(_DWORD *)(v22 + 1) += v23;
          if ( v24 )
            *(_DWORD *)(v22 + 1) = 1;
          *v22 = 0;
LABEL_45:
          v18 = 1;
        }
      }
    }
  }
  if ( v18 )
  {
    v44 = 7;
    v57 = 15;
    do
    {
      v29 = 63 * v43;
      --v44;
      --v57;
      v30 = numStars_19999A;
      v58 = 1 << v57;
      v31 = 5 * v44 + 35 * numStars_19999A;
      while ( v30 > 0 )
      {
        v31 -= 35;
        --v30;
        if ( *(_DWORD *)&v39[v31 + 1] )
        {
          if ( (char)v40[v30] == -1 )
          {
            v29 += 63;
            v41[v29 - 7123] = -1;
            v32 = v43;
            *(_DWORD *)&v41[v29 - 7129] = v30;
            ++v43;
            v40[v30] = v32;
          }
          v33 = 63 * (char)v40[v30];
          *(_WORD *)((char *)&v38[1] + v33) |= v58;
          v34 = v39[v31];
          if ( v34 < *((_BYTE *)&v38[1] + v33 + 2) )
            *((_BYTE *)&v38[1] + v33 + 2) = v34;
          v53 = *((uint8_t *)&v38[1] + 63 * (char)v40[v30] + 2);
          v47 = 4 * v53;
          while ( v47 < 40 )
          {
            v35 = 63 * (char)v40[v30];
            ++v53;
            v36 = *(_DWORD *)&v39[v31 + 1];
            v37 = v47 + v35;
            v47 += 4;
            *(_DWORD *)((char *)&v38[1] + v37 + 3) += v36;
          }
        }
      }
    }
    while ( v44 > 0 );
  }
  if ( v43 > 0 )
    sub_D9A7E((int)v38, (int)&v43, (int)v40, *(_WORD *)(dword_1AA204 + 58 * word_1AA24C + 6) <= 3);
}
#undef v38
#undef v39
#undef v40
#undef v41
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA1E4: using guessed type int dword_1AA1E4;
// 1AA1F0: using guessed type int dword_1AA1F0;
// 1AA204: using guessed type int dword_1AA204;
// 1AA20C: using guessed type int dword_1AA20C;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000DA485) --------------------------------------------------------
void sub_DA485()
{
  _BOOL1 v0; // al
  int v1; // ebx
  int v2; // esi
  int v3; // edi
  int16_t v4; // dx
  int v5; // ecx
  int v6; // ebx
  int v7; // edx
  int v8; // ecx
  int v9; // edi
  int v10; // eax
  _BYTE *v11; // ecx
  int16_t v12; // ax
  int16_t v13; // di
  int16_t v14; // bx
  int v15; // esi
  char v16; // dl
  int v17; // esi
  int v18; // edx
  int v19; // eax
  int v20; // edi
  int v21; // edx
  unsigned int v22; // eax
  int v23; // eax
  int v24; // eax
  char v25; // cl
  int v26; // edx
  int v27; // eax
  int v28; // edx
  int16_t v29; // cx
  int16_t v30; // dx
  int v31; // ecx
  int16_t v32; // ax
  _WORD v33[500]; // [esp+0h] [ebp-596h] BYREF
  _BYTE v34[360]; // [esp+3E8h] [ebp-1AEh]
  _BYTE v35[72]; // [esp+550h] [ebp-46h] BYREF
  _BYTE v36[16]; // [esp+598h] [ebp+2h] BYREF
  _BYTE v37[16]; // [esp+5A8h] [ebp+12h] BYREF
  int v38; // [esp+5B8h] [ebp+22h]
  int v39; // [esp+5BCh] [ebp+26h]
  int v40; // [esp+5C0h] [ebp+2Ah]
  int16_t v41[2]; // [esp+5C4h] [ebp+2Eh] BYREF
  unsigned int v42; // [esp+5C8h] [ebp+32h]
  int16_t v43[2]; // [esp+5CCh] [ebp+36h] BYREF
  unsigned int v44; // [esp+5D0h] [ebp+3Ah]
  int v45; // [esp+5D4h] [ebp+3Eh]
  int v46; // [esp+5D8h] [ebp+42h]
  unsigned int v47; // [esp+5DCh] [ebp+46h]
  unsigned int v48; // [esp+5E0h] [ebp+4Ah]
  int v49; // [esp+5E4h] [ebp+4Eh]
  int v50; // [esp+5E8h] [ebp+52h]
  int v51; // [esp+5ECh] [ebp+56h]
  int16_t v52; // [esp+5F0h] [ebp+5Ah] BYREF
  int16_t v53; // [esp+5F4h] [ebp+5Eh] BYREF
  int16_t v54; // [esp+5F8h] [ebp+62h] BYREF
  int16_t v55; // [esp+5FCh] [ebp+66h] BYREF
  int16_t v56; // [esp+600h] [ebp+6Ah]
  int16_t v57; // [esp+604h] [ebp+6Eh] BYREF
  int v58; // [esp+608h] [ebp+72h]
  int v59; // [esp+60Ch] [ebp+76h]
  char v60; // [esp+610h] [ebp+7Ah]
  _BOOL1 v61; // [esp+614h] [ebp+7Eh]

  v0 = sub_234E5() && !*(_BYTE *)(dword_1AA248 + 2233);
  v56 = 0;
  v1 = 72;
  v61 = v0;
  v2 = 0;
  v3 = 0;
  memset(v35, -1, sizeof(v35));
  v4 = numStars_19999A;
  while ( v4 > 0 )
  {
    v1 = dword_1AA240 + 10 * --v4;
    if ( !*(_BYTE *)(v1 + 9) )
    {
      v1 = (int)stars_19306C[v4].isStagepoint >> word_1AA24C;
      if ( (v1 & 1) != 0 )
      {
        v5 = 5 * v56;
        v35[v4] = v56;
        v6 = dword_1AA1E0;
        *(_DWORD *)&v34[v5 + 1] = 0;
        v34[v5] = v4;
        v1 = 32 * v4 + v6;
        ++v56;
        v3 += *(_DWORD *)(v1 + 4 * word_1AA24C);
      }
    }
  }
  v7 = 32 * *(char *)(dword_1AA248 + 1438) + dword_1AA1E0;
  v8 = word_1AA24C;
  v9 = ((int16_t)sub_D1006(word_1AA24C) + 1) * v3;
  v10 = 129 * numShips_199994;
  *(_DWORD *)(v7 + 4 * v8) += v9;
  v11 = (_BYTE *)(v10 + ((uint8_t*)ships_197F9C));
  while ( (unsigned int)v11 > ((uint8_t*)ships_197F9C) )
  {
    v12 = (char)*(v11 - 30);
    v11 -= 129;
    if ( v12 == word_1AA24C
      && (char)v11[100] <= 2
      && !v11[17]
      && v11[127] != 1
      && v11[127] != 2
      && v11[127] != 4
      && v11[127] != 5
      && v11[127] != 6
      && v11[127] != 7 )
    {
      if ( sub_FF6BE((int)v11) )
      {
        v1 = 129;
        v7 = (int)(v11 - ((uint8_t*)ships_197F9C)) / 129;
        v10 = (int16_t)v2++;
        v33[v10] = v7;
      }
      else
      {
        v10 = sub_1003F2((int)v11, v7);
        v1 = (int16_t)v10;
        v9 = (char)v35[(int16_t)v10];
        if ( v9 != -1 )
        {
          v51 = 129;
          v7 = (int16_t)v10;
          v9 *= 5;
          v10 = sub_D7D53((int)(v11 - ((uint8_t*)ships_197F9C)) / 129, v10);   /* wave 182: result was dropped */
          v10 = (int16_t)v10;
          *(_DWORD *)&v34[v9 + 1] += (int16_t)v10;
        }
      }
    }
  }
  if ( !v56 )
    goto LABEL_67;
  if ( v56 == 1 )
  {
    LOWORD(v10) = v34[0];
    v41[1] = -1;
    v13 = v2;
    v58 = v10;
    while ( v13 > 0 )
    {
      v14 = v33[--v13];
      v15 = 129 * v14;
      v16 = GetBit_1276F0(v15 + ((uint8_t*)ships_197F9C) + 23, 0xBu);
      v17 = ((uint8_t*)ships_197F9C) + v15;
      v41[0] = v14;
      if ( *(int16_t *)(v17 + 101) >= 72 )
        sub_D7923(v41, (int16_t)v58, &v52, &v55);
      else
        sub_D3576(word_1AA24C, *(_WORD *)(v17 + 101), v58, &v52, v16);
      if ( v52 != -1 )
      {
        *(_BYTE *)(v17 + 127) = 3;
        CalcFleetTravel_FF799(v41, v52, v36);
        if ( v36[4] <= 1u || !v61 )
          SetShipsDestination_FFD08(v41, v52, v36);
      }
    }
    goto LABEL_67;
  }
  v18 = (int16_t)v2;
  ShuffleWordArray_FE9F5((int)v33, v2);
LABEL_37:
  if ( (int16_t)v2 <= 0 || v56 <= 0 )
LABEL_67:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDA478 je epilog funkce */
  v46 = -1;
  v42 = -1;
  v47 = 1;
  v49 = -1;
  v45 = -1;
  if ( v61 )
    v19 = 2;
  else
    v19 = 255;
  v50 = v19;
  ServiceAudioTick_FE8BE(v19, v18, v1, (int16_t *)v9);
  v43[1] = -1;
  v40 = v56;
  v20 = 5 * v56;
  while ( 1 )
  {
    if ( v40 <= 0 )
    {
      v9 = v2;
      v39 = (uint8_t)v34[5 * v46];
      while ( 1 )
      {
        while ( 1 )
        {
          while ( 1 )
          {
            if ( (int16_t)v9 <= 0 )
            {
              if ( v49 == -1 )
              {
                --v56;
                v18 = v46;
                v35[v46] = v35[v56];
              }
              else
              {
                v9 = v49;
                v43[0] = v33[v49];
                v29 = v45;
                ships_197F9C[v43[0]].mission = 3;
                CalcFleetTravel_FF799(v43, v29, v37);
                v30 = v29;
                v31 = 5 * v46;
                v1 = (int)v37;
                SetShipsDestination_FFD08(v43, v30, v37);
                v18 = (int16_t)v39;
                v32 = sub_D7D53(v43[0], v39);   /* wave 182: result was dropped */
                --v2;
                *(_DWORD *)&v34[v31 + 1] += v32;
                v33[v9] = v33[(int16_t)v2];
              }
              goto LABEL_37;
            }
            v24 = (int16_t)--v9;
            v38 = (int16_t)v9;
            LOWORD(v24) = v33[(int16_t)v9];
            v1 = 129 * (int16_t)v24;
            v59 = v24;
            v25 = GetBit_1276F0(v1 + ((uint8_t*)ships_197F9C) + 23, 0xBu);
            v26 = *(int16_t *)(v1 + ((uint8_t*)ships_197F9C) + 101);
            if ( v26 != v39 )
              break;
            v50 = 0;
            v45 = v26;
            v49 = v38;
          }
          if ( *(int16_t *)(v1 + ((uint8_t*)ships_197F9C) + 101) >= 72 )
            break;
          v1 = (int16_t)v39;
          v27 = sub_D3576(word_1AA24C, v26, v39, &v57, v25);
          if ( (int16_t)v27 < v50 )
          {
            v49 = v38;
            v28 = v57;
            goto LABEL_62;
          }
        }
        v1 = (int)&v54;
        v43[0] = v59;
        sub_D7923(v43, (int16_t)v39, &v54, &v53);
        v27 = v53;
        if ( v53 < v50 )
        {
          v49 = v38;
          v28 = v54;
LABEL_62:
          v50 = v27;
          v45 = v28;
        }
      }
    }
    /* wave 184: IDA read v34 (ebp-1AEh = v33 + 1000) through v33; MSVC need not place them together */
    v21 = v34[v20 - 5];
    v48 = *(_DWORD *)&v34[v20 - 4];
    --v40;
    v60 = 0;
    v22 = *(_DWORD *)(dword_1AA1E0 + 32 * v21 + 4 * word_1AA24C);
    v20 -= 5;
    v44 = v22;
    if ( v46 == -1 )
      goto LABEL_50;
    v1 = v42;
    v23 = sub_FEB70(v48, v22, v42, v47);
    if ( v23 >= 0 )
      break;
    if ( v23 == -1 )
      goto LABEL_50;
LABEL_51:
    if ( v60 )
    {
      v46 = v40;
      v42 = v48;
      v47 = v44;
    }
  }
  if ( v23 > 0 || v47 >= v44 )
    goto LABEL_51;
LABEL_50:
  v60 = 1;
  goto LABEL_51;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA1E0: using guessed type int dword_1AA1E0;
// 1AA240: using guessed type int dword_1AA240;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000DA99C) --------------------------------------------------------
void sub_DA99C(int a1)
{
  int v1; // ebx
  int v2; // edx
  int v3; // eax
  uint8_t* v4; // esi
  int v5; // ecx
  char *v6; // eax
  int v7; // eax
  int v8; // esi
  int v9; // eax
  char v10; // cl
  char v11; // ch
  int v12; // esi
  int v13; // esi
  int v14; // edi
  int v15; // eax
  int16_t *v16; // edi
  int v17; // esi
  _WORD v18[500]; // [esp+0h] [ebp-4EAh]
  _BYTE v19[72]; // [esp+3E8h] [ebp-102h] BYREF
  _BYTE v20[72]; // [esp+430h] [ebp-BAh] BYREF
  char v21[72]; // [esp+478h] [ebp-72h] BYREF
  _BYTE v22[16]; // [esp+4C0h] [ebp-2Ah] BYREF
  _BYTE v23[16]; // [esp+4D0h] [ebp-1Ah] BYREF
  _BYTE v24[16]; // [esp+4E0h] [ebp-Ah] BYREF
  _BYTE v25[16]; // [esp+4F0h] [ebp+6h] BYREF
  _BYTE v26[16]; // [esp+500h] [ebp+16h] BYREF
  char v27[16]; // [esp+510h] [ebp+26h] BYREF - the 16-byte record of CalcFleetTravel_FF799 (v28, v29 = its bytes 4, 5)
#define v28 (*(uint8_t *)(v27 + 4))
#define v29 (*(char *)(v27 + 5))
  int v30; // [esp+520h] [ebp+36h]
  int16_t v31[2]; // [esp+524h] [ebp+3Ah] BYREF
  int v32; // [esp+528h] [ebp+3Eh]
  int v33; // [esp+52Ch] [ebp+42h]
  int v34; // [esp+530h] [ebp+46h]
  int v35; // [esp+534h] [ebp+4Ah]
  int v36; // [esp+538h] [ebp+4Eh]
  int16_t v37; // [esp+53Ch] [ebp+52h] BYREF
  int v38; // [esp+540h] [ebp+56h]
  int v39; // [esp+544h] [ebp+5Ah]
  int v40; // [esp+548h] [ebp+5Eh] BYREF
  int16_t v41; // [esp+54Ch] [ebp+62h] BYREF
  int v42; // [esp+550h] [ebp+66h] BYREF
  int v43; // [esp+554h] [ebp+6Ah] BYREF
  int v44; // [esp+558h] [ebp+6Eh]
  int v45; // [esp+55Ch] [ebp+72h]
  char v46; // [esp+560h] [ebp+76h]
  char v47; // [esp+564h] [ebp+7Ah]
  char v48; // [esp+568h] [ebp+7Eh]

  memset(v19, 0, sizeof(v19));
  memset(v20, 0, sizeof(v20));
  v1 = 72;
  v2 = -1;
  memset(v21, -1, sizeof(v21));
  v3 = 129 * numShips_199994;
  v44 = 0;
  v4 = v3 + ((uint8_t*)ships_197F9C);
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        do
        {
          if ( v4 <= ((uint8_t*)ships_197F9C) )
          {
            while ( 1 )
            {
              do
              {
                if ( (int16_t)v44 <= 0 )
                  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDA478 je epilog funkce */
                v31[0] = v18[(int16_t)--v44];
                v15 = 129 * v31[0];
                v16 = (int16_t *)*(int16_t *)(((uint8_t*)ships_197F9C) + v15 + 101);
                ServiceAudioTick_FE8BE(v15, v2, v1, v16);
                v31[1] = -1;
              }
              while ( (int)v16 >= 72 );
              v46 = 1;
              v7 = v21[(_DWORD)v16];
              LOWORD(v2) = v21[(_DWORD)v16];
              if ( v7 == -1 )
                goto LABEL_41;
              v1 = (int)&v41;
              v17 = v21[(_DWORD)v16];
              v7 = sub_D7923(v31, v17, &v41, &v37);
              v2 = v41;
              if ( v41 == -1 )
                goto LABEL_41;
              v7 = v37;
              if ( (uint8_t)v20[v17] - 1 <= v37 )
                break;
              v1 = (uint8_t)v19[v17] - 1;
              if ( v1 == v37 )
              {
                CalcFleetTravel_FF799(v31, v41, v24);
                v2 = v41;
                v1 = (int)v24;
LABEL_39:
                v7 = SetShipsDestination_FFD08(v31, v2, (_BYTE *)v1);
              }
              v46 = 0;
LABEL_41:
              if ( v46 )
              {
                v45 = -1;
                v38 = 0x7FFF;
                LOWORD(v7) = numStars_19999A;
                v47 = 0;
                v39 = v7;
                while ( (int16_t)v39 > 0 )
                {
                  if ( v19[(int16_t)--v39] || v20[(int16_t)v39] )
                  {
                    if ( (uint8_t)v19[(int16_t)v39] >= 0xBu
                      || v19[(_DWORD)v16] < 2u
                      || (v1 = (uint8_t)v19[(int16_t)v39],
                          v2 = dword_1AA240,
                          !*(_BYTE *)(v1 + dword_1AA240 + 10 * (int16_t)v39 - 1)) )
                    {
                      if ( (uint8_t)v20[(int16_t)v39] >= 0xBu
                        || v20[(_DWORD)v16] < 2u
                        || (v1 = (uint8_t)v20[(int16_t)v39],
                            v2 = dword_1AA240,
                            !*(_BYTE *)(v1 + dword_1AA240 + 10 * (int16_t)v39 - 1)) )
                      {
                        v8 = (int16_t)v39;
                        v1 = (int)&v43;
                        v2 = (int16_t)v39;
                        sub_D7923(v31, (int16_t)v39, &v43, (int16_t *)&v40);
                        if ( (int16_t)v43 != -1 )
                        {
                          v9 = v40;
                          v34 = (uint8_t)v20[v8];
                          v10 = 0;
                          v11 = 0;
                          v1 = v34 - 1;
                          v2 = (int16_t)v40;
                          if ( (int16_t)v40 < v34 - 1 || (v1 = (uint8_t)v19[v8] - 1, (int16_t)v40 < v1) )
                          {
                            LOWORD(v9) = (uint8_t)v19[v8];
                            v10 = 1;
                            --v9;
                          }
                          else if ( (int16_t)v40 > v1 && !v20[v8]
                                 || (int16_t)v40 >= 10
                                 || (v1 = 10 * (int16_t)v39 + dword_1AA240,
                                     v2 = (int16_t)v40,
                                     *(_BYTE *)((int16_t)v40 + v1)) )
                          {
                            v11 = 1;
                          }
                          if ( !v11 && (int16_t)v9 < (int16_t)v38 )
                          {
                            v2 = v43;
                            v38 = v9;
                            v47 = v10;
                            v45 = v43;
                          }
                        }
                      }
                    }
                  }
                }
                v12 = (int16_t)v45;
                if ( (int16_t)v45 == -1 )
                {
                  v2 = *(char *)(dword_1AA248 + 1438);
                  v1 = dword_1AA240;
                  v48 = 0;
                  if ( !*(_BYTE *)(dword_1AA240 + 10 * v2 + 9) )
                  {
                    v1 = 113 * v2;
                    if ( (((int)stars_19306C[v2].blockaded >> word_1AA24C) & 1) == 0
                      && v16 != (int16_t *)v2 )
                    {
                      v1 = (int)v23;
                      CalcFleetTravel_FF799(v31, v2, v23);
                      if ( v23[5] )
                      {
                        v1 = (int)v23;
                        v2 = *(char *)(dword_1AA248 + 1438);
                        v48 = 1;
                        SetShipsDestination_FFD08(v31, v2, v23);
                      }
                    }
                  }
                  if ( !v48 && *(_BYTE *)(10 * (_DWORD)v16 + dword_1AA240 + 1) )
                  {
                    v13 = numStars_19999A;
                    v30 = 10 * numStars_19999A;
                    v32 = 113 * numStars_19999A;
                    v35 = 0x7FFF;
                    v14 = -1;
                    v33 = 49 * numStars_19999A;
                    while ( v13 > 0 )
                    {
                      v30 -= 10;
                      v32 -= 113;
                      v33 -= 49;
                      --v13;
                      if ( !*(_BYTE *)(v30 + dword_1AA240 + 9)
                        && (((int)*(uint8_t *)(v32 + ((uint8_t*)stars_19306C) + 56) >> word_1AA24C) & 1) != 0 )
                      {
                        v1 = (int)v27;
                        v2 = (int16_t)v13;
                        CalcFleetTravel_FF799(v31, v13, v27);
                        if ( v29 )
                        {
                          v2 = 6 * word_1AA24C;
                          if ( *(_BYTE *)(v2 + v33 + dword_1AA1F8 + 6) )
                            v28 -= 24;
                          if ( v28 < v35 )
                          {
                            v35 = v28;
                            v14 = v13;
                          }
                        }
                      }
                    }
                    if ( v14 != -1 )
                    {
                      v12 = (int16_t)v14;
                      CalcFleetTravel_FF799(v31, v14, v22);
                      v1 = (int)v22;
                      goto LABEL_83;
                    }
                  }
                }
                else if ( !v47 )
                {
                  CalcFleetTravel_FF799(v31, v45, v26);
                  v1 = (int)v26;
LABEL_83:
                  v2 = v12;
                  SetShipsDestination_FFD08(v31, v12, (_BYTE *)v1);
                }
              }
            }
            CalcFleetTravel_FF799(v31, v41, v25);
            v2 = v41;
            v1 = (int)v25;
            goto LABEL_39;
          }
          LOWORD(v3) = *(char *)(v4 - 30);
          v4 -= 129;
        }
        while ( (_WORD)v3 != word_1AA24C || *(char *)(v4 + 100) > 2 );
        LOBYTE(v3) = *(_BYTE *)(v4 + 17);
        if ( !(_BYTE)v3 )
          break;
        if ( (_BYTE)v3 == 2 )
        {
          if ( *(int16_t *)(v4 + 101) < 72 )
          {
            v1 = *(int16_t *)(v4 + 101);
            ServiceAudioTick_FE8BE(v3, v2, v1, (int16_t *)a1);
            if ( difficulty_199CB0 )
            {
              v2 = ((uint8_t*)stars_19306C);
              v3 = (int)stars_19306C[v1].hasColony >> word_1AA24C;
              if ( (v3 & 1) != 0 )
              {
                if ( (uint8_t)difficulty_199CB0 >= 2u
                  || (HIWORD(v3) = HIWORD(dword_1AA248), *(_BYTE *)(dword_1AA248 + 40) == 1) )
                {
                  v2 = (int)(v4 - ((uint8_t*)ships_197F9C)) % 129;
                  v1 *= 113;
                  v36 = v1;
                  v5 = 10;
                  v42 = (int)(v4 - ((uint8_t*)ships_197F9C)) / 129;
                  do
                  {
                    v3 = *(int16_t *)(v5 + v36 + ((uint8_t*)stars_19306C) + 72);
                    v5 -= 2;
                    if ( v3 != -1 )
                    {
                      v3 *= 17;
                      v2 = *(int16_t *)((uint8_t*)planets_1930D4 + v3);
                      if ( v2 != -1 )
                      {
                        HIWORD(v1) = HIWORD(colonies_192B18);
                        v3 = (uint8_t*)colonies_192B18 + 361 * v2;
                        LOWORD(v1) = *(char *)v3;
                        if ( (_WORD)v1 == word_1AA24C && !*(_BYTE *)(v3 + 6) )
                        {
                          v1 = 7 * v2;
                          a1 = 7 * v2 + dword_1AA1EC;
                          if ( *(_BYTE *)(a1 + 5)
                            || (v34 = *(int16_t *)(v3 + 304), v3 = 2 * *(uint8_t *)(a1 + 6), v3 > v34) )
                          {
                            v1 = 1;
                            v6 = (char *)((uint8_t*)colonies_192B18 + 361 * v2);
                            v2 = (int)&v42;
                            v3 = sub_ED6B7(v6, (int16_t *)&v42, 1);
                            if ( v3 == 1 )
                              break;
                          }
                        }
                      }
                    }
                  }
                  while ( v5 > 0 );
                }
              }
            }
          }
          if ( *(_BYTE *)(v4 + 100) != 5 )
          {
            v1 = 129;
            v2 = (int)(v4 - ((uint8_t*)ships_197F9C)) / 129;
            v3 = (int16_t)v44++;
            v18[v3] = v2;
          }
        }
      }
      if ( *(_BYTE *)(v4 + 127) != 1 )
        break;
      if ( *(int16_t *)(v4 + 101) < 72 )
      {
        v19[*(int16_t *)(v4 + 101)] = 1;
        goto LABEL_25;
      }
      v3 = (int16_t)sub_1003F2(v4, v2);
      if ( v19[(int16_t)v3] )
      {
        v1 = (uint8_t)v19[(int16_t)v3];
        v2 = *(uint8_t *)(v4 + 109) + 1;
        if ( v2 >= v1 )
          continue;
      }
      LOBYTE(v2) = *(_BYTE *)(v4 + 109) + 1;
      v19[(int16_t)v3] = v2;
    }
    if ( *(_BYTE *)(v4 + 127) == 6 )
    {
      if ( *(int16_t *)(v4 + 101) >= 72 )
      {
        v3 = (int16_t)sub_1003F2(v4, v2);
        if ( !v20[(int16_t)v3]
          || (v1 = (uint8_t)v20[(int16_t)v3], v2 = *(uint8_t *)(v4 + 109) + 1, v2 < v1) )
        {
          LOBYTE(v2) = *(_BYTE *)(v4 + 109) + 1;
          v20[(int16_t)v3] = v2;
        }
      }
      else
      {
        v20[*(int16_t *)(v4 + 101)] = 1;
LABEL_25:
        v3 = *(int16_t *)(v4 + 101);
        LOBYTE(v2) = *(_BYTE *)(v4 + 101);
        v21[v3] = v2;
      }
    }
  }
}
#undef v28
#undef v29
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1EC: using guessed type int dword_1AA1EC;
// 1AA1F8: using guessed type int dword_1AA1F8;
// 1AA240: using guessed type int dword_1AA240;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000DAFD4) --------------------------------------------------------
void sub_DAFD4()
{
  int v0; // edi
  int v1; // esi
  int v2; // ebx
  int v3; // edx
  int v4; // eax
  uint8_t v5; // cl
  int v6; // esi
  int v7; // eax
  int v8; // ebx
  int v9; // edx
  int v10; // eax
  int16_t v11; // ax
  int16_t v12; // cx
  /* wave 182: var_4B8 (1000 B) is followed directly by var_D0 (72 B). Ships
     with an order (pos 1000+s) or in flight (500 + pos 500+s) set byte
     1000+s of the first table - that is var_D0[s], the "star taken" flag. */
  _BYTE blkDAFD4[1072];
#define v13 ((_WORD *)blkDAFD4)
#define v14 (blkDAFD4 + 1000)
  _DWORD v15[10]; // [esp+430h] [ebp-6h] BYREF - 10 dwords filled by sub_D7C04 (was v15 + v16[34])
  _DWORD v17[10]; // [esp+458h] [ebp+22h] BYREF
  _BYTE v18[16]; // [esp+480h] [ebp+4Ah] BYREF
  int16_t v19[2]; // [esp+490h] [ebp+5Ah] BYREF
  int v20; // [esp+494h] [ebp+5Eh]
  unsigned int v21; // [esp+498h] [ebp+62h]
  int v22; // [esp+49Ch] [ebp+66h]
  int v23; // [esp+4A0h] [ebp+6Ah]
  int v24; // [esp+4A4h] [ebp+6Eh]
  int v25; // [esp+4A8h] [ebp+72h]
  int v26; // [esp+4ACh] [ebp+76h]
  int v27; // [esp+4B0h] [ebp+7Ah]
  int v28; // [esp+4B4h] [ebp+7Eh]

  memset(v14, 0, 72);
  v0 = 0;
  v1 = numShips_199994;
  v2 = 0;
  v3 = 129 * numShips_199994;
  while ( v1 > 0 )
  {
    v3 -= 129;
    v4 = v3 + ((uint8_t*)ships_197F9C);
    --v1;
    if ( *(char *)(v3 + ((uint8_t*)ships_197F9C) + 99) == word_1AA24C )
    {
      v5 = *(_BYTE *)(v4 + 100);
      if ( v5 )
      {
        if ( v5 <= 1u )
        {
          *((_BYTE *)&v13[250] + *(int16_t *)(v4 + 101)) = 1;
        }
        else if ( v5 == 2 )
        {
          *((_BYTE *)v13 + *(int16_t *)(v4 + 101)) = 1;
        }
      }
      else
      {
        if ( (!*(_BYTE *)(v4 + 127) || *(_BYTE *)(v4 + 127) == 3) && !*(_BYTE *)(v3 + ((uint8_t*)ships_197F9C) + 17) )
        {
          v2 += 2;
          ++v0;
          v13[v2 / 2 - 1] = v1;   /* wave 182: 0xDB058 [ebx+ebp-438h] = var_4B8 word list (overlaps the byte table like in the original) */
        }
        v14[*(int16_t *)(v3 + ((uint8_t*)ships_197F9C) + 101)] = 1;
      }
    }
  }
  v6 = numStars_19999A;
  v24 = 113 * numStars_19999A;
  v23 = 8 * numStars_19999A;
  v21 = 2 * v0;
  while ( v6 > 0 )
  {
    v7 = *(uint8_t *)(--v6 + dword_1AA200);
    v24 -= 113;
    v23 -= 8;
    if ( ((v7 >> word_1AA24C) & 1) != 0
      && (((int)*(uint8_t *)(v24 + ((uint8_t*)stars_19306C) + 51) >> word_1AA24C) & 1) == 0
      && !v14[v6]
      && (difficulty_199CB0 || !*(_BYTE *)(v24 + ((uint8_t*)stars_19306C) + 56)) )
    {
      v28 = -1;
      v25 = -1;
      v27 = 255;
      sub_D7C04(v6, v15, v17);
      if ( !v0 )
        break;
      v22 = v0;
      v26 = v23;
      v8 = 2 * v0;
      while ( v22 > 0 )
      {
        v20 = (int16_t)v13[v8 / 2 - 1];   /* wave 182: 0xDB149 */
        --v22;
        v8 -= 2;
        if ( (uint8_t)GetBit_1276F0(((uint8_t*)ships_197F9C) + 129 * v20 + 23, 0xBu)
          || (((int)*(uint8_t *)(v6 + dword_1AA214) >> word_1AA24C) & 1) != 0 )
        {
          v9 = dword_1AA1E8 + 576 * ships_197F9C[v20].star + v26;
          v10 = *(uint8_t *)(v9 + word_1AA24C);
          if ( v10 < v27 && *(uint8_t *)(v9 + word_1AA24C) < 0xAu && !v17[v10] )
          {
            v27 = *(uint8_t *)(v9 + word_1AA24C);
            v25 = v6;
            v28 = v22;
          }
        }
      }
      if ( v28 != -1 )
      {
        v11 = v13[v28];
        v21 -= 2;
        v19[0] = v11;
        v12 = v25;
        v13[v28] = v13[v21 / 2];
        v19[1] = -1;
        CalcFleetTravel_FF799(v19, v12, v18);
        ships_197F9C[v19[0]].mission = 7;
        --v0;
        SetShipsDestination_FFD08(v19, v12, v18);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDA478 je epilog funkce */
}
#undef v13
#undef v14
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1E8: using guessed type int dword_1AA1E8;
// 1AA200: using guessed type int dword_1AA200;
// 1AA214: using guessed type int dword_1AA214;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000DB257) --------------------------------------------------------
void sub_DB257()
{
  int v0; // edx
  int16_t *v1; // edx
  int v2; // ebx
  int v3; // ecx
  int16_t v4; // di
  int v5; // esi
  int i; // eax
  int v7; // ebx
  int v8; // edx
  int16_t v9[502]; // [esp+0h] [ebp-3FCh] BYREF
  _BYTE v10[16]; // [esp+3ECh] [ebp-10h] BYREF
  _DWORD savedregs[6]; // [esp+3FCh] [ebp+0h] BYREF

  if ( *(int16_t *)(dword_1AA248 + 1991) != -1 && (uint16_t)sub_D1006(word_1AA24C) )
    *(_WORD *)(dword_1AA248 + 1991) = -1;
  v0 = *(int16_t *)(dword_1AA248 + 1991);
  if ( v0 != -1 )
  {
    v1 = (int16_t *)((uint8_t*)planets_1930D4 + 17 * v0);
    v2 = *v1;
    if ( v2 != -1 && (int8_t)colonies_192B18[v2].owner == *(char *)(dword_1AA248 + 1994) )
    {
      v3 = (int8_t)players_197F98[word_1AA24C].unknown1420[18];
      if ( *(int16_t *)(146 * word_1AA24C + dword_1AA1C8 + 2 * v3) != -1 )
      {
        v4 = *((uint8_t *)v1 + 2);
        v5 = sub_D93F8(word_1AA24C, (int8_t)players_197F98[word_1AA24C].unknown1420[18], v9);
        CalcFleetTravel_FF799(v9, v4, v10);
        if ( v10[5] )
        {
          for ( i = 2 * v5; i > 0; i -= 2 )
          {
            v7 = 129 * v9[(i - 2) / 2]   /* wave 181: [ebp-3FEh + i] */;
            *(_BYTE *)(((uint8_t*)ships_197F9C) + v7 + 127) = 6;
          }
          SetShipsDestination_FFD08(v9, v4, v10);
          *(_WORD *)(dword_1AA1C8 + 146 * word_1AA24C + 2 * v3) = -1;
        }
      }
    }
    v8 = *(char *)(dword_1AA248 + 1994);
    if ( *(_DWORD *)(320 * word_1AA24C
                   + dword_1AA1F0
                   + 2560 * planets_1930D4[*(int16_t *)(dword_1AA248 + 1991)].star
                   + 40 * v8
                   + 4) )
      DeclareWar_51078(word_1AA24C, v8);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDA47F je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 1AA1C8: using guessed type int dword_1AA1C8;
// 1AA1F0: using guessed type int dword_1AA1F0;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000DB3E5) --------------------------------------------------------
void sub_DB3E5(int a1)
{
  int v1; // edx
  int v2; // eax
  int v3; // ebx
  int v4; // edx
  int i; // esi
  int v6; // [esp+4h] [ebp-8h]
  int v7; // [esp+8h] [ebp-4h]

  v1 = 3753 * a1;
  v2 = numPlayers_199998;
  v7 = v1;
  while ( v2 > 0 )
  {
    --v2;
    if ( *(_BYTE *)(v7 + (uint8_t*)players_197F98 + v2 + 2062) )
    {
      v6 = numStars_19999A;
      v3 = 113 * numStars_19999A;
      v4 = 10 * numStars_19999A;
      while ( v3 > 0 )
      {
        v4 -= 10;
        --v6;
        v3 -= 113;
        if ( !*(_BYTE *)(v4 + dword_1AA240) && (((int)*(uint8_t *)(((uint8_t*)stars_19306C) + v3 + 56) >> v2) & 1) != 0 )
        {
          for ( i = 10; i > 0; *(_BYTE *)(v4 + dword_1AA240 + i) = 1 )
            --i;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDB3DF je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA240: using guessed type int dword_1AA240;


//----- (000DB47E) --------------------------------------------------------
void sub_DB47E(int a1, int a2, int16_t *a3)
{
  int16_t v3; // dx
  int v4; // ebx
  int v5; // edx
  unsigned int v6; // eax
  int v7; // eax
  int v8; // eax
  int64_t v9; // rax
  int64_t v10; // rax
  int64_t v11; // rax
  int64_t v12; // rax
  int64_t v13; // rax
  int64_t v14; // rax
  _BYTE v15[2160]; // [esp+0h] [ebp-B88h] BYREF
  _BYTE v16[720]; // [esp+870h] [ebp-318h] BYREF
  _BYTE v17[72]; // [esp+B40h] [ebp-48h] BYREF

  v3 = a1;
  ServiceAudioTick_FE8BE(a1, a1, a2, a3);
  word_1AA24C = v3;
  dword_1AA248 = 3753 * v3 + (uint8_t*)players_197F98;
  dword_1AA244 = (int)v15;
  sub_D76B8((int)v15, &word_1AA24E);
  qsort(dword_1AA244, word_1AA24E, 6, sub_D7662);   /* vlna 84: komparator z asm */
  dword_1AA240 = (int)v16;
  memset(v16, 0, sizeof(v16));
  v4 = 72;
  sub_DB3E5(v3);
  dword_1AA23C = (int)v17;
  memset(v17, 0, sizeof(v17));
  v5 = ((uint8_t*)ships_197F9C);
  v6 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  while ( v6 > ((uint8_t*)ships_197F9C) )
  {
    v6 -= 129;
    if ( *(char *)(v6 + 99) >= 8 && !*(_BYTE *)(v6 + 100) )
    {
      v5 = dword_1AA23C;
      LOBYTE(v4) = *(_BYTE *)(v6 + 99);
      *(_BYTE *)(dword_1AA23C + *(int16_t *)(v6 + 101)) = v4;
    }
  }
  ServiceAudioTick_FE8BE(v6, v5, v4, a3);
  sub_D7764(dword_1AA244, &word_1AA24E);
  ServiceAudioTick_FE8BE(0, (int)&word_1AA24E, v4, a3);
  sub_DB257();
  ServiceAudioTick_FE8BE(0, (int)&word_1AA24E, v4, a3);
  v9 = sub_D97EE(6, 2);
  ServiceAudioTick_FE8BE(0, SHIDWORD(v9), v4, a3);
  sub_D9F85(a3);
  ServiceAudioTick_FE8BE(0, SHIDWORD(v9), v4, a3);
  v10 = sub_D97EE(1, 2);
  ServiceAudioTick_FE8BE(0, SHIDWORD(v10), v4, a3);
  LOBYTE(v10) = sub_D896F(dword_1AA244, &word_1AA24E);
  ServiceAudioTick_FE8BE(0, 2, v4, a3);
  v11 = sub_D97EE(2, 2);
  ServiceAudioTick_FE8BE(v11, SHIDWORD(v11), v4, a3);
  v12 = sub_D97EE(6, 0);
  ServiceAudioTick_FE8BE(v12, SHIDWORD(v12), v4, a3);
  v13 = sub_D97EE(1, 0);
  ServiceAudioTick_FE8BE(v13, SHIDWORD(v13), v4, a3);
  v14 = sub_D97EE(2, 0);
  ServiceAudioTick_FE8BE(0, SHIDWORD(v14), v4, a3);
  sub_DA99C((int)a3);
  ServiceAudioTick_FE8BE(0, SHIDWORD(v14), v4, a3);
  sub_DA485();
  ServiceAudioTick_FE8BE(0, SHIDWORD(v14), v4, a3);
  if ( *(_WORD *)(dword_1AA204 + 58 * word_1AA24C + 24) == *(_WORD *)(dword_1AA204 + 58 * word_1AA24C + 10)
    || !difficulty_199CB0 )
  {
    sub_DAFD4();
  }
  dword_1AA244 = 0;
  dword_1AA240 = 0;
  dword_1AA23C = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD8D0B je epilog funkce */
}
// D97EE: using guessed type int64_t sub_D97EE(_DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA204: using guessed type int dword_1AA204;
// 1AA23C: using guessed type int dword_1AA23C;
// 1AA240: using guessed type int dword_1AA240;
// 1AA244: using guessed type int dword_1AA244;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;
// 1AA24E: using guessed type int16_t word_1AA24E;


//----- (000DB659) --------------------------------------------------------
/* wave 183: qsort comparator rewritten from asm DB659-DB6CD (12-byte records) */
int sub_DB659(const void *pa, const void *pb)
{
  const uint8_t *a = (const uint8_t *)pa, *b = (const uint8_t *)pb;
  int r = (a[2] - a[3]) - (b[2] - b[3]);
  if ( r )
    return r;
  r = a[1] / 8 - b[1] / 8;
  if ( r )
    return r;
  r = *(const int32_t *)(b + 8) - *(const int32_t *)(a + 8);
  if ( r )
    return r;
  r = *(const int32_t *)(b + 4) - *(const int32_t *)(a + 4);
  if ( r )
    return r;
  return a[1] - b[1];
}


//----- (000DB6D2) --------------------------------------------------------
int sub_DB6D2(int a1, int a2)
{
  int v2; // esi
  int v3; // edi
  int v4; // ebx
  int v5; // eax
  int v6; // edx
  unsigned int v7; // eax
  int v8; // esi
  int v9; // edx
  int v10; // ebx
  int v11; // edi
  int v12; // edx
  unsigned int v13; // ecx
  unsigned int v14; // ecx
  int16_t v15; // ax
  char v16; // al
  int i; // edx
  int v18; // ebx
  int v19; // ecx
  int v20; // edx
  _BYTE v22[896]; // [esp+4h] [ebp-390h] BYREF
  int v23; // [esp+384h] [ebp-10h]
  int v24; // [esp+388h] [ebp-Ch]
  int v25; // [esp+38Ch] [ebp-8h]
  int v26; // [esp+390h] [ebp-4h]

  v24 = ships_197F9C[a1].star;
  memset(v22, 0, 864);
  v2 = numPlayers_199998;
  v3 = 3753 * numPlayers_199998;
  v25 = -1;
  v4 = 4 * numPlayers_199998;
  while ( v4 > 0 )
  {
    v3 -= 3753;
    v5 = v3 + (uint8_t*)players_197F98;
    v4 -= 4;
    --v2;
    if ( !*(_BYTE *)(v3 + (uint8_t*)players_197F98 + 36) )
    {
      v6 = *(int16_t *)(v5 + 1514);
      v7 = ISqrt_134C92(*(_DWORD *)(v5 + 50));
      v23 = v6 + ISqrt_134C92(v7);
      *(_DWORD *)&v22[v4 + 864] = ((int)(*(int16_t *)((uint8_t*)players_197F98 + v3 + 1512)
                                       - (__CFSHL__((uint64_t)*(int16_t *)((uint8_t*)players_197F98 + v3 + 1512) >> 32, 2)
                                        + 4 * ((uint64_t)*(int16_t *)((uint8_t*)players_197F98 + v3 + 1512) >> 32))) >> 2)
                                + v23
                                + 4 * *(int16_t *)((uint8_t*)players_197F98 + v3 + 1548);
    }
  }
  v26 = numColonies_199996;
  v8 = 361 * numColonies_199996;
  while ( v8 > 0 )
  {
    v8 -= 361;
    v9 = *(char *)(v8 + (uint8_t*)colonies_192B18);
    --v26;
    if ( v9 != -1 )
    {
      v10 = planets_1930D4[*(int16_t *)(v8 + (uint8_t*)colonies_192B18 + 2)].star;
      if ( v10 != v24 && !*(_BYTE *)(v10 + a2) )
      {
        v11 = (uint8_t*)players_197F98 + 3753 * v9;
        v12 = 4 * v9;
        if ( *(_BYTE *)(v11 + 2233) )
        {
          v13 = *(_DWORD *)&v22[12 * v10 + 4];
          v22[12 * v10 + 2] = 1;
          if ( v13 < *(_DWORD *)&v22[v12 + 864] )
            *(_DWORD *)&v22[12 * v10 + 4] = *(_DWORD *)&v22[v12 + 864];
        }
        else
        {
          v14 = *(_DWORD *)&v22[12 * v10 + 8];
          v22[12 * v10 + 3] = 1;
          if ( v14 < *(_DWORD *)&v22[v12 + 864] )
            *(_DWORD *)&v22[12 * v10 + 8] = *(_DWORD *)&v22[v12 + 864];
        }
        v15 = v24;
        v22[12 * v10] = v10;
        v16 = CalcStarDistance_EBEB7(v15, v10);   /* wave 182: result was dropped */
        v22[12 * v10 + 1] = v16;
      }
    }
  }
  qsort(v22, numStars_19999A, 12, sub_DB659);   /* vlna 84: komparator z asm */
  for ( i = 0; i < numStars_19999A; ++i )
    ;
  v18 = 0;
  v19 = 0;
  v20 = 0;
  while ( v19 < numStars_19999A && v18 < 7 )
  {
    if ( v22[v20 + 1] && v22[v20 + 1] < (g_orion150 ? 20u : 15u) && Random_1247A0(++v18) == 1 )   /* 1.50 DB8AF: 14h */
      v25 = (uint8_t)v22[v20];
    v20 += 12;
    ++v19;
  }
  return v25;   /* wave 184: DB8D0 mov eax, [var_8] */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000DB8D8) --------------------------------------------------------
// bad sp value at call has been detected, the output may be wrong!
void sub_DB8D8()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int v3; // ecx
  int v4; // edx
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // edx
  char v9; // al
  int v10; // eax
  char v11; // al
  int16_t v12; // cx
  int16_t v13; // [esp-2h] [ebp-C0h] BYREF
  _BYTE v14[100]; // [esp+0h] [ebp-BEh] BYREF
  _BYTE v15[144]; // [esp+64h] [ebp-5Ah] BYREF   /* wave 183: grown to the stack slot (was [72]) */
  /* wave 182: v16..v17 are one 72-byte record in the frame (ebp-12h) */
  _BYTE blkDB8D8_v16[72];
#define v16 ((_BYTE *)(blkDB8D8_v16 + 0))
#define v17 (*(int16_t *)(blkDB8D8_v16 + 18))
  int v18 = 0; // [esp+F4h] [ebp+36h]
  int v19; // [esp+F8h] [ebp+3Ah]
  int v20; // [esp+FCh] [ebp+3Eh]
  int v21; // [esp+100h] [ebp+42h]
  int16_t v22; // [esp+104h] [ebp+46h]
  int v23 = 0; // [esp+108h] [ebp+4Ah]
  int v24; // [esp+10Ch] [ebp+4Eh]
  int v25; // [esp+110h] [ebp+52h]
  int v26; // [esp+114h] [ebp+56h]
  int16_t v27; // [esp+118h] [ebp+5Ah]
  _BYTE v28[16]; // [esp+11Ch] [ebp+5Eh] BYREF
  int16_t v29[2]; // [esp+12Ch] [ebp+6Eh] BYREF
  int v30; // [esp+130h] [ebp+72h]
  int v31; // [esp+134h] [ebp+76h]
  int v32; // [esp+138h] [ebp+7Ah]
  _BOOL1 v33; // [esp+13Ch] [ebp+7Eh]

  memset(v15, 0, sizeof(v15));
  memset(v16, 0, 72);
  v32 = numShips_199994;
  v30 = -1;
  v31 = 129 * numShips_199994;
  while ( v32 > 0 )
  {
    v31 -= 129;
    v0 = v31 + ((uint8_t*)ships_197F9C);
    --v32;
    if ( *(char *)(v31 + ((uint8_t*)ships_197F9C) + 99) >= 8 && *(_BYTE *)(v0 + 20) )
    {
      if ( *(_BYTE *)(v0 + 100) == 1 )
      {
        *((_BYTE *)&v17 + *(int16_t *)(v0 + 101) - 518) = 1;
      }
      else if ( !*(_BYTE *)(v0 + 100) )
      {
        v33 = 0;
        if ( *(_BYTE *)(v0 + 99) == 13 )
        {
          v33 = v15[*(int16_t *)(v0 + 101)] != 0;
          v1 = v31 + ((uint8_t*)ships_197F9C);
          v15[*(int16_t *)(v31 + ((uint8_t*)ships_197F9C) + 101)] = 1;
          v16[*(int16_t *)(v1 + 101)] = 1;
          if ( ++*(_WORD *)(v1 + 97) == 30 )
          {
            v2 = sub_DB6D2(v32, (int)v16);   /* DB9C6 mov edx, eax */
            *(_WORD *)(v31 + ((uint8_t*)ships_197F9C) + 97) = 0;
            if ( v2 != -1 && v30 == -1 )
            {
              v3 = numShips_199994;
              v30 = 0;
              v4 = 129 * numShips_199994;
              while ( v4 > 0 )
              {
                v4 -= 129;
                v5 = v4 + ((uint8_t*)ships_197F9C);
                --v3;
                if ( *(_BYTE *)(v4 + ((uint8_t*)ships_197F9C) + 99) == 13 && *(_BYTE *)(v5 + 20) && *(char *)(v5 + 100) < 5 )
                  ++v30;
              }
            }
            if ( v30 < 4 )
            {
              sub_57D14((int)v14, 1);
              v6 = 113 * *(int16_t *)(v31 + ((uint8_t*)ships_197F9C) + 101);
              v7 = sub_100010(13, v14, *(_WORD *)(((uint8_t*)stars_19306C) + v6 + 15), *(_WORD *)(((uint8_t*)stars_19306C) + v6 + 17));
              if ( v7 != -1 )
              {
                v8 = 129 * v7;
                v9 = *(_BYTE *)(v31 + ((uint8_t*)ships_197F9C) + 101);
                LOBYTE(v23) = 18;
                BYTE2(v23) = v9;
                AddTurnMessageAllPlayers_EF6BE(v23, v24, v25, v26, v27);
                *(_WORD *)(v8 + ((uint8_t*)ships_197F9C) + 97) = 0;
              }
              ++v30;
            }
          }
        }
        else
        {
          v33 = 1;
        }
        if ( v33 )
        {
          v10 = sub_DB6D2(v32, (int)v16);   /* DBAB9 mov ecx, eax */
          if ( v10 == -1 )
          {
            v11 = *(_BYTE *)(v31 + ((uint8_t*)ships_197F9C) + 101);
            LOBYTE(v18) = 19;
            BYTE2(v18) = v11;
            AddTurnMessageAllPlayers_EF6BE(v18, v19, v20, v21, v22);
            DestroyShip_A163A(v32, (int)&v13);
          }
          else
          {
            v12 = v10;
            v29[0] = v32;
            v29[1] = -1;
            CalcFleetTravel_FF799(v29, v10, v28);
            SetShipsDestination_FFD08(v29, v12, v28);
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDA478 je epilog funkce */
#undef v16
#undef v17
}
// DBAE9: bad sp value at call
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000DBB29) --------------------------------------------------------
void sub_DBB29(int16_t *a1)
{
  int v1; // edx
  int v2; // ebx
  int v3; // eax
  int i; // eax

  v1 = numPlayers_199998;
  v2 = 3753 * numPlayers_199998;
  while ( v1 > 0 )
  {
    v2 -= 3753;
    v3 = v2 + (uint8_t*)players_197F98;
    --v1;
    if ( *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 40) != 100 )
    {
      if ( *(_BYTE *)(v3 + 1440) )
      {
        ServiceAudioTick_FE8BE(v3, v1, v2, a1);
        if ( *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 2236) || !IsEvent9Active_233FA() )
          sub_DB47E((int16_t)v1, v2, a1);
      }
    }
    for ( i = numPlayers_199998; i > 0; --i )
      ;
  }
  sub_DB8D8();
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000DBB9F) --------------------------------------------------------
void sub_DBB9F( int a1, int a2, int a3, int a4, int16_t *a5, _WORD *a6, _DWORD *a7)
{
  int v7[18]; // [esp+0h] [ebp-2E0h] BYREF
  hr_int128_t v8; // [esp+48h] [ebp-298h]
  int64_t v9; // [esp+58h] [ebp-288h]
  int64_t v10; // [esp+60h] [ebp-280h]
  int64_t v11; // [esp+68h] [ebp-278h]
  _WORD v12[2]; // [esp+2D0h] [ebp-10h] BYREF
  int16_t v13; // [esp+2D4h] [ebp-Ch]
  int16_t v14; // [esp+2D6h] [ebp-Ah]
  int16_t v15; // [esp+2D8h] [ebp-8h]
  int v16; // [esp+2DCh] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  *a5 = -1;
  v16 = a1;
  if ( *(int16_t *)(146 * a1 + dword_1AA1C8 + 2 * a4) != -1 && (uint8_t)difficulty_199CB0 > 1u )
  {
    v12[0] = a2;
    v13 = -1;
    v12[1] = a3;
    dword_1AA240 = (int)v7;
    dword_1AA248 = 3753 * v16 + (uint8_t*)players_197F98;
    word_1AA24C = a1;
    sub_D94B3((int16_t)a4, (int)(intptr_t)v12, 1, 2);   /* wave 184: DBC24 - eax, edx, ebx, ecx only */
    if ( v13 != -1 )
    {
      *a5 = v13;
      *a6 = v14;
      *a7 = v15;
    }
    dword_1AA240 = 0;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD93CD je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;
// 1AA1C8: using guessed type int dword_1AA1C8;
// 1AA240: using guessed type int dword_1AA240;
// 1AA248: using guessed type int dword_1AA248;
// 1AA24C: using guessed type int16_t word_1AA24C;


//----- (000DBC5C) --------------------------------------------------------
void sub_DBC5C( int a1, int a2, int a3, int16_t *a4, _WORD *a5, _DWORD *a6)
{
  *a4 = -1;
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( dword_1AA1C8 && ((uint8_t)players_197F98[a1].traits[29] || !IsEvent9Active_233FA()) )
    sub_DBB9F(a1, a2, a3, (int8_t)players_197F98[a1].unknown1420[18], a4, a5, a6);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1AA1C8: using guessed type int dword_1AA1C8;


//----- (000DBCC8) --------------------------------------------------------
void sub_DBCC8(int a1, int a2, int a3, _DWORD *a4, _DWORD *a5)
{
  int v6; // esi
  int v7; // [esp+4h] [ebp-28h] BYREF
  int v8; // [esp+8h] [ebp-24h]
  int *v9; // [esp+Ch] [ebp-20h]
  int v10; // [esp+10h] [ebp-1Ch]
  int v11; // [esp+14h] [ebp-18h]
  _DWORD *v12; // [esp+18h] [ebp-14h]
  int v13; // [esp+1Ch] [ebp-10h]
  int v14; // [esp+20h] [ebp-Ch]
  int16_t v15; // [esp+24h] [ebp-8h] BYREF
  int16_t v16; // [esp+28h] [ebp-4h] BYREF

  v12 = a4;
  *a5 = -1;
  if ( (uint8_t)players_197F98[a1].traits[29] || !IsEvent9Active_233FA() )
  {
    v10 = 320 * a1;
    v13 = 40 * a2;
    v11 = 58 * a1;
    v6 = numStars_19999A;
    v8 = 4 * a2;
    v14 = 2560 * numStars_19999A;
    while ( 1 )
    {
      if ( v6 <= 0 )
        goto LABEL_8;
      v14 -= 2560;
      --v6;
      if ( *(_DWORD *)(v8 + v11 + dword_1AA204 + 26) >> 2 <= *(_DWORD *)(v13 + v10 + v14 + dword_1AA208) / 0xAu )
      {
        sub_DBB9F(a1, a2, 150, v6, &v16, &v15, &v7);
        if ( v16 != -1 )
          break;
      }
    }
    *v9 = v6;
    *v12 = v7;
    *a5 = v16;
  }
LABEL_8:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD99B2 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA204: using guessed type int dword_1AA204;
// 1AA208: using guessed type int dword_1AA208;


//----- (000DBDB8) --------------------------------------------------------
int sub_DBDB8(int a1, int a2)
{
  int v3; // esi
  unsigned int v4; // eax
  int v5; // edx
  uint8_t v6; // bl
  int v7; // edx
  int i; // edx
  int v9; // eax
  _BYTE v10[72]; // [esp+0h] [ebp-4Ch] BYREF
  int v11; // [esp+48h] [ebp-4h]
  _DWORD savedregs[5]; // [esp+4Ch] [ebp+0h] BYREF

  v11 = a2;
  memset(v10, 0, sizeof(v10));
  v3 = 0;
  v4 = ((uint8_t*)ships_197F9C) + 129 * numShips_199994;
  while ( v4 > ((uint8_t*)ships_197F9C) )
  {
    v5 = *(char *)(v4 - 30);
    v4 -= 129;
    if ( v5 == a1 && !*(_BYTE *)(v4 + 17) )
    {
      v6 = *(_BYTE *)(v4 + 100);
      v7 = -1;
      if ( v6 )
      {
        if ( v6 <= 1u )
        {
          v7 = *(int16_t *)(v4 + 101) - 500;
        }
        else if ( v6 == 2 )
        {
          v7 = *(int16_t *)(v4 + 101) - 1000;
        }
      }
      else
      {
        v7 = *(int16_t *)(v4 + 101);
      }
      if ( v7 != -1 && (((int)stars_19306C[v7].hasColony >> v11) & 1) != 0 )
        v10[v7] = 1;
    }
  }
  for ( i = numStars_19999A; i > 0; --i )
  {
    v9 = v10[i - 1]   /* wave 181: [ebp-4Dh + i] */;
    v3 += v9;
  }
  return v3;   /* wave 184: DBE7D mov eax, esi */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000DBE84) --------------------------------------------------------
int sub_DBE84( int a1)
{
  int v1; // ecx
  int result; // eax
  int16_t i; // dx
  int16_t v4; // bx
  int16_t v5; // dx
  unsigned int v6; // esi
  unsigned int *v7; // eax
  int16_t v8; // si
  unsigned int v9; // esi
  int16_t v10; // di
  int v11; // eax
  int16_t v12; // bx
  unsigned int *v13; // eax
  int16_t v14; // di
  int v15; // eax
  unsigned int *v16; // eax
  int16_t v17; // bx
  unsigned int *v18; // eax
  int16_t v19; // [esp+0h] [ebp-78h]
  _BYTE v20[72]; // [esp+4h] [ebp-74h] BYREF
  int v21; // [esp+4Ch] [ebp-2Ch]
  int v22; // [esp+50h] [ebp-28h]
  int v23; // [esp+54h] [ebp-24h]
  int v24; // [esp+58h] [ebp-20h]
  int v25; // [esp+5Ch] [ebp-1Ch]
  int v26; // [esp+60h] [ebp-18h]
  int v27; // [esp+64h] [ebp-14h]
  int v28; // [esp+68h] [ebp-10h]
  int16_t v29; // [esp+6Ch] [ebp-Ch]
  char v30; // [esp+70h] [ebp-8h]
  char v31; // [esp+74h] [ebp-4h]

  v19 = a1;   /* wave 181: v19 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 3753 * a1;
  result = (uint8_t*)players_197F98;
  v31 = 0;
  v24 = 0;
  if ( !*(_BYTE *)(v1 + (uint8_t*)players_197F98 + 36) )
  {
    memset(v20, 0, sizeof(v20));
    *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 1438) = -1;
    for ( i = numStars_19999A; i > 0; stars_19306C[i].isStagepoint &= ~(1 << v19) )
      --i;
    v30 = 1 << v19;
    do
    {
      v4 = -1;
      v5 = numStars_19999A;
      v6 = 0;
      while ( v5 > 0 )
      {
        if ( !v20[--v5] )
        {
          v7 = (unsigned int *)(4 * v19 + 32 * v5 + dword_1AA1E0);
          if ( v6 < *v7 )
          {
            v4 = v5;
            v6 = *v7;
          }
        }
      }
      result = v4;
      if ( v4 == -1 )
      {
        v31 = 1;
      }
      else
      {
        stars_19306C[v4].isStagepoint |= v30;
        if ( !v24 )
          players_197F98[v19].unknown1420[18] = v4;
        ++v24;
        result = v4;
        v8 = numStars_19999A;
        v20[v4] = 1;
        while ( v8 > 0 )
        {
          if ( --v8 != v4 )
          {
            v22 = v19;
            result = 4 * v19 + dword_1AA1E0 + 32 * v8;
            if ( *(_DWORD *)result )
            {
              v21 = stars_19306C[v8].isStagepoint;
              if ( ((v21 >> v19) & 1) == 0 && *(_BYTE *)(576 * v4 + dword_1AA1E8 + 8 * v8 + v22) <= 1u )
              {
                *(_DWORD *)result = 0;
                v20[v8] = 1;
              }
            }
          }
        }
      }
    }
    while ( !v31 );
    if ( !v24 )
    {
      v29 = -1;
      v9 = 0;
      v25 = players_197F98[v19].unknown1420[20];
      do
      {
        v10 = numStars_19999A;
LABEL_30:
        while ( v10 > 0 )
        {
          v21 = *(uint8_t *)(113 * --v10 + ((uint8_t*)stars_19306C) + 56);
          if ( ((v21 >> v19) & 1) != 0 && (~(1 << v19) & *(uint8_t *)(v10 + dword_1AA214)) != 0 )
          {
            v27 = numPlayers_199998;
            while ( v27 > 0 )
            {
              --v27;
              v23 = v19;
              if ( v27 != v19 )
              {
                v26 = v10;
                if ( (((int)*(uint8_t *)(v10 + dword_1AA214) >> v27) & 1) != 0 )
                {
                  v21 = 113 * v26;
                  if ( IsStarWithinRange_FF5F8(113 * v26 + ((uint8_t*)stars_19306C), v27, v25) )
                  {
                    v13 = (unsigned int *)(dword_1AA210 + 32 * v26 + 4 * v23);
                    if ( v9 < *v13 )
                    {
                      v29 = v10;
                      v9 = *v13;
                      goto LABEL_30;
                    }
                  }
                }
              }
            }
          }
        }
        if ( v29 != -1 )
          break;
        v25 += 3;
      }
      while ( v25 < 50 );
      if ( v29 == -1 )
      {
        v11 = 3753 * v19;
        LOWORD(v11) = *(_WORD *)((uint8_t*)players_197F98 + v11 + 804);
        v12 = numStars_19999A;
        v28 = v11;
        while ( v12 > 0 )
        {
          if ( (((int)*(uint8_t *)(113 * --v12 + ((uint8_t*)stars_19306C) + 56) >> v19) & 1) != 0 )
          {
            v14 = numStars_19999A;
            while ( v14 > 0 )
            {
              v21 = *(uint8_t *)(((uint8_t*)stars_19306C) + 113 * --v14 + 56);
              if ( (~(1 << v19) & v21) != 0 )
              {
                v15 = CalcStarDistance_EBEB7(v12, v14);   /* wave 182: result was dropped */
                if ( v15 <= (int16_t)v28 )
                {
                  v16 = (unsigned int *)(dword_1AA210 + 32 * v12 + 4 * v19);
                  if ( v9 < *v16 )
                  {
                    v29 = v12;
                    v9 = *v16;
                  }
                }
              }
            }
          }
        }
        if ( v29 == -1 )
        {
          v17 = numStars_19999A;
          while ( v17 > 0 )
          {
            if ( (((int)*(uint8_t *)(113 * --v17 + ((uint8_t*)stars_19306C) + 56) >> v19) & 1) != 0 )
            {
              v18 = (unsigned int *)(dword_1AA210 + 32 * v17 + 4 * v19);
              if ( v9 <= *v18 )
              {
                v29 = v17;
                v9 = *v18;
              }
            }
          }
        }
      }
      players_197F98[v19].unknown1420[18] = v29;
      result = 113 * v29 + ((uint8_t*)stars_19306C);
      *(_BYTE *)(result + 65) |= 1 << v19;
    }
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 1AA1E0: using guessed type int dword_1AA1E0;
// 1AA1E8: using guessed type int dword_1AA1E8;
// 1AA210: using guessed type int dword_1AA210;
// 1AA214: using guessed type int dword_1AA214;


//----- (000DC288) --------------------------------------------------------
char sub_DC288(uint8_t *a1)
{
  int v2; // eax
  char v3; // dl

  v2 = a1[801];
  v3 = 0;
  if ( a1[v2 + 196] == 3 || a1[803] )
    v3 = 1;
  a1[803] = 0;
  if ( v3 )
  {
    LOBYTE(v2) = sub_FD335((int)((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753);
    a1[802] = v2;
    if ( g_orion150 )   /* 1.50 0DC2CC: sub_1E293A */
      a1[48] = 0;
    LOBYTE(v2) = *((_BYTE *)&word_17E07F + 13 * (uint8_t)v2);
    a1[801] = v2;
    if ( (uint8_t)v2 >= 0x4Bu && !g_orion150 )   /* 1.50 DC2E6: jmp */
      a1[1437] = 1;
  }
  return v2;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000DC2F3) --------------------------------------------------------
int sub_DC2F3(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 5;
  for ( i = 295; i > 0 && *(_BYTE *)(a1 + *(int16_t *)((char *)&word_17F6A7 + i) + 279) != 3; i -= 59 )
    --v2;
  return v2;
}
// 17F6A7: using guessed type int16_t word_17F6A7;


//----- (000DC323) --------------------------------------------------------
int sub_DC323(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 6;
  for ( i = 90; i > 0 && *(_BYTE *)(a1 + *(int16_t *)((char *)&word_17F63E + i) + 279) != 3; i -= 15 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}
// 17F63E: using guessed type int16_t word_17F63E;


//----- (000DC34F) --------------------------------------------------------
int sub_DC34F(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 5;
  for ( i = 55; i > 0 && *(_BYTE *)(a1 + word_17FDF2[i] + 279) != 3; i -= 11 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}
// 17FDF2: using guessed type int16_t word_17FDF2[];


//----- (000DC37B) --------------------------------------------------------
int sub_DC37B(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 5;
  for ( i = 25; i > 0 && *(_BYTE *)(a1 + word_17FFE8[i] + 279) != 3; i -= 5 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}
// 17FFE8: using guessed type int16_t word_17FFE8[];


//----- (000DC3AA) --------------------------------------------------------
int sub_DC3AA(_BYTE *a1)
{
  if ( a1[408] == 3 )
    return 3;
  if ( a1[409] == 3 )
    return 2;
  return a1[413] == 3;
}


