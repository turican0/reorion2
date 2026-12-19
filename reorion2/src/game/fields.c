#include <stdarg.h>
#include "orion_common.h"

/* input fields, auto functions, help lists, list menus (0x113E65 - 0x120526) */

// PORT: `*(int *)((char *)&dword_1B3E0A + 2) >> 16` reads numFields_1B3E0E (the original read across the
// two adjacent globals; the port does not keep their order, so it uses the global itself)

//----- (00113E65) --------------------------------------------------------
int16_t GetFieldCount_113E65()
{
  return numFields_1B3E0E;
}
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00113E92) --------------------------------------------------------
void sub_113E92()
{
  word_1844B0 = 1;
}
// 1844B0: using guessed type int16_t word_1844B0;


//----- (00113EE2) --------------------------------------------------------
void sub_113EE2()
{
  LOWORD(off_1844B2) = 1;
}
// 1844B2: using guessed type _UNKNOWN *off_1844B2;


//----- (00113F0A) --------------------------------------------------------
void sub_113F0A()
{
  LOWORD(off_1844B2) = 0;
}
// 1844B2: using guessed type _UNKNOWN *off_1844B2;


//----- (00113F32) --------------------------------------------------------
int16_t sub_113F32()
{
  return word_1844DE;
}
// 1844DE: using guessed type int16_t word_1844DE;


//----- (00113F5F) --------------------------------------------------------
int16_t sub_113F5F()
{
  return word_1844E0;
}
// 1844E0: using guessed type int16_t word_1844E0;


//----- (00113F8C) --------------------------------------------------------
int16_t sub_113F8C()
{
  return word_1844A6;
}
// 1844A6: using guessed type int16_t word_1844A6;


//----- (00113FB9) --------------------------------------------------------
int GetFieldUnderMouse_113FB9()
{
  int v1; // [esp+4h] [ebp-2Ch]
  int v2; // [esp+8h] [ebp-28h]
  int16_t v3; // [esp+Ch] [ebp-24h]
  int16_t v4; // [esp+10h] [ebp-20h]
  int i; // [esp+14h] [ebp-1Ch]
  int v6; // [esp+18h] [ebp-18h]

  v3 = GetMouseX_123ABA();
  v4 = GetMouseY_123AE7();
  v6 = 0;
  FindMouseRegion_123EA7();
  LOWORD(dword_1B3E14) = sub_123FFB();
  for ( i = 1; (int16_t)i < numFields_1B3E0E; ++i )
  {
    if ( ((int16_t)dword_1B3E14) + v3 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i)
      && ((int16_t)dword_1B3E14) + v3 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 4)
      && ((int16_t)dword_1B3E14) + v4 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 2)
      && ((int16_t)dword_1B3E14) + v4 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 6) )
    {
      if ( *(int *)((char *)fields_184480 + 55 * (int16_t)i + 6) >> 16 != 14 )
        return i;
      v2 = v3 - (*(int *)((char *)fields_184480 + 55 * (int16_t)i + 22) >> 16);
      v1 = v4 - (*(int *)((char *)fields_184480 + 55 * (int16_t)i + 26) >> 16);
      if ( v1 * v1 + v2 * v2 <= *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)i + 32) )
        return i;
    }
  }
  return v6;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;
// 1B3E14: using guessed type int dword_1B3E14;


//----- (00114177) --------------------------------------------------------
char *GetHoverField_114177()
{
  char *v0; // eax
  int v1; // ebx
  int v2; // edx
  int v4; // [esp+Ch] [ebp-18h]

  GetMouseX_123ABA();
  GetMouseY_123AE7();
  FindMouseRegion_123EA7();
  LOWORD(dword_1B3E14) = sub_123FFB();
  v4 = GetFieldUnderMouse_113FB9();
  if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 6) >> 16 == 9 )
  {
    *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v4 + 32) = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v4 + 28);
    v0 = (char *)fields_184480 + 55 * (int16_t)v4;
    LOWORD(v0) = *((_WORD *)v0 + 12);
    return v0;
  }
  else if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 6) >> 16 != 10
         || *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v4 + 18) )
  {
    if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 6) >> 16 == 12
      && (dword_18448E >> 16 == -1 || *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 12) )
    {
      v1 = *(int16_t *)((char *)fields_184480 + 55 * (int16_t)v4);
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v4 + 36) = (GetMouseX_123ABA() - v1)
                                                               / (*(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 26) >> 16);
      v2 = *(int *)((char *)fields_184480 + 55 * (int16_t)v4) >> 16;
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v4 + 40) = (GetMouseY_123AE7() - v2)
                                                               / (*(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 30) >> 16);
    }
    return (char *)v4;
  }
  else
  {
    return 0;
  }
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1B3E14: using guessed type int dword_1B3E14;


/* 1.50: every call but EFB34 goes through sub_1E02A2 (the text through sub_1E6D6F first) */
unsigned int AddHiddenField_11438B( int a1, int a2, int a3, int a4, _BYTE *a5, int a6)
{
  if ( g_orion150 )
    a5 = (_BYTE *)sub_1E6D6F((char *)a5);
  return AddHiddenField_11438B_131(a1, a2, a3, a4, a5, a6);
}

//----- (0011438B) --------------------------------------------------------
unsigned int AddHiddenField_11438B_131( int a1, int a2, int a3, int a4, _BYTE *a5, int a6)
{
  unsigned int v6; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  /* PORT (vlna 102): hlaska hry sama o sobe nerika, KDO obdelnik poslal ani
     jak vypadal - a je to fatalni konec, takze uz se to jinak nezjisti.
     Tyhle dva radky to doplni (a jdou i do reorion2_crash.log). */
  if ( a1 > a3 || a2 > a4 )
  {
    PortDebug_CrashLog("AddHiddenField_11438B: obdelnik (%d,%d)-(%d,%d)", a1, a2, a3, a4);
    PortDebug_Symbolize("AddHiddenField_11438B.volajici", _ReturnAddress());
    ExitWithMessage_126487(aErrorBadRectIn, a2);
  }
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a6;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a5;
  HIWORD(v6) = HIWORD(fields_184480);
  if ( !g_orion150 && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) > 0x60u )   /* 1.50 1144B5: jmp - the hotkey letter stays lower case */
  {
    v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v6 < 0x7B )
    {
      v6 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v6 + 52) -= 32;
    }
  }
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001146FD) --------------------------------------------------------
int AddCircleField_1146FD( int a1, int a2, int a3, _BYTE *a4, int a5)
{
  int v5; // edx
  unsigned int v6; // eax
  int v8; // [esp+0h] [ebp-24h]
  int v9; // [esp+4h] [ebp-20h]
  int v10; // [esp+10h] [ebp-14h]

  v8 = a1 - a3;
  v9 = a3 + a1;
  v10 = a2 - a3;
  v5 = a3 + a2;
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, v5);
  if ( dword_1BBA4A >> 16 > v9 || (int16_t)dword_1BBA4E < v8 )
    return -10000;
  if ( dword_1BBA4E >> 16 > v5 || (int16_t)dword_1BBA52 < v10 )
    return -10000;
  if ( dword_1BBA4A >> 16 > v8 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = HIWORD(dword_1BBA4A);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = v8;
  if ( (int16_t)dword_1BBA4E < v9 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = dword_1BBA4E;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = v9;
  if ( dword_1BBA4E >> 16 > v10 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = HIWORD(dword_1BBA4E);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = v10;
  if ( (int16_t)dword_1BBA52 < v5 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = dword_1BBA52;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = v5;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a2;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a3 * a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 14;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a5;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a4;
  v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && v6 > 0x60 )   /* 1.50 114992: jmp - the hotkey letter stays lower case */
  {
    v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v6 < 0x7B )
    {
      v6 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v6 + 52) -= 32;
    }
  }
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00114A00) --------------------------------------------------------
int AddHiddenFieldClipped_114A00( int a1, int a2, int a3, int a4, _BYTE *a5, int a6)
{
  unsigned int v6; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  if ( a3 < SHIWORD(dword_1BBA4A) || a1 > (int16_t)dword_1BBA4E )
    return -10000;
  if ( a4 < SHIWORD(dword_1BBA4E) || a2 > (int16_t)dword_1BBA52 )
    return -10000;
  if ( a1 < SHIWORD(dword_1BBA4A) )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = HIWORD(dword_1BBA4A);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  if ( a3 > (int16_t)dword_1BBA4E )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = dword_1BBA4E;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3;
  if ( a2 < SHIWORD(dword_1BBA4E) )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = HIWORD(dword_1BBA4E);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  if ( a4 > (int16_t)dword_1BBA52 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = dword_1BBA52;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a6;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a5;
  v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( v6 > 0x60 )
  {
    v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v6 < 0x7B )
    {
      v6 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v6 + 52) -= 32;
    }
  }
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00114C72) --------------------------------------------------------
unsigned int AddHotKey_114C72(_BYTE *a1, int a2)
{
  unsigned int v2; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 7;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a1;
  v2 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && v2 > 0x60 )   /* 1.50 114D5B: jmp - the hotkey letter stays lower case */
  {
    v2 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v2 < 0x7B )
    {
      v2 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v2 + 52) -= 32;
    }
  }
  LOWORD(v2) = ++numFields_1B3E0E;
  return v2 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00114DCA) --------------------------------------------------------
unsigned int sub_114DCA( int a1, int a2, int a3, int a4, int a5, int a6,
        int64_t a7, int a8)
{
  unsigned int v8; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a1 + a5 * a3 - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a2 + a6 * a4 - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a8;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 12;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a4;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = 0;
  *(_QWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = a7;
  v8 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( v8 > 0x60 )
  {
    v8 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v8 < 0x7B )
    {
      v8 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v8 + 52) -= 32;
    }
  }
  LOWORD(v8) = ++numFields_1B3E0E;
  return v8 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00114FBA) --------------------------------------------------------
unsigned int InitPictureField_114FBA( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6)
{
  unsigned int result; // eax

  if ( g_orion150 )   /* 1.50: every call goes through sub_1E028A */
    a5 = (_BYTE *)sub_1E6D6F((char *)a5);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = *a4
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E)
                                                                                        - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4[1]
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2)
                                                                                        - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = GetFontColors_12222E();
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a6;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = sub_12B6D4((int)a4);
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a5;
  result = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && result > 0x60 )   /* 1.50 115156: jmp - the hotkey letter stays lower case */
  {
    result = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( result < 0x7B )
    {
      result = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(result + 52) -= 32;
    }
  }
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;


//----- (001151B0) --------------------------------------------------------
char *AddButtonField_1151B0( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6)
{
  char *v6; // eax

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a5, a6);
  v6 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v6 + 4) = 0;
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 1151B0: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (0011523B) --------------------------------------------------------
int AddToggleButtonField_11523B( int a1, int a2, int a3, _WORD *a4, int a5, _BYTE *a6, int a7)
{
  int v7 = 0; // eax

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a6, a7);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 1;
  HIWORD(v7) = HIWORD(a5);
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a5;
  LOWORD(v7) = ++numFields_1B3E0E;
  return v7 - 1;
}
// 11523B: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001152DF) --------------------------------------------------------
int AddLockableButtonField_1152DF( int a1, int a2, int a3, _WORD *a4, int a5, _BYTE *a6, int a7)
{
  int v7 = 0; // eax

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a6, a7);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 2;
  HIWORD(v7) = HIWORD(a5);
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a5;
  LOWORD(v7) = ++numFields_1B3E0E;
  return v7 - 1;
}
// 1152DF: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00115383) --------------------------------------------------------
int AddMultiButtonField_115383( int a1, int a2, int a3, _WORD *a4, int a5, int a6, _BYTE *a7, int a8)
{
  int v8 = 0; // eax

  a8 = (int16_t)a8;   /* wave 185: the stack word arg_C is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a7, a8);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 3;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a5;
  HIWORD(v8) = HIWORD(a6);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a6;
  LOWORD(v8) = ++numFields_1B3E0E;
  return v8 - 1;
}
// 115383: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00115478) --------------------------------------------------------
unsigned int sub_115478( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
        int a9,
        _BYTE *a10, int a11)
{
  unsigned int v11; // eax

  if ( g_orion150 )   /* 1.50: every call goes through sub_1E02CE */
    a10 = (_BYTE *)sub_1E6D6F((char *)a10);
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a7
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a8
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a5;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a6;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 40) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a11;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a7 <= a8;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 6;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a9;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a10;
  v11 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && v11 > 0x60 )   /* 1.50 115674: jmp - the hotkey letter stays lower case */
  {
    v11 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v11 < 0x7B )
    {
      v11 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v11 + 52) -= 32;
    }
  }
  LOWORD(v11) = ++numFields_1B3E0E;
  return v11 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001156E2) --------------------------------------------------------
int sub_1156E2( int a1)
{
  char *v1; // eax
  char *v2; // eax
  int16_t v3; // ax
  char *v4; // eax
  char *v5; // eax
  char *v6; // eax
  char *v7; // eax
  int result; // eax
  int16_t v9; // [esp+4h] [ebp-10h]
  int v11; // [esp+Ch] [ebp-8h]
  int16_t v12; // [esp+10h] [ebp-4h]
  int16_t v13; // [esp+10h] [ebp-4h]

  if ( *(_WORD *)((char *)fields_184480 + 55 * a1 + 44) )
  {
    v13 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 6) - *(_WORD *)((char *)fields_184480 + 55 * a1 + 2);
    v3 = GetMouseY_123AE7();
    if ( (int16_t)(v3 + dword_1B3E14) < *(int16_t *)((char *)fields_184480 + 55 * a1 + 6) )
    {
      if ( (int16_t)(v3 + dword_1B3E14) > *(int16_t *)((char *)fields_184480 + 55 * a1 + 2) )
      {
        v11 = ((*(int *)((char *)fields_184480 + 55 * a1 + 38) >> 16) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
            * ((*(int *)((char *)fields_184480 + 55 * a1 + 4) >> 16) - (int16_t)(v3 + dword_1B3E14))
            / v13;
      }
      else
      {
        v5 = (char *)fields_184480 + 55 * a1;
        LOWORD(v5) = *((_WORD *)v5 + 20);
        v11 = (int)v5;
      }
    }
    else
    {
      v4 = (char *)fields_184480 + 55 * a1;
      LOWORD(v4) = *((_WORD *)v4 + 18);
      v11 = (int)v4;
    }
  }
  else
  {
    v12 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 4) - *(_WORD *)((char *)fields_184480 + 55 * a1);
    v9 = GetMouseX_123ABA() + dword_1B3E14;
    if ( v9 < *(int16_t *)((char *)fields_184480 + 55 * a1 + 4) )
    {
      v2 = (char *)fields_184480 + 55 * a1;
      LOWORD(v2) = *((_WORD *)v2 + 18);
      if ( v9 > *(int16_t *)((char *)fields_184480 + 55 * a1) )
        v2 += ((*(int *)((char *)fields_184480 + 55 * a1 + 38) >> 16) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
            * (v9 - *(int16_t *)((char *)fields_184480 + 55 * a1))
            / v12;
      v11 = (int)v2;
    }
    else
    {
      v1 = (char *)fields_184480 + 55 * a1;
      LOWORD(v1) = *((_WORD *)v1 + 20);
      v11 = (int)v1;
    }
  }
  if ( (int16_t)v11 < *(int16_t *)((char *)fields_184480 + 55 * a1 + 24) )
  {
    v6 = (char *)fields_184480 + 55 * a1;
    LOWORD(v6) = *((_WORD *)v6 + 12);
    v11 = (int)v6;
  }
  if ( (int16_t)v11 > *(int16_t *)((char *)fields_184480 + 55 * a1 + 28) )
  {
    v7 = (char *)fields_184480 + 55 * a1;
    LOWORD(v7) = *((_WORD *)v7 + 14);
    v11 = (int)v7;
  }
  result = v11;
  *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * a1 + 32) = v11;
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E14: using guessed type int dword_1B3E14;


