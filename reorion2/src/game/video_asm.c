#include <stdarg.h>
#include "orion_common.h"

/* low level video (0x14529D - 0x146348) */

//----- (0014529D) --------------------------------------------------------
void sub_14529D()
{
  int64_t v0; // rt2
  int v1; // ebx
  int v2; // eax
  char *v3; // esi
  _BYTE *v4; // edi
  char v5; // al
  char v6; // al
  char *v7; // edi
  int v8 = 0; // edx
  int v9; // eax
  char *v10; // edi

  byte_188D94 = 0;
  dword_188D8C = 0;
  dword_188D90 = 0;
  byte_188D95 = 24;
  if ( (uint16_t)(dword_1BBA42 + 24) >= 0x280u )
    byte_188D95 = 0x80 - dword_1BBA42;
  byte_188D96 = 24;
  if ( (uint16_t)(HIWORD(dword_1BBA3E) + 24) >= 0x1E0u )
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
  v3 = (char *)dword_1BBA18;
  v4 = ((char *)PortVga_VideoWindow() - 3) + dword_188D84 + 3;
  dword_188D97 = 0;
  dword_188D9B = 0;
  while ( 1 )
  {
    dword_188D97 = 0;
    if ( dword_188D9B >= (uint8_t)byte_188D96 )
      break;
    if ( byte_188D94 == 1 && dword_188D9B == dword_188D8C )
    {
      while ( 1 )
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
        if ( dword_188D97 >= (uint8_t)byte_188D95 )
          break;
        v6 = *v3++;
        if ( v6 )
          *v4 = v6;
        ++v4;
        if ( ++dword_188D97 > (uint8_t)(byte_188D95 - 1) )
        {
          if ( dword_188D97 == dword_188D90 )
          {
            ++word_188D82;
            sub_138C34();
            v4 = ((char *)PortVga_VideoWindow() - 3) + 3;
          }
          break;
        }
      }
      ++dword_188D9B;
      v4 = &v4[-(uint8_t)byte_188D95 + 640];
      if ( byte_188D95 != 24 )
        v3 += 24 - (uint8_t)byte_188D95;
    }
    else
    {
      while ( dword_188D97 < (uint8_t)byte_188D95 )
      {
        ++dword_188D97;
        v5 = *v3++;
        if ( v5 )
          *v4 = v5;
        ++v4;
      }
      v4 = &v4[-(uint8_t)byte_188D95 + 640];
      ++dword_188D9B;
      if ( byte_188D95 != 24 )
        v3 += 24 - (uint8_t)byte_188D95;
    }
  }
}
// 14529D: could not find valid save-restore pair for edi
// 14529D: could not find valid save-restore pair for esi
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
// 1BBA18: using guessed type int dword_1BBA18;
// 1BBA3E: using guessed type int dword_1BBA3E;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BBA64: using guessed type int dword_1BBA64;


//----- (00145719) --------------------------------------------------------
void sub_145719()
{
  _DWORD *v0; // edi
  _DWORD *v1; // esi
  _DWORD *v2; // edi
  _DWORD *v3; // esi

  LOWORD(dword_1BBA3E) = 0;
  dword_1BB8AC = 0;
  LOWORD(dword_1BBA42) = mouseX_1BBA38;
  HIWORD(dword_1BBA3E) = HIWORD(mouseY_1BBA34);
  byte_188D95 = 26;
  byte_188D96 = 24;
  if ( (uint16_t)(HIWORD(mouseY_1BBA34) + 24) >= 0x1E0u )
    byte_188D96 = -32 - BYTE2(dword_1BBA3E);
  dword_188D7E = (uint16_t)dword_1BBA42 + 640 * HIWORD(dword_1BBA3E);
  word_188D78 = dword_188D7E & 1;
  dword_188D84 = dword_188D7E - (dword_188D7E & 1);
  v0 = (_DWORD *)dword_1BB8B0;
  v1 = (_DWORD *)(dword_188D84 + offPage_1BB90C);
  dword_188D97 = 0;
  for ( dword_188D9B = 0; dword_188D9B < (uint8_t)byte_188D96; ++dword_188D9B )
  {
    *v0 = *v1;
    v3 = v1 + 1;
    v2 = v0 + 1;
    *v2 = *v3++;
    *++v2 = *v3++;
    *++v2 = *v3++;
    *++v2 = *v3++;
    *++v2 = *v3++;
    *(_WORD *)++v2 = *(_WORD *)v3;
    v0 = (_DWORD *)((char *)v2 + 2);
    v1 = v3 + 154;
  }
}
// 145719: could not find valid save-restore pair for edi
// 145719: could not find valid save-restore pair for esi
// 188D78: using guessed type int16_t word_188D78;
// 188D7E: using guessed type int dword_188D7E;
// 188D84: using guessed type int dword_188D84;
// 188D95: using guessed type char byte_188D95;
// 188D96: using guessed type char byte_188D96;
// 188D97: using guessed type int dword_188D97;
// 188D9B: using guessed type int dword_188D9B;
// 1BB8AC: using guessed type int dword_1BB8AC;
// 1BB8B0: using guessed type int dword_1BB8B0;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;
// 1BBA3E: using guessed type int dword_1BBA3E;
// 1BBA42: using guessed type int dword_1BBA42;


