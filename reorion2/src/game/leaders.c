#include <stdarg.h>
#include "orion_common.h"

/* leaders (0x9222A - 0x9A1F0) */

//----- (0009222A) --------------------------------------------------------
char StarHasNoPlanets_9222A( int a1)
{
  char v2; // dl
  int16_t v3; // ax
  char v4; // dh
  int v5; // ebx

  v2 = 1;
  v3 = 0;
  v4 = 0;
  while ( v3 < 5 && !v4 )
  {
    v5 = stars_19306C[a1].planetIndex[v3];
    if ( v5 > -1 && planets_1930D4[v5].colony > -1 )
    {
      v2 = 0;
      v4 = 1;
    }
    ++v3;
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00092281) --------------------------------------------------------
char EnterStarName_92281( int a1, int a2, int a3, int a4)
{
  char *v5; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v5 = GetHString_7A990(0x100u);
  return sub_922C2(a1, a2, a3, a4, v5);
}


//----- (000922A2) --------------------------------------------------------
char EnterHomeStarName_922A2( int a1, int a2, int a3)
{
  char *v4; // eax

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v4 = GetHString_7A990(0x101u);
  return sub_922C2(a1, a2, a3, 0, v4);
}


//----- (000922C2) --------------------------------------------------------
char sub_922C2( int a1, int a2, int a3, int a4, char *a5)
{
  int16_t v5; // di
  int16_t v6; // si
  int16_t v7; // ax
  int16_t v8; // dx
  int v9; // ebx
  char *v10; // eax
  char *v11; // ecx
  char *v12; // edi
  char *v14; // eax
  char *v15; // eax
  char v16; // bl
  int v17; // eax
  char *v18; // [esp-10h] [ebp-38h]
  int16_t v19; // [esp-Ch] [ebp-34h]
  int16_t v20; // [esp-8h] [ebp-30h]
  char v21; // [esp-4h] [ebp-2Ch]
  char v22; // [esp-4h] [ebp-2Ch]
  char v26[20]; // [esp+Ch] [ebp-1Ch] BYREF
  _BYTE v27[8]; // [esp+20h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  SetFontStyle_120BB5(3, (int)v27);
  v5 = GetStringWidth_12066F(113 * a3 + ((uint8_t*)stars_19306C));
  v6 = GetStringWidth_12066F((int)aWwwwwww);
  // PORT (vlna 88): asm `call sub_92457 / mov edx, eax` - `v7` je navratova
  // hodnota `sub_92457` (sirka popisku hvezdy), kterou IDA zahodila a nechala
  // promennou NEINICIALIZOVANOU. `sub_92457` je v portu `void` a jeji navrat
  // (asm `loc_92582: ... jge locret_91F0D` / `mov eax, var_20 / add eax, 5`)
  // je jeste potreba rekonstruovat - do te doby 0, cimz `v8` vyjde rovnou
  // sirka jmena hvezdy (`v5`), coz je bezpecne a deterministicke.
  // VLNA 89e: navratova hodnota sub_92457 je rekonstruovana, uz se pouziva.
  v7 = sub_92457(a3);
  v8 = v7;
  if ( v7 < v5 )
    v8 = v5;
  if ( v8 > v6 )
    v8 = v6;
  if ( v8 > 205 )
    v8 = 205;
  v9 = 113 * a3;
  strcpy(v26, (char *)(v9 + ((uint8_t*)stars_19306C)));
  if ( a4 )
  {
    v21 = 1;
    v10 = (char *)(v9 + ((uint8_t*)stars_19306C));
    v20 = a2;
    v11 = a5;
    v19 = a1;
  }
  else
  {
    v21 = 0;
    v11 = a5;
    v20 = a2;
    v19 = a1;
    v10 = (char *)(v9 + ((uint8_t*)stars_19306C));
  }
  v18 = v10;
  // PORT (vlna 88): kolem `sub_91F14` byly dva bloky pracujici s
  // `GetGameFlagsTable_F4B81()` a offsetem 109455 - v asm NIC TAKOVEHO NENI
  // (`call sub_91F14 / mov dl, al` a hned strcpy). Je to artefakt IDA
  // z neprelozene oblasti orion_part_26, stejny jako `sub_169245` ve vlne 84.
  // Cetlo se pritom pres CTYRBAJTOVY slot, ktery je nulovy, takze to sahalo
  // na adresu 0x0E (zmereno: SEH v sub_922C2+0x19d).
  if ( g_orion150 )   /* 1.50 9237B..9237F: jmp loc_16920D - star 0 byte +0Eh kept in byte 1784DC around sub_91F14 */
    *(uint8_t *)(dseg + 0x4DC) = stars_19306C[0].name[14];
  v22 = sub_91F14(v18, 15, v8, v11, v19, v20, v21);
  if ( g_orion150 )
  {
    stars_19306C[0].name[14] = *(uint8_t *)(dseg + 0x4DC);
    stars_19306C[0].name[13] = 0;
  }
  v12 = (char *)(((uint8_t*)stars_19306C) + 113 * a3);
  if ( !*v12 )
    strcpy(v12, v26);
  GetStringWidth_12066F(((uint8_t*)stars_19306C) + 113 * a3);
  return v22;
}
// 19306C: using guessed type int stars_19306C;


//----- (000923BE) --------------------------------------------------------
int sub_923BE()
{
  return 177;
}


//----- (000923C4) --------------------------------------------------------
int sub_923C4()
{
  return 125;
}


//----- (000923CA) --------------------------------------------------------
int sub_923CA()
{
  return 131;
}


//----- (000923D0) --------------------------------------------------------
int sub_923D0()
{
  return 146;
}


//----- (000923D6) --------------------------------------------------------
int sub_923D6()
{
  dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_7, 73, lbxCachePool_193174);
  return (*(int16_t *)dword_193070 - 285) / 2 + (int16_t)(320 - *(int16_t *)dword_193070 / 2);
}
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;


//----- (0009241D) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x9240D */
int sub_9241D(void)
{
  int r1;
  int t2;
  int t3;

  r1 = LbxCacheLoad_127C27((int)(intptr_t)&aBuffer0Lbx_7, 73, (int)(intptr_t)lbxCachePool_193174);
  dword_193070 = r1;
  t2 = ((r1 & ~0xFFFF) | (uint16_t)(*(int *)(intptr_t)(r1 + 2)));
  t3 = ((int16_t)((240 - ((int16_t)(t2)) / 2)) + (((int16_t)(t2) - 150)) / 2);
  return t3;
}
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;


//----- (00092457) --------------------------------------------------------
/* vlna 89e: VRACI sirku popisku hvezdy (do te doby se misto ni pouzivala 0,
   viz sub_922C2). Dve chyby naraz:
   - `enter 2Ch, 0 / push eax` - ulozene EAX lezi na [ebp-30h] = var_30 = v5,
     tedy SPILLNUTY registrovy argument (cislo hvezdy), ktery IDA nechala
     neinicializovany (`variable 'v5' is possibly undefined`);
   - cely zaverecny vypocet (asm loc_9255C..loc_92582) IDA zahodila a davkova
     zmena z vlny 79 z `JUMPOUT(0x91F0D)` udelala holy `return;`. */
int sub_92457( int a1)
{
  int16_t v1; // di
  int v2; // eax
  int v3; // esi
  int16_t v4; // ax
  int16_t v5; // [esp+0h] [ebp-30h]
  int v6; // [esp+4h] [ebp-2Ch] BYREF
  int16_t v7; // [esp+8h] [ebp-28h] BYREF
  int v8; // [esp+Ch] [ebp-24h] BYREF
  int v9; // [esp+10h] [ebp-20h] BYREF
  int v10; // [esp+14h] [ebp-1Ch]
  int v11; // [esp+18h] [ebp-18h] BYREF
  int v12; // [esp+1Ch] [ebp-14h]
  int v13; // [esp+20h] [ebp-10h]
  int v14; // [esp+24h] [ebp-Ch]
  int16_t v15; // [esp+28h] [ebp-8h] BYREF
  unsigned int v16; // [esp+2Ch] [ebp-4h]

  v5 = a1;   /* wave 181: v5 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = (int16_t)a1;   /* vlna 89e: spillnute EAX */
  v1 = 999;
  v14 = -1;
  v13 = -1;
  sub_8A3E7(a1, &v11, &v15, (int16_t *)&v9);
  /* vlna 89e: asm `call GetFontHeight_122259 / inc eax / inc eax / mov [var_1C], eax`
     pouziva CELE EAX; IDA psala jen `LOWORD(v2)` a horni pulku nechala
     neinicializovanou (`variable 'v2' is possibly undefined`). */
  v2 = GetFontHeight_122259();
  v3 = 0;
  v16 = 999;
  v10 = v2 + 2;
  while ( (int16_t)v3 < numStars_19999A )
  {
    if ( (_WORD)v3 != v5 )
    {
      sub_8A3E7((int16_t)v3, &v8, &v7, (int16_t *)&v6);
      if ( (int)abs32(v7 - v15) < (int16_t)v10 )
      {
        v4 = v8 - v11;
        if ( (int16_t)(v8 - v11) >= 0 )
        {
          if ( abs16(v4) < v1 )
          {
            v14 = v3;
            v1 = abs16(v4);
          }
        }
        else if ( abs16(v4) < (int16_t)v16 )
        {
          v16 = abs16(v4);
          v13 = v3;
          v12 = v6;
        }
      }
    }
    if ( (int16_t)v13 == -1 )
    {
      v12 = 0;
      v16 = abs32((int16_t)v11 - 21);
    }
    if ( (int16_t)v14 == -1 )
    {
      v1 = abs32((int16_t)v11 - 527);
      if ( v1 < (int16_t)v9 )
        v1 = v9;
    }
    ++v3;
  }
  /* vlna 89e: asm loc_9255C..loc_92582 (vsechna porovnani jsou 16bitova):
       cmp di, [var_20] / jge .. / mov edi, [var_20]     ; v1 = max(v1, v9)
       mov eax, [var_4] / sub edi, [var_20] / sub eax, [var_14]
       cmp ax, di / jle .. / mov eax, edi                ; eax = min(eax, v1)
       cwde / movsx edx, [var_20] / add eax, eax / add eax, edx
       cmp ax, [var_20] / jge locret                     ; -> eax
       mov eax, [var_20] / add eax, 5                    ; -> v9 + 5          */
  {
    int edi_ = (int16_t)v1;
    int eax_;
    if ( (int16_t)edi_ < (int16_t)v9 )
      edi_ = v9;
    eax_ = (int)v16;
    edi_ -= v9;
    eax_ -= v12;
    if ( (int16_t)eax_ > (int16_t)edi_ )
      eax_ = edi_;
    eax_ = 2 * (int16_t)eax_ + (int16_t)v9;
    if ( (int16_t)eax_ >= (int16_t)v9 )
      return eax_;
    return v9 + 5;
  }
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000925AE) --------------------------------------------------------
_DWORD *LoadLeaderPicture_925AE(int a1, int a2, int a3, int a4, unsigned int a5)
{
  int16_t v5; // dx
  int16_t v6; // ax
  int16_t v7; // ax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v5 = leaderTable_1930DC[a2].picture;
  v6 = 0;
  if ( a5 )
  {
    if ( a5 <= 1u )
    {
      v6 = 210;
    }
    else if ( a5 == 2 )
    {
      v6 = 277;
    }
  }
  else
  {
    v6 = 21;
  }
  v7 = v5 + v6;
  if ( a4 )
    return LbxReload_126AFD((int)off_182278, v7, a3);
  else
    return LbxReloadNext_126B42((int)off_182278, v7, a3);
}
// 182278: using guessed type char *off_182278;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00092619) --------------------------------------------------------
_DWORD *sub_92619(int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v4 = leaderTable_1930DC[a2].picture + 143;
  if ( a4 )
    return LbxReload_126AFD((int)off_182278, v4, a3);
  else
    return LbxReloadNext_126B42((int)off_182278, v4, a3);
}
// 182278: using guessed type char *off_182278;
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009264E) --------------------------------------------------------
int64_t sub_9264E(
        _WORD *a1,
        _WORD *a2,
        _WORD *a3,
        _WORD *a4,
        _WORD *a5,
        int a6,
        int a7,
        uint16_t *a8,
        uint16_t *a9,
        uint16_t *a10,
        _WORD *a11,
        int16_t *a12)
{
  int16_t v13; // ax
  _WORD *v14; // esi
  int16_t v15; // ax
  _WORD *v16; // ecx
  int16_t v17; // si
  int16_t v18; // di
  int16_t v19; // cx
  uint16_t v20; // ax
  _WORD *v21; // ecx
  uint16_t v22; // ax
  int v23; // esi
  _WORD *v24; // ecx
  uint16_t v25; // ax
  _WORD *v26; // ecx
  int v29; // [esp+8h] [ebp-34h]
  int16_t v30; // [esp+Ch] [ebp-30h] BYREF
  int16_t v31; // [esp+10h] [ebp-2Ch] BYREF
  int v32; // [esp+14h] [ebp-28h]
  int v33; // [esp+18h] [ebp-24h]
  int v34; // [esp+1Ch] [ebp-20h]
  int v35; // [esp+20h] [ebp-1Ch]
  int16_t v36; // [esp+24h] [ebp-18h] BYREF
  int v37; // [esp+28h] [ebp-14h]
  int v38; // [esp+2Ch] [ebp-10h]
  char v39; // [esp+30h] [ebp-Ch]
  _BOOL1 v40; // [esp+34h] [ebp-8h]
  _BOOL1 v41; // [esp+38h] [ebp-4h]

  v34 = 612;
  v35 = 45;
  v38 = 10;
  v37 = 121;
  v40 = byte_199F1F == 0;
  v39 = sub_9427B();
  v41 = word_1999A6 > 0;
  if ( byte_19C544 && word_1999A6 > 0 )
    word_19C538 = AddHiddenField_11438B(463, 441, *(_WORD *)dword_1930FC + 463, *(_WORD *)(dword_1930FC + 2) + 441, aDph, 41);
  else
    word_19C538 = -1000;
  if ( byte_19C544 && v41 )
    word_19C53A = AddHiddenField_11438B(388, 441, *(_WORD *)dword_193110 + 388, *(_WORD *)(dword_193110 + 2) + 441, &aDph[1], 41);
  else
    word_19C53A = -1000;
  if ( v39 && byte_19C544 )
    *a1 = (uint16_t)AddButtonField_1151B0(313, 441, (int)&unk_179AEA, (_WORD *)dword_19312C, &aDph[2], 40);
  else
    *a1 = -1000;
  if ( byte_19C544 || !v39 )
    *a2 = -1000;
  else
    *a2 = (uint16_t)AddButtonField_1151B0(460, 439, (int)&unk_179AEA, (_WORD *)dword_1930E0, asc_179AEB, 40);
  v13 = AddHiddenField_11438B(156, 11, *(_WORD *)dword_193164 + 156, *(_WORD *)(dword_193164 + 2) + 11, aS_10, 41);
  v14 = (_WORD *)dword_19316C;
  *a3 = v13;
  v15 = AddHiddenField_11438B(9, 11, *v14 + 9, v14[1] + 11, &off_179AEF, 41);
  v16 = (_WORD *)dword_1930F8;
  *a4 = v15;
  v32 = 130;
  v33 = 142;
  v17 = 0;
  *a5 = (uint16_t)AddButtonField_1151B0(538, 441, (int)&unk_179AEA, v16, (_BYTE *)&off_179AEF + 2, 40);
  sub_97400();
  do
  {
    if ( v17 >= word_1999A6 )
    {
      *(_WORD *)(a6 + 2 * v17) = -1000;
      *(_WORD *)(a7 + 2 * v17) = -1000;
    }
    else
    {
      v18 = 109 * v17 + 34;
      v29 = 2 * v17;
      v19 = v32;
      *(_WORD *)(v29 + a6) = AddHiddenField_11438B(92, v18, 296, v33, &unk_179AEA, 41);
      *(_WORD *)(v29 + a7) = AddHiddenField_11438B(8, v18, 91, v19, &unk_179AEA, 41);
    }
    v32 += 109;
    ++v17;
    v33 += 109;
  }
  while ( v17 < 4 );
  *a8 = -1000;
  *a9 = -1000;
  *a12 = -1000;
  if ( v40 )
  {
    v20 = (uint16_t)AddButtonField_1151B0(613, 22, (int)&unk_179AEA, (_WORD *)dword_193160, byte_179AF3, 40);
    v21 = (_WORD *)dword_193120;
    *a8 = v20;
    v22 = (uint16_t)AddButtonField_1151B0(613, 170, (int)&unk_179AEA, v21, byte_179AF5, 40);
    LOWORD(v21) = v38;
    *a9 = v22;
    sub_75B80(a12, v34, v35, (int16_t)v21, v37);
    *(_WORD *)(dword_1975C4 + 8) = (uint8_t)byte_199EFC;
  }
  else
  {
    sub_A1C74(word_19C53E, 306, 17, 0, 0, 0, 0, &v31, 0, &v30);
  }
  v23 = dword_1975C4;
  *(_WORD *)(dword_1975C4 + 16) = *a8;
  v24 = (_WORD *)dword_193128;
  *(_WORD *)(v23 + 18) = *a9;
  v25 = (uint16_t)AddButtonField_1151B0(568, 205, (int)&unk_179AEA, v24, byte_179AF7, 40);
  v26 = (_WORD *)dword_193158;
  *a10 = v25;
  *a11 = (uint16_t)AddButtonField_1151B0(327, 205, (int)&unk_179AEA, v26, ",", 40);
  word_19C18C = AddHiddenField_11438B(0, 470, 10, 479, &unk_179AEA, 41);
  sub_755D2();
  sub_9023B(306, 235, 318, 169, 0, 0, 0, 0, 1, &v36, (int)word_190178, &word_19997A);
  return AddHiddenField_11438B(0, 0, 639, 479, &unk_179AEA, 0);
}
// 179AE4: using guessed type wchar_t aDph[3];
// 179AEF: using guessed type _UNKNOWN *off_179AEF;
// 179AF3: using guessed type _BYTE byte_179AF3[2];
// 179AF5: using guessed type _BYTE byte_179AF5[2];
// 179AF7: using guessed type _BYTE byte_179AF7[2];
// 190178: using guessed type int16_t word_190178[72];
// 1930E0: using guessed type int dword_1930E0;
// 1930F8: using guessed type int dword_1930F8;
// 1930FC: using guessed type int dword_1930FC;
// 193110: using guessed type int dword_193110;
// 193120: using guessed type int dword_193120;
// 193128: using guessed type int dword_193128;
// 19312C: using guessed type int dword_19312C;
// 193158: using guessed type int dword_193158;
// 193160: using guessed type int dword_193160;
// 193164: using guessed type int dword_193164;
// 19316C: using guessed type int dword_19316C;
// 1975C4: using guessed type int dword_1975C4;
// 19997A: using guessed type int16_t word_19997A;
// 1999A6: using guessed type int16_t word_1999A6;
// 199EFC: using guessed type char byte_199EFC;
// 199F1F: using guessed type char byte_199F1F;
// 19C18C: using guessed type int16_t word_19C18C;
// 19C538: using guessed type int16_t word_19C538;
// 19C53A: using guessed type int16_t word_19C53A;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C544: using guessed type char byte_19C544;


