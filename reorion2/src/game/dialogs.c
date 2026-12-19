#include <stdarg.h>
#include "orion_common.h"

/* dialogs, names, ship list helpers (0x7670E - 0x78D86) */

//----- (0007670E) --------------------------------------------------------
void DrawShipDetails_7670E( int a1)
{
  uint8_t v1; // bl
  _DWORD *v2; // esi
  int16_t v3; // cx
  _DWORD *v4; // esi
  int v5; // edx
  int16_t v6; // cx
  int16_t *v7; // eax
  int16_t v8; // ax
  int16_t v9; // cx
  int16_t v10; // cx
  char *v11; // ebx
  char *v12; // eax
  int16_t v13; // si
  char *v14; // eax
  int16_t v15; // dx
  int16_t v16; // ax
  int16_t v17; // si
  char *v18; // eax
  int16_t v19; // cx
  int v20; // eax
  int v21; // eax
  int16_t v22; // si
  char v23; // bh
  int v24; // edx
  int v25; // eax
  char v26; // bl
  _BOOL1 v27; // al
  int64_t v28; // rax
  int16_t v29; // si
  char *v30; // ebx
  char *v31; // eax
  int16_t v32; // si
  int16_t v33; // ax
  int16_t v34; // di
  int16_t v35; // cx
  int16_t v36; // dx
  char *v37; // eax
  int16_t v38; // si
  int16_t v39; // dx
  char *v40; // eax
  int16_t v41; // cx
  int16_t v42; // si
  int16_t v43; // di
  int v44; // ebx
  int v45; // eax
  int v46; // eax
  char *v47; // eax
  int16_t v48; // ax
  int16_t v49; // bx
  char *v50; // eax
  int16_t v51; // si
  int16_t v52; // di
  int16_t v53; // cx
  char *v54; // edx
  int16_t v55; // bx
  char *v56; // eax
  int v57; // [esp-4h] [ebp-C6h]
  int v58; // [esp-4h] [ebp-C6h]
  int16_t v59; // [esp+0h] [ebp-C2h]
  char v60[120]; // [esp+4h] [ebp-BEh] BYREF
  char v61[20]; // [esp+7Ch] [ebp-46h] BYREF
  char v62[20]; // [esp+90h] [ebp-32h] BYREF
  char v63[20]; // [esp+A4h] [ebp-1Eh] BYREF
  char v64[20]; // [esp+B8h] [ebp-Ah] BYREF
  char v65[20]; // [esp+CCh] [ebp+Ah] BYREF
  _BYTE v66[8]; // [esp+E0h] [ebp+1Eh] BYREF
  char v67[8]; // [esp+E8h] [ebp+26h] BYREF
  char v68[8]; // [esp+F0h] [ebp+2Eh] BYREF
  int v69; // [esp+F8h] [ebp+36h]
  int v70; // [esp+FCh] [ebp+3Ah]
  int v71; // [esp+100h] [ebp+3Eh]
  int v72; // [esp+104h] [ebp+42h]
  int16_t v73; // [esp+108h] [ebp+46h] BYREF
  int v74; // [esp+10Ch] [ebp+4Ah]
  int v75; // [esp+110h] [ebp+4Eh]
  int v76; // [esp+114h] [ebp+52h]
  int16_t v77; // [esp+118h] [ebp+56h] BYREF
  int16_t v78; // [esp+11Ch] [ebp+5Ah] BYREF
  int v79; // [esp+120h] [ebp+5Eh]
  int v80; // [esp+124h] [ebp+62h]
  int v81; // [esp+128h] [ebp+66h]
  int v82; // [esp+12Ch] [ebp+6Ah]
  int v83; // [esp+130h] [ebp+6Eh]
  _BOOL1 v84; // [esp+134h] [ebp+72h]
  _BOOL1 v85; // [esp+138h] [ebp+76h]
  _BOOL1 v86; // [esp+13Ch] [ebp+7Ah]
  char v87; // [esp+140h] [ebp+7Eh]

  v59 = a1;   /* wave 181: v59 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v71 = a1;
  v72 = 129 * a1;
  v84 = *(_BYTE *)(v72 + ((uint8_t*)ships_197F9C) + 17) == 2;
  v86 = *(_BYTE *)(v72 + ((uint8_t*)ships_197F9C) + 17) == 1;
  v85 = *(_BYTE *)(v72 + ((uint8_t*)ships_197F9C) + 17) == 4;
  strcpy(v61, GetHString_7A990(0x95u));
  strcpy(v62, GetHString_7A990(0x96u));
  strcpy(v63, GetHString_7A990(0x97u));
  strcpy(v64, GetHString_7A990(0x98u));
  CalcShipCombatRatings_54E5B(v71, &v78, &v77, &v73);
  if ( v84 || v86 || v85 )
  {
    v1 = ships_197F9C[v59].design.type;
    MarkBlock_1112EC(mainPool_192ED4, 10000);
    v76 = 282;
    v2 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 10000);
    v3 = 0;
    (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1403);
    if ( v1 < 2u )
    {
      if ( v1 == 1 )
        v3 = 41;
    }
    else if ( v1 <= 2u )
    {
      v3 = 189;
    }
    else if ( v1 == 4 )
    {
      v3 = 109;
    }
    GetHelpLbxName_A6547(v65);
    v4 = LbxReloadNextRecords_126C37((int)v65, 0, (int)v2, v3, 1u, 1403);
    byte_199F34 = 114;
    CopyColorRamp_8F6F8(3u, 111, 116, v67);
    SetFontStyle_120BB5(3, (int)v67);
    v5 = (int16_t)v76;
    PrintWrappedCenteredVEx_C5ED3(18, (int16_t)v76, 299, 183, (int)v4 + 103, 0);
    ReleaseBlock_1113CC(mainPool_192ED4, v5);
  }
  else
  {
    v87 = sub_759D9(v71);
    SetFontStyle_120BB5(3, (int)byte_182078);
    Print_1212B3(18, 287, v72 + ((uint8_t*)ships_197F9C));
    SetFontStyle_120BB5(2, (int)byte_182078);
    v6 = GetFontHeight_122259();
    SetFontStyle_120BB5(2, (int)byte_182078);
    SetFontCharSpacing_120E8C(1);
    v57 = *(int16_t *)(v72 + ((uint8_t*)ships_197F9C) + 114);
    v7 = sub_753F2(v71);
    sprintf(v60, "%s (%d EP)", (char *)v7, v57);
    v6 += 2;
    GetStringWidth_12066F((int)v60);
    v80 = 1;
    v83 = 18;
    Print_1212B3(18, v6 + 287, (int)v60);
    v8 = GetFontHeight_122259();
    v82 = 287;
    v9 = v8 + 2 + v6;
    Print_1212B3(18, v9 + 287, *(int *)((char *)&off_17F6A1 + 59 * *(uint8_t *)(v72 + ((uint8_t*)ships_197F9C) + 18)));
    v10 = GetFontHeight_122259() + 2 + v9;
    v11 = GetHString_7A990(0x99u);
    Print_1212B3(18, v10 + 287, (int)v11);
    if ( v73 < 0 )
      v12 = (char *)&unk_1792E8;
    else
      v12 = asc_17931F;
    sprintf(v60, "%s%d", v12, v73);
    PrintRight_1210B7(v83 + 115, v10 + v82, (int)v60);
    strcpy(v60, GetHString_7A990(0x9Au));
    if ( v87 )
    {
      v13 = GetStringWidth_12066F((int)v60);
      v10 += GetFontHeight_122259() + 2;
      Print_1212B3(v83, v10 + v82, (int)v60);
      if ( v78 < 0 )
        v14 = (char *)&unk_1792E8;
      else
        v14 = asc_17931F;
      sprintf(v60, "%s%d", v14, v78);
      if ( v13 < 115 )
        v13 = 115;
      v15 = v10 + v82;
      v16 = v83 + v13;
    }
    else
    {
      v17 = GetStringWidth_12066F((int)v60);
      if ( v17 + 155 < 270 )
        v17 = 115;
      Print_1212B3(v83 + 155, v10 + v82, (int)v60);
      if ( v78 < 0 )
        v18 = (char *)&unk_1792E8;
      else
        v18 = asc_17931F;
      sprintf(v60, "%s%d", v18, v78);
      v15 = v10 + v82;
      v16 = v17 + v83 + 155;
    }
    Print_1212B3(v16, v15, (int)v60);
    v19 = GetFontHeight_122259() + 2 + v10;
    v20 = 129 * v59 + ((uint8_t*)ships_197F9C);
    if ( *(int16_t *)(v20 + 101) >= 500 )
    {
      v21 = *(int16_t *)(v20 + 101);
      if ( v21 <= numStars_19999A + 1000 )
      {
        v22 = DecodeShipLocation_78E07(v21);
        v23 = IsStarExploredBy_79E32(currentPlayer_19999C, v22);
        v24 = 0;
        do
        {
          v25 = (int16_t)v24;
          v26 = byte_182078[(int16_t)v24++] + 3;
          v66[v25] = v26;
        }
        while ( (int16_t)v24 < 8 );
        SetFontStyle_120BB5(2, (int)v66);
        if ( v23
          || (uint8_t)players_197F98[currentPlayer_19999C].traits[27]
          || GetPlayerSeeAllFlag_94877(currentPlayer_19999C)
          || (v27 = StarHasContactedColony_78F4B(v22)) )
        {
          v27 = 1;
        }
        WORD2(v28) = v19 + v82;
        if ( v22 == numStars_19999A )
        {
          v29 = v83;
          v30 = GetHString_7A990(0x68u);
          LOWORD(v28) = v29;
        }
        else if ( v27 )
        {
          v58 = ((uint8_t*)stars_19306C) + 113 * v22;
          v31 = GetHString_7A990(0x9Bu);
          v28 = sprintf(v60, v31, v58);
          v30 = v60;
          GetStringWidth_12066F((int)v60);
          LOWORD(v28) = v83;
        }
        else
        {
          v32 = v83;
          v30 = GetHString_7A990(0x9Cu);
          LOWORD(v28) = v32;
        }
        Print_1212B3(v28, SWORD2(v28), (int)v30);
        SetFontStyle_120BB5(2, (int)byte_182078);
      }
    }
    v33 = GetFontHeight_122259();
    v34 = v83;
    v35 = v33 + 2 + v19;
    v36 = v35 + v82;
    v37 = GetHString_7A990(0x9Du);
    v38 = v36;
    Print_1212B3(v34, v36, (int)v37);
    v39 = v83;
    v40 = GetHString_7A990(0x9Eu);
    Print_1212B3(v39 + 155, v38, (int)v40);
    v41 = GetFontHeight_122259() + 1 + v35;
    v79 = 0;
    SetFontStyle_120BB5(1, (int)byte_182078);
    v81 = 0;
    SetFontCharSpacing_120E8C(1);
    v42 = 0;
    v43 = v41;
    v75 = v83 + 5;
    while ( v42 < 8 && !(_WORD)v79 )
    {
      v70 = 129 * v59;
      v44 = 8 * v42;
      v45 = v44 + v70 + ((uint8_t*)ships_197F9C);
      if ( *(int16_t *)(v45 + 28) > -1 && *(_BYTE *)(v45 + 30) )
      {
        sub_6EFF8(*(_BYTE *)(v45 + 32), v68);
        v46 = v44 + v70 + ((uint8_t*)ships_197F9C);
        if ( *(_BYTE *)(v46 + 30) == 1 )
          v47 = (char *)WEAPON_NAME(0x7803, *(int16_t *)(v46 + 28));
        else
          v47 = (char *)WEAPON_NAME(0x7807, *(int16_t *)(v46 + 28));
        sprintf(v60, "%d %s (%s)", *(uint8_t *)(((uint8_t*)ships_197F9C) + 129 * v59 + 8 * v42 + 30), v47, v68);
        Print_1212B3(v75, v43 + v82, (int)v60);
        v48 = GetFontHeight_122259();
        ++v81;
        v43 += v80 + v48;
      }
      else
      {
        v79 = 1;
      }
      ++v42;
    }
    if ( !(_WORD)v81 )
    {
      v49 = v83;
      v50 = GetHString_7A990(0x9Fu);
      Print_1212B3(v49 + 5, v82 + v43, (int)v50);
    }
    v51 = v41;
    v52 = 0;
    v53 = 0;
    v74 = v83 + 170;
    do
    {
      v69 = 129 * v59;
      if ( (uint16_t)GetBit_1276F0(v69 + ((uint8_t*)ships_197F9C) + 23, v53) )
      {
        if ( (uint16_t)GetBit_1276F0(v69 + ((uint8_t*)ships_197F9C) + 118, v53) )
          v54 = (char *)&unk_182080;
        else
          v54 = byte_182078;
        SetFontStyle_120BB5(1, (int)v54);
        SetFontCharSpacing_120E8C(1);
        Print_1212B3(v74, v51 + v82, *(int *)((char *)&off_17EEE0 + 47 * v53));
        ++v52;
        v51 += v80 + GetFontHeight_122259();
      }
      ++v53;
    }
    while ( v53 < 39 );
    if ( !v52 )
    {
      v55 = v83;
      v56 = GetHString_7A990(0x9Fu);
      Print_1212B3(v55 + 170, v82 + v51, (int)v56);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x75B52 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EEE0: using guessed type _UNKNOWN *off_17EEE0;
// 17F6A1: using guessed type _UNKNOWN *off_17F6A1;
// 17F803: using guessed type _UNKNOWN *off_17F803;
// 17F807: using guessed type _UNKNOWN *off_17F807;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F34: using guessed type char byte_199F34;


//----- (00076F22) --------------------------------------------------------
int sub_76F22( int a1, int a2, int16_t *a3, int16_t *a4)
{
  int16_t v4; // dx
  int v5; // esi
  int16_t i; // ax
  intptr_t v7; // edx   /* vlna 154 */
  int16_t j; // ax
  int16_t v12; // [esp+8h] [ebp-Ch]
  int16_t v13; // [esp+Ch] [ebp-8h]
  int16_t v14; // [esp+10h] [ebp-4h]

  v12 = (uint8_t)byte_199F14 * *(_WORD *)(dword_1975C4 + 12);
  v4 = word_19992E;
  if ( v12 + 20 <= word_19992E )
    v4 = v12 + 20;
  v5 = -1;
  v13 = 0;
  *a4 = -1;
  v14 = v4;
  *a3 = -1;
  if ( v12 < 0 || v4 < 0 )
    v13 = 1;
  for ( i = v12; i < v14 && !v13; ++i )
  {
    v7 = dword_192B24 + 13 * i;
    if ( a2 == *(_WORD *)(v7 + 9) )
    {
      v13 = 1;
      *a4 = i;
      v5 = 0;
    }
    else
    {
      if ( -*(int16_t *)(v7 + 9) != a2 )
        continue;
      v5 = 1;
      *a4 = i;
      v13 = 1;
    }
    *a3 = i;
  }
  if ( (int16_t)v5 == -1 )
  {
    for ( j = v12; j < v14 && !v13; ++j )
    {
      if ( a1 == *(_WORD *)(dword_192B24 + 13 * j + 9) )
      {
        v5 = 4;
        *a3 = j;
      }
    }
  }
  return v5;
}
// 192B24: using guessed type int dword_192B24;
// 1975C4: using guessed type int dword_1975C4;
// 19992E: using guessed type int16_t word_19992E;
// 199F14: using guessed type char byte_199F14;


