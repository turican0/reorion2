#include <stdarg.h>
#include "orion_common.h"

/* palette load, fonts, printing (0x1205E6 - 0x123387) */

//----- (001205E6) --------------------------------------------------------
int LoadPalette_1205E6( int a1, int a2, int a3)
{
  _DWORD *v4; // [esp+2Ch] [ebp-10h]

  v4 = LbxReload_126AFD((int)&unk_1B3E20, (int16_t)(a1 + 1), dword_1B3E78);
  /* PORT (vlna 109): ZACHRANNA BRZDA + sonda. Tohle kopiruje rozsah palety
     [a2..a3] do `byte_1BB358` (1024 B = 256 zaznamu po 4 B) s POCITANOU delkou
     `4 * (a3 - a2) + 4`. Kdyz je `a3` nad 255 (nebo `a2` zaporne), zapis prelezne
     paletu a trefi `byte_1BB758` a hned za nim `dword_1BB880` - ukazatel na tu
     samou paletu. Presne to bylo zmereno: paleta cela v jednickach a
     `dword_1BB880` = 0x01010101, nasledovane padem v `SetPaletteDarkness_132C80`. */
  if ( a2 < 0 || a3 > 255 || a3 < a2 )
  {
    static int rep = 0;
    if ( rep < 4 )
    {
      ++rep;
      PortDebug_CrashLog("LoadPalette_1205E6 mimo paletu: a1=%d a2=%d a3=%d (delka %d B)",
                         a1, a2, a3, 4 * (a3 - a2) + 4);
      PortDebug_Backtrace("paleta.kopie", 5);
    }
    if ( a2 < 0 )
      a2 = 0;
    if ( a3 > 255 )
      a3 = 255;
    if ( a3 < a2 )
      return 0;
  }
  MemCopy_12779E(&byte_1BB358[4 * a2], &v4[a2], 4 * (a3 - a2) + 4);
  dword_1BB900 = (int)(v4 + 256);
  return MarkPaletteChanged_1318D4(a2, a3);
}
// 1B3E78: using guessed type int dword_1B3E78;
// 1BB900: using guessed type int dword_1BB900;


//----- (0012066F) --------------------------------------------------------
int GetStringWidth_12066F(int a1)
{
  int v1; // eax
  int v3; // [esp+0h] [ebp-18h]
  int16_t v4; // [esp+4h] [ebp-14h]
  int v5; // [esp+8h] [ebp-10h]
  int v6; // [esp+10h] [ebp-8h]

  v3 = a1;
  v4 = 0;
  v5 = 0;
  LOWORD(a1) = fontCharSpacing_1B3EA6;
  v6 = a1;
  while ( *(_BYTE *)(v3 + v4) && *(_BYTE *)(v3 + v4) != 21 )
  {
    if ( *(uint8_t *)(v3 + v4) >= 0x20u )
    {
      v1 = (uint8_t)byte_1B3EA8[*(uint8_t *)(v3 + v4)];
      BYTE1(v1) = 0;
      v5 += v6 + v1;
    }
    ++v4;
  }
  return v5;
}
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;


