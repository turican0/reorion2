#include <stdarg.h>
#include "orion_common.h"

/* block copy, stream files (0x138CE0 - 0x13DFBF) */

//----- (00138CE0) --------------------------------------------------------
// PORT (vlna 21): kopie "a3 << 10" bajtu (kilobajty!) mezi obrazovymi
// buffery. DIAG: zalogovat prva volani a KAZDE volani s nulovym ukazatelem
// (hlaseno "result=0, a2=0xCD..."); nulove kopirovani preskocit misto padu
// 300KB memcpy na NULL - checkpoint prozradi volajiciho drive nez crash.
void *MemCopyKb_138CE0(void *result, void *a2, int a3)
{
  // PORT (wave 25r-6): this 300 KB block copy is what actually moves the
  // CLEARED offscreen buffer over the primary back buffer at the scene
  // change - in the original the background byte at (5,5) flips 0xFF -> 0x00
  // exactly here (dosbox `DUMPREGS cond=changed:0x452CC9:1` reports the write
  // at eip 0x35CCEA = the `rep movsd` inside this function, after blit 81).
  // Fill_128C32 only fills the OFFSCREEN surface; without this copy the clear
  // never becomes visible.
  {
    extern unsigned g_blitCount;
    static unsigned n = 0;
    ++n;
    if ( n <= 20 || (g_blitCount >= 79 && g_blitCount <= 84) )
    {
      PortDebug_Checkpoint("138CE0.n", (int)n);
      PortDebug_Checkpoint("138CE0.blit", (int)g_blitCount);
      PortDebug_Checkpoint("138CE0.a3_kb", a3);
      PortDebug_CheckpointPtr("138CE0.dst", result);
      PortDebug_CheckpointPtr("138CE0.src", a2);
    }
  }

  if ( !result || !a2 || a3 < 0 || a3 > 512 )
    return result; // NULL/garbage guard (no screen copy is negative or > 512 KB)
  qmemcpy(result, a2, a3 << 10);
  return result;
}


