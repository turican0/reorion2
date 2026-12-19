#include <stdarg.h>
#include "orion_common.h"

/* windows, fill, pixels, frames, shading (0x128AB6 - 0x129FF9) */

//----- (00128AB6) --------------------------------------------------------
int SetWindow_128AB6( int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int result; // eax
  int16_t v6; // [esp+0h] [ebp-10h]
  int16_t v7; // [esp+4h] [ebp-Ch]
  int16_t v8; // [esp+8h] [ebp-8h]
  int v9; // [esp+Ch] [ebp-4h]

  v6 = a1;
  v7 = a2;
  v8 = a3;
  v9 = a4;
  if ( a1 < 0 )
    v6 = 0;
  if ( a2 < 0 )
    v7 = 0;
  // PORT (vlna 26 pokr. 55): TADY SE ZTRACELY ROLUJICI TITULKY V MENU.
  // Dolni hrana orezoveho obdelniku vychazela -1 misto 422 (zmereno:
  // `blit.orez_dolni -1`), takze `FlicDraw_12A478` zahodilo KAZDY blit s y > -1.
  // asm (SetWindow_128AB6, loc_128B09):
  //     movsx eax, word ptr [ebp+var_4]   ; (int16_t)a4
  //     cmp   eax, dword ptr unk_17C538   ; = C adresa 0x184538 = vyska obrazovky
  //     jl    short loc_128B1F
  //     mov   ax, word ptr unk_17C538     ; prepise jen AX
  //     dec   eax
  // Dekompilat misto symbolu na 0x184538 napsal
  // "*(int *)((char *)&dword_184536 + 2)", coz je sice tataz ADRESA, ale jen
  // v originale, kde ty globaly lezi za sebou. V portu je `dword_184536`
  // samostatny objekt, takze se cetlo smeti za nim - porovnani vyslo true a
  // dolni hrana se prepsala na `0 - 1`. Spravny symbol port uz ma:
  // `screenHeight_184538` (vytknut ve vlne 11).
  // Stejny vzor je o dva radky vys u prave hrany ("HIWORD(dword_184532)"
  // misto dolniho slova `HIDWORD(qword_184530)`) - taky opraveno; neprojevilo
  // se to jen proto, ze se na nej sahne az kdyz a3 prekroci sirku obrazovky.
  // VLNA 78: uplne stejny vzor byl jeste na CTYRECH dalsich mistech
  // (PrintDisplay_1212EB, sub_125FFB, sub_126224, ResetWindow_128BE7) - viz komentar
  // u PrintDisplay_1212EB.
  if ( (int16_t)a3 >= (int)HIDWORD(qword_184530) )
    v8 = (int16_t)((uint16_t)HIDWORD(qword_184530) - 1);
  v4 = (int16_t)a4;
  if ( (int16_t)a4 >= screenHeight_184538 )
  {
    LOWORD(v4) = (uint16_t)screenHeight_184538;
    v9 = v4 - 1;
  }
  HIWORD(dword_1BBA4A) = v6;
  HIWORD(dword_1BBA4E) = v7;
  LOWORD(dword_1BBA4E) = v8;
  result = v9;
  LOWORD(dword_1BBA52) = v9;
  return result;
}
// 184532: using guessed type int dword_184532;
// 184536: using guessed type int dword_184536;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00128B49) --------------------------------------------------------
int16_t SaveWindow_128B49()
{
  int16_t result; // ax

  word_1BC294 = HIWORD(dword_1BBA4A);
  dword_1BC296 = dword_1BBA4E;
  result = dword_1BBA52;
  word_1BC29A = dword_1BBA52;
  return result;
}
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC294: using guessed type int16_t word_1BC294;
// 1BC296: using guessed type int dword_1BC296;
// 1BC29A: using guessed type int16_t word_1BC29A;


//----- (00128B98) --------------------------------------------------------
int16_t RestoreWindow_128B98()
{
  int16_t result; // ax

  HIWORD(dword_1BBA4A) = word_1BC294;
  dword_1BBA4E = dword_1BC296;
  result = word_1BC29A;
  LOWORD(dword_1BBA52) = word_1BC29A;
  return result;
}
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC294: using guessed type int16_t word_1BC294;
// 1BC296: using guessed type int dword_1BC296;
// 1BC29A: using guessed type int16_t word_1BC29A;