//----- (00115994) --------------------------------------------------------
char *sub_115994( int a1)
{
  char *v1; // eax
  char *v2; // eax
  char *result; // eax
  int v4; // [esp+4h] [ebp-10h]
  char *v6; // [esp+Ch] [ebp-8h]
  int16_t v7; // [esp+10h] [ebp-4h]

  v7 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 40) - *(_WORD *)((char *)fields_184480 + 55 * a1 + 36);
  /* vlna 89: bylo `**(int16_t **)(...)`; asm ma `mov eax, [eax+20h] /
     mov ax, [eax]`, tedy ctyrbajtovy ukazatel a JEDNA dereference. */
  v4 = 100
     * (*PORT_PTR32(int16_t *, (char *)fields_184480 + 55 * a1 + 32) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
     / v7
     + 5;
  v1 = (char *)fields_184480 + 55 * a1;
  if ( (int16_t)v4 <= 100 )
  {
    LOWORD(v1) = *((_WORD *)v1 + 18);
    v1 += v7 * (int16_t)v4 / 100;
  }
  else
  {
    LOWORD(v1) = *((_WORD *)v1 + 14);
  }
  v6 = v1;
  if ( (int16_t)v1 > *(int16_t *)((char *)fields_184480 + 55 * a1 + 28) )
  {
    v2 = (char *)fields_184480 + 55 * a1;
    LOWORD(v2) = *((_WORD *)v2 + 14);
    v6 = v2;
  }
  result = v6;
  *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * a1 + 32) = (_WORD)v6;
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (00115AC0) --------------------------------------------------------
char *sub_115AC0( int a1)
{
  char *v1; // eax
  char *v2; // eax
  char *result; // eax
  int16_t v4; // [esp+4h] [ebp-10h]
  char *v6; // [esp+Ch] [ebp-8h]
  int16_t v7; // [esp+10h] [ebp-4h]

  v7 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 40) - *(_WORD *)((char *)fields_184480 + 55 * a1 + 36);
  v4 = 100
     * (*PORT_PTR32(int16_t *, (char *)fields_184480 + 55 * a1 + 32) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
     / v7
     - 5;
  v1 = (char *)fields_184480 + 55 * a1;
  if ( v4 >= 0 )
  {
    LOWORD(v1) = *((_WORD *)v1 + 18);
    v1 += v7 * v4 / 100;
  }
  else
  {
    LOWORD(v1) = *((_WORD *)v1 + 12);
  }
  v6 = v1;
  if ( (int16_t)v1 < *(int16_t *)((char *)fields_184480 + 55 * a1 + 24) )
  {
    v2 = (char *)fields_184480 + 55 * a1;
    LOWORD(v2) = *((_WORD *)v2 + 12);
    v6 = v2;
  }
  result = v6;
  *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * a1 + 32) = (_WORD)v6;
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (00115BEA) --------------------------------------------------------
char *sub_115BEA( int a1, int a2, int a3, int a4,
        int a5, int a6, int a7,
        int a8, int a9, int a10)
{
  char *v10; // eax
  int i; // [esp+0h] [ebp-20h]
  char *v13; // [esp+4h] [ebp-1Ch]
  char *v14; // [esp+8h] [ebp-18h]

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  v13 = GetFontColors_12222E();
  v14 = GetFontColors_12222E();
  for ( i = 0; i < 8; ++i )
  {
    byte_1B070C[i] = v13[i];
    byte_1B0704[i] = v14[i];
  }
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = byte_1B070C;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 20) = byte_1B0704;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3 + a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4 + a2;
  if ( a6 > 256 )
    a6 = 256;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a6;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = 0;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a9;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a5;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = 0;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a8;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 48) = a10;
  v10 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v10 + 4) = 11;
  LOWORD(v10) = ++numFields_1B3E0E;
  return v10 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00115E3B) --------------------------------------------------------
char *sub_115E3B( int a1, int a2, int a3,
        int a4, int a5, int a6, int a7, int a8,
        int a9,
        _BYTE *a10, int a11)
{
  char *v11; // eax

  if ( g_orion150 )   /* 1.50: every call goes through sub_1E02E6 */
    a10 = (_BYTE *)sub_1E6D6F((char *)a10);
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = GetFontColors_12222E();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 20) = GetFontColors_12222E();
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3 + a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = GetFontHeight_122259() + a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a5;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a10;
  if ( !g_orion150 && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) > 0x60u   /* 1.50 115F8D: jmp - the hotkey letter stays lower case */
    && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) < 0x7Bu )
  {
    *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) -= 32;
  }
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a11;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a6;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = a7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 40) = a8;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 48) = a9;
  v11 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v11 + 4) = 4;
  LOWORD(v11) = ++numFields_1B3E0E;
  return v11 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001160AE) --------------------------------------------------------
int16_t sub_1160AE(int a1)
{
  char *v1; // eax
  _WORD *v2; // eax
  int16_t v3; // ax
  int v4 = 0; // eax
  int v5 = 0; // eax
  int v6 = 0; // eax
  int16_t v7; // ax
  int16_t v8; // ax
  int16_t v9; // ax
  int16_t result; // ax
  int v11; // [esp+0h] [ebp-74h]
  _BYTE v12[68]; // [esp+4h] [ebp-70h] BYREF
  int v13; // [esp+48h] [ebp-2Ch]
  int v14; // [esp+4Ch] [ebp-28h]
  char *v15; // [esp+50h] [ebp-24h]
  int v16; // [esp+54h] [ebp-20h]
  int v17; // [esp+58h] [ebp-1Ch]
  int v18; // [esp+5Ch] [ebp-18h]
  int v19; // [esp+60h] [ebp-14h]
  int i; // [esp+64h] [ebp-10h]
  int v21; // [esp+68h] [ebp-Ch]
  int v22; // [esp+6Ch] [ebp-8h]
  _WORD *v23; // [esp+70h] [ebp-4h]

  v17 = a1;
  v21 = 4;
  while ( GetMouseButtons_124075() )
    CallAutoFunction_1192D1();
  HIWORD(dword_1844C2) = 0;
  LOWORD(dword_1844C6) = 0;
  v1 = (char *)fields_184480 + 55 * (int16_t)v17;
  LOWORD(v1) = *((_WORD *)v1 + 22);
  v15 = v1;
  v2 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v17);
  LOWORD(v2) = v2[2] - *v2;
  v23 = v2;
  v16 = 0;
  sub_123A30();
  v13 = 0;
  v22 = 0;
  SetFontStyle_120BB5(
    *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 8) >> 16,
    *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 12));
  strcpy(v12, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 24));
  while ( v12[(int16_t)v13] )
    ++v13;
  while ( 1 )
  {
    v3 = GetStringWidth_12066F((int)v12);
    if ( v3 <= (int16_t)v23 || (int16_t)v13 <= 0 )
      break;
    v13 = 0;
    v12[0] = 0;
  }
  HIWORD(dword_1844C2) = v13;
  if ( (int16_t)v13 >= (int16_t)v15 )
    HIWORD(dword_1844C2) = (_WORD)v15;
  strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 24), v12);
  LOWORD(v4) = GetFontHeight_122259();
  v18 = v4;
  sub_1166F5((int16_t)v17, (int)v12);
  v19 = 0;
  while ( (int16_t)v22 != 7181 && (int16_t)v22 != -8179 && !(_WORD)v19 )
  {
    v22 = 0;
    while ( !(_WORD)v22 )
    {
      if ( (_WORD)v19 )
        break;
      v22 = sub_12C5AE();
      if ( !(_WORD)v21 )
        break;
      // PORT (vlna 26 pokr. 53): stejny vzor jako v sub_11CEF5 - `sub_123C48`
      // plni jen AX a horni pulka EAX prezije z predchoziho volani, takze
      // dekompilatorovo `LOWORD(v5) = ...` nad neinicializovanym lokalem
      // hlasi "kliknuto" i kdyz se neklikalo. Testuje se 16bitova hodnota.
      if ( GetMouseButtons_124075() || (uint16_t)sub_123C48() )
      {
        v19 = 1;
        break;
      }
      LOWORD(dword_1844C6) = dword_1844C6 + 1;
      if ( *(int *)((char *)&dword_1844C2 + 2) >> 16 > 2 * (int16_t)v18 - 1 )
        LOWORD(dword_1844C6) = 0;
      sub_1166F5((int16_t)v17, (int)v12);
    }
    if ( !(_WORD)v21 || (_WORD)v19 )
      break;
    HIWORD(v6) = HIWORD(v22);
    v11 = v22;
    if ( (uint16_t)v22 < 0x4BE0u )
    {
      if ( (uint16_t)v11 < 0xE08u )
        goto LABEL_76;
      if ( (uint16_t)v11 > 0xE08u )
      {
        if ( (_WORD)v11 == 7181 )
          goto LABEL_105;
LABEL_76:
        v14 = 0;
        if ( (int16_t)v22 == 283 )
        {
          v19 = 2;
          v14 = 0;
        }
        else
        {
          v22 = (int16_t)v22 % 256;
          if ( (int16_t)v22 > 64 && (int16_t)v22 < 93
            || (int16_t)v22 > 45 && (int16_t)v22 < 59
            || (int16_t)v22 == 32
            || (int16_t)v22 == 45
            || (int16_t)v22 > 96 && (int16_t)v22 < 123 )
          {
            v14 = 1;
          }
        }
        if ( (int16_t)v14 == 1 )
        {
          v16 = 1;
          v12[(int16_t)v13] = v22;
          v12[(int16_t)v13 + 1] = 0;
          if ( (int16_t)v13 < (int16_t)v15 && (v8 = GetStringWidth_12066F((int)v12), v8 <= (int16_t)v23) )
          {
            v12[(int16_t)v13] = 0;
            if ( SHIWORD(dword_1844C2) >= (int16_t)v13 )
            {
              v12[(int16_t)v13++] = v22;
              v12[(int16_t)v13] = 32;
              v12[(int16_t)v13 + 1] = 0;
              if ( (int16_t)v13 < (int16_t)v15 )
              {
                v9 = GetStringWidth_12066F((int)v12);
                if ( v9 <= (int16_t)v23 )
                  ++HIWORD(dword_1844C2);
              }
              v12[(int16_t)v13] = 0;
              LOWORD(dword_1844C6) = 0;
            }
            else
            {
              for ( i = v13; (int16_t)i > SHIWORD(dword_1844C2); --i )
                v12[(int16_t)i] = v12[(int16_t)i - 1];
              ++v13;
              v12[dword_1844C2 >> 16] = v22;
              ++HIWORD(dword_1844C2);
              v12[(int16_t)v13] = 0;
              LOWORD(dword_1844C6) = 0;
            }
          }
          else
          {
            v12[(int16_t)v13] = 0;
          }
        }
        goto LABEL_105;
      }
      if ( (_WORD)v16 )
      {
        if ( (int16_t)v13 > 0 )
        {
          if ( SHIWORD(dword_1844C2) < (int16_t)v13 )
          {
            if ( SHIWORD(dword_1844C2) > 0 )
            {
              LOWORD(v6) = HIWORD(dword_1844C2);
              for ( i = v6; (int16_t)i < (int16_t)v13; ++i )
                v12[(int16_t)i - 1] = v12[(int16_t)i];
              --v13;
              --HIWORD(dword_1844C2);
              LOWORD(dword_1844C6) = 0;
              v12[(int16_t)v13] = 0;
            }
          }
          else
          {
            v12[(int16_t)--v13] = 0;
            --HIWORD(dword_1844C2);
            LOWORD(dword_1844C6) = 0;
          }
        }
      }
      else
      {
        v12[0] = 0;
        v13 = 0;
        HIWORD(dword_1844C2) = 0;
        LOWORD(dword_1844C6) = 0;
        v16 = 1;
      }
    }
    else if ( (uint16_t)v11 <= 0x4BE0u )
    {
      v16 = 1;
      if ( SHIWORD(dword_1844C2) > 0 )
      {
        --HIWORD(dword_1844C2);
        LOWORD(dword_1844C6) = 0;
      }
    }
    else if ( (uint16_t)v11 < 0x53E0u )
    {
      if ( (_WORD)v11 != 19936 )
        goto LABEL_76;
      if ( SHIWORD(dword_1844C2) < (int16_t)v15 && SHIWORD(dword_1844C2) < (int16_t)v13 )
      {
        ++HIWORD(dword_1844C2);
        LOWORD(dword_1844C6) = 0;
        if ( SHIWORD(dword_1844C2) >= (int16_t)v13 )
        {
          v12[(int16_t)v13] = 32;
          v12[(int16_t)v13 + 1] = 0;
          if ( SHIWORD(dword_1844C2) >= (int16_t)v15 || (v7 = GetStringWidth_12066F((int)v12), v7 > (int16_t)v23) )
            --HIWORD(dword_1844C2);
          v12[(int16_t)v13] = 0;
        }
      }
    }
    else
    {
      if ( (uint16_t)v11 > 0x53E0u )
      {
        if ( (_WORD)v11 == 0xE00D )
          goto LABEL_105;
        goto LABEL_76;
      }
      if ( (int16_t)v13 > 0 && SHIWORD(dword_1844C2) < (int16_t)v13 )
      {
        LOWORD(v6) = HIWORD(dword_1844C2);
        for ( i = v6; (int16_t)i < (int16_t)v13; ++i )
          v12[(int16_t)i] = v12[(int16_t)i + 1];
        --v13;
        LOWORD(dword_1844C6) = 0;
        v12[(int16_t)v13] = 0;
      }
    }
LABEL_105:
    sub_1166F5((int16_t)v17, (int)v12);
  }
  strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 24), v12);
  if ( (_WORD)v19 )
  {
    while ( GetMouseButtons_124075() )
      ;
  }
  result = sub_123A64();
  HIWORD(dword_18448E) = -1;
  HIWORD(dword_1844C2) = 0;
  LOWORD(dword_1844C6) = 0;
  return result;
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1844C2: using guessed type int dword_1844C2;
// 1844C6: using guessed type int dword_1844C6;


//----- (001166F5) --------------------------------------------------------
int sub_1166F5(int a1, int a2)
{
  _WORD *v2; // edx
  int v3 = 0; // eax
  int16_t v4; // ax
  _WORD *v5; // edx
  int v6; // eax
  int v7; // eax
  char *v8; // eax
  _WORD *v9; // edx
  int v10; // eax
  char *v11; // eax
  _BYTE v13[64]; // [esp+4h] [ebp-7Ch] BYREF
  _BYTE v14[16]; // [esp+44h] [ebp-3Ch] BYREF
  int v15; // [esp+54h] [ebp-2Ch]
  int v16; // [esp+58h] [ebp-28h]
  int v17; // [esp+5Ch] [ebp-24h]
  char *v18; // [esp+60h] [ebp-20h]
  int v19; // [esp+64h] [ebp-1Ch]
  char *v20; // [esp+68h] [ebp-18h]
  _WORD *v21; // [esp+6Ch] [ebp-14h]
  int v22; // [esp+70h] [ebp-10h]
  int v23; // [esp+74h] [ebp-Ch]
  _BYTE v24[4]; // [esp+78h] [ebp-8h] BYREF
  int v25; // [esp+7Ch] [ebp-4h]

  v19 = a1;
  v15 = a2;
  MarkTime_12C2A0();
  SetPageOff_124D41();
  strcpy(v14, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v19 + 48));
  strcpy(v13, v15);
  CallAutoFunction_1192D1();
  v2 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v19);
  LOWORD(v2) = v2[2] - *v2;
  v21 = v2;
  v17 = v19;
  SetFontStyle_120BB5(
    *(int *)((char *)fields_184480 + 55 * (int16_t)v19 + 8) >> 16,
    *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v19 + 12));
  LOWORD(v3) = GetFontHeight_122259();
  v25 = v3 - 1;
  if ( *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 32) )
    Fill_128C32(
      (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17) - 1),
      *(int *)((char *)fields_184480 + 55 * (int16_t)v17) >> 16,
      *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 2) >> 16,
      *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 4) >> 16,
      HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 30)));
  v24[1] = 0;
  v4 = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 40);
  if ( v4 )
  {
    if ( v4 == 1 )
    {
      v24[0] = v13[dword_1844C2 >> 16];
      v13[dword_1844C2 >> 16] = 0;
      v9 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v17);
      v10 = GetStringWidth_12066F((int)v13);
      LOWORD(v9) = *v9;
      v18 = (char *)v9 + v10;
      v13[dword_1844C2 >> 16] = v24[0];
      if ( !v24[0] )
        v24[0] = 32;
      v23 = GetStringWidth_12066F((int)v24);
      v22 = (*(int *)((char *)&dword_1844C2 + 2) >> 16) % 3;
      if ( (_WORD)v22 || HIWORD(dword_1844C6) )
      {
        if ( !(_WORD)v22 && dword_1844C6 >> 16 == 1 )
          HIWORD(dword_1844C6) = 0;
      }
      else
      {
        HIWORD(dword_1844C6) = 1;
      }
      v11 = (char *)fields_184480 + 55 * (int16_t)v17;
      LOWORD(v11) = *((_WORD *)v11 + 1);
      v20 = &v11[v25];
      if ( HIWORD(dword_1844C6) )
        DrawLine_134D2D(
          (int16_t)v18,
          (int16_t)((_WORD)v20 + 1),
          (int16_t)(v23 + (_WORD)v18 + 1),
          (int16_t)((_WORD)v20 + 1),
          v14[0]);
    }
  }
  else
  {
    v24[0] = v13[dword_1844C2 >> 16];
    v13[dword_1844C2 >> 16] = 0;
    v5 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v17);
    v6 = GetStringWidth_12066F((int)v13);
    LOWORD(v5) = *v5;
    v18 = (char *)v5 + v6;
    v13[dword_1844C2 >> 16] = v24[0];
    if ( !v24[0] )
      v24[0] = 32;
    v7 = GetStringWidth_12066F((int)v24);
    v23 = v7;
    if ( (int16_t)dword_1844C6 > 0 && (int16_t)dword_1844C6 <= (int16_t)v25 )
    {
      LOWORD(v7) = dword_1844C6;
      v22 = v7;
      v8 = (char *)fields_184480 + 55 * (int16_t)v17;
      LOWORD(v8) = *((_WORD *)v8 + 1);
      v20 = &v8[v25];
      v16 = 0;
      while ( (int16_t)v22 > 0 )
      {
        DrawLine_134D2D(
          (int16_t)v18,
          (int16_t)((_WORD)v20 - v22 + 1),
          (int16_t)(v23 + (_WORD)v18 + 1),
          (int16_t)((_WORD)v20 - v22 + 1),
          (uint8_t)v14[(int16_t)v16++]);
        --v22;
      }
    }
    else if ( (_WORD)dword_1844C6 )
    {
      LOWORD(v7) = dword_1844C6;
      v22 = v25 - (v7 - v25);
      v16 = 0;
      while ( (int16_t)v22 > 0 )
      {
        DrawLine_134D2D(
          (int16_t)v18,
          (int16_t)(v22 + *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 2) - 1),
          (int16_t)(v23 + (_WORD)v18 + 1),
          (int16_t)(v22 + *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 2) - 1),
          (uint8_t)v13[(int16_t)v25 - (int16_t)v16++ + 63]);
        --v22;
      }
    }
  }
  SetFontStyle_120BB5(
    *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 8) >> 16,
    *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 12));
  Print_1212B3(
    *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v19),
    HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v19)),
    (int)v13);
  ApplyPaletteChanges_131F7B();
  TogglePages_124ECB();
  return ReleaseTime_12C2C6((int)off_184496 >> 16);
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 184496: using guessed type _UNKNOWN *off_184496;
// 1844C2: using guessed type int dword_1844C2;
// 1844C6: using guessed type int dword_1844C6;