//----- (00138CEE) --------------------------------------------------------
int sub_138CEE(int a1, int a2, int a3, int a4)
{
  unsigned int v4; // eax
  unsigned int v5; // ebx
  int16_t *v6; // edi
  int16_t *v7; // esi
  _WORD *v8; // edi
  int16_t *v9; // edi
  _WORD *v10; // edi
  int16_t *v11; // edi
  _WORD *v12; // esi
  int16_t *v13; // esi
  int v15; // [esp-20h] [ebp-20h]

  // PORT (wave 25r-5): dirty-rect diagnostic. At blit 49 (MICRO PROSE ->
  // cinematic) the original ends up with the WHOLE screen copied from the
  // back buffer (background index 0 replacing the 255 left over from the
  // previous scene), while the port only copies the video rect - so the
  // spans marked here must differ. Logged with the blit sequence number so
  // the two sides line up.
  {
    extern unsigned g_blitCount;
    if ( g_blitCount >= 82 && g_blitCount <= 90 )
    {
      PortDebug_Checkpoint("138CEE.blit", (int)g_blitCount);
      PortDebug_Checkpoint("138CEE.x0", a1);
      PortDebug_Checkpoint("138CEE.y0", a2);
      PortDebug_Checkpoint("138CEE.x1", a3);
      PortDebug_Checkpoint("138CEE.y1", a4);
    }
  }

  v15 = a1;
  if ( a1 < 0 )
  {
    a1 = 0;
  }
  else if ( a1 > 639 )
  {
    a1 = 639;
  }
  if ( a2 < 0 )
  {
    a2 = 0;
  }
  else if ( a2 > 479 )
  {
    a2 = 479;
  }
  if ( a3 < 0 )
  {
    a3 = 0;
  }
  else if ( a3 > 639 )
  {
    a3 = 639;
  }
  if ( a4 < 0 )
  {
    a4 = 0;
  }
  else if ( a4 > 479 )
  {
    a4 = 479;
  }
  v4 = (unsigned int)a1 >> 2;
  v5 = (unsigned int)a3 >> 2;
  v6 = (int16_t *)(dword_1BB908 + 4 * a2);
  v7 = (int16_t *)(dword_1BB8C0 + 4 * a2);
  if ( (_WORD)dword_1BBA28 == 2 )
  {
    while ( a2 <= a4 )
    {
      ++a2;
      if ( *v6 == -1 )
      {
        *v6 = v4;
        v8 = v6 + 1;
        *v8 = v5;
        v6 = v8 + 1;
      }
      else
      {
        if ( *v6 >= (int16_t)v4 )
          *v6 = v4;
        v9 = v6 + 1;
        if ( *v9 <= (int16_t)v5 )
          *v9 = v5;
        v6 = v9 + 1;
      }
    }
  }
  else
  {
    while ( a2 <= a4 )
    {
      ++a2;
      if ( *v6 == -1 )
      {
        *v6 = v4;
        v10 = v6 + 1;
        *v10 = v5;
        v6 = v10 + 1;
      }
      else
      {
        if ( *v6 >= (int16_t)v4 )
          *v6 = v4;
        v11 = v6 + 1;
        if ( *v11 <= (int16_t)v5 )
          *v11 = v5;
        v6 = v11 + 1;
      }
      if ( *v7 == -1 )
      {
        *v7 = v4;
        v12 = v7 + 1;
        *v12 = v5;
        v7 = v12 + 1;
      }
      else
      {
        if ( *v7 >= (int16_t)v4 )
          *v7 = v4;
        v13 = v7 + 1;
        if ( *v13 <= (int16_t)v5 )
          *v13 = v5;
        v7 = v13 + 1;
      }
    }
  }
  return v15;
}
// 1BB8C0: using guessed type int dword_1BB8C0;
// 1BB908: using guessed type int dword_1BB908;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00138F3B) --------------------------------------------------------
int sub_138F3B(int a1, int a2, int (*a3)(_DWORD, _DWORD, _DWORD, _DWORD), int a4)
{
  dword_1BD150 = a1;
  if ( a1 )
  {
    if ( a1 == 1 || a1 == 2 )
      return sub_13CC5B(a4, a3, (int)a3, a4);
    else
      return 0;
  }
  else if ( dword_18464C )
  {
    return 1;
  }
  else
  {
    /* asm: int     2Fh; - Multiplex - Novell NetWare - LOW-LEVEL API (IPX) INSTALLATION CHECK - DOS/BIOS level, not needed in the port (wave 184) */;
    return 0;
  }
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 18464C: using guessed type int dword_18464C;
// 184650: using guessed type int dword_184650;
// 1BD150: using guessed type int dword_1BD150;


//----- (00139062) --------------------------------------------------------
int sub_139062()
{
  int result=0; // eax

  if ( dword_1BD150 )
  {
    if ( dword_1BD150 == 1 || dword_1BD150 == 2 )
      return sub_13CCC5();
  }
  else if ( dword_18464C )
  {
    result = sub_14DF7A();
    dword_18464C = 0;
  }
  return result;
}
// 18464C: using guessed type int dword_18464C;
// 1BD150: using guessed type int dword_1BD150;


//----- (001390BB) --------------------------------------------------------
void sub_1390BB(int a1, int a2, int a3)
{
  if ( !dword_18466C )
  {
    dword_18466C = 1;
    if ( dword_1BD150 )
    {
      if ( dword_1BD150 == 1 || dword_1BD150 == 2 )
        sub_14EDD9(a1, a2, a3);
    }
    else if ( dword_18464C )
    {
      sub_14E02A(a1, a2, a3);
    }
    dword_18466C = 0;
  }
}
// 18464C: using guessed type int dword_18464C;
// 18466C: using guessed type int dword_18466C;
// 1BD150: using guessed type int dword_1BD150;


//----- (00139127) --------------------------------------------------------
int sub_139127()
{
  return dword_1849A0;
}
// 1849A0: using guessed type int dword_1849A0;


//----- (00139153) --------------------------------------------------------
int sub_139153(int a1, int a2, int a3, unsigned int a4)
{
  if ( dword_1BD150 )
  {
    if ( dword_1BD150 == 1 || dword_1BD150 == 2 )
    {
      sub_14EA6E(a1, a2, a3, a4);
      return 1;
    }
    else
    {
      return 0;
    }
  }
  else if ( dword_18464C )
  {
    while ( dword_1849A0 )
      sub_1390BB(a1, a2, a3);
    sub_14E069(a3, a4, a1, 101, 2, a2);
    return 1;
  }
  else
  {
    return 0;
  }
}
// 139153: could not find valid save-restore pair for ebx
// 18464C: using guessed type int dword_18464C;
// 1849A0: using guessed type int dword_1849A0;
// 1BD150: using guessed type int dword_1BD150;


//----- (00139294) --------------------------------------------------------
int sub_139294(_BYTE *a1)
{
  int v3; // [esp+4h] [ebp-Ch]
  int v4; // [esp+8h] [ebp-8h]

  v3 = 0;
  v4 = dword_1C40EA;
  if ( dword_1BD150 )
  {
    if ( dword_1BD150 == 1 || dword_1BD150 == 2 )
    {
      if ( a1 )
      {
        *a1 = word_189708;
        a1[1] = byte_1BF38C;
      }
      return 2;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    while ( v4 )
    {
      if ( !strcmp(v4 + 2, &byte_184654) )
      {
        if ( a1 )
          a1[v3] = *(_BYTE *)v4;
        ++v3;
      }
      v4 = *(_DWORD *)(v4 + 30);
    }
    return v3;
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 189708: using guessed type int16_t word_189708;
// 1BD150: using guessed type int dword_1BD150;
// 1BF38C: using guessed type char byte_1BF38C;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (00139358) --------------------------------------------------------
void sub_139358()
{
  word_189708 = 2;
  byte_1BF38C = 1;
}
// 189708: using guessed type int16_t word_189708;
// 1BF38C: using guessed type char byte_1BF38C;


//----- (00139387) --------------------------------------------------------
void sub_139387()
{
  word_189708 = 1;
  byte_1BF38C = 2;
}
// 189708: using guessed type int16_t word_189708;
// 1BF38C: using guessed type char byte_1BF38C;


//----- (00139447) --------------------------------------------------------
int sub_139447()
{
  return (uint16_t)word_189708;
}
// 189708: using guessed type int16_t word_189708;


//----- (00139476) --------------------------------------------------------
int sub_139476()
{
  char v1; // [esp+0h] [ebp-2Ch]
  _BYTE v2[28]; // [esp+4h] [ebp-28h] BYREF   /* wave 183: grown to the stack slot (was [20]) */
  int i; // [esp+18h] [ebp-14h]
  int j; // [esp+1Ch] [ebp-10h]
  int v5; // [esp+20h] [ebp-Ch]
  int v6; // [esp+24h] [ebp-8h]
  int v7; // [esp+28h] [ebp-4h]

  v6 = dword_1C40EA;
  dword_184668 = 0;
  while ( v6 )
  {
    v5 = 0;
    for ( i = 0; i < dword_184668; ++i )
    {
      if ( !strcmp(&byte_1BD0A0[11 * i], v6 + 2) )
      {
        v5 = 1;
        byte_1BD0AA[11 * i] = *(_BYTE *)(v6 + 1);
      }
    }
    if ( !v5 && strcmp(byte_138F31, v6 + 2) && (*(_BYTE *)(v6 + 1) & 1) != 0 )
    {
      strcpy(&byte_1BD0A0[11 * dword_184668], v6 + 2);
      byte_1BD0AA[11 * dword_184668++] = *(_BYTE *)(v6 + 1);
    }
    v6 = *(_DWORD *)(v6 + 30);
  }
  for ( i = 0; i < dword_184668; ++i )
  {
    for ( j = i + 1; j < dword_184668; ++j )
    {
      if ( stricmp(&byte_1BD0A0[11 * i], &byte_1BD0A0[11 * j]) > 0 )
      {
        strcpy(v2, &byte_1BD0A0[11 * i]);
        v1 = byte_1BD0AA[11 * i];
        strcpy(&byte_1BD0A0[11 * i], &byte_1BD0A0[11 * j]);
        byte_1BD0AA[11 * i] = byte_1BD0AA[11 * j];
        strcpy(&byte_1BD0A0[11 * j], v2);
        byte_1BD0AA[11 * j] = v1;
      }
    }
  }
  v7 = dword_184668;
  return dword_184668;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184668: using guessed type int dword_184668;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (00139659) --------------------------------------------------------
int sub_139659()
{
  sub_139476();
  return dword_184668;
}
// 184668: using guessed type int dword_184668;


//----- (0013968A) --------------------------------------------------------
char *sub_13968A(int a1)
{
  sub_139476();
  if ( a1 >= 0 && a1 < dword_184668 )
    return &byte_1BD0A0[11 * a1];
  byte_1BD0A0[11 * dword_184668] = 0;
  return &byte_1BD0A0[11 * dword_184668];
}
// 184668: using guessed type int dword_184668;


//----- (0013974F) --------------------------------------------------------
int sub_13974F(int a1)
{
  int i; // [esp+Ch] [ebp-Ch]
  uint8_t *v4; // [esp+10h] [ebp-8h]

  v4 = (uint8_t *)dword_1C40EA;
  sub_139476();
  for ( i = 0; ; ++i )
  {
    if ( i >= dword_184668 )
      return 0;
    if ( !strcmp(a1, &byte_1BD0A0[11 * i]) )
      break;
  }
  if ( (byte_1BD0AA[11 * i] & 1) == 0 )
    return 0;
  while ( v4 )
  {
    if ( *v4 == word_189708 )
      strcpy(v4 + 2, a1);
    v4 = *(uint8_t **)(v4 + 30);
  }
  strcpy(&byte_184654, a1);
  return 1;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 184668: using guessed type int dword_184668;
// 189708: using guessed type int16_t word_189708;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (0013982D) --------------------------------------------------------
int sub_13982D(int a1, int a2, int a3, int a4, int a5)
{
  int i; // [esp+10h] [ebp-Ch]
  uint8_t *v7; // [esp+14h] [ebp-8h]

  v7 = (uint8_t *)dword_1C40EA;
  sub_139476();
  for ( i = 0; i < dword_184668; ++i )
  {
    if ( !strcmp(a2, &byte_1BD0A0[11 * i]) )
      return 0;
  }
  strcpy(&byte_184654, a2);
  while ( v7 )
  {
    if ( *v7 == word_189708 )
      strcpy(v7 + 2, a2);
    v7 = *(uint8_t **)(v7 + 30);
  }
  return 1;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 184668: using guessed type int dword_184668;
// 189708: using guessed type int16_t word_189708;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (0013998F) --------------------------------------------------------
void sub_13998F(int a1, int a2)
{
  if ( !byte_184654 )
    exit(1);
  if ( (dword_184650 & 1) != 0 )
    ++dword_184650;
}
// 184650: using guessed type int dword_184650;
// 184654: using guessed type char byte_184654;


//----- (00139AF3) --------------------------------------------------------
int sub_139AF3(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int16_t v6; // [esp+10h] [ebp-28h]
  int i; // [esp+14h] [ebp-24h]
  int16_t v8; // [esp+1Ch] [ebp-1Ch]

  if ( a3 > 512 )
    ExitWithMessage_126487(aTooManyColorsT, a2);
  if ( a4 > 256 )
    ExitWithMessage_126487(aTooManyColorsT_0, a2);
  sub_13A7CC(a1, a3);
  while ( (uint16_t)dword_1BEB54 < a4 )
  {
    v6 = sub_13A84F();
    if ( v6 == -1 )
      break;
    v8 = sub_13A711(v6);
    sub_13A4A9(
      a1,
      (int)&word_1BDF54[dword_1BD352[3 * v6] >> 16],
      word_1BD356[6 * v6] - HIWORD(dword_1BD352[3 * v6]) + 1,
      v8);
    sub_139D7E(a1, v6, v8);
  }
  for ( i = 0; (int16_t)i < (int)(uint16_t)dword_1BEB54; ++i )
  {
    *(_BYTE *)(a1 + 4 * ((int16_t)i + a2)) = 1;
    *(_BYTE *)(a1 + 4 * ((int16_t)i + a2) + 1) = ((uint8_t)byte_1BD35A[12 * (int16_t)i]
                                                + (uint8_t)byte_1BD35B[12 * (int16_t)i])
                                               / 2;
    *(_BYTE *)(a1 + 4 * (a2 + (int16_t)i) + 2) = ((uint8_t)byte_1BD35D[12 * (int16_t)i]
                                                + (uint8_t)byte_1BD35C[12 * (int16_t)i])
                                               / 2;
    *(_BYTE *)(a1 + 4 * ((int16_t)i + a2) + 3) = ((uint8_t)byte_1BD35E[12 * (int16_t)i]
                                                + (uint8_t)byte_1BD35F[12 * (int16_t)i])
                                               / 2;
  }
  while ( 1 )
  {
    result = i;
    if ( (int16_t)i >= a4 )
      break;
    *(_BYTE *)(a1 + 4 * ((int16_t)i + a2)) = 1;
    *(_BYTE *)(a1 + 4 * (a2 + (int16_t)i) + 1) = *(_BYTE *)(a1 + 4 * ((int16_t)i + a2) - 3);
    *(_BYTE *)(a1 + 4 * ((int16_t)i + a2) + 2) = *(_BYTE *)(a1 + 4 * ((int16_t)i + a2) - 2);
    *(_BYTE *)(a1 + 4 * (a2 + (int16_t)i) + 3) = *(_BYTE *)(4 * ((int16_t)i + a2) + a1 - 1);
    ++i;
  }
  return result;
}
// 1BD352: using guessed type int dword_1BD352[];
// 1BD356: using guessed type int16_t word_1BD356[];
// 1BDF54: using guessed type int16_t word_1BDF54[];
// 1BEB54: using guessed type int dword_1BEB54;


//----- (00139D7E) --------------------------------------------------------
int sub_139D7E(int a1, int a2, unsigned int a3)
{
  int result; // eax
  int v5; // [esp+8h] [ebp-24h]
  int n; // [esp+8h] [ebp-24h]
  uint16_t v7; // [esp+14h] [ebp-18h]
  uint16_t k; // [esp+18h] [ebp-14h]
  uint16_t i; // [esp+18h] [ebp-14h]
  uint16_t j; // [esp+18h] [ebp-14h]
  uint16_t m; // [esp+18h] [ebp-14h]
  uint8_t v12; // [esp+24h] [ebp-8h]
  uint8_t v13; // [esp+24h] [ebp-8h]
  uint8_t v14; // [esp+24h] [ebp-8h]
  uint8_t v15; // [esp+28h] [ebp-4h]
  uint8_t v16; // [esp+28h] [ebp-4h]
  uint8_t v17; // [esp+28h] [ebp-4h]

  if ( a3 )
  {
    if ( a3 <= 1u )
    {
      for ( i = HIWORD(dword_1BD352[3 * a2]); i <= *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16; ++i )
      {
        if ( i == dword_1BD352[3 * a2] >> 16 )
        {
          byte_1BD154[i] = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF56[i] + 2)
                         - *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[i] + 2);
        }
        else if ( i == *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16 )
        {
          byte_1BD154[i] = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[i] + 2)
                         - *(_BYTE *)(4 * (uint16_t)word_1BDF52[i] + a1 + 2);
        }
        else
        {
          v13 = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[i] + 2)
              - *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF52[i] + 2);
          v16 = *(_BYTE *)(4 * (uint16_t)word_1BDF56[i] + a1 + 2)
              - *(_BYTE *)(4 * (uint16_t)word_1BDF54[i] + a1 + 2);
          if ( v13 < v16 )
            byte_1BD154[i] = v16;
          else
            byte_1BD154[i] = v13;
        }
        if ( !byte_1BD154[i] )
          byte_1BD154[i] = 1;
      }
    }
    else if ( a3 == 2 )
    {
      for ( j = HIWORD(dword_1BD352[3 * a2]); j <= *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16; ++j )
      {
        if ( j == dword_1BD352[3 * a2] >> 16 )
        {
          byte_1BD154[j] = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF56[j] + 3)
                         - *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[j] + 3);
        }
        else if ( j == *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16 )
        {
          byte_1BD154[j] = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[j] + 3)
                         - *(_BYTE *)(4 * (uint16_t)word_1BDF52[j] + a1 + 3);
        }
        else
        {
          v14 = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[j] + 3)
              - *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF52[j] + 3);
          v17 = *(_BYTE *)(4 * (uint16_t)word_1BDF56[j] + a1 + 3)
              - *(_BYTE *)(4 * (uint16_t)word_1BDF54[j] + a1 + 3);
          if ( v14 < v17 )
            byte_1BD154[j] = v17;
          else
            byte_1BD154[j] = v14;
        }
        if ( !byte_1BD154[j] )
          byte_1BD154[j] = 1;
      }
    }
  }
  else
  {
    for ( k = HIWORD(dword_1BD352[3 * a2]); k <= *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16; ++k )
    {
      if ( k == dword_1BD352[3 * a2] >> 16 )
      {
        byte_1BD154[k] = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF56[k] + 1)
                       - *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[k] + 1);
      }
      else if ( k == *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16 )
      {
        byte_1BD154[k] = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[k] + 1)
                       - *(_BYTE *)(4 * (uint16_t)word_1BDF52[k] + a1 + 1);
      }
      else
      {
        v12 = *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF54[k] + 1)
            - *(_BYTE *)(a1 + 4 * (uint16_t)word_1BDF52[k] + 1);
        v15 = *(_BYTE *)(4 * (uint16_t)word_1BDF56[k] + a1 + 1)
            - *(_BYTE *)(4 * (uint16_t)word_1BDF54[k] + a1 + 1);
        if ( v12 < v15 )
          byte_1BD154[k] = v15;
        else
          byte_1BD154[k] = v12;
      }
      if ( !byte_1BD154[k] )
        byte_1BD154[k] = 1;
    }
  }
  v5 = 0;
  for ( m = HIWORD(dword_1BD352[3 * a2]); m <= *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16; ++m )
    v5 += (uint8_t)byte_1BD154[m];
  v7 = HIWORD(dword_1BD352[3 * a2]);
  for ( n = v5 / 2 - (uint8_t)byte_1BD154[v7];
        n > 0 && v7 < *(int *)((char *)&dword_1BD352[3 * a2] + 2) >> 16;
        n -= (uint8_t)byte_1BD154[v7] )
  {
    ++v7;
  }
  HIWORD(dword_1BD352[3 * (uint16_t)dword_1BEB54]) = v7 + 1;
  word_1BD356[6 * (uint16_t)dword_1BEB54] = word_1BD356[6 * a2];
  word_1BD358[6 * (uint16_t)dword_1BEB54] = word_1BD358[6 * a2] + 1;
  word_1BD356[6 * a2] = v7;
  ++word_1BD358[6 * a2];
  sub_13A993((int)&dword_1BD352[3 * a2] + 2, a1);
  result = sub_13A993((int)&dword_1BD352[3 * (uint16_t)dword_1BEB54] + 2, a1);
  LOWORD(dword_1BEB54) = dword_1BEB54 + 1;
  return result;
}
// 1BD352: using guessed type int dword_1BD352[];
// 1BD356: using guessed type int16_t word_1BD356[];
// 1BD358: using guessed type int16_t word_1BD358[];
// 1BDF52: using guessed type int16_t word_1BDF52[];
// 1BDF54: using guessed type int16_t word_1BDF54[];
// 1BDF56: using guessed type int16_t word_1BDF56[511];
// 1BEB54: using guessed type int dword_1BEB54;