//----- (00120705) --------------------------------------------------------
int16_t sub_120705(int a1, int a2)
{
  int16_t result; // ax
  int i; // [esp+8h] [ebp-4h]
  int j; // [esp+8h] [ebp-4h]

  HIWORD(fontIndex_1B61E4) = a1;
  LOWORD(fontIndex_1B61E4) = a2;
  for ( i = 0; i < 8; ++i )
  {
    fontColors1_1B3E88[i] = byte_1844EC[2 * a2];
    byte_1B3E7C[i] = byte_1844EC[2 * a2];
  }
  word_1B3EA0 = word_1B43A8[a1];
  fontEffect_1B3E86 = 0;
  word_1B3EA4 = word_1B43C8[a1];
  fontCharSpacing_1B3EA6 = word_1B43B8[a1];
  HIWORD(fontHeight_1B3E82) = word_1B3EA0;
  result = word_1B3EA4 + word_1B3EA0;
  fontLineSpacing_1B3EA2 = word_1B3EA4 + word_1B3EA0;
  for ( j = 0; j < 255; ++j )
  {
    byte_1B3EA8[j] = byte_1B43D8[256 * a1 + j];
    dword_1B3FA8[j] = dword_1B49D8[256 * a1 + j];
    result = j;
  }
  return result;
}
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;
// 1B3EA4: using guessed type int16_t word_1B3EA4;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B3FA8: using guessed type int dword_1B3FA8[256];
// 1B43A8: using guessed type int16_t word_1B43A8[8];
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B43C8: using guessed type int16_t word_1B43C8[8];
// 1B49D8: using guessed type int dword_1B49D8[406];
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (00120940) --------------------------------------------------------
int16_t sub_120940(int a1, int a2)
{
  int16_t result; // ax
  int i; // [esp+8h] [ebp-4h]
  int j; // [esp+8h] [ebp-4h]

  HIWORD(fontIndex_1B61E4) = a1;
  for ( i = 0; i < 8; ++i )
  {
    fontColors1_1B3E88[i] = byte_1BC79C[*(uint8_t *)(i + a2)];
    byte_1B3E7C[i] = byte_1BC79C[*(uint8_t *)(i + a2)];
    byte_1B61D8[i] = byte_1BC79C[*(uint8_t *)(i + a2)];
  }
  word_1B3EA0 = word_1B43A8[a1];
  HIWORD(fontHeight_1B3E82) = word_1B43A8[a1];
  fontEffect_1B3E86 = 0;
  word_1B3EA4 = word_1B43C8[a1];
  fontCharSpacing_1B3EA6 = word_1B43B8[a1];
  result = word_1B3EA4 + HIWORD(fontHeight_1B3E82);
  fontLineSpacing_1B3EA2 = word_1B3EA4 + HIWORD(fontHeight_1B3E82);
  for ( j = 0; j < 255; ++j )
  {
    byte_1B3EA8[j] = byte_1B43D8[256 * a1 + j];
    dword_1B3FA8[j] = dword_1B49D8[256 * a1 + j];
    result = j;
  }
  return result;
}
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;
// 1B3EA4: using guessed type int16_t word_1B3EA4;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B3FA8: using guessed type int dword_1B3FA8[256];
// 1B43A8: using guessed type int16_t word_1B43A8[8];
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B43C8: using guessed type int16_t word_1B43C8[8];
// 1B49D8: using guessed type int dword_1B49D8[406];
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (00120BB5) --------------------------------------------------------
int SetFontStyle_120BB5(int a1, int a2)
{
  int i; // [esp+8h] [ebp-4h]

  /* PORT (vlna 108): `a2` je ukazatel na 8bajtovou barevnou rampu. Prichazi sem
     ze slotu okenni tabulky (`fields_184480 + 55*i + 12`, viz sub_11E718) a u
     nekterych oken je NULOVY - tedy tataz otevrena vec jako u zdroje spritu na
     +44 (PRIRUCKA, "NEVYRESENO" od vlny 24: sloty okenni tabulky se neplni).
     Stejna obrana jako v `sub_12B726`: radeji nekreslit nez cist z adresy 0.
     Hlaseni je jednorazove, at je ta fronta porad videt. */
  if ( !a2 )
  {
    static int rep = 0;
    if ( !rep )
    {
      rep = 1;
      PortDebug_CrashLog("SetFontStyle_120BB5: rampa je NULL (a1=%d) - nenaplneny slot okenni tabulky", a1);
      PortDebug_Backtrace("rampa.null", 5);
    }
    return 0;
  }
  for ( i = 0; i < 8; ++i )
  {
    fontColors1_1B3E88[i] = *(_BYTE *)(i + a2);
    byte_1B3E7C[i] = *(_BYTE *)(i + a2);
    byte_1B61D8[i] = *(_BYTE *)(i + a2);
  }
  HIWORD(fontIndex_1B61E4) = a1;
  word_1B3EA0 = word_1B43A8[a1];
  HIWORD(fontHeight_1B3E82) = word_1B43A8[a1];
  fontEffect_1B3E86 = 0;
  word_1B3EA4 = word_1B43C8[a1];
  fontCharSpacing_1B3EA6 = word_1B43B8[a1];
  fontLineSpacing_1B3EA2 = word_1B3EA4 + HIWORD(fontHeight_1B3E82);
  memcpy(byte_1B3EA8, &byte_1B43D8[256 * a1], 256);
  // PORT (vlna 26 pokr. 56): TADY BYLY ROZSYPANE GLYFY TITULKU.
  // `dword_1B3FA8` NENI pole, ale PREKRYVOVE MAKRO
  // (`(int *)(fontBlock_1B3E7C + 2908)`, viz orion_common.h), takze
  // `sizeof(dword_1B3FA8)` je `sizeof(int *)` = 8 na x64 - misto 1024.
  // Zkopirovaly se tedy jen DVA offsety glyfu a zbytek tabulky zustal z
  // drive vybraneho fontu. Sirky (memcpy vyse, 256 B natvrdo) pritom sedely,
  // proto vychazely spravne POZICE a rozestupy, ale spatne TVARY znaku.
  // asm (SetFontStyle_120BB5): `mov ebx, 400h` = 1024 B (256 polozek po 4 B).
  // Zmereno proti originalu (DUMPREGS na 0x00347243 = offset glyfu):
  // 'G' original 12418 vs port 4568, 'a' 14049 vs 6460 - nerovnomerne, tedy
  // ne posun baze, ale uplne jina tabulka.
  return memcpy(dword_1B3FA8, &dword_1B49D8[256 * a1], 1024);
}
// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;
// 1B3EA4: using guessed type int16_t word_1B3EA4;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B3FA8: using guessed type int dword_1B3FA8[256];
// 1B43A8: using guessed type int16_t word_1B43A8[8];
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B43C8: using guessed type int16_t word_1B43C8[8];
// 1B49D8: using guessed type int dword_1B49D8[406];
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (00120CCB) --------------------------------------------------------
int SetFontStyleShadow_120CCB( int a1, int a2)
{
  int result; // eax

  result = SetFontStyle_120BB5(a1, a2);
  fontEffect_1B3E86 = 1;
  return result;
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (00120D05) --------------------------------------------------------
int sub_120D05( int a1, int a2)
{
  int result; // eax

  result = SetFontStyle_120BB5(a1, a2);
  fontEffect_1B3E86 = 2;
  return result;
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (00120D79) --------------------------------------------------------
int SetFontStyleOutline_120D79( int a1, int a2)
{
  int result; // eax

  result = SetFontStyle_120BB5(a1, a2);
  fontEffect_1B3E86 = 4;
  return result;
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (00120DB3) --------------------------------------------------------
int sub_120DB3( int a1, int a2)
{
  int result; // eax

  result = SetFontStyle_120BB5(a1, a2);
  fontEffect_1B3E86 = 5;
  return result;
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (00120DED) --------------------------------------------------------
int SetFontEffectColors_120DED( int a1, int a2)
{
  int result; // eax

  word_18450C = a1;
  result = a2;
  word_18450E = a2;
  return result;
}
// 18450C: using guessed type int16_t word_18450C;
// 18450E: using guessed type int16_t word_18450E;


//----- (00120E24) --------------------------------------------------------
int SetFontLineSpacing_120E24(int a1)
{
  int result; // eax
  int v2; // [esp+0h] [ebp-4h]

  v2 = a1;
  fontLineSpacing_1B3EA2 = a1;
  LOWORD(a1) = word_1B3EA0;
  result = v2 + a1;
  HIWORD(fontHeight_1B3E82) = result;
  return result;
}
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;


//----- (00120E60) --------------------------------------------------------
char sub_120E60( int result)
{
  byte_1B3EC8 = result;
  return result;
}
// 1B3EC8: using guessed type char byte_1B3EC8;


//----- (00120E8C) --------------------------------------------------------
int16_t SetFontCharSpacing_120E8C( int result)
{
  fontCharSpacing_1B3EA6 = result;
  return result;
}
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;


//----- (00120EB9) --------------------------------------------------------
int SetFontColors2_120EB9(int result)
{
  int v1; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  v1 = result;
  for ( i = 0; i < 8; ++i )
  {
    fontColors2_1B3E90[i] = *(_BYTE *)(i + v1);
    result = i;
  }
  return result;
}


//----- (00120F07) --------------------------------------------------------
int SetFontColors3_120F07(int result)
{
  int v1; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  v1 = result;
  for ( i = 0; i < 8; ++i )
  {
    fontColors3_1B3E98[i] = *(_BYTE *)(i + v1);
    result = i;
  }
  return result;
}


//----- (00120F55) --------------------------------------------------------
char sub_120F55( int result)
{
  fontColors1_1B3E88[0] = result;
  fontColors2_1B3E90[0] = result;
  fontColors3_1B3E98[0] = result;
  byte_1B3E7C[0] = result;
  return result;
}


//----- (0012102B) --------------------------------------------------------
int PrintNumber_12102B(int a1, int a2, int a3, int a4)
{
  _BYTE v5[12]; // [esp+0h] [ebp-1Ch] BYREF
  int v6; // [esp+Ch] [ebp-10h]
  int v7; // [esp+14h] [ebp-8h]
  int v8; // [esp+18h] [ebp-4h]

  v8 = a1;
  v7 = a2;
  v6 = a3;
  itoa(a3, v5, 10, a4);
  return Print_1212B3(v8, v7, (int)v5);
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (001210B7) --------------------------------------------------------
/* wave 165: x/y are 16-bit - the asm reloads the saved arguments as
   words (0x1210E6 `movsx edx, word ptr [ebp+var_8]`, 0x1210F0 `cwde`). */
int PrintRight_1210B7( int a1, int a2, int a3)
{
  int16_t v3; // ax

  v3 = GetStringWidth_12066F(a3);
  return Print_1212B3((int16_t)(a1 - (v3 - 1)), (int16_t)a2, a3);
}
// 1210B7: could not find valid save-restore pair for ebx


//----- (001210FD) --------------------------------------------------------
/* wave 165: x/y are 16-bit - the asm reloads the saved arguments as
   words (0x12112B and 0x12113C `movsx ..., word ptr [ebp+var_N]`). */
int PrintCentered_1210FD( int a1, int a2, int a3)
{
  int16_t v3; // ax

  v3 = GetStringWidth_12066F(a3);
  return Print_1212B3((int16_t)((int16_t)a1 - v3 / 2), (int16_t)a2, a3);
}
// 1210FD: could not find valid save-restore pair for ebx


//----- (00121153) --------------------------------------------------------
int PrintNumberRight_121153(int a1, int a2, int a3, int a4)
{
  _BYTE v5[12]; // [esp+0h] [ebp-1Ch] BYREF
  int v6; // [esp+Ch] [ebp-10h]
  int v7; // [esp+14h] [ebp-8h]
  int v8; // [esp+18h] [ebp-4h]

  v8 = a1;
  v7 = a2;
  v6 = a3;
  itoa(a3, v5, 10, a4);
  return PrintRight_1210B7(v8, v7, (int)v5);
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (00121199) --------------------------------------------------------
int PrintNumberCentered_121199(int a1, int a2, int a3, int a4)
{
  _BYTE v5[12]; // [esp+0h] [ebp-1Ch] BYREF
  int v6; // [esp+Ch] [ebp-10h]
  int v7; // [esp+14h] [ebp-8h]
  int v8; // [esp+18h] [ebp-4h]

  v8 = a1;
  v7 = a2;
  v6 = a3;
  itoa(a3, v5, 10, a4);
  return PrintCentered_1210FD(v8, v7, (int)v5);
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (0012126B) --------------------------------------------------------
int sub_12126B( int a1, int a2, int a3, int a4)
{
  int16_t v5; // [esp+4h] [ebp-Ch]

  v5 = a4;
  if ( a4 < 0 )
    v5 = 0;
  /* wave 165: 0x1212A0 / 0x1212A4 `movsx ..., word ptr [ebp+var_N]` */
  return PrintDisplay_1212EB((int16_t)a1, (int16_t)a2, a3, v5);
}
// 12126B: could not find valid save-restore pair for ebx


//----- (001212B3) --------------------------------------------------------
int Print_1212B3( int a1, int a2, int a3)
{
  /* wave 165: 0x1212D7 / 0x1212DB `movsx ..., word ptr [ebp+var_N]` */
  return PrintDisplay_1212EB((int16_t)a1, (int16_t)a2, a3, 0);
}


//----- (001212EB) --------------------------------------------------------


int PrintDisplay_1212EB( int a1, int a2, int a3, int a4)
{
  int result; // eax
  int i; // [esp+0h] [ebp-30h]
  int j; // [esp+0h] [ebp-30h]
  int v7; // [esp+4h] [ebp-2Ch]
  int v8; // [esp+Ch] [ebp-24h]
  int v9; // [esp+10h] [ebp-20h]
  int v10; // [esp+18h] [ebp-18h]
  int v11; // [esp+1Ch] [ebp-14h]
  int v12; // [esp+20h] [ebp-10h]

  v9 = *(int *)((char *)&fontHeight_1B3E82 + 2) >> 16;
  v7 = 0;
  if ( *(int *)((char *)&fontHeight_1B3E82 + 2) >> 16 )
  {
    for ( i = 1; i < 8; ++i )
      byte_1B3E7C[i] = word_18450C;
    byte_1B3E7C[0] = word_18450E;
    LOWORD(dword_184510) = 1;
    if ( v9 == 3 || v9 == 5 )
      v7 = 2;
    else
      v7 = 1;
    if ( v9 != 2 )
    {
      if ( clippingEnabled_1845D8 == 1 )
      {
        sub_122309(a1 + 1, a2 + 1, a3, 0, a4);
        sub_122309(a1, a2 + 1, a3, 0, a4);
        sub_122309(a1 + 1, a2, a3, 0, a4);
      }
      else
      {
        sub_121814(a1 + 1, a2 + 1, a3, 0, a4);
        sub_121814(a1, a2 + 1, a3, 0, a4);
        sub_121814(a1 + 1, a2, a3, 0, a4);
      }
    }
    if ( v9 != 1 && v9 != 3 )
    {
      if ( clippingEnabled_1845D8 == 1 )
      {
        sub_122309(a1 - 1, a2, a3, 0, a4);
        sub_122309(a1 - 1, a2 - 1, a3, 0, a4);
        sub_122309(a1, a2 - 1, a3, 0, a4);
      }
      else
      {
        sub_121814(a1 - 1, a2, a3, 0, a4);
        sub_121814(a1 - 1, a2 - 1, a3, 0, a4);
        sub_121814(a1, a2 - 1, a3, 0, a4);
      }
    }
    if ( v9 == 3 || v9 == 5 )
    {
      if ( clippingEnabled_1845D8 == 1 )
      {
        sub_122309(a1 + 2, a2 + 2, a3, 0, a4);
        sub_122309(a1 + 1, a2 + 2, a3, 0, a4);
        sub_122309(a1 + 2, a2 + 1, a3, 0, a4);
      }
      else
      {
        sub_121814(a1 + 2, a2 + 2, a3, 0, a4);
        sub_121814(a1 + 1, a2 + 2, a3, 0, a4);
        sub_121814(a1 + 2, a2 + 1, a3, 0, a4);
      }
    }
    if ( v9 > 3 )
    {
      if ( clippingEnabled_1845D8 == 1 )
      {
        sub_122309(a1 + 1, a2 - 1, a3, 0, a4);
        sub_122309(a1 - 1, a2 + 1, a3, 0, a4);
      }
      else
      {
        sub_121814(a1 + 1, a2 - 1, a3, 0, a4);
        sub_121814(a1 - 1, a2 + 1, a3, 0, a4);
      }
    }
    if ( v9 == 5 )
    {
      if ( clippingEnabled_1845D8 == 1 )
      {
        sub_122309(a1 + 2, a2, a3, 0, a4);
        sub_122309(a1, a2 + 2, a3, 0, a4);
      }
      else
      {
        sub_121814(a1 + 2, a2, a3, 0, a4);
        sub_121814(a1, a2 + 2, a3, 0, a4);
      }
    }
    for ( j = 0; j < 8; ++j )
      byte_1B3E7C[j] = fontColors1_1B3E88[j];
  }
  LOWORD(dword_184510) = 0;
  if ( clippingEnabled_1845D8 == 1 )
    sub_122309(a1, a2, a3, 1, a4);
  else
    sub_121814(a1, a2, a3, 1, a4);
  v12 = a1 - v7;
  v10 = a2 - v7;
  if ( a4 )
    v8 = a4 + a1 + v7;
  else
    v8 = (int16_t)GetStringWidth_12066F(a3) + a1 + v7;
  v11 = (fontHeight_1B3E82 >> 16) + a2 + v7;
  if ( v12 < 0 )
    v12 = 0;
  if ( v10 < 0 )
    v10 = 0;
  if ( v8 >= HIDWORD(qword_184530) )
    v8 = HIDWORD(qword_184530) - 1;
  result = (fontHeight_1B3E82 >> 16) + a2 + v7;
  // PORT (vlna 78): tady byl `*(int *)((char *)&dword_184536 + 2)`, tedy
  // stejna chyba sirky/rozdrobeneho bloku jako uz opravena v SetWindow_128AB6
  // (vlna 26). asm: `cmp eax, dword ptr unk_17C538` = adresa 0x184538, coz je
  // VYSKA OBRAZOVKY (`screenHeight_184538`). V portu je `dword_184536`
  // samostatny symbol z link_stubs.c, ktery je trvale 0, takze se cetla nula,
  // podminka platila vzdy a `v11` (dolni hrana obdelniku) vyslo -1.
  // Dusledek: zaverecne `sub_138CEE(v12, v10, v8, v11)` - prenos prave
  // vykresleneho radku textu mezi strankami - dostalo prazdny obdelnik a
  // NEUDELALO NIC. Prave tenhle prenos v originale MAZE predchozi text.
  // Zmereno v dosboxu (DUMPREGS na sub_138CEE, ret=0x34580E = konec
  // PrintDisplay_1212EB): original vola pro popis rasy pod portretem obdelniky
  // (49,390,319,404) a (49,403,120,417), port mel (49,390,319,-1) a
  // (49,403,120,-1). Tim se vysvetluji obe hlaseni z vlny 76: vrstveni
  // zeleneho popisu pri najizdeni po rasach i to, ze se text vlastnosti
  // v custom race prebarvi az kdyz pres nej prejede kurzor (kurzor kresli
  // TogglePages_124ECB pres vlastni sub_138CEE, ktery obdelnik ma spravny).
  if ( v11 >= screenHeight_184538 )
  {
    result = screenHeight_184538 - 1;
    v11 = screenHeight_184538 - 1;
  }
  if ( dword_1BBA28 >= 2 )
    return sub_138CEE(v12, v10, v8, v11);
  return result;
}
// 1212EB: could not find valid save-restore pair for ebx
// 18450C: using guessed type int16_t word_18450C;
// 18450E: using guessed type int16_t word_18450E;
// 184510: using guessed type int dword_184510;
// 184532: using guessed type int dword_184532;
// 184536: using guessed type int dword_184536;
// 1845D4: using guessed type char *;
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00121814) --------------------------------------------------------
unsigned int sub_121814( int a1, int a2, int a3, int a4, int a5)
{
  unsigned int v5; // eax
  unsigned int v7; // [esp+4h] [ebp-38h]
  int v8; // [esp+Ch] [ebp-30h]
  int v9; // [esp+10h] [ebp-2Ch]
  int v10; // [esp+14h] [ebp-28h]
  int v11; // [esp+1Ch] [ebp-20h]
  int v12; // [esp+20h] [ebp-1Ch]
  int v13; // [esp+24h] [ebp-18h]

  v10 = 0;
  LOWORD(dword_1B61E8) = a1;
  HIWORD(dword_1B61E0) = a2;
  if ( (_WORD)a5 )
  {
    v8 = 0;
    v9 = 0;
    v12 = 0;
    v13 = 0;
    while ( *(_BYTE *)(v12 + a3)
         && *(_BYTE *)(v12 + a3) != 13
         && *(_BYTE *)(v12 + a3) != 20
         && *(_BYTE *)(v12 + a3) != 25
         && *(_BYTE *)(v12 + a3) != 21
         && *(_BYTE *)(v12 + a3) != 29 )
    {
      if ( *(_BYTE *)(v12 + a3) == 32 )
        ++v13;
      ++v12;
    }
    if ( !v13 )
      a5 = 0;
    a5 -= GetStringWidth_12066F(a3);
    if ( (int16_t)a5 > 0 )
    {
      v9 = (int16_t)a5 % v13;
      v11 = (int16_t)a5 / v13;
    }
    else
    {
      LOWORD(a5) = 0;
    }
  }
  while ( 1 )
  {
    v5 = *(uint8_t *)(v10 + a3);
    v7 = v5;
    if ( !*(_BYTE *)(v10 + a3) )
      break;
    if ( v5 >= 8 )
    {
      if ( v5 <= 8 )
        goto LABEL_66;
      if ( v5 < 0x15 )
      {
        if ( v5 >= 0xD && (v5 <= 0xD || v5 == 20) )
        {
          HIWORD(dword_1B61E0) += fontLineSpacing_1B3EA2;
          LOWORD(dword_1B61E8) = a1;
          goto LABEL_66;
        }
      }
      else
      {
        if ( v5 <= 0x15 )
        {
          LOWORD(v5) = dword_1B61E8;
          return v5;
        }
        if ( v5 >= 0x19 && (v5 <= 0x19 || v5 == 29) )
        {
          LOWORD(dword_1B61E8) = *(uint8_t *)(v10 + a3 + 1) + a1;
          ++v10;
          goto LABEL_66;
        }
      }
LABEL_57:
      if ( (_WORD)dword_184510 )
        LOWORD(dword_1B61E8) = sub_121E85((int16_t)dword_1B61E8, SHIWORD(dword_1B61E0), v5);
      else
        LOWORD(dword_1B61E8) = DrawChar_121DEB((int16_t)dword_1B61E8, SHIWORD(dword_1B61E0), v5);
      if ( (_WORD)a5 && v7 == 32 )
      {
        LOWORD(dword_1B61E8) = v11 + dword_1B61E8;
        if ( v8 < v9 )
          LOWORD(dword_1B61E8) = dword_1B61E8 + 1;
        ++v8;
      }
      goto LABEL_66;
    }
    if ( v5 < 2 )
    {
      if ( v5 != 1 )
        goto LABEL_57;
      if ( a4 )
        UseFontColors1_121B40();
    }
    else if ( v5 <= 2 )
    {
      if ( a4 )
        UseFontColors2_121B8C();
    }
    else if ( v5 <= 3 )
    {
      if ( a4 )
        UseFontColors3_121BD8();
    }
    else
    {
      if ( v5 != 4 )
        goto LABEL_57;
      if ( a4 )
        UseFontColors2_121B8C();
    }
LABEL_66:
    ++v10;
  }
  LOWORD(v5) = dword_1B61E8;
  return v5;
}
// 121AE3: v11 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 121AF0: v8 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 121AF0: v9 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 184510: using guessed type int dword_184510;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;
// 1B61E0: using guessed type int dword_1B61E0;
// 1B61E4: using guessed type int fontIndex_1B61E4;
// 1B61E8: using guessed type int dword_1B61E8;


//----- (00121B40) --------------------------------------------------------
int UseFontColors1_121B40()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 0; i < 8; ++i )
  {
    byte_1B3E7C[i] = fontColors1_1B3E88[i];
    result = i;
  }
  return result;
}


//----- (00121B8C) --------------------------------------------------------
int UseFontColors2_121B8C()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 0; i < 8; ++i )
  {
    byte_1B3E7C[i] = fontColors2_1B3E90[i];
    result = i;
  }
  return result;
}


//----- (00121BD8) --------------------------------------------------------
int UseFontColors3_121BD8()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 0; i < 8; ++i )
  {
    byte_1B3E7C[i] = fontColors3_1B3E98[i];
    result = i;
  }
  return result;
}


