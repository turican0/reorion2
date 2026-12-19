#include <stdarg.h>
#include "orion_common.h"

/* research (0x10CBDF - 0x10FA95) */

//----- (0010CBDF) --------------------------------------------------------
int sub_10CBDF( int a1, int16_t *a2)
{
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  *a2 = 0;
  if ( a1 == word_1AD490 )
    return dword_1AD398;
  v4 = dword_1AD330;
  while ( *a2 < word_199934 )
  {
    if ( a1 == *(_WORD *)(v4 + 54) )
      return v4 + 12;
    v4 += 84;
    ++*a2;
  }
  return 0;
}
// 199934: using guessed type int16_t word_199934;
// 1AD330: using guessed type int dword_1AD330;
// 1AD398: using guessed type int dword_1AD398;
// 1AD490: using guessed type int16_t word_1AD490;


//----- (0010CC4D) --------------------------------------------------------
void sub_10CC4D(int16_t *a1)
{
  int16_t *v2; // ecx
  _BYTE v3[16]; // [esp+0h] [ebp-10h] BYREF

  sub_10CFD7(dword_1AD39C);
  v2 = (int16_t *)(intptr_t)*(uint32_t *)(dword_1AD39C + 24);
  AddPictureToBitmap_12F7E6(1, 1, a1, v2);
  if ( word_1AD492 > 1 )
  {
    SetFontStyleOutline_120D79(2, (int)&unk_1840AF);
    itoa(word_1AD492, v3, 10, v2);
    PrintToBitmap_122A6E(8, 4, (int)v3, *(_DWORD *)(dword_1AD39C + 24));
  }
  CancelColonistPick_C0ABC();
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;


//----- (0010CCC5) --------------------------------------------------------
void sub_10CCC5(int a1)
{
  int v1; // esi
  int v2; // edx
  int v3; // edx
  int16_t v4; // cx
  int16_t v5; // bx

  if ( *(_WORD *)(dword_1AD39C + 12) )
  {
    v1 = *(uint16_t *)(dword_1AD39C + 12);
    v2 = *(uint16_t *)(a1 + 12);
    if ( v2 + v1 > 63 )
    {
      LOWORD(v1) = 63 - v2;
      word_1AD492 = *(_WORD *)(dword_1AD39C + 12) - (63 - v2);
    }
    v3 = dword_1AD39C;
    v4 = v1;
    if ( (uint16_t)v1 > *(_WORD *)(dword_1AD39C + 12) )
      v4 = *(_WORD *)(dword_1AD39C + 12);
    if ( v4 )
    {
      *(_WORD *)(a1 + 12) += v4;
      v5 = *(_WORD *)(v3 + 16);
      *(_WORD *)(v3 + 12) -= v4;
      *(_WORD *)(a1 + 16) = v5;
      *(_DWORD *)(a1 + 20) = *(_DWORD *)(v3 + 20);
      sub_10CDD8((_WORD *)a1);
      sub_10CDD8((_WORD *)v3);
    }
    if ( *(_WORD *)(dword_1AD39C + 12) )
      sub_10CC4D((int16_t *)dword_1AD32C);
    else
      sub_24E96(dword_1AD328);
  }
}
// 1AD328: using guessed type int dword_1AD328;
// 1AD32C: using guessed type int dword_1AD32C;
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;


//----- (0010CD65) --------------------------------------------------------
void sub_10CD65(int a1, int16_t *a2)
{
  int v4; // eax
  int16_t v5; // cx
  int v6; // edx
  int16_t v7; // bx

  v4 = dword_1AD39C;
  v5 = word_1AD492;
  v6 = a1;
  if ( (uint16_t)word_1AD492 > *(_WORD *)(a1 + 12) )
    v5 = *(_WORD *)(a1 + 12);
  if ( v5 )
  {
    *(_WORD *)(dword_1AD39C + 12) += v5;
    v7 = *(_WORD *)(a1 + 16);
    *(_WORD *)(v6 + 12) -= v5;
    *(_WORD *)(v4 + 16) = v7;
    *(_DWORD *)(v4 + 20) = *(_DWORD *)(v6 + 20);
    sub_10CDD8((_WORD *)v4);
    sub_10CDD8((_WORD *)v6);
  }
  sub_10CC4D(a2);
}
// 1AD39C: using guessed type int dword_1AD39C;
// 1AD492: using guessed type int16_t word_1AD492;


//----- (0010CDC1) --------------------------------------------------------
int sub_10CDC1(int a1)
{
  return CreateBlankPicture_12D8F5(187, 25, *(_DWORD *)(a1 + 24));
}


//----- (0010CDD8) --------------------------------------------------------
int16_t sub_10CDD8(_WORD *a1)
{
  int16_t v2; // cx
  int16_t v3; // cx
  int v4; // esi
  int v5; // eax
  uint16_t v6; // si
  int16_t result; // ax

  v2 = a1[2] - *a1;
  a1[4] = a1[3] - a1[1] + 1;
  v3 = v2 + 1;
  if ( a1[6] <= 1u )
  {
    result = a1[8];
    a1[9] = result;
    a1[5] = result;
  }
  else
  {
    v4 = (uint16_t)a1[8];
    v5 = (v3 - v4) / ((int16_t)a1[6] - 1);
    if ( (int16_t)v5 > v4 )
      LOWORD(v5) = a1[8];
    if ( (v5 & 0x8000u) != 0 )
      LOWORD(v5) = 0;
    a1[9] = v5;
    v6 = a1[8] + (a1[6] - 1) * a1[9];
    result = v3;
    a1[5] = v6;
    if ( v6 > v3 )
      a1[5] = v3;
  }
  return result;
}


//----- (0010CE64) --------------------------------------------------------
int16_t sub_10CE64(int a1, int a2, int a3, _WORD *a4, int a5)
{
  *(_WORD *)a1 = *(_WORD *)a2;
  *(_WORD *)(a1 + 2) = *(_WORD *)(a2 + 2);
  *(_WORD *)(a1 + 4) = *(_WORD *)(a2 + 4);
  *(_WORD *)(a1 + 6) = *(_WORD *)(a2 + 6);
  *(_WORD *)(a1 + 8) = *(_WORD *)(a2 + 8);
  *(_DWORD *)(a1 + 28) = *(_DWORD *)(a2 + 10);
  *(_WORD *)(a1 + 12) = a3;
  if ( a4 )
    *(_WORD *)(a1 + 16) = *a4;
  else
    *(_WORD *)(a1 + 16) = 0;
  *(_DWORD *)(a1 + 20) = a4;
  *(_DWORD *)(a1 + 24) = a5;
  return sub_10CDD8((_WORD *)a1);
}


//----- (0010CEBE) --------------------------------------------------------
int16_t sub_10CEBE(int a1, int a2, unsigned int a3)
{
  int16_t result; // ax

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  result = a2;
  if ( a3 > *(_WORD *)(a1 + 12) )
    a3 = *(_WORD *)(a1 + 12);
  if ( a3 )
  {
    *(_WORD *)(a2 + 12) += a3;
    *(_WORD *)(a1 + 12) -= a3;
    *(_WORD *)(a2 + 16) = *(_WORD *)(a1 + 16);
    *(_DWORD *)(a2 + 20) = *(_DWORD *)(a1 + 20);
    sub_10CDD8((_WORD *)a2);
    return sub_10CDD8((_WORD *)a1);
  }
  return result;
}


//----- (0010CEF6) --------------------------------------------------------
int sub_10CEF6(int16_t *a1, int a2, int a3, int a4)
{
  int16_t v5; // bx
  int v6; // edi
  int v7; // edx
  int16_t v8; // ax
  int v9; // edx
  int v10; // ecx
  int16_t v12; // [esp+0h] [ebp-Ch]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( !a1[6] )
  {
    DrawFrame_1297C3(*a1, a1[1], a1[8], a1[4], 1, a3);
    return 0;
  }
  v5 = a1[5] + *a1 - 1;
  if ( a2 > v5 )
    a2 = a1[5] + *a1 - 1;
  if ( a2 < (int)(uint16_t)*a1 )
    a2 = *a1;
  v6 = (a2 - (uint16_t)*a1) / (uint16_t)a1[9];
  v7 = (uint16_t)a1[6];
  if ( (int16_t)v6 >= v7 )
  {
    LOWORD(v6) = a1[6];
    --v6;
  }
  v8 = v6 * a1[9];
  LOWORD(v7) = a1[6];
  v9 = v7 - v6;
  if ( (int16_t)v9 <= 0 )
    return 0;
  v10 = a1[4];
  v12 = v8 + *a1;
  DrawFrame_1297C3(v12, a1[1], v5 - v12 + 1, v10, 1, a3);
  if ( a4 )
  {
    if ( (int16_t)v9 > 1 )
      PrintNumber_12102B((int16_t)(v12 + 3), (int16_t)(a1[1] + 3), (int16_t)v9, v10);
  }
  return v9;
}


//----- (0010CFD7) --------------------------------------------------------
void sub_10CFD7(int a1)
{
  int16_t v2; // di
  int v3; // [esp+0h] [ebp-4h]

  if ( *(_DWORD *)(a1 + 28) )
    VCALL(a1 + 28, void (*)(void))();
  if ( *(_WORD *)(a1 + 12) )
  {
    v3 = 0;
    v2 = *(_WORD *)a1;
    do
    {
      if ( *(_DWORD *)(a1 + 24) )
        AddPictureToBitmap_12F7E6(v2, *(int16_t *)(a1 + 2), (int16_t *)(intptr_t)*(uint32_t *)(a1 + 20), (int16_t *)(intptr_t)*(uint32_t *)(a1 + 24));
      else
        FlicDraw_12A478(v2, *(_WORD *)(a1 + 2), *(_DWORD *)(a1 + 20));
      ++v3;
      v2 += *(_WORD *)(a1 + 18);
    }
    while ( (int16_t)v3 < (int)*(uint16_t *)(a1 + 12) );
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10BDE6 je epilog funkce */
}


//----- (0010D041) --------------------------------------------------------
int ShowTechStolen_10D041(int a1, int a2)
{
  int16_t v2; // [ebp-104h] (push eax) - one-entry tech list
  char v3[256]; // [ebp-100h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v2 = a1;
  MarkBlock_1112EC(mainPool_192ED4, 0x7C830);
  SetAnimBuffer_12D7B7((int)(intptr_t)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 0x7C830));
  LoadLbxMessage_249F9(aBilltextLbx_2, 2, v3, 256);
  DecodeMsgPlayerTechPlayer_24E73(v3, currentPlayer_19999C, v2, (int16_t)a2, 256);
  ShowTechBreakthrough_10D31C(GetSpyReportLbxName_1034CB(), 1, &v2, v3);
  SetAnimBufferToBackPage_12D78E();
  ReleaseBlock_1113CC(mainPool_192ED4, 1);
  ResetMouseCursor_C0AF4();
  return PlayRandomMapMusic_2484F();
}


//----- (0010D0DA) --------------------------------------------------------
int ShowTechTaken_10D0DA(int16_t *a1, int a2, int a3)
{
  char v3[256]; // [ebp-104h]

  MarkBlock_1112EC(mainPool_192ED4, 0x7C830);
  SetAnimBuffer_12D7B7((int)(intptr_t)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 0x7C830));
  LoadLbxMessage_249F9(aBilltextLbx_2, 3, v3, 256);
  DecodeMsgStar_24E27(v3, (int16_t)a3, 256);
  ShowTechBreakthrough_10D31C(GetTheftReportLbxName_103521(), (uint16_t)a2, a1, v3);
  SetAnimBufferToBackPage_12D78E();
  ReleaseBlock_1113CC(mainPool_192ED4, 1);
  ResetMouseCursor_C0AF4();
  return PlayRandomMapMusic_2484F();
}


