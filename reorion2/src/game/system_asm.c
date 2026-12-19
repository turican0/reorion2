#include <stdarg.h>
#include "orion_common.h"

/* low level helpers (startup, interrupts, chars) (0x144348 - 0x144EAC) */

//----- (00144348) --------------------------------------------------------
_DWORD *sub_144348(int a1, int a2)
{
  _DWORD *result; // eax
  int v3a[8]; // [esp+0h] [ebp-3Ch] - v3..v10 of the frame, adjacent (the code indexes them)
  int v11; // [esp+20h] [ebp-1Ch]
  int k; // [esp+24h] [ebp-18h]
  int v13; // [esp+2Ch] [ebp-10h]
  int j; // [esp+30h] [ebp-Ch]
  int i; // [esp+34h] [ebp-8h]
  int v16; // [esp+38h] [ebp-4h]

  dword_1BB900 = (int)&unk_1C0E7C;
  sub_14475C();
  if ( dword_1BBA52 >> 16 >= 5 )
  {
    result = PoolAlloc_110B89(20000);
    dword_1B3E74 = (int)result;
    word_1B43A8[0] = 19;
    word_1B43B8[0] = 0;
    word_1B43C8[0] = 0;
    for ( i = 0; i < 255; ++i )
    {
      byte_1B43D8[i] = 8;
      result = (_DWORD *)i;
    }
    v11 = 0;
    for ( j = 0; j < 256; ++j )
    {
      dword_1B49D8[j] = v11;
      for ( k = 0; k < 19; ++k )
      {
        v13 = dword_184B00[16 * j + dword_184A5C[k]];
        for ( i = 0; i < 8; ++i )
          *(v3a + i) = 0;
        if ( (v13 & 0x10000000) != 0 )
          v3a[0] = 1;
        if ( (v13 & 0x1000000) != 0 )
          v3a[1] = 1;
        if ( (0x100000u & v13) != 0 ) // PORT (wave 25q): asm `test esi, offset loc_100000` = constant 0x100000
          v3a[2] = 1;
        if ( ((unsigned int)sub_10000 & v13) != 0 )
          v3a[3] = 1;
        if ( (v13 & 0x1000) != 0 )
          v3a[4] = 1;
        if ( (v13 & 0x100) != 0 )
          v3a[5] = 1;
        if ( (v13 & 0x10) != 0 )
          v3a[6] = 1;
        if ( (v13 & 1) != 0 )
          v3a[7] = 1;
        v16 = 0;
        for ( i = 0; i < 8; ++i )
        {
          if ( *(v3a + i) )
          {
            if ( v16 > 0 )
            {
              *(_BYTE *)(v11 + dword_1B3E74) = v16 + 0x80;
              ++v11;
            }
            *(_BYTE *)(v11 + dword_1B3E74) = 1;
            ++v11;
            v16 = 0;
          }
          else
          {
            ++v16;
          }
        }
        *(_BYTE *)(v11 + dword_1B3E74) = 0x80;
        ++v11;
      }
      if ( (v11 & 3) != 0 )
        ++v11;
      if ( (v11 & 3) != 0 )
        ++v11;
      if ( (v11 & 3) != 0 )
        ++v11;
      result = (_DWORD *)j;
    }
  }
  else
  {
    result = PoolAlloc_110B89(20000);
    dword_1B3E74 = (int)result;
    word_1B43A8[0] = 8;
    word_1B43B8[0] = 0;
    word_1B43C8[0] = 0;
    for ( i = 0; i < 255; ++i )
    {
      byte_1B43D8[i] = 4;
      result = (_DWORD *)i;
    }
    v11 = 0;
    for ( j = 0; j < 256; ++j )
    {
      dword_1B49D8[j] = v11;
      for ( k = 0; k < 8; ++k )
      {
        v13 = dword_184B00[16 * j + dword_184AA8[k]];
        for ( i = 0; i < 8; ++i )
          *(v3a + i) = 0;
        if ( (v13 & 0x1000000) != 0 )
          v3a[0] = 1;
        if ( ((unsigned int)sub_10000 & v13) != 0 )
          v3a[1] = 1;
        if ( (v13 & 0x100) != 0 )
          v3a[2] = 1;
        if ( (v13 & 1) != 0 )
          v3a[3] = 1;
        v16 = 0;
        for ( i = 0; i < 4; ++i )
        {
          if ( *(v3a + i) )
          {
            if ( v16 > 0 )
            {
              *(_BYTE *)(v11 + dword_1B3E74) = v16 + 0x80;
              ++v11;
            }
            *(_BYTE *)(v11 + dword_1B3E74) = 1;
            ++v11;
            v16 = 0;
          }
          else
          {
            ++v16;
          }
        }
        *(_BYTE *)(v11 + dword_1B3E74) = 0x80;
        ++v11;
      }
      if ( (v11 & 3) != 0 )
        ++v11;
      if ( (v11 & 3) != 0 )
        ++v11;
      if ( (v11 & 3) != 0 )
        ++v11;
      result = (_DWORD *)j;
    }
  }
  return result;
}
// 10000: using guessed type void sub_10000();
// 184A5C: using guessed type int dword_184A5C[19];
// 184AA8: using guessed type int dword_184AA8[19];
// 184B00: using guessed type int dword_184B00[4096];
// 1B3E74: using guessed type int dword_1B3E74;
// 1B43A8: using guessed type int16_t word_1B43A8[8];
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B43C8: using guessed type int16_t word_1B43C8[8];
// 1B49D8: using guessed type int dword_1B49D8[406];
// 1BB900: using guessed type int dword_1BB900;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0014475C) --------------------------------------------------------
int16_t sub_14475C()
{
  int i; // [esp+0h] [ebp-10h]
  int k; // [esp+0h] [ebp-10h]
  int j; // [esp+4h] [ebp-Ch]
  int m; // [esp+4h] [ebp-Ch]
  char v5; // [esp+8h] [ebp-8h]
  char v6; // [esp+Ch] [ebp-4h]

  v5 = dword_184A58;
  v6 = dword_184A58;
  for ( i = 0; i < 16; ++i )
  {
    for ( j = 0; j < 3; ++j )
    {
      byte_1BB359[4 * i + j] = byte_188D40[3 * i + j];
      byte_1BB719[4 * i + j] = byte_188D40[3 * i + j];
    }
  }
  for ( k = 0; k < 24; ++k )
  {
    for ( m = 0; m < 24; ++m )
    {
      if ( (uint8_t)byte_188B00[24 * k + m] == 255 )
      {
        *(_BYTE *)(24 * k + m + dword_1BB900) = 0;
      }
      else if ( byte_188B00[24 * k + m] )
      {
        if ( byte_188B00[24 * k + m] == 2 )
          *(_BYTE *)(24 * k + m + dword_1BB900) = v6;
        else
          *(_BYTE *)(24 * k + m + dword_1BB900) = v5;
      }
    }
  }
  return SetMouseList_123E6C((int)unk_184AF4, 1);
}
// 184A58: using guessed type int dword_184A58;
// 1BB900: using guessed type int dword_1BB900;


