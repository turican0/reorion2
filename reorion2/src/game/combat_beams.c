#include <stdarg.h>
#include "orion_common.h"

/* combat beams and line effects (0xA7518 - 0xAF692) */

//----- (000A7518) --------------------------------------------------------
_DWORD *LoadCombatBeamGraphics_A7518( int a1)
{
  int v2; // eax
  _DWORD *result; // eax

  dword_19D5C0 = (int)LbxReloadNext_126B42((int)aBeamsLbx, 0, mainPool_192ED4);
  sub_A75B0();
  LoadFirePoints_C6AF9();
  sub_A744A();
  sub_A74C5();
  sub_A9722();
  if ( a1 )
  {
    v2 = sub_AA109(0, 0);
    FlicUnpackIfNeeded_12B79D(v2);
    ApplyPaletteChanges_131F7B();
  }
  result = LbxReloadNext_126B42((int)aBeamsLbx, 88, mainPool_192ED4);
  dword_19D5BC = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19D5BC: using guessed type int dword_19D5BC;
// 19D5C0: using guessed type int dword_19D5C0;


//----- (000A7582) --------------------------------------------------------
_DWORD *sub_A7582()
{
  _DWORD *result; // eax

  result = LbxReloadNext_126B42((int)aBeamsLbx, 0, mainPool_192ED4);
  word_182439 = -1;
  word_18243B = -1;
  dword_19D5C0 = (int)result;
  return result;
}
// 182439: using guessed type int16_t word_182439;
// 18243B: using guessed type int16_t word_18243B;
// 192ED4: using guessed type int mainPool_192ED4;
// 19D5C0: using guessed type int dword_19D5C0;


//----- (000A75B0) --------------------------------------------------------
void sub_A75B0()
{
  word_182439 = -1;
  word_18243B = -1;
}
// 182439: using guessed type int16_t word_182439;
// 18243B: using guessed type int16_t word_18243B;


//----- (000A75C3) --------------------------------------------------------
char sub_A75C3( int a1, int a2, int a3)
{
  int16_t v3; // ax
  int16_t v4; // si
  int16_t v5; // ax
  int16_t v7; // [esp+Ch] [ebp-10h]
  _BYTE v8[4]; // [esp+10h] [ebp-Ch] BYREF
  _BYTE v9[4]; // [esp+14h] [ebp-8h] BYREF
  _BYTE v10[4]; // [esp+18h] [ebp-4h] BYREF

  v3 = 16 * a1;
  v4 = 0;
  v7 = v3;
  while ( v4 < a3 )
  {
    GetPictureColor_133BAE(dword_19D5C0, v4 + v7, v8, v10, v9);
    v5 = a2 + v4++;
    LOBYTE(v3) = sub_132F27(v5, v8[0], v10[0], v9[0]);
  }
  return v3;
}
// 19D5C0: using guessed type int dword_19D5C0;


//----- (000A761C) --------------------------------------------------------
/* wave 184: written from asm A761C-A8194 (Hex-Rays: "function frame is wrong"). Moved-ebp frame
   (enter 8Ch; push eax/edx/ebx/ecx; sub ebp, 4Eh), retn 38h: a1..a4 = eax, edx, ebx, ecx and
   14 stack arguments s1..s14 (s3 = the effect type, s13 = flags, s14 unused). The per-type
   parameters live in the slots Hex-Rays called arg_2..arg_3A (they are locals of this frame). */
void sub_A761C(int a1, int a2, int a3, int a4, int s1, int s2, int s3, int s4, int s5, int s6, int s7,
               int s8, int s9, int s10, int s11, int s12, int s13, int s14)
{
  /* [ebp+..] slots of the frame, named after the IDA offsets */
  int p2, p6, pA, pE, p12, p16, p1A, p1E, p22, p26, p2A, p2E, p32, p36, p3A, ps2, psE;
  int v_si, v_di, v_ax;       // esi, edi, eax (the sound id)
  int v2 = 0;                 // [ebp-2]
  int vsA = 0;                // [ebp+0Ah]
  int v6, vA, vE, vs6;        // [ebp-6] [ebp-0Ah] [ebp-0Eh] [ebp+6]
  _DWORD *v12;                // [ebp-12h]
  uint8_t v3E[44];            // [ebp-3Eh] filled by sub_AB11C (memset 44 B; +20h, +24h read back)
  int16_t v_cx = (int16_t)s3; // cx - the effect type
  int v_set;

  (void)s14;
  switch ( v_cx )   /* A7629 */
  {
    case 1:   /* A7805 */
      v_ax = 7; p6 = 0; p2A = 0; p3A = 45; p2 = 10; psE = 0; p2E = 0; ps2 = 0; p1A = 0; p16 = 0; p12 = 0;
      pE = 0; p32 = 12; v2 = 1; p22 = 1; v_si = 1; p1E = 1; p26 = 1; p36 = 1; v_di = 1; vsA = 1; pA = 7;
      break;
    case 2:   /* A7876 */
      v_ax = 2; v2 = 1; p6 = 40; p2A = 3; p3A = 45; p22 = 1; p2 = 10; psE = 0; pA = 7; p2E = 0; p1E = 1;
      p26 = 0; p36 = 1; ps2 = 1; p1A = 0; p16 = 0; p12 = 0; pE = 0; v_di = 1; p32 = 15; v_si = 2; vsA = 1;
      break;
    case 3:   /* A7908 */
      v_ax = 0; p6 = 10; p2A = 1; p3A = 55; p22 = 1; v_si = 90; pA = 0; p2E = 0; p2 = 10; psE = 7; p1E = 0;
      p26 = 0; p36 = 0; ps2 = 0; p1A = 1; p16 = 0; p12 = 0; pE = 0; p32 = 1; v_di = 0;
      break;
    case 4:   /* A798D */
      v_ax = 1; p6 = 50; p2A = 3; p3A = 45; v_si = 60; p2 = 15; psE = 7; pA = 3; p2E = 0; p1A = 0; p16 = 0;
      p12 = 0; pE = 0; p32 = 23; p22 = 1; p1E = 1; p26 = 1; p36 = 1; ps2 = 1; v_di = 1;
      break;
    case 5:   /* A76F7 */
      v_ax = 8; p6 = 40; p2A = 5; p3A = 40; p22 = 0; v_si = 640; p2 = 15; psE = 10; pA = 7; p2E = 0; p1E = 1;
      p26 = 1; p36 = 1; ps2 = 1; p1A = 1; p16 = 0; p12 = 1; pE = 0; v_di = 2; p32 = 9;
      break;
    case 6:   /* A7782 */
      v_ax = 3; p6 = 50; p3A = 45; p22 = 1; v_si = 40; p2 = 15; psE = 7; p2E = 0; p1E = 1; p26 = 1; p36 = 1;
      ps2 = 1; p1A = 1; p16 = 0; p12 = 0; pE = 0; v_di = 1; p32 = 14; p2A = 3; pA = 3;
      break;
    case 7:   /* A7A01 */
      v_ax = 6; p6 = 30; p2A = 5; p3A = 35; p22 = 1; v_si = 640; p2 = 7; psE = 7; pA = 3; p2E = 0; p1E = 1;
      p26 = 0; p36 = 1; ps2 = 0; p1A = 0; p16 = 0; p12 = 0; pE = 0; v_di = 2; p32 = 11;
      break;
    case 8:   /* A7A8C */
      v_ax = 2; p6 = 30; p2A = 3; p3A = 45; p22 = 1; v_si = 90; p2 = 15; psE = 7; pA = 3; p2E = 0; p1E = 1;
      p26 = 1; p36 = 1; ps2 = 1; p1A = 0; p16 = 0; p12 = 0; pE = 0; v_di = 1; p32 = 22;
      break;
    case 9:
    case 41:   /* A7B17 */
      v_ax = 0; p6 = 15; p2A = 3; p3A = 50; p22 = 1; v_si = 90; p2 = 15; psE = 7; pA = 6; p2E = 2; p1E = 1;
      p36 = 1; p1A = 1; v_di = 1; p32 = 19; p26 = 0; ps2 = 0; p16 = 0; p12 = 0; pE = 0;
      break;
    case 10:   /* A7C16 */
      v_ax = 0; p6 = 40; p2A = 3; p3A = 45; p22 = 1; v_si = 40; p2 = 15; psE = 7; pA = 3; p2E = 0; p1E = 1;
      p26 = 1; p36 = 1; ps2 = 1; p1A = 0; p16 = 0; p12 = 0; pE = 0; v_di = 1; p32 = 2;
      break;
    case 11:
    case 42:   /* A7C9E */
      v_ax = 6; p6 = 40; p2A = 3; p3A = 35; p22 = 1; v_si = 90; p2 = 15; psE = 7; pA = 3; p2E = 0; p1E = 1;
      p26 = 1; p36 = 1; ps2 = 1; p1A = 0; p16 = 0; p12 = 0; pE = 0; v_di = 2; p32 = 21;
      break;
    case 12:   /* A7D29 */
      v_ax = 0; p6 = 50; p2A = 5; p3A = 50; p22 = 1; v_si = 60; p2 = 13; psE = 10; pA = 8; p2E = 0; p1E = 1;
      p26 = 1; p36 = 1; ps2 = 1; p1A = 1; p16 = 0; p12 = 0; pE = 0; v_di = 2; p32 = 13;
      break;
    case 13:   /* A7DAF */
      v_ax = 2; p6 = 30; p2A = 3; p3A = 55; p22 = 1; v_si = 40; p2 = 15; psE = 10; pA = 10; p2E = 0; p1E = 1;
      p26 = 1; p36 = 1; ps2 = 1; p1A = 1; p16 = 0; p12 = 0; pE = 0; p32 = 1; v_di = 2;
      break;
    case 27:
    case 40:
    case 43:   /* A7E35 */
      v_ax = 5; p6 = 30; p3A = 40; p22 = 1; v_si = 20; p2 = 15; psE = 10; pA = 7; p2E = 0; p1E = 1; p26 = 1;
      p36 = 1; ps2 = 1; p1A = 1; p16 = 0; p12 = 0; pE = 1; v_di = 1; p2A = 5; vsA = 1; p32 = 5;
      break;
    case 46:   /* A7B8B */
      v_ax = 6; p6 = 10; p2A = 3; p3A = 50; p22 = 1; v_si = 40; p2 = 15; psE = 10; pA = 10; p2E = 7; p1E = 1;
      p26 = 1; p36 = 1; ps2 = 1; p1A = 1; p16 = 1; p12 = 0; pE = 0; v_di = 2; p32 = 18;
      break;
    default:
      return;   /* A818E */
  }
  /* A7EB6: types 1..12, 41 and 42 take their size from sub_AB11C below */
  v_set = (v_cx >= 1 && v_cx <= 12) || v_cx == 41 || v_cx == 42;
  if ( !v_set )
  {
    if ( (int16_t)v_ax != ((int16_t *)&word_182439)[(int16_t)s5] )
    {
      ((int16_t *)&word_182439)[(int16_t)s5] = (int16_t)v_ax;
      sub_A75C3((int16_t)v_ax, (int16_t)(16 * s5 + 144), 16);
    }
    if ( (s13 & 2) != 0 )   /* A7F1E */
    {
      v_di = (int16_t)v_di + 1;
      if ( v_di >= 2 )
        v_di = 2;
    }
    if ( (s13 & 0x80) != 0 )
    {
      v_si = (int16_t)v_si / 2;
      p3A <<= 1;
    }
    if ( (s13 & 4) != 0 )
    {
      v_di = (int16_t)v_di - 1;
      if ( v_di <= 0 )
        v_di = 0;
    }
    if ( (s13 & 8) != 0 )
      p36 = 1;
    if ( (s13 & 0x10) != 0 && (int16_t)v_si != 640 )
      v_si *= 2;
    if ( (s13 & 0x20) != 0 )
      ps2 = 0;
    if ( (s13 & 0x40) != 0 )
      p36 = 1;
  }
  v6 = (int16_t)vsA && (int16_t)s12 != -1 ? 3 : 1;   /* A7FA7 */
  *(int16_t *)(dseg + 0x255D2) = v_cx;   /* 1955D2 (C name word_19D5D2) */
  *(int16_t *)(dseg + 0x255D0) = (int16_t)p32;   /* 1955D0 */
  if ( v_set )
  {
    sub_AB11C(v_cx, (int16_t)s13, v3E);   /* A801B */
    v12 = (_DWORD *)v3E;
    p3A = *(int *)(v3E + 32);   /* var_1E */
    v_si = *(int *)(v3E + 36);  /* var_1A */
  }
  else
  {
    v12 = 0;
  }
  vA = 16 * s5 + 144;   /* A8038 */
  vs6 = s4;
  vE = s4 + v6;
  while ( (int16_t)vs6 < (int16_t)vE )   /* A8057 */
  {
    sub_A6B9C(
      (int16_t)a1, (int16_t)a2, (int16_t)a3, (int16_t)a4,
      (int16_t)s1, (int16_t)s2, (int16_t)v_si, (int16_t)vA, (int16_t)p6, (int16_t)p2A, (int16_t)p3A,
      (int16_t)p22, (int16_t)p1E, (int16_t)p26, (int16_t)p36, (int16_t)ps2, (int16_t)p1A, (int16_t)p16,
      (int16_t)p12, (int16_t)pE, (int16_t)v_di, (int16_t)p2, (int16_t)psE, (int16_t)pA, (int16_t)p2E,
      (int16_t)vs6, (int16_t)s6, (int16_t)s7, (int16_t)s8, (int16_t)s9, (int16_t)v2, (int16_t)s11,
      (int16_t)s12, v12);
    ++vs6;
  }
  if ( (int16_t)s4 == (int16_t)s10 || !(int16_t)s4 )   /* A8114 */
  {
    *(int *)((char *)&dword_182443 + 20 * (int16_t)s5 + 4 * (int16_t)s10) = PlaySoundEffect_147D7((int16_t)p32);
    return;
  }
  if ( byte_182441[(int16_t)s5] && (int16_t)s4 < (int16_t)sub_A6B95() - 1 )   /* A8145 */
    return;
  sub_112C96(*(int *)((char *)&dword_182443 + 20 * (int16_t)s5 + 4 * (int16_t)s10), 10);   /* A8161 */
  *(int *)((char *)&dword_182443 + 20 * (int16_t)s5 + 4 * (int16_t)s10) = 0;
}


//----- (000A8197) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
/* wave 184: the frame above the moved ebp (Hex-Rays made it arguments a5..a15) */
#pragma pack(push, 1)
typedef struct {
  hr_int128_t a5;
  int64_t a6;
  int64_t a7;
  int64_t a8;
  int64_t a9;
  int64_t a10;
  int64_t a11;
  int64_t a12;
  int64_t a13;
  hr_int128_t a14;
  int a15;
} frameA8197_t;
#pragma pack(pop)
/* the frame fields are 8 and 16 bytes wide: Hex-Rays HIWORD is their top word, not the second word */
#pragma push_macro("HIWORD")
#pragma push_macro("SHIWORD")
#undef HIWORD
#undef SHIWORD
#define HIWORD(x)  (*((unsigned short*)&(x) + sizeof(x) / 2 - 1))
#define SHIWORD(x) (*((short*)&(x) + sizeof(x) / 2 - 1))
int sub_A8197(int a1, int a2, int a3, int a4, int a16, int a17, int a18, int a19)
{
  int v19; // ecx
  int v20; // ebx
  int v21; // eax
  int result; // eax
  int v23; // eax
  int v24; // eax
  int v25; // ebx
  int v26; // edx
  int v27; // eax
  _WORD *v28; // eax
  int v29 = 0; // edx
  int v30; // eax
  int16_t v31; // ax
  int v32; // eax
  int v33; // kr00_4
  int v34; // eax
  unsigned int v35; // edi
  int16_t v36; // ax
  int v37; // eax
  int v38; // esi
  unsigned int v39; // edi
  int16_t v40; // dx
  int16_t v41; // ax
  unsigned int v42; // eax
  unsigned int v43; // esi
  int v44; // eax
  int16_t v45; // dx
  int16_t v46; // ax
  int v47; // eax
  int16_t i; // si
  int16_t *v49; // eax
  int v50; // eax
  int v51; // esi
  int v52; // edi
  int v53; // eax
  int16_t v54; // dx
  bool v55; // eax
  char v56; // bl
  _BOOL1 v57; // cl
  _BOOL1 v58; // bl
  int16_t v59; // si
  int16_t v60; // cx
  int16_t v61; // ax
  int16_t v62; // si
  int16_t v63; // si
  int16_t v64; // cx
  int16_t v65; // bx
  int16_t v66; // ax
  int16_t v67; // dx
  int16_t v68; // si
  int v69; // esi
  int v70; // eax
  int16_t j; // si
  int v72; // edx
  int v73; // eax
  int v74; // edx
  int v75; // eax
  int v76; // eax
  int v77; // eax
  int v78; // eax
  int v79; // eax
  int v80; // edx
  int v81; // eax
  int v82; // [esp-24h] [ebp-194h]
  int16_t v83; // [esp-18h] [ebp-188h]
  int16_t v84; // [esp-18h] [ebp-188h]
  int16_t v85; // [esp-14h] [ebp-184h]
  int16_t v86; // [esp-14h] [ebp-184h]
  int16_t v87; // [esp-14h] [ebp-184h]
  int v88; // [esp-10h] [ebp-180h]
  int v89; // [esp-Ch] [ebp-17Ch]
  int v90; // [esp-8h] [ebp-178h]
  int v91; // [esp-4h] [ebp-174h]
  int v92; // [esp+0h] [ebp-170h]
  int v93; // [esp+4h] [ebp-16Ch]
  int v94; // [esp+8h] [ebp-168h]
  int v95; // [esp+Ch] [ebp-164h]
  int v96; // [esp+10h] [ebp-160h]
  int v97; // [esp+14h] [ebp-15Ch]
  int v98; // [esp+18h] [ebp-158h]
  int v99; // [esp+1Ch] [ebp-154h]
  int v100; // [esp+20h] [ebp-150h]
  hr_int128_t v101; // [esp+24h] [ebp-14Ch]
  int v102; // [esp+34h] [ebp-13Ch]
  int v103; // [esp+38h] [ebp-138h]
  int v104; // [esp+3Ch] [ebp-134h]
  int v105; // [esp+40h] [ebp-130h]
  int64_t v106; // [esp+44h] [ebp-12Ch]
  int64_t v107; // [esp+4Ch] [ebp-124h]
  int64_t v108; // [esp+54h] [ebp-11Ch]
  int16_t v109; // [esp+62h] [ebp-10Eh]
  int v110; // [esp+66h] [ebp-10Ah]
  int v111; // [esp+6Ah] [ebp-106h]
  int16_t v112; // [esp+6Eh] [ebp-102h]
  /* wave 182: v113..v115 are one 240-byte record in the frame (ebp-FEh) */
  _BYTE blkA8197_v113[240];
#define v113 ((_BYTE *)(blkA8197_v113 + 0))
#define v114 (*(int16_t *)(blkA8197_v113 + 15))
#define v115 (*(char *)(blkA8197_v113 + 29))
  int v116; // [esp+162h] [ebp-Eh]
  int v117; // [esp+166h] [ebp-Ah]
  int v118; // [esp+16Ah] [ebp-6h]
  int var2; // [esp+16Eh] [ebp-2h]
  int vars2; // [esp+172h] [ebp+2h]
  int vars6; // [esp+176h] [ebp+6h]
  int16_t _17A; // [esp+17Ah] [ebp+Ah] OVERLAPPED
  int retaddr = 0; // [esp+17Ch] [ebp+Ch] - a dword of the frame: HIWORD written, BYTE2 (its low byte) read
                   // (as a 64-bit pointer HIWORD wrote word 3 and BYTE2 read an uninitialized byte)
  frameA8197_t frmA8197;
  memset(&frmA8197, 0, sizeof(frmA8197));
#define a5 (frmA8197.a5)
#define a6 (frmA8197.a6)
#define a7 (frmA8197.a7)
#define a8 (frmA8197.a8)
#define a9 (frmA8197.a9)
#define a10 (frmA8197.a10)
#define a11 (frmA8197.a11)
#define a12 (frmA8197.a12)
#define a13 (frmA8197.a13)
#define a14 (frmA8197.a14)
#define a15 (frmA8197.a15)

  v109 = a3;   /* wave 181: v109 saved by the prologue (push ecx) */
  v110 = a4;   /* wave 181: v110 saved by the prologue (push ebx) */
  v111 = a2;   /* wave 181: v111 saved by the prologue (push edx) */
  v112 = a1;   /* wave 181: v112 saved by the prologue (push eax) */
  v91 = a1;
  v90 = a2;
  v89 = a4;
  v88 = a3;
  *(_DWORD *)((char *)&a13 + 2) = 0;
  *(_DWORD *)((char *)&a10 + 6) = 0;
  vars6 = -65536;
  *(_DWORD *)((char *)&a6 + 6) = 0;
  vars2 = 0;
  v19 = (int16_t)a17;
  var2 = 0;
  v20 = (int16_t)a16;
  v118 = 0;
  v117 = GetRandomSeed_12484C();
  v116 = 0;
  *(_DWORD *)((char *)&a11 + 2) = 0;
  v21 = sub_A7342((int16_t)v111, (int16_t)v110, v20, v19);
  byte_182438 = 0;
  *(_DWORD *)((char *)&a5 + 6) = v21;
  sub_1320E9((_BYTE *)dword_192950);
  BYTE14(a14) = 0;
  sub_A97F7(0, 0, 1, 0);
  word_182439 = -1;
  word_18243B = -1;
  if ( *(_WORD *)(intptr_t)a18 == 46
    || (result = 28 * (int16_t)*(_WORD *)(intptr_t)a18, !byte_17F80F[result]) )
  {
    HIWORD(a13) = *(uint8_t *)(combatUnits_192864 + 313 * v112 + 35);
    v23 = 313 * v109;
    LOWORD(v23) = *(uint8_t *)(combatUnits_192864 + v23 + 35);
    *(_DWORD *)((char *)&a5 + 10) = v23;
    GetCombatUnitSize_49ED1(v112, (_WORD *)&a14 + 3, (_WORD *)&a8 + 1);
    *(_DWORD *)((char *)&a14 + 6) += v111;
    *(_DWORD *)((char *)&a8 + 2) += v110;
    if ( (int16_t)a19 )
    {
      *(_DWORD *)((char *)&a5 + 2) = a16;
      *(_DWORD *)((char *)&a14 + 2) = a17;
    }
    else
    {
      GetCombatUnitSize_49ED1(v109, (_WORD *)&a5 + 1, (_WORD *)&a14 + 1);
      *(_DWORD *)((char *)&a5 + 2) += a16;
      *(_DWORD *)((char *)&a14 + 2) += a17;
    }
    memset(&dword_182443, 0, 40);
    if ( *(char *)(a18 + 15 * *((int16_t *)&vars6 + SWORD1(a13)) + 12) < 0 )
      *((_WORD *)&v116 + SWORD1(a13)) = 3;
    while ( 1 )
    {
      if ( BYTE14(a14) )
      {
        v80 = 0;
        do
        {
          v81 = (int16_t)v80++;
          byte_182441[v81] = 0;
          byte_18243F[v81] = 0;
        }
        while ( (int16_t)v80 < 2 );
        dword_18246B = 0;
        memset(&dword_182443, 0, 40);
        word_182483 = 0;
        word_182489 = 0;
        DisableClipping_12B65C();
        return SetRandomSeed_124820(v117);
      }
      MarkTime_12C2A0();
      v24 = SetPageOff_124D41();
      CombatAnimationTick_2F4EE();
      v25 = 639;
      HIWORD(v26) = 0;
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      *(_DWORD *)((char *)&a6 + 2) = 0;
      if ( word_1998FC == v109 && !(int16_t)a19 )
      {
        v25 = (int16_t)a17;
        v26 = (int16_t)a16;
        DrawCombatUnit_30062(word_1998FC, v26, v25, 0);   /* A838B/A83AE/A89BB: edx = x (v26), ebx = y (v25); ecx 350 is a leftover */
      }
      if ( word_1998FC == v112 )
      {
        v25 = (int16_t)v110;
        v26 = (int16_t)v111;
        DrawCombatUnit_30062(word_1998FC, v26, v25, 0);   /* A838B/A83AE/A89BB: edx = x (v26), ebx = y (v25); ecx 350 is a leftover */
      }
      *(_DWORD *)((char *)&a7 + 6) = 0;
      do
      {
        v27 = *((int16_t *)&vars6 + SHIWORD(a7));
        if ( v27 <= -1 )
          goto LABEL_51;
        v28 = (_WORD *)(a18 + 15 * v27);
        LOWORD(v26) = *v28;
        LOWORD(v28) = v28[1];
        *(_DWORD *)((char *)&a5 + 14) = v28;
        *(_DWORD *)((char *)&a12 + 6) = v26;
        HIWORD(v29) = HIWORD(combatUnits_192864);
        v30 = combatUnits_192864 + 313 * v112;
        LOWORD(v29) = *(_WORD *)(v30 + 196);
        LOWORD(v30) = *(uint8_t *)(v30 + 32);
        *(_DWORD *)((char *)&a9 + 6) = v29;
        *(_DWORD *)((char *)&a10 + 2) = v30;
        if ( (int16_t)a19 )
        {
          v25 = (int16_t)a17;
          v26 = (int16_t)a16;
          v31 = sub_329A4(v112, (int16_t)a16, (int16_t)a17);
        }
        else
        {
          v26 = v109;
          v31 = sub_32A20(v112, v109);
        }
        HIWORD(retaddr) = AngleToQuadrant_39DE0(v31);
        if ( v112 <= 0 || SWORD1(a10) >= 8 || word_18248B == 2 )
        {
          *(_DWORD *)((char *)&a9 + 2) = 1;
        }
        else
        {
          v26 = SHIWORD(a5);
          *(_DWORD *)((char *)&a9 + 2) = sub_C6B6B(SHIWORD(a12), SHIWORD(a5), v25);
        }
        if ( !*((_WORD *)&vars2 + SHIWORD(a7)) )
        {
          v32 = a18 + 15 * *((int16_t *)&vars6 + SHIWORD(a7));
          if ( !*(_WORD *)(v32 + 4) && !*(_WORD *)(v32 + 6) && !*(_BYTE *)(v32 + 14) && v109 && !(int16_t)a19 )
          {
            v33 = (uint8_t)byte_182477[GetShipSizeClass_A9AAD(*(uint8_t *)(313 * v109 + combatUnits_192864 + 37))];
            v34 = SWORD3((int)LODWORD(a5)) / 2;
            if ( (int16_t)(v33 / 2) <= v34 )
              LOWORD(v34) = v33 / 2;
            v35 = (int16_t)v34 + (g_orion150 ? 1 : 0);   /* 1.50 0A8513: sub_1E2B99 - inc edi */
            v25 = (int16_t)v34 / 2;
            v26 = SHIWORD(a7);
            *((_WORD *)&var2 + v26) = Random_1247A0(v35) - v25;
            v36 = Random_1247A0(v35) - v25;
            goto LABEL_39;
          }
          if ( !v109 && !*(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + SHIWORD(a7)) + 8) )
          {
            v37 = SWORD3((int)LODWORD(a5)) / 2;
            if ( v37 >= 30 )
              LOWORD(v37) = 30;
            v25 = (int16_t)v37;
            v38 = (int16_t)v37 / 2;
            v39 = (int)((int16_t)v37
                      - (__CFSHL__((uint64_t)(int16_t)v37 >> 32, 2)
                       + 4 * ((uint64_t)(int16_t)v37 >> 32))) >> 2;
            if ( g_orion150 )   /* 1.50 0A8581: sub_1E2BA1 - inc eax */
              ++v39;
            v40 = v38 + Random_1247A0(v39);
            v41 = v40 * (Random_1247A0(2u) - 1);
            v26 = SHIWORD(a7);
            *((_WORD *)&var2 + SHIWORD(a7)) = v41;
            v42 = v39;
LABEL_38:
            v43 = Random_1247A0(v42) + v38;
            v36 = v43 * (Random_1247A0(2u) - 1);
LABEL_39:
            *((_WORD *)&v118 + v26) = v36;
            goto LABEL_46;
          }
          if ( (int16_t)a19 && !*(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + SHIWORD(a7)) + 8) )
          {
            v44 = SWORD3((int)LODWORD(a5)) / 2;
            if ( (uint8_t)byte_182477[0] / 2 <= v44 )
              LOWORD(v44) = (uint8_t)byte_182477[0] / 2;
            v38 = (int16_t)v44 / 2;
            v25 = ((int)((int16_t)v44
                       - (__CFSHL__((uint64_t)(int16_t)v44 >> 32, 2)
                        + 4 * ((uint64_t)(int16_t)v44 >> 32))) >> 2)
                + 1;
            v45 = v38 + Random_1247A0(v25);
            v46 = v45 * (Random_1247A0(2u) - 1);
            v26 = SHIWORD(a7);
            *((_WORD *)&var2 + SHIWORD(a7)) = v46;
            v42 = v25;
            goto LABEL_38;
          }
          v47 = SHIWORD(a7);
          *((_WORD *)&var2 + SHIWORD(a7)) = 0;
          *((_WORD *)&v118 + v47) = 0;
        }
LABEL_46:
        for ( i = 0; i < SWORD1(a9); ++i )
        {
          if ( v112 > 0 )
            sub_C6BD0(
              (_WORD *)&a10 + 3,
              (_WORD *)&a6 + 3,
              SHIWORD(a12),
              SHIWORD(a5),
              SWORD1(a10),
              v112,
              SHIWORD(a9),
              BYTE6(a13),
              BYTE2(retaddr),
              i);
          v49 = (int16_t *)(a18 + 15 * *((int16_t *)&vars6 + SHIWORD(a7)));
          v82 = i;
          v25 = (int16_t)(*((_WORD *)&var2 + SHIWORD(a7)) + WORD1(a5));
          v26 = (int16_t)(HIWORD(a6) + WORD1(a8));
          sub_A761C(
            (int16_t)(HIWORD(a10) + WORD3(a14)),
            v26,
            v25,
            (int16_t)(*((_WORD *)&v118 + SHIWORD(a7)) + WORD1(a14)),
            SHIWORD(a13),
            SWORD5(a5),
            *v49,
            *((int16_t *)&vars2 + SHIWORD(a7)),
            SHIWORD(a7),
            *(uint8_t *)(combatUnits_192864 + 313 * v109 + 37),
            v49[2],
            v49[3],
            (int16_t)a19,
            v82,
            word_18248B,
            *(uint8_t *)(combatUnits_192864 + 313 * v112 + 37),
            v49[6],
            1);
        }
LABEL_51:
        if ( *((int16_t *)&vars6 + SHIWORD(a7)) >= 16
          || (*((int16_t *)&vars6 + SHIWORD(a7)) > -1
           || *((int16_t *)&vars6 + (HIWORD(a7) == 0)) == -1
           || *((int16_t *)&vars6 + (HIWORD(a7) == 0)) >= 16
           || *(int16_t *)(a18 + 15 * *((int16_t *)&vars6 + (HIWORD(a7) == 0))) > 0
           && *((int16_t *)&vars2 + (HIWORD(a7) == 0)) < 9)
          && ((v26 = 2 * SHIWORD(a7), *(int16_t *)((char *)&vars6 + v26) <= -1)
           || sub_A6B95() > *(int16_t *)((char *)&vars2 + v26)) )
        {
          v55 = !word_19987E && !word_1998CE;
          if ( v55 || (v26 = 2 * SHIWORD(a7), v25 = *(int16_t *)((char *)&vars2 + v26) + 2, v25 >= sub_A6B95()) )
            ++*((_WORD *)&vars2 + SHIWORD(a7));
          else
            *(_WORD *)((char *)&vars2 + v26) += 2;
        }
        else
        {
          v50 = 2 * SHIWORD(a7);
          --*(_WORD *)((char *)&v116 + v50);
          *(_WORD *)((char *)&vars2 + v50) = 0;
          if ( *(int16_t *)((char *)&v116 + v50) <= 0 )
          {
            v25 = SWORD1(a11) + 1;
            v26 = a18 + 15 * v25;
            *(_WORD *)((char *)&v116 + v50) = 0;
            if ( *(int16_t *)v26 <= 0 || v25 >= 16 )
            {
              *((_WORD *)&vars6 + SHIWORD(a7)) = -1;
            }
            else if ( *(_BYTE *)(v26 + 14) )
            {
              v26 = *((int16_t *)&vars6 + (HIWORD(a7) == 0));
              if ( v26 == -1000
                && ((v26 = HIWORD(a7) == 0, byte_18243F[v26]) || *(int16_t *)((char *)&vars6 + v50) <= -1) )
              {
                byte_18243D = 0;
                word_182483 = 0;
                memset(v113, 0, 240);
                v51 = 15 * (SWORD1(a11) + 1);
                ++*(_DWORD *)((char *)&a11 + 2);
                qmemcpy(v113, (void *)(a18 + v51), 15);   /* wave 182: was sizeof(v113) */
                v115 = 0;
                v114 = 0;
                word_18248B = 2;
                v52 = (int16_t)a16;
                *(_DWORD *)&_17A = (int16_t)a17;
                byte_18248D = 1;
                sub_A8197(v109, (int16_t)a16, v112, (int16_t)a17, (int16_t)v111, (int16_t)v110, (int)(intptr_t)v113, 0);   /* wave 184: A891F eax, edx, ecx = a3, ebx = a4 */
                byte_18248D = 0;
                word_182489 = 0;
                v25 = 639;
                HIWORD(v26) = 0;
                *((_WORD *)&vars6 + (HIWORD(a7) == 0)) = -1000;
                MarkTime_12C2A0();
                v53 = SetPageOff_124D41();
                CombatAnimationTick_2F4EE();
                SetWindow_128AB6(0, 0, 639, 350);
                EnableClipping_12B634();
                *(_DWORD *)((char *)&a6 + 2) = 1;
                if ( word_1998FC == v109 && !(int16_t)a19 )
                {
                  v25 = *(_DWORD *)&_17A;
                  HIWORD(v26) = HIWORD(v52);
                  DrawCombatUnit_30062(v109, v52, v25, 0);   /* A8994: edx = edi (v52), ebx = [ebp+0Ah] (v25) */
                }
                if ( word_1998FC == v112 )
                {
                  v25 = (int16_t)v110;
                  v26 = (int16_t)v111;
                  DrawCombatUnit_30062(word_1998FC, v26, v25, 0);   /* A838B/A83AE/A89BB: edx = x (v26), ebx = y (v25); ecx 350 is a leftover */
                }
              }
              else
              {
                *((_WORD *)&vars6 + SHIWORD(a7)) = -1000;
                if ( *(_BYTE *)(a18 + 15 * (SWORD1(a11) + 1) + 14) )
                {
                  word_18248B = 1;
                  word_182489 = 1;
                }
              }
            }
            else
            {
              ++*(_DWORD *)((char *)&a11 + 2);
              v54 = WORD1(a11);
              *(_WORD *)((char *)&vars6 + v50) = WORD1(a11);
              if ( *(_BYTE *)(a18 + 15 * (v54 + 1) + 14) )
              {
                word_18248B = 1;
                word_182489 = 1;
              }
              v26 = a18 + 15 * *((int16_t *)&vars6 + SHIWORD(a7));
              if ( *(char *)(v26 + 12) < 0 )
                *((_WORD *)&v116 + SHIWORD(a7)) = 3;
            }
          }
        }
        if ( (int16_t)vars6 <= -1 && SHIWORD(vars6) <= -1 )
        {
          byte_18243D = 0;
          byte_18243E = 0;
        }
        ++*(_DWORD *)((char *)&a7 + 6);
      }
      while ( SHIWORD(a7) < 2 );
      if ( (int16_t)vars6 <= -1 && SHIWORD(vars6) <= -1 && !word_182483 && !word_182489 && NoLineEffects_A929A() && !WORD1(a6) )
      {
        BYTE14(a14) = 1;
        word_18248B = 0;
      }
      if ( (int16_t)a19 )
      {
        word_182483 = 0;
        word_182489 = 0;
      }
      else
      {
        sub_A9618(&word_18247F);
        v56 = 0;
        if ( (int16_t)vars6 > -1 )
          v56 = *(_BYTE *)(a18 + 15 * (int16_t)vars6 + 6);
        if ( SHIWORD(vars6) > -1 )
          v56 += *(_BYTE *)(a18 + 15 * ((_WORD)vars6 == 0) + 6);
        if ( byte_182438 )
          v56 = 1;
        v57 = v56 != 0;
        v58 = v56 != 0;
        if ( v109 )
        {
          v59 = (uint8_t)byte_182477[GetShipSizeClass_A9AAD(*(uint8_t *)(combatUnits_192864 + 313 * v109 + 37))];
          if ( (int16_t)vars6 <= -1 )
            v60 = 0;
          else
            v60 = *(_WORD *)(a18 + 15 * (int16_t)vars6 + 12) & 0x100;
          v85 = word_18247F;
          v83 = GetAngleBetweenCombatUnits_A956C(v112, v109);
          sub_A9AED(WORD1(a5) - v59 / 2, WORD1(a14) - v59 / 2, v109, v58, v60, v83, v85);
        }
        else
        {
          v61 = sub_A9AC8(planets_1930D4[colonies_192B18[combatColony_199878].planet].size);   /* A8C55 */
          v62 = (uint8_t)byte_182477[v61];
          v86 = word_18247F;
          v84 = GetAngleBetweenCombatUnits_A956C(v112, 0);
          sub_A9AED(WORD1(a5) - v62 / 2, WORD1(a14) - v62 / 2, 0, v57, 0, v84, v86);
        }
        if ( word_182489 )
        {
          if ( word_18248B == 2 )
          {
            sub_A9FFC(&word_182481);
            GetCombatUnitSize_49ED1(v112, (_WORD *)&a12 + 1, (_WORD *)&a11 + 3);
            *(_DWORD *)((char *)&a12 + 2) += v111;
            *(_DWORD *)((char *)&a11 + 6) += v110;
            v63 = (uint8_t)byte_182485[GetShipSizeClass_A9AAD(*(uint8_t *)(313 * v112 + combatUnits_192864 + 37))];
            v87 = word_182481;
            v64 = GetAngleBetweenCombatUnits_A956C(v109, v112);
            v65 = *(uint8_t *)(313 * v112 + combatUnits_192864 + 37);
            v66 = v63 / 2;
            v67 = HIWORD(a11);
            v68 = WORD1(a12);
            goto LABEL_113;
          }
          if ( word_18248B == 1 )
          {
            v69 = 313 * v109;
            sub_A9FFC(&word_182481);
            v70 = GetShipSizeClass_A9AAD(*(uint8_t *)(v69 + combatUnits_192864 + 37));
            LOWORD(v70) = (uint8_t)byte_182485[(int16_t)v70];
            *(_DWORD *)((char *)&a14 + 10) = v70;
            GetCombatUnitSize_49ED1(v109, (_WORD *)&a8 + 3, (_WORD *)&a7 + 1);
            *(_DWORD *)((char *)&a8 + 6) += a16;
            *(_DWORD *)((char *)&a7 + 2) += a17;
            v87 = word_182481;
            v64 = GetAngleBetweenCombatUnits_A956C(v112, v109);
            v65 = *(uint8_t *)(v69 + combatUnits_192864 + 37);
            v66 = SWORD5((int)LODWORD(a14)) / 2;
            v67 = WORD1(a7);
            v68 = HIWORD(a8);
LABEL_113:
            sub_AA38D(v68 - v66, (int16_t)(v67 - v66), v65, v64, v87);
          }
        }
      }
      for ( j = 0; j < 2; ++j )
      {
        if ( (int16_t)a19 )
        {
          v76 = *((int16_t *)&vars6 + j);
          if ( v76 > -1 )
          {
            v77 = a18 + 15 * v76;
            if ( *(int16_t *)(v77 + 8) > 0 || *(int16_t *)(v77 + 10) > 0 )
            {
              if ( byte_18243F[j] )
              {
                sub_A9412(
                  SWORD1(a5),
                  SWORD1(a14),
                  1,
                  *(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + j) + 8));
                v78 = combatMissiles_192B14 + 26 * v109;
                *(_WORD *)(v78 + 15) -= *(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + j) + 8);
                if ( *(int16_t *)(v78 + 15) <= 0 )
                  RemoveMissile_3BC80(v109);
                if ( *(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + j) + 8) )
                  PlaySoundEffect_147D7(28);
                *(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + j) + 8) = -1;
              }
            }
          }
        }
        else
        {
          v72 = *((int16_t *)&vars6 + j);
          if ( v72 > -1 )
          {
            if ( byte_18243F[j] )
            {
              v73 = a18 + 15 * v72;
              if ( *(int16_t *)(v73 + 8) > 0 || *(int16_t *)(v73 + 10) > 0 )
              {
                v74 = ((int16_t)GetAngleBetweenCombatUnits_A956C(v109, v112) + 4) % 16;
                v75 = a18 + 15 * *((int16_t *)&vars6 + j);
                sub_A93AA((int16_t)a16, (int16_t)a17, v109, v74 < 8, *(_WORD *)(v75 + 8), *(_WORD *)(v75 + 10));
                PlaySoundEffect_147D7(29);
                *(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + j) + 8) = -1;
                *(_WORD *)(a18 + 15 * *((int16_t *)&vars6 + j) + 10) = -1;
              }
            }
          }
        }
      }
      UpdateLineEffects_A9223();
      v79 = ReleaseTime_12C2C6(1);
      TogglePagesWithAudio_1077D(v79, 0, 0, 0);
      DisableClipping_12B65C();
      ResetWindow_128BE7();
    }
  }
  return result;
