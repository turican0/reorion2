#include <stdarg.h>
#include "orion_common.h"

/* low level FLIC decoding (0x14801C - 0x148F57) */

//----- (0014801C) --------------------------------------------------------
int sub_14801C(int *a1, int a2, int a3, int a4, int a5)
{
  int *v5; // esi
  int *v6; // edi
  unsigned int v7; // ecx
  uint8_t v8; // bl
  uint8_t v9; // dl
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int result; // eax

  v5 = a1;
  v6 = a1;
  dword_18901C = a2;
  dword_189020 = a3;
  v7 = (unsigned int)(a5 * a4) >> 2;
  v8 = a2;
  v9 = dword_189020;
  do
  {
    v10 = *v5++;
    if ( (uint8_t)v10 >= v8 && (uint8_t)v10 <= v9 )
      LOBYTE(v10) = 0;
    v11 = __ROR4__(v10, 8);
    if ( (uint8_t)v11 >= v8 && (uint8_t)v11 <= v9 )
      LOBYTE(v11) = 0;
    v12 = __ROR4__(v11, 8);
    if ( (uint8_t)v12 >= v8 && (uint8_t)v12 <= v9 )
      LOBYTE(v12) = 0;
    v13 = __ROR4__(v12, 8);
    if ( (uint8_t)v13 >= v8 && (uint8_t)v13 <= v9 )
      LOBYTE(v13) = 0;
    result = __ROR4__(v13, 8);
    *v6++ = result;
    --v7;
  }
  while ( v7 );
  return result;
}
// 18901C: using guessed type int dword_18901C;
// 189020: using guessed type int dword_189020;


//----- (00148086) --------------------------------------------------------
void sub_148086(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8)
{
  _BYTE *v10; // esi

  for ( ; a4; --a4 )
  {
    LOBYTE(a1) = *a3;
    v10 = a3 + 1;
    if ( (_BYTE)a1 )
      *a7 = a1;
    ++a7;
    a2 += a5;
    a1 += a6;
    a3 = &v10[HIWORD(a2) - 1];
    a2 = (uint16_t)a2;
    while ( a1 >= (unsigned int)sub_10000 )
    {
      a3 += a8;
      a1 -= (unsigned int)sub_10000;
    }
  }
}
// 10000: using guessed type void sub_10000();


//----- (001480C8) --------------------------------------------------------
void sub_1480C8(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8)
{
  _BYTE *v10; // esi

  for ( ; a4; --a4 )
  {
    LOBYTE(a1) = *a3;
    v10 = a3 + 1;
    if ( (_BYTE)a1 )
      *a7 = a1;
    ++a7;
    a2 += a5;
    a1 += a6;
    a3 = &v10[-HIWORD(a2) - 1];
    a2 = (uint16_t)a2;
    while ( a1 >= (unsigned int)sub_10000 )
    {
      a3 += a8;
      a1 -= (unsigned int)sub_10000;
    }
  }
}
// 10000: using guessed type void sub_10000();


//----- (0014810A) --------------------------------------------------------
void sub_14810A(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8)
{
  _BYTE *v10; // esi

  for ( ; a4; --a4 )
  {
    LOBYTE(a1) = *a3;
    v10 = a3 + 1;
    if ( (_BYTE)a1 )
      *a7 = a1;
    ++a7;
    a2 += a5;
    a1 += a6;
    a3 = &v10[HIWORD(a2) - 1];
    a2 = (uint16_t)a2;
    while ( a1 >= (unsigned int)sub_10000 )
    {
      a3 -= a8;
      a1 -= (unsigned int)sub_10000;
    }
  }
}
// 10000: using guessed type void sub_10000();


