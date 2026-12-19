#include <stdarg.h>
#include "orion_common.h"

/* Galactic council (0x15239 - 0x16BFC) */

//----- (00015239) --------------------------------------------------------
void CouncilScreen_15239(int16_t *a1)
{
  DeactivateHelpList_1196F7();
  sub_1172FC();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  SetMouseList_123E6C((int)unk_180CB0, 1);
  PlayMusic_24677(119, -1, 1);
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
  sub_117174(1);
  ClearFields_11C2F0();
  sub_124C08();
  GetAutoFunction_107AF(&dword_19ABA0);
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  CouncilSession_156D4((int)a1);
  word_19A0E2 = 1;
  byte_19A0DE = 0;
  word_19A0C8[0] = 0;
  word_19A0CA = 0;
  AssignAutoFunction_1191CA((int)DrawCouncilScreen_15421, 2);
  while ( byte_19A0DE != 99 )
  {
    ShowCouncilResult_15BE9();
    CouncilWaitForClick_153A0();
    switch ( byte_19A0DE )
    {
      case 0:
        byte_19A0DE = 1;
        break;
      case 1:
        byte_19A0DE = 2;
        break;
      case 4:
      case 5:
      case 6:
        byte_19A0DE = 99;
        break;
      default:
        break;
    }
    if ( byte_19A0DE == 2 )
    {
      sub_15EBC();
      sub_15DF8();
      CouncilAcceptRulingDialog_1660B(a1);
    }
  }
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  byte_1AB124[currentPlayer_19999C] = 1;
  SetAnimBufferToBackPage_12D78E();
  PlayRandomMapMusic_2484F();
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
  sub_FE8C8(mainPool_192ED4, (int)&byte_199F28);
  SetAutoFunction_107BA(&dword_19ABA0);
  BeginScreen_8F1C4((void (*)(int, int))DrawMainScreenView_84555, &byte_199F28, 0);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F28: using guessed type char byte_199F28;
// 19A0C8: using guessed type int16_t word_19A0C8[];
// 19A0CA: using guessed type int16_t word_19A0CA;
// 19A0DE: using guessed type char byte_19A0DE;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19ABA0: using guessed type int dword_19ABA0;


//----- (000153A0) --------------------------------------------------------
void CouncilWaitForClick_153A0()
{
  _BOOL2 v0; // si
  unsigned int v1; // edx
  int v2; // eax

  AssignAutoFunction_1191CA((int)DrawCouncilScreen_15421, 2);
  v0 = 0;
  while ( !v0 )
  {
    MarkTime_12C2A0();
    ClearFields_11C2F0();
    v1 = AddHiddenField_11438B(0, 0, 639, 479, &byte_178A24, 0);
    v0 = (uint16_t)GetInput_1171AB(v1, v1, 639, 479) == (uint16_t)v1;
    if ( !v0 )
    {
      DrawCouncilScreen_15421();
      TogglePagesWithAudio_1077D(0, v1, 639, 0);
      ReleaseTime_12C2C6(2);
    }
  }
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x156CE je epilog funkce */
}
// 178A24: using guessed type char byte_178A24;


//----- (00015421) --------------------------------------------------------
void DrawCouncilScreen_15421()
{
  int v0; // ebx
  int v1; // edx
  char *v2; // esi
  int64_t v3; // rax
  int16_t v4; // si
  int v5; // eax
  int v6; // ebx
  int16_t v7; // ax
  int16_t v8; // cx
  int v9; // edx
  int16_t i; // si
  int16_t *v11; // edi
  int v12; // ebx
  int v13; // eax
  char v14[40]; // [esp+0h] [ebp-50h] BYREF
  _WORD v15[6]; // [esp+28h] [ebp-28h]
  _WORD v16[6]; // [esp+34h] [ebp-1Ch]
  int v17; // [esp+40h] [ebp-10h]
  int v18; // [esp+44h] [ebp-Ch]
  int v19; // [esp+48h] [ebp-8h]
  int v20; // [esp+4Ch] [ebp-4h]

  v15[0] = 44;
  v15[1] = 520;
  v15[2] = 143;
  v15[3] = 444;
  v15[4] = 215;
  v15[5] = 377;
  v16[0] = 96;
  v16[1] = 100;
  v16[2] = 148;
  v16[3] = 149;
  v16[4] = 169;
  v16[5] = 168;
  SetPageOff_124D41();
  SetFontEffectColors_120DED(0, 0);
  if ( byte_199BE2 == 1 )
  {
    sub_12D408(0);
    if ( !sub_12D745(0) )
      sub_12D88F(0, 1);
  }
  v20 = 0;
  SetFontEffectColors_120DED(0, 0);
  v17 = 30;
  SetFontStyleOutline_120D79(2, (int)&unk_180CBC);
  do
  {
    v0 = (int16_t)v20;
    v1 = (int16_t)v20;
    if ( word_19A0C8[v1] >= 1 )
    {
      if ( word_19A0C8[(int16_t)v20] >= 2 )
        v2 = (char *)dword_19A0CC;
      else
        v2 = (char *)dword_19A0BC;
      strcpy(v14, v2);
      DecodeMsgPlayerNum_24D4C(v14, (uint8_t)byte_19A0D8[v0], word_19A0C8[v1], 40);
    }
    else
    {
      strcpy(v14, (char *)dword_19A0B8);
      DecodeMsgPlayer_24D30(v14, (uint8_t)byte_19A0D8[v0], 40);
    }
    ++v20;
    Print_1212B3(v17, 30, (int)v14);
    v17 += 421;
  }
  while ( (int16_t)v20 < 2 );
  v3 = sprintf(v14, "%d %s", word_19A0D6, (char *)dword_19A0D0);
  v4 = 0;
  v5 = PrintCentered_1210FD(320, (int16_t)(30), (int)v14);
  while ( v4 < (uint8_t)byte_19A0DB )
  {
    if ( (byte_19A0DE == 2 || byte_19A0DE == 3) && byte_19A0DA == (uint8_t)byte_19A030[v4] )
    {
      v6 = dword_19A060[v4];
      v7 = v16[v4];
      v8 = v15[v4];
    }
    else
    {
      v9 = v4;
      v6 = dword_19A080[v4];
      v7 = v16[v9];
      v8 = v15[v9];
    }
    v5 = FlicDraw_12A478(v8, v7, v6);
    ++v4;
  }
  v18 = 115;
  for ( i = 0; i < 2; ++i )
  {
    v11 = (int16_t *)i;
    v12 = dword_19A058[i];
    LOWORD(v5) = *(_WORD *)(v12 + 4);
    v19 = v5;
    FlicDraw_12A478(v18, 225, v12);
    v5 = (uint8_t)byte_19A0D8[i];
    if ( byte_19A0DA != v5 )
      v5 = FlicSetFrame_12B753(dword_19A058[i], (int16_t)v19);
    v18 += 205;
  }
  SetFontEffectColors_120DED(0, 0);
  SetFontStyleOutline_120D79(4, (int)&unk_180CBC);
  /* wave 182: 0x14C4F - y = 470 - lines, x = 55, width 550 */
  PrintWrappedTextEx_103915(2, 55, (int16_t)(470 - MeasureTextHeight_103952(550, dword_19A0C4, 550)), dword_19A0C4, 550);
  v13 = PlayMusic_24677(119, -1, 1);
  ServiceAudioTick_FE8BE(v13, -1, 1, v11);
}
// 24D4C: using guessed type int DecodeMsgPlayerNum_24D4C(_DWORD, _DWORD, _DWORD, _DWORD);
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 103952: using guessed type int MeasureTextHeight_103952(_DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 199BE2: using guessed type char byte_199BE2;
// 19A058: using guessed type int dword_19A058[];
// 19A060: using guessed type int dword_19A060[];
// 19A080: using guessed type int dword_19A080[];
// 19A0B8: using guessed type int dword_19A0B8;
// 19A0BC: using guessed type int dword_19A0BC;
// 19A0C4: using guessed type int dword_19A0C4;
// 19A0C8: using guessed type int16_t word_19A0C8[];
// 19A0CC: using guessed type int dword_19A0CC;
// 19A0D0: using guessed type int dword_19A0D0;
// 19A0D6: using guessed type int16_t word_19A0D6;
// 19A0DA: using guessed type char byte_19A0DA;
// 19A0DB: using guessed type char byte_19A0DB;
// 19A0DE: using guessed type char byte_19A0DE;


//----- (000156D4) --------------------------------------------------------
void CouncilSession_156D4(int a1)
{
  _DWORD *v1; // esi
  int v2; // eax
  int16_t v3; // bx
  int16_t i; // cx
  int v5; // ebx
  int16_t j; // cx
  int v7; // edx
  int16_t k; // cx
  int16_t m; // cx
  int v10; // esi
  int16_t v11; // ax
  int16_t v12; // ax
  int v13; // edi
  int ii; // ebx
  int v15; // eax
  int v16; // edx
  int16_t n; // cx
  int v18; // eax
  int jj; // ecx
  int v20 = 0; // eax
  int16_t v21; // ax
  _DWORD *v22; // eax
  int v23; // eax
  _DWORD *v24; // eax
  void *v25; // eax
  int v26 = 0; // eax

  dword_19A0C0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 917);
  v1 = LbxReloadNext_126B42((int)aCouncilLbx, 0, mainPool_192ED4);
  ClearCursorImage_12E332(0);
  CreateBlankPicture_12D8F5(30, 30, dword_19A0C0);
  DrawPictureToBitmap_12F578(dword_19A0C0, (int)v1);
  SetPageOff_124D41();
  FlicUnpackIfNeeded_12B79D((int)v1);
  MarkPaletteChanged_1318D4(0, 255);
  Fill_128C32(0, 0, 639, 479, 0);
  v2 = sub_12E1E0(0, 0, (int16_t *)dword_19A0C0, 0);
  v3 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v2 = 3753 * i;
    if ( !*(_BYTE *)((uint8_t*)players_197F98 + v2 + 36) )
    {
      a1 = (int16_t)players_197F98[(uint8_t)i].totalPop % 10;
      v2 = (int16_t)players_197F98[(uint8_t)i].totalPop / 10;
      if ( a1 )
        ++v2;
      if ( (int16_t)v2 > v3 )
      {
        v3 = v2;
        byte_19A0D8[0] = i;
      }
    }
  }
  v5 = 0;
  for ( j = 0; j < numPlayers_199998; ++j )
  {
    v2 = 3753 * j;
    if ( !*(_BYTE *)((uint8_t*)players_197F98 + v2 + 36) )
    {
      LOWORD(v2) = (uint8_t)byte_19A0D8[0];
      if ( j != (uint8_t)byte_19A0D8[0] )
      {
        a1 = (int16_t)players_197F98[(uint8_t)j].totalPop % 10;
        v2 = (int16_t)players_197F98[(uint8_t)j].totalPop / 10;
        if ( a1 )
          ++v2;
        if ( (int16_t)v2 > (int16_t)v5 )
        {
          v5 = v2;
          byte_19A0D9 = j;
        }
      }
    }
  }
  byte_19A0DB = 0;
  v7 = (uint8_t*)players_197F98;
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    v2 = 3753 * k;
    if ( !*(_BYTE *)(v7 + v2 + 36) )
    {
      LOWORD(v2) = (uint8_t)byte_19A0D8[0];
      if ( k != (uint8_t)byte_19A0D8[0] )
      {
        LOWORD(v2) = (uint8_t)byte_19A0D9;
        if ( k != (uint8_t)byte_19A0D9 )
        {
          v2 = (uint8_t)byte_19A0DB++;
          byte_19A030[v2] = k;
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(v2, v7, v5, (int16_t *)a1);
  word_19A0D6 = 0;
  for ( m = 0; m < (uint8_t)byte_19A0DB; ++m )
  {
    v10 = m;
    v11 = sub_15B90(byte_19A030[m]);
    word_19A0D6 += v11;
    word_19A020[v10] = v11;
  }
  v12 = (int16_t)players_197F98[(uint8_t)byte_19A0D8[0]].totalPop / 10;
  if ( (int16_t)players_197F98[(uint8_t)byte_19A0D8[0]].totalPop % 10 )
    ++v12;
  word_19A0B4 = v12;
  word_19A0D6 += v12;
  v13 = 10;
  ii = (int16_t)players_197F98[(uint8_t)byte_19A0D9].totalPop % 10;
  v15 = (int16_t)players_197F98[(uint8_t)byte_19A0D9].totalPop / 10;
  v16 = ii;
  if ( ii )
    ++v15;
  word_19A0B6 = v15;
  word_19A0D6 += v15;
  for ( n = 0; n < (uint8_t)byte_19A0DB; ++n )
  {
    for ( ii = 0; ; ++ii )
    {
      v15 = (uint8_t)byte_19A0DB - 1;
      if ( (int16_t)ii >= v15 )
        break;
      v18 = (int16_t)ii;
      LOWORD(v16) = word_19A020[v18];
      if ( (int16_t)v16 < word_19A022[v18] )
      {
        SwapWord_133111(&word_19A020[v18], &word_19A020[v18 + 1]);
        v16 = (int)&byte_19A030[(int16_t)ii + 1];
        SwapByte_133154(&byte_19A030[(int16_t)ii], (char *)v16);
      }
    }
  }
  for ( jj = 0; ; ++jj )
  {
    LOWORD(v15) = (uint8_t)byte_19A0DB;
    if ( (int16_t)jj >= (uint8_t)byte_19A0DB )
      break;
    HIWORD(v20) = HIWORD(players_197F98);
    LOWORD(v20) = players_197F98[(uint8_t)byte_19A030[(int16_t)jj]].picture;
    v20 *= 6;
    v13 = jj + v20 + 80;
    v21 = jj + v20 + 2;
    if ( (_WORD)jj )
      v22 = LbxReloadNext_126B42((int)aCouncilLbx_0, v21, mainPool_192ED4);
    else
      v22 = LbxReload_126AFD((int)aCouncilLbx_0, v21, mainPool_192ED4);
    ii = mainPool_192ED4;
    v16 = (int16_t)v13;
    dword_19A060[(int16_t)jj] = (int)v22;
    v15 = (int)LbxReloadNext_126B42((int)aCouncilLbx_0, (int16_t)v13, ii);
    dword_19A080[(int16_t)jj] = v15;
  }
  ServiceAudioTick_FE8BE(v15, v16, ii, (int16_t *)v13);
  dword_19A058[0] = (int)LbxReloadNext_126B42(
                           (int)aCouncilLbx_0,
                           (int16_t)(2
                                   * players_197F98[(uint8_t)byte_19A0D8[0]].picture
                                   + 158),
                           mainPool_192ED4);
  dword_19A05C = (int)LbxReloadNext_126B42(
                        (int)aCouncilLbx_0,
                        (int16_t)(2 * players_197F98[(uint8_t)byte_19A0D9].picture + 159),
                        mainPool_192ED4);
  dword_19A0B8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  dword_19A0BC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  dword_19A0CC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  dword_19A0D0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  dword_19A0C4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 210);
  v23 = GetRemainingBlockSpace_111499(mainPool_192ED4);
  v24 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v23 - 100);
  SetAnimBuffer_12D7B7((int)v24);
  sub_124C08();
  sub_12D1C5((int)aCouncilLbx, 1, 0, jj);
  SetPageOff_124D41();
  sub_12D408(0);
  v25 = CopyOffToBack_124DEC();
  ServiceAudioTick_FE8BE((int)v25, 1, 0, (int16_t *)v13);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  LOBYTE(v26) = DrawCouncilVotes_1695A();
  ServiceAudioTick_FE8BE(0, 1, 0, (int16_t *)v13);
  byte_19A0DA = -1;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x156CE je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19A020: using guessed type int16_t word_19A020[];
// 19A022: using guessed type int16_t word_19A022[];
// 19A058: using guessed type int dword_19A058[];
// 19A05C: using guessed type int dword_19A05C;
// 19A060: using guessed type int dword_19A060[];
// 19A080: using guessed type int dword_19A080[];
// 19A0B4: using guessed type int16_t word_19A0B4;
// 19A0B6: using guessed type int16_t word_19A0B6;
// 19A0B8: using guessed type int dword_19A0B8;
// 19A0BC: using guessed type int dword_19A0BC;
// 19A0C0: using guessed type int dword_19A0C0;
// 19A0C4: using guessed type int dword_19A0C4;
// 19A0CC: using guessed type int dword_19A0CC;
// 19A0D0: using guessed type int dword_19A0D0;
// 19A0D6: using guessed type int16_t word_19A0D6;
// 19A0D9: using guessed type char byte_19A0D9;
// 19A0DA: using guessed type char byte_19A0DA;
// 19A0DB: using guessed type char byte_19A0DB;


//----- (00015B90) --------------------------------------------------------
int sub_15B90( unsigned int a1)
{
  int v1; // ecx
  int result; // eax

  v1 = (int16_t)players_197F98[a1].totalPop % 10;
  result = (int16_t)players_197F98[a1].totalPop / 10;
  if ( v1 )
    ++result;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00015BE9) --------------------------------------------------------
void ShowCouncilResult_15BE9()
{
  int v0; // edx
  int v1; // ebx
  int v2; // edx
  char *v3; // edi
  _DWORD v4[20]; // [esp+0h] [ebp-50h] BYREF

  switch ( byte_19A0DE )
  {
    case 0:
      v0 = 15;
      goto LABEL_3;
    case 1:
      LoadLbxMessage_249F9(aJimtextLbx, 16, (char *)dword_19A0C4, 200);
      DecodeMsgTwoPlayers_24DF0((char *)(intptr_t)dword_19A0C4, (uint8_t)byte_19A0D8[0], (uint8_t)byte_19A0D9, 200);
      break;
    case 2:
      LoadLbxMessage_249F9(aJimtextLbx, 17, (char *)dword_19A0C4, 200);
      v1 = word_19A0D4;
      v2 = (uint8_t)byte_19A0D8[(uint8_t)byte_19A0DD];
      goto LABEL_6;
    case 3:
      LoadLbxMessage_249F9(aJimtextLbx, 18, (char *)dword_19A0C4, 200);
      v1 = word_19A0D4;
      v2 = byte_19A0DA;
LABEL_6:
      DecodeMsgPlayerNum_24D4C((char *)(intptr_t)dword_19A0C4, v2, v1, 200);
      break;
    case 4:
      LoadLbxMessage_249F9(aJimtextLbx, 19, (char *)dword_19A0C4, 200);
      DecodeMsgPlayer_24D30((char *)(intptr_t)dword_19A0C4, (uint8_t)byte_19A0D8[(uint8_t)byte_19A0DD], 200);
      break;
    case 5:
      v0 = 20;
LABEL_3:
      LoadLbxMessage_249F9(aJimtextLbx, v0, (char *)dword_19A0C4, 200);
      break;
    case 6:
      LoadLbxMessage_249F9(aJimtextLbx, 21, (char *)dword_19A0C4, 200);
      if ( word_19A0E2 == 2 )
      {
        LoadLbxMessage_249F9(aJimtextLbx, 22, (char *)v4, 80);
        DecodeMsgPlayer_24D30((char *)v4, (uint8_t)byte_19A0DC, 80);
        v4[0] = dword_19A0C4;
        v3 = (char *)(dword_19A0C4 - 1);
        do
          ++v3;
        while ( *v3 );
        strcpy(v3, (char *)v4);
      }
      break;
    default:
      break;
  }
  return;   /* wave 184: 156CD is the epilogue */
}
// 24D4C: using guessed type int DecodeMsgPlayerNum_24D4C(_DWORD, _DWORD, _DWORD, _DWORD);
// 19A0C4: using guessed type int dword_19A0C4;
// 19A0D4: using guessed type int16_t word_19A0D4;
// 19A0D9: using guessed type char byte_19A0D9;
// 19A0DA: using guessed type char byte_19A0DA;
// 19A0DD: using guessed type char byte_19A0DD;
// 19A0DE: using guessed type char byte_19A0DE;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (00015DF8) --------------------------------------------------------
int sub_15DF8()
{
  int v0; // eax
  int v1 = 0; // eax
  int result; // eax
  int v3; // kr00_4

  v0 = (2 * word_19A0D6 + 2) / 3;
  if ( word_19A0C8[0] >= v0 )
  {
    byte_19A0DD = 0;
    byte_19A0DE = 4;
    if ( (uint8_t)byte_19A0D8[0] == currentPlayer_19999C )
    {
LABEL_3:
      word_19A0E2 = 2;
      goto LABEL_9;
    }
    goto LABEL_4;
  }
  if ( word_19A0CA >= v0 )
  {
    byte_19A0DD = 1;
    byte_19A0DE = 4;
    if ( (uint8_t)byte_19A0D9 == currentPlayer_19999C )
      goto LABEL_3;
LABEL_4:
    word_19A0E2 = 3;
    goto LABEL_9;
  }
  byte_19A0DE = 5;
LABEL_9:
  ShowCouncilResult_15BE9();
  CouncilWaitForClick_153A0();
  LOBYTE(v1) = byte_19A0DE;
  v3 = v1;
  result = (uint8_t)byte_19A0DE;
  switch ( byte_19A0DE )
  {
    case 0:
      byte_19A0DE = 1;
      break;
    case 1:
      byte_19A0DE = 2;
      break;
    case 4:
    case 5:
    case 6:
      byte_19A0DE = 99;
      break;
    default:
      result = v3;
      break;
  }
  return result;
}
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A0C8: using guessed type int16_t word_19A0C8[];
// 19A0CA: using guessed type int16_t word_19A0CA;
// 19A0D6: using guessed type int16_t word_19A0D6;
// 19A0D9: using guessed type char byte_19A0D9;
// 19A0DD: using guessed type char byte_19A0DD;
// 19A0DE: using guessed type char byte_19A0DE;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (00015EBC) --------------------------------------------------------
void sub_15EBC()
{
  int16_t i; // cx
  int16_t v1; // ax
  int16_t v2; // si
  _BOOL2 v3; // di
  int16_t v4; // ax
  int16_t v5; // bx
  uint8_t v6; // al

  for ( i = 0; i < (uint8_t)byte_19A0DB; ++i )
  {
    v1 = (uint8_t)byte_19A030[i];
    if ( v1 != currentPlayer_19999C && v1 != (uint8_t)byte_19A0D8[0] && v1 != (uint8_t)byte_19A0D9 )
    {
      v2 = (uint8_t)byte_19A030[i];
      v3 = sub_16021((uint8_t)byte_19A0D8[0], v2, (uint8_t)byte_19A0D9);
      v4 = sub_16021((uint8_t)byte_19A0D9, v2, (uint8_t)byte_19A0D8[0]);
      if ( v3 )
      {
        LOBYTE(v4) = v4 != 1;
      }
      else if ( v4 )
      {
        LOBYTE(v4) = 2;
      }
      v5 = word_19A020[i];
      byte_19A0DA = byte_19A030[i];
      word_19A0D4 = v5;
      sub_161E4(v4, byte_19A0DA);
    }
  }
  if ( (uint8_t)byte_19A0D8[0] != currentPlayer_19999C )
  {
    word_19A0D4 = word_19A0B4;
    byte_19A0DA = byte_19A0D8[0];
    sub_161E4(word_19A0B4 != 0, byte_19A0D8[0]);
  }
  if ( (uint8_t)byte_19A0D9 != currentPlayer_19999C )
  {
    if ( word_19A0B6 )
      v6 = 2;
    else
      v6 = 0;
    word_19A0D4 = word_19A0B6;
    byte_19A0DA = byte_19A0D9;
    sub_161E4(v6, byte_19A0D9);
  }
  CouncilVoteDialog_1633C();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x156CE je epilog funkce */
}
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A020: using guessed type int16_t word_19A020[];
// 19A0B4: using guessed type int16_t word_19A0B4;
// 19A0B6: using guessed type int16_t word_19A0B6;
// 19A0D4: using guessed type int16_t word_19A0D4;
// 19A0D9: using guessed type char byte_19A0D9;
// 19A0DA: using guessed type char byte_19A0DA;
// 19A0DB: using guessed type char byte_19A0DB;


//----- (00016021) --------------------------------------------------------
_BOOL2 sub_16021( int a1, int a2, int a3)
{
  int v6; // ebx
  char *v7; // eax
  int v8 = 0; // edx
  int v10; // [esp+0h] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v6 = (uint8_t*)players_197F98 + 3753 * a2;
  v10 = a1;
  v7 = (char *)(v6 + a1);
  if ( v7[1575] < 4 )
  {
    if ( v7[1575] == 2 )
    {
      LOWORD(v8) = 200;
    }
    else
    {
      LOWORD(v8) = 2 * v7[2030] + v7[1751] + v7[1559] - 20 * *(_WORD *)(v6 + 2 * v10 + 2087);
      if ( *(char *)(a3 + v6 + 1575) >= 4 )
        LOWORD(v8) = v8 + 100;
      if ( sub_78398() == a1 )
        LOWORD(v8) = v8 + 40;
      if ( (uint8_t)players_197F98[a1].traits[20] == 1 )
        LOWORD(v8) = v8 + 40;
      if ( (uint8_t)players_197F98[a1].traits[19] == 1 )
        LOWORD(v8) = v8 - 100;
      if ( players_197F98[a1].techs[200] == 3 )
        LOWORD(v8) = v8 + 30;
      if ( (int8_t)players_197F98[a2].unknown3680[17] == a1 )
        LOWORD(v8) = v8 + 50;
      if ( *(_BYTE *)(a1 + 3753 * a2 + (uint8_t*)players_197F98 + 1575) == 1 )
        LOWORD(v8) = v8 + 50;
      if ( *(_BYTE *)(a1 + 3753 * a2 + (uint8_t*)players_197F98 + 1583) )
        LOWORD(v8) = v8 + 25;
      if ( *(_BYTE *)(a1 + (uint8_t*)players_197F98 + 3753 * a2 + 1591) )
        LOWORD(v8) = v8 + 25;
      if ( players_197F98[a1].objective == 100 && (uint8_t)difficulty_199CB0 > 2u )
        v8 = 6 * (int16_t)v8 / ((uint8_t)difficulty_199CB0 + 6);
    }
  }
  else
  {
    LOWORD(v8) = -1;
  }
  return (int)Random_1247A0(0xC8u) <= (int16_t)v8;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000161E4) --------------------------------------------------------
void sub_161E4( unsigned int a1, unsigned int a2)
{
  int v2; // ebx
  int v3; // esi
  char v4; // al

  if ( a1 )
  {
    if ( a1 <= 1u )
    {
      byte_19A0DE = 2;
      word_19A0C8[0] += word_19A0D4;
      byte_19A0DD = 0;
      AddRelationEvent_4E3B5(24, a2, (uint8_t)byte_19A0D8[0], 16, 0, 0);
      AddRelationEvent_4E3B5(-12, a2, (uint8_t)byte_19A0D9, 9, 0, 0);
      v2 = 3753 * a2;
      v3 = (uint8_t*)players_197F98;
      v4 = byte_19A0D8[0];
    }
    else
    {
      if ( a1 != 2 )
        goto LABEL_9;
      byte_19A0DE = 2;
      word_19A0CA += word_19A0D4;
      byte_19A0DD = 1;
      AddRelationEvent_4E3B5(24, a2, (uint8_t)byte_19A0D9, 16, 0, 0);
      v3 = 3753 * a2;
      AddRelationEvent_4E3B5(-12, a2, (uint8_t)byte_19A0D8[0], 9, 0, 0);
      v2 = (uint8_t*)players_197F98;
      v4 = byte_19A0D9;
    }
    *(_BYTE *)(v3 + v2 + 3697) = v4;
  }
  else
  {
    byte_19A0DE = 3;
    AddRelationEvent_4E3B5(-6, a2, (uint8_t)byte_19A0D9, 0, 0, 0);
    AddRelationEvent_4E3B5(-6, a2, (uint8_t)byte_19A0D8[0], 0, 0, 0);
    players_197F98[a2].unknown3680[17] = -1;
  }
LABEL_9:
  ShowCouncilResult_15BE9();
  CouncilWaitForClick_153A0();
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A0C8: using guessed type int16_t word_19A0C8[];
// 19A0CA: using guessed type int16_t word_19A0CA;
// 19A0D4: using guessed type int16_t word_19A0D4;
// 19A0D9: using guessed type char byte_19A0D9;
// 19A0DD: using guessed type char byte_19A0DD;
// 19A0DE: using guessed type char byte_19A0DE;


//----- (0001633C) --------------------------------------------------------
void CouncilVoteDialog_1633C()
{
  int v0; // ecx
  int16_t v1; // ax
  char v2; // dl
  int v3; // eax
  int v4; // ebx
  int v5; // eax
  int v6; // ebx
  uint16_t v7; // ax
  int v8; // eax
  char v9; // dl
  char v10[25]; // [esp+0h] [ebp-1Eh] BYREF
  char v11[25]; // [esp+19h] [ebp-5h] BYREF
  char v12[50]; // [esp+32h] [ebp+14h] BYREF
  char v13[48]; // [esp+64h] [ebp+46h] BYREF
  _BYTE v14[4]; // [esp+94h] [ebp+76h] BYREF
  int v15; // [esp+98h] [ebp+7Ah] BYREF
  int16_t v16; // [esp+9Ch] [ebp+7Eh]

  AssignAutoFunction_1191CA((int)DrawCouncilScreen_15421, 2);
  v0 = (int16_t)players_197F98[(uint8_t)currentPlayer_19999C].totalPop % 10;
  v1 = (int16_t)players_197F98[(uint8_t)currentPlayer_19999C].totalPop / 10;
  v16 = 0;
  if ( v0 )
    ++v1;
  word_19A0D4 = v1;
  v2 = byte_178A24;
  byte_19A0DA = currentPlayer_19999C;
  v3 = 0;
  do
  {
    v4 = 25 * (int16_t)v3++;
    v10[v4] = v2;
  }
  while ( (int16_t)v3 < 4 );
  LoadLbxMessage_249F9(aJimtextLbx, 23, v13, 45);
  DecodeMsgNum_24E08(v13, word_19A0D4, 45);
  if ( (uint8_t)byte_19A0D8[0] == currentPlayer_19999C )
    LoadLbxMessage_249F9(aJimtextLbx, 24, v10, 25);
  else
    sprintf(v10, "  %s", (char *)((uint8_t*)players_197F98 + 3753 * (uint8_t)byte_19A0D8[0] + 1));
  if ( (uint8_t)byte_19A0D9 == currentPlayer_19999C )
    LoadLbxMessage_249F9(aJimtextLbx, 24, v11, 25);
  else
    sprintf(v11, "  %s", (char *)(3753 * (uint8_t)byte_19A0D9 + (uint8_t*)players_197F98 + 1));
  LoadLbxMessage_249F9(aJimtextLbx, 25, v12, 25);
  v5 = 0;
  do
  {
    v6 = (int16_t)v5++;
    v14[v6] = 1;
  }
  while ( (int16_t)v5 < 4 );
  SetFontEffectColors_120DED(0, 0);
  SetFontStyle_120BB5(4, (int)&unk_180CBC);
  SetFontColors2_120EB9((int)&unk_180CC4);
  SetFontLineSpacing_120E24(4);
  *(_BYTE *)dword_19A0C4 = byte_178A24;
  v15 = 0;
  v7 = RunListMenu_11C4C1(214, 388, 180, (int)v13, v10, 25, (int16_t *)&v15, (int)v14, 17, 0, 0, 0, 0);
  if ( !v7 )
  {
    byte_19A0DC = byte_19A0D8[0];
    v8 = (uint8_t*)players_197F98 + 3753 * byte_19A0DA;
    v9 = byte_19A0D8[0];
    v16 = 1;
LABEL_18:
    *(_BYTE *)(v8 + 3697) = v9;
    goto LABEL_21;
  }
  if ( v7 <= 1u )
  {
    byte_19A0DC = byte_19A0D9;
    v8 = (uint8_t*)players_197F98 + 3753 * byte_19A0DA;
    v9 = byte_19A0D9;
    v16 = 2;
    goto LABEL_18;
  }
  if ( v7 == 2 )
  {
    v16 = 0;
    players_197F98[byte_19A0DA].unknown3680[17] = -1;
  }
LABEL_21:
  sub_161E4(v16, currentPlayer_19999C);
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  byte_19A0DA = -1;
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 178A24: using guessed type char byte_178A24;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A0C4: using guessed type int dword_19A0C4;
// 19A0D4: using guessed type int16_t word_19A0D4;
// 19A0D9: using guessed type char byte_19A0D9;
// 19A0DA: using guessed type char byte_19A0DA;
// 19A0DC: using guessed type char byte_19A0DC;


//----- (0001660B) --------------------------------------------------------
int16_t CouncilAcceptRulingDialog_1660B(int16_t *a1)
{
  int v1; // eax
  int v2; // ecx
  int16_t v3; // ax
  int16_t v4; // ax
  char v5; // al
  int16_t i; // bx
  char v8[25]; // [esp+0h] [ebp-12h] BYREF
  char v9[75]; // [esp+19h] [ebp+7h] BYREF
  char v10[40]; // [esp+64h] [ebp+52h] BYREF
  _BYTE v11[4]; // [esp+8Ch] [ebp+7Ah] BYREF
  int v12; // [esp+90h] [ebp+7Eh] BYREF

  AssignAutoFunction_1191CA((int)DrawCouncilScreen_15421, 2);
  if ( word_19A0E2 != 1 )
  {
    *(_BYTE *)dword_19A0C4 = byte_178A24;
    SetFontEffectColors_120DED(0, 0);
    SetFontStyle_120BB5(4, (int)&unk_180CBC);
    SetFontColors2_120EB9((int)&unk_180CC4);
    SetFontLineSpacing_120E24(4);
    LoadLbxMessage_249F9(aJimtextLbx, 26, v8, 25);
    LoadLbxMessage_249F9(aJimtextLbx, 27, v9, 25);
    LoadLbxMessage_249F9(aJimtextLbx, 28, v10, 40);
    v9[25] = byte_178A24;
    v1 = 0;
    do
    {
      v2 = (int16_t)v1++;
      v11[v2] = 1;
    }
    while ( (int16_t)v1 < 4 );
    v12 = 0;
    v3 = RunListMenu_11C4C1(214, 388, 180, (int)v10, v8, 25, (int16_t *)&v12, (int)v11, 17, 0, 0, 0, 0);
    if ( v3 )
    {
      if ( v3 == 1 )
      {
        byte_19A0DE = 6;
        if ( word_19A0E2 == 2 )
        {
          if ( (uint8_t)byte_19A0D8[0] == currentPlayer_19999C )
            v5 = byte_19A0D9;
          else
            v5 = byte_19A0D8[0];
        }
        else
        {
          v5 = byte_19A0D8[(uint8_t)byte_19A0DD];
        }
        byte_19A0DC = v5;
        ShowCouncilResult_15BE9();
        CouncilWaitForClick_153A0();
        switch ( byte_19A0DE )
        {
          case 0:
            byte_19A0DE = 1;
            break;
          case 1:
            byte_19A0DE = 2;
            break;
          case 4:
          case 5:
          case 6:
            byte_19A0DE = 99;
            break;
          default:
            break;
        }
        for ( i = 0; i < numPlayers_199998; ++i )
        {
          if ( i != (uint8_t)byte_19A0DC
            && i != currentPlayer_19999C
            && !players_197F98[i].eliminated
            && IsIndependentOf_E4CD2(i, (uint8_t)byte_19A0DC) )
          {
            SubmitToPlayer_E4D06(i, (uint8_t)byte_19A0DC);
          }
        }
        sub_E4DC9();
        CancelTradeTreaty_519AC((uint8_t)byte_19A0DC, currentPlayer_19999C);
        CancelResearchTreaty_5175B((uint8_t)byte_19A0DC, currentPlayer_19999C);
        CancelTribute_51C02((uint8_t)byte_19A0DC, currentPlayer_19999C);
        BreakTreaty_5138E((uint8_t)byte_19A0DC, currentPlayer_19999C);
        DeclareWar_51078((uint8_t)byte_19A0DC, currentPlayer_19999C);
      }
    }
    else
    {
      v4 = (uint8_t)byte_19A0D8[(uint8_t)byte_19A0DD];
      byte_19A0DE = 99;
      word_19A0E0 = v4;
      if ( v4 == currentPlayer_19999C )
      {
        CouncilRulingScreen_169C9(a1);
        PlayWinFinale_C66BD();
      }
      players_197F98[word_19A0E0].unknown495[2] = 1;
    }
  }
  DeactivateAutoFunction_119281();
  return ClearFields_11C2F0();
}
// 178A24: using guessed type char byte_178A24;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A0C4: using guessed type int dword_19A0C4;
// 19A0D9: using guessed type char byte_19A0D9;
// 19A0DC: using guessed type char byte_19A0DC;
// 19A0DD: using guessed type char byte_19A0DD;
// 19A0DE: using guessed type char byte_19A0DE;
// 19A0E0: using guessed type int16_t word_19A0E0;
// 19A0E2: using guessed type int16_t word_19A0E2;


//----- (000168AF) --------------------------------------------------------
int CheckCouncilMeeting_168AF(int16_t *a1)
{
  int16_t v1; // dx
  int16_t v2; // bx
  int16_t i; // ax
  int16_t j; // ax
  int result; // eax
  int v6 = 0; // eax

  v1 = 0;
  v2 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( !players_197F98[i].eliminated )
      ++v1;
  }
  for ( j = 0; j < numStars_19999A; ++j )
  {
    if ( stars_19306C[j].owner != -1 )
      ++v2;
  }
  result = stardate_192FD8 - 35000;
  if ( stardate_192FD8 - 35000 >= 25 && (result >= nextCouncilStardate_19A0E4 || !word_19A0E2) && v1 > 2 )
  {
    result = numStars_19999A / 2;
    if ( v2 >= result )
    {
      CouncilScreen_15239(a1);
      LOWORD(v6) = stardate_192FD8;
      result = v6 - 34975;
      nextCouncilStardate_19A0E4 = result;
    }
  }
  return result;
}
// 192FD8: using guessed type int stardate_192FD8;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19A0E4: using guessed type int16_t nextCouncilStardate_19A0E4;


//----- (0001695A) --------------------------------------------------------
char DrawCouncilVotes_1695A()
{
  LoadLbxMessage_249F9(aJimtextLbx, 11, (char *)dword_19A0B8, 30);
  LoadLbxMessage_249F9(aJimtextLbx, 12, (char *)dword_19A0BC, 30);
  LoadLbxMessage_249F9(aJimtextLbx, 13, (char *)dword_19A0CC, 30);
  return LoadLbxMessage_249F9(aJimtextLbx, 14, (char *)dword_19A0D0, 30);
}
// 19A0B8: using guessed type int dword_19A0B8;
// 19A0BC: using guessed type int dword_19A0BC;
// 19A0CC: using guessed type int dword_19A0CC;
// 19A0D0: using guessed type int dword_19A0D0;


//----- (000169C9) --------------------------------------------------------
int16_t CouncilRulingScreen_169C9(int16_t *a1)
{
  int v1; // eax
  int v2; // edx
  int16_t v3; // ax
  int16_t i; // bx
  int16_t result; // ax

  v1 = 0;
  do
  {
    v2 = (int16_t)v1++;
    byte_19A0A0[v2] = -1;
  }
  while ( (int16_t)v1 < 20 );
  AssignAutoFunction_1191CA((int)DrawCouncilRulingScreen_16AD2, 2);
  v3 = (uint8_t)byte_19A0D8[byte_19A0DD == 0];
  for ( i = 0; ; ++i )
  {
    CouncilRaceSpeech_16A3F(v3, 0, a1);
    result = (uint8_t)byte_19A0DB;
    if ( i >= (uint8_t)byte_19A0DB )
      break;
    byte_19A030[i] += 100;
    v3 = (uint8_t)byte_19A030[i] - 100;
  }
  return result;
}
// 19A0DB: using guessed type char byte_19A0DB;
// 19A0DD: using guessed type char byte_19A0DD;


//----- (00016A3F) --------------------------------------------------------
void CouncilRaceSpeech_16A3F( int a1, int a2, int16_t *a3)
{
  int v4; // edx
  _BOOL2 v5; // si
  unsigned int v6; // edx
  int v7; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  GetRandomCouncilMessage_16BFC();
  v4 = (int16_t)(players_197F98[a1].picture + 184);
  v5 = 0;
  sub_12D1C5((int)aCouncilLbx, v4, 1, a2);
  while ( !v5 )
  {
    MarkTime_12C2A0();
    ClearFields_11C2F0();
    v6 = AddHiddenField_11438B(0, 0, 639, 479, &byte_178A24, 0);
    v5 = (uint16_t)GetInput_1171AB(v6, v6, 639, 479) == (uint16_t)v6;
    if ( !v5 )
    {
      DrawCouncilRulingScreen_16AD2(a3);
      TogglePagesWithAudio_1077D(0, v6, 639, a3);
      ReleaseTime_12C2C6(2);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x16338 je epilog funkce */
}
// 178A24: using guessed type char byte_178A24;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (00016AD2) --------------------------------------------------------
void DrawCouncilRulingScreen_16AD2(int16_t *a1)
{
  int16_t i; // cx
  int v2; // eax
  _WORD v3[6]; // [esp+0h] [ebp-18h]
  _WORD v4[6]; // [esp+Ch] [ebp-Ch]

  v3[0] = 44;
  v3[1] = 520;
  v3[2] = 143;
  v3[3] = 444;
  v3[4] = 215;
  v3[5] = 377;
  v4[0] = 96;
  v4[1] = 100;
  v4[2] = 148;
  v4[3] = 149;
  v4[4] = 169;
  v4[5] = 168;
  SetPageOff_124D41();
  SetFontEffectColors_120DED(0, 0);
  if ( byte_199BE2 == 1 )
  {
    sub_12D408(0);
    if ( !sub_12D745(0) )
      sub_12D88F(0, 1);
    sub_12D408(1);
  }
  for ( i = 0; i < (uint8_t)byte_19A0DB; ++i )
  {
    if ( (uint8_t)byte_19A030[i] < 0x64u )
      FlicDraw_12A478(v3[i], v4[i], dword_19A080[i]);
  }
  SetFontEffectColors_120DED(0, 0);
  SetFontStyleOutline_120D79(4, (int)&unk_180CBC);
  /* wave 182: 0x14C4F - y = 470 - lines, x = 55, width 550 */
  PrintWrappedTextEx_103915(2, 55, (int16_t)(470 - MeasureTextHeight_103952(550, dword_19A0C4, 550)), dword_19A0C4, 550);
  v2 = PlayMusic_24677(119, -1, 1);
  ServiceAudioTick_FE8BE(v2, -1, 1, a1);
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 103952: using guessed type int MeasureTextHeight_103952(_DWORD, _DWORD, _DWORD);
// 199BE2: using guessed type char byte_199BE2;
// 19A080: using guessed type int dword_19A080[];
// 19A0C4: using guessed type int dword_19A0C4;
// 19A0DB: using guessed type char byte_19A0DB;


//----- (00016BFC) --------------------------------------------------------
_DWORD *GetRandomCouncilMessage_16BFC()
{
  int16_t v0; // dx

  do
    v0 = Random_1247A0(0xEu) - 1;
  while ( byte_19A0A0[v0] != -1 );
  byte_19A0A0[v0] = v0;
  return LbxLoadRecordsTo_126C91((int)aCouncmsgLbx, (int16_t)(14 * (uint8_t)language_199CAE + v0), dword_19A0C4, 0, 1u, 200);
}
// 199CAE: using guessed type char language_199CAE;
// 19A0C4: using guessed type int dword_19A0C4;


