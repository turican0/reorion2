#include <stdarg.h>
#include "orion_common.h"

/* fatal error, runtime helpers (0x163233 - 0x163EAA) */

//----- (00163233) --------------------------------------------------------
void FatalError_163233(int a1, int a2)
{
  char v2[40]; // [esp+0h] [ebp-2Ch] BYREF
  char *v3; // [esp+28h] [ebp-4h] BYREF

  v3 = &a2;
  sprintf(v2, aFatalError);
  vsprintf(v2, a1, &v3);
  v3 = 0;
  ExitWithMessage_126487(v2, a1);   /* 1.50 16327C: sub_16957E - Hook150_Exit inside ExitWithMessage_126487 */
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 13C8F0: using guessed type int vsprintf(_DWORD, _DWORD, _DWORD);


//----- (001632B0) --------------------------------------------------------
int sub_1632B0(int a1, int a2)
{
  int result; // eax
  _DWORD v3[3]; // [esp+0h] [ebp-24h] BYREF
  char v4; // [esp+Ch] [ebp-18h]

  if ( dword_18AD68 != -1 )
  {
    v3[0] = 13057;
    v4 = dword_18AD68;
    return int386(33, v3, v3);
  }
  return result;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18AD68: using guessed type int dword_18AD68;


//----- (001632E8) --------------------------------------------------------
int sub_1632E8(int a1, int a2, int a3, int a4)
{
  int result; // eax
  _DWORD v5[3]; // [esp+0h] [ebp-3Ch] BYREF
  uint8_t v6; // [esp+Ch] [ebp-30h]
  int *v7; // [esp+1Ch] [ebp-20h]
  int v8 = 0; // [esp+20h] [ebp-1Ch]
  int v9; // [esp+24h] [ebp-18h]
  int v10; // [esp+34h] [ebp-8h]

  v10 = a4;
  if ( !dword_18AD64 )
  {
    LOWORD(v8) = sub_15E3E4();
    v9 = 0;
    sub_15E3F0(&dword_18AD70, v8, sub_1632B0, 0, 0, 0);
    v7 = &dword_18AD6C;
    sub_15E3F0(&dword_18AD6C, v8, sub_1632B0, 0, 0, 0);
    dword_18AD64 = 1;
    dword_18AD5C = 0;
    v5[0] = 13056;
    int386(33, v5, v5);
    dword_18AD68 = v6;
    v6 = 0;
    v5[0] = 13057;
    return int386(33, v5, v5);
  }
  return result;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 15E3F0: using guessed type _DWORD sub_15E3F0(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD);
// 18AD5C: using guessed type int dword_18AD5C;
// 18AD64: using guessed type int dword_18AD64;
// 18AD68: using guessed type int dword_18AD68;
// 18AD6C: using guessed type int dword_18AD6C;
// 18AD70: using guessed type int dword_18AD70;


//----- (001633C4) --------------------------------------------------------
bool sub_1633C4(int a1, int a2, int a3, int a4)
{
  int v5 = 0; // [esp+4h] [ebp-8h]
  _BYTE v6[4]; // [esp+8h] [ebp-4h] BYREF

  LOWORD(v5) = sub_15EB44();
  sub_15E3A8((int)v6, 1174, 0, a4, 0x496u, 0, 1);
  return (v6[0] & 0x10) != 0;
}
// 1633C4: could not find valid save-restore pair for ebx


//----- (00163400) --------------------------------------------------------
bool sub_163400(int a1, int a2, int a3, int a4)
{
  int v4; // ebx
  bool result; // eax
  int16_t v6; // [esp+4h] [ebp-18h]
  _BYTE v7[12]; // [esp+8h] [ebp-14h] BYREF
  int v8; // [esp+14h] [ebp-8h]

  v8 = a4;
  v4 = dword_18AD60;
  dword_18AD4C = 1;
  if ( dword_18AD60 )
  {
    v6 = sub_15EB44();
    sub_15E3A8((int)v7, 1, v4, 1174, 0x496u, v6, 1);
    result = (v7[0] & 0x10) != 0;
    if ( (v7[0] & 0x10) != 0 )
    {
      LOBYTE(dword_18AD50) = dword_18AD50 | 0x10;
      byte_18AD58 |= 0x10u;
      byte_18AD54 |= 0x10u;
    }
  }
  return result;
}
// 18AD4C: using guessed type int dword_18AD4C;
// 18AD50: using guessed type int dword_18AD50;
// 18AD54: using guessed type char byte_18AD54;
// 18AD58: using guessed type char byte_18AD58;
// 18AD60: using guessed type int dword_18AD60;


//----- (00163484) --------------------------------------------------------
int sub_163484()
{
  int result; // eax
  _BYTE v1[36]; // [esp+0h] [ebp-24h] BYREF

  if ( dword_18AD5C )
  {
    v1[1] = 11;
    return int386(33, v1, v1);
  }
  return result;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18AD5C: using guessed type int dword_18AD5C;


//----- (001634AC) --------------------------------------------------------
int sub_1634AC(int a1, int a2)
{
  _DWORD v3[7]; // [esp+0h] [ebp-38h] BYREF
  _BYTE v4[28]; // [esp+1Ch] [ebp-1Ch] BYREF

  if ( !dword_18AD4C )
  {
    dword_18AD4C = 1;
    if ( dword_18AD60 )
    {
      if ( sub_1633C4(a1, a2, 1, dword_18AD60) )
      {
        byte_18AD54 |= 0x10u;
        LOBYTE(dword_18AD50) = dword_18AD50 | 0x10;
        byte_18AD58 |= 0x10u;
      }
    }
  }
  BYTE1(v3[0]) = byte_18AD58;
  int386(22, v3, v3);
  if ( !LOWORD(v3[0]) )
    return 0;
  if ( LOBYTE(v3[0]) == 0xE0 )
    LOBYTE(v3[0]) = 0;
  if ( LOBYTE(v3[0]) )
    BYTE1(v3[0]) = 0;
  if ( dword_18AD5C )
  {
    v4[1] = 11;
    int386(33, v4, v4);
  }
  return LOWORD(v3[0]);
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18AD4C: using guessed type int dword_18AD4C;
// 18AD50: using guessed type int dword_18AD50;
// 18AD54: using guessed type char byte_18AD54;
// 18AD58: using guessed type char byte_18AD58;
// 18AD5C: using guessed type int dword_18AD5C;
// 18AD60: using guessed type int dword_18AD60;


//----- (0016356C) --------------------------------------------------------
bool sub_16356C(int a1, int a2)
{
  char v2; // zf
  bool v3; // eax
  bool v4; // ecx
  _BYTE v6[36]; // [esp+0h] [ebp-24h] BYREF

  v2 = dword_18AD4C == 0;
  if ( !dword_18AD4C )
  {
    dword_18AD4C = 1;
    v2 = dword_18AD60 == 0;
    if ( dword_18AD60 )
    {
      v3 = sub_1633C4(a1, a2, 1, dword_18AD60);
      v2 = !v3;
      if ( v3 )
      {
        byte_18AD54 |= 0x10u;
        v2 = 0;
        LOBYTE(dword_18AD50) = dword_18AD50 | 0x10;
        byte_18AD58 |= 0x10u;
      }
    }
  }
  v4 = sub_163B3C(v2);
  if ( dword_18AD50 == 1 && dword_18AD5C )
  {
    v6[1] = 11;
    int386(33, v6, v6);
  }
  return v4;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18AD4C: using guessed type int dword_18AD4C;
// 18AD50: using guessed type int dword_18AD50;
// 18AD54: using guessed type char byte_18AD54;
// 18AD58: using guessed type char byte_18AD58;
// 18AD5C: using guessed type int dword_18AD5C;
// 18AD60: using guessed type int dword_18AD60;


//----- (00163608) --------------------------------------------------------
int sub_163608(int a1, int a2)
{
  _DWORD v3[7]; // [esp+0h] [ebp-38h] BYREF
  _BYTE v4[28]; // [esp+1Ch] [ebp-1Ch] BYREF

  if ( !dword_18AD4C )
  {
    dword_18AD4C = 1;
    if ( dword_18AD60 )
    {
      if ( sub_1633C4(a1, a2, 1, dword_18AD60) )
      {
        byte_18AD54 |= 0x10u;
        LOBYTE(dword_18AD50) = dword_18AD50 | 0x10;
        byte_18AD58 |= 0x10u;
      }
    }
  }
  BYTE1(v3[0]) = byte_18AD58;
  int386(22, v3, v3);
  if ( dword_18AD5C )
  {
    v4[1] = 11;
    int386(33, v4, v4);
  }
  return v3[0];
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18AD4C: using guessed type int dword_18AD4C;
// 18AD50: using guessed type int dword_18AD50;
// 18AD54: using guessed type char byte_18AD54;
// 18AD58: using guessed type char byte_18AD58;
// 18AD5C: using guessed type int dword_18AD5C;
// 18AD60: using guessed type int dword_18AD60;


//----- (001636A0) --------------------------------------------------------
int sub_1636A0(int a1, int a2)
{
  _WORD v3[14]; // [esp+0h] [ebp-1Ch] BYREF

  if ( !dword_18AD4C )
  {
    dword_18AD4C = 1;
    if ( dword_18AD60 )
    {
      if ( sub_1633C4(a1, a2, 1, dword_18AD60) )
      {
        byte_18AD54 |= 0x10u;
        LOBYTE(dword_18AD50) = dword_18AD50 | 0x10;
        byte_18AD58 |= 0x10u;
      }
    }
  }
  HIBYTE(v3[0]) = byte_18AD54;
  int386(22, v3, v3);
  return v3[0];
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18AD4C: using guessed type int dword_18AD4C;
// 18AD50: using guessed type int dword_18AD50;
// 18AD54: using guessed type char byte_18AD54;
// 18AD58: using guessed type char byte_18AD58;
// 18AD60: using guessed type int dword_18AD60;


//----- (0016371C) --------------------------------------------------------
int sub_16371C(int a1, int a2, int a3, int a4, unsigned int a5)
{
  _DWORD v6[3]; // [esp+0h] [ebp-24h] BYREF
  uint8_t v7; // [esp+Ch] [ebp-18h]

  if ( !dword_18AD4C )
  {
    a3 = 1;
    a4 = dword_18AD60;
    dword_18AD4C = 1;
    if ( dword_18AD60 )
    {
      a1 = sub_1633C4(a1, a2, 1, dword_18AD60);
      if ( a1 )
      {
        LOBYTE(a2) = byte_18AD54 | 0x10;
        byte_18AD54 |= 0x10u;
        BYTE1(a1) = dword_18AD50 | 0x10;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
        BYTE1(a2) = byte_18AD58 | 0x10;
        LOBYTE(dword_18AD50) = dword_18AD50 | 0x10;
        byte_18AD58 |= 0x10u;
      }
    }
  }
  if ( !a5 )
  {
    sub_1632E8(a1, a2, a3, a4);
    return 0;
  }
  if ( a5 <= 1 )
  {
    if ( dword_18AD64 )
    {
      sub_15E814(27);
      sub_15E814(35);
      dword_18AD64 = 0;
      dword_18AD5C = 1;
    }
    return 0;
  }
  if ( a5 != 2 )
    return -7;
  v6[0] = 13056;
  int386(33, v6, v6);
  return v7;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18AD4C: using guessed type int dword_18AD4C;
// 18AD50: using guessed type int dword_18AD50;
// 18AD54: using guessed type char byte_18AD54;
// 18AD58: using guessed type char byte_18AD58;
// 18AD5C: using guessed type int dword_18AD5C;
// 18AD60: using guessed type int dword_18AD60;
// 18AD64: using guessed type int dword_18AD64;


//----- (00163800) --------------------------------------------------------
int sub_163800(int a1, int a2)
{
  int v4; // edi
  int v5; // eax
  int v6; // ebp
  int v7; // esi
  int v8; // [esp+0h] [ebp-18h]

  if ( sub_15F1E0() && (sub_168549(a1 + 1) & 0xF) != 0 && (a2 & sub_168549(a1 + 4)) != 0 )
    return -115200;
  v4 = a1 + 3;
  sub_168545();
  v5 = sub_168549(a1 + 3);
  v6 = v5;
  LOBYTE(v5) = v5 | 0x80;
  sub_168560(a1 + 3, v5);
  v8 = sub_168549(a1);
  v7 = sub_168549(a1 + 1);
  sub_168560(v4, v6);
  sub_168541();
  return v8 | (v7 << 8);
}


//----- (00163B3C) --------------------------------------------------------
bool sub_163B3C( int a1)
{
  /* asm: int     16h; KEYBOARD - - DOS/BIOS level, not needed in the port (wave 184) */;
  return !a1;
}


//----- (00163B59) --------------------------------------------------------
void sub_163B59(int a1, int a2)
{
  *MK_FP(a2, a1) = *MK_FP(a2, a1) + 1;
}


//----- (00163B9E) --------------------------------------------------------
void sub_163B9E()
{
  if ( !word_18ADA8 && byte_18AFD0 )
  {
    if ( byte_184A22 )
    {
      if ( byte_184A22 == 1 )
      {
        _DOS4G_hook_init();
      }
      else if ( byte_184A22 == 9 )
      {
        _Intel_hook_init();
      }
      else
      {
        _Phar_hook_init();
      }
    }
    else
    {
      _Ergo_hook_init();
    }
    sub_163C58();
  }
}
// 163EB8: using guessed type int _Phar_hook_init(void);
// 163FA8: using guessed type int _DOS4G_hook_init(void);
// 163FEE: using guessed type int _Ergo_hook_init(void);
// 164046: using guessed type int _Intel_hook_init(void);
// 184A22: using guessed type char byte_184A22;
// 18ADA8: using guessed type int16_t word_18ADA8;
// 18AFD0: using guessed type char byte_18AFD0;


//----- (00163BFB) --------------------------------------------------------
void sub_163BFB()
{
  if ( word_18ADA8 )
  {
    if ( byte_184A22 )
    {
      if ( byte_184A22 == 1 )
      {
        _DOS4G_hook_fini();
      }
      else if ( byte_184A22 == 9 )
      {
        _Intel_hook_fini();
      }
      else
      {
        _Phar_hook_fini();
      }
    }
    else
    {
      _Ergo_hook_fini();
    }
  }
}
// 163F7B: using guessed type int _Phar_hook_fini(void);
// 163FD5: using guessed type int _DOS4G_hook_fini(void);
// 16402C: using guessed type int _Ergo_hook_fini(void);
// 16409E: using guessed type int _Intel_hook_fini(void);
// 184A22: using guessed type char byte_184A22;
// 18ADA8: using guessed type int16_t word_18ADA8;


//----- (00163C58) --------------------------------------------------------
void sub_163C58()
{
  ;
}


//----- (00163C6D) --------------------------------------------------------
void sub_163C6D()
{
  hr_outbyte(0x20u, 0x20u);
  hr_outbyte(0xA0u, 0x20u);
  hr_outbyte(0xF0u, 0);
  sub_163C7A();
}
// 163C6D: using guessed type void sub_163C6D();
// 163C7A: using guessed type void sub_163C7A(void);


//----- (00163C7A) --------------------------------------------------------
void sub_163C7A()
{
  _DWORD v1[16]; // [esp-24h] [ebp-40h] BYREF

  v1[8] = (uint16_t)__DS__;
  v1[7] = (uint16_t)__ES__;
  _EBP = v1;
  /* asm: fnstenv byte ptr [ebp+0] - DOS/BIOS level, not needed in the port (wave 184) */;
  /* asm: fclex fdisi - DOS/BIOS level, not needed in the port (wave 184) */;
  _enable();
  ((void (*)(void))_GETDS)();
}


//----- (00163D80) --------------------------------------------------------
void sub_163D80( int a1, double *a2, double a3)
{
  _BOOL1 v3; // zf

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 != -9734 && a1 != -9743 )
  {
    v3 = a1 == -9736;
    if ( a1 != -9736 )
      v3 = a1 == -9739;
    if ( !v3 && (a1 & 0x310) != 0x310 && (a1 & 0x110) == 0x110 )
    {
      /* asm: fstp    st fldz - DOS/BIOS level, not needed in the port (wave 184) */;
      if ( (a1 & 0xC0) != 0xC0 )
        sub_163EAA(a1, a2, a3);
      if ( (a1 & 8) != 0 )
        /* asm: fstp    st - DOS/BIOS level, not needed in the port (wave 184) */;
    }
  }
}
// 163DC7: inconsistent fpu stack


//----- (00163E0D) --------------------------------------------------------
void sub_163E0D( int a1, int a2, double *a3, int a4, double a5)
{
  double v5; // st7

  if ( a1 != -9731 )
  {
    if ( (a1 & 0x110) == 0x110 )
    {
      v5 = sub_163E5F(SBYTE1(a1), a2, a4, a5);
      if ( (a1 & 0xC0) != 0xC0 )
        sub_163EAA(a1, a3, v5);
      if ( (a1 & 8) != 0 )
        /* asm: fstp    st - DOS/BIOS level, not needed in the port (wave 184) */;
    }
    else if ( (a1 & 0xC0) == 0xC0 )
    {
      sub_163E85(a1 & 0x1C0, a1, (int)&unk_18ADB4);
    }
    else
    {
      sub_163E5F(SBYTE1(a1), a2, a4, a5);
    }
  }
}
// 163E25: inconsistent fpu stack


//----- (00163E5F) --------------------------------------------------------
double sub_163E5F( int a1, int a2, int a3, double a4)
{
  _BOOL1 v4; // c0
  char v5; // c2
  _BOOL1 v6; // c3
  double result; // st7

  v4 = a4 < 0.0;
  v5 = 0;
  v6 = a4 == 0.0;
  *(_WORD *)(a2 + 20) = a3;
  if ( (a1 & 4) != 0 )
    result = dbl_18ADBE;
  else
    result = flt_18ADC6;
  if ( (*(_WORD *)(a2 + 20) & 0x100) != 0 )
    return -result;
  return result;
}
// 18ADBE: using guessed type double dbl_18ADBE;
// 18ADC6: using guessed type float flt_18ADC6;


//----- (00163E85) --------------------------------------------------------
int64_t sub_163E85(int a1, int a2, int _ESI)
{
  _BOOL1 v3; // cc
  int64_t result; // rax
  int v5; // [esp-4h] [ebp-4h]

  if ( (a2 & 0x400) != 0 )
    LOBYTE(a1) = a2 & 7;
  else
    LOBYTE(a1) = 0;
  v5 = a1;
  while ( 1 )
  {
    v3 = (char)a1 < 1;
    LOBYTE(a1) = a1 - 1;
    if ( v3 )
      break;
    /* asm: fincstp - DOS/BIOS level, not needed in the port (wave 184) */;
  }
  /* asm: fstp    st fld     tbyte ptr [esi] - DOS/BIOS level, not needed in the port (wave 184) */;
  HIDWORD(result) = v5;
  while ( 1 )
  {
    v3 = BYTE4(result)-- < 1;
    if ( v3 )
      break;
    /* asm: fdecstp - DOS/BIOS level, not needed in the port (wave 184) */;
  }
  return result;
}
// 163E98: inconsistent fpu stack


//----- (00163EAA) --------------------------------------------------------
double sub_163EAA( int a1, double *a2, double result)
{
  if ( (a1 & 4) != 0 )
    *a2 = result;
  else
    *(float *)a2 = result;
  return result;
}


