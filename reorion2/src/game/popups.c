#include <stdarg.h>
#include "orion_common.h"

/* input context, star popups, targets, sliders, tax, orbital attack, new game (0xC6AF9 - 0xCDED3) */

//----- (000C6AF9) --------------------------------------------------------
_DWORD *LoadFirePoints_C6AF9()
{
  int16_t v0; // si
  int v1; // edi
  _DWORD *result; // eax

  v0 = 0;
  dword_1A0C60 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 7056);
  do
  {
    if ( v0 )
    {
      v1 = v0;
      result = LbxReloadNextRecords_126C37((int)aFireptsLbx, 0, dword_1A0C60, v0, 1u, 784);
    }
    else
    {
      v1 = 0;
      result = LbxReloadRecords_126BDD((int)aFireptsLbx, 0, dword_1A0C60, 0, 1u, 784);
    }
    dword_1A0C40[v1] = (int)result;
    ++v0;
  }
  while ( v0 < 8 );
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A0C40: using guessed type int dword_1A0C40[];
// 1A0C60: using guessed type int dword_1A0C60;


//----- (000C6B6B) --------------------------------------------------------
int sub_C6B6B( int a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 <= 10 || byte_18248D )
  {
    a3 = 1;
  }
  else if ( a2 >= 30 )
  {
    if ( a2 >= 60 )
    {
      if ( a2 > 98 )
      {
        if ( a2 == 99 )
          a3 = 5;
      }
      else
      {
        a3 = 4;
      }
    }
    else
    {
      a3 = 3;
    }
  }
  else
  {
    a3 = 2;
  }
  if ( a1 == 27 )
  {
    if ( (int16_t)a3 < 2 )
      return 2;
    return (int16_t)a3;
  }
  return a3;
}
// 18248D: using guessed type char byte_18248D;


//----- (000C6BD0) --------------------------------------------------------
int sub_C6BD0(
        _WORD *a1,
        _WORD *a2,
        int a3, int a4, int a5,
        int a6, int a7, unsigned int a8, unsigned int a9, int a10)
{
  int v11; // ebx
  int result; // eax
  int16_t v13; // ax
  int v14; // ebx
  int v15; // eax
  int16_t v16; // cx
  int v17; // [esp+0h] [ebp-8h] BYREF
  int v18; // [esp+4h] [ebp-4h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a10 = (int16_t)a10;   /* wave 185: the stack word arg_14 is read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v11 = (int16_t)sub_C6B6B(a3, a4, a3);
  if ( v11 % 2 == 1 && (result = a10, a10 == v11 - 1) )
  {
    *a1 = 0;
    *a2 = 0;
  }
  else
  {
    if ( a5 < 8 )
      v13 = players_197F98[a5].color;
    else
      v13 = 0;
    v14 = dword_1A0C40[v13] + 16 * a7;
    v15 = (a9 + a10) % 4;
    v16 = *(_WORD *)(v14 + 4 * v15);
    LOWORD(v14) = *(_WORD *)(v14 + 4 * v15 + 2);
    v18 = v16 - 26;
    v17 = (int16_t)v14 - 24;
    sub_1387B2(-(int16_t)((360 * a8 - (__CFSHL__((360 * a8) >> 31, 4) + 16 * ((360 * a8) >> 31))) >> 4), &v18, &v17);
    *a1 = v18;
    result = v17;
    *a2 = v17;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1A0C40: using guessed type int dword_1A0C40[];


//----- (000C6CA4) --------------------------------------------------------
void sub_C6CA4()
{
  word_1831A8 = 0;
}
// 1831A8: using guessed type int16_t word_1831A8;


//----- (000C6CAE) --------------------------------------------------------
unsigned int sub_C6CAE(unsigned int result, int a2, int a3, int a4, int a5)
{
  int16_t v5; // si

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  v5 = result;
  if ( word_1831A8 < 100 )
  {
    result = 12 * word_1831A8;
    word_1A0C64[result / 2] = v5;
    word_1A0C66[result / 2] = a2;
    dword_1A0C6A[result / 4] = a3;
    byte_1A0C6E[result] = a4;
    ++word_1831A8;
    byte_1A0C6F[result] = a5;
  }
  return result;
}
// 1831A8: using guessed type int16_t word_1831A8;
// 1A0C64: using guessed type int16_t word_1A0C64[];
// 1A0C66: using guessed type int16_t word_1A0C66[];
// 1A0C6A: using guessed type int dword_1A0C6A[];


//----- (000C6CF7) --------------------------------------------------------
int16_t sub_C6CF7()
{
  int16_t i; // dx
  int16_t result; // ax

  for ( i = 0; i < word_1831A8; ++i )
    result = sub_C6D10(i);
  return result;
}
// 1831A8: using guessed type int16_t word_1831A8;


//----- (000C6D10) --------------------------------------------------------
int16_t sub_C6D10( int a1)
{
  unsigned int v2; // esi
  int v3; // eax
  char v4; // dl

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 12 * a1;
  FlicSetFrame_12B753(dword_1A0C6A[v2 / 4], word_1A0C68[v2 / 2]);
  if ( byte_1A0C6F[v2] )
  {
    SetWindow_128AB6(0, 0, 639, 479);
    EnableClipping_12B634();
    FlicDraw_12A478(word_1A0C64[v2 / 2], word_1A0C66[v2 / 2], dword_1A0C6A[v2 / 4]);
    DisableClipping_12B65C();
  }
  else
  {
    FlicDraw_12A478(word_1A0C64[v2 / 2], word_1A0C66[v2 / 2], dword_1A0C6A[v2 / 4]);
  }
  v3 = 12 * a1;
  v4 = byte_1A0C6E[v3];
  ++*(int16_t *)((char *)word_1A0C68 + v3);
  if ( v4 )
  {
    if ( v4 == 1 )
    {
      LOWORD(v3) = word_1A0C68[6 * a1];
      if ( (int16_t)v3 >= *(int16_t *)(dword_1A0C6A[3 * a1] + 6) )
      {
        LOWORD(v3) = (uint16_t)RemoveArrayItem_1331D2(a1, (int)word_1A0C64, 12, 100);
        --word_1831A8;
      }
    }
  }
  else if ( word_1A0C68[6 * a1] >= *(int16_t *)(dword_1A0C6A[3 * a1] + 6) )
  {
    word_1A0C68[6 * a1] = 0;
  }
  return v3;
}
// 1831A8: using guessed type int16_t word_1831A8;
// 1A0C64: using guessed type int16_t word_1A0C64[];
// 1A0C66: using guessed type int16_t word_1A0C66[];
// 1A0C68: using guessed type int16_t word_1A0C68[];
// 1A0C6A: using guessed type int dword_1A0C6A[];


//----- (000C6DFB) --------------------------------------------------------
_BYTE *sub_C6DFB( int a1)
{
  _BYTE *result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = RemoveArrayItem_1331D2(a1, (int)word_1A0C64, 12, 100);
  --word_1831A8;
  return result;
}
// 1831A8: using guessed type int16_t word_1831A8;
// 1A0C64: using guessed type int16_t word_1A0C64[];


//----- (000C6E7E) --------------------------------------------------------
int16_t PushInputContext_C6E7E()
{
  int16_t result; // ax

  result = SaveInputContext_10FE41((int)&unk_1A11F8 + 18 * inputContextDepth_1831C2);
  ++inputContextDepth_1831C2;
  return result;
}
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;


//----- (000C6EBF) --------------------------------------------------------
char sub_C6EBF( int a1, int a2)
{
  int16_t i; // ax
  int v5; // edx
  int v6; // edx

  for ( i = 0; i < 5; ++i )
  {
    v5 = stars_19306C[a2].planetIndex[i];
    if ( v5 != -1 )
    {
      v6 = planets_1930D4[v5].colony;
      if ( v6 != -1 && (int8_t)colonies_192B18[v6].owner == a1 )
        return 1;
    }
  }
  return 0;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000C6F26) --------------------------------------------------------
void sub_C6F26()
{
  dword_1A1130 = 0;
  dword_1A1114 = 0;
  dword_1831B2 = 0;
}
// 1831B2: using guessed type int dword_1831B2;
// 1A1114: using guessed type int dword_1A1114;
// 1A1130: using guessed type int dword_1A1130;


//----- (000C6F51) --------------------------------------------------------
int sub_C6F51( int a1, int a2)
{
  int16_t v2; // ax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( !dword_1A1130 )
  {
    if ( a2 == 9 )
      v2 = sub_FEB40(a1) + 15;
    else
      v2 = a2 + 4;
    dword_1A1130 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, v2, mainPool_192ED4);
  }
  if ( !dword_1A1114 )
    dword_1A1114 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 0, mainPool_192ED4);
  return dword_1A1130;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1114: using guessed type int dword_1A1114;
// 1A1130: using guessed type int dword_1A1130;


//----- (000C6FB8) --------------------------------------------------------
int sub_C6FB8( int a1)
{
  int v1; // ebx
  int v2; // edx
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( !dword_1831B2 )
  {
    v1 = mainPool_192ED4;
    v2 = a1;
    v3 = GetEString_CDF5C(368);
    dword_1831B2 = (int)LbxReloadNextRecords_126C37(v3, v2, v1, 0, 1u, 600);
  }
  return dword_1831B2;
}
// 1831B2: using guessed type int dword_1831B2;
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000C6FF3) --------------------------------------------------------
int sub_C6FF3( int a1, int a2, int a3, int a4)
{
  int v6; // ecx
  int v7; // ebx
  int v9; // [esp-4h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v9 = sub_C6FB8(a3);
  v6 = dword_18F9B8[a3];
  v7 = sub_C6F51(a4, a3);
  return sub_C7318(a1, a2, v7, v6, v9);
}
// 18F9B8: using guessed type int dword_18F9B8[];


//----- (000C702E) --------------------------------------------------------
void OpenStarPopup_C702E( int a1, int16_t *a2)
{
  int v3; // eax
  int v4; // ebx
  bool v5; // eax
  int16_t v6; // [esp+0h] [ebp-8h] BYREF
  int16_t v7; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( currentScreen_199A08 )
    byte_1831C4 = 0;
  word_1A123E = sub_124C3B();
  sub_124C08();
  v3 = a2[1];
  popupX_1A123A = 320 - *a2 / 2;
  popupY_1A123C = 240 - v3 / 2;
  if ( a1 == -1 )
  {
    v4 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
    if ( *(int16_t *)(v4 + 41) <= 0 )
      a1 = 0;
    else
      a1 = planets_1930D4[*(int16_t *)(v4 + 41)].star;
  }
  word_1831AC = a1;
  dword_19F82C = a1;
  sub_119441();
  sub_117174(3);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  CopyOffToBack_124DEC();
  SetPageOff_124D41();
  if ( byte_1831C4 && IsStarOnMapView_8A188(a1) )
    sub_8238B(stars_19306C[a1].x, stars_19306C[a1].y);
  if ( !word_1831C0 )
  {
    GetAutoFunction_107AF(&dword_1A11C0);
    CallStoredFunction_107C2((int (**)(void))&dword_1A11C0);
    v5 = !byte_1831C4 || !IsStarOnMapView_8A188(a1);
    if ( v5 && !byte_1831B6 )
    {
      TogglePagesWithAudio_1077D(v5, 0, 0, 0);
      redrawBackground_182ACA = 1;
      CallStoredFunction_107C2((int (**)(void))&dword_1A11C0);
    }
    goto LABEL_20;
  }
  if ( word_1831C0 == 1 )
  {
    GetAutoFunction_107AF(&dword_1A11BC);
    redrawBackground_182ACA = 1;
    CallStoredFunction_107C2((int (**)(void))&dword_1A11C0);
    redrawBackground_182ACA = 1;
    CallStoredFunction_107C2(&dword_1A11BC);
LABEL_20:
    ++word_1831C0;
  }
  if ( byte_1831C4 )
  {
    GetStarMapPosition_85B93(a1, &v7, &v6);
    sub_11E718();
    if ( byte_199BE0 )
    {
      if ( inputContextDepth_1831C2 < 1 )
      {
        if ( mapScale_199992 != mapScaleMax_1999A0 && !IsStarOnMapView_8A188(a1) )
        {
          sub_8238B(stars_19306C[a1].x, stars_19306C[a1].y);
          GetStarMapPosition_85B93(a1, &v7, &v6);
        }
        sub_83EFD(v7, v6, popupX_1A123A, popupY_1A123C, *a2, a2[1], -1);
      }
    }
  }
  if ( byte_1831B6 )
    byte_1831B6 = 0;
  redrawBackground_182ACA = 1;
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831AC: using guessed type int16_t word_1831AC;
// 1831B6: using guessed type char byte_1831B6;
// 1831C0: using guessed type int16_t word_1831C0;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 1831C4: using guessed type char byte_1831C4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199992: using guessed type int16_t mapScale_199992;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199BE0: using guessed type char byte_199BE0;
// 19F82C: using guessed type int dword_19F82C;
// 1A11BC: using guessed type int (*dword_1A11BC)(void);
// 1A11C0: using guessed type int dword_1A11C0;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;
// 1A123E: using guessed type int16_t word_1A123E;


//----- (000C7283) --------------------------------------------------------
void PopInputContext_C7283(int a1, int a2)
{
  int *v2; // eax

  if ( inputContextDepth_1831C2 > 0 )
    RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
  DeactivateAutoFunction_119281();
  if ( word_1831C0 == 1 )
  {
    v2 = &dword_1A11C0;
LABEL_7:
    SetAutoFunction_107BA(v2);
    --word_1831C0;
    goto LABEL_8;
  }
  if ( word_1831C0 == 2 )
  {
    v2 = (int *)&dword_1A11BC;
    goto LABEL_7;
  }
LABEL_8:
  CopyBackToOff_124E36();
  word_19994C = 1;
  ReleaseBlock_1113CC(mainPool_192ED4, a2);
  sub_C5B64(word_1A123E);
  byte_199F21 = 0;
  byte_1831C4 = 1;
  DeactivateHelpList_1196F7();
  byte_199F35 = 1;
}
// 1831C0: using guessed type int16_t word_1831C0;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 1831C4: using guessed type char byte_1831C4;
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199F21: using guessed type char byte_199F21;
// 199F35: using guessed type char byte_199F35;
// 1A11BC: using guessed type int (*dword_1A11BC)(void);
// 1A11C0: using guessed type int dword_1A11C0;
// 1A123E: using guessed type int16_t word_1A123E;


//----- (000C7318) --------------------------------------------------------
int sub_C7318( int a1, int a2, int a3, int a4, int a5)
{
  _DWORD v7[2]; // [esp+10h] [ebp-8h] BYREF

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v7[0] = 7565678;
  v7[1] = 0;
  Fill_128C32(
    (int16_t)(a1 + 3),
    (int16_t)(a2 + 3),
    (int16_t)(*(_WORD *)dword_1A1114 + a1 - 3),
    (int16_t)(*(_WORD *)(dword_1A1114 + 2) + a2 - 3),
    0);
  FlicDraw_12A478(a1, a2, dword_1A1114);
  FlicDraw_12A478(a1 + 4, a2 + 4, a3);
  SetFontStyle_120BB5(1, (int)v7);
  PrintCentered_1210FD(a1 + 222, a2 + 10, a4);
  return PrintWrappedTextEx_103915(2, (int16_t)(a1 + 120), (int16_t)(a2 + 23), a5, 205);   /* wave 182: 0xC73DA */
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 1A1114: using guessed type int dword_1A1114;


//----- (000C754A) --------------------------------------------------------
char sub_C754A()
{
  _WORD *v0; // ecx
  int v1; // eax
  _WORD *v2; // ecx
  int v3; // eax
  _WORD *v4; // ecx
  int v5; // eax
  uint16_t v6; // ax
  _BYTE *v7; // eax
  _WORD *v9; // ecx
  int v10; // eax
  _WORD *v11; // ecx
  int v12; // eax
  uint16_t v13; // ax
  _BYTE *v14; // [esp-14h] [ebp-18h]
  _BYTE *v15; // [esp-14h] [ebp-18h]
  _BYTE *v16; // [esp-14h] [ebp-18h]
  _BYTE *v17; // [esp-14h] [ebp-18h]
  _BYTE *v18; // [esp-14h] [ebp-18h]

  sub_119441();
  sub_117174(3);
  if ( word_1A1238 )
  {
    if ( word_1A1238 == 3 )
    {
      v14 = (_BYTE *)GetEString_CDF5C(384);
      v0 = (_WORD *)dword_1A1144;
      v1 = GetEString_CDF5C(12);
      word_1A11D4 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 44, popupY_1A123C + 226, v1, v0, v14, 40);
      v15 = (_BYTE *)GetEString_CDF5C(561);
      v2 = (_WORD *)dword_1A1148;
      v3 = GetEString_CDF5C(12);
      word_1A11D2 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 175, popupY_1A123C + 226, v3, v2, v15, 40);
    }
    else
    {
      v16 = (_BYTE *)GetEString_CDF5C(384);
      v4 = (_WORD *)dword_1A1144;
      v5 = GetEString_CDF5C(12);
      v6 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 44, popupY_1A123C + 226, v5, v4, v16, 40);
      word_1A11D2 = -1000;
      word_1A11D4 = v6;
    }
    v7 = (_BYTE *)GetEString_CDF5C(12);
    word_1A11C4 = AddHiddenField_11438B(0, 0, 639, 479, v7, 0);
  }
  else
  {
    v17 = (_BYTE *)GetEString_CDF5C(436);
    v9 = (_WORD *)dword_1A1144;
    v10 = GetEString_CDF5C(12);
    word_1A11D4 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 44, popupY_1A123C + 226, v10, v9, v17, 40);
    v18 = (_BYTE *)GetEString_CDF5C(316);
    v11 = (_WORD *)dword_1A1148;
    v12 = GetEString_CDF5C(12);
    v13 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 175, popupY_1A123C + 226, v12, v11, v18, 40);
    word_1A11C4 = -1000;
    word_1A11D2 = v13;
  }
  return sub_97529(popupX_1A123A, popupY_1A123C + 53, word_1831C6);
}
// 1831C6: using guessed type int16_t word_1831C6;
// 1A1144: using guessed type int dword_1A1144;
// 1A1148: using guessed type int dword_1A1148;
// 1A11C4: using guessed type int16_t word_1A11C4;
// 1A11D2: using guessed type int16_t word_1A11D2;
// 1A11D4: using guessed type int16_t word_1A11D4;
// 1A1238: using guessed type int16_t word_1A1238;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C760E) --------------------------------------------------------
int sub_C760E(int a1, int a2, char *a3)
{
  char *v3; // ebx
  int16_t i; // cx
  uint8_t v4; // [ebp-4h]
  uint8_t *v5;
  int v6;

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  /* wave 182: rewritten from the asm - eax = player (var_C), edx = leader,
     ebx = output buffer (Hex-Rays merged them into an int64 and cut the
     buffer pointer to 16 bits) */
  a2 = (int16_t)a2;
  v3 = a3;
  v6 = 0;
  for ( i = 0; i < 3; ++i )
  {
    v4 = *(uint8_t *)(leaders_1930DC + 59 * a2 + i + 46);
    if ( v4 )
    {
      if ( i )
        v3 += sprintf(v3, asc_179E1C);
      else
        v3 += sprintf(v3, (char *)GetEString_CDF5C(208));
      v6 = sprintf(v3, (char *)GetEString_CDF5C(7), (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * v4));
      v3 += v6;
    }
  }
  if ( a2 == 47 )
  {
    v5 = (uint8_t *)players_197F98 + 3753 * (int16_t)a1;
    if ( !(*(char *)(v5 + 2207) % 2) )
    {
      v6 = sprintf(v3, (char *)GetEString_CDF5C(207), (char *)(intptr_t)dword_192228[(int16_t)(*(char *)(v5 + 2207) + 1)]);
      v3 += v6;
    }
  }
  if ( v3 == a3 )
    v6 = sprintf(a3, (char *)GetEString_CDF5C(12));
  return v6;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 192228: using guessed type int dword_192228[];
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000C76FA) --------------------------------------------------------
void DrawHireLeaderDialog_C76FA()
{
  char *v0; // eax
  int16_t v1; // ax
  char *v2; // eax
  int16_t *v3; // eax
  int16_t *v4; // [esp-10h] [ebp-186h]
  int v5; // [esp-Ch] [ebp-182h]
  int v6; // [esp-8h] [ebp-17Eh]
  int16_t *v7; // [esp-8h] [ebp-17Eh]
  int v8; // [esp-4h] [ebp-17Ah]
  /* wave 182: v9..v10 are one 500-byte record in the frame (ebp-176h) */
  _BYTE blkC76FA_v9[500];
#define v9 (*(int64_t *)(blkC76FA_v9 + 0))
#define v10 (*(int *)(blkC76FA_v9 + 8))
  _BYTE v11[500]; // [esp+1F4h] [ebp+7Eh] BYREF

  if ( redrawBackground_182ACA || word_19994C )
  {
    byte_199F28 = 1;
    RedrawStoredScreen_C7F84();
    FlicDraw_12A478(popupX_1A123A, popupY_1A123C, dword_1A113C);
    sub_972EE(popupX_1A123A, popupY_1A123C + 53, word_1831C6);
    FlicDraw_12A478(popupX_1A123A + 13, popupY_1A123C + 55, dword_1A1140);
    if ( byte_1831C5 && !g_orion150 )   /* 1.50 C7790: jmp */
    {
      PrintWrappedCenteredV_C5F14(popupX_1A123A + 14, popupY_1A123C + 149, 281, 62, dword_1A11B8);
LABEL_15:
      v3 = FormatLeaderTitle_97588(word_1831C6, 1);
      PrintWrappedCenteredV_C5F14(popupX_1A123A + 11, popupY_1A123C + 12, 285, 33, (int)v3);
      CopyOffToBack_124DEC();
      return;
    }
    switch ( g_orion150 && word_1A1238 == 2 ? 0 : word_1A1238 )   /* 1.50 0C77C5: sub_1E4333 - 2 as 0 */
    {
      case 0:
        sub_C760E(word_1831B0, word_1831C6, (char *)&v9);   /* wave 182: 0xC77E1 ebx = var_3E8 */
        v6 = (int16_t)GetLeaderUpkeep_94A9D(word_1831B0, word_1831C6);
        v5 = (int16_t)sub_97A29(word_1831B0, word_1831C6);
        v4 = FormatLeaderTitle_97588(word_1831C6, 0);
        v0 = (char *)Hook150_1E4346(2);   /* 1.50 0C782B */
        sprintf(v11, v0, v4, v5, v6, &v9);
LABEL_14:
        /* vlna 122: asm DrawHireLeaderDialog_C76FA - eax=popupX_1A123A+0Eh, edx=popupY_1A123C+95h,
           ebx=119h, ecx=3Eh */
        sub_1031C6((int16_t)(popupX_1A123A + 14), (int16_t)(popupY_1A123C + 149),
                   281, 62, (int)v11, 2);
        goto LABEL_15;
      case 1:
        v8 = (int16_t)sub_97A29(word_1831B0, word_1831C6);
        v7 = FormatLeaderTitle_97588(word_1831C6, 0);
        v1 = 6;
        break;
      case 2:
        v8 = (int16_t)sub_97A29(word_1831B0, word_1831C6);
        v7 = FormatLeaderTitle_97588(word_1831C6, 0);
        v1 = 5;
        break;
      case 3:
        v8 = (int16_t)sub_97A29(word_1831B0, word_1831C6);
        v7 = FormatLeaderTitle_97588(word_1831C6, 0);
        v1 = 4;
        break;
      default:
        goto LABEL_14;
    }
    v2 = (char *)GetEString_CDF5C(v1);
    sprintf(v11, v2, v7, v8);
    goto LABEL_14;
  }
#undef v9
#undef v10
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B0: using guessed type int16_t word_1831B0;
// 1831C5: using guessed type char byte_1831C5;
// 1831C6: using guessed type int16_t word_1831C6;
// 19994C: using guessed type int16_t word_19994C;
// 199F28: using guessed type char byte_199F28;
// 1A113C: using guessed type int dword_1A113C;
// 1A1140: using guessed type int dword_1A1140;
// 1A11B8: using guessed type int dword_1A11B8;
// 1A1238: using guessed type int16_t word_1A1238;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C7965) --------------------------------------------------------
void sub_C7965()
{
  MarkBlock_1112EC(mainPool_192ED4, 48);
  dword_1A113C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 48, mainPool_192ED4);
  dword_1A1144 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 49, mainPool_192ED4);
  dword_1A1148 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 50, mainPool_192ED4);
  dword_1A1140 = (int)LoadLeaderPicture_925AE(word_1831B0, word_1831C6, mainPool_192ED4, 0, 0);
  sub_96CE5(mainPool_192ED4);
}
// 1831B0: using guessed type int16_t word_1831B0;
// 1831C6: using guessed type int16_t word_1831C6;
// 192ED4: using guessed type int mainPool_192ED4;
// 1A113C: using guessed type int dword_1A113C;
// 1A1140: using guessed type int dword_1A1140;
// 1A1144: using guessed type int dword_1A1144;
// 1A1148: using guessed type int dword_1A1148;


//----- (000C79F0) --------------------------------------------------------
void sub_C79F0()
{
  MarkBlock_1112EC(mainPool_192ED4, 57);
  dword_1A113C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 57, mainPool_192ED4);
  dword_1A1144 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 58, mainPool_192ED4);
  dword_1A1148 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 59, mainPool_192ED4);
  dword_1A1140 = (int)LoadLeaderPicture_925AE(word_1831B0, word_1831C6, mainPool_192ED4, 0, 0);
  if ( !byte_1831C5 )
    sub_96CE5(mainPool_192ED4);
}
// 1831B0: using guessed type int16_t word_1831B0;
// 1831C5: using guessed type char byte_1831C5;
// 1831C6: using guessed type int16_t word_1831C6;
// 192ED4: using guessed type int mainPool_192ED4;
// 1A113C: using guessed type int dword_1A113C;
// 1A1140: using guessed type int dword_1A1140;
// 1A1144: using guessed type int dword_1A1144;
// 1A1148: using guessed type int dword_1A1148;


//----- (000C7A84) --------------------------------------------------------
int sub_C7A84(int16_t *a1)
{
  int16_t v1; // dx
  int v2; // eax
  int result; // eax

  v1 = 320 - *a1 / 2;
  v2 = a1[1];
  popupX_1A123A = v1;
  result = v2 / 2;
  popupY_1A123C = 240 - result;
  return result;
}
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C7AB8) --------------------------------------------------------
char sub_C7AB8( int a1, int a2, int a3)
{
  char result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  byte_1831C5 = 1;
  dword_1A11B8 = a3;
  word_1831C6 = a2;
  result = HireLeaderDialog_C7ADA(a1);
  byte_1831C5 = 0;
  return result;
}
// 1831C5: using guessed type char byte_1831C5;
// 1831C6: using guessed type int16_t word_1831C6;
// 1A11B8: using guessed type int dword_1A11B8;


