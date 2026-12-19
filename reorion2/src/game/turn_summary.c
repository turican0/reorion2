#include <stdarg.h>
#include "orion_common.h"

/* turn summary, input context save (0x10FAAC - 0x10FEC1) */

//----- (0010FAAC) --------------------------------------------------------
void DrawTurnSummaryScreen_10FAAC()
{
  int16_t v0; // ax

  off_184350[0] = (uint32_t)(uintptr_t)&aNrqqqrrsnutstt[8];   /* wave 179: 32-bit pointer slot */
  v0 = (uint16_t)GetHoverField_114177();
  if ( v0 >= word_1AD1FC && v0 <= word_1AD200 )
    sub_10A5E3((int)&unk_184324, v0);
  dword_1AD6BC = sub_10A659((int)&unk_184324);
  sub_10A3AD((int)&unk_184324, dword_1AD6BC);
  off_184350[0] = (uint32_t)(uintptr_t)aNrqqqrrsnutstt;   /* wave 179: 32-bit pointer slot */
}
// 184350: using guessed type char *off_184350[5];
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD6BC: using guessed type int dword_1AD6BC;


//----- (0010FB02) --------------------------------------------------------
int16_t TurnSummaryScreen_10FB02()
{
  int v0 = 0; // eax
  int16_t *v1; // edi
  int v2; // esi
  int16_t v3; // ax
  unsigned int v4; // ecx
  int16_t v5; // dx
  int v6; // edx
  int v7; // eax
  void *v8; // eax
  int v9; // eax
  char v11[0x3DB8]; // [esp+0h] [ebp-3DD8h] BYREF - wave 183: the list item buffer (was 1 byte -> stack overrun)
  int v12; // [esp+3DB8h] [ebp-20h] BYREF
  _WORD *v13; // [esp+3DBCh] [ebp-1Ch]
  _WORD *v14; // [esp+3DC0h] [ebp-18h]
  _DWORD *v15; // [esp+3DC4h] [ebp-14h]
  int v16; // [esp+3DC8h] [ebp-10h]
  char *v17; // [esp+3DCCh] [ebp-Ch]
  char *v18; // [esp+3DD0h] [ebp-8h]
  char *v19; // [esp+3DD4h] [ebp-4h]

  currentScreen_199A08 = 0;
  LOWORD(v0) = sub_EEC02(currentPlayer_19999C);
  v16 = v0;  if ( (int16_t)v0 > 0 )
  {
    if ( returnScreen_199A10 == 39 )
    {
      byte_1AD6C0 = 0;
    }
    else
    {
      FadeOut_C5BB9();
      LoadPalette_1205E6(0, 0, 255);
      ResetPaletteDarkness_102CDF();
    }
    sub_119441();
    DeactivateHelpList_1196F7();
    GetAutoFunction_107AF(&v12);
    ClearFields_11C2F0();
    sub_124C08();
    v15 = LbxReload_126AFD((int)aTurnsumLbx, 0, mainPool_192ED4);
    v14 = LbxReloadNext_126B42((int)aTurnsumLbx, 1, mainPool_192ED4);
    v13 = LbxReloadNext_126B42((int)aTurnsumLbx, 2, mainPool_192ED4);
    v1 = (int16_t *)LbxReloadNext_126B42((int)aTurnsumLbx, 3, mainPool_192ED4);
LABEL_6:
    word_19994C = 0;
    ClearFields_11C2F0();
    AssignAutoFunction_1191CA((int)DrawTurnSummaryScreen_10FAAC, 2);
    v19 = AddButtonField_1151B0(441, 95, (int)&unk_17A3FA, v14, &unk_17A3FA, 0);
    v17 = AddButtonField_1151B0(441, 353, (int)&unk_17A3FA, v13, &unk_17A3FA, 0);
    dword_18433A = (int)(intptr_t)v11;
    sub_108EC3((int)&unk_184324, (int16_t)v16, 4, 10);
    dword_1AD6BC = sub_10A5A3((int)&unk_184324, byte_1AD6C0);
    DrawMainScreen_84E9D();
    sub_1039D7();
LABEL_7:
    v2 = (int16_t)v17;
    RestoreFieldCount_119400((int16_t)v17);
    word_1AD1FC = GetFieldCount_113E65();
    word_1AD200 = sub_10A188((int)&unk_184324);   /* wave 183: mov word_1A5200, ax */
    v18 = AddButtonField_1151B0(242, 374, (int)&unk_17A3FA, v1, asc_17A3FB, 0);
    AddHiddenField_11438B(84, 51, 464, 393, asc_17A3FB, 0);
    v4 = AddHiddenField_11438B(0, 0, 639, 479, asc_17A3FB, 0);
    FlicDraw_12A478(84, 51, (int)v15);
    v5 = (int16_t)v19;
    sub_10A4A7((int)&unk_184324);
    sub_10A689((int)&unk_184324, v5, v2);
    CopyOffToBack_124DEC();
    v6 = 255;
    v7 = ClearPaletteChanged_131922(0, 255);
    TogglePagesWithAudio_1077D(v7, 255, v2, v1);
    FadeIn_C5C44();
    do
    {
      v8 = (void *)GetInput_1171AB(0, v6, v2, v4);
      v6 = (int)v8;
      if ( word_19994C )
        goto LABEL_6;
      if ( (int16_t)v8 < word_1AD1FC || (int16_t)v8 > word_1AD200 )
      {
        if ( (int16_t)v8 <= 0 || (int16_t)v8 >= (int16_t)v4 || (_WORD)v8 == (_WORD)v18 )
        {
          if ( !(_WORD)v8 )
          {
            MarkTime_12C2A0();
            DrawTurnSummaryScreen_10FAAC();
            TogglePagesWithAudio_1077D(0, v6, v2, v1);
            v8 = (void *)ReleaseTime_12C2C6(2);
          }
        }
        else
        {
          if ( (_WORD)v8 == (_WORD)v17 )
          {
            v8 = &unk_184324;
            LOBYTE(v8) = ScrollListNext_10A527((int)&unk_184324);
            if ( (_BYTE)v8 )
              goto LABEL_7;
          }
          if ( (_WORD)v6 == (_WORD)v19 )
          {
            LOBYTE(v8) = ScrollListPrev_10A540((int)&unk_184324);
            if ( (_BYTE)v8 )
              goto LABEL_7;
          }
        }
      }
      else
      {
        LOBYTE(v8) = sub_EF6F0(&byte_1AA414[18 * *(uint8_t *)(dword_1AD6BC + 71)]);
        if ( (_BYTE)v8 )
        {
          currentScreen_199A08 = 1;
          returnScreen_199A10 = 40;
          LOBYTE(v8) = *(_BYTE *)(dword_1AD6BC + 71);
          v6 = v4;
          byte_1AD6C0 = (char)v8;
        }
      }
    }
    while ( (int16_t)v6 < (int16_t)v4 && (_WORD)v6 != (_WORD)v18 );
    SetAutoFunction_107BA(&v12);
    LOWORD(v0) = ClearFields_11C2F0();
  }
  if ( !currentScreen_199A08 )
    currentScreen_199A08 = 39;
  return v0;
}
// 18433A: using guessed type int dword_18433A;
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 1AA414: using guessed type _BYTE byte_1AA414[1800];
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD6BC: using guessed type int dword_1AD6BC;
// 1AD6C0: using guessed type char byte_1AD6C0;


