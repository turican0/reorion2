#include <stdarg.h>
#include "orion_common.h"

/* palette shift, angles, sin/cos (0x1381B5 - 0x138CB0) */

//----- (001381B5) --------------------------------------------------------
int ShiftPaletteRange_1381B5(int a1, int a2)
{
  int v2; // edx
  int result; // eax

  curFlic_1BC2A8 = a1;
  v2 = 4 * (*(int *)(a1 + 4) >> 16);
  dword_1BC2A4 = v2 + a1 + 16;
  if ( a2 + (*(int *)(v2 + a1 + 16) >> 16) > 256 )
    ExitWithMessage_126487(aShiftPaletteRa, v2);
  result = a2;
  *(_WORD *)dword_1BC2A4 = a2;
  return result;
}
// 1BC2A4: using guessed type int dword_1BC2A4;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (001382BF) --------------------------------------------------------
/* wave 183: rewritten from asm - Hex-Rays used an int64 index whose high
   half was a2, the byte loop wrote at 9<<32 (crash). Two palette tables
   shifted by a1 / a3 are applied to the even / odd lines. */
int sub_1382BF( int a1, int a2, int a3, int a4, int a5)
{
  int i; // [ebp-14h]

  dword_1BD09C = (int)byte_1BC89C;
  sub_1380E0((int16_t)a2, (int16_t)a5);
  for ( i = 0; i < 256; ++i )
    *(_BYTE *)(dword_1BD09C + i) += (uint8_t)a1;
  sub_1481C2(drawPage_1BB904, dword_1BD09C);
  sub_1380E0((int16_t)a4, (int16_t)a5);
  for ( i = 0; i < 256; ++i )
    *(_BYTE *)(dword_1BD09C + i) += (uint8_t)a3;
  return sub_1481C2(drawPage_1BB904 + 640, dword_1BD09C);
}
// 1BB904: using guessed type int drawPage_1BB904;
// 1BD09C: using guessed type int dword_1BD09C;


//----- (001384B9) --------------------------------------------------------
int GetAngleDegrees_1384B9(int a1, int a2)
{
  int v2; // eax
  int v4; // [esp+10h] [ebp-14h]
  int v5; // [esp+14h] [ebp-10h]
  int v6; // [esp+18h] [ebp-Ch]
  int v7; // [esp+1Ch] [ebp-8h]
  int v8; // [esp+1Ch] [ebp-8h]

  v5 = a1;
  v6 = a2;
  if ( a1 )
  {
    if ( a2 )
    {
      if ( a1 >= 0 )
      {
        if ( a2 >= 0 )
        {
          v4 = 0;
        }
        else
        {
          v5 = -a2;
          v6 = a1;
          v4 = 270;
        }
      }
      else if ( a2 >= 0 )
      {
        v5 = a2;
        v6 = -a1;
        v4 = 90;
      }
      else
      {
        v5 = -a1;
        v6 = -a2;
        v4 = 180;
      }
      if ( v5 == v6 )
      {
        v8 = 45;
      }
      else if ( v5 >= v6 )
      {
        v8 = (uint8_t)byte_138385[(v6 << 7) / (unsigned int)v5];
      }
      else
      {
        v2 = (v5 << 7) / (unsigned int)v6;
        LOWORD(v2) = (uint8_t)byte_138385[v2];
        v8 = 90 - v2;
      }
      v7 = v4 + v8;
      if ( (int16_t)v7 == 360 )
        return 0;
    }
    else if ( a1 >= 0 )
    {
      return 0;
    }
    else
    {
      return 180;
    }
  }
  else if ( a2 >= 0 )
  {
    if ( a2 <= 0 )
      return 0;
    else
      return 90;
  }
  else
  {
    return 270;
  }
  return v7;
}


//----- (00138615) --------------------------------------------------------
int SinScale_138615( int a1, int a2)
{
  int v4; // [esp+4h] [ebp-Ch]
  int16_t v5; // [esp+Ch] [ebp-4h]

  v5 = a1;
  v4 = a2;
  if ( a2 < 0 )
  {
    v4 = -a2;
    v5 = a1 + 180;
  }
  if ( v5 < 360 )
  {
    for ( ; v5 < 0; v5 += 360 )
      ;
  }
  else
  {
    do
      v5 -= 360;
    while ( v5 >= 360 );
  }
  if ( v5 >= 180 )
  {
    if ( v5 >= 270 )
    {
      if ( v5 == 270 )
        return -v4;
      else
        return -((v4 * (unsigned int)(uint16_t)word_138405[360 - v5] + 0x8000) >> 16);
    }
    else
    {
      return -((v4 * (unsigned int)word_138405[v5 - 180] + 0x8000) >> 16);
    }
  }
  else if ( v5 >= 90 )
  {
    if ( v5 == 90 )
      return v4;
    else
      return (v4 * (unsigned int)(uint16_t)word_138405[180 - v5] + 0x8000) >> 16;
  }
  else
  {
    return (v4 * (unsigned int)(uint16_t)word_138405[v5] + 0x8000) >> 16;
  }
}
// 138405: using guessed type int16_t word_138405[];


//----- (00138776) --------------------------------------------------------
int CosScale_138776( int a1, int a2)
{
  return SinScale_138615(a1 + 90, a2);
}