//----- (0010D167) --------------------------------------------------------
int ShowTechCaptured_10D167(int a1, int a2)
{
  char v2[256]; // [ebp-104h]
  int16_t v3; // [ebp-4h] - one-entry tech list

  v3 = a2;
  MarkBlock_1112EC(mainPool_192ED4, 0x7C830);
  SetAnimBuffer_12D7B7((int)(intptr_t)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 0x7C830));
  if ( g_orion150 && *Hook150_Eseg(0x23F0DA) != 1 )   /* 1.50 10D1A3: sub_1E2A9D - record 3, the value dword 1E2A5E */
  {
    LoadLbxMessage_249F9(aBilltextLbx_2, 3, v2, 256);
    DecodeMsgStar_24E27(v2, *(int32_t *)Hook150_Ecode(0x1E2A5E), 100);
    ShowTechBreakthrough_10D31C(GetTheftReportLbxName_103521(), 1, &v3, v2);
  }
  else
  {
  LoadLbxMessage_249F9(aBilltextLbx_2, 0, v2, 256);
  DecodeMsgPlayerTech_24D83(v2, currentPlayer_19999C, v3, 256);
  ShowTechBreakthrough_10D31C(sub_103428((int16_t)a1), 1, &v3, v2);
  }
  SetAnimBufferToBackPage_12D78E();
  ReleaseBlock_1113CC(mainPool_192ED4, 1);
  ResetMouseCursor_C0AF4();
  return PlayRandomMapMusic_2484F();
}


//----- (0010D1FC) --------------------------------------------------------
void ShowResearchCompleted_10D1FC( int a1)
{
  type_player *v2; // edx
  uint16_t v3; // si
  int v4; // ecx
  uint16_t v5; // dx
  char *v6; // eax
  int v7; // ebx
  int64_t v8; // rax
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  /* wave 182: v9..v14 are one 256-byte record in the frame (ebp-14Ch) */
  _BYTE blk10D1FC_v9[256];
#define v9 ((int *)(blk10D1FC_v9 + 0))
#define v10 (*(hr_int128_t *)(blk10D1FC_v9 + 72))
#define v11 (*(int64_t *)(blk10D1FC_v9 + 88))
#define v12 (*(int64_t *)(blk10D1FC_v9 + 96))
#define v13 (*(int *)(blk10D1FC_v9 + 104))
#define v14 (*(int *)(blk10D1FC_v9 + 108))
  _BYTE v15[72]; // [esp+100h] [ebp-4Ch] BYREF
  char *v16; // [esp+148h] [ebp-4h]

  v2 = &players_197F98[a1];
  v3 = 0;
  curPlayerPtr_192BD8 = ((int)(intptr_t)v2);
  if ( v2->researchTopic )
  {
    GetResearchFieldName_10F772(v2->researchTopic);
    v4 = curPlayerPtr_192BD8;
    v5 = 0;
    v16 = (char *)&off_17D904 + 23 * *(uint8_t *)(curPlayerPtr_192BD8 + 801) + 10;
    do
    {
      v6 = &v16[2 * v5];
      if ( *(int16_t *)v6 > 0 && *(_BYTE *)(v4 + *(int16_t *)v6 + 279) == 3 )
      {
        v7 = v3++;
        *(_WORD *)&v15[2 * v7 + 64] = *(_WORD *)v6;
      }
      ++v5;
    }
    while ( v5 < 4u );
  }
  if ( v3 )
  {
    LoadLbxMessage_249F9(aBilltextLbx_2, 1, (char *)v9, 250);
    DecodeMsgField_24E3E((char *)v9, *(uint8_t *)(curPlayerPtr_192BD8 + 801), 250);   /* wave 182: 0x10D2B9 */
  }
  else
  {
    LOBYTE(v9[0]) = 0;
  }
  if ( v3 )
  {
    sprintf(v15, "SR_R%x_SC.LBX", players_197F98[a1].picture);
    ShowTechBreakthrough_10D31C((char *)v15, v3, (int16_t *)(v15 + 64), (char *)v9);   /* wave 182: ebx = var_C, ecx = var_14C */
  }
  else
  {
    ClearFields_11C2F0();
    FadeOut_C5BB9();
  }
#undef v9
#undef v10
#undef v11
#undef v12
#undef v13
#undef v14
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17D904: using guessed type _UNKNOWN *off_17D904;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010D31C) --------------------------------------------------------
void ShowTechBreakthrough_10D31C(char *a1, int a2, int16_t *a3, char *a4)
{
  /* wave 182: rewritten from the asm. eax = animation LBX, edx = number of
     techs, ebx = tech list, ecx = scientist text. The frame uses `sub ebp,
     82h`, Hex-Rays took the locals above ebp for 25 arguments. */
  char v4[256]; // var_20E - applications of the tech
  char v5[256]; // var_10E - 4 x "TANM_%03hi.LBX"
  char v6[80]; // var_E - billtext 4
  char v7[20]; // arg_32 - help LBX name
  _DWORD v8; // arg_46 - saved state (GetAutoFunction_107AF)
  int v9; // arg_4A - 1404 B text record
  int v10; // arg_4E - 175x195 picture
  int v11; // arg_52 - 175x195 picture
  int v12; // arg_56 - shown techs
  int v13; // arg_5A - text y
  int v14; // arg_5E - zoom step
  int v15; // arg_62 - techs left
  int v16; // arg_66 - exit button
  char v17; // arg_6A - intro animation done
  char v18; // arg_6E - first pass
  int v19; // esi - SCIENCE.LBX palette / text record
  int v20; // ecx - 600x60 picture
  int16_t v21; // di
  int16_t v22; // dx - clicked button
  int16_t *v23; // edi - current tech
  int v24; // edx
  int v25; // ebx

  GetAutoFunction_107AF(&v8);
  DeactivateHelpList_1196F7();
  DisableClipping_12B65C();
  v15 = a2;
  MarkBlock_1112EC(mainPool_192ED4, a2);
  ClearFields_11C2F0();
  for ( v24 = 0; (uint16_t)v24 < (uint16_t)v15; ++v24 )
    sprintf(&v5[64 * (uint16_t)v24], "TANM_%03hi.LBX", (int16_t)(a3[(uint16_t)v24] & 0x1FF));
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  v19 = (int)(intptr_t)LbxReloadNext_126B42((int)(intptr_t)aScienceLbx, 0, mainPool_192ED4);
  dword_1AD598 = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 917);
  v9 = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1404);
  v11 = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, GetPictureBufferSize_12DAA4(175, 195));
  v10 = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, GetPictureBufferSize_12DAA4(175, 195));
  v20 = (int)(intptr_t)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, GetPictureBufferSize_12DAA4(600, 60));
  sub_1278A3();
  if ( !byte_199BE2 )
    FlicSetFrame_12B753(LbxCacheLoad_127C27((int)(intptr_t)aScienceLbx, 1, lbxCachePool_193174), 5);
  CreateBlankPicture_12D8F5(175, 195, v11);
  CreateBlankPicture_12D8F5(175, 195, v10);
  CreateBlankPicture_12D8F5(600, 60, v20);
  SetFontEffectColors_120DED(0, 240);
  SetFontStyleOutline_120D79(4, (int)(intptr_t)&unk_184144);
  SetMouseList_123E6C((int)(intptr_t)unk_17CF4A, 1);
  FadeOut_C5BB9();
  sub_12D1C5((int)(intptr_t)a1, 0, 1, v20);
  AddHiddenField_11438B(0, 0, 639, 479, (_BYTE *)&unk_17A399, 0);
  v16 = AddHotKey_114C72((_BYTE *)&off_17A39A, 2);
  SetPageOff_124D41();
  AssignAutoFunction_1191CA((int)(intptr_t)nullsub_19, 2);
  CancelColonistPick_C0ABC();
  ClearCursorImage_12E332(0);
  CreateBlankPicture_12D8F5(30, 30, dword_1AD598);
  DrawPictureToBitmap_12F578(dword_1AD598, v19);
  sub_12E1E0(0, 0, (int16_t *)(intptr_t)dword_1AD598, 0);
  SetMouseList_123E6C((int)(intptr_t)defaultMouseList_17CF00, 1);
  LoadLbxMessage_249F9(aBilltextLbx_2, 4, v6, 80);
  LbxCacheLoad_127C27((int)(intptr_t)aScienceLbx, 1, lbxCachePool_193174);
  MarkPaletteChanged_1318D4(0, 255);
  FlicUnpackIfNeeded_12B79D(v19);
  ResetPaletteDarkness_102CDF();
  sub_124C08();
  Fill_128C32(0, 0, 639, 479, 0);
  sub_12D408(1);
  CopyOffToBack_124DEC();
  ResetPaletteDarkness_102CDF();
  sub_113EE2();
  sub_119441();
  for ( v21 = 100; v21 > 0; )   /* 0x10D5E7 fade in */
  {
    PlayMusic_24677(117, -2, 1);
    v21 -= 20;
    MarkTime_12C2A0();
    if ( v21 < 0 )
      v21 = 0;
    MarkPaletteChanged_1318D4(0, 255);
    SetPaletteDarkness_132C80(v21);
    ClearPaletteChanged_131922(0, 255);
    FlicDraw_12A478(0, 0, LbxCacheLoad_127C27((int)(intptr_t)aScienceLbx, 2, lbxCachePool_193174));
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
    ReleaseTime_12C2C6(1);
  }
  SetFadeStart_C5B94(0);
  if ( (uint16_t)a2 )
  {
    v12 = 0;
    v18 = 1;
    v17 = 0;
    v21 = 0;
    v14 = 0;
    v13 = 0;
    for ( ;; )   /* 0x10D684 */
    {
      PlayMusic_24677(117, -2, 1);
      MarkTime_12C2A0();
      v22 = (int16_t)GetInput_1171AB(0, 0, 0, 0);
      if ( v22 || v18 == 1 )
      {
        if ( !(int16_t)v15 || v22 == (int16_t)v16 )
          break;
        sub_10DA98(1, 0, 1, 1);
        v23 = a3;
        v25 = (uint16_t)v12;
        TogglePagesWithAudio_1077D(0, 0, 0, 0);
        sub_12D1C5((int)(intptr_t)&v5[64 * v25], 0, 0, 2 * v25);
        SetPageOff_124D41();
        sub_12D7E3(0);
        ApplyPaletteChanges_131F7B();
        v23 += v25;
        sub_12E0B2(v10, (int16_t *)(intptr_t)v11);
        GetHelpLbxName_A6547(v7);
        v19 = (int)(intptr_t)LbxReloadRecords_126BDD((int)(intptr_t)v7, 0, v9, *v23 & 0x1FF, 1u, 1403);
        CreateBlankPicture_12D8F5(175, 195, v11);
        SetFontStyle_120BB5(3, (int)(intptr_t)&unk_18413C);
        sub_103BE2(2u, 1u, 171, v19, 2, v11);
        v13 = MeasureTextHeightAlt_103CAF(171, v19) + 1;
        SetFontStyle_120BB5(2, (int)(intptr_t)&unk_18413C);
        SetFontLineSpacing_120E24(1);
        if ( (*((uint8_t *)v23 + 1) & 0x40) != 0 )
        {
          ++v12;
          PrintToBitmap_122A6E(2, (int16_t)v13, (int)(intptr_t)v6, v11);
          v24 = (uint16_t)a3[(uint16_t)v12];   /* 0x10D7CB - the next entry is a bit mask */
          v25 = 1;
          v4[0] = 0;
          while ( v24 )
          {
            if ( (v24 & 1) != 0 )
            {
              strcat(v4, (char *)(intptr_t)*(int *)((char *)&off_17FD0B + 15 * (uint16_t)v25));
              strcat(v4, (char *)&off_17A39A + 2);
            }
            v24 >>= 1;
            ++v25;
          }
          sub_103BE2(2u, (int16_t)(v13 + 15), 171, (int)(intptr_t)v4, 2, v11);
        }
        else
        {
          sub_103BE2(2u, (int16_t)v13, 171, v19 + 103, 2, v11);
        }
        v18 = 0;
        ++v12;
        --v15;
        v21 = byte_199BE2 ? 100 : 0;
        v14 = 6;
        do
          sub_10DA98(1, 0, 1, 1);
        while ( GetMouseButtons_124075() );
        sub_119441();
      }
      else
      {
        sub_10DA98(1, 1, 1, 1);
      }
      if ( v17 )   /* 0x10D8C2 zoom the picture in */
      {
        if ( v21 <= 0 )
        {
          FlicDraw_12A478(221, 44, v11);
        }
        else
        {
          sub_12EEE7((int16_t *)(intptr_t)v10, (int16_t *)(intptr_t)v11, v21, (int16_t)v14);
          FlicDraw_12A478(221, 44, v10);
          v21 -= 20;
          if ( (int16_t)v14 > 1 )
            --v14;
        }
      }
      else
      {
        v17 = *(int16_t *)(intptr_t)(LbxCacheLoad_127C27((int)(intptr_t)aScienceLbx, 1, lbxCachePool_193174) + 4) >= 5;
      }
      SetFontEffectColors_120DED(0, 242);
      SetFontStyleOutline_120D79(4, (int)(intptr_t)&unk_184144);
      PrintWrappedTextAltEx_103BC4(0x91u, 0x1A4u, 380, (int)(intptr_t)a4, 2);
      ReleaseTime_12C2C6(1);
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
    }
    /* 0x10D97F closing animation */
    for ( v21 = *(int16_t *)(intptr_t)(LbxCacheLoad_127C27((int)(intptr_t)aScienceLbx, 1, lbxCachePool_193174) + 4) - 1;
          v21 >= 0 && byte_199BE2;
          --v21 )
    {
      MarkTime_12C2A0();
      FlicSetFrame_12B753(LbxCacheLoad_127C27((int)(intptr_t)aScienceLbx, 1, lbxCachePool_193174), v21);
      sub_10DA98(0, 0, 1, 1);
      if ( v21 < 5 )
      {
        sub_12E374((int16_t *)(intptr_t)v10, (int16_t *)(intptr_t)v11, word_18414C[v21], word_184158[v21]);
        FlicDraw_12A478(word_184164[v21], word_18416E[v21], v10);
      }
      else
      {
        FlicDraw_12A478(221, 44, v11);
      }
      ReleaseTime_12C2C6(1);
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      PlayMusic_24677(117, -2, 1);
    }
    sub_10DA98(0, 0, 0, 0);
    TogglePagesWithAudio_1077D(0, 0, 0, 0);
  }
  ReleaseBlock_1113CC(mainPool_192ED4, 0);
  ClearFields_11C2F0();
  sub_119441();
  sub_113F0A();
  SetAutoFunction_107BA((int *)&v8);
  SetFadeStart_C5B94(0);
}