//----- (0013A4A9) --------------------------------------------------------
int sub_13A4A9(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int n; // [esp+14h] [ebp-Ch]
  int i; // [esp+14h] [ebp-Ch]
  int k; // [esp+14h] [ebp-Ch]
  int16_t ii; // [esp+18h] [ebp-8h]
  int16_t j; // [esp+18h] [ebp-8h]
  int16_t m; // [esp+18h] [ebp-8h]
  int16_t v12; // [esp+1Ch] [ebp-4h]
  int16_t v13; // [esp+1Ch] [ebp-4h]
  int16_t v14; // [esp+1Ch] [ebp-4h]

  result = a4;
  if ( (_WORD)a4 )
  {
    if ( (uint16_t)a4 <= 1u )
    {
      v13 = 1;
      for ( i = 0; ; ++i )
      {
        result = i;
        if ( (int16_t)i >= a3 )
          break;
        result = v13;
        if ( v13 != 1 )
          break;
        v13 = 0;
        for ( j = 0; j < a3 - 1; ++j )
        {
          if ( *(_BYTE *)(a1 + 4 * *(int16_t *)(a2 + 2 * j) + 2) > *(_BYTE *)(4 * (*(int *)(a2 + 2 * j) >> 16) + a1 + 2) )
          {
            SwapWord_133111((int16_t *)(a2 + 2 * j), (int16_t *)(2 * j + 2 + a2));
            v13 = 1;
          }
        }
      }
    }
    else if ( (_WORD)a4 == 2 )
    {
      v14 = 1;
      for ( k = 0; ; ++k )
      {
        result = k;
        if ( (int16_t)k >= a3 )
          break;
        result = v14;
        if ( v14 != 1 )
          break;
        v14 = 0;
        for ( m = 0; m < a3 - 1; ++m )
        {
          if ( *(_BYTE *)(a1 + 4 * *(int16_t *)(a2 + 2 * m) + 3) > *(_BYTE *)(4 * (*(int *)(a2 + 2 * m) >> 16) + a1 + 3) )
          {
            SwapWord_133111((int16_t *)(a2 + 2 * m), (int16_t *)(2 * m + 2 + a2));
            v14 = 1;
          }
        }
      }
    }
  }
  else
  {
    v12 = 1;
    for ( n = 0; ; ++n )
    {
      result = n;
      if ( (int16_t)n >= a3 )
        break;
      result = v12;
      if ( v12 != 1 )
        break;
      v12 = 0;
      for ( ii = 0; ii < a3 - 1; ++ii )
      {
        if ( *(_BYTE *)(a1 + 4 * *(int16_t *)(a2 + 2 * ii) + 1) > *(_BYTE *)(4 * (*(int *)(a2 + 2 * ii) >> 16) + a1 + 1) )
        {
          SwapWord_133111((int16_t *)(a2 + 2 * ii), (int16_t *)(2 * ii + 2 + a2));
          v12 = 1;
        }
      }
    }
  }
  return result;
}


//----- (0013A711) --------------------------------------------------------
int sub_13A711( int a1)
{
  uint8_t v3; // [esp+8h] [ebp-Ch]
  uint8_t v4; // [esp+Ch] [ebp-8h]
  uint8_t v5; // [esp+10h] [ebp-4h]

  v3 = byte_1BD35B[12 * a1] - byte_1BD35A[12 * a1];
  v4 = byte_1BD35F[12 * a1] - byte_1BD35E[12 * a1];
  v5 = byte_1BD35D[12 * a1] - byte_1BD35C[12 * a1];
  if ( v3 >= v5 && v3 >= v4 )
    return 0;
  if ( v5 >= v3 && v5 >= v4 )
    return 1;
  return 2;
}


//----- (0013A7CC) --------------------------------------------------------
int sub_13A7CC(int a1, int a2)
{
  int result; // eax
  int16_t i; // [esp+8h] [ebp-4h]

  for ( i = 0; i < a2; ++i )
    word_1BDF54[i] = i;
  HIWORD(dword_1BD352[0]) = 0;
  word_1BD356[0] = a2 - 1;
  word_1BD358[0] = 0;
  result = sub_13A993((int)dword_1BD352 + 2, a1);
  LOWORD(dword_1BEB54) = 1;
  return result;
}
// 1BD352: using guessed type int dword_1BD352[];
// 1BD356: using guessed type int16_t word_1BD356[];
// 1BD358: using guessed type int16_t word_1BD358[];
// 1BDF54: using guessed type int16_t word_1BDF54[];
// 1BEB54: using guessed type int dword_1BEB54;


//----- (0013A84F) --------------------------------------------------------
int sub_13A84F()
{
  int i; // [esp+4h] [ebp-1Ch]
  int v2; // [esp+8h] [ebp-18h]
  int16_t v3; // [esp+Ch] [ebp-14h]
  uint8_t v4; // [esp+14h] [ebp-Ch]
  uint8_t v5; // [esp+18h] [ebp-8h]
  uint8_t v6; // [esp+1Ch] [ebp-4h]

  v2 = -1;
  v3 = 0;
  for ( i = 0; (int16_t)i < (int)(uint16_t)dword_1BEB54; ++i )
  {
    if ( HIWORD(dword_1BD352[3 * (int16_t)i]) != word_1BD356[6 * (int16_t)i] && word_1BD358[6 * (int16_t)i] < 30000 )
    {
      v6 = byte_1BD35B[12 * (int16_t)i] - byte_1BD35A[12 * (int16_t)i];
      v5 = byte_1BD35F[12 * (int16_t)i] - byte_1BD35E[12 * (int16_t)i];
      v4 = byte_1BD35D[12 * (int16_t)i] - byte_1BD35C[12 * (int16_t)i];
      if ( v6 > v3 )
      {
        v3 = v6;
        v2 = i;
      }
      if ( v4 > v3 )
      {
        v3 = v4;
        v2 = i;
      }
      if ( v5 > v3 )
      {
        v3 = v5;
        v2 = i;
      }
    }
  }
  return v2;
}
// 1BD352: using guessed type int dword_1BD352[];
// 1BD356: using guessed type int16_t word_1BD356[];
// 1BD358: using guessed type int16_t word_1BD358[];
// 1BEB54: using guessed type int dword_1BEB54;


