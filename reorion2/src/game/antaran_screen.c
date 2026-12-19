#include <stdarg.h>
#include "orion_common.h"

/* Antaran messages, finale animation (0x14A27 - 0x150FB) */

//----- (00014A27) --------------------------------------------------------
unsigned int sub_14A27()
{
  int16_t v0; // cx
  unsigned int result; // eax
  int16_t v2; // ax
  _WORD v3[8]; // [esp+0h] [ebp-10h] BYREF

  memset(v3, 0, sizeof(v3));
  v0 = 0;
  sub_14915((int)v3);
  do
  {
    result = ((uint8_t*)ships_197F9C) + 129 * v0;
    if ( *(char *)(result + 100) < 5 )
    {
      result = *(char *)(result + 99);
      if ( result < 8 )
      {
        v2 = GetShipOwner_77FF5(v0);
        result = sub_149D5(v0, v3[v2]);
      }
    }
    ++v0;
  }
  while ( v0 < 500 );
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F9C: using guessed type int ships_197F9C;


//----- (00014AAC) --------------------------------------------------------
int AntaranMessageScreen_14AAC( int a1, int16_t *a2)
{
  int16_t v3; // si
  unsigned int v4; // edx
  int v5; // eax
  int v6; // eax

  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  sub_1172FC();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  SetMouseList_123E6C((int)unk_180164, 1);
  PlayMusic_24677(120, -1, 1);
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
  ClearFields_11C2F0();
  sub_124C08();
  GetAutoFunction_107AF(&dword_19ABA0);
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  LoadAntaranRoom_14C83();
  GetAntaranMessage_14D7C(1 - a1);
  v3 = 0;
  AssignAutoFunction_1191CA((int)DrawAntaranMessageScreen_14BFD, 2);
  while ( !v3 )
  {
    MarkTime_12C2A0();
    ClearFields_11C2F0();
    v4 = AddHiddenField_11438B(0, 0, 639, 479, &unk_178A08, 0);
    if ( (uint16_t)GetInput_1171AB(v4, v4, 639, 479) == (_WORD)v4 || (v5 = (uint8_t)KeyPressed_12C392(), v5 == 1) )
      v3 = 1;
    if ( !v3 )
    {
      v6 = DrawAntaranMessageScreen_14BFD();
      TogglePagesWithAudio_1077D(v6, v4, 639, a2);
      ReleaseTime_12C2C6(2);
    }
  }
  byte_199F2D = 1;
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  SetAnimBufferToBackPage_12D78E();
  SetMouseList_123E6C((int)unk_180164, 1);
  PlayRandomMapMusic_2484F();
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
  sub_FE8C8(mainPool_192ED4, 1);
  return SetAutoFunction_107BA(&dword_19ABA0);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 199F2D: using guessed type char byte_199F2D;
// 19ABA0: using guessed type int dword_19ABA0;


//----- (00014BFD) --------------------------------------------------------
int DrawAntaranMessageScreen_14BFD()
{
  SetPageOff_124D41();
  SetFontEffectColors_120DED(250, 250);
  if ( byte_199BE2 == 1 )
    DrawNextFileAnimationFrame_12CD2D();
  SetFontEffectColors_120DED(0, 250);
  SetFontStyleOutline_120D79(4, (int)&unk_180170);
  /* wave 182: 0x14C4F - y = 470 - lines, x = 55, width 550 */
  PrintWrappedTextEx_103915(2, 55, (int16_t)(470 - MeasureTextHeight_103952(550, dword_19A014, 550)), dword_19A014, 550);
  return PlayMusic_24677(120, -1, 1);
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 103952: using guessed type int MeasureTextHeight_103952(_DWORD, _DWORD, _DWORD);
// 199BE2: using guessed type char byte_199BE2;
// 19A014: using guessed type int dword_19A014;


//----- (00014C83) --------------------------------------------------------
int16_t LoadAntaranRoom_14C83()
{
  _DWORD *v0; // ecx
  int v1; // eax
  _DWORD *v2; // eax

  dword_19A010 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 917);
  v0 = LbxReloadNext_126B42((int)aAntaroomLbx, 0, mainPool_192ED4);
  ClearCursorImage_12E332(0);
  CreateBlankPicture_12D8F5(30, 30, dword_19A010);
  DrawPictureToBitmap_12F578(dword_19A010, (int)v0);
  SetPageOff_124D41();
  FlicUnpackIfNeeded_12B79D((int)v0);
  MarkPaletteChanged_1318D4(0, 255);
  Fill_128C32(0, 0, 639, 479, 0);
  dword_19A014 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 210);
  v1 = GetRemainingBlockSpace_111499(mainPool_192ED4);
  v2 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v1 - 100);
  SetAnimBuffer_12D7B7((int)v2);
  sub_124C08();
  OpenFileAnimation_12C607((int)aAntaroomLbx, 1, 639, 0);
  SetPageOff_124D41();
  DrawFileAnimationFrame_12C7CC();
  ApplyPaletteChanges_131F7B();
  CopyOffToBack_124DEC();
  sub_12E1E0(0, 0, (int16_t *)dword_19A010, 0);
  return SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19A010: using guessed type int dword_19A010;
// 19A014: using guessed type int dword_19A014;


//----- (00014D7C) --------------------------------------------------------
char GetAntaranMessage_14D7C( int a1)
{
  int16_t v2; // ax
  char result; // al
  char v4[200]; // [esp+0h] [ebp-C8h] BYREF

  v2 = Random_1247A0(4u);
  LbxLoadRecordsTo_126C91((int)aAntarmsgLbx, (int16_t)(v2 - 1 + 8 * (uint8_t)language_199CAE + 4 * a1), (int)v4, 0, 1u, 200);
  strcpy((char *)dword_19A014, v4);
  return result;
}
// 199CAE: using guessed type char language_199CAE;
// 19A014: using guessed type int dword_19A014;


//----- (00014DF7) --------------------------------------------------------
void PlayFinaleAnimation_14DF7(int a1, int a2, int a3)
{
  int64_t v5; // rax
  _BOOL1 v6; // cf
  int v7; // ecx
  int v8; // ebx
  int v9; // eax
  int v10; // eax

  sub_127969();
  SetPageOff_124D41();
  FadeOutStreamMusic_113C28(25);
  if ( a3 == 1 )
  {
    sub_15085(4);
    SetMouseList_123E6C((int)unk_180178, 1);
  }
  else
  {
    GetAutoFunction_107AF(&dword_19A018);
    DeactivateAutoFunction_119281();
    sub_124C08();
    sub_1172FC();
    sub_11E718();
    CopyOffToBack_124DEC();
  }
  sub_124C9B();
  AssignAutoFunction_1191CA((int)DrawFinaleFrame_150E5, 0);
  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  StopStreamMusic_113A4E();
  sub_132646(a1, optMusic_199BEF, a2);
  word_19A01E = (640 - sub_1327A3()) / 2;
  v5 = 480 - sub_132762();
  if ( (0x100000 & a2) != 0 ) // FIX: was (0x100000 & a2) -- same
                              // decompiler address-of-label artifact as in
                              // sub_14BC40; this checks flag bit 0x100000 in a2,
                              // not a real pointer.
  {
    v6 = __CFSHL__(HIDWORD(v5), 2);
    HIDWORD(v5) *= 4;
    LODWORD(v5) = (int)(v5 - (v6 + HIDWORD(v5))) >> 2;
  }
  else
  {
    LODWORD(v5) = (int)v5 / 2;
  }
  word_19A01C = v5;
  if ( a3 == 1 )
  {
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    TogglePages_124ECB();
    Fill_128C32(0, 0, 639, 479, 0);
    HIDWORD(v5) = word_19A01C;
    sub_132869(word_19A01E, word_19A01C, 639, 479);
    ApplyPaletteChanges_131F7B();
    SetPaletteDarkness_132C80(100);
    TogglePages_124ECB();
    SetFadeStart_C5B94(100);
    sub_15085(3);
  }
  PortDebug_Checkpoint("14DF7.before_1327E4", 0);
  v7 = sub_1327E4();
  PortDebug_Checkpoint("14DF7.loop3.enter", v7);
  v8 = 0;
  while ( !(_WORD)v8 )
  {
    static int loop3_iters = 0;
    if ((++loop3_iters % 200) == 0)
      PortDebug_Checkpoint("14DF7.loop3.tick", (sub_132825() << 16) | (uint16_t)v7);
    v9 = (uint8_t)KeyPressed_12C392();
    if ( v9 == 1 )
    {
      ReadKey_12C2E1();
      v8 = 1;
    }
    if ( GetMouseButtons_124075() )
      v8 = 1;
    SetPageOff_124D41();
    sub_132869(word_19A01E, word_19A01C, v8, v7);
    v10 = TogglePages_124ECB();
    ServiceAudioTick_FE8BE(v10, 0, 0, 0);
    HIDWORD(v5) = (int16_t)v7;
    if ( (int16_t)sub_132825() == (int16_t)v7 - 1 )
      v8 = 1;
  }
  PortDebug_Checkpoint("14DF7.loop3.exit", v8);
  DeactivateAutoFunction_119281();
  if ( a3 == 1 )
  {
    sub_15085(4);
    SetPageOff_124D41();
    HIDWORD(v5) = 0;
    Fill_128C32(0, 0, 639, 479, 0);
    TogglePages_124ECB();
    SetFadeStart_C5B94(0);
    SetFadeStep_C5B85(10);
    FadeOut_C5BB9();
  }
  sub_1329D4();
  lbxCachePool_193174 = (int)sub_1279AF(dword_193170, SHIDWORD(v5));
  ServiceAudioTick_FE8BE(lbxCachePool_193174, 0, 0, 0);
  word_180EB4 = -1;
  PlayRandomMapMusic_2484F();
  if ( !a3 )
  {
    word_19994C = 1;
    SetAutoFunction_107BA(&dword_19A018);
  }
  sub_124C08();
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 180EB4: using guessed type int16_t word_180EB4;
// 193170: using guessed type int dword_193170;
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 199BEF: using guessed type char optMusic_199BEF;
// 19A018: using guessed type int dword_19A018;
// 19A01C: using guessed type int16_t word_19A01C;
// 19A01E: using guessed type int16_t word_19A01E;


//----- (00015085) --------------------------------------------------------
int16_t sub_15085( int a1)
{
  int16_t result; // ax
  int16_t v2; // bx
  int16_t v3; // dx
  _BOOL1 v4; // zf

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 == 3 )
  {
    result = GetFadeStart_C5BB0();
    v2 = -10;
    v3 = 100;
    v4 = result == 0;
  }
  else
  {
    result = GetFadeStart_C5BB0();
    v2 = 10;
    v3 = 0;
    v4 = result == 100;
  }
  if ( !v4 )
  {
    do
    {
      if ( (uint16_t)v3 < 0x64u )
        SetPaletteDarkness_132C80(v3);
      v3 += v2;
    }
    while ( v3 != 110 && v3 != -10 );
    return ClearPaletteChanged_131922(0, 255);
  }
  return result;
}


//----- (000150E5) --------------------------------------------------------
void DrawFinaleFrame_150E5(int a1, int a2, int a3, int a4)
{
  sub_132869(word_19A01E, word_19A01C, a3, a4);
}
// 19A01C: using guessed type int16_t word_19A01C;
// 19A01E: using guessed type int16_t word_19A01E;


//----- (000150FB) --------------------------------------------------------
int sub_150FB(int result)
{
  int16_t v1; // bx
  int v2; // eax
  int v3; // esi
  int16_t v4; // dx
  int16_t v5; // di
  int v6; // eax
  char v7; // cl
  int v8; // eax
  int16_t i; // dx
  int v10; // eax
  int16_t v11; // [esp+Ch] [ebp-8h]
  int16_t v12; // [esp+10h] [ebp-4h]

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  v1 = result;
  if ( (uint8_t)difficulty_199CB0 >= 3u )
  {
    v2 = 3753 * (int16_t)result + (uint8_t*)players_197F98;
    v3 = v2 + 2207;
    v12 = *(uint8_t *)(v2 + 37);
    v11 = (uint8_t)difficulty_199CB0 - 3;
    v4 = 0;
    v5 = Hook150_1E053C() - 1;   /* 1.50 01513D */
    while ( 1 )
    {
      v8 = 170 * v12 + 85 * v11 + 17 * v5;
      if ( v4 >= (uint8_t)byte_180184[v8] )
        break;
      v6 = 2 * v4 + v8;
      v7 = byte_180186[v6];
      *(_BYTE *)(v3 + (uint8_t)byte_180185[v6]) = v7;
      ++v4;
      *(_BYTE *)((uint8_t)byte_180185[v6] + 3753 * v1 + (uint8_t*)players_197F98 + 2238) = v7;
    }
    for ( i = 0; ; ++i )
    {
      result = 25 * v11 + 50 * v12 + 5 * v5;
      if ( i >= (uint8_t)byte_180A26[result] )
        break;
      v10 = 2 * i + result;
      *(_BYTE *)((uint8_t)byte_180A27[v10] + (uint8_t*)players_197F98 + 3753 * v1 + 2238) = byte_180A28[v10];
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