#undef v113
#undef v114
#undef v115
#undef a5
#undef a6
#undef a7
#undef a8
#undef a9
#undef a10
#undef a11
#undef a12
#undef a13
#undef a14
#undef a15
#pragma pop_macro("HIWORD")
#pragma pop_macro("SHIWORD")
}
// A8197: variables would overlap: ^1C2.2 and ^1C2.4
// A83E3: inconsistent variable size for '^1C8.16'
// A81BF: inconsistent variable size for '^1D8.8'
// A83B3: inconsistent variable size for '^1E0.8'
// A8AC8: inconsistent variable size for '^1E0.8'
// A8DAA: inconsistent variable size for '^1E8.8'
// A8403: inconsistent variable size for '^1F0.8'
// A81B0: inconsistent variable size for '^1F8.8'
// A8CF5: inconsistent variable size for '^200.8'
// A83EC: inconsistent variable size for '^208.8'
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// A761C: using guessed type int sub_A761C(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182438: using guessed type char byte_182438;
// 182439: using guessed type int16_t word_182439;
// 18243B: using guessed type int16_t word_18243B;
// 18243D: using guessed type char byte_18243D;
// 18243E: using guessed type char byte_18243E;
// 182443: using guessed type int dword_182443;
// 18246B: using guessed type int dword_18246B;
// 18247F: using guessed type int16_t word_18247F;
// 182481: using guessed type int16_t word_182481;
// 182483: using guessed type int16_t word_182483;
// 182489: using guessed type int16_t word_182489;
// 18248B: using guessed type int16_t word_18248B;
// 18248D: using guessed type char byte_18248D;
// 192864: using guessed type int combatUnits_192864;
// 192950: using guessed type int dword_192950;
// 192B14: using guessed type int combatMissiles_192B14;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199878: using guessed type int16_t combatColony_199878;
// 19987E: using guessed type int16_t word_19987E;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998FC: using guessed type int16_t word_1998FC;


//----- (000A9033) --------------------------------------------------------
char sub_A9033(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v6; // edi
  int16_t *v7; // eax
  int v8; // esi
  int v10; // [esp+14h] [ebp-14h]
  int v11; // [esp+18h] [ebp-10h]
  int v12; // [esp+1Ch] [ebp-Ch]
  int16_t v13; // [esp+20h] [ebp-8h]
  int v14; // [esp+24h] [ebp-4h]

  v6 = GetRandomSeed_12484C();
  v13 = 0;
  SetWindow_128AB6(0, 0, 639, 350);
  EnableClipping_12B634();
  while ( v13 < a2 )
  {
    v10 = v13;
    v7 = (int16_t *)(a1 + 4 * v13);
    v8 = v7[1];
    v11 = *v7;
    v14 = ((int16_t)GetAngleDegrees_1384B9(v11 - a3, a4 - v8) / 22 + 8) % 16;
    v12 = ((int16_t)GetAngleDegrees_1384B9(a3 - v11, v8 - a4) / 22 + 8) % 16;
    if ( word_182473 < (int16_t)a6 )
      return 0;   /* wave 184: A90E9 xor al, al */
    ++v13;
    sub_A761C(v11, v8, a3, a4, (int16_t)v14, (int16_t)v12, a5, a6, 0, 0, 0, 0, 1, 0, 0, -1, 0, v10 % 3 == 0);
  }
  DisableClipping_12B65C();
  SetRandomSeed_124820(v6);
  return 1;   /* wave 184: A9168 mov al, 1 */
}
// A761C: using guessed type int sub_A761C(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD);
// 182473: using guessed type int16_t word_182473;


//----- (000A916F) --------------------------------------------------------
void sub_A916F()
{
  numLineEffects_18248E = 0;
}
// 18248E: using guessed type int16_t numLineEffects_18248E;


//----- (000A9179) --------------------------------------------------------
int sub_A9179(int result, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v6; // si

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  v6 = result;
  if ( numLineEffects_18248E < 35 && (a3 > 0 || a4 > 0 || a5 > 0) )
  {
    result = 13 * numLineEffects_18248E;
    *(int16_t *)((char *)&word_19D5DE + result) = 0;
    *(int16_t *)((char *)&word_19D5D4 + result) = v6;
    *(int16_t *)((char *)&word_19D5D6 + result) = a2;
    *(int16_t *)((char *)&word_19D5D8 + result) = a3;
    *(int16_t *)((char *)&word_19D5DA + result) = a4;
    *(int16_t *)((char *)&word_19D5DC + result) = a5;
    ++numLineEffects_18248E;
    byte_19D5E0[result] = a6;
  }
  return result;
}
// 18248E: using guessed type int16_t numLineEffects_18248E;
// 19D5D4: using guessed type int16_t word_19D5D4;
// 19D5D6: using guessed type int16_t word_19D5D6;
// 19D5D8: using guessed type int16_t word_19D5D8;
// 19D5DA: using guessed type int16_t word_19D5DA;
// 19D5DC: using guessed type int16_t word_19D5DC;
// 19D5DE: using guessed type int16_t word_19D5DE;


//----- (000A91E8) --------------------------------------------------------
int RemoveLineEffect_A91E8(int result)
{
  char *v1; // esi
  char *v2; // edi

  while ( (int16_t)result < 34 )
  {
    v1 = (char *)&word_19D5D4 + 13 * (int16_t)result + 13;
    v2 = (char *)&word_19D5D4 + 13 * (int16_t)result++;
    qmemcpy(v2, v1, 0xDu);
  }
  --numLineEffects_18248E;
  return result;
}
// 18248E: using guessed type int16_t numLineEffects_18248E;
// 19D5D4: using guessed type int16_t word_19D5D4;


