#include <stdarg.h>
#include "orion_common.h"

/* star system info, message boxes, help pages (0xA2123 - 0xA74C5) */

//----- (000A2123) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
/* wave 174: real frame. `push esi/edi; enter 0B8h,0; push eax,edx,ebx,ecx;
   sub ebp,6Ah` and `retn 18h`: fastcall(a1..a4) plus six stack arguments.
   IDA slot map (arg_N lives at [ebp_real + N - 0x5A]):
     arg_6A a5 (word, planet index)  arg_6E a6  arg_72 a7
     arg_76 a8 (int16_t *)  arg_7A a9 (int16_t *)  arg_7E a10 (byte)
     var_52/56/5A/5E = spilled eax/edx/ebx/ecx; arg_2E..arg_56 = locals.
   HIWORD/SHIWORD of the 16-byte phantom meant IDA word 7 = arg_42 (x),
   not word 1 as the port macro reads. */
int DrawPlanetDescription_A2123(int a1, int a2, int a3, int a4, int16_t a5, int a6, int a7, int16_t *a8, int16_t *a9, char a10)
{
  char buf_2E[8];     /* arg_2E - colour ramp from BuildColorRamp_8E5C5 */
  int loc_36;         /* arg_36 */
  int loc_3A;         /* arg_3A */
  int loc_3E;         /* arg_3E - text y */
  int loc_42;         /* arg_42 - text x */
  int loc_46;         /* arg_46 */
  uint8_t loc_4A;     /* arg_4A */
  uint8_t loc_4E;     /* arg_4E */
  uint8_t loc_52;     /* arg_52 - line height */
  uint8_t loc_56;     /* arg_56 */
  _BOOL1 v25; // al
  int16_t v26; // cx
  int16_t v27; // bx
  int16_t v28; // dx
  int16_t v29; // ax
  char *v30; // ebx
  int16_t *v31; // edx
  int16_t v32; // ax
  char v33; // al
  char *v34; // eax
  int64_t v35; // rax
  char *v36; // edi
  char *v37; // esi
  char *v38; // edi
  int16_t *v39; // edx
  int16_t v40; // ax
  int64_t v41; // rax
  int16_t *v42; // edx
  int16_t v43; // ax
  int16_t v44; // ax
  char *v45; // eax
  int64_t v46; // rax
  char *v47; // eax
  int v48; // eax
  int16_t *v49; // edx
  int v50; // eax
  int16_t *v51; // edx
  int16_t v52; // ax
  int v53; // eax
  int v54; // eax
  int result; // eax
  int v56; // [esp-18h] [ebp-D0h]
  int v57; // [esp-14h] [ebp-CCh]
  int v58; // [esp+5Ah] [ebp-5Eh]
  int v59; // [esp+5Eh] [ebp-5Ah]
  int v60; // [esp+62h] [ebp-56h]
  int v61; // [esp+66h] [ebp-52h]
  char var4E[79]; // [esp+6Ah] [ebp-4Eh] BYREF
  char _B9; // [esp+B9h] [ebp+1h] BYREF
  char vars2[60]; // [esp+BAh] [ebp+2h] BYREF - up to arg_2E (ebp_real - 2Ch): 3Ch bytes (was 10, overrun by "%s (%s...")

  v61 = a1;   /* wave 174: var_52 = spilled eax */
  v60 = a2;   /* var_56 = spilled edx */
  v59 = a3;   /* var_5A = spilled ebx */
  v58 = a4;   /* var_5E = spilled ecx */
  loc_3A = 2;
  loc_36 = 1;
  loc_46 = 0;
  if ( byte_199F26
    || HasColonyAtStar_79D1C(currentPlayer_19999C, planets_1930D4[a5].star)
    || (v25 = Hook150_1E507C(currentPlayer_19999C)) )   /* 1.50 A217E */
  {
    v25 = 1;
  }
  loc_56 = v25;
  *a8 = 0;
  *a9 = 12;
  dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 73, lbxCachePool_193174);
  qmemcpy(buf_2E, BuildColorRamp_8E5C5((uint16_t)loc_3A, 60, 67), 8u);
  v26 = (uint16_t)planets_1930D4[a5].colony;
  if ( v26 <= -1 )
    v27 = -1;
  else
    v27 = (int8_t)colonies_192B18[v26].owner;
  SetFontStyle_120BB5((int16_t)loc_3A, (int)buf_2E);
  SetFontCharSpacing_120E8C((int16_t)loc_36);
  loc_52 = GetFontHeight_122259() + 1;
  loc_42 = a6 + v59 + v61 + 6;
  loc_3E = a7 + v58 + v60 + 7;
  loc_4E = planets_1930D4[a5].type == 2;
  if ( loc_4E )
  {
    strcpy(vars2, GetHString_7A990(0x15Fu));
    if ( a10 )
    {
LABEL_10:
      v28 = (uint16_t)loc_3E;
      v29 = (uint16_t)loc_42;
      v30 = vars2;
LABEL_11:
      Print_1212B3(v29, v28, (int)v30);
      goto LABEL_62;
    }
    goto LABEL_12;
  }
  if ( planets_1930D4[a5].type == 1 )
  {
    strcpy(vars2, GetHString_7A990(0x160u));
    if ( a10 )
      goto LABEL_10;
LABEL_12:
    v31 = a8;
    v32 = GetStringWidth_12066F((int)vars2);
    if ( v32 <= *v31 )
      goto LABEL_62;
    goto LABEL_61;
  }
  if ( v26 <= -1 )
    v33 = planets_1930D4[a5].climate;
  else
    v33 = colonies_192B18[v26].climate;
  loc_4A = v33;
  /* vlna 89: asm `movsx eax, [arg_6A] / call GetPlanetNameRaw_77B42 / push eax` - arg_6A je
     tyz index jako o dva radky vyse (a5); IDA argument i navratovou
     hodnotu zahodila, v34 bylo neinicializovane */
  v34 = GetPlanetNameRaw_77B42((int16_t)a5);
  sprintf(vars2, "%s ", v34);
  /* vlna 89: asm ma pred sprintf `movsx edx, cx` a po nem `cmp edx, -1 / jle ...`
     a dal `imul edx, 169h` - tedy podminka nad v26, ne nad navratovou hodnotou
     sprintf. IDA z toho udelala HIDWORD(v35) = smeti indexujici ((uint8_t*)colonies_192B18). */
  if ( v26 > -1 )
  {
    v35 = 361 * v26;
    sprintf(var4E, "(%s", (char *)((uint8_t*)players_197F98 + 3753 * v27 + 21));
    v36 = (char *)vars2 - 1;   /* vlna 124: cil je sousedni buffer vars2, ne &_B9 */
    do
      ++v36;
    while ( *v36 );
    strcpy(v36, var4E);
    if ( *(_BYTE *)((uint32_t)v35 + (uint8_t*)colonies_192B18 + 6) )
      v37 = GetHString_7A990(0x161u);
    else
      v37 = asc_179C33;
    v38 = (char *)vars2 - 1;   /* vlna 124: cil je sousedni buffer vars2, ne &_B9 */
    do
      ++v38;
    while ( *v38 );
    strcpy(v38, v37);
  }
  if ( a10 )
  {
    Print_1212B3((int16_t)loc_42, (int16_t)loc_3E, (int)vars2);
    SetFontStyle_120BB5((int16_t)loc_3A, (int)buf_2E);
    SetFontCharSpacing_120E8C((int16_t)loc_36);
  }
  else
  {
    v39 = a8;
    v40 = GetStringWidth_12066F((int)vars2);
    if ( v40 > *v39 )
      *v39 = v40;
  }
  v41 = sprintf(
          var4E,
          "%s, %s",
          (char *)dword_192BE0[planets_1930D4[a5].size],
          (char *)dword_18F990[loc_4A]);
  if ( a10 )
  {
    LOWORD(v41) = loc_52;
    loc_3E += v41;
    Print_1212B3((int16_t)loc_42, (int16_t)loc_3E, (int)var4E);
  }
  else
  {
    *a9 += loc_52;
    v42 = a8;
    v43 = GetStringWidth_12066F((int)var4E);
    if ( v43 > *v42 )
      *v42 = v43;
  }
  v57 = (int16_t)sub_E0B4F((int16_t *)(17 * a5 + (uint8_t*)planets_1930D4), currentPlayer_19999C);   /* wave 182: 0xA24AD/0xA24F4 cwde / push eax */
  if ( v26 <= -1 )
  {
    v47 = GetHString_7A990(0x162u);
    v46 = sprintf(var4E, v47, v57);
  }
  else
  {
    v56 = colonies_192B18[v26].population;
    v45 = GetHString_7A990(0x181u);
    v46 = sprintf(var4E, v45, v56, v57);
  }
  if ( a10 )
  {
    LOWORD(v46) = loc_52;
    loc_3E += v46;
    v48 = Print_1212B3((int16_t)loc_42, (int16_t)loc_3E, (int)var4E);
  }
  else
  {
    *a9 += loc_52;
    v49 = a8;
    v48 = GetStringWidth_12066F((int)var4E);
    if ( (int16_t)v48 > *v49 )
      *v49 = v48;
  }
  LOWORD(v48) = loc_52;
  loc_3E += v48;
  *a9 += loc_52;
  v50 = (uint8_t*)planets_1930D4 + 17 * a5;
  if ( *(_BYTE *)(v50 + 6) == 1 )
    sprintf(var4E, "%s", (char *)dword_192BF4[*(uint8_t *)(v50 + 10)]);
  else
    sprintf(
      var4E,
      "%s, %s",
      (char *)dword_192BF4[*(uint8_t *)(v50 + 10)],
      (char *)dword_192C74[*(uint8_t *)(v50 + 6)]);
  if ( a10 )
  {
    Print_1212B3((int16_t)loc_42, (int16_t)loc_3E, (int)var4E);
  }
  else
  {
    v51 = a8;
    v52 = GetStringWidth_12066F((int)var4E);
    if ( v52 > *v51 )
      *v51 = v52;
  }
  if ( v26 > -1 && loc_56 )
  {
    loc_46 = sub_A58CE(
      v26,
      (int16_t)loc_42,
      (int16_t *)&loc_3E,
      a8,
      (_WORD *)a9,
      loc_52,
      a10);   /* wave 174: asm 0xA262C `mov [ebp+arg_46], eax` */
  }
  v54 = 17 * a5 + (uint8_t*)planets_1930D4;
  if ( *(_BYTE *)(v54 + 15) && *(_BYTE *)(v54 + 15) != 11 )
  {
    if ( !(uint16_t)loc_46 )
    {
      loc_3E += 4;
      *a9 += 4;
    }
    LOWORD(v54) = loc_52;
    loc_3E += v54;
    *a9 += loc_52;
    if ( a10 )
    {
      v28 = (uint16_t)loc_3E;
      v30 = (char *)dword_18F9B8[(int8_t)planets_1930D4[a5].special];
      v29 = (uint16_t)loc_42;
      goto LABEL_11;
    }
    v31 = a8;
    v32 = GetStringWidth_12066F(dword_18F9B8[(int8_t)planets_1930D4[a5].special]);
    if ( v32 <= *v31 )
      goto LABEL_62;
LABEL_61:
    *v31 = v32;
  }
LABEL_62:
  result = (int)(intptr_t)a9;   /* asm 0xA26D0 `mov eax, [ebp+arg_7A]` */
  *a9 += 2;
  return result;
}
// A2240: inconsistent variable size for '^11C.16'
// A2627: inconsistent variable size for '^154.16'
// A21A3: inconsistent variable size for '^154.16'
// A2477: inconsistent variable size for '^154.16'
// A2540: inconsistent variable size for '^154.16'
// A2567: inconsistent variable size for '^154.16'
// A2662: inconsistent variable size for '^154.16'
// A2674: inconsistent variable size for '^154.16'
// A26D0: inconsistent variable size for '^154.16'
// A26D6: inconsistent variable size for '^154.16'
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18F990: using guessed type int dword_18F990[];
// 18F9B8: using guessed type int dword_18F9B8[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192BE0: using guessed type int dword_192BE0[];
// 192BF4: using guessed type int dword_192BF4[];
// 192C74: using guessed type int dword_192C74[];
// 193070: using guessed type int dword_193070;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F26: using guessed type char byte_199F26;


