#include <stdarg.h>
#include "orion_common.h"

/* random numbers (0x1247A0 - 0x124878) */

//----- (001247A0) --------------------------------------------------------
unsigned int Random_1247A0(unsigned int a1)
{
  if ( g_rngLogArmed )
    PortDebug_RngLog(a1, randomSeed_1B9E34, _ReturnAddress());
  if ( g_orion150 && !a1 )   /* 1.50 1247A0: jmp sub_1E4ECC -> sub_1EB333 - the same generator, 0 gives 1 */
    return 1;
  do
    randomSeed_1B9E34 = 1103515245 * randomSeed_1B9E34 + 12345;
  while ( a1 * (0xFFFFFFFF / a1) <= randomSeed_1B9E34 );
  return randomSeed_1B9E34 / (0xFFFFFFFF / a1) + 1;
}
// 1247D6: conditional instruction was optimized away because eax.4!=0
// 1B9E34: using guessed type int randomSeed_1B9E34;


/* Wave 183: main game structures for the record / replay state check
   (port_rec.cpp) - what the save writer MainGameLoop_1049B stores. */
void PortRec_GameRegions(const uint8_t *ptr[10], uint32_t size[10])
{
  static const uint32_t sz[10] = { 361 * 250, 17 * 360, 113 * 72, 59 * 67, 3753 * 8, 129 * 500, 950, 1800, 9 * 36, 0x10 };
  ptr[0] = (const uint8_t *)colonies_192B18;
  ptr[1] = (const uint8_t *)planets_1930D4;
  ptr[2] = (const uint8_t *)stars_19306C;
  ptr[3] = (const uint8_t *)(uintptr_t)(uint32_t)leaders_1930DC;
  ptr[4] = (const uint8_t *)players_197F98;
  ptr[5] = (const uint8_t *)ships_197F9C;
  ptr[6] = (const uint8_t *)&byte_1AB14C;
  ptr[7] = (const uint8_t *)&byte_1AA414;
  ptr[8] = (const uint8_t *)&randomEventPlayer_19ABA4;
  ptr[9] = (const uint8_t *)&numShips_199994;
  memcpy(size, sz, sizeof(sz));
}

//----- (00124820) --------------------------------------------------------
int SetRandomSeed_124820(int result)
{
  randomSeed_1B9E34 = result;
  return result;
}
// 1B9E34: using guessed type int randomSeed_1B9E34;


//----- (0012484C) --------------------------------------------------------
int GetRandomSeed_12484C()
{
  return randomSeed_1B9E34;
}
// 1B9E34: using guessed type int randomSeed_1B9E34;


//----- (00124878) --------------------------------------------------------
int RandomizeSeedFromTime_124878()
{
  int v1; // [esp+0h] [ebp-4h]

  v1 = time(0);
  return SetRandomSeed_124820(v1);
}
// 13C905: using guessed type int64_t time(_DWORD);