//----- (000A9223) --------------------------------------------------------
void UpdateLineEffects_A9223()
{
  int16_t i; // di
  int v1; // esi

  for ( i = 0; i < numLineEffects_18248E; ++i )
  {
    v1 = 13 * i;
    DrawLineEffect_A92A6(
      *(int16_t *)((char *)&word_19D5D4 + v1),
      *(int16_t *)((char *)&word_19D5D6 + v1),
      *(int16_t *)((char *)&word_19D5D8 + v1),
      *(int16_t *)((char *)&word_19D5DA + v1),
      *(int16_t *)((char *)&word_19D5DC + v1),
      byte_19D5E0[v1],
      *(int16_t *)((char *)&word_19D5DE + v1));
    if ( ++*(int16_t *)((char *)&word_19D5DE + v1) >= 9 )
      RemoveLineEffect_A91E8(i);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA9FC4 je epilog funkce */
}
// 18248E: using guessed type int16_t numLineEffects_18248E;
// 19D5D4: using guessed type int16_t word_19D5D4;
// 19D5D6: using guessed type int16_t word_19D5D6;
// 19D5D8: using guessed type int16_t word_19D5D8;
// 19D5DA: using guessed type int16_t word_19D5DA;
// 19D5DC: using guessed type int16_t word_19D5DC;
// 19D5DE: using guessed type int16_t word_19D5DE;


//----- (000A929A) --------------------------------------------------------
_BOOL1 NoLineEffects_A929A()
{
  return numLineEffects_18248E == 0;
}
// 18248E: using guessed type int16_t numLineEffects_18248E;


//----- (000A92A6) --------------------------------------------------------
void DrawLineEffect_A92A6( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int16_t v7; // di
  int16_t v8; // si
  int16_t v9; // [esp+4h] [ebp-58h]
  _BYTE v10[27]; // [esp+8h] [ebp-54h] BYREF
  _BYTE v11[27]; // [esp+24h] [ebp-38h] BYREF
  _BYTE v12[27]; // [esp+40h] [ebp-1Ch] BYREF

  v9 = a3;   /* wave 181: v9 saved by the prologue (push ebx) */
  qmemcpy(v11, &byte_A659F, sizeof(v11));
  qmemcpy(v10, &word_A65BA, sizeof(v10));
  qmemcpy(v12, byte_A65D5, sizeof(v12));
  v7 = a2 - a7;
  if ( a6 == 1 )
    v8 = a1 + a7;
  else
    v8 = a1 - a7;
  if ( a7 < 9 )
  {
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    if ( v9 > 0 )
    {
      SetFontStyleShadow_120CCB(1, (int)&v11[3 * a7]);
      PrintNumber_12102B(v8, v7, v9, 350);
    }
    if ( a5 > 0 )
    {
      SetFontStyleShadow_120CCB(1, (int)&v12[3 * a7]);
      PrintNumber_12102B((int16_t)(v8 - 10), v7, a5, 350);
    }
    if ( a4 > 0 )
    {
      SetFontStyleShadow_120CCB(1, (int)&v10[3 * a7]);
      PrintNumber_12102B((int16_t)(v8 - 20), v7, a4, 350);
    }
    DisableClipping_12B65C();
  }
}
// A659F: using guessed type char byte_A659F;
// A65BA: using guessed type int16_t word_A65BA;


//----- (000A93AA) --------------------------------------------------------
void sub_A93AA(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v7; // ecx
  int v8; // [esp+0h] [ebp-Ch] BYREF
  int v9; // [esp+4h] [ebp-8h] BYREF
  char v10; // [esp+8h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v10 = a4;
  LOWORD(a4) = *(uint8_t *)(313 * a3 + combatUnits_192864 + 37);
  v7 = 8 * a4;
  GetCombatUnitSize_49ED1(a3, &v9, &v8);
  v9 += a1;
  v8 += a2;
  if ( v10 )
    v9 += v7;
  else
    v9 -= v7;
  v8 -= v7;
  sub_A9179((int16_t)v9, v8, a5, a6, 0, v10);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA73B1 je epilog funkce */
}
// 192864: using guessed type int combatUnits_192864;


//----- (000A9412) --------------------------------------------------------
int sub_A9412( int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax

  if ( a3 )
    v4 = a1 + 8;
  else
    v4 = a1 - 8;
  return sub_A9179(v4, a2 - 8, a4, 0, 0, a3);
}


//----- (000A943A) --------------------------------------------------------
int sub_A943A(int a1, int a2, char a3, int a4)
{
  int v4; // eax

  /* wave 184: A945E jmp A9433 */
  if ( a3 )
    v4 = a1 + 8;
  else
    v4 = a1 - 8;
  return sub_A9179((int16_t)v4, (int16_t)(a2 - 8), 0, 0, (int16_t)a4, a3);
}


//----- (000A947F) --------------------------------------------------------
_BOOL1 sub_A947F( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  return ((int16_t)GetAngleBetweenCombatUnits_A956C(a2, a1) + 4) % 16 < 8;
}


//----- (000A94A1) --------------------------------------------------------
_BOOL1 sub_A94A1()
{
  int v0; // eax
  int v1; // eax
  _BOOL1 result; // al

  do
  {
    MarkTime_12C2A0();
    v0 = SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    UpdateLineEffects_A9223();
    v1 = ReleaseTime_12C2C6(1);
    TogglePagesWithAudio_1077D(v1, 0, 0, 0);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    result = numLineEffects_18248E == 0;
  }
  while ( numLineEffects_18248E );
  return result;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 18248E: using guessed type int16_t numLineEffects_18248E;


//----- (000A94FC) --------------------------------------------------------
int GetAngleToCombatUnit_A94FC( int a1, int a2, int a3)
{
  int v5; // [esp+0h] [ebp-8h] BYREF
  int v6; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  GetCombatUnitSize_49ED1(a3, &v6, &v5);
  return (int16_t)GetAngleDegrees_1384B9(
                    a1 - (int16_t)(20 * *(uint8_t *)(combatUnits_192864 + 313 * a3 + 33) + v6),
                    (int16_t)(v5 + 20 * *(uint8_t *)(combatUnits_192864 + 313 * a3 + 34)) - a2)
       / 22
       % 16;
}
// 192864: using guessed type int combatUnits_192864;


//----- (000A956C) --------------------------------------------------------
int GetAngleBetweenCombatUnits_A956C( int a1, int a2)
{
  int v2; // ecx
  int v4; // [esp+0h] [ebp-10h] BYREF
  int v5; // [esp+4h] [ebp-Ch] BYREF
  int v6; // [esp+8h] [ebp-8h] BYREF
  int v7; // [esp+Ch] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  GetCombatUnitSize_49ED1(a1, &v4, &v7);
  GetCombatUnitSize_49ED1(a2, &v5, &v6);
  return (int16_t)GetAngleDegrees_1384B9(
                    (int16_t)(20 * *(uint8_t *)(combatUnits_192864 + 313 * v2 + 33) + v4)
                  - (int16_t)(v5 + 20 * *(uint8_t *)(combatUnits_192864 + 313 * a2 + 33)),
                    (int16_t)(v6 + 20 * *(uint8_t *)(combatUnits_192864 + 313 * a2 + 34))
                  - (int16_t)(20 * *(uint8_t *)(combatUnits_192864 + 313 * v2 + 34) + v7))
       / 22
       % 16;
}
// 192864: using guessed type int combatUnits_192864;


//----- (000A9618) --------------------------------------------------------
int sub_A9618(int16_t *a1)
{
  int v2; // eax
  int16_t v3; // dx
  int result; // eax
  int v5; // kr00_4

  v2 = sub_A97F7(0, 0, 0, 0);
  v3 = *(_WORD *)(v2 + 6);
  LOWORD(v2) = word_182483;
  v5 = v2;
  result = (uint16_t)word_182483;
  switch ( word_182483 )
  {
    case 0:
      if ( byte_18243D )
      {
        word_182483 = 1;
        *a1 = 0;
      }
      break;
    case 1:
      if ( ++*a1 >= 4 )
        word_182483 = 2;
      break;
    case 2:
      ++*a1;
      if ( byte_18243D )
      {
        if ( *a1 >= 7 )
          *a1 = 4;
      }
      else if ( *a1 >= 7 )
      {
        word_182483 = 3;
      }
      break;
    case 3:
      if ( v3 <= ++*a1 )
        word_182483 = 0;
      break;
    default:
      result = v5;
      break;
  }
  return result;
}
// 18243D: using guessed type char byte_18243D;
// 182483: using guessed type int16_t word_182483;


//----- (000A96C7) --------------------------------------------------------
_BOOL1 sub_A96C7( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v5; // bx
  int16_t v6; // cx
  int16_t v7; // dx
  int v8; // eax
  int v9; // eax
  _BOOL1 result; // al

  v5 = a1 - a3;
  v6 = a2 - a4;
  v7 = (uint8_t)byte_182477[GetShipSizeClass_A9AAD(a5)] / 2;
  if ( v5 >= 0 )
    v8 = v5;
  else
    v8 = -v5;
  result = 0;
  if ( v8 <= v7 )
  {
    v9 = v6 >= 0 ? v6 : -v6;
    if ( v9 <= v7 )
      return 1;
  }
  return result;
}


//----- (000A9722) --------------------------------------------------------
void sub_A9722()
{
  int16_t v0; // cx
  int16_t i; // si
  int v2; // edi
  _DWORD *v3; // eax
  int v4; // ecx
  char v5; // dl
  int v6; // eax
  _BYTE v7[16]; // [esp+0h] [ebp-14h] BYREF
  unsigned int v8; // [esp+10h] [ebp-4h]

  v0 = 67;
  for ( i = 0; i < 4; ++i )
  {
    v2 = 0;
    do
    {
      v3 = LbxReloadNext_126B42((int)aBeamsLbx, v0, mainPool_192ED4);
      v8 = 32 * (int16_t)v2;
      ++v0;
      ++v2;
      dword_19D510[2 * i + v8 / 4] = (int)v3;
    }
    while ( (int16_t)v2 < 5 );
  }
  v4 = 0;
  v5 = 30;
  do
  {
    v6 = (int16_t)v4++;
    v7[v6] = v5;
    v5 += 4;
  }
  while ( (int16_t)v4 < 16 );
  sub_12E9A1(mainPool_192ED4, (int)v7, 16);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA9FC4 je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19D510: using guessed type int dword_19D510[43];


//----- (000A97A2) --------------------------------------------------------
void sub_A97A2()
{
  int16_t *v0; // edi
  int16_t i; // si
  int v2; // ebx
  int v3; // eax
  int v4; // [esp+0h] [ebp-4h]

  v0 = 0;
  while ( 1 )
  {
    for ( i = 0; i < 4; ++i )
    {
      v4 = 0;
      do
      {
        v2 = sub_A97F7(i, (int16_t)v0, 0, 0);
        ++v4;
        v3 = FlicDraw_12A478(0, 0, v2);
        TogglePagesWithAudio_1077D(v3, 0, v2, v0);
      }
      while ( (int16_t)v4 < 10 );
      DebugPause_6497C();
    }
    v0 = (int16_t *)((char *)v0 + 1);
    if ( (int16_t)v0 >= 8 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA9FC4 je epilog funkce */
  }
}


//----- (000A97F7) --------------------------------------------------------
int sub_A97F7( int a1, int a2, int a3, int a4)
{
  int v4; // ecx
  int v5; // edx
  int v6; // eax
  int v8; // ecx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 >= 4 )
  {
    v4 = 5 * (a2 - 4);
    v5 = a1;
    v6 = v4 + 133;
    return LbxCacheLoad_127C27((int)aBeamsLbx, v6 + v5, lbxCachePool_193174);
  }
  if ( a4 )
    return LbxCacheLoad_127C27((int)aBeamsLbx, a2 + 129, lbxCachePool_193174);
  if ( a3 )
  {
    v8 = 5 * a2;
    v5 = a1;
    v6 = v8 + 109;
    return LbxCacheLoad_127C27((int)aBeamsLbx, v6 + v5, lbxCachePool_193174);
  }
  return dword_19D510[8 * a1 + 2 * a2];
}
// A9843: conditional instruction was optimized away because dx.2<4
// 193174: using guessed type int lbxCachePool_193174;
// 19D510: using guessed type int dword_19D510[43];


//----- (000A9867) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - combat animation of ship a1 (eax) towards the screen
   point (a3, a4) (ebx, ecx); a2 (edx) goes to sub_A9AED. Runs until word_182483 is clear and
   NoLineEffects_A929A says done. */
void sub_A9867(int a1, int a2, int a3, int a4)
{
  int16_t v5;   // si - the ship
  int16_t v6;   // [var_18] its type byte
  int16_t v7;   // [var_24]
  int16_t v8;   // [var_20]
  int16_t v9;   // [var_1C]
  int16_t v10;  // [var_10]
  int16_t v11;  // [var_C]
  int16_t v12;  // [var_4]
  int v13;

  v5 = (int16_t)a1;
  v6 = *(uint8_t *)((uint8_t *)(intptr_t)combatUnits_192864 + 313 * v5 + 0x25);
  v7 = GetShipSizeClass_A9AAD(v6);
  v12 = 0;
  GetCombatUnitSize_49ED1(v5, (_WORD *)&v9, (_WORD *)&v8);
  v13 = (uint8_t)byte_182477[(int16_t)GetShipSizeClass_A9AAD(v6)] / 2;   /* A98C0 cdq / sub / sar */
  v10 = (int16_t)a3 - v13;
  v11 = (int16_t)a4 - v13;
  sub_A97F7(0, v7, 0, 0);
  byte_18243D = 1;
  do
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    if ( v5 == word_1998FC )
      DrawCombatUnit_30062(v5, (int16_t)(a3 - v9), (int16_t)(a4 - v8), 0);
    sub_A9618(&v12);
    sub_A9AED(v10, v11, v5, 0, 0, (int16_t)a2, v12);
    UpdateLineEffects_A9223();
    ReleaseTime_12C2C6(1);
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    byte_18243D = 0;
  }
  while ( word_182483 || !NoLineEffects_A929A() );
}


//----- (000A999F) --------------------------------------------------------
void sub_A999F(int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // dx
  int16_t v7; // cx
  int16_t v8; // bx
  int v9; // kr00_4
  int v10; // edi
  int v11; // eax
  int16_t v12; // [esp+0h] [ebp-14h]
  int v13; // [esp+0h] [ebp-14h]
  int v14; // [esp+8h] [ebp-Ch] BYREF
  int v15; // [esp+Ch] [ebp-8h]
  int v16; // [esp+10h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v12 = a1;   /* wave 181: v12 saved by the prologue (push eax) */
  v15 = a4;
  v6 = *(uint8_t *)(313 * a3 + combatUnits_192864 + 37);
  v7 = GetShipSizeClass_A9AAD(v6);
  v8 = sub_A9F9E(v15);
  v14 = 0;
  v9 = (uint8_t)byte_182477[GetShipSizeClass_A9AAD(v6)];
  v10 = a2 - v9 / 2;
  v13 = v12 - v9 / 2;
  v11 = sub_A97F7(v8, v7, 0, 0);
  LOWORD(v11) = *(_WORD *)(v11 + 4);
  v14 = v11 - 1;
  sub_A97F7(v8, v7, 0, 0);
  if ( a5 )
  {
    byte_18243D = 1;
    v14 = 0;
  }
  else
  {
    byte_18243D = 0;
  }
  SetWindow_128AB6(0, 0, 639, 350);
  EnableClipping_12B634();
  sub_A9618((int16_t *)&v14);
  sub_A9AED(v13, v10, v16, 0, 0, v15, v14);
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA9AA7 je epilog funkce */
}
// 18243D: using guessed type char byte_18243D;
// 192864: using guessed type int combatUnits_192864;


//----- (000A9AAD) --------------------------------------------------------
int16_t GetShipSizeClass_A9AAD( int a1)
{
  /* wave 184: A65F0 is a table of 6 words (IDA showed its first dword as `offset sub_10000`) */
  static const int16_t kA65F0[6] = { 0, 1, 1, 2, 3, 3 };
  _WORD v2[6]; // [esp+0h] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  qmemcpy(v2, kA65F0, sizeof(v2));
  return v2[a1];
}
// 10000: using guessed type int sub_10000();
// A65F4: using guessed type int[2];


//----- (000A9AC8) --------------------------------------------------------
int16_t sub_A9AC8( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  /* wave 184: A9ADB jmp A9ABF - dword_A65FC = 5 words */
  static const int16_t kA65FC[5] = { 4, 5, 6, 7, 7 };
  _WORD v2[5]; // [ebp-0Ch]

  qmemcpy(v2, kA65FC, sizeof(v2));
  return v2[(int16_t)a1];
}


//----- (000A9AED) --------------------------------------------------------
void sub_A9AED( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7 = 0; // eax
  int v8; // eax
  int v9 = 0; // edx
  int v10 = 0; // eax
  int v11; // ecx
  int v12; // edi
  int16_t *v13; // esi
  int16_t *v14; // edi
  int v15; // eax
  int v16; // edx
  int v17; // eax
  int v18; // eax
  int v19; // edx
  int v20; // eax
  int v21 = 0; // edx
  int16_t v22; // ax
  int v23; // eax
  int16_t v24; // dx
  int16_t v25; // ax
  int v26; // ebx
  int16_t *v27; // edx
  int v28; // eax
  int16_t v29; // bx
  int v30 = 0; // edx
  int16_t v31; // ax
  int v32; // eax
  _DWORD *v33; // eax
  int v38; // [esp+20h] [ebp-40h]
  int16_t v39; // [esp+24h] [ebp-3Ch] BYREF
  int v40; // [esp+28h] [ebp-38h]
  int v41; // [esp+2Ch] [ebp-34h]
  int v42; // [esp+30h] [ebp-30h]
  int16_t v43; // [esp+34h] [ebp-2Ch] BYREF
  int v44; // [esp+38h] [ebp-28h]
  int v45; // [esp+3Ch] [ebp-24h]
  int v46; // [esp+40h] [ebp-20h]
  int16_t v47; // [esp+44h] [ebp-1Ch] BYREF
  int16_t v48; // [esp+48h] [ebp-18h] BYREF
  int v49; // [esp+4Ch] [ebp-14h] BYREF
  int v50; // [esp+50h] [ebp-10h]
  int v51; // [esp+54h] [ebp-Ch]
  int v52; // [esp+58h] [ebp-8h]
  int v53; // [esp+5Ch] [ebp-4h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a1 = (int16_t)a1;   /* eax spilled to var_54 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_58 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_60 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  LOWORD(v7) = sub_A9F9E(a6);
  v50 = v7;
  v8 = sub_A9FCB(a6);   /* A9B0C mov [var_30], eax */
  v42 = v8;
  if ( word_182483 )
  {
    if ( a3 )
    {
      HIWORD(v9) = HIWORD(combatUnits_192864);
      LOWORD(v9) = *(uint8_t *)(combatUnits_192864 + 313 * a3 + 37);
      v41 = v9;
      LOWORD(v10) = GetShipSizeClass_A9AAD(v9);
    }
    else
    {
      v9 = combatUnits_192864;
      v41 = *(uint8_t *)(combatUnits_192864 + 37) + 6;
      v10 = sub_A9AC8(planets_1930D4[colonies_192B18[combatColony_199878].planet].size);   /* A9B8A */
    }
    v46 = v10;
    v11 = (int16_t)v10;
    v12 = (uint8_t)byte_182477[(int16_t)v10] * (uint8_t)byte_182477[(int16_t)v10] + 32;
    MarkBlock_1112EC(mainPool_192ED4, v9);
    v13 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v12);
    CreateBlankPicture_12D8F5((uint8_t)byte_182477[v11], (uint8_t)byte_182477[v11], (int)v13);
    v14 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v12);
    CreateBlankPicture_12D8F5((uint8_t)byte_182477[v11], (uint8_t)byte_182477[v11], (int)v14);
    if ( a7 || dword_18246B )
    {
      if ( a7 >= *(int16_t *)(sub_A97F7(v50, v46, a4, a5) + 6) - 1 || dword_18246B && !word_182483 )
      {
        sub_112C96(dword_18246B, 10);
        dword_18246B = 0;
      }
    }
    else
    {
      if ( word_18248B )
        v15 = 42;
      else
        v15 = 38;
      dword_18246B = PlaySoundEffect_147D7(v15);
      if ( a3 )
        v16 = -2500 * (int16_t)v41;
      else
        v16 = -15000;
      sub_112CD9(dword_18246B, v16);
    }
    v38 = a7 % *(_WORD *)(sub_A97F7(v50, v46, a4, a5) + 6);
    v17 = sub_A97F7(v50, v46, a4, a5);
    FlicSetFrame_12B753(v17, v38);
    v18 = sub_A97F7(v50, v46, a4, a5);
    DrawPictureToBitmap_12F578((int)v13, v18);
    switch ( (int16_t)v42 )
    {
      case 0:
        sub_12DAFC((int)v13);
        goto LABEL_20;
      case 1:
        v27 = v13;
        v28 = (int)v14;
        v29 = 0;
        goto LABEL_25;
      case 2:
        sub_12DFB2((int)v14, v13, 3);
        sub_12DFB2((int)v13, v14, 0);
LABEL_20:
        v19 = (int)v13;
        v20 = (int)v14;
        goto LABEL_21;
      case 3:
        v29 = 3;
        v27 = v13;
        v28 = (int)v14;
LABEL_25:
        sub_12DFB2(v28, v27, v29);
        v19 = (int)v14;
        v20 = (int)v13;
LABEL_21:
        DrawPictureToBitmap_12F578(v20, v19);
        break;
      default:
        break;
    }
    if ( a3 )
    {
      GetCombatUnitPicture_32B26(a3, 0, 0, 0);
      HIWORD(v21) = HIWORD(combatUnits_192864);
      v22 = GetShipSizeClass_A9AAD(*(uint8_t *)(combatUnits_192864 + 313 * a3 + 37));
      LOWORD(v21) = (uint8_t)byte_182477[v22];
      v23 = (uint8_t)byte_182477[v22];
      v40 = v21;
      v23 /= 2;
      v45 = v23 + a1;
      v44 = v23 + a2;
      GetCombatUnitSize_49ED1(a3, &v49, &v53);
      v45 -= v49;
      v44 -= v53;
      sub_34454(a3, &v49, &v53);
      v45 += v49;
      v44 += v53;
      sub_131528((_WORD *)dword_19283C, &v39, &v48, &v43, &v47);
      sub_12EB23(v43 / 2 - (int16_t)v40 / 2, v47 / 2 - (int16_t)v40 / 2, (_WORD *)dword_19283C, (int *)v13, 0xF0u);
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      v24 = v44;
      v25 = v45;
      v26 = dword_19283C;
    }
    else
    {
      HIWORD(v30) = HIWORD(planets_1930D4);
      v31 = sub_A9AC8(planets_1930D4[colonies_192B18[combatColony_199878].planet].size);   /* A9E8E */
      LOWORD(v30) = (uint8_t)byte_182477[v31];
      v32 = (uint8_t)byte_182477[v31];
      v40 = v30;
      v52 = v32 / 2 + a1;
      v51 = v32 / 2 + a2;
      GetCombatUnitSize_49ED1(0, &v49, &v53);
      v52 -= v49;
      v51 -= v53;
      sub_34454(0, &v49, &v53);
      v52 += v49;
      v51 += v53;
      DrawPictureToBitmap_12F578((int)v14, dword_19285C);
      sub_131528(v14, &v39, &v48, &v43, &v47);
      sub_12EB23(v43 / 2 - (int16_t)v40 / 2, v47 / 2 - (int16_t)v40 / 2, v14, (int *)v13, 0xF0u);
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      v24 = v51;
      v25 = v52;
      v26 = (int)v14;
    }
    FlicDraw_12A478(v25, v24, v26);
    sub_12DAFC((int)v13);
    FlicDraw_12A478(a1, a2, (int)v13);
    v33 = ReleaseBlock_1113CC(mainPool_192ED4, a2);
    GetInput_1171AB((int)v33, a2, (int)v13, 350);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA93A4 je epilog funkce */
}
// 18246B: using guessed type int dword_18246B;
// 182483: using guessed type int16_t word_182483;
// 18248B: using guessed type int16_t word_18248B;
// 19283C: using guessed type int dword_19283C;
// 19285C: using guessed type int dword_19285C;
// 192864: using guessed type int combatUnits_192864;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199878: using guessed type int16_t combatColony_199878;


//----- (000A9F9E) --------------------------------------------------------
int16_t sub_A9F9E( int a1)
{
  _WORD v2[16]; // [esp+0h] [ebp-20h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  /* wave 184: A6606 is a table of 16 words (IDA showed its first dword as `offset sub_10000`) */
  static const int16_t kA6606[16] = { 0, 1, 2, 3, 4, 3, 2, 1, 0, 1, 2, 3, 4, 3, 2, 1 };
  qmemcpy(v2, kA6606, sizeof(v2));
  return v2[a1 % 16];
}
// A6606: using guessed type void (*off_A6606)();


//----- (000A9FCB) --------------------------------------------------------
int16_t sub_A9FCB(int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  /* wave 184: A9FEA jmp A9FBD - word_A6626 (16 words, 8 of them align bytes) */
  static const int16_t kA6626[16] = { 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3 };
  _WORD v2[16];

  qmemcpy(v2, kA6626, sizeof(v2));
  return v2[(int16_t)a1 % 16];
}


//----- (000A9FFC) --------------------------------------------------------
int sub_A9FFC(int16_t *a1)
{
  int result; // eax
  int16_t v3; // bx
  int v4; // kr00_4

  result = LbxCacheLoad_127C27((int)aBeamsLbx, 89, lbxCachePool_193174);
  v3 = *(_WORD *)(result + 6);
  if ( word_18248B || !word_182489 )
  {
    LOWORD(result) = word_182489;
    v4 = result;
    result = (uint16_t)word_182489;
    switch ( word_182489 )
    {
      case 0:
        if ( byte_18243E || word_18248B >= 1 )
        {
          word_182489 = 1;
          *a1 = 0;
        }
        break;
      case 1:
        if ( ++*a1 >= 4 )
          word_182489 = 2;
        break;
      case 2:
        ++*a1;
        if ( byte_18243E )
        {
          if ( *a1 >= 7 )
            *a1 = 4;
        }
        else if ( *a1 >= 7 )
        {
          word_182489 = 3;
        }
        break;
      case 3:
        if ( v3 <= ++*a1 )
        {
          word_182489 = 0;
          word_18248B = 0;
        }
        break;
      default:
        result = v4;
        break;
    }
  }
  else
  {
    word_182489 = 0;
  }
  return result;
}
// 18243E: using guessed type char byte_18243E;
// 182489: using guessed type int16_t word_182489;
// 18248B: using guessed type int16_t word_18248B;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000AA0E1) --------------------------------------------------------
int sub_AA0E1(int result)
{
  int v1; // eax

  if ( (_BYTE)result )
  {
    v1 = LbxCacheLoad_127C27((int)aBeamsLbx, 89, lbxCachePool_193174);
    FlicUnpackIfNeeded_12B79D(v1);
    return ApplyPaletteChanges_131F7B();
  }
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000AA109) --------------------------------------------------------
int sub_AA109( int a1, int a2)
{
  return LbxCacheLoad_127C27((int)aBeamsLbx, (int16_t)(5 * a2 + 89 + a1), lbxCachePool_193174);
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000AA127) --------------------------------------------------------
/* wave 184: written from asm AA127-AA280 (Hex-Rays failed). No caller in the original (dead code):
   a beam animation of ship a1 (eax), a2 = edx, a3 = ebx x, a4 = ecx y */
void sub_AA127(int a1, int a2, int a3, int a4)
{
  int16_t v_si = (int16_t)a1; // esi
  int16_t v10 = (int16_t)a2;  // [ebp-10h]
  int16_t v24 = (int16_t)a3;  // [ebp-24h]
  int16_t v_di = (int16_t)a4; // edi
  int16_t v1C;                // [ebp-1Ch] ship size
  int16_t v14;                // [ebp-14h]
  int16_t v18;                // [ebp-18h]
  int16_t v20, v4;            // [ebp-20h] [ebp-4]
  int16_t v8, vC, v_c;

  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1C = *(uint8_t *)(combatUnits_192864 + 313 * v_si + 37);
  v14 = GetShipSizeClass_A9AAD(v1C);
  v18 = 0;
  GetCombatUnitSize_49ED1(v_si, (_WORD *)&v20, (_WORD *)&v4);
  v_c = (uint8_t)byte_182485[(int16_t)GetShipSizeClass_A9AAD(v1C)] / 2;   /* AA179 */
  v8 = v24 - v_c;
  vC = v_di - v_c;
  LbxCacheLoad_127C27((int)aBeamsLbx, (int16_t)(5 * v14 + 89), lbxCachePool_193174);
  byte_18243E = 1;
  do
  {
    MarkTime_12C2A0();   /* AA1BB */
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    if ( v_si == word_1998FC )
      DrawCombatUnit_30062(v_si, (int16_t)(v24 - v20), (int16_t)(v_di - v4), 350);
    SetWindow_128AB6(0, 0, 639, 350);   /* AA204 */
    EnableClipping_12B634();
    sub_A9FFC(&v18);
    sub_AA38D(v8, vC, v_si, v10, v18);   /* AA238 */
    UpdateLineEffects_A9223();
    ReleaseTime_12C2C6(1);
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    byte_18243E = 0;
  }
  while ( word_182489 || !NoLineEffects_A929A() );   /* AA262 */
}


//----- (000AA281) --------------------------------------------------------
char sub_AA281( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // cx
  int16_t v7; // bx
  int v8; // kr00_4
  int v9; // esi
  int v10; // ecx
  int v11; // eax
  int v12; // eax
  int16_t v13; // cx
  int16_t v14; // bx
  int16_t v15; // [esp+0h] [ebp-14h]
  _DWORD v16[2]; // [esp+4h] [ebp-10h] BYREF
  int v17; // [esp+Ch] [ebp-8h]
  int v18; // [esp+10h] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v18 = a3;
  v17 = a4;
  v6 = a3;
  v7 = GetShipSizeClass_A9AAD(a3);
  v15 = sub_A9F9E(v17);
  v16[0] = 0;
  v8 = (uint8_t)byte_182485[GetShipSizeClass_A9AAD(v6)];
  v9 = a1 - v8 / 2;
  v10 = (int16_t)(v15 + 5 * v7 + 89);
  v11 = LbxCacheLoad_127C27((int)aBeamsLbx, v10, lbxCachePool_193174);
  LOWORD(v11) = *(_WORD *)(v11 + 4);
  v16[0] = v11 - 1;
  v12 = LbxCacheLoad_127C27((int)aBeamsLbx, v10, lbxCachePool_193174);
  LOWORD(v12) = *(_WORD *)(v12 + 6);
  v16[1] = v12;
  if ( a5 )
  {
    byte_18243E = 1;
    v16[0] = 0;
  }
  else
  {
    byte_18243E = 0;
  }
  SetWindow_128AB6(0, 0, 639, 350);
  EnableClipping_12B634();
  v13 = v17;
  v14 = v18;
  sub_A9FFC((int16_t *)v16);
  sub_AA38D(v9, (int16_t)(a2 - v8 / 2), v14, v13, v16[0]);
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  return (int16_t)v16[0] >= (int16_t)v16[1] - 1;   /* wave 184: AA378 jmp A9AA1 - setnl al */
}
// 18243E: using guessed type char byte_18243E;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000AA38D) --------------------------------------------------------
_DWORD *sub_AA38D( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v5; // di
  int16_t v6; // ax
  int v7; // esi
  int16_t *v8; // ecx
  int v9; // edx
  int16_t *v10; // esi
  int v11; // eax
  int v12; // edi
  int v13; // eax
  int16_t *v14; // edx
  int v15; // eax
  int16_t v16; // bx
  int v17; // ebx
  int16_t v19; // [esp+0h] [ebp-10h]
  int16_t v21; // [esp+8h] [ebp-8h]
  int16_t v22; // [esp+Ch] [ebp-4h]
  int v23; // [esp+20h] [ebp+10h]

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_10 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v19 = a2;
  v5 = sub_A9F9E(a4);
  v6 = sub_A9FCB(a4);   /* AA3A8 mov [var_4], eax */
  v22 = v6;
  v21 = GetShipSizeClass_A9AAD(a3);
  v7 = (uint8_t)byte_182477[v21] * (uint8_t)byte_182477[v21] + 32;
  MarkBlock_1112EC(mainPool_192ED4, a2);
  v8 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  v9 = v7;
  v10 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  if ( word_182489 )
  {
    if ( a5 || dword_18246F )
    {
      if ( a5 >= *(int16_t *)(LbxCacheLoad_127C27((int)aBeamsLbx, (int16_t)(v5 + 5 * v21 + 89), lbxCachePool_193174) + 6) - 1 )
      {
        sub_112C96(dword_18246F, 10);
        dword_18246F = 0;
      }
    }
    else
    {
      if ( word_18248B )
        v11 = 42;
      else
        v11 = 38;
      dword_18246F = PlaySoundEffect_147D7(v11);
      sub_112CD9(dword_18246F, -2500 * a3);
    }
    v12 = (int16_t)(v5 + 5 * v21 + 89);
    v23 = a5 % *(int16_t *)(LbxCacheLoad_127C27((int)aBeamsLbx, v12, lbxCachePool_193174) + 6);
    v13 = LbxCacheLoad_127C27((int)aBeamsLbx, v12, lbxCachePool_193174);
    FlicSetFrame_12B753(v13, (int16_t)v23);
    v9 = LbxCacheLoad_127C27((int)aBeamsLbx, v12, lbxCachePool_193174);
    DrawPictureToBitmap_12F578((int)v8, v9);
    switch ( v22 )
    {
      case 0:
        goto LABEL_15;
      case 1:
        v14 = v8;
        v15 = (int)v10;
        v16 = 0;
        goto LABEL_12;
      case 2:
        sub_12DFB2((int)v10, v8, 3);
        sub_12DFB2((int)v8, v10, 0);
LABEL_15:
        v9 = v19;
        sub_12DAFC((int)v8);
        v17 = (int)v8;
        goto LABEL_16;
      case 3:
        v16 = 3;
        v14 = v8;
        v15 = (int)v10;
LABEL_12:
        sub_12DFB2(v15, v14, v16);
        v9 = v19;
        sub_12DAFC((int)v10);
        v17 = (int)v10;
LABEL_16:
        FlicDraw_12A478(a1, v9, v17);
        break;
      default:
        return ReleaseBlock_1113CC(mainPool_192ED4, v9);
    }
  }
  return ReleaseBlock_1113CC(mainPool_192ED4, v9);
}
// 18246F: using guessed type int dword_18246F;
// 182489: using guessed type int16_t word_182489;
// 18248B: using guessed type int16_t word_18248B;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000AA55B) --------------------------------------------------------
_BOOL1 sub_AA55B( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v5; // bx
  int16_t v6; // cx
  int16_t v7; // dx
  int v8; // eax
  int v9; // eax
  _BOOL1 result; // al

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  v5 = a1 - a3;
  v6 = a2 - a4;
  v7 = (uint8_t)byte_182485[GetShipSizeClass_A9AAD(a5)] / 2;
  if ( v5 >= 0 )
    v8 = v5;
  else
    v8 = -v5;
  result = 0;
  if ( v8 <= v7 )
  {
    v9 = v6 >= 0 ? v6 : -v6;
    if ( v9 <= v7 )
      return 1;
  }
  return result;
}


//----- (000AA5B6) --------------------------------------------------------
int sub_AA5B6(
        int a1,
        int a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        unsigned int a13,
        signed int a14,
        int a15,
        int a16)
{
  int v17; // ecx
  signed int v18; // ebx
  signed int v19; // eax
  signed int v20; // eax
  int v21; // eax
  int v22; // ebx

  v17 = a15;
  if ( a13 > 1 )
  {
    if ( a16 == 1 || !a5 )
      return 9;
    else
      return 7;
  }
  else
  {
    v18 = abs32(a3 - a1);
    v19 = abs32(a4 - a2);
    if ( v18 <= v19 )
      v18 = v19;
    if ( v18 / a15 > 6 )
      v17 = 2 * a15;
    if ( v18 < a14 )
      v20 = v18;
    else
      v20 = v18 + v17 / 2;
    v21 = v20 / v17;
    if ( v21 < 3 )
      v21 = 3;
    v22 = v21 + 9;
    if ( a16 != 1 && a5 )
      return v21 + 7;
  }
  return v22;
}


//----- (000AA657) --------------------------------------------------------
int sub_AA657(
        int a1,
        int a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        unsigned int a14,
        unsigned int a15,
        int a16,
        int a17, int a18)
{
  int v18; // ecx
  int v19; // esi
  int v20; // eax
  int result; // eax
  int v22; // eax
  int v23; // eax
  int v24; // eax
  int v25; // edi
  int v26; // eax
  int v27; // eax
  int v28; // eax
  int v29; // eax
  int v30; // edx
  int v31; // edx
  int v32; // ecx
  int16_t v33; // cx
  int16_t v34; // ax
  int v35; // ecx
  int16_t v36; // bx
  int16_t v37; // [esp-10h] [ebp-60h]
  int16_t v38; // [esp-10h] [ebp-60h]
  int16_t v39; // [esp-Ch] [ebp-5Ch]
  int16_t v40; // [esp-8h] [ebp-58h]
  int v44; // [esp+10h] [ebp-40h] BYREF
  int v45; // [esp+14h] [ebp-3Ch] BYREF
  int v46; // [esp+18h] [ebp-38h] BYREF
  int v47[3]; // [esp+1Ch] [ebp-34h] BYREF
  int v48; // [esp+28h] [ebp-28h]
  int v49; // [esp+2Ch] [ebp-24h]
  int v50; // [esp+30h] [ebp-20h]
  int v51; // [esp+34h] [ebp-1Ch]
  int v52; // [esp+38h] [ebp-18h]
  int v53; // [esp+3Ch] [ebp-14h]
  int v54; // [esp+40h] [ebp-10h]
  int v55; // [esp+44h] [ebp-Ch]
  int v56; // [esp+48h] [ebp-8h]
  int v57; // [esp+4Ch] [ebp-4h]

  v18 = a3 - a1;
  v19 = a4 - a2;
  if ( (int)abs32(a3 - a1) <= (int)abs32(a4 - a2) )
  {
    v20 = a4 - a2;
    v50 = 1;
  }
  else
  {
    v20 = a3 - a1;
    v50 = 0;
  }
  result = abs32(v20);
  v56 = result;
  if ( result )
  {
    if ( v56 / a17 > 6 )
      a17 *= 2;
    if ( a1 >= a3 )
    {
      v53 = a3;
      v22 = a1;
    }
    else
    {
      v53 = a1;
      v22 = a3;
    }
    v52 = v22;
    if ( a2 >= a4 )
    {
      v54 = a4;
      v23 = a2;
    }
    else
    {
      v54 = a2;
      v23 = a4;
    }
    v55 = v23;
    if ( a15 > 1 )
    {
      v25 = 1;
    }
    else
    {
      if ( a16 - a17 / 3 > v56 )
        v24 = v56;
      else
        v24 = v56 + 2 * a17 / 3;
      v25 = v24 / a17;
      if ( v24 / a17 < 3 )
        v25 = 3;
      v51 = a6 + 1;
    }
    if ( !a15 )
    {
      v57 = 3;
      v47[2] = a6 * v19;
      v47[1] = a6 * v18;
      v49 = a6 * a6 * v19;
      v48 = a6 * a6 * v18;
      if ( a16 - a17 / 3 > v56 )
      {
        if ( 2 * a6 * a6 * a6 > v56 )
        {
          v47[0] = a3;
          v45 = a4;
        }
        else
        {
          v47[0] = 2 * a6 * a6 * a6 * v18 / v56 + a1;
          v45 = 2 * a6 * v49 / v56 + a2;
        }
        if ( a6 >= v25 )
          goto LABEL_30;
        goto LABEL_31;
      }
      v26 = a16 / a17;
      if ( a6 > a16 / a17 )
      {
        if ( a6 > v25 + v26 )
        {
          v47[0] = a3;
          v45 = a4;
LABEL_29:
          if ( a6 >= v25 )
          {
LABEL_30:
            v46 = a3;
            v44 = a4;
            goto LABEL_63;
          }
LABEL_31:
          v46 = v18 * v51 / v25 + a1;
          v44 = v19 * v51 / v25 + a2;
          goto LABEL_63;
        }
        v57 = a6 - v26;
        v47[0] = v18 * (a6 - v26) / v25 + a1;
        v27 = v19 * (a6 - v26) / v25;
      }
      else
      {
        v47[0] = 2 * v48 / v56 + a1;
        v27 = 2 * v49 / v56;
      }
      v45 = v27 + a2;
      goto LABEL_29;
    }
    if ( a15 != 1 )
      goto LABEL_63;
    if ( a6 < v25 )
    {
      v57 = a6 + 1;
      v46 = v18 * (a6 + 1) / v25 + a1;
      v44 = v19 * (a6 + 1) / v25 + a2;
    }
    else
    {
      v46 = a3;
      v44 = a4;
    }
    if ( a6 >= v25 + a16 / a17 )
    {
      v47[0] = a3;
      v45 = a4;
      goto LABEL_63;
    }
    if ( a6 >= v25 )
    {
      v31 = a16 / a17;
      if ( a16 / a17 < 1 )
        v31 = 1;
      v29 = a17 * (v31 + v25 - a6 - 1);
      if ( !v50 )
      {
        v57 = v18 * v29;
        v28 = v18 * v29 / (int)abs32(v18);
        goto LABEL_45;
      }
    }
    else
    {
      if ( !v50 )
      {
        v57 = abs32(v18);
        v28 = v18 * a16 / v57;
LABEL_45:
        v47[0] = v46 - v28;
        if ( v18 > 0 && v46 - v28 < a1 || v18 < 0 && v47[0] > a1 )
          v47[0] = a1;
        v45 = v19 * (v47[0] - v46) / v18 + v44;
        goto LABEL_63;
      }
      v29 = a16;
    }
    v57 = v19 * v29;
    v30 = v44 - v19 * v29 / (int)abs32(v19);
    v45 = v30;
    if ( v19 > 0 && v30 < a2 || v19 < 0 && v45 > a2 )
      v45 = a2;
    v47[0] = v18 * (v45 - v44) / v19 + v46;
LABEL_63:
    if ( v47[0] < v53 || v45 < v54 )
    {
      v47[0] = v53;
      v45 = v54;
    }
    if ( v47[0] > v52 || v45 > v55 )
    {
      v47[0] = v52;
      v45 = v55;
    }
    if ( v46 < v53 || v44 < v54 )
    {
      v46 = v53;
      v44 = v54;
    }
    if ( v46 > v52 || v44 > v55 )
    {
      v46 = v52;
      v44 = v55;
    }
    if ( v47[0] == v46 && v45 == v44 )
      goto LABEL_85;
    v32 = a6 % 2;
    switch ( a15 )
    {
      case 0u:
        if ( a6 )
        {
          if ( a6 != 1 )
          {
            v33 = 3;
            v34 = 12;
            goto LABEL_84;
          }
          v33 = 6;
        }
        else
        {
          SwapInt_1330D2(v47, &v46);
          SwapInt_1330D2(&v45, &v44);
          v33 = 3;
        }
        v34 = 10;
LABEL_84:
        sub_13BAFB(v47[0], v45, v46, v44, a7, 12, 30, 3, a6, 0, 0, 1, 1, 0, 0, v34, v33, 4, 0);
LABEL_85:
        sub_AAC37(a7, a8, a9, a10, a11, a12, a13, a14);
        return ApplyPaletteChanges_131F7B();
      case 1u:
        sub_13C22C(v47[0], v45, v46, v44, a7, 12, 50, 3, a6, 0, 1, a16 >= 10, 1, 0, 0, 12, 3, 2 * a18 + 7, 1, 2, 0);
        goto LABEL_85;
      case 2u:
        v35 = a6 % 2 + 1;
        v40 = 4 / v35;
        v39 = 8 / v35;
        v37 = 12 / v35;
        LOWORD(v35) = a4 + Random_1247A0(5u) - 3;
        v36 = a3 + Random_1247A0(5u) - 3;
        sub_13BAFB(a1, a2, v36, v35, a7, 12, 100, 4, 4 * a6, 0, 0, 0, 0, 1, 0, v37, v39, v40, 0);
        goto LABEL_85;
      case 3u:
        v38 = 5 / (2 * v32 + 1) + 1;
        sub_13C22C(
          a1,
          a2,
          a3,
          a4,
          a7,
          16,
          100,
          3,
          2 * a6,
          1,
          0,
          0,
          0,
          1,
          0,
          21 / (v32 + 2),
          21 / (v32 + 2),
          v38,
          v38,
          2 / (a6 % 2 + 1),
          2 / (a6 % 2 + 1));
        goto LABEL_85;
      default:
        goto LABEL_85;
    }
  }
  return result;
}


//----- (000AAC37) --------------------------------------------------------
void sub_AAC37(int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int a8)
{
  int v9; // ecx
  int i; // ebx
  int v11; // eax
  int v12; // esi
  int v13; // ebx
  int v14; // ecx
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // ebx
  int v23; // ecx
  int v24; // eax
  int j; // ebx
  int v26; // eax
  int v27; // ebx
  int v28; // eax
  char v29; // cl
  int v30; // [esp+0h] [ebp-E2h]
  _DWORD v31[81]; // [esp+4h] [ebp-DEh]
  int v32; // [esp+148h] [ebp+66h]
  int v33; // [esp+14Ch] [ebp+6Ah]
  int v34; // [esp+150h] [ebp+6Eh]

  v30 = a2;   /* wave 181: v30 saved by the prologue (push edx) */
  v31[0] = a1;   /* wave 181: v31 saved by the prologue (push eax) */
  v33 = a4;
  v9 = 0;
  for ( i = 0; i != 7; ++i )
  {
    v31[v9 + 4] = dword_182490[i] * v30 / 100;
    v31[v9 + 2] = a3 * dword_182490[i] / 100;
    v11 = dword_182490[i] * v33 / 100;
    v9 += 3;
    v31[v9] = v11;
  }
  v12 = 115;
  v13 = 24;
  v31[23] = a3;
  v31[25] = v30;
  v14 = 0;
  v31[24] = v33;
  while ( 1 )
  {
    if ( a8 )
    {
      if ( a8 <= 1 )
      {
        v18 = v12 * dword_1825D0[v14] * v30;
        v34 = 100;
        v32 = 100 - dword_1825D0[v14];
        v34 = 100;
        v31[v13 + 4] = (v32 * a5 + v18 / 100) / 100;
        v19 = v12 * a3 * dword_1825D0[v14];
        v34 = 100;
        v31[v13 + 2] = (v32 * a6 + v19 / 100) / 100;
        v17 = dword_1825D0[v14] * v33;
      }
      else
      {
        if ( a8 != 2 )
          goto LABEL_12;
        v20 = v12 * dword_1826C0[v14] * v30;
        v34 = 100;
        v32 = 100 - dword_1826C0[v14];
        v34 = 100;
        v31[v13 + 4] = (v32 * a5 + v20 / 100) / 100;
        v21 = v12 * a3 * dword_1826C0[v14];
        v34 = 100;
        v31[v13 + 2] = (v32 * a6 + v21 / 100) / 100;
        v17 = dword_1826C0[v14] * v33;
      }
    }
    else
    {
      v15 = v12 * dword_1824E0[v14] * v30;
      v34 = 100;
      v32 = 100 - dword_1824E0[v14];
      v34 = 100;
      v31[v13 + 4] = (v32 * a5 + v15 / 100) / 100;
      v16 = v12 * a3 * dword_1824E0[v14];
      v34 = 100;
      v31[v13 + 2] = (v32 * a6 + v16 / 100) / 100;
      v17 = dword_1824E0[v14] * v33;
    }
    v34 = 100;
    v31[v13 + 3] = (v32 * a7 + v12 * v17 / 100) / 100;
LABEL_12:
    if ( (int)v31[v13 + 4] > 255 )
      v31[v13 + 4] = 255;
    if ( (int)v31[v13 + 2] > 255 )
      v31[v13 + 2] = 255;
    if ( (int)v31[v13 + 3] > 255 )
      v31[v13 + 3] = 255;
    v12 += 15;
    ++v14;
    v13 += 3;
    if ( v14 == 4 )
    {
      v31[40] = a5;
      v22 = 39;
      v31[38] = a6;
      v23 = 0;
      v31[39] = a7;
      while ( a8 )
      {
        if ( a8 <= 1 )
        {
          v31[v22 + 4] = dword_182620[v23] * a5 / 100;
          v31[v22 + 2] = dword_182620[v23] * a6 / 100;
          v24 = dword_182620[v23] * a7;
          goto LABEL_27;
        }
        if ( a8 == 2 )
        {
          v31[v22 + 4] = dword_182710[v23] * a5 / 100;
          v31[v22 + 2] = dword_182710[v23] * a6 / 100;
          v24 = dword_182710[v23] * a7;
          goto LABEL_27;
        }
LABEL_28:
        if ( (int)v31[v22 + 4] > 255 )
          v31[v22 + 4] = 255;
        if ( (int)v31[v22 + 2] > 255 )
          v31[v22 + 2] = 255;
        if ( (int)v31[v22 + 3] > 255 )
          v31[v22 + 3] = 255;
        ++v23;
        v22 += 3;
        if ( v23 == 3 )
        {
          for ( j = 0; j != 48; v31[j] = v26 )
          {
            v31[j + 4] = (v31[j + 4] - (__CFSHL__((int)v31[j + 4] >> 31, 2) + 4 * ((int)v31[j + 4] >> 31))) >> 2;
            v31[j + 2] = (v31[j + 2] - (__CFSHL__((int)v31[j + 2] >> 31, 2) + 4 * ((int)v31[j + 2] >> 31))) >> 2;
            v26 = (v31[j + 3] - (__CFSHL__((int)v31[j + 3] >> 31, 2) + 4 * ((int)v31[j + 3] >> 31))) >> 2;
            j += 3;
          }
          v27 = 0;
          v28 = 4 * v31[0];
          do
          {
            v28 += 4;
            byte_1BB354[v28] = 1;
            byte_1BB355[v28] = v31[v27 + 4];
            byte_1BB356[v28] = v31[v27 + 2];
            v29 = v31[v27 + 3];
            v27 += 3;
            byte_1BB357[v28] = v29;
          }
          while ( v27 != 48 );
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xA902A je epilog funkce */
        }
      }
      v31[v22 + 4] = dword_182530[v23] * a5 / 100;
      v31[v22 + 2] = dword_182530[v23] * a6 / 100;
      v24 = dword_182530[v23] * a7;
LABEL_27:
      v31[v22 + 3] = v24 / 100;
      goto LABEL_28;
    }
  }
}
// 182490: using guessed type int dword_182490[];
// 1824E0: using guessed type int dword_1824E0[];
// 182530: using guessed type int dword_182530[];
// 1825D0: using guessed type int dword_1825D0[];
// 182620: using guessed type int dword_182620[];
// 1826C0: using guessed type int dword_1826C0[];
// 182710: using guessed type int dword_182710[];


//----- (000AB11C) --------------------------------------------------------
int sub_AB11C( unsigned int a1, int a2, void *a3)
{
  int result; // eax
  _BOOL1 v5; // zf
  _BYTE *v6; // esi
  void *v7; // edi
  _BYTE v8[44]; // [esp+0h] [ebp-31Eh] BYREF
  _BYTE v9[44]; // [esp+2Ch] [ebp-2F2h] BYREF
  _BYTE v10[44]; // [esp+58h] [ebp-2C6h] BYREF
  _BYTE v11[44]; // [esp+84h] [ebp-29Ah] BYREF
  _BYTE v12[44]; // [esp+B0h] [ebp-26Eh] BYREF
  _BYTE v13[44]; // [esp+DCh] [ebp-242h] BYREF
  _BYTE v14[44]; // [esp+108h] [ebp-216h] BYREF
  _BYTE v15[44]; // [esp+134h] [ebp-1EAh] BYREF
  _BYTE v16[44]; // [esp+160h] [ebp-1BEh] BYREF
  _BYTE v17[44]; // [esp+18Ch] [ebp-192h] BYREF
  _BYTE v18[44]; // [esp+1B8h] [ebp-166h] BYREF
  _BYTE v19[44]; // [esp+1E4h] [ebp-13Ah] BYREF
  _BYTE v20[44]; // [esp+210h] [ebp-10Eh] BYREF
  _BYTE v21[44]; // [esp+23Ch] [ebp-E2h] BYREF
  _BYTE v22[44]; // [esp+268h] [ebp-B6h] BYREF
  _BYTE v23[44]; // [esp+294h] [ebp-8Ah] BYREF
  _BYTE v24[44]; // [esp+2C0h] [ebp-5Eh] BYREF
  _BYTE v25[44]; // [esp+2ECh] [ebp-32h] BYREF
  _BYTE v26[44]; // [esp+318h] [ebp-6h] BYREF
  _BYTE v27[44]; // [esp+344h] [ebp+26h] BYREF
  _BYTE v28[44]; // [esp+370h] [ebp+52h] BYREF
  _BYTE v29[44]; // [esp+39Ch] [ebp+7Eh] BYREF

  result = (int)a3;
  if ( a1 >= 9u )
  {
    if ( a1 <= 9u )
      goto LABEL_54;
    if ( a1 >= 0x28u )
    {
      if ( a1 <= 0x28u )
        return memset(a3, 0, 44);
      if ( a1 >= 0x2Au )
      {
        if ( a1 > 0x2Au )
        {
          if ( a1 <= 0x2Bu )
            return memset(a3, 0, 44);
          v5 = a1 == 46;
          goto LABEL_9;
        }
        goto LABEL_58;
      }
LABEL_54:
      if ( (a2 & 0x10) != 0 )
      {
        qmemcpy(v22, &word_A6906, sizeof(v22));
        v6 = v22;
      }
      else
      {
        qmemcpy(v29, &word_A6932, sizeof(v29));
        v6 = v29;
      }
      goto LABEL_33;
    }
    if ( a1 < 0xBu )
    {
      qmemcpy(v24, &word_A695E, sizeof(v24));
      v6 = v24;
    }
    else
    {
      if ( a1 <= 0xBu )
      {
LABEL_58:
        qmemcpy(v19, &word_A698A, sizeof(v19));
        v6 = v19;
LABEL_33:
        v7 = a3;
        goto LABEL_30;
      }
      if ( a1 > 0xCu )
      {
        v5 = a1 == 27;
LABEL_9:
        if ( !v5 )
          return result;
        return memset(a3, 0, 44);
      }
      if ( (a2 & 0x10) != 0 )
      {
        qmemcpy(v20, &word_A69B6, sizeof(v20));
        v6 = v20;
      }
      else
      {
        qmemcpy(v21, &word_A69E2, sizeof(v21));
        v6 = v21;
      }
    }
LABEL_29:
    v7 = a3;
LABEL_30:
    qmemcpy(v7, v6, 0x2Cu);
    return result;
  }
  if ( a1 >= 4u )
  {
    if ( a1 <= 4u )
    {
      if ( (a2 & 0x10) != 0 )
      {
        qmemcpy(v26, &word_A67FE, sizeof(v26));
        v6 = v26;
      }
      else
      {
        qmemcpy(v25, &word_A682A, sizeof(v25));
        v6 = v25;
      }
    }
    else if ( a1 < 6u )
    {
      if ( (a2 & 0x10) == 0 || (a2 & 0x100) == 0 )
      {
        if ( (a2 & 0x10) != 0 )
        {
          qmemcpy(v13, &word_A6672, sizeof(v13));
          v6 = v13;
        }
        else if ( (a2 & 0x100) != 0 )
        {
          qmemcpy(v14, &word_A669E, sizeof(v14));
          v6 = v14;
        }
        else
        {
          qmemcpy(v15, &word_A66CA, sizeof(v15));
          v6 = v15;
        }
        goto LABEL_33;
      }
      qmemcpy(v8, &word_A6646, sizeof(v8));
      v6 = v8;
    }
    else if ( a1 <= 6u )
    {
      if ( (a2 & 0x10) != 0 )
      {
        qmemcpy(v16, &word_A66F6, sizeof(v16));
        v6 = v16;
      }
      else
      {
        qmemcpy(v17, &word_A6722, sizeof(v17));
        v6 = v17;
      }
    }
    else if ( a1 <= 7u )
    {
      if ( (a2 & 0x10) != 0 )
      {
        qmemcpy(v9, &word_A6856, sizeof(v9));
        v6 = v9;
      }
      else
      {
        qmemcpy(v10, &word_A6882, sizeof(v10));
        v6 = v10;
      }
    }
    else if ( (a2 & 0x10) != 0 )
    {
      qmemcpy(v11, &word_A68AE, sizeof(v11));
      v6 = v11;
    }
    else
    {
      qmemcpy(v12, &word_A68DA, sizeof(v12));
      v6 = v12;
    }
    goto LABEL_29;
  }
  if ( a1 >= 2u )
  {
    if ( a1 <= 2u )
    {
      qmemcpy(v23, &word_A677A, sizeof(v23));
      v6 = v23;
    }
    else if ( (a2 & 0x10) != 0 )
    {
      qmemcpy(v28, &word_A67A6, sizeof(v28));
      v6 = v28;
    }
    else
    {
      qmemcpy(v27, &word_A67D2, sizeof(v27));
      v6 = v27;
    }
    goto LABEL_29;
  }
  if ( a1 == 1 )
  {
    qmemcpy(v18, &word_A674E, sizeof(v18));
    v6 = v18;
    goto LABEL_29;
  }
  return result;
}
// A6646: using guessed type int16_t word_A6646;
// A6672: using guessed type int16_t word_A6672;
// A669E: using guessed type int16_t word_A669E;
// A66CA: using guessed type int16_t word_A66CA;
// A66F6: using guessed type int16_t word_A66F6;
// A6722: using guessed type int16_t word_A6722;
// A674E: using guessed type int16_t word_A674E;
// A677A: using guessed type int16_t word_A677A;
// A67A6: using guessed type int16_t word_A67A6;
// A67D2: using guessed type int16_t word_A67D2;
// A67FE: using guessed type int16_t word_A67FE;
// A682A: using guessed type int16_t word_A682A;
// A6856: using guessed type int16_t word_A6856;
// A6882: using guessed type int16_t word_A6882;
// A68AE: using guessed type int16_t word_A68AE;
// A68DA: using guessed type int16_t word_A68DA;
// A6906: using guessed type int16_t word_A6906;
// A6932: using guessed type int16_t word_A6932;
// A695E: using guessed type int16_t word_A695E;
// A698A: using guessed type int16_t word_A698A;
// A69B6: using guessed type int16_t word_A69B6;
// A69E2: using guessed type int16_t word_A69E2;
// A69EC: using guessed type int[10];
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (000AB52E) --------------------------------------------------------
int sub_AB52E(
        int a1, int a2, int a3, int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14,
        int a15,
        int a16,
        int a17,
        unsigned int a18,
        int a19,
        int a20,
        int a21, int a22)
{
  int v23; // ebx
  int v24; // ecx
  int16_t v25; // cx
  int16_t v26; // ax
  int v28; // ecx
  int16_t v29; // bx
  int16_t v30; // [esp-3Ch] [ebp-48h]
  int16_t v31; // [esp-2Ch] [ebp-38h]
  int16_t v32; // [esp-10h] [ebp-1Ch]
  int16_t v33; // [esp-10h] [ebp-1Ch]
  int16_t v34; // [esp-Ch] [ebp-18h]
  int16_t v35; // [esp-8h] [ebp-14h]
  int16_t v36; // [esp+0h] [ebp-Ch]

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  v36 = a1;   /* wave 181: v36 saved by the prologue (push eax) */
  v23 = a10;
  if ( a5 != a7 || a6 != a8 )
  {
    v24 = a10 % 2;
    /* AB553: the switch is on a19 (arg_38, the weapon kind a34[7]), `ja default` = unsigned > 3;
       the idiv before it only keeps the remainder (Hex-Rays had switch (a10 / 2)) */
    switch ( (unsigned int)a19 > 3 ? -1 : a19 )
    {
      case 0:
        if ( !a10 )
        {
          SwapInt_1330D2(&a5, &a7);
          SwapInt_1330D2(&a6, &a8);
        }
        if ( !v23 )
        {
          v25 = 3;
LABEL_8:
          v26 = 10;
          goto LABEL_12;
        }
        if ( v23 == 1 )
        {
          v25 = 6;
          goto LABEL_8;
        }
        v25 = 3;
        v26 = 12;
LABEL_12:
        sub_13BAFB(a5, a6, a7, a8, a11, 12, 30, 3, v23, 0, 0, 1, 1, 0, 0, v26, v25, 4, 0);
        break;
      case 1:
        sub_13C22C(a5, a6, a7, a8, a11, 12, 50, 3, a10, 0, 1, a20 >= 10, 1, 0, 0, 12, 3, 2 * a22 + 7, 1, 2, 0);
        break;
      case 2:
        v28 = a10 % 2 + 1;
        v35 = 4 / v28;
        v34 = 8 / v28;
        v32 = 12 / v28;
        v31 = 4 * a10;
        v30 = a11;
        v28 = (int16_t)(a4 + Random_1247A0(5u) - 3);   /* AB6D1: movsx ecx, ax */
        v29 = a3 + Random_1247A0(5u) - 3;
        sub_13BAFB(v36, a2, v29, v28, v30, 12, 100, 4, v31, 0, 0, 0, 0, 1, 0, v32, v34, v35, 0);
        break;
      case 3:
        v33 = 5 / (2 * v24 + 1) + 1;
        sub_13C22C(
          v36,
          a2,
          a3,
          a4,
          a11,
          16,
          100,
          3,
          2 * a10,
          1,
          0,
          0,
          0,
          1,
          0,
          21 / (v24 + 2),
          21 / (v24 + 2),
          v33,
          v33,
          2 / (a10 % 2 + 1),
          2 / (a10 % 2 + 1));
        break;
      default:
        break;
    }
  }
  sub_AAC37(a11, a12, a13, a14, a15, a16, a17, a18);
  return ApplyPaletteChanges_131F7B();
}


//----- (000AB850) --------------------------------------------------------
void sub_AB850( int a1, int a2)
{
  int16_t v2; // si
  int v3; // eax
  int16_t v4; // [esp+0h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v2 = a1 + 1;
  v3 = (int16_t)(a1 - 1);
  v4 = v3;
  Fill_128C32(v3, (int16_t)(a2 - 1), v2, (int16_t)(a2 + 1), 25);
  sub_11C358(v4, a2 - 1, 16);
  sub_11C358(v4, a2 + 1, 16);
  sub_11C358(v2, a2 - 1, 16);
  sub_11C358(v2, a2 + 1, 16);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xABFED je epilog funkce */
}


//----- (000AB8BF) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - moves the combat view from ship a1's point (a2, a3)
   towards the record a4 of combatMissiles_192B14 (26 bytes, x +9, y +0Bh) until it is reached.
   The epilogue is locret_AEBED (retn 4): a5 is a stack argument the body does not read. */
void sub_AB8BF(int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6;   // si - the ship
  int16_t v7;   // [var_4] 20 * combatViewX_1998F0
  int16_t v8;   // ecx - 20 * combatViewY_1998F2
  int16_t v9;   // [var_C] target x
  int16_t v10;  // [var_10] target y
  int16_t v11;  // [var_1C]
  int16_t v12;  // [var_28]
  int16_t v13;  // [var_24] current x
  int16_t v14;  // [var_20] current y
  int16_t v15;  // [var_8] step
  int16_t v16;  // [var_18]
  int16_t v17;  // edi
  uint8_t *v18;

  v6 = (int16_t)a1;
  v7 = 20 * combatViewX_1998F0;
  v8 = 20 * combatViewY_1998F2;
  v18 = (uint8_t *)(intptr_t)combatMissiles_192B14 + 26 * (int16_t)a4;
  v9 = *(int16_t *)(v18 + 9) - v7;
  v10 = *(int16_t *)(v18 + 11) - v8;
  v11 = 0;
  v12 = 0;
  GetCombatUnitSize_49ED1(v6, (_WORD *)&v11, (_WORD *)&v12);
  v11 = a2 + v11 - v7;
  v12 = v12 + a3 - v8;
  v13 = v11;
  v14 = v12;
  v15 = word_19987E == 1 || word_1998CE ? 30 : 20;
  SaveWindow_128B49();
  v16 = a2 - v7;
  v17 = a3 - v8;
  while ( v13 != v9 || v14 != v10 )
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    if ( v6 == word_1998FC )
      DrawCombatUnit_30062(v6, v16, v17, 0);
    sub_1344B0(&v13, &v14, v11, v12, v9, v10, v15);
    sub_AB850(v13, v14);
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(1);
  }
}


//----- (000ABA09) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - ship a1 (eax, at the point a2 / a3 = edx / ebx) fires
   its weapon slot a5 (stack arg_0) at the target record a4 (ecx) of combatMissiles_192B14; a6 (arg_4)
   sets the hit chance 70 - ((a6 + 2) * 10 / 3 - 1). Every shot takes rng(100); a hit lowers
   the target's word +0Fh, at 0 RemoveMissile_3BC80 removes it. Then the explosion animation (retn 8). */
void sub_ABA09(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t v7;   // si - the ship
  int16_t v8;   // [var_2C] 20 * combatViewX_1998F0
  int16_t v9;   // [var_10] 20 * combatViewY_1998F2
  int16_t v10;  // [var_4] target x
  int16_t v11;  // [var_28] target y
  int16_t v12;  // [var_18] hit chance
  int16_t v13;  // [var_1C] shots
  int16_t v14;  // ebx
  int16_t v15;  // edi - hits, then the frame
  int16_t v16;  // [var_24] frames
  int v17;
  uint8_t *v18;
  uint8_t *v19;

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  v7 = (int16_t)a1;
  v8 = 20 * combatViewX_1998F0;
  v9 = 20 * combatViewY_1998F2;
  v18 = (uint8_t *)(intptr_t)combatMissiles_192B14 + 26 * (int16_t)a4;
  v15 = 0;
  v10 = *(int16_t *)(v18 + 9) - v8;
  v11 = *(int16_t *)(v18 + 11) - v9;
  if ( word_1998F6 == 1 && !word_1998E0 )
    sub_AB8BF(v7, (int16_t)a2, (int16_t)a3, (int16_t)a4, (int16_t)a6);
  v12 = 70 - (((int16_t)a6 + 2) * 10 / 3 - 1);
  v13 = *((uint8_t *)(intptr_t)combatUnits_192864 + 313 * v7 + 11 * (int16_t)a5 + 0x5B);
  for ( v14 = 0; v14 < v13; ++v14 )
  {
    v18 = (uint8_t *)(intptr_t)combatMissiles_192B14 + 26 * (int16_t)a4;
    if ( !*(int16_t *)v18 )
      break;
    v17 = Random_1247A0(100);
    v19 = (uint8_t *)(intptr_t)combatUnits_192864 + 313 * v7 + 11 * (int16_t)a5;
    --v19[0x5B];
    --*(int16_t *)(v19 + 0x58);
    if ( (int16_t)v17 < v12 )
    {
      if ( --*(int16_t *)(v18 + 15) <= 0 )
        RemoveMissile_3BC80((int16_t)a4);
      ++v15;
    }
  }
  if ( v15 <= 0 || word_1998F6 != 1 || word_1998E0 )
    return;
  PlaySoundEffect_147D7(28);   /* ABB5C: eax = 1Ch (edx = 7) */
  v16 = *(int16_t *)(LbxCacheLoad_127C27((int)(intptr_t)aCmbtsfxLbx_0, 7, lbxCachePool_193174) + 6);
  sub_A9412(v10, v11, 1, v15);
  for ( v15 = 0; v15 < v16; ++v15 )
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    if ( v7 == word_1998FC )
      DrawCombatUnit_30062(v7, (int16_t)(a2 - v8), (int16_t)(a3 - v9), 0);
    v17 = LbxCacheLoad_127C27((int)(intptr_t)aCmbtsfxLbx_0, 7, lbxCachePool_193174);
    FlicSetFrame_12B753(v17, v15);
    FlicDraw_12A478((int16_t)(v10 - 12), (int16_t)(v11 - 12), v17);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    UpdateLineEffects_A9223();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(1);
  }
}


