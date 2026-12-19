#include <stdarg.h>
#include "orion_common.h"

/* planet generation (0x8BC39 - 0x8E4E0) */

//----- (0008BC39) --------------------------------------------------------
void TrimPlanets_8BC39_131(int a1)
{
  int16_t i; // ax
  int v2; // ecx
  int16_t *v3; // eax
  uint8_t v4; // bl
  int v5; // edx
  int16_t v6; // dx
  int16_t j; // bx
  int16_t v8; // ax
  int v9; // eax
  int16_t v10; // [esp+0h] [ebp-54h]
  _BYTE v11[72]; // [esp+4h] [ebp-50h] BYREF
  int v12; // [esp+4Ch] [ebp-8h]
  int v13; // [esp+50h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_54 (word ptr): read as a word */
  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  // PORT (vlna 84): `v10` ([ebp-54h]) je SPILLNUTE EAX, tedy `a1` - maximalni
  // pocet planet. asm: `enter 50h, 0 / push eax`, cteni pres
  // `movsx eax, [ebp+var_54]`. IDA z nej udelala neinicializovanou lokalku,
  // takze podminka `numPlanets_1999A2 - v13 >= v10` byla nesmyslna a `while` se
  // tocil donekonecna (zmereno hlidacem: TrimPlanets_8BC39 <- InitNewGame_12479).
  // POZOR: `LOWORD(a1) = numPlanets_1999A2` prepisuje `a1`, takze se musi ulozit
  // DRIV - v asm je `push eax` uplne prvni instrukce po `enter`.
  v10 = (int16_t)a1;
  LOWORD(a1) = numPlanets_1999A2;
  v12 = a1;
  v13 = sub_8BE4D();
  if ( numPlanets_1999A2 - (int16_t)v13 >= v10 )
  {
    memset(v11, 0, sizeof(v11));
    for ( i = 0; i < 8; ++i )
    {
      if ( i < numPlayers_199998 )
        v11[planets_1930D4[(int16_t)players_197F98[i].homePlayerId].star] = 1;
    }
    if ( !IsMemPoolReady_110B5C() )
    {
      _wcpp_1_unwind_leave(
        0,
        1,
        "Colony Planets: %d  Max: %d  Planet Count: %d  Removing %d planets",
        numPlanets_1999A2 - (int16_t)v13,
        v10,
        numPlanets_1999A2,
        numPlanets_1999A2 - (int16_t)v13 - v10);
      DebugPause_6497C();
    }
    dword_19C2D0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 6120);
    qmemcpy((void *)dword_19C2D0, (void *)(uint8_t*)planets_1930D4, 0x17E8u);
    qmemcpy((_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 8136), (void *)stars_19306C, 0x1FC8u);
    while ( numPlanets_1999A2 - (int16_t)v13 >= v10 )
    {
      v2 = (int16_t)(Random_1247A0(numPlanets_1999A2) - 1);
      v3 = (int16_t *)(dword_19C2D0 + 17 * v2);
      v4 = *((_BYTE *)v3 + 2);
      if ( *v3 != -2 && !v11[v4] )
      {
        v5 = stars_19306C[v4].planetIndex[v2];
        if ( v5 > -1 && *(_BYTE *)(17 * v5 + dword_19C2D0 + 4) != 2 )
        {
          --numPlanets_1999A2;
          *v3 = -2;
        }
      }
    }
    sub_8BC03();
    v6 = 0;
    for ( j = 0; j < (int16_t)v12; ++j )
    {
      if ( *(int16_t *)(dword_19C2D0 + 17 * j) != -2 )
      {
        v8 = sub_8CEAC(j);
        if ( v8 != -1 )
          players_197F98[v8].homePlayerId = v6;
        _wcpp_1_unwind_leave(0, 10, "Moving planet %d to planet %d", j, v6);
        v9 = 17 * v6;
        qmemcpy((void *)(v9 + (uint8_t*)planets_1930D4), (void *)(dword_19C2D0 + 17 * j), 0x11u);
        stars_19306C[*(uint8_t *)((uint8_t*)planets_1930D4 + v9 + 2)].planetIndex[*(uint8_t *)((uint8_t*)planets_1930D4 + v9 + 3)] = v6++;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19C2D0: using guessed type int dword_19C2D0;


//----- (0008BE4D) --------------------------------------------------------
int sub_8BE4D()
{
  int v0; // esi
  int16_t i; // bx
  int16_t j; // cx

  v0 = 0;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    for ( j = 0; j < 5; ++j )
    {
      if ( stars_19306C[i].planetIndex[j] > -1 && sub_79CD2(i, j) == 2 )
        ++v0;
    }
  }
  return v0;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008BEAB) --------------------------------------------------------
/* vlna 89i: VRACI vybrany typ planety - asm konci `mov al, dl / jmp
   locret_8BBFC` a volajici `GeneratePlanetAttributes_8C5D7` dela `call PickPlanetPicture_8BEAB / mov dl, al /
   mov [ecx+eax+8], dl`. IDA navratovou hodnotu zahodila (funkce byla `void`)
   a v obou vetvich nize zahodila i vysledek `RandomWeightedIndexBytes_FE8DA`, ze ktereho se `dl`
   plni. Dusledkem bylo, ze planeta[+8] dostavala NEINICIALIZOVANOU lokalku
   (`variable 'v5' is possibly undefined` v GeneratePlanetAttributes_8C5D7).
   ZMERENO proti SAVE10.GAM: z 17 poli zaznamu planety sedelo 15, spatne byla
   prave +8 (max 222 misto 9) a od nej odvozene +11 (max 64 misto 3, pocita se
   jako `byte_17D81C[planeta[+8]]` v sub_8BFA3). Odtud slo cele rozbite
   hospodarstvi: farmaru 128 misto 4 a nulove jidlo kolonie. */
char PickPlanetPicture_8BEAB( int a1)
{
  char v2; // dl
  int v3; // edi
  int16_t v4; // ax
  int v5; // ebx
  int v6; // esi
  char v7; // dh
  int16_t v8; // cx
  char v9; // dh
  _BYTE v10[12]; // [esp+0h] [ebp-14h] BYREF
  int v11; // [esp+Ch] [ebp-8h]
  int16_t v12; // [esp+10h] [ebp-4h]

  v2 = -1;
  v3 = a1;
  v4 = 0;
  while ( byte_199F2F )
  {
    if ( (uint8_t)byte_199F2F <= 1u )
    {
      v5 = v4;
      v11 = 4 * v4;
      v6 = v11 + a1;
      goto LABEL_7;
    }
    if ( byte_199F2F != 2 )
      goto LABEL_11;
    v5 = v4;
    v11 = 4 * v4;
    v7 = byte_17D7CF[v11 + a1];
LABEL_10:
    v10[v5] = v7;
LABEL_11:
    if ( ++v4 >= 10 )
    {
      if ( byte_19C31A )
      {
        v8 = 0;
        v9 = 0;
        v12 = 0;
        do
        {
          if ( v10[v9] && byte_17D81C[v9] )
          {
            ++v8;
            v12 = v9;
          }
          ++v9;
        }
        while ( v9 < 10 );
        if ( v8 == 1 )
          v2 = v12;
      }
      if ( v2 == -1 )
      {
        /* vlna 89i: asm loc_8BF61/loc_8BF7B - obe vetve plni `dl` (= v2)
           z navratove hodnoty RandomWeightedIndexBytes_FE8DA; varianta s byte_19C31A opakuje,
           dokud `byte_17D81C[v2]` neni nenulove. */
        if ( byte_19C31A )
        {
          do
            v2 = (char)RandomWeightedIndexBytes_FE8DA((const uint8_t *)v10, 10);
          while ( !byte_17D81C[v2] );
        }
        else
        {
          v2 = (char)RandomWeightedIndexBytes_FE8DA((const uint8_t *)v10, 10);
        }
      }
      return v2;   /* vlna 89i: epilog vraci DL */
    }
  }
  v5 = v4;
  v6 = v3 + 4 * v4;
LABEL_7:
  v7 = byte_17D7A7[v6];
  goto LABEL_10;
}
// 199F2F: using guessed type char byte_199F2F;
// 19C31A: using guessed type char byte_19C31A;


//----- (0008BFA3) --------------------------------------------------------
char sub_8BFA3( int a1, int a2)
{
  int v3; // edx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  if ( IsNormalStar_792A9(a1) || stars_19306C[v3].special == 11 )
    return byte_17D81C[planets_1930D4[a2].climate];
  else
    return 0;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008BFE0) --------------------------------------------------------
char GetPlanetGravity_8BFE0( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 17 * a1 + (uint8_t*)planets_1930D4;
  if ( *(uint8_t *)(v1 + 10) >= 5u )
    return 0;
  else
    return gravityTable_17D72A[5 * *(uint8_t *)(v1 + 10) + *(uint8_t *)(v1 + 5)];
}
// 8BFFE: conditional instruction was optimized away because eax.4<100u
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008C01E) --------------------------------------------------------
char sub_8C01E( int a1, int a2)
{
  int v3; // edx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  if ( IsNormalStar_792A9(a1) || stars_19306C[v3].special == 11 )
    return byte_17D7FC[planets_1930D4[a2].size];
  else
    return 0;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008C05B) --------------------------------------------------------
char RollPlanetMinerals_8C05B( int a1)
{
  int16_t v2; // dx
  uint8_t v3; // al
  int16_t v4; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = Random_1247A0(0xAu);
  v3 = stars_19306C[a1].spectralClass;
  v4 = v2 - 1;
  if ( v3 > 5u )
    return -1;
  else
    return byte_17D6EE[6 * v4 + (char)v3];
}
// 19306C: using guessed type int stars_19306C;


//----- (0008C099) --------------------------------------------------------
void sub_8C099(int a1, unsigned int a2)
{
  int16_t v2; // si
  int v3; // ecx
  _WORD *v4; // eax
  int v5; // edx
  int v6 = 0; // ebx
  int i; // edx
  int16_t v8; // si
  int v9; // ebx
  int v10; // edx
  int v11; // ebx
  int v12; // eax
  int v13; // ebx
  int v14; // eax
  int v15; // eax
  int v16; // esi
  int16_t v17; // ax
  int v18; // eax
  _WORD *v19; // eax
  int v20 = 0; // eax
  _WORD *v21; // eax
  int16_t j; // si
  _WORD *v23; // eax
  _WORD *v24; // eax
  int16_t v25; // ax
  _WORD *v26; // eax
  int16_t k; // si
  int16_t v28; // ax
  int16_t v29; // ax
  _WORD v30[12]; // [esp+0h] [ebp-Eh]
  _WORD v31[12]; // [esp+18h] [ebp+Ah]
  _BYTE v32[12]; // [esp+30h] [ebp+22h] BYREF
  _WORD v33[4]; // [esp+3Ch] [ebp+2Eh]
  char v34[4]; // [esp+44h] [ebp+36h] BYREF
  _DWORD *v35; // [esp+48h] [ebp+3Ah]
  _DWORD *v36; // [esp+4Ch] [ebp+3Eh]
  int v37; // [esp+50h] [ebp+42h]
  int v38; // [esp+54h] [ebp+46h]
  _DWORD *v39; // [esp+58h] [ebp+4Ah]
  unsigned int v40; // [esp+5Ch] [ebp+4Eh]
  int v41; // [esp+60h] [ebp+52h] BYREF
  int v42; // [esp+64h] [ebp+56h]
  int v43; // [esp+68h] [ebp+5Ah]
  int v44; // [esp+6Ch] [ebp+5Eh]
  int v45; // [esp+70h] [ebp+62h]
  int v46; // [esp+74h] [ebp+66h]
  int v47; // [esp+78h] [ebp+6Ah]
  int v48; // [esp+7Ch] [ebp+6Eh]
  int v49; // [esp+80h] [ebp+72h]
  int v50; // [esp+84h] [ebp+76h]
  int v51; // [esp+88h] [ebp+7Ah]
  char v52; // [esp+8Ch] [ebp+7Eh]

  v45 = 20;
  v41 = 0;
  // PORT (vlna 81): `loc_1D4BC` NENI navesti, ale KONSTANTA - asm ma
  // `mov edx, (offset loc_1D4BC+4)`, tedy prosté 0x1D4C0 = 120000 (velikost
  // bufferu hvezdne mapy). V portu se misto toho pouzila ADRESA zaslepky,
  // takze `AllocateNextBlock_110D3C` dostal nesmyslnou velikost, alokace selhala a hra
  // spadla v uklidovem retezu (zmereno: sub_8C099 -> AllocateNextBlock_110D3C ->
  // AbortBlockTooSmall_110F3A -> ShutdownSystems_113DBD). Trida chyby je v prirucce jako
  // "Konstanta jako navesti".
  MarkBlock_1112EC(mainPool_192ED4, 120000);
  v43 = 0;
  v39 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 120000);
  v2 = 6;
  v36 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40000);
  v3 = 0;
  v35 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 20000);
  ServiceAudioTick_FE8BE((int)v35, 20000, a1, (int16_t *)a2);
  do
  {
    HIWORD(v6) = HIWORD(dword_192EF0);
    v4 = LbxReload_126AFD((int)aStarbgLbx_0, v2, dword_192EF0);
    v5 = (int16_t)v3;
    LOWORD(v6) = *v4;
    v31[(int16_t)v3] = *v4;
    v2 += 4;
    ++v3;
    v30[v5] = v4[1];
  }
  while ( (int16_t)v3 < 12 );
  for ( i = 0; ; ++i )
  {
    LOWORD(v4) = (uint8_t)byte_199F0D;
    if ( (int16_t)i >= (uint8_t)byte_199F0D )
      break;
    ServiceAudioTick_FE8BE(0, i, v6, (int16_t *)a2);
    v6 = 0;
    do
    {
      v8 = Random_1247A0(0xCu) - 1;
      if ( !v32[v8] )
        a2 = 1;
      if ( (int16_t)++v6 > 240 )
        a2 = 1;
    }
    while ( !(_WORD)a2 );
    v33[(int16_t)i] = v8;
    ServiceAudioTick_FE8BE((int16_t)i, i, v6, (int16_t *)a2);
  }
  v9 = v45;
  v10 = ScaleToMapScale_7926C(165);
  v48 = v10 + v9;
  v11 = v45;
  v12 = ScaleToMapScale_7926C(130);
  v49 = v12 + v11;
  v13 = 400 - v12;
  v14 = 506 - v10;
  v47 = v13;
  v51 = 506 - v10;
  while ( 1 )
  {
    ++v43;
    ServiceAudioTick_FE8BE(0, v10, v13, (int16_t *)a2);
    if ( (int16_t)v43 > 100 )
      break;
    memset(v32, 0, sizeof(v32));
    memset(v34, -1, sizeof(v34));
    memset(v39, 0, 120000);
    memset(v36, 0, 40000);
    v15 = memset(v35, 0, 20000);
    ServiceAudioTick_FE8BE(v15, 0, 20000, (int16_t *)a2);
    v40 = Random_1247A0((int16_t)(506 - v31[0]));
    a2 = Random_1247A0((int16_t)(400 - v30[0]));
    v16 = (int16_t)v40;
    *(_BYTE *)(dword_193068 + 4) = v33[0];
    /* vlna 89k: asm `mov eax, esi / call ScaleFromMapScale_7927F / mov edx, eax /
       mov [dword_18B068], dx` a pak totez pro `di` do +2 - navratove hodnoty
       IDA zahodila a nechala v17/v18 neinicializovane */
    v17 = ScaleFromMapScale_7927F(v16);
    *(_WORD *)dword_193068 = v17;
    v10 = (int16_t)a2;
    v18 = ScaleFromMapScale_7927F(v10);
    v13 = v18;
    v19 = (_WORD *)dword_193068;
    *(_WORD *)(dword_193068 + 2) = v13;
    if ( (uint8_t)byte_199F0D <= 1u )
      goto LABEL_40;
    v37 = ((int16_t)v45 + (int16_t)v48) * ((int16_t)v45 + (int16_t)v48);
    v38 = ((int16_t)v45 + (int16_t)v49) * ((int16_t)v45 + (int16_t)v49) + v37;
    v13 = 10;
    v41 = 0;
    LOWORD(v20) = sub_8E341(v16, (int16_t)a2, 10, 10, v51, v47, v38, (int)v39, (int16_t *)&v41, 30000);
    ServiceAudioTick_FE8BE(0, (int16_t)a2, 10, (int16_t *)a2);
    LOWORD(v14) = (uint8_t)byte_199F0D;
    if ( (uint8_t)byte_199F0D <= (int16_t)v41 )
    {
      v10 = (int)v36;
      v46 = 1;
      v50 = 0;
      *(_WORD *)v36 = v40;
      v21 = v35;
      *(_WORD *)(v10 + 2) = a2;
      v44 = 0;
      *v21 = 1;
      ServiceAudioTick_FE8BE((int)v21, v10, 10, (int16_t *)a2);
      while ( (int16_t)v44 < (int16_t)v41 && !(_WORD)v50 )
      {
        v52 = 1;
        for ( j = 0; j < (int16_t)v46 && !(_WORD)v50 && v52; ++j )
        {
          v23 = &v39[(int16_t)v44];
          LOWORD(v10) = *v23;
          LOWORD(a2) = v23[1];
          v24 = &v36[j];
          v42 = v10;
          LOWORD(v10) = *v24;
          v25 = v24[1];
          if ( (_WORD)v10 != (_WORD)v42 || (_WORD)a2 != v25 )
          {
            v13 = (int16_t)v10;
            v10 = (int16_t)a2;
            if ( sub_7B0FB(v42, a2, v13, v25) < v38 )
              v52 = 0;
          }
        }
        if ( v52 )
        {
          a2 = (unsigned int)&v36[(int16_t)v46];
          v26 = (_WORD *)v35 + (int16_t)v46++;
          qmemcpy((void *)a2, &v39[(int16_t)v44], 4u);
          *v26 = 1;
          if ( (int16_t)v46 >= 10000 )
            v50 = 1;
        }
        ++v44;
      }
      ServiceAudioTick_FE8BE(v44, v10, v13, (int16_t *)a2);
      LOWORD(v19) = (uint8_t)byte_199F0D;
      if ( (uint8_t)byte_199F0D <= (int16_t)v46 )
      {
        for ( k = 0; ; ++k )
        {
          LOWORD(v19) = (uint8_t)byte_199F0D;
          if ( k >= (uint8_t)byte_199F0D )
            break;
          v13 = 5 * k;
          a2 = (int16_t)RandomWeightedIndex_FE92D((const uint16_t *)v35, v46);
          *(_BYTE *)(dword_193068 + v13 + 4) = v33[k];
          /* vlna 89k: asm `mov edx, edi / shl edx, 2 / add edx, [var_44] /
             movsx eax, word ptr [edx] / call ScaleFromMapScale_7927F` - souradnice se berou
             z vybraneho kandidata (v36) a navratova hodnota jde do zaznamu */
          v28 = ScaleFromMapScale_7927F(*(int16_t *)((char *)v36 + 4 * (int16_t)a2));
          *(_WORD *)(v13 + dword_193068) = v28;
          v29 = ScaleFromMapScale_7927F(*(int16_t *)((char *)v36 + 4 * (int16_t)a2 + 2));
          v10 = dword_193068;
          *(_WORD *)(dword_193068 + v13 + 2) = v29;
          v19 = (_WORD *)v35 + a2;
          *v19 = 0;
        }
LABEL_40:
        ServiceAudioTick_FE8BE(0, v10, v13, (int16_t *)a2);
        ReleaseBlock_1113CC(mainPool_192ED4, v10);
        LoadStarBackgrounds_8DA07(v10, v13, (int16_t *)a2);
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFD je epilog funkce */
      }
      ServiceAudioTick_FE8BE(0, v10, v13, (int16_t *)a2);
      v13 = 20;
      v14 = (int16_t)v43 / 20;
      v10 = (int16_t)v43 % 20;
      if ( v10 )
        continue;
    }
    v45 -= 10;
  }
  byte_199F0D = 1;
  goto LABEL_40;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 192EF0: using guessed type int dword_192EF0;