//----- (0010DA98) --------------------------------------------------------
int sub_10DA98(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int v5; // ebx
  int v6; // ebx

  if ( byte_199BE2 )
    v4 = sub_12CAD6(1);
  else
    v4 = SetFileAnimationFrame_12D6B2(18);
  if ( a3 == 1 )
  {
    v5 = LbxCacheLoad_127C27((int)aScienceLbx, 2, lbxCachePool_193174);
    v4 = FlicDraw_12A478(0, 0, v5);
  }
  if ( a2 )
    v4 = sub_12D408(0);
  if ( a4 == 1 )
  {
    v6 = LbxCacheLoad_127C27((int)aScienceLbx, 1, lbxCachePool_193174);
    v4 = FlicDraw_12A478(0, 0, v6);
  }
  return nullsub_19(v4);
}
// 10DB16: using guessed type int nullsub_19(_DWORD);
// 193174: using guessed type int lbxCachePool_193174;
// 199BE2: using guessed type char byte_199BE2;


//----- (0010DB17) --------------------------------------------------------
void sub_10DB17(int a1, int a2, unsigned int a3)
{
  char *v3; // esi
  char *v4; // edi
  int16_t v5; // [esp+0h] [ebp-54h]
  char v6; // [esp+3h] [ebp-51h] BYREF
  int16_t v7[40]; // [esp+4h] [ebp-50h] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_54 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v5 = a1;   /* wave 181: v5 saved by the prologue (push eax) */
  v7[0] = word_17A3A0;
  v3 = GetTechNameWithLevel_10F7A1(a3, currentPlayer_19999C);
  v4 = (char *)v7 - 1;   /* vlna 124: cil je sousedni buffer v7, ne &v6 */
  do
    ++v4;
  while ( *v4 );
  strcpy(v4, v3);
  PrintShrinkToFit_102F10(v5, a2, (int)v7, 213);
}
// 17A3A0: using guessed type int16_t word_17A3A0;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010DB69) --------------------------------------------------------
int sub_10DB69(int a1, int16_t *a2)
{
  _DWORD *v2; // eax

  SavePalette_131970();
  v2 = (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 0x7C830);
  SetAnimBuffer_12D7B7((int)v2);
  ShowResearchCompleted_10D1FC(currentPlayer_19999C);
  if ( g_orion150 )   /* 1.50 10DB91: sub_1E28E2 */
  {
    *((uint8_t *)players_197F98 + 3753 * currentPlayer_19999C + 801) = 0;
    *((uint8_t *)players_197F98 + 3753 * currentPlayer_19999C + 48) = 0;
  }
  ResearchScreen_10DC12_131(0, 255, a1, a2);   /* 1.50 10DB96: not hooked */
  FadeOut_C5BB9();
  RestorePalette_1319A3();
  ResetPaletteDarkness_102CDF();
  ClearPaletteChanged_131922(0, 255);
  DeactivateHelpList_1196F7();
  ResetMouseCursor_C0AF4();
  SetAnimBufferToBackPage_12D78E();
  return PlayRandomMapMusic_2484F();
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010DBCE) --------------------------------------------------------
int16_t ChooseResearchScreen_10DBCE(int a1, int16_t *a2)
{
  int16_t result; // ax

  (_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 4);
  SetPageOff_124D41();
  sub_11E718();
  CopyOffToBack_124DEC();
  ResearchScreen_10DC12(1, 4, a1, a2);
  result = returnScreen_199A10;
  currentScreen_199A08 = returnScreen_199A10;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;


//----- (0010DC12) --------------------------------------------------------
void ResearchScreen_10DC12_131(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // edx
  int16_t v5; // si
  int v6; // eax
  char v7; // bl
  int16_t v8; // cx
  int v9; // edx
  int v10; // ebx
  int v11; // eax
  int v12; // ebx
  _DWORD *v13; // eax
  int v14; // ebx
  int v15; // ebx
  _DWORD *v16; // eax
  int v17; // edx
  int v18; // ebx
  _DWORD *v19; // eax
  int v20; // ebx
  _DWORD *v21; // eax
  int v22; // ebx
  int v23; // ebx
  int v24; // edi
  int v25; // eax
  int v26; // eax
  uint16_t v27; // si
  int16_t *v28; // eax
  int v29; // ebx
  uint64_t v30; // rax
  int16_t v31; // si
  int v32; // ebx
  int v33 = 0; // eax
  int v34; // eax
  int v35; // ecx
  int v36; // eax
  int v37; // edx
  int v38; // eax
  int16_t *v39; // ecx
  int v40; // eax
  int v41; // edx
  int16_t v42; // si
  int v43; // ecx
  char v44; // al
  _BYTE v45[64]; // [esp+0h] [ebp-1Ah] BYREF
  _DWORD *v46; // [esp+40h] [ebp+26h]
  _WORD *v47a[8]; // [esp+44h] [ebp+2Ah] BYREF - v47..v54 of the frame, adjacent (sub_10F409 walks them)
  _WORD *v55; // [esp+74h] [ebp+5Ah]
  int v56; // [esp+78h] [ebp+5Eh] BYREF
  _DWORD *v57; // [esp+7Ch] [ebp+62h]
  int16_t *v58; // [esp+80h] [ebp+66h]
  int v59; // [esp+84h] [ebp+6Ah]
  unsigned int v60; // [esp+88h] [ebp+6Eh]
  int v61; // [esp+8Ch] [ebp+72h]
  int v62; // [esp+90h] [ebp+76h]
  int16_t v63; // [esp+94h] [ebp+7Ah]
  uint8_t v64; // [esp+98h] [ebp+7Eh]

  v64 = a1;
  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  ClearFields_11C2F0();
  sub_124C08();
  GetAutoFunction_107AF(&v56);
  v4 = 0;
  MarkBlock_1112EC(mainPool_192ED4, 0);
  v5 = currentPlayer_19999C;
  do
  {
    v6 = (int16_t)v4;
    v7 = *(_BYTE *)(3753 * v5 + (uint8_t*)players_197F98 + (int16_t)v4++ + 540);
    byte_1AD59C[v6] = v7;
  }
  while ( (int16_t)v4 < 8 );
  v8 = currentPlayer_19999C;
  v9 = 0;
  if ( !g_orion150 )   /* 1.50 10DC7D: jmp loc_10DCA1 */
  do
  {
    v10 = 3753 * v8 + (uint8_t*)players_197F98;
    v11 = (int16_t)v9++;
    ++*(_BYTE *)(v10 + v11 + 540);
  }
  while ( (int16_t)v9 < 8 );
  sub_113E92();
  curPlayerPtr_192BD8 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
  byte_1AD6BA = v64;
  v63 = *(uint8_t *)(curPlayerPtr_192BD8 + 801);
  v58 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3136);
  dword_192BC8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1404);
  ServiceAudioTick_FE8BE(dword_192BC8, 1404, v10, a4);
  if ( v64 == 1 )
  {
    word_1AD6B4 = 80;
    word_1AD6B6 = 0;
    byte_1AD6BB = -17;
    v12 = mainPool_192ED4;
    qmemcpy(&unk_1AD5A4, &unk_18426F, 0x28u);
    v46 = LbxReloadNext_126B42((int)aTechselLbx, 14, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v46, 15, v12, (int16_t *)byte_1AD5CC);
    v47a[0] = LbxReloadNext_126B42((int)aTechselLbx, 15, mainPool_192ED4);
    v47a[1] = LbxReloadNext_126B42((int)aTechselLbx, 16, mainPool_192ED4);
    v13 = LbxReloadNext_126B42((int)aTechselLbx, 17, mainPool_192ED4);
    v14 = mainPool_192ED4;
    v47a[2] = v13;
    v47a[3] = LbxReloadNext_126B42((int)aTechselLbx, 18, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v47a[3], 19, v14, (int16_t *)byte_1AD5CC);
    v47a[4] = LbxReloadNext_126B42((int)aTechselLbx, 19, mainPool_192ED4);
    v47a[5] = LbxReloadNext_126B42((int)aTechselLbx, 20, mainPool_192ED4);
    v15 = mainPool_192ED4;
    v47a[6] = LbxReloadNext_126B42((int)aTechselLbx, 21, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v47a[6], 22, v15, (int16_t *)byte_1AD5CC);
    v16 = LbxReloadNext_126B42((int)aTechselLbx, 22, mainPool_192ED4);
    v17 = 27;
  }
  else
  {
    word_1AD6B4 = 161;
    word_1AD6B6 = 0;
    byte_1AD6BB = -1;
    v18 = mainPool_192ED4;
    qmemcpy(&unk_1AD5A4, &unk_184247, 0x28u);
    v46 = LbxReloadNext_126B42((int)aTechselLbx, 0, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v46, 1, v18, (int16_t *)byte_1AD5CC);
    v47a[0] = LbxReloadNext_126B42((int)aTechselLbx, 1, mainPool_192ED4);
    v19 = LbxReloadNext_126B42((int)aTechselLbx, 2, mainPool_192ED4);
    v20 = mainPool_192ED4;
    v47a[1] = v19;
    v47a[2] = LbxReloadNext_126B42((int)aTechselLbx, 3, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v47a[2], 4, v20, (int16_t *)byte_1AD5CC);
    v47a[3] = LbxReloadNext_126B42((int)aTechselLbx, 4, mainPool_192ED4);
    v21 = LbxReloadNext_126B42((int)aTechselLbx, 5, mainPool_192ED4);
    v22 = mainPool_192ED4;
    v47a[4] = v21;
    v47a[5] = LbxReloadNext_126B42((int)aTechselLbx, 6, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v47a[5], 6, v22, (int16_t *)byte_1AD5CC);
    v47a[6] = LbxReloadNext_126B42((int)aTechselLbx, 7, mainPool_192ED4);
    v16 = LbxReloadNext_126B42((int)aTechselLbx, 8, mainPool_192ED4);
    v17 = 13;
  }
  v23 = mainPool_192ED4;
  v47a[7] = v16;
  v55 = LbxReloadNext_126B42((int)aTechselLbx, v17, mainPool_192ED4);
  ServiceAudioTick_FE8BE((int)v55, v17, v23, (int16_t *)byte_1AD5CC);
  byte_1842BE = byte_1AD6BB;
  if ( v64 == 1 )
  {
    v24 = (int)AddButtonField_1151B0(word_1AD6B4 + 189, word_1AD6B6 + 452, (int)&unk_17A3A4, v55, byte_17A3A2, 40);
    *(_BYTE *)(curPlayerPtr_192BD8 + 801) = 0;
    sub_10EFC3(v58);
    v61 = DrawResearchStatus_10F089((int)v58, *(int *)(curPlayerPtr_192BD8 + 491));   /* vlna 144: asm edx = [dword_18ABD8+1EBh] */
    /* vlna 144: navratovou hodnotu ted bere primo volani vyse */
    *(_BYTE *)(curPlayerPtr_192BD8 + 801) = v63;
  }
  else
  {
    sub_10EFC3(v58);
    v24 = -1;
    if ( *(_BYTE *)(curPlayerPtr_192BD8 + 801) >= 0x4Bu )
      *(_BYTE *)(curPlayerPtr_192BD8 + 801) = 0;
    v61 = DrawResearchStatus_10F089((int)v58, 0);   /* vlna 144: asm `xor edx, edx` */
  }
  word_1AD6B2 = GetFieldCount_113E65();
  v27 = 0;
  do
  {
    v28 = &v58[196 * v27];
    v29 = (int16_t)(*v28 + 215);
    ++v27;
    HIDWORD(v30) = (int16_t)(v28[1] + 18);
    LODWORD(v30) = AddHiddenField_11438B(*v28 - 2, SWORD2(v30), v29, v28[1] + 99, &unk_17A3A4, 0);
    word_1AD6B8 = v30;
  }
  while ( v27 < 8u );
  ServiceAudioTick_FE8BE(v30, SHIDWORD(v30), v29, (int16_t *)v24);
  if ( !(_WORD)v61 )
  {
LABEL_63:
    ReleaseBlock_1113CC(mainPool_192ED4, SHIDWORD(v30));
    v41 = 0;
    SetAutoFunction_107BA(&v56);
    ClearFields_11C2F0();
    v42 = currentPlayer_19999C;
    do
    {
      v43 = (int16_t)v41 + 3753 * v42 + (uint8_t*)players_197F98;
      v44 = byte_1AD59C[(int16_t)v41++];
      *(_BYTE *)(v43 + 540) = v44;
    }
    while ( (int16_t)v41 < 8 );
    DeactivateHelpList_1196F7();
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10E6C1 je epilog funkce */
  }
  v31 = GetFieldCount_113E65();
  v32 = 639;
  sub_10F409((int)v58, v47a);
  LOWORD(v33) = GetFieldCount_113E65();
  v62 = v33 - 1;
  AddHiddenField_11438B(0, 0, 639, 479, &unk_17A3A4, 0);
  dword_1AD698 = (int)v58;
  v30 = sprintf(v45, "SR_R%x_SC.LBX", players_197F98[currentPlayer_19999C].picture);
  ServiceAudioTick_FE8BE(v30, SHIDWORD(v30), 639, (int16_t *)v24);
  if ( !v64 )
  {
    OpenFileAnimation_12C607((int)v45, 0, 639, 479);
    v32 = mainPool_192ED4;
    HIDWORD(v30) = 0;
    v57 = LbxReloadNext_126B42((int)aScienceLbx_0, 0, mainPool_192ED4);
  }
  LODWORD(v30) = v58 + 1568;
  v60 = (unsigned int)(v58 + 1568);