//----- (00145850) --------------------------------------------------------
void sub_145850()
{
  _DWORD *v0; // esi
  _DWORD *v1; // edi
  _DWORD *v2; // edi
  _DWORD *v3; // esi

  LOWORD(dword_1BBA3E) = 0;
  dword_1BB8AC = 0;
  byte_188D95 = 26;
  byte_188D96 = 24;
  if ( (uint16_t)(HIWORD(dword_1BBA3E) + 24) >= 0x1E0u )
    byte_188D96 = -32 - BYTE2(dword_1BBA3E);
  dword_188D7E = (uint16_t)dword_1BBA42 + 640 * HIWORD(dword_1BBA3E);
  word_188D78 = dword_188D7E & 1;
  dword_188D84 = dword_188D7E - (dword_188D7E & 1);
  v0 = (_DWORD *)dword_1BB8B0;
  v1 = (_DWORD *)(dword_188D84 + offPage_1BB90C);
  dword_188D97 = 0;
  for ( dword_188D9B = 0; dword_188D9B < (uint8_t)byte_188D96; ++dword_188D9B )
  {
    *v1 = *v0;
    v3 = v0 + 1;
    v2 = v1 + 1;
    *v2 = *v3++;
    *++v2 = *v3++;
    *++v2 = *v3++;
    *++v2 = *v3++;
    *++v2 = *v3++;
    *(_WORD *)++v2 = *(_WORD *)v3;
    v0 = (_DWORD *)((char *)v3 + 2);
    v1 = v2 + 154;
  }
}
// 145850: could not find valid save-restore pair for edi
// 145850: could not find valid save-restore pair for esi
// 188D78: using guessed type int16_t word_188D78;
// 188D7E: using guessed type int dword_188D7E;
// 188D84: using guessed type int dword_188D84;
// 188D95: using guessed type char byte_188D95;
// 188D96: using guessed type char byte_188D96;
// 188D97: using guessed type int dword_188D97;
// 188D9B: using guessed type int dword_188D9B;
// 1BB8AC: using guessed type int dword_1BB8AC;
// 1BB8B0: using guessed type int dword_1BB8B0;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BBA3E: using guessed type int dword_1BBA3E;
// 1BBA42: using guessed type int dword_1BBA42;