//----- (00121C24) --------------------------------------------------------
int16_t sub_121C24(int a1, int a2, int a3, int a4)
{
  _BYTE v5[16]; // [esp+0h] [ebp-30h] BYREF
  int v6; // [esp+10h] [ebp-20h]
  int v7; // [esp+14h] [ebp-1Ch]
  int v8; // [esp+18h] [ebp-18h]
  int v9; // [esp+1Ch] [ebp-14h]
  int i; // [esp+20h] [ebp-10h]
  int v11; // [esp+24h] [ebp-Ch]
  int v12; // [esp+28h] [ebp-8h]
  int v13; // [esp+2Ch] [ebp-4h]

  v9 = a1;
  v6 = a2;
  v7 = a3;
  v8 = a4;
  for ( i = 0; *(_BYTE *)(i + v8); ++i )
    ;
  v13 = fontIndex_1B61E4 >> 16;
  v12 = (int16_t)fontIndex_1B61E4;
  sub_120705(dword_1B61E8 >> 16, 15);
  DebugPrintAt_121F7B(v9, v6, v8);
  v11 = ((int16_t)GetStringWidth_12066F(v8) + 2) / 10;
  itoa(v7, v5, 10, a4);
  DebugPrintAt_121F7B(v11 + v9 + 1, v6, (int)v5);
  return sub_120705(v13, v12);
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 1B61E0: using guessed type int dword_1B61E0;
// 1B61E4: using guessed type int fontIndex_1B61E4;
// 1B61E8: using guessed type int dword_1B61E8;


//----- (00121CE5) --------------------------------------------------------
int16_t DebugPrint_121CE5( int a1, int a2, int a3)
{
  return DebugPrintAt_121F7B(a1, a2, a3);
}


//----- (00121D19) --------------------------------------------------------
int16_t sub_121D19(int a1, int a2, int a3, int a4)
{
  _BYTE v5[16]; // [esp+0h] [ebp-1Ch] BYREF
  int v6; // [esp+10h] [ebp-Ch]
  int v7; // [esp+14h] [ebp-8h]
  int v8; // [esp+18h] [ebp-4h]

  v6 = a1;
  v8 = a2;
  v7 = a3;
  itoa(a3, v5, 10, a4);
  return DebugPrintAt_121F7B(v6, v8, (int)v5);
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (00121DEB) --------------------------------------------------------

int DrawChar_121DEB(int a1, int a2, unsigned int a3)
{
  int64_t v3; // rax
  int64_t v5; // [esp+0h] [ebp-38h] - dest ptr (low dword) : src glyph ptr (high dword)
  int v6; // [esp+8h] [ebp-30h]
  int v7; // [esp+Ch] [ebp-2Ch]

  // PORT: Hex-Rays dropped the HIDWORD(v5)/v6/v7 setup entirely (it failed to see
  // that sub_1449CC's int64_t a1 is really an EDX:EAX register pair - dest ptr in
  // EAX, source (compressed glyph) ptr in EDX). Reconstructed from
  // Debug/diss/Orion2.exe.asm (DrawChar_121DEB @ 0x121DEB): EAX = drawPage_1BB904
  // (backbuffer base) + dest offset; EDX = dword_1B3E74 (font glyph-data base) +
  // dword_1B3FA8[a3] (per-glyph offset table); ECX = word_1B3EA0; EBX =
  // &byte_1B3E7C. Without this the source pointer was uninitialized garbage,
  // crashing sub_1449CC's byte-stream read on the very first character drawn.
  LODWORD(v5) = drawPage_1BB904 + (int16_t)a1 + a2 * HIDWORD(qword_184530);
  HIDWORD(v5) = dword_1B3E74 + dword_1B3FA8[a3];
  // a2 = EBX = &byte_1B3E7C (color/pattern lookup table, used as [run+a2-1]);
  // a3 = ECX = word_1B3EA0 (glyph row count - drives the x86 `loop` instruction,
  // which Hex-Rays turned into the explicit `--a3; while(a3)` counter). Verified
  // against Debug/diss/Orion2.exe.asm (sub_1449CC @ 0x1449CC): `ebx` feeds the
  // `mov al,[eax+ebx-1]` lookup while `ecx` is consumed only by `loop`.
  v6 = (int)byte_1B3E7C;
  v7 = word_1B3EA0;
  v3 = sub_1449CC(v5, v6, v7);
  WORD2(v3) = fontCharSpacing_1B3EA6;
  return a1 + (uint8_t)byte_1B3EA8[a3] + HIDWORD(v3);
}
// 184532: using guessed type int dword_184532;
// 1B3E74: using guessed type int dword_1B3E74;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1BB904: using guessed type int drawPage_1BB904;


//----- (00121E85) --------------------------------------------------------
int sub_121E85(int a1, int a2, unsigned int a3)
{
  int64_t v3; // rax
  int64_t v5; // [esp+0h] [ebp-38h] - dest ptr (low dword) : src glyph ptr (high dword)
  int v6; // [esp+8h] [ebp-30h]
  int v7; // [esp+Ch] [ebp-2Ch]

  // PORT: same missing-HIDWORD(v5) bug as DrawChar_121DEB (see comment there);
  // verified identical in Debug/diss/Orion2.exe.asm (sub_121E85 @ 0x121E85).
  LODWORD(v5) = drawPage_1BB904 + (int16_t)a1 + a2 * HIDWORD(qword_184530);
  HIDWORD(v5) = dword_1B3E74 + dword_1B3FA8[a3];
  // a2 = &byte_1B3E7C (color table), a3 = word_1B3EA0 (row count) - see DrawChar_121DEB.
  v6 = (int)byte_1B3E7C;
  v7 = word_1B3EA0;
  v3 = sub_144A06(v5, v6, v7);
  WORD2(v3) = fontCharSpacing_1B3EA6;
  return a1 + (uint8_t)byte_1B3EA8[a3] + HIDWORD(v3);
}
// 184532: using guessed type int dword_184532;
// 1B3E74: using guessed type int dword_1B3E74;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1BB904: using guessed type int drawPage_1BB904;


//----- (00121F7B) --------------------------------------------------------
int16_t DebugPrintAt_121F7B( int a1, int a2, int a3)
{
  int16_t result; // ax
  int v4; // ecx
  int16_t v5; // ax
  int v6; // ecx
  int16_t v7; // ax
  int v8; // [esp-4h] [ebp-34h]
  int16_t v10; // [esp+0h] [ebp-30h]
  int v11; // [esp+4h] [ebp-2Ch]
  int v12; // [esp+Ch] [ebp-24h]
  int v13; // [esp+10h] [ebp-20h]
  int v14; // [esp+18h] [ebp-18h]
  int v15; // [esp+1Ch] [ebp-14h]
  int v16; // [esp+20h] [ebp-10h]
  int v17; // [esp+24h] [ebp-Ch]
  int v18; // [esp+2Ch] [ebp-4h]

  result = IsMemPoolReady_110B5C();
  if ( !result )
  {
    byte_1B922A = 1;
    v18 = dword_1BBA28;
    dword_1BBA28 = 0;
    v10 = (qword_184530 >> 32) / 80 * a1;
    v11 = screenHeight_184538 / 25 * a2;
    v14 = dword_1BBA4A >> 16;
    v15 = dword_1BBA4E >> 16;
    v16 = (int16_t)dword_1BBA4E;
    v17 = (int16_t)dword_1BBA52;
    SetWindow_128AB6(0, 0, 1000, 1000);
    v13 = fontIndex_1B61E4 >> 16;
    v12 = (int16_t)fontIndex_1B61E4;
    sub_120705(dword_1B61E8 >> 16, 0);
    SetPageOff_124D41();
    v8 = dword_184510 >> 16;
    v4 = (int16_t)(HIWORD(fontHeight_1B3E82) + v11);
    v5 = GetStringWidth_12066F(a3);
    Fill_128C32(v10, (int16_t)v11, (int16_t)(v10 + v5), v4, v8);
    sub_120705(dword_1B61E8 >> 16, 0);
    FindBrightestColor_122119();
    Print_1212B3(v10, v11, a3);
    v6 = (int16_t)(HIWORD(fontHeight_1B3E82) + v11);
    v7 = GetStringWidth_12066F(a3);
    sub_124E80(v10, (int16_t)v11, (int16_t)(v10 + v7), v6);
    SetWindow_128AB6(v14, v15, v16, (int16_t)v17);
    sub_120705(v13, v12);
    result = v18;
    dword_1BBA28 = v18;
    byte_1B922A = 0;
  }
  return result;
}
// 184510: using guessed type int dword_184510;
// 184530: using guessed type int64_t;
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B61E0: using guessed type int dword_1B61E0;
// 1B61E4: using guessed type int fontIndex_1B61E4;
// 1B61E8: using guessed type int dword_1B61E8;
// 1B922A: using guessed type char byte_1B922A;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;


//----- (00122119) --------------------------------------------------------
int FindBrightestColor_122119()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-10h]
  int i; // [esp+8h] [ebp-8h]
  int j; // [esp+8h] [ebp-8h]
  char v4; // [esp+Ch] [ebp-4h]

  v1 = 0;
  v4 = 0;
  for ( i = 0; i < 256; ++i )
  {
    if ( (uint8_t)byte_1BB35B[4 * i] + (uint8_t)byte_1BB35A[4 * i] + (uint8_t)byte_1BB359[4 * i] > v1 )
    {
      v4 = i;
      v1 = (uint8_t)byte_1BB35B[4 * i]
         + (uint8_t)byte_1BB35A[4 * i]
         + (uint8_t)byte_1BB359[4 * i];
    }
    result = i;
  }
  for ( j = 0; j < 8; ++j )
  {
    byte_1B3E7C[j] = v4;
    result = j;
  }
  return result;
}