//----- (000C7ADA) --------------------------------------------------------
char HireLeaderDialog_C7ADA(int a1)
{
  int v1; // ebx
  int v2; // edx
  int v3; // eax
  int v4; // ecx
  int16_t *v5; // edi
  int v6; // esi
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int v10; // eax
  int v11; // esi
  char *v12; // eax
  int16_t v13; // ax
  int v14; // eax
  char *v15; // eax
  int v16; // eax
  int v18; // [esp-Ch] [ebp-210h]
  int v19; // [esp-Ch] [ebp-210h]
  int v20; // [esp-8h] [ebp-20Ch]
  int v21; // [esp-8h] [ebp-20Ch]
  int v22; // [esp-4h] [ebp-208h]
  int v23; // [esp-4h] [ebp-208h]
  _BYTE v24[500]; // [esp+0h] [ebp-204h] BYREF
  _DWORD v25[2]; // [esp+1F4h] [ebp-10h] BYREF
  int v26; // [esp+1FCh] [ebp-8h] BYREF
  int v27; // [esp+200h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v1 = a1;
  v2 = (int16_t)a1;
  v3 = 17 * (int16_t)sub_C5FB0(a1);
  v27 = 0;
  v4 = 0;
  LOWORD(v3) = *(uint8_t *)((uint8_t*)planets_1930D4 + v3 + 2);
  word_1831B0 = v1;
  v26 = v3;
  v25[0] = -1566465889;
  v25[1] = 0;
  v5 = (int16_t *)&v26;
  if ( byte_1831C5 )
  {
    LOWORD(v5) = word_1831C6;
  }
  else
  {
    LOWORD(v5) = (int8_t)players_197F98[v2].unknown1420[21];
    word_1831C6 = (int16_t)v5;
  }
  v6 = 3753 * (int16_t)v1 + (uint8_t*)players_197F98;
  if ( (int16_t)sub_97A29(v1, word_1831C6) <= *(_DWORD *)(v6 + 50) )
    word_1A1238 = 0;
  else
    word_1A1238 = 2;
  if ( (int16_t)v26 == -1 )
  {
    v7 = 17 * colonies_192B18[(int16_t)PickRandomPlayerColony_C5F5C(v1)].planet;
    LOWORD(v7) = *(uint8_t *)((uint8_t*)planets_1930D4 + v7 + 2);
    v26 = v7;
  }
  dword_19F82C = (int16_t)v26;
  SetFontStyleShadow_120CCB(1, (int)v25);
  dword_1A113C = 0;
  dword_1831B2 = 0;
  if ( byte_1831C5 )
    sub_C79F0();
  else
    sub_C7965();
  OpenStarPopup_C702E(v26, (int16_t *)dword_1A113C);
  DeactivateAutoFunction_119281();
  v8 = 1;
  AssignAutoFunction_1191CA((int)DrawHireLeaderDialog_C76FA, 1);
  PushInputContext_C6E7E();
  sub_C754A();
  word_1A1240 = word_1A11C6;
  sub_124C08();
  SetPageOff_124D41();
  DrawHireLeaderDialog_C76FA();
  v10 = TogglePagesWithAudio_1077D(0, 1, v1, v5);
  do
  {
    v1 = GetInput_1171AB(v10, v8, v1, v4);
    GetHoverField_114177();
    v8 = (int16_t)v5;
    sub_9733E(v1, (int16_t)v5);
    if ( word_1A1238 )
    {
      if ( (int16_t)v1 > 0 )
        v27 = 1;
    }
    else
    {
      if ( (_WORD)v1 == word_1A11D2 )
      {
        v8 = word_1831C6;
        v11 = (uint8_t*)players_197F98 + 3753 * word_1831B0;
        if ( (int16_t)sub_97A29(currentPlayer_19999C, word_1831C6) <= *(_DWORD *)(v11 + 50) )
        {
          word_1A1238 = 3;
          v4 = 1;
          if ( inputContextDepth_1831C2 > 0 )
LABEL_19:
            RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
        }
        else
        {
          word_1A1238 = 2;
          v4 = 0;
          if ( inputContextDepth_1831C2 > 0 )
            goto LABEL_19;
        }
        PushInputContext_C6E7E();
        sub_C754A();
        if ( (uint8_t)difficulty_199CB0 > (g_orion150 ? 0u : 1u) || byte_1831C5 == 1 )   /* 1.50 C7D18: > 0 */
          goto LABEL_22;
        goto LABEL_24;
      }
      if ( (_WORD)v1 == word_1A11D4 )
      {
        word_1A1238 = 1;
        v4 = 0;
        if ( inputContextDepth_1831C2 > 0 )
          RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
        PushInputContext_C6E7E();
        sub_C754A();
        if ( (uint8_t)difficulty_199CB0 > (g_orion150 ? 0u : 1u) || byte_1831C5 == 1 )   /* 1.50 C7D91: > 0 */
        {
          word_1A1238 = 0;
LABEL_22:
          v27 = 1;
LABEL_23:
          sub_119441();
          sub_117174(3);
          goto LABEL_40;
        }
LABEL_24:
        redrawBackground_182ACA = 1;
        goto LABEL_23;
      }
      if ( (int16_t)v1 == -word_1A11D4 )
      {
        v22 = (int16_t)sub_97A29(word_1831B0, word_1831C6);
        v20 = 59 * word_1831C6 + leaders_1930DC;
        v18 = dword_190430[*(uint8_t *)(v20 + 52)];
        v12 = (char *)GetEString_CDF5C(507);
        sprintf(v24, v12, (char *)(intptr_t)v18, (char *)(intptr_t)v20, v22);
        v13 = 447;
      }
      else
      {
        if ( (int16_t)v1 != -word_1A11D2 )
          goto LABEL_40;
        v23 = (int16_t)sub_97A29(word_1831B0, word_1831C6);
        v21 = 59 * word_1831C6 + leaders_1930DC;
        v19 = dword_190430[*(uint8_t *)(v21 + 52)];
        v15 = (char *)GetEString_CDF5C(506);
        sprintf(v24, v15, (char *)(intptr_t)v19, (char *)(intptr_t)v21, v23);
        v13 = 321;
      }
      v14 = GetEString_CDF5C(v13);
      ShowTitledMessage_A5EB2(v14, (int)v24);
      DeactivateAutoFunction_119281();
      v8 = 1;
      AssignAutoFunction_1191CA((int)DrawHireLeaderDialog_C76FA, 1);
      if ( inputContextDepth_1831C2 > 0 )
        RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
      PushInputContext_C6E7E();
      sub_C754A();
      redrawBackground_182ACA = 1;
    }
LABEL_40:
    DrawHireLeaderDialog_C76FA();
    v10 = TogglePagesWithAudio_1077D(0, v8, v1, v5);
    /* PORT (wave 182): the loop has no timing - every pass redraws the galaxy
       behind the dialog (RedrawStoredScreen_C7F84) and steps its animation. In DOSBox a pass
       costs ~6 Mcycles (galaxy loop ~1.7 = 1 tick); natively the black holes
       spun wildly. Cap it at one BIOS tick like the galaxy loop. */
    {
      static unsigned int s_tick;
      unsigned int now;
      while ( !PortGr_Active() && (now = PortDos_BiosTick()) == s_tick )   /* wave 185: not in a replay */
        PortVga_WaitVsyncSlow();
      now = PortDos_BiosTick();
      s_tick = now;
    }
  }
  while ( !(_WORD)v27 );
  word_1831B0 = -1;
  PopInputContext_C7283(v10, v8);
  return v4;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B0: using guessed type int16_t word_1831B0;
// 1831B2: using guessed type int dword_1831B2;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 1831C5: using guessed type char byte_1831C5;
// 1831C6: using guessed type int16_t word_1831C6;
// 190430: using guessed type int dword_190430[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CB0: using guessed type char difficulty_199CB0;
// 19F82C: using guessed type int dword_19F82C;
// 1A113C: using guessed type int dword_1A113C;
// 1A11C6: using guessed type int16_t word_1A11C6;
// 1A11D2: using guessed type int16_t word_1A11D2;
// 1A11D4: using guessed type int16_t word_1A11D4;
// 1A1238: using guessed type int16_t word_1A1238;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000C7F2F) --------------------------------------------------------
/* wave 171: `jmp loc_C839B` - the tail of sub_C836E. */
unsigned int sub_C7F2F()
{
  _BYTE *v0; // eax
  unsigned int result; // eax

  v0 = (_BYTE *)GetEString_CDF5C(12);
  result = AddHiddenField_11438B(0, 0, 639, 479, v0, 0);
  word_1A11C4 = result;
  return result;
}
// C7F32: PORT (wave 171): the JUMPOUT to C839B is the tail of sub_C836E.


//----- (000C7F37) --------------------------------------------------------
void sub_C7F37()
{
  _BYTE *v0; // eax

  SaveInputContext_10FE41((int)&unk_1A11F8 + 18 * inputContextDepth_1831C2);
  ++inputContextDepth_1831C2;
  v0 = (_BYTE *)GetEString_CDF5C(12);
  word_1A11C4 = AddHiddenField_11438B(0, 0, 639, 479, v0, 0);
  sub_CDC2D();
}
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 1A11C4: using guessed type int16_t word_1A11C4;


//----- (000C7F84) --------------------------------------------------------
int (**RedrawStoredScreen_C7F84())(void)
{
  int (**result)(void); // eax

  if ( word_1831C0 == 1 )
  {
    word_19994C = 1;
    redrawBackground_182ACA = 1;
    byte_199F37 = 1;
    result = CallStoredFunction_107C2((int (**)(void))&dword_1A11C0);
  }
  else if ( word_1831C0 == 2 )
  {
    word_1831C0 = 0;
    word_19994C = 1;
    redrawBackground_182ACA = 1;
    byte_199F37 = 1;
    CallStoredFunction_107C2((int (**)(void))&dword_1A11C0);
    word_19994C = 1;
    redrawBackground_182ACA = 1;
    byte_199F37 = 1;
    result = CallStoredFunction_107C2(&dword_1A11BC);
    word_1831C0 = 2;
  }
  word_19994C = 0;
  byte_199F37 = 0;
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831C0: using guessed type int16_t word_1831C0;
// 19994C: using guessed type int16_t word_19994C;
// 199F37: using guessed type char byte_199F37;
// 1A11BC: using guessed type int (*dword_1A11BC)(void);
// 1A11C0: using guessed type int dword_1A11C0;


//----- (000C8020) --------------------------------------------------------
void sub_C8020()
{
  int v0; // eax
  int16_t v1; // ax
  char *v2; // eax
  int16_t *v3; // eax
  int16_t *v4; // [esp-4h] [ebp-1F8h]
  _BYTE v5[500]; // [esp+0h] [ebp-1F4h] BYREF

  if ( redrawBackground_182ACA || word_19994C )
  {
    word_19994C = 1;
    redrawBackground_182ACA = 1;
    byte_199F37 = 1;
    RedrawStoredScreen_C7F84();
    v0 = *(int16_t *)(dword_1A113C + 2);
    popupX_1A123A = 320 - *(int16_t *)dword_1A113C / 2;
    popupY_1A123C = 240 - v0 / 2;
    FlicDraw_12A478(popupX_1A123A, popupY_1A123C, dword_1A113C);
    sub_972EE(popupX_1A123A, popupY_1A123C + 53, word_1831C6);
    FlicDraw_12A478(popupX_1A123A + 13, popupY_1A123C + 55, dword_1A1140);
    if ( word_1831C8 )
    {
      if ( (uint16_t)word_1831C8 <= 1u )
      {
        v4 = FormatLeaderTitle_97588(word_1831C6, 0);
        v1 = 584;
      }
      else
      {
        if ( word_1831C8 != 2 )
          goto LABEL_11;
        v4 = FormatLeaderTitle_97588(word_1831C6, 0);
        v1 = 585;
      }
    }
    else
    {
      v4 = FormatLeaderTitle_97588(word_1831C6, 0);
      v1 = 1;
    }
    v2 = (char *)GetEString_CDF5C(v1);
    sprintf(v5, v2, v4);
LABEL_11:
    PrintWrappedCenteredV_C5F14(popupX_1A123A + 14, popupY_1A123C + 149, 281, 62, (int)v5);
    v3 = FormatLeaderTitle_97588(word_1831C6, 1);
    PrintWrappedCenteredV_C5F14(popupX_1A123A + 11, popupY_1A123C + 12, 285, 33, (int)v3);
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831C6: using guessed type int16_t word_1831C6;
// 1831C8: using guessed type int16_t word_1831C8;
// 19994C: using guessed type int16_t word_19994C;
// 199F37: using guessed type char byte_199F37;
// 1A113C: using guessed type int dword_1A113C;
// 1A1140: using guessed type int dword_1A1140;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C81C5) --------------------------------------------------------
void sub_C81C5()
{
  MarkBlock_1112EC(mainPool_192ED4, 51);
  dword_1A113C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 51, mainPool_192ED4);
  dword_1A1140 = (int)(intptr_t)LoadLeaderPicture_925AE(currentPlayer_19999C, word_1831C6, mainPool_192ED4, 0, 0);   /* wave 184: C8204 jmp C79D8 */
  sub_96CE5(mainPool_192ED4);
}
// 1831C6: using guessed type int16_t word_1831C6;
// 192ED4: using guessed type int mainPool_192ED4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A113C: using guessed type int dword_1A113C;


//----- (000C8209) --------------------------------------------------------
void sub_C8209( int a1, int a2)
{
  _DWORD *v3; // eax
  int v4; // ebx
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  _DWORD v9[2]; // [esp+0h] [ebp-8h] BYREF
  _DWORD savedregs[5]; // [esp+8h] [ebp+0h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v9[0] = -1566465889;
  v9[1] = 0;
  dword_19F82C = a1;
  SetFontStyleShadow_120CCB(1, (int)v9);
  dword_1A113C = 0;
  dword_1831B2 = 0;
  word_1831C6 = a2;
  MarkBlock_1112EC(mainPool_192ED4, 51);
  v3 = LbxReloadNext_126B42((int)aMainpupsLbx, 51, mainPool_192ED4);
  v4 = mainPool_192ED4;
  dword_1A113C = (int)v3;
  dword_1A1140 = (int)LoadLeaderPicture_925AE(currentPlayer_19999C, word_1831C6, mainPool_192ED4, 0, 0);
  sub_96CE5(mainPool_192ED4);
  OpenStarPopup_C702E(a1, (int16_t *)dword_1A113C);
  DeactivateAutoFunction_119281();
  v5 = 1;
  AssignAutoFunction_1191CA((int)sub_C8020, 1);
  PushInputContext_C6E7E();
  sub_C7F2F();
  sub_CDC2D();
  word_1A1240 = word_1A11C6;
  SetPageOff_124D41();
  sub_C8020();
  v7 = TogglePagesWithAudio_1077D(0, 1, v4, (int16_t *)savedregs);
  do
  {
    v5 = GetInput_1171AB(v7, v5, v4, 0);
    GetHoverField_114177();
    sub_C8020();
    v7 = TogglePagesWithAudio_1077D(0, v5, v4, (int16_t *)savedregs);
  }
  while ( !(_WORD)v5 );
  PopInputContext_C7283(v7, v5);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC97B9 je epilog funkce */
}
// 1831B2: using guessed type int dword_1831B2;
// 1831C6: using guessed type int16_t word_1831C6;
// 192ED4: using guessed type int mainPool_192ED4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F82C: using guessed type int dword_19F82C;
// 1A113C: using guessed type int dword_1A113C;
// 1A1140: using guessed type int dword_1A1140;
// 1A11C6: using guessed type int16_t word_1A11C6;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000C830E) --------------------------------------------------------
_DWORD *sub_C830E(int a1, int a2)
{
  _DWORD *result; // eax

  MarkBlock_1112EC(mainPool_192ED4, a2);
  dword_1A1114 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 0, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aMainpupsLbx, 1, mainPool_192ED4);
  dword_1A1118 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1114: using guessed type int dword_1A1114;
// 1A1118: using guessed type int dword_1A1118;


//----- (000C836E) --------------------------------------------------------
unsigned int sub_C836E()
{
  _BYTE *v0; // eax
  unsigned int result; // eax

  byte_199F21 = 1;
  sub_A4F1F(dword_19F82C, popupX_1A123A, popupY_1A123C, 13, 47, 0);
  v0 = (_BYTE *)GetEString_CDF5C(12);
  result = AddHiddenField_11438B(0, 0, 639, 479, v0, 0);
  word_1A11C4 = result;
  return result;
}
// 199F21: using guessed type char byte_199F21;
// 19F82C: using guessed type int dword_19F82C;
// 1A11C4: using guessed type int16_t word_1A11C4;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C83C5) --------------------------------------------------------
void DrawScoutsArrive_C83C5()
{
  char *v0; // eax
  int64_t v1; // rax
  int16_t v2; // si
  int16_t v3; // bx
  int16_t v4; // dx
  int16_t v5; // di
  int v6; // ecx
  int v7; // eax
  int v8; // [esp-4h] [ebp-1F8h]
  int v9; // [esp-4h] [ebp-1F8h]
  _BYTE v10[500]; // [esp+0h] [ebp-1F4h] BYREF

  SetPageOff_124D41();
  if ( redrawBackground_182ACA || word_19994C )
  {
    RedrawStoredScreen_C7F84();
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
    word_19994C = 0;
  }
  v8 = ((uint8_t*)stars_19306C) + 113 * dword_19F82C;
  v0 = (char *)GetEString_CDF5C(456);
  v1 = sprintf(v10, v0, (char *)(intptr_t)v8);
  LODWORD(v1) = LbxCacheLoad_127C27((int)aBuffer0Lbx_6, 73, lbxCachePool_193174);
  WORD2(v1) = 320 - *(int16_t *)v1 / 2;
  LODWORD(v1) = *(int16_t *)((uint32_t)v1 + 2);
  popupX_1A123A = WORD2(v1);
  popupY_1A123C = 240 - (int)v1 / 2;
  DrawStarSystemInfo_A31DA((int16_t)dword_19F82C, 1, (int)v10, SWORD2(v1), popupY_1A123C, 0, 0, 13, 47);
  if ( byte_1831AE )
  {
    if ( byte_1831AE != 8 )
    {
      v2 = popupX_1A123A;
      v3 = popupY_1A123C;
      v4 = byte_1831AE;
      v5 = word_1831AC;
      v9 = sub_C6FB8(byte_1831AE);
      v6 = dword_18F9B8[v4];
      v7 = sub_C6F51(v5, v4);
      sub_C7318(v2 + 6, v3 + 76, v7, v6, v9);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC7EFD je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831AC: using guessed type int16_t word_1831AC;
// 1831AE: using guessed type char byte_1831AE;
// 18F9B8: using guessed type int dword_18F9B8[];
// 19306C: using guessed type int stars_19306C;
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 19F82C: using guessed type int dword_19F82C;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C8508) --------------------------------------------------------
int sub_C8508(int16_t *a1, int16_t *a2)
{
  int result; // eax
  int16_t v3; // [esp+0h] [ebp-14h] BYREF
  int v4; // [esp+4h] [ebp-10h] BYREF
  int16_t v5; // [esp+8h] [ebp-Ch] BYREF
  int v6; // [esp+Ch] [ebp-8h] BYREF
  int16_t v7; // [esp+10h] [ebp-4h] BYREF

  sub_899AB(*a2, *a1, (int)word_1992D4, &v5, &v3, (int16_t *)&v4, &v7, (int16_t *)&v6);
  word_1999DC = v4;
  result = (int16_t)v6;
  if ( (int16_t)v6 > -1 )
  {
    result = v6;
    word_1999C0 = v6;
  }
  return result;
}
// 1992D4: using guessed type int16_t word_1992D4[10];
// 1999C0: using guessed type int16_t word_1999C0;
// 1999DC: using guessed type int16_t word_1999DC;


//----- (000C8556) --------------------------------------------------------
void ShowScoutsArrive_C8556( int a1, int a2)
{
  int16_t *v3; // edi
  _DWORD *v4; // eax
  int v5; // ebx
  int16_t *v6; // eax
  int v7; // edx
  int v8; // eax
  int v9; // eax
  int16_t v10; // si
  int16_t v11; // dx
  int16_t v12; // ax
  int v13; // eax
  _DWORD v15[2]; // [esp+8h] [ebp-14h] BYREF
  int v16; // [esp+10h] [ebp-Ch] BYREF
  int16_t v17; // [esp+14h] [ebp-8h] BYREF
  char *v18; // [esp+18h] [ebp-4h] BYREF

  a2 = (int8_t)a2;   /* edx spilled to var_1C (byte ptr): read as a byte */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v16 = 0;
  dword_19F82C = a1;
  v15[0] = -1566465889;
  v15[1] = 0;
  v3 = (int16_t *)&v16;
  SetFontStyleShadow_120CCB(1, (int)v15);
  MarkBlock_1112EC(mainPool_192ED4, (int)v15);
  dword_1A1114 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 0, mainPool_192ED4);
  v4 = LbxReloadNext_126B42((int)aMainpupsLbx, 1, mainPool_192ED4);
  dword_1A1130 = 0;
  dword_1A1114 = 0;
  dword_1A1118 = (int)v4;
  v5 = lbxCachePool_193174;
  byte_1831AE = a2;
  dword_1831B2 = 0;
  v6 = (int16_t *)LbxCacheLoad_127C27((int)aBuffer0Lbx_6, 73, lbxCachePool_193174);
  OpenStarPopup_C702E(a1, v6);
  CopyOffToBack_124DEC();
  DeactivateAutoFunction_119281();
  v7 = 1;
  AssignAutoFunction_1191CA((int)DrawScoutsArrive_C83C5, 1);
  DeactivateHelpList_1196F7();
  PushInputContext_C6E7E();
  ResetStarPopupFields_BF500();
  sub_C836E();
  word_1A1240 = word_1A11C6;
  DrawScoutsArrive_C83C5();
  TogglePagesWithAudio_1077D(0, 1, v5, (int16_t *)&v16);
  while ( 1 )
  {
    ReleaseTime_12C2C6(2);
    MarkTime_12C2A0();
    v16 = GetInput_1171AB(0, v7, v5, a1);
    v18 = GetHoverField_114177();
    if ( byte_1831AE )
    {
      if ( byte_1831AE == 8 )
      {
        byte_1831AE = 0;
        LOWORD(v3) = popupX_1A123A;
        v5 = currentPlayer_19999C;
        v10 = popupY_1A123C;
        if ( sub_97F8D(&v17, currentPlayer_19999C, (int)v3, (int16_t)dword_19F82C) )   /* wave 175: asm 0xC869E `mov eax, ecx` */
        {
          v11 = v17;
          v12 = a1;
          word_1831C8 = 1;
        }
        else
        {
          v11 = v17;
          v12 = a1;
          word_1831C8 = 2;
        }
        sub_C8209(v12, v11);
        word_1831C8 = 0;
        v16 = 0;
        redrawBackground_182ACA = 1;
        v7 = 1;
        popupX_1A123A = (int16_t)v3;
        popupY_1A123C = v10;
        DeactivateAutoFunction_119281();
        AssignAutoFunction_1191CA((int)DrawScoutsArrive_C83C5, 1);
      }
      else if ( (_WORD)v16 )
      {
        byte_1831AE = 0;
        v16 = 0;
        redrawBackground_182ACA = 1;
      }
      if ( word_19994C )
        redrawBackground_182ACA = 1;
    }
    else
    {
      v7 = (int)&v18;
      sub_C8508((int16_t *)&v16, (int16_t *)&v18);
    }
    DrawScoutsArrive_C83C5();
    TogglePagesWithAudio_1077D(0, v7, v5, v3);
    if ( (int16_t)v16 >= 1 && !byte_1831AE )
    {
      /* wave 183: C876C jmp loc_C8304 = call PopInputContext_C7283 + epilog; as a no-op
         CLOSE never left the "Scouts arrive" window */
      PopInputContext_C7283(0, 0);   /* register args unused (ReleaseBlock_1113CC takes only the pool) */
      return;
    }
  }
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831AE: using guessed type char byte_1831AE;
// 1831B2: using guessed type int dword_1831B2;
// 1831C8: using guessed type int16_t word_1831C8;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F82C: using guessed type int dword_19F82C;
// 1A1114: using guessed type int dword_1A1114;
// 1A1118: using guessed type int dword_1A1118;
// 1A1130: using guessed type int dword_1A1130;
// 1A11C6: using guessed type int16_t word_1A11C6;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000C8771) --------------------------------------------------------
_DWORD *sub_C8771(int a1, int a2)
{
  _DWORD *result; // eax

  MarkBlock_1112EC(mainPool_192ED4, a2);
  result = LbxReloadNext_126B42((int)aMainpupsLbx, 0, mainPool_192ED4);
  dword_1A1114 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1114: using guessed type int dword_1A1114;


//----- (000C87C1) --------------------------------------------------------
/* wave 171: `push offset word_1991C8 / jmp loc_C8373` - the body of
   sub_C836E with &word_1A11C8 instead of 0 as the last argument of
   sub_A4F1F. This is the call that loads the system view and allocates
   dword_193184 for the COLONIZE screen. */
unsigned int sub_C87C1()
{
  _BYTE *v0; // eax
  unsigned int result; // eax

  byte_199F21 = 1;
  sub_A4F1F(dword_19F82C, popupX_1A123A, popupY_1A123C, 13, 47, (_WORD *)&word_1A11C8);
  v0 = (_BYTE *)GetEString_CDF5C(12);                          /* loc_C839B */
  result = AddHiddenField_11438B(0, 0, 639, 479, v0, 0);
  word_1A11C4 = result;
  return result;
}
// C87C9: PORT (wave 171): the JUMPOUT to C8373 is the body of sub_C836E.


//----- (000C87DE) --------------------------------------------------------
void DrawStarSystemPopup_C87DE()
{
  int16_t v0; // ax
  char *v1; // eax
  int16_t v2; // si
  int16_t v3; // bx
  int16_t v4; // dx
  int16_t v5; // di
  int v6; // ecx
  int v7; // eax
  int v8; // [esp-4h] [ebp+7Ah]
  int v9; // [esp-4h] [ebp+7Ah]
  _BYTE v10[500]; // [esp+0h] [ebp+7Eh] BYREF

  SetFontStyle_120BB5(4, (int)&unk_1831B7);
  if ( redrawBackground_182ACA || word_19994C )
  {
    RedrawStoredScreen_C7F84();
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  switch ( byte_1831CA )
  {
    case 0:
      v8 = ((uint8_t*)stars_19306C) + 113 * word_1831AC;
      if ( byte_1831CB )
        v0 = 462;
      else
        v0 = 461;
      goto LABEL_7;
    case 1:
      v8 = ((uint8_t*)stars_19306C) + 113 * word_1831AC;
      v0 = 459;
      goto LABEL_7;
    case 2:
      v8 = ((uint8_t*)stars_19306C) + 113 * word_1831AC;
      v0 = 463;
      goto LABEL_7;
    case 3:
      v8 = ((uint8_t*)stars_19306C) + 113 * word_1831AC;
      v0 = 460;
LABEL_7:
      v1 = (char *)GetEString_CDF5C(v0);
      sprintf(v10, v1, v8);
      DrawStarSystemInfo_A31DA((int16_t)dword_19F82C, 1, (int)v10, popupX_1A123A, popupY_1A123C, 0, 0, 13, 47);
      break;
    default:
      break;
  }
  SetFontStyle_120BB5(1, (int)&unk_1831B7);
  if ( byte_1831AE )
  {
    if ( byte_1831AE != 8 )
    {
      v2 = popupX_1A123A;
      v3 = popupY_1A123C;
      v4 = byte_1831AE;
      v5 = word_1831AC;
      v9 = sub_C6FB8(byte_1831AE);
      v6 = dword_18F9B8[v4];
      v7 = sub_C6F51(v5, v4);
      sub_C7318(v2, v3 + 50, v7, v6, v9);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC7EFE je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831AC: using guessed type int16_t word_1831AC;
// 1831AE: using guessed type char byte_1831AE;
// 1831CA: using guessed type char byte_1831CA;
// 1831CB: using guessed type char byte_1831CB;
// 18F9B8: using guessed type int dword_18F9B8[];
// 19306C: using guessed type int stars_19306C;
// 19994C: using guessed type int16_t word_19994C;
// 19F82C: using guessed type int dword_19F82C;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C8981) --------------------------------------------------------
int TryBuildArtificialPlanet_C8981(int16_t *a1, int16_t *a2, _WORD *a3)
{
  int16_t v3; // dx
  int v4 = 0; // eax
  int v5; // edx
  int v6; // ecx
  int v7; // eax
  int v8; // eax
  int16_t v9; // ax
  int v10; // eax
  int v11; // eax
  char *v12; // eax
  int result; // eax
  int v14; // eax
  char v15; // al
  int v16; // [esp+0h] [ebp-14h] BYREF
  int16_t v17; // [esp+4h] [ebp-10h] BYREF
  int16_t v18; // [esp+8h] [ebp-Ch] BYREF
  int16_t v19; // [esp+Ch] [ebp-8h] BYREF
  int v20; // [esp+10h] [ebp-4h] BYREF

  v3 = sub_899AB(*a2, *a1, (int)word_1992D4, &v17, &v19, (int16_t *)&v20, &v18, (int16_t *)&v16);
  word_1999DC = v20;
  if ( (int16_t)v16 > -1 )
    word_1999C0 = v16;
  if ( v3 || v19 <= -1 )
    return -1;
  LOWORD(v4) = sub_78CDB(dword_19F82C, v19);
  v5 = v4;
  if ( !byte_1831CA
    && ((v6 = 17 * (int16_t)v4, *(_BYTE *)(v6 + (uint8_t*)planets_1930D4 + 4) != 3)
     || (v7 = *(int16_t *)(v6 + (uint8_t*)planets_1930D4), v7 != -1) && !colonies_192B18[v7].isOutpost)
    || byte_1831CA == 1 && planets_1930D4[(int16_t)v5].colony != -1
    || byte_1831CA == 1
    && (v8 = planets_1930D4[(int16_t)v5].colony, v8 != -1)
    && !colonies_192B18[v8].isOutpost )
  {
    v9 = 566;
LABEL_15:
    v10 = GetEString_CDF5C(v9);
    sub_C5B5F(v10);
    redrawBackground_182ACA = 1;
    if ( inputContextDepth_1831C2 > 0 )
      RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
    PushInputContext_C6E7E();
    ResetStarPopupFields_BF500();
    sub_C87C1();
    sub_CDC18();
    CopyBackToOff_124E36();
    DrawStarSystemPopup_C87DE();
    AssignAutoFunction_1191CA((int)DrawStarSystemPopup_C87DE, 1);
    goto LABEL_29;
  }
  if ( byte_1831CA == 2 )
  {
    v11 = planets_1930D4[(int16_t)v5].colony;
    if ( v11 == -1 || (v12 = (char *)((uint8_t*)colonies_192B18 + 361 * v11), v12[6]) || *v12 != currentPlayer_19999C )
    {
      v9 = 571;
      goto LABEL_15;
    }
  }
  if ( byte_1831CA == 3 )
  {
    if ( planets_1930D4[(int16_t)v5].type != 3 )
    {
LABEL_25:
      result = v5;
      *a3 = 1;
      return result;
    }
    v14 = GetEString_CDF5C(565);
    sub_C5B5F(v14);
  }
  else
  {
    if ( byte_1831CA )
      goto LABEL_25;
    v15 = FormatColonyBonuses_C9FC4(v5);   /* C8B80 test al, al */
    if ( v15 )
      goto LABEL_25;
  }
LABEL_29:
  if ( inputContextDepth_1831C2 > 0 )
    RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
  PushInputContext_C6E7E();
  ResetStarPopupFields_BF500();
  sub_C87C1();
  sub_CDC18();
  CopyBackToOff_124E36();
  DrawStarSystemPopup_C87DE();
  AssignAutoFunction_1191CA((int)DrawStarSystemPopup_C87DE, 1);
  return -1;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 1831CA: using guessed type char byte_1831CA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1992D4: using guessed type int16_t word_1992D4[10];
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999DC: using guessed type int16_t word_1999DC;
// 19F82C: using guessed type int dword_19F82C;


//----- (000C8BE0) --------------------------------------------------------
int HandleStarSystemPopupClick_C8BE0(int16_t *a1, int16_t *a2, _WORD *a3)
{
  int v3; // ecx
  int16_t v4; // si
  int16_t v5; // di
  int16_t v6; // dx
  int16_t v7; // ax
  int v8; // eax
  int16_t v10; // [esp+0h] [ebp-4h] BYREF

  v3 = 0;
  if ( byte_1831AE )
  {
    if ( byte_1831AE == 8 )
    {
      byte_1831AE = 0;
      v4 = popupX_1A123A;
      v5 = popupY_1A123C;
      if ( sub_97F8D(&v10, currentPlayer_19999C, popupY_1A123C, word_1831AC) )   /* wave 175: asm 0xC8C1B */
      {
        v6 = v10;
        v7 = word_1831AC;
        word_1831C8 = 1;
      }
      else
      {
        v6 = v10;
        v7 = word_1831AC;
        word_1831C8 = 2;
      }
      sub_C8209(v7, v6);
      word_1831C8 = 0;
      redrawBackground_182ACA = 1;
      popupX_1A123A = v4;
      popupY_1A123C = v5;
      if ( inputContextDepth_1831C2 > 0 )
        RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
      PushInputContext_C6E7E();
      ResetStarPopupFields_BF500();
      sub_C87C1();
      sub_CDC18();
      CopyBackToOff_124E36();
      DrawStarSystemPopup_C87DE();
      v8 = AssignAutoFunction_1191CA((int)DrawStarSystemPopup_C87DE, 1);
      nullsub_11(v8);
    }
    else if ( *a1 )
    {
      byte_1831AE = 0;
      redrawBackground_182ACA = 1;
    }
  }
  else if ( *a1 == word_1A11C8 )
  {
    v3 = -1;
    *a3 = 1;
  }
  else
  {
    v3 = TryBuildArtificialPlanet_C8981(a1, a2, a3);
  }
  if ( word_19994C )
    redrawBackground_182ACA = 1;
  return v3;
}
// CDBC3: using guessed type int nullsub_11(_DWORD);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831AC: using guessed type int16_t word_1831AC;
// 1831AE: using guessed type char byte_1831AE;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 1831C8: using guessed type int16_t word_1831C8;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A11C8: using guessed type int16_t word_1A11C8;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C8D3C) --------------------------------------------------------
/* wave 184: returns eax of StarSystemPopup_C8DB8 (shared tail loc_C8D2E) */
int sub_C8D3C( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  byte_1831CA = 2;
  result = StarSystemPopup_C8DB8(a1, 0);
  byte_1831CA = 0;
  return result;
}
// 1831CA: using guessed type char byte_1831CA;


//----- (000C8D49) --------------------------------------------------------
/* wave 184: C8D4A cwde, C8D4B xor edx, edx - StarSystemPopup_C8DB8(ax, 0) */
int sub_C8D49( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  byte_1831CA = 1;
  result = StarSystemPopup_C8DB8((int16_t)a1, 0);
  byte_1831CA = 0;
  return result;
}
// C8DB8: using guessed type int StarSystemPopup_C8DB8(void);
// 1831CA: using guessed type char byte_1831CA;


//----- (000C8D56) --------------------------------------------------------
int sub_C8D56( int a1)
{
  int v1; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 113 * a1;
  result = v1 + ((uint8_t*)stars_19306C);
  if ( (((int)*(uint8_t *)(v1 + ((uint8_t*)stars_19306C) + 52) >> currentPlayer_19999C) & 1) != 0 )
  {
    byte_1831AE = sub_FD875(result, currentPlayer_19999C);
    result = v1 + ((uint8_t*)stars_19306C);
    *(_BYTE *)(result + 52) &= ~(1 << currentPlayer_19999C);
    if ( *(char *)(result + 40) >= 50 )
      *(_BYTE *)(result + 40) = 0;
  }
  else
  {
    byte_1831AE = 0;
  }
  return result;
}
// 1831AE: using guessed type char byte_1831AE;
// 19306C: using guessed type int stars_19306C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C8DB8) --------------------------------------------------------
int StarSystemPopup_C8DB8( int a1, int a2)
{
  int v2; // ecx
  int v3; // ebx
  int16_t *v4; // eax
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // eax
  int v9 = 0; // eax
  int16_t v10; // ax
  int16_t v11; // [esp+0h] [ebp-18h]
  _DWORD v12[2]; // [esp+4h] [ebp-14h] BYREF
  int v13; // [esp+Ch] [ebp-Ch] BYREF
  int v14; // [esp+10h] [ebp-8h] BYREF
  char *v15; // [esp+14h] [ebp-4h] BYREF

  v11 = a1;   /* wave 181: v11 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v14 = 0;
  v13 = 0;
  word_1A1240 = -1;
  v2 = a1;
  byte_1831CB = a2;
  dword_19F82C = a1;
  v12[0] = -1566465889;
  v12[1] = 0;
  SetFontStyleShadow_120CCB(1, (int)v12);
  MarkBlock_1112EC(mainPool_192ED4, (int)v12);
  dword_1A1114 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 0, mainPool_192ED4);
  sub_C8D56(v2);
  dword_1A1130 = 0;
  dword_1A1114 = 0;
  v3 = lbxCachePool_193174;
  dword_1831B2 = 0;
  v4 = (int16_t *)LbxCacheLoad_127C27((int)aBuffer0Lbx_6, 73, lbxCachePool_193174);
  OpenStarPopup_C702E(v2, v4);
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  AssignAutoFunction_1191CA((int)DrawStarSystemPopup_C87DE, 1);
  PushInputContext_C6E7E();
  ResetStarPopupFields_BF500();
  sub_C87C1();
  sub_CDC18();
  DrawStarSystemPopup_C87DE();
  TogglePagesWithAudio_1077D(0, 1, v3, (int16_t *)&v13);
  do
  {
    v6 = (int)&v15;
    ReleaseTime_12C2C6(2);
    MarkTime_12C2A0();
    v14 = GetInput_1171AB(0, (int)&v15, (int)&v13, v2);
    v15 = GetHoverField_114177();
    v2 = HandleStarSystemPopupClick_C8BE0((int16_t *)&v14, (int16_t *)&v15, &v13);
    DrawStarSystemPopup_C87DE();
    TogglePagesWithAudio_1077D(0, (int)&v15, (int)&v13, (int16_t *)&v13);
  }
  while ( !(_WORD)v13 );
  LOBYTE(v9) = StarHasNoPlanets_9222A(v11);
  if ( (_BYTE)v9 )
  {
    if ( !byte_199BE2 )
    {
      v9 = (int16_t)v2;
      if ( (int16_t)v2 != -1 )
      {
        v6 = (int16_t)sub_923C4();
        v10 = sub_923BE();
        LOBYTE(v9) = EnterStarName_92281(v10, v6, v11, 0);
      }
    }
  }
  PopInputContext_C7283(0, v6);
  /* wave 172: asm 0xC8F15 `mov eax, esi` - esi holds the last HandleStarSystemPopupClick_C8BE0
     result (0xC8EC8); locret_C97B9 is only the epilogue. */
  return (int16_t)v2;
}
// C8F17: PORT (wave 172): the JUMPOUT to C97B9 is the epilogue; the
//        function returns esi = HandleStarSystemPopupClick_C8BE0 result.
// C6E40: using guessed type int dword_C6E40[3];
// 1831B2: using guessed type int dword_1831B2;
// 1831CB: using guessed type char byte_1831CB;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 199BE2: using guessed type char byte_199BE2;
// 19F82C: using guessed type int dword_19F82C;
// 1A1114: using guessed type int dword_1A1114;
// 1A1130: using guessed type int dword_1A1130;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000C8F1C) --------------------------------------------------------
void sub_C8F1C()
{
  MarkBlock_1112EC(mainPool_192ED4, 2);
  dword_1A1120 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 2, mainPool_192ED4);
  dword_1A112C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 46, mainPool_192ED4);
  sub_A3FE6(dword_19F82C);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19F82C: using guessed type int dword_19F82C;
// 1A1120: using guessed type int dword_1A1120;
// 1A112C: using guessed type int dword_1A112C;


//----- (000C8F6B) --------------------------------------------------------
void sub_C8F6B()
{
  SaveInputContext_10FE41((int)&unk_1A11F8 + 18 * inputContextDepth_1831C2);
  ++inputContextDepth_1831C2;
  ResetStarPopupFields_BF500();
  /* wave 184: C8F93 push offset word_1991CE, tail loc_C8FA7 (ecx = 0Dh from C8F7D) */
  sub_A4F1F((int16_t)dword_19F82C, popupX_1A123A, popupY_1A123C, 13, 47, (_WORD *)&word_1A11CE);
}
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;


//----- (000C8F9A) --------------------------------------------------------
/* wave 184: push offset word_1991CE, then loc_C8FA2 (Hex-Rays: positive sp value) */
void sub_C8F9A(void)
{
  sub_A4F1F((int16_t)dword_19F82C, popupX_1A123A, popupY_1A123C, 13, 47, (_WORD *)&word_1A11CE);
}


//----- (000C8FC7) --------------------------------------------------------
void DrawSelectPlanetTarget_C8FC7()
{
  char *v0; // eax
  int v1; // [esp-4h] [ebp-1F8h]
  _BYTE v2[500]; // [esp+0h] [ebp-1F4h] BYREF

  if ( redrawBackground_182ACA || word_19994C )
  {
    RedrawStoredScreen_C7F84();
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  v1 = (uint8_t*)players_197F98 + 3753 * word_1831B0 + 21;
  v0 = (char *)GetEString_CDF5C(3);
  sprintf(v2, v0, (char *)(intptr_t)v1);
  DrawStarSystemInfo_A31DA((int16_t)dword_19F82C, 1, (int)(intptr_t)v2, popupX_1A123A, popupY_1A123C, 0, 0, 13, 47);   /* wave 184: C9025 */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B0: using guessed type int16_t word_1831B0;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;


//----- (000C9058) --------------------------------------------------------
int16_t CheckPlanetAttackable_C9058(int16_t *a1, int16_t *a2, _WORD *a3)
{
  int16_t v3; // ax
  _BYTE *v4; // eax
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v9; // eax
  int v10; // [esp+0h] [ebp-14h] BYREF
  int v11; // [esp+4h] [ebp-10h] BYREF
  int16_t v12; // [esp+8h] [ebp-Ch] BYREF
  int16_t v13; // [esp+Ch] [ebp-8h] BYREF
  int16_t v14; // [esp+10h] [ebp-4h] BYREF

  v3 = sub_899AB(*a2, *a1, (int)word_1992D4, &v13, &v14, (int16_t *)&v10, &v12, (int16_t *)&v11);
  word_1999DC = v10;
  if ( (int16_t)v11 > -1 )
    word_1999C0 = v11;
  if ( v3 || v14 <= -1 )
    return -1;
  v4 = (_BYTE *)(17 * sub_78CDB(dword_19F82C, v14) + (uint8_t*)planets_1930D4);
  v5 = *(int16_t *)v4;
  if ( v5 != -1 && v4[4] == 3 )
  {
    if ( (int8_t)colonies_192B18[v5].owner != word_1831B0 )
    {
      *a3 = 1;
      return *(_WORD *)v4;
    }
    v7 = GetEString_CDF5C(593);
    sub_C5B5F(v7);
    redrawBackground_182ACA = 1;
    if ( inputContextDepth_1831C2 <= 0 )
      goto LABEL_13;
    goto LABEL_11;
  }
  v6 = GetEString_CDF5C(510);
  sub_C5B5F(v6);
  redrawBackground_182ACA = 1;
  if ( inputContextDepth_1831C2 > 0 )
LABEL_11:
    RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
LABEL_13:
  PushInputContext_C6E7E();
  v9 = ResetStarPopupFields_BF500();
  sub_C8F9A();
  CopyBackToOff_124E36();
  DrawSelectPlanetTarget_C8FC7();
  AssignAutoFunction_1191CA((int)DrawSelectPlanetTarget_C8FC7, 1);
  return -1;
}
// C8F9A: using guessed type int sub_C8F9A(_DWORD);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B0: using guessed type int16_t word_1831B0;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1992D4: using guessed type int16_t word_1992D4[10];
// 1999C0: using guessed type int16_t word_1999C0;
// 1999DC: using guessed type int16_t word_1999DC;
// 19F82C: using guessed type int dword_19F82C;


//----- (000C91B8) --------------------------------------------------------
void SelectPlanetTarget_C91B8( int a1, int a2)
{
  int v2; // ecx
  int *v3; // ebx
  int16_t *v4; // eax
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9 = 0; // eax
  int v10; // eax
  int v11; // eax
  _DWORD v12[2]; // [esp+0h] [ebp-14h] BYREF
  int v13; // [esp+8h] [ebp-Ch] BYREF
  int v14; // [esp+Ch] [ebp-8h] BYREF
  char *v15; // [esp+10h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v13 = 0;
  v14 = 0;
  word_1A1240 = -1;
  v2 = a1;
  word_1831B0 = a2;
  dword_19F82C = a1;
  v12[0] = -1566465889;
  v12[1] = *(int *)((char *)&dword_C6E40[2] + 2);
  SetFontStyleShadow_120CCB(1, (int)v12);
  sub_C8F1C();
  v3 = (int *)lbxCachePool_193174;
  v4 = (int16_t *)LbxCacheLoad_127C27((int)aBuffer0Lbx_6, 73, lbxCachePool_193174);
  OpenStarPopup_C702E(v2, v4);
  DeactivateAutoFunction_119281();
  v5 = 1;
  AssignAutoFunction_1191CA((int)DrawSelectPlanetTarget_C8FC7, 1);
  PushInputContext_C6E7E();
  v6 = ResetStarPopupFields_BF500();
  sub_C8F9A();
  word_1A1240 = word_1A11C6;
  DrawSelectPlanetTarget_C8FC7();
  TogglePagesWithAudio_1077D(0, 1, (int)v3, (int16_t *)&v13);
  while ( 1 )
  {
    ReleaseTime_12C2C6(2);
    MarkTime_12C2A0();
    v13 = GetInput_1171AB(0, v5, (int)v3, v2);
    v15 = GetHoverField_114177();
    if ( (_WORD)v13 == word_1A11CE )
    {
      v14 = 1;
      v2 = -1;
    }
    else
    {
      v3 = &v14;
      v5 = (int)&v15;
      LOWORD(v9) = CheckPlanetAttackable_C9058((int16_t *)&v13, (int16_t *)&v15, &v14);
      v2 = v9;
    }
    DrawSelectPlanetTarget_C8FC7();
    v11 = TogglePagesWithAudio_1077D(0, v5, (int)v3, (int16_t *)&v13);
    if ( (_WORD)v14 )
    {
      PopInputContext_C7283(v11, v5);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC97B9 je epilog funkce */
    }
  }
}
// C6E40: using guessed type int dword_C6E40[3];
// C8F9A: using guessed type int sub_C8F9A(_DWORD);
// 1831B0: using guessed type int16_t word_1831B0;
// 193174: using guessed type int lbxCachePool_193174;
// 19F82C: using guessed type int dword_19F82C;
// 1A11C6: using guessed type int16_t word_1A11C6;
// 1A11CE: using guessed type int16_t word_1A11CE;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000C92C0) --------------------------------------------------------
_DWORD *sub_C92C0()
{
  _DWORD *result; // eax

  MarkBlock_1112EC(mainPool_192ED4, 2);
  dword_1A1134 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 2, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aMainpupsLbx, 47, mainPool_192ED4);
  dword_1A1138 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1134: using guessed type int dword_1A1134;
// 1A1138: using guessed type int dword_1A1138;


//----- (000C9303) --------------------------------------------------------
void sub_C9303()
{
  SaveInputContext_10FE41((int)&unk_1A11F8 + 18 * inputContextDepth_1831C2);
  ++inputContextDepth_1831C2;
  ResetStarPopupFields_BF500();
  sub_A4F1F(dword_19F82C, popupX_1A123A, popupY_1A123C, 13, 47, (_WORD *)&word_1A11D0);   /* wave 184: C9330 jmp C8FA7 */
}
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;


//----- (000C9335) --------------------------------------------------------
unsigned int sub_C9335()
{
  return sub_A4F1F(dword_19F82C, popupX_1A123A, popupY_1A123C, 13, 47, &word_1A11D0);
}
// 19F82C: using guessed type int dword_19F82C;
// 1A11D0: using guessed type int16_t word_1A11D0;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C9342) --------------------------------------------------------
void DrawSelectFleetTarget_C9342()
{
  char *v0; // eax
  int v1; // [esp-8h] [ebp-1FCh]
  int v2; // [esp-4h] [ebp-1F8h]
  _BYTE v3[500]; // [esp+0h] [ebp-1F4h] BYREF

  if ( redrawBackground_182ACA || word_19994C )
  {
    RedrawStoredScreen_C7F84();
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  v2 = ((uint8_t*)stars_19306C) + 113 * dword_19F82C;
  v1 = (uint8_t*)players_197F98 + 3753 * word_1831B0 + 21;
  v0 = (char *)GetEString_CDF5C(69);
  sprintf(v3, v0, (char *)(intptr_t)v1, (char *)(intptr_t)v2);
  DrawStarSystemInfo_A31DA((int16_t)dword_19F82C, 1, (int)v3, popupX_1A123A, popupY_1A123C, 0, 0, 13, 47);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B0: using guessed type int16_t word_1831B0;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19F82C: using guessed type int dword_19F82C;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C93B5) --------------------------------------------------------
int CheckFleetAttackable_C93B5(int16_t *a1, int16_t *a2, _WORD *a3)
{
  int v4; // ebx
  int16_t *v5; // eax
  int v6; // edx
  int16_t v7; // ax
  int v8; // eax
  int v9; // eax
  int result; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // [esp+0h] [ebp-14h] BYREF
  int16_t v15; // [esp+4h] [ebp-10h] BYREF
  int v16; // [esp+8h] [ebp-Ch] BYREF
  int16_t v17; // [esp+Ch] [ebp-8h] BYREF
  int16_t v18; // [esp+10h] [ebp-4h] BYREF

  v4 = sub_899AB(*a2, *a1, (int)word_1992D4, &v17, &v15, (int16_t *)&v16, &v18, (int16_t *)&v14);
  word_1999DC = v16;
  if ( word_19994C )
  {
    redrawBackground_182ACA = 1;
    if ( inputContextDepth_1831C2 > 0 )
      RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
    PushInputContext_C6E7E();
    ResetStarPopupFields_BF500();
    sub_C9335();
    CopyBackToOff_124E36();
    DrawSelectFleetTarget_C9342();
    AssignAutoFunction_1191CA((int)DrawSelectFleetTarget_C9342, 1);
  }
  if ( (int16_t)v14 > -1 )
    word_1999C0 = v14;
  if ( !(_WORD)v4 && v15 > -1 )
  {
    v5 = (int16_t *)((uint8_t*)planets_1930D4 + 17 * sub_78CDB(dword_19F82C, v15));
    v6 = *v5;
    if ( v6 == -1 )
    {
      if ( *((_BYTE *)v5 + 4) == 3 )
        v7 = 592;
      else
        v7 = 591;
      v8 = GetEString_CDF5C(v7);
      sub_C5B5F(v8);
      redrawBackground_182ACA = 1;
      if ( inputContextDepth_1831C2 <= 0 )
        goto LABEL_19;
    }
    else
    {
      if ( (int8_t)colonies_192B18[v6].owner != word_1831B0 )
      {
        *a3 = 1;
        LOWORD(v5) = *v5;
        return (int)v5 + 15;
      }
      v9 = GetEString_CDF5C(594);
      sub_C5B5F(v9);
      redrawBackground_182ACA = 1;
      if ( inputContextDepth_1831C2 <= 0 )
        goto LABEL_19;
    }
    RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
LABEL_19:
    PushInputContext_C6E7E();
    ResetStarPopupFields_BF500();
    sub_C9335();
    CopyBackToOff_124E36();
    DrawSelectFleetTarget_C9342();
    AssignAutoFunction_1191CA((int)DrawSelectFleetTarget_C9342, 1);
  }
  if ( (_WORD)v4 || v18 <= -1 )
    return -1;
  v11 = 129 * sub_788A2(v18);
  LOWORD(v4) = *(char *)(((uint8_t*)ships_197F9C) + v11 + 99);
  if ( (_WORD)v4 != word_1831B0 )
  {
    if ( !sub_C6EBF(*(char *)(((uint8_t*)ships_197F9C) + v11 + 99), dword_19F82C) )
    {
      result = v4;
      *a3 = 1;
      return result;
    }
    v12 = GetEString_CDF5C(590);
    sub_C5B5F(v12);
    redrawBackground_182ACA = 1;
    if ( inputContextDepth_1831C2 <= 0 )
      goto LABEL_29;
    goto LABEL_28;
  }
  v13 = GetEString_CDF5C(595);
  sub_C5B5F(v13);
  redrawBackground_182ACA = 1;
  if ( inputContextDepth_1831C2 > 0 )
LABEL_28:
    RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
LABEL_29:
  PushInputContext_C6E7E();
  ResetStarPopupFields_BF500();
  sub_C9335();
  CopyBackToOff_124E36();
  DrawSelectFleetTarget_C9342();
  AssignAutoFunction_1191CA((int)DrawSelectFleetTarget_C9342, 1);
  return -1;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B0: using guessed type int16_t word_1831B0;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 1992D4: using guessed type int16_t word_1992D4[10];
// 19994C: using guessed type int16_t word_19994C;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999DC: using guessed type int16_t word_1999DC;
// 19F82C: using guessed type int dword_19F82C;


//----- (000C9676) --------------------------------------------------------
int SelectFleetTarget_C9676( int a1, int a2)
{
  int v2; // ecx
  _DWORD *v3; // eax
  int *v4; // ebx
  int16_t *v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  _DWORD v12[2]; // [esp+0h] [ebp-14h] BYREF
  int v13; // [esp+8h] [ebp-Ch] BYREF
  char *v14; // [esp+Ch] [ebp-8h] BYREF
  int v15; // [esp+10h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v15 = 0;
  v13 = 0;
  word_1A1240 = -1;
  currentPlayer_19999C = a2;
  v2 = a1;
  word_1831B0 = a2;
  dword_19F82C = a1;
  v12[0] = -1566465889;
  v12[1] = 0;
  SetFontStyleShadow_120CCB(1, (int)v12);
  MarkBlock_1112EC(mainPool_192ED4, 2);
  dword_1A1134 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 2, mainPool_192ED4);
  v3 = LbxReloadNext_126B42((int)aMainpupsLbx, 47, mainPool_192ED4);
  v4 = (int *)lbxCachePool_193174;
  dword_1A1138 = (int)v3;
  v5 = (int16_t *)LbxCacheLoad_127C27((int)aBuffer0Lbx_6, 73, lbxCachePool_193174);
  OpenStarPopup_C702E(v2, v5);
  DeactivateAutoFunction_119281();
  v6 = 1;
  AssignAutoFunction_1191CA((int)DrawSelectFleetTarget_C9342, 1);
  PushInputContext_C6E7E();
  ResetStarPopupFields_BF500();
  sub_C9335();
  word_1A1240 = word_1A11C6;
  DrawSelectFleetTarget_C9342();
  TogglePagesWithAudio_1077D(0, 1, (int)v4, (int16_t *)&v13);
  do
  {
    ReleaseTime_12C2C6(2);
    MarkTime_12C2A0();
    v15 = GetInput_1171AB(0, v6, (int)v4, v2);
    v14 = GetHoverField_114177();
    if ( (_WORD)v15 == word_1A11D0 )
    {
      v13 = 1;
      v6 = -1;
    }
    else
    {
      v4 = &v13;
      v6 = CheckFleetAttackable_C93B5((int16_t *)&v15, (int16_t *)&v14, &v13);
    }
    DrawSelectFleetTarget_C9342();
    v10 = TogglePagesWithAudio_1077D(0, v6, (int)v4, (int16_t *)&v13);
  }
  while ( !(_WORD)v13 );
  PopInputContext_C7283(v10, v6);
  return v6;
}
// 1831B0: using guessed type int16_t word_1831B0;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F82C: using guessed type int dword_19F82C;
// 1A1134: using guessed type int dword_1A1134;
// 1A1138: using guessed type int dword_1A1138;
// 1A11C6: using guessed type int16_t word_1A11C6;
// 1A11D0: using guessed type int16_t word_1A11D0;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000C97DB) --------------------------------------------------------
int ShowCombatInSystem_C97DB(int a1, int a2, int a3, int a4)
{
  int16_t *v4; // esi
  int v5; // eax
  int16_t v6; // ax
  char *v7; // eax
  char *v8; // eax
  char *v9; // eax
  char *v11; // [esp-10h] [ebp-18Ah]
  char *v12; // [esp-8h] [ebp-182h]
  int v13; // [esp-4h] [ebp-17Eh]
  int v14; // [esp-4h] [ebp-17Eh]
  int16_t v15; // [esp+0h] [ebp-17Ah]
  _BYTE v16[500]; // [esp+4h] [ebp-176h] BYREF
  _BYTE v17[500]; // [esp+1F8h] [ebp+7Eh] BYREF
  char v18[500]; // [esp+3ECh] [ebp+272h] BYREF
  _BYTE v19[500]; // [esp+5E0h] [ebp+466h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_7D4 (word ptr): read as a word */
  v15 = a1;   /* wave 181: v15 saved by the prologue (push eax) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  GetAutoFunction_107AF(&dword_1A11C0);
  if ( a4 == -1 )
    v4 = (int16_t *)(113 * a3 + ((uint8_t*)stars_19306C));
  else
    v4 = GetPlanetName_77B28((uint16_t)colonies_192B18[a4].planet);
  strcpy(v18, (char *)v4);
  if ( (unsigned int)v15 >= 8 )
  {
    switch ( v15 )
    {
      case 8:
        v6 = 511;
        break;
      case 9:
        v6 = 514;
        break;
      case 10:
        v6 = 159;
        break;
      case 11:
        v6 = 160;
        break;
      case 12:
        v6 = 161;
        break;
      case 13:
        v6 = 162;
        break;
      case 14:
        v6 = 163;
        break;
      default:
        v6 = 164;
        break;
    }
    v7 = (char *)GetEString_CDF5C(v6);
    sprintf(v17, v7);
  }
  else
  {
    v5 = 3753 * v15;
    if ( language_199CAE == 4 )
    {
      sprintf(v17, "%s", (uint8_t*)players_197F98 + v5 + 21);
    }
    else
    {
      v13 = (uint8_t*)players_197F98 + v5 + 21;
      v12 = (char *)GetEString_CDF5C(58);
      sprintf(v17, v12, (char *)(intptr_t)v13);
    }
  }
  if ( (unsigned int)a2 >= 8 )
  {
    v9 = (char *)GetEString_CDF5C(165);
    sprintf(v16, v9);
  }
  else
  {
    v14 = 3753 * a2 + (uint8_t*)players_197F98 + 21;
    v8 = (char *)GetEString_CDF5C(70);
    sprintf(v16, v8, (char *)(intptr_t)v14);
  }
  if ( language_199CAE == 4 )
  {
    sprintf(v19, "SI COMBATTE NEL SISTEMA %s\n\n  Attaccante: %s\n  Difensore: %s", v18, v17, v16);
  }
  else
  {
    if ( a4 == -1 )
      v11 = (char *)GetEString_CDF5C(49);
    else
      v11 = (char *)GetEString_CDF5C(48);
    sprintf(v19, v11, v17, v16, v18);
  }
  sub_CDBC4();
  ShowWarningDialog_7743A((int)v19);
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  return SetAutoFunction_107BA(&dword_1A11C0);
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CAE: using guessed type char language_199CAE;
// 1A11C0: using guessed type int dword_1A11C0;


//----- (000C99DB) --------------------------------------------------------
_DWORD *LoadSliderPopupGraphics_C99DB()
{
  _DWORD *result; // eax

  MarkBlock_1112EC(mainPool_192ED4, 52);
  dword_1A114C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 52, mainPool_192ED4);
  dword_1A119C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 74, mainPool_192ED4);
  dword_1A1198 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 75, mainPool_192ED4);
  dword_1A11A0 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 76, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aMainpupsLbx, 77, mainPool_192ED4);
  dword_1A1124 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1124: using guessed type int dword_1A1124;
// 1A114C: using guessed type int dword_1A114C;
// 1A1198: using guessed type int dword_1A1198;
// 1A119C: using guessed type int dword_1A119C;
// 1A11A0: using guessed type int dword_1A11A0;


//----- (000C9A6C) --------------------------------------------------------
int sub_C9A6C()
{
  SaveInputContext_10FE41((int)&unk_1A11F8 + 18 * inputContextDepth_1831C2);
  ++inputContextDepth_1831C2;
  return AddSliderPopupFields_C9AA4(word_1A1236, word_1A1232, (int)&word_1A1234);
}
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 1A1232: using guessed type int16_t word_1A1232;
// 1A1234: using guessed type int16_t word_1A1234;
// 1A1236: using guessed type int16_t word_1A1236;


//----- (000C9AA4) --------------------------------------------------------
int64_t AddSliderPopupFields_C9AA4( int a1, int a2, int a3)
{
  _BYTE *v4; // eax
  _WORD *v5; // ecx
  int v6; // eax
  _WORD *v7; // ecx
  int v8; // eax
  _WORD *v9; // ecx
  int v10; // eax
  _WORD *v11; // ecx
  int v12; // eax
  _BYTE *v13; // eax
  int64_t result; // rax
  _BYTE *v15; // [esp-8h] [ebp-10h]
  _BYTE *v16; // [esp-8h] [ebp-10h]
  _BYTE *v17; // [esp-8h] [ebp-10h]
  _BYTE *v18; // [esp-8h] [ebp-10h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = (_BYTE *)GetEString_CDF5C(12);
  word_1A11DA = sub_115478(popupX_1A123A + 37, popupY_1A123C + 149, a1, a2 + 1, a1, a2, 207, 13, a3, v4, 0);
  v15 = (_BYTE *)GetEString_CDF5C(137);
  v5 = (_WORD *)dword_1A119C;
  v6 = GetEString_CDF5C(12);
  word_1A11D8 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 15, popupY_1A123C + 154, v6, v5, v15, 40);
  v16 = (_BYTE *)GetEString_CDF5C(11);
  v7 = (_WORD *)dword_1A1198;
  v8 = GetEString_CDF5C(12);
  word_1A11D6 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 256, popupY_1A123C + 154, v8, v7, v16, 40);
  v17 = (_BYTE *)GetEString_CDF5C(135);
  v9 = (_WORD *)dword_1A11A0;
  v10 = GetEString_CDF5C(12);
  word_1A11C8 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 15, popupY_1A123C + 174, v10, v9, v17, 40);
  v18 = (_BYTE *)GetEString_CDF5C(12);
  v11 = (_WORD *)dword_1A1124;
  v12 = GetEString_CDF5C(12);
  word_1A11CA = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 208, popupY_1A123C + 174, v12, v11, v18, 40);
  v13 = (_BYTE *)GetEString_CDF5C(12);
  result = AddHiddenField_11438B(0, 0, 639, 479, v13, 0);
  word_1A11C4 = result;
  return result;
}
// 1A1124: using guessed type int dword_1A1124;
// 1A1198: using guessed type int dword_1A1198;
// 1A119C: using guessed type int dword_1A119C;
// 1A11A0: using guessed type int dword_1A11A0;
// 1A11C4: using guessed type int16_t word_1A11C4;
// 1A11C8: using guessed type int16_t word_1A11C8;
// 1A11CA: using guessed type int16_t word_1A11CA;
// 1A11D6: using guessed type int16_t word_1A11D6;
// 1A11D8: using guessed type int16_t word_1A11D8;
// 1A11DA: using guessed type int16_t word_1A11DA;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C9C3D) --------------------------------------------------------
void DrawSliderPopup_C9C3D(int a1, int a2, int a3, int a4)
{
  int v4; // esi
  _DWORD v5[2]; // [esp+0h] [ebp-8h] BYREF

  v5[0] = 7565678;
  v5[1] = 0;
  sub_120940(2, (int)v5);
  if ( redrawBackground_182ACA || word_19994C )
  {
    RedrawStoredScreen_C7F84();
    sub_12B7E1(popupX_1A123A, popupY_1A123C, (_WORD *)dword_1A114C);
    a4 = 92;
    /* vlna 121: asm 0xC9CA6 - eax=popupX_1A123A+13h, edx=popupY_1A123C+13h,
       ebx=0FCh, ecx=5Ch */
    sub_10323B((int16_t)(popupX_1A123A + 19), (int16_t)(popupY_1A123C + 19),
               252, 92, dword_1A11B4, 2);
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  PrintNumberCentered_121199((int16_t)(popupX_1A123A + 32), (int16_t)(popupY_1A123C + 132), word_1A1236, a4);
  PrintNumberCentered_121199((int16_t)(popupX_1A123A + 145), (int16_t)(popupY_1A123C + 130), word_1A1234, a4);
  PrintNumberCentered_121199((int16_t)(popupX_1A123A + 257), (int16_t)(popupY_1A123C + 132), word_1A1232, a4);
  v4 = 207 * (word_1A1234 - word_1A1236) / (word_1A1232 - word_1A1236) + 37;
  DrawLine_134D2D(
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 153),
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 164),
    32);
  LOWORD(v4) = v4 + 1;
  DrawLine_134D2D(
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 153),
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 164),
    36);
  LOWORD(v4) = v4 + 1;
  DrawLine_134D2D(
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 153),
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 164),
    40);
  LOWORD(v4) = v4 + 1;
  DrawLine_134D2D(
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 153),
    (int16_t)(v4 + popupX_1A123A),
    (int16_t)(popupY_1A123C + 164),
    36);
  DrawLine_134D2D(
    (int16_t)(popupX_1A123A + v4 + 1),
    (int16_t)(popupY_1A123C + 153),
    (int16_t)(popupX_1A123A + v4 + 1),
    (int16_t)(popupY_1A123C + 164),
    32);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC7EFD je epilog funkce */
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19994C: using guessed type int16_t word_19994C;
// 1A114C: using guessed type int dword_1A114C;
// 1A11B4: using guessed type int dword_1A11B4;
// 1A1232: using guessed type int16_t word_1A1232;
// 1A1234: using guessed type int16_t word_1A1234;
// 1A1236: using guessed type int16_t word_1A1236;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000C9EB0) --------------------------------------------------------
int16_t SliderPopup_C9EB0( int a1, int a2,
        int a3, int a4,
        int16_t *a5, int a6)
{
  int16_t *v6; // ebx
  int64_t v7; // rax
  int v9; // [esp+0h] [ebp-8h] BYREF
  int v10; // [esp+4h] [ebp-4h] BYREF

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_0 is read as a word */
  v10 = 0;
  v9 = 0;
  word_1A1240 = -1;
  word_1A1236 = a1;
  word_1A1232 = a2;
  word_1A1234 = a4;
  dword_1A11B4 = a3;
  LoadSliderPopupGraphics_C99DB();
  OpenStarPopup_C702E(a6, (int16_t *)dword_1A114C);
  RemapPicture_133C9C(dword_1A114C, 1);
  DeactivateAutoFunction_119281();
  v6 = &word_1A1234;
  AssignAutoFunction_1191CA((int)DrawSliderPopup_C9C3D, 1);
  PushInputContext_C6E7E();
  v7 = AddSliderPopupFields_C9AA4(word_1A1236, word_1A1232, (int)&word_1A1234);
  DrawSliderPopup_C9C3D(v7, SHIDWORD(v7), (int)&word_1A1234, a3);
  LODWORD(v7) = TogglePagesWithAudio_1077D(v7, SHIDWORD(v7), (int)&word_1A1234, a5);
  do
  {
    v7 = __PAIR64__(&v10, GetInput_1171AB(v7, SHIDWORD(v7), (int)v6, a3));
    v10 = v7;
    LODWORD(v7) = GetHoverField_114177();
    DrawSliderPopup_C9C3D(v7, (int)&v10, (int)v6, a3);
    TogglePagesWithAudio_1077D(v7, (int)&v10, (int)v6, a5);
    WORD1(v7) = HIWORD(v10);
    v6 = (int16_t *)&v9;
    if ( (_WORD)v10 == word_1A11CA )
      v9 = 1;
    if ( (_WORD)v10 == word_1A11C8 )
    {
      LOWORD(v9) = 1;
      word_1A1234 = -1;
    }
    if ( (_WORD)v10 == word_1A11D6 )
      ++word_1A1234;
    LOWORD(v7) = v10;
    if ( (_WORD)v10 == word_1A11D8 )
      --word_1A1234;
  }
  while ( !(_WORD)v9 );
  PopInputContext_C7283(v7, (int)&v10);
  return word_1A1234;
}
// 1A114C: using guessed type int dword_1A114C;
// 1A11B4: using guessed type int dword_1A11B4;
// 1A11C8: using guessed type int16_t word_1A11C8;
// 1A11CA: using guessed type int16_t word_1A11CA;
// 1A11D6: using guessed type int16_t word_1A11D6;
// 1A11D8: using guessed type int16_t word_1A11D8;
// 1A1232: using guessed type int16_t word_1A1232;
// 1A1234: using guessed type int16_t word_1A1234;
// 1A1236: using guessed type int16_t word_1A1236;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000C9FC4) --------------------------------------------------------
char FormatColonyBonuses_C9FC4( int a1)
{
  int v33; // ebx - ConfirmDialog_77658 result
  int v2; // ecx
  char *v3; // eax
  _BYTE *v4; // ebx
  char *v5; // eax
  int v6; // eax
  char *v7; // eax
  _BYTE *v8; // ebx
  char *v9; // eax
  _BYTE *v10; // ebx
  char *v11; // eax
  _BYTE *v12; // ebx
  char *v13; // eax
  _BYTE *v14; // ebx
  char *v15; // eax
  _BYTE *v16; // ebx
  int16_t v17; // ax
  char *v18; // eax
  int v19; // [esp-8h] [ebp-7E8h]
  int16_t *v20; // [esp-4h] [ebp-7E4h]
  int v21; // [esp-4h] [ebp-7E4h]
  int v22; // [esp-4h] [ebp-7E4h]
  int v23; // [esp-4h] [ebp-7E4h]
  int v24; // [esp-4h] [ebp-7E4h]
  int v25; // [esp-4h] [ebp-7E4h]
  int v26; // [esp-4h] [ebp-7E4h]
  int v27; // [esp-4h] [ebp-7E4h]
  _BYTE v28[2000]; // [esp+0h] [ebp-7E0h] BYREF
  _WORD v29[8]; // [esp+7D0h] [ebp-10h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  sub_CDBD9();
  sub_E5430((_BYTE *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C), (_BYTE *)(17 * v2 + (uint8_t*)planets_1930D4), v29);
  v20 = GetPlanetName_77B28(v2);
  v3 = (char *)GetEString_CDF5C(209);
  v4 = &v28[sprintf(v28, v3, v20)];
  if ( v29[4] % 2 )
  {
    v22 = v29[4] % 2;
    v19 = v29[4] / 2;
    v7 = (char *)GetEString_CDF5C(100);
    v6 = sprintf(v4, v7, &unk_179E6E, &unk_179E6B, v19, v22);
  }
  else
  {
    v21 = v29[4] / 2;
    v5 = (char *)GetEString_CDF5C(101);
    v6 = sprintf(v4, v5, &unk_179E6E, &unk_179E6B, v21);
  }
  v8 = &v4[v6];
  v23 = v29[5];
  v9 = (char *)GetEString_CDF5C(107);
  v10 = &v8[sprintf(v8, v9, &unk_179E6E, &unk_179E6B, v23)];
  v24 = v29[6];
  v11 = (char *)GetEString_CDF5C(115);
  v12 = &v10[sprintf(v10, v11, &unk_179E6E, &unk_179E6B, v24)];
  v25 = v29[1];
  v13 = (char *)GetEString_CDF5C(108);
  v14 = &v12[sprintf(v12, v13, &unk_179E6E, &unk_179E6B, v25)];
  v26 = v29[3];
  v15 = (char *)GetEString_CDF5C(120);
  v16 = &v14[sprintf(v14, v15, &unk_179E6E, &unk_179E6B, v26)];
  v17 = (int16_t)sub_E0B4F((int16_t *)(17 * a1 + (uint8_t*)planets_1930D4), currentPlayer_19999C);   /* wave 182: 0xCA12F */
  v27 = v17;
  v18 = (char *)GetEString_CDF5C(110);
  sprintf(v16, v18, &unk_179E6E, &unk_179E6B, v27);
  v33 = ConfirmDialog_77658((int)v28);
  DeactivateHelpList_1196F7();
  return (char)v33;   /* wave 184: CA166 mov al, bl */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000CA16D) --------------------------------------------------------
void FormatColonyInfo_CA16D( int a1, int a2)
{
  int v2; // edi
  int v4; // ecx
  char *v5; // eax
  int v6; // ebx
  char *v7; // eax
  int v8; // ebx
  char *v9; // eax
  int v10; // ebx
  char *v11; // eax
  int v12; // ebx
  char *v13; // eax
  int v14; // eax
  char *v15; // eax
  int v16; // ebx
  char *v17; // eax
  int v18; // ebx
  char *v19; // eax
  int v20; // ebx
  char *v21; // eax
  int v22; // ebx
  char *v23; // eax
  int v24; // ebx
  int16_t v25; // ax
  char *v26; // eax
  int v27; // eax
  char *v28; // eax
  int v29; // edi
  char *v30; // eax
  int v31; // edx
  int v32; // eax
  char *v33; // eax
  int v34; // ebx
  char *v35; // eax
  int v36; // ebx
  char *v37; // eax
  int v38; // ebx
  char *v39; // eax
  int v40; // ebx
  char *v41; // eax
  int v42; // ebx
  char *v43; // eax
  int v44; // ebx
  char *v45; // eax
  char *v46; // eax
  int v47; // ecx
  int16_t v48; // ax
  char *v49; // eax
  int v50; // ebx
  int v51; // edx
  char *v52; // eax
  int v53; // [esp-8h] [ebp-28h]
  int v54; // [esp-8h] [ebp-28h]
  int16_t *v55; // [esp-8h] [ebp-28h]
  int v56; // [esp-8h] [ebp-28h]
  int v57; // [esp-8h] [ebp-28h]
  int16_t *v58; // [esp-4h] [ebp-24h]
  int v59; // [esp-4h] [ebp-24h]
  int v60; // [esp-4h] [ebp-24h]
  int v61; // [esp-4h] [ebp-24h]
  int v62; // [esp-4h] [ebp-24h]
  int v63; // [esp-4h] [ebp-24h]
  int v64; // [esp-4h] [ebp-24h]
  int v65; // [esp-4h] [ebp-24h]
  int v66; // [esp-4h] [ebp-24h]
  int v67; // [esp-4h] [ebp-24h]
  int v68; // [esp-4h] [ebp-24h]
  int16_t *v69; // [esp-4h] [ebp-24h]
  int v70; // [esp-4h] [ebp-24h]
  int v71; // [esp-4h] [ebp-24h]
  int v72; // [esp-4h] [ebp-24h]
  int v73; // [esp-4h] [ebp-24h]
  int v74; // [esp-4h] [ebp-24h]
  int v75; // [esp-4h] [ebp-24h]
  int v76; // [esp-4h] [ebp-24h]
  int v77; // [esp-4h] [ebp-24h]
  int v78; // [esp-4h] [ebp-24h]
  int v79; // [esp-4h] [ebp-24h]
  int16_t v80; // [esp+0h] [ebp-20h]
  _WORD v81[8]; // [esp+4h] [ebp-1Ch] BYREF
  _BYTE *v85; // [esp+14h] [ebp-Ch]
  int v86; // [esp+18h] [ebp-8h]
  int v87; // [esp+1Ch] [ebp-4h]

  v80 = a1;   /* wave 181: v80 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a2;
  v4 = 17 * a1;
  LOWORD(a2) = *(_WORD *)(v4 + (uint8_t*)planets_1930D4);
  v87 = a2;
  if ( (int16_t)a2 == -1 )
  {
    if ( *(_BYTE *)(v4 + (uint8_t*)planets_1930D4 + 4) != 3 )
    {
      v69 = GetPlanetName_77B28(a1);
      v28 = (char *)GetEString_CDF5C(86);
      v29 = sprintf(v2, v28, v69) + v2;
      v30 = (char *)GetEString_CDF5C(307);
      sprintf(v29, v30);
      goto LABEL_13;
    }
    v85 = (_BYTE *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98);
    sub_E5430(v85, (_BYTE *)(v4 + (uint8_t*)planets_1930D4), v81);
    v58 = GetPlanetName_77B28(a1);
    v5 = (char *)GetEString_CDF5C(82);
    v6 = v2 + sprintf(v2, v5, &unk_179E6E, v58);
    v59 = dword_18F990[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 8)];
    v53 = dword_192BE0[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 5)];
    v7 = (char *)GetEString_CDF5C(77);
    v8 = sprintf(v6, v7, &unk_179E6E, v53, v59) + v6;
    v60 = dword_192BF4[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 10)];
    v9 = (char *)GetEString_CDF5C(111);
    v10 = sprintf(v8, v9, &unk_179E6E, v60) + v8;
    v61 = dword_192C74[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 6)];
    v11 = (char *)GetEString_CDF5C(83);
    v12 = sprintf(v10, v11, &unk_179E6E, v61) + v10;
    if ( v81[4] % 2 )
    {
      v63 = v81[4] % 2;
      v54 = v81[4] / 2;
      v15 = (char *)GetEString_CDF5C(100);
      v14 = sprintf(v12, v15, &unk_179E6E, &unk_179E6B, v54, v63);
    }
    else
    {
      v62 = v81[4] / 2;
      v13 = (char *)GetEString_CDF5C(101);
      v14 = sprintf(v12, v13, &unk_179E6E, &unk_179E6B, v62);
    }
    v16 = v14 + v12;
    v64 = v81[5];
    v17 = (char *)GetEString_CDF5C(107);
    v18 = sprintf(v16, v17, &unk_179E6E, &unk_179E6B, v64) + v16;
    v65 = v81[6];
    v19 = (char *)GetEString_CDF5C(116);
    v20 = sprintf(v18, v19, &unk_179E6E, &unk_179E6B, v65) + v18;
    v66 = v81[1];
    v21 = (char *)GetEString_CDF5C(108);
    v22 = sprintf(v20, v21, &unk_179E6E, &unk_179E6B, v66) + v20;
    v67 = v81[3];
    v23 = (char *)GetEString_CDF5C(121);
    v24 = sprintf(v22, v23, &unk_179E6E, &unk_179E6B, v67) + v22;
    v25 = (int16_t)sub_E0B4F((int16_t *)(17 * v80 + (uint8_t*)planets_1930D4), currentPlayer_19999C);   /* wave 182: 0xCA381 */
    v68 = v25;
    v26 = (char *)GetEString_CDF5C(109);
    v27 = sprintf(v24, v26, &unk_179E6E, &unk_179E6B, v68);
  }
  else
  {
    v31 = 361 * (int16_t)a2;
    v32 = 3753 * *(char *)(v31 + (uint8_t*)colonies_192B18);
    v86 = v31;
    v70 = (uint8_t*)players_197F98 + v32 + 21;
    v55 = GetPlanetName_77B28(a1);
    v33 = (char *)GetEString_CDF5C(73);
    v34 = v2 + sprintf(v2, v33, &unk_179E6E, v55, (char *)(intptr_t)v70);
    v71 = dword_18F990[*(uint8_t *)(v86 + (uint8_t*)colonies_192B18 + 226)];
    v56 = dword_192BE0[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 5)];
    v35 = (char *)GetEString_CDF5C(77);
    v36 = sprintf(v34, v35, &unk_179E6E, v56, v71) + v34;
    v72 = dword_192BF4[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 10)];
    v37 = (char *)GetEString_CDF5C(111);
    v38 = sprintf(v36, v37, &unk_179E6E, v72) + v36;
    v73 = dword_192C74[*(uint8_t *)(v4 + (uint8_t*)planets_1930D4 + 6)];
    v39 = (char *)GetEString_CDF5C(83);
    v40 = sprintf(v38, v39, &unk_179E6E, v73) + v38;
    v74 = *(uint8_t *)(v86 + (uint8_t*)colonies_192B18 + 221) / 2;
    v41 = (char *)GetEString_CDF5C(94);
    v42 = sprintf(v40, v41, &unk_179E6E, &unk_179E6B, v74) + v40;
    v75 = *(uint8_t *)(v86 + (uint8_t*)colonies_192B18 + 222);
    v43 = (char *)GetEString_CDF5C(95);
    v44 = sprintf(v42, v43, &unk_179E6E, &unk_179E6B, v75) + v42;
    v76 = *(uint8_t *)(v86 + (uint8_t*)colonies_192B18 + 223);
    v45 = (char *)GetEString_CDF5C(96);
    v24 = sprintf(v44, v45, &unk_179E6E, &unk_179E6B, v76) + v44;
    if ( *(char *)((uint8_t*)colonies_192B18 + v86) == currentPlayer_19999C )
    {
      v77 = 5 * colonies_192B18[*(int16_t *)(v4 + (uint8_t*)planets_1930D4)].morale;
      v46 = (char *)GetEString_CDF5C(112);
      v24 += sprintf(v24, v46, &unk_179E6E, &unk_179E6B, v77);
    }
    v47 = 361 * (int16_t)v87;
    v48 = (int16_t)sub_E0B4F((int16_t *)((uint8_t*)planets_1930D4 + 17 * v80), *(char *)(v47 + (uint8_t*)colonies_192B18));   /* wave 182: 0xCA5CB */
    v78 = v48;
    v57 = *(uint8_t *)(v47 + (uint8_t*)colonies_192B18 + 10);
    v49 = (char *)GetEString_CDF5C(113);
    v27 = sprintf(v24, v49, &unk_179E6E, &unk_179E6B, v57, v78);
  }
  v50 = v27 + v24;
  v51 = 17 * v80;
  if ( *(_BYTE *)(v51 + (uint8_t*)planets_1930D4 + 15) )
  {
    v79 = dword_18F9B8[*(char *)(v51 + (uint8_t*)planets_1930D4 + 15)];
    v52 = (char *)GetEString_CDF5C(80);
    sprintf(v50, v52, &unk_179E6E, (char *)(intptr_t)v79);
  }
LABEL_13:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC97B9 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18F990: using guessed type int dword_18F990[];
// 18F9B8: using guessed type int dword_18F9B8[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192BE0: using guessed type int dword_192BE0[];
// 192BF4: using guessed type int dword_192BF4[];
// 192C74: using guessed type int dword_192C74[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000CA63E) --------------------------------------------------------
int sub_CA63E( int a1)
{
  int v2; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 361 * a1;
  result = -1;
  if ( *(_BYTE *)((uint8_t*)colonies_192B18 + v2 + 338) )
    result = 28;
  if ( colonies_192B18[a1].buildings[24] )
    result = 24;
  if ( colonies_192B18[a1].buildings[23] )
    return 23;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000CA6A6) --------------------------------------------------------
/* wave 184: returns the OrbitalAttackScreen_CBAD0 answer (CA6F1, tail shared with sub_CA78F) */
int sub_CA6A6(_BYTE *a1, _BYTE *a2, int *a3, int a4, int a5, int a6)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (uint8_t)a6;   /* wave 185: the stack byte arg_4 is read as a byte */
  int (**v7)(void); // eax
  _BYTE v8[48]; // [esp+0h] [ebp-30h] BYREF

  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  dword_1A11AC = (int)v8;
  GetAutoFunction_107AF(&dword_1A11B0);
  v7 = CallStoredFunction_107C2(&dword_1A11B0);
  TogglePagesWithAudio_1077D(v7, 0, 0, 0);
  sub_CA6FB((int16_t *)dword_1A11AC, a1, a2, (int)a3, a4, a5, a6);
  return OrbitalAttackScreen_CBAD0((int)v8, 0, (int)a2, a3);
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 1A11AC: using guessed type int dword_1A11AC;
// 1A11B0: using guessed type int (*dword_1A11B0)(void);


//----- (000CA6FB) --------------------------------------------------------
int sub_CA6FB(int16_t *a1, _BYTE *a2, _BYTE *a3, int a4, int a5, int a6, int a7)
{
  int v8; // eax
  int result; // eax
  int v10; // [esp+0h] [ebp-4h]

  a7 = (int8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  *(_DWORD *)((char *)a1 + 31) = a2;
  *(_DWORD *)((char *)a1 + 35) = a3;
  *(_DWORD *)((char *)a1 + 39) = a4;
  *(int16_t *)((char *)a1 + 43) = a6;
  *a1 = a5;
  *((_BYTE *)a1 + 11) = a7;
  *((_BYTE *)a1 + 2) = *a2;
  v10 = 0;
  *((_BYTE *)a1 + 12) = *a3;
  do
  {
    v8 = (int16_t)v10;
    *(int16_t *)((char *)&a1[v8 + 1] + 1) = *(_WORD *)&a2[v8 * 2 + 10];
    ++v10;
    *(int16_t *)((char *)&a1[v8 + 6] + 1) = *(_WORD *)&a3[v8 * 2 + 10];
  }
  while ( (int16_t)v10 < 4 );
  *(int16_t *)((char *)a1 + 21) = colonies_192B18[*a1].population;
  *(int16_t *)((char *)a1 + 23) = sub_BA96D(a5);
  result = sub_CA63E(a5);
  *(int16_t *)((char *)a1 + 25) = result;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000CA78F) --------------------------------------------------------
int sub_CA78F(_BYTE *a1, _BYTE *a2, int a3, int a4, int a5, int a6)
{
  int16_t v6[24]; // [esp+0h] [ebp-30h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (uint8_t)a6;   /* wave 185: the stack byte arg_4 is read as a byte */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  dword_1A11AC = (int)v6;
  sub_CA6FB(v6, a1, a2, a3, a4, a5, a6);
  byte_1831C4 = 0;
  return OrbitalAttackScreen_CBAD0((int)(intptr_t)v6, 2, (int)(intptr_t)a2, (int *)(intptr_t)a3);   /* wave 184: CA7CA jmp CA6F1 */
}
// 1831C4: using guessed type char byte_1831C4;
// 1A11AC: using guessed type int dword_1A11AC;


//----- (000CA7CF) --------------------------------------------------------
int16_t sub_CA7CF(int a1, int a2, _BYTE *a3, _BYTE *a4, int a5, int a6, int a7, int a8)
{
  int v9; // eax
  int16_t result; // ax

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a8 = (uint8_t)a8;   /* wave 185: the stack byte arg_C is read as a byte */
  *(_DWORD *)(a1 + 27) = a2;
  sub_CA6FB((int16_t *)dword_1A11AC, a3, a4, a5, a6, a7, a8);
  v9 = dword_1A11AC;
  *(_WORD *)(a1 + 15) -= *(_WORD *)(*(_DWORD *)(dword_1A11AC + 27) + 8);
  result = *(_WORD *)(*(_DWORD *)(v9 + 27) + 10);
  *(_WORD *)(a1 + 13) -= result;
  return result;
}
// 1A11AC: using guessed type int dword_1A11AC;


//----- (000CA85C) --------------------------------------------------------
int sub_CA85C(int a1, _WORD *a2, int16_t *a3, int16_t *a4)
{
  int result; // eax
  int v6; // eax
  int v7; // esi
  int v8; // edx
  int v9; // eax
  int v10; // eax
  int v11; // ecx
  int v12; // ebx
  int v13; // ecx
  int16_t v14; // ax
  int v15; // eax
  int v16; // ebx
  int v17; // edx
  int v18; // esi
  int v19; // edx
  int16_t v20; // ax
  int v21; // esi
  int16_t v22; // ax
  int v23; // eax
  int v26; // [esp+8h] [ebp-20h]
  int16_t v27; // [esp+Ch] [ebp-1Ch]
  int16_t v28; // [esp+Ch] [ebp-1Ch]
  char *v29; // [esp+10h] [ebp-18h]
  int16_t v31; // [esp+1Ch] [ebp-Ch]
  char v32; // [esp+24h] [ebp-4h]

  v29 = (char *)(361 * *(uint8_t *)(a1 + 1) + (uint8_t*)colonies_192B18);
  result = *a2 != 1 && *a2 != 3;
  if ( result )
  {
    result = word_1828CC / 5;
    if ( !(word_1828CC % 5) )
    {
      do
      {
        if ( *a3 + *a4 <= 0 )
        {
          if ( *a2 == 2 )
          {
            *a4 = 0;
            *(_WORD *)(dword_1A11AC + 43) = 0;
          }
          *a2 = 3;
        }
        else
        {
          if ( *a4 )
          {
            sub_DD13E(v29, (char *)a1);
            v15 = dword_1A11AC;
            --*a4;
            v16 = dword_1A1120;
            --*(_WORD *)(v15 + 43);
            v17 = (*(int16_t *)(v16 + 2) + 2 * popupY_1A123C - 30) / 2;
            v18 = dword_1A117C;
            v28 = v17 + Random_1247A0(0x28u) - 20;
            v19 = (2 * popupX_1A123A + *(int16_t *)dword_1A1120 - 30) / 2;
            v20 = Random_1247A0(0x28u);
            sub_C6CAE((int16_t)(v19 + v20 - 20), v28, v18, 1, 0);
            PlaySoundEffect_147D7(32);
          }
          else
          {
            v6 = sub_DCEBD(v29, (char *)a1, *a3);
            v7 = v6;
            if ( v6 )
            {
              v8 = *a3;
              if ( v6 == v8 )
              {
                v9 = dword_1A11AC;
                *a3 = 0;
                v7 = 1;
                *(_WORD *)(v9 + 43) -= v8;
              }
              else
              {
                *a3 -= v6;
                *(_WORD *)(dword_1A11AC + 43) -= v6;
              }
              if ( v7 >= 5 )
                v7 = 5;
              while ( 1 )
              {
                v10 = v7--;
                if ( v10 <= 0 )
                  break;
                v26 = dword_1A1178;
                v11 = (*(int16_t *)(dword_1A1120 + 2) + 2 * popupY_1A123C - 30) / 2;
                v12 = *(int16_t *)dword_19285C / 2 - *(int16_t *)dword_1A1178;
                v27 = Random_1247A0(2 * abs32(v12)) + v11 - abs32(v12);
                v13 = (2 * popupX_1A123A + *(int16_t *)dword_1A1120 - 30) / 2;
                v14 = Random_1247A0(2 * abs32(v12));
                sub_C6CAE((int16_t)(v14 + v13 - abs32(v12)), v27, v26, 1, 0);
                PlaySoundEffect_147D7(24);
              }
            }
            else
            {
              *a3 = 0;
            }
          }
          v21 = dword_1A11AC;
          v31 = *(_WORD *)dword_1A11AC;
          v22 = *(_WORD *)(dword_1A11AC + 43);
          v32 = *(_BYTE *)(dword_1A11AC + 11);
          *(_DWORD *)(dword_1A11AC + 27) = *(_DWORD *)(dword_1A11AC + 27);
          sub_CA6FB((int16_t *)v21, ((_BYTE *)(uintptr_t)*(uint32_t *)(v21 + 31)), ((_BYTE *)(uintptr_t)*(uint32_t *)(v21 + 35)), *(_DWORD *)(v21 + 39), v31, v22, v32);
          v23 = dword_1A11AC;
          *(_WORD *)(v21 + 15) -= *(_WORD *)(*(_DWORD *)(dword_1A11AC + 27) + 8);
          LOWORD(v23) = *(_WORD *)(*(_DWORD *)(v23 + 27) + 10);
          redrawBackground_182ACA = 1;
          *(_WORD *)(v21 + 13) -= v23;
        }
        result = (int)a2;
      }
      while ( *a2 == 2 );
    }
  }
  return result;
}
// 1828CC: using guessed type int16_t word_1828CC;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19285C: using guessed type int dword_19285C;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1A1120: using guessed type int dword_1A1120;
// 1A1178: using guessed type int dword_1A1178;
// 1A117C: using guessed type int dword_1A117C;
// 1A11AC: using guessed type int dword_1A11AC;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000CAB21) --------------------------------------------------------
/* wave 184: one 48-byte record at ebp-30h (var_23 = +13, var_21 = +15, var_15 = +27) -
   IDA split it into locals and sub_CA6FB wrote 45 bytes into 12; returns the answer */
int sub_CAB21(int a1, _BYTE *a2, _BYTE *a3, int *a4, int a5, int a6, int a7)
{
  _BYTE v7[48]; // [esp+0h] [ebp-30h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a7 = (uint8_t)a7;   /* wave 185: the stack byte arg_8 is read as a byte */
  dword_1A11AC = (int)v7;
  *(int *)(v7 + 27) = a1;   /* CAB42 mov [var_15], esi */
  sub_CA6FB((int16_t *)v7, a2, a3, (int)a4, a5, a6, a7);
  *(int16_t *)(v7 + 15) -= *(_WORD *)(*(_DWORD *)(dword_1A11AC + 27) + 8);
  *(int16_t *)(v7 + 13) -= *(_WORD *)(*(_DWORD *)(dword_1A11AC + 27) + 10);
  byte_1831C4 = 0;
  return OrbitalAttackScreen_CBAD0((int)v7, 1, (int)a3, a4);
}
// 1831C4: using guessed type char byte_1831C4;
// 1A11AC: using guessed type int dword_1A11AC;


//----- (000CAB7F) --------------------------------------------------------
char sub_CAB7F( int a1)
{
  int v1; // ecx
  int v2; // edx
  int v3; // ebx
  int v4; // eax
  int v5; // edx
  int v6; // ebx
  int v7; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 17 * colonies_192B18[a1].planet;
  v2 = (int16_t)(6 * *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 8) + *(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 5));
  v3 = mainPool_192ED4;
  v4 = GetEString_CDF5C(223);
  dword_19285C = (int)LbxReloadNext_126B42(v4, v2, v3);
  v5 = (int16_t)(6 * (*(uint8_t *)(v1 + (uint8_t*)planets_1930D4 + 8) + 1) - 1);
  v6 = mainPool_192ED4;
  v7 = GetEString_CDF5C(223);
  dword_19288C = (int)LbxReloadNext_126B42(v7, v5, v6);
  FlicUnpackIfNeeded_12B79D(dword_19288C);
  ApplyPaletteChanges_131F7B();
  MarkPaletteChanged_1318D4(0, 255);
  return sub_133237();
}
// 19285C: using guessed type int dword_19285C;
// 19288C: using guessed type int dword_19288C;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000CAC18) --------------------------------------------------------
char LoadOrbitalAttackGraphics_CAC18()
{
  MarkBlock_1112EC(mainPool_192ED4, 53);
  dword_1A1158 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 53, mainPool_192ED4);
  dword_1A1150 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 54, mainPool_192ED4);
  dword_1A1154 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 55, mainPool_192ED4);
  dword_1A115C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 60, mainPool_192ED4);
  dword_1A1120 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 78, mainPool_192ED4);
  dword_1A1160 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 79, mainPool_192ED4);
  dword_1A1164 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 80, mainPool_192ED4);
  dword_1A1168 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 81, mainPool_192ED4);
  dword_1A1138 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 82, mainPool_192ED4);
  dword_1A116C = (int)LbxReloadNext_126B42((int)aColony2Lbx, 46, mainPool_192ED4);
  dword_1A1170 = (int)LbxReloadNext_126B42((int)aColony2Lbx, 47, mainPool_192ED4);
  dword_1A1174 = (int)LbxReloadNext_126B42((int)aColony2Lbx, 48, mainPool_192ED4);
  dword_1A1178 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 61, mainPool_192ED4);
  dword_1A117C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 73, mainPool_192ED4);
  return sub_CAB7F(*(_WORD *)dword_1A11AC);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1120: using guessed type int dword_1A1120;
