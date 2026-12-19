#include <stdarg.h>
#include "orion_common.h"

/* mouse (0x1233B4 - 0x12439D) */

//----- (001233B4) --------------------------------------------------------
int GetMouseSensitivity_1233B4()
{
  int result; // eax

  dword_1BB8E4 = 0;
  dword_1BB8E8 = 0;
  dword_1BB8EC = 0;
  dword_1BB8E0 = 27;
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  dword_1B91F0 = dword_1BB8E4;
  dword_1B91F8 = dword_1BB8E8;
  result = dword_1BB8EC;
  dword_1B91F4 = dword_1BB8EC;
  return result;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 1B91F0: using guessed type int dword_1B91F0;
// 1B91F4: using guessed type int dword_1B91F4;
// 1B91F8: using guessed type int dword_1B91F8;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;


//----- (00123437) --------------------------------------------------------
int RestoreMouseSensitivity_123437()
{
  LOWORD(dword_1BB8E0) = 26;
  dword_1BB8E4 = dword_1B91F0;
  dword_1BB8E8 = dword_1B91F8;
  dword_1BB8EC = dword_1B91F4;
  return int386(51, &dword_1BB8E0, &dword_1BB8E0);
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 1B91F0: using guessed type int dword_1B91F0;
// 1B91F4: using guessed type int dword_1B91F4;
// 1B91F8: using guessed type int dword_1B91F8;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;


//----- (00123491) --------------------------------------------------------
void InitMouse_123491()
{
  LOWORD(dword_18451A) = 1;
  LOWORD(mouseX_1BBA38) = 0;
  dword_1BBA46 = 0;
  HIWORD(mouseY_1BBA34) = 0;
  // VLNA 17: unk_1B9E38/unk_1BA0A8 jsou "cursor background" buffery (26x24 =
  // 624 B), do kterych render mysi (sub_144A91/sub_14529D) ZAPISUJE. IDA je
  // ale zdekompilovala jako _UNKNOWN (1 bajt) -> zapis 624 B pretekal a
  // KORUPTOVAL render vtable (dword_1B920C/1B9210...) i sousedni globaly ->
  // pad. Misto zvetsovani statickych globalu (posunulo by BSS layout a
  // rozbilo jine mis-sized buffery) alokujeme 624B buffery na halde -
  // dword_1BB8B0/8B8 stejne drzi jen (int) ukazatel (LAA:NO -> < 2GB).
  dword_1BB8B0 = (int)(intptr_t)nmalloc(624);
  dword_1BB8B8 = (int)(intptr_t)nmalloc(624);
  (void)&unk_1B9E38;
  (void)&unk_1BA0A8;
  LOWORD(dword_1BB8E0) = 0;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 0;
  sub_144A46();
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  if ( !(_WORD)dword_1BB8E0 )
  {
    sub_144A48();
    ExitWithMessage_126487(aMouseDriverReq, (int)&dword_1BB8E0);
  }
  GetMouseSensitivity_1233B4();
  LOWORD(dword_1BB8E0) = 3;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 0;
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  LOWORD(dword_1BB8E0) = 7;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 2 * (WORD2(qword_184530) - 1);
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  LOWORD(dword_1BB8E0) = 8;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = screenHeight_184538 - 1;
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  LOWORD(dword_1BB8E0) = 26;
  LOWORD(dword_1BB8E4) = 100;
  LOWORD(dword_1BB8E8) = 100;
  LOWORD(dword_1BB8EC) = screenHeight_184538 - 1;
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  WaitMouseRelease_124105();
  InstallMouseHandler_1237F3();
  sub_144A46();
  word_184518 = 0;
  word_1B9228 = 0;
  word_1B9220 = 0;
  sub_144A48();
  unk_184522[4] = WORD2(qword_184530) - 1;   // puvodne word_18452A = pole +8 (x1)
  unk_184522[5] = screenHeight_184538 - 1;   // puvodne word_18452C = pole +10 (y1)
  SetMouseList_123E6C((int)unk_184522, 1);
  SetMousePosition_123B14(SHIDWORD(qword_184530) / 2, screenHeight_184538 / 2);
  word_184518 = 1;
  LOWORD(dword_18451A) = 0;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 184518: using guessed type int16_t word_184518;
// 18451A: using guessed type int dword_18451A;
// 184530: using guessed type int64_t qword_184530;
// 1B9220: using guessed type int16_t word_1B9220;
// 1B9228: using guessed type int16_t word_1B9228;
// 1BB8B0: using guessed type int dword_1BB8B0;
// 1BB8B8: using guessed type int dword_1BB8B8;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;
// 1BBA46: using guessed type int dword_1BBA46;


//----- (001236D1) --------------------------------------------------------
// OBSLUZNA RUTINA MYSHI (vlna 26 pokr. 41). IDA ji nedokazala dekompilovat
// (viz "could not find valid save-restore pair" nize) a zbyla z ni jedina
// nesmyslna radka `_GETDS(...)`. Prepsano RUCNE podle asm
// (Debug/diss/Orion2.exe.asm, MouseIsr_1236D1 @ 0x1236D1).
//
// V DOSu ji volal ovladac myshi pri kazde udalosti (registruje se pres
// INT 33h fn 0x0C/0x14 - viz InstallMouseHandler_1237F3 / SetMouseHandlerMoveButtons_12386C / SetMouseHandlerMove_123926) a v
// registrech dostavala:  AX = maska udalosti, BX = stav tlacitek,
// CX = X (ve dvojnasobnem rozsahu), DX = Y.  V portu ji stejnymi argumenty
// vola PortDos_ServiceMouse() z port_dos.cpp.
//
// TEPRVE TAHLE RUTINA aktualizuje herni pozici kurzoru a stav tlacitek a
// zaridi jeho vykresleni - bez ni kurzor zustaval na 0,0 a kliknuti nemela
// zadny ucinek.
//
// Odchylka od originalu (zamerna, DOS specificka): asm si tu prepina
// SS:ESP na vlastni zasobnik (dword_1B9E2B/word_1B9E2F), protoze ovladac
// volal rutinu na svem malinkem zasobniku. V portu bezime na normalnim
// zasobniku volajiciho, takze prepinani nema smysl a je vynechano.
void MouseIsr_1236D1(int a1_eventMask, int a2_buttons, int a3_x, int a4_y)
{
  (void)a1_eventMask; // asm si ji ulozi do [ebp-8] a uz ji nikdy nepouzije

  if ( dword_18452E == 1 )              // zabrana proti opakovanemu vstupu
    return;
  dword_18452E = 1;
  sub_144A46();                         // _disable (cli)
  if ( !(int16_t)dword_18451A )         // uz uvnitr obsluhy? pak jen ven
  {
    if ( !HIWORD(dword_18451A) )
    {
      // X chodi z ovladace ve dvojnasobnem rozsahu (0..2*(sirka-1)), hra si
      // ho deli dvema - viz i SetMouseDriverPosition_123B58, ktere pri nastaveni pozice naopak
      // dvema nasobi.
      LOWORD(mouseX_1BBA38) = (int16_t)a3_x >> 1;
      HIWORD(mouseY_1BBA34) = a4_y;
      word_1B921A = a2_buttons;
    }
    else
    {
      word_1B921A = word_184520 + word_18451E;
    }
    sub_123D53();
    if ( !byte_1B922A )
    {
      LOWORD(dword_18451A) = 1;
      FindMouseRegion_123EA7();
      if ( word_184518 == 1 )
      {
        ((int(*)())(void*)dword_1B9208)();
        ((int(*)())(void*)dword_1B920C)();
        ((int(*)())(void*)dword_1B9210)();
      }
      LOWORD(dword_18451A) = 0;
    }
  }
  sub_144A48();                         // _enable (sti)
  dword_18452E = 0;
}
// 1236D1: could not find valid save-restore pair for ebp
// 1236D1: could not find valid save-restore pair for edi
// 1236D1: could not find valid save-restore pair for esi
// 184514: using guessed type int dword_184514;
// 18451A: using guessed type int dword_18451A;
// 18451E: using guessed type int16_t word_18451E;
// 184520: using guessed type int16_t word_184520;
// 1B9208: using guessed type int (*dword_1B9208)(_DWORD, _DWORD, _DWORD, _DWORD);
// 1B920C: using guessed type int (*dword_1B920C)(_DWORD);
// 1B9210: using guessed type int (*dword_1B9210)(_DWORD);
// 1B921A: using guessed type int16_t word_1B921A;
// 1B922A: using guessed type char byte_1B922A;
// 1B9E2B: using guessed type int dword_1B9E2B;
// 1B9E2F: using guessed type int16_t word_1B9E2F;
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;


//----- (001237F3) --------------------------------------------------------
void InstallMouseHandler_1237F3()
{
  sub_144A46();
  LOWORD(dword_1BB8E0) = 12;
  LOWORD(dword_1BB8E8) = 1;
  dword_1BB8EC = (int)MouseIsr_1236D1;
  word_1BBA1C[0] = __CS__;
  int386x(51, &dword_1BB8E0);
  sub_144A48();
}
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;
// 1BBA1C: using guessed type int16_t word_1BBA1C;


//----- (0012386C) --------------------------------------------------------
void SetMouseHandlerMoveButtons_12386C()
{
  sub_144A46();
  LOWORD(dword_1BB8E0) = 20;
  LOWORD(dword_1BB8E8) = 43;
  dword_1BB8EC = (int)MouseIsr_1236D1;
  word_1BBA1C[0] = __CS__;
  int386x(51, &dword_1BB8E0);
  word_184518 = 1;
  LOWORD(dword_1BB8E0) = 3;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 0;
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  sub_144A48();
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 184518: using guessed type int16_t word_184518;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;
// 1BBA1C: using guessed type int16_t word_1BBA1C;


//----- (00123926) --------------------------------------------------------
void SetMouseHandlerMove_123926()
{
  sub_144A46();
  LOWORD(dword_1BB8E0) = 20;
  LOWORD(dword_1BB8E8) = 1;
  dword_1BB8EC = (int)MouseIsr_1236D1;
  word_1BBA1C[0] = __CS__;
  int386x(51, &dword_1BB8E0);
  word_184518 = 1;
  LOWORD(dword_1BB8E0) = 3;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 0;
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  sub_144A48();
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 184518: using guessed type int16_t word_184518;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;
// 1BBA1C: using guessed type int16_t word_1BBA1C;


//----- (001239E0) --------------------------------------------------------
void sub_1239E0()
{
  word_184518 = 1;
}
// 184518: using guessed type int16_t word_184518;


//----- (00123A08) --------------------------------------------------------
void sub_123A08()
{
  word_184518 = 0;
}
// 184518: using guessed type int16_t word_184518;


//----- (00123A30) --------------------------------------------------------
int16_t sub_123A30()
{
  int16_t result; // ax

  result = word_184518;
  word_1B9226 = word_184518;
  word_184518 = 0;
  return result;
}
// 184518: using guessed type int16_t word_184518;
// 1B9226: using guessed type int16_t word_1B9226;


//----- (00123A64) --------------------------------------------------------
int16_t sub_123A64()
{
  int16_t result; // ax

  result = word_1B9226;
  word_184518 = word_1B9226;
  return result;
}
// 184518: using guessed type int16_t word_184518;
// 1B9226: using guessed type int16_t word_1B9226;


//----- (00123ABA) --------------------------------------------------------
int16_t GetMouseX_123ABA()
{
  return (int16_t)PortGr_Value(8, (uint16_t)mouseX_1BBA38);   /* wave 183: GAMEPLAY point */
}
// 1BBA38: using guessed type int mouseX_1BBA38;


//----- (00123AE7) --------------------------------------------------------
int16_t GetMouseY_123AE7()
{
  return (int16_t)PortGr_Value(9, (uint16_t)HIWORD(mouseY_1BBA34));   /* wave 183: GAMEPLAY point */
}
// 1BBA34: using guessed type int mouseY_1BBA34;


//----- (00123B14) --------------------------------------------------------
void SetMousePosition_123B14( int a1, int a2)
{
  LOWORD(mouseX_1BBA38) = a1;
  HIWORD(mouseY_1BBA34) = a2;
  SetMouseDriverPosition_123B58(a1, a2);
}
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;


//----- (00123B58) --------------------------------------------------------
void SetMouseDriverPosition_123B58( int a1, int a2)
{
  LOWORD(dword_1BB8E0) = 4;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 2 * a1;
  LOWORD(dword_1BB8EC) = a2;
  sub_144A46();
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  sub_144A48();
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;


//----- (00123BC1) --------------------------------------------------------
int16_t GetClickX_123BC1()
{
  return (int16_t)PortGr_Value(10, (uint16_t)clickX_1B921C);   /* wave 183: GAMEPLAY point */
}
// 1B921C: using guessed type int16_t clickX_1B921C;


//----- (00123BEE) --------------------------------------------------------
int16_t GetClickY_123BEE()
{
  return (int16_t)PortGr_Value(11, (uint16_t)clickY_1B921E);   /* wave 183: GAMEPLAY point */
}
// 1B921E: using guessed type int16_t clickY_1B921E;


//----- (00123C1B) --------------------------------------------------------
int16_t sub_123C1B()
{
  return (int16_t)PortGr_Value(12, (uint16_t)dword_1B9222);   /* wave 183: GAMEPLAY point */
}
// 1B9222: using guessed type int dword_1B9222;


//----- (00123C48) --------------------------------------------------------
int16_t sub_123C48()
{
  int16_t result; // ax

  result = word_1B9228;
  word_1B9228 = 0;
  return (int16_t)PortGr_Value(13, (uint16_t)result);   /* wave 183: GAMEPLAY point */
}
// 1B9228: using guessed type int16_t word_1B9228;


//----- (00123C84) --------------------------------------------------------
int16_t sub_123C84()
{
  int16_t result; // ax

  result = word_1B9220;
  word_1B9220 = 0;
  return (int16_t)PortGr_Value(14, (uint16_t)result);   /* wave 183: GAMEPLAY point */
}
// 1B9220: using guessed type int16_t word_1B9220;


//----- (00123D53) --------------------------------------------------------
int16_t sub_123D53()
{
  int16_t result; // ax
  result = word_1B921A & 3;
  if ( (word_1B921A & 3) != 0 )
  {
    LOWORD(dword_1B9222) = word_1B921A & 3;
    if ( dword_18451A >> 16 == 1 )
      LOWORD(dword_1B9222) = word_18451E + word_184520;
    word_1B9228 = 1;
    word_1B9220 = 1;
    clickX_1B921C = mouseX_1BBA38;
    result = HIWORD(mouseY_1BBA34);
    clickY_1B921E = HIWORD(mouseY_1BBA34);
  }
  ++dword_1B91EC;
  return result;
}
// 18451A: using guessed type int dword_18451A;
// 18451E: using guessed type int16_t word_18451E;
// 184520: using guessed type int16_t word_184520;
// 1B91EC: using guessed type int dword_1B91EC;
// 1B921A: using guessed type int16_t word_1B921A;
// 1B921C: using guessed type int16_t clickX_1B921C;
// 1B921E: using guessed type int16_t clickY_1B921E;
// 1B9220: using guessed type int16_t word_1B9220;
// 1B9222: using guessed type int dword_1B9222;
// 1B9228: using guessed type int16_t word_1B9228;
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;


//----- (00123DD9) --------------------------------------------------------
void ShutdownMouse_123DD9()
{
  WaitMouseRelease_124105();
  word_1B9228 = 0;
  word_1B9220 = 0;
  LOWORD(dword_1BBA46) = GetMouseX_123ABA();
  HIWORD(dword_1BBA46) = GetMouseY_123AE7();
  sub_144A46();
  LOWORD(dword_1BB8E0) = 33;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 0;
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  RestoreMouseSensitivity_123437();
  sub_144A48();
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 1B9220: using guessed type int16_t word_1B9220;
// 1B9228: using guessed type int16_t word_1B9228;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;
// 1BBA46: using guessed type int dword_1BBA46;


//----- (00123E6C) --------------------------------------------------------
int16_t SetMouseList_123E6C(int a1, int a2)
{
  mouseList_1B9204 = a1;
  HIWORD(dword_1B9222) = a2;
  return FindMouseRegion_123EA7();
}
// 1B9204: using guessed type int mouseList_1B9204;
// 1B9222: using guessed type int dword_1B9222;


//----- (00123EA7) --------------------------------------------------------
int16_t FindMouseRegion_123EA7()
{
  int v0; // eax
  int i; // [esp+0h] [ebp-4h]

  HIWORD(mouseX_1BBA38) = -1;
  for ( i = 0; dword_1B9222 >> 16 > i; ++i )
  {
    if ( ((int16_t)mouseX_1BBA38) + (*(int *)(mouseList_1B9204 + 12 * i) >> 16) >= *(int *)(mouseList_1B9204 + 12 * i + 2) >> 16
      && ((int16_t)mouseX_1BBA38) + (*(int *)(mouseList_1B9204 + 12 * i) >> 16) <= *(int *)(mouseList_1B9204 + 12 * i + 6) >> 16
      && (mouseY_1BBA34 >> 16) + (*(int *)(mouseList_1B9204 + 12 * i) >> 16) >= *(int *)(mouseList_1B9204 + 12 * i + 4) >> 16
      && (mouseY_1BBA34 >> 16) + (*(int *)(mouseList_1B9204 + 12 * i) >> 16) <= *(int *)(mouseList_1B9204 + 12 * i + 8) >> 16 )
    {
      HIWORD(mouseX_1BBA38) = i;
    }
  }
  v0 = mouseX_1BBA38 >> 16;
  if ( mouseX_1BBA38 >> 16 == -1 )
  {
    word_1BBA3C = 0;
  }
  else
  {
    LOWORD(v0) = *(_WORD *)(12 * (mouseX_1BBA38 >> 16) + mouseList_1B9204);
    word_1BBA3C = v0;
  }
  return v0;
}
// 1B9204: using guessed type int mouseList_1B9204;
// 1B9222: using guessed type int dword_1B9222;
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;
// 1BBA3C: using guessed type int16_t word_1BBA3C;


//----- (00123FFB) --------------------------------------------------------
int sub_123FFB()
{
  /* wave 185: GAMEPLAY point - the region comes from the mouse interrupt (raw position) */
  return (int)PortGr_Value(25, (uint32_t)(*(int *)(12 * (mouseX_1BBA38 >> 16) + mouseList_1B9204) >> 16));
}
// 1B9204: using guessed type int mouseList_1B9204;
// 1BBA38: using guessed type int mouseX_1BBA38;


//----- (00124039) --------------------------------------------------------
int sub_124039()
{
  /* wave 185: GAMEPLAY point - the region comes from the mouse interrupt (raw position) */
  return (int)PortGr_Value(24, (uint32_t)*(int16_t *)(12 * (mouseX_1BBA38 >> 16) + mouseList_1B9204));
}
// 1B9204: using guessed type int mouseList_1B9204;
// 1BBA38: using guessed type int mouseX_1BBA38;


//----- (00124075) --------------------------------------------------------
int16_t GetMouseButtons_124075()
{
  LOWORD(dword_1BB8E0) = 3;
  LOWORD(dword_1BB8E4) = 0;
  LOWORD(dword_1BB8E8) = 0;
  LOWORD(dword_1BB8EC) = 0;
  sub_144A46();
  int386(51, &dword_1BB8E0, &dword_1BB8E0);
  sub_144A48();
  if ( HIWORD(dword_18451A) )
    return (int16_t)PortGr_Value(15, (uint16_t)(word_18451E + word_184520));   /* wave 183: GAMEPLAY point */
  else
    return (int16_t)PortGr_Value(15, (uint16_t)(dword_1BB8E4 & 3));
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18451A: using guessed type int dword_18451A;
// 18451E: using guessed type int16_t word_18451E;
// 184520: using guessed type int16_t word_184520;
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;


//----- (00124105) --------------------------------------------------------
int WaitMouseRelease_124105()
{
  LOWORD(dword_1BB8E4) = 1;
  while ( (dword_1BB8E4 & 3) != 0 )
  {
    LOWORD(dword_1BB8E0) = 3;
    LOWORD(dword_1BB8E4) = 0;
    LOWORD(dword_1BB8E8) = 0;
    LOWORD(dword_1BB8EC) = 0;
    sub_144A46();
    int386(51, &dword_1BB8E0, &dword_1BB8E0);
    sub_144A48();
  }
  return dword_1BB8E4 & 3;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 1BB8E0: using guessed type int dword_1BB8E0;
// 1BB8E4: using guessed type int dword_1BB8E4;
// 1BB8E8: using guessed type int dword_1BB8E8;
// 1BB8EC: using guessed type int dword_1BB8EC;


//----- (0012435C) --------------------------------------------------------
int sub_12435C()
{
  int result = 0; // eax

  if ( word_1BBA3C > 0 )
  {
    result = 576 * (((int16_t)word_1BBA3C) - 1);
    dword_1BBA18 = result + dword_1BB900;
    sub_14595F();
  }
  return result;
}
// 1BB900: using guessed type int dword_1BB900;
// 1BBA18: using guessed type int dword_1BBA18;
// 1BBA38: using guessed type int mouseX_1BBA38;
// 1BBA3C: using guessed type int16_t word_1BBA3C;


//----- (0012439D) --------------------------------------------------------
int sub_12439D()
{
  int result = 0; // eax  // vlna 17: Hex-Rays artefakt neinicializovaneho
                          // navratu (word_1BBA3C <= 0 -> return result). Debug RTC jinak pada.

  if ( word_1BBA3C > 0 )
  {
    result = 576 * (((int16_t)word_1BBA3C) - 1);
    dword_1BBA18 = result + dword_1BB900;
    sub_14529D();
  }
  return result;
}
// 1BB900: using guessed type int dword_1BB900;
// 1BBA18: using guessed type int dword_1BBA18;
// 1BBA38: using guessed type int mouseX_1BBA38;
// 1BBA3C: using guessed type int16_t word_1BBA3C;