//----- (001449CC) --------------------------------------------------------
int64_t sub_1449CC(int64_t a1, int a2, int a3)
{
  int64_t v3; // rdi
  int v4; // eax
  int v5; // edx
  _BOOL1 v6; // sf

  v3 = a1;
  v4 = 0;
  do
  {
    v5 = v3;
    LOBYTE(v4) = *(_BYTE *)HIDWORD(v3);
    ++HIDWORD(v3);
    v6 = v4 - 128 < 0;
    if ( v4 != 128 )
    {
      do
      {
        while ( !v6 )
        {
          LOWORD(v4) = v4 & 0x7F;
          LODWORD(v3) = v4 + v3;
          LOBYTE(v4) = *(_BYTE *)HIDWORD(v3);
          ++HIDWORD(v3);
          v6 = (char)(v4 + 0x80) < 0;
          if ( (_BYTE)v4 == 0x80 )
            goto LABEL_7;
        }
        // PORT (wave 23, x64 fix): `*(_BYTE*)v3` dereferenced the FULL 64-bit
        // v3 on x64 (dest-ptr-low32 | src-ptr-high32 combined into one bogus
        // address) instead of just the packed low-32-bit dest pointer - this
        // int64-as-two-32bit-pointers trick only ever worked on x86, where a
        // real pointer IS 32 bits. Force the truncation explicitly so both
        // platforms dereference just the dest half, matching x86's implicit
        // 64->32 pointer narrowing.
        *(_BYTE *)(uintptr_t)LODWORD(v3) = *(_BYTE *)(v4 + a2 - 1);
        LODWORD(v3) = v3 + 1;
        LOBYTE(v4) = *(_BYTE *)HIDWORD(v3);
        ++HIDWORD(v3);
        v6 = (char)(v4 + 0x80) < 0;
      }
      while ( (_BYTE)v4 != 0x80 );
    }
LABEL_7:
    LODWORD(v3) = HIDWORD(qword_184530) + v5;
    --a3;
  }
  while ( a3 );
  return a1;
}
// 1449CC: could not find valid save-restore pair for edi
// 1449CC: could not find valid save-restore pair for esi
// 184532: using guessed type int dword_184532;


