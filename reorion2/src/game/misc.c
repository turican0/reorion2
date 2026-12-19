#include <stdarg.h>
#include "orion_common.h"

/* small helpers, fades (0xC5560 - 0xC5C85) */

//----- (000C5560) --------------------------------------------------------
int16_t CountPlayerColonies_C5560( int a1)
{
  int16_t v2; // si
  int16_t i; // dx
  type_colony *v5; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  if ( byte_183198 )
    return word_1A0694[a1];
  for ( i = 0; i < numColonies_199996; ++i )
  {
    v5 = &colonies_192B18[i];
    if ( (int8_t)v5->owner == a1 && !(int8_t)v5->isOutpost )
      ++v2;
  }
  return v2;
}
// 183198: using guessed type char byte_183198;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;
// 1A0694: using guessed type int16_t word_1A0694[8];


//----- (000C56BB) --------------------------------------------------------
void sub_C56BB()
{
  int16_t v0; // cx
  int v1; // edi
  int v2; // esi

  v0 = CountPlayerColonies_C5560(currentPlayer_19999C);
  sub_C2685(6, &word_18315A, &word_18315C);
  if ( v0 < 6 )
  {
    Fill_128C32(449, 75, 457, 239, 80);
  }
  else
  {
    v1 = (int16_t)(164 * word_18315A / v0 + 75);
    v2 = (int16_t)(164 * (word_18315A + 6) / v0 + 75);
    Fill_128C32(449, v1, 457, v2, 229);
    DrawLine_134D2D(449, v1, 457, v1, 230);
    DrawLine_134D2D(449, v1, 449, v2, 230);
    DrawLine_134D2D(457, v1, 457, v2, 228);
    DrawLine_134D2D(449, v2, 457, v2, 228);
    PutPixel_12972D(449, 75, 80);
    PutPixel_12972D(457, 75, 80);
    PutPixel_12972D(449, 239, 80);
    PutPixel_12972D(457, 239, 80);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC56B5 je epilog funkce */
}
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C5800) --------------------------------------------------------
void sub_C5800()
{
  int v0; // ebx
  int v1; // eax
  int16_t i; // bx
  int v3; // eax
  int16_t v4; // dx
  int16_t v5; // ax

  SetColonyShadowFont_BAEFE();
  if ( redrawBackground_182ACA )
  {
    byte_182976 = 1;
    CallStoredFunction_107C2(&dword_1A08F0);
    byte_182976 = 0;
    redrawBackground_182ACA = 1;
    dword_183188 = LbxCacheLoad_127C27((int)aColpupsLbx, 16, lbxCachePool_193174);
    FlicDraw_12A478(0, 0, dword_183188);
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    word_1A08C0[v1] = -1;
  }
  while ( (int16_t)v0 < 6 );
  sub_C2685(6, &word_18315A, &word_18315C);
  for ( i = 0; i < 6; ++i )
  {
    v3 = *(int16_t *)(2 * (i + word_18315A) + dword_1A08B0);
    if ( v3 != -1 )
      sub_C5426(v3, i);
  }
  sub_C56BB();
  v4 = GetMouseY_123AE7();
  v5 = GetMouseX_123ABA();
  sub_B9B49(v5, v4);
}
// 182976: using guessed type char byte_182976;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 18315A: using guessed type int16_t word_18315A;
// 18315C: using guessed type int16_t word_18315C;
// 183188: using guessed type int dword_183188;
// 193174: using guessed type int lbxCachePool_193174;
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)
// 1A08C0: using guessed type int16_t word_1A08C0[12];
// 1A08F0: using guessed type int (*dword_1A08F0)(void);