//----- (0014595F) --------------------------------------------------------
void sub_14595F()
{
  char *v0; // esi
  _BYTE *v1; // edi
  char v2; // al

  LOWORD(dword_1BBA3E) = 0;
  dword_1BB8AC = 0;
  byte_188D95 = 24;
  if ( (uint16_t)(dword_1BBA42 + 24) >= 0x280u )
    byte_188D95 = 0x80 - dword_1BBA42;
  byte_188D96 = 24;
  if ( (uint16_t)(HIWORD(dword_1BBA3E) + 24) >= 0x1E0u )
    byte_188D96 = -32 - BYTE2(dword_1BBA3E);
  dword_188D7E = (uint16_t)dword_1BBA42 + 640 * HIWORD(dword_1BBA3E);
  word_188D78 = dword_188D7E & 1;
  dword_188D84 = dword_188D7E - (dword_188D7E & 1);
  v0 = (char *)dword_1BBA18;
  v1 = (_BYTE *)(dword_188D84 + offPage_1BB90C);
  dword_188D97 = 0;
  dword_188D9B = 0;
  while ( 1 )
  {
    dword_188D97 = 0;
    if ( dword_188D9B >= (uint8_t)byte_188D96 )
      break;
    while ( dword_188D97 < (uint8_t)byte_188D95 )
    {
      ++dword_188D97;
      v2 = *v0++;
      if ( v2 )
        *v1 = v2;
      ++v1;
    }
    v1 = &v1[-(uint8_t)byte_188D95 + 640];
    ++dword_188D9B;
    if ( byte_188D95 != 24 )
      v0 += 24 - (uint8_t)byte_188D95;
  }
}
// 14595F: could not find valid save-restore pair for edi
// 14595F: could not find valid save-restore pair for esi
// 188D78: using guessed type int16_t word_188D78;
// 188D7E: using guessed type int dword_188D7E;
// 188D84: using guessed type int dword_188D84;
// 188D95: using guessed type char byte_188D95;
// 188D96: using guessed type char byte_188D96;
// 188D97: using guessed type int dword_188D97;
// 188D9B: using guessed type int dword_188D9B;
// 1BB8AC: using guessed type int dword_1BB8AC;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BBA18: using guessed type int dword_1BBA18;
// 1BBA3E: using guessed type int dword_1BBA3E;
// 1BBA42: using guessed type int dword_1BBA42;


//----- (00145ADA) --------------------------------------------------------
void sub_145ADA()
{
  ;
}


//----- (00145AF9) --------------------------------------------------------
void sub_145AF9()
{
  ;
}


//----- (00145B18) --------------------------------------------------------
void sub_145B18()
{
  ;
}


//----- (00145B37) --------------------------------------------------------
void sub_145B37()
{
  ;
}


//----- (00145B56) --------------------------------------------------------
void sub_145B56()
{
  ;
}


//----- (00145B75) --------------------------------------------------------
void sub_145B75()
{
  ;
}


//----- (00145B94) --------------------------------------------------------
void sub_145B94()
{
  ;
}


//----- (00145BB3) --------------------------------------------------------
void sub_145BB3()
{
  ;
}


//----- (00145BD2) --------------------------------------------------------
void sub_145BD2()
{
  ;
}


//----- (00145BF1) --------------------------------------------------------
void sub_145BF1()
{
  ;
}


//----- (00145C10) --------------------------------------------------------
void sub_145C10()
{
  ;
}


//----- (00145C2F) --------------------------------------------------------
void sub_145C2F()
{
  ;
}


//----- (00145C4E) --------------------------------------------------------
void sub_145C4E()
{
  ;
}


//----- (00145C6D) --------------------------------------------------------
void sub_145C6D()
{
  ;
}


//----- (00145C8C) --------------------------------------------------------
void sub_145C8C()
{
  ;
}


//----- (00145CAB) --------------------------------------------------------
void sub_145CAB()
{
  ;
}


//----- (00145CCA) --------------------------------------------------------
void sub_145CCA()
{
  ;
}


//----- (00145CF1) --------------------------------------------------------
void sub_145CF1()
{
  ;
}


//----- (00145D18) --------------------------------------------------------
void sub_145D18()
{
  ;
}


//----- (00145D3F) --------------------------------------------------------
void sub_145D3F()
{
  ;
}


//----- (00145D66) --------------------------------------------------------
void sub_145D66()
{
  ;
}


//----- (00145D85) --------------------------------------------------------
void sub_145D85()
{
  ;
}


//----- (00145DA4) --------------------------------------------------------
void sub_145DA4()
{
  ;
}


//----- (00145DC3) --------------------------------------------------------
void sub_145DC3()
{
  ;
}


//----- (00145DE2) --------------------------------------------------------
void sub_145DE2()
{
  ;
}


//----- (00145E01) --------------------------------------------------------
void sub_145E01()
{
  ;
}


//----- (00145E20) --------------------------------------------------------
void sub_145E20()
{
  ;
}


//----- (00145E3F) --------------------------------------------------------
void sub_145E3F()
{
  ;
}


//----- (00145E5E) --------------------------------------------------------
void sub_145E5E()
{
  ;
}