//----- (00144A06) --------------------------------------------------------
int64_t sub_144A06(int64_t a1, int a2, int a3)
{
  int64_t v3; // rdi
  int v4; // eax
  int v5; // edx
  _BOOL1 v6; // sf

  v3 = a1;
  v4 = 0;
  do
  {
    v5 = v3;
    LOBYTE(v4) = *(_BYTE *)HIDWORD(v3);
    ++HIDWORD(v3);
    v6 = v4 - 128 < 0;
    if ( v4 != 128 )
    {
      do
      {
        while ( !v6 )
        {
          LOWORD(v4) = v4 & 0x7F;
          LODWORD(v3) = v4 + v3;
          LOBYTE(v4) = *(_BYTE *)HIDWORD(v3);
          ++HIDWORD(v3);
          v6 = (char)(v4 + 0x80) < 0;
          if ( (_BYTE)v4 == 0x80 )
            goto LABEL_9;
        }
        // PORT (wave 23, x64 fix): see sub_1449CC - dereference just the
        // packed low-32-bit dest pointer, not the full 64-bit v3.
        if ( (_BYTE)v4 )
          *(_BYTE *)(uintptr_t)LODWORD(v3) = *(_BYTE *)(v4 + a2 - 1);
        LODWORD(v3) = v3 + 1;
        LOBYTE(v4) = *(_BYTE *)HIDWORD(v3);
        ++HIDWORD(v3);
        v6 = (char)(v4 + 0x80) < 0;
      }
      while ( (_BYTE)v4 != 0x80 );
    }
LABEL_9:
    LODWORD(v3) = HIDWORD(qword_184530) + v5;
    --a3;
  }
  while ( a3 );
  return a1;
}
// 144A06: could not find valid save-restore pair for edi
// 144A06: could not find valid save-restore pair for esi
// 184532: using guessed type int dword_184532;


//----- (00144A46) --------------------------------------------------------
void sub_144A46()
{
  _disable();
}


//----- (00144A48) --------------------------------------------------------
void sub_144A48()
{
  _enable();
}