//----- (00128BE7) --------------------------------------------------------
int16_t ResetWindow_128BE7()
{
  int16_t result; // ax

  HIWORD(dword_1BBA4A) = 0;
  dword_1BBA4E = (uint16_t)((int16_t)HIDWORD(qword_184530) - 1);
  result = (int16_t)screenHeight_184538 - 1;
  LOWORD(dword_1BBA52) = (int16_t)screenHeight_184538 - 1;
  return result;
}
// 184532: using guessed type int dword_184532;
// 184536: using guessed type int dword_184536;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00128C32) --------------------------------------------------------
extern unsigned g_blitCount; /* PORT (wave 25r-4): defined at sub_125814 */
char Fill_128C32(int a1, int a2, int a3, int a4, int a5)
{
  char result; // al
  int v6 = 0; // eax
  int v7 = 0; // eax
  int v8 = 0; // eax
  int v9 = 0; // eax
  int v10; // [esp+24h] [ebp-3Ch]
  int v11; // [esp+28h] [ebp-38h]
  unsigned int v12; // [esp+34h] [ebp-2Ch]
  int v13; // [esp+38h] [ebp-28h]
  unsigned int v14; // [esp+3Ch] [ebp-24h]
  int v15; // [esp+40h] [ebp-20h]
  int v16; // [esp+4Ch] [ebp-14h]
  int v17; // [esp+50h] [ebp-10h] BYREF
  int v18; // [esp+54h] [ebp-Ch] BYREF
  int v19; // [esp+58h] [ebp-8h] BYREF
  int v20; // [esp+5Ch] [ebp-4h] BYREF

  // PORT (wave 25r-2): full-screen-clear diagnostic. At the MICRO PROSE ->
  // cinematic transition the original blits a screen cleared to index 0
  // (reference frame 49: distinct_pix=2, top_pix=0 over 75% of the screen),
  // while the port keeps index 255 and the previous scene's pixels, so the
  // cinematic then decodes ON TOP of stale content (241 distinct values in
  // the video rect versus the original's 111). This logs every full-screen
  // fill so it can be checked whether the clear happens at all.
  if ( (int16_t)a1 == 0 && (int16_t)a2 == 0 && (int16_t)a3 == 639 && (int16_t)a4 == 479 )
  {
    PortDebug_Checkpoint("128C32.fullscreen_fill_color", a5);
    // The dirty-span marking (sub_138CEE) that makes the blit actually copy
    // the cleared background to the screen only runs when this is >= 2.
    PortDebug_Checkpoint("128C32.dword_1BBA28", dword_1BBA28);
    PortDebug_Checkpoint("128C32.at_blit_no", (int)g_blitCount);
    // Which surface does the clear land on? In the original the first
    // full-screen clear at blit 81 targets the SECONDARY buffer (0x49E044)
    // and CopyBackToOff_124E36 then copies secondary -> primary, which is what turns
    // the background from 0xFF to 0x00. Filling the PRIMARY instead would be
    // undone by that very copy.
    PortDebug_Checkpoint("128C32.target_is_primary", drawPage_1BB904 == offPage_1BB90C);
    PortDebug_Checkpoint("128C32.target_is_secondary", drawPage_1BB904 == backPage_1BB8FC);
  }

  v18 = a1;
  v17 = a2;
  v20 = a3;
  v19 = a4;
  if ( (int16_t)a1 > (int16_t)a3 )
    SwapWord_133111((int16_t *)&v18, (int16_t *)&v20);
  if ( (int16_t)v17 > (int16_t)v19 )
    SwapWord_133111((int16_t *)&v17, (int16_t *)&v19);
  if ( clippingEnabled_1845D8 == 1 )
  {
    result = v18;
    if ( (int16_t)v18 >= (int16_t)dword_1BBA4E )
      return result;
    result = v20;
    if ( (int16_t)v20 <= SHIWORD(dword_1BBA4A) )
      return result;
    result = v17;
    if ( (int16_t)v17 >= (int16_t)dword_1BBA52 )
      return result;
    result = v19;
    if ( (int16_t)v19 <= SHIWORD(dword_1BBA4E) )
      return result;
    HIWORD(v6) = HIWORD(v18);
    if ( (int16_t)v18 < SHIWORD(dword_1BBA4A) )
    {
      LOWORD(v6) = HIWORD(dword_1BBA4A);
      v18 = v6;
    }
    HIWORD(v7) = HIWORD(v17);
    if ( (int16_t)v17 < SHIWORD(dword_1BBA4E) )
    {
      LOWORD(v7) = HIWORD(dword_1BBA4E);
      v17 = v7;
    }
    HIWORD(v8) = HIWORD(v20);
    if ( (int16_t)v20 > (int16_t)dword_1BBA4E )
    {
      LOWORD(v8) = dword_1BBA4E;
      v20 = v8;
    }
    HIWORD(v9) = HIWORD(v19);
    if ( (int16_t)v19 > (int16_t)dword_1BBA52 )
    {
      LOWORD(v9) = dword_1BBA52;
      v19 = v9;
    }
  }
  if ( dword_1BBA28 >= 2 )
    sub_138CEE((int16_t)v18, (int16_t)v17, (int16_t)v20, (int16_t)v19);
  v10 = (int)((int16_t)v18
            - (__CFSHL__((uint64_t)(int16_t)v18 >> 32, 2)
             + 4 * ((uint64_t)(int16_t)v18 >> 32))) >> 2;
  v11 = (int)((int16_t)v20
            - (__CFSHL__((uint64_t)(int16_t)v20 >> 32, 2)
             + 4 * ((uint64_t)(int16_t)v20 >> 32))) >> 2;
  if ( v10 == v11 )
    return sub_14759C(
             a5,
             (char *)((int16_t)v18 + (int16_t)v17 * HIDWORD(qword_184530) + drawPage_1BB904),
             (int16_t)v20 - (int16_t)v18 + 1,
             (int16_t)v19 - (int16_t)v17 + 1);
  v12 = 4 - (v18 & 3);
  v13 = v11 - v10 - 1;
  v14 = (v20 & 3) + 1;
  if ( v12 == 4 )
  {
    v12 = 0;
    v13 = v11 - v10;
  }
  if ( (v20 & 3) == 3 )
  {
    v14 = 0;
    ++v13;
  }
  v15 = (int16_t)v17 * HIDWORD(qword_184530);
  result = v17;
  v16 = (int16_t)v19 - (int16_t)v17 + 1;
  if ( v12 )
  {
    sub_14759C(a5, (char *)(v15 + (int16_t)v18 + drawPage_1BB904), v12, v16);
    result = sub_1475BB(a5, (char *)(v15 + 4 * v10 + 4 + drawPage_1BB904), v13, v16);
  }
  else if ( v13 )
  {
    result = sub_1475BB(a5, (char *)(drawPage_1BB904 + v15 + 4 * v10), v13, v16);
  }
  if ( v14 )
    return sub_14759C(a5, (char *)(drawPage_1BB904 + v15 + 4 * v11), v14, v16);
  return result;
}
// 184532: using guessed type int dword_184532;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00128EDE) --------------------------------------------------------
char sub_128EDE( int a1, int a2, int a3, int a4, int a5, int a6)
{
  char result; // al
  int v7; // [esp+28h] [ebp-3Ch]
  int v8; // [esp+2Ch] [ebp-38h]
  int v9; // [esp+30h] [ebp-34h]
  unsigned int v10; // [esp+34h] [ebp-30h]
  int v11; // [esp+38h] [ebp-2Ch]
  unsigned int v12; // [esp+3Ch] [ebp-28h]
  int v13; // [esp+40h] [ebp-24h]
  int v14; // [esp+48h] [ebp-1Ch]
  int16_t v15; // [esp+54h] [ebp-10h]
  int16_t v16; // [esp+58h] [ebp-Ch]
  int16_t v17; // [esp+5Ch] [ebp-8h]
  int16_t v18; // [esp+60h] [ebp-4h]

  v18 = a1;
  v17 = a2;
  v15 = a3;
  v16 = a4;
  v9 = (a6 << 8) + a5;
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( a1 < SHIWORD(dword_1BBA4A) )
      v18 = HIWORD(dword_1BBA4A);
    if ( a2 < SHIWORD(dword_1BBA4E) )
      v17 = HIWORD(dword_1BBA4E);
    if ( a3 > (int16_t)dword_1BBA4E )
      v15 = dword_1BBA4E;
    if ( a4 > (int16_t)dword_1BBA52 )
      v16 = dword_1BBA52;
  }
  result = v18;
  if ( v18 <= v15 )
  {
    result = v17;
    if ( v17 <= v16 )
    {
      if ( dword_1BBA28 >= 2 )
        sub_138CEE(v18, v17, v15, v16);
      v7 = (int)(v18 - (__CFSHL__((uint64_t)v18 >> 32, 2) + 4 * ((uint64_t)v18 >> 32))) >> 2;
      v8 = (int)(v15 - (__CFSHL__((uint64_t)v15 >> 32, 2) + 4 * ((uint64_t)v15 >> 32))) >> 2;
      if ( v7 == v8 )
      {
        return sub_1475EB(v9, (char *)(v18 + v17 * HIDWORD(qword_184530) + drawPage_1BB904), v15 - v18 + 1, v16 - v17 + 1);
      }
      else
      {
        v10 = 4 - (v18 & 3);
        v11 = v8 - v7 - 1;
        v12 = (v15 & 3) + 1;
        if ( v10 == 4 )
        {
          v10 = 0;
          v11 = v8 - v7;
        }
        if ( (v15 & 3) == 3 )
        {
          v12 = 0;
          ++v11;
        }
        v13 = v17 * HIDWORD(qword_184530);
        result = v17;
        v14 = v16 - v17 + 1;
        if ( v10 )
        {
          sub_1475EB(v9, (char *)(v13 + v18 + drawPage_1BB904), v10, v14);
          result = sub_14760C(v9, (char *)(v13 + 4 * v7 + 4 + drawPage_1BB904), v11, v14);
        }
        else if ( v11 )
        {
          result = sub_14760C(v9, (char *)(drawPage_1BB904 + v13 + 4 * v7), v11, v14);
        }
        if ( v12 )
          return sub_1475EB(v9, (char *)(drawPage_1BB904 + v13 + 4 * v8), v12, v14);
      }
    }
  }
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00129130) --------------------------------------------------------
int sub_129130(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7 = 0; // eax
  int v8 = 0; // eax
  int v9 = 0; // eax
  int v10 = 0; // eax
  int result; // eax
  int v12; // [esp+0h] [ebp-64h]
  int v13; // [esp+2Ch] [ebp-38h]
  int v14; // [esp+30h] [ebp-34h]
  unsigned int v15; // [esp+38h] [ebp-2Ch]
  int v16; // [esp+3Ch] [ebp-28h]
  unsigned int v17; // [esp+40h] [ebp-24h]
  int v18; // [esp+48h] [ebp-1Ch]
  int v19; // [esp+50h] [ebp-14h]
  int v20; // [esp+54h] [ebp-10h] BYREF
  int v21; // [esp+58h] [ebp-Ch] BYREF
  int v22; // [esp+5Ch] [ebp-8h] BYREF
  int v23; // [esp+60h] [ebp-4h] BYREF

  v23 = a1;
  v22 = a2;
  v20 = a3;
  v21 = a4;
  v14 = (a7 << 16) + (a6 << 8) + a5;
  if ( (int16_t)a1 > (int16_t)a3 )
    SwapWord_133111((int16_t *)&v23, (int16_t *)&v20);
  if ( (int16_t)v22 > (int16_t)v21 )
    SwapWord_133111((int16_t *)&v22, (int16_t *)&v21);
  if ( clippingEnabled_1845D8 == 1 )
  {
    HIWORD(v7) = HIWORD(v23);
    if ( (int16_t)v23 < SHIWORD(dword_1BBA4A) )
    {
      LOWORD(v7) = HIWORD(dword_1BBA4A);
      v23 = v7;
    }
    HIWORD(v8) = HIWORD(v22);
    if ( (int16_t)v22 < SHIWORD(dword_1BBA4E) )
    {
      LOWORD(v8) = HIWORD(dword_1BBA4E);
      v22 = v8;
    }
    HIWORD(v9) = HIWORD(v20);
    if ( (int16_t)v20 > (int16_t)dword_1BBA4E )
    {
      LOWORD(v9) = dword_1BBA4E;
      v20 = v9;
    }
    HIWORD(v10) = HIWORD(v21);
    if ( (int16_t)v21 > (int16_t)dword_1BBA52 )
    {
      LOWORD(v10) = dword_1BBA52;
      v21 = v10;
    }
  }
  if ( dword_1BBA28 >= 2 )
    sub_138CEE((int16_t)v23, (int16_t)v22, (int16_t)v20, (int16_t)v21);
  v13 = (int)((int16_t)v23
            - (__CFSHL__((uint64_t)(int16_t)v23 >> 32, 2)
             + 4 * ((uint64_t)(int16_t)v23 >> 32))) >> 2;
  v12 = (int)((int16_t)v20
            - (__CFSHL__((uint64_t)(int16_t)v20 >> 32, 2)
             + 4 * ((uint64_t)(int16_t)v20 >> 32))) >> 2;
  if ( v13 == v12 )
    return sub_14765E(
             v14,
             (char *)((int16_t)v23 + (int16_t)v22 * HIDWORD(qword_184530) + drawPage_1BB904),
             (int16_t)v20 - (int16_t)v23 + 1,
             (int16_t)v21 - (int16_t)v22 + 1);
  v15 = 4 - (v23 & 3);
  v16 = v12 - v13 - 1;
  v17 = (v20 & 3) + 1;
  if ( v15 == 4 )
  {
    v15 = 0;
    v16 = v12 - v13;
  }
  if ( (v20 & 3) == 3 )
  {
    v17 = 0;
    ++v16;
  }
  v19 = (int16_t)v22 * HIDWORD(qword_184530);
  result = (int16_t)v22;
  v18 = (int16_t)v21 - (int16_t)v22 + 1;
  if ( v15 )
  {
    sub_14765E(v14, (char *)(v19 + (int16_t)v23 + drawPage_1BB904), v15, v18);
    result = sub_147698(v14, (char *)(v19 + 4 * v13 + 4 + drawPage_1BB904), v16, v18);
  }
  else if ( v16 )
  {
    result = sub_147698(v14, (char *)(drawPage_1BB904 + v19 + 4 * v13), v16, v18);
  }
  if ( v17 )
    return sub_14765E(v14, (char *)(drawPage_1BB904 + v19 + 4 * v12), v17, v18);
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00129399) --------------------------------------------------------
char sub_129399(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7 = 0; // eax
  int v8 = 0; // eax
  int v9 = 0; // eax
  int v10 = 0; // eax
  int i; // [esp+8h] [ebp-5Ch]
  int v13; // [esp+20h] [ebp-44h]
  int v14; // [esp+54h] [ebp-10h] BYREF
  int v15; // [esp+58h] [ebp-Ch] BYREF
  int v16; // [esp+5Ch] [ebp-8h] BYREF
  int v17; // [esp+60h] [ebp-4h] BYREF

  v17 = a1;
  v16 = a2;
  v14 = a3;
  v15 = a4;
  if ( (int16_t)a1 > (int16_t)a3 )
    SwapWord_133111((int16_t *)&v17, (int16_t *)&v14);
  if ( (int16_t)v16 > (int16_t)v15 )
    SwapWord_133111((int16_t *)&v16, (int16_t *)&v15);
  if ( clippingEnabled_1845D8 == 1 )
  {
    HIWORD(v7) = HIWORD(v17);
    if ( (int16_t)v17 < SHIWORD(dword_1BBA4A) )
    {
      LOWORD(v7) = HIWORD(dword_1BBA4A);
      v17 = v7;
    }
    HIWORD(v8) = HIWORD(v16);
    if ( (int16_t)v16 < SHIWORD(dword_1BBA4E) )
    {
      LOWORD(v8) = HIWORD(dword_1BBA4E);
      v16 = v8;
    }
    HIWORD(v9) = HIWORD(v14);
    if ( (int16_t)v14 > (int16_t)dword_1BBA4E )
    {
      LOWORD(v9) = dword_1BBA4E;
      v14 = v9;
    }
    HIWORD(v10) = HIWORD(v15);
    if ( (int16_t)v15 > (int16_t)dword_1BBA52 )
    {
      LOWORD(v10) = dword_1BBA52;
      v15 = v10;
    }
  }
  if ( dword_1BBA28 >= 2 )
    sub_138CEE((int16_t)v17, (int16_t)v16, (int16_t)v14, (int16_t)v15);
  dword_1BD09C = (int)&byte_1BC89C;
  sub_1380E0(a6, a7);
  v13 = HIDWORD(qword_184530) - ((int16_t)v14 - (int16_t)v17 + 1);
  for ( i = 0; i < 256; ++i )
    *(_BYTE *)(i + dword_1BD09C) = *(_BYTE *)(a5 + *(uint8_t *)(i + dword_1BD09C));
  return sub_147E61(
           (char *)(drawPage_1BB904 + HIDWORD(qword_184530) * (int16_t)v16 + (int16_t)v17),
           dword_1BD09C,
           v13,
           (int16_t)v14 - (int16_t)v17 + 1,
           (int16_t)v15 - (int16_t)v16 + 1);
}
// 129399: could not find valid save-restore pair for ebx
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC89C: using guessed type char byte_1BC89C;
// 1BD09C: using guessed type int dword_1BD09C;