//----- (00077048) --------------------------------------------------------
/* PORT (vlna 101): REKONSTRUOVANA KONVENCE. `sub_77048` ma v asm JEN CTYRI
   REGISTROVE argumenty (eax, edx, ebx, ecx) - zadny volajici pred `call`
   nepushne ani jeden dword (overeno na vsech ctyrech mistech: 0x73A78,
   0x7412F, 0x75DC7, 0x94D63).

   Co IDA vydavala za `a5`..`a27`, jsou ve skutecnosti LOKALKY. Prolog dela
       enter 14Ch, 0 / push eax / push edx / push ebx / push ecx / sub ebp, 82h
   a po tom posunu baze vypadaji zaporne offsety uvnitr ramce jako kladne
   `arg_46`..`arg_6E` - IDA je proto povazovala za argumenty a volajicim
   dopsala neinicializovane pole (`v33[25]`, `v5[...]`). Tim se do funkce
   dostavaly smeti a `sub_911D5` pak delila nulou (obrazovka FLEETS).

   Z tech pseudo-argumentu se v tele pouzivaji jen `a26` a `a27` - obe jako
   BYREF vystupy (`&a26 + 1`, `&a27 + 1`), takze jsou to proste lokalni
   promenne. Zadne pouziti nesaha z jedne do druhe, takze nemusi byt souvisle. */