//----- (00122201) --------------------------------------------------------
int16_t GetFontIndex_122201()
{
  return HIWORD(fontIndex_1B61E4);
}
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (0012222E) --------------------------------------------------------
char *GetFontColors_12222E()
{
  return byte_1B61D8;
}


//----- (00122259) --------------------------------------------------------
int16_t GetFontHeight_122259()
{
  return HIWORD(fontHeight_1B3E82);
}
// 1B3E82: using guessed type int fontHeight_1B3E82;


//----- (00122286) --------------------------------------------------------
int16_t sub_122286()
{
  return word_1B3EA4;
}
// 1B3EA4: using guessed type int16_t word_1B3EA4;


//----- (001222B3) --------------------------------------------------------
char *sub_1222B3()
{
  return fontColors2_1B3E90;
}


//----- (001222DE) --------------------------------------------------------
char *sub_1222DE()
{
  return fontColors3_1B3E98;
}


//----- (00122309) --------------------------------------------------------
int sub_122309( int a1, int a2, int a3, int a4, int a5)
{
  unsigned int v5; // eax
  unsigned int v7; // [esp+4h] [ebp-3Ch]
  int v8; // [esp+Ch] [ebp-34h]
  int v9; // [esp+10h] [ebp-30h]
  int v10; // [esp+14h] [ebp-2Ch]
  int v11; // [esp+20h] [ebp-20h]
  int v12; // [esp+24h] [ebp-1Ch]
  int v13; // [esp+28h] [ebp-18h]

  if ( (int16_t)dword_1BBA52 >= a2 && a2 + (fontHeight_1B3E82 >> 16) >= dword_1BBA4E >> 16 )
  {
    v10 = 0;
    LOWORD(dword_1B61E8) = a1;
    HIWORD(dword_1B61E0) = a2;
    if ( (_WORD)a5 )
    {
      v8 = 0;
      v9 = 0;
      v12 = 0;
      v13 = 0;
      while ( *(_BYTE *)(v12 + a3)
           && *(_BYTE *)(v12 + a3) != 13
           && *(_BYTE *)(v12 + a3) != 20
           && *(_BYTE *)(v12 + a3) != 25
           && *(_BYTE *)(v12 + a3) != 21
           && *(_BYTE *)(v12 + a3) != 29 )
      {
        if ( *(_BYTE *)(v12 + a3) == 32 )
          ++v13;
        ++v12;
      }
      if ( !v13 )
        a5 = 0;
      a5 -= GetStringWidth_12066F(a3);
      if ( (int16_t)a5 > 0 )
      {
        v9 = (int16_t)a5 % v13;
        v11 = (int16_t)a5 / v13;
      }
      else
      {
        LOWORD(a5) = 0;
      }
    }
    while ( 1 )
    {
      v5 = *(uint8_t *)(v10 + a3);
      v7 = v5;
      if ( !*(_BYTE *)(v10 + a3) )
      {
        LOWORD(v5) = dword_1B61E8;
        return v5;
      }
      if ( v5 >= 8 )
        break;
      if ( v5 < 2 )
      {
        if ( v5 != 1 )
          goto LABEL_60;
        if ( a4 )
          UseFontColors1_121B40();
      }
      else if ( v5 <= 2 )
      {
        if ( a4 )
          UseFontColors2_121B8C();
      }
      else if ( v5 <= 3 )
      {
        if ( a4 )
          UseFontColors3_121BD8();
      }
      else
      {
        if ( v5 != 4 )
          goto LABEL_60;
        if ( a4 )
          UseFontColors2_121B8C();
      }
LABEL_66:
      ++v10;
    }
    if ( v5 <= 8 )
      goto LABEL_66;
    if ( v5 < 0x15 )
    {
      if ( v5 >= 0xD && (v5 <= 0xD || v5 == 20) )
      {
        HIWORD(dword_1B61E0) += fontLineSpacing_1B3EA2;
        LOWORD(dword_1B61E8) = a1;
        goto LABEL_66;
      }
    }
    else
    {
      if ( v5 <= 0x15 )
      {
        LOWORD(v5) = dword_1B61E8;
        return v5;
      }
      if ( v5 >= 0x19 && (v5 <= 0x19 || v5 == 29) )
      {
        LOWORD(dword_1B61E8) = *(uint8_t *)(v10 + a3 + 1) + a1;
        ++v10;
        goto LABEL_66;
      }
    }
LABEL_60:
    LOWORD(dword_1B61E8) = sub_12260F((int16_t)dword_1B61E8, SHIWORD(dword_1B61E0), v5);
    if ( (_WORD)a5 && v7 == 32 )
    {
      LOWORD(dword_1B61E8) = v11 + dword_1B61E8;
      if ( v8 < v9 )
        LOWORD(dword_1B61E8) = dword_1B61E8 + 1;
      ++v8;
    }
    goto LABEL_66;
  }
  return 1;
}
// 1225DA: v11 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1225E7: v8 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1225E7: v9 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;
// 1B61E0: using guessed type int dword_1B61E0;
// 1B61E4: using guessed type int fontIndex_1B61E4;
// 1B61E8: using guessed type int dword_1B61E8;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0012260F) --------------------------------------------------------
int sub_12260F(int a1, int a2, unsigned int a3)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v7; // [esp+0h] [ebp-34h]
  int16_t v8; // [esp+4h] [ebp-30h]
  int16_t v9; // [esp+8h] [ebp-2Ch]
  int v10 = 0; // [esp+Ch] [ebp-28h]
  int v11; // [esp+14h] [ebp-20h]
  int v12; // [esp+18h] [ebp-1Ch]
  int16_t v14; // [esp+24h] [ebp-10h]
  int v15; // [esp+28h] [ebp-Ch]

  v7 = a1;
  v8 = a2;
  if ( a3 <= 0x80u )
  {
    v3 = (uint8_t)byte_1B3EA8[a3];
    v11 = v3;
    LOWORD(v3) = fontCharSpacing_1B3EA6;
    v12 = v3;
    if ( (int16_t)v7 >= SHIWORD(dword_1BBA4A)
      && (int16_t)v11 + (int16_t)v7 <= (int16_t)dword_1BBA4E
      && a2 >= SHIWORD(dword_1BBA4E)
      && SHIWORD(fontHeight_1B3E82) + a2 <= (int16_t)dword_1BBA52 )
    {
      DrawChar_121DEB((int16_t)v7, a2, a3);
    }
    else
    {
      v15 = v11 + v7 + v3;
      HIWORD(v3) = HIWORD(v7);
      if ( (int16_t)v7 >= SHIWORD(dword_1BBA4A) )
      {
        LOWORD(v10) = 0;
      }
      else
      {
        LOWORD(v3) = HIWORD(dword_1BBA4A);
        v10 = v3 - v7;
        v4 = v3 - v7;
        if ( (int16_t)v4 >= (int16_t)v11 )
          return v11 + v7 + v12;
        LOWORD(v4) = HIWORD(dword_1BBA4A);
        v7 = v4;
        v11 -= v10;
      }
      v5 = (int16_t)dword_1BBA4E;
      if ( (int16_t)v11 + (int16_t)v7 > (int16_t)dword_1BBA4E )
      {
        LOWORD(v5) = dword_1BBA4E;
        v11 = v5 + 1 - v7;
        if ( (int16_t)v11 < 1 )
          return v15;
      }
      if ( a2 >= SHIWORD(dword_1BBA4E) )
      {
        v9 = 0;
      }
      else
      {
        v9 = HIWORD(dword_1BBA4E) - a2;
        v8 = HIWORD(dword_1BBA4E);
      }
      if ( SHIWORD(fontHeight_1B3E82) + v8 <= (int16_t)dword_1BBA52 )
        v14 = HIWORD(fontHeight_1B3E82);
      else
        v14 = dword_1BBA52 + 1 - v8;
      sub_1227EC((int16_t)v7, v8, a3, v10, v11, v9, v14);
    }
    return v11 + v7 + v12;
  }
  return a1;
}
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (001227EC) --------------------------------------------------------
int sub_1227EC(int a1, int a2, unsigned int a3, int a4, int a5, int a6, int a7)
{
  int v7; // eax
  int v9; // [esp+0h] [ebp-40h]
  int i; // [esp+4h] [ebp-3Ch]
  int j; // [esp+4h] [ebp-3Ch]
  int v12; // [esp+14h] [ebp-2Ch]
  int v14; // [esp+28h] [ebp-18h]
  uint8_t k; // [esp+38h] [ebp-8h]
  int16_t v16; // [esp+58h] [ebp+18h]

  /* 12280D-1228C3: x, y, the skipped columns (ecx, var_1C) and the width (arg_0) are read as words;
     sub_12260F passes the skip with 0xFFFF in the high word when x < 0 */
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  a4 = (int16_t)a4;
  a5 = (int16_t)a5;
  v9 = HIDWORD(qword_184530) * a2 + (int16_t)a1 - a4;
  v7 = 4 * a3;
  LOWORD(v7) = *(_WORD *)((char *)dword_1B3FA8 + v7);
  v14 = v7;
  // PORT (vlna 26 pokr. 33): pocty radku `a6`/`a7` cte original jako
  // 16BITOVE (asm: `movsx eax, word ptr [ebp+arg_4]` a stejne u arg_8), ale
  // IDA je otypovala jako `int` a porovnavala celych 32 bitu. Zmereno, ze do
  // portu prisel `a6` = 0x1E0000 = 1966080, zatimco strop `word_1B3EA0` je
  // 13 - smycka hledajici zarazku 128 by bezela dva miliony krat a hra
  // zamrzla (cerna obrazovka, okno prestalo odpovidat). Original tam vidi
  // spodni slovo, tedy 0.
  a6 = (int16_t)a6;
  a7 = (int16_t)a7;
  if ( a7 > word_1B3EA0 )
    a7 = word_1B3EA0;
  for ( i = 0; a6 > i; ++i )
  {
    while ( *(uint8_t *)((int16_t)v14 + dword_1B3E74) != 128 )
      ++v14;
    ++v14;
  }
  v16 = a7 - a6;
  for ( j = 0; v16 > j; ++j )
  {
    v12 = v9;
    for ( k = *(_BYTE *)((int16_t)v14 + dword_1B3E74); k != 128; k = *(_BYTE *)(dword_1B3E74 + (int16_t)v14) )
    {
      if ( k <= 0x80u )
      {
        if ( v12 >= a4 + v9 && v12 < a5 + a4 + v9 )
          *(_BYTE *)(v12 + drawPage_1BB904) = byte_1B3E7C[k - 1];
        ++v12;
      }
      else
      {
        v12 += k & 0x7F;
      }
      ++v14;
    }
    ++v14;
    v9 += HIDWORD(qword_184530);
  }
  return a1 + (uint8_t)byte_1B3EA8[a3];
}
// 184532: using guessed type int dword_184532;
// 1B3E74: using guessed type int dword_1B3E74;
// 1B3E78: using guessed type int dword_1B3E78;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B3FA8: using guessed type int dword_1B3FA8[256];
// 1BB904: using guessed type int drawPage_1BB904;