//----- (00144A91) --------------------------------------------------------
void sub_144A91()
{
  int64_t v0; // rt2
  int v1; // ebx
  int v2; // eax
  _DWORD *v3; // edi
  char *v4; // esi
  _DWORD *v5; // edi
  _DWORD *v6; // esi
  char *v7; // esi
  int v8 = 0; // edx
  int v9; // eax
  char *v10; // esi

  LOWORD(dword_1BBA3E) = 0;
  dword_1BB8AC = 0;
  byte_188D94 = 0;
  dword_188D8C = 0;
  dword_188D90 = 0;
  LOWORD(dword_1BBA42) = mouseX_1BBA38;
  HIWORD(dword_1BBA3E) = HIWORD(mouseY_1BBA34);
  byte_188D95 = 26;
  byte_188D96 = 24;
  if ( (uint16_t)(HIWORD(mouseY_1BBA34) + 24) >= 0x1E0u )
    byte_188D96 = -32 - BYTE2(dword_1BBA3E);
  dword_188D7A = (uint16_t)(5 * HIWORD(dword_1BBA64));
  dword_188D7E = (uint16_t)dword_1BBA42 + 640 * HIWORD(dword_1BBA3E);
  v0 = (unsigned int)dword_188D7E % (int64_t)(int)sub_10000;
  word_188D82 = (unsigned int)dword_188D7E / (int64_t)(int)sub_10000;
  word_188D82 += dword_188D7A;
  word_188D78 = v0 & 1;
  dword_188D84 = v0 - (v0 & 1);
  v1 = v0 - (v0 & 1) + 15386;
  if ( v1 >= (int)sub_10000 )
  {
    byte_188D94 = 1;
    dword_188D8C = 24 - (unsigned int)(v1 - (_DWORD)sub_10000) / 640LL;
    LOWORD(dword_1BBA3E) = 24 - (unsigned int)(v1 - (_DWORD)sub_10000) / 640LL;
    v1 = 640;
    v2 = dword_188D84 + 640 * dword_188D8C;
    dword_188D90 = 0;
    if ( v2 < 0xFFFF )
    {
      v1 = (int)sub_10000 - v2;
      dword_188D90 = (int)sub_10000 - v2;
      if ( (void (*)())((char *)sub_10000 - v2) == (void (*)())26 )
      {
        dword_188D90 = 0;
        ++dword_188D8C;
      }
    }
  }
  dword_1BB8AC = v1;
  sub_138C58();
  v3 = (_DWORD *)dword_1BB8B0;
  v4 = ((char *)PortVga_VideoWindow() - 3) + dword_188D84 + 3;
  dword_188D97 = 0;
  dword_188D9B = 0;
  if ( byte_188D95 == 26 )
  {
    while ( dword_188D9B < (uint8_t)byte_188D96 )
    {
      if ( byte_188D94 == 1 && (dword_188D97 = 0, dword_188D9B == dword_188D8C) )
      {
        do
        {
          if ( dword_188D97 == dword_188D90 )
          {
            ++word_188D82;
            sub_138C58();
            v7 = ((char *)PortVga_VideoWindow() - 3) + 3;
            HIWORD(v8) = 0;
            v9 = (uint16_t)word_188D82 - dword_188D7A;
            switch ( v9 )
            {
              case 1:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 257 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 257];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 383) + 3;
                }
                break;
              case 2:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 513 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 513];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 127) + 3;
                }
                break;
              case 3:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 129 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 129];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 511) + 3;
                }
                break;
              default:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 385 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 385];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 255) + 3;
                }
                break;
            }
            v4 = v10 + 1;
            if ( word_188D78 == 1 )
              --v4;
          }
          *(_BYTE *)v3 = *v4++;
          v3 = (_DWORD *)((char *)v3 + 1);
          ++dword_188D97;
        }
        while ( dword_188D97 <= 25 );
        if ( dword_188D97 == dword_188D90 )
        {
          ++word_188D82;
          sub_138C58();
          v4 = ((char *)PortVga_VideoWindow() - 3) + 3;
        }
        ++dword_188D9B;
        v4 += 614;
      }
      else
      {
        *v3 = *(_DWORD *)v4;
        v6 = v4 + 4;
        v5 = v3 + 1;
        *v5 = *v6++;
        *++v5 = *v6++;
        *++v5 = *v6++;
        *++v5 = *v6++;
        *++v5 = *v6++;
        *(_WORD *)++v5 = *(_WORD *)v6;
        v3 = (_DWORD *)((char *)v5 + 2);
        v4 = (char *)(v6 + 154);
        ++dword_188D9B;
      }
    }
  }
}
// 144A91: could not find valid save-restore pair for edi
// 144A91: could not find valid save-restore pair for esi
// 10000: using guessed type void sub_10000();
// 188D78: using guessed type int16_t word_188D78;
// 188D7A: using guessed type int dword_188D7A;
// 188D7E: using guessed type int dword_188D7E;
// 188D82: using guessed type int16_t word_188D82;
// 188D84: using guessed type int dword_188D84;
// 188D8C: using guessed type int dword_188D8C;
// 188D90: using guessed type int dword_188D90;
// 188D94: using guessed type char byte_188D94;
// 188D95: using guessed type char byte_188D95;
// 188D96: using guessed type char byte_188D96;
// 188D97: using guessed type int dword_188D97;
// 188D9B: using guessed type int dword_188D9B;
// 1BB8AC: using guessed type int dword_1BB8AC;
// 1BB8B0: using guessed type int dword_1BB8B0;
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;
// 1BBA3E: using guessed type int dword_1BBA3E;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BBA64: using guessed type int dword_1BBA64;