//----- (0010FE41) --------------------------------------------------------
int16_t SaveInputContext_10FE41(int a1)
{
  *(_WORD *)a1 = numFields_1B3E0E;
  *(_WORD *)(a1 + 2) = HIWORD(dword_1B3E10);
  *(_WORD *)(a1 + 4) = HIWORD(dword_18448E);
  *(_WORD *)(a1 + 6) = word_1844A6;
  *(_WORD *)(a1 + 8) = word_1844CA;
  *(_WORD *)(a1 + 10) = HIWORD(dword_1844CE);
  *(_WORD *)(a1 + 12) = maxFields_18447E;
  *(_DWORD *)(a1 + 14) = (uint32_t)(uintptr_t)fields_184480;   /* wave 182: 32-bit slot, read back by RestoreInputContext_10FEC1 */
  fields_184480 = (_UNKNOWN *)((char *)fields_184480 + 55 * numFields_1B3E0E);
  maxFields_18447E -= numFields_1B3E0E;
  return ClearFields_11C2F0();
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1844A6: using guessed type int16_t word_1844A6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (0010FEC1) --------------------------------------------------------
int16_t RestoreInputContext_10FEC1(int a1)
{
  void *v1; // edx
  int16_t result; // ax

  numFields_1B3E0E = *(_WORD *)a1;
  HIWORD(dword_1B3E10) = *(_WORD *)(a1 + 2);
  HIWORD(dword_18448E) = *(_WORD *)(a1 + 4);
  word_1844A6 = *(_WORD *)(a1 + 6);
  word_1844CA = *(_WORD *)(a1 + 8);
  HIWORD(dword_1844CE) = *(_WORD *)(a1 + 10);
  v1 = (void *)(uintptr_t)*(uint32_t *)(a1 + 14) /* wave 182: 32-bit slot */;
  result = *(_WORD *)(a1 + 12);
  fields_184480 = v1;
  maxFields_18447E = result;
  return result;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1844A6: using guessed type int16_t word_1844A6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;


