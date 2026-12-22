#include <stdarg.h>
#include "orion_common.h"

/* distance, square root (0x134637 - 0x134C92) */

//----- (00134637) --------------------------------------------------------
int ApproxDistance_134637( int16_t a1, int16_t a2, int16_t a3, int16_t a4)
{
  int16_t v5; // [esp+10h] [ebp-10h]
  int16_t v6; // [esp+14h] [ebp-Ch]

  v5 = a3 - a1;
  v6 = a4 - a2;
  if ( (int16_t)(a3 - a1) < 0 )
    v5 = a1 - a3;
  if ( v6 < 0 )
    v6 = a2 - a4;
  if ( v5 <= v6 )
    return v6 + v5 / 2;
  else
    return v5 + v6 / 2;
}


//----- (00134C92) --------------------------------------------------------
int ISqrt_134C92(unsigned int a1)
{
  int v2; // [esp+8h] [ebp-Ch]
  int v3; // [esp+Ch] [ebp-8h]

  if ( a1 >= 0xFFFE0001 )
    return 0xFFFF;
  if ( a1 > 0xFFFF )
  {
    v2 = 256;
    v3 = 0xFFFF;
  }
  else
  {
    v2 = 0;
    v3 = 256;
  }
  do
  {
    if ( (v3 + v2) / 2 * ((v3 + v2) / 2) > a1 )
      v3 = (v3 + v2) / 2;
    else
      v2 = (v3 + v2) / 2;
  }
  while ( v2 + 1 < v3 );
  return v2;
}