//----- (000C58D1) --------------------------------------------------------
int sub_C58D1()
{
  int v0; // ebx
  int16_t i; // dx
  type_colony *v2; // eax
  int v3; // eax
  int result; // eax
  int v5; // edx

  v0 = 0;
  for ( i = 0; i < numColonies_199996; ++i )
  {
    v2 = &colonies_192B18[i];
    if ( (int8_t)v2->owner == currentPlayer_19999C && !(int8_t)v2->isOutpost )
    {
      v3 = (int16_t)v0++;
      *(_WORD *)(dword_1A08B0 + 2 * v3) = i;
    }
  }
  for ( result = v0; (int16_t)result < 250; ++result )
  {
    v5 = (int16_t)result;
    *(_WORD *)(dword_1A08B0 + 2 * v5) = -1;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)


//----- (000C5934) --------------------------------------------------------
int sub_C5934(int a1, int a2, int a3)
{
  int v3; // ecx
  unsigned int v4; // eax
  int v5; // eax
  int v6; // edx
  int v7; // eax
  unsigned int v8; // eax
  _BYTE v9[500]; // [esp+0h] [ebp-1F4h] BYREF
  _DWORD savedregs[6]; // [esp+1F4h] [ebp+0h] BYREF

  redrawBackground_182ACA = 1;
  dword_1A08B0 = (uint8_t *)v9;   /* vlna 89: byl (int) - orez adresy zasobniku */
  qmemcpy(v9, &word_C5102, sizeof(v9));
  v3 = 0;
  sub_C58D1();
  SetFontStyleShadow_120CCB(1, (int)&unk_182C2E);
  GetAutoFunction_107AF(&dword_1A08F0);
  DeactivateAutoFunction_119281();
  AssignAutoFunction_1191CA((int)sub_C5800, 1);
  sub_CDB4E();
  sub_C5800();
  sub_124C08();
  ClearFields_11C2F0();
  v4 = sub_C534E();
  v5 = TogglePagesWithAudio_1077D(v4, 1, a3, (int16_t *)savedregs);
  v6 = -1;
  while ( 1 )
  {
    v7 = GetInput_1171AB(v5, v6, a3, v3);
    v3 = v7;
    if ( (_WORD)v7 == word_1A06A8 )
    {
      sub_C42B4(6);
    }
    else if ( (_WORD)v7 != word_1A06AA || (a3 = (int)(intptr_t)dword_1A08B0, *(int16_t *)(dword_1A08B0 + 2 * word_18315A + 12) == -1) )
    {
      a3 = 0;
      do
      {
        if ( (_WORD)v7 == word_1A08E4[(int16_t)a3] )
          LOWORD(v6) = word_1A08C0[(int16_t)a3];
        ++a3;
      }
      while ( (int16_t)a3 < 6 );
    }
    else
    {
      sub_C4302(6);
    }
    if ( word_19994C )
    {
      redrawBackground_182ACA = 1;
      word_19994C = 0;
      sub_CDB4E();
    }
    sub_C5800();
    ClearFields_11C2F0();
    v8 = sub_C534E();
    TogglePagesWithAudio_1077D(v8, v6, a3, (int16_t *)savedregs);
    if ( (_WORD)v3 != word_1A06A6 )
    {
      v5 = (int16_t)v6;
      if ( (int16_t)v6 == -1 )
        continue;
    }
    ClearFields_11C2F0();
    DeactivateHelpList_1196F7();
    DeactivateAutoFunction_119281();
    SetAutoFunction_107BA((int *)&dword_1A08F0);
    return v6;   /* wave 184: C5A7D mov eax, edx */
  }
}
// C5102: using guessed type int16_t word_C5102;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 18315A: using guessed type int16_t word_18315A;
// 19994C: using guessed type int16_t word_19994C;
// 1A06A6: using guessed type int16_t word_1A06A6;
// 1A06A8: using guessed type int16_t word_1A06A8;
// 1A06AA: using guessed type int16_t word_1A06AA;
// 1A08B0: vlna 89: uint8_t *dword_1A08B0 (byl int - orez adresy)
// 1A08C0: using guessed type int16_t word_1A08C0[12];
// 1A08E4: using guessed type int16_t word_1A08E4[];
// 1A08F0: using guessed type int (*dword_1A08F0)(void);


//----- (000C5A84) --------------------------------------------------------
char WordArrayContains_C5A84( int a1, int a2, unsigned int a3)
{
  uint16_t i; // ax

  for ( i = 0; i < a3; ++i )
  {
    if ( a1 == *(_WORD *)(a2 + 2 * i) )
      return 1;
  }
  return 0;
}


//----- (000C5AA7) --------------------------------------------------------
int WordArrayIndexOf_C5AA7( int a1, int a2, unsigned int a3)
{
  int result; // eax

  for ( result = 0; (uint16_t)result < a3; ++result )
  {
    if ( a1 == *(_WORD *)(a2 + 2 * (uint16_t)result) )
      return result;
  }
  return -1;
}


//----- (000C5AC8) --------------------------------------------------------
/* vlna 89: v asm je to VARIADICKA cdecl funkce - volajici uklizi 6 az 7
   argumentu (`add esp, 18h` / `add esp, 1Ch`) a promenna cast se predava
   `vsprintf`. IDA z cele promenne casti udelala JEDEN parametr `int a4`,
   takze volajici v DrawEmpireSummary_C26F4 mely `(char)&unk_179E03` - adresu retezce
   ORIZNUTOU NA JEDEN BAJT - a `vsprintf` pak cetl `%s` ze smeti (pad uvnitr
   ucrtbased). Prepsano na skutecne `...` + va_start/va_end. */
char FormatString_C5AC8(char *a1, int a2, const char *a3, ...)
{
  char v4;
  char *v5; // eax
  char *v6; // eax
  char v8[1000]; // [esp+0h] [ebp-3ECh] BYREF
  va_list ap;

  a2 = (int16_t)a2;   /* wave 185: the stack word arg_4 is read as a word */
  v4 = 0;
  if ( a2 >= 0 )
  {
    va_start(ap, a3);
    if ( (unsigned int)vsprintf(v8, a3, ap) > 0x3E8 )
    {
      va_end(ap);
      v5 = (char *)GetEString_CDF5C(408);
      ExitWithMessage_126487(v5, (int)a3);
    }
    else
    {
      va_end(ap);
    }
    if ( a2 )
    {
      v6 = (char *)GetEString_CDF5C(71);
      v4 = (char)sprintf(a1, v6, a1, 13, v8);
    }
    else
    {
      strcpy(a1, v8);
    }
  }
  return v4;
}


//----- (000C5B64) --------------------------------------------------------
void sub_C5B64( unsigned int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 < 2u )
  {
    if ( !a1 )
      sub_124B65();
  }
  else if ( a1 <= 2u )
  {
    sub_124C9B();
  }
  else if ( a1 == 3 )
  {
    sub_124C08();
  }
}