//----- (0012972D) --------------------------------------------------------
char PutPixel_12972D( int a1, int a2, int a3)
{
  int16_t v4; // [esp+0h] [ebp-Ch]

  v4 = a1;
  if ( clippingEnabled_1845D8 != 1
    || a1 >= SHIWORD(dword_1BBA4A)
    && (LOBYTE(a1) = a2, a2 >= SHIWORD(dword_1BBA4E))
    && (LOBYTE(a1) = v4, v4 <= (int16_t)dword_1BBA4E)
    && (LOBYTE(a1) = a2, a2 <= (int16_t)dword_1BBA52) )
  {
    if ( dword_1BBA28 >= 2 )
      sub_125E13(v4, a2);
    LOBYTE(a1) = a3;
    *(_BYTE *)(drawPage_1BB904 + v4 + HIDWORD(qword_184530) * a2) = a3;
  }
  return a1;
}
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (001297C3) --------------------------------------------------------
int DrawFrame_1297C3( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  int i; // [esp+0h] [ebp-14h]

  for ( i = 0; ; ++i )
  {
    result = a5;
    if ( a5 <= i )
      break;
    DrawLine_134D2D((int16_t)(i + a1), (int16_t)(i + a2), (int16_t)(a3 + a1 - 1 - i), (int16_t)(i + a2), a6);
    DrawLine_134D2D((int16_t)(i + a1), (int16_t)(i + a2), (int16_t)(i + a1), (int16_t)(a4 + a2 - 1 - i), a6);
    DrawLine_134D2D(
      (int16_t)(a3 + a1 - 1 - i),
      (int16_t)(i + a2),
      (int16_t)(a3 + a1 - 1 - i),
      (int16_t)(a4 + a2 - 1 - i),
      a6);
    DrawLine_134D2D(
      (int16_t)(i + a1),
      (int16_t)(a4 + a2 - 1 - i),
      (int16_t)(a3 + a1 - 1 - i),
      (int16_t)(a4 + a2 - 1 - i),
      a6);
  }
  return result;
}


