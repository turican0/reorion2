#include <stdarg.h>
#include "orion_common.h"

/* exit with message (0x12643D - 0x126487) */

//----- (0012643D) --------------------------------------------------------
void ExitWithMemoryInfo_12643D(int a1, int a2)
{
  unsigned int v2; // eax
  int v3; // [esp-4h] [ebp-Ch]

  ShutdownSystems_113DBD();
  v3 = GetDosSpaceFree_111090();
  v2 = GetFreeMemoryKb_110F89();
  printf("Linear Free = %dk   Dos Free = %dk\n", v2, v3);
  PortDebug_Backtrace("exit ExitWithMemoryInfo_12643D", 10);   /* PORT: who ended the game */
  exit(1);
}
// 13F2D1: using guessed type _DWORD printf(char *, ...);


//----- (00126487) --------------------------------------------------------
void ExitWithMessage_126487(char *a1, int a2)
{
  // PORT (vlna 26 pokr. 48): hlaska sla jen pres printf na stdout a pri
  // exit(1) se ztratila - hra se jevila, ze "tise skonci". Duplikujeme ji
  // na stderr JESTE PRED ShutdownSystems_113DBD() (uklidovy retez, ktery sam muze
  // spadnout), at je vzdy videt, PROC hra konci.
  // PORT (vlna 26 pokr. 56): drive tu bylo "FATAL: %s" - matouci, protoze
  // `ExitWithMessage_126487` NENI jen chybova cesta, ale JEDINY konec programu vubec:
  // stejnou funkci vola i normalni ukonceni hry z GameMain po QUIT
  // ("Thanks for playing Master of Orion ]["). Neutralni popisek.
  // PORT (vlna 58): `fflush(0)` je tady presmerovane na PortFile_Flush(handle)
  // a s nulou nedela NIC, takze hlaska zustala v bufferu stdout a pri padu
  // uklidoveho retezu se ztratila (prave to se stalo u HALL OF FAME - hra
  // hlasila chybu LBX, ale videt byl jen pad v sub_155E62). Vypis jde ted
  // primo na stderr a hned se flushne.
  if ( g_orion150 )
    Hook150_Exit(a1, 0);   /* 1.50 16957E: every call goes to sub_16957E (1E2BA8 -> 1FEA6F) */
  PortDebug_Message(a1);
  ShutdownSystems_113DBD();
  printf("%s\n", a1);
  exit(1);
}
// 113DBD: using guessed type int ShutdownSystems_113DBD(void);
// 13F2D1: using guessed type _DWORD printf(char *, ...);