//----- (00117174) --------------------------------------------------------
int16_t sub_117174( int a1)
{
  HIWORD(dword_1B3E10) = a1;
  sub_123C48();
  return sub_123C84();
}
// 1B3E10: using guessed type int dword_1B3E10;


//----- (001171AB) --------------------------------------------------------
int GetInput_1171AB(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int v6; // [esp+0h] [ebp-Ch]
  int v7 = 0; // [esp+4h] [ebp-8h]

  if ( SHIWORD(dword_1B3E10) <= 0 )
  {
    if ( dword_1B3E10 < 0 )
      HIWORD(dword_1B3E10) = 0;
    if ( numFields_1B3E0E > 1 )
    {
      v4 = sub_11CEF5(numFields_1B3E0E, a2, a3, a4);
      v6 = v4;
      SetPageOff_124D41();
      if ( (_WORD)v6 )
      {
        if ( (v6 & 0x8000u) == 0 )
          LOWORD(v7) = v6;
        else
          v7 = -v6;
        sub_112399(*(uint16_t *)((char *)fields_184480 + 55 * (int16_t)v7 + 53));
      }
      return v6;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    --HIWORD(dword_1B3E10);
    return 0;
  }
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (00117262) --------------------------------------------------------
int16_t sub_117262()
{
  SetMouseList_123E6C((int)unk_18449A, 1);
  HIWORD(dword_1B3E10) = 0;
  HIWORD(dword_18448E) = -1;
  word_1844B0 = 0;
  return ClearFields_11C2F0();
}
// 18448E: using guessed type int dword_18448E;
// 1844B0: using guessed type int16_t word_1844B0;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (001172B0) --------------------------------------------------------
void sub_1172B0(int a1, int a2)
{
  ExitWithMemoryInfo_12643D(a1, a2);
}


//----- (001172D4) --------------------------------------------------------
void sub_1172D4()
{
  LOWORD(dword_1844E6) = 0;
}
// 1844E6: using guessed type int dword_1844E6;


//----- (001172FC) --------------------------------------------------------
void sub_1172FC()
{
  LOWORD(dword_1844E6) = 1;
}
// 1844E6: using guessed type int dword_1844E6;


//----- (00117324) --------------------------------------------------------
char *sub_117324( int a1)
{
  char *result; // eax

  result = (char *)fields_184480 + 55 * a1;
  LOWORD(result) = *((_WORD *)result + 4);
  switch ( (int16_t)result )
  {
    case 0:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -1001;
      break;
    case 1:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -1;
      break;
    case 2:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -2;
      break;
    case 3:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -3;
      break;
    default:
      return result;
  }
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (001173DC) --------------------------------------------------------
int16_t sub_1173DC( int a1)
{
  char *v1; // eax

  LOWORD(v1) = *(_WORD *)((char *)fields_184480 + 55 * a1 + 8);
  if ( (uint16_t)v1 < 0xFFFDu )
  {
    if ( (_WORD)v1 == 0xFC17 )
    {
      v1 = (char *)fields_184480 + 55 * a1;
      *((_WORD *)v1 + 4) = 0;
    }
  }
  else if ( (uint16_t)v1 <= 0xFFFDu )
  {
    v1 = (char *)fields_184480 + 55 * a1;
    *((_WORD *)v1 + 4) = 3;
  }
  else if ( (_WORD)v1 == 0xFFFF )
  {
    v1 = (char *)fields_184480 + 55 * a1;
    *((_WORD *)v1 + 4) = 1;
  }
  else
  {
    v1 = (char *)fields_184480 + 55 * a1;
    *((_WORD *)v1 + 4) = 2;
  }
  return (int16_t)v1;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (00117493) --------------------------------------------------------
int sub_117493()
{
  int result; // eax

  *(int *)((char *)&dword_1844E6 + 2) = 1;
  result = sub_11E718();
  *(int *)((char *)&dword_1844E6 + 2) = 0;
  return result;
}
// 1844E6: using guessed type int dword_1844E6;


//----- (001174CB) --------------------------------------------------------
int sub_1174CB()
{
  int v0; // kr04_4
  int16_t v1; // ax
  int16_t v2; // ax
  int16_t v3; // ax
  int16_t v5; // [esp+Ch] [ebp-30h]
  int16_t k; // [esp+Ch] [ebp-30h]
  int16_t j; // [esp+10h] [ebp-2Ch]
  int16_t i; // [esp+10h] [ebp-2Ch]
  int16_t v9; // [esp+10h] [ebp-2Ch]
  int v10; // [esp+14h] [ebp-28h]
  int v11; // [esp+14h] [ebp-28h]
  int v12; // [esp+18h] [ebp-24h]
  int16_t v13; // [esp+1Ch] [ebp-20h]
  _BOOL2 v14; // [esp+28h] [ebp-14h]
  int16_t v15; // [esp+2Ch] [ebp-10h]
  int16_t v16; // [esp+38h] [ebp-4h]

  v15 = HIWORD(dword_1BBA4A);
  v0 = dword_1BBA4E;
  v16 = dword_1BBA52;
  ResetWindow_128BE7();
  SetPageBack_124D7A();
  if ( (_WORD)dword_1844E6 )
  {
    v5 = 1;
    while ( v5 < numFields_1B3E0E )
    {
      if ( HIWORD(dword_18448E) == v5
        && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 4
        && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 12
        && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 10 )
      {
        sub_11B05A((char *)v5, 1);
        goto LABEL_5;
      }
      switch ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 8) )
      {
        case 0:
          sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
          FlicDraw_12A478(
            *(_WORD *)((char *)fields_184480 + 55 * v5),
            HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
            *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
          if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
            goto LABEL_46;
          goto LABEL_114;
        case 1:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_53;
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_46;
          }
          goto LABEL_114;
        case 2:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_53;
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_46;
          }
          goto LABEL_114;
        case 3:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) == *(_WORD *)((char *)fields_184480 + 55 * v5 + 28) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
            {
LABEL_53:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              v11 = (GetFontHeight_122259() - 1) / 2;
              PrintCentered_1210FD(
                *(_WORD *)((char *)fields_184480 + 55 * v5)
              + ((*(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v5)) / 2
              + dword_184492,
                HIWORD(dword_184492)
              + ((*(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v5) >> 16))
              / 2
              + HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5))
              - v11,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
            }
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
            {
LABEL_46:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              v10 = (GetFontHeight_122259() - 1) / 2;
              PrintCentered_1210FD(
                ((*(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v5)) / 2
              + *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5))
              + ((*(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v5) >> 16))
              / 2
              - v10,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
            }
          }
          goto LABEL_114;
        case 4:
          if ( HIWORD(dword_18448E) != v5 )
          {
            SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16, *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
            SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 32) )
              Fill_128C32(
                (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v5) - 1),
                *(int *)((char *)fields_184480 + 55 * v5) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 30)));
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
              PrintRight_1210B7(
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 2)),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
            else
              Print_1212B3(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
          }
          goto LABEL_114;
        case 6:
          v13 = *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32);
          if ( v13 < *(int16_t *)((char *)fields_184480 + 55 * v5 + 24) )
            v13 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 24);
          if ( v13 > *(int16_t *)((char *)fields_184480 + 55 * v5 + 28) )
            v13 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 28);
          *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) = v13;
          goto LABEL_114;
        case 0xA:
          SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16, *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
          v12 = sub_122286() / 2;
          if ( !(_WORD)v12 )
            LOWORD(v12) = 1;
          v1 = GetFontHeight_122259();
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) == *(_WORD *)((char *)fields_184480 + 55 * v5 + 28) )
          {
            sub_129B84(
              *(_WORD *)((char *)fields_184480 + 55 * v5) - 1,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)) - v12 + 1,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 2)),
              v1 + HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)) + 1,
              *(int *)((char *)fields_184480 + 55 * v5 + 14) >> 16,
              ((uint8_t *)(uintptr_t)*(uint32_t *)((char *)fields_184480 + 55 * v5 + 36)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 40),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 48));
            Print_1212B3(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              *(_WORD *)((char *)fields_184480 + 55 * v5 + 2) + 1,
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
          }
          else
          {
            if ( !*(_WORD *)((char *)fields_184480 + 55 * v5 + 18) )
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
            Print_1212B3(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              *(_WORD *)((char *)fields_184480 + 55 * v5 + 2) + 1,
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
          }
          goto LABEL_114;
        case 0xB:
          if ( HIWORD(dword_1844CE) == v5 )
          {
            v3 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 48);
            if ( v3 < 0 )
            {
              if ( v3 == -1 )
              {
                SetFontStyleShadow_120CCB(
                  HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
                  *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
                SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
              }
              else
              {
LABEL_92:
                SetFontStyle_120BB5(
                  *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                  *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
                SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
              }
            }
            else
            {
              if ( v3 != 1 )
                goto LABEL_92;
              sub_120D05(
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
            }
            UseFontColors2_121B8C();
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 32) )
              Fill_128C32(
                (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v5) - 1),
                *(int *)((char *)fields_184480 + 55 * v5) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 30)));
            v14 = dword_1844C6 >> 16 != (*(int *)((char *)&dword_1844C2 + 2) >> 16) / 2;
            HIWORD(dword_1844C6) = (*(int *)((char *)&dword_1844C2 + 2) >> 16) / 2;
            LOWORD(dword_1844C6) = dword_1844C6 + 1;
            if ( *(int *)((char *)&dword_1844C2 + 2) >> 16 > 3 )
              LOWORD(dword_1844C6) = 0;
            if ( v14 )
            {
              if ( HIWORD(dword_1844C6) )
              {
                for ( i = 0; byte_1B071C[i] && i < (*(int *)((char *)fields_184480 + 55 * v5 + 42) >> 16) - 1; ++i )
                  ;
                if ( i < (*(int *)((char *)fields_184480 + 55 * v5 + 42) >> 16) - 1 )
                  strcat(byte_1B071C, asc_17A59D);
              }
              else
              {
                for ( j = 0; byte_1B071C[j] != 95 && j < *(int16_t *)((char *)fields_184480 + 55 * v5 + 44); ++j )
                  ;
                byte_1B071C[j] = 0;
              }
            }
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 28) )
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 28));
            Print_1212B3(
              *(_WORD *)((char *)fields_184480 + 55 * v5) + 10,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              (int)byte_1B071C);
            UseFontColors1_121B40();
            goto LABEL_114;
          }
          v2 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 48);
          if ( v2 < 0 )
          {
            if ( v2 != -1 )
            {
LABEL_81:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              goto LABEL_82;
            }
            SetFontStyleShadow_120CCB(
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
          }
          else
          {
            if ( v2 != 1 )
              goto LABEL_81;
            sub_120D05(
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
          }
LABEL_82:
          if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 32) )
            Fill_128C32(
              (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v5) - 1),
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 30)));
          Print_1212B3(
            *(_WORD *)((char *)fields_184480 + 55 * v5) + 10,
            HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
            *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
LABEL_114:
          if ( word_1844CC && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 8 )
          {
            EnableClipping_12B634();
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              SHIWORD(off_1844B2));
            DisableClipping_12B65C();
          }