//----- (000ABC5D) --------------------------------------------------------
/* wave 184: written from asm ABC5D-ABFF2 (Hex-Rays failed) - beam animation for weapon 34
   (CMBTSFX.LBX 8) from ship a1 (eax) to ship a2 (edx), called from sub_AC136 */
void sub_ABC5D(int a1, int a2)
{
  int16_t v28 = (int16_t)a1;  // [ebp-28h] push eax
  int16_t v2C = (int16_t)a2;  // [ebp-2Ch] push edx
  int16_t v10;                // [ebp-10h] frame count
  a1 = (int16_t)a1;   /* eax spilled to var_28 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_2C (word ptr): read as a word */
  int16_t v18, v1C, v20, v14; // line ends
  int16_t vC, v8, v4;
  int v_esi, v_edi, v_r;
  uint8_t *v_s;

  FlicUnpackIfNeeded_12B79D(LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 68, lbxCachePool_193174));
  v10 = *(int16_t *)(intptr_t)(LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 8, lbxCachePool_193174) + 6);
  MarkBlock_1112EC(mainPool_192ED4, 50000);
  v_esi = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType *)(intptr_t)mainPool_192ED4, 50000);
  GetCombatUnitSize_49ED1(v28, (_WORD *)&v18, (_WORD *)&v1C);
  v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v28);
  v18 += (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0));
  v1C += (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2));
  GetCombatUnitSize_49ED1(v2C, (_WORD *)&v20, (_WORD *)&v14);   /* ABD07 */
  v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v2C);
  v20 += (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0));
  v14 += (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2));
  vC = word_19987E == 1 || word_1998CE ? 2 : 1;
  v_edi = PlaySoundEffect_147D7(11);
  for ( v8 = 0; v8 < v10; v8 += vC )   /* ABD7A */
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    v_r = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 8, lbxCachePool_193174);
    FlicSetFrame_12B753(v_r, v8);
    DrawPictureToBitmap_12F578(v_esi, v_r);
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    DrawBeamLine_130098(v18, v1C, v20, v14, v_esi);
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v28);
    DrawCombatUnit_30062(
      v28,
      (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
      (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
      v2C);
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v2C);
    DrawCombatUnit_30062(
      v2C,
      (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
      (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
      v2C);
    ResetWindow_128BE7();
    DisableClipping_12B65C();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(1);
  }
  sub_112C96(v_edi, 10);   /* ABE85 */
  v_edi = PlaySoundEffect_147D7(11);
  for ( v4 = 0; v4 < 8; v4 += vC )   /* ABEA9 */
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    v_r = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 8, lbxCachePool_193174);
    FlicSetFrame_12B753(v_r, v4 % 3 + v10 - 3);   /* ABEE7: the last three frames */
    DrawPictureToBitmap_12F578(v_esi, v_r);
    DrawBeamLine_130098(v18, v1C, v20, v14, v_esi);
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v2C);
    v_s[35] = (uint8_t)((v_s[35] + 1) % 16);
    DrawCombatUnit_30062(
      v2C,
      (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
      (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
      v2C);
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v28);
    DrawCombatUnit_30062(
      v28,
      (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
      (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
      v28);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(2);
  }
  ReleaseBlock_1113CC(mainPool_192ED4, 10);   /* ABFD7 */
  sub_112C96(v_edi, 10);
}


//----- (000ABFF3) --------------------------------------------------------
void sub_ABFF3( int a1, int a2)
{
  int16_t v4; // si
  unsigned int v5; // edx
  unsigned int v6; // ebx
  int v7 = 0; // ecx
  int v8; // eax
  int16_t v9; // cx
  int v10; // esi
  int *v11; // edx
  int v12 = 0; // eax
  int v13; // eax
  char v14; // [esp+0h] [ebp-24h]
  int16_t v15; // [esp+4h] [ebp-20h]
  int v16; // [esp+Ch] [ebp-18h] BYREF
  int v17; // [esp+10h] [ebp-14h] BYREF
  int v18; // [esp+14h] [ebp-10h]
  int v19; // [esp+18h] [ebp-Ch]
  int v20; // [esp+1Ch] [ebp-8h]
  char v21; // [esp+20h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v19 = a2;
  v21 = 0;
  v18 = 1000;
  sub_46CC8(a1, 6);
  v4 = 0;
  sub_4752F(a1, 6, 0);
  while ( 1 )
  {
    ++v4;
    do
    {
      v5 = Random_1247A0(0xDu) - 7;
      v6 = Random_1247A0(0xDu) - 7;
    }
    while ( !(_WORD)v5 && !(_WORD)v6 );
    HIWORD(v7) = HIWORD(combatUnits_192864);
    v8 = combatUnits_192864 + 313 * (int16_t)v19;
    LOWORD(v7) = *(uint8_t *)(v8 + 33);
    v15 = v6 + *(uint8_t *)(v8 + 34);
    v20 = v5 + v7;
    if ( word_18C9A8[68 * (int16_t)(v5 + v7) + v15] == 2000 )
      v21 = 1;
    if ( v21 || v4 >= 1000 )
    {
      if ( v4 <= (int16_t)v18 )
      {
        v9 = v19;
        v10 = 313 * (int16_t)v19;
        v11 = &v17;
        GetCombatUnitSize_49ED1(v19, &v17, &v16);
        HIWORD(v12) = HIWORD(combatUnits_192864);
        LOWORD(v11) = *(uint8_t *)(v10 + combatUnits_192864 + 33) - combatViewX_1998F0;
        v17 += 20 * (_DWORD)v11;
        LOWORD(v12) = *(uint8_t *)(v10 + combatUnits_192864 + 34) - combatViewY_1998F2;
        v16 += 20 * v12;
        sub_AD7F5(a1, (int16_t)v17, (int16_t)v16);
        v14 = v20;
        sub_3E598(v9, (int16_t)v20, v15);
        v13 = combatUnits_192864;
        *(_BYTE *)(v10 + combatUnits_192864 + 33) = v14;
        word_1998FC = -1;
        *(_BYTE *)(v10 + v13 + 34) = v15;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xABFED je epilog funkce */
    }
  }
}
// AD7F5: using guessed type int sub_AD7F5(_DWORD, _DWORD, _DWORD);
// 18C9A8: using guessed type int16_t word_18C9A8[4979];
// 192864: using guessed type int combatUnits_192864;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998FC: using guessed type int16_t word_1998FC;


//----- (000AC136) --------------------------------------------------------
/* wave 184: written from asm AC136-AC471 (Hex-Rays failed) - weapon 34 (a damage roll on +0C0h):
   a1 = eax attacker, a2 = edx target, a3 = ebx count. The animation part (only when the combat is
   shown) draws random numbers too. */
void sub_AC136(int a1, int a2, int a3)
{
  int16_t v24 = (int16_t)a1;  // [ebp-24h] push eax
  int16_t v_si = (int16_t)a2; // esi
  int16_t v14 = (int16_t)a3;  // [ebp-14h]
  int16_t v_di;               // edi
  int16_t v10;                // [ebp-10h] saved word_1998FC
  int16_t v8;                 // [ebp-8]
  int v18 = 0;                // [ebp-18h] sound handle
  a1 = (int16_t)a1;   /* eax spilled to var_24 (word ptr): read as a word */
  int16_t v_dx, v_bx, v_rem;
  uint8_t *v_s;

  v_di = 0;
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    if ( !(int16_t)GetCombatUnitScreenPos_339A7(v_si, 0, 0) )   /* AC166 */
    {
      v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_si);
      CenterCombatView_49D09(v_s[33], v_s[34]);
    }
    v10 = word_1998FC;   /* AC18B */
    word_1998FC = v_si;
    DrawCombatScreen_2C6BA(SetPageBack_124D7A());   /* eax = 124D7A */
    CombatAnimationTick_2F4EE();
    CopyBackToOff_124E36();
    SetPageOff_124D41();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_si);
    DrawCombatUnit_30062(
      v_si,
      (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
      (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
      v_si);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    sub_ABC5D(v24, v_si);   /* AC21D */
    for ( v_dx = 0; v_dx < 19; ++v_dx )   /* AC224 */
      v_di += (int16_t)Random_1247A0(13);
    v_rem = v_di % 16;
    while ( v_rem == 15 || v_rem < 2 )   /* AC247 */
    {
      v_di += (int16_t)Random_1247A0(13);
      v_rem = v_di % 16;
    }
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    v8 = 0;
    v18 = PlaySoundEffect_147D7(3);
    while ( v_di > v8 )   /* AC324 */
    {
      SetPageOff_124D41();
      v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_si);
      v_s[35] = (uint8_t)((v_s[35] + 1) % 16);
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      ++v8;
      DrawCombatUnit_30062(
        v_si,
        (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
        (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
        350);   /* AC310 ecx = 15Eh */
      ResetWindow_128BE7();
      DisableClipping_12B65C();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
    }
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    DrawCombatScreen_2C6BA(SetPageBack_124D7A());   /* eax = 124D7A */
    SetPageOff_124D41();
    word_1998FC = v10;
  }
  v_dx = 0;   /* AC350 */
  for ( v_bx = 0; v_bx < v14; ++v_bx )
    v_dx += (int16_t)((Random_1247A0((int16_t)(word_17F819[14 * 34] - word_17F817[14 * 34] + 1)) + word_17F817[14 * 34] - 1)
                    * (*(uint8_t *)(combatUnits_192864 + 313 * v_si + 37) + 1));
  v_dx = (int16_t)(v_dx * word_199224[*(uint8_t *)(combatUnits_192864 + 313 * v24 + 32)] / 100);   /* AC3A0 */
  v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_si);
  if ( *(int16_t *)(v_s + 192) + v_dx > *(int16_t *)(v_s + 170) )
    v_dx = *(int16_t *)(v_s + 170) - *(int16_t *)(v_s + 192);
  *(int16_t *)(v_s + 192) += v_dx;   /* AC40E */
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    sub_A93AA(
      (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
      (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
      v_si,
      1,
      v_dx,
      0);
    sub_A94A1();
    sub_112C96(v18, 10);
  }
}


//----- (000AC472) --------------------------------------------------------
/* wave 184: written from asm AC472-AC618 (Hex-Rays failed) - a missile hit animation (15 frames of
   CMBTSFX.LBX 0): a1 = eax ship, a2 = edx missile, a3 = ebx x, a4 = ecx y. Only the low words of
   the frame slots are used, so the sums are 16-bit. */
void sub_AC472(int a1, int a2, int a3, int a4)
{
  int16_t v30 = (int16_t)a1;  // [ebp-30h] push eax
  int16_t v28 = (int16_t)a3;  // [ebp-28h]
  int16_t v10 = (int16_t)a4;  // [ebp-10h]
  int16_t vC;                 // [ebp-0Ch]
  int16_t v2C;                // [ebp-2Ch]
  int16_t v8, v4, v14, v18, v24, v1C, v20;
  int16_t v_cy, v_cx, v_r, v_si;
  int v_di;
  int16_t *v_m;
  uint8_t *v_s;

  GetCombatUnitSize_49ED1(v30, (_WORD *)&vC, (_WORD *)&v2C);
  v8 = v28 - vC;
  v4 = v10 - v2C;
  if ( !(int16_t)GetCombatUnitScreenPos_339A7(v30, 0, 0) )   /* AC4A5 */
  {
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v30);
    CenterCombatView_49D09(v_s[33], v_s[34]);
  }
  v_cy = (int16_t)(20 * combatViewY_1998F2);   /* AC4CA */
  v_cx = (int16_t)(20 * combatViewX_1998F0);
  v_m = (int16_t *)(intptr_t)(combatMissiles_192B14 + 26 * (int16_t)a2);
  v4 -= v_cy;
  v8 -= v_cx;
  v14 = *(int16_t *)((char *)v_m + 9) - v_cx;
  v18 = *(int16_t *)((char *)v_m + 11) - v_cy;
  v28 -= v_cx;
  v10 -= v_cy;
  v24 = v8 + vC - 36;
  v1C = v4 + v2C - 36;
  v_r = (int16_t)ApproxDistance_134637(v28, v10, v14, v18);   /* AC530 */
  if ( v_r - 16 > 0 )
    sub_13432D(&v28, &v10, v14, v18, (int16_t)(v_r - 16));
  v20 = word_1998FC;   /* AC565 */
  word_1998FC = v30;
  v_di = PlaySoundEffect_147D7(4);
  for ( v_si = 0; v_si < 15; ++v_si )
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    DrawCombatUnit_30062(v30, v8, v4, 350);   /* AC5B8 ecx = 15Eh */
    FlicDraw_12A478(v24, v1C, LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 0, lbxCachePool_193174));
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(1);
  }
  word_1998FC = v20;   /* AC600 */
  sub_112C96(v_di, 10);
}