// 193068: using guessed type int dword_193068;
// 199F0D: using guessed type char byte_199F0D;


//----- (0008C4D3) --------------------------------------------------------
char sub_8C4D3( int a1)
{
  unsigned int v1; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  byte_199F0D = 0;
  if ( dword_192EF0 )
  {
    switch ( a1 )
    {
      case 0:
        LOBYTE(a1) = Random_1247A0(2u) - 1;
        goto LABEL_6;
      case 1:
        v1 = 2;
        goto LABEL_5;
      case 2:
        v1 = 3;
LABEL_5:
        LOBYTE(a1) = Random_1247A0(v1);
        goto LABEL_6;
      case 3:
        LOBYTE(a1) = Random_1247A0(3u) + 1;
LABEL_6:
        byte_199F0D = a1;
        break;
      default:
        return a1;
    }
  }
  return a1;
}
// 192EF0: using guessed type int dword_192EF0;
// 199F0D: using guessed type char byte_199F0D;


//----- (0008C527) --------------------------------------------------------
char RollStarPlanetCount_8C527( int a1)
{
  int16_t v2; // cx
  int v3; // eax
  char v4; // dl
  int16_t v5; // cx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = Random_1247A0(0xAu);
  v3 = 113 * a1 + ((uint8_t*)stars_19306C);
  v4 = 0;
  v5 = v2 - 1;
  if ( *(_BYTE *)(v3 + 22) < 6u )
    return byte_17D680[6 * v5 + *(uint8_t *)(v3 + 22)];
  return v4;
}
// 19306C: using guessed type int stars_19306C;


//----- (0008C567) --------------------------------------------------------
// PORT (vlna 83): funkce VRACI vybrany slot satelitu - asm konci
// `mov al, cl / jmp locret_8BBFC`, kde `cl` je vysledek `RandomWeightedIndexBytes_FE8DA`.
// IDA ji prohlasila za `void` a index zahodila, takze volajici `AddRandomPlanet_8E280`
// zapisoval planetu na neinicializovany index a pole satelitu zustalo
// prazdne -> hra skoncila hlaskou "Found no satellites after 3_MIN
// enforcement".
char PickPlanetOrbit_8C567( int a1)
{
  int v1; // eax
  int v2; // edx
  int v3; // ebx
  char v4; // bl
  _DWORD v6[3]; // [esp+4h] [ebp-18h]
  int16_t v7; // [esp+10h] [ebp-Ch]
  char v8; // [esp+12h] [ebp-Ah]
  _BYTE v9[8]; // [esp+14h] [ebp-8h] BYREF

  // PORT (vlna 84): asm kopiruje 15 BAJTU z tabulky `byte_8BB39` v kodovem
  // segmentu (`mov esi, offset byte_8BB39 / movsd movsd movsd movsw movsb`).
  // Jsou to vahy orbit: pro kazdy z 5 slotu tri hodnoty podle stari galaxie
  // (`galaxyAge_199CB3`), index `3 * slot + stari`.
  // IDA z prvnich osmi bajtu udelala dve konstanty (0x120A1419, 0x14111614),
  // ale zbylych sedm nahradila vyrazy nad `dword_8BB3C` - a to je NAVESTI,
  // ne data. V portu z toho vyslo smeti, casto same nuly; `RandomWeightedIndexBytes_FE8DA` pak
  // vracela -1, `*(int16_t *)(... 2*(-1) + 74)` cetlo jine pole nez -1,
  // priznak `v4` zustal 0 a `while (1)` se tocil DONEKONECNA.
  // Zmereno hlidacem (REORION2_WATCHDOG): zasobnik
  // PickPlanetOrbit_8C567 -> AddRandomPlanet_8E280 -> sub_8DAE8 -> InitNewGame_12479.
  // Bajty vytazene z Debug/diss/Orion2.exe.lst (0x8BB39..0x8BB47).
  static const uint8_t orbitW[15] = {
    0x19, 0x14, 0x0A,
    0x12, 0x14, 0x16,
    0x11, 0x14, 0x1E,
    0x0F, 0x14, 0x21,
    0x19, 0x14, 0x05
  };
  v1 = 0;
  do
  {
    v2 = (int16_t)v1;
    v3 = 3 * (int16_t)v1++ + (uint8_t)galaxyAge_199CB3;
    v9[v2] = orbitW[v3];
  }
  while ( (int16_t)v1 < 5 );
  v4 = 0;
  while ( 1 )
  {
    // vlna 83: index ze `RandomWeightedIndexBytes_FE8DA` se v asm drzi v ECX a na konci se vraci
    // (`mov al, cl`); dekompilat ho zahazoval.
    char slot = (char)RandomWeightedIndexBytes_FE8DA((const uint8_t *)v9, 5);
    if ( stars_19306C[a1].planetIndex[(int16_t)slot] == -1 )
      v4 = 1;
    if ( v4 )
      return slot;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog */
  }
}
// 8BB3C: using guessed type int[3];
// 19306C: using guessed type int stars_19306C;
// 199CB3: using guessed type char galaxyAge_199CB3;


