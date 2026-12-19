#include <stdarg.h>
#include "orion_common.h"

/* graphics and font helpers (0x8E5C5 - 0x909FA) */

//----- (0008E5C5) --------------------------------------------------------
char *BuildColorRamp_8E5C5( unsigned int a1, int a2, int a3)
{
  int v4; // esi
  int v5; // eax
  int v6; // esi
  int v7; // eax
  char v8; // al
  int v9; // esi
  int v10; // eax

  memset(byte_19C31C, 0, 8);
  if ( a1 < 2u )
  {
    v4 = 1;
    byte_19C31C[0] = a2;
    do
    {
      v5 = (int16_t)v4++;
      byte_19C31C[v5] = a3;
    }
    while ( (int16_t)v4 < 8 );
    goto LABEL_21;
  }
  if ( a1 <= 3u )
  {
    v6 = 1;
    byte_19C31C[0] = a2;
    do
    {
      v7 = (int16_t)v6++;
      byte_19C31C[v7] = a3;
    }
    while ( (int16_t)v6 < 8 );
    if ( !byte_199F34 )
    {
      v8 = a3;
      if ( a3 > a2 + 1 )
        v8 = a2 + 1;
      goto LABEL_13;
    }
LABEL_12:
    v8 = byte_199F34;
LABEL_13:
    byte_19C31E = v8;
    goto LABEL_21;
  }
  if ( a1 <= 4u )
  {
    v9 = 1;
    byte_19C31C[0] = a2;
    do
    {
      v10 = (int16_t)v9++;
      byte_19C31C[v10] = a3;
    }
    while ( (int16_t)v9 < 8 );
    if ( !byte_199F34 )
    {
      byte_19C31E = a3 - 1;
      goto LABEL_21;
    }
    goto LABEL_12;
  }
  if ( a1 == 5 )
  {
    byte_19C321 = a3;
    byte_19C31D = a2;
    byte_19C322 = a3;
    byte_19C323 = a3;
    byte_19C31E = a3 - 1;
    byte_19C31F = a3 - 1;
    byte_19C320 = a3 - 1;
  }
LABEL_21:
  byte_199F34 = 0;
  return byte_19C31C;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 199F34: using guessed type char byte_199F34;
// 19C31D: using guessed type char byte_19C31D;
// 19C31E: using guessed type char byte_19C31E;
// 19C31F: using guessed type char byte_19C31F;
// 19C320: using guessed type char byte_19C320;
// 19C321: using guessed type char byte_19C321;
// 19C322: using guessed type char byte_19C322;
// 19C323: using guessed type char byte_19C323;


//----- (0008E6DE) --------------------------------------------------------
/* vlna 89e: `enter 4Ch, 0 / push eax` - ulozene EAX lezi na [ebp-50h] = var_50
   = v8, tedy SPILLNUTY registrovy argument: CISLO, ktere se ma naformatovat
   s oddelovaci tisicu. IDA ho nechala neinicializovane, takze VSECHNY hodnoty
   v pravem panelu herni mapy (penize, potraviny, vyroba, vyzkum) vychazely ze
   smeti - proto "0 BC" i kdyz hra zacina s urcitym obnosem. */
int16_t *sub_8E6DE(int a1)
{
  unsigned int v0; // kr04_4
  int v1; // eax
  unsigned int v2; // ebx
  int16_t v3; // di
  int16_t i; // si
  char v5; // al
  unsigned int v6; // kr08_4
  int v8; // [esp+0h] [ebp-50h]
  char v9[32]; // [esp+4h] [ebp-4Ch] BYREF
  char v10[32]; // [esp+24h] [ebp-2Ch] BYREF
  int v11; // [esp+44h] [ebp-Ch]
  unsigned int v12; // [esp+48h] [ebp-8h]
  char v13; // [esp+4Ch] [ebp-4h]

  v8 = a1;   /* vlna 89e: spillnute EAX */
  v11 = 0;
  v13 = 44;
  if ( language_199CAE == 1 )
    v13 = 32;
  sprintf(v9, "%ld", abs32(v8));
  v0 = strlen(v9) + 1;
  v1 = ((int16_t)(v0 - 1) - 1) / 3;
  LOBYTE(textBuffer_18FF78) = 0;
  v2 = v0 - 1;
  v3 = v1;
  v12 = v1 + v0 - 1;
  if ( (_WORD)v1 )
  {
    for ( i = v1 + v0 - 1; i >= 0; --i )
    {
      if ( i == (_WORD)v12 )
      {
        --v2;
        v10[i] = 0;
      }
      else if ( (int16_t)v11 % 4 || (int16_t)v11 <= 1 || v3 <= 0 )
      {
        v5 = v9[(int16_t)v2--];
        v10[i] = v5;
      }
      else
      {
        --v3;
        v10[i] = v13;
      }
      ++v11;
    }
    strcpy((char *)&textBuffer_18FF78, v10);
  }
  else
  {
    sprintf(&textBuffer_18FF78, v9);
  }
  if ( v8 < 0 )
  {
    v6 = strlen((char *)&textBuffer_18FF78) + 1;
    memmove((char *)&textBuffer_18FF78 + 1, &textBuffer_18FF78, (int16_t)(v6 - 1));
    LOBYTE(textBuffer_18FF78) = 45;
    *((_BYTE *)&textBuffer_18FF78 + (int16_t)(v6 - 1) + 1) = 0;
  }
  return &textBuffer_18FF78;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 199CAE: using guessed type char language_199CAE;


//----- (0008E822) --------------------------------------------------------
int sub_8E822( int a1, int a2, int a3)
{
  memset(byte_19C31C, 0, 8);
  byte_19C31C[0] = a2;
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  switch ( a1 )
  {
    case 0:
      byte_19C31D = a2 + a3 + 1;
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 2;
      byte_19C320 = a2 + a3 + 2;
      byte_19C321 = a2 + a3 + 3;
      byte_19C322 = a2 + a3 + 4;
      goto LABEL_3;
    case 1:
      byte_19C31D = a2 + a3 + 1;
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 2;
      byte_19C320 = a2;
      byte_19C321 = a2 + a3 + 2;
      byte_19C322 = a2 + a3 + 3;
LABEL_3:
      byte_19C323 = a2;
      break;
    case 2:
      byte_19C31D = a2 + a3 + 1;
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 2;
      byte_19C320 = a2;
      goto LABEL_6;
    case 3:
      byte_19C31D = a2;
      byte_19C31E = a2;
      byte_19C31F = a2 + a3 + 1;
      byte_19C320 = a2 + a3 + 2;
LABEL_6:
      byte_19C321 = a2 + a3 + 3;
      byte_19C322 = a2 + a3 + 4;
      byte_19C323 = a2 + a3 + 4;
      break;
    case 4:
    case 5:
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 1;
      byte_19C320 = a2 + a3 + 2;
      byte_19C321 = a2 + a3 + 3;
      byte_19C31D = a2;
      byte_19C322 = a2 + a3 + 4;
      byte_19C323 = a2 + a3 + 4;
      break;
    default:
      break;
  }
  return (int)(intptr_t)&byte_19C31C;   /* wave 181: tail loc_8E6D5 `mov     eax, offset byte_19431C` */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19C31D: using guessed type char byte_19C31D;
// 19C31E: using guessed type char byte_19C31E;
// 19C31F: using guessed type char byte_19C31F;
// 19C320: using guessed type char byte_19C320;
// 19C321: using guessed type char byte_19C321;
// 19C322: using guessed type char byte_19C322;
// 19C323: using guessed type char byte_19C323;


//----- (0008E94D) --------------------------------------------------------
int sub_8E94D(int a1, int a2)
{
  int v4; // edx
  char v5; // ch
  int i; // eax

  v4 = 0;
  v5 = 0;
  for ( i = 0; (int16_t)i < a2 && !v5; ++i )
  {
    if ( ((a1 >> i) & 1) != 0 )
    {
      v5 = 1;
      v4 = i;
    }
  }
  return v4;
}


//----- (0008E98D) --------------------------------------------------------
int16_t sub_8E98D( int a1)
{
  int16_t result; // ax
  uint8_t v2; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = clippingEnabled_1845D8;
  DrawFrame_1297C3(
    SHIWORD(dword_1BBA4A),
    SHIWORD(dword_1BBA4E),
    dword_1BBA4E - HIWORD(dword_1BBA4A) + 1,
    dword_1BBA52 - HIWORD(dword_1BBA4E) + 1,
    1,
    a1);
  DisableClipping_12B65C();
  result = v2;
  clippingEnabled_1845D8 = v2;
  return result;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0008E9EB) --------------------------------------------------------
char sub_8E9EB( int a1, int a2, int16_t *a3, char *a4, int a5)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)a1 < 0x280u && a1 + *a3 <= 639 && (uint16_t)a2 < 0x1E0u && a2 + a3[1] <= 479 )
    return FlicDraw_12A478(a1, a2, (int)a3);
  _wcpp_1_unwind_leave(0, 0, "XY: (%d,%d) [seg len: (%d,%d)]  out of range in %s (#%d)", a1, a2, *a3, a3[1], a4, a5);
  return DebugPause_6497C();
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);