//----- (000AC619) --------------------------------------------------------
_DWORD *sub_AC619( int a1, int a2, int a3, int a4)
{
  int v5; // esi
  int *v6; // edx
  int v7; // ebx
  int v8 = 0; // eax
  int16_t *v9; // edi
  int16_t *v10; // esi
  int v11 = 0; // eax
  uint8_t v12; // dl
  int v13; // ebx
  int v14; // edx
  int v15; // eax
  int v16; // eax
  int16_t *v17; // edx
  int v18; // eax
  int16_t v19; // bx
  int v20; // ecx
  int16_t v21; // dx
  int v22; // ebx
  int16_t v26; // [esp+8h] [ebp-18h] BYREF
  int v27; // [esp+Ch] [ebp-14h] BYREF
  int16_t v28; // [esp+10h] [ebp-10h] BYREF
  int16_t v29; // [esp+14h] [ebp-Ch] BYREF
  int v30; // [esp+18h] [ebp-8h] BYREF
  int16_t v31; // [esp+1Ch] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* edx spilled to var_20 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = a1;
  v6 = &v27;
  GetCombatUnitSize_49ED1(a1, &v27, &v30);
  v7 = 313 * v5;
  HIWORD(v8) = HIWORD(combatUnits_192864);
  LOWORD(v6) = *(uint8_t *)(313 * v5 + combatUnits_192864 + 33) - combatViewX_1998F0;
  v27 += a3 + 20 * (_DWORD)v6;
  LOWORD(v8) = *(uint8_t *)(313 * v5 + combatUnits_192864 + 34) - combatViewY_1998F2;
  v30 += a4 + 20 * v8;
  MarkBlock_1112EC(mainPool_192ED4, 22500);
  v9 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 22500);
  v10 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 22500);
  LOWORD(v11) = *(uint8_t *)(v7 + combatUnits_192864 + 35);
  if ( (uint16_t)v11 > 4u && *(uint8_t *)(v7 + combatUnits_192864 + 35) < 9u )
  {
    v11 = *(uint8_t *)(v7 + combatUnits_192864 + 35) - 8;
LABEL_10:
    LOWORD(v11) = abs32(v11);
    goto LABEL_11;
  }
  if ( *(uint8_t *)(v7 + combatUnits_192864 + 35) > 8u && *(uint8_t *)(v7 + combatUnits_192864 + 35) < 0xDu )
  {
    v11 = (*(uint8_t *)(v7 + combatUnits_192864 + 35) + 8) % 16;
    goto LABEL_11;
  }
  if ( *(uint8_t *)(v7 + combatUnits_192864 + 35) > 0xCu && *(uint8_t *)(v7 + combatUnits_192864 + 35) < 0x10u )
  {
    v11 = *(uint8_t *)(v7 + combatUnits_192864 + 35) - 16;
    goto LABEL_10;
  }
LABEL_11:
  v12 = *(_BYTE *)(combatUnits_192864 + 313 * a1 + 37);
  if ( v12 )
  {
    if ( v12 <= 2u )
    {
      v13 = lbxCachePool_193174;
      v14 = (int16_t)v11 + 58;
    }
    else if ( v12 <= 3u )
    {
      v13 = lbxCachePool_193174;
      v14 = (int16_t)v11 + 63;
    }
    else
    {
      if ( v12 > 5u )
        goto LABEL_21;
      v13 = lbxCachePool_193174;
      v14 = (int16_t)v11 + 9;
    }
  }
  else
  {
    v13 = lbxCachePool_193174;
    v14 = (int16_t)v11 + 53;
  }
  v15 = GetEString_CDF5C(224);
  v16 = LbxCacheLoad_127C27(v15, v14, v13);
  DrawPictureToBitmap_12F578((int)v10, v16);
LABEL_21:
  if ( *(uint8_t *)(combatUnits_192864 + 313 * a1 + 35) > 4u
    && *(uint8_t *)(combatUnits_192864 + 313 * a1 + 35) < 9u )
  {
    v17 = v10;
    v18 = (int)v9;
    v19 = 0;
LABEL_24:
    sub_12DFB2(v18, v17, v19);
    goto LABEL_31;
  }
  if ( (*(uint8_t *)(combatUnits_192864 + 313 * a1 + 35) <= 8u
     || *(uint8_t *)(combatUnits_192864 + 313 * a1 + 35) >= 0xDu)
    && *(uint8_t *)(combatUnits_192864 + 313 * a1 + 35) > 0xCu
    && *(uint8_t *)(combatUnits_192864 + 313 * a1 + 35) < 0x10u )
  {
    v19 = 3;
    v17 = v10;
    v18 = (int)v9;
    goto LABEL_24;
  }
  DrawPictureToBitmap_12F578((int)v9, (int)v10);
LABEL_31:
  if ( a2 == 100 )
  {
    sub_12DAFC((int)v9);
    sub_131528(v9, &v29, &v31, &v26, &v28);
    v20 = (int16_t)(v30 - v28 / 2);
    v21 = v27 - v26 / 2;
    v22 = (int)v9;
  }
  else
  {
    sub_12E374(v10, v9, a2, a2);
    sub_12DAFC((int)v10);
    sub_131528(v10, &v29, &v31, &v26, &v28);
    v20 = (int16_t)(v30 - v28 / 2);
    v21 = v27 - v26 / 2;
    v22 = (int)v10;
  }
  FlicDraw_12A478(v21, v20, v22);
  return ReleaseBlock_1113CC(mainPool_192ED4, v20);
}
// 192864: using guessed type int combatUnits_192864;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;


//----- (000AC87A) --------------------------------------------------------
/* wave 184: written from asm AC87A-ACB45 (Hex-Rays failed) - beam animation from ship a1 (eax)
   to ship a2 (edx): CMBTSFX.LBX 1, then 10 frames of sub_AC619 on the target */
void sub_AC87A(int a1, int a2)
{
  int16_t v28 = (int16_t)a1;  // [ebp-28h] push eax
  int16_t v_di = (int16_t)a2; // edi
  int16_t v10;                // [ebp-10h] frame count
  int v24;                    // [ebp-24h] work buffer
  int16_t v18, v20, v1C, v14; // [ebp-18h] [ebp-20h] [ebp-1Ch] [ebp-14h] line ends
  int16_t vC;                 // [ebp-0Ch] step
  int16_t v8, v4;
  int v_esi, v_r;
  uint8_t *v_s;

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( word_1998F6 != 1 || word_1998E0 )
    return;
  if ( !(int16_t)GetCombatUnitScreenPos_339A7(v_di, 0, 0) )   /* AC8A6 - the target */
  {
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_di);
    CenterCombatView_49D09(v_s[33], v_s[34]);
  }
  v_r = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 1, lbxCachePool_193174);   /* AC8CB */
  FlicUnpackIfNeeded_12B79D(v_r);
  v10 = *(int16_t *)(intptr_t)(v_r + 6);
  MarkBlock_1112EC(mainPool_192ED4, 50000);
  v24 = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType *)(intptr_t)mainPool_192ED4, 50000);
  GetCombatUnitSize_49ED1(v28, (_WORD *)&v18, (_WORD *)&v20);
  v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v28);
  v18 += (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0));
  v20 += (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2));
  GetCombatUnitSize_49ED1(v_di, (_WORD *)&v1C, (_WORD *)&v14);   /* AC957 */
  v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v_di);
  v1C += (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0));
  v14 += (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2));
  vC = word_19987E == 1 || word_1998CE ? 2 : 1;   /* AC98E */
  word_1998FC = v28;
  v_esi = PlaySoundEffect_147D7(10);
  for ( v8 = 0; v8 < v10; v8 += vC )   /* AC9D3 */
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    v_r = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 1, lbxCachePool_193174);
    FlicSetFrame_12B753(v_r, v8);
    DrawPictureToBitmap_12F578(v24, v_r);
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    DrawBeamLine_130098(v18, v20, v1C, v14, v24);   /* ACA37 */
    v_s = (uint8_t *)(intptr_t)(combatUnits_192864 + 313 * v28);
    DrawCombatUnit_30062(
      v28,
      (int16_t)(20 * (int16_t)(v_s[33] - combatViewX_1998F0)),
      (int16_t)(20 * (int16_t)(v_s[34] - combatViewY_1998F2)),
      v28);
    ResetWindow_128BE7();
    DisableClipping_12B65C();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(2);
  }
  word_1998FC = -1;   /* ACAAC */
  sub_112C96(v_esi, 10);
  v_esi = PlaySoundEffect_147D7(10);
  for ( v4 = 0; v4 < 10; v4 += vC )   /* ACACF */
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    sub_AC619(v_di, (int16_t)(10 * v4), 0, 0);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(1);
  }
  sub_112C96(v_esi, 10);
  ReleaseBlock_1113CC(mainPool_192ED4, 10);   /* ACB40 edx = 0Ah */
}