//----- (0008C5D7) --------------------------------------------------------
int GeneratePlanetAttributes_8C5D7( int a1)
{
  int16_t v1; // cx
  int16_t v2; // bx
  char v3; // al
  int16_t v4; // ax
  char v5; // al
  char v6; // al
  int16_t v7; // dx
  int16_t v9; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  planets_1930D4[numPlanets_1999A2].star = a1;
  planets_1930D4[numPlanets_1999A2].size = RollPlanetSize_8C7D1();
  v2 = v1;
  v3 = RollPlanetMinerals_8C05B(v1);
  planets_1930D4[numPlanets_1999A2].minerals = v3;
  GetClimateMineralModifier_8CD02(v3);
  LOBYTE(v1) = GetPlanetGravity_8BFE0(numPlanets_1999A2);
  v4 = numPlanets_1999A2;
  planets_1930D4[numPlanets_1999A2].gravity = v1;
  v9 = RollPlanetClimate_8CD55(v4);
  planets_1930D4[numPlanets_1999A2].unknown1 = v9;
  v5 = PickPlanetPicture_8BEAB(v9);   /* vlna 89i: asm `call PickPlanetPicture_8BEAB / mov dl, al` */
  planets_1930D4[numPlanets_1999A2].climate = v5;
  v6 = Random_1247A0(3u);
  v7 = numPlanets_1999A2;
  planets_1930D4[numPlanets_1999A2].bg = v6 - 1;
  return sub_8C6C0(v2, v7);
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0008C6C0) --------------------------------------------------------
int sub_8C6C0( int a1, int a2)
{
  int v2; // esi
  char v4; // dl
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 17 * a2;
  *(_BYTE *)(v2 + (uint8_t*)planets_1930D4 + 13) = sub_8C01E(a1, a2);
  v4 = sub_8BFA3(a1, a2);
  result = (uint8_t*)planets_1930D4;
  *(_WORD *)(v2 + (uint8_t*)planets_1930D4) = -1;
  *(_BYTE *)(v2 + result + 11) = v4;
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008C6FE) --------------------------------------------------------
int16_t RollOrbitContents_8C6FE( int a1, unsigned int a2)
{
  char v4; // dl
  _BOOL1 i; // al
  char v6; // bl
  char v7; // al
  int v8; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = 0;
  for ( i = 0; !i; i = v4 != 2 || a2 )
  {
    v6 = Random_1247A0(0xAu) - 1;
    word_19C2EE = v6;
    v4 = byte_17D6BC[5 * v6 + a2];
    if ( v4 == 4 )
    {
      v7 = Random_1247A0(0x64u);
      if ( v6 != 1 || v7 >= 11 || a2 )
      {
        v4 = 1;
      }
      else
      {
        v8 = 113 * a1 + ((uint8_t*)stars_19306C);
        word_19C2F2 = 1;
        if ( *(_BYTE *)(v8 + 22) )
          v4 = *(_BYTE *)(v8 + 22) + 4;
        else
          v4 = 5;
      }
    }
  }
  if ( !v4 )
  {
    _wcpp_1_unwind_leave(
      0,
      15,
      "Star %d, orbit %d, has a 0 sat type.  Roll: %d  Table: %d",
      a1,
      a2,
      word_19C2EE,
      (uint8_t)byte_17D6BC[5 * word_19C2EE + a2]);
    DebugPause_6497C();
  }
  return v4;
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 19C2EE: using guessed type int16_t word_19C2EE;
// 19C2F2: using guessed type int16_t word_19C2F2;


//----- (0008C7D1) --------------------------------------------------------
char RollPlanetSize_8C7D1()
{
  char v0; // bl
  int16_t v1; // cx
  int16_t i; // ax

  v0 = -1;
  v1 = Random_1247A0(0xAu);
  for ( i = 0; i < 5; ++i )
  {
    if ( v1 <= (uint8_t)byte_17D7F7[i] )
      return i;
  }
  return v0;
}


//----- (0008C807) --------------------------------------------------------
int RollStarColor_8C807( int a1)
{
  int v2; // edx
  int v3; // eax
  char v4; // bl
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    v3 = (int16_t)v2;
    v4 = byte_17D83E[3 * (int16_t)v2++ + a1];
    v6[v3] = v4;
  }
  while ( (int16_t)v2 < 7 );
  return RandomWeightedIndexBytes_FE8DA((const uint8_t *)v6, 7);
}


//----- (0008C840) --------------------------------------------------------
char sub_8C840( int a1, _WORD *a2, _BYTE *a3, int a4, int a5)
{
  char v7; // ch
  int v8; // ebx
  int v9; // eax
  _BYTE *v10; // eax
  int v11; // eax
  int v12; // edx
  int16_t i; // ax
  int v14 = 0; // eax
  int v15; // edx
  int v16; // ebx
  int v17; // edx
  char v18; // ch
  int v19; // edx
  int v20; // edx
  char v21; // bl
  _WORD v23[12]; // [esp+0h] [ebp-5Ch] BYREF
  _BYTE v24[12]; // [esp+18h] [ebp-44h] BYREF
  _BYTE v25[12]; // [esp+24h] [ebp-38h] BYREF
  _WORD v26[6]; // [esp+30h] [ebp-2Ch] BYREF
  _WORD *v27; // [esp+3Ch] [ebp-20h]
  int v28; // [esp+40h] [ebp-1Ch]
  int v29; // [esp+44h] [ebp-18h]
  int v30; // [esp+48h] [ebp-14h]
  int v31; // [esp+4Ch] [ebp-10h]
  char v32; // [esp+50h] [ebp-Ch]
  char v33; // [esp+54h] [ebp-8h]
  char v34; // [esp+58h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v27 = a2;
  v34 = a4;
  v30 = 0;
  v31 = 0;
  memset(v26, 0, 10);
  v7 = 0;
  v33 = 0;
  memset(v25, 0, 10);
  v32 = 0;
  memset(v24, 0, 10);
  v8 = (uint8_t*)planets_1930D4;
  do
  {
    v9 = ((uint8_t*)stars_19306C) + 113 * a1;
    LOWORD(v9) = *(_WORD *)(2 * (int16_t)v31 + v9 + 74);
    v29 = v9;
    if ( (int16_t)v9 > -1 )
    {
      v10 = (_BYTE *)(v8 + 17 * (int16_t)v9);
      if ( v10[4] == 3 && !v10[15] )
      {
        v26[(int16_t)v31] = 1;
        if ( v10[8] == 3 || v10[8] == 7 || v10[8] == 4 || v10[8] == 5 || v10[8] == 6 || v10[8] == 8 || v10[8] == 9 )
        {
          v28 = 17 * (int16_t)v29;
          v11 = 2 * (int16_t)v31;
          v12 = v28 + (uint8_t*)planets_1930D4;
          *(_WORD *)&v24[v11] = 1;
          v32 = 1;
          if ( *(_BYTE *)(v12 + 5) >= 2u )
          {
            v33 = 1;
            *(_WORD *)&v25[v11] = 1;
          }
        }
      }
    }
    ++v31;
  }
  while ( (int16_t)v31 < 5 );
  v23[0] = 0;
  for ( i = 1; i < 12; ++i )
  {
    if ( ((a5 >> i) & 1) != 0
      || i == 8 && (v28 = mapZoom_19999E, (uint8_t)byte_182244 > mapZoom_19999E + 2)
      || (i == 7 || i == 6) && !v33
      || i == 10 && !v32
      || i == 9 && !byte_19A006 )
    {
      v23[i] = 0;
    }
    else
    {
      v23[i] = (uint8_t)byte_17D832[i];
    }
  }
  do
  {
    LOBYTE(v14) = sub_F4D24((int)v23, 12);   /* 1.50 8C9E6: call sub_F4D24 - the 1.40 source already has it */
    *a3 = v14;
    if ( (uint8_t)v14 < 6u )
    {
      if ( (uint8_t)v14 < 2u )
      {
        if ( (_BYTE)v14 == 1 )
        {
          if ( v34 )
          {
            LOBYTE(v14) = byte_182245;
            if ( (uint8_t)byte_182245 < 4 * (uint8_t)galaxySize_199CB2 + 4 )
            {
              LOBYTE(v14) = (_BYTE)v27;
              v7 = 1;
              *v27 = 1;
              ++byte_182245;
            }
          }
        }
      }
      else
      {
        if ( (uint8_t)v14 <= 3u )
        {
LABEL_44:
          if ( v34 )
          {
            v14 = 113 * a1 + ((uint8_t*)stars_19306C);
            *(_BYTE *)(v14 + 40) = *a3;
          }
          goto LABEL_56;
        }
        LOWORD(v14) = RandomWeightedIndex_FE92D((const uint16_t *)v26, 5);
        v15 = (int16_t)v14;
        if ( (int16_t)v14 > -1 )
        {
          if ( v34 )
          {
            v14 = 113 * a1 + ((uint8_t*)stars_19306C);
            v16 = 17 * *(int16_t *)(v14 + 2 * v15 + 74);
            v17 = (uint8_t*)planets_1930D4;
            goto LABEL_49;
          }
LABEL_56:
          v7 = 1;
        }
      }
    }
    else
    {
      if ( (uint8_t)v14 <= 7u )
      {
        LOWORD(v14) = RandomWeightedIndex_FE92D((const uint16_t *)v25, 5);
        v19 = (int16_t)v14;
        if ( (int16_t)v14 <= -1 )
          goto LABEL_57;
        if ( !v34 )
          goto LABEL_56;
        v14 = ((uint8_t*)stars_19306C) + 113 * a1;
        v17 = 17 * *(int16_t *)(v14 + 2 * v19 + 74);
        v16 = (uint8_t*)planets_1930D4;
LABEL_49:
        v18 = *a3;
        *(_BYTE *)(v17 + v16 + 15) = *a3;
        *(_BYTE *)(v14 + 40) = v18;
        goto LABEL_56;
      }
      if ( (uint8_t)v14 < 9u )
      {
        ++byte_182244;
        if ( v34 )
          stars_19306C[a1].special = v14;
        goto LABEL_56;
      }
      if ( (uint8_t)v14 <= 9u )
        goto LABEL_44;
      if ( (_BYTE)v14 == 10 )
      {
        LOWORD(v14) = RandomWeightedIndex_FE92D((const uint16_t *)v24, 5);
        v20 = (int16_t)v14;
        if ( (int16_t)v14 > -1 )
        {
          if ( v34 )
          {
            v14 = ((uint8_t*)stars_19306C) + 113 * a1;
            v21 = *a3;
            planets_1930D4[*(int16_t *)(v14 + 2 * v20 + 74)].special = *a3;
            *(_BYTE *)(v14 + 40) = v21;
          }
          goto LABEL_56;
        }
      }
    }
LABEL_57:
    if ( (int16_t)++v30 > 100 )
    {
      v7 = 1;
      *a3 = 0;
    }
  }
  while ( !v7 );
  return v14;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182244: using guessed type char byte_182244;
// 182245: using guessed type char byte_182245;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999E: using guessed type int16_t mapZoom_19999E;
// 199CB2: using guessed type char galaxySize_199CB2;
// 19A006: using guessed type char byte_19A006;


//----- (0008CB93) --------------------------------------------------------
int sub_8CB93( int a1, _WORD *a2, int a3)
{
  int16_t v4; // dx
  int result; // eax
  _BYTE v6[4]; // [esp+0h] [ebp-4h] BYREF

  v6[0] = 0;
  if ( (int16_t)Random_1247A0(0x64u) > (uint8_t)byte_17D826 )
    sub_F4D39(a1, a2, v6, 1, 0);   /* 1.50 8CBCC: call sub_F4D39 - the 1.40 source already has it */
  else
    v6[0] = 0;
  if ( (uint8_t)difficulty_199CB0 < 3u )
    goto LABEL_7;
  if ( (uint8_t)difficulty_199CB0 <= 3u )
  {
    v4 = 8;
  }
  else
  {
    if ( difficulty_199CB0 != 4 )
    {
LABEL_7:
      v4 = 5;
      goto LABEL_10;
    }
    v4 = 12;
  }
LABEL_10:
  if ( (int)(Random_1247A0(0x64u) - 1) < v4 )
    ++byte_19C319;
  result = v6[0];
  ++*(_BYTE *)(a3 + v6[0]);
  return result;
}
// 17D826: using guessed type char byte_17D826;
// 199CB0: using guessed type char difficulty_199CB0;
// 19C319: using guessed type char byte_19C319;


//----- (0008CC15) --------------------------------------------------------
int16_t sub_8CC15()
{
  int16_t i; // ax
  int v1; // edx
  int16_t j; // bx
  int v3; // esi
  unsigned int v4; // eax
  unsigned int v5; // edx
  int16_t result; // ax
  _BYTE v7[72]; // [esp+0h] [ebp-50h] BYREF
  int v8; // [esp+48h] [ebp-8h]
  int v9; // [esp+4Ch] [ebp-4h]

  memset(v7, 0, sizeof(v7));
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = planets_1930D4[(int16_t)players_197F98[i].homePlayerId].star;
    v7[v1] = 1;
  }
  for ( j = 0; ; ++j )
  {
    result = (uint8_t)byte_182245;
    if ( j >= (uint8_t)byte_182245 )
      break;
    v9 = -1;
    v3 = 0;
    do
    {
      v4 = Random_1247A0(numStars_19999A - 1);
      v5 = v4;
      if ( (_WORD)v4 )
      {
        if ( !v7[(int16_t)v4] )
        {
          v8 = 113 * (int16_t)v4;
          if ( !*(_BYTE *)(v8 + ((uint8_t*)stars_19306C) + 40)
            && !sub_79001(v4)
            && *(_BYTE *)(v8 + ((uint8_t*)stars_19306C) + 22) != 6
            && *(char *)(v8 + ((uint8_t*)stars_19306C) + 41) == -1 )
          {
            v9 = v5;
          }
        }
      }
      ++v3;
    }
    while ( (int16_t)v3 <= 200 && (int16_t)v9 == -1 );
    if ( (int16_t)v9 != -1 )
      sub_8D6D6(v9, (int)v7);
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182245: using guessed type char byte_182245;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008CD02) --------------------------------------------------------
char GetClimateMineralModifier_8CD02( int a1)
{
  char v1; // dl

  v1 = 0;
  if ( a1 > -1 && a1 < 5 )
  {
    v1 = mineralModTable_17D817[a1];
    if ( v1 > 0 )
      _wcpp_1_unwind_leave(0, 0, "------CLIMATE modifier is %d  Planet: %d  Mineral: %d", v1, numPlanets_1999A2, a1);
  }
  return v1;
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0008CD55) --------------------------------------------------------
int16_t RollPlanetClimate_8CD55( int a1)
{
  int v1; // ebx
  int16_t v2; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 17 * a1;
  v2 = *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 3);
  if ( word_19C2F2 == 1 )
  {
    v2 -= 2;
    if ( v2 < 0 )
      return 0;
  }
  if ( stars_19306C[*(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 2)].spectralClass >= 6u )
    return 0;
  else
    return (uint8_t)byte_17D761[5
                                      * stars_19306C[*(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 2)].spectralClass
                                      + v2];
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19C2F2: using guessed type int16_t word_19C2F2;


//----- (0008CDA9) --------------------------------------------------------
int16_t sub_8CDA9( int a1)
{
  int16_t v2; // dx
  int16_t i; // ax
  int v4; // ebx
  _WORD v6[6]; // [esp+0h] [ebp-Ch] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  memset(v6, 0, 10);
  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    if ( stars_19306C[a1].planetIndex[i] != -1 )
    {
      v4 = v2++;
      v6[v4] = i;
    }
  }
  if ( v2 > 0 )
    return v6[(int16_t)(Random_1247A0(v2) - 1)];
  else
    return -1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;


//----- (0008CE12) --------------------------------------------------------
int sub_8CE12( int a1)
{
  int16_t v2; // bx
  int16_t i; // dx
  int v4; // eax
  int v5; // eax
  int v6; // eax
  _WORD v8[6]; // [esp+0h] [ebp-Ch] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  memset(v8, 0, 10);
  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v4 = stars_19306C[a1].planetIndex[i];
    if ( v4 != -1 )
    {
      v5 = 17 * v4 + (uint8_t*)planets_1930D4;
      if ( *(_BYTE *)(v5 + 4) == 3
        && (*(_BYTE *)(v5 + 8) == 3
         || *(_BYTE *)(v5 + 8) == 7
         || *(_BYTE *)(v5 + 8) == 4
         || *(_BYTE *)(v5 + 8) == 5
         || *(_BYTE *)(v5 + 8) == 6
         || *(_BYTE *)(v5 + 8) == 8
         || *(_BYTE *)(v5 + 8) == 9) )
      {
        v6 = v2++;
        v8[v6] = i;
      }
    }
  }
  if ( v2 > 0 )
    return (int16_t)v8[(int16_t)(Random_1247A0(v2) - 1)];   /* wave 184: 8CEA7 jmp 8CE00 */
  return -1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008CEAC) --------------------------------------------------------