//----- (000A26E3) --------------------------------------------------------
int16_t DrawFleetDescription_A26E3(int a1, int a2, int a3, int a4, int a5, int16_t *a6, int16_t *a7, int a8)
{
  int v8; // edx
  int v9; // eax
  int v10; // eax
  int v11; // edx
  int v12; // edx
  int16_t result; // ax
  int16_t v14; // ax
  int v15; // ebx
  int v16 = 0; // eax
  int v17; // edx
  int v18; // eax
  int v19; // eax
  int16_t v20; // si
  int16_t i; // ax
  char *v22; // eax
  int64_t v23; // rax
  int16_t v24; // ax
  int16_t v25; // cx
  int16_t v26; // di
  char *v27; // eax
  int64_t v28; // rax
  int16_t v29; // ax
  int16_t v30; // ax
  char *v31; // eax
  int64_t v32; // rax
  char *v33; // eax
  int16_t v34; // ax
  int16_t v35; // ax
  uint16_t v36; // ax
  char *v37; // eax
  int64_t v38; // rax
  int16_t v39; // ax
  int16_t v40; // ax
  uint16_t v41; // ax
  char *v42; // eax
  int64_t v43; // rax
  int16_t v44; // ax
  int16_t v45; // ax
  int v46; // [esp-4h] [ebp-F2h]
  int v47; // [esp-4h] [ebp-F2h]
  int v48; // [esp-4h] [ebp-F2h]
  _BYTE v49[200]; // [esp+0h] [ebp-EEh] BYREF
  _BYTE v50[80]; // [esp+C8h] [ebp-26h] BYREF
  _WORD v51[6]; // [esp+118h] [ebp+2Ah] BYREF
  _BYTE v52[8]; // [esp+124h] [ebp+36h] BYREF
  int v53; // [esp+12Ch] [ebp+3Eh]
  int16_t v54; // [esp+130h] [ebp+42h] BYREF
  int16_t v55; // [esp+134h] [ebp+46h] BYREF
  int16_t v56; // [esp+138h] [ebp+4Ah] BYREF
  int v57; // [esp+13Ch] [ebp+4Eh]
  int v58; // [esp+140h] [ebp+52h]
  int16_t v59; // [esp+144h] [ebp+56h] BYREF
  int v60; // [esp+148h] [ebp+5Ah]
  int v61; // [esp+14Ch] [ebp+5Eh]
  int v62; // [esp+150h] [ebp+62h]
  int v63; // [esp+154h] [ebp+66h]
  int v64; // [esp+158h] [ebp+6Ah]
  uint8_t v65; // [esp+15Ch] [ebp+6Eh]

  v61 = 2;
  v50[0] = 0;
  v63 = 1;
  *a6 = 0;
  v8 = a4 + a2;
  v9 = a3 + a1;
  *a7 = 4;
  if ( currentScreen_199A08 == 29 )
  {
    v10 = v9 + 8;
    v11 = v8 + 10;
  }
  else
  {
    v10 = v9 + 18;
    v11 = v8 + 54;
  }
  v60 = v10;
  v62 = v11;
  if ( a5 < 5000 )
  {
    v12 = *(int16_t *)((char *)&shipList_1975D4 + 5 * a5);
    if ( GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * a5)) >= 8 )
      sprintf(v50, (char *)(129 * v12 + ((uint8_t*)ships_197F9C)));
  }
  else
  {
    sprintf(v50, (char *)(((uint8_t*)ships_197F9C) + 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * (int16_t)(a5 - 5000))));
  }
  if ( v50[0] )
  {
    qmemcpy(v52, BuildColorRamp_8E5C5(1u, 110, 115), sizeof(v52));
    SetFontStyle_120BB5((int16_t)v61, (int)v52);
    SetFontCharSpacing_120E8C(v63);
    GetFontHeight_122259();
    if ( a8 )
    {
      return Print_1212B3(v60, v62, (int)v50);
    }
    else
    {
      v14 = GetStringWidth_12066F((int)v50);
      if ( v14 > *a6 )
        *a6 = v14;
      result = GetFontHeight_122259();
      *a7 = result;
    }
  }
  else
  {
    dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 73, lbxCachePool_193174);
    v15 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * a5);
    LOWORD(v16) = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * a5));
    v64 = v16;
    v53 = (int16_t)v16;
    v17 = 3753 * (int16_t)v16 + (uint8_t*)players_197F98;
    v18 = v15 + ((uint8_t*)ships_197F9C);
    LOWORD(v15) = *(_WORD *)(v15 + ((uint8_t*)ships_197F9C) + 103);
    LOWORD(v18) = *(_WORD *)(v18 + 105);
    v57 = g_orion150 ? a5 : v18;   /* 1.50 A288B: mov [ebp+var_24], edi */
    v19 = *(uint8_t *)(v17 + 38);
    LOWORD(v17) = (uint8_t)byte_10010[v19];
    v58 = v15;
    qmemcpy(v52, BuildColorRamp_8E5C5(1u, (uint8_t)byte_10010[v19], v17 + 5), sizeof(v52));
    SetFontStyle_120BB5((int16_t)v61, (int)v52);
    SetFontCharSpacing_120E8C(v63);
    v65 = GetFontHeight_122259() + 1;
    sub_A432F(v58, v57, v53, &v56, &v55, &v54, &v59, (int)v51);
    v20 = (v55 > 0) + (v54 > 0) + (v59 > 0);
    for ( i = 0; i < 6; ++i )
    {
      if ( (int16_t)v51[i] > 0 )
        ++v20;
    }
    v46 = (uint8_t*)players_197F98 + 3753 * (int16_t)v64 + 21;
    v22 = GetHString_7A990(0x163u);
    v23 = sprintf(v49, v22, v46);
    SetFontStyle_120BB5((int16_t)v61, (int)v52);   /* wave 182: 0xA2967 lea edx, [var_3C] survives sprintf */
    SetFontCharSpacing_120E8C(v63);
    if ( a8 )
    {
      Print_1212B3(v60, v62, (int)v49);
    }
    else
    {
      v24 = GetStringWidth_12066F((int)v49);
      if ( v24 > *a6 )
        *a6 = v24;
    }
    v25 = 0;
    v26 = v61 + v60 + 1;
    do
    {
      if ( (int16_t)v51[v25] > 0 )
      {
        if ( v51[v25] == 1 )
          v27 = shipSizeNameA_18003A[v25];   /* vlna 81 */
        else
          v27 = shipSizeNameB_18003E[v25];   /* vlna 81 */
        v28 = sprintf(v49, "%2d %s", (int16_t)v51[v25], v27);
        LOWORD(v28) = v65;
        v62 += v28;
        if ( a8 )
        {
          Print_1212B3(v26, v62, (int)v49);
        }
        else
        {
          v29 = GetStringWidth_12066F((int)v49);
          v30 = v61 + v29 + 1;
          if ( v30 > *a6 )
            *a6 = v30;
        }
      }
      ++v25;
    }
    while ( v25 < 6 );
    if ( v55 > 0 )
    {
      if ( v55 == 1 )
      {
        v31 = GetHString_7A990(0x164u);
        v32 = sprintf(v49, v31, 1);
      }
      else
      {
        v33 = GetHString_7A990(0x165u);
        v32 = g_orion150 ? sprintf(v49, v33, (int)(int16_t)v55) : sprintf(v49, v33);   /* 1.50 A2A8D..A2A9D: the count too */
      }
      LOWORD(v32) = v65;
      v62 += v32;
      if ( a8 )
      {
        Print_1212B3(v61 + v60 + 1, v62, (int)v49);
      }
      else
      {
        v34 = GetStringWidth_12066F((int)v49);
        v35 = v61 + v34 + 1;
        if ( v35 > *a6 )
          *a6 = v35;
      }
    }
    if ( v54 > 0 )
    {
      if ( v54 == 1 )
      {
        v47 = 1;
        v36 = 358;
      }
      else
      {
        v47 = v54;
        v36 = 359;
      }
      v37 = GetHString_7A990(v36);
      v38 = sprintf(v49, v37, v47);
      LOWORD(v38) = v65;
      v62 += v38;
      if ( a8 )
      {
        Print_1212B3(v61 + v60 + 1, v62, (int)v49);
      }
      else
      {
        v39 = GetStringWidth_12066F((int)v49);
        v40 = v61 + v39 + 1;
        if ( v40 > *a6 )
          *a6 = v40;
      }
    }
    if ( v59 > 0 )
    {
      if ( v59 == 1 )
      {
        v48 = 1;
        v41 = 360;
      }
      else
      {
        v48 = v59;
        v41 = 361;
      }
      v42 = GetHString_7A990(v41);
      v43 = sprintf(v49, v42, v48);
      LOWORD(v43) = v65;
      v62 += v43;
      if ( a8 )
      {
        Print_1212B3(v61 + v60 + 1, v62, (int)v49);
      }
      else
      {
        v44 = GetStringWidth_12066F((int)v49);
        v45 = v61 + v44 + 1;
        if ( v45 > *a6 )
          *a6 = v45;
      }
    }
    result = (int16_t)a7;
    *a7 = v65 * (v20 + 1);
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 18003E: using guessed type _UNKNOWN *off_18003E;
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000A2C11) --------------------------------------------------------
int sub_A2C11( int a1, int a2, int a3)
{
  int v5; // edx
  int16_t v6; // di
  _WORD *v7; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v5 = 3753 * a3;
  v6 = *(uint8_t *)(v5 + (uint8_t*)players_197F98 + 38);
  v7 = (_WORD *)LbxCacheLoad_127C27((int)aBuffer0Lbx_4, *(uint8_t *)(v5 + (uint8_t*)players_197F98 + 38) + 35, lbxCachePool_193174);
  dword_1904F8[v6] = (int)v7;
  return FlicDraw_12A478(a1 - *v7 + 2, a2, (int)v7);
}
// 1904F8: using guessed type int dword_1904F8[8];
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000A2C66) --------------------------------------------------------
char sub_A2C66( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v7; // cx
  int16_t v8; // si
  char result; // al

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v7 = a2 + a4 + 233;
  v8 = a5 + a3 + 243;
  if ( currentScreen_199A08 == 29 )
  {
    v7 += 60;
    v8 = a5 + a3 + 167;
  }
  if ( sub_79D48(113 * a1 + ((uint8_t*)stars_19306C)) )
  {
    v7 -= 12;
    dword_1904D0 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 33, lbxCachePool_193174);
    FlicDraw_12A478(v7, v8, dword_1904D0);
  }
  result = sub_79D40(113 * a1 + ((uint8_t*)stars_19306C));
  if ( result )
  {
    dword_1904A0 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 21, lbxCachePool_193174);
    return FlicDraw_12A478(v7 - 12, v8 + 1, dword_1904A0);
  }
  return result;
}
// 1904A0: using guessed type int dword_1904A0;
// 1904D0: using guessed type int dword_1904D0;
// 19306C: using guessed type int stars_19306C;
// 193174: using guessed type int lbxCachePool_193174;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000A2D2D) --------------------------------------------------------
void sub_A2D2D(int a1, int a2, int a3)
{
  int v3; // edx
  int16_t v4; // di

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 3753 * a3;
  v4 = *(uint8_t *)(v3 + (uint8_t*)players_197F98 + 38);
  dword_1904D8[v4] = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, *(uint8_t *)(v3 + (uint8_t*)players_197F98 + 38) + 43, lbxCachePool_193174);
  FlicDraw_12A478((int16_t)(a1 - *(int16_t *)(intptr_t)dword_1904D8[v4]), (int16_t)a2, dword_1904D8[v4]);   /* wave 184: A2D77 jmp A2C5D */
}
// 1904D8: using guessed type int dword_1904D8[8];
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000A2D7C) --------------------------------------------------------
_DWORD *sub_A2D7C( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  int v8; // esi
  int v9; // eax
  int v10 = 0; // edx
  int v11; // eax
  int v12; // eax
  int16_t *v13; // esi
  int16_t v14; // cx
  int v15; // eax
  int v16; // ebx
  int v17; // eax
  int v18; // edi
  int v19; // eax
  int16_t v21; // [esp+8h] [ebp-34h]
  int16_t v22; // [esp+Ch] [ebp-30h]
  int v23; // [esp+14h] [ebp-28h]
  int16_t v24; // [esp+18h] [ebp-24h]
  int16_t v25; // [esp+1Ch] [ebp-20h]
  int16_t v26; // [esp+28h] [ebp-14h]
  int16_t v28; // [esp+34h] [ebp-8h]
  int16_t v29; // [esp+38h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v8 = 17 * a1;
  v9 = 14 * a2 + dword_193184;
  v28 = *(uint8_t *)(v9 + 7);
  v21 = *(_WORD *)(v9 + 2);
  HIWORD(v10) = HIWORD(planets_1930D4);
  v22 = *(_WORD *)(v9 + 4);
  v24 = *(uint8_t *)(v9 + 6);
  LOWORD(v10) = *(uint8_t *)((uint8_t*)planets_1930D4 + v8 + 4);
  MarkBlock_1112EC(mainPool_192ED4, v10);
  if ( (_WORD)v10 == 3 )
    v26 = *(uint8_t *)(v8 + (uint8_t*)planets_1930D4 + 5);
  else
    v26 = 4;
  v11 = GetPictureBufferSize_12DAA4(288, 154);
  dword_19D21C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v11 + 10);
  v12 = GetPictureBufferSize_12DAA4(34, 34);
  v13 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v12 + 10);
  v25 = a5 + a3 + a8;
  v14 = a7 + a6 + a4;
  v15 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v28 + 77, lbxCachePool_193174);
  v16 = lbxCachePool_193174;
  dword_193194[v28] = v15;
  v17 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v28 + 77, v16);
  DrawPictureToBitmap_12F578(dword_19D21C, v17);
  v18 = v26;
  dword_1933F8[v18] = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v26 + 143, lbxCachePool_193174);
  FlicSetFrame_12B753(dword_1933F8[v18], v24);
  v23 = 14 * a2;
  v29 = v22 + v14 + 90 - 2;
  sub_A3D84((int *)(v23 + dword_193184 + 10), *(_WORD *)(v23 + dword_193184));
  RemapPicture_133C9C(*(_DWORD *)(v23 + dword_193184 + 10), 35);
  CreateBlankPicture_12D8F5(35, 35, (int)v13);
  /* PORT (vlna 131): pole na +10 je v herni strukture 32bitovy ukazatel -
     sousedni radky ho ctou `*(_DWORD *)`, jen tyhle dve mista mela
     `*(int16_t **)`, coz na x64 nacte 8 bajtu a vysledek je nesmysl
     (pad v AddPictureToBitmap_12F7E6 pri cteni z 0xFFFFFFFFFFFFFFFF). */
  AddPictureToBitmap_12F7E6(2, 2, PORT_PTR32(int16_t *, v23 + dword_193184 + 10), v13);
  sub_12E64F(v13, v13, 31, 0);
  sub_12E64F(v13, v13, 30, 0);
  sub_12EFBD((int16_t)(v21 + 141), (int16_t)(v22 + 74), (_WORD *)dword_19D21C, (int *)v13, 0);
  FlicDraw_12A478(v25 + 16, v14 + 12, dword_19D21C);
  v19 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v26 + 143, lbxCachePool_193174);
  dword_1933F8[v18] = v19;
  FlicSetFrame_12B753(v19, v24);
  sub_A3D84((int *)(v23 + dword_193184 + 10), *(_WORD *)(v23 + dword_193184));
  FlicSetFrame_12B753(*(_DWORD *)(v23 + dword_193184 + 10), word_19987A % *(int16_t *)(*(_DWORD *)(v23 + dword_193184 + 10) + 6));
  DrawRemappedPicture_A512E(v21 + v25 + 161 - 2, v29, PORT_PTR32(int16_t *, v23 + dword_193184 + 10), dword_1933F8[v18]);
  return ReleaseBlock_1113CC(mainPool_192ED4, v29);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 193184: using guessed type int dword_193184;
// 193194: using guessed type int dword_193194[6];
// 1933F8: using guessed type int dword_1933F8[];
// 19987A: using guessed type int16_t word_19987A;
// 19D21C: using guessed type int dword_19D21C;


//----- (000A3025) --------------------------------------------------------
int sub_A3025( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  _WORD *v9; // ebx
  int16_t v10; // dx
  int16_t v11; // ax

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v9 = (_WORD *)LbxCacheLoad_127C27((int)aBuffer0Lbx_4, stars_19306C[a1].spectralClass + 83, lbxCachePool_193174);
  dword_19D218 = (int)v9;
  if ( currentScreen_199A08 == 29 )
  {
    v10 = 92;
    v11 = 448;
  }
  else
  {
    v10 = a5 + a3 + (int16_t)(word_192FE0[0] - *v9) / 2;
    v11 = a2 + a4 + (int16_t)(word_192FE2[0] - v9[1]) / 2;
  }
  return FlicDraw_12A478(v11, v10, (int)v9);
}
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 19306C: using guessed type int stars_19306C;
// 193174: using guessed type int lbxCachePool_193174;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 19D218: using guessed type int dword_19D218;


//----- (000A30C5) --------------------------------------------------------
/* wave 170: fastcall(eax=x, edx=y, ebx=w, ecx=h) plus three unused stack
   arguments (`retn 0Ch`). The JUMPOUT was the tail shared with sub_A3025,
   which blits the loaded sprite - the frame of the Star System window. */