//----- (000ACB4A) --------------------------------------------------------
void sub_ACB4A( int a1, unsigned int a2)
{
  int v4; // edx
  int16_t v5; // ax
  int v6 = 0; // edx
  int v7; // eax
  int v8; // eax
  int v9 = 0; // eax
  int16_t v10; // [esp+8h] [ebp-24h] BYREF
  int16_t v11; // [esp+Ch] [ebp-20h] BYREF
  int v12; // [esp+10h] [ebp-1Ch] BYREF
  int v13; // [esp+14h] [ebp-18h]
  int v14; // [esp+18h] [ebp-14h]
  int v15; // [esp+1Ch] [ebp-10h]
  int v16; // [esp+20h] [ebp-Ch]
  int v17; // [esp+24h] [ebp-8h]
  int v18; // [esp+28h] [ebp-4h] BYREF
  int v19; // [ebp-28h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = a1;
  v5 = sub_33B19(a1);   /* wave 184: ACB60 test ax, ax */
  if ( !v5 )
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xABFED je epilog funkce */
  sub_34454(*(uint8_t *)(combatUnits_192864 + 313 * v4 + 37), &v11, &v10);
  if ( a2 < 2u )
  {
    if ( a2 != 1 )
      goto LABEL_12;
  }
  else if ( a2 > 2u )
  {
    if ( a2 >= 4u )
    {
      if ( a2 <= 4u )
      {
        v17 = 60;
      }
      else if ( a2 == 5 )
      {
        v17 = 36;
      }
    }
LABEL_12:
    HIWORD(v6) = HIWORD(combatUnits_192864);
    v7 = combatUnits_192864 + 313 * a1;
    LOWORD(v6) = *(uint8_t *)(v7 + 33) - combatViewX_1998F0;
    LOWORD(v7) = *(uint8_t *)(v7 + 34) - combatViewY_1998F2;
    word_1998FC = a1;
    v14 = 20 * v6;
    v13 = 20 * v7;
    if ( word_19987E == 1 || word_1998CE )
      v15 = Hook150_CodeDw(0xACC0F, 2);
    else
      v15 = Hook150_CodeDw(0xACC18, 1);
    v16 = 0;
    v19 = PlaySoundEffect_147D7(10);   /* ACC2D mov [var_28], eax */
    while ( (int16_t)v16 < (int16_t)v17 )
    {
      MarkTime_12C2A0();
      v8 = SetPageOff_124D41();
      CombatAnimationTick_2F4EE();
      GetCombatUnitPicture_32B26(a1, 0, (int16_t)a2, v16);
      sub_34454(a1, &v18, &v12);
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      FlicDraw_12A478(v18 + v14, v12 + v13, dword_19283C);
      DisableClipping_12B65C();
      LOWORD(v9) = ResetWindow_128BE7();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      ReleaseTime_12C2C6(1);
      v16 += v15;
    }
    word_1998FC = -1;
    sub_112C96(v19, 10);   /* wave 184: ACCD6 jmp ABFE8 - eax = [var_28] (PlaySoundEffect_147D7 handle) */
    return;
  }
  v17 = 24;
  goto LABEL_12;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 19283C: using guessed type int dword_19283C;
// 192864: using guessed type int combatUnits_192864;
// 19987E: using guessed type int16_t word_19987E;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998FC: using guessed type int16_t word_1998FC;


//----- (000ACCDB) --------------------------------------------------------
_DWORD *sub_ACCDB( int a1)
{
  int v1; // ecx
  int16_t v2; // si
  int *v3; // edx
  int v4 = 0; // eax
  int v5; // esi
  int *v6; // edx
  int v7 = 0; // eax
  int v8; // eax
  _DWORD *v9; // esi
  int v10; // edx
  int v12; // [esp+0h] [ebp-10h] BYREF
  int v13; // [esp+4h] [ebp-Ch] BYREF
  int v14; // [esp+8h] [ebp-8h] BYREF
  int v15; // [esp+Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 313 * a1;
  v2 = *(uint8_t *)(v1 + combatUnits_192864 + 66);
  v3 = &v15;
  GetCombatUnitSize_49ED1(a1, &v15, &v12);
  HIWORD(v4) = HIWORD(combatUnits_192864);
  LOWORD(v3) = *(uint8_t *)(v1 + combatUnits_192864 + 33) - combatViewX_1998F0;
  v15 += 20 * (_DWORD)v3;
  LOWORD(v4) = *(uint8_t *)(v1 + combatUnits_192864 + 34) - combatViewY_1998F2;
  v12 += 20 * v4;
  LOWORD(v4) = v2;
  v5 = 313 * v2;
  v6 = &v13;
  GetCombatUnitSize_49ED1(v4, &v13, &v14);
  HIWORD(v7) = HIWORD(combatUnits_192864);
  LOWORD(v6) = *(uint8_t *)(v5 + combatUnits_192864 + 33) - combatViewX_1998F0;
  v13 += 20 * (_DWORD)v6;
  LOWORD(v7) = *(uint8_t *)(v5 + combatUnits_192864 + 34) - combatViewY_1998F2;
  v14 += 20 * v7;
  FlicSetFrame_12B753(dword_192948, 6);
  sub_1320E9((_BYTE *)dword_192944);
  MarkBlock_1112EC(mainPool_192ED4, 6);
  v8 = GetRemainingBlockSpace_111499(mainPool_192ED4);
  v9 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v8 - 100);
  DrawPictureToBitmap_12F578((int)v9, dword_192948);
  sub_12DAFC((int)v9);
  SetWindow_128AB6(0, 0, 639, 350);
  EnableClipping_12B634();
  v10 = (int16_t)v12;
  DrawBeamLine_130098((int16_t)v15, (int16_t)v12, (int16_t)v13, (int16_t)v14, (int)v9);
  DisableClipping_12B65C();
  sub_1320E9((_BYTE *)dword_192950);
  return ReleaseBlock_1113CC(mainPool_192ED4, v10);
}
// 192864: using guessed type int combatUnits_192864;
// 192944: using guessed type int dword_192944;
// 192948: using guessed type int dword_192948;
// 192950: using guessed type int dword_192950;
// 192ED4: using guessed type int mainPool_192ED4;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;


//----- (000ACE08) --------------------------------------------------------
_BYTE *sub_ACE08( int a1, int a2, int a3)
{
  int v5; // edx
  int *v6; // edx
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int v10; // ecx
  int *v11; // edx
  int v12 = 0; // eax
  int v13; // esi
  int v14; // ecx
  int v15 = 0; // eax
  int v16; // edx
  int v17; // eax
  _DWORD *v18; // ebx
  int v19; // edx
  int v21; // [esp+0h] [ebp-18h]
  int v22; // [esp+4h] [ebp-14h] BYREF
  int v23; // [esp+8h] [ebp-10h] BYREF
  int v24; // [esp+Ch] [ebp-Ch] BYREF
  int v25; // [esp+10h] [ebp-8h] BYREF
  int v26; // [esp+14h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = 313 * a1;
  v21 = v5;
  LOWORD(v5) = *(uint8_t *)(v5 + combatUnits_192864 + 66);
  v26 = v5;
  v6 = &v25;
  v7 = GetCombatUnitSize_49ED1(a1, &v25, &v24);
  if ( a1 == curCombatUnit_1998F8 )
  {
    LOWORD(v7) = 20 * combatViewX_1998F0;
    v8 = a2 - v7;
    LOWORD(v7) = 20 * combatViewY_1998F2;
    v25 += v8;
    v24 += a3 - v7;
  }
  else
  {
    v9 = v21 + combatUnits_192864;
    LOWORD(v6) = *(uint8_t *)(v21 + combatUnits_192864 + 33) - combatViewX_1998F0;
    v25 += 20 * (_DWORD)v6;
    LOWORD(v9) = *(uint8_t *)(v21 + combatUnits_192864 + 34) - combatViewY_1998F2;
    v24 += 20 * v9;
  }
  v10 = (int16_t)v26;
  v11 = &v23;
  GetCombatUnitSize_49ED1(v26, &v23, &v22);
  HIWORD(v12) = HIWORD(v26);
  if ( (_WORD)v26 == curCombatUnit_1998F8 )
  {
    LOWORD(v12) = 20 * combatViewX_1998F0;
    v13 = a2 - v12;
    LOWORD(v12) = 20 * combatViewY_1998F2;
    v23 += v13;
    v22 += a3 - v12;
  }
  else
  {
    v14 = 313 * v10;
    HIWORD(v15) = HIWORD(combatUnits_192864);
    LOWORD(v11) = *(uint8_t *)(v14 + combatUnits_192864 + 33) - combatViewX_1998F0;
    v23 += 20 * (_DWORD)v11;
    LOWORD(v15) = *(uint8_t *)(v14 + combatUnits_192864 + 34) - combatViewY_1998F2;
    v22 += 20 * v15;
  }
  v16 = word_19987A % 3 + 4;
  FlicSetFrame_12B753(dword_192948, v16);
  sub_1320E9((_BYTE *)dword_192944);
  MarkBlock_1112EC(mainPool_192ED4, v16);
  v17 = GetRemainingBlockSpace_111499(mainPool_192ED4);
  v18 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v17 - 100);
  DrawPictureToBitmap_12F578((int)v18, dword_192948);
  sub_12DAFC((int)v18);
  v19 = (int16_t)v24;
  DrawBeamLine_130098((int16_t)v25, (int16_t)v24, (int16_t)v23, (int16_t)v22, (int)v18);
  ReleaseBlock_1113CC(mainPool_192ED4, v19);
  return sub_1320E9((_BYTE *)dword_192950);
}
// 192864: using guessed type int combatUnits_192864;
// 192944: using guessed type int dword_192944;
// 192948: using guessed type int dword_192948;
// 192950: using guessed type int dword_192950;
// 192ED4: using guessed type int mainPool_192ED4;
// 19987A: using guessed type int16_t word_19987A;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;


//----- (000ACF83) --------------------------------------------------------
int sub_ACF83( int a1, int a2, int a3)
{
  int v4; // eax
  int v5; // edx
  int v6; // eax
  int16_t *v7; // esi
  int v8 = 0; // edx
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // ecx
  int v13; // edx
  int v14 = 0; // eax
  int v15; // eax
  int v16; // edx
  int v17; // eax
  int v18; // eax
  uint8_t v19; // al
  int v20; // edx
  int v21 = 0; // eax
  int v22; // esi
  int v23; // ebx
  int v24; // ecx
  int v25; // eax
  int16_t v26; // bx
  int16_t v27; // si
  int result; // eax
  int16_t v29; // [esp+0h] [ebp-4Ch]
  int v30; // [esp+4h] [ebp-48h]
  int v31; // [esp+8h] [ebp-44h]
  int v32 = 0; // [esp+10h] [ebp-3Ch]
  int16_t v33; // [esp+14h] [ebp-38h]
  int v34; // [esp+18h] [ebp-34h] BYREF
  int v35; // [esp+1Ch] [ebp-30h]
  int v36; // [esp+20h] [ebp-2Ch]
  int v37; // [esp+24h] [ebp-28h]
  int v38; // [esp+28h] [ebp-24h]
  int v39; // [esp+2Ch] [ebp-20h] BYREF
  int v40; // [esp+30h] [ebp-1Ch] BYREF
  int v41; // [esp+34h] [ebp-18h]
  int v42; // [esp+38h] [ebp-14h]
  int v43; // [esp+3Ch] [ebp-10h] BYREF
  int v44; // [esp+40h] [ebp-Ch]
  int v45; // [esp+44h] [ebp-8h]
  int v46; // [esp+48h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v29 = a1;   /* wave 181: v29 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v5 = 313 * a1 + combatUnits_192864;
  v4 = v5 + 11 * a3;
  LOWORD(v32) = 0;
  v46 = 0;
  LOWORD(v5) = *(uint8_t *)(v4 + 91);
  LOWORD(v4) = *(_WORD *)(v4 + 82);
  v35 = v5;
  v33 = v4;
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    if ( !(uint16_t)GetCombatUnitScreenPos_339A7(a2, v5, a2) )
      CenterCombatView_49D09(*(uint8_t *)(combatUnits_192864 + 313 * a2 + 33), *(uint8_t *)(combatUnits_192864 + 313 * a2 + 34));
    v6 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 14, lbxCachePool_193174);
    v7 = (int16_t *)v6;
    LOWORD(v6) = *(_WORD *)(v6 + 6);
    v37 = v6;
    GetCombatUnitSize_49ED1(v29, &v40, &v43);
    HIWORD(v8) = HIWORD(combatUnits_192864);
    v9 = combatUnits_192864 + 313 * v29;
    v40 -= 20;
    v43 -= 20;
    LOWORD(v8) = *(uint8_t *)(v9 + 33) - combatViewX_1998F0;
    v40 += 20 * v8;
    LOWORD(v9) = *(uint8_t *)(v9 + 34) - combatViewY_1998F2;
    v43 += 20 * v9;
    v44 = v40;
    v36 = v43;
    GetCombatUnitSize_49ED1(a2, &v39, &v34);
    HIWORD(v8) = HIWORD(combatUnits_192864);
    v10 = combatUnits_192864 + 313 * a2;
    v39 -= 20;
    v34 -= 20;
    LOWORD(v8) = *(uint8_t *)(v10 + 33) - combatViewX_1998F0;
    v39 += 20 * v8;
    LOWORD(v10) = *(uint8_t *)(v10 + 34) - combatViewY_1998F2;
    v34 += 20 * v10;
    if ( word_199900 )
      v41 = 24;
    else
      v41 = 6;
    v31 = PlaySoundEffect_147D7(27);
    while ( (_WORD)v40 != (_WORD)v39 || (_WORD)v43 != (_WORD)v34 )
    {
      v11 = SetPageOff_124D41();
      CombatAnimationTick_2F4EE();
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      v12 = (int16_t)v46;
      v7 = (int16_t *)LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 14, lbxCachePool_193174);
      FlicSetFrame_12B753((int)v7, v12);
      FlicDraw_12A478(v40, v43, (int)v7);
      DisableClipping_12B65C();
      v13 = (v12 + 1) % (int16_t)v37;
      LOWORD(v14) = ResetWindow_128BE7();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      v46 = v13;
      sub_1344B0((int16_t *)&v40, (int16_t *)&v43, v44, v36, v39, v34, v41);
    }
    sub_112C96(v31, 10);
    v15 = 313 * a2;
    LOBYTE(v15) = *(_BYTE *)(combatUnits_192864 + v15 + 37);
    if ( (_BYTE)v15 )
    {
      if ( (uint8_t)v15 <= 2u )
      {
        v16 = 37;
      }
      else if ( (uint8_t)v15 <= 3u )
      {
        v16 = 38;
      }
      else
      {
        if ( (uint8_t)v15 > 5u )
          goto LABEL_22;
        v16 = 39;
      }
    }
    else
    {
      v16 = 36;
    }
    v15 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, v16, lbxCachePool_193174);
    v7 = (int16_t *)v15;
LABEL_22:
    LOWORD(v15) = v7[3];
    v45 = v15;
    v40 = (int16_t)v40 + 20 - *v7 / 2;
    v17 = v7[1] / 2;
    v43 = (int16_t)v43 + 20 - v17;
    LOWORD(v17) = word_199900 != 0;
    v38 = v17 + 1;
    v42 = 0;
    v30 = PlaySoundEffect_147D7(68);
    while ( 1 )
    {
      if ( (int16_t)v42 >= (int16_t)v45 )
      {
        sub_112C96(v30, 10);
        goto LABEL_36;
      }
      v18 = SetPageOff_124D41();
      CombatAnimationTick_2F4EE();
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      sub_1320E9((_BYTE *)dword_192954);
      v19 = *(_BYTE *)(313 * a2 + combatUnits_192864 + 37);
      if ( !v19 )
        break;
      if ( v19 <= 2u )
      {
        v20 = 37;
        goto LABEL_32;
      }
      if ( v19 <= 3u )
      {
        v20 = 38;
        goto LABEL_32;
      }
      if ( v19 <= 5u )
      {
        v20 = 39;
        goto LABEL_32;
      }
LABEL_33:
      FlicSetFrame_12B753((int)v7, (int16_t)v42);
      FlicDraw_12A478(v40, v43, (int)v7);
      sub_1320E9((_BYTE *)dword_192950);
      DisableClipping_12B65C();
      LOWORD(v21) = ResetWindow_128BE7();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      v42 += v38;
    }
    v20 = 36;
LABEL_32:
    v7 = (int16_t *)LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, v20, lbxCachePool_193174);
    goto LABEL_33;
  }
LABEL_36:
  v22 = 14 * v33;
  v23 = word_199224[*(uint8_t *)(combatUnits_192864 + 313 * v29 + 32)];
  v24 = v23 * word_17F817[v22] / 100;
  v25 = v23 * word_17F819[v22] / 100;
  v26 = 0;
  v27 = v25 - v24;
  while ( v26 < (int16_t)v35 )
  {
    ++v26;
    v32 = v27 * (int16_t)Random_1247A0(0x64u) / 100 + (int16_t)v24 + (int16_t)v32;
  }
  result = combatUnits_192864 + 313 * a2;
  *(_WORD *)(result + 67) += v32;
  return result;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 17F817: using guessed type int16_t word_17F817[];
// 17F819: using guessed type int16_t word_17F819[];
// 192864: using guessed type int combatUnits_192864;
// 192950: using guessed type int dword_192950;
// 192954: using guessed type int dword_192954;
// 193174: using guessed type int lbxCachePool_193174;
// 199224: using guessed type int16_t word_199224[15];
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F6: using guessed type int16_t word_1998F6;
// 199900: using guessed type int16_t word_199900;


//----- (000AD3CA) --------------------------------------------------------
void sub_AD3CA( int a1, int a2)
{
  _DWORD *v2; // esi
  int v3; // ecx
  int *v4; // edx
  int v5 = 0; // eax
  int v6; // ecx
  int *v7; // edx
  int v8 = 0; // eax
  int16_t v9; // di
  int v10; // edx
  _BYTE *v11; // eax
  int v12; // eax
  int v13; // eax
  int v16; // [esp+8h] [ebp-10h] BYREF
  int v17; // [esp+Ch] [ebp-Ch] BYREF
  int v18; // [esp+10h] [ebp-8h] BYREF
  int v19; // [esp+14h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_18 (word ptr): read as a word */
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    MarkBlock_1112EC(mainPool_192ED4, 50000);
    v2 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 50000);
    v3 = 313 * a1;
    v4 = &v19;
    GetCombatUnitSize_49ED1(a1, &v19, &v17);
    HIWORD(v5) = HIWORD(combatUnits_192864);
    LOWORD(v4) = *(uint8_t *)(v3 + combatUnits_192864 + 33) - combatViewX_1998F0;
    v19 += 20 * (_DWORD)v4;
    LOWORD(v5) = *(uint8_t *)(v3 + combatUnits_192864 + 34) - combatViewY_1998F2;
    v17 += 20 * v5;
    v6 = 313 * a2;
    v7 = &v18;
    GetCombatUnitSize_49ED1(a2, &v18, &v16);
    HIWORD(v8) = HIWORD(combatUnits_192864);
    LOWORD(v7) = *(uint8_t *)(v6 + combatUnits_192864 + 33) - combatViewX_1998F0;
    v18 += 20 * (_DWORD)v7;
    LOWORD(v8) = *(uint8_t *)(v6 + combatUnits_192864 + 34) - combatViewY_1998F2;
    v9 = 0;
    v16 += 20 * v8;
    do
    {
      MarkTime_12C2A0();
      SetPageOff_124D41();
      FlicSetFrame_12B753(dword_192948, v9);
      DrawPictureToBitmap_12F578((int)v2, dword_192948);
      sub_12DAFC((int)v2);
      sub_1320E9((_BYTE *)dword_192944);
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      v10 = (int16_t)v17;
      DrawBeamLine_130098((int16_t)v19, (int16_t)v17, (int16_t)v18, (int16_t)v16, (int)v2);
      ResetWindow_128BE7();
      DisableClipping_12B65C();
      v11 = sub_1320E9((_BYTE *)dword_192950);
      v12 = CombatAnimationTick_2F4EE();
      TogglePagesWithAudio_1077D(v12, 0, 0, 0);
      ++v9;
      ReleaseTime_12C2C6(1);
    }
    while ( v9 < 8 );
    ReleaseBlock_1113CC(mainPool_192ED4, v10);
  }
  *(_BYTE *)(313 * a1 + combatUnits_192864 + 66) = a2;
  v13 = GetCombatUnitSpeed_4528F(a2);   /* wave 184: AD54E result */
  if ( g_orion150 )   /* 1.50 0AD561: sub_1E0DA9 - sub_1F9EC7(ship) with byte 2400A7 instead of the store */
    Hook150_1E0DA9(combatUnits_192864 + 313 * a2);
  else
    *(_WORD *)(combatUnits_192864 + 313 * a2 + 59) = v13;
  RedrawCombatScreen_2C601(313 * a2, v13);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xABFED je epilog funkce */
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 192864: using guessed type int combatUnits_192864;
// 192944: using guessed type int dword_192944;
// 192948: using guessed type int dword_192948;
// 192950: using guessed type int dword_192950;
// 192ED4: using guessed type int mainPool_192ED4;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F6: using guessed type int16_t word_1998F6;


//----- (000AD580) --------------------------------------------------------
void sub_AD580( int a1, int a2)
{
  int v3; // eax
  int16_t *v4; // ecx
  int v5; // esi
  int16_t v6; // bx
  int v7; // eax
  uint8_t v8; // dl
  int v9; // esi
  int v10; // ebx
  int v11; // edx
  int v12; // esi
  int v13; // esi
  int v14; // esi
  int v15; // eax
  int v16; // esi
  int v17; // eax
  int16_t *v18; // edx
  int v19; // eax
  int16_t v20; // bx
  int v21; // [esp+0h] [ebp-10h] BYREF
  int v22; // [esp+4h] [ebp-Ch] BYREF
  int v23; // [esp+8h] [ebp-8h]
  int v24; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v23 = a2;
  MarkBlock_1112EC(mainPool_192ED4, 80);
  v3 = GetPictureBufferSize_12DAA4(80, 80);
  v4 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v3);
  GetCombatUnitSize_49ED1(a1, &v22, &v21);
  v22 += v23;
  v21 += v24;
  v5 = combatUnits_192864 + 313 * a1;
  v6 = *(uint8_t *)(v5 + 35) % 4;
  if ( *(_BYTE *)(v5 + 35) == 4 || *(_BYTE *)(v5 + 35) == 12 )
    v6 = 4;
  v7 = combatUnits_192864 + 313 * a1;
  v8 = *(_BYTE *)(v7 + 37);
  if ( v8 )
  {
    if ( v8 <= 2u )
    {
      if ( (((int)*(uint8_t *)(v7 + 35) >> 2) & 1) != 0 )
      {
        v12 = 4 - v6;
        v10 = lbxCachePool_193174;
        v9 = v12 + 26;
        goto LABEL_22;
      }
      v11 = lbxCachePool_193174;
      v9 = v6 + 26;
    }
    else
    {
      if ( v8 > 3u )
      {
        if ( v8 > 5u )
        {
LABEL_23:
          v17 = (int)*(uint8_t *)(313 * a1 + combatUnits_192864 + 35) >> 2;
          if ( v17 )
          {
            switch ( v17 )
            {
              case 1:
                v18 = v4;
                v19 = (int)v4;
                v20 = 0;
                goto LABEL_26;
              case 3:
                v20 = 3;
                v18 = v4;
                v19 = (int)v4;
LABEL_26:
                sub_12DFB2(v19, v18, v20);
                break;
              default:
                break;
            }
          }
          sub_1320E9((_BYTE *)dword_192954);
          v22 = (int16_t)v22 - *v4 / 2;
          v21 = (int16_t)v21 - v4[1] / 2;
          sub_12DAFC((int)v4);
          FlicDraw_12A478(v22, v21, (int)v4);
          ReleaseBlock_1113CC(mainPool_192ED4, 0);   /* wave 184: AD7E5 jmp ACF6A */
          sub_1320E9((_BYTE *)dword_192950);
          return;
        }
        if ( (((int)*(uint8_t *)(v7 + 35) >> 2) & 1) != 0 )
        {
          v14 = 4 - v6;
          v10 = lbxCachePool_193174;
          v9 = v14 + 16;
        }
        else
        {
          v9 = v6 + 21;
          v10 = lbxCachePool_193174;
        }
LABEL_22:
        v15 = GetEString_CDF5C(224);
        v16 = LbxCacheLoad_127C27(v15, v9, v10);
        FlicSetFrame_12B753(v16, word_19987A % *(int16_t *)(v16 + 6));
        DrawPictureToBitmap_12F578((int)v4, v16);
        goto LABEL_23;
      }
      if ( (((int)*(uint8_t *)(v7 + 35) >> 2) & 1) != 0 )
      {
        v13 = 4 - v6;
        v10 = lbxCachePool_193174;
        v9 = v13 + 21;
        goto LABEL_22;
      }
      v11 = lbxCachePool_193174;
      v9 = v6 + 21;
    }
  }
  else
  {
    if ( (((int)*(uint8_t *)(v7 + 35) >> 2) & 1) != 0 )
    {
      v9 = 4 - v6 + 31;
      v10 = lbxCachePool_193174;
      goto LABEL_22;
    }
    v11 = lbxCachePool_193174;
    v9 = v6 + 31;
  }
  v10 = v11;
  goto LABEL_22;
}
// 192864: using guessed type int combatUnits_192864;
// 192954: using guessed type int dword_192954;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19987A: using guessed type int16_t word_19987A;


//----- (000AD7F5) --------------------------------------------------------
/* wave 184: from asm (Hex-Rays failed) - 8 frames of CMBTSFX.LBX entry 15 over combat ship a1
   (eax) at the screen point of GetCombatUnitScreenPos_34543; a2 / a3 (edx / ebx) go to DrawBeamLine_130098. The end is the
   shared tail loc_ACF6A of sub_ACE08 (edx = 10 from AD96A). */
void sub_AD7F5(int a1, int a2, int a3)
{
  int16_t v4;  // [var_18]
  int16_t v5;  // [var_14]
  int16_t v6;  // [var_8] frame
  int16_t v7;  // [var_C] count
  int v8;      // [var_1C]
  int v9;      // esi - work buffer
  int v10;     // ebx - the LBX entry
  uint8_t *v11;

  GetCombatUnitScreenPos_34543((int16_t)a1, (_WORD *)&v4, (_WORD *)&v5);
  SaveWindow_128B49();
  FlicUnpackIfNeeded_12B79D(LbxCacheLoad_127C27((int)(intptr_t)aCmbtsfxLbx_0, 15, lbxCachePool_193174));
  MarkBlock_1112EC(mainPool_192ED4, 50000);
  v6 = 0;
  v9 = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType *)(intptr_t)mainPool_192ED4, 50000);   /* AD843: edx = 0C350h */
  word_1998FC = (int16_t)a1;
  v8 = PlaySoundEffect_147D7(20);
  v7 = 0;
  sub_1320E9((_BYTE *)(intptr_t)dword_19294C);
  do
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CombatAnimationTick_2F4EE();
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    v10 = LbxCacheLoad_127C27((int)(intptr_t)aCmbtsfxLbx_0, 15, lbxCachePool_193174);
    FlicSetFrame_12B753(v10, v6 % 3);   /* AD8BE idiv ecx (3) - edx = the remainder */
    DrawPictureToBitmap_12F578(v9, v10);
    sub_12DAFC(v9);
    DrawBeamLine_130098(v4, v5, (int16_t)a2, (int16_t)a3, v9);
    SetWindow_128AB6(0, 0, 639, 350);
    EnableClipping_12B634();
    v11 = (uint8_t *)(intptr_t)combatUnits_192864 + 313 * (int16_t)a1;
    ++v7;
    DrawCombatUnit_30062((int16_t)a1, (int16_t)(20 * (v11[0x21] - combatViewX_1998F0)), (int16_t)(20 * (v11[0x22] - combatViewY_1998F2)), (int16_t)a1);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(1);
    ++v6;
  }
  while ( v7 < 8 );
  sub_112C96(v8, 10);
  word_1998FC = -1;
  RestoreWindow_128B98();
  ReleaseBlock_1113CC(mainPool_192ED4, 10);   /* loc_ACF6A */
  sub_1320E9((_BYTE *)(intptr_t)dword_192950);
}