int sub_77048(int a1, int a2, int a3, int a4)
{
  int16_t v27; // si
  int16_t v28; // ax
  int v29; // edx
  int result; // eax
  int16_t i; // si
  int16_t v32; // ax
  int v33 = 0; // edx
  int v34; // ebx
  int16_t v35; // dx
  int16_t v36; // ax
  int16_t v37; // dx
  int v38; // ecx
  int v39; // ecx
  int64_t a26 = 0;   /* vlna 101: byval pseudo-argument, ve skutecnosti lokalka */
  /* vlna 137: `a26` pokryva arg_64..arg_6B. INDEX do v44 je arg_66
     (`SWORD1(a26)`), ale DELENEC/SCITANEC je arg_6A - samostatny slot na
     a26+6, ktery plni `sub_773B7` pres treti (ebx) argument. IDA je oba
     vypsala jako horni pulku a26, jenze ta je TOTEZ misto
     jako SWORD1(a26) = a26+2. Port proto odecital index/2 misto arg_6A/2 a
     znacky objektu na male mape byly o index/2 radku vys (zmereno: znacka
     flotily na LEADERS y=224 misto 234). Overeno proti Orion2.exe.lst. */
#define PORT_A26_ARG6A (*((int16_t *)&a26 + 3))
  int a27 = 0;       /* dtto */
  int16_t v40; // [esp+72h] [ebp-DAh]
  int16_t v41; // [esp+76h] [ebp-D6h]
  int16_t v42; // [esp+7Ah] [ebp-D2h]
  int16_t v43; // [esp+7Eh] [ebp-CEh]
  _WORD v44[146]; // [esp+82h] [ebp-CAh] BYREF   /* wave 183: grown to the stack slot (was [101]) */
  int v45; // [esp+1A6h] [ebp+5Ah]
  int16_t v46; // [esp+1BEh] [ebp+72h]

  /* PORT (vlna 100): SPILLNUTE REGISTROVE ARGUMENTY. asm prologu:
       enter 14Ch, 0 / push eax / push edx / push ebx / push ecx / sub ebp, 82h
     Ctyri registrove argumenty se ulozi na zasobnik a `sub ebp, 82h` posune
     bazi, takze skonci presne na var_CE/var_D2/var_D6/var_DA - z nich IDA
     udelala NEINICIALIZOVANE lokalky v43/v42/v41/v40. Ty pak sly jako
     souradnice a rozmery do `sub_911D5`, kde `400000 / v40` delilo NULOU
     (zmereno: pad 0xC0000094 v sub_911D5 pri otevreni FLEETS; sonda ukazala
     volajiciho sub_77048+0xfd a a5=0).
     Tataz trida jako sub_100010 (vlna 87) nebo sub_85C8A (vlna 89). */
  v43 = (int16_t)a1;   /* eax -> [ebp-0CEh] */
  v42 = (int16_t)a2;   /* edx -> [ebp-0D2h] */
  v41 = (int16_t)a3;   /* ebx -> [ebp-0D6h] */
  v40 = (int16_t)a4;   /* ecx -> [ebp-0DAh] */
  v46 = GetMapZoomIndex_79917();
  v27 = 0;
  mapScale_199992 = mapScaleMax_1999A0;
  while ( v27 < numStars_19999A )
  {
    v28 = v27;
    v29 = v27++;
    sub_911D5(v28, v43, v42, v41, v40, 0, 0, 1, &v44[v29 + 72], &v44[v29]);
  }
  result = 200000;
  for ( i = 0; i < word_1999F8; ++i )
  {
    sub_78E2D(word_1906C4[6 * i], (int16_t *)&a26 + 1);
    sub_773B7(i, (_WORD *)&a27 + 1, (_WORD *)&a26 + 3);
    if ( word_1906C6[6 * i] )
    {
      if ( word_1906C6[6 * i] == 1 )
      {
        v35 = sub_78BB2(word_1906C2[6 * i]);
        v36 = sub_78BCF(word_1906C2[6 * i]);
        *(_DWORD *)((char *)&a26 + 2) = FindStarAt_7A3E3(v35, v36);
        v34 = (int16_t)v44[SWORD1(a26) + 72] - SHIWORD(a27) / 2;
        v32 = PORT_A26_ARG6A / 2;
        LOWORD(v33) = v44[SWORD1(a26)] - 3;
      }
      else
      {
        if ( word_1906C6[6 * i] == 2 )
        {
          LOWORD(v34) = v44[SWORD1(a26) + 72] - HIWORD(a27);
          v37 = v44[SWORD1(a26)] - 5;
          goto LABEL_15;
        }
        if ( word_1906C6[6 * i] < 5 )
        {
          LOWORD(v34) = v44[SWORD1(a26) + 72] - HIWORD(a27);
          v37 = PORT_A26_ARG6A + v44[SWORD1(a26)] - 5;
          goto LABEL_15;
        }
        v38 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * word_1906C2[6 * i]);
        v45 = (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v38 + ((uint8_t*)ships_197F9C) + 103));
        v39 = (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v38 + ((uint8_t*)ships_197F9C) + 105));
        sub_A1BC9(v46, &byte_192E80[v46], &byte_192ECC[v46]);
        v34 = 1000 * v45 / (506000 / v41) + v43 - SHIWORD(a27) / 2;
        v32 = PORT_A26_ARG6A / 2;
        v33 = 1000 * v39 / (400000 / v40) + v42;
      }
    }
    else
    {
      v32 = PORT_A26_ARG6A / 2;
      LOWORD(v33) = v44[SWORD1(a26)] - 3;
      LOWORD(v34) = v44[SWORD1(a26) + 72] + 4;
    }
    v37 = v33 - v32;
