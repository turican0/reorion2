#include "orion_common.h"

/* Adresni rozsah: 0x10278D - 0x10CDD8  (200 funkci) */

//----- (0010278D) --------------------------------------------------------
int sub_10278D( int a1, int a2, int a3)
{
  int v3; // ecx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (uint8_t*)players_197F98 + 3753 * a1;
  result = a2;
  *(_BYTE *)(v3 + a2 + 3671) &= 0xC0u;
  *(_BYTE *)(v3 + a2 + 3671) |= a3 & 0x3F;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (001027B5) --------------------------------------------------------
void sub_1027B5( int a1, int a2, int a3)
{
  uint8_t *v1;

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
  *(_BYTE *)(v1 + 3671) = (*(_BYTE *)(v1 + 3671) & 0x3F) | (uint8_t)(a3 << 6);   /* wave 184: 1027D7 jmp 1027AC */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (001027D9) --------------------------------------------------------
int sub_1027D9( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + a1;
  *(_BYTE *)(result + 3671) &= 0xC0u;
  *(_BYTE *)(result + 3671) |= a2 & 0x3F;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010280D) --------------------------------------------------------
void sub_10280D( int a1, int a2)
{
  uint8_t *v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + a1;
  *(_BYTE *)(v1 + 3671) = (*(_BYTE *)(v1 + 3671) & 0x3F) | (uint8_t)(a2 << 6);   /* wave 184: 10283B jmp 102804 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010283D) --------------------------------------------------------
int sub_10283D( int a1)
{
  int result; // eax

  result = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + currentPlayer_19999C;
  *(_BYTE *)(result + 3671) &= 0xC0u;
  *(_BYTE *)(result + 3671) |= a1 & 0x3F;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102872) --------------------------------------------------------
void sub_102872(int a1)
{
  uint8_t *v1; // eax

  v1 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + currentPlayer_19999C;
  *(_BYTE *)(v1 + 3671) = (*(_BYTE *)(v1 + 3671) & 0x3F) | (uint8_t)(a1 << 6);   /* wave 184: 1028A0 jmp 102868 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (001028A2) --------------------------------------------------------
int sub_1028A2( int a1, int a2)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a2 + (uint8_t*)players_197F98 + 3753 * a1;
  if ( (*(_BYTE *)(v2 + 3671) & 0x3F) == 0 )
    return 0;
  --*(_BYTE *)(v2 + 3671);
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (001028D5) --------------------------------------------------------
int sub_1028D5( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + a1;
  if ( (*(_BYTE *)(v1 + 3671) & 0x3F) == 0 )
    return 0;
  --*(_BYTE *)(v1 + 3671);
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00102912) --------------------------------------------------------
int sub_102912()
{
  int v0; // eax

  v0 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + currentPlayer_19999C;
  if ( (*(_BYTE *)(v0 + 3671) & 0x3F) == 0 )
    return 0;
  --*(_BYTE *)(v0 + 3671);
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010294B) --------------------------------------------------------
int sub_10294B( int a1, int a2)
{
  int v2; // eax
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 3753 * a1 + (uint8_t*)players_197F98 + (int16_t)a2;
  LOWORD(a2) = *(_BYTE *)(v2 + 3671) & 0x3F;
  v3 = a2 + 1;
  if ( (int16_t)v3 > 63 )
    return 0;
  *(_BYTE *)(v2 + 3671) = v3;
  return v3;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00102994) --------------------------------------------------------
int sub_102994()
{
  int v0; // edx
  int v1; // eax
  int v2; // edx

  v0 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
  v1 = v0 + currentPlayer_19999C;
  LOWORD(v0) = *(_BYTE *)(v1 + 3671) & 0x3F;
  v2 = v0 + 1;
  if ( (int16_t)v2 > 63 )
    return 0;
  *(_BYTE *)(v1 + 3671) = v2;
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (001029D1) --------------------------------------------------------
int16_t sub_1029D1(_WORD *a1)
{
  if ( (int16_t)(stardate_192FD8 + 30536) <= 350 )
  {
    *a1 = stardate_192FD8 + 30536;
    return 0;
  }
  else
  {
    *a1 = 350;
    return word_17D636;
  }
}
// 17D636: using guessed type int16_t word_17D636;
// 192FD8: using guessed type int stardate_192FD8;


//----- (001029FA) --------------------------------------------------------
void sub_1029FA(int a1)
{
  int16_t v2; // di
  int16_t i; // ax
  int v4; // ecx
  int16_t v5; // ax
  int16_t v6; // cx
  int16_t v7; // si
  int16_t v8; // si
  int16_t v9; // cx
  int16_t v10; // dx
  _WORD *v11; // ecx
  int16_t v12; // dx
  int16_t *v13; // eax
  int16_t v14; // cx
  int v15; // edx
  int v16; // eax
  int16_t v17; // si
  int v18; // edi
  int v19; // eax
  int16_t j; // [esp+4h] [ebp-8h]
  int16_t v21; // [esp+8h] [ebp-4h]

  if ( *(int16_t *)(a1 + 28) > 0 )
  {
    sub_117324(*(_WORD *)(a1 + 28));
    sub_117324(*(_WORD *)(a1 + 28) + 1);
  }
  *(_WORD *)(*(_DWORD *)a1 + 2 * *(int16_t *)(a1 + 8)) = 0;
  if ( !*(_WORD *)(a1 + 8) )
LABEL_70:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x102421 je epilog funkce */
  v2 = sub_113F8C();
  if ( v2 == *(_WORD *)(a1 + 28) && *(int16_t *)(a1 + 16) > 0 )
  {
    *(_WORD *)(a1 + 16) -= *(_WORD *)(a1 + 14);
    if ( *(int16_t *)(a1 + 16) < 0 )
      *(_WORD *)(a1 + 16) = 0;
    for ( i = *(_WORD *)(a1 + 16); (*(_BYTE *)(*(_DWORD *)a1 + 2 * i + 1) & 0x40) != 0 && i >= 0; --i )
      ;
    if ( i < 0 )
      goto LABEL_30;
  }
  else
  {
    if ( v2 != *(int16_t *)(a1 + 28) + 1 )
      goto LABEL_30;
    v4 = *(int16_t *)(a1 + 8);
    if ( *(int16_t *)(a1 + 18) >= v4 - 1 )
      goto LABEL_30;
    v5 = *(_WORD *)(a1 + 14) + *(_WORD *)(a1 + 16);
    if ( v5 + *(int16_t *)(a1 + 12) >= v4 )
    {
      v6 = *(_WORD *)(a1 + 8);
      v7 = *(_WORD *)(a1 + 22);
      do
      {
        if ( --v6 <= *(int16_t *)(a1 + 16) )
          break;
        v7 -= (*(_BYTE *)(*(_DWORD *)a1 + 2 * v6 + 1) & 0x40) != 0
            ? *(_WORD *)(a1 + 26)
            : *(_WORD *)(a1 + 24) + *(int16_t *)(a1 + 26) / 2;
      }
      while ( v7 >= *(int16_t *)(a1 + 20) );
      *(_WORD *)(a1 + 16) = v6 + 1;
    }
    else
    {
      *(_WORD *)(a1 + 16) = v5;
    }
    for ( i = *(_WORD *)(a1 + 16); (*(_BYTE *)(*(_DWORD *)a1 + 2 * i + 1) & 0x40) != 0; ++i )
      ;
    if ( i >= *(int16_t *)(a1 + 8) )
      goto LABEL_30;
  }
  *(_WORD *)(a1 + 16) = i;
LABEL_30:
  *(_WORD *)(intptr_t)*(uint32_t *)(a1 + 4) = *(_WORD *)(a1 + 20);
  v8 = 0;
  v9 = *(_WORD *)(a1 + 12);
  v21 = v9 + *(_WORD *)(a1 + 16);
  if ( v21 > *(int16_t *)(a1 + 8) )
    v21 = *(_WORD *)(a1 + 8) + 1;
  for ( j = *(_WORD *)(a1 + 16); j < v21; ++j )
  {
    if ( (*(_BYTE *)(*(_DWORD *)a1 + 2 * j + 1) & 0x40) != 0 )
    {
      v10 = *(_WORD *)(a1 + 26) + *(_WORD *)(2 * v8 + *(_DWORD *)(a1 + 4));
    }
    else
    {
      if ( v8 )
      {
        v11 = (_WORD *)(2 * v8 + *(_DWORD *)(a1 + 4));
        *v11 += *(int16_t *)(a1 + 26) / 2;
      }
      v9 = v8;
      v10 = *(_WORD *)(a1 + 24) + *(_WORD *)(*(_DWORD *)(a1 + 4) + 2 * v8);
    }
    *(_WORD *)(2 * ++v8 + *(_DWORD *)(a1 + 4)) = v10;
    if ( v10 > *(int16_t *)(a1 + 22) )
      break;
  }
  if ( v8 >= *(int16_t *)(a1 + 8) )
    v9 = *(_WORD *)(a1 + 8);
  if ( v9 > 0 )
    --v9;
  if ( !v2 )
    v2 = (uint16_t)GetHoverField_114177();
  if ( v2 == *(int16_t *)(a1 + 28) + 2 && *(int16_t *)(a1 + 10) >= 0 )
  {
    v12 = GetMouseY_123AE7();
    for ( *(_WORD *)(a1 + 10) = 0; v9 > *(int16_t *)(a1 + 10); ++*(_WORD *)(a1 + 10) )
    {
      v13 = (int16_t *)(2 * *(int16_t *)(a1 + 10) + *(_DWORD *)(a1 + 4));
      if ( v12 >= *v13 && v12 < v13[1] )
        break;
    }
    *(_WORD *)(a1 + 10) += *(_WORD *)(a1 + 16);
  }
  v14 = *(_WORD *)(a1 + 16) + v9;
  *(_WORD *)(a1 + 18) = v14;
  if ( *(int16_t *)(a1 + 10) >= 0 )
  {
    v15 = *(int16_t *)(a1 + 10);
    v16 = 2 * v15 + *(_DWORD *)a1;
    if ( (*(_BYTE *)(v16 + 1) & 0x40) == 0 && (*(_BYTE *)(v16 + 3) & 0x40) != 0 && v15 + 1 <= v14 )
      ++*(_WORD *)(a1 + 10);
  }
  v17 = *(_WORD *)(a1 + 16);
  v18 = 0;
  while ( v17 <= v14 )
  {
    v19 = 2 * (int16_t)v18++;
    VCALL(a1 + 30, void (*)(_DWORD, _DWORD))(v17++, *(int16_t *)(*(_DWORD *)(a1 + 4) + v19));
  }
  if ( *(int16_t *)(a1 + 28) > 0 )
  {
    if ( *(_WORD *)(a1 + 16) )
      sub_1173DC(*(_WORD *)(a1 + 28));
    if ( *(int16_t *)(a1 + 18) < *(int16_t *)(a1 + 8) - 1 )
      sub_1173DC(*(_WORD *)(a1 + 28) + 1);
  }
  if ( *(int16_t *)(a1 + 10) < 0 )
    *(_WORD *)(a1 + 10) = 0;
  goto LABEL_70;
}


//----- (00102CDF) --------------------------------------------------------
int ResetPaletteDarkness_102CDF()
{
  SetPaletteDarkness_132C80(100);
  return ClearPaletteChanged_131922(0, 255);
}


//----- (00102CF9) --------------------------------------------------------
int16_t sub_102CF9()
{
  int16_t result; // ax
  int16_t v1; // dx
  int16_t v2; // bx

  result = GetFieldCount_113E65();
  v1 = 1;
  v2 = result - 1;
  while ( v1 <= v2 )
    result = (uint16_t)sub_117324(v1++);
  return result;
}


//----- (00102D1B) --------------------------------------------------------
int16_t sub_102D1B()
{
  int16_t result; // ax
  int16_t v1; // dx
  int16_t v2; // bx

  result = GetFieldCount_113E65();
  v1 = 1;
  v2 = result - 1;
  while ( v1 <= v2 )
    result = sub_1173DC(v1++);
  return result;
}


//----- (00102D3D) --------------------------------------------------------
char *sub_102D3D(char *result)
{
  int16_t v1; // bx
  int16_t v2; // dx
  int16_t v3; // cx
  int16_t i; // dx

  v1 = (int16_t)result;
  if ( (int16_t)result >= 1 )
  {
    v2 = 1;
    v3 = (int16_t)result;
    while ( v2 <= v3 )
      sub_1173DC(v2++);
    result = (char *)sub_11E718();
    for ( i = 1; i <= v1; ++i )
      result = sub_117324(i);
  }
  return result;
}


//----- (00102D7D) --------------------------------------------------------
char *sub_102D7D(char *result, int a2)
{
  int16_t i; // dx

  for ( i = (int16_t)result; i <= a2; ++i )
    result = sub_117324(i);
  return result;
}


//----- (00102D94) --------------------------------------------------------
int16_t sub_102D94( int result, int a2)
{
  int16_t i; // dx

  for ( i = result; i <= a2; ++i )
    result = sub_1173DC(i);
  return result;
}


//----- (00102DAB) --------------------------------------------------------
void PrintTextShrinkToFit_102DAB( int a1, int a2, int a3, int a4, int a5, unsigned int a6, int a7)
{
  uint16_t v8; // [esp+4h] [ebp-1Ch]
  int16_t v9; // [esp+8h] [ebp-18h]
  int16_t v10; // [esp+Ch] [ebp-14h]
  int16_t v11; // [esp+10h] [ebp-10h]
  int v12 = 0; // [esp+14h] [ebp-Ch]
  char v13; // [esp+18h] [ebp-8h]
  char v14; // [esp+1Ch] [ebp-4h]

  a7 = (int8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  v14 = 0;
  if ( (int16_t)GetStringWidth_12066F(a3) <= a4 )
  {
    sub_1035AF(a1, a2, a4, a3, a6, 1, a5);
  }
  else
  {
    v13 = byte_1B3EC8;
    v10 = fontCharSpacing_1B3EA6;
    v9 = HIWORD(fontIndex_1B61E4);
    LOWORD(v12) = 0;
    v11 = fontEffect_1B3E86;
    v8 = GetFontHeight_122259();
    while ( 1 )
    {
      while ( (uint8_t)byte_1B3EC8 > (uint8_t)byte_183684[SHIWORD(fontIndex_1B61E4)]
           && (int16_t)GetStringWidth_12066F(a3) > a4 )
        --byte_1B3EC8;
      while ( (int16_t)GetStringWidth_12066F(a3) > a4 && fontCharSpacing_1B3EA6 > 1 )
        --fontCharSpacing_1B3EA6;
      if ( (int16_t)GetStringWidth_12066F(a3) <= a4 || SHIWORD(fontIndex_1B61E4) <= 0 )
        break;
      SetFontStyle_120BB5(SHIWORD(fontIndex_1B61E4) - 1, (int)fontColors1_1B3E88);
      if ( a7 )
        v12 = (v8 - GetFontHeight_122259()) / 2;
      v14 = 1;
    }
    fontEffect_1B3E86 = v11;
    sub_1035AF(a1, v12 + a2, a4, a3, a6, 1, a5);
    byte_1B3EC8 = v13;
    fontCharSpacing_1B3EA6 = v10;
    if ( v14 )
    {
      SetFontStyle_120BB5(v9, (int)byte_1B3E7C);
      fontEffect_1B3E86 = v11;
    }
  }
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B3EC8: using guessed type char byte_1B3EC8;
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (00102F10) --------------------------------------------------------
void PrintShrinkToFit_102F10( int a1, int a2, int a3, int a4)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  PrintTextShrinkToFit_102DAB(a1, a2, a3, a4, 0, 0, 1);
}


//----- (00102F4F) --------------------------------------------------------
void PrintShrinkToFitCentered_102F4F( int a1, int a2, int a3, int a4)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  PrintTextShrinkToFit_102DAB(a1 - a4 / 2, a2, a3, a4, 0, 2u, 1);
}


//----- (00102F78) --------------------------------------------------------
void PrintShrinkToFitCenteredEx_102F78( int a1, int a2, int a3, int a4, int a5)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  PrintTextShrinkToFit_102DAB(a1 - a4 / 2, a2, a3, a4, a5, 2u, 1);
}


//----- (00102FA8) --------------------------------------------------------
/* PORT (vlna 130): thunk. asm 0x102FA8: `push 1 / push 2 / jmp loc_102F14`,
   tedy stejne telo jako PrintShrinkToFit_102F10, jen s jinymi zasobnikovymi argumenty
   (posledni push je prvni zasobnikovy argument -> a5=0, a6=2, a7=1).
   IDA z nej udelala JUMPOUT, v portu NO-OP, a vsech pet volajicich prislo
   i o ctyri registrove argumenty. */
void PrintShrinkToFitAlign2_102FA8( int a1, int a2, int a3, int a4)
{
  PrintTextShrinkToFit_102DAB(a1, a2, a3, a4, 0, 2u, 1);
}


//----- (00102FD8) --------------------------------------------------------
// PORT (vlna 61): REKONSTRUOVANO Z ASM (IDA to vzdalo: "call analysis failed
// (funcsize=111)"). Tohle je vypis textu do obdelniku se ZMENSOVANIM, dokud se
// text nevejde na vysku - prave jim se kresli popisky v rameccich obrazovky
// NEW GAME (DIFFICULTY / GALAXY SIZE / ...), ktere do ted zustavaly prazdne.
//
// Registrove argumenty (asm: `push eax` -> var_28, `mov edi, edx`,
// `mov esi, ecx`, `mov ecx, [ebp+arg_0]`):
//   eax = x, edx = svisly stred, ebx = sirka, ecx = max. vyska,
//   arg_0 = retezec, arg_4 = word, arg_8, arg_C = jiny kreslic, arg_10 = centrovat
//
// Postup: zmeri vysku textu pres [var_24] (= MeasureTextHeightAlt_103CAF kdyz arg_C != 0, jinak
// MeasureTextHeight_103952) a dokud se nevejde, postupne zmensuje rozestup radku
// (byte_1B3EC8), pak word_1B3EA4 a nakonec sahne po mensim fontu
// (SetFontStyle_120BB5). Nakonec vykresli a vsechny zmenene globaly vrati zpet.
/* wave 183: current font = `word ptr dword_1AE1E4+2` (C 0x1B61E6), not dword_1B61E8 (text x) */
#define CUR_FONT_102FD8 (*(int16_t *)(dseg + 0x3E1E6))
int PrintFittedText_102FD8(int x, int centerY, int width, int maxHeight,
               int str, int a_word, int a8, int useAlt, int centerVert)
{
  a_word = (int16_t)a_word;   /* wave 185: the stack word arg_4 is read as a word */
  useAlt = (int8_t)useAlt;   /* wave 185: the stack byte arg_C is read as a byte */
  centerVert = (int8_t)centerVert;   /* wave 185: the stack byte arg_10 is read as a byte */
  x = (int16_t)x;   /* eax spilled to var_28 (word ptr): read as a word */
  const char savedSpacing = byte_1B3EC8;      /* var_8  */
  const int16_t savedEA6 = fontCharSpacing_1B3EA6;       /* var_20 */
  const int16_t savedEA4 = word_1B3EA4;       /* var_1C */
  const int16_t savedFont = CUR_FONT_102FD8; /* var_14 */
  const int16_t savedE86 = fontEffect_1B3E86;       /* var_18 */
  int fontChanged = 0;                        /* var_C  */
  int measured = 0;                           /* var_10 */
  int y = centerY;                            /* edi    */
  int fits;                                   /* var_4  */


  do
  {
    measured = useAlt ? MeasureTextHeightAlt_103CAF((int16_t)width, str) : MeasureTextHeight_103952((int16_t)width, str, 0);
    if ( (int16_t)measured <= (int16_t)maxHeight )
      break;
    fits = 1;
    /* 1) zmensuj rozestup radku, dokud je vetsi nez minimum pro dany font */
    while ( 1 )
    {
      measured = useAlt ? MeasureTextHeightAlt_103CAF((int16_t)width, str) : MeasureTextHeight_103952((int16_t)width, str, 0);
      if ( (int16_t)measured <= (int16_t)maxHeight )
        break;
      if ( (uint8_t)byte_1B3EC8 <= (uint8_t)byte_183684[CUR_FONT_102FD8] )
        break;
      fits = 0;
      --byte_1B3EC8;
    }
    /* 2) pak word_1B3EA4, ale nikdy pod 2 */
    while ( 1 )
    {
      measured = useAlt ? MeasureTextHeightAlt_103CAF((int16_t)width, str) : MeasureTextHeight_103952((int16_t)width, str, 0);
      if ( (int16_t)measured <= (int16_t)maxHeight || word_1B3EA4 <= 2 )
        break;
      fits = 0;
      --word_1B3EA4;
    }
    /* 3) a nakonec o font niz */
    measured = useAlt ? MeasureTextHeightAlt_103CAF((int16_t)width, str) : MeasureTextHeight_103952((int16_t)width, str, 0);
    if ( (int16_t)measured > (int16_t)maxHeight && CUR_FONT_102FD8 > 0 )
    {
      fontChanged = 1;
      fits = 0;
      SetFontStyle_120BB5(CUR_FONT_102FD8 - 1, (int)fontColors1_1B3E88);
    }
  }
  while ( !fits );

  if ( centerVert )
    y = (int16_t)y - (int16_t)measured / 2;   /* asm: cdq / sub eax,edx / sar eax,1 */

  if ( useAlt )
    /* PORT (vlna 121): a3 je SIRKA (ebx) a a4 RETEZEC (ecx) - stejne jako
       u merici dvojcete MeasureTextHeightAlt_103CAF, ktere uz to poradi melo spravne
       (`movsx ebx, ax` = sirka, `mov ecx, edx` = retezec). Prohozene to
       znamenalo, ze PrintWrappedTextAlt_103D53 dostala do kontroly `a3 < 10 || a3 > 640`
       ukazatel na retezec, vyskocila hned na zacatku a NIC NENAKRESLILA -
       tise, bez padu. Timhle mizel nazev kolonie i cely spodni panel
       na obrazovce COLONIES.
       POZOR: druha vetev (PrintWrappedText_10370A) ma poradi OPACNE (a3=ecx=retezec,
       a4=ebx=sirka) - to neni preklep, ma jinou konvenci. */
    sub_103BE2((int16_t)x, (int16_t)y, (int16_t)width, str, (int16_t)a_word, a8);
  else
    PrintWrappedText_10370A((int16_t)x, (int16_t)y, str, (int16_t)width, (int16_t)a_word, 1, a8);

  byte_1B3EC8 = savedSpacing;
  fontCharSpacing_1B3EA6 = savedEA6;
  word_1B3EA4 = savedEA4;
  if ( fontChanged )
  {
    SetFontStyle_120BB5(savedFont, (int)byte_1B3E7C);
    fontEffect_1B3E86 = savedE86;
  }
  return measured;
}


//----- (0010315D) --------------------------------------------------------
// PORT (vlna 61): asm predava jeste eax = x, edx = y, ebx = sirka, ecx = vyska.
// Volajici tehle obalky je v portu nepredavaji (stejny deficit, jaky mela do
// ted i sub_1031C6), takze sem jdou nuly - PrintWrappedText_10370A takovou sirku odmitne
// a nevykresli nic, presne jako dosud. Doplnit az podle konkretni obrazovky.
/* PORT (vlna 122): ctyri registrove argumenty (eax=x, edx=y, ebx=sirka,
   ecx=vyska) IDA zahodila a nechala tu same nuly. Se sirkou 0 vyskoci
   PrintWrappedText_10370A hned na kontrole `a4 < 10`, takze VSECHEN text kresleny pres
   tuhle obalku tise mizel - napr. nazev planety na obrazovce PLANETS.
   Stejny tvar uz ma sub_1031AA/sub_1031C6. */
int sub_10315D(int x, int y, int w, int h, int str, int a_word)
{
  a_word = (int16_t)a_word;   /* wave 185: the stack word arg_4 is read as a word */
  return PrintFittedText_102FD8((int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h,
                    str, a_word, 0, 0, 0);
}
// 102FD8: using guessed type _DWORD PrintFittedText_102FD8(_DWORD, int16_t, _DWORD, char, char);


//----- (00103183) --------------------------------------------------------
// vlna 61: viz poznamka u sub_10315D.
int sub_103183(int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  return PrintFittedText_102FD8(0, 0, 0, 0, a1, a2, a3, 0, 0);
}
// 102FD8: using guessed type _DWORD PrintFittedText_102FD8(_DWORD, int16_t, _DWORD, char, char);


//----- (001031AA) --------------------------------------------------------
// PORT (vlna 95): PRAZDNY PAHYL s NO-OP `JUMPOUT(0x103169)` - tataz trida
// jako `GetPlanetNameRaw_77B42` (vlna 89) a `ScaleFromMapScale_7927F` (vlna 89k). V asm to neni cizi
// kod, ale SKOK DO TELA `sub_10315D`; lisi se jen tim, ze pushuje 1 misto 0
// (= `useAlt`, tedy mereni pres MeasureTextHeightAlt_103CAF misto MeasureTextHeight_103952):
//
//   sub_1031AA: push esi / push ebp / mov ebp, esp
//               push 0 / movsx esi, [ebp+arg_4] / push 1
//               jmp short loc_103169   ; sdilene telo sub_10315D:
//                 movsx ecx,cx / push 0 / movsx ebx,bx / push esi
//                 movsx edx,dx / push [ebp+arg_0] / cwde / call PrintFittedText_102FD8
//
// Ma tedy CTYRI REGISTROVE argumenty (eax=x, edx=y, ebx=sirka, ecx=vyska),
// ktere IDA zahodila - stejny deficit, jaky mela sub_1031C6 pred vlnou 61.
// Do vlny 95 tahle funkce v portu NEDELALA VUBEC NIC, takze se nekreslil
// popis kolonie ani dalsi texty v okenkach.
int sub_1031AA(int x, int y, int w, int h, int str, int a_word)
{
  a_word = (int16_t)a_word;   /* wave 185: the stack word arg_4 is read as a word */
  return PrintFittedText_102FD8((int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h,
                    str, a_word, 0, 1, 0);
}


//----- (001031B8) --------------------------------------------------------
int sub_1031B8(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_4 is read as a word */
  /* wave 184: 1031C4 jmp 10318F - push 0, push 1, then arg_8, arg_4, arg_0 */
  return PrintFittedText_102FD8((int16_t)a1, (int16_t)a2, (int16_t)a3, (int16_t)a4, a5, (int16_t)a6, a7, 1, 0);
}


//----- (001031C6) --------------------------------------------------------
// PORT (vlna 61): doplneny REGISTROVE argumenty, ktere dekompilat zahodil.
// asm: `mov edi, eax` (x), `mov esi, edx` (y), `movsx ebx, bx` (sirka),
// `movsx ecx, cx` (vyska); pak `eax = ecx/2 + esi` = svisly stred obdelniku,
// a teprve to jde do PrintFittedText_102FD8 jako edx. Stack: arg_0 = retezec, arg_4 = word,
// dal 0, 0, 1 (= centrovat svisle).
// Bez tohohle se popisky v rameccich NEW GAME nekreslily vubec.
int sub_1031C6(int x, int y, int w, int h, int str, int a_word)
{
  a_word = (int16_t)a_word;   /* wave 185: the stack word arg_4 is read as a word */
  w = (int16_t)w;   /* wave 185: the original reads only the low word */
  h = (int16_t)h;   /* wave 185: the original reads only the low word */
  x = (int16_t)x;   /* wave 185: the original reads only the low word */
  return PrintFittedText_102FD8((int16_t)x, (int16_t)((int16_t)y + (int16_t)h / 2),
                    (int16_t)w, (int16_t)h, str, a_word, 0, 0, 1);
}
// 102FD8: using guessed type _DWORD PrintFittedText_102FD8(_DWORD, int16_t, _DWORD, char, char);


//----- (00103200) --------------------------------------------------------
// vlna 61: viz poznamka u sub_10315D (tady navic svisle centrovani).
void sub_103200(int a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 185: the stack word arg_4 is read as a word */
  PrintFittedText_102FD8(0, 0, 0, 0, a1, a2, a3, 0, 1);
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x103235 je epilog funkce */
}
// 102FD8: using guessed type _DWORD PrintFittedText_102FD8(_DWORD, int16_t, _DWORD, char, char);


//----- (0010323B) --------------------------------------------------------
/* PORT (vlna 121): `JUMPOUT(0x1031D3)` byl NO-OP, takze KAZDY text kresleny
   pres tuhle obalku mizel (na COLONIES chybel nazev kolonie i cely spodni
   panel). `loc_1031D3` je spolecny ocas `sub_1031C6`; sub_10323B do nej skace
   po `push 1 / push 1`, tedy s a8=1, a9=1 (sub_1031C6 tam jde s 0/1).

   Ctyri registrove argumenty (eax=x, edx=y, ebx=sirka, ecx=vyska) IDA
   zahodila - v hlavicce zbyly jen dva zasobnikove. Doplneny podle asm,
   stejnym tvarem, jaky uz ma sub_1031C6: svisle se centruje pres y + h/2. */
void sub_10323B(int x, int y, int w, int h, int str, int a6)
{
  PrintFittedText_102FD8((int16_t)x, (int16_t)((int16_t)y + (int16_t)h / 2),
             (int16_t)w, (int16_t)h, str, a6, 0, 1, 1);
}


//----- (0010324A) --------------------------------------------------------
int sub_10324A(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  /* wave 184: 103257 jmp 10320D - push 1, push 1; y = y + h / 2 */
  return PrintFittedText_102FD8((int16_t)a1, (int16_t)((int16_t)a2 + (int16_t)a4 / 2), (int16_t)a3, (int16_t)a4, a5, (int16_t)a6, a7, 1, 1);
}


//----- (00103259) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - centred text: PrintWrappedText_10370A first only measures
   (eax = edx = 0), then x = a2 - (textBlockHeight_1ACEB8 - word_1B3EA0) / 2, at least 0 */
int sub_103259(int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // [var_8]
  int v7;     // esi

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v6 = word_1B3EA0;
  /* a3 = ebx = width, a4 = ecx = text; PrintWrappedText_10370A takes (x, y, text = ecx, width = ebx) */
  PrintWrappedText_10370A(0, 0, a4, (int16_t)a3, 0, 0, 0);
  v7 = (int16_t)a2 - ((int16_t)textBlockHeight_1ACEB8 - v6) / 2;   /* 10328D sub / cdq / sar */
  if ( (int16_t)v7 < 0 )
    v7 = 0;
  return PrintWrappedText_10370A((int16_t)a1, (int16_t)v7, a4, (int16_t)a3, 2, 1, a5);
}


//----- (001032D8) --------------------------------------------------------
/* wave 184: 1032DB push [arg_0] - eax, edx, ebx, ecx and one stack argument go on */
int sub_1032D8(int a1, int a2, int a3, int a4, int a5)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  return sub_103259((int16_t)a1, (int16_t)a2, (int16_t)a3, a4, a5);
}


//----- (001032FB) --------------------------------------------------------
int sub_1032FB(int result)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (int16_t)result >= 75 )
    result += 129;
  return result;
}


//----- (00103313) --------------------------------------------------------
int CopyFile_103313(int a1, int a2)
{
  int v1; // eax
  int v2; // esi
  int64_t v3; // rax
  int64_t v4; // rax
  int v5; // edi
  int v6; // eax
  int64_t v7; // rax
  char *v9; // [esp+0h] [ebp-1012h]
  char *v10; // [esp+4h] [ebp-100Eh]
  _BYTE v11[4096]; // [esp+8h] [ebp-100Ah] BYREF
  char v12[128]; // [esp+1008h] [ebp-Ah] BYREF
  int v13; // [esp+1088h] [ebp+76h]
  int v14; // [esp+108Ch] [ebp+7Ah]
  int v15; // [esp+1090h] [ebp+7Eh]

  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  v9 = (char *)(intptr_t)a2;   /* wave 184: the target name, spilled by `push edx` (var_1094) */
  v14 = fopen(a1, aRb);
  v1 = fopen(v9, "wb");   /* wave 184: 1032D mov edx, offset aWb_9 */
  v2 = v1;
  if ( !v14 )
  {
    v3 = sprintf(v12, "Could not open %s", v10);
    ExitWithMessage_126487(v12, SHIDWORD(v3));
  }
  if ( !v1 )
  {
    v4 = sprintf(v12, "Could not open %s", v9);
    ExitWithMessage_126487(v12, SHIDWORD(v4));
  }
  v15 = 0;
  do
  {
    v5 = fread(v11, 1, 4096, v14);
    v13 = v5;
    ServiceAudioTick_FE8BE(v5, 1, 4096, (int16_t *)v5);
    v6 = fwrite(v11, 1, v5, v2);
    v15 += v5;
    if ( v5 != v6 )
    {
      v7 = sprintf(v12, "Error copying %s to %s (bytes: %i)", v10, v9, v15);
      ExitWithMessage_126487(v12, SHIDWORD(v7));
    }
  }
  while ( v13 == 4096 );
  fflush(v2);
  fclose(v2);
  return fclose(v14);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 129FE9: using guessed type int fflush(_DWORD);


//----- (00103421) --------------------------------------------------------
/* wave 182: common tail loc_103428..loc_1034BB - "SR_R<race>_<kind>.LBX" of
   a player, falling back to the "SR_R?_<kind>.LBX" name. */
static char *ScientistLbx_103428(int a1, const char *a2, char *a3)
{
  char v3[128]; // [ebp-0B4h]
  _BYTE v4[52]; // [ebp-34h]

  sprintf(byte_1ACE98, a2, *(uint8_t *)(3753 * (int16_t)a1 + (uint8_t*)players_197F98 + 37));
  if ( !FindMoxSetPath_1114D7((_BYTE *)byte_1ACE98, v4) )
  {
    if ( FindMoxSetPath_1114D7((_BYTE *)a3, v4) )
      DeleteFile_1117BF((int)(intptr_t)v4);
    strcpy(v3, byte_184544);
    strcat(v3, byte_1ACE98);
    CopyFile_103313((int)(intptr_t)v3, (int)(intptr_t)byte_1ACE98);   /* 1034B3: eax = source, edx = byte_1A4E98 */
  }
  return byte_1ACE98;
}

_BYTE *sub_103421()
{
  return (_BYTE *)ScientistLbx_103428(currentPlayer_19999C, "SR_R%x_SC.LBX", aSrRScLbx);
}

/* wave 182: entry loc_103428 with the player in eax (ShowTechCaptured_10D167) */
char *sub_103428(int a1)
{
  return ScientistLbx_103428(a1, "SR_R%x_SC.LBX", aSrRScLbx);
}


//----- (001034CB) --------------------------------------------------------
char *GetSpyReportLbxName_1034CB()
{
  return ScientistLbx_103428(currentPlayer_19999C, "SR_R%x_SP.LBX", aSrRSpLbx);
}


//----- (00103521) --------------------------------------------------------
char *GetTheftReportLbxName_103521()
{
  return ScientistLbx_103428(currentPlayer_19999C, "SR_R%x_TR.LBX", aSrRTrLbx);
}


//----- (001035AF) --------------------------------------------------------
void sub_1035AF( int a1, int a2, int a3, int a4, unsigned int a5, int a6, int a7)
{
  uint16_t v9; // cx
  uint16_t v10; // ax
  int v11; // ecx
  char *v12; // edi
  _BOOL1 v13; // zf
  int16_t v14; // ax
  int16_t v15; // [esp+0h] [ebp-8h]

  a6 = (int8_t)a6;   /* wave 185: the stack byte arg_4 is read as a byte */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v9 = a5;
  if ( a3 >= 10 && a3 <= 640 && (uint16_t)a1 < 0x280u && (uint16_t)a2 < 0x1E0u && a4 )
  {
    v15 = GetStringWidth_12066F(a4);
    if ( a5 == 1 || a5 == 3 )
      v15 = a3;
    if ( a6 )
    {
      if ( a7 )
        HIBYTE(v9) = BYTE1(a5) | 8;
      v10 = v9;
      v11 = 9;
      v12 = byte_10357B;   /* vlna 65: uz je to pole, ne jeden bajt */
      do
      {
        if ( !v11 )
          break;
        v13 = *(_WORD *)v12 == v10;
        v12 += 2;
        --v11;
      }
      while ( !v13 );
      v14 = a1 + a3 - 1;
      switch ( v11 )
      {
        case 0:
          break;
        case 1:
          Print_1212B3(a1, a2, a4);
          break;
        case 2:
          PrintRight_1210B7(v14, a2, a4);
          break;
        case 3:
          PrintCentered_1210FD(a1 + a3 / 2, a2, a4);
          break;
        case 4:
          sub_12126B(a1, a2, a4, a3);
          break;
        case 5:
          PrintToBitmap_122A6E(a1, a2, a4, a7);
          break;
        case 6:
          PrintToBitmapRight_12297B(v14, a2, a4, a7);
          break;
        case 7:
          PrintToBitmapCentered_1229C5(a1 + a3 / 2, a2, a4, a7);
          break;
        case 8:
          sub_122A1F(a1, a2, a4, a3, a7);
          break;
      }
    }
    if ( v15 > (int)(uint16_t)textBlockWidth_1ACEBA )
      textBlockWidth_1ACEBA = v15;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x102F0A je epilog funkce */
}
// 10357B: using guessed type char byte_10357B;
// 1ACEBA: using guessed type int16_t textBlockWidth_1ACEBA;


//----- (0010370A) --------------------------------------------------------
// PORT (vlna 61): signatura orezana na SKUTECNE argumenty. IDA jich vyrobila
// 36 - funkce ma `enter 0D8h, 0` a hned za tim `sub ebp, 76h`, takze si
// dekompilator vylozil posunuty ramec jako dlouhou radu parametru. Telo z nich
// pouziva jen a1..a4 a a34..a36; a5..a33 se nikde necetly.
// Registrove argumenty podle vlastnich vstupnich kontrol funkce
// (`cmp bx, 0Ah` / `cmp bx, 280h`, eax < 640, edx < 480, `!ecx`):
//   result = x (eax), a2 = y (edx), a3 = retezec (ecx), a4 = sirka (ebx).
// a34/a35/a36 jsou TRI ZASOBNIKOVE ARGUMENTY v poradi, v jakem je volajici
// pushuji. Vlna 65: telo je puvodne cetlo pres posunute pohledy
// (`HIWORD(a34)`, `SBYTE2(a35)`, `*(int *)((char *)&a36 + 2)`) - IDA je
// pojmenovala podle POSUNUTEHO ramce (`sub ebp, 76h`), takze kazdy z nich
// mir� o 2 bajty vedle. Podle asm volani sub_1035AF jsou to
// `arg_76` (word), `arg_7A` (byte) a `arg_7E` (dword) = 1./2./3. argument
// na zasobniku ([ebp+10h/14h/18h], protoze pred `enter` jsou push esi/edi).
int PrintWrappedText_10370A(
        int result, unsigned int a2,
        int a3, int a4,
        int a34,
        int a35,
        int a36)
{
  int v36; // esi
  int v37; // eax
  uint16_t v38; // bx
  char v39; // dh
  uint8_t v40; // dl
  uint16_t v41; // bx
  int v42; // ecx
  int v43; // ecx
  int v44 = 0; // eax
  int v45 = 0; // eax
  int v46; // [esp+66h] [ebp-72h]
  int16_t v47; // [esp+6Ah] [ebp-6Eh]
  int v48; // [esp+6Eh] [ebp-6Ah]
  int16_t v49; // [esp+72h] [ebp-66h]
  _BYTE v51[200]; // [esp+76h] [ebp-62h] BYREF   /* wave 183: grown to the stack slot (was [98]) */
  int16_t v52; // [esp+13Eh] [ebp+66h]
  int v53; // [esp+142h] [ebp+6Ah]
  int v54; // [esp+146h] [ebp+6Eh]
  int v55; // [esp+14Ah] [ebp+72h]

  v47 = a4;   /* wave 181: v47 saved by the prologue (push ebx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v49 = result;   /* wave 181: v49 saved by the prologue (push eax) */
  if ( a4 < 10 || a4 > 640 || (uint16_t)result >= 0x280u || a2 >= 0x1E0u || !a3 )
    return result;
  // PORT (vlna 61): v46/v47/v48/v49 nechala IDA NEINICIALIZOVANE - jsou to
  // pritom SPILLNUTE registrove argumenty. asm dela `enter 0D8h, 0`, pak
  // `push eax / push edx / push ebx / push ecx` a teprve potom `sub ebp, 76h`,
  // takze ty ctyri hodnoty lezi na [ebp'-66h/-6Ah/-6Eh/-72h] - presne tam, kam
  // dekompilator umistil v49/v48/v47/v46, jen uz nepoznal, ze se tam neco
  // ulozilo. Bez tohohle se cetl text z adresy 0 (pad hned pri vstupu do
  // NEW GAME, jakmile se retez kresleni popisku poprve propojil).
  v46 = a3;                 /* push ecx - retezec */
  v47 = (int16_t)a4;        /* push ebx - sirka   */
  v48 = a2;                 /* push edx - y       */
  v49 = (int16_t)result;    /* push eax - x       */
  textBlockWidth_1ACEBA = 0;
  v36 = 0;
  v37 = 0;
  v38 = 0;
  v39 = 0;
  v54 = v48;
  v55 = 0;
  v53 = 0;
  v52 = 479 - word_1B3EA0;
  while ( 1 )
  {
    v40 = *(_BYTE *)(v46 + (int16_t)v36);
    if ( !v40 )
      break;
    if ( v40 == 9 )
      v40 = 32;
    if ( v40 == 32 || v40 == 8 && v47 >= (uint8_t)byte_1B3ED5 + v38 )
    {
      v39 = v40;
      v55 = v36;
      v53 = v37;
    }
    if ( v40 == 13 || v40 == 10 )
    {
      v39 = 13;
      goto LABEL_25;
    }
    if ( v40 < 0x20u )
    {
      ++v36;
    }
    else
    {
      v41 = (uint8_t)byte_1B3EA8[v40] + v38;
      if ( v40 == 32 || v41 <= v47 )
      {
        v42 = (int16_t)v37;
        ++v36;
        v38 = fontCharSpacing_1B3EA6 + v41;
        ++v37;
        v51[v42] = v40;
      }
      else
      {
        if ( (_WORD)v53 )
          v37 = v53;
        if ( (_WORD)v55 )
          v36 = v55;
LABEL_25:
        while ( v51[(int16_t)v37 - 1] == 32 && (int16_t)v37 > 1 )
          --v37;
        if ( (int16_t)v37 > 0 || v39 == 13 )
        {
          if ( v39 == 8 )
          {
            v43 = (int16_t)v37;
            LOWORD(v37) = v37 + 1;
            v51[v43] = 45;
          }
          else
          {
            ++v36;
          }
          v51[(int16_t)v37] = 0;
    sub_1035AF(v49, v54, v47, (int)v51, (int16_t)a34, (uint8_t)a35, a36);
          LOWORD(v44) = fontLineSpacing_1B3EA2;
          v54 += v44;
          v37 = 0;
          if ( (int16_t)v54 > v52 )
            break;
        }
        v38 = 0;
        v39 = 0;
        v55 = 0;
        v53 = 0;
      }
    }
  }
  v51[(int16_t)v37] = 0;
  if ( (_WORD)v37 )
  {
    // vlna 65: asm `cmp word ptr [ebp+arg_76], 3 / mov [ebp+arg_76], 0`
    if ( (int16_t)a34 == 3 )
      a34 = 0;
    sub_1035AF(v49, v54, v47, (int)v51, (int16_t)a34, (uint8_t)a35, a36);
  }
  HIWORD(v45) = HIWORD(v54);
  LOWORD(v45) = word_1B3EA0 + v54;
  result = v45 - v48;
  textBlockHeight_1ACEB8 = result;
  return result;
}
// 103851: conditional instruction was optimized away because dh.1 is in (==0|==D|==20)
// 10376F: v48 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1ACEB8: using guessed type int16_t textBlockHeight_1ACEB8;
// 1ACEBA: using guessed type int16_t textBlockWidth_1ACEBA;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B3ED5: using guessed type char byte_1B3ED5;


//----- (00103915) --------------------------------------------------------
// PORT (vlna 73): REKONSTRUOVANO Z ASM (IDA to vzdalo: "call analysis failed").
// Vykresli retezec pres PrintWrappedText_10370A. Watcom registrove argumenty IDA zahodila,
// videla jen zasobnikovy `a1`; asm je:
//   push 0 / movsx esi, [ebp+arg_0] / push 1 / movsx ebx, bx / push esi
//   movsx edx, dx / cwde / call PrintWrappedText_10370A / retn 4
// Registrove argumenty PrintWrappedText_10370A jsou (eax = x, edx = y, ecx = retezec,
// ebx = sirka) - stejne jako u sesterske MeasureTextHeight_103952 (vlna 61). Zasobnikove
// argumenty jdou v poradi "posledni push = prvni argument", tedy (a1, 1, 0).
// Sesterska sub_103933 se lisi jen tim, ze misto 0 posila svuj druhy parametr.
int PrintWrappedTextEx_103915(int a1, int x, int y, int str, int w)
{
  w = (int16_t)w;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  x = (int16_t)x;   /* wave 185: the original reads only the low word */
  y = (int16_t)y;   /* wave 185: the original reads only the low word */
  return PrintWrappedText_10370A((int16_t)x, (int16_t)y, str, (int16_t)w, (int16_t)a1, 1, 0);
}


//----- (00103933) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - PrintWrappedTextEx_103915 with the second stack argument
   passed on: eax = x, edx = y, ebx = width, ecx = text, stack arg_0, arg_4 (retn 8) */
int sub_103933(int a1, int a2, int a3, int a4, int a5, int a6)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  return PrintWrappedText_10370A((int16_t)a1, (int16_t)a2, a4, (int16_t)a3, (int16_t)a5, 1, a6);   /* text = ecx = a4, width = ebx = a3 */
}


//----- (00103952) --------------------------------------------------------
// PORT (vlna 61): REKONSTRUOVANO Z ASM (IDA to vzdalo: "call analysis failed").
// Zmeri, kolik radku zabere text `a2` pri sirce `a1` - kresli "na sucho"
// pres PrintWrappedText_10370A s nulovymi souradnicemi a vrati citac radku.
//   push 0 / push 0 / movsx ebx, ax / mov ecx, edx / push 0
//   xor edx, edx / xor eax, eax / call PrintWrappedText_10370A / mov ax, word_1A4EB8
// Registrove argumenty PrintWrappedText_10370A jsou (eax = x, edx = y, ecx = retezec,
// ebx = sirka) - overeno jeho vlastnimi vstupnimi kontrolami
// (`cmp bx, 0Ah` / `cmp bx, 280h` = sirka, eax < 640, edx < 480, !ecx).
// Sesterska MeasureTextHeightAlt_103CAF ma tutez signaturu (a1 = sirka, a2 = retezec).
int MeasureTextHeight_103952(int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  PrintWrappedText_10370A(0, 0, a2, (int16_t)a1, 0, 0, 0);
  return (int16_t)textBlockHeight_1ACEB8;
}


//----- (00103971) --------------------------------------------------------
/* wave 183: from asm 103971-10398F - measure only (PrintWrappedText_10370A with x = y = 0
   and draw flag 0: eax = width, edx = text, ebx = style), result word_1A4EBA */
int MeasureTextWidth_103971(_DWORD _p0, _DWORD _p1, _DWORD _p2)
{
  PrintWrappedText_10370A(0, 0, (int)_p1, (int16_t)_p0, (int16_t)_p2, 0, 0);
  return textBlockWidth_1ACEBA;
}


//----- (00103990) --------------------------------------------------------
/* PORT (vlna 123): spolecny ocas `loc_10399D` - `mov edx, 3 / movsd / movsd /
   movsw`, tedy kopie DESETI bajtu stylu okna, pak `DeactivateHelpList_1196F7` a
   `SetHelpList_1196B8(&unk_1836A0, 3)`. IDA z toho udelala tri jednobajtova prirazeni
   a ze SESTI dvojcat (sub_1039B9/C8/EE/FD, sub_103A0C, sub_103A1B) NO-OP
   JUMPOUTy - styl okna se proto nikdy neprepnul a zeleny panel na obrazovce
   INFO mel jiny odstin nez v originale. */
static int styl_10399D(const char *src)
{
  memcpy(unk_1836B4, src, 10);
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8((int)&unk_1836A0, 3);
}

int sub_103990()
{
  return styl_10399D(unk_1836C8);
}


//----- (001039B9) --------------------------------------------------------
void sub_1039B9()
{
  styl_10399D(unk_1836D2);   /* vlna 123: asm `mov esi, offset unk_1836D2` */
}


//----- (001039C8) --------------------------------------------------------
void sub_1039C8()
{
  styl_10399D(unk_1836DC);   /* vlna 123: asm `mov esi, offset unk_1836DC` */
}


//----- (001039D7) --------------------------------------------------------
int sub_1039D7()
{
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8((int)&unk_1836F0, 1);
}


//----- (001039EE) --------------------------------------------------------
void sub_1039EE()
{
  styl_10399D(unk_1836E6);   /* vlna 123: asm `mov esi, offset unk_1836E6` */
}


//----- (001039FD) --------------------------------------------------------
void sub_1039FD()
{
  styl_10399D(unk_1836FA);   /* vlna 123: asm `mov esi, offset unk_1836FA` */
}


//----- (00103A0C) --------------------------------------------------------
void sub_103A0C()
{
  styl_10399D(unk_183704);   /* vlna 123: asm `mov esi, offset unk_183704` */
}


//----- (00103A1B) --------------------------------------------------------
void sub_103A1B()
{
  styl_10399D(unk_18370E);   /* vlna 123: asm `mov esi, offset unk_18370E` */
}


//----- (00103A2D) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103A2D(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B718) /* unk_183718 */;
  r2 = SetHelpList_1196B8(t1, 3);
  return r2;
}


//----- (00103A3F) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103A3F(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B736) /* unk_183736 */;
  r2 = SetHelpList_1196B8(t1, 3);
  return r2;
}


//----- (00103A51) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103A51(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B754) /* unk_183754 */;
  r2 = SetHelpList_1196B8(t1, 2);
  return r2;
}


//----- (00103A63) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103A63(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B768) /* unk_183768 */;
  r2 = SetHelpList_1196B8(t1, 2);
  return r2;
}


//----- (00103A78) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103A78(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B77C) /* unk_18377C */;
  r2 = SetHelpList_1196B8(t1, 2);
  return r2;
}


//----- (00103A8D) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103A8D(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B790) /* unk_183790 */;
  r2 = SetHelpList_1196B8(t1, 2);
  return r2;
}


//----- (00103AA2) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103AA2(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B7A4) /* unk_1837A4 */;
  r2 = SetHelpList_1196B8(t1, 8);
  return r2;
}


//----- (00103AB7) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1039E7 */
int sub_103AB7(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B7F4) /* unk_1837F4 */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (00103BB3) --------------------------------------------------------
int sub_103BB3(int a1, int a2)
{
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8(a1, a2);
}


//----- (00103BC4) --------------------------------------------------------
int PrintWrappedTextAltEx_103BC4( unsigned int a1, unsigned int a2, int a3, int a4, int a5)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return PrintWrappedTextAlt_103D53(a1, a2, a3, a4, a5, 0, 1);
}


//----- (00103BE2) --------------------------------------------------------
int sub_103BE2( unsigned int a1, unsigned int a2, int a3, int a4, int a5, int a6)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return PrintWrappedTextAlt_103D53(a1, a2, a3, a4, a5, a6, 1);
}


//----- (00103C01) --------------------------------------------------------
int sub_103C01(int result)
{
  dword_1ACF70 = result;
  return result;
}
// 1ACF70: using guessed type int dword_1ACF70;


//----- (00103C07) --------------------------------------------------------
int sub_103C07(int result, int a2)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)result < 0x10u )
  {
    result = (uint16_t)result;
    dword_1ACF20[(uint16_t)result] = a2;
    byte_1ACF60[(uint16_t)result] = 1;
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00103C23) --------------------------------------------------------
int sub_103C23(int result, int a2)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)result < 0x10u )
  {
    result = (uint16_t)result;
    dword_1ACF20[(uint16_t)result] = a2;
    byte_1ACF60[(uint16_t)result] = 2;
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00103C3F) --------------------------------------------------------
int sub_103C3F(int result, int a2)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)result < 0x10u )
  {
    result = (uint16_t)result;
    dword_1ACF20[(uint16_t)result] = a2;
    byte_1ACF60[(uint16_t)result] = 3;
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00103C5B) --------------------------------------------------------
int sub_103C5B(int result, int a2)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)result < 0x10u )
  {
    result = (uint16_t)result;
    dword_1ACF20[(uint16_t)result] = a2;
    byte_1ACF60[(uint16_t)result] = 4;
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00103C77) --------------------------------------------------------
int sub_103C77(int result, int a2)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)result < 0x10u )
  {
    result = (uint16_t)result;
    dword_1ACF20[(uint16_t)result] = a2;
    byte_1ACF60[(uint16_t)result] = 5;
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00103C93) --------------------------------------------------------
int sub_103C93(int result, int a2)
{
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)result < 0x10u )
  {
    result = (uint16_t)result;
    dword_1ACF20[(uint16_t)result] = a2;
    byte_1ACF60[(uint16_t)result] = 6;
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00103CAF) --------------------------------------------------------
int MeasureTextHeightAlt_103CAF( int a1, int a2)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = PrintWrappedTextAlt_103D53(0, 0, a1, a2, 0, 0, 0);
  LOWORD(v2) = word_1ACF1E - word_1ACF1A;
  return v2 + 1;
}
// 1ACF1A: using guessed type int16_t word_1ACF1A;
// 1ACF1E: using guessed type int16_t word_1ACF1E;


//----- (00103CD6) --------------------------------------------------------
int MeasureWrappedTextHeight_103CD6( int a1, int a2, int a3)
{
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v3 = PrintWrappedTextAlt_103D53(0, 0, a1, a2, a3, 0, 0);
  LOWORD(v3) = word_1ACF1C - word_1ACF18;
  return v3 + 1;
}
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1C: using guessed type int16_t word_1ACF1C;


//----- (00103D0C) --------------------------------------------------------
int16_t sub_103D0C()
{
  return word_1ACF1C - word_1ACF18 + 1;
}
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1C: using guessed type int16_t word_1ACF1C;


/* PORT (vlna 96): v19..v38 tvori v ORIGINALE SOUVISLY BLOK na zasobniku
   (ebp-5Ch az ebp-5h, 91 bajtu), na ktery ukazuje `fmtTextState_1ACF14` a ze ktereho
   pak desitky funkci ctou A PISOU pres bajtove offsety - vcetne offsetu 21, 25
   a 43, ktere IDA vubec nepojmenovala. Nejdulezitejsi je offset +2: tam lezi
   UKAZATEL NA RETEZEC (`v20 = a4`), ktery `LayoutFormattedText_103F5D` dereferencuje.
   V portu to byly samostatne lokalky s rozlozenim podle prekladace, takze
   `*(_DWORD *)(fmtTextState_1ACF14 + 2)` cetlo smeti - zmereno padem na cteni z
   0xFFFFFFFFF2400000 v `LayoutFormattedText_103F5D` (zasobnik DrawSelectedColonyInfo_C3B3C -> sub_1031AA ->
   PrintFittedText_102FD8 -> MeasureTextHeightAlt_103CAF -> PrintWrappedTextAlt_103D53 -> LayoutFormattedText_103F5D). Zapisy na offsety
   25 a 29 navic prepisovaly sousedni lokalky.
   Offsety odpovidaji IDA komentarum `[ebp-XXh]` u puvodnich deklaraci. */
#define CTX103D53_SIZE 91
#define v19 (*(uint16_t *)(ctx103D53 +  0))
#define v20 (*(uint32_t *)(ctx103D53 +  2))   /* ukazatel na retezec */
#define v21 (*(uint16_t *)(ctx103D53 +  6))
#define v22 (*(int16_t  *)(ctx103D53 +  8))
#define v23 (*(uint16_t *)(ctx103D53 + 10))
#define v24 (*(int16_t  *)(ctx103D53 + 12))
#define v25 (*(int16_t  *)(ctx103D53 + 14))
#define v26 (*(int32_t  *)(ctx103D53 + 16))
#define v27 (*(char     *)(ctx103D53 + 20))
#define v28 (*(int16_t  *)(ctx103D53 + 29))
#define v29 (*(int16_t  *)(ctx103D53 + 31))
#define v30 (*(int16_t  *)(ctx103D53 + 33))
#define v31 (*(int16_t  *)(ctx103D53 + 35))
#define v32 (*(int16_t  *)(ctx103D53 + 37))
#define v33 (*(char     *)(ctx103D53 + 39))
#define v34 (*(char     *)(ctx103D53 + 40))
#define v35 (*(int16_t  *)(ctx103D53 + 41))
#define v36 (*(uint32_t *)(ctx103D53 + 79))
#define v37 (*(uint32_t *)(ctx103D53 + 83))
#define v38 (*(uint32_t *)(ctx103D53 + 87))
//----- (00103D53) --------------------------------------------------------



int PrintWrappedTextAlt_103D53( unsigned int a1, unsigned int a2, int a3, int a4, int a5, int a6, int a7)
{
  int result; // eax
  char v8; // dl
  uint8_t *v9; // eax
  char v10; // al
  _WORD *v11; // eax
  char v12; // al
  int16_t v13; // dx
  _BYTE v14[9052]; // [esp+0h] [ebp-28B4h] BYREF
  _BYTE v15[26]; // [esp+235Ch] [ebp-558h] BYREF
  _BYTE v16[13]; // [esp+2376h] [ebp-53Eh] BYREF
  /* vlna 96: `dword_1ACF0C` ukazuje sem a jine funkce ctou az offset 21;
     v IDA je to jednobajtova lokalka, ale dalsi symbol (v18) je az o 35 B
     dal (ebp-531h -> ebp-50Eh), takze je to 35bajtovy blok. */
  _BYTE v17[35]; // [esp+2383h] [ebp-531h] BYREF
  _BYTE v18[1202]; // [esp+23A6h] [ebp-50Eh] BYREF
  _BYTE ctx103D53[CTX103D53_SIZE]; // vlna 96: v19..v38 jako souvisly blok

  if ( a3 < 10 || a3 > 640 || a1 >= 0x280u || a2 >= 0x1E0u || !a4 )
    return a4;
  v24 = 479;
  v30 = 0;
  v31 = 0;
  v32 = 0;
  v34 = 1;
  v35 = 0;
  v37 = (uint32_t)(uintptr_t)&word_1838F7;
  v38 = (uint32_t)(uintptr_t)&word_1ACF18;
  v16[1] = 0;
  v19 = a2;
  v20 = a4;
  v21 = a1;
  v23 = a2;
  v25 = a3;
  fmtTextState_1ACF14 = (intptr_t)ctx103D53;
  dword_1ACF08 = (intptr_t)v15;
  v22 = a3 + a1 - 1;
  dword_1ACF00 = (intptr_t)v16;
  v26 = a6;
  v27 = a7;
  dword_1ACEFC = (intptr_t)v18;
  v33 = a5;
  dword_1ACF04 = (intptr_t)v18;
  v36 = (uint32_t)(uintptr_t)v15;
  v16[0] = BYTE2(fontIndex_1B61E4);
  dword_1ACF0C = (intptr_t)v17;
  v16[2] = fontEffect_1B3E86;
  v8 = sub_1067F0();
  v9 = (uint8_t *)dword_1ACF00;
  *(_BYTE *)(dword_1ACF00 + 4) = v8;
  *(_WORD *)(v9 + 5) = word_1B43A8[*v9];
  *(_WORD *)(fmtTextState_1ACF14 + 29) = *(_WORD *)(v9 + 5) + word_1B43C8[*v9];
  *(_WORD *)(dword_1ACF08 + 22) = word_1B43B8[*v9];
  *(_DWORD *)(v9 + 7) = &byte_1B43D8[256 * *v9];
  sub_1049DB();
  v29 = v28;
  *(_WORD *)(fmtTextState_1ACF14 + 25) = 480 - *(_WORD *)(dword_1ACF00 + 5);
  while ( 1 )
  {
    v10 = sub_106AF3();   /* vlna 129: asm `call sub_106AF3 / test al, al` na 00103EC9 - navratova hodnota je podminka smycky */
    if ( v10 )
      break;
    v11 = (_WORD *)fmtTextState_1ACF14;
    ++*(_WORD *)fmtTextState_1ACF14;
    if ( *v11 > *(_WORD *)((char *)v11 + 25) )
    {
      v12 = 0;
      goto LABEL_12;
    }
  }
  v12 = 1;
LABEL_12:
  if ( !v12 )
    return 0;
  word_1ACF1C = 0;
  word_1ACF1E = 0;
  word_1ACF18 = *(_WORD *)(fmtTextState_1ACF14 + 6);
  v13 = HIWORD(fontIndex_1B61E4);
  word_1ACF1A = *(_WORD *)(fmtTextState_1ACF14 + 10);
  qmemcpy(v14, byte_1B3E7C, sizeof(v14));
  LayoutFormattedText_103F5D((int)byte_1B61D8);
  result = v20;
  HIWORD(fontIndex_1B61E4) = v13;
  qmemcpy(byte_1B3E7C, v14, 0x235Cu);
  return result;
}
// 1838F7: using guessed type int16_t word_1838F7;
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF04: using guessed type int dword_1ACF04;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF0C: using guessed type int dword_1ACF0C;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1A: using guessed type int16_t word_1ACF1A;
// 1ACF1C: using guessed type int16_t word_1ACF1C;
// 1ACF1E: using guessed type int16_t word_1ACF1E;
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;
// 1B43A8: using guessed type int16_t word_1B43A8[8];
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B43C8: using guessed type int16_t word_1B43C8[8];
// 1B61E4: using guessed type int fontIndex_1B61E4;
/* vlna 96: makra plati jen pro PrintWrappedTextAlt_103D53 - jinde v souboru jsou v19..v38
   uplne jine lokalky. */
#undef CTX103D53_SIZE
#undef v19
#undef v20
#undef v21
#undef v22
#undef v23
#undef v24
#undef v25
#undef v26
#undef v27
#undef v28
#undef v29
#undef v30
#undef v31
#undef v32
#undef v33
#undef v34
#undef v35
#undef v36
#undef v37
#undef v38


//----- (00103F5D) --------------------------------------------------------
int LayoutFormattedText_103F5D(int a1)
{
  char v1; // cl
  int v2; // eax
  int v3; // edx
  char v4; // al
  int16_t v5; // bx
  int16_t v6; // bx
  _WORD *v7; // eax
  int16_t v8; // bx
  char v9; // al
  int16_t *v10; // eax
  int16_t v11; // bx
  int v12; // edx

  v1 = 0;
  dword_1ACF10 = dword_1ACEFC;
  do
  {
    v2 = dword_1ACF08;
    *(_BYTE *)(dword_1ACF08 + 24) = 0;
    *(_BYTE *)(v2 + 25) = 1;
    *(_WORD *)(v2 + 18) = 0;
    *(_WORD *)(v2 + 10) = *(_WORD *)v2;
    sub_104292(0);
    do
    {
      v3 = *(_DWORD *)(fmtTextState_1ACF14 + 2);
      LOBYTE(v3) = *(_BYTE *)v3;
      if ( (uint8_t)v3 < 0x20u )
        goto LABEL_30;
      if ( (IsTable[(uint8_t)(v3 + 1)] & 0xC0) != 0 && word_1ACF76 )
      {
        if ( word_1ACF76 == 1 || word_1ACF76 == 3 )
        {
          v4 = toupper((uint8_t)v3, v3);
        }
        else
        {
          if ( word_1ACF76 != 2 )
            goto LABEL_12;
          v4 = tolower((uint8_t)v3);
        }
        LOBYTE(v3) = v4;
      }
LABEL_12:
      if ( (_BYTE)v3 == 32 )
        v5 = *(_WORD *)(dword_1ACF00 + 11) + *(_WORD *)dword_1ACF08;
      else
        v5 = *(_WORD *)dword_1ACF08 + *(uint8_t *)((uint8_t)v3 + *(_DWORD *)(dword_1ACF00 + 7));
      v6 = v5 - 1;
      if ( *(int16_t *)(dword_1ACF08 + 12) < 150
        && (v6 <= *(int16_t *)(dword_1ACF08 + 4) || *(_BYTE *)(dword_1ACF08 + 25)) )
      {
        *(_WORD *)(dword_1ACF08 + 10) = v6;
        sub_104141(v3);
        v7 = (_WORD *)dword_1ACF08;
        LOWORD(a1) = *(_WORD *)dword_1ACF08;
        v8 = *(_WORD *)(dword_1ACF08 + 22) + v6;
        *(_BYTE *)(dword_1ACF08 + 25) = 0;
        v7[9] = a1;
        *v7 = v8 + 1;
        if ( word_1ACF76 == 3 && (IsTable[(uint8_t)(v3 + 1)] & 0xC0) != 0 )
          word_1ACF76 = 0;
      }
      else
      {
        if ( (_BYTE)v3 != 32 && (_BYTE)v3 != 9 )
        {
          v9 = sub_1041BB();   /* wave 179: asm test al, al */
          if ( v9 && *(_BYTE *)(dword_1ACF0C + 20) )
            *(_BYTE *)(dword_1ACF10 + 7) = 45;
          --*(_DWORD *)(fmtTextState_1ACF14 + 2);
        }
        v10 = (int16_t *)dword_1ACF08;
        v11 = *(_WORD *)(dword_1ACF08 + 6);
        if ( v11 <= *(int16_t *)dword_1ACF08 )
        {
          LOBYTE(v3) = 13;
        }
        else
        {
          *(_WORD *)(dword_1ACF08 + 6) = 0;
          *v10 = v11;
          v10[5] = v11;
          v10[1] = v11;
          v10[2] = v10[4];
        }
      }
LABEL_30:
      if ( (uint8_t)v3 < 0x20u )
        /* PORT (vlna 121): asm `movzx eax, dl` - predava se JEN ZNAK (dolni
           bajt), nulou rozsireny. `v3` je pritom ukazatel na znak, kteremu se
           o radek vys prepsal jen dolni bajt (`LOBYTE(v3) = *(_BYTE *)v3`),
           takze cele `v3` je nekolikamilionove cislo. HandleTextFormatCode_1043B0 ho videla
           jako >= 0x17, spadla do `default: return a2` a nikdy nevratila 1.
           Dusledek: koncova nula retezce se nezpracovala jako konec a merici
           smycka LayoutFormattedText_103F5D bezela dal pres pamet za retezcem - nekonecne.
           Tim tuhla cela obrazovka COLONIES, jakmile na ni byl radek. */
        v1 = HandleTextFormatCode_1043B0((uint8_t)v3, v3, v1, a1);
      v12 = dword_1ACF08;
      ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
    }
    while ( !*(_BYTE *)(v12 + 24) && !v1 );
  }
  while ( !v1 );
  return sub_138CEE(word_1ACF18, word_1ACF1A, word_1ACF1C, word_1ACF1E);
}
// 13E22A: using guessed type int toupper(_DWORD, _DWORD);
// 13E238: using guessed type int tolower(_DWORD);
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF0C: using guessed type int dword_1ACF0C;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1A: using guessed type int16_t word_1ACF1A;
// 1ACF1C: using guessed type int16_t word_1ACF1C;
// 1ACF1E: using guessed type int16_t word_1ACF1E;
// 1ACF76: using guessed type int16_t word_1ACF76;


//----- (00104141) --------------------------------------------------------
int sub_104141( int a1)
{
  int v2; // eax
  _WORD *v3; // edx
  _BYTE *v4; // edx
  int result; // eax

  a1 = (uint8_t)a1;   /* wave 179: asm 0x104144 mov cl, al - only the character */
  v2 = dword_1ACF10;
  v3 = (_WORD *)fmtTextState_1ACF14;
  *(_BYTE *)(dword_1ACF10 + 7) = a1;
  *(_WORD *)(v2 + 2) = *v3;
  v4 = (_BYTE *)dword_1ACF00;
  *(_WORD *)v2 = *(_WORD *)dword_1ACF08 - *(_WORD *)(dword_1ACF08 + 18);
  *(_BYTE *)(v2 + 5) = v4[4] | v4[2];
  *(_BYTE *)(v2 + 4) = *v4;
  *(_BYTE *)(v2 + 6) = v4[3];
  if ( v4[1] )
    *(_BYTE *)(v2 + 4) |= 0x80u;
  dword_1ACF10 += 8;
  if ( a1 == 32 )
  {
    sub_104292(32);
    ++*(_WORD *)(dword_1ACF08 + 14);
  }
  result = dword_1ACF08;
  ++*(_WORD *)(dword_1ACF08 + 12);
  return result;
}
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (001041BB) --------------------------------------------------------
/* wave 179: returns AL - 1 = saved word break restored, 0 = none. */
char sub_1041BB()
{
  int v0; // eax
  int v1; // ebx
  int v2; // edx

  v0 = dword_1ACF0C;
  if ( *(_BYTE *)(dword_1ACF0C + 21) )
  {
    v1 = fmtTextState_1ACF14;
    *(_DWORD *)(fmtTextState_1ACF14 + 2) = *(_DWORD *)dword_1ACF0C;
    v2 = dword_1ACF08;
    *(_WORD *)dword_1ACF08 = *(_WORD *)(v0 + 4);
    *(_WORD *)(v2 + 10) = *(_WORD *)(v0 + 6);
    word_1ACF76 = *(_WORD *)(v0 + 8);
    *(_WORD *)(v1 + 41) = *(_WORD *)(v0 + 14);
    *(_WORD *)(v2 + 16) = *(_WORD *)(v0 + 10);
    *(_WORD *)(v2 + 22) = *(_WORD *)(v0 + 12);
    *(_WORD *)(v2 + 12) = *(_WORD *)(v0 + 16);
    *(_WORD *)(v2 + 14) = *(_WORD *)(v0 + 18);
    *(_DWORD *)(v2 + 26) = *(_DWORD *)(v0 + 22);
    *(_DWORD *)(v2 + 30) = *(_DWORD *)(v0 + 26);
    *(_DWORD *)(v2 + 34) = *(_DWORD *)(v0 + 30);
    *(_BYTE *)(v2 + 38) = *(_BYTE *)(v0 + 34);
    if ( *(_BYTE *)(v0 + 20) && dword_1ACEFC + 8 * *(int16_t *)(v2 + 12) - 8 == dword_1ACF10 )
    {
      sub_104141(45);
      dword_1ACF10 -= 8;
      --*(_WORD *)(dword_1ACF08 + 12);
    }
    else
    {
      dword_1ACF10 = dword_1ACEFC + 8 * *(int16_t *)(dword_1ACF08 + 12) - 8;
    }
    return 1;   /* wave 179: asm 0x104284 mov al, 1 */
  }
  return 0;   /* wave 179: asm 0x10428B xor al, al (then the shared epilogue 0x104386) */
}
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF0C: using guessed type int dword_1ACF0C;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF76: using guessed type int16_t word_1ACF76;


//----- (00104292) --------------------------------------------------------
int sub_104292( int a1)
{
  int result; // eax
  int v3; // ebx
  int v4; // edx
  int16_t v5; // [esp+0h] [ebp-4h]

  a1 = (uint8_t)a1;   /* wave 179: asm 0x10429B mov cl, al - only the character */
  result = dword_1ACF08;
  if ( !*(_BYTE *)(dword_1ACF08 + 25) && a1 )
  {
    *(_BYTE *)(dword_1ACF0C + 21) = 1;
    if ( a1 != 8
      || (v5 = *(uint8_t *)(*(_DWORD *)(dword_1ACF00 + 7) + 45) + *(_WORD *)result,
          v5 <= *(int16_t *)(result + 4)) )
    {
      v3 = fmtTextState_1ACF14;
      result = dword_1ACF0C;
      *(_DWORD *)dword_1ACF0C = *(_DWORD *)(fmtTextState_1ACF14 + 2) + 1;
      v4 = dword_1ACF08;
      *(_WORD *)(result + 4) = *(_WORD *)dword_1ACF08;
      *(_WORD *)(result + 6) = *(_WORD *)(v4 + 10);
      *(_WORD *)(result + 8) = word_1ACF76;
      *(_WORD *)(result + 10) = *(_WORD *)(v4 + 16);
      *(_WORD *)(result + 12) = *(_WORD *)(v4 + 22);
      *(_WORD *)(result + 14) = *(_WORD *)(v3 + 41);
      *(_WORD *)(result + 16) = *(_WORD *)(v4 + 12);
      *(_WORD *)(result + 18) = *(_WORD *)(v4 + 14);
      *(_DWORD *)(result + 22) = *(_DWORD *)(v4 + 26);
      *(_DWORD *)(result + 26) = *(_DWORD *)(v4 + 30);
      *(_DWORD *)(result + 30) = *(_DWORD *)(v4 + 34);
      *(_BYTE *)(result + 34) = *(_BYTE *)(v4 + 38);
      *(_BYTE *)(result + 20) = 0;
      if ( a1 == 8 )
      {
        *(_BYTE *)(result + 20) = 1;
        ++*(_WORD *)(result + 16);
        *(_WORD *)(result + 4) = v5;
        *(_WORD *)(result + 6) = v5;
      }
      else if ( a1 == 32 )
      {
        *(_WORD *)(result + 6) -= *(_WORD *)(v4 + 22) + *(uint8_t *)(*(_DWORD *)(dword_1ACF00 + 7) + 32);
      }
    }
  }
  else
  {
    result = dword_1ACF0C;
    *(_BYTE *)(dword_1ACF0C + 21) = 0;
  }
  return result;
}
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF0C: using guessed type int dword_1ACF0C;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF76: using guessed type int16_t word_1ACF76;


//----- (001043B0) --------------------------------------------------------
char HandleTextFormatCode_1043B0( unsigned int a1, int a2, int a3, int a4)
{
  int v4; // eax
  _BYTE *v5; // edx
  _BYTE *v6; // edx
  _BOOL1 v7; // zf
  int v8; // eax
  char v9; // dh
  uint16_t i; // bx
  int16_t v11; // cx
  int v12; // eax
  _BYTE *v13; // edx
  int v14; // eax
  int v15; // eax
  char v16; // dh
  int16_t v17; // bx
  _WORD *v18; // eax
  char *v19; // edx
  char v20; // bl

  LOBYTE(a2) = 0;
  if ( a1 >= 0x17u )
  {
    switch ( a1 )
    {
      case 0x17u:
        sub_104DE7();
        goto LABEL_53;
      case 0x18u:
        sub_105089(a2, a3, a4);
        --*(_DWORD *)(fmtTextState_1ACF14 + 2);
        return a2;
      case 0x19u:
        sub_104C2C();
        return a2;
      case 0x1Au:
        v15 = fmtTextState_1ACF14;
        ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
        v16 = *(_BYTE *)(intptr_t)*(uint32_t *)(v15 + 2) - 48;
        if ( *(int16_t *)(dword_1ACF08 + 12) > 0 )
        {
          v17 = *(_WORD *)(dword_1ACF08 + 4);
          *(_WORD *)(dword_1ACF08 + 4) = *(_WORD *)dword_1ACF08;
          sub_10478C();
          v18 = (_WORD *)dword_1ACF08;
          *(_WORD *)(dword_1ACF08 + 4) = v17;
          *(_WORD *)(fmtTextState_1ACF14 + 21) = *v18;
          sub_10683F();
          dword_1ACF10 = dword_1ACEFC;
          *(_BYTE *)(dword_1ACF08 + 24) = 0;
        }
        *(_BYTE *)(fmtTextState_1ACF14 + 39) = v16;
        return a2;
      case 0x1Bu:
        v14 = fmtTextState_1ACF14;
        ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
        *(_BYTE *)(dword_1ACF00 + 4) = 32 * (*(_BYTE *)(intptr_t)*(uint32_t *)(v14 + 2) - 48);
        return a2;
      case 0x1Cu:
        sub_104BD7();
        return a2;
      case 0x1Du:
        sub_104A24();
        return a2;
      case 0x1Fu:
LABEL_53:
        v19 = (char *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
        v20 = *v19;
        *(_DWORD *)(fmtTextState_1ACF14 + 2) = v19 + 1;
        if ( v20 == 76 )
        {
          if ( byte_1ACF74 )
            sub_105508();
          goto LABEL_58;
        }
        if ( v20 != 80 )
          goto LABEL_58;
        sub_1046CE();
        break;
      default:
        return a2;
    }
    goto LABEL_29;
  }
  if ( a1 < 9u )
  {
    if ( a1 < 7u )
    {
      if ( a1 )
        return a2;
      v8 = fmtTextState_1ACF14;
      word_1ACF76 = 0;
      if ( *(int16_t *)(fmtTextState_1ACF14 + 41) <= 0 )
      {
        v9 = 0;
      }
      else
      {
        --*(_WORD *)(fmtTextState_1ACF14 + 41);
        *(_DWORD *)(v8 + 2) = *(_DWORD *)(v8 + 4 * *(int16_t *)(v8 + 41) + 43);
        v9 = 1;
        --*(_DWORD *)(v8 + 2);
      }
      if ( v9 )
        return a2;
      sub_10478C();
    }
    else
    {
      if ( a1 > 7u )
      {
        sub_104292(8);
        return a2;
      }
      sub_105533();
      if ( *(_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2) )
        return a2;
    }
LABEL_29:
    LOBYTE(a2) = 1;
    return a2;
  }
  if ( a1 > 9u )
  {
    if ( a1 < 0xBu )
    {
      *(_BYTE *)(fmtTextState_1ACF14 + 40) = 1;
    }
    else
    {
      if ( a1 <= 0xBu )
      {
LABEL_16:
        if ( sub_10494E(*(_WORD *)(fmtTextState_1ACF14 + 29)) )
          return a2;
        v4 = fmtTextState_1ACF14;
        if ( !*(_WORD *)(fmtTextState_1ACF14 + 41) )
          goto LABEL_20;
        v5 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 43);
        *(_WORD *)(fmtTextState_1ACF14 + 41) = 0;
        while ( 1 )
        {
          *(_DWORD *)(v4 + 2) = v5;
LABEL_20:
          v4 = fmtTextState_1ACF14;
          v6 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
          v7 = *v6 == 0;
          if ( !*v6 )
            break;
          v5 = v6 + 1;
        }
        goto LABEL_22;
      }
      if ( a1 <= 0xCu )
      {
        sub_10478C();
        dword_1ACF10 = dword_1ACEFC;
        v12 = fmtTextState_1ACF14;
        *(_BYTE *)(fmtTextState_1ACF14 + 40) = 1;
        if ( sub_10494E(*(_WORD *)(v12 + 31)) )
          return a2;
        v4 = fmtTextState_1ACF14;
        if ( !*(_WORD *)(fmtTextState_1ACF14 + 41) )
          goto LABEL_41;
        v13 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 43);
        *(_WORD *)(fmtTextState_1ACF14 + 41) = 0;
        while ( 1 )
        {
          *(_DWORD *)(v4 + 2) = v13;
LABEL_41:
          v4 = fmtTextState_1ACF14;
          v6 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
          v7 = *v6 == 0;
          if ( !*v6 )
            break;
          v13 = v6 + 1;
        }
LABEL_22:
        if ( v7 )
          *(_DWORD *)(v4 + 2) = v6 - 1;
LABEL_58:
        LOBYTE(a2) = 0;
        return a2;
      }
      if ( a1 != 13 )
        return a2;
    }
    sub_10478C();
    dword_1ACF10 = dword_1ACEFC;
    goto LABEL_16;
  }
  sub_104292(9);
  for ( i = 0; i < word_1838F7; ++i )
  {
    v11 = word_1838F9[i];
    if ( v11 > *(int16_t *)dword_1ACF08 )
    {
      *(_WORD *)dword_1ACF08 = v11;
      return a2;
    }
  }
  return a2;
}
// 1838F7: using guessed type int16_t word_1838F7;
// 1838F9: using guessed type int16_t word_1838F9[10];
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF74: using guessed type char byte_1ACF74;
// 1ACF76: using guessed type int16_t word_1ACF76;


//----- (0010465A) --------------------------------------------------------
char sub_10465A()
{
  int v0; // eax
  char *v1; // edx
  char v2; // bl
  _BYTE *v4; // edx
  _BYTE *v5; // edx

  v0 = fmtTextState_1ACF14;
  v1 = (char *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
  v2 = *v1;
  *(_DWORD *)(fmtTextState_1ACF14 + 2) = v1 + 1;
  if ( v2 == 76 )
  {
    if ( byte_1ACF74 && *(int16_t *)(v0 + 41) > 0 )
    {
      *(_DWORD *)(v0 + 2) = *(_DWORD *)(v0 + 4 * (int16_t)--*(_WORD *)(v0 + 41) + 43);
      --*(_DWORD *)(v0 + 2);
      return 0;
    }
    return 0;
  }
  if ( v2 != 80 )
    return 0;
  if ( !*(_WORD *)(v0 + 41) )
    goto LABEL_9;
  v4 = ((_BYTE *)(uintptr_t)*(uint32_t *)(v0 + 43));
  *(_WORD *)(v0 + 41) = 0;
  while ( 1 )
  {
    *(_DWORD *)(v0 + 2) = v4;
LABEL_9:
    v0 = fmtTextState_1ACF14;
    v5 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
    if ( !*v5 )
      break;
    v4 = v5 + 1;
  }
  *(_DWORD *)(fmtTextState_1ACF14 + 2) = v5 - 1;
  return 1;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF74: using guessed type char byte_1ACF74;


//----- (001046CE) --------------------------------------------------------
int sub_1046CE()
{
  int result; // eax
  _BYTE *v1; // edx
  _BYTE *v2; // edx

  result = fmtTextState_1ACF14;
  if ( !*(_WORD *)(fmtTextState_1ACF14 + 41) )
    goto LABEL_4;
  v1 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 43);
  *(_WORD *)(fmtTextState_1ACF14 + 41) = 0;
  while ( 1 )
  {
    *(_DWORD *)(result + 2) = v1;
LABEL_4:
    result = fmtTextState_1ACF14;
    v2 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
    if ( !*v2 )
      break;
    v1 = v2 + 1;
  }
  *(_DWORD *)(fmtTextState_1ACF14 + 2) = v2 - 1;
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (001046FF) --------------------------------------------------------
int sub_1046FF()
{
  int v0; // eax
  char v1; // cl
  int16_t v2; // dx
  int v3; // eax
  int v4; // edx
  int v5; // edx
  int result; // eax

  v0 = fmtTextState_1ACF14;
  ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  v1 = *(_BYTE *)(intptr_t)*(uint32_t *)(v0 + 2) - 48;
  if ( *(int16_t *)(dword_1ACF08 + 12) > 0 )
  {
    v2 = *(_WORD *)(dword_1ACF08 + 4);
    *(_WORD *)(dword_1ACF08 + 4) = *(_WORD *)dword_1ACF08;
    sub_10478C();
    v3 = dword_1ACF08;
    *(_WORD *)(dword_1ACF08 + 4) = v2;
    *(_WORD *)(fmtTextState_1ACF14 + 21) = *(_WORD *)v3;
    *(_WORD *)(v3 + 16) = 0;
    *(_WORD *)(v3 + 14) = 0;
    *(_WORD *)(v3 + 12) = 0;
    v4 = dword_1ACF0C;
    *(_WORD *)(v3 + 18) = 0;
    *(_WORD *)(v4 + 16) = 0;
    *(_WORD *)(v4 + 18) = 0;
    v5 = dword_1ACEFC;
    *(_BYTE *)(v3 + 24) = 0;
    dword_1ACF10 = v5;
  }
  result = fmtTextState_1ACF14;
  *(_BYTE *)(fmtTextState_1ACF14 + 39) = v1;
  return result;
}
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF0C: using guessed type int dword_1ACF0C;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (0010478C) --------------------------------------------------------
void sub_10478C()
{
  _BYTE *v0; // eax
  uint8_t v1; // al

  sub_1047D5();
  if ( *(_BYTE *)(fmtTextState_1ACF14 + 39) == 3
    && ((v0 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2), *v0 == 13)
     || *v0 == 10
     || *v0 == 12
     || !*(_WORD *)(fmtTextState_1ACF14 + 41) && !*v0) )
  {
    v1 = 0;
  }
  else
  {
    v1 = *(_BYTE *)(fmtTextState_1ACF14 + 39);
  }
  sub_105FE9(v1);
  sub_106171();
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (001047D5) --------------------------------------------------------
int16_t *sub_1047D5()
{
  int16_t *result; // eax
  int v1; // eax
  int64_t v2; // rax

  result = (int16_t *)dword_1ACF08;
  *(_BYTE *)(dword_1ACF08 + 24) = 1;
  if ( result[6] <= 0 )
  {
    result[10] = 0;
  }
  else
  {
    if ( result[8] )
    {
      dword_1ACF04 = dword_1ACEFC + 8 * result[6];
      dword_1ACF10 = dword_1ACEFC;
      do
      {
        v1 = dword_1ACF10;
        *(_WORD *)(dword_1ACF10 + 2) += *(_WORD *)(dword_1ACF08 + 16);
        if ( *(int16_t *)(v1 + 2) < 0 )
          *(_WORD *)(v1 + 2) = 0;
        dword_1ACF10 += 8;
      }
      while ( dword_1ACF10 != dword_1ACF04 );
      *(_WORD *)fmtTextState_1ACF14 += *(_WORD *)(dword_1ACF08 + 16);
    }
    v2 = *(int16_t *)(dword_1ACF08 + 10) - *(int16_t *)(dword_1ACF08 + 2);
    WORD2(v2) = (WORD2(v2) ^ v2) - WORD2(v2);
    result = (int16_t *)dword_1ACF08;
    *(_WORD *)(dword_1ACF08 + 20) = WORD2(v2);
  }
  return result;
}
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF04: using guessed type int dword_1ACF04;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (0010487F) --------------------------------------------------------
int sub_10487F()
{
  uint16_t i; // dx
  int16_t v1; // bx
  int result; // eax

  for ( i = 0; ; ++i )
  {
    if ( i >= word_1838F7 )
      return;   /* wave 184: 10487C is the epilogue */
    v1 = word_1838F9[i];
    result = dword_1ACF08;
    if ( v1 > *(int16_t *)dword_1ACF08 )
      break;
  }
  *(_WORD *)dword_1ACF08 = v1;
  return result;
}
// 1838F7: using guessed type int16_t word_1838F7;
// 1838F9: using guessed type int16_t word_1838F9[10];
// 1ACF08: using guessed type int dword_1ACF08;


//----- (001048AC) --------------------------------------------------------
char sub_1048AC()
{
  _WORD *v0; // eax
  int16_t v1; // dx
  int16_t v2; // bx
  char v3; // al

  v0 = (_WORD *)fmtTextState_1ACF14;
  v1 = *(_WORD *)fmtTextState_1ACF14;
  v2 = *(_WORD *)(fmtTextState_1ACF14 + 31);
  *(_BYTE *)(fmtTextState_1ACF14 + 40) = 1;
  *v0 = v2 + v1;
  while ( 1 )
  {
    v3 = sub_106AF3();   /* vlna 129: asm `call sub_106AF3 / test al, al` na 001048C6 - navratova hodnota je podminka smycky */
    if ( v3 || *(_WORD *)fmtTextState_1ACF14 > *(_WORD *)(fmtTextState_1ACF14 + 25) )
      break;
    ++*(_WORD *)fmtTextState_1ACF14;
  }
  if ( *(_WORD *)fmtTextState_1ACF14 <= *(_WORD *)(fmtTextState_1ACF14 + 25) )
    return 1;
  *(_WORD *)fmtTextState_1ACF14 = v1;
  return 0;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (001048FF) --------------------------------------------------------
char sub_1048FF()
{
  int16_t v0; // dx
  char v1; // al

  v0 = *(_WORD *)fmtTextState_1ACF14;
  for ( *(_WORD *)fmtTextState_1ACF14 += *(_WORD *)(fmtTextState_1ACF14 + 29); ; ++*(_WORD *)fmtTextState_1ACF14 )
  {
    v1 = sub_106AF3();   /* vlna 129: asm `call sub_106AF3 / test al, al` na 00104915 - navratova hodnota je podminka smycky */
    if ( v1 || *(_WORD *)fmtTextState_1ACF14 > *(_WORD *)(fmtTextState_1ACF14 + 25) )
      break;
  }
  if ( *(_WORD *)fmtTextState_1ACF14 <= *(_WORD *)(fmtTextState_1ACF14 + 25) )
    return 1;
  *(_WORD *)fmtTextState_1ACF14 = v0;
  return 0;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (0010494E) --------------------------------------------------------
char sub_10494E( int a1)
{
  int16_t v1; // bx
  char v2; // al

  v1 = *(_WORD *)fmtTextState_1ACF14;
  for ( *(_WORD *)fmtTextState_1ACF14 += a1; ; ++*(_WORD *)fmtTextState_1ACF14 )
  {
    v2 = sub_106AF3();   /* vlna 121: asm `call sub_106AF3 / test al, al` */
    if ( v2 || *(_WORD *)fmtTextState_1ACF14 > *(_WORD *)(fmtTextState_1ACF14 + 25) )
      break;
  }
  if ( *(_WORD *)fmtTextState_1ACF14 <= *(_WORD *)(fmtTextState_1ACF14 + 25) )
    return 1;
  *(_WORD *)fmtTextState_1ACF14 = v1;
  return 0;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (0010499B) --------------------------------------------------------
uint8_t *sub_10499B()
{
  uint8_t *result; // eax

  result = (uint8_t *)dword_1ACF00;
  *(_WORD *)(dword_1ACF08 + 22) = word_1B43B8[*(uint8_t *)dword_1ACF00];
  *(_DWORD *)(result + 7) = &byte_1B43D8[256 * *result];
  *(_WORD *)(result + 11) = (uint8_t)byte_1B43F8[256 * *result];
  return result;
}
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1B43B8: using guessed type int16_t word_1B43B8[];


//----- (001049DB) --------------------------------------------------------
int sub_1049DB()
{
  int result; // eax

  result = dword_1ACF00;
  *(_WORD *)(dword_1ACF00 + 11) = (uint8_t)byte_1B43F8[256 * *(uint8_t *)dword_1ACF00];
  return result;
}
// 1ACF00: using guessed type int dword_1ACF00;


//----- (00104A24) --------------------------------------------------------
char sub_104A24()
{
  int v0; // eax
  char v1; // dl
  uint8_t *v2; // eax
  int16_t v3; // bx
  uint16_t i; // bx
  unsigned int v5; // eax
  int v6; // edx
  uint16_t v8; // [esp+0h] [ebp-4h] BYREF

  v0 = fmtTextState_1ACF14;
  ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  LOBYTE(v0) = *(_BYTE *)(intptr_t)*(uint32_t *)(v0 + 2) & 0xF;
  v1 = byte_183915[(uint8_t)v0];
  if ( (v1 & 1) != 0 )
  {
    v2 = (uint8_t *)dword_1ACF00;
    *(_WORD *)(dword_1ACF08 + 22) = word_1B43B8[*(uint8_t *)dword_1ACF00];
    *(_DWORD *)(v2 + 7) = &byte_1B43D8[256 * *v2];
    LOBYTE(v0) = sub_1049DB();
  }
  if ( (v1 & 2) != 0 )
  {
    LOBYTE(v0) = dword_1ACF00;
    *(_WORD *)(dword_1ACF00 + 11) = (uint8_t)byte_1B43F8[256 * *(uint8_t *)dword_1ACF00];
  }
  if ( (v1 & 4) != 0 )
  {
    v0 = dword_1ACF00;
    *(_WORD *)(dword_1ACF00 + 5) = word_1B43A8[*(uint8_t *)dword_1ACF00];
    v3 = *(_WORD *)(v0 + 5) + word_1B43C8[*(uint8_t *)v0];
    LOBYTE(v0) = fmtTextState_1ACF14;
    *(_WORD *)(fmtTextState_1ACF14 + 29) = v3;
  }
  if ( (v1 & 8) != 0 )
  {
    LOBYTE(v0) = fmtTextState_1ACF14;
    *(_WORD *)(fmtTextState_1ACF14 + 31) = *(_WORD *)(fmtTextState_1ACF14 + 29);
  }
  if ( (v1 & 0x10) != 0 )
  {
    for ( i = 0; i < 0x10u; ++i )
    {
      v5 = i;
      LOBYTE(v0) = sub_104B6B(v5);
    }
  }
  if ( (v1 & 0x20) != 0 )
  {
    LOBYTE(v0) = sub_10544B(&v8);
    if ( (_BYTE)v0 )
    {
      if ( v8 < 0x10u )
      {
        v6 = v8;
        v0 = 4 * v8;
        *(int *)((char *)dword_1ACF20 + v0) = (int)dword_1ACEBC + v0;
        *(int *)((char *)dword_1ACEBC + v0) = 0;
        byte_1ACF60[v6] = 2;
      }
    }
  }
  return v0;
}
// 1ACEBC: using guessed type int dword_1ACEBC[];
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF20: using guessed type int dword_1ACF20[16];
// 1B43A8: using guessed type int16_t word_1B43A8[8];
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B43C8: using guessed type int16_t word_1B43C8[8];


//----- (00104B2F) --------------------------------------------------------
int sub_104B2F()
{
  uint16_t i; // dx
  int result; // eax

  for ( i = 0; i < 0x10u; ++i )
  {
    result = i;
    dword_1ACF20[result] = (int)&dword_1ACEBC[result];
    dword_1ACEBC[result] = 0;
    byte_1ACF60[i] = 2;
  }
  return result * 4;
}
// 104B38: conditional instruction was optimized away because dx.2<10u
// 1ACEBC: using guessed type int dword_1ACEBC[];
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00104B6B) --------------------------------------------------------
unsigned int sub_104B6B(unsigned int result)
{
  int v1; // edx

  if ( (uint16_t)result < 0x10u )
  {
    v1 = (uint16_t)result;
    result = 4 * (uint16_t)result;
    dword_1ACF20[result / 4] = (int)&dword_1ACEBC[result / 4];
    dword_1ACEBC[result / 4] = 0;
    byte_1ACF60[v1] = 2;
  }
  return result;
}
// 1ACEBC: using guessed type int dword_1ACEBC[];
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00104BD7) --------------------------------------------------------
char sub_104BD7()
{
  int v0; // eax
  uint8_t v1; // dl
  uint16_t v2; // ax
  uint16_t v4; // [esp+0h] [ebp-4h] BYREF

  v0 = fmtTextState_1ACF14;
  ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  v1 = *(_BYTE *)(intptr_t)*(uint32_t *)(v0 + 2);
  if ( v1 == 54 )
  {
    LOBYTE(v2) = sub_10544B(&v4);
    if ( (_BYTE)v2 && v4 <= 7u )
    {
      LOBYTE(v2) = v4;
      *(_BYTE *)(dword_1ACF00 + 3) = v4;
    }
  }
  else
  {
    v2 = v1 - 48;
    v4 = v2;
    if ( v2 <= 5u )
    {
      LOBYTE(v2) = dword_1ACF00;
      *(_BYTE *)(dword_1ACF00 + 2) = v1;
    }
  }
  return v2;
}
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00104C2C) --------------------------------------------------------
char sub_104C2C()
{
  int v0; // ebx
  char *v1; // ecx
  char v2; // dl
  int v3; // eax
  int v4; // ebx
  char result; // al
  _BOOL1 v6; // zf
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  uint16_t v13; // [esp+0h] [ebp-20h] BYREF
  uint16_t v14; // [esp+4h] [ebp-1Ch] BYREF
  uint16_t v15; // [esp+8h] [ebp-18h] BYREF
  uint16_t v16; // [esp+Ch] [ebp-14h] BYREF
  uint16_t v17; // [esp+10h] [ebp-10h] BYREF
  uint16_t v18; // [esp+14h] [ebp-Ch] BYREF
  uint16_t v19; // [esp+18h] [ebp-8h] BYREF
  uint16_t v20; // [esp+1Ch] [ebp-4h] BYREF

  v0 = fmtTextState_1ACF14;
  ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  byte_1ACF74 = 0;
  v1 = ((char *)(uintptr_t)*(uint32_t *)(v0 + 2));
  v2 = *v1;
  if ( sub_10544B(&v15) )
    v3 = sub_104F6A(v15);
  else
    v3 = 0;
  v4 = v3;
  result = v2;
  if ( (uint8_t)v2 >= 0x35u )
  {
    if ( (uint8_t)v2 <= 0x35u )
    {
      if ( sub_10544B(&v17) )
        v7 = sub_104F6A(v17);
      else
        v7 = 0;
      result = v4 == v7;
      goto LABEL_21;
    }
    if ( (uint8_t)v2 >= 0x38u )
    {
      if ( (uint8_t)v2 <= 0x38u )
      {
        if ( sub_10544B(&v19) )
          v10 = sub_104F6A(v19);
        else
          v10 = 0;
        result = v4 > v10;
      }
      else if ( (uint8_t)v2 <= 0x39u )
      {
        if ( sub_10544B(&v16) )
          v11 = sub_104F6A(v16);
        else
          v11 = 0;
        result = v4 <= v11;
      }
      else
      {
        if ( v2 != 65 )
          return result;
        if ( sub_10544B(&v18) )
          v12 = sub_104F6A(v18);
        else
          v12 = 0;
        result = v4 >= v12;
      }
LABEL_21:
      byte_1ACF74 = result;
      return result;
    }
    if ( (uint8_t)v2 > 0x36u )
    {
      if ( sub_10544B(&v20) )
        v9 = sub_104F6A(v20);
      else
        v9 = 0;
      result = v4 < v9;
      goto LABEL_21;
    }
    if ( sub_10544B(&v13) )
      v8 = sub_104F6A(v13);
    else
      v8 = 0;
    v6 = v4 == v8;
LABEL_20:
    result = !v6;
    goto LABEL_21;
  }
  if ( (uint8_t)v2 < 0x32u )
  {
    if ( (uint8_t)v2 < 0x30u )
      return result;
    if ( (uint8_t)v2 <= 0x30u )
    {
      v6 = v4 == 0;
      goto LABEL_20;
    }
    result = byte_1ACF75;
LABEL_51:
    byte_1ACF74 = result;
    *(_DWORD *)(fmtTextState_1ACF14 + 2) = v1;
    return result;
  }
  if ( (uint8_t)v2 <= 0x32u )
  {
    result = byte_1ACF74 == 0;
    goto LABEL_51;
  }
  if ( (uint8_t)v2 <= 0x33u )
  {
    *(_DWORD *)(fmtTextState_1ACF14 + 2) = v1;
    LOWORD(v4) = (uint8_t)byte_1ACF74;
  }
  result = sub_10544B(&v14);
  if ( result )
  {
    result = sub_104FEB(v4, v14);
    goto LABEL_21;
  }
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF74: using guessed type char byte_1ACF74;
// 1ACF75: using guessed type char byte_1ACF75;


//----- (00104DE7) --------------------------------------------------------
int sub_104DE7()
{
  int result; // eax
  uint8_t v1; // dl
  int16_t v2; // cx

  result = fmtTextState_1ACF14;
  v1 = *(_BYTE *)(*(_DWORD *)(fmtTextState_1ACF14 + 2) + 1);
  v2 = *(_WORD *)dword_1ACF08 - *(_WORD *)(fmtTextState_1ACF14 + 6);
  if ( v1 < 0x69u )
  {
    if ( v1 < 0x4Cu )
    {
      if ( v1 == 73 )
        *(_WORD *)(fmtTextState_1ACF14 + 33) = v2 - *(_WORD *)(fmtTextState_1ACF14 + 37);
    }
    else if ( v1 <= 0x4Cu )
    {
      *(_WORD *)(fmtTextState_1ACF14 + 37) = v2;
    }
    else if ( v1 >= 0x52u )
    {
      if ( v1 <= 0x52u )
      {
        *(_WORD *)(fmtTextState_1ACF14 + 35) = *(_WORD *)(fmtTextState_1ACF14 + 14) - v2;
      }
      else if ( v1 == 84 && word_1838F7 < 10 )
      {
        result = word_1838F7;
        word_1838F9[word_1838F7++] = *(_WORD *)dword_1ACF08;
        if ( word_1838F7 > 1 )
          return qsort(word_1838F9, word_1838F7, 2, sub_1067BB);
      }
    }
  }
  else
  {
    if ( v1 <= 0x69u )
    {
      *(_WORD *)(fmtTextState_1ACF14 + 33) = 0;
      return result;
    }
    if ( v1 >= 0x6Du )
    {
      if ( v1 <= 0x6Du )
      {
        *(_WORD *)(fmtTextState_1ACF14 + 37) = 0;
      }
      else
      {
        if ( v1 < 0x72u )
          return result;
        if ( v1 > 0x72u )
        {
          if ( v1 == 116 )
            word_1838F7 = 0;
          return result;
        }
      }
      result = fmtTextState_1ACF14;
      *(_WORD *)(fmtTextState_1ACF14 + 35) = 0;
      return result;
    }
    if ( v1 == 108 )
      *(_WORD *)(fmtTextState_1ACF14 + 37) = 0;
  }
  return result;
}
// 133EF4: using guessed type int qsort(_DWORD, _DWORD, _DWORD, _DWORD);
// 1838F7: using guessed type int16_t word_1838F7;
// 1838F9: using guessed type int16_t word_1838F9[10];
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00104F19) --------------------------------------------------------
int sub_104F19()
{
  uint16_t v1; // [esp+0h] [ebp-4h] BYREF

  if ( sub_10544B(&v1) )
    return sub_104F6A(v1);
  else
    return 0;
}


//----- (00104F6A) --------------------------------------------------------
int sub_104F6A( unsigned int a1)
{
  int result; // eax

  result = 0;
  if ( a1 < 0x10u )
  {
    switch ( byte_1ACF60[a1] )
    {
      case 2:
        result = *(_DWORD *)dword_1ACF20[a1];
        break;
      case 3:
        result = *(uint16_t *)dword_1ACF20[a1];
        break;
      case 4:
        result = *(int16_t *)dword_1ACF20[a1];
        break;
      case 6:
        result = *(char *)dword_1ACF20[a1];
        break;
      default:
        result = *(uint8_t *)dword_1ACF20[a1];
        break;
    }
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00104FEB) --------------------------------------------------------
char sub_104FEB( unsigned int a1, int a2)
{
  char result; // al
  char v3; // bl
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 >= 0x10u )
    return 0;
  v3 = byte_1ACF60[a1] - 1;
  v4 = a1;
  switch ( v3 )
  {
    case 1:
      *(_DWORD *)dword_1ACF20[v4] = a2;
      result = 1;
      break;
    case 2:
    case 3:
      *(_WORD *)dword_1ACF20[v4] = a2;
      result = 1;
      break;
    case 4:
    case 5:
      *(_BYTE *)dword_1ACF20[v4] = a2;
      result = 1;
      break;
    default:
      return 0;
  }
  return result;
}
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (00105089) --------------------------------------------------------
void sub_105089(int a1, int a2, int a3)
{
  int v3; // eax
  uint8_t v4; // bl
  char v5; // al
  int v6; // eax
  int v7; // eax
  char *v8; // eax
  unsigned int v9; // eax
  unsigned int v10; // ecx
  char *v11; // ecx
  int v12; // eax
  int v13; // eax
  _BOOL1 v14; // zf
  int v15; // eax
  char *v16; // edx
  _BOOL1 v17; // zf
  char v18; // dl
  uint16_t v19; // ax
  int v20; // [esp+0h] [ebp-1Ch]
  int v21; // [esp+4h] [ebp-18h]
  uint16_t v22; // [esp+8h] [ebp-14h] BYREF
  uint16_t v23; // [esp+Ch] [ebp-10h] BYREF
  uint16_t v24; // [esp+10h] [ebp-Ch] BYREF
  int v25; // [esp+14h] [ebp-8h] BYREF
  uint16_t v26; // [esp+18h] [ebp-4h] BYREF

  v3 = fmtTextState_1ACF14;
  ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  v4 = *(_BYTE *)(intptr_t)*(uint32_t *)(v3 + 2);
  if ( aFirst[v4] == 48 )
    v5 = 1;
  else
    v5 = sub_10544B((uint16_t *)&v25);
  if ( v5 )
  {
    switch ( v4 )
    {
      case 'A':
        if ( (uint16_t)v25 < 0x10u )
          v20 = dword_1ACF20[(uint16_t)v25];
        v6 = v20;
        goto LABEL_9;
      case 'B':
        v7 = sub_104F6A(v25);
        byte_1ACF75 = v7 != 1;
        itoa(v7, byte_1ACF98, 10, a2);
        ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
        v8 = byte_1ACF98;
        goto LABEL_24;
      case 'C':
        v12 = sub_104F6A(v25);
        byte_1ACF75 = v12 != 1;
        v10 = v12;
        goto LABEL_15;
      case 'D':
        v9 = sub_104F6A(v25);
        byte_1ACF75 = v9 != 1;
        v10 = v9;
        if ( v9 > 0xA )
        {
LABEL_15:
          itoa(v10, byte_1ACF98, 10, v10);
          v13 = (uint8_t)byte_1ACF97[strlen(byte_1ACF98)];
          v25 = v13 - 48;
          sprintf(&unk_1ACF78, "%s\a^2.%s\a^0.", byte_1ACF98, off_183871[(uint16_t)(v13 - 48)]);
          ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
          v8 = (char *)&unk_1ACF78;
        }
        else
        {
          v11 = off_183899[v9];
          ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
          v8 = v11;
        }
        goto LABEL_24;
      case 'E':
        v14 = byte_1ACF75 == 0;
        goto LABEL_17;
      case 'F':
        v14 = sub_104F6A(v25) == 1;
LABEL_17:
        if ( v14 )
          break;
        v15 = fmtTextState_1ACF14;
        v16 = (char *)&unk_18386C;
        goto LABEL_23;
      case 'G':
        v17 = byte_1ACF75 == 0;
        goto LABEL_21;
      case 'H':
        v17 = sub_104F6A(v25) == 1;
LABEL_21:
        if ( v17 )
          break;
        v15 = fmtTextState_1ACF14;
        v16 = (char *)&unk_18386E;
LABEL_23:
        ++*(_DWORD *)(v15 + 2);
        v8 = v16;
LABEL_24:
        sub_1054E1((int)v8);
        break;
      case 'I':
        if ( !byte_1ACF75 )
          goto LABEL_10;
        if ( (uint16_t)v25 < 0x10u )
          a3 = dword_1ACF20[(uint16_t)v25];
        v6 = a3;
        goto LABEL_9;
      case 'J':
        v18 = sub_104F6A(v25) != 1;
        if ( !sub_10544B(&v26) )
          break;
        v19 = v26;
        goto LABEL_32;
      case 'K':
        if ( byte_1ACF75 )
          goto LABEL_10;
        if ( (uint16_t)v25 < 0x10u )
          v21 = dword_1ACF20[(uint16_t)v25];
        v6 = v21;
        goto LABEL_9;
      case 'L':
        v18 = sub_104F6A(v25) == 1;
        if ( !sub_10544B(&v23) )
          break;
        v19 = v23;
        goto LABEL_32;
      case 'M':
        if ( !byte_1ACF74 )
          goto LABEL_10;
        if ( (uint16_t)v25 < 0x10u )
          a1 = dword_1ACF20[(uint16_t)v25];
        v6 = a1;
        goto LABEL_9;
      case 'N':
        v18 = sub_104F6A(v25) != 0;
        if ( !sub_10544B(&v24) )
          break;
        v19 = v24;
        goto LABEL_32;
      case 'O':
        if ( byte_1ACF74 )
        {
LABEL_10:
          ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
        }
        else
        {
          if ( (uint16_t)v25 < 0x10u )
            a2 = dword_1ACF20[(uint16_t)v25];
          v6 = a2;
LABEL_9:
          sub_1054B7(v6);
        }
        break;
      case 'P':
        v18 = sub_104F6A(v25) == 0;
        if ( !sub_10544B(&v22) )
          break;
        v19 = v22;
LABEL_32:
        sub_10541B(v19, v18, v4);
        break;
      case 'Q':
        word_1ACF76 = 1;
        break;
      case 'R':
        word_1ACF76 = 2;
        break;
      case 'S':
        word_1ACF76 = 3;
        break;
      case 'T':
        word_1ACF76 = 0;
        break;
      default:
        break;
    }
  }
  return;   /* wave 184: 104385 is the epilogue */
}
// 1050F9: v20 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1052D5: v21 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 183871: using guessed type char *off_183871[21];
// 183899: using guessed type char *off_183899[11];
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF20: using guessed type int dword_1ACF20[16];
// 1ACF74: using guessed type char byte_1ACF74;
// 1ACF75: using guessed type char byte_1ACF75;
// 1ACF76: using guessed type int16_t word_1ACF76;


//----- (001053DA) --------------------------------------------------------
char sub_1053DA( int a1, int a2)
{
  char result; // al
  uint16_t v4; // [esp+0h] [ebp-4h] BYREF

  result = sub_10544B(&v4);
  if ( result )
  {
    if ( a1 )
    {
      if ( v4 < 0x10u )
        a2 = dword_1ACF20[v4];
      return sub_1054B7(a2);
    }
    else
    {
      result = fmtTextState_1ACF14;
      ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
    }
  }
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (0010541B) --------------------------------------------------------
int sub_10541B( unsigned int a1, int a2, int a3)
{
  int result; // eax

  if ( a2 )
  {
    if ( a1 < 0x10u )
      a3 = dword_1ACF20[a1];
    ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
    return sub_1054E1(a3);
  }
  else
  {
    result = fmtTextState_1ACF14;
    ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  }
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF20: using guessed type int dword_1ACF20[16];


//----- (0010544B) --------------------------------------------------------
char sub_10544B(uint16_t *a1)
{
  int v2; // eax
  uint8_t *v3; // eax
  uint8_t *v4; // ebx
  uint8_t v5; // al
  uint16_t v6; // ax

  v2 = fmtTextState_1ACF14;
  ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  v3 = ((uint8_t *)(uintptr_t)*(uint32_t *)(v2 + 2));
  v4 = v3;
  while ( *v3 == 32 )
    ++v3;
  if ( *v3 )
    v4 = v3;
  *(_DWORD *)(fmtTextState_1ACF14 + 2) = v4;
  v5 = toupper(*v4, a1);
  if ( v5 < 0x30u || v5 > 0x39u )
  {
    if ( v5 < 0x41u || v5 > 0x5Au )
      return 0;
    v6 = v5 - 55;
  }
  else
  {
    v6 = v5 - 48;
  }
  if ( v6 < 0x10u )
  {
    *a1 = v6;
    return 1;
  }
  return 0;
}
// 13E22A: using guessed type int toupper(_DWORD, _DWORD);
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (001054B7) --------------------------------------------------------
int sub_1054B7(int a1)
{
  int result; // eax

  result = fmtTextState_1ACF14;
  ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  if ( *(int16_t *)(result + 41) < 10 )
  {
    *(_DWORD *)(result + 4 * *(int16_t *)(result + 41) + 43) = *(_DWORD *)(result + 2);
    *(_DWORD *)(result + 2) = a1;
    ++*(_WORD *)(result + 41);
  }
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (001054E1) --------------------------------------------------------
int sub_1054E1(int a1)
{
  int result; // eax

  result = fmtTextState_1ACF14;
  if ( *(int16_t *)(fmtTextState_1ACF14 + 41) < 10 )
  {
    *(_DWORD *)(fmtTextState_1ACF14 + 4 * *(int16_t *)(fmtTextState_1ACF14 + 41) + 43) = *(_DWORD *)(fmtTextState_1ACF14 + 2);
    *(_DWORD *)(result + 2) = a1;
    ++*(_WORD *)(result + 41);
  }
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105508) --------------------------------------------------------
char sub_105508()
{
  int v0; // eax

  v0 = fmtTextState_1ACF14;
  if ( *(int16_t *)(fmtTextState_1ACF14 + 41) <= 0 )
    return 0;
  --*(_WORD *)(fmtTextState_1ACF14 + 41);
  *(_DWORD *)(v0 + 2) = *(_DWORD *)(v0 + 4 * *(int16_t *)(v0 + 41) + 43);
  --*(_DWORD *)(v0 + 2);
  return 1;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105533) --------------------------------------------------------
void sub_105533()
{
  _BYTE *v0; // edx
  _BYTE *v1; // edx
  char *v2; // esi
  uint8_t v3; // cl
  uint8_t v4; // bl
  char v5; // al
  _BYTE *v6; // eax
  uint16_t v7; // si
  uint8_t v8; // al
  _BOOL1 v9; // zf
  char v10; // al
  int v11; // edx
  int v12; // edx
  uint8_t v13; // dh
  unsigned int v14; // eax
  unsigned int v15; // edx
  int v16; // ecx
  int v17; // ecx
  unsigned int v18; // edx
  int v19; // ebx
  _BYTE *v20; // eax
  int v21; // eax
  unsigned int v22; // [esp+0h] [ebp-Ch] BYREF
  char v23[4]; // [esp+4h] [ebp-8h] BYREF
  char v24; // [esp+8h] [ebp-4h]

  v0 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
  if ( *v0 == 7 )
    *(_DWORD *)(fmtTextState_1ACF14 + 2) = v0 + 1;
  v1 = (_BYTE *)(uint16_t)(480 - *(_WORD *)(dword_1ACF00 + 5));
  *(_WORD *)(fmtTextState_1ACF14 + 12) = (_WORD)v1;
LABEL_4:
  v2 = aFrtxyshvpimoc;
  v3 = toupper(*(uint8_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2), v1);
  v4 = v3;
  do
  {
    v5 = *v2;
    if ( *v2 == v3 )
      goto LABEL_8;
    ++v2;
  }
  while ( v5 );
  v2 = 0;
LABEL_8:
  if ( !v2 )
  {
    while ( 1 )
    {
      v6 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
      if ( *v6 == 7 || *v6 == 46 || !*v6 )
        break;
      *(_DWORD *)(fmtTextState_1ACF14 + 2) = v6 + 1;
    }
    if ( v24 )
    {
      if ( word_1838F7 > 1 )
        qsort(word_1838F9, word_1838F7, 2, sub_1067BB);
    }
    return;   /* wave 183: JUMPOUT(0x104385) = shared epilog (leave/pop/retn); as a no-op the parser ran past the text */
  }
  if ( v3 == 84 )
    word_1838F7 = 0;
  v24 = 0;
  v7 = 0;
  while ( 1 )
  {
    ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
    ++v7;
    v8 = sub_10599E((int *)&v22, v23);
    if ( v4 < 0x50u )
    {
      if ( v4 >= 0x48u )
      {
        if ( v4 <= 0x48u )
        {
          v13 = v8;
          v14 = v22;
          if ( !v13 )
          {
            if ( v23[0] )
              v14 = *(int16_t *)(dword_1ACF08 + 22) + v22;
            if ( v14 < 0x40 )
              *(_WORD *)(dword_1ACF08 + 22) = v14;
          }
          v4 = 83;
          goto LABEL_94;
        }
        if ( v4 < 0x4Du )
        {
          if ( v4 == 73 )
          {
            v18 = v22;
            if ( v23[0] )
              v18 = *(int16_t *)(fmtTextState_1ACF14 + 33) + v22;
            v19 = v18 + *(int16_t *)(fmtTextState_1ACF14 + 37);
            if ( *(int16_t *)(fmtTextState_1ACF14 + 14) > v19 + *(int16_t *)(fmtTextState_1ACF14 + 35) )
            {
              if ( v19 < 0 )
                LOWORD(v18) = *(_WORD *)(fmtTextState_1ACF14 + 37);
              *(_WORD *)(fmtTextState_1ACF14 + 33) = v18;
            }
            sub_106AF3();
            goto LABEL_68;
          }
        }
        else
        {
          if ( v4 <= 0x4Du )
          {
            v4 = sub_105DEF(v4, v22, v7, v8, v23[0]);
            sub_106AF3();
            goto LABEL_94;
          }
          if ( v4 == 79 )
          {
            sub_105EDC(79, v22, v7, v8, v23[0]);
            goto LABEL_93;
          }
        }
        goto LABEL_94;
      }
      if ( v4 < 0x43u )
      {
        if ( v4 == 61 )
        {
          v10 = sub_105BA0(61, v22, v7, v8, v23[0]);
          goto LABEL_93;
        }
        goto LABEL_94;
      }
      if ( v4 <= 0x43u )
      {
        v10 = sub_105F89(v4, v22, v7, v8, (uint8_t)v23[0]);
        goto LABEL_93;
      }
      v9 = v4 == 70;
    }
    else
    {
      if ( v4 <= 0x50u )
      {
        v17 = v22;
        if ( v8 )
        {
          *(_WORD *)(fmtTextState_1ACF14 + 31) = *(_WORD *)(fmtTextState_1ACF14 + 29);
        }
        else
        {
          if ( v23[0] )
            v17 = v22 + *(int16_t *)(fmtTextState_1ACF14 + 31);
          if ( (int)abs32(v17) < 64 )
            *(_WORD *)(fmtTextState_1ACF14 + 31) = v17;
        }
        goto LABEL_68;
      }
      if ( v4 >= 0x56u )
      {
        if ( v4 <= 0x56u )
        {
          v16 = v22;
          if ( !v8 )
          {
            if ( v23[0] )
              v16 = v22 + *(int16_t *)(fmtTextState_1ACF14 + 29);
            if ( (int)abs32(v16) < 64 )
              *(_WORD *)(fmtTextState_1ACF14 + 29) = v16;
          }
          v4 = 80;
          goto LABEL_94;
        }
        if ( v4 < 0x59u )
        {
          if ( v4 == 88 )
          {
            if ( v23[0] )
              v11 = *(int16_t *)dword_1ACF08;
            else
              v11 = *(int16_t *)(fmtTextState_1ACF14 + 6);
            v12 = v22 + v11;
            if ( v12 >= *(int16_t *)(fmtTextState_1ACF14 + 6) && v12 <= *(int16_t *)(fmtTextState_1ACF14 + 8) )
              *(_WORD *)dword_1ACF08 = v12;
            v4 = 89;
          }
          goto LABEL_94;
        }
        if ( v4 <= 0x59u )
        {
          v10 = sub_105CA4(v4, v22, v7, v8, v23[0]);
          goto LABEL_93;
        }
        if ( v4 == 94 )
        {
          v10 = sub_105B24(94, v22, v7, v8, (uint8_t)v23[0]);
          goto LABEL_93;
        }
        goto LABEL_94;
      }
      if ( v4 >= 0x53u )
      {
        if ( v4 <= 0x53u )
        {
          v15 = v22;
          if ( v8 )
          {
            *(_WORD *)(dword_1ACF00 + 11) = *(_WORD *)(dword_1ACF08 + 22);
          }
          else
          {
            if ( v23[0] )
              v15 = v22 + *(int16_t *)(dword_1ACF00 + 11);
            if ( v15 < 0x40 )
              *(_WORD *)(dword_1ACF00 + 11) = v15;
          }
LABEL_68:
          v4 = 0;
          goto LABEL_94;
        }
        if ( v4 == 84 )
        {
          v24 = 1;
          v10 = sub_105BFB(84, v22, v7, v8, v23[0]);
          goto LABEL_93;
        }
        goto LABEL_94;
      }
      v9 = v4 == 82;
    }
    if ( v9 )
    {
      v10 = sub_105A2C(v4, v22, v7, v8, v23[0]);
LABEL_93:
      v4 = v10;
    }
LABEL_94:
    v20 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
    v1 = v20;
    while ( *v20 == 32 )
      ++v20;
    if ( *v20 )
      v1 = v20;
    v21 = fmtTextState_1ACF14;
    *(_DWORD *)(fmtTextState_1ACF14 + 2) = v1;
    if ( *v1 != 44 )
    {
      if ( v4 == 79 )
      {
        v1 = (_BYTE *)((int (*)())(void*)PrintWrappedTextAlt_103D53)(*(_BYTE *)(v21 + 39), *(_DWORD *)(v21 + 16), *(_BYTE *)(v21 + 20));
        *(_DWORD *)(fmtTextState_1ACF14 + 2) = v1;
      }
      goto LABEL_4;
    }
  }
}
// 103D53: using guessed type _DWORD PrintWrappedTextAlt_103D53(char, _DWORD, char);
// 133EF4: using guessed type int qsort(_DWORD, _DWORD, _DWORD, _DWORD);
// 13E22A: using guessed type int toupper(_DWORD, _DWORD);
// 1838F7: using guessed type int16_t word_1838F7;
// 1838F9: using guessed type int16_t word_1838F9[10];
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (0010599E) --------------------------------------------------------
char sub_10599E(int *a1, _BYTE *a2)
{
  _BYTE *v3; // eax
  char v4; // cl
  _BYTE *v5; // esi
  char *v6; // esi
  char v7; // al

  v3 = (_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2);
  v4 = 1;
  v5 = v3;
  while ( *v3 == 32 )
    ++v3;
  if ( *v3 )
    v5 = v3;
  *(_DWORD *)(fmtTextState_1ACF14 + 2) = v5;
  *a2 = *v5 == 43 || *v5 == 45;
  *a1 = sub_12760B((char *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2));
  while ( 1 )
  {
    v6 = a1234567890;
    while ( 1 )
    {
      v7 = *v6;
      if ( *v6 == *(_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2) )
        break;
      ++v6;
      if ( !v7 )
      {
        v6 = 0;
        break;
      }
    }
    if ( !v6 )
      return v4;
    if ( *(_BYTE *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 2) != 32 )
      v4 = 0;
    ++*(_DWORD *)(fmtTextState_1ACF14 + 2);
  }
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105A2C) --------------------------------------------------------
char sub_105A2C( int a1, unsigned int a2, int a3, int a4, int a5)
{
  uint8_t *v5; // eax
  int16_t v6; // cx
  int v7; // ebx
  uint8_t *v8; // eax
  int v9; // edx
  int v10; // edx
  _WORD *v11; // eax
  int v12; // ebx

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  if ( a5 )
    a2 += *(uint8_t *)dword_1ACF00;
  if ( a2 <= 5 )
  {
    v5 = (uint8_t *)dword_1ACF00;
    v6 = (uint8_t)byte_18390D[*(uint8_t *)dword_1ACF00];
    *(_BYTE *)dword_1ACF00 = a2;
    v7 = *v5;
    v5[1] = a1 != 70;
    *(_WORD *)(dword_1ACF08 + 22) = word_1B43B8[v7];
    *(_DWORD *)(v5 + 7) = &byte_1B43D8[256 * *v5];
    sub_1049DB();
    v8 = (uint8_t *)dword_1ACF00;
    *(_WORD *)(dword_1ACF00 + 5) = word_1B43A8[*(uint8_t *)dword_1ACF00];
    v9 = fmtTextState_1ACF14;
    *(_WORD *)(fmtTextState_1ACF14 + 29) = *(_WORD *)(v8 + 5) + word_1B43C8[*v8];
    *(_WORD *)(v9 + 25) = 480 - *(_WORD *)(v8 + 5);
    v10 = (uint8_t)byte_18390D[*v8] - v6;
    if ( *(int16_t *)(dword_1ACF08 + 16) < v10 )
      *(_WORD *)(dword_1ACF08 + 16) = v10;
    v11 = (_WORD *)fmtTextState_1ACF14;
    v12 = *(int16_t *)fmtTextState_1ACF14 - v10;
    if ( v12 < 0 )
    {
      *(_WORD *)(dword_1ACF08 + 16) = *(_WORD *)fmtTextState_1ACF14;
      *v11 = 0;
    }
    else
    {
      *(_WORD *)fmtTextState_1ACF14 = v12;
    }
  }
  return 0;
}
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1B43A8: using guessed type int16_t word_1B43A8[8];
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B43C8: using guessed type int16_t word_1B43C8[8];


//----- (00105B24) --------------------------------------------------------
char sub_105B24(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // edi
  int v6; // ebx
  uint8_t *v7; // eax

  if ( a2 )
  {
    unk_1ACFA8 = *(_DWORD *)dword_1ACF00;
    unk_1ACFAC = *(_DWORD *)(dword_1ACF00 + 4);
    unk_1ACFB0 = *(_DWORD *)(dword_1ACF00 + 8);
    unk_1ACFB4 = *(_BYTE *)(dword_1ACF00 + 12);
    v6 = *(uint8_t *)dword_1ACF00 - a2;
    if ( v6 >= 0 )
    {
      if ( v6 >= 6 )
        *(_BYTE *)dword_1ACF00 = 5;
      else
        *(_BYTE *)dword_1ACF00 = v6;
    }
    else
    {
      *(_BYTE *)dword_1ACF00 = 0;
    }
    v7 = (uint8_t *)dword_1ACF00;
    *(_WORD *)(dword_1ACF08 + 22) = word_1B43B8[*(uint8_t *)dword_1ACF00];
    *(_DWORD *)(v7 + 7) = &byte_1B43D8[256 * *v7];
    sub_1049DB();
  }
  else
  {
    v5 = dword_1ACF00;
    *(_DWORD *)dword_1ACF00 = unk_1ACFA8;
    v5 += 4;
    *(_DWORD *)v5 = unk_1ACFAC;
    v5 += 4;
    *(_DWORD *)v5 = unk_1ACFB0;
    *(_BYTE *)(v5 + 4) = unk_1ACFB4;
  }
  return 0;
}
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1B43B8: using guessed type int16_t word_1B43B8[];


//----- (00105BA0) --------------------------------------------------------
char sub_105BA0(int a1, int a2, int a3, int a4, int a5)
{
  char result; // al

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  if ( a3 == 1 )
  {
    if ( !a4 )
      word_1ACFB5 = abs32(a2);
  }
  else
  {
    if ( a3 == 2 && (uint16_t)word_1ACFB5 < 0x10u )
    {
      if ( a5 )
        a2 += sub_104F6A(word_1ACFB5);
      sub_104FEB(word_1ACFB5, a2);
    }
    return 0;
  }
  return result;
}
// 1ACFB5: using guessed type int16_t word_1ACFB5;


//----- (00105BFB) --------------------------------------------------------
char sub_105BFB( int a1, int a2, int a3, int a4, int a5)
{
  int v5; // eax
  int v6; // edx

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  if ( word_1838F7 >= 10 )
    return 0;
  if ( a5 )
    v5 = *(int16_t *)dword_1ACF08;
  else
    v5 = *(int16_t *)(fmtTextState_1ACF14 + 6);
  v6 = v5 + a2;
  if ( v6 >= *(int16_t *)(fmtTextState_1ACF14 + 6) && v6 <= *(int16_t *)(fmtTextState_1ACF14 + 8) && !a4 )
    word_1838F9[word_1838F7++] = v6;
  return a1;
}
// 1838F7: using guessed type int16_t word_1838F7;
// 1838F9: using guessed type int16_t word_1838F9[10];
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105CA4) --------------------------------------------------------
char sub_105CA4(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // eax
  int v6; // edx
  int v7; // ebx
  int v8; // edx

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  if ( a5 )
    v5 = *(int16_t *)fmtTextState_1ACF14;
  else
    v5 = *(int16_t *)(fmtTextState_1ACF14 + 10);
  v6 = v5 + a2;
  if ( v6 <= *(int16_t *)(fmtTextState_1ACF14 + 12) )
  {
    if ( v6 < 0 )
      LOWORD(v6) = 0;
  }
  else
  {
    LOWORD(v6) = *(_WORD *)(fmtTextState_1ACF14 + 12);
  }
  v7 = *(int16_t *)(fmtTextState_1ACF14 + 10);
  *(_WORD *)fmtTextState_1ACF14 = v6;
  v8 = v7 - (int16_t)v6;
  if ( v8 > 0 && v8 > *(int16_t *)(dword_1ACF08 + 16) )
    *(_WORD *)(dword_1ACF08 + 16) = v8;
  return 0;
}
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105D74) --------------------------------------------------------
char sub_105D74(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // esi

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v5 = a2;
  if ( !a4 )
  {
    if ( a5 )
      v5 = a2 + *(int16_t *)(fmtTextState_1ACF14 + 29);
    if ( (int)abs32(v5) < 64 )
      *(_WORD *)(fmtTextState_1ACF14 + 29) = v5;
  }
  return 80;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105DAC) --------------------------------------------------------
char sub_105DAC(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // esi
  int v6; // eax

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v5 = a2;
  if ( a4 )
  {
    v6 = fmtTextState_1ACF14;
    LOWORD(v5) = *(_WORD *)(fmtTextState_1ACF14 + 29);
LABEL_7:
    *(_WORD *)(v6 + 31) = v5;
    return 0;
  }
  if ( a5 )
    v5 = a2 + *(int16_t *)(fmtTextState_1ACF14 + 31);
  if ( (int)abs32(v5) < 64 )
  {
    v6 = fmtTextState_1ACF14;
    goto LABEL_7;
  }
  return 0;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105DEF) --------------------------------------------------------
char sub_105DEF(int a1, int a2, int a3, int a4, int a5)
{
  char result; // al

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( !a4 )
  {
    if ( a3 == 1 )
    {
      if ( a5 )
        a2 += *(int16_t *)(fmtTextState_1ACF14 + 37);
      if ( a2 < *(int16_t *)(fmtTextState_1ACF14 + 14) )
      {
        *(_WORD *)(fmtTextState_1ACF14 + 37) = a2 < 0 ? 0 : a2;
        if ( *(int16_t *)(fmtTextState_1ACF14 + 6) + *(int16_t *)(fmtTextState_1ACF14 + 37) >= *(int16_t *)(fmtTextState_1ACF14 + 8)
                                                                               + *(int16_t *)(fmtTextState_1ACF14 + 35) )
          *(_WORD *)(fmtTextState_1ACF14 + 35) = 0;
      }
    }
    else
    {
      if ( a5 )
        a2 += *(int16_t *)(fmtTextState_1ACF14 + 35);
      if ( a2 >= 0 && a2 < *(int16_t *)(fmtTextState_1ACF14 + 14) - *(int16_t *)(fmtTextState_1ACF14 + 37) )
        *(_WORD *)(fmtTextState_1ACF14 + 35) = a2;
    }
  }
  if ( a3 != 1 )
    return 73;
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105E99) --------------------------------------------------------
char sub_105E99(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // ebx

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  if ( a5 )
    a2 += *(int16_t *)(fmtTextState_1ACF14 + 33);
  v5 = a2 + *(int16_t *)(fmtTextState_1ACF14 + 37);
  if ( v5 + *(int16_t *)(fmtTextState_1ACF14 + 35) < *(int16_t *)(fmtTextState_1ACF14 + 14) )
  {
    if ( v5 < 0 )
      LOWORD(a2) = *(_WORD *)(fmtTextState_1ACF14 + 37);
    *(_WORD *)(fmtTextState_1ACF14 + 33) = a2;
  }
  return 0;   /* wave 181: tail loc_105DE8 `xor     al, al` */
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105EDC) --------------------------------------------------------
void sub_105EDC(int a1, int a2, unsigned int a3, int a4, int a5)
{
  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  if ( !a4 )
  {
    if ( a3 < 2u )
    {
      if ( a3 == 1 )
      {
        if ( a5 )
          a2 += *(int16_t *)(fmtTextState_1ACF14 + 6);
        if ( (unsigned int)a2 < 0x280 )
          *(_WORD *)(fmtTextState_1ACF14 + 6) = a2;
      }
    }
    else if ( a3 <= 2u )
    {
      if ( a5 )
        a2 += *(int16_t *)(fmtTextState_1ACF14 + 10);
      if ( (unsigned int)a2 < 0x1E0 )
        *(_WORD *)(fmtTextState_1ACF14 + 10) = a2;
    }
    else if ( a3 == 3 )
    {
      if ( a5 )
        a2 += *(int16_t *)(fmtTextState_1ACF14 + 14);
      if ( a2 > 0 && a2 <= 640 )
        *(_WORD *)(fmtTextState_1ACF14 + 14) = a2;
    }
  }
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;


//----- (00105F89) --------------------------------------------------------
char sub_105F89(int a1, int a2, int a3, int a4, int a5)
{
  char result; // al

  if ( !dword_1ACF70 )
    return 0;
  if ( a3 == 1 )
  {
    if ( a4 )
      dword_1ACFB7 = 0;
    else
      dword_1ACFB7 = a2;
  }
  else if ( a3 == 2 || a4 )
  {
    sub_1068F1();
    dword_1ACF70(fmtTextState_1ACF14, dword_1ACFB7, a2);
    return 0;
  }
  return result;
}
// 1ACF70: invalid function type '?' has been ignored
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF70: using guessed type int (*dword_1ACF70)(_DWORD, _DWORD, _DWORD);
// 1ACFB7: using guessed type int dword_1ACFB7;


//----- (00105FE9) --------------------------------------------------------
void sub_105FE9( unsigned int a1)
{
  int16_t v1; // bx

  v1 = *(_WORD *)(dword_1ACF08 + 4) - *(_WORD *)(dword_1ACF08 + 2) + 1 - *(_WORD *)(dword_1ACF08 + 20);
  if ( a1 && *(int16_t *)(dword_1ACF08 + 12) > 0 && v1 > 0 )
  {
    if ( a1 < 2u )
    {
      *(_WORD *)dword_1ACEFC += v1;
    }
    else if ( a1 <= 2u )
    {
      *(_WORD *)dword_1ACEFC += v1 / 2;
    }
    else if ( a1 == 3 )
    {
      sub_106053(v1);
    }
  }
}
// 106021: conditional instruction was optimized away because dl.1==1
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF08: using guessed type int dword_1ACF08;


//----- (00106053) --------------------------------------------------------
void sub_106053( int a1)
{
  int v2; // ebx
  unsigned int v3; // edx
  unsigned int v4; // edx
  uint16_t v5; // si
  unsigned int v6; // eax
  uint16_t v7; // [esp+0h] [ebp-Ch]
  int v8; // [esp+4h] [ebp-8h]
  char v9; // [esp+8h] [ebp-4h]

  if ( *(_WORD *)(dword_1ACF08 + 14)
    && (v2 = *(int16_t *)(dword_1ACF08 + 14),
        v2 <= (int)(*(int16_t *)(dword_1ACF08 + 12)
                  - (__CFSHL__((uint64_t)*(int16_t *)(dword_1ACF08 + 12) >> 32, 2)
                   + 4 * ((uint64_t)*(int16_t *)(dword_1ACF08 + 12) >> 32))) >> 2) )
  {
    if ( v2 <= (int)(*(int16_t *)(dword_1ACF08 + 12)
                   - (__CFSHL__((uint64_t)*(int16_t *)(dword_1ACF08 + 12) >> 32, 3)
                    + 8 * ((uint64_t)*(int16_t *)(dword_1ACF08 + 12) >> 32))) >> 3 )
      v7 = 2;
    else
      v7 = 1;
  }
  else
  {
    v7 = 0;
  }
  v3 = dword_1ACEFC;
  v8 = 0;
  dword_1ACF04 = dword_1ACEFC + 8 * *(int16_t *)(dword_1ACF08 + 12);
  while ( *(_BYTE *)(v3 + 7) == 32 && v3 < dword_1ACF04 )
    v3 += 8;
  if ( v3 != dword_1ACF04 )
  {
    v4 = v3 + 8;
    v5 = 0;
    do
    {
      v6 = v4;
      v9 = byte_18391E[8 * v7 + v5];
      if ( (v9 & 2) != 0 && (uint16_t)++v8 > 3u )
      {
        v9 = 1;
        if ( !*(_WORD *)(dword_1ACF08 + 14) )
          break;
      }
      while ( v6 < dword_1ACF04 )
      {
        if ( *(_BYTE *)(v6 + 7) == 32 && (v9 & 1) != 0 || (v9 & 2) != 0 )
        {
          --a1;
          ++*(_WORD *)v6;
          if ( a1 <= 0 )
            break;
        }
        v6 += 8;
      }
      if ( !byte_18391E[8 * v7 + ++v5] )
        v5 = 0;
    }
    while ( a1 > 0 );
  }
  return;   /* wave 184: 104385 is the epilogue */
}
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF04: using guessed type int dword_1ACF04;
// 1ACF08: using guessed type int dword_1ACF08;


//----- (00106171) --------------------------------------------------------
void sub_106171()
{
  uint8_t v0; // al
  uint8_t v1; // al
  int16_t v2; // ax
  int16_t v3; // ax
  int16_t v4; // ax
  int16_t v5; // ax
  int v6; // esi
  int v7; // esi
  int16_t v8; // [esp+0h] [ebp-4h]

  if ( *(int16_t *)(dword_1ACF08 + 12) > 0 )
  {
    dword_1ACF10 = dword_1ACEFC;
    v8 = 0;
    dword_1ACF04 = 8 * *(int16_t *)(dword_1ACF08 + 12) + dword_1ACEFC;
    if ( *(_BYTE *)(fmtTextState_1ACF14 + 40) )
    {
      fontEffect_1B3E86 = *(_BYTE *)(dword_1ACF10 + 5) & 0xF;
      v0 = *(_BYTE *)(dword_1ACF10 + 5) & 0xE0;
      if ( v0 < 0x20u )
      {
        if ( !v0 )
          UseFontColors1_121B40();
      }
      else if ( v0 <= 0x20u )
      {
        UseFontColors2_121B8C();
      }
      else if ( v0 == 64 )
      {
        UseFontColors3_121BD8();
      }
      byte_1ACFBC = *(_BYTE *)(dword_1ACF10 + 5);
      sub_10688C(*(uint8_t *)(dword_1ACF10 + 4));
      byte_1ACFBB = *(_BYTE *)(dword_1ACF10 + 4);
      *(_BYTE *)(fmtTextState_1ACF14 + 40) = 0;
    }
    do
    {
      if ( byte_1ACFBC != *(_BYTE *)(dword_1ACF10 + 5) )
      {
        fontEffect_1B3E86 = *(_BYTE *)(dword_1ACF10 + 5) & 0xF;
        if ( (byte_1ACFBC & 0xE0) != (*(_BYTE *)(dword_1ACF10 + 5) & 0xE0) )
        {
          v1 = *(_BYTE *)(dword_1ACF10 + 5) & 0xE0;
          if ( v1 < 0x20u )
          {
            if ( !v1 )
              UseFontColors1_121B40();
          }
          else if ( v1 <= 0x20u )
          {
            UseFontColors2_121B8C();
          }
          else if ( v1 == 64 )
          {
            UseFontColors3_121BD8();
          }
        }
        byte_1ACFBC = *(_BYTE *)(dword_1ACF10 + 5);
      }
      if ( byte_1ACFBB != *(_BYTE *)(dword_1ACF10 + 4) )
      {
        sub_10688C(*(uint8_t *)(dword_1ACF10 + 4));
        byte_1ACFBB = *(_BYTE *)(dword_1ACF10 + 4);
      }
      v8 += *(_WORD *)dword_1ACF10;
      v2 = v8;
      if ( v8 > *(int16_t *)dword_1ACEFC )
        v2 = v8
           + (uint8_t)byte_1B43D8[256 * (*(_BYTE *)(dword_1ACF10 + 4) & 0x7F)
                                        + *(uint8_t *)(dword_1ACF10 + 7)];
      if ( v2 >= word_1ACF18 )
      {
        if ( v2 > word_1ACF1C )
          word_1ACF1C = v2;
      }
      else
      {
        word_1ACF18 = v2;
      }
      v3 = *(_WORD *)(dword_1ACF10 + 2);
      if ( v3 < word_1ACF1A )
        word_1ACF1A = *(_WORD *)(dword_1ACF10 + 2);
      v4 = word_1B43A8[*(_BYTE *)(dword_1ACF10 + 4) & 0x7F] + v3;
      if ( v4 > word_1ACF1E )
        word_1ACF1E = v4;
      if ( *(_BYTE *)(fmtTextState_1ACF14 + 20) )
      {
        if ( fontEffect_1B3E86 )
        {
          memset(byte_1B3E7C, word_18450C, 8);
          v5 = v8 + 1;
          if ( *(_DWORD *)(fmtTextState_1ACF14 + 16) )
          {
            if ( fontEffect_1B3E86 != 2 )
            {
              v7 = v5;
              sub_123070(
                v5,
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) + 1),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                v8,
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) + 1),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                v7,
                *(int16_t *)(dword_1ACF10 + 2),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
            }
            if ( fontEffect_1B3E86 != 1 && fontEffect_1B3E86 != 3 )
            {
              sub_123070(
                (int16_t)(v8 - 1),
                *(int16_t *)(dword_1ACF10 + 2),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                (int16_t)(v8 - 1),
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) - 1),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                v8,
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) - 1),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
            }
            if ( fontEffect_1B3E86 == 3 || fontEffect_1B3E86 == 5 )
            {
              sub_123070(
                (int16_t)(v8 + 2),
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) + 2),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                (int16_t)(v8 + 1),
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) + 2),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                (int16_t)(v8 + 2),
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) + 1),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
            }
            if ( fontEffect_1B3E86 > 3 )
            {
              sub_123070(
                (int16_t)(v8 + 1),
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) - 1),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                (int16_t)(v8 - 1),
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) + 1),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
            }
            if ( fontEffect_1B3E86 == 5 )
            {
              sub_123070(
                (int16_t)(v8 + 2),
                *(int16_t *)(dword_1ACF10 + 2),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
              sub_123070(
                v8,
                (int16_t)(*(_WORD *)(dword_1ACF10 + 2) + 2),
                *(_BYTE *)(dword_1ACF10 + 7),
                (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
            }
          }
          else
          {
            if ( fontEffect_1B3E86 != 2 )
            {
              v6 = v5;
              DrawChar_121DEB(v5, *(_WORD *)(dword_1ACF10 + 2) + 1, *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB(v8, *(_WORD *)(dword_1ACF10 + 2) + 1, *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB(v6, *(_WORD *)(dword_1ACF10 + 2), *(_BYTE *)(dword_1ACF10 + 7));
            }
            if ( fontEffect_1B3E86 != 1 && fontEffect_1B3E86 != 3 )
            {
              DrawChar_121DEB((int16_t)(v8 - 1), *(_WORD *)(dword_1ACF10 + 2), *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB((int16_t)(v8 - 1), *(_WORD *)(dword_1ACF10 + 2) - 1, *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB(v8, *(_WORD *)(dword_1ACF10 + 2) - 1, *(_BYTE *)(dword_1ACF10 + 7));
            }
            if ( fontEffect_1B3E86 == 3 || fontEffect_1B3E86 == 5 )
            {
              DrawChar_121DEB((int16_t)(v8 + 2), *(_WORD *)(dword_1ACF10 + 2) + 2, *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB((int16_t)(v8 + 1), *(_WORD *)(dword_1ACF10 + 2) + 2, *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB((int16_t)(v8 + 2), *(_WORD *)(dword_1ACF10 + 2) + 1, *(_BYTE *)(dword_1ACF10 + 7));
            }
            if ( fontEffect_1B3E86 > 3 )
            {
              DrawChar_121DEB((int16_t)(v8 + 1), *(_WORD *)(dword_1ACF10 + 2) - 1, *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB((int16_t)(v8 - 1), *(_WORD *)(dword_1ACF10 + 2) + 1, *(_BYTE *)(dword_1ACF10 + 7));
            }
            if ( fontEffect_1B3E86 == 5 )
            {
              DrawChar_121DEB((int16_t)(v8 + 2), *(_WORD *)(dword_1ACF10 + 2), *(_BYTE *)(dword_1ACF10 + 7));
              DrawChar_121DEB(v8, *(_WORD *)(dword_1ACF10 + 2) + 2, *(_BYTE *)(dword_1ACF10 + 7));
            }
          }
          qmemcpy(byte_1B3E7C, fontColors1_1B3E88, 8u);
        }
        if ( *(_DWORD *)(fmtTextState_1ACF14 + 16) )
          sub_123070(v8, *(int16_t *)(dword_1ACF10 + 2), *(_BYTE *)(dword_1ACF10 + 7), (int16_t *)(intptr_t)*(uint32_t *)(fmtTextState_1ACF14 + 16));
        else
          DrawChar_121DEB(v8, *(_WORD *)(dword_1ACF10 + 2), *(_BYTE *)(dword_1ACF10 + 7));
      }
      dword_1ACF10 += 8;
    }
    while ( dword_1ACF10 != dword_1ACF04 );
  }
  return;   /* wave 184: 104385 is the epilogue */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 18450C: using guessed type int16_t word_18450C;
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF04: using guessed type int dword_1ACF04;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1A: using guessed type int16_t word_1ACF1A;
// 1ACF1C: using guessed type int16_t word_1ACF1C;
// 1ACF1E: using guessed type int16_t word_1ACF1E;
// 1ACFBB: using guessed type char byte_1ACFBB;
// 1ACFBC: using guessed type char byte_1ACFBC;
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;
// 1B43A8: using guessed type int16_t word_1B43A8[8];


//----- (001067BB) --------------------------------------------------------
int sub_1067BB(int16_t *a1, int16_t *a2)
{
  return *a1 - *a2;
}


//----- (001067C4) --------------------------------------------------------
int sub_1067C4()
{
  int result; // eax

  if ( word_1838F7 > 1 )
    return qsort(word_1838F9, word_1838F7, 2, sub_1067BB);   /* vlna 84: komparator z asm */
  return result;
}
// 1838F7: using guessed type int16_t word_1838F7;
// 1838F9: using guessed type int16_t word_1838F9[10];


//----- (001067F0) --------------------------------------------------------
char sub_1067F0()
{
  int16_t v0; // bx
  int16_t v1; // si
  uint16_t i; // dx
  char v3; // cl

  v0 = 0;
  v1 = 0;
  for ( i = 0; i < 8u; ++i )
  {
    v3 = byte_1B3E7C[i];
    if ( v3 == fontColors1_1B3E88[i] )
    {
      ++v1;
    }
    else if ( v3 == fontColors2_1B3E90[i] )
    {
      ++v0;
    }
  }
  if ( v1 == 8 )
    return 0;
  if ( v0 == 8 )
    return 32;
  return 64;
}


//----- (0010683F) --------------------------------------------------------
int sub_10683F()
{
  _WORD *v0; // eax
  int result; // eax

  v0 = (_WORD *)dword_1ACF08;
  *(_WORD *)(dword_1ACF08 + 16) = 0;
  v0[7] = 0;
  v0[6] = 0;
  v0[9] = 0;
  result = dword_1ACF0C;
  *(_WORD *)(dword_1ACF0C + 16) = 0;
  *(_WORD *)(result + 18) = 0;
  return result;
}
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF0C: using guessed type int dword_1ACF0C;


//----- (0010688C) --------------------------------------------------------
int16_t sub_10688C( int result)
{
  _BYTE v1[8]; // [esp+0h] [ebp-10h] BYREF
  _BYTE v2[8]; // [esp+8h] [ebp-8h] BYREF

  qmemcpy(v2, byte_1B3E7C, sizeof(v2));
  qmemcpy(v1, byte_1B61D8, sizeof(v1));
  if ( (result & 0x80u) != 0 )
    result = sub_120940(result & 0x7F, (int)fontColors1_1B3E88);
  qmemcpy(byte_1B3E7C, v2, 8u);
  qmemcpy(byte_1B61D8, v1, 8u);
  return result;
}
// 1B3E82: using guessed type int fontHeight_1B3E82;


//----- (001068F1) --------------------------------------------------------
int sub_1068F1()
{
  int result; // eax
  int16_t v1; // dx
  int v2; // eax
  int16_t v3; // bx
  int16_t v4; // ax
  int16_t v5; // ax
  int64_t v6; // rax
  int16_t v7; // cx

  result = dword_1ACF08;
  v1 = 0;
  if ( *(int16_t *)(dword_1ACF08 + 12) > 0 )
  {
    v2 = 8 * *(int16_t *)(dword_1ACF08 + 12);
    dword_1ACF10 = dword_1ACEFC;
    dword_1ACF04 = v2 + dword_1ACEFC;
    while ( dword_1ACF10 != dword_1ACF04 )
    {
      v1 += *(_WORD *)dword_1ACF10;
      v3 = v1;
      if ( v1 > *(int16_t *)dword_1ACEFC )
        v3 = v1
           + (uint8_t)byte_1B43D8[256 * (*(_BYTE *)(dword_1ACF10 + 4) & 0x7F)
                                        + *(uint8_t *)(dword_1ACF10 + 7)];
      if ( v3 >= word_1ACF18 )
      {
        if ( v3 > word_1ACF1C )
          word_1ACF1C = v3;
      }
      else
      {
        word_1ACF18 = v3;
      }
      v4 = *(_WORD *)(dword_1ACF10 + 2);
      if ( v4 < word_1ACF1A )
        word_1ACF1A = *(_WORD *)(dword_1ACF10 + 2);
      v5 = word_1B43A8[*(_BYTE *)(dword_1ACF10 + 4) & 0x7F] + v4;
      if ( v5 > word_1ACF1E )
        word_1ACF1E = v5;
      dword_1ACF10 += 8;
    }
    v6 = *(int16_t *)(dword_1ACF08 + 10) - *(int16_t *)dword_1ACEFC;
    v7 = (WORD2(v6) ^ v6) - WORD2(v6);
    result = dword_1ACF08;
    *(_WORD *)(dword_1ACF08 + 20) = v7;
  }
  return result;
}
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF04: using guessed type int dword_1ACF04;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF10: using guessed type int dword_1ACF10;
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1A: using guessed type int16_t word_1ACF1A;
// 1ACF1C: using guessed type int16_t word_1ACF1C;
// 1ACF1E: using guessed type int16_t word_1ACF1E;
// 1B43A8: using guessed type int16_t word_1B43A8[8];


//----- (001069EE) --------------------------------------------------------
int sub_1069EE(int result, int a2)
{
  int v2; // ebx
  int v3; // edx

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( (int16_t)result > *(int16_t *)dword_1ACEFC )
  {
    v2 = *(_BYTE *)(a2 + 4) & 0x7F;
    v3 = *(uint8_t *)(a2 + 7);
    LOWORD(v3) = (uint8_t)byte_1B43D8[256 * v2 + v3];
    result += v3;
  }
  if ( (int16_t)result >= word_1ACF18 )
  {
    if ( (int16_t)result > word_1ACF1C )
      word_1ACF1C = result;
  }
  else
  {
    word_1ACF18 = result;
  }
  return result;
}
// 1ACEFC: using guessed type int dword_1ACEFC;
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1C: using guessed type int16_t word_1ACF1C;


//----- (00106A6E) --------------------------------------------------------
int16_t sub_106A6E()
{
  int16_t result; // ax

  word_1ACF1C = 0;
  word_1ACF1E = 0;
  result = *(_WORD *)(fmtTextState_1ACF14 + 10);
  word_1ACF18 = *(_WORD *)(fmtTextState_1ACF14 + 6);
  word_1ACF1A = result;
  return result;
}
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1ACF18: using guessed type int16_t word_1ACF18;
// 1ACF1A: using guessed type int16_t word_1ACF1A;
// 1ACF1C: using guessed type int16_t word_1ACF1C;
// 1ACF1E: using guessed type int16_t word_1ACF1E;


//----- (00106AF3) --------------------------------------------------------
/* PORT (vlna 121): funkce vraci `al` (asm: `mov al, 1` / `xor al, al` pred
   skokem na spolecny epilog def_1050D5). IDA ji udelala `void` a JUMPOUT
   nechala jako NO-OP, takze sub_10494E cetla neinicializovanou lokalku -
   viceradkovy text (spodni panel COLONIES) se pak nikdy neposunul na dalsi
   radek a nevykreslil se vubec. */
char sub_106AF3()
{
  int v0; // eax
  _WORD *v1; // ecx
  int16_t v2; // bx
  int16_t v3; // dx
  int v4; // ecx
  int16_t v5; // si
  int16_t v6; // di
  int16_t v7; // cx
  int16_t v8; // ax
  int16_t *v9; // eax
  int v10; // ecx
  int16_t v11; // dx
  int16_t v12; // [esp+0h] [ebp-Ch]
  int16_t v13; // [esp+8h] [ebp-4h]

  v0 = fmtTextState_1ACF14;
  v1 = (_WORD *)dword_1ACF08;
  v2 = *(_WORD *)(fmtTextState_1ACF14 + 37) + *(_WORD *)(fmtTextState_1ACF14 + 6);
  v3 = *(_WORD *)(fmtTextState_1ACF14 + 8) - *(_WORD *)(fmtTextState_1ACF14 + 35);
  *(_WORD *)(dword_1ACF08 + 16) = 0;
  v1[7] = 0;
  v1[6] = 0;
  v1[9] = 0;
  v4 = dword_1ACF0C;
  *(_WORD *)(dword_1ACF0C + 16) = 0;
  v12 = 0;
  *(_WORD *)(v4 + 18) = 0;
  v5 = v3;
  if ( *(_BYTE *)(v0 + 40) )
    v2 += *(_WORD *)(v0 + 33);
  if ( word_1849EE > 0 )
  {
    v13 = *(_WORD *)fmtTextState_1ACF14;
    while ( *(int16_t *)(dword_1ACF00 + 5) > 0 && v2 < v3 )
    {
      v6 = 0;
      do
      {
        if ( word_1C0B04[v6] >= v13 && v13 <= word_1C0B0C[v6] )
        {
          v7 = word_1C0AF4[v6];
          v8 = word_1C0AFC[v6];
          if ( (v2 >= v7 || v7 >= v3) && (v2 >= v8 || v8 >= v3) )
          {
            if ( v7 <= v2 && v8 >= v3 )
              v3 = v2;
          }
          else
          {
            if ( v7 <= v2 || v7 >= v3 )
            {
              if ( v7 >= v3 && v7 < v5 )
                v5 = word_1C0AF4[v6];
            }
            else
            {
              v3 = word_1C0AF4[v6];
            }
            if ( v8 <= v2 || v8 >= v3 )
            {
              if ( v8 >= v3 && v8 < v5 )
                v12 = word_1C0AFC[v6];
            }
            else
            {
              v2 = word_1C0AFC[v6];
            }
          }
        }
        ++v6;
      }
      while ( v6 < word_1849EE && v2 < v3 );
    }
  }
  v9 = (int16_t *)dword_1ACF08;
  if ( v2 >= v3 )
  {
    *(_WORD *)(dword_1ACF08 + 6) = 0;
    v11 = v9[1];
    v9[2] = v11;
    *v9 = v11;
    v9[5] = v11;
  }
  else
  {
    *(_WORD *)(dword_1ACF08 + 2) = v2;
    *v9 = v2;
    v9[5] = v2;
    v9[2] = v3;
    v9[4] = v5;
    v9[3] = v12;
    v10 = fmtTextState_1ACF14;
    *(_WORD *)(fmtTextState_1ACF14 + 21) = v9[1];
    *(_WORD *)(v10 + 23) = v9[2];
  }
  return v2 >= v3 ? 0 : 1;   /* asm loc_106C77: `xor al,al`, jinak `mov al,1` */
}
// 1849EE: using guessed type int16_t word_1849EE;
// 1ACF00: using guessed type int dword_1ACF00;
// 1ACF08: using guessed type int dword_1ACF08;
// 1ACF0C: using guessed type int dword_1ACF0C;
// 1ACF14: using guessed type int fmtTextState_1ACF14;
// 1C0AF4: using guessed type int16_t word_1C0AF4[4];
// 1C0AFC: using guessed type int16_t word_1C0AFC[3];
// 1C0B04: using guessed type int16_t word_1C0B04[3];
// 1C0B0C: using guessed type int16_t word_1C0B0C[3];


//----- (00106CAC) --------------------------------------------------------
void InfoScreen_106CAC( int a1)
{
  int16_t v1; // si
  _DWORD *v2; // edx
  int v3; // eax
  int v4; // esi
  int v5; // eax
  _DWORD *v6; // edx
  int v7; // eax
  int v8; // esi
  int v9; // eax
  _DWORD *v10; // edx
  int v11; // eax
  uint16_t v12; // si
  _WORD *v13; // ecx
  int16_t v14; // dx
  int16_t v15; // ax
  int v16 = 0; // eax
  int v17; // esi
  int v18; // edx
  int v19; // ebx
  int16_t v20; // ax
  int v21; // eax
  char v22; // dl
  int v23; // [esp-Ch] [ebp-6Ah]
  /* PORT (vlna 122): v originale je tohle JEDNO pole 26 ctyrbajtovych handlu
     LBX obrazku na var_5E - plni ho smycka `(&v24)[v3] = v2` pro v3 = 1..25.
     IDA ho rozsekala na v24 (`_DWORD *`), v25, v26 a v27[23] (1+1+1+23 = 26).
     V portu to znamenalo dvoji chybu naraz: zapisy sly mimo `v24` (samostatna
     lokalka) a jeste s krokem 8 B misto 4 B, protoze `v24` mela typ ukazatele.
     DrawIncomeChart_107214 pak cetla `*(uint32_t *)(a1 + 92)` = prvek 20, tedy nulu, a hra
     na obrazovce INFO padla. Drzeno jako jedno pole. */
  uint32_t v24[26]; // [esp+0h] [ebp-5Eh] BYREF
#define v25 (v24[1])
#define v26 ((_WORD *)(intptr_t)v24[2])
#define v27 (v24 + 3)
  int v28[7]; // [esp+68h] [ebp+Ah] BYREF
  _DWORD v29[7]; // [esp+84h] [ebp+26h] BYREF
  _BYTE v30[28]; // [esp+A0h] [ebp+42h] BYREF
  _BYTE v31[16]; // [esp+BCh] [ebp+5Eh] BYREF
  int v32; // [esp+CCh] [ebp+6Eh] BYREF
  int v33; // [esp+D0h] [ebp+72h] BYREF
  int v34; // [esp+D4h] [ebp+76h]
  int v35; // [esp+D8h] [ebp+7Ah]
  int v36; // [esp+DCh] [ebp+7Eh]

  curPlayerPtr_192BD8 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
  GetAutoFunction_107AF(&v32);
  SavePalette_131970();
  ClearFields_11C2F0();
  FadeOut_C5BB9();
  SetPageOff_124D41();
  sub_124C08();
  byte_1AD207 = 0;
  if ( !returnScreen_199A10 )
    byte_1AD208 = 0;
  byte_199BA3[0] = currentPlayer_19999C;
  sub_10248B(1, 0);
  v1 = 1;
  v24[0] = (uint32_t)(uintptr_t)LbxReload_126AFD((int)aInfoLbx, 0, mainPool_192ED4);
  do
  {
    v2 = LbxReloadNext_126B42((int)aInfoLbx, v1, mainPool_192ED4);
    v3 = (uint16_t)v1++;
    v24[v3] = (uint32_t)(uintptr_t)v2;
  }
  while ( (uint16_t)v1 < 0x1Au );
  v4 = 0;
  do
  {
    v5 = GetPictureBufferSize_12DAA4(24, 108);
    v6 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v5);
    v7 = (uint16_t)v4++;
    v28[v7] = (int)v6;
  }
  while ( (uint16_t)v4 < 7u );
  v8 = 0;
  do
  {
    v9 = GetPictureBufferSize_12DAA4(160, 20);
    v10 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v9);
    v11 = (uint16_t)v8++;
    v29[v11] = v10;
  }
  while ( (uint16_t)v8 < 7u );
  v36 = sub_1075AB((int)v30);
  DrawIncomeChart_107214((int)(intptr_t)v24, (int)v28, (int)v29, (int)v30);
  MarkPaletteChanged_1318D4(0, 255);
  FlicUnpackIfNeeded_12B79D(v25);
  ResetPaletteDarkness_102CDF();
  sub_24E96(v25);
  v33 = (*(_BYTE *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 3679) & 0x70) >> 4;
  v12 = 0;
  word_1AD204 = (uint16_t)AddButtonField_1151B0(535, 434, (int)&unk_17A28B, v26, asc_17A289, 40);
  do
  {
    v23 = (int16_t)v12;
    v13 = (_WORD *)(intptr_t)v27[v12];
    v14 = (uint8_t)byte_183C28[2 * v12];
    v15 = (uint8_t)byte_183C27[2 * v12++];
    AddMultiButtonField_115383(v15, v14, (int)&unk_17A28B, v13, (int)&v33, v23, &unk_17A28B, 41);
  }
  while ( v12 < 5u );
  LOWORD(v16) = GetFieldCount_113E65();
  v17 = v16;
  if ( language_199CAE )
    sprintf(v31, "%i,%i", stardate_192FD8 / 10, stardate_192FD8 % 10);
  else
    sprintf(v31, "%i.%i", stardate_192FD8 / 10, stardate_192FD8 % 10);
  v34 = v36 - 1;
  byte_1AD209 = 1;
  v35 = v17 - 1;
  while ( 1 )
  {
    word_19994C = 0;
    byte_199BA3[0] = currentPlayer_19999C;
    sub_10248B(1, 0);
    Fill_128C32(0, 0, 639, 479, 0);
    SetFontEffectColors_120DED(176, 176);
    sub_129130(212, 23, 620, 457, 178, 179, 179);
    FlicDraw_12A478(0, 0, (int)v24[0]);
    SetFontStyle_120BB5(4, (int)&unk_183B1E);
    PrintCentered_1210FD(151, 27, (int)v31);
    DrawIncomeBreakdown_10709A(v28, (int)v29, v34);
    v18 = (int)&unk_183B1E;
    MarkBlock_1112EC(mainPool_192ED4, (int)&unk_183B1E);
    v19 = dword_184378;
    RestoreFieldCount_119400(v35);
    sub_131B34();
    SetFontStyle_120BB5(5, (int)&unk_183B1E);
    switch ( (int16_t)v33 )
    {
      case 0:
        sub_103A1B();
        v18 = (int16_t)v17;
        v20 = InfoHistoryGraphPage_107E95((int)(intptr_t)v24, (int16_t)v17, a1);
        goto LABEL_17;
      case 1:
        sub_103A0C();
        v18 = (int16_t)v17;
        v20 = InfoTechReviewPage_108057((int)(intptr_t)v24, v17);
        byte_183F42 = 0;
        goto LABEL_17;
      case 2:
        sub_1039FD();
        v18 = (int16_t)v17;
        v20 = InfoRaceStatisticsPage_1089C6((int)(intptr_t)v24, v17);   /* wave 179: asm 0x107007 eax = &var_E0, edx = si */
        goto LABEL_17;
      case 3:
        sub_1039EE();
        v18 = (int16_t)v17;
        v20 = InfoTurnSummaryPage_108F98((int)(intptr_t)v24, (int16_t)v17);   /* wave 178: asm 0x106FD7 `mov edi, eax` */
        goto LABEL_17;
      case 4:
        v18 = (int16_t)v17;
        v20 = InfoReferencePage_109331((int)(intptr_t)v24, (int16_t)v17);   /* wave 123: second argument; wave 178: result */
LABEL_17:
        a1 = v20;
        break;
      default:
        break;
    }
    while ( v19 < dword_184378 )
      --dword_184378;
    ReleaseBlock_1113CC(mainPool_192ED4, v18);
    DeactivateHelpList_1196F7();
    if ( a1 == word_1AD204 )
    {
      v21 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
      v22 = v33 & 7;
      *(_BYTE *)(v21 + 3679) &= 0x8Fu;
      *(_BYTE *)(v21 + 3679) |= 16 * v22;
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      currentScreen_199A08 = 0;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x107668 je epilog funkce */
    }
  }
}
#undef v25
#undef v26
#undef v27
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183F42: using guessed type char byte_183F42;
// 184378: using guessed type int dword_184378;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199CAE: using guessed type char language_199CAE;
// 1AD204: using guessed type int16_t word_1AD204;
// 1AD207: using guessed type char byte_1AD207;
// 1AD208: using guessed type char byte_1AD208;
// 1AD209: using guessed type char byte_1AD209;


//----- (0010709A) --------------------------------------------------------
int DrawIncomeBreakdown_10709A(int *a1, int a2, int a3)
{
  uint16_t v4; // si
  int v5; // edi
  int *v6; // eax
  int v7; // esi
  uint16_t i; // cx
  int16_t v9; // dx
  int v10; // ebx
  int v11; // esi
  void *v12; // edx
  char v14[64]; // [esp+0h] [ebp-12h] BYREF
  char v15[40]; // [esp+40h] [ebp+2Eh] BYREF
  char v16[40]; // [esp+68h] [ebp+56h] BYREF
  int v17; // [esp+90h] [ebp+7Eh]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v17 = a2;
  FlicDraw_12A478(30, 212, *a1);
  if ( a3 > 0 )
  {
    v4 = 6;
    v5 = (18 * (a3 - 1) - 24) / 2 + 120;
    do
    {
      v6 = &a1[v4];
      if ( *v6 )
      {
        FlicDraw_12A478(v5, 212, *v6);
        v5 -= 18;
      }
      --v4;
    }
    while ( v4 );
  }
  v7 = 344;
  for ( i = 0; i < 7u; ++i )
  {
    v9 = v7;
    v7 += 16;
    v10 = *(_DWORD *)(v17 + 4 * i);
    FlicDraw_12A478(25, v9, v10);
  }
  SetFontStyle_120BB5(1, (int)&unk_183B1E);
  LoadLbxMessage_249F9(aBilltextLbx, 17, v15, 40);
  PrintCentered_1210FD(42, 324, (int)v15);
  LoadLbxMessage_249F9(aBilltextLbx, 18, v16, 40);
  PrintCentered_1210FD(120, 324, (int)v16);
  v11 = *(int16_t *)(curPlayerPtr_192BD8 + 174) - *(_DWORD *)(curPlayerPtr_192BD8 + 180);
  if ( v11 < 0 )
    v12 = &unk_183B2E;
  else
    v12 = &unk_183B1E;
  SetFontStyle_120BB5(2, (int)v12);
  LoadLbxMessage_249F9(aBilltextLbx, 27, v14, 64);
  DecodeMsgNum_24E08(v14, (int16_t)v11, 64);
  return PrintCentered_1210FD(105, 196, (int)v14);
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (00107214) --------------------------------------------------------
_DWORD *DrawIncomeChart_107214(int a1, int a2, int a3, int a4)
{
  int v5; // eax
  int v6; // eax
  int v7; // eax
  uint16_t v8; // di
  int v9; // edx
  int16_t *v10; // esi
  int v11; // esi
  int16_t *v12; // ecx
  int v13; // esi
  int64_t v14; // rax
  char *v15; // edi
  int16_t *v16; // ecx
  int v17; // ebx
  int v18; // ecx
  int v19; // eax
  _DWORD *result; // eax
  char v21[39]; // [esp+0h] [ebp+2h] BYREF
  char v22; // [esp+27h] [ebp+29h] BYREF
  _BYTE v23[32]; // [esp+28h] [ebp+2Ah] BYREF
  int v24; // [esp+48h] [ebp+4Ah]
  int v25; // [esp+4Ch] [ebp+4Eh]
  int v26; // [esp+50h] [ebp+52h]
  int16_t *v27; // [esp+54h] [ebp+56h]
  int16_t *v28; // [esp+58h] [ebp+5Ah]
  int16_t *v29; // [esp+5Ch] [ebp+5Eh]
  int16_t *v30; // [esp+60h] [ebp+62h]
  int v31; // [esp+64h] [ebp+66h]
  int16_t *v32; // [esp+68h] [ebp+6Ah]
  int v33; // [esp+6Ch] [ebp+6Eh]
  int v34; // [esp+70h] [ebp+72h]
  int16_t v35; // [esp+74h] [ebp+76h]
  int v36; // [esp+78h] [ebp+7Ah]
  int v37; // [esp+7Ch] [ebp+7Eh]

  v25 = a2;
  v31 = a3;
  v26 = a4;
  MarkBlock_1112EC(mainPool_192ED4, 9);
  v5 = GetPictureBufferSize_12DAA4(24, 9);
  v28 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v5);
  CreateBlankPicture_12D8F5(24, 9, (int)v28);
  AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(a1 + 92), v28);
  v6 = GetPictureBufferSize_12DAA4(24, 6);
  v32 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v6);
  CreateBlankPicture_12D8F5(24, 6, (int)v32);
  AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(a1 + 100), v32);
  v7 = GetPictureBufferSize_12DAA4(24, 108);
  v27 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  CreateBlankPicture_12D8F5(24, 108, (int)v27);
  AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(a1 + 88), v27);
  v8 = 0;
  v29 = (int16_t *)(intptr_t)*(uint32_t *)(a1 + 96);
  do
  {
    v9 = 4 * v8;
    if ( *(int *)(v9 + v26) <= 0 && v8 )
    {
      *(_DWORD *)(v9 + v25) = 0;
    }
    else
    {
      v24 = 4 * v8;
      /* vlna 122: pole ctyrbajtovych handlu - na x64 se nesmi cist jako 8 B */
      v10 = (int16_t *)(intptr_t)*(uint32_t *)(v24 + v25);
      CreateBlankPicture_12D8F5(24, 108, (int)v10);
      AddPictureToBitmap_12F7E6(0, (int16_t)(100 - *(_WORD *)(v24 + v26)), v27, v10);
      sub_12EFBD(0, 99, v10, (int *)v28, 1);
      AddPictureToBitmap_12F7E6(0, 102, v32, v10);
      /* vlna 122: off_183B77 je tabulka sedmi ukazatelu - v24 je 4*i */
      sub_10A064(v10, (int)(intptr_t)off_183B77[v24 / 4], 1u, 7u);
    }
    ++v8;
  }
  while ( v8 < 7u );
  v34 = 0;
  v33 = 0;
  v36 = 0xFFFF;
  v37 = 19;
  do
  {
    v11 = (uint16_t)v34;
    v30 = (int16_t *)(intptr_t)*(uint32_t *)(v31 + 4 * (uint16_t)v33);   /* vlna 122 */
    v12 = v30;
    CreateBlankPicture_12D8F5(160, 20, (int)v30);
    v13 = 4 * v11;
    AddPictureToBitmap_12F7E6(0, 0, v29, v12);
    sub_10A064(v30, (int)(intptr_t)off_183B77[v13 / 4], 1u, 7u);   /* vlna 122 */
    SetFontStyle_120BB5(2, (int)(intptr_t)off_183BCB[v13 / 4]);   /* vlna 122 */
    if ( (_WORD)v34 )
    {
      v16 = v30;
      sprintf(v23, "%3i%%", *(_DWORD *)(v26 + v13));
      PrintToBitmap_122A6E(27, 3, (int)v23, (int)v16);
      v17 = 0;
      do
      {
        v18 = (int16_t)v17;
        v19 = (int16_t)v17++ / 2 + 1;
        v21[v18] = v19;
      }
      while ( (int16_t)v17 < 8 );
      switch ( (int16_t)v36 )
      {
        case 0:
          v35 = 20;
          break;
        case 1:
          v35 = 168;
          break;
        case 2:
          v35 = 174;
          break;
        case 3:
          v35 = 162;
          break;
        case 4:
          v35 = 151;
          break;
        case 5:
          v35 = 185;
          break;
        default:
          break;
      }
      v21[0] = v35;
      SetFontStyle_120BB5(2, (int)v21);
      LoadLbxMessage_249F9(aBilltextLbx, (int16_t)v37, v21, 40);
      PrintToBitmapCentered_1229C5(108, 3, (int)v21, (int)v30);
    }
    else
    {
      sprintf(v23, "%i", *(int16_t *)(curPlayerPtr_192BD8 + 174));
      LoadLbxMessage_249F9(aBilltextLbx, 19, v21, 40);   /* vlna 129: asm 0x10744B `mov edx, 13h` */
      v15 = (char *)v23 - 1;   /* vlna 124: cil je sousedni buffer v23, ne &v22 */
      do
        ++v15;
      while ( *v15 );
      strcpy(v15, v21);
      if ( (int16_t)GetStringWidth_12066F((int)v23) > 126 )
        SetFontCharSpacing_120E8C(1);
      PrintToBitmapCentered_1229C5(92, 3, (int)v23, (int)v30);
      fontCharSpacing_1B3EA6 = word_1B43BC;
    }
    ++v36;
    ++v34;
    ++v33;
    ++v37;
  }
  while ( (uint16_t)v33 < 7u );
  result = ReleaseBlock_1113CC(mainPool_192ED4, 3);
  byte_183B36 = -80;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183B36: using guessed type char byte_183B36;
// 183B77: using guessed type _UNKNOWN *off_183B77;
// 183BCB: using guessed type _UNKNOWN *off_183BCB;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B43BC: using guessed type int16_t word_1B43BC;


//----- (001075AB) --------------------------------------------------------
int sub_1075AB(int a1)
{
  int v2; // esi
  uint16_t i; // dx
  int v4; // ecx
  int v5; // eax
  _DWORD v7[8]; // [esp+0h] [ebp-24h]
  int v8; // [esp+20h] [ebp-4h]

  v7[0] = *(int16_t *)(curPlayerPtr_192BD8 + 174);
  v7[1] = *(int16_t *)(curPlayerPtr_192BD8 + 184);
  v7[2] = *(int16_t *)(curPlayerPtr_192BD8 + 186);
  v7[3] = *(int16_t *)(curPlayerPtr_192BD8 + 188);
  v7[4] = *(int16_t *)(curPlayerPtr_192BD8 + 190);
  v7[5] = *(int16_t *)(curPlayerPtr_192BD8 + 192);
  v2 = 0;
  v7[6] = *(int16_t *)(curPlayerPtr_192BD8 + 194);
  for ( i = 0; i <= 6u; ++i )
  {
    if ( v2 < v7[i] )
      v2 = v7[i];
  }
  v4 = 0;
  if ( v2 <= 0 )
  {
    memset(a1, 0, 28);
  }
  else
  {
    v8 = 0;
    do
    {
      v5 = 1000 * v7[(uint16_t)v8] / v2 + 5;
      v7[7] = 10;
      v5 /= 10;
      *(_DWORD *)(a1 + 4 * (uint16_t)v8) = v5;
      if ( v5 )
        ++v4;
      ++v8;
    }
    while ( (uint16_t)v8 < 7u );
  }
  return v4;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (0010766E) --------------------------------------------------------
int sub_10766E()
{
  int step; // edi (wave 183: x step per turn, returned in eax at 1078A2)
  int v0; // esi
  int v1; // edi
  int16_t v2; // ax
  int16_t v3; // ax
  int v4; // esi
  int v5; // eax
  int v6; // ebx
  int v7; // edi
  int16_t v8; // cx
  int16_t v9; // cx
  int v10; // esi
  int16_t v11; // ax
  int v12; // ecx
  _BYTE v13[16]; // [esp+0h] [ebp-24h] BYREF
  int v14; // [esp+10h] [ebp-14h]
  int v15; // [esp+14h] [ebp-10h]
  int v16; // [esp+18h] [ebp-Ch]
  int v17; // [esp+1Ch] [ebp-8h]
  int v18; // [esp+20h] [ebp-4h]

  v0 = 237;
  v1 = 0;
  while ( 1 )
  {
    v2 = (uint8_t)byte_183D95[(uint16_t)v1++];
    v3 = v2 + 390;
    if ( (uint16_t)v1 >= 0xAu )
      v1 = 0;
    v14 = v3;
    DrawLine_134D2D((int16_t)v0, 389, (int16_t)v0, v3, 177);
    v4 = v0 + 1;
    v5 = (int16_t)v4;
    v6 = (int16_t)v4;
    v0 = v4 + 9;
    DrawLine_134D2D(v5, 389, v6, v14, 185);
    if ( (uint16_t)v0 > 0x24Cu )
    {
      DrawLine_134D2D(232, 390, 588, 390, 185);
      v16 = 390;
      DrawLine_134D2D(237, 140, 237, 396, 177);
      v7 = 0;
      DrawLine_134D2D(238, 140, 238, 396, 185);
      while ( 1 )
      {
        v8 = (uint8_t)byte_183D95[(uint16_t)v7++];
        v9 = 238 - v8;
        if ( (uint16_t)v7 >= 0xAu )
          v7 = 0;
        v10 = (int16_t)v16;
        PutPixel_12972D(v9 - 1, v16, 177);
        v16 -= 10;
        DrawLine_134D2D(v9, v10, 239, v10, 185);
        if ( (uint16_t)v16 < 0x8Cu )
        {
          SetFontStyle_120BB5(1, (int)&unk_183B1E);
          v11 = stardate_192FD8 + 30536;
          v12 = 35000;
          if ( (int16_t)(stardate_192FD8 + 30536) > 35 )
          {
            if ( v11 > 70 )
            {
              if ( v11 > 175 )
              {
                v18 = 50;
                step = 1;
                if ( v11 > 350 )
                  v12 = 10 * ((stardate_192FD8 - 345) / 10);
              }
              else
              {
                v18 = 25;
                step = 2;
              }
            }
            else
            {
              v18 = 10;
              step = 5;
            }
          }
          else
          {
            v18 = 5;
            step = 10;
          }
          v15 = 239;
          v17 = 0;
          while ( 1 )
          {
            if ( v12 % 5 || !(v12 % 10) )
            {
              itoa(v12 / 10, v13, 10, v12);
            }
            else if ( language_199CAE )
            {
              sprintf(v13, "%i,%i", v12 / 10, v12 % 10);
            }
            else
            {
              sprintf(v13, "%i.%i", v12 / 10, v12 % 10);
            }
            ++v17;
            PrintCentered_1210FD(v15, 400, (int)v13);
            v15 += 50;
            v12 += (int16_t)v18;
            if ( (int16_t)v17 >= 8 )
              return step;   /* wave 183: 1078A2 mov eax, edi; jmp epilog 107667 */
          }
        }
      }
    }
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 192FD8: using guessed type int stardate_192FD8;
// 199CAE: using guessed type char language_199CAE;


//----- (001078A9) --------------------------------------------------------
int sub_1078A9(int a1)
{
  int result; // eax
  int v3 = 0; // edx
  int v4; // ecx
  int v5; // edx

  result = 0;
  do
  {
    HIWORD(v3) = HIWORD(players_197F98);
    LOWORD(v3) = *(uint8_t *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 3679);
    v4 = v3 & (1 << result);
    v5 = (int16_t)result++;
    *(_WORD *)(a1 + 2 * v5) = v4;
  }
  while ( (int16_t)result < 4 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (001078ED) --------------------------------------------------------
int sub_1078ED(int a1)
{
  int result; // eax

  result = 0;
  do
  {
    if ( *(_WORD *)(a1 + 2 * (int16_t)result) )
      *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 3679) |= 1 << result;
    else
      *(_BYTE *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 3679) &= ~(1 << result);
    ++result;
  }
  while ( (int16_t)result < 4 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010794C) --------------------------------------------------------
void sub_10794C(int a1)
{
  int v1; // eax
  int v2 = 0; // ebx
  int v3; // ecx
  int v4; // edx
  int16_t v5; // si
  int16_t v6; // ax
  int v7; // edx
  int16_t v8; // si
  int v9; // eax
  int16_t v10; // bx
  int16_t v11; // cx
  int v12; // eax
  int16_t v13; // cx
  int v14; // eax
  int v15; // edi
  int16_t i; // si
  int16_t v17; // dx
  int16_t v18; // di
  unsigned int v19; // edx
  int16_t v20; // cx
  int16_t v21; // bx
  int v22; // eax
  unsigned int v23; // ecx
  int16_t v24; // ax
  int16_t v25; // di
  int v26; // eax
  int16_t v27; // si
  int v28; // ebx
  int v29 = 0; // edx
  int16_t v30; // di
  int v31; // eax
  int16_t v32; // si
  int v33; // eax
  uint16_t v34; // dx
  _BYTE v36[11200]; // [esp+4h] [ebp-2C30h] BYREF
  _BYTE v37[32]; // [esp+2BC4h] [ebp-70h] BYREF
  _BYTE v38[12]; // [esp+2BE4h] [ebp-50h]
  unsigned int v39; // [esp+2BF0h] [ebp-44h]
  int v40; // [esp+2BF4h] [ebp-40h]
  int v41; // [esp+2BF8h] [ebp-3Ch]
  int v42; // [esp+2BFCh] [ebp-38h]
  int v43; // [esp+2C00h] [ebp-34h] BYREF
  int v44; // [esp+2C04h] [ebp-30h]
  int v45; // [esp+2C08h] [ebp-2Ch]
  int v46; // [esp+2C0Ch] [ebp-28h]
  int v47; // [esp+2C10h] [ebp-24h]
  int v48; // [esp+2C14h] [ebp-20h]
  int v49; // [esp+2C18h] [ebp-1Ch]
  int v50; // [esp+2C1Ch] [ebp-18h]
  int v51; // [esp+2C20h] [ebp-14h]
  int v52; // [esp+2C24h] [ebp-10h]
  int v53; // [esp+2C28h] [ebp-Ch]
  int v54; // [esp+2C2Ch] [ebp-8h]
  int v55; // [esp+2C30h] [ebp-4h]

  v1 = 0;
  do
  {
    HIWORD(v2) = HIWORD(players_197F98);
    LOWORD(v2) = *(uint8_t *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 3679);
    v3 = (1 << v1) & v2;
    v4 = (int16_t)v1++;
    *(_WORD *)&v38[2 * v4] = v3;
  }
  while ( (int16_t)v1 < 4 );
  v5 = 0;
  v6 = 0;
  do
  {
    v7 = v5;
    if ( *(_WORD *)&v38[2 * v5] )
      ++v6;
    ++v5;
  }
  while ( v5 < 4 );
  if ( !v6 )
LABEL_72:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x107667 je epilog funkce */
  v47 = *(_DWORD *)v38;
  v52 = *(_DWORD *)&v38[2];
  v46 = *(_DWORD *)&v38[4];
  v8 = word_199934 - 1;
  v45 = *(_DWORD *)&v38[6];
  while ( v8 >= 0 )
  {
    LOWORD(v7) = (uint8_t)byte_199BA3[v8];
    v9 = 3753 * (uint8_t)byte_199BA3[v8];
    v54 = v7;
    v10 = 0;
    v7 = v9 + (uint8_t*)players_197F98;
    v41 = v9 + (uint8_t*)players_197F98;
    v11 = sub_1029D1(&v43);
    while ( v10 < (int16_t)v43 )
    {
      v12 = 0;
      if ( (_WORD)v47 )
        v12 = (uint16_t)word_17D638 * *(uint8_t *)(v41 + v11 + 2971);
      if ( (_WORD)v45 )
      {
        v40 = *(uint8_t *)(v41 + v11 + 2621);
        v12 += v40 * (uint16_t)word_17D63E;
      }
      if ( (_WORD)v46 )
      {
        v40 = *(uint8_t *)(v41 + v11 + 2271);
        v12 += v40 * (uint16_t)word_17D63C;
      }
      if ( (_WORD)v52 )
      {
        v40 = *(uint8_t *)(v41 + v11 + 3321);
        v12 += v40 * (uint16_t)word_17D63A;
      }
      v7 = 4 * v10 + 1400 * (int16_t)v54;
      ++v11;
      *(_DWORD *)&v36[v7] = v12;
      if ( v11 >= 350 )
        v11 = 0;
      ++v10;
    }
    --v8;
  }
  v13 = word_199934;
  while ( --v13 >= 0 )
  {
    v14 = v13;
    LOWORD(v14) = (uint8_t)byte_199BA3[v13];
    v15 = 0;
    v55 = v14;
    do
    {
      for ( i = 0; i < (int16_t)v43; ++i )
      {
        v40 = 1400 * (int16_t)v55;
        v17 = i;
        sub_107D5B((int)&v36[v40], v17, v43);
      }
      ++v15;
    }
    while ( (int16_t)v15 < 10 );
  }
  v18 = word_199934;
  v19 = 0;
  while ( --v18 >= 0 )
  {
    v20 = 0;
    v21 = (uint8_t)byte_199BA3[v18];
    while ( v20 < (int16_t)v43 )
    {
      *(_DWORD *)&v38[8] = 1400 * v21;
      v22 = *(_DWORD *)&v38[8] + 4 * v20;
      if ( v19 < *(_DWORD *)&v36[v22] )
        v19 = *(_DWORD *)&v36[v22];
      ++v20;
    }
  }
  v23 = 25;
  v24 = 0;
  while ( 1 )
  {
    while ( 1 )
    {
      if ( v24 )
      {
        v25 = word_199934 - 1;
        v39 = 100 * v23 / 0xFA;
        while ( v25 >= 0 )
        {
          v26 = v25;
          LOWORD(v26) = (uint8_t)byte_199BA3[v25];
          v27 = 0;
          v50 = v26;
          while ( v27 < (int16_t)v43 )
          {
            v28 = 4 * v27++ + 1400 * (int16_t)v50;
            *(_DWORD *)&v36[v28] = 100 * *(_DWORD *)&v36[v28] / v39;
          }
          --v25;
        }
        SetFontStyle_120BB5(1, (int)&unk_183B1E);
        itoa(v23, v37, 10, v23);
        HIWORD(v29) = 0;
        Print_1212B3(246, 138, (int)v37);
        v30 = word_199934;
        --v43;
        while ( --v30 >= 0 )
        {
          LOWORD(v29) = (uint8_t)byte_199BA3[v30];
          v31 = dword_1ACFC0[(uint8_t)byte_199BA3[v30]];
          v51 = 238;
          v32 = 0;
          LOWORD(v31) = *(uint8_t *)(v31 + 7);
          v49 = v29;
          v44 = v31;
          while ( v32 < (int16_t)v43 )
          {
            v33 = 1400 * (int16_t)v49 + 4 * v32;
            v42 = (uint16_t)(390 - *(_WORD *)&v36[v33]);
            v34 = 390 - *(_WORD *)&v36[v33 + 4];
            v48 = a1 + v51;
            v53 = v34;
            DrawLine_134D2D((int16_t)(v51 + 1), (int16_t)(v42 + 1), (int16_t)(a1 + v51 + 1), (int16_t)(v34 + 1), 177);
            v29 = (int16_t)v42;
            DrawLine_134D2D((int16_t)v51, (int16_t)v42, (int16_t)v48, (int16_t)v53, v44);
            ++v32;
            v51 = v48;
          }
        }
        goto LABEL_72;
      }
      if ( v19 >= v23 )
        break;
      v24 = 1;
    }
    if ( v23 < 0x64 )
    {
      if ( v23 < 0x19 )
        goto LABEL_60;
      if ( v23 <= 0x19 )
      {
        v23 = 50;
      }
      else if ( v23 == 50 )
      {
        v23 = 100;
      }
      else
      {
LABEL_60:
        v23 += 2000;
      }
    }
    else if ( v23 <= 0x64 )
    {
      v23 = 250;
    }
    else if ( v23 < 0x1F4 )
    {
      if ( v23 != 250 )
        goto LABEL_60;
      v23 = 500;
    }
    else if ( v23 <= 0x1F4 )
    {
      v23 = 1000;
    }
    else
    {
      if ( v23 != 1000 )
        goto LABEL_60;
      v23 = 2000;
    }
  }
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 17D638: using guessed type int16_t word_17D638;
// 17D63A: using guessed type int16_t word_17D63A;
// 17D63C: using guessed type int16_t word_17D63C;
// 17D63E: using guessed type int16_t word_17D63E;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1ACFC0: using guessed type int dword_1ACFC0[];


//----- (00107D5B) --------------------------------------------------------
unsigned int sub_107D5B(int a1, int a2, int a3)
{
  int *v6; // eax
  int v7; // edi
  int *v8; // eax
  int v9; // eax
  unsigned int v10; // edi
  unsigned int v11; // edx
  int v12; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( a2 >= a3 )
    return 0;
  v6 = (int *)(a1 + 4 * a2);
  v7 = *v6;
  if ( a2 + 1 < a3 )
    v12 = v6[1];
  else
    v12 = *v6;
  v8 = (int *)(a1 + 4 * a2);
  if ( a2 + 2 < a3 )
    v9 = v8[2];
  else
    v9 = *v8;
  v10 = (v12 + v7 + v9) / 3u;
  v11 = abs32(v12 - v10);
  if ( a3 > a2 + 1 )
    *(_DWORD *)(a1 + 4 * a2 + 4) = v10;
  return v11;
}


//----- (00107DEA) --------------------------------------------------------
void sub_107DEA()
{
  int v0; // edi
  int16_t v1; // si
  int16_t i; // cx
  int16_t v3; // bx
  int16_t v4; // dx
  int16_t v5; // [esp+0h] [ebp-4h]

  v0 = 64;
  v1 = 351;
  if ( word_199934 > 3 )
  {
    v1 = 295;
    v5 = 150;
  }
  if ( word_199934 > 6 )
  {
    v1 = 233;
    v5 = 122;
  }
  for ( i = 0; i < word_199934; ++i )
  {
    v3 = (uint8_t)byte_199BA3[i];
    SetFontStyle_120BB5(4, dword_1ACFC0[(uint8_t)byte_199BA3[i]]);
    v4 = v0;
    v0 += 19;
    Print_1212B3(v1, v4, (uint8_t*)players_197F98 + 3753 * v3 + 21);
    if ( i == 2 || i == 5 )
    {
      v0 = 64;
      v1 += v5;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x107667 je epilog funkce */
}
// 107E83: v5 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 1ACFC0: using guessed type int dword_1ACFC0[];


//----- (00107E95) --------------------------------------------------------
int InfoHistoryGraphPage_107E95(int a1, int a2, int a3)
{
  int v4; // eax
  int v5; // edx
  int16_t *v6; // edi
  int v7; // edx
  _WORD *v8; // ecx
  int16_t *i; // edx
  int16_t v10; // ax
  int v11; // eax
  int v12; // eax
  int16_t *v13; // eax
  char v15[40]; // [esp+0h] [ebp-34h] BYREF
  int16_t v16a[4]; // [esp+28h] [ebp-Ch] BYREF - v16..v19 of the frame, adjacent (the code indexes them)
  int v20; // [esp+30h] [ebp-4h]

  v20 = a2;
  LoadLbxMessage_249F9(aBilltextLbx, 5, v15, 40);
  PrintCentered_1210FD(416, 31, (int)v15);
  sub_109FBA(a1);
  byte_199BA3[0] = currentPlayer_19999C;
  if ( g_orion150 )   /* 1.50 107EE7: call sub_102597 */
    sub_102597(1, 0);
  else
  sub_102633(1, 0);
  v4 = 0;
  do
  {
    LOWORD(a3) = *(uint8_t *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 3679);
    a3 &= 1 << v4;
    v5 = (int16_t)v4++;
    *(v16a + v5) = a3;
  }
  while ( (int16_t)v4 < 4 );
  if ( !(v16a[0] + v16a[1] + v16a[2] + v16a[3]) )
  {
    v16a[3] = 1;
    v16a[2] = 1;
    v16a[1] = 1;
    v16a[0] = 1;
    sub_1078ED((int)v16a);
  }
  v6 = 0;
  do
  {
    v7 = (uint16_t)v6;
    v8 = (_WORD *)(intptr_t)*(uint32_t *)(a1 + 4 * (uint16_t)v6 + 32);
    v6 = (int16_t *)((char *)v6 + 1);
    AddToggleButtonField_11523B(word_183D9F[v7], 427, (int)&unk_17A28B, v8, (int)v16a + v7 * 2, &unk_17A28B, 40);
  }
  while ( (uint16_t)v6 < 4u );
  AssignAutoFunction_1191CA((int)nullsub_16, 2);
  do
  {
    /* wave 179: the original ends at word_183C63, the next table - here the end of unk_183C41 (2 records) */
    for ( i = (int16_t *)&unk_183C41; (char *)i < (char *)unk_183C41 + sizeof(unk_183C41); i = (int16_t *)((char *)i + 17) )
      sub_109E01(i);
    sub_107DEA();
    v10 = sub_10766E();   /* wave 183: 107FC3 call / cwde / call sub_10794C */
    sub_10794C(v10);
    CopyOffToBack_124DEC();
    sub_109DB5((int)word_183C63, v6);
    do
    {
      MarkTime_12C2A0();
      v12 = GetInput_1171AB(0, (int)i, (int)word_183C63, (int)word_183C63);
      i = (int16_t *)v12;
      if ( word_19994C )
      {
        v13 = 0;
        return nullsub_16(v13, i);
      }
      if ( (int16_t)v12 < (int16_t)v20 )
      {
        if ( !(_WORD)v12 )
        {
          TogglePagesWithAudio_1077D(v12, v12, (int)word_183C63, v6);
          ReleaseTime_12C2C6(2);
        }
      }
      else
      {
        sub_1078ED((int)v16a);
      }
    }
    while ( !(_WORD)i );
  }
  while ( (int16_t)i >= (int16_t)v20 );
  v13 = i;
  return nullsub_16(v13, i);
}
// 108028: using guessed type int nullsub_16(_DWORD, _DWORD);
// 183C63: using guessed type int16_t word_183C63[34];
// 183D9F: using guessed type int16_t word_183D9F[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108029) --------------------------------------------------------
int sub_108029( unsigned int a1, unsigned int a2, unsigned int a3)
{
  char *v4; // eax

  v4 = GetTechNameWithLevel_10F7A1(a3, currentPlayer_19999C);
  return PrintWrappedTextAltEx_103BC4(a1, a2, 197, (int)v4, 0);
}
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108057) --------------------------------------------------------
int InfoTechReviewPage_108057(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  byte_183F42 = 1;
  return DrawTechReview_108073(a1 + 48, a2, currentPlayer_19999C);
}
// 183F42: using guessed type char byte_183F42;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108073) --------------------------------------------------------
int DrawTechReview_108073(int a1, int a2, int a3)
{
  int v3; // ebx
  _DWORD *v4; // edx
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  uint16_t v9; // si
  _WORD *v10; // ecx
  int16_t v11; // dx
  int16_t v12; // ax
  int16_t *v13; // edi
  int16_t *i; // edx
  int v15; // ecx
  int v16; // ebx
  int v17; // edx
  _BYTE *v18; // eax
  int16_t v19; // ax
  unsigned int v20; // eax
  int v21; // eax
  int16_t v22; // si
  int v23; // ebx
  _DWORD *v24; // ecx
  int v25; // eax
  int v26; // eax
  int v27 = 0; // eax
  int v29; // [esp-Ch] [ebp-168h]
  int v30; // [esp-4h] [ebp-160h]
  _BYTE v34[256]; // [esp+Ch] [ebp-150h] BYREF
  char v35[40]; // [esp+10Ch] [ebp-50h] BYREF
  char v36[20]; // [esp+134h] [ebp-28h] BYREF
  _DWORD *v37; // [esp+148h] [ebp-14h]
  _DWORD *v38; // [esp+14Ch] [ebp-10h]
  char *v39; // [esp+150h] [ebp-Ch]
  int v40; // [esp+154h] [ebp-8h]
  char v41; // [esp+158h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_158 (word ptr): read as a word */
  v3 = 0;
  do
  {
    dword_1AD1E0 = (int)&v34[64 * (uint16_t)v3];
    qmemcpy(&v34[64 * (uint16_t)v3], &unk_183E15, 0x40u);
    v4 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, (uint16_t)word_183E0D[(uint16_t)v3]);
    v5 = dword_1AD1E0;
    *(_DWORD *)(dword_1AD1E0 + 22) = v4;
    sub_108611(v5, (int16_t)v3, v3);
    v6 = dword_1AD1E0;
    *(_BYTE *)(*(_DWORD *)(dword_1AD1E0 + 22) + 5) = 1;
    ++v3;
    *(_BYTE *)(*(_DWORD *)(v6 + 22) + 6) = 0;
  }
  while ( (uint16_t)v3 < 4u );
  v37 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1404);
  v7 = GetPictureBufferSize_12DAA4(180, 150);
  dword_1AD1F0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  v8 = GetPictureBufferSize_12DAA4(180, 48);
  dword_1AD1EC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v8);
  v41 = 0;
  v38 = LbxReloadNext_126B42((int)aAppPicsLbx, 0, mainPool_192ED4);
  v9 = 0;
  AssignAutoFunction_1191CA((int)DrawTechReviewHover_10852A, 2);
  do
  {
    v29 = (int16_t)v9;
    v10 = (_WORD *)(intptr_t)*(uint32_t *)(a1 + 4 * v9 + 16);
    v11 = word_183C33[2 * v9];
    v12 = word_183C31[2 * v9++];
    v40 = AddMultiButtonField_115383(v12, v11, (int)&unk_17A28B, v10, (int)&word_183E55, v29, &unk_17A28B, 40);
  }
  while ( v9 < 4u );
  v39 = AddButtonField_1151B0(410, 65, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 8), asc_17A289, 40);
  v13 = (int16_t *)AddButtonField_1151B0(410, 395, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 12), asc_17A289, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 6, v35, 40);
  PrintCentered_1210FD(416, 31, (int)v35);
  /* wave 179: the original ends at word_183CA7 - here the end of word_183C63 (4 records) */
  for ( i = word_183C63; (char *)i < (char *)word_183C63 + sizeof(word_183C63); i = (int16_t *)((char *)i + 17) )
    sub_109E01(i);
  v15 = 253;
  Fill_128C32(433, 115, 612, 253, 0);
  v16 = (int)v38;
  FlicDraw_12A478(433, 115, (int)v38);
LABEL_9:
  v17 = word_183E55 << 6;
  v18 = &v34[v17];
  LOBYTE(v15) = 0;
  dword_1AD1E0 = (int)&v34[v17];
LABEL_10:
  ServiceAudioTick_FE8BE((int)v18, v17, v16, v13);
  sub_109E01(word_183C63);
  FlicDraw_12A478(410, 65, *(_DWORD *)a1);
  FlicDraw_12A478(410, 395, *(_DWORD *)(a1 + 4));
  sub_10A4A7(dword_1AD1E0);
  CopyOffToBack_124DEC();
  RestoreFieldCount_119400((int16_t)v13);
  word_1AD1FC = GetFieldCount_113E65();
  word_1AD200 = sub_10A188(dword_1AD1E0);   /* wave 183: mov word_1A5200, ax */
  if ( (_BYTE)v15 )
    sub_10A5E3(dword_1AD1E0, word_1AD1FC);
  v17 = (int16_t)v39;
  v16 = (int16_t)v13;
  sub_10A689(dword_1AD1E0, (int16_t)v39, (int16_t)v13);
  v20 = sub_10A659(dword_1AD1E0);
  word_1AD202 = 0;
  byte_1AD206 = 1;
  dword_1AD1E4 = v20;
  sub_109DB5((int16_t)v13, v13);
  while ( 1 )
  {
    MarkTime_12C2A0();
    if ( byte_1AD206 )
    {
      v21 = dword_1AD1E0;
      if ( *(_BYTE *)(dword_1AD1E0 + 21) )
      {
        CreateBlankPicture_12D8F5(180, 150, dword_1AD1F0);
        CreateBlankPicture_12D8F5(180, 48, dword_1AD1EC);
        v22 = *(uint8_t *)(*(uint8_t *)(dword_1AD1E4 + 6) + dword_1AD1E4 + 126);
        v23 = (int)v37;
        GetHelpLbxName_A6547(v36);
        v24 = LbxReloadRecords_126BDD((int)v36, 0, v23, v22, 1u, 1403);
        SetFontStyle_120BB5(2, (int)&unk_183B1E);
        sub_103BE2(2u, 4u, 173, (int)v24 + 103, 0, dword_1AD1F0);
        word_1AD1FE = v22;
        SetFontStyle_120BB5(4, (int)&unk_183B1E);
        v30 = dword_1AD1EC;
        v15 = (int)GetTechNameWithLevel_10F7A1(word_1AD1FE, a3);
        v25 = sub_103BE2(0, 0xCu, 176, v15, 2, v30);
        ServiceAudioTick_FE8BE(v25, 12, 176, v13);
        if ( v41 )
          ReleaseBlock_1113CC(mainPool_192ED4, 12);
        MarkBlock_1112EC(mainPool_192ED4, 12);
        v17 = v22;
        v16 = mainPool_192ED4;
        v41 = 1;
        dword_1AD1E8 = (int)LbxReloadNext_126B42((int)aAppPicsLbx_0, v22, mainPool_192ED4);
        FlicUnpackIfNeeded_12B79D(dword_1AD1E8);
        v21 = ApplyPaletteChanges_131F7B();
      }
    }
    v26 = GetInput_1171AB(v21, v17, v16, v15);
    v15 = v26;
    if ( word_19994C )
      break;
    if ( (int16_t)v26 <= (int16_t)v40 )
    {
      if ( !(_WORD)v26 )
      {
        LOBYTE(v27) = DrawTechReviewHover_10852A();
        TogglePagesWithAudio_1077D(0, v17, v16, v13);
        ReleaseTime_12C2C6(2);
      }
    }
    else if ( (_WORD)v26 == (_WORD)v13
           && (HIWORD(v18) = HIWORD(dword_1AD1E0), LOBYTE(v18) = ScrollListNext_10A527(dword_1AD1E0), (_BYTE)v18)
           || (_WORD)v15 == (_WORD)v39 && (LOBYTE(v18) = ScrollListPrev_10A540(dword_1AD1E0), (_BYTE)v18) )
    {
      LOBYTE(v15) = 1;
      goto LABEL_10;
    }
    if ( (_WORD)v15 && (int16_t)v15 <= (int16_t)v40 )
    {
      if ( (int16_t)v15 >= a2 )
        goto LABEL_9;
      FlicDraw_12A478(434, 264, dword_1AD1F0);
      v17 = 60;
      v16 = dword_1AD1EC;
      FlicDraw_12A478(434, 60, dword_1AD1EC);
      v26 = TogglePages_124ECB();
      break;
    }
  }
  ServiceAudioTick_FE8BE(v26, v17, v16, v13);
  return v15;
}
// 1084DC: conditional instruction was optimized away because cx.2!=0
// 183C31: using guessed type int16_t word_183C31[];
// 183C33: using guessed type int16_t word_183C33[7];
// 183C63: using guessed type int16_t word_183C63[34];
// 183CA7: using guessed type int16_t word_183CA7[34];
// 183E0D: using guessed type int16_t word_183E0D[4];
// 183E55: using guessed type int16_t word_183E55;
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 1AD1E0: using guessed type int dword_1AD1E0;
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1E8: using guessed type int dword_1AD1E8;
// 1AD1EC: using guessed type int dword_1AD1EC;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD1FE: using guessed type int16_t word_1AD1FE;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;


//----- (0010852A) --------------------------------------------------------
char DrawTechReviewHover_10852A()
{
  int16_t v0; // bx
  unsigned int v1; // eax

  v0 = (uint16_t)GetHoverField_114177();
  if ( GetMouseButtons_124075() || byte_1AD206 || v0 < word_1AD1FC || v0 > word_1AD200 || v0 == word_1AD202 )
  {
    if ( *(_BYTE *)(dword_1AD1E0 + 21) )
    {
      FlicDraw_12A478(433, 115, dword_1AD1E8);
      byte_1AD206 = 0;
      FlicDraw_12A478(434, 264, dword_1AD1F0);
      FlicDraw_12A478(434, 60, dword_1AD1EC);
    }
  }
  else
  {
    sub_10A5E3(dword_1AD1E0, v0);
    v1 = sub_10A659(dword_1AD1E0);
    byte_1AD206 = 1;
    dword_1AD1E4 = v1;
    word_1AD202 = v0;
  }
  sub_10A21D(dword_1AD1E0, dword_1AD1E4);
  return sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);
}
// 1AD1E0: using guessed type int dword_1AD1E0;
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1E8: using guessed type int dword_1AD1E8;
// 1AD1EC: using guessed type int dword_1AD1EC;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;


//----- (00108611) --------------------------------------------------------
void sub_108611(int a1, int a2, int a3)
{
  _BYTE *v3; // esi
  uint8_t *v4; // edi
  uint8_t v5; // al
  int v6; // eax
  uint8_t v7; // cl
  int v8; // [esp+0h] [ebp-8h]
  char *v9; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v8 = a1;   /* wave 179: asm 0x108619 push eax = var_8 */
  v3 = (_BYTE *)(intptr_t)*(uint32_t *)(a1 + 22);
  v4 = off_183B0E[(int16_t)a2];   /* wave 179: asm 0x108620 off_17BB0E[edi*4] */
  v3[73] = 0;
  *(_BYTE *)(a1 + 21) = 1;
  v9 = v3 + 7;
  while ( (v4[1] & 8) == 0 )
  {
    if ( (v4[1] & 4) != 0 )
    {
      if ( v3[73] )
      {
        v9 += 158;
        v3 += 158;
        ++*(_BYTE *)(v8 + 21);
      }
      a2 = *v4;
      LoadLbxMessage_249F9(aBilltex2Lbx, a2, v9, 64);
      v5 = *v4;
      v3[72] = 0;
      v3[73] = 0;
      a3 = 0;
      v3[71] = v5;
    }
    else
    {
      a2 = curPlayerPtr_192BD8;
      if ( *(_BYTE *)(curPlayerPtr_192BD8 + *v4 + 279) == 3 )
      {
        v6 = (uint16_t)a3;
        v7 = *v4;
        v3[(uint16_t)a3 + 126] = *v4;
        a2 += v7;
        LOBYTE(a2) = *(_BYTE *)(a2 + 279);
        ++a3;
        v3[v6 + 142] = a2;
        ++v3[73];
      }
    }
    v4 += 2;
  }
  if ( !v3[73] )
    --*(_BYTE *)(v8 + 21);
  sub_10A0A7(v8, (uint16_t)a2, a3);   /* 1086D1 jmp locret_108023 */
}
// 183B0E: using guessed type _UNKNOWN *off_183B0E;
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (001086D6) --------------------------------------------------------
/* wave 179: register arguments - asm 0x1086DC push eax (x), push edx (y),
   push ecx (bitmap), 0x1086EC movzx eax, bx (player). Hex-Rays had turned the
   locals arg_2A/arg_6A/arg_6E of the enter frame into stack arguments a2..a27
   and left x, y and the bitmap uninitialized. */
void sub_1086D6(int a1, int a2, int a3, int a4)
{
  char v27; // dl
  char *v28; // esi
  char *v29; // edi
  char *v30; // esi
  char *v31; // edi
  char *v32; // esi
  char *v33; // edi
  int16_t v34; // dx
  int16_t v35; // ax
  int v36; // ecx
  char *v37; // ebx
  int v38; // [ebp-12h] = ecx
  int16_t v39; // [ebp-Eh] = edx
  int16_t v40; // [ebp-Ah] = eax
  char v42[64]; // [ebp-6h] .. [ebp+3Ah]: sprintf target
  char v43[64]; // [ebp+3Ah] arg_2A
  uint8_t *v44; // [ebp+7Ah] arg_6A
  uint32_t v45; // [ebp+7Eh] arg_6E

  v40 = (int16_t)a1;
  v39 = (int16_t)a2;
  v38 = a4;
  if ( (uint16_t)a3 >= numPlayers_199998 )
LABEL_40:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x1075A1 je epilog funkce */
  v45 = 0;
  v44 = 3753 * (uint16_t)a3 + (uint8_t*)players_197F98 + 2207;
  while ( 1 )
  {
    v27 = v44[(uint16_t)v45];
    if ( !v27 && (uint16_t)v45 )
      goto LABEL_39;
    strcpy(v43, "^ ");
    if ( (uint16_t)v45 )
    {
      if ( (uint16_t)v45 == 15 )
      {
        if ( v27 >= 0 )
          v28 = (char *)dword_192190[(uint16_t)v45];
        else
          v28 = (char *)dword_19220C;
      }
      else
      {
        v28 = (char *)dword_192190[(uint16_t)v45];
      }
    }
    else
    {
      v28 = (char *)dword_192228[v27];
    }
    v29 = v43 - 1;
    do
      ++v29;
    while ( *v29 );
    strcpy(v29, v28);
    if ( g_orion150 && (uint16_t)v45 && (uint16_t)v45 < 0xAu )   /* 1.50 1087A7: sub_1E1327 - sub_1E8167, jmp loc_108871 */
      sub_1E8167((_BYTE *)v43, (uint16_t)v45, v27);
    if ( !(uint16_t)v45 || (uint16_t)v45 >= 0xAu || g_orion150 )
    {
      v34 = v39;
      v35 = v40;
      v36 = v38;
      v37 = v43;
      goto LABEL_38;
    }
    if ( (uint16_t)v45 >= 2u )
    {
      if ( (uint16_t)v45 <= 2u )
      {
        strcpy(v42, v43);
        if ( v27 >= 0 )
        {
          if ( v27 == 2 )
            v32 = a1_1;
          else
            v32 = a2_1;
        }
        else
        {
          v32 = a05;
        }
LABEL_26:
        v33 = (char *)v42 - 1;   /* vlna 124: cil je sousedni buffer v42, ne &v41 */
        do
          ++v33;
        while ( *v33 );
        strcpy(v33, v32);
        goto LABEL_36;
      }
      if ( (uint16_t)v45 == 5 )
      {
        strcpy(v42, v43);
        if ( v27 >= 0 )
          v30 = asc_17A2DA;
        else
          v30 = asc_17A2D8;
        v31 = (char *)v42 - 1;   /* vlna 124: cil je sousedni buffer v42, ne &v41 */
        do
          ++v31;
        while ( *v31 );
        strcpy(v31, v30);
        if ( v27 == 2 )
          v32 = a1Bc;
        else
          v32 = a05Bc;
        goto LABEL_26;
      }
    }
    sprintf(v42, "%s%+i", v43, v27);
LABEL_36:
    v34 = v39;
    v35 = v40;
    v36 = v38;
    v37 = v42;
LABEL_38:
    PrintToBitmap_122A6E(v35, v34, (int)v37, v36);
    v39 += fontLineSpacing_1B3EA2;
LABEL_39:
    ++v45;
    if ( (uint16_t)v45 >= 0x1Fu )
      goto LABEL_40;
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192190: using guessed type int dword_192190[31];
// 19220C: using guessed type int dword_19220C;
// 192228: using guessed type int dword_192228[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;


//----- (001088A0) --------------------------------------------------------
char sub_1088A0_131( int a1, int a2, unsigned int a3)
{
  int v4; // ecx
  int16_t v5; // di
  uint16_t v6; // bx
  unsigned int v7 = 0; // eax
  int v8 = 0; // edx
  int v9; // eax
  int16_t v10; // dx
  int v12; // [esp+0h] [ebp-10h]
  int16_t v13; // [esp+4h] [ebp-Ch]
  int v14; // [esp+8h] [ebp-8h]
  int16_t v15; // [esp+Ch] [ebp-4h]

  v4 = a2;
  v12 = (uint8_t*)players_197F98 + 3753 * a3 + 2207;
  v5 = 443;
  v15 = a1 + 175;
  v13 = 442;
  v6 = 0;
  v14 = a2 + 9;
  do
  {
    LOBYTE(v7) = *(_BYTE *)(v12 + v6);
    if ( (_BYTE)v7 || !v6 )
    {
      if ( v6 )
      {
        if ( v6 == 15 )
        {
          if ( (v7 & 0x80u) == 0 )
            word_1ACFEC[5 * word_1AD1FA] = 457;
          else
            word_1ACFEC[5 * word_1AD1FA] = 458;
          goto LABEL_14;
        }
        if ( v6 >= 0xFu )
        {
          word_1ACFEC[5 * word_1AD1FA] = v5;
          goto LABEL_14;
        }
        v9 = 5 * word_1AD1FA;
        LOWORD(v8) = v13;
      }
      else
      {
        v8 = (char)v7 / 2 + 474;
        v9 = 5 * word_1AD1FA;
      }
      word_1ACFEC[v9] = v8;
LABEL_14:
      v7 = 10 * word_1AD1FA;
      word_1ACFEE[v7 / 2] = a1;
      word_1ACFF0[v7 / 2] = v4;
      ++word_1AD1FA;
      word_1ACFF2[v7 / 2] = v15;
      v10 = v14;
      v4 += Hook150_CodeByte(0x1089A6, 13);
      v14 += Hook150_CodeByte(0x1089AA, 13);
      word_1ACFF4[v7 / 2] = v10;
    }
    ++v13;
    ++v6;
    ++v5;
  }
  while ( v6 < 0x1Fu );
  return v7;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1ACFEC: using guessed type int16_t word_1ACFEC[];
// 1ACFEE: using guessed type int16_t word_1ACFEE[];
// 1ACFF0: using guessed type int16_t word_1ACFF0[];
// 1ACFF2: using guessed type int16_t word_1ACFF2[];
// 1ACFF4: using guessed type int16_t word_1ACFF4[];
// 1AD1FA: using guessed type int16_t word_1AD1FA;


//----- (001089C6) --------------------------------------------------------
/* wave 179: two register arguments - asm 0x1089CE push eax (var_108 = v25),
   0x1089CF push edx (var_10C = v24). */
int InfoRaceStatisticsPage_1089C6(int a1, int a2)
{
  int v0; // eax
  _DWORD *v1; // ecx
  int v2; // eax
  int v3; // ecx
  _DWORD *v4; // eax
  uint16_t v5; // bx
  int v6; // ecx
  uint16_t v7; // bx
  int v8; // ecx
  int v9; // eax
  int16_t *v10; // ecx
  int16_t *v11; // edi
  int v12; // edi
  int v13; // esi
  int v14; // ecx
  int v15; // ebx
  int v16; // ebx
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // edx
  int v21; // eax
  int v22; // eax
  int v24; // [esp+0h] [ebp-8Ah]
  int v25; // [esp+4h] [ebp-86h]
  int v26[8]; // [esp+8h] [ebp-82h] BYREF
  int64_t v27; // [esp+28h] [ebp-62h]
  int v28[10]; // [esp+30h] [ebp-5Ah] BYREF
  int v29[4]; // [esp+58h] [ebp-32h] BYREF
  hr_int128_t v30; // [esp+68h] [ebp-22h]
  char v31[40]; // [esp+80h] [ebp-Ah] BYREF
  char v32[64]; // [esp+A8h] [ebp+1Eh] BYREF
  _DWORD *v33; // [esp+E8h] [ebp+5Eh]
  int v34; // [esp+ECh] [ebp+62h]
  int16_t *v35; // [esp+F0h] [ebp+66h]
  int v36; // [esp+F4h] [ebp+6Ah]
  int v37; // [esp+F8h] [ebp+6Eh]
  int v38; // [esp+FCh] [ebp+72h]
  int v39; // [esp+100h] [ebp+76h]
  int v40; // [esp+104h] [ebp+7Ah]
  int v41; // [esp+108h] [ebp+7Eh]

  a2 = (int16_t)a2;   /* edx spilled to var_10C (word ptr): read as a word */
  v25 = a1;
  v24 = a2;
  LoadLbxMessage_249F9(aBilltextLbx, 14, (char *)v26, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 15, (char *)v29, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 16, (char *)v28, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 7, v31, 40);
  PrintCentered_1210FD(416, 31, (int)v31);
  sub_109FBA(v25);
  byte_199BA3[0] = currentPlayer_19999C;
  sub_102597(1, 1);
  v0 = GetPictureBufferSize_12DAA4(183, 20);
  v1 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v0);
  v33 = v1;
  CreateBlankPicture_12D8F5(183, 20, (int)v1);
  SetFontStyleOutline_120D79(2, (int)&unk_183B2E);
  v40 = 0;
  PrintToBitmapCentered_1229C5(91, 2, (int)v26, (int)v1);
  do
  {
    v2 = GetPictureBufferSize_12DAA4(183, 164);
    v3 = (uint16_t)v40;
    v4 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v2);
    v37 = 4 * v3;
    *(_DWORD *)&v32[v37 + 32] = v4;
    CreateBlankPicture_12D8F5(183, 164, (int)v4);
    if ( v3 >= word_199934 )
    {
      v8 = v37;
      SetFontStyle_120BB5(4, (int)&unk_183B1E);
      PrintToBitmapCentered_1229C5(91, 0, (int)v29, *(_DWORD *)&v32[v8 + 32]);
    }
    else
    {
      v5 = (uint8_t)byte_199BA3[v3];
      SetFontStyle_120BB5(4, dword_1ACFC0[(uint8_t)byte_199BA3[v3]]);
      v36 = v5;
      v6 = v37;
      strcpy(v32, (char *)(3753 * v5 + (uint8_t*)players_197F98 + 21));
      strupr(v32);
      PrintToBitmapCentered_1229C5(91, 0, (int)v32, *(_DWORD *)&v32[v6 + 32]);
      v7 = v36;
      SetFontStyle_120BB5(Hook150_1E1345((uint16_t)v36), dword_1ACFC0[v36]);   /* 1.50 108B8B */
      sub_1086D6(0, 22, v7, *(_DWORD *)&v32[v6 + 32]);   /* wave 179: asm 0x108B90 */
    }
    ++v40;
  }
  while ( (uint16_t)v40 < 8u );
  if ( word_199934 > 4 )
    AddButtonField_1151B0(385, 427, (int)&unk_17A28B, ((_WORD *)(uintptr_t)*(uint32_t *)(v25 + 80)), &unk_17A28B, 40);
  AssignAutoFunction_1191CA((int)nullsub_17, 2);
  v9 = (int)&unk_183CEB;
  /* wave 179: the original ends at unk_183CEB - here the end of word_183CA7 (4 records) */
  v35 = (int16_t *)((char *)word_183CA7 + sizeof(word_183CA7));
  do
  {
    word_1AD1FA = 0;
    v10 = word_183CA7;
    v11 = v35;
    while ( v10 < v11 )
    {
      v9 = sub_109E01(v10);
      v10 = (int16_t *)((char *)v10 + 17);
    }
    if ( byte_1AD209 == 1 )
      v12 = 0;
    else
      v12 = 4;
    v41 = 0;
    do
    {
      v13 = (uint16_t)v41;
      LOWORD(v9) = word_183E57[v13];
      v39 = v9;
      LOWORD(v9) = word_183E5F[v13];
      v38 = v9;
      DrawLine_134D2D(
        (int16_t)(v39 + 10),
        (int16_t)(v9 + 17),
        (int16_t)(v39 + 173),
        (int16_t)(v9 + 17),
        (uint8_t)byte_183B24);
      v14 = (uint16_t)v12;
      v15 = *(_DWORD *)&v32[4 * (uint16_t)v12 + 32];
      v34 = (int16_t)v39;
      FlicDraw_12A478(v39, v38, v15);
      v16 = (uint8_t)byte_199BA3[(uint16_t)v12];
      v36 = 3753 * v16;
      if ( *(_BYTE *)(3753 * v16 + (uint8_t*)players_197F98 + 36) )
      {
        v16 = (int)v33;
        v9 = FlicDraw_12A478(v34, v38 + 11, (int)v33);
      }
      else
      {
        v9 = word_199934;
        if ( (uint16_t)v12 < word_199934 )
          sub_1088A0(word_183E57[v13], (int16_t)(word_183E5F[v13] + 22), v16);
      }
      ++v41;
      ++v12;
    }
    while ( (uint16_t)v41 < 4u );
    v17 = 5 * word_1AD1FA;
    word_1ACFEC[v17] = 242;
    word_1ACFEE[v17] = 0;
    word_1ACFF0[v17] = 40;
    word_1ACFF2[v17] = 205;
    ++word_1AD1FA;
    word_1ACFF4[v17] = 197;
    v18 = 5 * word_1AD1FA;
    word_1ACFEC[v18] = 243;
    word_1ACFEE[v18] = 0;
    word_1ACFF0[v18] = 198;
    word_1ACFF2[v18] = 205;
    ++word_1AD1FA;
    word_1ACFF4[v18] = 479;
    v19 = 5 * word_1AD1FA;
    word_1ACFEC[v19] = 248;
    word_1ACFEE[v19] = 206;
    word_1ACFF0[v19] = 0;
    word_1ACFF2[v19] = 639;
    ++word_1AD1FA;
    word_1ACFF4[v19] = 479;
    DeactivateHelpList_1196F7();
    v20 = word_1AD1FA;
    SetHelpList_1196B8((int)word_1ACFEC, word_1AD1FA);
    CopyOffToBack_124DEC();
    sub_109DB5(v16, (int16_t *)v12);
    do
    {
      v9 = GetInput_1171AB(v9, v20, v16, v14);
      v20 = v9;
      if ( word_19994C )
      {
        v21 = 0;
        return nullsub_17(v21, v20);
      }
      if ( (int16_t)v9 < (int16_t)v24 )
      {
        if ( !(_WORD)v9 )
        {
          MarkTime_12C2A0();
          TogglePagesWithAudio_1077D(0, v20, v16, (int16_t *)v12);
          v9 = ReleaseTime_12C2C6(2);
        }
      }
      else
      {
        LOBYTE(v9) = byte_1AD209 == 0;
        byte_1AD209 = byte_1AD209 == 0;
      }
    }
    while ( !(_WORD)v20 );
  }
  while ( (int16_t)v20 >= (int16_t)v24 );
  v21 = v20;
  return nullsub_17(v21, v20);
}
// 108E62: using guessed type int nullsub_17(_DWORD, _DWORD);
// 13EE59: using guessed type int strupr(_DWORD);
// 183B24: using guessed type char byte_183B24;
// 183CA7: using guessed type int16_t word_183CA7[34];
// 183E57: using guessed type int16_t word_183E57[];
// 183E5F: using guessed type int16_t word_183E5F[];
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1ACFC0: using guessed type int dword_1ACFC0[];
// 1ACFEC: using guessed type int16_t word_1ACFEC[];
// 1ACFEE: using guessed type int16_t word_1ACFEE[];
// 1ACFF0: using guessed type int16_t word_1ACFF0[];
// 1ACFF2: using guessed type int16_t word_1ACFF2[];
// 1ACFF4: using guessed type int16_t word_1ACFF4[];
// 1AD1FA: using guessed type int16_t word_1AD1FA;
// 1AD209: using guessed type char byte_1AD209;


//----- (00108E63) --------------------------------------------------------
int sub_108E63(int result, int a2, unsigned int a3)
{
  int16_t v3; // cx
  int64_t v4[32]; // [esp+0h] [ebp-100h] BYREF

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = result;
  if ( a3 <= 0xFAu )
  {
    SetFontLineSpacing_120E24(10);
    sub_EEC98(((int64_t)(uint32_t)(uintptr_t)&byte_1AA414[18 * (uint8_t)a3] << 32) | (uint32_t)(uintptr_t)v4);   /* wave 183: 108E85 eax = buffer, edx = report bl */
    Print_1212B3(v3, a2, (int)asc_17A2F9);
    return PrintWrappedTextAltEx_103BC4(v3 + 13, a2, 345, (int)v4, 0);
  }
  return result;
}


//----- (00108EC3) --------------------------------------------------------
int sub_108EC3(int result, int a2, int a3, int a4)
{
  int v4; // esi
  _BYTE *v5; // ebx
  int v6 = 0; // eax
  uint16_t v7; // cx
  int16_t v8; // ax
  int v9; // edx
  int v10; // eax
  int v11; // edi
  int64_t v12[32]; // [esp+0h] [ebp-10Ch] BYREF
  int v13; // [esp+100h] [ebp-Ch]
  int v14; // [esp+104h] [ebp-8h]
  int v15; // [esp+108h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = result;
  v14 = a3;
  v13 = a4;
  if ( (_WORD)a2 )
  {
    v5 = ((_BYTE *)(uintptr_t)*(uint32_t *)(result + 22));
    *(_BYTE *)(result + 21) = a2;
    LOWORD(v6) = sub_EEBF8(currentPlayer_19999C);
    v7 = v6;
    v15 = a2 + v6;
    SetFontStyle_120BB5((uint16_t)v14, (int)&unk_183B1E);
    SetFontLineSpacing_120E24((int16_t)v13);
    do
    {
      v5[7] = 0;
      v5[72] = 0;
      v5[71] = v7;
      v5[126] = v7;
      sub_EEC98(((int64_t)(uint32_t)(uintptr_t)&byte_1AA414[18 * v7] << 32) | (uint32_t)(uintptr_t)v12);   /* wave 183: 108F18 edx = report cx */
      v8 = MeasureTextHeightAlt_103CAF(*(_WORD *)(v4 + 4), (int)v12);
      v9 = v8 % (int)(uint16_t)v13;
      v5[73] = v8 / (int)(uint16_t)v13;
      v10 = 0;
      do
      {
        v11 = (int16_t)v10++;
        v5[v11 + 142] = 0;
        v5[(int16_t)v10 + 126] = -1;
        LOWORD(v9) = (uint8_t)v5[73];
      }
      while ( (int16_t)v10 < (int16_t)v9 );
      ++v7;
      v5 += 158;
    }
    while ( v7 < (uint16_t)v15 );
    return sub_10A0A7(v4, v9, (int)v5);
  }
  return result;
}
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108F81) --------------------------------------------------------
int sub_108F81(int a1, int a2)
{
  int v2; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = sub_108EC3(a1, a2, 4, 10);
  return nullsub_18(v2);
}
// 108F97: using guessed type int nullsub_18(_DWORD);


//----- (00108F98) --------------------------------------------------------
/* wave 178: returns the clicked id (tail loc_108E55 `mov eax, edx`), 0 on
   the quit flag (0x10915D `xor eax, eax`). */
int16_t InfoTurnSummaryPage_108F98(int a1, int a2)
{
  int16_t *v3; // eax
  int16_t *v4; // edi
  char *v5; // ebx
  int v6; // edx
  int v7; // eax
  int v8; // eax
  int v9; // ebx
  int16_t v10; // ax
  int16_t v11; // dx
  int v12; // edx
  void *v13; // eax
  int v14; // eax
  char v15[0x3DB8]; // [esp+0h] [ebp-3DD6h] BYREF - wave 183: list item buffer (was 1 byte -> stack overrun)
  char v16[64]; // [esp+3DB8h] [ebp-1Eh] BYREF
  char v17[40]; // [esp+3DF8h] [ebp+22h] BYREF
  char v18[40]; // [esp+3E20h] [ebp+4Ah] BYREF
  int16_t *v19; // [esp+3E48h] [ebp+72h]
  char *v20; // [esp+3E4Ch] [ebp+76h]
  int v21; // [esp+3E50h] [ebp+7Ah]
  char *v22; // [esp+3E54h] [ebp+7Eh]

  v21 = a2;
  LoadLbxMessage_249F9(aBilltextLbx, 16, v17, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 8, v18, 40);
  PrintCentered_1210FD(416, 31, (int)v18);
  LoadLbxMessage_249F9(aBilltextLbx, 26, v16, 60);
  DecodeMsgPlain_24E54(v16, 60);
  LOWORD(v3) = sub_EEC02(currentPlayer_19999C);
  v4 = v3;
  v19 = v3;
  if ( (int16_t)v3 > 0 )
  {
    v20 = AddButtonField_1151B0(592, 84, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 56), asc_17A289, 40);
    v22 = AddButtonField_1151B0(592, 395, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 60), asc_17A289, 40);
    dword_183EB9 = (int)(intptr_t)v15;
    sub_108EC3((int)&unk_183EA3, (int16_t)v4, 4, 10);
    dword_1ACFE8 = sub_10A5A3((int)&unk_183EA3, byte_1AD208);
  }
LABEL_3:
  sub_109E01(word_183CEB);
  SetFontStyle_120BB5(4, (int)&unk_183B1E);
  PrintCentered_1210FD(414, 66, (int)v16);
  DrawLine_134D2D(238, 81, 580, 81, 184);
  FlicDraw_12A478(592, 84, *(_DWORD *)(a1 + 48));
  FlicDraw_12A478(592, 395, *(_DWORD *)(a1 + 52));
  if ( (_WORD)v19 )
  {
    v9 = (int16_t)v22;
    RestoreFieldCount_119400((int16_t)v22);
    word_1AD1FC = GetFieldCount_113E65();
    word_1AD200 = sub_10A188((int)&unk_183EA3);   /* wave 183: mov word_1A5200, ax */
    v11 = (int16_t)v20;
    sub_10A4A7((int)&unk_183EA3);
    sub_10A689((int)&unk_183EA3, v11, v9);
    v12 = 2;
    AssignAutoFunction_1191CA((int)sub_1092BD, 2);
    CopyOffToBack_124DEC();
    sub_109DB5(v9, v4);
    while ( 1 )
    {
      v13 = (void *)GetInput_1171AB(0, v12, v9, 81);
      v12 = (int)v13;
      if ( word_19994C )
        break;
      if ( (int16_t)v13 < word_1AD1FC || (int16_t)v13 > word_1AD200 )
      {
        if ( (int16_t)v13 < (int16_t)v21 || (int16_t)v19 <= 0 )
        {
          if ( !(_WORD)v13 )
          {
            MarkTime_12C2A0();
            sub_1092BD();
            TogglePagesWithAudio_1077D(0, v12, v9, v4);
            v13 = (void *)ReleaseTime_12C2C6(2);
          }
        }
        else
        {
          if ( (_WORD)v13 == (_WORD)v22 )
          {
            v13 = &unk_183EA3;
            LOBYTE(v13) = ScrollListNext_10A527((int)&unk_183EA3);
            if ( (_BYTE)v13 )
              goto LABEL_3;
          }
          if ( (_WORD)v12 == (_WORD)v20 )
          {
            LOBYTE(v13) = ScrollListPrev_10A540((int)&unk_183EA3);
            if ( (_BYTE)v13 )
              goto LABEL_3;
          }
        }
      }
      else
      {
        v9 = dword_1ACFE8;
        LOBYTE(v13) = sub_EF6F0(&byte_1AA414[18 * *(uint8_t *)(dword_1ACFE8 + 71)]);
        if ( (_BYTE)v13 )
        {
          v9 = dword_1ACFE8;
          currentScreen_199A08 = 1;
          returnScreen_199A10 = 9;
          LOBYTE(v13) = *(_BYTE *)(dword_1ACFE8 + 71);
          LOWORD(v12) = word_1AD204;
          byte_1AD208 = (char)v13;
        }
      }
      if ( (_WORD)v12 && (int16_t)v12 < (int16_t)v21 )
        return (int16_t)v12;   /* wave 178: asm 0x1092B8 -> loc_108E55 */
    }
  }
  else
  {
    v5 = v17;
    SetFontStyle_120BB5(4, (int)&unk_183B1E);
    PrintCentered_1210FD(414, 216, (int)v17);
    v6 = 2;
    AssignAutoFunction_1191CA((int)nullsub_18, 2);
    CopyOffToBack_124DEC();
    sub_109DB5((int)v17, v4);
    while ( 1 )
    {
      v5 = (char *)GetInput_1171AB(0, v6, (int)v5, 81);
      v6 = (int)v5;
      if ( word_19994C )
        break;
      MarkTime_12C2A0();
      TogglePagesWithAudio_1077D(0, (int)v5, (int)v5, v4);
      v7 = ReleaseTime_12C2C6(2);
      if ( (_WORD)v5 )
        return (int16_t)(intptr_t)v5;   /* wave 178: asm 0x10917D -> loc_108E55 */
    }
  }
  return 0;   /* wave 178: asm 0x10915D `xor eax, eax` */
}
// 24E54: using guessed type int DecodeMsgPlain_24E54(_DWORD, _DWORD);
// 108F97: using guessed type int nullsub_18();
// 183CEB: using guessed type int16_t word_183CEB[8];
// 183EB9: using guessed type int dword_183EB9;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 1AA414: using guessed type _BYTE byte_1AA414[1800];
// 1ACFE8: using guessed type int dword_1ACFE8;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD204: using guessed type int16_t word_1AD204;
// 1AD208: using guessed type char byte_1AD208;


//----- (001092BD) --------------------------------------------------------
void sub_1092BD()
{
  int16_t v0; // ax

  off_183ECF = (uint32_t)(uintptr_t)&unk_183B26;   /* wave 179: 32-bit pointer slot */
  v0 = (uint16_t)GetHoverField_114177();
  if ( v0 >= word_1AD1FC && v0 <= word_1AD200 )
    sub_10A5E3((int)&unk_183EA3, v0);
  dword_1ACFE8 = sub_10A659((int)&unk_183EA3);
  sub_10A3AD((int)&unk_183EA3, dword_1ACFE8);
  off_183ECF = (uint32_t)(uintptr_t)&unk_183B1E;   /* wave 179: 32-bit pointer slot */
  sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);   /* wave 184: 10932C jmp 108608 */
}
// 183ECF: using guessed type _UNKNOWN *off_183ECF;
// 1ACFE8: using guessed type int dword_1ACFE8;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;


//----- (00109331) --------------------------------------------------------
/* PORT (vlna 123): asm `mov esi, eax / mov edi, edx` - funkce ma DVA registrove
   argumenty a oba predava dal (`movsx edx, di / mov eax, esi`). IDA druhy
   zahodila. */
/* wave 178: returns what the selected sub-page returns (tail locret_108023);
   byte_1AD207 > 2 goes to loc_107FEE `xor eax, eax`. */
int16_t InfoReferencePage_109331(int a1, int a2)
{
  char v2[40]; // [esp+0h] [ebp-28h] BYREF

  LoadLbxMessage_249F9(aBilltextLbx, 9, v2, 40);
  PrintCentered_1210FD(416, 31, (int)v2);
  SetFontStyle_120BB5(4, (int)&unk_183B1E);
  if ( byte_1AD207 )
  {
    if ( (uint8_t)byte_1AD207 <= 1u )
    {
      sub_1039B9();
      return ReferenceCategoryPage_10988E(a1);
    }
    if ( byte_1AD207 != 2 )
      return 0;   /* asm 0x109384 -> loc_107FEE */
    sub_1039C8();
    return ReferenceHowToPage_109762(a1);
  }
  sub_103990();
  return ReferenceCategoriesPage_1093CD(a1, (int16_t)a2);
}
// 1AD207: using guessed type char byte_1AD207;


//----- (001093CD) --------------------------------------------------------
/* PORT (vlna 123): `enter 6C4h, 0` + `push edx` - var_6C8 (= v20) je SPILLNUTY
   druhy registrovy argument. IDA ho zahodila (`variable 'v20' is possibly
   undefined`) a vstupni smycka pak porovnavala `v16 >= v20` proti smetim:
   misto ukonceni si vybrala nahodnou polozku a `dword_192C08[word_1AD1F8]`
   ukazovalo na nulu -> pad ve `strcpy`. */
/* wave 178: returns the clicked id (loc_108E55) or 0 (loc_10964D). */
int16_t ReferenceCategoriesPage_1093CD(int a1, int a2)
{
  int16_t *v0; // edx
  int v1; // ecx
  int v2; // ebx
  int v3; // eax
  int16_t v4; // ax
  uint16_t v5; // si
  int v6; // edi
  _OWORD *v7; // ebx
  int64_t v8; // rax
  int16_t *v9; // edi
  uint16_t v10; // si
  char *v11; // eax
  _OWORD *v12; // ebx
  int64_t v13; // rax
  void *v14; // edx
  int v15; // eax
  int v16; // eax
  int16_t v17; // ax
  int v18; // eax
  char *v19; // [esp-4h] [ebp-64Ah]
  int16_t v20; // [esp+0h] [ebp-646h]
  _OWORD v21[48]; // [esp+4h] [ebp-642h] BYREF
  _OWORD v22[52]; // [esp+304h] [ebp-342h] BYREF
  char v23[76]; // [esp+644h] [ebp-2h] BYREF
  char v24[20]; // [esp+690h] [ebp+4Ah] BYREF
  _DWORD *v25; // [esp+6A4h] [ebp+5Eh]
  int v26; // [esp+6A8h] [ebp+62h]
  int v27; // [esp+6ACh] [ebp+66h]
  int v28; // [esp+6B0h] [ebp+6Ah]
  int v29; // [esp+6B4h] [ebp+6Eh]
  int v30; // [esp+6B8h] [ebp+72h]
  int v31; // [esp+6BCh] [ebp+76h]
  int v32; // [esp+6C0h] [ebp+7Ah]
  int v33; // [esp+6C4h] [ebp+7Eh]

  a2 = (int16_t)a2;   /* edx spilled to var_6C8 (word ptr): read as a word */
  v20 = a2;   /* wave 181: v20 saved by the prologue (push edx) */
  v20 = (int16_t)a2;
  (void)a1;   /* eax se v teto funkci nepouziva (v asm se nespilluje) */
  v0 = (int16_t *)unk_183CFC;
  dword_1ACFE0 = (int)v22;
  dword_1ACFE4 = (int)v21;
  /* PORT (vlna 123): v originale je hranice smycky ADRESA nasledujiciho
     symbolu (`v0 < word_183D40`), coz v C neplati - pole jsou samostatne
     objekty. Pocitame proto pres velikost tabulky: 68 B = ctyri zaznamy. */
  while ( (char *)v0 < unk_183CFC + sizeof(unk_183CFC) )
  {
    sub_109E01(v0);
    v0 = (int16_t *)((char *)v0 + 17);
  }
  LoadLbxMessage_249F9(aBilltextLbx, 10, v23, 40);
  v1 = 40;
  Print_1212B3(224, 67, (int)v23);
  LoadLbxMessage_249F9(aBilltextLbx, 11, v23, 40);
  v2 = (int)v23;
  Print_1212B3(424, 67, (int)v23);
  if ( language_199CAE == 1 || language_199CAE == 2 )
    v3 = 3;
  else
    v3 = 4;
  SetFontStyle_120BB5(v3, (int)&unk_183B1E);
  v4 = GetFieldCount_113E65();
  v31 = 100;
  v27 = 0;
  v5 = 1;
  v33 = 98;
  v6 = 118;
  word_1AD1F6 = v4;
  do
  {
    if ( *(_BYTE *)dword_192C08[v5] > 0x39u )
    {
      v19 = (char *)dword_192C08[v5];
      v26 = (uint16_t)v27;
      v7 = &v22[3 * (uint16_t)v27];
      v1 = (int16_t)v6;
      /* PORT (vlna 123): asm `movsx edx, word ptr [ebp+82h+var_C]` je JESTE PRED
         `call sprintf_`, tedy y se bere z var_C (=v31) pred jeho zvysenim.
         IDA to spojila do int64 navratu sprintf a nechala `SWORD2(v8)` - text
         se pak kreslil na nesmyslne y a seznam v zelenem panelu na INFO byl
         prazdny. */
      int16_t y31 = (int16_t)v31;
      v8 = sprintf(v7, "^ %s", v19);
      v31 += 20;
      Print_1212B3(221, y31, (int)v7);
      v2 = 411;
      v6 += 20;
      AddHiddenField_11438B(221, v33, 411, v1, &unk_17A28B, 0);
      ++v27;
      v33 += 20;
      *(_WORD *)&v23[2 * v26 + 40] = v5;
    }
    ++v5;
  }
  while ( v5 < 0x11u );
  v30 = 100;
  v29 = 98;
  v28 = 118;
  v9 = 0;
  v25 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 84);
  word_1AD1F4 = GetFieldCount_113E65();
  GetHelpLbxName_A6547(v24);
  v10 = 0;
  v32 = sub_127233((int)v24, 15, v2, v1);
  while ( v10 < (uint16_t)v32 )
  {
    v11 = (char *)LbxReloadRecords_126BDD((int)v24, 15, (int)v25, (int16_t)v10++, 1u, 84);
    *((_DWORD *)&v22[48] + (uint16_t)v9) = *((_DWORD *)v11 + 20);
    /* vlna 123: totez v druhem sloupci - `movsx edx, word ptr [var_10]` je pred
       `add [var_10], 14h`, takze y je hodnota v30 PRED zvysenim. */
    int16_t y30 = (int16_t)v30;
    v30 += 20;
    v12 = &v21[3 * (uint16_t)v9];
    v9 = (int16_t *)((char *)v9 + 1);
    v1 = (int16_t)v28;
    v13 = sprintf(v12, "^ %s", v11);
    v28 += 20;
    Print_1212B3(421, y30, (int)v12);
    WORD2(v13) = v29;
    v2 = 611;
    v29 += 20;
    AddHiddenField_11438B(421, SWORD2(v13), 611, v1, &unk_17A28B, 0);
  }
  CopyOffToBack_124DEC();
  AssignAutoFunction_1191CA((int)DrawReferenceCategoriesHover_1096D9, 2);
  sub_109DB5(v2, v9);
  if ( language_199CAE == 1 || language_199CAE == 2 )
  {
    v14 = &unk_183B26;
    v15 = 3;
  }
  else
  {
    v14 = &unk_183B26;
    v15 = 4;
  }
  v16 = SetFontStyle_120BB5(v15, (int)&unk_183B26);
  while ( 1 )
  {
    v16 = GetInput_1171AB(v16, (int)v14, v2, v1);
    v14 = (void *)v16;
    if ( word_19994C )
      goto LABEL_31;
    if ( (int16_t)v16 >= v20 )
      break;
    if ( !(_WORD)v16 )
    {
      MarkTime_12C2A0();
      DrawReferenceCategoriesHover_1096D9();
      TogglePagesWithAudio_1077D(0, (int)v14, v2, v9);
      v16 = ReleaseTime_12C2C6(2);
    }
    if ( (_WORD)v14 && (int16_t)v14 < v20 )
      return (int16_t)(intptr_t)v14;   /* wave 178: asm 0x1096D4 -> loc_108E55 */
  }
  if ( (int16_t)v16 < word_1AD1F4 )
  {
    v17 = *(_WORD *)&v23[2 * ((int16_t)v16 - word_1AD1F6) + 40];
    byte_1AD207 = 1;
  }
  else
  {
    v17 = *((_WORD *)&v22[48] + 2 * ((int16_t)v16 - word_1AD1F4));
    byte_1AD207 = 2;
  }
  word_1AD1F8 = v17;
LABEL_31:
  return 0;   /* wave 178: asm 0x10969E -> loc_10964D `xor eax, eax` */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183D40: using guessed type int16_t word_183D40[17];
// 192C08: using guessed type int dword_192C08[];
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199CAE: using guessed type char language_199CAE;
// 1ACFE0: using guessed type int dword_1ACFE0;
// 1ACFE4: using guessed type int dword_1ACFE4;
// 1AD1F4: using guessed type int16_t word_1AD1F4;
// 1AD1F6: using guessed type int16_t word_1AD1F6;
// 1AD1F8: using guessed type int16_t word_1AD1F8;
// 1AD207: using guessed type char byte_1AD207;


//----- (001096D9) --------------------------------------------------------
void DrawReferenceCategoriesHover_1096D9()
{
  int16_t v0; // ax
  int16_t v1; // ax
  int v2; // ebx
  int16_t v3; // dx
  int16_t v4; // ax
  int16_t v5; // ax

  v0 = (uint16_t)GetHoverField_114177();
  if ( v0 < word_1AD1F4 )
  {
    if ( v0 < word_1AD1F6 )
      goto LABEL_6;
    v5 = v0 - word_1AD1F6;
    v2 = 48 * v5 + dword_1ACFE0;
    v3 = 20 * v5 + 100;
    v4 = 221;
  }
  else
  {
    v1 = v0 - word_1AD1F4;
    v2 = 48 * v1 + dword_1ACFE4;
    v3 = 20 * v1 + 100;
    v4 = 421;
  }
  Print_1212B3(v4, v3, v2);
LABEL_6:
  sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);   /* wave 184: 10975D jmp 108608 */
}
// 1ACFE0: using guessed type int dword_1ACFE0;
// 1ACFE4: using guessed type int dword_1ACFE4;
// 1AD1F4: using guessed type int16_t word_1AD1F4;
// 1AD1F6: using guessed type int16_t word_1AD1F6;


//----- (00109762) --------------------------------------------------------
/* wave 178: returns the clicked id (tail loc_108021 `mov eax, edx`). */
int16_t ReferenceHowToPage_109762(int a1)
{
  int16_t *v1; // edx
  char *v2; // esi
  char *v3; // edi
  _WORD *v4; // ecx
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // [esp+0h] [ebp-6Ch] BYREF
  int16_t v9[40]; // [esp+4h] [ebp-68h] BYREF
  char v10[20]; // [esp+54h] [ebp-18h] BYREF
  char *v11; // [esp+68h] [ebp-4h]

  v8 = a1;
  v1 = word_183D40;
  GetHelpLbxName_A6547(v10);
  /* vlna 123: totez - `word_183D40` ma 34 B, tedy dva zaznamy po 17 B. */
  while ( (char *)v1 < (char *)word_183D40 + sizeof(word_183D40) )
  {
    sub_109E01(v1);
    v1 = (int16_t *)((char *)v1 + 17);
  }
  v2 = (char *)LbxReloadNextRecords_126C37((int)v10, 0, mainPool_192ED4, word_1AD1F8, 1u, 1403);
  v11 = v2;
  LoadLbxMessage_249F9(aBilltextLbx, 13, (char *)v9, 80);
  v3 = (char *)v9 - 1;   /* vlna 124: cil je sousedni buffer v9, ne &v8 */
  do
    ++v3;
  while ( *v3 );
  strcpy(v3, v2);
  PrintCentered_1210FD(414, 67, (int)v9);
  if ( language_199CAE == 1 || language_199CAE == 2 )
    SetFontStyle_120BB5(3, (int)&unk_183B1E);
  PrintWrappedTextAltEx_103BC4(0xE0u, 0x63u, 381, (int)(v11 + 103), 3);
  CopyOffToBack_124DEC();
  v4 = ((_WORD *)(uintptr_t)*(uint32_t *)(v8 + 84));
  AddButtonField_1151B0(386, 427, (int)&unk_17A28B, v4, &unk_17A28B, 40);
  v5 = 2;
  AssignAutoFunction_1191CA((int)nullsub_18, 2);
  byte_1AD207 = 0;
  sub_109DB5((int)&unk_17A28B, v9);
  while ( 1 )
  {
    v7 = GetInput_1171AB(0, v5, (int)&unk_17A28B, (int)v4);
    v5 = v7;
    if ( (_WORD)v7 || word_19994C )
      break;
    v6 = TogglePagesWithAudio_1077D(v7, v7, (int)&unk_17A28B, v9);
  }
  return (int16_t)v7;   /* wave 178: loc_108021 `mov eax, edx` */
}
// 108F97: using guessed type int nullsub_18();
// 183D40: using guessed type int16_t word_183D40[17];
// 183D62: using guessed type int16_t word_183D62[8];
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199CAE: using guessed type char language_199CAE;
// 1AD1F8: using guessed type int16_t word_1AD1F8;
// 1AD207: using guessed type char byte_1AD207;


//----- (0010988E) --------------------------------------------------------
/* PORT (vlna 123): `enter 2680h, 0` + `push eax` - var_2684 (= v25) je
   SPILLNUTY registrovy argument (`variable 'v25' is possibly undefined`). */
/* wave 178: returns the clicked id (loc_108E55) or 0 (0x109CBE). */
int16_t ReferenceCategoryPage_10988E(int a1)
{
  char *v0; // edi
  int v1; // eax
  int v2; // ebx
  char *v3; // eax
  int v4; // ecx
  int v5; // edx
  char *v6; // ebx
  char *v7; // ebx
  int v8; // edx
  int v9; // eax
  char *v10; // ecx
  int v11; // eax
  int16_t *v12; // edi
  _WORD *v13; // ecx
  int16_t *v14; // edx
  char *v15; // ebx
  int v16; // ebx
  int16_t v17; // ax
  int16_t v18; // ax
  int v19; // edx
  unsigned int v20; // eax
  int v21; // eax
  _DWORD *v22; // esi
  int v23; // eax
  int v24; // eax
  int v25; // [esp+0h] [ebp-2602h]
  _BYTE v26[9719]; // [esp+4h] [ebp-25FEh] BYREF
  char v27; // [esp+25FBh] [ebp-7h] BYREF
  char v28[80]; // [esp+25FCh] [ebp-6h] BYREF
  char v29[20]; // [esp+264Ch] [ebp+4Ah] BYREF
  char *v30; // [esp+2660h] [ebp+5Eh]
  int v31; // [esp+2664h] [ebp+62h]
  _DWORD *v32; // [esp+2668h] [ebp+66h]
  char *v33; // [esp+266Ch] [ebp+6Ah]
  int16_t v34; // [esp+2670h] [ebp+6Eh]
  uint16_t v35; // [esp+2674h] [ebp+72h]
  int i; // [esp+2678h] [ebp+76h]
  int j; // [esp+267Ch] [ebp+7Ah]
  char *v38; // [esp+2680h] [ebp+7Eh]

  v25 = a1;
  sub_109E01(word_183D62);
  LoadLbxMessage_249F9(aBilltextLbx, 12, v28, 80);
  /* PORT (vlna 123): skladani retezce pres sousedni lokalku - `v27` je jen
     osamocena `char` a skutecny buffer zacina o bajt dal (`v28`, ebp-6).
     asm: `lea edi, [ebp-6] / dec edi / inc edi / cmp byte [edi],0`. */
  v0 = v28 - 1;
  do
    ++v0;
  while ( *v0 );
  strcpy(v0, (char *)dword_192C08[word_1AD1F8]);
  PrintCentered_1210FD(416, 67, (int)v28);
  dword_183EFD = (int)v26;
  v1 = GetPictureBufferSize_12DAA4(190, 314);
  v2 = mainPool_192ED4;
  dword_1AD1F0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v1);
  v32 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1404);
  GetHelpLbxName_A6547(v29);
  v34 = sub_127233((int)v29, word_1AD1F8, v2, 80);
  v35 = 0;
  byte_183EFC = v34;
  do
  {
    v3 = (char *)LbxReloadRecords_126BDD((int)v29, word_1AD1F8, (int)v32, (int16_t)v35, 1u, 84);
    v4 = v35;
    v5 = 158 * v35;
    v6 = v3;
    strcpy(&v26[v5 + 7], v3);
    v7 = (char *)*((_DWORD *)v6 + 20);
    v26[v5 + 72] = 0;
    LOBYTE(v3) = v35;
    v26[v5 + 73] = 1;
    ++v35;
    v26[v5 + 71] = (_BYTE)v3;
    v8 = v35;
    v9 = v34;
    *(_DWORD *)&v26[4 * v4 + 9480] = v7;
  }
  while ( v8 < v9 );
  for ( i = 0; (int16_t)i < (int)v35; ++i )
  {
    for ( j = 0; ; ++j )
    {
      v31 = (int16_t)j;
      if ( v35 - 1 <= (int16_t)j )
        break;
      v7 = &v26[158 * (int16_t)j + 165];
      v10 = &v26[158 * v31 + 7];
      if ( strcmp(v10, v7) > 0 )
      {
        strcpy(v28, v10);
        strcpy(v10, v7);
        strcpy(v7, v28);
        v11 = v31;
        v7 = *(char **)&v26[4 * v31 + 9480];
        *(_DWORD *)&v26[4 * v31 + 9480] = *(_DWORD *)&v26[4 * v31 + 9484];
        *(_DWORD *)&v26[4 * v11 + 9484] = v7;
      }
    }
  }
  sub_10A0A7((int)&unk_183EE7, (int16_t)i, (int)v7);
  v33 = AddButtonField_1151B0(386, 427, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(v25 + 84), &unk_17A28B, 40);
  v12 = (int16_t *)AddButtonField_1151B0(398, 96, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(v25 + 56), asc_17A289, 40);
  v13 = (_WORD *)(intptr_t)*(uint32_t *)(v25 + 60);
  v38 = AddButtonField_1151B0(398, 396, (int)&unk_17A28B, v13, asc_17A289, 40);
  AssignAutoFunction_1191CA((int)DrawReferenceCategoryHover_109D25, 2);
  byte_1AD207 = 0;
  v30 = byte_183D95;
  while ( 1 )
  {
    v14 = (int16_t *)unk_183D73;
    v15 = v30;
    /* vlna 123: hranice byla adresa `byte_183D95`; tabulka ma 34 B = dva zaznamy. */
    while ( (char *)v14 < unk_183D73 + sizeof(unk_183D73) )
    {
      sub_109E01(v14);
      v14 = (int16_t *)((char *)v14 + 17);
    }
    FlicDraw_12A478(398, 96, *(_DWORD *)(v25 + 48));
    FlicDraw_12A478(398, 396, *(_DWORD *)(v25 + 52));
    v16 = (int16_t)v38;
    sub_10A4A7((int)&unk_183EE7);
    CopyOffToBack_124DEC();
    RestoreFieldCount_119400(v16);
    word_1AD1FC = GetFieldCount_113E65();
    word_1AD200 = sub_10A188((int)&unk_183EE7);   /* wave 183: mov word_1A5200, ax */
    sub_10A689((int)&unk_183EE7, (int16_t)v12, v16);
    v18 = (uint16_t)GetHoverField_114177();
    word_1AD202 = v18;
    if ( v18 < word_1AD1FC || v18 > word_1AD200 )
      word_1AD202 = word_1AD1FC;
    v19 = word_1AD202;
    sub_10A5E3((int)&unk_183EE7, word_1AD202);
    v20 = sub_10A659((int)&unk_183EE7);
    byte_1AD206 = 1;
    dword_1AD1E4 = v20;
    sub_109DB5(v16, v12);
    while ( 1 )
    {
      MarkTime_12C2A0();
      if ( byte_1AD206 )
      {
        CreateBlankPicture_12D8F5(190, 314, dword_1AD1F0);
        v22 = LbxReloadRecords_126BDD(
                (int)v29,
                0,
                (int)v32,
                (int16_t)*(_DWORD *)&v26[4 * *(uint8_t *)(dword_1AD1E4 + 71) + 9480],
                1u,
                1403);
        SetFontStyle_120BB5(4, (int)&unk_183B1E);
        sub_1032D8(0, 24, 186, (int)(intptr_t)v22, dword_1AD1F0);   /* wave 184: 109C7D eax = 0, edx = 18h, ebx = 0BAh, ecx = esi */
        v16 = 186;
        SetFontStyle_120BB5(3, (int)&unk_183B1E);
        v13 = (_WORD *)((char *)v22 + 103);
        v19 = 64;
        v21 = sub_103BE2(0, 0x40u, 186, (int)v22 + 103, 3, dword_1AD1F0);
      }
      v23 = GetInput_1171AB(v21, v19, v16, (int)v13);
      v19 = v23;
      if ( word_19994C )
        return 0;   /* wave 178: asm 0x109CBE `xor eax, eax` */
      if ( (_WORD)v23 == (_WORD)v38 && ScrollListNext_10A527((int)&unk_183EE7)
        || (_WORD)v19 == (_WORD)v12 && ScrollListPrev_10A540((int)&unk_183EE7) )
      {
        break;
      }
      if ( (_WORD)v19 )
      {
        if ( (int16_t)v19 <= (int16_t)v33 )
          return (int16_t)v19;   /* wave 178: asm 0x109D20 -> loc_108E55 */
      }
      else
      {
        DrawReferenceCategoryHover_109D25();
        TogglePagesWithAudio_1077D(0, v19, v16, v12);
        ReleaseTime_12C2C6(2);
      }
    }
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 183D62: using guessed type int16_t word_183D62[8];
// 183EFC: using guessed type char byte_183EFC;
// 183EFD: using guessed type int dword_183EFD;
// 192C08: using guessed type int dword_192C08[];
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1F8: using guessed type int16_t word_1AD1F8;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;
// 1AD207: using guessed type char byte_1AD207;


//----- (00109D25) --------------------------------------------------------
void DrawReferenceCategoryHover_109D25()
{
  int16_t v0; // bx
  unsigned int v1; // eax

  v0 = (uint16_t)GetHoverField_114177();
  if ( GetMouseButtons_124075() || byte_1AD206 || v0 < word_1AD1FC || v0 > word_1AD200 || v0 == word_1AD202 )
  {
    byte_1AD206 = 0;
    FlicDraw_12A478(422, 96, dword_1AD1F0);
  }
  else
  {
    sub_10A5E3((int)&unk_183EE7, v0);
    v1 = sub_10A659((int)&unk_183EE7);
    byte_1AD206 = 1;
    dword_1AD1E4 = v1;
    word_1AD202 = v0;
  }
  sub_10A21D((int)&unk_183EE7, dword_1AD1E4);   /* wave 184: 109DB0 jmp 1085EA */
  sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);
}
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;


//----- (00109DB5) --------------------------------------------------------
void sub_109DB5(int a1, int16_t *a2)
{
  int v2; // eax

  if ( GetFadeStart_C5BB0() )
  {
    v2 = ClearPaletteChanged_131922(0, 255);
    TogglePagesWithAudio_1077D(v2, 255, a1, a2);
    ResetPaletteDarkness_102CDF();
    FadeIn_C5C44();
  }
  else
  {
    sub_13EE7E(0, 0, 639, 479, 3);
  }
}


//----- (00109E01) --------------------------------------------------------
int sub_109E01(int16_t *a1)
{
  sub_129130(
    (int16_t)(*a1 + 2),
    a1[1],
    (int16_t)(a1[2] - 2),
    (int16_t)(a1[1] + 2),
    *((uint8_t *)a1 + 8),
    *((uint8_t *)a1 + 9),
    *((uint8_t *)a1 + 10));
  sub_129130(
    (int16_t)(*a1 + 2),
    a1[1],
    (int16_t)(*a1 + 2),
    (int16_t)(a1[1] + 2),
    *((uint8_t *)a1 + 11),
    *((uint8_t *)a1 + 12),
    *((uint8_t *)a1 + 13));
  sub_129130(
    (int16_t)(a1[2] - 2),
    a1[1],
    (int16_t)(a1[2] - 2),
    (int16_t)(a1[1] + 2),
    *((uint8_t *)a1 + 14),
    *((uint8_t *)a1 + 15),
    *((uint8_t *)a1 + 16));
  sub_129130(
    *a1,
    (int16_t)(a1[1] + 3),
    a1[2],
    (int16_t)(a1[3] - 3),
    *((uint8_t *)a1 + 8),
    *((uint8_t *)a1 + 9),
    *((uint8_t *)a1 + 10));
  sub_129130(
    *a1,
    (int16_t)(a1[1] + 3),
    *a1,
    (int16_t)(a1[3] - 3),
    *((uint8_t *)a1 + 11),
    *((uint8_t *)a1 + 12),
    *((uint8_t *)a1 + 13));
  sub_129130(
    a1[2],
    (int16_t)(a1[1] + 3),
    a1[2],
    (int16_t)(a1[3] - 3),
    *((uint8_t *)a1 + 14),
    *((uint8_t *)a1 + 15),
    *((uint8_t *)a1 + 16));
  sub_129130(
    (int16_t)(*a1 + 2),
    (int16_t)(a1[3] - 2),
    (int16_t)(a1[2] - 2),
    a1[3],
    *((uint8_t *)a1 + 8),
    *((uint8_t *)a1 + 9),
    *((uint8_t *)a1 + 10));
  sub_129130(
    (int16_t)(*a1 + 2),
    (int16_t)(a1[3] - 2),
    (int16_t)(*a1 + 2),
    a1[3],
    *((uint8_t *)a1 + 11),
    *((uint8_t *)a1 + 12),
    *((uint8_t *)a1 + 13));
  return sub_129130(
           (int16_t)(a1[2] - 2),
           (int16_t)(a1[3] - 2),
           (int16_t)(a1[2] - 2),
           a1[3],
           *((uint8_t *)a1 + 14),
           *((uint8_t *)a1 + 15),
           *((uint8_t *)a1 + 16));
}


//----- (00109F9E) --------------------------------------------------------
void sub_109F9E(int16_t *a1, unsigned int a2)
{
  int16_t *v2; // ebx
  unsigned int v3; // edx

  v2 = a1;
  v3 = (unsigned int)a1 + 17 * a2;
  while ( (unsigned int)v2 < v3 )
  {
    sub_109E01(v2);
    v2 = (int16_t *)((char *)v2 + 17);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x109F9C je epilog funkce */
}


//----- (00109FBA) --------------------------------------------------------
int sub_109FBA(int a1)
{
  int result; // eax
  char *v3; // ecx
  int v4; // ebx

  MarkPaletteChanged_1318D4(192, 255);
  FlicUnpackIfNeeded_12B79D(*(_DWORD *)(a1 + 4));
  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    v3 = (char *)&unk_183BE7 + 8 * *(uint8_t *)((uint8_t*)players_197F98 + 3753 * (int16_t)result + 38);
    v4 = (int16_t)result;
    dword_1ACFC0[v4] = (int)v3;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1ACFC0: using guessed type int dword_1ACFC0[];


//----- (0010A036) --------------------------------------------------------
int sub_10A036( int a1)
{
  int v1; // ebx
  char v2; // dl
  int result; // eax

  v1 = 3753 * currentPlayer_19999C;
  v2 = a1 & 7;
  result = (uint8_t*)players_197F98;
  *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 3679) &= 0x8Fu;
  *(_BYTE *)(v1 + result + 3679) |= 16 * v2;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010A064) --------------------------------------------------------
int16_t *sub_10A064(int16_t *result, int a2, unsigned int a3, unsigned int a4)
{
  int v5; // edx

  v5 = result[1] * *result;
  if ( v5 > 0 )
  {
    result = (int16_t *)((char *)result + *(_DWORD *)&result[2 * result[2] + 6]);
    do
    {
      if ( a3 <= *(_BYTE *)result && *(_BYTE *)result <= a4 )
        *(_BYTE *)result = *(_BYTE *)(*(uint8_t *)result - a3 + a2);
      --v5;
      result = (int16_t *)((char *)result + 1);
    }
    while ( v5 > 0 );
  }
  return result;
}


//----- (0010A0A7) --------------------------------------------------------
int sub_10A0A7(int a1, int a2, int a3)
{
  int v3; // ecx
  unsigned int v4; // edx
  int16_t v5; // cx
  int16_t v6; // si
  int v7; // edi
  int v8; // esi
  int16_t v9; // cx
  int v10; // ecx
  int v11; // ecx
  int result; // eax
  unsigned int v13; // [esp+0h] [ebp-Ch]
  uint16_t v14; // [esp+4h] [ebp-8h]
  uint16_t v15; // [esp+8h] [ebp-4h]

  v14 = *(_WORD *)(a1 + 6);
  v3 = 158 * *(uint8_t *)(a1 + 21);
  *(_BYTE *)(a1 + 30) = 1;
  v4 = *(_DWORD *)(a1 + 22);
  *(_BYTE *)(a1 + 31) = 1;
  *(_DWORD *)(a1 + 26) = v4;
  LOWORD(a3) = *(_WORD *)(a1 + 2);
  v13 = v4 + v3;
  do
  {
    *(_WORD *)v4 = *(_WORD *)a1;
    *(_WORD *)(v4 + 74) = *(uint8_t *)(a1 + 38) + *(_WORD *)a1;
    v5 = *(uint8_t *)(a1 + 38);
    v6 = *(_WORD *)(a1 + 4) + *(_WORD *)a1;
    *(_BYTE *)(v4 + 5) = 0;
    *(_WORD *)(v4 + 2) = a3;
    v15 = 0;
    *(_WORD *)(v4 + 76) = v6 - v5;
    while ( 1 )
    {
      v7 = *(uint8_t *)(v4 + 73);
      v8 = 2 * v15;
      if ( v15 >= v7 )
        break;
      v9 = *(_WORD *)(*(_DWORD *)(a1 + 8) + 2 * v15++);
      *(_WORD *)(v4 + v8 + 78) = v9;
    }
    v10 = *(_DWORD *)(a1 + 8);
    LOWORD(v7) = *(uint8_t *)(a1 + 20);
    LOWORD(v10) = *(_WORD *)(v10 + 2 * v15);
    a3 += v7 + v10;
    if ( (uint16_t)a3 <= v14 )
    {
      *(_BYTE *)(v4 + 4) = 0;
    }
    else
    {
      *(_BYTE *)(v4 + 4) = 1;
      v11 = *(_DWORD *)(a1 + 8);
      LOWORD(a3) = *(_WORD *)(a1 + 2);
      ++*(_BYTE *)(a1 + 30);
      LOWORD(a3) = *(_WORD *)(v11 + 2 * v15) + a3;
      LOWORD(v11) = *(uint8_t *)(a1 + 20);
      a3 += v11;
      *(_WORD *)(v4 + 2) = *(_WORD *)(a1 + 2);
    }
    v4 += 158;
  }
  while ( v4 < v13 );
  result = *(_DWORD *)(a1 + 22);
  *(_BYTE *)(result + 4) = 1;
  return result;
}


//----- (0010A188) --------------------------------------------------------
int sub_10A188(int a1)
{
  unsigned int v2; // esi
  char v3; // al
  unsigned int v4; // [esp+0h] [ebp-10h]
  int v5; // [esp+8h] [ebp-8h]
  uint16_t i; // [esp+Ch] [ebp-4h]

  v2 = *(_DWORD *)(a1 + 26);
  v4 = 158 * *(uint8_t *)(a1 + 21) + *(_DWORD *)(a1 + 22);
  do
  {
    if ( v2 >= v4 )
      break;
    for ( i = 0; ; ++i )
    {
      v5 = i;
      if ( *(uint8_t *)(v2 + 73) <= (int)i )
        break;
      v3 = AddHiddenField_11438B(
             *(_WORD *)v2,
             *(_WORD *)(*(_DWORD *)(a1 + 12) + 2 * i) + *(_WORD *)(v2 + 2),
             *(_WORD *)(v2 + 76),
             *(_WORD *)(*(_DWORD *)(a1 + 16) + 2 * i) + *(_WORD *)(v2 + 2),
             byte_17A300,
             0);
      *(_BYTE *)(v5 + v2 + 110) = v3;
    }
    v2 += 158;
  }
  while ( !*(_BYTE *)(v2 + 4) );
  return GetFieldCount_113E65() - 1;   /* wave 183: 10A212 call GetFieldCount_113E65 / dec eax = last item id */
}
// 17A300: using guessed type _BYTE byte_17A300[4];


//----- (0010A21D) --------------------------------------------------------
void sub_10A21D(int a1, int a2)
{
  int16_t v4; // dx
  int v5; // edi
  int v6; // [esp+4h] [ebp-14h]
  int16_t v7; // [esp+Ch] [ebp-Ch]
  int16_t v8; // [esp+10h] [ebp-8h]
  int16_t v9; // [esp+14h] [ebp-4h]

  if ( a2 )
  {
    if ( a2 != -7 )
    {
      SetFontStyle_120BB5(*(uint8_t *)(a1 + 32), *(_DWORD *)(a1 + 40));
      PrintShrinkToFit_102F10(*(_WORD *)a2, *(_WORD *)(a2 + 2), a2 + 7, *(_WORD *)(a1 + 4));
      if ( *(_DWORD *)(a1 + 34) )
      {
        SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), *(_DWORD *)(a1 + 40));
        VCALL(a1 + 34, void (*)(_DWORD, _DWORD, _DWORD))(
          *(uint16_t *)(a2 + 74),
          (uint16_t)(*(_WORD *)(a2 + 2 * *(uint8_t *)(a2 + 6) + 78) + *(_WORD *)(a2 + 2)),
          *(uint8_t *)(*(uint8_t *)(a2 + 6) + a2 + 126));
        if ( *(_BYTE *)(a1 + 39) )
        {
          v7 = *(_WORD *)(a2 + 74) - 2;
          v4 = *(_WORD *)(a2 + 2 * *(uint8_t *)(a2 + 6) + 78) + *(_WORD *)(a2 + 2);
          v9 = *(_WORD *)(a2 + 74) - 5;
          v8 = *(uint8_t *)(a1 + 39);
          v6 = (int16_t)(*(_WORD *)a2 + 2);
          v5 = (int16_t)(v4 + 6);
          DrawLine_134D2D(v6, (int16_t)(*(_WORD *)(a2 + 78) + *(_WORD *)(a2 + 2) - 3), v6, v5, v8);
          DrawLine_134D2D(v6, v5, v7, v5, v8);
          DrawLine_134D2D(v9, (int16_t)(v4 + 3), v7, v5, v8);
          DrawLine_134D2D(v9, (int16_t)(v4 + 9), v7, v5, v8);
        }
      }
    }
  }
}


//----- (0010A345) --------------------------------------------------------
void sub_10A345(int a1, int a2)
{
  if ( a2 && a2 != -7 )
  {
    SetFontStyle_120BB5(*(uint8_t *)(a1 + 32), *(_DWORD *)(a1 + 40));
    PrintShrinkToFit_102F10(*(_WORD *)a2, *(_WORD *)(a2 + 2), a2 + 7, *(_WORD *)(a1 + 4));
    if ( *(_DWORD *)(a1 + 34) )
    {
      SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), *(_DWORD *)(a1 + 40));
      VCALL(a1 + 34, void (*)(_DWORD, _DWORD, _DWORD))(
        *(uint16_t *)(a2 + 74),
        (uint16_t)(*(_WORD *)(a2 + 2 * *(uint8_t *)(a2 + 6) + 78) + *(_WORD *)(a2 + 2)),
        *(uint8_t *)(a2 + *(uint8_t *)(a2 + 6) + 126));
    }
  }
}


//----- (0010A3AD) --------------------------------------------------------
void sub_10A3AD(int a1, int a2)
{
  uint16_t i; // cx
  int v5; // edx
  int v6; // [esp+4h] [ebp-4h]

  if ( a2 )
  {
    if ( a2 != -7 )
    {
      v6 = *(_DWORD *)(a1 + 4 * *(uint8_t *)(a2 + 72) + 44);
      SetFontStyle_120BB5(*(uint8_t *)(a1 + 32), v6);
      PrintShrinkToFit_102F10(*(_WORD *)a2, *(_WORD *)(a2 + 2), a2 + 7, *(_WORD *)(a1 + 4));
      if ( *(_DWORD *)(a1 + 34) )
      {
        SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), v6);
        for ( i = 0; i < (int)*(uint8_t *)(a2 + 73); ++i )
        {
          v5 = *(_DWORD *)(a1 + 4 * *(uint8_t *)(i + a2 + 142) + 44);
          if ( v5 != v6 )
          {
            v6 = *(_DWORD *)(a1 + 4 * *(uint8_t *)(i + a2 + 142) + 44);
            SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), v5);
          }
          SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), v6);
          if ( byte_183F42 == 1
            && *(_BYTE *)(*(uint8_t *)(i + a2 + 126) + 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 279) != 3 )
          {
            SetFontStyle_120BB5(*(uint8_t *)(a1 + 33), *(_DWORD *)(a1 + 60));
          }
          if ( *(_DWORD *)(a1 + 34) )
            VCALL(a1 + 34, void (*)(_DWORD, _DWORD, _DWORD))(
              *(uint16_t *)(a2 + 74),
              (uint16_t)(*(_WORD *)(a2 + 2 * i + 78) + *(_WORD *)(a2 + 2)),
              *(uint8_t *)(a2 + i + 126));
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10A33F je epilog funkce */
}
// 183F42: using guessed type char byte_183F42;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010A4A7) --------------------------------------------------------
void sub_10A4A7(int a1)
{
  int v2; // ecx
  int v3; // esi
  int v4; // edx

  sub_10A4E2(a1);
  v2 = *(_DWORD *)(a1 + 26);
  v3 = 158 * *(uint8_t *)(a1 + 21) + *(_DWORD *)(a1 + 22);
  do
  {
    if ( v2 == v3 )
      break;
    v4 = v2;
    v2 += 158;
    sub_10A3AD(a1, v4);
  }
  while ( !*(_BYTE *)(v2 + 4) );
}


//----- (0010A4E2) --------------------------------------------------------
int sub_10A4E2(int result)
{
  char v1; // bl
  unsigned int v2; // edx
  unsigned int v3; // ecx

  v1 = *(_BYTE *)(result + 31);
  *(_BYTE *)(result + 31) = 1;
  if ( !v1 )
    v1 = 1;
  v2 = *(_DWORD *)(result + 22);
  v3 = v2 + 158 * *(uint8_t *)(result + 21);
  while ( v2 < v3 )
  {
    if ( (uint8_t)v1 <= 1u )
      goto LABEL_9;
    v2 += 158;
    if ( *(_BYTE *)(v2 + 4) )
    {
      --v1;
      ++*(_BYTE *)(result + 31);
    }
  }
  v2 = *(_DWORD *)(result + 22);
LABEL_9:
  *(_DWORD *)(result + 26) = v2;
  return result;
}


//----- (0010A527) --------------------------------------------------------
char ScrollListNext_10A527(int a1)
{
  if ( *(_BYTE *)(a1 + 31) >= *(_BYTE *)(a1 + 30) )
    return 0;
  ++*(_BYTE *)(a1 + 31);
  sub_10A4E2(a1);
  return 1;
}


//----- (0010A540) --------------------------------------------------------
char ScrollListPrev_10A540(int a1)
{
  if ( *(_BYTE *)(a1 + 31) <= 1u )
    return 0;
  --*(_BYTE *)(a1 + 31);
  sub_10A4E2(a1);
  return 1;
}


//----- (0010A554) --------------------------------------------------------
void sub_10A554(int a1, int a2)
{
  int v3; // edx
  uint16_t v4; // bx
  char v5; // cl
  int v6; // [esp+4h] [ebp-4h]

  v3 = *(_DWORD *)(a1 + 22);
  v4 = 0;
  v5 = 0;
  while ( 1 )
  {
    if ( v4 >= (int)*(uint8_t *)(a1 + 21) )
      goto LABEL_8;
    if ( *(_BYTE *)(v3 + 4) )
    {
      v6 = v3;
      ++v5;
    }
    if ( v3 == a2 )
      break;
    v3 += 158;
    ++v4;
  }
  *(_BYTE *)(a1 + 31) = v5;
  *(_DWORD *)(a1 + 26) = v6;
LABEL_8:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10A33F je epilog funkce */
}
// 10A589: v6 (stack slot) is unset on one path - the original reads the same uninitialized slot there


//----- (0010A5A3) --------------------------------------------------------
int sub_10A5A3(int a1, int a2)
{
  int v3; // ebx
  uint16_t v4; // dx
  int v5; // edi

  v3 = *(_DWORD *)(a1 + 22);
  v4 = 0;
  while ( 1 )
  {
    v5 = *(_DWORD *)(a1 + 22);
    if ( a2 == *(_BYTE *)(v5 + 158 * v4 + 71) )
      break;
    if ( *(uint8_t *)(a1 + 21) <= (int)++v4 )
      goto LABEL_5;
  }
  v3 = v5 + 158 * v4;
LABEL_5:
  *(_BYTE *)(v3 + 5) = 1;
  sub_10A554(a1, v3);
  return v3;
}


//----- (0010A5E3) --------------------------------------------------------
void sub_10A5E3(int a1, int a2)
{
  int v3; // edx
  _BYTE *v4; // eax
  uint16_t i; // bx
  int v6; // [esp+4h] [ebp-8h]
  char v7; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v7 = 1;
  v6 = 158 * *(uint8_t *)(a1 + 21);
  v3 = *(_DWORD *)(a1 + 22);
  v4 = (_BYTE *)(intptr_t)*(uint32_t *)(a1 + 26);
  do
  {
    if ( (unsigned int)v4 >= v3 + v6 )
      break;
    v4[5] = 0;
    if ( v7 )
    {
      for ( i = 0; i < (int)(uint8_t)v4[73]; ++i )
      {
        if ( (char)v4[i + 110] == a2 )
        {
          v7 = 0;
          v4[5] = 1;
          v4[6] = i;
        }
      }
    }
    v4 += 158;
  }
  while ( !v4[4] );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10A33F je epilog funkce */
}


//----- (0010A659) --------------------------------------------------------
unsigned int sub_10A659(int a1)
{
  int v1; // ebx
  int v2; // edx
  unsigned int result; // eax
  unsigned int v4; // ebx

  v1 = 158 * *(uint8_t *)(a1 + 21);
  v2 = *(_DWORD *)(a1 + 22);
  result = *(_DWORD *)(a1 + 26);
  v4 = v2 + v1;
  do
  {
    if ( result >= v4 )
      break;
    if ( *(_BYTE *)(result + 5) )
      return result;
    result += 158;
  }
  while ( !*(_BYTE *)(result + 4) );
  return 0;
}


//----- (0010A689) --------------------------------------------------------
int16_t sub_10A689(int a1, int a2, int a3)
{
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( *(_BYTE *)(a1 + 31) < *(_BYTE *)(a1 + 30) )
    sub_1173DC(a3);
  else
    sub_117324(a3);
  if ( *(_BYTE *)(a1 + 31) > 1u )
    return sub_1173DC(a2);
  else
    return (uint16_t)sub_117324(a2);
}


//----- (0010A6C0) --------------------------------------------------------
int DrawRaceRelations_10A6C0( int a1, int a2, char *a3)
{
  int v3; // edx
  int v4; // eax
  int v5; // ebx
  int v6; // edx
  int v7; // esi
  _WORD *v8; // ecx
  int v9; // ebx
  _DWORD *v10; // edx
  int v11; // eax
  int v12 = 0; // eax
  char *v13; // ebx
  int v14; // edx
  int v15; // eax
  uint16_t v16; // si
  char *v17; // esi
  char *v18; // edi
  char *v19; // edi
  char *v20; // esi
  char *v21; // edi
  char *v22; // edi
  char *v23; // edi
  char *v24; // edi
  int v25 = 0; // eax
  uint16_t v26; // ax
  int v27; // esi
  int v28; // eax
  int v29; // eax
  int v30; // edx
  _DWORD *v31; // eax
  int result; // eax
  char *v33; // [esp-4h] [ebp-2AEh]
  int16_t v34; // [esp+0h] [ebp-2AAh]
  _BYTE v35[256]; // [esp+4h] [ebp-2A6h] BYREF
  char v36[127]; // [esp+104h] [ebp-1A6h] BYREF
  char v37; // [esp+183h] [ebp-127h] BYREF
  char v38[127]; // [esp+184h] [ebp-126h] BYREF
  char v39; // [esp+203h] [ebp-A7h] BYREF
  char v40[128]; // [esp+204h] [ebp-A6h] BYREF
  int v41[10]; // [esp+284h] [ebp-26h] - the 10 RACERPRT pictures; v42 [esp+28Ch] is v41[2..9]
  char v43[40]; // [esp+2ACh] [ebp+2h] BYREF
  char v44[40]; // [esp+2D4h] [ebp+2Ah] BYREF
  _BYTE v45[32]; // [esp+2FCh] [ebp+52h] BYREF
  char v46[4]; // [esp+31Ch] [ebp+72h] BYREF
  _DWORD *v47; // [esp+320h] [ebp+76h]
  int v48; // [esp+324h] [ebp+7Ah]
  int v49; // [esp+328h] [ebp+7Eh]

  v34 = a1;   /* wave 181: v34 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 3753 * a1 + (uint8_t*)players_197F98;
  curPlayerPtr_192BD8 = v3;
  if ( *(_BYTE *)(v3 + 40) == 100 )
  {
    strcpy(v36, (char *)dword_197FA0[*(uint8_t *)(v3 + 39)]);
    a3 = v36;
  }
  else
  {
    sprintf(
      v36,
      "%s\r%s",
      (char *)dword_197FA0[*(uint8_t *)(v3 + 39)],
      (char *)dword_192210[*(uint8_t *)(v3 + 40)]);
  }
  sub_103C23(0, (int)v46);
  ClearFields_11C2F0();
  sub_103AB7();
  sub_1172FC();
  ServiceAudioTick_FE8BE(0, (int)v46, a2, (int16_t *)a3);
  v47 = LbxReload_126AFD((int)aRacesLbx_0, (int16_t)(*(uint8_t *)(curPlayerPtr_192BD8 + 37) + 32), mainPool_192ED4);
  v5 = mainPool_192ED4;
  v6 = (int16_t)(*(uint8_t *)((uint8_t*)players_197F98 + 3753 * v34 + 37) + 46);
  v7 = 0;
  v8 = LbxReloadNext_126B42((int)aRacesLbx_0, v6, mainPool_192ED4);
  ServiceAudioTick_FE8BE((int)v8, v6, v5, (int16_t *)a3);
  do
  {
    v9 = mainPool_192ED4;
    v10 = LbxReloadNext_126B42((int)aRacerprtLbx, (int16_t)v7, mainPool_192ED4);
    v11 = (uint16_t)v7++;
    v41[v11] = (int)v10;
    ServiceAudioTick_FE8BE(v11, (int)v10, v9, (int16_t *)a3);
  }
  while ( (uint16_t)v7 < 0xAu );
  LOWORD(v12) = sub_1026CF(v34, currentPlayer_19999C);
  v48 = v12;
  sub_10CE64((int)v45, (int)&unk_183F43, v12, v8, 0);
  v38[0] = 0;
  v40[0] = 0;
  v13 = 0;
  v14 = 0;
  v49 = 0;
  while ( 1 )
  {
    v15 = (uint16_t)v13;
    if ( (uint16_t)v13 >= numPlayers_199998 )
      break;
    if ( (uint16_t)v13 == v34 )
      goto LABEL_20;
    a3 = (char *)(3753 * (uint16_t)v13);
    v16 = *(char *)(curPlayerPtr_192BD8 + (uint16_t)v13 + 1575);
    if ( v16 == 2 )
    {
      v17 = (char*)((uint8_t*)players_197F98 + 21 + (intptr_t)a3);
      v18 = (char *)v38 - 1;   /* vlna 124: cil je sousedni buffer v38, ne &v37 */
      do
        ++v18;
      while ( *v18 );
      strcpy(v18, v17);
      v19 = v38;
      ++v14;
    }
    else
    {
      if ( v16 < 4u )
        goto LABEL_20;
      v20 = (char*)((uint8_t*)players_197F98 + 21 + (intptr_t)a3);
      v21 = (char *)v40 - 1;   /* vlna 124: cil je sousedni buffer v40, ne &v39 */
      do
        ++v21;
      while ( *v21 );
      strcpy(v21, v20);
      v19 = v40;
      ++v49;
    }
    v33 = v19;
    v22 = v19 - 1;
    do
      ++v22;
    while ( *v22 );
    strcpy(v22, asc_17A31B);
    a3 = v33;
LABEL_20:
    ++v13;
  }
  if ( !(_WORD)v14 )
  {
    v13 = v38;
    v14 = 29;
    LoadLbxMessage_249F9(aBilltextLbx_1, 29, v38, 40);
    v23 = (char *)v38 - 1;   /* vlna 124: cil je sousedni buffer v38, ne &v37 */
    do
      ++v23;
    while ( *v23 );
    strcpy(v23, asc_17A31B);
    a3 = v38;
  }
  if ( !(_WORD)v49 )
  {
    v13 = v40;
    v14 = 30;
    LoadLbxMessage_249F9(aBilltextLbx_1, 30, v40, 40);
    v24 = (char *)v40 - 1;   /* vlna 124: cil je sousedni buffer v40, ne &v39 */
    do
      ++v24;
    while ( *v24 );
    strcpy(v24, asc_17A31B);
    a3 = v40;
  }
  ServiceAudioTick_FE8BE(0, v14, (int)v13, (int16_t *)a3);
  LoadLbxMessage_249F9(aBilltextLbx_1, 31, v43, 40);
  LOBYTE(v25) = LoadLbxMessage_249F9(aBilltextLbx_1, 32, v44, 40);
  ServiceAudioTick_FE8BE(0, 32, (int)v44, (int16_t *)a3);
  sprintf(v35, "%s\n%s\n%s\n%s", v43, v38, v44, v40);
  v26 = (uint16_t)AddButtonField_1151B0(534, 433, (int)&unk_17A32C, (_WORD *)v41[1], asc_17A32A, 40);
  byte_199F00 = 1;
  word_1AD204 = v26;
  do
  {
    if ( word_19994C == 1 )
      RestoreFieldCount_119400(word_1AD204);
    word_19994C = 0;
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    sub_129130(212, 23, 620, 457, 178, 179, 179);
    FlicDraw_12A478(0, 0, v41[0]);
    if ( byte_199F00 )
      ResetPaletteDarkness_102CDF();
    v27 = 3753 * v34;
    FlicDraw_12A478(70, 28, (int)v47);
    v28 = DrawFrame_1297C3(70, 28, 76, 88, 1, (uint8_t)byte_1840B7[*(uint8_t *)(v27 + (uint8_t*)players_197F98 + 38)]);
    ServiceAudioTick_FE8BE(v28, 28, 76, (int16_t *)a3);
    DrawFrame_1297C3(71, 29, 74, 86, 1, (uint8_t)byte_1840BF[*(uint8_t *)(v27 + (uint8_t*)players_197F98 + 38)]);
    SetFontStyle_120BB5(3, (int)&unk_183F3A);
    /* vlna 122: asm 0x10AF0E - eax=2Ah, edx=87h, ebx=80h, ecx=1Ah */
    sub_1031C6(42, 135, 128, 26, curPlayerPtr_192BD8 + 1, 2);
    SetFontStyle_120BB5(4, (int)&unk_183F3A);
    /* vlna 122: asm 0x10AF2E - eax=18h, edx=0A7h, ebx=0A4h, ecx=2Ah */
    sub_1031C6(24, 167, 164, 42, (int)v36, 2);
    if ( (_WORD)v48 )
    {
      sub_10CFD7((int)v45);
      SetFontStyle_120BB5(2, (int)&unk_183F3A);
      if ( (uint16_t)v48 <= 1u )
      {
        LoadLbxMessage_249F9(aBilltextLbx_1, 75, v43, 40);
      }
      else
      {
        LoadLbxMessage_249F9(aBilltextLbx_1, 74, v43, 40);
        DecodeMsgNum_24E08(v43, (int16_t)v48, 40);
      }
    }
    else
    {
      SetFontStyle_120BB5(3, (int)&unk_183F3A);
      LoadLbxMessage_249F9(aBilltextLbx_1, 28, v43, 40);
    }
    PrintShrinkToFitAlign2_102FA8(24, 222, (int)v43, 164);   /* vlna 130: asm 0x10ABDE */
    ServiceAudioTick_FE8BE(0, 222, (int)v43, (int16_t *)a3);
    SetFontStyle_120BB5(4, (int)&unk_183F3A);
    /* vlna 121: asm 0x10ABF6 - eax=18h, edx=123h, ebx=0A4h, ecx=0AAh
       (ecx zustava z `mov ecx, 0AAh` pred SetFontStyle_120BB5) */
    sub_10323B(24, 291, 164, 170, (int)v35, 2);
    CopyOffToBack_124DEC();
    FadeIn_C5C44();
    byte_199F00 = 0;
    byte_183F42 = 1;
    Hook150_1E1F26(mainPool_192ED4);   /* 1.50 10AC36 */
    v30 = DrawTechReview_108073((int)&v41[2], word_1AD204 + 1, v34);
    v31 = Hook150_1E1F37(mainPool_192ED4);   /* 1.50 10AC5B */
    ServiceAudioTick_FE8BE((int)v31, v30, v34, (int16_t *)a3);
    byte_183F42 = 0;
  }
  while ( (_WORD)v30 != word_1AD204 );
  FadeOut_C5BB9();
  result = 3753 * currentPlayer_19999C;
  curPlayerPtr_192BD8 = result + (uint8_t*)players_197F98;
  return result;
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183F42: using guessed type char byte_183F42;
// 192210: using guessed type int dword_192210[];
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197FA0: using guessed type int dword_197FA0[];
// 19994C: using guessed type int16_t word_19994C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F00: using guessed type char byte_199F00;
// 1AD204: using guessed type int16_t word_1AD204;


//----- (0010ACBA) --------------------------------------------------------
void RacesScreen_10ACBA(int16_t *a1)
{
  int v1; // eax
  int v2 = 0; // eax
  int v3 = 0; // eax
  int v4 = 0; // eax
  int v5 = 0; // eax
  int v6 = 0; // eax
  int v7 = 0; // eax
  int v8 = 0; // eax
  int v9 = 0; // eax
  int v10 = 0; // eax
  int v11 = 0; // eax
  int v12 = 0; // eax
  int v13 = 0; // eax
  int v14 = 0; // eax
  int v15 = 0; // eax
  int v16 = 0; // eax
  int v17 = 0; // eax
  int v18 = 0; // eax
  int v19 = 0; // eax
  int v20 = 0; // eax
  int v21 = 0; // eax
  int v22 = 0; // eax
  int v23 = 0; // eax
  int v24 = 0; // eax
  int v25 = 0; // eax
  int v26 = 0; // eax
  int v27 = 0; // eax
  int v28; // ebx
  int v29; // edx
  int v30 = 0; // eax
  int v31; // eax
  int v32; // edx
  int v33; // ebx
  int v34; // ebx
  int v35; // eax
  int v36; // eax
  int v37 = 0; // eax
  int v38; // eax
  int v39; // eax
  int v40; // eax
  int v41; // eax
  _DWORD *v42; // eax
  int v43; // eax
  int16_t v44; // cx
  int v45; // ecx
  int v46; // eax
  int v47; // eax
  int v48; // eax
  int v49; // esi
  int v50; // eax
  int16_t v51; // dx
  int v52; // eax
  int v53; // edx
  char v54; // al
  unsigned int v55; // eax
  int v56; // eax
  int v57; // eax
  char v58; // al
  int v59; // eax
  unsigned int v60; // eax
  int v61; // eax
  int v62; // eax
  int v63; // eax
  char v64; // ah
  int v65; // eax
  int v66; // eax
  _DWORD *v67; // ecx
  int v68; // eax
  int v69; // ebx
  int16_t *v70; // edi
  int v71; // ebx
  int v72; // ebx
  int v73; // eax
  int16_t *v74; // edi
  int v75; // eax
  int16_t v76[294]; // [esp+0h] [ebp-2AEh] BYREF
  char v77[80]; // [esp+24Ch] [ebp-62h] BYREF
  _WORD v78[10]; // [esp+29Ch] [ebp-12h] BYREF
  int v79; // [esp+2B0h] [ebp+2h]
  _DWORD *v80; // [esp+2B4h] [ebp+6h]
  int (*v81)(); // [esp+2B8h] [ebp+Ah]
  _BYTE v82[32]; // [esp+2BCh] [ebp+Eh] BYREF
  int v83; // [esp+2DCh] [ebp+2Eh] BYREF
  int v84; // [esp+2E0h] [ebp+32h]
  int16_t *v85; // [esp+2E4h] [ebp+36h]
  int v86; // [esp+2E8h] [ebp+3Ah] BYREF
  int v87; // [esp+2ECh] [ebp+3Eh]
  int v88; // [esp+2F0h] [ebp+42h] BYREF
  int16_t v89; // [esp+2F4h] [ebp+46h] BYREF
  int v90; // [esp+2F8h] [ebp+4Ah]
  int v91; // [esp+2FCh] [ebp+4Eh] BYREF
  int16_t v92; // [esp+300h] [ebp+52h] BYREF
  int16_t v93; // [esp+304h] [ebp+56h] BYREF
  int16_t v94; // [esp+308h] [ebp+5Ah] BYREF
  int v95; // [esp+30Ch] [ebp+5Eh] BYREF
  int v96; // [esp+310h] [ebp+62h] BYREF
  unsigned int v97; // [esp+314h] [ebp+66h]
  int16_t v98; // [esp+318h] [ebp+6Ah] BYREF
  int v99; // [esp+31Ch] [ebp+6Eh]
  int v100; // [esp+320h] [ebp+72h]
  char v101; // [esp+324h] [ebp+76h]
  char v102; // [esp+328h] [ebp+7Ah]
  char v103; // [esp+32Ch] [ebp+7Eh]

  GetAutoFunction_107AF(&v83);
  SavePalette_131970();
  sub_1172D4();
  ServiceAudioTick_FE8BE(0, 33, (int)byte_1AD494, a1);
  LOBYTE(v2) = LoadLbxMessage_249F9(aBilltextLbx_0, 33, byte_1AD494, 15);
  ServiceAudioTick_FE8BE(0, 33, (int)byte_1AD494, a1);
  LOBYTE(v3) = LoadLbxMessage_249F9(aBilltextLbx_0, 34, byte_1AD4A3, 15);
  ServiceAudioTick_FE8BE(0, 34, (int)byte_1AD4A3, a1);
  LOBYTE(v4) = LoadLbxMessage_249F9(aBilltextLbx_0, 35, byte_1AD4B2, 15);
  ServiceAudioTick_FE8BE(0, 35, (int)byte_1AD4B2, a1);
  LOBYTE(v5) = LoadLbxMessage_249F9(aBilltextLbx_0, 36, byte_1AD4C1, 15);
  ServiceAudioTick_FE8BE(0, 36, (int)byte_1AD4C1, a1);
  v100 = -1;
  LOBYTE(v6) = LoadLbxMessage_249F9(aBilltextLbx_0, 37, byte_1AD4D0, 15);
  ServiceAudioTick_FE8BE(0, 37, (int)byte_1AD4D0, a1);
  v90 = -1;
  LOBYTE(v7) = LoadLbxMessage_249F9(aBilltextLbx_0, 38, byte_1AD4DF, 15);
  ServiceAudioTick_FE8BE(0, 38, (int)byte_1AD4DF, a1);
  LOBYTE(v8) = LoadLbxMessage_249F9(aBilltextLbx_0, 39, byte_1AD4EE, 15);
  ServiceAudioTick_FE8BE(0, 39, (int)byte_1AD4EE, a1);
  LOBYTE(v9) = LoadLbxMessage_249F9(aBilltextLbx_0, 40, byte_1AD4FD, 15);
  ServiceAudioTick_FE8BE(0, 40, (int)byte_1AD4FD, a1);
  LOBYTE(v10) = LoadLbxMessage_249F9(aBilltextLbx_0, 41, byte_1AD50C, 15);
  ServiceAudioTick_FE8BE(0, 41, (int)byte_1AD50C, a1);
  LOBYTE(v11) = LoadLbxMessage_249F9(aBilltextLbx_0, 42, byte_1AD51B, 15);
  ServiceAudioTick_FE8BE(0, 42, (int)byte_1AD51B, a1);
  LOBYTE(v12) = LoadLbxMessage_249F9(aBilltextLbx_0, 43, byte_1AD52A, 15);
  ServiceAudioTick_FE8BE(0, 43, (int)byte_1AD52A, a1);
  LOBYTE(v13) = LoadLbxMessage_249F9(aBilltextLbx_0, 44, byte_1AD539, 15);
  ServiceAudioTick_FE8BE(0, 44, (int)byte_1AD539, a1);
  LOBYTE(v14) = LoadLbxMessage_249F9(aBilltextLbx_0, 45, byte_1AD548, 15);
  ServiceAudioTick_FE8BE(0, 45, (int)byte_1AD548, a1);
  LOBYTE(v15) = LoadLbxMessage_249F9(aBilltextLbx_0, 46, byte_1AD557, 15);
  ServiceAudioTick_FE8BE(0, 46, (int)byte_1AD557, a1);
  LOBYTE(v16) = LoadLbxMessage_249F9(aBilltextLbx_0, 47, byte_1AD566, 15);
  ServiceAudioTick_FE8BE(0, 47, (int)byte_1AD566, a1);
  LOBYTE(v17) = LoadLbxMessage_249F9(aBilltextLbx_0, 48, byte_1AD575, 15);
  ServiceAudioTick_FE8BE(0, 48, (int)byte_1AD575, a1);
  LOBYTE(v18) = LoadLbxMessage_249F9(aBilltextLbx_0, 49, byte_1AD584, 15);
  ServiceAudioTick_FE8BE(0, 49, (int)byte_1AD584, a1);
  LOBYTE(v19) = LoadLbxMessage_249F9(aBilltextLbx_0, 50, byte_1AD404, 20);
  ServiceAudioTick_FE8BE(0, 50, (int)byte_1AD404, a1);
  LOBYTE(v20) = LoadLbxMessage_249F9(aBilltextLbx_0, 51, byte_1AD418, 20);
  ServiceAudioTick_FE8BE(0, 51, (int)byte_1AD418, a1);
  LOBYTE(v21) = LoadLbxMessage_249F9(aBilltextLbx_0, 52, byte_1AD440, 20);
  ServiceAudioTick_FE8BE(0, 52, (int)byte_1AD440, a1);
  LOBYTE(v22) = LoadLbxMessage_249F9(aBilltextLbx_0, 53, byte_1AD42C, 20);
  ServiceAudioTick_FE8BE(0, 53, (int)byte_1AD42C, a1);
  LOBYTE(v23) = LoadLbxMessage_249F9(aBilltextLbx_0, 57, byte_1AD472, 30);
  ServiceAudioTick_FE8BE(0, 57, (int)byte_1AD472, a1);
  LoadLbxMessage_249F9(aBilltextLbx_0, 58, byte_1AD454, 30);
  LOBYTE(v24) = LoadLbxMessage_249F9(aBilltextLbx_0, 59, byte_1AD2D4, 80);
  ServiceAudioTick_FE8BE(0, 59, (int)byte_1AD2D4, a1);
  LOBYTE(v25) = LoadLbxMessage_249F9(aBilltextLbx_0, 60, byte_1AD284, 80);
  ServiceAudioTick_FE8BE(0, 60, (int)byte_1AD284, a1);
  LOBYTE(v26) = LoadLbxMessage_249F9(aBilltextLbx_0, 76, byte_1AD3A0, 100);
  ServiceAudioTick_FE8BE(0, 76, (int)byte_1AD3A0, a1);
  LOBYTE(v27) = LoadLbxMessage_249F9(aBilltextLbx_0, 77, byte_1AD334, 100);
  ServiceAudioTick_FE8BE(0, 77, (int)byte_1AD334, a1);
  v28 = (int)byte_1AD20C;
  v29 = 26;
  LOBYTE(v30) = LoadLbxMessage_249F9(aBilltex2Lbx_0, 26, byte_1AD20C, 120);
  ServiceAudioTick_FE8BE(0, 26, (int)byte_1AD20C, a1);
  FadeOut_C5BB9();
  while ( 1 )
  {
    while ( 1 )
    {
LABEL_88:
      word_19994C = 0;
      ServiceAudioTick_FE8BE(v31, v29, v28, a1);
      curPlayerPtr_192BD8 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
      dword_1AD330 = (int)v76;
      dword_1AD398 = (int)v82;
      dword_1AD39C = (int)v78;
      ServiceAudioTick_FE8BE((int)v78, 25, v28, a1);
      sub_103AA2();
      ClearFields_11C2F0();
      SetPageOff_124D41();
      sub_124C08();
      ServiceAudioTick_FE8BE(0, 25, v28, a1);
      v66 = GetPictureBufferSize_12DAA4(187, 25);
      v67 = (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, v66);
      v68 = CreateBlankPicture_12D8F5(187, 25, (int)v67);
      ServiceAudioTick_FE8BE(v68, 25, (int)v67, a1);
      v69 = mainPool_192ED4;
      v70 = (int16_t *)LbxReloadNext_126B42((int)aRacesLbx, 0, mainPool_192ED4);
      ServiceAudioTick_FE8BE((int)v70, 1, v69, v70);
      v71 = mainPool_192ED4;
      dword_1AD32C = (int)LbxReloadNext_126B42((int)aRacesLbx, 1, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1AD32C, 4, v71, v70);
      v72 = mainPool_192ED4;
      dword_1AD328 = (int)LbxReloadNext_126B42((int)aRacesLbx, 4, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1AD328, 4, v72, v70);
      switch ( language_199CAE )
      {
        case 0:
        case 3:
          v32 = 5;
          break;
        case 1:
          v32 = 61;
          break;
        case 2:
          v32 = 62;
          break;
        case 4:
          v32 = 63;
          break;
        default:
          v32 = 5;
          break;
      }
      v33 = mainPool_192ED4;
      v85 = (int16_t *)LbxReloadNext_126B42((int)aRacesLbx, v32, mainPool_192ED4);
      ServiceAudioTick_FE8BE((int)v85, v32, v33, v70);
      v34 = mainPool_192ED4;
      dword_1AD324 = (int)LbxReloadNext_126B42((int)aRacesLbx, 59, mainPool_192ED4);
      ServiceAudioTick_FE8BE(dword_1AD324, 59, v34, v70);
      sub_24E96(dword_1AD328);
      v35 = sub_102597(0, 0);
      ServiceAudioTick_FE8BE(v35, 0, v34, v70);
      sub_10BA3D((int)v76, (int)v82);
      ServiceAudioTick_FE8BE(0, (int)v82, v34, v70);
      v78[0] = word_184099;
      v78[1] = word_18409B;
      v78[6] = 0;
      v78[2] = word_18409D;
      v78[8] = 0;
      v78[3] = word_18409F;
      v79 = 0;
      v78[4] = word_1840A1;
      v80 = v67;
      v81 = off_1840A3;
      LOWORD(v37) = sub_10CDD8(v78);
      ServiceAudioTick_FE8BE(0, 0, 639, v70);
      Fill_128C32(0, 0, 639, 479, 0);
      v38 = FlicDraw_12A478(0, 0, (int)v70);
      ServiceAudioTick_FE8BE(v38, 0, (int)v70, v70);
      if ( GetFadeStart_C5BB0() > 0 )
        ResetPaletteDarkness_102CDF();
      sub_131B34();
      ServiceAudioTick_FE8BE(0, 177, (int)v70, v70);
      SetFontEffectColors_120DED(177, 177);
      sub_10BDED((int)v76);
      ServiceAudioTick_FE8BE(0, 177, (int)v70, v70);
      sub_10BFBD((int)v76);
      ServiceAudioTick_FE8BE(0, 0, (int)v70, v70);
      sub_10248B(0, 0);
      v42 = LoadRacesScreenGraphics_10BD50((int)v76);
      ServiceAudioTick_FE8BE((int)v42, 0, (int)v70, v70);
      CopyOffToBack_124DEC();
      v43 = sub_10C4E9((int)&v94, &v93, &v86, &v92, &v91, &v98, &v95, &v89, &v88);
      v44 = v43;
      v87 = v43;
      ServiceAudioTick_FE8BE(v43, (int)&v93, (int)&v86, v70);
      v47 = sub_10C670((int)v76, v44);
      v28 = 639;
      v45 = 479;
      v97 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
      v46 = AssignAutoFunction_1191CA((int)DrawRacesScreen_10C8E0, 2);
      ServiceAudioTick_FE8BE(v46, 2, 639, v70);
      DrawRacesScreen_10C8E0();
      ServiceAudioTick_FE8BE(v47, 2, 639, v70);
      v29 = 255;
      a1 = 0;
      v48 = ClearPaletteChanged_131922(0, 255);
      TogglePagesWithAudio_1077D(v48, 255, 639, 0);
      FadeIn_C5C44();
      byte_1AD594 = 0;
      byte_1AD595 = 0;
LABEL_10:
      v31 = GetInput_1171AB(v31, v29, v28, v45);
      v49 = v31;
      if ( !word_19994C )
        break;
      if ( byte_1AD594 )
        sub_10CCC5((int)a1);
      v31 = sub_10C88D(v76);
    }
    if ( (v31 & 0x8000u) != 0 )
      v49 = -v31;
    if ( !(_WORD)v49 )
    {
      MarkTime_12C2A0();
      DrawRacesScreen_10C8E0();
      TogglePagesWithAudio_1077D(0, v29, v28, a1);
      v31 = ReleaseTime_12C2C6(2);
      goto LABEL_38;
    }
    if ( (_WORD)v49 == v94 )
      goto LABEL_38;
    if ( (int16_t)v49 <= (int16_t)v87 )
    {
      if ( byte_1AD594 )
      {
        sub_10CCC5((int)a1);
        if ( a1 != (int16_t *)v82 )
          v76[42 * (int16_t)v100 + 22] = v90;
        if ( !*(_WORD *)(dword_1AD39C + 12) )
          byte_1AD594 = 0;
      }
      if ( !byte_1AD595 )
      {
        if ( (_WORD)v49 == v98 )
        {
          v86 = 0;
          v91 = 0;
          goto LABEL_32;
        }
        if ( (_WORD)v49 != v92 )
        {
          if ( (_WORD)v49 == v93 )
          {
            v91 = 0;
            goto LABEL_31;
          }
          if ( (_WORD)v49 == v89 )
          {
            v91 = 0;
            v95 = 0;
            v86 = 0;
          }
          goto LABEL_37;
        }
        if ( (stars_19306C[0].name[14] & 4) == 0 )
        {
          v86 = 0;
LABEL_31:
          v95 = 0;
LABEL_32:
          v88 = 0;
LABEL_37:
          sub_1172FC();
          sub_11E718();
          sub_1172D4();
          sub_117493();
          CopyOffToBack_124DEC();
          sub_10C7F6((int)v76, v87);
          v45 = 479;
          v28 = 639;
          v29 = 0;
          v97 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
          v99 = v49;
          LOWORD(v31) = PictureToMouseSimple_C0A5F(v85);
          byte_1AD595 = 1;
          goto LABEL_38;
        }
      }
      v51 = v87;
      v45 = 479;
      sub_24E96(dword_1AD328);
      v86 = 0;
      v91 = 0;
      v95 = 0;
      v88 = 0;
      v31 = sub_10C670((int)v76, v51);
      v28 = 639;
      v29 = 0;
      v99 = 0;
      v31 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
      byte_1AD595 = 0;
      v97 = v31;
LABEL_38:
      if ( (_WORD)v49 == v94 )
      {
        if ( byte_1AD594 )
        {
          sub_10CCC5((int)a1);
          if ( a1 != (int16_t *)v82 )
            v76[42 * (int16_t)v100 + 22] = v90;
        }
        sub_10C88D(v76);
        FadeOut_C5BB9();
        SetAutoFunction_107BA(&v83);
        DeactivateHelpList_1196F7();
        ResetMouseCursor_C0AF4();
        MarkPaletteChanged_1318D4(0, 255);
        RestorePalette_1319A3();
        ResetPaletteDarkness_102CDF();
        sub_1172FC();
        currentScreen_199A08 = 0;
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10BDE7 je epilog funkce */
      }
      goto LABEL_10;
    }
    if ( !byte_1AD595 )
    {
      v86 = 0;
      v91 = 0;
      v95 = 0;
      v88 = 0;
      v73 = sub_10CBDF(v49, (int16_t *)&v96);
      v45 = v73;
      if ( byte_1AD594 )
      {
        if ( !v73 )
        {
          v73 = (int)a1;
          if ( a1 != (int16_t *)v82 )
          {
            v45 = 84 * (int16_t)v100;
            *(int16_t *)((char *)&v76[22] + v45) = v90;
          }
        }
        sub_10CCC5(v73);
        if ( !*(_WORD *)(dword_1AD39C + 12) )
        {
          byte_1AD594 = 0;
          a1 = 0;
        }
      }
      else if ( v73 && *(_WORD *)(v73 + 12) )
      {
        v28 = (uint16_t)word_1AD492;
        v74 = (int16_t *)dword_1AD32C;
        sub_10CEBE(v73, dword_1AD39C, word_1AD492);
        sub_10CC4D(v74);
        v100 = v96;
        v75 = 84 * (int16_t)v96;
        byte_1AD594 = 1;
        LOWORD(v75) = *(int16_t *)((char *)&v76[22] + v75);
        a1 = (int16_t *)v45;
        v90 = v75;
      }
      v31 = dword_1AD330;
      v29 = dword_1AD330 + 84 * word_199934;
      while ( v31 != v29 )
      {
        if ( !*(_WORD *)(v31 + 44) )
          *(_WORD *)(v31 + 44) = 3;
        v31 += 84;
      }
      goto LABEL_38;
    }
    if ( (_WORD)v49 == (_WORD)v97 )
      goto LABEL_88;
    v100 = v49 - v87 - 1;
    v29 = (int)&v76[42 * (int16_t)v100];
    v31 = v99;
    v84 = v29;
    if ( (_WORD)v99 == v98 )
    {
      v31 = curPlayerPtr_192BD8;
      LOBYTE(v29) = 1 << *(_BYTE *)(v29 + 2);
      *(_BYTE *)(curPlayerPtr_192BD8 + 3680) ^= v29;
      goto LABEL_88;
    }
    if ( (_WORD)v99 == v92 )
    {
      sub_24E96(dword_1AD328);
      FadeOut_C5BB9();
      sub_10C88D(v76);
      v52 = DrawRaceRelations_10A6C0(*(_WORD *)(v29 + 2), v28, (char *)a1);
      ServiceAudioTick_FE8BE(v52, v29, v28, a1);
      goto LABEL_88;
    }
    if ( (_WORD)v99 == v89 )
    {
      sub_10C88D(v76);
      v31 = *(int16_t *)(v29 + 2);
      v29 = curPlayerPtr_192BD8;
      if ( *(char *)(curPlayerPtr_192BD8 + v31 + 1575) < 4 )
      {
        v53 = v84;
        v28 = 120;
        strcpy(v77, byte_1AD20C);
        a1 = (int16_t *)v77;
        v29 = *(int16_t *)(v53 + 2);
        DecodeMsgPlayer_24D30(v77, v29, v28);   /* wave 182: 0x10B571 */
        v31 = ConfirmDialog_77658((int)v77);   /* wave 182: YES/NO answer was dropped */
        if ( (_WORD)v31 == 1 )
        {
          v29 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
          v31 = *(int16_t *)(v84 + 2);
          *(_BYTE *)(v29 + v31 + 2199) = 0;
        }
      }
    }
    else
    {
      if ( (_WORD)v99 != v93 )
        goto LABEL_88;
      sub_10C88D(v76);
      v29 = (uint8_t*)players_197F98;
      LOBYTE(v29) = ~(1 << *(_BYTE *)(v84 + 2));
      *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 3680) &= v29;
      if ( gameMode_199F3A != 2 && gameMode_199F3A != 3 )
      {
        DiplomacyScreen_16C4E(*(_WORD *)(v84 + 2), a1);
        goto LABEL_88;
      }
      v29 = (uint8_t*)players_197F98;
      if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * *(int16_t *)(v84 + 2) + 40) == 100 )
      {
        v102 = 0;
        v101 = 0;
        v58 = *(_BYTE *)(v84 + 2);
        byte_1AD593 = 1;
        v59 = sub_FA3F6(v58);   /* 10B71C - sub_FA521 gets its ah */
        while ( !v102 && !sub_FA521(SBYTE1(v59)) && !v101 && !sub_FA5A3(*(int16_t *)(v84 + 2)) )
        {
          MarkTime_12C2A0();
          ClearFields_11C2F0();
          v28 = 639;
          v29 = 0;
          v60 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
          if ( (uint16_t)GetInput_1171AB(v60, 0, 639, 479) && sub_FA54B() )
            v101 = 1;
          if ( sub_FA5B9() )
            byte_1AD593 = 2;
          if ( sub_FA79B() )
            v102 = 1;
          DrawRacesScreen_10C8E0();
          v62 = TogglePagesWithAudio_1077D(0, 0, 639, a1);
          ServiceAudioTick_FE8BE(v62, 0, 639, a1);
          v59 = ReleaseTime_12C2C6(2);
        }
        v63 = *(int16_t *)(v84 + 2);
        byte_1AD593 = 0;
        if ( sub_FA5A3(v63) )
        {
          v28 = (int)v77;
          v29 = 55;
          goto LABEL_86;
        }
        if ( v102 )
        {
          v28 = (int)v77;
          v29 = 56;
LABEL_86:
          LoadLbxMessage_249F9(aBilltextLbx_0, v29, v77, 80);
          ShowMessage_77423((int)v77);
        }
        else
        {
          if ( !sub_FA521(0) )   /* wave 184: 10B905 movzx eax, al cleared ah */
          {
            LOBYTE(v31) = sub_FA556();
            goto LABEL_88;
          }
          DiplomacyScreen_16C4E(*(_WORD *)(v84 + 2), a1);
        }
        sub_FA5AA();
        goto LABEL_88;
      }
      v103 = 0;
      v54 = *(_BYTE *)(v84 + 2);
      byte_1AD593 = 1;
      sub_FA270(v54);
      while ( !sub_FA2A9() && !v103 && !sub_FA3DC() )
      {
        MarkTime_12C2A0();
        ClearFields_11C2F0();
        v28 = 639;
        v29 = 0;
        v55 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
        if ( (uint16_t)GetInput_1171AB(v55, 0, 639, 479) )
          v103 = 1;
        DrawRacesScreen_10C8E0();
        v57 = TogglePagesWithAudio_1077D(0, 0, 639, a1);
        ServiceAudioTick_FE8BE(v57, 0, 639, a1);
        ReleaseTime_12C2C6(2);
      }
      byte_1AD593 = 0;
      if ( v103 )
      {
        sub_FA38F();
        while ( 1 )
        {
          LOBYTE(v31) = sub_FA3D1();
          if ( (_BYTE)v31 )
            break;
          ServiceAudioTick_FE8BE(v31, v29, v28, a1);
        }
      }
      else if ( sub_FA3DC() )
      {
        v28 = (int)v77;
        v29 = 27;
        LoadLbxMessage_249F9(aBilltex2Lbx_0, 27, v77, 80);
        LOWORD(v31) = ShowMessage_77423((int)v77);
      }
      else
      {
        DiplomacyScreen_16C4E(*(_WORD *)(v84 + 2), a1);
        LOBYTE(v31) = sub_FA2C5();
      }
    }
  }
}
// 184099: using guessed type int16_t word_184099;
// 18409B: using guessed type int16_t word_18409B;
// 18409D: using guessed type int16_t word_18409D;
// 18409F: using guessed type int16_t word_18409F;
// 1840A1: using guessed type int16_t word_1840A1;
// 1840A3: using guessed type int (*off_1840A3)();
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199CAE: using guessed type char language_199CAE;
// 199F3A: using guessed type char gameMode_199F3A;
// 1AD324: using guessed type int dword_1AD324;
// 1AD328: using guessed type int dword_1AD328;
// 1AD32C: using guessed type int dword_1AD32C;
// 1AD330: using guessed type int dword_1AD330;
// 1AD398: using guessed type int dword_1AD398;
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;
// 1AD593: using guessed type char byte_1AD593;
// 1AD594: using guessed type char byte_1AD594;
// 1AD595: using guessed type char byte_1AD595;


//----- (0010BA3D) --------------------------------------------------------
void sub_10BA3D(int a1, int a2)
{
  int v2; // ecx
  int v4; // esi
  int v5; // edx
  int v6; // eax
  int v7; // ebx
  int16_t v8; // ax
  char *v9; // eax
  _DWORD *v10; // eax
  int v11; // ebx
  _DWORD *v12; // eax
  int v13; // ebx
  int16_t v14; // ax
  _DWORD *v15; // [esp+0h] [ebp-38h]
  _DWORD *v16; // [esp+8h] [ebp-30h]
  _DWORD *v17; // [esp+Ch] [ebp-2Ch]
  int16_t v18; // [esp+18h] [ebp-20h]
  int16_t v19; // [esp+1Ch] [ebp-1Ch]
  int16_t v20; // [esp+20h] [ebp-18h]
  uint16_t v21; // [esp+24h] [ebp-14h]
  int16_t v22; // [esp+28h] [ebp-10h]
  int16_t v23; // [esp+2Ch] [ebp-Ch]
  int16_t v24; // [esp+30h] [ebp-8h]
  uint16_t v25; // [esp+34h] [ebp-4h]

  v2 = a1;
  memset(a1, 0, 588);
  v25 = 0;
  v22 = 24;
  v23 = 17;
  v17 = LbxReloadNext_126B42(
          (int)aRacesLbx,
          (int16_t)(*(uint8_t *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 37) + 46),
          mainPool_192ED4);
  v19 = 10;
  v16 = LbxReloadNext_126B42((int)aRacesLbx, 2, mainPool_192ED4);
  v4 = v2 + 12;
  v15 = LbxReloadNext_126B42((int)aRacesLbx, 31, mainPool_192ED4);
  while ( 1 )
  {
    v5 = word_199934;
    *(_DWORD *)(v2 + 64) = v16;
    if ( v25 < v5 )
    {
      v6 = (uint8_t)byte_199BA3[v25];
      v18 = (uint8_t)byte_199BA3[v25];
      v7 = (uint8_t*)players_197F98 + 3753 * v6;
      v21 = 0;
      v20 = *(char *)(curPlayerPtr_192BD8 + v6 + 1559) + 100;
      while ( v20 > (uint8_t)byte_183F7E[v21] )
        ++v21;
      *(_DWORD *)(v2 + 50) = (char *)&unk_1AD494 + 15 * v21;
      v8 = (uint8_t)byte_183F64[(int16_t)(v20 - (__CFSHL__(v20 >> 15, 3) + 8 * (v20 >> 15))) >> 3];
      *(_DWORD *)(v2 + 4) = v7;
      *(_WORD *)v2 = v25;
      *(_WORD *)(v2 + 2) = v18;
      *(_DWORD *)(v2 + 56) = v7 + 1;
      *(_WORD *)(v2 + 8) = *(uint8_t *)(v7 + 37);
      *(_WORD *)(v2 + 46) = v8 + word_18400F[2 * v25] - 6;
      *(_DWORD *)(v2 + 68) = v15;
      if ( *(_BYTE *)(v7 + 36) )
      {
        *(_BYTE *)(v2 + 11) = 1;
      }
      else
      {
        v24 = sub_102711(v18);
        *(_WORD *)(v2 + 44) = sub_102739(v18) + 1;
        v9 = (char *)&unk_183F8F + 14 * v25;
        *(_WORD *)v4 = *(_WORD *)v9;
        *(_WORD *)(v4 + 2) = *((_WORD *)v9 + 1);
        *(_WORD *)(v4 + 4) = *((_WORD *)v9 + 2);
        *(_WORD *)(v4 + 6) = *((_WORD *)v9 + 3);
        *(_WORD *)(v4 + 8) = *((_WORD *)v9 + 4);
        *(_DWORD *)(v4 + 28) = *(_DWORD *)(v9 + 10);
        *(_WORD *)(v4 + 12) = v24;
        if ( v17 )
          *(_WORD *)(v4 + 16) = *(_WORD *)v17;
        else
          *(_WORD *)(v4 + 16) = 0;
        *(_DWORD *)(v4 + 20) = v17;
        *(_DWORD *)(v4 + 24) = 0;
        sub_10CDD8((_WORD *)v4);
        v10 = LbxReloadNext_126B42((int)aRacesLbx, v19, mainPool_192ED4);
        v11 = mainPool_192ED4;
        *(_DWORD *)(v2 + 72) = v10;
        v12 = LbxReloadNext_126B42((int)aRacesLbx, v23, v11);
        v13 = mainPool_192ED4;
        *(_DWORD *)(v2 + 76) = v12;
        *(_DWORD *)(v2 + 80) = LbxReloadNext_126B42((int)aRacesLbx, v22, v13);
      }
      *(_DWORD *)(v2 + 60) = LbxReloadNext_126B42((int)aRacesLbx, (int16_t)(*(_WORD *)(v2 + 8) + 32), mainPool_192ED4);
    }
    else
    {
      *(_BYTE *)(v2 + 10) = 1;
    }
    ++v22;
    ++v23;
    ++v19;
    ++v25;
    v4 += 84;
    v2 += 84;
    if ( v25 >= 7u )
    {
      v14 = sub_10275F();   /* vlna 130: asm 0x10BD1A `mov edx, eax` */
      *(_WORD *)a2 = word_18408B;
      *(_WORD *)(a2 + 2) = word_18408D;
      *(_WORD *)(a2 + 4) = word_18408F;
      *(_WORD *)(a2 + 6) = word_184091;
      *(_WORD *)(a2 + 8) = word_184093;
      *(_DWORD *)(a2 + 28) = dword_184095;
      *(_WORD *)(a2 + 12) = v14;
      if ( v17 )
        *(_WORD *)(a2 + 16) = *(_WORD *)v17;
      else
        *(_WORD *)(a2 + 16) = 0;
      *(_DWORD *)(a2 + 20) = v17;
      *(_DWORD *)(a2 + 24) = 0;
      sub_10CDD8((_WORD *)a2);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10C887 je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 18400F: using guessed type int16_t word_18400F[13];
// 18408B: using guessed type int16_t word_18408B;
// 18408D: using guessed type int16_t word_18408D;
// 18408F: using guessed type int16_t word_18408F;
// 184091: using guessed type int16_t word_184091;
// 184093: using guessed type int16_t word_184093;
// 184095: using guessed type int dword_184095;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010BD50) --------------------------------------------------------
_DWORD *LoadRacesScreenGraphics_10BD50(int a1)
{
  uint16_t v2; // di
  int v3; // ebx
  int v4; // edx
  _DWORD *v6; // [esp+0h] [ebp-4h]

  MarkBlock_1112EC(mainPool_192ED4, 3);
  v2 = 0;
  v6 = LbxReloadNext_126B42((int)aRacesLbx, 3, mainPool_192ED4);
  do
  {
    if ( v2 >= word_199934 )
    {
      v3 = *(_DWORD *)(a1 + 64);
      v4 = (int16_t)(word_18400F[2 * v2] + 75);
    }
    else
    {
      FlicDraw_12A478(word_18400D[2 * v2], word_18400F[2 * v2], (int)v6);
      v3 = *(_DWORD *)(a1 + 64);
      v4 = *(int16_t *)(a1 + 46);
    }
    FlicDraw_12A478(word_184029[v2++], v4, v3);
    a1 += 84;
  }
  while ( v2 != 7 );
  return ReleaseBlock_1113CC(mainPool_192ED4, v4);
}
// 18400D: using guessed type int16_t word_18400D[];
// 18400F: using guessed type int16_t word_18400F[13];
// 184029: using guessed type int16_t word_184029[7];
// 192ED4: using guessed type int mainPool_192ED4;
// 199934: using guessed type int16_t word_199934;


//----- (0010BDED) --------------------------------------------------------
void sub_10BDED(int a1)
{
  int v2; // esi
  char v3; // bl
  uint16_t i; // [esp+0h] [ebp-4h]

  for ( i = 0; i < word_199934; ++i )
  {
    FlicDraw_12A478(word_183FF1[2 * i], word_183FF3[2 * i], *(_DWORD *)(a1 + 60));
    if ( *(_BYTE *)(a1 + 11) )
      FlicDraw_12A478(word_183FF1[2 * i], word_183FF3[2 * i], *(_DWORD *)(a1 + 68));
    v2 = 2 * i;
    DrawFrame_1297C3(
      word_183FF1[v2],
      word_183FF3[v2],
      76,
      88,
      1,
      (uint8_t)byte_1840B7[*(uint8_t *)(3753 * *(int16_t *)(a1 + 2) + (uint8_t*)players_197F98 + 38)]);
    DrawFrame_1297C3(
      word_183FF1[v2] + 1,
      word_183FF3[v2] + 1,
      74,
      86,
      1,
      (uint8_t)byte_1840BF[*(uint8_t *)((uint8_t*)players_197F98 + 3753 * *(int16_t *)(a1 + 2) + 38)]);
    PutPixel_12972D(
      word_183FF1[v2],
      word_183FF3[v2],
      byte_1840C7[*(uint8_t *)((uint8_t*)players_197F98 + 3753 * *(int16_t *)(a1 + 2) + 38)]);
    PutPixel_12972D(
      word_183FF1[v2] + 75,
      word_183FF3[v2],
      byte_1840C7[*(uint8_t *)(3753 * *(int16_t *)(a1 + 2) + (uint8_t*)players_197F98 + 38)]);
    PutPixel_12972D(
      word_183FF1[v2],
      word_183FF3[v2] + 87,
      byte_1840C7[*(uint8_t *)((uint8_t*)players_197F98 + 3753 * *(int16_t *)(a1 + 2) + 38)]);
    v3 = byte_1840C7[*(uint8_t *)((uint8_t*)players_197F98 + 3753 * *(int16_t *)(a1 + 2) + 38)];
    a1 += 84;
    PutPixel_12972D(word_183FF1[v2] + 75, word_183FF3[v2] + 87, v3);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10BDE6 je epilog funkce */
}
// 183FF1: using guessed type int16_t word_183FF1[];
// 183FF3: using guessed type int16_t word_183FF3[13];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;


//----- (0010BFBD) --------------------------------------------------------
void sub_10BFBD(int a1)
{
  int v1; // ecx
  int16_t v2; // ax
  int v3; // edx
  int v4; // edx
  char *v5; // esi
  char *v6; // edi
  int v7; // edx
  int v8; // eax
  char *v9; // edi
  char *v10; // edi
  int v11; // edx
  char *v12; // edi
  char *v13; // edi
  int v14; // [esp+0h] [ebp-4Eh] BYREF
  char v15[200]; // [esp+4h] [ebp-4Ah] BYREF
  char v16[64]; // [esp+CCh] [ebp+7Eh] BYREF
  char v17[4]; // [esp+10Ch] [ebp+BEh] BYREF
  int16_t v18; // [esp+110h] [ebp+C2h] BYREF
  int v19; // [esp+114h] [ebp+C6h]
  int v20; // [esp+118h] [ebp+CAh]
  int v21; // [esp+11Ch] [ebp+CEh]
  int16_t v22; // [esp+120h] [ebp+D2h] BYREF

  /* PORT (vlna 122): asm ma `enter 120h, 0` a hned za nim `push eax`, tedy
     REGISTROVY ARGUMENT SPILLNUTY do var_124 - a to je prave `v14`. IDA to
     zahodila (`variable 'a1' is possibly undefined`) a `v14` se cetla
     neinicializovana uz na prvnim radku smycky (`*(_BYTE *)(v14 + 10)`).
     Slot se pouziva jako ukazatel na zaznam rasy a posouva se o 84 B
     (`v14 += 84`), takze `a1` sam nestaci - v tele funkce se prepisuje jako
     pracovni promenna. */
  v14 = a1;
  v20 = 0;
  while ( 1 )
  {
    LOWORD(a1) = word_184037[2 * (uint16_t)v20];
    v19 = a1;
    LOWORD(a1) = word_184039[2 * (uint16_t)v20];
    v21 = a1;
    if ( *(_BYTE *)(v14 + 10)
      || IsPlayerOmniscient_79E06(currentPlayer_19999C) && !*(_BYTE *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + *(int16_t *)(v14 + 2) + 1412) )
    {
      SetFontStyle_120BB5(4, (int)&unk_1840A7);
      v1 = (uint16_t)v20;
      PrintCentered_1210FD(v19 + 91, v21 + 10, (int)&unk_1AD418);
      a1 = word_199934;
      if ( v1 < word_199934 )
      {
        a1 = currentPlayer_19999C;
        if ( IsPlayerOmniscient_79E06(currentPlayer_19999C) )
        {
          a1 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
          if ( !*(_BYTE *)(*(int16_t *)(v14 + 2) + a1 + 1412) )
          {
            SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
            PrintShrinkToFitAlign2_102FA8(word_183FF1[2 * (uint16_t)v20], (int16_t)(word_183FF3[2 * (uint16_t)v20] + 76), *(_DWORD *)(v14 + 56), 76);   /* vlna 130: asm 0x10C0F8 */
          }
        }
      }
      goto LABEL_54;
    }
    SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
    PrintShrinkToFitAlign2_102FA8(word_183FF1[2 * (uint16_t)v20], (int16_t)(word_183FF3[2 * (uint16_t)v20] + 76), *(_DWORD *)(v14 + 56), 76);   /* vlna 130: asm 0x10C139 */
    HIWORD(a1) = HIWORD(v14);
    if ( *(_BYTE *)(v14 + 11) )
      goto LABEL_54;
    v2 = *(char *)(*(int16_t *)(v14 + 2) + curPlayerPtr_192BD8 + 1575);
    v15[0] = byte_17A356;
    if ( v2 > 0 )
    {
      if ( v2 >= 6 )
        v2 = 5;
      strcpy(v15, (char *)dword_199150[v2]);
      strupr(v15);
    }
    v3 = *(int16_t *)(v14 + 2);
    if ( *(_BYTE *)(v3 + curPlayerPtr_192BD8 + 1591) )
    {
      v4 = *(int16_t *)(curPlayerPtr_192BD8 + 2 * v3 + 1478);
      switch ( language_199CAE )
      {
        case 0:
        case 2:
        case 3:
          if ( v4 < 0 )
            goto LABEL_17;
          goto LABEL_24;
        case 1:
          if ( v4 < 0 )
            v5 = aMc_0;
          else
            v5 = aFp_1;
          break;
        case 4:
          if ( v4 < 0 )
LABEL_17:
            v5 = aBc_0;
          else
            v5 = aPr_1;
          break;
        default:
          if ( v4 < 0 )
            v5 = aBc_0;
          else
LABEL_24:
            v5 = aRp_0;
          break;
      }
      strcpy(v17, v5);
      sprintf(v16, "\r%s%i%s", byte_1AD472, v4, v17);
      v6 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
      do
        ++v6;
      while ( *v6 );
      strcpy(v6, v16);
    }
    v7 = *(int16_t *)(v14 + 2);
    if ( *(_BYTE *)(v7 + curPlayerPtr_192BD8 + 1583) )
    {
      v8 = curPlayerPtr_192BD8 + 2 * v7;
      if ( language_199CAE == 1 )
        sprintf(v16, "\r%s%iMC", &unk_1AD454, *(int16_t *)(v8 + 1444));
      else
        sprintf(v16, "\r%s%iBC", &unk_1AD454, *(int16_t *)(v8 + 1444));
      v9 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
      do
        ++v9;
      while ( *v9 );
      strcpy(v9, v16);
    }
    if ( *(_WORD *)(curPlayerPtr_192BD8 + 2 * *(int16_t *)(v14 + 2) + 1599) )
      break;
    if ( *(_WORD *)((uint8_t*)players_197F98 + 3753 * *(int16_t *)(v14 + 2) + 2 * currentPlayer_19999C + 1599) )
    {
      v12 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
      do
        ++v12;
      while ( *v12 );
      strcpy(v12, (char *)&off_17A37E);
      strcpy(v16, byte_1AD284);
      if ( *(_WORD *)(3753 * *(int16_t *)(v14 + 2) + (uint8_t*)players_197F98 + 2 * currentPlayer_19999C + 1599) == 1 )
        v11 = 5;
      else
        v11 = 10;
      goto LABEL_48;
    }
LABEL_51:
    if ( !strlen(v15) )
      strcpy(v15, (char *)dword_199150[0]);
    SetFontStyle_120BB5(2, (int)&unk_1840A7);
    /* vlna 122: asm loc_10C405 - eax=var_10(=v19), edx=var_8(=v21), ebx=0B6h, ecx=2Bh.
       Bez nich se s sirkou 0 nekreslilo nic - odtud chybejici "NO CONTACT" na RACES. */
    a1 = sub_1031C6((int16_t)v19, (int16_t)v21, 182, 43, (int)v15, 2);
LABEL_54:
    ++v20;
    v14 += 84;
    if ( (uint16_t)v20 >= 7u )
    {
      SetFontStyle_120BB5(3, (int)&unk_1840A7);
      sub_100A83((_BYTE *)curPlayerPtr_192BD8, &v22, &v18);
      sprintf(v16, "%s%hi%%", byte_1AD440, v22);
      PrintShrinkToFitAlign2_102FA8(417, 372, (int)v16, 98);   /* vlna 130: asm 0x10C4A4 */
      sprintf(v16, "%s%hi%%", byte_1AD42C, v18);
      PrintShrinkToFitAlign2_102FA8(519, 372, (int)v16, 97);   /* vlna 130: asm 0x10C4D9 */
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10B49B je epilog funkce */
    }
  }
  v10 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
  do
    ++v10;
  while ( *v10 );
  strcpy(v10, (char *)&off_17A37E);
  strcpy(v16, byte_1AD2D4);
  if ( *(_WORD *)(curPlayerPtr_192BD8 + 2 * *(int16_t *)(v14 + 2) + 1599) == 1 )
    v11 = 5;
  else
    v11 = 10;
LABEL_48:
  DecodeMsgNum_24E08(v16, v11, 64);
  v13 = v15 - 1;   /* vlna 122: asm `lea edi, var_120 / dec edi` - je to v15, ne &v14 */
  do
    ++v13;
  while ( *v13 );
  strcpy(v13, v16);
  goto LABEL_51;
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 13EE59: using guessed type int strupr(_DWORD);
// 17A356: using guessed type char byte_17A356;
// 17A37E: using guessed type _UNKNOWN *off_17A37E;
// 184037: using guessed type int16_t word_184037[];
// 184039: using guessed type int16_t word_184039[13];
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199150: using guessed type int dword_199150[];
// 199934: using guessed type int16_t word_199934;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CAE: using guessed type char language_199CAE;


//----- (0010C4E9) --------------------------------------------------------
int sub_10C4E9(
        int a1,
        _WORD *a2,
        _WORD *a3,
        _WORD *a4,
        _WORD *a5,
        _WORD *a6,
        _WORD *a7,
        _WORD *a8,
        _WORD *a9)
{
  _WORD *v9; // eax
  _WORD *v10; // eax
  _WORD *v11; // eax
  int16_t v12; // ax
  int v13; // ebx
  _WORD *v14; // eax
  int16_t v15; // ax
  int v16; // ebx
  _WORD *v17; // eax
  int v18 = 0; // eax
  _WORD *v20; // [esp+0h] [ebp-8h]

  v20 = a1;   /* wave 181: v20 saved by the prologue (push eax) */
  /* PORT (vlna 122): dalsi spillnuty registrovy argument - asm ma
     `enter 4, 0` + `push eax`, takze var_8 je prvni registrovy argument.
     `mov ebx, [ebp+var_8] / mov [ebx], ax` = zapis navratove hodnoty pres
     nej. IDA nechala `v20` neinicializovanou a zapis do ni hru shodil. */
  v20 = (_WORD *)(intptr_t)a1;
  ClearFields_11C2F0();
  v9 = LbxReloadNext_126B42((int)aRacesLbx, 9, mainPool_192ED4);
  *v20 = (uint16_t)AddButtonField_1151B0(535, 433, (int)&byte_17A356, v9, (_BYTE *)&off_17A37E + 2, 40);
  *a3 = 0;
  *a5 = 0;
  *a7 = 0;
  *a9 = 0;
  if ( word_199934 <= 0 )
  {
    *a6 = 0;
    *a4 = 0;
    *a2 = 0;
    *a8 = 0;
  }
  else
  {
    v10 = LbxReloadNext_126B42((int)aRacesLbx, 6, mainPool_192ED4);
    *a6 = AddToggleButtonField_11523B(429, 444, (int)&byte_17A356, v10, (int)a7, byte_17A382, 40);
    v11 = LbxReloadNext_126B42((int)aRacesLbx, 7, mainPool_192ED4);
    v12 = Hook150_1E4C28(429, 423, (int)&byte_17A356, v11, (int)a5, aRad, 40);   /* 1.50 10C5CD */
    v13 = mainPool_192ED4;
    *a4 = v12;
    v14 = LbxReloadNext_126B42((int)aRacesLbx, 8, v13);
    v15 = AddToggleButtonField_11523B(334, 423, (int)&byte_17A356, v14, (int)a3, &aRad[1], 40);
    v16 = mainPool_192ED4;
    *a2 = v15;
    v17 = LbxReloadNext_126B42((int)aRacesLbx, 60, v16);
    *a8 = AddToggleButtonField_11523B(334, 444, (int)&byte_17A356, v17, (int)a9, &aRad[2], 40);
  }
  LOWORD(v18) = GetFieldCount_113E65();
  return v18 - 1;
}
// 17A356: using guessed type char byte_17A356;
// 17A37E: using guessed type _UNKNOWN *off_17A37E;
// 17A382: using guessed type _BYTE byte_17A382[2];
// 17A384: using guessed type wchar_t aRad[4];
// 192ED4: using guessed type int mainPool_192ED4;
// 199934: using guessed type int16_t word_199934;


//----- (0010C670) --------------------------------------------------------
char sub_10C670(int a1, int a2)
{
  int v3; // esi
  int16_t v4; // [esp+0h] [ebp-10h]
  int v5; // [esp+4h] [ebp-Ch]
  int16_t v6; // [esp+8h] [ebp-8h]
  uint16_t v7; // [esp+Ch] [ebp-4h]

  if ( word_199934 > 0 )
  {
    RestoreFieldCount_119400(a2);
    word_1AD490 = AddHiddenField_11438B(328, 386, 613, 415, &byte_17A356, 0);
    v7 = 0;
    v5 = a1 + 44;
    while ( v7 < word_199934 )
    {
      v3 = 2 * v7;
      v6 = word_18406F[v3];
      v4 = word_184071[v3];
      AddMultiButtonField_115383(v6, v4, (int)&byte_17A356, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 72), v5, 1, &byte_17A356, 41);
      AddMultiButtonField_115383(v6 + 76, v4, (int)&byte_17A356, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 76), v5, 2, &byte_17A356, 41);
      AddMultiButtonField_115383(v6 + 149, v4, (int)&byte_17A356, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 80), v5, 3, &byte_17A356, 41);
      *(_WORD *)(a1 + 54) = AddHiddenField_11438B(
                              word_184053[v3],
                              word_184055[v3] - 6,
                              word_184053[v3] + 187,
                              word_184055[v3] + 25,
                              &byte_17A356,
                              0);
      v5 += 84;
      a1 += 84;
      ++v7;
      *(_WORD *)(a1 - 36) = AddHiddenField_11438B(
                              word_18400D[v3] - 6,
                              word_18400F[v3] - 6,
                              word_18400D[v3] + 8,
                              word_18400F[v3] + 88,
                              &byte_17A356,
                              0);
    }
    return 1;   /* wave 181: tail loc_10C885 `mov     al, 1` */
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10C887 je epilog funkce */
}
// 17A356: using guessed type char byte_17A356;
// 18400D: using guessed type int16_t word_18400D[];
// 18400F: using guessed type int16_t word_18400F[13];
// 184053: using guessed type int16_t word_184053[];
// 184055: using guessed type int16_t word_184055[];
// 18406F: using guessed type int16_t word_18406F[];
// 184071: using guessed type int16_t word_184071[];
// 199934: using guessed type int16_t word_199934;
// 1AD490: using guessed type int16_t word_1AD490;


//----- (0010C7F6) --------------------------------------------------------
char sub_10C7F6(int a1, int a2)
{
  uint16_t i; // di
  int16_t v5; // cx
  int16_t v6; // dx
  int16_t v7; // [esp+0h] [ebp-4h]

  if ( word_199934 <= 0 )
    return 0;
  v7 = 0;
  RestoreFieldCount_119400(a2);
  for ( i = 0; i < word_199934; ++i )
  {
    if ( i == 4 )
      v7 = 320;
    v5 = word_183FF3[2 * i] + 88;
    a1 += 84;
    v6 = word_183FF3[2 * i];
    *(_WORD *)(a1 - 30) = AddHiddenField_11438B(v7, v6, v7 + 319, v5, &byte_17A356, 0);
  }
  word_1AD490 = 9999;
  return 1;
}
// 17A356: using guessed type char byte_17A356;
// 183FF3: using guessed type int16_t word_183FF3[13];
// 199934: using guessed type int16_t word_199934;
// 1AD490: using guessed type int16_t word_1AD490;


//----- (0010C88D) --------------------------------------------------------
int sub_10C88D(int16_t *a1)
{
  int16_t *v1; // ebx
  int16_t *v2; // ecx

  v1 = a1;
  v2 = &a1[42 * word_199934];
  while ( v1 != v2 )
  {
    if ( v1[22] > 0 )
      sub_10280D(v1[1], v1[22] - 1);   /* 10C8AE dec eax; movsx edx, ax */
    sub_1027D9(v1[1], v1[12]);
    v1 += 42;
  }
  return sub_10283D(*(_WORD *)(dword_1AD398 + 12));
}
// 199934: using guessed type int16_t word_199934;
// 1AD398: using guessed type int dword_1AD398;


//----- (0010C8E0) --------------------------------------------------------
void DrawRacesScreen_10C8E0()
{
  uint16_t *v0; // esi
  int v1; // eax
  int16_t *v2; // edi
  int v3; // eax
  int v4 = 0; // eax
  char v5[100]; // [esp+0h] [ebp-78h] BYREF
  int v6; // [esp+64h] [ebp-14h]
  int v7; // [esp+68h] [ebp-10h]
  int v8; // [esp+6Ch] [ebp-Ch]
  char *v9; // [esp+70h] [ebp-8h]
  int v10; // [esp+74h] [ebp-4h]

  v0 = (uint16_t *)dword_1AD330;
  v6 = dword_1AD330 + 84 * word_199934;
  v9 = GetHoverField_114177();
  v1 = GetMouseX_123ABA();   /* only ax is set (GetMouseX_123ABA) - no junk high word in the port */
  v2 = (int16_t *)(v0 + 6);
  v8 = v1;
  v3 = GetMouseY_123AE7();
  v10 = v3;
  sub_1172FC();
  sub_11E718();
  sub_1172D4();
  while ( v0 != (uint16_t *)v6 )
  {
    LOWORD(v4) = *v0;
    v7 = v4;
    sub_10CFD7((int)v2);
    if ( byte_1AD595 )
    {
      if ( v0[27] == (_WORD)v9 )
        DrawFrame_1297C3(word_183FF1[2 * (uint16_t)v7], word_183FF3[2 * (uint16_t)v7], 76, 88, 1, 255);
    }
    else if ( v0[27] == (_WORD)v9 )
    {
      if ( byte_1AD594 || v0[12] )
      {
        SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
        word_1AD492 = sub_10CEF6(v2, v8, 255, 1);
      }
    }
    else if ( v0[24] == (_WORD)v9 )
    {
      SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
      PrintCentered_1210FD(word_18400D[2 * (uint16_t)v7] + 4, v0[23] + 1, *(_DWORD *)(v0 + 25));
    }
    v4 = *(uint8_t *)(curPlayerPtr_192BD8 + 3680);
    if ( ((1 << v0[1]) & v4) != 0 )
    {
      SetFontStyleOutline_120D79(1, (int)&unk_1840AF);
      v4 = PrintCentered_1210FD(word_183FF1[2 * *v0] + 37, word_183FF3[2 * *v0] + 66, (int)&unk_1AD404);
    }
    v2 += 42;
    v0 += 42;
  }
  sub_10CFD7(dword_1AD398);
  if ( word_1AD490 == (_WORD)v9 && (*(_WORD *)(dword_1AD398 + 12) || byte_1AD594) )
  {
    SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
    word_1AD492 = sub_10CEF6((int16_t *)dword_1AD398, v8, 255, 1);
  }
  if ( *(_WORD *)(dword_1AD39C + 12) )
  {
    EnableClipping_12B634();
    FlicDraw_12A478(v8 + 3, v10 + 2, *(_DWORD *)(dword_1AD39C + 24));
    DisableClipping_12B65C();
  }
  sub_131B5D(255, 10, 20, 5, 40, 60, 10, 7);
  SetFontStyleOutline_120D79(4, (int)&unk_1840AF);
  if ( byte_1AD593 )
  {
    if ( (uint8_t)byte_1AD593 <= 1u )
    {
      FlicDraw_12A478(133, 191, dword_1AD324);
      strcpy(v5, byte_1AD3A0);
      DecodeMsgPlayer_24D30(v5, (int16_t)sub_FA5C6(), 100);   /* wave 182: 0x10CB72 */
      PrintWrappedTextAltEx_103BC4(0x8Fu, 0xDAu, 350, (int)v5, 2);
    }
    else if ( byte_1AD593 == 2 )
    {
      FlicDraw_12A478(133, 191, dword_1AD324);
      strcpy(v5, byte_1AD334);
      DecodeMsgPlayer_24D30(v5, (int16_t)sub_FA5C6(), 100);   /* wave 182: 0x10CB72 */
      PrintWrappedTextAltEx_103BC4(0x8Fu, 0xD1u, 350, (int)v5, 2);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10BDE6 je epilog funkce */
}
// 183FF1: using guessed type int16_t word_183FF1[];
// 183FF3: using guessed type int16_t word_183FF3[13];
// 18400D: using guessed type int16_t word_18400D[];
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 199934: using guessed type int16_t word_199934;
// 1AD324: using guessed type int dword_1AD324;
// 1AD330: using guessed type int dword_1AD330;
// 1AD398: using guessed type int dword_1AD398;
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD490: using guessed type int16_t word_1AD490;
// 1AD492: using guessed type int16_t word_1AD492;
// 1AD593: using guessed type char byte_1AD593;
// 1AD594: using guessed type char byte_1AD594;
// 1AD595: using guessed type char byte_1AD595;


//----- (0010CBDF) --------------------------------------------------------
int sub_10CBDF( int a1, int16_t *a2)
{
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  *a2 = 0;
  if ( a1 == word_1AD490 )
    return dword_1AD398;
  v4 = dword_1AD330;
  while ( *a2 < word_199934 )
  {
    if ( a1 == *(_WORD *)(v4 + 54) )
      return v4 + 12;
    v4 += 84;
    ++*a2;
  }
  return 0;
}
// 199934: using guessed type int16_t word_199934;
// 1AD330: using guessed type int dword_1AD330;
// 1AD398: using guessed type int dword_1AD398;
// 1AD490: using guessed type int16_t word_1AD490;


//----- (0010CC4D) --------------------------------------------------------
void sub_10CC4D(int16_t *a1)
{
  int16_t *v2; // ecx
  _BYTE v3[16]; // [esp+0h] [ebp-10h] BYREF

  sub_10CFD7(dword_1AD39C);
  v2 = (int16_t *)(intptr_t)*(uint32_t *)(dword_1AD39C + 24);
  AddPictureToBitmap_12F7E6(1, 1, a1, v2);
  if ( word_1AD492 > 1 )
  {
    SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
    itoa(word_1AD492, v3, 10, v2);
    PrintToBitmap_122A6E(8, 4, (int)v3, *(_DWORD *)(dword_1AD39C + 24));
  }
  CancelColonistPick_C0ABC();
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;


//----- (0010CCC5) --------------------------------------------------------
void sub_10CCC5(int a1)
{
  int v1; // esi
  int v2; // edx
  int v3; // edx
  int16_t v4; // cx
  int16_t v5; // bx

  if ( *(_WORD *)(dword_1AD39C + 12) )
  {
    v1 = *(uint16_t *)(dword_1AD39C + 12);
    v2 = *(uint16_t *)(a1 + 12);
    if ( v2 + v1 > 63 )
    {
      LOWORD(v1) = 63 - v2;
      word_1AD492 = *(_WORD *)(dword_1AD39C + 12) - (63 - v2);
    }
    v3 = dword_1AD39C;
    v4 = v1;
    if ( (uint16_t)v1 > *(_WORD *)(dword_1AD39C + 12) )
      v4 = *(_WORD *)(dword_1AD39C + 12);
    if ( v4 )
    {
      *(_WORD *)(a1 + 12) += v4;
      v5 = *(_WORD *)(v3 + 16);
      *(_WORD *)(v3 + 12) -= v4;
      *(_WORD *)(a1 + 16) = v5;
      *(_DWORD *)(a1 + 20) = *(_DWORD *)(v3 + 20);
      sub_10CDD8((_WORD *)a1);
      sub_10CDD8((_WORD *)v3);
    }
    if ( *(_WORD *)(dword_1AD39C + 12) )
      sub_10CC4D((int16_t *)dword_1AD32C);
    else
      sub_24E96(dword_1AD328);
  }
}
// 1AD328: using guessed type int dword_1AD328;
// 1AD32C: using guessed type int dword_1AD32C;
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;


//----- (0010CD65) --------------------------------------------------------
void sub_10CD65(int a1, int16_t *a2)
{
  int v4; // eax
  int16_t v5; // cx
  int v6; // edx
  int16_t v7; // bx

  v4 = dword_1AD39C;
  v5 = word_1AD492;
  v6 = a1;
  if ( (uint16_t)word_1AD492 > *(_WORD *)(a1 + 12) )
    v5 = *(_WORD *)(a1 + 12);
  if ( v5 )
  {
    *(_WORD *)(dword_1AD39C + 12) += v5;
    v7 = *(_WORD *)(a1 + 16);
    *(_WORD *)(v6 + 12) -= v5;
    *(_WORD *)(v4 + 16) = v7;
    *(_DWORD *)(v4 + 20) = *(_DWORD *)(v6 + 20);
    sub_10CDD8((_WORD *)v4);
    sub_10CDD8((_WORD *)v6);
  }
  sub_10CC4D(a2);
}
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;


//----- (0010CDC1) --------------------------------------------------------
int sub_10CDC1(int a1)
{
  return CreateBlankPicture_12D8F5(187, 25, *(_DWORD *)(a1 + 24));
}


//----- (0010CDD8) --------------------------------------------------------
int16_t sub_10CDD8(_WORD *a1)
{
  int16_t v2; // cx
  int16_t v3; // cx
  int v4; // esi
  int v5; // eax
  uint16_t v6; // si
  int16_t result; // ax

  v2 = a1[2] - *a1;
  a1[4] = a1[3] - a1[1] + 1;
  v3 = v2 + 1;
  if ( a1[6] <= 1u )
  {
    result = a1[8];
    a1[9] = result;
    a1[5] = result;
  }
  else
  {
    v4 = (uint16_t)a1[8];
    v5 = (v3 - v4) / ((int16_t)a1[6] - 1);
    if ( (int16_t)v5 > v4 )
      LOWORD(v5) = a1[8];
    if ( (v5 & 0x8000u) != 0 )
      LOWORD(v5) = 0;
    a1[9] = v5;
    v6 = a1[8] + (a1[6] - 1) * a1[9];
    result = v3;
    a1[5] = v6;
    if ( v6 > v3 )
      a1[5] = v3;
  }
  return result;
}