//----- (000AD98A) --------------------------------------------------------
_BOOL1 sub_AD98A( int a1, int a2, int a3)
{
  int v4; // ecx
  int v5 = 0; // edx
  int v6; // eax
  int v7; // esi
  int *v8; // edx
  int v9 = 0; // eax
  int16_t v10; // si
  int v11; // eax
  int v12; // ecx
  int v13; // ebx
  int v14; // eax
  int v15; // eax
  int v16; // esi
  _BOOL2 v17; // ax
  _BOOL1 result; // al
  _BOOL2 v19; // [esp-8h] [ebp-4Ch]
  _DWORD *v20; // [esp+0h] [ebp-44h]
  int v21; // [esp+4h] [ebp-40h]
  int v22; // [esp+Ch] [ebp-38h] BYREF
  int v23; // [esp+10h] [ebp-34h] BYREF
  int v24; // [esp+14h] [ebp-30h] BYREF
  int v25; // [esp+18h] [ebp-2Ch] BYREF
  int v26; // [esp+1Ch] [ebp-28h] BYREF
  int v27; // [esp+20h] [ebp-24h] BYREF
  int v28; // [esp+24h] [ebp-20h]
  int v29; // [esp+28h] [ebp-1Ch]
  int v30; // [esp+2Ch] [ebp-18h]
  int v31; // [esp+30h] [ebp-14h]
  int v32; // [esp+34h] [ebp-10h]
  int v33; // [esp+38h] [ebp-Ch]
  int v34; // [esp+3Ch] [ebp-8h]
  int v35; // [esp+40h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v33 = a2;
  v28 = a3;
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    if ( !(uint16_t)GetCombatUnitScreenPos_339A7(a2, a2, (int16_t)a2) )
      CenterCombatView_49D09(
        *(uint8_t *)(combatUnits_192864 + 313 * (int16_t)a2 + 33),
        *(uint8_t *)(combatUnits_192864 + 313 * (int16_t)a2 + 34));
    LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 41, lbxCachePool_193174);
    v4 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 40, lbxCachePool_193174);
    FlicUnpackIfNeeded_12B79D(v4);
    ApplyPaletteChanges_131F7B();
    MarkBlock_1112EC(mainPool_192ED4, 50000);
    v20 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 50000);
    GetCombatUnitSize_49ED1(a1, &v24, &v27);
    HIWORD(v5) = HIWORD(combatUnits_192864);
    v6 = combatUnits_192864 + 313 * a1;
    LOWORD(v5) = *(uint8_t *)(v6 + 33) - combatViewX_1998F0;
    v24 += 20 * v5;
    LOWORD(v6) = *(uint8_t *)(v6 + 34) - combatViewY_1998F2;
    v27 += 20 * v6;
    v7 = 313 * (int16_t)v33;
    v8 = &v22;
    GetCombatUnitSize_49ED1(v33, &v22, &v26);
    HIWORD(v9) = HIWORD(combatUnits_192864);
    LOWORD(v8) = *(uint8_t *)(v7 + combatUnits_192864 + 33) - combatViewX_1998F0;
    v22 += 20 * (_DWORD)v8;
    LOWORD(v9) = *(uint8_t *)(v7 + combatUnits_192864 + 34) - combatViewY_1998F2;
    v9 *= 20;
    v26 += v9;
    LOWORD(v9) = *(_WORD *)(v4 + 6);
    v29 = v9;
    if ( word_19987E == 1 || word_1998CE )
      v31 = 2;
    else
      v31 = 1;
    v10 = 0;
    v21 = PlaySoundEffect_147D7(20);
    while ( v10 < (int16_t)v29 )
    {
      MarkTime_12C2A0();
      v11 = SetPageOff_124D41();
      CombatAnimationTick_2F4EE();
      v12 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 40, lbxCachePool_193174);
      FlicSetFrame_12B753(v12, v10);
      DrawPictureToBitmap_12F578((int)v20, v12);
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      DrawBeamLine_130098((int16_t)v24, (int16_t)v27, (int16_t)v22, (int16_t)v26, (int)v20);
      if ( v10 > 8 )
      {
        v13 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, 41, lbxCachePool_193174);
        FlicSetFrame_12B753(v13, v10 - 9);
        sub_1320E9((_BYTE *)dword_1928AC);
        FlicDraw_12A478(v22 - 60, v26 - 60, v13);
      }
      ResetWindow_128BE7();
      DisableClipping_12B65C();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      ReleaseTime_12C2C6(2);
      v10 += v31;
    }
    sub_112C96(v21, 10);
    ReleaseBlock_1113CC(mainPool_192ED4, 10);
  }
  v15 = (int16_t)v28 * word_17FC41 * word_199224[*(uint8_t *)(combatUnits_192864 + 313 * a1 + 32)] / 100;
  v32 = 0;
  v34 = 0;
  v35 = 0;
  v16 = (int16_t)v33;
  v30 = v15;
  do
  {
    v25 = v30;
    v23 = 0;
    v19 = CombatUnitHasWorkingSystem_4B0D3(a1, 1);
    v17 = CombatUnitHasWorkingSystem_4B0D3(a1, 32);
    sub_39985(v16, (int16_t *)&v25, (int16_t *)&v23, (int16_t)v35, 0, 0, v17, v19, 0);
    v32 += v25;
    result = v23;
    ++v35;
    v34 += v23;
  }
  while ( (int16_t)v35 < 4 );
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    sub_1320E9((_BYTE *)dword_192950);
    sub_A93AA(
      (int16_t)(20 * (*(uint8_t *)(combatUnits_192864 + 313 * v16 + 33) - combatViewX_1998F0)),
      (int16_t)(20 * (*(uint8_t *)(combatUnits_192864 + 313 * v16 + 34) - combatViewY_1998F2)),
      v16,
      1,
      v32,
      v34);
    return sub_A94A1();
  }
  return result;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 17FC41: using guessed type int16_t word_17FC41;
// 192864: using guessed type int combatUnits_192864;
// 1928AC: using guessed type int dword_1928AC;
// 192950: using guessed type int dword_192950;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 199224: using guessed type int16_t word_199224[15];
// 19987E: using guessed type int16_t word_19987E;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F6: using guessed type int16_t word_1998F6;


//----- (000ADCFF) --------------------------------------------------------
void sub_ADCFF()
{
  if ( !dword_182760 )
  {
    dword_182760 = PlaySoundEffect_147D7(31);
    sub_112C29(dword_182760, -1);
  }
}
// 182760: using guessed type int dword_182760;


//----- (000ADD24) --------------------------------------------------------
int sub_ADD24()
{
  int result; // eax

  result = sub_112C96(dword_182760, 10);
  dword_182760 = 0;
  return result;
}
// 182760: using guessed type int dword_182760;