int sub_8CEAC( int a1)
{
  int v2; // edx
  int16_t v3; // si
  int i; // eax

  v2 = -1;
  v3 = 0;
  for ( i = 0; (int16_t)i < numPlayers_199998 && !v3; ++i )
  {
    if ( a1 == players_197F98[(int16_t)i].homePlayerId )
    {
      v3 = 1;
      v2 = i;
    }
  }
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0008CFFF) --------------------------------------------------------
// PORT (vlna 83): funkce VRACI priznak (0 = mapa hotova, 1 = nepovedlo se,
// zkus znovu). asm ma dva vystupy: `xor al, al / jmp locret_8CB8D` na konci
// smycky pres hvezdy a `mov al, 1 / jmp locret_8CB8D` po vycerpani 150
// pokusu. IDA obe slila do jednoho `JUMPOUT` a funkci prohlasila za `void`.
// Volajici `sub_8DAE8` dela `test al, al / jz ...` - bez navratove hodnoty
// testoval smeti a generovani vesmiru se tocilo donekonecna na obrazovce
// "Generating Universe ..." (zmereno: GenerateGalaxy_7B8CD se nikdy nezavolala).
char sub_8CFFF( int a1, int a2, int a3, int a4, int a5)
{
  int v5; // ebx
  int v6; // edx
  int16_t *v7; // edi
  int v8; // eax
  int16_t v9; // ax
  int v10; // ebx
  int v11; // eax
  int v12; // ebx
  int v13; // edx
  char v14; // al
  int v15; // eax
  char *v16; // edi
  unsigned int v17; // edi
  unsigned int v18; // edi
  unsigned int v19; // edx
  int v20; // esi
  int16_t v21; // cx
  int16_t v22; // cx
  int v23; // eax
  int16_t v24; // bx
  int16_t v25; // bx
  int16_t v26; // ax
  int16_t v27; // cx
  int v28 = 0; // eax
  int16_t v29; // cx
  int v30; // ebx
  int16_t v31; // ax
  int16_t v32; // ax
  int16_t *v33; // [esp-8h] [ebp-78h]
  int16_t v34; // [esp+0h] [ebp-70h]
  char v35; // [esp+3h] [ebp-6Dh] BYREF
  _BYTE v36[32]; // [esp+4h] [ebp-6Ch] BYREF
  _BYTE v37[8]; // [esp+24h] [ebp-4Ch] BYREF
  int16_t v38[4]; // [esp+2Ch] [ebp-44h] BYREF
  int v39; // [esp+34h] [ebp-3Ch]
  int v40; // [esp+38h] [ebp-38h]
  unsigned int v41; // [esp+3Ch] [ebp-34h]
  int v42; // [esp+40h] [ebp-30h]
  int v43; // [esp+44h] [ebp-2Ch]
  int v44; // [esp+48h] [ebp-28h]
  int v45; // [esp+4Ch] [ebp-24h]
  int v46; // [esp+50h] [ebp-20h]
  int v47; // [esp+54h] [ebp-1Ch]
  int v48; // [esp+58h] [ebp-18h]
  int v49; // [esp+5Ch] [ebp-14h]
  int i; // [esp+60h] [ebp-10h]
  char v51; // [esp+64h] [ebp-Ch]
  char v52; // [esp+68h] [ebp-8h]
  uint8_t v53; // [esp+6Ch] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v34 = a1;   /* wave 181: v34 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  // PORT (vlna 82): `v34` ([ebp-70h]) je SPILLNUTE EAX, tedy tyz `a1`.
  // asm: `enter 6Ch, 0 / push eax` -> ulozeny eax lezi presne na [ebp-70h],
  // a telo ho pak cte pri delenich `i % v34`, `i * v49 / v34`. IDA z nej
  // udelala neinicializovanou lokalku, takze `v34` bylo 0 a rozmistovani
  // hvezd padlo na deleni nulou (zmereno: SEH 0xC0000094 v sub_8CFFF+0x28c).
  // Stejny vzor jako u `sub_8DAE8` ve vlne 81.
  v34 = (int16_t)a1;
  v52 = a4;
  v48 = mapMaxX_199A0C / a1;
  v49 = mapMaxY_199A0A / a2;
  v45 = ScaleToMapScale_7926C(mapMaxX_199A0C);
  v47 = ScaleToMapScale_7926C(mapMaxY_199A0A);
  v5 = 124;
  qmemcpy(v38, BuildColorRamp_8E5C5(4u, 119, 121), sizeof(v38));
  v6 = 0;
  qmemcpy(v37, BuildColorRamp_8E5C5(4u, 119, 124), sizeof(v37));
  v7 = (int16_t *)v37;
  SetMapLabelFont_7A00A(0, 0, 0x7Cu);
  v8 = GetMapZoomIndex_79917();
  LOWORD(v8) = mapScale_199992;
  v53 = 0;
  if ( (uint16_t)mapScale_199992 < 0xFu )
  {
    if ( mapScale_199992 != 10 )
    {
LABEL_11:
      for ( i = 0; ; ++i )
      {
        if ( (int16_t)i >= numStars_19999A )
          return 0;   /* vlna 83: asm `xor al, al` - mapa hotova */
        word_19C2EC = i;
        ServiceAudioTick_FE8BE(i, v6, v5, v7);
        if ( dword_19C2CC == 1 )
        {
          SetFontStyle_120BB5(4, (int)v38);
          v33 = (int16_t *)dword_19C2E4;
          v9 = GetStringWidth_12066F((int)byte_19C2F4);
          v10 = (int16_t)(2 * numStars_19999A);
          v11 = sub_8EFE1(4u, &word_19C2F0, v10, v38, (int)v37, (640 - v9) / 2, 215, byte_19C2F4, v33, 0);
          TogglePagesWithAudio_1077D(v11, (int)&word_19C2F0, v10, v7);
        }
        v12 = (int16_t)i;
        v44 = (int16_t)i % v34 * (int16_t)v48;
        v13 = (int16_t)i * (int16_t)v49 % v34;
        v43 = (int16_t)i * (int16_t)v49 / v34;
        if ( v52 )
        {
          /* wave 184: 8D18E movsx eax, word [var_38] (a3) / call RollStarColor_8C807 / imul eax, ebx, 71h /
             mov [dword_18B06C+eax+16h], dl - IDA read an uninitialised v40 and a phantom sub_F4B41 */
          v14 = RollStarColor_8C807((int16_t)a3);
          if ( g_orion150 && (uint8_t)v14 == 6 && *(uint8_t *)(dseg + 0x3DA) == 0xFF )   /* 1.50 8D197: sub_F4B41 / loc_169148 */
            v14 = Hook150_1E41B8(6u) - 1;   /* 1.50 16914F: call sub_1E41B8 / dec al */
          stars_19306C[(int16_t)i].spectralClass = v14;
        }
        if ( a5 )
        {
          v12 = 113 * (int16_t)i;
          strcpy(
            (char *)(v12 + ((uint8_t*)stars_19306C)),
            (char *)(15 * *(int16_t *)(dword_19C2BC + 2 * (int16_t)i) + dword_19C2C0));
          SetMapLabelFont_7A00A(0, 0, v12);
          sprintf(v36, "(%s)", (char *)(v12 + ((uint8_t*)stars_19306C)));
          if ( strlen((char *)(v12 + ((uint8_t*)stars_19306C))) < 7 )
          {
            v16 = (char *)v36 - 1;   /* vlna 124: cil je sousedni buffer v36, ne &v35 */
            do
              ++v16;
            while ( *v16 );
            strcpy(v16, aW);
          }
          v7 = (int16_t *)GetStringWidth_12066F((int)v36);
          if ( (uint8_t)byte_19C318 < 3u )
            goto LABEL_25;
          v17 = Random_1247A0(8u) + 32;
          v18 = Random_1247A0(8u) + v17;
        }
        else
        {
          v19 = Random_1247A0(8u) + 32;
          v18 = Random_1247A0(8u) + v19;
        }
        v7 = (int16_t *)(Random_1247A0(8u) + v18);
LABEL_25:
        SetMapLabelFont_7A00A(0, 0, v12);
        GetMapZoomIndex_79917();
        v20 = 0;
        do
        {
          do
          {
            do
            {
              v21 = v44;
              v22 = (int16_t)(Random_1247A0(2 * (int16_t)v48) + v21) % mapMaxX_199A0C;
              v23 = ScaleToMapScale_7926C(v22);
              v46 = v23;
            }
            while ( (int16_t)v23 < 24 );
          }
          while ( (int16_t)v23 > (int16_t)v45 - word_19996E / 2 );
          stars_19306C[(int16_t)i].x = v22;
          do
          {
            do
            {
              v24 = v43;
              v25 = (int16_t)(Random_1247A0(2 * (int16_t)v49) + v24) % mapMaxY_199A0A;
              v26 = ScaleToMapScale_7926C(v25);
            }
            while ( v26 < 22 );
          }
          while ( v26 > (int16_t)v47 - (word_199954 / 2 + v53) );
          v39 = (int16_t)i;
          v27 = v46;
          stars_19306C[(int16_t)i].y = v25;
          v5 = (int16_t)v42;
          v6 = (int16_t)v7;
          LOBYTE(v28) = sub_8D43D(v39, (int16_t)v7, v42, v27);
          LOBYTE(v6) = v28;
          if ( (_BYTE)v28 == 1 && (int16_t)++v20 > 150 )
          {
            v51 = 0;
            v20 = 0;
            do
            {
              ServiceAudioTick_FE8BE(0, v6, v5, v7);
              v29 = Random_1247A0(0x189u) + 20;
              v41 = Random_1247A0(0x155u) + 20;
              v31 = ScaleFromMapScale_7927F((int16_t)v29);   /* wave 182: 0x8D3B8 */
              v39 = (int16_t)i;
              v30 = 113 * (int16_t)i;
              *(_WORD *)(v30 + ((uint8_t*)stars_19306C) + 15) = v31;
              v32 = ScaleFromMapScale_7927F((int16_t)v41);   /* wave 182: 0x8D3D7 */
              *(_WORD *)(v30 + ((uint8_t*)stars_19306C) + 17) = v32;
              v5 = (int16_t)v42;
              v6 = (int16_t)v7;
              LOBYTE(v28) = sub_8D43D(v39, (int16_t)v7, v42, v29);
              if ( (_BYTE)v28 )
              {
                if ( (int16_t)++v20 > 150 )
                  return 1;   /* vlna 83: asm `mov al, 1` - vycerpane pokusy */
              }
              else
              {
                v51 = 1;
              }
            }
            while ( !v51 );
            LOBYTE(v6) = 0;
          }
        }
        while ( (_BYTE)v6 == 1 );
      }
    }
  }
  else if ( (uint16_t)mapScale_199992 > 0xFu )
  {
    if ( (uint16_t)mapScale_199992 >= 0x14u )
    {
      if ( (uint16_t)mapScale_199992 <= 0x14u )
      {
        v42 = 36;
        v53 = 6;
      }
      else if ( mapScale_199992 == 30 )
      {
        v53 = 4;
        v42 = v8;
      }
    }
    goto LABEL_11;
  }
  v42 = 50;
  v53 = 8;
  goto LABEL_11;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 199954: using guessed type int16_t word_199954;
// 19996E: using guessed type int16_t word_19996E;
// 199992: using guessed type int16_t mapScale_199992;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 19C2BC: using guessed type int dword_19C2BC;
// 19C2C0: using guessed type int dword_19C2C0;
// 19C2CC: using guessed type int dword_19C2CC;
// 19C2E4: using guessed type int dword_19C2E4;
// 19C2EC: using guessed type int16_t word_19C2EC;
// 19C2F0: using guessed type int16_t word_19C2F0;
// 19C318: using guessed type char byte_19C318;


//----- (0008D43D) --------------------------------------------------------
char sub_8D43D( int a1, int a2, int a3, int a4)
{
  int16_t v5; // si
  int v6; // edx
  int v7; // ecx
  int v8; // ebx
  int v9; // ecx
  int v10; // ecx
  int v11; // eax
  _BOOL1 v12; // al
  _BOOL1 v13; // bl
  int v15; // [esp+8h] [ebp-28h]
  int v16; // [esp+Ch] [ebp-24h]
  int16_t v17; // [esp+10h] [ebp-20h]
  int16_t v18; // [esp+14h] [ebp-1Ch]
  char v22; // [esp+28h] [ebp-8h]

  v22 = 0;
  v18 = ScaleToMapScale_7926C(mapMaxX_199A0C);
  v5 = 0;
  ScaleToMapScale_7926C(mapMaxY_199A0A);
  while ( v5 < a1 && !v22 )
  {
    v6 = 113 * v5;
    v7 = (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v6 + ((uint8_t*)stars_19306C) + 15));
    v15 = 113 * a1;
    v8 = v7 - (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v15 + ((uint8_t*)stars_19306C) + 15));
    v9 = (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v6 + ((uint8_t*)stars_19306C) + 17));
    v10 = v9 - (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v15 + ((uint8_t*)stars_19306C) + 17));
    if ( *(_BYTE *)(v6 + ((uint8_t*)stars_19306C) + 22) == 6 || *(_BYTE *)(v15 + ((uint8_t*)stars_19306C) + 22) == 6 )
    {
      v11 = CalcStarDistance_EBEB7(a1, v5);   /* wave 182: result was dropped */
      if ( v11 < 5 )
        v22 = 1;
    }
    else
    {
      v17 = ScaleToMapScale_7926C(60);
      v16 = v10 * v10 + v8 * v8;
      v12 = (int)abs32(v10) < a3 && (int)abs32(v8) < a2;
      v13 = (int)abs32(v10) < 15 && (int)abs32(v8) < v17;
      if ( v16 <= 800 || v12 || v13 || a4 + 2 * a2 / 3 > v18 )
      {
        word_19C204 += v16 <= 800;
        word_19C206 += v12;
        word_19C208 += v13;
        v22 = 1;
        word_19C20A += a4 + 2 * a2 / 3 > v18;
      }
    }
    ++v5;
  }
  return v22;
}
// 19306C: using guessed type int stars_19306C;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 19C204: using guessed type int16_t word_19C204;
// 19C206: using guessed type int16_t word_19C206;
// 19C208: using guessed type int16_t word_19C208;
// 19C20A: using guessed type int16_t word_19C20A;