// 1A1138: using guessed type int dword_1A1138;
// 1A1150: using guessed type int dword_1A1150;
// 1A1154: using guessed type int dword_1A1154;
// 1A1158: using guessed type int dword_1A1158;
// 1A115C: using guessed type int dword_1A115C;
// 1A1160: using guessed type int dword_1A1160;
// 1A1164: using guessed type int dword_1A1164;
// 1A1168: using guessed type int dword_1A1168;
// 1A116C: using guessed type int dword_1A116C;
// 1A1170: using guessed type int dword_1A1170;
// 1A1174: using guessed type int dword_1A1174;
// 1A1178: using guessed type int dword_1A1178;
// 1A117C: using guessed type int dword_1A117C;
// 1A11AC: using guessed type int dword_1A11AC;


//----- (000CADA0) --------------------------------------------------------
void sub_CADA0( int a1, _WORD *a2)
{
  SaveInputContext_10FE41((int)&unk_1A11F8 + 18 * inputContextDepth_1831C2);
  ++inputContextDepth_1831C2;
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  sub_CADC8(a1, a2);
}
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;


//----- (000CADC8) --------------------------------------------------------
void sub_CADC8( int a1, _WORD *a2)
{
  _WORD *v3; // ecx
  int v4; // eax
  int16_t v5; // di
  _WORD *v6; // ecx
  int v7; // eax
  _WORD *v8; // ecx
  int v9; // eax
  int16_t v10; // dx
  _WORD *v11; // ecx
  int v12; // eax
  int16_t v13; // dx
  int16_t v14; // dx
  _WORD *v15; // ecx
  int v16; // eax
  _WORD *v17; // ecx
  int v18; // eax
  int16_t v19; // dx
  int v20; // eax
  _WORD *v21; // ecx
  int v22; // eax
  int16_t v23; // dx
  _WORD *v24; // ecx
  int v25; // eax
  _BYTE *v26; // eax
  _BYTE *v27; // [esp-8h] [ebp-Ch]
  _BYTE *v28; // [esp-8h] [ebp-Ch]
  _BYTE *v29; // [esp-8h] [ebp-Ch]
  _BYTE *v30; // [esp-8h] [ebp-Ch]
  _BYTE *v31; // [esp-8h] [ebp-Ch]
  _BYTE *v32; // [esp-8h] [ebp-Ch]
  _BYTE *v33; // [esp-8h] [ebp-Ch]
  _BYTE *v34; // [esp-8h] [ebp-Ch]

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  v27 = (_BYTE *)GetEString_CDF5C(135);
  v3 = (_WORD *)dword_1A1138;
  v4 = GetEString_CDF5C(12);
  v5 = 1;
  word_1A11D0 = (uint16_t)AddButtonField_1151B0(
                                    popupX_1A123A + 221,
                                    *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 39,
                                    v4,
                                    v3,
                                    v27,
                                    40);
  if ( a1 == 1 )
  {
    if ( *(int16_t *)(dword_1A11AC + 43) < 0 || !*a2 || *a2 == 3 || !g_orion150 && *(int16_t *)(dword_1A11AC + 21) <= 0 || *a2 == 2 )   /* 1.50 CAE52: nop */
    {
      word_1A11E8 = -1000;
    }
    else
    {
      v28 = (_BYTE *)GetEString_CDF5C(193);
      v6 = (_WORD *)dword_1A1154;
      v7 = GetEString_CDF5C(12);
      v5 = 2;
      word_1A11E8 = (uint16_t)AddButtonField_1151B0(
                                        popupX_1A123A + 221,
                                        *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 64,
                                        v7,
                                        v6,
                                        v28,
                                        40);
    }
    if ( *(int16_t *)(dword_1A11AC + 43) <= 0
      || *a2 == 1
      || *a2 == 3
      || !g_orion150 && *(int16_t *)(dword_1A11AC + 21) <= 0   /* 1.50 CAEE1: nop */
      || *a2 == 2 )
    {
      word_1A11E6 = -1000;
    }
    else
    {
      v29 = (_BYTE *)GetEString_CDF5C(316);
      v8 = (_WORD *)dword_1A115C;
      v9 = GetEString_CDF5C(12);
      v10 = *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 39 - 25 * v5++;
      word_1A11E6 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 221, v10, v9, v8, v29, 40);
    }
    if ( *(int16_t *)(dword_1A11AC + 43) <= 0 || *a2 == 2 || *a2 == 3 || !g_orion150 && *(int16_t *)(dword_1A11AC + 21) <= 0 )   /* 1.50 CAF63: nop */
    {
      word_1A11E4 = -1000;
    }
    else
    {
      v30 = (_BYTE *)GetEString_CDF5C(166);
      v11 = (_WORD *)dword_1A1160;
      v12 = GetEString_CDF5C(12);
      v13 = *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 39 - 25 * v5++;
      word_1A11E4 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 221, v13, v12, v11, v30, 40);
    }
  }
  if ( *(int16_t *)(dword_1A11AC + 43) < 0 || a1 == 1 || a1 == 2 || !g_orion150 && *(int16_t *)(dword_1A11AC + 21) <= 0 )   /* 1.50 CAFE7: nop */
  {
    if ( word_1A11DE != -1000 )
    {
      sub_119441();
      sub_117174(3);
    }
    word_1A11DE = -1000;
  }
  else
  {
    v14 = 25 * v5;
    v31 = (_BYTE *)GetEString_CDF5C(193);
    v15 = (_WORD *)dword_1A1154;
    v16 = GetEString_CDF5C(12);
    ++v5;
    word_1A11DE = (uint16_t)AddButtonField_1151B0(
                                      popupX_1A123A + 221,
                                      *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 39 - v14,
                                      v16,
                                      v15,
                                      v31,
                                      40);
  }
  if ( *(int16_t *)(dword_1A11AC + 5) <= 0
    || (g_orion150   /* 1.50 0CB077: sub_1E083D - +17h > 0 is enough */
        ? a1 == 2 || *(int16_t *)(dword_1A11AC + 23) <= 0 && *(int16_t *)(dword_1A11AC + 21) <= 0
        : *(int16_t *)(dword_1A11AC + 21) <= 0
          || a1 == 2
          || *(int16_t *)(dword_1A11AC + 21) <= 0) )
  {
    word_1A11DC = -1000;
  }
  else
  {
    v32 = (_BYTE *)GetEString_CDF5C(327);
    v17 = (_WORD *)dword_1A1150;
    v18 = GetEString_CDF5C(12);
    v19 = *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 39 - 25 * v5++;
    word_1A11DC = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 221, v19, v18, v17, v32, 40);
  }
  v20 = *(char *)(dword_1A11AC + 2);
  if ( !(uint8_t)players_197F98[v20].traits[25] || a1 == 2 || *(int16_t *)(dword_1A11AC + 21) <= 0 )
  {
    word_1A11E2 = -1000;
  }
  else
  {
    if ( sub_C622A(v20, *(_WORD *)dword_1A11AC) )
      v21 = (_WORD *)dword_1A1164;
    else
      v21 = (_WORD *)dword_1A1168;
    v33 = (_BYTE *)GetEString_CDF5C(365);
    v22 = GetEString_CDF5C(12);
    v23 = *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 39 - 25 * v5++;
    word_1A11E2 = (uint16_t)AddButtonField_1151B0(popupX_1A123A + 221, v23, v22, v21, v33, 40);
  }
  if ( !*(_BYTE *)(dword_1A11AC + 11) || a1 == 2 || *(int16_t *)(dword_1A11AC + 21) <= 0 )
  {
    word_1A11E0 = -1000;
  }
  else
  {
    v34 = (_BYTE *)GetEString_CDF5C(251);
    v24 = (_WORD *)dword_1A1158;
    v25 = GetEString_CDF5C(12);
    word_1A11E0 = (uint16_t)AddButtonField_1151B0(
                                      popupX_1A123A + 221,
                                      *(_WORD *)(dword_1A1120 + 2) + popupY_1A123C - 39 - 25 * v5,
                                      v25,
                                      v24,
                                      v34,
                                      40);
  }
  v26 = (_BYTE *)GetEString_CDF5C(12);
  word_1A11C4 = AddHiddenField_11438B(0, 0, 639, 479, v26, 0);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC97B9 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1A1120: using guessed type int dword_1A1120;