LABEL_5:
          ++v5;
          break;
        default:
          goto LABEL_114;
      }
    }
  }
  if ( (_WORD)dword_1844CE && helpListCount_1844DA )
  {
    for ( k = 0; k < helpListCount_1844DA; ++k )
    {
      v9 = 5 * k;
      if ( *(int16_t *)(2 * (int16_t)(5 * k) + helpList_1B0838) != -1 )
      {
        EnableClipping_12B634();
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          *(int *)(2 * v9 + helpList_1B0838) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DisableClipping_12B65C();
      }
    }
  }
  return SetWindow_128AB6(v15, SHIWORD(v0), v0, v16);
}
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 184492: using guessed type int dword_184492;
// 1844B2: using guessed type _UNKNOWN *off_1844B2;
// 1844B6: using guessed type int16_t word_1844B6;
// 1844C2: using guessed type int dword_1844C2;
// 1844C6: using guessed type int dword_1844C6;
// 1844CC: using guessed type int16_t word_1844CC;
// 1844CE: using guessed type int dword_1844CE;
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1844E6: using guessed type int dword_1844E6;
// 1B0838: using guessed type int helpList_1B0838;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00118FD4) --------------------------------------------------------
int16_t sub_118FD4( int result, int a2, int a3)
{
  int16_t v3; // [esp+0h] [ebp-10h]
  int16_t v4; // [esp+4h] [ebp-Ch]
  int16_t v5; // [esp+8h] [ebp-8h]

  v3 = result;
  v4 = a2;
  v5 = a3;
  if ( a2 >= 0 )
  {
    result = a2;
    if ( a2 < 640 && a3 >= 0 )
    {
      result = a3;
      if ( a3 < 480 )
      {
        sub_123A30();
        if ( v3 != HIWORD(dword_18448E) )
        {
          if ( dword_18448E >> 16 == -1 )
          {
            HIWORD(dword_18448E) = v3;
            sub_11B05A((char *)v3, 1);
            if ( *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 4 )
            {
              v4 = GetMouseX_123ABA();
              v5 = GetMouseY_123AE7();
            }
LABEL_23:
            SetMousePosition_123B14(v4, v5);
            return sub_123A64();
          }
          if ( HIWORD(dword_18448E) != v3 )
          {
            if ( *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 3
              || *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 3 )
            {
              if ( *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 == 10 )
              {
                if ( *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 10
                  && *(_WORD *)((char *)fields_184480 + 55 * v3 + 18) )
                {
                  sub_11B05A((char *)(dword_18448E >> 16), 0);
                }
              }
              else
              {
                sub_11B05A((char *)(dword_18448E >> 16), 0);
              }
            }
            HIWORD(dword_18448E) = v3;
            sub_11B05A((char *)v3, 1);
            if ( *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 4 )
            {
              v4 = GetMouseX_123ABA();
              v5 = GetMouseY_123AE7();
            }
            goto LABEL_23;
          }
        }
        return sub_123A64();
      }
    }
  }
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;


//----- (0011919E) --------------------------------------------------------
int sub_11919E(int result)
{
  dword_184488 = result;
  return result;
}
// 184488: using guessed type int dword_184488;


//----- (001191CA) --------------------------------------------------------
int AssignAutoFunction_1191CA(int result, int a2)
{
  autoFunction_1B0840 = result;
  autoFunctionActive_18448C = 1;
  if ( (int16_t)a2 > 0 && (result = (int16_t)a2, (int16_t)a2 < 10) )
  {
    result = a2;
    HIWORD(off_184496) = a2;
  }
  else
  {
    HIWORD(off_184496) = 2;
  }
  return result;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 184496: using guessed type _UNKNOWN *off_184496;
// 1B0840: using guessed type int autoFunction_1B0840;


//----- (00119226) --------------------------------------------------------
int SaveAutoFunction_119226()
{
  int result; // eax

  result = autoFunction_1B0840;
  savedAutoFunction_1B0844 = autoFunction_1B0840;
  return result;
}
// 1B0840: using guessed type int autoFunction_1B0840;
// 1B0844: using guessed type int savedAutoFunction_1B0844;


//----- (0011924F) --------------------------------------------------------
int RestoreAutoFunction_11924F()
{
  int result; // eax

  result = savedAutoFunction_1B0844;
  autoFunction_1B0840 = savedAutoFunction_1B0844;
  autoFunctionActive_18448C = 1;
  return result;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 1B0840: using guessed type int autoFunction_1B0840;
// 1B0844: using guessed type int savedAutoFunction_1B0844;


//----- (00119281) --------------------------------------------------------
void DeactivateAutoFunction_119281()
{
  autoFunctionActive_18448C = 0;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;


//----- (001192A9) --------------------------------------------------------
void ActivateAutoFunction_1192A9()
{
  autoFunctionActive_18448C = 1;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;


//----- (001192D1) --------------------------------------------------------
int CallAutoFunction_1192D1()
{
  int result; // eax

  if ( autoFunctionActive_18448C )
    return autoFunction_1B0840();
  return result;
}
// 1B0840: invalid function type '?' has been ignored
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 1B0840: using guessed type int (*autoFunction_1B0840)(void);


//----- (00119300) --------------------------------------------------------
int sub_119300()
{
  return savedAutoFunction_1B0844();
}
// 1B0844: invalid function type '?' has been ignored
// 1B0844: using guessed type int (*savedAutoFunction_1B0844)(void);


//----- (00119325) --------------------------------------------------------
int sub_119325()
{
  int result; // eax

  if ( autoFunctionActive_18448C )
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CallAutoFunction_1192D1();
    TogglePages_124ECB();
    result = ReleaseTime_12C2C6(1);
    if ( dword_184488 )
      return dword_184488(result);
  }
  else
  {
    MarkTime_12C2A0();
    TogglePages_124ECB();
    result = ReleaseTime_12C2C6(1);
    if ( dword_184488 )
      return dword_184488(result);
  }
  return result;
}
// 184488: invalid function type '?' has been ignored
// 184488: using guessed type int (*dword_184488)(_DWORD);
// 18448C: using guessed type int16_t autoFunctionActive_18448C;


//----- (001193A0) --------------------------------------------------------
int sub_1193A0()
{
  int result; // eax

  if ( autoFunctionActive_18448C )
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CallAutoFunction_1192D1();
    TogglePages_124ECB();
    result = ReleaseTime_12C2C6((int)off_184496 >> 16);
  }
  else
  {
    result = TogglePages_124ECB();
  }
  if ( dword_184488 )
    return dword_184488(result);
  return result;
}
// 184488: using guessed type int (*dword_184488)(_DWORD);
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 184496: using guessed type _UNKNOWN *off_184496;


//----- (00119400) --------------------------------------------------------
int16_t RestoreFieldCount_119400( int a1)
{
  numFields_1B3E0E = a1 + 1;
  HIWORD(dword_18448E) = -1;
  sub_123C48();
  return sub_123C84();
}
// 18448E: using guessed type int dword_18448E;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00119441) --------------------------------------------------------
int16_t sub_119441()
{
  sub_123C48();
  return sub_123C84();
}


//----- (0011946A) --------------------------------------------------------
int16_t sub_11946A( int result)
{
  HIWORD(off_1844B2) = result;
  return result;
}
// 1844B2: using guessed type _UNKNOWN *off_1844B2;


//----- (001194C4) --------------------------------------------------------
int16_t sub_1194C4()
{
  word_1844E4 = 1;
  sub_123C48();
  return sub_123C84();
}
// 1844E4: using guessed type int16_t word_1844E4;


//----- (001194F6) --------------------------------------------------------
void sub_1194F6()
{
  word_1844E4 = 0;
}
// 1844E4: using guessed type int16_t word_1844E4;


//----- (0011951E) --------------------------------------------------------
int16_t ClearKeyboardBuffer_11951E()
{
  int v0; // eax

  word_1844A6 = 0;
  while ( 1 )
  {
    v0 = (uint8_t)KeyPressed_12C392();
    if ( !v0 )
      break;
    ReadKey_12C2E1();
  }
  while ( GetMouseButtons_124075() )
    sub_1193A0();
  sub_123C48();
  return sub_123C84();
}
// 1844A6: using guessed type int16_t word_1844A6;


//----- (001196B8) --------------------------------------------------------
int SetHelpList_1196B8(int a1, int a2)
{
  int result; // eax

  helpList_1B0838 = a1;
  helpListActive_1844D8 = 1;
  result = a2;
  helpListCount_1844DA = a2;
  return result;
}
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1B0838: using guessed type int helpList_1B0838;


//----- (001196F7) --------------------------------------------------------
void DeactivateHelpList_1196F7()
{
  helpListActive_1844D8 = 0;
  helpListCount_1844DA = 0;
  helpList_1B0838 = 0;
}
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1B0838: using guessed type int helpList_1B0838;


//----- (00119732) --------------------------------------------------------
int sub_119732()
{
  int16_t v0; // ax
  int16_t v3; // [esp+4h] [ebp-14h]
  int16_t i; // [esp+Ch] [ebp-Ch]
  int16_t v5; // [esp+10h] [ebp-8h]

  v3 = GetMouseX_123ABA();
  v0 = GetMouseY_123AE7();
  if ( !helpListCount_1844DA )
    return 1;
  for ( i = 0; ; ++i )
  {
    if ( i >= helpListCount_1844DA )
      return 1;
    v5 = 5 * i;
    if ( *(int16_t *)(2 * (int16_t)(5 * i) + helpList_1B0838) != -1
      && v3 >= *(int16_t *)(2 * v5 + helpList_1B0838 + 2)
      && v3 <= *(int16_t *)(2 * v5 + helpList_1B0838 + 6)
      && v0 >= *(int16_t *)(2 * v5 + helpList_1B0838 + 4)
      && v0 <= *(int16_t *)(2 * v5 + helpList_1B0838 + 8) )
    {
      break;
    }
  }
  ShowHelpPage_A59A1(*(int16_t *)(2 * v5 + helpList_1B0838));   /* 119821 [dword_1A8838 + 2 * var_8] */
  return 0;
}
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1B0838: using guessed type int helpList_1B0838;


//----- (00119861) --------------------------------------------------------
int16_t SaveFieldState_119861()
{
  dword_1B0828 = numFields_1B3E0E;
  dword_1B0830 = dword_1B3E10 >> 16;
  dword_1B0834 = dword_18448E >> 16;
  dword_1B0820 = word_1844A6;   /* wave 179: asm 0x1198A0 `mov eax, dword ptr unk_17C4A4; sar eax, 10h` */
  dword_1B082C = *(int *)((char *)&dword_1844C6 + 2) >> 16;
  dword_1B0824 = dword_1844CE >> 16;
  fields_184480 = (_UNKNOWN *)((char *)fields_184480 + 55 * numFields_1B3E0E);
  maxFields_18447E -= numFields_1B3E0E;
  return ClearFields_11C2F0();
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1844C6: using guessed type int dword_1844C6;
// 1844CE: using guessed type int dword_1844CE;
// 1B0820: using guessed type int dword_1B0820;
// 1B0824: using guessed type int dword_1B0824;
// 1B0828: using guessed type int dword_1B0828;
// 1B082C: using guessed type int dword_1B082C;
// 1B0830: using guessed type int dword_1B0830;
// 1B0834: using guessed type int dword_1B0834;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (001198F9) --------------------------------------------------------
void *RestoreFieldState_1198F9()
{
  void *result; // eax

  numFields_1B3E0E = dword_1B0828;
  HIWORD(dword_1B3E10) = dword_1B0830;
  HIWORD(dword_18448E) = dword_1B0834;
  word_1844A6 = dword_1B0820;
  word_1844CA = dword_1B082C;
  HIWORD(dword_1844CE) = dword_1B0824;
  result = off_184484;
  fields_184480 = off_184484;
  maxFields_18447E = 250;
  return result;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 184484: using guessed type _UNKNOWN *off_184484;
// 18448E: using guessed type int dword_18448E;
// 1844A6: using guessed type int16_t word_1844A6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 1B0820: using guessed type int dword_1B0820;
// 1B0824: using guessed type int dword_1B0824;
// 1B0828: using guessed type int dword_1B0828;
// 1B082C: using guessed type int dword_1B082C;
// 1B0830: using guessed type int dword_1B0830;
// 1B0834: using guessed type int dword_1B0834;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (00119D61) --------------------------------------------------------
int sub_119D61( int a1, int a2, int a3)
{
  int result; // eax
  int16_t i; // [esp+Ch] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 6 )
      break;
    sub_11C358(i + a1 + 3, a2 + 2, *(_BYTE *)(a3 + i + 1));
    sub_11C358(i + a1 + 3, a2 + 3, *(_BYTE *)(a3 + i + 1));
  }
  return result;
}


//----- (0011A2C8) --------------------------------------------------------
int sub_11A2C8()
{
  int result; // eax
  int v1 = 0; // eax
  int v2; // edx
  int v3 = 0; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  _BYTE v7[200]; // [esp+0h] [ebp-E0h] BYREF
  int v8; // [esp+C8h] [ebp-18h]
  int v9; // [esp+CCh] [ebp-14h]
  int v10; // [esp+D0h] [ebp-10h]
  int i; // [esp+D4h] [ebp-Ch]
  int v12; // [esp+D8h] [ebp-8h]
  int v13; // [esp+DCh] [ebp-4h]

  sub_11A7B9();
  for ( i = 0; ; ++i )
  {
    result = (uint8_t)byte_1B3E1C;
    if ( (uint8_t)byte_1B3E1C <= (int16_t)i )
      break;
    if ( *(_BYTE *)(intptr_t)*(uint32_t *)(dword_1B081C + 40 * (int16_t)i) )
    {
      SetFontStyle_120BB5(*(uint8_t *)(40 * (int16_t)i + dword_1B081C + 37), 40 * (int16_t)i + dword_1B081C + 13);
      LOWORD(v1) = GetFontHeight_122259();
      v13 = v1;
      v2 = 40 * (int16_t)i + dword_1B081C;
      LOWORD(v2) = *(_WORD *)(v2 + 10) - *(_WORD *)(v2 + 6);
      v12 = v2 + 1;
      Print_1212B3(
        word_184475 + *(_WORD *)(dword_1B081C + 40 * (int16_t)i + 4),
        HIWORD(*(_DWORD *)(40 * (int16_t)i + dword_1B081C + 4)),
        *(_DWORD *)(40 * (int16_t)i + dword_1B081C));
    }
    if ( dword_1B3E02 >> 16 != -1
      && *(_BYTE *)(40 * (dword_1B3E02 >> 16) + dword_1B081C + 39)
      && (_WORD)i == HIWORD(dword_1B3E02) )
    {
      SetFontStyle_120BB5(*(uint8_t *)(40 * (int16_t)i + dword_1B081C + 37), 40 * (int16_t)i + dword_1B081C + 13);
      LOWORD(v3) = GetFontHeight_122259();
      v13 = v3;
      v4 = dword_1B081C + 40 * (int16_t)i;
      LOWORD(v4) = *(_WORD *)(v4 + 10) - *(_WORD *)(v4 + 6);
      v12 = v4 + 1;
      if ( strlen(*(_DWORD *)(dword_1B081C + 40 * (dword_1B3E02 >> 16))) < 200 && (uint8_t)byte_1B3E1B < 0xC8u )
      {
        strcpy(v7, *(_DWORD *)(dword_1B081C + 40 * (dword_1B3E02 >> 16)));
        v7[(uint8_t)byte_1B3E1B] = 0;
        v10 = GetStringWidth_12066F((int)v7);
      }
      else
      {
        v10 = GetStringWidth_12066F(*(_DWORD *)(dword_1B081C + 40 * (dword_1B3E02 >> 16)));
      }
      v5 = 40 * (dword_1B3E02 >> 16) + dword_1B081C;
      LOWORD(v5) = *(_WORD *)(v5 + 4);
      v8 = v10 + v5;
      v6 = dword_1B081C + 40 * (dword_1B3E02 >> 16);
      LOWORD(v6) = *(_WORD *)(v6 + 6);
      v9 = v13 + v6;
      if ( byte_184479 )
        sub_119D61(v8, v9, dword_1B081C + 40 * (dword_1B3E02 >> 16) + 13);
    }
  }
  return result;
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 14432F: using guessed type int strlen(_DWORD);
// 184475: using guessed type int16_t word_184475;
// 184479: using guessed type char byte_184479;
// 1B081C: using guessed type int dword_1B081C;
// 1B3E02: using guessed type int dword_1B3E02;
// 1B3E1B: using guessed type char byte_1B3E1B;
// 1B3E1C: using guessed type char byte_1B3E1C;


//----- (0011A558) --------------------------------------------------------
int sub_11A558()
{
  int16_t v0; // ax
  int16_t v1; // ax
  int16_t v3; // [esp+0h] [ebp-14h]
  int v4; // [esp+4h] [ebp-10h]
  int16_t v6; // [esp+Ch] [ebp-8h]
  _BOOL1 i; // [esp+10h] [ebp-4h]

  for ( i = 0; !i; i = v6 || v1 )
  {
    v0 = (uint8_t)KeyPressed_12C392();
    v6 = v0;
    v1 = GetMouseButtons_124075();
    v3 = v1;
  }
  v4 = ReadKey_12C2E1();
  if ( v3 )
    return -1;
  else
    return v4;
}
// 11A5B3: v3 (stack slot) is unset on one path - the original reads the same uninitialized slot there


//----- (0011A5D0) --------------------------------------------------------
int sub_11A5D0( int a1, int a2)
{
  int v4; // [esp+Ch] [ebp-Ch]
  int i; // [esp+10h] [ebp-8h]
  char v6; // [esp+14h] [ebp-4h]

  v6 = sub_11A6C4(a1, a2, (int16_t *)&dword_1B3E02 + 1, &byte_1B3E1B, &byte_1B3E1D);
  v4 = -1;
  if ( !v6 )
  {
    for ( i = 0; (int16_t)i < numFields_1B3E0E && !v6; ++i )
    {
      if ( a1 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i)
        && a1 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 4)
        && a2 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 2)
        && a2 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 6) )
      {
        v6 = 1;
        v4 = i;
      }
    }
  }
  return v4;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E02: using guessed type int dword_1B3E02;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E1B: using guessed type char byte_1B3E1B;
// 1B3E1D: using guessed type char byte_1B3E1D;


//----- (0011A6C4) --------------------------------------------------------
char sub_11A6C4( int a1, int a2, int16_t *a3, _BYTE *a4, _BYTE *a5)
{
  int16_t i; // [esp+10h] [ebp-Ch]
  char v8; // [esp+14h] [ebp-8h]

  v8 = 0;
  for ( i = 0; (uint8_t)byte_1B3E1C > i && !v8; ++i )
  {
    if ( a1 >= *(int16_t *)(40 * i + dword_1B081C + 4)
      && a1 < *(int16_t *)(40 * i + dword_1B081C + 8)
      && a2 >= *(int16_t *)(40 * i + dword_1B081C + 6)
      && a2 < *(int16_t *)(40 * i + dword_1B081C + 10) )
    {
      *a3 = i;
      *a4 = strlen(*(_DWORD *)(40 * i + dword_1B081C));
      *a5 = i;
      v8 = 1;
    }
  }
  return v8;
}
// 14432F: using guessed type int strlen(_DWORD);
// 1B081C: using guessed type int dword_1B081C;
// 1B3E1C: using guessed type char byte_1B3E1C;


//----- (0011A7B9) --------------------------------------------------------
int sub_11A7B9()
{
  int result; // eax
  int16_t i; // [esp+0h] [ebp-8h]

  for ( i = 0; ; ++i )
  {
    result = (uint8_t)byte_1B3E1C;
    if ( (uint8_t)byte_1B3E1C <= i )
      break;
    if ( byte_1B3E1D == i && *(_BYTE *)(40 * i + dword_1B081C + 38) )
      memcpy(40 * i + dword_1B081C + 13, 40 * i + dword_1B081C + 29, 8);
    else
      memcpy(40 * i + dword_1B081C + 13, 40 * i + dword_1B081C + 21, 8);
  }
  return result;
}
// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 1B081C: using guessed type int dword_1B081C;
// 1B3E1C: using guessed type char byte_1B3E1C;
// 1B3E1D: using guessed type char byte_1B3E1D;


//----- (0011A92E) --------------------------------------------------------
int sub_11A92E(
        int a1,
        int a2,
        int a3,
        int a4,
        int a5,
        int a6, int a7, int a8,
        _BYTE *a9, int a10)
{
  int v10; // eax
  char v12[80]; // [esp+0h] [ebp-68h] BYREF
  int v13; // [esp+50h] [ebp-18h]
  int v14; // [esp+54h] [ebp-14h]
  int v15; // [esp+58h] [ebp-10h]
  int v16; // [esp+5Ch] [ebp-Ch]
  int v17; // [esp+60h] [ebp-8h]

  if ( g_orion150 )   /* 1.50: every call goes through sub_1E02FE */
    a9 = (_BYTE *)sub_1E6D6F((char *)a9);
  v13 = a1;
  v14 = a2;
  v15 = a3;
  v16 = a4;
  if ( numFields_1B3E0E > maxFields_18447E )
  {
    sprintf(v12, "Maximum number of button fields exceeded (%d)", *(int *)((char *)&dword_18447A + 2) >> 16);
    ExitWithMessage_126487(v12, a2);
  }
  v17 = 0;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = v13;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = v14;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a5;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = v15;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = v16;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = GetFontColors_12222E();
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a10;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a6;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = sub_12B6D4(a6);
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a9;
  if ( !g_orion150 && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) > 0x60u   /* 1.50 11AACD: jmp - the hotkey letter stays lower case */
    && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) < 0x7Bu )
  {
    *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) -= 32;
  }
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a8;
  v10 = 55 * numFields_1B3E0E;
  *(_WORD *)((char *)fields_184480 + v10 + 8) = 13;
  LOWORD(v10) = ++numFields_1B3E0E;
  return v10 - 1;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 18447A: using guessed type int dword_18447A;
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (0011AB8A) --------------------------------------------------------
char sub_11AB8A( int a1)
{
  char v2; // [esp+8h] [ebp-8h]

  v2 = -1;
  switch ( a1 )
  {
    case 4096:
      v2 = 81;
      break;
    case 4352:
      v2 = 87;
      break;
    case 4608:
      v2 = 69;
      break;
    case 4864:
      v2 = 82;
      break;
    case 5120:
      v2 = 84;
      break;
    case 5376:
      v2 = 89;
      break;
    case 5632:
      v2 = 85;
      break;
    case 5888:
      v2 = 73;
      break;
    case 6144:
      v2 = 79;
      break;
    case 6400:
      v2 = 80;
      break;
    case 7680:
      v2 = 65;
      break;
    case 7936:
      v2 = 83;
      break;
    case 8192:
      v2 = 68;
      break;
    case 8448:
      v2 = 70;
      break;
    case 8704:
      v2 = 71;
      break;
    case 8960:
      v2 = 72;
      break;
    case 9216:
      v2 = 74;
      break;
    case 9472:
      v2 = 75;
      break;
    case 9728:
      v2 = 76;
      break;
    case 11264:
      v2 = 90;
      break;
    case 11520:
      v2 = 88;
      break;
    case 11776:
      v2 = 67;
      break;
    case 12032:
      v2 = 86;
      break;
    case 12288:
      v2 = 66;
      break;
    case 12544:
      v2 = 78;
      break;
    case 12800:
      v2 = 77;
      break;
    case 30720:
      v2 = 48;
      break;
    case 30976:
      v2 = 49;
      break;
    case 31232:
      v2 = 50;
      break;
    case 31488:
      v2 = 51;
      break;
    case 31744:
      v2 = 52;
      break;
    case 32000:
      v2 = 53;
      break;
    case 32256:
      v2 = 54;
      break;
    case 32512:
      v2 = 55;
      break;
    default:
      return v2;
  }
  return v2;
}


