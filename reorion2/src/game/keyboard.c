#include <stdarg.h>
#include "orion_common.h"

/* timing, keyboard (0x12C2A0 - 0x12C5AE) */

//----- (0012C2A0) --------------------------------------------------------
void MarkTime_12C2A0()
{
  markedTime_1845DC = PortGr_Value(0, PortDos_BiosTick()); // vlna 15: drive MEMORY[0x46C] (BIOS tick); wave 183: GAMEPLAY point
}
// 1845DC: using guessed type int markedTime_1845DC;


//----- (0012C2C6) --------------------------------------------------------
int ReleaseTime_12C2C6_131(int result)
{
  // Cekej `result` BIOS ticku od posledniho snapshotu (MarkTime_12C2A0). VLNA 15:
  // drive busy-wait na MEMORY[0x46C] - v portu mrtvy stub (nekonecna smycka).
  // Ted realny cas pres PortDos_BiosTick + prubezne vykreslovani, aby byla
  // animace videt a okno reagovalo.
  PortGr_FrameWait();   /* wave 183: GAMEPLAY frames at the original's points */
  if ( PortGr_Active() )
  {
    PortGr_Wait(markedTime_1845DC, result);   /* the original's spin, whole runs skipped */
    PortVga_WaitVsyncSlow();
    return result;
  }
  while ( (int)(PortDos_BiosTick() - markedTime_1845DC) < result )
    PortVga_WaitVsyncSlow();
  return result;
}
// 1845DC: using guessed type int markedTime_1845DC;


//----- (0012C2E1) --------------------------------------------------------
int ReadKey_12C2E1()
{
  int v1; // [esp+0h] [ebp-8h]

  v1 = keyBuffer_1BC2AC[(uint8_t)keyBufferRead_1BC2E3++];
  keyBufferRead_1BC2E3 = (uint8_t)keyBufferRead_1BC2E3 % 10;
  keyAvailable_1BC2E4 = keyBufferRead_1BC2E3 != keyBufferWrite_1BC2E2;
  return (int)PortGr_Value(17, (uint32_t)v1);   /* wave 183: GAMEPLAY point */
}
// 1BC2AC: using guessed type int keyBuffer_1BC2AC[10];
// 1BC2E2: using guessed type char keyBufferWrite_1BC2E2;
// 1BC2E3: using guessed type char keyBufferRead_1BC2E3;
// 1BC2E4: using guessed type char keyAvailable_1BC2E4;


//----- (0012C35B) --------------------------------------------------------
int PeekKey_12C35B()
{
  return (int)PortGr_Value(18, (uint32_t)keyBuffer_1BC2AC[(uint8_t)keyBufferRead_1BC2E3]);   /* wave 183: GAMEPLAY point */
}
// 1BC2AC: using guessed type int keyBuffer_1BC2AC[10];
// 1BC2E3: using guessed type char keyBufferRead_1BC2E3;


//----- (0012C392) --------------------------------------------------------
char KeyPressed_12C392()
{
  // PORT (vlna 26 pokr. 28): `keyAvailable_1BC2E4` v originale nastavuje INT 9
  // obsluha klavesnice, ktera je v portu prazdna (KeyboardIsr_12C4D8).
  // Bez toho tahle funkce vracela vzdy 0 a nesla preskocit intro
  // (smycka loop3 v orion_part_01.c testuje prave KeyPressed_12C392).
  // Doplnujeme tu informaci ze SDL - hranou, jako by prislo preruseni.
  // Emulace INT 9 obsluhy: klavesa se musi VLOZIT DO KRUHOVEHO BUFFERU
  // `keyBuffer_1BC2AC[10]` na zapisovy index `keyBufferWrite_1BC2E2`, ne jen nastavit
  // priznak. `ReadKey_12C2E1` totiz z bufferu cte kod klavesy - kdyz tam nic
  // neni, precte smeti a hra se podle nej zachova (projevilo se to tim, ze
  // preskoceni intra KLAVESOU dopadlo jinak nez MYSI).
  {
    int code = PortInput_PollKeyPress();
    if ( code )
    {
      keyBuffer_1BC2AC[(uint8_t)keyBufferWrite_1BC2E2] = code;
      if ( g_orion150 )   /* 1.50 12C52B, 12C52C: sub_1E3E7C - sub_1EA31F (PgUp / PgDn: the speed step 23FA4E) */
        sub_1EA31F(code);
      keyBufferWrite_1BC2E2 = ((uint8_t)keyBufferWrite_1BC2E2 + 1) % 10;
      keyAvailable_1BC2E4 = 1;
    }
  }
  /* wave 183: GAMEPLAY point - the original's answer (AL) */
  if ( keyAvailable_1BC2E4 != 1 )
    return (char)PortGr_Value(16, 0);
  keyAvailable_1BC2E4 = 0;
  return (char)PortGr_Value(16, 1);
}
// 1BC2E4: using guessed type char keyAvailable_1BC2E4;


