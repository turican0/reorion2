#include "orion_common.h"

/* Adresni rozsah: 0x88B5B - 0x93B7F  (200 funkci) */

//----- (00088B5B) --------------------------------------------------------
char sub_88B5B( int a1, char *a2, int16_t **a3)
{
  _BOOL1 v4; // al
  int v5; // edi
  int v6; // edx
  int v7; // eax
  int16_t v8; // cx
  int v9; // eax
  int16_t *v10; // eax
  int v11; // ecx
  int v12; // edx
  _WORD v14[8]; // [esp+0h] [ebp-58h] BYREF
  _BYTE v15[8]; // [esp+10h] [ebp-48h] BYREF
  char v16[8]; // [esp+18h] [ebp-40h] BYREF
  int v17; // [esp+20h] [ebp-38h]
  int v18; // [esp+24h] [ebp-34h]
  char *v19; // [esp+28h] [ebp-30h]
  int v20; // [esp+2Ch] [ebp-2Ch] BYREF
  int16_t v21; // [esp+30h] [ebp-28h] BYREF
  int16_t v22; // [esp+34h] [ebp-24h] BYREF
  int v23; // [esp+38h] [ebp-20h]
  int v24; // [esp+3Ch] [ebp-1Ch]
  int16_t v25; // [esp+40h] [ebp-18h] BYREF
  int v26; // [esp+44h] [ebp-14h]
  int16_t v27; // [esp+48h] [ebp-10h] BYREF
  int v28; // [esp+4Ch] [ebp-Ch]
  int v29; // [esp+50h] [ebp-8h]
  char v30; // [esp+54h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v19 = a2;
  v30 = 0;
  v23 = 200;
  v29 = 20;
  v4 = IsPlayerOmniscient_79E06(currentPlayer_19999C);
  v5 = 0;
  v24 = 0;
  v17 = a1;
  v6 = (int)v14;
  sub_799F7(a1, (int)v14, &v25, !v4);
  if ( v25 > 1 )
  {
    v30 = 1;
    v26 = 0;
    v7 = 0;
    do
    {
      LOWORD(v6) = v14[(int16_t)v7++];
      v26 += v6;
    }
    while ( (int16_t)v7 < 8 );
    GetFontCurrentColors_8F625((int)v15);
    SetFontCharSpacing_120E8C(1);
    v8 = v29;
    MarkBlock_1112EC(mainPool_192ED4, v6);
    v17 = (int16_t)v23;
    v9 = GetPictureBufferSize_12DAA4(v23, v8);
    v10 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v9);
    *a3 = v10;
    CreateBlankPicture_12D8F5(v17, v8, (int)v10);
    v11 = (int)*a3;
    v12 = 0;
    v28 = 0;
    PrintToBitmap_122A6E(0, 0, (int)v19, v11);
    do
    {
      v18 = (int16_t)v28;
      if ( (int16_t)v14[(int16_t)v28] > 0 )
      {
        sub_8F4CA(v14[(int16_t)v28], v26, (int16_t *)&v20, &v22, &v27, &v21, v19);
        sub_79138(v18, HIWORD(fontIndex_1B61E4), v16, 0);
        v12 = (int16_t)v24;
        sub_8FE88((int16_t)v5, v24, (int16_t)(v5 + v20), v21, (int)v15, (int)v16, 8, *a3);
        v5 += v20;
      }
      ++v28;
    }
    while ( (int16_t)v28 < 8 );
    ReleaseBlock_1113CC(mainPool_192ED4, v12);
  }
  return v30;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (00088CB7) --------------------------------------------------------
void sub_88CB7()
{
  int16_t v0; // di
  char v1[32]; // [esp+0h] [ebp-2Ch] BYREF
  int16_t *v2; // [esp+20h] [ebp-Ch] BYREF
  int16_t v3; // [esp+24h] [ebp-8h] BYREF
  char v4[4]; // [esp+28h] [ebp-4h] BYREF

  v2 = 0;
  SaveWindowAndClipping_8FD71(&v3);
  v0 = 0;
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  while ( v0 < numStars_19999A )
  {
    if ( *(_BYTE *)(113 * v0 + stars_19306C + 22) != 6 )
    {
      sub_85C8A(v0, 0, v4, v1, &v2);
      if ( v1[0] )
        sub_87768(v0, v4[0], (int)v1, (int)v2);
    }
    ++v0;
  }
  RestoreWindowAndClipping_8FD56(v3);   /* wave 184: 88D34 jmp 83CF6 */
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00088D39) --------------------------------------------------------
int16_t sub_88D39( int a1, int a2, int a3, int16_t *a4)
{
  int v4 = 0; // eax
  int16_t result; // ax
  int16_t v6; // ax
  int v7 = 0; // eax
  int v8; // eax
  int16_t v9; // dx
  int v10; // ebx
  bool v11; // edx
  int v12; // eax

  if ( a1 )
  {
    FadeOut_C5BB9();
    SetPageOff_124D41();
    LOBYTE(v4) = Fill_128C32(0, 0, 649, 479, 0);
    TogglePagesWithAudio_1077D(0, 0, 649, a4);
    sub_124B65();
    SetPageOff_124D41();
    DrawMainScreenFrame_84A95(1);
    FadeIn_C5C44();
    sub_124C08();
    result = sub_918D5(2);
    if ( !result )
      return result;
    if ( !sub_780D3() )
      return ResetMapFields_91A40();
    v6 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999B8]);
    return sub_71B0E(v6, v6 != currentPlayer_19999C);
  }
  else
  {
    SetPageOff_124D41();
    LOWORD(v7) = DrawMainScreen_84E9D();
    TogglePagesWithAudio_1077D(0, a2, a3, a4);
    result = sub_918D5(2);
    if ( result )
    {
      if ( !sub_780D3() )
        return ResetMapFields_91A40();
      v8 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999B8]);
      v9 = v8;
      v10 = v8;
      SetPageOff_124D41();
      v11 = v9 != currentPlayer_19999C;
      sub_71B0E(v10, v11);
      DrawMainScreenView_84555(a4);
      return TogglePagesWithAudio_1077D(0, v11, v10, a4);
    }
  }
  return result;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (00088E5A) --------------------------------------------------------
int sub_88E5A()
{
  int16_t v0; // ax
  int result; // eax

  word_192FE4[0] = word_19C0A0[4 * currentPlayer_19999C];
  if ( word_192FE4[0] <= 21 )
    word_192FE4[0] = 22;
  word_192FE6[0] = word_19C0A2[4 * currentPlayer_19999C];
  if ( word_192FE6[0] <= 21 )
    word_192FE6[0] = 22;
  v0 = word_19C0E0[4 * currentPlayer_19999C];
  word_192FDE[0] = word_19C0A4[4 * currentPlayer_19999C];
  word_19301C = v0;
  if ( v0 <= 21 )
    word_19301C = 22;
  word_19301E = word_19C0E2[4 * currentPlayer_19999C];
  if ( word_19301E <= 113 )
    word_19301E = 22;
  word_193016 = word_19C0E4[4 * currentPlayer_19999C];
  if ( sub_918D5(2) )
    sub_78770(currentPlayer_19999C);
  mapScale_199992 = (uint8_t)byte_19C120[currentPlayer_19999C];
  if ( !mapScale_199992 )
    mapScale_199992 = mapScaleMax_1999A0;
  result = GetMapZoomIndex_79917();
  mapZoom_19999E = result;
  return result;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 193016: using guessed type int16_t word_193016;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 199992: using guessed type int16_t mapScale_199992;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19999E: using guessed type int16_t mapZoom_19999E;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 19C0A0: using guessed type int16_t word_19C0A0[];
// 19C0A2: using guessed type int16_t word_19C0A2[];
// 19C0A4: using guessed type int16_t word_19C0A4[30];
// 19C0E0: using guessed type int16_t word_19C0E0[];
// 19C0E2: using guessed type int16_t word_19C0E2[];
// 19C0E4: using guessed type int16_t word_19C0E4[];


//----- (00088F5D) --------------------------------------------------------
int sub_88F5D()
{
  int v0; // edx
  int result; // eax

  v0 = currentPlayer_19999C;
  word_19C0A0[4 * currentPlayer_19999C] = word_192FE4[0];
  word_19C0A2[4 * v0] = word_192FE6[0];
  word_19C0A4[4 * v0] = word_192FDE[0];
  word_19C0E0[4 * v0] = word_19301C;
  word_19C0E2[4 * v0] = word_19301E;
  word_19C0E4[4 * v0] = word_193016;
  sub_7872E(v0);
  result = currentPlayer_19999C;
  byte_19C120[currentPlayer_19999C] = mapScale_199992;
  return result;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 193016: using guessed type int16_t word_193016;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 199992: using guessed type int16_t mapScale_199992;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C0A0: using guessed type int16_t word_19C0A0[];
// 19C0A2: using guessed type int16_t word_19C0A2[];
// 19C0A4: using guessed type int16_t word_19C0A4[30];
// 19C0E0: using guessed type int16_t word_19C0E0[];
// 19C0E2: using guessed type int16_t word_19C0E2[];
// 19C0E4: using guessed type int16_t word_19C0E4[];


//----- (00088FDD) --------------------------------------------------------
int sub_88FDD( int a1, int a2, int16_t *a3, _WORD *a4)
{
  int v4; // esi
  int v5; // edi
  int v6; // eax
  int16_t v7; // dx
  int16_t v8; // ax
  int16_t i; // dx
  int16_t v13; // [esp+8h] [ebp-10h]
  int16_t v14; // [esp+Ch] [ebp-Ch]
  int16_t v15; // [esp+10h] [ebp-8h]
  _BOOL1 v16; // [esp+14h] [ebp-4h]

  v14 = 0;
  v4 = -1;
  v15 = 0;
  v5 = word_1999FC + word_1999FE;
  *a4 = -1;
  v6 = word_199BB8;
  *a3 = -1;
  if ( v6 > v5 )
    LOWORD(v6) = v5;
  v7 = word_1999FC;
  v13 = v6;
  while ( v7 < v13 && !v14 )
  {
    v16 = IsFleetOwnedByCurrentPlayer_72651(v7);
    if ( v16 && a2 == *(int16_t *)((char *)&word_197FC1 + 9 * v7) )
    {
      v14 = 1;
      *a4 = v15;
      v4 = 0;
      *a3 = v7;
    }
    else if ( v16 && a2 == -*(int16_t *)((char *)&word_197FC1 + 9 * v7) )
    {
      v4 = 1;
      v14 = 1;
      *a4 = v15;
    }
    ++v15;
    ++v7;
  }
  if ( (int16_t)v4 == -1 )
  {
    v8 = word_199BB8;
    if ( word_199BB8 > word_1999FE + word_1999FC )
      v8 = word_1999FE + word_1999FC;
    for ( i = word_1999FC; i < v8; ++i )
    {
      if ( a1 == *(int16_t *)((char *)&word_197FC1 + 9 * i) )
      {
        v4 = 4;
        *a3 = i;
        return v4;
      }
    }
  }
  return v4;
}
// 197FC1: using guessed type int16_t word_197FC1;
// 1999FC: using guessed type int16_t word_1999FC;
// 1999FE: using guessed type int16_t word_1999FE;
// 199BB8: using guessed type int16_t word_199BB8;


//----- (000890EF) --------------------------------------------------------
int sub_890EF( int a1, int a2, int16_t *a3, int16_t *a4)
{
  int result; // eax
  int16_t v6; // dx
  int16_t i; // cx

  result = -1;
  *a3 = -1;
  v6 = 0;
  *a4 = -1;
  while ( v6 < numStars_19999A )
  {
    if ( a2 == word_190178[v6] )
    {
      result = 0;
      *a4 = v6;
      break;
    }
    ++v6;
  }
  if ( *a4 == -1 )
  {
    for ( i = 0; i < numStars_19999A; ++i )
    {
      if ( a1 == word_190178[i] && *(_BYTE *)(stars_19306C + 113 * i + 22) != 6 )
      {
        result = 4;
        *a3 = i;
        break;
      }
    }
  }
  if ( (int16_t)result == -1 && a2 == word_19997A )
    return 2;
  return result;
}
// 190178: using guessed type int16_t word_190178[72];
// 19306C: using guessed type int stars_19306C;
// 19997A: using guessed type int16_t word_19997A;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00089183) --------------------------------------------------------
/* wave 166: real frame. The prologue is
       push esi / push edi / enter 5ECh,0 / push eax,edx,ebx,ecx / sub ebp,66Ah
   so the saved register arguments and every local sit at POSITIVE offsets
   from the shifted EBP; Hex-Rays turned them into 27 arguments, 23 of which
   do not exist. The real arguments are eax, edx, ebx, ecx plus the EDI value
   that flows in untouched from MainScreen_86188 and is consumed by DrawMainScreenView_84555 (its
   only argument, a _DWORD * in edi).

     a1 = word_199976            (eax, saved as arg_6A)
     a2 = caller var_C           (edx, saved as arg_66) - the clicked element id
     a3 = caller var_30          (ebx, saved as arg_62) - the hit coordinate
     a4 = &caller var_38         (ecx, saved as arg_5E)
     a5 = caller EDI, for DrawMainScreenView_84555 */
void sub_89183(int a1, int a2, int a3, int16_t *a4, char *a5)
{
  /* wave 166: locals that Hex-Rays could not attach to the frame and
     emitted as the shared DECOMP_STACK_STUB array. Every `STACK[X]` here
     is `arg_(X - 0x5FC)`, i.e. a local of THIS function. */
  int16_t panelIndex_64E;   /* arg_64E - the 0..4 loop counter */
  int hitPlanet_64A;        /* arg_64A */
  int hitStar_652;          /* arg_652 */
  int hitObject_656;        /* arg_656 */
  char textBuf_456[200];    /* arg_456 */
  char textBuf_51E[200];    /* arg_51E */
  char textBuf_5E6[100];    /* arg_5E6 */
  int16_t shipIds_6E[500];  /* arg_6E - 1000 B, matches BuildPlayerShipList_7802A(..., 500) */
  int v27; // edx
  int v28; // eax
  int v29; // ebx
  int16_t v30; // dx
  int16_t v31; // dx
  int16_t v32; // ax
  int v33; // eax
  int16_t v34; // dx
  int v35; // eax
  unsigned int v36; // eax
  int16_t v37; // ax
  _WORD *v38; // eax
  char *v39; // edi
  char *v40; // edx
  char *v41; // esi
  int16_t v42; // bx
  int16_t v43; // ax
  int16_t v44; // dx
  int16_t v45; // cx
  uint16_t v46; // ax
  char *v47; // eax
  int16_t v48; // ax
  int16_t v49; // bx
  int16_t v50; // ax
  int v51; // [esp-14h] [ebp-600h]

  panelIndex_64E = 0;
  do
  {
    v27 = panelIndex_64E;
    if ( !sub_918D5(panelIndex_64E) )
      goto LABEL_67;
    /* wave 166: was `WORD1(a26) == ... && !HIWORD(a26)`; the port's HIWORD
       macro is word index 1, IDA's is word index 3 of the 8-byte operand.
       asm: `cmp bx, word_18AFEC[eax]` / `cmp [ebp+arg_6A], 0` */
    if ( (uint16_t)a2 == word_192FEC[14 * v27] && !a1 )
    {
      if ( !panelIndex_64E )
      {
        SetPageOff_124D41();
        DrawMainScreenView_84555((_DWORD *)a5);   /* wave 166: EDI, not a phantom argument */
        /* wave 166: the original reaches `call TogglePagesWithAudio_1077D` with no register
           setup at all, so it passes whatever DrawMainScreenView_84555 left behind - not
           reconstructible statically. The port used an undefined local and
           a phantom pointer; zeros are the safe equivalent (the same call
           shape already appears as TogglePagesWithAudio_1077D(0, 0, 0, 0) elsewhere). */
        TogglePagesWithAudio_1077D(0, 0, 0, 0);
        sub_91ABC();
        goto LABEL_67;
      }
      if ( panelIndex_64E == 2 )
      {
        sub_77BF1();
        sub_702C5();
        byte_199F28 = 1;
LABEL_9:
        ResetMapFields_91A40();
        goto LABEL_67;
      }
      word_192FDE[14 * v27] = word_1992C0[v27];
      goto LABEL_67;
    }
    if ( !a1 && word_1992E8[0] != (uint16_t)panelIndex_64E )
    {
      v29 = panelIndex_64E;
      if ( (uint16_t)sub_90605(panelIndex_64E, (int16_t)a2) )
        sub_9128C(word_192FDC[14 * v29]);
    }
    if ( word_192FDC[14 * panelIndex_64E] == 1 )
    {
      /* wave 166: asm 0x89279-0x8928D - eax=arg_62 (a3), edx=arg_66 (a2),
         ebx=&arg_656, ecx=&arg_64A. The port read arg_5E instead of arg_62,
         which is why a click selected the wrong ship. */
      v30 = sub_890EF((int16_t)a3, (int16_t)a2, (int16_t *)&hitObject_656, (int16_t *)&hitPlanet_64A);
      selectedStar_199960 = hitObject_656;
      if ( (uint16_t)GetMapZoomIndex_79917() != mapZoomMax_19997C )
      {
        if ( v30 == 2 )
        {
          a1 = 4000 / word_199970;
          v31 = (int16_t)a1 * (mapScaleMax_1999A0 * word_19996A / 10) / 10;
          v32 = (int16_t)(5060 / word_19995A) * (mapScaleMax_1999A0 * word_199968 / 10) / 10;
LABEL_21:
          sub_8238B(v32, v31);
          goto LABEL_22;
        }
        if ( !v30 )
        {
          v33 = stars_19306C + 113 * (int16_t)hitPlanet_64A;
          v31 = *(_WORD *)(v33 + 17);
          v32 = *(_WORD *)(v33 + 15);
          goto LABEL_21;
        }
      }
    }
LABEL_22:
    if ( sub_918D5(2) && word_192FDC[14 * panelIndex_64E] == 2 )
    {
      if ( (uint16_t)a2 == word_19994E )
      {
        ScrollBarDown_A01C6(&word_199ED0);
      }
      else if ( (uint16_t)a2 == word_199950 )
      {
        ScrollBarUp_A015D(&word_199ED0);
      }
      if ( (uint16_t)a2 == word_199982 )
      {
        if ( byte_199F08 == 1 || (uint16_t)sub_712E1() == word_199BB8 )
        {
          sub_7229E(0, 0);
          sub_77BF1();
          word_19995C = -1;
        }
        else
        {
          sub_7229E(1, 0);
        }
      }
      else
      {
        /* wave 166: asm 0x893E6-0x893F8 - eax=arg_62 (a3), ebx=&arg_652 */
        v34 = sub_88FDD((int16_t)a3, (int16_t)a2, (int16_t *)&hitStar_652, &word_19C186);
        v35 = (int16_t)hitStar_652;
        word_1999CA = -1;
        if ( v35 > -1 )
        {
          v36 = hitStar_652;
          word_19995C = -1;
          word_1999CA = v36;
        }
        if ( v34 == 1 )
        {
          DeactivateHelpList_1196F7();
          v37 = GetFleetFirstShip_78013(word_1999FC + word_19C186);
          ShipInfoScreen_31F25(v37);
          sub_6F280();
          byte_199F28 = 1;
        }
        if ( byte_199BCA && (uint16_t)a2 == word_1999CE )
        {
          word_19995C = -1;
          v38 = (_WORD *)a4;   /* wave 166: arg_5E = the saved ECX pointer */
          currentScreen_199A08 = 30;
LABEL_40:
          returnScreen_199A10 = 0;
          *v38 = 1;
          goto LABEL_67;
        }
        if ( byte_199BCB && (uint16_t)a2 == word_1999D6 )
        {
          if ( sub_7020A(2) )
          {
            v38 = (_WORD *)a4;   /* wave 166 */
            currentScreen_199A08 = 34;
            goto LABEL_40;
          }
          v39 = textBuf_456;
          v40 = textBuf_456;
          v41 = GetHString_7A990(g_orion150 ? 0xE3u : 0x20u);   /* 1.50 894C8: 0E3h */
          v42 = 0;
          goto LABEL_66;
        }
        if ( byte_199BCC && (uint16_t)a2 == word_1999CC )
        {
          v38 = (_WORD *)a4;   /* wave 166 */
          currentScreen_199A08 = 31;
          goto LABEL_40;
        }
        if ( byte_199BC9 && (uint16_t)a2 == word_1999DA )
        {
          v43 = sub_78B93(fleetHeads_192248[word_1999B8]);
          if ( v43 > -1 && v43 < numStars_19999A )
            *(_BYTE *)(stars_19306C + 113 * v43 + 54) &= ~(1 << currentPlayer_19999C);
        }
        else if ( byte_199BC8 && (uint16_t)a2 == word_1999D4 && (int16_t)a2 > 0 )
        {
          if ( !sub_72617() )
          {
            v39 = textBuf_51E;
            v42 = 3;
            v41 = GetHString_7A990(0xE6u);
            v40 = textBuf_51E;
LABEL_66:
            /* wave 166: the asm here is an inline strcpy bracketed by
               `push edi` / `pop edi` (0x89675-0x8967E); Hex-Rays modelled
               the save/restore as an assignment to a phantom argument. */
            strcpy(v39, v41);
            ShowMessageByType_7A25F(&byte_199F28, (int)v40, v42);
            goto LABEL_67;
          }
          v44 = BuildPlayerShipList_7802A((int)shipIds_6E, 500, 0xFF);   /* wave 166: arg_6E */
          v45 = GetFleetFirstShip_78013(0);
          if ( v44 == 1 )
          {
            v51 = 1;
            v46 = 228;
          }
          else
          {
            v51 = v44;
            v46 = 229;
          }
          v47 = GetHString_7A990(v46);
          sprintf(textBuf_5E6, v47, v51);
          if ( (uint8_t)ShowMessageByType_7A25F(&byte_199F28, (int)textBuf_5E6, 1) )
          {
            v48 = sub_A1AFA();
            word_199A06 = -1;
            v49 = v48;
            UpdateStarDisplayOwners2_8A503();
            BuildFleetMarkers_A0305();
            UpdateFleetMarkerPositions_A07C8();
            sub_7229E(0, 0);
            sub_77BF1();
            if ( v49 == word_199BB8 )
            {
              v50 = sub_78B0E(v45);   /* wave 184: 89647 mov word_1999B8, ax */
              word_1999B8 = v50;
              if ( v50 == -1 )
                goto LABEL_9;
            }
          }
        }
      }
    }
LABEL_67:
    ++panelIndex_64E;
  }
  while ( panelIndex_64E < 5 );
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192FDC: using guessed type int16_t word_192FDC[];
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FEC: using guessed type int16_t word_192FEC[];
// 19306C: using guessed type int stars_19306C;
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992E8: using guessed type int16_t word_1992E8[5];
// 19994E: using guessed type int16_t word_19994E;
// 199950: using guessed type int16_t word_199950;
// 19995A: using guessed type int16_t word_19995A;
// 19995C: using guessed type int16_t word_19995C;
// 199960: using guessed type int16_t selectedStar_199960;
// 199968: using guessed type int16_t word_199968;
// 19996A: using guessed type int16_t word_19996A;
// 199970: using guessed type int16_t word_199970;
// 19997C: using guessed type int16_t mapZoomMax_19997C;
// 199982: using guessed type int16_t word_199982;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999CA: using guessed type int16_t word_1999CA;
// 1999CC: using guessed type int16_t word_1999CC;
// 1999CE: using guessed type int16_t word_1999CE;
// 1999D4: using guessed type int16_t word_1999D4;
// 1999D6: using guessed type int16_t word_1999D6;
// 1999DA: using guessed type int16_t word_1999DA;
// 1999FC: using guessed type int16_t word_1999FC;
// 199A06: using guessed type int16_t word_199A06;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BC8: using guessed type char byte_199BC8;
// 199BC9: using guessed type char byte_199BC9;
// 199BCA: using guessed type char byte_199BCA;
// 199BCB: using guessed type char byte_199BCB;
// 199BCC: using guessed type char byte_199BCC;
// 199ED0: using guessed type int16_t word_199ED0;
// 199F08: using guessed type char byte_199F08;
// 199F28: using guessed type char byte_199F28;
// 19C186: using guessed type int16_t word_19C186;


//----- (000896A7) --------------------------------------------------------
void sub_896A7( int a1, int a2)
{
  int16_t i; // si
  int16_t v3; // ax
  int16_t *v4; // eax
  int16_t *v5; // edi
  int16_t v6; // cx
  int16_t v7; // dx
  _BYTE v10[80]; // [esp+8h] [ebp-58h] BYREF
  int v11; // [esp+58h] [ebp-8h]
  char v12; // [esp+5Ch] [ebp-4h]

  v12 = 0;
  for ( i = 0; i < word_1999F8 && !v12; ++i )
  {
    v3 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * word_1906C2[6 * i]));
    v4 = (int16_t *)LoadFleetIcon_A0D78(v3, 0);
    v5 = v4;
    if ( word_1844CC == 1 )
    {
      v6 = v4[1];
      v7 = word_1906CA[6 * i];
      v11 = *v4;
      DrawFrame_1297C3(word_1906C8[6 * i], v7, v11, v6, 1, 10);
    }
    if ( a1 >= word_1906C8[6 * i]
      && a1 <= *v5 + word_1906C8[6 * i]
      && a2 >= word_1906CA[6 * i]
      && a2 <= word_1906CA[6 * i] + v5[1] )
    {
      if ( byte_19C19A && word_199ECD == -1 || !byte_19C19A )
      {
        byte_199ECF = 0;
        word_199EC9 = i;
        sprintf(v10, "ship icon %d", i);
        word_199ECD = -1;
      }
      v12 = 1;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x82ABB je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1844CC: using guessed type int16_t word_1844CC;
// 1906C2: using guessed type int16_t word_1906C2[];
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1999F8: using guessed type int16_t word_1999F8;
// 199EC9: using guessed type int16_t word_199EC9;
// 199ECD: using guessed type int16_t word_199ECD;
// 199ECF: using guessed type char byte_199ECF;
// 19C19A: using guessed type char byte_19C19A;


//----- (000897CC) --------------------------------------------------------
/* wave 167: the two register arguments Hex-Rays dropped. The prologue
   spills them (`push eax` -> [ebp-46Ch] = v9 = x, `push edx` ->
   [ebp-470h] = v8 = y) and the call site at 0x82BD1 loads them from the
   same si/di pair that sub_896A7 gets. */
int sub_897CC(int a1, int a2)
{
  int v0; // ecx
  int16_t v1; // dx
  int16_t v2; // cx
  int16_t v3; // dx
  int v4; // eax
  int v5; // ebx
  int16_t v6; // ax
  int result; // eax
  int16_t v8; // [esp+0h] [ebp-3EEh]  - wave 167: EDX = y
  int16_t v9; // [esp+4h] [ebp-3EAh]  - wave 167: EAX = x
  int16_t v10[500]; // [esp+8h] [ebp-3E6h] BYREF
  _BYTE v11[80]; // [esp+3F0h] [ebp+2h] BYREF
  _DWORD v12[3]; // [esp+440h] [ebp+52h]
  _DWORD v13[2]; // [esp+44Ch] [ebp+5Eh]
  _DWORD v14[2]; // [esp+454h] [ebp+66h] BYREF
  int16_t v15; // [esp+45Ch] [ebp+6Eh] BYREF
  int16_t v16; // [esp+460h] [ebp+72h] BYREF
  int v17; // [esp+464h] [ebp+76h]
  char v18; // [esp+468h] [ebp+7Ah]
  char v19; // [esp+46Ch] [ebp+7Eh]

  a1 = (int16_t)a1;   /* eax spilled to var_46C (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_470 (word ptr): read as a word */
  v9 = a1;   /* wave 167: `push eax` */
  v8 = a2;   /* wave 167: `push edx` */
  v12[0] = 12;
  v12[1] = dword_81C98[1];
  v12[2] = dword_81C98[2];
  v18 = 0;
  byte_19C19A = 0;
  v17 = 0;
  v13[0] = *(_DWORD *)asc_81CA4;
  v13[1] = *(_DWORD *)&asc_81CA4[2];
  while ( 1 )
  {
    result = v17;
    if ( (int16_t)v17 >= numStars_19999A || v18 )
      break;
    v0 = 113 * (int16_t)v17;
    GetStarMapPosition_85B93(v17, &v15, &v16);
    v1 = GetMapZoomIndex_79917();
    v19 = 0;
    if ( *(_BYTE *)(v0 + stars_19306C + 22) == 6 )
    {
      v2 = *((_WORD *)v13 + v1);
    }
    else
    {
      v3 = *(uint8_t *)(v0 + stars_19306C + 19);
      v2 = word_1931AC[(int16_t)(v3 + GetMapZoomIndex_79917())];
    }
    v4 = *(uint8_t *)(stars_19306C + 113 * (int16_t)v17 + 19);
    if ( (v16 - v8) * (v16 - v8) + (v15 - v9) * (v15 - v9) <= v12[v4] * v12[v4] && word_199EC9 == -1 )
      v19 = 1;
    if ( v19 )
    {
      v14[0] = loc_81CAC;
      v14[1] = loc_81CB0;
      if ( sub_72617() )
      {
        BuildPlayerShipList_7802A((int)v10, 500, 0xFF);
        CalcFleetTravel_FF799(v10, v17, &byte_1992A8);
        byte_19C19A = 1;
      }
      v5 = 113 * (int16_t)v17;
      word_199EC9 = -1;
      word_199ECD = v17;
      byte_199ECF = 0;
      SetFontStyle_120BB5(2, (int)v14);
      SetFontCharSpacing_120E8C(1);
      v6 = GetStringWidth_12066F(v5 + stars_19306C);
      v18 = 1;
      sprintf(v11, "%s, len = %d", (char *)(stars_19306C + v5), v6);
    }
    if ( word_1844CC == 1 )
      DrawFrame_1297C3(v15 - v2 / 2, v16 - v2 / 2, v2, v2, 1, 10);
    ++v17;
  }
  return result;
}
// 89866/89856: PORT (wave 167): v8 and v9 are not undefined, they are the
//        two register arguments spilled by the prologue - see above.
// 81C98: using guessed type int dword_81C98[3];
// 81CA4: using guessed type wchar_t asc_81CA4[3];
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1844CC: using guessed type int16_t word_1844CC;
// 19306C: using guessed type int stars_19306C;
// 1931AC: using guessed type int16_t word_1931AC[];
// 1992A8: using guessed type char byte_1992A8;
// 19999A: using guessed type int16_t numStars_19999A;
// 199EC9: using guessed type int16_t word_199EC9;
// 199ECD: using guessed type int16_t word_199ECD;
// 199ECF: using guessed type char byte_199ECF;
// 19C19A: using guessed type char byte_19C19A;


//----- (000899AB) --------------------------------------------------------
int sub_899AB( int a1, int a2, int a3, int16_t *a4, int16_t *a5, int16_t *a6, _WORD *a7, int16_t *a8)
{
  int v8; // ebx
  int16_t *v9; // eax
  int16_t v10; // dx
  int16_t v11; // ax
  int16_t v12; // ax
  int v13; // eax
  int v14; // eax
  int16_t v15; // ax
  int v16; // eax
  int v17; // eax
  int16_t v18; // ax
  int v21; // [esp+10h] [ebp-5Ch]
  int16_t v22; // [esp+20h] [ebp-4Ch]
  int16_t j; // [esp+28h] [ebp-44h]
  int16_t v25; // [esp+2Ch] [ebp-40h]
  int16_t v26; // [esp+30h] [ebp-3Ch]
  int16_t k; // [esp+38h] [ebp-34h]
  int16_t i; // [esp+3Ch] [ebp-30h]
  int16_t v29; // [esp+40h] [ebp-2Ch]
  int16_t v30; // [esp+44h] [ebp-28h]
  int16_t v31; // [esp+48h] [ebp-24h]
  int16_t v32; // [esp+4Ch] [ebp-20h]
  int16_t v33; // [esp+50h] [ebp-1Ch]
  int16_t v34; // [esp+54h] [ebp-18h]
  int16_t v36; // [esp+5Ch] [ebp-10h]
  int16_t m; // [esp+60h] [ebp-Ch]
  char v38; // [esp+64h] [ebp-8h]
  char v39; // [esp+68h] [ebp-4h]

  v36 = -1;
  *a5 = -1;
  *a4 = -1;
  v8 = -1;
  *a7 = -1;
  v32 = 0;
  *a6 = -1;
  v25 = 0;
  *a8 = -1;
  while ( v25 < 15 && !v32 )
  {
    if ( dword_1931C4[3 * v25] && a2 == word_1931C0[6 * v25] )
    {
      v32 = 1;
      v8 = 0;
      *a7 = word_1931C2[6 * v25];
    }
    ++v25;
  }
  if ( (int16_t)v8 == -1 )
  {
    v33 = 0;
    for ( i = 0; i < 15 && !v33; ++i )
    {
      if ( dword_1931C4[3 * i] && a1 == word_1931C0[6 * i] )
      {
        v33 = 1;
        v8 = 4;
        *a6 = word_1931C2[6 * i];
      }
    }
  }
  if ( (int16_t)v8 == -1 )
  {
    for ( j = 0; j < 5; ++j )
    {
      v9 = (int16_t *)(a3 + 2 * j);
      v21 = 14 * j;
      if ( a2 == *v9 )
      {
        v8 = 0;
        *a5 = WordArrayIndexOf_C5AA7(*(_WORD *)(v21 + dword_193184), 113 * word_1999C6 + stars_19306C + 74, 5u);
        break;
      }
      if ( a2 == -*v9 )
      {
        v8 = -1;
        if ( *(_BYTE *)(17 * *(int16_t *)(v21 + dword_193184) + (uint8_t*)planets_1930D4 + 4) != 2 )
        {
          /* vlna 89: asm ma v EAX jeste `mov ax, [dword_18B184 + var_5C] / cwde` */
          ShowColonyInfo_A453F(*(int16_t *)(v21 + dword_193184));
          word_19994C = 1;
        }
        return v8;
      }
      if ( a1 == *v9 )
      {
        v8 = 4;
        *a4 = WordArrayIndexOf_C5AA7(*(_WORD *)(v21 + dword_193184), 113 * word_1999C6 + stars_19306C + 74, 5u);
      }
    }
  }
  if ( (int16_t)v8 == -1 )
  {
    v26 = word_1999E6 + 171;
    v22 = word_1999E8 + 134;
    v10 = GetMouseX_123ABA();
    v11 = GetMouseY_123AE7();
    v31 = v11;
    if ( a2 == word_1999B2 )
    {
      v39 = 0;
      v30 = 0;
      v12 = sub_EBFCB(v26 - v10, v22 - v11);   /* wave 184: 89C1B mov [var_2C], eax */
      v29 = v12;
      while ( v30 < 5 && v29 > -1 && !v39 )
      {
        v13 = *(int16_t *)(113 * word_1999C6 + stars_19306C + 2 * v30 + 74);
        if ( v13 > -1 )
        {
          v14 = 17 * v13 + (uint8_t*)planets_1930D4;
          if ( *(uint8_t *)(v14 + 3) == v29 && *(_BYTE *)(v14 + 4) == 1 )
          {
            v39 = 1;
            v8 = 0;
            *a5 = v30;
          }
        }
        ++v30;
      }
    }
    if ( (int16_t)v8 == -1 )
    {
      v38 = 0;
      if ( v10 <= word_1999E6
        || word_1999E6 + word_192FE2[0] <= v10
        || v31 <= word_1999E8
        || v31 >= word_1999E8 + word_192FE0[0] )
      {
        v34 = -1;
      }
      else
      {
        v15 = sub_EBFCB(v26 - v10, v22 - v31);   /* wave 184: 89CFE mov [var_18], eax */
        v34 = v15;
      }
      for ( k = 0; k < 5 && v34 > -1 && !v38; ++k )
      {
        v16 = *(int16_t *)(stars_19306C + 113 * word_1999C6 + 2 * k + 74);
        if ( v16 > -1 )
        {
          v17 = (uint8_t*)planets_1930D4 + 17 * v16;
          if ( *(uint8_t *)(v17 + 3) == v34 && *(_BYTE *)(v17 + 4) == 1 )
          {
            v8 = 4;
            v38 = 1;
            *a4 = k;
          }
        }
      }
    }
  }
  if ( (int16_t)v8 == -1 )
  {
    for ( m = 0; m < 4; ++m )
    {
      if ( a1 == word_190490[m] )
      {
        v8 = 4;
        v36 = m;
        break;
      }
    }
  }
  *a8 = -1;
  if ( *a4 > -1 )
  {
    v18 = *a4;
LABEL_66:
    *a8 = v18;
    return v8;
  }
  if ( *a6 > -1 )
  {
    v18 = *a6 + 1000;
    goto LABEL_66;
  }
  if ( v36 > -1 )
  {
    v18 = v36 + 2000;
    goto LABEL_66;
  }
  return v8;
}
// 190490: using guessed type int16_t word_190490[3];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193184: using guessed type int dword_193184;
// 1931C0: using guessed type int16_t word_1931C0[];
// 1931C2: using guessed type int16_t word_1931C2[];
// 1931C4: using guessed type int dword_1931C4[43];
// 19994C: using guessed type int16_t word_19994C;
// 1999B2: using guessed type int16_t word_1999B2;
// 1999C6: using guessed type int16_t word_1999C6;
// 1999E6: using guessed type int16_t word_1999E6;
// 1999E8: using guessed type int16_t word_1999E8;


//----- (00089DF9) --------------------------------------------------------
void CenterMapOnPoint_89DF9( int a1, int a2)
{
  int16_t v4; // si
  int16_t v6; // di
  int16_t v11; // ax
  int16_t v13; // [esp+4h] [ebp-10h]
  int16_t v14; // [esp+8h] [ebp-Ch]
  int16_t v15; // [esp+Ch] [ebp-8h]
  int16_t v16; // [esp+10h] [ebp-4h]

  /* wave 182: the ScaleFromMapScale_7927F arguments (0x89E03..0x89E79) were lost and the
     results dropped; the edi value was a pointer-typed int16. */
  v4 = a1 - ScaleFromMapScale_7927F(253);
  v6 = a2 - ScaleFromMapScale_7927F(200);
  if ( v4 < 0 )
    v4 = 0;
  if ( v4 > mapMaxX_199A0C - (int16_t)ScaleFromMapScale_7927F(506) )
    v4 = mapMaxX_199A0C - ScaleFromMapScale_7927F(506);
  if ( v6 < 0 )
    v6 = 0;
  if ( v6 > mapMaxY_199A0A - (int16_t)ScaleFromMapScale_7927F(400) )
    v6 = mapMaxY_199A0A - ScaleFromMapScale_7927F(400);
  v15 = v4 - mapOriginX_19998C;
  v16 = v6 - mapOriginY_199990;
  v11 = ApproxDistance_134637(mapOriginX_19998C, mapOriginY_199990, v4, v6);
  if ( v11 > 50 && (v15 || v16) )
  {
    v13 = 0;
    v14 = v11 / 50;
    sub_124B65();
    while ( v13 < v14 )
    {
      sub_8590A(v4, v6, v14);
      sub_13432D(&mapOriginX_19998C, &mapOriginY_199990, v4, v6, 50);
      word_199988 = -1;
      SetPageOff_124D41();
      ++v13;
      DrawMainScreenFrame_84A95(0);
      DrawMainScreenView_84555((_DWORD *)(intptr_t)v6);   /* 0x89F32: edi = y */
      TogglePagesWithAudio_1077D(0, (int)&mapOriginY_199990, v4, (int16_t *)(intptr_t)v6);
    }
    word_199988 = -1;
    SetPageOff_124D41();
    DrawMainScreenFrame_84A95(1);
    sub_124C08();
  }
  else
  {
    word_199988 = -1;
    byte_199F28 = 1;
    mapOriginX_19998C = v4;
    mapOriginY_199990 = v6;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x82ABB je epilog funkce */
}
// 199988: using guessed type int16_t word_199988;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199F28: using guessed type char byte_199F28;


//----- (00089F8A) --------------------------------------------------------
int ResetMainScreenFields_89F8A()
{
  int16_t i; // ax
  int v1; // edx
  int v2; // eax
  int v3; // edx
  int result; // eax
  int v5; // edx

  word_19C176 = -1000;
  word_19C178 = -1000;
  word_19C17C = -1000;
  word_19C172 = -1000;
  word_19C188 = -1000;
  word_19C17E = -1000;
  word_19C174 = -1000;
  word_19C17A = -1000;
  word_19C162 = -1000;
  word_1999B2 = -1000;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = i;
    word_190208[v1] = -1000;
  }
  v2 = 0;
  do
  {
    v3 = (int16_t)v2++;
    word_1992D4[v3] = -1000;
  }
  while ( (int16_t)v2 < 5 );
  result = 0;
  do
  {
    v5 = 6 * (int16_t)result++;
    word_1931C0[v5] = -1000;
  }
  while ( (int16_t)result < 8 );
  word_1999C8 = -1000;
  word_19C18C = -1000;
  word_19997A = -1000;
  word_199982 = -1000;
  word_1999CE = -1000;
  word_1999CC = -1000;
  word_1999D6 = -1000;
  word_1999DA = -1000;
  word_1999D4 = -1000;
  word_182155 = -1000;
  word_182157 = -1000;
  word_182159 = -1000;
  word_18215B = -1000;
  word_18215D = -1000;
  word_18215F = -1000;
  return result;
}
// 182155: using guessed type int16_t word_182155;
// 182157: using guessed type int16_t word_182157;
// 182159: using guessed type int16_t word_182159;
// 18215B: using guessed type int16_t word_18215B;
// 18215D: using guessed type int16_t word_18215D;
// 18215F: using guessed type int16_t word_18215F;
// 190208: using guessed type int16_t word_190208[72];
// 1931C0: using guessed type int16_t word_1931C0[];
// 1992D4: using guessed type int16_t word_1992D4[10];
// 19997A: using guessed type int16_t word_19997A;
// 199982: using guessed type int16_t word_199982;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999B2: using guessed type int16_t word_1999B2;
// 1999C8: using guessed type int16_t word_1999C8;
// 1999CC: using guessed type int16_t word_1999CC;
// 1999CE: using guessed type int16_t word_1999CE;
// 1999D4: using guessed type int16_t word_1999D4;
// 1999D6: using guessed type int16_t word_1999D6;
// 1999DA: using guessed type int16_t word_1999DA;
// 19C162: using guessed type int16_t word_19C162;
// 19C172: using guessed type int16_t word_19C172;
// 19C174: using guessed type int16_t word_19C174;
// 19C176: using guessed type int16_t word_19C176;
// 19C178: using guessed type int16_t word_19C178;
// 19C17A: using guessed type int16_t word_19C17A;
// 19C17C: using guessed type int16_t word_19C17C;
// 19C17E: using guessed type int16_t word_19C17E;
// 19C188: using guessed type int16_t word_19C188;
// 19C18C: using guessed type int16_t word_19C18C;


//----- (0008A0B7) --------------------------------------------------------
void sub_8A0B7( int a1)
{
  int16_t v2; // dx
  int16_t v3; // si
  int16_t i; // cx
  int v5; // ebx

  v2 = word_199BB8;
  v3 = 0;
  if ( word_199BB8 > word_1999FC + word_1999FE )
    v2 = word_1999FC + word_1999FE;
  for ( i = word_1999FC; i < v2; ++i )
  {
    if ( a1 == *(int16_t *)((char *)&word_197FC1 + 9 * i) )
    {
      v5 = 5 * *(int16_t *)((char *)&word_197FC3 + 9 * word_1996AC[v3]);   /* wave 183: 8A0FF word_1996AC[si], not a save slot */
      if ( sub_7843D(currentPlayer_19999C, ships_197F9C + 129 * *(int16_t *)((char *)&shipList_1975D4 + v5)) )
        byte_1975D8[v5] = byte_19C199;
    }
    ++v3;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 197FC1: using guessed type int16_t word_197FC1;
// 197FC3: using guessed type int16_t word_197FC3;
// 1996AC: using guessed type int16_t word_1996AC[9];
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999FC: using guessed type int16_t word_1999FC;
// 1999FE: using guessed type int16_t word_1999FE;
// 199BB8: using guessed type int16_t word_199BB8;
// 19C199: using guessed type char byte_19C199;


//----- (0008A159) --------------------------------------------------------
void sub_8A159()
{
  byte_199F1D = 101;
  word_199966 = -1;
}
// 199966: using guessed type int16_t word_199966;
// 199F1D: using guessed type char byte_199F1D;


//----- (0008A16A) --------------------------------------------------------
char sub_8A16A( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return sub_7843D(currentPlayer_19999C, 129 * a1 + ships_197F9C);
}
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0008A188) --------------------------------------------------------
_BOOL1 IsStarOnMapView_8A188( int a1)
{
  int16_t v2; // [esp+0h] [ebp-8h] BYREF
  int16_t v3; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  GetStarMapPosition_85B93(a1, &v3, &v2);
  return v3 > 21 && v3 < 527 && v2 > 21 && v2 < 421;
}


//----- (0008A216) --------------------------------------------------------
int sub_8A216( int a1, int a2)
{
  uint16_t v2; // ax
  char *v3; // eax
  _BYTE v5[100]; // [esp+0h] [ebp+1Ah] BYREF
  char v6[32]; // [esp+64h] [ebp+7Eh] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a1 )
  {
    case 0:
      settings_199BDC = settings_199BDC == 0;
      strcpy(v6, GetHString_7A990(0xA6u));
      a2 = settings_199BDC;
      break;
    case 1:
      byte_199BDD = byte_199BDD == 0;
      strcpy(v6, GetHString_7A990(0xA7u));
      a2 = byte_199BDD;
      break;
    case 2:
      byte_199BDF = byte_199BDF == 0;
      strcpy(v6, GetHString_7A990(0xA8u));
      a2 = byte_199BDF;
      break;
    case 4:
      byte_199BE1 = byte_199BE1 == 0;
      strcpy(v6, GetHString_7A990(0xAAu));
      a2 = byte_199BE1;
      break;
    case 5:
      byte_199BE2 = byte_199BE2 == 0;
      strcpy(v6, GetHString_7A990(0xABu));
      a2 = byte_199BE2;
      break;
    case 6:
      byte_199BE3 = byte_199BE3 == 0;
      strcpy(v6, GetHString_7A990(0xACu));
      a2 = byte_199BE3;
      if ( byte_199BE3 )
        sub_78507();
      break;
    case 7:
      byte_199BE4 = byte_199BE4 == 0;
      strcpy(v6, GetHString_7A990(0xADu));
      a2 = byte_199BE4;
      break;
    default:
      break;
  }
  if ( a2 )
    v2 = 231;
  else
    v2 = 232;
  v3 = GetHString_7A990(v2);
  sprintf(v5, "%s %s", v6, v3);
  LoadSettings_12030();
  return ShowMessageByType_7A25F(&byte_199F28, (int)v5, 0);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199BDC: using guessed type char settings_199BDC;
// 199BDD: using guessed type char byte_199BDD;
// 199BDF: using guessed type char byte_199BDF;
// 199BE1: using guessed type char byte_199BE1;
// 199BE2: using guessed type char byte_199BE2;
// 199BE3: using guessed type char byte_199BE3;
// 199BE4: using guessed type char byte_199BE4;
// 199F28: using guessed type char byte_199F28;


//----- (0008A3E7) --------------------------------------------------------
int sub_8A3E7(int a1, _WORD *a2, _WORD *a3, int16_t *a4)
{
  int16_t v4; // di
  int16_t v5; // dx
  int v6; // eax
  int16_t v7; // ax
  int result; // eax
  char v9[40]; // [esp+0h] [ebp-4Ch] BYREF
  int16_t *v10; // [esp+28h] [ebp-24h] BYREF
  int v11; // [esp+2Ch] [ebp-20h]
  _WORD *v12; // [esp+30h] [ebp-1Ch]
  _WORD *v13; // [esp+34h] [ebp-18h]
  int v14; // [esp+38h] [ebp-14h]
  int16_t v15; // [esp+3Ch] [ebp-10h] BYREF
  int16_t v16; // [esp+40h] [ebp-Ch] BYREF
  int v17; // [esp+44h] [ebp-8h]
  _BYTE v18[4]; // [esp+48h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = a1;
  v13 = a2;
  v12 = a3;
  LOWORD(a1) = mapScale_199992;
  v10 = 0;
  v14 = a1;
  mapScale_199992 = mapScaleMax_1999A0;
  GetMapZoomIndex_79917();
  v11 = 113 * v4;
  v5 = *(uint8_t *)(v11 + stars_19306C + 19);
  v6 = (int16_t)(v5 + GetMapZoomIndex_79917());
  LOWORD(v6) = word_1931AC[v6];
  v17 = v6;
  SetMapLabelFont_7A00A(0, 0, (uint8_t)a3);
  SetFontCharSpacing_120E8C(1);
  sub_85C8A(v4, 0, v18, v9, &v10);
  GetStarMapPosition_85B93(v4, &v15, &v16);
  v7 = GetStringWidth_12066F((int)v9);
  *a4 = v7;
  *v13 = v15 + 1 - v7 / 2;
  *v12 = v16 + (int16_t)v17 / 2 - *(uint8_t *)(v11 + stars_19306C + 19);
  result = v14;
  mapScale_199992 = v14;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1931AC: using guessed type int16_t word_1931AC[];
// 199992: using guessed type int16_t mapScale_199992;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (0008A4C4) --------------------------------------------------------
int UpdateStarDisplayOwners_8A4C4()
{
  int16_t i; // bx
  char v1; // dl
  int v2; // eax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = GetStarDisplayOwner_7A1A8(i, currentPlayer_19999C);
    v2 = 113 * i;
    *(_BYTE *)(stars_19306C + v2 + 20) = v1;
  }
  BuildFleetMarkers_A0305();
  return UpdateFleetMarkerPositions_A07C8();
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0008A503) --------------------------------------------------------
int UpdateStarDisplayOwners2_8A503()
{
  int16_t i; // bx
  char v1; // dl
  int result; // eax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = GetStarDisplayOwner_7A1A8(i, currentPlayer_19999C);
    result = 113 * i;
    *(_BYTE *)(stars_19306C + result + 20) = v1;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0008A538) --------------------------------------------------------
int sub_8A538( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return 400 * a1 / a2;
}


//----- (0008A548) --------------------------------------------------------
int sub_8A548(int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return 506 * (int16_t)a1 / (int16_t)a2;   /* wave 184: 8A54A imul eax, 1FAh; jmp 8A540 */
}


//----- (0008A552) --------------------------------------------------------
int sub_8A552( int a1, int a2)
{
  int result; // eax
  int v3; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 3753 * a1;
  v3 = (uint8_t*)players_197F98;
  *(_BYTE *)((uint8_t*)players_197F98 + result + 3689) = 1;
  *(_BYTE *)(v3 + result + 3703) = a2;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0008A571) --------------------------------------------------------
void sub_8A571()
{
  int v0; // ebx
  int v1 = 0; // eax
  _BYTE v2[500]; // [esp+0h] [ebp-454h] BYREF
  char v3[500]; // [esp+1F4h] [ebp-260h] BYREF
  char v4[52]; // [esp+3E8h] [ebp-6Ch] BYREF
  int16_t v5[26]; // [esp+41Ch] [ebp-38h] BYREF
  int v6 = 0; // [esp+450h] [ebp-4h]

  LOWORD(v6) = 0;
  while ( (int16_t)v6 < numPlayers_199998 )
  {
    if ( (_WORD)v6 != currentPlayer_19999C )
    {
      v0 = 3753 * (int16_t)v6;
      if ( *(_BYTE *)((uint8_t*)players_197F98 + v0 + 3703) )
      {
        if ( (((int)*(uint8_t *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 3702) >> v6) & 1) == 0 )
        {
          strcpy(v4, (char *)((uint8_t*)players_197F98 + v0 + 1));
          strcpy((char *)v5, (char *)(v0 + (uint8_t*)players_197F98 + 21));
          StrUpper_132F5C((int)v4);
          StrUpper_132F5C((int)v5);
          *(_BYTE *)(v0 + (uint8_t*)players_197F98 + 3689) = 1;
          CopyHString_8F6DF(0x16u, v3);
          sprintf(v2, v3, v4, v5);
          ShowMessageByType_7A25F(&byte_199F28, (int)v2, 3);
          SetPageOff_124D41();
          LOWORD(v1) = DrawMainScreen_84E9D();
          TogglePagesWithAudio_1077D(0, (int)v2, 3, v5);
          *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 3702) |= 1 << v6;
        }
      }
    }
    LOWORD(v6) = v6 + 1;
  }
  if ( !g_orion150 )   /* 1.50 8A6B5: nop */
    *(_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 3703) = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F28: using guessed type char byte_199F28;


//----- (0008A6C2) --------------------------------------------------------
void sub_8A6C2()
{
  int v0 = 0; // eax
  char v1; // cl
  int v2; // eax
  int v3; // eax
  int v4; // eax
  unsigned int v5; // eax
  int v6; // eax
  char v7; // cl
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax

  LOWORD(v0) = sub_918D5(0);
  v1 = v0;
  if ( byte_19C18E )
  {
    byte_19C18E = 0;
  }
  else
  {
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    byte_19C1A0 = 0;
    byte_19C1A2 = 0;
    byte_19C18E = 1;
    sub_1172D4();
    sub_124C08();
    SetMouseList_123E6C((int)unk_17CF4A, 1);
    FadeOut_C5BB9();
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    v3 = LoadPalette_1205E6(0, 0, 255);
    ServiceAudioTick_FE8BE(v3, 0, 0, 0);
    v4 = SetPaletteDarkness_132C80(100);
    ServiceAudioTick_FE8BE(v4, 0, 0, 0);
    v5 = sub_81D73();
    v6 = ServiceAudioTick_FE8BE(v5, 0, 0, 0);
    if ( v1 )
    {
      v7 = 0;
      if ( byte_199BE0 )
      {
        byte_199BE0 = 0;
        v7 = 1;
      }
      ServiceAudioTick_FE8BE(v6, 0, 0, 0);
      sub_83669(word_192FDE[0]);
      if ( v7 )
        byte_199BE0 = 1;
    }
    v8 = SetPageOff_124D41();
    v9 = DrawMainScreen_84E9D(v8);
    ServiceAudioTick_FE8BE(v9, 0, 0, 0);
    v10 = ClearPaletteChanged_131922(0, 255);
    TogglePagesWithAudio_1077D(v10, 0, 0, 0);
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
    if ( byte_199F38 && !sub_918D5(2) )
    {
      SetFadeStart_C5B94(0);
    }
    else
    {
      FadeIn_C5C44();
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
    }
    byte_199F38 = 0;
    sub_1172FC();
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 84E9D: using guessed type int DrawMainScreen_84E9D(_DWORD);
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 192FDE: using guessed type int16_t word_192FDE[];
// 199BE0: using guessed type char byte_199BE0;
// 199F38: using guessed type char byte_199F38;
// 19C18E: using guessed type char byte_19C18E;
// 19C1A0: using guessed type char byte_19C1A0;
// 19C1A2: using guessed type char byte_19C1A2;


//----- (0008A7FC) --------------------------------------------------------
int sub_8A7FC(int a1)
{
  int v1; // edi
  int result; // eax
  int v3; // kr00_4
  char *v4; // esi

  v1 = a1;
  LOBYTE(a1) = language_199CAE;
  v3 = a1;
  result = (uint8_t)language_199CAE;
  switch ( language_199CAE )
  {
    case 1:
      v4 = aFp;
      break;
    case 2:
      v4 = aPr;
      break;
    case 3:
      v4 = aPi;
      break;
    case 4:
      v4 = aPr;
      break;
    default:
      result = v3;
      v4 = aRp;
      break;
  }
  *(_WORD *)v1 = *(_WORD *)v4;
  *(_BYTE *)(v1 + 2) = v4[2];
  return result;
}
// 199CAE: using guessed type char language_199CAE;


//----- (0008A84B) --------------------------------------------------------
void sub_8A84B(char *a1, int16_t *a2)
{
  int16_t v2; // ax
  char v3; // dh
  int16_t v4; // ax

  *a1 = 0;
  sub_8B17B(a1, (int)a1, a2);
  if ( word_199A0E != 1 )
  {
    AllocMainScreenBuffers_82348();
    word_199966 = -1;
    word_19995C = -1;
    word_1999F2 = -1;
    word_1999F4 = -1;
    ResetMainScreenFields_89F8A();
    UpdateStarDisplayOwners2_8A503();
    BuildFleetMarkers_A0305();
    if ( gameMode_199F3A != 1 && ((uint8_t)sub_91999(2) || sub_918D5(2)) )
    {
      v2 = sub_789D4();   /* vlna 158 */
      word_1999B8 = v2;
      if ( v2 == -1 )
      {
        ResetMapFields_91A40();
        byte_199BD5 = 0;
        word_199BD3 = word_1992C4;
      }
    }
    sub_1172D4();
    AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 2);
    sub_91999(0);
    v3 = sub_91999(2);
    sub_9191D();
    if ( v3 || sub_918D5(2) )
      sub_71B1C();
    if ( v3 )
    {
      v4 = sub_789D4();   /* vlna 158 */
      word_1999B8 = v4;
      if ( v4 == -1 )
      {
        word_193016 = word_1992C4;
      }
      else
      {
        word_193016 = 1;
        sub_8A6C2();
        byte_19C1A2 = 0;
      }
    }
    sub_1172FC();
  }
}
// 193016: using guessed type int16_t word_193016;
// 1992C4: using guessed type int16_t word_1992C4;
// 19995C: using guessed type int16_t word_19995C;
// 199966: using guessed type int16_t word_199966;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999F2: using guessed type int16_t word_1999F2;
// 1999F4: using guessed type int16_t word_1999F4;
// 199A0E: using guessed type int16_t word_199A0E;
// 199BD3: using guessed type int16_t word_199BD3;
// 199BD5: using guessed type char byte_199BD5;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C1A2: using guessed type char byte_19C1A2;


//----- (0008A97A) --------------------------------------------------------
int sub_8A97A(int16_t *a1)
{
  int v1; // ebx
  int i; // edx
  int v3 = 0; // eax
  int16_t *v4; // edi
  int16_t v5; // ax
  int v6; // eax
  int16_t v7; // ax
  int16_t v8; // si
  int16_t v9; // [esp+0h] [ebp-Ch]
  char v10; // [esp+4h] [ebp-8h]
  char v11; // [esp+8h] [ebp-4h]

  v10 = byte_199BE0;
  v11 = 0;
  v8 = sub_78B93(fleetHeads_192248[word_1999B8]);   /* wave 184: 8A9A8 mov esi, eax */
  if ( byte_199BE0 )
    byte_199BE0 = 0;
  AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
  ClearFields_11C2F0();
  ResetMapFields_91A40();
  sub_1172D4();
  SetPageOff_124D41();
  v1 = 639;
  i = 0;
  Fill_128C32(0, 0, 639, 479, 0);
  LOWORD(v3) = DrawMainScreen_84E9D();
  TogglePagesWithAudio_1077D(0, 0, 639, a1);
  sub_1172FC();
  v4 = (int16_t *)sub_C8D49(v8);   /* wave 184: 8AA2F movsx eax, si */
  if ( (int16_t)v4 > -1 )
  {
    LOBYTE(v1) = 0;
    for ( i = 0; (int16_t)i < word_199BB8 && !(_BYTE)v1; ++i )
    {
      v5 = GetFleetFirstShip_78013(i);
      if ( *(_BYTE *)(129 * v5 + ships_197F9C + 17) == 4 )
      {
        LOBYTE(v1) = 1;
        v9 = v5;
      }
    }
    if ( (_BYTE)v1 )
    {
      v9 = sub_E607F((int16_t)(intptr_t)v4, currentPlayer_19999C);   /* 8AA8E */
      i = ships_197F9C;
      *(_BYTE *)(ships_197F9C + 129 * v9 + 100) = 5;
      if ( word_199BB8 == 1 )
        v11 = 1;
      word_199A06 = -1;
      --word_1999FE;
    }
  }
  if ( !v11 )
  {
    SetPageOff_124D41();
    DrawMainScreenFrame_84A95(1);
    DrawMainScreenView_84555(v4);
    TogglePagesWithAudio_1077D(0, i, v1, v4);
    LoadShipColorPalette_585E0(currentPlayer_19999C, i);
    word_193016 = 1;
    BuildFleetMarkers_A0305();
    word_19995C = -1;
    v7 = sub_789D4();   /* vlna 158 */
    word_1999B8 = v7;
    if ( v7 == -1 )
      ResetMapFields_91A40();
  }
  byte_199BE0 = v10;
  currentScreen_199A08 = returnScreen_199A10;
  ClearFields_11C2F0();
  Hook150_1E04DF();   /* 1.50 08AB32 */
  return sub_A20CD();
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 193016: using guessed type int16_t word_193016;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 197F9C: using guessed type int ships_197F9C;
// 19995C: using guessed type int16_t word_19995C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999FE: using guessed type int16_t word_1999FE;
// 199A06: using guessed type int16_t word_199A06;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BE0: using guessed type char byte_199BE0;


//----- (0008AB6D) --------------------------------------------------------
void ChooseStarOnMap_8AB6D()
{
  int16_t *v0; // edi
  int v1; // ecx
  int v2; // ebx
  int i; // edx
  int16_t v4; // si
  int v5; // eax
  void *v6; // eax
  int v7; // eax
  int v8; // eax
  int16_t v9; // [esp+0h] [ebp-8h]
  int16_t v10; // [esp+4h] [ebp-4h]

  ClearFields_11C2F0();
  ResetMainScreenFields_89F8A();
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_822AF();
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  v9 = AddHotKey_114C72(asc_1797E0, 22);
  v10 = AddHiddenField_11438B(22, 22, 506, 400, byte_1797E2, 41);
  v0 = (int16_t *)AddHiddenField_11438B(0, 0, 639, 479, byte_1797E2, 0);
  AssignAutoFunction_1191CA((int)DrawChooseStarOnMap_8AF4E, 2);
  word_199836 = -1;
  word_199838 = -1;
  SetPageOff_124D41();
  DrawMainScreenFrame_84A95(0);
  MarkPaletteChanged_1318D4(0, 255);
  sub_133237();
  ShadeRectClipped_90006(0, 0, 21, 479);
  ShadeRectClipped_90006(0, 0, 639, 21);
  ShadeRectClipped_90006(527, 0, 639, 479);
  v1 = 479;
  v2 = 527;
  i = 421;
  v4 = 0;
  ShadeRectClipped_90006(21, 421, 527, 479);
  CopyOffToBack_124DEC();
  byte_199F09 = -1;
  while ( !v4 )
  {
    MarkTime_12C2A0();
    v2 = GetInput_1171AB(0, i, v2, v1);
    word_1999BC = (uint16_t)GetHoverField_114177();
    if ( word_199836 == -1 )
      v6 = &unk_1821CC;
    else
      v6 = &unk_182208;
    SetMouseList_123E6C((int)v6, 5);
    v1 = (int16_t)v2;
    for ( i = 0; (int16_t)i < numStars_19999A; ++i )
    {
      if ( (_WORD)v2 == word_190208[(int16_t)i] )
      {
        word_199836 = i;
      }
      else if ( -word_190208[(int16_t)i] == (int16_t)v2 )
      {
        v4 = 1;
      }
    }
    if ( (_WORD)v2 == (_WORD)v0
      || (i = -(int16_t)v0, (int16_t)v2 == i)
      || (i = -v10, (int16_t)v2 == i)
      || (int16_t)v2 == -1009
      || (_WORD)v2 == v9 )
    {
      v4 = 1;
    }
    if ( !v4 )
    {
      v7 = SetPageOff_124D41();
      DrawChooseStarOnMap_8AF4E(v7);
      TogglePagesWithAudio_1077D(0, i, v2, v0);
    }
    ReleaseTime_12C2C6(1);
  }
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  currentScreen_199A08 = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8AB3C je epilog funkce */
}
// 1797E2: using guessed type _BYTE byte_1797E2[2];
// 190208: using guessed type int16_t word_190208[72];
// 199836: using guessed type int16_t word_199836;
// 199838: using guessed type int16_t word_199838;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999BC: using guessed type int16_t word_1999BC;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F09: using guessed type char byte_199F09;


//----- (0008AD82) --------------------------------------------------------
void sub_8AD82(int16_t *a1)
{
  _BOOL1 v1; // dl
  char *v2; // eax
  int v3; // ebx
  int v4; // ecx
  int16_t *v5; // edi
  int v6; // eax
  int v7; // [esp-Ch] [ebp-6Ch]
  int v8; // [esp-8h] [ebp-68h]
  int v9; // [esp-4h] [ebp-64h]
  _BYTE v10[80]; // [esp+0h] [ebp-60h] BYREF
  char v11[8]; // [esp+50h] [ebp-10h] BYREF
  int16_t v12; // [esp+58h] [ebp-8h] BYREF
  char v13[4]; // [esp+5Ch] [ebp-4h] BYREF

  byte_19C1A1 = 1;
  byte_199F09 = 0;
  sub_8A84B(v13, a1);
  byte_19C19D = 39;
  v1 = sub_77EED();
  if ( byte_199BDD || v13[0] || byte_1AB124[currentPlayer_19999C] || !byte_19C198 || gameMode_199F3A || v1 )
  {
    byte_19C194 = 0;
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
    byte_19C198 = 0;
    ClearFields_11C2F0();
  }
  else
  {
    word_199988 = -1;
    byte_19C194 = 1;
    sub_1172D4();
    AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
    SetPageOff_124D41();
    DrawMainScreen_84E9D();
    sub_79138(currentPlayer_19999C, 3u, v11, 0);
    SetFontStyle_120BB5(3, (int)v11);
    v9 = stardate_192FD8 % 10;
    v8 = stardate_192FD8 / 10;
    v7 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 21;
    v2 = GetHString_7A990(0xE9u);
    sprintf(v10, v2, v7, v8, v9);
    v3 = (int16_t)(GetStringWidth_12066F((int)v10) + 8);
    v4 = (int16_t)(GetFontHeight_122259() + 4);
    MarkPaletteChanged_1318D4(0, 255);
    sub_133237();
    sub_8F055((506 - v3) / 2 + 21, (400 - v4) / 2 + 21, v3, v4, v11[1]);
    v5 = (int16_t *)((400 - v4) / 2 + 27);
    v6 = Print_1212B3((506 - v3) / 2 + 29, (int16_t)v5, (int)v10);
    TogglePagesWithAudio_1077D(v6, (int16_t)v5, (int)v10, v5);
    sub_1172FC();
    sub_83411(&v12, 1, (int)v10);
  }
  byte_19C1A1 = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8AB3C je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199988: using guessed type int16_t word_199988;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BDD: using guessed type char byte_199BDD;
// 199F09: using guessed type char byte_199F09;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C194: using guessed type char byte_19C194;
// 19C198: using guessed type char byte_19C198;
// 19C19D: using guessed type char byte_19C19D;
// 19C1A1: using guessed type char byte_19C1A1;


//----- (0008AF4E) --------------------------------------------------------
void DrawChooseStarOnMap_8AF4E(int a1)
{
  int v1; // ecx
  int v2; // eax
  int v3; // ebx
  char *v4; // eax
  int16_t v5; // ax
  char v6[80]; // [esp+0h] [ebp-7Ch] BYREF
  _BYTE v7[16]; // [esp+50h] [ebp-2Ch] BYREF
  int16_t v8; // [esp+60h] [ebp-1Ch] BYREF
  int16_t v9; // [esp+64h] [ebp-18h] BYREF
  int16_t v10; // [esp+68h] [ebp-14h] BYREF
  int i; // [esp+6Ch] [ebp-10h]
  int v12; // [esp+70h] [ebp-Ch]
  int v13; // [esp+74h] [ebp-8h] BYREF
  char v14; // [esp+78h] [ebp-4h]

  LOWORD(a1) = word_199836;
  v12 = a1;
  qmemcpy(v7, "LPNPPPPPprqrrrrr", sizeof(v7));
  DrawMainScreen_84E9D();
  DrawMainMapArea_8440E();
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  byte_199F09 = word_199838;
  if ( (int16_t)v12 > -1 )
  {
    sub_86076(v12);
    v14 = 0;
    for ( i = 0; (int16_t)i < numStars_19999A && !v14; ++i )
    {
      if ( word_190208[(int16_t)i] == word_1999BC && (_WORD)i != (_WORD)v12 )
      {
        v14 = 1;
        word_199838 = i;
      }
      if ( word_199838 > -1 && (_WORD)v12 != word_199838 && byte_199F09 == word_199838 )
      {
        v1 = (int16_t)v12;
        GetStarMapPosition_85B93(v12, &v8, &v9);
        GetStarMapPosition_85B93(word_199838, &v13, &v10);
        v2 = CalcStarDistance_EBEB7(v1, word_199838);   /* wave 182: result was dropped */
        v3 = v2;
        if ( (uint16_t)GetBit_1276F0(113 * v1 + stars_19306C + 31, word_199838) && !g_orion150 )   /* 1.50 8B06E: jmp */
        {
          SetFontEffectColors_120DED(0, 0);
          SetFontStyleOutline_120D79(2, (int)v7);
          strcpy(v6, GetHString_7A990(0xEAu));
          sub_8EBBB(1);
        }
        else
        {
          SetFontEffectColors_120DED(0, 0);
          SetFontStyleOutline_120D79(2, (int)&v7[8]);
          v4 = GetHString_7A990(0xEBu);
          sprintf(v6, v4, v3);
        }
        v5 = GetStringWidth_12066F((int)v6);
        if ( (int16_t)v13 + 10 + v5 <= 522 )
          Print_1212B3(v13 + 10, v10, (int)v6);
        else
          PrintRight_1210B7(522, v10, (int)v6);
        sub_A11C0(v8, v9, v13, v10, (int)&unk_182135, mapAnimFrame_19995E);
      }
    }
  }
  mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8AB3C je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 190208: using guessed type int16_t word_190208[72];
// 19306C: using guessed type int stars_19306C;
// 199836: using guessed type int16_t word_199836;
// 199838: using guessed type int16_t word_199838;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999BC: using guessed type int16_t word_1999BC;
// 199F09: using guessed type char byte_199F09;


//----- (0008B17B) --------------------------------------------------------
void sub_8B17B(char *a1, int a2, int16_t *a3)
{
  int v4 = 0; // eax
  char v5; // al
  _BOOL1 v6; // dl
  char v7; // dh

  *a1 = sub_FE86B(currentPlayer_19999C, a3);
  if ( dword_1975B8 && dword_1975B8 != stardate_192FD8 )
    byte_19C18E = 0;
  if ( *a1 )
  {
    byte_199F2C = 1;
    byte_199F1D = -1;
    AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
    if ( dword_1975B8 != stardate_192FD8 )
    {
      if ( sub_860C3() )
      {
        SetPageOff_124D41();
        LOWORD(v4) = DrawMainScreen_84E9D();
        TogglePagesWithAudio_1077D(0, 1, a2, a3);
      }
      else
      {
        sub_8A6C2();
      }
      dword_1975B8 = stardate_192FD8;
    }
    while ( 1 )
    {
      byte_19C18E = 0;
      sub_A20EC();
      sub_A20CD();
      AllocMainScreenBuffers_82348();
      v5 = sub_FE785(a3, currentPlayer_19999C);   /* wave 182 */
      byte_199F17 = v5;
      v6 = v5 == 2 || v5 == 5 || v5 == 6 || v5 == 7 && byte_199BE5;
      if ( word_199A0E == 1 )
        break;
      v7 = sub_FE86B(currentPlayer_19999C, a3);
      if ( v6 && v7 != 3 )
      {
        byte_19D32C = sub_918D5(0);
        sub_8A6C2();
        byte_19C18E = 1;
      }
      if ( !v7 )
      {
        AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 1);
        return;
      }
    }
  }
  else if ( byte_199F39 )
  {
    if ( sub_918D5(2) || sub_918D5(0) )
      byte_19C1A2 = 1;
    byte_199F39 = 0;
  }
}
// 192FD8: using guessed type int stardate_192FD8;
// 1975B8: using guessed type int dword_1975B8;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A0E: using guessed type int16_t word_199A0E;
// 199BE5: using guessed type char byte_199BE5;
// 199F17: using guessed type char byte_199F17;
// 199F1D: using guessed type char byte_199F1D;
// 199F2C: using guessed type char byte_199F2C;
// 199F39: using guessed type char byte_199F39;
// 19C18E: using guessed type char byte_19C18E;
// 19C1A2: using guessed type char byte_19C1A2;
// 19D32C: using guessed type char byte_19D32C;


//----- (0008B2DE) --------------------------------------------------------
void sub_8B2DE()
{
  int16_t *v0; // eax
  int16_t *v1; // edi
  int v2; // ecx
  int v3; // ebx
  int v4 = 0; // eax
  int i; // edx
  int16_t v6; // ax
  int16_t v7; // si
  int16_t v8; // ax
  int v9; // eax
  int16_t v10; // ax
  int16_t v11; // [esp+8h] [ebp-Ch]
  char v12; // [esp+Ch] [ebp-8h]
  char v13; // [esp+10h] [ebp-4h]
  char v14; // [ebp-10h] - wave 173: byte_199BE0 saved on entry

  v14 = byte_199BE0;   /* wave 173: asm 0x8B2E7 `movzx ax, byte_191BE0 / mov [ebp+var_10], ax` */
  v13 = 0;
  LOWORD(v0) = sub_78B93(fleetHeads_192248[word_1999B8]);
  v1 = v0;
  v12 = 0;
  StarHasNoPlanets_9222A((int16_t)v0);
  if ( byte_199BE0 )
    byte_199BE0 = 0;
  AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
  ClearFields_11C2F0();
  ResetMapFields_91A40();
  sub_1172D4();
  SetPageOff_124D41();
  v2 = 479;
  v3 = 639;
  Fill_128C32(0, 0, 639, 479, 0);
  LOWORD(v4) = DrawMainScreen_84E9D();
  TogglePagesWithAudio_1077D(0, 0, 639, v1);
  sub_1172FC();
  i = 1;
  v7 = StarSystemPopup_C8DB8((int16_t)v1, 1);   /* wave 172: asm 0x8B3A9 `mov esi, eax` */
  if ( v7 > -1 )
  {
    LOBYTE(v2) = 0;
    for ( i = 0; (int16_t)i < word_199BB8 && !(_BYTE)v2; ++i )
    {
      v8 = GetFleetFirstShip_78013(i);
      v3 = 129 * v8 + ships_197F9C;
      if ( *(_BYTE *)(v3 + 17) == 1 )
      {
        LOBYTE(v2) = 1;
        v11 = v8;
      }
    }
    if ( (_BYTE)v2 )
    {
      if ( byte_199BE2 )
        v12 = 1;
      i = currentPlayer_19999C;
      sub_E6071(v7, currentPlayer_19999C);
      v3 = ships_197F9C;
      *(_BYTE *)(ships_197F9C + 129 * v11 + 100) = 5;
      if ( word_199BB8 == 1 )
        v13 = 1;
      word_199A06 = -1;
      --word_1999FE;
    }
  }
  if ( v12 )
  {
    i = (int)&byte_199F28;
    word_199830 = (int16_t)v1;
    v3 = 0;
    word_199832 = sub_783ED(v7);
    ShowColonyBuilt_B9802((int)&byte_199F28, v2, v1);
    BeginScreen_8F1C4((void (*)(int, int))DrawMainScreen_84E9D, &byte_199F28, 0);
  }
  if ( !v13 )
  {
    SetPageOff_124D41();
    DrawMainScreenFrame_84A95(1);
    DrawMainScreenView_84555(v1);
    TogglePagesWithAudio_1077D(0, i, v3, v1);
    LoadShipColorPalette_585E0(currentPlayer_19999C, i);
    word_193016 = 1;
    BuildFleetMarkers_A0305();
    v10 = sub_789D4();   /* vlna 158 */
    word_1999B8 = v10;
    if ( v10 == -1 )
      ResetMapFields_91A40();
  }
  /* wave 173: tail loc_8AB1C shared with sub_8A97A - restores the game state.
     Without it currentScreen_199A08 stayed 30 and the COLONIZE window reopened. */
  byte_199BE0 = v14;
  currentScreen_199A08 = returnScreen_199A10;
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  sub_A20CD();
}
// 8B411: v11 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 193016: using guessed type int16_t word_193016;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 197F9C: using guessed type int ships_197F9C;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999FE: using guessed type int16_t word_1999FE;
// 199A06: using guessed type int16_t word_199A06;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BE0: using guessed type char byte_199BE0;
// 199BE2: using guessed type char byte_199BE2;
// 199F28: using guessed type char byte_199F28;


//----- (0008B519) --------------------------------------------------------
void ScrapFreightersDialog_8B519()
{
  int16_t v0; // di
  int16_t v1; // si
  int v2 = 0; // eax
  char *v3; // eax
  int16_t v4; // dx
  int16_t v5; // cx
  int v6; // eax
  uint16_t v7; // ax
  uint16_t v8; // ax
  char *v9; // eax
  uint16_t v10; // ax
  char *v11; // eax
  int64_t v12; // rax
  int v13; // eax
  int16_t v14; // cx
  int v15; // eax
  int v16; // edi
  int v17; // [esp-10h] [ebp-26Ch]
  char *v18; // [esp-Ch] [ebp-268h]
  char *v19; // [esp-4h] [ebp-260h]
  char *v20; // [esp-4h] [ebp-260h]
  _BYTE v21[200]; // [esp+0h] [ebp-25Ch] BYREF
  _BYTE v22[200]; // [esp+C8h] [ebp-194h] BYREF
  char v23[200]; // [esp+190h] [ebp-CCh] BYREF
  _BOOL1 v24; // [esp+258h] [ebp-4h]

  v24 = sub_918D5(2);
  v0 = 1;
  v1 = sub_FF477(currentPlayer_19999C);
  if ( v1 > 0 )
  {
    AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
    sub_6F83B();
    ClearFields_11C2F0();
    word_193016 = 0;
    sub_1172D4();
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    LOWORD(v2) = DrawMainScreen_84E9D();
    TogglePagesWithAudio_1077D(0, 0, 639, (int16_t *)1);
    sub_1172FC();
    v3 = GetHString_7A990(0xEDu);
    v4 = SliderPopup_C9EB0(0, v1, (int)v3, 0, (int16_t *)1, 0);
    v5 = v4;
    if ( v4 >= 0 )
    {
      v6 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
      if ( *(int16_t *)(v6 + 54) - v4 <= 0 || *(int16_t *)(v6 + 56) - v4 <= 0 )
      {
        if ( v4 == 1 )
          v7 = 240;
        else
          v7 = 241;
        v19 = GetHString_7A990(v7);
        if ( *(_WORD *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 56) == 1 )
          v8 = 240;
        else
          v8 = 241;
        v18 = GetHString_7A990(v8);
        v17 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 56);
        v9 = GetHString_7A990(0xEEu);
        sprintf(v22, v9, v17, v18, v4, v19);
        v0 = ShowMessageByType_7A25F(&byte_199F28, (int)v22, 1);
      }
    }
    if ( v0 && v5 > 0 )
    {
      if ( v5 == 1 )
        v10 = 240;
      else
        v10 = 241;
      v20 = GetHString_7A990(v10);
      v11 = GetHString_7A990(0xEFu);
      v12 = sprintf(v21, v11, v5, v20);
      ShowMessageByType_7A25F(&byte_199F28, (int)(intptr_t)v21, 0);
      v13 = *(int16_t *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 54) - v5;
      if ( v13 <= 0 )
        LOWORD(v13) = 0;
      v14 = v13;
      v15 = currentPlayer_19999C;
      v16 = (uint8_t*)players_197F98;
      *(_WORD *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 54) = v14;
      UpdatePlayerColonies_E2D72(v15, v16);
    }
  }
  else
  {
    strcpy(v23, GetHString_7A990(g_orion150 ? 0xECu : 0xE6u));   /* 1.50 8B548: 0ECh */
    ShowMessageByType_7A25F(&byte_199F28, (int)v23, 3);
  }
  currentScreen_199A08 = returnScreen_199A10;
  if ( v24 )
    word_193016 = 1;
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8AB3C je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 193016: using guessed type int16_t word_193016;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199F28: using guessed type char byte_199F28;


//----- (0008B7A5) --------------------------------------------------------
int sub_8B7A5(int16_t *a1)
{
  int16_t v1; // ax
  int16_t v2; // si
  int v3; // ebx
  int v4; // edx
  int v5 = 0; // eax
  int16_t v6; // ax
  int16_t v7; // ax
  int v8; // ecx
  int v9; // eax
  int16_t v10; // ax
  int16_t v12[500]; // [esp+0h] [ebp-3F0h] BYREF
  int16_t v13; // [esp+3E8h] [ebp-8h]
  char v14; // [esp+3ECh] [ebp-4h]

  v13 = (uint8_t)byte_199BE0;
  v1 = fleetHeads_192248[word_1999B8];
  v14 = 0;
  v2 = sub_78B93(v1);
  if ( byte_199BE0 )
    byte_199BE0 = 0;
  AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
  ClearFields_11C2F0();
  ResetMapFields_91A40();
  sub_1172D4();
  SetPageOff_124D41();
  v3 = 639;
  v4 = 0;
  Fill_128C32(0, 0, 639, 479, 0);
  LOWORD(v5) = DrawMainScreen_84E9D();
  TogglePagesWithAudio_1077D(0, 0, 639, a1);
  sub_1172FC();
  v6 = sub_C8D3C(v2);   /* wave 184: 8B860 cwde - the result was dropped */
  if ( v6 > -1 )
  {
    v4 = 17 * v6;
    v7 = *(_WORD *)(v4 + (uint8_t*)planets_1930D4);
    if ( v7 > -1 )
    {
      v8 = 361 * v7;
      if ( *(char *)(v8 + (uint8_t*)colonies_192B18) == currentPlayer_19999C )
      {
        v3 = (int16_t)BuildPlayerShipList_7802A((int)v12, 500, 2);
        v4 = (int)v12;
        if ( (uint16_t)sub_ED6B7((char *)(v8 + (uint8_t*)colonies_192B18), v12, v3) == word_199BB8 )
          v14 = 1;
        word_199A06 = -1;
        --word_1999FE;
      }
    }
  }
  if ( !v14 )
  {
    UpdateStarDisplayOwners_8A4C4();
    SetPageOff_124D41();
    DrawMainScreenFrame_84A95(1);
    DrawMainScreenView_84555(a1);
    TogglePagesWithAudio_1077D(0, v4, v3, a1);
    LoadShipColorPalette_585E0(currentPlayer_19999C, v4);
    word_193016 = 1;
    v10 = sub_789D4();   /* vlna 158 */
    word_1999B8 = v10;
    if ( v10 == -1 )
      ResetMapFields_91A40();
  }
  byte_199BE0 = v13;
  currentScreen_199A08 = returnScreen_199A10;
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  return sub_A20CD();
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 193016: using guessed type int16_t word_193016;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999FE: using guessed type int16_t word_1999FE;
// 199A06: using guessed type int16_t word_199A06;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BE0: using guessed type char byte_199BE0;


//----- (0008B956) --------------------------------------------------------
void sub_8B956(int16_t *a1)
{
  uint8_t v1; // al
  int16_t v2; // bx
  char v3; // cl

  currentScreen_199A08 = 0;
  v1 = sub_FE86B(currentPlayer_19999C, a1);
  v2 = v1;
  v3 = 0;
  if ( v1 )
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  sub_124C08();
  AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
  if ( !dword_1975B8 )
  {
    if ( v2 == 2 || v2 == 3 || v2 == 5 || v2 == 6 || v2 == 7 && byte_199BE5 )
    {
      v3 = 0;
      goto LABEL_14;
    }
LABEL_13:
    v3 = 1;
    goto LABEL_14;
  }
  if ( byte_199F17 == 3 && v2 != 3 )
    goto LABEL_13;
LABEL_14:
  if ( v2 != 3 || lastScreen_199F19 == 10 )
  {
    if ( byte_199F39 && v2 )
      v3 = 1;
  }
  else
  {
    v3 = 0;
  }
  if ( v3 && !byte_19C18E )
  {
    byte_199F39 = 0;
    AllocMainScreenBuffers_82348();
    ClearFields_11C2F0();
    ResetMainScreenFields_89F8A();
    UpdateStarDisplayOwners2_8A503();
    BuildFleetMarkers_A0305();
    FadeOut_C5BB9();
    sub_81D73();
    sub_8A6C2();
  }
  sub_8AD82(a1);
  if ( currentScreen_199A08 == 1 )
    returnScreen_199A10 = 39;
  if ( byte_199F2C )
  {
    byte_19C1A0 = 1;
    sub_A20CD();
  }
  else
  {
    byte_19C1A0 = 0;
  }
  if ( sub_918D5(2) && byte_199F2C )
  {
    byte_19C1A2 = 1;
    byte_199F38 = 1;
  }
  if ( !v2 )
    dword_1975B8 = stardate_192FD8;
  DeactivateAutoFunction_119281();
}
// 192FD8: using guessed type int stardate_192FD8;
// 1975B8: using guessed type int dword_1975B8;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BE5: using guessed type char byte_199BE5;
// 199F17: using guessed type char byte_199F17;
// 199F19: using guessed type char lastScreen_199F19;
// 199F2C: using guessed type char byte_199F2C;
// 199F38: using guessed type char byte_199F38;
// 199F39: using guessed type char byte_199F39;
// 19C18E: using guessed type char byte_19C18E;
// 19C1A0: using guessed type char byte_19C1A0;
// 19C1A2: using guessed type char byte_19C1A2;


//----- (0008BAB9) --------------------------------------------------------
int16_t sub_8BAB9(int16_t *a1)
{
  int v1 = 0; // eax
  int16_t result; // ax

  DeactivateHelpList_1196F7();
  AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
  ClearFields_11C2F0();
  AddHiddenField_11438B(0, 0, 639, 479, asc_1797E0, 41);
  sub_1172D4();
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  LOWORD(v1) = DrawMainScreen_84E9D();
  TogglePagesWithAudio_1077D(0, 0, 639, a1);
  sub_1172FC();
  sub_E2644(currentPlayer_19999C);
  result = returnScreen_199A10;
  currentScreen_199A08 = returnScreen_199A10;
  return result;
}
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;


//----- (0008BB51) --------------------------------------------------------
void sub_8BB51()
{
  int16_t i; // dx
  char v1; // cl
  int16_t v2; // si
  unsigned int v3; // eax
  int v4; // ebx
  int v5; // eax
  int16_t v6; // [esp+0h] [ebp-4h]

  for ( i = 0; i < numStars_19999A; ++i )
  {
    if ( *(_BYTE *)(113 * i + stars_19306C + 40) == 8 )
    {
      v6 = -1;
      v1 = 0;
      v2 = 0;
      do
      {
        v3 = Random_1247A0(0x26u) - 1;
        if ( (_WORD)v3 == 65 || *(char *)(leaders_1930DC + 59 * (int16_t)v3 + 57) != -1 )
        {
          ++v2;
        }
        else
        {
          v1 = 1;
          v6 = v3;
        }
        if ( v2 == 100 )
          v1 = 1;
      }
      while ( !v1 );
      if ( v6 == -1 )
      {
        *(_BYTE *)(113 * i + stars_19306C + 40) = 0;
      }
      else
      {
        v4 = 59 * (int16_t)v3;
        v5 = leaders_1930DC;
        *(_BYTE *)(v4 + leaders_1930DC + 57) = 5;
        *(_WORD *)(v4 + v5 + 53) = i;
      }
    }
  }
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008BC03) --------------------------------------------------------
void sub_8BC03()
{
  int16_t i; // dx
  int v1; // eax
  int v2; // ebx

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = 0;
    do
    {
      v2 = (int16_t)v1++;
      *(_WORD *)(113 * i + stars_19306C + 2 * v2 + 74) = -1;
    }
    while ( (int16_t)v1 < 5 );
  }
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008BC39) --------------------------------------------------------
void TrimPlanets_8BC39_131(int a1)
{
  int16_t i; // ax
  int v2; // ecx
  int16_t *v3; // eax
  uint8_t v4; // bl
  int v5; // edx
  int16_t v6; // dx
  int16_t j; // bx
  int16_t v8; // ax
  int v9; // eax
  int16_t v10; // [esp+0h] [ebp-54h]
  _BYTE v11[72]; // [esp+4h] [ebp-50h] BYREF
  int v12; // [esp+4Ch] [ebp-8h]
  int v13; // [esp+50h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_54 (word ptr): read as a word */
  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  // PORT (vlna 84): `v10` ([ebp-54h]) je SPILLNUTE EAX, tedy `a1` - maximalni
  // pocet planet. asm: `enter 50h, 0 / push eax`, cteni pres
  // `movsx eax, [ebp+var_54]`. IDA z nej udelala neinicializovanou lokalku,
  // takze podminka `numPlanets_1999A2 - v13 >= v10` byla nesmyslna a `while` se
  // tocil donekonecna (zmereno hlidacem: TrimPlanets_8BC39 <- InitNewGame_12479).
  // POZOR: `LOWORD(a1) = numPlanets_1999A2` prepisuje `a1`, takze se musi ulozit
  // DRIV - v asm je `push eax` uplne prvni instrukce po `enter`.
  v10 = (int16_t)a1;
  LOWORD(a1) = numPlanets_1999A2;
  v12 = a1;
  v13 = sub_8BE4D();
  if ( numPlanets_1999A2 - (int16_t)v13 >= v10 )
  {
    memset(v11, 0, sizeof(v11));
    for ( i = 0; i < 8; ++i )
    {
      if ( i < numPlayers_199998 )
        v11[*(uint8_t *)((uint8_t*)planets_1930D4 + 17 * *(int16_t *)(3753 * i + (uint8_t*)players_197F98 + 41) + 2)] = 1;
    }
    if ( !IsMemPoolReady_110B5C() )
    {
      _wcpp_1_unwind_leave(
        0,
        1,
        "Colony Planets: %d  Max: %d  Planet Count: %d  Removing %d planets",
        numPlanets_1999A2 - (int16_t)v13,
        v10,
        numPlanets_1999A2,
        numPlanets_1999A2 - (int16_t)v13 - v10);
      DebugPause_6497C();
    }
    dword_19C2D0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 6120);
    qmemcpy((void *)dword_19C2D0, (void *)(uint8_t*)planets_1930D4, 0x17E8u);
    qmemcpy((_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 8136), (void *)stars_19306C, 0x1FC8u);
    while ( numPlanets_1999A2 - (int16_t)v13 >= v10 )
    {
      v2 = (int16_t)(Random_1247A0(numPlanets_1999A2) - 1);
      v3 = (int16_t *)(dword_19C2D0 + 17 * v2);
      v4 = *((_BYTE *)v3 + 2);
      if ( *v3 != -2 && !v11[v4] )
      {
        v5 = *(int16_t *)(stars_19306C + 113 * v4 + 2 * v2 + 74);
        if ( v5 > -1 && *(_BYTE *)(17 * v5 + dword_19C2D0 + 4) != 2 )
        {
          --numPlanets_1999A2;
          *v3 = -2;
        }
      }
    }
    sub_8BC03();
    v6 = 0;
    for ( j = 0; j < (int16_t)v12; ++j )
    {
      if ( *(int16_t *)(dword_19C2D0 + 17 * j) != -2 )
      {
        v8 = sub_8CEAC(j);
        if ( v8 != -1 )
          *(_WORD *)((uint8_t*)players_197F98 + 3753 * v8 + 41) = v6;
        _wcpp_1_unwind_leave(0, 10, "Moving planet %d to planet %d", j, v6);
        v9 = 17 * v6;
        qmemcpy((void *)(v9 + (uint8_t*)planets_1930D4), (void *)(dword_19C2D0 + 17 * j), 0x11u);
        *(_WORD *)(113 * *(uint8_t *)((uint8_t*)planets_1930D4 + v9 + 2)
                 + stars_19306C
                 + 2 * *(uint8_t *)((uint8_t*)planets_1930D4 + v9 + 3)
                 + 74) = v6++;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19C2D0: using guessed type int dword_19C2D0;


//----- (0008BE4D) --------------------------------------------------------
int sub_8BE4D()
{
  int v0; // esi
  int16_t i; // bx
  int16_t j; // cx

  v0 = 0;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    for ( j = 0; j < 5; ++j )
    {
      if ( *(int16_t *)(113 * i + stars_19306C + 2 * j + 74) > -1 && sub_79CD2(i, j) == 2 )
        ++v0;
    }
  }
  return v0;
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008BEAB) --------------------------------------------------------
/* vlna 89i: VRACI vybrany typ planety - asm konci `mov al, dl / jmp
   locret_8BBFC` a volajici `GeneratePlanetAttributes_8C5D7` dela `call PickPlanetPicture_8BEAB / mov dl, al /
   mov [ecx+eax+8], dl`. IDA navratovou hodnotu zahodila (funkce byla `void`)
   a v obou vetvich nize zahodila i vysledek `RandomWeightedIndexBytes_FE8DA`, ze ktereho se `dl`
   plni. Dusledkem bylo, ze planeta[+8] dostavala NEINICIALIZOVANOU lokalku
   (`variable 'v5' is possibly undefined` v GeneratePlanetAttributes_8C5D7).
   ZMERENO proti SAVE10.GAM: z 17 poli zaznamu planety sedelo 15, spatne byla
   prave +8 (max 222 misto 9) a od nej odvozene +11 (max 64 misto 3, pocita se
   jako `byte_17D81C[planeta[+8]]` v sub_8BFA3). Odtud slo cele rozbite
   hospodarstvi: farmaru 128 misto 4 a nulove jidlo kolonie. */
char PickPlanetPicture_8BEAB( int a1)
{
  char v2; // dl
  int v3; // edi
  int16_t v4; // ax
  int v5; // ebx
  int v6; // esi
  char v7; // dh
  int16_t v8; // cx
  char v9; // dh
  _BYTE v10[12]; // [esp+0h] [ebp-14h] BYREF
  int v11; // [esp+Ch] [ebp-8h]
  int16_t v12; // [esp+10h] [ebp-4h]

  v2 = -1;
  v3 = a1;
  v4 = 0;
  while ( byte_199F2F )
  {
    if ( (uint8_t)byte_199F2F <= 1u )
    {
      v5 = v4;
      v11 = 4 * v4;
      v6 = v11 + a1;
      goto LABEL_7;
    }
    if ( byte_199F2F != 2 )
      goto LABEL_11;
    v5 = v4;
    v11 = 4 * v4;
    v7 = byte_17D7CF[v11 + a1];
LABEL_10:
    v10[v5] = v7;
LABEL_11:
    if ( ++v4 >= 10 )
    {
      if ( byte_19C31A )
      {
        v8 = 0;
        v9 = 0;
        v12 = 0;
        do
        {
          if ( v10[v9] && byte_17D81C[v9] )
          {
            ++v8;
            v12 = v9;
          }
          ++v9;
        }
        while ( v9 < 10 );
        if ( v8 == 1 )
          v2 = v12;
      }
      if ( v2 == -1 )
      {
        /* vlna 89i: asm loc_8BF61/loc_8BF7B - obe vetve plni `dl` (= v2)
           z navratove hodnoty RandomWeightedIndexBytes_FE8DA; varianta s byte_19C31A opakuje,
           dokud `byte_17D81C[v2]` neni nenulove. */
        if ( byte_19C31A )
        {
          do
            v2 = (char)RandomWeightedIndexBytes_FE8DA((const uint8_t *)v10, 10);
          while ( !byte_17D81C[v2] );
        }
        else
        {
          v2 = (char)RandomWeightedIndexBytes_FE8DA((const uint8_t *)v10, 10);
        }
      }
      return v2;   /* vlna 89i: epilog vraci DL */
    }
  }
  v5 = v4;
  v6 = v3 + 4 * v4;
LABEL_7:
  v7 = byte_17D7A7[v6];
  goto LABEL_10;
}
// 199F2F: using guessed type char byte_199F2F;
// 19C31A: using guessed type char byte_19C31A;


//----- (0008BFA3) --------------------------------------------------------
char sub_8BFA3( int a1, int a2)
{
  int v3; // edx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  if ( IsNormalStar_792A9(a1) || *(_BYTE *)(113 * v3 + stars_19306C + 40) == 11 )
    return byte_17D81C[*(uint8_t *)(17 * a2 + (uint8_t*)planets_1930D4 + 8)];
  else
    return 0;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008BFE0) --------------------------------------------------------
char GetPlanetGravity_8BFE0( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 17 * a1 + (uint8_t*)planets_1930D4;
  if ( *(uint8_t *)(v1 + 10) >= 5u )
    return 0;
  else
    return gravityTable_17D72A[5 * *(uint8_t *)(v1 + 10) + *(uint8_t *)(v1 + 5)];
}
// 8BFFE: conditional instruction was optimized away because eax.4<100u
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008C01E) --------------------------------------------------------
char sub_8C01E( int a1, int a2)
{
  int v3; // edx

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  if ( IsNormalStar_792A9(a1) || *(_BYTE *)(113 * v3 + stars_19306C + 40) == 11 )
    return byte_17D7FC[*(uint8_t *)(17 * a2 + (uint8_t*)planets_1930D4 + 5)];
  else
    return 0;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008C05B) --------------------------------------------------------
char RollPlanetMinerals_8C05B( int a1)
{
  int16_t v2; // dx
  uint8_t v3; // al
  int16_t v4; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = Random_1247A0(0xAu);
  v3 = *(_BYTE *)(stars_19306C + 113 * a1 + 22);
  v4 = v2 - 1;
  if ( v3 > 5u )
    return -1;
  else
    return byte_17D6EE[6 * v4 + (char)v3];
}
// 19306C: using guessed type int stars_19306C;


//----- (0008C099) --------------------------------------------------------
void sub_8C099(int a1, unsigned int a2)
{
  int16_t v2; // si
  int v3; // ecx
  _WORD *v4; // eax
  int v5; // edx
  int v6 = 0; // ebx
  int i; // edx
  int16_t v8; // si
  int v9; // ebx
  int v10; // edx
  int v11; // ebx
  int v12; // eax
  int v13; // ebx
  int v14; // eax
  int v15; // eax
  int v16; // esi
  int16_t v17; // ax
  int v18; // eax
  _WORD *v19; // eax
  int v20 = 0; // eax
  _WORD *v21; // eax
  int16_t j; // si
  _WORD *v23; // eax
  _WORD *v24; // eax
  int16_t v25; // ax
  _WORD *v26; // eax
  int16_t k; // si
  int16_t v28; // ax
  int16_t v29; // ax
  _WORD v30[12]; // [esp+0h] [ebp-Eh]
  _WORD v31[12]; // [esp+18h] [ebp+Ah]
  _BYTE v32[12]; // [esp+30h] [ebp+22h] BYREF
  _WORD v33[4]; // [esp+3Ch] [ebp+2Eh]
  char v34[4]; // [esp+44h] [ebp+36h] BYREF
  _DWORD *v35; // [esp+48h] [ebp+3Ah]
  _DWORD *v36; // [esp+4Ch] [ebp+3Eh]
  int v37; // [esp+50h] [ebp+42h]
  int v38; // [esp+54h] [ebp+46h]
  _DWORD *v39; // [esp+58h] [ebp+4Ah]
  unsigned int v40; // [esp+5Ch] [ebp+4Eh]
  int v41; // [esp+60h] [ebp+52h] BYREF
  int v42; // [esp+64h] [ebp+56h]
  int v43; // [esp+68h] [ebp+5Ah]
  int v44; // [esp+6Ch] [ebp+5Eh]
  int v45; // [esp+70h] [ebp+62h]
  int v46; // [esp+74h] [ebp+66h]
  int v47; // [esp+78h] [ebp+6Ah]
  int v48; // [esp+7Ch] [ebp+6Eh]
  int v49; // [esp+80h] [ebp+72h]
  int v50; // [esp+84h] [ebp+76h]
  int v51; // [esp+88h] [ebp+7Ah]
  char v52; // [esp+8Ch] [ebp+7Eh]

  v45 = 20;
  v41 = 0;
  // PORT (vlna 81): `loc_1D4BC` NENI navesti, ale KONSTANTA - asm ma
  // `mov edx, (offset loc_1D4BC+4)`, tedy prosté 0x1D4C0 = 120000 (velikost
  // bufferu hvezdne mapy). V portu se misto toho pouzila ADRESA zaslepky,
  // takze `AllocateNextBlock_110D3C` dostal nesmyslnou velikost, alokace selhala a hra
  // spadla v uklidovem retezu (zmereno: sub_8C099 -> AllocateNextBlock_110D3C ->
  // AbortBlockTooSmall_110F3A -> ShutdownSystems_113DBD). Trida chyby je v prirucce jako
  // "Konstanta jako navesti".
  MarkBlock_1112EC(mainPool_192ED4, 120000);
  v43 = 0;
  v39 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 120000);
  v2 = 6;
  v36 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40000);
  v3 = 0;
  v35 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 20000);
  ServiceAudioTick_FE8BE((int)v35, 20000, a1, (int16_t *)a2);
  do
  {
    HIWORD(v6) = HIWORD(dword_192EF0);
    v4 = LbxReload_126AFD((int)aStarbgLbx_0, v2, dword_192EF0);
    v5 = (int16_t)v3;
    LOWORD(v6) = *v4;
    v31[(int16_t)v3] = *v4;
    v2 += 4;
    ++v3;
    v30[v5] = v4[1];
  }
  while ( (int16_t)v3 < 12 );
  for ( i = 0; ; ++i )
  {
    LOWORD(v4) = (uint8_t)byte_199F0D;
    if ( (int16_t)i >= (uint8_t)byte_199F0D )
      break;
    ServiceAudioTick_FE8BE(0, i, v6, (int16_t *)a2);
    v6 = 0;
    do
    {
      v8 = Random_1247A0(0xCu) - 1;
      if ( !v32[v8] )
        a2 = 1;
      if ( (int16_t)++v6 > 240 )
        a2 = 1;
    }
    while ( !(_WORD)a2 );
    v33[(int16_t)i] = v8;
    ServiceAudioTick_FE8BE((int16_t)i, i, v6, (int16_t *)a2);
  }
  v9 = v45;
  v10 = ScaleToMapScale_7926C(165);
  v48 = v10 + v9;
  v11 = v45;
  v12 = ScaleToMapScale_7926C(130);
  v49 = v12 + v11;
  v13 = 400 - v12;
  v14 = 506 - v10;
  v47 = v13;
  v51 = 506 - v10;
  while ( 1 )
  {
    ++v43;
    ServiceAudioTick_FE8BE(0, v10, v13, (int16_t *)a2);
    if ( (int16_t)v43 > 100 )
      break;
    memset(v32, 0, sizeof(v32));
    memset(v34, -1, sizeof(v34));
    memset(v39, 0, 120000);
    memset(v36, 0, 40000);
    v15 = memset(v35, 0, 20000);
    ServiceAudioTick_FE8BE(v15, 0, 20000, (int16_t *)a2);
    v40 = Random_1247A0((int16_t)(506 - v31[0]));
    a2 = Random_1247A0((int16_t)(400 - v30[0]));
    v16 = (int16_t)v40;
    *(_BYTE *)(dword_193068 + 4) = v33[0];
    /* vlna 89k: asm `mov eax, esi / call ScaleFromMapScale_7927F / mov edx, eax /
       mov [dword_18B068], dx` a pak totez pro `di` do +2 - navratove hodnoty
       IDA zahodila a nechala v17/v18 neinicializovane */
    v17 = ScaleFromMapScale_7927F(v16);
    *(_WORD *)dword_193068 = v17;
    v10 = (int16_t)a2;
    v18 = ScaleFromMapScale_7927F(v10);
    v13 = v18;
    v19 = (_WORD *)dword_193068;
    *(_WORD *)(dword_193068 + 2) = v13;
    if ( (uint8_t)byte_199F0D <= 1u )
      goto LABEL_40;
    v37 = ((int16_t)v45 + (int16_t)v48) * ((int16_t)v45 + (int16_t)v48);
    v38 = ((int16_t)v45 + (int16_t)v49) * ((int16_t)v45 + (int16_t)v49) + v37;
    v13 = 10;
    v41 = 0;
    LOWORD(v20) = sub_8E341(v16, (int16_t)a2, 10, 10, v51, v47, v38, (int)v39, (int16_t *)&v41, 30000);
    ServiceAudioTick_FE8BE(0, (int16_t)a2, 10, (int16_t *)a2);
    LOWORD(v14) = (uint8_t)byte_199F0D;
    if ( (uint8_t)byte_199F0D <= (int16_t)v41 )
    {
      v10 = (int)v36;
      v46 = 1;
      v50 = 0;
      *(_WORD *)v36 = v40;
      v21 = v35;
      *(_WORD *)(v10 + 2) = a2;
      v44 = 0;
      *v21 = 1;
      ServiceAudioTick_FE8BE((int)v21, v10, 10, (int16_t *)a2);
      while ( (int16_t)v44 < (int16_t)v41 && !(_WORD)v50 )
      {
        v52 = 1;
        for ( j = 0; j < (int16_t)v46 && !(_WORD)v50 && v52; ++j )
        {
          v23 = &v39[(int16_t)v44];
          LOWORD(v10) = *v23;
          LOWORD(a2) = v23[1];
          v24 = &v36[j];
          v42 = v10;
          LOWORD(v10) = *v24;
          v25 = v24[1];
          if ( (_WORD)v10 != (_WORD)v42 || (_WORD)a2 != v25 )
          {
            v13 = (int16_t)v10;
            v10 = (int16_t)a2;
            if ( sub_7B0FB(v42, a2, v13, v25) < v38 )
              v52 = 0;
          }
        }
        if ( v52 )
        {
          a2 = (unsigned int)&v36[(int16_t)v46];
          v26 = (_WORD *)v35 + (int16_t)v46++;
          qmemcpy((void *)a2, &v39[(int16_t)v44], 4u);
          *v26 = 1;
          if ( (int16_t)v46 >= 10000 )
            v50 = 1;
        }
        ++v44;
      }
      ServiceAudioTick_FE8BE(v44, v10, v13, (int16_t *)a2);
      LOWORD(v19) = (uint8_t)byte_199F0D;
      if ( (uint8_t)byte_199F0D <= (int16_t)v46 )
      {
        for ( k = 0; ; ++k )
        {
          LOWORD(v19) = (uint8_t)byte_199F0D;
          if ( k >= (uint8_t)byte_199F0D )
            break;
          v13 = 5 * k;
          a2 = (int16_t)RandomWeightedIndex_FE92D((const uint16_t *)v35, v46);
          *(_BYTE *)(dword_193068 + v13 + 4) = v33[k];
          /* vlna 89k: asm `mov edx, edi / shl edx, 2 / add edx, [var_44] /
             movsx eax, word ptr [edx] / call ScaleFromMapScale_7927F` - souradnice se berou
             z vybraneho kandidata (v36) a navratova hodnota jde do zaznamu */
          v28 = ScaleFromMapScale_7927F(*(int16_t *)((char *)v36 + 4 * (int16_t)a2));
          *(_WORD *)(v13 + dword_193068) = v28;
          v29 = ScaleFromMapScale_7927F(*(int16_t *)((char *)v36 + 4 * (int16_t)a2 + 2));
          v10 = dword_193068;
          *(_WORD *)(dword_193068 + v13 + 2) = v29;
          v19 = (_WORD *)v35 + a2;
          *v19 = 0;
        }
LABEL_40:
        ServiceAudioTick_FE8BE(0, v10, v13, (int16_t *)a2);
        ReleaseBlock_1113CC(mainPool_192ED4, v10);
        LoadStarBackgrounds_8DA07(v10, v13, (int16_t *)a2);
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFD je epilog funkce */
      }
      ServiceAudioTick_FE8BE(0, v10, v13, (int16_t *)a2);
      v13 = 20;
      v14 = (int16_t)v43 / 20;
      v10 = (int16_t)v43 % 20;
      if ( v10 )
        continue;
    }
    v45 -= 10;
  }
  byte_199F0D = 1;
  goto LABEL_40;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 192EF0: using guessed type int dword_192EF0;
// 193068: using guessed type int dword_193068;
// 199F0D: using guessed type char byte_199F0D;


//----- (0008C4D3) --------------------------------------------------------
char sub_8C4D3( int a1)
{
  unsigned int v1; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  byte_199F0D = 0;
  if ( dword_192EF0 )
  {
    switch ( a1 )
    {
      case 0:
        LOBYTE(a1) = Random_1247A0(2u) - 1;
        goto LABEL_6;
      case 1:
        v1 = 2;
        goto LABEL_5;
      case 2:
        v1 = 3;
LABEL_5:
        LOBYTE(a1) = Random_1247A0(v1);
        goto LABEL_6;
      case 3:
        LOBYTE(a1) = Random_1247A0(3u) + 1;
LABEL_6:
        byte_199F0D = a1;
        break;
      default:
        return a1;
    }
  }
  return a1;
}
// 192EF0: using guessed type int dword_192EF0;
// 199F0D: using guessed type char byte_199F0D;


//----- (0008C527) --------------------------------------------------------
char RollStarPlanetCount_8C527( int a1)
{
  int16_t v2; // cx
  int v3; // eax
  char v4; // dl
  int16_t v5; // cx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = Random_1247A0(0xAu);
  v3 = 113 * a1 + stars_19306C;
  v4 = 0;
  v5 = v2 - 1;
  if ( *(_BYTE *)(v3 + 22) < 6u )
    return byte_17D680[6 * v5 + *(uint8_t *)(v3 + 22)];
  return v4;
}
// 19306C: using guessed type int stars_19306C;


//----- (0008C567) --------------------------------------------------------
// PORT (vlna 83): funkce VRACI vybrany slot satelitu - asm konci
// `mov al, cl / jmp locret_8BBFC`, kde `cl` je vysledek `RandomWeightedIndexBytes_FE8DA`.
// IDA ji prohlasila za `void` a index zahodila, takze volajici `AddRandomPlanet_8E280`
// zapisoval planetu na neinicializovany index a pole satelitu zustalo
// prazdne -> hra skoncila hlaskou "Found no satellites after 3_MIN
// enforcement".
char PickPlanetOrbit_8C567( int a1)
{
  int v1; // eax
  int v2; // edx
  int v3; // ebx
  char v4; // bl
  _DWORD v6[3]; // [esp+4h] [ebp-18h]
  int16_t v7; // [esp+10h] [ebp-Ch]
  char v8; // [esp+12h] [ebp-Ah]
  _BYTE v9[8]; // [esp+14h] [ebp-8h] BYREF

  // PORT (vlna 84): asm kopiruje 15 BAJTU z tabulky `byte_8BB39` v kodovem
  // segmentu (`mov esi, offset byte_8BB39 / movsd movsd movsd movsw movsb`).
  // Jsou to vahy orbit: pro kazdy z 5 slotu tri hodnoty podle stari galaxie
  // (`galaxyAge_199CB3`), index `3 * slot + stari`.
  // IDA z prvnich osmi bajtu udelala dve konstanty (0x120A1419, 0x14111614),
  // ale zbylych sedm nahradila vyrazy nad `dword_8BB3C` - a to je NAVESTI,
  // ne data. V portu z toho vyslo smeti, casto same nuly; `RandomWeightedIndexBytes_FE8DA` pak
  // vracela -1, `*(int16_t *)(... 2*(-1) + 74)` cetlo jine pole nez -1,
  // priznak `v4` zustal 0 a `while (1)` se tocil DONEKONECNA.
  // Zmereno hlidacem (REORION2_WATCHDOG): zasobnik
  // PickPlanetOrbit_8C567 -> AddRandomPlanet_8E280 -> sub_8DAE8 -> InitNewGame_12479.
  // Bajty vytazene z Debug/diss/Orion2.exe.lst (0x8BB39..0x8BB47).
  static const uint8_t orbitW[15] = {
    0x19, 0x14, 0x0A,
    0x12, 0x14, 0x16,
    0x11, 0x14, 0x1E,
    0x0F, 0x14, 0x21,
    0x19, 0x14, 0x05
  };
  v1 = 0;
  do
  {
    v2 = (int16_t)v1;
    v3 = 3 * (int16_t)v1++ + (uint8_t)galaxyAge_199CB3;
    v9[v2] = orbitW[v3];
  }
  while ( (int16_t)v1 < 5 );
  v4 = 0;
  while ( 1 )
  {
    // vlna 83: index ze `RandomWeightedIndexBytes_FE8DA` se v asm drzi v ECX a na konci se vraci
    // (`mov al, cl`); dekompilat ho zahazoval.
    char slot = (char)RandomWeightedIndexBytes_FE8DA((const uint8_t *)v9, 5);
    if ( *(int16_t *)(stars_19306C + 113 * a1 + 2 * (int16_t)slot + 74) == -1 )
      v4 = 1;
    if ( v4 )
      return slot;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog */
  }
}
// 8BB3C: using guessed type int[3];
// 19306C: using guessed type int stars_19306C;
// 199CB3: using guessed type char galaxyAge_199CB3;


//----- (0008C5D7) --------------------------------------------------------
int GeneratePlanetAttributes_8C5D7( int a1)
{
  int16_t v1; // cx
  int16_t v2; // bx
  char v3; // al
  int16_t v4; // ax
  char v5; // al
  char v6; // al
  int16_t v7; // dx
  int16_t v9; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  *(_BYTE *)(17 * numPlanets_1999A2 + (uint8_t*)planets_1930D4 + 2) = a1;
  *(_BYTE *)((uint8_t*)planets_1930D4 + 17 * numPlanets_1999A2 + 5) = RollPlanetSize_8C7D1();
  v2 = v1;
  v3 = RollPlanetMinerals_8C05B(v1);
  *(_BYTE *)((uint8_t*)planets_1930D4 + 17 * numPlanets_1999A2 + 10) = v3;
  GetClimateMineralModifier_8CD02(v3);
  LOBYTE(v1) = GetPlanetGravity_8BFE0(numPlanets_1999A2);
  v4 = numPlanets_1999A2;
  *(_BYTE *)(17 * numPlanets_1999A2 + (uint8_t*)planets_1930D4 + 6) = v1;
  v9 = RollPlanetClimate_8CD55(v4);
  *(_BYTE *)(17 * numPlanets_1999A2 + (uint8_t*)planets_1930D4 + 7) = v9;
  v5 = PickPlanetPicture_8BEAB(v9);   /* vlna 89i: asm `call PickPlanetPicture_8BEAB / mov dl, al` */
  *(_BYTE *)((uint8_t*)planets_1930D4 + 17 * numPlanets_1999A2 + 8) = v5;
  v6 = Random_1247A0(3u);
  v7 = numPlanets_1999A2;
  *(_BYTE *)(17 * numPlanets_1999A2 + (uint8_t*)planets_1930D4 + 9) = v6 - 1;
  return sub_8C6C0(v2, v7);
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0008C6C0) --------------------------------------------------------
int sub_8C6C0( int a1, int a2)
{
  int v2; // esi
  char v4; // dl
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 17 * a2;
  *(_BYTE *)(v2 + (uint8_t*)planets_1930D4 + 13) = sub_8C01E(a1, a2);
  v4 = sub_8BFA3(a1, a2);
  result = (uint8_t*)planets_1930D4;
  *(_WORD *)(v2 + (uint8_t*)planets_1930D4) = -1;
  *(_BYTE *)(v2 + result + 11) = v4;
  return result;
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008C6FE) --------------------------------------------------------
int16_t RollOrbitContents_8C6FE( int a1, unsigned int a2)
{
  char v4; // dl
  _BOOL1 i; // al
  char v6; // bl
  char v7; // al
  int v8; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = 0;
  for ( i = 0; !i; i = v4 != 2 || a2 )
  {
    v6 = Random_1247A0(0xAu) - 1;
    word_19C2EE = v6;
    v4 = byte_17D6BC[5 * v6 + a2];
    if ( v4 == 4 )
    {
      v7 = Random_1247A0(0x64u);
      if ( v6 != 1 || v7 >= 11 || a2 )
      {
        v4 = 1;
      }
      else
      {
        v8 = 113 * a1 + stars_19306C;
        word_19C2F2 = 1;
        if ( *(_BYTE *)(v8 + 22) )
          v4 = *(_BYTE *)(v8 + 22) + 4;
        else
          v4 = 5;
      }
    }
  }
  if ( !v4 )
  {
    _wcpp_1_unwind_leave(
      0,
      15,
      "Star %d, orbit %d, has a 0 sat type.  Roll: %d  Table: %d",
      a1,
      a2,
      word_19C2EE,
      (uint8_t)byte_17D6BC[5 * word_19C2EE + a2]);
    DebugPause_6497C();
  }
  return v4;
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 19C2EE: using guessed type int16_t word_19C2EE;
// 19C2F2: using guessed type int16_t word_19C2F2;


//----- (0008C7D1) --------------------------------------------------------
char RollPlanetSize_8C7D1()
{
  char v0; // bl
  int16_t v1; // cx
  int16_t i; // ax

  v0 = -1;
  v1 = Random_1247A0(0xAu);
  for ( i = 0; i < 5; ++i )
  {
    if ( v1 <= (uint8_t)byte_17D7F7[i] )
      return i;
  }
  return v0;
}


//----- (0008C807) --------------------------------------------------------
int RollStarColor_8C807( int a1)
{
  int v2; // edx
  int v3; // eax
  char v4; // bl
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    v3 = (int16_t)v2;
    v4 = byte_17D83E[3 * (int16_t)v2++ + a1];
    v6[v3] = v4;
  }
  while ( (int16_t)v2 < 7 );
  return RandomWeightedIndexBytes_FE8DA((const uint8_t *)v6, 7);
}


//----- (0008C840) --------------------------------------------------------
char sub_8C840( int a1, _WORD *a2, _BYTE *a3, int a4, int a5)
{
  char v7; // ch
  int v8; // ebx
  int v9; // eax
  _BYTE *v10; // eax
  int v11; // eax
  int v12; // edx
  int16_t i; // ax
  int v14 = 0; // eax
  int v15; // edx
  int v16; // ebx
  int v17; // edx
  char v18; // ch
  int v19; // edx
  int v20; // edx
  char v21; // bl
  _WORD v23[12]; // [esp+0h] [ebp-5Ch] BYREF
  _BYTE v24[12]; // [esp+18h] [ebp-44h] BYREF
  _BYTE v25[12]; // [esp+24h] [ebp-38h] BYREF
  _WORD v26[6]; // [esp+30h] [ebp-2Ch] BYREF
  _WORD *v27; // [esp+3Ch] [ebp-20h]
  int v28; // [esp+40h] [ebp-1Ch]
  int v29; // [esp+44h] [ebp-18h]
  int v30; // [esp+48h] [ebp-14h]
  int v31; // [esp+4Ch] [ebp-10h]
  char v32; // [esp+50h] [ebp-Ch]
  char v33; // [esp+54h] [ebp-8h]
  char v34; // [esp+58h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v27 = a2;
  v34 = a4;
  v30 = 0;
  v31 = 0;
  memset(v26, 0, 10);
  v7 = 0;
  v33 = 0;
  memset(v25, 0, 10);
  v32 = 0;
  memset(v24, 0, 10);
  v8 = (uint8_t*)planets_1930D4;
  do
  {
    v9 = stars_19306C + 113 * a1;
    LOWORD(v9) = *(_WORD *)(2 * (int16_t)v31 + v9 + 74);
    v29 = v9;
    if ( (int16_t)v9 > -1 )
    {
      v10 = (_BYTE *)(v8 + 17 * (int16_t)v9);
      if ( v10[4] == 3 && !v10[15] )
      {
        v26[(int16_t)v31] = 1;
        if ( v10[8] == 3 || v10[8] == 7 || v10[8] == 4 || v10[8] == 5 || v10[8] == 6 || v10[8] == 8 || v10[8] == 9 )
        {
          v28 = 17 * (int16_t)v29;
          v11 = 2 * (int16_t)v31;
          v12 = v28 + (uint8_t*)planets_1930D4;
          *(_WORD *)&v24[v11] = 1;
          v32 = 1;
          if ( *(_BYTE *)(v12 + 5) >= 2u )
          {
            v33 = 1;
            *(_WORD *)&v25[v11] = 1;
          }
        }
      }
    }
    ++v31;
  }
  while ( (int16_t)v31 < 5 );
  v23[0] = 0;
  for ( i = 1; i < 12; ++i )
  {
    if ( ((a5 >> i) & 1) != 0
      || i == 8 && (v28 = mapZoom_19999E, (uint8_t)byte_182244 > mapZoom_19999E + 2)
      || (i == 7 || i == 6) && !v33
      || i == 10 && !v32
      || i == 9 && !byte_19A006 )
    {
      v23[i] = 0;
    }
    else
    {
      v23[i] = (uint8_t)byte_17D832[i];
    }
  }
  do
  {
    LOBYTE(v14) = sub_F4D24((int)v23, 12);   /* 1.50 8C9E6: call sub_F4D24 - the 1.40 source already has it */
    *a3 = v14;
    if ( (uint8_t)v14 < 6u )
    {
      if ( (uint8_t)v14 < 2u )
      {
        if ( (_BYTE)v14 == 1 )
        {
          if ( v34 )
          {
            LOBYTE(v14) = byte_182245;
            if ( (uint8_t)byte_182245 < 4 * (uint8_t)galaxySize_199CB2 + 4 )
            {
              LOBYTE(v14) = (_BYTE)v27;
              v7 = 1;
              *v27 = 1;
              ++byte_182245;
            }
          }
        }
      }
      else
      {
        if ( (uint8_t)v14 <= 3u )
        {
LABEL_44:
          if ( v34 )
          {
            v14 = 113 * a1 + stars_19306C;
            *(_BYTE *)(v14 + 40) = *a3;
          }
          goto LABEL_56;
        }
        LOWORD(v14) = RandomWeightedIndex_FE92D((const uint16_t *)v26, 5);
        v15 = (int16_t)v14;
        if ( (int16_t)v14 > -1 )
        {
          if ( v34 )
          {
            v14 = 113 * a1 + stars_19306C;
            v16 = 17 * *(int16_t *)(v14 + 2 * v15 + 74);
            v17 = (uint8_t*)planets_1930D4;
            goto LABEL_49;
          }
LABEL_56:
          v7 = 1;
        }
      }
    }
    else
    {
      if ( (uint8_t)v14 <= 7u )
      {
        LOWORD(v14) = RandomWeightedIndex_FE92D((const uint16_t *)v25, 5);
        v19 = (int16_t)v14;
        if ( (int16_t)v14 <= -1 )
          goto LABEL_57;
        if ( !v34 )
          goto LABEL_56;
        v14 = stars_19306C + 113 * a1;
        v17 = 17 * *(int16_t *)(v14 + 2 * v19 + 74);
        v16 = (uint8_t*)planets_1930D4;
LABEL_49:
        v18 = *a3;
        *(_BYTE *)(v17 + v16 + 15) = *a3;
        *(_BYTE *)(v14 + 40) = v18;
        goto LABEL_56;
      }
      if ( (uint8_t)v14 < 9u )
      {
        ++byte_182244;
        if ( v34 )
          *(_BYTE *)(113 * a1 + stars_19306C + 40) = v14;
        goto LABEL_56;
      }
      if ( (uint8_t)v14 <= 9u )
        goto LABEL_44;
      if ( (_BYTE)v14 == 10 )
      {
        LOWORD(v14) = RandomWeightedIndex_FE92D((const uint16_t *)v24, 5);
        v20 = (int16_t)v14;
        if ( (int16_t)v14 > -1 )
        {
          if ( v34 )
          {
            v14 = stars_19306C + 113 * a1;
            v21 = *a3;
            *(_BYTE *)((uint8_t*)planets_1930D4 + 17 * *(int16_t *)(v14 + 2 * v20 + 74) + 15) = *a3;
            *(_BYTE *)(v14 + 40) = v21;
          }
          goto LABEL_56;
        }
      }
    }
LABEL_57:
    if ( (int16_t)++v30 > 100 )
    {
      v7 = 1;
      *a3 = 0;
    }
  }
  while ( !v7 );
  return v14;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182244: using guessed type char byte_182244;
// 182245: using guessed type char byte_182245;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999E: using guessed type int16_t mapZoom_19999E;
// 199CB2: using guessed type char galaxySize_199CB2;
// 19A006: using guessed type char byte_19A006;


//----- (0008CB93) --------------------------------------------------------
int sub_8CB93( int a1, _WORD *a2, int a3)
{
  int16_t v4; // dx
  int result; // eax
  _BYTE v6[4]; // [esp+0h] [ebp-4h] BYREF

  v6[0] = 0;
  if ( (int16_t)Random_1247A0(0x64u) > (uint8_t)byte_17D826 )
    sub_F4D39(a1, a2, v6, 1, 0);   /* 1.50 8CBCC: call sub_F4D39 - the 1.40 source already has it */
  else
    v6[0] = 0;
  if ( (uint8_t)difficulty_199CB0 < 3u )
    goto LABEL_7;
  if ( (uint8_t)difficulty_199CB0 <= 3u )
  {
    v4 = 8;
  }
  else
  {
    if ( difficulty_199CB0 != 4 )
    {
LABEL_7:
      v4 = 5;
      goto LABEL_10;
    }
    v4 = 12;
  }
LABEL_10:
  if ( (int)(Random_1247A0(0x64u) - 1) < v4 )
    ++byte_19C319;
  result = v6[0];
  ++*(_BYTE *)(a3 + v6[0]);
  return result;
}
// 17D826: using guessed type char byte_17D826;
// 199CB0: using guessed type char difficulty_199CB0;
// 19C319: using guessed type char byte_19C319;


//----- (0008CC15) --------------------------------------------------------
int16_t sub_8CC15()
{
  int16_t i; // ax
  int v1; // edx
  int16_t j; // bx
  int v3; // esi
  unsigned int v4; // eax
  unsigned int v5; // edx
  int16_t result; // ax
  _BYTE v7[72]; // [esp+0h] [ebp-50h] BYREF
  int v8; // [esp+48h] [ebp-8h]
  int v9; // [esp+4Ch] [ebp-4h]

  memset(v7, 0, sizeof(v7));
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = *(uint8_t *)(17 * *(int16_t *)(3753 * i + (uint8_t*)players_197F98 + 41) + (uint8_t*)planets_1930D4 + 2);
    v7[v1] = 1;
  }
  for ( j = 0; ; ++j )
  {
    result = (uint8_t)byte_182245;
    if ( j >= (uint8_t)byte_182245 )
      break;
    v9 = -1;
    v3 = 0;
    do
    {
      v4 = Random_1247A0(numStars_19999A - 1);
      v5 = v4;
      if ( (_WORD)v4 )
      {
        if ( !v7[(int16_t)v4] )
        {
          v8 = 113 * (int16_t)v4;
          if ( !*(_BYTE *)(v8 + stars_19306C + 40)
            && !sub_79001(v4)
            && *(_BYTE *)(v8 + stars_19306C + 22) != 6
            && *(char *)(v8 + stars_19306C + 41) == -1 )
          {
            v9 = v5;
          }
        }
      }
      ++v3;
    }
    while ( (int16_t)v3 <= 200 && (int16_t)v9 == -1 );
    if ( (int16_t)v9 != -1 )
      sub_8D6D6(v9, (int)v7);
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182245: using guessed type char byte_182245;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008CD02) --------------------------------------------------------
char GetClimateMineralModifier_8CD02( int a1)
{
  char v1; // dl

  v1 = 0;
  if ( a1 > -1 && a1 < 5 )
  {
    v1 = mineralModTable_17D817[a1];
    if ( v1 > 0 )
      _wcpp_1_unwind_leave(0, 0, "------CLIMATE modifier is %d  Planet: %d  Mineral: %d", v1, numPlanets_1999A2, a1);
  }
  return v1;
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1999A2: using guessed type int16_t numPlanets_1999A2;


//----- (0008CD55) --------------------------------------------------------
int16_t RollPlanetClimate_8CD55( int a1)
{
  int v1; // ebx
  int16_t v2; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 17 * a1;
  v2 = *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 3);
  if ( word_19C2F2 == 1 )
  {
    v2 -= 2;
    if ( v2 < 0 )
      return 0;
  }
  if ( *(uint8_t *)(stars_19306C + 113 * *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 2) + 22) >= 6u )
    return 0;
  else
    return (uint8_t)byte_17D761[5
                                      * *(uint8_t *)(stars_19306C
                                                           + 113 * *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 2)
                                                           + 22)
                                      + v2];
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19C2F2: using guessed type int16_t word_19C2F2;


//----- (0008CDA9) --------------------------------------------------------
int16_t sub_8CDA9( int a1)
{
  int16_t v2; // dx
  int16_t i; // ax
  int v4; // ebx
  _WORD v6[6]; // [esp+0h] [ebp-Ch] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  memset(v6, 0, 10);
  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    if ( *(int16_t *)(stars_19306C + 113 * a1 + 2 * i + 74) != -1 )
    {
      v4 = v2++;
      v6[v4] = i;
    }
  }
  if ( v2 > 0 )
    return v6[(int16_t)(Random_1247A0(v2) - 1)];
  else
    return -1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;


//----- (0008CE12) --------------------------------------------------------
int sub_8CE12( int a1)
{
  int16_t v2; // bx
  int16_t i; // dx
  int v4; // eax
  int v5; // eax
  int v6; // eax
  _WORD v8[6]; // [esp+0h] [ebp-Ch] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  memset(v8, 0, 10);
  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v4 = *(int16_t *)(113 * a1 + stars_19306C + 2 * i + 74);
    if ( v4 != -1 )
    {
      v5 = 17 * v4 + (uint8_t*)planets_1930D4;
      if ( *(_BYTE *)(v5 + 4) == 3
        && (*(_BYTE *)(v5 + 8) == 3
         || *(_BYTE *)(v5 + 8) == 7
         || *(_BYTE *)(v5 + 8) == 4
         || *(_BYTE *)(v5 + 8) == 5
         || *(_BYTE *)(v5 + 8) == 6
         || *(_BYTE *)(v5 + 8) == 8
         || *(_BYTE *)(v5 + 8) == 9) )
      {
        v6 = v2++;
        v8[v6] = i;
      }
    }
  }
  if ( v2 > 0 )
    return (int16_t)v8[(int16_t)(Random_1247A0(v2) - 1)];   /* wave 184: 8CEA7 jmp 8CE00 */
  return -1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0008CEAC) --------------------------------------------------------
int sub_8CEAC( int a1)
{
  int v2; // edx
  int16_t v3; // si
  int i; // eax

  v2 = -1;
  v3 = 0;
  for ( i = 0; (int16_t)i < numPlayers_199998 && !v3; ++i )
  {
    if ( a1 == *(_WORD *)(3753 * (int16_t)i + (uint8_t*)players_197F98 + 41) )
    {
      v3 = 1;
      v2 = i;
    }
  }
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0008CFFF) --------------------------------------------------------
// PORT (vlna 83): funkce VRACI priznak (0 = mapa hotova, 1 = nepovedlo se,
// zkus znovu). asm ma dva vystupy: `xor al, al / jmp locret_8CB8D` na konci
// smycky pres hvezdy a `mov al, 1 / jmp locret_8CB8D` po vycerpani 150
// pokusu. IDA obe slila do jednoho `JUMPOUT` a funkci prohlasila za `void`.
// Volajici `sub_8DAE8` dela `test al, al / jz ...` - bez navratove hodnoty
// testoval smeti a generovani vesmiru se tocilo donekonecna na obrazovce
// "Generating Universe ..." (zmereno: GenerateGalaxy_7B8CD se nikdy nezavolala).
char sub_8CFFF( int a1, int a2, int a3, int a4, int a5)
{
  int v5; // ebx
  int v6; // edx
  int16_t *v7; // edi
  int v8; // eax
  int16_t v9; // ax
  int v10; // ebx
  int v11; // eax
  int v12; // ebx
  int v13; // edx
  char v14; // al
  int v15; // eax
  char *v16; // edi
  unsigned int v17; // edi
  unsigned int v18; // edi
  unsigned int v19; // edx
  int v20; // esi
  int16_t v21; // cx
  int16_t v22; // cx
  int v23; // eax
  int16_t v24; // bx
  int16_t v25; // bx
  int16_t v26; // ax
  int16_t v27; // cx
  int v28 = 0; // eax
  int16_t v29; // cx
  int v30; // ebx
  int16_t v31; // ax
  int16_t v32; // ax
  int16_t *v33; // [esp-8h] [ebp-78h]
  int16_t v34; // [esp+0h] [ebp-70h]
  char v35; // [esp+3h] [ebp-6Dh] BYREF
  _BYTE v36[32]; // [esp+4h] [ebp-6Ch] BYREF
  _BYTE v37[8]; // [esp+24h] [ebp-4Ch] BYREF
  int16_t v38[4]; // [esp+2Ch] [ebp-44h] BYREF
  int v39; // [esp+34h] [ebp-3Ch]
  int v40; // [esp+38h] [ebp-38h]
  unsigned int v41; // [esp+3Ch] [ebp-34h]
  int v42; // [esp+40h] [ebp-30h]
  int v43; // [esp+44h] [ebp-2Ch]
  int v44; // [esp+48h] [ebp-28h]
  int v45; // [esp+4Ch] [ebp-24h]
  int v46; // [esp+50h] [ebp-20h]
  int v47; // [esp+54h] [ebp-1Ch]
  int v48; // [esp+58h] [ebp-18h]
  int v49; // [esp+5Ch] [ebp-14h]
  int i; // [esp+60h] [ebp-10h]
  char v51; // [esp+64h] [ebp-Ch]
  char v52; // [esp+68h] [ebp-8h]
  uint8_t v53; // [esp+6Ch] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v34 = a1;   /* wave 181: v34 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  // PORT (vlna 82): `v34` ([ebp-70h]) je SPILLNUTE EAX, tedy tyz `a1`.
  // asm: `enter 6Ch, 0 / push eax` -> ulozeny eax lezi presne na [ebp-70h],
  // a telo ho pak cte pri delenich `i % v34`, `i * v49 / v34`. IDA z nej
  // udelala neinicializovanou lokalku, takze `v34` bylo 0 a rozmistovani
  // hvezd padlo na deleni nulou (zmereno: SEH 0xC0000094 v sub_8CFFF+0x28c).
  // Stejny vzor jako u `sub_8DAE8` ve vlne 81.
  v34 = (int16_t)a1;
  v52 = a4;
  v48 = mapMaxX_199A0C / a1;
  v49 = mapMaxY_199A0A / a2;
  v45 = ScaleToMapScale_7926C(mapMaxX_199A0C);
  v47 = ScaleToMapScale_7926C(mapMaxY_199A0A);
  v5 = 124;
  qmemcpy(v38, BuildColorRamp_8E5C5(4u, 119, 121), sizeof(v38));
  v6 = 0;
  qmemcpy(v37, BuildColorRamp_8E5C5(4u, 119, 124), sizeof(v37));
  v7 = (int16_t *)v37;
  SetMapLabelFont_7A00A(0, 0, 0x7Cu);
  v8 = GetMapZoomIndex_79917();
  LOWORD(v8) = mapScale_199992;
  v53 = 0;
  if ( (uint16_t)mapScale_199992 < 0xFu )
  {
    if ( mapScale_199992 != 10 )
    {
LABEL_11:
      for ( i = 0; ; ++i )
      {
        if ( (int16_t)i >= numStars_19999A )
          return 0;   /* vlna 83: asm `xor al, al` - mapa hotova */
        word_19C2EC = i;
        ServiceAudioTick_FE8BE(i, v6, v5, v7);
        if ( dword_19C2CC == 1 )
        {
          SetFontStyle_120BB5(4, (int)v38);
          v33 = (int16_t *)dword_19C2E4;
          v9 = GetStringWidth_12066F((int)byte_19C2F4);
          v10 = (int16_t)(2 * numStars_19999A);
          v11 = sub_8EFE1(4u, &word_19C2F0, v10, v38, (int)v37, (640 - v9) / 2, 215, byte_19C2F4, v33, 0);
          TogglePagesWithAudio_1077D(v11, (int)&word_19C2F0, v10, v7);
        }
        v12 = (int16_t)i;
        v44 = (int16_t)i % v34 * (int16_t)v48;
        v13 = (int16_t)i * (int16_t)v49 % v34;
        v43 = (int16_t)i * (int16_t)v49 / v34;
        if ( v52 )
        {
          /* wave 184: 8D18E movsx eax, word [var_38] (a3) / call RollStarColor_8C807 / imul eax, ebx, 71h /
             mov [dword_18B06C+eax+16h], dl - IDA read an uninitialised v40 and a phantom sub_F4B41 */
          v14 = RollStarColor_8C807((int16_t)a3);
          if ( g_orion150 && (uint8_t)v14 == 6 && *(uint8_t *)(dseg + 0x3DA) == 0xFF )   /* 1.50 8D197: sub_F4B41 / loc_169148 */
            v14 = Hook150_1E41B8(6u) - 1;   /* 1.50 16914F: call sub_1E41B8 / dec al */
          *(_BYTE *)(stars_19306C + 113 * (int16_t)i + 22) = v14;
        }
        if ( a5 )
        {
          v12 = 113 * (int16_t)i;
          strcpy(
            (char *)(v12 + stars_19306C),
            (char *)(15 * *(int16_t *)(dword_19C2BC + 2 * (int16_t)i) + dword_19C2C0));
          SetMapLabelFont_7A00A(0, 0, v12);
          sprintf(v36, "(%s)", (char *)(v12 + stars_19306C));
          if ( strlen((char *)(v12 + stars_19306C)) < 7 )
          {
            v16 = (char *)v36 - 1;   /* vlna 124: cil je sousedni buffer v36, ne &v35 */
            do
              ++v16;
            while ( *v16 );
            strcpy(v16, aW);
          }
          v7 = (int16_t *)GetStringWidth_12066F((int)v36);
          if ( (uint8_t)byte_19C318 < 3u )
            goto LABEL_25;
          v17 = Random_1247A0(8u) + 32;
          v18 = Random_1247A0(8u) + v17;
        }
        else
        {
          v19 = Random_1247A0(8u) + 32;
          v18 = Random_1247A0(8u) + v19;
        }
        v7 = (int16_t *)(Random_1247A0(8u) + v18);
LABEL_25:
        SetMapLabelFont_7A00A(0, 0, v12);
        GetMapZoomIndex_79917();
        v20 = 0;
        do
        {
          do
          {
            do
            {
              v21 = v44;
              v22 = (int16_t)(Random_1247A0(2 * (int16_t)v48) + v21) % mapMaxX_199A0C;
              v23 = ScaleToMapScale_7926C(v22);
              v46 = v23;
            }
            while ( (int16_t)v23 < 24 );
          }
          while ( (int16_t)v23 > (int16_t)v45 - word_19996E / 2 );
          *(_WORD *)(113 * (int16_t)i + stars_19306C + 15) = v22;
          do
          {
            do
            {
              v24 = v43;
              v25 = (int16_t)(Random_1247A0(2 * (int16_t)v49) + v24) % mapMaxY_199A0A;
              v26 = ScaleToMapScale_7926C(v25);
            }
            while ( v26 < 22 );
          }
          while ( v26 > (int16_t)v47 - (word_199954 / 2 + v53) );
          v39 = (int16_t)i;
          v27 = v46;
          *(_WORD *)(stars_19306C + 113 * (int16_t)i + 17) = v25;
          v5 = (int16_t)v42;
          v6 = (int16_t)v7;
          LOBYTE(v28) = sub_8D43D(v39, (int16_t)v7, v42, v27);
          LOBYTE(v6) = v28;
          if ( (_BYTE)v28 == 1 && (int16_t)++v20 > 150 )
          {
            v51 = 0;
            v20 = 0;
            do
            {
              ServiceAudioTick_FE8BE(0, v6, v5, v7);
              v29 = Random_1247A0(0x189u) + 20;
              v41 = Random_1247A0(0x155u) + 20;
              v31 = ScaleFromMapScale_7927F((int16_t)v29);   /* wave 182: 0x8D3B8 */
              v39 = (int16_t)i;
              v30 = 113 * (int16_t)i;
              *(_WORD *)(v30 + stars_19306C + 15) = v31;
              v32 = ScaleFromMapScale_7927F((int16_t)v41);   /* wave 182: 0x8D3D7 */
              *(_WORD *)(v30 + stars_19306C + 17) = v32;
              v5 = (int16_t)v42;
              v6 = (int16_t)v7;
              LOBYTE(v28) = sub_8D43D(v39, (int16_t)v7, v42, v29);
              if ( (_BYTE)v28 )
              {
                if ( (int16_t)++v20 > 150 )
                  return 1;   /* vlna 83: asm `mov al, 1` - vycerpane pokusy */
              }
              else
              {
                v51 = 1;
              }
            }
            while ( !v51 );
            LOBYTE(v6) = 0;
          }
        }
        while ( (_BYTE)v6 == 1 );
      }
    }
  }
  else if ( (uint16_t)mapScale_199992 > 0xFu )
  {
    if ( (uint16_t)mapScale_199992 >= 0x14u )
    {
      if ( (uint16_t)mapScale_199992 <= 0x14u )
      {
        v42 = 36;
        v53 = 6;
      }
      else if ( mapScale_199992 == 30 )
      {
        v53 = 4;
        v42 = v8;
      }
    }
    goto LABEL_11;
  }
  v42 = 50;
  v53 = 8;
  goto LABEL_11;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 199954: using guessed type int16_t word_199954;
// 19996E: using guessed type int16_t word_19996E;
// 199992: using guessed type int16_t mapScale_199992;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 19C2BC: using guessed type int dword_19C2BC;
// 19C2C0: using guessed type int dword_19C2C0;
// 19C2CC: using guessed type int dword_19C2CC;
// 19C2E4: using guessed type int dword_19C2E4;
// 19C2EC: using guessed type int16_t word_19C2EC;
// 19C2F0: using guessed type int16_t word_19C2F0;
// 19C318: using guessed type char byte_19C318;


//----- (0008D43D) --------------------------------------------------------
char sub_8D43D( int a1, int a2, int a3, int a4)
{
  int16_t v5; // si
  int v6; // edx
  int v7; // ecx
  int v8; // ebx
  int v9; // ecx
  int v10; // ecx
  int v11; // eax
  _BOOL1 v12; // al
  _BOOL1 v13; // bl
  int v15; // [esp+8h] [ebp-28h]
  int v16; // [esp+Ch] [ebp-24h]
  int16_t v17; // [esp+10h] [ebp-20h]
  int16_t v18; // [esp+14h] [ebp-1Ch]
  char v22; // [esp+28h] [ebp-8h]

  v22 = 0;
  v18 = ScaleToMapScale_7926C(mapMaxX_199A0C);
  v5 = 0;
  ScaleToMapScale_7926C(mapMaxY_199A0A);
  while ( v5 < a1 && !v22 )
  {
    v6 = 113 * v5;
    v7 = (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v6 + stars_19306C + 15));
    v15 = 113 * a1;
    v8 = v7 - (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v15 + stars_19306C + 15));
    v9 = (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v6 + stars_19306C + 17));
    v10 = v9 - (int16_t)ScaleToMapScale_7926C(*(_WORD *)(v15 + stars_19306C + 17));
    if ( *(_BYTE *)(v6 + stars_19306C + 22) == 6 || *(_BYTE *)(v15 + stars_19306C + 22) == 6 )
    {
      v11 = CalcStarDistance_EBEB7(a1, v5);   /* wave 182: result was dropped */
      if ( v11 < 5 )
        v22 = 1;
    }
    else
    {
      v17 = ScaleToMapScale_7926C(60);
      v16 = v10 * v10 + v8 * v8;
      v12 = (int)abs32(v10) < a3 && (int)abs32(v8) < a2;
      v13 = (int)abs32(v10) < 15 && (int)abs32(v8) < v17;
      if ( v16 <= 800 || v12 || v13 || a4 + 2 * a2 / 3 > v18 )
      {
        word_19C204 += v16 <= 800;
        word_19C206 += v12;
        word_19C208 += v13;
        v22 = 1;
        word_19C20A += a4 + 2 * a2 / 3 > v18;
      }
    }
    ++v5;
  }
  return v22;
}
// 19306C: using guessed type int stars_19306C;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 19C204: using guessed type int16_t word_19C204;
// 19C206: using guessed type int16_t word_19C206;
// 19C208: using guessed type int16_t word_19C208;
// 19C20A: using guessed type int16_t word_19C20A;


//----- (0008D602) --------------------------------------------------------
void sub_8D602(int a1)
{
  int v2; // eax
  int v3; // ecx
  int16_t v4; // dx
  int16_t v5; // si
  int16_t v6; // di

  v2 = 0;
  do
  {
    *(_WORD *)(a1 + 2 * (int16_t)v2) = v2;
    ++v2;
  }
  while ( (int16_t)v2 < 829 );
  v3 = 0;
  while ( 1 )
  {
    v4 = Random_1247A0(0x33Du) - 1;
    v5 = Random_1247A0(0x33Du) - 1;
    if ( v4 != v5 )
    {
      v6 = *(_WORD *)(a1 + 2 * v4);
      *(_WORD *)(a1 + 2 * v4) = *(_WORD *)(a1 + 2 * v5);
      *(_WORD *)(a1 + 2 * v5) = v6;
    }
    if ( (int16_t)++v3 >= 829 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFD je epilog funkce */
  }
}


//----- (0008D65D) --------------------------------------------------------
void sub_8D65D()
{
  int16_t i; // dx
  int v1; // eax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = 113 * i + stars_19306C;
    if ( *(_BYTE *)(v1 + 22) == 6 )
      *(_BYTE *)(v1 + 51) = -1;
  }
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008D687) --------------------------------------------------------
void LoadNData_8D687(int a1)
{
  _DWORD *v0; // eax
  void *v1; // edi
  int v2; // [esp+0h] [ebp-8h]
  int v3; // [esp+4h] [ebp-4h]

  v2 = a1;   /* wave 184: spilled by `push eax` after enter */
  v3 = 0;
  do
  {
    v0 = LbxReloadNextRecords_126C37((int)aNdataLbx, 0, mainPool_192ED4, (int16_t)v3, 1u, 5);
    v1 = (void *)(5 * (int16_t)v3++ + v2);
    qmemcpy(v1, v0, 5u);
  }
  while ( (int16_t)v3 < 12 );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;


//----- (0008D6D6) --------------------------------------------------------
int sub_8D6D6( int a1, int a2)
{
  int16_t v2; // cx
  _BOOL2 v3; // di
  int16_t i; // bx
  unsigned int v5; // eax
  _BYTE *v6; // eax
  int v7; // eax
  int16_t v8; // si
  int16_t j; // bx
  _BOOL1 v10; // dl
  int16_t k; // si
  int16_t v12; // dx
  int16_t v13; // ax
  int v14; // edx
  int v15; // eax
  int16_t v16; // di
  int16_t v17; // si
  int16_t m; // bx
  int v19; // eax
  int v20; // edx
  int result; // eax
  _WORD v23[20]; // [esp+8h] [ebp-2Ch] BYREF
  int16_t v24; // [esp+30h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_30 (word ptr): read as a word */
  v24 = -1;
  memset(v23, -1, sizeof(v23));
  v2 = 0;
  v3 = 0;
  for ( i = 0; i < numStars_19999A && !v3; ++i )
  {
    v5 = CalcStarDistance_EBEB7(a1, i);   /* wave 182: result was dropped */
    if ( v5 > (unsigned int)(uint8_t)galaxySize_199CB2 + 3 && !*(_BYTE *)(i + a2) )
    {
      v6 = (_BYTE *)(stars_19306C + 113 * i);
      if ( (char)v6[41] == -1 && v6[22] != 6 && !v6[40] && i != a1 )
      {
        v7 = v2++;
        v23[v7] = i;
        v3 = v2 == 19;
      }
    }
  }
  if ( v2 > 0 )
  {
    v8 = 0;
    for ( j = 0; j < v2; ++j )
    {
      v10 = *(char *)(stars_19306C + 113 * (int16_t)v23[j] + 41) <= 0;   /* wave 184: 8D792 cmp byte, 0 / jle - signed (-1 passes) */
      if ( !sub_79BAE(v23[j]) )
        v10 = 0;
      if ( !v10 )
      {
        ++v8;
        v23[j] = -1;
      }
    }
    if ( v8 < v2 )
    {
      for ( k = 0; k < 5 * v2 / 3; ++k )
      {
        v12 = Random_1247A0(v2);
        v13 = Random_1247A0(v2);
        if ( v12 != v13 )
        {
          v14 = v12;
          if ( (int16_t)v23[v14] != -1 )
          {
            v15 = v13;
            if ( (int16_t)v23[v15] != -1 )
            {
              v16 = v23[v14];
              v23[v14] = v23[v15];
              v23[v15] = v16;
            }
          }
        }
      }
      v17 = 1;
      for ( m = 0; m < v2; ++m )
      {
        if ( (int16_t)v23[m] != -1 && Random_1247A0(v17) == 1 )
        {
          ++v17;
          v24 = v23[m];
        }
      }
    }
  }
  if ( v24 <= -1 )
  {
    result = 113 * a1;
    *(_BYTE *)(stars_19306C + result + 41) = g_orion150 ? -1 : 0;   /* 1.50 8D89A: 0FFh */
  }
  else if ( g_orion150 && *(uint8_t *)(dseg + 0x3D3) )   /* 1.50 8D871..8D877: loc_F4B56 - byte_1783D3: no link */
  {
    *(_BYTE *)(stars_19306C + 113 * v24 + 41) = -1;
    result = 113 * a1;
    *(_BYTE *)(stars_19306C + result + 41) = -1;
  }
  else
  {
    /* wave 184: 8D868..8D884 - the two stars are linked (wormhole) unconditionally;
       the `byte_1783D3` branch (both -1) is not in the asm */
    v19 = 113 * v24;
    v20 = stars_19306C;
    *(_BYTE *)(v19 + stars_19306C + 41) = a1;
    result = v20 + 113 * a1;
    *(_BYTE *)(result + 41) = v24;
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1783D3: using guessed type char byte_1783D3;
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 199CB2: using guessed type char galaxySize_199CB2;


//----- (0008D8A1) --------------------------------------------------------
void sub_8D8A1( int a1)
{
  int16_t v1; // bx
  int v2; // eax
  int16_t v3; // si
  _BOOL1 v4; // cl
  _BOOL1 v5; // al
  int16_t v6; // si
  char v7; // cl
  int v8; // eax
  int v10; // [esp+8h] [ebp-34h]
  int16_t v11; // [esp+10h] [ebp-2Ch]
  int16_t v12; // [esp+18h] [ebp-24h]
  _BOOL1 v13; // [esp+24h] [ebp-18h]
  _BOOL1 v14; // [esp+28h] [ebp-14h]
  _BOOL1 v15; // [esp+2Ch] [ebp-10h]
  _BOOL1 v16; // [esp+30h] [ebp-Ch]
  _BOOL1 v17; // [esp+34h] [ebp-8h]
  _BOOL1 v18; // [esp+38h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_3C (word ptr): read as a word */
  v10 = *(_DWORD *)&asc_8BB48[2];
  v1 = 0;
  v12 = SHIWORD(v10) / 2;
  while ( v1 < numStars_19999A )
  {
    v2 = 113 * v1 + stars_19306C;
    if ( *(_BYTE *)(v2 + 22) == 6 )
    {
      v3 = *(_WORD *)(v2 + 15);
      v11 = *(_WORD *)(v2 + 17);
      v18 = sub_EBA3A(v3, v11);
      v16 = sub_EBA3A(HIWORD(v10) + v3, v11);
      v13 = sub_EBA3A(v3, HIWORD(v10) + v11);
      v15 = sub_EBA3A(HIWORD(v10) + v3, HIWORD(v10) + v11);
      v17 = sub_EBA3A(v12 + v3, v11);
      v14 = sub_EBA3A(HIWORD(v10) + v3, v12 + v11);
      v4 = sub_EBA3A(v12 + v3, HIWORD(v10) + v11);
      v5 = sub_EBA3A(v3, v12 + v11);
      if ( v18 || v16 || v13 || v15 || v17 || v14 || v4 || v5 )
      {
        v6 = 0;
        do
        {
          v7 = RollStarColor_8C807(a1);
          v8 = stars_19306C + 113 * v1;
          *(_BYTE *)(v8 + 22) = v7;
          if ( v6 > 200 )
            *(_BYTE *)(v8 + 22) = 4;
          ++v6;
        }
        while ( !IsNormalStar_792A9(v1) );
        AddRandomPlanet_8E280(v1);
        *(_BYTE *)(stars_19306C + 113 * v1 + 51) = 0;
      }
    }
    ++v1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// 8BB48: using guessed type wchar_t asc_8BB48[3];
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008DA07) --------------------------------------------------------
void LoadStarBackgrounds_8DA07(int a1, int a2, int16_t *a3)
{
  int16_t j; // si
  int v4 = 0; // eax
  int16_t v5; // cx
  int v6; // [esp+0h] [ebp-10h]
  int v7; // [esp+4h] [ebp-Ch]
  int16_t i; // [esp+8h] [ebp-8h]
  char v9; // [esp+Ch] [ebp-4h]
  void *pSpr = 0;   /* vlna 85: skutecny ukazatel na sprite hvezdy */

  v9 = 1;
  for ( i = 0; ; ++i )
  {
    LOWORD(v4) = (uint8_t)byte_199F0D;
    if ( (uint8_t)byte_199F0D <= i )
      break;
    v7 = 0;
    for ( j = 0; j < 12; ++j )
    {
      ServiceAudioTick_FE8BE((uint16_t)v4, a1, a2, a3);
      v5 = 0;
      a3 = (int16_t *)(v7 + 6);
      do
      {
        ServiceAudioTick_FE8BE((uint16_t)v4, a1, a2, a3);
        a1 = i;
        a2 = dword_193068;
        LOWORD(v4) = *(char *)(dword_193068 + 5 * i + 4);
        if ( j == (_WORD)v4 )
        {
          v6 = 16 * i;
          a2 = dword_192EF0;
          // vlna 85: bajtovy offset `16*i + 4*v5` = INDEX `4*i + v5`; tabulka
          // je ted pole skutecnych ukazatelu (viz orion_data.c).
          if ( v9 )
          {
            pSpr = LbxReload_126AFD((int)aStarbgLbx_0, (int16_t)a3, dword_192EF0);
            v4 = v6 + 4 * v5;
            v9 = 0;
          }
          else
          {
            pSpr = LbxReloadNext_126B42((int)aStarbgLbx_0, (int16_t)a3, dword_192EF0);
            v4 = v6 + 4 * v5;
          }
          a1 = (int)(intptr_t)pSpr;
          dword_190298[4 * i + v5] = pSpr;
        }
        ++v7;
        ++v5;
        a3 = (int16_t *)((char *)a3 + 1);
      }
      while ( v5 < 4 );
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8BBFC je epilog funkce */
}
// 190298: using guessed type int dword_190298[];
// 192EF0: using guessed type int dword_192EF0;
// 193068: using guessed type int dword_193068;
// 199F0D: using guessed type char byte_199F0D;


//----- (0008DAE8) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
//----- (0008CF09) --------------------------------------------------------
// PORT (vlna 81): REKONSTRUOVANO Z ASM (0x8CF09..0x8CFFE). V portu to byl
// prazdny pahyl `int SetGalaxySize_8CF09(void) { return 0; }` v link_stubs.c, takze se
// nikdy nenastavilo MERITKO GALAXIE. Dusledek: `mapScale_199992` zustalo 0 a
// `ScaleToMapScale_7926C` (= `10 * a / mapScale_199992`) spadl na deleni nulou hned pri
// rozmistovani hvezd (zmereno: SEH 0xC0000094 v ScaleToMapScale_7926C, volano
// z sub_8C099+0x257).
// Asm: `call sub_798D2 / cmp ax, 3 / ja default / jmp jpt_8CF1B[eax*4]` a
// ctyri vetve, kazda nastavi stejnou sestici globalu. Argumenty, ktere
// volajici predava, se NEPOUZIVAJI - velikost si funkce zjisti sama.
int SetGalaxySize_8CF09()
{
  int v = sub_798D2();

  if ( g_orion150 && (*(uint8_t *)(dseg + 0x4DD + 2) & 1) )   /* 1.50 8CF09..8CF0D: jmp sub_1693B6 */
  {
    mapMaxX_199A0C = 1011;
    mapMaxY_199A0A = 800;
    mapScale_199992 = 15;
    mapScaleMax_1999A0 = 20;
    mapZoom_19999E = 3;
    mapZoomMax_19997C = 3;
    return 0;
  }
  switch ( (uint16_t)v )
  {
    case 0:
      mapMaxX_199A0C = 0x1FA;
      mapMaxY_199A0A = 0x190;
      mapScale_199992 = 10;
      mapScaleMax_1999A0 = 10;
      mapZoomMax_19997C = 0;
      mapZoom_19999E = 0;
      break;
    case 1:
      mapMaxX_199A0C = 0x2F7;
      mapMaxY_199A0A = 0x258;
      mapScale_199992 = 15;
      mapScaleMax_1999A0 = 15;
      mapZoomMax_19997C = 1;
      mapZoom_19999E = 1;
      break;
    case 2:
      mapMaxX_199A0C = 0x3F4;
      mapMaxY_199A0A = 0x320;
      mapScale_199992 = 20;
      mapScaleMax_1999A0 = 20;
      mapZoom_19999E = 2;
      mapZoomMax_19997C = 2;
      break;
    case 3:
      mapMaxX_199A0C = 0x5EE;
      mapMaxY_199A0A = 0x4B0;
      mapScale_199992 = 30;
      mapScaleMax_1999A0 = 30;
      mapZoomMax_19997C = 3;
      mapZoom_19999E = 3;
      break;
    default:
      break;
  }
  return 0;
}


/* wave 184: the frame above the moved ebp (Hex-Rays made it arguments a5..a25) */
#pragma pack(push, 1)
typedef struct {
  int a5;
  int a6;
  int a7;
  int a8;
  int a9;
  int a10;
  int a11;
  int a12;
  int a13;
  int a14;
  int a15;
  int a16;
  int a17;
  int a18;
  int a19;
  int a20;
  hr_int128_t a21;
  int64_t a22;
  int64_t a23;
  int a24;
  int a25;
} frame8DAE8_t;
#pragma pack(pop)
int sub_8DAE8(int a1, int a2, int a3, int a4)
{
  char *v25; // eax
  int16_t *v26; // edi
  int v27; // eax
  int16_t *v28; // edx
  int v29; // eax
  int v30; // eax
  int v31; // eax
  int v32; // eax
  int v33; // eax
  int v34; // ebx
  int64_t v35; // rax
  int v36; // ebx
  int v37; // eax
  int v38; // eax
  int v39; // ebx
  int v40; // eax
  int v41 = 0; // eax
  int64_t v42; // rax
  int64_t v43; // rax
  int v44; // ebx
  int16_t v45; // ax
  int v46; // ebx
  int v47; // eax
  int16_t i; // si
  int v49; // eax
  int v50; // ecx
  int v51; // edx
  int16_t v52; // ax
  int v53; // ebx
  int v54; // eax
  int v55; // edx
  int16_t v56; // bx
  int v57; // eax
  int v58 = 0; // ebx
  int v59 = 0; // eax
  int j; // edx
  int v61; // eax
  int v62; // esi
  int v63; // ebx
  unsigned int v64; // ecx
  int result; // eax
  int16_t *v66; // [esp-14h] [ebp-E4h]
  int16_t *v67; // [esp-14h] [ebp-E4h]
  int v68; // [esp-Ch] [ebp-DCh]
  int v69; // [esp-8h] [ebp-D8h]
  int v70; // [esp-4h] [ebp-D4h]
  int16_t v71; // [esp+76h] [ebp-5Ah]
  int16_t v72; // [esp+7Ah] [ebp-56h]
  int16_t v73; // [esp+7Eh] [ebp-52h]
  char var4E[80]; // [esp+82h] [ebp-4Eh] BYREF
  _BYTE vars2[72]; // [esp+D2h] [ebp+2h] BYREF - 72 B up to arg_36 ([ebp+4Ah]), 8DED3 memsets 48h
  frame8DAE8_t frm8DAE8;
  memset(&frm8DAE8, 0, sizeof(frm8DAE8));
#define a5 (frm8DAE8.a5)
#define a6 (frm8DAE8.a6)
#define a7 (frm8DAE8.a7)
#define a8 (frm8DAE8.a8)
#define a9 (frm8DAE8.a9)
#define a10 (frm8DAE8.a10)
#define a11 (frm8DAE8.a11)
#define a12 (frm8DAE8.a12)
#define a13 (frm8DAE8.a13)
#define a14 (frm8DAE8.a14)
#define a15 (frm8DAE8.a15)
#define a16 (frm8DAE8.a16)
#define a17 (frm8DAE8.a17)
#define a18 (frm8DAE8.a18)
#define a19 (frm8DAE8.a19)
#define a20 (frm8DAE8.a20)
#define a21 (frm8DAE8.a21)
#define a22 (frm8DAE8.a22)
#define a23 (frm8DAE8.a23)
#define a24 (frm8DAE8.a24)
#define a25 (frm8DAE8.a25)
  uint8_t *starRec = 0;   /* vlna 82: docasny ukazatel misto 4bajtoveho slotu */
  uint8_t *starFld = 0;   /* vlna 82: dtto pro adresy poli zaznamu hvezdy */

  v71 = a3;   /* wave 181: v71 saved by the prologue (push ebx) */
  v72 = a2;   /* wave 181: v72 saved by the prologue (push edx) */
  v73 = a1;   /* wave 181: v73 saved by the prologue (push eax) */
  v70 = a1;
  v69 = a2;
  v68 = a3;
  // PORT (vlna 81): SPILLNUTE REGISTROVE ARGUMENTY. asm ma v prologu
  // `enter 0D0h,0 / push eax / push edx / push ebx / sub ebp, 82h`, takze
  // eax lezi na [ebp'-52h], edx na [ebp'-56h] a ebx na [ebp'-5Ah] - a to jsou
  // PRESNE tytez adresy jako v70/v69/v68 ([ebp-0D4h]/[ebp-0D8h]/[ebp-0DCh]).
  // IDA z nich ale udelala DRUHOU sadu promennych (v73/v72/v71) a nechala je
  // NEINICIALIZOVANE, takze telo pracovalo se smetim: `switch (v73)` spadl do
  // default vetve a hra skoncila vlastni fatalni chybou
  // "Galaxy size 15012 is undefined" (zmereno) hned po vyberu barvy vlajky.
  // Volajici `InitNewGame_12479` posila eax = galaxySize_199CB2 (velikost galaxie),
  // edx = galaxyAge_199CB3, ebx = difficulty_199CB0.
  v73 = (int16_t)a1;
  v72 = (int16_t)a2;
  v71 = (int16_t)a3;
  qmemcpy((char *)&a19 + 2, BuildColorRamp_8E5C5(4u, 119, 121), 8u);
  v25 = BuildColorRamp_8E5C5(4u, 119, 124);
  BYTE6(a23) = 0;
  qmemcpy((char *)&a17 + 2, v25, 8u);
  v26 = (int16_t *)&a17 + 1;
  ServiceAudioTick_FE8BE((int)v25, 119, 124, (int16_t *)&a17 + 1);
  *(_DWORD *)((char *)&a21 + 2) = j___clock(v27, 119, 124);
  byte_199F2B = v73;
  v28 = 0;
  byte_199F2F = v72;
  byte_19C318 = 0;
  v29 = memset(&word_19C204, 0, 8);
  ServiceAudioTick_FE8BE(v29, 0, 8, (int16_t *)&a17 + 1);
LABEL_2:
  dword_19C2E8 = (int)mineralModTable_17D817;
  byte_19C31A = 0;
  dword_19C2CC = 1;
  ++byte_19C318;
  ServiceAudioTick_FE8BE(v30, (int)v28, 6120, v26);
  ServiceAudioTick_FE8BE(v31, (int)v28, 6120, v26);
  ServiceAudioTick_FE8BE(v32, (int)v28, 6120, v26);
  word_19996E = 37;
  word_199954 = 37;
  word_19C2F2 = 0;
  v33 = memset((uint8_t*)planets_1930D4, 0, 6120);
  ServiceAudioTick_FE8BE(v33, 0, 6120, v26);
  v34 = mainPool_192ED4;
  HIDWORD(v35) = 3316;
  dword_19C2C0 = (int)LbxReloadRecords_126BDD((int)aStarnameLbx_0, 1, mainPool_192ED4, 0, 0x33Du, 15);
  ServiceAudioTick_FE8BE(dword_19C2C0, 3316, v34, v26);
  dword_19C2BC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3316);
  ServiceAudioTick_FE8BE(dword_19C2BC, 3316, v34, v26);
  ServiceAudioTick_FE8BE(v35, 3316, v34, v26);
  if ( word_1999E0 )
  {
    dword_19C2CC = (uint16_t)word_1999E0;
    v35 = j___clock((uint16_t)word_1999E0, 3316, v34);
    *(_DWORD *)((char *)&a21 + 6) = v35;
  }
  ServiceAudioTick_FE8BE(v35, SHIDWORD(v35), v34, v26);
  sub_8D602(dword_19C2BC);
  if ( dword_19C2CC == 1 )
  {
    if ( GetFadeStart_C5BB0() )
      FadeIn_C5C44();
    LODWORD(v35) = SetPageBack_124D7A();
    ServiceAudioTick_FE8BE(v35, SHIDWORD(v35), v34, v26);
    v36 = LbxCacheLoad_127C27((int)aRaceoptLbx_2, 0, lbxCachePool_193174);
    v37 = FlicDraw_12A478(0, 0, v36);
    ServiceAudioTick_FE8BE(v37, 0, v36, v26);
    CopyBackToOff_124E36();
    strcpy(byte_19C2F4, GetHString_7A990(0xF2u));
    v26 = (int16_t *)byte_19C2F4;
    v38 = GetPictureBufferSize_12DAA4(325, 30);
    dword_19C2E4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v38);
    v39 = dword_19C2E4;
    v40 = CreateBlankPicture_12D8F5(325, 30, dword_19C2E4);
    word_19C2F0 = 0;
    ServiceAudioTick_FE8BE(v40, (int)&a19 + 2, v39, (int16_t *)byte_19C2F4);
    sub_120DB3(4, (int)&a19 + 2);
    SetFontEffectColors_120DED(2, 1);
    LOBYTE(v41) = PrintToBitmap_122A6E(0, 0, (int)byte_19C2F4, dword_19C2E4);
    ServiceAudioTick_FE8BE(v41, 0, (int)byte_19C2F4, (int16_t *)byte_19C2F4);
  }
  if ( byte_182246 )
  {
    SetRandomSeed_124820(dword_199CB6);
    byte_182246 = 0;
  }
  switch ( v73 )
  {
    case 0:
      numStars_19999A = 20;
      *(_DWORD *)((char *)&a22 + 2) = 5;
      *(_DWORD *)((char *)&a23 + 2) = 4;
      break;
    case 1:
      numStars_19999A = 36;
      *(_DWORD *)((char *)&a22 + 2) = 6;
      goto LABEL_13;
    case 2:
      numStars_19999A = 54;
      *(_DWORD *)((char *)&a22 + 2) = 9;
LABEL_13:
      *(_DWORD *)((char *)&a23 + 2) = 6;
      break;
    case 3:
      numStars_19999A = 71;
      *(_DWORD *)((char *)&a22 + 2) = 9;
      *(_DWORD *)((char *)&a23 + 2) = 8;
      break;
    default:
      v42 = sprintf(var4E, "Galaxy size %d is undefined", v73);
      ExitWithMessage_126487(var4E, SHIDWORD(v42));
  }
  v43 = SetGalaxySize_8CF09(v73, v71);
  ServiceAudioTick_FE8BE(v43, SHIDWORD(v43), v73, v26);
  ServiceAudioTick_FE8BE(v43, SHIDWORD(v43), v73, v26);
  numPlanets_1999A2 = 0;
  sub_8C4D3(v73);   /* wave 183: 8DDF6 call sub_8C4D3 (sub_16933A was an IDA artifact) */
  if ( g_orion150 && *(uint8_t *)(dseg + 0x4DD + 620) )   /* 1.50 8DDF7..8DDFA: call sub_16933A (a 1.50 cave) */
    byte_199F0D = 0;
  if ( byte_199F0D )
    sub_8C099(v73, (unsigned int)v26);
  ScaleToMapScale_7926C(mapMaxX_199A0C);
  v26 = 0;
  ScaleToMapScale_7926C(mapMaxY_199A0A);
  while ( 1 )
  {
    result = (int16_t)v26;
    if ( (int16_t)v26 >= dword_19C2CC )
      break;
    if ( dword_19C2CC != 1 )
      dword_199CB6 = GetRandomSeed_12484C();
    BYTE2(a24) = 0;
    byte_19C319 = 0;
    if ( word_1999E0 )
      sub_8C4D3(v73);
    HIDWORD(v43) = 0;
    memset(&unk_19C2D4, 0, 12);
    while ( !BYTE2(a24) )
    {
      numColonies_199996 = 0;
      dword_19C2C4 = 0;
      dword_19C2E0 = 0;
      numPlanets_1999A2 = 0;
      byte_182244 = 0;
      byte_182245 = 0;
      memset((uint8_t*)planets_1930D4, 0, 6120);
      memset(stars_19306C, 0, 8136);
      memset(vars2, 0, 72);
      v44 = v72;
      HIDWORD(v43) = SWORD1(a23);
      LOBYTE(v43) = sub_8CFFF(SWORD1(a22), SWORD1(a23), v72, 1, 1);   /* vlna 83: asm `test al, al` */
      if ( (_BYTE)v43 )
      {
        SetFontStyle_120BB5(4, (int)&a19 + 2);
        v66 = (int16_t *)dword_19C2E4;
        v45 = GetStringWidth_12066F((int)byte_19C2F4);
        v28 = &word_19C2F0;
        v46 = (int16_t)(2 * numStars_19999A);
        v47 = sub_8EFE1(
                4u,
                &word_19C2F0,
                v46,
                (int16_t *)&a19 + 1,
                (int)&a17 + 2,
                (640 - v45) / 2,
                215,
                byte_19C2F4,
                v66,
                1);
        v30 = TogglePagesWithAudio_1077D(v47, (int)&word_19C2F0, v46, v26);
        goto LABEL_2;
      }
      for ( i = 0; i < numStars_19999A; ++i )
      {
        word_19C2EC = i;
        ServiceAudioTick_FE8BE(v43, SHIDWORD(v43), v44, v26);
        v49 = 0;
        do
        {
          v50 = 113 * i;
          // PORT (vlna 82): puvodne `*(_DWORD *)((char *)&a21 + 10)` - do
          // CTYRBAJTOVEHO slotu se ukladal ukazatel `v50 + stars_19306C`
          // a o par radek nize se z nej zase cetl. Na x64 se tim ukazatel
          // orezal a `memset(... + 66, -1, 8)` psal na neplatnou adresu
          // (zmereno: SEH 0xC0000005, cteni z 0xFFFFFFFFFFFFFFFF v
          // sub_8DAE8+0xcfe). V originale je to jen docasna promenna, takze
          // staci skutecny ukazatel.
          starRec = v50 + stars_19306C;
          // vlna 82: `v51` je v dekompilatu `int`, ale scita se do nej
          // UKAZATEL `stars_19306C` - na x64 se orezal a zapis sel na
          // neplatnou adresu. Tady staci pocitat rovnou v ukazateli.
          starFld = v50 + stars_19306C + 2 * (int16_t)v49++;
          *(_WORD *)(starFld + 84) = -1;
        }
        while ( (int16_t)v49 < 8 );
        memset(starRec + 66, -1, 8);
        *(_BYTE *)(v50 + stars_19306C + 41) = -1;
        if ( dword_19C2CC == 1 && (int16_t)v26 < 1 )
        {
          SetFontStyle_120BB5(4, (int)&a19 + 2);
          v67 = (int16_t *)dword_19C2E4;
          v52 = GetStringWidth_12066F((int)byte_19C2F4);
          v53 = (int16_t)(2 * numStars_19999A);
          v54 = sub_8EFE1(
                  4u,
                  &word_19C2F0,
                  v53,
                  (int16_t *)&a19 + 1,
                  (int)&a17 + 2,
                  (640 - v52) / 2,
                  215,
                  byte_19C2F4,
                  v67,
                  0);
          TogglePagesWithAudio_1077D(v54, (int)&word_19C2F0, v53, v26);
        }
        v55 = 113 * i;
        *(_BYTE *)(v55 + stars_19306C + 20) = -1;
        v56 = Random_1247A0(0xAu) - 1;
        if ( v56 >= 3 )
        {
          if ( v56 >= 7 )
            *(_BYTE *)(v55 + stars_19306C + 19) = 2;
          else
            *(_BYTE *)(v55 + stars_19306C + 19) = 1;
        }
        else
        {
          *(_BYTE *)(v55 + stars_19306C + 19) = 0;
        }
        *(_BYTE *)(stars_19306C + 113 * i + 21) = Random_1247A0(3u) - 1;
        v57 = 0;
        do
        {
          starFld = 113 * i + stars_19306C + 2 * (int16_t)v57++;   /* vlna 82 */
          *(_WORD *)(starFld + 74) = -1;
        }
        while ( (int16_t)v57 < 5 );
        word_19C2F2 = 0;
        if ( IsNormalStar_792A9(i) )
        {
          LOBYTE(v58) = RollStarPlanetCount_8C527(i);
          vars2[i] = v58;
          for ( j = 0; ; ++j )
          {
            LOWORD(v59) = (uint8_t)v58;
            if ( (int16_t)j >= (uint8_t)v58 )
              break;
            ServiceAudioTick_FE8BE(v59, j, v58, v26);
            AddRandomPlanet_8E280_131(i);   /* 1.50 8E0E6: not hooked */
          }
          if ( word_1999E0 )
            ++dword_19C20C[(uint8_t)v58];
        }
        v44 = 113 * i;
        if ( *(_BYTE *)(stars_19306C + v44 + 22) != 6 && vars2[i] && i > 0 )
        {
          v44 = (int)&unk_19C2D4;
          sub_8CB93(i, (_WORD *)&a22 + 3, (int)&unk_19C2D4);
        }
        LODWORD(v43) = 113 * i;
        // vlna 82: `HIDWORD(v43) = stars_19306C` cpalo UKAZATEL do horni
        // pulky int64 a `stars_19306C + v43` z toho pak delalo nesmysl.
        // asm ma prosté `mov [edx+eax+41], -1` (edx = stars_19306C,
        // eax = 113*i).
        ++dword_19C2E0;
        *(_BYTE *)(stars_19306C + 113 * i + 41) = -1;
      }
      BYTE2(a24) = 1;
      BYTE2(a25) = 0;
      do
      {
        if ( byte_199F0D )
          sub_8D8A1(v72);
        sub_EB87D(45);   /* vlna 79: asm `mov eax, 2Dh` pred volanim */
        LOBYTE(v43) = sub_EBD80();   /* 8E183 test al, al */
        if ( (_BYTE)v43 )
        {
          BYTE2(a25) = 1;
        }
        else
        {
          v44 = v72;
          HIDWORD(v43) = SWORD1(a23);
          sub_8CFFF(SWORD1(a22), SWORD1(a23), v72, 0, 0);
        }
      }
      while ( !BYTE2(a25) );
      if ( word_1999E0 )
      {
        LODWORD(v43) = (uint8_t)byte_199F0D;
        ++dword_19C250[(uint8_t)byte_199F0D];
      }
      if ( word_1999E0 )
      {
        if ( (uint16_t)word_1999E0 < 0x64u
          || (v44 = (uint16_t)word_1999E0 / 100,
              LODWORD(v43) = (int16_t)v26 / v44,
              (HIDWORD(v43) = (int16_t)v26 % v44) == 0) )
        {
          v61 = j___clock(v43, HIDWORD(v43), v44);
          v62 = *(_DWORD *)((char *)&a21 + 2);
          *(_DWORD *)((char *)&a21 + 14) = 100;
          v63 = v61;
          *(_DWORD *)((char *)&a21 + 2) = v61;
          v64 = v61 - *(_DWORD *)((char *)&a21 + 6);
          _wcpp_1_unwind_leave(0, 0, asc_179906, v68, v69, v70);
          HIDWORD(v43) = v64 % 0x64;
          _wcpp_1_unwind_leave(
            0,
            0,
            "Stat %d  (start: %d)  (diff %d)  (total: %d.%d)",
            (int16_t)v26,
            *(_DWORD *)((char *)&a21 + 6),
            v63 - v62,
            v64 / 0x64,
            v64 % *(_DWORD *)((char *)&a21 + 14));
        }
      }
    }
    v26 = (int16_t *)((char *)v26 + 1);
  }
  if ( BYTE6(a23) )
    ExitWithMessage_126487(aMapTestDone, SHIDWORD(v43));
  return result;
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
#undef a16
#undef a17
#undef a18
#undef a19
#undef a20
#undef a21
#undef a22
#undef a23
#undef a24
#undef a25
}
// 8E204: inconsistent variable size for '^154.16'
// 8E228: inconsistent variable size for '^154.16'
// 8CF09: using guessed type int64_t SetGalaxySize_8CF09(_DWORD, _DWORD);
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 182244: using guessed type char byte_182244;
// 182245: using guessed type char byte_182245;
// 182246: using guessed type char byte_182246;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 199954: using guessed type int16_t word_199954;
// 19996E: using guessed type int16_t word_19996E;
// 199996: using guessed type int16_t numColonies_199996;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 1999E0: using guessed type int16_t word_1999E0;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199CB6: using guessed type int dword_199CB6;
// 199F0D: using guessed type char byte_199F0D;
// 199F2B: using guessed type char byte_199F2B;
// 199F2F: using guessed type char byte_199F2F;
// 19C204: using guessed type int16_t word_19C204;
// 19C20C: using guessed type int dword_19C20C[17];
// 19C250: using guessed type int dword_19C250[27];
// 19C2BC: using guessed type int dword_19C2BC;
// 19C2C0: using guessed type int dword_19C2C0;
// 19C2C4: using guessed type int dword_19C2C4;
// 19C2CC: using guessed type int dword_19C2CC;
// 19C2E0: using guessed type int dword_19C2E0;
// 19C2E4: using guessed type int dword_19C2E4;
// 19C2E8: using guessed type int dword_19C2E8;
// 19C2EC: using guessed type int16_t word_19C2EC;
// 19C2F0: using guessed type int16_t word_19C2F0;
// 19C2F2: using guessed type int16_t word_19C2F2;
// 19C318: using guessed type char byte_19C318;
// 19C319: using guessed type char byte_19C319;
// 19C31A: using guessed type char byte_19C31A;


//----- (0008E280) --------------------------------------------------------
int16_t AddRandomPlanet_8E280_131( int a1)
{
  int8_t v3; // al
  int16_t v4; // cx
  int16_t result; // ax
  char v6; // dl
  int16_t v7; // bx
  int v8; // eax
  int v9; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = PickPlanetOrbit_8C567(a1);   /* vlna 83: asm `call PickPlanetOrbit_8C567 / movsx cx, al` */
  v4 = v3;
  result = RollOrbitContents_8C6FE(a1, v3);
  v6 = result;
  if ( result == 3 || result == 1 || result == 2 )
  {
    v7 = numPlanets_1999A2;
    *(_WORD *)(2 * v4 + 113 * a1 + stars_19306C + 74) = numPlanets_1999A2;
    v8 = 17 * v7;
    v9 = (uint8_t*)planets_1930D4;
    *(_BYTE *)((uint8_t*)planets_1930D4 + v8 + 3) = v4;
    *(_BYTE *)(v9 + v8 + 4) = v6;
    result = GeneratePlanetAttributes_8C5D7(a1);
    ++numPlanets_1999A2;
    ++dword_19C2C4;
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1999A2: using guessed type int16_t numPlanets_1999A2;
// 19C2C4: using guessed type int dword_19C2C4;


//----- (0008E304) --------------------------------------------------------
char sub_8E304(_WORD *a1, _WORD *a2)
{
  _WORD *v2; // ebx
  int16_t v3; // cx

  v2 = a1;
  *a1 = 0;
  v3 = 0;
  *a2 = 0;
  while ( v3 < numStars_19999A )
  {
    if ( !sub_79BAE(v3) )
      ++*v2;
    LOBYTE(a1) = CountStarPlanets_79B2D(v3);
    if ( !(_BYTE)a1 )
      ++*a2;
    ++v3;
  }
  return (char)a1;
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008E341) --------------------------------------------------------
int16_t sub_8E341(
        int a1,
        int a2, int a3, int a4, int a5, int a6,
        int a7,
        int a8,
        int16_t *a9, int a10)
{
  int v12 = 0; // eax
  int v13; // ebx
  int v14; // edi
  int v15; // ecx
  _WORD v17[640]; // [esp+0h] [ebp-8D8h] BYREF
  _WORD v18[480]; // [esp+500h] [ebp-3D8h] BYREF
  int v19; // [esp+8C0h] [ebp-18h]
  int i; // [esp+8C4h] [ebp-14h]
  int v21; // [esp+8C8h] [ebp-10h]
  int v22; // [esp+8CCh] [ebp-Ch]
  int v23; // [esp+8D0h] [ebp-8h]
  char v24; // [esp+8D4h] [ebp-4h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a10 = (int16_t)a10;   /* wave 185: the stack word arg_14 is read as a word */
  v22 = a1;
  v23 = a2;
  memset(v17, -1, sizeof(v17));
  v24 = 0;
  memset(v18, -1, sizeof(v18));
  while ( a3 < a5 )
  {
    v17[a3] = a3;
    ++a3;
  }
  while ( a4 < a6 )
  {
    v18[a4] = a4;
    ++a4;
  }
  sub_79F26((int)v17, 640, 0);
  v21 = 0;
  LOWORD(v12) = sub_79F26((int)v18, 480, 0);
  while ( (int16_t)v21 < 640 && !v24 )
  {
    for ( i = 0; (int16_t)i < 480 && !v24; ++i )
    {
      v12 = 2 * (int16_t)v21;
      v13 = *(int16_t *)((char *)v17 + v12);
      v19 = v12;
      if ( v13 > -1 )
      {
        v14 = (int16_t)i;
        v15 = (int16_t)v18[v14];
        if ( v15 > -1 )
        {
          v12 = sub_7B0FB(v22, v23, v13, v15);
          if ( v12 >= a7 )
          {
            *(_WORD *)(a8 + 4 * *a9) = *(_WORD *)((char *)v17 + v19);
            *(_WORD *)(4 * (*a9)++ + a8 + 2) = v18[v14];
            LOWORD(v12) = *a9;
            if ( *a9 >= a10 )
              v24 = 1;
          }
        }
      }
    }
    ++v21;
  }
  return v12;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (0008E4E0) --------------------------------------------------------
char *sub_8E4E0( int a1, int a2)
{
  char v3; // cl
  int16_t v4; // ax
  int v5; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = a2;
  memset(byte_19C31C, 0, 8);
  v4 = 0;
  byte_19C31C[0] = a2;
  do
  {
    v5 = v4++;
    byte_19C31C[v5] = a2++;
  }
  while ( v4 < 8 );
  switch ( a1 )
  {
    case 0:
      byte_19C31D = v3 + 3;
      byte_19C31E = v3 + 3;
      byte_19C31F = v3 + 4;
      byte_19C320 = v3 + 4;
      byte_19C323 = v3;
      byte_19C321 = v3 + 5;
      byte_19C322 = v3 + 5;
      break;
    case 1:
      byte_19C31D = v3 + 1;
      byte_19C31E = v3 + 2;
      byte_19C31F = v3 + 2;
      byte_19C320 = v3 + 3;
      byte_19C321 = v3 + 4;
      goto LABEL_8;
    case 2:
    case 3:
    case 4:
      byte_19C323 = v3 + 6;
      break;
    case 5:
      byte_19C31D = v3;
      byte_19C31E = v3 + 1;
      byte_19C31F = v3 + 1;
      byte_19C320 = v3 + 2;
      byte_19C321 = v3 + 3;
LABEL_8:
      byte_19C322 = v3 + 4;
      byte_19C323 = v3 + 4;
      break;
    default:
      return byte_19C31C;
  }
  return byte_19C31C;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19C31D: using guessed type char byte_19C31D;
// 19C31E: using guessed type char byte_19C31E;
// 19C31F: using guessed type char byte_19C31F;
// 19C320: using guessed type char byte_19C320;
// 19C321: using guessed type char byte_19C321;
// 19C322: using guessed type char byte_19C322;
// 19C323: using guessed type char byte_19C323;


//----- (0008E5C5) --------------------------------------------------------
char *BuildColorRamp_8E5C5( unsigned int a1, int a2, int a3)
{
  int v4; // esi
  int v5; // eax
  int v6; // esi
  int v7; // eax
  char v8; // al
  int v9; // esi
  int v10; // eax

  memset(byte_19C31C, 0, 8);
  if ( a1 < 2u )
  {
    v4 = 1;
    byte_19C31C[0] = a2;
    do
    {
      v5 = (int16_t)v4++;
      byte_19C31C[v5] = a3;
    }
    while ( (int16_t)v4 < 8 );
    goto LABEL_21;
  }
  if ( a1 <= 3u )
  {
    v6 = 1;
    byte_19C31C[0] = a2;
    do
    {
      v7 = (int16_t)v6++;
      byte_19C31C[v7] = a3;
    }
    while ( (int16_t)v6 < 8 );
    if ( !byte_199F34 )
    {
      v8 = a3;
      if ( a3 > a2 + 1 )
        v8 = a2 + 1;
      goto LABEL_13;
    }
LABEL_12:
    v8 = byte_199F34;
LABEL_13:
    byte_19C31E = v8;
    goto LABEL_21;
  }
  if ( a1 <= 4u )
  {
    v9 = 1;
    byte_19C31C[0] = a2;
    do
    {
      v10 = (int16_t)v9++;
      byte_19C31C[v10] = a3;
    }
    while ( (int16_t)v9 < 8 );
    if ( !byte_199F34 )
    {
      byte_19C31E = a3 - 1;
      goto LABEL_21;
    }
    goto LABEL_12;
  }
  if ( a1 == 5 )
  {
    byte_19C321 = a3;
    byte_19C31D = a2;
    byte_19C322 = a3;
    byte_19C323 = a3;
    byte_19C31E = a3 - 1;
    byte_19C31F = a3 - 1;
    byte_19C320 = a3 - 1;
  }
LABEL_21:
  byte_199F34 = 0;
  return byte_19C31C;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 199F34: using guessed type char byte_199F34;
// 19C31D: using guessed type char byte_19C31D;
// 19C31E: using guessed type char byte_19C31E;
// 19C31F: using guessed type char byte_19C31F;
// 19C320: using guessed type char byte_19C320;
// 19C321: using guessed type char byte_19C321;
// 19C322: using guessed type char byte_19C322;
// 19C323: using guessed type char byte_19C323;


//----- (0008E6DE) --------------------------------------------------------
/* vlna 89e: `enter 4Ch, 0 / push eax` - ulozene EAX lezi na [ebp-50h] = var_50
   = v8, tedy SPILLNUTY registrovy argument: CISLO, ktere se ma naformatovat
   s oddelovaci tisicu. IDA ho nechala neinicializovane, takze VSECHNY hodnoty
   v pravem panelu herni mapy (penize, potraviny, vyroba, vyzkum) vychazely ze
   smeti - proto "0 BC" i kdyz hra zacina s urcitym obnosem. */
int16_t *sub_8E6DE(int a1)
{
  unsigned int v0; // kr04_4
  int v1; // eax
  unsigned int v2; // ebx
  int16_t v3; // di
  int16_t i; // si
  char v5; // al
  unsigned int v6; // kr08_4
  int v8; // [esp+0h] [ebp-50h]
  char v9[32]; // [esp+4h] [ebp-4Ch] BYREF
  char v10[32]; // [esp+24h] [ebp-2Ch] BYREF
  int v11; // [esp+44h] [ebp-Ch]
  unsigned int v12; // [esp+48h] [ebp-8h]
  char v13; // [esp+4Ch] [ebp-4h]

  v8 = a1;   /* vlna 89e: spillnute EAX */
  v11 = 0;
  v13 = 44;
  if ( language_199CAE == 1 )
    v13 = 32;
  sprintf(v9, "%ld", abs32(v8));
  v0 = strlen(v9) + 1;
  v1 = ((int16_t)(v0 - 1) - 1) / 3;
  LOBYTE(textBuffer_18FF78) = 0;
  v2 = v0 - 1;
  v3 = v1;
  v12 = v1 + v0 - 1;
  if ( (_WORD)v1 )
  {
    for ( i = v1 + v0 - 1; i >= 0; --i )
    {
      if ( i == (_WORD)v12 )
      {
        --v2;
        v10[i] = 0;
      }
      else if ( (int16_t)v11 % 4 || (int16_t)v11 <= 1 || v3 <= 0 )
      {
        v5 = v9[(int16_t)v2--];
        v10[i] = v5;
      }
      else
      {
        --v3;
        v10[i] = v13;
      }
      ++v11;
    }
    strcpy((char *)&textBuffer_18FF78, v10);
  }
  else
  {
    sprintf(&textBuffer_18FF78, v9);
  }
  if ( v8 < 0 )
  {
    v6 = strlen((char *)&textBuffer_18FF78) + 1;
    memmove((char *)&textBuffer_18FF78 + 1, &textBuffer_18FF78, (int16_t)(v6 - 1));
    LOBYTE(textBuffer_18FF78) = 45;
    *((_BYTE *)&textBuffer_18FF78 + (int16_t)(v6 - 1) + 1) = 0;
  }
  return &textBuffer_18FF78;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 199CAE: using guessed type char language_199CAE;


//----- (0008E822) --------------------------------------------------------
int sub_8E822( int a1, int a2, int a3)
{
  memset(byte_19C31C, 0, 8);
  byte_19C31C[0] = a2;
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  switch ( a1 )
  {
    case 0:
      byte_19C31D = a2 + a3 + 1;
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 2;
      byte_19C320 = a2 + a3 + 2;
      byte_19C321 = a2 + a3 + 3;
      byte_19C322 = a2 + a3 + 4;
      goto LABEL_3;
    case 1:
      byte_19C31D = a2 + a3 + 1;
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 2;
      byte_19C320 = a2;
      byte_19C321 = a2 + a3 + 2;
      byte_19C322 = a2 + a3 + 3;
LABEL_3:
      byte_19C323 = a2;
      break;
    case 2:
      byte_19C31D = a2 + a3 + 1;
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 2;
      byte_19C320 = a2;
      goto LABEL_6;
    case 3:
      byte_19C31D = a2;
      byte_19C31E = a2;
      byte_19C31F = a2 + a3 + 1;
      byte_19C320 = a2 + a3 + 2;
LABEL_6:
      byte_19C321 = a2 + a3 + 3;
      byte_19C322 = a2 + a3 + 4;
      byte_19C323 = a2 + a3 + 4;
      break;
    case 4:
    case 5:
      byte_19C31E = a2 + a3 + 1;
      byte_19C31F = a2 + a3 + 1;
      byte_19C320 = a2 + a3 + 2;
      byte_19C321 = a2 + a3 + 3;
      byte_19C31D = a2;
      byte_19C322 = a2 + a3 + 4;
      byte_19C323 = a2 + a3 + 4;
      break;
    default:
      break;
  }
  return (int)(intptr_t)&byte_19C31C;   /* wave 181: tail loc_8E6D5 `mov     eax, offset byte_19431C` */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19C31D: using guessed type char byte_19C31D;
// 19C31E: using guessed type char byte_19C31E;
// 19C31F: using guessed type char byte_19C31F;
// 19C320: using guessed type char byte_19C320;
// 19C321: using guessed type char byte_19C321;
// 19C322: using guessed type char byte_19C322;
// 19C323: using guessed type char byte_19C323;


//----- (0008E94D) --------------------------------------------------------
int sub_8E94D(int a1, int a2)
{
  int v4; // edx
  char v5; // ch
  int i; // eax

  v4 = 0;
  v5 = 0;
  for ( i = 0; (int16_t)i < a2 && !v5; ++i )
  {
    if ( ((a1 >> i) & 1) != 0 )
    {
      v5 = 1;
      v4 = i;
    }
  }
  return v4;
}


//----- (0008E98D) --------------------------------------------------------
int16_t sub_8E98D( int a1)
{
  int16_t result; // ax
  uint8_t v2; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = clippingEnabled_1845D8;
  DrawFrame_1297C3(
    SHIWORD(dword_1BBA4A),
    SHIWORD(dword_1BBA4E),
    dword_1BBA4E - HIWORD(dword_1BBA4A) + 1,
    dword_1BBA52 - HIWORD(dword_1BBA4E) + 1,
    1,
    a1);
  DisableClipping_12B65C();
  result = v2;
  clippingEnabled_1845D8 = v2;
  return result;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0008E9EB) --------------------------------------------------------
char sub_8E9EB( int a1, int a2, int16_t *a3, char *a4, int a5)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)a1 < 0x280u && a1 + *a3 <= 639 && (uint16_t)a2 < 0x1E0u && a2 + a3[1] <= 479 )
    return FlicDraw_12A478(a1, a2, (int)a3);
  _wcpp_1_unwind_leave(0, 0, "XY: (%d,%d) [seg len: (%d,%d)]  out of range in %s (#%d)", a1, a2, *a3, a3[1], a4, a5);
  return DebugPause_6497C();
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);


//----- (0008EA70) --------------------------------------------------------
char sub_8EA70( int a1, int a2, int a3, char *a4, int a5)
{
  int16_t v6; // ax
  int v8; // [esp-Ch] [ebp-14h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( (uint16_t)a1 < 0x280u
    && a1 + (int16_t)GetStringWidth_12066F(a3) <= 639
    && (uint16_t)a2 < 0x1E0u
    && a2 + GetFontHeight_122259() <= 479 )
  {
    return Print_1212B3(a1, a2, a3);
  }
  v8 = GetFontHeight_122259();
  v6 = GetStringWidth_12066F(a3);
  _wcpp_1_unwind_leave(0, 0, "XY: (%d,%d) [seg len: (%d,%d)]  out of range in %s (#%d)", a1, a2, v6, v8, a4, a5);
  return DebugPause_6497C();
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);


//----- (0008EB08) --------------------------------------------------------
char sub_8EB08( unsigned int a1, unsigned int a2, int a3, char *a4, int a5)
{
  int16_t v6; // ax
  int16_t v7; // ax
  int v9; // [esp-Ch] [ebp-5Eh]
  char *v10; // [esp-8h] [ebp-5Ah]
  _BYTE v11[200]; // [esp+0h] [ebp-52h] BYREF
  char *v12; // [esp+C8h] [ebp+76h]
  int v13; // [esp+CCh] [ebp+7Ah]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v12 = a4;
  itoa(a3, v11, 10, a3);
  if ( a1 < 0x280u )
  {
    v6 = GetStringWidth_12066F((int)v11);
    v13 = (int16_t)a1;
    if ( (int16_t)a1 + v6 <= 639 && a2 < 0x1E0u && (int16_t)a2 + GetFontHeight_122259() <= 479 )
      return PrintNumber_12102B(v13, (int16_t)a2, a3, a3);
  }
  v10 = v12;
  v9 = GetFontHeight_122259();
  v7 = GetStringWidth_12066F((int)v11);
  _wcpp_1_unwind_leave(
    0,
    0,
    "XY: (%d,%d) [seg len: (%d,%d)]  out of range in %s (#%d)",
    (int16_t)a1,
    (int16_t)a2,
    v7,
    v9,
    v10,
    a5);
  return DebugPause_6497C();
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (0008EBBB) --------------------------------------------------------
void sub_8EBBB( int a1)
{
  int16_t v2; // cx
  int v3; // eax
  char *v4; // ebx
  char v5; // dl
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  v2 = fontEffect_1B3E86;
  v3 = 0;
  do
  {
    v4 = &v6[(int16_t)v3];
    v5 = byte_1B3E7C[(int16_t)v3++];
    *v4 = v5;
  }
  while ( (int16_t)v3 < 8 );
  SetFontStyle_120BB5(a1, (int)v6);
  fontEffect_1B3E86 = v2;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E803 je epilog funkce */
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (0008EBFE) --------------------------------------------------------
int sub_8EBFE( int a1)
{
  int v2; // edx
  char *v3; // ebx
  char v4; // al
  int16_t i; // ax
  char v6; // dl
  char v7; // bl
  int v8; // edx
  int v9; // ebx
  int result; // eax
  char v11; // cl
  _BYTE v12[8]; // [esp+0h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    v3 = &v12[(int16_t)v2];
    v4 = byte_1B3E7C[(int16_t)v2++];
    *v3 = v4;
  }
  while ( (int16_t)v2 < 8 );
  for ( i = 1; i < 8; ++i )
  {
    v6 = v12[i] - a1;
    if ( (uint8_t)v12[i] - a1 <= 0 )
      v6 = 0;
    v7 = v6;
    v8 = i;
    v12[v8] = v7;
  }
  v9 = 0;
  do
  {
    result = (int16_t)v9;
    v11 = v12[(int16_t)v9];
    fontColors1_1B3E88[(int16_t)v9++] = v11;
    byte_1B3E7C[result] = v11;
  }
  while ( (int16_t)v9 < 8 );
  return result;
}


//----- (0008EC70) --------------------------------------------------------
void sub_8EC70( int a1, int a2, int a3, int a4,
        int a5, unsigned int a6, unsigned int a7)
{
  int v7; // esi
  int v8; // [esp+0h] [ebp-36h]
  int v9; // [esp+4h] [ebp-32h]
  int16_t v10; // [esp+18h] [ebp-1Eh]
  int16_t v11; // [esp+38h] [ebp+2h]
  int16_t v12; // [esp+40h] [ebp+Ah]
  int v13; // [esp+48h] [ebp+12h]
  int v14; // [esp+4Ch] [ebp+16h]
  int v15; // [esp+50h] [ebp+1Ah]
  int v16; // [esp+54h] [ebp+1Eh]
  int v17; // [esp+58h] [ebp+22h]
  int v18; // [esp+5Ch] [ebp+26h]
  int v19; // [esp+60h] [ebp+2Ah]
  int v20; // [esp+64h] [ebp+2Eh]
  int v21; // [esp+68h] [ebp+32h]
  int v22; // [esp+6Ch] [ebp+36h]
  int v23; // [esp+70h] [ebp+3Ah]
  int v24; // [esp+74h] [ebp+3Eh]
  int16_t v25; // [esp+78h] [ebp+42h]
  int16_t v26; // [esp+7Ch] [ebp+46h]
  int16_t v27; // [esp+80h] [ebp+4Ah]
  int16_t v28; // [esp+84h] [ebp+4Eh]

  v7 = a5;
  SaveWindow_128B49();
  v10 = clippingEnabled_1845D8;
  if ( !(_WORD)a5 )
    v7 = 16;
  if ( (int16_t)v7 * (int16_t)(640 / (int16_t)v7) != 640 || (int16_t)v7 * (int16_t)(480 / (int16_t)v7) != 480 )
    v7 = 16;
  SetWindow_128AB6(a1, a2, a3, a4);
  EnableClipping_12B634();
  v11 = 480 / (int16_t)v7;
  v12 = 640 / (int16_t)v7;
  v20 = 1;
  v26 = 0;
  v19 = 481;
  v22 = -1;
  v21 = 479;
  while ( v26 < v12 )
  {
    DrawLine_134D2D((int16_t)v22, 0, (int16_t)v21, 480, a7);
    DrawLine_134D2D((int16_t)v20, 0, (int16_t)v19, 480, a7);
    DrawLine_134D2D((int16_t)(v7 * v26), 0, (int16_t)(v7 * v26 + 480), 480, a6);
    v20 += v7;
    v19 += v7;
    v22 += v7;
    ++v26;
    v21 += v7;
  }
  v13 = 481;
  v27 = 0;
  v18 = 479;
  while ( v27 < v11 )
  {
    v8 = (int16_t)(v7 * v27);
    DrawLine_134D2D(-1, v8, (int16_t)v18, 480, a7);
    DrawLine_134D2D(1, v8, (int16_t)v13, 480, a7);
    DrawLine_134D2D(0, v8, (int16_t)(480 - v7 * v27), 480, a6);
    v13 -= v7;
    ++v27;
    v18 -= v7;
  }
  v25 = 0;
  v24 = 1;
  v17 = -1;
  while ( v25 < v11 )
  {
    v9 = (int16_t)(v7 * v25);
    DrawLine_134D2D((int16_t)v17, 0, 1, v9, a7);
    DrawLine_134D2D((int16_t)v24, 0, 1, v9, a7);
    DrawLine_134D2D(v9, 0, 0, v9, a6);
    v24 += v7;
    ++v25;
    v17 += v7;
  }
  v28 = 0;
  v15 = 1;
  v23 = -1;
  v16 = 481;
  v14 = 479;
  while ( v28 < v12 )
  {
    DrawLine_134D2D((int16_t)v23, 480, (int16_t)v14, 0, a7);
    DrawLine_134D2D((int16_t)v15, 480, (int16_t)v16, 0, a7);
    DrawLine_134D2D((int16_t)(v7 * v28), 480, (int16_t)(v7 * v28 + 480), 0, a6);
    v15 += v7;
    v16 += v7;
    v23 += v7;
    ++v28;
    v14 += v7;
  }
  RestoreWindow_128B98();
  if ( v10 )
    EnableClipping_12B634();
  else
    DisableClipping_12B65C();
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;


//----- (0008EFE1) --------------------------------------------------------
int sub_8EFE1( unsigned int a1,
        int16_t *a2, int a3,
        int16_t *a4,
        int a5, int a6, int a7,
        char *a8,
        int16_t *a9, int a10)
{
  int16_t *v10; // eax
  int v11; // ebx
  int v12 = 0; // eax
  int result; // eax
  int16_t v14; // [esp+0h] [ebp-10h] BYREF
  int16_t v15; // [esp+4h] [ebp-Ch] BYREF
  int16_t v16; // [esp+8h] [ebp-8h] BYREF
  int16_t v17; // [esp+Ch] [ebp-4h] BYREF

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a10 = (uint8_t)a10;   /* wave 185: the stack byte arg_14 is read as a byte */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  SetFontStyle_120BB5(a1, (int)a4);
  v10 = sub_8F399(*a2, a3, &v17, &v16, &v14, &v15, a8, a10);
  ServiceAudioTick_FE8BE((int)v10, a3, (int)&v17, a4);
  v11 = v14;
  LOWORD(v12) = sub_8FC82(0, 0, v14, v15, 0, (int)a4, a5, 8u, a9);
  ServiceAudioTick_FE8BE(0, 0, v11, a4);
  result = FlicDraw_12A478(a6, a7, (int)a9);
  ++*a2;
  return result;
}


//----- (0008F055) --------------------------------------------------------
int sub_8F055( int a1, int a2, int a3, int a4, unsigned int a5)
{
  int16_t v5; // di
  int16_t v7; // [esp+4h] [ebp-8h]
  uint8_t v8[4]; // [esp+8h] [ebp-4h] BYREF

  v7 = a3;   /* wave 181: v7 saved by the prologue (push ebx) */
  v8[1] = a5 + 1;
  v8[2] = a5 + 2;
  v5 = a1 + 2;
  v8[0] = a5;
  v8[3] = a5 + 3;
  ShadeRectClipped_90006(a1 + 3, a2 + 3, a1 + 2 + v7 - 1, a2 + 2 + a4 - 1);
  return sub_8F0BD(v5, a2 + 2, v7, a4, v8);
}


//----- (0008F0BD) --------------------------------------------------------
int sub_8F0BD( int a1, int a2, int a3, int a4, uint8_t *a5)
{
  int v5; // esi
  int v6; // edi
  int v8; // [esp+0h] [ebp-30h]
  int v9; // [esp+4h] [ebp-2Ch]
  int v10; // [esp+8h] [ebp-28h]
  int16_t v11; // [esp+Ch] [ebp-24h]
  int v12; // [esp+14h] [ebp-1Ch]
  int16_t v13; // [esp+1Ch] [ebp-14h]
  uint8_t v15; // [esp+24h] [ebp-Ch]
  uint8_t v16; // [esp+28h] [ebp-8h]
  uint8_t v17; // [esp+2Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v17 = *a5;
  v16 = a5[1];
  v15 = a5[2];
  v13 = a3 + a1;
  v11 = a5[3];
  v9 = (int16_t)(a3 + a1);
  v10 = a1;
  DrawLine_134D2D(a1, a2, (int16_t)(a3 + a1), a2, v11);
  v5 = (int16_t)(a2 + 1);
  DrawLine_134D2D(v9, a2, v9, (int16_t)(a4 + a2), v11);
  v6 = (int16_t)(v13 - 1);
  v12 = (int16_t)(a1 + 1);
  DrawLine_134D2D(v12, v5, v6, v5, v15);
  v8 = (int16_t)(a4 + a2 - 1);
  DrawLine_134D2D(v6, v5, v6, v8, v15);
  DrawLine_134D2D(v10, v5, v10, (int16_t)(a4 + a2), v17);
  DrawLine_134D2D(v10, (int16_t)(a4 + a2), v9, (int16_t)(a4 + a2), v17);
  DrawLine_134D2D(v12, v5, v12, v8, v16);
  return DrawLine_134D2D(v12, v8, v6, v8, v16);
}


//----- (0008F1C4) --------------------------------------------------------
void BeginScreen_8F1C4(void (*a1)(int, int), _BYTE *a2, int a3)
{
  int v3; // eax
  int v4; // eax

  sub_1172D4();
  *a2 = 1;
  ClearPaletteChanged_131922(0, 255);
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  FadeOut_C5BB9();
  LoadPalette_1205E6(a3, 0, 255);
  MarkPaletteChanged_1318D4(0, 255);
  ApplyPaletteChanges_131F7B();
  SetPaletteDarkness_132C80(100);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  v3 = SetPageOff_124D41();
  a1(v3, 1);
  ClearPaletteChanged_131922(0, 255);
  if ( byte_199F38 )
  {
    SetFadeStart_C5B94(0);
    v4 = SetPaletteDarkness_132C80(0);
  }
  else
  {
    FadeIn_C5C44();
  }
  TogglePagesWithAudio_1077D(v4, 0, 0, 0);
  byte_199F38 = 0;
  sub_1172FC();
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 199F38: using guessed type char byte_199F38;


//----- (0008F26E) --------------------------------------------------------
int FadeOutAndClear_8F26E(int16_t *a1)
{
  int v1 = 0; // eax

  FadeOut_C5BB9();
  SetPageOff_124D41();
  LOBYTE(v1) = Fill_128C32(0, 0, 639, 479, 0);
  return TogglePagesWithAudio_1077D(0, 0, 639, a1);
}


//----- (0008F299) --------------------------------------------------------
int sub_8F299( int a1, int16_t *a2)
{
  int v3 = 0; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  sub_124B65();
  FadeOut_C5BB9();
  SetPageOff_124D41();
  LOBYTE(v3) = Fill_128C32(0, 0, 639, 479, 0);
  TogglePagesWithAudio_1077D(0, 0, 639, a2);
  return LoadPalette_1205E6(a1, 0, 255);
}


//----- (0008F2DC) --------------------------------------------------------
int sub_8F2DC(int a1, int a2, int a3, int a4, int a5, _WORD *a6)
{
  int result; // eax
  int i; // edx
  int v9; // ebx
  int16_t v10; // [esp+0h] [ebp-Ch]
  int16_t v11; // [esp+8h] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v11 = *a6;
  for ( result = a2; result < a4; ++result )
  {
    for ( i = v10; i < a3; ++i )
    {
      v9 = i + result * v11;
      *((_BYTE *)a6 + v9 + 16) = a5;
    }
  }
  return result;
}


//----- (0008F328) --------------------------------------------------------
void sub_8F328( int a1, int a2, int a3, int a4, int a5, _WORD *a6)
{
  int i; // edx
  int j; // eax
  int16_t v9; // [esp+8h] [ebp-Ch]
  int16_t v10; // [esp+Ch] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v10 = *a6;
  v9 = a6[1];
  for ( i = 0; i < v9; ++i )
  {
    for ( j = 0; j < v10; ++j )
    {
      if ( j < a1 || j > a3 || i < a2 || i > a4 )
        *((_BYTE *)a6 + j + i * v10 + 16) = a5;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F322 je epilog funkce */
}


//----- (0008F399) --------------------------------------------------------
int16_t *sub_8F399( int a1, int a2,
        int16_t *a3,
        _WORD *a4,
        int16_t *a5,
        int16_t *a6,
        char *a7, int a8)
{
  int16_t v8; // dx
  int16_t v9; // di
  int v10; // eax
  int16_t v11; // ax
  int v12; // eax
  int16_t v13; // dx
  int16_t *result; // eax
  int16_t v17; // [esp+8h] [ebp-8h]

  a8 = (int8_t)a8;   /* wave 185: the stack byte arg_C is read as a byte */
  v8 = GetStringWidth_12066F((int)a7);
  v17 = v8;
  strlen(a7);
  v9 = GetFontHeight_122259();
  if ( v8 >= a2 )
  {
    if ( a8 )
      a1 = a2 - 1;
    v12 = (10 * v8 / a2 + 9) / 10;
    *a3 = v12 * a1;
    if ( (int16_t)(v12 * a1) > v8 )
      *a3 = v8;
    v13 = v12 + *a3;
    *a5 = v13;
    if ( v13 > v17 )
      goto LABEL_16;
  }
  else
  {
    *a3 = 0;
    *a5 = 0;
    if ( !(a1 % ((10 * a2 / v8 + 9) / 10)) || a8 )
    {
      v10 = 10 * a1 * v8 / a2 / 10;
      *a3 = v10;
      if ( (int16_t)v10 > v8 )
        *a3 = v8;
      v11 = a8 ? v8 : *a3 + 1;
      *a5 = v11;
      if ( *a5 > v8 )
LABEL_16:
        *a5 = v17;
    }
  }
  *a4 = 0;
  result = a6;
  *a6 = v9;
  return result;
}


//----- (0008F4BA) --------------------------------------------------------
int16_t sub_8F4BA(_WORD *a1, _WORD *a2, _WORD *a3)
{
  int16_t result; // ax

  *a2 = *a1;
  result = a1[1];
  *a3 = result;
  return result;
}


//----- (0008F4CA) --------------------------------------------------------
int16_t *sub_8F4CA( int a1, int a2, int16_t *a3, _WORD *a4, int16_t *a5, int16_t *a6, char *a7)
{
  int16_t v7; // si
  int v8; // edx
  int16_t v9; // cx
  int16_t v10; // ax
  int16_t *result; // eax

  v7 = GetStringWidth_12066F((int)a7);
  strlen(a7);
  v8 = (10 * v7 / a2 + 9) / 10;
  v9 = GetFontHeight_122259();
  *a3 = v8 * a1;
  if ( v7 < (int16_t)(v8 * a1) )
    *a3 = v7;
  v10 = v8 + *a3;
  *a5 = v10;
  if ( v10 > v7 )
    *a5 = v7;
  *a4 = 0;
  result = a6;
  *a6 = v9;
  return result;
}


//----- (0008F548) --------------------------------------------------------
void sub_8F548(char *a1, char *a2, char *a3, int a4)
{
  int64_t v4; // rax
  int16_t v5; // cx
  int16_t v6; // si
  char *v7; // edi
  unsigned int v8; // eax
  _BYTE v12[44]; // [esp+10h] [ebp-54h] BYREF
  char v13[16]; // [esp+3Ch] [ebp-28h] BYREF
  char v14[16]; // [esp+4Ch] [ebp-18h] BYREF
  unsigned int v15; // [esp+5Ch] [ebp-8h]
  char v16; // [esp+60h] [ebp-4h]

  v4 = sprintf(a1, "%s.%s", a2, a3);
  v16 = 0;
  v15 = -2;
  v5 = 0;
  sprintf(v14, "%s.*", (char *)HIDWORD(v4));
  do
  {
    v6 = 0;
    sprintf(v14, "%s%2d.%s", a2, v5, a3);
    while ( v6 < 16 && v14[v6] )
    {
      if ( v14[v6] == 32 )
        v14[v6] = 48;
      ++v6;
    }
    if ( unknown_libname_1(v14, 0, v12) )
    {
      v7 = a1;
      v16 = 1;
LABEL_12:
      strcpy(v7, v14);
      goto LABEL_13;
    }
    v8 = sub_8F76D((int)v14);   /* wave 184: 8F5DD result */
    if ( v8 < v15 )
    {
      v7 = v13;
      v15 = v8;
      goto LABEL_12;
    }
LABEL_13:
    ++v5;
  }
  while ( !v16 && v5 < a4 );
  if ( !v16 )
    strcpy(a1, v13);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 139A4C: using guessed type int unknown_libname_1(_DWORD, _DWORD, _DWORD);


//----- (0008F625) --------------------------------------------------------
int GetFontCurrentColors_8F625(int a1)
{
  int result; // eax
  char *v3; // ebx
  char v4; // dl

  result = 0;
  do
  {
    v3 = (char *)(a1 + (int16_t)result);
    v4 = byte_1B3E7C[(int16_t)result++];
    *v3 = v4;
  }
  while ( (int16_t)result < 8 );
  return result;
}


//----- (0008F645) --------------------------------------------------------
int16_t GetFontCharSpacing_8F645()
{
  return fontCharSpacing_1B3EA6;
}
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;


//----- (0008F64C) --------------------------------------------------------
int16_t GetFontStyle_8F64C()
{
  return HIWORD(fontIndex_1B61E4);
}
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (0008F653) --------------------------------------------------------
void sub_8F653(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v6; // esi
  int v7; // ecx
  int v8; // eax
  int v9; // edx
  int v10; // ebx
  int v11; // eax
  int16_t v12; // dx
  int v13; // ecx
  _DWORD v14[5]; // [esp+0h] [ebp-1Ch]
  int v15; // [esp+14h] [ebp-8h]
  int v16; // [esp+18h] [ebp-4h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v6 = (int16_t)a1;
  v15 = a3 - a1 + 1;
  v16 = a4 - a2 + 1;
  v7 = (a5 - (int16_t)a1) * (a5 - (int16_t)a1);
  v14[4] = a6;
  v8 = (int16_t)a2;
  v9 = (a6 - (int16_t)a2) * (a6 - (int16_t)a2);
  v14[0] = v7 + v9;
  v10 = (a5 - ((int16_t)v15 + v6)) * (a5 - ((int16_t)v15 + v6));
  v11 = (a6 - ((int16_t)v16 + v8)) * (a6 - ((int16_t)v16 + v8));
  v14[1] = v10 + v9;
  v12 = 0;
  v14[2] = v11 + v7;
  v14[3] = v11 + v10;
  v13 = -999999;
  while ( 1 )
  {
    if ( v13 < v14[v12] )
      v13 = v14[v12];
    if ( ++v12 >= 4 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F322 je epilog funkce */
  }
}


//----- (0008F6DF) --------------------------------------------------------
char CopyHString_8F6DF( unsigned int a1, char *a2)
{
  char result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  strcpy(a2, GetHString_7A990(a1));
  return result;
}


//----- (0008F6F8) --------------------------------------------------------
char *CopyColorRamp_8F6F8( unsigned int a1, int a2, int a3, char *a4)
{
  char *result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  result = BuildColorRamp_8E5C5(a1, a2, a3);
  qmemcpy(a4, result, 8u);
  return result;
}


//----- (0008F72D) --------------------------------------------------------
int16_t GetFileDateTimeParts_8F72D(int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5, _WORD *a6, _WORD *a7)
{
  int *v7; // eax
  int16_t result; // ax

  v7 = GetFileDateTime_111660(a1);
  *a4 = *((_WORD *)v7 + 10);
  *a2 = *((_WORD *)v7 + 8);
  *a3 = *((_WORD *)v7 + 6);
  *a5 = *((_WORD *)v7 + 4);
  *a6 = *((_WORD *)v7 + 2);
  result = *(_WORD *)v7;
  *a7 = result;
  return result;
}


//----- (0008F76D) --------------------------------------------------------
/* wave 184: written from asm 8F76D-8F7D2 - the file time from GetFileDateTime_111660 in seconds
   (year since 1980, month, day, hour, minute, second; the low words of the tm fields) */
int sub_8F76D(int a1)
{
  int *v1 = GetFileDateTime_111660(a1);

  return ((int16_t)v1[5] - 1980) * 31536000
       + (int16_t)v1[4] * 2678400
       + (int16_t)v1[3] * 86400
       + (int16_t)v1[2] * 3600
       + (int16_t)v1[1] * 60
       + (int16_t)v1[0];
}


//----- (0008F7D7) --------------------------------------------------------
void ClearScreen_8F7D7()
{
  /* wave 184: 8F7DA jmp 8F276 */
  SetPageOff_124D41();
  TogglePagesWithAudio_1077D(Fill_128C32(0, 0, 639, 479, 0), 0, 639, 0);
}


//----- (0008F7DF) --------------------------------------------------------
void sub_8F7DF( int a1)
{
  int v2; // edx
  char *v3; // ebx
  char v4; // al
  int16_t v5; // ax
  int v6; // edx
  char v7; // bl
  int v8; // edx
  int v9; // ebx
  int v10; // eax
  char v11; // cl
  _BYTE v12[8]; // [esp+0h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    v3 = &v12[(int16_t)v2];
    v4 = byte_1B3E7C[(int16_t)v2++];
    *v3 = v4;
  }
  while ( (int16_t)v2 < 8 );
  v5 = 1;
  while ( 1 )
  {
    v6 = (uint8_t)v12[v5] + a1;
    if ( v6 >= 255 )
      LOBYTE(v6) = -1;
    v7 = v6;
    v8 = v5++;
    v12[v8] = v7;
    if ( v5 >= 8 )
    {
      v9 = 0;
      do
      {
        v10 = (int16_t)v9;
        v11 = v12[(int16_t)v9];
        fontColors1_1B3E88[(int16_t)v9++] = v11;
        byte_1B3E7C[v10] = v11;
      }
      while ( (int16_t)v9 < 8 );
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8EC6A je epilog funkce */
    }
  }
}


//----- (0008F855) --------------------------------------------------------
int16_t sub_8F855()
{
  int16_t result; // ax

  if ( (uint8_t)byte_19C324 >= 0x10u )
    byte_19C324 = 0;
  result = SetMouseList_123E6C((int)&unk_182248 + 12 * ((int)(uint8_t)byte_19C324 >> 2), 1);
  ++byte_19C324;
  return result;
}
// 19C324: using guessed type char byte_19C324;


//----- (0008F8DC) --------------------------------------------------------
char sub_8F8DC( unsigned int a1)
{
  char v1; // ah
  _BOOL1 v2; // zf

  v1 = 0;
  if ( a1 < 0x55u )
  {
    if ( a1 < 0x45u )
    {
      if ( a1 != 65 )
        goto LABEL_20;
      goto LABEL_19;
    }
    if ( a1 > 0x45u )
    {
      if ( a1 < 0x49u )
        goto LABEL_20;
      if ( a1 > 0x49u )
      {
        v2 = a1 == 79;
        goto LABEL_8;
      }
    }
LABEL_19:
    v1 = 1;
    goto LABEL_20;
  }
  if ( a1 <= 0x55u )
    goto LABEL_19;
  if ( a1 < 0x69u )
  {
    if ( a1 < 0x61u )
      goto LABEL_20;
    if ( a1 <= 0x61u )
      goto LABEL_19;
    v2 = a1 == 101;
  }
  else
  {
    if ( a1 <= 0x69u )
      goto LABEL_19;
    if ( a1 < 0x6Fu )
      goto LABEL_20;
    if ( a1 <= 0x6Fu )
      goto LABEL_19;
    v2 = a1 == 117;
  }
LABEL_8:
  if ( v2 )
    goto LABEL_19;
LABEL_20:
  if ( language_199CAE == 2 )
  {
    if ( a1 < 0x3Du )
    {
      if ( a1 < 0x23u || a1 > 0x24u && a1 != 38 )
        return v1;
      return 1;
    }
    if ( a1 <= 0x3Eu )
      return 1;
    if ( a1 < 0x5Du )
    {
      if ( a1 != 91 )
        return v1;
      return 1;
    }
    if ( a1 <= 0x5Du )
      return 1;
    if ( a1 >= 0x7Bu )
    {
      if ( a1 > 0x7Du )
        return v1;
      return 1;
    }
  }
  return v1;
}
// 199CAE: using guessed type char language_199CAE;


//----- (0008F950) --------------------------------------------------------
int16_t sub_8F950(int a1, unsigned int a2, int a3)
{
  int16_t i; // dx
  _BYTE *v5; // eax
  int v6; // ecx
  int16_t result; // ax

  for ( i = 1; ; ++i )
  {
    result = a2;
    if ( i >= a2 )
      break;
    v5 = (_BYTE *)(a1 + i);
    v6 = (uint8_t)*v5 + a3;
    if ( v6 >= 0 )
    {
      if ( v6 <= 255 )
        *v5 += a3;
      else
        *v5 = -1;
    }
    else
    {
      *v5 = 0;
    }
  }
  return result;
}


//----- (0008F99A) --------------------------------------------------------
void sub_8F99A(char *a1, char *a2)
{
  char v3; // al
  char *v4; // edi
  char *v5; // edi
  char v6; // al
  char *v7; // edi
  char *v8; // edi
  char *v9; // [esp-4h] [ebp-44h] BYREF
  char v10[20]; // [esp+0h] [ebp-40h] BYREF
  char v11[20]; // [esp+14h] [ebp-2Ch] BYREF
  char v12[8]; // [esp+28h] [ebp-18h] BYREF
  char v13; // [esp+30h] [ebp-10h] BYREF
  char v14; // [esp+31h] [ebp-Fh]
  char v15; // [esp+32h] [ebp-Eh]
  char *v16; // [esp+38h] [ebp-8h]
  int v17; // [esp+3Ch] [ebp-4h]

  v16 = a2;
  v17 = 0;
  strcpy(v12, ".LOG");
  StrUpper_132F5C((int)a2);
  do
  {
    v9 = v10;
    strcpy(v10, v16);
    itoa((int16_t)v17, &v13, 10, a1);
    if ( (int16_t)v17 < 10 )
    {
      v3 = v13;
      v15 = 0;
      v13 = 48;
      v14 = v3;
    }
    /* vlna 73: puvodne `v9 = v10; v4 = (char *)&v9 + 3;` -
       v asm lezi v9 tesne pred bufferem v10, takze &v9+4 je
       v10[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
       8 B, takze &v9+3 miri DOVNITR ukazatele. */
    v4 = (char *)v10;
    while ( *v4 )
      ++v4;
    strcpy(v4, &v13);
    /* vlna 73: puvodne `v9 = v10; v5 = (char *)&v9 + 3;` -
       v asm lezi v9 tesne pred bufferem v10, takze &v9+4 je
       v10[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
       8 B, takze &v9+3 miri DOVNITR ukazatele. */
    v5 = (char *)v10;
    while ( *v5 )
      ++v5;
    strcpy(v5, v12);
    v9 = v11;
    strcpy(v11, v10);
    FindMoxSetPath_1114D7(v11, v10);
    if ( strcmp(v11, v10) )
      goto LABEL_11;
    ++v17;
  }
  while ( (int16_t)v17 <= 99 );
  v17 = 99;
LABEL_11:
  HIBYTE(v9) = HIBYTE(a1);
  strcpy(a1, v16);
  itoa((int16_t)v17, &v13, 10, a1);
  if ( (int16_t)v17 < 10 )
  {
    v6 = v13;
    v15 = 0;
    v13 = 48;
    v14 = v6;
  }
  v9 = a1;
  v7 = a1 - 1;
  do
    ++v7;
  while ( *v7 );
  strcpy(v7, &v13);
  v8 = v9 - 1;
  do
    ++v8;
  while ( *v8 );
  strcpy(v8, aDat);
  StrUpper_132F5C((int)a1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E987 je epilog funkce */
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);


//----- (0008FACF) --------------------------------------------------------
int sub_8FACF( int a1, int a2)
{
  int v2; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1 / (int16_t)a2;
  if ( a1 % (int16_t)a2 > 0 )
    ++v2;
  return a2 * v2;
}


//----- (0008FAF6) --------------------------------------------------------
_BOOL1 sub_8FAF6( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a8 = (int16_t)a8;   /* wave 185: the stack word arg_C is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  return (a1 >= a5 && a1 <= a7 || a3 >= a5 && a3 <= a7 || a1 <= a5 && a3 >= a5 || a1 <= a7 && a3 >= a7)
      && (a2 >= a6 && a2 <= a8 || a4 >= a6 && a4 <= a8 || a2 <= a6 && a4 >= a6 || a2 <= a8 && a4 >= a8);
}


//----- (0008FB65) --------------------------------------------------------
int sub_8FB65( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return a1 * a2 / 30;
}


//----- (0008FB79) --------------------------------------------------------
void sub_8FB79()
{
  int v0; // ebx
  char *v1; // edi
  int v2; // edx
  char *v3; // ecx
  int v4; // [esp-10h] [ebp-30h]
  int v5; // [esp-8h] [ebp-28h]
  _DWORD v6[8]; // [esp+0h] [ebp-20h]

  v0 = 1;
  v1 = (char *)LbxLoad_126ABD((int)aDisplayLbx, 0);
  v6[0] = v1;
  v2 = 0;
  _wcpp_1_unwind_leave(0, 0, "0> %s", v1);
  while ( 1 )
  {
    while ( v1[(int16_t)v2] )
      ++v2;
    while ( 1 )
    {
      v3 = &v1[(int16_t)v2];
      if ( *v3 )
        break;
      ++v2;
    }
    v5 = (int16_t)v0;
    v4 = (int16_t)v0++;
    v6[v5] = v3;
    _wcpp_1_unwind_leave(0, v4, "%d> %s", v5, &v1[(int16_t)v2]);
    if ( (int16_t)v0 >= 8 )
    {
      DebugPause_6497C();
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E803 je epilog funkce */
    }
  }
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);


//----- (0008FBEF) --------------------------------------------------------
void sub_8FBEF(char *a1, char *a2)
{
  unsigned int v3; // kr04_4
  int16_t v4; // si
  unsigned int v5; // kr08_4
  int16_t i; // ax
  _BOOL1 j; // cl
  char *v8; // edi
  int16_t v9; // [esp+8h] [ebp-Ch]

  v3 = strlen(a1) + 1;
  v4 = 0;
  v5 = strlen(a2) + 1;
  for ( i = 0; i < (int16_t)(v3 - 1); ++i )
  {
    v9 = 0;
    for ( j = 0; v9 < (int16_t)(v5 - 1) && !j; j = a1[i] == a2[v9++] )
      ;
    if ( !j )
    {
      v8 = (char *)&a1[v4++];
      *v8 = a1[i];
    }
  }
  a1[v4] = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8E987 je epilog funkce */
}


//----- (0008FC82) --------------------------------------------------------
int16_t sub_8FC82(
        int a1, int a2,
        int a3, int a4, int a5,
        int a6,
        int a7, unsigned int a8,
        int16_t *a9)
{
  int16_t result; // ax
  int16_t v11; // bx
  int16_t i; // dx
  int16_t v13; // [esp+0h] [ebp-1Ch]
  int16_t v14; // [esp+4h] [ebp-18h]
  _WORD *v15; // [esp+Ch] [ebp-10h]
  int16_t v16; // [esp+14h] [ebp-8h]
  char v17; // [esp+18h] [ebp-4h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v13 = a3;   /* wave 181: v13 saved by the prologue (push ebx) */
  v14 = a1;   /* wave 181: v14 saved by the prologue (push eax) */
  v16 = *a9;
  result = a9[1];
  if ( a5 )
  {
    v14 = 0;
    a4 = a9[1];
    a2 = 0;
    v13 = *a9;
  }
  v11 = a2;
  v15 = a9 + 8;
  while ( v11 < a4 )
  {
    for ( result = v14; result < v13; ++result )
    {
      v17 = *((_BYTE *)v15 + v11 * v16 + result);
      for ( i = 0; i < a8; ++i )
      {
        if ( v17 == *(_BYTE *)(i + a6) )
        {
          v17 = *(_BYTE *)(i + a7);
          *((_BYTE *)v15 + v11 * v16 + result) = v17;
        }
      }
    }
    ++v11;
  }
  return result;
}


//----- (0008FD21) --------------------------------------------------------
char *sub_8FD21(char *a1, int a2, int a3)
{
  char *result; // eax
  unsigned int v6; // kr04_4
  int16_t i; // dx

  result = 0;
  v6 = strlen(a1) + 1;
  for ( i = 0; i < (int16_t)(v6 - 1); ++i )
  {
    result = (char *)&a1[i];
    if ( *result == a2 )
      *result = a3;
  }
  return result;
}


//----- (0008FD56) --------------------------------------------------------
void RestoreWindowAndClipping_8FD56( int a1)
{
  RestoreWindow_128B98();
  if ( a1 )
    EnableClipping_12B634();
  else
    DisableClipping_12B65C();
}


//----- (0008FD71) --------------------------------------------------------
int16_t SaveWindowAndClipping_8FD71(_WORD *a1)
{
  int16_t result; // ax

  SaveWindow_128B49();
  result = clippingEnabled_1845D8;
  *a1 = clippingEnabled_1845D8;
  return result;
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;


//----- (0008FD84) --------------------------------------------------------
int sub_8FD84( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return ((int16_t)(10 * a1 / 3) + 5) / 10;
}


//----- (0008FDA1) --------------------------------------------------------
void FitFontToWidth_8FDA1(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int16_t v8; // [esp+0h] [ebp-8h]
  char v9; // [esp+4h] [ebp-4h]

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v9 = 0;
  v8 = a4;
  if ( a5 == -1 )
    a5 = 0;
  while ( 1 )
  {
    SetFontStyle_120BB5(a3, a2);
    SetFontCharSpacing_120E8C(a4);
    fontEffect_1B3E86 = a5;
    if ( (int16_t)GetStringWidth_12066F(a1) < a6 || (--a4, a4 < 1) && (--a3, a4 = v8, a3 < a7) )
      v9 = 1;
    // vlna 58: `JUMPOUT` je NO-OP, takze tahle smycka NIKDY neskoncila a
    // hra pri HALL OF FAME zamrzla (hlidac ji nachytal presne tady).
    // `loc_8F542` je jen sdileny epilog - viz tools/jumpout_report.txt.
    if ( v9 )
      return;
  }
}
// 1B3E86: using guessed type int16_t fontEffect_1B3E86;


//----- (0008FE0A) --------------------------------------------------------
int sub_8FE0A(int a1)
{
  int v2; // ebx
  int result; // eax
  char v4; // cl

  v2 = 0;
  do
  {
    result = (int16_t)v2;
    v4 = *(_BYTE *)(a1 + (int16_t)v2);
    fontColors1_1B3E88[(int16_t)v2++] = v4;
    byte_1B3E7C[result] = v4;
  }
  while ( (int16_t)v2 < 8 );
  return result;
}


//----- (0008FE2E) --------------------------------------------------------
int16_t ResetFontCharSpacing_8FE2E()
{
  int16_t result; // ax

  result = word_1B43B8[SHIWORD(fontIndex_1B61E4)];
  fontCharSpacing_1B3EA6 = result;
  return result;
}
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B43B8: using guessed type int16_t word_1B43B8[];
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (0008FE44) --------------------------------------------------------
int sub_8FE44(int a1, int a2)
{
  if ( a2 <= 0 )
    return 0;
  else
    return (1000 * a1 / a2 + 5) / 10;
}


//----- (0008FE65) --------------------------------------------------------
unsigned int sub_8FE65(char *a1, const char *a2)
{
  char *v2; // eax

  v2 = strstr(a1, a2);   /* wave 182: 0x8FE6A strstr_(eax = a1, edx = a2) */
  if ( v2 )
    return (unsigned int)(v2 - a1);
  else
    return strlen(a1);
}


//----- (0008FE88) --------------------------------------------------------
void sub_8FE88(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int16_t *a8)
{
  int16_t i; // bx
  int16_t j; // ax
  int16_t v10; // [esp+4h] [ebp-1Ch]
  int16_t v11; // [esp+8h] [ebp-18h]
  _WORD *v12; // [esp+10h] [ebp-10h]
  int16_t v13; // [esp+14h] [ebp-Ch]
  char v14; // [esp+18h] [ebp-8h]
  char v15; // [esp+1Ch] [ebp-4h]

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_1C (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_20 (word ptr): read as a word */
  v10 = a3;   /* wave 181: v10 saved by the prologue (push ebx) */
  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  v13 = *a8;
  v12 = a8 + 8;
  while ( a2 < a4 )
  {
    for ( i = v11; i < v10; ++i )
    {
      v14 = 0;
      v15 = *((_BYTE *)v12 + v13 * a2 + i);
      for ( j = 0; j < a7 && !v14; ++j )
      {
        if ( v15 == *(_BYTE *)(j + a5) )
        {
          v14 = 1;
          *((_BYTE *)v12 + v13 * a2 + i) = *(_BYTE *)(j + a6);
        }
      }
    }
    ++a2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F4B4 je epilog funkce */
}


//----- (0008FF08) --------------------------------------------------------
void sub_8FF08( int a1, int a2, int a3, int a4, int a5, int a6, int16_t *a7)
{
  int16_t i; // cx
  _BYTE *v10; // eax
  int16_t v11; // [esp+Ch] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a6 = (int8_t)a6;   /* wave 185: the stack byte arg_4 is read as a byte */
  v11 = *a7;
  if ( a5 )
  {
    a4 = a7[1];
    a1 = 0;
    a2 = 0;
    a3 = *a7;
  }
  while ( a2 < a4 )
  {
    for ( i = a1; i < a3; ++i )
    {
      v10 = (char *)a7 + v11 * a2 + i + 16;
      if ( *v10 )
        *v10 += a6;
    }
    ++a2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F542 je epilog funkce */
}


//----- (0008FF7E) --------------------------------------------------------
void sub_8FF7E( int a1, int a2, int a3, int a4, int a5, int a6, unsigned int a7, unsigned int a8,
        int16_t *a9)
{
  int16_t i; // cx
  int16_t j; // bx
  uint8_t *v13; // eax
  uint8_t v14; // dl
  int16_t v15; // [esp+Ch] [ebp-8h]

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a6 = (int8_t)a6;   /* wave 185: the stack byte arg_4 is read as a byte */
  v15 = *a9;
  if ( a5 )
  {
    a3 = *a9;
    a4 = a9[1];
    a1 = 0;
    a2 = 0;
  }
  for ( i = a2; i < a4; ++i )
  {
    for ( j = a1; j < a3; ++j )
    {
      v13 = (uint8_t *)a9 + j + i * v15 + 16;
      v14 = *v13;
      if ( *v13 >= a7 && v14 < a8 )
        *v13 = a6 + v14;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8FD1B je epilog funkce */
}


//----- (00090006) --------------------------------------------------------
char ShadeRectClipped_90006( int a1, int a2, int a3, int a4)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( a1 < SHIWORD(dword_1BBA4A) )
      a1 = HIWORD(dword_1BBA4A);
    if ( a2 < SHIWORD(dword_1BBA4E) )
      a2 = HIWORD(dword_1BBA4E);
    if ( a3 > (int16_t)dword_1BBA4E )
      a3 = dword_1BBA4E;
    if ( a4 > (int16_t)dword_1BBA52 )
      a4 = dword_1BBA52;
  }
  return RemapRect_12991D(a1, a2, a3, a4, 0);
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00090089) --------------------------------------------------------
int sub_90089( int a1, int a2, int a3, int a4)
{
  int16_t v5; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v5 = GetStringWidth_12066F(a4);
  return sub_900CE((int16_t)(a1 - v5 / 2), a2, a3, a4);
}


//----- (000900CE) --------------------------------------------------------
int sub_900CE(int a1, int a2, int a3, int a4)
{
  int16_t v4; // di
  int v5; // edx
  char *v6; // esi
  char v7; // al
  int v8; // eax
  int v9; // edx
  int v10; // esi
  int v11; // eax
  char v12; // bl
  int v13; // esi
  int v14; // eax
  char v15; // bl
  _BYTE v17[8]; // [esp+0h] [ebp-28h] BYREF
  _BYTE v18[8]; // [esp+8h] [ebp-20h] BYREF
  _BYTE *v19; // [esp+10h] [ebp-18h]
  _BYTE *v20; // [esp+14h] [ebp-14h]
  _BYTE *v21; // [esp+18h] [ebp-10h]
  int v22; // [esp+1Ch] [ebp-Ch]
  int v23; // [esp+20h] [ebp-8h]
  int v24; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = a1;
  v22 = a2;
  v23 = a1 + 1;
  v24 = a2 + 1;
  v5 = 0;
  v21 = v18;
  do
  {
    v6 = &v21[(int16_t)v5];
    v7 = byte_1B3E7C[(int16_t)v5++];
    *v6 = v7;
  }
  while ( (int16_t)v5 < 8 );
  v17[0] = v18[0];
  v8 = 1;
  do
  {
    v9 = (int16_t)v8++;
    v17[v9] = a3;
  }
  while ( (int16_t)v8 < 8 );
  v19 = v17;
  v10 = 0;
  do
  {
    v11 = (int16_t)v10;
    v12 = v17[(int16_t)v10];
    fontColors1_1B3E88[(int16_t)v10++] = v12;
    byte_1B3E7C[v11] = v12;
  }
  while ( (int16_t)v10 < 8 );
  Print_1212B3(v23, v24, a4);
  v20 = v18;
  v13 = 0;
  do
  {
    v14 = (int16_t)v13;
    v15 = v18[(int16_t)v13];
    fontColors1_1B3E88[(int16_t)v13++] = v15;
    byte_1B3E7C[v14] = v15;
  }
  while ( (int16_t)v13 < 8 );
  return Print_1212B3(v4, v22, a4);
}


//----- (00090184) --------------------------------------------------------
void sub_90184( int a1, int a2, int a3, int a4, unsigned int a5, unsigned int a6, unsigned int a7)
{
  int16_t v7; // di
  int v8; // edx
  int16_t v9; // ax
  int16_t v10; // [esp+0h] [ebp-10h]
  int16_t v11; // [esp+4h] [ebp-Ch]
  int16_t v12; // [esp+8h] [ebp-8h]
  int16_t i; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  v7 = a3;
  v11 = a4;
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( a1 < SHIWORD(dword_1BBA4A) )
      v10 = HIWORD(dword_1BBA4A);
    if ( a2 < SHIWORD(dword_1BBA4E) )
      a2 = HIWORD(dword_1BBA4E);
    if ( a3 > (int16_t)dword_1BBA4E )
      v7 = dword_1BBA4E;
    if ( a4 > (int16_t)dword_1BBA52 )
      v11 = dword_1BBA52;
  }
  v12 = 0;
  for ( i = a2; i < v11 + 1; ++i )
  {
    v8 = v12 % 3;
    if ( v8 )
    {
      if ( v8 == 1 )
        v9 = a6;
      else
        v9 = a7;
    }
    else
    {
      v9 = a5;
    }
    DrawLine_134D2D(v10, i, v7, i, v9);
    ++v12;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8F542 je epilog funkce */
}
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0009023B) --------------------------------------------------------
int16_t sub_9023B( int a1, int a2, int a3, int a4, int a5, int a6,
        int a7,
        int a8, int a9,
        _WORD *a10,
        int a11,
        _WORD *a12)
{
  int16_t i; // di
  int16_t v13; // ax
  int64_t v15; // [esp-Ch] [ebp-24h]
  int v17; // [esp+10h] [ebp-8h] BYREF
  int v18; // [esp+14h] [ebp-4h] BYREF

  a9 = (int16_t)a9;   /* wave 185: the stack word arg_10 is read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_14 (word ptr): read as a word */
  SetWindow_128AB6(a5 + a1, a6 + a2, a5 + a1 + a3, (int16_t)(a6 + a2 + a4));
  if ( currentScreen_199A08 == 1 )
    *a10 = -1000;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    sub_911D5(i, a1, a2, a3, a4, a5, a6, a9, &v18, &v17);
    if ( a9 )
      v13 = AddHiddenField_11438B(v18 - 3, v17 - 3, v18 + 8, v17 + 9, &unk_179A78, 41);
    else
      v13 = AddHiddenField_11438B(v18, v17, v18 + 5, v17 + 5, &unk_179A78, 41);
    *(_WORD *)(a11 + 2 * i) = v13;
  }
  if ( currentScreen_199A08 == 1 )
  {
    HIDWORD(v15) = &word_19996A;
    LODWORD(v15) = &word_199968;
    *a12 = sub_114DCA(a5 + a1, a6 + a2, 1, 1, a3, a4, v15, 0);
  }
  return ResetWindow_128BE7();
}
// 199968: using guessed type int16_t word_199968;
// 19996A: using guessed type int16_t word_19996A;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A08: using guessed type int16_t currentScreen_199A08;


//----- (00090371) --------------------------------------------------------
void sub_90371( int a1, int a2, int a3, int a4, int a5, int a6,
        int a7,
        int a8, int a9,
        int a10)
{
  int16_t i; // di
  int16_t v11; // ax
  int v13; // [esp+10h] [ebp-8h] BYREF
  int v14; // [esp+14h] [ebp-4h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a9 = (int16_t)a9;   /* wave 185: the stack word arg_10 is read as a word */
  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_10 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_14 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_18 (word ptr): read as a word */
  for ( i = 0; i < numStars_19999A; ++i )
  {
    sub_911D5(i, a1, a2, a3, a4, a5, a6, a9, &v13, &v14);
    if ( a9 )
      v11 = AddHiddenField_11438B(v13 - 3, v14 - 3, v13 + 8, v14 + 9, &unk_179A78, 41);
    else
      v11 = AddHiddenField_11438B(v13, v14, v13 + 5, v14 + 5, &unk_179A78, 41);
    *(_WORD *)(a10 + 2 * i) = v11;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9042A je epilog funkce */
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00090430) --------------------------------------------------------
void sub_90430()
{
  int16_t i; // bx
  int16_t v1; // ax

  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  for ( i = 0; i < 5; ++i )
  {
    sub_9086B(word_1992E8[i]);
    if ( !word_1992E8[i] && word_192FDE[0] > word_1992C0[0] )
      sub_A4F58();
    if ( word_1992E8[i] == 2 && word_193016 > word_1992C4 )
    {
      v1 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
      if ( v1 == -1 )
        ResetMapFields_91A40();
      else
        sub_6FF08(v1, word_192FDC[34] == 0);   /* 904D9 setz dl - word_193020 */
    }
  }
  ResetWindow_128BE7();
  DisableClipping_12B65C();
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 193016: using guessed type int16_t word_193016;
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992C4: using guessed type int16_t word_1992C4;
// 1992E8: using guessed type int16_t word_1992E8[5];
// 1999B8: using guessed type int16_t word_1999B8;


//----- (000904FD) --------------------------------------------------------
int16_t sub_904FD( int a1)
{
  int16_t v1; // di
  int16_t v2; // si
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = word_193038;
  v2 = word_19303A;
  if ( a1 )
    word_193040 = (uint16_t)AddButtonField_1151B0(
                                      word_193048 + word_193038 + 245,
                                      word_19303A + word_19304A + 234,
                                      (int)&unk_179A78,
                                      (_WORD *)dword_1930BC,
                                      &unk_179A78,
                                      41);
  word_19303E = AddHiddenField_11438B(v1 + 1, v2 + 1, v1 + word_193044, v2 + word_193046, &unk_179A78, 0);
  word_193042 = -1000;
  result = word_193016 > word_1992C4;
  if ( word_193016 > word_1992C4 )
    return sub_905B8(3);
  return result;
}
// 193016: using guessed type int16_t word_193016;
// 193038: using guessed type int16_t word_193038;
// 19303A: using guessed type int16_t word_19303A;
// 19303E: using guessed type int16_t word_19303E;
// 193040: using guessed type int16_t word_193040;
// 193042: using guessed type int16_t word_193042;
// 193044: using guessed type int16_t word_193044;
// 193046: using guessed type int16_t word_193046;
// 193048: using guessed type int16_t word_193048;
// 19304A: using guessed type int16_t word_19304A;
// 1930BC: using guessed type int dword_1930BC;
// 1992C4: using guessed type int16_t word_1992C4;


//----- (000905B8) --------------------------------------------------------
int sub_905B8( int a1)
{
  int v1; // esi
  int16_t v2; // dx
  int result; // eax
  int16_t v4; // [esp+0h] [ebp-10h] BYREF
  int16_t v5; // [esp+4h] [ebp-Ch] BYREF
  int16_t v6; // [esp+8h] [ebp-8h] BYREF
  int16_t v7; // [esp+Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  sub_91776(a1, &v5, &v6, &v7, &v4);
  v2 = AddHiddenField_11438B(v5, v6, v7, v4, &unk_179A78, 0);
  result = 28 * v1;
  word_192FEE[14 * v1] = v2;
  return result;
}
// 192FEE: using guessed type int16_t word_192FEE[];


//----- (00090605) --------------------------------------------------------
int sub_90605( int a1, int a2)
{
  int v3; // eax
  int v4; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 14 * a1;
  v4 = 0;
  if ( a2 == word_192FEA[v3]
    || a2 == word_192FEE[v3]
    || a1 == word_192FF8 && a2 == word_19997A
    || a1 == word_193014 && (a2 == word_199A00 || a2 == word_199982) )
  {
    return 1;
  }
  return v4;
}
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEE: using guessed type int16_t word_192FEE[];
// 192FF8: using guessed type int16_t word_192FF8;
// 193014: using guessed type int16_t word_193014;
// 19997A: using guessed type int16_t word_19997A;
// 199982: using guessed type int16_t word_199982;
// 199A00: using guessed type int16_t word_199A00;


//----- (00090658) --------------------------------------------------------
int sub_90658()
{
  return DrawFrame_1297C3(word_1906C8[6 * word_19990E] + 4, word_1906CA[6 * word_19990E] + 2, 11, 11, 1, 141);
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 19990E: using guessed type int16_t word_19990E;


//----- (0009068F) --------------------------------------------------------
int sub_9068F()
{
  return DrawFrame_1297C3(
           10 * (1000 * *(int16_t *)(113 * selectedStar_199960 + stars_19306C + 15) / mapScaleMax_1999A0) / 1659 + 10,
           10 * (1000 * *(int16_t *)(113 * selectedStar_199960 + stars_19306C + 17) / mapScaleMax_1999A0) / 2197 + 47,
           11,
           12,
           1,
           113);
}
// 19306C: using guessed type int stars_19306C;
// 199960: using guessed type int16_t selectedStar_199960;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (0009070A) --------------------------------------------------------
int sub_9070A( int a1, int a2, int a3, int a4)
{
  int16_t v5; // [esp-4h] [ebp-10h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( word_19C540 == word_19C53E )
    v5 = (uint8_t)byte_19C548 + 110;
  else
    v5 = 30;
  return DrawFrame_1297C3(
           a1 + 306 + 10 * (1000 * *(int16_t *)(113 * word_19C53E + stars_19306C + 15) / mapScaleMax_1999A0) / a3 - 5,
           a2 + 235 + 10 * (1000 * *(int16_t *)(113 * word_19C53E + stars_19306C + 17) / mapScaleMax_1999A0) / a4 - 5,
           11,
           12,
           1,
           v5);
}
// 19306C: using guessed type int stars_19306C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C540: using guessed type int16_t word_19C540;
// 19C548: using guessed type char byte_19C548;


//----- (000907CE) --------------------------------------------------------
void sub_907CE()
{
  int v0; // ebx
  int v1; // ecx
  int v2; // ebx

  /* wave 184: 9082E jmp 906EA */
  v0 = stars_19306C + 113 * selectedStar_199960;
  v1 = 1000 * *(int16_t *)(v0 + 15) / mapScaleMax_1999A0;
  v2 = 1000 * *(int16_t *)(v0 + 17) / mapScaleMax_1999A0;
  DrawFrame_1297C3((int16_t)(10 * v1 / 1591 + 306 - 5), (int16_t)(10 * v2 / 2366 + 235 - 5), 11, 12, 1, 113);
}
// 19306C: using guessed type int stars_19306C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (00090833) --------------------------------------------------------
int sub_90833( int a1)
{
  int v2; // ebx
  int16_t v3; // cx
  int i; // eax

  v2 = 255;
  v3 = 0;
  for ( i = 0; (int16_t)i < 5 && !v3; ++i )
  {
    if ( a1 == word_1992E8[(int16_t)i] )
    {
      v3 = 1;
      v2 = i;
    }
  }
  return v2;
}
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (0009086B) --------------------------------------------------------
int16_t sub_9086B( int a1)
{
  int v2; // eax
  int v3; // edx
  int v4; // edx
  int v5; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 28 * a1;
  /* vlna 156: word_192FEC uz je adresa pole, & se zahazuje */
  *(int16_t *)((char *)word_192FEC + v2) = -1000;
  *(int16_t *)((char *)word_192FEA + v2) = -1000;
  *(int16_t *)((char *)word_192FEE + v2) = -1000;
  if ( a1 )
  {
    if ( a1 == 1 )
    {
      word_19997A = -1000;
      LOWORD(v2) = 0;
      while ( (int16_t)v2 < numStars_19999A )
      {
        v4 = (int16_t)v2;
        LOWORD(v2) = v2 + 1;
        word_190178[v4] = -1000;
      }
    }
    else if ( a1 == 2 )
    {
      word_19994E = -1000;
      word_199950 = -1000;
      word_199A00 = -1000;
      word_193024 = -1000;
      word_193022 = -1000;
      LOWORD(v2) = word_193016 > word_1992C4;
      if ( word_193016 > word_1992C4 )
      {
        LOWORD(v2) = 0;
        while ( (int16_t)v2 < word_199BB8 )
        {
          v5 = 9 * (int16_t)v2;
          LOWORD(v2) = v2 + 1;
          *(int16_t *)((char *)&word_197FC1 + v5) = -1000;
        }
      }
    }
  }
  else
  {
    LOWORD(v2) = 0;
    do
    {
      v3 = (int16_t)v2;
      LOWORD(v2) = v2 + 1;
      word_1992D4[v3] = -1000;
    }
    while ( (int16_t)v2 < 5 );
  }
  return v2;
}
// 190178: using guessed type int16_t word_190178[72];
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEC: using guessed type int16_t word_192FEC;
// 192FEE: using guessed type int16_t word_192FEE[];
// 193016: using guessed type int16_t word_193016;
// 193022: using guessed type int16_t word_193022;
// 193024: using guessed type int16_t word_193024;
// 197FC1: using guessed type int16_t word_197FC1;
// 1992C4: using guessed type int16_t word_1992C4;
// 1992D4: using guessed type int16_t word_1992D4[10];
// 19994E: using guessed type int16_t word_19994E;
// 199950: using guessed type int16_t word_199950;
// 19997A: using guessed type int16_t word_19997A;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A00: using guessed type int16_t word_199A00;
// 199BB8: using guessed type int16_t word_199BB8;


//----- (00090945) --------------------------------------------------------
void sub_90945( int a1, int a2)
{
  int v4; // ebx
  int v5; // ecx
  _BOOL2 v6; // ax
  int v7; // [esp-20h] [ebp-24h]
  int v8; // [esp-8h] [ebp-Ch]
  int v9; // [esp-4h] [ebp-8h]
  int v10; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 0;
  do
  {
    v10 = (int16_t)v4;
    v5 = word_1992E8[(int16_t)v4];
    v9 = word_192FEE[14 * v5];
    v8 = word_192FEC[14 * v5];
    v6 = sub_918D5(word_1992E8[(int16_t)v4]);
    v7 = (int16_t)a2;
    ++v4;
    ++a2;
    _wcpp_1_unwind_leave(
      a1,
      v7,
      "(%d) Order: %d  Flag: %d  Sel: %d  Canc: %d  Whole: %d",
      v10,
      v5,
      word_192FDE[14 * v5],
      v6,
      v8,
      v9);
  }
  while ( (int16_t)v4 < 5 );
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x909A9 je epilog funkce */
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FEC: using guessed type int16_t word_192FEC[];
// 192FEE: using guessed type int16_t word_192FEE[];
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (000909AF) --------------------------------------------------------
int sub_909AF()
{
  int result; // eax

  if ( selectedStar_199960 > -1 )
    sub_9068F();
  result = word_19990E;
  if ( word_19990E > -1 )
  {
    result = sub_78ABA(word_19990E);
    if ( (int16_t)result > -1 && (_WORD)result != word_1999D8 )
      return sub_90658();
  }
  return result;
}
// 19990E: using guessed type int16_t word_19990E;
// 199960: using guessed type int16_t selectedStar_199960;
// 1999D8: using guessed type int16_t word_1999D8;


//----- (000909FA) --------------------------------------------------------
int sub_909FA( int a1, int a2, int a3, int a4)
{
  int result; // eax
  int v5; // eax
  int16_t v6; // ax
  int16_t v7; // bx
  int16_t v8; // dx
  int v9; // eax
  int16_t v10; // si
  int v11; // eax
  uint16_t v12; // ax
  char *v13; // eax
  char *v14; // esi
  int v15; // [esp-Ch] [ebp-58h]
  int v16; // [esp-8h] [ebp-54h]
  int v17; // [esp-4h] [ebp-50h]
  char v21[40]; // [esp+10h] [ebp-3Ch] BYREF
  char v22[8]; // [esp+38h] [ebp-14h] BYREF
  int v23; // [esp+40h] [ebp-Ch]
  int v24; // [esp+44h] [ebp-8h]
  _BOOL1 v25; // [esp+48h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_40 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_44 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_48 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_4C (word ptr): read as a word */
  v25 = sub_941BB();
  result = selectedStar_199960;
  if ( selectedStar_199960 > -1 )
  {
    v5 = stars_19306C + 113 * selectedStar_199960;
    v24 = 466;
    v23 = 418;
    if ( *(char *)(v5 + 20) <= -1 || *(char *)(v5 + 20) >= 8 )
    {
      v7 = 38;
      v8 = 33;
    }
    else
    {
      v6 = (uint8_t)byte_10010[*(uint8_t *)((uint8_t*)players_197F98 + 3753 * *(char *)(v5 + 20) + 38)];
      if ( v6 == 32 )
      {
        v7 = 22;
        v8 = 8;
      }
      else
      {
        v7 = v6 + 5;
        v8 = v6 + 1;
      }
    }
    CopyColorRamp_8F6F8(3u, v8, v7, v22);
    sub_907CE();
    SetFontStyle_120BB5(3, (int)v22);
    if ( IsStarExploredBy_79E32(currentPlayer_19999C, selectedStar_199960) || IsPlayerOmniscient_79E06(currentPlayer_19999C) || StarHasContactedColony_78F4B(selectedStar_199960) )
    {
      v9 = stars_19306C + 113 * selectedStar_199960;
      v10 = *(char *)(currentPlayer_19999C + v9 + 66);
      if ( *(char *)(currentPlayer_19999C + v9 + 66) != -1 && HasColonyAtStar_79D1C(currentPlayer_19999C, selectedStar_199960) )
      {
        v11 = leaders_1930DC + 59 * v10;
        if ( *(char *)(v11 + 55) <= 0 )
        {
          sprintf(
            v21,
            "%s (%s)",
            (char *)(stars_19306C + 113 * selectedStar_199960),
            (char *)(leaders_1930DC + 59 * v10));
        }
        else
        {
          v17 = *(char *)(v11 + 55);
          v16 = leaders_1930DC + 59 * v10;
          v15 = stars_19306C + 113 * selectedStar_199960;
          if ( *(_BYTE *)(v11 + 55) == 1 )
            v12 = 146;
          else
            v12 = 147;
          v13 = GetHString_7A990(v12);
          sprintf(v21, v13, v15, v16, v17);
        }
        goto LABEL_22;
      }
      v14 = (char *)(113 * selectedStar_199960 + stars_19306C);
    }
    else
    {
      v14 = GetHString_7A990(0x94u);
    }
    strcpy(v21, v14);
LABEL_22:
    FitFontToWidth_8FDA1((int)v21, (int)v22, 3, 2, 0, 203, 1);
    result = PrintCentered_1210FD(v24, v23, (int)v21);
  }
  if ( !v25 )
  {
    result = word_19C53E;
    if ( word_19C53E > -1 )
      return sub_9070A(a1, a2, a3, a4);
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199960: using guessed type int16_t selectedStar_199960;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19C53E: using guessed type int16_t word_19C53E;


//----- (00090C4F) --------------------------------------------------------
void DrawGalaxyMinimap_90C4F(
        int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
        int a9, int a10, int a11, int a12)
{
  int i; // eax
  char v13; // dl
  int16_t v14; // bx
  int16_t v15; // di
  int16_t v16; // ax
  int j; // eax
  int16_t v18; // dx
  char *v19; // eax
  int16_t k; // cx
  int v21; // ebx
  int v22; // eax
  int v23; // eax
  int v24; // edx
  int v25; // eax
  int v26; // ebx
  int16_t v27; // dx
  int16_t v28; // ax
  int16_t v29; // ax
  int v30 = a12; // [ebp-44h] - wave 184: 90C55 push eax (flag tested at 90CDF)
  _BYTE v31[8]; // [esp+4h] [ebp-40h] BYREF
  int v32; // [esp+Ch] [ebp-38h]
  int v33; // [esp+10h] [ebp-34h]
  int v34; // [esp+14h] [ebp-30h]
  int v35; // [esp+18h] [ebp-2Ch]
  int v36; // [esp+1Ch] [ebp-28h]
  int v37; // [esp+20h] [ebp-24h]
  int v38; // [esp+24h] [ebp-20h]
  int v39; // [esp+28h] [ebp-1Ch]
  int v40; // [esp+2Ch] [ebp-18h]
  int v41; // [esp+30h] [ebp-14h]
  int v42; // [esp+34h] [ebp-10h]
  int v43; // [esp+38h] [ebp-Ch]
  int v44; // [esp+3Ch] [ebp-8h]
  int v45; // [esp+40h] [ebp-4h]

  a11 = (int16_t)a11;   /* wave 185: the stack word arg_18 is read as a word */
  a12 = (int16_t)a12;   /* wave 185: the stack word arg_1C is read as a word */
  v45 = a1;
  v41 = 1000;
  for ( i = 2; i < 8; v31[i - 1] = v13 + 100 )
    v13 = i++;
  v45 += a9;
  v14 = a4;
  v36 = 506 * v41 / a4;
  v15 = a8 + a2;
  v34 = 400 * v41 / a5;
  if ( a11 == 1 )
    goto LABEL_61;
  if ( a11 > -1 )
  {
    if ( byte_182ACE )
    {
      v16 = a5;
    }
    else
    {
      v14 = word_192FFE;
      v16 = word_192FFC;
    }
    if ( a10 != 4 )
    {
      if ( v30 && !byte_182ACE )
      {
        for ( j = 0; j < 8; ++j )
        {
          if ( j )
            v31[j] = j + 100;
          else
            v31[0] = 98;
        }
        if ( !currentScreen_199A08 )
        {
          SetFontCharSpacing_120E8C(2);
          SetFontStyleShadow_120CCB(3, (int)v31);
          SetFontEffectColors_120DED(98, 101);
          v18 = v45;
          v19 = GetHString_7A990(0xF3u);
          PrintCentered_1210FD(v15 + 87, v18 + 13, (int)v19);
          ResetFontCharSpacing_8FE2E();
        }
      }
      else
      {
        v38 = (int16_t)(v45 + v16);
        v39 = (int16_t)(v15 + v14);
        v42 = (int16_t)v45;
        v40 = v15;
        SetWindow_128AB6(v15, v45, v15 + v14, v38);
        EnableClipping_12B634();
        if ( currentScreen_199A08 != 6 && !byte_182ACE )
          Fill_128C32(v40, v42, v39, v38, 0);
        DisableClipping_12B65C();
        ResetWindow_128BE7();
      }
    }
  }
  v35 = (int16_t)(a7 + v45 + a5);
  SetWindow_128AB6(v15 + a6, a7 + v45, v15 + a6 + a4, v35);
  EnableClipping_12B634();
  for ( k = 0; ; ++k )
  {
    if ( k >= numStars_19999A )
    {
      DisableClipping_12B65C();
      ResetWindow_128BE7();
      if ( (uint16_t)currentScreen_199A08 >= 4u )
      {
        if ( (uint16_t)currentScreen_199A08 <= 4u )
        {
          if ( selectedStar_199960 > -1 )
            sub_909AF();
        }
        else if ( currentScreen_199A08 == 29 )
        {
          sub_909FA(a6, a7, v36, v34);
        }
      }
LABEL_61:
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x9036B je epilog funkce */
    }
    v21 = 113 * k + stars_19306C;
    v22 = v41 * *(int16_t *)(v21 + 15);
    v35 = mapScaleMax_1999A0;
    v33 = v22 / mapScaleMax_1999A0;
    v32 = v41 * *(int16_t *)(v21 + 17) / mapScaleMax_1999A0;
    v37 = 10 * v33 / v36 + v15 + a6;
    v35 = a7 + (int16_t)v45;
    v23 = 10 * v32 / v34;
    v24 = v23 + v35;
    LOWORD(v23) = *(char *)(v21 + 20);
    v43 = v24;
    v44 = v23;
    if ( *(_BYTE *)(v21 + 22) == 6 && byte_182ACE )
    {
      a3 = 9;
      goto LABEL_35;
    }
    v25 = stars_19306C + 113 * k;
    if ( *(_BYTE *)(v25 + 22) == 6 )
    {
      a3 = 10;
      goto LABEL_35;
    }
    if ( !g_orion150 && *(_BYTE *)(v25 + 22) == 5 )   /* 1.50 90EB0: nop */
      goto LABEL_34;
    if ( (int16_t)v44 > -1 && (int16_t)v44 < 8 )
    {
      a3 = *(uint8_t *)((uint8_t*)players_197F98 + 3753 * *(char *)(v25 + 20) + 38);
      goto LABEL_35;
    }
    if ( IsStarExploredBy_79E32(currentPlayer_19999C, k) || (unsigned int)(int16_t)v44 >= 0xFFFFFFFE )
LABEL_34:
      a3 = 8;
LABEL_35:
    if ( a10 )
    {
      switch ( a10 )
      {
        case 1:
        case 4:
          sub_12B726(dword_1932E0[a3]);
          v27 = v43 - 2;
          v28 = v37 - 2;
          v26 = dword_1932E0[a3];
          break;
        case 2:
          if ( word_1999BC < 1000 )
            v29 = word_1999BC;
          else
            v29 = word_1999BC - 1000;
          if ( k == v29 )
          {
            FlicSetFrame_12B753(dword_197588[a3], (uint8_t)byte_199F29);
            byte_199F29 = ((uint8_t)byte_199F29 + 1) % *(int16_t *)(dword_197588[a3] + 6);
          }
          else
          {
            sub_12B726(dword_197588[a3]);
          }
          v26 = dword_197588[a3];
          v27 = v43 - 2;
          v28 = v37 - 2;
          break;
        case 3:
          if ( k != selectedStar_199960 )
            sub_12B726(dword_190688[a3]);
          v26 = dword_190688[a3];
          v27 = v43 - 1;
          v28 = v37 - 1;
          break;
        default:
          continue;
      }
    }
    else
    {
      v26 = dword_197490[a3];
      v27 = v43 - 1;
      v28 = v37 - 1;
    }
    FlicDraw_12A478(v28, v27, v26);
  }
}
// 182ACE: using guessed type char byte_182ACE;
// 190688: using guessed type int dword_190688[10];
// 192FFC: using guessed type int16_t word_192FFC;
// 192FFE: using guessed type int16_t word_192FFE;
// 19306C: using guessed type int stars_19306C;
// 1932E0: using guessed type int dword_1932E0[11];
// 197490: using guessed type int dword_197490[62];
// 197588: using guessed type int dword_197588[11];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199960: using guessed type int16_t selectedStar_199960;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999BC: using guessed type int16_t word_1999BC;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F29: using guessed type char byte_199F29;


//----- (00091099) --------------------------------------------------------
void sub_91099( int a1)
{
  int v1; // ebx
  int v2; // eax
  int16_t v3; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  v2 = 14 * a1;
  if ( word_192FDE[v2] > word_1992C0[v1] )
  {
    if ( byte_19D32F )
    {
      byte_19D32F = 0;
    }
    else
    {
      v3 = word_192FDC[v2];
      if ( v3 )
      {
        if ( (uint16_t)v3 <= 1u )
        {
          DrawGalaxyMinimap_90C4F(
            word_192FE6[v2],
            word_192FE4[v2],
            word_192FE4[v2],
            word_19995A,
            word_199970,
            8,
            38,
            word_192FF4[v2],
            word_192FF6[v2],
            0,
            0,
            *(int *)((char *)&dword_193070 + 20 * v1));   /* wave 184: 91137 eax = dword_18B070[ebx*14h] */
        }
        else if ( v3 == 2 )
        {
          sub_70875();
        }
      }
      else
      {
        ShowStarSystemPanel_A4FBE(v2 * 2, 0, v1);
      }
    }
  }
}
// 192FDC: using guessed type int16_t word_192FDC[];
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FF4: using guessed type int16_t word_192FF4[];
// 192FF6: using guessed type int16_t word_192FF6[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 19995A: using guessed type int16_t word_19995A;
// 199970: using guessed type int16_t word_199970;
// 19D32F: using guessed type char byte_19D32F;


//----- (00091151) --------------------------------------------------------
_WORD *sub_91151( int a1, int a2, int a3, int a4, int a5, _WORD *a6, _WORD *a7)
{
  int v7; // eax
  int16_t v8; // si
  _WORD *result; // eax
  int v10; // [esp+4h] [ebp-8h]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v7 = 6 * a1;
  v10 = word_1906CA[v7] - 21;
  v8 = (1000 * a4 / 506 + 1) * (word_1906C8[v7] - 21) / 1000 + a2;
  result = a7;
  *a6 = v8;
  *a7 = (1000 * a5 / 400 + 1) * v10 / 1000 + a3;
  return result;
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];


//----- (000911D5) --------------------------------------------------------
int sub_911D5( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
        _WORD *a9,
        _WORD *a10)
{
  int v10; // ebx
  int v11; // esi
  int v12; // ecx
  int v13; // ebx
  int v14; // ebx
  int result; // eax
  int v16; // [esp+0h] [ebp-Ch]

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a8 = (int16_t)a8;   /* wave 185: the stack word arg_C is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  /* PORT (vlna 100): ZACHRANNA BRZDA, ne oprava. `506000 / a4` a
     `400000 / a5` v originale nikdy nedeli nulou, protoze `sub_77048` dostava
     ctyri REGISTROVE argumenty (asm 0x94D63: eax=132h, edx=0EBh, ebx=13Eh,
     ecx=0A9h) - jenze `sub_77048` si zbytek argumentu cte z RAMCE VOLAJICIHO
     (offsety arg_46..arg_6E, tedy nad navratovou adresou), coz dekompilat
     prevedl na neinicializovane pole `v33[25]`. Dokud se ta konvence
     nezrekonstruuje, obrazovka FLEETS by padala na deleni nulou; radeji
     nevykreslime nic a jednou to nahlasime. Viz PROGRESS.md vlna 100. */
  if ( !a4 || !a5 )
  {
    static int reported = 0;
    if ( !reported )
    {
      reported = 1;
      PortDebug_CrashLog("sub_911D5: nulovy delitel (a4=%d, a5=%d) - viz vlna 100", a4, a5);
      PortDebug_Symbolize("sub_911D5.volajici", _ReturnAddress());
    }
    return 0;
  }
  v16 = 506000 / a4 + 1;
  v10 = 113 * a1 + stars_19306C;
  v11 = 1000 * *(int16_t *)(v10 + 15) / mapScaleMax_1999A0;
  v12 = 1000 * *(int16_t *)(v10 + 17) / mapScaleMax_1999A0;
  if ( a8 )
    v13 = 6;
  else
    v13 = 4;
  v14 = v13 / 2;
  *a9 = 10 * v11 / v16 + a2 + a6 - v14;
  result = a7 + a3 + 10 * v12 / (0x61A80 / a5 + 1) - v14;
  *a10 = result;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (0009128C) --------------------------------------------------------
void sub_9128C( int a1)
{
  int16_t v2; // bx
  int16_t i; // ax
  int v4; // edx
  int16_t v5; // ax
  int16_t v6; // bx
  int16_t v7; // cx
  int16_t j; // dx
  int16_t v9; // si
  int v10; // edx
  int v11; // eax
  int16_t v12; // bx
  _WORD v13[6]; // [esp+0h] [ebp-Ch] BYREF

  memset(v13, 0, 10);
  v2 = -1;
  for ( i = 0; ; ++i )
  {
    if ( i >= 5 )
      goto LABEL_6;
    if ( a1 == word_1992E8[i] )
      break;
  }
  v2 = i;
LABEL_6:
  v4 = v2;
  v5 = word_1992E8[v2];
  v6 = 1;
  v13[0] = v5;
  word_1992E8[v4] = -1;
  while ( 1 )
  {
    v7 = 0;
    for ( j = 0; j < 5 && !v7; ++j )
    {
      if ( word_1992E8[j] != -1 )
      {
        v9 = word_1992E8[j];
        word_1992E8[j] = -1;
        v13[v6] = v9;
        v7 = 1;
      }
    }
    if ( ++v6 >= 5 )
    {
      v10 = 0;
      do
      {
        v11 = (int16_t)v10;
        v12 = v13[(int16_t)v10++];
        word_1992E8[v11] = v12;
      }
      while ( (int16_t)v10 < 5 );
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x905FF je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (00091349) --------------------------------------------------------
int16_t sub_91349( int a1, int a2, int a3)
{
  int16_t v4; // cx
  int16_t v5; // si
  int16_t v6; // ax
  int v7; // edx
  int v8 = 0; // eax
  int16_t v9; // ax
  int v10; // edx
  int16_t v11; // ax
  int v12; // edx
  int16_t v14; // [esp+Ch] [ebp-8h]
  int16_t v15; // [esp+Ch] [ebp-8h]
  int16_t v16; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a1 == 2 )
  {
    a3 = 28;
    byte_199BC7 = byte_199F32 == 2;
  }
  else if ( !a1 )
  {
    a3 = 43;
  }
  if ( a1 == 2 )
  {
    v4 = word_199BB2;
    v5 = word_199BB0;
    if ( byte_199BCA )
      byte_199BCA = 2;
  }
  else if ( word_192FDE[14 * a1] <= word_1992C0[a1] )
  {
    v4 = word_192FF0[14 * a1];
    v5 = word_192FF2[14 * a1];
  }
  else
  {
    v4 = word_192FE2[14 * a1];
    v5 = word_192FE0[14 * a1];
  }
  if ( a2 && (sub_113F8C() == word_192FEA[14 * a1] || word_192FE8[14 * a1] == 1) )
  {
    DeactivateHelpList_1196F7();
    byte_199F32 = a2;
    sub_1194F6();
    sub_1172D4();
    word_199976 = 1;
    if ( word_199964 == -1 )
    {
      word_199956 = 1;
      word_199964 = a1;
    }
    sub_1172D4();
    v6 = GetMouseX_123ABA();
    word_192FF4[14 * a1] = v6 - sub_113F32();
    v14 = GetMouseY_123AE7();
    word_192FF6[14 * a1] = v14 - sub_113F5F();
    if ( word_192FF4[14 * a1] + word_192FE4[14 * a1] < 22 )
      word_192FF4[14 * a1] = 22 - word_192FE4[14 * a1];
    if ( word_192FF4[14 * a1] + word_192FE4[14 * a1] > 526 - v4 )
      word_192FF4[14 * a1] = 527 - v4 - word_192FE4[14 * a1];
    if ( word_192FE6[14 * a1] + word_192FF6[14 * a1] < 22 )
      word_192FF6[14 * a1] = 22 - word_192FE6[14 * a1];
    if ( a2 != 2 || a1 )
    {
      v7 = 14 * a1;
      LOWORD(v8) = v5;
      if ( word_192FE6[v7] + word_192FF6[v7] > 420 - v5 )
      {
        LOWORD(v8) = 421 - v5 - word_192FE6[14 * a1];
        goto LABEL_28;
      }
    }
    else
    {
      v7 = 0;
      v8 = word_192FE6[0] + word_192FF6[0] + a3;
      if ( v8 > 420 )
      {
        LOWORD(v8) = 421 - word_192FE6[0] - a3;
LABEL_28:
        word_192FF6[v7] = v8;
      }
    }
    word_192FE8[14 * a1] = 1;
    return v8;
  }
  byte_199F28 = 1;
  sub_1172FC();
  sub_6F280();
  ClearFields_11C2F0();
  sub_9086B(a1);
  word_199976 = 1;
  if ( word_192FE8[14 * a1] == 1 )
  {
    v16 = GetMouseX_123ABA();
    word_192FE4[14 * a1] += v16 - sub_113F32();
    v15 = GetMouseY_123AE7();
    v9 = sub_113F5F();
    word_199964 = -2;
    word_192FE6[14 * a1] += v15 - v9;
  }
  if ( word_192FE4[14 * a1] < 22 )
    word_192FE4[14 * a1] = 22;
  if ( word_192FE4[14 * a1] > 526 - v4 )
    word_192FE4[14 * a1] = 527 - v4;
  if ( word_192FE6[14 * a1] < 22 )
    word_192FE6[14 * a1] = 22;
  if ( byte_199F32 != 2 || a1 )
  {
    v10 = 14 * a1;
    if ( word_192FE6[v10] > 420 - v5 )
    {
      v11 = 421 - v5;
      goto LABEL_44;
    }
  }
  else
  {
    v10 = 0;
    if ( word_192FE6[0] > 420 - a3 )
    {
      v11 = 421 - a3;
LABEL_44:
      word_192FE6[v10] = v11;
    }
  }
  v12 = 14 * a1;
  word_192FF4[v12] = 0;
  word_192FF6[v12] = 0;
  word_192FE8[v12] = 0;
  sub_9128C(a1);
  if ( a1 == 2 )
  {
    word_199BAC = word_19301C;
    word_199BAE = word_19301E;
  }
  byte_199F28 = 1;
  LOWORD(v8) = sub_6F280();
  return v8;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FE8: using guessed type int16_t word_192FE8[];
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FF0: using guessed type int16_t word_192FF0[];
// 192FF2: using guessed type int16_t word_192FF2[];
// 192FF4: using guessed type int16_t word_192FF4[];
// 192FF6: using guessed type int16_t word_192FF6[];
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 1992C0: using guessed type int16_t word_1992C0[];
// 199956: using guessed type int16_t word_199956;
// 199964: using guessed type int16_t word_199964;
// 199976: using guessed type int16_t word_199976;
// 199BAC: using guessed type int16_t word_199BAC;
// 199BAE: using guessed type int16_t word_199BAE;
// 199BB0: using guessed type int16_t word_199BB0;
// 199BB2: using guessed type int16_t word_199BB2;
// 199BC7: using guessed type char byte_199BC7;
// 199BCA: using guessed type char byte_199BCA;
// 199F28: using guessed type char byte_199F28;
// 199F32: using guessed type char byte_199F32;


//----- (00091776) --------------------------------------------------------
int16_t sub_91776( int a1, _WORD *a2, _WORD *a3, _WORD *a4, _WORD *a5)
{
  int v6; // eax
  int16_t result; // ax
  int16_t v8; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v6 = 14 * a1;
  *a2 = word_192FE4[v6];
  *a3 = word_192FE6[v6];
  if ( a1 == 2 )
  {
    *a4 = word_199BB2 + *a2;
    result = word_199BBA + *a3;
    *a5 = result;
  }
  else
  {
    *a4 = word_192FE2[v6] + *a2;
    v8 = word_192FE0[v6] + *a3;
    result = (int16_t)a5;
    *a5 = v8;
  }
  return result;
}
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 199BB2: using guessed type int16_t word_199BB2;
// 199BBA: using guessed type int16_t word_199BBA;


//----- (000917DD) --------------------------------------------------------
int sub_917DD( int a1, int a2)
{
  int16_t v2; // di
  int v3; // esi
  int16_t v4; // bx
  int v6; // [esp+0h] [ebp-20h] BYREF
  int v7; // [esp+4h] [ebp-1Ch] BYREF
  int v8; // [esp+8h] [ebp-18h] BYREF
  int v9; // [esp+Ch] [ebp-14h] BYREF
  int v10; // [esp+10h] [ebp-10h] BYREF
  int v11; // [esp+14h] [ebp-Ch] BYREF
  int v12; // [esp+18h] [ebp-8h] BYREF
  int v13; // [esp+1Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a2 - 1;
  v3 = 0;
  sub_91776(a1, &v12, &v11, &v10, &v9);
  while ( v2 > -1 )
  {
    v4 = word_1992E8[v2];
    if ( word_192FDE[14 * v4] > word_1992C0[v4] )
    {
      if ( (sub_91776(v4, &v8, &v7, &v13, &v6), (int16_t)v12 >= (int16_t)v8) && (int16_t)v12 <= (int16_t)v13
        || (int16_t)v10 >= (int16_t)v8 && (int16_t)v10 <= (int16_t)v13
        || (int16_t)v8 >= (int16_t)v12 && (int16_t)v8 <= (int16_t)v10
        || (int16_t)v13 >= (int16_t)v12 && (int16_t)v13 <= (int16_t)v10 )
      {
        if ( (int16_t)v11 >= (int16_t)v7 && (int16_t)v11 <= (int16_t)v6
          || (int16_t)v9 >= (int16_t)v7 && (int16_t)v9 <= (int16_t)v6
          || (int16_t)v7 >= (int16_t)v11 && (int16_t)v7 <= (int16_t)v9
          || (int16_t)v6 >= (int16_t)v11 && (int16_t)v6 <= (int16_t)v9 )
        {
          v3 = 1;
        }
      }
    }
    --v2;
  }
  return v3;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992E8: using guessed type int16_t word_1992E8[5];


//----- (000918D5) --------------------------------------------------------
_BOOL2 sub_918D5( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return word_192FDE[14 * a1] > word_1992C0[a1];
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 1992C0: using guessed type int16_t word_1992C0[];


//----- (000918F4) --------------------------------------------------------
int sub_918F4( int a1)
{
  int v2; // ebx
  int16_t i; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    if ( i != a1 && sub_918D5(i) )
      ++v2;
  }
  return v2;
}


//----- (0009191D) --------------------------------------------------------
int sub_9191D()
{
  int16_t i; // dx
  int result; // eax

  for ( i = 0; i < 5; ++i )
  {
    result = 3 * i;
    if ( *(int16_t *)((char *)&word_199BCD + result) != -1000 )
    {
      word_192FDE[14 * i] = *(int16_t *)((char *)&word_199BCD + 3 * i);
      if ( byte_199BCF[3 * i] )
      {
        if ( i )
        {
          if ( i == 2 && !sub_780D3() )
            ResetMapFields_91A40();
        }
        else
        {
          sub_A3FE6(word_192FDE[0]);
        }
      }
      result = 3 * i;
      byte_199BCF[result] = 0;
      *(int16_t *)((char *)&word_199BCD + result) = -1000;
    }
  }
  return result;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 199BCD: using guessed type int16_t word_199BCD;


//----- (00091999) --------------------------------------------------------
int sub_91999( int a1)
{
  int v1; // eax

  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  v1 = 3 * a1;
  LOBYTE(v1) = byte_199BCF[v1];
  return nullsub_5(v1);
}
// 919A3: using guessed type int nullsub_5(_DWORD);


//----- (000919A4) --------------------------------------------------------
void sub_919A4()
{
  int16_t v0; // dx
  int v1; // eax
  _BOOL2 v2; // si
  int v3; // ebx
  int v4; // eax
  int v5; // ebx

  v0 = 0;
  while ( 1 )
  {
    v1 = 14 * v0;
    v2 = word_192FDE[v1] > word_1992C0[v0];
    v3 = 3 * v0;
    *(int16_t *)((char *)&word_199BCD + v3) = word_192FDE[v1];
    byte_199BCF[v3] = v2;
    if ( v0 || !v2 )
    {
      if ( v0 == 2 && v2 )
        ResetMapFields_91A40();
    }
    else
    {
      sub_91ABC();
    }
    v4 = 14 * v0;
    v5 = word_192FDC[v4];
    word_199ECB = -1;
    ++v0;
    word_192FDE[v4] = word_1992C0[v5];
    if ( v0 >= 5 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x905FF je epilog funkce */
  }
}
// 192FDC: using guessed type int16_t word_192FDC[];
// 192FDE: using guessed type int16_t word_192FDE[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 199BCD: using guessed type int16_t word_199BCD;
// 199ECB: using guessed type int16_t word_199ECB;


//----- (00091A40) --------------------------------------------------------
int ResetMapFields_91A40()
{
  int16_t i; // ax
  int v1; // edx
  int result; // eax

  word_193016 = word_1992C4;
  for ( i = 0; i < word_199BB8; ++i )
  {
    v1 = 9 * i;
    *(int16_t *)((char *)&word_197FC1 + v1) = -1000;
  }
  word_199982 = -1000;
  word_1999CE = -1000;
  word_193022 = -1000;
  word_193024 = -1000;
  word_199EC7 = -1;
  word_19995C = -1;
  word_1999CA = -1;
  sub_702E5();
  result = sub_6F280();
  byte_199F38 = 0;
  return result;
}
// 193016: using guessed type int16_t word_193016;
// 193022: using guessed type int16_t word_193022;
// 193024: using guessed type int16_t word_193024;
// 197FC1: using guessed type int16_t word_197FC1;
// 1992C4: using guessed type int16_t word_1992C4;
// 19995C: using guessed type int16_t word_19995C;
// 199982: using guessed type int16_t word_199982;
// 1999CA: using guessed type int16_t word_1999CA;
// 1999CE: using guessed type int16_t word_1999CE;
// 199BB8: using guessed type int16_t word_199BB8;
// 199EC7: using guessed type int16_t word_199EC7;
// 199F38: using guessed type char byte_199F38;


//----- (00091ABC) --------------------------------------------------------
int sub_91ABC()
{
  int v0; // eax
  int v1; // edx
  int result; // eax
  int v3; // edx

  word_192FDE[0] = word_1992C0[0];
  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    word_1992D4[v1] = -1000;
  }
  while ( (int16_t)v0 < 5 );
  result = 0;
  do
  {
    v3 = 6 * (int16_t)result++;
    word_1931C0[v3] = -1000;
  }
  while ( (int16_t)result < 8 );
  word_192FEA[0] = -1000;
  word_192FEC[0] = -1000;
  return result;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEC: using guessed type int16_t word_192FEC;
// 1931C0: using guessed type int16_t word_1931C0[];
// 1992C0: using guessed type int16_t word_1992C0[];
// 1992D4: using guessed type int16_t word_1992D4[10];


//----- (00091B0B) --------------------------------------------------------
char sub_91B0B()
{
  int16_t v0; // si
  int16_t v1; // bx
  char v2; // dl
  int16_t v4; // [esp+8h] [ebp-8h]

  v0 = GetMouseX_123ABA();
  v1 = GetMouseY_123AE7();
  v2 = 0;
  if ( word_193018 + word_19301E <= 421 )
    v4 = word_193018 + word_19301E;
  else
    v4 = 421;
  if ( v0 >= word_19301C && v0 <= (int16_t)(word_19301C + word_19301A) && v1 >= word_19301E && v1 <= v4 )
    return 1;
  return v2;
}
// 193018: using guessed type int16_t word_193018;
// 19301A: using guessed type int16_t word_19301A;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;


//----- (00091B89) --------------------------------------------------------
void DrawInboxScreen_91B89(int64_t a1, int a2, int16_t *a3)
{
  _DWORD *v3; // eax

  if ( word_19994C )
  {
    v3 = ReleaseBlock_1113CC(mainPool_192ED4, SHIDWORD(a1));
    a1 = InboxScreen_91BD4(v3, 0);
    word_19994C = 0;
  }
  ServiceAudioTick_FE8BE(a1, SHIDWORD(a1), a2, a3);
}
// 91BD4: using guessed type int64_t InboxScreen_91BD4(_DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;


//----- (00091BB4) --------------------------------------------------------
char sub_91BB4(char *a1, int a2, int a3, char *a4, int a5, int a6)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return sub_91F14(a1, a2, a3, a4, a5, a6, 1);
}


//----- (00091BD4) --------------------------------------------------------
int InboxScreen_91BD4(int a1, int16_t *a2)
{
  _DWORD *v2; // eax
  int v3; // ebx
  void *v4; // eax
  int v5 = 0; // edx
  int16_t v6; // dx
  int16_t v7; // bx
  uint16_t v8; // ax
  int16_t v9; // dx
  int v10; // kr00_4
  int v11; // edx
  int v12; // ebx
  int v13; // edx
  void *v14; // eax
  uint16_t v15; // ax
  uint16_t v16; // ax
  int16_t v18; // [esp+0h] [ebp-Ch]
  int16_t v19; // [esp+4h] [ebp-8h]
  int16_t v20; // [esp+8h] [ebp-4h]

  ClearFields_11C2F0();
  MarkBlock_1112EC(mainPool_192ED4, a1);
  v2 = LbxReloadNext_126B42((int)aInboxLbx, 0, mainPool_192ED4);
  HIWORD(v5) = 0;
  v3 = mainPool_192ED4;
  dword_19C334 = (int)v2;
  dword_19C330 = (int)LbxReloadNext_126B42((int)aInboxLbx, 1, mainPool_192ED4);
  SetPageOff_124D41();
  sub_119300();
  v4 = CopyOffToBack_124DEC();
  TogglePagesWithAudio_1077D((int)v4, 1, v3, a2);
  sub_124C08();
  SetPageOff_124D41();
  LOWORD(v5) = *(_WORD *)dword_19C334;
  v19 = *(_WORD *)dword_19C334;
  if ( byte_19C386 )
  {
    RemapPicture_133C9C(dword_19C334, v5);
    RemapPicture_133C9C(dword_19C330, v5);
    sub_12B7E1(word_19C391, word_19C393, (_WORD *)dword_19C334);
    sub_12B726(dword_19C330);
    sub_12B7E1(word_19C389, word_19C38B, (_WORD *)dword_19C330);
  }
  else
  {
    FlicDraw_12A478(word_19C391, word_19C393, dword_19C334);
    qmemcpy(&byte_19C340, &unk_19C338, 8u);
  }
  FitFontToWidth_8FDA1((int)byte_19C348, (int)&unk_19C338, 4, 2, 0, v19 - 54, 1);
  v6 = GetFontStyle_8F64C();
  v18 = v6;
  v20 = GetFontCharSpacing_8F645();
  if ( currentScreen_199A08 == 13 )
  {
    byte_199F34 = 20;
    v7 = 26;
    v8 = v6;
    v9 = 10;
  }
  else
  {
    byte_199F34 = 19;
    v7 = 24;
    v8 = v6;
    v9 = 12;
  }
  qmemcpy(&byte_19C340, BuildColorRamp_8E5C5(v8, v9, v7), 8u);
  if ( byte_19C386 )
    sub_120940(4, (int)&byte_19C340);
  else
    SetFontStyle_120BB5(v18, (int)&byte_19C340);
  SetFontCharSpacing_120E8C(v20);
  v10 = v19 - (int16_t)GetStringWidth_12066F((int)byte_19C348);
  v11 = word_19C384;
  v12 = word_19C391 + v10 / 2;
  v13 = (int16_t)(word_19C387 + (v11 - GetFontHeight_122259()) / 2);
  // PORT (vlna 73): `unk_19C348` je TATAZ adresa jako `byte_19C348` (v asm
  // `mov ebx, offset byte_194348`), jen ji IDA v tomhle miste pojmenovala
  // jinak. V portu to byl samostatny prazdny symbol, takze se nadpis
  // dialogu (napr. "Enter Ruler Name") nikdy nevypsal.
  Print_1212B3(v12, v13, (int)byte_19C348);
  v14 = CopyOffToBack_124DEC();
  TogglePagesWithAudio_1077D((int)v14, v13, (int)byte_19C348, (int16_t *)&byte_19C340);
  SetPageOff_124D41();
  byte_19C340[0] = 1;   /* vlna 81: asm `mov byte_194340, 1` */
  if ( byte_19C386 )
    sub_120940(3, (int)&unk_19C338);
  else
    SetFontStyle_120BB5(3, (int)&unk_19C338);
  if ( byte_19C386 )
    v15 = AddHiddenField_11438B(
            word_19C389,
            word_19C38B,
            *(_WORD *)dword_19C330 + word_19C389,
            *(_WORD *)(dword_19C330 + 2) + word_19C38B,
            &unk_179AC2,
            40);
  else
    v15 = (uint16_t)AddButtonField_1151B0(
                              word_19C389,
                              word_19C38B,
                              (int)&unk_179AC2,
                              (_WORD *)dword_19C330,
                              &unk_179AC2,
                              40);
  word_19C403 = v15;
  v16 = (uint16_t)sub_115BEA(
                            word_19C38D,
                            word_19C38F,
                            word_19C399,
                            word_19C39B,
                            (int)byte_19C39D,
                            word_19C395,
                            0,
                            0,
                            41,
                            0);
  word_1844CA = 1;
  dword_1844C6 = 0;
  word_19C401 = v16;
  HIWORD(dword_1844CE) = v16;
  strcpy(byte_1B071C, byte_19C39D);
  byte_1B3E18 = 1;
  word_19994C = 0;
  return AssignAutoFunction_1191CA((int)DrawInboxScreen_91B89, 1);
}
// 1844C6: using guessed type int dword_1844C6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F34: using guessed type char byte_199F34;
// 19C330: using guessed type int dword_19C330;
// 19C334: using guessed type int dword_19C334;
// 19C340: using guessed type char byte_19C340;
// 19C384: using guessed type int16_t word_19C384;
// 19C386: using guessed type char byte_19C386;
// 19C387: using guessed type int16_t word_19C387;
// 19C389: using guessed type int16_t word_19C389;
// 19C38B: using guessed type int16_t word_19C38B;
// 19C38D: using guessed type int16_t word_19C38D;
// 19C38F: using guessed type int16_t word_19C38F;
// 19C391: using guessed type int16_t word_19C391;
// 19C393: using guessed type int16_t word_19C393;
// 19C395: using guessed type int16_t word_19C395;
// 19C399: using guessed type int16_t word_19C399;
// 19C39B: using guessed type int16_t word_19C39B;
// 19C401: using guessed type int16_t word_19C401;
// 19C403: using guessed type int16_t word_19C403;
// 1B3E18: using guessed type char byte_1B3E18;


//----- (00091F14) --------------------------------------------------------
char sub_91F14(char *a1, int a2, int a3, char *a4, int a5, int a6, int a7)
{
  int16_t v7; // ax
  int v8; // ebx
  int v9; // edx
  char *v10; // edi
  unsigned int v11; // kr0C_4
  int v12; // ecx
  int v13; // eax
  char *v14; // edi
  int v15; // eax
  int v16; // eax
  char *v18; // [esp-4h] [ebp-80h]
  char v21[100]; // [esp+10h] [ebp-6Ch] BYREF
  int v22; // [esp+74h] [ebp-8h]
  int v23; // [esp+78h] [ebp-4h]

  a7 = (int8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  SaveHelpList_6FCAB();
  SaveAutoFunction_119226();
  sub_6FB5E();
  v23 = 0;
  v22 = 1;
  memset(&dword_19C330, 0, 215);
  if ( strlen(a1) < 0x64 )
  {
    strcpy(byte_19C39D, a1);
  }
  else
  {
    strncpy(byte_19C39D, a1, 100);
    byte_19C400 = 0;
  }
  if ( strlen(a4) < 0x3C )
  {
    strcpy(byte_19C348, a4);
  }
  else
  {
    strncpy(byte_19C348, a4, 60);
    byte_19C383 = 0;
  }
  word_19C395 = a2;
  word_19C387 = a6 + 3;
  byte_19C386 = a7;
  word_19C389 = a5 + 96;
  word_19C38B = a6 + 100;
  word_19C38D = a5 + 34;
  word_19C384 = 54;
  word_19C38F = a6 + 54;
  if ( a3 && a3 <= 205 )
    v7 = a3;
  else
    v7 = 205;
  word_19C399 = v7;
  word_19C391 = a5;
  word_19C393 = a6;
  word_19C39B = 26;
  word_19C397 = a3;
  if ( currentScreen_199A08 == 13 )
  {
    byte_199F34 = 20;
    v8 = 20;
    v9 = 0;
  }
  else
  {
    byte_199F34 = 16;
    v8 = 24;
    v9 = 12;
  }
  qmemcpy(&unk_19C338, BuildColorRamp_8E5C5(3u, v9, v8), 8u);
  v11 = strlen(byte_19C39D) + 1;
  v10 = &byte_19C39D[v11];
  v12 = v11 - 1;
  if ( v11 - 1 < 0x64 )
  {
    strcpy(v21, byte_19C39D);
    v10 = v21;
  }
  else
  {
    v8 = 100;
    v9 = (int)byte_19C39D;
    strncpy(v21, byte_19C39D, 100);
    v21[99] = 0;
  }
  v13 = InboxScreen_91BD4(v9, (int16_t *)v10);
  LOBYTE(v12) = 1;
  v14 = byte_19C39D;
  while ( !(_WORD)v23 )
  {
    v13 = GetInput_1171AB(v13, v9, v8, v12);
    v9 = v13;
    if ( (_WORD)v13 == word_19C401 )
    {
      if ( (int16_t)v22 > 0 )
        v23 = 1;
      ++v22;
    }
    if ( (v13 & 0x8000u) != 0 )
    {
      v23 = 1;
      v18 = v14;
      strcpy(v14, v21);
      v14 = v18;
      LOBYTE(v12) = 0;
    }
    if ( (_WORD)v9 == word_19C403 )
      v23 = 2;
    if ( !(_WORD)v23 )
    {
      v15 = SetPageOff_124D41();
      goto LABEL_29;
    }
    if ( (_WORD)v23 == 2 && a7 )
    {
      SetPageOff_124D41();
      FlicSetFrame_12B753(dword_19C330, 1);
      v8 = dword_19C330;
      v9 = word_19C38B;
      v15 = sub_12B7E1(word_19C389, word_19C38B, (_WORD *)dword_19C330);
LABEL_29:
      if ( word_19994C )
      {
        ReleaseBlock_1113CC(mainPool_192ED4, v9);
        v15 = InboxScreen_91BD4(v9, (int16_t *)v14);
        word_19994C = 0;
      }
      ServiceAudioTick_FE8BE(v15, v9, v8, (int16_t *)v14);
      v13 = TogglePagesWithAudio_1077D(0, v9, v8, (int16_t *)v14);
    }
  }
  TrimString_13303E((int)byte_19C39D);
  strcpy(a1, byte_19C39D);
  ReleaseBlock_1113CC(mainPool_192ED4, v9);
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  RestoreHelpList_6FCCE();
  RestoreAutoFunction_11924F();
  word_19994C = 1;
  return v12;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 139ACE: using guessed type int strncpy(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F34: using guessed type char byte_199F34;
// 19C330: using guessed type int dword_19C330;
// 19C383: using guessed type char byte_19C383;
// 19C384: using guessed type int16_t word_19C384;
// 19C386: using guessed type char byte_19C386;
// 19C387: using guessed type int16_t word_19C387;
// 19C389: using guessed type int16_t word_19C389;
// 19C38B: using guessed type int16_t word_19C38B;
// 19C38D: using guessed type int16_t word_19C38D;
// 19C38F: using guessed type int16_t word_19C38F;
// 19C391: using guessed type int16_t word_19C391;
// 19C393: using guessed type int16_t word_19C393;
// 19C395: using guessed type int16_t word_19C395;
// 19C397: using guessed type int16_t word_19C397;
// 19C399: using guessed type int16_t word_19C399;
// 19C39B: using guessed type int16_t word_19C39B;
// 19C400: using guessed type char byte_19C400;
// 19C401: using guessed type int16_t word_19C401;
// 19C403: using guessed type int16_t word_19C403;


//----- (0009222A) --------------------------------------------------------
char StarHasNoPlanets_9222A( int a1)
{
  char v2; // dl
  int16_t v3; // ax
  char v4; // dh
  int v5; // ebx

  v2 = 1;
  v3 = 0;
  v4 = 0;
  while ( v3 < 5 && !v4 )
  {
    v5 = *(int16_t *)(stars_19306C + 113 * a1 + 2 * v3 + 74);
    if ( v5 > -1 && *(int16_t *)(17 * v5 + (uint8_t*)planets_1930D4) > -1 )
    {
      v2 = 0;
      v4 = 1;
    }
    ++v3;
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (00092281) --------------------------------------------------------
char EnterStarName_92281( int a1, int a2, int a3, int a4)
{
  char *v5; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v5 = GetHString_7A990(0x100u);
  return sub_922C2(a1, a2, a3, a4, v5);
}


//----- (000922A2) --------------------------------------------------------
char EnterHomeStarName_922A2( int a1, int a2, int a3)
{
  char *v4; // eax

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v4 = GetHString_7A990(0x101u);
  return sub_922C2(a1, a2, a3, 0, v4);
}


//----- (000922C2) --------------------------------------------------------
char sub_922C2( int a1, int a2, int a3, int a4, char *a5)
{
  int16_t v5; // di
  int16_t v6; // si
  int16_t v7; // ax
  int16_t v8; // dx
  int v9; // ebx
  char *v10; // eax
  char *v11; // ecx
  char *v12; // edi
  char *v14; // eax
  char *v15; // eax
  char v16; // bl
  int v17; // eax
  char *v18; // [esp-10h] [ebp-38h]
  int16_t v19; // [esp-Ch] [ebp-34h]
  int16_t v20; // [esp-8h] [ebp-30h]
  char v21; // [esp-4h] [ebp-2Ch]
  char v22; // [esp-4h] [ebp-2Ch]
  char v26[20]; // [esp+Ch] [ebp-1Ch] BYREF
  _BYTE v27[8]; // [esp+20h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  SetFontStyle_120BB5(3, (int)v27);
  v5 = GetStringWidth_12066F(113 * a3 + stars_19306C);
  v6 = GetStringWidth_12066F((int)aWwwwwww);
  // PORT (vlna 88): asm `call sub_92457 / mov edx, eax` - `v7` je navratova
  // hodnota `sub_92457` (sirka popisku hvezdy), kterou IDA zahodila a nechala
  // promennou NEINICIALIZOVANOU. `sub_92457` je v portu `void` a jeji navrat
  // (asm `loc_92582: ... jge locret_91F0D` / `mov eax, var_20 / add eax, 5`)
  // je jeste potreba rekonstruovat - do te doby 0, cimz `v8` vyjde rovnou
  // sirka jmena hvezdy (`v5`), coz je bezpecne a deterministicke.
  // VLNA 89e: navratova hodnota sub_92457 je rekonstruovana, uz se pouziva.
  v7 = sub_92457(a3);
  v8 = v7;
  if ( v7 < v5 )
    v8 = v5;
  if ( v8 > v6 )
    v8 = v6;
  if ( v8 > 205 )
    v8 = 205;
  v9 = 113 * a3;
  strcpy(v26, (char *)(v9 + stars_19306C));
  if ( a4 )
  {
    v21 = 1;
    v10 = (char *)(v9 + stars_19306C);
    v20 = a2;
    v11 = a5;
    v19 = a1;
  }
  else
  {
    v21 = 0;
    v11 = a5;
    v20 = a2;
    v19 = a1;
    v10 = (char *)(v9 + stars_19306C);
  }
  v18 = v10;
  // PORT (vlna 88): kolem `sub_91F14` byly dva bloky pracujici s
  // `GetGameFlagsTable_F4B81()` a offsetem 109455 - v asm NIC TAKOVEHO NENI
  // (`call sub_91F14 / mov dl, al` a hned strcpy). Je to artefakt IDA
  // z neprelozene oblasti orion_part_26, stejny jako `sub_169245` ve vlne 84.
  // Cetlo se pritom pres CTYRBAJTOVY slot, ktery je nulovy, takze to sahalo
  // na adresu 0x0E (zmereno: SEH v sub_922C2+0x19d).
  if ( g_orion150 )   /* 1.50 9237B..9237F: jmp loc_16920D - star 0 byte +0Eh kept in byte 1784DC around sub_91F14 */
    *(uint8_t *)(dseg + 0x4DC) = stars_19306C[14];
  v22 = sub_91F14(v18, 15, v8, v11, v19, v20, v21);
  if ( g_orion150 )
  {
    stars_19306C[14] = *(uint8_t *)(dseg + 0x4DC);
    stars_19306C[13] = 0;
  }
  v12 = (char *)(stars_19306C + 113 * a3);
  if ( !*v12 )
    strcpy(v12, v26);
  GetStringWidth_12066F(stars_19306C + 113 * a3);
  return v22;
}
// 19306C: using guessed type int stars_19306C;


//----- (000923BE) --------------------------------------------------------
int sub_923BE()
{
  return 177;
}


//----- (000923C4) --------------------------------------------------------
int sub_923C4()
{
  return 125;
}


//----- (000923CA) --------------------------------------------------------
int sub_923CA()
{
  return 131;
}


//----- (000923D0) --------------------------------------------------------
int sub_923D0()
{
  return 146;
}


//----- (000923D6) --------------------------------------------------------
int sub_923D6()
{
  dword_193070 = LbxCacheLoad_127C27((int)aBuffer0Lbx_7, 73, lbxCachePool_193174);
  return (*(int16_t *)dword_193070 - 285) / 2 + (int16_t)(320 - *(int16_t *)dword_193070 / 2);
}
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;


//----- (0009241D) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x9240D */
int sub_9241D(void)
{
  int r1;
  int t2;
  int t3;

  r1 = LbxCacheLoad_127C27((int)(intptr_t)&aBuffer0Lbx_7, 73, (int)(intptr_t)lbxCachePool_193174);
  dword_193070 = r1;
  t2 = ((r1 & ~0xFFFF) | (uint16_t)(*(int *)(intptr_t)(r1 + 2)));
  t3 = ((int16_t)((240 - ((int16_t)(t2)) / 2)) + (((int16_t)(t2) - 150)) / 2);
  return t3;
}
// 193070: using guessed type int dword_193070;
// 193174: using guessed type int lbxCachePool_193174;


//----- (00092457) --------------------------------------------------------
/* vlna 89e: VRACI sirku popisku hvezdy (do te doby se misto ni pouzivala 0,
   viz sub_922C2). Dve chyby naraz:
   - `enter 2Ch, 0 / push eax` - ulozene EAX lezi na [ebp-30h] = var_30 = v5,
     tedy SPILLNUTY registrovy argument (cislo hvezdy), ktery IDA nechala
     neinicializovany (`variable 'v5' is possibly undefined`);
   - cely zaverecny vypocet (asm loc_9255C..loc_92582) IDA zahodila a davkova
     zmena z vlny 79 z `JUMPOUT(0x91F0D)` udelala holy `return;`. */
int sub_92457( int a1)
{
  int16_t v1; // di
  int v2; // eax
  int v3; // esi
  int16_t v4; // ax
  int16_t v5; // [esp+0h] [ebp-30h]
  int v6; // [esp+4h] [ebp-2Ch] BYREF
  int16_t v7; // [esp+8h] [ebp-28h] BYREF
  int v8; // [esp+Ch] [ebp-24h] BYREF
  int v9; // [esp+10h] [ebp-20h] BYREF
  int v10; // [esp+14h] [ebp-1Ch]
  int v11; // [esp+18h] [ebp-18h] BYREF
  int v12; // [esp+1Ch] [ebp-14h]
  int v13; // [esp+20h] [ebp-10h]
  int v14; // [esp+24h] [ebp-Ch]
  int16_t v15; // [esp+28h] [ebp-8h] BYREF
  unsigned int v16; // [esp+2Ch] [ebp-4h]

  v5 = a1;   /* wave 181: v5 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = (int16_t)a1;   /* vlna 89e: spillnute EAX */
  v1 = 999;
  v14 = -1;
  v13 = -1;
  sub_8A3E7(a1, &v11, &v15, (int16_t *)&v9);
  /* vlna 89e: asm `call GetFontHeight_122259 / inc eax / inc eax / mov [var_1C], eax`
     pouziva CELE EAX; IDA psala jen `LOWORD(v2)` a horni pulku nechala
     neinicializovanou (`variable 'v2' is possibly undefined`). */
  v2 = GetFontHeight_122259();
  v3 = 0;
  v16 = 999;
  v10 = v2 + 2;
  while ( (int16_t)v3 < numStars_19999A )
  {
    if ( (_WORD)v3 != v5 )
    {
      sub_8A3E7((int16_t)v3, &v8, &v7, (int16_t *)&v6);
      if ( (int)abs32(v7 - v15) < (int16_t)v10 )
      {
        v4 = v8 - v11;
        if ( (int16_t)(v8 - v11) >= 0 )
        {
          if ( abs16(v4) < v1 )
          {
            v14 = v3;
            v1 = abs16(v4);
          }
        }
        else if ( abs16(v4) < (int16_t)v16 )
        {
          v16 = abs16(v4);
          v13 = v3;
          v12 = v6;
        }
      }
    }
    if ( (int16_t)v13 == -1 )
    {
      v12 = 0;
      v16 = abs32((int16_t)v11 - 21);
    }
    if ( (int16_t)v14 == -1 )
    {
      v1 = abs32((int16_t)v11 - 527);
      if ( v1 < (int16_t)v9 )
        v1 = v9;
    }
    ++v3;
  }
  /* vlna 89e: asm loc_9255C..loc_92582 (vsechna porovnani jsou 16bitova):
       cmp di, [var_20] / jge .. / mov edi, [var_20]     ; v1 = max(v1, v9)
       mov eax, [var_4] / sub edi, [var_20] / sub eax, [var_14]
       cmp ax, di / jle .. / mov eax, edi                ; eax = min(eax, v1)
       cwde / movsx edx, [var_20] / add eax, eax / add eax, edx
       cmp ax, [var_20] / jge locret                     ; -> eax
       mov eax, [var_20] / add eax, 5                    ; -> v9 + 5          */
  {
    int edi_ = (int16_t)v1;
    int eax_;
    if ( (int16_t)edi_ < (int16_t)v9 )
      edi_ = v9;
    eax_ = (int)v16;
    edi_ -= v9;
    eax_ -= v12;
    if ( (int16_t)eax_ > (int16_t)edi_ )
      eax_ = edi_;
    eax_ = 2 * (int16_t)eax_ + (int16_t)v9;
    if ( (int16_t)eax_ >= (int16_t)v9 )
      return eax_;
    return v9 + 5;
  }
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000925AE) --------------------------------------------------------
_DWORD *LoadLeaderPicture_925AE(int a1, int a2, int a3, int a4, unsigned int a5)
{
  int16_t v5; // dx
  int16_t v6; // ax
  int16_t v7; // ax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v5 = *(uint8_t *)(leaders_1930DC + 59 * a2 + 49);
  v6 = 0;
  if ( a5 )
  {
    if ( a5 <= 1u )
    {
      v6 = 210;
    }
    else if ( a5 == 2 )
    {
      v6 = 277;
    }
  }
  else
  {
    v6 = 21;
  }
  v7 = v5 + v6;
  if ( a4 )
    return LbxReload_126AFD((int)off_182278, v7, a3);
  else
    return LbxReloadNext_126B42((int)off_182278, v7, a3);
}
// 182278: using guessed type char *off_182278;
// 1930DC: using guessed type int leaders_1930DC;


//----- (00092619) --------------------------------------------------------
_DWORD *sub_92619(int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v4 = *(uint8_t *)(leaders_1930DC + 59 * a2 + 49) + 143;
  if ( a4 )
    return LbxReload_126AFD((int)off_182278, v4, a3);
  else
    return LbxReloadNext_126B42((int)off_182278, v4, a3);
}
// 182278: using guessed type char *off_182278;
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009264E) --------------------------------------------------------
int64_t sub_9264E(
        _WORD *a1,
        _WORD *a2,
        _WORD *a3,
        _WORD *a4,
        _WORD *a5,
        int a6,
        int a7,
        uint16_t *a8,
        uint16_t *a9,
        uint16_t *a10,
        _WORD *a11,
        int16_t *a12)
{
  int16_t v13; // ax
  _WORD *v14; // esi
  int16_t v15; // ax
  _WORD *v16; // ecx
  int16_t v17; // si
  int16_t v18; // di
  int16_t v19; // cx
  uint16_t v20; // ax
  _WORD *v21; // ecx
  uint16_t v22; // ax
  int v23; // esi
  _WORD *v24; // ecx
  uint16_t v25; // ax
  _WORD *v26; // ecx
  int v29; // [esp+8h] [ebp-34h]
  int16_t v30; // [esp+Ch] [ebp-30h] BYREF
  int16_t v31; // [esp+10h] [ebp-2Ch] BYREF
  int v32; // [esp+14h] [ebp-28h]
  int v33; // [esp+18h] [ebp-24h]
  int v34; // [esp+1Ch] [ebp-20h]
  int v35; // [esp+20h] [ebp-1Ch]
  int16_t v36; // [esp+24h] [ebp-18h] BYREF
  int v37; // [esp+28h] [ebp-14h]
  int v38; // [esp+2Ch] [ebp-10h]
  char v39; // [esp+30h] [ebp-Ch]
  _BOOL1 v40; // [esp+34h] [ebp-8h]
  _BOOL1 v41; // [esp+38h] [ebp-4h]

  v34 = 612;
  v35 = 45;
  v38 = 10;
  v37 = 121;
  v40 = byte_199F1F == 0;
  v39 = sub_9427B();
  v41 = word_1999A6 > 0;
  if ( byte_19C544 && word_1999A6 > 0 )
    word_19C538 = AddHiddenField_11438B(463, 441, *(_WORD *)dword_1930FC + 463, *(_WORD *)(dword_1930FC + 2) + 441, aDph, 41);
  else
    word_19C538 = -1000;
  if ( byte_19C544 && v41 )
    word_19C53A = AddHiddenField_11438B(388, 441, *(_WORD *)dword_193110 + 388, *(_WORD *)(dword_193110 + 2) + 441, &aDph[1], 41);
  else
    word_19C53A = -1000;
  if ( v39 && byte_19C544 )
    *a1 = (uint16_t)AddButtonField_1151B0(313, 441, (int)&unk_179AEA, (_WORD *)dword_19312C, &aDph[2], 40);
  else
    *a1 = -1000;
  if ( byte_19C544 || !v39 )
    *a2 = -1000;
  else
    *a2 = (uint16_t)AddButtonField_1151B0(460, 439, (int)&unk_179AEA, (_WORD *)dword_1930E0, asc_179AEB, 40);
  v13 = AddHiddenField_11438B(156, 11, *(_WORD *)dword_193164 + 156, *(_WORD *)(dword_193164 + 2) + 11, aS_10, 41);
  v14 = (_WORD *)dword_19316C;
  *a3 = v13;
  v15 = AddHiddenField_11438B(9, 11, *v14 + 9, v14[1] + 11, &off_179AEF, 41);
  v16 = (_WORD *)dword_1930F8;
  *a4 = v15;
  v32 = 130;
  v33 = 142;
  v17 = 0;
  *a5 = (uint16_t)AddButtonField_1151B0(538, 441, (int)&unk_179AEA, v16, (_BYTE *)&off_179AEF + 2, 40);
  sub_97400();
  do
  {
    if ( v17 >= word_1999A6 )
    {
      *(_WORD *)(a6 + 2 * v17) = -1000;
      *(_WORD *)(a7 + 2 * v17) = -1000;
    }
    else
    {
      v18 = 109 * v17 + 34;
      v29 = 2 * v17;
      v19 = v32;
      *(_WORD *)(v29 + a6) = AddHiddenField_11438B(92, v18, 296, v33, &unk_179AEA, 41);
      *(_WORD *)(v29 + a7) = AddHiddenField_11438B(8, v18, 91, v19, &unk_179AEA, 41);
    }
    v32 += 109;
    ++v17;
    v33 += 109;
  }
  while ( v17 < 4 );
  *a8 = -1000;
  *a9 = -1000;
  *a12 = -1000;
  if ( v40 )
  {
    v20 = (uint16_t)AddButtonField_1151B0(613, 22, (int)&unk_179AEA, (_WORD *)dword_193160, byte_179AF3, 40);
    v21 = (_WORD *)dword_193120;
    *a8 = v20;
    v22 = (uint16_t)AddButtonField_1151B0(613, 170, (int)&unk_179AEA, v21, byte_179AF5, 40);
    LOWORD(v21) = v38;
    *a9 = v22;
    sub_75B80(a12, v34, v35, (int16_t)v21, v37);
    *(_WORD *)(dword_1975C4 + 8) = (uint8_t)byte_199EFC;
  }
  else
  {
    sub_A1C74(word_19C53E, 306, 17, 0, 0, 0, 0, &v31, 0, &v30);
  }
  v23 = dword_1975C4;
  *(_WORD *)(dword_1975C4 + 16) = *a8;
  v24 = (_WORD *)dword_193128;
  *(_WORD *)(v23 + 18) = *a9;
  v25 = (uint16_t)AddButtonField_1151B0(568, 205, (int)&unk_179AEA, v24, byte_179AF7, 40);
  v26 = (_WORD *)dword_193158;
  *a10 = v25;
  *a11 = (uint16_t)AddButtonField_1151B0(327, 205, (int)&unk_179AEA, v26, ",", 40);
  word_19C18C = AddHiddenField_11438B(0, 470, 10, 479, &unk_179AEA, 41);
  sub_755D2();
  sub_9023B(306, 235, 318, 169, 0, 0, 0, 0, 1, &v36, (int)word_190178, &word_19997A);
  return AddHiddenField_11438B(0, 0, 639, 479, &unk_179AEA, 0);
}
// 179AE4: using guessed type wchar_t aDph[3];
// 179AEF: using guessed type _UNKNOWN *off_179AEF;
// 179AF3: using guessed type _BYTE byte_179AF3[2];
// 179AF5: using guessed type _BYTE byte_179AF5[2];
// 179AF7: using guessed type _BYTE byte_179AF7[2];
// 190178: using guessed type int16_t word_190178[72];
// 1930E0: using guessed type int dword_1930E0;
// 1930F8: using guessed type int dword_1930F8;
// 1930FC: using guessed type int dword_1930FC;
// 193110: using guessed type int dword_193110;
// 193120: using guessed type int dword_193120;
// 193128: using guessed type int dword_193128;
// 19312C: using guessed type int dword_19312C;
// 193158: using guessed type int dword_193158;
// 193160: using guessed type int dword_193160;
// 193164: using guessed type int dword_193164;
// 19316C: using guessed type int dword_19316C;
// 1975C4: using guessed type int dword_1975C4;
// 19997A: using guessed type int16_t word_19997A;
// 1999A6: using guessed type int16_t word_1999A6;
// 199EFC: using guessed type char byte_199EFC;
// 199F1F: using guessed type char byte_199F1F;
// 19C18C: using guessed type int16_t word_19C18C;
// 19C538: using guessed type int16_t word_19C538;
// 19C53A: using guessed type int16_t word_19C53A;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C544: using guessed type char byte_19C544;


//----- (00092A92) --------------------------------------------------------
char sub_92A92( int a1, int a2, int a3, int a4, int a5)
{
  int v5; // esi
  int16_t v6; // di
  char v7; // al
  _BOOL1 v8; // al
  char v9; // al
  int16_t v10; // dx
  _WORD *v11; // eax
  int16_t v12; // di
  _WORD *v13; // eax
  int16_t v14; // dx
  int v18; // [esp+Ch] [ebp-1Ch]
  int16_t v19; // [esp+10h] [ebp-18h]
  int v20; // [esp+18h] [ebp-10h]
  int16_t v21; // [esp+1Ch] [ebp-Ch]
  int v22; // [esp+20h] [ebp-8h]
  _BOOL1 v23; // [esp+24h] [ebp-4h]

  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v21 = *(uint8_t *)(leaders_1930DC + 59 * a4 + 35);
  v19 = a1 + 190;
  v20 = a2 - 1;
  v5 = 0;
  v6 = 0;
  v22 = a2 + 15;
  do
  {
    if ( v21 )
    {
      if ( v21 != 1 )
        goto LABEL_13;
      v8 = 0;
      if ( byte_17D21D[18 * v6] == 2 )
      {
        v9 = LeaderHasSkill2_9469E(currentPlayer_19999C, a4, v6);   /* wave 182: 0x92B24 */
        if ( v9 )
          v8 = 1;
      }
    }
    else
    {
      v8 = 0;
      if ( byte_17D21D[18 * v6] == 1 )
      {
        v7 = LeaderHasSkill2_9469E(currentPlayer_19999C, a4, v6);   /* wave 182: 0x92AF2 */
        if ( v7 )
          v8 = 1;
      }
    }
    v23 = v8;
LABEL_13:
    if ( v23 )
    {
      v10 = AddHiddenField_11438B(a1, v20, v19, v22, &unk_179AEA, 41);
      v11 = (_WORD *)(a5 + 2 * (int16_t)v5);
      v20 += 17;
      v22 += 17;
      *v11 = v10;
      ++v5;
      v11[5] = v6;
    }
    ++v6;
  }
  while ( v6 < 54 );
  v12 = 0;
  v18 = a2 + 17 * v5 + 15;
  do
  {
    LOBYTE(v13) = !byte_17D21D[18 * v12] && LeaderHasSkill_9467D(currentPlayer_19999C, a4, v12);
    if ( (_BYTE)v13 )
    {
      v14 = AddHiddenField_11438B(a1, a2 + 17 * v5, a1 + 190, v18, &unk_179AEA, 41);
      v13 = (_WORD *)(a5 + 2 * (int16_t)v5);
      v18 += 17;
      *v13 = v14;
      LOWORD(v5) = v5 + 1;
      v13[5] = v12;
    }
    ++v12;
  }
  while ( v12 < 54 );
  while ( (int16_t)v5 < 5 )
  {
    v13 = (_WORD *)(a5 + 2 * (int16_t)v5);
    *v13 = -1000;
    LOWORD(v5) = v5 + 1;
    v13[5] = 0;
  }
  return (char)v13;
}
// 92B3A: v23 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 1930DC: using guessed type int leaders_1930DC;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00092C25) --------------------------------------------------------
int ShowLeaderAlreadyHired_92C25( int a1, int a2, int a3)
{
  int16_t *v4; // edi
  char *v5; // esi
  char v6; // al
  int16_t *v7; // eax
  int result; // eax
  int16_t v9[100]; // [esp+0h] [ebp-190h] BYREF
  _BYTE v10[200]; // [esp+C8h] [ebp-C8h] BYREF

  v4 = v9;
  v5 = GetHString_7A990(0x122u);
  do
  {
    v6 = *v5++;
    *(_BYTE *)v4 = v6;
    v4 = (int16_t *)((char *)v4 + 1);
  }
  while ( v6 );
  v7 = FormatLeaderTitle_97588(a1, 1);
  sprintf(v10, (char *)v9, v7);
  result = ShowLeaderDialog_94B3A((int)v10, 0, a3, v9, (int16_t)v5);
  byte_199F15 = -1;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199F15: using guessed type char byte_199F15;


//----- (00092C87) --------------------------------------------------------
void sub_92C87()
{
  int16_t i; // dx
  int v1; // eax
  int16_t v2; // bx
  _BOOL1 v3; // cl
  int16_t j; // bx
  int v5; // eax

  for ( i = 0; i < numStars_19999A; ++i )
  {
    v1 = stars_19306C + 113 * i;
    v2 = *(char *)(v1 + 40) - 80;
    if ( *(_BYTE *)(v1 + 40) == 8 || v2 > -1 && v2 < numPlayers_199998 )
    {
      v3 = 0;
      for ( j = 0; j < 67 && !v3; ++j )
      {
        v5 = leaders_1930DC + 59 * j;
        if ( *(_BYTE *)(v5 + 57) == 5 )
          v3 = i == *(_WORD *)(v5 + 53);
      }
    }
  }
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00092CF8) --------------------------------------------------------
int64_t ShowCannotAffordLeader_92CF8(int a1, int a2)
{
  int16_t *v3; // edi
  char *v4; // esi
  char v5; // al
  int16_t *v6; // eax
  int64_t result; // rax
  _BYTE v8[256]; // [esp+0h] [ebp-1C8h] BYREF
  int16_t v9[100]; // [esp+100h] [ebp-C8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = v9;
  v4 = GetHString_7A990(0x123u);
  do
  {
    v5 = *v4++;
    *(_BYTE *)v3 = v5;
    v3 = (int16_t *)((char *)v3 + 1);
  }
  while ( v5 );
  v6 = FormatLeaderTitle_97588(a1, 1);
  sprintf(v8, (char *)v9, *(_DWORD *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 50), v6, a2);
  result = (unsigned int)ShowLeaderDialog_94B3A((int)v8, 0, a1, v9, (int16_t)v4);
  byte_199F15 = -1;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F15: using guessed type char byte_199F15;


//----- (00092D72) --------------------------------------------------------
int OfferLeaderHire_92D72( int a1)
{
  uint16_t v2; // ax
  int16_t *v3; // eax
  int64_t v4; // rax
  int v5; // [esp-8h] [ebp-11Eh]
  int v6; // [esp-4h] [ebp-11Ah]
  _BYTE v7[200]; // [esp+0h] [ebp-116h] BYREF
  char v8[200]; // [esp+C8h] [ebp-4Eh] BYREF
  int16_t v9; // [esp+190h] [ebp+7Ah] BYREF
  int16_t v10; // [esp+194h] [ebp+7Eh] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  GetLeaderCosts_93D8E(a1, &v9, &v10);
  DeactivateHelpList_1196F7();
  byte_19C543 = 1;
  if ( v10 == 1 )
    v2 = 292;
  else
    v2 = 293;
  strcpy(v8, GetHString_7A990(v2));
  v6 = v10;
  v5 = v9;
  v3 = FormatLeaderTitle_97588(a1, 1);
  v7[0] = 0;
  v4 = g_orion150 ? (int64_t)(int16_t)a1 << 32 : sprintf(v7, v8, v3, v5, v6);   /* 1.50 92DEF: nop, edx = a1, the text stays unset */
  if ( sub_C7AB8(currentPlayer_19999C, SWORD2(v4), (int)v7) )
  {
    sub_9412B(currentPlayer_19999C, a1);
    byte_19C544 = -1;
  }
  else if ( !byte_19C544 )
  {
    SetMouseList_123E6C((int)unk_18228C, 1);
    byte_199F15 = -1;
  }
  sub_9872C();
  byte_19C543 = 0;
  AssignAutoFunction_1191CA((int)DrawLeadersScreen_93550, 1);
  byte_199F11 = 1;
  return (int)(intptr_t)v7;   /* wave 184: 92E64 mov eax, ebx (ebx = lea [var_198], the sprintf buffer) */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F11: using guessed type char byte_199F11;
// 199F15: using guessed type char byte_199F15;
// 19C543: using guessed type char byte_19C543;
// 19C544: using guessed type char byte_19C544;


//----- (00092E72) --------------------------------------------------------
int16_t sub_92E72_131()
{
  int16_t v0; // bx
  int v1 = 0; // eax
  int v2; // ecx
  int16_t v3; // si
  int16_t i; // dx
  _BOOL1 v6; // [esp+0h] [ebp-10h]
  _BOOL1 v7; // [esp+Ch] [ebp-4h]

  v0 = 0;
  LOWORD(v1) = 0;
  do
  {
    v2 = 2 * (int16_t)v1;
    LOWORD(v1) = v1 + 1;
    *(_WORD *)(v2 + dword_193188) = -1;
  }
  while ( (int16_t)v1 < 67 );
  v3 = 0;
  for ( i = 0; i < 67 && !v3; ++i )
  {
    v1 = leaders_1930DC + 59 * i;
    v6 = *(_BYTE *)(v1 + 35) == 0;
    v7 = *(_BYTE *)(v1 + 35) == 1;
    if ( *(char *)(v1 + 57) >= 0 )
    {
      LOWORD(v1) = *(char *)(v1 + 58);
      if ( (_WORD)v1 == currentPlayer_19999C && (!byte_199F1F && v6 || byte_199F1F && v7) )
      {
        v1 = v0++;
        *(_WORD *)(dword_193188 + 2 * v1) = i;
        if ( v0 >= 4 )
          v3 = 1;
      }
    }
  }
  word_1999A6 = v0;
  return v1;
}
// 1930DC: using guessed type int leaders_1930DC;
// 193188: using guessed type int dword_193188;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A6: using guessed type int16_t word_1999A6;
// 199F1F: using guessed type char byte_199F1F;


//----- (00092F8A) --------------------------------------------------------
void sub_92F8A(int a1)
{
  int16_t i; // bx
  int v2; // eax
  int16_t *v3; // edx

  for ( i = 0; i < 67; ++i )
  {
    v2 = 59 * i + leaders_1930DC;
    if ( *(_BYTE *)(v2 + 35) == 1 )
    {
      v3 = (int16_t *)(2 * i + dword_1930EC);
      if ( *(_WORD *)(v2 + 53) != *v3 && !*(_BYTE *)(v2 + 57) )
        RecalcPlayerColoniesAtStar_E2AB1(*v3, currentPlayer_19999C, a1);
    }
  }
}
// 1930DC: using guessed type int leaders_1930DC;
// 1930EC: using guessed type int dword_1930EC;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00092FDA) --------------------------------------------------------
int sub_92FDA()
{
  int16_t i; // cx
  int result; // eax
  int16_t v2; // dx

  for ( i = 0; i < 67; ++i )
  {
    result = leaders_1930DC + 59 * i;
    v2 = *(char *)(result + 58);
    if ( *(_BYTE *)(result + 57) <= 1u )
    {
      result = *(char *)(result + 58);
      if ( v2 != -1 )
        result = sub_97C64(result, i, 1);
    }
  }
  return result;
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (0009301E) --------------------------------------------------------
void sub_9301E(int16_t *a1, char *a2, int a3, int a4)
{
  int16_t v5; // si
  int v7; // ebx
  int16_t v8; // ax
  int16_t *v9; // edi
  char *v10; // esi
  char v11; // al
  int16_t *v12; // eax
  void *v13; // eax
  int v14; // eax
  int16_t v15; // dx
  int16_t *v16; // edi
  char *v17; // esi
  char v18; // al
  int16_t *v19; // eax
  _BYTE *v20; // eax
  int v21; // edx
  int v22; // ebx
  int16_t *v23; // edi
  char v24; // al
  int16_t *v25; // eax
  int16_t *v26; // edi
  char v27; // al
  int16_t *v28; // eax
  int16_t v29; // cx
  int v30; // edx
  int v31; // [esp-4h] [ebp-1F0h]
  int16_t v32[100]; // [esp+0h] [ebp-1ECh] BYREF
  _BYTE v33[200]; // [esp+C8h] [ebp-124h] BYREF
  _BYTE v34[80]; // [esp+190h] [ebp-5Ch] BYREF
  int16_t v35; // [esp+1E0h] [ebp-Ch] BYREF
  int16_t v36; // [esp+1E4h] [ebp-8h] BYREF
  _BOOL1 v37; // [esp+1E8h] [ebp-4h]

  v5 = (int16_t)a2;
  v37 = byte_199F1F == 0;
  v7 = (int16_t)a2;
  v8 = sub_96E95(a3, a4, (int16_t)a2, (int16_t)a1, &byte_199F0F, &v36, &v35);
  if ( v8 )
  {
    if ( v8 != 1 || v35 == -1 )
    {
      if ( v8 == 1 )
        LocateLeader_97D59(v36, a1, a2);
    }
    else
    {
      v29 = v36;
      v30 = (int16_t)GetLeaderSkillValue_94BB2(currentPlayer_19999C, v36, v35);
      sub_9636D(v35, v30, v29);
    }
  }
  else
  {
    if ( byte_199F15 == v36 )
    {
LABEL_29:
      byte_199F15 = -1;
      return;
    }
    if ( v36 <= -1 )
      return;
    byte_199F15 = v36;
    if ( !byte_19C544 || byte_19C544 == -1 && *(_BYTE *)(leaders_1930DC + 59 * (char)v36 + 57) == 4 )
    {
      TryHireLeader_98062(byte_199F15);
      byte_199F11 = 1;
      if ( !byte_19C544 )
        return;
      goto LABEL_29;
    }
    if ( byte_19C544 == 2 )
    {
      v9 = v32;
      v10 = GetHString_7A990(0x126u);
      do
      {
        v11 = *v10++;
        *(_BYTE *)v9 = v11;
        v9 = (int16_t *)((char *)v9 + 1);
      }
      while ( v11 );
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      v12 = FormatLeaderTitle_97588(byte_199F15, 1);
      sprintf(v33, (char *)v32, v12);
      if ( (uint16_t)Hook150_1E38B2((int)v33, 1u, v7, v32, (int16_t)v10) )   /* 1.50 09313C */
      {
        sub_98771(byte_199F15);
        byte_199F15 = -1;
LABEL_16:
        byte_199F11 = 1;
        return;
      }
      if ( g_orion150 )   /* 1.50 93145: jz 931A4 */
        goto LABEL_931A4;
      v13 = unk_18228C;
LABEL_15:
      SetMouseList_123E6C((int)v13, 1);
      goto LABEL_16;
    }
    if ( byte_19C544 == 1 )
    {
      v14 = 59 * byte_199F15 + leaders_1930DC;
      if ( !(g_orion150 && !Hook150_1E38D2(byte_199F15))   /* 1.50 09318D: sub_1E38D2 */
        && *(_BYTE *)(v14 + 57) && *(_BYTE *)(v14 + 57) != 2 )
      {
        MoveLeaderToPool_943A0(byte_199F15);
        goto LABEL_16;
      }
LABEL_931A4:
      byte_199F15 = -1;
      v13 = defaultMouseList_17CF00;
      byte_19C544 = -1;
      goto LABEL_15;
    }
    if ( v37 )
    {
      if ( word_19991A <= -1 )
        return;
      v15 = *(_WORD *)(13 * word_19991A + dword_192B24 + 11);
      if ( sub_94254(byte_199F15) )
      {
        AssignLeaderDialog_987FB(byte_199F15, v15, v5);
        v21 = 13 * word_19991A;
        byte_199F11 = 1;
        word_19991A = -1;
        *(_BYTE *)(v21 + dword_192B24 + 4) = 0;
        goto LABEL_29;
      }
      v16 = v32;
      v17 = GetHString_7A990(0x127u);
      do
      {
        v18 = *v17++;
        *(_BYTE *)v16 = v18;
        v16 = (int16_t *)((char *)v16 + 1);
      }
      while ( v18 );
      v19 = FormatLeaderTitle_97588(byte_199F15, 0);
      sprintf(v33, (char *)v32, v19);
      v20 = v33;
      goto LABEL_28;
    }
    if ( word_19C540 > -1 && HasColonyAtStar_79D1C(currentPlayer_19999C, word_19C540) )
    {
      if ( sub_94254(byte_199F15) )
      {
        v22 = 59 * byte_199F15;
        if ( *(_WORD *)(leaders_1930DC + v22 + 53) != word_19C540 )
        {
          AssignLeaderDialog_987FB(byte_199F15, word_19C540, v22);
          byte_199F11 = 1;
        }
        goto LABEL_29;
      }
      if ( *(_BYTE *)(59 * byte_199F15 + leaders_1930DC + 57) == 4 )
      {
        v23 = v32;
        v17 = GetHString_7A990(0x127u);
        do
        {
          v24 = *v17++;
          *(_BYTE *)v23 = v24;
          v23 = (int16_t *)((char *)v23 + 1);
        }
        while ( v24 );
        v25 = FormatLeaderTitle_97588(byte_199F15, 0);
        sprintf(v34, (char *)v32, v25);
      }
      else
      {
        v26 = v32;
        v17 = GetHString_7A990(0x128u);
        do
        {
          v27 = *v17++;
          *(_BYTE *)v26 = v27;
          v26 = (int16_t *)((char *)v26 + 1);
        }
        while ( v27 );
        v31 = stars_19306C + 113 * word_19C540;
        v28 = FormatLeaderTitle_97588(byte_199F15, 0);
        sprintf(v34, (char *)v32, v28, v31);
      }
      v20 = v34;
LABEL_28:
      ShowLeaderDialog_94B3A((int)v20, 0, v7, v32, (int16_t)v17);
      goto LABEL_29;
    }
  }
}
// 932F1: conditional instruction was optimized away because al.1==0
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192B24: using guessed type int dword_192B24;
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 19991A: using guessed type int16_t word_19991A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F0F: using guessed type char byte_199F0F;
// 199F11: using guessed type char byte_199F11;
// 199F15: using guessed type char byte_199F15;
// 199F1F: using guessed type char byte_199F1F;
// 19C540: using guessed type int16_t word_19C540;
// 19C544: using guessed type char byte_19C544;


//----- (000933F2) --------------------------------------------------------
int sub_933F2( int a1)
{
  int v2; // esi
  int16_t v3; // cx
  int v4; // eax
  int16_t v5; // bx
  int v6; // eax
  int16_t v7; // ax
  int v8; // ebx
  int v9; // ebx
  int result; // eax
  int v11; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 59 * a1;
  v3 = *(char *)(v2 + leaders_1930DC + 58);
  sub_979A0(a1);
  v4 = v2 + leaders_1930DC;
  if ( *(_BYTE *)(v2 + leaders_1930DC + 35) == 1 )
  {
    v5 = *(_WORD *)(v4 + 53);
    if ( v5 != -1 )
    {
      if ( *(_BYTE *)(v4 + 57) == 5 )
        *(_BYTE *)(stars_19306C + 113 * v5 + 40) = 0;
      if ( v3 != -1 )
      {
        v6 = 113 * v5 + stars_19306C + v3;
        if ( *(char *)(v6 + 66) == a1 )
          *(_BYTE *)(v6 + 66) = -1;
      }
    }
  }
  else if ( !*(_BYTE *)(v4 + 35) && v3 != -1 )
  {
    v7 = *(_WORD *)(v4 + 53);
    v8 = v7;
    if ( v7 != -1 && GetShipOwner_77FF5(v7) == v3 )
    {
      v9 = 129 * v8;
      if ( a1 == *(_WORD *)(v9 + ships_197F9C + 116) )
        *(_WORD *)(v9 + ships_197F9C + 116) = -1;
    }
  }
  result = 59 * a1;
  v11 = leaders_1930DC;
  *(_BYTE *)(leaders_1930DC + result + 55) = 0;
  *(_BYTE *)(v11 + result + 57) = -1;
  *(_WORD *)(v11 + result + 53) = -1;
  *(_BYTE *)(v11 + result + 58) = -1;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (000934CF) --------------------------------------------------------
void UpdateLeaderTimers_934CF(int a1)
{
  int16_t i; // bx
  int v2; // eax

  for ( i = 0; i < 67; ++i )
  {
    v2 = 59 * i + leaders_1930DC;
    if ( *(_BYTE *)(v2 + 57) == 4 )
    {
      if ( (char)++*(_BYTE *)(v2 + 55) >= 30 )
        Hook150_1E31F3(i);   /* 1.50 0934F2 */
    }
    else if ( *(_BYTE *)(v2 + 57) == 1
           && *(char *)(v2 + 55) > 0
           && (*(_BYTE *)(v2 + 55))-- == 1
           && *(_BYTE *)(v2 + 35) == 1 )
    {
      RecalcPlayerColoniesAtStar_E2AB1(*(_WORD *)(v2 + 53), *(char *)(v2 + 58), a1);
    }
  }
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00093550) --------------------------------------------------------
void DrawLeadersScreen_93550( int a1)
{
  int16_t i; // bx
  int16_t *v2; // eax
  int v3; // ebx
  int v4; // ebx
  char *v5; // eax
  char *v6; // eax
  char *v7; // esi
  int16_t v8; // di
  int v9; // eax
  int v10; // eax
  uint16_t v11; // ax
  char *v12; // eax
  int16_t v13; // ax
  int v14; // ebx
  int v15; // edx
  int v16; // eax
  int v17; // [esp-8h] [ebp-4Eh]
  int v18; // [esp-8h] [ebp-4Eh]
  int v19; // [esp-4h] [ebp-4Ah]
  int v20; // [esp-4h] [ebp-4Ah]
  int v21; // [esp-4h] [ebp-4Ah]
  char v22[100]; // [esp+0h] [ebp-46h] BYREF
  _BYTE v23[80]; // [esp+64h] [ebp+1Eh] BYREF
  int16_t v24; // [esp+B4h] [ebp+6Eh] BYREF
  int v25; // [esp+B8h] [ebp+72h]
  int16_t v26; // [esp+BCh] [ebp+76h] BYREF
  int v27; // [esp+C0h] [ebp+7Ah]
  _BOOL1 v28; // [esp+C4h] [ebp+7Eh]

  v28 = byte_199F1F == 0;
  if ( byte_199F11 || word_19994C || byte_19C543 )
    DrawLeadersBackground_93A1E();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  if ( v28 )
  {
    if ( byte_19C545 )
    {
      byte_19C545 = 0;
    }
    else
    {
      if ( UpdateScrollBar_A0226((int16_t *)dword_1975C4, (void (*)(_DWORD))sub_73873) )
        word_19991C = -1;
      if ( word_1999D8 > -1 )
        sub_732D6(29, (int)sub_73873, a1);
    }
  }
  else
  {
    sub_974A6(word_19C53E);
  }
  DrawGalaxyMinimap_90C4F(235, 306, a1, 318, 169, 0, 0, 0, 0, 1, 0, 0);
  sub_734F1(29);
  sub_737A2();
  if ( word_19990E > -1 )
    DrawFleetInfoPanel_957E3(word_19990E);
  if ( word_1999D8 > -1 && v28 )
    sub_72F19();
  if ( word_19991C > -1 && v28 )
    sub_964BB();
  for ( i = 0; i < word_1999A6; ++i )
  {
    v2 = (int16_t *)(2 * i + dword_193188);
    if ( *v2 > -1 )
      sub_973CC(i, *v2);
  }
  if ( byte_19C544 == 2 )
  {
    FlicSetFrame_12B753(dword_1930FC, 1);
    v3 = dword_1930FC;
  }
  else
  {
    if ( word_19C538 != -1000 )
      goto LABEL_31;
    v3 = dword_1930E8;
  }
  FlicDraw_12A478(463, 441, v3);
LABEL_31:
  if ( byte_19C544 == 1 )
  {
    FlicSetFrame_12B753(dword_193110, 1);
    v4 = dword_193110;
  }
  else
  {
    if ( word_19C53A != -1000 )
      goto LABEL_36;
    v4 = dword_193104;
  }
  FlicDraw_12A478(388, 441, v4);
LABEL_36:
  if ( !sub_9427B() )
    FlicDraw_12A478(313, 441, dword_193100);
  if ( !byte_19C544 )
  {
    FlicDraw_12A478(300, 441, dword_19310C);
    if ( byte_199F0F > -1 )
    {
      GetLeaderCosts_93D8E(byte_199F0F, &v24, &v26);
      if ( v26 )
      {
        v20 = v26;
        v17 = v24;
        v6 = GetHString_7A990(0x121u);
        sprintf(v23, v6, v17, v20);
      }
      else
      {
        v19 = v24;
        v5 = GetHString_7A990(0x129u);
        sprintf(v23, v5, v19);
      }
      FitFontToWidth_8FDA1((int)v23, (int)&unk_182284, 4, 2, 0, 132, 1);
      Print_1212B3(315, 450, (int)v23);
    }
  }
  if ( !v28 && word_19C53E != -1 )
  {
    v7 = (char *)(113 * word_19C53E + stars_19306C);
    v25 = 466;
    v8 = v7[currentPlayer_19999C + 66];
    v9 = v7[currentPlayer_19999C + 66];
    v27 = 210;
    if ( v9 == -1 )
    {
      strcpy(v22, v7);
    }
    else
    {
      v10 = leaders_1930DC + 59 * v8;
      if ( *(char *)(v10 + 55) <= 0 )
      {
        sprintf(v22, "%s (%s)", v7, (char *)(leaders_1930DC + 59 * v8));
      }
      else
      {
        v21 = *(char *)(v10 + 55);
        v18 = leaders_1930DC + 59 * v8;
        if ( *(_BYTE *)(v10 + 55) == 1 )
          v11 = 146;
        else
          v11 = 147;
        v12 = GetHString_7A990(v11);
        sprintf(v22, v12, v7, v18, v21);
      }
    }
    FitFontToWidth_8FDA1((int)v22, (int)&unk_182284, 3, 2, 0, 203, 1);
    PrintCentered_1210FD(v25, v27, (int)v22);
  }
  if ( byte_199F09 == 99 )
  {
    if ( v28 )
    {
      FlicSetFrame_12B753(dword_193164, 1);
      v13 = 156;
      v14 = dword_193164;
    }
    else
    {
      FlicSetFrame_12B753(dword_19316C, 1);
      v13 = 10;
      v14 = dword_19316C;
    }
    FlicDraw_12A478(v13, 11, v14);
  }
  if ( byte_199F1F == 1 )
  {
    FlicSetFrame_12B753(dword_193164, 0);
    FlicDraw_12A478(160, 10, dword_193164);
    v15 = 1;
    v16 = dword_19316C;
  }
  else
  {
    FlicSetFrame_12B753(dword_193164, 1);
    FlicDraw_12A478(160, 10, dword_193164);
    v16 = dword_19316C;
    v15 = 0;
  }
  FlicSetFrame_12B753(v16, v15);
  FlicDraw_12A478(7, 10, dword_19316C);
  if ( !((uint8_t)++byte_19C546 % 25) )
  {
    byte_19C546 = 0;
    byte_19C547 = -byte_19C547;
  }
  if ( !((uint8_t)byte_19C546 % 5) )
    byte_19C548 += byte_19C547;
  mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x92E66 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 1930E8: using guessed type int dword_1930E8;
// 1930FC: using guessed type int dword_1930FC;
// 193100: using guessed type int dword_193100;
// 193104: using guessed type int dword_193104;
// 19310C: using guessed type int dword_19310C;
// 193110: using guessed type int dword_193110;
// 193164: using guessed type int dword_193164;
// 19316C: using guessed type int dword_19316C;
// 193188: using guessed type int dword_193188;
// 1975C4: using guessed type int dword_1975C4;
// 19990E: using guessed type int16_t word_19990E;
// 19991C: using guessed type int16_t word_19991C;
// 19994C: using guessed type int16_t word_19994C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A6: using guessed type int16_t word_1999A6;
// 1999D8: using guessed type int16_t word_1999D8;
// 199F09: using guessed type char byte_199F09;
// 199F0F: using guessed type char byte_199F0F;
// 199F11: using guessed type char byte_199F11;
// 199F1F: using guessed type char byte_199F1F;
// 19C538: using guessed type int16_t word_19C538;
// 19C53A: using guessed type int16_t word_19C53A;
// 19C53E: using guessed type int16_t word_19C53E;
// 19C543: using guessed type char byte_19C543;
// 19C544: using guessed type char byte_19C544;
// 19C545: using guessed type char byte_19C545;
// 19C546: using guessed type char byte_19C546;
// 19C547: using guessed type char byte_19C547;
// 19C548: using guessed type char byte_19C548;


//----- (00093A1E) --------------------------------------------------------
void DrawLeadersBackground_93A1E()
{
  int16_t i; // cx
  int16_t *v1; // ebx
  int v2; // edi
  int v3; // esi
  int v4; // eax
  int v5; // ebx
  int v6; // [esp+0h] [ebp-Ch]
  _BOOL1 v7; // [esp+8h] [ebp-4h]

  v7 = byte_199F1F == 0;
  SetPageBack_124D7A();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  Fill_128C32(0, 0, 639, 479, 0);
  for ( i = 0; i < word_1999A6; ++i )
  {
    v6 = *(int16_t *)(dword_193188 + 2 * i);
    if ( v6 > -1 )
    {
      v1 = ((int16_t *)(uintptr_t)*(uint32_t *)(6 * i + dword_19C458));
      v2 = (75 - *v1) / 2 + 12;
      v3 = (90 - v1[1]) / 2 + 37 + 109 * i;
      v4 = leaders_1930DC + 59 * v6;
      if ( *(char *)(v4 + 55) > 0 || *(_BYTE *)(v4 + 57) == 4 )
        v1 = (int16_t *)(intptr_t)*(uint32_t *)(dword_19C458 + 6 * (i + 4));
      FlicDraw_12A478(v2, v3, (int)v1);
    }
  }
  FlicDraw_12A478(0, 0, dword_193168);
  if ( v7 )
    v5 = dword_193124;
  else
    v5 = dword_193154;
  FlicDraw_12A478(300, 12, v5);
  CopyBackToOff_124E36();
  byte_199F11 = 0;
  if ( word_19994C )
    word_19994C = 0;
  SetPageOff_124D41();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x94800 je epilog funkce */
}
// 1930DC: using guessed type int leaders_1930DC;
// 193124: using guessed type int dword_193124;
// 193154: using guessed type int dword_193154;
// 193168: using guessed type int dword_193168;
// 193188: using guessed type int dword_193188;
// 19994C: using guessed type int16_t word_19994C;
// 1999A6: using guessed type int16_t word_1999A6;
// 199F11: using guessed type char byte_199F11;
// 199F1F: using guessed type char byte_199F1F;
// 19C458: using guessed type int dword_19C458;


//----- (00093B65) --------------------------------------------------------
int sub_93B65()
{
  return FlicDraw_12A478(300, 12, dword_193154);
}
// 193154: using guessed type int dword_193154;


//----- (00093B7F) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x93B77 */
int sub_93B7F(void)
{
  int r1;

  r1 = FlicDraw_12A478(300, 12, (int)(intptr_t)dword_193124);
  return r1;
}


