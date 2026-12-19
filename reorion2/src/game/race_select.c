#include <stdarg.h>
#include "orion_common.h"

/* race selection and custom race (0x58F1E - 0x5D2BB) */

//----- (00058F1E) --------------------------------------------------------
char LoadKenText_58F1E(int a1, char *a2, int a3)
{
  int v3; // ecx
  int v5; // edx
  char *v6; // eax

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v3 = a3;
  if ( a1 < 80 )
  {
    v5 = (int16_t)a1;
    v6 = aKentextLbx;
  }
  else
  {
    v5 = (int16_t)(a1 - 80);
    v6 = aKentext1Lbx;
  }
  return LoadLbxMessage_249F9(v6, v5, a2, v3);
}


//----- (00058F4A) --------------------------------------------------------
int sub_58F4A( int a1)
{
  int v1; // ebx
  int v2; // eax
  int v3; // ecx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = 3753 * a1;
  if ( g_orion150 )   /* 1.50 058F6E: sub_1E0EF1 - sub_1FBD3B sets dword_19B710 to its own table */
  {
    LbxReloadNext_126B42((int)aRacestufLbx_2, 6, mainPool_192ED4);
    Hook150_1FBD3B();
  }
  else
    dword_19B710 = (int)LbxReloadNext_126B42((int)aRacestufLbx_2, 6, mainPool_192ED4);
  sub_5B4CD((char *)(v1 + (uint8_t*)players_197F98 + 2207));
  sub_59053(0, 6, v1);
  v3 = 100;
  if ( *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 341) == 3 )
    word_19B766 += 4;
  if ( word_19B766 > 0 )
    return 10 * word_19B766 + 100;
  return v3;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19B710: using guessed type int dword_19B710;
// 19B766: using guessed type int16_t word_19B766;


