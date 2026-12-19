#include <stdarg.h>
#include "orion_common.h"

/* map zoom and star helpers (0x78E07 - 0x7A7F6) */

//----- (00078E07) --------------------------------------------------------
int DecodeShipLocation_78E07(int result)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (int16_t)result < 500 || (int16_t)result >= 1000 )
  {
    if ( (int16_t)result >= 1000 && (int16_t)result < 1072 )
      result -= 1000;
  }
  else
  {
    result -= 500;
  }
  return result;
}


//----- (00078E2D) --------------------------------------------------------
int sub_78E2D( int a1, int16_t *a2)
{
  int v2; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  if ( a1 < 500 || a1 >= 1000 )
  {
    if ( a1 >= 1000 && a1 < 1500 )
    {
      v2 = 2;
      a1 -= 1000;
    }
  }
  else
  {
    v2 = 1;
    a1 -= 500;
  }
  *a2 = a1;
  return v2;
}


//----- (00078E67) --------------------------------------------------------
void ValidatePlanetOrbits_78E67()
{
  int16_t i; // cx
  int16_t j; // cx
  int16_t k; // dx
  int v3; // eax
  int v4; // eax
  _WORD v5[6]; // [esp+0h] [ebp-10h] BYREF
  int v6; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < numPlanets_1999A2; ++i )
    GetPlanetIndexInSystem_79C6B(i);
  for ( j = 0; j < numStars_19999A; ++j )
  {
    memset(v5, 0, 10);
    for ( k = 0; k < 5; ++k )
    {
      v6 = 113 * j + ((uint8_t*)stars_19306C);
      v3 = *(int16_t *)(v6 + 2 * k + 74);
      if ( v3 != -1 )
      {
        v4 = (uint8_t*)planets_1930D4 + 17 * v3;
        if ( v5[*(uint8_t *)(v4 + 3)] )
        {
          _wcpp_1_unwind_leave(
            0,
            1,
            "orbit %d of star %d has more than 1 planet in it",
            *(uint8_t *)(v4 + 3),
            j);
          _wcpp_1_unwind_leave(0, 2, aRelateGameCond);
          _wcpp_1_unwind_leave(0, 3, "(%s)", (char *)(((uint8_t*)stars_19306C) + 113 * j));
          DebugPause_6497C();
        }
        v5[k] = 1;
      }
    }
  }
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (00078F4B) --------------------------------------------------------
_BOOL1 StarHasContactedColony_78F4B( int a1)
{
  _BOOL1 v2; // cl
  int16_t i; // bx
  int v4; // eax
  int v5; // eax

  v2 = 0;
  for ( i = 0; i < 5 && !v2; ++i )
  {
    v4 = stars_19306C[a1].planetIndex[i];
    if ( v4 > -1 )
    {
      v5 = planets_1930D4[v4].colony;
      if ( v5 > -1 )
        v2 = HasContactWith_78FB8(currentPlayer_19999C, (int8_t)colonies_192B18[v5].owner) != 0;
    }
  }
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00078FB8) --------------------------------------------------------
char HasContactWith_78FB8( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 >= 0 && a2 < numPlayers_199998 )
    return *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1412);
  else
    return 0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00078FE6) --------------------------------------------------------
void DecreaseMapZoom_78FE6()
{
  if ( --mapZoom_19999E <= 0 )
    mapZoom_19999E = 0;
}
// 19999E: using guessed type int16_t mapZoom_19999E;


//----- (00079001) --------------------------------------------------------
_BOOL1 sub_79001( int a1)
{
  char v2; // dl
  int16_t i; // ax

  a1 = (int16_t)a1;   /* wave 184: 7900B movsx ebx, si */
  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    if ( (uint16_t)stars_19306C[a1].planetIndex[i] != 0xFFFF )
      ++v2;
  }
  return v2 == 0;
}
// 19306C: using guessed type int stars_19306C;


//----- (00079037) --------------------------------------------------------
_BOOL1 sub_79037( int a1)
{
  _BOOL1 v2; // dl
  int16_t i; // ax
  int v4; // ebx
  int v5; // ebx

  v2 = 0;
  for ( i = 0; i < 5 && !v2; ++i )
  {
    v4 = stars_19306C[a1].planetIndex[i];
    if ( v4 > -1 )
    {
      v5 = planets_1930D4[v4].colony;
      if ( v5 > -1 )
        v2 = (int8_t)colonies_192B18[v5].owner != currentPlayer_19999C;
    }
  }
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000790A4) --------------------------------------------------------
int GetMapScaleForZoom_790A4( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 )
  {
    if ( a1 == 1 )
    {
      if ( mapScaleMax_1999A0 < 15 )
        goto LABEL_3;
      result = 15;
    }
    else if ( a1 == 2 )
    {
      if ( mapScaleMax_1999A0 < 20 )
        goto LABEL_3;
      result = 20;
    }
    else
    {
      if ( mapScaleMax_1999A0 < 30 )
        goto LABEL_3;
      result = 30;
    }
  }
  else
  {
    if ( mapScaleMax_1999A0 < 10 )
    {
LABEL_3:
      result = mapScaleMax_1999A0;
      goto LABEL_13;
    }
    result = 10;
  }