//----- (0012C3D3) --------------------------------------------------------
_BOOL1 sub_12C3D3()
{
  return *(_WORD *)dword_1BC2D8 != *(_WORD *)dword_1BC2D4;
}
// 1BC2D4: using guessed type int dword_1BC2D4;
// 1BC2D8: using guessed type int dword_1BC2D8;


//----- (0012C420) --------------------------------------------------------
// Instalace vlastniho klavesnicoveho INT 9 handleru (KeyboardIsr_12C4D8): mezi
// CLI/STI (sub_144A46/48 = _disable/_enable) si ulozi puvodni vektor do
// savedKeyboardVector_1BC2DC a nastavi svuj. Puvodni dekompilat pristupoval
// k ulozenemu vektoru pres rucni bytove offsety do promenne mylne typovane
// jako ukazatel na funkci - vytknuto do struktury DosFarPointer (offset +
// segment, viz port_dos.h), jinak by "*(_DWORD *)byte_1BC2DC" pri obnove
// v RestoreKeyboardIsr_12C493 DEREFERENCOVALO hodnotu misto cteni ulozenych bajtu.
// Artefakt dekompilace: segmentova cast puvodniho vektoru prisla z DX
// (48bit navratova hodnota _dos_getvect v DX:EAX), ktery dekompiler
// ztotoznil s parametrem a2 - zapis "segment = a2" je proto ponechan
// 1:1 dle puvodniho kodu.
// 1050/1052 (0x41A/0x41C) jsou adresy hlavy/ocasu klavesniceho bufferu
// v BIOS data area - viz sub_12C3D3.
void InstallKeyboardIsr_12C420(int a1, int a2)
{
  sub_144A46();
  savedKeyboardVector_1BC2DC.offset = dos_getvect(9);
  savedKeyboardVector_1BC2DC.segment = (uint16_t)a2;
  dos_setvect(9, 9, (unsigned int)(uintptr_t)KeyboardIsr_12C4D8, __CS__);
  dword_1BC2D8 = 1050;
  dword_1BC2D4 = 1052;
  sub_144A48();
}
// 1BC2D4: using guessed type int dword_1BC2D4;
// 1BC2D8: using guessed type int dword_1BC2D8;


//----- (0012C493) --------------------------------------------------------
// Obnova puvodniho INT 9 vektoru ulozeneho v InstallKeyboardIsr_12C420 - vola se pri
// ukonceni hry (atexit retez ShutdownSystems_113DBD v orion_part_18.c).
void RestoreKeyboardIsr_12C493()
{
  sub_144A46();
  dos_setvect(9, 9, savedKeyboardVector_1BC2DC.offset, savedKeyboardVector_1BC2DC.segment);
  sub_144A48();
}


//----- (0012C4D8) --------------------------------------------------------
void KeyboardIsr_12C4D8()
{
  ((void (*)(void))_GETDS)();
}
// 1BC2DC: invalid function type '?' has been ignored
// 1BC2D4: using guessed type int dword_1BC2D4;
// 1BC2D8: using guessed type int dword_1BC2D8;
// 1BC2DC: savedKeyboardVector_1BC2DC (puvodne guessed ukazatel na funkci)
// 1BC2E2: using guessed type char keyBufferWrite_1BC2E2;
// 1BC2E4: using guessed type char keyAvailable_1BC2E4;


//----- (0012C574) --------------------------------------------------------
int WaitForKey_12C574()
{
  // PORT (vlna 59): cekani na klavesu bylo CISTY busy-wait bez jedineho
  // Present(). V DOSu to stacilo - CRT scanuje plochu porad dokola, takze
  // hlaska nakreslena tesne pred tim (DebugPrint_121CE5 v DebugPause_6497C) byla videt.
  // V portu se do okna nic nedostane, takze hra vypadala "zaseknuta v smycce,
  // ktera nic nekresli" - presne tenhle projev mel CONTINUE v menu, kdyz
  // nesel otevrit sav ("File read error"). Stejne reseni jako u busy-wait
  // smycky ReleaseTime_12C2C6 ve vlne 15/25p.
  while ( !KeyPressed_12C392() )
    PortVga_WaitVsyncSlow();
  return (uint8_t)ReadKey_12C2E1();
}


//----- (0012C5AE) --------------------------------------------------------
int sub_12C5AE()
{
  int v1; // [esp+0h] [ebp-8h]

  if ( KeyPressed_12C392() != 1 )
    return 0;
  v1 = ReadKey_12C2E1();
  if ( (_WORD)v1 == 0xE00D )
    return 7181;
  return v1;
}