//----- (000C5B85) --------------------------------------------------------
char SetFadeStep_C5B85( int result)
{
  fadeStep_18319D = result;
  return result;
}
// 18319D: using guessed type char fadeStep_18319D;


//----- (000C5B94) --------------------------------------------------------
int16_t SetFadeStart_C5B94( int result)
{
  fadeStart_18319C = result;
  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( !result )
    return SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  return result;
}
// 18319C: using guessed type char fadeStart_18319C;


//----- (000C5BB0) --------------------------------------------------------
int16_t GetFadeStart_C5BB0()
{
  return (uint8_t)fadeStart_18319C;
}
// 18319C: using guessed type char fadeStart_18319C;


//----- (000C5BB9) --------------------------------------------------------
void FadeOut_C5BB9()
{
  char v0; // bl
  int16_t i; // dx
  int v2; // eax
  int v3; // eax

  IsMemPoolReady_110B5C();
  v0 = 0;
  if ( !fadeStart_18319C )
  {
    sub_124B65();
    for ( i = (uint8_t)fadeStart_18319C; i <= 100; i += (uint8_t)fadeStep_18319D )
    {
      v2 = SetPaletteDarkness_132C80(i);
      fadeStart_18319C = i;
      ServiceAudioTick_FE8BE(v2, 0, 0, 0);
      v0 = 1;
    }
    if ( v0 )
    {
      SetPageBack_124D7A();
      Fill_128C32(0, 0, 639, 479, 0);
      CopyBackToOff_124E36();
      v3 = ClearPaletteChanged_131922(0, 255);
      TogglePagesWithAudio_1077D(v3, 0, 0, 0);
    }
    sub_124C08();
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 18319C: using guessed type char fadeStart_18319C;
// 18319D: using guessed type char fadeStep_18319D;


//----- (000C5C44) --------------------------------------------------------
void FadeIn_C5C44()
{
  int16_t i; // dx
  int v1; // eax

  if ( fadeStart_18319C )
  {
    sub_124B65();
    for ( i = (uint8_t)fadeStart_18319C; i >= 0; i -= Hook150_CodeByte(0xC5C72, 10) )
    {
      v1 = SetPaletteDarkness_132C80(i);
      fadeStart_18319C = i;
      ServiceAudioTick_FE8BE(v1, 0, 0, 0);
    }
  }
  sub_124C08();
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 18319C: using guessed type char fadeStart_18319C;


//----- (000C5C7F) --------------------------------------------------------
char sub_C5C7F( int result)
{
  byte_18319E = result;
  return result;
}
// 18319E: using guessed type char byte_18319E;


//----- (000C5C85) --------------------------------------------------------
char sub_C5C85()
{
  _BOOL1 v1; // zf
  int v2; // eax

  if ( !byte_18319E )
  {
    if ( (uint16_t)currentScreen_199A08 < 0x14u )
    {
      if ( currentScreen_199A08 == 1 )
      {
        if ( lastScreen_199F19 == 25 )
          goto LABEL_13;
        v1 = lastScreen_199F19 == 33;
LABEL_10:
        if ( !v1 )
        {
          v2 = 1;
          return v2 != 0;
        }
LABEL_13:
        v2 = 0;
        return v2 != 0;
      }
    }
    else
    {
      if ( (uint16_t)currentScreen_199A08 <= 0x14u )
        return lastScreen_199F19 != 25;
      if ( (uint16_t)currentScreen_199A08 >= 0x19u )
      {
        if ( (uint16_t)currentScreen_199A08 > 0x19u )
          return 1;
        if ( lastScreen_199F19 == 1 || lastScreen_199F19 == 33 )
          goto LABEL_13;
        v1 = lastScreen_199F19 == 20;
        goto LABEL_10;
      }
    }
  }
  return 1;
}
// 18319E: using guessed type char byte_18319E;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F19: using guessed type char lastScreen_199F19;