//----- (0013A993) --------------------------------------------------------
int sub_13A993(int a1, int a2)
{
  int result; // eax
  int v3; // [esp+0h] [ebp-1Ch]
  int i; // [esp+8h] [ebp-14h]
  int16_t v5; // [esp+Ch] [ebp-10h]
  uint8_t v6; // [esp+10h] [ebp-Ch]
  uint8_t v7; // [esp+14h] [ebp-8h]
  uint8_t v8; // [esp+18h] [ebp-4h]

  v3 = a1;
  *(_BYTE *)(a1 + 6) = -1;
  *(_BYTE *)(a1 + 7) = 0;
  *(_BYTE *)(a1 + 8) = -1;
  *(_BYTE *)(a1 + 9) = 0;
  *(_BYTE *)(a1 + 10) = -1;
  *(_BYTE *)(a1 + 11) = 0;
  LOWORD(a1) = *(_WORD *)a1;
  for ( i = a1; ; ++i )
  {
    result = i;
    if ( (int16_t)i > *(int16_t *)(v3 + 2) )
      break;
    v5 = word_1BDF54[(int16_t)i];
    v7 = *(_BYTE *)(a2 + 4 * v5 + 1);
    if ( v7 < *(_BYTE *)(v3 + 6) )
      *(_BYTE *)(v3 + 6) = v7;
    if ( v7 > *(_BYTE *)(v3 + 7) )
      *(_BYTE *)(v3 + 7) = v7;
    v8 = *(_BYTE *)(a2 + 4 * v5 + 2);
    if ( v8 < *(_BYTE *)(v3 + 8) )
      *(_BYTE *)(v3 + 8) = v8;
    if ( v8 > *(_BYTE *)(v3 + 9) )
      *(_BYTE *)(v3 + 9) = v8;
    v6 = *(_BYTE *)(a2 + 4 * v5 + 3);
    if ( v6 < *(_BYTE *)(v3 + 10) )
      *(_BYTE *)(v3 + 10) = v6;
    if ( v6 > *(_BYTE *)(v3 + 11) )
      *(_BYTE *)(v3 + 11) = v6;
  }
  return result;
}
// 1BDF54: using guessed type int16_t word_1BDF54[];


//----- (0013AAC1) --------------------------------------------------------
void sub_13AAC1()
{
  HIWORD(dword_1BEB54) = 0;
}
// 1BEB54: using guessed type int dword_1BEB54;


//----- (0013AAE9) --------------------------------------------------------
int sub_13AAE9(int a1, int a2)
{
  int result; // eax
  int v3; // edx
  int v4; // [esp+4h] [ebp-Ch]
  int i; // [esp+8h] [ebp-8h]

  curFlic_1BC2A8 = a1;
  if ( (*(_BYTE *)(a1 + 11) & 0x10) == 0 )
    ExitWithMessage_126487(aPaletteReducti, a2);
  dword_1BC2A4 = 4 * (*(int *)(curFlic_1BC2A8 + 4) >> 16) + curFlic_1BC2A8 + 16;
  v4 = dword_1BC2A4 + 4;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= *(int16_t *)(dword_1BC2A4 + 2) )
      break;
    byte_1BE355[4 * (dword_1BEB54 >> 16)] = *(_BYTE *)(v4 + (int16_t)(4 * i) + 1);
    byte_1BE356[4 * (dword_1BEB54 >> 16)] = *(_BYTE *)(v4 + (int16_t)(4 * i) + 2);
    v3 = 4 * (dword_1BEB54 >> 16);
    byte_1BE357[v3] = *(_BYTE *)(v4 + (int16_t)(4 * i) + 3);
    ++HIWORD(dword_1BEB54);
    if ( dword_1BEB54 >> 16 >= 512 )
      ExitWithMessage_126487(aTooManyColorsT_1, v3);
  }
  return result;
}
// 1BC2A4: using guessed type int dword_1BC2A4;
// 1BC2A8: using guessed type int curFlic_1BC2A8;
// 1BEB54: using guessed type int dword_1BEB54;


//----- (0013AC01) --------------------------------------------------------
int sub_13AC01( int a1, int a2)
{
  int result; // eax
  int i; // [esp+8h] [ebp-4h]

  if ( SHIWORD(dword_1BEB54) > a2 )
    sub_139AF3((int)&unk_1BE354, 0, SHIWORD(dword_1BEB54), a2);
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= a2 )
      break;
    byte_1BB358[4 * (int16_t)i + 4 * a1] = 1;
    byte_1BB359[4 * (int16_t)i + 4 * a1] = byte_1BE355[4 * (int16_t)i];
    byte_1BB35A[4 * (int16_t)i + 4 * a1] = byte_1BE356[4 * (int16_t)i];
    byte_1BB35B[4 * (int16_t)i + 4 * a1] = byte_1BE357[4 * (int16_t)i];
  }
  return result;
}
// 1BEB54: using guessed type int dword_1BEB54;


//----- (0013AD33) --------------------------------------------------------
int OpenStreamFile_13AD33_131(int16_t *a1, int a2)
{
  int result; // eax
  int i; // [esp+8h] [ebp-8h]
  _DWORD *v5; // [esp+Ch] [ebp-4h]

  memset(a1, 0, 4172);
  *((_DWORD *)a1 + 2) = fopen(a2, aRB);
  result = (int)a1;
  if ( *((_DWORD *)a1 + 2) )
  {
    fread(a1, 8, 1, *((_DWORD *)a1 + 2));
    if ( (uint16_t)a1[1] == 65197 )
    {
      fread(a1 + 1026, 510, 4, *((_DWORD *)a1 + 2));
      v5 = a1 + 1028;
      *((_DWORD *)a1 + 3) = *((_DWORD *)a1 + 513);
      for ( i = 1; *a1 + 1 > i; ++i )
      {
        *(_DWORD *)&a1[4 * i + 6] = *v5;
        *(_DWORD *)&a1[4 * i + 4] = *v5++ - *(_DWORD *)&a1[4 * i + 2];
      }
      return strcpy(a1 + 2046, a2);
    }
    else
    {
      fclose(*((_DWORD *)a1 + 2));
      result = (int)a1;
      *((_DWORD *)a1 + 2) = 0;
    }
  }
  return result;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);


