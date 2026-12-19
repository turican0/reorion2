#include <stdarg.h>
#include "orion_common.h"

/* text printing and layout (0x102DAB - 0x106AF3) */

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

  sprintf(byte_1ACE98, a2, players_197F98[(int16_t)a1].picture);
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