LABEL_15:
    result = 6 * i;
    word_1906C8[result] = v34;
    word_1906CA[result] = v37;
  }
  return result * 2;
}
#undef PORT_A26_ARG6A
// 770AE: v43 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 770AE: v42 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 770AE: v41 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 770AE: v40 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1906C2: using guessed type int16_t word_1906C2[];
// 1906C4: using guessed type int16_t word_1906C4[];
// 1906C6: using guessed type int16_t word_1906C6[];
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 199992: using guessed type int16_t mapScale_199992;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (000772C4) --------------------------------------------------------
int16_t sub_772C4( int a1)
{
  _BOOL2 v2; // cx
  int16_t i; // dx
  int16_t result; // ax

  word_1999D8 = -1;
  if ( g_orion150 )   /* 1.50 0772D2: sub_1E33B9 */
  {
    word_19990E = -1;
    selectedStar_199960 = -1;
  }
  word_199932 = -1;
  if ( sub_918D5(2) && a1 )
  {
    word_1999D8 = word_1999B8;
  }
  else if ( word_1999F8 > 0 )
  {
    v2 = 0;
    for ( i = 0; i < word_1999F8 && !v2; ++i )
    {
      if ( (uint16_t)GetShipListOwner_77FE9(word_1906C2[6 * i]) == currentPlayer_19999C )
      {
        word_1999D8 = sub_78ABA(i);
        v2 = word_1999D8 > -1;
      }
    }
  }
  if ( g_orion150 )   /* 1.50 077350, 7734E: sub_1E341A */
    Hook150_1E33D1();
  result = word_1999D8;
  if ( word_1999D8 > -1 )
  {
    word_199932 = -1;
    word_199932 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[word_1999D8]));
    result = word_199932;
    word_199930 = word_199932;
  }
  return result;
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 199930: using guessed type int16_t word_199930;
// 199932: using guessed type int16_t word_199932;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999D8: using guessed type int16_t word_1999D8;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (00077393) --------------------------------------------------------
int sub_77393()
{
  int result; // eax
  int v1; // ebx

  for ( result = 0; (int16_t)result < word_19992E; ++result )
  {
    v1 = 13 * (int16_t)result;
    *(_BYTE *)(dword_192B24 + v1 + 4) = 0;
  }
  return result;
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;


//----- (000773B7) --------------------------------------------------------
int16_t sub_773B7( int a1, _WORD *a2, _WORD *a3)
{
  int v3; // eax
  int v4; // ecx
  int16_t v5; // ax
  int16_t v6; // cx
  _WORD *v7; // eax
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = word_1906C2[6 * a1];
  v4 = 5 * v3;
  v5 = GetShipListOwner_77FE9(v3);
  v6 = *(int16_t *)((char *)&shipList_1975D4 + v4);
  if ( v5 >= 8 )
    v7 = (_WORD *)dword_192B8C[ships_197F9C[v6].owner - 8];
  else
    v7 = (_WORD *)dword_18F928[players_197F98[v5].color];
  *a2 = *v7;
  result = v7[1];
  *a3 = result;
  return result;
}
// 18F928: using guessed type int dword_18F928[8];
// 1906C2: using guessed type int16_t word_1906C2[];
// 192B8C: using guessed type int dword_192B8C[15];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (00077423) --------------------------------------------------------
int16_t ShowMessage_77423(int a1)
{
  return ShowMessageBox_A5EBF(0, a1, 0);
}


//----- (0007743A) --------------------------------------------------------
int16_t ShowWarningDialog_7743A(int a1)
{
  int v1; // eax
  int16_t v2; // cx
  int v3; // eax
  int v4; // ebx
  int v5; // ecx
  int v6; // edx
  int i; // eax
  int v8; // eax
  int v9; // eax
  _BYTE v12[8]; // [esp+4h] [ebp-14h] BYREF
  int v13; // [esp+Ch] [ebp-Ch]
  _BYTE v14[4]; // [esp+10h] [ebp-8h] BYREF
  _BYTE v15[4]; // [esp+14h] [ebp-4h] BYREF

  sub_77961();
  SetFontStyle_120BB5(4, (int)&unk_182098);
  SetFontLineSpacing_120E24(18);
  dword_19BEDC[0] = LbxCacheLoad_127C27((int)aWarningLbx, 0, lbxCachePool_193174);
  RemapPicture_133C9C(dword_19BEDC[0], 191);
  v1 = GetPictureBufferSize_12DAA4(331, 191);
  dword_19BED4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v1);
  CreateBlankPicture_12D8F5(331, 191, dword_19BED4);
  word_19BF06 = 144;
  word_19BF02 = AddHiddenField_11438B(0, 0, 639, 479, asc_179340, 41);
  sub_120940(4, (int)v12);
  SetFontLineSpacing_120E24(18);
  v2 = 4;
  if ( (int16_t)MeasureTextHeightAlt_103CAF(226, a1) > 120 )
  {
    sub_120940(3, (int)v12);
    v2 = 3;
    SetFontLineSpacing_120E24(18);
  }
  sub_A64AB(1u, v15, v14);
  v13 = v2;
  qmemcpy(v12, BuildColorRamp_8E5C5(v2, v15[0], v14[0]), sizeof(v12));
  sub_120940(v13, (int)v12);
  SetFontLineSpacing_120E24(18);
  dword_19BEDC[0] = LbxCacheLoad_127C27((int)aWarningLbx, 0, lbxCachePool_193174);
  sub_12B7E1(154, word_19BF06, (_WORD *)dword_19BEDC[0]);
  sub_77A74(0xD0u, 232, 226, a1, 0);
  CopyOffToBack_124DEC();
  v3 = sub_138CEE(0, 0, 639, 479);
  TogglePagesWithAudio_1077D(v3, 0, 0, 0);
  v4 = 434;
  v5 = (int16_t)(word_19BF06 + 157);
  sub_12E148(208, (int16_t)(word_19BF06 + 37), 434, v5, dword_19BED4);
  v6 = 2;
  for ( i = AssignAutoFunction_1191CA((int)DrawWarningDialog_77860, 2); ; i = ReleaseTime_12C2C6(2) )
  {
    v8 = GetInput_1171AB(i, v6, v4, v5);
    if ( (_WORD)v8 )
      break;
    MarkTime_12C2A0();
    DrawWarningDialog_77860();
    v5 = 459;
    v4 = 589;
    v6 = 20;
    v9 = sub_138CEE(5, 20, 589, 459);
    TogglePagesWithAudio_1077D(v9, 0, 0, 0);
  }
  return sub_779FC(v8, v6);
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19BED4: using guessed type int dword_19BED4;
// 19BEDC: using guessed type int dword_19BEDC[];
// 19BF02: using guessed type int16_t word_19BF02;
// 19BF06: using guessed type int16_t word_19BF06;


//----- (00077658) --------------------------------------------------------
int ConfirmDialog_77658(int a1)
{
  int16_t v1; // cx
  int16_t i; // cx
  int v3; // esi
  int v4; // eax
  int v5; // ecx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  _BYTE v11[8]; // [esp+4h] [ebp-1Ch] BYREF
  int v12; // [esp+Ch] [ebp-14h]
  unsigned int v13; // [esp+10h] [ebp-10h]
  int v14; // [esp+14h] [ebp-Ch]
  _BYTE v15[4]; // [esp+18h] [ebp-8h] BYREF
  _BYTE v16[4]; // [esp+1Ch] [ebp-4h] BYREF

  sub_A64AB(2u, v15, v16);
  qmemcpy(v11, BuildColorRamp_8E5C5(4u, v15[0], v16[0]), sizeof(v11));
  sub_120940(4, (int)v11);
  sub_77961();
  v1 = 0;
  while ( 1 )
  {
    dword_19BEDC[v1] = LbxCacheLoad_127C27((int)aConfirmLbx, v1, lbxCachePool_193174);
    if ( !v1 )
      RemapPicture_133C9C(dword_19BEDC[0], 0);
    if ( ++v1 >= 3 )
    {
      word_19BF02 = AddHiddenField_11438B(235, 302, 286, 323, aY, 41);
      v13 = AddHiddenField_11438B(345, 302, 396, 323, aN, 41);
      for ( i = 0; i < 3; ++i )
      {
        v3 = i;
        v4 = LbxCacheLoad_127C27((int)aConfirmLbx, i, lbxCachePool_193174);
        dword_19BEDC[v3] = v4;
      }
      v14 = 4;
      sub_12B7E1(161, 117, (_WORD *)dword_19BEDC[0]);
      do
      {
        sub_A64AB(2u, v15, v16);
        v12 = (int16_t)v14;
        qmemcpy(v11, BuildColorRamp_8E5C5(v14, v15[0], v16[0]), sizeof(v11));
        sub_120940(v12, (int)v11);
        SetFontLineSpacing_120E24(18);
        --v14;
      }
      while ( (int16_t)MeasureTextHeightAlt_103CAF(224, a1) > 126 && (int16_t)v14 > 1 );
      sub_77A74(0xCCu, 208, 224, a1, 0);
      DrawConfirmDialog_778E4();
      CopyOffToBack_124DEC();
      v5 = 479;
      v6 = sub_138CEE(0, 0, 639, 479);
      TogglePagesWithAudio_1077D(v6, 0, 0, 0);
      AssignAutoFunction_1191CA((int)DrawConfirmDialog_778E4, 2);
      while ( 1 )
      {
        MarkTime_12C2A0();
        v8 = GetInput_1171AB(0, 2, 639, v5);
        v5 = v8;
        if ( !(_WORD)v8 )
          TogglePagesWithAudio_1077D(v8, 0, 0, 0);
        v9 = ReleaseTime_12C2C6(2);
        if ( (_WORD)v5 == word_19BF02 || (_WORD)v5 == (_WORD)v13 )
        {
          sub_779FC(v9, 2);
          word_19994C = 1;
          return (int16_t)v5 == word_19BF02;   /* wave 182: 0x7784E setz al - YES */
        }
      }
    }
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 19BEDC: using guessed type int dword_19BEDC[];
// 19BF02: using guessed type int16_t word_19BF02;


//----- (00077860) --------------------------------------------------------
int DrawWarningDialog_77860()
{
  int16_t v0; // si
  int16_t v1; // si

  v0 = word_19BF06;
  FlicSetFrame_12B753(dword_19BEDC[0], word_19BEFE);
  v1 = v0 + 37;
  if ( !word_19BEFE )
    word_19BF04 = 1;
  if ( word_19BEFE == 6 )
    word_19BF04 = -1;
  word_19BEFE += word_19BF04;
  sub_12B7E1(154, word_19BF06, (_WORD *)dword_19BEDC[0]);
  return FlicDraw_12A478(208, v1, dword_19BED4);
}
// 19BED4: using guessed type int dword_19BED4;
// 19BEDC: using guessed type int dword_19BEDC[];
// 19BEFE: using guessed type int16_t word_19BEFE;
// 19BF04: using guessed type int16_t word_19BF04;
// 19BF06: using guessed type int16_t word_19BF06;


//----- (000778E4) --------------------------------------------------------
int DrawConfirmDialog_778E4()
{
  int16_t v0; // ax
  int v1; // eax

  FlicSetFrame_12B753(dword_19BEE0, 0);
  FlicSetFrame_12B753(dword_19BEE4, 0);
  v0 = sub_113F8C();
  if ( v0 == word_19BF02 )
  {
    v1 = dword_19BEE0;
LABEL_5:
    FlicSetFrame_12B753(v1, 1);
    goto LABEL_6;
  }
  if ( v0 == word_19BF02 + 1 )
  {
    v1 = dword_19BEE4;
    goto LABEL_5;
  }
LABEL_6:
  sub_12B7E1(235, 302, (_WORD *)dword_19BEE0);
  return sub_12B7E1(345, 302, (_WORD *)dword_19BEE4);
}
// 19BEE0: using guessed type int dword_19BEE0;
// 19BEE4: using guessed type int dword_19BEE4;
// 19BF02: using guessed type int16_t word_19BF02;


//----- (00077961) --------------------------------------------------------
void sub_77961()
{
  sub_7A795();
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  FadeIn_C5C44();
  MarkBlock_1112EC(mainPool_192ED4, 1);
  GetAutoFunction_107AF(&dword_19BED8);
  word_19BEFA = helpListActive_1844D8;
  helpListActive_1844D8 = 0;
  CallStoredFunction_107C2(&dword_19BED8);
  word_19BEFC = dword_1844E6;
  sub_1172FC();
  sub_11E718();
  sub_1172D4();
  SaveInputContext_10FE41((int)&unk_19BEE8);
  SetPageOff_124D41();
  word_19BF00 = sub_124C3B();
  sub_124C08();
  word_19BEFE = 0;
  word_19BF04 = 1;
}
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844E6: using guessed type int dword_1844E6;
// 192ED4: using guessed type int mainPool_192ED4;
// 19BED8: using guessed type int (*dword_19BED8)(void);
// 19BEFA: using guessed type int16_t word_19BEFA;
// 19BEFC: using guessed type int16_t word_19BEFC;
// 19BEFE: using guessed type int16_t word_19BEFE;
// 19BF00: using guessed type int16_t word_19BF00;
// 19BF04: using guessed type int16_t word_19BF04;


//----- (000779FC) --------------------------------------------------------
int16_t sub_779FC(int a1, int a2)
{
  RestoreInputContext_10FEC1((int)&unk_19BEE8);
  SetAutoFunction_107BA((int *)&dword_19BED8);
  ReleaseBlock_1113CC(mainPool_192ED4, a2);
  if ( (uint16_t)word_19BF00 < 2u )
  {
    if ( !word_19BF00 )
      sub_124B65();
  }
  else if ( (uint16_t)word_19BF00 <= 2u )
  {
    sub_124C9B();
  }
  else if ( word_19BF00 == 3 )
  {
    sub_124C08();
  }
  LOWORD(dword_1844E6) = word_19BEFC;
  helpListActive_1844D8 = word_19BEFA;
  sub_119441();
  sub_117174(3);
  return sub_7A7CF();
}
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844E6: using guessed type int dword_1844E6;
// 192ED4: using guessed type int mainPool_192ED4;
// 19BED8: using guessed type int (*dword_19BED8)(void);
// 19BEFA: using guessed type int16_t word_19BEFA;
// 19BEFC: using guessed type int16_t word_19BEFC;
// 19BF00: using guessed type int16_t word_19BF00;


//----- (00077A74) --------------------------------------------------------
int sub_77A74( unsigned int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // ax
  int v7; // esi

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v6 = word_1B3EA0;
  v7 = a2 - ((int16_t)MeasureTextHeightAlt_103CAF(a3, a4) - v6) / 2;
  if ( a5 )
    return sub_103BE2(a1, v7, a3, a4, 2, a5);
  else
    return PrintWrappedTextAltEx_103BC4(a1, v7, a3, a4, 2);
}
// 1B3EA0: using guessed type int16_t word_1B3EA0;


//----- (00077AE6) --------------------------------------------------------
int16_t *sub_77AE6( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  textBuffer_18FF78 = word_179354;
  strcpy((char *)&textBuffer_18FF78, (char *)((uint8_t*)players_197F98 + 3753 * a1 + 806 + 99 * a2));
  return &textBuffer_18FF78;
}
// 179354: using guessed type int16_t word_179354;
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077B28) --------------------------------------------------------
int16_t *GetPlanetName_77B28( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  FormatPlanetName_77E1F(a1, (char *)&textBuffer_18FF78, 1);
  return &textBuffer_18FF78;
}
// 18FF78: using guessed type int16_t textBuffer_18FF78;


//----- (00077B42) --------------------------------------------------------
/* vlna 89: byl to prazdny pahyl s NO-OP JUMPOUT. asm:
     push ebx / push edx / mov edx, offset word_187F78 / cwde / xor ebx, ebx
     jmp short loc_77B35   ; = telo GetPlanetName_77B28, tedy call FormatPlanetName_77E1F
                           ;   a mov eax, offset word_187F78
   Je to tedy TATAZ funkce jako GetPlanetName_77B28, jen s ebx = 0 misto 1.
   Ma REGISTROVY ARGUMENT v EAX (cwde = int16_t) a VRACI ukazatel na
   vysledny retezec - obojí IDA zahodila, takze vsech 10 volajicich
   pouzivalo neinicializovanou lokalku (viz pad ve strcpy v sub_C34F3). */
char *GetPlanetNameRaw_77B42(int16_t a1)
{
  FormatPlanetName_77E1F(a1, (char *)&textBuffer_18FF78, 0);
  return (char *)&textBuffer_18FF78;
}


//----- (00077B4E) --------------------------------------------------------
int sub_77B4E()
{
  int result; // eax
  int v1; // edx
  int16_t i; // bx
  unsigned int v3; // edx

  result = 0;
  do
  {
    v1 = (int16_t)result++;
    byte_199E44[v1] = 0;
  }
  while ( (int16_t)result < 63 );
  if ( numFleetHeads_199A02 > 0 )
  {
    for ( i = 0; i < word_199BB8; ++i )
    {
      v3 = *(int16_t *)((char *)&shipList_1975D4 + 5 * *(int16_t *)((char *)&word_197FC3 + 9 * i));
      result = SetBit_127712((int)byte_199E44, v3);
    }
  }
  return result;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197FC3: using guessed type int16_t word_197FC3;
// 199A02: using guessed type int16_t numFleetHeads_199A02;
// 199BB8: using guessed type int16_t word_199BB8;


//----- (00077BB1) --------------------------------------------------------
int sub_77BB1(int result)
{
  int16_t v1; // bx
  int16_t i; // dx

  v1 = result;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    result = 2 * v1 + ((uint8_t*)stars_19306C) + 113 * i;
    if ( *(int16_t *)(result + 84) != -1 )
      *(_WORD *)(result + 84) = -1;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00077BF1) --------------------------------------------------------
int sub_77BF1()
{
  int result; // eax
  int v1; // edx

  result = 0;
  do
  {
    v1 = (int16_t)result++;
    byte_199E05[v1] = 0;
  }
  while ( (int16_t)result < 63 );
  return result;
}


//----- (00077C07) --------------------------------------------------------
int sub_77C07( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = 113 * a1 + ((uint8_t*)stars_19306C);
  *(_WORD *)(result + 2 * a2 + 84) = -1;
  return result;
}
// 19306C: using guessed type int stars_19306C;


//----- (00077C59) --------------------------------------------------------
char sub_77C59( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 828);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077C78) --------------------------------------------------------
char sub_77C78( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 827);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077C97) --------------------------------------------------------
char sub_77C97( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 900);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077CB6) --------------------------------------------------------
char sub_77CB6( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 825);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077CD5) --------------------------------------------------------
char sub_77CD5( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 898);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077CF4) --------------------------------------------------------
char sub_77CF4( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 824);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077D13) --------------------------------------------------------
char sub_77D13( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 822);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077D32) --------------------------------------------------------
int16_t sub_77D32( int a1, int a2)
{
  _BYTE v3[100]; // [esp-64h] [ebp-70h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  qmemcpy(v3, (void *)(99 * a2 + 3753 * a1 + (uint8_t*)players_197F98 + 806), 0x63u);
  return sub_582BF(v3);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077D69) --------------------------------------------------------