// 1A1138: using guessed type int dword_1A1138;
// 1A1150: using guessed type int dword_1A1150;
// 1A1154: using guessed type int dword_1A1154;
// 1A1158: using guessed type int dword_1A1158;
// 1A115C: using guessed type int dword_1A115C;
// 1A1160: using guessed type int dword_1A1160;
// 1A1164: using guessed type int dword_1A1164;
// 1A1168: using guessed type int dword_1A1168;
// 1A11AC: using guessed type int dword_1A11AC;
// 1A11C4: using guessed type int16_t word_1A11C4;
// 1A11D0: using guessed type int16_t word_1A11D0;
// 1A11DC: using guessed type int16_t word_1A11DC;
// 1A11DE: using guessed type int16_t word_1A11DE;
// 1A11E0: using guessed type int16_t word_1A11E0;
// 1A11E2: using guessed type int16_t word_1A11E2;
// 1A11E4: using guessed type int16_t word_1A11E4;
// 1A11E6: using guessed type int16_t word_1A11E6;
// 1A11E8: using guessed type int16_t word_1A11E8;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000CB23C) --------------------------------------------------------
void DrawOrbitalAttackScreen_CB23C()
{
  int v0; // eax
  int16_t v1; // ax
  char *v2; // eax
  int v3; // ecx
  char *v4; // eax
  int16_t v5; // si
  char *v6; // eax
  int16_t v7; // di
  _WORD *v8; // eax
  char *v9; // eax
  int16_t v10; // di
  _WORD *v11; // eax
  int16_t v12; // dx
  int16_t v13; // cx
  _WORD *v14; // eax
  char *v15; // eax
  int16_t v16; // ax
  char *v17; // eax
  char *v18; // [esp-Ch] [ebp-214h]
  int v19; // [esp-8h] [ebp-210h]
  int v20; // [esp-8h] [ebp-210h]
  int v21; // [esp-8h] [ebp-210h]
  int16_t *v22; // [esp-4h] [ebp-20Ch]
  int v23; // [esp-4h] [ebp-20Ch]
  int v24; // [esp-4h] [ebp-20Ch]
  int v25; // [esp-4h] [ebp-20Ch]
  int v26; // [esp-4h] [ebp-20Ch]
  int v27; // [esp-4h] [ebp-20Ch]
  int v28; // [esp-4h] [ebp-20Ch]
  int v29; // [esp-4h] [ebp-20Ch]
  _BYTE v30[500]; // [esp+0h] [ebp-208h] BYREF
  _DWORD v31[2]; // [esp+1F4h] [ebp-14h] BYREF
  int v32; // [esp+1FCh] [ebp-Ch]
  int v33; // [esp+200h] [ebp-8h]
  int v34; // [esp+204h] [ebp-4h]

  v31[0] = 0x131100;   /* wave 181: off_C6E5E = 0x00131100 (no relocation) */
  v31[1] = 0;
  ReleaseTime_12C2C6(1);
  MarkTime_12C2A0();
  if ( !redrawBackground_182ACA && !word_19994C )
  {
LABEL_10:
    SetFontStyle_120BB5(1, (int)v31);
    v3 = 0;
    if ( *(int16_t *)(dword_1A11AC + 23) > 0 )
    {
      sub_12B7E1((int16_t)(popupX_1A123A + 20), (int16_t)(popupY_1A123C + 50), (_WORD *)dword_1A1170);
      v23 = *(int16_t *)(dword_1A11AC + 23);
      v4 = (char *)GetEString_CDF5C(19);
      sprintf(v30, v4, v23);
      v3 = 1;
      Print_1212B3(popupX_1A123A + 55, popupY_1A123C + 50, (int)v30);
    }
    if ( *(int16_t *)(dword_1A11AC + 25) != -1 )
    {
      v5 = 30 * v3;
      sub_12B7E1((int16_t)(popupX_1A123A + 20), (int16_t)(30 * v3 + popupY_1A123C + 50), (_WORD *)dword_1A1174);
      v24 = GetBuildingName_BB3DB(*(_WORD *)(dword_1A11AC + 25));
      v6 = (char *)GetEString_CDF5C(70);
      sprintf(v30, v6, (char *)(intptr_t)v24);
      ++v3;
      Print_1212B3(popupX_1A123A + 55, v5 + popupY_1A123C + 50, (int)v30);
    }
    if ( *(int16_t *)(dword_1A11AC + 21) > 0 )
    {
      v7 = 30 * v3;
      v8 = (_WORD *)GetColonistPicture_BB54D(
                      (uint16_t)(*(_WORD *)(361 * *(int16_t *)dword_1A11AC + (uint8_t*)colonies_192B18 + 12) << 7) >> 14,
                      2u,
                      players_197F98[*(char *)(dword_1A11AC + 12)].picture);
      sub_12B7E1((int16_t)(popupX_1A123A + 20), (int16_t)(30 * v3 + popupY_1A123C + 50), v8);
      v25 = *(int16_t *)(dword_1A11AC + 21);
      v9 = (char *)GetEString_CDF5C(20);
      sprintf(v30, v9, v25);
      ++v3;
      Print_1212B3(popupX_1A123A + 55, popupY_1A123C + 50 + v7, (int)v30);
    }
    v10 = 3;
    v34 = 30 * v3;
    while ( 1 )
    {
      if ( v10 < 2 )
      {
        v32 = 2 * v10;
        if ( *(int16_t *)(v32 + dword_1A11AC + 13) > 0 )
        {
          v33 = *(char *)(dword_1A11AC + 12);
          v11 = (_WORD *)GetJobIcon_BB723(v33, v10, players_197F98[v33].picture);
          v33 = (int16_t)(popupX_1A123A + 20);
          sub_12B7E1(v33, (int16_t)(v34 + popupY_1A123C + 50), v11);
          if ( language_199CAE == 4 )
          {
            v26 = *(int16_t *)(v32 + dword_1A11AC + 13);
            v19 = GetTroopTypeName_BB695(*(char *)(dword_1A11AC + 12), v10);
            sprintf(v30, "%s: %d", v19, v26);
          }
          else
          {
            v33 = *(char *)(dword_1A11AC + 12);
            v27 = GetTroopTypeName_BB695(v33, v10);
            v20 = *(int16_t *)(v32 + dword_1A11AC + 13);
            v18 = (char *)GetEString_CDF5C(14);
            sprintf(v30, v18, v20, (char *)(intptr_t)v27);
          }
          v12 = v34 + popupY_1A123C + 50;
          ++v3;
          v34 += 30;
          Print_1212B3(popupX_1A123A + 55, v12, (int)v30);
        }
      }
      if ( --v10 < 0 )
      {
        v13 = 0;
        if ( *(int16_t *)(dword_1A11AC + 5) > 0 )
        {
          v14 = (_WORD *)GetJobIcon_BB723(
                           *(char *)(dword_1A11AC + 2),
                           1,
                           players_197F98[*(char *)(dword_1A11AC + 2)].picture);
          sub_12B7E1((int16_t)(*(_WORD *)dword_1A1120 + popupX_1A123A - 40), (int16_t)(popupY_1A123C + 50), v14);
          v28 = GetTroopTypeName_BB695(*(char *)(dword_1A11AC + 2), 1);
          v21 = *(int16_t *)(dword_1A11AC + 5);
          v15 = (char *)GetEString_CDF5C(14);
          sprintf(v30, v15, v21, (char *)(intptr_t)v28);
          v13 = 1;
          PrintRight_1210B7(*(_WORD *)dword_1A1120 + popupX_1A123A - 45, popupY_1A123C + 50, (int)v30);
        }
        if ( *(int16_t *)(dword_1A11AC + 43) >= 0 )
        {
          sub_12B7E1(
            (int16_t)(*(_WORD *)dword_1A1120 + popupX_1A123A - 40),
            (int16_t)(30 * v13 + popupY_1A123C + 50),
            (_WORD *)dword_1A116C);
          if ( word_1A1230 && word_1A1230 != 2 )
          {
            v29 = *(int16_t *)(dword_1A11AC + 43);
            v16 = 18;
          }
          else
          {
            v29 = *(int16_t *)(dword_1A11AC + 43);
            v16 = 21;
          }
          v17 = (char *)GetEString_CDF5C(v16);
          sprintf(v30, v17, v29);
          PrintRight_1210B7(*(_WORD *)dword_1A1120 + popupX_1A123A - 45, 30 * v13 + popupY_1A123C + 50, (int)v30);
        }
        sub_C6CF7();
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC7EFD je epilog funkce */
      }
    }
  }
  RedrawStoredScreen_C7F84();
  Fill_128C32(
    (int16_t)(popupX_1A123A + 5),
    (int16_t)(popupY_1A123C + 5),
    (int16_t)(*(_WORD *)dword_1A1120 - 10),
    (int16_t)(*(_WORD *)(dword_1A1120 + 2) - 10),
    0);
  FlicDraw_12A478(popupX_1A123A, popupY_1A123C, dword_1A1120);
  FlicDrawCentered_C5CFF(
    (2 * popupX_1A123A + *(int16_t *)dword_1A1120) / 2,
    (*(int16_t *)(dword_1A1120 + 2) + 2 * popupY_1A123C) / 2,
    (int16_t *)dword_19285C);
  v0 = LoadColonyGraphic_BBA8E(13);
  RemapPicture_133C9C(v0, (int)v31);
  SetFontStyle_120BB5(3, (int)v31);
  if ( (uint16_t)word_1A1230 < 2u )
  {
    v22 = GetPlanetName_77B28((uint16_t)colonies_192B18[*(int16_t *)dword_1A11AC].planet);
    v1 = 458;
  }
  else
  {
    if ( word_1A1230 != 2 )
      goto LABEL_9;
    v22 = GetPlanetName_77B28((uint16_t)colonies_192B18[*(int16_t *)dword_1A11AC].planet);
    v1 = 337;
  }
  v2 = (char *)GetEString_CDF5C(v1);
  sprintf(v30, v2, v22);
LABEL_9:
  PrintCentered_1210FD((2 * popupX_1A123A + *(int16_t *)dword_1A1120) / 2, popupY_1A123C + 20, (int)v30);
  CopyOffToBack_124DEC();
  redrawBackground_182ACA = 0;
  goto LABEL_10;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19285C: using guessed type int dword_19285C;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 199CAE: using guessed type char language_199CAE;
// 1A1120: using guessed type int dword_1A1120;
// 1A116C: using guessed type int dword_1A116C;
// 1A1170: using guessed type int dword_1A1170;
// 1A1174: using guessed type int dword_1A1174;
// 1A11AC: using guessed type int dword_1A11AC;
// 1A1230: using guessed type int16_t word_1A1230;
// 1A123A: using guessed type int16_t popupX_1A123A;
// 1A123C: using guessed type int16_t popupY_1A123C;


//----- (000CB88C) --------------------------------------------------------
int SetBombardHelp_CB88C(int16_t *a1, int a2, _WORD *a3, _WORD *a4)
{
  int16_t v5; // cx
  int result; // eax
  int v7; // edx
  int16_t v8; // ax
  int v9; // eax
  int v10; // esi
  int v11; // edx
  int v12; // eax

  v5 = *a1;
  if ( *a1 == word_1A11D0 )
  {
    result = -1;
LABEL_3:
    *a3 = 1;
    return result;
  }
  if ( v5 == -word_1A11D0 )
  {
    v7 = GetEString_CDF5C(608);
    v8 = 386;
    goto LABEL_24;
  }
  if ( *a1 == word_1A11DC )
  {
    result = 3;
    goto LABEL_3;
  }
  if ( v5 == -word_1A11DC )
  {
    v7 = GetEString_CDF5C(609);
    v8 = 336;
    goto LABEL_24;
  }
  if ( *a1 == word_1A11DE )
  {
    byte_1831B6 = 1;
    result = 2;
    goto LABEL_3;
  }
  if ( v5 == -word_1A11DE )
  {
    v7 = GetEString_CDF5C(610);
    v8 = 205;
    goto LABEL_24;
  }
  if ( *a1 == word_1A11E0 )
  {
    result = 1;
    goto LABEL_3;
  }
  if ( v5 == -word_1A11E0 )
  {
    v7 = GetEString_CDF5C(611);
    v8 = 264;
    goto LABEL_24;
  }
  if ( *a1 == word_1A11E2 )
  {
    if ( sub_C613B(*(char *)(dword_1A11AC + 2), *(_WORD *)dword_1A11AC) )
    {
      result = 4;
      goto LABEL_3;
    }
    goto LABEL_38;
  }
  if ( v5 == -word_1A11E2 )
  {
    if ( !sub_C622A(*(char *)(dword_1A11AC + 2), *(_WORD *)dword_1A11AC) )
    {
      sub_C613B(*(char *)(dword_1A11AC + 2), *(_WORD *)dword_1A11AC);
      goto LABEL_38;
    }
    v7 = GetEString_CDF5C(612);
    v8 = 373;
LABEL_24:
    v9 = GetEString_CDF5C(v8);
    ShowTitledMessage_A5EB2(v9, v7);
LABEL_38:
    redrawBackground_182ACA = 1;
    goto LABEL_39;
  }
  if ( *a1 == word_1A11E4 )
  {
    redrawBackground_182ACA = 1;
    *a4 = 2;
  }
  else
  {
    if ( v5 == -word_1A11E4 )
    {
      v7 = GetEString_CDF5C(613);
      v8 = 276;
      goto LABEL_24;
    }
    if ( *a1 == word_1A11E6 )
    {
      redrawBackground_182ACA = 1;
      *a4 = 1;
    }
    else
    {
      v10 = -word_1A11E6;
      if ( v5 == v10 )
      {
        v7 = GetEString_CDF5C(614);
        v8 = 217;
        goto LABEL_24;
      }
      if ( *a1 == word_1A11E8 )
      {
        *a4 = 0;
        sub_119441();
        sub_117174(1);
        MarkTime_12C2A0();
        goto LABEL_38;
      }
      if ( v5 == v10 )
      {
        v11 = GetEString_CDF5C(615);
        v12 = GetEString_CDF5C(199);
        ShowTitledMessage_A5EB2(v12, v11);
        goto LABEL_38;
      }
    }
  }
LABEL_39:
  *a3 = 0;
  return 0;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B6: using guessed type char byte_1831B6;
// 1A11AC: using guessed type int dword_1A11AC;
// 1A11D0: using guessed type int16_t word_1A11D0;
// 1A11DC: using guessed type int16_t word_1A11DC;
// 1A11DE: using guessed type int16_t word_1A11DE;
// 1A11E0: using guessed type int16_t word_1A11E0;
// 1A11E2: using guessed type int16_t word_1A11E2;
// 1A11E4: using guessed type int16_t word_1A11E4;
// 1A11E6: using guessed type int16_t word_1A11E6;
// 1A11E8: using guessed type int16_t word_1A11E8;


//----- (000CBAD0) --------------------------------------------------------
/* wave 184: returns edx (loc_C97B7 mov eax, edx) = the SetBombardHelp_CB88C answer (CBD95 mov edx, eax) */
int OrbitalAttackScreen_CBAD0(int a1, int a2, int a3, int *a4)
{
  int v31; // edx - the answer
  int v4; // eax
  int v5; // ebx
  int v6; // eax
  int v7 = 0; // eax
  int v8; // eax
  int v9; // eax
  int64_t v10; // rax
  int16_t *v12; // eax
  int16_t v13; // ax
  char *v14; // eax
  int16_t v15; // [esp-Ch] [ebp-22Ch]
  int16_t v16; // [esp-8h] [ebp-228h]
  int16_t *v17; // [esp-8h] [ebp-228h]
  char v18; // [esp-4h] [ebp-224h]
  int v19; // [esp-4h] [ebp-224h]
  _BYTE v21[500]; // [esp+4h] [ebp-21Ch] BYREF
  _DWORD v22[2]; // [esp+1F8h] [ebp-28h] BYREF
  int v23; // [esp+200h] [ebp-20h] BYREF
  char *v24; // [esp+204h] [ebp-1Ch] BYREF
  int v25; // [esp+208h] [ebp-18h] BYREF
  int v26; // [esp+20Ch] [ebp-14h] BYREF
  int v27; // [esp+210h] [ebp-10h] BYREF
  int v28; // [esp+214h] [ebp-Ch] BYREF
  char v29; // [esp+218h] [ebp-8h]
  char v30; // [esp+21Ch] [ebp-4h]

  v26 = 0;
  v28 = 0;
  v25 = 0;
  word_1828CC = 0;
  word_1A1240 = -1;
  v22[0] = -1566465889;
  v22[1] = 0;
  LoadPalette_1205E6(0, 0, 255);
  ClearPaletteChanged_131922(0, 255);
  SetFontStyleShadow_120CCB(1, (int)v22);
  LoadOrbitalAttackGraphics_CAC18();
  sub_C6CA4();
  v4 = LoadColonyGraphic_BBA8E(13);
  RemapPicture_133C9C(v4, (int)v22);
  v5 = (uint8_t*)planets_1930D4;
  OpenStarPopup_C702E(
    planets_1930D4[colonies_192B18[*(int16_t *)dword_1A11AC].planet].star,
    (int16_t *)dword_1A1120);
  DeactivateAutoFunction_119281();
  v29 = 0;
  AssignAutoFunction_1191CA((int)DrawOrbitalAttackScreen_CB23C, 1);
  PushInputContext_C6E7E();
  v30 = 0;
  sub_CADC8(a2, &v25);
  DrawOrbitalAttackScreen_CB23C();
  TogglePagesWithAudio_1077D(0, 0, 0, 0);
  sub_124C08();
  if ( a2 == 2 )
  {
    v29 = 1;
  }
  else if ( a2 == 1 )
  {
    a4 = (int *)(intptr_t)*(uint32_t *)(dword_1A11AC + 27);
    LOWORD(v7) = *(_WORD *)((char *)a4 + 3);
    v23 = v7;
    LOWORD(v7) = *((_WORD *)a4 + 3);
    v27 = v7;
    v5 = 49;
    *((_WORD *)a4 + 4) = 0;
    *((_WORD *)a4 + 5) = 0;
    *((_WORD *)a4 + 6) = 0;
    memset((char *)a4 + 14, 0, 49);
    *(_WORD *)((char *)a4 + 63) = 0;
    *((_BYTE *)a4 + 65) = 0;
    *((_BYTE *)a4 + 66) = 0;
  }
  SetRandomSeed_124820(*(_DWORD *)(dword_1A11AC + 39));
  word_1A1230 = a2;
  while ( 1 )
  {
    redrawBackground_182ACA = 1;
    if ( inputContextDepth_1831C2 > 0 )
      RestoreInputContext_10FEC1((int)&unk_1A11F8 + 18 * --inputContextDepth_1831C2);
    PushInputContext_C6E7E();
    sub_CADC8(a2, &v25);
    v26 = GetInput_1171AB(0, (int)&v25, v5, (int)a4);
    v24 = GetHoverField_114177();
    if ( a2 == 2 )
    {
      if ( *(int16_t *)(dword_1A11AC + 21) <= 0 )
        v30 = 1;
      do
      {
        if ( *(_BYTE *)(*(_DWORD *)(dword_1A11AC + 31) + 22) < 4u
          && *(_BYTE *)(*(_DWORD *)(dword_1A11AC + 35) + 22) < 4u
          && v29 )
        {
          if ( !(word_1828CC % 10) || v30 )
          {
            sub_EC4FE((uint8_t *)(intptr_t)*(uint32_t *)(dword_1A11AC + 31), (uint8_t *)(intptr_t)*(uint32_t *)(dword_1A11AC + 35));
            v18 = *(_BYTE *)(dword_1A11AC + 11);
            v16 = *(_WORD *)(dword_1A11AC + 43);
            v15 = *(_WORD *)dword_1A11AC;
            v9 = GetRandomSeed_12484C();
            sub_CA6FB(
              (int16_t *)dword_1A11AC,
              (_BYTE *)(intptr_t)*(uint32_t *)(dword_1A11AC + 31),
              (_BYTE *)(intptr_t)*(uint32_t *)(dword_1A11AC + 35),
              v9,
              v15,
              v16,
              v18);
            redrawBackground_182ACA = 1;
          }
        }
        else
        {
          if ( !v29 )
            v29 = 1;
          if ( (_WORD)v26 && !v30 )
          {
            v30 = 1;
            v26 = 0;
          }
        }
      }
      while ( v30
           && *(_BYTE *)(*(_DWORD *)(dword_1A11AC + 31) + 22) < 4u
           && *(_BYTE *)(*(_DWORD *)(dword_1A11AC + 35) + 22) < 4u );
    }
    else if ( a2 == 1 )
    {
      sub_CA85C(*(_DWORD *)(dword_1A11AC + 27), &v25, (int16_t *)&v23, (int16_t *)&v27);
    }
    a4 = &v25;
    v5 = (int)&v28;
    v31 = SetBombardHelp_CB88C((int16_t *)&v26, (int)&v24, &v28, &v25);
    HIDWORD(v10) = v31;
    DrawOrbitalAttackScreen_CB23C();
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    if ( a2 == 2 )
    {
      a4 = (int *)(intptr_t)*(uint32_t *)(dword_1A11AC + 31);
      if ( *((_BYTE *)a4 + 22) >= 4u || *(_BYTE *)(*(_DWORD *)(dword_1A11AC + 35) + 22) >= 4u )
      {
        a4 = (int *)dword_1A11AC;
        v12 = (int16_t *)(intptr_t)*(uint32_t *)(dword_1A11AC + 31);
        v19 = 3753 * *v12 + (uint8_t*)players_197F98 + 21;
        if ( *((_BYTE *)v12 + 22) >= 4u )
        {
          v5 = 361 * *(int16_t *)dword_1A11AC;
          v17 = GetPlanetName_77B28(*(_WORD *)(v5 + (uint8_t*)colonies_192B18 + 2));
          v13 = 60;
        }
        else
        {
          v5 = (uint8_t*)colonies_192B18;
          v17 = GetPlanetName_77B28((uint16_t)colonies_192B18[*(int16_t *)dword_1A11AC].planet);
          v13 = 63;
        }
        v14 = (char *)GetEString_CDF5C(v13);
        v10 = sprintf(v21, v14, v17, v19);
        sub_C5B5F((int)v21);
        redrawBackground_182ACA = 1;
        v28 = 1;
      }
    }
    ++word_1828CC;
    LODWORD(v10) = ReleaseTime_12C2C6(1);
    if ( (_WORD)v28 )
    {
      PopInputContext_C7283(v10, SHIDWORD(v10));
      sub_C6CA4();
      StopAllSoundFx_112816();
      if ( (int16_t)v31 == 3 )   /* CBEA7 cmp dx, 3 */
        FadeOut_C5BB9();
      return v31;
    }
  }
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1828CC: using guessed type int16_t word_1828CC;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831C2: using guessed type int16_t inputContextDepth_1831C2;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1A1120: using guessed type int dword_1A1120;
// 1A11AC: using guessed type int dword_1A11AC;
// 1A1230: using guessed type int16_t word_1A1230;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000CBEBB) --------------------------------------------------------
_DWORD *sub_CBEBB()
{
  _DWORD *result; // eax

  MarkBlock_1112EC(mainPool_192ED4, 62);
  dword_1A1180 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 62, mainPool_192ED4);
  dword_1A1184 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 63, mainPool_192ED4);
  dword_1A1188 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 64, mainPool_192ED4);
  dword_1A118C = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 65, mainPool_192ED4);
  dword_1A1190 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 66, mainPool_192ED4);
  dword_1A1194 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 67, mainPool_192ED4);
  dword_1A11A0 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 68, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aMainpupsLbx, 69, mainPool_192ED4);
  dword_1A11A4 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1180: using guessed type int dword_1A1180;