//----- (0011ADB4) --------------------------------------------------------
int sub_11ADB4(int a1, int a2)
{
  int v2; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aYouExceededThe, a2);
  memset((char *)fields_184480 + 55 * numFields_1B3E0E, 0, 55);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = -1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = -1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = -1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = -1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 8;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = 0;
  v2 = strlen(a1);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = v2;
  word_1844DC = 1;
  LOWORD(v2) = ++numFields_1B3E0E;
  return v2 - 1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 14432F: using guessed type int strlen(_DWORD);
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1844DC: using guessed type int16_t word_1844DC;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (0011AEF7) --------------------------------------------------------
int sub_11AEF7()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= numFields_1B3E0E )
      break;
    if ( *(int *)((char *)fields_184480 + 55 * (int16_t)i + 6) >> 16 == 8 )
      *(_WORD *)((char *)fields_184480 + 55 * (int16_t)i + 28) = 0;
  }
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (0011AF64) --------------------------------------------------------
int sub_11AF64( int a1)
{
  int i; // [esp+8h] [ebp-10h]
  int v3; // [esp+10h] [ebp-8h]

  v3 = -1;
  for ( i = 0; (int16_t)i < numFields_1B3E0E && (int16_t)v3 == -1; ++i )
  {
    if ( *(int *)((char *)fields_184480 + 55 * (int16_t)i + 6) >> 16 == 8
      && *(uint8_t *)(*(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 28)
                            + *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)i + 24)) == a1
      && ++*(_WORD *)((char *)fields_184480 + 55 * (int16_t)i + 28) == *(_WORD *)((char *)fields_184480 + 55 * (int16_t)i + 32) )
    {
      v3 = i;
    }
  }
  return v3;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (0011B05A) --------------------------------------------------------
int16_t sub_11B05A(char *a1, int a2)
{
  char *v2; // eax
  int16_t v3; // ax
  int v4; // edx
  int v5; // ebx
  int16_t v7; // [esp+4h] [ebp-28h]
  int16_t v8; // [esp+8h] [ebp-24h]
  int16_t v9; // [esp+Ch] [ebp-20h]
  int v10; // [esp+18h] [ebp-14h]
  int v11; // [esp+18h] [ebp-14h]

  v9 = (int16_t)a1;
  if ( !(_WORD)dword_1844E6 )
    return (int16_t)a1;
  LOWORD(a1) = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)a1 + 8);
  if ( (uint16_t)a1 < 3u )
  {
    if ( !(_WORD)a1 )
      goto LABEL_16;
    if ( (uint16_t)a1 <= 1u )
    {
      if ( !a2 || *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 32) == 1 )
      {
        sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
        FlicDraw_12A478(
          *(_WORD *)((char *)fields_184480 + 55 * v9),
          HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
          *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
        a1 = (char *)fields_184480 + 55 * v9;
        if ( *((_DWORD *)a1 + 6) )
        {
          a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
          if ( !*a1 )
            goto LABEL_65;
        }
        return (int16_t)a1;
      }
      if ( *(_WORD *)((char *)fields_184480 + 55 * v9 + 36) )
      {
        FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44), 1);
      }
      else
      {
        sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
        FlicDraw_12A478(
          *(_WORD *)((char *)fields_184480 + 55 * v9),
          HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
          *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
      }
      FlicDraw_12A478(
        *(_WORD *)((char *)fields_184480 + 55 * v9),
        HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
        *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
      a1 = (char *)fields_184480 + 55 * v9;
      if ( !*((_DWORD *)a1 + 6) )
        return (int16_t)a1;
      a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
      if ( *a1 )
        return (int16_t)a1;
    }
    else
    {
      if ( !*PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 32) && a2 != 1 )
      {
        sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
        FlicDraw_12A478(
          *(_WORD *)((char *)fields_184480 + 55 * v9),
          HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
          *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
        a1 = (char *)fields_184480 + 55 * v9;
        if ( *((_DWORD *)a1 + 6) )
        {
          a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
          if ( !*a1 )
            goto LABEL_65;
        }
        return (int16_t)a1;
      }
      if ( *(_WORD *)((char *)fields_184480 + 55 * v9 + 36) )
      {
        FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44), 1);
      }
      else
      {
        sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
        FlicDraw_12A478(
          *(_WORD *)((char *)fields_184480 + 55 * v9),
          HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
          *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
      }
      FlicDraw_12A478(
        *(_WORD *)((char *)fields_184480 + 55 * v9),
        HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
        *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
      a1 = (char *)fields_184480 + 55 * v9;
      if ( !*((_DWORD *)a1 + 6) )
        return (int16_t)a1;
      a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
      if ( *a1 )
        return (int16_t)a1;
    }
LABEL_72:
    SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v9 + 8) >> 16, *(_DWORD *)((char *)fields_184480 + 55 * v9 + 12));
    v11 = (GetFontHeight_122259() - 1) / 2;
    LOWORD(a1) = PrintCentered_1210FD(
                   *(_WORD *)((char *)fields_184480 + 55 * v9)
                 + ((*(int *)((char *)fields_184480 + 55 * v9 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v9)) / 2
                 + dword_184492,
                   HIWORD(dword_184492)
                 + ((*(int *)((char *)fields_184480 + 55 * v9 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v9) >> 16))
                 / 2
                 + HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9))
                 - v11,
                   *(_DWORD *)((char *)fields_184480 + 55 * v9 + 24));
    return (int16_t)a1;
  }
  if ( (uint16_t)a1 <= 3u )
  {
    if ( a2 )
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 32) = *(_WORD *)((char *)fields_184480 + 55 * v9 + 28);
    else
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 32) = -1000;
    if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 32) != *(_WORD *)((char *)fields_184480 + 55 * v9 + 28) )
    {
      sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
      FlicDraw_12A478(
        *(_WORD *)((char *)fields_184480 + 55 * v9),
        HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
        *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
      a1 = (char *)fields_184480 + 55 * v9;
      if ( *((_DWORD *)a1 + 6) )
      {
        a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
        if ( !*a1 )
          goto LABEL_65;
      }
      return (int16_t)a1;
    }
    if ( *(_WORD *)((char *)fields_184480 + 55 * v9 + 36) )
    {
      FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44), 1);
    }
    else
    {
      sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
      FlicDraw_12A478(
        *(_WORD *)((char *)fields_184480 + 55 * v9),
        HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
        *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
    }
    FlicDraw_12A478(
      *(_WORD *)((char *)fields_184480 + 55 * v9),
      HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9)),
      *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
    a1 = (char *)fields_184480 + 55 * v9;
    if ( !*((_DWORD *)a1 + 6) )
      return (int16_t)a1;
    a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
    if ( *a1 )
      return (int16_t)a1;
    goto LABEL_72;
  }
  if ( (uint16_t)a1 < 6u )
  {
    if ( (_WORD)a1 == 4 )
    {
      LOWORD(a1) = a2;
      if ( a2 == 1 )
        LOWORD(a1) = sub_1160AE(v9);
    }
    return (int16_t)a1;
  }
  if ( (uint16_t)a1 <= 6u )
  {
    LOWORD(a1) = a2;
    if ( a2 == 1 )
      LOWORD(a1) = sub_1156E2(v9);
    return (int16_t)a1;
  }
  if ( (uint16_t)a1 < 0xCu )
    return (int16_t)a1;
  if ( (uint16_t)a1 <= 0xCu )
  {
    LOWORD(dword_1B3E14) = sub_123FFB();
    LOWORD(a1) = a2;
    if ( a2 == 1 )
    {
      v4 = *(int16_t *)((char *)fields_184480 + 55 * v9);
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 36) = (GetMouseX_123ABA() + ((int16_t)dword_1B3E14) - v4)
                                                      / (*(int *)((char *)fields_184480 + 55 * v9 + 26) >> 16);
      v5 = *(int *)((char *)fields_184480 + 55 * v9) >> 16;
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 40) = (((int16_t)dword_1B3E14) + GetMouseY_123AE7() - v5)
                                                      / (*(int *)((char *)fields_184480 + 55 * v9 + 30) >> 16);
      /* vlna 89: tato ctyri cteni slotu +36/+40 byla `**(int16_t **)(...)`,
         tedy 8 B ze slotu a DVOJI dereference. asm ma `mov eax, [eax+24h] /
         movsx eax, word ptr [eax]` - ctyrbajtovy ukazatel a JEDNA dereference.
         Zapisy na tychz slotech uz PORT_PTR32 pouzivaly, takze si cteni se
         zapisem odporovalo -> pad na cteni z 0xFFFFFFFFFFFFFFFF. */
      if ( *PORT_PTR32(int16_t *, (char *)fields_184480 + 55 * v9 + 36) > ((*(int *)((char *)fields_184480 + 55 * v9 + 2) >> 16)
                                                              - *(int16_t *)((char *)fields_184480 + 55 * v9))
                                                             / (*(int *)((char *)fields_184480 + 55 * v9 + 26) >> 16) )
        *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 36) = ((*(int *)((char *)fields_184480 + 55 * v9 + 2) >> 16)
                                                         - *(int16_t *)((char *)fields_184480 + 55 * v9))
                                                        / (*(int *)((char *)fields_184480 + 55 * v9 + 26) >> 16);
      if ( *PORT_PTR32(int16_t *, (char *)fields_184480 + 55 * v9 + 40) > ((*(int *)((char *)fields_184480 + 55 * v9 + 4) >> 16)
                                                              - (*(int *)((char *)fields_184480 + 55 * v9) >> 16))
                                                             / (*(int *)((char *)fields_184480 + 55 * v9 + 30) >> 16) )
        *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 40) = ((*(int *)((char *)fields_184480 + 55 * v9 + 4) >> 16)
                                                         - (*(int *)((char *)fields_184480 + 55 * v9) >> 16))
                                                        / (*(int *)((char *)fields_184480 + 55 * v9 + 30) >> 16);
      if ( *PORT_PTR32(int16_t *, (char *)fields_184480 + 55 * v9 + 36) < 0 )
        *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v9 + 36) = 0;
      a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 40);
      if ( *(int16_t *)a1 < 0 )
      {
        a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 40);
        *(_WORD *)a1 = 0;
      }
    }
    return (int16_t)a1;
  }
  if ( (_WORD)a1 != 13 )
    return (int16_t)a1;
LABEL_16:
  v2 = (char *)fields_184480 + 55 * v9;
  if ( *(int *)(v2 + 6) >> 16 == 13 )
  {
    v7 = *((_WORD *)v2 + 14);
    v3 = *(_WORD *)((char *)fields_184480 + 55 * v9 + 32);
  }
  else
  {
    v7 = *(_WORD *)v2;
    v3 = *(_WORD *)((char *)fields_184480 + 55 * v9 + 2);
  }
  v8 = v3;
  if ( !a2 )
  {
    sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
    FlicDraw_12A478(v7, v8, *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
    a1 = (char *)fields_184480 + 55 * v9;
    if ( !*((_DWORD *)a1 + 6) )
      return (int16_t)a1;
    a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
    if ( *a1 )
      return (int16_t)a1;
LABEL_65:
    SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v9 + 8) >> 16, *(_DWORD *)((char *)fields_184480 + 55 * v9 + 12));
    v10 = (GetFontHeight_122259() - 1) / 2;
    LOWORD(a1) = PrintCentered_1210FD(
                   ((*(int *)((char *)fields_184480 + 55 * v9 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v9)) / 2
                 + *(_WORD *)((char *)fields_184480 + 55 * v9),
                   HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v9))
                 + ((*(int *)((char *)fields_184480 + 55 * v9 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v9) >> 16))
                 / 2
                 - v10,
                   *(_DWORD *)((char *)fields_184480 + 55 * v9 + 24));
    return (int16_t)a1;
  }
  if ( *(_WORD *)((char *)fields_184480 + 55 * v9 + 36) )
  {
    FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44), 1);
  }
  else
  {
    sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
    FlicDraw_12A478(v7, v8, *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
  }
  FlicDraw_12A478(v7, v8, *(_DWORD *)((char *)fields_184480 + 55 * v9 + 44));
  a1 = (char *)fields_184480 + 55 * v9;
  if ( *((_DWORD *)a1 + 6) )
  {
    a1 = PORT_PTR32(char *, (char *)fields_184480 + 55 * v9 + 24);
    if ( !*a1 )
      goto LABEL_72;
  }
  return (int16_t)a1;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 184492: using guessed type int dword_184492;
// 1844E6: using guessed type int dword_1844E6;
// 1B3E10: using guessed type int dword_1B3E10;
// 1B3E14: using guessed type int dword_1B3E14;


//----- (0011C2F0) --------------------------------------------------------
int16_t ClearFields_11C2F0()
{
  numFields_1B3E0E = 1;
  HIWORD(dword_1B3E10) = 0;
  HIWORD(dword_18448E) = -1;
  word_1844A6 = 0;
  word_1844CA = 0;
  HIWORD(dword_1844CE) = -1;
  word_1844DC = 0;
  Hook150_1E700F();   /* 1.50 11C347 */
  return sub_123C84();
}
// 18448E: using guessed type int dword_18448E;
// 1844A6: using guessed type int16_t word_1844A6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 1844DC: using guessed type int16_t word_1844DC;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (0011C358) --------------------------------------------------------
char sub_11C358( int a1, int a2, int a3)
{
  int16_t v4; // [esp+0h] [ebp-Ch]

  v4 = a1;
  if ( a1 >= SHIWORD(dword_1BBA4A) && a1 <= (int16_t)dword_1BBA4E )
  {
    LOBYTE(a1) = a2;
    if ( a2 >= SHIWORD(dword_1BBA4E) )
    {
      LOBYTE(a1) = a2;
      if ( a2 <= (int16_t)dword_1BBA52 )
        LOBYTE(a1) = PutPixel_12972D(v4, a2, a3);
    }
  }
  return a1;
}
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0011C3C5) --------------------------------------------------------
int sub_11C3C5( int a1, int a2, int a3, int16_t *a4, _BYTE *a5, int a6)
{
  char *v6; // eax
  int16_t v8; // [esp+10h] [ebp-Ch]

  v8 = a2;
  // PORT (vlna 90): TADY SE ZTRACELO OREZAVANI TEXTU (a s nim i duplicitni
  // "Stardate: 3500.0" u horniho okraje herni mapy). asm dela
  //     mov eax, off_17C5D4+2 / sar eax, 10h / cmp eax, 1
  // coz je cteni HORNI pulky dwordu na 0x1845D6, tedy `clippingEnabled_1845D8` -
  // priznak "orezavat" (EnableClipping_12B634 ho nastavi na 1, DisableClipping_12B65C na 0).
  // Tataz past jako v SetWindow_128AB6 (vlna 26) a PrintDisplay_1212EB (vlna 78): v
  // originale lezi `off_1845D4` (4 B) a `clippingEnabled_1845D8` v pameti za sebou, v
  // portu je `off_1845D4` samostatny OSMIbajtovy ukazatel, takze se cetla
  // jeho horni pulka (= 0) a orezavaci vetev se NIKDY nepouzila.
  // Zmereno v dosboxu (SAVE10.GAM pres CONTINUE, DUMPMEM 0x452044 pred a po
  // volani PrintRight_1210B7(639, 0, "Stardate: 3500.0") v DrawMainScreenView_84555): original ten
  // text opravdu kresli, ale do framebufferu nezapise ANI JEDEN pixel -
  // sub_122309 ho zahodi uz na vstupni podmince (y=0 lezi nad orezem 22..421).
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( a1 < SHIWORD(dword_1BBA4A) )
      return -1000;
    if ( *a4 + a1 > (int16_t)dword_1BBA4E )
      return -1000;
    if ( (int16_t)a2 < SHIWORD(dword_1BBA4E) )
      return -1000;
    a2 = a4[1] + (int16_t)a2;
    if ( a2 > (int16_t)dword_1BBA52 )
      return -1000;
  }
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, (uint16_t)a2);
  InitPictureField_114FBA(a1, v8, a3, a4, a5, a6);
  v6 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v6 + 4) = 0;
  LOWORD(v6) = ++numFields_1B3E0E;
  return (int)(v6 - 1);
}
// 11C3C5: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1845D4: using guessed type char *off_1845D4;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;