int16_t sub_77D69( int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return *(_WORD *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 8 * a3 + 834);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077D8E) --------------------------------------------------------
char sub_77D8E( int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 8 * a3 + 841);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077DB2) --------------------------------------------------------
char sub_77DB2( int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 8 * a3 + 836);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077DD6) --------------------------------------------------------
char sub_77DD6( int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 8 * a3 + 838);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077DFA) --------------------------------------------------------
int16_t sub_77DFA( int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return *(_WORD *)(3753 * a1 + (uint8_t*)players_197F98 + 99 * a2 + 8 * a3 + 839);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00077E1F) --------------------------------------------------------
char FormatPlanetName_77E1F( int a1, char *a2, int a3)
{
  int16_t v3; // si
  uint8_t v4; // al
  int v5; // ebx
  char *v6; // eax
  char result; // al
  char v8[30]; // [esp+0h] [ebp-4Ah] BYREF
  char v9; // [esp+1Eh] [ebp-2Ch]
  char *v10; // [esp+C8h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v10 = a2;
  *(_WORD *)v8 = word_179354;
  v3 = planets_1930D4[a1].star;
  v4 = GetPlanetIndexInSystem_79C6B(a1);   /* vlna 125: navratova hodnota se zahazovala */
  if ( a3 )
  {
    v5 = v4;
    if ( !strcmp(off_17D5E4[v5], &unk_179356) )
      v6 = GetHString_7A990(0xA0u);
    else
      v6 = off_17D5E4[v5];
    sprintf(v8, "%s %s", (char *)(((uint8_t*)stars_19306C) + 113 * v3), v6);
  }
  else
  {
    sprintf(v8, "%s %s", (char *)(113 * v3 + ((uint8_t*)stars_19306C)), off_17D5E4[v4]);
  }
  if ( strlen(v8) > 0x1E )
    v9 = 0;
  strcpy(v10, v8);
  return result;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 179354: using guessed type int16_t word_179354;
// 17D5E4: using guessed type char *off_17D5E4[20];
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00077EED) --------------------------------------------------------
_BOOL1 sub_77EED()
{
  _BOOL1 v0; // cl
  int16_t i; // bx
  int v2; // edx
  int16_t v3; // ax

  v0 = 0;
  for ( i = 0; i < numFleetHeads_199A02 && !v0; ++i )
  {
    v2 = *(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[i]);
    if ( GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[i])) != currentPlayer_19999C )
    {
      v3 = DecodeShipLocation_78E07(ships_197F9C[v2].star);
      v0 = HasColonyAtStar_79D1C(currentPlayer_19999C, v3);
    }
  }
  return v0;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (00077F5D) --------------------------------------------------------
char sub_77F5D( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return byte_1975D8[5 * *(int16_t *)((char *)&word_197FC3 + 9 * a1)];
}
// 197FC3: using guessed type int16_t word_197FC3;


//----- (00077F73) --------------------------------------------------------
int sub_77F73( int a1)
{
  int v1; // ecx
  char v2; // dl
  int i; // eax
  int16_t v4; // bx
  int16_t v6; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 0;
  v2 = 0;
  v6 = *(int16_t *)((char *)&word_197FC3 + 9 * a1);
  for ( i = 0; (int16_t)i < numFleetHeads_199A02 && !v2; ++i )
  {
    v4 = fleetHeads_192248[(int16_t)i];
    do
    {
      if ( v4 == v6 )
      {
        v2 = 1;
        v1 = i;
      }
      else if ( v4 != -1 )
      {
        v4 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v4);
      }
    }
    while ( v4 > -1 && !v2 );
  }
  return v1;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197FC3: using guessed type int16_t word_197FC3;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (00077FE9) --------------------------------------------------------
int GetShipListOwner_77FE9( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * a1));
}
// 77FF5: using guessed type int GetShipOwner_77FF5(_DWORD);
// 1975D4: using guessed type int16_t shipList_1975D4;