// 1A1184: using guessed type int dword_1A1184;
// 1A1188: using guessed type int dword_1A1188;
// 1A118C: using guessed type int dword_1A118C;
// 1A1190: using guessed type int dword_1A1190;
// 1A1194: using guessed type int dword_1A1194;
// 1A11A0: using guessed type int dword_1A11A0;
// 1A11A4: using guessed type int dword_1A11A4;


//----- (000CBFB5) --------------------------------------------------------
int AddTaxRateButtons_CBFB5()
{
  _WORD *v0; // ecx
  int v1; // eax
  _WORD *v2; // ecx
  int v3; // eax
  _WORD *v4; // ecx
  int v5; // eax
  _WORD *v6; // ecx
  int v7; // eax
  _WORD *v8; // ecx
  int v9; // eax
  _WORD *v10; // ecx
  int v11; // eax
  _WORD *v12; // ecx
  int v13; // eax
  int result; // eax
  _BYTE *v15; // [esp-10h] [ebp-14h]
  _BYTE *v16; // [esp-10h] [ebp-14h]
  _BYTE *v17; // [esp-10h] [ebp-14h]
  _BYTE *v18; // [esp-10h] [ebp-14h]
  _BYTE *v19; // [esp-10h] [ebp-14h]
  _BYTE *v20; // [esp-10h] [ebp-14h]
  _BYTE *v21; // [esp-10h] [ebp-14h]

  v15 = (_BYTE *)GetEString_CDF5C(135);
  v0 = (_WORD *)dword_1A11A0;
  v1 = GetEString_CDF5C(12);
  word_1A11F6 = (uint16_t)AddButtonField_1151B0(237, 254, v1, v0, v15, 40);
  v16 = (_BYTE *)GetEString_CDF5C(142);
  v2 = (_WORD *)dword_1A1180;
  v3 = GetEString_CDF5C(12);
  word_1A11EA = AddMultiButtonField_115383(147, 198, v3, v2, (int)&taxRateChoice_1A122E, 0, v16, 41);
  v17 = (_BYTE *)GetEString_CDF5C(147);
  v4 = (_WORD *)dword_1A1184;
  v5 = GetEString_CDF5C(12);
  word_1A11EC = AddMultiButtonField_115383(193, 198, v5, v4, (int)&taxRateChoice_1A122E, 10, v17, 41);
  v18 = (_BYTE *)GetEString_CDF5C(149);
  v6 = (_WORD *)dword_1A1188;
  v7 = GetEString_CDF5C(12);
  word_1A11EE = AddMultiButtonField_115383(234, 198, v7, v6, (int)&taxRateChoice_1A122E, 20, v18, 41);
  v19 = (_BYTE *)GetEString_CDF5C(151);
  v8 = (_WORD *)dword_1A118C;
  v9 = GetEString_CDF5C(12);
  word_1A11F0 = AddMultiButtonField_115383(275, 198, v9, v8, (int)&taxRateChoice_1A122E, 30, v19, 41);
  v20 = (_BYTE *)GetEString_CDF5C(153);
  v10 = (_WORD *)dword_1A1190;
  v11 = GetEString_CDF5C(12);
  word_1A11F2 = AddMultiButtonField_115383(316, 198, v11, v10, (int)&taxRateChoice_1A122E, 40, v20, 41);
  v21 = (_BYTE *)GetEString_CDF5C(155);
  v12 = (_WORD *)dword_1A1194;
  v13 = GetEString_CDF5C(12);
  result = AddMultiButtonField_115383(357, 198, v13, v12, (int)&taxRateChoice_1A122E, 50, v21, 41);
  word_1A11F4 = result;
  return result;
}
// 1A1180: using guessed type int dword_1A1180;
// 1A1184: using guessed type int dword_1A1184;
// 1A1188: using guessed type int dword_1A1188;
// 1A118C: using guessed type int dword_1A118C;
// 1A1190: using guessed type int dword_1A1190;
// 1A1194: using guessed type int dword_1A1194;
// 1A11A0: using guessed type int dword_1A11A0;
// 1A11EA: using guessed type int16_t word_1A11EA;
// 1A11EC: using guessed type int16_t word_1A11EC;
// 1A11EE: using guessed type int16_t word_1A11EE;
// 1A11F0: using guessed type int16_t word_1A11F0;
// 1A11F2: using guessed type int16_t word_1A11F2;
// 1A11F4: using guessed type int16_t word_1A11F4;
// 1A11F6: using guessed type int16_t word_1A11F6;
// 1A122E: using guessed type int16_t taxRateChoice_1A122E;


