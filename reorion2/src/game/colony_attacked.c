#include <stdarg.h>
#include "orion_common.h"

/* bombing, attacks, ground combat results (0xB4800 - 0xB93C7) */

//----- (000B4800) --------------------------------------------------------
void ShowEnemyShipsBomb_B4800()
{
  int v0; // eax
  int v1; // eax
  char *v2; // eax
  int64_t v3; // rax
  int16_t *v4; // [esp-4h] [ebp-1F8h]
  _BYTE v5[500]; // [esp+0h] [ebp-1F4h] BYREF

  SetPageOff_124D41();
  if ( redrawBackground_182ACA )
  {
    Fill_128C32(0, 0, 639, 479, 0);
    v0 = LoadColonyGraphic_BBA8E(1);
    FlicDraw_12A478(0, 0, v0);
    v1 = LoadColonyGraphic_BBA8E(0);
    FlicDraw_12A478(0, 0, v1);
    SetColonyFont_BB04E(4u);
    v4 = GetPlanetName_77B28((uint16_t)colonies_192B18[curColony_19F7A8].planet);
    v2 = (char *)GetEString_CDF5C(283);
    v3 = sprintf(v5, v2, v4);
    PrintCentered_1210FD(319, (int16_t)(10), (int)v5);
  }
  sub_BEBDC();
  if ( redrawBackground_182ACA )
  {
    CopyOffToBack_124DEC();
    sub_124C08();
    redrawBackground_182ACA = 0;
  }
  else
  {
    sub_B46CF();
    if ( word_19DEBC < 1 )
      DrawBombingResults_B4B51();
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19DEBC: using guessed type int16_t word_19DEBC;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B48EB) --------------------------------------------------------
int sub_B48EB(int a1)
{
  int16_t i; // bx
  int result; // eax

  for ( i = 0; i < 49; ++i )
  {
    result = dword_19DEB8;
    if ( *(_BYTE *)(i + dword_19DEB8 + 14) )
    {
      result = 361 * curColony_19F7A8 + (uint8_t*)colonies_192B18;
      if ( *(_BYTE *)(i + result + 310) )
      {
        RemoveColonyBuilding_145EA(curColony_19F7A8, i, a1);
        result = dword_19DEB8;
        *(_WORD *)(dword_19DEB8 + 3) = 0;
        word_19DEBC = 0;
        *(_WORD *)(result + 6) = 0;
      }
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19DEB8: using guessed type int dword_19DEB8;
// 19DEBC: using guessed type int16_t word_19DEBC;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B494B) --------------------------------------------------------
int16_t ShowColonyBombed_B494B()
{
  char *v0; // eax
  int64_t v1; // rax
  int v2; // edx
  int16_t v3; // bx
  char *v4; // eax
  int64_t v5; // rax
  char *v6; // eax
  int64_t v7; // rax
  char *v8; // eax
  int64_t v9; // rax
  char *v10; // eax
  int64_t v11; // rax
  int16_t i; // si
  int64_t v13; // rax
  char *v14; // eax
  int64_t v15; // rax
  int v16; // eax
  int16_t *v18; // [esp-8h] [ebp-119Ch]
  char *v19; // [esp-8h] [ebp-119Ch]
  char *v20; // [esp-8h] [ebp-119Ch]
  int v21; // [esp-4h] [ebp-1198h]
  int v22; // [esp-4h] [ebp-1198h]
  int v23; // [esp-4h] [ebp-1198h]
  int v24; // [esp-4h] [ebp-1198h]
  int v25; // [esp-4h] [ebp-1198h]
  int16_t *v26; // [esp-4h] [ebp-1198h]
  int16_t *v27; // [esp-4h] [ebp-1198h]
  _BYTE v28[4000]; // [esp+0h] [ebp-1194h] BYREF
  char v29[500]; // [esp+FA0h] [ebp-1F4h] BYREF

  SetColonyFont_BB04E(4u);
  GetPlayerName_784A0(*(char *)dword_19DEB4, v29);
  v18 = GetPlanetName_77B28((uint16_t)colonies_192B18[*(uint8_t *)(dword_19DEB4 + 1)].planet);
  v0 = (char *)GetEString_CDF5C(51);
  v1 = sprintf(v28, v0, v18, v29);
  v2 = v1 + (int)(intptr_t)v28;
  v3 = 1;
  if ( *(_WORD *)(dword_19DEB4 + 12) )
  {
    v21 = *(int16_t *)(dword_19DEB4 + 12);
    v4 = (char *)GetEString_CDF5C(29);
    v3 = 2;
    v5 = sprintf(v2, v4, v21);
    v2 += (int)v5;   /* wave 183: add edx, eax (edx = buffer) */
  }
  if ( *(_WORD *)(dword_19DEB4 + 8) )
  {
    v22 = *(int16_t *)(dword_19DEB4 + 8);
    v6 = (char *)GetEString_CDF5C(24);
    ++v3;
    v7 = sprintf(v2, v6, v22);
    v2 += (int)v7;   /* wave 183: add edx, eax (edx = buffer) */
  }
  if ( *(_WORD *)(dword_19DEB4 + 10) )
  {
    v23 = *(int16_t *)(dword_19DEB4 + 10);
    v8 = (char *)GetEString_CDF5C(17);
    ++v3;
    v9 = sprintf(v2, v8, v23);
    v2 += (int)v9;   /* wave 183: add edx, eax (edx = buffer) */
  }
  if ( *(_BYTE *)(dword_19DEB4 + 5) )
  {
    v24 = *(int16_t *)(dword_19DEB4 + 63);
    v10 = (char *)GetEString_CDF5C(27);
    ++v3;
    v11 = sprintf(v2, v10, v24);
    v2 += (int)v11;   /* wave 183: add edx, eax (edx = buffer) */
  }
  for ( i = 0; i < 49 && v3 < 15; ++i )
  {
    if ( *(_BYTE *)(i + dword_19DEB4 + 14) )
    {
      if ( language_199CAE == 4 )
      {
        v13 = sprintf(v2, "Edificio distrutto: %s", TECHNAME_AT(19 * i));
      }
      else
      {
        v25 = TECHNAME_AT(19 * i);
        v19 = (char *)GetEString_CDF5C(55);
        v13 = sprintf(v2, v19, (char *)(intptr_t)v25);
      }
      v2 += (int)v13;   /* wave 183: add edx, eax (edx = buffer) */
      ++v3;
    }
  }
  if ( v3 > 15 )
  {
    v14 = (char *)GetEString_CDF5C(378);
    v15 = sprintf(v2, v14);
    v2 += (int)v15;   /* wave 183: add edx, eax (edx = buffer) */
  }
  if ( *(_BYTE *)(dword_19DEB4 + 66) )
  {
    if ( language_199CAE == 4 )
    {
      v26 = GetPlanetName_77B28((uint16_t)colonies_192B18[*(uint8_t *)(dword_19DEB4 + 1)].planet);
      sprintf(v2, "Perdita di:%s", v26);
    }
    else
    {
      v27 = GetPlanetName_77B28((uint16_t)colonies_192B18[*(uint8_t *)(dword_19DEB4 + 1)].planet);
      v20 = (char *)GetEString_CDF5C(55);
      sprintf(v2, v20, v27);
    }
  }
  v16 = GetEString_CDF5C(498);
  return Hook150_1E23CA(v16, (int)v28);   /* 1.50 0B4B46 */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199CAE: using guessed type char language_199CAE;
// 19DEB4: using guessed type int dword_19DEB4;


//----- (000B4B51) --------------------------------------------------------
void DrawBombingResults_B4B51()
{
  char *v0; // eax
  char *v1; // eax
  char *v2; // eax
  char *v3; // eax
  int v4; // esi
  char *v5; // eax
  int64_t v6; // rax
  int16_t v7; // cx
  int v8; // edi
  char *v9; // eax
  int64_t v10; // rax
  int16_t *v11; // [esp-8h] [ebp+76h]
  int v12; // [esp-4h] [ebp+7Ah]
  int v13; // [esp-4h] [ebp+7Ah]
  int v14; // [esp-4h] [ebp+7Ah]
  int v15; // [esp-4h] [ebp+7Ah]
  int v16; // [esp-4h] [ebp+7Ah]
  int v17; // [esp-4h] [ebp+7Ah]
  _BYTE v18[500]; // [esp+0h] [ebp+7Eh] BYREF

  SetColonyFont_BB04E(4u);
  v12 = 3753 * *(char *)dword_19DEB4 + (uint8_t*)players_197F98 + 21;
  v11 = GetPlanetName_77B28((uint16_t)colonies_192B18[*(uint8_t *)(dword_19DEB4 + 1)].planet);
  v0 = (char *)GetEString_CDF5C(50);
  sprintf(v18, v0, v11, (char *)(intptr_t)v12);
  Print_1212B3(20, 40, (int)v18);
  v13 = *(int16_t *)(dword_19DEB4 + 12);
  v1 = (char *)GetEString_CDF5C(28);
  sprintf(v18, v1, v13);
  Print_1212B3(20, 60, (int)v18);
  v14 = *(int16_t *)(dword_19DEB4 + 8);
  v2 = (char *)GetEString_CDF5C(34);
  sprintf(v18, v2, v14);
  Print_1212B3(20, 80, (int)v18);
  v15 = *(int16_t *)(dword_19DEB4 + 10);
  v3 = (char *)GetEString_CDF5C(33);
  sprintf(v18, v3, v15);
  Print_1212B3(20, 100, (int)v18);
  v4 = 4;
  if ( *(_BYTE *)(dword_19DEB4 + 5) )
  {
    v16 = *(int16_t *)(dword_19DEB4 + 63);
    v5 = (char *)GetEString_CDF5C(26);
    v6 = sprintf(v18, v5, v16);
    v4 = 5;
    Print_1212B3(20, (int16_t)(120), (int)v18);
  }
  v7 = 0;
  v8 = 20 * v4 + 40;
  while ( 1 )
  {
    if ( *(_BYTE *)(v7 + dword_19DEB4 + 14) )
    {
      v17 = TECHNAME_AT(19 * v7);
      v9 = (char *)GetEString_CDF5C(54);
      ++v4;
      v10 = sprintf(v18, v9, (char *)(intptr_t)v17);
      v8 += 20;
      Print_1212B3(20, (int16_t)(v8 - 20), (int)v18);   /* B4CD7 movsx edx, di before add edi, 14h */
    }
    if ( ++v7 >= 49 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB44D9 je epilog funkce */
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19DEB4: using guessed type int dword_19DEB4;


//----- (000B4D02) --------------------------------------------------------
int16_t sub_B4D02(_BYTE *a1)
{
  int16_t result; // ax
  _BYTE v2[76]; // [esp+0h] [ebp-4Ch] BYREF

  dword_19DEB8 = (int)a1;
  MemCopy_12779E(v2, a1, 0x49u);
  dword_19DEB4 = (int)v2;
  ShowColonyBombed_B494B();
  SetCurrentColony_BB16A(*(uint8_t *)(dword_19DEB8 + 1));
  result = returnScreen_199A10;
  currentScreen_199A08 = returnScreen_199A10;
  return result;
}
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 19DEB4: using guessed type int dword_19DEB4;
// 19DEB8: using guessed type int dword_19DEB8;


//----- (000B4E64) --------------------------------------------------------
int sub_B4E64( int a1, int a2, int a3, int a4)
{
  int v4; // edi
  int v5; // esi
  int v6; // esi
  int result; // eax

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v4 = a2 - a1 - a4 / 3;
  if ( a3 <= 1 )
    v5 = 1;
  else
    v5 = a3;
  if ( (int16_t)v4 / v5 <= 1 )
  {
    result = 1;
  }
  else
  {
    if ( a3 <= 1 )
      v6 = 1;
    else
      v6 = a3;
    result = (int16_t)v4 / v6;
  }
  if ( (int16_t)result >= a4 )
    word_182AB9 = 0;
  else
    word_182AB9 = a4 - result;
  return result;
}
// 182AB9: using guessed type int16_t word_182AB9;


//----- (000B4EF6) --------------------------------------------------------
int sub_B4EF6( int a1,
        int a2, int a3, int a4, int a5, int a6, int a7,
        int a8,
        _WORD *a9,
        int16_t *a10,
        _WORD *a11)
{
  int v11; // esi
  int16_t n; // di
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // ebx
  int16_t v19; // ax
  _BYTE *v20; // eax
  int v21; // eax
  int v23; // [esp-8h] [ebp-58h]
  _WORD v25[10]; // [esp+10h] [ebp-40h] - 10 words (B4F08: movsd x5 from byte_B4D47)
  int v28; // [esp+24h] [ebp-2Ch]
  int v29; // [esp+28h] [ebp-28h]
  int v30; // [esp+2Ch] [ebp-24h]
  int v31; // [esp+30h] [ebp-20h]
  int v32; // [esp+34h] [ebp-1Ch]
  int i; // [esp+38h] [ebp-18h]
  int j; // [esp+3Ch] [ebp-14h]
  int m; // [esp+40h] [ebp-10h]
  int v36; // [esp+44h] [ebp-Ch]
  int v37; // [esp+48h] [ebp-8h]
  int k; // [esp+4Ch] [ebp-4h]

  a7 = (uint8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  a1 = (int16_t)a1;   /* eax spilled to var_44 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  memcpy(v25, (char *)&dword_B4D48 - 1, 20);
  v11 = 0;
  /* vlna 89: rekurzivni volani melo v portu jen ZASOBNIKOVE argumenty a chybely
     mu vsechny CTYRI registrove (a1=eax, a2=edx, a3=ebx, a4=ecx). Klicove je
     `mov ebx, 2` tesne pred `call sub_B4EF6` - bez nej se podminka `a3 != 2`
     nikdy neprestala plnit a rekurze pretekla zasobnik (zapis na 0x1030000,
     tedy strazni stranku). asm 0xB4F1E..0xB4F44:
       push arg_18/arg_14/arg_10/arg_C, movzx eax,[arg_8], push eax,
       movsx eax, word [arg_4] / push eax, movsx eax, word [arg_0] / push eax,
       movsx edx, dx / movsx ecx, cx / mov ebx, 2 / movsx eax, [var_44] */
  if ( (int16_t)a3 != 2 )
    sub_B4EF6(
      (int16_t)a1,
      (int16_t)a2,
      2,
      (int16_t)a4,
      (int16_t)a5,
      (int16_t)a6,
      (uint8_t)a7,
      a8,
      a9,
      a10,
      a11);
  if ( (int16_t)a2 == -1 )
  {
    v37 = 0;
    v36 = 3;
  }
  else
  {
    v37 = a2;
    v36 = a2 + 1;
  }
  if ( !a3 && !(_WORD)a2 && !(uint8_t)colonies_192B18[a1].maxFarms )
  {
    SetColonyFont_BB04E(3u);
    v23 = GetEString_CDF5C(387);
    /* vlna 122: asm loc_B4FF8 - eax=var_50(=ecx=a4), edx=arg_0+5, ebx=arg_4-var_50, ecx=1Ch */
    sub_10315D((int16_t)a4, (int16_t)(a5 + 5), (int16_t)(a6 - a4), 28, v23, 2);
  }
  for ( i = 0; (int16_t)i < 7; ++i )
  {
    for ( j = 0; (int16_t)j < 2; ++j )
    {
      for ( k = v37; (int16_t)k < (int16_t)v36; ++k )
      {
        for ( m = 0; (int16_t)m < 10; ++m )
        {
          for ( n = 0; ; ++n )
          {
            v31 = 361 * a1;
            if ( n >= *(uint8_t *)(v31 + (uint8_t*)colonies_192B18 + 10) )
              break;
            v28 = *(_DWORD *)(4 * n + v31 + (uint8_t*)colonies_192B18 + 12) & 0xF;
            v13 = *((int16_t *)v25 + (int16_t)m);
            v30 = 4 * n;
            if ( v13 == v28 && (uint16_t)GetColonistKind_BCACF(a1, n) == (_WORD)i )
            {
              v14 = v30 + v31 + (uint8_t*)colonies_192B18;
              v28 = *(_DWORD *)(v14 + 12) << 23 >> 30;
              v29 = (int16_t)k;
              if ( v28 == (int16_t)k
                && (*(_BYTE *)(v14 + 13) & 2) != 0
                && *(_DWORD *)(v14 + 12) << 21 >> 31 == (int16_t)j )
              {
                switch ( a3 )
                {
                  case 0:
                    SetColonyFont_BB04E(2u);
                    if ( n == word_182ABC && word_182AB7 == a1 && (uint16_t)sub_C5D97(30, 2) )
                    {
                      v32 = v11 * (uint16_t)(30 - word_182AB9);
                      sub_BA90B(v32 + a4, a5, a1, n);
                    }
                    else
                    {
                      v15 = GetColonistIcon_BB4A9(a1, n);
                      FlicDraw_12A478(a4 + v11 * (30 - word_182AB9), a5, v15);
                    }
                    ++v11;
                    continue;
                  case 1:
                    v16 = 2 * (int16_t)v11++;
                    *(_WORD *)(a8 + v16) = n;
                    continue;
                  case 2:
                    goto LABEL_39;
                  case 3:
                    if ( a4 + ((int16_t)v11 + 1) * (30 - word_182AB9) < *a10 && (_WORD)v11 != *a9 )
                      goto LABEL_39;
                    LOWORD(v11) = *(_WORD *)(a8 + 2 * (int16_t)v11);
                    if ( byte_182978 )
                      DebugPause_6497C();
                    return v11;
                  case 4:
                    if ( a4 + ((int16_t)v11 + 1) * (30 - word_182AB9) >= GetMouseX_123ABA() || (_WORD)v11 == *a9 )
                    {
                      LOWORD(v11) = *(_WORD *)(a8 + 2 * (int16_t)v11);
                      return v11;
                    }
LABEL_39:
                    ++v11;
                    break;
                  default:
                    continue;
                }
              }
            }
          }
        }
      }
    }
  }
  switch ( a3 )
  {
    case 0:
      if ( a7 )
      {
        if ( !(_WORD)a2 )
        {
          v17 = 361 * a1 + (uint8_t*)colonies_192B18;
          if ( *(_BYTE *)(v17 + 224) != 0xFF && (int16_t)v11 < *(uint8_t *)(v17 + 224) )
          {
            sub_C0B09();
            while ( (int16_t)v11 < (uint8_t)colonies_192B18[a1].maxFarms )
            {
              v18 = sub_C0B81();
              v19 = a4 + v11 * (30 - word_182AB9);
              LOWORD(v11) = v11 + 1;
              FlicDraw_12A478(v19, a5, v18);
            }
          }
        }
      }
      goto LABEL_54;
    case 1:
      *a9 = v11 - 1;
      v20 = (_BYTE *)GetEString_CDF5C(12);
      *a11 = sub_115478(a4, a5, a4, a6 + 8, a4, a6, a6 - a4 + 8, 30, (int)a10, v20, 0);
      goto LABEL_54;
    case 2:
      if ( a7 )
      {
        if ( !(_WORD)a2 )
        {
          v21 = (uint8_t*)colonies_192B18 + 361 * a1;
          if ( *(_BYTE *)(v21 + 224) != 0xFF )
            LOWORD(v11) = *(uint8_t *)(v21 + 224);
        }
      }
      sub_B4E64(a4, a6, v11, 30);
      return -1;
    case 3:
    case 4:
LABEL_54:
      sub_BC928();
      break;
    default:
      return -1;
  }
  return -1;
}
// B4D48: using guessed type int[4];
// 182978: using guessed type char byte_182978;
// 182AB7: using guessed type int16_t word_182AB7;
// 182AB9: using guessed type int16_t word_182AB9;
// 182ABC: using guessed type int16_t word_182ABC;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199CAE: using guessed type char language_199CAE;


//----- (000B53B6) --------------------------------------------------------
int sub_B53B6( int a1, int a2, int a3, int a4)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  return sub_B53CC(a1, a2, a3, a4, 0);
}


//----- (000B53C8) --------------------------------------------------------
/* PORT (vlna 129): thunk. asm: `push 1 / jmp loc_B53B8`, tedy stejne telo
   jako sub_B53B6, jen s priznakem 1. IDA z nej udelala JUMPOUT (v portu
   NO-OP) a funkce nedelala nic. */
int sub_B53C8( int a1, int a2, int a3, int a4)
{
  return sub_B53CC(a1, a2, a3, a4, 1);
}


//----- (000B53CC) --------------------------------------------------------
int sub_B53CC( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // si
  uint16_t v7; // cx
  int v8; // eax
  int result; // eax
  int16_t v10; // cx
  int16_t i; // di
  int v12; // eax
  int v13; // eax
  int16_t v14; // bx
  int16_t v15; // dx
  int v16; // [esp+0h] [ebp-20h]
  int16_t v18; // [esp+10h] [ebp-10h]
  int16_t v20; // [esp+18h] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v6 = a2;
  v16 = 361 * a1;
  v18 = *(char *)(v16 + (uint8_t*)colonies_192B18 + 7) / 2;
  v7 = abs16(v18);
  v20 = v7;
  if ( players_197F98[*(char *)(v16 + (uint8_t*)colonies_192B18)].traits[0] >= 6 )
    v20 = v7 - abs16(*(char *)(v16 + (uint8_t*)colonies_192B18 + 7) / 2);
  if ( !a5 )
  {
    v8 = sub_BBB8A(players_197F98[*(char *)(v16 + (uint8_t*)colonies_192B18)].traits[0]);   /* wave 182 */
    v6 = a2 + 30;
    FlicDraw_12A478(a2, a3 - 1, v8);
  }
  sub_B4E64(v6, a4, v20, 30);
  result = 3753 * (int8_t)colonies_192B18[a1].owner;
  if ( *(char *)((uint8_t*)players_197F98 + result + 2207) < 6 )
  {
    v10 = 0;
    for ( i = 0; ; ++i )
    {
      if ( abs16(v18) >= 0x14u )
        result = 20;
      else
        result = abs16(v18);
      if ( i >= result )
        return result;
      if ( v18 <= 0 )
      {
        if ( a5 )
        {
          v12 = 9;
          goto LABEL_10;
        }
        v13 = LoadColonyGraphic_BBA8E(6);
        v14 = v6 + v10 * (30 - word_182AB9);
        v15 = a3 + 2;
      }
      else
      {
        if ( a5 )
        {
          v12 = 8;
LABEL_10:
          v13 = LoadColonyGraphic_BBA8E(v12);
          v14 = v6 + v10 * (30 - word_182AB9);
          v15 = a3 + 1;
          goto LABEL_15;
        }
        v13 = LoadColonyGraphic_BBA8E(5);
        v14 = v6 + v10 * (30 - word_182AB9);
        v15 = a3 + 2;
      }
LABEL_15:
      FlicDraw_12A478(v14, v15, v13);
      ++v10;
    }
  }
  return result;
}
// 182AB9: using guessed type int16_t word_182AB9;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000B55A3) --------------------------------------------------------
void sub_B55A3( int a1, int a2, int a3, int a4, int a5, int a6)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  sub_B55CF(a1, a2, a3, a4, a5, a6, 0);
}


//----- (000B55C7) --------------------------------------------------------
/* PORT (vlna 129): thunk. asm: `push 1 / jmp loc_B55A9`, tedy stejne telo
   jako sub_B55A3, jen s priznakem 1. IDA z nej udelala JUMPOUT (v portu
   NO-OP) a videla jen dva zasobnikove argumenty; ctyri registrove
   (eax/edx/ebx/ecx) zahodila. */
void sub_B55C7( int a1, int a2, int a3, int a4, int a5, int a6)
{
  sub_B55CF(a1, a2, a3, a4, a5, a6, 1);
}


//----- (000B55CF) --------------------------------------------------------
void sub_B55CF( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v8; // esi
  int v9; // ebx
  int v10; // ebx
  int v11; // eax
  int16_t v12; // ax
  int v13; // eax
  int v14; // eax
  int v15 = 0; // edx
  int v16; // ecx
  int v17; // ebx
  int v18; // eax
  int v19; // eax
  int16_t v20; // ax
  int16_t v21; // cx
  int v22; // ebx
  int16_t v23; // ax
  int16_t v24; // cx
  int v25; // ebx
  int16_t v26; // ax
  int16_t v27; // cx
  int v28; // eax
  int v29; // ebx
  int16_t v30; // cx
  int v31; // eax
  int v32; // ebx
  int16_t v33; // cx
  int v34; // ebx
  int16_t v35; // ax
  int16_t v36; // cx
  int v37; // ebx
  int16_t v38; // ax
  int v39; // esi
  int16_t v40; // cx
  int v41; // eax
  int v42; // ebx
  int16_t v43; // cx
  int v44; // eax
  int v45; // ebx
  int16_t v46; // cx
  int v47; // ebx
  int16_t v48; // ax
  int16_t v49; // cx
  int v50; // ebx
  int16_t v51; // ax
  int16_t v52; // cx
  int v53; // ebx
  int16_t v54; // ax
  int16_t v55; // cx
  int v56; // ebx
  int16_t v57; // ax
  int16_t v58; // [esp+0h] [ebp-48h]
  int v59; // [esp+1Ch] [ebp-2Ch]
  int v60 = 0; // [esp+20h] [ebp-28h]
  int v61; // [esp+24h] [ebp-24h]
  int v62 = 0; // [esp+28h] [ebp-20h]
  int v63 = 0; // [esp+2Ch] [ebp-1Ch]
  int v64 = 0; // [esp+30h] [ebp-18h]
  int v66 = 0; // [esp+40h] [ebp-8h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a7 = (uint8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  v58 = a1;   /* wave 181: v58 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  /* PORT (vlna 129): asm 0xB55D5 - hned za `enter 44h,0` je `push eax`, cimz
     se prvni argument ulozi na [ebp-48h]. IDA z toho udelala samostatnou
     lokalku `v58`, kterou uz nikdy nikdo neinicializoval ("variable v58 is
     possibly undefined"), a pocty ikon ve strednim panelu COLONIES se pak
     cetly z nahodneho indexu kolonie. */
  v58 = (int16_t)a1;
  LOWORD(v60) = 0;
  LOWORD(v62) = 0;
  LOWORD(v66) = 0;
  LOWORD(v64) = 0;
  v8 = 0;
  if ( a2 != 1 )
  {
    v9 = 361 * a1;
    v62 = abs16(*(_WORD *)(v9 + (uint8_t*)colonies_192B18 + 2 * a2 + 243)) / 10;
    v60 = abs16(*(_WORD *)(v9 + (uint8_t*)colonies_192B18 + 2 * a2 + 243)) % 10;
  }
  if ( a2 )
  {
    if ( a2 != 1 )
      goto LABEL_8;
    LOWORD(v64) = (int16_t)colonies_192B18[v58].pollution / 10;
    v11 = (int16_t)colonies_192B18[v58].pollution;
  }
  else
  {
    v10 = 361 * v58;
    v64 = abs16(*(_WORD *)(v10 + (uint8_t*)colonies_192B18 + 245)) / 10;
    v11 = abs16(*(_WORD *)(v10 + (uint8_t*)colonies_192B18 + 245));
  }
  v66 = v11 % 10;
LABEL_8:
  v12 = *(uint8_t *)(361 * v58 + (uint8_t*)colonies_192B18 + a2 + 239)
      - (*(_WORD *)(361 * v58 + (uint8_t*)colonies_192B18 + 2 * a2 + 231)
       + *(_WORD *)(361 * v58 + (uint8_t*)colonies_192B18 + 2 * a2 + 243));
  if ( v12 <= 0 )
    v12 = 0;
  v59 = abs16(v12) / 10;
  v61 = abs16(v12) % 10;
  v13 = 361 * v58 + (uint8_t*)colonies_192B18;
  if ( *(char *)(v13 + 2 * a2 + 243) >= 0 && (*(_BYTE *)(v13 + 240) && a2 == 1 ? (v14 = 0) : (v14 = 1), v14) )
  {
    LOWORD(v63) = *(int16_t *)(361 * v58 + (uint8_t*)colonies_192B18 + 2 * a2 + 231) / 10;
    LOWORD(v15) = *(int16_t *)(361 * v58 + (uint8_t*)colonies_192B18 + 2 * a2 + 231) % 10;
  }
  else if ( a2 == 1 )
  {
    v18 = (int16_t)colonies_192B18[v58].netIndustry - colonies_192B18[v58].industryConsumption;
    if ( v18 <= 0 )
      v18 = 0;
    v63 = v18 / 10;
    v19 = (int16_t)colonies_192B18[v58].netIndustry - colonies_192B18[v58].industryConsumption;
    if ( v19 <= 0 )
      v19 = 0;
    v15 = v19 % 10;
  }
  else
  {
    v16 = 361 * v58;
    v17 = 2 * a2;
    v63 = (*(int16_t *)(v17 + v16 + (uint8_t*)colonies_192B18 + 231) - abs16(*(_WORD *)(v17 + v16 + (uint8_t*)colonies_192B18 + 243))) / 10;
    v15 = (*(int16_t *)(v17 + v16 + (uint8_t*)colonies_192B18 + 231) - abs16(*(_WORD *)(v17 + v16 + (uint8_t*)colonies_192B18 + 243))) % 10;
  }
  v20 = v61 + v66 + v15 + v60;
  if ( *(_WORD *)(361 * v58 + (uint8_t*)colonies_192B18 + 2 * a2 + 243) && a2 != 1 )
    ++v20;
  if ( (_WORD)v66 || (_WORD)v64 )
    ++v20;
  sub_B4E64(a3, a5, v64 + v63 + v62 + v59 + v20, a6);
  if ( word_182AB9 + 1 >= a6 )
  {
    word_182AB9 = a6 - 2;
    SetWindow_128AB6(a3, a4 - 20, a5, (int16_t)(a4 + 20));
    EnableClipping_12B634();
  }
  v21 = 0;
  while ( v21 < (int16_t)v63 )
  {
    ++v21;
    v22 = sub_BBC46(a2, 1, a7);
    v23 = v8++ * (a6 - word_182AB9) + a3;
    FlicDraw_12A478(v23, a4, v22);
  }
  v24 = 0;
  while ( v24 < (int16_t)v15 )
  {
    ++v24;
    v25 = sub_BBC46(a2, 0, a7);
    v26 = v8++ * (a6 - word_182AB9) + a3;
    FlicDraw_12A478(v26, a4, v25);
  }
  if ( (_WORD)v64 || (_WORD)v66 )
  {
    if ( a2 == 1 )
    {
      v27 = 0;
      while ( v27 < (int16_t)v64 )
      {
        v29 = sub_BBC6F(1, 1, a7);   /* vlna 129: asm 0xB5A8E */
        ++v27;
        v28 = v8++ * (a6 - word_182AB9) + a3;
        FlicDraw_12A478(v28, a4, v29);
      }
      v30 = 0;
      while ( v30 < (int16_t)v66 )
      {
        v32 = sub_BBC6F(1, 0, a7);   /* vlna 129: asm 0xB5AF5 */
        ++v30;
        v31 = v8++ * (a6 - word_182AB9) + a3;
        FlicDraw_12A478(v31, a4, v32);
      }
    }
    else if ( !a2 )
    {
      v33 = 0;
      while ( v33 < (int16_t)v64 )
      {
        ++v33;
        v34 = sub_BBC46(1, 1, a7);
        v35 = v8++ * (a6 - word_182AB9) + a3;
        FlicDraw_12A478(v35, a4, v34);
      }
      v36 = 0;
      while ( v36 < (int16_t)v66 )
      {
        ++v36;
        v37 = sub_BBC46(1, 0, a7);
        v38 = v8++ * (a6 - word_182AB9) + a3;
        FlicDraw_12A478(v38, a4, v37);
      }
    }
    ++v8;
  }
  v39 = v8 + 1;
  if ( *(int16_t *)(361 * v58 + (uint8_t*)colonies_192B18 + 2 * a2 + 243) < (g_orion150 ? 0 : 1) || a2 == 1 )   /* 1.50 B5C4B: jl */
  {
    v52 = 0;
    while ( v52 < (int16_t)v62 )
    {
      ++v52;
      v53 = sub_BBC46(a2, 1, a7);
      v54 = v39++ * (a6 - word_182AB9) + a3;
      FlicDraw_12A478(v54, a4, v53);
    }
    v55 = 0;
    while ( v55 < (int16_t)v60 )
    {
      ++v55;
      v56 = sub_BBC46(a2, 0, a7);
      v57 = v39++ * (a6 - word_182AB9) + a3;
      FlicDraw_12A478(v57, a4, v56);
    }
  }
  else
  {
    v40 = 0;
    while ( v40 < (int16_t)v62 )
    {
      v42 = sub_BBC6F(a2, 1, a7);   /* vlna 129: asm 0xB5C6A */
      ++v40;
      v41 = v39++ * (a6 - word_182AB9) + a3;
      FlicDraw_12A478(v41, a4, v42);
    }
    v43 = 0;
    while ( v43 < (int16_t)v60 )
    {
      v45 = sub_BBC6F(a2, 0, a7);   /* vlna 129: asm 0xB5CCF */
      ++v43;
      v44 = v39++ * (a6 - word_182AB9) + a3;
      FlicDraw_12A478(v44, a4, v45);
    }
    v46 = 0;
    while ( v46 < (int16_t)v59 )
    {
      ++v46;
      v47 = sub_BBC8B(a2, 1, a7);   /* vlna 129: asm 0xB5D37 */
      v48 = v39++ * (a6 - word_182AB9) + a3;
      FlicDraw_12A478(v48, a4, v47);
    }
    v49 = 0;
    while ( v49 < (int16_t)v61 )
    {
      ++v49;
      v50 = sub_BBC8B(a2, 0, a7);   /* vlna 129: asm 0xB5D9C */
      v51 = v39++ * (a6 - word_182AB9) + a3;
      FlicDraw_12A478(v51, a4, v50);
    }
  }
  DisableClipping_12B65C();
}
// 182AB9: using guessed type int16_t word_182AB9;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B5ED2) --------------------------------------------------------
void sub_B5ED2( int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax
  int v5; // esi
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // ebx
  int v11; // [esp+8h] [ebp-8h]
  int v12; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_10 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( a3 >= 1000 )
    v4 = a3;
  else
    v4 = 1000;
  if ( a4 > a3 )
    a4 = a3;
  v11 = 50 * a4 / v4;
  v12 = -50 * (a3 - a4) / v4 + 50;
  v5 = -10 * (v4 - a4) / v4 + 10 + (int16_t)(((a3 - a4) << 6) / v4 - (a3 << 6) / v4);
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  v6 = LoadColonyGraphic_BBA8E(35);
  FlicSetFrame_12B753(v6, (int16_t)v11);
  v7 = LoadColonyGraphic_BBA8E(35);
  FlicDraw_12A478(a1, a2, v7);
  v8 = LoadColonyGraphic_BBA8E(34);
  FlicSetFrame_12B753(v8, (int16_t)v12);
  v9 = LoadColonyGraphic_BBA8E(34);
  FlicDraw_12A478(a1, a2 + v5, v9);
  DisableClipping_12B65C();
}


//----- (000B5FBE) --------------------------------------------------------
uint8_t sub_B5FBE()
{
  int v0; // esi
  uint8_t result; // al
  int16_t i; // bx
  int16_t j; // dx

  memset(&unk_19E564, 0, 1421);
  v0 = 0;
  for ( result = 0; result < 4u; ++result )
  {
    for ( i = 0; i < 7; ++i )
    {
      for ( j = 0; j < 7; ++j )
      {
        if ( i == 6 && result || j == 6 && !result || result > 1u && (j == 6 || i == 6) )
        {
          *(int16_t *)((char *)word_19E574 + 203 * i + 29 * j + 2 * result) = -1;
          byte_19E57C[203 * i + 29 * j + result] = 0;
        }
        else
        {
          *(int16_t *)((char *)word_19E574 + 203 * i + 29 * j + 2 * result) = v0++;
          byte_19E57C[203 * i + 29 * j + result] = 0;
        }
      }
    }
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19E574: using guessed type int16_t word_19E574;


//----- (000B6099) --------------------------------------------------------
void sub_B6099()
{
  int v0; // edi
  int v1; // esi
  int v2; // ecx
  int v3; // edx
  int v4; // eax
  int v5; // edx
  int v6; // edx
  int v7; // edx
  int v8; // [esp+0h] [ebp-Ch] BYREF
  int v9; // [esp+4h] [ebp-8h] BYREF
  int v10; // [esp+8h] [ebp-4h] BYREF

  sub_B62D3();
  v0 = 0;
  while ( 1 )
  {
    v1 = 0;
    do
    {
      v2 = 203 * (int16_t)v0;
      if ( dword_182AFD[6 * (int16_t)v0 + (int16_t)v1] )
      {
        v3 = v2 + 29 * (int16_t)v1;
        if ( Random_1247A0(2u) == 1 )
          byte_19E57C[v3] = 1;
        else
          byte_19E57D[v3] = 1;
        if ( Random_1247A0(2u) != 1 )
          byte_19E57C[203 * (int16_t)v0 + 203 + 29 * (int16_t)v1] = 1;
        if ( Random_1247A0(2u) != 1 )
          byte_19E57D[203 * (int16_t)v0 + 29 + 29 * (int16_t)v1] = 1;
        v4 = 203 * (int16_t)v0;
        v5 = 29 * ((int16_t)v1 + 1);
        byte_19E57E[v5 + v4] = 0;
        byte_19E57F[v5 + v4] = 0;
      }
      else
      {
        v6 = v2 + 29 * ((int16_t)v1 + 1);
        if ( byte_19E57E[v6] && byte_19E57F[v6] )
        {
          if ( Random_1247A0(2u) == 1 )
            byte_19E57F[v6] = 0;
          else
            byte_19E57E[v6] = 0;
        }
        if ( (uint16_t)sub_B67E4(v0, v1) == 4 )
        {
          v7 = 29 * (int16_t)v1 + 203 * (int16_t)v0;
          if ( byte_19E57E[v7] == 1 || byte_19E57F[v7] == 1 )
          {
            v10 = 0;
            v9 = v0;
            v8 = v1;
            if ( (uint16_t)sub_B6860(&v9, &v8, &v10, 4) )
              byte_19E57C[203 * (int16_t)v9 + 29 * (int16_t)v8 + (int16_t)v10] = 0;
          }
        }
      }
      ++v1;
    }
    while ( (int16_t)v1 < 6 );
    if ( (int16_t)++v0 >= 6 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB6092 je epilog funkce */
  }
}
// 182AFD: using guessed type int dword_182AFD[];


//----- (000B6227) --------------------------------------------------------
int16_t sub_B6227( int a1, _WORD *a2, _WORD *a3)
{
  int16_t result; // ax
  _BYTE v4[100]; // [esp+0h] [ebp-64h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  qmemcpy(v4, &byte_B4D5B, 0x62u);
  *a2 = (uint8_t)v4[2 * a1];
  result = (uint8_t)v4[2 * a1 + 1];
  *a3 = result;
  return result;
}
// B4D5B: using guessed type char byte_B4D5B;


//----- (000B6255) --------------------------------------------------------
void DrawColonyRoads_B6255()
{
  int16_t v0; // si
  uint8_t i; // cl
  int v2; // edi
  int v3; // edx
  int v4; // eax
  int v5; // [esp+0h] [ebp-Ch]
  int16_t v6; // [esp+4h] [ebp-8h] BYREF
  int16_t v7; // [esp+8h] [ebp-4h] BYREF

  v0 = 0;
  v5 = 16777731;
  while ( 1 )
  {
    sub_B6227(v0, &v7, &v6);
    for ( i = 0; i < 4u; ++i )
    {
      v2 = 29 * v6 + 203 * v7;
      v3 = *((uint8_t *)&v5 + i);
      if ( byte_19E57C[v3 + v2] )
      {
        v4 = LbxCacheLoad_127C27((int)aColroadsLbx, *(int16_t *)((char *)&word_19E574[v3] + v2), lbxCachePool_193174);
        FlicDraw_12A478(0, 0, v4);
      }
    }
    if ( ++v0 >= 49 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB6092 je epilog funkce */
  }
}
// 193174: using guessed type int lbxCachePool_193174;
// 19E574: using guessed type int16_t word_19E574[4];


//----- (000B62D3) --------------------------------------------------------
void sub_B62D3()
{
  int16_t v0; // si
  int v1; // [esp+4h] [ebp-Ch] BYREF
  int v2; // [esp+8h] [ebp-8h] BYREF
  int v3; // [esp+Ch] [ebp-4h]

  v3 = -1;
  v0 = 36;
  while ( 1 )
  {
    sub_BEBAE(--v0, &v2, &v1);
    if ( dword_182AFD[6 * (int16_t)v2 + (int16_t)v1] )
    {
      if ( (int16_t)v3 == -1 )
        v3 = v2;
      else
        sub_B634B((int)&unk_19E538, (int)&unk_19E562);
    }
    if ( v0 <= 0 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB6092 je epilog funkce */
  }
}
// 182AFD: using guessed type int dword_182AFD[];


//----- (000B634B) --------------------------------------------------------
void sub_B634B(int a1, int a2)
{
  ;
}


//----- (000B6352) --------------------------------------------------------
int sub_B6352( int a1, int a2, int a3, int a4, int a5, int16_t *a6, int a7)
{
  a3 = (int16_t)a3;   /* ebx spilled to var_48 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_4C (word ptr): read as a word */
  /* B4DC1: step (dx, dy); B4DD1: wall cell (dx, dy, side) */
  static const signed char kStep[16] = { 1, 1, -1, -1, -1, 1, 1, -1, 0, 1, 1, 0, 0, -1, -1, 0 };
  static const signed char kWall[24] = { 0, 0, 2, -1, -1, 2, -1, 0, 3, 0, -1, 3,
                                         0, 0, 0, 0, 0, 1, 0, -1, 0, -1, 0, 1 };
  int16_t i; // si
  int16_t v9; // bx
  int16_t v10; // dx
  int16_t v24; // [ebp-14h]
  int16_t v25; // [ebp-10h]
  int16_t v26; // [ebp-Ch]
  char v27; // [ebp-8h]
  char v28; // [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;
  byte_19E580[203 * a1 + 29 * a2] = 1;
  v27 = 0;
  if ( *a6 == 13 )
    return 0;   /* wave 184: B639B xor al, al */
  for ( i = 0; i < 8; ++i )
  {
    v9 = a1 + kStep[2 * i];
    v10 = a2 + kStep[2 * i + 1];
    v25 = a1 + kWall[3 * i];
    v24 = a2 + kWall[3 * i + 1];
    v26 = kWall[3 * i + 2];
    if ( v9 > 7 || v10 > 7 || v9 < 0 || v10 < 0 )
      continue;
    if ( (v26 == 2 || v26 == 3) && *(int *)((char *)dword_182AFD + 24 * v25 + 4 * v24) )
      continue;
    if ( v26 == 3 && byte_19E57E[203 * v25 + 29 * v24] )
      continue;
    if ( v26 == 2 && byte_19E57F[203 * v25 + 29 * v24] )
      continue;
    if ( byte_19E580[203 * v9 + 29 * v10] )
      continue;
    if ( (int16_t)a7 > *a6 )
      continue;
    v28 = byte_19E57C[203 * v25 + 29 * v24 + v26] == 0;
    if ( v9 == (int16_t)a3 && v10 == (int16_t)a4 )
    {
      if ( (int16_t)a7 > *a6 )
        continue;
      *a6 = 0;   /* B655E: the original resets the count before the append */
      if ( v28 )
      {
        *(_BYTE *)(a5 + 3 * *a6) = (_BYTE)v25;
        *(_BYTE *)(a5 + 3 * *a6 + 1) = (_BYTE)v24;
        *(_BYTE *)(a5 + 3 * (*a6)++ + 2) = (_BYTE)v26;
      }
      return 1;   /* wave 184: B659F mov al, 1 */
    }
    if ( (uint8_t)sub_B6352(v9, v10, (int16_t)a3, (int16_t)a4, a5, a6, (int16_t)((uint8_t)v28 + a7)) )   /* B64FF */
    {
      if ( v28 )
      {
        *(_BYTE *)(a5 + 3 * *a6) = (_BYTE)v25;
        *(_BYTE *)(a5 + 3 * *a6 + 1) = (_BYTE)v24;
        *(_BYTE *)(a5 + 3 * (*a6)++ + 2) = (_BYTE)v26;
      }
      v27 = 1;
    }
  }
  if ( v27 )
    byte_19E580[203 * a1 + 29 * a2] = 0;
  return v27;   /* wave 184: B65D0 mov al, [var_8] */
}
// 182AFD: using guessed type int dword_182AFD[];
// B4DC4: using guessed type int dword_B4DC4[9];
// 182AFD: using guessed type int dword_182AFD[];


//----- (000B65D8) --------------------------------------------------------
int GetColonyVegetationPicture_B65D8( int a1, int a2)
{
  return LbxCacheLoad_127C27((int)aColveggiLbx, (int16_t)(8 * a2 + a1), lbxCachePool_193174);
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000B6647) --------------------------------------------------------
int sub_B6647( int a1, int a2, int a3)
{
  int16_t v4; // si
  int v5; // ecx
  int v6; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v4 = Random_1247A0(8u);
  v5 = sub_B66D0(a1);
  v6 = (int16_t)(v4 - 1) - (a3 + a2) / 2;
  if ( v6 <= 0 )
    v6 = 0;
  return v6 + 8 * v5;
}


//----- (000B66D0) --------------------------------------------------------
int sub_B66D0( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  switch ( planets_1930D4[colonies_192B18[a1].planet].climate )
  {
    case 0:
      if ( Random_1247A0(2u) == 1 )
        return 5;
      else
        return 9;
    case 1:
      if ( Random_1247A0(2u) != 1 )
        goto LABEL_19;
      goto LABEL_15;
    case 2:
      if ( Random_1247A0(2u) != 1 )
        goto LABEL_19;
LABEL_15:
      result = 6;
      break;
    case 3:
      return 8;
    case 5:
      switch ( Random_1247A0(4u) )
      {
        case 1u:
          result = 7;
          break;
        case 2u:
          return 9;
        case 3u:
          result = 11;
          break;
        default:
          goto LABEL_19;
      }
      return result;
    case 6:
      return 10;
    case 7:
      return 1;
    case 8:
    case 9:
      switch ( Random_1247A0(4u) )
      {
        case 1u:
          result = 12;
          break;
        case 2u:
          result = 3;
          break;
        case 3u:
          result = 0;
          break;
        case 4u:
          result = 2;
          break;
        default:
          goto LABEL_19;
      }
      return result;
    default:
LABEL_19:
      result = 4;
      break;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000B67E4) --------------------------------------------------------
int sub_B67E4( int a1, int a2)
{
  int v2; // edx
  int16_t v3; // bx
  int v4; // eax
  int16_t v5; // cx
  uint8_t v9[12] = { 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1 };   /* wave 182: byte_B4DE9 (0xB67F1) */
  int v11; // [esp+14h] [ebp-4h]

  v2 = 0;
  v3 = 0;
  do
  {
    v4 = 3 * v3;
    v5 = a2 + v9[v4 + 1];
    v11 = 203 * (int16_t)(v9[v4] + a1);
    if ( byte_19E57C[29 * v5 + v11 + v9[v4 + 2]] )
      ++v2;
    ++v3;
  }
  while ( v3 < 4 );
  return v2;
}


//----- (000B6860) --------------------------------------------------------
int sub_B6860(_WORD *a1, _WORD *a2, _WORD *a3, int a4)
{
  int v4; // edi
  char *v5; // esi
  int v6; // ecx
  int v7; // eax
  int v8 = 0; // esi
  int v9; // edi
  _WORD *v12; // [esp+4h] [ebp-34h]
  uint8_t v13[12] = { 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1 };   /* wave 182: byte_B4DF5 (0xB686B) */
  int v15; // [esp+14h] [ebp-24h] BYREF
  int v16; // [esp+18h] [ebp-20h]
  char *v17; // [esp+1Ch] [ebp-1Ch]
  char *v18; // [esp+20h] [ebp-18h]
  _WORD *v19; // [esp+24h] [ebp-14h]
  char *v20; // [esp+28h] [ebp-10h]
  int v21; // [esp+2Ch] [ebp-Ch]
  _WORD *v22; // [esp+30h] [ebp-8h]
  char *v23; // [esp+34h] [ebp-4h]

  v12 = a1;
  v5 = (char *)&unk_B4E01;
  v4 = (int)&v15;
  LOWORD(a1) = *a1;
  v20 = (char *)a1;
  LOWORD(a1) = *a2;
  v6 = 0;
  v23 = (char *)a1;
  LOWORD(a1) = *a3;
  v21 = 0;
  v19 = a1;
  while ( (int16_t)v21 < a4 )
  {
    v7 = 3 * (int16_t)v21;
    LOWORD(v5) = v13[v7];
    v17 = v5;
    HIWORD(v8) = HIWORD(v12);
    LOWORD(v8) = *v12;
    v5 = &v17[v8];
    LOWORD(v4) = v13[v7 + 2];
    v18 = v5;
    v22 = (_WORD *)v4;
    v9 = 203 * (int16_t)v5;
    LOWORD(v5) = *a2 + v13[v7 + 1];
    v15 = v9;
    v16 = 29 * (int16_t)v5;
    v4 = v16 + v9;
    if ( (uint8_t)byte_19E57C[v4 + v13[v7 + 2]] == *a3 && Random_1247A0((int16_t)++v6) == 1 )
    {
      v20 = v18;
      v23 = v5;
      v19 = v22;
    }
    ++v21;
  }
  *v12 = (_WORD)v20;
  *a2 = (_WORD)v23;
  *a3 = (_WORD)v19;
  return v6;
}


//----- (000B6932) --------------------------------------------------------
int sub_B6932()
{
  int16_t i; // bx
  int result; // eax
  int v2; // edx
  int v3; // ecx

  for ( i = 0; i < 6; ++i )
  {
    result = 0;
    do
    {
      v2 = 0;
      do
      {
        v3 = 3 * (int16_t)v2++;
        word_19E048[72 * i + 12 * (int16_t)result + v3] = 0;
      }
      while ( (int16_t)v2 < 2 );
      ++result;
    }
    while ( (int16_t)result < 6 );
  }
  return result;
}
// 19E048: using guessed type int16_t word_19E048[632];


//----- (000B6977) --------------------------------------------------------
void sub_B6977()
{
  int16_t v0; // ax
  int16_t v1; // cx
  int16_t v2; // ax
  int16_t v3; // dx
  int v4; // eax
  int v6; // ecx
  int v7; // esi
  _BOOL2 v8; // ax
  int16_t v9; // ax
  int16_t v10; // ax
  int v11; // ebx
  int16_t *v12; // ecx
  int16_t v13; // dx
  int16_t j; // [esp+Ch] [ebp-Ch]
  int16_t v15; // [esp+10h] [ebp-8h]
  int16_t i; // [esp+14h] [ebp-4h]

  v0 = GetStarPlanet_79C54(word_199830, word_199832);
  v15 = 0;
  sub_BA96D((uint16_t)planets_1930D4[v0].colony);
  sub_B6932();
  while ( 1 )
  {
    for ( i = 0; i < 6; ++i )
    {
      if ( !dword_182AFD[6 * v15 + i] )
      {
        v1 = sub_B67E4(v15, i);
        v2 = GetStarPlanet_79C54(word_199830, word_199832);
        v3 = sub_BA96D((uint16_t)planets_1930D4[v2].colony);
        if ( (int)(Random_1247A0(7u) - 2) < v1 || !v1 && Random_1247A0(v3 + 2) )
        {
          v4 = 29 * i + 203 * v15;
          if ( !byte_19E57E[v4] && !byte_19E57F[v4] )
          {
            for ( j = 0; j < 2; ++j )
            {
              v6 = 24 * i + 144 * v15;
              v7 = v6 + 6 * j;
              v8 = Random_1247A0(3u) == 1;
              *(int16_t *)((char *)word_19E048 + v7) = v8;
              if ( v8 )
              {
                v9 = GetStarPlanet_79C54(word_199830, word_199832);
                v10 = sub_B6647((uint16_t)planets_1930D4[v9].colony, v15, i);
                v11 = lbxCachePool_193174;
                *(int16_t *)((char *)&word_19E040[j] + v6) = v10;
                v12 = (int16_t *)LbxCacheLoad_127C27((int)aColveggiLbx, v10, v11);
                v13 = sub_BC866(v15, i, 0);
                *(int16_t *)((char *)word_19E044 + v7) = Random_1247A0(*v12) + v13 - *v12 / 2;
                LOWORD(v11) = sub_BC866(v15, i, 1);
                *(int16_t *)((char *)word_19E046 + v7) = Random_1247A0(v12[1])
                                                       + v11
                                                       - ((int)(v12[1]
                                                              - (__CFSHL__((uint64_t)v12[1] >> 32, 2)
                                                               + 4 * ((uint64_t)v12[1] >> 32))) >> 2);
              }
            }
          }
        }
      }
    }
    if ( ++v15 >= 6 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB6092 je epilog funkce */
  }
}
// 182AFD: using guessed type int dword_182AFD[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 19E040: using guessed type int16_t word_19E040[];
// 19E044: using guessed type int16_t word_19E044[];
// 19E046: using guessed type int16_t word_19E046[];
// 19E048: using guessed type int16_t word_19E048[632];


//----- (000B6B95) --------------------------------------------------------
void sub_B6B95( int a1, int a2, unsigned int a3)
{
  int16_t j; // di
  int v4; // ecx
  int16_t *v5; // ebx
  int16_t i; // [esp+10h] [ebp-8h]

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  for ( i = a3; i >= 0; --i )
  {
    for ( j = 0; j < 2; ++j )
    {
      if ( word_19E048[72 * a1 + 12 * a2 + 3 * j] )
      {
        SetWindow_128AB6(0, 0, 639, 479);
        EnableClipping_12B634();
        if ( a3 && a3 == i )
        {
          v5 = (int16_t *)(intptr_t)LbxCacheLoad_127C27((int)aColveggiLbx, word_19E040[72 * a1 + 12 * a2 + j], lbxCachePool_193174);
          DrawPictureBottomCenter_C5D55(word_19E044[72 * a1 + 12 * a2 + 3 * j], word_19E046[72 * a1 + 12 * a2 + 3 * j], v5);   /* wave 182: 0xB6C38 */
        }
        else
        {
          v4 = 144 * a1 + 24 * a2;
          v5 = (int16_t *)LbxCacheLoad_127C27((int)aColveggiLbx, *(int16_t *)((char *)&word_19E040[j] + v4), lbxCachePool_193174);
          sub_C5D75(*(int16_t *)((char *)&word_19E044[3 * j] + v4), *(int16_t *)((char *)&word_19E046[3 * j] + v4), v5);
        }
        DisableClipping_12B65C();
      }
    }
  }
}
// 193174: using guessed type int lbxCachePool_193174;
// 19E040: using guessed type int16_t word_19E040[];
// 19E044: using guessed type int16_t word_19E044[];
// 19E046: using guessed type int16_t word_19E046[];
// 19E048: using guessed type int16_t word_19E048[632];


//----- (000B6D05) --------------------------------------------------------
unsigned int sub_B6D05()
{
  _BYTE *v0; // eax
  _BYTE *v1; // eax
  unsigned int result; // eax

  v0 = (_BYTE *)GetEString_CDF5C(12);
  word_19F380 = AddHiddenField_11438B(0, 0, 639, 479, v0, 0);
  v1 = (_BYTE *)GetEString_CDF5C(135);
  result = AddHotKey_114C72(v1, 0);
  word_19F382 = result;
  return result;
}
// 19F380: using guessed type int16_t word_19F380;
// 19F382: using guessed type int16_t word_19F382;


//----- (000B6D47) --------------------------------------------------------
void sub_B6D47()
{
  ClearFields_11C2F0();
  sub_B6D05();   /* wave 184: B6D4F jmp B6D08 */
}


//----- (000B6D51) --------------------------------------------------------
_DWORD *sub_B6D51()
{
  _DWORD *v0; // eax
  int v1; // edx
  _DWORD *result; // eax

  dword_19F364 = (int)LbxReloadNext_126B42((int)aColonyLbx, 7, mainPool_192ED4);
  dword_19EB14 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 0, mainPool_192ED4);
  dword_19EB08 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 1, mainPool_192ED4);
  dword_19EB10 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 2, mainPool_192ED4);
  dword_19EB18 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 3, mainPool_192ED4);
  dword_19EB0C = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 4, mainPool_192ED4);
  sub_B8EFB(dword_19EB14, *(_WORD *)dword_19F378);
  sub_B8EFB(dword_19EB08, *(_WORD *)dword_19F378);
  sub_B8EFB(dword_19EB10, *(_WORD *)dword_19F378);
  sub_B8EFB(dword_19EB18, *(_WORD *)dword_19F378);
  sub_B8EFB(dword_19EB0C, *(_WORD *)dword_19F378);
  dword_19EB28 = dword_19EB14;
  dword_19EB1C = dword_19EB08;
  dword_19EB24 = dword_19EB10;
  dword_19EB2C = dword_19EB18;
  dword_19EB20 = dword_19EB0C;
  dword_19EB3C = dword_19EB14;
  dword_19EB30 = dword_19EB08;
  dword_19EB38 = dword_19EB10;
  dword_19EB40 = dword_19EB18;
  dword_19EB34 = dword_19EB0C;
  dword_19EB64 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 5, mainPool_192ED4);
  dword_19EB58 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 6, mainPool_192ED4);
  dword_19EB60 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 7, mainPool_192ED4);
  dword_19EB68 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 8, mainPool_192ED4);
  dword_19EB5C = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 9, mainPool_192ED4);
  sub_B8EFB(dword_19EB64, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB58, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB60, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB68, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB5C, *(_WORD *)dword_19F37C);
  dword_19EB78 = dword_19EB64;
  dword_19EB6C = dword_19EB58;
  dword_19EB74 = dword_19EB60;
  dword_19EB7C = dword_19EB68;
  dword_19EB70 = dword_19EB5C;
  dword_19EB8C = dword_19EB64;
  dword_19EB80 = dword_19EB58;
  dword_19EB88 = dword_19EB60;
  dword_19EB90 = dword_19EB68;
  dword_19EB84 = dword_19EB5C;
  if ( players_197F98[*(int16_t *)dword_19F37C].techs[24] == 3 )
  {
    dword_19EB50 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 15, mainPool_192ED4);
    dword_19EB44 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 16, mainPool_192ED4);
    dword_19EB4C = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 17, mainPool_192ED4);
    v0 = LbxReloadNext_126B42((int)aColgcbtLbx, 18, mainPool_192ED4);
    v1 = 19;
  }
  else
  {
    dword_19EB50 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 10, mainPool_192ED4);
    dword_19EB44 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 11, mainPool_192ED4);
    dword_19EB4C = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 12, mainPool_192ED4);
    v0 = LbxReloadNext_126B42((int)aColgcbtLbx, 13, mainPool_192ED4);
    v1 = 14;
  }
  dword_19EB54 = (int)v0;
  dword_19EB48 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, v1, mainPool_192ED4);
  sub_B8EFB(dword_19EB50, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB44, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB4C, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB54, *(_WORD *)dword_19F37C);
  sub_B8EFB(dword_19EB48, *(_WORD *)dword_19F37C);
  dword_19F368 = (int)LbxReloadNext_126B42((int)aColgcbtLbx, 20, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aColgcbtLbx, 21, mainPool_192ED4);
  dword_19F36C = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19EB08: using guessed type int dword_19EB08;