//----- (00058FC3) --------------------------------------------------------
int LoadCustomRaceGraphics_58FC3(int16_t *a1)
{
  int v1; // ebx
  int v2; // ebx
  int v3; // ebx
  int v4; // ebx

  MarkBlock_1112EC(mainPool_192ED4, 1);
  v1 = mainPool_192ED4;
  dword_19B70C = (int)LbxReloadNext_126B42((int)aRaceoptLbx_0, 1, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19B70C, 2, v1, a1);
  v2 = mainPool_192ED4;
  dword_19B690 = (int)LbxReloadNext_126B42((int)aRaceoptLbx_0, 2, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19B690, 3, v2, a1);
  v3 = mainPool_192ED4;
  dword_19B6D4 = (int)LbxReloadNext_126B42((int)aRaceoptLbx_0, 3, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19B6D4, 5, v3, a1);
  v4 = mainPool_192ED4;
  dword_19B6D8 = (int)LbxReloadNext_126B42((int)aRaceoptLbx_0, 5, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19B6D8, 5, v4, a1);
  return sub_5AEF4();
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19B690: using guessed type int dword_19B690;
// 19B6D4: using guessed type int dword_19B6D4;
// 19B6D8: using guessed type int dword_19B6D8;
// 19B70C: using guessed type int dword_19B70C;


//----- (00059053) --------------------------------------------------------
void sub_59053(int a1, int a2, int a3)
{
  int16_t v3; // si
  int16_t v4; // dx
  int v5; // eax
  int16_t v6; // di
  int v7; // ecx
  int16_t v8; // dx
  int16_t v9; // bx
  int16_t v10; // dx
  int16_t v11; // di

  // PORT (vlna 73): `a3` NENI parametr - asm hned na zacatku dela `mov ebx, 0Ah`,
  // takze pocitadlo zbyvajicich piku zacina na 10. IDA jen videla, ze se cte
  // registr EBX (watcomovska pozice argumentu), a udelala z nej parametr.
  a3 = g_orion150 ? *(uint8_t *)(dseg + 0x513) : 10;   /* 1.50 5905C: call sub_F4D53 - byte_178513 */
  sub_F4D53();
  v3 = 0;
  v4 = 0;
  while ( 1 )
  {
    if ( word_19B694[v4] )
    {
      v5 = word_19B694[v4] + 3 * v4;
      v6 = *(char *)(dword_19B710 + v5 - 1);
      a3 -= v6;
      if ( *(char *)(dword_19B710 + v5 - 1) < 0 )
        v3 += v6;
    }
    if ( ++v4 >= 9 )
    {
      v7 = word_19B694[v4];
      v8 = *(char *)(v7 + dword_19B710 + 27);
      v9 = a3 - v8;
      if ( *(char *)(v7 + dword_19B710 + 27) < 0 )
        v3 += v8;
      v10 = 0;
      while ( 1 )
      {
        if ( word_19B6DC[v10] == 1 )
        {
          v11 = *(char *)(v10 + dword_19B710 + 31);
          v9 -= v11;
          if ( *(char *)(v10 + dword_19B710 + 31) < 0 )
            v3 += v11;
        }
        if ( ++v10 >= 22 )
        {
          word_19B76C = v3;
          word_19B766 = v9;
          // PORT (vlna 73): `JUMPOUT(0x5969F)` je NO-OP, takze se vnitrni
          // `while (1)` nikdy neukoncil a obrazovka vlastnosti rasy zamrzla.
          // `loc_5969F` je pritom spolecny epilog (`pop edi/esi/edx/ecx/ebx
          // / retn`), tedy proste navrat.
          return;
        }
      }
    }
  }
}
// 19B694: using guessed type int16_t word_19B694[];
// 19B6DC: using guessed type int16_t word_19B6DC[];
// 19B710: using guessed type int dword_19B710;
// 19B766: using guessed type int16_t word_19B766;
// 19B76C: using guessed type int16_t word_19B76C;


//----- (00059105) --------------------------------------------------------
int DrawCustomRacePicks_59105()
{
  int v0; // ecx
  int v1; // eax
  int v2; // eax
  int v3; // eax
  int v4; // ecx
  int v5; // ebx
  int16_t v6; // dx
  int16_t v7; // ax
  char *v8; // edi
  int v9; // edi
  int v10; // esi
  int v11; // edx
  int16_t v12; // ax
  int v13; // eax
  int v14; // esi
  int16_t v15; // di
  int16_t v16; // ax
  int16_t v17; // dx
  int16_t v18; // ax
  int v19; // ebx
  int16_t v20; // dx
  int16_t v21; // ax
  int v22; // ecx
  int16_t v23; // dx
  int v24; // edx
  int16_t v25; // di
  int16_t v26; // di
  int16_t v27; // ax
  int v28; // edi
  int v29; // esi
  int16_t v30; // dx
  int16_t v31; // ax
  int v32; // ebx
  int16_t v33; // ax
  int v34; // ecx
  int v35; // edx
  int16_t v36; // si
  int16_t v37; // si
  int16_t v38; // di
  int16_t v39; // di
  int v40; // esi
  int16_t v41; // dx
  int v42; // ebx
  int16_t v43; // ax
  char *v45; // [esp-4h] [ebp-3Ah] BYREF
  char v46[80]; // [esp+0h] [ebp-36h] BYREF
  // PORT (vlna 73): v47..v50 je JEDNO pole peti wordu (ebp+1Ah..ebp+23h) -
  // svisle souradnice peti radku (72, 147, 222, 297, 372). IDA prvni dva prvky
  // slepila do `int v47 = 9633864` (= 0x930048, tedy 72 a 147) a zbytek
  // odstepila jako v48/v49/v50. Kod se do nej pritom stejne indexuje pres
  // `*((_WORD *)&v47 + v68)`, takze bez souvisleho pole se cetly nesmysly -
  // radky obrazovky vlastnosti rasy se kreslily pres sebe.
  _WORD v47[5]; // [esp+50h] [ebp+1Ah]
  char v51[12]; // [esp+5Ch] [ebp+26h] BYREF
  _BYTE v52[8]; // [esp+68h] [ebp+32h]
  // PORT (vlna 73): v53 a v54 je rovnez jedno pole - vodorovne souradnice
  // ctyr sloupcu (80, 254, 442, 643). Videt je to na `v54[v69 - 1]`
  // a `&v54[-1]`: prvni sloupec je prave v53.
  _WORD v53[4]; // [esp+70h] [ebp+3Ah]
#define v54 (v53 + 1)
  _BYTE v55[8]; // [esp+78h] [ebp+42h] BYREF
  int v56; // [esp+80h] [ebp+4Ah]
  int v57; // [esp+84h] [ebp+4Eh]
  int v58; // [esp+88h] [ebp+52h]
  int v59; // [esp+8Ch] [ebp+56h]
  int v60; // [esp+90h] [ebp+5Ah]
  int i; // [esp+94h] [ebp+5Eh]
  int v62; // [esp+98h] [ebp+62h]
  int v63; // [esp+9Ch] [ebp+66h]
  int v64; // [esp+A0h] [ebp+6Ah]
  int v65; // [esp+A4h] [ebp+6Eh]
  int v66; // [esp+A8h] [ebp+72h]
  int v67; // [esp+ACh] [ebp+76h]
  int v68; // [esp+B0h] [ebp+7Ah]
  int v69; // [esp+B4h] [ebp+7Eh]

  v53[0] = 80;
  v54[0] = 254;
  v54[1] = 442;
  v54[2] = 643;
  v47[0] = 72;    /* vlna 73: bylo `v47 = 9633864` = 0x930048 */
  v47[1] = 147;
  v47[2] = 222;
  v47[3] = 297;
  v47[4] = 372;
  v58 = 22;
  v52[0] = -119;
  v55[0] = -111;
  v0 = 1;
  do
  {
    v1 = (int16_t)v0++;
    v52[v1] = -111;
    v55[v1] = -107;
  }
  while ( (int16_t)v0 < 8 );
  v2 = LbxCacheLoad_127C27((int)aRaceoptLbx_0, 4, lbxCachePool_193174);
  v69 = 0;
  FlicDraw_12A478(0, 0, v2);
  v68 = 0;
  v3 = LbxCacheLoad_127C27((int)aPatch13Lbx_0, 0, lbxCachePool_193174);
  v4 = 0;
  FlicDraw_12A478(131, 0, v3);
  while ( (int16_t)v4 < 36 )
  {
    SetFontStyleShadow_120CCB(4, (int)&byte_19B688);
    SetFontEffectColors_120DED(119, 0);
    v5 = dword_19B588[(int16_t)v4];
    v6 = *((_WORD *)&v47 + (int16_t)v68) - 22;
    v7 = v54[(int16_t)v69 - 1] - 22;
    v66 = 0;
    ++v4;
    Print_1212B3(v7, v6, v5);
    do
    {
      if ( word_19B714[(int16_t)v4] > 0 )
      {
        FlicSetFrame_12B753(dword_19B70C, 0);
        FlicDraw_12A478(v54[(int16_t)v69 - 1] - 20, v66 + *((_WORD *)&v47 + (int16_t)v68), dword_19B70C);
      }
      SetFontStyleShadow_120CCB(2, (int)v55);
      v46[0] = byte_178F21;
      v56 = (int16_t)v4;
      itoa(
        *(char *)(dword_19B710
                + (int16_t)v4
                - (((int16_t)v4 + 3 - (__CFSHL__(((int16_t)v4 + 3) >> 31, 2) + 4 * (((int16_t)v4 + 3) >> 31))) >> 2)),
        v51,
        10,
        v4);
      /* vlna 73: puvodne `v45 = v46; v8 = (char *)&v45 + 3;` -
         v asm lezi v45 tesne pred bufferem v46, takze &v45+4 je
         v46[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
         8 B, takze &v45+3 miri DOVNITR ukazatele. */
      v8 = (char *)v46;
      while ( *v8 )
        ++v8;
      strcpy(v8, v51);
      v9 = v56;
      v10 = (int16_t)v69;
      v11 = (int16_t)(v66 + *((_WORD *)&v47 + (int16_t)v68));
      Print_1212B3(v54[(int16_t)v69 - 1], v11, dword_19B588[v56]);
      v12 = GetStringWidth_12066F(dword_19B588[v9]);
      LOWORD(v11) = v54[v10];
      LOWORD(v9) = v54[v10 - 1] + v12;
      v13 = GetStringWidth_12066F((int)v46);
      v14 = (int16_t)v68;
      v15 = v9 - 1;
      v60 = v11 - 50 - v13;
      for ( i = v66; ; Print_1212B3(v16, i + *((_WORD *)&v47 + v14), (int)asc_178F22) )
      {
        v16 = v15;
        if ( v15 >= (int16_t)v60 - 4 )
          break;
        v15 += 4;
      }
      v17 = i + *((_WORD *)&v47 + (int16_t)v68);
      v18 = v54[(int16_t)v69] - 50;
      v66 += 13;
      ++v4;
      PrintRight_1210B7(v18, v17, (int)v46);
    }
    while ( (_WORD)v66 != 39 );
    if ( (int16_t)++v68 >= 5 )
    {
      v68 = 0;
      ++v69;
    }
  }
  SetFontStyleShadow_120CCB(4, (int)&byte_19B688);
  SetFontEffectColors_120DED(119, 0);
  v19 = dword_19B588[(int16_t)v4];
  v20 = *((_WORD *)&v47 + (int16_t)v68) - 22;
  v21 = v54[(int16_t)v69 - 1] - 22;
  v65 = 0;
  v22 = v4 + 1;
  Print_1212B3(v21, v20, v19);
  do
  {
    FlicSetFrame_12B753(dword_19B70C, 0);
    v23 = v65 + *((_WORD *)&v47 + (int16_t)v68);
    v56 = 2 * (int16_t)v69;
    FlicDraw_12A478(*(_WORD *)((char *)&v54[-1] + v56) - 20, v23, dword_19B70C);
    SetFontStyleShadow_120CCB(2, (int)v55);
    v57 = (int16_t)v22;
    itoa(
      *(char *)(dword_19B710
              + (int16_t)v22
              - (((int16_t)v22 + 3 - (__CFSHL__(((int16_t)v22 + 3) >> 31, 2) + 4 * (((int16_t)v22 + 3) >> 31))) >> 2)),
      v51,
      10,
      v22);
    v45 = v46;
    strcpy(v46, v51);
    v24 = v56;
    v25 = *(_WORD *)((char *)&v54[-1] + v24) + GetStringWidth_12066F(dword_19B588[v57]);
    LOWORD(v24) = *(_WORD *)((char *)v54 + v24);
    v26 = v25 - 1;
    v59 = v24 - 50 - GetStringWidth_12066F((int)v46);
    v62 = v65;
    while ( v26 < (int16_t)v59 - 4 )
    {
      v27 = v26;
      v26 += 4;
      Print_1212B3(v27, v62 + *((_WORD *)&v47 + (int16_t)v68), (int)asc_178F22);
    }
    v28 = (int16_t)v68;
    v29 = (int16_t)v69;
    Print_1212B3(v54[(int16_t)v69 - 1], v62 + *((_WORD *)&v47 + (int16_t)v68), dword_19B588[(int16_t)v22]);
    v30 = v62 + *((_WORD *)&v47 + v28);
    v31 = v54[v29];
    v65 += 13;
    ++v22;
    PrintRight_1210B7(v31 - 50, v30, (int)v46);
  }
  while ( (_WORD)v65 != 52 );
  SetFontStyleShadow_120CCB(4, (int)&byte_19B688);
  SetFontEffectColors_120DED(119, 0);
  v32 = dword_19B588[(int16_t)v22];
  v33 = v54[(int16_t)++v69 - 1] - 22;
  v63 = 0;
  Print_1212B3(v33, v47[0] - 22, v32);
  v34 = v22 + 1;
  v67 = v47[0];
  while ( (int16_t)v34 < 64 )
  {
    v64 = 0;
    while ( (int16_t)v64 < *((int16_t *)&v58 + (int16_t)v63) )
    {
      FlicSetFrame_12B753(dword_19B70C, 0);
      v57 = 2 * (int16_t)v69;
      FlicDraw_12A478(*(_WORD *)((char *)&v54[-1] + v57) - 20, v67, dword_19B70C);
      SetFontStyleShadow_120CCB(2, (int)v55);
      v56 = (int16_t)v34;
      itoa(*(char *)((int16_t)v34 + dword_19B710 - 11), v51, 10, v34);
      v45 = v46;
      strcpy(v46, v51);
      v35 = v57;
      v36 = *(_WORD *)((char *)&v54[-1] + v35) + GetStringWidth_12066F(dword_19B588[v56]);
      LOWORD(v35) = *(_WORD *)((char *)v54 + v35);
      v37 = v36 - 1;
      v38 = v35 - 50 - GetStringWidth_12066F((int)v46);
      while ( v37 < v38 - 4 )
      {
        Print_1212B3(v37, v67, (int)asc_178F22);
        v37 += 4;
      }
      v39 = v67;
      v40 = (int16_t)v69;
      ++v64;
      v41 = v67;
      v42 = dword_19B588[(int16_t)v34];
      v43 = v54[(int16_t)v69 - 1];
      v67 += 16;
      Print_1212B3(v43, v41, v42);
      ++v34;
      PrintRight_1210B7(v54[v40] - 50, v39, (int)v46);
    }
    v67 += 9;
    ++v63;
  }
  return SetFontStyleShadow_120CCB(4, (int)&byte_19B688);
}
#undef v54   /* vlna 73 */
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 178F21: using guessed type char byte_178F21;
// 193174: using guessed type int lbxCachePool_193174;
// 19B588: using guessed type int dword_19B588[64];
// 19B688: using guessed type char byte_19B688;
// 19B70C: using guessed type int dword_19B70C;
// 19B710: using guessed type int dword_19B710;
// 19B714: using guessed type int16_t word_19B714[41];


//----- (000596A5) --------------------------------------------------------
void DrawCustomRaceScreen_596A5()
{
  int v0; // ecx
  int v1; // eax
  int16_t v2; // ax
  char *v3; // ebx
  int v4; // ecx
  int v5; // esi
  int v6; // eax
  int v7; // esi
  int16_t v8; // di
  int16_t v9; // dx
  int16_t v10; // ax
  char *v11; // edx
  char *v12; // edi
  int v13; // edi
  int v14; // esi
  int v15; // edx
  int16_t v16; // ax
  int16_t v17; // di
  int16_t v18; // ax
  int v19; // ecx
  int v20; // eax
  char *v21; // ebx
  int16_t v22; // dx
  int16_t v23; // ax
  int v24; // ebx
  char *v25; // edx
  char *v26; // edx
  int v27; // esi
  int16_t v28; // ax
  int16_t v29; // di
  int v30; // eax
  int v31; // esi
  int16_t v32; // di
  int16_t v33; // ax
  int v34; // esi
  int v35; // edi
  int v36; // ecx
  int v37; // esi
  int16_t v38; // dx
  int16_t v39; // ax
  int v40; // ebx
  char *v41; // eax
  char *v42; // edx
  int v43; // esi
  int16_t v44; // ax
  int16_t v45; // dx
  int16_t v46; // di
  int16_t v47; // si
  int16_t v48; // di
  int v49; // esi
  char *v50; // [esp-4h] [ebp-46h] BYREF
  char v51[80]; // [esp+0h] [ebp-42h] BYREF
  char v52[12]; // [esp+50h] [ebp+Eh] BYREF
  // PORT (vlna 73): stejne jako v DrawCustomRacePicks_59105 - v53..v56 je jedno pole peti
  // wordu se svislymi souradnicemi radku (72, 147, 222, 297, 372).
  _WORD v53[5]; // [esp+5Ch] [ebp+1Ah]
  _BYTE v57[8]; // [esp+68h] [ebp+26h] BYREF
  // PORT (vlna 73): a v58 + v59 je pole ctyr vodorovnych souradnic sloupcu.
  _WORD v58[4]; // [esp+70h] [ebp+2Eh]
#define v59 (v58 + 1)
  _BYTE v60[8]; // [esp+78h] [ebp+36h]
  int v61; // [esp+80h] [ebp+3Eh]
  char *v62; // [esp+84h] [ebp+42h]
  int v63; // [esp+88h] [ebp+46h]
  int v64; // [esp+8Ch] [ebp+4Ah]
  int v65; // [esp+90h] [ebp+4Eh]
  char *v66; // [esp+94h] [ebp+52h]
  int v67; // [esp+98h] [ebp+56h]
  int v68; // [esp+9Ch] [ebp+5Ah]
  int v69; // [esp+A0h] [ebp+5Eh]
  int v70; // [esp+A4h] [ebp+62h]
  int v71; // [esp+A8h] [ebp+66h]
  int v72; // [esp+ACh] [ebp+6Ah]
  int v73; // [esp+B0h] [ebp+6Eh]
  int v74; // [esp+B4h] [ebp+72h]
  int v75; // [esp+B8h] [ebp+76h]
  int v76; // [esp+BCh] [ebp+7Ah]
  int i; // [esp+C0h] [ebp+7Eh]

  v58[0] = 80;
  v59[0] = 254;
  v59[1] = 442;
  v59[2] = 643;
  v53[0] = 72;    /* vlna 73: bylo `v53 = 9633864` = 0x930048 */
  v53[1] = 147;
  v53[2] = 222;
  v53[3] = 297;
  v53[4] = 372;
  v76 = 22;
  v57[0] = -119;
  v60[0] = -111;
  v0 = 1;
  do
  {
    v1 = (int16_t)v0++;
    v57[v1] = -111;
    v60[v1] = -107;
  }
  while ( (int16_t)v0 < 8 );
  SetFontStyleShadow_120CCB(3, (int)&byte_19B688);
  SetFontEffectColors_120DED(119, 0);
  PrintNumberRight_121153(303, 449, word_19B766, v0);
  v2 = 10 * word_19B766 + 100;
  if ( v2 < 0 )
    v2 = 0;
  v73 = 0;
  v72 = 0;
  PrintNumberRight_121153(439, 449, v2, v0);
  v3 = asc_178F24;
  v4 = 0;
  PrintRight_1210B7(453, 449, (int)asc_178F24);
LABEL_43:
  if ( (int16_t)v4 >= 36 )
  {
    v70 = 0;
    v67 = 0;
    v19 = v4 + 1;
    while ( 1 )
    {
      LOWORD(v3) = *(char *)(dword_19B710
                           + (int16_t)v19
                           - (((int16_t)v19
                             + 3
                             - (__CFSHL__(((int16_t)v19 + 3) >> 31, 2)
                              + 4 * (((int16_t)v19 + 3) >> 31))) >> 2));
      v20 = word_19B6A6;
      LOWORD(v20) = *(char *)(dword_19B710 + word_19B6A6 + 27);
      v21 = &v3[-v20];
      v66 = v21;
      if ( word_19B714[(int16_t)v19] >= 0
        && (word_19B766 - (int16_t)v21 >= 0 || word_19B6A6 == (_WORD)v70)
        && (word_19B76C
          + *(char *)(dword_19B710
                    + (int16_t)v19
                    - (((int16_t)v19 + 3 - (__CFSHL__(((int16_t)v19 + 3) >> 31, 2) + 4 * (((int16_t)v19 + 3) >> 31))) >> 2)) >= -10
         || word_19B6A6 == (_WORD)v70) )
      {
        if ( word_19B6A6 != (_WORD)v70 )
          goto LABEL_54;
        FlicSetFrame_12B753(dword_19B70C, 1);
        v22 = v67 + *((_WORD *)&v53 + (int16_t)v72);
        v23 = v59[(int16_t)v73 - 1] - 20;
        v24 = dword_19B70C;
      }
      else
      {
        v22 = v67 + *((_WORD *)&v53 + (int16_t)v72);
        v23 = v59[(int16_t)v73 - 1] - 20;
        v24 = dword_19B6D8;
      }
      FlicDraw_12A478(v23, v22, v24);
LABEL_54:
      if ( word_19B6A6 == (_WORD)v70
        || (v3 = (char *)((int16_t)v19
                        - (((int16_t)v19 + 3 - (__CFSHL__(((int16_t)v19 + 3) >> 31, 2) + 4 * (((int16_t)v19 + 3) >> 31))) >> 2)),
            word_19B76C + v3[dword_19B710] < -10)
        || word_19B766 - (int16_t)v66 < 0 )
      {
        if ( word_19B6A6 == (_WORD)v70 )
          v25 = &byte_19B688;
        else
          v25 = v57;
        SetFontStyleShadow_120CCB(2, (int)v25);
        v61 = (int16_t)v19;
        v26 = v52;
        itoa(
          *(char *)(dword_19B710
                  + (int16_t)v19
                  - (((int16_t)v19 + 3 - (__CFSHL__(((int16_t)v19 + 3) >> 31, 2) + 4 * (((int16_t)v19 + 3) >> 31))) >> 2)),
          v52,
          10,
          v19);
        v50 = v51;
        strcpy(v51, v52);
        v27 = (int16_t)v73;
        v28 = GetStringWidth_12066F(dword_19B588[v61]);
        LOWORD(v26) = v59[v27];
        v29 = v59[v27 - 1] + v28;
        v30 = GetStringWidth_12066F((int)v51);
        v31 = (int16_t)v72;
        v32 = v29 - 1;
        v62 = &v26[-v30 - 50];
        for ( i = v67; ; Print_1212B3(v33, i + *((_WORD *)&v53 + v31), (int)asc_178F22) )
        {
          v33 = v32;
          if ( v32 >= (int16_t)v62 - 4 )
            break;
          v32 += 4;
        }
        v34 = (int16_t)v72;
        v35 = (int16_t)v73;
        Print_1212B3(v59[(int16_t)v73 - 1], i + *((_WORD *)&v53 + (int16_t)v72), dword_19B588[(int16_t)v19]);
        v3 = v51;
        PrintRight_1210B7(v59[v35] - 50, i + *((_WORD *)&v53 + v34), (int)v51);
      }
      v67 += 13;
      ++v70;
      ++v19;
      if ( (int16_t)v70 >= 4 )
      {
        v64 = 0;
        v75 = 0;
        ++v73;
        v36 = v19 + 1;
        v69 = v53[0];
        while ( 1 )
        {
          if ( (int16_t)v36 >= 64 )
          {
            // PORT (vlna 73): `JUMPOUT(0x59689)` je NO-OP, takze se prekreslovaci
            // funkce obrazovky vlastnosti rasy nikdy neukoncila. `loc_59689` je
            // `mov edx, offset byte_193688 / mov eax, 4 / call SetFontStyleShadow_120CCB` a hned
            // za nim `loc_59698` = epilog (`lea esp, [ebp+82h] / pop ebp / pop
            // edi/esi/edx/ecx/ebx / retn`), tedy zavolat a vratit se.
            SetFontStyleShadow_120CCB(4, (int)&byte_19B688);
            return;
          }
          v65 = 0;
          while ( (int16_t)v65 < *((int16_t *)&v76 + (int16_t)v64) )
          {
            v37 = (int16_t)v75;
            if ( word_19B6DC[v37] == 1 )
            {
              FlicSetFrame_12B753(dword_19B70C, 1);
              v38 = v69;
              v39 = v59[(int16_t)v73 - 1] - 20;
              v40 = dword_19B70C;
LABEL_73:
              FlicDraw_12A478(v39, v38, v40);
              goto LABEL_74;
            }
            LOWORD(v41) = sub_5AF69((int16_t)v65);
            v66 = v41;
            if ( word_19B6A8[v37] < 0
              || word_19B766 - (int16_t)v41 < 0
              || word_19B76C + *(char *)(dword_19B710 + (int16_t)v36 - 11) < -10 )
            {
              v38 = v69;
              v39 = v59[(int16_t)v73 - 1] - 20;
              v40 = dword_19B6D8;
              goto LABEL_73;
            }
LABEL_74:
            if ( word_19B6DC[(int16_t)v75] == 1
              || word_19B76C + *(char *)((int16_t)v36 + dword_19B710 - 11) < -10
              || word_19B766 - (int16_t)v66 < 0
              || word_19B6A8[(int16_t)v75] < 0 )
            {
              if ( word_19B6DC[(int16_t)v75] == 1 )
                v42 = &byte_19B688;
              else
                v42 = v57;
              SetFontStyleShadow_120CCB(2, (int)v42);
              v61 = (int16_t)v36;
              itoa(*(char *)((int16_t)v36 + dword_19B710 - 11), v52, 10, v36);
              v50 = v51;
              strcpy(v51, v52);
              v43 = (int16_t)v73;
              v44 = GetStringWidth_12066F(dword_19B588[v61]);
              v45 = v59[v43];
              v46 = v59[v43 - 1] + v44 - 1;
              v47 = v45 - 50 - GetStringWidth_12066F((int)v51);
              while ( v46 < v47 - 4 )
              {
                Print_1212B3(v46, v69, (int)asc_178F22);
                v46 += 4;
              }
              v48 = v69;
              v49 = (int16_t)v73;
              Print_1212B3(v59[(int16_t)v73 - 1], v69, dword_19B588[(int16_t)v36]);
              PrintRight_1210B7(v59[v49] - 50, v48, (int)v51);
            }
            v69 += 16;
            ++v75;
            ++v65;
            ++v36;
          }
          v69 += 9;
          ++v64;
        }
      }
    }
  }
  v71 = 0;
  v68 = 0;
  ++v4;
  while ( 1 )
  {
    v5 = (int)((int16_t)v4
             - (__CFSHL__((uint64_t)(int16_t)v4 >> 32, 2)
              + 4 * ((uint64_t)(int16_t)v4 >> 32))) >> 2;
    v6 = v5;
    v7 = 3 * v5;
    if ( word_19B694[v6] )
      v8 = *(char *)(dword_19B710 + v7 + (int16_t)v71) - *(char *)(dword_19B710 + v7 + word_19B694[v6] - 1);
    else
      v8 = *(char *)(dword_19B710 + v7 + (int16_t)v71);
    if ( (word_19B714[(int16_t)v4] > 0
       || word_19B694[(int)((int16_t)v4
                          - (__CFSHL__((uint64_t)(int16_t)v4 >> 32, 2)
                           + 4 * ((uint64_t)(int16_t)v4 >> 32))) >> 2]
        - 1 == (int16_t)v71)
      && (word_19B766 - v8 >= 0
       || word_19B694[(int)((int16_t)v4
                          - (__CFSHL__((uint64_t)(int16_t)v4 >> 32, 2)
                           + 4 * ((uint64_t)(int16_t)v4 >> 32))) >> 2]
        - 1 == (int16_t)v71)
      && (word_19B76C
        + *(char *)((int16_t)v4
                  - (((int16_t)v4 + 3 - (__CFSHL__(((int16_t)v4 + 3) >> 31, 2) + 4 * (((int16_t)v4 + 3) >> 31))) >> 2)
                  + dword_19B710) >= -10
       || word_19B694[(int)((int16_t)v4
                          - (__CFSHL__((uint64_t)(int16_t)v4 >> 32, 2)
                           + 4 * ((uint64_t)(int16_t)v4 >> 32))) >> 2]
        - 1 == (int16_t)v71) )
    {
      if ( word_19B694[(int)((int16_t)v4
                           - (__CFSHL__((uint64_t)(int16_t)v4 >> 32, 2)
                            + 4 * ((uint64_t)(int16_t)v4 >> 32))) >> 2]
         - 1 != (int16_t)v71 )
        goto LABEL_20;
      FlicSetFrame_12B753(dword_19B70C, 1);
      v9 = v68 + *((_WORD *)&v53 + (int16_t)v72);
      v10 = v59[(int16_t)v73 - 1] - 20;
      v3 = (char *)dword_19B70C;
    }
    else
    {
      v9 = v68 + *((_WORD *)&v53 + (int16_t)v72);
      v10 = v59[(int16_t)v73 - 1] - 20;
      v3 = (char *)dword_19B6D8;
    }
    FlicDraw_12A478(v10, v9, (int)v3);
LABEL_20:
    if ( (int16_t)v4 >= 4 && (int16_t)v4 < 8 && word_19B6EE == 1 )
    {
      HIWORD(v3) = HIWORD(dword_19B6D8);
      FlicDraw_12A478(v59[(int16_t)v73 - 1] - 20, v68 + *((_WORD *)&v53 + (int16_t)v72), dword_19B6D8);
    }
    if ( word_19B694[(int)((int16_t)v4
                         - (__CFSHL__((uint64_t)(int16_t)v4 >> 32, 2)
                          + 4 * ((uint64_t)(int16_t)v4 >> 32))) >> 2]
       - 1 == (int16_t)v71
      || *(char *)(dword_19B710
                 + (int16_t)v4
                 - (((int16_t)v4 + 3 - (__CFSHL__(((int16_t)v4 + 3) >> 31, 2) + 4 * (((int16_t)v4 + 3) >> 31))) >> 2))
       + word_19B76C < -10
      || word_19B766 - v8 < 0
      || (int16_t)v4 >= 4 && (int16_t)v4 < 8 && word_19B6EE == 1
      || word_19B714[(int16_t)v4] == -1000 )
    {
      if ( word_19B694[(int)((int16_t)v4
                           - (__CFSHL__((uint64_t)(int16_t)v4 >> 32, 2)
                            + 4 * ((uint64_t)(int16_t)v4 >> 32))) >> 2]
         - 1 == (int16_t)v71 )
        v11 = &byte_19B688;
      else
        v11 = v57;
      SetFontStyleShadow_120CCB(2, (int)v11);
      v51[0] = byte_178F21;
      v61 = (int16_t)v4;
      itoa(
        *(char *)(dword_19B710
                + (int16_t)v4
                - (((int16_t)v4 + 3 - (__CFSHL__(((int16_t)v4 + 3) >> 31, 2) + 4 * (((int16_t)v4 + 3) >> 31))) >> 2)),
        v52,
        10,
        v4);
      /* vlna 73: puvodne `v50 = v51; v12 = (char *)&v50 + 3;` -
         v asm lezi v50 tesne pred bufferem v51, takze &v50+4 je
         v51[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
         8 B, takze &v50+3 miri DOVNITR ukazatele. */
      v12 = (char *)v51;
      while ( *v12 )
        ++v12;
      strcpy(v12, v52);
      v13 = v61;
      v14 = (int16_t)v73;
      v15 = (int16_t)(v68 + *((_WORD *)&v53 + (int16_t)v72));
      Print_1212B3(v59[(int16_t)v73 - 1], v15, dword_19B588[v61]);
      v16 = GetStringWidth_12066F(dword_19B588[v13]);
      LOWORD(v15) = v59[v14];
      v17 = v59[v14 - 1] + v16 - 1;
      v63 = v15 - 50 - GetStringWidth_12066F((int)v51);
      v74 = v68;
      while ( v17 < (int16_t)v63 - 4 )
      {
        v18 = v17;
        v17 += 4;
        Print_1212B3(v18, v74 + *((_WORD *)&v53 + (int16_t)v72), (int)asc_178F22);
      }
      v3 = v51;
      PrintRight_1210B7(v59[(int16_t)v73] - 50, v74 + *((_WORD *)&v53 + (int16_t)v72), (int)v51);
    }
    v68 += 13;
    ++v71;
    ++v4;
    if ( (int16_t)v71 >= 3 )
    {
      if ( (int16_t)++v72 >= 5 )
      {
        v72 = 0;
        ++v73;
      }
      goto LABEL_43;
    }
  }
}
#undef v59   /* vlna 73 */
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 178F21: using guessed type char byte_178F21;
// 19B588: using guessed type int dword_19B588[64];
// 19B688: using guessed type char byte_19B688;
// 19B694: using guessed type int16_t word_19B694[];
// 19B6A6: using guessed type int16_t word_19B6A6;
// 19B6A8: using guessed type int16_t word_19B6A8[16];
// 19B6D8: using guessed type int dword_19B6D8;
// 19B6DC: using guessed type int16_t word_19B6DC[];
// 19B6EE: using guessed type int16_t word_19B6EE;
// 19B70C: using guessed type int dword_19B70C;
// 19B710: using guessed type int dword_19B710;
// 19B714: using guessed type int16_t word_19B714[41];
// 19B766: using guessed type int16_t word_19B766;
// 19B76C: using guessed type int16_t word_19B76C;


//----- (00059FA1) --------------------------------------------------------
int sub_59FA1()
{
  int v0; // ecx
  int v1; // ebx
  int v2; // edx
  int v3; // eax

  word_192C80[0] = 443;
  word_192C82[0] = 54;
  word_192C84[0] = 49;
  word_192C86[0] = 209;
  word_192C88[0] = 111;
  word_192C8A = 444;
  word_192C8C = 54;
  word_192C8E = 123;
  word_192C90 = 209;
  word_192C92 = 185;
  word_192C94 = 445;
  word_192C96 = 54;
  word_192C98 = 197;
  word_192C9A = 208;
  word_192C9C = 259;
  word_192C9E = 446;
  word_192CA0 = 54;
  word_192CA2 = 271;
  word_192CA4 = 208;
  word_192CA6 = 333;
  word_192CA8 = 447;
  word_192CAA = 54;
  word_192CAC = 345;
  word_192CAE = 208;
  word_192CB0 = 411;
  word_192CB2 = 448;
  word_192CB4 = 229;
  word_192CB6 = 49;
  word_192CB8 = 395;
  word_192CBA = 112;
  word_192CBC = 449;
  word_192CBE = 229;
  word_192CC0 = 123;
  word_192CC2 = 395;
  word_192CC4 = 186;
  word_192CC6 = 450;
  word_192CC8 = 229;
  word_192CCA = 197;
  word_192CCC = 395;
  word_192CCE = 260;
  word_192CD0 = 451;
  word_192CD2 = 229;
  word_192CD4 = 271;
  word_192CD6 = 395;
  word_192CD8 = 334;
  word_192CDA = 452;
  word_192CE4 = 453;
  word_192CEE = 454;
  word_192CF8 = 455;
  word_192D02 = 456;
  word_192D0C = 457;
  word_192D16 = 458;
  word_192D20 = 459;
  word_192D2A = 460;
  word_192D34 = 461;
  word_192D3E = 462;
  word_192D48 = 463;
  word_192D52 = 464;
  word_192D5C = 465;
  word_192D66 = 466;
  word_192D70 = 467;
  word_192D7A = 468;
  word_192D84 = 469;
  word_192D8E = 470;
  word_192D98 = 471;
  word_192DA2 = 472;
  word_192DAC = 473;
  v0 = 81;
  v1 = 72;
  v2 = 0;
  do
  {
    v3 = 5 * ((int16_t)v2 + 9);
    word_192C82[v3] = 422;
    word_192C86[v3] = 594;
    word_192C84[v3] = v1;
    ++v2;
    word_192C88[v3] = v0;
    v0 += 16;
    v1 += 16;
  }
  while ( (int16_t)v2 < 22 );
  word_192DB6 = 479;
  word_192DB8 = 190;
  word_192DBA = 442;
  word_192DBC = 309;
  word_192DBE = 464;
  word_192DC0 = 480;
  word_192DC2 = 326;
  word_192DC4 = 442;
  word_192DC6 = 457;
  word_192DC8 = 465;
  word_192DCA = 478;
  word_192DCC = 73;
  word_192DCE = 446;
  word_192DD0 = 146;
  word_192DD2 = 471;
  word_192DD4 = 481;
  word_192DD6 = 504;
  word_192DD8 = 447;
  word_192DDA = 574;
  word_192DDC = 470;
  word_192DDE = 474;
  word_192DE0 = 227;
  word_192DE2 = 371;
  word_192DE4 = 398;
  word_192DE6 = 382;
  word_192DE8 = 475;
  word_192DEA = 227;
  word_192DEC = 384;
  word_192DEE = 398;
  word_192DF0 = 395;
  word_192DF2 = 476;
  word_192DF4 = 227;
  word_192DF6 = 397;
  word_192DF8 = 398;
  word_192DFA = 408;
  word_192DFC = 477;
  word_192DFE = 227;
  word_192E00 = 410;
  word_192E02 = 398;
  word_192E04 = 421;
  return SetHelpList_1196B8((int)word_192C80, 39);
}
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
// 192CC6: using guessed type int16_t word_192CC6;
// 192CC8: using guessed type int16_t word_192CC8;
// 192CCA: using guessed type int16_t word_192CCA;
// 192CCC: using guessed type int16_t word_192CCC;
// 192CCE: using guessed type int16_t word_192CCE;
// 192CD0: using guessed type int16_t word_192CD0;
// 192CD2: using guessed type int16_t word_192CD2;
// 192CD4: using guessed type int16_t word_192CD4;
// 192CD6: using guessed type int16_t word_192CD6;
// 192CD8: using guessed type int16_t word_192CD8;
// 192CDA: using guessed type int16_t word_192CDA;
// 192CE4: using guessed type int16_t word_192CE4;
// 192CEE: using guessed type int16_t word_192CEE;
// 192CF8: using guessed type int16_t word_192CF8;
// 192D02: using guessed type int16_t word_192D02;
// 192D0C: using guessed type int16_t word_192D0C;
// 192D16: using guessed type int16_t word_192D16;
// 192D20: using guessed type int16_t word_192D20;
// 192D2A: using guessed type int16_t word_192D2A;
// 192D34: using guessed type int16_t word_192D34;
// 192D3E: using guessed type int16_t word_192D3E;
// 192D48: using guessed type int16_t word_192D48;
// 192D52: using guessed type int16_t word_192D52;
// 192D5C: using guessed type int16_t word_192D5C;
// 192D66: using guessed type int16_t word_192D66;
// 192D70: using guessed type int16_t word_192D70;
// 192D7A: using guessed type int16_t word_192D7A;
// 192D84: using guessed type int16_t word_192D84;
// 192D8E: using guessed type int16_t word_192D8E;
// 192D98: using guessed type int16_t word_192D98;
// 192DA2: using guessed type int16_t word_192DA2;
// 192DAC: using guessed type int16_t word_192DAC;
// 192DB6: using guessed type int16_t word_192DB6;
// 192DB8: using guessed type int16_t word_192DB8;
// 192DBA: using guessed type int16_t word_192DBA;
// 192DBC: using guessed type int16_t word_192DBC;
// 192DBE: using guessed type int16_t word_192DBE;
// 192DC0: using guessed type int16_t word_192DC0;
// 192DC2: using guessed type int16_t word_192DC2;
// 192DC4: using guessed type int16_t word_192DC4;
// 192DC6: using guessed type int16_t word_192DC6;
// 192DC8: using guessed type int16_t word_192DC8;
// 192DCA: using guessed type int16_t word_192DCA;
// 192DCC: using guessed type int16_t word_192DCC;
// 192DCE: using guessed type int16_t word_192DCE;
// 192DD0: using guessed type int16_t word_192DD0;
// 192DD2: using guessed type int16_t word_192DD2;
// 192DD4: using guessed type int16_t word_192DD4;
// 192DD6: using guessed type int16_t word_192DD6;
// 192DD8: using guessed type int16_t word_192DD8;
// 192DDA: using guessed type int16_t word_192DDA;
// 192DDC: using guessed type int16_t word_192DDC;
// 192DDE: using guessed type int16_t word_192DDE;
// 192DE0: using guessed type int16_t word_192DE0;
// 192DE2: using guessed type int16_t word_192DE2;
// 192DE4: using guessed type int16_t word_192DE4;
// 192DE6: using guessed type int16_t word_192DE6;
// 192DE8: using guessed type int16_t word_192DE8;
// 192DEA: using guessed type int16_t word_192DEA;
// 192DEC: using guessed type int16_t word_192DEC;
// 192DEE: using guessed type int16_t word_192DEE;
// 192DF0: using guessed type int16_t word_192DF0;
// 192DF2: using guessed type int16_t word_192DF2;
// 192DF4: using guessed type int16_t word_192DF4;
// 192DF6: using guessed type int16_t word_192DF6;
// 192DF8: using guessed type int16_t word_192DF8;
// 192DFA: using guessed type int16_t word_192DFA;
// 192DFC: using guessed type int16_t word_192DFC;
// 192DFE: using guessed type int16_t word_192DFE;
// 192E00: using guessed type int16_t word_192E00;
// 192E02: using guessed type int16_t word_192E02;
// 192E04: using guessed type int16_t word_192E04;


//----- (0005A3BC) --------------------------------------------------------
// PORT (vlna 70): funkce VRACI HODNOTU (v asm dva vystupy: `xor eax,eax` a
// `mov eax, 1`, oba pak `jmp loc_59698` = sdileny epilog). Dekompilator ji
// otypoval jako `void` a oba volajici pak testovali NEINICIALIZOVANY lokal
// (`v29`), takze se po vyberu rasy nahodne bralo "uz je vybrana" misto
// pokracovani na obrazovku custom race.
int CustomRaceScreen_5A3BC(int a1, int a2, int a3, int a4)
{
  char *v4; // esi
  int v5; // eax
  int v6; // eax
  int v7; // ebx
  char *v8; // edx
  int v9; // ebx
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int16_t *v13; // eax
  int16_t *v14; // edi
  int16_t v15; // si
  int v16; // eax
  int v17; // eax
  int16_t v18; // bx
  int v19; // ecx
  int v20; // eax
  int v21; // eax
  int v22; // esi
  int16_t v23; // bx
  int v24; // eax
  int16_t i; // si
  _BOOL1 v26; // zf
  int v27; // eax
  int v28; // eax
  int v29; // esi
  int v30; // eax
  int v31; // eax
  int v32; // ebx
  int v33; // eax
  int v34; // eax
  int v35; // eax
  int16_t v36; // si
  int v37; // eax
  int v38; // ebx
  void *v39; // eax
  int16_t v40; // ax
  int v41; // eax
  char *v42; // edi
  int v43; // eax
  int v44; // eax
  int v45; // [esp+0h] [ebp-Eh]
  int16_t *v46; // [esp+0h] [ebp-Eh]
  char v47[128]; // [esp+4h] [ebp-Ah] BYREF - 98 B in the frame, but LoadKenText_58F1E writes up to 120 (into v48 there)
  _BYTE v48[6]; // [esp+66h] [ebp+58h]
  int16_t *v48ptr;   /* vlna 75: puvodne *(int16_t **)&v48[2] */
  char *v49; // [esp+6Ch] [ebp+5Eh]
  int v50; // [esp+70h] [ebp+62h]
  int v51; // [esp+74h] [ebp+66h]
  char *v52; // [esp+78h] [ebp+6Ah]
  void *v53; // [esp+7Ch] [ebp+6Eh]
  void *v54; // [esp+80h] [ebp+72h]
  int v55; // [esp+84h] [ebp+76h]
  char *v56; // [esp+88h] [ebp+7Ah]
  int v57; // [esp+8Ch] [ebp+7Eh]

  // PORT (vlna 73): `v45` je SPILLNUTY REGISTROVY ARGUMENT, ne neinicializovana
  // lokalka. Asm dela `enter 8Ch,0 / push eax / sub ebp, 82h`, takze ulozeny
  // EAX (= a1, ukazatel na zaznam rasy) lezi na [ebp'-0Eh] = var_90 - presne
  // tam, kam IDA umistila v45, jen uz nepoznala, ze se tam neco ulozilo.
  // Stejny vzorec jako u RaceSelectScreen_5C510 ve vlne 69. Bez toho cetla obrazovka
  // vlastnosti rasy z nahodne adresy a nikdy se nevykreslila.
  v45 = a1;
  word_19B770 = 0;
  sub_59FA1();
  ClearFields_11C2F0();
  LoadCustomRacePicks_5AD97(v45);
  v4 = (char *)(v45 + 21);
  v5 = LoadCustomRaceGraphics_58FC3(word_19B772);
  v46 = word_19B772;
  strcpy((char *)word_19B772, v4);
  sub_59053(0, 1, a3);
  AssignAutoFunction_1191CA((int)DrawCustomRaceScreen_596A5, 1);
  byte_19B688[0] = -114;
  byte_19B689 = -99;
  byte_19B68A = -100;
  v6 = 3;
  do
  {
    v7 = (int16_t)v6++;
    byte_19B688[v7] = -99;
  }
  while ( (int16_t)v6 < 8 );
  ServiceAudioTick_FE8BE(v6, 1, v7, word_19B772);
  v8 = byte_19B688;
  SetFontStyle_120BB5(4, (int)byte_19B688);
  sub_5AAD4();
  v9 = 0;
  do
  {
    v10 = (int16_t)v9;
    LOWORD(v8) = word_19B694[(int16_t)v9++];
    *(_WORD *)&v47[2 * v10 + 80] = (_WORD)v8;
  }
  while ( (int16_t)v9 < 10 );
  ServiceAudioTick_FE8BE(v10, (int)v8, v9, word_19B772);
  sub_5AAD4();
  ServiceAudioTick_FE8BE(0, (int)v8, v9, word_19B772);
  SetPageBack_124D7A();
  DrawCustomRacePicks_59105();
  CopyBackToOff_124E36();
  SetPageOff_124D41();
  DrawCustomRaceScreen_596A5();
  TogglePagesWithAudio_1077D(0, (int)v8, v9, word_19B772);
  // PORT (vlna 75): vsech pet ukazatelu ma za zaklad ZAZNAM RASY (a1), ne
  // `word_19B772`. V asm je to petkrat `mov eax, [ebp+82h+var_90]` (spillnuty
  // registrovy argument, viz vlna 73) + konstanta:
  //   +89Fh = 2207 (sablona piku), +25h = 37 (index obrazku),
  //   +15h  = 21   (jmeno vladce),  +26h = 38 (barva vlajky), +1 (jmeno rasy).
  // IDA misto toho dosadila jako zaklad `word_19B772` (buffer se jmenem),
  // takze offsety sedely, ale ukazovaly do uplne jineho mista.
  // Navic `*(_DWORD *)&v48[2] = ...` ulozilo 64bitovy ukazatel do 4 bajtu
  // a `*(int16_t **)&v48[2]` pak cetlo 8 bajtu ze 6bajtoveho pole - proto
  // `sub_5D03C` (vyber barvy vlajky) dostal ukazatel s nesmyslnou horni
  // polovinou a hra spadla pri cteni z 0xFFFFFFFFFFFFFFFF.
  v54 = (void *)(intptr_t)(a1 + 2207);
  v53 = (char *)(intptr_t)(a1 + 37);
  v49 = (char *)(intptr_t)(a1 + 21);
  v48ptr = (int16_t *)(intptr_t)(a1 + 38);
  v13 = (int16_t *)(intptr_t)(a1 + 1);
  v57 = 0;
  v56 = (char *)(intptr_t)(a1 + 1);
  while ( 1 )
  {
    if ( (_WORD)v57 )
    {
      DeactivateHelpList_1196F7();
      DeactivateAutoFunction_119281();
      ReleaseBlock_1113CC(mainPool_192ED4, (int)v8);
LABEL_81:
      /* vlna 70: asm `mov eax, 1 / jmp loc_59698` (loc_59698 = epilog) */
      return 1;
    }
    word_19994C = 0;
    v13 = (int16_t *)GetInput_1171AB((int)v13, (int)v8, v9, a4);
    v14 = v13;
    if ( (_WORD)v13 )
      break;
LABEL_76:
    if ( word_19994C )
    {
      SetPageBack_124D7A();
      DrawCustomRacePicks_59105();
      v13 = (int16_t *)CopyBackToOff_124E36();
    }
    if ( !(_WORD)v57 )
    {
      sub_5AAD4();
      SetPageOff_124D41();
      DrawCustomRaceScreen_596A5();
      v13 = (int16_t *)TogglePagesWithAudio_1077D(0, (int)v8, v9, v14);
    }
  }
  v15 = 0;
  while ( 1 )
  {
    v16 = v15;
    if ( (_WORD)v14 == word_19B714[v15] )
    {
      if ( (int)(v15 - (__CFSHL__((uint64_t)v15 >> 32, 2) + 4 * ((uint64_t)v15 >> 32))) >> 2 == 1
        && word_19B6EE == 1 )
      {
        v8 = v47;
        LoadKenText_58F1E(73, v47, 120);
        sub_77433(v47);
        SetPageBack_124D7A();
        DrawCustomRacePicks_59105();
        CopyBackToOff_124E36();
        SetPageOff_124D41();
        DrawCustomRaceScreen_596A5();
        TogglePagesWithAudio_1077D(0, (int)v47, 120, v14);
        v16 = 1;
        word_19B696 = 0;
      }
      else
      {
        v18 = v15;
        v19 = (int)(v15 - (__CFSHL__((uint64_t)v15 >> 32, 2) + 4 * ((uint64_t)v15 >> 32))) >> 2;
        v50 = *(int16_t *)&v47[v19 * 2 + 80];
        v51 = 4;
        v8 = (char *)(v15 % 4);
        v20 = v50;
        v52 = v8;
        if ( (char *)v50 == v8 )
        {
          word_19B694[v19] = 0;
        }
        else
        {
          v8 = (char *)word_19B76C;
          if ( word_19B76C
             + *(char *)(v15 - ((v15 + 3 - (__CFSHL__((v15 + 3) >> 31, 2) + 4 * ((v15 + 3) >> 31))) >> 2) + dword_19B710) >= -10 )
          {
            v16 = (int)v52;
            word_19B694[v19] = (int16_t)v52;
            goto LABEL_19;
          }
          v18 = 80;
          v8 = v47;
          LoadKenText_58F1E(74, v47, 80);
          sub_77433(v47);
          SetPageBack_124D7A();
          DrawCustomRacePicks_59105();
          CopyBackToOff_124E36();
          SetPageOff_124D41();
          DrawCustomRaceScreen_596A5();
          v20 = TogglePagesWithAudio_1077D(0, (int)v47, 80, v14);
          LOWORD(v20) = *(_WORD *)&v47[v19 * 2 + 80];
          word_19B694[v19] = v20;
        }
        sub_59053(v20, (int)v8, v18);
      }
    }
LABEL_19:
    if ( ++v15 >= 36 )
    {
      v22 = 37;
      do
      {
        v23 = v22;
        if ( (_WORD)v14 == word_19B714[(int16_t)v22] )
        {
          sub_59053(0, (int)v8, v22);
          v8 = (char *)word_19B6A6;
          if ( word_19B6A6 == (int16_t)v22 - 37
            || (v8 = (char *)word_19B76C, word_19B76C + *(char *)((int16_t)v22 + dword_19B710 - 10) >= -10) )
          {
            v16 = v22 - 37;
            word_19B6A6 = v22 - 37;
          }
          else
          {
            v23 = 80;
            v8 = v47;
            LoadKenText_58F1E(74, v47, 80);
            sub_77433(v47);
            SetPageBack_124D7A();
            DrawCustomRacePicks_59105();
            CopyBackToOff_124E36();
            SetPageOff_124D41();
            DrawCustomRaceScreen_596A5();
            TogglePagesWithAudio_1077D(0, (int)v47, 80, v14);
            word_19B6A6 = *(_WORD *)v48;
            sub_59053(*(int *)v48, (int)v47, 80);
          }
        }
        ++v22;
      }
      while ( (int16_t)v22 < 41 );
      for ( i = 0; i < 22; ++i )
      {
        a4 = 2 * i;
        if ( (_WORD)v14 == *(int16_t *)((char *)word_19B6A8 + a4) )
        {
          v27 = (uint16_t)(1 - word_19B6DC[i]);
          v26 = word_19B6DC[i] == 1;
          word_19B6DC[i] = v27;
          if ( v26 )
          {
            sub_59053(v27, (int)v8, v23);
          }
          else
          {
            sub_59053(v27, (int)v8, v23);
            if ( word_19B76C < -10 )
            {
              v23 = 80;
              v8 = v47;
              LoadKenText_58F1E(74, v47, 80);
              sub_77433(v47);
              SetPageBack_124D7A();
              DrawCustomRacePicks_59105();
              CopyBackToOff_124E36();
              SetPageOff_124D41();
              DrawCustomRaceScreen_596A5();
              TogglePagesWithAudio_1077D(0, (int)v47, 80, v14);
              word_19B6DC[i] = 0;
            }
            if ( i == 5 )
            {
              word_19B6E8 = 0;
            }
            else if ( i == 6 )
            {
              word_19B6E6 = 0;
            }
            else if ( i )
            {
              switch ( i )
              {
                case 1:
                  word_19B6DC[0] = 0;
                  break;
                case 9:
                  word_19B6EC = 0;
                  word_19B696 = 0;
                  break;
                case 8:
                  word_19B6EE = 0;
                  break;
                case 10:
                  word_19B6F2 = 0;
                  break;
                case 11:
                  word_19B6F0 = 0;
                  break;
                case 12:
                  word_19B6F6 = 0;
                  break;
                case 13:
                  word_19B6F4 = 0;
                  break;
              }
            }
            else
            {
              word_19B6DE = 0;
            }
          }
        }
      }
      if ( (_WORD)v14 == word_19B768 )
      {
        v29 = 0;
        do
        {
          v30 = (int16_t)v29++;
          word_19B694[v30] = 0;
        }
        while ( (int16_t)v29 < 9 );
        word_19B6A6 = 1;
        v31 = 0;
        do
        {
          v32 = (int16_t)v31++;
          word_19B6DC[v32] = 0;
        }
        while ( (int16_t)v31 < 22 );
      }
      if ( (_WORD)v14 == word_19B76A )
      {
        ClearFields_11C2F0();
        DeactivateAutoFunction_119281();
        ReleaseBlock_1113CC(mainPool_192ED4, (int)v8);
        /* vlna 70: tahle vetev dela v asm `xor eax, eax` - vraci NULU */
        return 0;
      }
      if ( (_WORD)v14 == word_19B76E )
      {
        if ( word_19B766 >= 0 )
        {
          StoreCustomRacePicks_5AE38(v45);   /* wave 184: 5A8CC mov eax, [ebp+82h+var_90] (the race record, not word_19B772) */
          AssignAutoFunction_1191CA((int)nullsub_15, 2);
          SetPageBack_124D7A();
          v34 = LbxCacheLoad_127C27((int)aRaceoptLbx_0, 4, lbxCachePool_193174);
          FlicDraw_12A478(0, 0, v34);
          v35 = LbxCacheLoad_127C27((int)aRaceoptLbx_0, 6, lbxCachePool_193174);
          FlicDraw_12A478(0, 430, v35);
          SetPageOff_124D41();
          do
          {
            DeactivateHelpList_1196F7();
            a4 = RaceNameScreen_5D2BB(v56, *((uint8_t *)v45 + 37), v14);   /* wave 184: 5A930 mov edx, [var_90] / movzx edx, [edx+25h] */
            v36 = a4;
            SetPageBack_124D7A();
            v37 = LbxCacheLoad_127C27((int)aRaceoptLbx_0, 4, lbxCachePool_193174);
            FlicDraw_12A478(0, 0, v37);
            v38 = LbxCacheLoad_127C27((int)aRaceoptLbx_0, 6, lbxCachePool_193174);
            FlicDraw_12A478(0, 430, v38);
            v39 = CopyBackToOff_124E36();
            TogglePagesWithAudio_1077D((int)v39, 430, v38, v14);
            if ( (_WORD)a4 == 1 )
            {
              // vlna 75: asm `mov eax, [var_28] / call sub_5D03C / add esi, eax`
              v36 += sub_5D03C(v48ptr, 430, v38);
            }
          }
          while ( v36 == 1 );
          if ( v36 == 2 )
          {
            v8 = aWb_1;
    v41 = fopen(aLastraceRac_0, aWb);
            v55 = v41;
            if ( v41 )
            {
              fwrite(v54, 31, 1, v41);
              v42 = v49;
              fwrite(v53, 1, 1, v55);
              v46 = (int16_t *)v42;
              strcpy(v42, (char *)word_19B772);
              v14 = v46;
              a4 = v55;
              HIWORD(v8) = 0;
              fwrite(v46, 15, 1, v55);
              fclose(v55);
            }
            v57 = 1;
            currentScreen_199A08 = returnScreen_199A10;
            FadeOut_C5BB9();
          }
          else
          {
            sub_59FA1();
            HIWORD(v8) = 0;
            word_19B770 = 0;
            AssignAutoFunction_1191CA((int)DrawCustomRaceScreen_596A5, 2);
          }
        }
        else
        {
          v8 = v47;
          LoadKenText_58F1E(75, v47, 80);
          sub_77433(v47);
          SetPageBack_124D7A();
          DrawCustomRacePicks_59105();
          CopyBackToOff_124E36();
          SetPageOff_124D41();
          DrawCustomRaceScreen_596A5();
          TogglePagesWithAudio_1077D(0, (int)v47, 80, v14);
        }
      }
      v9 = 0;
      do
      {
        v43 = (int16_t)v9;
        LOWORD(v8) = word_19B694[(int16_t)v9++];
        *(_WORD *)&v47[2 * v43 + 80] = (_WORD)v8;
      }
      while ( (int16_t)v9 < 10 );
      sub_59053(v43, (int)v8, v9);
      goto LABEL_76;
    }
  }
}
// 5A3EF: v45 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 77433: using guessed type int sub_77433(_DWORD);
// FE8D4: using guessed type int nullsub_15(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 19B689: using guessed type char byte_19B689;
// 19B68A: using guessed type char byte_19B68A;
// 19B694: using guessed type int16_t word_19B694[];
// 19B696: using guessed type int16_t word_19B696;
// 19B6A6: using guessed type int16_t word_19B6A6;
// 19B6A8: using guessed type int16_t word_19B6A8[16];
// 19B6DC: using guessed type int16_t word_19B6DC[];
// 19B6DE: using guessed type int16_t word_19B6DE;
// 19B6E6: using guessed type int16_t word_19B6E6;
// 19B6E8: using guessed type int16_t word_19B6E8;
// 19B6EC: using guessed type int16_t word_19B6EC;
// 19B6EE: using guessed type int16_t word_19B6EE;
// 19B6F0: using guessed type int16_t word_19B6F0;
// 19B6F2: using guessed type int16_t word_19B6F2;
// 19B6F4: using guessed type int16_t word_19B6F4;
// 19B6F6: using guessed type int16_t word_19B6F6;
// 19B710: using guessed type int dword_19B710;
// 19B714: using guessed type int16_t word_19B714[41];
// 19B766: using guessed type int16_t word_19B766;
// 19B768: using guessed type int16_t word_19B768;
// 19B76A: using guessed type int16_t word_19B76A;
// 19B76C: using guessed type int16_t word_19B76C;
// 19B76E: using guessed type int16_t word_19B76E;
// 19B770: using guessed type int16_t word_19B770;
// 19B772: using guessed type int16_t word_19B772[25];


//----- (0005AAD4) --------------------------------------------------------
void sub_5AAD4()
{
  int16_t v0; // di
  int v1; // esi
  int v2; // ebx
  int16_t v3; // cx
  int16_t v4; // ax
  int v5; // eax
  int16_t v6; // si
  int16_t v7; // dx
  int16_t v8; // cx
  int16_t v9; // dx
  int16_t v10; // bx
  int16_t v11; // ax
  int16_t v12; // dx
  int v13; // eax
  int16_t v14; // di
  int16_t v15; // si
  int16_t v16; // cx
  int16_t v17; // dx
  int16_t v18; // bx
  int16_t v19; // dx
  int16_t v20; // ax
  int16_t v21; // dx
  int v22; // eax
  // PORT (vlna 73): stejny vzorec jako v DrawCustomRacePicks_59105 a DrawCustomRaceScreen_596A5 - v23..v26 je
  // jedno pole peti svislych souradnic radku a v27 + v28 pole ctyr vodorovnych
  // souradnic sloupcu. Tady se z nich pocitaji OBDELNIKY prvku (AddHiddenField_11438B),
  // takze rozbite hodnoty znamenaly spatne registrovana zaskrtavatka.
  _WORD v23[5]; // [esp+0h] [ebp-40h]
  _WORD v27[4]; // [esp+Ch] [ebp-34h]
#define v28 (v27 + 1)
  int v29; // [esp+14h] [ebp-2Ch]
  int v30; // [esp+18h] [ebp-28h]
  int v31; // [esp+1Ch] [ebp-24h]
  int v32; // [esp+20h] [ebp-20h]
  int v33; // [esp+24h] [ebp-1Ch]
  int v34; // [esp+28h] [ebp-18h]
  int v35; // [esp+2Ch] [ebp-14h]
  int v36; // [esp+30h] [ebp-10h]
  int v37; // [esp+34h] [ebp-Ch]
  int v38; // [esp+38h] [ebp-8h]
  int v39; // [esp+3Ch] [ebp-4h]

  v27[0] = 80;
  v28[0] = 254;
  v28[1] = 442;
  v28[2] = 643;
  v23[0] = 72;    /* vlna 73: bylo `v23 = 9633864` = 0x930048 */
  v23[1] = 147;
  v23[2] = 222;
  v23[3] = 297;
  v23[4] = 372;
  v31 = 22;
  if ( word_19B770 <= 0 )
  {
    ClearFields_11C2F0();
    SetFontStyle_120BB5(4, (int)byte_19B688);
    // PORT (vlna 73): `unk_19B772` je TATAZ adresa jako `word_19B772` (v asm
    // `push offset word_193772`) - jen ji IDA v tomhle miste pojmenovala jinak.
    // V portu to byl samostatny prazdny symbol, takze textove pole v zahlavi
    // obrazovky vlastnosti rasy ukazovalo na nic a jmeno rasy se nevypsalo.
    word_19B770 = (uint16_t)sub_115BEA(248, 15, 150, 14, (int)word_19B772, 15, 0, 0, 0, 0);
  }
  else
  {
    RestoreFieldCount_119400(word_19B770);
  }
  v0 = 0;
  word_19B76A = AddHotKey_114C72(asc_178F36, 448);
  v1 = 0;
  word_19B76E = (uint16_t)AddButtonField_1151B0(506, 448, (int)&byte_178F21, (_WORD *)dword_19B6D4, aA, 40);
  v38 = 0;
  word_19B768 = (uint16_t)AddButtonField_1151B0(76, 448, (int)&byte_178F21, (_WORD *)dword_19B690, aC, 40);
  while ( (int16_t)v1 < 36 )
  {
    v2 = (int16_t)v1;
    v30 = 4;
    if ( !((int16_t)v1 % 4) )
    {
      ++v1;
      word_19B714[v2] = -1000;
    }
    v37 = 0;
    do
    {
      v29 = (int16_t)v1;
      v3 = v37 + *((_WORD *)&v23 + (int16_t)v38) + 9;
      v30 = (int16_t)(v37 + *((_WORD *)&v23 + (int16_t)v38));
      v4 = AddHiddenField_11438B(v28[v0 - 1] - 20, v30, v28[v0] - 50, v3, &byte_178F21, 41);
      ++v1;
      v37 += 13;
      word_19B714[v29] = v4;
    }
    while ( (_WORD)v37 != 39 );
    if ( (int16_t)++v38 >= 5 )
    {
      v38 = 0;
      ++v0;
    }
  }
  v36 = 0;
  v5 = (int16_t)v1;
  v6 = v1 + 1;
  word_19B714[v5] = -1000;
  do
  {
    v7 = *((_WORD *)&v23 + (int16_t)v38);
    v30 = (int16_t)(v36 + v7 + 9);
    v29 = (int16_t)(v36 + v7);
    v8 = v36 + v7 + 9;
    v9 = v36 + v7;
    v10 = v28[v0] - 50;
    v11 = v28[v0 - 1] - 20;
    v36 += 13;
    v12 = AddHiddenField_11438B(v11, v9, v10, v8, &byte_178F21, 41);
    v13 = v6++;
    word_19B714[v13] = v12;
  }
  while ( (_WORD)v36 != 52 );
  v34 = 0;
  v32 = 0;
  v14 = v0 + 1;
  v15 = v6 + 1;
  v39 = v23[0];
  while ( v15 < 64 )
  {
    v35 = 0;
    v33 = v39 + 9;
    while ( (int16_t)v35 < *((int16_t *)&v31 + (int16_t)v34) )
    {
      v16 = v33;
      ++v35;
      ++v15;
      v17 = v28[v14 - 1];
      v33 += 16;
      v18 = v17 + 152;
      v19 = v39;
      v20 = v28[v14 - 1] - 20;
      v39 += 16;
      v21 = AddHiddenField_11438B(v20, v19, v18, v16, &byte_178F21, 41);
      v22 = (int16_t)v32++;
      word_19B6A8[v22] = v21;
    }
    v39 += 9;
    ++v34;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x590FF je epilog funkce */
}
#undef v28   /* vlna 73 */
// 178F21: using guessed type char byte_178F21;
// 19B690: using guessed type int dword_19B690;
// 19B6A8: using guessed type int16_t word_19B6A8[16];
// 19B6D4: using guessed type int dword_19B6D4;
// 19B714: using guessed type int16_t word_19B714[41];
// 19B768: using guessed type int16_t word_19B768;
// 19B76A: using guessed type int16_t word_19B76A;
// 19B76E: using guessed type int16_t word_19B76E;
// 19B770: using guessed type int16_t word_19B770;


//----- (0005AD97) --------------------------------------------------------
void LoadCustomRacePicks_5AD97(int a1)
{
  int v1; // ebx
  int16_t v2; // si
  int16_t i; // dx
  int v4; // eax
  int16_t v5; // [esp+0h] [ebp-4h]

  v1 = a1 + 2207;
  v2 = 0;
  word_19B6A6 = *(char *)(a1 + 2207) / 2;
  for ( i = 0; i < 9; ++i )
  {
    v5 = *(char *)(i + v1 + 1);
    v4 = i;
    word_19B694[v4] = v5;
  }
  while ( ++i < 31 )
  {
    word_19B6C8[i + v2] = *(char *)(i + v1);
    if ( i == 15 )
    {
      if ( word_19B6E6 == -1 )
      {
        word_19B6C8[i] = 0;
        word_19B6CA[i] = 1;
      }
      else
      {
        word_19B6CA[i] = 0;
      }
      v2 = 1;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x590FF je epilog funkce */
}
// 19B694: using guessed type int16_t word_19B694[];
// 19B6A6: using guessed type int16_t word_19B6A6;
// 19B6C8: using guessed type int16_t word_19B6C8[];
// 19B6CA: using guessed type int16_t word_19B6CA[5];
// 19B6E6: using guessed type int16_t word_19B6E6;


//----- (0005AE38) --------------------------------------------------------
int StoreCustomRacePicks_5AE38(int a1)
{
  int v1; // esi
  int result; // eax
  _BYTE *v3; // edx
  _BYTE *v4; // edx
  int16_t v5; // [esp+4h] [ebp-4h]

  v5 = 0;
  v1 = a1 + 2207;
  *(_BYTE *)(a1 + 2207) = 2 * word_19B6A6;
  result = 1;
  do
  {
    v3 = (_BYTE *)(v1 + (int16_t)result);
    if ( *((_WORD *)&dword_19B690 + (int16_t)result + 1) )
      *v3 = byte_17D1F9[3 * (int16_t)result + *((int16_t *)&dword_19B690 + (int16_t)result + 1)];
    else
      *v3 = 0;
    ++result;
  }
  while ( (int16_t)result < 10 );
  while ( (int16_t)result < 32 )
  {
    if ( (_WORD)result == 15 )
    {
      v4 = (_BYTE *)(v1 + 15);
      if ( word_19B6E6 == 1 )
      {
        *v4 = 1;
      }
      else if ( word_19B6E8 == 1 )
      {
        *v4 = -1;
      }
      else
      {
        *v4 = 0;
      }
      v5 = 1;
      ++result;
    }
    else
    {
      *(_BYTE *)((int16_t)result - v5 + v1) = word_19B6C8[(int16_t)result];
    }
    ++result;
  }
  return result;
}
// 19B690: using guessed type int dword_19B690;
// 19B6A6: using guessed type int16_t word_19B6A6;
// 19B6C8: using guessed type int16_t word_19B6C8[];
// 19B6E6: using guessed type int16_t word_19B6E6;
// 19B6E8: using guessed type int16_t word_19B6E8;


//----- (0005AEF4) --------------------------------------------------------
int sub_5AEF4_131()
{
  _DWORD *v0; // esi
  int v1; // ebx
  int result; // eax
  _BYTE *v3; // edx
  int v4; // ecx

  v0 = LbxReloadNext_126B42((int)aRacestufLbx_2, (uint8_t)language_199CAE, mainPool_192ED4);
  v1 = 1;
  dword_19B710 = (int)LbxReloadNext_126B42((int)aRacestufLbx_2, 6, mainPool_192ED4);
  dword_19B588[0] = (int)v0;
  result = 0;
  do
  {
    while ( *((_BYTE *)v0 + (int16_t)result) )
      ++result;
    while ( 1 )
    {
      v3 = (char *)v0 + (int16_t)result;
      if ( *v3 )
        break;
      ++result;
    }
    v4 = (int16_t)v1++;
    dword_19B588[v4] = (int)v3;
  }
  while ( (int16_t)v1 < 64 );
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 199CAE: using guessed type char language_199CAE;
// 19B588: using guessed type int dword_19B588[64];
// 19B710: using guessed type int dword_19B710;


//----- (0005AF69) --------------------------------------------------------
int16_t sub_5AF69(int a1)
{
  int16_t v1; // dx
  int v2; // ecx
  int v3; // eax
  int16_t v4; // cx
  int16_t v5; // cx
  int16_t v6; // cx
  int16_t v7; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  v2 = (int16_t)a1;
  v3 = a1 + 31;
  LOWORD(v3) = *(char *)((int16_t)v3 + dword_19B710);
  if ( word_19B6DC[v2] == 1 )
    v3 = -v3;
  if ( v1 == 5 && word_19B6E8 == 1 )
    LOWORD(v3) = v3 - *(char *)(dword_19B710 + 37);
  if ( v1 == 6 && word_19B6E6 == 1 )
    LOWORD(v3) = v3 - *(char *)(dword_19B710 + 36);
  if ( !v1 && word_19B6DE == 1 )
  {
    v4 = *(char *)(dword_19B710 + 32);
LABEL_15:
    LOWORD(v3) = v3 - v4;
    goto LABEL_16;
  }
  if ( v1 == 1 && word_19B6DC[0] == 1 )
  {
    v4 = *(char *)(dword_19B710 + 31);
    goto LABEL_15;
  }
LABEL_16:
  if ( v1 == 9 )
  {
    if ( word_19B6EC == 1 )
      LOWORD(v3) = v3 - *(char *)(dword_19B710 + 39);
    if ( word_19B696 )
    {
      v5 = *(char *)(dword_19B710 + word_19B696 + 2);
LABEL_24:
      LOWORD(v3) = v3 - v5;
    }
  }
  else if ( v1 == 8 && word_19B6EE == 1 )
  {
    v5 = *(char *)(dword_19B710 + 40);
    goto LABEL_24;
  }
  if ( v1 == 10 && word_19B6F2 == 1 )
  {
    v6 = *(char *)(dword_19B710 + 42);
LABEL_31:
    LOWORD(v3) = v3 - v6;
    goto LABEL_32;
  }
  if ( v1 == 11 && word_19B6F0 == 1 )
  {
    v6 = *(char *)(dword_19B710 + 41);
    goto LABEL_31;
  }
LABEL_32:
  if ( v1 == 13 && word_19B6F4 == 1 )
  {
    v7 = *(char *)(dword_19B710 + 43);
LABEL_38:
    LOWORD(v3) = v3 - v7;
    return v3;
  }
  if ( v1 == 12 && word_19B6F6 == 1 )
  {
    v7 = *(char *)(dword_19B710 + 44);
    goto LABEL_38;
  }
  return v3;
}
// 19B696: using guessed type int16_t word_19B696;
// 19B6DC: using guessed type int16_t word_19B6DC[];
// 19B6DE: using guessed type int16_t word_19B6DE;
// 19B6E6: using guessed type int16_t word_19B6E6;
// 19B6E8: using guessed type int16_t word_19B6E8;
// 19B6EC: using guessed type int16_t word_19B6EC;
// 19B6EE: using guessed type int16_t word_19B6EE;
// 19B6F0: using guessed type int16_t word_19B6F0;
// 19B6F2: using guessed type int16_t word_19B6F2;
// 19B6F4: using guessed type int16_t word_19B6F4;
// 19B6F6: using guessed type int16_t word_19B6F6;
// 19B710: using guessed type int dword_19B710;


//----- (0005B0AA) --------------------------------------------------------
void sub_5B0AA( int a1)
{
  char v2; // [esp+4h] [ebp-8h]
  int v3; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 3753 * a1;
  v2 = *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 2207);
  if ( *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 40) == 100 )
  {
    MemCopy_12779E((_BYTE *)(v3 + (uint8_t*)players_197F98 + 2239), (_BYTE *)(v3 + (uint8_t*)players_197F98 + 2208), 0x1Eu);
    *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 2238) = v2 & 0xE;
    sub_5B649((int)(intptr_t)(v3 + (uint8_t*)players_197F98 + 2238));   /* 5B0FF add eax, 8BEh */
    *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 2207) = v2;
  }
  else
  {
    MemCopy_12779E((_BYTE *)(v3 + (uint8_t*)players_197F98 + 2208), (_BYTE *)(v3 + (uint8_t*)players_197F98 + 2239), 0x1Eu);
  }
  players_197F98[a1].unknown2238[31] = 1;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x590FF je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0005B14A) --------------------------------------------------------
int sub_5B14A(int a1, int a2)
{
  int16_t v2; // di
  int v3; // esi
  uint16_t v4; // ax
  int v5; // ebx
  int v6; // edx
  int v7; // eax
  int v8; // edx
  int16_t v9; // bx
  int v10; // edx
  int v11; // eax
  int16_t v12; // dx
  int v13; // eax
  int v14; // edx
  int16_t v15; // si
  int v16; // eax
  int result; // eax
  int16_t v18; // si
  int16_t v19; // di
  int16_t v20; // ax
  int v23; // [esp+8h] [ebp-4Ch]
  int16_t v24; // [esp+Ch] [ebp-48h]
  int16_t v25; // [esp+Eh] [ebp-46h]
  int16_t v26; // [esp+10h] [ebp-44h]
  int16_t v27; // [esp+14h] [ebp-40h]
  _WORD v28[3]; // [esp+16h] [ebp-3Eh]
  int v29; // [esp+1Ch] [ebp-38h]
  int v30; // [esp+20h] [ebp-34h]
  int v31; // [esp+24h] [ebp-30h]
  int v32; // [esp+28h] [ebp-2Ch]
  int v33; // [esp+2Ch] [ebp-28h]
  int v34; // [esp+30h] [ebp-24h]
  int v35; // [esp+34h] [ebp-20h]
  int v36; // [esp+38h] [ebp-1Ch]
  int v37; // [esp+3Ch] [ebp-18h]
  int v38; // [esp+40h] [ebp-14h]
  int v39; // [esp+44h] [ebp-10h]
  int v40; // [esp+48h] [ebp-Ch]
  int v41; // [esp+4Ch] [ebp-8h]
  int v42; // [esp+50h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_54 (word ptr): read as a word */
  v27 = 80;
  v28[0] = 254;
  v28[1] = 442;
  v28[2] = 643;
  v23 = 9633864;
  v24 = 222;
  v25 = 297;
  v26 = 372;
  v32 = 22;
  v40 = 0;
  ClearFields_11C2F0();
  v2 = 0;
  v3 = 0;
  word_19B76A = -1000;
  v4 = (uint16_t)AddButtonField_1151B0(506, 448, (int)&byte_178F21, (_WORD *)dword_19B6D4, &byte_178F21, 40);
  word_19B768 = -1000;
  word_19B76E = v4;
  while ( (int16_t)v3 < 36 )
  {
    v5 = (int16_t)v3;
    v31 = 4;
    if ( !((int16_t)v3 % 4) )
    {
      ++v3;
      word_19B714[v5] = -1000;
    }
    v39 = 0;
    v38 = 0;
    do
    {
      v6 = (int)((int16_t)v3
               - (__CFSHL__((uint64_t)(int16_t)v3 >> 32, 2)
                + 4 * ((uint64_t)(int16_t)v3 >> 32))) >> 2;
      if ( *(_BYTE *)(v6 + a1 + 1) )
      {
        v7 = 3 * v6 + *(char *)(v6 + a1 + (g_orion150 ? 1 : 0));   /* 1.50 5B229, 5B22B: byte [eax+1] */
        LOWORD(v7) = *(char *)(dword_19B710 + v7 - 1);
        v34 = v7;
      }
      else
      {
        v34 = 0;
      }
      v8 = (int)((int16_t)v3
               - (__CFSHL__((uint64_t)(int16_t)v3 >> 32, 2)
                + 4 * ((uint64_t)(int16_t)v3 >> 32))) >> 2;
      v9 = *(char *)(dword_19B710 + (int16_t)v39 + 3 * v8);
      if ( (v9 < 0 && *(_BYTE *)(v8 + a1 + 1) == 1
         || v9 > 0
         && ((v10 = (int)((int16_t)v3
                        - (__CFSHL__((uint64_t)(int16_t)v3 >> 32, 2)
                         + 4 * ((uint64_t)(int16_t)v3 >> 32))) >> 2,
              v11 = v10 + a1,
              v30 = *(char *)(v10 + a1 + 1),
              v31 = (int16_t)v39 + 1,
              v30 <= v31)
          || (LOWORD(v11) = *(char *)(v11 + 1), v42 = v11, word_19B694[v10] > (int16_t)v11)))
        && v9 - (int16_t)v34 <= a2 )
      {
        v12 = v38 + *((_WORD *)&v23 + v2);
        v30 = (int16_t)(v38 + *((_WORD *)&v23 + v2) + 9);
        word_19B714[(int16_t)v3] = AddHiddenField_11438B(
                                     v28[(int16_t)v40 - 1] - 20,
                                     v12,
                                     v28[(int16_t)v40] - 50,
                                     v30,
                                     &byte_178F21,
                                     41);
      }
      else
      {
        word_19B714[(int16_t)v3] = -1000;
      }
      v38 += 13;
      ++v39;
      ++v3;
    }
    while ( (int16_t)v39 < 3 );
    if ( ++v2 >= 5 )
    {
      ++v40;
      v2 = 0;
    }
  }
  v13 = (int16_t)v3;
  v14 = 0;
  v15 = v3 + 1;
  word_19B714[v13] = -1000;
  do
  {
    v16 = v15;
    ++v14;
    ++v15;
    word_19B714[v16] = -1000;
  }
  while ( (int16_t)v14 < 4 );
  result = v23;
  v36 = 0;
  ++v40;
  v18 = v15 + 1;
  v19 = 0;
  v41 = v23;
  while ( v18 < 64 )
  {
    v35 = 0;
    v37 = 0;
    v33 = v41 + 9;
    while ( 1 )
    {
      result = (int16_t)v36;
      if ( (int16_t)v37 >= *((int16_t *)&v32 + (int16_t)v36) )
        break;
      if ( v19 == 4
        || v19 == 5
        || v19 == 6
        || v19 == 7
        || *(char *)(v19 + dword_19B710 + 31) < 0 && !*(_BYTE *)(a1 + v19 + (int16_t)v35 + 10)
        || *(char *)(v19 + dword_19B710 + 31) > 0 && *(_BYTE *)(a1 + v19 + (int16_t)v35 + 10) == 1
        || (v29 = v19, *(char *)(v19 + dword_19B710 + 31) > a2) )
      {
        word_19B6A8[v19] = -1000;
      }
      else
      {
        v20 = AddHiddenField_11438B(v28[(int16_t)v40 - 1] - 20, v41, v28[(int16_t)v40 - 1] + 152, v33, &byte_178F21, 41);
        word_19B6A8[v29] = v20;
      }
      if ( (_WORD)v37 == 6 )
        v35 = -1;
      v33 += 16;
      v41 += 16;
      ++v37;
      ++v19;
      ++v18;
    }
    v41 += 9;
    ++v36;
  }
  return result;
}
// 178F21: using guessed type char byte_178F21;
// 19B694: using guessed type int16_t word_19B694[];
// 19B6A8: using guessed type int16_t word_19B6A8[16];
// 19B6D4: using guessed type int dword_19B6D4;
// 19B710: using guessed type int dword_19B710;
// 19B714: using guessed type int16_t word_19B714[41];
// 19B768: using guessed type int16_t word_19B768;
// 19B76A: using guessed type int16_t word_19B76A;
// 19B76E: using guessed type int16_t word_19B76E;


//----- (0005B4CD) --------------------------------------------------------
void sub_5B4CD(char *a1)
{
  int16_t i; // dx
  int v2; // esi
  char v3; // cl
  int16_t v4; // [esp+0h] [ebp-4h]

  v4 = 0;
  word_19B6A6 = *a1 / 2;
  for ( i = 0; i < 9; ++i )
  {
    v2 = 3 * (i + 1);
    v3 = a1[i + 1];
    if ( v3 == byte_17D1FA[v2] )
    {
      word_19B694[i] = 1;
    }
    else if ( v3 == byte_17D1FB[v2] )
    {
      word_19B694[i] = 2;
    }
    else if ( v3 == byte_17D1FC[v2] )
    {
      word_19B694[i] = 3;
    }
    else
    {
      word_19B694[i] = 0;
    }
  }
  while ( ++i < 31 )
  {
    word_19B6C8[i + v4] = a1[i];
    if ( i == 15 )
    {
      if ( word_19B6E6 == -1 )
      {
        word_19B6E6 = 0;
        word_19B6E8 = 1;
      }
      else
      {
        word_19B6E8 = 0;
      }
      v4 = 1;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x590FF je epilog funkce */
}
// 19B694: using guessed type int16_t word_19B694[];
// 19B6A6: using guessed type int16_t word_19B6A6;
// 19B6C8: using guessed type int16_t word_19B6C8[];
// 19B6E6: using guessed type int16_t word_19B6E6;
// 19B6E8: using guessed type int16_t word_19B6E8;


//----- (0005B5A5) --------------------------------------------------------
void sub_5B5A5(int a1)
{
  int v2; // eax
  _BYTE *v3; // ebx
  _BYTE *v4; // edx
  int16_t v5; // [esp+0h] [ebp-4h]

  v5 = 0;
  v2 = 1;
  do
  {
    v3 = (_BYTE *)(a1 + (int16_t)v2);
    if ( *((_WORD *)&dword_19B690 + (int16_t)v2 + 1) )
      *v3 = byte_17D1F9[3 * (int16_t)v2 + *((int16_t *)&dword_19B690 + (int16_t)v2 + 1)];
    else
      *v3 = 0;
    ++v2;
  }
  while ( (int16_t)v2 < 10 );
  while ( (int16_t)v2 < 32 )
  {
    if ( (_WORD)v2 == 15 )
    {
      v4 = (_BYTE *)(a1 + 15);
      if ( word_19B6E6 == 1 )
      {
        *v4 = 1;
      }
      else if ( word_19B6E8 == 1 )
      {
        *v4 = -1;
      }
      else
      {
        *v4 = 0;
      }
      v5 = 1;
      ++v2;
    }
    else
    {
      *(_BYTE *)(a1 + (int16_t)v2 - v5) = word_19B6C8[(int16_t)v2];
    }
    ++v2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x5AEEE je epilog funkce */
}
// 19B690: using guessed type int dword_19B690;
// 19B6C8: using guessed type int16_t word_19B6C8[];
// 19B6E6: using guessed type int16_t word_19B6E6;
// 19B6E8: using guessed type int16_t word_19B6E8;


//----- (0005B649) --------------------------------------------------------
void sub_5B649(int a1)
{
  int16_t v0; // bx
  int v1; // edx
  unsigned int v2 = 0; // ecx
  int16_t *v3; // edi
  int v4; // eax
  int v5 = 0; // eax
  int v6; // edx
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int16_t v10; // bx
  int v11; // eax
  int v12; // ebx
  int v13; // edx
  char *v14; // edi
  int16_t *v15; // edi
  int v16; // eax
  int v17; // eax
  int16_t v18; // si
  int v19; // eax
  int v20; // ecx
  int v21; // edx
  int v22; // eax
  int v23; // eax
  int16_t i; // si
  _BOOL1 v25; // zf
  int v26; // eax
  int v27; // eax
  int v28; // eax
  int v29; // eax
  int v30; // esi
  char *v31; // [esp+0h] [ebp-F6h] BYREF
  int16_t v32[100]; // [esp+4h] [ebp-F2h] BYREF
  char v33[100]; // [esp+CCh] [ebp-2Ah] BYREF
  _BYTE v34[52]; // [esp+130h] [ebp+3Ah] BYREF
  int v35; // [esp+164h] [ebp+6Eh] BYREF
  int v36; // [esp+168h] [ebp+72h]
  int v37; // [esp+16Ch] [ebp+76h]
  int v38; // [esp+170h] [ebp+7Ah]
  int v39; // [esp+174h] [ebp+7Eh]

  v31 = a1;   /* wave 184: eax/edx spilled by push after enter */
  GetAutoFunction_107AF(&v35);
  FadeOut_C5BB9();
  LoadPalette_1205E6(9, 0, 255);
  sub_5B4CD(v31);
  MemCopy_12779E(v34, v31, 0x1Fu);
  v0 = 1;
  while ( 1 )
  {
    v1 = 2;
    LOBYTE(v2) = 3;
    do
    {
      BYTE1(v2) = v34[v0];
      v3 = (int16_t *)(3 * v0 + (int16_t)v1);
      if ( BYTE1(v2) == byte_17D1FA[(_DWORD)v3] )
        v34[v0] = v2;
      --v1;
      LOBYTE(v2) = v2 - 1;
    }
    while ( (v1 & 0x8000u) == 0 );
    if ( ++v0 >= 10 )
    {
      sub_59FA1();
      ClearFields_11C2F0();
      sub_5AEF4();
      v4 = LoadCustomRaceGraphics_58FC3(v3);
      sub_59053(v4, v1, v0);
      word_19B766 += 4;
      LOWORD(v5) = word_19B766;
      v37 = v5;
      AssignAutoFunction_1191CA((int)DrawCustomRaceScreen_596A5, 1);
      byte_19B688[0] = -114;
      byte_19B689 = -99;
      byte_19B68A = -100;
      v6 = 3;
      do
      {
        v7 = (int16_t)v6++;
        byte_19B688[v7] = -99;
      }
      while ( (int16_t)v6 < 8 );
      SetFontStyle_120BB5(4, (int)byte_19B688);
      sub_5B14A((int)v34, v37);
      v8 = 0;
      do
      {
        v9 = (int16_t)v8;
        v10 = word_19B694[(int16_t)v8++];
        *(_WORD *)&v34[2 * v9 + 32] = v10;
      }
      while ( (int16_t)v8 < 10 );
      SetPageBack_124D7A();
      DrawCustomRacePicks_59105();
      CopyBackToOff_124E36();
      SetPageOff_124D41();
      DrawCustomRaceScreen_596A5();
      SetPaletteDarkness_132C80(100);
      v11 = ClearPaletteChanged_131922(0, 255);
      TogglePagesWithAudio_1077D(v11, 255, 100, v3);
      FadeIn_C5C44();
      LoadKenText_58F1E(77, v33, 100);
      strcpy((char *)v32, v33);
      v12 = 100;
      v13 = (int)v33;
      LoadKenText_58F1E(78, v33, 100);
      v14 = (char *)v32 - 1;   /* vlna 124: cil je sousedni buffer v32, ne &v31 */
      do
        ++v14;
      while ( *v14 );
      strcpy(v14, v33);
      v15 = v32;
      v38 = 0;
      ShowMessage_77423((int)v32);
      SetPageBack_124D7A();
      DrawCustomRacePicks_59105();
      CopyBackToOff_124E36();
      SetPageOff_124D41();
      DrawCustomRaceScreen_596A5();
      v17 = TogglePagesWithAudio_1077D(0, (int)v33, 100, v32);
      while ( !(_WORD)v38 )
      {
        word_19994C = 0;
        v18 = 0;
        v39 = GetInput_1171AB(v17, v13, v12, (uint16_t)v2);
        do
        {
          if ( (_WORD)v39 == word_19B714[v18] )
          {
            if ( (int)(v18 - (__CFSHL__((uint64_t)v18 >> 32, 2) + 4 * ((uint64_t)v18 >> 32))) >> 2 == 1
              && word_19B6EE == 1 )
            {
              LoadKenText_58F1E(73, (char *)v32, 120);
              sub_77433(v32);
              SetPageBack_124D7A();
              DrawCustomRacePicks_59105();
              CopyBackToOff_124E36();
              SetPageOff_124D41();
              DrawCustomRaceScreen_596A5();
              TogglePagesWithAudio_1077D(0, (int)v32, 120, v15);
              word_19B696 = 0;
            }
            else
            {
              v20 = (int)(v18 - (__CFSHL__((uint64_t)v18 >> 32, 2) + 4 * ((uint64_t)v18 >> 32))) >> 2;
              v36 = *(int16_t *)&v34[v20 * 2 + 32];
              v21 = v18 % 4;
              HIWORD(v15) = HIWORD(v21);
              if ( v21 == v36 )
              {
                word_19B694[v20] = 0;
                sub_59053(v18 / 4, v21, v18);
                word_19B766 += 4;
              }
              else if ( word_19B76C
                      + *(char *)(dword_19B710
                                + v18
                                - ((v18 + 3 - (__CFSHL__((v18 + 3) >> 31, 2) + 4 * ((v18 + 3) >> 31))) >> 2)) >= -10 )
              {
                word_19B694[v20] = v21;
              }
              else
              {
                LoadKenText_58F1E(74, (char *)v32, 80);
                sub_77433(v32);
                SetPageBack_124D7A();
                DrawCustomRacePicks_59105();
                CopyBackToOff_124E36();
                SetPageOff_124D41();
                DrawCustomRaceScreen_596A5();
                TogglePagesWithAudio_1077D(0, (int)v32, 80, (int16_t *)v21);
                word_19B694[v20] = *(_WORD *)&v34[v20 * 2 + 32];
              }
            }
            v23 = (int)(v18 - (__CFSHL__((uint64_t)v18 >> 32, 2) + 4 * ((uint64_t)v18 >> 32))) >> 2;
            v12 = 2 * v23;
            LOWORD(v15) = (char)v34[v23 + 1];
            if ( (int16_t)v15 > word_19B694[v23]
              && *(char *)(dword_19B710
                         + v18
                         - ((v18 + 3 - (__CFSHL__((v18 + 3) >> 31, 2) + 4 * ((v18 + 3) >> 31))) >> 2)) >= 0 )
            {
              word_19B694[v23] = (int16_t)v15;
            }
          }
          ++v18;
        }
        while ( v18 < 36 );
        for ( i = 0; i < 22; ++i )
        {
          v2 = 2 * i;
          v13 = v39;
          if ( (_WORD)v39 == word_19B6A8[v2 / 2] )
          {
            v13 = (uint16_t)(1 - word_19B6DC[i]);
            v25 = word_19B6DC[i] == 1;
            word_19B6DC[i] = v13;
            if ( v25 )
            {
              v13 = dword_19B710;
              if ( *(char *)(dword_19B710 + i + 31) < 0 )
                word_19B6DC[i] = 1;
              sub_59053(i, v13, v12);
              word_19B766 += 4;
            }
            else
            {
              sub_59053(i, v13, v12);
              word_19B766 += 4;
              if ( word_19B76C < -10 )
              {
                v12 = 80;
                v13 = (int)v32;
                LoadKenText_58F1E(74, (char *)v32, 80);
                sub_77433(v32);
                SetPageBack_124D7A();
                DrawCustomRacePicks_59105();
                CopyBackToOff_124E36();
                SetPageOff_124D41();
                DrawCustomRaceScreen_596A5();
                TogglePagesWithAudio_1077D(0, (int)v32, 80, v15);
                word_19B6DC[i] = 0;
              }
              if ( i )
              {
                switch ( i )
                {
                  case 1:
                    word_19B6DC[0] = 0;
                    break;
                  case 9:
                    word_19B6EC = 0;
                    word_19B696 = 0;
                    break;
                  case 8:
                    word_19B6EE = 0;
                    break;
                  case 10:
                    word_19B6F2 = 0;
                    break;
                  case 11:
                    word_19B6F0 = 0;
                    break;
                  case 12:
                    word_19B6F6 = 0;
                    break;
                  case 13:
                    word_19B6F4 = 0;
                    break;
                }
              }
              else
              {
                word_19B6DE = 0;
              }
            }
          }
        }
        v27 = v39;
        if ( (_WORD)v39 == word_19B76E )
        {
          if ( word_19B766 >= 0 )
          {
            v38 = 1;
          }
          else
          {
            v12 = 80;
            v13 = (int)v32;
            LoadKenText_58F1E(75, (char *)v32, 80);
            sub_77433(v32);
            SetPageBack_124D7A();
            DrawCustomRacePicks_59105();
            CopyBackToOff_124E36();
            SetPageOff_124D41();
            DrawCustomRaceScreen_596A5();
            v27 = TogglePagesWithAudio_1077D(0, (int)v32, 80, v15);
          }
        }
        sub_59053(v27, v13, v12);
        word_19B766 += 4;
        if ( word_19994C )
        {
          SetPageBack_124D7A();
          DrawCustomRacePicks_59105();
          v17 = (int)CopyBackToOff_124E36();
        }
        if ( !(_WORD)v38 )
        {
          v13 = (int16_t)v37;
          sub_5B14A((int)v34, v37);
          SetPageOff_124D41();
          DrawCustomRaceScreen_596A5();
          TogglePagesWithAudio_1077D(0, v13, v12, v15);
          v30 = 0;
          do
          {
            v17 = (int16_t)v30;
            LOWORD(v13) = word_19B694[(int16_t)v30++];
            *(_WORD *)&v34[2 * v17 + 32] = v13;
          }
          while ( (int16_t)v30 < 10 );
        }
      }
      sub_5B5A5((int)v31);
      DeactivateHelpList_1196F7();
      DeactivateAutoFunction_119281();
      SetAutoFunction_107BA(&v35);
      ClearFields_11C2F0();
      ReleaseBlock_1113CC(mainPool_192ED4, (int)&byte_199F28);
      BeginScreen_8F1C4((void (*)(int, int))DrawMainScreen_84E9D, &byte_199F28, 0);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x59698 je epilog funkce */
    }
  }
}
// 77433: using guessed type int sub_77433(_DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199F28: using guessed type char byte_199F28;
// 19B689: using guessed type char byte_19B689;
// 19B68A: using guessed type char byte_19B68A;
// 19B694: using guessed type int16_t word_19B694[];
// 19B696: using guessed type int16_t word_19B696;
// 19B6A8: using guessed type int16_t word_19B6A8[16];
// 19B6DC: using guessed type int16_t word_19B6DC[];
// 19B6DE: using guessed type int16_t word_19B6DE;
// 19B6EC: using guessed type int16_t word_19B6EC;
// 19B6EE: using guessed type int16_t word_19B6EE;
// 19B6F0: using guessed type int16_t word_19B6F0;
// 19B6F2: using guessed type int16_t word_19B6F2;
// 19B6F4: using guessed type int16_t word_19B6F4;
// 19B6F6: using guessed type int16_t word_19B6F6;
// 19B710: using guessed type int dword_19B710;
// 19B714: using guessed type int16_t word_19B714[41];
// 19B766: using guessed type int16_t word_19B766;
// 19B76C: using guessed type int16_t word_19B76C;
// 19B76E: using guessed type int16_t word_19B76E;


//----- (0005BC24) --------------------------------------------------------
int sub_5BC24(int a1)
{
  int16_t i; // bx
  int result; // eax
  int v4; // edx
  char v5; // cl

  for ( i = 0; i < 9; ++i )
  {
    result = a1 + i;
    v4 = 3 * (i + 1);
    v5 = *(_BYTE *)(result + 1);
    if ( v5 == byte_17D1FA[v4] )
    {
      *(_BYTE *)(result + 1) = 1;
    }
    else if ( v5 == byte_17D1FB[v4] )
    {
      *(_BYTE *)(result + 1) = 2;
    }
    else if ( v5 == byte_17D1FC[v4] )
    {
      *(_BYTE *)(result + 1) = 3;
    }
    else
    {
      *(_BYTE *)(result + 1) = 0;
    }
  }
  return result;
}


//----- (0005BC74) --------------------------------------------------------
_DWORD *LoadRacePresets_5BC74(int a1, int a2)
{
  int16_t i; // si
  int16_t *v3; // edi
  int v4; // ebx
  _DWORD *v5; // eax
  int v6; // esi
  int v7; // eax
  int v8; // eax
  int16_t *v9; // edi
  int v10; // ebx
  _DWORD *v11; // eax
  _DWORD *result; // eax
  _BYTE v13[4]; // [esp+0h] [ebp-4h] BYREF

  MarkBlock_1112EC(mainPool_192ED4, a2);
  for ( i = 0; i < 13; ++i )
  {
    v3 = (int16_t *)i;
    v4 = mainPool_192ED4;
    v5 = LbxReloadNextRecords_126C37((int)aRacestufLbx_1, 7, mainPool_192ED4, i, 1u, 31);
    dword_19B7DC[(_DWORD)v3] = (int)v5;
    ServiceAudioTick_FE8BE((int)v5, 7, v4, v3);
  }
    v6 = Hook150_1E1307(aLastraceRac, aRb);   /* 1.50 5BCC4 */
  if ( v6 )
  {
    dword_19B810 = (int)LbxReloadNextRecords_126C37((int)aRacestufLbx_1, 7, mainPool_192ED4, 0xCu, 1u, 31);
    fread(dword_19B810, 31, 1, v6);
    v7 = sub_5BC24(dword_19B810);
    ServiceAudioTick_FE8BE(v7, 31, 1, v3);
    fread(v13, 1, 1, v6);
    v8 = fread(unk_19B85C, 15, 1, v6);
    ServiceAudioTick_FE8BE(v8, 15, 1, v3);
    fclose(v6);
  }
  v9 = 0;
  do
  {
    v10 = mainPool_192ED4;
    v11 = LbxReloadNext_126B42((int)aRaceselLbx, (int16_t)((_WORD)v9 + 1), mainPool_192ED4);
    dword_19B7A4[(int16_t)v9] = (int)v11;
    ServiceAudioTick_FE8BE((int16_t)v9, (int)v11, v10, v9);
    v9 = (int16_t *)((char *)v9 + 1);
  }
  while ( (int16_t)v9 < 14 );
  result = LbxReloadNext_126B42((int)aPatch13Lbx, 1, mainPool_192ED4);
  dword_19B840 = (int)result;
  return result;
}
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19B7A4: using guessed type int dword_19B7A4[13];
// 19B7DC: using guessed type int dword_19B7DC[13];
// 19B810: using guessed type int dword_19B810;
// 19B840: using guessed type int dword_19B840;


//----- (0005BD97) --------------------------------------------------------
void DrawRaceSelectScreen_5BD97()
{
  int v0; // eax
  int v1; // edx
  int16_t v2; // dx
  int v3; // ebx
  int16_t v4; // ax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int16_t v8; // cx
  int v9; // ecx
  _BYTE *v10; // eax
  int v11; // edx
  char *v12; // esi
  char *v13; // edi
  int v14; // eax
  int v15; // eax
  char *v16; // edi
  char *v17; // edi
  char *v18; // esi
  char *v19; // edi
  char *v20; // esi
  char *v21; // edi
  int v22; // eax
  _BYTE *v23; // [esp-4h] [ebp-CAh] BYREF
  _BYTE v24[200]; // [esp+0h] [ebp-C6h] BYREF
  char v25[100]; // [esp+C8h] [ebp+2h] BYREF
  _BYTE v26[8]; // [esp+12Ch] [ebp+66h] BYREF
  char v27[8]; // [esp+134h] [ebp+6Eh] BYREF
  int v28; // [esp+13Ch] [ebp+76h]
  int v29; // [esp+140h] [ebp+7Ah] BYREF
  int v30; // [esp+144h] [ebp+7Eh]

  v26[0] = 120;
  v0 = 1;
  do
  {
    v1 = (int16_t)v0++;
    v26[v1] = 124;
  }
  while ( (int16_t)v0 < 8 );
  v24[0] = 0;
  if ( word_19B856 )
  {
    v2 = 48;
    v3 = LbxCacheLoad_127C27((int)aRaceselLbx, 29, lbxCachePool_193174);
    v4 = 367;
  }
  else
  {
    v2 = 52;
    v3 = LbxCacheLoad_127C27((int)aRaceselLbx, 33, lbxCachePool_193174);
    v4 = 366;
  }
  FlicDraw_12A478(v4, v2, v3);
  if ( word_19B858 == word_19B85A )
  {
    if ( byte_19B848[word_19B858] )
    {
      SetFontStyleShadow_120CCB(4, (int)v26);
      LoadKenText_58F1E(72, v25, 100);
      HIBYTE(v3) = 0;
      // vlna 73: registrove argumenty z asm (DrawRaceSelectScreen_5BD97+9Bh):
      //   push 2 / mov ebx, 118h / mov edx, 0AFh / mov eax, 3Ch
      // a ecx = &v25 zustava z `lea ecx, [ebp+82h+var_80]` pred LoadKenText_58F1E
      // (SetFontStyleShadow_120CCB i SetFontEffectColors_120DED ecx ochranuji pres push/pop).
      PrintWrappedTextEx_103915(2, 60, 175, (int)v25, 280);
    }
    else
    {
      v3 = LbxCacheLoad_127C27((int)aRaceselLbx, word_19B858 + 15, lbxCachePool_193174);
      FlicDraw_12A478(54, 63, v3);
    }
  }
  else
  {
    word_19B820[word_19B858] = 0;
    v5 = word_19B85A;
    word_19B820[word_19B85A] = 1;
    if ( !byte_19B848[v5] )
    {
      HIBYTE(v3) = HIBYTE(lbxCachePool_193174);
      v6 = LbxCacheLoad_127C27((int)aRaceselLbx, v5 + 15, lbxCachePool_193174);
      FlicUnpackIfNeeded_12B79D(v6);
    }
  }
  HIBYTE(v23) = HIBYTE(v3);
  word_19B858 = word_19B85A;   /* 1.50 5BED8, 5BEDE: cmp 0Dh / jge in loc_F4FAA - the 1.40 source already has < 13 */
  if ( (word_19B85A < 13 || !dword_19B810) && (word_19B85A == 13 || byte_19B848[word_19B85A])
    || (word_19B856 || word_19B85A == 13) && (word_19B856 != 1 || word_19B85A != 13) )
  {
LABEL_61:
    v22 = LbxCacheLoad_127C27((int)aRaceselLbx, 0, lbxCachePool_193174);
    FlicDraw_12A478(48, 58, v22);
    // PORT (vlna 68): `JUMPOUT(0x5C202)` je NO-OP, takze se po vykresleni
    // pozadi nevratilo z funkce, ale propadlo do zbytku tela - obrazovka
    // vyberu rasy se tim tocila dokola a nikdy se nedostala k Present().
    // Zmereno: blit pozadi se zavolal 1 133 132x. `loc_5C202` je pritom
    // epilog funkce (`lea esp, [ebp+82h] / pop ebp / jmp loc_5BD91`, kde
    // loc_5BD91 = `pop edi/esi/edx/ecx/ebx / retn`), tedy proste navrat.
    return;
  }
  if ( g_orion150 )   /* 1.50 05BF41: sub_1E1313 - the race text from sub_1FC7FB, then 5C187 */
  {
    int d = Hook150_1E1313();

    SetFontStyleShadow_120CCB(2, (int)v26);
    SetFontEffectColors_120DED(0, 0);
    PrintWrappedTextEx_103915(0, 50, 391, d, 295);
    if ( word_19B85A == 13 )
    {
      SetFontStyleShadow_120CCB(4, (int)v26);
      SetFontEffectColors_120DED(0, 0);
      PrintCentered_1210FD(197, 42, (int)(intptr_t)unk_19B85C);
    }
    goto LABEL_61;
  }
  v7 = 0;
  v8 = 1;
  v29 = 0;
  do
  {
    if ( *(_BYTE *)(dword_19B7DC[word_19B85A] + v8) )
      ++v7;
    ++v8;
  }
  while ( v8 < 10 );
  while ( v8 < 31 )
  {
    if ( *(_BYTE *)(dword_19B7DC[word_19B85A] + v8) )
      ++v7;
    ++v8;
  }
  v9 = 1;
  v30 = v7 + 1;
  while ( 1 )
  {
    v10 = (_BYTE *)((int16_t)v9 + dword_19B7DC[word_19B85A]);
    v28 = (int16_t)v9;
    if ( *v10 )
      break;
LABEL_49:
    if ( (int16_t)++v9 >= 10 )
    {
      while ( (int16_t)v9 < 31 )
      {
        if ( *(_BYTE *)((int16_t)v9 + dword_19B7DC[word_19B85A]) == 1 )
        {
          sub_5C20E((int16_t *)&v29, v30, (int)v24);
          v18 = (char *)dword_192190[(int16_t)v9];
          /* vlna 73: puvodne `v23 = v24; v19 = (char *)&v23 + 3;` -
             v asm lezi ukazatel v23 tesne pred bufferem v24, takze &v23+4
             je v24[0] a smycka `do ++v19; while (*v19);` hleda konec
             retezce v v24 (strcat). Na x64 ma ukazatel 8 B, takze &v23+3
             ukazuje DOVNITR ukazatele - strcpy pak psal mimo buffer a padalo
             to (zmereno: strcpy+0x2a v DrawRaceSelectScreen_5BD97+0x5ca). */
          v19 = (char *)v24;
          while ( *v19 )
            ++v19;
          strcpy(v19, v18);
        }
        LOWORD(v9) = v9 + 1;
      }
      sub_5C20E((int16_t *)&v29, v30, (int)v24);
      v20 = (char *)dword_192228[*(char *)dword_19B7DC[word_19B85A]];
      /* vlna 73: puvodne `v23 = v24; v21 = (char *)&v23 + 3;` -
         v asm lezi ukazatel v23 tesne pred bufferem v24, takze &v23+4
         je v24[0] a smycka `do ++v21; while (*v21);` hleda konec
         retezce v v24 (strcat). Na x64 ma ukazatel 8 B, takze &v23+3
         ukazuje DOVNITR ukazatele - strcpy pak psal mimo buffer a padalo
         to (zmereno: strcpy+0x2a v DrawRaceSelectScreen_5BD97+0x5ca). */
      v21 = (char *)v24;
      while ( *v21 )
        ++v21;
      strcpy(v21, v20);
      SetFontStyleShadow_120CCB(2, (int)v26);
      SetFontEffectColors_120DED(0, 0);
      // vlna 73: registrove argumenty z asm (DrawRaceSelectScreen_5BD97+3F1h):
      //   lea ecx, [ebp+82h+var_148] (= v24, sestaveny popis rasy)
      //   mov ebx, 127h / push 0 / mov edx, 187h / mov eax, 32h
      // Tohle je ten radek pod portretem ("Ship Defense:+50, Artifacts Home
      // World and Dictatorship") - dokud byla PrintWrappedTextEx_103915 jen prazdny stub,
      // text se sice spravne sestavil, ale nikdy nevykreslil.
      PrintWrappedTextEx_103915(0, 50, 391, (int)v24, 295);
      if ( word_19B85A == 13 )
      {
        SetFontStyleShadow_120CCB(4, (int)v26);
        SetFontEffectColors_120DED(0, 0);
        PrintCentered_1210FD(197, 42, (int)(intptr_t)unk_19B85C);
      }
      goto LABEL_61;
    }
  }
  sub_5C20E((int16_t *)&v29, v30, (int)v24);
  v11 = 3 * v28;
  v12 = (char *)dword_192190[v28];
  /* vlna 73: puvodne `v23 = v24; v13 = (char *)&v23 + 3;` -
     v asm lezi ukazatel v23 tesne pred bufferem v24, takze &v23+4
     je v24[0] a smycka `do ++v13; while (*v13);` hleda konec
     retezce v v24 (strcat). Na x64 ma ukazatel 8 B, takze &v23+3
     ukazuje DOVNITR ukazatele - strcpy pak psal mimo buffer a padalo
     to (zmereno: strcpy+0x2a v DrawRaceSelectScreen_5BD97+0x5ca). */
  v13 = (char *)v24;
  while ( *v13 )
    ++v13;
  strcpy(v13, v12);
  if ( (_WORD)v9 == 5 )
  {
    if ( byte_17D1F9[v11 + *(char *)(v28 + dword_19B7DC[word_19B85A])] != 1 )
    {
      *(_WORD *)v27 = word_178F75;
      goto LABEL_42;
    }
LABEL_35:
    *(_DWORD *)v27 = dword_178F71;
LABEL_42:
    if ( byte_17D1F9[3 * (int16_t)v9 + *(char *)((int16_t)v9 + dword_19B7DC[word_19B85A])] > 0 )
    {
      /* vlna 73: puvodne `v23 = v24; v16 = (char *)&v23 + 3;` -
         v asm lezi ukazatel v23 tesne pred bufferem v24, takze &v23+4
         je v24[0] a smycka `do ++v16; while (*v16);` hleda konec
         retezce v v24 (strcat). Na x64 ma ukazatel 8 B, takze &v23+3
         ukazuje DOVNITR ukazatele - strcpy pak psal mimo buffer a padalo
         to (zmereno: strcpy+0x2a v DrawRaceSelectScreen_5BD97+0x5ca). */
      v16 = (char *)v24;
      while ( *v16 )
        ++v16;
      strcpy(v16, "+");
    }
    /* vlna 73: puvodne `v23 = v24; v17 = (char *)&v23 + 3;` -
       v asm lezi ukazatel v23 tesne pred bufferem v24, takze &v23+4
       je v24[0] a smycka `do ++v17; while (*v17);` hleda konec
       retezce v v24 (strcat). Na x64 ma ukazatel 8 B, takze &v23+3
       ukazuje DOVNITR ukazatele - strcpy pak psal mimo buffer a padalo
       to (zmereno: strcpy+0x2a v DrawRaceSelectScreen_5BD97+0x5ca). */
    v17 = (char *)v24;
    while ( *v17 )
      ++v17;
    strcpy(v17, v27);
    goto LABEL_49;
  }
  if ( (_WORD)v9 == 2 )
  {
    v14 = v11 + *(char *)(v28 + dword_19B7DC[word_19B85A]);
    if ( byte_17D1F9[v14] == 1 )
      goto LABEL_35;
    v15 = byte_17D1F9[v14] / 2;
  }
  else
  {
    v15 = byte_17D1F9[v11 + *(char *)(v28 + dword_19B7DC[word_19B85A])];
  }
  itoa(v15, v27, 10, v9);
  goto LABEL_42;
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 178F71: using guessed type int dword_178F71;
// 178F75: using guessed type int16_t word_178F75;
// 192190: using guessed type int dword_192190[31];
// 192228: using guessed type int dword_192228[];
// 193174: using guessed type int lbxCachePool_193174;
// 19B7DC: using guessed type int dword_19B7DC[13];
// 19B810: using guessed type int dword_19B810;
// 19B820: using guessed type int16_t word_19B820[3];
// 19B856: using guessed type int16_t word_19B856;
// 19B858: using guessed type int16_t word_19B858;
// 19B85A: using guessed type int16_t word_19B85A;


//----- (0005C20E) --------------------------------------------------------
char sub_5C20E(int16_t *a1, int a2, int a3)
{
  char *v3; // esi
  char *v4; // edi
  char v6[80]; // [esp+0h] [ebp-50h] BYREF

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 == ++*a1 )
  {
    if ( a2 <= 1 )
      return (char)a1;
    v3 = v6;
    LoadKenText_58F1E(104, v6, 100);
  }
  else
  {
    if ( *a1 <= 1 )
      return (char)a1;
    v3 = (char *)&unk_178F79;
  }
  v4 = (char *)(a3 - 1);
  do
    ++v4;
  while ( *v4 );
  strcpy(v4, v3);
  return (char)a1;
}


//----- (0005C25B) --------------------------------------------------------
int sub_5C25B()
{
  word_192C80[0] = 630;
  word_192C82[0] = 351;
  word_192C84[0] = 90;
  word_192C86[0] = 473;
  word_192C88[0] = 134;
  word_192C8A = 631;
  word_192C8C = 351;
  word_192C8E = 138;
  word_192C90 = 473;
  word_192C92 = 182;
  word_192C94 = 632;
  word_192C96 = 351;
  word_192C98 = 186;
  word_192C9A = 473;
  word_192C9C = 230;
  word_192C9E = 633;
  word_192CA0 = 351;
  word_192CA2 = 234;
  word_192CA4 = 473;
  word_192CA6 = 278;
  word_192CA8 = 634;
  word_192CAA = 351;
  word_192CAC = 282;
  word_192CAE = 473;
  word_192CB0 = 326;
  word_192CB2 = 635;
  word_192CB4 = 351;
  word_192CB6 = 330;
  word_192CB8 = 473;
  word_192CBA = 374;
  word_192CBC = 636;
  word_192CBE = 351;
  word_192CC0 = 378;
  word_192CC2 = 473;
  word_192CC4 = 422;
  word_192CC6 = 637;
  word_192CC8 = 477;
  word_192CCA = 90;
  word_192CCC = 599;
  word_192CCE = 134;
  word_192CD0 = 638;
  word_192CD2 = 477;
  word_192CD4 = 138;
  word_192CD6 = 599;
  word_192CD8 = 182;
  word_192CDA = 639;
  word_192CDC = 477;
  word_192CDE = 186;
  word_192CE0 = 599;
  word_192CE2 = 230;
  word_192CE4 = 640;
  word_192CE6 = 477;
  word_192CE8 = 234;
  word_192CEA = 599;
  word_192CEC = 278;
  word_192CEE = 641;
  word_192CF0 = 477;
  word_192CF2 = 282;
  word_192CF4 = 599;
  word_192CF6 = 326;
  word_192CF8 = 642;
  word_192CFA = 477;
  word_192CFC = 330;
  word_192CFE = 599;
  word_192D00 = 374;
  word_192D02 = 643;
  word_192D04 = 477;
  word_192D06 = 378;
  word_192D08 = 599;
  word_192D0A = 422;
  word_192D0C = 644;
  word_192D0E = 0;
  word_192D10 = 0;
  word_192D12 = 639;
  word_192D14 = 479;
  return SetHelpList_1196B8((int)word_192C80, 15);
}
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
// 192CC6: using guessed type int16_t word_192CC6;
// 192CC8: using guessed type int16_t word_192CC8;
// 192CCA: using guessed type int16_t word_192CCA;
// 192CCC: using guessed type int16_t word_192CCC;
// 192CCE: using guessed type int16_t word_192CCE;
// 192CD0: using guessed type int16_t word_192CD0;
// 192CD2: using guessed type int16_t word_192CD2;
// 192CD4: using guessed type int16_t word_192CD4;
// 192CD6: using guessed type int16_t word_192CD6;
// 192CD8: using guessed type int16_t word_192CD8;
// 192CDA: using guessed type int16_t word_192CDA;
// 192CDC: using guessed type int16_t word_192CDC;
// 192CDE: using guessed type int16_t word_192CDE;
// 192CE0: using guessed type int16_t word_192CE0;
// 192CE2: using guessed type int16_t word_192CE2;
// 192CE4: using guessed type int16_t word_192CE4;
// 192CE6: using guessed type int16_t word_192CE6;
// 192CE8: using guessed type int16_t word_192CE8;
// 192CEA: using guessed type int16_t word_192CEA;
// 192CEC: using guessed type int16_t word_192CEC;
// 192CEE: using guessed type int16_t word_192CEE;
// 192CF0: using guessed type int16_t word_192CF0;
// 192CF2: using guessed type int16_t word_192CF2;
// 192CF4: using guessed type int16_t word_192CF4;
// 192CF6: using guessed type int16_t word_192CF6;
// 192CF8: using guessed type int16_t word_192CF8;
// 192CFA: using guessed type int16_t word_192CFA;
// 192CFC: using guessed type int16_t word_192CFC;
// 192CFE: using guessed type int16_t word_192CFE;
// 192D00: using guessed type int16_t word_192D00;
// 192D02: using guessed type int16_t word_192D02;
// 192D04: using guessed type int16_t word_192D04;
// 192D06: using guessed type int16_t word_192D06;
// 192D08: using guessed type int16_t word_192D08;
// 192D0A: using guessed type int16_t word_192D0A;
// 192D0C: using guessed type int16_t word_192D0C;
// 192D0E: using guessed type int16_t word_192D0E;
// 192D10: using guessed type int16_t word_192D10;
// 192D12: using guessed type int16_t word_192D12;
// 192D14: using guessed type int16_t word_192D14;


//----- (0005C510) --------------------------------------------------------
// PORT (vlna 69): doplnen REGISTROVY ARGUMENT (EAX) = ukazatel na zaznam
// hrace. asm ma v prologu `enter 0C8h, 0 / push eax / sub ebp, 82h`, takze
// spillnuty EAX skonci na [ebp'-4Ah] - a presne tam ho dekompilator vidi jako
// lokal `v47`, jenze uz nepoznal, ze se do nej neco ulozilo (nikde se
// nepriradi). Vsechny odvozene ukazatele (`v47 + 21`, `+ 37`, `+ 38`,
// `+ 2207`) tedy vychazely ze smeti -> pad v qmemcpy pri zapisu na 0x1AE3
// po vyberu rasy. Zaznam hrace ma 3753 bajtu (0xEA9), coz sedi s pouzitim
// `3753 * index + players_197F98` jinde v kodu.
// PORT (vlna 75): funkce VRACI hodnotu (v EDX), IDA ji zahodila (`void`).
// V asm konci vetev s vybranou rasou `mov edx, 1` a vetev ESC `xor edx, edx`,
// spolecny konec je `loc_5CF30: mov eax, edx`. Volajici `sub_CD435` dela
// `cmp ax, 1` a jen pri 1 pokracuje na generovani vesmiru.
int RaceSelectScreen_5C510_131(int base, int16_t *a1)
{
  int v1; // eax
  int v2; // ebx
  int v3; // ebx
  void *v4; // eax
  int16_t *v5; // edi
  int v6; // ecx
  int v7; // ebx
  int16_t v8; // dx
  int16_t v9; // ax
  int v10; // edx
  int v11; // eax
  int v12; // eax
  int v14; // esi
  int v15; // eax
  int16_t v16; // si
  int v17; // ebx
  void *v18; // eax
  int v19; // eax
  _BYTE *v20; // esi
  _BYTE *v21; // eax
  int v22; // eax
  int v23; // edx
  int v24; // eax
  int v25; // edx
  int16_t v26; // ax
  int v27; // eax
  int v29; // eax
  _DWORD *v30; // eax
  int v31; // eax
  _WORD *v32; // ecx
  int16_t v33; // dx
  int16_t v34; // ax
  int v35; // esi
  int16_t v36; // ax
  int16_t v38; // ax
  _DWORD *v39; // eax
  int v40; // eax
  _WORD *v41; // ecx
  int16_t v42; // dx
  int16_t v43; // ax
  int v44; // eax
  int16_t *v45; // [esp-4h] [ebp-4Eh]
  char *v46; // [esp-4h] [ebp-4Eh]
  int v47; // [esp+0h] [ebp-4Ah]
  char v48[100]; // [esp+4h] [ebp-46h] BYREF
  _BYTE v49[32]; // [esp+68h] [ebp+1Eh] BYREF
  // PORT (vlna 73): pole ma 14 prvku, ne 12. Registracni smycka v prologu
  // (`mov [edi+ebp+3Eh], ax`, `cmp ..., 0Eh; jl`) zapisuje indexy 0..13, tedy
  // i na ebp+56h a ebp+58h - a prave ty IDA odstepila jako samostatne
  // promenne `v51` (var_2C) a `v52` (var_2A). V C tim padem zustavaly nulove:
  // zapis `*(_WORD *)((char *)v50 + 2*12)` sel mimo pole. Dusledek: test
  // `if ( v61 == v52 )` byl pri necinnosti pravdivy (0 == 0) a hned v prvni
  // otacce smycky nastavil `word_19B856 = 1`, cimz obrazovka vyberu rasy
  // presla do rezimu "posledni rasa" a klik na rasu uz nikdy neotevrel
  // obrazovku voleb (`RaceNameScreen_5D2BB`).
  _WORD v50[14]; // [esp+88h] [ebp+3Eh]
#define v51 v50[12]
#define v52 v50[13]
  int16_t *v53; // [esp+A4h] [ebp+5Ah]
  _BYTE *v54; // [esp+A8h] [ebp+5Eh]
  char *v55; // [esp+ACh] [ebp+62h]
  int v56; // [esp+B0h] [ebp+66h]
  char *v57; // [esp+B4h] [ebp+6Ah]
  int v58; // [esp+B8h] [ebp+6Eh]
  unsigned int v59; // [esp+BCh] [ebp+72h]
  int v60 = 0; // [esp+C0h] [ebp+76h]
  int v61; // [esp+C4h] [ebp+7Ah]
  uint8_t v62[4]; // [esp+C8h] [ebp+7Eh] BYREF

  sub_113E92();
  DeactivateHelpList_1196F7();
  ClearFields_11C2F0();
  FadeOut_C5BB9();
  LoadPalette_1205E6(9, 0, 255);
  word_19B856 = 0;
  word_19B85A = 3;
  v1 = 0;
  do
  {
    v2 = (int16_t)v1++;
    word_19B820[v2] = 0;
  }
  while ( (int16_t)v1 < 14 );
  word_19B826 = 1;
  LoadRacePresets_5BC74(v1, 0);
  sub_5C25B();
  SetPageBack_124D7A();
  v3 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
  ServiceAudioTick_FE8BE(v3, 0, v3, a1);
  FlicDraw_12A478(0, 0, v3);
  v4 = CopyBackToOff_124E36();
  if ( (uint8_t)gameMode_199F3A > 1u )
  {
    v59 = -1000;
  }
  else
  {
    v4 = (void *)AddHotKey_114C72(asc_178F88, 0);
    v59 = (unsigned int)v4;
  }
  ServiceAudioTick_FE8BE((int)v4, 0, v3, a1);
  LOWORD(v60) = 0;
  do
  {
    v5 = (int16_t *)(2 * (int16_t)v60);
    v56 = (int16_t)(48 * ((int16_t)v60 % 7) + 90);
    v6 = dword_19B7A4[(int16_t)v60];
    v7 = (int)&unk_178F8A;
    v8 = 48 * ((int16_t)v60 % 7) + 90;
    v9 = 126 * ((int16_t)v60 / 7) + 351;
    LOWORD(v60) = v60 + 1;
    *(_WORD *)((char *)v50 + (_DWORD)v5) = AddToggleButtonField_11523B(
                                             v9,
                                             v8,
                                             (int)&unk_178F8A,
                                             (_WORD *)v6,
                                             (int)word_19B820 + (_DWORD)v5,
                                             &unk_178F8A,
                                             40);
  }
  while ( (int16_t)v60 < 14 );
  AssignAutoFunction_1191CA((int)DrawRaceSelectScreen_5BD97, 2);
  word_19B858 = 0;
  SetPageOff_124D41();
  DrawRaceSelectScreen_5BD97();
  v10 = 255;
  SetPaletteDarkness_132C80(100);
  v11 = ClearPaletteChanged_131922(0, 255);
  TogglePagesWithAudio_1077D(v11, 255, (int)&unk_178F8A, v5);
  FadeIn_C5C44();
  v47 = base;   /* vlna 69: spillnuty EAX, viz komentar u hlavicky */
  v57 = (char *)(v47 + 21);
  v54 = (_BYTE *)(v47 + 2207);
  v53 = (int16_t *)(v47 + 38);
  v12 = v47 + 1;
  v58 = 0;
  v55 = (char *)(v47 + 1);
  while ( 1 )
  {
    if ( (_WORD)v58 )
    {
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      ReleaseBlock_1113CC(mainPool_192ED4, 1);
      FadeOut_C5BB9();
      /* vlna 75: navesti LABEL_95 uz nikdo nepouziva */
      // vlna 70: `JUMPOUT(0x5BD91)` je NO-OP - obrazovka vyberu rasy se
      // proto nikdy neukoncila a zustala viset na vyberu obrazku.
      // loc_5BD91 = `pop edi/esi/edx/ecx/ebx / retn`, tedy navrat.
      return 1;   /* vlna 75: asm `mov edx, 1` -> `mov eax, edx` */
    }
    v61 = GetInput_1171AB(v12, v10, v7, v6);
    word_19B85A = (uint16_t)GetHoverField_114177() - v50[0];
    if ( (uint16_t)word_19B85A >= 0xEu )
      word_19B85A = word_19B858;
    LOWORD(v60) = 0;
    while ( (int16_t)v60 < 13 )
    {
      v10 = v61;
      if ( (_WORD)v61 == v50[(int16_t)v60] && !byte_19B848[(int16_t)v60] )
      {
        if ( word_19B856 )
        {
          if ( (uint8_t)gameMode_199F3A > 1u && !sub_FBEE1(v60, v61, v7, v5) )
          {
LABEL_58:
            LoadKenText_58F1E(72, v48, 100);
            ShowMessage_77423((int)v48);
            SetPageBack_124D7A();
            v7 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
            v10 = 0;
            FlicDraw_12A478(0, 0, v7);
            CopyBackToOff_124E36();
            goto LABEL_59;
          }
          v6 = (int16_t)v60;
          v7 = 31;
          MemCopy_12779E(v54, (_BYTE *)dword_19B7DC[(int16_t)v60], 0x1Fu);
          v10 = v47;
          *(_BYTE *)(v47 + 37) = v60;
          v46 = v57;
          strcpy(v57, (char *)dword_192630[v6]);
          v5 = (int16_t *)v46;
          DeactivateAutoFunction_119281();
          ClearFields_11C2F0();
          v29 = CustomRaceScreen_5A3BC(v47, v47, 31, v6);   /* vlna 70: `cmp ax, 1` v asm */
          if ( (_WORD)v29 == 1 )
          {
            v58 = v29;
            byte_19B848[v6] = 1;
          }
          else
          {
            if ( (uint8_t)gameMode_199F3A < 2u )
              byte_19B848[(int16_t)v60] = 0;
            else
              sub_FBF76(v60);
            v30 = ReleaseBlock_1113CC(mainPool_192ED4, v47);
            LoadRacePresets_5BC74((int)v30, v47);
            SetPageBack_124D7A();
            v31 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
            FlicDraw_12A478(0, 0, v31);
            CopyBackToOff_124E36();
            if ( (uint8_t)gameMode_199F3A > 1u )
              v59 = -1000;
            else
              v59 = AddHotKey_114C72(asc_178F88, 0);
            LOWORD(v60) = 0;
            do
            {
              v5 = (int16_t *)(2 * (int16_t)v60);
              v56 = (int16_t)(48 * ((int16_t)v60 % 7) + 90);
              v32 = (_WORD *)dword_19B7A4[(int16_t)v60];
              v33 = 48 * ((int16_t)v60 % 7) + 90;
              v34 = 126 * ((int16_t)v60 / 7) + 351;
              LOWORD(v60) = v60 + 1;
              *(_WORD *)((char *)v50 + (_DWORD)v5) = AddToggleButtonField_11523B(
                                                       v34,
                                                       v33,
                                                       (int)&unk_178F8A,
                                                       v32,
                                                       (int)word_19B820 + (_DWORD)v5,
                                                       &unk_178F8A,
                                                       40);
            }
            while ( (int16_t)v60 < 13 );
            v7 = (int)&unk_178F8A;
            v6 = dword_19B7D8;
            v10 = 2;
            v52 = AddToggleButtonField_11523B(
                    477,
                    378,
                    (int)&unk_178F8A,
                    (_WORD *)dword_19B7D8,
                    (int)&word_19B820[(int16_t)v60],
                    &unk_178F8A,
                    40);
            AssignAutoFunction_1191CA((int)DrawRaceSelectScreen_5BD97, 2);
            sub_5C25B();
            word_19B856 = 0;
          }
        }
        else
        {
          if ( (uint8_t)gameMode_199F3A > 1u && !sub_FBEE1(v60, v61, v7, v5) )
            goto LABEL_58;
          MarkTime_12C2A0();
          v14 = (int16_t)v60;
          ReleaseTime_12C2C6(5);
          ClearFields_11C2F0();
          MemCopy_12779E(v54, (_BYTE *)dword_19B7DC[v14], 0x1Fu);
          *(_BYTE *)(v47 + 37) = v60;
          v45 = (int16_t *)v57;
          strcpy(v57, (char *)dword_192630[v14]);
          v5 = v45;
          DeactivateHelpList_1196F7();
          do
          {
            v15 = RaceNameScreen_5D2BB(v55, (int16_t)v60, v45);
            v16 = v15;
            v6 = v15;
            SetPageBack_124D7A();
            v17 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
            FlicDraw_12A478(0, 0, v17);
            v18 = CopyBackToOff_124E36();
            TogglePagesWithAudio_1077D((int)v18, 0, v17, v45);
            word_19B858 = v60;
            if ( v16 == 1 )
            {
              // PORT (vlna 77): DRUHY vyskyt teze chyby jako v CustomRaceScreen_5A3BC (vlna 75) -
              // tady na ceste PRIMEHO vyberu rasy (bez Custom). Asm dela
              // `mov eax, [ebp+82h+var_28] / call sub_5D03C / add ecx, eax`,
              // tedy `v6 += sub_5D03C(...)`; IDA navratovou hodnotu zahodila a
              // pricetla neinicializovane `v19`. Dusledek: `v6` se nikdy
              // nedostalo na 2, smycka `while (v6 == 1)` skoncila else-vetvi,
              // ktera vraci zpet na vyber rasy - a protoze `sub_5D03C` pred
              // odchodem stmiva paletu (`SetMouseList_123E6C`) a tahle vetev uz zadny
              // fade-in nedela, byla obrazovka pokazde tmavsi.
              v19 = sub_5D03C(v53, 0, v17);
              v6 += v19;
              if ( (_WORD)v6 != 2 )
                LoadRacePresets_5BC74(v19, 0);   /* wave 184: 5C7E8 - eax is still the sub_5D03C result */
            }
          }
          while ( (_WORD)v6 == 1 );
          if ( (_WORD)v6 == 2 )
          {
            v20 = v54;
            v10 = 1;
            do
            {
              v7 = (int16_t)v10;
              v21 = &v20[(int16_t)v10];
              if ( *v21 )
              {
                v7 = 3 * (int16_t)v10;
                v6 = (char)*v21;
                LOBYTE(v7) = byte_17D1F9[v6 + v7];
                *v21 = v7;
              }
              else
              {
                *v21 = 0;
              }
              ++v10;
            }
            while ( (int16_t)v10 < 10 );
            v58 = 1;
            byte_19B848[(int16_t)v60] = 1;
          }
          else
          {
            if ( (uint8_t)gameMode_199F3A < 2u )
              byte_19B848[(int16_t)v60] = 0;
            else
              sub_FBF76(v60);
            sub_5C25B();
            SetPageBack_124D7A();
            v22 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
            FlicDraw_12A478(0, 0, v22);
            CopyBackToOff_124E36();
            word_19B858 = 0;
            v23 = 0;
            do
            {
              v24 = (int16_t)v23++;
              word_19B820[v24] = 0;
            }
            while ( (int16_t)v23 < 14 );
            word_19B820[word_19B85A] = 1;
            if ( (uint8_t)gameMode_199F3A > 1u )
              v59 = -1000;
            else
              v59 = AddHotKey_114C72(asc_178F88, v23);
            LOWORD(v60) = 0;
            do
            {
              v5 = (int16_t *)(2 * (int16_t)v60);
              v56 = (int16_t)(48 * ((int16_t)v60 % 7) + 90);
              v6 = dword_19B7A4[(int16_t)v60];
              v7 = (int)&unk_178F8A;
              v25 = v56;
              v26 = 126 * ((int16_t)v60 / 7) + 351;
              LOWORD(v60) = v60 + 1;
              *(_WORD *)((char *)v50 + (_DWORD)v5) = AddToggleButtonField_11523B(
                                                       v26,
                                                       v56,
                                                       (int)&unk_178F8A,
                                                       (_WORD *)v6,
                                                       (int)word_19B820 + (_DWORD)v5,
                                                       &unk_178F8A,
                                                       40);
            }
            while ( (int16_t)v60 < 14 );
            SetPageOff_124D41();
            DrawRaceSelectScreen_5BD97();
            TogglePagesWithAudio_1077D(0, v25, (int)&unk_178F8A, v5);
            v10 = 2;
            AssignAutoFunction_1191CA((int)DrawRaceSelectScreen_5BD97, 2);
          }
        }
      }
LABEL_59:
      LOWORD(v60) = v60 + 1;
    }
    if ( (_WORD)v61 == (_WORD)v59 )
    {
      if ( word_19B856 != 1 )
      {
        ClearFields_11C2F0();
        DeactivateAutoFunction_119281();
        ReleaseBlock_1113CC(mainPool_192ED4, v10);
        return 0;   /* vlna 75: asm `xor edx, edx` */
      }
      word_19B856 = 0;
      RestoreFieldCount_119400((int16_t)v51);
      v7 = (int)&unk_178F8A;
      v10 = 378;
      v6 = dword_19B7D8;
      v52 = AddToggleButtonField_11523B(477, 378, (int)&unk_178F8A, (_WORD *)dword_19B7D8, (int)&unk_19B83A, &unk_178F8A, 40);
    }
    v12 = v61;
    if ( (_WORD)v61 == v52 )
    {
      v10 = (int)aRb_0;
    v12 = fopen(aLastraceRac, aRb);
      v35 = v12;
      v5 = (int16_t *)v12;
      if ( word_19B856 )
      {
        if ( v12 )
        {
          fread(v49, 31, 1, v12);
          MemCopy_12779E(v54, (_BYTE *)dword_19B810, 0x1Fu);
          v6 = v35;
          fread(v62, 1, 1, v35);
          *(_BYTE *)(v47 + 37) = v62[0];
          if ( (uint8_t)gameMode_199F3A <= 1u || sub_FBEE1(v60, v47, 1, v5) )
          {
            v7 = 1;
            v10 = 15;
            v6 = (int)v5;
            fread(v57, 15, 1, v5);
            DeactivateAutoFunction_119281();
            ClearFields_11C2F0();
            word_19B858 = v62[0];
            fclose(v5);
            v29 = CustomRaceScreen_5A3BC(v47, 15, 1, (int)v5);   /* vlna 70 */
            if ( (int16_t)v29 == 1 )   /* wave 184: 5CD0E cmp ax, 1 */
            {
              v12 = v62[0];
              v58 = 1;
              byte_19B848[v62[0]] = 1;
            }
            else
            {
              if ( (uint8_t)gameMode_199F3A < 2u )
                byte_19B848[v62[0]] = 0;
              else
                sub_FBF76(v62[0]);
              v39 = ReleaseBlock_1113CC(mainPool_192ED4, 15);
              LoadRacePresets_5BC74((int)v39, 15);
              SetPageBack_124D7A();
              v40 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
              FlicDraw_12A478(0, 0, v40);
              CopyBackToOff_124E36();
              if ( (uint8_t)gameMode_199F3A > 1u )
                v59 = -1000;
              else
                v59 = AddHotKey_114C72(asc_178F88, 0);
              LOWORD(v60) = 0;
              do
              {
                v5 = (int16_t *)(2 * (int16_t)v60);
                v56 = (int16_t)(48 * ((int16_t)v60 % 7) + 90);
                v41 = (_WORD *)dword_19B7A4[(int16_t)v60];
                v42 = 48 * ((int16_t)v60 % 7) + 90;
                v43 = 126 * ((int16_t)v60 / 7) + 351;
                LOWORD(v60) = v60 + 1;
                *(_WORD *)((char *)v50 + (_DWORD)v5) = AddToggleButtonField_11523B(
                                                         v43,
                                                         v42,
                                                         (int)&unk_178F8A,
                                                         v41,
                                                         (int)word_19B820 + (_DWORD)v5,
                                                         &unk_178F8A,
                                                         40);
              }
              while ( (int16_t)v60 < 13 );
              v7 = (int)&unk_178F8A;
              v6 = dword_19B7D8;
              v10 = 2;
              v52 = AddToggleButtonField_11523B(477, 378, (int)&unk_178F8A, (_WORD *)dword_19B7D8, (int)&unk_19B83A, &unk_178F8A, 40);
              AssignAutoFunction_1191CA((int)DrawRaceSelectScreen_5BD97, 2);
              v12 = sub_5C25B();
              word_19B856 = 0;
            }
          }
          else
          {
            fclose(v5);
            LoadKenText_58F1E(72, v48, 100);
            ShowMessage_77423((int)v48);
            SetPageBack_124D7A();
            v7 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
            v10 = 0;
            FlicDraw_12A478(0, 0, v7);
            v12 = (int)CopyBackToOff_124E36();
          }
        }
      }
      else
      {
        word_19B856 = 1;
        LOWORD(v12) = RestoreFieldCount_119400((int16_t)v51);
        if ( v35 )
        {
          v10 = 378;
          v36 = 477;
          v6 = dword_19B840;
          v7 = (int)&currentScreen_199A08;
          if ( (char)currentScreen_199A08 < 15 )   /* 1.50 5CC51: loc_F4F8D - the 1.40 source already has it */
          {
            v7 = (int)&unk_178F8A;
            v36 = AddToggleButtonField_11523B(477, 378, (int)&unk_178F8A, (_WORD *)dword_19B840, (int)&unk_19B83A, &unk_178F8A, 40);
          }
          v52 = v36;
          v12 = fclose(v35);
        }
        else
        {
          v52 = -1000;
        }
      }
    }
    if ( !(_WORD)v58 )
    {
      if ( word_19994C )
      {
        SetPageBack_124D7A();
        v6 = 479;
        Fill_128C32(0, 0, 639, 479, 0);
        v7 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
        v10 = 0;
        FlicDraw_12A478(0, 0, v7);
        CopyBackToOff_124E36();
        word_19994C = 0;
      }
      SetPageOff_124D41();
      DrawRaceSelectScreen_5BD97();
      v12 = TogglePagesWithAudio_1077D(0, v10, v7, v5);
    }
  }
}
#undef v51   /* vlna 73 */
#undef v52
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 192630: using guessed type int dword_192630[];
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F3A: using guessed type char gameMode_199F3A;
// 19B7A4: using guessed type int dword_19B7A4[13];
// 19B7D8: using guessed type int dword_19B7D8;
// 19B7DC: using guessed type int dword_19B7DC[13];
// 19B810: using guessed type int dword_19B810;
// 19B820: using guessed type int16_t word_19B820[3];
// 19B826: using guessed type int16_t word_19B826;
// 19B840: using guessed type int dword_19B840;
// 19B856: using guessed type int16_t word_19B856;
// 19B858: using guessed type int16_t word_19B858;
// 19B85A: using guessed type int16_t word_19B85A;


//----- (0005CF37) --------------------------------------------------------
void sub_5CF37()
{
  int v0; // eax
  int16_t v1; // cx
  int v2; // eax
  int16_t v3; // [esp+0h] [ebp-4h]

  v0 = LbxCacheLoad_127C27((int)aRaceselLbx_0, 32, lbxCachePool_193174);
  v1 = 0;
  FlicDraw_12A478(55, 67, v0);
  while ( 1 )
  {
    if ( !byte_19B814[v1] )
    {
      if ( v1 == 3 || v1 == 7 )
        v3 = -1;
      else
        v3 = 0;
      v2 = LbxCacheLoad_127C27((int)aRaceselLbx_0, 8 * word_19B858 + v1 + 34, lbxCachePool_193174);
      FlicDraw_12A478(
        124 * (v1 % 4) + v3 + 96,
        136 * ((int)(v1 - (__CFSHL__((uint64_t)v1 >> 32, 2) + 4 * ((uint64_t)v1 >> 32))) >> 2) + 145,
        v2);
    }
    if ( ++v1 >= 8 )
    {
      // PORT (vlna 75): `JUMPOUT(0x5BD90)` je NO-OP, takze se `while (1)`
      // nikdy neukoncil. `v1` rostlo dal, `byte_19B814[v1]` se cetlo mimo
      // pole a index polozky LBX `8 * word_19B858 + v1 + 34` prerostl pocet
      // zaznamu racesel.lbx - hra pak sama spadla pres svou fatalni chybu
      // ("racesel.lbx [entry 0] exceeds number of LBX entries").
      // `locret_5BD90` je pritom `leave / pop edi/esi/edx/ecx/ebx / retn`,
      // tedy proste navrat.
      return;
    }
  }
}
// 193174: using guessed type int lbxCachePool_193174;
// 19B858: using guessed type int16_t word_19B858;


//----- (0005D03C) --------------------------------------------------------
// PORT (vlna 75): funkce VRACI hodnotu, IDA ji zahodila (`void`). V asm
// konci ESC vetev `xor eax, eax` a vetev s vybranou barvou `mov eax, 1`,
// a volajici dela `add esi, eax` (= `v36 += sub_5D03C(...)`). Bez toho se
// smycka `do { ... } while (v36 == 1)` v CustomRaceScreen_5A3BC nikdy neukoncila a hra
// se po vyberu barvy vlajky vratila na obrazovku vlastnosti rasy misto
// toho, aby zacala generovat vesmir.
int sub_5D03C(int16_t *a1, int a2, int a3)
{
  int v4; // ebx
  int v5; // eax
  int v6; // eax
  int v7; // edx
  int v8; // ecx
  int v9; // esi
  int16_t v10; // ax
  int16_t v11; // dx
  unsigned int v12; // eax
  int16_t v13; // si
  int16_t v14; // cx
  int v16; // eax
  int v17; // eax
  char v18[96]; // [esp+0h] [ebp-74h] BYREF
  int v19; // [esp+60h] [ebp-14h]
  int v20; // [esp+64h] [ebp-10h]
  int v21; // [esp+68h] [ebp-Ch]
  int16_t i; // [esp+6Ch] [ebp-8h]
  int v23; // [esp+70h] [ebp-4h]

  TogglePagesWithAudio_1077D((int)a1, a2, a3, a1);
  v4 = lbxCachePool_193174;
  v5 = LbxCacheLoad_127C27((int)aRaceselLbx_0, 32, lbxCachePool_193174);
  v6 = FlicUnpackIfNeeded_12B79D(v5);
  TogglePagesWithAudio_1077D(v6, 32, v4, a1);
  v23 = 0;
  AssignAutoFunction_1191CA((int)sub_5CF37, 2);
  word_192C80[0] = 676;
  word_192C82[0] = 0;
  word_192C84[0] = 0;
  word_192C86[0] = 639;
  v7 = 1;
  word_192C88[0] = 479;
  SetHelpList_1196B8((int)word_192C80, 1);
  while ( !(_WORD)v23 )
  {
    ClearFields_11C2F0();
    for ( i = 0; i < 8; ++i )
    {
      if ( i == 3 || i == 7 )
        v8 = -1;
      else
        v8 = 0;
      v4 = i;
      if ( byte_19B814[i] )
      {
        *(_WORD *)&v18[2 * i + 80] = -1000;
      }
      else
      {
        v20 = 136 * ((int)(i - (__CFSHL__((uint64_t)i >> 32, 2) + 4 * ((uint64_t)i >> 32))) >> 2);
        v19 = (int16_t)(v20 + 242);
        v10 = v8;
        v21 = 124 * (i % 4);
        v11 = v8 + 179;
        v8 = v19;
        v4 = (int16_t)(v21 + v11);
        v7 = (int16_t)(v20 + 144);
        v9 = 2 * i;
        *(_WORD *)&v18[v9 + 80] = AddHiddenField_11438B(v21 + v10 + 96, v7, v4, v19, &unk_178F8A, 41);
      }
    }
    i = 0;
    v12 = AddHotKey_114C72(asc_178F88, v7);
    v13 = v12;
    v14 = GetInput_1171AB(v12, v7, v4, v8);
    do
    {
      if ( v14 == *(_WORD *)&v18[2 * i + 80] )
      {
        if ( (uint8_t)gameMode_199F3A <= 1u || sub_FBE75(i, a1) )
        {
          *(_BYTE *)a1 = i;
          v23 = 1;
          byte_19B814[i] = 1;
        }
        else
        {
          v4 = 80;
          v7 = (int)v18;
          LoadKenText_58F1E(105, v18, 80);
          ShowMessage_77423((int)v18);
        }
      }
      ++i;
    }
    while ( i < 8 );
    if ( v14 == v13 )
    {
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      word_1999AA = 0;
      return 0;   /* vlna 75: asm `xor eax, eax` */
    }
    if ( !(_WORD)v23 )
    {
      SetPageOff_124D41();
      sub_5CF37();
      TogglePagesWithAudio_1077D(0, v7, v4, a1);
    }
  }
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  word_17CF82[0] = 7;
  SetMouseList_123E6C((int)word_17CF82, 1);
  SetPageOff_124D41();
  sub_5CF37();
  TogglePagesWithAudio_1077D(0, 1, v4, a1);
  return 1;   /* vlna 75: asm `mov eax, 1`, pak locret_5BD90 */
}
// 17CF82: using guessed type int16_t word_17CF82;
// 192C80: using guessed type int16_t word_192C80[];
// 192C82: using guessed type int16_t word_192C82[];
// 192C84: using guessed type int16_t word_192C84[];
// 192C86: using guessed type int16_t word_192C86[];
// 192C88: using guessed type int16_t word_192C88[];
// 193174: using guessed type int lbxCachePool_193174;
// 1999AA: using guessed type int16_t word_1999AA;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (0005D273) --------------------------------------------------------
int DrawRaceNameScreen_5D273()
{
  int v0; // eax
  int result; // eax

  if ( word_19994C )
  {
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    v0 = LbxCacheLoad_127C27((int)aRaceoptLbx, 0, lbxCachePool_193174);
    return FlicDraw_12A478(0, 0, v0);
  }
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;


//----- (0005D2BB) --------------------------------------------------------
int RaceNameScreen_5D2BB(char *a1, int a2, int16_t *a3)
{
  int v3 = 0; // eax
  int16_t v4; // ax
  int16_t v5; // ax
  uint8_t v6; // al
  char *v7; // esi
  int v8 = 0; // edx
  int16_t v10; // [esp-4h] [ebp-6Ch]
  char v12[80]; // [esp+4h] [ebp-64h] BYREF
  char v13[20]; // [esp+54h] [ebp-14h] BYREF

  LOWORD(v3) = ClearFields_11C2F0();
  TogglePagesWithAudio_1077D(v3, a2, a2, a3);
  AssignAutoFunction_1191CA((int)DrawRaceNameScreen_5D273, 1);
  MarkBlock_1112EC(mainPool_192ED4, 1);
  v4 = Random_1247A0(8u);
  dword_19B81C = (int)LbxReloadNextRecords_126C37((int)aRacenameLbx_0, 0, mainPool_192ED4, (int16_t)(8 * a2 + v4 - 1), 1u, 20);
  strcpy(v13, (char *)dword_19B81C);
  LoadKenText_58F1E(106, v12, 80);
  v10 = sub_923C4();
  v5 = sub_923BE();
  HIWORD(v8) = 0;
  v6 = sub_91BB4((char *)dword_19B81C, 20, 102, v12, v5, v10);
  v7 = (char *)dword_19B81C;
  LOWORD(v8) = v6;
  if ( !*(_BYTE *)dword_19B81C )
    v7 = v13;
  strcpy(a1, v7);
  ReleaseBlock_1113CC(mainPool_192ED4, v8);
  ClearFields_11C2F0();
  return v8;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19B81C: using guessed type int dword_19B81C;