//----- (0008D602) --------------------------------------------------------
void sub_8D602(int a1)
{
  int v2; // eax
  int v3; // ecx
  int16_t v4; // dx
  int16_t v5; // si
  int16_t v6; // di

  v2 = 0;
  do
  {
    *(_WORD *)(a1 + 2 * (int16_t)v2) = v2;
    ++v2;
  }
  while ( (int16_t)v2 < 829 );
  v3 = 0;
  while ( 1 )
  {
    v4 = Random_1247A0(0x33Du) - 1;
    v5 = Random_1247A0(0x33Du) - 1;
    if ( v4 != v5 )
    {
      v6 = *(_WORD *)(a1 + 2 * v4);
      *(_WORD *)(a1 + 2 * v4) = *(_WORD *)(a1 + 2 * v5);
      *(_WORD *)(a1 + 2 * v5) = v6;
    }
    if ( (int16_t)++v3 >= 829 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFD je epilog funkce */
  }
}


//----- (0008D65D) --------------------------------------------------------
void sub_8D65D()
{
  int16_t i; // dx
  int v1; // eax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = 113 * i + ((uint8_t*)stars_19306C);
    if ( *(_BYTE *)(v1 + 22) == 6 )
      *(_BYTE *)(v1 + 51) = -1;
  }
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008D687) --------------------------------------------------------
void LoadNData_8D687(int a1)
{
  _DWORD *v0; // eax
  void *v1; // edi
  int v2; // [esp+0h] [ebp-8h]
  int v3; // [esp+4h] [ebp-4h]

  v2 = a1;   /* wave 184: spilled by `push eax` after enter */
  v3 = 0;
  do
  {
    v0 = LbxReloadNextRecords_126C37((int)aNdataLbx, 0, mainPool_192ED4, (int16_t)v3, 1u, 5);
    v1 = (void *)(5 * (int16_t)v3++ + v2);
    qmemcpy(v1, v0, 5u);
  }
  while ( (int16_t)v3 < 12 );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;


//----- (0008D6D6) --------------------------------------------------------
int sub_8D6D6( int a1, int a2)
{
  int16_t v2; // cx
  _BOOL2 v3; // di
  int16_t i; // bx
  unsigned int v5; // eax
  _BYTE *v6; // eax
  int v7; // eax
  int16_t v8; // si
  int16_t j; // bx
  _BOOL1 v10; // dl
  int16_t k; // si
  int16_t v12; // dx
  int16_t v13; // ax
  int v14; // edx
  int v15; // eax
  int16_t v16; // di
  int16_t v17; // si
  int16_t m; // bx
  int v19; // eax
  int v20; // edx
  int result; // eax
  _WORD v23[20]; // [esp+8h] [ebp-2Ch] BYREF
  int16_t v24; // [esp+30h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_30 (word ptr): read as a word */
  v24 = -1;
  memset(v23, -1, sizeof(v23));
  v2 = 0;
  v3 = 0;
  for ( i = 0; i < numStars_19999A && !v3; ++i )
  {
    v5 = CalcStarDistance_EBEB7(a1, i);   /* wave 182: result was dropped */
    if ( v5 > (unsigned int)(uint8_t)galaxySize_199CB2 + 3 && !*(_BYTE *)(i + a2) )
    {
      v6 = (_BYTE *)(((uint8_t*)stars_19306C) + 113 * i);
      if ( (char)v6[41] == -1 && v6[22] != 6 && !v6[40] && i != a1 )
      {
        v7 = v2++;
        v23[v7] = i;
        v3 = v2 == 19;
      }
    }
  }
  if ( v2 > 0 )
  {
    v8 = 0;
    for ( j = 0; j < v2; ++j )
    {
      v10 = stars_19306C[(int16_t)v23[j]].wormhole <= 0;   /* wave 184: 8D792 cmp byte, 0 / jle - signed (-1 passes) */
      if ( !sub_79BAE(v23[j]) )
        v10 = 0;
      if ( !v10 )
      {
        ++v8;
        v23[j] = -1;
      }
    }
    if ( v8 < v2 )
    {
      for ( k = 0; k < 5 * v2 / 3; ++k )
      {
        v12 = Random_1247A0(v2);
        v13 = Random_1247A0(v2);
        if ( v12 != v13 )
        {
          v14 = v12;
          if ( (int16_t)v23[v14] != -1 )
          {
            v15 = v13;
            if ( (int16_t)v23[v15] != -1 )
            {
              v16 = v23[v14];
              v23[v14] = v23[v15];
              v23[v15] = v16;
            }
          }
        }
      }
      v17 = 1;
      for ( m = 0; m < v2; ++m )
      {
        if ( (int16_t)v23[m] != -1 && Random_1247A0(v17) == 1 )
        {
          ++v17;
          v24 = v23[m];
        }
      }
    }
  }
  if ( v24 <= -1 )
  {
    result = 113 * a1;
    *(_BYTE *)(((uint8_t*)stars_19306C) + result + 41) = g_orion150 ? -1 : 0;   /* 1.50 8D89A: 0FFh */
  }
  else if ( g_orion150 && *(uint8_t *)(dseg + 0x3D3) )   /* 1.50 8D871..8D877: loc_F4B56 - byte_1783D3: no link */
  {
    stars_19306C[v24].wormhole = -1;
    result = 113 * a1;
    *(_BYTE *)(((uint8_t*)stars_19306C) + result + 41) = -1;
  }
  else
  {
    /* wave 184: 8D868..8D884 - the two stars are linked (wormhole) unconditionally;
       the `byte_1783D3` branch (both -1) is not in the asm */
    v19 = 113 * v24;
    v20 = ((uint8_t*)stars_19306C);
    *(_BYTE *)(v19 + ((uint8_t*)stars_19306C) + 41) = a1;
    result = v20 + 113 * a1;
    *(_BYTE *)(result + 41) = v24;
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1783D3: using guessed type char byte_1783D3;
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB2: using guessed type char galaxySize_199CB2;


//----- (0008D8A1) --------------------------------------------------------
void sub_8D8A1( int a1)
{
  int16_t v1; // bx
  int v2; // eax
  int16_t v3; // si
  _BOOL1 v4; // cl
  _BOOL1 v5; // al
  int16_t v6; // si
  char v7; // cl
  int v8; // eax
  int v10; // [esp+8h] [ebp-34h]
  int16_t v11; // [esp+10h] [ebp-2Ch]
  int16_t v12; // [esp+18h] [ebp-24h]
  _BOOL1 v13; // [esp+24h] [ebp-18h]
  _BOOL1 v14; // [esp+28h] [ebp-14h]
  _BOOL1 v15; // [esp+2Ch] [ebp-10h]
  _BOOL1 v16; // [esp+30h] [ebp-Ch]
  _BOOL1 v17; // [esp+34h] [ebp-8h]
  _BOOL1 v18; // [esp+38h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_3C (word ptr): read as a word */
  v10 = *(_DWORD *)&asc_8BB48[2];
  v1 = 0;
  v12 = SHIWORD(v10) / 2;
  while ( v1 < numStars_19999A )
  {
    v2 = 113 * v1 + ((uint8_t*)stars_19306C);
    if ( *(_BYTE *)(v2 + 22) == 6 )
    {
      v3 = *(_WORD *)(v2 + 15);
      v11 = *(_WORD *)(v2 + 17);
      v18 = sub_EBA3A(v3, v11);
      v16 = sub_EBA3A(HIWORD(v10) + v3, v11);
      v13 = sub_EBA3A(v3, HIWORD(v10) + v11);
      v15 = sub_EBA3A(HIWORD(v10) + v3, HIWORD(v10) + v11);
      v17 = sub_EBA3A(v12 + v3, v11);
      v14 = sub_EBA3A(HIWORD(v10) + v3, v12 + v11);
      v4 = sub_EBA3A(v12 + v3, HIWORD(v10) + v11);
      v5 = sub_EBA3A(v3, v12 + v11);
      if ( v18 || v16 || v13 || v15 || v17 || v14 || v4 || v5 )
      {
        v6 = 0;
        do
        {
          v7 = RollStarColor_8C807(a1);
          v8 = ((uint8_t*)stars_19306C) + 113 * v1;
          *(_BYTE *)(v8 + 22) = v7;
          if ( v6 > 200 )
            *(_BYTE *)(v8 + 22) = 4;
          ++v6;
        }
        while ( !IsNormalStar_792A9(v1) );
        AddRandomPlanet_8E280(v1);
        stars_19306C[v1].visited = 0;
      }
    }
    ++v1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// 8BB48: using guessed type wchar_t asc_8BB48[3];
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008DA07) --------------------------------------------------------
void LoadStarBackgrounds_8DA07(int a1, int a2, int16_t *a3)
{
  int16_t j; // si
  int v4 = 0; // eax
  int16_t v5; // cx
  int v6; // [esp+0h] [ebp-10h]
  int v7; // [esp+4h] [ebp-Ch]
  int16_t i; // [esp+8h] [ebp-8h]
  char v9; // [esp+Ch] [ebp-4h]
  void *pSpr = 0;   /* vlna 85: skutecny ukazatel na sprite hvezdy */

  v9 = 1;
  for ( i = 0; ; ++i )
  {
    LOWORD(v4) = (uint8_t)byte_199F0D;
    if ( (uint8_t)byte_199F0D <= i )
      break;
    v7 = 0;
    for ( j = 0; j < 12; ++j )
    {
      ServiceAudioTick_FE8BE((uint16_t)v4, a1, a2, a3);
      v5 = 0;
      a3 = (int16_t *)(v7 + 6);
      do
      {
        ServiceAudioTick_FE8BE((uint16_t)v4, a1, a2, a3);
        a1 = i;
        a2 = dword_193068;
        LOWORD(v4) = *(char *)(dword_193068 + 5 * i + 4);
        if ( j == (_WORD)v4 )
        {
          v6 = 16 * i;
          a2 = dword_192EF0;
          // vlna 85: bajtovy offset `16*i + 4*v5` = INDEX `4*i + v5`; tabulka
          // je ted pole skutecnych ukazatelu (viz orion_data.c).
          if ( v9 )
          {
            pSpr = LbxReload_126AFD((int)aStarbgLbx_0, (int16_t)a3, dword_192EF0);
            v4 = v6 + 4 * v5;
            v9 = 0;
          }
          else
          {
            pSpr = LbxReloadNext_126B42((int)aStarbgLbx_0, (int16_t)a3, dword_192EF0);
            v4 = v6 + 4 * v5;
          }
          a1 = (int)(intptr_t)pSpr;
          dword_190298[4 * i + v5] = pSpr;
        }
        ++v7;
        ++v5;
        a3 = (int16_t *)((char *)a3 + 1);
      }
      while ( v5 < 4 );
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// 190298: using guessed type int dword_190298[];
// 192EF0: using guessed type int dword_192EF0;
// 193068: using guessed type int dword_193068;
// 199F0D: using guessed type char byte_199F0D;


//----- (0008DAE8) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
//----- (0008CF09) --------------------------------------------------------
// PORT (vlna 81): REKONSTRUOVANO Z ASM (0x8CF09..0x8CFFE). V portu to byl
// prazdny pahyl `int SetGalaxySize_8CF09(void) { return 0; }` v link_stubs.c, takze se
// nikdy nenastavilo MERITKO GALAXIE. Dusledek: `mapScale_199992` zustalo 0 a
// `ScaleToMapScale_7926C` (= `10 * a / mapScale_199992`) spadl na deleni nulou hned pri
// rozmistovani hvezd (zmereno: SEH 0xC0000094 v ScaleToMapScale_7926C, volano
// z sub_8C099+0x257).
// Asm: `call sub_798D2 / cmp ax, 3 / ja default / jmp jpt_8CF1B[eax*4]` a
// ctyri vetve, kazda nastavi stejnou sestici globalu. Argumenty, ktere
// volajici predava, se NEPOUZIVAJI - velikost si funkce zjisti sama.
int SetGalaxySize_8CF09()
{
  int v = sub_798D2();

  if ( g_orion150 && (*(uint8_t *)(dseg + 0x4DD + 2) & 1) )   /* 1.50 8CF09..8CF0D: jmp sub_1693B6 */
  {
    mapMaxX_199A0C = 1011;
    mapMaxY_199A0A = 800;
    mapScale_199992 = 15;
    mapScaleMax_1999A0 = 20;
    mapZoom_19999E = 3;
    mapZoomMax_19997C = 3;
    return 0;
  }
  switch ( (uint16_t)v )
  {
    case 0:
      mapMaxX_199A0C = 0x1FA;
      mapMaxY_199A0A = 0x190;
      mapScale_199992 = 10;
      mapScaleMax_1999A0 = 10;
      mapZoomMax_19997C = 0;
      mapZoom_19999E = 0;
      break;
    case 1:
      mapMaxX_199A0C = 0x2F7;
      mapMaxY_199A0A = 0x258;
      mapScale_199992 = 15;
      mapScaleMax_1999A0 = 15;
      mapZoomMax_19997C = 1;
      mapZoom_19999E = 1;
      break;
    case 2:
      mapMaxX_199A0C = 0x3F4;
      mapMaxY_199A0A = 0x320;
      mapScale_199992 = 20;
      mapScaleMax_1999A0 = 20;
      mapZoom_19999E = 2;
      mapZoomMax_19997C = 2;
      break;
    case 3:
      mapMaxX_199A0C = 0x5EE;
      mapMaxY_199A0A = 0x4B0;
      mapScale_199992 = 30;
      mapScaleMax_1999A0 = 30;
      mapZoomMax_19997C = 3;
      mapZoom_19999E = 3;
      break;
    default:
      break;
  }
  return 0;
}


/* wave 184: the frame above the moved ebp (Hex-Rays made it arguments a5..a25) */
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
  hr_int128_t a21;
  int64_t a22;
  int64_t a23;
  int a24;
  int a25;
} frame8DAE8_t;
#pragma pack(pop)
int sub_8DAE8(int a1, int a2, int a3, int a4)
{
  char *v25; // eax
  int16_t *v26; // edi
  int v27; // eax
  int16_t *v28; // edx
  int v29; // eax
  int v30; // eax
  int v31; // eax
  int v32; // eax
  int v33; // eax
  int v34; // ebx
  int64_t v35; // rax
  int v36; // ebx
  int v37; // eax
  int v38; // eax
  int v39; // ebx
  int v40; // eax
  int v41 = 0; // eax
  int64_t v42; // rax
  int64_t v43; // rax
  int v44; // ebx
  int16_t v45; // ax
  int v46; // ebx
  int v47; // eax
  int16_t i; // si
  int v49; // eax
  int v50; // ecx
  int v51; // edx
  int16_t v52; // ax
  int v53; // ebx
  int v54; // eax
  int v55; // edx
  int16_t v56; // bx
  int v57; // eax
  int v58 = 0; // ebx
  int v59 = 0; // eax
  int j; // edx
  int v61; // eax
  int v62; // esi
  int v63; // ebx
  unsigned int v64; // ecx
  int result; // eax
  int16_t *v66; // [esp-14h] [ebp-E4h]
  int16_t *v67; // [esp-14h] [ebp-E4h]
  int v68; // [esp-Ch] [ebp-DCh]
  int v69; // [esp-8h] [ebp-D8h]
  int v70; // [esp-4h] [ebp-D4h]
  int16_t v71; // [esp+76h] [ebp-5Ah]
  int16_t v72; // [esp+7Ah] [ebp-56h]
  int16_t v73; // [esp+7Eh] [ebp-52h]
  char var4E[80]; // [esp+82h] [ebp-4Eh] BYREF
  _BYTE vars2[72]; // [esp+D2h] [ebp+2h] BYREF - 72 B up to arg_36 ([ebp+4Ah]), 8DED3 memsets 48h
  frame8DAE8_t frm8DAE8;
  memset(&frm8DAE8, 0, sizeof(frm8DAE8));
#define a5 (frm8DAE8.a5)
#define a6 (frm8DAE8.a6)
#define a7 (frm8DAE8.a7)
#define a8 (frm8DAE8.a8)
#define a9 (frm8DAE8.a9)
#define a10 (frm8DAE8.a10)
#define a11 (frm8DAE8.a11)
#define a12 (frm8DAE8.a12)
#define a13 (frm8DAE8.a13)
#define a14 (frm8DAE8.a14)
#define a15 (frm8DAE8.a15)
#define a16 (frm8DAE8.a16)
#define a17 (frm8DAE8.a17)
#define a18 (frm8DAE8.a18)
#define a19 (frm8DAE8.a19)
#define a20 (frm8DAE8.a20)
#define a21 (frm8DAE8.a21)
#define a22 (frm8DAE8.a22)
#define a23 (frm8DAE8.a23)
#define a24 (frm8DAE8.a24)
#define a25 (frm8DAE8.a25)
  uint8_t *starRec = 0;   /* vlna 82: docasny ukazatel misto 4bajtoveho slotu */
  uint8_t *starFld = 0;   /* vlna 82: dtto pro adresy poli zaznamu hvezdy */

  v71 = a3;   /* wave 181: v71 saved by the prologue (push ebx) */
  v72 = a2;   /* wave 181: v72 saved by the prologue (push edx) */
  v73 = a1;   /* wave 181: v73 saved by the prologue (push eax) */
  v70 = a1;
  v69 = a2;
  v68 = a3;
  // PORT (vlna 81): SPILLNUTE REGISTROVE ARGUMENTY. asm ma v prologu
  // `enter 0D0h,0 / push eax / push edx / push ebx / sub ebp, 82h`, takze
  // eax lezi na [ebp'-52h], edx na [ebp'-56h] a ebx na [ebp'-5Ah] - a to jsou
  // PRESNE tytez adresy jako v70/v69/v68 ([ebp-0D4h]/[ebp-0D8h]/[ebp-0DCh]).
  // IDA z nich ale udelala DRUHOU sadu promennych (v73/v72/v71) a nechala je
  // NEINICIALIZOVANE, takze telo pracovalo se smetim: `switch (v73)` spadl do
  // default vetve a hra skoncila vlastni fatalni chybou
  // "Galaxy size 15012 is undefined" (zmereno) hned po vyberu barvy vlajky.
  // Volajici `InitNewGame_12479` posila eax = galaxySize_199CB2 (velikost galaxie),
  // edx = galaxyAge_199CB3, ebx = difficulty_199CB0.
  v73 = (int16_t)a1;
  v72 = (int16_t)a2;
  v71 = (int16_t)a3;
  qmemcpy((char *)&a19 + 2, BuildColorRamp_8E5C5(4u, 119, 121), 8u);
  v25 = BuildColorRamp_8E5C5(4u, 119, 124);
  BYTE6(a23) = 0;
  qmemcpy((char *)&a17 + 2, v25, 8u);
  v26 = (int16_t *)&a17 + 1;
  ServiceAudioTick_FE8BE((int)v25, 119, 124, (int16_t *)&a17 + 1);
  *(_DWORD *)((char *)&a21 + 2) = j___clock(v27, 119, 124);
  byte_199F2B = v73;
  v28 = 0;
  byte_199F2F = v72;
  byte_19C318 = 0;
  v29 = memset(&word_19C204, 0, 8);
  ServiceAudioTick_FE8BE(v29, 0, 8, (int16_t *)&a17 + 1);
LABEL_2:
  dword_19C2E8 = (int)mineralModTable_17D817;
  byte_19C31A = 0;
  dword_19C2CC = 1;
  ++byte_19C318;
  ServiceAudioTick_FE8BE(v30, (int)v28, 6120, v26);
  ServiceAudioTick_FE8BE(v31, (int)v28, 6120, v26);
  ServiceAudioTick_FE8BE(v32, (int)v28, 6120, v26);
  word_19996E = 37;
  word_199954 = 37;
  word_19C2F2 = 0;
  v33 = memset((uint8_t*)planets_1930D4, 0, 6120);
  ServiceAudioTick_FE8BE(v33, 0, 6120, v26);
  v34 = mainPool_192ED4;
  HIDWORD(v35) = 3316;
  dword_19C2C0 = (int)LbxReloadRecords_126BDD((int)aStarnameLbx_0, 1, mainPool_192ED4, 0, 0x33Du, 15);
  ServiceAudioTick_FE8BE(dword_19C2C0, 3316, v34, v26);
  dword_19C2BC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3316);
  ServiceAudioTick_FE8BE(dword_19C2BC, 3316, v34, v26);
  ServiceAudioTick_FE8BE(v35, 3316, v34, v26);
  if ( word_1999E0 )
  {
    dword_19C2CC = (uint16_t)word_1999E0;
    v35 = j___clock((uint16_t)word_1999E0, 3316, v34);
    *(_DWORD *)((char *)&a21 + 6) = v35;
  }
  ServiceAudioTick_FE8BE(v35, SHIDWORD(v35), v34, v26);
  sub_8D602(dword_19C2BC);
  if ( dword_19C2CC == 1 )
  {
    if ( GetFadeStart_C5BB0() )
      FadeIn_C5C44();
    LODWORD(v35) = SetPageBack_124D7A();
    ServiceAudioTick_FE8BE(v35, SHIDWORD(v35), v34, v26);
    v36 = LbxCacheLoad_127C27((int)aRaceoptLbx_2, 0, lbxCachePool_193174);
    v37 = FlicDraw_12A478(0, 0, v36);
    ServiceAudioTick_FE8BE(v37, 0, v36, v26);
    CopyBackToOff_124E36();
    strcpy(byte_19C2F4, GetHString_7A990(0xF2u));
    v26 = (int16_t *)byte_19C2F4;
    v38 = GetPictureBufferSize_12DAA4(325, 30);
    dword_19C2E4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v38);
    v39 = dword_19C2E4;
    v40 = CreateBlankPicture_12D8F5(325, 30, dword_19C2E4);
    word_19C2F0 = 0;
    ServiceAudioTick_FE8BE(v40, (int)&a19 + 2, v39, (int16_t *)byte_19C2F4);
    sub_120DB3(4, (int)&a19 + 2);
    SetFontEffectColors_120DED(2, 1);
    LOBYTE(v41) = PrintToBitmap_122A6E(0, 0, (int)byte_19C2F4, dword_19C2E4);
    ServiceAudioTick_FE8BE(v41, 0, (int)byte_19C2F4, (int16_t *)byte_19C2F4);
  }
  if ( byte_182246 )
  {
    SetRandomSeed_124820(dword_199CB6);
    byte_182246 = 0;
  }
  switch ( v73 )
  {
    case 0:
      numStars_19999A = 20;
      *(_DWORD *)((char *)&a22 + 2) = 5;
      *(_DWORD *)((char *)&a23 + 2) = 4;
      break;
    case 1:
      numStars_19999A = 36;
      *(_DWORD *)((char *)&a22 + 2) = 6;
      goto LABEL_13;
    case 2:
      numStars_19999A = 54;
      *(_DWORD *)((char *)&a22 + 2) = 9;
LABEL_13:
      *(_DWORD *)((char *)&a23 + 2) = 6;
      break;
    case 3:
      numStars_19999A = 71;
      *(_DWORD *)((char *)&a22 + 2) = 9;
      *(_DWORD *)((char *)&a23 + 2) = 8;
      break;
    default:
      v42 = sprintf(var4E, "Galaxy size %d is undefined", v73);
      ExitWithMessage_126487(var4E, SHIDWORD(v42));
  }
  v43 = SetGalaxySize_8CF09(v73, v71);
  ServiceAudioTick_FE8BE(v43, SHIDWORD(v43), v73, v26);
  ServiceAudioTick_FE8BE(v43, SHIDWORD(v43), v73, v26);
  numPlanets_1999A2 = 0;
  sub_8C4D3(v73);   /* wave 183: 8DDF6 call sub_8C4D3 (sub_16933A was an IDA artifact) */
  if ( g_orion150 && *(uint8_t *)(dseg + 0x4DD + 620) )   /* 1.50 8DDF7..8DDFA: call sub_16933A (a 1.50 cave) */
    byte_199F0D = 0;
  if ( byte_199F0D )
    sub_8C099(v73, (unsigned int)v26);
  ScaleToMapScale_7926C(mapMaxX_199A0C);
  v26 = 0;
  ScaleToMapScale_7926C(mapMaxY_199A0A);
  while ( 1 )
  {
    result = (int16_t)v26;
    if ( (int16_t)v26 >= dword_19C2CC )
      break;
    if ( dword_19C2CC != 1 )
      dword_199CB6 = GetRandomSeed_12484C();
    BYTE2(a24) = 0;
    byte_19C319 = 0;
    if ( word_1999E0 )
      sub_8C4D3(v73);
    HIDWORD(v43) = 0;
    memset(&unk_19C2D4, 0, 12);
    while ( !BYTE2(a24) )
    {
      numColonies_199996 = 0;
      dword_19C2C4 = 0;
      dword_19C2E0 = 0;
      numPlanets_1999A2 = 0;
      byte_182244 = 0;
      byte_182245 = 0;
      memset((uint8_t*)planets_1930D4, 0, 6120);
      memset(((uint8_t*)stars_19306C), 0, 8136);
      memset(vars2, 0, 72);
      v44 = v72;
      HIDWORD(v43) = SWORD1(a23);
      LOBYTE(v43) = sub_8CFFF(SWORD1(a22), SWORD1(a23), v72, 1, 1);   /* vlna 83: asm `test al, al` */
      if ( (_BYTE)v43 )
      {
        SetFontStyle_120BB5(4, (int)&a19 + 2);
        v66 = (int16_t *)dword_19C2E4;
        v45 = GetStringWidth_12066F((int)byte_19C2F4);
        v28 = &word_19C2F0;
        v46 = (int16_t)(2 * numStars_19999A);
        v47 = sub_8EFE1(
                4u,
                &word_19C2F0,
                v46,
                (int16_t *)&a19 + 1,
                (int)&a17 + 2,
                (640 - v45) / 2,
                215,
                byte_19C2F4,
                v66,
                1);
        v30 = TogglePagesWithAudio_1077D(v47, (int)&word_19C2F0, v46, v26);
        goto LABEL_2;
      }
      for ( i = 0; i < numStars_19999A; ++i )
      {
        word_19C2EC = i;
        ServiceAudioTick_FE8BE(v43, SHIDWORD(v43), v44, v26);
        v49 = 0;
        do
        {
          v50 = 113 * i;
          // PORT (vlna 82): puvodne `*(_DWORD *)((char *)&a21 + 10)` - do
          // CTYRBAJTOVEHO slotu se ukladal ukazatel `v50 + stars_19306C`
          // a o par radek nize se z nej zase cetl. Na x64 se tim ukazatel
          // orezal a `memset(... + 66, -1, 8)` psal na neplatnou adresu
          // (zmereno: SEH 0xC0000005, cteni z 0xFFFFFFFFFFFFFFFF v
          // sub_8DAE8+0xcfe). V originale je to jen docasna promenna, takze
          // staci skutecny ukazatel.
          starRec = v50 + ((uint8_t*)stars_19306C);
          // vlna 82: `v51` je v dekompilatu `int`, ale scita se do nej
          // UKAZATEL `stars_19306C` - na x64 se orezal a zapis sel na
          // neplatnou adresu. Tady staci pocitat rovnou v ukazateli.
          starFld = v50 + ((uint8_t*)stars_19306C) + 2 * (int16_t)v49++;
          *(_WORD *)(starFld + 84) = -1;
        }
        while ( (int16_t)v49 < 8 );
        memset(starRec + 66, -1, 8);
        *(_BYTE *)(v50 + ((uint8_t*)stars_19306C) + 41) = -1;
        if ( dword_19C2CC == 1 && (int16_t)v26 < 1 )
        {
          SetFontStyle_120BB5(4, (int)&a19 + 2);
          v67 = (int16_t *)dword_19C2E4;
          v52 = GetStringWidth_12066F((int)byte_19C2F4);
          v53 = (int16_t)(2 * numStars_19999A);
          v54 = sub_8EFE1(
                  4u,
                  &word_19C2F0,
                  v53,
                  (int16_t *)&a19 + 1,
                  (int)&a17 + 2,
                  (640 - v52) / 2,
                  215,
                  byte_19C2F4,
                  v67,
                  0);
          TogglePagesWithAudio_1077D(v54, (int)&word_19C2F0, v53, v26);
        }
        v55 = 113 * i;
        *(_BYTE *)(v55 + ((uint8_t*)stars_19306C) + 20) = -1;
        v56 = Random_1247A0(0xAu) - 1;
        if ( v56 >= 3 )
        {
          if ( v56 >= 7 )
            *(_BYTE *)(v55 + ((uint8_t*)stars_19306C) + 19) = 2;
          else
            *(_BYTE *)(v55 + ((uint8_t*)stars_19306C) + 19) = 1;
        }
        else
        {
          *(_BYTE *)(v55 + ((uint8_t*)stars_19306C) + 19) = 0;
        }
        stars_19306C[i].pictureType = Random_1247A0(3u) - 1;
        v57 = 0;
        do
        {
          starFld = 113 * i + ((uint8_t*)stars_19306C) + 2 * (int16_t)v57++;   /* vlna 82 */
          *(_WORD *)(starFld + 74) = -1;
        }
        while ( (int16_t)v57 < 5 );
        word_19C2F2 = 0;
        if ( IsNormalStar_792A9(i) )
        {
          LOBYTE(v58) = RollStarPlanetCount_8C527(i);
          vars2[i] = v58;
          for ( j = 0; ; ++j )
          {
            LOWORD(v59) = (uint8_t)v58;
            if ( (int16_t)j >= (uint8_t)v58 )
              break;
            ServiceAudioTick_FE8BE(v59, j, v58, v26);
            AddRandomPlanet_8E280_131(i);   /* 1.50 8E0E6: not hooked */
          }
          if ( word_1999E0 )
            ++dword_19C20C[(uint8_t)v58];
        }
        v44 = 113 * i;
        if ( *(_BYTE *)(((uint8_t*)stars_19306C) + v44 + 22) != 6 && vars2[i] && i > 0 )
        {
          v44 = (int)&unk_19C2D4;
          sub_8CB93(i, (_WORD *)&a22 + 3, (int)&unk_19C2D4);
        }
        LODWORD(v43) = 113 * i;
        // vlna 82: `HIDWORD(v43) = stars_19306C` cpalo UKAZATEL do horni
        // pulky int64 a `stars_19306C + v43` z toho pak delalo nesmysl.
        // asm ma prosté `mov [edx+eax+41], -1` (edx = stars_19306C,
        // eax = 113*i).
        ++dword_19C2E0;
        stars_19306C[i].wormhole = -1;
      }
      BYTE2(a24) = 1;
      BYTE2(a25) = 0;
      do
      {
        if ( byte_199F0D )
          sub_8D8A1(v72);
        sub_EB87D(45);   /* vlna 79: asm `mov eax, 2Dh` pred volanim */
        LOBYTE(v43) = sub_EBD80();   /* 8E183 test al, al */
        if ( (_BYTE)v43 )
        {
          BYTE2(a25) = 1;
        }
        else
        {
          v44 = v72;
          HIDWORD(v43) = SWORD1(a23);
          sub_8CFFF(SWORD1(a22), SWORD1(a23), v72, 0, 0);
        }
      }
      while ( !BYTE2(a25) );
      if ( word_1999E0 )
      {
        LODWORD(v43) = (uint8_t)byte_199F0D;
        ++dword_19C250[(uint8_t)byte_199F0D];
      }
      if ( word_1999E0 )
      {
        if ( (uint16_t)word_1999E0 < 0x64u
          || (v44 = (uint16_t)word_1999E0 / 100,
              LODWORD(v43) = (int16_t)v26 / v44,
              (HIDWORD(v43) = (int16_t)v26 % v44) == 0) )
        {
          v61 = j___clock(v43, HIDWORD(v43), v44);
          v62 = *(_DWORD *)((char *)&a21 + 2);
          *(_DWORD *)((char *)&a21 + 14) = 100;
          v63 = v61;
          *(_DWORD *)((char *)&a21 + 2) = v61;
          v64 = v61 - *(_DWORD *)((char *)&a21 + 6);
          _wcpp_1_unwind_leave(0, 0, asc_179906, v68, v69, v70);
          HIDWORD(v43) = v64 % 0x64;
          _wcpp_1_unwind_leave(
            0,
            0,
            "Stat %d  (start: %d)  (diff %d)  (total: %d.%d)",
            (int16_t)v26,
            *(_DWORD *)((char *)&a21 + 6),
            v63 - v62,
            v64 / 0x64,
            v64 % *(_DWORD *)((char *)&a21 + 14));
        }
      }
    }
    v26 = (int16_t *)((char *)v26 + 1);
  }
  if ( BYTE6(a23) )
    ExitWithMessage_126487(aMapTestDone, SHIDWORD(v43));
  return result;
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
}
// 8E204: inconsistent variable size for '^154.16'
// 8E228: inconsistent variable size for '^154.16'
// 8CF09: using guessed type int64_t SetGalaxySize_8CF09(_DWORD, _DWORD);
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 182244: using guessed type char byte_182244;
// 182245: using guessed type char byte_182245;
// 182246: using guessed type char byte_182246;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 199954: using guessed type int16_t word_199954;
// 19996E: using guessed type int16_t word_19996E;
// 199996: using guessed type int16_t numColonies_199996;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1999E0: using guessed type int16_t word_1999E0;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199CB6: using guessed type int dword_199CB6;
// 199F0D: using guessed type char byte_199F0D;
// 199F2B: using guessed type char byte_199F2B;
// 199F2F: using guessed type char byte_199F2F;
// 19C204: using guessed type int16_t word_19C204;
// 19C20C: using guessed type int dword_19C20C[17];
// 19C250: using guessed type int dword_19C250[27];
// 19C2BC: using guessed type int dword_19C2BC;
// 19C2C0: using guessed type int dword_19C2C0;
// 19C2C4: using guessed type int dword_19C2C4;
// 19C2CC: using guessed type int dword_19C2CC;
// 19C2E0: using guessed type int dword_19C2E0;
// 19C2E4: using guessed type int dword_19C2E4;
// 19C2E8: using guessed type int dword_19C2E8;
// 19C2EC: using guessed type int16_t word_19C2EC;
// 19C2F0: using guessed type int16_t word_19C2F0;
// 19C2F2: using guessed type int16_t word_19C2F2;
// 19C318: using guessed type char byte_19C318;
// 19C319: using guessed type char byte_19C319;
// 19C31A: using guessed type char byte_19C31A;


//----- (0008E280) --------------------------------------------------------
int16_t AddRandomPlanet_8E280_131( int a1)
{
  int8_t v3; // al
  int16_t v4; // cx
  int16_t result; // ax
  char v6; // dl
  int16_t v7; // bx
  int v8; // eax
  int v9; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = PickPlanetOrbit_8C567(a1);   /* vlna 83: asm `call PickPlanetOrbit_8C567 / movsx cx, al` */
  v4 = v3;
  result = RollOrbitContents_8C6FE(a1, v3);
  v6 = result;
  if ( result == 3 || result == 1 || result == 2 )
  {
    v7 = numPlanets_1999A2;
    stars_19306C[a1].planetIndex[v4] = numPlanets_1999A2;
    v8 = 17 * v7;
    v9 = (uint8_t*)planets_1930D4;
    *(_BYTE *)((uint8_t*)planets_1930D4 + v8 + 3) = v4;
    *(_BYTE *)(v9 + v8 + 4) = v6;
    result = GeneratePlanetAttributes_8C5D7(a1);
    ++numPlanets_1999A2;
    ++dword_19C2C4;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19C2C4: using guessed type int dword_19C2C4;


//----- (0008E304) --------------------------------------------------------
char sub_8E304(_WORD *a1, _WORD *a2)
{
  _WORD *v2; // ebx
  int16_t v3; // cx

  v2 = a1;
  *a1 = 0;
  v3 = 0;
  *a2 = 0;
  while ( v3 < numStars_19999A )
  {
    if ( !sub_79BAE(v3) )
      ++*v2;
    LOBYTE(a1) = CountStarPlanets_79B2D(v3);
    if ( !(_BYTE)a1 )
      ++*a2;
    ++v3;
  }
  return (char)a1;
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008E341) --------------------------------------------------------
int16_t sub_8E341(
        int a1,
        int a2, int a3, int a4, int a5, int a6,
        int a7,
        int a8,
        int16_t *a9, int a10)
{
  int v12 = 0; // eax
  int v13; // ebx
  int v14; // edi
  int v15; // ecx
  _WORD v17[640]; // [esp+0h] [ebp-8D8h] BYREF
  _WORD v18[480]; // [esp+500h] [ebp-3D8h] BYREF
  int v19; // [esp+8C0h] [ebp-18h]
  int i; // [esp+8C4h] [ebp-14h]
  int v21; // [esp+8C8h] [ebp-10h]
  int v22; // [esp+8CCh] [ebp-Ch]
  int v23; // [esp+8D0h] [ebp-8h]
  char v24; // [esp+8D4h] [ebp-4h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a10 = (int16_t)a10;   /* wave 185: the stack word arg_14 is read as a word */
  v22 = a1;
  v23 = a2;
  memset(v17, -1, sizeof(v17));
  v24 = 0;
  memset(v18, -1, sizeof(v18));
  while ( a3 < a5 )
  {
    v17[a3] = a3;
    ++a3;
  }
  while ( a4 < a6 )
  {
    v18[a4] = a4;
    ++a4;
  }
  sub_79F26((int)v17, 640, 0);
  v21 = 0;
  LOWORD(v12) = sub_79F26((int)v18, 480, 0);
  while ( (int16_t)v21 < 640 && !v24 )
  {
    for ( i = 0; (int16_t)i < 480 && !v24; ++i )
    {
      v12 = 2 * (int16_t)v21;
      v13 = *(int16_t *)((char *)v17 + v12);
      v19 = v12;
      if ( v13 > -1 )
      {
        v14 = (int16_t)i;
        v15 = (int16_t)v18[v14];
        if ( v15 > -1 )
        {
          v12 = sub_7B0FB(v22, v23, v13, v15);
          if ( v12 >= a7 )
          {
            *(_WORD *)(a8 + 4 * *a9) = *(_WORD *)((char *)v17 + v19);
            *(_WORD *)(4 * (*a9)++ + a8 + 2) = v18[v14];
            LOWORD(v12) = *a9;
            if ( *a9 >= a10 )
              v24 = 1;
          }
        }
      }
    }
    ++v21;
  }
  return v12;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (0008E4E0) --------------------------------------------------------
char *sub_8E4E0( int a1, int a2)
{
  char v3; // cl
  int16_t v4; // ax
  int v5; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = a2;
  memset(byte_19C31C, 0, 8);
  v4 = 0;
  byte_19C31C[0] = a2;
  do
  {
    v5 = v4++;
    byte_19C31C[v5] = a2++;
  }
  while ( v4 < 8 );
  switch ( a1 )
  {
    case 0:
      byte_19C31D = v3 + 3;
      byte_19C31E = v3 + 3;
      byte_19C31F = v3 + 4;
      byte_19C320 = v3 + 4;
      byte_19C323 = v3;
      byte_19C321 = v3 + 5;
      byte_19C322 = v3 + 5;
      break;
    case 1:
      byte_19C31D = v3 + 1;
      byte_19C31E = v3 + 2;
      byte_19C31F = v3 + 2;
      byte_19C320 = v3 + 3;
      byte_19C321 = v3 + 4;
      goto LABEL_8;
    case 2:
    case 3:
    case 4:
      byte_19C323 = v3 + 6;
      break;
    case 5:
      byte_19C31D = v3;
      byte_19C31E = v3 + 1;
      byte_19C31F = v3 + 1;
      byte_19C320 = v3 + 2;
      byte_19C321 = v3 + 3;
LABEL_8:
      byte_19C322 = v3 + 4;
      byte_19C323 = v3 + 4;
      break;
    default:
      return byte_19C31C;
  }
  return byte_19C31C;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19C31D: using guessed type char byte_19C31D;
// 19C31E: using guessed type char byte_19C31E;
// 19C31F: using guessed type char byte_19C31F;
// 19C320: using guessed type char byte_19C320;
// 19C321: using guessed type char byte_19C321;
// 19C322: using guessed type char byte_19C322;
// 19C323: using guessed type char byte_19C323;