// 19EB0C: using guessed type int dword_19EB0C;
// 19EB10: using guessed type int dword_19EB10;
// 19EB14: using guessed type int dword_19EB14;
// 19EB18: using guessed type int dword_19EB18;
// 19EB1C: using guessed type int dword_19EB1C;
// 19EB20: using guessed type int dword_19EB20;
// 19EB24: using guessed type int dword_19EB24;
// 19EB28: using guessed type int dword_19EB28;
// 19EB2C: using guessed type int dword_19EB2C;
// 19EB30: using guessed type int dword_19EB30;
// 19EB34: using guessed type int dword_19EB34;
// 19EB38: using guessed type int dword_19EB38;
// 19EB3C: using guessed type int dword_19EB3C;
// 19EB40: using guessed type int dword_19EB40;
// 19EB44: using guessed type int dword_19EB44;
// 19EB48: using guessed type int dword_19EB48;
// 19EB4C: using guessed type int dword_19EB4C;
// 19EB50: using guessed type int dword_19EB50;
// 19EB54: using guessed type int dword_19EB54;
// 19EB58: using guessed type int dword_19EB58;
// 19EB5C: using guessed type int dword_19EB5C;
// 19EB60: using guessed type int dword_19EB60;
// 19EB64: using guessed type int dword_19EB64;
// 19EB68: using guessed type int dword_19EB68;
// 19EB6C: using guessed type int dword_19EB6C;
// 19EB70: using guessed type int dword_19EB70;
// 19EB74: using guessed type int dword_19EB74;
// 19EB78: using guessed type int dword_19EB78;
// 19EB7C: using guessed type int dword_19EB7C;
// 19EB80: using guessed type int dword_19EB80;
// 19EB84: using guessed type int dword_19EB84;
// 19EB88: using guessed type int dword_19EB88;
// 19EB8C: using guessed type int dword_19EB8C;
// 19EB90: using guessed type int dword_19EB90;
// 19F364: using guessed type int dword_19F364;
// 19F368: using guessed type int dword_19F368;
// 19F36C: using guessed type int dword_19F36C;
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B7185) --------------------------------------------------------
unsigned int sub_B7185( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return sub_C6CAE(a1, a2, dword_19F364, 1, 1);
}
// 19F364: using guessed type int dword_19F364;