//----- (0014814C) --------------------------------------------------------
void sub_14814C(unsigned int a1, unsigned int a2, _BYTE *a3, int a4, int a5, int a6, _BYTE *a7, int a8)
{
  _BYTE *v10; // esi

  for ( ; a4; --a4 )
  {
    LOBYTE(a1) = *a3;
    v10 = a3 + 1;
    if ( (_BYTE)a1 )
      *a7 = a1;
    ++a7;
    a2 += a5;
    a1 += a6;
    a3 = &v10[-HIWORD(a2) - 1];
    a2 = (uint16_t)a2;
    while ( a1 >= (unsigned int)sub_10000 )
    {
      a3 -= a8;
      a1 -= (unsigned int)sub_10000;
    }
  }
}
// 10000: using guessed type void sub_10000();


//----- (0014818E) --------------------------------------------------------
int64_t sub_14818E(int64_t a1, int a2)
{
  unsigned int v3; // ebx
  _DWORD *v4; // edi
  int *v5; // esi
  int v6; // edx
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax

  __SET_PAIR__(v3, (unsigned int)v5, a1);
  v4 = (_DWORD *)a1;
  v6 = 0;
  do
  {
    v7 = *v5++;
    LOBYTE(v6) = v7;
    LOBYTE(v7) = *(_BYTE *)(v3 + v6);
    v8 = __ROR4__(v7, 8);
    LOBYTE(v6) = v8;
    LOBYTE(v8) = *(_BYTE *)(v3 + v6);
    v9 = __ROR4__(v8, 8);
    LOBYTE(v6) = v9;
    LOBYTE(v9) = *(_BYTE *)(v3 + v6);
    v10 = __ROR4__(v9, 8);
    LOBYTE(v6) = v10;
    LOBYTE(v10) = *(_BYTE *)(v3 + v6);
    *v4++ = __ROR4__(v10, 8);
    --a2;
  }
  while ( a2 );
  return a1;
}
// 14818E: could not find valid save-restore pair for ebx


//----- (001481C2) --------------------------------------------------------
/* wave 183: rewritten from asm - remaps every other line of a 640x480
   buffer through the 256-byte table a2 (240 rows, 1481D8..148213); the caller
   passes buf and buf+0x280 for the two line sets. */
int sub_1481C2(int a1, int a2)
{
  uint8_t *p = (uint8_t *)(uintptr_t)(uint32_t)a1;
  const uint8_t *tab = (const uint8_t *)(uintptr_t)(uint32_t)a2;
  int x;

  dword_189020 = 240;
  do
  {
    for ( x = 0; x < 640; ++x )
      p[x] = tab[p[x]];
    p += 1280;
    --dword_189020;
  }
  while ( dword_189020 );
  return a1;
}
// 189020: using guessed type int dword_189020;