//----- (00145E7D) --------------------------------------------------------
void sub_145E7D()
{
  ;
}


//----- (00145E9C) --------------------------------------------------------
void sub_145E9C()
{
  ;
}


//----- (00145EBB) --------------------------------------------------------
void sub_145EBB()
{
  ;
}


//----- (00145EDA) --------------------------------------------------------
void sub_145EDA()
{
  ;
}


//----- (00145EF9) --------------------------------------------------------
void sub_145EF9()
{
  ;
}


//----- (00145F18) --------------------------------------------------------
void sub_145F18()
{
  ;
}


//----- (00145F37) --------------------------------------------------------
void sub_145F37()
{
  ;
}


//----- (00145F56) --------------------------------------------------------
void sub_145F56()
{
  ;
}


//----- (00145F75) --------------------------------------------------------
void sub_145F75()
{
  ;
}


//----- (00145F94) --------------------------------------------------------
void sub_145F94()
{
  ;
}


//----- (00145FB3) --------------------------------------------------------
void sub_145FB3()
{
  ;
}


//----- (00145FD2) --------------------------------------------------------
bool sub_145FD2()
{
  // IDA split ONE int386x register block (see Int386xRegs in orion_common.h)
  // into a short array plus separate locals; v2/v3 are really fields v1.status
  // (+28) and v1.f34 (+34). The 0x32 (50-byte) memset zeroes the whole block,
  // which `dword_1BB8F4 = (int)&v1` hands to int386x. v4 ([ebp-8h]) is past the
  // block -> a real local.
  Int386xRegs v1; // [ebp-40h] BYREF - int386x register block
  int v4;         // [ebp-8h]

  MemSet_127678((char *)&dword_1BB8E0, 0x1Cu, 0);
  MemSet_127678((char *)word_1BBA1C, 0xCu, 0);
  v4 = dword_1B06FC;
  MemSet_127678((char *)dword_1B06FC, 0x102u, 0);
  MemSet_127678((char *)&v1, 0x32u, 0);
  v1.status = 20224;
  v1.f34 = dword_1B06F8;
  *(int *)&v1 = 0;
  LOWORD(dword_1BB8E0) = 768;
  LOWORD(dword_1BB8E4) = 16;
  LOWORD(dword_1BB8E8) = 0;
  word_1BBA1C[0] = __SS__;
  dword_1BB8F4 = (int)&v1;
  int386x(49, &dword_1BB8E0);
  // VLNA 16 - PORT: puvodne VESA BIOS detekce (INT 10h AX=4F00h pres int386x,
  // test AX==0x004F). int386x je v portu stub, takze by vzdy vratila false.
  // Port ale VESA-linearni framebuffer POSKYTUJE (Port::Vga pres SDL), takze
  // hlasime "VESA dostupne" -> sub_1252C2 vrati mod 5 (linearni). Viz vlna 16.
  (void)v1.status;   /* 1.50 14609F: cmp byte (AL = 4Fh) - no effect, VESA is forced */
  return true;
}
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 1B06F8: using guessed type int dword_1B06F8;
// 1B06FC: using guessed type int dword_1B06FC;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8F4: using guessed type int dword_1BB8F4;
// 1BBA1C: using guessed type int16_t word_1BBA1C[6];