//----- (0012297B) --------------------------------------------------------
char PrintToBitmapRight_12297B( int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax

  v4 = GetStringWidth_12066F(a3);
  return PrintToBitmap_122A6E(a1 - (v4 - 1), a2, a3, a4);
}
// 12297B: could not find valid save-restore pair for ebx


//----- (001229C5) --------------------------------------------------------
char PrintToBitmapCentered_1229C5( int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax

  v4 = GetStringWidth_12066F(a3);
  return PrintToBitmap_122A6E(a1 - v4 / 2, a2, a3, a4);
}
// 1229C5: could not find valid save-restore pair for ebx


//----- (00122A1F) --------------------------------------------------------
char sub_122A1F( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // [esp+Ch] [ebp-4h]

  v6 = a4;
  if ( a4 < 0 )
    v6 = 0;
  return PrintToBitmapDisplay_122AAB(a1, a2, a3, v6, a5);
}
// 122A1F: could not find valid save-restore pair for ebx


//----- (00122A6E) --------------------------------------------------------
char PrintToBitmap_122A6E( int a1, int a2, int a3, int a4)
{
  return PrintToBitmapDisplay_122AAB(a1, a2, a3, 0, a4);
}


//----- (00122AAB) --------------------------------------------------------
char PrintToBitmapDisplay_122AAB( int a1, int a2, int a3, int a4, int a5)
{
  int i; // [esp+4h] [ebp-2Ch]
  int j; // [esp+4h] [ebp-2Ch]
  int v8; // [esp+10h] [ebp-20h]

  curFlic_1BC2A8 = a5;
  if ( (*(_BYTE *)(a5 + 11) & 3) != 1 )
    ExitWithMessage_126487(aPrintOnlyWorks, a2);
  v8 = *(int *)((char *)&fontHeight_1B3E82 + 2) >> 16;
  if ( *(int *)((char *)&fontHeight_1B3E82 + 2) >> 16 )
  {
    byte_1B3E7C[0] = word_18450E;
    for ( i = 1; i < 8; ++i )
      byte_1B3E7C[i] = word_18450C;
    LOWORD(dword_184510) = 1;
    if ( v8 != 2 )
    {
      sub_122D8A(a1 + 1, a2 + 1, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1, a2 + 1, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1 + 1, a2, a3, 0, a4, (int16_t *)a5);
    }
    if ( v8 != 1 && v8 != 3 )
    {
      sub_122D8A(a1 - 1, a2, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1 - 1, a2 - 1, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1, a2 - 1, a3, 0, a4, (int16_t *)a5);
    }
    if ( v8 == 3 || v8 == 5 )
    {
      sub_122D8A(a1 + 2, a2 + 2, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1 + 1, a2 + 2, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1 + 2, a2 + 1, a3, 0, a4, (int16_t *)a5);
    }
    if ( v8 > 3 )
    {
      sub_122D8A(a1 + 1, a2 - 1, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1 - 1, a2 + 1, a3, 0, a4, (int16_t *)a5);
    }
    if ( v8 == 5 )
    {
      sub_122D8A(a1 + 2, a2, a3, 0, a4, (int16_t *)a5);
      sub_122D8A(a1, a2 + 2, a3, 0, a4, (int16_t *)a5);
    }
    for ( j = 0; j < 8; ++j )
      byte_1B3E7C[j] = fontColors1_1B3E88[j];
  }
  LOWORD(dword_184510) = 0;
  return sub_122D8A(a1, a2, a3, 1, a4, (int16_t *)a5);
}
// 122AAB: could not find valid save-restore pair for ebx
// 18450C: using guessed type int16_t word_18450C;
// 18450E: using guessed type int16_t word_18450E;
// 184510: using guessed type int dword_184510;
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (00122D8A) --------------------------------------------------------
char sub_122D8A( int a1, int a2, int a3, int a4, int a5, int16_t *a6)
{
  int v6 = 0; // eax
  int v8; // [esp+8h] [ebp-3Ch]
  int v9; // [esp+10h] [ebp-34h]
  int v10; // [esp+14h] [ebp-30h]
  int v11; // [esp+18h] [ebp-2Ch]
  int v12; // [esp+20h] [ebp-24h]
  int v13; // [esp+24h] [ebp-20h]
  int v14; // [esp+28h] [ebp-1Ch]
  int v15 = 0; // [esp+2Ch] [ebp-18h]
  uint8_t v17; // [esp+40h] [ebp-4h]

  v11 = 0;
  v8 = fontHeight_1B3E82 >> 16;
  v14 = (int16_t)GetStringWidth_12066F(a3);
  v9 = 0;
  v10 = 0;
  LOWORD(v15) = 0;
  v12 = 0;
  v13 = 0;
  LOWORD(dword_1B61E8) = a1;
  HIWORD(dword_1B61E0) = a2;
  LOBYTE(v6) = a2;
  if ( a2 <= a6[1] )
  {
    v6 = v8 + a2;
    if ( v6 > 0 )
    {
      LOBYTE(v6) = a1;
      if ( a1 <= *a6 )
      {
        v6 = v14 + a1;
        if ( v6 > 0 )
        {
          if ( (_WORD)a5 )
          {
            while ( *(_BYTE *)(v11 + a3)
                 && *(_BYTE *)(v11 + a3) != 13
                 && *(_BYTE *)(v11 + a3) != 20
                 && *(_BYTE *)(v11 + a3) != 25
                 && *(_BYTE *)(v11 + a3) != 21
                 && *(_BYTE *)(v11 + a3) != 29 )
            {
              if ( *(_BYTE *)(v11 + a3) == 32 )
                ++v12;
              ++v11;
            }
            if ( !v12 )
              a5 = 0;
            a5 -= GetStringWidth_12066F(a3);
            if ( (int16_t)a5 > 0 )
            {
              v10 = (int16_t)a5 % v12;
              v15 = (int16_t)a5 / v12;
            }
            else
            {
              LOWORD(a5) = 0;
            }
          }
          while ( 1 )
          {
            LOBYTE(v6) = *(_BYTE *)(v13 + a3);
            v17 = v6;
            if ( !(_BYTE)v6 )
              return v6;
            LOBYTE(v6) = *(_BYTE *)(v13 + a3);
            if ( v17 >= 8u )
              break;
            if ( v17 < 2u )
            {
              if ( a4 )
                UseFontColors1_121B40();
            }
            else if ( v17 <= 2u )
            {
              if ( a4 )
                UseFontColors2_121B8C();
            }
            else if ( v17 <= 3u )
            {
              if ( a4 )
                UseFontColors3_121BD8();
            }
            else
            {
              if ( v17 != 4 )
                goto LABEL_56;
              if ( a4 )
                UseFontColors2_121B8C();
            }
LABEL_62:
            ++v13;
          }
          if ( v17 <= 8u )
            goto LABEL_62;
          if ( v17 < 0x14u )
          {
            if ( v17 == 13 )
              return v6;
          }
          else if ( v17 <= 0x15u || v17 >= 0x19u && (v17 <= 0x19u || v17 == 29) )
          {
            return v6;
          }
LABEL_56:
          sub_123070((int16_t)dword_1B61E8, dword_1B61E0 >> 16, v17, a6);
          LOWORD(dword_1B61E8) = fontCharSpacing_1B3EA6 + (uint8_t)byte_1B3EA8[v17] + dword_1B61E8;
          if ( (_WORD)a5 && v17 == 32 )
          {
            LOWORD(dword_1B61E8) = v15 + dword_1B61E8;
            if ( v9 < v10 )
              LOWORD(dword_1B61E8) = dword_1B61E8 + 1;
            ++v9;
          }
          goto LABEL_62;
        }
      }
    }
  }
  return v6;
}
// 122FA5: conditional instruction was optimized away because %var_44.1==1
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B61E0: using guessed type int dword_1B61E0;
// 1B61E4: using guessed type int fontIndex_1B61E4;
// 1B61E8: using guessed type int dword_1B61E8;