//----- (0014852C) --------------------------------------------------------
// Wave 20: RLE sprite blitter. Original register signature RECOVERED from the
// running game (DOSBox DUMPREGS at entry + machine-code disassembly of the
// function and all 4 call sites, see PROGRESS.md wave 20):
//   eax = x, edx = y, ebx = pointer to RLE data; returns eax unchanged.
// IDA fused eax:edx into a fake int64 "a1" and lost the argument setup at
// every call site (callers passed leftover registers -> garbage pointer
// crash). On x64 the fused form was broken even with correct values, because
// "(char *)(a1 + ...)" kept y<<32 inside the 64-bit pointer (the original
// 32-bit code naturally truncated into edi).
// Formula: dst = framebuffer + x + 640*(y + startRow); (y<<7)+(y<<9) = y*640.
void sub_14852C(int x, int y, int a2)
{
  char *v2; // edi
  int v3; // esi
  int v4; // edx
  char *v5; // eax
  uint16_t v6; // cx
  _WORD *v7; // esi
  char *v8; // edi
  unsigned int v9; // ebx
  int v10; // ecx
  char *v11; // edi
  char *v12; // esi
  int rc; // run byte counter (was scratch reuse of the a2 slot)

  v2 = (char *)(intptr_t)(x
              + ((y + *(uint16_t *)(a2 + 2)) << 7)
              + ((y + *(uint16_t *)(a2 + 2)) << 9)
              + drawPage_1BB904);
  v3 = a2 + 4;
  /* PORT (vlna 101): ZACHRANNA BRZDA + sonda. Tenhle RLE blit pise po bajtech
     primo do framebufferu; kdyz dostane nesmyslny sprite nebo souradnice, zapisuje
     mimo nej a shodi proces uvnitr memmove (zmereno na FLEETS: zapis na
     0x18C09404). Framebuffer ma 640*480 B - staci overit, ze zacatek lezi uvnitr,
     jinak jednou nahlasit a nekreslit. */
  {
    const char *fb = (const char *)(intptr_t)drawPage_1BB904;
    if ( fb && (v2 < fb || v2 >= fb + 640 * 480) )
    {
      static int reported = 0;
      if ( !reported )
      {
        reported = 1;
        PortDebug_CrashLog("sub_14852C: cil mimo framebuffer (x=%d y=%d sprite=%p odsazeni=%td)",
                           x, y, (void *)(intptr_t)a2, (ptrdiff_t)(v2 - fb));
        PortDebug_Backtrace("sub_14852C", 6);   /* vlna 103: cely retez volajicich */
      }
      return;
    }
  }
  v4 = *(uint16_t *)(curFlic_1BC2A8 + 2) - *(uint16_t *)(a2 + 2);
  v5 = v2;
  rc = 0;
  while ( v4 > 0 )
  {
    v6 = *(_WORD *)v3;
    v7 = (_WORD *)(v3 + 2);
    LOWORD(rc) = *v7;
    v3 = (int)(intptr_t)(v7 + 1);
    if ( v6 )
    {
      v8 = &v2[rc];
      v9 = v6 & 3;
      v10 = v6 >> 2;
      qmemcpy(v8, (void *)(intptr_t)v3, 4 * v10);
      v12 = (char *)(intptr_t)(v3 + 4 * v10);
      v11 = &v8[4 * v10];
      qmemcpy(v11, v12, v9);
      v3 = (int)(intptr_t)&v12[v9];
      v2 = &v11[v9];
      rc = v3 & 1;
      if ( (v3 & 1) != 0 )
        ++v3;
    }
    else
    {
      /* PORT (vlna 128): DRUHA ZACHRANNA BRZDA. Smycka konci jen tim, ze `v4`
         klesne na nulu, a `v4` se zmensuje vyhradne tady - o `rc`. Kdyz prijde
         vadny sprite (typicky same nuly, tj. neinicializovane okno), je v6==0
         i rc==0, smycka nedela zadny pokrok a proces zamrzne. Zmereno na RACES:
         hlidac ukazal zaseknuti presne tady, retez MainGameLoop_1049B -> RacesScreen_10ACBA ->
         DrawRacesScreen_10C8E0 -> sub_10CFD7 -> FlicDraw_12A478. Nahlasit a skoncit je lepsi nez
         viset - a hlaska rovnou rekne, ktery sprite je spatne. */
      if ( !rc )
      {
        static int reportedRc = 0;
        if ( !reportedRc )
        {
          reportedRc = 1;
          PortDebug_CrashLog("sub_14852C: RLE bez pokroku (x=%d y=%d sprite=%p zbyva=%d)",
                             x, y, (void *)(intptr_t)a2, v4);
          PortDebug_Backtrace("sub_14852C rc=0", 6);
        }
        return;
      }
      v4 -= rc;
      v5 += 512 * rc + 128 * rc;
      v2 = v5;
      rc = 0;
    }
  }
}
// 14852C: could not find valid save-restore pair for ebx
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (001485B3) --------------------------------------------------------
// Wave 20: transparent (color-key 0) blitter - same recovered register
// signature as sub_14852C: eax = x, edx = y, ebx = pixel data. Same int64
// fusion problem, see the comment at sub_14852C.
void sub_1485B3(int x, int y, char *a2)
{
  int v3; // edi
  int v4; // ecx
  int v5; // edx
  _BYTE *v6; // edi
  int i; // ebx
  char v8; // al

  v3 = x + (y << 7) + (y << 9) + drawPage_1BB904;
  v4 = *(uint16_t *)curFlic_1BC2A8;
  v5 = *(uint16_t *)(curFlic_1BC2A8 + 2);
  v6 = (_BYTE *)(intptr_t)(v4 + v3 - 640);
  while ( v5 )
  {
    --v5;
    v6 = &v6[-v4 + 639];
    for ( i = v4; ; --i )
    {
      ++v6;
      if ( !i )
        break;
      v8 = *a2++;
      if ( v8 )
        *v6 = v8;
    }
  }
}
// 1485B3: could not find valid save-restore pair for ebx
// 1BB904: using guessed type int drawPage_1BB904;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (00148605) --------------------------------------------------------
char *sub_148605(char *a1, int a2, int a3)
{
  char *v3; // esi
  _BYTE *v4; // edi
  char v5; // al

  v3 = a1;
  v4 = (_BYTE *)(a2 - 1);
  while ( 1 )
  {
    ++v4;
    if ( g_orion150 ? a3 <= 0 : !a3 )   /* 1.50 14860F: jle */
      break;
    --a3;
    v5 = *v3++;
    if ( v5 )
      *v4 = v5;
  }
  return a1;
}


