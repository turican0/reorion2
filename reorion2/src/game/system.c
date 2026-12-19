#include <stdarg.h>
#include "orion_common.h"

/* run and shutdown (0x113D47 - 0x113E08) */

//----- (00113D47) --------------------------------------------------------
void RunGameAndExit_113D47(int a1, _BYTE *a2) // vlna 13: odebran, funkce se vraci
{
  int v2 = 0; // eax
  int16_t v3; // [esp+0h] [ebp-8h]

  v3 = a1;
  PortDebug_Checkpoint("RunGame.enter", a1);
  sub_113E08(a1, (int)a2);
  PortDebug_Checkpoint("RunGame.after_113E08", 0);
  SetVideoMode_1248AB(v3);
  PortDebug_Checkpoint("RunGame.after_1248AB", 0);
  LOBYTE(v2) = sub_13372A();
  InstallKeyboardIsr_12C420(v2, (int16_t)a2);
  PortDebug_Checkpoint("RunGame.after_InstallKbd", 0);
  sub_117262();
  PortDebug_Checkpoint("RunGame.after_117262", 0);
  sub_111F3E();
  PortDebug_Checkpoint("RunGame.after_111F3E", 0);
  if ( *a2 )
    sub_120526((int)a2);
  else
    sub_144348((int)a2, (int)a2);
  PortDebug_Checkpoint("RunGame.after_mainloop", 0);
  SetAnimBufferToBackPage_12D78E();
  atexit(ShutdownSystems_113DBD);
  CalibrateCpuTick_132AA4();
  // VLNA 13: nasledujici dve akce v dekompilatu CHYBELY - Hex-Rays je
  // zahodil jako nedosazitelne, protoze CalibrateCpuTick_132AA4 mylne oznacil za
  // (selhana dekompilace, viz komentar u ni). Overeno
  // disassemblovanim originalu (DOSBox DUMPMEM, runtime 0x337D47):
  //   call 0x356AA4 (CalibrateCpuTick_132AA4)  ; kalibrace - VRACI SE
  //   call 0x347491 (InitMouse_123491)  ; inicializace mysi (INT 33h)
  //   mov esp,ebp; pop ...; ret   ; normalni navrat!
  PortDebug_Checkpoint("RunGame.before_MouseInit", 0);
  InitMouse_123491();
  PortDebug_Checkpoint("RunGame.after_MouseInit", 0);
}
// 144906: using guessed type int atexit(_DWORD);


//----- (00113DBD) --------------------------------------------------------
int ShutdownSystems_113DBD()
{
  int result; // eax

  if ( !dword_184460 )
  {
    ShutdownMouse_123DD9();
    SetTextMode_124ACE();
    RestoreKeyboardIsr_12C493();
    sub_11215B();
    result = sub_139062();
  }
  dword_184460 = 1;
  return result;
}
// 184460: using guessed type int dword_184460;


//----- (00113E08) --------------------------------------------------------
int sub_113E08(int a1, int a2)
{
  int result; // eax

  dword_1B06F8 = (unsigned int)PoolAllocFallback_110C62(0x2000) >> 4;
  dword_1B06FC = 16 * dword_1B06F8;
  word_1B0700 = dword_1B06F8;
  result = 16 * dword_1B06F8;
  MemSet_127678((char *)(16 * dword_1B06F8), 0x2000u, 0);
  return result;
}
// 1B06F8: using guessed type int dword_1B06F8;
// 1B06FC: using guessed type int dword_1B06FC;
// 1B0700: using guessed type int16_t word_1B0700;