LABEL_13:
  if ( (_WORD)result == mapScaleMax_1999A0 )
  {
    word_199980 = 0;
    word_19997E = 0;
    word_19998A = 0;
    word_19998E = 0;
    word_199984 = 0;
    word_199986 = 0;
  }
  return result;
}
// 19997E: using guessed type int16_t word_19997E;
// 199980: using guessed type int16_t word_199980;
// 199984: using guessed type int16_t word_199984;
// 199986: using guessed type int16_t word_199986;
// 19998A: using guessed type int16_t word_19998A;
// 19998E: using guessed type int16_t word_19998E;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (00079138) --------------------------------------------------------
int sub_79138( int a1, unsigned int a2, char *a3, int a4)
{
  int16_t v6; // ax
  int16_t v7; // bx
  int16_t v8; // bx
  int v9; // eax
  int16_t v10; // cx
  int16_t i; // bx
  int v12; // eax
  int v13; // eax
  char v14; // dl
  int result; // eax
  int16_t v16; // [esp+0h] [ebp-14h]
  int16_t v17; // [esp+Ch] [ebp-8h]
  char v18; // [esp+10h] [ebp-4h]

  v6 = 11;
  v17 = 14;
  v7 = 1;
  v18 = 0;
  if ( a4 )
    v16 = byte_199F31;
  else
    v16 = 0;
  if ( a1 >= 8 && a1 < 15 )
  {
    v8 = 4;
    v18 = 1;
LABEL_7:
    v17 = v6;
    CopyColorRamp_8F6F8(a2, v8, v6, a3);
    goto LABEL_14;
  }
  v9 = (uint8_t*)players_197F98 + 3753 * a1;
  if ( *(_BYTE *)(v9 + 38) == 3 )
  {
    v8 = 12;
    v6 = 22;
    v18 = 2;
    goto LABEL_7;
  }
  if ( a1 < 8 )
  {
    v10 = (uint8_t)byte_10010[*(uint8_t *)(v9 + 38)];
    v7 = v10 + 1;
    v17 = v10 + 6;
    if ( *(_BYTE *)(v9 + 38) == 4 )
      v17 = v10 + 5;
  }
  CopyColorRamp_8F6F8(a2, v7, v17, a3);
LABEL_14:
  for ( i = 1; i < 8; ++i )
  {
    if ( v18 == 1 )
    {
      a3[i] += v16;
    }
    else
    {
      if ( v18 == 2 )
        v12 = (7 * v16 - (__CFSHL__((7 * v16) >> 31, 2) + 4 * ((7 * v16) >> 31))) >> 2;
      else
        v12 = 3 * v16 / 2;
      a3[i] += v12;
    }
    v13 = v17 + 8;
    if ( (uint8_t)a3[i] <= v13 )
      LOBYTE(v13) = a3[i];
    v14 = v13;
    result = i;
    a3[result] = v14;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F31: using guessed type char byte_199F31;


//----- (0007926C) --------------------------------------------------------
int ScaleToMapScale_7926C( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return 10 * a1 / mapScale_199992;
}
// 199992: using guessed type int16_t mapScale_199992;


//----- (0007927F) --------------------------------------------------------
/* vlna 89k: byl to prazdny pahyl s NO-OP JUMPOUT. asm:
     movsx edx, word_191992 / cwde / imul eax, edx / mov ebx, 0Ah
     jmp short loc_79279        ; loc_79279: cdq / idiv ebx / retn
   Ma tedy REGISTROVY ARGUMENT v EAX (cwde = int16_t) a VRACI hodnotu -
   je to OPACNY prevod k `ScaleToMapScale_7926C` (ten dela 10 * a1 / mapScale_199992).
   Dusledek pahylu: `sub_8C099` (rozmistovani zvlastnich objektu na mape)
   ukladalo do zaznamu NEINICIALIZOVANE lokalky, takze objekty mely
   souradnice 0 a kreslily se do leveho horniho rohu mapy na (21,22). */
int ScaleFromMapScale_7927F( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return (int16_t)a1 * mapScale_199992 / 10;
}
// 199992: using guessed type int16_t mapScale_199992;


//----- (00079293) --------------------------------------------------------
int sub_79293(int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (int16_t)a1 * mapScale_199992 / mapScaleMax_1999A0;   /* wave 184: 792A7 jmp 79279 (cdq; idiv ebx) */
}
// 199992: using guessed type int16_t mapScale_199992;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (000792A9) --------------------------------------------------------
_BOOL2 IsNormalStar_792A9( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return stars_19306C[a1].spectralClass < 6u;
}
// 19306C: using guessed type int stars_19306C;


//----- (000792C3) --------------------------------------------------------
int sub_792C3()
{
  int16_t v0; // bx
  int v1; // eax
  int v2; // edx
  int v3; // eax
  int v4; // edx
  int v5; // ebx
  int v6; // eax
  char v7; // bl

  byte_1823E0[0] = 0;
  byte_1823E1 = 4;
  byte_1823E2 = 9;
  byte_1823E3 = 15;
  byte_1823E4 = 22;
  byte_1823E5 = 30;
  byte_1823E6 = 39;
  byte_1823E7 = 48;
  byte_1823E8 = 56;
  byte_1823E9 = 64;
  mapAnimFrame_19995E = 0;
  word_199972 = 0;
  word_199980 = 0;
  word_19997E = 0;
  word_19998A = 0;
  word_19998E = 0;
  word_199984 = 0;
  word_199986 = 0;
  word_1992C0[0] = -1;
  word_1992C2 = 0;
  word_1992C4 = 0;
  word_1992C6 = 0;
  word_1992C8 = 0;
  if ( gameMode_199F3A == 1 )
  {
    memset(&word_19C0E0, 0, 64);
    memset(&word_19C0A0, 0, 64);
    memset(&byte_19C120, 0, 8);
  }
  byte_199F31 = 0;
  byte_199F30 = 1;
  v0 = word_1992C0[0];
  v1 = 0;
  do
  {
    v2 = (int16_t)v1++;
    word_19C0A4[4 * v2] = v0;
  }
  while ( (int16_t)v1 < 8 );
  v3 = 0;
  do
  {
    v4 = 3 * (int16_t)v3;
    *(int16_t *)((char *)&word_199BCD + v4) = -1000;
    byte_199BCF[v4] = 0;
    v5 = 14 * (int16_t)v3;
    LOWORD(v4) = word_1992C0[(int16_t)v3++];
    word_192FDE[v5] = v4;
  }
  while ( (int16_t)v3 < 5 );
  selectedStar_199960 = -1;
  word_19C53E = -1;
  byte_199F17 = 0;
  byte_19C18E = 0;
  word_199830 = 0;
  word_199988 = -1;
  word_199974 = 0;
  byte_199F0A = 2;
  word_1999FC = 0;
  word_199A06 = -1;
  word_19995C = -1;
  word_199964 = -1;
  word_199956 = 0;
  word_199A04 = 102;
  word_1999CA = -1;
  word_1999C0 = -1;
  byte_199F09 = 0;
  byte_199F1D = -1;
  byte_199F23 = 0;
  byte_199F33 = 0;
  byte_199F21 = 0;
  dword_1975B8 = 0;
  byte_199F26 = 0;
  byte_19C198 = 0;
  word_19990C = 1;
  word_19990A = 1;
  byte_199F1F = 1;
  byte_19C1A0 = 0;
  byte_19BFC4 = 1;
  byte_19C191 = 1;
  word_19C180 = -1;
  byte_199F1B = -1;
  word_1999BA = 0;
  word_1931AC[0] = 33;
  word_1931AE = 29;
  word_1931B0 = 25;
  word_1931B2 = 23;
  word_1931B4 = 21;
  word_1931B6 = 17;
  word_1992B6 = 21;
  word_1992B8 = 33;
  word_1992BA = 45;
  word_1992BC = 57;
  word_1992BE = 69;
  byte_199EC2[0] = 19;
  byte_199EC3 = 20;
  byte_199EC4 = 22;
  byte_199EC5 = 22;
  byte_199EC6 = 24;
  word_19995A = 160;
  word_199970 = 117;
  byte_199F04 = 59;
  byte_199F03 = 61;
  byte_199F02 = 73;
  byte_199F01 = 76;
  mapScale_199992 = mapScaleMax_1999A0;
  v6 = 0;
  byte_199F07 = 0;
  byte_199F06 = 1;
  v7 = 0;
  do
  {
    byte_1992F2[(int16_t)v6++] = v7;
    v7 += 2;
  }
  while ( (int16_t)v6 < 10 );
  byte_199F1C = 0;
  sub_82D9B();
  return memset(byte_199E05, 0, sizeof(byte_199E05));
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1823E1: using guessed type char byte_1823E1;
// 1823E2: using guessed type char byte_1823E2;
// 1823E3: using guessed type char byte_1823E3;
// 1823E4: using guessed type char byte_1823E4;
// 1823E5: using guessed type char byte_1823E5;
// 1823E6: using guessed type char byte_1823E6;
// 1823E7: using guessed type char byte_1823E7;
// 1823E8: using guessed type char byte_1823E8;
// 1823E9: using guessed type char byte_1823E9;
// 192FDE: using guessed type int16_t word_192FDE[];
// 1931AC: using guessed type int16_t word_1931AC[];
// 1931AE: using guessed type int16_t word_1931AE;
// 1931B0: using guessed type int16_t word_1931B0;
// 1931B2: using guessed type int16_t word_1931B2;
// 1931B4: using guessed type int16_t word_1931B4;
// 1931B6: using guessed type int16_t word_1931B6;
// 1975B8: using guessed type int dword_1975B8;
// 1992B6: using guessed type int16_t word_1992B6;
// 1992B8: using guessed type int16_t word_1992B8;
// 1992BA: using guessed type int16_t word_1992BA;
// 1992BC: using guessed type int16_t word_1992BC;
// 1992BE: using guessed type int16_t word_1992BE;
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992C2: using guessed type int16_t word_1992C2;
// 1992C4: using guessed type int16_t word_1992C4;
// 1992C6: using guessed type int16_t word_1992C6;
// 1992C8: using guessed type int16_t word_1992C8;
// 199830: using guessed type int16_t word_199830;
// 19990A: using guessed type int16_t word_19990A;
// 19990C: using guessed type int16_t word_19990C;
// 199956: using guessed type int16_t word_199956;
// 19995A: using guessed type int16_t word_19995A;
// 19995C: using guessed type int16_t word_19995C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 199960: using guessed type int16_t selectedStar_199960;
// 199964: using guessed type int16_t word_199964;
// 199970: using guessed type int16_t word_199970;
// 199972: using guessed type int16_t word_199972;
// 199974: using guessed type int16_t word_199974;
// 19997E: using guessed type int16_t word_19997E;
// 199980: using guessed type int16_t word_199980;
// 199984: using guessed type int16_t word_199984;
// 199986: using guessed type int16_t word_199986;
// 199988: using guessed type int16_t word_199988;
// 19998A: using guessed type int16_t word_19998A;
// 19998E: using guessed type int16_t word_19998E;
// 199992: using guessed type int16_t mapScale_199992;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999BA: using guessed type int16_t word_1999BA;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999CA: using guessed type int16_t word_1999CA;
// 1999FC: using guessed type int16_t word_1999FC;
// 199A04: using guessed type int16_t word_199A04;
// 199A06: using guessed type int16_t word_199A06;
// 199BCD: using guessed type int16_t word_199BCD;
// 199EC3: using guessed type char byte_199EC3;
// 199EC4: using guessed type char byte_199EC4;
// 199EC5: using guessed type char byte_199EC5;
// 199EC6: using guessed type char byte_199EC6;
// 199F01: using guessed type char byte_199F01;
// 199F02: using guessed type char byte_199F02;
// 199F03: using guessed type char byte_199F03;
// 199F04: using guessed type char byte_199F04;
// 199F06: using guessed type char byte_199F06;
// 199F07: using guessed type char byte_199F07;
// 199F09: using guessed type char byte_199F09;
// 199F0A: using guessed type char byte_199F0A;
// 199F17: using guessed type char byte_199F17;
// 199F1B: using guessed type char byte_199F1B;
// 199F1C: using guessed type char byte_199F1C;
// 199F1D: using guessed type char byte_199F1D;
// 199F1F: using guessed type char byte_199F1F;
// 199F21: using guessed type char byte_199F21;
// 199F23: using guessed type char byte_199F23;
// 199F26: using guessed type char byte_199F26;
// 199F30: using guessed type char byte_199F30;
// 199F31: using guessed type char byte_199F31;
// 199F33: using guessed type char byte_199F33;
// 199F3A: using guessed type char gameMode_199F3A;
// 19BFC4: using guessed type char byte_19BFC4;
// 19C0A0: using guessed type int16_t word_19C0A0;
// 19C0A4: using guessed type int16_t word_19C0A4[30];
// 19C0E0: using guessed type int16_t word_19C0E0;
// 19C120: using guessed type char byte_19C120;
// 19C180: using guessed type int16_t word_19C180;
// 19C18E: using guessed type char byte_19C18E;
// 19C191: using guessed type char byte_19C191;
// 19C198: using guessed type char byte_19C198;
// 19C1A0: using guessed type char byte_19C1A0;
// 19C53E: using guessed type int16_t word_19C53E;


//----- (0007962C) --------------------------------------------------------
void sub_7962C()
{
  word_1992C0[0] = -1;
  word_1992C2 = 0;
  word_1992C4 = -1;
  word_1992C6 = 0;
  word_1992C8 = 0;
  sub_79756();
  memset(byte_190488, 0, 8);   /* wave 184: 7966C jmp 79624 */
}
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992C2: using guessed type int16_t word_1992C2;
// 1992C4: using guessed type int16_t word_1992C4;
// 1992C6: using guessed type int16_t word_1992C6;
// 1992C8: using guessed type int16_t word_1992C8;


//----- (0007966E) --------------------------------------------------------
int sub_7966E( int a1)
{
  int v2; // edx
  int16_t i; // ax
  int v4; // ebx

  v2 = 0;
  for ( i = 0; i < 5 && !(_WORD)v2; ++i )
  {
    v4 = stars_19306C[a1].planetIndex[i];
    if ( v4 > -1 && planets_1930D4[v4].colony > -1 )
      v2 = 1;
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000796BF) --------------------------------------------------------
int16_t IncreaseMapZoom_796BF()
{
  int16_t result; // ax

  result = ++mapZoom_19999E;
  if ( mapZoom_19999E >= mapZoomMax_19997C )
  {
    result = mapZoomMax_19997C;
    mapZoom_19999E = mapZoomMax_19997C;
  }
  return result;
}
// 19997C: using guessed type int16_t mapZoomMax_19997C;
// 19999E: using guessed type int16_t mapZoom_19999E;


//----- (000796E2) --------------------------------------------------------
int IncreaseMapZoomChecked_796E2()
{
  int v0; // eax
  char v1; // al

  v0 = mapZoom_19999E + 1;
  if ( mapZoomMax_19997C <= v0 )
    LOWORD(v0) = mapZoomMax_19997C;
  mapZoom_19999E = v0;
  v1 = GetMapZoomIndex_79917();
  if ( v1 > mapZoom_19999E )
    return 1;
  mapZoom_19999E = v1;
  return 0;
}
// 19997C: using guessed type int16_t mapZoomMax_19997C;
// 19999E: using guessed type int16_t mapZoom_19999E;


//----- (0007971F) --------------------------------------------------------
void sub_7971F()
{
  word_19301A = 200;
  word_193018 = 272;
  word_19301C = 22;
  word_19301E = 22;
  word_193028 = 200;
  word_19302A = 39;
}
// 193018: using guessed type int16_t word_193018;
// 19301A: using guessed type int16_t word_19301A;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 193028: using guessed type int16_t word_193028;
// 19302A: using guessed type int16_t word_19302A;


//----- (00079756) --------------------------------------------------------
int sub_79756()
{
  int v0; // ebx
  int v1; // eax
  int16_t v2; // dx

  memset(word_192FDC, 0, 140);
  word_192FDC[0] = 0;
  word_192FF8 = 1;
  word_193014 = 2;
  word_193030 = 3;
  word_19304C = 4;
  v0 = 0;
  do
  {
    word_1992E8[(int16_t)v0] = v0;
    v1 = 14 * (int16_t)v0;
    word_192FE4[v1] = -1;
    v2 = word_1992C0[(int16_t)v0];
    word_192FE6[v1] = -1;
    ++v0;
    word_192FDE[v1] = v2;
  }
  while ( (int16_t)v0 < 5 );
  sub_7971F();
  return sub_797DD();
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192FDC: using guessed type int16_t word_192FDC[];
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FF8: using guessed type int16_t word_192FF8;
// 193014: using guessed type int16_t word_193014;
// 193030: using guessed type int16_t word_193030;
// 19304C: using guessed type int16_t word_19304C;
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (000797DD) --------------------------------------------------------
int sub_797DD()
{
  int16_t v0; // ax
  int result; // eax

  dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_1, 0, lbxCachePool_193174);
  v0 = *(_WORD *)(dword_193070 + 2);
  word_192FE2[0] = *(_WORD *)dword_193070;
  word_192FE0[0] = v0;
  if ( word_192FE4[0] < 0 )
    word_192FE4[0] = 22;
  result = 0;
  if ( word_192FE6[0] < 0 )
    word_192FE6[0] = 22;
  return result;
}
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;


//----- (0007987A) --------------------------------------------------------
char sub_7987A( int a1)
{
  char v2; // bl
  int16_t i; // ax
  int v4; // edx

  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v4 = stars_19306C[a1].planetIndex[i];
    if ( v4 > -1 && planets_1930D4[v4].colony != -1 )
      v2 = 1;
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000798C4) --------------------------------------------------------
_BOOL1 sub_798C4( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return (int16_t)sub_79E8D(a1) != -1;
}


//----- (000798D2) --------------------------------------------------------
int16_t sub_798D2()
{
  int16_t result; // ax

  result = (uint8_t)galaxySize_199CB2;
  if ( numStars_19999A <= 20 )
    return 0;
  if ( numStars_19999A <= 36 )
    return 1;
  if ( numStars_19999A <= 54 )
    return 2;
  if ( numStars_19999A <= 72 )
    return 3;
  return result;
}
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB2: using guessed type char galaxySize_199CB2;


//----- (00079917) --------------------------------------------------------
int GetMapZoomIndex_79917()
{
  switch ( mapScale_199992 )
  {
    case 10:
      if ( mapZoomMax_19997C < 0 )
        return mapZoomMax_19997C;
      return 0;
    case 15:
      if ( mapZoomMax_19997C < 1 )
        return mapZoomMax_19997C;
      return 1;
    case 20:
      if ( mapZoomMax_19997C < 2 )
        return mapZoomMax_19997C;
      return 2;
    default:
      if ( mapZoomMax_19997C < 3 )
        return mapZoomMax_19997C;
      return 3;
  }
}
// 19997C: using guessed type int16_t mapZoomMax_19997C;
// 199992: using guessed type int16_t mapScale_199992;


//----- (00079979) --------------------------------------------------------
/* vlna 89: funkce VRACI pocet ruznych typu planet - asm konci
   `mov eax, ecx / jmp locret_78F44`. Davkova zmena z vlny 79 ji povazovala
   za void, takze volajici sub_85C8A testoval smeti. */
int sub_79979( int a1)
{
  int v2; // ecx
  int16_t v3; // dx
  int v4; // eax
  int v5; // eax
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  memset(v6, 0, sizeof(v6));
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    v4 = stars_19306C[a1].planetIndex[v3];
    if ( v4 > -1 )
    {
      v5 = planets_1930D4[v4].colony;
      if ( v5 > -1 && !v6[(int8_t)colonies_192B18[v5].owner] )
      {
        ++v2;
        v6[(int8_t)colonies_192B18[v5].owner] = 1;
      }
    }
    if ( ++v3 >= 5 )
      return v2;   /* vlna 89: epilog vraci ECX (= v2) */
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000799F7) --------------------------------------------------------
int sub_799F7(int a1, int a2, _WORD *a3, int a4)
{
  int v5; // eax
  int v6; // edx
  int16_t i; // dx
  int result; // eax
  char v9; // cl
  int16_t v10; // [esp+0h] [ebp-Ch]
  uint8_t *pRec = 0;   /* vlna 88: skutecny ukazatel misto orezaneho int */

  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  // PORT (vlna 88): `v10` ([ebp-0Ch]) je SPILLNUTE EAX, tedy `a1` - index
  // hvezdy. asm: `enter 8, 0 / push eax`. IDA z nej udelala neinicializovanou
  // lokalku, takze `113 * v10` ukazovalo mimo pole hvezd a mapa se nevykreslila
  // (zmereno: SEH pri cteni v sub_799F7 <- GetStarDisplayOwner_7A1A8 <- UpdateStarDisplayOwners2_8A503 <- sub_8B956).
  v10 = (int16_t)a1;
  *a3 = 0;
  v5 = 0;
  do
  {
    v6 = (int16_t)v5++;
    *(_WORD *)(a2 + 2 * v6) = 0;
  }
  while ( (int16_t)v5 < 8 );
  for ( i = 0; i < 5; ++i )
  {
    result = stars_19306C[v10].planetIndex[i];
    if ( result > -1 )
    {
      result = planets_1930D4[result].colony;
      if ( result > -1 )
      {
        // vlna 88: `int result` dostaval UKAZATEL (`colonies_192B18` je
        // `uint8_t *`), takze se na x64 orezal.
        pRec = 361 * result + (uint8_t*)colonies_192B18;
        if ( *(char *)pRec > -1 )
        {
          LOWORD(result) = *(char *)pRec;
          if ( a4 && (_WORD)result != currentPlayer_19999C )
          {
            if ( (result & 0x8000u) == 0 && (int16_t)result < numPlayers_199998 )
              v9 = *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + (int16_t)result + 1412);
            else
              v9 = 0;
          }
          else
          {
            v9 = 1;
          }
          if ( v9 )
          {
            if ( !*(_WORD *)(a2 + 2 * (int16_t)result) )
              ++*a3;
            result = (int16_t)result;
            ++*(_WORD *)(a2 + 2 * (int16_t)result);
          }
        }
      }
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00079AE8) --------------------------------------------------------
char sub_79AE8_131( int a1)
{
  char v3; // dl
  int16_t i; // ax
  int v5; // ebx

  v3 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v5 = stars_19306C[a1].planetIndex[i];
    if ( v5 > -1 && planets_1930D4[v5].foodbase )
      ++v3;
  }
  return v3;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00079B2D) --------------------------------------------------------
char CountStarPlanets_79B2D( int a1)
{
  char v3; // dl
  int16_t i; // ax
  int v5; // ebx

  v3 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v5 = stars_19306C[a1].planetIndex[i];
    if ( v5 != -1 && planets_1930D4[v5].type == 3 )
      ++v3;
  }
  return v3;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00079B73) --------------------------------------------------------
int sub_79B73( int a1)
{
  int v2; // ebx
  int16_t i; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  for ( i = 0; i < 500; ++i )
  {
    if ( GetShipOwner_77FF5(i) == a1 && (int8_t)ships_197F9C[i].status < 3 )
      ++v2;
  }
  return v2;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (00079BAE) --------------------------------------------------------
char sub_79BAE( int a1)
{
  char v3; // dl
  int16_t i; // ax

  v3 = 0;
  for ( i = 0; i < 5; ++i )
  {
    if ( (uint16_t)stars_19306C[a1].planetIndex[i] != 0xFFFF )
      ++v3;
  }
  return v3;
}
// 19306C: using guessed type int stars_19306C;


//----- (00079BEB) --------------------------------------------------------
int sub_79BEB( int a1, int a2)
{
  int v2; // ecx
  _BYTE v4[16]; // [esp+0h] [ebp-14h] BYREF
  int16_t v5[2]; // [esp+10h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = -1;
  v5[0] = a1;
  v5[1] = -1;
  CalcFleetTravel_FF799(v5, a2, v4);
  if ( v4[5] )
    LOWORD(v2) = v4[4];
  return nullsub_4(v2);
}
// 79C1C: using guessed type int nullsub_4(_DWORD);


//----- (00079C1D) --------------------------------------------------------
_BOOL1 sub_79C1D( int a1)
{
  char v1; // dl
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 0;
  if ( a1 != -1 )
  {
    v2 = planets_1930D4[a1].colony;
    if ( v2 != -1 )
      return colonies_192B18[v2].isOutpost != 0;
  }
  return v1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00079C54) --------------------------------------------------------
int16_t GetStarPlanet_79C54( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return (uint16_t)stars_19306C[a1].planetIndex[a2];
}
// 19306C: using guessed type int stars_19306C;


//----- (00079C6B) --------------------------------------------------------
/* PORT (vlna 125): funkce vraci `dl` (asm: `mov al, dl` tesne pred skokem na
   spolecny epilog `locret_78F44`) - je to poradove cislo planety v soustave,
   tedy index rimske cislice v `off_17D5E4`. IDA ji udelala `void` a v
   `FormatPlanetName_77E1F` nechala `v4` neinicializovanou (`variable 'v4' is possibly
   undefined`), takze kazda planeta dostala tutez cislici. */
char GetPlanetIndexInSystem_79C6B( int a1)
{
  int16_t v2; // si
  int16_t v3; // bx
  char v4; // dl
  int v5; // eax
  int16_t v6; // [esp+0h] [ebp-4h]

  v2 = 0;
  v3 = 0;
  v6 = planets_1930D4[a1].star;
  v4 = 0;
  while ( v3 < 5 && !v2 )
  {
    v5 = 113 * v6 + ((uint8_t*)stars_19306C) + 2 * v3;
    if ( a1 == *(_WORD *)(v5 + 74) )
    {
      v2 = 1;
    }
    else if ( *(int16_t *)(v5 + 74) > -1 )
    {
      ++v4;
    }
    ++v3;
  }
  return v4;   /* vlna 125: asm `mov al, dl` pred skokem na locret_78F44 */
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00079CD2) --------------------------------------------------------
int16_t sub_79CD2( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return planets_1930D4[stars_19306C[a1].planetIndex[a2]].type;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00079CF9) --------------------------------------------------------
int sub_79CF9(int a1, int a2)
{
  return ((int)*(uint8_t *)(a2 + 63) >> (((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753)) & 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00079D1C) --------------------------------------------------------
_BOOL1 HasColonyAtStar_79D1C( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return (uint16_t)GetBit_1276F0(((uint8_t*)stars_19306C) + 113 * a2 + 56, a1) != 0;
}
// 19306C: using guessed type int stars_19306C;


//----- (00079D40) --------------------------------------------------------
_BOOL1 sub_79D40(int a1)
{
  return *(_BYTE *)(a1 + 64) != 0;
}


//----- (00079D48) --------------------------------------------------------
_BOOL1 sub_79D48(int a1)
{
  return *(_BYTE *)(a1 + 63) != 0;
}


//----- (00079D50) --------------------------------------------------------
/* vlna 146: PRAZDNY THUNK. asm (cseg01:00079D50) je presna kopie sub_79CF9,
   jen cte bajt na +40h misto +3Fh, a sdili s ni telo od loc_79D0F:
       movsx ecx, ax / mov eax, ebx / sar eax, cl / and eax, 1 / retn
   IDA z nej udelala `JUMPOUT(0x79D0F)`, coz je v portu NO-OP: funkce nic
   nevracela a oba volajici cetli neinicializovanou promennou. Dusledek:
   na galakticke mape se kreslil znak, ktery original nema. */
int sub_79D50(int a1, int a2)
{
  return ((int)*(uint8_t *)(a2 + 64) >> (((uint8_t*)a1 - (uint8_t*)players_197F98) / 3753)) & 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00079D68) --------------------------------------------------------
int sub_79D68( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return ((int)stars_19306C[a2].hasJumpgate >> a1) & 1;
}
// 19306C: using guessed type int stars_19306C;


//----- (00079D86) --------------------------------------------------------
_BOOL1 sub_79D86(int a1, int a2)
{
  _BOOL1 v3; // dl
  int16_t i; // ax
  int v5; // ebx
  int v6; // ebx

  v3 = 0;
  for ( i = 0; i < 5 && !v3; ++i )
  {
    v5 = stars_19306C[a2].planetIndex[i];
    if ( v5 > -1 )
    {
      v6 = planets_1930D4[v5].colony;
      if ( v6 > -1 )
        v3 = colonies_192B18[v6].isOutpost != 0;
    }
  }
  return v3;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00079DEA) --------------------------------------------------------
/* vlna 148: PRAZDNY THUNK, sourozenec sub_79D68 - lisi se jen offsetem
   bajtu (+3Dh = 61 misto +3Eh = 62) a sdili s ni telo od loc_79D7F:
       sar eax, cl / and eax, 1 / pop ecx / retn
   Pozn.: jediny volajici (sub_83741) navratovou hodnotu zahazuje i
   v originale (movsx eax, word_19199C ji hned prepise), takze to je
   oprava vernosti, ne zmena chovani. */
int sub_79DEA(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return ((int)stars_19306C[a2].hasStargate >> a1) & 1;
}
// 19306C: using guessed type int stars_19306C;


//----- (00079E06) --------------------------------------------------------
_BOOL1 IsPlayerOmniscient_79E06( int a1)
{
  int v1; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  return GetPlayerSeeAllFlag_94877(a1) || (uint8_t)players_197F98[v1].traits[27];
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00079E32) --------------------------------------------------------
char IsStarExploredBy_79E32( int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return (1 << a1) & stars_19306C[a2].visited;
}
// 19306C: using guessed type int stars_19306C;


//----- (00079E4D) --------------------------------------------------------
_BOOL1 sub_79E4D( int a1, int a2)
{
  char v2; // al

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = (1 << a1) & stars_19306C[a2].visited;
  return stars_19306C[a2].special == 9 && v2;
}
// 19306C: using guessed type int stars_19306C;


//----- (00079E8D) --------------------------------------------------------
int sub_79E8D( int a1)
{
  int v2; // ebx
  int16_t i; // dx
  int j; // eax
  int16_t v6; // [esp+4h] [ebp-4h]

  v2 = -1;
  for ( i = 0; i < 5 && (int16_t)v2 == -1; ++i )
  {
    v6 = (uint16_t)stars_19306C[a1].planetIndex[i];
    if ( v6 > -1 )
    {
      for ( j = 0; (int16_t)j < numPlayers_199998; ++j )
      {
        if ( players_197F98[(int16_t)j].homePlayerId == v6 )
          v2 = j;
      }
    }
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00079F05) --------------------------------------------------------
int RandomPreserveSeed_79F05(unsigned int a1)
{
  int v2; // edx

  v2 = GetRandomSeed_12484C();
  LOWORD(a1) = Random_1247A0(a1);
  SetRandomSeed_124820(v2);
  return (int16_t)a1;
}


//----- (00079F26) --------------------------------------------------------
int sub_79F26(int a1, int a2, int a3)
{
  int16_t i; // cx
  uint64_t v6; // rax
  int v7; // eax
  int16_t v8; // bx
  int result; // eax
  unsigned int v10; // [esp+0h] [ebp-Ch]

  for ( i = 0; ; ++i )
  {
    result = 3 * a2 / 2;
    if ( result <= i )
      break;
    if ( a3 )
    {
      v6 = j___clock(result, 0, a2);
      v10 = v6 % (unsigned int)a2;
      v7 = j___clock(v6 / (unsigned int)a2, 0, a2) % (uint64_t)(unsigned int)a2;
    }
    else
    {
      v10 = Random_1247A0(a2) - 1;
      LOWORD(v7) = Random_1247A0(a2) - 1;
    }
    if ( (_WORD)v7 != (_WORD)v10 )
    {
      v8 = *(_WORD *)(a1 + 2 * (int16_t)v10);
      *(_WORD *)(a1 + 2 * (int16_t)v10) = *(_WORD *)(a1 + 2 * (int16_t)v7);
      *(_WORD *)(a1 + 2 * (int16_t)v7) = v8;
    }
  }
  return result;
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);


//----- (00079FA6) --------------------------------------------------------
int sub_79FA6()
{
  int v0; // edx
  int v2; // [esp+0h] [ebp-4h] BYREF

  v0 = fopen(aSeed_0, aRt_0);
  fscanf(v0, "%ld", &v2);
  fclose(v0);
  return v2;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 138E95: using guessed type _DWORD fscanf(_DWORD, char *, ...);


//----- (00079FDB) --------------------------------------------------------
int sub_79FDB()
{
  int16_t i; // dx
  int result; // eax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    result = 113 * i + ((uint8_t*)stars_19306C);
    *(_BYTE *)(result + 51) |= 1 << currentPlayer_19999C;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0007A00A) --------------------------------------------------------
int SetMapLabelFont_7A00A( int a1, int a2, unsigned int a3)
{
  char v4[8]; // [esp+0h] [ebp-8h] BYREF

  switch ( mapScale_199992 )
  {
    case 10:
      a3 = 3;
      break;
    case 15:
    case 20:
      a3 = 2;
      break;
    case 30:
      a3 = 1;
      break;
  }
  sub_79138(a1, a3, v4, a2);
  return SetFontStyle_120BB5(a3, (int)v4);
}
// 199992: using guessed type int16_t mapScale_199992;


//----- (0007A06C) --------------------------------------------------------
char ApplySoundSettings_7A06C()
{
  int16_t v0; // ax
  int16_t v1; // dx

  if ( (uint8_t)optMusicVolume_199BF0 >= 0x64u )
    v0 = 100;
  else
    v0 = (uint8_t)optMusicVolume_199BF0;
  v1 = v0;
  if ( optMusic_199BEF )
    EnableStreamMusic_113CFB();
  else
    DisableStreamMusic_113D23();
  SetStreamMusicVolume_113C6B(v1);
  SetStreamMusicSampleVolume_113AF2(v1);
  if ( optSoundFx_199BED )
  {
    EnableSoundFx_112269();
    sub_112857(-1);
  }
  else
  {
    StopAllSoundFx_112816();
  }
  return sub_112686((uint8_t)optSoundFxVolume_199BEE);
}
// 199BED: using guessed type char optSoundFx_199BED;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BEF: using guessed type char optMusic_199BEF;
// 199BF0: using guessed type char optMusicVolume_199BF0;


//----- (0007A0D9) --------------------------------------------------------
int16_t sub_7A0D9( int a1)
{
  int v1; // edx
  int16_t result; // ax
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  result = -1;
  if ( v1 > -1 )
  {
    v3 = colonies_192B18[v1].planet;
    if ( v3 > -1 )
      return planets_1930D4[v3].star;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007A115) --------------------------------------------------------
_BOOL1 IsOrionStar_7A115( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return strcmp(((uint8_t*)stars_19306C) + 113 * a1, aOrion) == 0;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;


//----- (0007A133) --------------------------------------------------------
_BOOL1 sub_7A133( int a1)
{
  char v2; // bl
  int16_t v3; // ax
  char v4; // bh
  int v5; // edx
  int v6; // edx

  v2 = 0;
  v3 = 0;
  v4 = 0;
  do
  {
    v5 = stars_19306C[a1].planetIndex[v3];
    if ( v5 != -1 )
    {
      v6 = planets_1930D4[v5].colony;
      if ( v6 != -1 )
      {
        if ( colonies_192B18[v6].isOutpost )
          ++v2;
        else
          ++v4;
      }
    }
    ++v3;
  }
  while ( v3 < 5 );
  return v2 && !v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0007A1A8) --------------------------------------------------------
int GetStarDisplayOwner_7A1A8( int a1, int a2)
{
  int v3; // esi
  _BOOL1 v4; // al
  int v5; // ebx
  int16_t v6; // cx
  int i; // edx
  _WORD v9[8]; // [esp+0h] [ebp-14h] BYREF
  int16_t v10; // [esp+10h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = -1;
  v4 = GetPlayerSeeAllFlag_94877(a2) || (uint8_t)players_197F98[a2].traits[27];
  sub_799F7(a1, (int)v9, &v10, !v4);
  if ( (int16_t)v9[currentPlayer_19999C] <= 0 )
  {
    v5 = -1;
    v6 = 0;
    for ( i = 0; (int16_t)i < numPlayers_199998; ++i )
    {
      if ( v6 < (int16_t)v9[(int16_t)i] )
      {
        v5 = i;
        v6 = v9[(int16_t)i];
      }
    }
    if ( (int16_t)v5 > -1 )
      return v5;
  }
  else
  {
    LOWORD(v3) = currentPlayer_19999C;
  }
  return v3;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0007A25F) --------------------------------------------------------
int ShowMessageByType_7A25F(_BYTE *a1, int a2, int a3)
{
  int v4; // eax
  int v5; // ebx
  int v6; // ebx
  char v8[100]; // [esp+0h] [ebp-68h] BYREF
  int v9; // [esp+64h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v9 = -1;
  switch ( a3 )
  {
    case 1:
      sub_124B65();
      *a1 = 1;
      v4 = ConfirmDialog_77658(a2);   /* wave 182: YES/NO answer was dropped */
      v9 = v4;
      goto LABEL_12;
    case 2:
      strcpy(v8, (char *)&textBuffer_18FF78);
      sub_124B65();
      *a1 = 1;
      ShowTitledMessage_A5EB2((int)v8, a2);
      goto LABEL_12;
    case 3:
      sub_124B65();
      *a1 = 1;
      sub_77433(a2);
      goto LABEL_12;
    case 4:
      if ( byte_199F09 < 0 )
        byte_199F09 = 126;
      sub_124B65();
      v5 = byte_199F09;
      *a1 = 1;
      sub_A5EBC(v8, a2, v5);
      goto LABEL_12;
    case 5:
      if ( byte_199F09 < 0 )
        byte_199F09 = 126;
      sub_124B65();
      v6 = byte_199F09;
      *a1 = 1;
      sub_A5EBC(0, a2, v6);
      *a1 = 1;
      sub_124C08();
      byte_199F09 = 0;
      return v9;
    default:
      sub_124B65();
      *a1 = 1;
      ShowMessage_77423(a2);
LABEL_12:
      *a1 = 1;
      sub_124C08();
      return v9;
  }
}
// 77433: using guessed type int sub_77433(_DWORD);
// A5EBC: using guessed type int sub_A5EBC(_DWORD, _DWORD, _DWORD);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 199F09: using guessed type char byte_199F09;


//----- (0007A352) --------------------------------------------------------
int sub_7A352(int a1)
{
  int v2; // [esp+0h] [ebp-8h] BYREF
  int v3; // [esp+4h] [ebp-4h] BYREF

  v3 = 2;
  sub_7A371(a1, (int)&v2, (int16_t *)&v3);
  return v2;
}


//----- (0007A371) --------------------------------------------------------
int sub_7A371(int result, int a2, int16_t *a3)
{
  int16_t v3; // si
  int16_t i; // cx
  int v5; // edx

  v3 = *a3;
  if ( *a3 < 1 || v3 > numShips_199994 )
    v3 = numShips_199994;
  *a3 = 0;
  for ( i = 0; i < numShips_199994 && v3 >= *a3; ++i )
  {
    v5 = 113 * i + ((uint8_t*)stars_19306C);
    if ( *(_WORD *)(v5 + 15) == *(_WORD *)(result + 15) && *(_WORD *)(v5 + 17) == *(_WORD *)(result + 17) )
      *(_WORD *)(a2 + 2 * (*a3)++) = i;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 199994: using guessed type int16_t numShips_199994;


//----- (0007A3E3) --------------------------------------------------------
int FindStarAt_7A3E3( int a1, int a2)
{
  int v3; // ebx
  int16_t v4; // si
  int i; // edx
  int v6; // eax

  v3 = -1;
  v4 = 0;
  for ( i = 0; (int16_t)i < numStars_19999A + 1 && !v4; ++i )
  {
    v6 = ((uint8_t*)stars_19306C) + 113 * (int16_t)i;
    if ( a1 == *(_WORD *)(v6 + 15) && *(_WORD *)(v6 + 17) == a2 )
    {
      v4 = 1;
      v3 = i;
    }
  }
  return v3;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0007A440) --------------------------------------------------------
int sub_7A440()
{
  int result; // eax

  switch ( mapScale_199992 )
  {
    case 10:
      return 3;
    case 15:
    case 20:
      return 2;
    case 30:
      return 1;
  }
  return result;
}
// 199992: using guessed type int16_t mapScale_199992;


//----- (0007A47A) --------------------------------------------------------
/* PORT (vlna 127): funkce vraci `cl` (asm: `mov al, cl` pred skokem na
   spolecny epilog `locret_7A43A`) - priznak "nasla se lod u teto hvezdy".
   Volajici `DrawPlanetsListRow_9BF70` na nem stavi `test al, al / jz`, ale IDA ji udelala
   `void` a nechala tam `v22` neinicializovanou (`variable 'v22' is possibly
   undefined`). Podle smeti se pak na PLANETS obcas vzal blok, ktery kresli
   "(%s)" s prazdnym jmenem - odtud "()" pod nazvem planety. */
char sub_7A47A( int a1, _WORD *a2)
{
  char v2; // cl
  int16_t i; // si
  int16_t v4; // bx
  int v5; // eax
  int16_t j; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  *a2 = 0;
  v2 = 0;
  for ( i = 0; ; ++i )
  {
    if ( i >= numFleetHeads_199A02 || v2 )
      return v2;   /* vlna 127: asm `mov al, cl` pred locret_7A43A */
    v4 = fleetHeads_192248[i];
    for ( j = *(int16_t *)((char *)&shipList_1975D4 + 5 * v4); ; j = *(int16_t *)((char *)&shipList_1975D4 + 5 * v4) )
    {
      v5 = ((uint8_t*)ships_197F9C) + 129 * j;
      if ( !*(_BYTE *)(v5 + 100) && *(char *)(v5 + 99) >= 8 && *(_WORD *)(v5 + 101) == a1 )
        break;
      v4 = *(int16_t *)((char *)&shipListNext_1975D6 + 5 * v4);
      if ( v4 == -1 )
        goto LABEL_9;
    }
    v2 = 1;
    *a2 = *(char *)(v5 + 99);
LABEL_9:
    ;
  }
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1975D6: using guessed type int16_t shipListNext_1975D6;
// 197F9C: using guessed type int ships_197F9C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0007A523) --------------------------------------------------------
char sub_7A523( int a1)
{
  char v2; // bl
  int16_t i; // ax

  v2 = 0;
  for ( i = 0; i < word_1999F8; ++i )
  {
    if ( a1 == word_1906C4[6 * i] )
      v2 = 1;
  }
  return v2;
}
// 1906C4: using guessed type int16_t word_1906C4[];
// 1999F8: using guessed type int16_t word_1999F8;


//----- (0007A54F) --------------------------------------------------------
int sub_7A54F()
{
  int v0; // edx
  int16_t i; // bx
  int v2; // eax

  v0 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v2 = (uint8_t*)players_197F98 + 3753 * i;
    if ( *(_BYTE *)(v2 + 40) == 100 && !*(_BYTE *)(v2 + 36) )
      ++v0;
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0007A586) --------------------------------------------------------
_DWORD *sub_7A586(int a1, int a2, int a3, _WORD *a4, _WORD *a5)
{
  int v5; // eax
  int16_t v8; // [esp+4h] [ebp-8h] BYREF
  int16_t v9; // [esp+8h] [ebp-4h] BYREF

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  MarkBlock_1112EC(mainPool_192ED4, a2);
  v5 = GetPictureBufferSize_12DAA4(a2, a3);
  dword_1932D0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v5 + 100);
  CreateBlankPicture_12D8F5(a2, a3, dword_1932D0);
  DrawPictureToBitmap_12F578(dword_1932D0, a1);
  sub_131528((_WORD *)dword_1932D0, &v9, &v8, a4, a5);
  return ReleaseBlock_1113CC(mainPool_192ED4, (int)&v9);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1932D0: using guessed type int dword_1932D0;


//----- (0007A5F7) --------------------------------------------------------
int sub_7A5F7( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v7; // eax
  int v8; // ebx
  int v9; // esi
  int v10; // edx
  char v11; // al
  int v12; // edi
  _BYTE v16[8]; // [esp+8h] [ebp-40h] BYREF
  int v17; // [esp+10h] [ebp-38h]
  int v18; // [esp+14h] [ebp-34h]
  int v19; // [esp+18h] [ebp-30h]
  int v20; // [esp+1Ch] [ebp-2Ch]
  int v21; // [esp+20h] [ebp-28h]
  int v22; // [esp+24h] [ebp-24h]
  int v23; // [esp+28h] [ebp-20h]
  int v24; // [esp+2Ch] [ebp-1Ch]
  int v25; // [esp+30h] [ebp-18h]
  int v26; // [esp+34h] [ebp-14h]
  int v27; // [esp+38h] [ebp-10h]
  int v28; // [esp+3Ch] [ebp-Ch]
  int v29; // [esp+40h] [ebp-8h]
  int v30; // [esp+44h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v29 = a4;
  v7 = 7 - a6;
  if ( v7 <= 0 )
    v7 = 0;
  v8 = 7;
  v30 = v7;
  v9 = 0;
  do
  {
    v10 = (int16_t)v8--;
    v11 = *(_BYTE *)(a5 + (int16_t)v9++);
    v16[v10] = v11;
  }
  while ( (int16_t)v9 < 8 );
  v18 = a2;
  v25 = a3;
  v19 = a1;
  DrawPatternLine_135870(a1, a2, a3, a2, a5, a6);
  v21 = (int16_t)v30;
  v26 = (int16_t)(a2 + 1);
  v23 = (int16_t)(a3 - 1);
  v22 = (int16_t)(a1 + 1);
  DrawPatternLine_135870(v22, v26, v23, v26, a5, (int16_t)v30);
  v24 = (int16_t)(a2 + 2);
  v27 = (int16_t)(a3 - 2);
  v20 = (int16_t)(a1 + 2);
  DrawPatternLine_135870(v20, v24, v27, v24, a5, a6);
  v17 = (int16_t)v29;
  DrawPatternLine_135870(v25, v18, v25, (int16_t)v29, a5, a6);
  v12 = (int16_t)(v29 - 1);
  DrawPatternLine_135870(v23, v26, v23, v12, a5, v21);
  v28 = (int16_t)(v29 - 2);
  DrawPatternLine_135870(v27, v24, v27, v28, a5, a6);
  DrawPatternLine_135870(v19, v17, v25, v17, (int)v16, a6);
  DrawPatternLine_135870(v22, v12, v23, v12, (int)v16, v21);
  DrawPatternLine_135870(v20, v28, v27, v28, (int)v16, a6);
  DrawPatternLine_135870(v19, v18, v19, v17, (int)v16, a6);
  DrawPatternLine_135870(v22, v26, v22, v12, (int)v16, v21);
  return DrawPatternLine_135870(v20, v24, v20, v28, (int)v16, a6);
}


//----- (0007A795) --------------------------------------------------------
int sub_7A795()
{
  int result; // eax

  if ( SHIWORD(dword_1B9222) <= 10 )
    result = SHIWORD(dword_1B9222);
  else
    result = 10;
  word_19BFC0 = result;
  qmemcpy(&unk_19BF0C, (void *)mouseList_1B9204, 12 * (int16_t)result);
  return result;
}
// 19BFC0: using guessed type int16_t word_19BFC0;
// 1B9204: using guessed type int mouseList_1B9204;
// 1B9222: using guessed type int dword_1B9222;


//----- (0007A7CF) --------------------------------------------------------
int16_t sub_7A7CF()
{
  int16_t result; // ax

  result = SetMouseList_123E6C((int)&unk_19BF0C, word_19BFC0);
  word_19BFC0 = 0;
  return result;
}
// 19BFC0: using guessed type int16_t word_19BFC0;


//----- (0007A7EC) --------------------------------------------------------
void sub_7A7EC()
{
  word_19BFC0 = 0;
}
// 19BFC0: using guessed type int16_t word_19BFC0;


//----- (0007A7F6) --------------------------------------------------------
_BOOL1 sub_7A7F6()
{
  return word_19BFC0 != 0;
}
// 19BFC0: using guessed type int16_t word_19BFC0;