LABEL_19:
  ServiceAudioTick_FE8BE(v30, SHIDWORD(v30), v32, (int16_t *)v24);
  if ( !v64 )
  {
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    if ( players_197F98[currentPlayer_19999C].picture == 7 )
      v34 = 17;
    else
      v34 = 0;
    SetFileAnimationFrame_12D6B2(v34);
    DrawFileAnimationFrame_12C7CC();
    v32 = (int16_t)(word_1AD6B4 + 471);
    HIDWORD(v30) = (int16_t)(word_1AD6B6 + 4);
    Fill_128C32((int16_t)(word_1AD6B4 + 4), SHIDWORD(v30), v32, (int16_t)(word_1AD6B6 + 472), 0);
    FlicUnpackIfNeeded_12B79D((int)v46);
    ApplyPaletteChanges_131F7B();
    FlicUnpackIfNeeded_12B79D((int)v57);
    ApplyPaletteChanges_131F7B();
  }
  sub_117174(5);
  if ( v64 == 1 )
    sub_103A3F();
  else
    sub_103A2D();
  ServiceAudioTick_FE8BE(v30, SHIDWORD(v30), v32, (int16_t *)v24);
  word_19994C = 0;
  AssignAutoFunction_1191CA((int)DrawResearchScreen_10E4B2, 4);
  Fill_128C32(
    (int16_t)(word_1AD6B4 + 4),
    (int16_t)(word_1AD6B6 + 4),
    (int16_t)(word_1AD6B4 + 471),
    (int16_t)(word_1AD6B6 + 472),
    0);
  v32 = (int)v46;
  FlicDraw_12A478(word_1AD6B4, word_1AD6B6, (int)v46);
  v35 = dword_1AD698;
  HIDWORD(v30) = dword_1AD698 + 3136;
  do
  {
    LODWORD(v30) = v35;
    v35 += 392;
    sub_10ED00(v30);
  }
  while ( v35 != HIDWORD(v30) );
  ServiceAudioTick_FE8BE(v30, SHIDWORD(v30), v32, (int16_t *)v24);
  CopyOffToBack_124DEC();
  DrawResearchScreen_10E4B2(v24);
  if ( !v64 )
    sub_24E96((int)v55);
  FadeIn_C5C44();
  sub_131B34();
  LOWORD(v30) = sub_119441();
  ServiceAudioTick_FE8BE(v30, SHIDWORD(v30), v32, (int16_t *)v24);
  while ( 1 )
  {
    if ( !v64 )
    {
      v32 = 1;
      v30 = (unsigned int)PlayMusic_24677(117, -2, 1) | 0xFFFFFFFE00000000LL;
    }
    LODWORD(v30) = GetInput_1171AB(v30, SHIDWORD(v30), v32, v35);
    HIDWORD(v30) = v30;
    if ( word_19994C )
      goto LABEL_19;
    if ( (v30 & 0x8000u) != 0LL )
    {
      HIDWORD(v30) = -(int)v30;
      if ( (int16_t)-(int16_t)v30 < v31 || SWORD2(v30) > (int16_t)v62 )
      {
        LODWORD(v30) = sub_10EF45((int)v58, SWORD2(v30));
        if ( (_DWORD)v30 )
        {
          LODWORD(v30) = dword_1AD698;
          HIDWORD(v30) = dword_1AD698 + 3136;
          do
          {
            if ( *(_BYTE *)((uint32_t)v30 + 6) )   /* wave 182: eax only */
              goto LABEL_43;
            LODWORD(v30) = v30 + 392;
          }
          while ( (_DWORD)v30 != HIDWORD(v30) );
          LODWORD(v30) = HIDWORD(v30) ^ v30;
LABEL_43:
          HIDWORD(v30) = *(uint16_t *)((uint32_t)v30 + 7);   /* wave 182: eax only */
          dword_1AD69C = v30;
          WORD2(v30) = *(_WORD *)((uint32_t)v30 + 2 * HIDWORD(v30) + 382);   /* wave 182: eax only */
          if ( WORD2(v30) )
          {
            sub_10EE6F(v30);
            HIDWORD(v30) = WORD2(v30);
            DrawResearchCost_10F62F(281, SWORD2(v30));
            goto LABEL_19;
          }
        }
        HIDWORD(v30) = 0;
      }
    }
    if ( SWORD2(v30) <= 0 )
    {
      MarkTime_12C2A0();
      DrawResearchScreen_10E4B2(v24);
      LODWORD(v30) = ReleaseTime_12C2C6(2);
      LODWORD(v30) = TogglePagesWithAudio_1077D(v30, SHIDWORD(v30), v32, (int16_t *)v24);
    }
    else if ( SWORD2(v30) <= (int16_t)v24 || SWORD2(v30) >= v31 )
    {
      if ( SWORD2(v30) >= v31 && SWORD2(v30) <= (int16_t)v62 )
      {
        v59 = (uint16_t)(WORD2(v30) - v31);
        v39 = &v58[196 * v59];
        FlicSetFrame_12B753(*(_DWORD *)((char *)v39 + 77), 1);
        v40 = v59;
        v59 = (int16_t)(word_184221[2 * v59] + word_1AD6B6);
        v32 = *(_DWORD *)((char *)v39 + 77);
        FlicDraw_12A478(word_18421F[2 * v40] + word_1AD6B4, v59, v32);
        CopyOffToBack_124DEC();
        HIDWORD(v30) = v64;
        *(int16_t *)((char *)v39 + 75) = 0;
        LODWORD(v30) = DrawResearchCategories_10E6C7((int)v39, SHIDWORD(v30), v32, (int16_t *)v24);
        goto LABEL_19;
      }
    }
    else
    {
      v36 = (int)v58;
      do
      {
        if ( *(_BYTE *)(v36 + 6) )
          goto LABEL_53;
        v36 += 392;
      }
      while ( v36 != v60 );
      v36 ^= v60;
LABEL_53:
      v37 = 3;
      dword_1AD69C = v36;
      do
      {
        MarkTime_12C2A0();
        if ( (v37 & 1) == 0 )
          v38 = sub_10EE6F(dword_1AD69C);
        TogglePagesWithAudio_1077D(v38, v37--, v32, (int16_t *)v24);
        ReleaseTime_12C2C6(4);
      }
      while ( (_WORD)v37 );
      LODWORD(v30) = dword_1AD69C;
      v35 = curPlayerPtr_192BD8;
      *(_BYTE *)(curPlayerPtr_192BD8 + 801) = *(_BYTE *)(dword_1AD69C + 81);
      LOBYTE(v30) = *(_BYTE *)((uint32_t)v30 + 2 * *(uint16_t *)((uint32_t)v30 + 7) + 382);   /* wave 182: eax only */
      HIDWORD(v30) = v24;
      *(_BYTE *)(v35 + 802) = v30;
    }
    if ( WORD2(v30) == (_WORD)v24 )
      goto LABEL_63;
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17A3A2: using guessed type _BYTE byte_17A3A2[2];
// 18421F: using guessed type int16_t word_18421F[];
// 184221: using guessed type int16_t word_184221[15];
// 1842BE: using guessed type char byte_1842BE;
// 192BC8: using guessed type int dword_192BC8;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1AD698: using guessed type int dword_1AD698;
// 1AD69C: using guessed type int dword_1AD69C;
// 1AD6B2: using guessed type int16_t word_1AD6B2;
// 1AD6B4: using guessed type int16_t word_1AD6B4;
// 1AD6B6: using guessed type int16_t word_1AD6B6;
// 1AD6B8: using guessed type int16_t word_1AD6B8;
// 1AD6BA: using guessed type char byte_1AD6BA;
// 1AD6BB: using guessed type char byte_1AD6BB;


//----- (0010E4B2) --------------------------------------------------------
char DrawResearchScreen_10E4B2(int a1)
{
  int16_t v1; // ax
  int16_t v2; // dx
  int v3; // eax
  int v4; // edx

  v1 = (uint16_t)GetHoverField_114177();
  v2 = v1;
  if ( v1 >= word_1AD6B2 && v1 <= word_1AD6B8 )
  {
    dword_1AD69C = 392 * (v1 - word_1AD6B2) + dword_1AD698;
    v2 = *(_WORD *)(dword_1AD69C + 2 * *(uint8_t *)(dword_1AD69C + 107) + 372);
  }
  if ( v2 > 0 )
    sub_10EF45(dword_1AD698, v2);
  v3 = dword_1AD698;
  v4 = dword_1AD698 + 3136;
  while ( !*(_BYTE *)(v3 + 6) )
  {
    v3 += 392;
    if ( v3 == v4 )
    {
      v3 ^= v4;
      break;
    }
  }
  dword_1AD69C = v3;
  sub_10EE6F(v3);
  sub_10E563(dword_1AD69C, a1);
  return sub_131B5D((uint8_t)byte_1AD6BB, 8, 32, 0, 40, 63, 8, 8);
}
// 1AD698: using guessed type int dword_1AD698;
// 1AD69C: using guessed type int dword_1AD69C;
// 1AD6B2: using guessed type int16_t word_1AD6B2;
// 1AD6B8: using guessed type int16_t word_1AD6B8;
// 1AD6BB: using guessed type char byte_1AD6BB;


//----- (0010E563) --------------------------------------------------------
int sub_10E563(int result, int a2)
{
  int v2; // esi
  int v3; // [esp+4h] [ebp-20h]
  int16_t v4; // [esp+Ch] [ebp-18h]
  int16_t v5; // [esp+10h] [ebp-14h]
  int16_t v6; // [esp+14h] [ebp-10h]
  int16_t v7; // [esp+18h] [ebp-Ch]
  int i; // [esp+1Ch] [ebp-8h]
  int16_t v9; // [esp+20h] [ebp-4h]

  v2 = result;
  if ( result && *(_BYTE *)(result + 6) && *(_WORD *)(result + 81) )
  {
    LOWORD(a2) = *(_WORD *)(result + 7);
    v7 = a2 + 1;
    if ( (uint8_t)players_197F98[currentPlayer_19999C].traits[22] == 1
      || *(_WORD *)(result + 81) == 55
      || *(_WORD *)(result + 81) == 57
      || *(_WORD *)(result + 81) == 29
      || *(_WORD *)(result + 81) == 22
      || *(_WORD *)(result + 81) == 28
      || *(_WORD *)(result + 81) == 23 )
    {
      a2 = 0;
      v7 = *(uint8_t *)(result + 107);
    }
    for ( i = a2; ; ++i )
    {
      result = i;
      if ( (int16_t)i >= v7 )
        break;
      v9 = *(_WORD *)(v2 + 364) - 2;
      v4 = *(_WORD *)(v2 + 2 * (int16_t)i + 366) + 5;
      v6 = *(_WORD *)(v2 + 364) - 5;
      v5 = (uint8_t)byte_1AD6BB;
      v3 = (int16_t)(*(_WORD *)(v2 + 364) - 9);
      DrawLine_134D2D(v3, (int16_t)(*(_WORD *)(v2 + 366) - 3), v3, v4, (uint8_t)byte_1AD6BB);
      DrawLine_134D2D(v3, v4, v9, v4, v5);
      DrawLine_134D2D(v6, (int16_t)(v4 - 3), v9, v4, v5);
      DrawLine_134D2D(v6, (int16_t)(v4 + 3), v9, v4, v5);
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1AD6BB: using guessed type char byte_1AD6BB;


//----- (0010E6C7) --------------------------------------------------------
int16_t *DrawResearchCategories_10E6C7(int a1, int a2, int a3, int16_t *a4)
{
  int v4 = 0; // eax
  int v5 = 0; // eax
  int v6 = 0; // eax
  int v7 = 0; // eax
  int v8 = 0; // eax
  _DWORD *v9; // eax
  int v10; // ebx
  _DWORD *v11; // eax
  int v12; // edx
  _DWORD *v13; // eax
  int v14; // ebx
  int v15; // ebx
  _DWORD *v16; // eax
  int v17 = 0; // edx
  int v18; // eax
  _DWORD *v19; // ecx
  int v20; // edx
  _WORD *v21; // ecx
  int v22 = 0; // eax
  int v23; // ecx
  int v24; // esi
  char *v25; // edi
  int v26; // ebx
  int v27; // edx
  int v28 = 0; // eax
  int v29; // eax
  int v30; // ecx
  int v31; // ebx
  int16_t *v32; // edi
  int v33; // edx
  int v34; // eax
  int v35; // esi
  int v36; // eax
  _DWORD *v37; // ebx
  int v38; // eax
  int v40; // [esp+0h] [ebp-56h]
  char v41[116]; // [esp+4h] [ebp-52h] BYREF
  _DWORD *v42; // [esp+78h] [ebp+22h]
  _DWORD *v43; // [esp+7Ch] [ebp+26h]
  _WORD *v44; // [esp+80h] [ebp+2Ah]
  _WORD *v45; // [esp+84h] [ebp+2Eh]
  char v46; // [esp+8Bh] [ebp+35h] BYREF
  int16_t v47[16]; // [esp+8Ch] [ebp+36h] BYREF
  int v48; // [esp+ACh] [ebp+56h] BYREF
  _DWORD *v49; // [esp+B0h] [ebp+5Ah]
  char *v50; // [esp+B4h] [ebp+5Eh]
  char *v51; // [esp+B8h] [ebp+62h]
  int v52; // [esp+BCh] [ebp+66h]
  int v53; // [esp+C0h] [ebp+6Ah]
  int v54; // [esp+C4h] [ebp+6Eh]
  int v55; // [esp+C8h] [ebp+72h]
  int v56; // [esp+CCh] [ebp+76h]
  int v57; // [esp+D0h] [ebp+7Ah]
  char v58; // [esp+D4h] [ebp+7Eh]

  v40 = a1;   /* wave 181: v40 saved by the prologue (push eax) */
  v58 = a2;
  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  LoadLbxMessage_249F9(aBilltextLbx_3, 63, v41, 80);
  LoadLbxMessage_249F9(aBilltextLbx_3, 64, byte_1AD5CC, 20);
  LOBYTE(v4) = LoadLbxMessage_249F9(aBilltextLbx_3, 65, byte_1AD5E0, 20);
  ServiceAudioTick_FE8BE(0, 65, (int)byte_1AD5E0, a4);
  LoadLbxMessage_249F9(aBilltextLbx_3, 66, byte_1AD5F4, 20);
  LOBYTE(v5) = LoadLbxMessage_249F9(aBilltextLbx_3, 67, byte_1AD608, 20);
  ServiceAudioTick_FE8BE(0, 67, (int)byte_1AD608, a4);
  LoadLbxMessage_249F9(aBilltextLbx_3, 68, byte_1AD61C, 20);
  LOBYTE(v6) = LoadLbxMessage_249F9(aBilltextLbx_3, 69, byte_1AD630, 20);
  ServiceAudioTick_FE8BE(0, 69, (int)byte_1AD630, a4);
  LoadLbxMessage_249F9(aBilltextLbx_3, 70, byte_1AD644, 20);
  LOBYTE(v7) = LoadLbxMessage_249F9(aBilltextLbx_3, 71, byte_1AD658, 20);
  ServiceAudioTick_FE8BE(0, 71, (int)byte_1AD658, a4);
  LoadLbxMessage_249F9(aBilltextLbx_3, 72, byte_1AD66C, 20);
  LOBYTE(v8) = LoadLbxMessage_249F9(aBilltextLbx_3, 73, byte_1AD680, 20);
  ServiceAudioTick_FE8BE(0, 73, (int)byte_1AD680, a4);
  GetAutoFunction_107AF(&v48);
  MarkBlock_1112EC(mainPool_192ED4, 73);
  SaveInputContext_10FE41((int)&unk_1AD6A0);
  sub_113E92();
  if ( v58 == 1 )
  {
    v9 = LbxReloadNext_126B42((int)aTechselLbx, 23, mainPool_192ED4);
    v10 = mainPool_192ED4;
    v42 = v9;
    v43 = LbxReloadNext_126B42((int)aTechselLbx, 24, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v43, 25, v10, a4);
    v11 = LbxReloadNext_126B42((int)aTechselLbx, 25, mainPool_192ED4);
    v12 = 26;
  }
  else
  {
    v13 = LbxReloadNext_126B42((int)aTechselLbx, 9, mainPool_192ED4);
    v14 = mainPool_192ED4;
    v42 = v13;
    v43 = LbxReloadNext_126B42((int)aTechselLbx, 10, mainPool_192ED4);
    ServiceAudioTick_FE8BE((int)v43, 11, v14, a4);
    v11 = LbxReloadNext_126B42((int)aTechselLbx, 11, mainPool_192ED4);
    v12 = 12;
  }
  v15 = mainPool_192ED4;
  v44 = v11;
  v45 = LbxReloadNext_126B42((int)aTechselLbx, v12, mainPool_192ED4);
  ServiceAudioTick_FE8BE((int)v45, v12, v15, a4);
  v16 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 13280);
  HIWORD(v17) = HIWORD(v40);
  LOWORD(v17) = *(_WORD *)(v40 + 390);
  dword_1842AD = (int)v16;
  v52 = v17;
  word_184297 = v17 + 16;
  v18 = GetPictureBufferSize_12DAA4(437, 400);
  v19 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v18);
  v49 = v19;
  CreateBlankPicture_12D8F5(437, 400, (int)v19);
  sub_12E148(84, 40, 519, 439, (int)v19);
  if ( (uint16_t)v52 - (uint16_t)word_1AD6B4 <= 6 )
  {
    if ( v58 )
      sub_103A8D();
    else
      sub_103A63();
  }
  else if ( v58 )
  {
    sub_103A78();
  }
  else
  {
    sub_103A51();
  }
  v20 = *(uint16_t *)(v40 + 4);
  sub_10F49B((int)&word_184297, v20);
  v21 = v44;
  sub_10A0A7((int)&word_184297, v20, 519);
  v50 = AddButtonField_1151B0(v52 + 247, 77, (int)&unk_17A3A4, v21, &unk_17A3A4, 0);
  v51 = AddButtonField_1151B0(v52 + 248, 398, (int)&unk_17A3A4, v45, &unk_17A3A4, 0);
  LOWORD(v22) = GetFieldCount_113E65();
  v23 = v22;
  v53 = v22;
  AssignAutoFunction_1191CA((int)DrawResearchCategoriesHover_10EC96, 4);
  v57 = v52 + 267;
  v55 = v23 - 1;
  v54 = v52 + 134;
LABEL_12:
  word_19994C = 0;
  v24 = (int16_t)v52;
  Fill_128C32(84, 40, 519, 439, 0);
  FlicDraw_12A478(84, 40, (int)v49);
  Fill_128C32(v24, 31, (int16_t)v57, 449, 0);
  FlicDraw_12A478(v24, 31, (int)v42);
  strcpy((char *)v47, &byte_1AD5CC[20 * *(uint16_t *)(v40 + 4)]);
  v25 = (char *)v47 - 1;   /* vlna 124: cil je sousedni buffer v47, ne &v46 */
  do
    ++v25;
  while ( *v25 );
  strcpy(v25, v41);
  SetFontStyle_120BB5(4, (int)&unk_1AD5A4);
  PrintCentered_1210FD(v54, 47, (int)v47);
  v26 = (int16_t)v51;
  v27 = (int16_t)v50;
  sub_10A4A7((int)&word_184297);
  CopyOffToBack_124DEC();
  LOWORD(v28) = sub_10A689((int)&word_184297, v27, v26);
  TogglePagesWithAudio_1077D(0, v27, v26, v47);
  MarkTime_12C2A0();
  RestoreFieldCount_119400(v55);
  v29 = sub_10A188((int)&word_184297);   /* 10EB3C */
  v56 = v29;
  v30 = 479;
  v31 = 639;
  v32 = (int16_t *)AddHiddenField_11438B(0, 0, 639, 479, byte_17A3A2, 0);
  v33 = 0;
  AddHiddenField_11438B(0, 0, 639, 479, &unk_17A3A4, 0);
  v34 = ReleaseTime_12C2C6(4);
  do
  {
    v34 = GetInput_1171AB(v34, v33, v31, v30);
    v30 = v34;
    if ( word_19994C )
      goto LABEL_12;
    if ( (int16_t)v34 <= 0 )
    {
      if ( (v34 & 0x8000u) == 0 || (v33 = (int16_t)v34, v31 = -(int16_t)v32, (int16_t)v34 == v31) )
      {
        MarkTime_12C2A0();
        DrawResearchCategoriesHover_10EC96();
        TogglePagesWithAudio_1077D(0, v33, v31, v32);
        v34 = ReleaseTime_12C2C6(4);
      }
      else
      {
        v30 = -v34;
        if ( (int16_t)-(int16_t)v34 >= (int16_t)v53 && (int16_t)v30 <= (int16_t)v56 )
        {
          v34 = sub_10A659((int)&word_184297);
          dword_1AD694 = v34;
          if ( v34 )
          {
            v35 = *(uint8_t *)(v34 + 6);
            LOWORD(v31) = *(uint8_t *)(v35 + v34 + 126);
            if ( *(_BYTE *)(v35 + v34 + 126) )
            {
              sub_10A21D((int)&word_184297, v34);
              DrawResearchCost_10F62F(281, v31);
              goto LABEL_12;
            }
          }
        }
      }
    }
    else
    {
      if ( (_WORD)v34 == (_WORD)v51 )
      {
        v34 = (int)&word_184297;
        LOBYTE(v34) = ScrollListNext_10A527((int)&word_184297);
        if ( (_BYTE)v34 )
          goto LABEL_12;
      }
      if ( (_WORD)v30 == (_WORD)v50 )
      {
        LOBYTE(v34) = ScrollListPrev_10A540((int)&word_184297);
        if ( (_BYTE)v34 )
          goto LABEL_12;
      }
    }
  }
  while ( (_WORD)v30 != (_WORD)v32 );
  v37 = v43;
  FlicDraw_12A478(v52 + 187, 434, (int)v43);
  MarkTime_12C2A0();
  TogglePagesWithAudio_1077D(0, 434, (int)v37, v32);
  ReleaseTime_12C2C6(4);
  SetAutoFunction_107BA(&v48);
  RestoreInputContext_10FEC1((int)&unk_1AD6A0);
  ReleaseBlock_1113CC(mainPool_192ED4, 434);
  DeactivateHelpList_1196F7();
  return v32;
}
// 17A3A2: using guessed type _BYTE byte_17A3A2[2];
// 184297: using guessed type int16_t word_184297;
// 1842AD: using guessed type int dword_1842AD;
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 1AD694: using guessed type int dword_1AD694;
// 1AD6B4: using guessed type int16_t word_1AD6B4;


//----- (0010EC96) --------------------------------------------------------
void DrawResearchCategoriesHover_10EC96()
{
  int16_t v0; // ax

  v0 = (uint16_t)GetHoverField_114177();
  if ( v0 > 0 )
    sub_10A5E3((int)&word_184297, v0);
  dword_1AD694 = sub_10A659((int)&word_184297);
  sub_10A345((int)&word_184297, dword_1AD694);
  sub_131B5D((uint8_t)byte_1AD6BB, 8, 32, 0, 40, 63, 8, 8);   /* wave 184: 10ECDD jmp 10E551 */
}
// 184297: using guessed type int16_t word_184297;
// 1AD694: using guessed type int dword_1AD694;


//----- (0010ECE2) --------------------------------------------------------
void sub_10ECE2(int a1)
{
  int v1; // edx
  int v2; // ebx
  int v3; // eax

  v1 = a1;
  v2 = a1 + 3136;
  do
  {
    v3 = v1;
    v1 += 392;
    sub_10ED00(v3);
  }
  while ( v1 != v2 );
}


//----- (0010ED00) --------------------------------------------------------
void sub_10ED00(int a1)
{
  void *v2; // edi
  uint16_t v3; // di
  void *v4; // ebx
  int16_t v5; // dx
  int v6; // ebx
  int v7; // [esp+0h] [ebp-Ch]
  int16_t v8; // [esp+4h] [ebp-8h]
  int16_t v9; // [esp+8h] [ebp-4h]

  if ( a1 && *(_WORD *)(a1 + 81) )
  {
    if ( *(_WORD *)(a1 + 81) == *(uint8_t *)(curPlayerPtr_192BD8 + 801) )
    {
      v2 = &unk_1AD5B4;
      v8 = 1;
    }
    else
    {
      v2 = &unk_1AD5A4;
      v8 = 0;
    }
    SetFontStyle_120BB5(4, (int)v2);
    PrintShrinkToFit_102F10(*(_WORD *)a1, *(_WORD *)(a1 + 2) + 21, a1 + 9, 218);
    SetFontStyle_120BB5(3, (int)v2);
    v9 = 0;
    PrintRight_1210B7(*(_WORD *)a1 + 212, *(_WORD *)(a1 + 2) + 2, a1 + 87);
    if ( v8 == 1
      && (*(_BYTE *)(curPlayerPtr_192BD8 + 2229) == 1
       || *(_WORD *)(a1 + 81) == 55
       || *(_WORD *)(a1 + 81) == 57
       || *(_WORD *)(a1 + 81) == 29
       || *(_WORD *)(a1 + 81) == 22
       || *(_WORD *)(a1 + 81) == 28
       || *(_WORD *)(a1 + 81) == 23) )
    {
      v9 = 1;
    }
    v3 = 0;
    v7 = a1 + 108;
    do
    {
      v4 = &unk_1AD5A4;
      if ( v8 == 1
        && (v9 == 1
         || !stricmp(
               v7 + (v3 << 6),
               (_UNKNOWN *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * *(uint8_t *)(curPlayerPtr_192BD8 + 802)))) )
      {
        v4 = &unk_1AD5B4;
      }
      SetFontStyle_120BB5(3, (int)v4);
      v5 = *(_WORD *)(a1 + 2 * v3 + 366);
      v6 = v7 + (v3++ << 6);
      PrintShrinkToFit_102F10(*(_WORD *)(a1 + 364), v5, v6, 208);
    }
    while ( v3 < (int)*(uint8_t *)(a1 + 107) );
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10E6C0 je epilog funkce */
}
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (0010EE6F) --------------------------------------------------------
int sub_10EE6F(int result)
{
  int v1; // esi
  int v2; // eax

  v1 = result;
  if ( result && *(_BYTE *)(result + 6) && *(_WORD *)(result + 81) )
  {
    SetFontStyle_120BB5(4, (int)&unk_1AD5AC);
    PrintShrinkToFit_102F10(*(_WORD *)v1, *(_WORD *)(v1 + 2) + 21, v1 + 9, 218);
    SetFontStyle_120BB5(3, (int)&unk_1AD5AC);
    PrintRight_1210B7(*(_WORD *)v1 + 212, *(_WORD *)(v1 + 2) + 2, v1 + 87);
    v2 = *(uint16_t *)(v1 + 7);
    if ( v2 < *(uint8_t *)(v1 + 107) )
      PrintShrinkToFit_102F10(*(_WORD *)(v1 + 364), *(_WORD *)(v1 + 2 * v2 + 366), v1 + 108 + (v2 << 6), 208);
    return DrawFrame_1297C3(*(_WORD *)v1 - 2, *(_WORD *)(v1 + 2) + 18, 218, 82, 1, (uint8_t)byte_1AD6BB);
  }
  return result;
}
// 1AD6BB: using guessed type char byte_1AD6BB;


//----- (0010EF45) --------------------------------------------------------
int sub_10EF45(int a1, int a2)
{
  int v3; // ecx
  uint16_t i; // dx
  int v6; // [esp+0h] [ebp-8h]
  char v7; // [esp+4h] [ebp-4h]

  v7 = 1;
  v3 = 0;
  v6 = a1 + 3136;
  do
  {
    *(_BYTE *)(a1 + 6) = 0;
    if ( v7 && *(_WORD *)(a1 + 81) )
    {
      for ( i = 0; i < (int)*(uint8_t *)(a1 + 107); ++i )
      {
        if ( a2 == *(_WORD *)(a1 + 2 * i + 374) )
        {
          v7 = 0;
          *(_BYTE *)(a1 + 6) = 1;
          v3 = a1;
          *(_WORD *)(a1 + 7) = i;
        }
      }
    }
    a1 += 392;
  }
  while ( a1 != v6 );
  return v3;
}


//----- (0010EFC3) --------------------------------------------------------
void sub_10EFC3(int16_t *a1)
{
  uint16_t v1; // bx
  int v2; // edx
  int16_t v3; // dx
  int v4; // edx
  int v5; // ecx
  int16_t v6; // di

  v1 = 0;
  while ( 1 )
  {
    a1[2] = (uint8_t)byte_18423F[v1];
    if ( byte_1AD6BA )
      v2 = dword_1841D5[v1];
    else
      v2 = dword_1841B5[v1];
    *(_DWORD *)a1 = v2;
    *((_BYTE *)a1 + 9) = 0;
    *(int16_t *)((char *)a1 + 81) = 0;
    *((_BYTE *)a1 + 6) = 0;
    v3 = *a1;
    *(int16_t *)((char *)a1 + 7) = 0;
    a1[182] = v3 + 10;
    *((_BYTE *)a1 + 107) = 0;
    a1[195] = word_1AD6B4 + word_18420F[v1];
    v4 = 0;
    do
    {
      v5 = (int16_t)v4;
      v6 = word_184205[(int16_t)v4++] + 21;
      a1[v5 + 183] = a1[1] + v6;
      LOBYTE(a1[32 * v5 + 54]) = 0;
    }
    while ( (int16_t)v4 < 4 );
    ++v1;
    a1 += 196;
    if ( v1 >= 8u )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10E6C1 je epilog funkce */
  }
}
// 1841B5: using guessed type int dword_1841B5[8];
// 1841D5: using guessed type int dword_1841D5[8];
// 184205: using guessed type int16_t word_184205[5];
// 18420F: using guessed type int16_t word_18420F[8];
// 1AD6B4: using guessed type int16_t word_1AD6B4;
// 1AD6BA: using guessed type char byte_1AD6BA;


//----- (0010F089) --------------------------------------------------------
/* vlna 144: prolog uklada DVA registrove argumenty (`push eax` / `push edx`
   za `enter 88h,0`, pak `sub ebp,82h`), z nichz IDA udelala neinicializovane
   lokalky v21 a v20 - odtud pad "cteni na 0x14" pri kliknuti na VYZKUM.
   Funkce navic VRACI `v32` (asm: `mov eax, [ebp+82h+var_8]`), coz IDA
   zahodila. Overeno proti Orion2.exe.lst. */
int DrawResearchStatus_10F089(int a1, int a2)
{
  int v0; // eax
  uint16_t v1; // bx
  char *v2; // eax
  int v3; // edx
  int v4; // esi
  int16_t v5; // cx
  int16_t v6; // bx
  int16_t v7; // cx
  int16_t v8; // dx
  int16_t v9; // ax
  int16_t v10; // bx
  int v11; // ebx
  int16_t v12; // dx
  int16_t v13; // ax
  int16_t v14; // ax
  int16_t v15; // ax
  int v16; // eax
  char *v17; // esi
  char *v18; // edi
  char *v19; // esi
  int v20; // [esp+0h] [ebp-Eh]
  int v21; // [esp+4h] [ebp-Ah]
  char v22[80]; // [esp+8h] [ebp-6h] BYREF
  char v23[6]; // [esp+58h] [ebp+4Ah] BYREF - with v24 ([ebp+4Eh]) one 6-byte format string ("%i RP")
  char *v25; // [esp+6Ch] [ebp+5Eh]
  char *v26; // [esp+70h] [ebp+62h]
  int v27; // [esp+74h] [ebp+66h]
  char *v28; // [esp+78h] [ebp+6Ah]
  int v29; // [esp+7Ch] [ebp+6Eh]
  int v30; // [esp+80h] [ebp+72h]
  int v31; // [esp+84h] [ebp+76h]
  int v32; // [esp+88h] [ebp+7Ah]
  uint16_t v33; // [esp+8Ch] [ebp+7Eh]

  /* vlna 144: registrove argumenty ulozene prologem */
  v21 = a1;   /* eax -> [ebp-8Ch], po `sub ebp,82h` [ebp-0Ah] (IDA var_8C) */
  v20 = a2;   /* edx -> [ebp-90h], po `sub ebp,82h` [ebp-0Eh] (IDA var_90) */

  LoadLbxMessage_249F9(aBilltextLbx_3, 62, v22, 80);
  v28 = (char *)(v21 + 108);
  v26 = (char *)(v21 + 9);
  v32 = 0;
  v29 = 0;
  v27 = v21 + 87;
  while ( 1 )
  {
    v0 = *(uint16_t *)(v21 + 4);
    for ( LOWORD(v0) = (uint8_t)byte_17CF18[v0]; ; LOWORD(v0) = *(int16_t *)((char *)&word_17D90C + v0) )
    {
      v31 = v0;
      if ( !(_WORD)v0
        || *(_BYTE *)((uint16_t)v31 + curPlayerPtr_192BD8 + 196) == 2
        && (uint16_t)v31 != *(uint8_t *)(curPlayerPtr_192BD8 + 801) )
      {
        break;
      }
      v0 = 23 * (uint16_t)v31;
    }
    if ( (_WORD)v31 )
    {
      v33 = 0;
      if ( (uint16_t)v31 >= 0x4Bu )
      {
        v11 = (int16_t)v31;
        v12 = currentPlayer_19999C;
        v13 = sub_1032FB((int16_t)v31);
        strcpy(v28, GetTechNameWithLevel_10F7A1(v13, v12));
        *(_WORD *)(v21 + 382) = sub_1032FB(v11);
        v14 = AddHiddenField_11438B(
                *(_WORD *)v21,
                word_1841F5[0] + *(_WORD *)(v21 + 2) + 21,
                *(_WORD *)v21 + 218,
                word_1841FD[0] + *(_WORD *)(v21 + 2) + 21,
                &unk_17A3A4,
                0);
        *(_BYTE *)(v21 + 107) = 1;
        *(_WORD *)(v21 + 374) = v14;
      }
      else
      {
        v30 = 0;
        v25 = v28;
        while ( (uint16_t)v30 < 4u && v33 < 4u )
        {
          v1 = *(int16_t *)((char *)word_17D90E + 23 * (uint16_t)v31 + 2 * (uint16_t)v30);
          if ( *(_BYTE *)(curPlayerPtr_192BD8 + v1 + 279) == 1 )
          {
            v2 = GetTechNameWithLevel_10F7A1(v1, currentPlayer_19999C);
            v3 = v33;
            strcpy(&v25[64 * v33], v2);
            v4 = 2 * v3 + v21;
            *(_WORD *)(v4 + 382) = v1;
            v5 = word_1841FD[v3] + *(_WORD *)(v21 + 2) + 21;
            LOWORD(v3) = word_1841F5[v3] + *(_WORD *)(v21 + 2) + 21;
            LOWORD(v2) = *(_WORD *)v21;
            v6 = *(_WORD *)v21 + 218;
            ++v33;
            *(_WORD *)(v4 + 374) = AddHiddenField_11438B((int16_t)v2, v3, v6, v5, &unk_17A3A4, 0);
          }
          ++v30;
        }
        if ( !v33 )
        {
          strcpy(v28, v22);
          *(_WORD *)(v21 + 382) = 0;
          v7 = word_1841FD[0] + *(_WORD *)(v21 + 2) + 21;
          v8 = word_1841F5[0] + *(_WORD *)(v21 + 2) + 21;
          v9 = *(_WORD *)v21;
          v10 = *(_WORD *)v21 + 218;
          ++v33;
          *(_WORD *)(v21 + 374) = AddHiddenField_11438B(v9, v8, v10, v7, &unk_17A3A4, 0);
        }
        *(_BYTE *)(v21 + 107) = v33;
      }
      v15 = v31;
      *(_WORD *)(v21 + 81) = v31;
      v16 = GetResearchFieldCost_E1E96(curPlayerPtr_192BD8, v15) - v20;
      *(_DWORD *)(v21 + 83) = v16;
      if ( v16 < 0 )
        *(_DWORD *)(v21 + 83) = 0;
      switch ( language_199CAE )
      {
        case 0:
        case 2:
        case 3:
          v17 = aIRp;
          break;
        case 1:
          v17 = aIFp;
          break;
        case 4:
          v17 = aIPr;
          break;
        default:
          v17 = aIRp;
          break;
      }
      memcpy(v23, v17, 6);   /* 10F3A4: movsd / movsw - the 6-byte format into one buffer */
      sprintf(v27, v23, *(_DWORD *)(v21 + 83));
      v18 = v26;
      v19 = GetResearchFieldName_10F772(v31);
      ++v32;
      strcpy(v18, v19);
    }
    ++v29;
    v28 += 392;
    v26 += 392;
    v27 += 392;
    v21 += 392;
    if ( (uint16_t)v29 >= 8u )
      return v32;   /* vlna 144: asm `mov eax, [ebp+82h+var_8]` - var_8 je v32; JUMPOUT na 0x10EC8A je sdileny epilog */
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17D90C: using guessed type int16_t word_17D90C;
// 17D90E: using guessed type int16_t word_17D90E[];
// 1841F5: using guessed type int16_t word_1841F5[4];
// 1841FD: using guessed type int16_t word_1841FD[4];
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CAE: using guessed type char language_199CAE;


//----- (0010F409) --------------------------------------------------------
void sub_10F409(int a1, _WORD **a2)
{
  int v2; // esi
  int16_t v4; // dx
  int v5; // [esp+0h] [ebp-Ch]
  uint16_t v6; // [esp+8h] [ebp-4h]

  v2 = a1;
  v6 = 0;
  v5 = a1 + 75;
  while ( 1 )
  {
    if ( *(_WORD *)(v2 + 81) )
    {
      v4 = word_1AD6B6;
      *(_WORD *)(v2 + 75) = 0;
      *(_WORD *)(v2 + 73) = AddToggleButtonField_11523B(
                              word_18421F[2 * v6] + word_1AD6B4,
                              word_184221[2 * v6] + v4,
                              (int)&unk_17A3A4,
                              *a2,
                              v5,
                              &unk_17A3A4,
                              40);
      *(_DWORD *)(v2 + 77) = *a2;
    }
    ++v6;
    v5 += 392;
    ++a2;
    v2 += 392;
    if ( v6 >= 8u )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10EFA3 je epilog funkce */
  }
}
// 18421F: using guessed type int16_t word_18421F[];
// 184221: using guessed type int16_t word_184221[15];
// 1AD6B4: using guessed type int16_t word_1AD6B4;
// 1AD6B6: using guessed type int16_t word_1AD6B6;


//----- (0010F49B) --------------------------------------------------------
void sub_10F49B(int a1, unsigned int a2)
{
  int v3; // edx
  uint16_t v4; // cx
  char v5; // bl
  uint16_t v6; // ax
  uint16_t i; // si
  char v8; // al
  int v9; // eax
  int v10; // [esp+0h] [ebp-20h]
  char *v11; // [esp+4h] [ebp-1Ch]
  uint16_t v12; // [esp+10h] [ebp-10h]
  char v13; // [esp+14h] [ebp-Ch]
  uint8_t v14; // [esp+18h] [ebp-8h]
  char v15; // [esp+1Ch] [ebp-4h]

  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  v3 = *(_DWORD *)(v10 + 22);
  v4 = (uint8_t)byte_17CF18[a2];
  v13 = 0;
  v11 = (char *)(v3 + 7);
  while ( 1 )
  {
    if ( !v4 )
    {
      *(_BYTE *)(v10 + 21) = v13;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10EFA3 je epilog funkce */
    }
    v5 = *(_BYTE *)(v4 + curPlayerPtr_192BD8 + 196);
    *(_BYTE *)(v3 + 71) = v4;
    strcpy(v11, GetResearchFieldName_10F772((uint8_t)v4));
    if ( *(uint8_t *)(curPlayerPtr_192BD8 + 801) == v4 )
    {
      v5 = 4;
    }
    else if ( v4 >= 0x4Bu && *(_BYTE *)(v4 + curPlayerPtr_192BD8 + 465) > 0x14u )
    {
      v5 = 3;
    }
    if ( v5 != 3 )
    {
      if ( !v5 )
      {
        v6 = 0;
        while ( *(_BYTE *)(curPlayerPtr_192BD8 + *(int16_t *)((char *)word_17D90E + 23 * v4 + 2 * v6) + 279) != 3 )
        {
          if ( ++v6 >= 4u )
            goto LABEL_14;
        }
        v5 = 1;
      }
LABEL_14:
      if ( v5 )
      {
        v12 = 0;
        for ( i = 0; i < 4u; ++i )
        {
          v14 = *((_BYTE *)word_17D90E + 23 * v4 + 2 * i);
          v8 = *(_BYTE *)(v14 + curPlayerPtr_192BD8 + 279);
          v15 = v8;
          if ( v8 )
          {
            if ( v5 == 4 || v8 == 1 && v5 == 2 )
              v15 = v5;
            v9 = v12;
            *(_BYTE *)(v3 + v12++ + 126) = v14;
            *(_BYTE *)(v3 + v9 + 142) = v15;
          }
        }
        if ( v12 )
        {
          v3 += 158;
          v11 += 158;
          *(_BYTE *)(v3 - 86) = v5;
          ++v13;
          *(_BYTE *)(v3 - 85) = v12;
        }
      }
    }
    v4 = *(int16_t *)((char *)&word_17D90C + 23 * v4);
  }
}
// 17D90C: using guessed type int16_t word_17D90C;
// 17D90E: using guessed type int16_t word_17D90E[];
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (0010F62F) --------------------------------------------------------
void DrawResearchCost_10F62F(int a1, int a2)
{
  _DWORD *v2; // ebx
  int v3; // esi
  char *v4; // edi
  char *v5; // esi
  char *v6; // edi
  _BYTE v7[1419]; // [esp+0h] [ebp-608h] BYREF
  char v8; // [esp+58Bh] [ebp-7Dh] BYREF
  char v9[80]; // [esp+58Ch] [ebp-7Ch] BYREF
  char v10[20]; // [esp+5DCh] [ebp-2Ch] BYREF
  char v11[20]; // [esp+5F0h] [ebp-18h] BYREF
  _DWORD *v12; // [esp+604h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  DeactivateAutoFunction_119281();
  MarkBlock_1112EC(mainPool_192ED4, 1404);
  sub_1172D4();
  v2 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1404);
  GetHelpLbxName_A6547(v11);
  v12 = LbxReloadRecords_126BDD((int)v11, 0, (int)v2, a2, 1u, 1403);
  v3 = GetResearchFieldCost_E1E96((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C, *(int16_t *)((char *)&word_17E07F + 13 * a2));
  LoadLbxMessage_249F9(aBilltextLbx_3, 61, v9, 80);
  itoa(v3, v10, 10, 80);
  v4 = (char *)v9 - 1;   /* vlna 124: cil je sousedni buffer v9, ne &v8 */
  do
    ++v4;
  while ( *v4 );
  strcpy(v4, v10);
  switch ( language_199CAE )
  {
    case 0:
    case 2:
    case 3:
      v5 = aRp_1;
      break;
    case 1:
      v5 = aFp_0;
      break;
    case 4:
      v5 = aPr_0;
      break;
    default:
      v5 = aRp_1;
      break;
  }
  v6 = (char *)v9 - 1;   /* vlna 124: cil je sousedni buffer v9, ne &v8 */
  do
    ++v6;
  while ( *v6 );
  strcpy(v6, v5);
  sprintf(v7, aF3, (char *)v12 + 103, v9);
  ShowTitledMessage_A5EB2((int)v12, (int)v7);
  ReleaseBlock_1113CC(mainPool_192ED4, (int)v7);
  ActivateAutoFunction_1192A9();
  sub_119441();
  sub_1172FC();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10EFA3 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 17E07F: using guessed type int16_t word_17E07F;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CAE: using guessed type char language_199CAE;


//----- (0010F772) --------------------------------------------------------
char *GetResearchFieldName_10F772( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 < 75 )
    return ((char *)(intptr_t)*(int *)((char *)&off_17D904 + 23 * a1));
  strcpy(byte_17D640, (char *)dword_199170);
  return byte_17D640;
}
// 17D904: using guessed type _UNKNOWN *off_17D904;
// 199170: using guessed type int dword_199170;


//----- (0010F7A1) --------------------------------------------------------
char *GetTechNameWithLevel_10F7A1( int a1, int a2)
{
  int16_t v3; // dx
  char *v4; // edi
  char *v5; // edi
  unsigned int v6; // kr04_4

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a1 < 204 )
    return (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * a1);
  v3 = *(uint8_t *)(a1 + (uint8_t*)players_197F98 + 3753 * a2 + 336) + (g_orion150 ? 1 : 0);   /* 1.50 10F7C5..10F7D8: inc dx */
  strcpy(byte_17D640, (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * a1));
  v4 = &byte_17D640[-1];
  do
    ++v4;
  while ( *v4 );
  strcpy(v4, asc_17A3EA);
  if ( v3 > 20 || v3 <= 0 )
  {
    v6 = strlen(byte_17D640) + 1;
    itoa(v3, &byte_17D640[v6 - 1], 10, &byte_17D640[v6 - 1]);
  }
  else
  {
    v5 = &byte_17D640[-1];
    do
      ++v5;
    while ( *v5 );
    strcpy(v5, off_17D5E0[v3]);
  }
  return byte_17D640;
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 17D5E0: using guessed type char *off_17D5E0[21];
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010F884) --------------------------------------------------------
int sub_10F884( int a1)
{
  int result; // eax
  int v3; // edx
  char v4; // bl

  result = 0;
  do
  {
    v3 = (int16_t)result;
    v4 = *(_BYTE *)((int16_t)result++ + (uint8_t*)players_197F98 + 3753 * a1 + 540);
    byte_1AD59C[v3] = v4;
  }
  while ( (int16_t)result < 8 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010F8B7) --------------------------------------------------------
char sub_10F8B7( int a1)
{
  int v2; // edx
  int v3; // ebx
  char result; // al

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    v3 = (int16_t)v2 + 3753 * a1 + (uint8_t*)players_197F98;
    result = byte_1AD59C[(int16_t)v2++];
    *(_BYTE *)(v3 + 540) = result;
  }
  while ( (int16_t)v2 < 8 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010F8ED) --------------------------------------------------------
int sub_10F8ED( int a1)
{
  int v2; // edx
  int result; // eax
  int v4; // ecx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  do
  {
    result = 3753 * a1 + (uint8_t*)players_197F98;
    v4 = (int16_t)v2++;
    ++*(_BYTE *)(v4 + result + 540);
  }
  while ( (int16_t)v2 < 8 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010F919) --------------------------------------------------------
int sub_10F919(int result, int a2)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( (int16_t)result >= 75 )
  {
    result = (int16_t)result;
    ++*(_BYTE *)(3753 * a2 + (uint8_t*)players_197F98 + (int16_t)result + 465);
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0010F94B) --------------------------------------------------------
int sub_10F94B(int result, int a2, int a3, int a4)
{
  int v4; // esi
  int v6; // ebx
  int *v7; // edx
  int *v8; // eax
  int16_t v9; // ax
  int v10; // [esp+0h] [ebp-24h]
  uint16_t v11; // [esp+Ch] [ebp-18h]
  int v13; // [esp+14h] [ebp-10h]
  uint16_t v14; // [esp+1Ch] [ebp-8h]
  uint16_t v15; // [esp+20h] [ebp-4h]

  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  v4 = result;
  if ( a4 > 0 )
  {
    v14 = a4 - 1;
    v11 = a3 + 1;
    do
    {
      v6 = a3;
      v13 = 0;
      v15 = v11;
      while ( (uint16_t)v6 < v14 )
      {
        v7 = (int *)(a2 + 4 * (uint16_t)v6);
        v8 = (int *)(a2 + 4 * v15);
        if ( *v7 < *v8 )
        {
          v10 = *v7;
          *v7 = *v8;
          *v8 = v10;
          v9 = *(_WORD *)(v4 + 2 * (uint16_t)v6);
          *(_WORD *)(v4 + 2 * (uint16_t)v6) = *(_WORD *)(v4 + 2 * v15);
          v13 = v6;
          *(_WORD *)(v4 + 2 * v15) = v9;
        }
        ++v15;
        ++v6;
      }
      result = v13;
      v14 = v13;
    }
    while ( (_WORD)v13 );
  }
  return result;
}


//----- (0010F9E0) --------------------------------------------------------
void sub_10F9E0( int a1, int a2)
{
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  while ( 1 )
  {
    v3 = a2 + 2 * a1;
    if ( (*(_BYTE *)(v3 + 1) & 0x40) == 0 )
    {
      if ( *(_WORD *)v3 )
        break;
    }
    if ( a1 <= 0 )
      break;
    --a1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x10F939 je epilog funkce */
}


//----- (0010FA35) --------------------------------------------------------
int sub_10FA35(int result, int a2, unsigned int a3)
{
  int16_t v3; // cx
  int64_t v4[32]; // [esp+0h] [ebp-100h] BYREF

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = result;
  if ( a3 <= 0xFAu )
  {
    SetFontLineSpacing_120E24(10);
    sub_EEC98(((int64_t)(uint32_t)(uintptr_t)&byte_1AA414[18 * (uint8_t)a3] << 32) | (uint32_t)(uintptr_t)v4);   /* wave 183: 10FA57 eax = buffer, edx = report bl */
    Print_1212B3(v3, a2, (int)asc_17A3EC);
    return PrintWrappedTextAltEx_103BC4(v3 + 13, a2, 320, (int)v4, 0);
  }
  return result;
}


//----- (0010FA95) --------------------------------------------------------
int sub_10FA95(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return sub_108EC3(a1, a2, 4, 10);
}