//----- (000CC152) --------------------------------------------------------
void *DrawTaxRatePopup_CC152()
{
  void *result; // eax

  if ( redrawBackground_182ACA || word_19994C )
  {
    byte_199F28 = 1;
    RedrawStoredScreen_C7F84();
    redrawBackground_182ACA = 1;
    FlicDraw_12A478(0, 0, dword_1A11A4);
    result = CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19994C: using guessed type int16_t word_19994C;
// 199F28: using guessed type char byte_199F28;
// 1A11A4: using guessed type int dword_1A11A4;


//----- (000CC198) --------------------------------------------------------
int sub_CC198(int result, _WORD *a2, int a3)
{
  int v3; // eax
  int v4; // ebx

  if ( *(_WORD *)result == word_1A11F6 )
  {
    v3 = 3753 * currentPlayer_19999C;
    *a2 = 1;
    result = (uint8_t*)players_197F98 + v3;
    *(_BYTE *)(result + 49) = taxRateChoice_1A122E;
  }
  else if ( *(_WORD *)result )
  {
    v4 = currentPlayer_19999C;
    players_197F98[currentPlayer_19999C].taxRate = taxRateChoice_1A122E;
    result = UpdatePlayerColonies_E2D72(v4, a3);
    redrawBackground_182ACA = 1;
  }
  if ( word_19994C )
    redrawBackground_182ACA = 1;
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1A11F6: using guessed type int16_t word_1A11F6;
// 1A122E: using guessed type int16_t taxRateChoice_1A122E;


//----- (000CC20B) --------------------------------------------------------
void TaxRatePopup_CC20B(int a1, int a2, int *a3, int a4)
{
  int v4; // edx
  void *v5; // eax
  int v6; // eax
  int v7; // eax
  void *v8; // eax
  _DWORD v9[2]; // [esp+0h] [ebp-14h] BYREF
  char *v10; // [esp+8h] [ebp-Ch] BYREF
  int v11; // [esp+Ch] [ebp-8h] BYREF
  int v12; // [esp+10h] [ebp-4h] BYREF

  v12 = 0;
  v11 = 0;
  v9[0] = -1566465889;
  v9[1] = 0;
  taxRateChoice_1A122E = players_197F98[currentPlayer_19999C].taxRate;
  word_1A1240 = -1;
  SetFontStyleShadow_120CCB(1, (int)v9);
  sub_CBEBB();
  OpenStarPopup_C702E(-1, (int16_t *)dword_1A11A4);
  sub_CDBEE();
  DeactivateAutoFunction_119281();
  v4 = 1;
  AssignAutoFunction_1191CA((int)DrawTaxRatePopup_CC152, 1);
  PushInputContext_C6E7E();
  v5 = (void *)AddTaxRateButtons_CBFB5();
  if ( redrawBackground_182ACA || word_19994C )
  {
    byte_199F28 = 1;
    RedrawStoredScreen_C7F84();
    v4 = 0;
    a3 = (int *)dword_1A11A4;
    redrawBackground_182ACA = 1;
    FlicDraw_12A478(0, 0, dword_1A11A4);
    v5 = CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  TogglePagesWithAudio_1077D((int)v5, v4, (int)a3, (int16_t *)&v10);
  sub_124C9B();
  do
  {
    v7 = GetInput_1171AB(0, v4, (int)a3, a4);
    a3 = &v11;
    v4 = (int)&v10;
    v12 = v7;
    v10 = GetHoverField_114177();
    v8 = (void *)sub_CC198((int)&v12, &v11, (int)&v10);
    if ( redrawBackground_182ACA || word_19994C )
    {
      byte_199F28 = 1;
      RedrawStoredScreen_C7F84();
      v4 = 0;
      a3 = (int *)dword_1A11A4;
      redrawBackground_182ACA = 1;
      FlicDraw_12A478(0, 0, dword_1A11A4);
      v8 = CopyOffToBack_124DEC();
      redrawBackground_182ACA = 0;
    }
    v6 = TogglePagesWithAudio_1077D((int)v8, v4, (int)a3, (int16_t *)&v10);
  }
  while ( !(_WORD)v11 );
  PopInputContext_C7283(0, v4);
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F28: using guessed type char byte_199F28;
// 1A11A4: using guessed type int dword_1A11A4;
// 1A122E: using guessed type int16_t taxRateChoice_1A122E;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000CC359) --------------------------------------------------------
int sub_CC359()
{
  MarkBlock_1112EC(mainPool_192ED4, 70);
  dword_1A1124 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 70, mainPool_192ED4);
  dword_1A11A0 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 71, mainPool_192ED4);
  dword_1A11A8 = (int)LbxReloadNext_126B42((int)aMainpupsLbx, 72, mainPool_192ED4);
  return LoadStarPictures_BB91D();
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1124: using guessed type int dword_1A1124;
// 1A11A0: using guessed type int dword_1A11A0;
// 1A11A8: using guessed type int dword_1A11A8;


//----- (000CC3DB) --------------------------------------------------------
int16_t sub_CC3DB()
{
  _WORD *v0; // ecx
  int v1; // eax
  _WORD *v2; // ecx
  int v3; // eax
  _BYTE *v5; // [esp-10h] [ebp-14h]
  _BYTE *v6; // [esp-10h] [ebp-14h]

  v5 = (_BYTE *)GetEString_CDF5C(135);
  v0 = (_WORD *)dword_1A1124;
  v1 = GetEString_CDF5C(12);
  word_1A11C8 = (uint16_t)AddButtonField_1151B0(186, 313, v1, v0, v5, 40);
  if ( word_1831CC )
  {
    word_1A11F6 = -1000;
  }
  else
  {
    v6 = (_BYTE *)GetEString_CDF5C(561);
    v2 = (_WORD *)dword_1A11A0;
    v3 = GetEString_CDF5C(12);
    word_1A11F6 = (uint16_t)AddButtonField_1151B0(381, 313, v3, v2, v6, 40);
  }
  return sub_9023B(302, 156, 148, 94, 0, 0, 0, 0, 0, word_19F9EA, (int)word_190178, &word_19997A);
}
// 1831CC: using guessed type int16_t word_1831CC;
// 190178: using guessed type int16_t word_190178[72];
// 19997A: using guessed type int16_t word_19997A;
// 19F9EA: using guessed type int16_t word_19F9EA[2];
// 1A1124: using guessed type int dword_1A1124;
// 1A11A0: using guessed type int dword_1A11A0;
// 1A11C8: using guessed type int16_t word_1A11C8;
// 1A11F6: using guessed type int16_t word_1A11F6;


//----- (000CC491) --------------------------------------------------------
int DrawChooseMonsterAttackStar_CC491( int a1)
{
  char *v1; // eax
  int16_t v2; // ax
  char *v3; // eax
  int result; // eax
  int v5; // [esp-8h] [ebp-134h]
  int v6; // [esp-4h] [ebp-130h]
  int v7; // [esp-4h] [ebp-130h]
  _BYTE v8[300]; // [esp+0h] [ebp-12Ch] BYREF

  if ( word_1831D0 != word_1831CE )
  {
    redrawBackground_182ACA = 1;
    word_1831D0 = word_1831CE;
  }
  if ( redrawBackground_182ACA || word_19994C )
  {
    byte_199F28 = 1;
    RedrawStoredScreen_C7F84();
    redrawBackground_182ACA = 1;
    FlicDraw_12A478(0, 0, dword_1A11A8);
    LoadColonyGraphic_BBA8E(12);
    LoadColonyGraphic_BBA8E(11);
    DrawGalaxyMinimap_90C4F(156, 302, a1, 148, 94, 0, 0, 0, 0, 0, 0, 11);   /* wave 184: CC517 eax = 0Bh */
    if ( word_1831CC == 1 )
    {
      v6 = 3753 * word_1831B0 + (uint8_t*)players_197F98 + 1;
      v1 = (char *)GetEString_CDF5C(464);
      sprintf(v8, v1, (char *)(intptr_t)v6);
    }
    else
    {
      v7 = ((uint8_t*)stars_19306C) + 113 * word_1831AC;
      v5 = (uint8_t*)players_197F98 + 3753 * word_1831B0 + 1;
      if ( word_1831CC == 2 )
        v2 = 583;
      else
        v2 = 555;
      v3 = (char *)GetEString_CDF5C(v2);
      sprintf(v8, v3, 500, v5, v7);
    }
    /* vlna 121: asm 0xCC5F2 - eax=0BCh, edx=10Fh, ebx=106h, ecx=23h */
    sub_10323B(188, 271, 262, 35, (int)v8, 2);
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  result = word_1831CE;
  if ( word_1831CE != -1 )
    return PrintCentered_1210FD(376, 254, 113 * word_1831CE + ((uint8_t*)stars_19306C));
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831AC: using guessed type int16_t word_1831AC;
// 1831B0: using guessed type int16_t word_1831B0;
// 1831CC: using guessed type int16_t word_1831CC;
// 1831CE: using guessed type int16_t word_1831CE;
// 1831D0: using guessed type int16_t word_1831D0;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 199F28: using guessed type char byte_199F28;
// 1A11A8: using guessed type int dword_1A11A8;


//----- (000CC64B) --------------------------------------------------------
int ValidateMonsterAttackStar_CC64B(int16_t *a1, int16_t *a2, _WORD *a3, int a4)
{
  int16_t v5; // bx
  int result; // eax
  int16_t v7; // ax
  int v8; // eax
  int v9; // [esp+0h] [ebp-Ch] BYREF
  int v10; // [esp+4h] [ebp-8h] BYREF
  int v11; // [esp+8h] [ebp-4h]

  v11 = a4;
  v5 = *a1;
  word_1831CE = -1;
  if ( v5 == word_1A11C8 )
  {
    result = -1;
    *a3 = 1;
    return result;
  }
  if ( v5 == word_1A11F6 )
  {
    if ( players_197F98[word_1831B0].bc < 500 )
      word_1831CC = 2;
    else
      word_1831CC = 1;
    redrawBackground_182ACA = 1;
  }
  else
  {
    if ( word_1831CC == 1 )
    {
      v7 = sub_890EF(*a2, v5, (int16_t *)&v9, (int16_t *)&v10);
      if ( v7 == 4 )
      {
        word_1831CE = v9;
      }
      else if ( !v7 )
      {
        if ( (_WORD)v10 != (_WORD)v11 )
        {
          *a3 = 1;
          return v10;
        }
        v8 = GetEString_CDF5C(576);
        sub_C5B5F(v8);
        redrawBackground_182ACA = 1;
      }
    }
    if ( word_19994C )
      redrawBackground_182ACA = 1;
  }
  return 0;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831B0: using guessed type int16_t word_1831B0;
// 1831CC: using guessed type int16_t word_1831CC;
// 1831CE: using guessed type int16_t word_1831CE;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 1A11C8: using guessed type int16_t word_1A11C8;
// 1A11F6: using guessed type int16_t word_1A11F6;


//----- (000CC735) --------------------------------------------------------
int ChooseMonsterAttackStar_CC735( int a1, int a2, int *a3, int a4)
{
  int v4; // edx
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  _DWORD v10[2]; // [esp+4h] [ebp-14h] BYREF
  int v11; // [esp+Ch] [ebp-Ch] BYREF
  char *v12; // [esp+10h] [ebp-8h] BYREF
  int v13; // [esp+14h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* edx spilled to var_18 (word ptr): read as a word */
  v13 = 0;
  v11 = 0;
  word_1831CC = 0;
  word_1A1240 = -1;
  word_1831B0 = a1;
  v10[0] = -1566465889;
  v10[1] = 0;
  SetFontStyleShadow_120CCB(1, (int)v10);
  sub_CC359();
  OpenStarPopup_C702E(a2, (int16_t *)dword_1A11A8);
  DeactivateAutoFunction_119281();
  v4 = 1;
  AssignAutoFunction_1191CA((int)DrawChooseMonsterAttackStar_CC491, 1);
  sub_CDC03();
  PushInputContext_C6E7E();
  sub_BF52F();
  sub_CC3DB();
  v5 = DrawChooseMonsterAttackStar_CC491((int16_t)PushInputContext_C6E7E);
  TogglePagesWithAudio_1077D(v5, 1, (int)a3, (int16_t *)&v11);
  sub_124C9B();
  do
  {
    v7 = GetInput_1171AB(0, v4, (int)a3, a4);
    a4 = a2;
    a3 = &v11;
    v13 = v7;
    v12 = GetHoverField_114177();
    v4 = ValidateMonsterAttackStar_CC64B((int16_t *)&v13, (int16_t *)&v12, &v11, a2);
    v8 = DrawChooseMonsterAttackStar_CC491((int16_t)PushInputContext_C6E7E);
    v6 = TogglePagesWithAudio_1077D(v8, v4, (int)&v11, (int16_t *)&v11);
  }
  while ( !(_WORD)v11 );
  PopInputContext_C7283(0, v4);
  DeactivateHelpList_1196F7();
  word_1831B0 = -1;
  word_1831AC = -1;
  return v4;   /* wave 181: tail loc_C97B7 `mov     eax, edx` */
}
// 1831AC: using guessed type int16_t word_1831AC;
// 1831B0: using guessed type int16_t word_1831B0;
// 1831CC: using guessed type int16_t word_1831CC;
// 1A11A8: using guessed type int dword_1A11A8;
// 1A1240: using guessed type int16_t word_1A1240;


//----- (000CC81C) --------------------------------------------------------
int DrawNewGameScreen_CC81C()
{
  int64_t v0; // rax
  int16_t v1; // dx
  int v2; // ebx
  int64_t v3; // rax
  char *v4; // eax
  int result; // eax

  dword_1A12EC[0] = GetEString_CDF5C(545);
  dword_1A12F0 = GetEString_CDF5C(280);
  dword_1A12F4 = GetEString_CDF5C(190);
  dword_1A12F8 = GetEString_CDF5C(318);
  dword_1A12FC[0] = GetEString_CDF5C(328);
  WORD2(v0) = 0;
  dword_1A124C[0] = GetEString_CDF5C(480);
  if ( language_199CAE == 4 )
  {
    v0 = sprintf(&unk_1A12A8, aPiccola);
    dword_1A124C[0] = (int)&unk_1A12A8;
  }
  v1 = WORD2(v0) + 1;
  v2 = GetEString_CDF5C(371);
  LODWORD(v3) = v1;
  WORD2(v3) = v1 + 1;
  dword_1A124C[(_DWORD)v3] = v2;
  if ( language_199CAE == 2 )
  {
    v4 = (char *)GetEString_CDF5C(371);
    v3 = sprintf(&unk_1A12A8, "%sen", v4);
    LODWORD(v3) = SWORD2(v3);
LABEL_7:
    dword_1A124C[(_DWORD)v3] = (int)&unk_1A12A8;
    goto LABEL_8;
  }
  if ( language_199CAE == 4 )
  {
    v3 = sprintf(&unk_1A12A8, aMedia);
    LODWORD(v3) = SWORD2(v3);
    goto LABEL_7;
  }
LABEL_8:
  dword_1A124C[SWORD2(v3)] = GetEString_CDF5C(360);
  dword_1A124C[(int16_t)(WORD2(v3) + 1)] = GetEString_CDF5C(323);
  dword_1A1274[0] = GetEString_CDF5C(377);
  dword_1A1278 = GetEString_CDF5C(190);
  dword_1A127C = GetEString_CDF5C(402);
  dword_1A1244 = GetEString_CDF5C(503);
  dword_1A1248 = GetEString_CDF5C(496);
  dword_1A128C[0] = GetEString_CDF5C(148);
  dword_1A1290 = GetEString_CDF5C(150);
  dword_1A1294 = GetEString_CDF5C(152);
  dword_1A1298 = GetEString_CDF5C(154);
  dword_1A129C = GetEString_CDF5C(156);
  dword_1A12A0 = GetEString_CDF5C(157);
  dword_1A12A4 = GetEString_CDF5C(158);
  dword_1A1280[0] = GetEString_CDF5C(429);
  dword_1A1284 = GetEString_CDF5C(190);
  result = GetEString_CDF5C(169);
  dword_1A1288 = result;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199CAE: using guessed type char language_199CAE;
// 1A1244: using guessed type int dword_1A1244;
// 1A1248: using guessed type int dword_1A1248;
// 1A124C: using guessed type int dword_1A124C[4];
// 1A1274: using guessed type int dword_1A1274;
// 1A1278: using guessed type int dword_1A1278;
// 1A127C: using guessed type int dword_1A127C;
// 1A1280: using guessed type int dword_1A1280;
// 1A1284: using guessed type int dword_1A1284;
// 1A1288: using guessed type int dword_1A1288;
// 1A128C: using guessed type int dword_1A128C;
// 1A1290: using guessed type int dword_1A1290;
// 1A1294: using guessed type int dword_1A1294;
// 1A1298: using guessed type int dword_1A1298;
// 1A129C: using guessed type int dword_1A129C;
// 1A12A0: using guessed type int dword_1A12A0;
// 1A12A4: using guessed type int dword_1A12A4;
// 1A12EC: using guessed type int dword_1A12EC;
// 1A12F0: using guessed type int dword_1A12F0;
// 1A12F4: using guessed type int dword_1A12F4;
// 1A12F8: using guessed type int dword_1A12F8;
// 1A12FC: using guessed type int dword_1A12FC;


//----- (000CCA1C) --------------------------------------------------------
int NewGameScreen_CCA1C()
{
  int v0; // ebx
  int v1; // ecx
  int v2; // edi
  int v3; // ebx
  int v4; // edx
  _DWORD *v5; // eax
  int v6; // esi
  int v7; // ecx
  int v8; // edi
  int v9; // edx
  int v10; // ebx
  _DWORD *v11; // eax
  int v12; // esi
  int v13; // ecx
  int v14; // edi
  int v15; // edx
  int v16; // ebx
  _DWORD *v17; // eax
  int v18; // esi
  int v19; // ecx
  int v20; // edi
  int v21; // edx
  int v22; // ebx
  _DWORD *v23; // eax
  int v24; // esi
  int v25; // ecx
  int v26; // edi
  int v27; // edx
  int v28; // ebx
  _DWORD *v29; // eax
  int16_t v30; // si
  _DWORD *v31; // eax
  int v32; // ebx
  int v33; // edx
  int v35; // [esp+0h] [ebp-10h]
  int v36; // [esp+4h] [ebp-Ch]
  int v37; // [esp+8h] [ebp-8h]
  int v38; // [esp+Ch] [ebp-4h]

  v0 = mainPool_192ED4;
  v1 = 0;
  v2 = 0;
  dword_1A1354 = (int)LbxReload_126AFD((int)aRaceoptLbx_3, 0, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_1A1354, 0, v0, 0);
  do
  {
    v3 = mainPool_192ED4;
    ++v2;
    v4 = (int16_t)++v1;
    v5 = LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)v1, mainPool_192ED4);
    dword_1A132C[v2] = (int)v5;
  }
  while ( v1 < 3 );
  v6 = v1 + 1;
  v7 = 0;
  ServiceAudioTick_FE8BE((int)v5, v4, v3, (int16_t *)(v2 * 4));
  v8 = 0;
  v38 = v6;
  do
  {
    v9 = (int16_t)v38;
    v10 = mainPool_192ED4;
    v11 = LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)v38, mainPool_192ED4);
    ++v8;
    ++v7;
    ++v38;
    dword_1A12D4[v8] = (int)v11;
  }
  while ( v7 < 5 );
  v12 = v7 + v6;
  v13 = 0;
  ServiceAudioTick_FE8BE((int)v11, v9, v10, (int16_t *)(v8 * 4));
  v14 = 0;
  v37 = v12;
  do
  {
    v15 = (int16_t)v37;
    v16 = mainPool_192ED4;
    v17 = LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)v37, mainPool_192ED4);
    ++v14;
    ++v13;
    ++v37;
    if ( g_orion150 )   /* 1.50 CCAD4: array moved to ecode 1E169C */
      ((int *)Hook150_Ecode(0x1E169C))[v14] = (int)v17;
    else
    dword_1A1260[v14] = (int)v17;
  }
  while ( v13 < (g_orion150 ? 5 : 4) );   /* 1.50 CCADC: 5 */
  v18 = v13 + v12;
  v19 = 0;
  ServiceAudioTick_FE8BE((int)v17, v15, v16, (int16_t *)(v14 * 4));
  v20 = 0;
  v36 = v18;
  do
  {
    v21 = (int16_t)v36;
    v22 = mainPool_192ED4;
    v23 = LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)v36, mainPool_192ED4);
    ++v20;
    ++v19;
    ++v36;
    if ( g_orion150 )   /* 1.50 CCB0C: array moved to ecode 1E167C */
      ((int *)Hook150_Ecode(0x1E167C))[v20] = (int)v23;
    else
    dword_1A1310[v20] = (int)v23;
  }
  while ( v19 < (g_orion150 ? 8 : 7) );   /* 1.50 CCB14: 8 */
  v24 = v19 + v18;
  v25 = 0;
  ServiceAudioTick_FE8BE((int)v23, v21, v22, (int16_t *)(v20 * 4));
  v26 = 0;
  v35 = v24;
  do
  {
    v27 = (int16_t)v35;
    v28 = mainPool_192ED4;
    v29 = LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)v35, mainPool_192ED4);
    ++v26;
    ++v25;
    ++v35;
    if ( g_orion150 )   /* 1.50 CCB44: array moved to ecode 1E16B0 */
      ((int *)Hook150_Ecode(0x1E16B0))[v26] = (int)v29;
    else
    dword_1A12FC[v26] = (int)v29;
  }
  while ( v25 < (g_orion150 ? 4 : 3) );   /* 1.50 CCB4C: 4 */
  ServiceAudioTick_FE8BE((int)v29, v27, v28, (int16_t *)(v26 * 4));
  v30 = v25 + v24;
  dword_1A12C0 = (int)LbxReloadNext_126B42((int)aNewgameLbx, v30, mainPool_192ED4);
  dword_1A12BC = (int)LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)(v30 + 1), mainPool_192ED4);
  dword_1A12C4 = (int)LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)(v30 + 2), mainPool_192ED4);
  dword_1A12C8 = (int)LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)(v30 + 3), mainPool_192ED4);
  dword_1A12CC = (int)LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)(v30 + 4), mainPool_192ED4);
  v31 = LbxReloadNext_126B42((int)aNewgameLbx, (int16_t)(v30 + 5), mainPool_192ED4);
  v32 = mainPool_192ED4;
  dword_1A12D4[0] = (int)v31;
  v33 = (int16_t)(v30 + 6);
  dword_1A12D0 = (int)LbxReloadNext_126B42((int)aNewgameLbx, v33, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_1A12D0, v33, v32, (int16_t *)(v26 * 4));
  return DrawNewGameScreen_CC81C();
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1A1260: using guessed type int dword_1A1260[];
// 1A12BC: using guessed type int dword_1A12BC;
// 1A12C0: using guessed type int dword_1A12C0;
// 1A12C4: using guessed type int dword_1A12C4;
// 1A12C8: using guessed type int dword_1A12C8;
// 1A12CC: using guessed type int dword_1A12CC;
// 1A12D0: using guessed type int dword_1A12D0;
// 1A12D4: using guessed type int dword_1A12D4[];
// 1A12FC: using guessed type int dword_1A12FC[];
// 1A1310: using guessed type int dword_1A1310[];
// 1A132C: using guessed type int dword_1A132C[];
// 1A1354: using guessed type int dword_1A1354;