//----- (001298DE) --------------------------------------------------------
char ShadeRect_1298DE( int a1, int a2, int a3, int a4)
{
  return RemapRect_12991D(a1, a2, a3, a4, 0);
}


//----- (0012991D) --------------------------------------------------------
char RemapRect_12991D(int a1, int a2, int a3, int a4, int a5)
{
  int v5 = 0; // eax
  int v6 = 0; // eax
  int v7 = 0; // eax
  int v8 = 0; // eax
  char result; // al
  int v10; // [esp+24h] [ebp-3Ch]
  int v11; // [esp+28h] [ebp-38h]
  int v12; // [esp+34h] [ebp-2Ch]
  int v13; // [esp+3Ch] [ebp-24h]
  int v14; // [esp+40h] [ebp-20h]
  int v15; // [esp+4Ch] [ebp-14h]
  int v16; // [esp+50h] [ebp-10h] BYREF
  int v17; // [esp+54h] [ebp-Ch] BYREF
  int v18; // [esp+58h] [ebp-8h] BYREF
  int v19; // [esp+5Ch] [ebp-4h] BYREF

  v17 = a1;
  v16 = a2;
  v19 = a3;
  v18 = a4;
  if ( (int16_t)a1 > (int16_t)a3 )
    SwapWord_133111((int16_t *)&v17, (int16_t *)&v19);
  if ( (int16_t)v16 > (int16_t)v18 )
    SwapWord_133111((int16_t *)&v16, (int16_t *)&v18);
  if ( clippingEnabled_1845D8 == 1 )
  {
    HIWORD(v5) = HIWORD(v17);
    if ( (int16_t)v17 < SHIWORD(dword_1BBA4A) )
    {
      LOWORD(v5) = HIWORD(dword_1BBA4A);
      v17 = v5;
    }
    HIWORD(v6) = HIWORD(v16);
    if ( (int16_t)v16 < SHIWORD(dword_1BBA4E) )
    {
      LOWORD(v6) = HIWORD(dword_1BBA4E);
      v16 = v6;
    }
    HIWORD(v7) = HIWORD(v19);
    if ( (int16_t)v19 > (int16_t)dword_1BBA4E )
    {
      LOWORD(v7) = dword_1BBA4E;
      v19 = v7;
    }
    HIWORD(v8) = HIWORD(v18);
    if ( (int16_t)v18 > (int16_t)dword_1BBA52 )
    {
      LOWORD(v8) = dword_1BBA52;
      v18 = v8;
    }
  }
  if ( dword_1BBA28 >= 2 )
    sub_138CEE((int16_t)v17, (int16_t)v16, (int16_t)v19, (int16_t)v18);
  v10 = (int)((int16_t)v17
            - (__CFSHL__((uint64_t)(int16_t)v17 >> 32, 2)
             + 4 * ((uint64_t)(int16_t)v17 >> 32))) >> 2;
  v11 = (int)((int16_t)v19
            - (__CFSHL__((uint64_t)(int16_t)v19 >> 32, 2)
             + 4 * ((uint64_t)(int16_t)v19 >> 32))) >> 2;
  if ( v10 == v11 )
    return sub_147723(
             (int)&remapTables_1BA358[256 * a5],
             (_BYTE *)((int16_t)v17 + HIDWORD(qword_184530) * (int16_t)v16 + drawPage_1BB904),
             (int16_t)v19 - (int16_t)v17 + 1,
             (int16_t)v18 - (int16_t)v16 + 1);
  v12 = 4 - (v17 & 3);
  v13 = v19 & 3;
  v14 = (int16_t)v16 * HIDWORD(qword_184530);
  result = v16;
  v15 = (int16_t)v18 - (int16_t)v16 + 1;
  if ( v12 == 4 )
  {
    if ( v11 - v10 != 1 )
      result = sub_147760((int)remapTables_1BA358, (_BYTE *)(v14 + 4 * v10 + drawPage_1BB904), v11 - v10, v15);
  }
  else
  {
    sub_147723((int)remapTables_1BA358, (_BYTE *)(drawPage_1BB904 + v14 + (int16_t)v17), v12, v15);
    result = sub_147760((int)remapTables_1BA358, (_BYTE *)(v14 + 4 * v10 + 4 + drawPage_1BB904), v11 - v10 - 1, v15);
  }
  if ( v13 )
    return sub_147723((int)remapTables_1BA358, (_BYTE *)(v14 + 4 * v11 + drawPage_1BB904), v13, v15);
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00129B84) --------------------------------------------------------
char sub_129B84( int a1, int a2, int a3, int a4,
        unsigned int a5,
        uint8_t *a6, int a7,
        int a8,
        int a9)
{
  if ( a5 < 3 )
  {
    if ( a5 == 1 )
      LOBYTE(a1) = Fill_128C32(a1, a2, a3, a4, *a6);
  }
  else if ( a5 <= 3 )
  {
    LOBYTE(a1) = RemapRect_12991D(a1, a2, a3, a4, 0);
  }
  else if ( a5 >= 0xF )
  {
    if ( a5 <= 0xF )
    {
      LOBYTE(a1) = RemapRect_12991D(a1, a2, a3, a4, *a6);
    }
    else if ( a5 == 16 )
    {
      LOBYTE(a1) = sub_129399(a1, a2, a3, a4, (int)a6, a7, 0);
    }
  }
  return a1;
}