//----- (000B71A0) --------------------------------------------------------
unsigned int sub_B71A0(int a1, int a2)
{
  return sub_C6CAE((int16_t)(a1 + 15), (int16_t)(a2 + 15), dword_19F364, 1, 1);   /* wave 184: B71B7 jmp B7194 */
}


//----- (000B71B9) --------------------------------------------------------
int sub_B71B9()
{
  char v0; // bl
  int16_t i; // ax
  int16_t v2; // ax
  char *v3; // eax
  int16_t *v5; // [esp-8h] [ebp-1FCh]
  int v6; // [esp-4h] [ebp-1F8h]
  _BYTE v7[500]; // [esp+0h] [ebp-1F4h] BYREF

  v0 = 1;
  for ( i = 0; i < 4; ++i )
  {
    if ( *(int16_t *)(dword_19F378 + 2 * i + 10) > 0 )
      v0 = 0;
  }
  SetColonyFont_BB04E(4u);
  v6 = 3753 * *(int16_t *)dword_19F378 + (uint8_t*)players_197F98 + 21;
  v5 = GetPlanetName_77B28((uint16_t)colonies_192B18[curColony_19F7A8].planet);
  if ( v0 )
    v2 = 61;
  else
    v2 = 62;
  v3 = (char *)GetEString_CDF5C(v2);
  sprintf(v7, v3, v5, v6);
  return PrintCentered_1210FD(319, 10, (int)v7);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F378: using guessed type int dword_19F378;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B7289) --------------------------------------------------------