//----- (00123070) --------------------------------------------------------
int sub_123070(int a1, int a2, unsigned int a3, int16_t *a4)
{
  int result; // eax
  int16_t v6; // [esp+Ch] [ebp-30h]
  int v7 = 0; // [esp+14h] [ebp-28h]
  int16_t v8; // [esp+1Ch] [ebp-20h]
  int v9 = 0; // [esp+28h] [ebp-14h]
  int16_t v10; // [esp+2Ch] [ebp-10h]

  v6 = a2;
  result = a3;
  if ( a3 <= 0x80u )
  {
    v8 = (uint8_t)byte_1B3EA8[a3];
    if ( (a1 & 0x8000u) == 0 )
    {
      LOWORD(v7) = 0;
    }
    else
    {
      v7 = -a1;
      result = -a1;
      if ( (int16_t)-(int16_t)a1 >= v8 )
        return result;
      LOWORD(a1) = 0;
      v8 -= v7;
    }
    if ( v8 + (int16_t)a1 <= (int16_t)(*a4 - 1) || (v8 = *a4 - a1, result = v8, v8 >= 1) )
    {
      if ( (a2 & 0x8000u) == 0 )
      {
        LOWORD(v9) = 0;
      }
      else
      {
        v9 = -a2;
        v6 = 0;
      }
      if ( SHIWORD(fontHeight_1B3E82) + v6 <= (int16_t)(a4[1] - 1) )
        v10 = HIWORD(fontHeight_1B3E82);
      else
        v10 = a4[1] - v6;
      return sub_1231B1((int16_t)a1, v6, a3, v7, v8, v9, v10, a4);
    }
  }
  return result;
}
// 1B3E82: using guessed type int fontHeight_1B3E82;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;