void sub_A30C5(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 73, lbxCachePool_193174);
  FlicDraw_12A478((int16_t)(a1 + a3), (int16_t)(a2 + a4), dword_193070);   /* loc_A30BA */
}
// A30FB: PORT (wave 170): the JUMPOUT to A30BA is the tail shared with
//        sub_A3025 (`call FlicDraw_12A478`), inlined above.
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000A30FD) --------------------------------------------------------
void sub_A30FD( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v7; // si
  int16_t *v8; // eax
  int16_t v9; // dx
  int16_t v10; // cx
  int16_t v11; // ax
  int16_t v12; // [esp+0h] [ebp-18h]
  int16_t v14; // [esp+8h] [ebp-10h]

  v12 = a5 + a4 + a2 + 12;
  v7 = 0;
  v14 = a6 + a1 + a3 + 16;
  while ( 1 )
  {
    v8 = (int16_t *)(14 * v7 + dword_193184);
    v9 = *v8;
    v10 = *((uint8_t *)v8 + 7);
    if ( *v8 > -1 )
    {
      v11 = planets_1930D4[v9].type;
      if ( v11 == 3 || v11 == 2 )
      {
        sub_A2D7C(v9, v7, a1, a2, a3, a4, a5, a6);
      }
      else
      {
        dword_193410 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 91, lbxCachePool_193174);
        FlicSetFrame_12B753(dword_193410, v10);
        FlicDraw_12A478(v14, v12, dword_193410);
      }
    }
    if ( ++v7 >= 5 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA2D27 je epilog funkce */
  }
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 193184: using guessed type int dword_193184;
// 193410: using guessed type int dword_193410;


//----- (000A31DA) --------------------------------------------------------
void DrawStarSystemInfo_A31DA(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
{
  int16_t v9; // di
  char *v10; // eax
  int16_t v11; // di
  char *v12; // eax
  int16_t v13; // bx
  int v14; // ecx
  int16_t v15; // dx
  int v16; // eax
  int16_t v17; // cx
  int16_t v18; // bx
  int16_t v19; // ax
  int v20; // esi
  int v21; // esi
  char *v22; // eax
  char *v23; // esi
  int16_t v24; // cx
  int16_t v25; // dx
  int v26; // eax
  int16_t v27; // di
  char *v28; // eax
  int16_t v29; // si
  int16_t v30; // bx
  int16_t *v31; // eax
  int16_t v32; // si
  int v33; // edx
  int16_t v34; // bx
  int16_t v35; // ax
  char *v36; // eax
  int16_t v37; // si
  int16_t v38; // di
  int v39; // eax
  int16_t v40; // dx
  int v41; // eax
  int v42 = 0; // ebx
  int16_t v43; // bx
  int v44; // eax
  int v45; // edi
  int v46; // [esp-4h] [ebp-DAh]
  int v47; // [esp-4h] [ebp-DAh]
  char *v48; // [esp-4h] [ebp-DAh]
  int v49; // [esp-4h] [ebp-DAh]
  int v50; // [esp+0h] [ebp-D6h]
  int v51; // [esp+0h] [ebp-D6h]
  int v52; // [esp+4h] [ebp-D2h] BYREF
  int v53; // [esp+8h] [ebp-CEh]
  int v54; // [esp+Ch] [ebp-CAh]
  int v55; // [esp+10h] [ebp-C6h]
  int v56; // [esp+14h] [ebp-C2h]
  int v57; // [esp+18h] [ebp-BEh]
  hr_int128_t v58; // [esp+1Ch] [ebp-BAh]
  int64_t v59; // [esp+2Ch] [ebp-AAh]
  int v60; // [esp+34h] [ebp-A2h]
  int v61; // [esp+38h] [ebp-9Eh]
  int v62; // [esp+3Ch] [ebp-9Ah]
  int v63; // [esp+40h] [ebp-96h]
  int v64; // [esp+44h] [ebp-92h]
  int v65; // [esp+48h] [ebp-8Eh]
  int v66; // [esp+4Ch] [ebp-8Ah]
  int v67; // [esp+50h] [ebp-86h]
  hr_int128_t v68; // [esp+54h] [ebp-82h]
  int v69; // [esp+64h] [ebp-72h]
  char v70[80]; // [esp+68h] [ebp-6Eh] BYREF
  _BYTE v71[8]; // [esp+B8h] [ebp-1Eh] BYREF
  int v72; // [esp+C0h] [ebp-16h]
  int v73; // [esp+C4h] [ebp-12h]
  int v74; // [esp+C8h] [ebp-Eh]
  int v75; // [esp+CCh] [ebp-Ah]
  int v76; // [esp+D0h] [ebp-6h]
  int v77; // [esp+D4h] [ebp-2h]
  int v78; // [esp+D8h] [ebp+2h]
  int v79; // [esp+DCh] [ebp+6h]
  int v80; // [esp+E0h] [ebp+Ah]
  int v81; // [esp+E4h] [ebp+Eh]
  int v82; // [esp+E8h] [ebp+12h]
  int v83; // [esp+ECh] [ebp+16h]
  int v84; // [esp+F0h] [ebp+1Ah]
  int v85; // [esp+F4h] [ebp+1Eh]
  int v86; // [esp+F8h] [ebp+22h]
  int v87; // [esp+FCh] [ebp+26h]
  int v88; // [esp+100h] [ebp+2Ah]
  int v89; // [esp+104h] [ebp+2Eh]
  int v90; // [esp+108h] [ebp+32h]
  int v91; // [esp+10Ch] [ebp+36h]
  int v92; // [esp+110h] [ebp+3Ah]
  int v93; // [esp+114h] [ebp+3Eh]
  int v94; // [esp+118h] [ebp+42h]
  int v95; // [esp+11Ch] [ebp+46h] BYREF
  int v96; // [esp+120h] [ebp+4Ah] BYREF
  int v97; // [esp+124h] [ebp+4Eh]
  int v98; // [esp+128h] [ebp+52h]
  _BYTE v99[4]; // [esp+12Ch] [ebp+56h] BYREF
  _BYTE v100[4]; // [esp+130h] [ebp+5Ah] BYREF
  int v101; // [esp+134h] [ebp+5Eh]
  int v102; // [esp+138h] [ebp+62h]
  int v103; // [esp+13Ch] [ebp+66h]
  char v104; // [esp+140h] [ebp+6Ah]

  v50 = a1;   /* wave 181: v50 saved by the prologue (push eax) */
  /* PORT (vlna 131): asm 0xA31DA - hned za `enter 140h, 0` je `push eax`,
     cimz se prvni argument ulozi na [ebp-144h] (pri fpd=6Eh tedy [ebp-D6h]).
     IDA z toho slotu udelala lokalky `v50` a `v51`, ktere uz nikdo
     neinicializoval ("variable v50/v51 is possibly undefined") - do slotu se
     v cele funkci jen cte. Je to index hvezdy; bez nej se hned prvni vetveni
     (`CanShowStarPlanets_A44FC(v50, ...)`) rozhodovalo podle obsahu zasobniku a panel
     soustavy na LEADERS zustaval prazdny. */
  v50 = (int16_t)a1;
  v51 = (int16_t)a1;
  v104 = a2;
  v79 = a3;
  v102 = a4;
  v89 = 0;
  word_19987A = ((g_orion150 ? (uint16_t)word_19987A : word_19987A) + 1) % 32000;   /* 1.50 A31EE: movzx */
  if ( !currentScreen_199A08 )
  {
    SetWindow_128AB6(22, 22, 527, 421);
    EnableClipping_12B634();
  }
  word_1999E6 = v102;
  word_1999E8 = a5;
  if ( !byte_199F18 )
  {
    v80 = (int16_t)v50;
    if ( !CanShowStarPlanets_A44FC(v50, currentPlayer_19999C) )
    {
      if ( sub_79E4D(currentPlayer_19999C, v80) )
      {
        v86 = (int16_t)a9;
        v76 = (int16_t)a8;
        v75 = (int16_t)a7;
        v74 = (int16_t)a6;
        sub_A3F21((int16_t)v102, (int16_t)a5, (int16_t)a6, (int16_t)a7, (int16_t)a8, (int16_t)a9, 1);
        if ( v104 )
          sub_A30C5((int16_t)v102, (int16_t)a5, (int16_t)a6, (int16_t)a7, v76, v86, 0);   /* wave 170: asm 0xA32CC */
        v9 = a6 + v102;
        v87 = a7 + a5 + a9;
        if ( currentScreen_199A08 == 29 )
        {
          SaveWindow_128B49();
          SetWindow_128AB6(0, 0, 639, 479);
          EnableClipping_12B634();
          sub_C6FF3(v9 - 5, v87 + 40, 9, v50);
          RestoreWindow_128B98();
          DisableClipping_12B65C();
        }
        else
        {
          sub_C6FF3(v9 + 5, v89 + a7 + a5 + a9, 9, v50);
          v46 = 113 * (int16_t)v50 + ((uint8_t*)stars_19306C);
          v10 = GetHString_7A990(0x16Au);
          sprintf(&v52, v10, v46);
          sub_A4C41(v102, a5, a6, a7, (int)&v52);
        }
      }
      else
      {
        v72 = (int16_t)a9;
        v11 = v102;
        v84 = (int16_t)a8;
        v82 = (int16_t)a6;
        v81 = (int16_t)a5;
        sub_A3F21((int16_t)v102, (int16_t)a5, (int16_t)a6, (int16_t)a7, (int16_t)a8, (int16_t)a9, 0);
        if ( v104 )
        {
          sub_A30C5((int16_t)v102, v81, v82, (int16_t)a7, v84, v72, 1);   /* wave 170: asm 0xA3408 */
          if ( StarHasContactedColony_78F4B(v80) )
          {
            v47 = ((uint8_t*)stars_19306C) + 113 * v80;
            v12 = GetHString_7A990(0x16Au);
            v13 = v82;
            sprintf(&v52, v12, v47);
            v14 = (int16_t)a7;
            v15 = v81;
            sub_A4C41(v11, v81, v13, a7, (int)&v52);
          }
          else
          {
            v13 = v82;
            v15 = v81;
            v48 = GetHString_7A990(0x16Bu);
            v14 = (int16_t)a7;
            sub_A4C41(v102, v81, v82, a7, (int)v48);
          }
          sub_A573B((int16_t)v50, v15, v14, v13, v11, a7);
        }
      }
      return;
    }
  }
  if ( v104 )
    sub_A30C5((int16_t)v102, (int16_t)a5, (int16_t)a6, (int16_t)a7, (int16_t)a8, (int16_t)a9, 1);   /* wave 170: asm 0xA3494 */
  word_1999D0 = v50;
  v16 = 113 * (int16_t)v50 + ((uint8_t*)stars_19306C);
  if ( *(char *)(v16 + 41) > -1 )
  {
    LOWORD(v16) = *(char *)(v16 + 41);
    v92 = v16;
    qmemcpy(v71, BuildColorRamp_8E5C5(1u, 110, 115), sizeof(v71));
    SetFontStyle_120BB5(1, (int)v71);
    if ( currentScreen_199A08 == 29 )
    {
      v17 = 624;
      v18 = 187;
    }
    else
    {
      v19 = GetFontHeight_122259();
      v17 = a6 + v102 + 329;
      v18 = a7 + a5 + 230 - v19 - 2;
    }
    v20 = 113 * (int16_t)v50;
    v70[0] = 0;
    if ( *(char *)(v20 + ((uint8_t*)stars_19306C) + 41) <= -1 )
    {
      if ( !IsStarExploredBy_79E32(currentPlayer_19999C, v50) )
        goto LABEL_29;
      v23 = (char *)dword_18F9B8[*(char *)(v20 + ((uint8_t*)stars_19306C) + 40)];
    }
    else
    {
      v21 = (int16_t)v92;
      if ( IsStarExploredBy_79E32(currentPlayer_19999C, v92) )
      {
        v49 = 113 * v21 + ((uint8_t*)stars_19306C);
        v22 = GetHString_7A990(0x16Cu);
        sprintf(v70, v22, v49);
        goto LABEL_29;
      }
      v23 = GetHString_7A990(0x16Du);
    }
    strcpy(v70, v23);
LABEL_29:
    if ( v70[0] )
      PrintRight_1210B7(v17, v18, (int)v70);
  }
  if ( byte_19D32D )
    sub_A3025(v50, v102, a5, a6, a7, (int16_t)a9, (int16_t)a8);
  if ( byte_19D32C )
  {
    byte_19D32C = 0;
  }
  else
  {
    sub_A30FD(v102, a5, a6, a7, a9, a8);
    clippingEnabled_1845D8 = 1;
  }
  if ( !byte_19D32D )
    sub_A3025(v50, v102, a5, a6, a7, (int16_t)a9, (int16_t)a8);
  v101 = a8 + a6 + v102 + 161;
  v24 = 0;
  v103 = a9 + a7 + a5 + 90;
  do
  {
    v25 = *(_WORD *)(14 * v24 + dword_193184);
    if ( v25 > -1 )
    {
      v26 = 17 * v25;
      v27 = *(uint8_t *)((uint8_t*)planets_1930D4 + v26 + 5);
      if ( *(_BYTE *)((uint8_t*)planets_1930D4 + v26 + 4) == 2 )
        v27 = 4;
      v28 = dword_193184 + 14 * v24;
      v29 = *(_WORD *)(v28 + 2) + v101;
      v30 = *(_WORD *)(v28 + 4) + v103;
      v31 = (int16_t *)(17 * v25 + (uint8_t*)planets_1930D4);
      v32 = v29 - 2;
      v33 = *v31;
      v34 = v30 - 2;
      if ( v33 > -1 )
      {
        LOWORD(v33) = *v31;
        v91 = v33;
        if ( *((_BYTE *)v31 + 4) == 1 )
        {
          v35 = (uint8_t)byte_199EC2[v27] / 2;
          v32 += v35;
          v34 += v35;
        }
        v36 = (char *)((uint8_t*)colonies_192B18 + 361 * (int16_t)v91);
        if ( v36[6] )
          sub_A2D2D(v32, v34, *v36);
        else
          sub_A2C11(v32, v34, *v36);
      }
    }
    ++v24;
  }
  while ( v24 < 5 );
  v88 = a9 + a5 + a7;
  v98 = a8 + a6 + v102 + 161;
  v37 = 0;
  v97 = a8 + v102 + a6;
  v93 = a9 + a7 + a5 + 90;
  do
  {
    v38 = *(_WORD *)(14 * v37 + dword_193184);
    if ( v38 > -1 )
    {
      v39 = (uint8_t*)planets_1930D4 + 17 * v38;
      v40 = *(uint8_t *)(v39 + 5);
      if ( *(_BYTE *)(v39 + 4) == 2 )
        v40 = 4;
      v41 = dword_193184 + 14 * v37;
      HIWORD(v42) = HIWORD(v98);
      LOWORD(v42) = *(_WORD *)(v41 + 2) + v98;
      v90 = v42 - 2;
      v43 = *(_WORD *)(v41 + 4) + v93 - 2;
      if ( *(uint8_t *)(v41 + 7) == word_1999C0 )
      {
        v44 = v40;
        LOWORD(v44) = (uint8_t)byte_199EC2[v40];
        v94 = v44;
        if ( planets_1930D4[v38].type != 1 )
          sub_A3A15(v38, v94, v94, v90, v43);
        DrawPlanetDescription_A2123(0, 0, 0, 0, (int16_t)v38, 0, 0, (int16_t *)&v95, (int16_t *)&v96, 0);   /* wave 174: asm 0xA38C6-0xA38E0 */
        /* wave 174: asm 0xA38E5 `mov eax,[var_24] / add eax,4 / movsx ecx, ax` -
           the height is narrowed to 16 bits; v96 only has its low word written. */
        sub_8F055(v97, v88, (int16_t)(v95 + 9), (int16_t)(v96 + 4), 0x3Fu);
        DrawPlanetDescription_A2123((int16_t)v102, (int16_t)a5, (int16_t)a6, (int16_t)a7, (int16_t)v38, (int16_t)a8, (int16_t)a9, (int16_t *)v100, (int16_t *)v99, 1);   /* wave 174: asm 0xA390A-0xA393B */
      }
    }
    ++v37;
  }
  while ( v37 < 5 );
  v77 = (int16_t)a8;
  v45 = (int16_t)v102;
  v83 = (int16_t)a9;
  v85 = (int16_t)a7;
  v78 = (int16_t)a6;
  sub_A3BC4((int16_t)v102, (int16_t)a5, (int16_t)a6, (int16_t)a7, (int16_t)a9, a8);
  v73 = (int16_t)v50;
  sub_A2C66(v50, v45, a5, v78, v85, v77);
  if ( word_1999C0 >= 2000 && word_1999C0 < 2004 )
    DrawStarSystemNotes_A4989(v73, (int16_t)(word_1999C0 - 2000), v45, (int16_t)a5, v78, v85, v77, v83);
  if ( currentScreen_199A08 != 29 )
    sub_A4C41(v102, a5, a6, a7, v79);
}
// A393B: v51 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 18F9B8: using guessed type int dword_18F9B8[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193184: using guessed type int dword_193184;
// 19987A: using guessed type int16_t word_19987A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999D0: using guessed type int16_t word_1999D0;
// 1999E6: using guessed type int16_t word_1999E6;
// 1999E8: using guessed type int16_t word_1999E8;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F18: using guessed type char byte_199F18;
// 19D32C: using guessed type char byte_19D32C;
// 19D32D: using guessed type char byte_19D32D;


//----- (000A3A15) --------------------------------------------------------
int sub_A3A15( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // cx
  int v7; // edx
  int16_t v8; // si
  int16_t k; // cx
  int16_t v10; // dx
  char v11; // bl
  int result; // eax
  int v13; // edi
  int16_t m; // cx
  char v15; // bl
  int16_t v16; // dx
  int16_t v17; // si
  int16_t i; // cx
  int16_t v19; // si
  int16_t j; // cx
  int16_t v23; // [esp+8h] [ebp-10h]
  int v24; // [esp+Ch] [ebp-Ch]
  int16_t v25; // [esp+10h] [ebp-8h]
  char v26; // [esp+14h] [ebp-4h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_18 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v6 = (uint16_t)planets_1930D4[a1].colony;
  v26 = 0;
  dword_193190 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 75, lbxCachePool_193174);
  v25 = *(_WORD *)dword_193190;
  v23 = *(_WORD *)(dword_193190 + 2);
  if ( v6 <= -1 )
  {
    v17 = 73;
    for ( i = 6; i != 15; ++i )
      sub_13719F(dword_193190, v17++, i);
    v19 = 73;
    FlicDraw_12A478(a4 - (v25 - a2) / 2, a5 - (v23 - a3) / 2, dword_193190);
    for ( j = 6; j != 15; ++j )
      result = sub_13719F(dword_193190, j, v19++);
  }
  else
  {
    v7 = 3753 * (int8_t)colonies_192B18[v6].owner;
    v8 = *(uint8_t *)(v7 + (uint8_t*)players_197F98 + 38);
    if ( *(_BYTE *)(v7 + (uint8_t*)players_197F98 + 38) )
    {
      v24 = 73;
      for ( k = 0; k < 9; ++k )
      {
        v10 = v24++;
        v11 = k + byte_10010[v8];
        sub_13719F(dword_193190, v10, v11);
      }
      v26 = 1;
    }
    result = FlicDraw_12A478(a4 - (v25 - a2) / 2, a5 - (v23 - a3) / 2, dword_193190);
    if ( v26 )
    {
      v13 = 73;
      for ( m = 0; m < 9; ++m )
      {
        v15 = v13++;
        v16 = m + (uint8_t)byte_10010[v8];
        result = sub_13719F(dword_193190, v16, v15);
      }
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 193190: using guessed type int dword_193190;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000A3BC4) --------------------------------------------------------
void sub_A3BC4(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v6; // di
  int v7; // eax
  int v8 = 0; // edx
  int16_t v9; // dx
  int v10; // ebx
  int16_t v11; // ax
  int v12; // eax
  int16_t v13; // [esp+4h] [ebp-4Ch]
  int16_t v14; // [esp+8h] [ebp-48h]
  int16_t v15; // [esp+Ch] [ebp-44h]
  int16_t v16; // [esp+10h] [ebp-40h]
  int16_t v17; // [esp+28h] [ebp-28h]
  int v18; // [esp+2Ch] [ebp-24h]
  int16_t v19; // [esp+30h] [ebp-20h] BYREF
  int16_t v20; // [esp+34h] [ebp-1Ch] BYREF
  int v21; // [esp+38h] [ebp-18h] BYREF
  int v22; // [esp+3Ch] [ebp-14h]
  int v23; // [esp+40h] [ebp-10h]
  int v24; // [esp+44h] [ebp-Ch]
  int v25; // [esp+48h] [ebp-8h]
  int v26; // [esp+4Ch] [ebp-4h] BYREF

  v15 = a1;
  v14 = a2;
  v13 = a3;
  v23 = a5 + a2 + a4;
  v18 = a3 + a1;
  v6 = 0;
  v17 = a6 + a1 + a3;
  v22 = a4 + a2;
  while ( 1 )
  {
    v7 = word_1931C2[6 * v6];
    if ( v7 > -1 )
    {
      HIWORD(v8) = HIWORD(v18);
      LOWORD(v8) = word_1931BC[6 * v6] + v18;
      v24 = v8;
      HIWORD(v8) = HIWORD(v22);
      LOWORD(v8) = word_1931BE[6 * v6] + v22;
      v25 = v8;
      if ( word_1999C0 > 999 && word_1999C0 - 1000 == v7 )
      {
        v16 = word_1931C2[6 * v6];
        DrawFleetDescription_A26E3(v15, v14, v13, (int16_t)a4, v16, (int16_t *)&v26, (int16_t *)&v21, 0);
        sub_8F055(v17, v23, (int16_t)(v26 + 9), v21 + 4, 0x3Fu);
        DrawFleetDescription_A26E3(v15, v14, v13, (int16_t)a4, v16, &v20, &v19, 1);
        v9 = v25;
        v10 = LoadFleetBanner_A5844(v6);
        dword_1931C4[3 * v6] = v10;
        v11 = v24;
      }
      else
      {
        v9 = v25;
        v12 = LoadFleetBanner_A5844(v6);
        dword_1931C4[3 * v6] = v12;
        sub_12B726(v12);
        v11 = v24;
        v10 = dword_1931C4[3 * v6];
      }
      FlicDraw_12A478(v11, v9, v10);
    }
    if ( ++v6 >= 15 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA2D27 je epilog funkce */
  }
}
// 1931BC: using guessed type int16_t word_1931BC[];
// 1931BE: using guessed type int16_t word_1931BE[];
// 1931C2: using guessed type int16_t word_1931C2[];
// 1931C4: using guessed type int dword_1931C4[43];
// 1999C0: using guessed type int16_t word_1999C0;


//----- (000A3D2A) --------------------------------------------------------
_WORD *sub_A3D2A( int a1, int a2, int a3, int a4, int a5, _WORD *a6, _WORD *a7)
{
  _WORD *result; // eax

  result = a6;
  *a6 = a1 + a3 + 233;
  *a7 = a2 + a4 + 243;
  if ( currentScreen_199A08 == 29 )
  {
    *a6 += 60;
    *a7 -= 70;
  }
  return result;
}
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000A3D84) --------------------------------------------------------
int sub_A3D84(int *a1, int a2)
{
  int v3; // eax
  int16_t v4; // bx
  int16_t v5; // cx
  int16_t v6; // ax
  int16_t v7; // di
  int v8; // eax
  int16_t v9; // ax
  int result; // eax
  int v11; // [esp+0h] [ebp-8h]
  _BOOL1 v12; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (uint8_t*)planets_1930D4 + 17 * a2;
  v4 = *(uint8_t *)(v3 + 8);
  v5 = *(_WORD *)v3;
  v12 = *(_BYTE *)(v3 + 4) == 2;
  v11 = 17 * a2;
  if ( *(_BYTE *)(v11 + (uint8_t*)planets_1930D4 + 5) >= 4u )
    v6 = 4;
  else
    v6 = *(uint8_t *)(v11 + (uint8_t*)planets_1930D4 + 5);
  v7 = v6;
  if ( v5 > -1 && v5 < numColonies_199996 && !v12 )
  {
    v8 = 361 * v5 + (uint8_t*)colonies_192B18;
    if ( !*(_BYTE *)(v8 + 6) )
      v4 = *(uint8_t *)(v8 + 226);
  }
  if ( planets_1930D4[a2].type == 2 )
    v9 = 50;
  else
    v9 = v7 + 5 * v4;
  result = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v9 + 92, lbxCachePool_193174);
  *a1 = result;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000A3E3D) --------------------------------------------------------
void sub_A3E3D(int a1, int a2, _WORD *a3, _WORD *a4, _WORD *a5)
{
  _WORD *v6; // eax
  int v7; // ebx
  int v8; // eax
  int16_t v9; // dx

  a2 = (int16_t)a2;   /* edx spilled to var_4 (word ptr): read as a word */
  dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 73, lbxCachePool_193174);
  if ( currentScreen_199A08 == 29 )
  {
    dword_1931C4[3 * a2] = LoadFleetBanner_A5844(a2);
    *a3 = *a5 + 5;
    *a4 = 180 - *(_WORD *)(dword_1931C4[3 * a2] + 2) - 3;
    v6 = (_WORD *)dword_1931C4[3 * a2];
  }
  else
  {
    v7 = 3 * a2;
    v8 = LoadFleetBanner_A5844(a2);
    dword_1931C4[v7] = v8;
    v9 = *(_WORD *)(v8 + 2);
    *a3 = *a5 + 18;
    *a4 = (25 - v9) / 2 + 236;
    v6 = (_WORD *)dword_1931C4[v7];
  }
  *a5 += *v6 + 3;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA3BBE je epilog funkce */
}
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;
// 1931C4: using guessed type int dword_1931C4[43];
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000A3EFC) --------------------------------------------------------
int16_t sub_A3EFC( int a1, int a2, int a3, int a4, int a5, int16_t *a6, int16_t *a7)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  return DrawFleetDescription_A26E3(a1, a2, a3, a4, a5, a6, a7, 0);
}