char DrawColonyAttacked_B7289()
{
  int v0; // esi
  int v1; // eax
  int v2; // eax
  char *v3; // eax
  int16_t v4; // ax
  int16_t *v6; // [esp-8h] [ebp-1FCh]
  int v7; // [esp-4h] [ebp-1F8h]
  _BYTE v8[500]; // [esp+0h] [ebp-1F4h] BYREF

  v0 = GetRandomSeed_12484C();
  SetPageOff_124D41();
  if ( redrawBackground_182ACA )
  {
    Fill_128C32(0, 0, 639, 479, 0);
    v1 = LoadColonyGraphic_BBA8E(1);
    FlicDraw_12A478(0, 0, v1);
    v2 = LoadColonyGraphic_BBA8E(0);
    FlicDraw_12A478(0, 0, v2);
  }
  SetColonyFont_BB04E(1u);
  DrawAttackSummary_B8BC7();
  DrawDefenseSummary_B8C8B();
  SetColonyFont_BB04E(1u);
  sub_BEBDC();
  if ( redrawBackground_182ACA )
  {
    CopyOffToBack_124DEC();
    sub_124C08();
    redrawBackground_182ACA = 0;
  }
  SetColonyFont_BB04E(3u);
  if ( *(_BYTE *)(dword_19F378 + 22) < 4u && *(_BYTE *)(dword_19F37C + 22) < 4u )
  {
    v7 = (uint8_t*)players_197F98 + 3753 * *(int16_t *)dword_19F378 + 21;
    v6 = GetPlanetName_77B28((uint16_t)colonies_192B18[curColony_19F7A8].planet);
    v3 = (char *)GetEString_CDF5C(47);
    sprintf(v8, v3, v6, (char *)(intptr_t)v7);
    PrintCentered_1210FD(319, 10, (int)v8);
  }
  else
  {
    sub_B71B9();
    if ( !byte_1828D0 )
    {
      byte_1828D0 = 1;
      redrawBackground_182ACA = 1;
    }
  }
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  sub_B7ACC();
  sub_C6CF7();
  DisableClipping_12B65C();
  SetRandomSeed_124820(v0);
  do
  {
    LOBYTE(v4) = dword_19F378;
    ++word_1828CC;
    if ( *(_BYTE *)(dword_19F378 + 22) < 4u
      && (LOBYTE(v4) = dword_19F37C, *(_BYTE *)(dword_19F37C + 22) < 4u)
      && word_19F388 )
    {
      v4 = word_1828CC / 6;
      if ( !(word_1828CC % 6) || word_19F384 )
        LOBYTE(v4) = sub_EC4FE((uint8_t *)dword_19F378, (uint8_t *)dword_19F37C);
      if ( !word_19F384 )
        LOBYTE(v4) = ReleaseTime_12C2C6(1);
    }
    else if ( !word_19F388 )
    {
      word_19F388 = 1;
    }
    if ( !word_19F384 )
      break;
    LOBYTE(v4) = dword_19F378;
    if ( *(_BYTE *)(dword_19F378 + 22) >= 4u )
      break;
    LOBYTE(v4) = dword_19F37C;
  }
  while ( *(_BYTE *)(dword_19F37C + 22) < 4u );
  return v4;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1828CC: using guessed type int16_t word_1828CC;
// 1828D0: using guessed type char byte_1828D0;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;
// 19F384: using guessed type int16_t word_19F384;
// 19F388: using guessed type int16_t word_19F388;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000B7491) --------------------------------------------------------
int16_t ShowColonyAttacked_B7491(int a1, int a2, int a3, int a4)
{
  int v6; // eax
  int v7; // eax
  int v8 = 0; // eax
  int v9; // eax
  int16_t v10; // dx
  int16_t result; // ax
  int v12; // [esp+4h] [ebp-8h] BYREF
  int v13; // [esp+8h] [ebp-4h]

  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  byte_199F39 = 1;
  byte_1828D0 = 0;
  word_19F388 = 0;
  word_19F384 = 0;
  byte_1828CF = 3;
  byte_1828CE = 3;
  dword_19F378 = a1;
  dword_19F37C = a2;
  v6 = SetColonyShadowFont_BAEFE();
  sub_BB954(v6, a2);
  sub_B6D51();
  byte_182ACE = 1;
  SetCurrentColony_BB16A(a4);
  byte_182AC9 = 1;
  byte_182AC8 = 0;
  dword_19F82C = curColonyStar_19F7B8;
  nullsub_7(curColonyStar_19F7B8, 0);
  sub_C6CA4();
  v13 = 0;
  memset(word_19EB94, 0, 2000);
  sub_B77A6();
  sub_B7825();
  if ( byte_182AC9 )
    sub_BC30B((int16_t)curColony_19F7A8, 1);
  SetMouseList_123E6C((int)unk_1828C0, 1);
  FadeOut_C5BB9();
  LoadColonyPalette_BF55A();
  SetPaletteDarkness_132C80(100);
  ClearPaletteChanged_131922(0, 255);
  ApplyPaletteChanges_131F7B();
  sub_BAE88();
  ClearFields_11C2F0();
  sub_B6D05();
  redrawBackground_182ACA = 1;
  GetAutoFunction_107AF(&v12);
  AssignAutoFunction_1191CA((int)DrawColonyAttacked_B7289, 1);
  sub_CDAED((int)&unk_182953, 3);
  Fill_128C32(0, 0, 639, 479, 0);
  DrawColonyAttacked_B7289();
  SetPaletteDarkness_132C80(100);
  v7 = ClearPaletteChanged_131922(0, 255);
  TogglePagesWithAudio_1077D(v7, 0, 0, 0);
  FadeIn_C5C44();
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  sub_124C08();
  sub_119441();
  sub_117174(5);
  MarkTime_12C2A0();
  ReleaseTime_12C2C6(16);
  SetRandomSeed_124820(a3);
  do
  {
    MarkTime_12C2A0();
    PlayMusic_24677(10, -1, 1);
    ClearFields_11C2F0();
    sub_B6D05();
    LOBYTE(v8) = DrawColonyAttacked_B7289();
    v9 = TogglePagesWithAudio_1077D(v8, 0, 0, 0);
    v10 = GetInput_1171AB(v9, -1, 1, 479);
    GetHoverField_114177();
    if ( v10 )
    {
      if ( word_19F384 || *(_BYTE *)(a1 + 22) >= 4u || *(_BYTE *)(a2 + 22) >= 4u )
        v13 = 1;
      else
        word_19F384 = 1;
      if ( word_19994C )
      {
        redrawBackground_182ACA = 1;
        word_19994C = 0;
        sub_CDAED((int)&unk_182953, 3);
      }
    }
    ReleaseTime_12C2C6(1);
  }
  while ( !(_WORD)v13 );
  PlayRandomMapMusic_2484F();
  StopAllSoundFx_112816();
  AbortColonistDrag_BB2CB(a1);
  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA(&v12);
  sub_C6CA4();
  result = returnScreen_199A10;
  byte_182ACE = 0;
  currentScreen_199A08 = returnScreen_199A10;
  return result;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// BB9FD: using guessed type int nullsub_7(_DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1828CE: using guessed type char byte_1828CE;
// 1828CF: using guessed type char byte_1828CF;
// 1828D0: using guessed type char byte_1828D0;
// 182AC8: using guessed type char byte_182AC8;
// 182AC9: using guessed type char byte_182AC9;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACE: using guessed type char byte_182ACE;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199F39: using guessed type char byte_199F39;
// 19EB94: using guessed type int16_t word_19EB94[];
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;
// 19F384: using guessed type int16_t word_19F384;
// 19F388: using guessed type int16_t word_19F388;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7B8: using guessed type int curColonyStar_19F7B8;
// 19F82C: using guessed type int dword_19F82C;


//----- (000B771D) --------------------------------------------------------
int sub_B771D( unsigned int a1)
{
  int result; // eax
  int16_t i; // dx

  result = 0;
  for ( i = 0; i < 40; ++i )
  {
    if ( !byte_19EB99[1000 * a1 + 25 * i] )
      ++result;
  }
  return result;
}


//----- (000B774D) --------------------------------------------------------
int16_t sub_B774D()
{
  _DWORD v1[2]; // [esp+0h] [ebp-8h]

  v1[0] = 28180941;
  v1[1] = dword_B6CB0[1];
  return *((_WORD *)v1 + word_19F386);
}
// B6CB0: using guessed type int dword_B6CB0[2];
// 19F386: using guessed type int16_t word_19F386;


//----- (000B776D) --------------------------------------------------------
int16_t sub_B776D( unsigned int a1)
{
  int v2; // [esp+0h] [ebp-4h]

  v2 = 25624818;
  return *((_WORD *)&v2 + a1);
}


//----- (000B7786) --------------------------------------------------------
_BYTE *sub_B7786()
{
  memset(word_19EB94, 0, 2000);
  sub_B77A6();
  return sub_B7825();
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19EB94: using guessed type int16_t word_19EB94[];


//----- (000B77A6) --------------------------------------------------------
int sub_B77A6()
{
  int result; // eax

  if ( dword_182AFD[0] <= 0 )
  {
    if ( dword_182B15 <= 0 && dword_182B01[0] <= 0 && dword_182B19 <= 0 )
    {
      if ( dword_182B2D <= 0 && dword_182B05 <= 0 && dword_182B31 <= 0 && dword_182B1D <= 0 && dword_182B35 <= 0 )
        result = 3;
      else
        result = 2;
    }
    else
    {
      result = 1;
    }
  }
  else
  {
    result = 1;
    dword_182AFD[0] = 0;
  }
  word_19F386 = result;
  return result;
}
// 182AFD: using guessed type int dword_182AFD[];
// 182B01: using guessed type int dword_182B01;
// 182B05: using guessed type int dword_182B05;
// 182B15: using guessed type int dword_182B15;
// 182B19: using guessed type int dword_182B19;
// 182B1D: using guessed type int dword_182B1D;
// 182B2D: using guessed type int dword_182B2D;
// 182B31: using guessed type int dword_182B31;
// 182B35: using guessed type int dword_182B35;
// 19F386: using guessed type int16_t word_19F386;


//----- (000B7825) --------------------------------------------------------
_BYTE *sub_B7825()
{
  uint8_t i; // dl
  int v1; // ebx
  int v2; // esi
  int v3; // eax
  int16_t v4; // bx
  _BOOL2 v5; // si
  uint8_t v6; // al
  _BYTE *result; // eax

  for ( i = 0; i < 2u; ++i )
  {
    v1 = 0;
    do
    {
      v2 = 500 * i;
      v3 = 25 * (int16_t)v1;
      *(int16_t *)((char *)&word_19EB94[v2] + v3) = 0;
      *(int16_t *)((char *)&word_19EB96[v2] + v3) = 0;
      ++v1;
      byte_19EB99[v2 * 2 + v3] = 0;
    }
    while ( (int16_t)v1 < 40 );
    v4 = sub_B771D(i);
    v5 = v4 == 0;
    if ( v4 > 10 )
      v4 = 10;
    while ( !v5 )
    {
      sub_B88B2(i);
      if ( !--v4 || (int16_t)sub_B877D(i) == -1 )
        v5 = 1;
    }
    v6 = i;
    result = sub_B7B92(v6);
  }
  return result;
}
// 19EB94: using guessed type int16_t word_19EB94[];
// 19EB96: using guessed type int16_t word_19EB96[];


//----- (000B78BE) --------------------------------------------------------
char *sub_B78BE( unsigned int a1)
{
  int16_t i; // dx
  unsigned int v2; // esi
  int v3; // ebx

  for ( i = 0; i < 40; ++i )
  {
    v2 = 1000 * a1;
    v3 = 25 * i;
    if ( byte_19EB99[v2 + v3] == 1 && !byte_19EBA0[v2 + v3] )
      return (char *)&word_19EB94[v2 / 2] + v3;
  }
  return 0;
}
// 19EB94: using guessed type int16_t word_19EB94[];


//----- (000B7908) --------------------------------------------------------
char *sub_B7908( unsigned int a1, int a2, int a3)
{
  int16_t v4; // si
  char *v5; // ebx
  int16_t i; // dx
  int v7; // eax
  int v8; // esi
  int v9; // eax
  int16_t *v10; // ebx

  v4 = 100;
  v5 = 0;
  for ( i = 0; i < 40; ++i )
  {
    v7 = 1000 * a1 + 25 * i;
    if ( byte_19EB99[v7] == a2 && v4 >= byte_19EB9C[v7] && (!a3 || !*(int *)((char *)&dword_19EBA1 + v7)) )
    {
      v8 = 500 * a1;
      v9 = 25 * i;
      v10 = &word_19EB94[v8];
      v4 = byte_19EB9C[v8 * 2 + v9];
      v5 = (char *)v10 + v9;
    }
  }
  return v5;
}
// B7956: conditional instruction was optimized away because %var_4.1!=0
// 19EB94: using guessed type int16_t word_19EB94[];
// 19EBA1: using guessed type int dword_19EBA1;


//----- (000B7990) --------------------------------------------------------
int sub_B7990()
{
  int16_t i; // dx
  int result; // eax

  for ( i = 0; i < 40; ++i )
  {
    if ( byte_19EB99[25 * i] > 1 && byte_19EB9A[25 * i] < (int)*(uint8_t *)(dword_19F378 + 22) )
    {
      byte_19EB99[25 * i] = 1;
      byte_19EB9C[25 * i] = 0;
      byte_19EBA0[25 * i] = 0;
    }
    result = 25 * i;
    if ( byte_19EF81[result] > 1 && byte_19EF82[25 * i] < (int)*(uint8_t *)(dword_19F37C + 22) )
    {
      byte_19EF81[25 * i] = 1;
      byte_19EF84[25 * i] = 0;
      byte_19EF88[25 * i] = 0;
    }
  }
  return result;
}
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B7A12) --------------------------------------------------------
void sub_B7A12()
{
  char *v0; // ecx
  char *v1; // eax
  uint8_t v2; // [esp+0h] [ebp-4h]

  v2 = 0;
  while ( 1 )
  {
    v0 = sub_B78BE(v2);
    if ( v0 )
    {
      v1 = sub_B7908(v2 == 0, 3, 1);
      if ( !v1 )
        v1 = sub_B7908(v2 == 0, 2, 0);
      if ( !v1 )
        v1 = sub_B7908(v2 == 0, 4, 0);
      if ( v1 )
      {
        v1[5] = 3;
        v1[8] = 0;
        *(_DWORD *)(v1 + 13) = v0;
        v0[12] = 1;
      }
      else
      {
        sub_C6CAE((int16_t)(*(_WORD *)v0 + 15), *((_WORD *)v0 + 1) + 15, dword_19F364, 1, 1);
      }
    }
    if ( ++v2 >= 2u )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB748B je epilog funkce */
  }
}
// 19F364: using guessed type int dword_19F364;


//----- (000B7ACC) --------------------------------------------------------
_BYTE *sub_B7ACC()
{
  uint8_t i; // bl
  int16_t j; // cx
  char *v2; // eax
  uint8_t v3; // al
  _BYTE *result; // eax

  sub_B7990();
  for ( i = 0; i < 2u; ++i )
  {
    for ( j = 0; j < 40; ++j )
    {
      v2 = (char *)&word_19EB94[500 * i] + 25 * j;
      sub_B7E84((unsigned int)v2);
    }
    sub_B7A12();
    sub_B86B4(i);
    v3 = i;
    result = sub_B7B92(v3);
  }
  return result;
}
// 19EB94: using guessed type int16_t word_19EB94[];


//----- (000B7B1C) --------------------------------------------------------
int sub_B7B1C(_BYTE *a1)
{
  unsigned int v1; // edx
  int v2; // ebx

  v1 = (unsigned int)a1;
  v2 = 0;
  do
  {
    if ( *(_BYTE *)(v1 + 5) == a1[5] && *(_BYTE *)(v1 + 6) == a1[6] )
      ++v2;
    v1 += 25;
  }
  while ( v1 < (unsigned int)&word_19EB94[500 * (char)a1[7] + 500] );
  return v2;
}
// 19EB94: using guessed type int16_t word_19EB94[];


//----- (000B7B57) --------------------------------------------------------
int sub_B7B57(unsigned int a1)
{
  unsigned int v1; // edx
  int v2; // ebx

  v1 = a1;
  v2 = 0;
  while ( 1 )
  {
    if ( *(_BYTE *)(a1 + 5) >= 2u && *(_BYTE *)(a1 + 6) == *(_BYTE *)(v1 + 6) )
      ++v2;
    a1 += 25;
    if ( a1 >= (unsigned int)&word_19EB94[500 * *(char *)(v1 + 7) + 500] )
      return v2;   /* wave 181: tail loc_B7B51 `mov     eax, ebx` */
  }
}
// 19EB94: using guessed type int16_t word_19EB94[];


//----- (000B7B92) --------------------------------------------------------
_BYTE *sub_B7B92( unsigned int a1)
{
  unsigned int v1; // ecx
  uint8_t v2; // bl
  char v3; // dl
  unsigned int v4; // esi
  int v5; // edi
  int v6; // esi
  _BYTE *result; // eax
  int16_t *v8; // ecx
  _BYTE *v9; // esi
  _BYTE *v10; // ecx
  _BYTE v11[28]; // [esp+0h] [ebp-34h] BYREF
  unsigned int v12; // [esp+1Ch] [ebp-18h]
  int v13; // [esp+20h] [ebp-14h]
  int v14; // [esp+24h] [ebp-10h]
  int v15; // [esp+28h] [ebp-Ch]
  int v16; // [esp+2Ch] [ebp-8h]
  uint8_t v17; // [esp+30h] [ebp-4h]

  v17 = a1;
  v16 = 0;
  do
  {
    v15 = 0;
    do
    {
      v12 = 1000 * v17;
      v1 = 25 * (int16_t)v15 + v12;
      v13 = 25 * (int16_t)v15;
      v2 = byte_19EB9A[v1];
      v3 = byte_19EB99[v1];
      v14 = 25 * ((int16_t)v15 + 1);
      v4 = v14 + v12;
      v5 = sub_B81F7(byte_19EB9B[v1], v3, v2);
      v6 = *(int16_t *)((char *)&word_19EB96 + v4)
         + *(int16_t *)(sub_B81F7(byte_19EB9B[v4], byte_19EB99[v4], byte_19EB9A[v4]) + 2);
      result = (_BYTE *)(*(int16_t *)((char *)&word_19EB96 + v1) + *(int16_t *)(v5 + 2));
      if ( (int)result > v6 )
      {
        v8 = &word_19EB94[v12 / 2];
        v9 = (char *)&word_19EB94[v12 / 2] + v13;
        MemCopy_12779E(v11, v9, 0x19u);
        v10 = (char *)v8 + v14;
        MemCopy_12779E(v9, v10, 0x19u);
        result = MemCopy_12779E(v10, v11, 0x19u);
      }
      ++v15;
    }
    while ( (int16_t)v15 < 39 );
    ++v16;
  }
  while ( (int16_t)v16 < 40 );
  return result;
}
// 19EB94: using guessed type int16_t word_19EB94[];
// 19EB96: using guessed type int16_t word_19EB96;


//----- (000B7C8D) --------------------------------------------------------
char sub_B7C8D(int a1, _WORD *a2, _WORD *a3)
{
  int16_t v5; // bx
  int v6 = 0; // eax

  v5 = *(_WORD *)sub_B81F7(*(_BYTE *)(a1 + 7), *(_BYTE *)(a1 + 5), *(_BYTE *)(a1 + 6));
  LOBYTE(v6) = *(_BYTE *)(a1 + 7);
  if ( (_BYTE)v6 )
  {
    if ( (_BYTE)v6 != 1 )
      return v6;
    LOBYTE(v6) = *(_BYTE *)(a1 + 6);
    if ( !(_BYTE)v6 )
    {
      v6 = 3753 * *(int16_t *)dword_19F37C;
      if ( *(_BYTE *)((uint8_t*)players_197F98 + v6 + 303) == 3 )
      {
        *a2 = 9;
        goto LABEL_9;
      }
      *a2 = 10;
      goto LABEL_11;
    }
  }
  else
  {
    LOBYTE(v6) = *(_BYTE *)(a1 + 6);
    if ( !(_BYTE)v6 )
    {
      LOBYTE(v6) = (uint8_t*)players_197F98;
      if ( players_197F98[*(int16_t *)dword_19F37C].techs[24] == 3 )
      {
        *a2 = v5 - 9;
LABEL_9:
        *a3 = 13;
        return v6;
      }
      *a2 = v5 - 10;
LABEL_11:
      *a3 = 20;
      return v6;
    }
  }
  if ( (uint8_t)v6 <= 3u )
  {
    *a2 = 16;
    *a3 = 19;
  }
  return v6;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B7D48) --------------------------------------------------------
char sub_B7D48(int a1, _WORD *a2, _WORD *a3)
{
  int16_t v5; // bx
  int v6 = 0; // eax

  v5 = *(_WORD *)sub_B81F7(*(_BYTE *)(a1 + 7), *(_BYTE *)(a1 + 5), *(_BYTE *)(a1 + 6));
  LOBYTE(v6) = *(_BYTE *)(a1 + 7);
  if ( (_BYTE)v6 )
  {
    if ( (_BYTE)v6 != 1 )
      return v6;
    LOBYTE(v6) = *(_BYTE *)(a1 + 6);
    if ( (_BYTE)v6 )
    {
      if ( (uint8_t)v6 > 3u )
        return v6;
      *a2 = 10;
LABEL_22:
      *a3 = 18;
      return v6;
    }
    v6 = 3753 * *(int16_t *)dword_19F37C;
    if ( *(_BYTE *)((uint8_t*)players_197F98 + v6 + 303) == 3 )
    {
      *a2 = 15;
      goto LABEL_9;
    }
    if ( *(_BYTE *)(a1 + 5) == 5 )
    {
      *a2 = 14;
      *a3 = 23;
      return v6;
    }
    *a2 = 22;
LABEL_11:
    *a3 = 26;
    return v6;
  }
  LOBYTE(v6) = *(_BYTE *)(a1 + 6);
  if ( (_BYTE)v6 )
  {
    if ( (uint8_t)v6 > 3u )
      return v6;
    *a2 = 14;
    goto LABEL_22;
  }
  LOBYTE(v6) = (uint8_t*)players_197F98;
  if ( players_197F98[*(int16_t *)dword_19F37C].techs[24] != 3 )
  {
    *a2 = v5 - 22;
    goto LABEL_11;
  }
  *a2 = v5 - 15;
LABEL_9:
  *a3 = 14;
  return v6;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B7E22) --------------------------------------------------------
char *sub_B7E22( unsigned int a1)
{
  int16_t i; // dx
  int v3; // eax
  int v4; // ecx
  int v5; // esi

  for ( i = 0; i < 40; ++i )
  {
    v3 = 1000 * a1 + 25 * i;
    if ( byte_19EB99[v3] == 5 || byte_19EB99[v3] == 1 )
    {
      v4 = 500 * a1;
      v5 = 25 * i;
      if ( !byte_19EBA0[v4 * 2 + v5] )
        return (char *)&word_19EB94[v4] + v5;
    }
  }
  return 0;
}
// 19EB94: using guessed type int16_t word_19EB94[];


//----- (000B7E84) --------------------------------------------------------
void sub_B7E84(unsigned int a1)
{
  int v2; // eax
  int16_t v3; // ax
  int16_t v4; // ax
  int v5; // ebx
  char *v6; // eax
  int16_t v7; // ax
  int v8; // eax
  int v9; // edx
  int v10; // eax
  int v11; // eax

  SetColonyFont_BB04E(1u);
  if ( !*(_BYTE *)(a1 + 5) )
    return;
  if ( *(_BYTE *)(a1 + 7) )
  {
    v2 = dword_19F37C;
    if ( *(_BYTE *)(dword_19F37C + 25) != *(_BYTE *)(a1 + 6) || *(_BYTE *)(a1 + 5) == 1 )
    {
      if ( *(_BYTE *)(dword_19F37C + 24) != *(_BYTE *)(a1 + 6) )
        goto LABEL_21;
      if ( *(_BYTE *)(a1 + 5) == 1 )
        goto LABEL_21;
      if ( *(_BYTE *)(a1 + 5) == 5 )
        goto LABEL_21;
      v4 = sub_B7B57(a1);
      if ( (int)Random_1247A0(v4) > 1 )
        goto LABEL_21;
      *(_BYTE *)(a1 + 5) = 5;
      *(_BYTE *)(a1 + 12) = 0;
      v2 = dword_19F37C;
      *(_BYTE *)(a1 + 8) = 0;
      goto LABEL_20;
    }
    *(_BYTE *)(a1 + 5) = 1;
    *(_BYTE *)(a1 + 12) = 0;
    *(_BYTE *)(a1 + 8) = 0;
    goto LABEL_6;
  }
  v2 = dword_19F378;
  if ( *(_BYTE *)(dword_19F378 + 25) == *(_BYTE *)(a1 + 6) && *(_BYTE *)(a1 + 5) != 1 )
  {
    *(_BYTE *)(a1 + 5) = 1;
    *(_BYTE *)(a1 + 8) = 0;
    *(_BYTE *)(a1 + 12) = 0;
LABEL_6:
    *(_BYTE *)(v2 + 25) = -1;
    redrawBackground_182ACA = 1;
    goto LABEL_20;
  }
  if ( *(_BYTE *)(dword_19F378 + 24) != *(_BYTE *)(a1 + 6) )
    goto LABEL_21;
  if ( *(_BYTE *)(a1 + 5) == 1 )
    goto LABEL_21;
  if ( *(_BYTE *)(a1 + 5) == 5 )
    goto LABEL_21;
  v3 = sub_B7B57(a1);
  if ( (int)Random_1247A0(v3) > 1 )
    goto LABEL_21;
  *(_BYTE *)(a1 + 5) = 5;
  *(_BYTE *)(a1 + 12) = 0;
  v2 = dword_19F378;
  *(_BYTE *)(a1 + 8) = 0;
LABEL_20:
  *(_BYTE *)(v2 + 24) = -1;
LABEL_21:
  v5 = sub_B81F7(*(_BYTE *)(a1 + 7), *(_BYTE *)(a1 + 5), *(_BYTE *)(a1 + 6));
  if ( *(_BYTE *)(a1 + 5) == 3 || *(_BYTE *)(a1 + 5) && *(_DWORD *)(a1 + 13) )
  {
    if ( !*(_BYTE *)(a1 + 8) && *(_BYTE *)(a1 + 5) == 3 && *(char *)(a1 + 9) >= 10 )
      *(_DWORD *)(a1 + 13) = 0;
    if ( !*(_DWORD *)(a1 + 13) )
    {
      v6 = sub_B7E22(*(_BYTE *)(a1 + 7) == 0);
      *(_DWORD *)(a1 + 13) = v6;
      if ( !v6 || (v7 = sub_B7B1C((_BYTE *)a1), (int)(Random_1247A0(v7) - 1) <= 1) )
      {
        *(_DWORD *)(a1 + 13) = 0;
        if ( Random_1247A0(2u) == 1 )
        {
          *(_BYTE *)(a1 + 5) = 4;
        }
        else
        {
          *(_BYTE *)(a1 + 5) = 2;
          *(_BYTE *)(a1 + 8) = 0;
        }
        v5 = sub_B81F7(*(_BYTE *)(a1 + 7), *(_BYTE *)(a1 + 5), *(_BYTE *)(a1 + 6));
      }
      *(_BYTE *)(a1 + 9) = 0;
      *(_DWORD *)(a1 + 17) = 0;
    }
    if ( *(_DWORD *)(a1 + 13) )
    {
      v8 = *(_DWORD *)(a1 + 13);
      if ( *(char *)(v8 + 6) != -1 )
      {
        *(_BYTE *)(v8 + 12) = 1;
        sub_B8F5F(a1);
      }
    }
  }
  else if ( *(_DWORD *)(a1 + 13) && *(char *)(*(_DWORD *)(a1 + 13) + 6) == -1 )
  {
    *(_DWORD *)(a1 + 13) = 0;
  }
  if ( *(char *)(a1 + 8) >= *(int16_t *)(v5 + 6) - 1 || *(_BYTE *)(a1 + 5) == 2 )
  {
    sub_B828C(a1);
  }
  else
  {
    v9 = word_1828CC % 2;
    if ( !v9 )
      ++*(_BYTE *)(a1 + 8);
    if ( *(_DWORD *)(a1 + 13) )
    {
      if ( *(_BYTE *)(a1 + 9) == 5 )
      {
        v10 = *(_DWORD *)(a1 + 13);
        if ( *(_BYTE *)(v10 + 6) || *(_BYTE *)(v10 + 5) != 1 )
          v11 = 28;
        else
          v11 = 30;
        PlaySoundEffect_147D7(v11);
      }
      if ( !*(_BYTE *)(a1 + 9) )
        sub_B92F8(a1, v9, v5, a1);
      if ( *(_BYTE *)(a1 + 9) == 10 )
        sub_112C96(*(_DWORD *)(a1 + 17), 10);
      if ( (char)++*(_BYTE *)(a1 + 9) > 11 )
        *(_DWORD *)(a1 + 13) = 0;
    }
  }
  if ( *(_BYTE *)(a1 + 5) )
  {
    FlicSetFrame_12B753(v5, *(char *)(a1 + 8));
    FlicDraw_12A478(*(_WORD *)a1, *(_WORD *)(a1 + 2), v5);
  }
  if ( *(_BYTE *)(a1 + 5) == 4
    && (*(int16_t *)a1 < 310 || *(int16_t *)a1 > 330)
    && (*(char *)(a1 + 6) >= 1 && !(*(char *)(a1 + 8) % 2)
     || !*(_BYTE *)(a1 + 6)
     && players_197F98[*(int16_t *)dword_19F37C].techs[24] == 3
     && !(*(char *)(a1 + 8) % 2)
     && *(char *)(a1 + 8) > 1
     || players_197F98[*(int16_t *)dword_19F37C].techs[24] != 3) )
  {
    *(_WORD *)a1 += 1 - 2 * *(char *)(a1 + 7);
  }
  sub_B861F(a1);
}
// 1828CC: using guessed type int16_t word_1828CC;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B81F7) --------------------------------------------------------
int sub_B81F7( unsigned int a1, int a2, unsigned int a3)
{
  int result; // eax

  switch ( a2 )
  {
    case 0:
      result = dword_19F364;
      break;
    case 1:
      result = dword_19EAF4[20 * a1 + 5 * a3];
      break;
    case 2:
      result = dword_19EAF8[20 * a1 + 5 * a3];
      break;
    case 3:
      result = dword_19EAFC[20 * a1 + 5 * a3];
      break;
    case 4:
      result = dword_19EB00[20 * a1 + 5 * a3];
      break;
    case 5:
      result = dword_19EB04[20 * a1 + 5 * a3];
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
// 19EAF4: using guessed type int dword_19EAF4[];
// 19EAF8: using guessed type int dword_19EAF8[];
// 19EAFC: using guessed type int dword_19EAFC[];
// 19EB00: using guessed type int dword_19EB00[];
// 19EB04: using guessed type int dword_19EB04[];
// 19F364: using guessed type int dword_19F364;


//----- (000B828C) --------------------------------------------------------
void sub_B828C(int a1)
{
  char v2; // dl
  int v3; // eax
  unsigned int v4; // eax
  int v5; // eax

  v2 = *(_BYTE *)(a1 + 5);
  *(_BYTE *)(a1 + 8) = 0;
  switch ( v2 )
  {
    case 0:
      if ( *(char *)(a1 + 6) != -1 )
        *(_BYTE *)(a1 + 6) = -1;
      goto LABEL_24;
    case 1:
      v5 = *(_DWORD *)(a1 + 21);
      *(_BYTE *)(a1 + 5) = 0;
      sub_112C96(v5, 10);
      redrawBackground_182ACA = 1;
      goto LABEL_24;
    case 2:
      if ( *(_BYTE *)(dword_19F378 + 22) >= 4u || *(_BYTE *)(dword_19F37C + 22) >= 4u )
        goto LABEL_5;
      goto LABEL_4;
    case 3:
      if ( *(_BYTE *)(dword_19F378 + 22) >= 4u || *(_BYTE *)(dword_19F37C + 22) >= 4u )
        goto LABEL_10;
      v4 = Random_1247A0(4u);
      if ( v4 < 2 )
      {
        if ( v4 == 1 )
          goto LABEL_5;
      }
      else
      {
        if ( v4 <= 2 )
        {
          *(_BYTE *)(a1 + 5) = 3;
          *(_WORD *)a1 += Random_1247A0(3u) - 2;
          goto LABEL_24;
        }
        if ( v4 == 3 )
          goto LABEL_5;
      }
      *(_BYTE *)(a1 + 5) = 4;
      *(_WORD *)(a1 + 10) = Random_1247A0(3u) - 2;
LABEL_24:
      sub_B8575(a1);
      if ( *(_BYTE *)(a1 + 5) == 4 && !*(_BYTE *)(a1 + 6) && !*(_DWORD *)(a1 + 21) )
        *(_DWORD *)(a1 + 21) = PlaySoundEffect_147D7(31);
      return;
    case 4:
      sub_B81F7(*(_BYTE *)(a1 + 7), v2, *(_BYTE *)(a1 + 6));
      sub_112C96(*(_DWORD *)(a1 + 21), 10);
      v3 = dword_19F378;
      *(_DWORD *)(a1 + 21) = 0;
      if ( *(_BYTE *)(v3 + 22) < 4u && *(_BYTE *)(dword_19F37C + 22) < 4u && Random_1247A0(2u) == 1 )
      {
LABEL_4:
        *(_BYTE *)(a1 + 5) = 3;
      }
      else if ( Random_1247A0(2u) == 1 )
      {
LABEL_10:
        *(_BYTE *)(a1 + 5) = 2;
      }
      else
      {
LABEL_5:
        *(_BYTE *)(a1 + 5) = 4;
      }
      goto LABEL_24;
    case 5:
      goto LABEL_10;
    default:
      goto LABEL_24;
  }
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B83ED) --------------------------------------------------------
char sub_B83ED(int a1)
{
  _WORD *v2; // eax
  int16_t v3; // bx
  int16_t v4; // dx
  int v5; // eax

  v2 = (_WORD *)sub_B81F7(*(_BYTE *)(a1 + 7), *(_BYTE *)(a1 + 5), *(_BYTE *)(a1 + 6));
  v3 = *(_WORD *)a1 + *v2;
  v4 = v2[1] + *(_WORD *)(a1 + 2) + *(int16_t *)(a1 + 10) * (int16_t)v2[3] / 5;
  if ( *(_BYTE *)(a1 + 5) == 4 && !*(_BYTE *)(a1 + 6) )
    v3 += 40 * (1 - 2 * *(char *)(a1 + 7));
  if ( v4 >= 480
    || v4 <= sub_B774D()
    || *(_BYTE *)(a1 + 5) == 4
    && (*(_BYTE *)(a1 + 7) || v3 >= sub_B776D(0))
    && (*(_BYTE *)(a1 + 7) != 1 || v3 <= sub_B776D(1u)) )
  {
    if ( v4 < 480 )
    {
      if ( v4 > sub_B774D() )
      {
        if ( *(_BYTE *)(a1 + 5) != 2 )
        {
          *(_BYTE *)(a1 + 5) = 2;
          if ( *(_DWORD *)(a1 + 21) )
          {
            sub_112C96(*(_DWORD *)(a1 + 21), 10);
            *(_DWORD *)(a1 + 21) = 0;
          }
          *(_WORD *)(a1 + 10) = Random_1247A0(3u) - 2;
          return 1;   /* wave 184: B855C -> B84E8 mov al, 1 */
        }
        return 0;   /* wave 184: B855E xor al, al */
      }
      else
      {
        if ( *(_BYTE *)(a1 + 7) )
          v5 = sub_EB4DD(v3, v4, 630, 479, 406, 461, 629, 364);
        else
          v5 = sub_EB4DD(v3, v4, 0, 479, 10, 361, 225, 461);
        if ( v5 <= 0 )
          *(_WORD *)(a1 + 10) = 1;
      }
    }
    else
    {
      *(_WORD *)(a1 + 10) = -1;
    }
  }
  return 1;   /* wave 184: al = 1 on the other exits */
}
// B8519: conditional instruction was optimized away because %var_4.1==1


//----- (000B8575) --------------------------------------------------------
void sub_B8575(int a1)
{
  int v2; // eax
  int16_t v3; // bx
  char v4; // al

  v2 = sub_B81F7(*(_BYTE *)(a1 + 7), *(_BYTE *)(a1 + 5), *(_BYTE *)(a1 + 6));
  v3 = *(_WORD *)(v2 + 2) + *(_WORD *)(a1 + 2) + *(int16_t *)(v2 + 6) * *(int16_t *)(a1 + 10) / 5;
  while ( 1 )
  {
    v4 = sub_B83ED(a1);   /* wave 184: B85B0 result */
    if ( v4 )
      break;
    switch ( Random_1247A0(4u) )
    {
      case 1u:
        *(_WORD *)(a1 + 10) = 0;
        break;
      case 2u:
        *(_WORD *)(a1 + 10) = 1;
        break;
      case 3u:
        *(_WORD *)(a1 + 10) = -1;
        break;
      case 4u:
        *(_BYTE *)(a1 + 5) = 2;
        if ( *(_DWORD *)(a1 + 21) )
        {
          sub_112C96(*(_DWORD *)(a1 + 21), 10);
          *(_DWORD *)(a1 + 21) = 0;
        }
        break;
      default:
        break;
    }
    if ( v3 > 478 )
      *(_WORD *)(a1 + 10) = -1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB81DA je epilog funkce */
}


//----- (000B861F) --------------------------------------------------------
void sub_B861F(int a1)
{
  _DWORD v2[5]; // [esp+0h] [ebp-18h]
  int16_t v3; // [esp+14h] [ebp-4h]

  sub_B81F7(*(_BYTE *)(a1 + 7), *(_BYTE *)(a1 + 5), *(_BYTE *)(a1 + 6));
  v2[0] = 1;
  v2[1] = dword_B6CC4[1];
  v2[2] = dword_B6CC4[2];
  v2[3] = 1;
  v2[4] = dword_B6CD0[1];
  v3 = 0;
  if ( *(_BYTE *)(a1 + 5) == 4
    && !*(_BYTE *)(a1 + 6)
    && players_197F98[*(int16_t *)dword_19F37C].techs[24] != 3
    && *(char *)(a1 + 8) % 3 == 2
    || *(_BYTE *)(a1 + 5) == 4 && *((_WORD *)v2 + *(char *)(a1 + 8)) == 1 )
  {
    *(_WORD *)(a1 + 2) += *(_WORD *)(a1 + 10);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB7C86 je epilog funkce */
}
// B6CC4: using guessed type int[3];
// B6CD0: using guessed type int[2];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B86B4) --------------------------------------------------------
void sub_B86B4( unsigned int a1)
{
  int16_t v2; // dx
  _BOOL2 v3; // cx

  v2 = sub_B771D(a1);
  v3 = v2 == 0;
  if ( v2 > 10 )
    v2 = 10;
  while ( !v3 )
  {
    sub_B87CD(a1);
    v3 = --v2 == 0;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB83E9 je epilog funkce */
}


//----- (000B86F6) --------------------------------------------------------
char *sub_B86F6( unsigned int a1)
{
  int16_t i; // ax
  int v3; // esi
  int v4; // ebx

  for ( i = 0; i < 40; ++i )
  {
    v3 = 500 * a1;
    v4 = 25 * i;
    if ( !byte_19EB99[v3 * 2 + v4] )
      return (char *)&word_19EB94[v3] + v4;
  }
  return 0;
}
// 19EB94: using guessed type int16_t word_19EB94[];


//----- (000B8732) --------------------------------------------------------
int sub_B8732( int a1, unsigned int a2)
{
  int v4; // edx
  int16_t i; // bx
  int v6; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = 0;
  for ( i = 0; i < 40; ++i )
  {
    v6 = 1000 * a2 + 25 * i;
    if ( a1 == byte_19EB9A[v6] && byte_19EB99[v6] )
      ++v4;
  }
  return v4;
}


//----- (000B877D) --------------------------------------------------------
int sub_B877D( unsigned int a1)
{
  int i; // ebx
  int v3; // esi
  int v4; // edx

  for ( i = 0; (int16_t)i < 4; ++i )
  {
    if ( a1 )
    {
      v4 = dword_19F37C;
      v3 = 2 * (int16_t)i;
    }
    else
    {
      v3 = dword_19F378;
      v4 = 2 * (int16_t)i;
    }
    if ( (int16_t)sub_B8732(i, a1) < *(int16_t *)(v4 + v3 + 10) )
      return i;
  }
  return -1;
}
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B87CD) --------------------------------------------------------
void sub_B87CD( unsigned int a1)
{
  int v1; // edx
  char *v2; // ecx
  char v3; // al
  int v4; // edx
  int16_t v5; // dx
  int16_t v6; // ax
  int v7; // [esp+0h] [ebp-8h]
  uint8_t v8; // [esp+4h] [ebp-4h]

  v8 = a1;
  v1 = a1;
  v7 = 42008566;
  v2 = sub_B86F6(a1);
  if ( v2 )
  {
    v3 = sub_B877D(v1);
    v2[6] = v3;
    if ( v3 == -1 )
    {
      *(_WORD *)v2 = *((_WORD *)&v7 + v1);
    }
    else
    {
      v2[5] = 2;
      *(_WORD *)v2 = *((_WORD *)&v7 + v1);
      v4 = 480 - *(int16_t *)(sub_B81F7(v2[7], v2[5], v2[6]) + 2);
      if ( v4 <= (int)(Random_1247A0(0x55u) + 360) )
        v5 = 480 - *(_WORD *)(sub_B81F7(v2[7], v2[5], v2[6]) + 2);
      else
        v5 = Random_1247A0(0x55u) + 360;
      v2[7] = v8;
      *((_WORD *)v2 + 1) = v5;
      v6 = Random_1247A0(3u);
      v2[8] = 0;
      *(_DWORD *)(v2 + 13) = 0;
      *((_WORD *)v2 + 5) = v6 - 2;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB748B je epilog funkce */
}


//----- (000B88B2) --------------------------------------------------------
int16_t sub_B88B2( unsigned int a1)
{
  int v1; // ecx
  char *v2; // eax
  char *v3; // edx
  char *v4; // ebx
  int16_t v5; // ax
  int v6; // ecx
  int16_t v7; // ax
  int v9; // [esp+0h] [ebp-Ch]
  int16_t v10; // [esp+4h] [ebp-8h]
  uint8_t v11; // [esp+8h] [ebp-4h]

  v11 = a1;
  v1 = a1;
  v9 = 38666290;
  v2 = sub_B86F6(a1);
  v3 = v2;
  v4 = v2;
  if ( v2 )
  {
    v5 = sub_B877D(v1);
    v10 = v5;
    v3[6] = v5;
    v6 = 2 * v1;
    if ( (char)v5 == -1 )
    {
      LOWORD(v2) = *(_WORD *)((char *)&v9 + v6);
      *(_WORD *)v3 = (_WORD)v2;
    }
    else
    {
      v3[5] = 2;
      *(_WORD *)v3 = Random_1247A0(0x32u) - 20 + *(_WORD *)((char *)&v9 + v6);
      if ( (int)(Random_1247A0(0x55u) + 360) >= 430 )
        v7 = 430;
      else
        v7 = Random_1247A0(0x55u) + 360;
      *((_WORD *)v4 + 1) = v7;
      v4[7] = v11;
      v2 = (char *)(Random_1247A0(3u) - 2);
      v4[8] = 0;
      *((_WORD *)v4 + 5) = (_WORD)v2;
    }
  }
  return (int16_t)v2;
}


//----- (000B896D) --------------------------------------------------------
int sub_B896D(int a1, int a2, int16_t *a3)
{
  int16_t v4; // di
  int16_t v5; // si
  int16_t i; // si
  int result; // eax
  char *v8; // eax
  int v9; // ebx
  int16_t v10; // ax
  char *v11; // eax
  int64_t v12; // rax
  int v13; // eax
  int16_t v14; // dx
  char *v15; // eax
  char *v16; // [esp-Ch] [ebp-224h]
  int v17; // [esp-8h] [ebp-220h]
  int v18; // [esp-8h] [ebp-220h]
  int v19; // [esp-4h] [ebp-21Ch]
  int v20; // [esp-4h] [ebp-21Ch]
  int v21; // [esp-4h] [ebp-21Ch]
  int v22; // [esp-4h] [ebp-21Ch]
  int v23; // [esp-4h] [ebp-21Ch]
  int16_t v24; // [esp+0h] [ebp-218h]
  _BYTE v25[500]; // [esp+4h] [ebp-214h] BYREF
  int v26; // [esp+1F8h] [ebp-20h]
  int v27; // [esp+1FCh] [ebp-1Ch]
  int v28; // [esp+200h] [ebp-18h]
  char *v29; // [esp+204h] [ebp-14h]
  int v30; // [esp+208h] [ebp-10h]
  int v31; // [esp+20Ch] [ebp-Ch]
  int v32; // [esp+210h] [ebp-8h]
  int v33; // [esp+214h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_218 (word ptr): read as a word */
  v24 = a1;   /* wave 181: v24 saved by the prologue (push eax) */
  v4 = 0;
  v5 = 0;
  v32 = 0;
  do
  {
    if ( a3[v5 + 5] )
      ++v32;
    ++v5;
  }
  while ( v5 < 4 );
  for ( i = 0; i < 4; ++i )
  {
    v31 = i;
    result = 2 * i;
    v29 = (char *)a3 + result;
    if ( *(int16_t *)((char *)a3 + result + 10) )
    {
      v26 = *a3;
      v28 = GetJobIcon_BB723(v26, v31, players_197F98[v26].picture);
      SetPlayerColorFont_BAF3C(1u, *(_BYTE *)dword_19F378);
      v19 = *((int16_t *)v29 + 1) - (g_orion150 ? 0 : *((char *)a3 + 51));   /* 1.50 B89EF: nop */
      v8 = (char *)GetEString_CDF5C(13);
      v9 = (int16_t)v32;
      sprintf(v25, v8, v19);
      v30 = (int16_t)(v24 + (v4 + 1) * (261 / (v9 + 1)));
      PrintCentered_1210FD(v30, 176, (int)v25);
      v20 = *((uint8_t *)a3 + v31 + 18);
      if ( *((_BYTE *)a3 + v31 + 18) <= 1u )
        v10 = 22;
      else
        v10 = 23;
      v11 = (char *)GetEString_CDF5C(v10);
      v12 = sprintf(v25, v11, v20);
      v33 = 2;
      PrintCentered_1210FD(v30, 167, (int)v25);   /* B8A71 */
      if ( language_199CAE == 4 )
      {
        v21 = a3[i + 5];
        v26 = *a3;
        v17 = GetTroopTypeName_BB695(v26, i);
        sprintf(v25, "%s: %d", v17, v21);
      }
      else
      {
        v27 = *a3;
        v26 = i;
        v22 = GetTroopTypeName_BB695(v27, i);
        v18 = a3[v26 + 5];
        v16 = (char *)GetEString_CDF5C(14);
        sprintf(v25, v16, v18, (char *)(intptr_t)v22);
      }
      v27 = (int16_t)(185 - 9 * (v33 + 1));
      v13 = (v4 + 1) * (261 / ((int16_t)v32 + 1));
      v26 = v13 + v24;
      v14 = 185 - 9 * ++v33;
      PrintCentered_1210FD(v13 + v24, v14, (int)v25);
      DrawPictureBottomCenter_C5D55(v26, 185 - 9 * (v33 + 1) + 8, (int16_t *)(intptr_t)v28);   /* wave 182: 0xB8B77 */
      v23 = a3[i + 5];
      v15 = (char *)GetEString_CDF5C(124);
      ++v4;
      result = sprintf(v25, v15, v23);
    }
  }
  if ( v4 != word_1828D1 )
  {
    redrawBackground_182ACA = 1;
    word_1828D1 = v4;
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1828D1: using guessed type int16_t word_1828D1;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CAE: using guessed type char language_199CAE;
// 19F378: using guessed type int dword_19F378;


//----- (000B8BC7) --------------------------------------------------------
void DrawAttackSummary_B8BC7()
{
  int v0; // eax
  int v1; // [esp+0h] [ebp-4h] BYREF

  v1 = 0;
  if ( redrawBackground_182ACA )
  {
    ShadeRect_1298DE(2, 41, 259, 184);
    FlicDraw_12A478(1, 40, dword_19F36C);
    SetPlayerColorFont_BAF3C(2u, *(_BYTE *)dword_19F378);
    v0 = GetEString_CDF5C(187);
    PrintCentered_1210FD(130, 11 * v1++ + 50, v0);
    sub_B8DBE(dword_19F378, &v1);
    PrintGroundCombatBonuses_B8E43((int16_t *)dword_19F378, &v1);
    sub_B896D(1, (int16_t)(11 * (v1 + 1) + 50), (int16_t *)dword_19F378);
  }
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19F36C: using guessed type int dword_19F36C;
// 19F378: using guessed type int dword_19F378;


//----- (000B8C8B) --------------------------------------------------------
void DrawDefenseSummary_B8C8B()
{
  int v0; // eax
  int v1; // [esp+0h] [ebp-4h] BYREF

  v1 = 0;
  if ( redrawBackground_182ACA )
  {
    ShadeRect_1298DE(379, 41, 638, 184);
    FlicDraw_12A478(378, 40, dword_19F36C);
    SetPlayerColorFont_BAF3C(2u, *(_BYTE *)dword_19F37C);
    v0 = GetEString_CDF5C(256);
    PrintCentered_1210FD(508, 11 * v1++ + 50, v0);
    sub_B8DBE(dword_19F37C, &v1);
    PrintGroundCombatBonuses_B8E43((int16_t *)dword_19F37C, &v1);
    sub_B896D(378, (int16_t)(11 * (v1 + 1) + 50), (int16_t *)dword_19F37C);
  }
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19F36C: using guessed type int dword_19F36C;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B8D4A) --------------------------------------------------------
int PrintGroundCombatLine_B8D4A(int a1, int a2, _WORD *a3, int a4)
{
  int16_t v4; // cx
  char *v5; // eax
  uint16_t v6; // dx
  int result; // eax
  _BYTE v9[500]; // [esp+0h] [ebp-1F4h] BYREF

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a4 == dword_19F378 )
    v4 = 1;
  else
    v4 = 378;
  v5 = (char *)GetEString_CDF5C(75);
  sprintf(v9, v5, &unk_179DC6, a1, &unk_179DC3, a2);
  v6 = 11 * *a3 + 50;   /* B8D5D imul dx, [ebx], 0Bh / B8D70 add edx, 32h: sprintf_ keeps edx */
  result = PrintWrappedTextAltEx_103BC4(v4 + 9, (int16_t)v6, 243, (int)v9, 0);
  ++*a3;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19F378: using guessed type int dword_19F378;


//----- (000B8DBE) --------------------------------------------------------
int sub_B8DBE(int result, _WORD *a2)
{
  uint8_t *v2; // esi

  v2 = (uint8_t *)result;
  if ( *(_BYTE *)(result + 36) )
    result = PrintGroundCombatLine_B8D4A((int)off_17E0EE, *(uint8_t *)(result + 36), a2, result);
  if ( v2[41] )
    result = PrintGroundCombatLine_B8D4A(*(int *)((char *)&off_17E079 + 13 * v2[41]), v2[42], a2, (int)v2);
  if ( v2[43] )
    result = PrintGroundCombatLine_B8D4A(*(int *)((char *)&off_17E079 + 13 * v2[43]), v2[44], a2, (int)v2);
  if ( v2[45] )
    return PrintGroundCombatLine_B8D4A(*(int *)((char *)&off_17E079 + 13 * v2[45]), v2[46], a2, (int)v2);
  return result;
}
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17E0EE: using guessed type _UNKNOWN *off_17E0EE;


//----- (000B8E43) --------------------------------------------------------
void PrintGroundCombatBonuses_B8E43(int16_t *a1, _WORD *a2)
{
  int16_t v5; // dx
  int v6; // eax
  int16_t v7; // dx
  int v8; // eax
  int16_t v9; // dx
  int v10; // eax
  int16_t v11; // dx
  int v12; // eax
  char v13[52]; // [esp+0h] [ebp-34h] BYREF

  if ( *((_BYTE *)a1 + 47) )
  {
    v5 = *((char *)a1 + 47);
    v6 = GetEString_CDF5C(437);
    PrintGroundCombatLine_B8D4A(v6, v5, a2, (int)a1);
  }
  if ( *((_BYTE *)a1 + 49) )
  {
    v7 = *((char *)a1 + 49);
    v8 = GetEString_CDF5C(364);
    PrintGroundCombatLine_B8D4A(v8, v7, a2, (int)a1);
  }
  if ( *((_BYTE *)a1 + 50) )
  {
    v9 = *((uint8_t *)a1 + 50);
    v10 = GetEString_CDF5C(497);
    PrintGroundCombatLine_B8D4A(v10, v9, a2, (int)a1);
  }
  if ( (g_orion150 ? *((char *)a1 + 51) != 0 : *((char *)a1 + 51) > 0) && IsMemPoolReady_110B5C() )   /* 1.50 B8EAA: jz */
  {
    v11 = *((char *)a1 + 51);
    v12 = GetEString_CDF5C(123);
    PrintGroundCombatLine_B8D4A(v12, v11, a2, (int)a1);
  }
  if ( *((char *)a1 + 54) > 0 )
  {
    CopyLeaderTitle_97565(v13, *a1, *((char *)a1 + 54));
    PrintGroundCombatLine_B8D4A((int)v13, a1[26], a2, (int)a1);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB8777 je epilog funkce */
}


//----- (000B8EFB) --------------------------------------------------------
int sub_B8EFB(int a1, int a2)
{
  int v3; // edi
  int result; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 3753 * a2;
  result = v3 + (uint8_t*)players_197F98;
  if ( *(_BYTE *)(v3 + (uint8_t*)players_197F98 + 38) != 2 )
  {
    sub_137D86(a1, (int)&unk_1828D3 + 8 * *(uint8_t *)(result + 38), 192, 8);
    return sub_137D86(a1, (int)&unk_182913 + 8 * *(uint8_t *)(v3 + (uint8_t*)players_197F98 + 38), 232, 4);
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000B8F5F) --------------------------------------------------------
void sub_B8F5F(int a1)
{
  int *v2; // edx
  int v3 = 0; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int16_t *v7; // eax
  char *v8; // edx
  int64_t v9; // rax
  signed int v10; // ebx
  int64_t v11; // rax
  int v12; // eax
  int v13; // edx
  int64_t v14; // rax
  int16_t v15; // di
  int v16; // eax
  int v17 = 0; // eax
  int v18; // eax
  int v19; // [esp+0h] [ebp-30h] BYREF
  int v20; // [esp+4h] [ebp-2Ch] BYREF
  int v21; // [esp+8h] [ebp-28h]
  int v22; // [esp+Ch] [ebp-24h] BYREF
  char *v23; // [esp+10h] [ebp-20h]
  int v24; // [esp+14h] [ebp-1Ch] BYREF
  int v25; // [esp+18h] [ebp-18h] BYREF
  int v26; // [esp+1Ch] [ebp-14h] BYREF
  int v27; // [esp+20h] [ebp-10h] BYREF
  int v28; // [esp+24h] [ebp-Ch] BYREF
  int v29; // [esp+28h] [ebp-8h]
  char *v30; // [esp+2Ch] [ebp-4h]

  sub_B7C8D(a1, &v19, &v28);
  v2 = &v27;
  sub_B7D48(*(_DWORD *)(a1 + 13), &v27, &v26);
  LOWORD(v3) = *(_WORD *)a1;
  v4 = v19 + v3;
  v25 = v4;
  LOWORD(v4) = *(_WORD *)(a1 + 2);
  v5 = v28 + v4;
  v24 = v5;
  LOWORD(v5) = *(_WORD *)a1;
  v6 = v19 + v5;
  v20 = v6;
  LOWORD(v6) = *(_WORD *)(a1 + 2);
  v22 = v28 + v6;
  v7 = (int16_t *)(intptr_t)*(uint32_t *)(a1 + 13);
  LOWORD(v2) = *v7;
  v8 = (char *)v2 + v27;
  v30 = v8;
  LOWORD(v8) = v7[1];
  v23 = &v8[v26];
  v9 = (int16_t)v25 - (*v7 + (int16_t)v27);
  v10 = (HIDWORD(v9) ^ v9) - HIDWORD(v9);
  v11 = (int16_t)v24 - (*(int16_t *)(*(_DWORD *)(a1 + 13) + 2) + (int16_t)v26);
  if ( v10 >= (int)((HIDWORD(v11) ^ v11) - HIDWORD(v11)) )
  {
    v12 = *(int16_t *)(intptr_t)*(uint32_t *)(a1 + 13) + (int16_t)v27;
    v13 = (int16_t)v25;
  }
  else
  {
    v12 = *(int16_t *)(*(_DWORD *)(a1 + 13) + 2) + (int16_t)v26;
    v13 = (int16_t)v24;
  }
  v14 = v13 - v12;
  v15 = (WORD2(v14) ^ v14) - WORD2(v14);
  v21 = sub_B92A4(*(_BYTE *)(a1 + 7), SHIDWORD(v14));
  v16 = *(char *)(a1 + 9) * (v15 / 5);
  v29 = v16;
  if ( v15 < (int16_t)v16 )
    LOWORD(v16) = v15;
  if ( (v16 & 0x8000u) == 0 )
  {
    if ( v15 >= (int16_t)v29 )
      LOWORD(v17) = v29;
    else
      LOWORD(v17) = v15;
    v17 = (int16_t)v17;
  }
  else
  {
    v17 = 0;
  }
  sub_A6A2E((int16_t *)&v25, (int16_t *)&v24, (int16_t)v30, (int16_t)v23, v17);
  v18 = v15;
  if ( (int16_t)v21 + (int16_t)v29 <= v15 )
    v18 = (int16_t)v21 + (int16_t)v29;
  sub_A6A2E((int16_t *)&v20, (int16_t *)&v22, (int16_t)v30, (int16_t)v23, v18);
  sub_B90BA(v25, v24, v22, v20, v15, a1, *(_BYTE *)(a1 + 7));
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB7C86 je epilog funkce */
}


//----- (000B90BA) --------------------------------------------------------
char sub_B90BA( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7; // eax
  int16_t v9; // [esp+0h] [ebp-28h]
  int v10; // [esp+4h] [ebp-24h]
  int16_t v11; // [esp+8h] [ebp-20h]
  int16_t v12; // [esp+Ch] [ebp-1Ch]
  int16_t v13; // [esp+10h] [ebp-18h]
  int16_t v14; // [esp+14h] [ebp-14h]
  int16_t v15; // [esp+18h] [ebp-10h]
  int16_t v16; // [esp+1Ch] [ebp-Ch]
  int16_t v17; // [esp+20h] [ebp-8h]
  int16_t v18; // [esp+24h] [ebp-4h]

  a7 = (int8_t)a7;   /* wave 185: the stack byte arg_0 is read as a byte */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v9 = a1;
  if ( a4 == a1 && a2 == a3 )
    return a1;
  if ( !a7 )
  {
    v7 = dword_19F378;
LABEL_8:
    v10 = v7;
    goto LABEL_9;
  }
  if ( a7 == 1 )
  {
    v7 = dword_19F37C;
    goto LABEL_8;
  }
LABEL_9:
  LOBYTE(a1) = *(_BYTE *)(v10 + 45);
  if ( (uint8_t)a1 < 0x80u )
  {
    if ( (uint8_t)a1 >= 0x49u )
    {
      if ( (uint8_t)a1 <= 0x49u )
      {
        v13 = 183;
        a5 = 11;
        v16 = 40;
        v15 = 4;
        v14 = 186;
        a6 = 0;
        v12 = 189;
        v17 = 0;
      }
      else
      {
        if ( (_BYTE)a1 != 101 )
          goto LABEL_26;
        v13 = 236;
        a5 = 4;
        v16 = 10;
        v15 = 1;
        v14 = 236;
        v12 = 239;
        a6 = 0;
        v17 = 1;
      }
      v18 = 0;
LABEL_25:
      v11 = a6;
    }
  }
  else if ( (uint8_t)a1 <= 0x80u )
  {
    v13 = 236;
    a5 = 4;
    v16 = 40;
    v15 = 2;
    v14 = 236;
    v12 = 239;
    v17 = 1;
    v18 = 1;
    v11 = 1;
    a6 = 0;
  }
  else if ( (uint8_t)a1 >= 0x8Au )
  {
    if ( (uint8_t)a1 <= 0x8Au )
    {
      v13 = 236;
      a5 = 4;
      v16 = 70;
      v15 = 2;
      v14 = 236;
      v12 = 239;
      a6 = 1;
      v17 = 0;
      v18 = 0;
    }
    else
    {
      if ( (_BYTE)a1 != 0x91 )
        goto LABEL_26;
      v13 = 95;
      a5 = 11;
      v16 = 10;
      v15 = 2;
      v14 = 96;
      v12 = 104;
      a6 = 1;
      v17 = 0;
      v18 = 0;
    }
    goto LABEL_25;
  }
LABEL_26:
  if ( a4 != v9 && a2 != a3 )
    LOBYTE(a1) = sub_13BEC4(v9, a2, a4, a3, v13, a5, v16, v15, v14, v12, a6, v17, v18, v11);
  return a1;
}
// B90EF: v10 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v13 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v16 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v15 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v14 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v12 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v17 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v18 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// B9299: v11 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B92A4) --------------------------------------------------------
int sub_B92A4( int a1, int a2)
{
  uint8_t v2; // al

  if ( a1 )
  {
    if ( a1 == 1 )
      a2 = dword_19F37C;
  }
  else
  {
    a2 = dword_19F378;
  }
  v2 = *(_BYTE *)(a2 + 45);
  if ( v2 < 0x80u )
  {
    if ( v2 < 0x49u )
      return 1;
    if ( v2 > 0x49u )
    {
      if ( v2 == 101 )
        return 100;
      return 1;
    }
    return 70;
  }
  if ( v2 <= 0x80u )
    return 20;
  if ( v2 == 0x8A )
    return 70;
  return 1;
}
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B92F8) --------------------------------------------------------
int sub_B92F8(int a1, int a2, int a3, int a4)
{
  char v5; // al
  uint8_t v6; // al
  int result; // eax

  v5 = *(_BYTE *)(a1 + 7);
  if ( v5 )
  {
    if ( v5 == 1 )
      a4 = dword_19F37C;
  }
  else
  {
    a4 = dword_19F378;
  }
  v6 = *(_BYTE *)(a4 + 45);
  if ( v6 < 0x80u )
  {
    if ( g_orion150 && v6 < 0x49u )   /* 1.50 B9330: jb loc_B9355 */
    {
      a3 = 12;
    }
    else if ( v6 >= 0x49u )
    {
      if ( v6 <= 0x49u )
      {
        a3 = 9;
      }
      else if ( v6 == 101 )
      {
        a3 = 1;
      }
    }
  }
  else if ( v6 <= 0x80u )
  {
    a3 = 19;
  }
  else if ( v6 >= 0x8Au )
  {
    if ( v6 <= 0x8Au )
    {
      a3 = 13;
    }
    else if ( v6 == 0x91 )
    {
      a3 = 12;
    }
  }
  result = PlaySoundEffect_147D7(a3);
  *(_DWORD *)(a1 + 17) = result;
  return result;
}
// 19F378: using guessed type int dword_19F378;
// 19F37C: using guessed type int dword_19F37C;


//----- (000B937B) --------------------------------------------------------
unsigned int sub_B937B()
{
  _BYTE *v0; // eax
  unsigned int result; // eax

  v0 = (_BYTE *)GetEString_CDF5C(12);
  result = AddHiddenField_11438B(0, 0, 639, 479, v0, 0);
  word_19F3A0 = result;
  return result;
}
// 19F3A0: using guessed type int16_t word_19F3A0;


//----- (000B93A8) --------------------------------------------------------
_DWORD *sub_B93A8()
{
  _DWORD *result; // eax

  result = LbxReloadNext_126B42((int)aColonyLbx, 6, mainPool_192ED4);
  dword_19F394 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19F394: using guessed type int dword_19F394;


//----- (000B93C7) --------------------------------------------------------
void sub_B93C7()
{
  ClearFields_11C2F0();
  sub_B937B();   /* wave 184: B93CF jmp B937E */
}


