#include <stdarg.h>
#include "orion_common.h"

/* memory and bit helpers (0x127678 - 0x1277DE) */

//----- (00127678) --------------------------------------------------------
unsigned int MemSet_127678(char *a1, unsigned int result, int a3)
{
  char *v3; // edi
  int16_t v4; // cx
  int v5; // ebx
  char *v6; // edi

  if ( result )
  {
    v3 = a1;
    a3 = (uint8_t)a3;
    BYTE1(a3) = a3;
    v4 = a3;
    v5 = a3 << 16;
    LOWORD(v5) = v4;
    if ( ((uint8_t)a1 & 1) != 0 )
    {
      *a1 = v4;
      v3 = a1 + 1;
      --result;
    }
    memset32(v3, v5, result >> 2);
    v6 = &v3[4 * (result >> 2)];
    if ( (result & 3) != 0 )
      memset(v6, v4, result & 3);
  }
  return result;
}


//----- (001276AE) --------------------------------------------------------
void *MemCopyAligned_1276AE(void *result, void *a2, unsigned int a3)
{
  qmemcpy(result, a2, 4 * (a3 >> 2));
  return result;
}


//----- (001276BD) --------------------------------------------------------
void *MemCopyDwords_1276BD(void *result, void *a2, int a3)
{
  qmemcpy(result, a2, 4 * a3);
  return result;
}


//----- (001276F0) --------------------------------------------------------
// Bit test: returns bit number a2 of the bit-array at base a1 (0 or 1).
// Original asm used pusha/popa around the computation, so it stashed the
// result in a global (dword_1276EC) and reloaded it into eax after popa
// restored the registers. That global was purely a register-preservation
// artifact of the pusha/popa trick and is read nowhere else, so in C we
// simply return the bit directly. Hex-Rays had mis-modeled this as
// "dword_1276EC = bit; return 0;" — i.e. every caller's bit test was
// silently reading 0. Verified against Orion2.exe.asm (GetBit_1276F0).
int GetBit_1276F0(const uint8_t *a1, unsigned int a2)
{
  return (a1[a2 >> 3] >> (a2 & 7)) & 1;
}


//----- (00127712) --------------------------------------------------------
int SetBit_127712(uint8_t *a1, unsigned int a2)
{
  a1[a2 >> 3] |= 1 << (a2 & 7);
  return (int)(intptr_t)a1;   /* eax kept the address */
}


//----- (0012772A) --------------------------------------------------------
int ClearBit_12772A(uint8_t *a1, unsigned int a2)
{
  a1[a2 >> 3] &= ~(uint8_t)(1 << (a2 & 7));
  return (int)(intptr_t)a1;   /* eax kept the address */
}


//----- (00127776) --------------------------------------------------------
unsigned int MemClear_127776(_BYTE *a1, unsigned int result)
{
  void *v2; // edi

  if ( result )
  {
    v2 = a1;
    if ( ((uint8_t)a1 & 1) != 0 )
    {
      *a1 = 0;
      v2 = a1 + 1;
      --result;
    }
    memset(v2, 0, result);
  }
  return result;
}


//----- (0012779E) --------------------------------------------------------
_BYTE *MemCopy_12779E(_BYTE *result, _BYTE *a2, unsigned int a3)
{
  if ( ((uint8_t)a2 & 1) != 0 && ((uint8_t)result & 1) != 0 )
  {
    *result = *a2;
    qmemcpy(result + 1, a2 + 1, a3 - 1);
  }
  else
  {
    qmemcpy(result, a2, a3);
  }
  return result;
}


//----- (001277DE) --------------------------------------------------------
/* vlna 152: PROHOZENI a3 BAJTU mezi dvema buffery.

   asm (cseg01:001277DE) ma tri registrove argumenty - eax = prvni ukazatel,
   edx = druhy, ebx = pocet bajtu - a telo je
       lodsb / mov ah, [edi] / stosb / mov [esi-1], ah / loop
   tedy prosta vymena. Vetve navic jen zarovnavaji na slova a dvojslova,
   vysledek je stejny; `pusha` na zacatku znamena, ze se nic nevraci.

   IDA z obou UKAZATELU udelala jednu promennou `int64_t a1` (dolni pulka =
   eax, horni = edx) - trida poskozeni 10. Na x64 se dva ukazatele do 64 bitu
   nevejdou, takze funkce cetla a zapisovala na nesmyslne adresy a jediny
   volajici (sub_A0FA8) ji navic volal jen se dvema argumenty. */
void MemSwap_1277DE(void *a1, void *a2, unsigned int a3)
{
  uint8_t *p = (uint8_t *)a1;
  uint8_t *q = (uint8_t *)a2;
  unsigned int i;

  for ( i = 0; i < a3; ++i )
  {
    uint8_t t = p[i];
    p[i] = q[i];
    q[i] = t;
  }
}