//----- (0011C4C1) --------------------------------------------------------
int RunListMenu_11C4C1( int a1, int a2, int a3,
        int a4,
        _BYTE *a5,
        int a6,
        int16_t *a7,
        int a8, int a9,
        int64_t a10,
        int a11,
        int a12,
        int a13)
{
  int16_t v13; // ax
  int v14; // eax
  int16_t v15; // ax
  int v18; // [esp+10h] [ebp-4Ch]
  bool v19; // [esp+10h] [ebp-4Ch]
  int v20; // [esp+14h] [ebp-48h]
  int i; // [esp+14h] [ebp-48h]
  int v22; // [esp+18h] [ebp-44h]
  int v23; // [esp+18h] [ebp-44h]
  int v24; // [esp+1Ch] [ebp-40h]
  int v25; // [esp+20h] [ebp-3Ch]
  int16_t v26; // [esp+24h] [ebp-38h]
  int v27; // [esp+2Ch] [ebp-30h]
  int v28; // [esp+30h] [ebp-2Ch]
  int v29; // [esp+30h] [ebp-2Ch]
  int v30; // [esp+38h] [ebp-24h]
  char *v31; // [esp+40h] [ebp-1Ch]
  char *v33; // [esp+48h] [ebp-14h]
  char *v34; // [esp+4Ch] [ebp-10h]
  int16_t v35; // [esp+50h] [ebp-Ch]
  int v36; // [esp+54h] [ebp-8h] BYREF

  byte_184474 = 0;
  LOWORD(off_184496) = 1;
  sub_117174(1);
  ClearFields_11C2F0();
  v25 = GetFontHeight_122259();
  v24 = sub_122286() + v25;
  v18 = 0;
  v20 = 0;
  v22 = 0;
  v26 = a2;
  v28 = -1;
  while ( !v18 )
  {
    if ( *a5 )
    {
      if ( !v22 && (*(_BYTE *)(v20 + a8) || !a8) )
      {
        v28 = v20;
        v22 = 1;
      }
      v26 += v24;
      if ( a8 )
        sub_11C83D(a1, v26, a3, (int)a5, *(char *)(v20 + a8), (int)a7, v20, a9, a10, a11, a12, &unk_17A59C, a13);
      else
        sub_11C83D(a1, v26, a3, (int)a5, 1, (int)a7, v20, a9, a10, a11, a12, &unk_17A59C, a13);
      ++v20;
    }
    else
    {
      v18 = 1;
    }
    a5 += a6;
  }
  v23 = v20;
  v35 = GetFontIndex_122201();
  v33 = GetFontColors_12222E();
  v34 = sub_1222B3();
  v31 = sub_1222DE();
  SetFontStyle_120BB5(v35, (int)v33);
  for ( i = 0; i < 8; ++i )
  {
    byte_1B070C[i] = v33[i];
    byte_1B0714[i] = v31[i];
    byte_1B0704[i] = v34[i];
  }
  v36 = 0;
  v13 = (uint16_t)sub_11C83D(a1, a2, a3, a4, 1, (int)&v36, 1, 0, 0, 0, 0, &unk_17A59C, dword_18447A);
  v27 = v13;
  if ( *a7 < 0 || *a7 >= v23 || *a7 < v28 )
  {
    if ( v28 >= 0 && v28 < v23 )
    {
      a2 = *((uint8_t *)fields_184480 + 55 * v28 + 83);
      *a7 = a2;
    }
    else
    {
      *a7 = -1;
    }
  }
  while ( 1 )
  {
    MarkTime_12C2A0();
    v15 = GetInput_1171AB(0, a2, a3, a4);
    v29 = v15;
    v19 = v15 != 0;
    if ( v15 > 0 && !*(_BYTE *)(v15 + a8 - 1) && a8 || v15 == v27 )
      v19 = 0;
    if ( byte_184474 == 1 )
      v19 = 1;
    if ( v19 )
      break;
    SetPageOff_124D41();
    CallAutoFunction_1192D1();
    if ( word_1844A8 )
    {
      v30 = (int16_t)GetHoverField_114177();
      if ( v30 != v27 && v30 > 0 )
      {
        a2 = *((uint8_t *)fields_184480 + 55 * v30 + 28);
        *a7 = a2;
      }
    }
    TogglePages_124ECB();
    ReleaseTime_12C2C6((int)off_184496 >> 16);
  }
  ClearFields_11C2F0();
  LOWORD(off_184496) = 0;
  word_1844A8 = 1;
  sub_123C48();
  sub_123C84();
  if ( v29 >= 0 )
    return v29 - 1;
  else
    return -1;
}
// 11C4C1: could not find valid save-restore pair for ebx
// 11C71C: conditional instruction was optimized away because %var_4C.4==0
// 184474: using guessed type char byte_184474;
// 18447A: using guessed type int dword_18447A;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 184496: using guessed type _UNKNOWN *off_184496;
// 1844A8: using guessed type int16_t word_1844A8;


//----- (0011C817) --------------------------------------------------------
void sub_11C817()
{
  byte_184474 = 1;
}
// 184474: using guessed type char byte_184474;


//----- (0011C83D) --------------------------------------------------------
char *sub_11C83D( int a1, int a2, int a3,
        int a4, int a5,
        int a6, int a7, int a8,
        int64_t a9,
        int a10,
        int a11,
        _BYTE *a12,
        int a13)
{
  char *v13; // eax

  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2 - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = byte_1B070C;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 20) = byte_1B0704;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 48) = &byte_1B0714;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3 + a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a2 + GetFontHeight_122259() + 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a7;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a12;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 18) = a5;
  if ( !g_orion150 && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) > 0x60u   /* 1.50 11C9B0: jmp - the hotkey letter stays lower case */
    && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) < 0x7Bu )
  {
    *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) -= 32;
  }
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a4;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a6;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 16) = a8;
  *(_QWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = a9;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a10;
  v13 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v13 + 4) = 10;
  LOWORD(v13) = ++numFields_1B3E0E;
  return v13 - 1;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B0714: using guessed type char byte_1B0714;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (0011CACE) --------------------------------------------------------
int sub_11CACE(int16_t *a1)
{
  int16_t v2; // [esp+0h] [ebp-68h]
  uint8_t v3; // [esp+4h] [ebp-64h]
  int16_t i; // [esp+44h] [ebp-24h]
  int v6; // [esp+50h] [ebp-18h]
  int v7; // [esp+50h] [ebp-18h]
  int v8; // [esp+58h] [ebp-10h]
  int16_t v9; // [esp+5Ch] [ebp-Ch]

  v6 = ReadKey_12C2E1();
  if ( (int16_t)dword_18448E >= numFields_1B3E0E )
    LOWORD(dword_18448E) = 0;
  v8 = v6;
  v9 = 0;
  switch ( (int16_t)v6 )
  {
    case 496:
      v9 = -1500;
      break;
    case 15104:
      v9 = -1001;
      break;
    case 15360:
      v9 = -1002;
      break;
    case 15616:
      v9 = -1003;
      break;
    case 15872:
      v9 = -1004;
      break;
    case 16128:
      v9 = -1005;
      break;
    case 16384:
      v9 = -1006;
      break;
    case 16640:
      v9 = -1007;
      break;
    case 16896:
      v9 = -1008;
      break;
    case 17152:
      v9 = -1009;
      break;
    case 17408:
      v9 = -1010;
      break;
    case 26624:
      v9 = -1101;
      break;
    case 26880:
      v9 = -1102;
      break;
    case 27136:
      v9 = -1103;
      break;
    case 27392:
      v9 = -1104;
      break;
    case 27648:
      v9 = -1105;
      break;
    case 27904:
      v9 = -1106;
      break;
    case 28160:
      v9 = -1107;
      break;
    case 28416:
      v9 = -1108;
      break;
    case 28672:
      v9 = -1109;
      break;
    case 28928:
      v9 = -1110;
      break;
    default:
      break;
  }
  if ( v9 >= 0 )
  {
    if ( word_1844DC && (v3 = sub_11AB8A(v6), v2 = sub_11AF64(v3), v2 > -1) )
    {
      *a1 = v2;
      return -1;
    }
    else
    {
      v7 = (int16_t)v6 % 256;
      if ( !(_WORD)v7 )
        v7 = v8;
      if ( !g_orion150 && (int16_t)v7 > 96 && (int16_t)v7 < 123 )   /* 1.50 11CD2D: jmp - the hotkey letter stays lower case */
        v7 -= 32;
      *a1 = *a1;
      for ( i = 0; i < numFields_1B3E0E; ++i )
      {
        if ( dword_1844CE >> 16 == -1 && *((uint8_t *)fields_184480 + 55 * i + 52) == (_WORD)v7 )
        {
          *a1 = i;
          break;
        }
      }
      if ( *((uint8_t *)fields_184480 + 55 * *a1 + 52) != (_WORD)v7 )
        return v8;
      return v7;
    }
  }
  else
  {
    *a1 = v9;
    return v6;
  }
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1844CE: using guessed type int dword_1844CE;
// 1844DC: using guessed type int16_t word_1844DC;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E14: using guessed type int dword_1B3E14;


//----- (0011CEF5) --------------------------------------------------------
// PORT (vlna 26 pokr. 43): funkce VRACI HODNOTU (index polozky, na kterou se
// kliklo). V asm konci `mov eax, [ebp+var_8]` a volajici GetInput_1171AB dela
// `call sub_11CEF5 / mov [ebp+var_C], eax` - IDA z ni presto udelala `void` a
// volajici pak cetl neinicializovanou promennou. Klasicky vzor "ztracena
// navratova hodnota" z katalogu chyb dekompilatoru.
// `v50` = asm var_8 (navratovy slot), `v49` = asm var_C (vysledek vetvi).
int sub_11CEF5(int a1, int a2, int a3, int a4)
{
  int v4 = 0; // eax
  int v5; // eax
  int v6 = 0; // eax
  int16_t v7; // dx
  int16_t v8; // ax
  uint16_t v9; // ax
  char *v10; // eax
  int v11; // eax
  uint16_t v12; // ax
  char *v13; // eax
  int v14; // eax
  int16_t v15; // ax
  int v16; // edx
  int v17; // eax
  int v18 = 0; // eax
  int16_t v19; // ax
  uint16_t v20; // ax
  char *v21; // eax
  int16_t v22; // ax
  uint16_t v23; // ax
  int v24; // eax
  char *v25; // eax
  int v26; // [esp+10h] [ebp-58h]
  int v27; // [esp+14h] [ebp-54h]
  int v28; // [esp+24h] [ebp-44h]
  int v29; // [esp+24h] [ebp-44h]
  int v30; // [esp+24h] [ebp-44h]
  int16_t m; // [esp+24h] [ebp-44h]
  int16_t k; // [esp+24h] [ebp-44h]
  int ii; // [esp+24h] [ebp-44h]
  int16_t i; // [esp+28h] [ebp-40h]
  int16_t j; // [esp+28h] [ebp-40h]
  int16_t jj; // [esp+28h] [ebp-40h]
  int16_t kk; // [esp+28h] [ebp-40h]
  int16_t n; // [esp+2Ch] [ebp-3Ch]
  int16_t v39; // [esp+30h] [ebp-38h]
  int16_t v40; // [esp+30h] [ebp-38h]
  int16_t v41; // [esp+30h] [ebp-38h]
  int16_t v42; // [esp+34h] [ebp-34h]
  int16_t v43; // [esp+34h] [ebp-34h]
  int16_t v44; // [esp+34h] [ebp-34h]
  int16_t v45; // [esp+38h] [ebp-30h]
  int16_t v46; // [esp+38h] [ebp-30h]
  int v47; // [esp+54h] [ebp-14h] BYREF
  int v48; // [esp+58h] [ebp-10h]
  int v49; // [esp+5Ch] [ebp-Ch]
  // PORT: v originale je var_8 na nekterych cestach neinicializovany
  // (viz `return` bez prirazeni nize) - tam cetl smeti ze zasobniku.
  // V portu ho nulujeme, aby chovani bylo urcite.
  int v50 = 0; // [esp+60h] [ebp-8h]
  char v51; // [esp+64h] [ebp-4h]

  v49 = 0;
  v51 = 0;
  v47 = 0;
  HIWORD(dword_18448E) = -1;
  word_1844A6 = 0;
  v39 = GetMouseX_123ABA();
  v42 = GetMouseY_123AE7();
  LOWORD(dword_1B3E14) = sub_123FFB();
  // PORT (vlna 26 pokr. 43): `KeyPressed_12C392` vraci v asm NULOVE ROZSIRENY EAX
  // (`xor eax, eax` + `mov al, ...`), takze volajici `test eax, eax` testuje
  // cistou 0/1. Dekompilat plnil jen spodni bajt (`LOBYTE(v4) = ...`) a
  // hornich 24 bitu nechaval NEINICIALIZOVANYCH - podminka "je pripravena
  // klavesa?" pak vychazela skoro vzdy jako splnena a hra se odsud nikdy
  // nedostala k vyhodnoceni MYSI. Zmereno: test zasahu okna probehl za 30 s
  // jen JEDNOU, proto klikani v menu nic nedelalo.
  v4 = (uint8_t)KeyPressed_12C392();
  if ( v4 )
  {
    v48 = sub_11CACE((int16_t *)&v47);
    if ( !(_WORD)v48 || (v47 & 0x8000u) != 0 || (int16_t)v48 == -1 )
    {
      SetMouseHandlerMoveButtons_12386C();
      v49 = v47;
      v51 = 1;
      goto LABEL_325;
    }
    if ( (int16_t)v48 == -31488 )
    {
      v5 = IsMemPoolReady_110B5C();
      if ( (int16_t)v5 != 1 )
        sub_1172B0(v5, a2);
    }
    if ( (int16_t)v48 == -31232 )
    {
      LOWORD(v6) = sub_123A30();
      sub_1101F0(v6, a2, a3, a4);
      v7 = GetMouseY_123AE7();
      v8 = GetMouseX_123ABA();
      SetMousePosition_123B14(v8, v7);
      sub_123A64();
    }
    if ( (int16_t)v48 == 283 && !word_1844B0 )
    {
      v49 = -1;
      v51 = 1;
      goto LABEL_325;
    }
    if ( (int16_t)v48 == 10592 && !IsMemPoolReady_110B5C() )
      word_1844CC = word_1844CC == 0;
    if ( (int16_t)v48 == 10622 && !IsMemPoolReady_110B5C() )
      LOWORD(dword_1844CE) = (_WORD)dword_1844CE == 0;
    if ( (_WORD)v47 && *((uint8_t *)fields_184480 + 55 * (int16_t)v47 + 52) == (_WORD)v48 )
    {
      if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 == 6 )
      {
        SetMouseHandlerMoveButtons_12386C();
        v49 = 0;
        goto LABEL_325;
      }
      sub_118FD4(v47, v39, v42);
      SetMouseHandlerMoveButtons_12386C();
      v9 = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v47 + 8);
      if ( v9 < 2u )
      {
        if ( v9 == 1 )
        {
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) )
            *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 0;
          else
            *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 1;
        }
      }
      else if ( v9 <= 2u )
      {
        if ( !*PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) )
          *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 1;
      }
      else if ( v9 == 9 )
      {
        HIWORD(dword_18448E) = -1;
        v10 = (char *)fields_184480 + 55 * (int16_t)v47;
        LOWORD(v10) = *((_WORD *)v10 + 12);
        v49 = (int)v10;
        goto LABEL_325;
      }
      if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 != 7
        && *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 != 8 )
      {
        sub_119325();
      }
      HIWORD(dword_18448E) = -1;
      v49 = v47;
      goto LABEL_325;
    }
    v11 = (int16_t)v48;
    if ( (int16_t)v48 == 7181 || (v11 = (int16_t)v48, (int16_t)v48 == -8179) )
    {
      if ( word_1844CA )
      {
        LOWORD(v11) = HIWORD(dword_1844CE);
        v28 = v11;
        sub_1203E4();
        if ( !(_WORD)off_1844B2 )
          sub_119325();
        HIWORD(dword_18448E) = -1;
        v49 = v28;
        word_1844CA = 0;
        HIWORD(dword_1844CE) = -1;
        goto LABEL_325;
      }
      v29 = GetFieldUnderMouse_113FB9();
      if ( !(_WORD)v29 )
      {
        v50 = 0;
        return v50;
      }
      if ( (int16_t)v29 > 0 )
      {
        if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v29 + 6) >> 16 == 11 )
        {
          if ( word_1844CA )
          {
            if ( HIWORD(dword_1844CE) == (_WORD)v29 )
            {
              for ( i = 0; byte_1B071C[i] && i < *(int16_t *)((char *)fields_184480 + 55 * (int16_t)v29 + 44); ++i )
                ;
              if ( i && byte_1B071B[i] == 95 )
                --i;
              byte_1B071C[i] = 0;
              LOWORD(dword_1844C6) = 0;
              HIWORD(dword_1844CE) = -1;
              strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v29 + 24), byte_1B071C);
            }
            else
            {
              sub_1203E4();
              dword_1844C6 = 0;
              HIWORD(dword_1844CE) = v29;
            }
          }
          else
          {
            strcpy(byte_1B071C, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v29 + 24));
            dword_1844C6 = 0;
            word_1844CA = 1;
            HIWORD(dword_1844CE) = v29;
          }
        }
        else if ( word_1844CA && *(int *)((char *)fields_184480 + 55 * (int16_t)v29 + 6) >> 16 != 11 )
        {
          for ( j = 0; byte_1B071C[j] && j < *(int16_t *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 44); ++j )
            ;
          if ( j && byte_1B071B[j] == 95 )
            --j;
          byte_1B071C[j] = 0;
          strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 24), byte_1B071C);
          LOWORD(dword_1844C6) = 0;
          word_1844CA = 0;
          HIWORD(dword_1844CE) = -1;
        }
      }
      if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v29 + 6) >> 16 != 6
        && *(int *)((char *)fields_184480 + 55 * (int16_t)v29 + 6) >> 16 != 11 )
      {
        sub_118FD4(v29, v39, v42);
      }
      SetMouseHandlerMoveButtons_12386C();
      v12 = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v29 + 8);
      if ( v12 < 2u )
      {
        if ( v12 == 1 )
        {
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v29 + 32) )
            *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v29 + 32) = 0;
          else
            *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v29 + 32) = 1;
        }
        goto LABEL_100;
      }
      if ( v12 <= 2u )
      {
        if ( !*PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v29 + 32) )
          *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v29 + 32) = 1;
        goto LABEL_100;
      }
      if ( v12 != 9 )
      {
LABEL_100:
        if ( !(_WORD)off_1844B2 )
          sub_119325();
        HIWORD(dword_18448E) = -1;
        v49 = v29;
        goto LABEL_325;
      }
      HIWORD(dword_18448E) = -1;
      v13 = (char *)fields_184480 + 55 * (int16_t)v29;
      LOWORD(v13) = *((_WORD *)v13 + 12);
      v49 = (int)v13;
      goto LABEL_325;
    }
    if ( (int16_t)v48 == 3371 || (int16_t)v48 == 3117 )
    {
      v30 = GetFieldUnderMouse_113FB9();
      if ( (_WORD)v30 )
      {
        if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v30 + 6) >> 16 == 6 )
        {
          if ( (int16_t)v48 == 3371 )
            sub_115994(v30);
          if ( (int16_t)v48 == 3117 )
            sub_115AC0(v30);
          SetMouseHandlerMoveButtons_12386C();
          HIWORD(dword_18448E) = -1;
          v49 = v30;
          goto LABEL_325;
        }
      }
    }
    if ( word_1844CA <= 0 )
      goto LABEL_167;
    switch ( (int16_t)v48 )
    {
      case 283:
        v14 = *(int *)((char *)&dword_1844C6 + 2) >> 16;
        if ( *(int *)((char *)&dword_1844C6 + 2) >> 16 == 1 )
          v14 = strcpy(byte_1B071C, *(_DWORD *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 24));
        word_1844CA = 0;
        LOWORD(v14) = HIWORD(dword_1844CE);
        v49 = -v14;
        HIWORD(dword_1844CE) = -1;
        dword_1844C6 = 0;
        goto LABEL_325;
      case 3711:
        byte_1B071C[0] = 0;
        byte_1B3E18 = 0;
        goto LABEL_167;
      case 3592:
        if ( byte_1B3E18 )
        {
          byte_1B071C[0] = 0;
          byte_1B3E18 = 0;
        }
        else
        {
          for ( k = 0;
                byte_1B071C[k]
             && byte_1B071C[k] != 95
             && k < (*(int *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 42) >> 16) - 1;
                ++k )
          {
            ;
          }
          if ( k > 0 )
          {
            byte_1B071B[k] = 0;
            LOWORD(dword_1844C6) = 0;
          }
        }
        goto LABEL_167;
    }
    v48 = (int16_t)v48 % 256;
    byte_1B3E18 = 0;
    if ( (int16_t)v48 < 32 || (int16_t)v48 > 126 || (int16_t)v48 == 95 )
    {
LABEL_167:
      HIWORD(dword_18448E) = -1;
      SetMouseHandlerMoveButtons_12386C();
      v49 = 0;
      goto LABEL_325;
    }
    if ( SHIWORD(dword_1844CE) > -1 && SHIWORD(dword_1844CE) < numFields_1B3E0E )
    {
      v15 = *(_WORD *)((char *)fields_184480 + 55 * SHIWORD(dword_1844CE) + 48);
      if ( v15 < 0 )
      {
        if ( v15 == -1 )
        {
          SetFontStyleShadow_120CCB(
            HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * SHIWORD(dword_1844CE) + 8)),
            *(_DWORD *)((char *)fields_184480 + 55 * SHIWORD(dword_1844CE) + 12));
          goto LABEL_135;
        }
      }
      else if ( v15 == 1 )
      {
        sub_120D05(
          HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * SHIWORD(dword_1844CE) + 8)),
          *(_DWORD *)((char *)fields_184480 + 55 * SHIWORD(dword_1844CE) + 12));
        goto LABEL_135;
      }
      SetFontStyle_120BB5(
        *(int *)((char *)fields_184480 + 55 * SHIWORD(dword_1844CE) + 8) >> 16,
        *(_DWORD *)((char *)fields_184480 + 55 * SHIWORD(dword_1844CE) + 12));
    }