//----- (000CCC3D) --------------------------------------------------------
void sub_CCC3D(int a1)
{
  int16_t v1; // cx
  int16_t v2; // si
  int16_t i; // [esp+4h] [ebp-8h]
  int16_t v4; // [esp+8h] [ebp-4h]

  v1 = 0;
  for ( i = 0; ; i += 155 )
  {
    v2 = 0;
    v4 = 0;
    do
    {
      if ( v2 != 1 || v1 <= 1 )
      {
        if ( v1 || v2 )
        {
          if ( v1 != 1 || v2 )
          {
            if ( v1 != 2 || v2 )
            {
              if ( v1 || v2 != 1 )
              {
                if ( v1 == 1 && v2 == 1 )
                  a1 = g_orion150 ? ((int *)Hook150_Ecode(0x1E16B4))[word_1A1360]   /* 1.50 CCCE5 */
                                  : dword_1A1300[word_1A1360];
              }
              else
              {
                a1 = g_orion150 ? ((int *)Hook150_Ecode(0x1E1680))[word_1A1366]   /* 1.50 CCCCA */
                                : dword_1A1314[word_1A1366];
              }
            }
            else
            {
              a1 = dword_1A1330[word_1A1358];
            }
          }
          else
          {
            a1 = g_orion150 ? ((int *)Hook150_Ecode(0x1E16A0))[word_1A135E]   /* 1.50 CCC94 */
                            : dword_1A1264[word_1A135E];
          }
        }
        else
        {
          a1 = dword_1A12D8[word_1A1362];
        }
        FlicDraw_12A478(i + word_1831D4 + 121, v4 + word_1831D6 + 119, a1);
      }
      ++v2;
      v4 += 140;
    }
    while ( v2 < 2 );
    // vlna 58: `JUMPOUT(0xCCC36)` je NO-OP, takze vnejsi smycka nikdy
    // neskoncila - `i` rostlo dal a sprity se kreslily na x = 911, 1066,
    // 1221, ... (zmereno). locret_CCC36 je pritom jen epilog
    // (`leave; pop edi/esi/edx/ecx/ebx; retn`), tedy navrat.
    if ( ++v1 >= 3 )
      return;
  }
}
// 1831D4: using guessed type int16_t word_1831D4;
// 1831D6: using guessed type int16_t word_1831D6;
// 1A1264: using guessed type int dword_1A1264[4];
// 1A12D8: using guessed type int dword_1A12D8[5];
// 1A1300: using guessed type int dword_1A1300[];
// 1A1314: using guessed type int dword_1A1314[6];
// 1A1330: using guessed type int dword_1A1330[3];
// 1A1358: using guessed type int16_t word_1A1358;
// 1A135E: using guessed type int16_t word_1A135E;
// 1A1360: using guessed type int16_t word_1A1360;
// 1A1362: using guessed type int16_t word_1A1362;
// 1A1366: using guessed type int16_t word_1A1366;