//----- (0013AE74) --------------------------------------------------------
int CloseStreamFile_13AE74(int a1)
{
  if ( *(_DWORD *)(a1 + 8) )
    fclose(*(_DWORD *)(a1 + 8));
  return memset(a1, 0, 4172);
}
// 12697A: using guessed type int fclose(_DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (0013AEBB) --------------------------------------------------------
int sub_13AEBB(int result, int a2, int a3)
{
  int v3; // edx
  char v4[40]; // [esp+0h] [ebp-34h] BYREF
  int16_t *v5; // [esp+28h] [ebp-Ch]
  int v6; // [esp+2Ch] [ebp-8h]
  int v7; // [esp+30h] [ebp-4h]

  v5 = (int16_t *)result;
  v7 = a2;
  v6 = a3;
  if ( result )
  {
    result = (int)v5;
    if ( *((_DWORD *)v5 + 2) )
    {
      v3 = v7 + 1;
      if ( v7 + 1 > *v5 )
      {
        sprintf(v4, "ERROR: Play_Sound(%d)", v7);
        ExitWithMessage_126487(v4, 0);   /* 13AF12: eax only */
      }
      fseek(*((_DWORD *)v5 + 2), *(_DWORD *)&v5[4 * v7 + 6], SEEK_SET);   /* 13AF17: edx = [v5 + 8*n + 0Ch], ebx = 0 */
      return fread(v6, *(_DWORD *)&v5[4 * v7 + 8], 1, *((_DWORD *)v5 + 2));
    }
  }
  return result;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (0013AFD2) --------------------------------------------------------
int sub_13AFD2(int a1, int a2)
{
  return *(_DWORD *)(a1 + 8 * a2 + 16);
}


//----- (0013B009) --------------------------------------------------------
int sub_13B009(int a1, int a2)
{
  return *(_DWORD *)(a1 + 8 * a2 + 12);
}


//----- (0013B9BD) --------------------------------------------------------
int sub_13B9BD(int a1, int a2)
{
  int v2; // edx
  int result; // eax
  int v5; // [esp+4h] [ebp-10h]
  int v6; // [esp+10h] [ebp-4h]

  v5 = a2 + 12;
  dword_1BF35C = a2 + 24;
  dword_1BF358 = a1;
  v2 = a2 + 24;
  if ( v2 > *(_DWORD *)(a1 - 12 + 4) )
    ExitWithMessage_126487(aDriveSwapReqdT, v2);
  if ( GetFreeDiskSpace_111763() < dword_1BF35C )
    ExitWithMessage_126487(aInsufficientDi, v2);
  v6 = fopen(aTempTmp, aWb_6);
  if ( !v6 )
    ExitWithMessage_126487(aErrorInSwapFil, (int)aWb_6);
  fwrite(a1 - 12, dword_1BF35C, 1, v6);
  fclose(v6);
  result = v5;
  *(_DWORD *)(a1 - 12 + 4) = v5;
  return result;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 1BF358: using guessed type int dword_1BF358;
// 1BF35C: using guessed type int dword_1BF35C;


//----- (0013BA86) --------------------------------------------------------
int sub_13BA86()
{
  int v1; // [esp+4h] [ebp-Ch]
  int v2; // [esp+Ch] [ebp-4h]

  v1 = dword_1BF358;
  v2 = fopen(aTempTmp, aRb_6);
  if ( !v2 )
    ExitWithMessage_126487(aErrorInSwapFil, (int)aRb_6);
  fread(v1 - 12, dword_1BF35C, 1, v2);
  return fclose(v2);
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 1BF358: using guessed type int dword_1BF358;
// 1BF35C: using guessed type int dword_1BF35C;


//----- (0013BAFB) --------------------------------------------------------
int sub_13BAFB( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10,
        int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19)
{
  int64_t v19; // rax
  int16_t v23; // [esp+10h] [ebp-40h]
  int16_t v24; // [esp+14h] [ebp-3Ch]
  char v25; // [esp+18h] [ebp-38h]
  int16_t v26; // [esp+1Ch] [ebp-34h]
  int16_t v27; // [esp+20h] [ebp-30h]
  int v28 = 0; // [esp+24h] [ebp-2Ch]
  int16_t v29; // [esp+48h] [ebp-8h]
  int16_t v30; // [esp+4Ch] [ebp-4h]

  if ( a10 == 1 )
  {
    v25 = a5 + 1;
    LOBYTE(v26) = a5;
    if ( a12 == 1 )
    {
      v25 = a5 + 4;
      v26 = a5 + 1;
      if ( (int16_t)(a5 + 4) > a6 )
        v25 = a6;
      if ( v26 > a6 )
        LOBYTE(v26) = a6;
    }
    PutPixel_12972D(a3, a4, a5 + a16);
    PutPixel_12972D(a3, a4 - 1, v25);
    PutPixel_12972D(a3, a4 + 1, v25);
    PutPixel_12972D(a3 - 1, a4, v25);
    PutPixel_12972D(a3 + 1, a4, v25);
    PutPixel_12972D(a3 - 1, a4 - 1, v26);
    PutPixel_12972D(a3 - 1, a4 + 1, v26);
    PutPixel_12972D(a3 + 1, a4 - 1, v26);
    PutPixel_12972D(a3 + 1, a4 + 1, v26);
    if ( !a13 )
    {
      PutPixel_12972D(a1, a2, a5 + a16);
      PutPixel_12972D(a1, a2 - 1, v25);
      PutPixel_12972D(a1, a2 + 1, v25);
      PutPixel_12972D(a1 - 1, a2, v25);
      PutPixel_12972D(a1 + 1, a2, v25);
      PutPixel_12972D(a1 - 1, a2 - 1, v26);
      PutPixel_12972D(a1 - 1, a2 + 1, v26);
      PutPixel_12972D(a1 + 1, a2 - 1, v26);
      PutPixel_12972D(a1 + 1, a2 + 1, v26);
    }
  }
  /* 13BCDB: edx = |a3 - a1|, eax = |a4 - a2| (words), `cmp edx, eax / jle` - Hex-Rays dropped the first abs */
  {
    int dx13B = (int16_t)a3 - (int16_t)a1, dy13B = (int16_t)a4 - (int16_t)a2;
    if ( dx13B < 0 ) dx13B = -dx13B;
    if ( dy13B < 0 ) dy13B = -dy13B;
    v19 = ((int64_t)dx13B << 32) | (uint32_t)dy13B;
  }
  if ( SHIDWORD(v19) <= (int)v19 )
  {
    v29 = 1;
    v30 = 0;
  }
  else
  {
    v29 = 0;
    v30 = 1;
  }
  v24 = a19 + a5;
  v23 = a18 - a19;
  if ( a12 == 1 )
    v23 += 3;
  if ( !a15 )
  {
    sub_13BEC4(a1 - v29, a2 - v30, a3 - v29, a4 - v30, v24, v23, a7, a8 / 2, a5, a5 + a6 - 1, 0, a14, a9, 0);
    sub_13BEC4(v29 + a1, v30 + a2, v29 + a3, v30 + a4, v24, v23, a7, a8 / 2, a5, a5 + a6 - 1, 0, a14, a9, 0);
  }
  LOWORD(v28) = a17 + a5;
  v27 = a16 - a17;
  if ( !a13 )
  {
    v28 = (int16_t)v28 + ((3 * v27 - (__CFSHL__((3 * v27) >> 31, 2) + 4 * ((3 * v27) >> 31))) >> 2);
    v27 = 0;
  }
  return sub_13BEC4(a1, a2, a3, a4, v28, v27, a7, a8, a5, a5 + a6 - 1, a13, a14, a9, a12);
}
// 14D139: using guessed type int64_t abs(_DWORD);


//----- (0013BEC4) --------------------------------------------------------
int sub_13BEC4( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10,
        int a11, int a12, int a13, int a14)
{
  int v15; // [esp+0h] [ebp-4Ch]
  int v16; // [esp+4h] [ebp-48h]
  int v17; // [esp+8h] [ebp-44h]
  int v18; // [esp+14h] [ebp-38h]
  int v19; // [esp+1Ch] [ebp-30h]
  int v20; // [esp+20h] [ebp-2Ch]
  int v21; // [esp+24h] [ebp-28h]
  int v22 = 0; // [esp+28h] [ebp-24h]
  unsigned int v23; // [esp+34h] [ebp-18h]
  int j; // [esp+38h] [ebp-14h]
  int i; // [esp+38h] [ebp-14h]
  int k; // [esp+38h] [ebp-14h]
  int m; // [esp+38h] [ebp-14h]
  int ii; // [esp+38h] [ebp-14h]
  int n; // [esp+38h] [ebp-14h]
  int jj; // [esp+38h] [ebp-14h]

  v21 = GetRandomSeed_12484C();
  v23 = 2 * a8 + 1;
  v19 = a3 - a1;
  v16 = a4 - a2;
  if ( v19 < 0 )
    v19 = a1 - a3;
  if ( v16 < 0 )
    v16 = a2 - a4;
  if ( v19 <= v16 )
    v15 = v16 + 1;
  else
    v15 = v19 + 1;
  v20 = (a6 << 16) / v15;
  v17 = 32000 / v15;
  LOBYTE(v22) = 0;
  if ( a4 >= a2 )
  {
    for ( i = 0; i <= v15; ++i )
    {
      byte_1BC89D[i] = v22 + BYTE2(v17) + a5;
      v17 += v20;
      if ( (int)Random_1247A0(0x64u) >= a7 )
        LOBYTE(v22) = 0;
      else
        v22 = Random_1247A0(v23) - a8;
    }
    byte_1BC89C[0] = a5;
    byte_1BC89C[v15] = a6 + a5 - 1;
  }
  else
  {
    for ( j = 0; j <= v15; ++j )
    {
      byte_1BC89D[v15 - j] = v22 + BYTE2(v17) + a5;
      v17 += v20;
      if ( (int)Random_1247A0(0x64u) >= a7 )
        LOBYTE(v22) = 0;
      else
        v22 = Random_1247A0(v23) - a8;
    }
    byte_1BC89C[v15] = a5;
    byte_1BC89C[0] = a6 + a5 - 1;
  }
  if ( a12 == 1 )
  {
    for ( k = a13 % 8; v15 + 2 > k; k += 8 )
      byte_1BC89C[k] += 3;
  }
  for ( m = 0; v15 + 2 > m; ++m )
  {
    if ( (uint8_t)byte_1BC89C[m] < a9 )
      byte_1BC89C[m] = a9;
    if ( (uint8_t)byte_1BC89C[m] > a10 )
      byte_1BC89C[m] = a10;
  }
  if ( a14 )
  {
    if ( a4 < a2 )
    {
      for ( n = 0; n <= 5; ++n )
        byte_1BC89D[n] += 3 / a14;
    }
    else if ( v15 > 5 )
    {
      for ( ii = 0; ii <= 5; ++ii )
        byte_1BC89B[v15 - ii] += 3 / a14;
    }
  }
  v18 = a6 + a5;
  for ( jj = 0; v15 + 2 > jj; ++jj )
  {
    if ( (uint8_t)byte_1BC89C[jj] > v18 )
      byte_1BC89C[jj] = v18;
  }
  DrawLongPatternLine_136A2F(a1, a2, a3, a4, (int)byte_1BC89C, 0);
  return SetRandomSeed_124820(v21);
}


//----- (0013C22C) --------------------------------------------------------
int sub_13C22C( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
        int a10, int a11, int a12, int a13, int a14,
        int a15, int a16, int a17, int a18, int a19, int a20, int a21)
{
  int16_t v23; // [esp+20h] [ebp-54h]
  int v24 = 0; // [esp+24h] [ebp-50h]
  int16_t v25; // [esp+28h] [ebp-4Ch]
  int16_t v26; // [esp+28h] [ebp-4Ch]
  int16_t v27; // [esp+2Ch] [ebp-48h]
  int16_t v28; // [esp+2Ch] [ebp-48h]
  int16_t v29; // [esp+30h] [ebp-44h]
  int16_t v30; // [esp+30h] [ebp-44h]
  int16_t v31; // [esp+34h] [ebp-40h]
  int16_t v32; // [esp+34h] [ebp-40h]
  int16_t v33; // [esp+38h] [ebp-3Ch]
  int16_t v34; // [esp+38h] [ebp-3Ch]
  int16_t v35; // [esp+3Ch] [ebp-38h]
  int16_t v36; // [esp+3Ch] [ebp-38h]
  int16_t v37; // [esp+40h] [ebp-34h]
  int16_t v38; // [esp+40h] [ebp-34h]
  int16_t v39; // [esp+44h] [ebp-30h]
  int16_t v40; // [esp+44h] [ebp-30h]
  int16_t v41; // [esp+48h] [ebp-2Ch]
  int16_t v42; // [esp+4Ch] [ebp-28h]
  int16_t v43; // [esp+50h] [ebp-24h]
  int16_t v44; // [esp+54h] [ebp-20h]
  int16_t v45; // [esp+58h] [ebp-1Ch]
  int16_t v46; // [esp+5Ch] [ebp-18h]
  int16_t v47; // [esp+60h] [ebp-14h]
  int16_t v48; // [esp+64h] [ebp-10h]
  int v49; // [esp+70h] [ebp-4h]

  v49 = 2 * ((int16_t)(360 - GetAngleDegrees_1384B9(a3 - a1, a4 - a2) + 11) % 360) / 45;
  if ( (int16_t)v49 <= 15 )
  {
    if ( (v49 & 0x8000u) != 0 )
      LOWORD(v49) = 0;
  }
  else
  {
    LOWORD(v49) = 15;
  }
  if ( a11 == 1 )
  {
    v25 = a1;
    v29 = a2;
    v33 = word_184680[12 * (int16_t)v49] + a3;
    v37 = word_184682[12 * (int16_t)v49] + a4;
    v27 = a1;
    v31 = a2;
  }
  else
  {
    v25 = word_184800[12 * (int16_t)v49] + a1;
    v29 = word_184802[12 * (int16_t)v49] + a2;
    v33 = word_184680[12 * (int16_t)v49] + a3;
    v37 = word_184682[12 * (int16_t)v49] + a4;
    v27 = word_184804[12 * (int16_t)v49] + a1;
    v31 = word_184806[12 * (int16_t)v49] + a2;
  }
  v35 = word_184684[12 * (int16_t)v49] + a3;
  v39 = word_184686[12 * (int16_t)v49] + a4;
  sub_13BEC4(v25, v29, v33, v37, a21 + a5, a20 - a21, a7, a8 / 2, a5, a6 + a5 - 1, 0, a14, a9, 0);
  sub_13BEC4(v27, v31, v35, v39, a21 + a5, a20 - a21, a7, a8 / 2, a5, a6 + a5 - 1, 0, a14, a9, 0);
  if ( a11 == 1 )
  {
    v26 = a1;
    v30 = a2;
    v34 = word_184670[12 * (int16_t)v49] + a3;
    v38 = word_184672[12 * (int16_t)v49] + a4;
    v28 = a1;
    v32 = a2;
    v36 = word_184674[12 * (int16_t)v49] + a3;
    v40 = word_184676[12 * (int16_t)v49] + a4;
    v41 = a1;
    v43 = a2;
    v42 = word_184678[12 * (int16_t)v49] + a3;
    v44 = word_18467A[12 * (int16_t)v49] + a4;
    v45 = a1;
    v47 = a2;
  }
  else
  {
    v26 = word_1847F0[12 * (int16_t)v49] + a1;
    v30 = word_1847F2[12 * (int16_t)v49] + a2;
    v34 = word_184670[12 * (int16_t)v49] + a3;
    v38 = word_184672[12 * (int16_t)v49] + a4;
    v28 = word_1847F4[12 * (int16_t)v49] + a1;
    v32 = word_1847F6[12 * (int16_t)v49] + a2;
    v36 = word_184674[12 * (int16_t)v49] + a3;
    v40 = word_184676[12 * (int16_t)v49] + a4;
    v41 = word_1847F8[12 * (int16_t)v49] + a1;
    v43 = word_1847FA[12 * (int16_t)v49] + a2;
    v42 = word_184678[12 * (int16_t)v49] + a3;
    v44 = word_18467A[12 * (int16_t)v49] + a4;
    v45 = word_1847FC[12 * (int16_t)v49] + a1;
    v47 = word_1847FE[12 * (int16_t)v49] + a2;
  }
  v46 = word_18467C[12 * (int16_t)v49] + a3;
  v48 = word_18467E[12 * (int16_t)v49] + a4;
  sub_13BEC4(v26, v30, v34, v38, a19 + a5, a18 - a19, a7, a8 / 2, a5, a6 + a5 - 1, 0, a14, a9, a12);
  sub_13BEC4(v28, v32, v36, v40, a19 + a5, a18 - a19, a7, a8 / 2, a5, a6 + a5 - 1, 0, a14, a9, a12);
  sub_13BEC4(v41, v43, v42, v44, a19 + a5, a18 - a19, a7, a8 / 2, a5, a6 + a5 - 1, 0, a14, a9, a12);
  sub_13BEC4(v45, v47, v46, v48, a19 + a5, a18 - a19, a7, a8 / 2, a5, a6 + a5 - 1, 0, a14, a9, a12);
  LOWORD(v24) = a17 + a5;
  v23 = a16 - a17;
  if ( !a13 )
  {
    v24 = (int16_t)v24 + ((3 * v23 - (__CFSHL__((3 * v23) >> 31, 2) + 4 * ((3 * v23) >> 31))) >> 2);
    v23 = 0;
  }
  return sub_13BEC4(a1, a2, a3, a4, v24, v23, a7, a8, a5, a6 + a5 - 1, a13, a14, a9, a12);
}
// 184670: using guessed type int16_t word_184670[];
// 184672: using guessed type int16_t word_184672[];
// 184674: using guessed type int16_t word_184674[];
// 184676: using guessed type int16_t word_184676[];
// 184678: using guessed type int16_t word_184678[];
// 18467A: using guessed type int16_t word_18467A[];
// 18467C: using guessed type int16_t word_18467C[];
// 18467E: using guessed type int16_t word_18467E[];
// 184680: using guessed type int16_t word_184680[];
// 184682: using guessed type int16_t word_184682[];
// 184684: using guessed type int16_t word_184684[];
// 184686: using guessed type int16_t word_184686[181];
// 1847F0: using guessed type int16_t word_1847F0[];
// 1847F2: using guessed type int16_t word_1847F2[];
// 1847F4: using guessed type int16_t word_1847F4[];
// 1847F6: using guessed type int16_t word_1847F6[];
// 1847F8: using guessed type int16_t word_1847F8[];
// 1847FA: using guessed type int16_t word_1847FA[];
// 1847FC: using guessed type int16_t word_1847FC[];
// 1847FE: using guessed type int16_t word_1847FE[];
// 184800: using guessed type int16_t word_184800[];
// 184802: using guessed type int16_t word_184802[];
// 184804: using guessed type int16_t word_184804[];
// 184806: using guessed type int16_t word_184806[181];


//----- (0013CC5B) --------------------------------------------------------
int sub_13CC5B(int a1, int (*a2)(_DWORD, _DWORD, _DWORD, _DWORD), int a3, int a4)
{
  int v4 = 0; // eax

  if ( !sub_13D1C7(a1) )
    return 0;
  LOBYTE(v4) = sub_14E8B0(0x8000, (int)a2, a3, a4);
  if ( !v4 )
    return 0;
  dword_1BF388 = a2;
  byte_184980 = 1;
  return 1;
}
// 184980: using guessed type char byte_184980;
// 1BF388: using guessed type int (*dword_1BF388)(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (0013CCC5) --------------------------------------------------------
int sub_13CCC5()
{
  int result; // eax

  if ( byte_184980 )
  {
    sub_14E961();
    return sub_13D266();
  }
  return result;
}
// 184980: using guessed type char byte_184980;


//----- (0013CDA5) --------------------------------------------------------
int sub_13CDA5()
{
  if ( !dword_18497C )
    return 0;
  word_189708 = 2;
  byte_1BF38C = 1;
  sub_1523FC(dword_18497C, aAtS01);
  return 1;
}
// 18497C: using guessed type int dword_18497C;
// 189708: using guessed type int16_t word_189708;
// 1BF38C: using guessed type char byte_1BF38C;


//----- (0013CE01) --------------------------------------------------------
bool sub_13CE01(int a1, int a2, int a3, int a4)
{
  int v4; // edx

  word_189708 = 1;
  byte_1BF38C = 2;
  if ( !dword_18497C )
    return 0;
  sub_1523FC(dword_18497C, (char *)a1);
  sub_1523D8(10000, 0);
  sub_1523FC(dword_18497C, (char *)(a1 + 30));
  sub_1523D8(10000, 0);
  if ( *(_BYTE *)(a1 + 130) == 1 )
  {
    v4 = 0;
    sub_151FD4(dword_18497C, 0);
  }
  else
  {
    v4 = 1;
    sub_151FD4(dword_18497C, 1u);
  }
  sub_1527B0(dword_18497C, v4, a3, a4);
  return !sub_151FF8(dword_18497C, (char *)(a1 + 90));
}
// 18497C: using guessed type int dword_18497C;
// 189708: using guessed type int16_t word_189708;
// 1BF38C: using guessed type char byte_1BF38C;


//----- (0013CED8) --------------------------------------------------------
int sub_13CED8(_BYTE *a1, int a2, int a3)
{
  int result; // eax
  int v5; // [esp+10h] [ebp-8h]

  v5 = j___clock(a1, a2, a3);
  for ( *a1 = byte_17B0D8; ; *a1 = byte_17B0D8 )
  {
    sub_152690(dword_18497C, 60000, (int)a1, 80);
    strupr(a1);
    result = ((int (*)(_BYTE *, char *))strstr)(a1, aNo);
    if ( result )
      break;
    result = ((int (*)(_BYTE *, char *))strstr)(a1, aBusy);
    if ( result )
      break;
    result = ((int (*)(_BYTE *, char *))strstr)(a1, aError);
    if ( result )
      break;
    if ( sub_13CFDD() || ((int (*)(_BYTE *, char *))strstr)(a1, aConnect) )
    {
      result = (int)a1;
      *a1 = byte_17B0D8;
      return result;
    }
    if ( (unsigned int)j___clock(0, aConnect, a1) - v5 >= 0x1770 )
    {
      result = (int)a1;
      *a1 = byte_17B0D8;
      return result;
    }
  }
  return result;
}
// 13CF18: conditional instruction was optimized away because %var_C.4==0
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 13EE59: using guessed type int strupr(_DWORD);
// 17B0D8: using guessed type char byte_17B0D8;
// 18497C: using guessed type int dword_18497C;


//----- (0013CFDD) --------------------------------------------------------
bool sub_13CFDD()
{
  return dword_18497C && sub_1527F4(dword_18497C);
}
// 18497C: using guessed type int dword_18497C;


//----- (0013D0F1) --------------------------------------------------------
int sub_13D0F1(char *a1)
{
  if ( !dword_18497C )
    return 0;
  sub_13D190(0x2Bu);
  sub_13D190(0x2Bu);
  sub_13D190(0x2Bu);
  sub_1523D8(10000, 0);
  sub_1523FC(dword_18497C, a1);
  sub_1523D8(10000, 0);
  sub_1523FC(dword_18497C, a1 + 30);
  sub_1523D8(10000, 0);
  return 1;
}
// 18497C: using guessed type int dword_18497C;


//----- (0013D190) --------------------------------------------------------
int sub_13D190( unsigned int a1)
{
  return VCALL(dword_18497C + 35, int (*)(int, _DWORD))(dword_18497C, a1);
}
// 18497C: using guessed type int dword_18497C;


//----- (0013D1C7) --------------------------------------------------------
int sub_13D1C7(int a1)
{
  sub_152840(10240, 10240);
  *(_BYTE *)(a1 + 8) = 78;
  *(_DWORD *)(a1 + 9) = 8;
  *(_DWORD *)(a1 + 13) = 1;
  dword_18497C = (int)sub_153BD8(
                        *(_DWORD *)a1,
                        *(_DWORD *)(a1 + 4),
                        *(_BYTE *)(a1 + 8),
                        *(_DWORD *)(a1 + 9),
                        *(_DWORD *)(a1 + 13));
  if ( !*(_DWORD *)(dword_18497C + 14) )
    return 1;
  dword_18497C = 0;
  return 0;
}
// 18497C: using guessed type int dword_18497C;


//----- (0013D266) --------------------------------------------------------
int sub_13D266()
{
  int result; // eax

  if ( dword_18497C )
  {
    result = VCALL(dword_18497C + 39, int (*)(int))(dword_18497C);
    dword_18497C = 0;
  }
  return result;
}
// 18497C: using guessed type int dword_18497C;


//----- (0013D2A6) --------------------------------------------------------
int sub_13D2A6( unsigned int a1)
{
  if ( !a1 )
    return 0;
  dword_184988 = nmalloc(a1);
  dword_1849D2 = nmalloc(a1);
  if ( !dword_184988 )
    return 0;
  word_18498C = a1;
  dword_184984 = 1;
  memset(&dword_1C0690, 0, 512);
  sub_13D75B();
  sub_13D805();
  return 1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13CB78: using guessed type int nmalloc(_DWORD);
// 184984: using guessed type int dword_184984;
// 184988: using guessed type int dword_184988;
// 18498C: using guessed type int16_t word_18498C;
// 1849D2: using guessed type int dword_1849D2;
// 1C0690: using guessed type int dword_1C0690;


//----- (0013D344) --------------------------------------------------------
int sub_13D344()
{
  int result; // eax

  if ( dword_184988 )
    result = nfree(dword_184988);
  if ( dword_1849D2 )
    result = nfree(dword_1849D2);
  word_18498C = 0;
  dword_184984 = 0;
  return result;
}
// 13CAF6: using guessed type int nfree(_DWORD);
// 184984: using guessed type int dword_184984;
// 184988: using guessed type int dword_184988;
// 18498C: using guessed type int16_t word_18498C;
// 1849D2: using guessed type int dword_1849D2;


//----- (0013D39C) --------------------------------------------------------
int sub_13D39C(int a1)
{
  bool v2; // [esp+0h] [ebp-14h]
  int v4; // [esp+8h] [ebp-Ch]
  uint8_t *i; // [esp+Ch] [ebp-8h]

  v4 = 1;
  for ( i = (uint8_t *)dword_1C40EA; i; i = *(uint8_t **)(i + 30) )
  {
    if ( *i != word_189708 && !strcmp(i + 2, &byte_184654) )
    {
      v2 = v4 && byte_1BF590[16 * a1 + *i];
      v4 = v2;
    }
  }
  return v4;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 189708: using guessed type int16_t word_189708;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (0013D44F) --------------------------------------------------------
int sub_13D44F(int a1)
{
  int i; // [esp+4h] [ebp-10h]
  int j; // [esp+4h] [ebp-10h]
  int v5; // [esp+8h] [ebp-Ch]
  int v6; // [esp+8h] [ebp-Ch]
  uint8_t *v7; // [esp+Ch] [ebp-8h]

  v7 = (uint8_t *)dword_1C40EA;
  if ( a1 == 0x7FFF )
  {
    for ( i = 0; ; ++i )
    {
      if ( i >= dword_1849DE )
        return 1;
      v5 = 0;
      while ( v7 )
      {
        if ( byte_1C0910[i] == *v7 )
        {
          v5 = 1;
          break;
        }
        v7 = *(uint8_t **)(v7 + 30);
      }
      if ( !v5 )
        break;
    }
    return 0;
  }
  else if ( a1 == 32766 )
  {
    for ( j = 0; ; ++j )
    {
      if ( j >= dword_1849DE )
        return 1;
      v6 = 0;
      while ( v7 )
      {
        if ( !strcmp(v7 + 2, &byte_184654) && byte_1C0910[j] == *v7 )
        {
          v6 = 1;
          break;
        }
        v7 = *(uint8_t **)(v7 + 30);
      }
      if ( !v6 )
        break;
    }
    return 0;
  }
  else
  {
    while ( v7 )
    {
      if ( !strcmp(v7 + 2, &byte_184654) && *v7 == a1 )
        return 1;
      v7 = *(uint8_t **)(v7 + 30);
    }
    return 0;
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 1849DE: using guessed type int dword_1849DE;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (0013D5CB) --------------------------------------------------------
int sub_13D5CB(int a1, int a2, int a3)
{
  int64_t v3; // rax
  int64_t v4; // rax
  int v7; // [esp+4h] [ebp-Ch]
  int v8; // [esp+8h] [ebp-8h]

  v7 = 0;
  v8 = dword_1849C2;
  v3 = j___clock(dword_1849C2, a2, a3);
  if ( (int)v3 >= dword_1849CE )
  {
    v4 = j___clock(v3, HIDWORD(v3), a3);
    dword_1849CE = v4 + 2;
    if ( !sub_13D44F(dword_184994) )
    {
      sub_13D75B();
      ExitWithMessage_126487(aUnableToSend, SHIDWORD(v4));
    }
    do
    {
      if ( !sub_13D39C(dword_1849C2) )
      {
        sub_13DE7E(dword_1849C2, dword_184994, word_1849B0);
        ++v7;
      }
      if ( dword_1849B2 - 1 == dword_1849C2 )
        dword_1849C2 = 0;
      else
        ++dword_1849C2;
      LODWORD(v3) = dword_1849C2;
      if ( dword_1849C2 == v8 && !v7 )
        break;
      LODWORD(v3) = v7;
    }
    while ( v7 < a1 );
    if ( !v7 )
      LODWORD(v3) = sub_13DE7E(0, dword_184994, word_1849B0);
  }
  else
  {
    dword_1849C6 = 1;
  }
  return v3;
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 184994: using guessed type int dword_184994;
// 1849B0: using guessed type int16_t word_1849B0;
// 1849B2: using guessed type int dword_1849B2;
// 1849C2: using guessed type int dword_1849C2;
// 1849C6: using guessed type int dword_1849C6;
// 1849CE: using guessed type int dword_1849CE;


//----- (0013D6D8) --------------------------------------------------------
int sub_13D6D8(void)   /* the original passes register junk; it only reaches clock() */
{
  int v3; // eax
  int64_t v4; // rax

  if ( dword_1849A0 && dword_1849C6 )
  {
    dword_1849C6 = 0;
    v3 = sub_13D5CB(10, 0, 0);
    LODWORD(v4) = j___clock(v3, 0, 0) + 40;
    dword_1849B6 = v4;
  }
  else
  {
    v4 = j___clock(0, 0, 0);
    if ( (unsigned int)v4 > dword_1849B6 )
    {
      if ( dword_1849A0 )
        LODWORD(v4) = sub_13D5CB(5, SHIDWORD(v4), 0);
      LODWORD(v4) = j___clock(v4, HIDWORD(v4), 0) + 40;
      dword_1849B6 = v4;
    }
  }
  return v4;
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 1849A0: using guessed type int dword_1849A0;
// 1849B6: using guessed type int dword_1849B6;
// 1849C6: using guessed type int dword_1849C6;


//----- (0013D75B) --------------------------------------------------------
int sub_13D75B()
{
  int result; // eax

  dword_18498E = 0;
  word_184992 = 0;
  dword_184994 = 0;
  dword_184998 = 0;
  dword_1849A0 = 0;
  dword_1849B2 = 0;
  dword_1849C2 = 0;
  memset(&byte_1C0890, 0, 128);
  result = memset(byte_1BF590, 0, 4096);
  ++dword_18499C;
  dword_1849CE = 0;
  dword_1849D6 = 0;
  dword_1849C6 = 1;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 18498E: using guessed type int dword_18498E;
// 184992: using guessed type int16_t word_184992;
// 184994: using guessed type int dword_184994;
// 184998: using guessed type int dword_184998;
// 18499C: using guessed type int dword_18499C;
// 1849A0: using guessed type int dword_1849A0;
// 1849B2: using guessed type int dword_1849B2;
// 1849C2: using guessed type int dword_1849C2;
// 1849C6: using guessed type int dword_1849C6;
// 1849CE: using guessed type int dword_1849CE;
// 1849D6: using guessed type int dword_1849D6;
// 1C0890: using guessed type char byte_1C0890;


//----- (0013D805) --------------------------------------------------------
int sub_13D805()
{
  dword_1849A4 = 0;
  dword_1849A8 = 0;
  dword_1849BE = 0;
  dword_1849CA = 0;
  dword_1849DA = 0;
  return memset(&byte_1C0590, 0, 256);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1849A4: using guessed type int dword_1849A4;
// 1849A8: using guessed type int dword_1849A8;
// 1849BE: using guessed type int dword_1849BE;
// 1849CA: using guessed type int dword_1849CA;
// 1849DA: using guessed type int dword_1849DA;
// 1C0590: using guessed type char byte_1C0590;


//----- (0013D867) --------------------------------------------------------
int sub_13D867( unsigned int a1, int a2, int a3)
{
  int64_t v3; // rax
  char v5; // [esp+0h] [ebp-14h]

  if ( a3 )
  {
    v3 = j___clock(a1, a2, a3);
    if ( (int)v3 < dword_1849CA )
      return v3;
    dword_1849CA = j___clock((_BYTE)v3, HIDWORD(v3), a3) + 2;
  }
  LOBYTE(dword_1BF390[2]) = word_189708;
  dword_1BF390[0] = a2;
  if ( a3 )
    v5 = -1;
  else
    v5 = dword_1849DA;
  HIBYTE(dword_1BF390[2]) = v5;
  memcpy(&unk_1BF39C, &byte_1C0590, 256);
  LODWORD(v3) = sub_14E069((int)dword_1BF390, 260, a1, 1983, 1, 0);
  return v3;
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 1849CA: using guessed type int dword_1849CA;
// 1849DA: using guessed type int dword_1849DA;
// 189708: using guessed type int16_t word_189708;
// 1BF390: using guessed type _DWORD dword_1BF390[3];
// 1C0590: using guessed type char byte_1C0590;


//----- (0013D919) --------------------------------------------------------
int sub_13D919()
{
  int v1; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]

  v1 = 0;
  for ( i = dword_1C40EA; i; i = *(_DWORD *)(i + 30) )
  {
    if ( !strcmp(i + 2, &byte_184654) )
      ++v1;
  }
  return v1;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (0013D97D) --------------------------------------------------------
bool sub_13D97D()
{
  bool v1; // [esp+0h] [ebp-14h]
  bool v2; // [esp+4h] [ebp-10h]
  uint8_t *v3; // [esp+8h] [ebp-Ch]
  int v4; // [esp+Ch] [ebp-8h]

  v3 = (uint8_t *)dword_1C40EA;
  v4 = 1;
  if ( dword_184994 == 0x7FFF )
  {
    while ( v3 )
    {
      if ( *v3 != word_189708 )
      {
        v2 = v4 && byte_1C0890[*v3];
        v4 = v2;
      }
      v3 = *(uint8_t **)(v3 + 30);
    }
    return v4;
  }
  else if ( dword_184994 == 32766 )
  {
    while ( v3 )
    {
      if ( !strcmp(v3 + 2, &byte_184654) && *v3 != word_189708 )
      {
        v1 = v4 && byte_1C0890[*v3];
        v4 = v1;
      }
      v3 = *(uint8_t **)(v3 + 30);
    }
    return v4;
  }
  else
  {
    return byte_1C0890[dword_184994] != 0;
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 184994: using guessed type int dword_184994;
// 189708: using guessed type int16_t word_189708;
// 1C40EA: using guessed type int dword_1C40EA;


//----- (0013DABB) --------------------------------------------------------
int16_t sub_13DABB( int a1, unsigned int a2, int a3)
{
  int v3 = 0; // eax
  bool v5; // [esp+0h] [ebp-2Ch]
  int v7; // [esp+Ch] [ebp-20h]
  int i; // [esp+14h] [ebp-18h]
  int j; // [esp+14h] [ebp-18h]

  LOWORD(v3) = a3;
  if ( dword_184984 )
  {
    LOWORD(v3) = word_189708;
    if ( *(uint8_t *)(a3 + 8) != word_189708 && (a1 == 1970 || a1 == 1983) )
    {
      if ( a1 == 1983 )
      {
        v3 = *(_DWORD *)a3;
        if ( *(_DWORD *)a3 == dword_18499C )
        {
          for ( i = 0; i < dword_1849B2; ++i )
          {
            if ( *(_BYTE *)(i + a3 + 12) && !byte_1BF590[16 * i + *(uint8_t *)(a3 + 8)] )
              byte_1BF590[16 * i + *(uint8_t *)(a3 + 8)] = 1;
          }
          if ( *(uint8_t *)(a3 + 11) == 255 )
          {
            byte_1C0890[*(uint8_t *)(a3 + 8)] = 1;
          }
          else if ( *(uint8_t *)(a3 + 11) == dword_1849D6 )
          {
            ++dword_1849D6;
            dword_1849C6 = 1;
          }
          v3 = sub_13D97D();
          if ( v3 )
          {
            dword_1849AC = 1;
            LOWORD(v3) = sub_13D75B();
          }
        }
      }
      else if ( !dword_1849BA )
      {
        v3 = *(_DWORD *)a3;
        if ( *(_DWORD *)a3 >= (unsigned int)dword_1C0690[*(uint8_t *)(a3 + 8)] )
        {
          if ( *(_DWORD *)a3 == dword_1C0690[*(uint8_t *)(a3 + 8)] )
          {
            LOWORD(v3) = sub_13D867(*(_BYTE *)(a3 + 8), *(_DWORD *)a3, 1);
          }
          else
          {
            if ( !dword_1849A8 && !dword_1849A4 )
              goto LABEL_36;
            v3 = *(uint8_t *)(a3 + 8);
            if ( v3 != dword_1849A8 )
              return v3;
            if ( (unsigned int)dword_1849A4 < *(_DWORD *)a3 )
            {
LABEL_36:
              sub_13D805();
              dword_1849A8 = *(uint8_t *)(a3 + 8);
              dword_1849A4 = *(_DWORD *)a3;
            }
            v3 = (uint8_t)byte_1C0590[*(uint8_t *)(a3 + 6)];
            if ( v3 != 1 )
            {
              byte_1C0590[*(uint8_t *)(a3 + 6)] = 1;
              ++dword_1849BE;
              if ( *(uint8_t *)(a3 + 11) > dword_1849DA )
                dword_1849DA = *(uint8_t *)(a3 + 11);
              if ( !(dword_1849BE % 5u) )
                sub_13D867(*(_BYTE *)(a3 + 8), *(_DWORD *)a3, 0);
              memcpy(dword_184988 + 338 * *(uint8_t *)(a3 + 6), a3 + 12, a2 - 12);
              v7 = 1;
              for ( j = 0; ; ++j )
              {
                v3 = *(uint8_t *)(a3 + 7);
                if ( v3 <= j )
                  break;
                v5 = v7 && byte_1C0590[j];
                v7 = v5;
              }
              if ( v7 )
              {
                dword_1849BA = 1;
                sub_13D867(*(_BYTE *)(a3 + 8), *(_DWORD *)a3, 1);
                dword_1C0990(
                  *(uint8_t *)(a3 + 8),
                  *(uint16_t *)(a3 + 9),
                  *(uint16_t *)(a3 + 4),
                  dword_184988);
                sub_13D805();
                v3 = *(_DWORD *)a3;
                dword_1C0690[*(uint8_t *)(a3 + 8)] = *(_DWORD *)a3;
                dword_1849BA = 0;
              }
            }
          }
        }
      }
    }
  }
  return v3;
}
// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 184984: using guessed type int dword_184984;
// 184988: using guessed type int dword_184988;
// 18499C: using guessed type int dword_18499C;
// 1849A4: using guessed type int dword_1849A4;
// 1849A8: using guessed type int dword_1849A8;
// 1849AC: using guessed type int dword_1849AC;
// 1849B2: using guessed type int dword_1849B2;
// 1849BA: using guessed type int dword_1849BA;
// 1849BE: using guessed type int dword_1849BE;
// 1849C6: using guessed type int dword_1849C6;
// 1849D6: using guessed type int dword_1849D6;
// 1849DA: using guessed type int dword_1849DA;
// 189708: using guessed type int16_t word_189708;
// 1C0690: using guessed type int dword_1C0690[128];
// 1C0990: using guessed type int (*dword_1C0990)(_DWORD, _DWORD, _DWORD, _DWORD);
// 1C40EA: using guessed type int dword_1C40EA;


//----- (0013DE7E) --------------------------------------------------------
int sub_13DE7E(int result, int a2, int a3)
{
  unsigned int v3; // [esp+Ch] [ebp-10h]
  signed int v4; // [esp+14h] [ebp-8h]

  v4 = (uint16_t)word_184992 / 0x152u + ((uint16_t)word_184992 % 0x152u != 0);
  v3 = 338;
  if ( result < v4 && dword_1849A0 )
  {
    dword_1C0994[0] = dword_18499C;
    LOWORD(dword_1C0994[1]) = word_184992;
    BYTE2(dword_1C0994[1]) = result;
    HIBYTE(dword_1C0994[1]) = (uint16_t)word_184992 / 0x152u + ((uint16_t)word_184992 % 0x152u != 0);
    LOBYTE(dword_1C0994[2]) = word_189708;
    *(_WORD *)((char *)&dword_1C0994[2] + 1) = a3;
    HIBYTE(dword_1C0994[2]) = dword_1849D6;
    if ( v4 - 1 == result )
    {
      v3 = (uint16_t)word_184992 % 0x152u;
      if ( !v3 )
        v3 = 338;
    }
    memcpy(&unk_1C09A0, 338 * result + dword_18498E, v3);
    sub_14E069((int)dword_1C0994, v3 + 12, a2, 1970, 1, 0);
    return j___delay(3);
  }
  return result;
}
// 13F2CC: using guessed type int j___delay(_DWORD);
// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 18498E: using guessed type int dword_18498E;
// 184992: using guessed type int16_t word_184992;
// 18499C: using guessed type int dword_18499C;
// 1849A0: using guessed type int dword_1849A0;
// 1849D6: using guessed type int dword_1849D6;
// 189708: using guessed type int16_t word_189708;
// 1C0994: using guessed type _DWORD dword_1C0994[3];


//----- (0013DFBF) --------------------------------------------------------
int sub_13DFBF( int a1, int a2, unsigned int a3, unsigned int a4)
{
  int v6; // [esp+Ch] [ebp-14h]
  int v7; // [esp+10h] [ebp-10h]

  v7 = 0;
  v6 = dword_1C40EA;
  if ( !dword_184984 || a3 > (uint16_t)word_18498C || dword_1849A0 || a3 > 0x8000u )
    return -204;
  if ( a4 == word_189708 || sub_13D919() == 1 )
  {
    dword_1849AC = 1;
    return 1;
  }
  else
  {
    ++dword_18499C;
    memcpy(dword_1849D2, a2, a3);
    dword_18498E = dword_1849D2;
    word_184992 = a3;
    dword_184994 = a4;
    dword_1849A0 = 1;
    word_1849B0 = a1;
    dword_1849B2 = a3 / 0x152u + (a3 % 0x152u != 0);
    dword_1849C6 = 1;
    if ( a4 == 0x7FFF )
    {
      while ( v6 )
      {
        byte_1C0910[v7++] = *(_BYTE *)v6;
        v6 = *(_DWORD *)(v6 + 30);
      }
      dword_1849DE = v7;
    }
    else if ( a4 == 32766 )
    {
      while ( v6 )
      {
        if ( !strcmp(v6 + 2, &byte_184654) )
          byte_1C0910[v7++] = *(_BYTE *)v6;
        v6 = *(_DWORD *)(v6 + 30);
      }
      dword_1849DE = v7;
    }
    sub_13D6D8();
    return 1;
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);

// 13F35A: using guessed type int memcpy(_DWORD, _DWORD, _DWORD);
// 184654: using guessed type char byte_184654;
// 184984: using guessed type int dword_184984;
// 18498C: using guessed type int16_t word_18498C;
// 18498E: using guessed type int dword_18498E;
// 184992: using guessed type int16_t word_184992;
// 184994: using guessed type int dword_184994;
// 18499C: using guessed type int dword_18499C;
// 1849A0: using guessed type int dword_1849A0;
// 1849AC: using guessed type int dword_1849AC;
// 1849B0: using guessed type int16_t word_1849B0;
// 1849B2: using guessed type int dword_1849B2;
// 1849C6: using guessed type int dword_1849C6;
// 1849D2: using guessed type int dword_1849D2;
// 1849DE: using guessed type int dword_1849DE;
// 189708: using guessed type int16_t word_189708;
// 1C40EA: using guessed type int dword_1C40EA;