//----- (001387B2) --------------------------------------------------------
int sub_1387B2( int a1, int *a2, int *a3)
{
  int result; // eax
  int v4; // [esp+0h] [ebp-30h]
  int v5; // [esp+4h] [ebp-2Ch]
  int v6; // [esp+8h] [ebp-28h]
  int v7; // [esp+Ch] [ebp-24h]
  int v8; // [esp+10h] [ebp-20h]
  int v9; // [esp+1Ch] [ebp-14h]
  int v10; // [esp+20h] [ebp-10h]
  int v11; // [esp+24h] [ebp-Ch]
  int v12; // [esp+28h] [ebp-8h]
  int16_t v13; // [esp+2Ch] [ebp-4h]

  v13 = a1;
  v10 = 0;
  if ( a1 < 360 )
  {
    if ( a1 < 0 )
    {
      do
        v13 += 360;
      while ( v13 < 0 );
    }
  }
  else
  {
    do
      v13 -= 360;
    while ( v13 >= 360 );
  }
  if ( v13 >= 180 )
  {
    if ( v13 >= 270 )
    {
      if ( v13 == 270 )
      {
        v6 = *a3;
        *a3 = *a2;
        *a3 = -*a3;
        result = v6;
        *a2 = v6;
        v10 = 1;
      }
      else
      {
        v9 = -(uint16_t)word_138405[360 - v13] * *a2;
        v8 = -(uint16_t)word_138405[360 - v13] * *a3;
        v11 = word_138405[v13 - 270] * *a2;
        result = word_138405[v13 - 270] * *a3;
        v12 = result;
      }
    }
    else if ( v13 == 180 )
    {
      *a2 = -*a2;
      result = -*a3;
      *a3 = result;
      v10 = 1;
    }
    else
    {
      v9 = -word_138405[v13 - 180] * *a2;
      v8 = -word_138405[v13 - 180] * *a3;
      v11 = -(uint16_t)word_138405[270 - v13] * *a2;
      result = -(uint16_t)word_138405[270 - v13] * *a3;
      v12 = result;
    }
  }
  else
  {
    result = v13;
    if ( v13 >= 90 )
    {
      if ( v13 == 90 )
      {
        v7 = -*a3;
        *a3 = *a2;
        result = v7;
        *a2 = v7;
        v10 = 1;
      }
      else
      {
        v9 = (uint16_t)word_138405[180 - v13] * *a2;
        v8 = (uint16_t)word_138405[180 - v13] * *a3;
        v11 = -word_138405[v13 - 90] * *a2;
        result = -word_138405[v13 - 90] * *a3;
        v12 = result;
      }
    }
    else if ( v13 )
    {
      v9 = (uint16_t)word_138405[v13] * *a2;
      v8 = (uint16_t)word_138405[v13] * *a3;
      v11 = (uint16_t)word_138405[90 - v13] * *a2;
      result = (uint16_t)word_138405[90 - v13] * *a3;
      v12 = result;
    }
    else
    {
      v10 = 1;
    }
  }
  if ( !v10 )
  {
    v5 = v11 - v8;
    v4 = v12 + v9;
    if ( v11 - v8 >= 0 )
    {
      *a2 = (unsigned int)(v5 + 0x8000) >> 16;
    }
    else
    {
      *a2 = (unsigned int)(0x8000 - v5) >> 16;
      *a2 = -*a2;
    }
    result = (int)a3;
    if ( v4 >= 0 )
    {
      *a3 = (unsigned int)(v4 + 0x8000) >> 16;
    }
    else
    {
      *a3 = (unsigned int)(0x8000 - v4) >> 16;
      *a3 = -*a3;
    }
  }
  return result;
}
// 138B13: v11 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 138B13: v8 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 138B1C: v12 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 138B1C: v9 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 138405: using guessed type int16_t word_138405[];


//----- (00138C34) --------------------------------------------------------
// PREPNUTI BANKY VESA OKNA B (INT 10h AX=4F05h). Podle asm:
//   mov ax, word_188D82 ; ... mul word_1BBA5C ; mov bx, word_1BBA5E ; int 10h
// tedy cislo banky prijde v AX a vzdy se do nej nacita `word_188D82` (overeno
// na vsech volajicich mistech v sub_144EAC/sub_14529D), proto ho tady bereme
// primo z te promenne - argument dekompilat stejne ztratil.
// Doted to byl prazdny stub, takze se banka nikdy neprepla a kurzor se pod
// 102. radkem kreslil na spatne misto - viz PortVga_SetVideoWindow.
void sub_138C34()
{
  PortVga_SetVideoWindow(word_188D82);
}


//----- (00138C58) --------------------------------------------------------
// Totez pro okno A (viz sub_138C34 vyse) - vola ho sub_144A91.
void sub_138C58()
{
  PortVga_SetVideoWindow(word_188D82);
}


//----- (00138C87) --------------------------------------------------------
void sub_138C87()
{
  /* asm: int     10h; - VIDEO - VESA SuperVGA BIOS -  VESA SuperVGA BIOS 1.1 - GET/SET DISPLAY START - DOS/BIOS level, not needed in the port (wave 184) */;
}
// 1BBA64: using guessed type int dword_1BBA64;


//----- (00138CB0) --------------------------------------------------------
// write access to memory has been detected, the output may be wrong!
int sub_138CB0(int a1, int a2)
{
  unsigned int v2 = 0; // ett

  /* asm: int     10h; - VIDEO - VESA SuperVGA BIOS -  VESA SuperVGA BIOS - CPU VIDEO MEMORY CONTROL - DOS/BIOS level, not needed in the port (wave 184) */;
  LOWORD(v2) = a2;
  HIWORD(v2) = a2;
  word_1BBA30 = v2 / (uint16_t)word_1BBA5C;
  dword_138CAC = (uint16_t)(v2 / (uint16_t)word_1BBA5C);
  return 0;
}
// 138CD4: write access to memory at 138CAC has been detected
// 138CAC: using guessed type int dword_138CAC;
// 1BBA30: using guessed type int16_t word_1BBA30;
// 1BBA5C: using guessed type int16_t word_1BBA5C;