//----- (00129C88) --------------------------------------------------------
void *sub_129C88()
{
  return &unk_1BC29C;
}


//----- (00129C8E) --------------------------------------------------------
void *sub_129C8E()
{
  return &unk_1BC2A0;
}


//----- (00129FF9) --------------------------------------------------------
int sub_129FF9( int a1, int a2, int a3)
{
  int v3; // edx
  int result; // eax
  int64_t v5; // [esp+0h] [ebp-38h]
  char *v6; // [esp+8h] [ebp-30h]
  int v7; // [esp+14h] [ebp-24h]
  int *v8; // [esp+20h] [ebp-18h]
  int16_t v11; // [esp+30h] [ebp-8h]
  int16_t v12; // [esp+34h] [ebp-4h]

  v7 = 0;
  curFlic_1BC2A8 = a3;
  v12 = *(_WORD *)a3 + a1 - 1;
  v11 = *(_WORD *)(a3 + 2) + a2 - 1;
  if ( (*(_BYTE *)(a3 + 11) & 0x10) != 0 )
    sub_12AE00();
  v3 = curFlic_1BC2A8;
  v8 = (int *)(curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16)));
  if ( clippingEnabled_1845D8 )
  {
    if ( a1 > (int16_t)dword_1BBA4E
      || a2 > (int16_t)dword_1BBA52
      || v12 < SHIWORD(dword_1BBA4A)
      || v11 < SHIWORD(dword_1BBA4E) )
    {
      goto LABEL_54;
    }
    if ( a1 < SHIWORD(dword_1BBA4A)
      || a2 < SHIWORD(dword_1BBA4E)
      || v12 > (int16_t)dword_1BBA4E
      || v11 > (int16_t)dword_1BBA52 )
    {
      v7 = 1;
    }
  }
  if ( v7 )
  {
    if ( word_1845DA )
    {
      if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 3) == 0 )
        sub_148F57(a1, a2, (int)v8);
    }
    else
    {
      if ( dword_1BBA28 >= 2 )
      {
        v3 = a2;
        sub_138CEE(a1, a2, v12, v11);
      }
      switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
      {
        case 0:
          if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
            sub_148C33(a1, a2, v8);
          else
            sub_1489F4(a1, a2, v8);
          break;
        case 1:
          if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
            sub_1487E0(a1, a2, v8);
          else
            sub_14861D(a1, a2, (char *)v8);
          break;
        case 2:
          ExitWithMessage_126487(aScreenBackgrou, v3);
        case 3:
          ExitWithMessage_126487(aRefreshMaskCan, v3);
        default:
          break;
      }
    }
  }
  else
  {
    if ( dword_1BBA28 >= 2 )
    {
      v3 = a2;
      sub_138CEE(a1, a2, *(int16_t *)curFlic_1BC2A8 + a1 - 1, a2 + (*(int *)curFlic_1BC2A8 >> 16) - 1);
    }
    if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
    {
      switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
      {
        case 0:
          sub_12AAA1(a1, a2, (int)v8);
          break;
        case 1:
          sub_12ABCC(a1, a2, (int)v8);
          break;
        case 2:
          if ( dword_1BBA42 >> 16 == 1 )
            sub_12B501((int)v8);
          else
            sub_12B3E0((int)v8);
          if ( dword_1BBA28 >= 2 )
            sub_138CEE(0, 0, 639, 479);
          break;
        case 3:
          ExitWithMessage_126487(aRefreshMaskCan, v3);
        default:
          break;
      }
    }
    else
    {
      LOBYTE(v6) = *(_BYTE *)(curFlic_1BC2A8 + 11) & 3;
      switch ( (char)v6 )
      {
        case 0:
          sub_14852C((int16_t)a1, (int16_t)a2, (int)(intptr_t)v8); // wave 20: args from original asm
          break;
        case 1:
          sub_1485B3((int16_t)a1, (int16_t)a2, (char *)v8); // wave 20
          break;
        case 2:
          if ( dword_1BBA42 >> 16 == 1 )
            sub_12B2D9((int)v8);
          else
            sub_12AFCC((int)v8);
          if ( dword_1BBA28 >= 2 )
            sub_138CEE(0, 0, 639, 479);
          break;
        case 3:
          ExitWithMessage_126487(aRefreshMaskCan, v3);
        default:
          break;
      }
    }
  }
LABEL_54:
  ++*(_WORD *)(curFlic_1BC2A8 + 4);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x20) != 0 )
  {
    result = curFlic_1BC2A8;
    if ( *(uint8_t *)(curFlic_1BC2A8 + 8) < *(int16_t *)(curFlic_1BC2A8 + 4) )
    {
      if ( *(int *)(curFlic_1BC2A8 + 2) >> 16 == *(uint8_t *)(curFlic_1BC2A8 + 8) + 1 )
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
      }
      else
      {
        result = curFlic_1BC2A8;
        if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
        {
          result = curFlic_1BC2A8;
          *(_WORD *)(curFlic_1BC2A8 + 4) = *(_WORD *)(curFlic_1BC2A8 + 6) - 1;
        }
      }
    }
  }
  else
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      result = curFlic_1BC2A8;
      *(_WORD *)(curFlic_1BC2A8 + 4) = *(uint8_t *)(curFlic_1BC2A8 + 8);
    }
  }
  return result;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1845DA: using guessed type int16_t word_1845DA;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