//----- (000CCD3C) --------------------------------------------------------
char sub_CCD3C(int a1)
{
  SetFontStyleShadow_120CCB(4, (int)byte_1A125C);
  SetFontEffectColors_120DED(0, 64);
  FlicDraw_12A478(word_1831D4, word_1831D6, dword_1A12D4[0]);
  SetFontStyle_120BB5(2, (int)byte_1A125C);
  SetPageOff_124D41();
  if ( redrawBackground_182ACA )
  {
    Fill_128C32(0, 0, 639, 479, 0);
    FlicDraw_12A478(0, 0, dword_1A1354);
    SetFontStyle_120BB5(3, (int)byte_1A125C);
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  sub_C68C4();
  sub_CCC3D(a1);
  if ( gameMode_199F3A == 2 )
    FlicDraw_12A478(word_1831D4 + 217, word_1831D6 + 377, dword_1A12D0);
  SetFontStyle_120BB5(3, (int)byte_1A125C);
  return sub_120F55(154);
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1831D4: using guessed type int16_t word_1831D4;
// 1831D6: using guessed type int16_t word_1831D6;
// 199F3A: using guessed type char gameMode_199F3A;
// 1A125C: using guessed type char byte_1A125C;
// 1A12D0: using guessed type int dword_1A12D0;
// 1A12D4: using guessed type int dword_1A12D4[];
// 1A1354: using guessed type int dword_1A1354;


//----- (000CCE2E) --------------------------------------------------------
void sub_CCE2E()
{
  _BYTE *v0; // eax
  _BYTE *v1; // eax
  _BYTE *v2; // eax
  _BYTE *v3; // eax
  _BYTE *v4; // eax
  _BYTE *v5; // eax
  _BYTE *v6; // eax
  _BYTE *v7; // eax
  _BYTE *v8; // eax
  _BYTE *v9; // eax
  _WORD *v10; // ecx
  int v11; // eax
  _WORD *v12; // ecx
  int v13; // eax
  _WORD *v14; // ecx
  int v15; // eax
  _WORD *v16; // ecx
  int v17; // eax
  _WORD *v18; // ecx
  int v19; // eax
  int v20; // edx
  _BYTE *v21; // eax
  _BYTE *v22; // [esp-18h] [ebp-1Ch]
  _BYTE *v23; // [esp-18h] [ebp-1Ch]
  _BYTE *v24; // [esp-18h] [ebp-1Ch]
  _BYTE *v25; // [esp-18h] [ebp-1Ch]
  _BYTE *v26; // [esp-18h] [ebp-1Ch]
  int16_t v27; // [esp-14h] [ebp-18h]
  int16_t v28; // [esp-14h] [ebp-18h]
  int16_t v29; // [esp-14h] [ebp-18h]
  int16_t v30; // [esp-14h] [ebp-18h]
  int16_t v31; // [esp-14h] [ebp-18h]

  SetFontStyle_120BB5(3, (int)byte_1A125C);
  v0 = (_BYTE *)GetEString_CDF5C(12);
  v27 = AddHiddenField_11438B(word_1831D4 + 121, word_1831D6 + 119, word_1831D4 + 188, word_1831D6 + 184, v0, 0);
  v1 = (_BYTE *)GetEString_CDF5C(12);
  word_1A133C = sub_C6A43(
                  word_1831D4 + 105,
                  word_1831D6 + 204,
                  word_1831D4 + 205,
                  word_1831D6 + 224,
                  (int)dword_1A12EC,
                  5,
                  (int)&word_1A1362,
                  0,
                  v1,
                  0,
                  v27);
  v2 = (_BYTE *)GetEString_CDF5C(12);
  v28 = AddHiddenField_11438B(word_1831D4 + 276, word_1831D6 + 119, word_1831D4 + 343, word_1831D6 + 184, v2, 0);
  v3 = (_BYTE *)GetEString_CDF5C(12);
  word_1A133E = sub_C6A43(
                  word_1831D4 + 261,
                  word_1831D6 + 204,
                  word_1831D4 + 361,
                  word_1831D6 + 224,
                  g_orion150 ? (int)(intptr_t)Hook150_Eseg(0x23FCBE) : (int)dword_1A124C,   /* 1.50 CCF77: 5, 23FCBE */
                  g_orion150 ? 5 : 4,
                  (int)&word_1A135E,
                  0,
                  v3,
                  0,
                  v28);
  v4 = (_BYTE *)GetEString_CDF5C(12);
  v29 = AddHiddenField_11438B(word_1831D4 + 431, word_1831D6 + 119, word_1831D4 + 498, word_1831D6 + 184, v4, 0);
  v5 = (_BYTE *)GetEString_CDF5C(12);
  word_1A1340 = sub_C6A43(
                  word_1831D4 + 417,
                  word_1831D6 + 204,
                  word_1831D4 + 517,
                  word_1831D6 + 224,
                  (int)dword_1A1274,
                  3,
                  (int)&word_1A1358,
                  0,
                  v5,
                  0,
                  v29);
  v6 = (_BYTE *)GetEString_CDF5C(12);
  v30 = AddHiddenField_11438B(word_1831D4 + 121, word_1831D6 + 259, word_1831D4 + 188, word_1831D6 + 324, v6, 0);
  v7 = (_BYTE *)GetEString_CDF5C(12);
  word_1A1342 = sub_C6A43(
                  word_1831D4 + 105,
                  word_1831D6 + 349,
                  word_1831D4 + 205,
                  word_1831D6 + 369,
                  g_orion150 ? (int)(intptr_t)Hook150_Eseg(0x23FC9E) : (int)dword_1A128C,   /* 1.50 CD0C3: 8, 23FC9E */
                  g_orion150 ? 8 : 7,
                  (int)&word_1A1366,
                  0,
                  v7,
                  0,
                  v30);
  v8 = (_BYTE *)GetEString_CDF5C(12);
  v31 = AddHiddenField_11438B(word_1831D4 + 276, word_1831D6 + 259, word_1831D4 + 343, word_1831D6 + 324, v8, 0);
  v9 = (_BYTE *)GetEString_CDF5C(12);
  word_1A1346 = sub_C6A43(
                  word_1831D4 + 261,
                  word_1831D6 + 349,
                  word_1831D4 + 361,
                  word_1831D6 + 369,
                  g_orion150 ? (int)(intptr_t)Hook150_Eseg(0x23FC7E) : (int)dword_1A1280,   /* 1.50 CD169: 4, 23FC7E */
                  g_orion150 ? 4 : 3,
                  (int)&word_1A1360,
                  0,
                  v9,
                  0,
                  v31);
  v22 = (_BYTE *)GetEString_CDF5C(12);
  v10 = (_WORD *)dword_1A12BC;
  v11 = GetEString_CDF5C(12);
  AddToggleButtonField_11523B(word_1831D4 + 380, word_1831D6 + 295, v11, v10, (int)&word_1A1364, v22, 41);
  v23 = (_BYTE *)GetEString_CDF5C(12);
  v12 = (_WORD *)dword_1A12C4;
  v13 = GetEString_CDF5C(12);
  AddToggleButtonField_11523B(word_1831D4 + 380, word_1831D6 + 330, v13, v12, (int)&word_1A135A, v23, 41);
  v24 = (_BYTE *)GetEString_CDF5C(12);
  v14 = (_WORD *)dword_1A12C0;
  v15 = GetEString_CDF5C(12);
  AddToggleButtonField_11523B(word_1831D4 + 380, word_1831D6 + 259, v15, v14, (int)&word_1A135C, v24, 41);
  if ( gameMode_199F3A == 2 )
  {
    strcpy(&byte_1AB082, &byte_199BF3);
    sub_115BEA(word_1831D4 + 225, word_1831D6 + 394, 168, 18, (int)&byte_1AB082, 8, 0, 0, 0, 0);
  }
  v25 = (_BYTE *)GetEString_CDF5C(12);
  v16 = (_WORD *)dword_1A12C8;
  v17 = GetEString_CDF5C(12);
  word_1A1348 = (uint16_t)AddButtonField_1151B0(word_1831D4 + 100, word_1831D6 + 386, v17, v16, v25, 40);
  v26 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E0220) : (_BYTE *)GetEString_CDF5C(12);   /* 1.50 CD302: " " */
  v18 = (_WORD *)dword_1A12CC;
  v19 = GetEString_CDF5C(12);
  v20 = (int16_t)(word_1831D6 + 387);
  word_1A134C = (uint16_t)AddButtonField_1151B0(word_1831D4 + 418, v20, v19, v18, v26, 40);
  v21 = (_BYTE *)GetEString_CDF5C(135);
  word_1A134A = AddHotKey_114C72(v21, v20);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xCCC37 je epilog funkce */
}
// 1831D4: using guessed type int16_t word_1831D4;
// 1831D6: using guessed type int16_t word_1831D6;
// 199BF3: using guessed type char byte_199BF3;
// 199F3A: using guessed type char gameMode_199F3A;
// 1A124C: using guessed type int dword_1A124C[4];
// 1A125C: using guessed type char byte_1A125C;
// 1A1274: using guessed type int dword_1A1274;
// 1A1280: using guessed type int dword_1A1280;
// 1A128C: using guessed type int dword_1A128C;
// 1A12BC: using guessed type int dword_1A12BC;
// 1A12C0: using guessed type int dword_1A12C0;
// 1A12C4: using guessed type int dword_1A12C4;
// 1A12C8: using guessed type int dword_1A12C8;
// 1A12CC: using guessed type int dword_1A12CC;
// 1A12EC: using guessed type int dword_1A12EC;
// 1A133C: using guessed type int16_t word_1A133C;
// 1A133E: using guessed type int16_t word_1A133E;
// 1A1340: using guessed type int16_t word_1A1340;
// 1A1342: using guessed type int16_t word_1A1342;
// 1A1346: using guessed type int16_t word_1A1346;
// 1A1348: using guessed type int16_t word_1A1348;
// 1A134A: using guessed type int16_t word_1A134A;
// 1A134C: using guessed type int16_t word_1A134C;
// 1A1358: using guessed type int16_t word_1A1358;
// 1A135A: using guessed type int16_t word_1A135A;
// 1A135C: using guessed type int16_t word_1A135C;
// 1A135E: using guessed type int16_t word_1A135E;
// 1A1360: using guessed type int16_t word_1A1360;
// 1A1362: using guessed type int16_t word_1A1362;
// 1A1364: using guessed type int16_t word_1A1364;
// 1A1366: using guessed type int16_t word_1A1366;
// 1AB082: using guessed type char byte_1AB082;


//----- (000CD435) --------------------------------------------------------
// PORT (vlna 78): TRETI vyskyt zahozene navratove hodnoty na teto ceste
// (po RaceSelectScreen_5C510 ve vlne 75 a sub_5D03C ve vlnach 75/77). Asm konci
// `loc_CD8DA: mov eax, ecx / jmp locret_CCC36`, tedy funkce VRACI `v5`
// (registr ecx) - tu samou promennou, kterou o dva radky vyse testuje
// `cmp cx, 1`. IDA z toho udelala `void` + `JUMPOUT(0xCCC36)` (= NO-OP),
// takze volajici `MainGameLoop_1049B` (case 13) testoval NEINICIALIZOVANE `a1`.
// Zmereno: `locret_CCC36` je jen `leave / pop edi,esi,edx,ecx,ebx / retn`.
int sub_CD435_131(int16_t *a1)
{
  int v1; // eax
  int v2; // edx
  int v3; // ebx
  int v4; // eax
  int v5; // ecx
  char v6; // dl
  int i; // eax
  int v8; // edx
  int16_t v9; // si
  int v10 = 0; // eax
  int v11; // eax
  int v12; // eax
  _DWORD v13[3]; // [esp-4h] [ebp-Ch]

  byte_1A125C[0] = 121;
  byte_1A125D = 123;
  byte_1A125E = 122;
  v1 = 3;
  LOWORD(a1) = word_1A1360;
  do
  {
    v2 = (int16_t)v1++;
    byte_1A125C[v2] = 124;
  }
  while ( (int16_t)v1 < 8 );
  MemClear_127776((_BYTE *)stars_19306C, 0x1FC8u);
  MemClear_127776((_BYTE *)planets_1930D4, 0x17E8u);
  MemClear_127776((_BYTE *)colonies_192B18, 0x1608Au);
  MemClear_127776((_BYTE *)ships_197F9C, 0xFBF4u);
  MemClear_127776((_BYTE *)players_197F98, 0x7548u);
  MemClear_127776((_BYTE *)leaders_1930DC, 0xF71u);
  v3 = 255;
  SetMouseList_123E6C((int)unk_1828C0, 1);
  FadeOut_C5BB9();
  LoadPalette_1205E6(9, 0, 255);
  v4 = 0;
  v5 = 0;
  v6 = 0;
  do
  {
    *((_BYTE *)&v13[1] + v4++) = v6 - 89;
    v6 += 2;
  }
  while ( v4 < 3 );
  for ( i = 3; i < 8; *((_BYTE *)v13 + i + 3) = 0 )
    ++i;
  if ( (uint8_t)gameMode_199F3A <= 1u )
  {
    memset(byte_19B814, 0, sizeof(byte_19B814));
    v3 = 14;
    memset(byte_19B848, 0, sizeof(byte_19B848));
  }
  NewGameScreen_CCA1C();
  word_1A1362 = (uint8_t)difficulty_199CB0;
  word_1A135E = (uint8_t)galaxySize_199CB2;
  word_1A1358 = (uint8_t)galaxyAge_199CB3;
  word_1A1366 = (uint8_t)optNumPlayers_199CB1 - 2;
  word_1A135C = byte_199CB4 == 0;
  word_1A1360 = (uint8_t)byte_199CB5;
  word_1A1364 = (uint8_t)byte_199BDE;
  word_1A135A = (uint8_t)byte_199CAF;
  sub_C6A26();
  ClearFields_11C2F0();
  sub_CCE2E();
  redrawBackground_182ACA = 1;
  sub_124C08();
  sub_CDB72(word_1A1360);
  AssignAutoFunction_1191CA((int)sub_CCD3C, 2);
  SetPageOff_124D41();
  sub_CCD3C((uint16_t)a1);
  SetPaletteDarkness_132C80(100);
  ClearPaletteChanged_131922(0, 255);
  FadeIn_C5C44();
  v8 = 1;
  v9 = 0;
  LOWORD(v10) = SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  while ( !v9 )
  {
    v8 = GetInput_1171AB(0, v8, v3, v5);
    v3 = v8;
    sub_C6AA4(v8);
    if ( (_WORD)v8 == word_1A1348 || (_WORD)v8 == word_1A134A )
    {
      LOWORD(v10) = returnScreen_199A10;
      v9 = 1;
      currentScreen_199A08 = returnScreen_199A10;
    }
    if ( (_WORD)v8 == word_1A134C )
    {
      difficulty_199CB0 = word_1A1362;
      galaxySize_199CB2 = word_1A135E;
      galaxyAge_199CB3 = word_1A1358;
      optNumPlayers_199CB1 = word_1A1366 + 2;
      byte_199CB4 = word_1A135C == 0;
      byte_199CB5 = word_1A1360;
      byte_199BDE = word_1A1364;
      LOBYTE(v10) = word_1A135A;
      byte_199CAF = word_1A135A;
      if ( gameMode_199F3A == 1 || gameMode_199F3A == 2 || gameMode_199F3A == 3 )
      {
        if ( gameMode_199F3A == 1 )
          currentScreen_199A08 = 16;
        else
          currentScreen_199A08 = 21;
        v5 = 1;
        v9 = 1;
      }
      else
      {
        /* vlna 69: asm sub_CD435: `mov eax, dword_18FF98` */
        // vlna 75: asm `call RaceSelectScreen_5C510 / mov ecx, eax / cmp ax, 1` - navratovou
        // hodnotu IDA zahodila a `v11` nechala NEINICIALIZOVANE, takze se po
        // vyberu rasy nepoznalo, ze ma zacit generovani vesmiru.
        v11 = RaceSelectScreen_5C510((int)(intptr_t)players_197F98, a1);
        v5 = v11;
        if ( (_WORD)v11 == 1 )
        {
          v10 = (uint8_t*)players_197F98;
          v9 = v5;
          *(_BYTE *)((uint8_t*)players_197F98 + 40) = 100;
        }
        else
        {
          NewGameScreen_CCA1C();
          sub_124C08();
          word_1A1362 = (uint8_t)difficulty_199CB0;
          word_1A135E = (uint8_t)galaxySize_199CB2;
          word_1A1358 = (uint8_t)galaxyAge_199CB3;
          redrawBackground_182ACA = 1;
          word_1A1366 = (uint8_t)optNumPlayers_199CB1 - 2;
          word_1A135C = byte_199CB4 == 0;
          word_1A1360 = (uint8_t)byte_199CB5;
          word_1A1364 = (uint8_t)byte_199BDE;
          v8 = 2;
          word_1A135A = (uint8_t)byte_199CAF;
          sub_C6A26();
          ClearFields_11C2F0();
          sub_CCE2E();
          AssignAutoFunction_1191CA((int)sub_CCD3C, 2);
          v10 = sub_CDB72(word_1A1360);
        }
      }
    }
    if ( (_WORD)a1 != word_1A1360 )
    {
      LOWORD(a1) = word_1A1360;
      v10 = sub_CDB72(word_1A1360);
    }
    if ( !v9 )
    {
      SetFontStyle_120BB5(3, (int)byte_1A125C);
      sub_CCD3C((uint16_t)a1);
      v8 = (int)byte_1A125C;
      v12 = SetFontStyle_120BB5(3, (int)byte_1A125C);
      v10 = TogglePagesWithAudio_1077D(v12, (int)byte_1A125C, v3, a1);
    }
  }
  if ( (_WORD)v5 == 1 )
  {
    difficulty_199CB0 = word_1A1362;
    galaxySize_199CB2 = word_1A135E;
    galaxyAge_199CB3 = word_1A1358;
    optNumPlayers_199CB1 = word_1A1366 + 2;
    byte_199CB4 = word_1A135C == 0;
    byte_199CB5 = word_1A1360;
    byte_199BDE = word_1A1364;
    byte_199CAF = word_1A135A;
  }
  ClearFields_11C2F0();
  sub_C6A26();
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 )
  {
    v13[0] = &byte_199BF3;
    strcpy(&byte_199BF3, &byte_1AB082);
  }
  // vlna 78: `JUMPOUT(0xCCC36)` byl NO-OP; loc_CCC36 je spolecny epilog a
  // pred skokem stoji `mov eax, ecx`, takze navratova hodnota je `v5`.
  return v5;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BDE: using guessed type char byte_199BDE;
// 199BF3: using guessed type char byte_199BF3;
// 199CAF: using guessed type char byte_199CAF;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 199CB2: using guessed type char galaxySize_199CB2;
// 199CB3: using guessed type char galaxyAge_199CB3;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;
// 199F3A: using guessed type char gameMode_199F3A;
// 1A125D: using guessed type char byte_1A125D;
// 1A125E: using guessed type char byte_1A125E;
// 1A1348: using guessed type int16_t word_1A1348;
// 1A134A: using guessed type int16_t word_1A134A;
// 1A134C: using guessed type int16_t word_1A134C;
// 1A1358: using guessed type int16_t word_1A1358;
// 1A135A: using guessed type int16_t word_1A135A;
// 1A135C: using guessed type int16_t word_1A135C;
// 1A135E: using guessed type int16_t word_1A135E;
// 1A1360: using guessed type int16_t word_1A1360;
// 1A1362: using guessed type int16_t word_1A1362;
// 1A1364: using guessed type int16_t word_1A1364;
// 1A1366: using guessed type int16_t word_1A1366;
// 1AB082: using guessed type char byte_1AB082;


//----- (000CD8E5) --------------------------------------------------------
_DWORD *sub_CD8E5()
{
  _DWORD *result; // eax

  dword_1831DC = (int)LbxReloadNext_126B42((int)aColpupsLbx, 0, mainPool_192ED4);
  dword_1831E0 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 12, mainPool_192ED4);
  dword_1831E4 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 13, mainPool_192ED4);
  dword_1831E8 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 14, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aColpupsLbx, 15, mainPool_192ED4);
  dword_1831EC = (int)result;
  return result;
}
// 1831DC: using guessed type int dword_1831DC;
// 1831E0: using guessed type int dword_1831E0;
// 1831E4: using guessed type int dword_1831E4;
// 1831E8: using guessed type int dword_1831E8;
// 1831EC: using guessed type int dword_1831EC;
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000CD969) --------------------------------------------------------
void *ConfirmAnnihilateConquered_CD969()
{
  bool v0; // eax
  int v1; // eax
  int16_t v2; // ax
  int v4[2]; // [esp+0h] [ebp-4h] BYREF - 8 B colour ramp; the original sets 4 (CD97A), bytes 4-7 = its saved ebp

  v4[0] = -1566465889;
  v4[1] = 0;
  word_1A136C = colonies_192B18[planets_1930D4[GetStarPlanet_79C54(word_199830, word_199832)].colony].prisonerPolicy;
  SetFontStyleShadow_120CCB(1, (int)v4);
  CopyOffToBack_124DEC();
  sub_CDB60();
  GetAutoFunction_107AF(&dword_1A1368);
  DeactivateAutoFunction_119281();
  v0 = *(_BYTE *)((uint8_t*)players_197F98
                + 3753
                * (int8_t)colonies_192B18[planets_1930D4[GetStarPlanet_79C54(word_199830, word_199832)].colony].owner
                + 2207) != 4
    && *(_BYTE *)((uint8_t*)players_197F98
                + 3753
                * (int8_t)colonies_192B18[planets_1930D4[GetStarPlanet_79C54(word_199830, word_199832)].colony].owner
                + 2207) != 5;
  if ( v0 && (v1 = GetEString_CDF5C(180), v2 = ConfirmDialog_77658(v1), (int16_t)v2) )   /* wave 184: CDA81 test ax, ax */
    word_1A136C = 0;
  else
    word_1A136C = 3;
  colonies_192B18[planets_1930D4[GetStarPlanet_79C54(word_199830, word_199832)].colony].prisonerPolicy = word_1A136C;
  DeactivateHelpList_1196F7();
  SetAutoFunction_107BA(&dword_1A1368);
  return CopyBackToOff_124E36();
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 1A1368: using guessed type int dword_1A1368;
// 1A136C: using guessed type int16_t word_1A136C;


//----- (000CDAED) --------------------------------------------------------
int sub_CDAED(int a1, int a2)
{
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8(a1, a2);
}


//----- (000CDB01) --------------------------------------------------------
int SetColonyScreenHelp_CDB01()
{
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8((int)&unk_1831F0, 17);
}


//----- (000CDB18) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDB18(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B29A) /* unk_18329A */;
  r2 = SetHelpList_1196B8(t1, 22);
  return r2;
}


//----- (000CDB2A) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDB2A(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B376) /* unk_183376 */;
  r2 = SetHelpList_1196B8(t1, 7);
  return r2;
}


//----- (000CDB3C) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDB3C(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B3BC) /* off_1833BC */;
  r2 = SetHelpList_1196B8(t1, 13);
  return r2;
}


//----- (000CDB4E) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDB4E(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B43E) /* unk_18343E */;
  r2 = SetHelpList_1196B8(t1, 7);
  return r2;
}


//----- (000CDB60) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDB60(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B484) /* unk_183484 */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (000CDB72) --------------------------------------------------------
int sub_CDB72( unsigned int a1)
{
  int result; // eax

  DeactivateHelpList_1196F7();
  result = SetHelpList_1196B8((int)&word_18348E, 11);
  if ( g_orion150 )   /* 1.50 CDB8E: jmp loc_CDBA0 */
  {
    word_18348E = 550;
    return result;
  }
  if ( a1 )
  {
    if ( a1 <= 1u )
    {
      word_18348E = 549;
    }
    else if ( a1 == 2 )
    {
      word_18348E = 548;
      return nullsub_11(result);
    }
  }
  else
  {
    word_18348E = 550;
  }
  return result;
}
// CDBC3: using guessed type int nullsub_11(_DWORD);
// 18348E: using guessed type int16_t word_18348E;


//----- (000CDBC4) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDBC4(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B4FC) /* unk_1834FC */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (000CDBD9) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDBD9(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B506) /* unk_183506 */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (000CDBEE) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDBEE(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B510) /* unk_183510 */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (000CDC03) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDC03(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B51A) /* unk_18351A */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (000CDC18) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDC18(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B52E) /* unk_18352E */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (000CDC2D) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xCDB11 */
int sub_CDC2D(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0B538) /* unk_183538 */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (000CDC57) --------------------------------------------------------
int sub_CDC57(int16_t *a1)
{
  sub_CDC74(a1);
  return a1[6] - a1[5] / 2;
}


//----- (000CDC74) --------------------------------------------------------
int sub_CDC74(int16_t *a1)
{
  int v2; // edx
  int v3; // eax
  int result; // eax

  v2 = a1[5] / 2 + a1[4];
  v3 = a1[6];
  if ( v3 > v2 )
    LOWORD(v3) = v2;
  a1[6] = v3;
  result = a1[5] / 2;
  if ( a1[6] >= result )
    result = a1[6];
  a1[6] = result;
  return result;
}


//----- (000CDCAF) --------------------------------------------------------
char sub_CDCAF(int16_t *a1)
{
  int16_t v2; // dx
  int v3; // edi
  int16_t v4; // di
  int v6; // [esp+0h] [ebp-Ch]
  int v7; // [esp+4h] [ebp-8h]
  int v8 = 0; // [esp+8h] [ebp-4h]

  sub_CDC74(a1);
  sub_CDC74(a1);
  v2 = a1[6] - a1[5] / 2;
  if ( a1[5] >= a1[4] )
  {
    v4 = a1[3];
    LOWORD(v8) = a1[1];
  }
  else
  {
    v3 = a1[1];
    v6 = a1[3] - v3;
    v7 = a1[4];
    v8 = v3 + v2 * v6 / v7;
    v4 = v6 * (v2 + a1[5]) / v7 + v3;
  }
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  Fill_128C32(*a1, (int16_t)v8, a1[2], v4, 229);
  DrawLine_134D2D(*a1, (int16_t)v8, a1[2], (int16_t)v8, 230);
  DrawLine_134D2D(*a1, (int16_t)v8, *a1, v4, 230);
  DrawLine_134D2D(a1[2], (int16_t)v8, a1[2], v4, 228);
  DrawLine_134D2D(*a1, v4, a1[2], v4, 228);
  PutPixel_12972D(*a1, a1[1], 80);
  PutPixel_12972D(a1[2], a1[1], 80);
  PutPixel_12972D(*a1, a1[3], 80);
  return PutPixel_12972D(a1[2], a1[3], 80);
}


//----- (000CDDF7) --------------------------------------------------------
int16_t sub_CDDF7(int16_t *a1)
{
  int16_t result; // ax
  int v3; // ebx

  result = a1[4];
  if ( result > a1[5] )
  {
    v3 = a1[4] - a1[5];
    result = sub_CDC57(a1);
    if ( result < v3 )
    {
      ++a1[9];
      return sub_CDC74(a1);
    }
  }
  return result;
}


//----- (000CDE51) --------------------------------------------------------
unsigned int sub_CDE51( int a1, int a2, int a3, int a4, int a5, int a6,
        int16_t *a7, int a8, int a9)
{
  unsigned int result; // eax
  int64_t v10; // [esp-Ch] [ebp-10h]

  *a7 = a1;
  a7[4] = a5;
  a7[5] = a6;
  a7[1] = a2;
  a7[2] = a3;
  a7[6] = a6 / 2;
  a7[7] = a6 / 2;
  a7[10] = a8;
  a7[11] = a9;
  a7[3] = a4;
  HIDWORD(v10) = a7 + 6;
  LODWORD(v10) = a7 + 8;
  a7[8] = 0;
  result = sub_114DCA(a1, a2, a3 - a1, a4 - a2, 1, a6 + a5, v10, 40);
  a7[9] = result;
  return result;
}


//----- (000CDED3) --------------------------------------------------------
int16_t sub_CDED3(int16_t *a1, int16_t *a2)
{
  int16_t v3; // ax
  int v4; // ecx
  int16_t result; // ax

  if ( *a1 == a2[9] )
  {
    sub_CDC74(a2);
    redrawBackground_182ACA = 1;
  }
  if ( *a1 == a2[10] )
  {
    v3 = a2[4];
    if ( v3 > a2[5] )
    {
      v4 = v3 - a2[5];
      if ( (int16_t)sub_CDC57(a2) < v4 )
      {
        ++a2[9];
        sub_CDC74(a2);
      }
    }
    redrawBackground_182ACA = 1;
  }
  result = *a1;
  if ( *a1 == a2[11] )
  {
    result = a2[4];
    if ( result > a2[5] )
    {
      result = sub_CDC57(a2);
      if ( result > 0 )
      {
        --a2[9];
        result = sub_CDC74(a2);
      }
    }
    redrawBackground_182ACA = 1;
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;