//----- (001460C1) --------------------------------------------------------
int sub_1460C1()
{
  // Same int386x register block as sub_145FD2 (Int386xRegs): v2/v3 are fields
  // v1.status (+28) and v1.f34 (+34). v4 ([ebp-8h]) is past the block -> local.
  Int386xRegs v1; // [ebp-40h] BYREF - int386x register block
  int v4;         // [ebp-8h]

  MemSet_127678((char *)&dword_1BB8E0, 0x1Cu, 0);
  MemSet_127678((char *)word_1BBA1C, 0xCu, 0);
  v4 = dword_1B06FC;
  MemSet_127678((char *)dword_1B06FC, 0x102u, 0);
  MemSet_127678((char *)&v1, 0x32u, 0);
  v1.status = 20224;
  v1.f34 = dword_1B06F8;
  *(int *)&v1 = 0;
  LOWORD(dword_1BB8E0) = 768;
  LOWORD(dword_1BB8E4) = 16;
  LOWORD(dword_1BB8E8) = 0;
  word_1BBA1C[0] = __SS__;
  dword_1BB8F4 = (int)&v1;
  int386x(49, &dword_1BB8E0);
  LOWORD(dword_1BB8E0) = 20231;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 0;
  int386(16, &dword_1BB8E0, &dword_1BB8E0);
  // PORT: int386/int386x are no-op stubs, so the VESA mode-info block is never
  // filled: v1.status stays 0 (not the 0x4F "VESA present" AL) and v4's mode
  // info is all zero, so the original math would fall to the else branch (512).
  // For the forced linear mode 5 the correct value is 2048 (word_1BBA62 = 0x800,
  // verified via dosbox DUMPMEM). Return it directly so the downstream banking
  // config matches the original. Consistent with wave 16 (VESA forced true).
  (void)v4;   /* 1.50 1461C6: cmp byte (AL = 4Fh) - no effect, the value is forced */
  return 2048;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 1B06F8: using guessed type int dword_1B06F8;
// 1B06FC: using guessed type int dword_1B06FC;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;
// 1BB8F4: using guessed type int dword_1BB8F4;
// 1BBA1C: using guessed type int16_t word_1BBA1C[6];


//----- (001461F0) --------------------------------------------------------
int sub_1461F0()
{
  // Same int386x register block (Int386xRegs): v2/v3/v4/v5 are fields v1.f20
  // (+20), v1.f24 (+24), v1.status (+28), v1.f34 (+34). v6 ([ebp-8h]) is the
  // mode-info pointer, past the block -> a real local.
  Int386xRegs v1; // [ebp-40h] BYREF - int386x register block
  int v6;         // [ebp-8h]

  MemSet_127678((char *)&dword_1BB8E0, 0x1Cu, 0);
  MemSet_127678((char *)word_1BBA1C, 0xCu, 0);
  v6 = dword_1B06FC;
  MemSet_127678((char *)dword_1B06FC, 0x100u, 0);
  MemSet_127678((char *)&v1, 0x32u, 0);
  v1.status = 20225;
  v1.f24 = 257;
  v1.f34 = dword_1B06F8;
  v1.f20 = 0;
  LOWORD(dword_1BB8E0) = 768;
  LOWORD(dword_1BB8E4) = 16;
  LOWORD(dword_1BB8E8) = 0;
  word_1BBA1C[0] = __SS__;
  dword_1BB8F4 = (int)&v1;
  int386x(49, &dword_1BB8E0);
  if ( (*(_BYTE *)(v6 + 2) & 5) == 5 )
    word_1BBA5E = 0;
  if ( (*(_BYTE *)(v6 + 2) & 3) == 3 )
    word_1BBA58 = 0;
  if ( (*(_BYTE *)(v6 + 3) & 5) == 5 )
    word_1BBA5E = 1;
  if ( (*(_BYTE *)(v6 + 3) & 3) == 3 )
    word_1BBA58 = 1;
  // PORT: int386x is a no-op, so the VESA mode-info block (v6/dword_1B06FC) is
  // never filled and *(u16)(v6+4) reads 0 -> upstream `64 / word_1BBA56` divides
  // by zero. The correct mode-5 value is 64 (word_1BBA56 = 0x40, verified via
  // dosbox DUMPMEM). Return it. (word_1BBA5E/58 above stay at their defaults,
  // which is fine for the port's linear framebuffer.)
  return 64;
}
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 1B06F8: using guessed type int dword_1B06F8;
// 1B06FC: using guessed type int dword_1B06FC;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8F4: using guessed type int dword_1BB8F4;
// 1BBA1C: using guessed type int16_t word_1BBA1C[6];
// 1BBA58: using guessed type int16_t word_1BBA58;
// 1BBA5E: using guessed type int16_t word_1BBA5E;


//----- (00146348) --------------------------------------------------------
int sub_146348()
{
  MemSet_127678((char *)&dword_1BB8E0, 0x1Cu, 0);
  MemSet_127678(byte_1BB8C4, 0x1Cu, 0);
  LOWORD(dword_1BB8E0) = 20226;
  dword_1BB8E4 = 257;
  return int386(16, &dword_1BB8E0, byte_1BB8C4);
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;