//----- (00092A92) --------------------------------------------------------
char sub_92A92( int a1, int a2, int a3, int a4, int a5)
{
  int v5; // esi
  int16_t v6; // di
  char v7; // al
  _BOOL1 v8; // al
  char v9; // al
  int16_t v10; // dx
  _WORD *v11; // eax
  int16_t v12; // di
  _WORD *v13; // eax
  int16_t v14; // dx
  int v18; // [esp+Ch] [ebp-1Ch]
  int16_t v19; // [esp+10h] [ebp-18h]
  int v20; // [esp+18h] [ebp-10h]
  int16_t v21; // [esp+1Ch] [ebp-Ch]
  int v22; // [esp+20h] [ebp-8h]
  _BOOL1 v23; // [esp+24h] [ebp-4h]

  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v21 = leaderTable_1930DC[a4].type;
  v19 = a1 + 190;
  v20 = a2 - 1;
  v5 = 0;
  v6 = 0;
  v22 = a2 + 15;
  do
  {
    if ( v21 )
    {
      if ( v21 != 1 )
        goto LABEL_13;
      v8 = 0;
      if ( byte_17D21D[18 * v6] == 2 )
      {
        v9 = LeaderHasSkill2_9469E(currentPlayer_19999C, a4, v6);   /* wave 182: 0x92B24 */
        if ( v9 )
          v8 = 1;
      }
    }
    else
    {
      v8 = 0;
      if ( byte_17D21D[18 * v6] == 1 )
      {
        v7 = LeaderHasSkill2_9469E(currentPlayer_19999C, a4, v6);   /* wave 182: 0x92AF2 */
        if ( v7 )
          v8 = 1;
      }
    }
    v23 = v8;
LABEL_13:
    if ( v23 )
    {
      v10 = AddHiddenField_11438B(a1, v20, v19, v22, &unk_179AEA, 41);
      v11 = (_WORD *)(a5 + 2 * (int16_t)v5);
      v20 += 17;
      v22 += 17;
      *v11 = v10;
      ++v5;
      v11[5] = v6;
    }
    ++v6;
  }
  while ( v6 < 54 );
  v12 = 0;
  v18 = a2 + 17 * v5 + 15;
  do
  {
    LOBYTE(v13) = !byte_17D21D[18 * v12] && LeaderHasSkill_9467D(currentPlayer_19999C, a4, v12);
    if ( (_BYTE)v13 )
    {
      v14 = AddHiddenField_11438B(a1, a2 + 17 * v5, a1 + 190, v18, &unk_179AEA, 41);
      v13 = (_WORD *)(a5 + 2 * (int16_t)v5);
      v18 += 17;
      *v13 = v14;
      LOWORD(v5) = v5 + 1;
      v13[5] = v12;
    }
    ++v12;
  }
  while ( v12 < 54 );
  while ( (int16_t)v5 < 5 )
  {
    v13 = (_WORD *)(a5 + 2 * (int16_t)v5);
    *v13 = -1000;
    LOWORD(v5) = v5 + 1;
    v13[5] = 0;
  }
  return (char)v13;
}
// 92B3A: v23 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1930DC: using guessed type int leaders_1930DC;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00092C25) --------------------------------------------------------
int ShowLeaderAlreadyHired_92C25( int a1, int a2, int a3)
{
  int16_t *v4; // edi
  char *v5; // esi
  char v6; // al
  int16_t *v7; // eax
  int result; // eax
  int16_t v9[100]; // [esp+0h] [ebp-190h] BYREF
  _BYTE v10[200]; // [esp+C8h] [ebp-C8h] BYREF

  v4 = v9;
  v5 = GetHString_7A990(0x122u);
  do
  {
    v6 = *v5++;
    *(_BYTE *)v4 = v6;
    v4 = (int16_t *)((char *)v4 + 1);
  }
  while ( v6 );
  v7 = FormatLeaderTitle_97588(a1, 1);
  sprintf(v10, (char *)v9, v7);
  result = ShowLeaderDialog_94B3A((int)v10, 0, a3, v9, (int16_t)v5);
  byte_199F15 = -1;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199F15: using guessed type char byte_199F15;


//----- (00092C87) --------------------------------------------------------
void sub_92C87()
{
  int16_t i; // dx
  int v1; // eax
  int16_t v2; // bx
  _BOOL1 v3; // cl
  int16_t j; // bx
  int v5; // eax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = ((uint8_t*)stars_19306C) + 113 * i;
    v2 = *(char *)(v1 + 40) - 80;
    if ( *(_BYTE *)(v1 + 40) == 8 || v2 > -1 && v2 < numPlayers_199998 )
    {
      v3 = 0;
      for ( j = 0; j < 67 && !v3; ++j )
      {
        v5 = leaders_1930DC + 59 * j;
        if ( *(_BYTE *)(v5 + 57) == 5 )
          v3 = i == *(_WORD *)(v5 + 53);
      }
    }
  }
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00092CF8) --------------------------------------------------------
int64_t ShowCannotAffordLeader_92CF8(int a1, int a2)
{
  int16_t *v3; // edi
  char *v4; // esi
  char v5; // al
  int16_t *v6; // eax
  int64_t result; // rax
  _BYTE v8[256]; // [esp+0h] [ebp-1C8h] BYREF
  int16_t v9[100]; // [esp+100h] [ebp-C8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = v9;
  v4 = GetHString_7A990(0x123u);
  do
  {
    v5 = *v4++;
    *(_BYTE *)v3 = v5;
    v3 = (int16_t *)((char *)v3 + 1);
  }
  while ( v5 );
  v6 = FormatLeaderTitle_97588(a1, 1);
  sprintf(v8, (char *)v9, (uint32_t)players_197F98[currentPlayer_19999C].bc, v6, a2);
  result = (unsigned int)ShowLeaderDialog_94B3A((int)v8, 0, a1, v9, (int16_t)v4);
  byte_199F15 = -1;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F15: using guessed type char byte_199F15;


//----- (00092D72) --------------------------------------------------------
int OfferLeaderHire_92D72( int a1)
{
  uint16_t v2; // ax
  int16_t *v3; // eax
  int64_t v4; // rax
  int v5; // [esp-8h] [ebp-11Eh]
  int v6; // [esp-4h] [ebp-11Ah]
  _BYTE v7[200]; // [esp+0h] [ebp-116h] BYREF
  char v8[200]; // [esp+C8h] [ebp-4Eh] BYREF
  int16_t v9; // [esp+190h] [ebp+7Ah] BYREF
  int16_t v10; // [esp+194h] [ebp+7Eh] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  GetLeaderCosts_93D8E(a1, &v9, &v10);
  DeactivateHelpList_1196F7();
  byte_19C543 = 1;
  if ( v10 == 1 )
    v2 = 292;
  else
    v2 = 293;
  strcpy(v8, GetHString_7A990(v2));
  v6 = v10;
  v5 = v9;
  v3 = FormatLeaderTitle_97588(a1, 1);
  v7[0] = 0;
  v4 = g_orion150 ? (int64_t)(int16_t)a1 << 32 : sprintf(v7, v8, v3, v5, v6);   /* 1.50 92DEF: nop, edx = a1, the text stays unset */
  if ( sub_C7AB8(currentPlayer_19999C, SWORD2(v4), (int)v7) )
  {
    sub_9412B(currentPlayer_19999C, a1);
    byte_19C544 = -1;
  }
  else if ( !byte_19C544 )
  {
    SetMouseList_123E6C((int)unk_18228C, 1);
    byte_199F15 = -1;
  }
  sub_9872C();
  byte_19C543 = 0;
  AssignAutoFunction_1191CA((int)DrawLeadersScreen_93550, 1);
  byte_199F11 = 1;
  return (int)(intptr_t)v7;   /* wave 184: 92E64 mov eax, ebx (ebx = lea [var_198], the sprintf buffer) */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F11: using guessed type char byte_199F11;
// 199F15: using guessed type char byte_199F15;
// 19C543: using guessed type char byte_19C543;
// 19C544: using guessed type char byte_19C544;


//----- (00092E72) --------------------------------------------------------
int16_t sub_92E72_131()
{
  int16_t v0; // bx
  int v1 = 0; // eax
  int v2; // ecx
  int16_t v3; // si
  int16_t i; // dx
  _BOOL1 v6; // [esp+0h] [ebp-10h]
  _BOOL1 v7; // [esp+Ch] [ebp-4h]

  v0 = 0;
  LOWORD(v1) = 0;
  do
  {
    v2 = 2 * (int16_t)v1;
    LOWORD(v1) = v1 + 1;
    *(_WORD *)(v2 + dword_193188) = -1;
  }
  while ( (int16_t)v1 < 67 );
  v3 = 0;
  for ( i = 0; i < 67 && !v3; ++i )
  {
    v1 = leaders_1930DC + 59 * i;
    v6 = *(_BYTE *)(v1 + 35) == 0;
    v7 = *(_BYTE *)(v1 + 35) == 1;
    if ( *(char *)(v1 + 57) >= 0 )
    {
      LOWORD(v1) = *(char *)(v1 + 58);
      if ( (_WORD)v1 == currentPlayer_19999C && (!byte_199F1F && v6 || byte_199F1F && v7) )
      {
        v1 = v0++;
        *(_WORD *)(dword_193188 + 2 * v1) = i;
        if ( v0 >= 4 )
          v3 = 1;
      }
    }
  }
  word_1999A6 = v0;
  return v1;
}
// 1930DC: using guessed type int leaders_1930DC;
// 193188: using guessed type int dword_193188;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A6: using guessed type int16_t word_1999A6;
// 199F1F: using guessed type char byte_199F1F;


//----- (00092F8A) --------------------------------------------------------
void sub_92F8A(int a1)
{
  int16_t i; // bx
  int v2; // eax
  int16_t *v3; // edx

  for ( i = 0; i < 67; ++i )
  {
    v2 = 59 * i + leaders_1930DC;
    if ( *(_BYTE *)(v2 + 35) == 1 )
    {
      v3 = (int16_t *)(2 * i + dword_1930EC);
      if ( *(_WORD *)(v2 + 53) != *v3 && !*(_BYTE *)(v2 + 57) )
        RecalcPlayerColoniesAtStar_E2AB1(*v3, currentPlayer_19999C, a1);
    }
  }
}
// 1930DC: using guessed type int leaders_1930DC;
// 1930EC: using guessed type int dword_1930EC;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00092FDA) --------------------------------------------------------
int sub_92FDA()
{
  int16_t i; // cx
  int result; // eax
  int16_t v2; // dx

  for ( i = 0; i < 67; ++i )
  {
    result = leaders_1930DC + 59 * i;
    v2 = *(char *)(result + 58);
    if ( *(_BYTE *)(result + 57) <= 1u )
    {
      result = *(char *)(result + 58);
      if ( v2 != -1 )
        result = sub_97C64(result, i, 1);
    }
  }
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009301E) --------------------------------------------------------
void sub_9301E(int16_t *a1, char *a2, int a3, int a4)
{
  int16_t v5; // si
  int v7; // ebx
  int16_t v8; // ax
  int16_t *v9; // edi
  char *v10; // esi
  char v11; // al
  int16_t *v12; // eax
  void *v13; // eax
  int v14; // eax
  int16_t v15; // dx
  int16_t *v16; // edi
  char *v17; // esi
  char v18; // al
  int16_t *v19; // eax
  _BYTE *v20; // eax
  int v21; // edx
  int v22; // ebx
  int16_t *v23; // edi
  char v24; // al
  int16_t *v25; // eax
  int16_t *v26; // edi
  char v27; // al
  int16_t *v28; // eax
  int16_t v29; // cx
  int v30; // edx
  int v31; // [esp-4h] [ebp-1F0h]
  int16_t v32[100]; // [esp+0h] [ebp-1ECh] BYREF
  _BYTE v33[200]; // [esp+C8h] [ebp-124h] BYREF
  _BYTE v34[80]; // [esp+190h] [ebp-5Ch] BYREF
  int16_t v35; // [esp+1E0h] [ebp-Ch] BYREF
  int16_t v36; // [esp+1E4h] [ebp-8h] BYREF
  _BOOL1 v37; // [esp+1E8h] [ebp-4h]

  v5 = (int16_t)a2;
  v37 = byte_199F1F == 0;
  v7 = (int16_t)a2;
  v8 = sub_96E95(a3, a4, (int16_t)a2, (int16_t)a1, &byte_199F0F, &v36, &v35);
  if ( v8 )
  {
    if ( v8 != 1 || v35 == -1 )
    {
      if ( v8 == 1 )
        LocateLeader_97D59(v36, a1, a2);
    }
    else
    {
      v29 = v36;
      v30 = (int16_t)GetLeaderSkillValue_94BB2(currentPlayer_19999C, v36, v35);
      sub_9636D(v35, v30, v29);
    }
  }
  else
  {
    if ( byte_199F15 == v36 )
    {
LABEL_29:
      byte_199F15 = -1;
      return;
    }
    if ( v36 <= -1 )
      return;
    byte_199F15 = v36;
    if ( !byte_19C544 || byte_19C544 == -1 && (uint8_t)leaderTable_1930DC[(char)v36].status == 4 )
    {
      TryHireLeader_98062(byte_199F15);
      byte_199F11 = 1;
      if ( !byte_19C544 )
        return;
      goto LABEL_29;
    }
    if ( byte_19C544 == 2 )
    {
      v9 = v32;
      v10 = GetHString_7A990(0x126u);
      do
      {
        v11 = *v10++;
        *(_BYTE *)v9 = v11;
        v9 = (int16_t *)((char *)v9 + 1);
      }
      while ( v11 );
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      v12 = FormatLeaderTitle_97588(byte_199F15, 1);
      sprintf(v33, (char *)v32, v12);
      if ( (uint16_t)Hook150_1E38B2((int)v33, 1u, v7, v32, (int16_t)v10) )   /* 1.50 09313C */
      {
        sub_98771(byte_199F15);
        byte_199F15 = -1;
LABEL_16:
        byte_199F11 = 1;
        return;
      }
      if ( g_orion150 )   /* 1.50 93145: jz 931A4 */
        goto LABEL_931A4;
      v13 = unk_18228C;
LABEL_15:
      SetMouseList_123E6C((int)v13, 1);
      goto LABEL_16;
    }
    if ( byte_19C544 == 1 )
    {
      v14 = 59 * byte_199F15 + leaders_1930DC;
      if ( !(g_orion150 && !Hook150_1E38D2(byte_199F15))   /* 1.50 09318D: sub_1E38D2 */
        && *(_BYTE *)(v14 + 57) && *(_BYTE *)(v14 + 57) != 2 )
      {
        MoveLeaderToPool_943A0(byte_199F15);
        goto LABEL_16;
      }
LABEL_931A4:
      byte_199F15 = -1;
      v13 = defaultMouseList_17CF00;
      byte_19C544 = -1;
      goto LABEL_15;
    }
    if ( v37 )
    {
      if ( word_19991A <= -1 )
        return;
      v15 = *(_WORD *)(13 * word_19991A + dword_192B24 + 11);
      if ( sub_94254(byte_199F15) )
      {
        AssignLeaderDialog_987FB(byte_199F15, v15, v5);
        v21 = 13 * word_19991A;
        byte_199F11 = 1;
        word_19991A = -1;
        *(_BYTE *)(v21 + dword_192B24 + 4) = 0;
        goto LABEL_29;
      }
      v16 = v32;
      v17 = GetHString_7A990(0x127u);
      do
      {
        v18 = *v17++;
        *(_BYTE *)v16 = v18;
        v16 = (int16_t *)((char *)v16 + 1);
      }
      while ( v18 );
      v19 = FormatLeaderTitle_97588(byte_199F15, 0);
      sprintf(v33, (char *)v32, v19);
      v20 = v33;
      goto LABEL_28;
    }
    if ( word_19C540 > -1 && HasColonyAtStar_79D1C(currentPlayer_19999C, word_19C540) )
    {
      if ( sub_94254(byte_199F15) )
      {
        v22 = 59 * byte_199F15;
        if ( *(_WORD *)(leaders_1930DC + v22 + 53) != word_19C540 )
        {
          AssignLeaderDialog_987FB(byte_199F15, word_19C540, v22);
          byte_199F11 = 1;
        }
        goto LABEL_29;
      }
      if ( (uint8_t)leaderTable_1930DC[byte_199F15].status == 4 )
      {
        v23 = v32;
        v17 = GetHString_7A990(0x127u);
        do
        {
          v24 = *v17++;
          *(_BYTE *)v23 = v24;
          v23 = (int16_t *)((char *)v23 + 1);
        }
        while ( v24 );
        v25 = FormatLeaderTitle_97588(byte_199F15, 0);
        sprintf(v34, (char *)v32, v25);
      }
      else
      {
        v26 = v32;
        v17 = GetHString_7A990(0x128u);
        do
        {
          v27 = *v17++;
          *(_BYTE *)v26 = v27;
          v26 = (int16_t *)((char *)v26 + 1);
        }
        while ( v27 );
        v31 = ((uint8_t*)stars_19306C) + 113 * word_19C540;
        v28 = FormatLeaderTitle_97588(byte_199F15, 0);
        sprintf(v34, (char *)v32, v28, v31);
      }
      v20 = v34;
LABEL_28:
      ShowLeaderDialog_94B3A((int)v20, 0, v7, v32, (int16_t)v17);
      goto LABEL_29;
    }
  }
}
// 932F1: conditional instruction was optimized away because al.1==0
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192B24: using guessed type int dword_192B24;
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 19991A: using guessed type int16_t word_19991A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F0F: using guessed type char byte_199F0F;
// 199F11: using guessed type char byte_199F11;
// 199F15: using guessed type char byte_199F15;
// 199F1F: using guessed type char byte_199F1F;
// 19C540: using guessed type int16_t word_19C540;
// 19C544: using guessed type char byte_19C544;


//----- (000933F2) --------------------------------------------------------
int sub_933F2( int a1)
{
  int v2; // esi
  int16_t v3; // cx
  int v4; // eax
  int16_t v5; // bx
  int v6; // eax
  int16_t v7; // ax
  int v8; // ebx
  int v9; // ebx
  int result; // eax
  int v11; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 59 * a1;
  v3 = *(char *)(v2 + leaders_1930DC + 58);
  sub_979A0(a1);
  v4 = v2 + leaders_1930DC;
  if ( *(_BYTE *)(v2 + leaders_1930DC + 35) == 1 )
  {
    v5 = *(_WORD *)(v4 + 53);
    if ( v5 != -1 )
    {
      if ( *(_BYTE *)(v4 + 57) == 5 )
        stars_19306C[v5].special = 0;
      if ( v3 != -1 )
      {
        v6 = 113 * v5 + ((uint8_t*)stars_19306C) + v3;
        if ( *(char *)(v6 + 66) == a1 )
          *(_BYTE *)(v6 + 66) = -1;
      }
    }
  }
  else if ( !*(_BYTE *)(v4 + 35) && v3 != -1 )
  {
    v7 = *(_WORD *)(v4 + 53);
    v8 = v7;
    if ( v7 != -1 && GetShipOwner_77FF5(v7) == v3 )
    {
      v9 = 129 * v8;
      if ( a1 == *(_WORD *)(v9 + ((uint8_t*)ships_197F9C) + 116) )
        *(_WORD *)(v9 + ((uint8_t*)ships_197F9C) + 116) = -1;
    }
  }
  result = 59 * a1;
  v11 = leaders_1930DC;
  *(_BYTE *)(leaders_1930DC + result + 55) = 0;
  *(_BYTE *)(v11 + result + 57) = -1;
  *(_WORD *)(v11 + result + 53) = -1;
  *(_BYTE *)(v11 + result + 58) = -1;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (000934CF) --------------------------------------------------------
void UpdateLeaderTimers_934CF(int a1)
{
  int16_t i; // bx
  int v2; // eax

  for ( i = 0; i < 67; ++i )
  {
    v2 = 59 * i + leaders_1930DC;
    if ( *(_BYTE *)(v2 + 57) == 4 )
    {
      if ( (char)++*(_BYTE *)(v2 + 55) >= 30 )
        Hook150_1E31F3(i);   /* 1.50 0934F2 */
    }
    else if ( *(_BYTE *)(v2 + 57) == 1
           && *(char *)(v2 + 55) > 0
           && (*(_BYTE *)(v2 + 55))-- == 1
           && *(_BYTE *)(v2 + 35) == 1 )
    {
      RecalcPlayerColoniesAtStar_E2AB1(*(_WORD *)(v2 + 53), *(char *)(v2 + 58), a1);
    }
  }
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00093550) --------------------------------------------------------
void DrawLeadersScreen_93550( int a1)
{
  int16_t i; // bx
  int16_t *v2; // eax
  int v3; // ebx
  int v4; // ebx
  char *v5; // eax
  char *v6; // eax
  char *v7; // esi
  int16_t v8; // di
  int v9; // eax
  int v10; // eax
  uint16_t v11; // ax
  char *v12; // eax
  int16_t v13; // ax
  int v14; // ebx
  int v15; // edx
  int v16; // eax
  int v17; // [esp-8h] [ebp-4Eh]
  int v18; // [esp-8h] [ebp-4Eh]
  int v19; // [esp-4h] [ebp-4Ah]
  int v20; // [esp-4h] [ebp-4Ah]
  int v21; // [esp-4h] [ebp-4Ah]
  char v22[100]; // [esp+0h] [ebp-46h] BYREF
  _BYTE v23[80]; // [esp+64h] [ebp+1Eh] BYREF
  int16_t v24; // [esp+B4h] [ebp+6Eh] BYREF
  int v25; // [esp+B8h] [ebp+72h]
  int16_t v26; // [esp+BCh] [ebp+76h] BYREF
  int v27; // [esp+C0h] [ebp+7Ah]
  _BOOL1 v28; // [esp+C4h] [ebp+7Eh]

  v28 = byte_199F1F == 0;
  if ( byte_199F11 || word_19994C || byte_19C543 )
    DrawLeadersBackground_93A1E();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  if ( v28 )
  {
    if ( byte_19C545 )
    {
      byte_19C545 = 0;
    }
    else
    {
      if ( UpdateScrollBar_A0226((int16_t *)dword_1975C4, (void (*)(_DWORD))sub_73873) )
        word_19991C = -1;
      if ( word_1999D8 > -1 )
        sub_732D6(29, (int)sub_73873, a1);
    }
  }
  else
  {
    sub_974A6(word_19C53E);
  }
  DrawGalaxyMinimap_90C4F(235, 306, a1, 318, 169, 0, 0, 0, 0, 1, 0, 0);
  sub_734F1(29);
  sub_737A2();
  if ( word_19990E > -1 )
    DrawFleetInfoPanel_957E3(word_19990E);
  if ( word_1999D8 > -1 && v28 )
    sub_72F19();
  if ( word_19991C > -1 && v28 )
    sub_964BB();
  for ( i = 0; i < word_1999A6; ++i )
  {
    v2 = (int16_t *)(2 * i + dword_193188);
    if ( *v2 > -1 )
      sub_973CC(i, *v2);
  }
  if ( byte_19C544 == 2 )
  {
    FlicSetFrame_12B753(dword_1930FC, 1);
    v3 = dword_1930FC;
  }
  else
  {
    if ( word_19C538 != -1000 )
      goto LABEL_31;
    v3 = dword_1930E8;
  }
  FlicDraw_12A478(463, 441, v3);
LABEL_31:
  if ( byte_19C544 == 1 )
  {
    FlicSetFrame_12B753(dword_193110, 1);
    v4 = dword_193110;
  }
  else
  {
    if ( word_19C53A != -1000 )
      goto LABEL_36;
    v4 = dword_193104;
  }
  FlicDraw_12A478(388, 441, v4);
LABEL_36:
  if ( !sub_9427B() )
    FlicDraw_12A478(313, 441, dword_193100);
  if ( !byte_19C544 )
  {
    FlicDraw_12A478(300, 441, dword_19310C);
    if ( byte_199F0F > -1 )
    {
      GetLeaderCosts_93D8E(byte_199F0F, &v24, &v26);
      if ( v26 )
      {
        v20 = v26;
        v17 = v24;
        v6 = GetHString_7A990(0x121u);
        sprintf(v23, v6, v17, v20);
      }
      else
      {
        v19 = v24;
        v5 = GetHString_7A990(0x129u);
        sprintf(v23, v5, v19);
      }
      FitFontToWidth_8FDA1((int)v23, (int)&unk_182284, 4, 2, 0, 132, 1);
      Print_1212B3(315, 450, (int)v23);
    }
  }
  if ( !v28 && word_19C53E != -1 )
  {
    v7 = (char *)(113 * word_19C53E + ((uint8_t*)stars_19306C));
    v25 = 466;
    v8 = v7[currentPlayer_19999C + 66];
    v9 = v7[currentPlayer_19999C + 66];
    v27 = 210;
    if ( v9 == -1 )
    {
      strcpy(v22, v7);
    }
    else
    {
      v10 = leaders_1930DC + 59 * v8;
      if ( *(char *)(v10 + 55) <= 0 )
      {
        sprintf(v22, "%s (%s)", v7, (char *)(leaders_1930DC + 59 * v8));
      }
      else
      {
        v21 = *(char *)(v10 + 55);
        v18 = leaders_1930DC + 59 * v8;
        if ( *(_BYTE *)(v10 + 55) == 1 )
          v11 = 146;
        else
          v11 = 147;
        v12 = GetHString_7A990(v11);
        sprintf(v22, v12, v7, v18, v21);
      }
    }
    FitFontToWidth_8FDA1((int)v22, (int)&unk_182284, 3, 2, 0, 203, 1);
    PrintCentered_1210FD(v25, v27, (int)v22);
  }
  if ( byte_199F09 == 99 )
  {
    if ( v28 )
    {
      FlicSetFrame_12B753(dword_193164, 1);
      v13 = 156;
      v14 = dword_193164;
    }
    else
    {
      FlicSetFrame_12B753(dword_19316C, 1);
      v13 = 10;
      v14 = dword_19316C;
    }
    FlicDraw_12A478(v13, 11, v14);
  }
  if ( byte_199F1F == 1 )
  {
    FlicSetFrame_12B753(dword_193164, 0);
    FlicDraw_12A478(160, 10, dword_193164);
    v15 = 1;
    v16 = dword_19316C;
  }
  else
  {
    FlicSetFrame_12B753(dword_193164, 1);
    FlicDraw_12A478(160, 10, dword_193164);
    v16 = dword_19316C;
    v15 = 0;
  }
  FlicSetFrame_12B753(v16, v15);
  FlicDraw_12A478(7, 10, dword_19316C);
  if ( !((uint8_t)++byte_19C546 % 25) )
  {
    byte_19C546 = 0;
    byte_19C547 = -byte_19C547;
  }
  if ( !((uint8_t)byte_19C546 % 5) )
    byte_19C548 += byte_19C547;
  mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92E66 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 1930E8: using guessed type int dword_1930E8;
// 1930FC: using guessed type int dword_1930FC;
// 193100: using guessed type int dword_193100;
// 193104: using guessed type int dword_193104;
// 19310C: using guessed type int dword_19310C;
// 193110: using guessed type int dword_193110;
// 193164: using guessed type int dword_193164;
// 19316C: using guessed type int dword_19316C;
// 193188: using guessed type int dword_193188;
// 1975C4: using guessed type int dword_1975C4;
// 19990E: using guessed type int16_t word_19990E;
// 19991C: using guessed type int16_t word_19991C;
// 19994C: using guessed type int16_t word_19994C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A6: using guessed type int16_t word_1999A6;
// 1999D8: using guessed type int16_t word_1999D8;
// 199F09: using guessed type char byte_199F09;
// 199F0F: using guessed type char byte_199F0F;
// 199F11: using guessed type char byte_199F11;
// 199F1F: using guessed type char byte_199F1F;
// 19C538: using guessed type int16_t word_19C538;
// 19C53A: using guessed type int16_t word_19C53A;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C543: using guessed type char byte_19C543;
// 19C544: using guessed type char byte_19C544;
// 19C545: using guessed type char byte_19C545;
// 19C546: using guessed type char byte_19C546;
// 19C547: using guessed type char byte_19C547;
// 19C548: using guessed type char byte_19C548;


//----- (00093A1E) --------------------------------------------------------
void DrawLeadersBackground_93A1E()
{
  int16_t i; // cx
  int16_t *v1; // ebx
  int v2; // edi
  int v3; // esi
  int v4; // eax
  int v5; // ebx
  int v6; // [esp+0h] [ebp-Ch]
  _BOOL1 v7; // [esp+8h] [ebp-4h]

  v7 = byte_199F1F == 0;
  SetPageBack_124D7A();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  Fill_128C32(0, 0, 639, 479, 0);
  for ( i = 0; i < word_1999A6; ++i )
  {
    v6 = *(int16_t *)(dword_193188 + 2 * i);
    if ( v6 > -1 )
    {
      v1 = ((int16_t *)(uintptr_t)*(uint32_t *)(6 * i + dword_19C458));
      v2 = (75 - *v1) / 2 + 12;
      v3 = (90 - v1[1]) / 2 + 37 + 109 * i;
      v4 = leaders_1930DC + 59 * v6;
      if ( *(char *)(v4 + 55) > 0 || *(_BYTE *)(v4 + 57) == 4 )
        v1 = (int16_t *)(intptr_t)*(uint32_t *)(dword_19C458 + 6 * (i + 4));
      FlicDraw_12A478(v2, v3, (int)v1);
    }
  }
  FlicDraw_12A478(0, 0, dword_193168);
  if ( v7 )
    v5 = dword_193124;
  else
    v5 = dword_193154;
  FlicDraw_12A478(300, 12, v5);
  CopyBackToOff_124E36();
  byte_199F11 = 0;
  if ( word_19994C )
    word_19994C = 0;
  SetPageOff_124D41();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 1930DC: using guessed type int leaders_1930DC;
// 193124: using guessed type int dword_193124;
// 193154: using guessed type int dword_193154;
// 193168: using guessed type int dword_193168;
// 193188: using guessed type int dword_193188;
// 19994C: using guessed type int16_t word_19994C;
// 1999A6: using guessed type int16_t word_1999A6;
// 199F11: using guessed type char byte_199F11;
// 199F1F: using guessed type char byte_199F1F;
// 19C458: using guessed type int dword_19C458;


//----- (00093B65) --------------------------------------------------------
int sub_93B65()
{
  return FlicDraw_12A478(300, 12, dword_193154);
}
// 193154: using guessed type int dword_193154;


//----- (00093B7F) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x93B77 */
int sub_93B7F(void)
{
  int r1;

  r1 = FlicDraw_12A478(300, 12, (int)(intptr_t)dword_193124);
  return r1;
}


//----- (00093BB0) --------------------------------------------------------
void sub_93BB0(int16_t *a1, int a2)
{
  int16_t v2; // ax
  int v3; // eax

  sub_1172D4();
  byte_199F05 = 2;
  sub_124C08();
  byte_199F11 = 1;
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  FadeOut_C5BB9();
  LoadPalette_1205E6(8, 0, 255);
  MarkPaletteChanged_1318D4(0, 255);
  if ( !byte_199F1F && word_1999D8 > -1 )
  {
    v2 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999D8]);
    LoadShipColorPalette_585E0(v2, 255);
  }
  SetPaletteDarkness_132C80(100);
  SetPageOff_124D41();
  DrawLeadersScreen_93550(a2);
  v3 = ClearPaletteChanged_131922(0, 255);
  TogglePagesWithAudio_1077D(v3, 255, 255, a1);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  FadeIn_C5C44();
  sub_1172FC();
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1999D8: using guessed type int16_t word_1999D8;
// 199F05: using guessed type char byte_199F05;
// 199F11: using guessed type char byte_199F11;
// 199F1F: using guessed type char byte_199F1F;


//----- (00093C69) --------------------------------------------------------
void sub_93C69( int a1)
{
  _BOOL2 v2; // cx
  int16_t i; // ax

  v2 = 0;
  for ( i = 0; i < word_19992E && !v2; ++i )
    v2 = a1 == *(_WORD *)(13 * i + dword_192B24 + 11);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92F4B je epilog funkce */
}
// 192B24: using guessed type int dword_192B24;
// 19992E: using guessed type int16_t word_19992E;


//----- (00093D0A) --------------------------------------------------------
int16_t sub_93D0A( int a1)
{
  char v1; // bl

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 0;
  switch ( players_197F98[a1].traits[0] / 2 )
  {
    case 0:
      v1 = 1;
      break;
    case 1:
      v1 = 3;
      break;
    case 2:
      v1 = 5;
      break;
    case 3:
      v1 = 7;
      break;
    default:
      return v1;
  }
  return v1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00093D4B) --------------------------------------------------------
int GetLeaderLevel_93D4B_131( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 < 60 )
    return 0;
  if ( a1 < 150 )
    return 1;
  if ( a1 < 300 )
    return 2;
  if ( a1 < 500 )
    return 3;
  if ( a1 >= 1000 && a2 )
    return 5;
  return 4;
}


//----- (00093D8E) --------------------------------------------------------
char GetLeaderCosts_93D8E( int a1, _WORD *a2, _WORD *a3)
{
  int v5; // ebx
  int16_t v6; // ax
  char result; // al

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = a1;
  v6 = GetLeaderHireCost_97A2D(currentPlayer_19999C, a1);   /* 93DAA */
  *a2 = v6;
  *a3 = GetLeaderUpkeep_94A9D(currentPlayer_19999C, v5);
  result = (leaderTable_1930DC[v5].commonSkills & dword_17D411) != 0;
  if ( (leaderTable_1930DC[v5].commonSkills & dword_17D411) != 0 || (result = LeaderHasSkill_9467D(currentPlayer_19999C, a1, 29)) != 0 )
    *a3 = 0;
  return result;
}
// 17D411: using guessed type int dword_17D411;
// 1930DC: using guessed type int leaders_1930DC;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00093DF7) --------------------------------------------------------
void sub_93DF7()
{
  int16_t i; // di
  int16_t v1; // ax
  int16_t v2; // si
  _DWORD *v3; // edx
  int v4; // eax
  int v5; // ebx
  _DWORD *v6; // edx
  int v7; // eax
  int v8; // ebx
  int v9; // [esp+0h] [ebp-8h]

  for ( i = 0; i < word_1999A6; ++i )
  {
    v9 = 2 * i;
    v1 = *(_WORD *)(v9 + dword_193188);
    v2 = v1;
    if ( v1 > -1 )
    {
      v3 = LoadLeaderPicture_925AE(currentPlayer_19999C, v1, dword_193118, i == 0, 0);
      v4 = 6 * i;
      v5 = dword_19C458;
      *(_DWORD *)(dword_19C458 + v4) = v3;
      *(_WORD *)(v5 + v4 + 4) = *(_WORD *)(v9 + dword_193188);
      v6 = sub_92619(currentPlayer_19999C, v2, dword_193118, 0);
      v7 = 6 * (i + 4);
      v8 = dword_19C458;
      *(_DWORD *)(dword_19C458 + v7) = v6;
      *(_WORD *)(v8 + v7 + 4) = *(_WORD *)(v9 + dword_193188);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 193118: using guessed type int dword_193118;
// 193188: using guessed type int dword_193188;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A6: using guessed type int16_t word_1999A6;
// 19C458: using guessed type int dword_19C458;


//----- (00093EB2) --------------------------------------------------------
void sub_93EB2(_DWORD *a1, _DWORD *a2, int a3, int a4, int a5)
{
  int v6; // ecx
  int16_t i; // bx
  int16_t v9; // [esp+10h] [ebp-10h]
  int16_t v10; // [esp+14h] [ebp-Ch]
  int16_t v12; // [esp+1Ch] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  *a1 = 0;
  v10 = 0;
  *a2 = 0;
  while ( 1 )
  {
    if ( v10 >= a4 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92C1F je epilog funkce */
    v12 = 0;
    v6 = 0;
    v9 = a3;
    if ( a5 && (int)Random_1247A0(7u) < 3 )
      v9 = 0;
    /* wave 184: 93EFF..93FC9 - bx = 0, 2, .. 52 over 18-byte records; record bx and bx+1
       are tested (IDA's `i < 27` with byte offset 9*i read the wrong records) */
    for ( i = 0; i < 54; i += 2 )
    {
      const int r0 = 18 * i, r1 = 18 * (i + 1);
      if ( v9 || byte_17D21D[r0] )
      {
        if ( v9 )
        {
          if ( (uint16_t)(uint8_t)byte_17D21D[r0] == (uint16_t)a3   /* 93F81 cmp di, word [var_8] */
            && (*a1 & *(int *)((char *)dword_17D219 + r0)) == 0
            && (*a1 & *(int *)((char *)dword_17D219 + r1)) == 0
            && Random_1247A0((int16_t)++v6) == 1 )
          {
            if ( Random_1247A0(2u) == 1 )
            {
LABEL_12:
              v12 = i;
              continue;
            }
            goto LABEL_19;
          }
        }
      }
      else if ( (*a2 & *(int *)((char *)dword_17D219 + r0)) == 0
             && (*a2 & *(int *)((char *)dword_17D219 + r1)) == 0
             && Random_1247A0((int16_t)++v6) == 1 )
      {
        if ( Random_1247A0(2u) == 1 )
          goto LABEL_12;
LABEL_19:
        v12 = i + 1;
        continue;
      }
    }
    if ( v9 )
      *a1 += *(int *)((char *)dword_17D219 + 18 * v12);
    else
      *a2 += *(int *)((char *)dword_17D219 + 18 * v12);
    ++v10;
  }
}
// 17D219: using guessed type int dword_17D219[];


//----- (0009402B) --------------------------------------------------------
void sub_9402B( int a1)
{
  int v1 = 0; // eax
  int16_t v2; // si
  int16_t v3; // di
  int16_t v4; // ax
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // [esp+0h] [ebp-60h]
  _BYTE v8[80]; // [esp+4h] [ebp-5Ch] BYREF
  int v9; // [esp+54h] [ebp-Ch]
  int v10; // [esp+58h] [ebp-8h]
  int v11; // [esp+5Ch] [ebp-4h]

  v7 = a1;   /* wave 181: v7 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  HIWORD(v1) = HIWORD(leaders_1930DC);
  v2 = 0;
  LOWORD(v1) = leaderTable_1930DC[a1].playerIndex;
  v3 = 0;
  v11 = v1;
  while ( 1 )
  {
    if ( byte_17D21D[18 * v3] )
    {
      if ( (uint8_t)byte_17D21D[18 * v3] <= 2u )
      {
        v9 = v7;
        if ( (leaderTable_1930DC[v7].specialSkills & *(int *)((char *)dword_17D219 + 18 * v3)) != 0 )
        {
          v6 = GetLeaderSkillValue_94BB2((int16_t)v11, v9, v3);
          sprintf(v8, ((char *)(intptr_t)*(int *)((char *)&off_17D226 + 18 * v3)), v6);
          v5 = GetStringWidth_12066F((int)v8);
          if ( v5 > v2 )
            goto LABEL_10;
        }
      }
    }
    else
    {
      v10 = v7;
      if ( (leaderTable_1930DC[v7].commonSkills & *(int *)((char *)dword_17D219 + 18 * v3)) != 0 )
      {
        v4 = GetLeaderSkillValue_94BB2((int16_t)v11, v10, v3);
        sprintf(v8, ((char *)(intptr_t)*(int *)((char *)&off_17D226 + 18 * v3)), v4);
        v5 = GetStringWidth_12066F((int)v8);
        if ( v5 > v2 )
LABEL_10:
          v2 = v5;
      }
    }
    if ( ++v3 >= 54 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17D219: using guessed type int dword_17D219[];
// 17D226: using guessed type char *off_17D226;
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009412B) --------------------------------------------------------
void sub_9412B(int a1, int a2)
{
  char v3; // al
  char v4; // al
  int16_t v5; // [esp+0h] [ebp-8h] BYREF
  int16_t v6; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  GetLeaderCosts_93D8E(a2, &v5, &v6);
  players_197F98[(int16_t)a1].bc -= v5;
  sub_9718F(a2, a1, 1, a1);
  if ( !leaderTable_1930DC[a2].type )
  {
    /* wave 182: 0x94184 / 0x94196 (eax = player, edx = leader) */
    if ( LeaderHasSkill2_9469E((int16_t)a1, a2, 18) || LeaderHasSkill2_9469E((int16_t)a1, a2, 19) )
      players_197F98[(int16_t)a1].galaxyCharted = 1;
  }
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000941BB) --------------------------------------------------------
_BOOL1 sub_941BB()
{
  return byte_199F1F == 0;
}
// 199F1F: using guessed type char byte_199F1F;


//----- (000941C6) --------------------------------------------------------
int DetachLeader_941C6( int a1, int a2)
{
  int v3; // eax
  int v4; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = leaders_1930DC + 59 * a1;
  v4 = *(int16_t *)(v3 + 53);
  if ( v4 > -1 )
  {
    if ( *(_BYTE *)(v3 + 35) == 1 )
    {
      if ( *(char *)(v3 + 58) > -1 && *(char *)(v3 + 58) < 8 )
        *(_BYTE *)(*(char *)(v3 + 58) + ((uint8_t*)stars_19306C) + 113 * v4 + 66) = -1;
    }
    else
    {
      ships_197F9C[v4].officer = -1;
    }
  }
  result = leaders_1930DC + 59 * a1;
  *(_BYTE *)(result + 57) = -2;
  *(_BYTE *)(result + 55) = 0;
  *(_WORD *)(result + 53) = -1;
  if ( *(_BYTE *)(result + 35) == 1 )
    return UpdatePlayerColonies_E2D72(*(char *)(result + 58), a2);
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (00094254) --------------------------------------------------------
_BOOL1 sub_94254( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return (uint8_t)leaderTable_1930DC[a1].status <= 2u;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009427B) --------------------------------------------------------
char sub_9427B()
{
  char v0; // bl
  int16_t i; // dx
  _BOOL1 v2; // cl
  int v3; // eax

  v0 = 0;
  for ( i = 0; i < 67 && !v0; ++i )
  {
    v2 = !byte_199F1F && !leaderTable_1930DC[i].type
      || byte_199F1F && leaderTable_1930DC[i].type == 1;
    v3 = leaders_1930DC + 59 * i;
    if ( *(_BYTE *)(v3 + 57) == 4 && *(char *)(v3 + 58) == currentPlayer_19999C && v2 )
      v0 = 1;
  }
  return v0;
}
// 1930DC: using guessed type int leaders_1930DC;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F1F: using guessed type char byte_199F1F;


//----- (000942FD) --------------------------------------------------------
void sub_942FD()
{
  int16_t i; // si
  int v1; // ebx
  int16_t *v2; // edi
  _DWORD *v3; // eax
  int16_t j; // si
  int v5; // edi
  _DWORD *v6; // eax
  _DWORD v7[5]; // [esp+0h] [ebp-18h] BYREF
  int v8; // [esp+14h] [ebp-4h]

  v8 = 1;
  GetSkillDescLbxName_99403(v7);
  for ( i = 0; i < 27; ++i )
  {
    v1 = mainPool_192ED4;
    v2 = (int16_t *)i;
    v3 = LbxReloadNextRecords_126C37((int)v7, 0, mainPool_192ED4, i, 1u, 38);
    dword_19C4CC[(_DWORD)v2] = (int)v3;
  }
  ServiceAudioTick_FE8BE((int)v3, 0, v1, v2);
  for ( j = 0; j < 27; ++j )
  {
    v5 = j;
    v6 = LbxReloadNextRecords_126C37((int)v7, (int16_t)v8, mainPool_192ED4, j, 1u, 255);
    dword_19C45C[v5] = (int)v6;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19C45C: using guessed type int dword_19C45C[27];
// 19C4CC: using guessed type int dword_19C4CC[27];


//----- (00094376) --------------------------------------------------------
int sub_94376()
{
  int16_t i; // dx
  int result; // eax

  for ( i = 0; i < 67; ++i )
  {
    result = leaders_1930DC + 59 * i;
    if ( *(_BYTE *)(result + 57) == 2 )
    {
      *(_BYTE *)(result + 57) = 0;
      *(_BYTE *)(result + 55) = 0;
    }
  }
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (000943A0) --------------------------------------------------------
void MoveLeaderToPool_943A0( int a1)
{
  int v2; // ebx
  int v3; // eax
  int16_t *v4; // edi
  char *v5; // esi
  char v6; // al
  int16_t *v7; // eax
  int16_t v8; // bx
  int16_t v9; // cx
  int v10; // eax
  int v11; // ebx
  int16_t v12[100]; // [esp+0h] [ebp-190h] BYREF
  _BYTE v13[200]; // [esp+C8h] [ebp-C8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  v3 = 59 * a1 + leaders_1930DC;
  if ( *(_BYTE *)(v3 + 57) == 4 )
  {
    v4 = v12;
    v5 = GetHString_7A990(0x12Bu);
    do
    {
      v6 = *v5++;
      *(_BYTE *)v4 = v6;
      v4 = (int16_t *)((char *)v4 + 1);
    }
    while ( v6 );
    v7 = FormatLeaderTitle_97588(v2, 0);
    sprintf(v13, (char *)v12, v7);
    ShowLeaderDialog_94B3A((int)v13, 3u, v2, v12, (int16_t)v5);
  }
  else
  {
    v8 = *(_WORD *)(v3 + 53);
    v9 = *(char *)(v3 + 58);
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
    if ( byte_199F1F )
    {
      if ( v8 > -1 )
        *(_BYTE *)(113 * v8 + ((uint8_t*)stars_19306C) + v9 + 66) = -1;
    }
    else if ( v8 > -1 && v8 < numShips_199994 )
    {
      ships_197F9C[v8].officer = -1;
    }
    v10 = 59 * a1;
    v11 = leaders_1930DC;
    byte_19C544 = -1;
    *(_BYTE *)(leaders_1930DC + v10 + 57) = 2;
    byte_199F15 = -1;
    *(_WORD *)(v11 + v10 + 53) = -1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 199F15: using guessed type char byte_199F15;
// 199F1F: using guessed type char byte_199F1F;
// 19C544: using guessed type char byte_19C544;


//----- (000944A3) --------------------------------------------------------
int UnassignLeader_944A3( int a1, int a2)
{
  int v3; // eax
  int16_t v4; // cx
  int16_t v5; // bx
  char v6; // al
  int v7; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 59 * a1 + leaders_1930DC;
  v4 = *(char *)(v3 + 58);
  if ( *(int16_t *)(v3 + 53) != -1 && *(_BYTE *)(v3 + 57) != 5 )
  {
    v5 = *(_WORD *)(v3 + 53);
    v6 = *(_BYTE *)(v3 + 35);
    if ( v6 )
    {
      if ( v6 == 1 )
        *(_BYTE *)(113 * v5 + ((uint8_t*)stars_19306C) + v4 + 66) = -1;
    }
    else
    {
      v7 = ((uint8_t*)ships_197F9C) + 129 * v5;
      if ( a1 == *(_WORD *)(v7 + 116) )
        *(_WORD *)(v7 + 116) = -1;
    }
  }
  result = leaders_1930DC + 59 * a1;
  *(_BYTE *)(result + 57) = 0;
  *(_BYTE *)(result + 55) = 0;
  *(_WORD *)(result + 53) = -1;
  if ( *(_BYTE *)(result + 35) == 1 )
    return UpdatePlayerColonies_E2D72(*(char *)(result + 58), a2);
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (0009453C) --------------------------------------------------------
void sub_9453C(_BYTE *a1, int16_t *a2, int a3)
{
  int16_t v4; // ax
  int v5; // edx
  int v6; // eax

  word_1999D8 = -1;
  word_1999C0 = -1;
  word_19991C = -1;
  word_19990E = -1;
  word_1999C6 = -1;
  Hook150_1E30F6();   /* 1.50 09456D */
  if ( byte_199F1F == 1 )
  {
    if ( word_19C53E == -1 && lastScreen_199F19 == 1 )
    {
      v4 = word_199838;
    }
    else
    {
      if ( word_19C53E != -1 )
      {
LABEL_8:
        sub_A3FE6(word_19C53E);
        byte_199F11 = 1;
        word_19C540 = word_19C53E;
        sub_968D1((int)a1, a2);
        goto LABEL_13;
      }
      v4 = sub_85BDD();   /* vlna 130: asm 0x945B0 `mov word_19453E, ax` */
    }
    byte_199F15 = -1;
    word_19C53E = v4;
    goto LABEL_8;
  }
  sub_772C4(0);
  if ( word_1999D8 != -1 && (uint16_t)GetShipListOwner_77FE9(fleetHeads_192248[word_1999D8]) != currentPlayer_19999C )
    word_1999D8 = -1;
  v5 = *(int16_t *)(dword_1975C4 + 12);
  sub_7563F(word_1999D8);
  sub_968D1((int)a1, a2);
  byte_199F11 = 1;
  byte_19C545 = 1;
  DrawLeadersScreen_93550(a3);
  TogglePagesWithAudio_1077D(0, v5, (int)a1, a2);
  LoadShipColorPalette_585E0(currentPlayer_19999C, v5);
  byte_199F15 = -1;
  word_1999BE = -1;
LABEL_13:
  *a1 = 1;
  byte_199F11 = 1;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975C4: using guessed type int dword_1975C4;
// 199838: using guessed type int16_t word_199838;
// 19990E: using guessed type int16_t word_19990E;
// 19991C: using guessed type int16_t word_19991C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999BE: using guessed type int16_t word_1999BE;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999C6: using guessed type int16_t word_1999C6;
// 1999D8: using guessed type int16_t word_1999D8;
// 199F11: using guessed type char byte_199F11;
// 199F15: using guessed type char byte_199F15;
// 199F19: using guessed type char lastScreen_199F19;
// 199F1F: using guessed type char byte_199F1F;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C540: using guessed type int16_t word_19C540;
// 19C545: using guessed type char byte_19C545;


//----- (0009467D) --------------------------------------------------------
_BOOL1 LeaderHasSkill_9467D(int a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return (leaderTable_1930DC[a2].commonSkills & *(int *)((char *)&dword_17D219 + 18 * a3)) != 0;
}
// 17D219: using guessed type int dword_17D219;
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009469E) --------------------------------------------------------
_BOOL1 LeaderHasSkill2_9469E(int a1, int a2, int a3)
{
  /* wave 182: 0x9469E - like LeaderHasSkill_9467D, but the second skill word at +2Ah
     (the empty JUMPOUT(0x94694) returned nothing) */
  a2 = (int16_t)a2;
  a3 = (int16_t)a3;
  return (leaderTable_1930DC[a2].specialSkills & *(int *)((char *)&dword_17D219 + 18 * a3)) != 0;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (000946B7) --------------------------------------------------------
int sub_946B7( int a1)
{
  int v1; // ecx
  int16_t i; // si
  int v3 = 0; // eax
  int v4; // eax
  int v5; // edi
  int v6; // eax
  int16_t j; // dx
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  v1 = 0;
  for ( i = 0; i < 54; ++i )
  {
    if ( !byte_17D21D[18 * i] && LeaderHasSkill_9467D(currentPlayer_19999C, a1, i) )
    {
      LOWORD(v3) = (uint8_t)byte_17D221[18 * i];
      if ( i == 2 || i == 3 )
      {
        v3 = leaderTable_1930DC[a1].type ? 1 : 3;
        if ( i == 3 )
          v3 *= 2;
      }
      v1 += v3;
    }
    v4 = leaders_1930DC + 59 * a1;
    if ( *(_BYTE *)(v4 + 35) )
    {
      if ( *(_BYTE *)(v4 + 35) == 1 )
      {
        v5 = 18 * i;
        if ( byte_17D21D[v5] == 2 )
        {
          v6 = LeaderHasSkill2_9469E(currentPlayer_19999C, (int16_t)a1, i);   /* wave 182: 0x94777 */
          if ( (_BYTE)v6 )
          {
LABEL_19:
            LOWORD(v6) = (uint8_t)byte_17D221[v5];
            v1 += v6;
            continue;
          }
        }
      }
    }
    else
    {
      v5 = 18 * i;
      if ( byte_17D21D[v5] == 1 )
      {
        v6 = LeaderHasSkill2_9469E(currentPlayer_19999C, (int16_t)a1, i);   /* wave 182: 0x94750 */
        if ( (_BYTE)v6 )
          goto LABEL_19;
      }
    }
  }
  for ( j = 0; j < 3; ++j )
  {
    v8 = leaders_1930DC + 59 * a1 + j;
    if ( *(_BYTE *)(v8 + 46) )
    {
      v9 = *(int16_t *)((char *)&word_17E07F + 13 * *(uint8_t *)(v8 + 46));
      if ( v9 <= -1 )
      {
        v1 = 1;
      }
      else
      {
        v10 = *(int *)((char *)&dword_17D916 + 23 * v9);
        if ( v10 >= 1000 )
        {
          if ( v10 >= 5000 )
            v11 = 4;
          else
            v11 = 3;
        }
        else
        {
          v11 = 1;
        }
        v1 += v11;
      }
    }
  }
  return v1;
}
// 17D916: using guessed type int dword_17D916;
// 17E07F: using guessed type int16_t word_17E07F;
// 1930DC: using guessed type int leaders_1930DC;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00094877) --------------------------------------------------------
char GetPlayerSeeAllFlag_94877( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return players_197F98[a1].galaxyCharted;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0009488F) --------------------------------------------------------
int16_t sub_9488F( int a1)
{
  int16_t v2; // di
  int16_t v3; // cx
  int v4; // eax
  int v5; // eax
  int16_t v6; // bx
  int16_t v7; // [esp+0h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 182: cmp dx, si */
  v7 = 0;
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    v4 = leaders_1930DC + 59 * v3;
    if ( *(char *)(v4 + 58) != a1 || *(_BYTE *)(v4 + 57) > 1u )
      goto LABEL_11;
    v5 = leaders_1930DC + 59 * v3;
    if ( (*(_DWORD *)(v5 + 38) & dword_17D2CD) != 0 )
    {
      v6 = 10;
    }
    else
    {
      if ( (*(_DWORD *)(v5 + 38) & dword_17D2DF) == 0 )
        goto LABEL_9;
      v6 = 11;
    }
    v7 = GetLeaderSkillValue_94BB2(a1, v3, v6);
LABEL_9:
    if ( v2 < v7 )
      v2 = v7;
LABEL_11:
    if ( ++v3 >= 67 )
      return v2;   /* wave 182: 0x94921 mov eax, edi */
  }
}
// 17D2CD: using guessed type int dword_17D2CD;
// 17D2DF: using guessed type int dword_17D2DF;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00094951) --------------------------------------------------------
int GetLeaderLevelForPlayer_94951(int a1)
{
  int16_t v1; // ax
  char v2; // dl
  int result; // eax

  if ( a1 == 66 )
  {
    v1 = *(_WORD *)(leaders_1930DC + 3930);
    v2 = 0;
  }
  else
  {
    v2 = (uint8_t)players_197F98[leaderTable_1930DC[a1].playerIndex].traits[30];
    v1 = leaderTable_1930DC[a1].experience;
  }
  LOWORD(result) = GetLeaderLevel_93D4B(v1, v2);
  if ( (int16_t)result <= 5 )
    return (int16_t)result;
  else
    return 5;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000949A7) --------------------------------------------------------
char sub_949A7( int a1, int a2)
{
  char v3; // dl
  int16_t i; // bx
  int v5; // ecx
  int v7; // eax
  int16_t v8; // dx
  int16_t v9; // dx

  v3 = 0;
  for ( i = 0; i < 67 && !v3; ++i )
  {
    v5 = 59 * i;
    if ( *(_BYTE *)(v5 + leaders_1930DC + 57) == 1 && *(int16_t *)(v5 + leaders_1930DC + 53) != -1
      || !(uint8_t)leaderTable_1930DC[i].status )
    {
      v7 = 59 * i + leaders_1930DC;
      if ( *(char *)(v7 + 58) == a1 )
      {
        if ( *(_BYTE *)(v7 + 56) )
        {
          if ( a2 )
          {
            v8 = *(_WORD *)(v7 + 53);
            if ( !*(_BYTE *)(v7 + 35) && v8 > -1 )
            {
              v9 = (uint16_t)ships_197F9C[v8].star;
              if ( v9 < 500 || v9 >= 1000 )
                v8 = DecodeShipLocation_78E07(v9);
              else
                v8 = -1;
            }
            sub_C8209(v8, i);
            leaderTable_1930DC[i].displayLevelUp = 0;
          }
          v3 = 1;
        }
      }
    }
  }
  return v3;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (00094A9D) --------------------------------------------------------
int GetLeaderUpkeep_94A9D( int a1, int a2)
{
  int16_t v3; // ax
  int v4; // edi
  _BOOL1 v5; // al

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = GetLeaderHireCost_97A2D(a1, a2);
  v4 = (v3 + 99) / 100;
  if ( (leaderTable_1930DC[a2].commonSkills & dword_17D411) != 0 || (v5 = LeaderHasSkill_9467D(a1, a2, 29)) )
    v5 = 1;
  if ( a2 == 65 || v5 )
    return 0;
  if ( (int16_t)v4 <= 1 )
    return 1;
  return (int16_t)v4;
}
// 17D411: using guessed type int dword_17D411;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00094B3A) --------------------------------------------------------
int ShowLeaderDialog_94B3A(
        int a1, unsigned int a2,
        int a3,
        int16_t *a4, int a5)
{
  int v5; // ecx
  int v6; // eax
  int v7; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v5 = -1;
  if ( !a2 )
    goto LABEL_12;
  if ( a2 <= 1u )
  {
    v6 = ConfirmDialog_77658(a1);   /* wave 182: YES/NO answer was dropped */
    v5 = v6;
  }
  else
  {
    if ( a2 < 3u )
    {
LABEL_12:
      ShowMessage_77423(a1);
      goto LABEL_13;
    }
    if ( a2 <= 3u )
    {
      sub_77433(a1);
    }
    else
    {
      if ( a2 != 5 )
        goto LABEL_12;
      if ( byte_199F09 < 0 )
        byte_199F09 = 126;
      a3 = byte_199F09;
      a2 = a1;
      sub_A5EBC(0, a1, byte_199F09);
      byte_199F09 = 0;
    }
  }
LABEL_13:
  SetPageOff_124D41();
  byte_199F11 = 1;
  DrawLeadersScreen_93550(a5);
  TogglePagesWithAudio_1077D(0, a2, a3, a4);
  return v5;
}
// 77433: using guessed type int sub_77433(_DWORD);
// A5EBC: using guessed type int sub_A5EBC(_DWORD, _DWORD, _DWORD);
// 199F09: using guessed type char byte_199F09;
// 199F11: using guessed type char byte_199F11;


//----- (00094BB2) --------------------------------------------------------
int GetLeaderSkillValue_94BB2(int a1, int a2, int a3)
{
  int v3; // eax
  int16_t v4; // ax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = leaders_1930DC + 59 * a2;
  if ( *(char *)(v3 + 58) == -1 )
  {
    v4 = GetLeaderLevel_93D4B(*(_WORD *)(v3 + 36), 0);
    if ( v4 > 5 )
      v4 = 5;
  }
  else
  {
    v4 = GetLeaderLevelForPlayer_94951(a2);
  }
  return word_17D21E[9 * a3]
       * (int16_t)(((int16_t)(v4 + 1) + (uint8_t)byte_17D220[18 * a3] - 1)
                 / (uint8_t)byte_17D220[18 * a3])
       / 10;
}
// 17D21E: using guessed type int16_t word_17D21E[];
// 1930DC: using guessed type int leaders_1930DC;


//----- (00094C1D) --------------------------------------------------------
void LeadersScreen_94C1D(int a1, int a2, int16_t *a3, int a4)
{
  int v4; // eax
  int v5; // ebx
  int16_t v6; // ax
  int16_t v7; // dx
  int v8; // eax
  int v9; // ebx
  int16_t v10; // dx
  int64_t v11; // rax
  int v12; // ebx
  uint16_t *v13; // ecx
  int v14; // eax
  int16_t v15; // dx
  int v16; // esi
  int16_t v17; // ax
  int v18; // eax
  intptr_t v19; // edx   /* vlna 154 */
  char *v20; // eax
  int v21; // edx
  int16_t *v22; // edi
  char v23; // al
  int16_t *v24; // eax
  int16_t v25; // dx
  int16_t v26; // dx
  int16_t v27; // dx
  int16_t v28; // ax
  char *v29; // eax
  void *v30; // eax
  void *v31; // eax
  int16_t v32; // dx
  int v33[25]; // [esp+0h] [ebp-20Ch] BYREF
  int64_t v34; // [esp+64h] [ebp-1A8h]
  int v35; // [esp+6Ch] [ebp-1A0h]
  int16_t v36[100]; // [esp+C8h] [ebp-144h] BYREF
  _BYTE v37[8]; // [esp+190h] [ebp-7Ch] BYREF
  _BYTE v38[8]; // [esp+198h] [ebp-74h] BYREF
  int v39; // [esp+1A0h] [ebp-6Ch] BYREF
  int v40; // [esp+1A4h] [ebp-68h] BYREF
  char *v41; // [esp+1A8h] [ebp-64h]
  int v42; // [esp+1ACh] [ebp-60h] BYREF
  int v43; // [esp+1B0h] [ebp-5Ch] BYREF
  uint16_t v44; // [esp+1B4h] [ebp-58h] BYREF
  int16_t v45; // [esp+1B8h] [ebp-54h] BYREF
  int16_t v46; // [esp+1BCh] [ebp-50h] BYREF
  int16_t v47; // [esp+1C0h] [ebp-4Ch] BYREF
  int v48; // [esp+1C4h] [ebp-48h] BYREF
  int16_t v49; // [esp+1C8h] [ebp-44h] BYREF
  int16_t v50; // [esp+1CCh] [ebp-40h] BYREF
  uint16_t v51; // [esp+1D0h] [ebp-3Ch] BYREF
  int16_t v52; // [esp+1D4h] [ebp-38h] BYREF
  int16_t v53; // [esp+1D8h] [ebp-34h] BYREF
  int16_t v54; // [esp+1DCh] [ebp-30h] BYREF
  int v55; // [esp+1E0h] [ebp-2Ch]
  uint16_t v56; // [esp+1E4h] [ebp-28h] BYREF
  int16_t v57; // [esp+1E8h] [ebp-24h] BYREF
  uint16_t v58; // [esp+1ECh] [ebp-20h] BYREF
  int16_t v59; // [esp+1F0h] [ebp-1Ch] BYREF
  int v60; // [esp+1F4h] [ebp-18h]
  int v61; // [esp+1F8h] [ebp-14h]
  int v62; // [esp+1FCh] [ebp-10h] BYREF
  int16_t v63; // [esp+200h] [ebp-Ch] BYREF
  char v64[4]; // [esp+204h] [ebp-8h] BYREF
  _BOOL1 v65; // [esp+208h] [ebp-4h]

  v64[0] = 0;
  LOWORD(a1) = mapScale_199992;
  v60 = a1;
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  ClearFields_11C2F0();
  byte_182ACE = 0;
  byte_19C548 = 2;
  byte_19C546 = 0;
  byte_19C547 = 1;
  byte_19C545 = 0;
  byte_19C543 = 0;
  word_19C53C = -1;
  byte_19C542 = 0;
  byte_19C544 = -1;
  word_19992C = 0;
  word_19992E = 0;
  byte_199EFC = 0;
  word_199912 = 0;
  word_1999D8 = -1;
  word_1999BE = -1;
  word_19992A = -1;
  selectedStar_199960 = -1;
  word_1999C0 = -1;
  word_19991C = -1;
  word_19990E = -1;
  byte_199F29 = 0;
  word_199910 = -1;
  Hook150_1E30F6();   /* 1.50 094CF9 */
  ClearPaletteChanged_131922(0, 255);
  FadeOut_C5BB9();
  if ( lastScreen_199F19 == (g_orion150 ? 4 : 1) )   /* 1.50 94D10: 4 */
  {
    byte_199F1F = g_orion150 ? 0 : 1;   /* 1.50 94D20: 0 */
    if ( word_199838 > -1 )
    {
      word_1999D8 = word_199838;
      if ( g_orion150 )   /* 1.50 094D2D: sub_1E340F */
        Hook150_1E33D1();
    }
  }
  if ( g_orion150 && lastScreen_199F19 == 1 )   /* 1.50 094D34: sub_1E3430 */
    byte_199F1F = 1;
  if ( byte_199F1F == -1 )
    byte_199F1F = 0;
  sub_968D1(a2, a3);
  BuildFleetMarkers_A0305();
  v4 = /* vlna 101: eax=132h, edx=0EBh, ebx=13Eh, ecx=0A9h (asm 0x94D63) */
  v4 = sub_77048(306, 235, 318, 169);
  if ( byte_199F1F )
  {
    word_19C53E = word_199838;
    word_19C540 = word_199838;
    if ( word_199838 == -1 )
    {
      word_19C540 = planets_1930D4[(int16_t)players_197F98[currentPlayer_19999C].homePlayerId].star;
      if ( g_orion150 )   /* 1.50 094DC8: sub_1E347B */
        word_19C53E = word_19C540;
    }
    sub_A3FE6(word_19C53E);
  }
  else if ( word_1999D8 < 0 )
  {
    LOBYTE(v4) = byte_199F1F == 0;
    sub_772BF(v4, 235, 318, 169);
  }
  byte_199F11 = 1;
  if ( word_1999D8 != -1 && (uint16_t)GetShipListOwner_77FE9(fleetHeads_192248[word_1999D8]) != currentPlayer_19999C )
    word_1999D8 = -1;
  AssignAutoFunction_1191CA((int)DrawLeadersScreen_93550, 1);
  word_1999A4 = 302;
  word_1999A8 = 19;
  byte_199F14 = 5;
  byte_199F10 = 3;
  byte_199F0E = 15;
  sub_9264E(&v53, &v57, &v59, &v58, &v63, (int)v37, (int)v38, &v56, &v44, &v51, &v50, &v52);
  v5 = dword_1975C4;
  *(_WORD *)(dword_1975C4 + 10) = 3;
  *(_WORD *)(v5 + 14) = 121;
  v6 = GetScrollThumbPos_A00F1((_WORD *)v5);
  *(_WORD *)(v5 + 6) = v6;
  byte_199F13 = 1;
  byte_199F15 = -1;
  *(_WORD *)(v5 + 2) = -1;
  byte_199F0F = -1;
  *(_BYTE *)(v5 + 24) = 2;
  word_19991A = -1;
  v7 = *(_WORD *)(v5 + 14);
  *(_BYTE *)(v5 + 26) = 1;
  word_1999C6 = -1;
  *(_WORD *)v5 = v7 - v6 / 2;
  sub_A20CD();
  v8 = 0;
  do
  {
    v9 = (int16_t)v8;
    v10 = *(_WORD *)(leaders_1930DC + 59 * (int16_t)v8++ + 53);
    *(_WORD *)(dword_1930EC + 2 * v9) = v10;
  }
  while ( (int16_t)v8 < 67 );
  LODWORD(v11) = 0;
  do
  {
    v12 = (int16_t)v11;
    HIDWORD(v11) = leaders_1930DC + 59 * (int16_t)v11;
    v13 = (uint16_t *)dword_193114;
    WORD2(v11) = *(_WORD *)(HIDWORD(v11) + 53);
    LODWORD(v11) = v11 + 1;
    *(_WORD *)(dword_193114 + 2 * v12) = WORD2(v11);
  }
  while ( (int16_t)v11 < 67 );
  byte_199F11 = 1;
  byte_199F09 = 1;
  v61 = 0;
  returnScreen_199A10 = (uint8_t)lastScreen_199F19;
  sub_93BB0(a3, a4);
  byte_199F09 = 0;
  sub_9872C();
  while ( 1 )
  {
    if ( (_WORD)v61 )
    {
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      sub_94376();
      sub_92F8A((int)a3);
      UpdatePlayerColonies_E2D72(currentPlayer_19999C, (int)a3);
      byte_199F38 = 0;
      dword_19C4C8 = 0;
      dword_1975C4 = 0;
      mapScale_199992 = v60;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
    }
    v65 = byte_199F1F == 0;
    MarkTime_12C2A0();
    v14 = Hook150_1E3103(0, SHIDWORD(v11), v12, (int)v13);   /* 1.50 094F73 */
    v15 = v14;
    v55 = v14;
    v41 = GetHoverField_114177();
    if ( v15 == v57 )
    {
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      byte_19C544 = -1;
      word_19991A = -1;
      byte_199F15 = -1;
      byte_199F11 = 1;
    }
    if ( (_WORD)v55 == v53 )
    {
      if ( byte_199F15 <= -1 )
      {
        if ( byte_19C544 )
        {
          SetMouseList_123E6C((int)unk_18228C, 1);
          byte_19C544 = 0;
          word_19991A = -1;
          byte_199F15 = -1;
        }
        else
        {
          SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
          byte_19C544 = -1;
          word_19991A = -1;
          byte_199F11 = 1;
        }
      }
      else
      {
        TryHireLeader_98062(byte_199F15);
      }
    }
    v16 = (int16_t)v41;
    a3 = (int16_t *)(int16_t)v55;
    sub_9301E((int16_t *)(int16_t)v55, (char *)(int16_t)v41, (int)v37, (int)v38);
    if ( byte_19C544 == -1 )
    {
      if ( (uint16_t)sub_749F0(v16, (int16_t)a3, &v62, &v48) || !sub_941BB() )
      {
        if ( (int16_t)v62 > -1 )
        {
          word_19990E = v62;
          selectedStar_199960 = -1;
          word_19991C = -1;
        }
      }
      else
      {
        byte_199F11 = 1;
        if ( g_orion150 && (int16_t)v48 != -1 )   /* 1.50 09506C: sub_1E3466 */
          v64[0] = 1;
        sub_968D1((int)&v62, a3);
      }
    }
    if ( byte_19C544 == -1 && v65 )
    {
      v17 = sub_97041((int16_t)v41, v55, (int16_t *)&v62, (int16_t *)&v48);
      word_19991C = v62;
      if ( (int16_t)v62 > -1 )
      {
        selectedStar_199960 = -1;
        word_19990E = -1;
        if ( g_orion150 )   /* 1.50 0950EA: sub_1E33D1 */
          Hook150_1E33D1();
      }
      if ( v17 )
      {
        if ( v17 == 1 )
        {
          v25 = *(_WORD *)(dword_192B24 + 13 * (int16_t)v48 + 11);
          DeactivateHelpList_1196F7();
          ShipInfoScreen_31F25(v25);
          sub_9872C();
          byte_199F11 = 1;
        }
      }
      else
      {
        byte_199F11 = 1;
        if ( (_WORD)v48 == word_19991A )
        {
          v18 = 13 * (int16_t)v48;
          v19 = dword_192B24;
          word_19991A = -1;
LABEL_42:
          *(_BYTE *)(v19 + v18 + 4) = 0;
          goto LABEL_57;
        }
        if ( (int16_t)v48 > -1 )
        {
          if ( sub_78182(*(_WORD *)(13 * (int16_t)v48 + dword_192B24 + 11)) )
          {
            word_19991A = v48;
            sub_77393();
            *(_BYTE *)(13 * word_19991A + dword_192B24 + 4) = 1;
            if ( byte_199F15 > -1 && byte_199F15 < 67 )
            {
              if ( sub_94254(byte_199F15) )
              {
                AssignLeaderDialog_987FB(byte_199F15, *(int16_t *)(dword_192B24 + 13 * (int16_t)v48 + 11), (int)&v62);
                v21 = 13 * word_19991A;
                byte_199F11 = 1;
                byte_199F15 = -1;
                word_19991A = -1;
                *(_BYTE *)(v21 + dword_192B24 + 4) = 0;
              }
              else
              {
                v22 = v36;
                v16 = (int)GetHString_7A990(0x12Du);
                do
                {
                  v23 = *(_BYTE *)v16++;
                  *(_BYTE *)v22 = v23;
                  v22 = (int16_t *)((char *)v22 + 1);
                }
                while ( v23 );
                a3 = v36;
                v24 = FormatLeaderTitle_97588(byte_199F15, 0);
                sprintf(v33, (char *)v36, v24);
                ShowLeaderDialog_94B3A((int)v33, 0, (int)&v62, v36, v16);
              }
              if ( word_19991A > -1 )
              {
                v18 = 13 * word_19991A;
                v19 = dword_192B24;
                goto LABEL_42;
              }
            }
          }
          else
          {
            v20 = GetHString_7A990(0x12Cu);
            ShowLeaderDialog_94B3A((int)v20, 3u, (int)&v62, a3, v16);
          }
        }
      }
    }
LABEL_57:
    if ( byte_19C544 == -1 )
    {
      v26 = sub_890EF((int16_t)v41, v55, (int16_t *)&v39, (int16_t *)&v43);
      if ( (int16_t)v39 > -1 )
      {
        word_19990E = -1;
        word_19991C = -1;
        selectedStar_199960 = v39;
      }
      if ( !v26 && !v65 && (int16_t)v43 > -1 && sub_78D71(currentPlayer_19999C, v43) )
      {
        if ( (_WORD)v43 == word_19C540 )
        {
          word_19C540 = -1;
        }
        else
        {
          byte_199F15 = -1;
          byte_199F11 = 1;
          word_19C540 = v43;
        }
        word_19C53E = v43;
      }
    }
    if ( byte_19C544 == -1 && !v65 )
    {
      v27 = sub_899AB((int16_t)v41, v55, (int)word_1992D4, &v54, &v46, (int16_t *)&v42, &v45, (int16_t *)&v40);
      word_1999DC = v42;
      if ( (int16_t)v40 > -1 )
        word_1999C0 = v40;
      if ( !v27 && v46 > -1 )
      {
        v28 = (uint16_t)planets_1930D4[GetStarPlanet_79C54(word_19C53E, v46)].colony;
        if ( v28 > -1 && v28 < numColonies_199996 && byte_19C19D == 39 )
        {
          v29 = GetHString_7A990(0x12Eu);
          ShowLeaderDialog_94B3A((int)v29, 0, (int)word_1992D4, a3, v16);
        }
      }
    }
    if ( byte_19C544 == -1 && (_WORD)v55 == v51 )
    {
      if ( byte_199F1F )
      {
        sub_8302C(&word_19C53E, currentPlayer_19999C, 0);
        word_19C540 = word_19C53E;
      }
      else
      {
        sub_82DFF(&word_1999D8, &v47, 0);
        v64[0] = 1;
        word_19991C = -1;
      }
    }
    if ( byte_19C544 == -1 && (_WORD)v55 == v50 )
    {
      if ( byte_199F1F )
      {
        sub_8302C(&word_19C53E, currentPlayer_19999C, 1);
        word_19C540 = word_19C53E;
      }
      else
      {
        sub_82DFF(&word_1999D8, &v49, 1);
        v64[0] = 1;
        word_19991C = -1;
      }
    }
    if ( (_WORD)v55 == word_19C538 )
    {
      if ( byte_19C544 == 2 )
      {
        v30 = defaultMouseList_17CF00;
        byte_19C544 = -1;
      }
      else
      {
        v30 = unk_18228C;
        byte_19C544 = 2;
      }
      SetMouseList_123E6C((int)v30, 1);
    }
    if ( (_WORD)v55 == word_19C53A )
    {
      if ( byte_19C544 == 1 )
      {
        v31 = defaultMouseList_17CF00;
        byte_19C544 = -1;
LABEL_99:
        SetMouseList_123E6C((int)v31, 1);
        goto LABEL_100;
      }
      if ( g_orion150 || byte_199F15 <= -1 )   /* 1.50 95518: jmp */
      {
        v31 = unk_18228C;
        byte_19C544 = 1;
        goto LABEL_99;
      }
      MoveLeaderToPool_943A0(byte_199F15);
    }
LABEL_100:
    if ( byte_19C544 == -1 && (_WORD)v55 == v44 )
    {
      ScrollBarUp_A015D((int16_t *)dword_1975C4);
    }
    else if ( byte_19C544 == -1 && (_WORD)v55 == v56 )
    {
      ScrollBarDown_A01C6((int16_t *)dword_1975C4);
    }
    if ( byte_19C544 == -1 && ((_WORD)v55 == v58 || (_WORD)v55 == v59) )
    {
      v32 = byte_199F1F;
      byte_199F1F = (_WORD)v55 == v58;
      if ( ((_WORD)v55 == v58) != v32 )
      {
        sub_9453C(v64, a3, v16);
        v42 = -1;
      }
    }
    if ( (_WORD)v55 == v63 )
    {
      v61 = 1;
      currentScreen_199A08 = returnScreen_199A10;
    }
    ClearFields_11C2F0();
    v13 = &v58;
    v12 = (int)&v59;
    v11 = sub_9264E(&v53, &v57, &v59, &v58, &v63, (int)v37, (int)v38, &v56, &v44, &v51, &v50, &v52);
    if ( v64[0] )
    {
      v64[0] = 0;
      sub_9872C();
      if ( !byte_199F1F )
      {
        v12 = dword_1975C4;
        *(_WORD *)(dword_1975C4 + 10) = 3;
        *(_WORD *)(v12 + 14) = 121;
        LOWORD(v11) = GetScrollThumbPos_A00F1((_WORD *)v12);
        *(_WORD *)(v12 + 6) = v11;
        *(_WORD *)(v12 + 2) = -1;
        *(_BYTE *)(v12 + 24) = 2;
        HIDWORD(v11) = *(int16_t *)(v12 + 14);
        *(_BYTE *)(v12 + 26) = 1;
        HIDWORD(v11) -= (int16_t)v11 / 2;
        *(_WORD *)v12 = WORD2(v11);
      }
    }
    if ( !(_WORD)v61 )
    {
      SetPageOff_124D41();
      DrawLeadersScreen_93550(v16);
      TogglePagesWithAudio_1077D(v11, SHIDWORD(v11), v12, a3);
    }
    ReleaseTime_12C2C6(1);
  }
}
// 772BF: using guessed type int sub_772BF(_DWORD, _DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACE: using guessed type char byte_182ACE;
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B24: using guessed type int dword_192B24;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 1930EC: using guessed type int dword_1930EC;
// 193114: using guessed type int dword_193114;
// 1975C4: using guessed type int dword_1975C4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1992D4: using guessed type int16_t word_1992D4[10];
// 199838: using guessed type int16_t word_199838;
// 19990E: using guessed type int16_t word_19990E;
// 199910: using guessed type int16_t word_199910;
// 199912: using guessed type int16_t word_199912;
// 19991A: using guessed type int16_t word_19991A;
// 19991C: using guessed type int16_t word_19991C;
// 19992A: using guessed type int16_t word_19992A;
// 19992C: using guessed type int16_t word_19992C;
// 19992E: using guessed type int16_t word_19992E;
// 199960: using guessed type int16_t selectedStar_199960;
// 199992: using guessed type int16_t mapScale_199992;
// 199996: using guessed type int16_t numColonies_199996;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A4: using guessed type int16_t word_1999A4;
// 1999A8: using guessed type int16_t word_1999A8;
// 1999BE: using guessed type int16_t word_1999BE;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999C6: using guessed type int16_t word_1999C6;
// 1999D8: using guessed type int16_t word_1999D8;
// 1999DC: using guessed type int16_t word_1999DC;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199EFC: using guessed type char byte_199EFC;
// 199F09: using guessed type char byte_199F09;
// 199F0E: using guessed type char byte_199F0E;
// 199F0F: using guessed type char byte_199F0F;
// 199F10: using guessed type char byte_199F10;
// 199F11: using guessed type char byte_199F11;
// 199F13: using guessed type char byte_199F13;
// 199F14: using guessed type char byte_199F14;
// 199F15: using guessed type char byte_199F15;
// 199F19: using guessed type char lastScreen_199F19;
// 199F1F: using guessed type char byte_199F1F;
// 199F29: using guessed type char byte_199F29;
// 199F38: using guessed type char byte_199F38;
// 19C19D: using guessed type char byte_19C19D;
// 19C4C8: using guessed type int dword_19C4C8;
// 19C538: using guessed type int16_t word_19C538;
// 19C53A: using guessed type int16_t word_19C53A;
// 19C53C: using guessed type int16_t word_19C53C;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C540: using guessed type int16_t word_19C540;
// 19C542: using guessed type char byte_19C542;
// 19C543: using guessed type char byte_19C543;
// 19C544: using guessed type char byte_19C544;
// 19C545: using guessed type char byte_19C545;
// 19C546: using guessed type char byte_19C546;
// 19C547: using guessed type char byte_19C547;
// 19C548: using guessed type char byte_19C548;


//----- (000956E2) --------------------------------------------------------
int DrawLeaderEta_956E2( int a1, int a2, int a3, int a4)
{
  int16_t v5; // di
  int v6 = 0; // eax
  char *v7; // eax
  int64_t v8; // rax
  int16_t v9; // di
  int v10; // ecx
  int v11; // edi
  _BYTE v13[20]; // [esp+0h] [ebp-20h] BYREF
  int v14; // [esp+14h] [ebp-Ch]
  int v15; // [esp+18h] [ebp-8h]
  int v16; // [esp+1Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = (int8_t)leaderTable_1930DC[a1].eta;
  sub_120DB3(2, (int)&unk_18227C);
  SetFontEffectColors_120DED(0, 0);
  LOWORD(v6) = GetFontHeight_122259();
  v15 = v6;
  v7 = GetHString_7A990(0x12Fu);
  v8 = sprintf(v13, v7, v5);
  v9 = GetStringWidth_12066F((int)v13);
  v16 = a3 + 45 - (int16_t)v15 / 2;   /* 95724: edx survives sprintf_ */
  v10 = a4 / 2 + a2 - v9 / 2;
  Print_1212B3(v10, (int16_t)v16, (int)v13);
  v11 = (int16_t)(v9 + v10);
  DrawLine_134D2D((int16_t)v10, (int16_t)(v16 - 4), v11, (int16_t)(v16 - 4), 129);
  DrawLine_134D2D((int16_t)v10, (int16_t)(v16 - 3), v11, (int16_t)(v16 - 3), 75);
  v14 = v15 + v16;
  DrawLine_134D2D((int16_t)v10, (int16_t)(v15 + v16), v11, (int16_t)(v15 + v16), 75);
  return DrawLine_134D2D((int16_t)v10, (int16_t)(v14 + 1), v11, (int16_t)(v14 + 1), 129);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1930DC: using guessed type int leaders_1930DC;


//----- (000957E3) --------------------------------------------------------
void DrawFleetInfoPanel_957E3( int a1)
{
  int16_t v1; // bx
  int v2; // edx
  int v3; // eax
  int16_t v4; // cx
  int16_t v5; // si
  int16_t v6; // ax
  int16_t v7; // ax
  int v8; // edx
  int v9; // eax
  char v10; // bl
  char *v11; // eax
  uint16_t v12; // ax
  char *v13; // eax
  char *v14; // edi
  uint16_t v15; // ax
  char *v16; // eax
  char *v17; // edi
  uint16_t v18; // ax
  char *v19; // eax
  char *v20; // edi
  int16_t i; // bx
  char *v22; // eax
  char *v23; // edi
  unsigned int v24; // kr04_4
  int16_t v25; // ax
  int v26; // [esp-4h] [ebp-20Eh] BYREF
  char v27[500]; // [esp+0h] [ebp-20Ah] BYREF
  char v28[40]; // [esp+1F4h] [ebp-16h] BYREF
  char v29[40]; // [esp+21Ch] [ebp+12h] BYREF
  _WORD v30[6]; // [esp+244h] [ebp+3Ah] BYREF
  _BYTE v31[8]; // [esp+250h] [ebp+46h] BYREF
  char v32[8]; // [esp+258h] [ebp+4Eh] BYREF
  int16_t v33; // [esp+260h] [ebp+56h] BYREF
  int v34; // [esp+264h] [ebp+5Ah]
  int v35; // [esp+268h] [ebp+5Eh]
  int16_t v36; // [esp+26Ch] [ebp+62h] BYREF
  int16_t v37; // [esp+270h] [ebp+66h] BYREF
  int16_t v38; // [esp+274h] [ebp+6Ah] BYREF
  int v39; // [esp+278h] [ebp+6Eh]
  int v40; // [esp+27Ch] [ebp+72h]
  int v41; // [esp+280h] [ebp+76h]
  int v42; // [esp+284h] [ebp+7Ah]
  int v43; // [esp+288h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = word_1906C2[6 * a1];
  v2 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
  v3 = v2 + ((uint8_t*)ships_197F9C);
  v40 = 1;
  v4 = *(_WORD *)(v2 + ((uint8_t*)ships_197F9C) + 103);
  LOWORD(v2) = *(_WORD *)(v2 + ((uint8_t*)ships_197F9C) + 105);
  v5 = *(char *)(v3 + 99);
  v35 = v2;
  v34 = 1;
  SetFontEffectColors_120DED(0, 0);
  if ( currentScreen_199A08 == 29 )
  {
    v43 = 364;
    v41 = 412;
    v42 = 203;
  }
  else
  {
    v43 = 67;
    v41 = 248;
    v42 = 199;
  }
  v39 = 21;
  v29[0] = 0;
  if ( v1 < 5000 )
  {
    if ( v5 <= 8 )
      goto LABEL_8;
  }
  else
  {
    v1 -= 4991;
  }
  v6 = GetShipListOwner_77FE9(v1);
  GetPlayerName_784A0(v6, v29);
LABEL_8:
  if ( v29[0] )
  {
    StrUpper_132F5C((int)v29);
    strcpy(v28, v29);
    v26 = (int)v32;
    qmemcpy(v32, BuildColorRamp_8E5C5(4u, 76, 79), sizeof(v32));
    SetFontStyleOutline_120D79(4, (int)v32);
    PrintCentered_1210FD(v43 + 102, v41 + 5, (int)v28);
  }
  else
  {
    sub_A432F(v4, g_orion150 ? v1 : v35, v5, &v38, &v37, &v33, &v36, (int)v30);   /* 1.50 9592D: mov edx, ebx */
    if ( v5 >= 8 )
      v7 = 73;
    else
      v7 = (uint8_t)byte_10010[players_197F98[v5].color];
    CopyColorRamp_8F6F8(v40, v7, v7 + 5, v32);
    v8 = 1;
    do
    {
      v9 = (int16_t)v8;
      v10 = v32[(int16_t)v8++];
      v32[v9] += 2;
      v31[v9] = v10 + 4;
    }
    while ( (int16_t)v8 < 8 );
    SetFontColors3_120F07((int)v31);
    SetFontStyleOutline_120D79(v40, (int)v32);
    SetFontCharSpacing_120E8C(v34);
    GetPlayerName_784A0(v5, v29);
    v11 = GetHString_7A990(0x131u);
    sprintf(v27, v11, v29);
    StrUpper_132F5C((int)v27);
    if ( v33 > 0 )
    {
      if ( v33 == 1 )
      {
        v26 = 1;
        v12 = 258;
      }
      else
      {
        v26 = v33;
        v12 = 259;
      }
      v13 = GetHString_7A990(v12);
      sprintf(v29, v13, v26);
      v26 = (int)v27;
      v14 = (char *)v27 - 1;   /* vlna 124: cil je sousedni buffer v27, ne &v26 */
      do
        ++v14;
      while ( *v14 );
      strcpy(v14, v29);
    }
    if ( v36 > 0 )
    {
      if ( v36 == 1 )
      {
        v26 = 1;
        v15 = 260;
      }
      else
      {
        v26 = v36;
        v15 = 261;
      }
      v16 = GetHString_7A990(v15);
      sprintf(v29, v16, v26);
      v26 = (int)v27;
      v17 = (char *)v27 - 1;   /* vlna 124: cil je sousedni buffer v27, ne &v26 */
      do
        ++v17;
      while ( *v17 );
      strcpy(v17, v29);
    }
    if ( v37 > 0 )
    {
      if ( v37 == 1 )
      {
        v26 = 1;
        v18 = 262;
      }
      else
      {
        v26 = v37;
        v18 = 263;
      }
      v19 = GetHString_7A990(v18);
      sprintf(v29, v19, v26);
      v26 = (int)v27;
      v20 = (char *)v27 - 1;   /* vlna 124: cil je sousedni buffer v27, ne &v26 */
      do
        ++v20;
      while ( *v20 );
      strcpy(v20, v29);
    }
    for ( i = 0; i < 6; ++i )
    {
      if ( (int16_t)v30[i] > 0 )
      {
        if ( v30[i] == 1 )
          v22 = shipSizeNameA_18003A[i];   /* vlna 81 */
        else
          v22 = shipSizeNameB_18003E[i];   /* vlna 81 */
        sprintf(v29, "%d %s, ", (int16_t)v30[i], v22);
        v26 = (int)v27;
        v23 = (char *)v27 - 1;   /* vlna 124: cil je sousedni buffer v27, ne &v26 */
        do
          ++v23;
        while ( *v23 );
        strcpy(v23, v29);
      }
    }
    v24 = strlen(v27) + 1;
    if ( (int16_t)(v24 - 1) > 2 )
      v27[(int16_t)(v24 - 1) - 2] = 0;
    v25 = MeasureTextHeightAlt_103CAF(v42, (int)v27);
    if ( v25 > (int16_t)v39 )
    {
      SetFontColors3_120F07((int)v31);
      SetFontStyleOutline_120D79(v40 - 1, (int)v32);
    }
    PrintWrappedCenteredV_C5F14((int16_t)v43, (int16_t)v41, v42, (uint16_t)(v39 + 1), (int)v27);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92E66 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 18003E: using guessed type _UNKNOWN *off_18003E;
// 1906C2: using guessed type int16_t word_1906C2[];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (00095BAA) --------------------------------------------------------
_BOOL1 DrawLeaderEntry_95BAA( int a1,
        int a2,
        int a3,
        int a4, int a5, int a6, int a7, int a8,
        int a9,
        int a10)
{
  int16_t v11; // cx
  int v12; // eax
  void *v13; // esi
  int16_t *v14; // eax
  int16_t v15; // ax
  char *v16; // eax
  int16_t v17; // cx
  int16_t v18; // si
  int64_t v19; // rax
  char *v20; // ebx
  int16_t v21; // dx
  int16_t v22; // ax
  char *v23; // eax
  int16_t v24; // bx
  int16_t v25; // cx
  uint16_t v26; // ax
  char *v27; // esi
  int v28; // esi
  char *v29; // eax
  int16_t v30; // ax
  int v31 = 0; // eax
  int v32; // edx
  int16_t v33; // si
  char v34; // al
  _BOOL1 v35; // al
  char v36; // al
  int16_t v37; // cx
  int64_t v38; // rax
  int16_t v39; // bx
  int16_t v40; // ax
  _BOOL1 result; // al
  int16_t v42; // si
  int v43; // ecx
  int16_t v44; // di
  int64_t v45; // rax
  int16_t v46; // ax
  int v47; // [esp-4h] [ebp-CAh]
  char *v48; // [esp-4h] [ebp-CAh]
  char *v49; // [esp-4h] [ebp-CAh]
  char v50[80]; // [esp+0h] [ebp-C6h] BYREF
  char v51[80]; // [esp+50h] [ebp-76h] BYREF
  char v52[12]; // [esp+A0h] [ebp-26h] BYREF
  char v53[12]; // [esp+ACh] [ebp-1Ah] BYREF
  _BYTE v54[8]; // [esp+B8h] [ebp-Eh] BYREF
  _BYTE v55[8]; // [esp+C0h] [ebp-6h] BYREF
  char v56[4]; // [esp+C8h] [ebp+2h] BYREF
  int v57; // [esp+CCh] [ebp+6h]
  int v58; // [esp+D0h] [ebp+Ah]
  int16_t v59; // [esp+D4h] [ebp+Eh] BYREF
  int16_t v60; // [esp+D8h] [ebp+12h] BYREF
  int v61; // [esp+DCh] [ebp+16h]
  int v62; // [esp+E0h] [ebp+1Ah]
  int v63; // [esp+E4h] [ebp+1Eh]
  int v64; // [esp+E8h] [ebp+22h]
  int v65; // [esp+ECh] [ebp+26h]
  int v66; // [esp+F0h] [ebp+2Ah]
  int v67; // [esp+F4h] [ebp+2Eh]
  int v68; // [esp+F8h] [ebp+32h]
  int16_t v69; // [esp+FCh] [ebp+36h] BYREF
  int16_t v70; // [esp+100h] [ebp+3Ah] BYREF
  int v71; // [esp+104h] [ebp+3Eh]
  int v72; // [esp+108h] [ebp+42h]
  int v73; // [esp+10Ch] [ebp+46h]
  int v74; // [esp+110h] [ebp+4Ah]
  int v75; // [esp+114h] [ebp+4Eh]
  int v76; // [esp+118h] [ebp+52h]
  int v77; // [esp+11Ch] [ebp+56h]
  int v78; // [esp+120h] [ebp+5Ah]
  int v79; // [esp+124h] [ebp+5Eh]
  int v80; // [esp+128h] [ebp+62h]
  _BOOL1 v81; // [esp+12Ch] [ebp+66h]
  char v82; // [esp+130h] [ebp+6Ah]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v78 = a2;
  v72 = a3;
  v79 = a4;
  v11 = a2;
  HIWORD(a2) = HIWORD(leaders_1930DC);
  v12 = leaders_1930DC + 59 * (int16_t)a2;
  LOWORD(a2) = *(char *)(v12 + 57);
  v58 = a2;
  LOWORD(a2) = *(uint8_t *)(v12 + 35);
  v75 = a2;
  LOWORD(a2) = *(_WORD *)(v12 + 53);
  v80 = a2;
  LOWORD(v12) = *(char *)(v12 + 55);
  v64 = v12;
  v82 = 1;
  GetLeaderCosts_93D8E(v11, &v59, &v60);
  v68 = 17;
  SetFontEffectColors_120DED(0, 0);
  if ( currentScreen_199A08 == 29 )
  {
    if ( a1 > -1 && byte_199F0F == *(_WORD *)(dword_193188 + 2 * a1)
      || a1 > -1 && byte_199F15 == *(_WORD *)(dword_193188 + 2 * a1) )
    {
      v13 = &unk_182298;
    }
    else
    {
      v13 = &unk_182284;
    }
  }
  else
  {
    v13 = &unk_182284;
  }
  qmemcpy(v54, v13, sizeof(v54));
  v62 = 3;
  v74 = 1;
  if ( currentScreen_199A08 == 29 && !byte_19C542 )
  {
    v14 = FormatLeaderTitle_97588(v78, 0);
    sprintf(v50, "%s", (char *)v14);
    SetFontStyleOutline_120D79(3, (int)v54);
    SetFontCharSpacing_120E8C(1);
    v15 = GetStringWidth_12066F((int)v50);
    Print_1212B3(v72 + (160 - v15) / 2 + 22, v79, (int)v50);
  }
  if ( currentScreen_199A08 == 29 && !byte_19C542 )
  {
    v54[0] = 59;
    SetFontStyle_120BB5(0, (int)v54);
    if ( (_WORD)v58 == 4 )
    {
      v16 = GetHString_7A990(0x108u);
      v17 = GetStringWidth_12066F((int)v16);
      sub_7ABA6((int)v52);
      v18 = a9 + v72 - 2;
      v19 = sprintf(v50, "%d %s", v59, v52);
      PrintRight_1210B7(v18, (int16_t)v79, (int)v50);   /* 95D57 */
      v20 = GetHString_7A990(0x108u);
      v21 = v79 + GetFontHeight_122259();
      v22 = v18 - v17;
    }
    else
    {
      v23 = GetHString_7A990(0x109u);
      v24 = GetStringWidth_12066F((int)v23);
      if ( v60 )
      {
        sub_7ABA6((int)v53);
        sprintf(v50, "%d %s", v60, v53);
      }
      else
      {
        strcpy(v50, GetHString_7A990(0x10Au));
      }
      v25 = a9 + v72 - 2 - v24;
      Print_1212B3(v25, v79, (int)v50);
      v20 = GetHString_7A990(0x109u);
      v21 = v79 + GetFontHeight_122259();
      v22 = v25;
    }
    Hook150_1E4B3B(v22, v21, (int)v20, v78);   /* 1.50 95E3E */
    v54[0] = 61;
  }
  v51[0] = 0;
  switch ( (_WORD)v58 )
  {
    case 0:
      SetFontStyle_120BB5(2, (int)v54);
      v26 = 267;
LABEL_23:
      v27 = GetHString_7A990(v26);
LABEL_24:
      strcpy(v51, v27);
      break;
    case 2:
      SetFontStyle_120BB5(2, (int)v54);
      v26 = 268;
      goto LABEL_23;
    case 1:
      SetFontStyle_120BB5(2, (int)v54);
      if ( !(_WORD)v75 && (int16_t)v80 > -1 )
      {
        v27 = (char *)(129 * (int16_t)v80 + ((uint8_t*)ships_197F9C));
        goto LABEL_24;
      }
      if ( (_WORD)v75 == 1 && (int16_t)v80 > -1 )
      {
        v27 = (char *)(113 * (int16_t)v80 + ((uint8_t*)stars_19306C));
        goto LABEL_24;
      }
      break;
    case 4:
      v28 = (int16_t)v78;
      GetLeaderCosts_93D8E(v78, &v70, &v69);
      if ( currentScreen_199A08 == 29 )
      {
        v47 = 30 - (int8_t)leaderTable_1930DC[v28].eta;
        v29 = GetHString_7A990(0x10Du);
        sprintf(v51, v29, v47);
      }
      else
      {
        strcpy(v51, GetHString_7A990(0x10Eu));
      }
      SetFontStyle_120BB5(2, (int)&unk_18227C);
      break;
  }
  if ( currentScreen_199A08 != 29 || byte_19C542 )
    goto LABEL_48;
  if ( v82 )
  {
    GetFontCurrentColors_8F625((int)v55);
    v30 = GetFontCharSpacing_8F645();
    FitFontToWidth_8FDA1((int)v51, (int)v55, SHIWORD(fontIndex_1B61E4), v30, 4, 74, 1);
    if ( 12 - (GetFontHeight_122259() + 12) / 2 >= 0 )
    {
      LOWORD(v31) = 0;
      goto LABEL_47;
    }
  }
  else if ( 12 - (GetFontHeight_122259() + 12) / 2 >= 0 )
  {
    LOWORD(v31) = 0;
    goto LABEL_47;
  }
  v31 = 12 - (GetFontHeight_122259() + 12) / 2;
LABEL_47:
  PrintCentered_1210FD(a5 + a7 / 2, v31 + a8 + a6 + 1, (int)v51);
LABEL_48:
  v51[0] = 0;
  if ( (int16_t)v64 > 0 && (_WORD)v58 == 1 )
    DrawLeaderEta_956E2(v78, a5, a6, a7);
  SetFontStyleOutline_120D79(v62, (int)v54);
  SetFontCharSpacing_120E8C(v74);
  if ( currentScreen_199A08 == 29 && !byte_19C542 )
    v79 += 16;
  v81 = 0;
  strcpy(v56, " .");
  GetStringWidth_12066F((int)v56);
  v32 = v72;
  sub_9402B(v78);
  v65 = v32 + 2;
  v33 = 0;
  v73 = a9 + v72 - 3;
  v61 = a9 + v72 + 3;
  do
  {
    v71 = v65;
    if ( (_WORD)v75 )
    {
      if ( (_WORD)v75 != 1 )
        goto LABEL_66;
      v35 = 0;
      if ( byte_17D21D[18 * v33] == 2 )
      {
        v36 = LeaderHasSkill2_9469E(currentPlayer_19999C, (int16_t)v78, v33);   /* wave 182: 0x9614F */
        if ( v36 )
          v35 = 1;
      }
    }
    else
    {
      v35 = 0;
      if ( byte_17D21D[18 * v33] == 1 )
      {
        v34 = LeaderHasSkill2_9469E(currentPlayer_19999C, (int16_t)v78, v33);   /* wave 182: 0x9611D */
        if ( v34 )
          v35 = 1;
      }
    }
    v81 = v35;
LABEL_66:
    if ( v81 )
    {
      v57 = v33;
      FlicDraw_12A478(v71, v79 - 4, dword_190358[v33 / 2]);
      v48 = ((char *)(intptr_t)*(int *)((char *)&dword_17D222 + 18 * v33));
      v37 = v79;
      v71 += 22;
      v38 = sprintf(v50, "%s ", v48);
      Print_1212B3(v71, (int16_t)v37, (int)v50);   /* wave 182: 0x961B4 mov edx, ecx (y) */
      WORD2(v38) = v78;
      v39 = v57;
      GetStringWidth_12066F((int)v50);
      LOWORD(v38) = GetLeaderSkillValue_94BB2(currentPlayer_19999C, SWORD2(v38), v39);
      sprintf(v50, ((char *)(intptr_t)*(int *)((char *)&off_17D226 + 18 * v33)), (int16_t)v38);
      if ( currentScreen_199A08 == 29 )
        v40 = v73;
      else
        v40 = v61;
      PrintRight_1210B7(v40, v37, (int)v50);
      SetFontCharSpacing_120E8C(v74);
      v79 += v68;
    }
    ++v33;
  }
  while ( v33 < 54 );
  v63 = v72 + 2;
  v77 = 0;
  v67 = a9 + v72 - 3;
  v66 = a9 + v72 + 3;
  do
  {
    v76 = v63;
    result = !byte_17D21D[18 * (int16_t)v77] && LeaderHasSkill_9467D(currentPlayer_19999C, v78, v77);
    if ( result )
    {
      v42 = v77;
      v43 = 18 * (int16_t)v77;
      FlicDraw_12A478(v76, v79 - 4, dword_190358[(int16_t)v77 / 2]);
      v49 = ((char *)(intptr_t)*(int *)((char *)&dword_17D222 + v43));
      v44 = v79;
      v76 += 22;
      v45 = sprintf(v50, "%s ", v49);
      Print_1212B3(v76, (int16_t)v44, (int)v50);   /* wave 182: y as in the first loop */
      WORD2(v45) = v78;
      GetStringWidth_12066F((int)v50);
      LOWORD(v45) = GetLeaderSkillValue_94BB2(currentPlayer_19999C, SWORD2(v45), v42);
      sprintf(v50, ((char *)(intptr_t)*(int *)((char *)&off_17D226 + v43)), (int16_t)v45);
      if ( currentScreen_199A08 == 29 )
        v46 = v67;
      else
        v46 = v66;
      PrintRight_1210B7(v46, v44, (int)v50);
      SetFontCharSpacing_120E8C(v74);
      result = v68;
      v79 += v68;
    }
    ++v77;
  }
  while ( (int16_t)v77 < 54 );
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17D222: using guessed type int dword_17D222;
// 17D226: using guessed type char *off_17D226;
// 190358: using guessed type int dword_190358[54];
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 193188: using guessed type int dword_193188;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F0F: using guessed type char byte_199F0F;
// 199F15: using guessed type char byte_199F15;
// 19C542: using guessed type char byte_19C542;
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (0009636D) --------------------------------------------------------
int16_t sub_9636D( int a1, int a2, int a3)
{
  int16_t *v4; // eax
  char *v5; // edi
  int64_t v6; // rax
  int16_t *v7; // edi
  char *v8; // esi
  char v9; // al
  int16_t result; // ax
  int v11; // eax
  char v12[256]; // [esp+0h] [ebp-222h] BYREF
  _BYTE v13[255]; // [esp+100h] [ebp-122h] BYREF
  char v14; // [esp+1FFh] [ebp-23h] BYREF
  _BYTE v15[80]; // [esp+200h] [ebp-22h] BYREF
  int16_t v16[40]; // [esp+250h] [ebp+2Eh] BYREF
  int v17; // [esp+2A0h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v17 = a2;
  v4 = FormatLeaderTitle_97588(a3, 1);
  sprintf(v15, "%s", (char *)v4);
  if ( language_199CAE != 4 && (uint8_t)leaderTable_1930DC[a3].title[0] )
  {
    v5 = (char *)v15 - 1;   /* vlna 124: cil je sousedni buffer v15, ne &v14 */
    do
      ++v5;
    while ( *v5 );
    strcpy(v5, ",");
  }
  if ( a1 == 28 )
  {
    v17 = 10;
  }
  else if ( a1 == 29 )
  {
    v17 = 15;
  }
  v6 = sprintf(v13, (char *)dword_19C45C[a1 / 2], v15, (int16_t)v17);
  if ( currentScreen_199A08 == 29 )
  {
    v7 = v16;
    v8 = ((char *)(uintptr_t)*(uint32_t *)((char *)dword_19C4CC + HIDWORD(v6)));
    do
    {
      v9 = *v8++;
      *(_BYTE *)v7 = v9;
      v7 = (int16_t *)((char *)v7 + 1);
    }
    while ( v9 );
    sub_8FD21(v12, 95, 32);
    result = ShowTitledMessage_A5EB2((int)v16, (int)v13);
    if ( !byte_19C543 )
    {
      SetPageOff_124D41();
      byte_199F11 = 1;
      DrawLeadersScreen_93550((int16_t)v8);
      return TogglePagesWithAudio_1077D(0, (int)v13, 32, v16);
    }
  }
  else
  {
    strcpy((char *)v16, ((char *)(uintptr_t)*(uint32_t *)((char *)dword_19C4CC + HIDWORD(v6))));
    sub_8FD21(v12, 95, 32);
    return ShowTitledMessage_A5EB2((int)v16, (int)v13);
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1930DC: using guessed type int leaders_1930DC;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199CAE: using guessed type char language_199CAE;
// 199F11: using guessed type char byte_199F11;
// 19C45C: using guessed type int dword_19C45C[27];
// 19C4CC: using guessed type int dword_19C4CC[27];
// 19C543: using guessed type char byte_19C543;


//----- (000964BB) --------------------------------------------------------
void sub_964BB()
{
  int16_t v0; // ax
  int v1; // esi
  int16_t v2; // bx
  int v3; // eax
  uint16_t v4; // ax
  char *v5; // eax
  int v6; // [esp-Ch] [ebp-64h]
  int v7; // [esp-8h] [ebp-60h]
  int v8; // [esp-4h] [ebp-5Ch]
  char v9[80]; // [esp+0h] [ebp-58h] BYREF
  int v10; // [esp+50h] [ebp-8h]
  int v11; // [esp+54h] [ebp-4h]

  v0 = *(_WORD *)(dword_192B24 + 13 * word_19991C + 11);
  v1 = 129 * v0;
  v10 = 466;
  GetShipOwner_77FF5(v0);
  v11 = 211;
  v2 = *(_WORD *)(v1 + ((uint8_t*)ships_197F9C) + 116);
  SetFontEffectColors_120DED(0, 0);
  if ( v2 <= -1 )
  {
    strcpy(v9, (char *)(((uint8_t*)ships_197F9C) + v1));
  }
  else
  {
    v3 = leaders_1930DC + 59 * v2;
    if ( *(char *)(v3 + 55) <= 0 )
    {
      sprintf(v9, "%s (%s)", (char *)(((uint8_t*)ships_197F9C) + v1), (char *)(leaders_1930DC + 59 * v2));
    }
    else
    {
      v8 = *(char *)(v3 + 55);
      v7 = leaders_1930DC + 59 * v2;
      v6 = ((uint8_t*)ships_197F9C) + v1;
      if ( *(_BYTE *)(v3 + 55) == 1 )
        v4 = 146;
      else
        v4 = 147;
      v5 = GetHString_7A990(v4);
      sprintf(v9, v5, v6, v7, v8);
    }
  }
  FitFontToWidth_8FDA1((int)v9, (int)&unk_182284, 3, 2, 4, 204, 1);
  PrintCentered_1210FD(v10, v11, (int)v9);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192B24: using guessed type int dword_192B24;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;
// 19991C: using guessed type int16_t word_19991C;


//----- (000965CE) --------------------------------------------------------
unsigned int sub_965CE(uint16_t *a1, unsigned int *a2, int a3)
{
  uint16_t v4; // cx
  int16_t v5; // bx
  int v6; // eax
  int16_t i; // di
  unsigned int result; // eax
  int16_t j; // di
  char v10; // cl
  int16_t v11; // si
  int16_t k; // di
  unsigned int v13; // eax
  char v14; // al
  int v15; // ecx
  int v16; // [esp+0h] [ebp-1Ch]
  int v17; // [esp+4h] [ebp-18h]
  unsigned int v18; // [esp+Ch] [ebp-10h]
  int16_t v19; // [esp+10h] [ebp-Ch]

  v4 = *a1;
  v5 = 0;
  v18 = *a2;
  v6 = 0;
  do
  {
    if ( (*(_BYTE *)a1 & 3) != 0 )
      ++v5;
    ++v6;
    *(_DWORD *)a1 >>= 2;
  }
  while ( (int16_t)v6 < 10 );
  for ( i = 0; i < (int16_t)((a3 != 0) + 8); ++i )
  {
    if ( (*(_BYTE *)a2 & 3) != 0 )
      ++v5;
    *a2 >>= 2;
  }
  *(_DWORD *)a1 = v4;
  *a2 = v18;
  result = Random_1247A0(4u);
  if ( result == 1 )
  {
    v19 = 1;
    for ( j = 0; v19 && j < 100; ++j )
    {
      v10 = 2 * (Random_1247A0(0xAu) - 1);
      v17 = 1 << v10;
      result = 1 << (v10 + 1);
      if ( (*(_DWORD *)a1 & (1 << v10)) != 0 )
      {
        *(_DWORD *)a1 ^= v17;
        v19 = 0;
        *(_DWORD *)a1 |= result;
      }
      else if ( (*(_DWORD *)a1 & result) == 0 && v5 < 5 )
      {
        if ( v5 )
        {
          result = 1 << v10;
          *(_DWORD *)a1 |= v17;
        }
        else
        {
          result = dword_17D2A9;
          *(_DWORD *)a1 += dword_17D2A9;
        }
        v19 = 0;
        ++v5;
      }
    }
  }
  else
  {
    v11 = 1;
    for ( k = 0; v11 && k < 100; ++k )
    {
      if ( a3 )
        v13 = 9;
      else
        v13 = 8;
      v14 = Random_1247A0(v13);
      v16 = 1 << (2 * (v14 - 1));
      v15 = 1 << (2 * (v14 - 1) + 1);
      result = *a2;
      if ( (*a2 & v16) != 0 )
      {
        result = v16;
        *a2 ^= v16;
        v11 = 0;
        *a2 |= v15;
      }
      else if ( (result & v15) == 0 && v5 < 5 )
      {
        result = v16;
        ++v5;
        v11 = 0;
        *a2 |= v16;
      }
    }
  }
  return result;
}
// 17D2A9: using guessed type int dword_17D2A9;


//----- (00096737) --------------------------------------------------------
void sub_96737(uint16_t *a1, int *a2, int a3, _WORD *a4, _WORD *a5)
{
  int16_t v6; // bx
  int v7; // edi
  int16_t v8; // di
  int16_t v9; // ax
  char v10; // cl
  int v11; // eax
  unsigned int v12; // eax
  int16_t v13; // ax
  int v14; // eax
  int v15; // esi
  char v16; // [esp+0h] [ebp-28h]
  int v17; // [esp+4h] [ebp-24h]
  int v18; // [esp+8h] [ebp-20h]
  int16_t v20; // [esp+10h] [ebp-18h]
  int16_t v21; // [esp+14h] [ebp-14h]
  int16_t v22; // [esp+18h] [ebp-10h]
  int16_t v23; // [esp+1Ch] [ebp-Ch]
  int16_t v24; // [esp+20h] [ebp-8h]
  uint16_t v25; // [esp+24h] [ebp-4h]

  v6 = 0;
  v25 = *a1;
  v7 = 0;
  v17 = *a2;
  while ( 1 )
  {
    if ( (*(_BYTE *)a1 & 3) != 0 )
      ++v6;
    ++v7;
    *(_DWORD *)a1 >>= 2;
    if ( (int16_t)v7 >= 10 )
    {
      v22 = 0;
      v8 = (a3 != 0) + 8;
      while ( v8 > v22 )
      {
        if ( (*(_BYTE *)a2 & 3) != 0 )
          ++v6;
        ++v22;
        *a2 = (unsigned int)*a2 >> 2;
      }
      *(_DWORD *)a1 = v25;
      *a2 = v17;
      if ( Random_1247A0(4u) == 1 )
      {
        v20 = 1;
        v23 = 0;
        *a4 = 0;
        while ( v20 && v23 < 100 )
        {
          v9 = Random_1247A0(0xAu);
          v8 = v9 - 1;
          v10 = 2 * (v9 - 1);
          v18 = 1 << v10;
          v11 = 1 << (v10 + 1);
          if ( (*(_DWORD *)a1 & (1 << v10)) != 0 )
          {
            *(_DWORD *)a1 ^= v18;
            v20 = 0;
            *(_DWORD *)a1 |= v11;
          }
          else if ( (*(_DWORD *)a1 & v11) == 0 && v6 < 5 )
          {
            if ( v6 )
              *(_DWORD *)a1 |= v18;
            else
              *(_DWORD *)a1 += dword_17D2A9;
            v20 = 0;
            ++v6;
          }
          ++v23;
        }
      }
      else
      {
        v21 = 1;
        v24 = 0;
        *a4 = 1;
        while ( v21 && v24 < 100 )
        {
          if ( a3 )
            v12 = 9;
          else
            v12 = 8;
          v13 = Random_1247A0(v12);
          v8 = v13 - 1;
          v16 = 2 * (v13 - 1);
          v14 = 1 << v16;
          v15 = 1 << (v16 + 1);
          if ( ((1 << v16) & *a2) != 0 )
          {
            *a2 ^= v14;
            v21 = 0;
            *a2 |= v15;
          }
          else if ( (v15 & *a2) == 0 && v6 < 5 )
          {
            v21 = 0;
            ++v6;
            *a2 |= v14;
          }
          ++v24;
        }
      }
      *a5 = v8;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92C1F je epilog funkce */
    }
  }
}
// 17D2A9: using guessed type int dword_17D2A9;


//----- (000968D1) --------------------------------------------------------
void sub_968D1(int a1, int16_t *a2)
{
  int v2; // eax
  int v3; // ebx
  int v4; // edx
  int v5; // eax
  int v6 = 0; // eax
  _DWORD *v7; // eax
  int v8; // ebx
  int v9; // ebx
  int v10; // ebx
  _DWORD *v11; // eax
  int v12; // ebx
  int16_t v13; // di
  int v14; // esi
  _DWORD *v15; // eax
  int v16; // edx
  int v17; // eax
  int16_t v18; // si
  int v19; // ecx
  _DWORD *v20; // eax
  int v21; // edx
  int v22; // eax
  int v23; // [esp+0h] [ebp-8h]
  int16_t v24; // [esp+4h] [ebp-4h]

  GetPictureBufferSize_12DAA4(100, 100);
  v2 = 17 * (int16_t)players_197F98[currentPlayer_19999C].homePlayerId;
  LOWORD(v2) = *(uint8_t *)((uint8_t*)planets_1930D4 + v2 + 2);
  v24 = v2;
  ServiceAudioTick_FE8BE(v2, (uint8_t*)planets_1930D4, a1, a2);
  AllocMainScreenBuffers_82348();
  sub_72A65();
  dword_193118 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 0x14C05 + 3);
  dword_19C458 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 48);
  memset(dword_19C458, 0, 48);
  v3 = 0;
  dword_19C4C8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3953);
  while ( 1 )
  {
    v4 = leaders_1930DC + 59 * (int16_t)v3;
    v5 = dword_19C4C8 + 5 * (int16_t)v3;
    *(_BYTE *)v5 = *(_BYTE *)(v4 + 57);
    *(_WORD *)(v5 + 1) = *(_WORD *)(v4 + 53);
    *(_WORD *)(v5 + 3) = *(char *)(v4 + 55);
    if ( *(_BYTE *)(v4 + 35) == 1 && (!*(_BYTE *)v5 || *(_BYTE *)v5 == 4) )
      *(_WORD *)(5 * (int16_t)v3 + dword_19C4C8 + 1) = v24;
    if ( (int16_t)++v3 >= 67 )
    {
      dword_193114 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 268);
      dword_1930EC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 268);
      LOWORD(v6) = sub_92E72();
      ServiceAudioTick_FE8BE(0, 268, v3, a2);
      dword_193168 = (int)LbxReloadNext_126B42((int)off_182278, 0, mainPool_192ED4);
      dword_193124 = (int)LbxReloadNext_126B42((int)off_182278, 1, mainPool_192ED4);
      dword_193154 = (int)LbxReloadNext_126B42((int)off_182278, 2, mainPool_192ED4);
      dword_19316C = (int)LbxReloadNext_126B42((int)off_182278, 3, mainPool_192ED4);
      v7 = LbxReloadNext_126B42((int)off_182278, 4, mainPool_192ED4);
      v8 = mainPool_192ED4;
      dword_193164 = (int)v7;
      dword_193160 = (int)LbxReloadNext_126B42((int)off_182278, 5, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_193160, 5, v8, a2);
      dword_193120 = (int)LbxReloadNext_126B42((int)off_182278, 6, mainPool_192ED4);
      dword_193158 = (int)LbxReloadNext_126B42((int)off_182278, 7, mainPool_192ED4);
      dword_193128 = (int)LbxReloadNext_126B42((int)off_182278, 8, mainPool_192ED4);
      dword_19312C = (int)LbxReloadNext_126B42((int)off_182278, 9, mainPool_192ED4);
      dword_193110 = (int)LbxReloadNext_126B42((int)off_182278, 10, mainPool_192ED4);
      dword_1930FC = (int)LbxReloadNext_126B42((int)off_182278, 11, mainPool_192ED4);
      dword_1930F8 = (int)LbxReloadNext_126B42((int)off_182278, 12, mainPool_192ED4);
      v9 = mainPool_192ED4;
      dword_1930E0 = (int)LbxReloadNext_126B42((int)off_182278, 13, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1930E0, 14, v9, a2);
      dword_192B28 = (int)LbxReloadNext_126B42((int)off_182278, 14, mainPool_192ED4);
      dword_192B44 = (int)LbxReloadNext_126B42((int)off_182278, 15, mainPool_192ED4);
      dword_192B60 = (int)LbxReloadNext_126B42((int)off_182278, 16, mainPool_192ED4);
      dword_19310C = (int)LbxReloadNext_126B42((int)off_182278, 17, mainPool_192ED4);
      dword_193100 = (int)LbxReloadNext_126B42((int)off_182278, 18, mainPool_192ED4);
      dword_193104 = (int)LbxReloadNext_126B42((int)off_182278, 19, mainPool_192ED4);
      v10 = mainPool_192ED4;
      dword_1930E8 = (int)LbxReloadNext_126B42((int)off_182278, 20, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1930E8, 141, v10, a2);
      v11 = LbxReloadNext_126B42((int)off_182278, 141, mainPool_192ED4);
      v12 = mainPool_192ED4;
      dword_19315C = (int)v11;
      dword_19311C = (int)LbxReloadNext_126B42((int)off_182278, 142, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_19311C, 142, v12, a2);
      v13 = 88;
      dword_193108 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 48);
      sub_93DF7();
      sub_942FD();
      v14 = 0;
      v23 = mainPool_192ED4;
      do
      {
        v15 = LbxReloadNext_126B42((int)off_182278, v13++, v23);
        v16 = (int)v15;
        v17 = (int16_t)v14++;
        dword_190358[v17] = v16;
      }
      while ( (int16_t)v14 < 27 );
      sub_96D52();
      v18 = 130;
      v19 = 0;
      do
      {
        v20 = LbxReloadNext_126B42((int)off_182278, v18++, mainPool_192ED4);
        v21 = (int)v20;
        v22 = (int16_t)v19++;
        dword_1932E0[v22] = v21;
      }
      while ( (int16_t)v19 < 11 );
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182278: using guessed type char *off_182278;
// 190358: using guessed type int dword_190358[54];
// 192B28: using guessed type int dword_192B28;
// 192B44: using guessed type int dword_192B44;
// 192B60: using guessed type int dword_192B60;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 1930E0: using guessed type int dword_1930E0;
// 1930E8: using guessed type int dword_1930E8;
// 1930EC: using guessed type int dword_1930EC;
// 1930F8: using guessed type int dword_1930F8;
// 1930FC: using guessed type int dword_1930FC;
// 193100: using guessed type int dword_193100;
// 193104: using guessed type int dword_193104;
// 193108: using guessed type int dword_193108;
// 19310C: using guessed type int dword_19310C;
// 193110: using guessed type int dword_193110;
// 193114: using guessed type int dword_193114;
// 193118: using guessed type int dword_193118;
// 19311C: using guessed type int dword_19311C;
// 193120: using guessed type int dword_193120;
// 193124: using guessed type int dword_193124;
// 193128: using guessed type int dword_193128;
// 19312C: using guessed type int dword_19312C;
// 193154: using guessed type int dword_193154;
// 193158: using guessed type int dword_193158;
// 19315C: using guessed type int dword_19315C;
// 193160: using guessed type int dword_193160;
// 193164: using guessed type int dword_193164;
// 193168: using guessed type int dword_193168;
// 19316C: using guessed type int dword_19316C;
// 1932E0: using guessed type int dword_1932E0[11];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C458: using guessed type int dword_19C458;
// 19C4C8: using guessed type int dword_19C4C8;


//----- (00096CE5) --------------------------------------------------------
void sub_96CE5(int a1)
{
  int16_t v2; // si
  int v3; // ecx
  _DWORD *v4; // eax
  int v5; // edx
  int v6; // eax

  v2 = 88;
  v3 = 0;
  do
  {
    v4 = LbxReloadNext_126B42((int)off_182278, v2++, a1);
    v5 = (int)v4;
    v6 = (int16_t)v3++;
    dword_190358[v6] = v5;
  }
  while ( (int16_t)v3 < 27 );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94801 je epilog funkce */
}
// 182278: using guessed type char *off_182278;
// 190358: using guessed type int dword_190358[54];


//----- (00096D1B) --------------------------------------------------------
int sub_96D1B()
{
  int16_t v0; // si
  int v1; // ecx
  _DWORD *v2; // eax
  int v3; // edx
  int result; // eax

  v0 = 130;
  v1 = 0;
  do
  {
    v2 = LbxReloadNext_126B42((int)off_182278, v0++, mainPool_192ED4);
    v3 = (int)v2;
    result = (int16_t)v1++;
    dword_1932E0[result] = v3;
  }
  while ( (int16_t)v1 < 11 );
  return result;
}
// 182278: using guessed type char *off_182278;
// 192ED4: using guessed type int mainPool_192ED4;
// 1932E0: using guessed type int dword_1932E0[11];


//----- (00096D52) --------------------------------------------------------
void sub_96D52()
{
  int v0; // esi
  int v1; // ecx
  _DWORD *v2; // eax
  int v3; // ebx
  int v4; // edx
  int16_t i; // di
  int v6; // ecx
  int v7; // edx
  _DWORD *v8; // eax
  int v9; // ebx
  int v10; // [esp+0h] [ebp-8h]
  int v11; // [esp+4h] [ebp-4h]

  v0 = 115;
  v11 = 0;
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  do
  {
    v1 = (int16_t)v11++;
    v2 = LbxReloadNext_126B42((int)off_182278, (int16_t)v0, mainPool_192ED4);
    v3 = mainPool_192ED4;
    v4 = (int16_t)v0;
    dword_18F928[v1] = (int)v2;
    ++v0;
    dword_18F948[v1] = (int)LbxReloadNext_126B42((int)off_182278, v4, v3);
  }
  while ( (int16_t)v11 < 8 );
  for ( i = 0; i < 7; ++i )
  {
    v10 = (int16_t)v0;
    v6 = i;
    v7 = (int16_t)v0++;
    v8 = LbxReloadNext_126B42((int)off_182278, v7, mainPool_192ED4);
    v9 = mainPool_192ED4;
    dword_192B8C[i] = (int)v8;
    dword_192B70[v6] = (int)LbxReloadNext_126B42((int)off_182278, v10, v9);
  }
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 182278: using guessed type char *off_182278;
// 18F928: using guessed type int dword_18F928[8];
// 18F948: using guessed type int dword_18F948[8];
// 192B70: using guessed type int dword_192B70[7];
// 192B8C: using guessed type int dword_192B8C[15];
// 192ED4: using guessed type int mainPool_192ED4;


//----- (00096E0B) --------------------------------------------------------
void sub_96E0B()
{
  qmemcpy((void *)leaders_1930DC, (void *)dword_1930D8, 0xF71u);
}
// 1930D8: using guessed type int dword_1930D8;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00096E27) --------------------------------------------------------
void sub_96E27()
{
  qmemcpy((void *)dword_1930D8, (void *)leaders_1930DC, 0xF71u);   /* wave 184: 96E3B jmp 96E1F */
}
// 1930D8: using guessed type int dword_1930D8;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00096E3D) --------------------------------------------------------
int sub_96E3D()
{
  int result; // eax
  int v1; // ebx
  int16_t v2; // dx

  result = 0;
  do
  {
    v1 = (int16_t)result;
    v2 = *(_WORD *)(59 * (int16_t)result++ + leaders_1930DC + 53);
    *(_WORD *)(dword_1930EC + 2 * v1) = v2;
  }
  while ( (int16_t)result < 67 );
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;
// 1930EC: using guessed type int dword_1930EC;


//----- (00096E69) --------------------------------------------------------
int sub_96E69()
{
  int result; // eax
  int v1; // ebx
  int16_t v2; // dx

  result = 0;
  do
  {
    v1 = (int16_t)result;
    v2 = *(_WORD *)(59 * (int16_t)result++ + leaders_1930DC + 53);
    *(_WORD *)(dword_193114 + 2 * v1) = v2;
  }
  while ( (int16_t)result < 67 );
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;
// 193114: using guessed type int dword_193114;


//----- (00096E95) --------------------------------------------------------
int sub_96E95(int a1, int a2, int a3, int a4, _BYTE *a5, _WORD *a6, _WORD *a7)
{
  int result; // eax
  int v8; // ebx
  int16_t j; // si
  int16_t v10; // bx
  int16_t k; // dx
  int v12; // esi
  int16_t m; // bx
  int v17; // [esp+Ch] [ebp-10h]
  int16_t v18; // [esp+14h] [ebp-8h]
  int16_t i; // [esp+18h] [ebp-4h]

  result = -1;
  *a5 = -1;
  *a6 = -1;
  v18 = 0;
  *a7 = -1;
  while ( v18 < 4 && (int16_t)result == -1 )
  {
    for ( i = 0; i < 5 && (int16_t)result == -1; ++i )
    {
      v8 = 2 * i + 20 * v18;
      if ( a4 == *(int16_t *)((char *)word_19C408 + v8) )
      {
        result = 0;
        *a6 = *(_WORD *)(2 * v18 + dword_193188);
      }
      else if ( a4 == -*(int16_t *)((char *)word_19C408 + v8) )
      {
        result = 1;
        *a6 = *(_WORD *)(dword_193188 + 2 * v18);
        *a7 = *(int16_t *)((char *)&word_19C412 + v8);
      }
    }
    ++v18;
  }
  for ( j = 0; j < 4 && (int16_t)result == -1; ++j )
  {
    v17 = 2 * j;
    if ( a4 == *(_WORD *)(v17 + a1) || a4 == *(_WORD *)(v17 + a2) )
    {
      result = 0;
      v10 = *(_WORD *)(dword_193188 + 2 * j);
    }
    else
    {
      if ( -*(int16_t *)(v17 + a2) != a4 )
        continue;
      v10 = *(_WORD *)(v17 + dword_193188);
      result = 1;
    }
    *a6 = v10;
  }
  if ( (int16_t)result == -1 )
  {
    for ( k = 0; k < 4; ++k )
    {
      v12 = 2 * k;
      if ( a3 == *(_WORD *)(v12 + a1) || a3 == *(_WORD *)(v12 + a2) )
      {
        result = 4;
        *a5 = *(_BYTE *)(dword_193188 + 2 * k);
      }
      for ( m = 0; m < 5 && (int16_t)result == -1; ++m )
      {
        if ( a3 == word_19C408[10 * k + m] )
        {
          result = 4;
          *a5 = *(_BYTE *)(dword_193188 + 2 * k);
        }
      }
    }
  }
  return result;
}
// 193188: using guessed type int dword_193188;
// 19C408: using guessed type int16_t word_19C408[];
// 19C412: using guessed type int16_t word_19C412;


//----- (00097041) --------------------------------------------------------
int sub_97041( int a1, int a2, int16_t *a3, int16_t *a4)
{
  int16_t v4; // dx
  int v5; // esi
  int16_t i; // ax
  intptr_t v7; // edx   /* vlna 154 */
  intptr_t v8; // edx   /* vlna 154 */
  int16_t j; // ax
  intptr_t v10; // edx   /* vlna 154 */
  int16_t v14; // [esp+10h] [ebp-Ch]
  int16_t v15; // [esp+14h] [ebp-8h]
  char v16; // [esp+18h] [ebp-4h]

  v14 = (uint8_t)byte_199F14 * *(_WORD *)(dword_1975C4 + 12);
  v4 = word_19992E;
  if ( v14 + 20 <= word_19992E )
    v4 = v14 + 20;
  v5 = -1;
  v16 = 0;
  *a3 = -1;
  v15 = v4;
  *a4 = -1;
  if ( v14 < 0 || v4 < 0 )
    v16 = 1;
  for ( i = v14; i < v15 && !v16; ++i )
  {
    v7 = dword_192B24 + 13 * i;
    if ( a2 == *(_WORD *)(v7 + 9) && *(int16_t *)(v7 + 11) > -1 )
    {
      v16 = 1;
      v5 = 0;
LABEL_13:
      *a4 = i;
      continue;
    }
    v8 = 13 * i + dword_192B24;
    if ( a2 == -*(int16_t *)(v8 + 9) && *(int16_t *)(v8 + 11) > -1 )
    {
      v5 = 1;
      v16 = 1;
      goto LABEL_13;
    }
  }
  if ( (int16_t)v5 == -1 )
  {
    for ( j = v14; j < v15 && !v16; ++j )
    {
      v10 = 13 * j + dword_192B24;
      if ( a1 == *(_WORD *)(v10 + 9) && *(int16_t *)(v10 + 11) > -1 )
      {
        v5 = 4;
        v16 = 1;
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


//----- (00097156) --------------------------------------------------------
int sub_97156(int a1)
{
  int16_t v2; // ax
  int result; // eax
  int16_t v4; // dx

  *(_WORD *)(a1 + 10) = 3;
  *(_WORD *)(a1 + 14) = 121;
  v2 = GetScrollThumbPos_A00F1((_WORD *)a1);
  *(_WORD *)(a1 + 6) = v2;
  result = v2 / 2;
  *(_WORD *)(a1 + 2) = -1;
  *(_BYTE *)(a1 + 24) = 2;
  v4 = *(_WORD *)(a1 + 14);
  *(_BYTE *)(a1 + 26) = 1;
  *(_WORD *)a1 = v4 - result;
  return result;
}


//----- (0009718F) --------------------------------------------------------
int sub_9718F( int a1, int a2, int a3, int a4)
{
  int16_t v5; // si
  int16_t v6; // dx
  _BYTE *v7; // eax
  int16_t v8; // ax
  int result; // eax
  int v10; // eax
  char v11; // al
  int16_t v12; // [esp+8h] [ebp-Ch]
  int16_t v14; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v14 = -1;
  v5 = 0;
  v6 = 0;
  v12 = 0;
  do
  {
    if ( v6 != a1 )
    {
      HIWORD(a4) = HIWORD(leaders_1930DC);
      v7 = (_BYTE *)(leaders_1930DC + 59 * v6);
      LOWORD(a4) = (char)v7[58];
      if ( (_WORD)a4 == a2 )
      {
        a4 = (char)v7[57];
        if ( a4 != -2 && a4 != -1 )
        {
          a4 = 59 * a1 + leaders_1930DC;
          if ( v7[35] == *(_BYTE *)(a4 + 35) )
          {
            if ( v7[57] == 4 )
            {
              v8 = (char)v7[55];
              if ( v8 > v12 )
              {
                v12 = v8;
                v14 = v6;
              }
            }
            ++v5;
          }
        }
      }
    }
    ++v6;
  }
  while ( v6 < 67 );
  if ( v5 == 4 )
  {
    result = v14;
    if ( v14 == -1 )
      return result;
    Hook150_1E31F3(v14);   /* 1.50 09721E */
  }
  v10 = leaders_1930DC + 59 * a1;
  *(_BYTE *)(v10 + 55) = 0;
  *(_BYTE *)(v10 + 58) = a2;
  if ( a3 )
    v11 = 0;
  else
    v11 = 4;
  leaderTable_1930DC[a1].status = v11;
  if ( a3 )
    sub_99223(a1, a2);
  result = leaders_1930DC;
  if ( leaderTable_1930DC[a1].type == 1 )
    return UpdatePlayerColonies_E2D72(a2, a4);
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00097287) --------------------------------------------------------
bool sub_97287( int a1, int a2)
{
  int v2; // ebx
  int v3; // edx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 129 * a2;
  v3 = ((uint8_t*)ships_197F9C) + 129 * a1;
  return *(_WORD *)(v3 + 103) == *(_WORD *)(v2 + ((uint8_t*)ships_197F9C) + 103)
      && *(_WORD *)(v3 + 105) == *(_WORD *)(v2 + ((uint8_t*)ships_197F9C) + 105);
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000972C4) --------------------------------------------------------
int sub_972C4( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return word_17D21E[9 * a2] * (int16_t)(a1 / (uint8_t)byte_17D220[18 * a2] + 1) / 10;
}
// 17D21E: using guessed type int16_t word_17D21E[];


//----- (000972EE) --------------------------------------------------------
_BOOL1 sub_972EE( int a1, int a2, int a3)
{
  _BOOL1 result; // al

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  byte_19C542 = 1;
  result = DrawLeaderEntry_95BAA(-1, a3, (int16_t)(a1 + 95), (int16_t)(a2 + 5), a1 + 10, a2 + 2, 80, 90, 195, 14);
  byte_19C542 = 0;
  return result;
}
// 19C542: using guessed type char byte_19C542;


//----- (0009733E) --------------------------------------------------------
void sub_9733E( int a1, int a2)
{
  int16_t v3; // bx
  int i; // edx
  int v5; // edx

  v3 = -1;
  for ( i = 0; (int16_t)i < 5 && v3 == -1; ++i )
  {
    if ( a1 == -word_19C408[(int16_t)i] )
      v3 = word_19C412[(int16_t)i];
  }
  if ( v3 != -1 )
  {
    MarkBlock_1112EC(mainPool_192ED4, i);
    sub_942FD();
    v5 = (int16_t)GetLeaderSkillValue_94BB2(currentPlayer_19999C, a2, v3);
    sub_9636D(v3, v5, a2);
    ReleaseBlock_1113CC(mainPool_192ED4, v5);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x941B5 je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C408: using guessed type int16_t word_19C408[5];
// 19C412: using guessed type int16_t word_19C412[35];


//----- (000973CC) --------------------------------------------------------
_BOOL1 sub_973CC( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return DrawLeaderEntry_95BAA(a1, a2, 92, (int16_t)(109 * a1 + 38), 8, 109 * a1 + 34, 83, 96, 204, 3);
}


//----- (00097400) --------------------------------------------------------
void sub_97400()
{
  int16_t v0; // di
  int16_t v1; // si
  int v2; // ecx
  int v3; // edx
  int v4; // ebx
  int v5; // eax

  v0 = 50;
  v1 = 0;
  while ( 1 )
  {
    v2 = *(int16_t *)(dword_193188 + 2 * v1);
    if ( v2 <= -1 )
    {
      v3 = 0;
      do
      {
        v4 = 10 * v1;
        v5 = (int16_t)v3;
        word_19C408[(int16_t)v3++ + v4] = -1000;
        word_19C412[v5 + v4] = 0;
      }
      while ( (int16_t)v3 < 5 );
    }
    else
    {
      sub_92A92(94, v0, currentPlayer_19999C, v2, (int)&word_19C408[10 * v1]);
    }
    ++v1;
    v0 += 109;
    if ( v1 >= 4 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94801 je epilog funkce */
  }
}
// 193188: using guessed type int dword_193188;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C408: using guessed type int16_t word_19C408[5];
// 19C412: using guessed type int16_t word_19C412[35];


//----- (00097478) --------------------------------------------------------
unsigned int sub_97478( int a1)
{
  int16_t v2; // [esp+0h] [ebp-8h] BYREF
  int16_t v3; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return sub_A1C74(a1, 306, 17, 0, 0, 0, 0, &v3, 0, &v2);
}


//----- (000974A6) --------------------------------------------------------
void sub_974A6( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a1 > -1 && CanShowStarPlanets_A44FC(a1, currentPlayer_19999C) )
    sub_A3FE6(a1);
  DrawStarSystemInfo_A31DA(a1, 0, (int)&unk_179AEA, 306, 17, 0, 0, 3, 3);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00097529) --------------------------------------------------------
char sub_97529( int a1, int a2, int a3)
{
  memset(word_19C408, 0, 80);
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  return sub_92A92(a1 + 97, (int16_t)(a2 + 1), currentPlayer_19999C, a3, (int)word_19C408);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C408: using guessed type int16_t word_19C408[5];


//----- (00097565) --------------------------------------------------------
char *CopyLeaderTitle_97565(char *a1, int a2, int a3)
{
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  strcpy(a1, (char *)FormatLeaderTitle_97588(a3, 0));
  return a1;
}


//----- (00097588) --------------------------------------------------------
int16_t *FormatLeaderTitle_97588( int a1, int a2)
{
  int v3; // ecx
  int v4; // eax
  int16_t v5; // ax
  char *v6; // esi
  char *v7; // edi
  int v8; // edx
  char *v9; // edi
  char *v10; // edi
  uint16_t v11; // ax
  char *v13; // edi
  char *v14; // edi
  char v16[200]; // [esp+0h] [ebp-4Ah] BYREF
  char v17; // [esp+C8h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v17 = a2;
  v3 = a1;
  v4 = leaders_1930DC + 59 * a1;
  if ( *(char *)(v4 + 58) == -1 )
  {
    v5 = GetLeaderLevel_93D4B(*(_WORD *)(v4 + 36), 0);
    if ( v5 > 5 )
      v5 = 5;
  }
  else
  {
    v5 = GetLeaderLevelForPlayer_94951(v3);
  }
  LOBYTE(textBuffer_18FF78) = 0;
  if ( leaderTable_1930DC[a1].type )
    v6 = (char *)dword_190448[v5];
  else
    v6 = (char *)dword_190430[v5];
  v7 = (char *)&textBuffer_18FF78 - 1;
  do
    ++v7;
  while ( *v7 );
  strcpy(v7, v6);
  v8 = 59 * a1;
  v9 = (char *)&textBuffer_18FF78 - 1;
  do
    ++v9;
  while ( *v9 );
  strcpy(v9, asc_179B1B);
  v10 = (char *)&textBuffer_18FF78 - 1;
  do
    ++v10;
  while ( *v10 );
  strcpy(v10, (char *)(v8 + leaders_1930DC));
  if ( v17 && *(_BYTE *)(v8 + leaders_1930DC + 15) )
  {
    if ( language_199CAE == 4 )
    {
      sub_9946D(a1, v16);
    }
    else
    {
      if ( language_199CAE == 2 && sub_8F8DC(*(_BYTE *)(v8 + leaders_1930DC + 15)) )
      {
        v11 = 390;
      }
      else if ( a1 == 10 || a1 == 22 || a1 == 34 || a1 == 37 || a1 == 39 || a1 == 60 )
      {
        v11 = 386;
      }
      else
      {
        v11 = 272;
      }
      CopyHString_8F6DF(v11, v16);
    }
    v13 = (char *)&textBuffer_18FF78 - 1;
    do
      ++v13;
    while ( *v13 );
    strcpy(v13, v16);
    v14 = (char *)&textBuffer_18FF78 - 1;
    do
      ++v14;
    while ( *v14 );
    strcpy(v14, (char *)(leaders_1930DC + 59 * a1 + 15));
  }
  return &textBuffer_18FF78;
}
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 190430: using guessed type int dword_190430[];
// 190448: using guessed type int dword_190448[];
// 1930DC: using guessed type int leaders_1930DC;
// 199CAE: using guessed type char language_199CAE;


//----- (0009773F) --------------------------------------------------------
_BOOL1 IsLeaderActive_9773F( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = leaders_1930DC + 59 * a1;
  return *(_BYTE *)(v1 + 57) < 2u || *(_BYTE *)(v1 + 57) == 4 || *(_BYTE *)(v1 + 57) == 3;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009776C) --------------------------------------------------------
int16_t CountPlayerShipOfficers_9776C( int a1)
{
  int v2; // ebx
  int16_t v3; // dx
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    v4 = leaders_1930DC + 59 * v3;
    /* wave 182: 0x9778A cmp di, cx - 16-bit owner */
    if ( (int16_t)a1 == *(char *)(v4 + 58) && !*(_BYTE *)(v4 + 35) && IsLeaderActive_9773F(v3) )
      ++v2;
    if ( ++v3 >= 67 )
      return (int16_t)v2;   /* wave 182: 0x977A8 mov eax, ebx */
  }
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (000977AF) --------------------------------------------------------
int16_t CountPlayerColonyLeaders_977AF( int a1)
{
  int v2; // edx
  int16_t v3; // bx
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    v4 = 59 * v3 + leaders_1930DC;
    if ( (int16_t)a1 == *(char *)(v4 + 58) && *(_BYTE *)(v4 + 35) == 1 && IsLeaderActive_9773F(v3) )
      ++v2;
    if ( ++v3 >= 67 )
      return (int16_t)v2;   /* wave 182: 0x977F2 mov eax, edx */
  }
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (000977F9) --------------------------------------------------------
_BOOL1 CanHireMoreLeaders_977F9( int a1)
{
  int16_t v2; // ax
  int16_t v3; // bx
  int16_t v4; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = CountPlayerShipOfficers_9776C(a1);   /* wave 182: 0x97800 */
  v3 = v2;
  v4 = CountPlayerColonyLeaders_977AF(a1);
  return v4 + v3 < 8;
}


//----- (0009781D) --------------------------------------------------------
int sub_9781D( int a1)
{
  int16_t v12; // [ebp-0Ch]
  int16_t v13; // [ebp-8h]
  int v3; // eax
  int16_t v4; // bx
  int v5 = 0; // ebx
  int16_t i; // si
  int16_t v7; // ax
  int16_t v8; // di
  int v9; // eax
  int v10; // eax
  int v11; // [esp+4h] [ebp-10h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v12 = CountPlayerShipOfficers_9776C(a1);   /* wave 182: 0x9782D, results were dropped */
  v13 = CountPlayerColonyLeaders_977AF(a1);
  if ( sub_64395() < 5 )
    return 0;   /* 0x97850 */
  {
    v3 = (uint8_t*)players_197F98 + 3753 * a1;
    if ( *(_WORD *)(v3 + 3690) )
      v4 = stardate_192FD8 - *(_WORD *)(v3 + 3690);
    else
      v4 = sub_64395();
    LOWORD(v5) = v4 + 1;
    if ( (uint8_t)players_197F98[a1].traits[20] )
      LOWORD(v5) = v5 + 5;
    if ( (uint8_t)players_197F98[a1].traits[19] )
      LOWORD(v5) = v5 - 10;
    for ( i = 0; i < 67; ++i )
    {
      v11 = 59 * i;
      if ( *(char *)(v11 + leaders_1930DC + 58) == -1 )
      {
        v7 = GetLeaderLevel_93D4B(*(_WORD *)(v11 + leaders_1930DC + 36), 0);
        if ( v7 > 5 )
          v7 = 5;
      }
      else
      {
        v7 = GetLeaderLevelForPlayer_94951(i);
      }
      v8 = v7 + 1;
      v9 = 59 * i + leaders_1930DC;
      if ( a1 == *(char *)(v9 + 58) && *(_BYTE *)(v9 + 57) <= 1u )
      {
        v10 = leaders_1930DC + 59 * i;
        if ( (*(_DWORD *)(v10 + 38) & dword_17D2CD) != 0 )
        {
          LOWORD(v5) = v8 + v5;
        }
        else if ( (*(_DWORD *)(v10 + 38) & dword_17D2DF) != 0 )
        {
          v5 = (int16_t)v5 + 15 * v8 / 10;
        }
      }
    }
  }
  {
    /* wave 182: 0x97980..0x97999 - divided by the leaders already hired */
    int v14 = v12 + 1 + v13;
    if ( v14 <= 1 )
      v14 = 1;
    return (int16_t)v5 / v14;
  }
}
// 17D2CD: using guessed type int dword_17D2CD;
// 17D2DF: using guessed type int dword_17D2DF;
// 192FD8: using guessed type int stardate_192FD8;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000979A0) --------------------------------------------------------
void sub_979A0( int a1)
{
  int v2; // eax
  _BOOL1 v3; // bl
  char v4; // cl
  int v5; // ebx
  int16_t v6; // ax
  int16_t tbl[6]; // [ebp-Ch] - 979B5 movsd x3: a copy of the code table word_925A2 (the 1.50 config rewrites it)
  static const int16_t tbl131[6] = { 0, 60, 150, 300, 500, 1000 };
  int k;

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = leaders_1930DC + 59 * a1;
  for ( k = 0; k < 6; ++k )
    tbl[k] = (int16_t)Hook150_CodeWord(0x925A2 + 2 * k, tbl131[k]);
  v3 = 0;
  if ( *(char *)(v2 + 58) != -1 )
    v3 = (uint8_t)players_197F98[*(char *)(v2 + 58)].traits[30] != 0;
  v4 = v3;
  v5 = 59 * a1;
  v6 = g_orion150   /* 1.50 0979FD, 097A02: sub_1E32E7 (edx = 0), sub_1E32F2 (the thresholds from the code table 925A4) */
     ? Hook150_1E32F2(*(int16_t *)(v5 + leaders_1930DC + 36), 0)
     : GetLeaderLevel_93D4B(*(_WORD *)(v5 + leaders_1930DC + 36), v4);
  if ( v6 + 1 < 6 )
    *(_WORD *)(leaders_1930DC + v5 + 36) = tbl[v6 + 1];
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00097A29) --------------------------------------------------------
int sub_97A29( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return GetLeaderHireCost_97A2D(a1, a2);
}
// 97A2D: using guessed type int GetLeaderHireCost_97A2D(_DWORD, _DWORD);


//----- (00097A2D) --------------------------------------------------------
int GetLeaderHireCost_97A2D( int a1, int a2)
{
  int16_t v2; // ax - level
  int16_t v3; // cx - cost
  int16_t v4; // di - discount
  int16_t v5;

  /* wave 182: rewritten from the asm (0x97A2D + tail 0x94807..0x94872) */
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  v2 = (int16_t)GetLeaderLevel_93D4B((int16_t)leaderTable_1930DC[a2].experience, 0);
  if ( v2 > 5 )
    v2 = 5;
  v3 = (int16_t)((int16_t)leaderTable_1930DC[a2].skillValue * (10 * ((uint8_t)v2 + 1)));
  v4 = sub_9488F(a1);
  if ( (leaderTable_1930DC[a2].commonSkills & dword_17D411) != 0 || LeaderHasSkill_9467D(a1, a2, 29) )
    v3 *= 2;
  v5 = v3 - v4;
  return v5 > 0 ? v5 : 0;
}
// 17D411: using guessed type int dword_17D411;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00097A66) --------------------------------------------------------
void RollLeaderOffer_97A66_131( int a1)
{
  int16_t v3; // ax
  int16_t v4; // si
  int16_t v5; // ax
  int16_t v6; // cx
  int16_t v7; // ax
  _BOOL1 v8; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = sub_9781D(a1);   /* wave 182: 0x97A75 */
  v4 = v3;
  v5 = CountPlayerShipOfficers_9776C(a1);
  v6 = v5;
  v7 = CountPlayerColonyLeaders_977AF(a1);
  v8 = 0;
  if ( v6 + v7 < 8 )
  {
    if ( v4 > 0 )
      v8 = (int16_t)(Random_1247A0(0x64u) - 1) < v4;
    if ( v8 )
      sub_97AD4(a1);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92F4B je epilog funkce */
}


//----- (00097AD4) --------------------------------------------------------
int sub_97AD4( int a1)
{
  int v1; // edx
  int v2; // eax
  int16_t v3; // cx
  int v4; // ebx
  int v5; // eax
  char v7; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v7 = a1;
  v1 = a1;
  v2 = sub_97B2D(a1);   /* wave 182: 0x97AE0 */
  v3 = v2;
  v4 = v2;
  v5 = (uint8_t*)players_197F98 + 3753 * v1;
  *(_BYTE *)(v5 + 1441) = v3;
  if ( (char)v3 > -1 )
  {
    *(_WORD *)(v5 + 3690) = stardate_192FD8;
    leaderTable_1930DC[v3].playerIndex = v7;
  }
  return v4;
}
// 192FD8: using guessed type int stardate_192FD8;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00097B2D) --------------------------------------------------------
int sub_97B2D( int a1)
{
  int v14; // ecx
  int v1; // ebx
  int16_t v2; // ax
  int16_t v3; // ax
  int v4; // eax
  int v5; // edi
  int v6; // edx
  int16_t v7; // si
  int16_t v8; // dx
  int16_t v9; // dx
  char v10; // bl
  int16_t v11; // [esp+4h] [ebp-Ch]
  int16_t v12; // [esp+8h] [ebp-8h]
  int16_t v13; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  v2 = CountPlayerShipOfficers_9776C(a1);   /* wave 182: 0x97B3B */
  v13 = v2;
  v3 = CountPlayerColonyLeaders_977AF(v1);
  v12 = v3;
  v4 = numPlayers_199998 + sub_64395() / 5 + 10;
  v5 = 0;
  v6 = 3753 * v1 + (uint8_t*)players_197F98;
  v7 = 0;
  if ( *(_BYTE *)(v6 + 2227) )
  {
    LOWORD(v4) = v4 + 10;
  }
  else if ( *(_BYTE *)(v6 + 2226) )
  {
    LOWORD(v4) = (int16_t)v4 / 2;
  }
  if ( (int16_t)v4 >= 67 )
    v8 = 67;
  else
    v8 = v4;
  v11 = v8;
  v14 = -1;   /* 0x97B63 mov ecx, 0FFFFFFFFh */
  while ( 1 )
  {
    v9 = Random_1247A0(v11) - 1;
    v10 = 0;
    if ( !leaderTable_1930DC[v9].type && v13 < 4 || leaderTable_1930DC[v9].type == 1 && v12 < 4 )
      v10 = 1;
    if ( v10 && sub_97C2D(v9) )
    {
      v7 = 1;
      v14 = v9;   /* 0x97C15 mov ecx, edx */
    }
    if ( (int16_t)++v5 > 100 )
      v7 = 1;
    /* wave 182: JUMPOUT(0x947FE) is `mov eax, ecx` + epilogue; as a no-op
       it made this loop endless (the port hung on the third TURN) */
    if ( v7 )
      return v14;
  }
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00097C2D) --------------------------------------------------------
_BOOL1 sub_97C2D( int a1)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = leaders_1930DC + 59 * a1;
  return *(char *)(v2 + 58) == -1 && a1 != 65 && a1 != 66 && *(char *)(v2 + 57) == -1;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00097C64) --------------------------------------------------------
int sub_97C64( int a1, int a2, int a3)
{
  int v4; // eax
  int v5 = 0; // eax
  int v6; // edi
  int v7; // eax
  int16_t v8; // ax
  int v9; // eax
  int result; // eax
  int v11; // eax
  int v12; // eax
  int16_t v13; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = leaders_1930DC + 59 * a2;
  if ( *(char *)(v4 + 58) == -1 )
  {
    LOWORD(v5) = GetLeaderLevel_93D4B(*(_WORD *)(v4 + 36), 0);
    if ( (int16_t)v5 <= 5 )
      v5 = (int16_t)v5;
    else
      v5 = 5;
  }
  else
  {
    v5 = GetLeaderLevelForPlayer_94951(a2);
  }
  v6 = v5;
  v7 = 59 * a2 + leaders_1930DC;
  *(_WORD *)(v7 + 36) += a3;
  if ( *(int16_t *)(v7 + 36) <= 30000 )
    v8 = *(_WORD *)(v7 + 36);
  else
    v8 = 30000;
  v13 = v8;
  v9 = 59 * a2 + leaders_1930DC;
  *(_WORD *)(v9 + 36) = v13;
  if ( *(char *)(v9 + 58) == -1 )
  {
    LOWORD(result) = GetLeaderLevel_93D4B(*(_WORD *)(v9 + 36), 0);
    if ( (int16_t)result <= 5 )
      result = (int16_t)result;
    else
      result = 5;
  }
  else
  {
    result = GetLeaderLevelForPlayer_94951(a2);
  }
  if ( (_WORD)result != (_WORD)v6 )
  {
    v11 = leaders_1930DC + 59 * a2;
    if ( *(_BYTE *)(v11 + 35) == 1 )
    {
      v12 = *(int16_t *)(v11 + 53);
      if ( v12 != -1 )
        RecalcPlayerColoniesAtStar_E2AB1(v12, a1, v6);
    }
    result = leaders_1930DC;
    leaderTable_1930DC[a2].displayLevelUp = 1;
  }
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00097D59) --------------------------------------------------------
void LocateLeader_97D59( int a1, int16_t *a2, char *a3)
{
  int v4 = 0; // edx
  int v5; // eax
  int16_t v6; // bx
  uint16_t v7; // ax
  char *v8; // edi
  char v9; // al
  int16_t *v10; // eax
  int v11; // edx
  char *v12; // edi
  char v13; // al
  int16_t *v14; // eax
  int16_t *v15; // eax
  char *v16; // edi
  char v17; // al
  _BOOL1 v18; // cl
  _BOOL1 v19; // cl
  uint16_t v20; // dx
  _BYTE *v21; // eax
  int v22; // [esp-8h] [ebp-56h]
  char *v23; // [esp-8h] [ebp-56h]
  char *v24; // [esp-8h] [ebp-56h]
  int v25; // [esp-4h] [ebp-52h]
  int16_t *v26; // [esp-4h] [ebp-52h]
  int v27; // [esp-4h] [ebp-52h]
  int v28; // [esp-4h] [ebp-52h]
  int16_t v29; // [esp+0h] [ebp-4Eh]
  char v30[200]; // [esp+4h] [ebp-4Ah] BYREF
  _BYTE v31[200]; // [esp+CCh] [ebp+7Eh] BYREF
  _BYTE v32[200]; // [esp+194h] [ebp+146h] BYREF
  int v33; // [esp+25Ch] [ebp+20Eh]

  v29 = a1;   /* wave 181: v29 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  HIWORD(v4) = HIWORD(leaders_1930DC);
  v5 = leaders_1930DC + 59 * a1;
  LOWORD(v4) = *(uint8_t *)(v5 + 35);
  v6 = *(_WORD *)(v5 + 53);
  v32[0] = 0;
  v33 = v4;
  v31[0] = 0;
  if ( v6 == -1 )
  {
    if ( *(_BYTE *)(v5 + 57) )
      v7 = 274;
    else
      v7 = 273;
    v8 = v30;
    a3 = GetHString_7A990(v7);
    do
    {
      v9 = *a3++;
      *v8++ = v9;
    }
    while ( v9 );
    a2 = (int16_t *)v30;
    v10 = FormatLeaderTitle_97588(a1, 0);
    sprintf(v32, v30, v10);
  }
  if ( !v32[0] )
  {
    if ( (_WORD)v33 )
    {
      word_19C540 = DecodeShipLocation_78E07(v6);
      v19 = word_19C540 != word_19C53E;
      word_19C53E = word_19C540;
      if ( v19 )
      {
        v28 = ((uint8_t*)stars_19306C) + 113 * word_19C540;
        v24 = GetHString_7A990(0x116u);
        sprintf(v31, v24, v28);
      }
    }
    else
    {
      v11 = 129 * v6;
      if ( *(_BYTE *)(v11 + ((uint8_t*)ships_197F9C) + 100) == 4 )
      {
        v6 = DecodeShipLocation_78E07(*(int16_t *)(v11 + ((uint8_t*)ships_197F9C) + 101));
        v12 = v30;
        a3 = GetHString_7A990(0x113u);
        do
        {
          v13 = *a3++;
          *v12++ = v13;
        }
        while ( v13 );
        a2 = (int16_t *)v30;
        v25 = 113 * v6 + ((uint8_t*)stars_19306C);
        v22 = ((uint8_t*)ships_197F9C) + v11;
        v14 = FormatLeaderTitle_97588(v29, 0);
        sprintf(v32, v30, v14, v22, v25);
      }
      else
      {
        v15 = (int16_t *)(intptr_t)sub_78B0E(v6);   /* wave 184: 97E75 mov edi, eax */
        a2 = v15;
        if ( (int16_t)v15 == -1 )
        {
          v16 = v30;
          a3 = GetHString_7A990(0x114u);
          do
          {
            v17 = *a3++;
            *v16++ = v17;
          }
          while ( v17 );
          a2 = (int16_t *)v30;
          v26 = FormatLeaderTitle_97588(v29, 0);
          sprintf(v32, v30, v26);
        }
        else
        {
          v18 = (_WORD)v15 != (uint16_t)word_1999D8;
          word_1999D8 = (int16_t)v15;
          if ( g_orion150 )   /* 1.50 097EBF: sub_1E3403 */
            Hook150_1E33D1();
          word_19C53C = v6;
          if ( v18 )
          {
            v27 = ((uint8_t*)ships_197F9C) + 129 * v6;
            v23 = GetHString_7A990(0x115u);
            sprintf(v31, v23, v27);
          }
        }
      }
    }
  }
  if ( v32[0] )
  {
    v20 = 3;
    v21 = v32;
  }
  else
  {
    if ( !v31[0] )
      goto LABEL_30;
    if ( difficulty_199CB0 )
      byte_199F09 = 15;
    else
      byte_199F09 = 0;
    v20 = 5;
    v21 = v31;
  }
  ShowLeaderDialog_94B3A((int)v21, v20, v6, a2, (int16_t)a3);
LABEL_30:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92E6C je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;
// 1999D8: using guessed type int16_t word_1999D8;
// 199CB0: using guessed type char difficulty_199CB0;
// 199F09: using guessed type char byte_199F09;
// 19C53C: using guessed type int16_t word_19C53C;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C540: using guessed type int16_t word_19C540;


//----- (00097F8D) --------------------------------------------------------
/* wave 175: a4 = EAX, spilled by `push eax` into [ebp-10h] (v12). */
char sub_97F8D(int16_t *a1, int a2, int a3, int16_t a4)
{
  int16_t v4; // si
  char v5; // bl
  int16_t i; // dx
  int v7; // eax
  int16_t v8; // ax
  int v9; // eax
  int v10; // edx
  int16_t v12; // [esp+0h] [ebp-10h]
  char v14; // [esp+Ch] [ebp-4h]

  v12 = a4;   /* wave 175 */
  v4 = -1;
  v14 = 0;
  v5 = 0;
  *a1 = -1;
  for ( i = 0; i < 67 && !v5; ++i )
  {
    v7 = 59 * i + leaders_1930DC;
    if ( *(_BYTE *)(v7 + 57) == 5 )
    {
      LOWORD(a3) = *(_WORD *)(v7 + 53);
      if ( (_WORD)a3 == v12 )
      {
        if ( *(_BYTE *)(v7 + 35) )
          v8 = CountPlayerColonyLeaders_977AF(a2);   /* wave 182: 0x97FE7 */
        else
          v8 = CountPlayerShipOfficers_9776C(a2);   /* 0x97FDC */
        v5 = 1;
        *a1 = i;
        if ( v8 >= 4 )
        {
          v14 = 0;
          v4 = i;
        }
        else
        {
          v14 = 1;
        }
      }
    }
  }
  if ( v4 == -1 )
  {
    v9 = *a1;
    if ( v9 != -1 )
    {
      v10 = leaders_1930DC;
      leaderTable_1930DC[v9].playerIndex = a2;
      *(_WORD *)(v10 + 59 * *a1 + 53) = -1;
      sub_9718F(*a1, a2, 1, a3);
      UnassignLeader_944A3(*a1, a3);
    }
  }
  else
  {
    Hook150_1E31F3(v4);   /* 1.50 098015 */
  }
  return v14;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00098062) --------------------------------------------------------
int16_t TryHireLeader_98062( int a1)
{
  int v1; // ebx
  int16_t v2; // ax
  int16_t v3; // si
  uint8_t v4; // cl
  uint8_t v5; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  v2 = GetLeaderHireCost_97A2D(currentPlayer_19999C, a1);   /* 9807C */
  v3 = v2;
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  v4 = 0;
  if ( (uint8_t)leaderTable_1930DC[v1].status == 4 )
  {
    if ( v3 <= (uint32_t)players_197F98[currentPlayer_19999C].bc )
    {
      v5 = OfferLeaderHire_92D72(v1);   /* 980C7 mov cl, al */
      return v5;
    }
    else
    {
      ShowCannotAffordLeader_92CF8(v1, v3);
    }
  }
  else
  {
    ShowLeaderAlreadyHired_92C25(v1, leaders_1930DC, v1);
  }
  return v4;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000980DB) --------------------------------------------------------
int sub_980DB_131( int a1, int a2, _WORD *a3)
{
  int16_t v5; // ax
  int16_t v6; // dx
  int16_t v7; // ax
  int v8; // eax
  int v9; // eax
  int v10; // edi
  int v11; // eax
  _BOOL1 v13; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = sub_983B8((int16_t)a1);   /* wave 182: 0x980E6 cwde / call */
  v6 = v5;
  v13 = v5 == -1;
  v7 = CountPlayerShipOfficers_9776C(a1);   /* 0x980FF */
  if ( v7 >= 4 )
    v13 = 1;
  if ( v13 )
  {
    v8 = leaders_1930DC;
    *(_WORD *)(leaders_1930DC + 3888) = -1;
    *(_BYTE *)(v8 + 3893) = -1;
    *(_BYTE *)(v8 + 3892) = 6;
    ships_197F9C[v6].officer = -1;
  }
  else if ( v6 != -1 )
  {
    v9 = leaders_1930DC;
    *(_BYTE *)(leaders_1930DC + 3892) = 1;
    *(_WORD *)(v9 + 3888) = v6;
    *(_BYTE *)(v9 + 3893) = a1;
    sub_99223(65, a1);
  }
  v10 = 3753 * a1;
  v11 = v10 + (uint8_t*)players_197F98;
  *a3 = 0;
  if ( IsTechAvailable_E412B(v11, 0x2Fu) )
  {
    GivePlayerTech_E4204(v10 + (uint8_t*)players_197F98, 0x2Fu, v10);
    *(_WORD *)(a2 + 2 * (int16_t)(*a3)++) = 47;
  }
  sub_982B6(a1, 3, a2, a3);
  return Hook150_1E3A6B(a2, (uint16_t *)a3);   /* 1.50 981C7 */
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (000981D1) --------------------------------------------------------
char sub_981D1(char *a1, int a2, int a3)
{
  uint16_t v4; // ax
  char result; // al
  char *v6; // edi
  int16_t v7; // dx
  char *v8; // edi
  char *v9; // edi
  char *v10; // edi
  char *v11; // edi
  char *v12; // [esp-4h] [ebp-8h]

  if ( *(_BYTE *)(leaders_1930DC + 3892) == 6 )
    v4 = 37;
  else
    v4 = 38;
  strcpy(a1, GetHString_7A990(v4));
  v6 = a1;
  v7 = 0;
  while ( v7 < a3 )
  {
    v12 = v6;
    v8 = v6 - 1;
    do
      ++v8;
    while ( *v8 );
    strcpy(v8, byte_179B1D);
    v9 = v12 - 1;
    do
      ++v9;
    while ( *v9 );
    strcpy(v9, "^ ");
    v10 = v12 - 1;
    do
      ++v10;
    while ( *v10 );
    strcpy(v10, (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * *(int16_t *)(a2 + 2 * v7++)));
    v11 = v12 - 1;
    do
      ++v11;
    while ( *v11 );
    strcpy(v11, "\n");
    v6 = v12;
  }
  return result;
}
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00098282) --------------------------------------------------------
void sub_98282_131(int a1, int a2, int a3)
{
  char v3[500]; // [esp+0h] [ebp-1F4h] BYREF

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  if ( g_orion150 || a3 > 0 )   /* 1.50 98289: nop */
  {
    sub_981D1(v3, a2, a3);
    ShowMessageByType_7A25F(&byte_199F28, (int)v3, 0);
    word_19994C = 1;
  }
}
// 19994C: using guessed type int16_t word_19994C;
// 199F28: using guessed type char byte_199F28;


//----- (000982B6) --------------------------------------------------------
void sub_982B6(int a1, int a2, int a3, _WORD *a4)
{
  int16_t v5; // si
  unsigned int v6; // ebx
  _WORD v7[212]; // [esp+0h] [ebp-1B8h] BYREF
  int v8; // [esp+1A8h] [ebp-10h]
  int v9; // [esp+1ACh] [ebp-Ch]
  int v10; // [esp+1B0h] [ebp-8h]
  int v11; // [esp+1B4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v5 = a2;
  v11 = 0;
  memset(v7, -1, sizeof(v7));
  sub_98363(a1, (int)v7, (int16_t *)&v11);
  if ( a2 > (int16_t)v11 )
    v5 = v11;
  while ( v5 )
  {
    v6 = Random_1247A0((int16_t)v11) - 1;
    v8 = (int16_t)v7[v6];
    v9 = 3753 * (int16_t)a1;
    GivePlayerTech_E4204(v9 + (uint8_t*)players_197F98, v8, a1);
    *(_WORD *)(v10 + 2 * (int16_t)(*a4)++) = v8;
    --v11;
    --v5;
    v7[v6] = v7[(int16_t)v11];
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x97152 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00098363) --------------------------------------------------------
char sub_98363( int a1, int a2, int16_t *a3)
{
  int16_t i; // cx
  int v4 = 0; // eax

  *a3 = 0;
  for ( i = 0; i < 212; ++i )
  {
    LOWORD(v4) = *(int16_t *)((char *)&word_17E07F + 13 * i);
    if ( (_WORD)v4 == 74 )
    {
      LOBYTE(v4) = IsTechAvailable_E412B((uint8_t*)players_197F98 + 3753 * a1, i);
      if ( (_BYTE)v4 )
      {
        v4 = *a3;
        *(_WORD *)(a2 + 2 * v4) = i;
        ++*a3;
      }
    }
  }
  return v4;
}
// 17E07F: using guessed type int16_t word_17E07F;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000983B8) --------------------------------------------------------
int sub_983B8( int a1)
{
  int i; // ecx
  char v1; // [esp+0h] [ebp-72h]
  _WORD v2[66]; // [esp+4h] [ebp-6Eh] BYREF
  _BYTE v3[100]; // [esp+88h] [ebp+16h] BYREF
  int v4; // [esp+ECh] [ebp+7Ah]
  int v5; // [esp+F0h] [ebp+7Eh]

  a1 = (int8_t)a1;   /* eax spilled to var_F4 (byte ptr): read as a byte */
  v1 = a1;   /* wave 182: 0x983C1 push eax - var_F4, stored as the owner below */
  v5 = -1;
  for ( i = 0; (int16_t)i < numShips_199994 && (int16_t)v5 == -1; ++i )
  {
    if ( GetShipOwner_77FF5(i) == 9 )
      v5 = i;
  }
  v4 = (int16_t)v5;
  if ( (int16_t)v5 > -1 && (int16_t)v5 < numShips_199994 )
  {
    CreateAvengerDesign_58487((int)v3);
    memset(v2, 0, 129);
    qmemcpy(v2, v3, 0x63u);
    *(_WORD *)((char *)&v2[50] + 1) = 0;
    HIBYTE(v2[49]) = v1;
    HIBYTE(v2[46]) = v1;
    *(_WORD *)((char *)&v2[51] + 1) = *(_WORD *)(((uint8_t*)stars_19306C) + 15);
    *(_WORD *)((char *)&v2[52] + 1) = *(_WORD *)(((uint8_t*)stars_19306C) + 17);
    v2[58] = 65;
    LOBYTE(v2[50]) = 0;
    qmemcpy((void *)(129 * v4 + ((uint8_t*)ships_197F9C)), v2, 0x81u);
  }
  return v5;   /* wave 182: 0x98481 mov eax, [var_4] */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (00098489) --------------------------------------------------------
void sub_98489()
{
  int v0; // eax
  int16_t i; // bx
  int16_t v2; // si
  int16_t v3; // dx
  int16_t v4; // di
  int v5; // esi
  int16_t j; // ax
  int16_t v7; // dx
  int v8; // ebx
  int v9; // edx
  int v10; // eax
  int16_t k; // bx
  int16_t v12; // si
  int16_t v13; // ax
  int16_t v14; // di
  int16_t m; // ax
  int v16; // esi
  char v17; // cl
  int16_t v18; // bx
  int16_t v19; // di
  int v20; // ecx
  int v21; // edx
  _WORD v22[68]; // [esp+0h] [ebp-CCh]
  _BYTE v23[68]; // [esp+88h] [ebp-44h] BYREF

  memset(v23, 0, 67);
  v0 = 0;
  do
  {
    v22[(int16_t)v0] = v0;
    ++v0;
  }
  while ( (int16_t)v0 < 67 );
  for ( i = 0; i < 10; ++i )
  {
    v2 = Random_1247A0(0xAu) - 1;
    v3 = Random_1247A0(0xAu) - 1;
    if ( v2 != v3 )
    {
      v4 = v22[v2];
      v22[v2] = v22[v3];
      v22[v3] = v4;
    }
  }
  v5 = 0;
  for ( j = 0; j < numPlayers_199998; ++j )
  {
    if ( (uint8_t)players_197F98[j].traits[19] )
    {
      v7 = v22[(int16_t)v5];
      v8 = v7;
      ++v5;
      if ( v7 > -1 )
      {
        v9 = leaders_1930DC + 59 * v7;
        *(_BYTE *)(v9 + 57) = 4;
        *(_BYTE *)(v9 + 58) = j;
        v23[v8] = 1;
      }
    }
  }
  v10 = 0;
  do
  {
    v22[(int16_t)v10] = v10;
    ++v10;
  }
  while ( (int16_t)v10 < 67 );
  for ( k = 0; k < 25; ++k )
  {
    v12 = Random_1247A0(0x19u) - 1;
    v13 = Random_1247A0(0x19u) - 1;
    if ( v12 != v13 )
    {
      v14 = v22[v12];
      v22[v12] = v22[v13];
      v22[v13] = v14;
    }
  }
  for ( m = 0; m < numPlayers_199998; ++m )
  {
    if ( !(uint8_t)players_197F98[m].traits[19] )
    {
      v16 = 0;
      do
      {
        v17 = 0;
        v18 = 0;
        do
        {
          v19 = v22[v18];
          if ( v23[v19] )
            ++v18;
          else
            v17 = 1;
        }
        while ( !v17 );
        if ( v19 > -1 )
        {
          v20 = 59 * v19;
          v21 = leaders_1930DC;
          *(_BYTE *)(v20 + leaders_1930DC + 57) = 4;
          *(_BYTE *)(v20 + v21 + 58) = m;
          v23[v19] = 1;
        }
        ++v16;
      }
      while ( (int16_t)v16 < 2 );
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00098633) --------------------------------------------------------
void sub_98633(int a1)
{
  int16_t v1; // cx
  int16_t v2; // di
  int v3; // eax
  int16_t v4; // dx
  int16_t j; // si
  char v6; // al
  int16_t i; // si
  char v8; // al

  v1 = 0;
  while ( 1 )
  {
    v2 = *(_WORD *)(dword_193188 + 2 * v1);
    if ( v2 > -1 )
    {
      v3 = 59 * v2 + leaders_1930DC;
      v4 = *(char *)(v3 + 58);
      if ( *(_BYTE *)(v3 + 35) )
      {
        if ( *(_BYTE *)(v3 + 35) == 1 )
        {
          for ( i = 0; i < 54; ++i )
          {
            if ( byte_17D21D[18 * i] || !LeaderHasSkill_9467D(v4, v2, i) )
            {
              if ( byte_17D21D[18 * i] != 2 )
                continue;
              v8 = LeaderHasSkill2_9469E(v4, v2, i);   /* wave 182: 0x98701 */
              if ( !v8 )
                continue;
            }
            ++*(_WORD *)(a1 + 2 * v1);
          }
        }
      }
      else
      {
        for ( j = 0; j < 54; ++j )
        {
          if ( byte_17D21D[18 * j] || !LeaderHasSkill_9467D(v4, v2, j) )
          {
            if ( byte_17D21D[18 * j] != 1 )
              continue;
            v6 = LeaderHasSkill2_9469E(v4, v2, j);   /* wave 182: 0x986A7 */
            if ( !v6 )
              continue;
          }
          ++*(_WORD *)(a1 + 2 * v1);
        }
      }
    }
    if ( ++v1 >= 4 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
  }
}
// 1930DC: using guessed type int leaders_1930DC;
// 193188: using guessed type int dword_193188;


//----- (0009872C) --------------------------------------------------------
void sub_9872C()
{
  _BYTE v0[8]; // [esp+0h] [ebp-8h] BYREF

  memset(v0, 0, sizeof(v0));
  sub_98633((int)v0);
  if ( byte_199F1F == 1 )
    sub_6F95F((int)v0);
  else
    sub_6F9BD((int)v0, word_19992C);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19992C: using guessed type int16_t word_19992C;
// 199F1F: using guessed type char byte_199F1F;


//----- (00098771) --------------------------------------------------------
void sub_98771( int a1)
{
  int v2; // eax
  int16_t v3; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = leaders_1930DC + 59 * a1;
  v3 = *(_WORD *)(v2 + 53);
  if ( *(_BYTE *)(v2 + 35) )
  {
    if ( v3 > -1 && v3 < numStars_19999A )
      *(_BYTE *)(*(char *)(v2 + 58) + 113 * v3 + ((uint8_t*)stars_19306C) + 66) = -1;
  }
  else if ( v3 > -1 && v3 < numShips_199994 )
  {
    ships_197F9C[v3].officer = -1;
  }
  Hook150_1E31F3(a1);   /* 1.50 0987DC */
  sub_92E72();
  sub_93DF7();
  sub_9872C();
  byte_19C544 = -1;
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;
// 19999A: using guessed type int16_t numStars_19999A;
// 19C544: using guessed type char byte_19C544;


//----- (000987FB) --------------------------------------------------------
void AssignLeaderDialog_987FB(int a1, int a2, int a3)
{
  int16_t v3; // ax
  int16_t *v4; // edi
  char *v5; // esi
  char v6; // al
  int16_t *v7; // eax
  uint8_t v8; // al
  int v9; // edx
  int v10 = 0; // ebx
  int16_t *v11; // edi
  char *v12; // esi
  char v13; // al
  int16_t *v14; // eax
  int16_t *v15; // edi
  char v16; // al
  int16_t *v17; // eax
  char v18; // ah
  int v19; // edx
  int v20; // ecx
  int16_t *v21; // edi
  char *v22; // esi
  char v23; // al
  int16_t v24; // ax
  int16_t *v25; // edi
  char v26; // al
  int16_t *v27; // eax
  uint8_t v28; // al
  int v29; // edx
  int v30; // ebx
  int16_t *v31; // edi
  char *v32; // esi
  char v33; // al
  int16_t *v34; // eax
  int16_t *v35; // edi
  char v36; // al
  int16_t *v37; // eax
  int v38; // edx
  int v39; // eax
  int v40; // ecx
  int v41; // eax
  uint16_t v42; // ax
  int16_t *v43; // edi
  char *v44; // esi
  char v45; // al
  int16_t *v46; // eax
  int16_t *v47; // [esp-8h] [ebp-56h]
  int16_t *v48; // [esp-8h] [ebp-56h]
  int v49; // [esp-4h] [ebp-52h]
  int v50; // [esp-4h] [ebp-52h]
  int v51; // [esp-4h] [ebp-52h]
  int v52; // [esp-4h] [ebp-52h]
  int v53; // [esp-4h] [ebp-52h]
  int v54; // [esp-4h] [ebp-52h]
  int v55; // [esp-4h] [ebp-52h]
  int v56; // [esp-4h] [ebp-52h]
  int16_t v57; // [esp+0h] [ebp-4Eh]
  int16_t v58[100]; // [esp+4h] [ebp-4Ah] BYREF
  _BYTE v59[200]; // [esp+CCh] [ebp+7Eh] BYREF
  int v60; // [esp+194h] [ebp+146h]
  int v61; // [esp+198h] [ebp+14Ah]
  int v62; // [esp+19Ch] [ebp+14Eh]
  char v63; // [esp+1A0h] [ebp+152h]

  a1 = (int16_t)a1;   /* eax spilled to var_1A4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v57 = a1;   /* wave 181: v57 saved by the prologue (push eax) */
  if ( byte_199F1F )
  {
    v60 = a2;
    v30 = (int16_t)a2;
    v28 = sub_98F42(currentPlayer_19999C, v57, a2);
    v29 = 113 * (int16_t)a2;
    LOWORD(v30) = v28;
    if ( v28 )
    {
      v31 = v58;
      v32 = GetHString_7A990(0x118u);
      do
      {
        v33 = *v32++;
        *(_BYTE *)v31 = v33;
        v31 = (int16_t *)((char *)v31 + 1);
      }
      while ( v33 );
      if ( language_199CAE == 4 )
      {
        v53 = v29 + ((uint8_t*)stars_19306C);
        v34 = FormatLeaderTitle_97588(v57, 0);
        sprintf(v59, (char *)v58, v34, (int16_t)v30, v53);
      }
      else
      {
        v54 = v29 + ((uint8_t*)stars_19306C);
        v48 = FormatLeaderTitle_97588(v57, 0);
        sprintf(v59, (char *)v58, (int16_t)v30, v48, v54);
      }
    }
    else
    {
      v35 = v58;
      v32 = GetHString_7A990(0x119u);
      do
      {
        v36 = *v32++;
        *(_BYTE *)v35 = v36;
        v35 = (int16_t *)((char *)v35 + 1);
      }
      while ( v36 );
      v55 = v29 + ((uint8_t*)stars_19306C);
      v37 = FormatLeaderTitle_97588(v57, 0);
      sprintf(v59, (char *)v58, v37, v55);
    }
    v63 = ShowLeaderDialog_94B3A((int)v59, 1u, v30, v58, (int16_t)v32);
    if ( v63 )
    {
      v38 = 113 * (int16_t)v60;
      v39 = currentPlayer_19999C;
      v40 = currentPlayer_19999C + v38 + ((uint8_t*)stars_19306C);
      LOWORD(v39) = *(char *)(v40 + 66);
      v61 = v39;
      if ( (_WORD)v39 != v57 )
      {
        v41 = *(char *)(v40 + 66);
        if ( v41 != -1 )
        {
          if ( (int8_t)leaderTable_1930DC[v41].eta <= 0 )
            v42 = 283;
          else
            v42 = 282;
          v43 = v58;
          v44 = GetHString_7A990(v42);
          do
          {
            v45 = *v44++;
            *(_BYTE *)v43 = v45;
            v43 = (int16_t *)((char *)v43 + 1);
          }
          while ( v45 );
          v56 = v38 + ((uint8_t*)stars_19306C);
          v46 = FormatLeaderTitle_97588(v61, 1);
          sprintf(v59, (char *)v58, v46, v56);
          v63 = Hook150_1E3906((int)v59, 1u, v30, v58, (int16_t)v44, v61, (int16_t)v62);   /* 1.50 9893F */
        }
      }
    }
    if ( v63 )
      sub_98CEB((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C, 59 * v57 + leaders_1930DC, 113 * (int16_t)v60 + ((uint8_t*)stars_19306C), v30);
  }
  else
  {
    v62 = a2;
    v3 = GetShipOwner_77FF5(a2);
    if ( v3 == currentPlayer_19999C )
    {
      HIWORD(v10) = (int16_t)a2 >> 15;
      v8 = sub_98E4B(v3, v57, a2);
      v9 = 129 * (int16_t)a2;
      LOWORD(v10) = v8;
      if ( v8 )
      {
        v11 = v58;
        v12 = GetHString_7A990(0x118u);
        do
        {
          v13 = *v12++;
          *(_BYTE *)v11 = v13;
          v11 = (int16_t *)((char *)v11 + 1);
        }
        while ( v13 );
        if ( language_199CAE == 4 )
        {
          v49 = v9 + ((uint8_t*)ships_197F9C);
          v14 = FormatLeaderTitle_97588(v57, 0);
          sprintf(v59, (char *)v58, v14, (int16_t)v10, v49);
        }
        else
        {
          v50 = ((uint8_t*)ships_197F9C) + v9;
          v47 = FormatLeaderTitle_97588(v57, 0);
          sprintf(v59, (char *)v58, (int16_t)v10, v47, v50);
        }
      }
      else
      {
        v15 = v58;
        v12 = GetHString_7A990(0x119u);
        do
        {
          v16 = *v12++;
          *(_BYTE *)v15 = v16;
          v15 = (int16_t *)((char *)v15 + 1);
        }
        while ( v16 );
        v51 = v9 + ((uint8_t*)ships_197F9C);
        v17 = FormatLeaderTitle_97588(v57, 0);
        sprintf(v59, (char *)v58, v17, v51);
      }
      v18 = Hook150_1E3906((int)v59, 1u, v10, v58, (int16_t)v12, v57, -1);   /* 1.50 989F7: sub_1E3923 */
      if ( v18 )
      {
        v19 = 129 * (int16_t)v62;
        if ( *(int16_t *)(v19 + ((uint8_t*)ships_197F9C) + 116) != -1
          && !(g_orion150 && *(int16_t *)(v19 + ((uint8_t*)ships_197F9C) + 116) == v57) )   /* 1.50 098963: sub_1E38F4 */
        {
          v20 = *(int16_t *)(v19 + ((uint8_t*)ships_197F9C) + 116);
          if ( (int8_t)leaderTable_1930DC[v20].eta <= 0 )
          {
            v25 = v58;
            v22 = GetHString_7A990(0x11Bu);
            do
            {
              v26 = *v22++;
              *(_BYTE *)v25 = v26;
              v25 = (int16_t *)((char *)v25 + 1);
            }
            while ( v26 );
            v52 = v19 + ((uint8_t*)ships_197F9C);
            v24 = v20;
          }
          else
          {
            v21 = v58;
            v22 = GetHString_7A990(0x11Au);
            do
            {
              v23 = *v22++;
              *(_BYTE *)v21 = v23;
              v21 = (int16_t *)((char *)v21 + 1);
            }
            while ( v23 );
            v52 = ((uint8_t*)ships_197F9C) + v19;
            v24 = v20;
          }
          v27 = FormatLeaderTitle_97588(v24, 1);
          sprintf(v59, (char *)v58, v27, v52);
          v18 = ShowLeaderDialog_94B3A((int)v59, 1u, v10, v58, (int16_t)v22);
        }
      }
      if ( v18 )
      {
        sub_98DAD((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C, leaders_1930DC + 59 * v57, 129 * (int16_t)v62 + ((uint8_t*)ships_197F9C), v10);
        if ( g_orion150 )   /* 1.50 098A46: sub_1E393E - pusha / sub_1EA15B(the leader) / popa */
          sub_1EA15B((int16_t)v62);
      }
    }
    else
    {
      v4 = v58;
      v5 = GetHString_7A990(0x117u);
      do
      {
        v6 = *v5++;
        *(_BYTE *)v4 = v6;
        v4 = (int16_t *)((char *)v4 + 1);
      }
      while ( v6 );
      v7 = FormatLeaderTitle_97588(v57, 0);
      sprintf(v59, (char *)v58, v7);
      ShowLeaderDialog_94B3A((int)v59, 3u, a3, v58, (int16_t)v5);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x97739 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CAE: using guessed type char language_199CAE;
// 199F1F: using guessed type char byte_199F1F;


//----- (00098C23) --------------------------------------------------------
int sub_98C23(int a1, int a2, uint8_t* a3)
{
  char v4; // al

  v4 = sub_98E4B(((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753, (a2 - leaders_1930DC) / 59, (a3 - ((uint8_t*)ships_197F9C)) / 129);
  return sub_98DAD(a1, a2, a3, v4);
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;


//----- (00098C87) --------------------------------------------------------
char sub_98C87(int a1, int a2, uint8_t* a3)
{
  char v4; // al

  v4 = sub_98F42(((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753, (a2 - leaders_1930DC) / 59, (a3 - ((uint8_t*)stars_19306C)) / 113);
  return sub_98CEB(a1, a2, a3, v4);
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00098CEB) --------------------------------------------------------
char sub_98CEB(int a1, int a2, uint8_t* a3, int a4)
{
  int v5; // edx
  int v6; // eax
  int v7; // ecx
  int v8; // eax
  int v9; // ecx
  int v10; // eax
  char result; // al
  int16_t v12; // [esp+0h] [ebp-10h]
  int v13; // [esp+4h] [ebp-Ch]
  int16_t v15; // [esp+Ch] [ebp-4h]

  v12 = (a2 - leaders_1930DC) / 59;
  v13 = (a3 - ((uint8_t*)stars_19306C)) / 113;
  v5 = ((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753;
  v6 = a3 + (int16_t)v5;
  v7 = *(char *)(v6 + 66);
  if ( v7 > -1 && *(char *)(v6 + 66) < 67 )
  {
    v15 = *(char *)(v6 + 66);
    v8 = 59 * v7;
    v9 = leaders_1930DC;
    *(_BYTE *)(leaders_1930DC + v8 + 55) = 0;
    v10 = 59 * v15;
    *(_BYTE *)(v9 + v10 + 57) = 0;
    *(_WORD *)(v9 + v10 + 53) = -1;
  }
  if ( *(int16_t *)(a2 + 53) > -1 )
    *(_BYTE *)((int16_t)v5 + 113 * *(int16_t *)(a2 + 53) + ((uint8_t*)stars_19306C) + 66) = -1;
  *(_WORD *)(a2 + 53) = v13;
  *(_BYTE *)(a2 + 55) = a4;
  *(_BYTE *)(a2 + 57) = 1;
  result = v12;
  *(_BYTE *)((int16_t)v5 + a3 + 66) = v12;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00098DAD) --------------------------------------------------------
int sub_98DAD(int a1, int a2, uint8_t* a3, int a4)
{
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int result; // eax
  int v9; // [esp+0h] [ebp-8h]
  int v10; // [esp+4h] [ebp-4h]

  v9 = (a2 - leaders_1930DC) / 59;
  v10 = (a3 - ((uint8_t*)ships_197F9C)) / 129;
  v5 = *(int16_t *)(a3 + 116);
  if ( v5 > -1 && *(int16_t *)(a3 + 116) < 67 )
  {
    v6 = 59 * v5;
    v7 = leaders_1930DC;
    *(_BYTE *)(v6 + leaders_1930DC + 57) = 0;
    *(_WORD *)(59 * *(int16_t *)(a3 + 116) + v7 + 53) = -1;
    *(_BYTE *)(59 * *(int16_t *)(a3 + 116) + v7 + 55) = 0;
  }
  if ( *(int16_t *)(a2 + 53) > -1 )
    ships_197F9C[*(int16_t *)(a2 + 53)].officer = -1;
  *(_BYTE *)(a2 + 57) = 1;
  *(_BYTE *)(a2 + 55) = a4;
  *(_WORD *)(a2 + 53) = v10;
  result = v9;
  *(_WORD *)(a3 + 116) = v9;
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (00098E4B) --------------------------------------------------------
char sub_98E4B( int a1, int a2, int a3)
{
  int16_t v4; // si
  _BOOL1 v5; // dl
  int16_t v6; // ax
  int v7; // eax
  int v8; // eax
  int16_t v11; // [esp+8h] [ebp-8h]

  a1 = (int16_t)a1;   /* eax spilled to var_10 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = a3;
  LOBYTE(a3) = 5;
  v5 = 0;
  if ( dword_19C4C8 )
    v6 = *(_WORD *)(dword_19C4C8 + 5 * a2 + 1);
  else
    v6 = DecodeShipLocation_78E07(leaderTable_1930DC[a2].location);
  v11 = planets_1930D4[(int16_t)players_197F98[a1].homePlayerId].star;
  if ( v6 != -1 )
    v5 = sub_97287(v6, v4);
  if ( dword_19C4C8 )
  {
    v7 = dword_19C4C8 + 5 * a2;
    if ( *(_BYTE *)v7 && *(_BYTE *)v7 != 4 )
    {
      if ( v5 )
        return *(_WORD *)(v7 + 3);
    }
    else
    {
      v8 = ((uint8_t*)ships_197F9C) + 129 * v4;
      if ( *(_WORD *)(v8 + 101) == v11 || (uint16_t)FindStarAt_7A3E3(*(_WORD *)(v8 + 103), *(_WORD *)(v8 + 105)) == v11 )
        goto LABEL_15;
    }
  }
  else if ( v5 )
  {
LABEL_15:
    LOBYTE(a3) = 0;
  }
  return a3;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19C4C8: using guessed type int dword_19C4C8;


//----- (00098F42) --------------------------------------------------------
char sub_98F42( int a1, int a2, int a3)
{
  int16_t v3; // cx
  int16_t v4; // si
  int16_t v5; // di
  int v6; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a3;
  LOBYTE(a3) = 5;
  v4 = planets_1930D4[(int16_t)players_197F98[a1].homePlayerId].star;
  if ( dword_19C4C8 )
    v5 = *(_WORD *)(dword_19C4C8 + 5 * a2 + 1);
  else
    v5 = (uint16_t)leaderTable_1930DC[a2].location;
  if ( dword_19C4C8 )
  {
    v6 = 5 * a2 + dword_19C4C8;
    if ( *(_BYTE *)v6 && *(_BYTE *)v6 != 4 )
    {
      if ( v5 == v3 )
        return *(_WORD *)(v6 + 3);
    }
    else if ( v3 == v4 )
    {
LABEL_13:
      LOBYTE(a3) = 0;
    }
  }
  else if ( v3 == v4 && !(uint8_t)leaderTable_1930DC[a2].status )
  {
    goto LABEL_13;
  }
  return a3;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19C4C8: using guessed type int dword_19C4C8;


//----- (00098FEE) --------------------------------------------------------
void sub_98FEE(int16_t *a1)
{
  char *v1; // eax
  int16_t v2; // ax
  int16_t v3; // cx
  int16_t v4; // bx
  int v5; // eax
  uint16_t v6; // ax
  int16_t *v7; // eax
  int16_t v8; // ax
  int16_t v9; // ax
  int16_t i; // ax
  int v11; // edx
  int16_t *v12; // eax
  int16_t *v13; // eax
  int v14; // [esp-4h] [ebp-4Eh]
  int v15; // [esp-4h] [ebp-4Eh]
  int v16; // [esp-4h] [ebp-4Eh]
  char v17[200]; // [esp+0h] [ebp-4Ah] BYREF
  _BYTE v18[200]; // [esp+C8h] [ebp+7Eh] BYREF
  char v19; // [esp+190h] [ebp+146h]

  v19 = 0;
  while ( 1 )
  {
    SetPageOff_124D41();
    DrawMainScreen_84E9D();
    CopyBackToOff_124E36();
    sub_124C08();
    v14 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 1;
    v1 = GetHString_7A990(0x11Cu);
    sprintf(v18, v1, v14);
    v2 = SliderPopup_C9EB0(0, 66, (int)v18, 0, a1, 0);
    v3 = v2;
    if ( !g_orion150 && v2 <= 0 )   /* 1.50 9905E: nop */
    {
      v19 = 1;
    }
    else
    {
      v4 = v2;
      v5 = leaders_1930DC + 59 * v2;
      if ( *(char *)(v5 + 57) != -1 )
      {
        v6 = 279;
LABEL_5:
        strcpy(v17, GetHString_7A990(v6));
        v7 = FormatLeaderTitle_97588(v4, 0);
        sprintf(v18, v17, v7);
        goto LABEL_6;
      }
      if ( *(_BYTE *)(v5 + 35) == 1 )
      {
        v8 = CountPlayerColonyLeaders_977AF(currentPlayer_19999C);   /* wave 182: 0x990D7 */
        if ( v8 == 4 )
        {
          v6 = 286;
          goto LABEL_5;
        }
      }
      else
      {
        v9 = CountPlayerShipOfficers_9776C(currentPlayer_19999C);   /* wave 182: 0x990F0 */
        if ( v9 == 4 )
        {
          v6 = 287;
          goto LABEL_5;
        }
      }
      for ( i = 0; i < numPlayers_199998; ++i )
      {
        v11 = 3753 * i;
        if ( *(char *)(v11 + (uint8_t*)players_197F98 + 1441) == v3 )
        {
          strcpy(v17, GetHString_7A990(0x120u));
          v15 = v11 + (uint8_t*)players_197F98 + 1;
          v12 = FormatLeaderTitle_97588(v3, 0);
          sprintf(v18, v17, v12, v15);
LABEL_6:
          ShowMessageByType_7A25F(&byte_199F28, (int)v18, 3);
LABEL_22:
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92E6C je epilog funkce */
        }
      }
      strcpy(v17, GetHString_7A990(0x132u));
      a1 = (int16_t *)v17;
      v16 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 1;
      v13 = FormatLeaderTitle_97588(v3, 1);
      sprintf(v18, v17, v13, v16);
      if ( (uint16_t)ShowMessageByType_7A25F(&byte_199F28, (int)v18, 1) )
      {
        v19 = 1;
        players_197F98[currentPlayer_19999C].unknown1420[21] = v3;
      }
    }
    if ( v19 )
    {
      word_19994C = 1;
      goto LABEL_22;
    }
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F28: using guessed type char byte_199F28;


//----- (00099223) --------------------------------------------------------
void sub_99223( int a1, int a2)
{
  int16_t v3; // ax
  int16_t v4; // si
  int v5; // edi
  int16_t i; // si
  unsigned int v7; // edi
  char v8; // al
  char v9; // al
  int v10; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a1 == 47 )
  {
    v3 = sub_93D0A(a2);
    v4 = 0;
    if ( (uint16_t)v3 < 3u )
    {
      if ( v3 == 1 )
        v4 = 42;
    }
    else if ( (uint16_t)v3 <= 3u )
    {
      v4 = 92;
    }
    else if ( (uint16_t)v3 >= 5u )
    {
      if ( (uint16_t)v3 <= 5u )
      {
        v4 = 65;
      }
      else if ( v3 == 7 )
      {
        v4 = 77;
      }
    }
    v5 = 3753 * a2;
    if ( IsTechAvailable_E412B(v5 + (uint8_t*)players_197F98, v4) )
      GivePlayerTech_E4204(v5 + (uint8_t*)players_197F98, v4, v5);
  }
  else
  {
    for ( i = 0; i < 3; ++i )
    {
      if ( *(_BYTE *)(i + 59 * a1 + leaders_1930DC + 46) )
      {
        v7 = *(uint8_t *)(i + 59 * a1 + leaders_1930DC + 46);
        v10 = 3753 * a2;
        if ( IsTechAvailable_E412B(v10 + (uint8_t*)players_197F98, v7) )
        {
          if ( g_orion150 && (int16_t)a1 == 65 )   /* 1.50 0992E8: sub_1E3A57 - word 1E39F8[i] */
            *(uint16_t *)Hook150_Ecode(0x1E39F8 + 2 * i) = (uint16_t)v7;
          GivePlayerTech_E4204(v10 + (uint8_t*)players_197F98, v7, v7);
        }
      }
    }
  }
  if ( !leaderTable_1930DC[a1].type )
  {
    /* wave 182: 0x99320 / 0x99332 (eax = player, edx = leader) */
    v8 = LeaderHasSkill2_9469E((int16_t)a2, (int16_t)a1, 18);
    v9 = v8 ? 0 : LeaderHasSkill2_9469E((int16_t)a2, (int16_t)a1, 19);
    if ( v8 || v9 )
      players_197F98[a2].galaxyCharted = 1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x941B5 je epilog funkce */
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0009935B) --------------------------------------------------------
int sub_9935B( int a1)
{
  int16_t v2; // cx
  int16_t v3; // di
  int16_t v4; // bx
  int v5; // [esp+0h] [ebp-Ch]
  int16_t v6; // [esp+4h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    v5 = 59 * v3;
    if ( *(char *)(v5 + leaders_1930DC + 58) != a1 || !IsLeaderActive_9773F(v3) )
      goto LABEL_11;
    v6 = 0;
    if ( (*(_DWORD *)(v5 + leaders_1930DC + 38) & dword_17D261) != 0 )
    {
      v4 = 4;
    }
    else
    {
      if ( (*(_DWORD *)(v5 + leaders_1930DC + 38) & dword_17D273) == 0 )
        goto LABEL_9;
      v4 = 5;
    }
    v6 = GetLeaderSkillValue_94BB2(a1, v3, v4);
LABEL_9:
    if ( v2 < v6 )
      v2 = v6;
LABEL_11:
    if ( ++v3 >= 67 )
      return v2;   /* wave 181: tail loc_947FE `mov     eax, ecx` */
  }
}
// 17D261: using guessed type int dword_17D261;
// 17D273: using guessed type int dword_17D273;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00099403) --------------------------------------------------------
int GetSkillDescLbxName_99403(_DWORD *a1)
{
  _DWORD *v1; // edi
  int result; // eax
  _DWORD *v3; // kr00_4
  char *v4; // esi
  _DWORD *v5; // edi
  char *v6; // esi

  v1 = a1;
  LOBYTE(a1) = language_199CAE;
  v3 = a1;
  result = (uint8_t)language_199CAE;
  switch ( language_199CAE )
  {
    case 1:
      v4 = aGerskllsLbx;
      break;
    case 2:
      v4 = aFreskllsLbx;
      break;
    case 3:
      v4 = aSpaskllsLbx;
      break;
    case 4:
      v4 = aItaskllsLbx;
      break;
    default:
      result = (int)v3;
      v4 = aSkildescLbx;
      break;
  }
  *v1 = *(_DWORD *)v4;
  v6 = v4 + 4;
  v5 = v1 + 1;
  *v5 = *(_DWORD *)v6;
  v6 += 4;
  *++v5 = *(_DWORD *)v6;
  *((_BYTE *)v5 + 4) = v6[4];
  return result;
}
// 199CAE: using guessed type char language_199CAE;


//----- (0009946D) --------------------------------------------------------
char sub_9946D( int a1, char *a2)
{
  char result; // al
  uint16_t v4; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  *a2 = 0;
  result = sub_8F8DC((uint8_t)leaderTable_1930DC[a1].title[0]);
  if ( result )
  {
    v4 = 390;
  }
  else
  {
    if ( a1 == 26 || a1 == 43 || a1 == 52 )
    {
      strcpy(a2, ", lo ");
      return result;
    }
    if ( a1 == 10 || a1 == 22 || a1 == 34 || a1 == 37 || a1 == 39 || a1 == 60 )
      result = 1;
    if ( result )
      v4 = 386;
    else
      v4 = 272;
  }
  strcpy(a2, GetHString_7A990(v4));
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00099522) --------------------------------------------------------
int sub_99522(int result, int a2)
{
  *(_WORD *)(result + 36) = 1;
  *(_WORD *)(result + 28) = a2;
  return result;
}


//----- (0009952D) --------------------------------------------------------
int16_t sub_9952D(int a1)
{
  if ( *(_WORD *)(a1 + 36) == 1 )
    return *(_WORD *)(a1 + 28);
  else
    return -1;
}


//----- (0009953F) --------------------------------------------------------
unsigned int sub_9953F(_WORD *a1, int a2)
{
  unsigned int result; // eax

  result = AddHiddenField_11438B(
             102 - *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 52) - 2,
             55 * a2 + 84 - *(_WORD *)(*(_DWORD *)(dword_19C598 + 52) + 2) - 2,
             100,
             55 * a2 + 82,
             &unk_179B78,
             0);
  *a1 = result;
  return result;
}
// 19C598: using guessed type int dword_19C598;


//----- (0009958B) --------------------------------------------------------
unsigned int sub_9958B(_WORD *a1, int a2)
{
  unsigned int result; // eax

  result = AddHiddenField_11438B(
             102,
             55 * a2 + 84 - *(_WORD *)(*(_DWORD *)(dword_19C598 + 52) + 2),
             *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 52) + 102,
             55 * a2 + 84,
             &unk_179B78,
             0);
  *a1 = result;
  return result;
}
// 19C598: using guessed type int dword_19C598;


//----- (000995D1) --------------------------------------------------------
void sub_995D1()
{
  int16_t v0; // ax
  _WORD *v1; // ecx
  int16_t v2; // ax
  _WORD *v3; // ecx
  int16_t v4; // ax
  _WORD *v5; // ecx
  int16_t v6; // dx
  int v7; // eax
  int16_t v8; // ax
  _WORD *v9; // ecx
  int16_t v10; // ax
  _WORD *v11; // ecx
  int16_t v12; // ax
  _WORD *v13; // ecx
  int16_t v14; // dx
  int v15; // eax
  int v16; // esi
  int v17; // eax
  int v18; // edx
  int16_t v19; // si
  int16_t v20; // di
  int v21; // ecx
  int16_t i; // di
  int v23; // esi
  int16_t v24; // dx
  int v25; // eax
  uint16_t v26; // ax
  _WORD *v27; // ecx
  uint16_t v28; // dx
  int v29; // eax
  uint16_t v30; // dx
  int v31; // eax
  int v32; // esi

  /* PORT (vlna 98): pole struktury `dword_19C598` drzi UKAZATELE ve
     CTYRBAJTOVYCH slotech (plni je `PlanetsScreen_9D252`: `*(_DWORD *)(dword_19C598 + 4) = v3`),
     takze cteni pres `**` by na x64 vzalo osm bajtu a horni pulku by melo ze
     sousedniho pole - presne tim padal PLANETS (`a4 = 0xFFFFFFFFFFFFFFFF` v
     InitPictureField_114FBA:5523). Vlna 97 opravila tvary se jmenem globalu, tady byly
     jeste dva pres MEZILOKALKU (`v7 = dword_19C598;`). */
  v0 = AddMultiButtonField_115383(441, 200, (int)&unk_179B78, (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 4), (int)&word_182306, 0, &unk_179B78, 41);
  v1 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 8);
  *(_WORD *)(dword_19C598 + 56) = v0;
  v2 = AddMultiButtonField_115383(501, 200, (int)&unk_179B78, v1, (int)&word_182306, 1, &unk_179B78, 41);
  v3 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 12);
  *(_WORD *)(dword_19C598 + 58) = v2;
  v4 = AddMultiButtonField_115383(567, 200, (int)&unk_179B78, v3, (int)&word_182306, 2, &unk_179B78, 41);
  v5 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 16);
  *(_WORD *)(dword_19C598 + 60) = v4;
  v6 = AddToggleButtonField_11523B(441, 266, (int)&unk_179B78, v5, (int)&word_18230E, a1_2, 41);
  v7 = dword_19C598;
  *(_WORD *)(dword_19C598 + 62) = v6;
  v8 = AddToggleButtonField_11523B(441, 289, (int)&unk_179B78, (_WORD *)(intptr_t)*(uint32_t *)(v7 + 20), (int)&word_182308, a2_2, 41);
  v9 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 24);
  *(_WORD *)(dword_19C598 + 64) = v8;
  v10 = AddToggleButtonField_11523B(441, 312, (int)&unk_179B78, v9, (int)&word_18230A, a3, 41);
  v11 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 28);
  *(_WORD *)(dword_19C598 + 66) = v10;
  v12 = AddToggleButtonField_11523B(441, 335, (int)&unk_179B78, v11, (int)&word_18230C, a4, 41);
  v13 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 32);
  *(_WORD *)(dword_19C598 + 68) = v12;
  v14 = AddToggleButtonField_11523B(441, 358, (int)&unk_179B78, v13, (int)&word_182310, a5, 41);
  v15 = dword_19C598;
  *(_WORD *)(dword_19C598 + 70) = v14;
  if ( byte_19C5EA )
    *(_WORD *)(dword_19C598 + 72) = AddHiddenField_11438B(454, 386, 609, 408, aC_4, 41);
  else
    *(_WORD *)(v15 + 72) = -1000;
  if ( byte_19C5E9 )
    *(_WORD *)(dword_19C598 + 74) = AddHiddenField_11438B(454, 413, 610, 437, aO_0, 41);
  else
    *(_WORD *)(dword_19C598 + 74) = -1000;
  v16 = 0;
  do
  {
    v17 = dword_19C598;
    v18 = 2 * (int16_t)v16;
    *(_WORD *)(v18 + dword_19C598 + 92) = -1000;
    ++v16;
    *(_WORD *)(v18 + v17 + 108) = -1000;
  }
  while ( (int16_t)v16 < 8 );
  v19 = 0;
  while ( 1 )
  {
    v20 = v19 + *(_WORD *)(dword_1975C4 + 12);
    if ( *(char *)(28 * v20 + dword_19C5A0 + 26) >= 0 )
    {
      v21 = 2 * v19;
      sub_9953F((_WORD *)(v21 + dword_19C598 + 92), v19);
      byte_199F09 = *(_BYTE *)(v21 + dword_19C598 + 92);
    }
    if ( *(char *)(dword_19C5A0 + 28 * v20 + 27) >= 0 )
      sub_9958B((_WORD *)(dword_19C598 + 108 + 2 * v19), v19);
    if ( ++v19 >= 8 )
    {
      for ( i = 0; i < 8; ++i )
      {
        v23 = i;
        v24 = AddHiddenField_11438B(18, word_1822B8[i] + 36, 414, word_1822B8[i] + 86, &unk_179B78, 41);
        v25 = dword_19C598;
        *(_WORD *)(dword_19C598 + 2 * v23 + 76) = v24;
      }
      v26 = (uint16_t)AddButtonField_1151B0(422, 16, (int)&unk_179B78, (_WORD *)(intptr_t)*(uint32_t *)(v25 + 36), asc_179B87, 40);
      v27 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 40);
      *(_WORD *)(dword_19C598 + 124) = v26;
      v28 = (uint16_t)AddButtonField_1151B0(421, 448, (int)&unk_179B78, v27, &off_179B89, 40);
      v29 = dword_19C598 + 130;
      *(_WORD *)(dword_19C598 + 126) = v28;
      sub_999BF(v29);
      sub_99981();
      v30 = (uint16_t)AddButtonField_1151B0(
                                454,
                                440,
                                (int)&unk_179B78,
                                (_WORD *)(intptr_t)*(uint32_t *)(dword_19C598 + 44),
                                (_BYTE *)&off_179B89 + 2,
                                40);
      v31 = dword_19C598;
      *(_WORD *)(dword_19C598 + 128) = v30;
      v32 = dword_1975C4;
      *(_WORD *)(dword_1975C4 + 16) = *(_WORD *)(v31 + 124);
      *(_WORD *)(v32 + 18) = *(_WORD *)(v31 + 126);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A69 je epilog funkce */
    }
  }
}
// 179B89: using guessed type _UNKNOWN *off_179B89;
// 1822B8: using guessed type int16_t word_1822B8[];
// 182306: using guessed type int16_t word_182306;
// 182308: using guessed type int16_t word_182308;
// 18230A: using guessed type int16_t word_18230A;
// 18230C: using guessed type int16_t word_18230C;
// 18230E: using guessed type void (*off_18230E)();
// 1975C4: using guessed type int dword_1975C4;
// 199F09: using guessed type char byte_199F09;
// 19C598: using guessed type int dword_19C598;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5E9: using guessed type char byte_19C5E9;
// 19C5EA: using guessed type char byte_19C5EA;


//----- (00099981) --------------------------------------------------------
unsigned int sub_99981()
{
  unsigned int result; // eax

  result = sub_115478(418, 37, 0, 407, 0, 407, 15, 407, dword_1975C4, &unk_179B78, 0);
  word_19C5AE = result;
  return result;
}
// 1975C4: using guessed type int dword_1975C4;
// 19C5AE: using guessed type int16_t word_19C5AE;


//----- (000999BF) --------------------------------------------------------
int sub_999BF(int a1)
{
  int v2; // esi
  int result; // eax
  int16_t i; // si
  int16_t v5; // dx
  int v6; // [esp+4h] [ebp-18h] BYREF
  int v7; // [esp+8h] [ebp-14h] BYREF
  int v8; // [esp+Ch] [ebp-10h]
  int v9; // [esp+10h] [ebp-Ch]
  int v10; // [esp+14h] [ebp-8h]
  int v11; // [esp+18h] [ebp-4h]

  v9 = 0;
  v10 = 0;
  v8 = 0;
  v11 = 5;
  v2 = 0;
  do
  {
    result = (int16_t)v2++;
    *(_WORD *)(a1 + 2 * result) = -1000;
  }
  while ( (int16_t)v2 < 72 );
  for ( i = 0; i < numStars_19999A; ++i )
  {
    sub_911D5(i, 443, 17, 180, 116, v9, v10, v8, &v6, &v7);
    v5 = AddHiddenField_11438B(v6, v7, v11 + v6, v11 + v7, &unk_179B78, 41);
    result = i;
    *(_WORD *)(a1 + 2 * result) = v5;
  }
  return result;
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00099A6F) --------------------------------------------------------
int sub_99A6F()
{
  dword_19C5A0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 10080);
  memset(dword_19C5A0, -1, 10080);
  dword_19C598 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 277);
  memset(dword_19C598, 0, 277);
  dword_19C5A4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 4000);
  memset(dword_19C5A4, -1, 4000);
  dword_1975C4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 29);
  return memset(dword_1975C4, 0, 29);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 1975C4: using guessed type int dword_1975C4;
// 19C598: using guessed type int dword_19C598;
// 19C5A0: using guessed type int dword_19C5A0;
// 19C5A4: using guessed type int dword_19C5A4;


//----- (00099AFA) --------------------------------------------------------
void sub_99AFA()
{
  int16_t v0; // si
  int16_t v1; // cx
  int16_t v2; // ax
  int16_t v3; // bx
  int16_t v4; // di
  int v5; // eax
  int v6; // edx
  _BOOL1 v7; // al
  int16_t v8; // ax
  int v10; // eax
  int v11; // edx
  _BOOL1 v12; // al
  int16_t v13; // ax
  int16_t v15; // [esp+4h] [ebp-1Ch]
  _BOOL1 v16; // [esp+Ch] [ebp-14h]
  _BOOL1 v17; // [esp+10h] [ebp-10h]
  _BOOL1 v18; // [esp+14h] [ebp-Ch]
  _BOOL1 v19; // [esp+18h] [ebp-8h]
  _BOOL1 v20; // [esp+1Ch] [ebp-4h]

  word_19C5B0 = 0;
  memset(dword_19C5A4, -1, 4000);
  v0 = 0;
  memset(byte_19C54C, 0, sizeof(byte_19C54C));
  byte_19C5EA = 0;
  byte_19C5E9 = 0;
  while ( v0 < numFleetHeads_199A02 )
  {
    v1 = fleetHeads_192248[v0];
    if ( sub_7843D(currentPlayer_19999C, ((uint8_t*)ships_197F9C) + 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * v1)) && v1 != -1 )
    {
      v20 = 0;
      while ( !v20 )
      {
        v2 = sub_78800(v1);   /* vlna 147: asm `mov ebx, eax` */
        *(_WORD *)(dword_19C5A4 + 8 * word_19C5B0 + 4) = v2;
        v3 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v1);
        v4 = GetShipOwner_77FF5(v3);
        v5 = 129 * v3 + ((uint8_t*)ships_197F9C);
        v15 = *(char *)(v5 + 100);
        if ( *(_BYTE *)(v5 + 17) == 1 && v4 == currentPlayer_19999C && *(char *)(v5 + 100) < 3 )
        {
          *(_WORD *)(dword_19C5A4 + 8 * word_19C5B0) = v3;
          v6 = v5;
          v7 = *(int16_t *)(v5 + 101) > -1 && *(int16_t *)(v5 + 101) < 500;
          v18 = v7;
          v16 = *(int16_t *)(v6 + 101) >= 1000 && *(int16_t *)(v6 + 101) < 1500;
          v8 = sub_9952D(v6);
          if ( v18 || v16 && v8 == -1 )
          {
            byte_19C5EA = 1;
            sub_9B7F1(word_19C5B0, v3);
            *(_BYTE *)(8 * word_19C5B0 + dword_19C5A4 + 6) = 1;
          }
          else
          {
            *(_BYTE *)(dword_19C5A4 + 8 * word_19C5B0 + 6) = 0;
          }
        }
        else
        {
          v10 = 129 * v3 + ((uint8_t*)ships_197F9C);
          if ( *(_BYTE *)(v10 + 17) == 4 && v4 == currentPlayer_19999C && v15 < 3 )
          {
            *(_WORD *)(dword_19C5A4 + 8 * word_19C5B0 + 2) = v3;
            v11 = v10;
            v12 = *(int16_t *)(v10 + 101) > -1 && *(int16_t *)(v10 + 101) < 500;
            v19 = v12;
            v17 = *(int16_t *)(v11 + 101) >= 1000 && *(int16_t *)(v11 + 101) < 1500;
            v13 = sub_9952D(v11);
            if ( v19 || v17 && v13 == -1 )
            {
              byte_19C5E9 = 1;
              sub_9B998(word_19C5B0, v3);
              *(_BYTE *)(8 * word_19C5B0 + dword_19C5A4 + 7) = 1;
            }
            else
            {
              *(_BYTE *)(8 * word_19C5B0 + dword_19C5A4 + 7) = 0;
            }
          }
        }
        ++word_19C5B0;
        if ( byte_19C5EA && byte_19C5E9 )
          v20 = 1;
        if ( !v20 )
        {
          v1 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v1);
          v20 = v1 == -1;
        }
      }
    }
    ++v0;
  }
  sub_9CFA8();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;
// 19C5A4: using guessed type int dword_19C5A4;
// 19C5B0: using guessed type int16_t word_19C5B0;
// 19C5E9: using guessed type char byte_19C5E9;
// 19C5EA: using guessed type char byte_19C5EA;


//----- (00099E07) --------------------------------------------------------
void sub_99E07()
{
  char v0; // ch
  int16_t i; // bx
  _BOOL1 v2; // cl
  int16_t v3; // si
  int v4; // edi
  char v5; // dl
  int v6; // eax
  int v7; // eax
  int16_t v8; // [esp+0h] [ebp-8h]

  v0 = 0;
  for ( i = 0; i < numFleetHeads_199A02 && !v0; ++i )
  {
    v2 = 0;
    v3 = fleetHeads_192248[i];
    while ( !v2 )
    {
      v4 = 129 * *(int16_t *)((char *)&shipList_1975D4 + 5 * v3);
      v8 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v3);
      v5 = sub_7843D(currentPlayer_19999C, v4 + ((uint8_t*)ships_197F9C));
      v6 = v4 + ((uint8_t*)ships_197F9C);
      if ( *(_BYTE *)(v4 + ((uint8_t*)ships_197F9C) + 17) == 1 && v5 && *(_BYTE *)(v6 + 100) != 1 && sub_9BB95((_WORD *)v6) )
      {
        byte_19C5E0 = 1;
        byte_19C5EA = 1;
      }
      v7 = ((uint8_t*)ships_197F9C) + 129 * v8;
      if ( *(_BYTE *)(v7 + 17) == 4 && v5 && *(_BYTE *)(v7 + 100) != 1 && sub_9BB95((_WORD *)v7) )
      {
        byte_19C5E2 = 1;
        byte_19C5EA = 1;
      }
      if ( byte_19C5EA && byte_19C5E9 )
      {
        v2 = 1;
        v0 = 1;
      }
      if ( !v2 )
      {
        v3 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v3);
        v2 = v3 == -1;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;
// 19C5E0: using guessed type char byte_19C5E0;
// 19C5E2: using guessed type char byte_19C5E2;
// 19C5E9: using guessed type char byte_19C5E9;
// 19C5EA: using guessed type char byte_19C5EA;


//----- (00099F38) --------------------------------------------------------
char sub_99F38(char *a1, _BYTE *a2, unsigned int a3, _BYTE *a4)
{
  char *v4; // edi
  int16_t v5; // dx
  char v6; // bl
  int16_t v7; // ax
  int16_t v8; // bx
  int16_t v9; // dx

  if ( (int16_t)a1 == -1 )
  {
    if ( a3 )
    {
      if ( a3 <= 1u )
      {
        byte_199F34 = 66;
        v8 = 255;
        goto LABEL_15;
      }
      if ( a3 == 2 )
      {
        byte_199F34 = 64;
        v8 = 138;
        v9 = 0;
        goto LABEL_18;
      }
    }
    byte_199F34 = 67;
    v8 = 65;
LABEL_15:
    v9 = 64;
LABEL_18:
    qmemcpy(a2, BuildColorRamp_8E5C5(4u, v9, v8), 8u);
    LOBYTE(a1) = a2[1];
    *a4 = (_BYTE)a1;
    return (char)a1;
  }
  LOBYTE(a1) = 6 * players_197F98[(int16_t)a1].color - 49;
  *a4 = (_BYTE)a1;
  if ( a3 )
  {
    if ( a3 <= 1u )
    {
      byte_199F34 = (_BYTE)a1 + 3;
      v4 = a2;
      v7 = (uint8_t)*a4 + 5;
    }
    else
    {
      if ( a3 != 2 )
        return (char)a1;
      byte_199F34 = (_BYTE)a1 + 1;
      v4 = a2;
      v7 = (uint8_t)*a4 + 3;
    }
    v5 = (uint8_t)*a4;
  }
  else
  {
    v4 = a2;
    v5 = (uint8_t)*a4;
    v6 = (_BYTE)a1 + 2;
    v7 = (uint8_t)a1 + 4;
    byte_199F34 = v6;
  }
  a1 = BuildColorRamp_8E5C5(4u, v5, v7);
  qmemcpy(v4, a1, 8u);
  return (char)a1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F34: using guessed type char byte_199F34;


//----- (0009A04B) --------------------------------------------------------
char sub_9A04B(char *a1, _BYTE *a2, unsigned int a3)
{
  _BYTE v4[4]; // [esp+0h] [ebp-4h] BYREF

  a1 = (char *)(int16_t)a1;
  if ( (int16_t)a1 != -1 )
    a1 = (char *)(int8_t)colonies_192B18[(int16_t)a1].owner;
  return sub_99F38(a1, a2, a3, v4);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (0009A07B) --------------------------------------------------------
char sub_9A07B()
{
  int16_t v0; // ax

  sub_99AFA();
  LOBYTE(v0) = dword_1975C4;
  byte_19C5E0 = 0;
  byte_19C5E2 = 0;
  if ( *(int16_t *)(dword_1975C4 + 8) > 0 )
  {
    v0 = IsEvent9Active_233FA();
    if ( !v0 )
    {
      if ( byte_19C5E9 && sub_9B281() )
      {
        word_19C5AC = 0;
        LOBYTE(v0) = byte_19C5E9;
        byte_19C5E0 = 2;
        if ( byte_19C5E9 )
          byte_19C5E2 = 1;
      }
      else if ( !byte_19C5EA || (LOBYTE(v0) = sub_9B7EB(), (_BYTE)v0) )
      {
        LOBYTE(v0) = byte_19C5EA;
        if ( !byte_19C5EA )
        {
          LOBYTE(v0) = sub_9B7EB();
          if ( (_BYTE)v0 )
          {
            word_19C5AC = 1;
            byte_19C5E2 = 2;
          }
        }
      }
      else
      {
        word_19C5AC = 0;
        byte_19C5E0 = 2;
      }
    }
  }
  return v0;
}
// 1975C4: using guessed type int dword_1975C4;
// 19C5AC: using guessed type int16_t word_19C5AC;
// 19C5E0: using guessed type char byte_19C5E0;
// 19C5E2: using guessed type char byte_19C5E2;
// 19C5E9: using guessed type char byte_19C5E9;
// 19C5EA: using guessed type char byte_19C5EA;


//----- (0009A125) --------------------------------------------------------
void sub_9A125()
{
  int v0; // ebx
  int16_t v1; // ax
  int16_t i; // si
  int v3; // eax
  int16_t *v4; // ebx
  int v5; // eax
  int16_t v6; // [esp+4h] [ebp-4h]

  v0 = *(int16_t *)(dword_1975C4 + 12);
  v1 = v0 + 8;
  if ( v0 + 8 > v0 + *(int16_t *)(dword_1975C4 + 8) )
    v1 = v0 + *(_WORD *)(dword_1975C4 + 8);
  v6 = v1;
  for ( i = 0; ; ++i )
  {
    v5 = *(int16_t *)(dword_1975C4 + 12);
    if ( i >= v6 - v5 )
      break;
    v3 = *(int16_t *)(dword_19C5A0 + 28 * (i + v5) + 10);
    if ( v3 != -1 )
    {
      /* vlna 98: tabulka `dword_19C594` drzi ukazatele ve CTYRBAJTOVYCH slotech
         (nasobi se 4), cteni pres `**` by vzalo osm bajtu - viz vlna 97. */
      v4 = (int16_t *)(intptr_t)*(uint32_t *)(dword_19C594
                       + 4
                       * (int16_t)(planets_1930D4[v3].size
                                 + 5 * planets_1930D4[v3].climate));
      FlicDraw_12A478((86 - *v4) / 2 + 18, word_1822B8[i] + 45 + (25 - v4[1]) / 2, (int)v4);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
}
// 1822B8: using guessed type int16_t word_1822B8[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975C4: using guessed type int dword_1975C4;
// 19C594: using guessed type int dword_19C594;
// 19C5A0: using guessed type int dword_19C5A0;


//----- (0009A1F0) --------------------------------------------------------
void sub_9A1F0()
{
  int16_t v0; // di
  int16_t v1; // si
  int v2; // [esp+4h] [ebp-8h]
  int16_t v3; // [esp+8h] [ebp-4h]

  SetWindow_128AB6(421, 37, 431, 444);
  EnableClipping_12B634();
  v0 = 150;
  v3 = 423;
  v2 = *(int16_t *)(dword_1975C4 + 14) - (*(int16_t *)(dword_1975C4 + 6) / 2 + *(int16_t *)dword_1975C4);
  v1 = 0;
  while ( 1 )
  {
    DrawLine_134D2D(v3, (int16_t)(v2 + 38), v3, (int16_t)(*(_WORD *)(dword_1975C4 + 6) + 37 + v2), v0);
    if ( !(v1 % 2) )
      --v0;
    ++v1;
    ++v3;
    if ( v1 >= 10 )
    {
      DisableClipping_12B65C();
      ResetWindow_128BE7();
      FlicDraw_12A478(421, 37, *(_DWORD *)(dword_19C598 + 48));
      byte_19C5E7 = 0;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x99A68 je epilog funkce */
    }
  }
}
// 1975C4: using guessed type int dword_1975C4;
// 19C598: using guessed type int dword_19C598;
// 19C5E7: using guessed type char byte_19C5E7;