//----- (00077FF5) --------------------------------------------------------
int16_t GetShipOwner_77FF5( int a1)
{
  int16_t v2; // ax
  int v3; // edx
  int v5; // edx
  char v6[200]; // [esp+0h] [ebp-C8h] BYREF

  v2 = 0;
  if ( a1 >= 0 )
  {
    if ( a1 < 500 )
    {
      v3 = ((uint8_t*)ships_197F9C) + 129 * a1;
      if ( *(char *)(v3 + 99) >= 0 )
      {
        if ( *(char *)(v3 + 99) > 15 )
          v2 = 4;
      }
      else
      {
        v2 = 3;
      }
    }
    else
    {
      v2 = 2;
    }
  }
  else
  {
    v2 = 1;
  }
  if ( v2 )
  {
    v5 = ships_197F9C[a1].owner;
    sprintf(v6, "Memory Corruption! val == %d, ship_id == %d, owner == %d stardate = %ld\n", v2, a1, v5, stardate_192FD8);
    ExitWithMessage_126487(v6, v5);
  }
  return ships_197F9C[a1].owner;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 192FD8: using guessed type int stardate_192FD8;
// 197F9C: using guessed type int ships_197F9C;


//----- (00078013) --------------------------------------------------------
int16_t GetFleetFirstShip_78013( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return *(int16_t *)((char *)&shipList_1975D4 + 5 * *(int16_t *)((char *)&word_197FC3 + 9 * a1));
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197FC3: using guessed type int16_t word_197FC3;


//----- (0007802A) --------------------------------------------------------
/* wave 183: rewritten from asm - Hex-Rays lost the ship test (undefined zf)
   and the third argument (ebx = required byte +11h of the ship, 0FFh = any).
   Collects the ids of the current player's ships from the 5-byte table
   shipList_1975D4 (id, +4 = in use). */
int BuildPlayerShipList_7802A(int a1, int a2, int a3)
{
  int16_t cnt; // cx
  int16_t i; // dx
  int16_t id; // [ebp-8h]
  char full; // [ebp-4h]
  char ok; // bl
  uint8_t *ship;

  a2 = (int16_t)a2;
  full = 0;
  memset(a1, -1, 2 * a2);
  cnt = 0;
  for ( i = 0; i < 500 && !full; ++i )
  {
    id = *(int16_t *)((char *)&shipList_1975D4 + 5 * i);
    ship = (uint8_t *)ships_197F9C + 129 * id;
    ok = (int16_t)*(int8_t *)(ship + 0x63) == currentPlayer_19999C
      && ((int16_t)a3 == 0xFF || *(uint8_t *)(ship + 0x11) == (int16_t)a3);   /* 78070..78093 */
    if ( g_orion150 && ship[0x64] == 5 )   /* 1.50 780A1: sub_169169 */
      byte_1975D8[5 * i] = 0;
    if ( byte_1975D8[5 * i] && ok )
    {
      *(int16_t *)(a1 + 2 * cnt++) = id;
      if ( cnt > 500 )
        full = 1;
    }
  }
  return cnt;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000780D3) --------------------------------------------------------
_BOOL1 sub_780D3()
{
  int16_t v0; // bx
  int16_t v1; // cx
  char v3; // [esp+0h] [ebp-8h]
  char v4; // [esp+4h] [ebp-4h]

  v4 = 0;
  v3 = 0;
  word_1999B8 = -1;
  v0 = 0;
  while ( !v3 && !v4 )
  {
    v1 = fleetHeads_192248[v0];
    do
    {
      if ( (uint16_t)GetBit_1276F0((int)byte_199E44, *(int16_t *)((char *)&shipList_1975D4 + 5 * v1)) )
      {
        v3 = 1;
        word_1999B8 = v0;
      }
      v1 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v1);
    }
    while ( v1 != -1 && !v3 );
    if ( ++v0 >= numFleetHeads_199A02 )
      v4 = 1;
  }
  return word_1999B8 > -1 && word_1999B8 < numFleetHeads_199A02;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 1999B8: using guessed type int16_t word_1999B8;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (00078182) --------------------------------------------------------
_BOOL1 sub_78182( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return (uint16_t)ships_197F9C[a1].design.type == 0;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (0007819E) --------------------------------------------------------
int sub_7819E( int a1, int a2)
{
  int v4; // esi
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v9; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 113 * a1 + ((uint8_t*)stars_19306C);
  v5 = v4 + a2;
  v9 = -1;
  v6 = -1;
  if ( *(char *)(v5 + 23) > -1 && *(char *)(v5 + 23) < 5 )
  {
    v7 = v4 + 2 * *(char *)(v5 + 23);
    LOWORD(v7) = *(_WORD *)(v7 + 74);
    v9 = v7;
  }
  if ( (int16_t)v9 > -1 && (int16_t)v9 < numPlanets_1999A2 )
  {
    HIWORD(v6) = HIWORD(planets_1930D4);
    LOWORD(v6) = (uint16_t)planets_1930D4[(int16_t)v9].colony;
  }
  if ( (int16_t)v6 == -1 || (int8_t)colonies_192B18[(int16_t)v6].owner != a2 )
  {
    sub_7862B(a1, a2, &v9);
    if ( (int16_t)v9 <= -1 || (int16_t)v9 >= numPlanets_1999A2 )
    {
      return -1;
    }
    else
    {
      HIWORD(v6) = HIWORD(planets_1930D4);
      LOWORD(v6) = (uint16_t)planets_1930D4[(int16_t)v9].colony;
    }
  }
  return v6;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0007826A) --------------------------------------------------------
char sub_7826A( int a1, int a2)
{
  char v4; // bl
  int16_t i; // dx
  int v6; // eax
  int v7; // eax
  char *v8; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v6 = stars_19306C[a1].planetIndex[i];
    if ( v6 > -1 )
    {
      v7 = planets_1930D4[v6].colony;
      if ( v7 != -1 )
      {
        v8 = (char *)(361 * v7 + (uint8_t*)colonies_192B18);
        if ( !v8[6] && (*v8 == a2 || a2 == -1) )
          ++v4;
      }
    }
  }
  return v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000782ED) --------------------------------------------------------
char sub_782ED( int a1)
{
  char v2; // dl
  int16_t i; // ax

  v2 = 0;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    if ( (int16_t)stars_19306C[i].relocateShipTo[a1] != -1 )
      ++v2;
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0007832B) --------------------------------------------------------
int sub_7832B( int a1, int a2)
{
  char v3; // dl
  int i; // eax

  v3 = 0;
  for ( i = 0; (int16_t)i < 500 && !v3; ++i )
  {
    if ( a1 == *(int16_t *)((char *)&shipList_1975D4 + 5 * (int16_t)i) )
    {
      v3 = 1;
      a2 = i;
    }
  }
  if ( v3 )
    return a2;
  else
    return -1;
}
// 1975D4: using guessed type int16_t shipList_1975D4;


//----- (0007836A) --------------------------------------------------------
/* vlna 158: VRACI hodnotu v eax - port ji mel jako `void` a vsech patnact
   volajicich cetlo neinicializovanou promennou. Pozor na `jz sub_789D4`:
   je to KONCOVY SKOK, takze se vraci navratova hodnota sub_789D4. */
int16_t GetFleetHead_7836A( int a1)
{
  if ( !numFleetHeads_199A02 )
    return 0;   /* asm `xor eax, eax` */
  if ( (int16_t)a1 > numFleetHeads_199A02 )
  {
    ResetMapFields_91A40();
    return 0;
  }
  if ( (int16_t)a1 == numFleetHeads_199A02 )
    return sub_789D4();   /* asm `jz sub_789D4` - koncovy skok */
  return fleetHeads_192248[(int16_t)a1];   /* asm `mov ax, word_18A248[eax*2]` */
}
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (00078398) --------------------------------------------------------
char sub_78398()
{
  char v0; // bl
  int16_t i; // dx
  int v2; // eax
  int16_t *v3; // eax
  int v4; // eax

  v0 = -1;
  for ( i = 0; i < 5; ++i )
  {
    v2 = *(int16_t *)(((uint8_t*)stars_19306C) + 2 * i + 74);
    if ( v2 != -1 )
    {
      v3 = (int16_t *)((uint8_t*)planets_1930D4 + 17 * v2);
      if ( *((_BYTE *)v3 + 4) == 3 )
      {
        v4 = *v3;
        if ( v4 != -1 )
          return colonies_192B18[v4].owner;
      }
    }
  }
  return v0;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000783ED) --------------------------------------------------------
int16_t sub_783ED( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return planets_1930D4[a1].orbit;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007843D) --------------------------------------------------------
char sub_7843D( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( *(char *)(a2 + 99) == a1 )
    return sub_FF6BE(a2);
  else
    return 0;
}


//----- (00078457) --------------------------------------------------------
_BOOL1 sub_78457( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return *(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + a1 + 279) == 3;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00078477) --------------------------------------------------------
int16_t *GetPlayerNameStr_78477( int a1)
{
  char v2[20]; // [esp+0h] [ebp-14h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  GetPlayerName_784A0(a1, v2);
  strcpy((char *)&textBuffer_18FF78, v2);
  return &textBuffer_18FF78;
}
// 18FF78: using guessed type int16_t textBuffer_18FF78;


//----- (000784A0) --------------------------------------------------------
char GetPlayerName_784A0( int a1, char *a2)
{
  char *v2; // edi
  char *v3; // esi
  char result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  strcpy(a2, "Human");
  if ( a1 >= 8 )
  {
    if ( a1 == 8 )
    {
      v3 = (char *)dword_192664;
      v2 = a2;
    }
    else
    {
      v2 = a2;
      v3 = (char *)dword_192630[(int16_t)(a1 + 5)];
    }
  }
  else
  {
    v2 = a2;
    v3 = (char *)(3753 * a1 + (uint8_t*)players_197F98 + 21);
  }
  strcpy(v2, v3);
  return result;
}
// 192630: using guessed type int dword_192630[];
// 192664: using guessed type int dword_192664;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000784F0) --------------------------------------------------------
int16_t sub_784F0( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return stars_19306C[a1].relocateShipTo[a2];
}
// 19306C: using guessed type int stars_19306C;


//----- (00078507) --------------------------------------------------------
void sub_78507()
{
  int16_t i; // dx
  int v1; // eax
  _BOOL1 v2; // cl
  int16_t j; // bx
  int v4; // esi
  int v5; // eax
  int v6; // eax
  int16_t *v7; // eax
  char *v8; // eax
  int16_t v9; // ax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = *(char *)(currentPlayer_19999C + ((uint8_t*)stars_19306C) + 113 * i + 23);
    v2 = 0;
    if ( v1 != -1 )
      v2 = (uint16_t)planets_1930D4[v1].colony == (uint16_t)currentPlayer_19999C;
    for ( j = 0; j < 5 && !v2; ++j )
    {
      v4 = ((uint8_t*)stars_19306C) + 113 * i;
      v5 = v4 + 2 * j;
      if ( *(int16_t *)(v5 + 74) > -1 )
      {
        v6 = *(int16_t *)(v5 + 74);
        if ( v6 > -1 )
        {
          v7 = (int16_t *)(17 * v6 + (uint8_t*)planets_1930D4);
          if ( *v7 > -1 )
          {
            v8 = (char *)((uint8_t*)colonies_192B18 + 361 * *v7);
            if ( !v8[6] )
            {
              v9 = *v8;
              if ( v9 == currentPlayer_19999C )
                *(_BYTE *)(v4 + v9 + 23) = j;
              else
                *(_BYTE *)(v4 + currentPlayer_19999C + 23) = -1;
            }
          }
        }
      }
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000785EC) --------------------------------------------------------
int RedirectAllRelocations_785EC(int result, int a2)
{
  int16_t v2; // bx
  int16_t i; // dx

  v2 = result;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    result = ((uint8_t*)stars_19306C) + 113 * i + 2 * a2;
    if ( *(int16_t *)(result + 84) != -1 )
      *(_WORD *)(result + 84) = v2;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0007862B) --------------------------------------------------------
int sub_7862B(int a1, int a2, _WORD *a3)
{
  int16_t v4; // si
  int16_t v5; // dx
  int v6; // eax
  int16_t v7; // ax
  int16_t *v8; // eax
  char *v9; // eax
  int result; // eax
  int16_t v11; // [esp+0h] [ebp-10h]
  int v12; // [esp+4h] [ebp-Ch]
  char v13; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_10 (word ptr): read as a word */
  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  v13 = 0;
  v4 = -1;
  v5 = 0;
  *a3 = -1;
  while ( v5 < 5 && !v13 )
  {
    v6 = ((uint8_t*)stars_19306C) + 113 * v11 + 2 * v5;
    v12 = ((uint8_t*)stars_19306C) + 113 * v11;
    if ( *(int16_t *)(v6 + 74) > -1 )
    {
      v7 = *(_WORD *)(v6 + 74);
      *a3 = v7;
      if ( v7 > -1 )
      {
        v8 = (int16_t *)((uint8_t*)planets_1930D4 + 17 * v7);
        if ( *v8 > -1 )
        {
          v4 = *v8;
          v9 = (char *)((uint8_t*)colonies_192B18 + 361 * *v8);
          if ( v9[6] || *v9 != a2 )
          {
            v4 = -1;
          }
          else
          {
            v13 = 1;
            *(_BYTE *)(v12 + a2 + 23) = v5;
          }
        }
      }
    }
    ++v5;
  }
  result = v4;
  if ( v4 == -1 )
    *a3 = -1;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000786E9) --------------------------------------------------------
int sub_786E9( int a1, int a2)
{
  int result; // eax
  int v3; // ebx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 361 * a1 + (uint8_t*)colonies_192B18;
  if ( !*(_BYTE *)(result + 6) )
  {
    v3 = 17 * *(int16_t *)(result + 2);
    result = 113 * *(uint8_t *)(v3 + (uint8_t*)planets_1930D4 + 2) + ((uint8_t*)stars_19306C);
    *(_BYTE *)(a2 + result + 23) = *(_BYTE *)(v3 + (uint8_t*)planets_1930D4 + 3);
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007872E) --------------------------------------------------------
int sub_7872E( int a1)
{
  int result; // eax

  if ( sub_918D5(2) )
  {
    result = a1;
    word_19C0E6[4 * a1] = *(int16_t *)((char *)&shipList_1975D4 + 5 * word_197FC3);
  }
  else
  {
    result = a1;
    word_19C0E6[4 * a1] = -1;
  }
  return result;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197FC3: using guessed type int16_t word_197FC3;
// 19C0E6: using guessed type int16_t word_19C0E6[29];


//----- (00078770) --------------------------------------------------------
int16_t sub_78770( int a1)
{
  int v2; // edx
  int16_t v3; // ax
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = word_19C0E6[4 * a1];
  UpdateStarDisplayOwners_8A4C4();
  if ( v2 > -1 && GetShipOwner_77FF5(v2) == a1 && (int8_t)ships_197F9C[v2].status < 3 )
  {
    v3 = sub_78B0E(v2);   /* wave 184: 787B2 mov word_1999B8, ax */
    word_1999B8 = v3;
  }
  else
  {
    word_1999B8 = -1;
  }
  result = word_1999B8;
  if ( word_1999B8 == -1 )
  {
    ResetMapFields_91A40();
    result = word_1992C4;
    byte_199BD5 = 0;
    word_199BD3 = word_1992C4;
  }
  return result;
}
// 197F9C: using guessed type int ships_197F9C;
// 1992C4: using guessed type int16_t word_1992C4;
// 1999B8: using guessed type int16_t word_1999B8;
// 199BD3: using guessed type int16_t word_199BD3;
// 199BD5: using guessed type char byte_199BD5;
// 19C0E6: using guessed type int16_t word_19C0E6[29];


//----- (000787EA) --------------------------------------------------------
int sub_787EA( int a1, int a2, int a3)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = 113 * a1 + ((uint8_t*)stars_19306C);
  *(_WORD *)(result + 2 * a2 + 84) = a3;
  return result;
}
// 19306C: using guessed type int stars_19306C;


//----- (00078800) --------------------------------------------------------
/* vlna 147: VRACI nalezeny index (asm: `mov ebx, eax` pri nalezeni,
   `mov eax, ebx` pred navratem). Port ji mel jako `void` a index vubec
   nesledoval, takze vsichni volajici cetli neinicializovanou promennou -
   odtud pad v sub_831B1 pri kliku na flotilu. Pozor: `for` provede `++i`
   i pri nalezeni, takze `i` ukazuje o jedna dal - proto samostatne `v5`. */
int sub_78800( int a1)
{
  int16_t v2; // cx
  int16_t i; // ax
  int16_t v4; // dx

  int16_t v5; // ebx - vlna 147: nalezeny index

  v5 = 0;
  v2 = 0;
  for ( i = 0; i < word_1999F8 && !v2; ++i )
  {
    v4 = word_1906C2[6 * i];
    if ( v4 == a1 )
    {
      v2 = 1;
      v5 = i;   /* vlna 147: asm `mov ebx, eax` */
    }
    else
    {
      while ( !v2 && v4 != -1 )
      {
        v4 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v4);
        if ( v4 == a1 )
        {
          v2 = 1;
          v5 = i;   /* vlna 147: asm `mov ebx, eax` */
        }
        else if ( v4 != -1 )
        {
          v4 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v4);
        }
      }
    }
  }
  return v5;   /* vlna 147: asm `mov eax, ebx` pred skokem na epilog */
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 1999F8: using guessed type int16_t word_1999F8;


//----- (00078879) --------------------------------------------------------
int sub_78879( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return GetShipListOwner_77FE9(word_1906C2[6 * a1]);
}
// 1906C2: using guessed type int16_t word_1906C2[];


//----- (00078889) --------------------------------------------------------
int16_t sub_78889( int a1)
{
  int16_t v1; // ax

  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  v1 = word_1906C2[6 * a1];
  if ( (uint16_t)v1 < 0x1F4u )
    return sub_788A2(v1);
  else
    return 0;
}
// 1906C2: using guessed type int16_t word_1906C2[];


//----- (000788A2) --------------------------------------------------------
int16_t sub_788A2( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return *(int16_t *)((char *)&shipList_1975D4 + 5 * a1);
}
// 1975D4: using guessed type int16_t shipList_1975D4;


//----- (000788AE) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x78BAB */
int sub_788AE(int a1)
{
  int t1;
  int t2;
  int t3;

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  t1 = ((((int16_t)(a1) * 12) & ~0xFFFF) | (uint16_t)(*(int16_t *)(intptr_t)((int)(intptr_t)(dseg + 0x186C2) /* word_1906C2 */ + ((int16_t)(a1) * 12))));
  t2 = ((((int16_t)(t1) + (int16_t)(t1) * 4) & ~0xFFFF) | (uint16_t)(*(int16_t *)(intptr_t)((int)(intptr_t)(dseg + 0x1F5D4) /* shipList_1975D4 */ + ((int16_t)(t1) + (int16_t)(t1) * 4))));
  t3 = ((((int16_t)(t2) * 129) & ~0xFFFF) | (uint16_t)(*(int *)(intptr_t)((int)(intptr_t)ships_197F9C + ((int16_t)(t2) * 129) + 101)));
  return t3;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000789D4) --------------------------------------------------------
/* vlna 158: VRACI edi. Portu chybel jak vysledek (`mov edi, esi` na zacatku,
   `mov edi, edx` ve smycce a `mov edi, esi` v zaveru), tak samotny navrat
   (`mov eax, edi` pred skokem na epilog). */
int16_t sub_789D4()
{
  int16_t v0; // si
  int16_t v1; // bx
  int16_t v2; // dx
  int16_t v3; // cx
  int16_t v4; // [esp+4h] [ebp-Ch]
  _BOOL1 v5; // [esp+8h] [ebp-8h]
  char v6; // [esp+Ch] [ebp-4h]
  int16_t v7; // edi - vlna 158: vysledek

  v0 = -1;
  v6 = 0;
  v1 = 0;
  v7 = -1;   /* vlna 158: asm `mov edi, esi` */
  v5 = numFleetHeads_199A02 < 1;
  while ( !v6 && !v5 && v1 < 500 )
  {
    if ( (int8_t)ships_197F9C[v1].status < 3 && (uint16_t)GetBit_1276F0((int)&byte_199E44, v1) )
    {
      v2 = 0;
      v4 = GetShipOwner_77FF5(v1);
      while ( v2 < numFleetHeads_199A02 && !v6 )
      {
        v3 = *(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[v2]);
        if ( v0 == -1 && GetShipOwner_77FF5(v3) == v4 )
          v0 = v2;
        if ( v3 == v1 )
        {
          v6 = 1;
          v7 = v2;   /* vlna 158: asm `mov edi, edx` */
        }
        ++v2;
      }
    }
    ++v1;
  }
  /* vlna 158: asm loc_78AA3 - tenhle zaver v portu chybel cely */
  if ( !v6 && v0 > -1 )
    v7 = v0;
  return v7;   /* asm `mov eax, edi` */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;
// 199E44: using guessed type char byte_199E44;


//----- (00078ABA) --------------------------------------------------------
int sub_78ABA( int a1)
{
  int v1; // edx
  char v2; // bl
  int result; // eax
  char v4; // bh

  v1 = 6 * a1;
  v2 = 0;
  result = 0;
  v4 = 0;
  if ( numFleetHeads_199A02 )
  {
    while ( !v2 )
    {
      if ( word_1906C2[v1] == fleetHeads_192248[(int16_t)result] )
      {
        v4 = 1;
        v2 = 1;
      }
      else
      {
        ++result;
      }
      if ( (int16_t)result >= numFleetHeads_199A02 )
        v2 = 1;
    }
    if ( !v4 )
      return -1;
  }
  return result;
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (00078B0E) --------------------------------------------------------
/* wave 184: returns esi (78B8C mov eax, esi) - the index into fleetHeads_192248 of the
   group holding ship a1, 0 if none */
int sub_78B0E( int a1)
{
  char v1; // cl
  int16_t i; // dx
  char v3; // ch
  int16_t v4; // [esp+0h] [ebp-4h]
  int v5; // esi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = 0;
  v1 = 0;
  for ( i = 0; i < numFleetHeads_199A02 && !v1; ++i )
  {
    v3 = 0;
    v4 = fleetHeads_192248[i];
    while ( !v3 )
    {
      if ( *(int16_t *)((char *)&shipList_1975D4 + 5 * v4) == (int16_t)a1 )
      {
        v3 = 1;
        v1 = 1;
        v5 = i;   /* 78B61 mov esi, edx */
      }
      else
      {
        v4 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v4);
      }
      if ( v4 == -1 )
        v3 = 1;
    }
  }
  return v5;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 199994: using guessed type int16_t numShips_199994;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (00078B93) --------------------------------------------------------
int16_t sub_78B93( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return (uint16_t)ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + 5 * a1)].star;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (00078BB2) --------------------------------------------------------
int16_t sub_78BB2( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + 5 * a1)].x;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (00078BCF) --------------------------------------------------------
int16_t sub_78BCF( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + 5 * a1)].y;
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (00078BEC) --------------------------------------------------------
int sub_78BEC( int a1)
{
  int v2; // eax
  int v3; // edx
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 129 * a1 + ((uint8_t*)ships_197F9C);
  v3 = 0;
  if ( *(int16_t *)(v2 + 101) >= 500 && *(int16_t *)(v2 + 101) < 1000 )
    return 1;
  v4 = 129 * a1 + ((uint8_t*)ships_197F9C);
  if ( *(int16_t *)(v4 + 101) < 500 )
    return 0;
  if ( *(int16_t *)(v4 + 101) >= 1000 && *(int16_t *)(v4 + 101) < numStars_19999A + 1000 )
    return 2;
  return v3;
}
// 197F9C: using guessed type int ships_197F9C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00078C5B) --------------------------------------------------------
_BOOL1 sub_78C5B( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return a1 == 4 || a1 == 5 || a1 == 6 || a1 == 7 || a1 == 10;
}


//----- (00078C94) --------------------------------------------------------
_BOOL1 sub_78C94( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return (int16_t)stars_19306C[a1].relocateShipTo[a2] != -1;
}
// 19306C: using guessed type int stars_19306C;


//----- (00078CDB) --------------------------------------------------------
int16_t sub_78CDB( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return (uint16_t)stars_19306C[a1].planetIndex[a2];
}
// 19306C: using guessed type int stars_19306C;


//----- (00078CF2) --------------------------------------------------------
int sub_78CF2( int a1)
{
  int16_t i; // ax
  _BOOL1 v3; // [esp+0h] [ebp-4h]
  int v4; // ecx

  v3 = 0;
  v4 = 0;
  for ( i = 0; i < 500 && !v3; ++i )
  {
    if ( word_1906C2[6 * i] == word_1931C2[6 * (int16_t)a1] )
    {
      v3 = 1;
      v4 = i;   /* 78D26 mov ecx, eax */
    }
  }
  return v4;   /* wave 184: 78D39 jmp 77FD6 (mov eax, ecx) */
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 1931C2: using guessed type int16_t word_1931C2[];


//----- (00078D3E) --------------------------------------------------------
int sub_78D3E( int a1)
{
  int v2; // ebx
  char v3; // cl
  int i; // eax

  v2 = 0;
  v3 = 0;
  for ( i = 0; (int16_t)i < 40 && !v3; ++i )
  {
    if ( a1 == word_17F80D[14 * (int16_t)i] )
    {
      v3 = 1;
      v2 = i;
    }
  }
  return v2;
}
// 17F80D: using guessed type int16_t word_17F80D[];


//----- (00078D71) --------------------------------------------------------
_BOOL1 sub_78D71( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return HasColonyAtStar_79D1C(a1, a2);
}


//----- (00078D86) --------------------------------------------------------
int sub_78D86(int a1)
{
  int i; // esi
  int v1 = 0; // eax
  int16_t *v2; // [esp+0h] [ebp-1Ch]
  _BYTE v3[16]; // [esp+4h] [ebp-18h] BYREF - the 16-byte record CalcFleetTravel_FF799 fills (v4, v5 = its bytes 4, 5)
  int v6; // [esp+14h] [ebp-8h]
  int v7; // [esp+18h] [ebp-4h]

  v2 = (int16_t *)(intptr_t)a1;   /* wave 184: spilled by `push eax` after enter */
  v6 = 255;
  v7 = -1;
  for ( i = 0; (int16_t)i < numStars_19999A; ++i )
  {
    if ( HasColonyAtStar_79D1C(i, currentPlayer_19999C)
      && (((int)stars_19306C[(int16_t)i].blockaded >> currentPlayer_19999C) & 1) == 0 )
    {
      CalcFleetTravel_FF799(v2, i, v3);
      if ( ((char)v3[5]) )
      {
        LOWORD(v1) = ((uint8_t)v3[4]);
        if ( ((uint8_t)v3[4]) < (int16_t)v6 )
        {
          v7 = i;
          v6 = v1;
        }
      }
    }
  }
  return v7;   /* wave 184: 78DFF mov eax, [var_4] */
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