//----- (000A3F21) --------------------------------------------------------
void sub_A3F21(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7; // eax
  int16_t v8; // ax
  _BYTE v9[8]; // [esp+0h] [ebp-18h] BYREF
  int v10; // [esp+8h] [ebp-10h]
  int v11; // [esp+Ch] [ebp-Ch]
  int v12; // [esp+10h] [ebp-8h]
  int v13; // [esp+14h] [ebp-4h]

  a7 = (int8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  if ( currentScreen_199A08 == 29 )
  {
    v10 = 306;
    v12 = 17;
    v11 = 624;
    v13 = 197;
  }
  else
  {
    v7 = a5 + a3 + a1;
    v10 = v7 - 1;
    v11 = v7 + 319;
    v12 = a6 + a4 + a2 - 1;
    v13 = a6 + a4 + a2 + 182;
  }
  qmemcpy(v9, BuildColorRamp_8E5C5(4u, 110, 115), sizeof(v9));
  if ( a7 )
  {
    v8 = dword_1BBA52;
    if ( (int16_t)dword_1BBA52 > (int16_t)v13 )
      v8 = v13;
    sub_8EC70(v10, v12, v11 - 5, v8, 16, 0x3Du, 0x3Bu);
    SetFontStyle_120BB5(4, (int)v9);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA30BF je epilog funkce */
}
// 199A08: using guessed type int16_t currentScreen_199A08;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (000A3FE6) --------------------------------------------------------
void sub_A3FE6( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( sub_A4426(a1) )
  {
    word_1999C6 = a1;
    sub_A4E1B(a1);
    byte_19D32C = 1;
    if ( word_192FDE[0] < word_1992C0[0] )
      byte_19D32F = 1;
    sub_A404E(a1);
    word_1999C0 = -1;
    if ( sub_79E4D(currentPlayer_19999C, a1) )
      sub_C6F26();
  }
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999C6: using guessed type int16_t word_1999C6;
// 19D32C: using guessed type char byte_19D32C;
// 19D32F: using guessed type char byte_19D32F;


//----- (000A404E) --------------------------------------------------------
void sub_A404E( int a1)
{
  int v2; // edi
  int v3; // eax
  int16_t *v4; // eax
  int16_t v5; // dx
  int v6; // eax
  int v7; // ebx
  int v8; // eax
  int v9; // eax
  char v10; // cl
  int16_t v11; // di
  int v12 = 0; // edx
  int v13; // eax
  int v14; // kr00_4
  int v15; // eax
  int v16; // edx
  int v17; // edx
  int v18; // eax
  int v19; // eax
  int v20; // edx
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // [esp+0h] [ebp-1Ch] BYREF
  int v25; // [esp+4h] [ebp-18h] BYREF
  int v26; // [esp+8h] [ebp-14h] BYREF
  int v27; // [esp+Ch] [ebp-10h]
  int v28; // [esp+10h] [ebp-Ch]
  int16_t v29; // [esp+14h] [ebp-8h]
  int v30; // [esp+18h] [ebp-4h]

  v2 = 113 * a1;
  MarkPaletteChanged_1318D4(0, 255);
  sub_13AAC1();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  dword_193184 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)dword_19D214, 70);
  v4 = (int16_t *)LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 73, lbxCachePool_193174);
  v5 = *v4;
  word_192FE0[0] = v4[1];
  v6 = *(uint8_t *)(v2 + ((uint8_t*)stars_19306C) + 22);
  word_192FE2[0] = v5;
  v7 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v6 + 83, lbxCachePool_193174);
  v8 = ((uint8_t*)stars_19306C);
  dword_190470[*(uint8_t *)(v2 + ((uint8_t*)stars_19306C) + 22)] = v7;
  v9 = *(uint8_t *)(v2 + v8 + 22);
  v29 = 0;
  v10 = 0;
  dword_19D218 = dword_190470[v9];
  ServiceAudioTick_FE8BE(dword_19D218, 0, 0, 0);
  byte_19D32D = 1;
  while ( 1 )
  {
    v11 = (uint16_t)stars_19306C[a1].planetIndex[v29];
    if ( v11 <= -1 )
    {
      v19 = 14 * v29;
      v20 = dword_193184;
      *(_WORD *)(dword_193184 + v19) = -1;
      *(_WORD *)(v20 + v19 + 2) = 999;
      *(_WORD *)(v20 + v19 + 4) = 999;
    }
    else
    {
      HIWORD(v12) = HIWORD(planets_1930D4);
      v13 = (uint8_t*)planets_1930D4 + 17 * v11;
      LOWORD(v12) = *(uint8_t *)(v13 + 5);
      v30 = v12;
      if ( *(_BYTE *)(v13 + 4) == 2 )
        v30 = 4;
      sub_EBEEB(a1, planets_1930D4[v11].orbit, &v26, &v25, &v24);
      v14 = (uint8_t)byte_199EC2[(int16_t)v30];
      v15 = v25 - v14 / 2;
      if ( !v29 && ((unsigned int)v24 <= 2 || v24 >= 12 && v24 <= 15) )
        byte_19D32D = 0;
      v27 = v29;
      v28 = 14 * v29;
      v16 = v28 + dword_193184;
      *(_WORD *)(v16 + 2) = v26 - v14 / 2;
      *(_WORD *)(v16 + 4) = v15;
      *(_WORD *)v16 = v11;
      *(_BYTE *)(v16 + 7) = v29;
      *(_BYTE *)(v16 + 6) = v24;
      GetRemainingBlockSpace_111499(dword_19D214);
      sub_A3D84((int *)(v28 + dword_193184 + 10), v11);
      v17 = 5 * v27 % *(int16_t *)(*(_DWORD *)(v28 + dword_193184 + 10) + 6);
      v10 = 1;
      v18 = *(_DWORD *)(v28 + dword_193184 + 10);
      *(_WORD *)(v28 + dword_193184 + 8) = v17;
      v19 = sub_13AAE9(v18, v17);
    }
    if ( ++v29 >= 5 )
    {
      ServiceAudioTick_FE8BE(v19, 0, 0, 0);
      if ( v10 )
      {
        sub_13AC01(192, 64);
        sub_133237();
        sub_A5050();
        if ( !currentScreen_199A08 && !byte_19D32C && sub_918D5(2) )
        {
          ResetMapFields_91A40();
          sub_1172D4();
          v21 = SetPageOff_124D41();
          v22 = DrawMainScreen_84E9D(v21);
          TogglePagesWithAudio_1077D(v22, 0, 0, 0);
          sub_1172FC();
        }
      }
      v23 = GetRemainingBlockSpace_111499(dword_19D214);
      byte_199F1D = 0;
      ServiceAudioTick_FE8BE(v23, 0, 0, 0);
      qsort(dword_193184, 5, 14, sub_A5045);
      if ( !byte_199F18 && !CanShowStarPlanets_A44FC(a1, currentPlayer_19999C) )
        CopyHString_8F6DF(stars_19306C[a1].spectralClass + 15, byte_19D228);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA20C6 je epilog funkce */
    }
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 84E9D: using guessed type int DrawMainScreen_84E9D(_DWORD);
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 133EF4: using guessed type int qsort(_DWORD, _DWORD, _DWORD, _DWORD);
// 190470: using guessed type int dword_190470[6];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 193184: using guessed type int dword_193184;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F18: using guessed type char byte_199F18;
// 199F1D: using guessed type char byte_199F1D;
// 19D214: using guessed type int dword_19D214;
// 19D218: using guessed type int dword_19D218;
// 19D32C: using guessed type char byte_19D32C;
// 19D32D: using guessed type char byte_19D32D;


//----- (000A432F) --------------------------------------------------------
void sub_A432F_131( int a1, int a2, int a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7, int a8)
{
  int16_t i; // dx
  int v9; // eax
  uint8_t v10; // al
  _WORD *v11; // eax
  int16_t v14; // [esp+Ch] [ebp-4h]

  *a4 = 0;
  *a5 = 0;
  *a6 = 0;
  *a7 = 0;
  memset(a8, 0, 12);
  for ( i = 0; ; ++i )
  {
    if ( i >= numShips_199994 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA301F je epilog funkce */
    /* wave 182: 0xA437B/0xA43A0/0xA43AE compare 16-bit words; the caller
       passes a2 with the upper half of a pointer (DrawFleetDescription_A26E3 v57) */
    if ( (uint16_t)GetShipOwner_77FF5(i) == (uint16_t)a3 )
    {
      v9 = 129 * i + ((uint8_t*)ships_197F9C);
      if ( *(char *)(v9 + 100) < 3 && *(_WORD *)(v9 + 103) == (uint16_t)a1 && *(_WORD *)(v9 + 105) == (uint16_t)a2 )
        break;
    }
LABEL_19:
    ;
  }
  v14 = *(uint8_t *)(v9 + 16);
  if ( (uint16_t)v14 > 5u )
    v14 = 5;
  v10 = ships_197F9C[i].design.type;
  if ( v10 )
  {
    if ( v10 <= 1u )
    {
      ++*a5;
    }
    else
    {
      if ( v10 > 2u )
      {
        if ( v10 != 4 )
          goto LABEL_18;
        v11 = a6;
        goto LABEL_17;
      }
      ++*a7;
    }
LABEL_18:
    ++*a4;
    goto LABEL_19;
  }
  v11 = (_WORD *)(a8 + 2 * v14);
LABEL_17:
  ++*v11;
  goto LABEL_18;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (000A4426) --------------------------------------------------------
_BOOL1 sub_A4426( int a1)
{
  unsigned int v1; // kr08_4
  char v3[120]; // [esp+0h] [ebp-78h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sprintf(v3, "%d> %s", a1, (char *)(((uint8_t*)stars_19306C) + 113 * a1));
  if ( strlen(v3) >= 0x14 )
    v3[20] = 0;
  v1 = strlen(v3) + 1;
  return !dword_193274 || strncmp(v3, dword_193274, (int16_t)(v1 - 1));
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 13ACDE: using guessed type int strncmp(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 193274: using guessed type int dword_193274;


//----- (000A449A) --------------------------------------------------------
void sub_A449A( int a1)
{
  char v1[120]; // [esp+0h] [ebp-78h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sprintf(v1, "%d> %s", a1, (char *)(((uint8_t*)stars_19306C) + 113 * a1));
  if ( strlen(v1) >= 0x14 )
    v1[20] = 0;
  strncmp(v1, dword_193274, (int16_t)strlen(v1));
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA4494 je epilog funkce */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 13ACDE: using guessed type int strncmp(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 193274: using guessed type int dword_193274;


//----- (000A44FC) --------------------------------------------------------
_BOOL1 CanShowStarPlanets_A44FC( int a1, int a2)
{
  int v2; // ecx
  char v4; // dl
  _BOOL1 v5; // ah
  _BOOL1 result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v4 = IsStarExploredBy_79E32(a2, a1);
  v5 = IsPlayerOmniscient_79E06(a2);
  result = stars_19306C[v2].spectralClass == 6;
  if ( stars_19306C[v2].spectralClass == 6 )
    return 0;
  if ( v4 || v5 )
    return 1;
  return result;
}
// 19306C: using guessed type int stars_19306C;


//----- (000A453F) --------------------------------------------------------
/* vlna 89: `enter 5CCh, 0 / push eax` - var_5D0 (=v32) je SPILLNUTY registrovy
   argument, ktery IDA nechala neinicializovany (`variable 'v32' is possibly
   undefined`). Index rasy/vladce. */
void ShowColonyInfo_A453F( int16_t a1)
{
  int v0; // ecx
  char *v1; // eax
  char *v2; // edi
  char *v3; // edi
  int16_t v4; // ax
  char *v5; // eax
  char *v6; // eax
  char *v7; // edi
  char *v8; // eax
  char *v9; // edi
  char *v10; // eax
  char *v11; // edi
  char *v12; // edi
  char *v13; // eax
  char *v14; // edi
  char *v15; // eax
  uint16_t v16; // ax
  char *v17; // eax
  char *v18; // edi
  char *v19; // edi
  char *v20; // edi
  char *v21; // eax
  char *v22; // edi
  char *v23; // eax
  uint16_t v24; // ax
  char *v25; // eax
  char *v26; // edi
  char *v27; // edi
  int v28; // eax
  int v29; // [esp-4h] [ebp-536h]
  int v30; // [esp-4h] [ebp-536h]
  int v31; // [esp-4h] [ebp-536h]
  int16_t v32; // [esp+0h] [ebp-532h]
  char v33; // [esp+3h] [ebp-52Fh] BYREF
  char v34[999]; // [esp+4h] [ebp-52Eh] BYREF
  char v35; // [esp+3EBh] [ebp-147h] BYREF
  char v36[199]; // [esp+3ECh] [ebp-146h] BYREF
  char v37; // [esp+4B3h] [ebp-7Fh] BYREF
  char v38[100]; // [esp+4B4h] [ebp-7Eh] BYREF
  _BYTE v39[80]; // [esp+518h] [ebp-1Ah] BYREF
  char v40[32]; // [esp+568h] [ebp+36h] BYREF
  char v41[32]; // [esp+588h] [ebp+56h] BYREF
  int16_t v42[7]; // [esp+5A8h] [ebp+76h] BYREF   sub_E5430 fills all 7 words
  char v48[12]; // [esp+5B8h] [ebp+86h] BYREF
  char v49[12]; // [esp+5C4h] [ebp+92h] BYREF

  v32 = a1;   /* vlna 89: spillnute EAX */
  v0 = 17 * v32;
  strcpy(v40, GetHString_7A990(0x16Eu));
  strcpy(v41, GetHString_7A990(0x16Fu));
  sub_E5430((_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C), (_BYTE *)(v0 + (uint8_t*)planets_1930D4), v42);
  v1 = GetHString_7A990(0x170u);
  sprintf(v36, aM2530, v1);
  v2 = (char *)v36 - 1;   /* vlna 124: cil je sousedni buffer v36, ne &v35 */
  do
    ++v2;
  while ( *v2 );
  strcpy(v2, byte_179C5A);
  v3 = (char *)v36 - 1;   /* vlna 124: cil je sousedni buffer v36, ne &v35 */
  do
    ++v3;
  while ( *v3 );
  strcpy(v3, (char *)&off_179C5D);
  v4 = (int16_t)sub_E0B4F((int16_t *)(v0 + (uint8_t*)planets_1930D4), currentPlayer_19999C);   /* wave 182: 0xA4615 */
  sprintf(v34, v36, v4);
  if ( g_orion150 )   /* 1.50 0A463A, A4632..A4639, A463F..A4642: sub_1E83EB - halves (x.5) */
    sub_1E83EB((int)(intptr_t)v38, (uint16_t)v42[4]);
  else if ( v42[4] )
  {
    v29 = v42[4] / 2;
    v6 = GetHString_7A990(0x171u);
    sprintf(v38, byte_179C6A, v6, v29);
  }
  else
  {
    v5 = GetHString_7A990(0x171u);
    sprintf(v38, byte_179C61, v5);
  }
  v7 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
  do
    ++v7;
  while ( *v7 );
  strcpy(v7, v38);
  v30 = v42[5];
  v8 = GetHString_7A990(0x172u);
  sprintf(v38, byte_179C6A, v8, v30);
  v9 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
  do
    ++v9;
  while ( *v9 );
  strcpy(v9, v38);
  v31 = v42[6];
  v10 = GetHString_7A990(0x173u);
  sprintf(v38, byte_179C6A, v10, v31);
  v11 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
  do
    ++v11;
  while ( *v11 );
  strcpy(v11, v38);
  if ( v42[1] )
  {
    v14 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
    do
      ++v14;
    while ( *v14 );
    strcpy(v14, aM2517);
    v15 = GetHString_7A990(0x175u);
    sprintf(v38, byte_179C90, v15);
    if ( v42[1] <= 0 )
      v16 = 393;
    else
      v16 = 394;
    v17 = GetHString_7A990(v16);
    sprintf(v38, byte_179C95, v17);
    sprintf(v49, "%d%%\n", abs16(v42[1]));
    v18 = (char *)v38 - 1;   /* vlna 124: cil je sousedni buffer v38, ne &v37 */
    do
      ++v18;
    while ( *v18 );
    strcpy(v18, v49);
  }
  else
  {
    v12 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
    do
      ++v12;
    while ( *v12 );
    strcpy(v12, aM2527);
    v13 = GetHString_7A990(0x174u);
    sprintf(v38, byte_179C7D, v13);
  }
  strlen(v34);
  v19 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
  do
    ++v19;
  while ( *v19 );
  strcpy(v19, v38);
  if ( v42[3] )
  {
    v22 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
    do
      ++v22;
    while ( *v22 );
    strcpy(v22, aM2517);
    v23 = GetHString_7A990(0x177u);
    sprintf(v38, byte_179C90, v23);
    if ( v42[3] <= 0 )
      v24 = 396;
    else
      v24 = 395;
    v25 = GetHString_7A990(v24);
    sprintf(v38, byte_179C95, v25);
    sprintf(v48, "%d%%\n", abs16(v42[3]));
    v26 = (char *)v38 - 1;   /* vlna 124: cil je sousedni buffer v38, ne &v37 */
    do
      ++v26;
    while ( *v26 );
    strcpy(v26, v48);
  }
  else
  {
    v20 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
    do
      ++v20;
    while ( *v20 );
    strcpy(v20, aM2527);
    v21 = GetHString_7A990(0x176u);
    sprintf(v38, byte_179C7D, v21);
  }
  strlen(v34);
  v27 = (char *)v34 - 1;   /* vlna 124: cil je sousedni buffer v34, ne &v33 */
  do
    ++v27;
  while ( *v27 );
  strcpy(v27, v38);
  strcpy(v36, GetHString_7A990(0x178u));
  /* vlna 89: asm `movsx eax, [var_5D0] / call GetPlanetNameRaw_77B42 / push eax` */
  v28 = GetPlanetNameRaw_77B42(v32);
  sprintf(v39, v36, v28);
  ShowTitledMessage_A5EB2((int)v39, (int)v34);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA20C7 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 179C5D: using guessed type _UNKNOWN *off_179C5D;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000A4989) --------------------------------------------------------
void DrawStarSystemNotes_A4989(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  int v8; // eax
  uint16_t v9; // ax
  int16_t v10; // bx
  int v11; // ecx
  char *v12; // edi
  char *v13; // edi
  int16_t v14; // bx
  char v15; // al
  char *v16; // edi
  char *v17; // edi
  char *v18; // edi
  int16_t v19; // si
  int16_t v20; // di
  int16_t v21; // ax
  int16_t v22; // dx
  int16_t v23; // bx
  int16_t v24; // [esp+0h] [ebp-72h]
  int16_t v25; // [esp+4h] [ebp-6Eh]
  char v26; // [esp+6h] [ebp-6Ch]
  char v27; // [esp+7h] [ebp-6Bh] BYREF
  char v28[200]; // [esp+8h] [ebp-6Ah] BYREF
  _BYTE v29[8]; // [esp+D0h] [ebp+5Eh] BYREF
  int v30; // [esp+D8h] [ebp+66h]
  int v31; // [esp+DCh] [ebp+6Ah]
  int v32; // [esp+E0h] [ebp+6Eh]

  a1 = (int16_t)a1;   /* eax spilled to var_E0 (word ptr): read as a word */
  a2 = (uint16_t)a2;   /* edx spilled to var_E4 (word ptr): read as a word */
  v24 = a2;   /* wave 181: v24 saved by the prologue (push edx) */
  v25 = a1;   /* wave 181: v25 saved by the prologue (push eax) */
  v32 = a5 + a3 + a7;
  v31 = a6 + a4 + a8;
  v8 = players_197F98[currentPlayer_19999C].color;
  qmemcpy(v29, BuildColorRamp_8E5C5(1u, (uint8_t)byte_10010[v8], (uint8_t)byte_10010[v8] + 6), sizeof(v29));
  v28[0] = 0;
  SetFontStyle_120BB5(1, (int)v29);
  switch ( v24 )
  {
    case 0:
      strcpy(v28, GetHString_7A990(0x17Cu));
      v14 = 0;
      v30 = GetStringWidth_12066F((int)v28);
      while ( v14 < numPlayers_199998 )
      {
        /* vlna 146: asm 0xA4B30 - eax = ((uint8_t*)players_197F98) + 3753*bx, edx = ((uint8_t*)stars_19306C) + 113*var_E0 */
        v15 = sub_79D50(3753 * v14 + (uint8_t*)players_197F98, 113 * v25 + ((uint8_t*)stars_19306C));
        if ( v15 )
        {
          v16 = (char *)v28 - 1;   /* vlna 124: cil je sousedni buffer v28, ne &v27 */
          do
            ++v16;
          while ( *v16 );
          strcpy(v16, (char *)(3753 * v14 + (uint8_t*)players_197F98 + (g_orion150 ? 21 : 1)));   /* 1.50 A4B45: +15h */
          v17 = (char *)v28 - 1;   /* vlna 124: cil je sousedni buffer v28, ne &v27 */
          do
            ++v17;
          while ( *v17 );
          strcpy(v17, asc_179CA2);
        }
        ++v14;
      }
      goto LABEL_24;
    case 1:
      v9 = 378;
      goto LABEL_3;
    case 2:
      v9 = 377;
LABEL_3:
      strcpy(v28, GetHString_7A990(v9));
      v30 = GetStringWidth_12066F((int)v28);
      break;
    case 3:
      strcpy(v28, GetHString_7A990(0x17Bu));
      v10 = 0;
      v30 = GetStringWidth_12066F((int)v28);
      while ( v10 < numPlayers_199998 )
      {
        v11 = 3753 * v10;
        if ( (uint8_t)sub_79CF9(v11 + (uint8_t*)players_197F98, 113 * v25 + ((uint8_t*)stars_19306C)) )
        {
          v12 = (char *)v28 - 1;   /* vlna 124: cil je sousedni buffer v28, ne &v27 */
          do
            ++v12;
          while ( *v12 );
          strcpy(v12, (char *)(v11 + (uint8_t*)players_197F98 + 21));
          v13 = (char *)v28 - 1;   /* vlna 124: cil je sousedni buffer v28, ne &v27 */
          do
            ++v13;
          while ( *v13 );
          strcpy(v13, asc_179CA2);
        }
        ++v10;
      }
LABEL_24:
      *(&v26 + (int16_t)strlen(v28)) = 0;
      v18 = (char *)v28 - 1;   /* vlna 124: cil je sousedni buffer v28, ne &v27 */
      do
        ++v18;
      while ( *v18 );
      strcpy(v18, asc_179C33);
      break;
    default:
      break;
  }
  v19 = v30 + 2;
  v20 = MeasureWrappedTextHeight_103CD6(v30 + 2, (int)v28, 0);
  v21 = MeasureTextHeightAlt_103CAF(v19, (int)v28);
  v22 = v31;
  v23 = v21;
  GetFontHeight_122259();
  sub_8F055(v32, v22, (int16_t)(v20 + 12), v23 + 5, 0x3Fu);
  PrintWrappedTextEx_103915(0, (int16_t)(v32 + 7), (int16_t)(v31 + 5), (int)v28, v19);   /* wave 182: 0xA4C05 */
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA2C08 je epilog funkce */
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000A4C0F) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - DrawPlanetDescription_A2123 with the two outputs in locals and flag 1;
   eax, edx, ebx, ecx and three stack words (retn 0Ch) */
int sub_A4C0F(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int16_t v8; // [var_8]
  int16_t v9; // [var_4]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  return DrawPlanetDescription_A2123((int16_t)a1, (int16_t)a2, (int16_t)a3, (int16_t)a4, (int16_t)a5, (int16_t)a6, (int16_t)a7, &v8, &v9, 1);
}


//----- (000A4C41) --------------------------------------------------------
void sub_A4C41( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v5; // bx
  int16_t v6; // ax
  int16_t v7; // cx
  int v8 = 0; // eax
  int16_t v9; // di
  int v10 = 0; // eax
  int v11 = 0; // eax
  _BYTE v15[8]; // [esp+10h] [ebp-24h] BYREF
  int v16; // [esp+18h] [ebp-1Ch]
  int v17; // [esp+1Ch] [ebp-18h]
  int v18; // [esp+20h] [ebp-14h]
  int v19; // [esp+24h] [ebp-10h]
  int v20; // [esp+28h] [ebp-Ch]
  int v21; // [esp+2Ch] [ebp-8h]
  int v22; // [esp+30h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_28 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_2C (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_30 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_34 (word ptr): read as a word */
  qmemcpy(v15, BuildColorRamp_8E5C5(4u, 60, 65), sizeof(v15));
  SetFontStyle_120BB5(4, (int)v15);
  v17 = 305;
  v5 = GetStringWidth_12066F(a5);
  if ( v5 > 265 )
    SetFontStyle_120BB5(3, (int)v15);
  if ( v5 >= 60 )
    v6 = 2;
  else
    v6 = 4;
  SetFontCharSpacing_120E8C(v6);
  v7 = GetFontCharSpacing_8F645();
  LOWORD(v8) = HIWORD(fontIndex_1B61E4);
  v18 = v8;
  v9 = GetFontHeight_122259();
  dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_4, 73, lbxCachePool_193174);
  v21 = a1 + a3 + *(int16_t *)dword_193070 / 2;
  v19 = a2 + a4 + 17 + (20 - (int16_t)(v9 + 1)) / 2;
  FitFontToWidth_8FDA1(a5, (int)v15, v18, v7, 0, v17, 1);
  LOWORD(v10) = GetFontStyle_8F64C();
  v20 = v10;
  LOWORD(v11) = GetFontCharSpacing_8F645();
  v22 = v11;
  v16 = (int16_t)v20;
  qmemcpy(v15, BuildColorRamp_8E5C5(v20, 60, 65), sizeof(v15));
  SetFontStyle_120BB5(v16, (int)v15);
  SetFontCharSpacing_120E8C(v22);
  if ( (int16_t)v20 < 3 )
    v19 += 3 - v20;
  sub_90089(v21, v19, 61, a5);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA3BBE je epilog funkce */
}
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (000A4DB1) --------------------------------------------------------
int16_t sub_A4DB1( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // [esp+0h] [ebp-8h] BYREF
  int16_t v7; // [esp+4h] [ebp-4h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  return DrawFleetDescription_A26E3(a1, a2, a3, a4, a5, &v6, &v7, 1);
}


//----- (000A4DD9) --------------------------------------------------------
int sub_A4DD9()
{
  int v0; // ebx
  int result; // eax
  int v2; // edx

  v0 = 0;
  do
  {
    result = (int16_t)v0;
    v2 = dword_19D220;
    byte_1BB658[4 * (int16_t)v0] = 1;
    byte_1BB659[4 * (int16_t)v0] = *(_BYTE *)(v2 + 4 * (int16_t)v0 + 1);
    byte_1BB65A[4 * (int16_t)v0] = *(_BYTE *)(v2 + 4 * (int16_t)v0 + 2);
    LOBYTE(v2) = *(_BYTE *)(v2 + 4 * (int16_t)v0++ + 3);
    byte_1BB65B[4 * result] = v2;
  }
  while ( (int16_t)v0 < 64 );
  return result;
}
// 19D220: using guessed type int dword_19D220;


//----- (000A4E1B) --------------------------------------------------------
void sub_A4E1B( int a1)
{
  char v2[120]; // [esp+0h] [ebp-78h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  dword_193274 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)dword_19D214, 20);
  memset(dword_193274, 0, 20);
  sprintf(v2, "%d> %s", a1, (char *)(((uint8_t*)stars_19306C) + 113 * a1));
  if ( strlen(v2) >= 0x14 )
    v2[20] = 0;
  sprintf(dword_193274, v2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA4494 je epilog funkce */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 193274: using guessed type int dword_193274;
// 19D214: using guessed type int dword_19D214;


//----- (000A4E93) --------------------------------------------------------
int64_t sub_A4E93( int a1, int a2, int a3, _BYTE *a4)
{
  int16_t v4; // dx
  char *v5; // eax
  int v7; // [esp-Ch] [ebp-48h]
  char v8[28]; // [esp+4h] [ebp-38h] BYREF
  _BYTE v9[12]; // [esp+20h] [ebp-1Ch] BYREF
  int v10; // [esp+2Ch] [ebp-10h] BYREF
  int v11; // [esp+30h] [ebp-Ch] BYREF
  int v12; // [esp+34h] [ebp-8h] BYREF
  int v13; // [esp+38h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  *a4 = 0;
  sub_A432F_131(a1, a2, a3, &v10, &v12, &v13, &v11, (int)v9);   /* 1.50 A4EB9: not hooked */
  v4 = v10 - (v13 + v11 + v12);
  strcpy(v8, (char *)GetPlayerNameStr_78477(a3));
  v7 = (int16_t)v10;
  v5 = GetHString_7A990(0x17Du);
  return sprintf(a4, v5, v7, v8, v4);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);


//----- (000A4F1F) --------------------------------------------------------
unsigned int sub_A4F1F( int a1, int a2, int a3, int a4, int a5, _WORD *a6)
{
  unsigned int v6; // esi
  int16_t v8; // [esp+0h] [ebp-8h] BYREF
  int16_t v9; // [esp+4h] [ebp-4h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v6 = a1;
  sub_A3FE6(a1);
  return sub_A1C74(v6, a2, a3, 0, 0, a4, a5, &v9, a6, &v8);
}


//----- (000A4F58) --------------------------------------------------------
void sub_A4F58()
{
  int16_t v0; // dx
  int16_t v1; // di
  unsigned int v2; // esi
  int16_t v3; // cx
  int16_t v4; // bx

  v0 = word_192FE6[0];
  v1 = word_192FE4[0];
  v2 = word_192FDE[0];
  v3 = word_192FF4[0];   /* wave 169: value, asm `mov cx, word_18AFF4` */
  v4 = word_192FF6[0];   /* wave 169: value, asm `mov bx, word_18AFF6` */
  sub_A3FE6(word_192FDE[0]);
  /* vlna 156: word_192FEC uz je adresa pole, & se zahazuje */
  sub_A1C74(v2, v1, v0, v3, v4, 13, 47, word_192FEA, word_192FEC, word_192FEE);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA20C6 je epilog funkce */
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEC: using guessed type int16_t word_192FEC;
// 192FEE: using guessed type int16_t word_192FEE[];
// 192FF4: using guessed type int16_t word_192FF4;
// 192FF6: using guessed type int16_t word_192FF6;


//----- (000A4FBE) --------------------------------------------------------
void ShowStarSystemPanel_A4FBE(int a1, int a2, int a3)
{
  int v3; // esi
  int16_t v4; // cx
  char *v5; // eax
  int v7; // [esp-4h] [ebp-5Ch]
  _BYTE v8[80]; // [esp+0h] [ebp-58h] BYREF
  int v9; // [esp+50h] [ebp-8h]
  int v10; // [esp+54h] [ebp-4h]

  v3 = word_192FDE[0];
  LOWORD(a3) = word_192FF6[0];   /* wave 169: value, asm 0xA4FD2 */
  LOWORD(a2) = word_192FE4[0];
  v10 = a3;
  v4 = word_192FF4[0];   /* wave 169: value, asm 0xA4FE9 */
  v9 = a2;
  v7 = ((uint8_t*)stars_19306C) + 113 * word_192FDE[0];
  v5 = GetHString_7A990(0x16Au);
  sprintf(v8, v5, v7);
  sub_A3FE6(v3);
  /* wave 168: the 5th argument is word_192FE6 (the panel y). The asm loads
     it into DX at 0xA4FFB, before sprintf_, and pushes it at 0xA5032;
     Hex-Rays typed sprintf as returning int64 and emitted SWORD2 of that
     return value, so the panel was drawn at a garbage y, off screen. */
  DrawStarSystemInfo_A31DA(v3, 1, (int)v8, (int16_t)v9, word_192FE6[0], v4, (int16_t)v10, 13, 47);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FF4: using guessed type int16_t word_192FF4;
// 192FF6: using guessed type int16_t word_192FF6;
// 19306C: using guessed type int stars_19306C;


//----- (000A5045) --------------------------------------------------------
int sub_A5045(int a1, int a2)
{
  return *(int16_t *)(a1 + 4) - *(int16_t *)(a2 + 4);
}


//----- (000A5050) --------------------------------------------------------
void sub_A5050()
{
  int v0; // esi
  int v1; // edi
  int j; // ecx
  int v3; // eax
  int v4; // [esp+0h] [ebp-10h]
  int i; // [esp+8h] [ebp-8h]
  uint8_t v6; // [esp+Ch] [ebp-4h]

  v0 = 0;
  sub_13372A();
  for ( i = 0; ; i += 256 )
  {
    v1 = i;
    for ( j = 0; j != 1024; j += 4 )
    {
      v3 = 100 - (uint8_t)byte_1823E0[v0];
      ++v1;
      v4 = v3 * (uint8_t)byte_1BB35B[j] / 100;
      v6 = v3 * (uint8_t)byte_1BB35A[j] / 100;
      LOBYTE(v3) = v3 * (uint8_t)byte_1BB359[j] / 100;
      byte_19C813[v1] = sub_1338C9(v3, v6, v4);
    }
    if ( ++v0 >= 10 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA20C6 je epilog funkce */
  }
}


//----- (000A512E) --------------------------------------------------------
void DrawRemappedPicture_A512E( int a1, int a2, int16_t *a3, int a4)
{
  int16_t v7; // bx
  int16_t v8; // dx
  char *v9; // edx
  int v10; // edx
  int v11; // eax
  char *v12; // eax
  int16_t v13; // dx
  int16_t v14; // dx
  int v15; // [esp+10h] [ebp-14h]
  int v16; // [esp+14h] [ebp-10h]
  int16_t v17; // [esp+18h] [ebp-Ch]
  int16_t v18; // [esp+1Ch] [ebp-8h]
  int16_t v19; // [esp+20h] [ebp-4h]

  v18 = 0;
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( a1 > (int16_t)dword_1BBA4E )
      return;
    if ( a2 > (int16_t)dword_1BBA52 )
      return;
    v7 = a1 + *(_WORD *)curFlic_1BC2A8 - 1;
    v19 = v7;
    if ( v7 < SHIWORD(dword_1BBA4A) )
      return;
    v8 = a2 + *(_WORD *)(curFlic_1BC2A8 + 2) - 1;
    v17 = v8;
    if ( v8 < SHIWORD(dword_1BBA4E) )
      return;
    if ( a1 < SHIWORD(dword_1BBA4A)
      || a2 < SHIWORD(dword_1BBA4E)
      || v7 > (int16_t)dword_1BBA4E
      || v8 > (int16_t)dword_1BBA52 )
    {
      v18 = 1;
    }
  }
  curFlic_1BC2A8 = (int)a3;
  v9 = (char *)a3 + *(_DWORD *)&a3[2 * a3[2] + 6];
  dword_19D224 = a4;
  v16 = (int)v9;
  v10 = a4 + *(_DWORD *)(a4 + 12 + 4 * *(int16_t *)(a4 + 4));
  v15 = v10;
  if ( !v18 )
  {
    if ( dword_1BBA28 >= 2 )
    {
      sub_138CEE(a1, a2, a1 + *a3 - 1, a2 + a3[1] - 1);
      v10 = a2 + 100;
      sub_138CEE(a1 + 100, v10, a1 + 100 + *(int16_t *)curFlic_1BC2A8 - 1, v10 + *(int16_t *)(curFlic_1BC2A8 + 2) - 1);
    }
    switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
    {
      case 0:
        sub_A53DC(a1, a2, v16, v15);
        goto LABEL_16;
      case 1:
        v12 = aRemapDrawNotSu;
        goto LABEL_23;
      case 2:
        v12 = aRemapDrawNotSu_0;
        goto LABEL_23;
      case 3:
        goto LABEL_22;
      default:
        goto LABEL_16;
    }
  }
  if ( !word_1845DA )
  {
    if ( dword_1BBA28 >= 2 )
    {
      v10 = a2;
      sub_138CEE(a1, a2, v19, v17);
    }
    switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
    {
      case 0:
        sub_A54F2(a1, a2, v16, v15);
        return;
      case 1:
        ExitWithMessage_126487(aRemapDrawNotSu_2, v10);
      case 2:
        ExitWithMessage_126487(aRemapDrawNotSu_3, v10);
      case 3:
LABEL_22:
        v12 = aRemapDrawNotSu_1;
LABEL_23:
        ExitWithMessage_126487(v12, v10);
      default:
        break;
    }
  }
LABEL_16:
  v11 = curFlic_1BC2A8;
  ++*(_WORD *)(dword_19D224 + 4);
  ++*(_WORD *)(v11 + 4);
  if ( (*(_BYTE *)(v11 + 11) & 0x20) == 0 )
  {
    if ( *(_WORD *)(v11 + 4) < *(_WORD *)(v11 + 6) )
      goto LABEL_36;
    v13 = *(uint8_t *)(v11 + 8);
    goto LABEL_35;
  }
  if ( *(uint8_t *)(v11 + 8) < *(int16_t *)(v11 + 4) )
  {
    if ( *(int16_t *)(v11 + 4) == *(uint8_t *)(v11 + 8) + 1 )
    {
      *(_WORD *)(v11 + 4) = 0;
      goto LABEL_36;
    }
    if ( *(_WORD *)(v11 + 4) < *(_WORD *)(v11 + 6) )
      goto LABEL_36;
    v13 = *(_WORD *)(v11 + 6) - 1;
LABEL_35:
    *(_WORD *)(v11 + 4) = v13;
  }
LABEL_36:
  if ( (*(_BYTE *)(dword_19D224 + 11) & 0x20) == 0 )
  {
    if ( *(_WORD *)(dword_19D224 + 4) < *(_WORD *)(dword_19D224 + 6) )
      return;
    v14 = *(uint8_t *)(dword_19D224 + 8);
    goto LABEL_44;
  }
  if ( *(uint8_t *)(dword_19D224 + 8) >= *(int16_t *)(dword_19D224 + 4) )
    return;
  if ( *(int16_t *)(dword_19D224 + 4) == *(uint8_t *)(dword_19D224 + 8) + 1 )
  {
    *(_WORD *)(dword_19D224 + 4) = 0;
    return;
  }
  if ( *(_WORD *)(dword_19D224 + 4) >= *(_WORD *)(dword_19D224 + 6) )
  {
    v14 = *(_WORD *)(dword_19D224 + 6) - 1;
LABEL_44:
    *(_WORD *)(dword_19D224 + 4) = v14;
  }
}
// A530C: v19 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// A5308: v17 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1845DA: using guessed type int16_t word_1845DA;
// 19D224: using guessed type int dword_19D224;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (000A53DC) --------------------------------------------------------
void sub_A53DC( int a1, int a2, int a3, int a4)
{
  int v5; // ecx
  int v6; // ebx
  int16_t *v7; // eax
  int16_t v8; // dx
  int16_t v9; // ax
  uint8_t *v10; // eax
  char v11; // dl
  int v13; // [esp+Ch] [ebp-28h]
  int v14; // [esp+10h] [ebp-24h]
  int v15; // [esp+14h] [ebp-20h]
  int v16; // [esp+18h] [ebp-1Ch]
  int v17; // [esp+1Ch] [ebp-18h]
  int16_t v18; // [esp+20h] [ebp-14h]
  int16_t v19; // [esp+24h] [ebp-10h]
  int16_t v20; // [esp+28h] [ebp-Ch]
  int16_t v21; // [esp+2Ch] [ebp-8h]
  uint8_t v22; // [esp+30h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v18 = *(_WORD *)curFlic_1BC2A8;
  v20 = *(_WORD *)(curFlic_1BC2A8 + 2);
  v15 = *(uint16_t *)(a3 + 2);
  v5 = 2;
  v6 = a1 + (v15 + a2) * HIDWORD(qword_184530);
  v17 = v6;
  while ( v20 > v15 )
  {
    v7 = (int16_t *)(a3 + 2 * v5);
    v5 += 2;
    v8 = *v7;
    v9 = v7[1];
    v19 = v8;
    v21 = v9;
    if ( v8 )
    {
      v6 += v9;
      v13 = 2 * v5;
      v16 = 0;
      v14 = v6 + v8;
      v10 = (uint8_t *)(a3 + 2 * v5);
      while ( v6 < v14 )
      {
        v22 = *(_BYTE *)(a4 + v16 + v18 * v15 + v21);
        if ( v22 )
          v11 = byte_19C714[256 * v22 + (uint8_t)byte_1BC79C[*v10]];
        else
          v11 = byte_1BC79C[*v10];
        *(_BYTE *)(v6 + drawPage_1BB904) = v11;
        ++v13;
        ++v16;
        ++v10;
        ++v6;
      }
      v5 += (v19 + 1) / 2;
    }
    else
    {
      v15 += v9;
      v17 += 640 * v9;
      v6 = v17;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA53D8 je epilog funkce */
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (000A54F2) --------------------------------------------------------
void sub_A54F2( int a1, int a2, int a3, int a4)
{
  int16_t v5; // bx
  int16_t v6; // ax
  int16_t v7; // cx
  int16_t v8; // dx
  int v9; // ecx
  int v10; // esi
  int v11; // edi
  int v12; // ebx
  int16_t *v13; // eax
  int v14; // edi
  int v15; // eax
  int16_t *v16; // eax
  int16_t v17; // dx
  int16_t v18; // ax
  int16_t v19; // ax
  int16_t v20; // ax
  char v21; // al
  int v23; // [esp+4h] [ebp-4Ch]
  int v24; // [esp+8h] [ebp-48h]
  uint8_t *v25; // [esp+Ch] [ebp-44h]
  int v26; // [esp+10h] [ebp-40h]
  int v27; // [esp+10h] [ebp-40h]
  int v29; // [esp+24h] [ebp-2Ch]
  int v30; // [esp+28h] [ebp-28h]
  int16_t v31; // [esp+2Ch] [ebp-24h]
  int16_t v32; // [esp+30h] [ebp-20h]
  int16_t v33; // [esp+34h] [ebp-1Ch]
  int16_t v34; // [esp+38h] [ebp-18h]
  int16_t v35; // [esp+40h] [ebp-10h]
  int16_t v36; // [esp+48h] [ebp-8h]
  uint8_t v37; // [esp+4Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v32 = *(_WORD *)curFlic_1BC2A8;
  if ( a1 < SHIWORD(dword_1BBA4A) )
  {
    v5 = HIWORD(dword_1BBA4A);
    v36 = HIWORD(dword_1BBA4A) - a1;
  }
  else
  {
    v36 = 0;
    v5 = a1;
  }
  if ( a2 < SHIWORD(dword_1BBA4E) )
  {
    v35 = HIWORD(dword_1BBA4E) - a2;
    v6 = HIWORD(dword_1BBA4E);
  }
  else
  {
    v35 = 0;
    v6 = a2;
  }
  v7 = a1 + v32 - 1;
  v8 = *(_WORD *)(curFlic_1BC2A8 + 2) + a2 - 1;
  if ( v7 >= (int16_t)dword_1BBA4E )
    v7 = dword_1BBA4E;
  v34 = v7 - v5 + 1;
  if ( v8 >= (int16_t)dword_1BBA52 )
    v8 = dword_1BBA52;
  v31 = v8 - v6 + 1;
  v9 = 2;
  v10 = HIDWORD(qword_184530) * v6 + a1;
  v11 = *(uint16_t *)(a3 + 2);
  v12 = v10;
  while ( v11 < v35 )
  {
    v13 = (int16_t *)(a3 + 2 * v9);
    if ( *v13 )
      v9 += (*v13 + 1) / 2;
    else
      v11 += (uint16_t)v13[1];
    v9 += 2;
  }
  if ( v11 > v35 )
  {
    v10 += HIDWORD(qword_184530) * (v11 - v35);
    v12 = v10;
  }
  v14 = v11 - v35;
  v15 = v36;
  while ( 1 )
  {
    v23 = v10 + v15;
    v24 = v10 + v34 + v15;
    while ( 1 )
    {
      if ( v14 >= v31 )
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA53D8 je epilog funkce */
      v16 = (int16_t *)(a3 + 2 * v9);
      v9 += 2;
      v17 = *v16;
      v18 = v16[1];
      v33 = v18;
      if ( !v17 )
        break;
      v12 += v18;
      v29 = 2 * v9;
      v30 = 0;
      v26 = v12 + v17;
      if ( v12 < v24 )
      {
        if ( v12 < v23 )
        {
          v19 = v23 - v12;
          if ( (int16_t)(v23 - v12) > v17 )
            v19 = v17;
          v29 += v19;
          v30 = v19;
          v12 += v19;
        }
        v20 = v24 - v12;
        if ( v12 + (int16_t)(v24 - v12) >= v26 )
          v20 = v26 - v12;
        v27 = v12 + v20;
        v25 = (uint8_t *)(a3 + v29);
        while ( v12 < v27 )
        {
          v37 = *(_BYTE *)(a4 + v30 + v33 + v14 * v32);
          if ( v37 )
            v21 = byte_19C714[256 * v37 + (uint8_t)byte_1BC79C[*v25]];
          else
            v21 = byte_1BC79C[*v25];
          *(_BYTE *)(v12 + drawPage_1BB904) = v21;
          ++v25;
          ++v29;
          ++v30;
          ++v12;
        }
      }
      v9 += (v17 + 1) / 2;
    }
    v14 += v18;
    v10 += 640 * v18;
    v15 = v36;
    v12 = v10;
  }
}
// 184532: using guessed type int dword_184532;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (000A573B) --------------------------------------------------------
void sub_A573B(
        int a1, int a2,
        int a3, int a4, int a5, int a6)
{
  int v6; // eax
  int16_t v7; // ax
  int16_t v8; // [esp+4h] [ebp-10h] BYREF
  int v9; // [esp+8h] [ebp-Ch]
  int v10; // [esp+Ch] [ebp-8h]
  int v11; // [esp+10h] [ebp-4h]

  if ( currentScreen_199A08 )
  {
    if ( currentScreen_199A08 == 29 )
    {
      a6 = 318;
      a5 = 293;
      v11 = 180;
      a2 = 306;
      v10 = 17;
      a4 = 0;
      a3 = 0;
    }
  }
  else
  {
    a4 = 13;
    a3 = 47;
    LOWORD(a1) = word_192FE0[0];
    a6 = word_192FE2[0] - 26;
    v6 = a1 - 91;
    a2 = word_192FF4[0] + word_192FE4[0];   /* wave 169: asm 0xA5772 */
    v11 = v6;
    LOWORD(v6) = word_192FF6[0] + word_192FE6[0];   /* wave 169: asm 0xA5784 */
    a5 = word_192FE2[0] - 51;
    v10 = v6;
  }
  v9 = a3 + v10;
  SaveWindowAndClipping_8FD71(&v8);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_8EBBB(3);
  v7 = MeasureTextWidth_103971(a5, byte_19D228, 3);
  PrintWrappedCenteredVEx_C5ED3((int16_t)(a4 + a2) + (a6 - v7) / 2, (int16_t)v9, a5, (uint16_t)v11, (int)byte_19D228, 3);
  RestoreWindowAndClipping_8FD56(v8);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA20C6 je epilog funkce */
}
// 103971: using guessed type int MeasureTextWidth_103971(_DWORD, _DWORD, _DWORD);
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FF4: using guessed type int16_t word_192FF4;
// 192FF6: using guessed type int16_t word_192FF6;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000A5844) --------------------------------------------------------
int LoadFleetBanner_A5844( int a1)
{
  int16_t v1; // ax
  int v2; // ebx
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * word_1931C2[6 * a1]));
  if ( v1 < 8 )
  {
    v2 = lbxCachePool_193174;
    v3 = players_197F98[v1].color + 273;
    return LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v3, v2);
  }
  if ( v1 == 8 )
  {
    v3 = 281;
    v2 = lbxCachePool_193174;
    return LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v3, v2);
  }
  if ( v1 < 15 )
  {
    v2 = lbxCachePool_193174;
    v3 = (int16_t)(v1 - 9) + 282;
    return LbxCacheLoad_127C27((int)aBuffer0Lbx_4, v3, v2);
  }
  return 0;
}
// A58A8: conditional instruction was optimized away because ax.2>=9
// 193174: using guessed type int lbxCachePool_193174;
// 1931C2: using guessed type int16_t word_1931C2[];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000A58CE) --------------------------------------------------------
int16_t sub_A58CE( int a1, int a2, int16_t *a3, int16_t *a4, _WORD *a5, int a6, int a7)   /* wave 175: returns the line count */
{
  int16_t v7; // si
  int16_t v8; // dx
  int16_t v9; // ax
  _DWORD v12[4]; // [esp+10h] [ebp-14h] - A58DE: 7 words (movsd x3 + movsw) copied from word_A1C66; the loop reads
                 // all 7, the 7th was the separate v13 (var_8)
  int v14; // [esp+20h] [ebp-4h]

  v12[0] = 2621481;
  v12[1] = 1703944;
  v12[2] = *(int *)((char *)&dword_A1C68[1] + 2);
  *((_WORD *)v12 + 6) = HIWORD(dword_A1C68[2]);
  v14 = 0;
  v7 = 0;
  while ( 1 )
  {
    v8 = *((_WORD *)v12 + v7);
    if ( *(_BYTE *)(v8 + (uint8_t*)colonies_192B18 + 361 * a1 + 310) )
    {
      if ( !(_WORD)v14 )
      {
        *a3 += GetFontStyle_8F64C() + 3;
        *a5 += GetFontStyle_8F64C() + 3;
      }
      *a3 += a6;
      if ( a7 )
      {
        Print_1212B3(a2, *a3, TECHNAME_AT(19 * v8));
      }
      else
      {
        *a5 += a6;
        v9 = GetStringWidth_12066F(TECHNAME_AT(19 * v8));
        if ( v9 > *a4 )
          *a4 = v9;
      }
      ++v14;
    }
    if ( ++v7 >= 7 )
      return v14;   /* wave 175: asm 0xA5999 `mov eax, [ebp+var_4]`, then the epilogue at 0xA30BF */
  }
}
// A1C68: using guessed type int[3];
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000A59A1) --------------------------------------------------------
int16_t ShowHelpPage_A59A1(int a1)
{
  int v0; // edx
  _DWORD *v1; // eax
  int v2; // ebx
  _BOOL1 v3; // al
  int v4; // eax
  int v5; // eax
  int v6; // ebx
  _DWORD *v7; // eax
  int v8; // edi
  _DWORD *v9; // eax
  int v10; // ecx
  int v11; // esi
  int v12; // eax
  int v13; // edx
  _DWORD *v14; // eax
  int v15; // edx
  int16_t v16; // ax
  int v17; // eax
  int v18; // eax
  int v19; // edi
  int v20; // ebx
  int v21; // edi
  int v22; // esi
  int v23; // ebx
  int v24; // esi
  int v25; // edi
  int v26; // edx
  int v27; // eax
  int16_t result; // ax
  int16_t v29; // [esp+0h] [ebp-2C46h]
  _BYTE v30[11256]; // [esp+4h] [ebp-2C42h] BYREF
  char v31[100]; // [esp+2BFCh] [ebp-4Ah] BYREF
  _BYTE v32[24]; // [esp+2C60h] [ebp+1Ah] BYREF
  _BYTE v33[8]; // [esp+2C78h] [ebp+32h] BYREF
  int v34; // [esp+2C80h] [ebp+3Ah]
  int v35; // [esp+2C84h] [ebp+3Eh]
  _WORD *v36; // [esp+2C88h] [ebp+42h]
  int16_t *v37; // [esp+2C8Ch] [ebp+46h]
  int v38; // [esp+2C90h] [ebp+4Ah]
  int v39; // [esp+2C94h] [ebp+4Eh]
  int v40; // [esp+2C98h] [ebp+52h] BYREF
  _DWORD *v41; // [esp+2C9Ch] [ebp+56h]
  int v42; // [esp+2CA0h] [ebp+5Ah] BYREF
  int v43; // [esp+2CA4h] [ebp+5Eh] BYREF
  int v44; // [esp+2CA8h] [ebp+62h]
  int v45; // [esp+2CACh] [ebp+66h] BYREF
  int v46; // [esp+2CB0h] [ebp+6Ah]
  int v47; // [esp+2CB4h] [ebp+6Eh] BYREF
  int v48; // [esp+2CB8h] [ebp+72h]
  int v49; // [esp+2CBCh] [ebp+76h] BYREF
  _BYTE v50[4]; // [esp+2CC0h] [ebp+7Ah] BYREF
  _BYTE v51[4]; // [esp+2CC4h] [ebp+7Eh] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_2CC8 (word ptr): read as a word */
  v29 = a1;   /* wave 184: the help page, spilled by push eax */
  v51[0] = 0;
  v50[0] = 0;
  word_19D35E = 0;
  word_19D360 = 0;
  ShowTextBox_A62E0(72500);
  sub_A64AB(0, v50, v51);
  qmemcpy(v33, BuildColorRamp_8E5C5(4u, v50[0], v51[0]), sizeof(v33));
  qmemcpy(v32, BuildColorRamp_8E5C5(2u, v50[0], v51[0]), 8u);
  sub_120940(4, (int)v33);
  GetFontHeight_122259();
  sub_120940(2, (int)v32);
  v0 = 4172;
  MarkBlock_1112EC(dword_19D354, 4172);
  v37 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)dword_19D354, 4172);
  v39 = 0;
  v38 = v29;
  v48 = 0;
  GetHelpLbxName_A6547(v31);
  do
  {
    MarkBlock_1112EC(dword_19D354, v0);
    v1 = LbxReloadNextRecords_126C37((int)v31, 0, dword_19D354, (int16_t)v38, 1u, 1403);
    v34 = (uint16_t)v48;
    v2 = 1403 * (uint16_t)v48;
    qmemcpy(&v30[v2], v1, 0x57Bu);
    MeasureTextHeightAlt_103CAF(339, (int)&v30[v2 + 103]);
    v0 = v34;
    ReleaseBlock_1113CC(dword_19D354, v34);
    v3 = v30[v2 + 80] != 0;
    v32[v0 + 8] = v3;
    if ( v3 )
    {
      OpenStreamFile_13AD33(v37, (int)&v30[v2 + 80]);
      v0 = (uint16_t)*(_DWORD *)&v30[v2 + 94];
      v4 = sub_13AFD2((int)v37, v0);
      v39 += v4;
      v39 += 1024;
      CloseStreamFile_13AE74((int)v37);
    }
    if ( *(_DWORD *)&v30[1403 * (uint16_t)v48 + 99] == -1 )
      ++v38;
    else
      v38 = *(_DWORD *)&v30[1403 * (uint16_t)v48 + 99];
    ++v48;
  }
  while ( v38 && (uint16_t)v48 <= 8u );
  ReleaseBlock_1113CC(dword_19D354, v0);
  v5 = GetRemainingBlockSpace_111499(dword_19D354);
  if ( v5 < v39 )
  {
    v6 = v39 + 72500;
    sub_13B9BD(dword_19D354, v39 + 72500);
    v7 = (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, v6);
    byte_19D36A = 1;
    dword_19D354 = (int)v7;
  }
  v8 = 11;
  v36 = LbxReloadNext_126B42((int)aTextboxLbx, 3, dword_19D354);
  v46 = 0;
  v9 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)dword_19D354, 12500);
  dword_19D36B = (int)v9;
  do
  {
    v10 = (uint16_t)v46;
    v11 = 2 * (uint16_t)v46;
    v45 = 0;
    *(_WORD *)&v31[v11 + 36] = 339;
    *(_WORD *)&v31[v11 + 68] = v8;
    if ( v32[v10 + 8] )
    {
      LOWORD(v9) = *(_WORD *)&v30[1403 * v10 + 94];
      v41 = v9;
      v12 = *(_DWORD *)&v30[1403 * v10 + 94] & 0xFF0000;
      v35 = (int16_t)v41;
      v32[v10 + 16] = BYTE2(v12);
      v13 = v35;
      v35 = (int)&v30[1403 * v10 + 80];
      v14 = LbxReloadNext_126B42(v35, v13, dword_19D354);
      v15 = (uint8_t)v32[v10 + 16];
      *(_DWORD *)&v30[4 * v10 + 11224] = v14;
      FlicSetFrame_12B753((int)v14, v15);
      DrawPictureToBitmap_12F578(dword_19D36B, *(_DWORD *)&v30[4 * v10 + 11224]);
      sub_131528((_WORD *)dword_19D36B, (int16_t *)&v40, (int16_t *)&v42, &v43, &v45);
      v16 = *(_WORD *)&v31[v11 + 68] - v42;
      *(_WORD *)&v31[v11 + 84] = 354 - (v40 + v43);
      *(_WORD *)&v31[v11 + 20] = v16;
      *(_WORD *)&v31[v11 + 36] = 339 - (v43 + 6);
    }
    SetFontStyle_120BB5(4, (int)v33);
    v17 = 1403 * (uint16_t)v46;
    if ( v30[v17] == 20 )
      v18 = 0;
    else
      v18 = MeasureTextHeightAlt_103CAF(*(_WORD *)&v31[2 * (uint16_t)v46 + 36], (int)&v30[v17]);
    if ( (int16_t)v45 > 0 && (int16_t)v18 < (int16_t)v45 )
      v18 = v45;
    v19 = v18 + 4 + v8;
    if ( !(_WORD)v46 && (int16_t)v19 < 42 )
      v19 = 42;
    v20 = (uint16_t)v46;
    *(_WORD *)&v31[2 * (uint16_t)v46 + 52] = v19;
    SetFontStyle_120BB5(2, (int)v32);
    ++v46;
    v21 = MeasureTextHeightAlt_103CAF(339, (int)&v30[1403 * v20 + 103]) + v19;
    HIWORD(v9) = HIWORD(v46);
    v8 = v21 + 8;
  }
  while ( (uint16_t)v46 < (uint16_t)v48 );
  v44 = 0;
  sub_A6166((int16_t *)&v49, &v47, (uint16_t)(v8 - 42));
  do
  {
    v22 = (uint16_t)v44;
    v23 = 1403 * (uint16_t)v44;
    if ( v30[v23] != 20 )
    {
      sub_120940(4, (int)v33);
      PrintWrappedTextAltEx_103BC4(v49 + 20, *(_WORD *)&v31[2 * v22 + 68] + v47, *(_WORD *)&v31[2 * v22 + 36], (int)&v30[v23], 0);
      sub_120940(2, (int)v32);
    }
    v24 = (uint16_t)v44;
    v25 = 2 * (uint16_t)v44;
    PrintWrappedTextAltEx_103BC4(v49 + 20, *(_WORD *)&v31[v25 + 52] + v47, 339, (int)&v30[1403 * (uint16_t)v44 + 103], 0);
    if ( v32[v24 + 8] )
    {
      FlicSetFrame_12B753(*(_DWORD *)&v30[4 * v24 + 11224], (uint8_t)v32[v24 + 16]);
      FlicDraw_12A478(*(_WORD *)&v31[v25 + 84] + v49, *(_WORD *)&v31[v25 + 20] + v47, *(_DWORD *)&v30[4 * v24 + 11224]);
    }
    ++v44;
  }
  while ( (uint16_t)v44 < (uint16_t)v48 );
  CopyOffToBack_124DEC();
  AddHiddenField_11438B(0, 0, 639, 479, asc_179D48, 41);
  sub_A644D(0, 1);
  FlicSetFrame_12B753((int)v36, 1);
  v26 = (int16_t)(word_19D35C - 27);
  v27 = sub_12B7E1((int16_t)(v49 + 158), v26, v36);
  result = sub_A63DD(v27, v26);
  word_19994C = 1;
  return result;
}
// A644D: using guessed type int sub_A644D(_DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 19D354: using guessed type int dword_19D354;
// 19D35C: using guessed type int16_t word_19D35C;
// 19D35E: using guessed type int16_t word_19D35E;
// 19D360: using guessed type int16_t word_19D360;
// 19D36A: using guessed type char byte_19D36A;
// 19D36B: using guessed type int dword_19D36B;


//----- (000A5EB2) --------------------------------------------------------
int16_t ShowTitledMessage_A5EB2(int a1, int a2)
{
  return ShowMessageBox_A5EBF(a1, a2, 0);
}


//----- (000A5EBF) --------------------------------------------------------
int16_t ShowMessageBox_A5EBF(int a1, int a2, int a3)
{
  int v3; // eax
  int16_t v4; // bx
  int v5 = 0; // eax
  int16_t v6; // dx
  int16_t v7; // bx
  int16_t v8; // bx
  int v9 = 0; // esi
  int v10 = 0; // edi
  int v11; // edx
  int v12; // eax
  int16_t result; // ax
  _BYTE v17[8]; // [esp+Ch] [ebp-44h] BYREF
  _BYTE v18[8]; // [esp+14h] [ebp-3Ch] BYREF
  int v19; // [esp+1Ch] [ebp-34h]
  _WORD *v20; // [esp+20h] [ebp-30h]
  int v21; // [esp+24h] [ebp-2Ch]
  int v22; // [esp+28h] [ebp-28h] BYREF
  int16_t v23; // [esp+2Ch] [ebp-24h] BYREF
  int v24; // [esp+30h] [ebp-20h]
  int v25; // [esp+34h] [ebp-1Ch]
  int v26; // [esp+38h] [ebp-18h]
  int v27; // [esp+3Ch] [ebp-14h] BYREF
  int v28; // [esp+40h] [ebp-10h]
  _BYTE v29[4]; // [esp+44h] [ebp-Ch] BYREF
  _BOOL1 v30; // [esp+48h] [ebp-8h]
  _BYTE v31[4]; // [esp+4Ch] [ebp-4h] BYREF

  v27 = 0;
  v22 = 0;
  v29[0] = 0;
  v30 = a1 != 0;
  v31[0] = 0;
  sub_A64AB(0, v31, v29);
  ShowTextBox_A62E0(60000);
  qmemcpy(v17, BuildColorRamp_8E5C5(5u, v31[0], v29[0]), sizeof(v17));
  qmemcpy(v18, BuildColorRamp_8E5C5(3u, v31[0], v29[0]), sizeof(v18));
  SetFontStyle_120BB5(3, (int)v17);
  v21 = Hook150_1E3DB6(339, a2);   /* 1.50 A5F53 */
  if ( sub_103D0C() >= 339 )
    v3 = 339;
  else
    v3 = sub_103D0C();
  v26 = v3;
  sub_A6166((int16_t *)&v27, &v22, (uint16_t)v21);
  v20 = LbxReloadNext_126B42((int)aTextboxLbx, 3, dword_19D354);
  if ( v30 )
  {
    sub_120940(5, (int)v17);
    v25 = v27 + 190;
    v28 = v22 + 11;
    GetStringWidth_12066F(a1);
    FitFontToWidth_8FDA1(a1, (int)v17, 5, 2, -1, 380, 3);
    v4 = GetFontStyle_8F64C();
    LOWORD(v5) = GetFontCharSpacing_8F645();
    v24 = v5;
    v19 = v4;
    qmemcpy(v17, BuildColorRamp_8E5C5(v4, v31[0], v29[0]), sizeof(v17));
    sub_120940(v19, (int)v17);
    v6 = v28;
    SetFontCharSpacing_120E8C(v24);
    PrintCentered_1210FD(v25, v6, a1);
  }
  v7 = v21;
  sub_120940(3, (int)v18);
  v8 = v7 + 43;
  LOWORD(v9) = v27 + 20;
  LOWORD(v10) = v22 + 42;
  if ( !v30 )
  {
    v9 = (int16_t)v27 + 8 + (362 - (uint16_t)v26) / 2;
    v10 = (int16_t)v22 + 12 + (v8 - (uint16_t)v21) / 2;
  }
  SaveWindowAndClipping_8FD71(&v23);
  SetWindow_128AB6(v27 + 20, v22 + 42, v27 + 359, (int16_t)(v22 + 418));
  EnableClipping_12B634();
  PrintWrappedTextAltEx_103BC4(v9, v10, v26, a2, 0);
  RestoreWindowAndClipping_8FD56(v23);
  CopyOffToBack_124DEC();
  AddHiddenField_11438B(0, 0, 639, 479, asc_179D48, 41);
  sub_A644D(a3, 1, 639, 479);
  FlicSetFrame_12B753((int)v20, 1);
  v11 = (int16_t)(word_19D35C - 27);
  v12 = sub_12B7E1((int16_t)(v27 + 158), v11, v20);
  result = sub_A63DD(v12, v11);
  word_19994C = 1;
  return result;
}
// A5EBF: could not find valid save-restore pair for ebx
// 19994C: using guessed type int16_t word_19994C;
// 19D354: using guessed type int dword_19D354;
// 19D35C: using guessed type int16_t word_19D35C;


//----- (000A6166) --------------------------------------------------------
int sub_A6166(int16_t *a1, _WORD *a2, int a3)
{
  int16_t v4; // cx
  int v5; // eax
  int v6; // edi
  _WORD *v7; // ebx
  int result; // eax
  _WORD *v9; // [esp+0h] [ebp-20h]
  _WORD *v10; // [esp+0h] [ebp-20h]
  int v11; // [esp+4h] [ebp-1Ch]
  int16_t v12; // [esp+8h] [ebp-18h] BYREF
  int v13; // [esp+Ch] [ebp-14h]
  int v14; // [esp+10h] [ebp-10h]
  int v15; // [esp+14h] [ebp-Ch]
  int v16; // [esp+18h] [ebp-8h]
  int v17; // [esp+1Ch] [ebp-4h]

  v17 = 42;
  v14 = 43;
  v13 = a3;
  v4 = a3 + 85;
  if ( currentScreen_199A08 )
  {
    *a1 = 130;
    v5 = (480 - v4) / 2;
  }
  else
  {
    *a1 = 84;
    v5 = (400 - v4) / 2 + 21;
    if ( v5 <= 5 )
      v5 = 5;
  }
  *a2 = v5;
  LOWORD(v5) = *a2;
  v16 = v5;
  v9 = (_WORD *)LbxCacheLoad_127C27((int)aTextboxLbx, 0, lbxCachePool_193174);
  RemapPicture_133C9C((int)v9, 0);
  sub_129130(
    (int16_t)(*a1 + 5),
    (int16_t)(*a2 + 5),
    (int16_t)(*a1 + 375),
    (int16_t)(*a2 + v4 - 5),
    (uint8_t)byte_1BC79E,
    (uint8_t)byte_1BC79F,
    (uint8_t)byte_1BC7A0);
  sub_12B7E1(*a1, (int16_t)v16, v9);
  v16 += v17;
  v10 = (_WORD *)LbxCacheLoad_127C27((int)aTextboxLbx, 1, lbxCachePool_193174);
  SaveWindowAndClipping_8FD71(&v12);
  v15 = v13 + v16;
  v6 = (int16_t)v16;
  v11 = (int16_t)(v13 + v16);
  SetWindow_128AB6(*a1, v16, *a1 + 380, v11);
  EnableClipping_12B634();
  sub_12B7E1(*a1, v6, v10);
  RestoreWindowAndClipping_8FD56(v12);
  v7 = (_WORD *)LbxCacheLoad_127C27((int)aTextboxLbx, 2, lbxCachePool_193174);
  sub_12B7E1(*a1, v11, v7);
  result = v14 + v15;
  word_19D35C = v14 + v15;
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 19D35C: using guessed type int16_t word_19D35C;
// 1BC79E: using guessed type char byte_1BC79E;
// 1BC79F: using guessed type char byte_1BC79F;
// 1BC7A0: using guessed type char byte_1BC7A0;


//----- (000A62E0) --------------------------------------------------------
int ShowTextBox_A62E0(int a1)
{
  _DWORD *v2; // eax
  int v3; // eax

  sub_7A795();
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  word_19D364 = helpListActive_1844D8;
  helpListActive_1844D8 = 0;
  GetAutoFunction_107AF(&dword_19D358);
  DeactivateAutoFunction_119281();
  sub_124C08();
  CallStoredFunction_107C2(&dword_19D358);
  word_19D366 = dword_1844E6;
  sub_1172FC();
  sub_11E718();
  sub_1172D4();
  SaveInputContext_10FE41((int)&unk_19D330 + 18 * (uint16_t)word_182433);
  ++word_182433;
  if ( a1 <= GetRemainingBlockSpace_111499(mainPool_192ED4) - 512 )
  {
    MarkBlock_1112EC(mainPool_192ED4, 1);
    byte_19D36A = 0;
    v2 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, a1 + 384);
  }
  else
  {
    sub_13B9BD(mainPool_192ED4, a1 + 512);
    v2 = (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, a1 + 384);
    byte_19D36A = 1;
  }
  dword_19D354 = (int)v2;
  v3 = LbxCacheLoad_127C27((int)aTextboxLbx, 0, lbxCachePool_193174);
  return RemapPicture_133C9C(v3, 0);
}
// 182433: using guessed type int16_t word_182433;
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844E6: using guessed type int dword_1844E6;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19D354: using guessed type int dword_19D354;
// 19D358: using guessed type int (*dword_19D358)(void);
// 19D364: using guessed type int16_t word_19D364;
// 19D366: using guessed type int16_t word_19D366;
// 19D36A: using guessed type char byte_19D36A;


//----- (000A63DD) --------------------------------------------------------
int16_t sub_A63DD(int a1, int a2)
{
  TogglePagesWithAudio_1077D(0, 0, 0, 0);
  --word_182433;
  RestoreInputContext_10FEC1((int)&unk_19D330);
  sub_1172FC();
  if ( byte_19D36A )
    sub_13BA86();
  else
    ReleaseBlock_1113CC(mainPool_192ED4, a2);
  SetAutoFunction_107BA((int *)&dword_19D358);
  ActivateAutoFunction_1192A9();
  sub_119441();
  sub_117174(3);
  helpListActive_1844D8 = word_19D364;
  LOWORD(dword_1844E6) = word_19D366;
  return sub_7A7CF();
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(void);
// 182433: using guessed type int16_t word_182433;
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844E6: using guessed type int dword_1844E6;
// 192ED4: using guessed type int mainPool_192ED4;
// 19D358: using guessed type int (*dword_19D358)(void);
// 19D364: using guessed type int16_t word_19D364;
// 19D366: using guessed type int16_t word_19D366;
// 19D36A: using guessed type char byte_19D36A;


//----- (000A644D) --------------------------------------------------------
int16_t sub_A644D( int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 )
  {
    sub_120486(a1);
    sub_119441();
    return sub_117174(3);
  }
  else
  {
    while ( GetMouseButtons_124075() )
    {
      MarkTime_12C2A0();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      ReleaseTime_12C2C6(1);
    }
    sub_119441();
    do
    {
      MarkTime_12C2A0();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      v4 = ReleaseTime_12C2C6(1);
      result = GetInput_1171AB(v4, a2, a3, a4);
    }
    while ( !result );
  }
  return result;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(void);


//----- (000A64AB) --------------------------------------------------------
char sub_A64AB( unsigned int a1, _BYTE *a2, _BYTE *a3)
{
  char v3; // cl
  _BOOL1 v4; // zf
  char v5; // al
  char v6; // cl
  char result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( !a1 )
    goto LABEL_4;
  if ( a1 <= 1u )
  {
    v3 = byte_182436;
  }
  else
  {
    if ( a1 != 2 )
    {
LABEL_4:
      v3 = byte_182435;
      goto LABEL_7;
    }
    v3 = byte_182437;
  }
LABEL_7:
  if ( (uint16_t)currentScreen_199A08 < 0xAu )
  {
    if ( !currentScreen_199A08 )
    {
LABEL_22:
      v5 = 0;
      goto LABEL_23;
    }
    if ( (uint16_t)currentScreen_199A08 <= 1u )
      goto LABEL_20;
    if ( currentScreen_199A08 != 9 )
      goto LABEL_22;
    v5 = 3;
  }
  else
  {
    if ( (uint16_t)currentScreen_199A08 > 0xAu )
    {
      if ( (uint16_t)currentScreen_199A08 < 0x19u )
      {
        v4 = currentScreen_199A08 == 20;
      }
      else
      {
        if ( (uint16_t)currentScreen_199A08 <= 0x19u )
        {
LABEL_20:
          v5 = 2;
          goto LABEL_23;
        }
        v4 = currentScreen_199A08 == 33;
      }
      if ( !v4 )
        goto LABEL_22;
      goto LABEL_20;
    }
    v5 = 1;
  }
LABEL_23:
  v6 = 3 * v5 + v3;
  *a2 = v6;
  result = v6 + 2;
  *a3 = v6 + 2;
  return result;
}
// 182435: using guessed type char byte_182435;
// 182436: using guessed type char byte_182436;
// 182437: using guessed type char byte_182437;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (000A6547) --------------------------------------------------------
char *GetHelpLbxName_A6547(char *a1)
{
  char *v1; // edi
  char *result; // eax
  char *v3; // kr00_4
  char *v4; // esi
  char *v5; // edi
  char *v6; // esi

  v1 = a1;
  LOBYTE(a1) = language_199CAE;
  v3 = a1;
  result = (char *)(uint8_t)language_199CAE;
  switch ( language_199CAE )
  {
    case 1:
      v4 = aGerHelpLbx;
      goto LABEL_6;
    case 2:
      v4 = aFreHelpLbx;
      goto LABEL_6;
    case 3:
      v4 = aSpaHelpLbx;
      goto LABEL_6;
    case 4:
      v4 = aItaHelpLbx;
LABEL_6:
      *(_DWORD *)v1 = *(_DWORD *)v4;
      v6 = v4 + 4;
      v5 = v1 + 4;
      *(_DWORD *)v5 = *(_DWORD *)v6;
      v6 += 4;
      v5 += 4;
      *(_DWORD *)v5 = *(_DWORD *)v6;
      v5[4] = v6[4];
      break;
    default:
      result = v3;
      strcpy(v1, "HELP.LBX");
      break;
  }
  return result;
}
// 199CAE: using guessed type char language_199CAE;


//----- (000A6A2E) --------------------------------------------------------
int sub_A6A2E(int16_t *a1, int16_t *a2, int a3, int a4, int a5)
{
  int v7; // edx
  int result; // eax
  int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // ecx
  int v13; // ebx
  int v14; // eax
  int v15; // edx
  int v16; // eax
  int v17; // [esp+4h] [ebp-10h]
  int v18; // [esp+8h] [ebp-Ch]
  int v19; // [esp+Ch] [ebp-8h]
  int v20; // [esp+10h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v7 = a3 - *a1;
  v17 = 0;
  v18 = 0;
  result = a4 - *a2;
  v19 = v7;
  v20 = result;
  if ( (int16_t)a5 >= 1 )
  {
    if ( v7 >= 0 )
      v9 = v7;
    else
      v9 = -v7;
    if ( v20 >= 0 )
      v10 = a4 - *a2;
    else
      v10 = *a2 - a4;
    if ( v9 >= v10 )
    {
      if ( v19 >= 0 )
      {
        result = v19;
        goto LABEL_16;
      }
      v11 = v19;
    }
    else
    {
      if ( v20 >= 0 )
      {
        result = a4 - *a2;
        goto LABEL_16;
      }
      v11 = a4 - *a2;
    }
    result = -v11;
LABEL_16:
    if ( result <= (int16_t)a5 )
    {
      *a1 = a3;
      *a2 = a4;
      return result;
    }
    if ( !v19 )
    {
      result = a5;
      if ( v20 <= 0 )
        *a2 -= a5;
      else
        *a2 += a5;
      return result;
    }
    if ( !v20 )
    {
      result = a5;
      if ( v19 <= 0 )
        *a1 -= a5;
      else
        *a1 += a5;
      return result;
    }
    v12 = v19 >> 1;
    v13 = v20 >> 1;
    while ( 1 )
    {
      if ( v12 >= 0 )
        v14 = v12;
      else
        v14 = -v12;
      if ( v13 >= 0 )
        v15 = v13;
      else
        v15 = -v13;
      if ( v14 >= v15 )
      {
        if ( v12 < 0 )
        {
          v16 = v12;
          goto LABEL_36;
        }
        result = v12;
      }
      else
      {
        if ( v13 < 0 )
        {
          v16 = v13;
LABEL_36:
          result = -v16;
          goto LABEL_41;
        }
        result = v13;
      }
LABEL_41:
      if ( result == (int16_t)a5 )
      {
        *a1 += v12;
        *a2 += v13;
        return result;
      }
      if ( result <= (int16_t)a5 )
      {
        v17 = v12;
        v12 += (v19 - v12) / 2;
        v18 = v13;
        v13 += (v20 - v13) / 2;
      }
      else
      {
        v19 = v12;
        v12 -= (v12 - v17) / 2;
        v20 = v13;
        v13 -= (v13 - v18) / 2;
      }
    }
  }
  return result;
}


//----- (000A6B95) --------------------------------------------------------
int16_t sub_A6B95()
{
  return word_182473;
}
// 182473: using guessed type int16_t word_182473;


//----- (000A6B9C) --------------------------------------------------------
char sub_A6B9C(
        int a1,
        int a2,
        int a3,
        int a4,
        int a5, int a6, int a7, int a8, int a9, int a10,
        int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25,
        int a26, int a27, int a28, int a29, int a30, int a31, int a32, int a33,
        _DWORD *a34)
{
  int16_t v34; // ax
  int v35 = 0; // eax
  int v36; // edi
  int16_t v37; // ax
  int v38; // eax
  unsigned int v39 = 0; // ebx
  unsigned int v40; // edx
  unsigned int v41; // eax
  unsigned int v42; // edx
  unsigned int v43; // eax
  int v44; // eax
  unsigned int v45; // eax
  int v46; // edx
  unsigned int v47; // eax
  int v48; // eax
  uint16_t v49; // ax
  int v50; // eax
  int v51 = 0; // eax
  int v52; // edx
  int v53 = 0; // ebx
  int16_t v54; // ax
  int v55; // ebx
  int v56; // ebx
  int16_t v57; // ax
  int16_t v58; // ax
  int v59; // ebx
  int v60; // ebx
  int16_t v61; // dx
  int16_t v62; // cx
  int16_t v63; // bx
  int16_t v65; // [esp-10h] [ebp-40h]
  int16_t v66; // [esp-Ch] [ebp-3Ch]
  int16_t v67; // [esp-8h] [ebp-38h]
  int16_t v68; // [esp-4h] [ebp-34h]
  int v69; // [esp+4h] [ebp-2Ch] BYREF
  int v70; // [esp+8h] [ebp-28h] BYREF
  int v71; // [esp+Ch] [ebp-24h] BYREF
  int v72; // [esp+10h] [ebp-20h] BYREF
  int v73; // [esp+14h] [ebp-1Ch]
  int v74; // [esp+18h] [ebp-18h]
  int v75; // [esp+1Ch] [ebp-14h]
  int v76; // [esp+20h] [ebp-10h]
  int v77; // [esp+24h] [ebp-Ch]
  int v78; // [esp+28h] [ebp-8h]
  int v79; // [esp+2Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  v75 = a1;
  v76 = a2;
  v78 = a3;
  v77 = a4;
  v34 = GetAngleDegrees_1384B9((int16_t)a1 - (int16_t)a3, (int16_t)a4 - (int16_t)a2);
  HIWORD(v35) = (unsigned int)((v34 / 22 + 8) / 16) >> 16;
  byte_18243F[0] = 0;
  byte_182440 = 0;
  v73 = (v34 / 22 + 8) % 16;
  LOWORD(v35) = a8 != 144;
  v74 = v35;
  v36 = sub_A7342((int16_t)v75, (int16_t)a2, (int16_t)a3, (int16_t)a4);
  if ( a33 == -1 )
  {
    v37 = a7;
    a21 = 0;
    if ( (unsigned int)a7 > 0x14 )
      v37 = 20;
    a11 = 5;
    a31 = 1;
    a7 = v37;
  }
  v38 = a33;
  LOWORD(v39) = (a33 != -1) + 2;
  if ( a34 )
  {
    a7 = *((_WORD *)a34 + 16);
    LOWORD(v38) = *((_WORD *)a34 + 18);
    a11 = v38;
  }
  if ( (unsigned int)a7 >= 0x3C )
    v40 = a7;
  else
    v40 = 60;
  v41 = (int16_t)v36;
  if ( v40 <= (int16_t)v36 )
  {
    v41 = a7;
    if ( (unsigned int)a7 < 0x3C )
      v41 = 60;
  }
  v42 = ((int16_t)v36 + v41) / (int16_t)a11;
  LOWORD(v41) = (a33 != -1) + 2;
  if ( (int16_t)v39 < v42 )
  {
    v43 = a7;
    if ( (unsigned int)a7 < 0x3C )
      v43 = 60;
    if ( v43 <= (int16_t)v36 )
    {
      v44 = a7;
      if ( (unsigned int)a7 < 0x3C )
        v44 = 60;
    }
    else
    {
      v44 = (int16_t)v36;
    }
    v41 = ((int16_t)v36 + v44) / (unsigned int)(int16_t)a11;
  }
  word_182473 = v41;
  if ( (int16_t)v41 > 6 )
    a11 *= 2;
  v45 = a7;
  if ( (unsigned int)a7 < 0x3C )
    v45 = 60;
  v46 = (int16_t)v36;
  if ( v45 <= (int16_t)v36 )
  {
    v46 = a7;
    if ( (unsigned int)a7 < 0x3C )
      v46 = 60;
  }
  if ( (int16_t)v39 < (v46 + (int16_t)v36) / (unsigned int)(int16_t)a11 )
  {
    v47 = a7;
    if ( (unsigned int)a7 < 0x3C )
      v47 = 60;
    if ( v47 <= (int16_t)v36 )
    {
      v48 = a7;
      if ( (unsigned int)a7 < 0x3C )
        v48 = 60;
    }
    else
    {
      v48 = (int16_t)v36;
    }
    v39 = ((int16_t)v36 + v48) / (unsigned int)(int16_t)a11;
  }
  LOBYTE(v49) = a26;
  word_182473 = v39;
  if ( (int16_t)a26 < (int16_t)v39 )
  {
    if ( !(_WORD)a26 && a33 != -1 )
    {
      LOBYTE(v49) = sub_A7364(v75, v76, v73, a31, 0, v74);
      return v49;
    }
    v79 = a11 * a26;
    if ( a34 && a34[7] == 2 )
      v79 = v36;
    if ( (v79 & 0x8000u) != 0 )
      v79 = 0;
    if ( (int16_t)v36 < (int16_t)v79 )
      v79 = v36;
    v71 = v75;
    v69 = v76;
    sub_A6A2E((int16_t *)&v71, (int16_t *)&v69, v78, v77, (int16_t)v79);
    if ( (_WORD)v71 == (_WORD)v78 && (_WORD)v69 == (_WORD)v77 || (int16_t)a26 >= word_182473 - 2 )
    {
      byte_18243F[(int16_t)v74] = 1;
      v71 += Random_1247A0(3u) - 1;
      v69 += Random_1247A0(3u) - 1;
    }
    else
    {
      byte_18243F[(int16_t)v74] = 0;
    }
    v71 = v75;
    v69 = v76;
    if ( !a28 || a29 || byte_182438 || a33 == -1 )
    {
      if ( a32 != 1 || a29 || byte_182438 || a33 == -1 )
      {
        byte_182438 = 1;
        LOWORD(v51) = 0;
LABEL_64:
        v52 = a7 - 1;
        if ( (int16_t)v51 <= v52 )
          v52 = (int16_t)v51;
        v79 = (int16_t)v79 - v52;
        sub_A6A2E((int16_t *)&v71, (int16_t *)&v69, v78, v77, (int16_t)v79);
        v70 = v75;
        LOWORD(v53) = a11 * a26 - a7;
        v72 = v76;
        if ( (v53 & 0x8000u) != 0 )
          LOWORD(v53) = 0;
        if ( (int16_t)v53 > (int16_t)v36 )
          LOWORD(v53) = v36;
        if ( a34 && a34[7] == 2 )
          LOWORD(v53) = 0;
        if ( a32 == 2 )
        {
          if ( a33 >= 0 )
            v54 = a33;
          else
            v54 = 0;
          v53 = (uint8_t)byte_182485[GetShipSizeClass_A9AAD(v54)] / 3 + (int16_t)v53;
        }
        if ( (_WORD)v53 )
          sub_A6A2E((int16_t *)&v70, (int16_t *)&v72, v78, v77, (int16_t)v53);
        if ( a19 && !a34 )
        {
          v55 = v70;
          v70 = v71;
          v71 = v55;
          v56 = v72;
          v72 = v69;
          v69 = v56;
        }
        if ( a34 )
        {
          if ( a32 == 2 )
          {
            v75 = v70;
            v76 = v72;
          }
          sub_AB52E(
            (int16_t)v75,
            v76,
            v78,
            v77,
            (int16_t)v70,
            (int16_t)v72,
            (int16_t)v71,
            (int16_t)v69,
            a28 == 0,
            (int16_t)a26,
            a8,
            *a34,
            a34[1],
            a34[2],
            a34[3],
            a34[4],
            a34[5],
            a34[6],
            a34[7],
            a34[8],
            a34[9],
            a34[10]);
          goto LABEL_103;
        }
        if ( (_WORD)v70 == (_WORD)v71 && (_WORD)v72 == (_WORD)v69 )
        {
LABEL_103:
          if ( a19 && !a34 )
          {
            v59 = v70;
            v70 = v71;
            v71 = v59;
            v60 = v72;
            v72 = v69;
            v69 = v60;
          }
          if ( (int16_t)a26 < 3 || (_WORD)v70 == (_WORD)v75 && (_WORD)v72 == (_WORD)v76 )
          {
            if ( a33 != -1 )
              sub_A7364(v75, v76, v73, a31, a26, v74);
            byte_182441[(int16_t)v74] = 1;
          }
          else
          {
            byte_182441[(int16_t)v74] = 0;
          }
          LOBYTE(v49) = v74;
          if ( byte_18243F[(int16_t)v74] )
          {
            LOBYTE(v49) = a33;
            if ( a33 != -1 )
            {
              v61 = (int16_t)a26 >= word_182473 - 1
                  ? 7 - (word_182473 - a26)
                  : ((int16_t)a26 - ((int16_t)v36 + 10) / (int16_t)a11 - 1) % 5;
              v49 = abs16(v61);
              if ( a29 || a28 )
              {
                if ( a30 )
                {
                  v62 = v49;
                  v63 = 0;
                }
                else
                {
                  v63 = a6;
                  v62 = v49;
                }
                LOBYTE(v49) = sub_A73B7(v78, v77, v63, v62, v74);
              }
            }
          }
          byte_18243D = a28 && (LOBYTE(v49) = sub_A96C7(v71, v69, v78, v77, a27), (_BYTE)v49);
          byte_18243E = a32 == 1 && (LOBYTE(v49) = sub_AA55B(v71, v69, v78, v77, a27), (_BYTE)v49);
          return v49;
        }
        switch ( a21 )
        {
          case 1:
            v68 = a25;
            v67 = a24;
            v66 = a23;
            v65 = a22;
LABEL_96:
            sub_13BAFB(
              v70,
              v72,
              v71,
              v69,
              a8,
              word_182475,
              a9,
              a10,
              a12,
              a13,
              a14,
              a15,
              a16,
              a17,
              a18,
              v65,
              v66,
              v67,
              v68);
            break;
          case 2:
            sub_13C22C(
              v70,
              v72,
              v71,
              v69,
              a8,
              word_182475,
              a9,
              a10,
              a12,
              a13,
              a14,
              a15,
              a16,
              a17,
              a18,
              a22,
              a23,
              (a24 + a22) / 2,
              (a23 + a25) / 2,
              a24,
              a25);
            break;
          case 0:
            v57 = a25;
            if ( a25 < a23 )
              v57 = a23;
            v68 = v57;
            v58 = a24;
            if ( a24 < a22 )
              v58 = a22;
            v67 = v58;
            v66 = 0;
            v65 = 0;
            goto LABEL_96;
        }
        if ( a20 && !byte_18243F[(int16_t)v74] )
          FlicDrawCentered_C5CFF(v71, v69, (int16_t *)dword_19D5BC);
        goto LABEL_103;
      }
      v50 = (uint8_t)byte_182485[GetShipSizeClass_A9AAD(a27)];
    }
    else
    {
      v50 = (uint8_t)byte_182477[GetShipSizeClass_A9AAD(a27)];
    }
    v51 = v50 / 3;
    goto LABEL_64;
  }
  return v49;
}
// 182438: using guessed type char byte_182438;
// 18243D: using guessed type char byte_18243D;
// 18243E: using guessed type char byte_18243E;
// 182440: using guessed type char byte_182440;
// 182473: using guessed type int16_t word_182473;
// 182475: using guessed type int16_t word_182475;
// 19D5BC: using guessed type int dword_19D5BC;


//----- (000A7342) --------------------------------------------------------
int sub_A7342(int a1, int a2, int a3, int a4)
{
  int v5; // edx
  int result; // eax

  v5 = a3 - a1;
  if ( (int16_t)(a3 - a1) < 0 )
    v5 = a1 - a3;
  result = a4 - a2;
  if ( (int16_t)(a4 - a2) < 0 )
    result = a2 - a4;
  if ( (int16_t)v5 > (int16_t)result )
    return v5;
  return result;
}


//----- (000A7364) --------------------------------------------------------
int sub_A7364( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v7; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v7 = (a6 << 6) + (a4 << 7) + 4 * a3;
  FlicSetFrame_12B753(*(int *)((char *)&dword_19D410 + v7), a5 % 3);
  return FlicDrawCentered_C5CFF(a1, a2, ((int16_t *)(intptr_t)*(int *)((char *)&dword_19D410 + v7)));
}
// 19D410: using guessed type int dword_19D410;


//----- (000A73B7) --------------------------------------------------------
int sub_A73B7( int a1, int a2, int a3, int a4, int a5)
{
  int v6; // ebx

  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v6 = (a5 << 6) + 4 * a3;
  FlicSetFrame_12B753(*(int *)((char *)&dword_19D390 + v6), a4 % (*(int16_t *)(*(int *)((char *)&dword_19D390 + v6) + 6) - 1));
  FlicSetFrame_12B753(*(int *)((char *)&dword_19D390 + v6), a4 % (*(int16_t *)(*(int *)((char *)&dword_19D390 + v6) + 6) - 1));
  return FlicDraw_12A478(a1 - 8, a2 - 8, *(int *)((char *)&dword_19D390 + v6));
}
// 19D390: using guessed type int dword_19D390;


//----- (000A742B) --------------------------------------------------------
_DWORD *sub_A742B()
{
  _DWORD *result; // eax

  result = LbxReloadNext_126B42((int)aBeamsLbx, 88, mainPool_192ED4);
  dword_19D5BC = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19D5BC: using guessed type int dword_19D5BC;


//----- (000A744A) --------------------------------------------------------
void sub_A744A()
{
  int16_t v0; // cx
  int16_t v1; // di
  int v2; // esi
  _DWORD *v3; // edx
  int v4; // eax
  int16_t i; // [esp+4h] [ebp-4h]

  v0 = 0;
  while ( 1 )
  {
    if ( v0 )
      v1 = 33;
    else
      v1 = 1;
    for ( i = 0; i < 2; ++i )
    {
      v2 = 0;
      do
      {
        v3 = LbxReloadNext_126B42((int)aBeamsLbx, v1++, mainPool_192ED4);
        v4 = (i << 6) + (v0 << 7) + 4 * (int16_t)v2++;
        *(int *)((char *)&dword_19D410 + v4) = (int)v3;
      }
      while ( (int16_t)v2 < 16 );
    }
    if ( ++v0 >= 2 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA9FC4 je epilog funkce */
  }
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19D410: using guessed type int dword_19D410;


//----- (000A74C5) --------------------------------------------------------
void sub_A74C5()
{
  int16_t v0; // di
  int16_t v1; // cx
  int v2; // esi
  _DWORD *v3; // ebx
  int v4; // eax

  v0 = 65;
  v1 = 0;
  while ( 1 )
  {
    v2 = 0;
    do
    {
      v3 = LbxReloadNext_126B42((int)aBeamsLbx, v0, mainPool_192ED4);
      v4 = 4 * (int16_t)v2++ + (v1 << 6);
      *(int *)((char *)&dword_19D390 + v4) = (int)v3;
    }
    while ( (int16_t)v2 < 16 );
    ++v1;
    ++v0;
    if ( v1 >= 2 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA9FC4 je epilog funkce */
  }
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19D390: using guessed type int dword_19D390;


