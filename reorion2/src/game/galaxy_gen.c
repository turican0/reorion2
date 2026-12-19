#include <stdarg.h>
#include "orion_common.h"

/* galaxy generation (0x7AC71 - 0x7D036) */

//----- (0007AC71) --------------------------------------------------------
void AssignHomeStarNames_7AC71()
{
  int16_t i; // bx
  int v1; // eax
  int16_t v2; // dx
  _BYTE v3[16]; // [esp+0h] [ebp-14h] BYREF
  char *v4; // [esp+10h] [ebp-4h]

  memset(v3, 0, 14);
  v4 = (char *)LbxReloadRecords_126BDD((int)aStarnameLbx, 0, mainPool_192ED4, 0, 0xDu, 15);
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = 3753 * i + (uint8_t*)players_197F98;
    v2 = *(uint8_t *)(v1 + 37);
    if ( !v3[*(uint8_t *)(v1 + 37)] )
    {
      strcpy(
        (char *)(113 * planets_1930D4[*(int16_t *)(v1 + 41)].star + ((uint8_t*)stars_19306C)),
        &v4[15 * *(uint8_t *)(v1 + 37)]);
      v3[v2] = 1;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BF57 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0007AD13) --------------------------------------------------------
char sub_7AD13(int a1, int a2)
{
  int i; // ebx
  int16_t *j; // edi
  int v4; // edx
  int16_t v5; // si
  int v6; // eax
  int v7; // eax
  int16_t v8; // ax
  int v9; // ebx
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int16_t v15; // cx
  int v16; // ebx
  int v17; // edx
  int v18; // ebx
  int v19; // edx
  int16_t v20; // si
  int v21; // eax
  int v22; // edx
  int16_t v23; // di
  int16_t k; // ax
  int v25; // ebx
  int16_t *v27; // [esp-8h] [ebp-C08h]
  _WORD v30[1512]; // [esp+8h] [ebp-BF8h] BYREF
  _BYTE v31[8]; // [esp+BD8h] [ebp-28h] BYREF
  int16_t v32[4]; // [esp+BE0h] [ebp-20h] BYREF
  int v33; // [esp+BE8h] [ebp-18h]
  int v34; // [esp+BECh] [ebp-14h]
  int v35; // [esp+BF0h] [ebp-10h]
  int v36; // [esp+BF4h] [ebp-Ch]
  unsigned int v37; // [esp+BF8h] [ebp-8h]
  char v38; // [esp+BFCh] [ebp-4h]

  qmemcpy(v32, BuildColorRamp_8E5C5(4u, 119, 121), sizeof(v32));
  i = 3024;
  qmemcpy(v31, BuildColorRamp_8E5C5(4u, 119, 124), sizeof(v31));
  j = (int16_t *)v31;
  v4 = 0;
  v5 = 1;
  v6 = memset(v30, 0, sizeof(v30));
  while ( v5 < numStars_19999A )
  {
    ServiceAudioTick_FE8BE(v6, v4, i, j);
    v7 = 21 * v5;
    v30[v7 + 20] = 1;
    v30[v7] = v5;
    if ( word_19C2F0 >= dword_19BFD8 )
    {
      PlaceHomeWorlds_7C78E();
    }
    else
    {
      SetFontStyle_120BB5(4, (int)v32);
      v27 = (int16_t *)dword_19C2E4;
      v8 = GetStringWidth_12066F((int)byte_19C2F4);
      v9 = (int16_t)dword_19BFD8;
      v4 = (int)&word_19C2F0;
      v10 = sub_8EFE1(4u, &word_19C2F0, dword_19BFD8, v32, (int)v31, (640 - v8) / 2, 215, byte_19C2F4, v27, 0);
      v6 = TogglePagesWithAudio_1077D(v10, (int)&word_19C2F0, v9, j);
    }
    for ( i = 1; (int16_t)i < numStars_19999A; ++i )
    {
      v4 = v5;
      v11 = 42 * v5;
      LOWORD(v11) = *(_WORD *)((char *)&v30[20] + v11);
      v36 = v11;
      ServiceAudioTick_FE8BE(v11, v5, i, j);
      if ( v5 != (_WORD)i )
      {
        v4 = (int16_t)i;
        v6 = GetBit_1276F0(dword_19BFE0 + 299 * v5, (int16_t)i);
        if ( (_WORD)v6 )
        {
          v38 = 1;
          for ( j = 0; (int16_t)j < (int16_t)v36 && v38; j = (int16_t *)((char *)j + 1) )
          {
            v12 = 42 * v5 + 2 * (int16_t)j;
            LOWORD(v12) = *(_WORD *)((char *)v30 + v12);
            v35 = v12;
            v33 = (int16_t)v12;
            v34 = sub_7B0B4(v12, i);
            v4 = GetBit_1276F0(dword_19BFE0 + 299 * v33, (int16_t)i);
            ServiceAudioTick_FE8BE(v4, v4, i, j);
            if ( (_WORD)i != (_WORD)v35 )
            {
              if ( !(_BYTE)v4 || (v6 = v34, v34 < a2) )
                v38 = 0;
            }
          }
          if ( v38 )
          {
            v13 = 21 * v5;
            v30[(int16_t)v30[v13 + 20] + v13] = i;
            v14 = (int16_t)v30[v13 + 20] + 1;
            if ( v14 >= 20 )
              v14 = 20;
            v4 = v14;
            v6 = 42 * v5;
            *(_WORD *)((char *)&v30[20] + v6) = v4;
          }
        }
      }
    }
    ++v5;
  }
  v15 = -1;
  v16 = 1;
  v17 = 0;
  do
  {
    ServiceAudioTick_FE8BE(v6, v17, v16, j);
    v6 = 42 * (int16_t)v17;
    LOWORD(v6) = *(_WORD *)((char *)&v30[20] + v6);
    if ( (int16_t)v6 >= numPlayers_199998 )
    {
      v6 = Random_1247A0((int16_t)v16);
      if ( v6 == 1 )
      {
        v15 = v17;
        ++v16;
      }
    }
    ++v17;
  }
  while ( (int16_t)v17 < 72 );
  if ( v15 <= -1 )
    return 1;
  v18 = 0;
  do
  {
    v19 = 21 * v15;
    v20 = Random_1247A0((int16_t)v30[v19 + 20]);
    v37 = Random_1247A0((int16_t)v30[v19 + 20]) - 1;
    v21 = v19 * 2 + 2 * (int16_t)(v20 - 1);
    v22 = 2 * (int16_t)v37 + v19 * 2;
    v23 = *(_WORD *)((char *)v30 + v21);
    *(_WORD *)((char *)v30 + v21) = *(_WORD *)((char *)v30 + v22);
    ++v18;
    *(_WORD *)((char *)v30 + v22) = v23;
  }
  while ( (int16_t)v18 < 4 );
  memset(a1, -1, 16);
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    v25 = k;
    *(_WORD *)(a1 + v25 * 2) = v30[21 * v15 + v25];
  }
  return 0;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19BFD8: using guessed type int dword_19BFD8;
// 19BFE0: using guessed type int dword_19BFE0;
// 19C2E4: using guessed type int dword_19C2E4;
// 19C2F0: using guessed type int16_t word_19C2F0;


//----- (0007B020) --------------------------------------------------------
void sub_7B020(int a1, int a2, int a3, int16_t *a4)
{
  int16_t i; // cx
  int16_t v5; // si
  int v6; // [esp+0h] [ebp-Ch]

  v6 = a1;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    ServiceAudioTick_FE8BE(a1, a2, a3, a4);
    a1 = 299 * i;
    a3 = dword_19BFE0;
    v5 = 0;
    *(_WORD *)(dword_19BFE0 + a1 + 297) = 0;
    while ( v5 < numStars_19999A )
    {
      ServiceAudioTick_FE8BE(a1, a2, a3, a4);
      a3 = v5;
      a2 = v5;
      a1 = sub_7B0B4(i, v5);
      a4 = (int16_t *)a1;
      if ( a1 >= v6 )
      {
        a2 = v5;
        SetBit_127712(299 * i + dword_19BFE0, v5);
        a1 = 299 * i + dword_19BFE0;
        *(_DWORD *)(a1 + 4 * v5 + 9) = a4;
        ++*(_WORD *)(a1 + 297);
      }
      ++v5;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BF57 je epilog funkce */
}
// 19999A: using guessed type int16_t numStars_19999A;
// 19BFE0: using guessed type int dword_19BFE0;


//----- (0007B0B4) --------------------------------------------------------
int sub_7B0B4( int a1, int a2)
{
  int v2; // eax
  int16_t v3; // cx
  int16_t v4; // si
  int v5; // eax
  int v6; // ecx
  int v7; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 113 * a1;
  v3 = *(_WORD *)(((uint8_t*)stars_19306C) + v2 + 15);
  v4 = *(_WORD *)(((uint8_t*)stars_19306C) + v2 + 17);
  v5 = ((uint8_t*)stars_19306C) + 113 * a2;
  v6 = v3 - *(int16_t *)(v5 + 15);
  v7 = v4 - *(int16_t *)(v5 + 17);
  return v6 * v6 + v7 * v7;
}
// 19306C: using guessed type int stars_19306C;


//----- (0007B0FB) --------------------------------------------------------
int sub_7B0FB( int a1, int a2, int a3, int a4)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 184: 7B109 movsx ebx, si - a2 too */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  return (a1 - a3) * (a1 - a3) + (a2 - a4) * (a2 - a4);
}


//----- (0007B175) --------------------------------------------------------
/* one pass of the loop 7B175..7B1F3 of EnsureHomeSystemPlanets_7B11A: a planet for star a1 (1.50 also runs it from sub_7C107) */
static void EnsureHomeSystemPlanets_7B11A_body(int a1)
{
  int16_t v4, v5, v8;
  char v6;
  uint8_t *pStar, *pPlanet;

  v4 = sub_7CCB5(a1);
  v5 = v4;
  v6 = v4;
  pStar = ((uint8_t*)stars_19306C) + 113 * a1 + 2 * v4;
  if ( *(int16_t *)(pStar + 74) == -1 )
  {
    CreatePlanetAtOrbit_7C3C4(a1, numPlanets_1999A2, v5, 0);
    ++numPlanets_1999A2;
  }
  else
  {
    v8 = numPlanets_1999A2;
    numPlanets_1999A2 = *(_WORD *)(pStar + 74);
    pPlanet = (uint8_t*)planets_1930D4 + 17 * numPlanets_1999A2;
    *(_BYTE *)(pPlanet + 4) = 3;
    *(_BYTE *)(pPlanet + 3) = v6;
    GeneratePlanetAttributes_8C5D7(a1);
    numPlanets_1999A2 = v8;
  }
}

//----- (0007B11A) --------------------------------------------------------
void EnsureHomeSystemPlanets_7B11A( int a1)
{
  char v2; // sf
  char v3; // of
  int16_t v4; // ax
  int16_t v5; // bx
  char v6; // dl
  int v7; // eax
  int16_t v8; // cx
  int v9; // eax
  int i; // [esp+8h] [ebp-4h]
  int16_t pocet;        /* vlna 84: var_8 - pocet planet typu 3 */
  uint8_t *pStar = 0;   /* vlna 84: skutecne ukazatele misto orezanych intu */
  uint8_t *pPlanet = 0;

  // PORT (vlna 84): `v2`/`v3` nejsou promenne, ale IDA pseudo-priznaky SF/OF -
  // `v2 != v3` je jen jeji zapis podminky `< `. asm dela:
  //     call CountStarPlanets_79B2D / cbw / mov [ebp+var_8], eax / cmp ax, 3 / jge return
  // a smycka na konci porovnava `cmp var_4, 3 - var_8`, tedy bezi PEVNE
  // (3 - pocet) krat; NEVOLA `CountStarPlanets_79B2D` znovu. Dekompilat z toho udelal
  // `while` nad neinicializovanymi priznaky, takze se tocil donekonecna
  // (zmereno hlidacem: CountStarPlanets_79B2D <- EnsureHomeSystemPlanets_7B11A <- SetupHomeSystems_7C4AF <- GenerateGalaxy_7B8CD).
  // Tez `v4` je navratova hodnota `sub_7CCB5` (asm `call sub_7CCB5 / movsx
  // ebx, ax`), kterou IDA zahodila.
  if ( g_orion150 )   /* 1.50 7B123..7B13C, 7B148, 7B165, 07B168, 07B202, 7B1F6..7B20C: sub_1E419C, sub_F4D0E, sub_1E4253 */
  {
    if ( !IsNormalStar_792A9(a1) )
    {
      do
        stars_19306C[a1].spectralClass = RollStarColor_8C807((uint8_t)galaxyAge_199CB3);
      while ( !IsNormalStar_792A9(a1) );
      Hook150_1E419C(a1);
    }
    while ( (int8_t)CountStarPlanets_79B2D(a1) < *(int8_t *)(dseg + 0x485) )   /* byte_178485 */
      EnsureHomeSystemPlanets_7B11A_body(a1);
    return;
  }
  pocet = (int8_t)CountStarPlanets_79B2D(a1);
  if ( pocet < 3 )
  {
    while ( !IsNormalStar_792A9(a1) )
      stars_19306C[a1].spectralClass = RollStarColor_8C807((uint8_t)galaxyAge_199CB3);
    for ( i = 0; i < 3 - pocet; ++i )
    {
      v4 = sub_7CCB5(a1);
      v5 = v4;
      v6 = v4;
      // vlna 84: `int v7`/`int v9` dostavaly UKAZATEL (stars_19306C /
      // planets_1930D4 jsou `uint8_t *`), takze se na x64 orezaval.
      pStar = ((uint8_t*)stars_19306C) + 113 * a1 + 2 * v4;
      if ( *(int16_t *)(pStar + 74) == -1 )
      {
        CreatePlanetAtOrbit_7C3C4(a1, numPlanets_1999A2, v5, 0);
        ++numPlanets_1999A2;
      }
      else
      {
        v8 = numPlanets_1999A2;
        numPlanets_1999A2 = *(_WORD *)(pStar + 74);
        pPlanet = (uint8_t*)planets_1930D4 + 17 * numPlanets_1999A2;
        *(_BYTE *)(pPlanet + 4) = 3;
        *(_BYTE *)(pPlanet + 3) = v6;
        GeneratePlanetAttributes_8C5D7(a1);
        numPlanets_1999A2 = v8;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BF57 je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 199CB3: using guessed type char galaxyAge_199CB3;


//----- (0007B22B) --------------------------------------------------------
int16_t EnforceMinSatellites_7B22B( int a1, int a2, int16_t *a3, int a4)
{
  int16_t i; // dx
  int v7; // eax
  int v8; // eax
  int16_t v9; // bx
  int64_t v10; // rax
  int16_t j; // ax
  int v12; // edx
  int16_t k; // ax
  int v14; // edx
  int16_t v15; // ax
  char v16; // dl
  int v17; // eax
  char v19[100]; // [esp+0h] [ebp-16h] BYREF
  _WORD v20[4]; // [esp+64h] [ebp+4Eh] BYREF
  int v21; // [esp+6Ch] [ebp+56h]
  int v22; // [esp+70h] [ebp+5Ah]
  int v23; // [esp+74h] [ebp+5Eh]
  int v24; // [esp+78h] [ebp+62h]
  int v25; // [esp+7Ch] [ebp+66h]
  int v26; // [esp+80h] [ebp+6Ah]
  int16_t v27; // [esp+84h] [ebp+6Eh]
  int v28; // [esp+88h] [ebp+72h]
  int v29; // [esp+8Ch] [ebp+76h]
  int m; // [esp+90h] [ebp+7Ah]
  char v31; // [esp+94h] [ebp+7Eh]
  uint8_t *satFld = 0;   /* vlna 83: skutecny ukazatel misto orezaneho int */

  v27 = a2;
  v26 = 0;
  v23 = 0;
  *a3 = -1;
  for ( i = 0; i < 5 && !(_WORD)v26; ++i )
  {
    v22 = 113 * a1;
    // PORT (vlna 83): `int v7` dostavalo UKAZATEL `stars_19306C + ...`, ktery
    // se na x64 orezal, a nasledne `*(_WORD *)(v7 + 74)` cetlo z neplatne
    // adresy. Vysledek: pole satelitu vychazelo vzdy zaporne, `v23` zustalo 0
    // a hra skoncila vlastni hlaskou "Found no satellites after 3_MIN
    // enforcement". Do `v25` se v dekompilatu michal ukazatel s hodnotou, ale
    // vsichni ctenari (`v9`, `v19[...]`) berou jen dolni slovo, takze staci
    // hodnota pole.
    satFld = ((uint8_t*)stars_19306C) + v22 + 2 * i;
    v7 = *(int16_t *)(satFld + 74);
    v25 = v7;
    v21 = v7;
    if ( (int16_t)v7 > -1 )
    {
      v8 = (int16_t)v23;
      v9 = v25;
      *(_WORD *)&v19[4 * (int16_t)v23 + 80] = v25;
      *(_WORD *)&v19[4 * v8 + 82] = i;
      v22 = 17 * v21;
      LOWORD(v8) = planets_1930D4[v21].climate;
      ++v23;
      if ( (_WORD)v8 == v27 )
      {
        v26 = 1;
        *a3 = v9;
      }
    }
  }
  if ( (int16_t)v23 <= 0 )
  {
    v10 = sprintf(v19, "Found no satellites after 3_MIN enforcement: Star: %d", a1);
    ExitWithMessage_126487(v19, SHIDWORD(v10));
  }
  if ( !(_WORD)v26 )
  {
    v24 = 0;
    memset(v20, -1, sizeof(v20));
    while ( !(_WORD)v24 )
    {
      a4 = 0;
      v31 = stars_19306C[a1].spectralClass;
      for ( j = 0; j < 4; ++j )
      {
        v22 = 4 * v27;
        if ( byte_17D77F[v22 + j] )
        {
          v12 = a4++;
          v20[v12] = j;
        }
      }
      v28 = 0;
      for ( k = 0; k < 5; ++k )
      {
        for ( m = 0; a4 > (int16_t)m && !(_WORD)v28; ++m )
        {
          v14 = k + 5 * v31;
          LOWORD(v14) = (uint8_t)byte_17D761[v14];
          v29 = v14;
          if ( (_WORD)v14 == v20[(int16_t)m] )
            v28 = 1;
        }
      }
      if ( (_WORD)v28 )
        v24 = 1;
      else
        stars_19306C[a1].spectralClass = RollStarColor_8C807((uint8_t)galaxyAge_199CB3);
    }
    v15 = *(_WORD *)&v19[4 * (int16_t)(Random_1247A0((int16_t)v23) - 1) + 80];
    *a3 = v15;
    planets_1930D4[v15].climate = v27;
    planets_1930D4[*a3].unknown1 = v20[(int16_t)(Random_1247A0(a4) - 1)];
  }
  v16 = sub_8BFA3(a1, *a3);
  v17 = 17 * *a3;
  *(_BYTE *)((uint8_t*)planets_1930D4 + v17 + 11) = v16;
  return v17;
}
// 7B2FB: conditional instruction was optimized away because %var_18.2==0
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199CB3: using guessed type char galaxyAge_199CB3;


//----- (0007B45C) --------------------------------------------------------
int sub_7B45C( int a1, unsigned int a2, int a3)
{
  int result; // eax
  char v4; // dl

  a2 = (int8_t)a2;   /* edx spilled to var_4 (byte ptr): read as a byte */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 17 * a1 + (uint8_t*)planets_1930D4;
  *(_BYTE *)(result + 6) = a2;
  if ( *(_BYTE *)(result + 10) == 4 && !(uint8_t)players_197F98[a3].traits[11] )
  {
    v4 = RollPlanetMinerals_8C05B(*(uint8_t *)(result + 2));
    result = 17 * a3;
    *(_BYTE *)((uint8_t*)planets_1930D4 + result + 10) = v4;
  }
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0007B4B4) --------------------------------------------------------
int sub_7B4B4( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = (uint8_t*)planets_1930D4 + 17 * a1;
  if ( *(_BYTE *)(result + 5) != 2 )
  {
    *(_BYTE *)(result + 5) = 2;
    *(_BYTE *)(result + 13) = byte_17D7FC[*(uint8_t *)(result + 5)];
  }
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007B4DA) --------------------------------------------------------
uint8_t *sub_7B4DA( int a1, int a2)
{
  int v4; // eax
  int v5; // edx
  _BOOL2 v6; // cx
  int16_t i; // ax
  uint8_t *result; // eax
  int16_t v9; // [esp+4h] [ebp-Ch]
  int16_t v10; // [esp+8h] [ebp-8h]
  char v11; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = 17 * a1;
  v5 = (uint8_t*)planets_1930D4;
  *(_BYTE *)((uint8_t*)planets_1930D4 + v4 + 10) = a2;
  v9 = 0;
  v10 = *(uint8_t *)(v5 + v4 + 2);
  while ( !v9 )
  {
    v6 = 0;
    v11 = stars_19306C[v10].spectralClass;
    if ( v11 < 5 )
    {
      for ( i = 0; i < 10 && !v6; ++i )
        v6 = (uint8_t)byte_17D6EE[6 * i + v11] == a2;
    }
    if ( v6 )
      v9 = 1;
    else
      stars_19306C[v10].spectralClass = RollStarColor_8C807((uint8_t)galaxyAge_199CB3);
  }
  result = (uint8_t *)((uint8_t*)planets_1930D4 + 17 * a1);
  result[6] = gravityTable_17D72A[5 * result[10] + result[5]];
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199CB3: using guessed type char galaxyAge_199CB3;


//----- (0007B5B2) --------------------------------------------------------
int sub_7B5B2( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  planets_1930D4[a1].special = 10;
  result = ((uint8_t*)stars_19306C);
  stars_19306C[a2].special = 10;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007B5D3) --------------------------------------------------------
int sub_7B5D3( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 17 * a1;
  *(_BYTE *)((uint8_t*)planets_1930D4 + result + 5) = a2;
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007B5E4) --------------------------------------------------------
int sub_7B5E4( int a1, int a2)
{
  _BOOL2 v3; // cx
  int16_t i; // ax
  int result; // eax

  v3 = 0;
  for ( i = 0; i < 5 && !v3; ++i )
    v3 = a2 == (uint16_t)stars_19306C[a1].planetIndex[i];
  result = (uint8_t*)planets_1930D4;
  planets_1930D4[a2].type = 3;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007B631) --------------------------------------------------------
void sub_7B631_131()
{
  int16_t v0; // si
  int16_t v1; // dx
  char *v2; // eax
  int v3; // eax
  int v4; // ecx
  int v5; // eax
  int16_t v6; // di
  int16_t v7; // ax
  int v8; // eax
  int v9; // esi
  int v10; // eax
  int16_t v11; // dx
  int16_t v12; // di
  int v13; // eax
  int16_t v14; // ax
  int v15; // edx
  _WORD v16[360]; // [esp+0h] [ebp-2FCh] BYREF
  int v17; // [esp+2D0h] [ebp-2Ch]
  int v18; // [esp+2D4h] [ebp-28h] BYREF
  int v19; // [esp+2D8h] [ebp-24h]
  int v20; // [esp+2DCh] [ebp-20h]
  int v21; // [esp+2E0h] [ebp-1Ch]
  char *v22; // [esp+2E4h] [ebp-18h]
  int v23; // [esp+2E8h] [ebp-14h]
  int16_t v24; // [esp+2ECh] [ebp-10h]
  int v25; // [esp+2F0h] [ebp-Ch]
  char v26; // [esp+2F4h] [ebp-8h]
  char v27; // [esp+2F8h] [ebp-4h]

  v18 = 0;
  v26 = 1;
  v23 = 0;
  memset(v16, -1, sizeof(v16));
  while ( (int16_t)v23 < numColonies_199996 )
  {
    v2 = (char *)((uint8_t*)colonies_192B18 + 361 * (int16_t)v23);
    v0 = -1;
    if ( g_orion150 )   /* 1.50 07B675: sub_1E03A6 */
      v18 = 0;
    v1 = *((_WORD *)v2 + 1);
    LOWORD(v2) = *v2;
    v22 = v2;
    if ( v1 > -1 && !(uint8_t)players_197F98[(int16_t)v2].traits[18] )
    {
      v3 = 17 * v1;
      v27 = 0;
      v17 = 999;
      v4 = 1;
      v25 = -1;
      LOWORD(v3) = *(uint8_t *)((uint8_t*)planets_1930D4 + v3 + 2);
      v19 = -1;
      v21 = v3;
      while ( (int16_t)v4 < numStars_19999A && !v27 )
      {
        if ( (_WORD)v4 != (_WORD)v21 )
        {
          v5 = CalcStarDistance_EBEB7(v21, v4);   /* wave 182: result was dropped */
          if ( (int16_t)v5 < (int16_t)v17 )
          {
            v17 = v5;
            if ( (int16_t)v5 <= 6 )
              v19 = v4;
          }
          if ( (int16_t)v5 <= 6 )
          {
            if ( CountStarPlanets_79B2D(v4) )
            {
              v27 = sub_79AE8(v4);
              if ( v27 )
              {
                if ( v0 == -1 )
                  v0 = v4;
              }
              else
              {
                sub_7AC30(v4, (int)v16, &v18);
              }
            }
            else if ( stars_19306C[(int16_t)v4].spectralClass != 6 )
            {
              v25 = v4;
            }
          }
        }
        ++v4;
      }
      if ( v27 )
      {
        if ( (int16_t)v18 > 0 && v0 == -1 )
          v0 = planets_1930D4[v16[0]].star;
      }
      else
      {
        v6 = v25;
        if ( (int16_t)v25 <= -1 )
        {
          v8 = (int16_t)v19;
          if ( (int16_t)v19 > -1 )
          {
            LOWORD(v8) = numPlanets_1999A2;
            v20 = v8;
            v9 = (int16_t)(Random_1247A0((int16_t)v18) - 1);
            v10 = (uint8_t*)planets_1930D4 + 17 * (int16_t)v16[v9];
            v11 = *(char *)(v10 + 15);
            v12 = *(uint8_t *)(v10 + 2);
            v13 = 113 * *(uint8_t *)(v10 + 2);
            v24 = v11;
            numPlanets_1999A2 = v16[v9];
            v14 = WordArrayIndexOf_C5AA7(numPlanets_1999A2, v13 + ((uint8_t*)stars_19306C) + 74, 5u);
            CreatePlanetAtOrbit_7C3C4(v12, numPlanets_1999A2, v14, 1);
            planets_1930D4[(int16_t)v16[v9]].special = v24;
            v0 = v12;
            numPlanets_1999A2 = v20;
          }
        }
        else
        {
          v7 = sub_7CCB5(v25);   /* wave 184: 7B783 call sub_7CCB5 / 7B78F movsx ebx, ax - the orbit was dropped */
          v0 = v25;
          CreatePlanetAtOrbit_7C3C4(v6, numPlanets_1999A2, v7, 1);
          ++numPlanets_1999A2;
        }
      }
      v15 = (int16_t)v22;
      word_19BFC8[(int16_t)v22] = v0;
      if ( v0 == -1 && !(uint8_t)players_197F98[v15].traits[18] )
        v26 = 0;
    }
    ++v23;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BF57 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19BFC8: using guessed type int16_t word_19BFC8[8];


//----- (0007B8CD) --------------------------------------------------------
// PORT (vlna 79): funkce VRACI hodnotu (0 = generovani se nepovedlo, opakuj;
// 1 = hotovo) - asm ma dva vystupy, `xor eax, eax / jmp locret_7BF57`
// (loc_7BB00 vetev, kdyz se vycerpaly pokusy) a na konci `mov eax, 1 /
// jmp locret_7BF57`. IDA obe slila do jednoho NO-OP `JUMPOUT(0x7BF57)` a
// funkci prohlasila za `void`, takze volajici `InitNewGame_12479` nemel podle ceho
// poznat, jestli ma generovani opakovat.
int GenerateGalaxy_7B8CD()
{
  char *v0; // eax
  int v1; // edi
  int v2; // ebx
  int v3; // edx
  int v4; // eax
  int v5 = 0; // eax
  char *v6; // esi
  int v7; // eax
  int16_t i; // dx
  int v9; // eax
  int v10; // ecx
  int v11; // edx
  int v12; // eax
  int16_t v13; // ax
  int v14; // eax
  int16_t v15; // ax
  int v16; // eax
  int v17 = 0; // eax
  int16_t j; // dx
  int16_t k; // dx
  int16_t v20; // ax
  int v21; // ebx
  int v22; // eax
  int16_t *v23; // [esp-8h] [ebp-30h]
  int16_t *v24; // [esp-8h] [ebp-30h]
  int16_t *v25; // [esp-8h] [ebp-30h]
  _WORD v26[8]; // [esp+0h] [ebp-28h] BYREF
  int16_t v27[4]; // [esp+10h] [ebp-18h] BYREF
  int16_t v28[4]; // [esp+18h] [ebp-10h] BYREF
  int v29; // [esp+20h] [ebp-8h]
  char *v30; // [esp+24h] [ebp-4h]

  qmemcpy(v27, BuildColorRamp_8E5C5(4u, 119, 121), sizeof(v27));
  v0 = BuildColorRamp_8E5C5(4u, 119, 124);
  qmemcpy(v28, v0, sizeof(v28));
  v6 = v0 + 8;
  v1 = (int)v28;
  dword_19BFE0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 21528);
  memset(dword_19BFE0, 0, 288);
  v2 = 16;
  v3 = -1;
  v4 = memset(word_19BFC8, -1, sizeof(word_19BFC8));
  ServiceAudioTick_FE8BE(v4, -1, 16, v28);
  sub_124B65();
  LOWORD(v6) = numPlayers_199998;
  v29 = 0;
  if ( numPlayers_199998 > 6 )
  {
    LOWORD(v5) = (uint8_t)byte_199F2B;
    v6 += v5;
  }
  v30 = v6 + 4;
  ServiceAudioTick_FE8BE((int)(v6 + 4), -1, 16, v28);
  PlaceHomeWorlds_7C78E();
  while ( !(_WORD)v29 )
  {
    ServiceAudioTick_FE8BE(0, v3, v2, (int16_t *)v1);
    for ( i = 0; i < numStars_19999A; ++i )
    {
      v9 = 113 * i;
      *(_BYTE *)(((uint8_t*)stars_19306C) + v9 + 20) = -1;
    }
    v10 = 10 * (int16_t)v6;
    v2 = mapScaleMax_1999A0;
    v11 = mapScaleMax_1999A0 * mapMaxY_199A0A % v10;
    v1 = mapScaleMax_1999A0 * mapMaxY_199A0A / v10 * (mapScaleMax_1999A0 * mapMaxY_199A0A / v10)
       + mapScaleMax_1999A0 * mapMaxX_199A0C / v10 * (mapScaleMax_1999A0 * mapMaxX_199A0C / v10);
    if ( v1 <= 15000 )
      v1 = 15000;
    v12 = word_19C2F0;
    if ( word_19C2F0 < dword_19BFD8 )
    {
      SetFontStyle_120BB5(4, (int)v27);
      v23 = (int16_t *)dword_19C2E4;
      v13 = GetStringWidth_12066F((int)byte_19C2F4);
      v2 = (int16_t)dword_19BFD8;
      v11 = (int)&word_19C2F0;
      v14 = sub_8EFE1(4u, &word_19C2F0, dword_19BFD8, v27, (int)v28, (640 - v13) / 2, 215, byte_19C2F4, v23, 0);
      v12 = TogglePagesWithAudio_1077D(v14, (int)&word_19C2F0, v2, (int16_t *)v1);
    }
    ServiceAudioTick_FE8BE(v12, v11, v2, (int16_t *)v1);
    sub_7B020(v1, v11, v2, (int16_t *)v1);
    if ( word_19C2F0 < dword_19BFD8 )
    {
      SetFontStyle_120BB5(4, (int)v27);
      v24 = (int16_t *)dword_19C2E4;
      v15 = GetStringWidth_12066F((int)byte_19C2F4);
      v2 = (int16_t)dword_19BFD8;
      v16 = sub_8EFE1(4u, &word_19C2F0, dword_19BFD8, v27, (int)v28, (640 - v15) / 2, 215, byte_19C2F4, v24, 0);
      TogglePagesWithAudio_1077D(v16, (int)&word_19C2F0, v2, (int16_t *)v1);
    }
    v3 = v1;
    LOBYTE(v17) = sub_7AD13((int)v26, v1);
    LOBYTE(v3) = v17;
    ServiceAudioTick_FE8BE(0, v3, v2, (int16_t *)v1);
    if ( (_BYTE)v3 )
    {
      LOWORD(v6) = (_WORD)v6 + 1;
      if ( (int16_t)v6 > (int16_t)v30 )
        return 0;   /* vlna 79: asm `xor eax, eax / jmp locret_7BF57` */
    }
    else
    {
      v29 = 1;
    }
  }
  for ( j = 0; j < numPlayers_199998; ++j )
    ;
  ShufflePlayerOrder_7C6EF((int)v26);
  for ( k = 0; k < numPlayers_199998; ++k )
    stars_19306C[(int16_t)v26[k]].owner = k;
  SetupHomeSystems_7C4AF();
  SetFontStyle_120BB5(4, (int)v27);
  v25 = (int16_t *)dword_19C2E4;
  v20 = GetStringWidth_12066F((int)byte_19C2F4);
  v21 = (int16_t)dword_19BFD8;
  v22 = sub_8EFE1(4u, &word_19C2F0, dword_19BFD8, v27, (int)v28, (640 - v20) / 2, 215, byte_19C2F4, v25, 1);
  TogglePagesWithAudio_1077D(v22, (int)&word_19C2F0, v21, (int16_t *)v1);
  // PORT (vlna 84): asm ma na konci `GenerateGalaxy_7B8CD` prosté `call sub_7BBBC`.
  // Port sem volal `sub_169245` - artefakt IDA z neprelozene oblasti
  // orion_part_26 (adresa 0x169245 v asm dumpu vubec neni). Ta funkce
  // navic zapisovala pres `sub_16945B`, ktera vracela 0, takze to psalo
  // na adresu 0x0E (zmereno: SEH 0xC0000005, zapis na 0xE).
  if ( g_orion150 )   /* 1.50 7BBA8: call sub_169245 (the cave exists in 1.50) */
    Hook150_169245();
  else
    sub_7BBBC();
  return 1;   /* vlna 79: asm `mov eax, 1 / jmp locret_7BF57` */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199F2B: using guessed type char byte_199F2B;
// 19BFC8: using guessed type int16_t word_19BFC8[8];
// 19BFD8: using guessed type int dword_19BFD8;
// 19BFE0: using guessed type int dword_19BFE0;
// 19C2E4: using guessed type int dword_19C2E4;
// 19C2F0: using guessed type int16_t word_19C2F0;


//----- (0007BBB6) --------------------------------------------------------
int sub_7BBB6()
{
  return 1;
}


//----- (0007BBBC) --------------------------------------------------------
int sub_7BBBC()
{
  int v0; // eax
  int16_t i; // dx
  int16_t v2; // bx
  int v3; // eax
  int16_t v4; // bx
  int16_t j; // dx
  int v6; // eax
  int v7; // eax
  char *v8; // edi
  int v9; // edx
  int v10; // eax
  int v11; // esi
  int v12; // eax
  int v13; // edx
  _BYTE v15[128]; // [esp+0h] [ebp-6h] BYREF
  int v16; // [esp+80h] [ebp+7Ah]
  int16_t v17; // [esp+84h] [ebp+7Eh]

  v0 = PickOrionSwapStar_7BD87();   /* wave 184: 7BBD6 mov [ebp+82h+var_8], eax - was dropped */
  v17 = -1;
  v16 = v0;
  for ( i = 0; i < 5; ++i )
  {
    v2 = *(_WORD *)(((uint8_t*)stars_19306C) + 2 * i + 74);
    *(_WORD *)&v15[2 * i + 116] = v2;
    if ( v2 > -1 && i > 2 && Random_1247A0(i - 1) == 1 )
      v17 = i;
  }
  if ( v17 < 2 )
    v17 = Random_1247A0(3u) + 1;
  v3 = ((uint8_t*)stars_19306C) + 2 * v17;
  v4 = *(_WORD *)(v3 + 74);
  if ( v4 == -1 )
  {
    v4 = numPlanets_1999A2;
    *(_WORD *)(v3 + 74) = numPlanets_1999A2;
    numPlanets_1999A2 = v4 + 1;
  }
  for ( j = 0; j < 5; ++j )
  {
    if ( j != v17 )
    {
      v6 = ((uint8_t*)stars_19306C) + 2 * j;
      if ( *(int16_t *)(v6 + 74) != -1 )
        planets_1930D4[*(int16_t *)(v6 + 74)].type = 1;
    }
  }
  v7 = ((uint8_t*)stars_19306C);
  v8 = (char *)stars_19306C;
  *(_BYTE *)(((uint8_t*)stars_19306C) + 40) = 11;
  strcpy(v8, "Orion");
  if ( *(_BYTE *)(v7 + 22) == 6 )
    *(_BYTE *)(((uint8_t*)stars_19306C) + 22) = Hook150_1E41B8(6u) - 1;   /* 1.50 07BCAF */
  v9 = ((uint8_t*)stars_19306C);
  v10 = ((uint8_t*)stars_19306C) + 113 * (int16_t)v16;
  qmemcpy(v15, (void *)v10, 0x71u);
  *(_WORD *)(v10 + 15) = *(_WORD *)(((uint8_t*)stars_19306C) + 15);
  *(_WORD *)(v10 + 17) = *(_WORD *)(v9 + 17);
  v11 = 17 * v4;
  *(_DWORD *)(v9 + 15) = *(_DWORD *)&v15[15];
  memset(v11 + (uint8_t*)planets_1930D4, 0, 17);
  v12 = (uint8_t*)planets_1930D4;
  *(_WORD *)(v11 + (uint8_t*)planets_1930D4) = -1;
  *(_BYTE *)(v11 + v12 + 4) = 3;
  *(_BYTE *)(v11 + v12 + 5) = 4;
  *(_BYTE *)(v11 + v12 + 6) = 1;
  *(_BYTE *)(v11 + v12 + 7) = 2;
  *(_BYTE *)(v11 + v12 + 8) = 9;
  *(_BYTE *)(v11 + v12 + 10) = 4;
  LOBYTE(v9) = v17;
  *(_BYTE *)(v11 + v12 + 15) = 11;
  *(_BYTE *)(v11 + v12 + 3) = v9;
  *(_BYTE *)(v11 + (uint8_t*)planets_1930D4 + 11) = sub_8BFA3(0, v4);
  *(_BYTE *)((uint8_t*)planets_1930D4 + v11 + 13) = sub_8C01E(0, v4);
  v13 = 0;
  do
    ++v13;
  while ( (int16_t)v13 < 5 );
  return v16;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0007BD87) --------------------------------------------------------
int PickOrionSwapStar_7BD87()   /* wave 184: returns the star Orion swaps places with (EAX) */
{
  int16_t i; // ax
  int16_t j; // di
  int16_t v2; // ax
  int v3; // edx
  int v4; // eax
  int16_t v5; // di
  int16_t v6; // dx
  int v7; // esi
  int16_t v8; // si
  _BYTE v10[432]; // [esp+0h] [ebp-214h] BYREF
  _BYTE v11[72]; // [esp+1B0h] [ebp-64h] BYREF
  int v12; // [esp+1F8h] [ebp-1Ch]
  int v13; // [esp+1FCh] [ebp-18h]
  int v14; // [esp+200h] [ebp-14h]
  int16_t v15; // [esp+204h] [ebp-10h] BYREF
  int v16; // [esp+208h] [ebp-Ch]
  int16_t v17; // [esp+20Ch] [ebp-8h] BYREF
  int v18; // [esp+210h] [ebp-4h]

  v18 = 253 * mapScale_199992 / 10 + 21;
  v16 = 200 * mapScale_199992 / 10 + 21;
  memset(v11, 0, sizeof(v11));
  v13 = 4;
  MapPosToScreen_85ABF(v18, v16, &v15, &v17);
  for ( i = 0; i < numPlayers_199998; ++i )
    ;
  v14 = 0;
  memset(v10, -1, sizeof(v10));
  while ( (int16_t)v14 < 4 && (int16_t)v13 < 8 )
  {
    for ( j = 0; j < numStars_19999A; ++j )
    {
      if ( !v11[j] && !sub_798C4(j) && !sub_7C396(j) )
      {
        v12 = 113 * j;
        v2 = CalcDistanceParsecs_EBE79(*(_WORD *)(v12 + ((uint8_t*)stars_19306C) + 15), *(_WORD *)(v12 + ((uint8_t*)stars_19306C) + 17), v18, v16);   /* wave 182: result was dropped */
        if ( v2 < (int16_t)v13 )
        {
          v3 = v2;
          v4 = 6 * (int16_t)v14;
          v11[j] = 1;
          *(_DWORD *)&v10[v4] = v3;
          ++v14;
          *(_WORD *)&v10[v4 + 4] = j;
        }
      }
    }
    ++v13;
  }
  qsort(v10, numStars_19999A, 6, sub_7CDC0);   /* vlna 84: komparator z asm */
  v5 = 0;
  v6 = 0;
  while ( v5 < numStars_19999A )
  {
    if ( *(int *)&v10[6 * v5] > 0 )
    {
      v7 = 6 * v6;
      *(_WORD *)&v10[v7 + 4] = *(_WORD *)&v10[6 * v5 + 4];
      ++v6;
      *(_DWORD *)&v10[v7] = *(_DWORD *)&v10[6 * v5];
    }
    ++v5;
  }
  if ( v6 <= 1 )
  {
    do
      v8 = Random_1247A0(numStars_19999A) - 1;
    while ( sub_798C4(v8) || sub_7C396(v8) );
    return v8;   /* wave 184: 7BF55 mov eax, edx */
  }
  /* wave 184: 7BF0A..7BF19 - the star of a random one of the nearest candidates */
  return *(uint16_t *)&v10[6 * (int16_t)(Random_1247A0(v6) - 1) + 4];
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 199992: using guessed type int16_t mapScale_199992;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0007BF5D) --------------------------------------------------------
int sub_7BF5D(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int16_t i; // cx
  int16_t *v7; // ebx
  int16_t v8; // ax
  int v9; // eax
  int16_t v10; // dx
  int16_t v11; // bx
  int16_t *v12; // ecx
  int v13; // eax
  int16_t v14; // ax
  int16_t v15; // dx
  int v16; // [esp+0h] [ebp-38h]
  int16_t v19; // [esp+20h] [ebp-18h]
  int16_t v20; // [esp+24h] [ebp-14h]
  int v21; // [esp+28h] [ebp-10h]
  int16_t v22; // [esp+2Ch] [ebp-Ch]
  int16_t v23; // [esp+30h] [ebp-8h]
  int16_t v24; // [esp+34h] [ebp-4h]

  v16 = a1;   /* wave 181: v16 saved by the prologue (push eax) */
  if ( numPlayers_199998 % 2 )
  {
    v21 = (numPlayers_199998 - 1) / 2;
    v23 = mapMaxX_199A0C / (int16_t)v21;
    result = mapMaxY_199A0A / 2;
    v11 = 0;
    v20 = mapMaxY_199A0A / 2;
    while ( v11 < numPlayers_199998 )
    {
      v12 = (int16_t *)(2 * v11 + v16);
      *v12 = v23 * (v11 % (int16_t)v21);
      *(_WORD *)(a2 + 2 * v11) = v20 * (v11 / (int16_t)v21);
      v13 = v23 + *v12;
      if ( mapMaxX_199A0C <= v13 )
        LOWORD(v13) = mapMaxX_199A0C;
      *(_WORD *)(a3 + 2 * v11) = v13;
      v14 = mapMaxY_199A0A;
      if ( mapMaxY_199A0A > v20 + *(int16_t *)(a2 + 2 * v11) )
        v14 = v20 + *(_WORD *)(a2 + 2 * v11);
      v15 = v14;
      result = a4 + 2 * v11++;
      *(_WORD *)result = v15;
    }
  }
  else
  {
    v19 = numPlayers_199998 / 2;
    v24 = mapMaxX_199A0C / (numPlayers_199998 / 2);
    result = mapMaxY_199A0A / 2;
    v22 = mapMaxY_199A0A / 2;
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      v7 = (int16_t *)(2 * i + v16);
      *v7 = i % v19 * v24;
      *(_WORD *)(a2 + 2 * i) = v22 * (i / v19);
      v8 = mapMaxX_199A0C;
      if ( mapMaxX_199A0C > v24 + *v7 )
        v8 = v24 + *v7;
      *(_WORD *)(a3 + 2 * i) = v8;
      v9 = v22 + *(int16_t *)(a2 + 2 * i);
      if ( mapMaxY_199A0A <= v9 )
        LOWORD(v9) = mapMaxY_199A0A;
      v10 = v9;
      result = a4 + 2 * i;
      *(_WORD *)result = v10;
    }
  }
  return result;
}
// 199998: using guessed type int16_t numPlayers_199998;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;


//----- (0007C107) --------------------------------------------------------
void sub_7C107( int a1, int a2, int a3)
{
  int16_t v3; // bx
  int v4; // edx
  int v5; // eax
  int16_t i; // bx
  int v7; // esi
  int16_t v8; // ax
  int16_t v9; // di
  char v10; // dl
  char v11; // dh
  int16_t v12; // si
  int16_t j; // ax
  int v14; // edx
  int16_t v15; // bx
  int v16; // eax
  int v17; // ebx
  char v18; // al
  char v19; // bl
  int v20; // edx
  int16_t v21; // ax
  int v22; // edx
  int v23; // edx
  int16_t v24; // ax
  int v28; // [esp+18h] [ebp-10h]
  int v29; // [esp+1Ch] [ebp-Ch] BYREF
  int v30; // [esp+20h] [ebp-8h] BYREF
  char v31; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  v3 = 0;
  dword_19BFE4 = (int)(_DWORD*)AllocateFirstBlock_110CEE(dword_192EE8, 288);
  while ( v3 < numStars_19999A )
  {
    v4 = dword_19BFE4;
    v5 = v3;
    *(_WORD *)(dword_19BFE4 + 4 * v3++) = 999;
    *(_WORD *)(v4 + 4 * v5 + 2) = 999;
  }
  v31 = 0;
  for ( i = 1; i < numStars_19999A && !v31; ++i )
  {
    if ( i != a1 )
    {
      v7 = 4 * i;
      *(_WORD *)(dword_19BFE4 + v7 + 2) = i;
      v8 = CalcStarDistance_EBEB7(a1, i);   /* wave 182: result was dropped */
      *(_WORD *)(dword_19BFE4 + v7) = v8;
      if ( sub_7C8E6(i) && *(int16_t *)(v7 + dword_19BFE4) <= a2 )
        v31 = 1;
    }
  }
  if ( !v31 )
  {
    qsort(dword_19BFE4, numStars_19999A, 4, sub_7CDA3);   /* vlna 84: komparator z asm */
    v9 = 0;
    v10 = 0;
    do
    {
      v11 = 1;
      v12 = *(_WORD *)(dword_19BFE4 + 4 * v9 + 2);
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        if ( v12 == *(_WORD *)(a3 + 2 * j) )
        {
          v11 = 0;
          break;
        }
      }
      if ( v11 )
      {
        v10 = 1;
      }
      else if ( ++v9 >= numStars_19999A )
      {
        v10 = 1;
      }
    }
    while ( !v10 );
    if ( !sub_7C8E6(v12) )
    {
      v14 = 113 * v12;
      if ( !g_orion150 )
        *(_BYTE *)(((uint8_t*)stars_19306C) + v14 + 22) = 4;
      else if ( !IsNormalStar_792A9(v12) )   /* 1.50 07C23E: sub_1E41CB replaces the store of 4 */
      {
        *(_BYTE *)(((uint8_t*)stars_19306C) + v14 + 22) = Hook150_1E41B8(6u) - 1;
        Hook150_1E419C(v12);
      }
      v15 = Random_1247A0(0xAu) - 1;
      if ( v15 >= 3 )
      {
        if ( v15 >= 7 )
          *(_BYTE *)(v14 + ((uint8_t*)stars_19306C) + 19) = 2;
        else
          *(_BYTE *)(v14 + ((uint8_t*)stars_19306C) + 19) = 1;
      }
      else
      {
        *(_BYTE *)(v14 + ((uint8_t*)stars_19306C) + 19) = 0;
      }
      stars_19306C[v12].pictureType = Random_1247A0(3u) - 1;
      if ( g_orion150 )   /* 1.50 07C29F, 07C2A4, 7C31F: sub_1E4234, sub_1E4247 - the planets by the loop of EnsureHomeSystemPlanets_7B11A */
      {
        for ( v28 = (int16_t)CountStarPlanets_79B2D(v12); (int16_t)v28 < 2; ++v28 )
        {
          EnsureHomeSystemPlanets_7B11A_body(v12);
          ++v31;   /* 7B1F3 inc [ebp-4] in this frame */
          v29 = 0;
        }
        goto LABEL_7C320;
      }
      v16 = 0;
      do
      {
        v17 = (int16_t)v16++;
        stars_19306C[v12].planetIndex[v17] = -1;
      }
      while ( (int16_t)v16 < 5 );
      v28 = 0;
      do
      {
        v18 = PickPlanetOrbit_8C567(v12);
        v19 = v18;
        v20 = 2 * v18 + 113 * v12 + ((uint8_t*)stars_19306C);
        v21 = numPlanets_1999A2;
        *(_WORD *)(v20 + 74) = numPlanets_1999A2;
        v22 = (uint8_t*)planets_1930D4 + 17 * v21;
        *(_BYTE *)(v22 + 4) = 3;
        *(_BYTE *)(v22 + 3) = v19;
        ++v28;
        GeneratePlanetAttributes_8C5D7(v12);
        ++numPlanets_1999A2;
      }
      while ( (int16_t)v28 < 2 );
    }
LABEL_7C320:
    if ( v9 < numStars_19999A )
    {
      do
      {
        sub_3BBF6(
          stars_19306C[v12].x,
          stars_19306C[v12].y,
          stars_19306C[a1].x,
          stars_19306C[a1].y,
          0xAu,
          &v29,
          &v30);
        v23 = 113 * v12 + ((uint8_t*)stars_19306C);
        *(_WORD *)(v23 + 15) += v29;
        *(_WORD *)(v23 + 17) += v30;
        v24 = CalcStarDistance_EBEB7(a1, v12);   /* wave 182: result was dropped */
      }
      while ( v24 > a2 );
    }
  }
}
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19BFE4: using guessed type int dword_19BFE4;


//----- (0007C396) --------------------------------------------------------
_BOOL1 sub_7C396( int a1)
{
  _BOOL1 v2; // dl
  int16_t i; // ax

  v2 = 0;
  for ( i = 0; i < numPlayers_199998 && !v2; ++i )
    v2 = a1 == word_19BFC8[i];
  return v2;
}
// 199998: using guessed type int16_t numPlayers_199998;
// 19BFC8: using guessed type int16_t word_19BFC8[8];


//----- (0007C3C4) --------------------------------------------------------
int CreatePlanetAtOrbit_7C3C4( int a1, int a2, int a3, int a4)
{
  int v6; // edx
  int v7; // ecx
  int v8; // eax
  int v9; // eax
  int result; // eax
  int v11; // esi
  int v12; // edi

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v6 = 113 * a1;
  if ( a4 && *(uint8_t *)(v6 + ((uint8_t*)stars_19306C) + 22) >= 5u )
    *(_BYTE *)(v6 + ((uint8_t*)stars_19306C) + 22) = Hook150_1E41B8(5u) - 1;   /* 1.50 07C3F2 */
  byte_19C31A = a4;
  v7 = 17 * a2;
  memset(v7 + (uint8_t*)planets_1930D4, 0, 17);
  v8 = (uint8_t*)planets_1930D4;
  *(_BYTE *)(v7 + (uint8_t*)planets_1930D4 + 4) = 3;
  *(_BYTE *)(v7 + v8 + 3) = a3;
  GeneratePlanetAttributes_8C5D7(a1);
  byte_19C31A = 0;
  if ( a2 == numPlanets_1999A2 && (v9 = ((uint8_t*)stars_19306C) + 113 * a1 + 2 * a3, *(int16_t *)(v9 + 74) >= 0) )
  {
    result = 17 * *(int16_t *)(v9 + 74);
    v11 = (uint8_t*)planets_1930D4 + v7;
    v12 = result + (uint8_t*)planets_1930D4;
    --numPlanets_1999A2;
    *(_DWORD *)v12 = *(_DWORD *)((uint8_t*)planets_1930D4 + v7);
    v11 += 4;
    v12 += 4;
    *(_DWORD *)v12 = *(_DWORD *)v11;
    v11 += 4;
    v12 += 4;
    *(_DWORD *)v12 = *(_DWORD *)v11;
    v11 += 4;
    v12 += 4;
    *(_DWORD *)v12 = *(_DWORD *)v11;
    *(_BYTE *)(v12 + 4) = *(_BYTE *)(v11 + 4);
  }
  else
  {
    result = a3;
    stars_19306C[a1].planetIndex[a3] = a2;
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19C31A: using guessed type char byte_19C31A;


//----- (0007C4AF) --------------------------------------------------------
void SetupHomeSystems_7C4AF()
{
  int v0; // esi
  int16_t v1; // cx
  int v2; // edx
  int v3; // eax
  int v4; // eax
  int i; // ecx
  int v6; // edx
  int16_t v7; // si
  int16_t v8; // dx
  int v9; // edx
  int16_t v10; // ax
  int v11; // eax
  int v12; // eax
  int16_t v13; // ax
  int16_t v14; // dx
  int v15; // edx
  uint8_t v16; // al
  int v17; // esi
  int v18; // esi
  int v19; // edx
  int j; // ebx
  int v21; // eax
  _BYTE *v22; // ecx
  int v23; // [esp-Ch] [ebp-20h]
  int16_t v24; // [esp-4h] [ebp-18h]
  _WORD v25[8]; // [esp+0h] [ebp-14h] BYREF
  int v26; // [esp+10h] [ebp-4h] BYREF

  v26 = 0;
  memset(v25, -1, sizeof(v25));
  v0 = 0;
  v1 = 0;
  v2 = ((uint8_t*)stars_19306C);
  while ( v1 < numStars_19999A )
  {
    v3 = 113 * v1;
    if ( *(char *)(v2 + v3 + 20) > -1 && *(char *)(v2 + v3 + 20) < 8 )
    {
      v4 = (int16_t)v0++;
      v25[v4] = v1;
    }
    ++v1;
  }
  for ( i = 0; ; ++i )
  {
    if ( (int16_t)i >= numStars_19999A )
    {
      numColonies_199996 = numPlayers_199998;
      AssignHomeStarNames_7AC71();
      sub_7B631();
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BF57 je epilog funkce */
    }
    v6 = 113 * (int16_t)i;
    v7 = *(char *)(v6 + ((uint8_t*)stars_19306C) + 20);
    if ( *(char *)(v6 + ((uint8_t*)stars_19306C) + 20) > -1 && v7 < 8 )
      break;
LABEL_32:
    ;
  }
  EnsureHomeSystemPlanets_7B11A(i);
  v8 = 8;
  if ( (uint8_t)players_197F98[v7].traits[12] )
    v8 = 5;
  EnforceMinSatellites_7B22B(i, v8, (int16_t *)&v26, i);
  sub_7C73D(i);   /* 1.50 7C577: jmp loc_F4B94 - the 1.40 source already has the code after it */
  v24 = v7;
  v23 = i;
  v18 = v26;
  v19 = 113 * i + ((uint8_t*)stars_19306C);
  for ( j = 0; ; ++j )
  {
    v21 = *(int16_t *)(v19 + 2 * j + 74);
    if ( (_WORD)v21 != 0xFFFF && v21 != v26 )
    {
      v22 = (_BYTE *)(17 * v21 + (uint8_t*)planets_1930D4);
      if ( v22[4] == 3 )
        break;
    }
  }
  if ( byte_17846E == -1 )
  {
    v22[5] = 4;
    v22[13] = 10;
    v22[6] = sub_F4C45(v18);
  }
  if ( byte_17844A == -1 )
  {
    if ( (char)v22[5] < 2 )
    {
      v22[5] = 2;
      v22[13] = 5;
    }
    v22[10] = (v22[10] & 1) + 1;
    v22[6] = sub_F4C45(v18);
  }
  if ( byte_178456 == -1 )
  {
    v22[10] = 4;
  }
  else
  {
    if ( byte_17847A != -1 )
    {
LABEL_50:
      i = v23;
      v9 = 3753 * v24 + (uint8_t*)players_197F98;
      v10 = v26;
      *(_WORD *)(v9 + 41) = v26;
      if ( *(_BYTE *)(v9 + 2221) )
        planets_1930D4[v10].size = 3;
      else
        sub_7B4B4(v10);
      sub_7B5E4(v23, v26);
      v11 = 17 * (int16_t)v26;
      if ( *(_BYTE *)(v11 + (uint8_t*)planets_1930D4 + 10) != 2 )
        *(_BYTE *)(v11 + (uint8_t*)planets_1930D4 + 10) = 2;
      v12 = 3753 * v24;
      if ( *(char *)(v12 + (uint8_t*)players_197F98 + 2222) <= 0 )
      {
        if ( *(char *)(v12 + (uint8_t*)players_197F98 + 2222) >= 0 )
        {
LABEL_23:
          if ( (uint8_t)players_197F98[v24].traits[16] )
          {
            planets_1930D4[(int16_t)v26].special = 10;
            stars_19306C[(int16_t)v23].special = 10;
          }
          v15 = (uint8_t*)players_197F98 + 3753 * v24;
          if ( *(_BYTE *)(v15 + 2217) )
          {
            v16 = 0;
          }
          else if ( *(_BYTE *)(v15 + 2218) )
          {
            v16 = 2;
          }
          else
          {
            v16 = 1;
          }
          v17 = 113 * (int16_t)v23;
          sub_7B45C(v26, v16, v24);
          sub_13FA7(v26, *(char *)(((uint8_t*)stars_19306C) + v17 + 20));
          sub_7C107(v23, 4, (int)v25);
          if ( *(_BYTE *)(v17 + ((uint8_t*)stars_19306C) + 40) == 9 )
            *(_BYTE *)(v17 + ((uint8_t*)stars_19306C) + 40) = 0;
          goto LABEL_32;
        }
        v13 = v26;
        v14 = 1;
      }
      else
      {
        v13 = v26;
        v14 = 3;
      }
      sub_7B4DA(v13, v14);
      goto LABEL_23;
    }
    v22[10] = 3;
  }
  v22[6] = sub_F4C45(v18);
  goto LABEL_50;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17844A: using guessed type char byte_17844A;
// 178456: using guessed type char byte_178456;
// 17846E: using guessed type char byte_17846E;
// 17847A: using guessed type char byte_17847A;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0007C6EF) --------------------------------------------------------
void ShufflePlayerOrder_7C6EF(int a1)
{
  int v2; // ecx
  int16_t v3; // dx
  int16_t v4; // si
  int16_t v5; // di

  v2 = 0;
  while ( 1 )
  {
    v3 = Random_1247A0(numPlayers_199998) - 1;
    v4 = Random_1247A0(numPlayers_199998) - 1;
    if ( v3 != v4 )
    {
      v5 = *(_WORD *)(a1 + 2 * v3);
      *(_WORD *)(a1 + 2 * v3) = *(_WORD *)(a1 + 2 * v4);
      *(_WORD *)(a1 + 2 * v4) = v5;
    }
    if ( (int16_t)++v2 >= 100 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BD81 je epilog funkce */
  }
}
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0007C73D) --------------------------------------------------------
int sub_7C73D( int a1)
{
  int v2; // edx
  int v3; // eax
  int result; // eax
  int v5; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 113 * a1;
  v3 = ((uint8_t*)stars_19306C);
  *(_BYTE *)(v2 + ((uint8_t*)stars_19306C) + 40) = 0;
  *(_BYTE *)(v2 + v3 + 41) = -1;
  result = 0;
  do
  {
    v5 = stars_19306C[a1].planetIndex[(int16_t)result];
    if ( v5 > -1 )
      planets_1930D4[v5].special = 0;
    ++result;
  }
  while ( (int16_t)result < 5 );
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007C78E) --------------------------------------------------------
void PlaceHomeWorlds_7C78E()
{
  char *v0; // edi
  int v1; // eax
  int v2; // eax
  _BYTE v3[8]; // [esp+0h] [ebp-10h] BYREF
  _BYTE v4[8]; // [esp+8h] [ebp-8h] BYREF

  qmemcpy(v4, BuildColorRamp_8E5C5(4u, 119, 121), sizeof(v4));
  qmemcpy(v3, BuildColorRamp_8E5C5(4u, 119, 124), sizeof(v3));
  dword_19BFD8 = 25 * numStars_19999A / 20;
  if ( numStars_19999A > 54 )
    dword_19BFD8 = 372;
  if ( strlen(byte_19C2F4) < 0x23 )
  {
    v0 = &byte_19C2F4[-1];
    do
      ++v0;
    while ( *v0 );
    strcpy(v0, asc_17957D);
  }
  SetPageBack_124D7A();
  v1 = LbxCacheLoad_127C27((int)aRaceoptLbx_1, 0, lbxCachePool_193174);
  FlicDraw_12A478(0, 0, v1);
  CopyBackToOff_124E36();
  v2 = GetPictureBufferSize_12DAA4(325, 30);
  dword_19C2E4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v2);
  CreateBlankPicture_12D8F5(325, 30, dword_19C2E4);
  word_19C2F0 = 0;
  strcpy(byte_19C2F4, GetHString_7A990(0xA1u));
  sub_120DB3(4, (int)v4);
  SetFontEffectColors_120DED(2, 1);
  PrintToBitmap_122A6E(0, 0, (int)byte_19C2F4, dword_19C2E4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BF57 je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19999A: using guessed type int16_t numStars_19999A;
// 19BFD8: using guessed type int dword_19BFD8;
// 19C2E4: using guessed type int dword_19C2E4;
// 19C2F0: using guessed type int16_t word_19C2F0;


//----- (0007C8E6) --------------------------------------------------------
_BOOL1 sub_7C8E6( int a1)
{
  _BOOL1 v3; // cl
  int16_t i; // ax
  int v5; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( stars_19306C[a1].spectralClass == 6 )
    return 0;
  v3 = 0;
  for ( i = 0; i < 5 && !v3; ++i )
  {
    v5 = stars_19306C[a1].planetIndex[i];
    if ( v5 > -1 )
      v3 = planets_1930D4[v5].type == 3;
  }
  return v3;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007C94E) --------------------------------------------------------
int16_t PickRandomStarPlanet_7C94E( int a1)
{
  int16_t i; // ax
  int v3; // ebx
  _WORD v5[6]; // [esp+0h] [ebp-Ch] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  memset(v5, 0, 10);
  for ( i = 0; i < 5; ++i )
  {
    v3 = stars_19306C[a1].planetIndex[i];
    if ( v3 != -1 && planets_1930D4[v3].type && planets_1930D4[v3].type < 4u )
      v5[i] = 1;
  }
  return (uint16_t)stars_19306C[a1].planetIndex[(uint16_t)RandomWeightedIndex_FE92D((const uint16_t *)v5, 5)];
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007C9EE) --------------------------------------------------------
char UpgradeGuardedPlanet_7C9EE(uint8_t *a1, int a2)
{
  int v4; // eax
  int v5; // edx
  int v6; // eax
  int v7; // edx
  uint16_t v8; // ax
  uint16_t v9; // ax
  uint16_t v10; // ax
  _WORD v12[22]; // [esp+0h] [ebp-30h] BYREF   /* wave 183: grown to the stack slot (was [10]) */
  /* wave 182: v13..v16 are one 10-byte record in the frame (ebp-1Ch) */
  _BYTE blk7C9EE_v13[10];
#define v13 ((_BYTE *)(blk7C9EE_v13 + 0))
#define v14 (*(int16_t *)(blk7C9EE_v13 + 4))
#define v15 (*(int16_t *)(blk7C9EE_v13 + 6))
#define v16 (*(int16_t *)(blk7C9EE_v13 + 8))
  /* wave 182: v17..v19 are one 10-byte record in the frame (ebp-10h) */
  _BYTE blk7C9EE_v17[10];
#define v17 ((_BYTE *)(blk7C9EE_v17 + 0))
#define v18 (*(int16_t *)(blk7C9EE_v17 + 6))
#define v19 (*(int16_t *)(blk7C9EE_v17 + 8))
  char v20; // [esp+2Ch] [ebp-4h]

  memset(v13, 0, 10);
  memset(v17, 0, 10);
  memset(v12, 0, sizeof(v12));
  v20 = 1;
  switch ( a2 )
  {
    case 10:
      v14 = 1;
      v15 = 1;
      v16 = 1;
      v18 = 1;
      v19 = 1;
      if ( a1[4] == 3 )
        goto LABEL_3;
      v4 = 0;
      do
      {
        v5 = (int16_t)v4++;
        v12[v5] = 1;
      }
      while ( (int16_t)v4 < 10 );
      break;
    case 11:
    case 14:
      goto LABEL_8;
    case 12:
      v14 = 1;
LABEL_8:
      v15 = 1;
      v16 = 1;
      v18 = 1;
      v19 = 1;
      v12[8] = 1;
      v12[9] = 1;
      break;
    case 13:
      v15 = 1;
      v16 = 1;
      v18 = 1;
      v19 = 1;
      if ( a1[4] == 3 )
      {
LABEL_3:
        v20 = 0;
      }
      else
      {
        v6 = 0;
        do
        {
          v7 = (int16_t)v6++;
          v12[v7] = 1;
        }
        while ( (int16_t)v6 < 10 );
      }
      break;
    default:
      break;
  }
  a1[4] = 3;
  v8 = RandomWeightedIndex_FE92D((const uint16_t *)v13, 5);
  if ( v8 > (int)a1[5] )
    a1[5] = v8;
  v9 = RandomWeightedIndex_FE92D((const uint16_t *)v17, 5);
  if ( v9 > (int)a1[10] )
    a1[10] = v9;
  if ( v20 )
  {
    v10 = RandomWeightedIndex_FE92D((const uint16_t *)v12, 10);
    if ( v10 > (int)a1[8] )
      a1[8] = v10;
  }
  sub_8C6C0(a1[2], (int)((uint8_t*)a1 - (uint8_t*)planets_1930D4) / 17);
  return sub_7CB7C(((uint8_t*)stars_19306C) + 113 * a1[2], a2);
#undef v13
#undef v14
#undef v15
#undef v16
#undef v17
#undef v18
#undef v19
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007CB7C) --------------------------------------------------------
char sub_7CB7C(uint8_t* a1, int a2)
{
  _BOOL1 v3; // ch
  int v4; // edi
  int v5 = 0; // eax
  int v6; // edx
  int16_t i; // cx
  char *v8; // esi
  char v10[200]; // [esp+0h] [ebp-5Ah] BYREF
  int v11; // [esp+C8h] [ebp+6Eh]
  int v12; // [esp+CCh] [ebp+72h]
  int v13; // [esp+D0h] [ebp+76h]
  int16_t v14; // [esp+D4h] [ebp+7Ah] BYREF
  char v15; // [esp+D8h] [ebp+7Eh]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = 0;
  v12 = -1;
  v4 = 2;
  v13 = (a1 - ((uint8_t*)stars_19306C)) / 113;
  v15 = 0;
  GetPlayerName_784A0(a2, v10);
  if ( a2 == 12 )
  {
    v4 = 2710;
  }
  else if ( a2 == 13 )
  {
    v4 = 3918;
  }
  LOWORD(v5) = 0;
  while ( (int16_t)v5 < 5 && !v3 )
  {
    v11 = 113 * (int16_t)v13;
    v6 = *(int16_t *)(((uint8_t*)stars_19306C) + v11 + 2 * (int16_t)v5 + 74);
    if ( v6 > -1 )
      v3 = planets_1930D4[v6].special > 0;
    LOWORD(v5) = v5 + 1;
  }
  if ( v3 && (v5 = v4 >> *(_BYTE *)(a1 + 40), (v5 & 1) != 0) )
  {
    v15 = 1;
    if ( (int16_t)v12 == -1 )
    {
      for ( i = 0; i < 5; ++i )
      {
        v5 = stars_19306C[(int16_t)v13].planetIndex[i];
        if ( v5 > -1 )
        {
          v5 *= 17;
          *(_BYTE *)((uint8_t*)planets_1930D4 + v5 + 15) = 0;
        }
      }
    }
    else
    {
      LOBYTE(v5) = 17 * v12;
      planets_1930D4[(int16_t)v12].special = 0;
    }
  }
  else if ( !v3 )
  {
    v15 = 1;
  }
  if ( v15 )
  {
    v8 = (char *)(a1 + 40);
    do
      LOBYTE(v5) = sub_F4D46(v13, &v14, v8, 1, v4);   /* 1.50 7CCA0: call sub_F4D46 - the 1.40 source already has it */
    while ( *v8 <= 0 );
  }
  return v5;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007CCB5) --------------------------------------------------------
// PORT (vlna 84): funkce VRACI vybranou orbitu - asm konci
// `jmp loc_7BF55`, kde je `mov eax, edx` (v `edx` je `v1`). IDA ji
// prohlasila za `void` a hodnotu zahodila; volajici `EnsureHomeSystemPlanets_7B11A` pak
// pracoval s neinicializovanym `v4`.
int16_t sub_7CCB5( int a1)
{
  int16_t v1; // dx
  int v2; // esi
  int16_t v3; // bx
  int16_t v4; // cx
  int16_t v5; // ax
  int16_t i; // ax
  int16_t v7; // cx

  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  v1 = -1;
  v2 = 0;
  v3 = 0;
  while ( !v3 )
  {
    v4 = Random_1247A0(5u) - 1;
    if ( v4 > -1 && v4 < 5 )
    {
      v5 = (uint16_t)stars_19306C[a1].planetIndex[v4];
      if ( v5 == -1 || v5 > -1 && v5 < numPlanets_1999A2 && planets_1930D4[g_orion150 ? v5 : numPlanets_1999A2].type != 3 )   /* 1.50 7CD1A: cwde */
      {
        v3 = 1;
        v1 = v4;
      }
      if ( (int16_t)++v2 > 100 )
        break;
    }
  }
  for ( i = 0; i < 5 && !v3; ++i )
  {
    v7 = (uint16_t)stars_19306C[a1].planetIndex[i];
    if ( v7 == -1 || planets_1930D4[v7].type != 3 )
    {
      v3 = 1;
      v1 = i;
    }
  }
  if ( v1 == -1 )
    v1 = Random_1247A0(5u) - 1;   /* vlna 84: asm `mov edx, eax / dec edx` */
  return v1;                   /* vlna 84: asm `loc_7BF55: mov eax, edx` */
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0007CDA3) --------------------------------------------------------
int sub_7CDA3(_WORD *a1, _WORD *a2)
{
  if ( *a2 == *a1 )
    return 0;
  if ( *a2 <= *a1 )
    return 1;
  return -1;
}


//----- (0007CDC0) --------------------------------------------------------
int sub_7CDC0(_DWORD *a1, _DWORD *a2)
{
  return *a1 - *a2;
}


//----- (0007CDC5) --------------------------------------------------------
void sub_7CDC5()
{
  int16_t v0; // ax
  int v1; // edx
  int16_t v2; // ax
  int16_t v3; // cx
  int16_t v4; // si
  int16_t i; // bx
  int v6 = 0; // eax
  int16_t j; // bx
  char v8; // bl
  unsigned int v9; // esi
  int16_t v10; // di
  char v11; // bh
  int16_t v12; // si
  int16_t v13; // ax
  int v14; // edx
  int v15; // esi
  char v16; // bl
  int v17; // eax
  _WORD v18[72]; // [esp+0h] [ebp-FEh] BYREF
  _WORD v19[72]; // [esp+90h] [ebp-6Eh] BYREF
  _BYTE v20[72]; // [esp+120h] [ebp+22h] BYREF
  int v21; // [esp+168h] [ebp+6Ah]
  unsigned int v22; // [esp+16Ch] [ebp+6Eh]
  unsigned int v23; // [esp+170h] [ebp+72h]
  int v24; // [esp+174h] [ebp+76h]
  int v25; // [esp+178h] [ebp+7Ah]
  int v26; // [esp+17Ch] [ebp+7Eh]

  v0 = ScaleToMapScale_7926C(mapMaxX_199A0C);
  v1 = v0 * v0;
  v2 = ScaleToMapScale_7926C(mapMaxY_199A0A);
  v3 = 0;
  v23 = v2 * v2 + v1;
  if ( byte_19A006 == -1 )
  {
    if ( (uint8_t)byte_19C319 <= 0x14u )
      LOBYTE(v6) = byte_19C319;
    else
      LOBYTE(v6) = 20;
  }
  else
  {
    v4 = 0;
    for ( i = 0; i < numStars_19999A; ++i )
    {
      if ( IsOrionStar_7A115(i)
        || sub_798C4(i)
        || sub_7987A(i)
        || sub_7C396(i)
        || sub_79001(i)
        || stars_19306C[i].spectralClass == 6 )
      {
        ++v4;
      }
    }
    v6 = numStars_19999A - v4;
    if ( byte_19A006 <= v6 )
      LOBYTE(v6) = byte_19A006;
    v23 = 0;
    byte_19A006 = v6;
  }
  byte_19C319 = v6;
  if ( !(_BYTE)v6 )
    goto LABEL_48;
  memset(v19, 0, sizeof(v19));
  memset(v20, 0, sizeof(v20));
  memset(v18, -1, sizeof(v18));
  for ( j = 0; j < numStars_19999A; ++j )
  {
    if ( !IsOrionStar_7A115(j)
      && !sub_7C396(j)
      && !sub_798C4(j)
      && !sub_7987A(j)
      && !sub_79001(j)
      && stars_19306C[j].spectralClass != 6 )
    {
      v19[j] = 1;
    }
  }
  v24 = 0;
LABEL_47:
  if ( (uint8_t)byte_19C319 <= (int16_t)v24 )
LABEL_48:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7BD7A je epilog funkce */
  v25 = 0;
  v8 = 0;
  if ( 2 * v3 <= 1 )
    v9 = 1;
  else
    v9 = 2 * v3;
  v10 = -1;
  v22 = v23 / v9;
  while ( 1 )
  {
    v11 = 1;
    v12 = 0;
    v26 = RandomWeightedIndex_FE92D((const uint16_t *)v19, numStars_19999A);
    while ( v12 < v3 && v11 )
    {
      v13 = v18[v12];
      v21 = (int16_t)v26;
      if ( sub_7B0B4(v26, v13) < v22 )
        v11 = 0;
      ++v12;
    }
    if ( v11 )
      break;
    if ( (int16_t)++v25 > 250 )
      goto LABEL_43;
LABEL_44:
    if ( v8 )
    {
      if ( v10 != -1 )
      {
        v14 = 113 * v10;
        v15 = ((uint8_t*)stars_19306C);
        v16 = *(_BYTE *)(v14 + ((uint8_t*)stars_19306C) + 40);
        *(_BYTE *)(v14 + ((uint8_t*)stars_19306C) + 40) = 9;
        *(_BYTE *)(v14 + v15 + 100) = v16;
        ++v24;
        v20[v10] = 1;
        v19[v10] = 0;
        v17 = v3++;
        v18[v17] = v10;
        goto LABEL_47;
      }
      goto LABEL_48;
    }
  }
  v10 = v26;
LABEL_43:
  v8 = 1;
  goto LABEL_44;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 19A006: using guessed type char byte_19A006;
// 19C319: using guessed type char byte_19C319;


//----- (0007D036) --------------------------------------------------------
_BOOL1 sub_7D036()
{
  char v0; // dl

  v0 = 1;
  if ( (uint16_t)byte_199BF1 <= 9u )
    return *(int32_t *)(dword_19C038 + 4 * byte_199BF1) <= 0;   /* wave 182: signed (jle) */
  return v0;
}
// 199BF1: using guessed type char byte_199BF1;
// 19C038: using guessed type int dword_19C038;