LABEL_135:
    for ( m = 0;
          byte_1B071C[m] != 95
       && byte_1B071C[m]
       && m < (*(int *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 42) >> 16) - 1;
          ++m )
    {
      ;
    }
    if ( m < (*(int *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 42) >> 16) - 1
      && (v16 = *(int16_t *)((char *)fields_184480 + 55 * (dword_1844CE >> 16)),
          (int16_t)GetStringWidth_12066F((int)byte_1B071C) + v16 <= *(int *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 2) >> 16) )
    {
      byte_1B071C[m] = v48;
      byte_1B071D[m] = 0;
      for ( n = 0; n < 10; ++n )
      {
        v17 = (uint8_t)KeyPressed_12C392();
        if ( v17 == 1
          && PeekKey_12C35B() % 256 >= 65
          && PeekKey_12C35B() % 256 <= 122
          && m + n + 1 < (*(int *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 42) >> 16) - 1 )
        {
          LOWORD(v48) = ReadKey_12C2E1() % 256;
          byte_1B071D[m + n] = v48;
          byte_1B071E[m + n] = 0;
        }
      }
    }
    else
    {
      byte_1B071C[m] = 0;
    }
    dword_1844C6 = 0;
    goto LABEL_167;
  }
  SetMouseHandlerMove_123926();
  if ( !GetMouseButtons_124075() )
  {
    // PORT (vlna 26 pokr. 53): TADY SE ZTRACELA ANIMACE OTEVIRAJICIHO SE MENU.
    // `sub_123C48` (odber zatrzeneho kliku) plni v asm JEN AX
    // (`mov ax, word_1B1228`), horni pulka EAX prezije z predchoziho
    // `call GetMouseButtons_124075`, a volajici testuje `test eax, eax`, tedy CELYCH
    // 32 bitu. Dekompilat z toho udelal `LOWORD(v18) = ...` nad
    // NEINICIALIZOVANYM lokalem, takze `!v18` skoro nikdy neplatilo, hra si
    // myslela, ze uzivatel klikl, a hledala okno pod kurzorem - a
    // celoobrazovkova oblast sedne vzdy.
    // Zmereno v dosboxu (DUMPREGS cond=eip:0x00341B69, tj. `test eax, eax`
    // hned po tom volani): EAX je tam ve VSECH 33 zaznamech 0x00000000, horni
    // pulka je tedy nulova (nastavil ji GetMouseButtons_124075, ktery vraci cistou nulu).
    // Testujeme proto 16bitovou hodnotu - stejna trida chyby jako
    // `KeyPressed_12C392` ve vlne 26 pokr. 43.
    v18 = (uint16_t)sub_123C48();
    if ( !v18 )
    {
      word_1844E2 = 0;
      SetMouseHandlerMoveButtons_12386C();
      v49 = 0;
      goto LABEL_325;
    }
    v45 = sub_123C1B();
    if ( v45 == 2 )
    {
      if ( helpListActive_1844D8 && !sub_119732() )
      {
LABEL_174:
        sub_123C48();
        sub_123C84();
        v49 = 0;
        goto LABEL_325;
      }
      if ( !word_1844B0 )
      {
        sub_123C48();
        sub_123C84();
        v49 = -1;
        if ( word_1844DC )
          sub_11AEF7();
        goto LABEL_325;
      }
    }
    v40 = GetClickX_123BC1();
    v19 = GetClickY_123BEE();
    v43 = v19;
    if ( !word_1844E2 )
    {
      word_1844E2 = 1;
      word_1844DE = v40;
      word_1844E0 = v19;
    }
    v47 = 0;
    LOWORD(v48) = 0;
    FindMouseRegion_123EA7();
    LOWORD(dword_1B3E14) = sub_123FFB();
    for ( ii = 1; (int16_t)ii < numFields_1B3E0E; ++ii )
    {
      // PORT (vlna 64): POCATEK OKNA pri hit-testu. asm dela
      // `mov eax, dword_1ABE10+2 / sar eax, 10h`, tedy znamenkove 16bitove
      // slovo na adrese dword_1B3E10+4 = `dword_1B3E14`. V originale ty dva
      // globaly lezi za sebou, v portu jsou samostatne, takze se cetlo SMETI
      // a hit-test byl posunuty proti vykreslenemu kurzoru - tlacitka
      // reagovala jinde, nez uzivatel klikal. Opraveno na vsech 10 mistech.
      if ( ((int16_t)dword_1B3E14) + v40 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)ii)
        && ((int16_t)dword_1B3E14) + v40 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)ii + 4)
        && ((int16_t)dword_1B3E14) + v43 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)ii + 2)
        && ((int16_t)dword_1B3E14) + v43 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)ii + 6) )
      {
        if ( *(int *)((char *)fields_184480 + 55 * (int16_t)ii + 6) >> 16 != 14 )
        {
          v47 = ii;
          break;
        }
        v27 = v40 - (*(int *)((char *)fields_184480 + 55 * (int16_t)ii + 22) >> 16);
        v26 = v43 - (*(int *)((char *)fields_184480 + 55 * (int16_t)ii + 26) >> 16);
        if ( v26 * v26 + v27 * v27 <= *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)ii + 32) )
        {
          v47 = ii;
          break;
        }
      }
    }
    if ( (_WORD)v47 && *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 != 11 )
    {
      word_1844A6 = v47;
      sub_118FD4(v47, v40, v43);
      sub_119325();
    }
    if ( (_WORD)v47 )
    {
      v20 = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v47 + 8);
      if ( v20 < 4u )
      {
        if ( v20 )
        {
          if ( v20 <= 1u )
          {
            if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) )
              *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 0;
            else
              *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 1;
            goto LABEL_234;
          }
          if ( v20 == 2 )
          {
            if ( !*PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) )
              *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 1;
            goto LABEL_234;
          }
        }
LABEL_224:
        if ( word_1844CA )
        {
          for ( jj = 0; byte_1B071C[jj] && jj < *(int16_t *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 44); ++jj )
            ;
          if ( jj && byte_1B071B[jj] == 95 )
            --jj;
          byte_1B071C[jj] = 0;
          strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 24), byte_1B071C);
          word_1844CA = 0;
          HIWORD(dword_1844CE) = -1;
        }
        goto LABEL_234;
      }
      if ( v20 > 4u )
      {
        if ( v20 >= 9u )
        {
          if ( v20 <= 9u )
          {
            SetMouseHandlerMoveButtons_12386C();
            HIWORD(dword_18448E) = -1;
            v21 = (char *)fields_184480 + 55 * (int16_t)v47;
            LOWORD(v21) = *((_WORD *)v21 + 12);
            v49 = (int)v21;
            goto LABEL_325;
          }
          if ( v20 == 11 )
          {
            if ( word_1844CA )
            {
              if ( HIWORD(dword_1844CE) != (_WORD)v47 )
              {
                strcpy(byte_1B071C, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v47 + 24));
                dword_1844C6 = 0;
                HIWORD(dword_1844CE) = v47;
              }
            }
            else
            {
              strcpy(byte_1B071C, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v47 + 24));
              dword_1844C6 = 0;
              word_1844CA = 1;
              HIWORD(dword_1844CE) = v47;
            }
            goto LABEL_234;
          }
        }
        goto LABEL_224;
      }
      sub_118FD4(v47, v40, v43);
    }
LABEL_234:
    HIWORD(dword_18448E) = -1;
    if ( (_WORD)v47 )
    {
      sub_123C84();
      word_1B3E08 = v40;
      LOWORD(dword_1B3E0A) = v43;
      word_1B3E06 = v45;
    }
    SetMouseHandlerMoveButtons_12386C();
    word_1844A6 = 0;
    if ( v45 == 2 )
      v49 = -v47;
    else
      v49 = v47;
    goto LABEL_325;
  }
  v46 = GetMouseButtons_124075();
  if ( v46 == 2 )
  {
    if ( helpListActive_1844D8 && !sub_119732() )
      goto LABEL_174;
    if ( !word_1844B0 )
    {
      while ( GetMouseButtons_124075() == 2 )
        sub_119325();
      sub_123C48();
      sub_123C84();
      v49 = -1;
      goto LABEL_325;
    }
  }
  v41 = GetMouseX_123ABA();
  v22 = GetMouseY_123AE7();
  v44 = v22;
  if ( !word_1844E2 )
  {
    word_1844E2 = 1;
    word_1844DE = v41;
    word_1844E0 = v22;
  }
  while ( GetMouseButtons_124075() )
  {
    v41 = GetMouseX_123ABA();
    v44 = GetMouseY_123AE7();
    LOWORD(dword_1B3E14) = sub_123FFB();
    v47 = 0;
    LOWORD(v48) = 0;
    if ( word_1844E4 )
    {
      v47 = GetFieldUnderMouse_113FB9();
      HIWORD(dword_18448E) = -1;
    }
    if ( !(_WORD)v47 )
    {
      if ( dword_18448E >> 16 != -1 )
      {
        if ( *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 == 6 )
          CallAutoFunction_1192D1();
        if ( *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 3
          && *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 10
          && *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 11 )
        {
          sub_123A30();
          sub_11B05A((char *)(dword_18448E >> 16), 0);
          SetMousePosition_123B14(v41, v44);
          sub_123A64();
        }
        HIWORD(dword_18448E) = -1;
      }
      break;
    }
    if ( (_WORD)v47 != HIWORD(dword_18448E)
      && *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 != 4
      && *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 != 11
      && (dword_18448E >> 16 == -1
       || *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 != 12
       || *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 12) )
    {
      if ( dword_18448E >> 16 != -1 && *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 == 6 )
        CallAutoFunction_1192D1();
      sub_118FD4(v47, v41, v44);
    }
    if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v47 + 6) >> 16 == 11 )
    {
      if ( word_1844CA )
      {
        if ( HIWORD(dword_1844CE) != (_WORD)v47 )
        {
          strcpy(byte_1B071C, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v47 + 24));
          dword_1844C6 = 0;
          word_1844CA = 1;
          HIWORD(dword_1844CE) = v47;
          byte_1B3E18 = 1;
        }
      }
      else
      {
        strcpy(byte_1B071C, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v47 + 24));
        dword_1844C6 = 0;
        word_1844CA = 1;
        HIWORD(dword_1844CE) = v47;
        byte_1B3E18 = 1;
      }
    }
    else if ( word_1844CA )
    {
      for ( kk = 0; byte_1B071C[kk] && kk < *(int16_t *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 44); ++kk )
        ;
      if ( kk && byte_1B071B[kk] == 95 )
        --kk;
      byte_1B071C[kk] = 0;
      strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 24), byte_1B071C);
      word_1844CA = 0;
      HIWORD(dword_1844CE) = -1;
    }
    word_1844A6 = v47;
    if ( (_WORD)off_1844B2 )
      break;
    if ( GetMouseButtons_124075() )
      sub_1193A0();
    sub_123C48();
    sub_123C84();
  }
  if ( *(int *)((char *)fields_184480 + 55 * (int)word_1844A6 /* wave 179: sar of dword unk_17C4A4 */ + 6) >> 16 == 6 )
    CallAutoFunction_1192D1();
  word_1844A6 = 0;
  if ( (_WORD)v47 )
  {
    sub_123C48();
    sub_123C84();
    word_1B3E08 = v41;
    LOWORD(dword_1B3E0A) = v44;
    word_1B3E06 = v46;
    v23 = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v47 + 8);
    if ( v23 < 2u )
    {
      if ( v23 == 1 )
      {
        if ( !*PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) )
        {
          // PORT (vlna 72): tady se NESMI vracet. `sub_16937A` konci skokem
          // `JUMPOUT(0x11E68A)` a `loc_11E68A` je jen `jmp short loc_11E69D`,
          // coz je SPOLECNY KONEC teto funkce (`call SetMouseHandlerMoveButtons_12386C` a dal az
          // k `v49 = v47`). Dekompilator z toho skoku udelal `return v50;`,
          // takze prvky TYPU 1 (prepinace) sice prepnuly svou promennou, ale
          // funkce vratila `v50` misto id prvku - volajici se o kliknuti
          // nikdy nedozvedel. Presne tak se chovala tlacitka na obrazovce
          // vyberu rasy (typ 1), zatimco ACCEPT (typ 0) fungoval, protoze
          // tudy vubec nechodi.
          /* wave 183: 11E66C mov word ptr [eax], 1 (sub_16937A was an IDA artifact) */
          /* 1.50 11E66C: jmp sub_16937A (cave) - word_1998D4 stays 0 while bit 1 of [((uint8_t*)stars_19306C) + 0Eh] is set */
          *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) =
            !(g_orion150 && (*((uint8_t *)stars_19306C + 14) & 2)
              && PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) == (uint16_t *)(dseg + 0x218D4));
          goto LABEL_SPOLECNY_KONEC;
        }
        *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 0;
      }
    }
    else if ( v23 <= 2u )
    {
      if ( !*PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) )
        *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v47 + 32) = 1;
    }
    else if ( v23 >= 4u )
    {
      if ( v23 <= 4u )
      {
        sub_118FD4(v47, v41, v44);
      }
      else if ( v23 == 9 )
      {
        if ( v46 == 2 )
        {
          SetMouseHandlerMoveButtons_12386C();
          HIWORD(dword_18448E) = -1;
          if ( word_1844B0 )
          {
            v24 = (int)fields_184480 + 55 * (int16_t)v47;
            LOWORD(v24) = *(_WORD *)(v24 + 24);
            v50 = -v24;
          }
          else
          {
            v50 = -1;
          }
        }
        else
        {
          SetMouseHandlerMoveButtons_12386C();
          HIWORD(dword_18448E) = -1;
          v25 = (char *)fields_184480 + 55 * (int16_t)v47;
          LOWORD(v25) = *((_WORD *)v25 + 12);
          v50 = (int)v25;
        }
        return v50;
      }
    }
  }
LABEL_SPOLECNY_KONEC:   /* vlna 72: asm loc_11E69D */
  SetMouseHandlerMoveButtons_12386C();
  HIWORD(dword_18448E) = -1;
  if ( !v46 )
    goto LABEL_322;
  if ( (uint16_t)v46 <= 1u )
  {
    v51 = 1;
    v49 = v47;
    goto LABEL_325;
  }
  if ( v46 != 2 )
  {
LABEL_322:
    v49 = 0;
    goto LABEL_325;
  }
  v51 = 1;
  v49 = -v47;