//----- (00144EAC) --------------------------------------------------------
void sub_144EAC()
{
  int64_t v0; // rt2
  int v1; // ebx
  int v2; // eax
  char *v3; // esi
  char *v4; // edi
  _DWORD *v5; // edi
  _DWORD *v6; // esi
  char *v7; // edi
  int v8 = 0; // edx
  int v9; // eax
  char *v10; // edi

  LOWORD(dword_1BBA3E) = 0;
  dword_1BB8AC = 0;
  byte_188D94 = 0;
  dword_188D8C = 0;
  dword_188D90 = 0;
  byte_188D95 = 26;
  byte_188D96 = 24;
  if ( (uint16_t)(HIWORD(dword_1BBA3E) + 24) >= 0x1E0u )
    byte_188D96 = -32 - BYTE2(dword_1BBA3E);
  dword_188D7A = (uint16_t)(5 * HIWORD(dword_1BBA64));
  dword_188D7E = (uint16_t)dword_1BBA42 + WORD2(qword_184530) * HIWORD(dword_1BBA3E);
  v0 = (unsigned int)dword_188D7E % (int64_t)(int)sub_10000;
  word_188D82 = (unsigned int)dword_188D7E / (int64_t)(int)sub_10000;
  word_188D82 += dword_188D7A;
  word_188D78 = v0 & 1;
  dword_188D84 = v0 - (v0 & 1);
  v1 = v0 - (v0 & 1) + 15386;
  if ( v1 >= (int)sub_10000 )
  {
    byte_188D94 = 1;
    dword_188D8C = 24 - (unsigned int)(v1 - (_DWORD)sub_10000) / 640LL;
    LOWORD(dword_1BBA3E) = 24 - (unsigned int)(v1 - (_DWORD)sub_10000) / 640LL;
    v2 = dword_188D84 + 640 * dword_188D8C;
    dword_188D90 = 0;
    if ( v2 < 0xFFFF )
    {
      dword_188D90 = (int)sub_10000 - v2;
      if ( (void (*)())((char *)sub_10000 - v2) == (void (*)())26 )
      {
        dword_188D90 = 0;
        ++dword_188D8C;
      }
    }
  }
  sub_138C34();
  v3 = (char *)dword_1BB8B0;
  v4 = ((char *)PortVga_VideoWindow() - 3) + dword_188D84 + 3;
  dword_188D97 = 0;
  dword_188D9B = 0;
  if ( byte_188D95 == 26 )
  {
    while ( dword_188D9B < (uint8_t)byte_188D96 )
    {
      if ( byte_188D94 == 1 && (dword_188D97 = 0, dword_188D9B == dword_188D8C) )
      {
        do
        {
          if ( dword_188D97 == dword_188D90 )
          {
            ++word_188D82;
            sub_138C34();
            v7 = ((char *)PortVga_VideoWindow() - 3) + 3;
            HIWORD(v8) = 0;
            v9 = (uint16_t)word_188D82 - dword_188D7A;
            switch ( v9 )
            {
              case 1:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 257 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 257];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 383) + 3;
                }
                break;
              case 2:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 513 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 513];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 127) + 3;
                }
                break;
              case 3:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 129 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 129];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 511) + 3;
                }
                break;
              default:
                LOWORD(v8) = dword_1BBA42;
                if ( dword_188D97 + v8 + 1 >= 385 )
                {
                  /* PORT (vlna 26 pokr. 41): v asm je tady `add si, word ptr dword_1BBA42`,
   tedy 16BITOVY soucet do zakladu VESA okna (0xA0000, spodni slovo 0) -
   vysledek je proste "zaklad okna + x". IDA z toho udelala
   `LOWORD(v7) = x + (uint16_t)&loc_9FFFD + 3`, coz v portu prepisovalo
   spodnich 16 bitu SKUTECNEHO ukazatele (okno portu neni zarovnane na
   64 KB) -> na prechodu banky se kus grafiky vykreslil na spatne misto. */
                  v7 = (char *)PortVga_VideoWindow() + (uint16_t)dword_1BBA42;
                  v10 = &v7[dword_188D97 - 385];
                }
                else
                {
                  v10 = ((char *)PortVga_VideoWindow() - 3) + (uint16_t)(dword_1BBA42 + 255) + 3;
                }
                break;
            }
            v4 = v10 + 1;
            if ( word_188D78 == 1 )
              --v4;
          }
          *v4++ = *v3++;
          ++dword_188D97;
        }
        while ( dword_188D97 <= 25 );
        if ( dword_188D97 == dword_188D90 )
        {
          ++word_188D82;
          sub_138C34();
          v4 = ((char *)PortVga_VideoWindow() - 3) + 3;
        }
        ++dword_188D9B;
        v4 += 614;
      }
      else
      {
        *(_DWORD *)v4 = *(_DWORD *)v3;
        v6 = v3 + 4;
        v5 = v4 + 4;
        *v5 = *v6++;
        *++v5 = *v6++;
        *++v5 = *v6++;
        *++v5 = *v6++;
        *++v5 = *v6++;
        *(_WORD *)++v5 = *(_WORD *)v6;
        v3 = (char *)v6 + 2;
        v4 = (char *)(v5 + 154);
        ++dword_188D9B;
      }
    }
  }
}
// 144EAC: could not find valid save-restore pair for edi
// 144EAC: could not find valid save-restore pair for esi
// 10000: using guessed type void sub_10000();
// 184530: using guessed type int64_t qword_184530;
// 188D78: using guessed type int16_t word_188D78;
// 188D7A: using guessed type int dword_188D7A;
// 188D7E: using guessed type int dword_188D7E;
// 188D82: using guessed type int16_t word_188D82;
// 188D84: using guessed type int dword_188D84;
// 188D8C: using guessed type int dword_188D8C;
// 188D90: using guessed type int dword_188D90;
// 188D94: using guessed type char byte_188D94;
// 188D95: using guessed type char byte_188D95;
// 188D96: using guessed type char byte_188D96;
// 188D97: using guessed type int dword_188D97;
// 188D9B: using guessed type int dword_188D9B;
// 1BB8AC: using guessed type int dword_1BB8AC;
// 1BB8B0: using guessed type int dword_1BB8B0;
// 1BBA3E: using guessed type int dword_1BBA3E;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BBA64: using guessed type int dword_1BBA64;


