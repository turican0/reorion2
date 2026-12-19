#include <stdarg.h>
#include "orion_common.h"

/* diplomacy screen and messages (0x16C4E - 0x2027E) */

//----- (00016C4E) --------------------------------------------------------
void DiplomacyScreen_16C4E( int a1, int16_t *a2)
{
  int16_t v3; // ax
  int v4; // edx
  char v5; // al

  word_19AA44 = -1;
  word_19AA52 = 0;
  DeactivateHelpList_1196F7();
  sub_1172FC();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  SetMouseList_123E6C((int)unk_180E62, 1);
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  word_19AA36 = -1;
  word_19AA48 = 0;
  diplomacyPartner_19AA66 = a1;
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
  sub_117174(1);
  ClearFields_11C2F0();
  sub_124C08();
  DeactivateAutoFunction_119281();
  if ( (int16_t)GetPlayerRelation_50FDF(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66) <= -100 || word_19A0E2 == 2 || word_19A0E2 == 3 )
  {
    v3 = (*(_BYTE *)((uint8_t)diplomacyPartner_19AA66 + (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 1575) < 4) + 126;
    byte_19AA65 = 0;
  }
  else
  {
    v3 = (*(char *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + (uint8_t)diplomacyPartner_19AA66 + 1559) < -12) + 128;
    byte_19AA65 = 1;
  }
  diplomacyMessageId_19AA40 = v3;
  v4 = (uint8_t*)players_197F98;
  if ( players_197F98[(uint8_t)diplomacyPartner_19AA66].objective != 100 && (uint8_t)gameMode_199F3A >= 2u )
    byte_19AA65 = 1;
  if ( (uint8_t)gameMode_199F3A >= 2u
    && (v4 = 3753 * (uint8_t)diplomacyPartner_19AA66, *(_BYTE *)(v4 + (uint8_t*)players_197F98 + 40) == 100) )
  {
    if ( byte_1AB066 == 1 )
    {
      byte_19AA67 = currentPlayer_19999C;
      v5 = byte_1AB04A;
    }
    else
    {
      byte_19AA67 = byte_1AB04A;
      v5 = currentPlayer_19999C;
    }
    byte_19AA68 = v5;
    byte_19AA65 = 1;
    LOBYTE(byte_19A484[0]) = byte_178A64;
    ShowDiplomatGreeting_17C07();
    NetDiplomacyScreen_1DEF8(a2);
  }
  else
  {
    ShowDiplomatGreeting_17C07();
    if ( byte_19AA65 == 1 )
    {
      v4 = (uint8_t*)players_197F98;
      if ( (uint8_t)players_197F98[currentPlayer_19999C].traits[19] == 1
        || (uint8_t)players_197F98[(uint8_t)diplomacyPartner_19AA66].traits[19] == 1 )
      {
        v4 = (uint8_t)diplomacyPartner_19AA66;
        sub_17227(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, 0, a2);
      }
      else
      {
        DiplomacyMenuLoop_1758C(a2);
      }
    }
    else
    {
      DiplomacyWaitForClick_19919(a2);
    }
  }
  word_180EB4 = -1;
  PlayRandomMapMusic_2484F();
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  SetAnimBufferToBackPage_12D78E();
  sub_FE8C8(mainPool_192ED4, v4);
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
}
// 17C07: using guessed type int ShowDiplomatGreeting_17C07(void);
// 178A64: using guessed type char byte_178A64;
// 180EB4: using guessed type int16_t word_180EB4;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19A484: using guessed type int16_t byte_19A484[50];
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA44: using guessed type int16_t word_19AA44;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA52: using guessed type int16_t word_19AA52;
// 19AA65: using guessed type char byte_19AA65;
// 19AA66: using guessed type char diplomacyPartner_19AA66;
// 19AA67: using guessed type char byte_19AA67;
// 19AA68: using guessed type char byte_19AA68;
// 1AB04A: using guessed type char byte_1AB04A;
// 1AB066: using guessed type char byte_1AB066;


//----- (00016F00) --------------------------------------------------------
int DrawDiplomacyScreen_16F00(int a1, int a2, int a3, int a4)
{
  char v4; // bl
  int v5; // eax
  int v6; // edx
  int16_t *v7; // edi
  int v8; // ebx
  int v9; // edx
  unsigned int v10; // kr0C_4
  int v11; // eax
  int v13[24]; // [esp+0h] [ebp-7Ch] BYREF
  int16_t v14; // [esp+60h] [ebp-1Ch]
  int16_t v15; // [esp+64h] [ebp-18h]
  int16_t v16; // [esp+68h] [ebp-14h]
  int v17; // [esp+6Ch] [ebp-10h]
  int v18 = 0; // [esp+78h] [ebp-4h]

  SetPageOff_124D41();
  if ( word_19994C == 1 )
  {
    PlayDiplomatAnimation_17B51();
    OpenDiplomatGreetingAnim_17BB2(1, a2, a3, a4);
  }
  if ( byte_19AA65 )
  {
    if ( byte_199BE2 == 1 )
    {
      DrawNextFileAnimationFrame_12CD2D();
      if ( !sub_12D70B() )
        SetFileAnimationFrame_12D6B2(1);
    }
  }
  SetFontEffectColors_120DED(0, 248);
  SetFontStyleOutline_120D79(4, (int)&unk_180DCC);
  if ( diplomacyMessageId_19AA40 != word_19AA36 )
  {
    if ( diplomacyMessageId_19AA40 < 1000 )
    {
      word_19AA36 = diplomacyMessageId_19AA40;
      FormatDiplomacyMessage_1D565(diplomacyMessageId_19AA40, currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, (char *)&diplomacyText_19A64A);   /* wave 183: 16F96 ecx/ebx/edx/eax */
    }
    else
    {
      diplomacyMessageId_19AA40 = 0;
      word_19AA36 = 0;
    }
  }
  LOWORD(v18) = (int16_t)MeasureTextHeightAlt_103CAF(470, (int)&diplomacyText_19A64A) / 2;
  PrintWrappedTextAltEx_103BC4(0x50u, 440 - v18, 470, (int)&diplomacyText_19A64A, 2);
  switch ( players_197F98[(uint8_t)diplomacyPartner_19AA66].color )
  {
    case 0:
      LOWORD(v18) = 243;
      break;
    case 1:
      LOWORD(v18) = 240;
      break;
    case 2:
      LOWORD(v18) = 253;
      break;
    case 3:
      LOWORD(v18) = 227;
      break;
    case 4:
      LOWORD(v18) = 245;
      break;
    case 5:
      LOWORD(v18) = 235;
      break;
    case 6:
      LOWORD(v18) = 244;
      break;
    case 7:
      LOWORD(v18) = 241;
      break;
    default:
      break;
  }
  v4 = v18;
  v5 = 0;
  do
  {
    v6 = (int16_t)v5++;
    *((_BYTE *)v13 + v6) = v4;
  }
  while ( (int16_t)v5 < 8 );
  LOBYTE(v13[0]) = 0;
  SetFontEffectColors_120DED(0, 0);
  SetFontStyleShadow_120CCB(4, (int)v13);
  if ( players_197F98[(uint8_t)diplomacyPartner_19AA66].objective == 100 )
  {
    strcpy((char *)v13, (char *)dword_19A2A0);
    v7 = (int16_t *)v13;
    DecodeMsgPlayerNum_24D4C((char *)v13, (uint8_t)diplomacyPartner_19AA66, (int16_t)((uint8_t)diplomacyPartner_19AA66 + 1), 120);
  }
  else
  {
    strcpy((char *)v13, (char *)dword_19A298);
    v7 = (int16_t *)v13;
    DecodeMsgPlayer_24D30((char *)v13, (uint8_t)diplomacyPartner_19AA66, 120);
  }
  v8 = (int)v13;
  v9 = 10;
  PrintCentered_1210FD(320, 10, (int)v13);
  if ( (uint8_t)gameMode_199F3A >= 2u )
  {
    v9 = (uint8_t*)players_197F98;
    if ( players_197F98[(uint8_t)diplomacyPartner_19AA66].objective == 100 )
    {
      v10 = strlen(byte_19A550) + 1;
      v7 = (int16_t *)&byte_19A550[v10];
      if ( v10 != 1 )
      {
        SetFontEffectColors_120DED(248, 248);
        SetFontStyleShadow_120CCB(4, (int)&unk_180DCC);
        v8 = (int)v13;
        sprintf(v13, "%s sez: %s", (char *)((uint8_t*)players_197F98 + 3753 * (uint8_t)diplomacyPartner_19AA66 + 1), byte_19A550);
        v9 = 29;
        PrintCentered_1210FD(320, 29, (int)v13);
      }
    }
  }
  v11 = word_19AA44;
  if ( word_19AA44 != -1 )
  {
    v8 = 1;
    v9 = -1;
    v11 = PlayMusic_24677((int16_t)(word_19AA44 + 100), -1, 1);
  }
  ServiceAudioTick_FE8BE(v11, v9, v8, v7);
  if ( word_19AA48 == 1 )
    sub_11C817();
  return SetFontEffectColors_120DED(248, 248);
}
// 24D4C: using guessed type int DecodeMsgPlayerNum_24D4C(_DWORD, _DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BE2: using guessed type char byte_199BE2;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A298: using guessed type int dword_19A298;
// 19A2A0: using guessed type int dword_19A2A0;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA44: using guessed type int16_t word_19AA44;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA65: using guessed type char byte_19AA65;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (00017227) --------------------------------------------------------
int16_t sub_17227( int a1, int a2, int a3, int16_t *a4)
{
  int v4; // ecx
  int v5; // esi
  int16_t v6; // cx
  char *v7; // esi
  char *v8; // edi
  void *v9; // edx
  int16_t v10; // ax
  int16_t v11; // cx
  char *v12; // esi
  char *v13; // edi
  int16_t v14; // ax
  int16_t v15; // dx
  uint16_t v16; // dx
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int16_t *v22; // [esp-4h] [ebp-28h]
  int16_t *v23; // [esp-4h] [ebp-28h]
  _BYTE v26[16]; // [esp+8h] [ebp-1Ch] BYREF
  int v27; // [esp+18h] [ebp-Ch]
  int v28; // [esp+1Ch] [ebp-8h] BYREF
  char v29; // [esp+20h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  v29 = a3;
  v27 = 0;
  while ( !(_WORD)v27 )
  {
    v4 = 0;
    do
    {
      v5 = (int16_t)v4++;
      v26[v5] = 1;
    }
    while ( (int16_t)v4 < 5 );
    if ( *(char *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) < 4 )
      v26[0] = 0;
    else
      v26[1] = 0;
    v26[2] = IsIndependentOf_E4CD2(a1, a2);
    if ( v29 || (int16_t)GetPlayerRelation_50FDF(a1, a2) > -100 )
    {
      if ( word_19AA48 == 1 )
        v27 = 1;
      AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
      sub_117174(1);
      SetFontEffectColors_120DED(0, 248);
      SetFontStyleOutline_120D79(4, (int)&unk_180DCC);
      SetFontColors2_120EB9((int)&unk_180DD4);
      SetFontColors3_120F07((int)&unk_180DDC);
      SetFontLineSpacing_120E24(4);
      if ( v29 == 1 )
      {
        v6 = 0;
        do
        {
          v7 = (char *)dword_19A0E8[v6];
          v8 = &byte_19A744[50 * v6++];
          v22 = (int16_t *)v8;
          strcpy(v8, v7);
          a4 = v22;
        }
        while ( v6 < 6 );
        v9 = &unk_180E16;
        v10 = 6;
      }
      else
      {
        v11 = 0;
        do
        {
          v12 = (char *)dword_19A1E8[v11];
          v13 = &byte_19A744[50 * v11++];
          v23 = (int16_t *)v13;
          strcpy(v13, v12);
          a4 = v23;
        }
        while ( v11 < 5 );
        v9 = &unk_180E0C;
        v10 = 5;
      }
      SetDiplomacyListHelp_1FC13(v10, (int)v9);
      v28 = 0;
      v14 = RunListMenu_11C4C1(10, 118, 245, dword_19A2D4, byte_19A744, 50, (int16_t *)&v28, (int)v26, 17, 0, 0, 0, 0);
      v15 = v14;
      if ( v29 == 1 && v14 == 3 )
        v15 = 5;
      v16 = v15 + 1;
      switch ( v16 )
      {
        case 0u:
        case 4u:
        case 5u:
          v27 = 1;
          if ( v29 == 1 )
          {
            byte_19A190 = a1;
            byte_19A191 = a2;
            word_19AA48 = 1;
            word_19A194 = 130;
            v17 = (int16_t)players_197F98[a2].networkPlayerId;
            word_19A196 = -1;
            v18 = NetSendMessage_F6816(v17, 2000, (int)&byte_19A190, 8u);
            ServiceAudioTick_FE8BE(v18, 2000, (int)&byte_19A190, a4);
          }
          break;
        case 1u:
          diplomacyText_19A64A = byte_178A64;
          word_19AA36 = -1;
          a4 = (int16_t *)sub_19997(a1, a2, 3u);
          LowerRelations_524C3(a1, a2);
          if ( (_WORD)a4 == 1 )
            MakePeace_524FB(a1, a2);
          break;
        case 2u:
          v19 = ConfirmDeclareWar_179F4(a1, a2, a4);
          if ( (_WORD)v19 == 1 )
          {
            v27 = v19;
            DiplomacyWaitForClick_19919(a4);
            word_19AA48 = 1;
          }
          break;
        case 3u:
          v20 = ConfirmSurrender_1D0F8(a1, a2, a4);
          if ( (_WORD)v20 == 1 )
          {
            v27 = v20;
            word_19AA48 = 1;
          }
          break;
        case 6u:
          sub_200C3((int16_t *)a2, a1, 245, v16);
          if ( word_19AA48 == 1 )
            v27 = 1;
          break;
        default:
          continue;
      }
    }
    else
    {
      if ( diplomacyMessageId_19AA40 != word_19AA36 )
        DiplomacyWaitForClick_19919(a4);
      diplomacyMessageId_19AA40 = 130;
      v27 = 1;
      DiplomacyWaitForClick_19919(a4);
    }
  }
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  return sub_117174(1);
}
// 178A64: using guessed type char byte_178A64;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A0E8: using guessed type int dword_19A0E8[];
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19A1E8: using guessed type int dword_19A1E8[];
// 19A2D4: using guessed type int dword_19A2D4;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA48: using guessed type int16_t word_19AA48;


//----- (0001758C) --------------------------------------------------------
void DiplomacyMenuLoop_1758C(int16_t *a1)
{
  int v1; // eax
  int v2; // edx
  int16_t v3; // dx
  char *v4; // esi
  char *v5; // edi
  int v6; // eax
  int v7; // eax
  int16_t *v8; // [esp-4h] [ebp-1Ch]
  _BYTE v9[16]; // [esp+0h] [ebp-18h] BYREF
  int v10; // [esp+10h] [ebp-8h]
  int v11; // [esp+14h] [ebp-4h] BYREF

  v10 = 0;
  if ( players_197F98[(uint8_t)diplomacyPartner_19AA66].objective != 100 )
    sub_26D19(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, &word_19AA4C, (int)byte_19A2DC, (int)byte_19A3B0);
  while ( !(_WORD)v10 )
  {
    v1 = 0;
    do
    {
      v2 = (int16_t)v1++;
      v9[v2] = 1;
    }
    while ( (int16_t)v1 < 9 );
    if ( g_orion150 )   /* 1.50 017607: call sub_1692A2 */
    sub_1692A2(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, v9);
  else
  sub_17847(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, v9);   /* wave 183: 17606 call sub_17847 */
    if ( (int16_t)GetPlayerRelation_50FDF(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66) > -100 )
    {
      AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
      sub_117174(1);
      v3 = 0;
      do
      {
        v4 = (char *)dword_19A248[v3];
        v5 = &byte_19A744[50 * v3++];
        v8 = (int16_t *)v5;
        strcpy(v5, v4);
        a1 = v8;
      }
      while ( v3 < 9 );
      SetFontEffectColors_120DED(0, 248);
      SetFontStyleOutline_120D79(4, (int)&unk_180DCC);
      SetFontColors2_120EB9((int)&unk_180DD4);
      SetFontColors3_120F07((int)&unk_180DDC);
      SetFontLineSpacing_120E24(4);
      SetDiplomacyListHelp_1FC13(9, (int)&unk_180DE4);
      v11 = 0;
      switch ( (uint16_t)RunListMenu_11C4C1(
                                   10,
                                   118,
                                   245,
                                   dword_19A2D4,
                                   byte_19A744,
                                   50,
                                   (int16_t *)&v11,
                                   (int)v9,
                                   17,
                                   0,
                                   0,
                                   0,
                                   0) )
      {
        case 0xFFFF:
        case 7u:
          v10 = 1;
          continue;
        case 0u:
          diplomacyText_19A64A = byte_178A64;
          ProposeTreatyMenu_17D5B(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          continue;
        case 1u:
          diplomacyText_19A64A = byte_178A64;
          BreakTreatyMenu_180D4(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          continue;
        case 2u:
          diplomacyText_19A64A = byte_178A64;
          sub_18B79(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          continue;
        case 3u:
          diplomacyText_19A64A = byte_178A64;
          sub_194C5(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          continue;
        case 4u:
          diplomacyText_19A64A = byte_178A64;
          ChooseTechTrade_1CB4D(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          continue;
        case 5u:
          v6 = ConfirmDeclareWar_179F4(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, a1);
          if ( (_WORD)v6 != 1 )
            continue;
          v10 = v6;
          break;
        case 6u:
          v7 = ConfirmSurrender_1D0F8(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, a1);
          if ( (_WORD)v7 == 1 )
            v10 = v7;
          continue;
        default:
          continue;
      }
    }
    else
    {
      if ( diplomacyMessageId_19AA40 != word_19AA36 )
        DiplomacyWaitForClick_19919(a1);
      diplomacyMessageId_19AA40 = 130;
      v10 = 1;
    }
    DiplomacyWaitForClick_19919(a1);
  }
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  sub_117174(1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x17204 je epilog funkce */
}
// 178A64: using guessed type char byte_178A64;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A248: using guessed type int dword_19A248[];
// 19A2D4: using guessed type int dword_19A2D4;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA4C: using guessed type int16_t word_19AA4C;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (00017847) --------------------------------------------------------
_BOOL1 sub_17847( int a1, int a2, _BYTE *a3)
{
  int v3; // ecx
  _BYTE *v4; // eax
  _BOOL1 result; // al
  int16_t v6; // [esp+0h] [ebp+76h]
  int16_t v7; // [esp+4h] [ebp+7Ah]
  _DWORD v8[212]; // [esp+8h] [ebp+7Eh] BYREF
  int v9; // [esp+358h] [ebp+3CEh]
  int16_t v10; // [esp+35Ch] [ebp+3D2h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v7 = a1;   /* wave 183: push eax -> ebp-35Ch (sub ebp frame, Hex-Rays left it unset) */
  v6 = a2;   /* wave 183: push edx -> ebp-360h */
  if ( *(char *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) < 4 )
  {
    if ( players_197F98[a2].objective == 100 )
    {
      v9 = v7;
      word_19AA4C = 0;
      GetTradeableTechs_27094(v6, v7, 0, 0xC343CB00, byte_19A2DC, v8, &v10, 1);
      if ( v10 > 0 )
        GetTradeableTechs_27094(v9, v6, 0, 0xC343CB00, byte_19A2DC, v8, &word_19AA4C, 1);
    }
    a3[4] = 0;
    if ( word_19AA4C > 0 && !(g_orion150 && *Hook150_Eseg(0x23F191) == 1) )   /* 1.50 017911 */
      a3[4] = 1;
  }
  else
  {
    a3[1] = 0;
    a3[5] = 0;
    a3[2] = 0;
    a3[4] = 0;
  }
  v3 = 3753 * v7 + (uint8_t*)players_197F98;
  v4 = (_BYTE *)(v3 + v6);
  a3[1] = 0;
  if ( v4[1583] == 1 || v4[1591] == 1 || *(int16_t *)(v3 + 2 * v6 + 1599) > 0 || v4[1575] == 1 || v4[1575] == 2 )
    a3[1] = 1;
  if ( !(uint16_t)CanProposeTreaty_5265E(v7, v6, 7u)
    && !(uint16_t)CanProposeTreaty_5265E(v7, v6, 8u)
    && !(uint16_t)CanProposeTreaty_5265E(v7, v6, 3u)
    && !(uint16_t)CanProposeTreaty_5265E(v7, v6, 1u)
    && !(uint16_t)CanProposeTreaty_5265E(v7, v6, 2u) )
  {
    *a3 = 0;
  }
  a3[6] = 0;
  result = IsIndependentOf_E4CD2(v7, v6);
  if ( result )
    a3[6] = 1;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19AA4C: using guessed type int16_t word_19AA4C;


//----- (000179F4) --------------------------------------------------------
int ConfirmDeclareWar_179F4(int a1, int a2, int16_t *a3)
{
  int v1; // esi
  int v2; // eax
  int v3; // eax
  int16_t v5; // [esp+0h] [ebp+76h]
  int16_t v6; // [esp+4h] [ebp+7Ah]
  char v7[400]; // [esp+8h] [ebp+7Eh] BYREF
  char v8[80]; // [esp+198h] [ebp+20Eh] BYREF

  a1 = (int16_t)a1;   /* eax spilled to var_1E4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_1E8 (word ptr): read as a word */
  v6 = (int16_t)a1;   /* wave 183: push eax -> ebp-1E4h (sub ebp frame, Hex-Rays left it unset) */
  v5 = (int16_t)a2;   /* wave 183: push edx -> ebp-1E8h */
  SetDiplomacyScreenHelp_1FD06(614);
  LoadLbxMessage_249F9(aJimtext2Lbx, 59, v7, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 60, v8, 80);
  v1 = 0;
  if ( (int16_t)DiplomacyChoiceList_19DE8(1, (int)v7, 1, (int)v8) != -1 )
  {
    v1 = 1;
    if ( players_197F98[v5].objective == 100 )
    {
      if ( gameMode_199F3A == 1 )
      {
        OpenDiplomatAnimation_1B881(v6);
        FormatDeclaredWarMessage_18596((int16_t)v6);
        DiplomacyWaitForClick_19919(a3);
        OpenDiplomatAnimation_1B881(v5);
      }
      else
      {
        byte_19A190 = v6;
        byte_19A191 = v5;
        word_19A196 = diplomacyMessageId_19AA40;
        word_19A192 = 0;
        v2 = (int16_t)players_197F98[v5].networkPlayerId;
        word_19A194 = 1002;
        v3 = NetSendMessage_F6816(v2, 2000, (int)&byte_19A190, 8u);
        ServiceAudioTick_FE8BE(v3, 2000, (int)&byte_19A190, a3);
      }
      diplomacyMessageId_19AA40 = 160;
    }
    else
    {
      sub_536BC(v6, v5, &diplomacyMessageId_19AA40);
    }
    DeclareWar_51078(v6, v5);
    LowerRelations_524C3(v6, v5);
  }
  return v1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (00017B51) --------------------------------------------------------
void *PlayDiplomatAnimation_17B51()
{
  int16_t v0; // ax

  v0 = 2 * players_197F98[(uint8_t)diplomacyPartner_19AA66].picture;
  word_19994C = 0;
  OpenFileAnimation_12C607((int)aDiplomatLbx_0, (int16_t)(v0 + 13), 639, 479);
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  DrawFileAnimationFrame_12C7CC();
  return CopyOffToBack_124DEC();
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (00017BB2) --------------------------------------------------------
int OpenDiplomatGreetingAnim_17BB2(int a1, int a2, int a3, int a4)
{
  int16_t v4; // bx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = a1;
  OpenFileAnimation_12C607(
    (int)aDiplomatLbx_0,
    (int16_t)(2 * players_197F98[(uint8_t)diplomacyPartner_19AA66].picture + 14),
    a1,
    a4);
  result = SetFileAnimationFrame_12D6B2(v4 == 0);
  if ( !byte_199BE2 )
    return DrawNextFileAnimationFrame_12CD2D();
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199BE2: using guessed type char byte_199BE2;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (00017C07) --------------------------------------------------------
/* wave 183: rewritten from asm 17C07-17D18 (Hex-Rays failed): diplomacy
   message - text, then wait up to 38 frames for a click / key */
int ShowDiplomatGreeting_17C07(void)
{
  int16_t done = 0, i;
  int r, hit;

  DrawDiplomatPortrait_1B92E((int16_t *)(intptr_t)(uint8_t)diplomacyPartner_19AA66);
  FormatDiplomacyMessage_1D565(diplomacyMessageId_19AA40, currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, (char *)&diplomacyText_19A64A);
  PlayDiplomatAnimation_17B51();
  r = SetMouseList_123E6C((int)&defaultMouseList_17CF00, 1);
  if ( !byte_19AA65 )
    return r;   /* 17C52 jz loc_17205 (eax = SetMouseList_123E6C) */
  AssignAutoFunction_1191CA((int)DrawDiplomatGreeting_17D1D, 2);
  SetFileAnimationFrame_12D6B2(1);
  if ( !byte_199BE2 )
    done = 1;
  for ( i = 0; i < 38 && !done; ++i )
  {
    MarkTime_12C2A0();
    ClearFields_11C2F0();
    hit = AddHiddenField_11438B(0, 0, 639, 479, (char *)&byte_178A64, 0);
    if ( (int16_t)GetInput_1171AB(0, 0, 0, 0) == (int16_t)hit || KeyPressed_12C392() == 1 )
      done = 1;
    if ( !done )
    {
      SetPageOff_124D41();
      DrawNextFileAnimationFrame_12CD2D();
      PlayMusic_24677((int16_t)(word_19AA44 + 100), -1, 1);
      TogglePagesWithAudio_1077D(0, 0, 0, 0);
      ReleaseTime_12C2C6(2);
    }
  }
  return OpenDiplomatGreetingAnim_17BB2(done, 0, 0, 0);
}


//----- (00017D1D) --------------------------------------------------------
int DrawDiplomatGreeting_17D1D()
{
  SetPageOff_124D41();
  DrawNextFileAnimationFrame_12CD2D();
  return PlayMusic_24677((int16_t)(word_19AA44 + 100), -1, 1);
}
// 19AA44: using guessed type int16_t word_19AA44;


//----- (00017D5B) --------------------------------------------------------
void ProposeTreatyMenu_17D5B( int a1, int a2)
{
  int v2; // eax
  int v3; // ecx
  int16_t v4; // cx
  char *v5; // esi
  char *v6; // edi
  int16_t v7; // di
  int16_t v8; // bx
  int16_t v9; // ax
  _BYTE v11[16]; // [esp+8h] [ebp-18h] BYREF
  int v12; // [esp+18h] [ebp-8h]
  int v13; // [esp+1Ch] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* edx spilled to var_20 (word ptr): read as a word */
  v2 = 0;
  do
  {
    v3 = (int16_t)v2++;
    v11[v3] = 1;
  }
  while ( (int16_t)v2 < 7 );
  v11[0] = CanProposeTreaty_5265E(a1, a2, 7u);
  v11[1] = CanProposeTreaty_5265E(a1, a2, 8u);
  v11[2] = CanProposeTreaty_5265E(a1, a2, 3u);
  v11[3] = CanProposeTreaty_5265E(a1, a2, 1u);
  v11[4] = CanProposeTreaty_5265E(a1, a2, 2u);
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  v4 = 0;
  sub_117174(1);
  do
  {
    v5 = (char *)dword_19A1A0[v4];
    v6 = &byte_19A744[50 * v4++];
    strcpy(v6, v5);
  }
  while ( v4 < 7 );
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  SetDiplomacyListHelp_1FC13(7, (int)&unk_180E22);
  v7 = 0;
  v13 = 0;
  switch ( (uint16_t)RunListMenu_11C4C1(
                               10,
                               118,
                               245,
                               dword_19A19C,
                               byte_19A744,
                               50,
                               (int16_t *)&v13,
                               (int)v11,
                               17,
                               0,
                               0,
                               0,
                               0) )
  {
    case 0u:
      word_19AA36 = -1;
      v7 = sub_19997(a1, a2, 7u);
      LowerRelations_524C3(a1, a2);
      *(_WORD *)(2 * a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1695) -= 20;
      if ( v7 == 1 )
        SignTradeTreaty_5223F(a1, a2);
      break;
    case 1u:
      word_19AA36 = -1;
      v7 = sub_19997(a1, a2, 8u);
      LowerRelations_524C3(a1, a2);
      *(_WORD *)(2 * a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1695) -= 20;
      if ( v7 == 1 )
        SignResearchTreaty_52150(a1, a2);
      break;
    case 2u:
      word_19AA36 = -1;
      v7 = sub_19997(a1, a2, 3u);
      LowerRelations_524C3(a1, a2);
      v12 = 3753 * a1;
      *(_WORD *)(2 * a2 + v12 + (uint8_t*)players_197F98 + 1727) -= 20;
      if ( v7 == 1 )
        MakePeace_524FB(a1, a2);
      break;
    case 3u:
      word_19AA36 = -1;
      v7 = sub_19997(a1, a2, 1u);
      LowerRelations_524C3(a1, a2);
      *(_WORD *)(3753 * a1 + (uint8_t*)players_197F98 + 2 * a2 + 1679) -= 20;
      if ( v7 == 1 )
      {
        v8 = 1;
        v9 = a1;
        goto LABEL_18;
      }
      break;
    case 4u:
      word_19AA36 = -1;
      v7 = sub_19997(a1, a2, 2u);
      LowerRelations_524C3(a1, a2);
      *(_WORD *)(3753 * a1 + (uint8_t*)players_197F98 + 2 * a2 + 1679) -= 20;
      if ( v7 == 1 )
      {
        v8 = 2;
        v9 = a1;
LABEL_18:
        sub_5232E(v9, a2, v8);
      }
      break;
    default:
      break;
  }
  if ( v7 == 1 && players_197F98[a2].objective != 100 )
    sub_26D19(a1, a2, &word_19AA4C, (int)&byte_19A2DC, (int)&byte_19A3B0);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A19C: using guessed type int dword_19A19C;
// 19A1A0: using guessed type int dword_19A1A0[];
// 19A2DC: using guessed type char byte_19A2DC;
// 19A3B0: using guessed type char byte_19A3B0;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA4C: using guessed type int16_t word_19AA4C;


//----- (000180D4) --------------------------------------------------------
void BreakTreatyMenu_180D4( int a1, int a2)
{
  int v2; // eax
  int v3; // edx
  int16_t v4; // dx
  char *v5; // esi
  char *v6; // edi
  int16_t *v7; // edi
  int16_t v8; // dx
  int16_t v9; // ax
  uint16_t v10; // bx
  int16_t *v11; // [esp-4h] [ebp-20h]
  _BYTE v14[16]; // [esp+8h] [ebp-14h] BYREF
  int v15; // [esp+18h] [ebp-4h] BYREF

  v2 = 0;
  do
  {
    v3 = (int16_t)v2++;
    v14[v3] = 0;
  }
  while ( (int16_t)v2 < 7 );
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1583) == 1 )
    v14[0] = 1;
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1591) == 1 )
    v14[1] = 1;
  if ( *(int16_t *)(3753 * a1 + (uint8_t*)players_197F98 + 2 * a2 + 1599) > 0 )
    v14[2] = 1;
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1575) == 1 )
    v14[3] = 1;
  if ( *(_BYTE *)(a2 + (uint8_t*)players_197F98 + 3753 * a1 + 1575) == 2 )
    v14[4] = 1;
  v14[5] = 1;
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  sub_117174(1);
  v4 = 0;
  do
  {
    v5 = (char *)dword_19A200[v4];
    v6 = &byte_19A744[50 * v4++];
    v11 = (int16_t *)v6;
    strcpy(v6, v5);
    v7 = v11;
  }
  while ( v4 < 7 );
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  SetDiplomacyListHelp_1FC13(7, (int)&unk_180E30);
  v15 = 0;
  switch ( (uint16_t)RunListMenu_11C4C1(
                               10,
                               118,
                               245,
                               dword_19A1FC,
                               byte_19A744,
                               50,
                               (int16_t *)&v15,
                               (int)v14,
                               17,
                               0,
                               0,
                               0,
                               0) )
  {
    case 0u:
      v8 = a2;
      v9 = a1;
      v10 = 7;
      goto LABEL_17;
    case 1u:
      v8 = a2;
      v9 = a1;
      v10 = 8;
      goto LABEL_17;
    case 2u:
      v9 = a1;
      v8 = a2;
      word_19AA36 = -1;
      if ( *(_WORD *)((uint8_t*)players_197F98 + 3753 * a1 + 2 * a2 + 1599) == 1 )
        v10 = 9;
      else
        v10 = 10;
      goto LABEL_24;
    case 3u:
      v8 = a2;
      v9 = a1;
      v10 = 1;
LABEL_17:
      word_19AA36 = -1;
      goto LABEL_24;
    case 4u:
      v8 = a2;
      v9 = a1;
      v10 = 2;
      word_19AA36 = -1;
LABEL_24:
      ApplyBreakTreaty_18309(v9, v8, v10, v7);
      break;
    default:
      break;
  }
  return;   /* wave 184: 17F39 is the epilogue */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A1FC: using guessed type int dword_19A1FC;
// 19A200: using guessed type int dword_19A200[];
// 19AA36: using guessed type int16_t word_19AA36;


//----- (00018309) --------------------------------------------------------
void ApplyBreakTreaty_18309( int a1, int a2, unsigned int a3, int16_t *a4)
{
  int v4; // eax
  int v5; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( players_197F98[a2].objective == 100 )
  {
    if ( gameMode_199F3A == 1 )
    {
      OpenDiplomatAnimation_1B881(a1);
      sub_1883A(a2, a3);
      diplomacyMessageId_19AA40 = 0;
      word_19AA36 = 0;
      DiplomacyWaitForClick_19919(a4);
      OpenDiplomatAnimation_1B881(a2);
    }
    else
    {
      byte_19A190 = a1;
      byte_19A191 = a2;
      word_19A196 = diplomacyMessageId_19AA40;
      word_19A194 = 1001;
      v4 = (int16_t)players_197F98[a2].networkPlayerId;
      word_19A192 = a3;
      v5 = NetSendMessage_F6816(v4, 2000, (int)&byte_19A190, 8u);
      ServiceAudioTick_FE8BE(v5, 2000, (int)&byte_19A190, a4);
    }
  }
  if ( a3 < 7u )
  {
    if ( !a3 )
      return;
    if ( a3 <= 1u )
    {
      BreakTreaty_5138E(a1, a2);
      if ( players_197F98[a2].objective != 100 )
        goto LABEL_26;
    }
    else
    {
      if ( a3 != 2 )
        return;
      BreakTreaty_5138E(a1, a2);
      if ( players_197F98[a2].objective != 100 )
      {
LABEL_26:
        sub_533F4(a1, a2, &diplomacyMessageId_19AA40);
        return;
      }
    }
    diplomacyMessageId_19AA40 = 153;
    return;
  }
  if ( a3 <= 7u )
  {
    CancelTradeTreaty_519AC(a1, a2);
    if ( players_197F98[a2].objective == 100 )
      diplomacyMessageId_19AA40 = 156;
    else
      sub_5356C(a1, a2, &diplomacyMessageId_19AA40);
  }
  else if ( a3 <= 8u )
  {
    CancelResearchTreaty_5175B(a1, a2);
    if ( players_197F98[a2].objective == 100 )
      diplomacyMessageId_19AA40 = 158;
    else
      sub_534C9(a1, a2, &diplomacyMessageId_19AA40);
  }
  else if ( a3 <= 0xAu )
  {
    CancelTribute_51C02(a1, a2);
    if ( players_197F98[a2].objective == 100 )
      diplomacyMessageId_19AA40 = 171;
    else
      sub_5360F(a1, a2, &diplomacyMessageId_19AA40);
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (00018560) --------------------------------------------------------
void FormatSurrenderedMessage_18560(int a1)
{
  LoadLbxMessage_249F9(aJimtext2Lbx, 13, &diplomacyText_19A64A, 250);
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  DecodeMsgPlayer_24D30(&diplomacyText_19A64A, (int16_t)a1, 250);   /* wave 182: 0x18589 edx = a1 */
}
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (00018596) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x18575 */
int FormatDeclaredWarMessage_18596(int a1)
{
  int r1;

  r1 = LoadLbxMessage_249F9((int)(intptr_t)&aJimtext2Lbx, 14, (int)(intptr_t)&diplomacyText_19A64A, 250);
  DecodeMsgPlayer_24D30(&diplomacyText_19A64A, (int16_t)a1, 250);
  return 0;
}


//----- (000185BD) --------------------------------------------------------
void FormatGiftMessage_185BD( int a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  switch ( a2 )
  {
    case 1:
      LoadLbxMessage_249F9(aJimtext2Lbx, 18, &diplomacyText_19A64A, 250);
      a3 = (int16_t)a3;
      goto LABEL_8;
    case 2:
      LoadLbxMessage_249F9(aJimtext2Lbx, 15, &diplomacyText_19A64A, 250);
      if ( (_WORD)a3 == 1 )
        a3 = 5;
      else
        a3 = 10;
LABEL_8:
      DecodeMsgPlayerNum_24D4C(&diplomacyText_19A64A, a1, a3, 250);
      break;
    case 3:
      LoadLbxMessage_249F9(aJimtext2Lbx, 16, &diplomacyText_19A64A, 250);
      DecodeMsgPlayerTech_24D83(&diplomacyText_19A64A, (int16_t)a1, (int16_t)a3, 250);
      break;
    case 4:
      LoadLbxMessage_249F9(aJimtext2Lbx, 17, &diplomacyText_19A64A, 250);
      DecodeMsgPlayerStar_24D6A(&diplomacyText_19A64A, (int16_t)a1, (int16_t)a3, 250);
      break;
    default:
      return;
  }
}
// 24D4C: using guessed type int DecodeMsgPlayerNum_24D4C(_DWORD, _DWORD, _DWORD, _DWORD);
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (000186D3) --------------------------------------------------------
void FormatDemandMessage_186D3( int a1, int a2, int a3, int a4)   /* wave 182: a4 = ecx (edi) */
{
  int v4; // edx
  int v5; // ebx
  int v6; // edx

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a3 )
  {
    case 0:
      v4 = 19;
      goto LABEL_3;
    case 1:
      v4 = 20;
      goto LABEL_3;
    case 2:
      v4 = 21;
LABEL_3:
      LoadLbxMessage_249F9(aJimtext2Lbx, v4, &diplomacyText_19A64A, 250);
      DecodeMsgTwoPlayers_24DF0(&diplomacyText_19A64A, (int16_t)a1, (int16_t)a4, 250);
      return;
    case 3:
      LoadLbxMessage_249F9(aJimtext2Lbx, 22, &diplomacyText_19A64A, 250);
      v5 = 5;
      goto LABEL_7;
    case 4:
      LoadLbxMessage_249F9(aJimtext2Lbx, 22, &diplomacyText_19A64A, 250);
      v5 = 10;
LABEL_7:
      DecodeMsgPlayerNum_24D4C(&diplomacyText_19A64A, a1, v5, 250);
      return;
    case 5:
      v6 = 23;
      goto LABEL_13;
    case 6:
      LoadLbxMessage_249F9(aJimtext2Lbx, 24, &diplomacyText_19A64A, 250);
      DecodeMsgPlayerTech_24D83(&diplomacyText_19A64A, (int16_t)a1, (int16_t)a4, 250);
      return;
    case 7:
      LoadLbxMessage_249F9(aJimtext2Lbx, 25, &diplomacyText_19A64A, 250);
      DecodeMsgPlayerStar_24D6A(&diplomacyText_19A64A, (int16_t)a1, (int16_t)a4, 250);
      return;
    case 8:
      v6 = 26;
LABEL_13:
      LoadLbxMessage_249F9(aJimtext2Lbx, v6, &diplomacyText_19A64A, 250);
      DecodeMsgPlayer_24D30(&diplomacyText_19A64A, (int16_t)a1, 250);
      break;
    default:
      return;
  }
}
// 24D4C: using guessed type int DecodeMsgPlayerNum_24D4C(_DWORD, _DWORD, _DWORD, _DWORD);
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (0001883A) --------------------------------------------------------
void sub_1883A(int a1, unsigned int a2)
{
  int v2; // edx

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 >= 7u )
  {
    if ( a2 <= 7u )
    {
      v2 = 27;
    }
    else if ( a2 <= 8u )
    {
      v2 = 28;
    }
    else
    {
      if ( a2 > 0xAu )
        return;
      v2 = 29;
    }
LABEL_15:
    LoadLbxMessage_249F9(aJimtext2Lbx, v2, &diplomacyText_19A64A, 250);
    DecodeMsgPlayer_24D30(&diplomacyText_19A64A, (int16_t)a1, 250);
    return;
  }
  if ( !a2 )
    return;
  if ( a2 <= 1u )
  {
    v2 = 30;
    goto LABEL_15;
  }
  if ( a2 == 2 )
  {
    v2 = 31;
    goto LABEL_15;
  }
}
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (000188E0) --------------------------------------------------------
char sub_188E0(int a1, int a2, unsigned int a3, int a4)
{
  int v4; // edx
  char result; // al

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  if ( a3 >= 7u )
  {
    if ( a3 <= 7u )
    {
      if ( a4 == 3 )
        v4 = 32;
      else
        v4 = 33;
    }
    else if ( a3 <= 8u )
    {
      if ( a4 == 3 )
        v4 = 34;
      else
        v4 = 35;
    }
    else
    {
      if ( a3 > 0xAu )
        return result;
      if ( a4 == 3 )
        v4 = 36;
      else
        v4 = 37;
    }
    return LoadLbxMessage_249F9(aJimtext2Lbx, v4, &diplomacyText_19A64A, 250);
  }
  if ( a3 )
  {
    if ( a3 <= 1u )
    {
      if ( a4 == 3 )
        v4 = 38;
      else
        v4 = 39;
      return LoadLbxMessage_249F9(aJimtext2Lbx, v4, &diplomacyText_19A64A, 250);
    }
    if ( a3 == 2 )
    {
      if ( a4 == 3 )
        v4 = 40;
      else
        v4 = 41;
      return LoadLbxMessage_249F9(aJimtext2Lbx, v4, &diplomacyText_19A64A, 250);
    }
  }
  return result;
}
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (000189EC) --------------------------------------------------------
char sub_189EC( unsigned int a1)
{
  int v1; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 >= 3u )
  {
    if ( a1 <= 3u )
    {
      v1 = 66;
    }
    else if ( a1 < 8u )
    {
      if ( a1 != 7 )
        return a1;
      v1 = 42;
    }
    else if ( a1 <= 8u )
    {
      v1 = 43;
    }
    else
    {
      if ( a1 > 0xAu )
        return a1;
      v1 = 44;
    }
    goto LABEL_17;
  }
  if ( a1 )
  {
    if ( a1 <= 1u )
      v1 = 45;
    else
      v1 = 46;
LABEL_17:
    LOBYTE(a1) = LoadLbxMessage_249F9(aJimtext2Lbx, v1, &diplomacyText_19A64A, 250);
  }
  return a1;
}
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (00018A97) --------------------------------------------------------
int FormatTradeOfferMessage_18A97(int a1, int a2, int a3, int a4)
{
  LoadLbxMessage_249F9(aJimtext2Lbx, 47, &diplomacyText_19A64A, 250);
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  return DecodeMsgPlayerTwoTechs_24DC5(&diplomacyText_19A64A, (int16_t)a1, (int16_t)a2, (int16_t)a4, (int16_t)a3, 250);   /* wave 182: 0x18AD1 */
}
// 24DC5: using guessed type _DWORD DecodeMsgPlayerTwoTechs_24DC5(int16_t, int16_t);
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (00018AE2) --------------------------------------------------------
int FormatTechRequestMessage_18AE2(int a1, int a2, int a3)
{
  LoadLbxMessage_249F9(aJimtext2Lbx, 48, &diplomacyText_19A64A, 250);
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  return DecodeMsgTwoPlayersTech_24D9C(&diplomacyText_19A64A, (int16_t)a1, (int16_t)a2, (int16_t)a3, 250);   /* wave 182: 0x18B1A */
}
// 24D9C: using guessed type _DWORD DecodeMsgTwoPlayersTech_24D9C(int16_t);
// 19A64A: using guessed type char diplomacyText_19A64A;


//----- (00018B27) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x18A89 */
int FormatExchangeAgreedMessage_18B27(void)
{
  int r1;

  r1 = LoadLbxMessage_249F9((int)(intptr_t)&aJimtext2Lbx, 49, (int)(intptr_t)&diplomacyText_19A64A, 250);
  return r1;
}


//----- (00018B3E) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x18A89 */
int FormatExchangeRefusedMessage_18B3E(void)
{
  int r1;

  r1 = LoadLbxMessage_249F9((int)(intptr_t)&aJimtext2Lbx, 50, (int)(intptr_t)&diplomacyText_19A64A, 250);
  return r1;
}


//----- (00018B79) --------------------------------------------------------
/* wave 183: rewritten from asm 18B79-194C4 - eax = a1 (who offers), edx = a2
   (the other race), pushed at ebp-640h/-644h. Hex-Rays lost both, split the
   11 menu flags and counted the sprintf loops with WORD2 of the result (the
   loops never ended on x64) */
void sub_18B79(int a1, int a2)
{
  uint8_t *base = (uint8_t *)players_197F98;
  a2 = (int16_t)a2;   /* edx spilled to var_644 (word ptr): read as a word */
  int16_t p1 = (int16_t)a1;               /* ebp+82h-640h */
  int16_t p2 = (int16_t)a2;               /* ebp+82h-644h */
  char flags[11];                         /* -60h */
  uint8_t list5[12];                      /* -44h */
  uint8_t list3[12];                      /* -38h */
  uint8_t list2[12];                      /* -50h */
  int16_t cnt5, cnt3, cnt2, techCnt;      /* -2Ch, -10h, -14h, -28h */
  _WORD accepted;                         /* -24h */
  int sel;                                /* -4h */
  char title[40];                         /* -88h */
  char techList[212];                     /* -15Ch */
  char names[400];                        /* -2ECh, 40 bytes per row */
  int techAux[0xD4];                      /* -63Ch */
  uint8_t *list = NULL;
  int16_t cnt = 0, i, r, type, item, ediArg;
  int txt = 0;
  uint8_t *rel;

  memset(flags, 0, sizeof(flags));
  sub_1A44D(p1, p2, 5u, (_WORD *)&cnt5, (int)list5);
  if ( cnt5 > 0 )
    flags[0] = 1;
  if ( !gameMode_199F3A )
  {
    sub_1A44D(p1, p2, 3u, (_WORD *)&cnt3, (int)list3);
    if ( cnt3 > 0 )
      flags[1] = 1;
  }
  sub_1A44D(p1, p2, 2u, (_WORD *)&cnt2, (int)list2);
  if ( cnt2 > 0 )
    flags[2] = 1;
  rel = base + 3753 * p2 + 2 * p1;
  flags[3] = 1;
  flags[4] = 1;
  if ( *(int16_t *)(rel + 1599) > 0 || *(int16_t *)(base + 3753 * p1 + 2 * p2 + 1599) > 0 )
  {
    flags[3] = 0;
    flags[4] = 0;
  }
  else if ( *(int16_t *)(rel + 1599) == 1 )
  {
    flags[3] = 0;
  }
  else if ( *(int16_t *)(rel + 1599) == 2 )
  {
    flags[3] = 0;
    flags[4] = 0;
  }
  flags[5] = 1;
  GetTradeableTechs_27094(p1, p2, 0, 0xC343CB00, techList, (_DWORD *)techAux, &techCnt, 1);
  if ( techCnt > 0 && !(g_orion150 && *Hook150_Eseg(0x23F191) == 1) )   /* 1.50 018CC3 */
    flags[6] = 1;
  if ( g_orion150 && (*(uint8_t *)((uint8_t*)stars_19306C + 14) & 4) )   /* 1.50 018CD8: sub_1692C7 */
    flags[6] = 0;
  if ( (int16_t)sub_1C417(p2, p1) == 1 )   /* 18CD7 */
    flags[7] = 1;
  if ( (char)sub_1009C3(p2, p1) == 1 )     /* 18CF0 */
    flags[8] = 1;
  flags[9] = 1;
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  sub_117174(1);
  for ( i = 0; i < 11; ++i )
    strcpy(&byte_19A744[50 * i], (char *)dword_19A1BC[i]);
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  SetDiplomacyListHelp_1FC13(11, (int)&unk_180E3E);
  sel = 0;
  r = (int16_t)RunListMenu_11C4C1(10, 118, 245, dword_19A228, byte_19A744, 50, (int16_t *)&sel, (int)flags, 17, 0, 0, 0, 0);
  switch ( (uint16_t)r )
  {
    case 0u: list = list5; cnt = cnt5; txt = 71; break;
    case 1u: list = list3; cnt = cnt3; txt = 72; break;
    case 2u: list = list2; cnt = cnt2; txt = 73; break;
    case 3u: case 4u: case 5u: case 6u: case 7u: case 8u: break;
    default: return;
  }
  type = r;
  item = 0;
  ediArg = p2;
  if ( r <= 2 )
  {
    /* 18DD1: list of races, then the pick */
    for ( i = 0; i < cnt; ++i )
      sprintf(&names[40 * i], "  %s", (char *)(base + 3753 * list[i] + 1));
    if ( g_orion150 )   /* 1.50 019030, 01904B: the title in dword 1E2802, 42 bytes */
    {
      LoadLbxMessage_249F9(aJimtextLbx_0, txt, (char *)Hook150_Ecode(0x1E2802), 42);
      i = (int16_t)DiplomacyChoiceList_19DE8(cnt, (int)names, 1, (int)(uintptr_t)Hook150_Ecode(0x1E2802));
    }
    else
    {
    LoadLbxMessage_249F9(aJimtextLbx_0, txt, title, 40);
    i = (int16_t)DiplomacyChoiceList_19DE8(cnt, (int)names, 1, (int)title);
    }
    if ( i == -1 )
      return;
    item = list[i];
    if ( r != 0 )
      ediArg = p1;   /* 18FBB: edi = [ebp-640h] for cases 1 and 2 */
  }
  else if ( r == 6 )
  {
    i = (int16_t)DiplomacyPagedList_19F26(p1, p2, dword_19A228, techList, techCnt, 0);   /* 192C3 */
    if ( i == -1 )
      return;
    item = (uint8_t)techList[i];
  }
  else if ( r == 7 )
  {
    i = (int16_t)ChooseStarSystem_1C479(p2, p1, 1);   /* 1938C */
    if ( i == -1 )
      return;
    item = i;
    ediArg = p1;
  }
  word_19AA36 = -1;
  if ( *(_BYTE *)(base + 3753 * p2 + 40) == 100 )
    sub_1B5B8(p1, p2, item, type, 0, 0, &accepted);
  else
    sub_539D9(p1, p2, type, item, &accepted, (_WORD *)&diplomacyMessageId_19AA40);
  LowerRelations_524C3(p1, p2);
  if ( type != 5 && accepted == 1 )
    sub_1B487(p1, p2, item, type, ediArg);   /* 19195 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A1BC: using guessed type int dword_19A1BC[];
// 19A228: using guessed type int dword_19A228;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (000194C5) --------------------------------------------------------
/* wave 183: rewritten from asm 194C5-19918 - eax = a1, edx = a2 pushed at
   ebp-444h/-448h (Hex-Rays lost both: the menu ran with stack garbage as the
   two races), 7 menu flags in one block, sub_1C417 result, case 2 picks a
   tech through DiplomacyPagedList_19F26 */
void sub_194C5(int a1, int a2)
{
  uint8_t *base = (uint8_t *)players_197F98;
  a2 = (int16_t)a2;   /* edx spilled to var_448 (word ptr): read as a word */
  int16_t p1 = (int16_t)a1;               /* ebp+82h-444h */
  int16_t p2 = (int16_t)a2;               /* ebp+82h-448h */
  char flags[7];                          /* -1Ch */
  char techList[212];                     /* -0F0h */
  int techAux[0xD4];                      /* -440h */
  int16_t techCnt;                        /* -8 */
  int sel;                                /* -0Ch */
  int16_t i, r, lvl, item;
  uint8_t *rel;

  memset(flags, 0, sizeof(flags));
  flags[0] = 1;
  flags[1] = 1;
  rel = base + 3753 * p1 + 2 * p2;
  if ( *(int16_t *)(base + 3753 * p2 + 2 * p1 + 1599) > 0 || *(int16_t *)(rel + 1599) > 0 )
  {
    flags[0] = 0;
    flags[1] = 0;
  }
  else if ( *(int16_t *)(rel + 1599) == 1 )
  {
    flags[0] = 0;
  }
  else if ( *(int16_t *)(rel + 1599) == 2 )
  {
    flags[0] = 0;
    flags[1] = 0;
  }
  techCnt = 0;
  GetTradeableTechs_27094(p2, p1, 0, 0xC343CB00, techList, (_DWORD *)techAux, &techCnt, 1);
  if ( techCnt > 0 && !(g_orion150 && *Hook150_Eseg(0x23F191) == 1) )   /* 1.50 019586 */
    flags[2] = 1;
  if ( (int16_t)sub_1C417(p1, p2) == 1 )   /* 1959E */
    flags[3] = 1;
  if ( *(int *)(base + 3753 * p1 + 50) > 100 )
    flags[4] = 1;
  flags[5] = 1;
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  sub_117174(1);
  for ( i = 0; i < 7; ++i )
    strcpy(&byte_19A744[50 * i], (char *)dword_19A22C[i]);
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  SetDiplomacyListHelp_1FC13(7, (int)&unk_180E54);
  sel = 0;
  r = (int16_t)RunListMenu_11C4C1(10, 118, 245, dword_19A198, byte_19A744, 50, (int16_t *)&sel, (int)flags, 17, 0, 0, 0, 0);
  switch ( (uint16_t)r )
  {
    case 0u:
    case 1u:
      lvl = r + 1;
      word_19AA36 = -1;
      sub_52049(p1, p2, lvl);
      if ( *(_BYTE *)(base + 3753 * p2 + 40) == 100 )
      {
        sub_1B724(p1, p2, lvl, 2, (int16_t *)(intptr_t)p1);
      }
      else
      {
        sub_53723(p1, p2, 2, lvl, (_WORD *)&diplomacyMessageId_19AA40);
        sub_276E6(p2, p1, 1);
      }
      break;
    case 2u:
      i = (int16_t)DiplomacyPagedList_19F26(p1, p2, dword_19A198, techList, techCnt, 0);   /* 197A6 */
      if ( i == -1 )
      {
        diplomacyText_19A64A = byte_178A64;
        break;
      }
      item = (uint8_t)techList[i];
      word_19AA36 = -1;
      GivePlayerTech_E4204(base + 3753 * p2, item, p1);
      if ( *(_BYTE *)(base + 3753 * p2 + 40) == 100 )
      {
        sub_1B724(p1, p2, item, 3, (int16_t *)(intptr_t)p1);
      }
      else
      {
        sub_53723(p1, p2, 3, item, (_WORD *)&diplomacyMessageId_19AA40);
        sub_276E6(p2, p1, 1);
        sub_26D19(p1, p2, &word_19AA4C, (int)&byte_19A2DC, (int)&byte_19A3B0);
      }
      break;
    case 3u:
      i = (int16_t)ChooseStarSystem_1C479(p1, (uint8_t)diplomacyPartner_19AA66, 0);
      if ( i == -1 )
      {
        diplomacyText_19A64A = byte_178A64;
        break;
      }
      word_19AA36 = -1;
      if ( *(_BYTE *)(base + 3753 * p2 + 40) == 100 )
      {
        sub_1B724(p1, p2, i, 4, (int16_t *)(intptr_t)p2);
      }
      else
      {
        sub_53723(p1, p2, 4, i, (_WORD *)&diplomacyMessageId_19AA40);
        sub_276E6(p2, p1, 1);
      }
      if ( CanGiveStarSystem_E4A09(i, p1, p2) == 1 )
        sub_E4AB3(i, p1, p2);
      break;
    case 4u:
      OfferMoneyDialog_1D237(p1, p2, 1);
      break;
    default:
      break;
  }
}
// 178A64: using guessed type char byte_178A64;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A198: using guessed type int dword_19A198;
// 19A22C: using guessed type int dword_19A22C[];
// 19A2DC: using guessed type char byte_19A2DC;
// 19A3B0: using guessed type char byte_19A3B0;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA4C: using guessed type int16_t word_19AA4C;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (00019919) --------------------------------------------------------
void DiplomacyWaitForClick_19919(int16_t *a1)
{
  _BOOL2 v1; // si
  unsigned int v2; // edx
  int v3; // eax
  int v4; // eax

  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  DeactivateHelpList_1196F7();
  v1 = 0;
  while ( !v1 )
  {
    MarkTime_12C2A0();
    ClearFields_11C2F0();
    v2 = AddHiddenField_11438B(0, 0, 639, 479, &byte_178A64, 0);
    v3 = GetInput_1171AB(v2, v2, 639, 479);
    v1 = (_WORD)v3 == (uint16_t)v2;
    if ( (_WORD)v3 != (_WORD)v2 )
    {
      v4 = DrawDiplomacyScreen_16F00(v3, v2, 639, 479);
      TogglePagesWithAudio_1077D(v4, v2, 639, a1);
      ReleaseTime_12C2C6(2);
    }
  }
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
}
// 178A64: using guessed type char byte_178A64;


//----- (00019997) --------------------------------------------------------
int sub_19997(int a1, int a2, unsigned int a3)
{
  int v3; // eax
  int v4; // eax
  int16_t v5; // cx
  int16_t v7; // [esp+0h] [ebp-20h]
  int v8; // [esp+4h] [ebp-1Ch]
  int16_t v9; // [esp+8h] [ebp-18h] BYREF
  int16_t v10; // [esp+Ch] [ebp-14h] BYREF
  int16_t v11; // [esp+10h] [ebp-10h] BYREF
  uint16_t v12; // [esp+14h] [ebp-Ch] BYREF
  int16_t v13; // [esp+18h] [ebp-8h] BYREF
  int v14; // [esp+1Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_20 (word ptr): read as a word */
  v7 = a1;   /* wave 181: v7 saved by the prologue (push eax) */
  LOWORD(a1) = diplomacyMessageId_19AA40;
  v14 = a1;
  if ( players_197F98[(int16_t)a2].objective == 100 )
    v3 = sub_1B06B(v7, a2, a3, (int16_t *)a2);
  else
    v3 = sub_5272D((int16_t)a2, v7, a3, &diplomacyMessageId_19AA40, &v9, &v12, &v11, &v10, &v13);
  if ( !(_WORD)v3 || (_WORD)v3 == 3 )
  {
    if ( (_WORD)v3 )
      v8 = 1;
    else
      v8 = v3;
  }
  else
  {
    if ( players_197F98[(int16_t)a2].objective == 100 )
      v4 = NegotiateOffer_1BD5B(v7, a2);   /* wave 184: 19A5C mov edx, eax */
    else
      v4 = sub_19B78(v9, v12, v11, v10, v13);
    if ( (_WORD)v4 == 1 )
    {
      v8 = v4;
      if ( a3 < 3u )
      {
        if ( a3 )
        {
          if ( a3 <= (uint16_t)v4 )
            diplomacyMessageId_19AA40 = 131;
          else
            diplomacyMessageId_19AA40 = 132;
        }
      }
      else if ( a3 <= 3u )
      {
        diplomacyMessageId_19AA40 = 135;
      }
      else if ( a3 >= 7u )
      {
        if ( a3 <= 7u )
        {
          diplomacyMessageId_19AA40 = 133;
        }
        else if ( a3 == 8 )
        {
          diplomacyMessageId_19AA40 = 134;
        }
      }
    }
    else
    {
      v8 = 0;
      diplomacyMessageId_19AA40 = 138;
    }
  }
  if ( players_197F98[(int16_t)a2].objective == 100 )
  {
    if ( (_WORD)v8 == 1 )
    {
      v5 = 3;
      a2 = (int16_t)a2;
    }
    else
    {
      a2 = (int16_t)a2;
      v5 = 0;
    }
    sub_188E0(v7, a2, a3, v5);
  }
  else
  {
    sub_2755F(a2, v7, &diplomacyMessageId_19AA40);
  }
  if ( diplomacyMessageId_19AA40 == (_WORD)v14 )
    diplomacyMessageId_19AA40 = 138;
  return v8;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (00019B78) --------------------------------------------------------
int sub_19B78( int a1, unsigned int a2, int a3, int a4, int a5)
{
  int v5; // eax
  int v6; // ecx
  int v7; // edx
  int16_t v8; // cx
  char *v9; // esi
  char *v10; // edi
  int v11; // edi
  int16_t v12; // ax
  type_player *v14; // ebx
  char *v15; // [esp-4h] [ebp-50h]
  char v20[40]; // [esp+10h] [ebp-3Ch] BYREF
  _BYTE v21[16]; // [esp+38h] [ebp-14h] BYREF
  int v22; // [esp+48h] [ebp-4h] BYREF

  a2 = (int16_t)a2;   /* edx spilled to var_44 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_48 (word ptr): read as a word */
  a4 = (int16_t)a4;   /* ecx spilled to var_4C (word ptr): read as a word */
  v5 = 0;
  do
  {
    v6 = (int16_t)v5++;
    v21[v6] = 1;
  }
  while ( (int16_t)v5 < 3 );
  if ( Random_1247A0(2u) == 1 )
    v7 = 74;
  else
    v7 = 75;
  LoadLbxMessage_249F9(aJimtextLbx_0, v7, v20, 40);
  ClearFields_11C2F0();
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  DeactivateHelpList_1196F7();
  v8 = 0;
  sub_117174(1);
  do
  {
    v9 = (char *)dword_19A21C[v8];
    v10 = &byte_19A744[50 * v8++];
    v15 = v10;
    strcpy(v10, v9);
    v11 = (int)v15;
  }
  while ( v8 < 3 );
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  v22 = 0;
  v12 = RunListMenu_11C4C1(10, 118, 245, (int)v20, byte_19A744, 50, (int16_t *)&v22, (int)v21, 17, 0, 0, 0, 0);
  if ( v12 == -1 || v12 == 1 )
    return 0;
  switch ( a1 )
  {
    case 1:
      v14 = players_197F98;
      players_197F98[currentPlayer_19999C].bc -= a3;
      *(_DWORD *)(((int)(intptr_t)v14) + 3753 * (uint8_t)diplomacyPartner_19AA66 + 50) += a3;
      break;
    case 2:
      if ( CanGiveStarSystem_E4A09(a4, currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66) == 1 )
        sub_E4AB3(a4, currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
      break;
    case 3:
      *(_WORD *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 2 * (uint8_t)diplomacyPartner_19AA66 + 1599) = a5;
      break;
    case 4:
      GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * (uint8_t)diplomacyPartner_19AA66, a2, v11);
      break;
    default:
      return 1;
  }
  return 1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A21C: using guessed type int dword_19A21C[];
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (00019D5F) --------------------------------------------------------
int sub_19D5F(int a1, int a2, _WORD *a3, int a4)
{
  int v4; // eax
  int v5; // edx
  int64_t v6; // rax
  _BYTE *v7; // esi
  int16_t v9; // [esp+0h] [ebp-3AEh]
  int16_t v10; // [esp+4h] [ebp-3AAh]
  _DWORD v11[212]; // [esp+8h] [ebp-3A6h] BYREF
  char v12[212]; // [esp+358h] [ebp-56h] BYREF
  int v13; // [esp+42Ch] [ebp+7Eh] BYREF

  a2 = (int16_t)a2;   /* edx spilled to var_430 (word ptr): read as a word */
  v9 = a2;   /* wave 181: v9 saved by the prologue (push edx) */
  v10 = a1;   /* wave 181: v10 saved by the prologue (push eax) */
  v4 = 0;
  do
  {
    v5 = (int16_t)v4++;
    *(_BYTE *)(v5 + a4) = 0;
  }
  while ( (int16_t)v4 < 10 );
  sub_DCAEE(v10);
  GetTradeableTechs_27094(v9, v10, 0, 0xC343CB00, v12, v11, (int16_t *)&v13, 1);
  if ( (int16_t)v13 > 10 )
    v13 = 10;
  v6 = (unsigned int)v13;
  *a3 = v13;
  while ( SWORD2(v6) < (int16_t)v13 )
  {
    LODWORD(v6) = SWORD2(v6);
    v7 = (_BYTE *)(a4 + SWORD2(v6));
    LOBYTE(v6) = v12[SWORD2(v6)];
    ++WORD2(v6);
    *v7 = v6;
  }
  return v6;
}


//----- (00019DE8) --------------------------------------------------------
int DiplomacyChoiceList_19DE8( int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int v5; // edx
  int16_t v6; // dx
  char *v7; // esi
  char *v8; // edi
  int v9; // eax
  char v10; // dl
  int result; // eax
  int16_t v13; // [esp+8h] [ebp-18h]
  _BYTE v14[16]; // [esp+Ch] [ebp-14h] BYREF
  int v15; // [esp+1Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v13 = a1;
  if ( a1 > 8 )
    v13 = 8;
  v4 = 0;
  do
  {
    v5 = (int16_t)v4++;
    v14[v5] = 1;
  }
  while ( (int16_t)v4 < 10 );
  ClearFields_11C2F0();
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  SetDiplomacyScreenHelp_1FD06(694);
  v6 = 0;
  sub_117174(1);
  while ( v6 < v13 )
  {
    v7 = (char *)(a2 + 40 * v6);
    v8 = &byte_19A744[50 * v6++];
    strcpy(v8, v7);
  }
  if ( a3 == 1 )
  {
    LoadLbxMessage_249F9(aJimtextLbx_0, 46, &byte_19A744[50 * v13], 50);
    v9 = 50 * (v13 + 1);
    v10 = byte_178A64;
  }
  else
  {
    v9 = 50 * v13;
    v10 = byte_178A64;
    --v13;
  }
  byte_19A744[v9] = v10;
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  v15 = 0;
  result = RunListMenu_11C4C1(10, 118, 245, a4, byte_19A744, 50, (int16_t *)&v15, (int)v14, 17, 0, 0, 0, 0);
  if ( (int16_t)result == -1 || (_WORD)result == v13 )
    return -1;
  return result;
}
// 178A64: using guessed type char byte_178A64;


//----- (00019F26) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
/* wave 183: rewritten from asm 19F26-1A1F7 (sub ebp frame, Hex-Rays made 25
   fake args) - eax = player, ebx = menu title, ecx = tech list, stack: count
   and the short page flag (retn 8); edx is not used. Paged pick of a tech,
   returns the list index or -1 */
int DiplomacyPagedList_19F26(int a1, int a2, int a3, char *a4, int a5, int a6)
{
  char cancelText[40];                    /* ebp-80h (var_6) */
  char moreText[40];                      /* ebp-0D0h (var_56) */
  char upText[40];                        /* ebp-0A8h (var_2E) */
  int16_t ids[16];                        /* ebp-58h (arg_12) */
  char flags[16];                         /* ebp-38h (arg_32) */
  int16_t page, count, off, n, next, prev, done, row, si, e, r;
  int result = -1;
  int sel;                                /* ebp-30h (arg_4A) */
  uint8_t item;

  (void)a2;
  page = ((char)a6 == 1) ? 8 : 11;
  count = (int16_t)a5;
  ClearFields_11C2F0();
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  sub_117174(1);
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  LoadLbxMessage_249F9(aJimtextLbx_0, 76, upText, 40);
  off = 0;
  LoadLbxMessage_249F9(aJimtextLbx_0, 77, moreText, 40);
  LoadLbxMessage_249F9(aJimtextLbx_0, ((char)a6 == 1) ? 70 : 46, cancelText, 40);
  done = 0;
  while ( !done )
  {
    memset(flags, 1, 15);
    prev = -1;
    strcpy(byte_19A744, upText);
    next = -1;
    ids[0] = -1;
    e = 0;
    if ( off )
    {
      e = 1;
      prev = 0;
    }
    if ( off + page >= count )
    {
      n = count - off;
    }
    else
    {
      n = page + e;
      next = n;
    }
    for ( si = 0; si < n; ++si )
    {
      item = (uint8_t)a4[off + si];
      row = si + e;
      sprintf(&byte_19A744[50 * row], "  %s", GetTechNameWithLevel_10F7A1(item, (int16_t)a1));
      ids[row] = item;
    }
    if ( next != -1 )
    {
      strcpy(&byte_19A744[50 * n], moreText);
      ids[n] = -1;
      ++n;
    }
    if ( prev == 0 && next == -1 )
      ++n;
    strcpy(&byte_19A744[50 * n], cancelText);
    byte_19A744[50 * (n + 1)] = byte_178A64;
    ids[n] = 0x265;
    SetFontLineSpacing_120E24(4);
    SetDiplomacyListHelp_1FC13((int16_t)(n + 2), (int)ids);
    sel = 0;
    r = (int16_t)RunListMenu_11C4C1(10, 118, 245, a3, byte_19A744, 50, (int16_t *)&sel, (int)flags, 17, 0, 0, 0, 0);
    if ( r == -1 || r == n )
    {
      result = -1;
      done = -1;
    }
    else if ( r == prev )
    {
      off -= page;
    }
    else if ( r == next )
    {
      off += page;
    }
    else
    {
      done = -1;
      result = r + off;
      if ( prev != -1 )
        --result;
    }
  }
  return (int16_t)result;
}
// 178A64: using guessed type char byte_178A64;


//----- (0001A1FD) --------------------------------------------------------
int ChooseSystemOffer_1A1FD( int a1, int a2, int a3, int a4)
{
  int16_t v4; // ax
  int v5; // edi
  int v6; // eax
  int result; // eax
  char v8[40]; // [esp+0h] [ebp-4Ch] BYREF
  _BYTE v9[16]; // [esp+28h] [ebp-24h] BYREF
  int v10; // [esp+38h] [ebp-14h]
  int v11; // [esp+3Ch] [ebp-10h] BYREF
  int16_t v12; // [esp+40h] [ebp-Ch]
  int v13; // [esp+44h] [ebp-8h]
  int16_t v14; // [esp+48h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v14 = a2;
  v12 = a3;
  v13 = a4;
  currentScreen_199A08 = 6;
  byte_182ACE = 1;
  byte_199F0A = 0;
  v10 = dword_192ED0;
  selectedStar_199960 = a1;
  dword_192ED0 = dword_19A2B4;
  byte_19AA63 = a2;
  byte_19AA64 = a3;
  word_19AA34 = a1;
  sub_1CA7C(a1, a2, &word_19AA3E, &word_19AA3A, (int)byte_19AA5E);
  v4 = GetPopulationAtStar_E5B69(a2, selectedStar_199960);   /* 1A291 mov word_192A42, ax */
  word_19AA42 = v4;
  LoadLbxMessage_249F9(aJimtext2Lbx, 56, (char *)dword_19A2AC, 30);
  DecodeMsgNum_24E08((char *)dword_19A2AC, word_19AA42, 30);
  LoadLbxMessage_249F9(aJimtext2Lbx, 58, (char *)dword_19A2C8, 35);
  v5 = 0;
  DecodeMsgStar_24E27((char *)(intptr_t)dword_19A2C8, selectedStar_199960, 35);
  do
  {
    v6 = (int16_t)v5++;
    v9[v6] = 1;
  }
  while ( (int16_t)v5 < 10 );
  LoadLbxMessage_249F9(aJimtextLbx_0, 75, v8, 40);
  if ( (_WORD)v13 == 1 )
    FormatDemandMessage_186D3(v12, v14, 7, (int16_t)a1);
  else
    LoadLbxMessage_249F9(aJimtextLbx_0, 78, &diplomacyText_19A64A, 250);
  LoadLbxMessage_249F9(aJimtextLbx_0, 79, byte_19A744, 50);
  LoadLbxMessage_249F9(aJimtextLbx_0, 80, byte_19A776, 50);
  byte_19A7A8 = byte_178A64;
  ClearFields_11C2F0();
  AssignAutoFunction_1191CA((int)DrawChooseSystemOffer_1A42D, 2);
  sub_117174(1);
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  v11 = 0;
  result = RunListMenu_11C4C1(10, 102, 245, (int)v8, byte_19A744, 50, (int16_t *)&v11, (int)v9, 17, 0, 0, 0, 0);
  dword_192ED0 = v10;
  byte_182ACE = 0;
  if ( (int16_t)result == -1 || (_WORD)result == 1 )
    return -1;
  return result;
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 178A64: using guessed type char byte_178A64;
// 182ACE: using guessed type char byte_182ACE;
// 192ED0: using guessed type int dword_192ED0;
// 199960: using guessed type int16_t selectedStar_199960;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F0A: using guessed type char byte_199F0A;
// 19A2AC: using guessed type int dword_19A2AC;
// 19A2B4: using guessed type int dword_19A2B4;
// 19A2C8: using guessed type int dword_19A2C8;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19A7A8: using guessed type char byte_19A7A8;
// 19AA34: using guessed type int16_t word_19AA34;
// 19AA3A: using guessed type int16_t word_19AA3A;
// 19AA3E: using guessed type int16_t word_19AA3E;
// 19AA42: using guessed type int16_t word_19AA42;
// 19AA63: using guessed type char byte_19AA63;
// 19AA64: using guessed type char byte_19AA64;


//----- (0001A42D) --------------------------------------------------------
void DrawChooseSystemOffer_1A42D(int a1, int a2, int a3, int a4, int a5)
{
  DrawDiplomacyScreen_16F00(a1, a2, a4, a3);
  sub_1C873(a5);
  sub_1C8D9(word_19AA34, word_19AA3E);
}
// 19AA34: using guessed type int16_t word_19AA34;
// 19AA3E: using guessed type int16_t word_19AA3E;


//----- (0001A44D) --------------------------------------------------------
void sub_1A44D( int a1, int a2, unsigned int a3, _WORD *a4, int a5)
{
  int v6; // ebx
  int16_t i; // dx
  int v8; // edi
  int v9; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  v6 = a1;
  *a4 = 0;
  for ( i = 0; ; ++i )
  {
    if ( i >= numPlayers_199998 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x19D59 je epilog funkce */
    if ( i != a2 && i != a1 )
    {
      v8 = 3753 * i + (uint8_t*)players_197F98;
      v9 = v8 + a2;
      if ( *(_BYTE *)(v9 + 1412) == 1 && *(_BYTE *)(v6 + v8 + 1412) == 1 )
      {
        if ( a3 < 3u )
        {
          if ( a3 == 2 && *(_BYTE *)(v9 + 1575) == 2 )
          {
LABEL_18:
            *(_BYTE *)(a5 + (int16_t)(*a4)++) = i;
            continue;
          }
        }
        else if ( a3 <= 3u )
        {
          if ( *(_BYTE *)(v9 + 1575) == 4 || *(_BYTE *)(v9 + 1575) == 5 )
            goto LABEL_18;
        }
        else if ( a3 == 5 && *(char *)(v9 + 1575) < 4 )
        {
          goto LABEL_18;
        }
      }
    }
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0001A507) --------------------------------------------------------
int sub_1A507(int16_t *a1, int a2)
{
  int16_t i; // bx
  int result; // eax

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != currentPlayer_19999C )
    {
      if ( *(_BYTE *)(currentPlayer_19999C + (uint8_t*)players_197F98 + 3753 * i + 1623) )
        sub_1AFA6(i, 0, a1, a2);
      result = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
      *(_BYTE *)(i + result + 1623) = 0;
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0001ABBE) --------------------------------------------------------
int sub_1ABBE( int a1, int a2)
{
  int v2; // edi
  int v3; // esi
  int16_t v4; // ax
  type_player *v5; // edx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a2;
  v3 = a1;
  v4 = Random_1247A0(0xDu);
  AddRelationEvent_4E3B5((int16_t)(v4 + 11), v3, a2, 0, 0, 0);
  v5 = players_197F98;
  result = (uint8_t*)players_197F98 + 3753 * v3;
  *(_BYTE *)(v2 + result + 1823) = 0;
  *(_BYTE *)(3753 * v2 + ((int)(intptr_t)v5) + v3 + 1823) = 0;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0001AC12) --------------------------------------------------------
int AskAcceptExchange_1AC12(int16_t *a1)
{
  int v1; // eax
  int v2; // edx
  int v3; // esi
  int v4; // eax
  int v5; // ecx
  int i; // eax
  int v7; // eax
  int v8; // eax
  int v10[15]; // [esp+0h] [ebp-490h] BYREF
  hr_int128_t v11; // [esp+3Ch] [ebp-454h]
  int64_t v12; // [esp+4Ch] [ebp-444h]
  int64_t v13; // [esp+54h] [ebp-43Ch]
  int64_t v14; // [esp+5Ch] [ebp-434h]
  int v15; // [esp+64h] [ebp-42Ch]
  int v16; // [esp+68h] [ebp-428h]
  int v17; // [esp+6Ch] [ebp-424h]
  int64_t v18; // [esp+70h] [ebp-420h]
  char v19[212]; // [esp+350h] [ebp-140h] BYREF
  char v20[80]; // [esp+424h] [ebp-6Ch] BYREF
  _BYTE v21[16]; // [esp+474h] [ebp-1Ch] BYREF
  int16_t v22; // [esp+484h] [ebp-Ch] BYREF
  int v23; // [esp+488h] [ebp-8h] BYREF
  int v24; // [esp+48Ch] [ebp-4h]

  v1 = 0;
  do
  {
    v2 = (int16_t)v1++;
    v21[v2] = 1;
  }
  while ( (int16_t)v1 < 10 );
  DeactivateHelpList_1196F7();
  v24 = -1000;
  LoadLbxMessage_249F9(aJimtextLbx_0, 74, v20, 80);
  v3 = 1;
  if ( (uint16_t)diplomacyMessageId_19AA40 >= 0x61u )
  {
    if ( (uint16_t)diplomacyMessageId_19AA40 > 0x64u
      && ((uint16_t)diplomacyMessageId_19AA40 < 0x66u || (uint16_t)diplomacyMessageId_19AA40 > 0x6Au && diplomacyMessageId_19AA40 != 125) )
    {
      goto LABEL_14;
    }
LABEL_13:
    LoadLbxMessage_249F9(aJimtextLbx_0, 79, byte_19A744, 50);
    v3 = 1;
    LoadLbxMessage_249F9(aJimtextLbx_0, 80, byte_19A776, 50);
    byte_19A7A8 = 0;
    goto LABEL_14;
  }
  if ( (uint16_t)diplomacyMessageId_19AA40 >= 0x1Cu
    && ((uint16_t)diplomacyMessageId_19AA40 <= 0x24u
     || (uint16_t)diplomacyMessageId_19AA40 >= 0x53u && (uint16_t)diplomacyMessageId_19AA40 <= 0x56u) )
  {
    goto LABEL_13;
  }
LABEL_14:
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  sub_117174(1);
  v23 = 1;
  SetFontStyle_120BB5(4, (int)&unk_180DCC);
  SetFontColors2_120EB9((int)&unk_180DD4);
  SetFontColors3_120F07((int)&unk_180DDC);
  SetFontLineSpacing_120E24(4);
  SetDiplomacyScreenHelp_1FD06(694);
  if ( diplomacyMessageId_19AA40 == 101 )
  {
    GetTradeableTechs_27094(
      currentPlayer_19999C,
      (uint8_t)diplomacyPartner_19AA66,
      0,
      *(_DWORD *)((uint8_t*)players_197F98 + 3753 * (uint8_t)diplomacyPartner_19AA66 + 4 * currentPlayer_19999C + 1935),
      v19,
      v10,
      &v22,
      1);
    LoadLbxMessage_249F9(aJimtextLbx_0, 81, v20, 80);
    v3 = -1;
    v4 = DiplomacyPagedList_19F26((uint8_t)diplomacyPartner_19AA66, currentPlayer_19999C, (int)v20, v19, v22, 1);   /* wave 183: 1AD6A */
    v5 = v4;
    v24 = -1;
    if ( (int16_t)v4 != -1 )
    {
      GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C, (uint8_t)v19[(int16_t)v4], (int)a1);
      GivePlayerTech_E4204(
        (uint8_t*)players_197F98 + 3753 * (uint8_t)diplomacyPartner_19AA66,
        *(uint8_t *)(currentPlayer_19999C + (uint8_t*)players_197F98 + 3753 * (uint8_t)diplomacyPartner_19AA66 + 1967),
        (int)a1);
    }
  }
  else if ( diplomacyMessageId_19AA40 == 125 )
  {
    ClearFields_11C2F0();
    for ( i = AddHiddenField_11438B(0, 0, 639, 479, &byte_178A64, 0); !(uint16_t)GetInput_1171AB(i, 0, 639, 479); i = ReleaseTime_12C2C6(2) )
    {
      MarkTime_12C2A0();
      v8 = DrawDiplomacyScreen_16F00(0, 0, 639, 479);
      TogglePagesWithAudio_1077D(v8, 0, 639, a1);
    }
    v5 = 1;
  }
  else
  {
    v5 = RunListMenu_11C4C1(10, 118, 245, (int)v20, byte_19A744, 50, (int16_t *)&v23, (int)v21, 17, 0, 0, 0, 0);
  }
  if ( (int16_t)v5 == -1 )
    v5 = v3;
  if ( (_WORD)v5 == (_WORD)v24 )
    return -1;
  return v5;
}
// 178A64: using guessed type char byte_178A64;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A7A8: using guessed type char byte_19A7A8;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (0001AEB5) --------------------------------------------------------
void sub_1AEB5( int a1, int a2)
{
  int v2; // esi
  int v3; // ecx
  int v4; // eax
  int v5; // edx
  int16_t v6; // bx
  type_player *v7; // ebx
  int v8; // edx
  int v9; // eax
  int v10; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = a2;
  v10 = 3753 * a1;
  v4 = (uint8_t*)players_197F98 + v10;
  v5 = (uint8_t*)players_197F98 + v10 + a2;
  if ( *(_BYTE *)(v5 + 1887) )
  {
    if ( *(_BYTE *)(v5 + 1887) == 1 )
      v6 = 1;
    else
      v6 = 2;
    sub_52049(v2, v3, v6);
  }
  else
  {
    v7 = &players_197F98[v3];
    if ( *(_BYTE *)(v5 + 1895) )
    {
      GivePlayerTech_E4204(((int)(intptr_t)v7), *(uint8_t *)(v5 + 1895), 3753 * v3);
    }
    else
    {
      v8 = v4 + 2 * v3;
      if ( *(_WORD *)(v8 + 1911) )
      {
        v7->bc += *(int16_t *)(v8 + 1911);
        *(_DWORD *)(v4 + 50) -= *(int16_t *)(v8 + 1911);
        if ( *(int *)(v4 + 50) < 1 )
          *(_DWORD *)(v4 + 50) = 0;
      }
      else
      {
        v9 = *(int16_t *)(v8 + 1975);
        if ( v9 != -1 && CanGiveStarSystem_E4A09(v9, v2, v3) == 1 )
          sub_E4AB3(*(_WORD *)(2 * v3 + v10 + (uint8_t*)players_197F98 + 1975), v2, v3);
      }
    }
  }
  return;   /* wave 184: 17F39 is the epilogue */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0001AFA0) --------------------------------------------------------
int sub_1AFA0(__int16 a1, __int16 a2)
{
  return sub_1AFA6(a1, 1, a2, 0);
}
// 1AFA6: using guessed type int sub_1AFA6(_DWORD, _DWORD);


//----- (0001AFA6) --------------------------------------------------------
int sub_1AFA6( int a1, int a2, /*int16_t *a3,*/ int a4)
{
  _BOOL2 v4; // ax
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // ax
  int16_t v8; // bx
  int v9; // edx
  int v10; // eax
  int v11; // ebx
  int v12; // eax
  char v13; // bl
  int result; // eax
  int v15; // edx
  int16_t v16; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v13 = a1;
  result = 3753 * a1;
  if ( *(_BYTE *)((uint8_t*)players_197F98 + result + 36) != 1 )
  {
    DeactivateHelpList_1196F7();
    sub_1172FC();
    ResetWindow_128BE7();
    DisableClipping_12B65C();
    SetMouseList_123E6C((int)unk_180E62, 1);
    GetAutoFunction_107AF(&dword_19ABA0);
    DeactivateAutoFunction_119281();
    ClearFields_11C2F0();
    word_19AA36 = -1;
    diplomacyPartner_19AA66 = v13;
    SetFadeStart_C5B94(0);
    SetFadeStep_C5B85(10);
    FadeOut_C5BB9();
    sub_117174(1);
    ClearFields_11C2F0();
    sub_124C08();
    DeactivateAutoFunction_119281();
    byte_19AA65 = 1;
    if ( a2 == 1 )
    {
      v15 = (uint8_t*)players_197F98;
      v16 = players_197F98[(uint8_t)diplomacyPartner_19AA66].unknown1599[394];
    }
    else
    {
      v15 = 3753 * (uint8_t)diplomacyPartner_19AA66 + (uint8_t*)players_197F98;
      v16 = *(uint8_t *)(v15 + currentPlayer_19999C + 1623);
    }
    diplomacyMessageId_19AA40 = v16;
    ShowDiplomatGreeting_17C07();
    if ( diplomacyMessageId_19AA40 >= 83 && diplomacyMessageId_19AA40 <= 85
      || diplomacyMessageId_19AA40 >= 97 && diplomacyMessageId_19AA40 <= 104
      || diplomacyMessageId_19AA40 == 125
      || diplomacyMessageId_19AA40 == 86
      || diplomacyMessageId_19AA40 == 105
      || diplomacyMessageId_19AA40 == 106
      || diplomacyMessageId_19AA40 >= 28 && diplomacyMessageId_19AA40 <= 36 )
    {
      v15 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
      a4 = diplomacyMessageId_19AA40;
      v4 = *(char *)(v15 + (uint8_t)diplomacyPartner_19AA66 + 1559) < -12;
      byte_19AA65 = 2;
      diplomacyMessageId_19AA40 = v4 + 128;
    }
    if ( byte_19AA65 == 1 )
    {
      DiplomacyWaitForClick_19919(a3);
      if ( (uint16_t)diplomacyMessageId_19AA40 >= 0x39u )
      {
        if ( (uint16_t)diplomacyMessageId_19AA40 > 0x3Au )
        {
          if ( (uint16_t)diplomacyMessageId_19AA40 < 0x60u || (uint16_t)diplomacyMessageId_19AA40 > 0x60u && diplomacyMessageId_19AA40 != 107 )
            goto LABEL_85;
          v15 = currentPlayer_19999C;
          v7 = (uint8_t)diplomacyPartner_19AA66;
          goto LABEL_68;
        }
        v15 = (uint8_t)diplomacyPartner_19AA66;
        v6 = currentPlayer_19999C;
        goto LABEL_64;
      }
      if ( (uint16_t)diplomacyMessageId_19AA40 < 0x30u || (uint16_t)diplomacyMessageId_19AA40 > 0x33u )
        goto LABEL_85;
      CancelTradeTreaty_519AC(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
      CancelResearchTreaty_5175B(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
      CancelTribute_51C02(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
      goto LABEL_26;
    }
    if ( players_197F98[(uint8_t)diplomacyPartner_19AA66].objective != 100 )
      DiplomacyWaitForClick_19919(a3);
    diplomacyMessageId_19AA40 = a4;
    if ( !(uint16_t)AskAcceptExchange_1AC12(a3) )
    {
      v15 = currentPlayer_19999C;
      sub_276E6((uint8_t)diplomacyPartner_19AA66, currentPlayer_19999C, 1);
      if ( (uint16_t)diplomacyMessageId_19AA40 >= 0x63u )
      {
        if ( (uint16_t)diplomacyMessageId_19AA40 <= 0x63u )
        {
          v15 = (uint8_t)diplomacyPartner_19AA66;
          SignTradeTreaty_5223F(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          goto LABEL_85;
        }
        if ( (uint16_t)diplomacyMessageId_19AA40 >= 0x67u )
        {
          if ( (uint16_t)diplomacyMessageId_19AA40 > 0x67u )
          {
            if ( (uint16_t)diplomacyMessageId_19AA40 < 0x69u )
            {
              v15 = *(char *)(currentPlayer_19999C + (uint8_t*)players_197F98 + 3753 * (uint8_t)diplomacyPartner_19AA66 + 1927);
              v5 = currentPlayer_19999C;
              goto LABEL_27;
            }
            if ( (uint16_t)diplomacyMessageId_19AA40 > 0x6Au )
              goto LABEL_85;
LABEL_67:
            diplomacyMessageId_19AA40 = 38;
            DiplomacyWaitForClick_19919(a3);
            sub_1ABBE(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
            v15 = (uint8_t)diplomacyPartner_19AA66;
            v7 = currentPlayer_19999C;
LABEL_68:
            sub_1AEB5(v7, v15);
            goto LABEL_85;
          }
          sub_1AEB5((uint8_t)diplomacyPartner_19AA66, currentPlayer_19999C);
          v10 = 3753 * (uint8_t)diplomacyPartner_19AA66;
          v9 = (uint8_t*)players_197F98;
LABEL_63:
          v15 = *(char *)(currentPlayer_19999C + v9 + v10 + 1927);
          v6 = currentPlayer_19999C;
LABEL_64:
          DeclareWar_51078(v6, v15);
          goto LABEL_85;
        }
        if ( (uint16_t)diplomacyMessageId_19AA40 < 0x65u )
        {
          v15 = (uint8_t)diplomacyPartner_19AA66;
          SignResearchTreaty_52150(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          goto LABEL_85;
        }
        if ( (uint16_t)diplomacyMessageId_19AA40 > 0x65u )
        {
          v9 = 3753 * (uint8_t)diplomacyPartner_19AA66;
          v10 = (uint8_t*)players_197F98;
          goto LABEL_63;
        }
LABEL_85:
        FadeOutStreamMusic_113C28(10);
        DeactivateAutoFunction_119281();
        SetAutoFunction_107BA(&dword_19ABA0);
        ClearFields_11C2F0();
        SetAnimBufferToBackPage_12D78E();
        sub_FE8C8(mainPool_192ED4, v15);
        SetFadeStart_C5B94(0);
        SetFadeStep_C5B85(10);
        FadeOut_C5BB9();
        word_180EB4 = -1;
        return PlayRandomMapMusic_2484F();
      }
      if ( (uint16_t)diplomacyMessageId_19AA40 < 0x55u )
      {
        if ( (uint16_t)diplomacyMessageId_19AA40 < 0x53u )
        {
          if ( (uint16_t)diplomacyMessageId_19AA40 < 0x1Cu || (uint16_t)diplomacyMessageId_19AA40 > 0x24u )
            goto LABEL_85;
          goto LABEL_67;
        }
        if ( (uint16_t)diplomacyMessageId_19AA40 > 0x53u )
        {
          sub_1AEB5(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          MakePeace_524FB(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          v15 = (uint8_t)diplomacyPartner_19AA66;
          sub_1ABBE(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
          goto LABEL_85;
        }
      }
      else
      {
        if ( (uint16_t)diplomacyMessageId_19AA40 > 0x55u )
        {
          if ( (uint16_t)diplomacyMessageId_19AA40 >= 0x61u )
          {
            if ( (uint16_t)diplomacyMessageId_19AA40 <= 0x61u )
              v8 = 1;
            else
              v8 = 2;
            v15 = (uint8_t)diplomacyPartner_19AA66;
            sub_5232E(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66, v8);
            goto LABEL_85;
          }
          if ( diplomacyMessageId_19AA40 != 86 )
            goto LABEL_85;
          v15 = *(char *)(3753 * (uint8_t)diplomacyPartner_19AA66 + (uint8_t*)players_197F98 + currentPlayer_19999C + 1927);
          DeclareWar_51078(currentPlayer_19999C, v15);
          diplomacyMessageId_19AA40 = 88;
LABEL_84:
          DiplomacyWaitForClick_19919(a3);
          goto LABEL_85;
        }
        sub_1AEB5((uint8_t)diplomacyPartner_19AA66, currentPlayer_19999C);
      }
      v15 = (uint8_t)diplomacyPartner_19AA66;
      MakePeace_524FB(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
      goto LABEL_85;
    }
    v15 = currentPlayer_19999C;
    sub_276E6((uint8_t)diplomacyPartner_19AA66, currentPlayer_19999C, 0);
    if ( (uint16_t)diplomacyMessageId_19AA40 < 0x68u )
    {
      if ( (uint16_t)diplomacyMessageId_19AA40 < 0x1Cu )
        goto LABEL_85;
      if ( (uint16_t)diplomacyMessageId_19AA40 <= 0x24u )
      {
        CancelTradeTreaty_519AC(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
        CancelResearchTreaty_5175B(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
        CancelTribute_51C02(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
        v15 = (uint8_t)diplomacyPartner_19AA66;
        BreakTreaty_5138E(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
        diplomacyMessageId_19AA40 = 37;
      }
      else
      {
        if ( diplomacyMessageId_19AA40 != 86 )
          goto LABEL_85;
        v15 = (uint8_t)diplomacyPartner_19AA66;
        BreakTreaty_5138E(currentPlayer_19999C, (uint8_t)diplomacyPartner_19AA66);
        diplomacyMessageId_19AA40 = 87;
      }
    }
    else
    {
      if ( (uint16_t)diplomacyMessageId_19AA40 <= 0x68u )
      {
LABEL_26:
        v15 = (uint8_t)diplomacyPartner_19AA66;
        v5 = currentPlayer_19999C;
LABEL_27:
        BreakTreaty_5138E(v5, v15);
        goto LABEL_85;
      }
      if ( (uint16_t)diplomacyMessageId_19AA40 <= 0x69u )
      {
        v15 = (uint8_t)diplomacyPartner_19AA66;
        AddRelationEvent_4E3B5(-50, (uint8_t)diplomacyPartner_19AA66, currentPlayer_19999C, 0, 0, 0);
        diplomacyMessageId_19AA40 = 37;
      }
      else
      {
        if ( diplomacyMessageId_19AA40 != 106 )
          goto LABEL_85;
        v11 = currentPlayer_19999C;
        v12 = (uint8_t*)players_197F98 + 3753 * (uint8_t)diplomacyPartner_19AA66;
        v15 = v12 + 2 * currentPlayer_19999C;
        if ( *(int16_t *)(v15 + 2103) != -1 )
        {
          LOWORD(v15) = *(_WORD *)(v15 + 2103);
          *(_WORD *)(v12 + 1991) = v15;
          LOBYTE(v15) = *(_BYTE *)(v11 + v12 + 2183);
          *(_BYTE *)(v12 + 1993) = v15;
          goto LABEL_85;
        }
        v15 = currentPlayer_19999C;
        DeclareWar_51078((uint8_t)diplomacyPartner_19AA66, currentPlayer_19999C);
        diplomacyMessageId_19AA40 = 179;
      }
    }
    goto LABEL_84;
  }
  return result;
}
// 17C07: using guessed type int ShowDiplomatGreeting_17C07(void);
// 180EB4: using guessed type int16_t word_180EB4;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA65: using guessed type char byte_19AA65;
// 19AA66: using guessed type char diplomacyPartner_19AA66;
// 19ABA0: using guessed type int dword_19ABA0;


//----- (0001B06B) --------------------------------------------------------
int sub_1B06B( int a1, int a2, unsigned int a3, int16_t *a4)
{
  int v4; // edx
  int v5; // eax
  int v6; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_8 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  if ( a3 < 3u )
  {
    if ( a3 )
    {
      if ( a3 <= 1u )
        diplomacyMessageId_19AA40 = 97;
      else
        diplomacyMessageId_19AA40 = 98;
    }
  }
  else if ( a3 <= 3u )
  {
    diplomacyMessageId_19AA40 = 83;
  }
  else if ( a3 >= 7u )
  {
    if ( a3 <= 7u )
    {
      diplomacyMessageId_19AA40 = 99;
    }
    else if ( a3 == 8 )
    {
      diplomacyMessageId_19AA40 = 100;
    }
  }
  if ( gameMode_199F3A == 1 )
  {
    OpenDiplomatAnimation_1B881(a1);
    v4 = AskAcceptCounterOffer_1B1A7(a1, a2, a3);
    OpenDiplomatAnimation_1B881(a2);
  }
  else
  {
    byte_19A190 = a1;
    byte_19A191 = a2;
    word_19A196 = diplomacyMessageId_19AA40;
    word_19A192 = a3;
    v5 = (int16_t)players_197F98[a2].networkPlayerId;
    word_19A194 = 1000;
    v6 = NetSendMessage_F6816(v5, 2000, (int)&byte_19A190, 8u);
    ServiceAudioTick_FE8BE(v6, 2000, (int)&byte_19A190, a4);
    ShowWaitingForPlayer_1F34B((int16_t)a2);
    word_19A196 = -1;
    do
    {
      v4 = a1;
      sub_1EDE9(a2, a1, 8, (unsigned int)&byte_19A190, a4);
    }
    while ( word_19A196 == -1 && !word_19AA48 );
    if ( word_19AA48 == 1 )
      word_19A196 = 0;
    LOWORD(v4) = word_19A196;
  }
  return v4;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA48: using guessed type int16_t word_19AA48;


//----- (0001B1A7) --------------------------------------------------------
int AskAcceptCounterOffer_1B1A7(int a1, int a2, unsigned int a3)
{
  int v3; // edi
  int16_t v4; // ax
  int16_t v5; // ax
  int16_t v7; // [esp+0h] [ebp-2h]
  int16_t v8; // [esp+4h] [ebp+2h]
  char v9[40]; // [esp+8h] [ebp+6h] BYREF
  char v10[40]; // [esp+30h] [ebp+2Eh] BYREF
  char v11[320]; // [esp+58h] [ebp+56h] BYREF
  char v12[40]; // [esp+198h] [ebp+196h] BYREF
  int v13; // [esp+1C0h] [ebp+1BEh]

  a1 = (int16_t)a1;   /* eax spilled to var_1C0 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_1C4 (word ptr): read as a word */
  v7 = a2;   /* wave 181: v7 saved by the prologue (push edx) */
  LoadLbxMessage_249F9(aJimtextLbx_0, 79, v9, 40);
  v13 = 2;
  LoadLbxMessage_249F9(aJimtextLbx_0, 80, v10, 40);
  v11[0] = byte_178A64;
  v3 = 0;
  v8 = a1;   /* wave 183: push eax -> ebp-1C0h */
  v4 = sub_1B35A(v8, v7);   /* wave 183: 1B20B cmp ax, 1 (result was dropped) */
  if ( v4 == 1 )
  {
    v13 = 3;
    LoadLbxMessage_249F9(aJimtextLbx_0, 82, v11, 40);
  }
  diplomacyMessageId_19AA40 = 0;
  word_19AA36 = 0;
  v11[40] = byte_178A64;
  sub_189EC(a3);
  DeactivateHelpList_1196F7();
  LoadLbxMessage_249F9(aJimtextLbx_0, 74, v12, 40);
  v5 = DiplomacyChoiceList_19DE8(v13, (int)v9, 0, (int)v12);
  if ( (_WORD)v13 == 2 && v5 == -1 )
    v5 = 1;
  if ( (_WORD)v13 == 3 && v5 == -1 )
    v5 = 2;
  if ( v5 )
  {
    if ( (uint16_t)v5 <= 1u )
    {
      diplomacyMessageId_19AA40 = 138;
      return 0;
    }
    else if ( v5 == 2 )
    {
      return 1;
    }
  }
  else
  {
    v3 = 3;
    if ( a3 < 3u )
    {
      if ( a3 )
      {
        if ( a3 <= 1u )
          diplomacyMessageId_19AA40 = 131;
        else
          diplomacyMessageId_19AA40 = 132;
      }
    }
    else if ( a3 <= 3u )
    {
      diplomacyMessageId_19AA40 = 135;
    }
    else if ( a3 >= 7u )
    {
      if ( a3 <= 7u )
      {
        diplomacyMessageId_19AA40 = 133;
      }
      else if ( a3 == 8 )
      {
        diplomacyMessageId_19AA40 = 134;
      }
    }
  }
  return v3;
}
// 178A64: using guessed type char byte_178A64;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (0001B35A) --------------------------------------------------------
/* wave 183: from asm 1B35A-1B3B4 - returns 1 (ax) when sub_1C417 says so, when
   sub_19D5F finds something or when [+50] of a1 is over 100; Hex-Rays made it
   void with a JUMPOUT to a shared epilog */
int sub_1B35A( int a1, int a2)
{
  _BYTE v4[12]; // [esp+0h] [ebp-10h] BYREF
  int16_t v5; // [esp+Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( (int16_t)sub_1C417(a1, a2) == 1 )
    return 1;
  sub_19D5F(a1, a2, &v5, (int)v4);
  if ( v5 > 0 )
    return 1;
  if ( players_197F98[a1].bc > 100 )
    return 1;
  return 0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0001B3B5) --------------------------------------------------------
int AskAcceptDemand_1B3B5( int a1, int a2, int a3, int a4)
{
  int v4; // esi
  char v6[40]; // [esp+0h] [ebp-1B8h] BYREF
  char v7[360]; // [esp+28h] [ebp-190h] BYREF
  char v8[40]; // [esp+190h] [ebp-28h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 0;
  if ( a3 != 7 )
  {
    LoadLbxMessage_249F9(aJimtextLbx_0, 79, v6, 40);
    LoadLbxMessage_249F9(aJimtextLbx_0, 80, v7, 40);
    v7[40] = byte_178A64;
    DeactivateHelpList_1196F7();
    LoadLbxMessage_249F9(aJimtext2Lbx, 0, v8, 40);
    if ( (uint16_t)DiplomacyChoiceList_19DE8(2, (int)v6, 0, (int)v8) )
      return v4;
    return 1;
  }
  if ( (int16_t)ChooseSystemOffer_1A1FD(a4, a1, a2, 1) != -1 )
    return 1;
  return v4;
}
// 178A64: using guessed type char byte_178A64;


//----- (0001B487) --------------------------------------------------------
void sub_1B487( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v7; // bx
  int v8; // ecx
  int16_t v9; // si
  char v10; // bl

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a4 )
  {
    case 0:
      *(_BYTE *)(a3 + 3753 * a2 + (uint8_t*)players_197F98 + 2199) = 0;
      break;
    case 1:
      *(_BYTE *)(a3 + (uint8_t*)players_197F98 + 3753 * a2 + 2199) = 1;
      break;
    case 2:
      *(_BYTE *)(a3 + 3753 * a2 + (uint8_t*)players_197F98 + 2199) = 2;
      break;
    case 3:
      v7 = 1;
      goto LABEL_6;
    case 4:
      v7 = 2;
LABEL_6:
      sub_52049(a2, a1, v7);
      break;
    case 6:
      GivePlayerTech_E4204(3753 * a1 + (uint8_t*)players_197F98, a3, a5);
      break;
    case 7:
      v8 = a1;
      v9 = a3;
      if ( CanGiveStarSystem_E4A09(a3, a2, v8) == 1 )
        sub_E4AB3(v9, a2, v8);
      break;
    case 8:
      v10 = Random_1247A0(0x32u) + 10;
      *(_BYTE *)(a1 + 3753 * a2 + (uint8_t*)players_197F98 + 2062) = Random_1247A0(0x32u) + v10;
      break;
    default:
      return;
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0001B5B8) --------------------------------------------------------
void sub_1B5B8( int a1, int a2, int a3, int a4,
        int a5, int a6,
        _WORD *a7)
{
  int16_t v7; // ax
  int v8; // eax
  int v9; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_18 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a4 )
  {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
      a6 = 169;
      a5 = 168;
      break;
    default:
      break;
  }
  if ( gameMode_199F3A == 1 )
  {
    word_19AA36 = diplomacyMessageId_19AA40;
    FormatDemandMessage_186D3(a1, a2, a4, a3);
    OpenDiplomatAnimation_1B881(a1);
    v7 = AskAcceptDemand_1B3B5(a2, a1, a4, a3);
    word_19AA36 = -1;
    *a7 = v7;
    if ( v7 == 1 )
      diplomacyMessageId_19AA40 = a6;
    else
      diplomacyMessageId_19AA40 = a5;
    OpenDiplomatAnimation_1B881(a2);
  }
  else
  {
    byte_19A190 = a1;
    byte_19A191 = a2;
    word_19A192 = a4;
    word_19A196 = a3;
    v8 = (int16_t)players_197F98[a2].networkPlayerId;
    word_19A194 = 1005;
    v9 = NetSendMessage_F6816(v8, 2000, (int)&byte_19A190, 8u);
    ServiceAudioTick_FE8BE(v9, 2000, (int)&byte_19A190, (int16_t *)a5);
    ShowWaitingForPlayer_1F34B((int16_t)a2);
    word_19A196 = -1;
    do
      sub_1EDE9(a2, a1, 8, (unsigned int)&byte_19A190, (int16_t *)a5);
    while ( word_19A196 == -1 && !word_19AA48 );
    if ( word_19AA48 == 1 )
      word_19A196 = 0;
    *a7 = word_19A196;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x19D59 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA48: using guessed type int16_t word_19AA48;


//----- (0001B724) --------------------------------------------------------
void sub_1B724( int a1, int a2, int a3, int a4, int16_t *a5)
{
  int v6; // ebx
  int v7; // ecx
  int v8; // eax
  int v9; // eax

  a2 = (int16_t)a2;   /* edx spilled to var_4 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  if ( gameMode_199F3A == 1 )
  {
    v6 = a3;
    word_19AA36 = diplomacyMessageId_19AA40;
    v7 = a1;
    FormatGiftMessage_185BD(a1, a4, v6);
    OpenDiplomatAnimation_1B881(v7);
    DiplomacyWaitForClick_19919(a5);
    OpenDiplomatAnimation_1B881(a2);
  }
  else
  {
    word_19A196 = a3;
    byte_19A190 = a1;
    word_19A192 = a4;
    byte_19A191 = a2;
    v8 = (int16_t)players_197F98[a2].networkPlayerId;
    word_19A194 = 1004;
    v9 = NetSendMessage_F6816(v8, 2000, (int)&byte_19A190, 8u);
    ServiceAudioTick_FE8BE(v9, 2000, (int)&byte_19A190, a5);
  }
  switch ( a4 )
  {
    case 1:
      diplomacyMessageId_19AA40 = 163;
      break;
    case 2:
      diplomacyMessageId_19AA40 = 162;
      break;
    case 3:
      diplomacyMessageId_19AA40 = 161;
      break;
    case 4:
      diplomacyMessageId_19AA40 = 164;
      break;
    default:
      return;
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (0001B7FB) --------------------------------------------------------
_BOOL2 sub_1B7FB()
{
  char v1[40]; // [esp+0h] [ebp-1B8h] BYREF
  char v2[360]; // [esp+28h] [ebp-190h] BYREF
  char v3[40]; // [esp+190h] [ebp-28h] BYREF

  LoadLbxMessage_249F9(aJimtextLbx_0, 79, v1, 40);
  LoadLbxMessage_249F9(aJimtextLbx_0, 80, v2, 40);
  v2[40] = byte_178A64;
  LoadLbxMessage_249F9(aJimtext2Lbx, 1, v3, 40);
  DeactivateHelpList_1196F7();
  return (uint16_t)DiplomacyChoiceList_19DE8(2, (int)v1, 0, (int)v3) == 0;
}
// 178A64: using guessed type char byte_178A64;


//----- (0001B881) --------------------------------------------------------
int OpenDiplomatAnimation_1B881(int a1)
{
  int v2; // ecx
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  SetMouseList_123E6C((int)unk_180E62, 1);
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
  v2 = 3753 * (int16_t)a1;
  DrawDiplomatPortrait_1B92E((int16_t *)(int16_t)a1);
  OpenFileAnimation_12C607((int)aDiplomatLbx_0, (int16_t)(2 * *(uint8_t *)(v2 + (uint8_t*)players_197F98 + 37) + 13), a1, v2);
  SetPageOff_124D41();
  DrawFileAnimationFrame_12C7CC();
  CopyOffToBack_124DEC();
  v3 = (int16_t)(2 * *(uint8_t *)(v2 + (uint8_t*)players_197F98 + 37) + 14);
  diplomacyPartner_19AA66 = a1;
  OpenFileAnimation_12C607((int)aDiplomatLbx_0, v3, a1, v2);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  return DrawNextFileAnimationFrame_12CD2D();
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (0001B92E) --------------------------------------------------------
void DrawDiplomatPortrait_1B92E(int16_t *a1)
{
  _DWORD *v2; // esi
  int v3; // esi
  int v4; // ebx
  _DWORD *v5; // edx
  int v6; // eax
  int v7; // esi
  _DWORD *v8; // edx
  int v9; // eax
  int v10; // esi
  _DWORD *v11; // edx
  int v12; // eax
  int v13; // esi
  _DWORD *v14; // edx
  int v15; // eax
  int v16; // esi
  _DWORD *v17; // edx
  int v18; // eax
  int v19; // esi
  _DWORD *v20; // edx
  int v21; // eax
  int v22; // esi
  _DWORD *v23; // edx
  int v24; // eax
  int v25; // esi
  _DWORD *v26; // edx
  int v27; // eax
  int v28; // esi
  _DWORD *v29; // edx
  int v30; // eax
  int v31; // esi
  _DWORD *v32; // edx
  int v33; // eax
  _DWORD *v34; // eax
  int v35; // eax

  dword_19A2D0 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 917);
  v2 = LbxReloadNext_126B42((int)aDiplomatLbx_0, players_197F98[(int16_t)a1].picture, mainPool_192ED4);
  ClearCursorImage_12E332(0);
  CreateBlankPicture_12D8F5(30, 30, dword_19A2D0);
  DrawPictureToBitmap_12F578(dword_19A2D0, (int)v2);
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  FlicUnpackIfNeeded_12B79D((int)v2);
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  Fill_128C32(0, 0, 639, 479, 0);
  sub_12E1E0(0, 0, (int16_t *)dword_19A2D0, 0);
  v3 = 0;
  dword_19A2B4 = (int)LbxReloadNext_126B42((int)aDipstarsLbx, 0, mainPool_192ED4);
  do
  {
    v4 = mainPool_192ED4;
    v5 = LbxReloadNext_126B42((int)aDipstarsLbx, (int16_t)(v3 + 1), mainPool_192ED4);
    v6 = (int16_t)v3++;
    dword_1932E0[v6] = (int)v5;
  }
  while ( (int16_t)v3 < 11 );
  v7 = 0;
  dword_19A2D4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  do
  {
    v8 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
    v9 = (int16_t)v7++;
    dword_19A248[v9] = (int)v8;
  }
  while ( (int16_t)v7 < 9 );
  v10 = 0;
  do
  {
    v11 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
    v12 = (int16_t)v10++;
    dword_19A26C[v12] = (int)v11;
  }
  while ( (int16_t)v10 < 11 );
  v13 = 0;
  do
  {
    v14 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
    v15 = (int16_t)v13++;
    dword_19A1E8[v15] = (int)v14;
  }
  while ( (int16_t)v13 < 5 );
  v16 = 0;
  do
  {
    v17 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
    v18 = (int16_t)v16++;
    dword_19A0E8[v18] = (int)v17;
  }
  while ( (int16_t)v16 < 6 );
  v19 = 0;
  dword_19A19C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  do
  {
    v20 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
    v21 = (int16_t)v19++;
    dword_19A1A0[v21] = (int)v20;
  }
  while ( (int16_t)v19 < 7 );
  v22 = 0;
  dword_19A1FC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  do
  {
    v23 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
    v24 = (int16_t)v22++;
    dword_19A200[v24] = (int)v23;
  }
  while ( (int16_t)v22 < 7 );
  v25 = 0;
  dword_19A228 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  do
  {
    v26 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
    v27 = (int16_t)v25++;
    dword_19A1BC[v27] = (int)v26;
  }
  while ( (int16_t)v25 < 11 );
  v28 = 0;
  dword_19A198 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  do
  {
    v29 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
    v30 = (int16_t)v28++;
    dword_19A22C[v30] = (int)v29;
  }
  while ( (int16_t)v28 < 7 );
  v31 = 0;
  do
  {
    v32 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, g_orion150 ? 64 : 20);   /* 1.50 01BBB6 */
    v33 = (int16_t)v31++;
    dword_19A21C[v33] = (int)v32;
  }
  while ( (int16_t)v31 < 3 );
  dword_19A2BC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2A4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 20);
  dword_19A2AC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  dword_19A29C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 30);
  dword_19A2C8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 35);
  dword_19A2A0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A298 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2C0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2A8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2B0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2CC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2C4 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2B8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 40);
  dword_19A2D8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 20);
  dword_19A4E8 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 20);
  v34 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 0x7C830);
  v35 = SetAnimBuffer_12D7B7((int)v34);
  DiplomacyOptionsMenu_1F37C(v35, 0x7C830, v4, a1);
  word_19AA3C = players_197F98[(int16_t)a1].picture + 1;
  word_19AA44 = -1;
  word_19AA46 = Random_1247A0(3u) + 13;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x17205 je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1932E0: using guessed type int dword_1932E0[11];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A0E8: using guessed type int dword_19A0E8[];
// 19A198: using guessed type int dword_19A198;
// 19A19C: using guessed type int dword_19A19C;
// 19A1A0: using guessed type int dword_19A1A0[];
// 19A1BC: using guessed type int dword_19A1BC[];
// 19A1E8: using guessed type int dword_19A1E8[];
// 19A1FC: using guessed type int dword_19A1FC;
// 19A200: using guessed type int dword_19A200[];
// 19A21C: using guessed type int dword_19A21C[];
// 19A228: using guessed type int dword_19A228;
// 19A22C: using guessed type int dword_19A22C[];
// 19A248: using guessed type int dword_19A248[];
// 19A26C: using guessed type int dword_19A26C[];
// 19A298: using guessed type int dword_19A298;
// 19A29C: using guessed type int dword_19A29C;
// 19A2A0: using guessed type int dword_19A2A0;
// 19A2A4: using guessed type int dword_19A2A4;
// 19A2A8: using guessed type int dword_19A2A8;
// 19A2AC: using guessed type int dword_19A2AC;
// 19A2B0: using guessed type int dword_19A2B0;
// 19A2B4: using guessed type int dword_19A2B4;
// 19A2B8: using guessed type int dword_19A2B8;
// 19A2BC: using guessed type int dword_19A2BC;
// 19A2C0: using guessed type int dword_19A2C0;
// 19A2C4: using guessed type int dword_19A2C4;
// 19A2C8: using guessed type int dword_19A2C8;
// 19A2CC: using guessed type int dword_19A2CC;
// 19A2D0: using guessed type int dword_19A2D0;
// 19A2D4: using guessed type int dword_19A2D4;
// 19A2D8: using guessed type int dword_19A2D8;
// 19A4E8: using guessed type int dword_19A4E8;
// 19AA3C: using guessed type int16_t word_19AA3C;
// 19AA44: using guessed type int16_t word_19AA44;
// 19AA46: using guessed type int16_t word_19AA46;


//----- (0001BD5B) --------------------------------------------------------
/* wave 184: rewritten from asm 1BD5B-1C412 - the gift menu of the diplomacy screen: a1 = eax
   giving player, a2 = edx receiver. Returns esi (1 = accepted, else 0 or the answer word). */
int NegotiateOffer_1BD5B( int a1, int a2)
{
  int16_t v200 = (int16_t)a1;   // [ebp-200h]
  int16_t v204 = (int16_t)a2;   // [ebp-204h]
  int v_esi;                    // esi - the result
  int16_t v_di;                 // edi - menu lines
  a1 = (int16_t)a1;   /* eax spilled to var_200 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_204 (word ptr): read as a word */
  int16_t v14, v18, v1C;        // menu line of the system / tech / money item
  int16_t v4;                   // [ebp-4] number of techs
  int v8;                       // [ebp-8] chosen line
  int v_r, v10, v24;
  int16_t v_cx;
  char v1FC[400];               // [ebp-1FCh] menu lines (40 bytes each)
  char v6C[40];                 // [ebp-6Ch] title
  uint8_t v44[12];              // [ebp-44h] techs
  uint8_t *v_rec;

  byte_19AA69 = 0;
  v14 = v18 = v1C = -10;
  LoadLbxMessage_249F9(aJimtext2Lbx, 51, &diplomacyText_19A64A, 250);
  DecodeMsgPlayer_24D30(&diplomacyText_19A64A, v204, 250);
  v_esi = 0;
  v_di = 0;
  if ( (int16_t)sub_1C417(v200, v204) == 1 )   /* 1BDBF */
  {
    LoadLbxMessage_249F9(aJimtext2Lbx, 52, v1FC, 40);
    v_di = 1;
    v14 = 0;
  }
  sub_19D5F(v200, v204, (_WORD *)&v4, (int)(intptr_t)v44);
  if ( v4 > 0 )
  {
    v18 = v_di;
    LoadLbxMessage_249F9(aJimtext2Lbx, 53, &v1FC[40 * v_di], 40);
    ++v_di;
  }
  if ( *(int *)(intptr_t)((uint8_t*)players_197F98 + 3753 * v200 + 50) > 100 )   /* 1BE32 */
  {
    v1C = v_di;
    LoadLbxMessage_249F9(aJimtext2Lbx, 64, &v1FC[40 * v_di], 40);
    ++v_di;
  }
  v24 = v_di;
  v1FC[40 * v_di] = byte_178A64;
  if ( v_di <= 0 )
    return v_esi;   /* 1BE8A */
  DeactivateHelpList_1196F7();
  LoadLbxMessage_249F9(aJimtext2Lbx, 54, v6C, 40);
  v_esi = 0;
  v8 = DiplomacyChoiceList_19DE8((int16_t)v24, (int)(intptr_t)v1FC, 1, (int)(intptr_t)v6C);
  if ( (int16_t)v8 == v14 )   /* the system */
  {
    v_r = ChooseStarSystem_1C479(v200, (uint8_t)diplomacyPartner_19AA66, 0);
    v8 = v_r;
    if ( (int16_t)v_r != -1 )
    {
      sprintf(v1FC, "  %s", (char *)(intptr_t)((uint8_t*)stars_19306C + 113 * (int16_t)v_r));
      if ( gameMode_199F3A == 1 )   /* 1BF26 hot seat */
      {
        OpenDiplomatAnimation_1B881(v204);
        v8 = ChooseSystemOffer_1A1FD((int16_t)v_r, v200, v204, 0);
        if ( (int16_t)v8 != -1 )
        {
          if ( CanGiveStarSystem_E4A09((int16_t)v_r, v200, v204) == 1 )
            sub_E4AB3((int16_t)v_r, v200, v204);
          v_esi = 1;   /* 1BF6F */
        }
      }
      else
      {
        byte_19A190 = (char)v200;   /* 1BF79 */
        byte_19A191 = (char)v204;
        word_19A196 = diplomacyMessageId_19AA40;
        word_19A192 = (int16_t)v_r;   /* 1BFB2 mov word_192192, dx */
        word_19A194 = 1007;
        ServiceAudioTick_FE8BE(NetSendMessage_F6816(*(int16_t *)(intptr_t)((uint8_t*)players_197F98 + 3753 * v204 + 43), 2000, (int)(intptr_t)&byte_19A190, 8), 2000, (int)(intptr_t)&byte_19A190, 0);
        ShowWaitingForPlayer_1F34B(v204);
        word_19A196 = -1;
        do
          sub_1EDE9(v204, v200, 8, (unsigned int)(intptr_t)&byte_19A190, 0);
        while ( word_19A196 == -1 && !word_19AA48 );
        if ( word_19AA48 == 1 )
          word_19A196 = 0;
        v_esi = word_19A196;   /* 1C027 mov si, word_192196 */
        if ( (int16_t)v_esi == 1 && CanGiveStarSystem_E4A09((int16_t)v_r, v200, v204) == 1 )
          sub_E4AB3((int16_t)v_r, v200, v204);
      }
    }
  }
  if ( (int16_t)v8 == v18 )   /* 1C064: a tech */
  {
    if ( v4 > 8 )
      v4 = 8;
    for ( v_cx = 0; v_cx < v4; ++v_cx )
      sprintf(&v1FC[40 * v_cx], "  %s", GetTechNameWithLevel_10F7A1(v44[v_cx], currentPlayer_19999C));
    v8 = DiplomacyChoiceList_19DE8(v4, (int)(intptr_t)v1FC, 1, dword_19A198);
    if ( (int16_t)v8 != -1 )
    {
      v10 = v44[(int16_t)v8];
      sprintf(v1FC, "  %s", GetTechNameWithLevel_10F7A1(v44[(int16_t)v8], v200));
      if ( gameMode_199F3A == 1 )
      {
        OpenDiplomatAnimation_1B881(v200);
        LoadLbxMessage_249F9(aJimtext2Lbx, 9, v6C, 40);
        v8 = DiplomacyChoiceList_19DE8(1, (int)(intptr_t)v1FC, 1, (int)(intptr_t)v6C);
        if ( (int16_t)v8 != -1 )
        {
          v_esi = 1;   /* 1C16F */
          GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * v204, (int16_t)v10, 3753 * v204);
        }
        OpenDiplomatAnimation_1B881(v204);
      }
      else
      {
        byte_19A190 = (char)v200;   /* 1C18A */
        byte_19A191 = (char)v204;
        word_19A192 = (int16_t)v10;
        word_19A196 = diplomacyMessageId_19AA40;
        word_19A194 = 1008;
        ServiceAudioTick_FE8BE(NetSendMessage_F6816(*(int16_t *)(intptr_t)((uint8_t*)players_197F98 + 3753 * v204 + 43), 2000, (int)(intptr_t)&byte_19A190, 8), 2000, (int)(intptr_t)&byte_19A190, 0);
        word_19A196 = -1;
        ShowWaitingForPlayer_1F34B(v204);
        do
          sub_1EDE9(v204, v200, 8, (unsigned int)(intptr_t)&byte_19A190, 0);
        while ( word_19A196 == -1 && !word_19AA48 );
        if ( word_19AA48 == 1 )
          word_19A196 = 0;
        v_esi = word_19A196;   /* 1C23A */
        if ( (int16_t)v_esi == 1 )
          GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * v204, (int16_t)v10, (uint8_t*)players_197F98);
      }
    }
  }
  if ( (int16_t)v8 == v1C )   /* 1C265: money */
  {
    v_r = OfferMoneyDialog_1D237(v200, v204, 0);
    if ( (int16_t)v_r > 0 )
    {
      v_esi = (int16_t)v_r;
      sprintf(v1FC, "  %d BC", v_esi);
      if ( gameMode_199F3A == 1 )
      {
        OpenDiplomatAnimation_1B881(v200);
        LoadLbxMessage_249F9(aJimtext2Lbx, 9, v6C, 40);
        if ( (int16_t)DiplomacyChoiceList_19DE8(1, (int)(intptr_t)v1FC, 1, (int)(intptr_t)v6C) != -1 )
        {
          v_rec = (uint8_t *)(intptr_t)players_197F98;
          *(int *)(v_rec + 3753 * v200 + 50) -= v_esi;
          *(int *)(v_rec + 3753 * v204 + 50) += v_esi;
          v_esi = 1;
        }
        else
        {
          v_esi = 0;
        }
        OpenDiplomatAnimation_1B881(v204);
      }
      else
      {
        word_19A192 = (int16_t)v_r;   /* 1C341 mov word_192192, dx */
        byte_19A190 = (char)v200;
        byte_19A191 = (char)v204;
        word_19A196 = diplomacyMessageId_19AA40;
        word_19A194 = 1013;
        ServiceAudioTick_FE8BE(NetSendMessage_F6816(*(int16_t *)(intptr_t)((uint8_t*)players_197F98 + 3753 * v204 + 43), 2000, (int)(intptr_t)&byte_19A190, 8), 2000, (int)(intptr_t)&byte_19A190, 0);
        word_19A196 = -1;
        ShowWaitingForPlayer_1F34B(v204);
        do
          sub_1EDE9(v204, v200, 8, (unsigned int)(intptr_t)&byte_19A190, 0);
        while ( word_19A196 == -1 && !word_19AA48 );
        if ( word_19AA48 == 1 )
          word_19A196 = 0;
        v_esi = word_19A196;   /* 1C3D5 */
        if ( (int16_t)v_esi == 1 )
        {
          v_rec = (uint8_t *)(intptr_t)players_197F98;
          *(int *)(v_rec + 3753 * v200 + 50) -= (int16_t)v_r;
          *(int *)(v_rec + 3753 * v204 + 50) += (int16_t)v_r;
        }
      }
    }
  }
  return v_esi;   /* 1C410 mov eax, esi */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 178A64: using guessed type char byte_178A64;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19A198: using guessed type int dword_19A198;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA66: using guessed type char diplomacyPartner_19AA66;
// 19AA69: using guessed type char byte_19AA69;


//----- (0001C417) --------------------------------------------------------
int sub_1C417( int a1, int a2)
{
  char v2; // cl
  int16_t v3; // di
  int16_t i; // si

  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  v2 = a1;
  v3 = 0;
  for ( i = 0; i < numStars_19999A && v3 < 3; ++i )
  {
    if ( (((int)stars_19306C[i].hasColony >> v2) & 1) != 0 && CanGiveStarSystem_E4A09(i, a1, a2) == 1 )
      ++v3;
  }
  return v3 >= 1;   /* wave 183: 1C469 cmp di, 1 / setge al / movzx ax, al */
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0001C479) --------------------------------------------------------
int ChooseStarSystem_1C479( int a1, int a2, int a3)
{
  int16_t v3; // ax
  int v4; // edx
  int v5; // esi
  int16_t v6; // di
  int v7; // edx
  int v8; // ecx
  int v9; // ebx
  int v10; // edx
  int v11; // eax
  int16_t *v12; // edi
  char *v13; // eax
  int16_t v14; // ax
  int16_t v15; // ax
  int v16; // eax
  int v19; // [esp+10h] [ebp-1Ch]
  int v20; // [esp+14h] [ebp-18h] BYREF
  int v21; // [esp+18h] [ebp-14h] BYREF
  char *v22; // [esp+1Ch] [ebp-10h]
  int v23; // [esp+20h] [ebp-Ch]
  unsigned int v24; // [esp+24h] [ebp-8h]
  int v25; // [esp+28h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_28 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_2C (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v19 = dword_192ED0;
  currentScreen_199A08 = 6;
  dword_192ED0 = dword_19A2B4;
  byte_182ACE = 1;
  byte_19AA63 = a1;
  byte_199F0A = 0;
  byte_19AA64 = a2;
  if ( a3 == 1 )
    v3 = 609;
  else
    v3 = 616;
  SetDiplomacyScreenHelp_1FD06(v3);
  ClearFields_11C2F0();
  AssignAutoFunction_1191CA((int)DrawStarSystemChoice_1C7E8, 2);
  if ( a3 == 1 )
    v4 = 63;
  else
    v4 = 55;
  LoadLbxMessage_249F9(aJimtext2Lbx, v4, &diplomacyText_19A64A, 250);
  v23 = -1;
  DecodeMsgTwoPlayers_24DF0(&diplomacyText_19A64A, (int16_t)a2, (int16_t)a1, 250);
  v5 = 0;
  v6 = 0;
  word_19AA34 = -1;
  ClearFields_11C2F0();
  while ( v6 < numStars_19999A )
  {
    sub_911D5(v6, 10, 171, 180, 110, 0, 0, 1, &v21, &v20);
    v7 = v6++;
    word_19A100[v7] = AddHiddenField_11438B(v21, v20, v21 + 5, v20 + 5, &byte_178A64, 0);
  }
  v8 = 162;
  v9 = 157;
  v10 = 139;
  v24 = AddHiddenField_11438B(15, 139, 157, 162, &byte_178A64, 0);
  while ( !(_WORD)v5 )
  {
    MarkTime_12C2A0();
    word_19AA34 = -1;
    v12 = (int16_t *)GetInput_1171AB(0, v10, v9, v8);
    v13 = GetHoverField_114177();
    selectedStar_199960 = -1;
    word_19AA34 = (int16_t)v13;
    if ( (int16_t)v13 <= 0 )
      goto LABEL_19;
    if ( (_WORD)v13 == (_WORD)v24 )
    {
      word_19AA34 = 1000;
    }
    else
    {
      if ( (int16_t)v13 < word_19A100[0]
        || (v10 = numStars_19999A, (int16_t)v13 > *((int16_t *)&dword_19A0FC + numStars_19999A + 1))
        || (v10 = a1,
            v8 = (int)&word_19AA3A,
            v9 = (int)&word_19AA3E,
            (uint16_t)sub_1CA7C((int16_t)((_WORD)v13 - 1), a1, &word_19AA3E, &word_19AA3A, (int)byte_19AA5E)
              != (uint16_t)a1) )   /* wave 184: 1C662 cmp ax, [var_28] */
      {
LABEL_19:
        word_19AA34 = -1;
        goto LABEL_20;
      }
      selectedStar_199960 = word_19AA34 - 1;
      v14 = GetPopulationAtStar_E5B69(a1, word_19AA34 - 1);   /* 1C694 mov word_192A42, ax */
      word_19AA42 = v14;
      LoadLbxMessage_249F9(aJimtext2Lbx, 56, (char *)dword_19A2AC, 30);
      v8 = 35;
      DecodeMsgNum_24E08((char *)dword_19A2AC, word_19AA42, 30);
      LoadLbxMessage_249F9(aJimtext2Lbx, 58, (char *)dword_19A2C8, 35);
      v9 = 35;
      v10 = selectedStar_199960;
      DecodeMsgStar_24E27((char *)(intptr_t)dword_19A2C8, selectedStar_199960, 35);
    }
LABEL_20:
    if ( (_WORD)v12 == (_WORD)v24 || word_19AA48 == 1 )
      v5 = 1;
    if ( (_WORD)v12 && !(_WORD)v5 )
    {
      word_19AA34 = -1;
      v25 = v5;
      v22 = (char *)v12 - 1;
      while ( 1 )
      {
        v13 = (char *)v25;
        if ( (int16_t)v25 >= numStars_19999A || (_WORD)v5 )
          break;
        v10 = (int16_t)v25;
        if ( (_WORD)v12 == word_19A100[(int16_t)v25] )
        {
          v10 = a1;
          v8 = (int)&word_19AA3A;
          v9 = (int)&word_19AA3E;
          v15 = (int16_t)sub_1CA7C((int16_t)v22, a1, &word_19AA3E, &word_19AA3A, (int)byte_19AA5E);   /* wave 184: 1C759 */
          if ( v15 == a1 )
          {
            v9 = (uint8_t)byte_19AA64;
            v10 = (uint8_t)byte_19AA63;
            if ( CanGiveStarSystem_E4A09((int16_t)v12 - 1, (uint8_t)byte_19AA63, (uint8_t)byte_19AA64) == 1
              && word_19AA3E == -1 )
            {
              v5 = 1;
              v23 = v25;
            }
          }
        }
        ++v25;
      }
    }
    if ( !(_WORD)v5 )
    {
      DrawStarSystemChoice_1C7E8((int)v13, v10, v8, v9, 0);
      TogglePagesWithAudio_1077D(0, v10, v9, v12);
      ReleaseTime_12C2C6(2);
    }
  }
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  byte_182ACE = 0;
  dword_192ED0 = v19;
  return v23;
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 178A64: using guessed type char byte_178A64;
// 182ACE: using guessed type char byte_182ACE;
// 192ED0: using guessed type int dword_192ED0;
// 199960: using guessed type int16_t selectedStar_199960;
// 19999A: using guessed type int16_t numStars_19999A;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F0A: using guessed type char byte_199F0A;
// 19A0FC: using guessed type int dword_19A0FC;
// 19A100: using guessed type int16_t word_19A100[72];
// 19A2AC: using guessed type int dword_19A2AC;
// 19A2B4: using guessed type int dword_19A2B4;
// 19A2C8: using guessed type int dword_19A2C8;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA34: using guessed type int16_t word_19AA34;
// 19AA3A: using guessed type int16_t word_19AA3A;
// 19AA3E: using guessed type int16_t word_19AA3E;
// 19AA42: using guessed type int16_t word_19AA42;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA63: using guessed type char byte_19AA63;
// 19AA64: using guessed type char byte_19AA64;


//----- (0001C7E8) --------------------------------------------------------
void DrawStarSystemChoice_1C7E8(int a1, int a2, int a3, int a4, int a5)
{
  DrawDiplomacyScreen_16F00(a1, a2, a4, a3);
  sub_1C873(a5);
  SetFontStyleShadow_120CCB(4, (int)&unk_180DCC);
  Print_1212B3(10, 117, dword_19A2BC);
  if ( word_19AA34 == 1000 )
  {
    SetFontStyleShadow_120CCB(4, (int)&unk_180DD4);
    word_19AA34 = -1;
  }
  Print_1212B3(18, 141, dword_19A2A4);
  if ( word_19AA34 != -1 )
    sub_1C8D9(word_19AA34 - 1, word_19AA3E);
}
// 19A2A4: using guessed type int dword_19A2A4;
// 19A2BC: using guessed type int dword_19A2BC;
// 19AA34: using guessed type int16_t word_19AA34;
// 19AA3E: using guessed type int16_t word_19AA3E;


//----- (0001C873) --------------------------------------------------------
void sub_1C873( int a1)
{
  DrawFrame_1297C3(9, 170, 182, 112, 1, 251);
  ShadeRect_1298DE(10, 171, 190, 280);
  DrawGalaxyMinimap_90C4F(171, 10, a1, 180, 110, 0, 0, 0, 0, 4, 0, 0);
}


//----- (0001C8D9) --------------------------------------------------------
void sub_1C8D9( int a1, int a2)
{
  void *v3; // edx
  char *v4; // edi
  void *v5; // edx
  int v6; // ecx
  type_planet *v7; // eax
  int64_t v8; // rax
  char *v9; // edi
  char *v10; // [esp-4h] [ebp-64h] BYREF
  char v11[80]; // [esp+0h] [ebp-60h] BYREF
  int v12; // [esp+50h] [ebp-10h]
  int v13; // [esp+54h] [ebp-Ch]
  int v14; // [esp+58h] [ebp-8h]
  int v15; // [esp+5Ch] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v14 = a2;
  v13 = 0;
  if ( (int16_t)a2 == -1 )
  {
    v3 = &unk_180DCC;
  }
  else
  {
    v3 = &unk_180DDC;
    v13 = 1;
  }
  SetFontStyleShadow_120CCB(4, (int)v3);
  v10 = v11;
  strcpy(v11, (char *)dword_19A2C8);
  if ( !CanGiveStarSystem_E4A09(a1, (uint8_t)byte_19AA63, (uint8_t)byte_19AA64) )
  {
    SetFontStyleShadow_120CCB(4, (int)&unk_180DDC);
    v13 = 1;
    /* vlna 73: puvodne `v10 = v11; v4 = (char *)&v10 + 3;` -
       v asm lezi v10 tesne pred bufferem v11, takze &v10+4 je
       v11[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
       8 B, takze &v10+3 miri DOVNITR ukazatele. */
    v4 = (char *)v11;
    while ( *v4 )
      ++v4;
    strcpy(v4, (char *)dword_19A2A8);
  }
  Print_1212B3(10, 287, (int)v11);
  if ( (int16_t)v14 == -1 && (_WORD)v13 != 1 )
    v5 = &unk_180DCC;
  else
    v5 = &unk_180DDC;
  SetFontStyleShadow_120CCB(3, (int)v5);
  v6 = 32;
  Print_1212B3(10, 309, dword_19A2AC);
  v12 = 0;
  v15 = 323;
  while ( (int16_t)v12 < word_19AA3A )
  {
    v7 = &planets_1930D4[(uint8_t)byte_19AA5E[(int16_t)v12]];
    v8 = sprintf(
           v11,
           "%s, %s",
           (char *)dword_192BE0[v7->size],
           (char *)dword_18F990[v7->climate]);
    if ( (uint8_t)byte_19AA5E[HIDWORD(v8)] == (_WORD)v14 )
    {
      /* vlna 73: puvodne `v10 = v11; v9 = (char *)&v10 + 3;` -
         v asm lezi v10 tesne pred bufferem v11, takze &v10+4 je
         v11[0] a smycka hleda konec retezce (strcat). Na x64 ma ukazatel
         8 B, takze &v10+3 miri DOVNITR ukazatele. */
      v9 = (char *)v11;
      while ( *v9 )
        ++v9;
      strcpy(v9, (char *)dword_19A29C);
    }
    ++v12;
    Print_1212B3(10, v15, (int)v11);
    v6 += 14;
    v15 += 14;
  }
  return;   /* wave 184: 17F39 is the epilogue */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18F990: using guessed type int dword_18F990[];
// 192BE0: using guessed type int dword_192BE0[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19A29C: using guessed type int dword_19A29C;
// 19A2A8: using guessed type int dword_19A2A8;
// 19A2AC: using guessed type int dword_19A2AC;
// 19A2C8: using guessed type int dword_19A2C8;
// 19AA3A: using guessed type int16_t word_19AA3A;
// 19AA63: using guessed type char byte_19AA63;
// 19AA64: using guessed type char byte_19AA64;


//----- (0001CA7C) --------------------------------------------------------
int sub_1CA7C(int a1, int a2, _WORD *a3, int16_t *a4, int a5)
{
  int v6; // edx
  type_colony *v7; // edx
  int16_t v8; // [esp+0h] [ebp-14h]
  int16_t v9; // [esp+Ch] [ebp-8h]
  int16_t i; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_14 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v8 = a1;   /* wave 181: v8 saved by the prologue (push eax) */
  *a3 = -1;
  *a4 = 0;
  if ( (((int)stars_19306C[v8].hasColony >> a2) & 1) != 0 )
  {
    for ( i = 0; i < 5; ++i )
    {
      v9 = (uint16_t)stars_19306C[v8].planetIndex[i];
      if ( v9 != -1 )
      {
        v6 = planets_1930D4[v9].colony;
        if ( v6 != -1 )
        {
          v7 = &colonies_192B18[v6];
          if ( (int8_t)v7->owner == a2 )
          {
            *(_BYTE *)(a5 + *a4) = v9;
            if ( (int8_t)v7->buildings[9] )
              *a3 = v9;
            ++*a4;
          }
        }
      }
    }
    return (int16_t)a2;   /* wave 184: 1CAC1 var_C = esi */
  }
  return stars_19306C[v8].owner;   /* wave 184: 1CB3D movsx ax, [star+14h] */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0001CB4D) --------------------------------------------------------
void ChooseTechTrade_1CB4D(int a1, int a2)
{
  int v2; // eax
  int v3; // edx
  int16_t i; // dx
  char *v5; // esi
  char *v6; // edi
  int v7; // esi
  int v8; // edi
  int v9 = 0; // edx
  int16_t v10; // ax
  int v11; // edx
  int v12; // edx
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int16_t *v16; // edi
  int16_t v17; // si
  int v18; // eax
  int v19; // eax
  int v20; // ebx
  int v22; // [esp+0h] [ebp-534h]
  int v24; // [esp+4h] [ebp-530h]
  int v25; // [esp+8h] [ebp-52Ch] BYREF
  int v26; // [esp+Ch] [ebp-528h]
  int v27; // [esp+10h] [ebp-524h]
  int v28; // [esp+14h] [ebp-520h]
  int v29; // [esp+18h] [ebp-51Ch]
  int v30; // [esp+1Ch] [ebp-518h]
  int v31; // [esp+20h] [ebp-514h]
  int v32; // [esp+24h] [ebp-510h]
  int v33; // [esp+28h] [ebp-50Ch]
  int v34; // [esp+2Ch] [ebp-508h]
  int v35; // [esp+30h] [ebp-504h]
  int v36; // [esp+34h] [ebp-500h]
  int v37; // [esp+38h] [ebp-4FCh]
  hr_int128_t v38; // [esp+3Ch] [ebp-4F8h]
  int64_t v39; // [esp+4Ch] [ebp-4E8h]
  int64_t v40; // [esp+54h] [ebp-4E0h]
  int64_t v41; // [esp+5Ch] [ebp-4D8h]
  int v42; // [esp+64h] [ebp-4D0h]
  int v43; // [esp+68h] [ebp-4CCh]
  int v44; // [esp+6Ch] [ebp-4C8h]
  int64_t v45; // [esp+70h] [ebp-4C4h]
  _QWORD v46[50]; // [esp+358h] [ebp-1DCh] BYREF
  char v47[56]; // [esp+4E8h] [ebp-4Ch] BYREF
  int v48; // [esp+520h] [ebp-14h]
  int v49; // [esp+524h] [ebp-10h]
  int v50; // [esp+528h] [ebp-Ch]
  int v51; // [esp+52Ch] [ebp-8h]
  int v52; // [esp+530h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_534 (word ptr): read as a word */
  v22 = a2;   /* wave 181: v22 saved by the prologue (push edx) */
  v24 = a1;   /* wave 181: v24 saved by the prologue (push eax) */
  v2 = 0;
  do
  {
    v3 = (int16_t)v2++;
    v47[v3 + 40] = 1;
  }
  while ( (int16_t)v2 < 15 );
  for ( i = 0; i < 3; ++i )
  {
    v5 = (char *)dword_19A21C[i];
    v6 = (char *)&v46[5 * i];
    strcpy(v6, v5);
  }
  v50 = 0;
  if ( word_19AA4C <= 0 )
    goto LABEL_28;
  v7 = (int16_t)a2;
  v8 = (int16_t)a1;
  LoadLbxMessage_249F9(aJimtext2Lbx, 3, v47, 40);
  HIWORD(v9) = (int16_t)a2 >> 15;
  v10 = DiplomacyPagedList_19F26(v8, v7, (int)v47, byte_19A2DC, word_19AA4C, 0);   /* wave 183: 1CC0B */
  if ( v10 != -1 )
  {
    LOWORD(v9) = (uint8_t)byte_19A2DC[v10];
    v52 = v9;
    v11 = (uint8_t*)players_197F98 + 3753 * v7;
    if ( *(_BYTE *)(v11 + 40) == 100 )
    {
      if ( gameMode_199F3A == 1 )
      {
        OpenDiplomatAnimation_1B881(v8);
        v49 = (int16_t)v52;
        FormatTechRequestMessage_18AE2(v8, v7, v49);
        LoadLbxMessage_249F9(aJimtext2Lbx, 4, v47, 40);
        GetTradeableTechs_27094(v7, v8, 0, 0xC343CB00, byte_19A2DC, &v25, &word_19AA4C, 1);
        v12 = DiplomacyPagedList_19F26(v7, v8, (int)v47, byte_19A2DC, word_19AA4C, 0);   /* wave 183: 1CCA2 */
        OpenDiplomatAnimation_1B881(v7);
        if ( (int16_t)v12 == -1 )
          goto LABEL_25;
        LOWORD(v12) = (uint8_t)byte_19A2DC[(int16_t)v12];
        v51 = v12;
        FormatTradeOfferMessage_18A97(v7, v8, v49, v51);
        LoadLbxMessage_249F9(aJimtext2Lbx, 5, v47, 40);
        if ( (int16_t)DiplomacyChoiceList_19DE8(2, (int)v46, 0, (int)v47) != -1 )
          goto LABEL_11;
        goto LABEL_12;
      }
      word_19A194 = 1009;
      byte_19A190 = v24;
      byte_19A191 = v22;
      word_19A192 = v52;
      v13 = *(int16_t *)(v11 + 43);
      word_19A196 = 0;
      v14 = NetSendMessage_F6816(v13, 2000, (int)&byte_19A190, 8u);
      ServiceAudioTick_FE8BE(v14, 2000, (int)&byte_19A190, (int16_t *)v8);
      ShowWaitingForPlayer_1F34B(v7);
      word_19A196 = -2;
      do
        sub_1EDE9(v22, v24, 8, (unsigned int)&byte_19A190, (int16_t *)v8);
      while ( word_19A196 == -2 && !word_19AA48 );
      if ( word_19AA48 == 1 )
        word_19A196 = -1;
      v15 = word_19A196;
      if ( word_19A196 == -1 )
        goto LABEL_25;
      LOWORD(v15) = word_19A196;
      v51 = v15;
      v16 = (int16_t *)(3753 * (int16_t)v22);
      FormatTradeOfferMessage_18A97((int16_t)v22, (int16_t)v24, v52, v51);
      LoadLbxMessage_249F9(aJimtext2Lbx, 5, v47, 40);
      v17 = DiplomacyChoiceList_19DE8(2, (int)v46, 0, (int)v47);
      byte_19A190 = v24;
      word_19A194 = 1010;
      byte_19A191 = v22;
      word_19A196 = v51;
      v18 = *(int16_t *)((intptr_t)v16 + (uint8_t*)players_197F98 + 43);
      word_19A192 = v17;
      v19 = NetSendMessage_F6816(v18, 2000, (int)&byte_19A190, 8u);
      ServiceAudioTick_FE8BE(v19, 2000, (int)&byte_19A190, v16);
      if ( v17 == -1 )
      {
LABEL_12:
        FormatExchangeRefusedMessage_18B3E();
        goto LABEL_25;
      }
LABEL_11:
      FormatExchangeAgreedMessage_18B27();
      v50 = 1;
      goto LABEL_25;
    }
    if ( byte_19A3B0[v10] )
    {
      LOWORD(v11) = (uint8_t)byte_19A3B0[v10];
      v51 = v11;
      FormatTradeOfferMessage_18A97(v7, v8, v52, v51);
      LoadLbxMessage_249F9(aJimtext2Lbx, 5, v47, 40);
      if ( (int16_t)DiplomacyChoiceList_19DE8(2, (int)v46, 0, (int)v47) != -1 )
        goto LABEL_11;
      diplomacyText_19A64A = byte_178A64;
    }
    else
    {
      word_19AA36 = -1;
      diplomacyMessageId_19AA40 = 174;
      sub_2755F(v7, v8, &diplomacyMessageId_19AA40);
    }
  }
LABEL_25:
  if ( (_WORD)v50 == 1 )
  {
    AddRelationEvent_4E3B5(12, v24, v22, 0, 0, 0);
    v20 = 3753 * (int16_t)v22;
    v48 = 3753 * (int16_t)v24;
    GivePlayerTech_E4204(v48 + (uint8_t*)players_197F98, v52, (int16_t)v24);
    GivePlayerTech_E4204(v20 + (uint8_t*)players_197F98, v51, (int16_t)v24);
    if ( *(_BYTE *)(v20 + (uint8_t*)players_197F98 + 40) != 100 )
    {
      sub_26D19(v24, v22, &word_19AA4C, (int)byte_19A2DC, (int)byte_19A3B0);
      LowerRelations_524C3(v24, v22);
      *(_WORD *)(v48 + (uint8_t*)players_197F98 + 2 * (int16_t)v22 + 1711) -= 20;
    }
  }
LABEL_28:
  return;   /* wave 184: 17F39 is the epilogue */
}
// 178A64: using guessed type char byte_178A64;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19A21C: using guessed type int dword_19A21C[];
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA4C: using guessed type int16_t word_19AA4C;


//----- (0001CFB1) --------------------------------------------------------
/* wave 184: rewritten from asm 1CFB1-1D0D2 (moved-ebp frame: enter 854h; push eax/edx/ebx/ecx;
   sub ebp, 7Eh; retn 4). No caller in the original. a1 = eax, a2 = edx, a3 = ebx counts (words),
   a4 = ecx ids (words), a5 = stack rows of 10 words; returns the number of rows. */
int sub_1CFB1(int a1, int a2, int16_t *a3, int16_t *a4, int16_t *a5)
{
  int16_t v62;          // [ebp+62h] first list size
  int16_t v66;          // [ebp+66h] second list size
  char v_ids[80];       // [ebp-62h]
  _DWORD v486[212];     // [ebp-486h]
  char v136[80];        // [ebp-136h]
  _DWORD v7D6[212];     // [ebp-7D6h]
  int16_t v_si, v_di, v_dx;

  v_si = 0;
  if ( (int16_t)sub_DCAEE((int16_t)a2) < 1 )
    return 0;   /* 1CFD0 */
  GetTradeableTechs_27094((int16_t)a2, (int16_t)a1, 0, 0xC343CB00, v_ids, v486, &v62, 1);
  if ( v62 < 1 )
    return 0;
  if ( v62 > 10 )
    v62 = 10;
  for ( v_di = 0; v_di < v62; ++v_di )   /* 1D019 */
  {
    GetTradeableTechs_27094((int16_t)a1, (int16_t)a2, v486[v_di], 0xC343CB00, v136, v7D6, &v66, 1);
    if ( v66 > 10 )
      v66 = 10;
    if ( v66 <= 0 )
      continue;
    a3[v_si] = v66;
    for ( v_dx = 0; v_dx < v66; ++v_dx )
      a5[10 * v_si + v_dx] = (uint8_t)v136[v_dx];
    a4[v_si] = (uint8_t)v_ids[v_di];   /* 1D0A7 */
    ++v_si;
  }
  return v_si;
}


//----- (0001D0F8) --------------------------------------------------------
int ConfirmSurrender_1D0F8(int a1, int a2, int16_t *a3)
{
  a1 = (int16_t)a1;   /* eax spilled to var_1E4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_1E8 (word ptr): read as a word */
  int result = 0;   /* esi */
  int v1; // eax
  int v2; // eax
  int16_t v3; // [esp+0h] [ebp+76h]
  int16_t v4; // [esp+4h] [ebp+7Ah]
  char v5[400]; // [esp+8h] [ebp+7Eh] BYREF
  char v6[80]; // [esp+198h] [ebp+20Eh] BYREF

  v4 = (int16_t)a1;   /* wave 183: push eax -> ebp-1E4h */
  v3 = (int16_t)a2;   /* wave 183: push edx -> ebp-1E8h */
  SetDiplomacyScreenHelp_1FD06(612);
  LoadLbxMessage_249F9(aJimtext2Lbx, 6, v5, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 7, v6, 80);
  if ( (int16_t)DiplomacyChoiceList_19DE8(1, (int)v5, 1, (int)v6) != -1 )
  {
    if ( IsIndependentOf_E4CD2(v4, v3) )
      SubmitToPlayer_E4D06(v4, v3);
    result = 1;   /* 1D18E mov esi, 1 */
    if ( players_197F98[v3].objective == 100 )
    {
      if ( gameMode_199F3A == 1 )
      {
        OpenDiplomatAnimation_1B881(v4);
        FormatSurrenderedMessage_18560(v4);
        DiplomacyWaitForClick_19919(a3);
        OpenDiplomatAnimation_1B881(v3);
      }
      else
      {
        byte_19A190 = v4;
        byte_19A191 = v3;
        word_19A192 = 0;
        word_19A196 = diplomacyMessageId_19AA40;
        v1 = (int16_t)players_197F98[v3].networkPlayerId;
        word_19A194 = 1003;
        v2 = NetSendMessage_F6816(v1, 2000, (int)&byte_19A190, 8u);
        ServiceAudioTick_FE8BE(v2, 2000, (int)&byte_19A190, a3);
      }
    }
  }
  return result;   /* wave 183: JUMPOUT 17B44 = mov eax, esi + epilog of ConfirmDeclareWar_179F4 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (0001D237) --------------------------------------------------------
int OfferMoneyDialog_1D237( int a1, int a2, int a3)
{
  char v3; // dl
  int v4; // eax
  int v5; // esi
  int v6; // eax
  int v7; // eax
  int16_t i; // dx
  int v9; // edi
  int64_t v10; // rax
  int v11; // eax
  int v12; // esi
  int v13; // ecx
  int v14; // eax
  char v17[40]; // [esp+8h] [ebp-60h] BYREF
  a2 = (int16_t)a2;   /* edx spilled to var_68 (word ptr): read as a word */
  /* wave 183: ebp-38h..-30h is one int16_t[5] (amounts), indexed below */
  int16_t amounts[5];
#define v18 (amounts[0])
#define v19 (amounts[1])
#define v20 (amounts[2])
#define v21 (amounts[3])
#define v22 (amounts[4])
  _BYTE v23[16]; // [esp+44h] [ebp-24h] BYREF
  int v24; // [esp+54h] [ebp-14h]
  int v25; // [esp+58h] [ebp-10h] BYREF
  int v26; // [esp+5Ch] [ebp-Ch]
  int v27; // [esp+60h] [ebp-8h]
  char v28; // [esp+64h] [ebp-4h]

  v28 = a3;
  v26 = -1;
  v3 = byte_178A64;
  SetDiplomacyScreenHelp_1FD06(615);
  v4 = 0;
  do
  {
    v23[(int16_t)v4] = 1;
    v5 = 50 * (int16_t)v4++;
    byte_19A744[v5] = v3;
  }
  while ( (int16_t)v4 < 15 );
  v6 = (uint32_t)players_197F98[a1].bc;
  if ( v6 > 32000 )
    v6 = 32000;
  v7 = 20 * (v6 / 20);
  if ( (int16_t)v7 >= 100 )
  {
    v18 = 20 * ((int16_t)v7 / 5 / 20);
    v19 = 20 * ((int16_t)(2 * (int16_t)v7 / 5u) / 20);
    v20 = 20 * ((int16_t)(3 * (int16_t)v7 / 5u) / 20);
    v21 = 20 * ((int16_t)(4 * (int16_t)v7 / 5u) / 20);
    v27 = 5;
    v22 = 20 * ((int16_t)v7 / 20);
  }
  else
  {
    v18 = 20;
    v19 = 40;
    v20 = 60;
    v21 = 80;
    v22 = 100;
    v27 = (int16_t)v7 / 20;
  }
  /* wave 183: the counter came from WORD2 of the sprintf result (edx in the
     original) - always 0 on x64, the loop never ended */
  for ( i = 0; i < (int16_t)v27; ++i )
  {
    v9 = i;
    sprintf(&byte_19A744[50 * i], "  %d BC", amounts[i]);
    if ( amounts[v9] > (uint32_t)players_197F98[a1].bc )
      v23[v9] = 0;
  }
  LoadLbxMessage_249F9(aJimtextLbx_0, 46, &byte_19A744[50 * (int16_t)v27], 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 8, v17, 40);
  v25 = 0;
  v11 = RunListMenu_11C4C1(10, 118, 245, (int)v17, byte_19A744, 50, (int16_t *)&v25, (int)v23, 17, 0, 0, 0, 0);
  if ( (int16_t)v11 > -1 && (int16_t)v11 < (int16_t)v27 )
  {
    v12 = 2 * (int16_t)v11;
    LOWORD(v11) = *(int16_t *)((char *)&v18 + v12);
    v26 = v11;
    if ( v28 == 1 )
    {
      v13 = (uint8_t*)players_197F98;
      players_197F98[a1].bc -= (int16_t)v26;
      v24 = a2;
      v14 = 3753 * a2;
      *(_DWORD *)(v13 + v14 + 50) += *(int16_t *)((char *)&v18 + v12);
      word_19AA36 = -1;
      if ( *(_BYTE *)(v13 + v14 + 40) == 100 )
      {
        sub_1B724(a1, v24, *(int16_t *)((char *)&v18 + v12), 1, (int16_t *)a1);
      }
      else
      {
        sub_53723(a1, v24, 1, *(int16_t *)((char *)&v18 + v12), &diplomacyMessageId_19AA40);
        if ( *(int16_t *)((char *)&v18 + v12) >= 5 * (stardate_192FD8 - 35000) )
          sub_276E6(v24, a1, 1);
      }
    }
  }
  return v26;   /* wave 181: tail loc_1C7E0 `mov     eax, [ebp+var_C]` */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 178A64: using guessed type char byte_178A64;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


#undef v18
#undef v19
#undef v20
#undef v21
#undef v22

//----- (0001D565) --------------------------------------------------------
/* wave 183: register arguments eax = message, edx = player, ebx = other race,
   ecx = output text (callers 16FB0, 17C32 pass nothing on the stack). Hex-Rays
   saw the `sub ebp, 1514h` frame slots as 28 stack arguments and STACK[]:
   arg_5C/60/64/68 = ecx/ebx/edx/eax, arg_6C = LBX record (5204 B),
   arg_14C0 = name / scratch text (52 B), arg_14F4 = record text pointer,
   arg_14F8 = 3753 * race, arg_14FC = output length, arg_1500 = record index */
int16_t FormatDiplomacyMessage_1D565(int msg, int player, int other, char *out)
{
  char *a24 = out;                        /* arg_5C (ecx) */
  int a25 = (uint8_t)other;               /* arg_60 (ebx, movzx diplomacyPartner_19AA66) */
  int a26 = (int16_t)player;              /* arg_64 (edx) */
  int a27 = (int16_t)msg;                 /* arg_68 (eax) */
  uint8_t a28buf[0x1454];                 /* arg_6C */
#define a28 (*(int *)a28buf)
  char tmp52[0x34];                       /* arg_14C0 */
  uintptr_t rec_text;                     /* arg_14F4 */
  int race3753;                           /* arg_14F8 */
  int outlen;                             /* arg_14FC */
  int rec_idx;                            /* arg_1500 */
  _BYTE *v28 = (_BYTE *)out; // ecx
  char v29; // al
  char *v30; // esi
  char *v31; // esi
  int16_t v32; // ax
  int v33; // eax
  _BYTE *v34; // esi
  int v35; // eax
  char *v36; // edi
  char *v37; // esi
  int v38; // eax
  int v39; // eax
  int v40; // edx
  int v41; // eax
  char *v42; // eax
  int v43; // eax
  int v44; // eax
  char *v45; // edi
  char *v46; // esi
  char *v47; // edi
  char *v48; // edi
  uint8_t v49; // al
  int v50; // edx
  int v51; // ebx
  int v52; // eax
  int v53; // edx
  int v54; // eax
  int v55; // eax
  char *v56; // edi
  int v57; // esi
  char v58; // al
  char *v59; // edi
  int16_t result; // ax
  char *v61; // [esp-14h] [ebp-14ACh]

  outlen = 0;
  *v28 = 0;
  v29 = language_199CAE;
  memcpy(tmp52, aDiplomseLbx, 13);   /* 1D57F lea edi, arg_14C0 / movsd x3 / movsb */
  switch ( v29 )
  {
    case 1:
      v30 = aDiplomsgLbx;
      goto LABEL_7;
    case 2:
      v30 = aDiplomsfLbx;
      goto LABEL_7;
    case 3:
      v30 = aDiplomssLbx;
      goto LABEL_7;
    case 4:
      v30 = aDiplomsiLbx;
      goto LABEL_7;
    case 5:
      v30 = aDiplomspLbx;
LABEL_7:
      memcpy(tmp52, v30, 13);
      break;
    default:
      break;
  }
  v32 = a27;
  if ( a27 == 20
    || a27 == 22
    || a27 == 29
    || a27 == 31
    || a27 == 40
    || a27 == 42
    || a27 == 49
    || a27 == 51
    || a27 == 58
    || a27 == 60
    || a27 == 72
    || a27 == 74
    || a27 == 143
    || a27 == 145
    || a27 == 106 )
  {
    v32 = a27 - 1;
  }
  LbxLoadRecordsTo_126C91((int)(intptr_t)tmp52, v32, (int)(intptr_t)a28buf, 0, 1u, 5202);
  v33 = 200 * (int16_t)(Random_1247A0(BYTE1(a28)) - 1);
  rec_idx = 0;
  rec_text = (uintptr_t)a28buf + v33 + 2;
  while ( 1 )
  {
    v34 = (_BYTE *)(rec_text + (int16_t)rec_idx);
    if ( !*v34 )
      break;
    switch ( *v34 )
    {
      case 0x80:
        a24[(int16_t)outlen] = 0;
        v35 = a26;
        goto LABEL_28;
      case 0x81:
        a24[(int16_t)outlen] = 0;
        v38 = a26;
        goto LABEL_30;
      case 0x82:
        a24[(int16_t)outlen] = 0;
        v38 = a25;
        goto LABEL_30;
      case 0x83:
        a24[(int16_t)outlen] = 0;
        v35 = a25;
        goto LABEL_28;
      case 0x84:
        a24[(int16_t)outlen] = 0;
        v41 = a26;
        goto LABEL_34;
      case 0x85:
        a24[(int16_t)outlen] = 0;
        v41 = a25;
LABEL_34:
        v36 = a24;
        v42 = sub_1DE17((_BYTE *)((uint8_t*)players_197F98 + 3753 * v41 + 21));
        goto LABEL_35;
      case 0x86:
        a24[(int16_t)outlen] = 0;
        v43 = *(int16_t *)(3753 * a25 + (uint8_t*)players_197F98 + 2 * a26 + 1663);
        goto LABEL_38;
      case 0x87:
        a24[(int16_t)outlen] = 0;
        v38 = *(char *)(3753 * a25 + (uint8_t*)players_197F98 + a26 + 1927);
LABEL_30:
        v39 = 3753 * v38;
        v40 = (uint8_t*)players_197F98;
        goto LABEL_89;
      case 0x88:
        a24[(int16_t)outlen] = 0;
        v40 = 3753 * *(char *)((uint8_t*)players_197F98 + 3753 * a25 + a26 + 1927);
        v39 = (uint8_t*)players_197F98;
        goto LABEL_89;
      case 0x89:
        a24[(int16_t)outlen] = 0;
        v36 = a24;
        v42 = GetTechNameWithLevel_10F7A1(*(uint8_t *)(a26 + 3753 * a25 + (uint8_t*)players_197F98 + 1967), a25);
LABEL_35:
        v37 = v42;
        goto LABEL_90;
      case 0x8A:
        a24[(int16_t)outlen] = 0;
        if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a25 + a26 + 1575) == 1
          || *(_BYTE *)(3753 * a25 + (uint8_t*)players_197F98 + a26 + 1575) == 2 )
        {
          v44 = *(char *)(a26 + (uint8_t*)players_197F98 + 3753 * a25 + 1575);
          goto LABEL_45;
        }
        if ( *(_BYTE *)(3753 * a25 + (uint8_t*)players_197F98 + a26 + 1583) )
        {
          v45 = a24;
          v46 = (char *)dword_19A2C4;
          goto LABEL_46;
        }
        if ( !*(_BYTE *)(a26 + (uint8_t*)players_197F98 + 3753 * a25 + 1591) )
          goto LABEL_49;
        v45 = a24;
        v46 = (char *)dword_19A2B8;
        goto LABEL_46;
      case 0x8B:
        a24[(int16_t)outlen] = 0;
        v35 = *(char *)(3753 * a25 + (uint8_t*)players_197F98 + a26 + 1927);
LABEL_28:
        v36 = a24;
        v37 = (char *)((uint8_t*)players_197F98 + 3753 * v35 + 1);
        goto LABEL_90;
      case 0x8C:
        a24[(int16_t)outlen] = 0;
        switch ( *(_BYTE *)(3753 * a25 + (uint8_t*)players_197F98 + a26 + 1767) )
        {
          case 1:
            v50 = 75;
            goto LABEL_64;
          case 2:
            v50 = 76;
            goto LABEL_64;
          case 3:
            v50 = 77;
            goto LABEL_64;
          case 4:
            v50 = 78;
LABEL_64:
            v46 = tmp52;
            v45 = a24;
            LoadLbxMessage_249F9(aJimtext2Lbx, v50, tmp52, 40);
            break;
          default:
            v46 = aFwee;
            v45 = a24;
            break;
        }
        goto LABEL_46;
      case 0x8D:
        a24[(int16_t)outlen] = 0;
        v36 = a24;
        v37 = TECHNAME_AT(19 * *(int16_t *)(3753 * a25 + (uint8_t*)players_197F98 + 2 * a26 + 1647));
        goto LABEL_90;
      case 0x8E:
        a24[(int16_t)outlen] = 0;
        if ( language_199CAE )
          sprintf(tmp52, "%d,%d", stardate_192FD8 / 10, stardate_192FD8 % 10);
        else
          sprintf(tmp52, "%d.%d", stardate_192FD8 / 10, stardate_192FD8 % 10);
        v37 = tmp52;
        v36 = a24;
        goto LABEL_90;
      case 0x8F:
        v48 = a24;
        a24[(int16_t)outlen] = 0;
        goto LABEL_93;
      case 0x90:
      case 0x95:
        a24[(int16_t)outlen] = 0;
        v51 = 3753 * a25 + (uint8_t*)players_197F98;
        race3753 = 3753 * a25;
        v52 = v51 + a26;
        if ( *(_BYTE *)(v52 + 1887) )
        {
          strcpy(tmp52, (char *)dword_19A2CC);
          if ( *(_BYTE *)(a26 + race3753 + (uint8_t*)players_197F98 + 1887) == 1 )
            v53 = 5;
          else
            v53 = 10;
          DecodeMsgNum_24E08(tmp52, v53, 40);
          goto LABEL_80;
        }
        if ( *(_BYTE *)(v52 + 1895) )
        {
          v45 = a24;
          v46 = GetTechNameWithLevel_10F7A1(*(uint8_t *)(v52 + 1895), a25);
        }
        else
        {
          v54 = v51 + 2 * a26;
          if ( *(_WORD *)(v54 + 1911) )
          {
            sprintf(tmp52, "%d BC", *(int16_t *)(v54 + 1911));
LABEL_80:
            v46 = tmp52;
            v45 = a24;
            goto LABEL_46;
          }
          if ( *(int16_t *)(v54 + 1975) == -1 )
            goto LABEL_49;
          LoadLbxMessage_249F9(aJimtext2Lbx, 58, tmp52, 50);
          v45 = a24;
          v46 = tmp52;
          DecodeMsgStar_24E27(tmp52, *(int16_t *)(v54 + 1975), 50);
        }
LABEL_46:
        v47 = (char *)(v45 - 1);
        do
          ++v47;
        while ( *v47 );
        strcpy(v47, v46);
LABEL_49:
        v48 = a24;
LABEL_93:
        outlen = strlen(v48);
LABEL_97:
        ++rec_idx;
        break;
      case 0x91:
        a24[(int16_t)outlen] = 0;
        v40 = (uint8_t*)players_197F98;
        v55 = *(char *)((uint8_t*)players_197F98 + 3753 * a25 + a26 + 1927);
        goto LABEL_88;
      case 0x92:
        a24[(int16_t)outlen] = 0;
        v49 = *(_BYTE *)((uint8_t*)players_197F98 + 3753 * a25 + a26 + 1759);
        if ( v49 < 7u )
          goto LABEL_60;
        if ( v49 <= 7u )
        {
          v45 = a24;
          v46 = (char *)dword_19A2C4;
        }
        else if ( v49 == 8 )
        {
          v45 = a24;
          v46 = (char *)dword_19A2B8;
        }
        else
        {
LABEL_60:
          v44 = *(char *)(a26 + (uint8_t*)players_197F98 + 3753 * a25 + 1759);
LABEL_45:
          v45 = a24;
          v46 = (char *)dword_199150[v44];
        }
        goto LABEL_46;
      case 0x93:
        a24[(int16_t)outlen] = 0;
        v43 = *(int16_t *)(3753 * a25 + (uint8_t*)players_197F98 + 2 * a26 + 1663);
LABEL_38:
        v36 = a24;
        v37 = (char *)(113 * v43 + (uint8_t*)stars_19306C);
        goto LABEL_90;
      case 0x94:
        a24[(int16_t)outlen] = 0;
        v40 = (uint8_t*)players_197F98;
        v55 = *(char *)((uint8_t*)players_197F98 + 3753 * a25 + a26 + 2038);
LABEL_88:
        v39 = 3753 * v55;
LABEL_89:
        v36 = a24;
        v37 = (char *)(v40 + v39 + 21);
LABEL_90:
        v61 = v36;
        v56 = (char *)(v36 - 1);
        do
          ++v56;
        while ( *v56 );
        strcpy(v56, v37);
        v48 = v61;
        goto LABEL_93;
      default:
        v57 = (int16_t)outlen;
        v58 = *(_BYTE *)(rec_text + (int16_t)rec_idx);
        ++outlen;
        a24[v57] = v58;
        goto LABEL_97;
    }
  }
  a24[(int16_t)outlen] = 0;
  if ( a27 == 20
    || a27 == 22
    || a27 == 29
    || a27 == 31
    || a27 == 40
    || a27 == 42
    || a27 == 49
    || a27 == 51
    || a27 == 58
    || a27 == 60
    || a27 == 72
    || a27 == 74
    || a27 == 143
    || a27 == 145 )
  {
    v59 = (char *)(a24 - 1);
    do
      ++v59;
    while ( *v59 );
    strcpy(v59, (char *)dword_19A2C0);
  }
  if ( (_BYTE)a28 )
    result = word_19AA3C;
  else
    result = word_19AA46;
  if ( result != word_19AA44 )
    word_19AA44 = result;
  return result;
}
#undef a28

// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 192FD8: using guessed type int stardate_192FD8;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199150: using guessed type int dword_199150[];
// 199CAE: using guessed type char language_199CAE;
// 19A2B8: using guessed type int dword_19A2B8;
// 19A2C0: using guessed type int dword_19A2C0;
// 19A2C4: using guessed type int dword_19A2C4;
// 19A2CC: using guessed type int dword_19A2CC;
// 19AA3C: using guessed type int16_t word_19AA3C;
// 19AA44: using guessed type int16_t word_19AA44;
// 19AA46: using guessed type int16_t word_19AA46;


//----- (0001DE17) --------------------------------------------------------
char *sub_1DE17(_BYTE *a1)
{
  if ( language_199CAE )
    return &byte_178A64;
  if ( *a1 == 65
    || *a1 == 97
    || *a1 == 69
    || *a1 == 101
    || *a1 == 73
    || *a1 == 105
    || *a1 == 79
    || *a1 == 111
    || *a1 == 85
    || *a1 == 117 )
  {
    return aAn;
  }
  return (char *)aAcg;
}
// 178A64: using guessed type char byte_178A64;
// 178B20: using guessed type wchar_t aAcg[4];
// 199CAE: using guessed type char language_199CAE;


//----- (0001DEF8) --------------------------------------------------------
void NetDiplomacyScreen_1DEF8(int16_t *a1)
{
  int v1; // ecx
  unsigned int v2; // ebx
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // edx
  int16_t v9; // dx
  char *v10; // esi
  char *v11; // edi
  int v12; // eax
  int v13; // eax
  int v14; // eax
  _BOOL1 v15; // zf
  int16_t v16; // si
  int v17; // eax
  int16_t v18; // ax
  int v19; // eax
  int v20; // edx
  int v21; // eax
  char *v22; // eax
  int16_t v23; // ax
  type_player *v24; // edx
  int16_t v25; // dx
  int16_t v26; // ax
  int16_t v27; // si
  int v28; // eax
  int v29; // eax
  int16_t v30; // ax
  type_player *v31; // edx
  int16_t *v32; // [esp-4h] [ebp-5FCh]
  int v33[15]; // [esp+0h] [ebp-5F8h] BYREF
  hr_int128_t v34; // [esp+3Ch] [ebp-5BCh]
  int64_t v35; // [esp+4Ch] [ebp-5ACh]
  int64_t v36; // [esp+54h] [ebp-5A4h]
  int64_t v37; // [esp+5Ch] [ebp-59Ch]
  int v38; // [esp+64h] [ebp-594h]
  int v39; // [esp+68h] [ebp-590h]
  int v40; // [esp+6Ch] [ebp-58Ch]
  int64_t v41; // [esp+70h] [ebp-588h]
  _BYTE v42[400]; // [esp+350h] [ebp-2A8h] BYREF
  char v43[212]; // [esp+4E0h] [ebp-118h] BYREF
  char v44[40]; // [esp+5B4h] [ebp-44h] BYREF
  _BYTE v45[16]; // [esp+5DCh] [ebp-1Ch] BYREF
  int16_t v46; // [esp+5ECh] [ebp-Ch] BYREF
  int v47; // [esp+5F0h] [ebp-8h] BYREF
  int v48; // [esp+5F4h] [ebp-4h]

  byte_19AA69 = 0;
  word_19AA5A = 10;
  word_19AA58 = 141;
  word_19AA56 = 300;
  word_19AA5C = 50;
  word_19AA36 = 0;
  byte_19A4EC = byte_178A64;
  diplomacyText_19A64A = byte_178A64;
  diplomacyMessageId_19AA40 = 0;
  if ( (uint8_t)byte_19AA67 == currentPlayer_19999C )
  {
    ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA68);
    byte_19A190 = byte_19AA68;
    v1 = 8;
    byte_19A191 = byte_19AA67;
    v2 = (unsigned int)&byte_19A190;
    word_19A194 = 1012;
    v3 = (int16_t)players_197F98[(uint8_t)byte_19AA68].networkPlayerId;
    word_19A196 = -1;
    v4 = NetSendMessage_F6816(v3, 2000, (int)&byte_19A190, 8u);
    ServiceAudioTick_FE8BE(v4, 2000, (int)&byte_19A190, a1);
    do
      sub_1F12F(8, (int)&byte_19A190, a1);
    while ( !word_19AA52 );
  }
  else
  {
    ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA67);
    byte_19A190 = byte_19AA67;
    v1 = 8;
    byte_19A191 = byte_19AA68;
    v2 = (unsigned int)&byte_19A190;
    word_19A194 = 1012;
    v5 = (int16_t)players_197F98[(uint8_t)byte_19AA67].networkPlayerId;
    word_19A196 = -1;
    v6 = NetSendMessage_F6816(v5, 2000, (int)&byte_19A190, 8u);
    ServiceAudioTick_FE8BE(v6, 2000, (int)&byte_19A190, a1);
    do
      sub_1F12F(8, (int)&byte_19A190, a1);
    while ( !word_19AA52 );
  }
  v48 = 0;
  word_19AA36 = 0;
  diplomacyText_19A64A = byte_178A64;
  diplomacyMessageId_19AA40 = 0;
  if ( (uint8_t)byte_19AA67 != currentPlayer_19999C )
    ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA67);
  sub_117174(1);
  while ( !(_WORD)v48 && !word_19AA48 )
  {
    AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
    if ( (uint8_t)byte_19AA67 == currentPlayer_19999C )
    {
      byte_19AA69 = 0;
      if ( (uint8_t)players_197F98[(uint8_t)byte_19AA67].traits[19] == 1
        || (uint8_t)players_197F98[(uint8_t)byte_19AA68].traits[19] == 1 )
      {
        v2 = 1;
        sub_17227((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, 1, a1);
      }
      else
      {
        v7 = 0;
        do
        {
          v8 = (int16_t)v7++;
          v45[v8] = 1;
        }
        while ( (int16_t)v7 < 11 );
        sub_17847((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, v45);
        v9 = 0;
        do
        {
          v10 = (char *)dword_19A26C[v9];
          v11 = &byte_19A744[50 * v9++];
          v32 = (int16_t *)v11;
          strcpy(v11, v10);
          a1 = v32;
        }
        while ( v9 < 11 );
        SetFontStyle_120BB5(4, (int)&unk_180DCC);
        SetFontColors2_120EB9((int)&unk_180DD4);
        SetFontColors3_120F07((int)&unk_180DDC);
        SetFontLineSpacing_120E24(4);
        SetDiplomacyListHelp_1FC13(11, (int)&unk_180DF6);
        v2 = 245;
        v1 = dword_19A2D4;
        v47 = 0;
        switch ( (uint16_t)RunListMenu_11C4C1(
                                     10,
                                     118,
                                     245,
                                     dword_19A2D4,
                                     byte_19A744,
                                     50,
                                     (int16_t *)&v47,
                                     (int)v45,
                                     17,
                                     0,
                                     0,
                                     0,
                                     0) )
        {
          case 0xFFFF:
          case 9u:
            byte_19A190 = byte_19AA67;
            byte_19A191 = byte_19AA68;
            v48 = 1;
            word_19A194 = 130;
            v1 = 8;
            v2 = (unsigned int)&byte_19A190;
            v12 = (int16_t)players_197F98[(uint8_t)byte_19AA68].networkPlayerId;
            word_19A196 = -1;
            v13 = NetSendMessage_F6816(v12, 2000, (int)&byte_19A190, 8u);
            ServiceAudioTick_FE8BE(v13, 2000, (int)&byte_19A190, a1);
            break;
          case 0u:
            diplomacyText_19A64A = byte_178A64;
            ProposeTreatyMenu_17D5B((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            byte_19AA69 = 0;
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            break;
          case 1u:
            diplomacyText_19A64A = byte_178A64;
            BreakTreatyMenu_180D4((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            word_19AA36 = 0;
            diplomacyMessageId_19AA40 = 0;
            diplomacyText_19A64A = byte_178A64;
            break;
          case 2u:
            diplomacyText_19A64A = byte_178A64;
            sub_18B79((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            break;
          case 3u:
            diplomacyText_19A64A = byte_178A64;
            sub_194C5((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            break;
          case 4u:
            diplomacyText_19A64A = byte_178A64;
            ChooseTechTrade_1CB4D((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            break;
          case 5u:
            if ( (uint16_t)ConfirmDeclareWar_179F4((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, a1) == 1 )
              DiplomacyWaitForClick_19919(a1);
            break;
          case 6u:
            v14 = ConfirmSurrender_1D0F8((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, a1);   /* 1E352 */
            if ( (_WORD)v14 == 1 )
              v48 = v14;
            break;
          case 7u:
            sub_200C3((int16_t *)(uint8_t)byte_19AA68, (uint8_t)byte_19AA67, 245, v1);
            if ( word_19AA48 == 1 )
              v48 = 1;
            break;
          case 8u:
            sub_1ED17(a1);
            ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA67);
            break;
          default:
            break;
        }
      }
      ClearFields_11C2F0();
    }
    else
    {
      if ( !byte_19AA69 )
        ClearFields_11C2F0();
      if ( word_19AA48 == 1 )
        v48 = 1;
      if ( diplomacyMessageId_19AA40 == word_19AA36 || diplomacyMessageId_19AA40 == 128 )
      {
        sub_1EDE9((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, v1, v2, a1);
      }
      else
      {
        v1 = 14;
        a1 = &word_1DE96;
        byte_19AA69 = 0;
        do
        {
          if ( !v1 )
            break;
          v15 = *a1++ == diplomacyMessageId_19AA40;
          --v1;
        }
        while ( !v15 );
        switch ( v1 )
        {
          case 0:
            continue;
          case 1:
            if ( !word_19AA48 )
              DiplomacyWaitForClick_19919(a1);
            v48 = 1;
            continue;
          case 2:
            diplomacyMessageId_19AA40 = word_19A196;
            word_19AA4E = word_19A192;
            v16 = AskAcceptCounterOffer_1B1A7((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, word_19A192);
            word_19AA36 = diplomacyMessageId_19AA40;
            byte_19A190 = byte_19AA67;
            byte_19A191 = byte_19AA68;
            word_19A194 = diplomacyMessageId_19AA40;
            v1 = 8;
            a1 = (int16_t *)(uint8_t*)players_197F98;
            v2 = (unsigned int)&byte_19A190;
            word_19A196 = v16;
            v17 = NetSendMessage_F6816(
                    (int16_t)players_197F98[(uint8_t)byte_19AA67].networkPlayerId,
                    2000,
                    (int)&byte_19A190,
                    8u);
            ServiceAudioTick_FE8BE(v17, 2000, (int)&byte_19A190, a1);
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            if ( (uint16_t)v16 < 2u )
              goto LABEL_87;
            if ( v16 == 3 )
              sub_1F17D();
            continue;
          case 3:
            diplomacyMessageId_19AA40 = word_19A196;
            sub_1883A((uint8_t)byte_19AA67, word_19A192);
            if ( (uint16_t)word_19A192 < 7u )
            {
              if ( word_19A192 && (uint16_t)word_19A192 <= 2u )
                BreakTreaty_5138E((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            }
            else if ( (uint16_t)word_19A192 <= 7u )
            {
              CancelTradeTreaty_519AC((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            }
            else if ( (uint16_t)word_19A192 <= 8u )
            {
              CancelResearchTreaty_5175B((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            }
            else if ( (uint16_t)word_19A192 <= 0xAu )
            {
              CancelTribute_51C02((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            }
            goto LABEL_56;
          case 4:
            FormatDeclaredWarMessage_18596((int16_t)((uint8_t)byte_19AA67));
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            DeclareWar_51078((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
            continue;
          case 5:
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            v48 = 1;
            FormatSurrenderedMessage_18560((uint8_t)byte_19AA67);
            DiplomacyWaitForClick_19919(a1);
            continue;
          case 6:
            diplomacyMessageId_19AA40 = 0;
            v2 = word_19A196;
            word_19AA36 = 0;
            FormatGiftMessage_185BD((uint8_t)byte_19AA67, word_19A192, word_19A196);
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            switch ( word_19A192 )
            {
              case 1:
                v31 = players_197F98;
                v2 = word_19A196;
                players_197F98[(uint8_t)byte_19AA67].bc -= word_19A196;
                *(_DWORD *)(((int)(intptr_t)v31) + 3753 * (uint8_t)byte_19AA68 + 50) += word_19A196;
                break;
              case 2:
                v2 = word_19A196;
                sub_52049((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, word_19A196);
                break;
              case 3:
                v2 = (uint8_t*)players_197F98;
                GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * (uint8_t)byte_19AA68, word_19A196, (int)a1);
                break;
              case 4:
                v2 = (uint8_t)byte_19AA68;
                if ( CanGiveStarSystem_E4A09(word_19A196, (uint8_t)byte_19AA67, (uint8_t)byte_19AA68) == 1 )
                {
                  v2 = (uint8_t)byte_19AA68;
                  sub_E4AB3(word_19A196, (uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
                }
                break;
              default:
                continue;
            }
            continue;
          case 7:
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            FormatDemandMessage_186D3((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, word_19A192, word_19A196);
            v26 = AskAcceptDemand_1B3B5((uint8_t)byte_19AA68, (uint8_t)byte_19AA67, word_19A192, word_19A196);
            diplomacyMessageId_19AA40 = 168;
            v27 = v26;
            if ( v26 == 1 )
            {
              sub_1B487((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, word_19A196, word_19A192, (int)a1);
              diplomacyMessageId_19AA40 = 169;
            }
            word_19AA36 = diplomacyMessageId_19AA40;
            byte_19A190 = byte_19AA67;
            byte_19A191 = byte_19AA68;
            word_19A194 = diplomacyMessageId_19AA40;
            v1 = 8;
            v2 = (unsigned int)&byte_19A190;
            v28 = (int16_t)players_197F98[(uint8_t)byte_19AA67].networkPlayerId;
            word_19A196 = v27;
            goto LABEL_86;
          case 8:
            diplomacyMessageId_19AA40 = word_19AA36;
            if ( (int16_t)ChooseSystemOffer_1A1FD(word_19A192, (uint8_t)byte_19AA67, (uint8_t)byte_19AA68, 0) == -1 )
            {
              ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA67);
              v18 = 0;
            }
            else
            {
              if ( CanGiveStarSystem_E4A09(word_19A192, (uint8_t)byte_19AA67, (uint8_t)byte_19AA68) == 1 )
                sub_E4AB3(word_19A192, (uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
              sub_1F17D();
              v18 = 1;
            }
            word_19A196 = v18;
            v19 = 3753 * (uint8_t)byte_19AA67;
            byte_19A190 = byte_19AA67;
            byte_19A191 = byte_19AA68;
            word_19A194 = diplomacyMessageId_19AA40;
            goto LABEL_54;
          case 9:
            diplomacyMessageId_19AA40 = word_19AA36;
            v22 = GetTechNameWithLevel_10F7A1(word_19A192, (uint8_t)byte_19AA67);
            sprintf(v42, "  %s", v22);
            LoadLbxMessage_249F9(aJimtext2Lbx, 9, v44, 40);
            if ( (int16_t)DiplomacyChoiceList_19DE8(1, (int)v42, 1, (int)v44) == -1 )
            {
              ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA67);
              v23 = 0;
            }
            else
            {
              GivePlayerTech_E4204(3753 * (uint8_t)byte_19AA68 + (uint8_t*)players_197F98, word_19A192, (int)a1);
              sub_1F17D();
              v23 = 1;
            }
            byte_19A190 = byte_19AA67;
            byte_19A191 = byte_19AA68;
            word_19A194 = diplomacyMessageId_19AA40;
            v20 = 3753 * (uint8_t)byte_19AA67;
            word_19A196 = v23;
            v19 = (uint8_t*)players_197F98;
            goto LABEL_55;
          case 10:
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            FormatTechRequestMessage_18AE2((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, word_19A192);
            word_19AA4A = word_19A192;
            LoadLbxMessage_249F9(aJimtext2Lbx, 4, v44, 40);
            GetTradeableTechs_27094((uint8_t)byte_19AA68, (uint8_t)byte_19AA67, 0, 0xC343CB00, v43, v33, &v46, 1);
            v30 = DiplomacyPagedList_19F26((uint8_t)byte_19AA68, (uint8_t)byte_19AA67, (int)v44, v43, v46, 0);   /* wave 183: 1E5E0 */
            byte_19A190 = byte_19AA67;
            byte_19A191 = byte_19AA68;
            word_19A194 = diplomacyMessageId_19AA40;
            if ( v30 >= 0 )
              v30 = (uint8_t)v43[v30];
            word_19A196 = v30;
            v1 = 8;
            v2 = (unsigned int)&byte_19A190;
            v28 = (int16_t)players_197F98[(uint8_t)byte_19AA67].networkPlayerId;
LABEL_86:
            v29 = NetSendMessage_F6816(v28, 2000, (int)&byte_19A190, 8u);
            ServiceAudioTick_FE8BE(v29, 2000, (int)&byte_19A190, a1);
LABEL_87:
            ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA67);
            continue;
          case 11:
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            if ( word_19A192 == -1 )
            {
              FormatExchangeRefusedMessage_18B3E();
            }
            else
            {
              GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * (uint8_t)byte_19AA67, word_19AA4A, (int)a1);
              v2 = (uint8_t*)players_197F98;
              GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * (uint8_t)byte_19AA68, word_19A196, (int)a1);
              FormatExchangeAgreedMessage_18B27();
            }
            goto LABEL_56;
          case 12:
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            sprintf(&diplomacyText_19A64A, &byte_178A64);
            continue;
          case 13:
            diplomacyMessageId_19AA40 = word_19AA36;
            sprintf(v42, "  %d BC", word_19A192);
            LoadLbxMessage_249F9(aJimtext2Lbx, 9, v44, 40);
            if ( (int16_t)DiplomacyChoiceList_19DE8(1, (int)v42, 1, (int)v44) == -1 )
            {
              ShowWaitingForPlayer_1F34B((uint8_t)byte_19AA67);
              v25 = 0;
            }
            else
            {
              v24 = players_197F98;
              players_197F98[(uint8_t)byte_19AA67].bc -= word_19A192;
              *(_DWORD *)(((int)(intptr_t)v24) + 3753 * (uint8_t)byte_19AA68 + 50) += word_19A192;
              sub_1F17D();
              v25 = 1;
            }
            byte_19A190 = byte_19AA67;
            byte_19A191 = byte_19AA68;
            word_19A194 = diplomacyMessageId_19AA40;
            v19 = 3753 * (uint8_t)byte_19AA67;
            word_19A196 = v25;
LABEL_54:
            v20 = (uint8_t*)players_197F98;
LABEL_55:
            v1 = 8;
            v2 = (unsigned int)&byte_19A190;
            v21 = NetSendMessage_F6816(*(int16_t *)(v20 + v19 + 43), 2000, (int)&byte_19A190, 8u);
            ServiceAudioTick_FE8BE(v21, 2000, (int)&byte_19A190, a1);
LABEL_56:
            diplomacyMessageId_19AA40 = 0;
            word_19AA36 = 0;
            break;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x17204 je epilog funkce */
}
// 1DE96: using guessed type int16_t word_1DE96;
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 178A64: using guessed type char byte_178A64;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19A26C: using guessed type int dword_19A26C[];
// 19A2D4: using guessed type int dword_19A2D4;
// 19A4EC: using guessed type char byte_19A4EC;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA4A: using guessed type int16_t word_19AA4A;
// 19AA4E: using guessed type int16_t word_19AA4E;
// 19AA52: using guessed type int16_t word_19AA52;
// 19AA56: using guessed type int16_t word_19AA56;
// 19AA58: using guessed type int16_t word_19AA58;
// 19AA5A: using guessed type int16_t word_19AA5A;
// 19AA5C: using guessed type int16_t word_19AA5C;
// 19AA67: using guessed type char byte_19AA67;
// 19AA68: using guessed type char byte_19AA68;
// 19AA69: using guessed type char byte_19AA69;


//----- (0001ED17) --------------------------------------------------------
void sub_1ED17(int16_t *a1)
{
  char v1; // al
  int v2; // eax
  int v3; // eax

  v1 = byte_19AA67;
  byte_19AA67 = byte_19AA68;
  byte_19AA68 = v1;
  byte_19A190 = byte_19AA67;
  byte_19A191 = v1;
  word_19AA36 = -1;
  word_19A194 = 1011;
  v2 = (int16_t)players_197F98[(uint8_t)byte_19AA67].networkPlayerId;
  word_19A196 = -1;
  v3 = NetSendMessage_F6816(v2, 2000, (int)&byte_19A190, 8u);
  ServiceAudioTick_FE8BE(v3, 2000, (int)&byte_19A190, a1);
  diplomacyMessageId_19AA40 = 0;
  word_19AA36 = 0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA67: using guessed type char byte_19AA67;
// 19AA68: using guessed type char byte_19AA68;


//----- (0001ED9C) --------------------------------------------------------
void sub_1ED9C( int a1, int a2, int16_t *a3)
{
  int v3; // eax
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  byte_19A190 = a1;
  word_19A194 = 1012;
  byte_19A191 = a2;
  v3 = (int16_t)players_197F98[a1].networkPlayerId;
  word_19A196 = -1;
  v4 = NetSendMessage_F6816(v3, 2000, (int)&byte_19A190, 8u);
  ServiceAudioTick_FE8BE(v4, 2000, (int)&byte_19A190, a3);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;


//----- (0001EDE9) --------------------------------------------------------
void sub_1EDE9( int a1, int a2, int a3, unsigned int a4, int16_t *a5)
{
  int16_t v5; // si
  unsigned int v6; // edx
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_8 (word ptr): read as a word */
  AssignAutoFunction_1191CA((int)sub_1F0BC, 2);
  MarkTime_12C2A0();
  if ( byte_19AA69 )
    goto LABEL_6;
  word_19AA54 = -1000;
  ClearFields_11C2F0();
  SetDiplomacyScreenHelp_1FD06(694);
  a3 = 188;
  v5 = AddHiddenField_11438B(15, 139, 157, 162, &aAcg[1], 0);
  a4 = AddHiddenField_11438B(15, 165, 157, 188, &aAcg[2], 0);
  v6 = AddHotKey_114C72(&aAcg[3], 165);
  v7 = GetInput_1171AB(v6, v6, a4, 188);
  a5 = (int16_t *)v7;
  if ( (_WORD)v7 == (_WORD)a4 || (_WORD)v7 == (_WORD)v6 )
  {
    byte_19A190 = a1;
    byte_19A191 = a2;
    word_19A194 = 1006;
    a3 = 8;
    a4 = (unsigned int)&byte_19A190;
    v8 = (int16_t)players_197F98[a1].networkPlayerId;
    v6 = 2000;
    word_19A196 = -1;
    v9 = NetSendMessage_F6816(v8, 2000, (int)&byte_19A190, 8u);
    ServiceAudioTick_FE8BE(v9, 2000, (int)&byte_19A190, a5);
    word_19AA48 = 1;
  }
  if ( (_WORD)a5 == v5 )
  {
LABEL_6:
    v6 = a2;
    LOBYTE(v7) = sub_1EF5B(a1, a2, a4, a3);
  }
  v10 = sub_1F0BC(v7, v6, a4, a3);
  if ( byte_19AA69 == 1 )
  {
    v6 = word_19AA58;
    a4 = (int16_t)(word_19AA56 + word_19AA5A);
    LOBYTE(v10) = ShadeRect_1298DE(word_19AA5A, word_19AA58, a4, word_19AA5C + word_19AA58 - 1);
  }
  TogglePagesWithAudio_1077D(0, v6, a4, a5);
  ReleaseTime_12C2C6(2);
  AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
  return;   /* wave 184: 17F39 is the epilogue */
}
// 178B20: using guessed type wchar_t aAcg[4];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA54: using guessed type int16_t word_19AA54;
// 19AA56: using guessed type int16_t word_19AA56;
// 19AA58: using guessed type int16_t word_19AA58;
// 19AA5A: using guessed type int16_t word_19AA5A;
// 19AA5C: using guessed type int16_t word_19AA5C;
// 19AA69: using guessed type char byte_19AA69;


//----- (0001EF5B) --------------------------------------------------------
char sub_1EF5B( int a1, int a2, int a3, int a4)
{
  uint16_t v5; // ax
  int v6; // eax

  if ( byte_19AA69 )
  {
    if ( word_19AA48 == 1 )
      byte_19AA69 = 0;
    v5 = GetInput_1171AB(a1, a2, a1, a4);
    if ( word_19AA48 == 1 )
      byte_19AA69 = 0;
    if ( v5 == word_19AA54 || v5 == word_19AA50 )
    {
      ClearFields_11C2F0();
      byte_19AA69 = 0;
      strcpy((char *)byte_19A484, &byte_19A4EC);
      v6 = NetSendMessage_F6816((int16_t)players_197F98[a1].networkPlayerId, 2100, (int)byte_19A484, 0x64u);
      ServiceAudioTick_FE8BE(v6, 2100, (int)byte_19A484, byte_19A484);
      LOBYTE(v5) = byte_178A64;
      LOBYTE(byte_19A484[0]) = byte_178A64;
    }
  }
  else
  {
    SetDiplomacyScreenHelp_1FD06(694);
    ClearFields_11C2F0();
    byte_19AA69 = 1;
    SetFontStyleShadow_120CCB(4, (int)&unk_180DCC);
    byte_19A4EC = byte_178A64;
    byte_1B071C[0] = byte_178A64;
    word_19AA50 = AddHiddenField_11438B(0, 0, 639, 479, &byte_178A64, 0);
    v5 = (uint16_t)sub_115BEA(
                             word_19AA5A,
                             word_19AA58,
                             word_19AA56 - 20,
                             word_19AA5C,
                             (int)&byte_19A4EC,
                             80,
                             0,
                             0,
                             41,
                             0);
    word_1844CA = 1;
    dword_1844C6 = 0;
    byte_1B3E18 = 1;
    word_19AA54 = v5;
    HIWORD(dword_1844CE) = v5;
  }
  return v5;
}
// 178A64: using guessed type char byte_178A64;
// 1844C6: using guessed type int dword_1844C6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19A484: using guessed type int16_t byte_19A484[50];
// 19A4EC: using guessed type char byte_19A4EC;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA50: using guessed type int16_t word_19AA50;
// 19AA54: using guessed type int16_t word_19AA54;
// 19AA56: using guessed type int16_t word_19AA56;
// 19AA58: using guessed type int16_t word_19AA58;
// 19AA5A: using guessed type int16_t word_19AA5A;
// 19AA5C: using guessed type int16_t word_19AA5C;
// 19AA69: using guessed type char byte_19AA69;
// 1B3E18: using guessed type char byte_1B3E18;


//----- (0001F0BC) --------------------------------------------------------
int sub_1F0BC(int a1, int a2, int a3, int a4)
{
  int16_t v4; // dx
  int16_t v5; // ax
  int v6; // ebx

  DrawDiplomacyScreen_16F00(a1, a2, a3, a4);
  SetFontStyleShadow_120CCB(4, (int)&unk_180DCC);
  if ( byte_19AA69 )
  {
    v4 = 117;
    v5 = 10;
    v6 = dword_19A2B0;
  }
  else
  {
    Print_1212B3(10, 117, dword_19A2D8);
    Print_1212B3(10, 141, dword_19A288);
    v4 = 166;
    v5 = 18;
    v6 = dword_19A4E8;
  }
  return Print_1212B3(v5, v4, v6);
}
// 19A288: using guessed type int dword_19A288;
// 19A2B0: using guessed type int dword_19A2B0;
// 19A2D8: using guessed type int dword_19A2D8;
// 19A4E8: using guessed type int dword_19A4E8;
// 19AA69: using guessed type char byte_19AA69;


//----- (0001F12F) --------------------------------------------------------
int sub_1F12F(int a1, int a2, int16_t *a3)
{
  int v3 = 0; // eax
  int v4; // eax

  word_19AA36 = 0;
  diplomacyMessageId_19AA40 = 0;
  AssignAutoFunction_1191CA((int)sub_1F0BC, 2);
  MarkTime_12C2A0();
  LOWORD(v3) = ClearFields_11C2F0();
  v4 = DrawDiplomacyScreen_16F00(0, 2, a2, a1);
  TogglePagesWithAudio_1077D(v4, 2, a2, a3);
  ReleaseTime_12C2C6(2);
  return AssignAutoFunction_1191CA((int)DrawDiplomacyScreen_16F00, 2);
}
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (0001F17D) --------------------------------------------------------
char sub_1F17D()
{
  int16_t v0; // bx

  if ( (uint16_t)word_19AA4E < 3u )
  {
    if ( word_19AA4E )
    {
      if ( (uint16_t)word_19AA4E <= 1u )
        v0 = 1;
      else
        v0 = 2;
      sub_5232E((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, v0);
    }
  }
  else if ( (uint16_t)word_19AA4E <= 3u )
  {
    MakePeace_524FB((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
  }
  else if ( (uint16_t)word_19AA4E >= 7u )
  {
    if ( (uint16_t)word_19AA4E <= 7u )
    {
      SignTradeTreaty_5223F((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
    }
    else if ( word_19AA4E == 8 )
    {
      SignResearchTreaty_52150((uint8_t)byte_19AA67, (uint8_t)byte_19AA68);
    }
  }
  return sub_188E0((uint8_t)byte_19AA67, (uint8_t)byte_19AA68, word_19AA4E, 3);
}
// 19AA4E: using guessed type int16_t word_19AA4E;
// 19AA67: using guessed type char byte_19AA67;
// 19AA68: using guessed type char byte_19AA68;


//----- (0001F230) --------------------------------------------------------
char sub_1F230(int a1, unsigned int a2, int a3, int a4)
{
  char result; // al

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 >= 0x7D0u && a2 < 0xBB8u )
  {
    if ( a2 == 2000 )
    {
      byte_19A484[0] = byte_178A64;
      byte_19A550[0] = byte_178A64;
      byte_19A190 = *(_BYTE *)a4;
      byte_19A191 = *(_BYTE *)(a4 + 1);
      word_19A194 = *(_WORD *)(a4 + 4);
      word_19A196 = *(_WORD *)(a4 + 6);
      word_19A192 = *(_WORD *)(a4 + 2);
      if ( (uint16_t)word_19A194 < 0x3F3u )
      {
        if ( word_19A194 == 1006 )
        {
          word_19AA48 = 1;
          return result;
        }
      }
      else if ( (uint16_t)word_19A194 <= 0x3F3u )
      {
        word_19A194 = 0;
        diplomacyMessageId_19AA40 = 0;
        word_19AA36 = 0;
        result = sprintf(&diplomacyText_19A64A, &byte_178A64);
      }
      else
      {
        if ( (uint16_t)word_19A194 <= 0x3F4u )
        {
          word_19AA52 = 1;
          return result;
        }
        if ( word_19A194 == 1014 )
          return result;
      }
      diplomacyMessageId_19AA40 = word_19A194;
      byte_19AA67 = byte_19A190;
      byte_19AA68 = byte_19A191;
    }
    else if ( a2 == 2100 )
    {
      strcpy(&byte_19A550, (char *)a4);
    }
  }
  return result;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 178A64: using guessed type char byte_178A64;
// 19A190: using guessed type char byte_19A190;
// 19A191: using guessed type char byte_19A191;
// 19A192: using guessed type int16_t word_19A192;
// 19A194: using guessed type int16_t word_19A194;
// 19A196: using guessed type int16_t word_19A196;
// 19A484: using guessed type char byte_19A484;
// 19A550: using guessed type char byte_19A550;
// 19A64A: using guessed type char diplomacyText_19A64A;
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;
// 19AA48: using guessed type int16_t word_19AA48;
// 19AA52: using guessed type int16_t word_19AA52;
// 19AA67: using guessed type char byte_19AA67;
// 19AA68: using guessed type char byte_19AA68;


//----- (0001F34B) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x1857A */
int ShowWaitingForPlayer_1F34B(int a1)
{
  int r1;

  diplomacyMessageId_19AA40 = 0;
  word_19AA36 = 0;
  r1 = LoadLbxMessage_249F9((int)(intptr_t)&aJimtext2Lbx, 12, (int)(intptr_t)&diplomacyText_19A64A, 250);
  DecodeMsgPlayer_24D30(&diplomacyText_19A64A, (int16_t)a1, 250);
  return 0;
}
// 19AA36: using guessed type int16_t word_19AA36;
// 19AA40: using guessed type int16_t diplomacyMessageId_19AA40;


//----- (0001F37C) --------------------------------------------------------
void DiplomacyOptionsMenu_1F37C(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // ebx
  int v5 = 0; // eax
  int v6; // ebx
  int v7 = 0; // eax
  int v8; // ebx
  int v9 = 0; // eax
  int v10; // ebx
  int v11; // eax
  int v12; // ebx
  int v13; // eax
  int v14; // eax
  int v15; // ebx
  int v16 = 0; // eax
  int v17; // ebx
  int v18 = 0; // eax
  int v19; // ebx
  int v20; // eax
  int v21; // ebx
  int v22 = 0; // eax
  int v23; // ebx
  int v24 = 0; // eax
  int v25; // ebx
  int v26 = 0; // eax
  int v27; // ebx
  int v28; // eax
  int v29; // ebx
  int v30 = 0; // eax
  int v31; // ebx
  int v32 = 0; // eax
  int v33; // ebx
  int v34 = 0; // eax
  int v35; // ebx
  int v36 = 0; // eax
  int v37; // ebx
  int v38 = 0; // eax
  int v39; // ebx
  int v40 = 0; // eax
  int v41; // ebx
  int v42; // eax
  int v43; // ebx
  int v44 = 0; // eax
  int v45; // ebx
  int v46 = 0; // eax
  int v47; // ebx
  int v48 = 0; // eax
  int v49; // ebx
  int v50; // eax
  int v51; // ebx
  int v52 = 0; // eax
  int v53; // ebx
  int v54 = 0; // eax
  int v55; // ebx
  int v56 = 0; // eax
  int16_t *v57; // [esp+0h] [ebp-4h]
  int16_t *v58; // [esp+0h] [ebp-4h]

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  LoadLbxMessage_249F9(aJimtextLbx_0, 30, (char *)dword_19A2D4, 30);
  LoadLbxMessage_249F9(aJimtextLbx_0, 31, (char *)(intptr_t)dword_19A248[0], 30);
  v4 = dword_19A24C;
  LOBYTE(v5) = LoadLbxMessage_249F9(aJimtextLbx_0, 32, (char *)dword_19A24C, 30);
  ServiceAudioTick_FE8BE(0, 32, v4, a4);
  LoadLbxMessage_249F9(aJimtextLbx_0, 33, (char *)dword_19A250, 30);
  v6 = dword_19A254;
  LOBYTE(v7) = LoadLbxMessage_249F9(aJimtextLbx_0, 34, (char *)dword_19A254, 30);
  ServiceAudioTick_FE8BE(0, 34, v6, a4);
  LoadLbxMessage_249F9(aJimtextLbx_0, 35, (char *)dword_19A258, 30);
  v8 = dword_19A25C;
  LOBYTE(v9) = LoadLbxMessage_249F9(aJimtextLbx_0, 36, (char *)dword_19A25C, 30);
  ServiceAudioTick_FE8BE(0, 36, v8, a4);
  LoadLbxMessage_249F9(aJimtextLbx_0, 37, (char *)dword_19A260, 30);
  v10 = dword_19A264;
  LoadLbxMessage_249F9(aJimtextLbx_0, 38, (char *)dword_19A264, 30);
  v11 = dword_19A268;
  LOBYTE(v10) = byte_178A64;
  *(_BYTE *)dword_19A268 = byte_178A64;
  ServiceAudioTick_FE8BE(v11, 38, v10, a4);
  strcpy((char *)(intptr_t)dword_19A26C[0], (char *)(intptr_t)dword_19A248[0]);
  strcpy((char *)dword_19A270, (char *)dword_19A24C);
  strcpy((char *)dword_19A274, (char *)dword_19A250);
  strcpy((char *)dword_19A278, (char *)dword_19A254);
  strcpy((char *)dword_19A27C, (char *)dword_19A258);
  strcpy((char *)dword_19A280, (char *)dword_19A25C);
  strcpy((char *)dword_19A284, (char *)dword_19A260);
  LoadLbxMessage_249F9(aJimtext2Lbx, 65, (char *)dword_19A288, 40);
  LoadLbxMessage_249F9(aJimtextLbx_0, 39, (char *)dword_19A28C, 40);
  strcpy((char *)dword_19A290, (char *)dword_19A264);
  *(_BYTE *)dword_19A294 = byte_178A64;
  v12 = dword_19A1E8;
  LoadLbxMessage_249F9(aJimtextLbx_0, 43, (char *)(intptr_t)dword_19A1E8[0], 30);
  strcpy((char *)dword_19A1EC, (char *)dword_19A25C);
  strcpy((char *)dword_19A1F0, (char *)dword_19A260);
  v57 = (int16_t *)dword_19A1F4;
  strcpy((char *)dword_19A1F4, (char *)dword_19A264);
  v13 = dword_19A1F8;
  LOBYTE(v12) = byte_178A64;
  *(_BYTE *)dword_19A1F8 = byte_178A64;
  ServiceAudioTick_FE8BE(v13, 43, v12, v57);
  strcpy((char *)(intptr_t)dword_19A0E8[0], (char *)(intptr_t)dword_19A1E8[0]);
  strcpy((char *)dword_19A0EC, (char *)dword_19A25C);
  strcpy((char *)dword_19A0F0, (char *)dword_19A260);
  strcpy((char *)dword_19A0F4, (char *)dword_19A288);
  v58 = (int16_t *)dword_19A0F8;
  strcpy((char *)dword_19A0F8, (char *)dword_19A264);
  v14 = dword_19A0FC;
  LOBYTE(v12) = byte_178A64;
  *(_BYTE *)dword_19A0FC = byte_178A64;
  ServiceAudioTick_FE8BE(v14, 40, v12, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 40, (char *)dword_19A19C, 40);
  LoadLbxMessage_249F9(aJimtextLbx_0, 41, (char *)(intptr_t)dword_19A1A0[0], 30);
  v15 = dword_19A1A4;
  LOBYTE(v16) = LoadLbxMessage_249F9(aJimtextLbx_0, 42, (char *)dword_19A1A4, 30);
  ServiceAudioTick_FE8BE(0, 42, v15, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 43, (char *)dword_19A1A8, 30);
  v17 = dword_19A1AC;
  LOBYTE(v18) = LoadLbxMessage_249F9(aJimtextLbx_0, 44, (char *)dword_19A1AC, 30);
  ServiceAudioTick_FE8BE(0, 44, v17, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 45, (char *)dword_19A1B0, 30);
  v19 = dword_19A1B4;
  LoadLbxMessage_249F9(aJimtextLbx_0, 46, (char *)dword_19A1B4, 30);
  v20 = dword_19A1B8;
  LOBYTE(v19) = byte_178A64;
  *(_BYTE *)dword_19A1B8 = byte_178A64;
  ServiceAudioTick_FE8BE(v20, 47, v19, v58);
  v21 = dword_19A1FC;
  LOBYTE(v22) = LoadLbxMessage_249F9(aJimtextLbx_0, 47, (char *)dword_19A1FC, 30);
  ServiceAudioTick_FE8BE(0, 47, v21, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 48, (char *)(intptr_t)dword_19A200[0], 40);
  v23 = dword_19A204;
  LOBYTE(v24) = LoadLbxMessage_249F9(aJimtextLbx_0, 49, (char *)dword_19A204, 40);
  ServiceAudioTick_FE8BE(0, 49, v23, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 50, (char *)dword_19A208, 40);
  v25 = dword_19A20C;
  LOBYTE(v26) = LoadLbxMessage_249F9(aJimtextLbx_0, 51, (char *)dword_19A20C, 40);
  ServiceAudioTick_FE8BE(0, 51, v25, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 52, (char *)dword_19A210, 40);
  v27 = dword_19A214;
  LoadLbxMessage_249F9(aJimtextLbx_0, 46, (char *)dword_19A214, 40);
  v28 = dword_19A218;
  LOBYTE(v27) = byte_178A64;
  *(_BYTE *)dword_19A218 = byte_178A64;
  ServiceAudioTick_FE8BE(v28, 53, v27, v58);
  v29 = dword_19A228;
  LOBYTE(v30) = LoadLbxMessage_249F9(aJimtextLbx_0, 53, (char *)dword_19A228, 30);
  ServiceAudioTick_FE8BE(0, 53, v29, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 54, (char *)(intptr_t)dword_19A1BC[0], 40);
  v31 = dword_19A1C0;
  LOBYTE(v32) = LoadLbxMessage_249F9(aJimtextLbx_0, 55, (char *)dword_19A1C0, 40);
  ServiceAudioTick_FE8BE(0, 55, v31, v58);
  v33 = dword_19A1C4;
  LOBYTE(v34) = LoadLbxMessage_249F9(aJimtextLbx_0, 56, (char *)dword_19A1C4, 40);
  ServiceAudioTick_FE8BE(0, 56, v33, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 57, (char *)dword_19A1C8, 40);
  v35 = dword_19A1CC;
  LOBYTE(v36) = LoadLbxMessage_249F9(aJimtextLbx_0, 58, (char *)dword_19A1CC, 40);
  ServiceAudioTick_FE8BE(0, 58, v35, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 59, (char *)dword_19A1D0, 40);
  v37 = dword_19A1D4;
  LOBYTE(v38) = LoadLbxMessage_249F9(aJimtextLbx_0, 60, (char *)dword_19A1D4, 40);
  ServiceAudioTick_FE8BE(0, 60, v37, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 61, (char *)dword_19A1D8, 40);
  v39 = dword_19A1DC;
  LOBYTE(v40) = LoadLbxMessage_249F9(aJimtextLbx_0, 62, (char *)dword_19A1DC, 40);
  ServiceAudioTick_FE8BE(0, 62, v39, v58);
  v41 = dword_19A1E0;
  LoadLbxMessage_249F9(aJimtextLbx_0, 46, (char *)dword_19A1E0, 35);
  v42 = dword_19A1E4;
  LOBYTE(v41) = byte_178A64;
  *(_BYTE *)dword_19A1E4 = byte_178A64;
  ServiceAudioTick_FE8BE(v42, 63, v41, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 63, (char *)dword_19A198, 30);
  v43 = dword_19A22C;
  LOBYTE(v44) = LoadLbxMessage_249F9(aJimtextLbx_0, 64, (char *)(intptr_t)dword_19A22C[0], 30);
  ServiceAudioTick_FE8BE(0, 64, v43, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 65, (char *)dword_19A230, 30);
  v45 = dword_19A234;
  LOBYTE(v46) = LoadLbxMessage_249F9(aJimtextLbx_0, 66, (char *)dword_19A234, 30);
  ServiceAudioTick_FE8BE(0, 66, v45, v58);
  v47 = dword_19A238;
  LOBYTE(v48) = LoadLbxMessage_249F9(aJimtextLbx_0, 67, (char *)dword_19A238, 30);
  ServiceAudioTick_FE8BE(0, 67, v47, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 68, (char *)dword_19A23C, 30);
  LoadLbxMessage_249F9(aJimtextLbx_0, 46, (char *)dword_19A240, 30);
  *(_BYTE *)dword_19A244 = byte_178A64;
  LoadLbxMessage_249F9(aJimtextLbx_0, 69, (char *)(intptr_t)dword_19A21C[0], g_orion150 ? 64 : 20);   /* 1.50 01FA27 */
  v49 = dword_19A220;
  LoadLbxMessage_249F9(aJimtextLbx_0, 70, (char *)dword_19A220, g_orion150 ? 64 : 20);   /* 1.50 01FA4E */
  v50 = dword_19A224;
  LOBYTE(v49) = byte_178A64;
  *(_BYTE *)dword_19A224 = byte_178A64;
  ServiceAudioTick_FE8BE(v50, 2, v49, v58);
  v51 = dword_19A2BC;
  LOBYTE(v52) = LoadLbxMessage_249F9(aJimtext2Lbx, 2, (char *)dword_19A2BC, 40);
  ServiceAudioTick_FE8BE(0, 2, v51, v58);
  LoadLbxMessage_249F9(aJimtextLbx_0, 46, (char *)dword_19A2A4, 20);
  v53 = dword_19A2AC;
  LOBYTE(v54) = LoadLbxMessage_249F9(aJimtext2Lbx, 56, (char *)dword_19A2AC, 30);
  ServiceAudioTick_FE8BE(0, 56, v53, v58);
  LoadLbxMessage_249F9(aJimtext2Lbx, 57, (char *)dword_19A29C, 30);
  LoadLbxMessage_249F9(aJimtext2Lbx, 58, (char *)dword_19A2C8, 35);
  LoadLbxMessage_249F9(aJimtext2Lbx, 67, (char *)dword_19A2A0, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 68, (char *)dword_19A298, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 69, (char *)dword_19A2C0, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 70, (char *)dword_19A2A8, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 71, (char *)dword_19A2B0, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 72, (char *)dword_19A2CC, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 73, (char *)dword_19A2C4, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 74, (char *)dword_19A2B8, 40);
  LoadLbxMessage_249F9(aJimtext2Lbx, 10, (char *)dword_19A2D8, 20);
  v55 = dword_19A4E8;
  LOBYTE(v56) = LoadLbxMessage_249F9(aJimtext2Lbx, 11, (char *)dword_19A4E8, 20);
  ServiceAudioTick_FE8BE(0, 11, v55, v58);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x17205 je epilog funkce */
}
// 178A64: using guessed type char byte_178A64;
// 19A0E8: using guessed type int dword_19A0E8;
// 19A0EC: using guessed type int dword_19A0EC;
// 19A0F0: using guessed type int dword_19A0F0;
// 19A0F4: using guessed type int dword_19A0F4;
// 19A0F8: using guessed type int dword_19A0F8;
// 19A0FC: using guessed type int dword_19A0FC;
// 19A198: using guessed type int dword_19A198;
// 19A19C: using guessed type int dword_19A19C;
// 19A1A0: using guessed type int dword_19A1A0;
// 19A1A4: using guessed type int dword_19A1A4;
// 19A1A8: using guessed type int dword_19A1A8;
// 19A1AC: using guessed type int dword_19A1AC;
// 19A1B0: using guessed type int dword_19A1B0;
// 19A1B4: using guessed type int dword_19A1B4;
// 19A1B8: using guessed type int dword_19A1B8;
// 19A1BC: using guessed type int dword_19A1BC;
// 19A1C0: using guessed type int dword_19A1C0;
// 19A1C4: using guessed type int dword_19A1C4;
// 19A1C8: using guessed type int dword_19A1C8;
// 19A1CC: using guessed type int dword_19A1CC;
// 19A1D0: using guessed type int dword_19A1D0;
// 19A1D4: using guessed type int dword_19A1D4;
// 19A1D8: using guessed type int dword_19A1D8;
// 19A1DC: using guessed type int dword_19A1DC;
// 19A1E0: using guessed type int dword_19A1E0;
// 19A1E4: using guessed type int dword_19A1E4;
// 19A1E8: using guessed type int dword_19A1E8;
// 19A1EC: using guessed type int dword_19A1EC;
// 19A1F0: using guessed type int dword_19A1F0;
// 19A1F4: using guessed type int dword_19A1F4;
// 19A1F8: using guessed type int dword_19A1F8;
// 19A1FC: using guessed type int dword_19A1FC;
// 19A200: using guessed type int dword_19A200;
// 19A204: using guessed type int dword_19A204;
// 19A208: using guessed type int dword_19A208;
// 19A20C: using guessed type int dword_19A20C;
// 19A210: using guessed type int dword_19A210;
// 19A214: using guessed type int dword_19A214;
// 19A218: using guessed type int dword_19A218;
// 19A21C: using guessed type int dword_19A21C;
// 19A220: using guessed type int dword_19A220;
// 19A224: using guessed type int dword_19A224;
// 19A228: using guessed type int dword_19A228;
// 19A22C: using guessed type int dword_19A22C;
// 19A230: using guessed type int dword_19A230;
// 19A234: using guessed type int dword_19A234;
// 19A238: using guessed type int dword_19A238;
// 19A23C: using guessed type int dword_19A23C;
// 19A240: using guessed type int dword_19A240;
// 19A244: using guessed type int dword_19A244;
// 19A248: using guessed type int dword_19A248;
// 19A24C: using guessed type int dword_19A24C;
// 19A250: using guessed type int dword_19A250;
// 19A254: using guessed type int dword_19A254;
// 19A258: using guessed type int dword_19A258;
// 19A25C: using guessed type int dword_19A25C;
// 19A260: using guessed type int dword_19A260;
// 19A264: using guessed type int dword_19A264;
// 19A268: using guessed type int dword_19A268;
// 19A26C: using guessed type int dword_19A26C;
// 19A270: using guessed type int dword_19A270;
// 19A274: using guessed type int dword_19A274;
// 19A278: using guessed type int dword_19A278;
// 19A27C: using guessed type int dword_19A27C;
// 19A280: using guessed type int dword_19A280;
// 19A284: using guessed type int dword_19A284;
// 19A288: using guessed type int dword_19A288;
// 19A28C: using guessed type int dword_19A28C;
// 19A290: using guessed type int dword_19A290;
// 19A294: using guessed type int dword_19A294;
// 19A298: using guessed type int dword_19A298;
// 19A29C: using guessed type int dword_19A29C;
// 19A2A0: using guessed type int dword_19A2A0;
// 19A2A4: using guessed type int dword_19A2A4;
// 19A2A8: using guessed type int dword_19A2A8;
// 19A2AC: using guessed type int dword_19A2AC;
// 19A2B0: using guessed type int dword_19A2B0;
// 19A2B8: using guessed type int dword_19A2B8;
// 19A2BC: using guessed type int dword_19A2BC;
// 19A2C0: using guessed type int dword_19A2C0;
// 19A2C4: using guessed type int dword_19A2C4;
// 19A2C8: using guessed type int dword_19A2C8;
// 19A2CC: using guessed type int dword_19A2CC;
// 19A2D4: using guessed type int dword_19A2D4;
// 19A2D8: using guessed type int dword_19A2D8;
// 19A4E8: using guessed type int dword_19A4E8;


//----- (0001FC13) --------------------------------------------------------
void SetDiplomacyListHelp_1FC13( int a1, int a2)
{
  int v3 = 0; // eax
  int v4; // edx
  int v5 = 0; // eax
  int16_t v6; // si
  int16_t v7; // bx
  int v8; // ecx
  int v9; // edi
  int v10; // edx
  int v11; // eax
  int v13; // [esp+4h] [ebp-4h]

  DeactivateHelpList_1196F7();
  if ( (uint8_t)gameMode_199F3A < 2u || players_197F98[(uint8_t)diplomacyPartner_19AA66].objective != 100 )
  {
    LOWORD(v3) = GetFontHeight_122259();
    v4 = v3;
    LOWORD(v5) = sub_122286();
    v6 = 0;
    v7 = a1 - 1;
    v13 = v4 + v5;
    v8 = v4 + v5 + 118;
    while ( v6 < v7 )
    {
      v9 = v6;
      v10 = 5 * v6;
      word_19A5B6[v10] = 10;
      word_19A5BA[v10] = 255;
      word_19A5B8[v10] = v8;
      word_19A5BC[v10] = v8 + GetFontHeight_122259();
      ++v6;
      v8 += v13;
      word_19A5B4[v10] = *(_WORD *)(a2 + 2 * v9);
    }
    v11 = 5 * v7;
    word_19A5B6[v11] = 0;
    word_19A5B8[v11] = 0;
    word_19A5BA[v11] = 639;
    word_19A5BC[v11] = 479;
    word_19A5B4[v11] = 694;
    SetHelpList_1196B8((int)word_19A5B4, v7 + 1);
  }
  return;   /* wave 184: 17F39 is the epilogue */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A5B4: using guessed type int16_t word_19A5B4[];
// 19A5B6: using guessed type int16_t word_19A5B6[];
// 19A5B8: using guessed type int16_t word_19A5B8[];
// 19A5BA: using guessed type int16_t word_19A5BA[];
// 19A5BC: using guessed type int16_t word_19A5BC[];
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (0001FD06) --------------------------------------------------------
int SetDiplomacyScreenHelp_1FD06( int a1)
{
  int result; // eax

  DeactivateHelpList_1196F7();
  if ( (uint8_t)gameMode_199F3A < 2u
    || (result = players_197F98[(uint8_t)diplomacyPartner_19AA66].objective == 100,
        players_197F98[(uint8_t)diplomacyPartner_19AA66].objective != 100) )
  {
    word_19A5B6[0] = 0;
    word_19A5B8[0] = 0;
    word_19A5BA[0] = 639;
    word_19A5B4[0] = a1;
    word_19A5BC[0] = 479;
    return SetHelpList_1196B8((int)&word_19A5B4, 1);
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A5B4: using guessed type int16_t word_19A5B4;
// 19A5B6: using guessed type int16_t word_19A5B6;
// 19A5B8: using guessed type int16_t word_19A5B8;
// 19A5BA: using guessed type int16_t word_19A5BA;
// 19A5BC: using guessed type int16_t word_19A5BC;
// 19AA66: using guessed type char diplomacyPartner_19AA66;


//----- (0001FD80) --------------------------------------------------------
void sub_1FD80()
{
  int16_t i; // si
  int16_t j; // di
  type_player *v2; // eax
  int v3; // eax
  int v4; // edx
  int v5; // ebx
  int v6; // ebx
  int v7; // [esp+0h] [ebp-18h] BYREF
  int v8; // [esp+4h] [ebp-14h]
  int v9; // [esp+8h] [ebp-10h]
  int v10; // [esp+Ch] [ebp-Ch]
  int v11; // [esp+10h] [ebp-8h] BYREF
  int v12; // [esp+14h] [ebp-4h] BYREF

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v8 = i;
      v10 = 3753 * i;
      if ( *(_BYTE *)(v10 + (uint8_t*)players_197F98 + 36)
        || *(_BYTE *)(v10 + (uint8_t*)players_197F98 + 40) == 100
        || IsEvent9Active_233FA()
        || (v9 = j, v2 = &players_197F98[j], v2->objective != 100)
        || i == j
        || v2->eliminated
        || (v3 = v9 + (uint8_t*)players_197F98 + v10, *(_BYTE *)(v3 + 1412) != 1)
        || *(_BYTE *)(v3 + 1429) != 1 )
      {
        v6 = 3753 * i + (uint8_t*)players_197F98;
        *(_WORD *)(v6 + 2 * j + 2103) = -1;
        *(_WORD *)(v6 + 2 * j + 2119) = 0;
        *(_DWORD *)(v6 + 4 * j + 2135) = 0;
      }
      else
      {
        v12 = -1;
        v11 = 0;
        v7 = 0;
        sub_DBC5C(v8, v9, 100, (int16_t *)&v12, &v11, &v7);
        v4 = v9;
        v5 = v10 + (uint8_t*)players_197F98;
        *(_WORD *)(v5 + 2 * v9 + 2103) = v12;
        *(_WORD *)(v5 + 2 * v4 + 2119) = v11;
        *(_DWORD *)(v5 + 4 * v4 + 2135) = v7;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x17204 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0001FEF5) --------------------------------------------------------
void sub_1FEF5()
{
  int16_t i; // bx
  int16_t v1; // si
  int v2; // edx
  int v3; // eax

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = i;
    while ( ++v1 < numPlayers_199998 )
    {
      if ( i != v1 && !players_197F98[v1].eliminated && !players_197F98[i].eliminated )
      {
        v2 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v2 + v1 + 1412) == 1 || *(_BYTE *)(v2 + i + 1412) == 1 )
        {
          v3 = v1 + 3753 * i + (uint8_t*)players_197F98;
          if ( *(_BYTE *)(v3 + 1871) != *(_BYTE *)(v3 + 1575) )
          {
            switch ( *(_BYTE *)(v3 + 1575) )
            {
              case 1:
                sub_EF817(i, v1);
                break;
              case 2:
                sub_EF80F(i, v1);
                break;
              case 3:
                sub_EF807(i, v1);
                break;
              case 4:
              case 5:
              case 6:
                sub_EF7FD(i, v1);
                break;
              default:
                continue;
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x17204 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0001FFED) --------------------------------------------------------
void sub_1FFED()
{
  int16_t i; // cx
  int16_t j; // bx
  type_player *v2; // edi
  uint8_t v3; // al

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      if ( i != j && !players_197F98[j].eliminated )
      {
        v2 = &players_197F98[i];
        if ( !v2->eliminated )
        {
          v3 = *(_BYTE *)(j + ((int)(intptr_t)v2) + 2199);
          if ( v3 )
          {
            if ( v3 <= 1u )
            {
              MakePeace_524FB(i, j);
            }
            else if ( v3 == 2 )
            {
              BreakTreaty_5138E(i, j);
            }
            else
            {
              *(_BYTE *)((uint8_t*)players_197F98 + 3753 * i + j + 2199) = -1;
            }
          }
          else
          {
            DeclareWar_51078(i, j);
          }
          *(_BYTE *)(3753 * i + (uint8_t*)players_197F98 + j + 2199) = -1;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x17205 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000200C3) --------------------------------------------------------
char sub_200C3(int16_t *a1, int a2, int a3, int a4)
{
  char result; // al
  int v7; // edx
  int v8 = 0; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  do
  {
    MarkTime_12C2A0();
    result = sub_1EF5B((int16_t)a1, a2, a3, a4);
    if ( byte_19AA69 == 1 )
    {
      CallAutoFunction_1192D1();
      SetFontStyleShadow_120CCB(4, (int)&unk_180DCC);
      Print_1212B3(10, 117, dword_19A2B0);
      a4 = (int16_t)(word_19AA5C + word_19AA58 - 1);
      v7 = word_19AA58;
      a3 = (int16_t)(word_19AA56 + word_19AA5A);
      LOBYTE(v8) = ShadeRect_1298DE(word_19AA5A, word_19AA58, a3, a4);
      TogglePagesWithAudio_1077D(0, v7, a3, a1);
      result = ReleaseTime_12C2C6(2);
    }
  }
  while ( byte_19AA69 == 1 );
  return result;
}
// 19A2B0: using guessed type int dword_19A2B0;
// 19AA56: using guessed type int16_t word_19AA56;
// 19AA58: using guessed type int16_t word_19AA58;
// 19AA5A: using guessed type int16_t word_19AA5A;
// 19AA5C: using guessed type int16_t word_19AA5C;
// 19AA69: using guessed type char byte_19AA69;


//----- (00020162) --------------------------------------------------------
_BOOL1 sub_20162( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return a1 >= 83 && a1 <= 85
      || a1 >= 97 && a1 <= 104
      || a1 == 125
      || a1 == 86
      || a1 == 105
      || a1 == 106
      || a1 >= 28 && a1 <= 36;
}


//----- (000201A4) --------------------------------------------------------
int sub_201A4()
{
  int v0; // edx
  int result; // eax

  word_19ACEC = 0;
  v0 = 0;
  dword_19ACE8 = stardate_192FD8;
  do
  {
    result = 9 * (int16_t)v0;
    randomEventPlayer_19ABA4[result] = -1;
    randomEventStatus_19ABA5[result] = 0;
    byte_19ABA6[result] = 0;
    *(int16_t *)((char *)&randomEventTarget_19ABA7 + result) = -1;
    *(int16_t *)((char *)&word_19ABA9 + result) = -1;
    ++v0;
    *(int16_t *)((char *)&word_19ABAB + result) = -1;
  }
  while ( (int16_t)v0 < 36 );
  return result;
}
// 192FD8: using guessed type int stardate_192FD8;
// 19ABA7: using guessed type int16_t randomEventTarget_19ABA7;
// 19ABA9: using guessed type int16_t word_19ABA9;
// 19ABAB: using guessed type int16_t word_19ABAB;
// 19ACE8: using guessed type int dword_19ACE8;
// 19ACEC: using guessed type int16_t word_19ACEC;


//----- (000201F9) --------------------------------------------------------
int sub_201F9()
{
  int result; // eax
  _BOOL2 v1; // dx

  result = stardate_192FD8 / 20;
  if ( !(stardate_192FD8 % 20) )
  {
    v1 = 0;
    for ( result = 0; (int16_t)result < 36 && !v1; ++result )
      v1 = randomEventStatus_19ABA5[9 * (int16_t)result] == 0;
    if ( !v1 )
      return sub_201A4();
  }
  return result;
}
// 192FD8: using guessed type int stardate_192FD8;


//----- (0002023F) --------------------------------------------------------
int sub_2023F()
{
  int v0; // edx
  int16_t i; // bx

  v0 = 0;
  for ( i = 0; i < 36 && !(_WORD)v0; ++i )
  {
    if ( randomEventStatus_19ABA5[9 * i] == 4 || randomEventStatus_19ABA5[9 * i] == 6 || randomEventStatus_19ABA5[9 * i] == 5 )
      v0 = 1;
  }
  return v0;
}


//----- (0002027E) --------------------------------------------------------
int sub_2027E(int a1)
{
  int v1; // edx

  byte_19ACF0 = 0;
  v1 = 0;
  do
  {
    if ( randomEventStatus_19ABA5[9 * (int16_t)v1] == 4 || randomEventStatus_19ABA5[9 * (int16_t)v1] == 6 || randomEventStatus_19ABA5[9 * (int16_t)v1] == 5 )
      ShowEventMessage_21371((int16_t)v1, a1);
    ++v1;
  }
  while ( (int16_t)v1 < 36 );
  if ( byte_19ACF0 )
  {
    DeactivateAutoFunction_119281();
    ClearFields_11C2F0();
    SetAnimBufferToBackPage_12D78E();
    if ( byte_199BE5 == 1 )
    {
      SetFadeStart_C5B94(0);
      SetFadeStep_C5B85(10);
      FadeOut_C5BB9();
    }
    PlayRandomMapMusic_2484F();
    byte_199F2D = 1;
    sub_FE8C8(mainPool_192ED4, v1);
    SetAutoFunction_107BA(&dword_19ABA0);
  }
  byte_199F2D = 1;
  return sub_201F9();
}
// 192ED4: using guessed type int mainPool_192ED4;
// 199BE5: using guessed type char byte_199BE5;
// 199F2D: using guessed type char byte_199F2D;
// 19ABA0: using guessed type int dword_19ABA0;
// 19ACF0: using guessed type char byte_19ACF0;