LABEL_325:
  if ( word_1844DC )
  {
    if ( v51 )
      sub_11AEF7();
  }
  v50 = v49; // asm: mov eax, [ebp+var_C] / mov [ebp+var_8], eax
  return v50;
}
// 11D0CE: conditional instruction was optimized away because %var_14.2!=0
// 11D491: conditional instruction was optimized away because %var_44.2!=0
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 184496: using guessed type _UNKNOWN *off_184496;
// 1844A6: using guessed type int16_t word_1844A6;
// 1844B0: using guessed type int16_t word_1844B0;
// 1844B2: using guessed type _UNKNOWN *off_1844B2;
// 1844C6: using guessed type int dword_1844C6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CC: using guessed type int16_t word_1844CC;
// 1844CE: using guessed type int dword_1844CE;
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844DC: using guessed type int16_t word_1844DC;
// 1844DE: using guessed type int16_t word_1844DE;
// 1844E0: using guessed type int16_t word_1844E0;
// 1844E2: using guessed type int16_t word_1844E2;
// 1844E4: using guessed type int16_t word_1844E4;
// 1B3E06: using guessed type int16_t word_1B3E06;
// 1B3E08: using guessed type int16_t word_1B3E08;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;
// 1B3E14: using guessed type int dword_1B3E14;
// 1B3E18: using guessed type char byte_1B3E18;


//----- (0011E718) --------------------------------------------------------
int sub_11E718()
{
  int v0; // kr04_4
  int16_t v1; // ax
  int16_t v2; // ax
  int v3; // ebx
  int v4; // ebx
  int v5; // ecx
  int16_t v6; // ax
  int16_t v7; // ax
  int v8; // ebx
  int v9; // ecx
  int16_t v10; // ax
  int16_t v12; // [esp+Ch] [ebp-30h]
  int16_t k; // [esp+Ch] [ebp-30h]
  int16_t j; // [esp+10h] [ebp-2Ch]
  int16_t i; // [esp+10h] [ebp-2Ch]
  int16_t v16; // [esp+10h] [ebp-2Ch]
  int v17; // [esp+14h] [ebp-28h]
  int v18; // [esp+14h] [ebp-28h]
  int v19; // [esp+18h] [ebp-24h]
  int16_t v20; // [esp+1Ch] [ebp-20h]
  _BOOL2 v21; // [esp+28h] [ebp-14h]
  int16_t v22; // [esp+2Ch] [ebp-10h]
  int16_t v23; // [esp+38h] [ebp-4h]

  v22 = HIWORD(dword_1BBA4A);
  v0 = dword_1BBA4E;
  v23 = dword_1BBA52;
  ResetWindow_128BE7();
  SetPageOff_124D41();
  if ( (_WORD)dword_1844E6 )
  {
    // PORT (vlna 26 pokr. 38): `numFields_1B3E0E` = pocet oken, pres ktera se
    // iteruje. Kdyz je v portu vyssi nez v originale, sahne se do jeste
    // nevyplnenych slotu tabulky `fields_184480` (krok 55 B) a jejich ukazatel
    // na zdroj na +44 je 0 -> blit se zahodi a pozadi zmizi.
    { static int s_on = -1, s_n = 0;
      if ( s_on < 0 ) { const char *e = getenv("REORION2_BLIT_STATS"); s_on = (e && *e != '0') ? 1 : 0; }
      if ( s_on && (s_n++ % 300) == 0 )
      {
        int nullSlots = 0, i2;
        for ( i2 = 1; i2 < numFields_1B3E0E; ++i2 )
          if ( !*(_DWORD *)((char *)fields_184480 + 55 * i2 + 44) ) ++nullSlots;
        PortDebug_Checkpoint("okna.pocet_1B3E0E", numFields_1B3E0E);
        PortDebug_Checkpoint("okna.prazdnych_slotu", nullSlots);
      }
    }
    v12 = 1;
    while ( v12 < numFields_1B3E0E )
    {
      if ( HIWORD(dword_18448E) == v12
        && *(int *)((char *)fields_184480 + 55 * v12 + 6) >> 16 != 4
        && *(int *)((char *)fields_184480 + 55 * v12 + 6) >> 16 != 12
        && *(int *)((char *)fields_184480 + 55 * v12 + 6) >> 16 != 10 )
      {
        sub_11B05A((char *)v12, 1);
        goto LABEL_5;
      }
      switch ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 8) )
      {
        case 0:
          /* DOCASNA SONDA (vlna 108): stara fronta z vlny 24 - sloty okenni
             tabulky na +44 (zdroj spritu) byvaji prazdne nebo smeti. Vypis cely
             zaznam, at je videt, jestli je vadny index nebo obsah. */
          {
            const unsigned char *slot = (const unsigned char *)fields_184480 + 55 * v12;
            unsigned int src = *(unsigned int *)(slot + 44);
            /* vlna 109: hlas i prazdnou rampu na +12 - typ okna je 0, coz NEZAPISUJE
               zadny z tvurcu, takze jde nejspis o zaznam, ktery nikdo nevytvoril. */
            if ( (src && src < 0x10000u) || !*(unsigned int *)(slot + 12) )
            {
              static int rep = 0;
              if ( rep < 4 )
              {
                ++rep;
                PortDebug_CrashLog("okno %d z %d: +44=0x%X typ=%d x=%d y=%d +12=0x%X +53=%d",
                                   (int)v12, (int)numFields_1B3E0E, src,
                                   *(short *)(slot + 8), *(short *)(slot + 0), *(short *)(slot + 2),
                                   *(unsigned int *)(slot + 12), *(short *)(slot + 53));
                PortDebug_Backtrace("okno44", 5);
              }
            }
          }
          sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
          FlicDraw_12A478(
            *(_WORD *)((char *)fields_184480 + 55 * v12),
            HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
            *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
          if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v12 + 24) )
            goto LABEL_46;
          goto LABEL_122;
        case 1:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v12 + 32) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v12),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v12),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v12 + 24) )
              goto LABEL_53;
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v12),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v12 + 24) )
              goto LABEL_46;
          }
          goto LABEL_122;
        case 2:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v12 + 32) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v12),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v12),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v12 + 24) )
              goto LABEL_53;
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v12),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v12 + 24) )
              goto LABEL_46;
          }
          goto LABEL_122;
        case 3:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v12 + 32) == *(_WORD *)((char *)fields_184480 + 55 * v12 + 28) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v12),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v12),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v12 + 24) )
            {
LABEL_53:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
              v18 = (GetFontHeight_122259() - 1) / 2;
              PrintCentered_1210FD(
                *(_WORD *)((char *)fields_184480 + 55 * v12)
              + ((*(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v12)) / 2
              + dword_184492,
                HIWORD(dword_184492)
              + ((*(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v12) >> 16))
              / 2
              + HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12))
              - v18,
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24));
            }
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v12),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v12 + 24) )
            {
LABEL_46:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
              v17 = (GetFontHeight_122259() - 1) / 2;
              PrintCentered_1210FD(
                ((*(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v12)) / 2
              + *(_WORD *)((char *)fields_184480 + 55 * v12),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12))
              + ((*(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v12) >> 16))
              / 2
              - v17,
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24));
            }
          }
          goto LABEL_122;
        case 4:
          if ( HIWORD(dword_18448E) != v12 )
          {
            SetFontStyle_120BB5(
              *(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16,
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
            SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 20));
            if ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 32) )
              Fill_128C32(
                (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v12) - 1),
                *(int *)((char *)fields_184480 + 55 * v12) >> 16,
                *(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16,
                *(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 30)));
            if ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 36) )
              PrintRight_1210B7(
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 2)),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24));
            else
              Print_1212B3(
                *(_WORD *)((char *)fields_184480 + 55 * v12),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24));
          }
          goto LABEL_122;
        case 6:
          v20 = *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v12 + 32);
          if ( v20 < *(int16_t *)((char *)fields_184480 + 55 * v12 + 24) )
            v20 = *(_WORD *)((char *)fields_184480 + 55 * v12 + 24);
          if ( v20 > *(int16_t *)((char *)fields_184480 + 55 * v12 + 28) )
            v20 = *(_WORD *)((char *)fields_184480 + 55 * v12 + 28);
          *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v12 + 32) = v20;
          goto LABEL_122;
        case 0xA:
          SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16, *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
          v19 = sub_122286() / 2;
          if ( !(_WORD)v19 )
            LOWORD(v19) = 1;
          v1 = GetFontHeight_122259();
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v12 + 32) == *(_WORD *)((char *)fields_184480 + 55 * v12 + 28) )
          {
            if ( *(int *)((char *)fields_184480 + 55 * v12 + 14) >> 16 == 17 )
              SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16, (int)&byte_1B0704);
            else
              sub_129B84(
                *(_WORD *)((char *)fields_184480 + 55 * v12) - 1,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)) - v19 + 1,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 2)),
                v1 + HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)) + 1,
                *(int *)((char *)fields_184480 + 55 * v12 + 14) >> 16,
                ((uint8_t *)(uintptr_t)*(uint32_t *)((char *)fields_184480 + 55 * v12 + 36)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 40),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 44),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 48));
          }
          else if ( !*(_WORD *)((char *)fields_184480 + 55 * v12 + 18) )
          {
            SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16, (int)&byte_1B0714);
          }
          Print_1212B3(
            *(_WORD *)((char *)fields_184480 + 55 * v12),
            *(_WORD *)((char *)fields_184480 + 55 * v12 + 2) + 1,
            *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24));
          goto LABEL_122;
        case 0xB:
          if ( HIWORD(dword_1844CE) == v12 )
          {
            v7 = *(_WORD *)((char *)fields_184480 + 55 * v12 + 48);
            if ( v7 < 0 )
            {
              if ( v7 == -1 )
              {
                SetFontStyleShadow_120CCB(
                  HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 8)),
                  *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
                SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 20));
              }
              else
              {
LABEL_97:
                SetFontStyle_120BB5(
                  *(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16,
                  *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
                SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 20));
              }
            }
            else
            {
              if ( v7 != 1 )
                goto LABEL_97;
              sub_120D05(
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 8)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
              SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 20));
            }
            UseFontColors2_121B8C();
            if ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 32) )
              Fill_128C32(
                (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v12) - 1),
                *(int *)((char *)fields_184480 + 55 * v12) >> 16,
                *(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16,
                *(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 30)));
            v21 = dword_1844C6 >> 16 != (*(int *)((char *)&dword_1844C2 + 2) >> 16) / 2;
            HIWORD(dword_1844C6) = (*(int *)((char *)&dword_1844C2 + 2) >> 16) / 2;
            LOWORD(dword_1844C6) = dword_1844C6 + 1;
            if ( *(int *)((char *)&dword_1844C2 + 2) >> 16 > 3 )
              LOWORD(dword_1844C6) = 0;
            if ( v21 )
            {
              if ( HIWORD(dword_1844C6) )
              {
                for ( i = 0; byte_1B071C[i] && i < (*(int *)((char *)fields_184480 + 55 * v12 + 42) >> 16) - 2; ++i )
                  ;
                if ( i < (*(int *)((char *)fields_184480 + 55 * v12 + 42) >> 16) - 1 )
                  strcat(byte_1B071C, asc_17A59D);
              }
              else
              {
                for ( j = 0; byte_1B071C[j] != 95 && j < (*(int *)((char *)fields_184480 + 55 * v12 + 42) >> 16) - 1; ++j )
                  ;
                byte_1B071C[j] = 0;
              }
            }
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v12 + 28) )
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v12),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 28));
            v8 = (*(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v12) >> 16);
            if ( v8 <= GetFontHeight_122259() )
            {
              Print_1212B3(
                *(_WORD *)((char *)fields_184480 + 55 * v12) + 10,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
                (int)byte_1B071C);
            }
            else
            {
              v9 = (*(int *)((char *)fields_184480 + 55 * v12) >> 16)
                 + ((*(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v12) >> 16))
                 / 2;
              v10 = GetFontHeight_122259();
              Print_1212B3(*(_WORD *)((char *)fields_184480 + 55 * v12) + 10, v9 - v10 / 2, (int)byte_1B071C);
            }
            UseFontColors1_121B40();
            goto LABEL_122;
          }
          v2 = *(_WORD *)((char *)fields_184480 + 55 * v12 + 48);
          if ( v2 < 0 )
          {
            if ( v2 != -1 )
            {
LABEL_84:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v12 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
              goto LABEL_85;
            }
            SetFontStyleShadow_120CCB(
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 8)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
          }
          else
          {
            if ( v2 != 1 )
              goto LABEL_84;
            sub_120D05(
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 8)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 12));
          }
LABEL_85:
          if ( *(_WORD *)((char *)fields_184480 + 55 * v12 + 32) )
            Fill_128C32(
              (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v12) - 1),
              *(int *)((char *)fields_184480 + 55 * v12) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12 + 30)));
          v3 = (*(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v12) >> 16);
          if ( v3 <= GetFontHeight_122259() )
          {
            Print_1212B3(
              *(_WORD *)((char *)fields_184480 + 55 * v12) + 10,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v12)),
              *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24));
          }
          else
          {
            v4 = *(_DWORD *)((char *)fields_184480 + 55 * v12 + 24);
            v5 = (*(int *)((char *)fields_184480 + 55 * v12) >> 16)
               + ((*(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v12) >> 16))
               / 2;
            v6 = GetFontHeight_122259();
            Print_1212B3(*(_WORD *)((char *)fields_184480 + 55 * v12) + 10, v5 - v6 / 2, v4);
          }
LABEL_122:
          if ( word_1844CC && *(int *)((char *)fields_184480 + 55 * v12 + 6) >> 16 != 8 )
          {
            EnableClipping_12B634();
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v12),
              *(int *)((char *)fields_184480 + 55 * v12) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v12),
              *(int *)((char *)fields_184480 + 55 * v12) >> 16,
              *(int16_t *)((char *)fields_184480 + 55 * v12),
              *(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v12),
              *(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v12 + 4) >> 16,
              SHIWORD(off_1844B2));
            DisableClipping_12B65C();
          }
LABEL_5:
          ++v12;
          break;
        default:
          goto LABEL_122;
      }
    }
  }
  if ( (_WORD)dword_1844CE && helpListCount_1844DA )
  {
    for ( k = 0; k < helpListCount_1844DA; ++k )
    {
      v16 = 5 * k;
      if ( *(int16_t *)(2 * (int16_t)(5 * k) + helpList_1B0838) != -1 )
      {
        EnableClipping_12B634();
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v16) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 2) >> 16,
          *(int *)(helpList_1B0838 + 2 * v16 + 4) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 2) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v16) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 2) >> 16,
          *(int *)(2 * v16 + helpList_1B0838) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v16) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 6) >> 16,
          *(int *)(helpList_1B0838 + 2 * v16 + 4) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v16 + 4) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 2) >> 16,
          *(int *)(helpList_1B0838 + 2 * v16 + 4) >> 16,
          *(int *)(2 * v16 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DisableClipping_12B65C();
      }
    }
  }
  return SetWindow_128AB6(v22, SHIWORD(v0), v0, v23);
}
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 184492: using guessed type int dword_184492;
// 1844B2: using guessed type _UNKNOWN *off_1844B2;
// 1844B6: using guessed type int16_t word_1844B6;
// 1844C2: using guessed type int dword_1844C2;
// 1844C6: using guessed type int dword_1844C6;
// 1844CC: using guessed type int16_t word_1844CC;
// 1844CE: using guessed type int dword_1844CE;
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1844E6: using guessed type int dword_1844E6;
// 1B0704: using guessed type char byte_1B0704;
// 1B0714: using guessed type char byte_1B0714;
// 1B0838: using guessed type int helpList_1B0838;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (001203E4) --------------------------------------------------------
int sub_1203E4()
{
  int16_t i; // [esp+0h] [ebp-4h]

  for ( i = 0; byte_1B071C[i] && i < *(int16_t *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 44); ++i )
    ;
  if ( i && byte_1B071B[i] == 95 )
    --i;
  byte_1B071C[i] = 0;
  return strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (dword_1844CE >> 16) + 24), byte_1B071C);
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1844CE: using guessed type int dword_1844CE;


//----- (00120486) --------------------------------------------------------
int16_t sub_120486(int a1)
{
  int16_t result; // ax
  int v2; // eax
  int v3; // eax
  int v5; // [esp+4h] [ebp-8h]
  _BOOL1 v6; // [esp+8h] [ebp-4h]

  v6 = 0;
  v5 = 0;
  do
    result = GetMouseButtons_124075();
  while ( result );
  if ( a1 )
  {
    while ( !v6 )
    {
      v3 = (uint8_t)KeyPressed_12C392();
      v6 = v3 != 0;
      if ( GetMouseButtons_124075() )
        v6 = 1;
      sub_119325();
      result = ++v5;
      if ( v5 == a1 )
        v6 = 1;
    }
  }
  else
  {
    while ( !v6 )
    {
      v2 = (uint8_t)KeyPressed_12C392();
      v6 = v2 != 0;
      if ( GetMouseButtons_124075() )
        v6 = 1;
      result = sub_119325();
    }
  }
  return result;
}


//----- (00120526) --------------------------------------------------------
int sub_120526(int a1)
{
  _BYTE *v3; // [esp+4h] [ebp-4h]
  _BYTE *v4; // [esp+4h] [ebp-4h]

  if ( dword_184514 )
  {
    nfree(dword_184514);
    dword_184514 = 0;
    v3 = LbxLoad_126ABD(a1, 0);
  }
  else
  {
    v3 = LbxLoad_126ABD(a1, 0);
    dword_1B3E78 = PoolAlloc_110B89(12644);
  }
  dword_184514 = (int)v3;
  MemCopy_12779E(byte_1BA318, v3, 0x40u);
  v4 = v3 + 64;
  MemCopy_12779E(byte_1B3E7C, v4, 0x235Cu);
  dword_1B3E74 = (int)(v4 + 9052);
  return strcpy(&unk_1B3E20, a1);
}
// 13CAF6: using guessed type int nfree(_DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184514: using guessed type int dword_184514;
// 1B3E74: using guessed type int dword_1B3E74;
// 1B3E78: using guessed type int dword_1B3E78;