//----- (0008EA70) --------------------------------------------------------
char sub_8EA70( int a1, int a2, int a3, char *a4, int a5)
{
  int16_t v6; // ax
  int v8; // [esp-Ch] [ebp-14h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)a1 < 0x280u
    && a1 + (int16_t)GetStringWidth_12066F(a3) <= 639
    && (uint16_t)a2 < 0x1E0u
    && a2 + GetFontHeight_122259() <= 479 )
  {
    return Print_1212B3(a1, a2, a3);
  }
  v8 = GetFontHeight_122259();
  v6 = GetStringWidth_12066F(a3);
  _wcpp_1_unwind_leave(0, 0, "XY: (%d,%d) [seg len: (%d,%d)]  out of range in %s (#%d)", a1, a2, v6, v8, a4, a5);
  return DebugPause_6497C();
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);


//----- (0008EB08) --------------------------------------------------------
char sub_8EB08( unsigned int a1, unsigned int a2, int a3, char *a4, int a5)
{
  int16_t v6; // ax
  int16_t v7; // ax
  int v9; // [esp-Ch] [ebp-5Eh]
  char *v10; // [esp-8h] [ebp-5Ah]
  _BYTE v11[200]; // [esp+0h] [ebp-52h] BYREF
  char *v12; // [esp+C8h] [ebp+76h]
  int v13; // [esp+CCh] [ebp+7Ah]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v12 = a4;
  itoa(a3, v11, 10, a3);
  if ( a1 < 0x280u )
  {
    v6 = GetStringWidth_12066F((int)v11);
    v13 = (int16_t)a1;
    if ( (int16_t)a1 + v6 <= 639 && a2 < 0x1E0u && (int16_t)a2 + GetFontHeight_122259() <= 479 )
      return PrintNumber_12102B(v13, (int16_t)a2, a3, a3);
  }
  v10 = v12;
  v9 = GetFontHeight_122259();
  v7 = GetStringWidth_12066F((int)v11);
  _wcpp_1_unwind_leave(
    0,
    0,
    "XY: (%d,%d) [seg len: (%d,%d)]  out of range in %s (#%d)",
    (int16_t)a1,
    (int16_t)a2,
    v7,
    v9,
    v10,
    a5);
  return DebugPause_6497C();
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (0008EBBB) --------------------------------------------------------
void sub_8EBBB( int a1)
{
  int16_t v2; // cx
  int v3; // eax
  char *v4; // ebx
  char v5; // dl
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  v2 = fontEffect_1B3E86;
  v3 = 0;
  do
  {
    v4 = &v6[(int16_t)v3];
    v5 = byte_1B3E7C[(int16_t)v3++];
    *v4 = v5;
  }
  while ( (int16_t)v3 < 8 );
  SetFontStyle_120BB5(a1, (int)v6);
  fontEffect_1B3E86 = v2;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E803 je epilog funkce */
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (0008EBFE) --------------------------------------------------------
int sub_8EBFE( int a1)
{
  int v2; // edx
  char *v3; // ebx
  char v4; // al
  int16_t i; // ax
  char v6; // dl
  char v7; // bl
  int v8; // edx
  int v9; // ebx
  int result; // eax
  char v11; // cl
  _BYTE v12[8]; // [esp+0h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    v3 = &v12[(int16_t)v2];
    v4 = byte_1B3E7C[(int16_t)v2++];
    *v3 = v4;
  }
  while ( (int16_t)v2 < 8 );
  for ( i = 1; i < 8; ++i )
  {
    v6 = v12[i] - a1;
    if ( (uint8_t)v12[i] - a1 <= 0 )
      v6 = 0;
    v7 = v6;
    v8 = i;
    v12[v8] = v7;
  }
  v9 = 0;
  do
  {
    result = (int16_t)v9;
    v11 = v12[(int16_t)v9];
    fontColors1_1B3E88[(int16_t)v9++] = v11;
    byte_1B3E7C[result] = v11;
  }
  while ( (int16_t)v9 < 8 );
  return result;
}


//----- (0008EC70) --------------------------------------------------------
void sub_8EC70( int a1, int a2, int a3, int a4,
        int a5, unsigned int a6, unsigned int a7)
{
  int v7; // esi
  int v8; // [esp+0h] [ebp-36h]
  int v9; // [esp+4h] [ebp-32h]
  int16_t v10; // [esp+18h] [ebp-1Eh]
  int16_t v11; // [esp+38h] [ebp+2h]
  int16_t v12; // [esp+40h] [ebp+Ah]
  int v13; // [esp+48h] [ebp+12h]
  int v14; // [esp+4Ch] [ebp+16h]
  int v15; // [esp+50h] [ebp+1Ah]
  int v16; // [esp+54h] [ebp+1Eh]
  int v17; // [esp+58h] [ebp+22h]
  int v18; // [esp+5Ch] [ebp+26h]
  int v19; // [esp+60h] [ebp+2Ah]
  int v20; // [esp+64h] [ebp+2Eh]
  int v21; // [esp+68h] [ebp+32h]
  int v22; // [esp+6Ch] [ebp+36h]
  int v23; // [esp+70h] [ebp+3Ah]
  int v24; // [esp+74h] [ebp+3Eh]
  int16_t v25; // [esp+78h] [ebp+42h]
  int16_t v26; // [esp+7Ch] [ebp+46h]
  int16_t v27; // [esp+80h] [ebp+4Ah]
  int16_t v28; // [esp+84h] [ebp+4Eh]

  v7 = a5;
  SaveWindow_128B49();
  v10 = clippingEnabled_1845D8;
  if ( !(_WORD)a5 )
    v7 = 16;
  if ( (int16_t)v7 * (int16_t)(640 / (int16_t)v7) != 640 || (int16_t)v7 * (int16_t)(480 / (int16_t)v7) != 480 )
    v7 = 16;
  SetWindow_128AB6(a1, a2, a3, a4);
  EnableClipping_12B634();
  v11 = 480 / (int16_t)v7;
  v12 = 640 / (int16_t)v7;
  v20 = 1;
  v26 = 0;
  v19 = 481;
  v22 = -1;
  v21 = 479;
  while ( v26 < v12 )
  {
    DrawLine_134D2D((int16_t)v22, 0, (int16_t)v21, 480, a7);
    DrawLine_134D2D((int16_t)v20, 0, (int16_t)v19, 480, a7);
    DrawLine_134D2D((int16_t)(v7 * v26), 0, (int16_t)(v7 * v26 + 480), 480, a6);
    v20 += v7;
    v19 += v7;
    v22 += v7;
    ++v26;
    v21 += v7;
  }
  v13 = 481;
  v27 = 0;
  v18 = 479;
  while ( v27 < v11 )
  {
    v8 = (int16_t)(v7 * v27);
    DrawLine_134D2D(-1, v8, (int16_t)v18, 480, a7);
    DrawLine_134D2D(1, v8, (int16_t)v13, 480, a7);
    DrawLine_134D2D(0, v8, (int16_t)(480 - v7 * v27), 480, a6);
    v13 -= v7;
    ++v27;
    v18 -= v7;
  }
  v25 = 0;
  v24 = 1;
  v17 = -1;
  while ( v25 < v11 )
  {
    v9 = (int16_t)(v7 * v25);
    DrawLine_134D2D((int16_t)v17, 0, 1, v9, a7);
    DrawLine_134D2D((int16_t)v24, 0, 1, v9, a7);
    DrawLine_134D2D(v9, 0, 0, v9, a6);
    v24 += v7;
    ++v25;
    v17 += v7;
  }
  v28 = 0;
  v15 = 1;
  v23 = -1;
  v16 = 481;
  v14 = 479;
  while ( v28 < v12 )
  {
    DrawLine_134D2D((int16_t)v23, 480, (int16_t)v14, 0, a7);
    DrawLine_134D2D((int16_t)v15, 480, (int16_t)v16, 0, a7);
    DrawLine_134D2D((int16_t)(v7 * v28), 480, (int16_t)(v7 * v28 + 480), 0, a6);
    v15 += v7;
    v16 += v7;
    v23 += v7;
    ++v28;
    v14 += v7;
  }
  RestoreWindow_128B98();
  if ( v10 )
    EnableClipping_12B634();
  else
    DisableClipping_12B65C();
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;


//----- (0008EFE1) --------------------------------------------------------
int sub_8EFE1( unsigned int a1,
        int16_t *a2, int a3,
        int16_t *a4,
        int a5, int a6, int a7,
        char *a8,
        int16_t *a9, int a10)
{
  int16_t *v10; // eax
  int v11; // ebx
  int v12 = 0; // eax
  int result; // eax
  int16_t v14; // [esp+0h] [ebp-10h] BYREF
  int16_t v15; // [esp+4h] [ebp-Ch] BYREF
  int16_t v16; // [esp+8h] [ebp-8h] BYREF
  int16_t v17; // [esp+Ch] [ebp-4h] BYREF

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a10 = (uint8_t)a10;   /* wave 185: the stack byte arg_14 is read as a byte */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  SetFontStyle_120BB5(a1, (int)a4);
  v10 = sub_8F399(*a2, a3, &v17, &v16, &v14, &v15, a8, a10);
  ServiceAudioTick_FE8BE((int)v10, a3, (int)&v17, a4);
  v11 = v14;
  LOWORD(v12) = sub_8FC82(0, 0, v14, v15, 0, (int)a4, a5, 8u, a9);
  ServiceAudioTick_FE8BE(0, 0, v11, a4);
  result = FlicDraw_12A478(a6, a7, (int)a9);
  ++*a2;
  return result;
}


//----- (0008F055) --------------------------------------------------------
int sub_8F055( int a1, int a2, int a3, int a4, unsigned int a5)
{
  int16_t v5; // di
  int16_t v7; // [esp+4h] [ebp-8h]
  uint8_t v8[4]; // [esp+8h] [ebp-4h] BYREF

  v7 = a3;   /* wave 181: v7 saved by the prologue (push ebx) */
  v8[1] = a5 + 1;
  v8[2] = a5 + 2;
  v5 = a1 + 2;
  v8[0] = a5;
  v8[3] = a5 + 3;
  ShadeRectClipped_90006(a1 + 3, a2 + 3, a1 + 2 + v7 - 1, a2 + 2 + a4 - 1);
  return sub_8F0BD(v5, a2 + 2, v7, a4, v8);
}


//----- (0008F0BD) --------------------------------------------------------
int sub_8F0BD( int a1, int a2, int a3, int a4, uint8_t *a5)
{
  int v5; // esi
  int v6; // edi
  int v8; // [esp+0h] [ebp-30h]
  int v9; // [esp+4h] [ebp-2Ch]
  int v10; // [esp+8h] [ebp-28h]
  int16_t v11; // [esp+Ch] [ebp-24h]
  int v12; // [esp+14h] [ebp-1Ch]
  int16_t v13; // [esp+1Ch] [ebp-14h]
  uint8_t v15; // [esp+24h] [ebp-Ch]
  uint8_t v16; // [esp+28h] [ebp-8h]
  uint8_t v17; // [esp+2Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v17 = *a5;
  v16 = a5[1];
  v15 = a5[2];
  v13 = a3 + a1;
  v11 = a5[3];
  v9 = (int16_t)(a3 + a1);
  v10 = a1;
  DrawLine_134D2D(a1, a2, (int16_t)(a3 + a1), a2, v11);
  v5 = (int16_t)(a2 + 1);
  DrawLine_134D2D(v9, a2, v9, (int16_t)(a4 + a2), v11);
  v6 = (int16_t)(v13 - 1);
  v12 = (int16_t)(a1 + 1);
  DrawLine_134D2D(v12, v5, v6, v5, v15);
  v8 = (int16_t)(a4 + a2 - 1);
  DrawLine_134D2D(v6, v5, v6, v8, v15);
  DrawLine_134D2D(v10, v5, v10, (int16_t)(a4 + a2), v17);
  DrawLine_134D2D(v10, (int16_t)(a4 + a2), v9, (int16_t)(a4 + a2), v17);
  DrawLine_134D2D(v12, v5, v12, v8, v16);
  return DrawLine_134D2D(v12, v8, v6, v8, v16);
}


//----- (0008F1C4) --------------------------------------------------------
void BeginScreen_8F1C4(void (*a1)(int, int), _BYTE *a2, int a3)
{
  int v3; // eax
  int v4; // eax

  sub_1172D4();
  *a2 = 1;
  ClearPaletteChanged_131922(0, 255);
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  FadeOut_C5BB9();
  LoadPalette_1205E6(a3, 0, 255);
  MarkPaletteChanged_1318D4(0, 255);
  ApplyPaletteChanges_131F7B();
  SetPaletteDarkness_132C80(100);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  v3 = SetPageOff_124D41();
  a1(v3, 1);
  ClearPaletteChanged_131922(0, 255);
  if ( byte_199F38 )
  {
    SetFadeStart_C5B94(0);
    v4 = SetPaletteDarkness_132C80(0);
  }
  else
  {
    FadeIn_C5C44();
  }
  TogglePagesWithAudio_1077D(v4, 0, 0, 0);
  byte_199F38 = 0;
  sub_1172FC();
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 199F38: using guessed type char byte_199F38;


//----- (0008F26E) --------------------------------------------------------
int FadeOutAndClear_8F26E(int16_t *a1)
{
  int v1 = 0; // eax

  FadeOut_C5BB9();
  SetPageOff_124D41();
  LOBYTE(v1) = Fill_128C32(0, 0, 639, 479, 0);
  return TogglePagesWithAudio_1077D(0, 0, 639, a1);
}


//----- (0008F299) --------------------------------------------------------
int sub_8F299( int a1, int16_t *a2)
{
  int v3 = 0; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  sub_124B65();
  FadeOut_C5BB9();
  SetPageOff_124D41();
  LOBYTE(v3) = Fill_128C32(0, 0, 639, 479, 0);
  TogglePagesWithAudio_1077D(0, 0, 639, a2);
  return LoadPalette_1205E6(a1, 0, 255);
}


//----- (0008F2DC) --------------------------------------------------------
int sub_8F2DC(int a1, int a2, int a3, int a4, int a5, _WORD *a6)
{
  int result; // eax
  int i; // edx
  int v9; // ebx
  int16_t v10; // [esp+0h] [ebp-Ch]
  int16_t v11; // [esp+8h] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v11 = *a6;
  for ( result = a2; result < a4; ++result )
  {
    for ( i = v10; i < a3; ++i )
    {
      v9 = i + result * v11;
      *((_BYTE *)a6 + v9 + 16) = a5;
    }
  }
  return result;
}


//----- (0008F328) --------------------------------------------------------
void sub_8F328( int a1, int a2, int a3, int a4, int a5, _WORD *a6)
{
  int i; // edx
  int j; // eax
  int16_t v9; // [esp+8h] [ebp-Ch]
  int16_t v10; // [esp+Ch] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v10 = *a6;
  v9 = a6[1];
  for ( i = 0; i < v9; ++i )
  {
    for ( j = 0; j < v10; ++j )
    {
      if ( j < a1 || j > a3 || i < a2 || i > a4 )
        *((_BYTE *)a6 + j + i * v10 + 16) = a5;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F322 je epilog funkce */
}


//----- (0008F399) --------------------------------------------------------
int16_t *sub_8F399( int a1, int a2,
        int16_t *a3,
        _WORD *a4,
        int16_t *a5,
        int16_t *a6,
        char *a7, int a8)
{
  int16_t v8; // dx
  int16_t v9; // di
  int v10; // eax
  int16_t v11; // ax
  int v12; // eax
  int16_t v13; // dx
  int16_t *result; // eax
  int16_t v17; // [esp+8h] [ebp-8h]

  a8 = (int8_t)a8;   /* wave 185: the stack byte arg_C is read as a byte */
  v8 = GetStringWidth_12066F((int)a7);
  v17 = v8;
  strlen(a7);
  v9 = GetFontHeight_122259();
  if ( v8 >= a2 )
  {
    if ( a8 )
      a1 = a2 - 1;
    v12 = (10 * v8 / a2 + 9) / 10;
    *a3 = v12 * a1;
    if ( (int16_t)(v12 * a1) > v8 )
      *a3 = v8;
    v13 = v12 + *a3;
    *a5 = v13;
    if ( v13 > v17 )
      goto LABEL_16;
  }
  else
  {
    *a3 = 0;
    *a5 = 0;
    if ( !(a1 % ((10 * a2 / v8 + 9) / 10)) || a8 )
    {
      v10 = 10 * a1 * v8 / a2 / 10;
      *a3 = v10;
      if ( (int16_t)v10 > v8 )
        *a3 = v8;
      v11 = a8 ? v8 : *a3 + 1;
      *a5 = v11;
      if ( *a5 > v8 )
LABEL_16:
        *a5 = v17;
    }
  }
  *a4 = 0;
  result = a6;
  *a6 = v9;
  return result;
}


//----- (0008F4BA) --------------------------------------------------------
int16_t sub_8F4BA(_WORD *a1, _WORD *a2, _WORD *a3)
{
  int16_t result; // ax

  *a2 = *a1;
  result = a1[1];
  *a3 = result;
  return result;
}


//----- (0008F4CA) --------------------------------------------------------
int16_t *sub_8F4CA( int a1, int a2, int16_t *a3, _WORD *a4, int16_t *a5, int16_t *a6, char *a7)
{
  int16_t v7; // si
  int v8; // edx
  int16_t v9; // cx
  int16_t v10; // ax
  int16_t *result; // eax

  v7 = GetStringWidth_12066F((int)a7);
  strlen(a7);
  v8 = (10 * v7 / a2 + 9) / 10;
  v9 = GetFontHeight_122259();
  *a3 = v8 * a1;
  if ( v7 < (int16_t)(v8 * a1) )
    *a3 = v7;
  v10 = v8 + *a3;
  *a5 = v10;
  if ( v10 > v7 )
    *a5 = v7;
  *a4 = 0;
  result = a6;
  *a6 = v9;
  return result;
}


//----- (0008F548) --------------------------------------------------------
void sub_8F548(char *a1, char *a2, char *a3, int a4)
{
  int64_t v4; // rax
  int16_t v5; // cx
  int16_t v6; // si
  char *v7; // edi
  unsigned int v8; // eax
  _BYTE v12[44]; // [esp+10h] [ebp-54h] BYREF
  char v13[16]; // [esp+3Ch] [ebp-28h] BYREF
  char v14[16]; // [esp+4Ch] [ebp-18h] BYREF
  unsigned int v15; // [esp+5Ch] [ebp-8h]
  char v16; // [esp+60h] [ebp-4h]

  v4 = sprintf(a1, "%s.%s", a2, a3);
  v16 = 0;
  v15 = -2;
  v5 = 0;
  sprintf(v14, "%s.*", (char *)HIDWORD(v4));
  do
  {
    v6 = 0;
    sprintf(v14, "%s%2d.%s", a2, v5, a3);
    while ( v6 < 16 && v14[v6] )
    {
      if ( v14[v6] == 32 )
        v14[v6] = 48;
      ++v6;
    }
    if ( unknown_libname_1(v14, 0, v12) )
    {
      v7 = a1;
      v16 = 1;
LABEL_12:
      strcpy(v7, v14);
      goto LABEL_13;
    }
    v8 = sub_8F76D((int)v14);   /* wave 184: 8F5DD result */
    if ( v8 < v15 )
    {
      v7 = v13;
      v15 = v8;
      goto LABEL_12;
    }
LABEL_13:
    ++v5;
  }
  while ( !v16 && v5 < a4 );
  if ( !v16 )
    strcpy(a1, v13);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 139A4C: using guessed type int unknown_libname_1(_DWORD, _DWORD, _DWORD);


//----- (0008F625) --------------------------------------------------------
int GetFontCurrentColors_8F625(int a1)
{
  int result; // eax
  char *v3; // ebx
  char v4; // dl

  result = 0;
  do
  {
    v3 = (char *)(a1 + (int16_t)result);
    v4 = byte_1B3E7C[(int16_t)result++];
    *v3 = v4;
  }
  while ( (int16_t)result < 8 );
  return result;
}


//----- (0008F645) --------------------------------------------------------
int16_t GetFontCharSpacing_8F645()
{
  return fontCharSpacing_1B3EA6;
}
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;


//----- (0008F64C) --------------------------------------------------------
int16_t GetFontStyle_8F64C()
{
  return HIWORD(fontIndex_1B61E4);
}
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (0008F653) --------------------------------------------------------
void sub_8F653(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v6; // esi
  int v7; // ecx
  int v8; // eax
  int v9; // edx
  int v10; // ebx
  int v11; // eax
  int16_t v12; // dx
  int v13; // ecx
  _DWORD v14[5]; // [esp+0h] [ebp-1Ch]
  int v15; // [esp+14h] [ebp-8h]
  int v16; // [esp+18h] [ebp-4h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v6 = (int16_t)a1;
  v15 = a3 - a1 + 1;
  v16 = a4 - a2 + 1;
  v7 = (a5 - (int16_t)a1) * (a5 - (int16_t)a1);
  v14[4] = a6;
  v8 = (int16_t)a2;
  v9 = (a6 - (int16_t)a2) * (a6 - (int16_t)a2);
  v14[0] = v7 + v9;
  v10 = (a5 - ((int16_t)v15 + v6)) * (a5 - ((int16_t)v15 + v6));
  v11 = (a6 - ((int16_t)v16 + v8)) * (a6 - ((int16_t)v16 + v8));
  v14[1] = v10 + v9;
  v12 = 0;
  v14[2] = v11 + v7;
  v14[3] = v11 + v10;
  v13 = -999999;
  while ( 1 )
  {
    if ( v13 < v14[v12] )
      v13 = v14[v12];
    if ( ++v12 >= 4 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F322 je epilog funkce */
  }
}


//----- (0008F6DF) --------------------------------------------------------
char CopyHString_8F6DF( unsigned int a1, char *a2)
{
  char result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  strcpy(a2, GetHString_7A990(a1));
  return result;
}


//----- (0008F6F8) --------------------------------------------------------
char *CopyColorRamp_8F6F8( unsigned int a1, int a2, int a3, char *a4)
{
  char *result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  result = BuildColorRamp_8E5C5(a1, a2, a3);
  qmemcpy(a4, result, 8u);
  return result;
}


//----- (0008F72D) --------------------------------------------------------
int16_t GetFileDateTimeParts_8F72D(int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7)
{
  int *v7; // eax
  int16_t result; // ax

  v7 = GetFileDateTime_111660(a1);
  *a4 = *((_WORD *)v7 + 10);
  *a2 = *((_WORD *)v7 + 8);
  *a3 = *((_WORD *)v7 + 6);
  *a5 = *((_WORD *)v7 + 4);
  *a6 = *((_WORD *)v7 + 2);
  result = *(_WORD *)v7;
  *a7 = result;
  return result;
}


//----- (0008F76D) --------------------------------------------------------
/* wave 184: written from asm 8F76D-8F7D2 - the file time from GetFileDateTime_111660 in seconds
   (year since 1980, month, day, hour, minute, second; the low words of the tm fields) */
int sub_8F76D(int a1)
{
  int *v1 = GetFileDateTime_111660(a1);

  return ((int16_t)v1[5] - 1980) * 31536000
       + (int16_t)v1[4] * 2678400
       + (int16_t)v1[3] * 86400
       + (int16_t)v1[2] * 3600
       + (int16_t)v1[1] * 60
       + (int16_t)v1[0];
}


//----- (0008F7D7) --------------------------------------------------------
void ClearScreen_8F7D7()
{
  /* wave 184: 8F7DA jmp 8F276 */
  SetPageOff_124D41();
  TogglePagesWithAudio_1077D(Fill_128C32(0, 0, 639, 479, 0), 0, 639, 0);
}


//----- (0008F7DF) --------------------------------------------------------
void sub_8F7DF( int a1)
{
  int v2; // edx
  char *v3; // ebx
  char v4; // al
  int16_t v5; // ax
  int v6; // edx
  char v7; // bl
  int v8; // edx
  int v9; // ebx
  int v10; // eax
  char v11; // cl
  _BYTE v12[8]; // [esp+0h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    v3 = &v12[(int16_t)v2];
    v4 = byte_1B3E7C[(int16_t)v2++];
    *v3 = v4;
  }
  while ( (int16_t)v2 < 8 );
  v5 = 1;
  while ( 1 )
  {
    v6 = (uint8_t)v12[v5] + a1;
    if ( v6 >= 255 )
      LOBYTE(v6) = -1;
    v7 = v6;
    v8 = v5++;
    v12[v8] = v7;
    if ( v5 >= 8 )
    {
      v9 = 0;
      do
      {
        v10 = (int16_t)v9;
        v11 = v12[(int16_t)v9];
        fontColors1_1B3E88[(int16_t)v9++] = v11;
        byte_1B3E7C[v10] = v11;
      }
      while ( (int16_t)v9 < 8 );
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8EC6A je epilog funkce */
    }
  }
}


//----- (0008F855) --------------------------------------------------------
int16_t sub_8F855()
{
  int16_t result; // ax

  if ( (uint8_t)byte_19C324 >= 0x10u )
    byte_19C324 = 0;
  result = SetMouseList_123E6C((int)&unk_182248 + 12 * ((int)(uint8_t)byte_19C324 >> 2), 1);
  ++byte_19C324;
  return result;
}
// 19C324: using guessed type char byte_19C324;


//----- (0008F8DC) --------------------------------------------------------
char sub_8F8DC( unsigned int a1)
{
  char v1; // ah
  _BOOL1 v2; // zf

  v1 = 0;
  if ( a1 < 0x55u )
  {
    if ( a1 < 0x45u )
    {
      if ( a1 != 65 )
        goto LABEL_20;
      goto LABEL_19;
    }
    if ( a1 > 0x45u )
    {
      if ( a1 < 0x49u )
        goto LABEL_20;
      if ( a1 > 0x49u )
      {
        v2 = a1 == 79;
        goto LABEL_8;
      }
    }
LABEL_19:
    v1 = 1;
    goto LABEL_20;
  }
  if ( a1 <= 0x55u )
    goto LABEL_19;
  if ( a1 < 0x69u )
  {
    if ( a1 < 0x61u )
      goto LABEL_20;
    if ( a1 <= 0x61u )
      goto LABEL_19;
    v2 = a1 == 101;
  }
  else
  {
    if ( a1 <= 0x69u )
      goto LABEL_19;
    if ( a1 < 0x6Fu )
      goto LABEL_20;
    if ( a1 <= 0x6Fu )
      goto LABEL_19;
    v2 = a1 == 117;
  }
LABEL_8:
  if ( v2 )
    goto LABEL_19;
LABEL_20:
  if ( language_199CAE == 2 )
  {
    if ( a1 < 0x3Du )
    {
      if ( a1 < 0x23u || a1 > 0x24u && a1 != 38 )
        return v1;
      return 1;
    }
    if ( a1 <= 0x3Eu )
      return 1;
    if ( a1 < 0x5Du )
    {
      if ( a1 != 91 )
        return v1;
      return 1;
    }
    if ( a1 <= 0x5Du )
      return 1;
    if ( a1 >= 0x7Bu )
    {
      if ( a1 > 0x7Du )
        return v1;
      return 1;
    }
  }
  return v1;
}
// 199CAE: using guessed type char language_199CAE;


//----- (0008F950) --------------------------------------------------------
int16_t sub_8F950(int a1, unsigned int a2, int a3)
{
  int16_t i; // dx
  _BYTE *v5; // eax
  int v6; // ecx
  int16_t result; // ax

  for ( i = 1; ; ++i )
  {
    result = a2;
    if ( i >= a2 )
      break;
    v5 = (_BYTE *)(a1 + i);
    v6 = (uint8_t)*v5 + a3;
    if ( v6 >= 0 )
    {
      if ( v6 <= 255 )
        *v5 += a3;
      else
        *v5 = -1;
    }
    else
    {
      *v5 = 0;
    }
  }
  return result;
}


//----- (0008F99A) --------------------------------------------------------
void sub_8F99A(char *a1, char *a2)
{
  char v3; // al
  char *v4; // edi
  char *v5; // edi
  char v6; // al
  char *v7; // edi
  char *v8; // edi
  char *v9; // [esp-4h] [ebp-44h] BYREF
  char v10[20]; // [esp+0h] [ebp-40h] BYREF
  char v11[20]; // [esp+14h] [ebp-2Ch] BYREF
  char v12[8]; // [esp+28h] [ebp-18h] BYREF
  char v13; // [esp+30h] [ebp-10h] BYREF
  char v14; // [esp+31h] [ebp-Fh]
  char v15; // [esp+32h] [ebp-Eh]
  char *v16; // [esp+38h] [ebp-8h]
  int v17; // [esp+3Ch] [ebp-4h]

  v16 = a2;
  v17 = 0;
  strcpy(v12, ".LOG");
  StrUpper_132F5C((int)a2);
  do
  {
    v9 = v10;
    strcpy(v10, v16);
    itoa((int16_t)v17, &v13, 10, a1);
    if ( (int16_t)v17 < 10 )
    {
      v3 = v13;
      v15 = 0;
      v13 = 48;
      v14 = v3;
    }
    /* vlna 73: puvodne `v9 = v10; v4 = (char *)&v9 + 3;` -
       v asm lezi v9 tesne pred bufferem v10, takze &v9+4 je
       v10[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
       8 B, takze &v9+3 miri DOVNITR ukazatele. */
    v4 = (char *)v10;
    while ( *v4 )
      ++v4;
    strcpy(v4, &v13);
    /* vlna 73: puvodne `v9 = v10; v5 = (char *)&v9 + 3;` -
       v asm lezi v9 tesne pred bufferem v10, takze &v9+4 je
       v10[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
       8 B, takze &v9+3 miri DOVNITR ukazatele. */
    v5 = (char *)v10;
    while ( *v5 )
      ++v5;
    strcpy(v5, v12);
    v9 = v11;
    strcpy(v11, v10);
    FindMoxSetPath_1114D7(v11, v10);
    if ( strcmp(v11, v10) )
      goto LABEL_11;
    ++v17;
  }
  while ( (int16_t)v17 <= 99 );
  v17 = 99;
LABEL_11:
  HIBYTE(v9) = HIBYTE(a1);
  strcpy(a1, v16);
  itoa((int16_t)v17, &v13, 10, a1);
  if ( (int16_t)v17 < 10 )
  {
    v6 = v13;
    v15 = 0;
    v13 = 48;
    v14 = v6;
  }
  v9 = a1;
  v7 = a1 - 1;
  do
    ++v7;
  while ( *v7 );
  strcpy(v7, &v13);
  v8 = v9 - 1;
  do
    ++v8;
  while ( *v8 );
  strcpy(v8, aDat);
  StrUpper_132F5C((int)a1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E987 je epilog funkce */
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);


//----- (0008FACF) --------------------------------------------------------
int sub_8FACF( int a1, int a2)
{
  int v2; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1 / (int16_t)a2;
  if ( a1 % (int16_t)a2 > 0 )
    ++v2;
  return a2 * v2;
}


//----- (0008FAF6) --------------------------------------------------------
_BOOL1 sub_8FAF6( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a8 = (int16_t)a8;   /* wave 185: the stack word arg_C is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  return (a1 >= a5 && a1 <= a7 || a3 >= a5 && a3 <= a7 || a1 <= a5 && a3 >= a5 || a1 <= a7 && a3 >= a7)
      && (a2 >= a6 && a2 <= a8 || a4 >= a6 && a4 <= a8 || a2 <= a6 && a4 >= a6 || a2 <= a8 && a4 >= a8);
}


//----- (0008FB65) --------------------------------------------------------
int sub_8FB65( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return a1 * a2 / 30;
}


//----- (0008FB79) --------------------------------------------------------
void sub_8FB79()
{
  int v0; // ebx
  char *v1; // edi
  int v2; // edx
  char *v3; // ecx
  int v4; // [esp-10h] [ebp-30h]
  int v5; // [esp-8h] [ebp-28h]
  _DWORD v6[8]; // [esp+0h] [ebp-20h]

  v0 = 1;
  v1 = (char *)LbxLoad_126ABD((int)aDisplayLbx, 0);
  v6[0] = v1;
  v2 = 0;
  _wcpp_1_unwind_leave(0, 0, "0> %s", v1);
  while ( 1 )
  {
    while ( v1[(int16_t)v2] )
      ++v2;
    while ( 1 )
    {
      v3 = &v1[(int16_t)v2];
      if ( *v3 )
        break;
      ++v2;
    }
    v5 = (int16_t)v0;
    v4 = (int16_t)v0++;
    v6[v5] = v3;
    _wcpp_1_unwind_leave(0, v4, "%d> %s", v5, &v1[(int16_t)v2]);
    if ( (int16_t)v0 >= 8 )
    {
      DebugPause_6497C();
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E803 je epilog funkce */
    }
  }
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);


//----- (0008FBEF) --------------------------------------------------------
void sub_8FBEF(char *a1, char *a2)
{
  unsigned int v3; // kr04_4
  int16_t v4; // si
  unsigned int v5; // kr08_4
  int16_t i; // ax
  _BOOL1 j; // cl
  char *v8; // edi
  int16_t v9; // [esp+8h] [ebp-Ch]

  v3 = strlen(a1) + 1;
  v4 = 0;
  v5 = strlen(a2) + 1;
  for ( i = 0; i < (int16_t)(v3 - 1); ++i )
  {
    v9 = 0;
    for ( j = 0; v9 < (int16_t)(v5 - 1) && !j; j = a1[i] == a2[v9++] )
      ;
    if ( !j )
    {
      v8 = (char *)&a1[v4++];
      *v8 = a1[i];
    }
  }
  a1[v4] = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E987 je epilog funkce */
}


//----- (0008FC82) --------------------------------------------------------
int16_t sub_8FC82(
        int a1, int a2,
        int a3, int a4, int a5,
        int a6,
        int a7, unsigned int a8,
        int16_t *a9)
{
  int16_t result; // ax
  int16_t v11; // bx
  int16_t i; // dx
  int16_t v13; // [esp+0h] [ebp-1Ch]
  int16_t v14; // [esp+4h] [ebp-18h]
  _WORD *v15; // [esp+Ch] [ebp-10h]
  int16_t v16; // [esp+14h] [ebp-8h]
  char v17; // [esp+18h] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v13 = a3;   /* wave 181: v13 saved by the prologue (push ebx) */
  v14 = a1;   /* wave 181: v14 saved by the prologue (push eax) */
  v16 = *a9;
  result = a9[1];
  if ( a5 )
  {
    v14 = 0;
    a4 = a9[1];
    a2 = 0;
    v13 = *a9;
  }
  v11 = a2;
  v15 = a9 + 8;
  while ( v11 < a4 )
  {
    for ( result = v14; result < v13; ++result )
    {
      v17 = *((_BYTE *)v15 + v11 * v16 + result);
      for ( i = 0; i < a8; ++i )
      {
        if ( v17 == *(_BYTE *)(i + a6) )
        {
          v17 = *(_BYTE *)(i + a7);
          *((_BYTE *)v15 + v11 * v16 + result) = v17;
        }
      }
    }
    ++v11;
  }
  return result;
}


//----- (0008FD21) --------------------------------------------------------
char *sub_8FD21(char *a1, int a2, int a3)
{
  char *result; // eax
  unsigned int v6; // kr04_4
  int16_t i; // dx

  result = 0;
  v6 = strlen(a1) + 1;
  for ( i = 0; i < (int16_t)(v6 - 1); ++i )
  {
    result = (char *)&a1[i];
    if ( *result == a2 )
      *result = a3;
  }
  return result;
}


//----- (0008FD56) --------------------------------------------------------
void RestoreWindowAndClipping_8FD56( int a1)
{
  RestoreWindow_128B98();
  if ( a1 )
    EnableClipping_12B634();
  else
    DisableClipping_12B65C();
}


//----- (0008FD71) --------------------------------------------------------
int16_t SaveWindowAndClipping_8FD71(_WORD *a1)
{
  int16_t result; // ax

  SaveWindow_128B49();
  result = clippingEnabled_1845D8;
  *a1 = clippingEnabled_1845D8;
  return result;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;


//----- (0008FD84) --------------------------------------------------------
int sub_8FD84( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return ((int16_t)(10 * a1 / 3) + 5) / 10;
}


//----- (0008FDA1) --------------------------------------------------------
void FitFontToWidth_8FDA1(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int16_t v8; // [esp+0h] [ebp-8h]
  char v9; // [esp+4h] [ebp-4h]

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v9 = 0;
  v8 = a4;
  if ( a5 == -1 )
    a5 = 0;
  while ( 1 )
  {
    SetFontStyle_120BB5(a3, a2);
    SetFontCharSpacing_120E8C(a4);
    fontEffect_1B3E86 = a5;
    if ( (int16_t)GetStringWidth_12066F(a1) < a6 || (--a4, a4 < 1) && (--a3, a4 = v8, a3 < a7) )
      v9 = 1;
    // vlna 58: `JUMPOUT` je NO-OP, takze tahle smycka NIKDY neskoncila a
    // hra pri HALL OF FAME zamrzla (hlidac ji nachytal presne tady).
    // `loc_8F542` je jen sdileny epilog - viz tools/jumpout_report.txt.
    if ( v9 )
      return;
  }
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (0008FE0A) --------------------------------------------------------
int sub_8FE0A(int a1)
{
  int v2; // ebx
  int result; // eax
  char v4; // cl

  v2 = 0;
  do
  {
    result = (int16_t)v2;
    v4 = *(_BYTE *)(a1 + (int16_t)v2);
    fontColors1_1B3E88[(int16_t)v2++] = v4;
    byte_1B3E7C[result] = v4;
  }
  while ( (int16_t)v2 < 8 );
  return result;
}


//----- (0008FE2E) --------------------------------------------------------
int16_t ResetFontCharSpacing_8FE2E()
{
  int16_t result; // ax

  result = word_1B43B8[SHIWORD(fontIndex_1B61E4)];
  fontCharSpacing_1B3EA6 = result;
  return result;
}
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (0008FE44) --------------------------------------------------------
int sub_8FE44(int a1, int a2)
{
  if ( a2 <= 0 )
    return 0;
  else
    return (1000 * a1 / a2 + 5) / 10;
}


//----- (0008FE65) --------------------------------------------------------
unsigned int sub_8FE65(char *a1, const char *a2)
{
  char *v2; // eax

  v2 = strstr(a1, a2);   /* wave 182: 0x8FE6A strstr_(eax = a1, edx = a2) */
  if ( v2 )
    return (unsigned int)(v2 - a1);
  else
    return strlen(a1);
}


//----- (0008FE88) --------------------------------------------------------
void sub_8FE88(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int16_t *a8)
{
  int16_t i; // bx
  int16_t j; // ax
  int16_t v10; // [esp+4h] [ebp-1Ch]
  int16_t v11; // [esp+8h] [ebp-18h]
  _WORD *v12; // [esp+10h] [ebp-10h]
  int16_t v13; // [esp+14h] [ebp-Ch]
  char v14; // [esp+18h] [ebp-8h]
  char v15; // [esp+1Ch] [ebp-4h]

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_1C (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_20 (word ptr): read as a word */
  v10 = a3;   /* wave 181: v10 saved by the prologue (push ebx) */
  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  v13 = *a8;
  v12 = a8 + 8;
  while ( a2 < a4 )
  {
    for ( i = v11; i < v10; ++i )
    {
      v14 = 0;
      v15 = *((_BYTE *)v12 + v13 * a2 + i);
      for ( j = 0; j < a7 && !v14; ++j )
      {
        if ( v15 == *(_BYTE *)(j + a5) )
        {
          v14 = 1;
          *((_BYTE *)v12 + v13 * a2 + i) = *(_BYTE *)(j + a6);
        }
      }
    }
    ++a2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F4B4 je epilog funkce */
}


//----- (0008FF08) --------------------------------------------------------
void sub_8FF08( int a1, int a2, int a3, int a4, int a5, int a6, int16_t *a7)
{
  int16_t i; // cx
  _BYTE *v10; // eax
  int16_t v11; // [esp+Ch] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a6 = (int8_t)a6;   /* wave 185: the stack byte arg_4 is read as a byte */
  v11 = *a7;
  if ( a5 )
  {
    a4 = a7[1];
    a1 = 0;
    a2 = 0;
    a3 = *a7;
  }
  while ( a2 < a4 )
  {
    for ( i = a1; i < a3; ++i )
    {
      v10 = (char *)a7 + v11 * a2 + i + 16;
      if ( *v10 )
        *v10 += a6;
    }
    ++a2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F542 je epilog funkce */
}


//----- (0008FF7E) --------------------------------------------------------
void sub_8FF7E( int a1, int a2, int a3, int a4, int a5, int a6, unsigned int a7, unsigned int a8,
        int16_t *a9)
{
  int16_t i; // cx
  int16_t j; // bx
  uint8_t *v13; // eax
  uint8_t v14; // dl
  int16_t v15; // [esp+Ch] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a6 = (int8_t)a6;   /* wave 185: the stack byte arg_4 is read as a byte */
  v15 = *a9;
  if ( a5 )
  {
    a3 = *a9;
    a4 = a9[1];
    a1 = 0;
    a2 = 0;
  }
  for ( i = a2; i < a4; ++i )
  {
    for ( j = a1; j < a3; ++j )
    {
      v13 = (uint8_t *)a9 + j + i * v15 + 16;
      v14 = *v13;
      if ( *v13 >= a7 && v14 < a8 )
        *v13 = a6 + v14;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8FD1B je epilog funkce */
}


//----- (00090006) --------------------------------------------------------
char ShadeRectClipped_90006( int a1, int a2, int a3, int a4)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( a1 < SHIWORD(dword_1BBA4A) )
      a1 = HIWORD(dword_1BBA4A);
    if ( a2 < SHIWORD(dword_1BBA4E) )
      a2 = HIWORD(dword_1BBA4E);
    if ( a3 > (int16_t)dword_1BBA4E )
      a3 = dword_1BBA4E;
    if ( a4 > (int16_t)dword_1BBA52 )
      a4 = dword_1BBA52;
  }
  return RemapRect_12991D(a1, a2, a3, a4, 0);
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00090089) --------------------------------------------------------
int sub_90089( int a1, int a2, int a3, int a4)
{
  int16_t v5; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v5 = GetStringWidth_12066F(a4);
  return sub_900CE((int16_t)(a1 - v5 / 2), a2, a3, a4);
}


//----- (000900CE) --------------------------------------------------------
int sub_900CE(int a1, int a2, int a3, int a4)
{
  int16_t v4; // di
  int v5; // edx
  char *v6; // esi
  char v7; // al
  int v8; // eax
  int v9; // edx
  int v10; // esi
  int v11; // eax
  char v12; // bl
  int v13; // esi
  int v14; // eax
  char v15; // bl
  _BYTE v17[8]; // [esp+0h] [ebp-28h] BYREF
  _BYTE v18[8]; // [esp+8h] [ebp-20h] BYREF
  _BYTE *v19; // [esp+10h] [ebp-18h]
  _BYTE *v20; // [esp+14h] [ebp-14h]
  _BYTE *v21; // [esp+18h] [ebp-10h]
  int v22; // [esp+1Ch] [ebp-Ch]
  int v23; // [esp+20h] [ebp-8h]
  int v24; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = a1;
  v22 = a2;
  v23 = a1 + 1;
  v24 = a2 + 1;
  v5 = 0;
  v21 = v18;
  do
  {
    v6 = &v21[(int16_t)v5];
    v7 = byte_1B3E7C[(int16_t)v5++];
    *v6 = v7;
  }
  while ( (int16_t)v5 < 8 );
  v17[0] = v18[0];
  v8 = 1;
  do
  {
    v9 = (int16_t)v8++;
    v17[v9] = a3;
  }
  while ( (int16_t)v8 < 8 );
  v19 = v17;
  v10 = 0;
  do
  {
    v11 = (int16_t)v10;
    v12 = v17[(int16_t)v10];
    fontColors1_1B3E88[(int16_t)v10++] = v12;
    byte_1B3E7C[v11] = v12;
  }
  while ( (int16_t)v10 < 8 );
  Print_1212B3(v23, v24, a4);
  v20 = v18;
  v13 = 0;
  do
  {
    v14 = (int16_t)v13;
    v15 = v18[(int16_t)v13];
    fontColors1_1B3E88[(int16_t)v13++] = v15;
    byte_1B3E7C[v14] = v15;
  }
  while ( (int16_t)v13 < 8 );
  return Print_1212B3(v4, v22, a4);
}


//----- (00090184) --------------------------------------------------------
void sub_90184( int a1, int a2, int a3, int a4, unsigned int a5, unsigned int a6, unsigned int a7)
{
  int16_t v7; // di
  int v8; // edx
  int16_t v9; // ax
  int16_t v10; // [esp+0h] [ebp-10h]
  int16_t v11; // [esp+4h] [ebp-Ch]
  int16_t v12; // [esp+8h] [ebp-8h]
  int16_t i; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  v7 = a3;
  v11 = a4;
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( a1 < SHIWORD(dword_1BBA4A) )
      v10 = HIWORD(dword_1BBA4A);
    if ( a2 < SHIWORD(dword_1BBA4E) )
      a2 = HIWORD(dword_1BBA4E);
    if ( a3 > (int16_t)dword_1BBA4E )
      v7 = dword_1BBA4E;
    if ( a4 > (int16_t)dword_1BBA52 )
      v11 = dword_1BBA52;
  }
  v12 = 0;
  for ( i = a2; i < v11 + 1; ++i )
  {
    v8 = v12 % 3;
    if ( v8 )
    {
      if ( v8 == 1 )
        v9 = a6;
      else
        v9 = a7;
    }
    else
    {
      v9 = a5;
    }
    DrawLine_134D2D(v10, i, v7, i, v9);
    ++v12;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F542 je epilog funkce */
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0009023B) --------------------------------------------------------
int16_t sub_9023B( int a1, int a2, int a3, int a4, int a5, int a6,
        int a7,
        int a8, int a9,
        _WORD *a10,
        int a11,
        _WORD *a12)
{
  int16_t i; // di
  int16_t v13; // ax
  int64_t v15; // [esp-Ch] [ebp-24h]
  int v17; // [esp+10h] [ebp-8h] BYREF
  int v18; // [esp+14h] [ebp-4h] BYREF

  a9 = (int16_t)a9;   /* wave 185: the stack word arg_10 is read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_14 (word ptr): read as a word */
  SetWindow_128AB6(a5 + a1, a6 + a2, a5 + a1 + a3, (int16_t)(a6 + a2 + a4));
  if ( currentScreen_199A08 == 1 )
    *a10 = -1000;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    sub_911D5(i, a1, a2, a3, a4, a5, a6, a9, &v18, &v17);
    if ( a9 )
      v13 = AddHiddenField_11438B(v18 - 3, v17 - 3, v18 + 8, v17 + 9, &unk_179A78, 41);
    else
      v13 = AddHiddenField_11438B(v18, v17, v18 + 5, v17 + 5, &unk_179A78, 41);
    *(_WORD *)(a11 + 2 * i) = v13;
  }
  if ( currentScreen_199A08 == 1 )
  {
    HIDWORD(v15) = &word_19996A;
    LODWORD(v15) = &word_199968;
    *a12 = sub_114DCA(a5 + a1, a6 + a2, 1, 1, a3, a4, v15, 0);
  }
  return ResetWindow_128BE7();
}
// 199968: using guessed type int16_t word_199968;
// 19996A: using guessed type int16_t word_19996A;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (00090371) --------------------------------------------------------
void sub_90371( int a1, int a2, int a3, int a4, int a5, int a6,
        int a7,
        int a8, int a9,
        int a10)
{
  int16_t i; // di
  int16_t v11; // ax
  int v13; // [esp+10h] [ebp-8h] BYREF
  int v14; // [esp+14h] [ebp-4h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a9 = (int16_t)a9;   /* wave 185: the stack word arg_10 is read as a word */
  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_10 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_14 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_18 (word ptr): read as a word */
  for ( i = 0; i < numStars_19999A; ++i )
  {
    sub_911D5(i, a1, a2, a3, a4, a5, a6, a9, &v13, &v14);
    if ( a9 )
      v11 = AddHiddenField_11438B(v13 - 3, v14 - 3, v13 + 8, v14 + 9, &unk_179A78, 41);
    else
      v11 = AddHiddenField_11438B(v13, v14, v13 + 5, v14 + 5, &unk_179A78, 41);
    *(_WORD *)(a10 + 2 * i) = v11;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9042A je epilog funkce */
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00090430) --------------------------------------------------------
void sub_90430()
{
  int16_t i; // bx
  int16_t v1; // ax

  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  for ( i = 0; i < 5; ++i )
  {
    sub_9086B(word_1992E8[i]);
    if ( !word_1992E8[i] && word_192FDE[0] > word_1992C0[0] )
      sub_A4F58();
    if ( word_1992E8[i] == 2 && word_193016 > word_1992C4 )
    {
      v1 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
      if ( v1 == -1 )
        ResetMapFields_91A40();
      else
        sub_6FF08(v1, word_192FDC[34] == 0);   /* 904D9 setz dl - word_193020 */
    }
  }
  ResetWindow_128BE7();
  DisableClipping_12B65C();
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 193016: using guessed type int16_t word_193016;
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992C4: using guessed type int16_t word_1992C4;
// 1992E8: using guessed type int16_t word_1992E8[5];
// 1999B8: using guessed type int16_t word_1999B8;


//----- (000904FD) --------------------------------------------------------
int16_t sub_904FD( int a1)
{
  int16_t v1; // di
  int16_t v2; // si
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = word_193038;
  v2 = word_19303A;
  if ( a1 )
    word_193040 = (uint16_t)AddButtonField_1151B0(
                                      word_193048 + word_193038 + 245,
                                      word_19303A + word_19304A + 234,
                                      (int)&unk_179A78,
                                      (_WORD *)dword_1930BC,
                                      &unk_179A78,
                                      41);
  word_19303E = AddHiddenField_11438B(v1 + 1, v2 + 1, v1 + word_193044, v2 + word_193046, &unk_179A78, 0);
  word_193042 = -1000;
  result = word_193016 > word_1992C4;
  if ( word_193016 > word_1992C4 )
    return sub_905B8(3);
  return result;
}
// 193016: using guessed type int16_t word_193016;
// 193038: using guessed type int16_t word_193038;
// 19303A: using guessed type int16_t word_19303A;
// 19303E: using guessed type int16_t word_19303E;
// 193040: using guessed type int16_t word_193040;
// 193042: using guessed type int16_t word_193042;
// 193044: using guessed type int16_t word_193044;
// 193046: using guessed type int16_t word_193046;
// 193048: using guessed type int16_t word_193048;
// 19304A: using guessed type int16_t word_19304A;
// 1930BC: using guessed type int dword_1930BC;
// 1992C4: using guessed type int16_t word_1992C4;


//----- (000905B8) --------------------------------------------------------
int sub_905B8( int a1)
{
  int v1; // esi
  int16_t v2; // dx
  int result; // eax
  int16_t v4; // [esp+0h] [ebp-10h] BYREF
  int16_t v5; // [esp+4h] [ebp-Ch] BYREF
  int16_t v6; // [esp+8h] [ebp-8h] BYREF
  int16_t v7; // [esp+Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  sub_91776(a1, &v5, &v6, &v7, &v4);
  v2 = AddHiddenField_11438B(v5, v6, v7, v4, &unk_179A78, 0);
  result = 28 * v1;
  word_192FEE[14 * v1] = v2;
  return result;
}
// 192FEE: using guessed type int16_t word_192FEE[];


//----- (00090605) --------------------------------------------------------
int sub_90605( int a1, int a2)
{
  int v3; // eax
  int v4; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 14 * a1;
  v4 = 0;
  if ( a2 == word_192FEA[v3]
    || a2 == word_192FEE[v3]
    || a1 == word_192FF8 && a2 == word_19997A
    || a1 == word_193014 && (a2 == word_199A00 || a2 == word_199982) )
  {
    return 1;
  }
  return v4;
}
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEE: using guessed type int16_t word_192FEE[];
// 192FF8: using guessed type int16_t word_192FF8;
// 193014: using guessed type int16_t word_193014;
// 19997A: using guessed type int16_t word_19997A;
// 199982: using guessed type int16_t word_199982;
// 199A00: using guessed type int16_t word_199A00;


//----- (00090658) --------------------------------------------------------
int sub_90658()
{
  return DrawFrame_1297C3(word_1906C8[6 * word_19990E] + 4, word_1906CA[6 * word_19990E] + 2, 11, 11, 1, 141);
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 19990E: using guessed type int16_t word_19990E;


//----- (0009068F) --------------------------------------------------------
int sub_9068F()
{
  return DrawFrame_1297C3(
           10 * (1000 * (int16_t)stars_19306C[selectedStar_199960].x / mapScaleMax_1999A0) / 1659 + 10,
           10 * (1000 * (int16_t)stars_19306C[selectedStar_199960].y / mapScaleMax_1999A0) / 2197 + 47,
           11,
           12,
           1,
           113);
}
// 19306C: using guessed type int stars_19306C;
// 199960: using guessed type int16_t selectedStar_199960;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (0009070A) --------------------------------------------------------
int sub_9070A( int a1, int a2, int a3, int a4)
{
  int16_t v5; // [esp-4h] [ebp-10h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( word_19C540 == word_19C53E )
    v5 = (uint8_t)byte_19C548 + 110;
  else
    v5 = 30;
  return DrawFrame_1297C3(
           a1 + 306 + 10 * (1000 * (int16_t)stars_19306C[word_19C53E].x / mapScaleMax_1999A0) / a3 - 5,
           a2 + 235 + 10 * (1000 * (int16_t)stars_19306C[word_19C53E].y / mapScaleMax_1999A0) / a4 - 5,
           11,
           12,
           1,
           v5);
}
// 19306C: using guessed type int stars_19306C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C540: using guessed type int16_t word_19C540;
// 19C548: using guessed type char byte_19C548;


//----- (000907CE) --------------------------------------------------------
void sub_907CE()
{
  int v0; // ebx
  int v1; // ecx
  int v2; // ebx

  /* wave 184: 9082E jmp 906EA */
  v0 = ((uint8_t*)stars_19306C) + 113 * selectedStar_199960;
  v1 = 1000 * *(int16_t *)(v0 + 15) / mapScaleMax_1999A0;
  v2 = 1000 * *(int16_t *)(v0 + 17) / mapScaleMax_1999A0;
  DrawFrame_1297C3((int16_t)(10 * v1 / 1591 + 306 - 5), (int16_t)(10 * v2 / 2366 + 235 - 5), 11, 12, 1, 113);
}
// 19306C: using guessed type int stars_19306C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (00090833) --------------------------------------------------------
int sub_90833( int a1)
{
  int v2; // ebx
  int16_t v3; // cx
  int i; // eax

  v2 = 255;
  v3 = 0;
  for ( i = 0; (int16_t)i < 5 && !v3; ++i )
  {
    if ( a1 == word_1992E8[(int16_t)i] )
    {
      v3 = 1;
      v2 = i;
    }
  }
  return v2;
}
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (0009086B) --------------------------------------------------------
int16_t sub_9086B( int a1)
{
  int v2; // eax
  int v3; // edx
  int v4; // edx
  int v5; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 28 * a1;
  /* vlna 156: word_192FEC uz je adresa pole, & se zahazuje */
  *(int16_t *)((char *)word_192FEC + v2) = -1000;
  *(int16_t *)((char *)word_192FEA + v2) = -1000;
  *(int16_t *)((char *)word_192FEE + v2) = -1000;
  if ( a1 )
  {
    if ( a1 == 1 )
    {
      word_19997A = -1000;
      LOWORD(v2) = 0;
      while ( (int16_t)v2 < numStars_19999A )
      {
        v4 = (int16_t)v2;
        LOWORD(v2) = v2 + 1;
        word_190178[v4] = -1000;
      }
    }
    else if ( a1 == 2 )
    {
      word_19994E = -1000;
      word_199950 = -1000;
      word_199A00 = -1000;
      word_193024 = -1000;
      word_193022 = -1000;
      LOWORD(v2) = word_193016 > word_1992C4;
      if ( word_193016 > word_1992C4 )
      {
        LOWORD(v2) = 0;
        while ( (int16_t)v2 < word_199BB8 )
        {
          v5 = 9 * (int16_t)v2;
          LOWORD(v2) = v2 + 1;
          *(int16_t *)((char *)&word_197FC1 + v5) = -1000;
        }
      }
    }
  }
  else
  {
    LOWORD(v2) = 0;
    do
    {
      v3 = (int16_t)v2;
      LOWORD(v2) = v2 + 1;
      word_1992D4[v3] = -1000;
    }
    while ( (int16_t)v2 < 5 );
  }
  return v2;
}
// 190178: using guessed type int16_t word_190178[72];
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEC: using guessed type int16_t word_192FEC;
// 192FEE: using guessed type int16_t word_192FEE[];
// 193016: using guessed type int16_t word_193016;
// 193022: using guessed type int16_t word_193022;
// 193024: using guessed type int16_t word_193024;
// 197FC1: using guessed type int16_t word_197FC1;
// 1992C4: using guessed type int16_t word_1992C4;
// 1992D4: using guessed type int16_t word_1992D4[10];
// 19994E: using guessed type int16_t word_19994E;
// 199950: using guessed type int16_t word_199950;
// 19997A: using guessed type int16_t word_19997A;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A00: using guessed type int16_t word_199A00;
// 199BB8: using guessed type int16_t word_199BB8;


//----- (00090945) --------------------------------------------------------
void sub_90945( int a1, int a2)
{
  int v4; // ebx
  int v5; // ecx
  _BOOL2 v6; // ax
  int v7; // [esp-20h] [ebp-24h]
  int v8; // [esp-8h] [ebp-Ch]
  int v9; // [esp-4h] [ebp-8h]
  int v10; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 0;
  do
  {
    v10 = (int16_t)v4;
    v5 = word_1992E8[(int16_t)v4];
    v9 = word_192FEE[14 * v5];
    v8 = word_192FEC[14 * v5];
    v6 = sub_918D5(word_1992E8[(int16_t)v4]);
    v7 = (int16_t)a2;
    ++v4;
    ++a2;
    _wcpp_1_unwind_leave(
      a1,
      v7,
      "(%d) Order: %d  Flag: %d  Sel: %d  Canc: %d  Whole: %d",
      v10,
      v5,
      word_192FDE[14 * v5],
      v6,
      v8,
      v9);
  }
  while ( (int16_t)v4 < 5 );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x909A9 je epilog funkce */
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FEC: using guessed type int16_t word_192FEC[];
// 192FEE: using guessed type int16_t word_192FEE[];
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (000909AF) --------------------------------------------------------
int sub_909AF()
{
  int result; // eax

  if ( selectedStar_199960 > -1 )
    sub_9068F();
  result = word_19990E;
  if ( word_19990E > -1 )
  {
    result = sub_78ABA(word_19990E);
    if ( (int16_t)result > -1 && (_WORD)result != word_1999D8 )
      return sub_90658();
  }
  return result;
}
// 19990E: using guessed type int16_t word_19990E;
// 199960: using guessed type int16_t selectedStar_199960;
// 1999D8: using guessed type int16_t word_1999D8;


//----- (000909FA) --------------------------------------------------------
int sub_909FA( int a1, int a2, int a3, int a4)
{
  int result; // eax
  int v5; // eax
  int16_t v6; // ax
  int16_t v7; // bx
  int16_t v8; // dx
  int v9; // eax
  int16_t v10; // si
  int v11; // eax
  uint16_t v12; // ax
  char *v13; // eax
  char *v14; // esi
  int v15; // [esp-Ch] [ebp-58h]
  int v16; // [esp-8h] [ebp-54h]
  int v17; // [esp-4h] [ebp-50h]
  char v21[40]; // [esp+10h] [ebp-3Ch] BYREF
  char v22[8]; // [esp+38h] [ebp-14h] BYREF
  int v23; // [esp+40h] [ebp-Ch]
  int v24; // [esp+44h] [ebp-8h]
  _BOOL1 v25; // [esp+48h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_40 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_44 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_48 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_4C (word ptr): read as a word */
  v25 = sub_941BB();
  result = selectedStar_199960;
  if ( selectedStar_199960 > -1 )
  {
    v5 = ((uint8_t*)stars_19306C) + 113 * selectedStar_199960;
    v24 = 466;
    v23 = 418;
    if ( *(char *)(v5 + 20) <= -1 || *(char *)(v5 + 20) >= 8 )
    {
      v7 = 38;
      v8 = 33;
    }
    else
    {
      v6 = (uint8_t)byte_10010[players_197F98[*(char *)(v5 + 20)].color];
      if ( v6 == 32 )
      {
        v7 = 22;
        v8 = 8;
      }
      else
      {
        v7 = v6 + 5;
        v8 = v6 + 1;
      }
    }
    CopyColorRamp_8F6F8(3u, v8, v7, v22);
    sub_907CE();
    SetFontStyle_120BB5(3, (int)v22);
    if ( IsStarExploredBy_79E32(currentPlayer_19999C, selectedStar_199960) || IsPlayerOmniscient_79E06(currentPlayer_19999C) || StarHasContactedColony_78F4B(selectedStar_199960) )
    {
      v9 = ((uint8_t*)stars_19306C) + 113 * selectedStar_199960;
      v10 = *(char *)(currentPlayer_19999C + v9 + 66);
      if ( *(char *)(currentPlayer_19999C + v9 + 66) != -1 && HasColonyAtStar_79D1C(currentPlayer_19999C, selectedStar_199960) )
      {
        v11 = leaders_1930DC + 59 * v10;
        if ( *(char *)(v11 + 55) <= 0 )
        {
          sprintf(
            v21,
            "%s (%s)",
            (char *)(((uint8_t*)stars_19306C) + 113 * selectedStar_199960),
            (char *)(leaders_1930DC + 59 * v10));
        }
        else
        {
          v17 = *(char *)(v11 + 55);
          v16 = leaders_1930DC + 59 * v10;
          v15 = ((uint8_t*)stars_19306C) + 113 * selectedStar_199960;
          if ( *(_BYTE *)(v11 + 55) == 1 )
            v12 = 146;
          else
            v12 = 147;
          v13 = GetHString_7A990(v12);
          sprintf(v21, v13, v15, v16, v17);
        }
        goto LABEL_22;
      }
      v14 = (char *)(113 * selectedStar_199960 + ((uint8_t*)stars_19306C));
    }
    else
    {
      v14 = GetHString_7A990(0x94u);
    }
    strcpy(v21, v14);
LABEL_22:
    FitFontToWidth_8FDA1((int)v21, (int)v22, 3, 2, 0, 203, 1);
    result = PrintCentered_1210FD(v24, v23, (int)v21);
  }
  if ( !v25 )
  {
    result = word_19C53E;
    if ( word_19C53E > -1 )
      return sub_9070A(a1, a2, a3, a4);
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199960: using guessed type int16_t selectedStar_199960;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C53E: using guessed type int16_t word_19C53E;