//----- (0014861D) --------------------------------------------------------
// PORT (vlna 26 pokr. 55): OREZANY blit sprite typu 1 - tudy jdou rolujici
// titulky v hlavnim menu (radky pretinaji horni/dolni hranu okna, takze
// FlicDraw_12A478 vola tuhle vetev; jinde v menu se skoro nepouziva, proto se
// chyby nize projevily az na titulcich).
// Souradnice jsou 16bitove: asm dela `movsx eax, word ptr [ebp+var_4]`
// (a1) i `movsx eax, word ptr [ebp+var_8]` (a2) - viz orez nize.
// Zaroven tu byl 2x vzor "cteni pres hranici dvou globalu"
// (`*(int *)((char *)&dword_1BBA4A + 2) >> 16`), hromadne opraveny na
// `(int16_t)dword_1BBA4E` / `(int16_t)dword_1BBA52` - viz komentar u
// SetWindow_128AB6 v orion_part_19.c.
int sub_14861D( int a1, int a2, char *a3)
{
  int result; // eax
  int v4; // [esp+0h] [ebp-2Ch]
  _BYTE v5[6]; // [esp+4h] [ebp-28h]
  int v6; // [esp+Ah] [ebp-22h]
  int i; // [esp+10h] [ebp-1Ch]
  int v8; // [esp+14h] [ebp-18h]
  char *v9; // [esp+18h] [ebp-14h]

  a1 = (int16_t)a1;   // asm: movsx eax, word ptr [ebp+var_4]
  a2 = (int16_t)a2;   // asm: movsx eax, word ptr [ebp+var_8]
  v9 = a3;
  v8 = a1 + 640 * a2 + drawPage_1BB904;
  if ( a1 + *(int16_t *)curFlic_1BC2A8 - 1 <= (int16_t)dword_1BBA4E )
    *(_DWORD *)v5 = a1 + *(int16_t *)curFlic_1BC2A8 - 1;
  else
    *(_DWORD *)v5 = (int16_t)dword_1BBA4E;
  if ( a1 >= SHIWORD(dword_1BBA4A) )
    HIWORD(v6) = a1;
  else
    HIWORD(v6) = HIWORD(dword_1BBA4A);
  if ( a2 + (*(int *)curFlic_1BC2A8 >> 16) - 1 <= (int16_t)dword_1BBA52 )
    v4 = a2 + (*(int *)curFlic_1BC2A8 >> 16) - 1;
  else
    v4 = (int16_t)dword_1BBA52;
  if ( a2 >= SHIWORD(dword_1BBA4E) )
    *(_WORD *)&v5[4] = a2;
  else
    *(_WORD *)&v5[4] = HIWORD(dword_1BBA4E);
  if ( a1 < SHIWORD(dword_1BBA4A) )
  {
    v9 = &a3[(dword_1BBA4A >> 16) - a1];
    v8 += (dword_1BBA4A >> 16) - a1;
  }
  if ( a2 < SHIWORD(dword_1BBA4E) )
  {
    v9 += ((dword_1BBA4E >> 16) - a2) * *(int16_t *)curFlic_1BC2A8;
    v8 += 640 * ((dword_1BBA4E >> 16) - a2);
  }
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= v4 - (*(int *)&v5[2] >> 16) + 1 )
      break;
    sub_148605(v9, v8, *(_DWORD *)v5 - (v6 >> 16) + 1);
    v9 += *(int16_t *)curFlic_1BC2A8;
    v8 += 640;
  }
  return result;
}
// 14861D: could not find valid save-restore pair for ebx
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (001487E0) --------------------------------------------------------
int sub_1487E0(int a1, int a2, _BYTE *a3)
{
  int result; // eax
  int v4; // [esp+0h] [ebp-38h]
  int v5; // [esp+4h] [ebp-34h]
  int v6; // [esp+8h] [ebp-30h]
  int v7; // [esp+Ch] [ebp-2Ch]
  _BYTE *v8; // [esp+18h] [ebp-20h]
  int i; // [esp+1Ch] [ebp-1Ch]
  int j; // [esp+20h] [ebp-18h]
  _BYTE *v11; // [esp+24h] [ebp-14h]
  _BYTE *v12; // [esp+28h] [ebp-10h]
  int v13; // [esp+2Ch] [ebp-Ch]

  v8 = a3;
  v13 = 640 * a2 + drawPage_1BB904 + a1;
  if ( *(int16_t *)curFlic_1BC2A8 + a1 <= (int16_t)dword_1BBA4E )
    v4 = *(int16_t *)curFlic_1BC2A8 + a1;
  else
    v4 = (int16_t)dword_1BBA4E;
  if ( dword_1BBA4A >> 16 <= a1 )
    v5 = a1;
  else
    v5 = dword_1BBA4A >> 16;
  if ( (*(int *)curFlic_1BC2A8 >> 16) + a2 <= (int16_t)dword_1BBA52 )
    v6 = (*(int *)curFlic_1BC2A8 >> 16) + a2;
  else
    v6 = (int16_t)dword_1BBA52;
  if ( dword_1BBA4E >> 16 <= a2 )
    v7 = a2;
  else
    v7 = dword_1BBA4E >> 16;
  if ( dword_1BBA4A >> 16 > a1 )
  {
    v8 = &a3[(dword_1BBA4A >> 16) - a1];
    v13 = (dword_1BBA4A >> 16) + 640 * a2 + drawPage_1BB904;
  }
  if ( dword_1BBA4E >> 16 > a2 )
  {
    v8 += ((dword_1BBA4E >> 16) - a2) * *(int16_t *)curFlic_1BC2A8;
    v13 += 640 * ((dword_1BBA4E >> 16) - a2);
  }
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= v6 - v7 )
      break;
    v11 = v8;
    v12 = (_BYTE *)v13;
    for ( j = 0; j < v4 - v5; ++j )
    {
      if ( *v11 )
      {
        if ( (uint8_t)*v11 >= 0xF0u )
          *v12 = byte_1AB358[256 * (uint8_t)*v11 + (uint8_t)*v12];
        else
          *v12 = *v11;
      }
      ++v12;
      ++v11;
    }
    v8 += *(int16_t *)curFlic_1BC2A8;
    v13 += 640;
  }
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (001489F4) --------------------------------------------------------
int sub_1489F4(int a1, int a2, int *a3)
{
  int result; // eax
  int v4; // [esp+0h] [ebp-40h]
  int v6; // [esp+10h] [ebp-30h]
  int v7; // [esp+10h] [ebp-30h]
  int v8; // [esp+14h] [ebp-2Ch]
  int v9; // [esp+18h] [ebp-28h]
  int v10; // [esp+1Ch] [ebp-24h]
  int v11; // [esp+20h] [ebp-20h]
  int v12; // [esp+24h] [ebp-1Ch]
  int v13; // [esp+28h] [ebp-18h]
  int v14; // [esp+28h] [ebp-18h]
  char *v15; // [esp+2Ch] [ebp-14h]
  int16_t *v16; // [esp+2Ch] [ebp-14h]
  int v17; // [esp+30h] [ebp-10h]
  int v18; // [esp+34h] [ebp-Ch]
  int v19; // [esp+38h] [ebp-8h]

  v9 = a1;
  v10 = a2;
  v11 = 639;
  v12 = 479;
  v15 = (char *)(a3 + 1);
  if ( dword_1BBA4A >> 16 > a1 )
    v9 = dword_1BBA4A >> 16;
  if ( dword_1BBA4E >> 16 > a2 )
    v10 = dword_1BBA4E >> 16;
  if ( (int16_t)dword_1BBA4E < a1 + *(int16_t *)curFlic_1BC2A8 )
    v11 = (int16_t)dword_1BBA4E;
  if ( (int16_t)dword_1BBA52 < a2 + (*(int *)curFlic_1BC2A8 >> 16) )
    v12 = (int16_t)dword_1BBA52;
  v6 = a1;
  v8 = (*a3 >> 16) + a2;
  v17 = drawPage_1BB904 + 640 * v8 + a1;
  v13 = v17;
  if ( a2 + (*(int *)curFlic_1BC2A8 >> 16) >= v12 )
    v4 = v12;
  else
    v4 = (*(int *)curFlic_1BC2A8 >> 16) + a2;
  while ( 1 )
  {
    result = v8;
    if ( v8 > v4 )
      break;
    v18 = *(int16_t *)v15;
    v16 = (int16_t *)(v15 + 2);
    v19 = *v16;
    v15 = (char *)(v16 + 1);
    if ( v18 )
    {
      if ( v8 >= v10 && v6 < v11 )
      {
        v14 = v19 + v13;
        v7 = v19 + v6;
        if ( v7 < v9 )
        {
          v15 += v9 - v7;
          v14 += v9 - v7;
          v18 -= v9 - v7;
          v7 = v9;
        }
        if ( v18 + v7 <= v11 )
        {
          if ( v18 > 0 )
            sub_148605(v15, v14, v18);
        }
        else if ( v11 - v7 > 0 )
        {
          sub_148605(v15, v14, v11 - v7 + 1);
        }
        v6 = v18 + v7;
        v15 += v18;
        v13 = v18 + v14;
      }
      else
      {
        v15 += v18;
      }
    }
    else
    {
      v17 += 640 * v19;
      v13 = v17;
      v6 = a1;
      v8 += v19;
    }
    if ( ((uint8_t)v15 & 1) != 0 )
      ++v15;
  }
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (00148C33) --------------------------------------------------------
int sub_148C33(int a1, int a2, int *a3)
{
  int result; // eax
  int v4; // [esp+0h] [ebp-4Ch]
  int j; // [esp+10h] [ebp-3Ch]
  int i; // [esp+10h] [ebp-3Ch]
  int v8; // [esp+14h] [ebp-38h]
  int v9; // [esp+14h] [ebp-38h]
  int v10; // [esp+18h] [ebp-34h]
  int v11; // [esp+1Ch] [ebp-30h]
  int v12; // [esp+20h] [ebp-2Ch]
  int v13; // [esp+24h] [ebp-28h]
  int v14; // [esp+28h] [ebp-24h]
  _BYTE *v15; // [esp+2Ch] [ebp-20h]
  _BYTE *v16; // [esp+2Ch] [ebp-20h]
  int16_t *v17; // [esp+30h] [ebp-1Ch]
  int16_t *v18; // [esp+30h] [ebp-1Ch]
  int v19; // [esp+34h] [ebp-18h]
  _BYTE *v20; // [esp+38h] [ebp-14h]
  _BYTE *v21; // [esp+3Ch] [ebp-10h]
  int v22; // [esp+40h] [ebp-Ch]
  int v23; // [esp+44h] [ebp-8h]

  v11 = a1;
  v12 = a2;
  v13 = 639;
  v14 = 479;
  v17 = (int16_t *)(a3 + 1);
  if ( dword_1BBA4A >> 16 > a1 )
    v11 = dword_1BBA4A >> 16;
  if ( dword_1BBA4E >> 16 > a2 )
    v12 = dword_1BBA4E >> 16;
  if ( (int16_t)dword_1BBA4E < a1 + (*(int *)curFlic_1BC2A8 >> 16) )
    v13 = (int16_t)dword_1BBA4E;
  if ( (int16_t)dword_1BBA52 < a2 + (*(int *)curFlic_1BC2A8 >> 16) )
    v14 = (int16_t)dword_1BBA52;
  v8 = a1;
  v10 = (*a3 >> 16) + a2;
  v19 = drawPage_1BB904 + 640 * v10 + a1;
  v15 = (_BYTE *)v19;
  if ( a2 + (*(int *)curFlic_1BC2A8 >> 16) >= v14 )
    v4 = v14;
  else
    v4 = (*(int *)curFlic_1BC2A8 >> 16) + a2;
  while ( 1 )
  {
    result = v10;
    if ( v10 > v4 )
      break;
    v22 = *v17;
    v18 = v17 + 1;
    v23 = *v18;
    v17 = v18 + 1;
    if ( v22 )
    {
      if ( v10 >= v12 && v8 < v13 )
      {
        v16 = &v15[v23];
        v9 = v23 + v8;
        if ( v9 < v11 )
        {
          v17 = (int16_t *)((char *)v17 + v11 - v9);
          v16 += v11 - v9;
          v22 -= v11 - v9;
          v9 = v11;
        }
        v20 = v17;
        v21 = v16;
        if ( v22 + v9 <= v13 )
        {
          if ( v22 > 0 )
          {
            for ( i = 0; i < v22; ++i )
            {
              if ( *v20 )
              {
                if ( (uint8_t)*v20 >= 0xF0u )
                  *v21 = byte_1AB358[256 * (uint8_t)*v20 + (uint8_t)*v21];
                else
                  *v21 = *v20;
              }
              ++v20;
              ++v21;
            }
          }
        }
        else if ( v13 - v9 > 0 )
        {
          for ( j = 0; v13 - v9 + 1 > j; ++j )
          {
            if ( *v20 )
            {
              if ( (uint8_t)*v20 >= 0xF0u )
                *v21 = byte_1AB358[256 * (uint8_t)*v20 + (uint8_t)*v21];
              else
                *v21 = *v20;
            }
            ++v20;
            ++v21;
          }
        }
        v8 = v22 + v9;
        v17 = (int16_t *)((char *)v17 + v22);
        v15 = &v16[v22];
      }
      else
      {
        v17 = (int16_t *)((char *)v17 + v22);
      }
    }
    else
    {
      v19 += 640 * v23;
      v15 = (_BYTE *)v19;
      v8 = a1;
      v10 += v23;
    }
    if ( ((uint8_t)v17 & 1) != 0 )
      v17 = (int16_t *)((char *)v17 + 1);
  }
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (00148F57) --------------------------------------------------------
int sub_148F57( int a1, int a2, int a3)
{
  int16_t v3; // ax
  int result; // eax
  int16_t v5; // ax
  int v6; // [esp+0h] [ebp-A4h]
  int v7; // [esp+4h] [ebp-A0h]
  int v8; // [esp+4h] [ebp-A0h]
  int v9; // [esp+14h] [ebp-90h]
  int v10; // [esp+1Ch] [ebp-88h]
  int v11; // [esp+1Ch] [ebp-88h]
  int v12; // [esp+24h] [ebp-80h]
  int v13; // [esp+28h] [ebp-7Ch]
  int v14; // [esp+2Ch] [ebp-78h]
  int v15; // [esp+30h] [ebp-74h]
  int v16; // [esp+3Ch] [ebp-68h]
  int v17; // [esp+40h] [ebp-64h]
  int v18; // [esp+48h] [ebp-5Ch]
  int16_t v19; // [esp+5Ch] [ebp-48h]
  int16_t v20; // [esp+60h] [ebp-44h]
  int16_t v21; // [esp+64h] [ebp-40h]
  int16_t v22; // [esp+68h] [ebp-3Ch]
  int16_t v23; // [esp+6Ch] [ebp-38h]
  int16_t v24; // [esp+70h] [ebp-34h]
  int16_t v25; // [esp+74h] [ebp-30h]
  int16_t v26; // [esp+78h] [ebp-2Ch]
  int16_t v27; // [esp+88h] [ebp-1Ch]
  int16_t v28; // [esp+8Ch] [ebp-18h]
  int16_t v29; // [esp+98h] [ebp-Ch]

  v17 = 100000000;
  v29 = *(_WORD *)curFlic_1BC2A8;
  if ( a1 < SHIWORD(dword_1BBA4A) )
  {
    v19 = HIWORD(dword_1BBA4A) - a1;
    v20 = HIWORD(dword_1BBA4A);
  }
  else
  {
    v19 = 0;
    v20 = a1;
  }
  if ( a2 < SHIWORD(dword_1BBA4E) )
  {
    v21 = HIWORD(dword_1BBA4E) - a2;
    v22 = HIWORD(dword_1BBA4E);
  }
  else
  {
    v21 = 0;
    v22 = a2;
  }
  if ( (int16_t)(v29 + a1 - 1) >= (int16_t)dword_1BBA4E )
    v23 = dword_1BBA4E - v20 + 1;
  else
    v23 = v29 + a1 - v20;
  if ( (int16_t)(*(_WORD *)(curFlic_1BC2A8 + 2) + a2 - 1) >= (int16_t)dword_1BBA52 )
    v24 = dword_1BBA52 - v22 + 1;
  else
    v24 = *(_WORD *)(curFlic_1BC2A8 + 2) + a2 - v22;
  v10 = *(uint16_t *)(a3 + 2);
  v12 = a1 + v22 * HIDWORD(qword_184530);
  v9 = v12;
  v14 = 2;
  while ( v21 > v10 )
  {
    v3 = *(_WORD *)(a3 + 2 * v14);
    if ( v3 )
      v14 += (v3 + 1) / 2;
    else
      v10 += *(uint16_t *)(a3 + 2 * v14 + 2);
    v14 += 2;
  }
  if ( v21 < v10 )
  {
    v12 += HIDWORD(qword_184530) * (v10 - v21);
    v9 = v12;
  }
  v11 = v10 - v21;
  v18 = v19 + v12;
  v6 = v23 + v19 + v12;
  v16 = v9;
  v15 = 0;
  while ( 1 )
  {
    result = v24;
    if ( v24 <= v11 )
      break;
    v27 = *(_WORD *)(a3 + 2 * v14);
    v5 = *(_WORD *)(a3 + 2 * v14 + 2);
    v28 = v5;
    v14 += 2;
    if ( v27 )
    {
      v9 += v5;
      v13 = 2 * v14;
      v7 = v27 + v9;
      if ( v9 < v6 )
      {
        if ( v9 < v18 )
        {
          v25 = v18 - v9;
          if ( (int16_t)(v18 - v9) > v27 )
            v25 = v27;
          v13 += v25;
          v9 += v25;
        }
        v26 = v6 - v9;
        if ( v9 + (int16_t)(v6 - v9) >= v7 )
          v26 = v7 - v9;
        v8 = v26 + v9;
        while ( v9 < v8 )
        {
          if ( !v15 )
          {
            v16 = v9;
            v15 = 1;
          }
          v17 = v9;
          *(_BYTE *)(v9 + drawPage_1BB904) = *(_BYTE *)(v13 + a3);
          ++v13;
          ++v9;
        }
      }
      v14 += (v27 + 1) / 2;
    }
    else
    {
      v11 += v5;
      if ( v15 == 1 )
        sub_125FFB(v16 % 640, v16 / 640, v17 % 640);
      v12 += 640 * v28;
      v9 = v12;
      v18 = v19 + v12;
      v6 = v23 + v19 + v12;
      v16 = v12;
      v15 = 0;
    }
  }
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