//----- (001231B1) --------------------------------------------------------
int sub_1231B1(
        int a1, int a2, unsigned int a3, int a4, int a5, int a6, int a7,
        int16_t *a8)
{
  int v8; // eax
  int i; // [esp+0h] [ebp-50h]
  int j; // [esp+0h] [ebp-50h]
  int v12; // [esp+10h] [ebp-40h]
  char *v13; // [esp+14h] [ebp-3Ch]
  int v14; // [esp+1Ch] [ebp-34h]
  int16_t v15; // [esp+20h] [ebp-30h]
  int v17; // [esp+38h] [ebp-18h]
  uint8_t k; // [esp+48h] [ebp-8h]
  int16_t v19; // [esp+68h] [ebp+18h]

  // PORT (vlna 26 pokr. 55): VSECHNY souradnicove parametry jsou 16BITOVE.
  // asm cte kazdy z nich pres `movsx ... word ptr`:
  //     var_28 = a1, var_24 = a2, var_2C = a4, arg_0 = a5 (deklarovan
  //     primo jako `word ptr`), arg_4 = a6, arg_8 = a7
  // Volajici `sub_123070` pritom `v7` (= a4) i `v9` (= a6) plni jen pres
  // `LOWORD(...) = 0`, takze jejich HORNI PULKA ZUSTAVA NEDEFINOVANA.
  // Dekompilat je pouzival cele, takze `v14 = a1 + sirka*a2 - a4` vyslo
  // mimo - glyfy se kreslily posunute a s poskozenym obsahem ("jsou tam
  // znaky, ale ne ty co tam maji byt, a jakoby posunute").
  // `a6`/`a7` uz orezane byly (vlna 26 pokr. 33, tehdy kvuli zamrznuti);
  // chybely `a1`, `a2`, `a4`, `a5`.
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  a4 = (int16_t)a4;
  a5 = (int16_t)a5;
  a6 = (int16_t)a6;
  a7 = (int16_t)a7;
  curFlic_1BC2A8 = (int)a8;
  v13 = (char *)a8 + *(_DWORD *)&a8[2 * (*(int *)(a8 + 1) >> 16) + 6];
  v15 = *a8;
  v14 = (int16_t)a1 + *a8 * a2 - a4;
  v8 = 4 * a3;
  LOWORD(v8) = *(_WORD *)((char *)dword_1B3FA8 + v8);
  v17 = v8;
  // Pozn. (vlna 26 pokr. 33): tady se drive orezavaly jen `a6`/`a7` - tehdy
  // kvuli zamrznuti (do portu prisel a6 = 0x1E0000 = 1966080 pri stropu 13,
  // takze smycka hledajici zarazku 128 bezela dva miliony krat). Orez je ted
  // pro vsechny souradnicove parametry naraz nahore.
  if ( a7 > word_1B3EA0 )
    a7 = word_1B3EA0;
  // PORT (vlna 26 pokr. 33): tahle smycka hleda zarazku 128 ve fontovych
  // datech. `(int16_t)` je SPRAVNE (asm ma `movsx edx, word ptr [ebp+var_18]`),
  // takze kdyz se zacykli, jsou spatna VSTUPNI DATA - tabulka offsetu
  // `dword_1B3FA8` nebo font `dword_1B3E74`. Porovnavame je s originalem.
  // Porovnani s originalem (vlna 26 pokr. 56): glyfy TITULKU se kresli do
  // radkoveho sprite sirky 289 vzdy na y = 0 - podle toho se daji v traceu
  // odfiltrovat od ostatniho textu. V dosboxu totez:
  //   DUMPREGS cond=eip:0x003471B1 repeat=always  (= IDA 0x1231B1 + 0x224000)
  //   eax = a1 (x), edx = a2 (y), bl = a3 (znak), ecx = a4
  { static int s_on = -1, s_n = 0;
    if ( s_on < 0 ) { const char *e = getenv("REORION2_FONT_TRACE"); s_on = (e && *e != '0') ? 1 : 0; }
    if ( s_on && s_n < 14 && a2 == 0 && *a8 == 289 )
    {
      ++s_n;
      PortDebug_Checkpoint("font.x_a1", a1);
      PortDebug_Checkpoint("font.znak_a3", a3);
      PortDebug_Checkpoint("font.a4", a4);
      PortDebug_Checkpoint("font.offset_v17", (int)(int16_t)v17);
      PortDebug_Checkpoint("font.sirka_znaku", (uint8_t)byte_1B3EA8[a3]);
      PortDebug_Checkpoint("font.rows_a6", a6);
      PortDebug_Checkpoint("font.rows_a7", a7);
      PortDebug_Checkpoint("font.maxRows_1B3EA0", word_1B3EA0);
    }
  }
  for ( i = 0; a6 > i; ++i )
  {
    unsigned guard = 0;
    while ( *(uint8_t *)((int16_t)v17 + dword_1B3E74) != 128 )
    {
      ++v17;
      // Pojistka proti zamrznuti cele hry, dokud neni pricina odstranena:
      // v originale je zarazka 128 vzdy nalezena. Kdyz ne, je to chyba dat a
      // radeji to nahlasime, nez aby okno prestalo odpovidat.
      if ( ++guard > 0x20000u )
      {
        PortDebug_Checkpoint("font.SCAN_UTEKL.glyph", a3);
        PortDebug_Checkpoint("font.SCAN_UTEKL.offset", (int)(int16_t)v17);
        break;
      }
    }
    ++v17;
  }
  v19 = a7 - a6;
  for ( j = 0; v19 > j; ++j )
  {
    v12 = v14;
    for ( k = *(_BYTE *)((int16_t)v17 + dword_1B3E74); k != 128; k = *(_BYTE *)(dword_1B3E74 + (int16_t)v17) )
    {
      if ( k <= 0x80u )
      {
        if ( k && v12 >= a4 + v14 && v12 < a5 + a4 + v14 )
          // PORT (vlna 26 pokr. 55): BARVA PIXELU GLYFU. asm:
          //     mov al, byte ptr (dword_1ABE78+3)[eax]
          // tedy adresa 0x1ABE78 + 3 + k, v C jmenech 0x1B3E7B + k, coz je
          // `byte_1B3E7C[k - 1]` = OSMIPRVKOVA TABULKA BAREV FONTU (plni ji
          // PrintToBitmapDisplay_122AAB z word_18450E/word_18450C, resp. SetFontStyleOutline_120D79).
          // `dword_1B3E78` je ale v portu SAMOSTATNY globál, ne soused
          // prekryvoveho bloku fontBlock_1B3E7C, takze se barva cetla ze
          // smeti za nim - glyfy vychazely jako "rozsypany cas".
          v13[v12] = byte_1B3E7C[k - 1];
        ++v12;
      }
      else
      {
        v12 += k & 0x7F;
      }
      ++v17;
    }
    ++v17;
    v14 += v15;
  }
  return a1 + (uint8_t)byte_1B3EA8[a3];
}
// 1B3E74: using guessed type int dword_1B3E74;
// 1B3E78: using guessed type int dword_1B3E78;
// 1B3EA0: using guessed type int16_t word_1B3EA0;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B3FA8: using guessed type int dword_1B3FA8[256];
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (00123387) --------------------------------------------------------
int16_t sub_123387( int result)
{
  HIWORD(dword_1B61E8) = result;
  return result;
}
// 1B61E8: using guessed type int dword_1B61E8;