//----- (000ADD40) --------------------------------------------------------
void sub_ADD40( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v6; // si
  _WORD v7[4]; // [esp+4h] [ebp-10h] BYREF
  int v8; // [esp+Ch] [ebp-8h]
  int16_t v9; // [esp+10h] [ebp-4h] BYREF

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  v8 = a2;
  v6 = a4;
  if ( a4 >= 100 )
    v6 = 99;
  if ( v6 > 1 )
  {
    CreateBlankPicture_12D8F5(98, 98, dword_192824);
    CreateBlankPicture_12D8F5(98, 98, dword_19283C);
    *(_BYTE *)(313 * a1 + combatUnits_192864 + 35) += a5;
    GetCombatUnitPicture_32B26(a1, 0, 0, 0);
    *(_BYTE *)(313 * a1 + combatUnits_192864 + 35) -= a5;
    sub_12E374((int16_t *)dword_192824, (int16_t *)dword_19283C, v6, v6);
    GetCombatUnitSize_49ED1(a1, v7, &v9);
    FlicDrawCentered_C5CFF((int16_t)v8 + (int16_t)v7[0], (int16_t)a3 + v9, (int16_t *)dword_192824);   /* ADDF4: movsx eax, word ptr [var_C] (= ebx a3) */
  }
  else
  {
    *(_BYTE *)(313 * a1 + combatUnits_192864 + 36) = 5;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xAEBED je epilog funkce */
}
// 192824: using guessed type int dword_192824;
// 19283C: using guessed type int dword_19283C;
// 192864: using guessed type int combatUnits_192864;


//----- (000ADE18) --------------------------------------------------------
void sub_ADE18(int a1, int a2, int a3, int a4, int a5)
{
  int16_t v5; // di
  int v6; // ebx
  int *v7; // edx
  int v8 = 0; // eax
  int v9; // eax
  int v10; // edx
  char *v11; // eax
  int v12; // ebx
  int v13; // eax
  int v14 = 0; // edx
  int16_t v15; // si
  int v16; // edx
  int16_t v17; // bx
  int16_t v18; // dx
  int v19; // ebx
  int v20; // edx
  int v21; // eax
  int v22; // eax
  int v23; // edx
  int v24; // ebx
  int v25; // eax
  int16_t i; // si
  int16_t v27; // bx
  int v28; // eax
  int v29; // ecx
  int v30; // eax
  int v31 = 0; // edx
  int16_t v32; // ax
  int v33; // edx
  char *v34; // eax
  int v35; // ebx
  int16_t v36; // dx
  int v37 = 0; // eax
  int v38; // ecx
  int v39; // edx
  int16_t *v40; // eax
  int v41; // eax
  int v42; // edx
  int v43; // eax
  int v44; // ebx
  int v45; // eax
  int16_t v46; // si
  int16_t j; // bx
  int v48; // edx
  int v49; // eax
  int16_t v50; // si
  int16_t k; // bx
  int16_t m; // bx
  int v53; // esi
  int16_t v54; // bx
  int16_t v55; // ax
  int v56; // eax
  int16_t v57; // bx
  signed int v58; // edx
  int16_t n; // si
  int16_t v60; // bx
  int16_t ii; // cx
  int v62; // eax
  int v63; // edx
  int v64; // eax
  int v65; // edx
  int v66; // eax
  int16_t v67; // bx
  int16_t jj; // cx
  int16_t v69; // bx
  int16_t kk; // cx
  int v71; // eax
  unsigned int v72; // ebx
  unsigned int v73; // edx
  int v74; // ecx
  int v75; // eax
  int16_t v76; // ax
  int16_t v77; // ax
  int v78; // ebx
  int v79; // eax
  int16_t mm; // si
  int v81; // eax
  int16_t v82; // ax
  int v83; // ecx
  int v84; // eax
  _DWORD *v85; // eax
  int v86; // [esp+0h] [ebp-304h]
  int v87; // [esp+4h] [ebp-300h]
  int v88; // [esp+8h] [ebp-2FCh]
  int v89; // [esp+Ch] [ebp-2F8h]
  int v90[163]; // [esp+10h] [ebp-2F4h] BYREF
  _BYTE *v91; // [esp+29Ch] [ebp-68h]
  int v92; // [esp+2A0h] [ebp-64h]
  int v93; // [esp+2A4h] [ebp-60h]
  int16_t *v94; // [esp+2A8h] [ebp-5Ch]
  int v95; // [esp+2ACh] [ebp-58h]
  int v96; // [esp+2B0h] [ebp-54h]
  int v97; // [esp+2B4h] [ebp-50h]
  int v98; // [esp+2B8h] [ebp-4Ch]
  int v99; // [esp+2BCh] [ebp-48h] BYREF
  int v100; // [esp+2C0h] [ebp-44h]
  _DWORD v101[2]; // [esp+2C4h] [ebp-40h] BYREF
  unsigned int v102; // [esp+2CCh] [ebp-38h]
  int v103; // [esp+2D0h] [ebp-34h] BYREF
  int v104; // [esp+2D4h] [ebp-30h] BYREF
  int v105; // [esp+2D8h] [ebp-2Ch] BYREF
  int v106; // [esp+2DCh] [ebp-28h] BYREF
  int v107; // [esp+2E0h] [ebp-24h]
  int v108; // [esp+2E4h] [ebp-20h]
  int v109; // [esp+2E8h] [ebp-1Ch]
  int v110; // [esp+2ECh] [ebp-18h] BYREF
  int v111; // [esp+2F0h] [ebp-14h] BYREF
  int16_t yAE460 = 0;   /* AE460: the y of the DrawCombatUnit_30062 call (ebx) */
  int v112; // [esp+2F4h] [ebp-10h]
  int v113; // [esp+2F8h] [ebp-Ch]
  int v114; // [esp+2FCh] [ebp-8h]
  char v115; // [esp+300h] [ebp-4h]

  a4 = (int16_t)a4;   /* ecx spilled to var_304 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v89 = a1;
  v88 = a2;
  v87 = a3;
  v86 = a4;
  qmemcpy(v90, &word_AB756, 0xFAu);
  v115 = 1;
  v5 = 0;
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    v6 = (int16_t)a1;
    if ( !(uint16_t)GetCombatUnitScreenPos_339A7(a1, a2, (int16_t)a1) )
      CenterCombatView_49D09(*(uint8_t *)(combatUnits_192864 + 313 * v6 + 33), *(uint8_t *)(combatUnits_192864 + 313 * v6 + 34));
  }
  v7 = &v99;
  GetCombatUnitSize_49ED1(v89, &v99, &v103);
  LOWORD(v7) = 20 * combatViewX_1998F0;
  v99 = v99 + v88 - (_DWORD)v7;
  HIWORD(v8) = HIWORD(v99);
  LOWORD(v8) = 20 * combatViewY_1998F2;
  v103 = v103 + v87 - v8;
  MarkBlock_1112EC(mainPool_192ED4, v103);
  sub_BB7DB();
  if ( (uint16_t)a4 < 2u )
  {
    v91 = (_BYTE *)dword_192928;
    goto LABEL_11;
  }
  if ( (uint16_t)a4 <= 2u )
  {
LABEL_11:
    v9 = 20;
    v115 = 1;
LABEL_15:
    PlaySoundEffect_147D7(v9);
    goto LABEL_16;
  }
  if ( (uint16_t)a4 <= 3u )
  {
    v91 = (_BYTE *)dword_1928C4;
    PlaySoundEffect_147D7(47);
    PlaySoundEffect_147D7(8);
    v115 = 0;
    if ( Hook150_1E4CFD(0xAu, v89) != 1 )   /* 1.50 ADF1F */
      goto LABEL_16;
    v9 = 33;
    goto LABEL_15;
  }
  if ( (_WORD)a4 == 4 )
  {
    v91 = (_BYTE *)dword_1928C4;
    PlaySoundEffect_147D7(25);
    v9 = 8;
    v115 = 0;
    if ( g_orion150 )   /* 1.50 0ADF42, ADF47..ADF4A: sub_1E4D23 */
    {
      PlaySoundEffect_147D7(8);
      if ( *Hook150_Eseg(0x23F077) == 1 && *(int8_t *)(combatUnits_192864 + 313 * (int16_t)v89 + 173) > -1 )
      {
        v9 = 33;
        goto LABEL_15;
      }
      goto LABEL_16;
    }
    goto LABEL_15;
  }
LABEL_16:
  if ( (uint16_t)a4 < 2u )
  {
    v10 = 52;
LABEL_22:
    v11 = aCmbtsfxLbx_0;
    v12 = lbxCachePool_193174;
LABEL_26:
    v94 = (int16_t *)LbxCacheLoad_127C27((int)v11, v10, v12);
    goto LABEL_27;
  }
  if ( (uint16_t)a4 <= 2u )
  {
    v10 = 6;
    goto LABEL_22;
  }
  if ( (uint16_t)a4 <= 3u )
  {
    v11 = aSphersfxLbx;
    v12 = lbxCachePool_193174;
    v10 = 0;
    goto LABEL_26;
  }
  if ( (_WORD)a4 == 4 )
  {
    v10 = 1;
    v11 = aSphersfxLbx;
    v12 = lbxCachePool_193174;
    goto LABEL_26;
  }
LABEL_27:
  v13 = *v94 / 2 * (*v94 / 2);
  HIWORD(v14) = HIWORD(v94);
  LOWORD(v14) = v94[3];
  v15 = 1;
  v98 = v14;
  v93 = v13;
  while ( v15 < numCombatUnits_1998C0 )
  {
    v16 = 313 * v15;
    if ( !*(_BYTE *)(v16 + combatUnits_192864 + 36)
      && !IsCombatUnitPresent_3E563(v15)
      && v15 != (_WORD)v89
      && *(_BYTE *)(v16 + combatUnits_192864 + 36) != 5
      && !(g_orion150 && *(_BYTE *)(v16 + combatUnits_192864 + 64) == 4) )   /* 1.50 0AE012: sub_1E12E1 */
    {
      GetCombatUnitScreenPos_34543(v15, &v110, &v104);
      v17 = abs32((int16_t)v110 - (int16_t)v99);
      v18 = abs32((int16_t)v104 - (int16_t)v103);
      v19 = v18 * v18 + v17 * v17;
      if ( g_orion150 ? Hook150_1E966B(v89, v15, Hook150_ClassWeapon(v86)) > 0 : v19 <= v93 )   /* 1.50 0AE05C: sub_1E2716 */
      {
        if ( (int)abs32((int16_t)v99 - (int16_t)v110) >= (int)abs32((int16_t)v103 - (int16_t)v104) )
        {
          v20 = (int16_t)v99;
          v21 = (int16_t)v110;
        }
        else
        {
          v20 = (int16_t)v103;
          v21 = (int16_t)v104;
        }
        v22 = (int)abs32(v20 - v21) / 20;
        v23 = v5++;
        *((_WORD *)&v90[138] + v23) = v22;
        *((_WORD *)&v90[113] + v23) = v15;
        v90[v23 + 63] = v19;
      }
    }
    ++v15;
  }
  v24 = (int)&v111;
  GetCombatUnitSize_49ED1(v89, &v105, &v111);
  if ( word_1998F6 == 1 && !word_1998E0 )
  {
    word_1998FC = v89;
    v25 = SetPageBack_124D7A();
    CombatAnimationTick_2F4EE();
    CopyBackToOff_124E36();
    if ( word_1998CE || word_19987E == 1 || word_1998CE )
      v109 = 2;
    else
      v109 = 1;
    for ( i = 0; ; i += v109 )
    {
      if ( i > (int16_t)v98 )
      {
        word_1998FC = -1;
        goto LABEL_103;
      }
      ResetWindow_128BE7();
      MarkTime_12C2A0();
      SetPageOff_124D41();
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      if ( !v115 && *(_BYTE *)(combatUnits_192864 + 313 * (int16_t)v89 + 36) != 5 )
      {
        if ( (uint16_t)v86 > 1u )
        {
          v27 = v103 - v111;
          v100 = v99 - v105;
          if ( (_WORD)v86 == 3 )
          {
            sub_ADD40(v89, (int16_t)v100, v27, 100 - 10 * i, i);
          }
          else if ( (_WORD)v86 == 4 )
          {
            sub_ADD40(v89, (int16_t)v100, v27, 100 - 8 * (i - 4), i);
          }
        }
        else
        {
          DrawCombatUnit_30062(v89, (int16_t)(v99 - v105), (int16_t)(v103 - v111), 0);   /* AE1B4: edx = var_48 - var_2C, ebx = var_34 - var_14 */
        }
      }
      v28 = *((int16_t *)v90 + 25 * (int16_t)v86 + i);
      v92 = v28 * v28;
      v29 = 0;
      v95 = v28 * v28 - 625;
      while ( (int16_t)v29 < v5 )
      {
        if ( (uint16_t)v86 <= 2u
          && (i < 5 && *((_WORD *)&v90[138] + (int16_t)v29) == 1
           || i > 0 && i < 7 && *((_WORD *)&v90[138] + (int16_t)v29) == 2
           || i > 4 && i < 13 && *((_WORD *)&v90[138] + (int16_t)v29) == 3
           || i > 8 && *((_WORD *)&v90[138] + (int16_t)v29) == 4)
          || (uint16_t)v86 >= 2u
          && (25 * *(uint8_t *)(combatUnits_192864 + 313 * *((int16_t *)&v90[113] + (int16_t)v29) + 37) + v92 >= v90[(int16_t)v29 + 63]
           && *((int16_t *)v90 + 25 * (int16_t)v86 + i) <= 84
           || v90[(int16_t)v29 + 63] <= 25
                                      * *(uint8_t *)(combatUnits_192864
                                                           + 313 * *((int16_t *)&v90[113] + (int16_t)v29)
                                                           + 37)
                                      + v92
           && (v96 = 50 * (int16_t)v86, *(int16_t *)((char *)v90 + 2 * i + v96) > 84)
           && v90[(int16_t)v29 + 63] <= v95) )
        {
          v30 = combatUnits_192864 + 313 * *((int16_t *)&v90[113] + (int16_t)v29);
          LOWORD(v30) = *(uint8_t *)(v30 + 33) - combatViewX_1998F0;
          v101[1] = 20 * v30;
          v102 = 20 * v30 + Random_1247A0(5u) - 3;
          /* AE3F1: y = 20 * (ship[0x22] - combatViewY_1998F2) + rng(5) - 3 */
          yAE460 = (int16_t)(20 * (int16_t)(*(uint8_t *)(combatUnits_192864 + 313 * *((int16_t *)&v90[113] + (int16_t)v29) + 34)
                                            - combatViewY_1998F2) + Random_1247A0(5u) - 3);
        }
        else
        {
          HIWORD(v31) = HIWORD(combatUnits_192864);
          LOWORD(v31) = *(uint8_t *)(combatUnits_192864 + 313 * *((int16_t *)&v90[113] + (int16_t)v29) + 33)
                      - combatViewX_1998F0;
          v102 = 20 * v31;
          /* AE44E: y = 20 * (ship[0x22] - combatViewY_1998F2) */
          yAE460 = (int16_t)(20 * (int16_t)(*(uint8_t *)(combatUnits_192864 + 313 * *((int16_t *)&v90[113] + (int16_t)v29) + 34)
                                            - combatViewY_1998F2));
        }
        v32 = *((_WORD *)&v90[113] + (int16_t)v29++);
        DrawCombatUnit_30062(v32, (int16_t)v102, yAE460, 0);   /* AE460: edx = var_38 (v102), ebx = y */
      }
      if ( (_WORD)v86 != 2 )
        sub_1320E9(v91);
      if ( (uint16_t)v86 < 2u )
        break;
      if ( (uint16_t)v86 <= 2u )
      {
        v33 = 6;
        goto LABEL_85;
      }
      if ( (uint16_t)v86 <= 3u )
      {
        v34 = aSphersfxLbx;
        v35 = lbxCachePool_193174;
        v33 = 0;
        goto LABEL_89;
      }
      if ( (_WORD)v86 == 4 )
      {
        v33 = 1;
        v34 = aSphersfxLbx;
        v35 = lbxCachePool_193174;
        goto LABEL_89;
      }
LABEL_90:
      v24 = (int)v94;
      FlicSetFrame_12B753((int)v94, i);
      FlicDrawCentered_C5CFF(v99, v103, (int16_t *)v24);
      if ( (_WORD)v86 != 2 )
        sub_1320E9((_BYTE *)dword_192950);
      if ( v115 )
      {
        v24 = 313 * (int16_t)v89;
        if ( *(_BYTE *)(combatUnits_192864 + v24 + 36) != 5 )
        {
          if ( (uint16_t)v86 > 2u )
          {
            v107 = v99 - v105;
            v36 = v103 - v111;
            if ( (_WORD)v86 == 3 )
            {
              v24 = v36;
              sub_ADD40(v89, (int16_t)v107, v36, 100 - 10 * i, i);
            }
            else if ( (_WORD)v86 == 4 )
            {
              v96 = v36;
              v24 = v36;
              sub_ADD40(v89, (int16_t)v107, v36, 100 - 10 * (i - 4), i);
            }
          }
          else
          {
            v24 = (int16_t)(v103 - v111);
            DrawCombatUnit_30062(v89, (int16_t)(v99 - v105), (int16_t)(v103 - v111), 0);   /* AE56A: edx = var_48 - var_2C, ebx = var_34 - var_14 */
          }
        }
      }
      DisableClipping_12B65C();
      LOWORD(v37) = ResetWindow_128BE7();
      TogglePagesWithAudio_1077D(v37, 0, 0, 0);
      ReleaseTime_12C2C6(1);
    }
    v33 = 52;
LABEL_85:
    v34 = aCmbtsfxLbx_0;
    v35 = lbxCachePool_193174;
LABEL_89:
    v94 = (int16_t *)LbxCacheLoad_127C27((int)v34, v33, v35);
    goto LABEL_90;
  }
LABEL_103:
  v38 = 0;
  do
  {
    v39 = combatMissiles_192B14;
    v40 = (int16_t *)(combatMissiles_192B14 + 26 * (int16_t)v38);
    if ( *v40 <= 0 )
      goto LABEL_133;
    v41 = 28 * *v40;
    if ( byte_17F80F[v41] == 2 || byte_17F80F[v41] == 4 && Random_1247A0(2u) == 1 )
      goto LABEL_133;
    v42 = 26 * (int16_t)v38;
    v43 = v42 + combatMissiles_192B14;
    LOWORD(v42) = 20 * combatViewX_1998F0;
    LOWORD(v24) = *(_WORD *)(v43 + 9);
    v44 = v24 - v42;
    LOWORD(v42) = 20 * combatViewY_1998F2;
    v110 = v44;
    LOWORD(v43) = *(_WORD *)(v43 + 11);
    v104 = v43 - v42;
    v24 = abs32((int16_t)v44 - (int16_t)v99);
    LOWORD(v43) = abs32((int16_t)(v43 - 20 * combatViewY_1998F2) - (int16_t)v103);
    v39 = (int16_t)v24 * (int16_t)v24;
    v45 = v39 + (int16_t)v43 * (int16_t)v43;
    if ( g_orion150 ? Hook150_1E9557(v89, v38, Hook150_ClassWeapon(v86)) <= 0 : v45 > v93 )   /* 1.50 0AE6BF: sub_1E276E */
      goto LABEL_133;
    switch ( (_WORD)v86 )
    {
      case 0:
        v46 = 0;
        for ( j = 0; j < a5; ++j )
        {
          v96 = word_17FCE9;
          v46 += word_17FCE7 + Random_1247A0(word_17FCE9 - word_17FCE7 + 1) - 1;
        }
LABEL_113:
        v48 = 313 * (int16_t)v89;
        v49 = combatUnits_192864;
LABEL_114:
        v50 = v46 * word_199224[*(uint8_t *)(v48 + v49 + 32)] / 100;
        LOWORD(v49) = 0;
        goto LABEL_126;
      case 1:
        v46 = 0;
        for ( k = 0; k < a5; ++k )
        {
          v96 = word_17FC09;
          v46 += word_17FC07 + Random_1247A0(word_17FC09 - word_17FC07 + 1) - 1;
        }
        v49 = 313 * (int16_t)v89;
        v48 = combatUnits_192864;
        goto LABEL_114;
      case 2:
        v46 = 0;
        for ( m = 0; m < a5; ++m )
        {
          v96 = word_17F985;
          v46 += word_17F983 + Random_1247A0(word_17F985 - word_17F983 + 1) - 1;
        }
        goto LABEL_113;
    }
    v50 = a5;
    v49 = 100 * v45 / v93;
LABEL_126:
    v53 = (100 - (int16_t)v49) * v50 / 100;
    v96 = 26 * (int16_t)v38;
    v54 = *(_WORD *)(v96 + combatMissiles_192B14 + 17);
    v55 = sub_3BB3D(v38);
    v114 = 25 * (int16_t)v53 / (int16_t)sub_3E095(*(_WORD *)(v96 + combatMissiles_192B14), v55, v38, SHIBYTE(v54));
    v56 = v96 + combatMissiles_192B14;
    LOWORD(v56) = *(_WORD *)(v96 + combatMissiles_192B14 + 15);
    v57 = 0;
    v108 = v56;
    while ( v57 < (int16_t)v108 )
    {
      v58 = (int16_t)v114;
      if ( (int)Random_1247A0(0x64u) <= v58 )
        --*(_WORD *)(26 * (int16_t)v38 + combatMissiles_192B14 + 15);
      ++v57;
    }
    v24 = 26 * (int16_t)v38;
    v39 = combatMissiles_192B14;
    if ( !*(_WORD *)(combatMissiles_192B14 + v24 + 15) )
      RemoveMissile_3BC80(v38);
LABEL_133:
    ++v38;
  }
  while ( (int16_t)v38 < 300 );
  for ( n = 0; n < v5; ++n )
  {
    switch ( (_WORD)v86 )
    {
      case 0:
        v60 = 0;
        for ( ii = 0; ii < a5; ++ii )
        {
          v96 = word_17FCE9;
          v60 += word_17FCE7 + Random_1247A0(word_17FCE9 - word_17FCE7 + 1) - 1;
        }
        v62 = 313 * (int16_t)v89;
        v63 = combatUnits_192864;
LABEL_140:
        v64 = *(uint8_t *)(v63 + v62 + 32);
        v65 = v60;
        v66 = word_199224[v64];
LABEL_141:
        v67 = v65 * v66 / 100;
        LOWORD(v66) = 0;
        goto LABEL_153;
      case 1:
        v60 = 0;
        for ( jj = 0; jj < a5; ++jj )
        {
          v97 = word_17FC09;
          v60 += word_17FC07 + Random_1247A0(word_17FC09 - word_17FC07 + 1) - 1;
        }
        v63 = 313 * (int16_t)v89;
        v62 = combatUnits_192864;
        goto LABEL_140;
      case 2:
        v69 = 0;
        for ( kk = 0; kk < a5; ++kk )
        {
          v96 = word_17F985;
          v69 += word_17F983 + Random_1247A0(word_17F985 - word_17F983 + 1) - 1;
        }
        v65 = word_199224[*(uint8_t *)(313 * (int16_t)v89 + combatUnits_192864 + 32)];
        v66 = v69;
        goto LABEL_141;
    }
    v67 = a5;
    v66 = 100 * v90[n + 63] / v93;
LABEL_153:
    v71 = (100 - (int16_t)v66) * v67 / 100;
    if ( v71 <= 1 )
      v71 = 1;
    v101[0] = 0;
    v106 = 0;
    v113 = 0;
    v112 = v71;
    while ( 1 )
    {
      v74 = *((int16_t *)&v90[113] + n);
      v75 = combatUnits_192864 + 313 * v74;
      v96 = *(uint8_t *)(v75 + 37);
      v97 = (int16_t)v113;
      if ( (int16_t)v113 >= ++v96 )
        break;
      v72 = (int16_t)v112;
      if ( (int)Random_1247A0((int16_t)v112) <= 1 )
        v73 = 1;
      else
        v73 = Random_1247A0(v72);
      ++v113;
      v101[0] = v73 + SLOWORD(v101[0]);
    }
    if ( (_WORD)v86 == 2 )
    {
      v39 = v112;
      if ( g_orion150 && *Hook150_Eseg(0x23F0DF) )   /* 1.50 0AEA8F: sub_1E2525 */
        v39 = (int16_t)v101[0];
      *(_WORD *)(v75 + 192) += (int16_t)v39;
      v106 = 0;
      v101[0] = v39;
    }
    else
    {
      v76 = sub_32A20(v74, v89);
      v77 = AngleToQuadrant_39DE0(v76);
      v39 = (int)v101;
      sub_39985(*((_WORD *)&v90[113] + n), (int16_t *)v101, (int16_t *)&v106, v77, 0, 0, 0, 0, 0);
    }
    if ( word_1998F6 == 1 && !word_1998E0 )
    {
      v78 = *((int16_t *)&v90[113] + n);
      v79 = 313 * v78 + combatUnits_192864;
      v39 = (int16_t)(20 * (*(uint8_t *)(v79 + 34) - combatViewY_1998F2));
      sub_A93AA((int16_t)(20 * (*(uint8_t *)(v79 + 33) - combatViewX_1998F0)), (int16_t)v39, v78, 1, v101[0], v106);
    }
  }
  if ( word_1998F6 == 1 && !word_1998E0 )
    sub_A94A1();
  for ( mm = 0; mm < v5; ++mm )
  {
    v81 = *((int16_t *)&v90[113] + mm);
    v39 = combatUnits_192864;
    if ( !*(_BYTE *)(combatUnits_192864 + 313 * v81 + 36) )
    {
      v82 = sub_3897A(v81);
      if ( v82 )
      {
        v83 = v82;
        v97 = *((int16_t *)&v90[113] + mm);
        v84 = combatUnits_192864 + 313 * v97;
        v39 = (int16_t)(20 * *(uint8_t *)(v84 + 33));
        sub_39E15(v97, v39, (int16_t)(20 * *(uint8_t *)(v84 + 34)), v83);
      }
    }
  }
  v85 = ReleaseBlock_1113CC(mainPool_192ED4, v39);
  if ( word_1998F6 == 1 && !word_1998E0 )
    RedrawCombatScreen_2C601((int)v85, v39);
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 39E15: using guessed type int sub_39E15(_DWORD, _DWORD, _DWORD, _DWORD);
// AB756: using guessed type int16_t word_AB756;
// 17F983: using guessed type int16_t word_17F983;
// 17F985: using guessed type int16_t word_17F985;
// 17FC07: using guessed type int16_t word_17FC07;
// 17FC09: using guessed type int16_t word_17FC09;
// 17FCE7: using guessed type int16_t word_17FCE7;
// 17FCE9: using guessed type int16_t word_17FCE9;
// 192864: using guessed type int combatUnits_192864;
// 1928C4: using guessed type int dword_1928C4;
// 192928: using guessed type int dword_192928;
// 192950: using guessed type int dword_192950;
// 192B14: using guessed type int combatMissiles_192B14;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 199224: using guessed type int16_t word_199224[15];
// 19987E: using guessed type int16_t word_19987E;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998E0: using guessed type int16_t word_1998E0;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F6: using guessed type int16_t word_1998F6;
// 1998FC: using guessed type int16_t word_1998FC;


//----- (000AEC0B) --------------------------------------------------------
int sub_AEC0B( int a1, int di)   /* 1.50 AEC50: di of the caller (its a1) */
{
  int v1; // eax

  switch ( (uint16_t)Random_1247A0(3u) - 1 + a1 )
  {
    case 0:
      v1 = 29;
      break;
    case 1:
    case 2:
    case 3:
    case 4:
      v1 = 24;
      break;
    case 5:
      PlaySoundEffect_147D7(30);
      v1 = 43;
      break;
    default:
      v1 = 24;
      break;
  }
  return Hook150_1E4D69(v1, di);   /* 1.50 AEC50 */
}


//----- (000AEC7B) --------------------------------------------------------
void sub_AEC7B( int a1, int a2, int a3, int a4, int a5)
{
  int64_t *v6; // edx
  int v7; // eax
  uint8_t v8; // al
  int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // edx
  int v13; // eax
  int v14; // edx
  int16_t v15; // ax
  int v16; // eax
  int v17; // edx
  uint8_t v18; // al
  int v19; // edx
  int v20 = 0; // eax
  int16_t v21; // ax
  int v22 = 0; // eax
  int v23; // eax
  int v24; // edx
  int v25; // edx
  int v26; // eax
  int v27; // eax
  char v28; // al
  int v29; // eax
  int v30; // eax
  int v31; // edx
  int v32; // ebx
  int v33; // eax
  int v34; // eax
  int v35; // eax
  int v36; // edx
  int v37; // ebx
  int v38; // eax
  int v39; // edx
  int v40; // ebx
  int v41; // eax
  int v42; // edx
  int v43; // ebx
  int v44; // eax
  int v45; // edx
  int v46; // ebx
  int v47; // eax
  int v48 = 0; // eax
  int v49; // eax
  int v50; // eax
  int v51; // eax
  int v52; // eax
  int v53; // edx
  int16_t v54; // bx
  int v55[8]; // [esp+0h] [ebp-64h] BYREF
  int v56; // [esp+20h] [ebp-44h]
  int v57; // [esp+24h] [ebp-40h]
  int v58; // [esp+28h] [ebp-3Ch]
  int64_t *v59; // [esp+2Ch] [ebp-38h]
  int v60; // [esp+30h] [ebp-34h]
  hr_int128_t v61; // [esp+34h] [ebp-30h]
  int v62; // [esp+44h] [ebp-20h]
  int v63; // [esp+48h] [ebp-1Ch]
  int v64; // [esp+4Ch] [ebp-18h]
  int v65 = 0; // [esp+50h] [ebp-14h]
  int64_t v66; // [esp+54h] [ebp-10h] BYREF
  int64_t v67; // [esp+5Ch] [ebp-8h] BYREF
  _DWORD savedregs[3]; // [esp+64h] [ebp+0h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v63 = a2;
  HIDWORD(v61) = a4;
  LODWORD(v66) = 0;
  LODWORD(v67) = 0;
  if ( !(uint16_t)GetCombatUnitScreenPos_339A7(a1, a2, a4) )
  {
    MarkTime_12C2A0();
    v58 = 20;
    CenterCombatView_49D09((int16_t)v63 / 20, (int16_t)a4 / 20);
    ReleaseTime_12C2C6(7);
  }
  v6 = &v66;
  v57 = a1;
  GetCombatUnitSize_49ED1(a1, &v66, &v67);
  v56 = 313 * a1;
  v7 = v56 + combatUnits_192864;
  if ( *(_BYTE *)(v56 + combatUnits_192864 + 312) > 9u )
  {
    LOWORD(v7) = *(uint8_t *)(v7 + 35);
    HIDWORD(v67) = v7;
    sub_34454(v57, &v66, &v67);
    LOWORD(v22) = 20 * combatViewX_1998F0;
    v23 = v63 - v22;
    v24 = v23 + v66;
    LOWORD(v23) = 20 * combatViewY_1998F2;
    DWORD2(v61) = v24;
    v25 = HIDWORD(v61) - v23 + v67;
    v26 = v56 + combatUnits_192864;
    *(_WORD *)(v26 + 67) = 0;
    LODWORD(v61) = v25;
    *(_BYTE *)(v26 + 36) = 5;
    v27 = SetPageBack_124D7A();
    DrawCombatScreen_2C6BA(v27);
    if ( word_19987E == 1 || word_1998CE )
      DWORD1(v61) = 2;
    else
      DWORD1(v61) = 1;
    LOWORD(v65) = 0;
    v28 = 96;
    do
    {
      v14 = (int16_t)v65;
      LOWORD(v65) = v65 + 1;
      *((_BYTE *)v55 + v14) = v28++;
    }
    while ( (int16_t)v65 < 32 );
    LOWORD(v65) = 0;
    while ( (int16_t)v65 < 16 )
    {
      MarkTime_12C2A0();
      v29 = SetPageOff_124D41();
      CombatAnimationTick_2F4EE();
      SetWindow_128AB6(0, 0, 639, 350);
      EnableClipping_12B634();
      v30 = combatUnits_192864 + 313 * a1;
      switch ( *(_BYTE *)(v30 + 312) )
      {
        case 0xA:
          if ( *(_BYTE *)(v30 + 37) == 2 )
            v31 = 72;
          else
            v31 = 71;
          v32 = lbxCachePool_193174;
          v33 = GetEString_CDF5C(224);
          a5 = LbxCacheLoad_127C27(v33, v31, v32);
          if ( !(_WORD)v65 )
          {
            v34 = 63;
            goto LABEL_54;
          }
          break;
        case 0xB:
          if ( *(_BYTE *)(v30 + 37) == 2 )
            v36 = 74;
          else
            v36 = 73;
          v37 = lbxCachePool_193174;
          v38 = GetEString_CDF5C(224);
          a5 = LbxCacheLoad_127C27(v38, v36, v37);
          if ( !(_WORD)v65 )
          {
            v34 = 66;
            goto LABEL_54;
          }
          break;
        case 0xC:
          if ( *(_BYTE *)(v30 + 37) == 2 )
            v45 = 70;
          else
            v45 = 69;
          v46 = lbxCachePool_193174;
          v47 = GetEString_CDF5C(224);
          a5 = LbxCacheLoad_127C27(v47, v45, v46);
          if ( !(_WORD)v65 )
          {
            v34 = 65;
            goto LABEL_54;
          }
          break;
        case 0xD:
          if ( *(_BYTE *)(v30 + 37) == 2 )
            v39 = 76;
          else
            v39 = 75;
          v40 = lbxCachePool_193174;
          v41 = GetEString_CDF5C(224);
          a5 = LbxCacheLoad_127C27(v41, v39, v40);
          if ( !(_WORD)v65 )
          {
            v34 = 64;
            goto LABEL_54;
          }
          break;
        case 0xE:
          if ( *(_BYTE *)(v30 + 37) == 2 )
            v42 = 78;
          else
            v42 = 77;
          v43 = lbxCachePool_193174;
          v44 = GetEString_CDF5C(224);
          a5 = LbxCacheLoad_127C27(v44, v42, v43);
          if ( !(_WORD)v65 )
          {
            v34 = 62;
LABEL_54:
            PlaySoundEffect_147D7(v34);
          }
          break;
        default:
          break;
      }
      v35 = (SWORD2(v67) - 1 - (__CFSHL__((SWORD2(v67) - 1) >> 31, 2) + 4 * ((SWORD2(v67) - 1) >> 31))) >> 2;
      if ( v35 <= 0 )
        v35 = 0;
      switch ( v35 )
      {
        case 0:
          FlicSetFrame_12B753(a5, 16 * SWORD2(v67) + (int16_t)v65);
          DrawPictureToBitmap_12F578(dword_19283C, a5);
          break;
        case 1:
          FlicSetFrame_12B753(a5, 16 * (8 - SWORD2(v67)) + (int16_t)v65);
          v52 = dword_192840;
          v53 = a5;
          v54 = 0;
          goto LABEL_86;
        case 2:
          FlicSetFrame_12B753(a5, 16 * SWORD2(v67) - 128 + (int16_t)v65);
          DrawPictureToBitmap_12F578(dword_19283C, a5);
          sub_12DFB2(dword_192840, (int16_t *)dword_19283C, 0);
          v54 = 3;
          goto LABEL_87;
        case 3:
          FlicSetFrame_12B753(a5, 16 * (16 - SWORD2(v67)) + (int16_t)v65);
          v52 = dword_192840;
          v53 = a5;
          v54 = 3;
LABEL_86:
          DrawPictureToBitmap_12F578(v52, v53);
LABEL_87:
          sub_12DFB2(dword_19283C, (int16_t *)dword_192840, v54);
          break;
        default:
          break;
      }
      if ( *(uint8_t *)(combatUnits_192864 + 313 * a1 + 32) == combatDefender_19988E )
        sub_137D86(dword_19283C, (int)v55, 32, 32);
      v14 = (int16_t)LODWORD(v61);
      FlicDraw_12A478(SWORD4(v61),(int)LODWORD(v61), dword_19283C);
      DisableClipping_12B65C();
      LOWORD(v48) = ResetWindow_128BE7();
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      ReleaseTime_12C2C6(1);
      LOWORD(v65) = WORD2(v61) + v65;
    }
    v49 = SetPageOff_124D41();
    v50 = CombatAnimationTick_2F4EE();
    TogglePagesWithAudio_1077D(v50, 0, 0, 0);
LABEL_84:
    sub_46CC8(curCombatUnit_1998F8, v14);
    RedrawCombatScreen_2C601(0, v14);
  }
  else
  {
    if ( g_orion150 ? (int16_t)a3 <= 1 && !word_1998E0 : a3 == 1 )   /* 1.50 0AED0A: sub_1E23E6 */
    {
      LOWORD(v6) = word_1998FC;
      v8 = *(_BYTE *)(v7 + 37);
      v59 = v6;
      if ( v8 )
      {
        if ( v8 <= 2u )
        {
          LODWORD(v66) = v66 - 23;
          LODWORD(v67) = v67 - 20;
        }
        else if ( v8 <= 5u )
        {
          LODWORD(v66) = v66 - 47;
          LODWORD(v67) = v67 - 44;
        }
      }
      else
      {
        LODWORD(v66) = v66 - 12;
        LODWORD(v67) = v67 - 9;
      }
      v9 = 313 * a1;
      LOBYTE(v9) = *(_BYTE *)(combatUnits_192864 + v9 + 37);
      if ( (_BYTE)v9 )
      {
        if ( (uint8_t)v9 <= 2u )
        {
          v10 = 4;
        }
        else
        {
          if ( (uint8_t)v9 > 5u )
          {
LABEL_20:
            LOWORD(v9) = *(_WORD *)(a5 + 6);
            v64 = v9;
            LOWORD(v9) = 20 * combatViewX_1998F0;
            v11 = v63 - v9;
            v12 = v11 + v66;
            LOWORD(v11) = 20 * combatViewY_1998F2;
            v62 = v12;
            v60 = HIDWORD(v61) - v11 + v67;
            word_1998FC = a1;
            *(_WORD *)(combatUnits_192864 + 313 * a1 + 67) = 0;
            v13 = SetPageBack_124D7A();
            DrawCombatScreen_2C6BA(v13);
            CopyBackToOff_124E36();
            if ( word_19987E == 1 || word_1998CE )
              HIDWORD(v66) = 2;
            else
              HIDWORD(v66) = 1;
            v14 = combatUnits_192864;
            v15 = *(uint8_t *)(combatUnits_192864 + 313 * a1 + 37);
            LOWORD(v65) = 0;
            sub_AEC0B(v15, a1);
            while ( 1 )
            {
              if ( (int16_t)v65 >= (int16_t)v64 )
              {
                word_1998FC = (int16_t)v59;
                goto LABEL_84;
              }
              MarkTime_12C2A0();
              if ( (int16_t)v65 >= (int16_t)v64 / 2 )
                *(_BYTE *)(combatUnits_192864 + 313 * a1 + 36) = 5;
              v16 = SetPageOff_124D41();
              CombatAnimationTick_2F4EE();
              SetWindow_128AB6(0, 0, 639, 350);
              EnableClipping_12B634();
              v17 = 313 * a1;
              if ( !*(_BYTE *)(v17 + combatUnits_192864 + 36) )
              {
                LOWORD(v17) = 20 * combatViewX_1998F0;
                DrawCombatUnit_30062(a1, (int16_t)(v63 - 20 * combatViewX_1998F0), (int16_t)(HIDWORD(v61) - 20 * combatViewY_1998F2), 0);   /* AEEA0: edx = var_1C - 20 * combatViewX_1998F0, ebx = var_24 - 20 * combatViewY_1998F2 */
              }
              v18 = *(_BYTE *)(combatUnits_192864 + 313 * a1 + 37);
              if ( !v18 )
                break;
              if ( v18 <= 2u )
              {
                v19 = 4;
                goto LABEL_36;
              }
              if ( v18 <= 5u )
              {
                v19 = 5;
                goto LABEL_36;
              }
LABEL_37:
              FlicSetFrame_12B753(a5, (int16_t)v65);
              v14 = (int16_t)v60;
              FlicDraw_12A478(v62, v60, a5);
              DisableClipping_12B65C();
              LOWORD(v20) = ResetWindow_128BE7();
              TogglePagesWithAudio_1077D(0, 0, 0, 0);
              ReleaseTime_12C2C6(1);
              LOWORD(v65) = WORD2(v66) + v65;
            }
            v19 = 3;
LABEL_36:
            a5 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, v19, lbxCachePool_193174);
            goto LABEL_37;
          }
          v10 = 5;
        }
      }
      else
      {
        v10 = 3;
      }
      v9 = LbxCacheLoad_127C27((int)aCmbtsfxLbx_0, v10, lbxCachePool_193174);
      a5 = v9;
      goto LABEL_20;
    }
    if ( g_orion150 && word_1998E0 )   /* 1.50 0AED0A: sub_1E23E6 */
    {
      if ( (int16_t)a3 <= 1 )
        goto LABEL_AEF81;
      *(_BYTE *)(v56 + combatUnits_192864 + 36) = 5;
    }
    v21 = sub_38656(v57);
    sub_ADE18(v57, (int16_t)v63, SWORD6(v61), a3, v21);
LABEL_AEF81:
    *(_BYTE *)(v56 + combatUnits_192864 + 36) = 5;
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 19283C: using guessed type int dword_19283C;
// 192840: using guessed type int dword_192840;
// 192864: using guessed type int combatUnits_192864;
// 193174: using guessed type int lbxCachePool_193174;
// 19987E: using guessed type int16_t word_19987E;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998F0: using guessed type int16_t combatViewX_1998F0;
// 1998F2: using guessed type int16_t combatViewY_1998F2;
// 1998F8: using guessed type int16_t curCombatUnit_1998F8;
// 1998FC: using guessed type int16_t word_1998FC;


//----- (000AF37E) --------------------------------------------------------
void sub_AF37E( int a1, int a2, int a3, int a4)
{
  int16_t v5; // cx
  _WORD *v6; // eax
  int v7; // edx
  int v8; // eax
  int v9; // eax
  int16_t i; // di
  int v11; // eax
  int v12; // eax
  int16_t v13; // ax
  int16_t v15; // [esp+4h] [ebp-18h]
  int16_t v16; // [esp+8h] [ebp-14h]
  int16_t v18; // [esp+14h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v15 = 8;
  v18 = *(_WORD *)(combatMissiles_192B14 + 26 * a1 + 6);
  v5 = 0;
  if ( word_19987E == 1 || word_1998CE )
    v16 = 9;
  else
    v16 = 3;
  v6 = (_WORD *)(26 * a1 + combatMissiles_192B14);
  if ( *v6 == 19 || *v6 == 40 )
  {
    v15 = 10000;
    *(_WORD *)(26 * a1 + combatMissiles_192B14 + 19) = 10000;
  }
  if ( !word_1998E0 )
  {
    switch ( *(_WORD *)(combatMissiles_192B14 + 26 * a1) )
    {
      case 0xE:
        v7 = 500;
        goto LABEL_11;
      case 0xF:
        v9 = 32;
        goto LABEL_19;
      case 0x10:
        v7 = -1500;
        goto LABEL_11;
      case 0x11:
        v7 = -2500;
LABEL_11:
        v8 = PlaySoundEffect_147D7(32);
        sub_112CD9(v8, v7);
        break;
      case 0x12:
        v9 = 61;
        goto LABEL_19;
      case 0x13:
        v9 = 60;
        goto LABEL_19;
      case 0x14:
        v9 = 59;
        goto LABEL_19;
      default:
        v9 = 32;
LABEL_19:
        PlaySoundEffect_147D7(v9);
        break;
    }
  }
  for ( i = 0; i < v15 && !v5; i += v16 )
  {
    v5 = (uint8_t)sub_3CEB7(a1, a2, a3, 4 * v16);
    if ( !word_1998E0 )
    {
      v11 = SetPageOff_124D41();
      v12 = CombatAnimationTick_2F4EE();
      TogglePagesWithAudio_1077D(v12, 0, 0, 0);
    }
    if ( a4 == 1 )
    {
      if ( *(int16_t *)(combatMissiles_192B14 + 26 * v18 + 15) > 0 )
        goto LABEL_29;
      v13 = a1;
    }
    else
    {
      if ( !*(_BYTE *)(combatUnits_192864 + 313 * *(int16_t *)(combatMissiles_192B14 + 26 * a1 + 6) + 36) )
        goto LABEL_29;
      v13 = a1;
    }
    RetargetMissile_3DDD8(v13);
    v5 = 0;
LABEL_29:
    if ( v5 )
      sub_3D2DF(a1, a2, a3);
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 2F4EE: using guessed type int CombatAnimationTick_2F4EE(_DWORD);
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 19987E: using guessed type int16_t word_19987E;
// 1998CE: using guessed type int16_t word_1998CE;
// 1998E0: using guessed type int16_t word_1998E0;


//----- (000AF542) --------------------------------------------------------
int sub_AF542()
{
  int v0; // ebx
  _DWORD *v1; // eax
  int result; // eax
  int v3; // edx

  v0 = 0;
  do
  {
    if ( (_WORD)v0 )
      v1 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)dword_192F08, 11264);
    else
      v1 = (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)dword_192F08, 11264);
    dword_19D88C[(int16_t)v0] = (int)v1;
    result = j___clock((int16_t)v0, v1, v0);
    v3 = (int16_t)v0++;
    word_19D79C[v3] = -1;
    word_19D7EC[v3] = -1;
    word_19D83C[v3] = -1;
    dword_19D92C[v3] = result;
  }
  while ( (int16_t)v0 < 40 );
  return result;
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 192F08: using guessed type int dword_192F08;
// 19D79C: using guessed type int16_t word_19D79C[40];
// 19D7EC: using guessed type int16_t word_19D7EC[40];
// 19D83C: using guessed type int16_t word_19D83C[40];
// 19D88C: using guessed type int dword_19D88C[40];
// 19D92C: using guessed type int dword_19D92C[40];


//----- (000AF5AE) --------------------------------------------------------
int sub_AF5AE()
{
  int v0; // ebx
  int64_t v1; // rax

  v0 = 0;
  do
  {
    dword_19D88C[(int16_t)v0] = 0;
    word_19D79C[(int16_t)v0] = -1;
    word_19D7EC[(int16_t)v0] = -1;
    word_19D83C[(int16_t)v0] = -1;
    v1 = j___clock();
    ++v0;
    dword_19D92C[HIDWORD(v1)] = v1;
  }
  while ( (int16_t)v0 < 40 );
  return v1;
}
// 129FE4: using guessed type int64_t j___clock(void);
// 19D79C: using guessed type int16_t word_19D79C[40];
// 19D7EC: using guessed type int16_t word_19D7EC[40];
// 19D83C: using guessed type int16_t word_19D83C[40];
// 19D88C: using guessed type int dword_19D88C[40];
// 19D92C: using guessed type int dword_19D92C[40];


//----- (000AF5F6) --------------------------------------------------------
int sub_AF5F6( int a1, int a2, int a3)
{
  int16_t i; // dx

  for ( i = 0; i < 40; ++i )
  {
    if ( a3 == word_19D79C[i] && a1 == word_19D7EC[i] && word_19D83C[i] == a2 )
    {
      dword_19D92C[i] = j___clock();
      return dword_19D9CC[i];
    }
  }
  return 0;
}
// 129FE4: using guessed type int j___clock(void);
// 19D79C: using guessed type int16_t word_19D79C[40];
// 19D7EC: using guessed type int16_t word_19D7EC[40];
// 19D83C: using guessed type int16_t word_19D83C[40];
// 19D92C: using guessed type int dword_19D92C[40];
// 19D9CC: using guessed type int dword_19D9CC[40];


//----- (000AF64E) --------------------------------------------------------
char sub_AF64E()
{
  int16_t v0; // dx
  int16_t i; // ax

  v0 = 0;
  for ( i = 0; i < 40; ++i )
  {
    if ( dword_19D92C[i] < (unsigned int)dword_19D92C[v0] )
      v0 = i;
  }
  return v0;
}
// 19D92C: using guessed type int dword_19D92C[40];


//----- (000AF67A) --------------------------------------------------------
int sub_AF67A(int a1, int a2)
{
  int16_t v2; // bx
  int v3; // edx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  v3 = j___clock(a1, a2, a1);
  result = v2;
  dword_19D92C[v2] = v3;
  return result;
}
// 129FE4: using guessed type int j___clock(_DWORD, _DWORD, _DWORD);
// 19D92C: using guessed type int dword_19D92C[40];


//----- (000AF692) --------------------------------------------------------
int sub_AF692( int a1, int a2, int a3)
{
  int v4; // edx
  int result; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v4 = 0;
  do
  {
    result = 2 * (int16_t)v4;
    if ( a3 == *(int16_t *)((char *)word_19D79C + result)
      && word_19D7EC[(int16_t)v4] == a1
      && a2 == word_19D83C[(int16_t)v4] )
    {
      result = j___clock(result, v4, (int16_t)v4);
      dword_19D92C[(int16_t)v4] = result;
    }
    ++v4;
  }
  while ( (int16_t)v4 < 40 );
  return result;
}
// 129FE4: using guessed type int j___clock(_DWORD, _DWORD, _DWORD);
// 19D79C: using guessed type int16_t word_19D79C[40];
// 19D7EC: using guessed type int16_t word_19D7EC[40];
// 19D83C: using guessed type int16_t word_19D83C[40];
// 19D92C: using guessed type int dword_19D92C[40];


