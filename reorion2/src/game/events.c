#include <stdarg.h>
#include "orion_common.h"

/* random events (0x2031D - 0x245FD) */

//----- (0002031D) --------------------------------------------------------
int ShowEventScreen_2031D()
{
  DeactivateHelpList_1196F7();
  sub_1172FC();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  SetMouseList_123E6C((int)unk_180EA8, 1);
  PlayMusic_24677(118, -1, 1);
  SetFadeStart_C5B94(0);
  SetFadeStep_C5B85(10);
  FadeOut_C5BB9();
  sub_117174(1);
  ClearFields_11C2F0();
  sub_124C08();
  GetAutoFunction_107AF(&dword_19ABA0);
  DeactivateAutoFunction_119281();
  LoadEventsBackground_20538();
  AssignAutoFunction_1191CA((int)DrawEventScreen_20460, 2);
  SetFontEffectColors_120DED(0, 248);
  return SetFontStyleOutline_120D79(4, (int)&unk_180E7C);
}
// 19ABA0: using guessed type int dword_19ABA0;


//----- (000203CB) --------------------------------------------------------
_DWORD *LoadEventPicture_203CB( int a1)
{
  SaveBlockUsage_11127C(mainPool_192ED4);
  dword_19AA70 = (int)LbxReloadNext_126B42((int)aEventsLbx, (int16_t)(a1 + 2), mainPool_192ED4);
  return RestoreBlockUsage_1112B4(mainPool_192ED4);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19AA70: using guessed type int dword_19AA70;


//----- (00020400) --------------------------------------------------------
void sub_20400(int16_t *a1)
{
  _BOOL2 v1; // si
  unsigned int v2; // edx
  int16_t v3; // ax
  int v4; // eax

  v1 = 0;
  while ( !v1 )
  {
    MarkTime_12C2A0();
    ClearFields_11C2F0();
    v2 = AddHiddenField_11438B(0, 0, 639, 479, &unk_178B33, 0);
    v3 = GetInput_1171AB(v2, v2, 639, 479);
    v1 = v3 == (int16_t)v2;
    if ( v3 != (_WORD)v2 )
    {
      v4 = DrawEventScreen_20460();
      TogglePagesWithAudio_1077D(v4, v2, 639, a1);
      ReleaseTime_12C2C6(2);
    }
  }
}


//----- (00020460) --------------------------------------------------------
int DrawEventScreen_20460()
{
  int16_t v0; // ax
  int16_t v1; // dx

  SetPageOff_124D41();
  if ( byte_199BE2 == 1 )
  {
    DrawNextFileAnimationFrame_12CD2D();
    if ( !sub_12D70B() )
      SetFileAnimationFrame_12D6B2(1);
  }
  if ( byte_19ACEF == 1 )
  {
    if ( dword_19AA70 )
      FlicDraw_12A478(320, 14, dword_19AA70);
    v0 = MeasureTextHeightAlt_103CAF(550, (int)&unk_19AA74);
    v1 = v0;
    if ( v0 <= 60 )
    {
      if ( v0 > 18 )
        v1 = v0 - 4;
    }
    else
    {
      v1 = v0 + 14;
    }
    PrintWrappedTextAltEx_103BC4(0x37u, 445 - v1 / 2, 550, (int)&unk_19AA74, 2);
  }
  else
  {
    byte_19ACEF = 1;
    if ( dword_19AA70 )
      FlicUnpackIfNeeded_12B79D(dword_19AA70);
  }
  return PlayMusic_24677(118, -1, 1);
}
// 199BE2: using guessed type char byte_199BE2;
// 19AA70: using guessed type int dword_19AA70;
// 19ACEF: using guessed type char byte_19ACEF;


//----- (00020538) --------------------------------------------------------
int16_t LoadEventsBackground_20538()
{
  _DWORD *v0; // ecx
  _DWORD *v1; // eax

  dword_19AA6C = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 917);
  v0 = LbxReloadNext_126B42((int)aEventsLbx, 0, mainPool_192ED4);
  ClearCursorImage_12E332(0);
  CreateBlankPicture_12D8F5(30, 30, dword_19AA6C);
  DrawPictureToBitmap_12F578(dword_19AA6C, (int)v0);
  byte_19ACEF = 1;
  v1 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 320000);
  SetAnimBuffer_12D7B7((int)v1);
  SetPageOff_124D41();
  FlicUnpackIfNeeded_12B79D((int)v0);
  MarkPaletteChanged_1318D4(0, 255);
  Fill_128C32(0, 0, 639, 479, 0);
  OpenFileAnimation_12C607((int)aEventsLbx, 1, 639, 479);
  SetPageOff_124D41();
  DrawFileAnimationFrame_12C7CC();
  CopyOffToBack_124DEC();
  sub_12E1E0(0, 0, (int16_t *)dword_19AA6C, 0);
  return SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19AA6C: using guessed type int dword_19AA6C;
// 19ACEF: using guessed type char byte_19ACEF;


//----- (000206A2) --------------------------------------------------------
void UpdateRandomEvents_206A2(int a1)
{
  int16_t i; // si
  int v2; // eax
  int16_t v3; // dx
  int16_t v4; // ax
  int v5; // eax
  _BOOL1 v6; // zf
  int16_t v7; // bx
  int v8; // eax
  int v9; // edx
  int v10; // ecx
  int v11; // eax
  int v12; // edx
  int v13 = 0; // eax
  char v14; // dl
  int v15; // eax
  char v16; // cl
  int v17; // ebx
  char v18; // al
  signed int v19; // edx
  int16_t j; // dx
  int v21; // eax
  int16_t v22; // ax
  int v23; // eax
  int16_t v24; // dx
  int v25; // edx
  int v26; // eax
  int16_t v27; // dx
  int16_t v28; // ax
  int16_t k; // cx
  int v30; // eax
  int16_t v31; // ax
  int16_t v32; // bx
  int v33; // eax
  int16_t m; // bx
  int v35; // eax
  int v36; // eax
  int v37; // edx
  int v38; // eax
  int16_t n; // dx
  int v40; // eax
  int v41; // eax
  int v42; // edx
  char v43; // al

  if ( byte_19AC50 == 4 && !g_orion150 )   /* 1.50 0206AD */
    byte_19AC50 = 3;
  for ( i = 0; i < 36; ++i )
  {
    if ( randomEventStatus_19ABA5[9 * i] == 5 )
      randomEventStatus_19ABA5[9 * i] = 3;
    if ( randomEventStatus_19ABA5[9 * i] == 4 || randomEventStatus_19ABA5[9 * i] == 6 )
      randomEventStatus_19ABA5[9 * i] = 2;
    if ( randomEventStatus_19ABA5[9 * i] == 1 || randomEventStatus_19ABA5[9 * i] == 2 )
    {
      if ( randomEventStatus_19ABA5[9 * i] == 1 )
        randomEventStatus_19ABA5[9 * i] = 6;
      switch ( i )
      {
        case 0:
          GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * randomEventPlayer_19ABA4[9 * i], *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i), a1);
          if ( *(int16_t *)((char *)&word_19ABA9 + 9 * i) )
            GivePlayerTech_E4204(3753 * randomEventPlayer_19ABA4[9 * i] + (uint8_t*)players_197F98, *(int16_t *)((char *)&word_19ABA9 + 9 * i), a1);
          goto LABEL_54;
        case 1:
          v2 = (uint8_t*)planets_1930D4 + 17 * *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i);
          v3 = *(uint8_t *)(v2 + 8);
          *(_BYTE *)(v2 + 8) = 8;
          *(_BYTE *)(v2 + 11) += byte_17D81C[*(uint8_t *)(v2 + 8)] - byte_17D81C[v3];
          if ( planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].colony != -1 )
          {
            UpdateColony_E2A70((uint16_t)planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].colony, a1);
            RemoveBuildItemFromQueue_B206F((uint16_t)planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].colony, 44);
          }
          goto LABEL_54;
        case 2:
          if ( randomEventStatus_19ABA5[9 * i] == 6 )
            continue;
          v4 = sub_23B28(*(uint8_t *)((uint8_t*)planets_1930D4   /* 20893 */
                                       + 17
                                       * colonies_192B18[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].planet
                                       + 2));
          *(int16_t *)((char *)&word_19ABA9 + 9 * i) -= v4;
          if ( *(int16_t *)((char *)&word_19ABA9 + 9 * i) <= 0 )
          {
            if ( g_orion150 )   /* 1.50 0208A8: sub_1E3B10 */
              *(int16_t *)((char *)&word_19ABA9 + 9 * i) = 0;
            goto LABEL_22;
          }
          if ( --byte_19ABA6[9 * i] <= 0 )
          {
            sub_23780(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i));
LABEL_22:
            randomEventStatus_19ABA5[9 * i] = 5;
          }
          if ( Random_1247A0(0x14u) != 1 || g_orion150 )   /* 1.50 0208F1 */
            continue;
          v5 = 9 * i;
          v6 = *(int16_t *)((char *)&word_19ABAB + v5) == *(int16_t *)((char *)&word_19ABA9 + v5);
          goto LABEL_25;
        case 3:
          v7 = Random_1247A0(0x32u) + 50;
          if ( v7 > players_197F98[randomEventPlayer_19ABA4[9 * i]].researchProgress )
            v7 = *(_WORD *)((uint8_t*)players_197F98 + 3753 * randomEventPlayer_19ABA4[9 * i] + 491);
          v8 = 9 * i;
          v9 = 3753 * randomEventPlayer_19ABA4[v8];
          v10 = (uint8_t*)players_197F98;
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + v8) = v7;
          *(int16_t *)((char *)&word_19ABA9 + v8) = *(uint8_t *)(v10 + v9 + 801);
          *(_DWORD *)(v10 + 3753 * randomEventPlayer_19ABA4[v8] + 491) -= v7;
          goto LABEL_93;
        case 4:
          Hook150_1E0793(-100, randomEventPlayer_19ABA4[9 * i], *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i), 0, 0, 0);   /* 1.50 209E7 */
          goto LABEL_54;
        case 5:
          AddRelationEvent_4E3B5(100, randomEventPlayer_19ABA4[9 * i], *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i), 0, 0, 0);
          goto LABEL_54;
        case 6:
          v11 = (uint8_t*)players_197F98 + 3753 * randomEventPlayer_19ABA4[9 * i];
          *(_DWORD *)(v11 + 50) += *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i);
          goto LABEL_54;
        case 7:
          randomEventStatus_19ABA5[9 * i] = 5;
          sub_238A8(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i), &randomEventPlayer_19ABA4[9 * i + 5], &randomEventPlayer_19ABA4[9 * i + 7]);
          if ( *(int16_t *)((char *)&word_19ABA9 + 9 * i) < 1 && *(int16_t *)((char *)&word_19ABAB + 9 * i) < 1 )
          {
            randomEventStatus_19ABA5[9 * i] = 0;
            randomEventPlayer_19ABA4[9 * i] = -1;
          }
          UpdateColony_E2A70(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i), a1);
          continue;
        case 8:
          if ( ships_197F9C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].officer != -1 )
          {
            *(int16_t *)((char *)&word_19ABA9 + 9 * i) = (uint16_t)ships_197F9C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].officer;
            DetachLeader_941C6((uint16_t)ships_197F9C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].officer, a1);
          }
          v12 = 9 * i;
          DestroyShip_A163A(*(int16_t *)((char *)&randomEventTarget_19ABA7 + v12), a1);
          goto LABEL_41;
        case 9:
          if ( randomEventStatus_19ABA5[9 * i] == 2 )
            goto LABEL_43;
          continue;
        case 10:
          if ( planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].colony == -1 )
            goto LABEL_54;
          sub_23833((uint16_t)planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].colony);
          LOWORD(v13) = (uint16_t)planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].colony;
          goto LABEL_53;
        case 11:
          if ( planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].minerals - 1 <= 0 )
            v14 = 0;
          else
            v14 = planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].minerals - 1;
          v15 = 9 * i;
          v16 = v14;
          goto LABEL_52;
        case 12:
          if ( planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].minerals + 2 <= 4 )
            v18 = planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].minerals + 2;
          else
            v18 = 4;
          v16 = v18;
          v15 = 9 * i;
LABEL_52:
          v17 = (uint8_t*)planets_1930D4;
          planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + v15)].minerals = v16;
          v13 = *(int16_t *)(v17 + 17 * *(int16_t *)((char *)&randomEventTarget_19ABA7 + v15));
          if ( v13 != -1 )
LABEL_53:
            UpdateColony_E2A70(v13, a1);
          goto LABEL_54;
        case 14:
          if ( randomEventStatus_19ABA5[9 * i] != 6 )
          {
            v19 = (int16_t)(100 * *(int16_t *)((char *)&word_19ABA9 + 9 * i) / *(int16_t *)((char *)&word_19ABAB + 9 * i));
            if ( (int)Random_1247A0(0x64u) <= v19 )
            {
              for ( j = 0; j < numPlayers_199998; ++j )
              {
                if ( (((int)stars_19306C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].hasColony >> j)
                    & 1) != 0 )
                {
                  v21 = (uint8_t*)players_197F98 + 3753 * j;
                  if ( *(int16_t *)(v21 + 54) > 0 )
                    --*(_WORD *)(v21 + 54);
                }
              }
            }
            v12 = 9 * i;
            v22 = sub_23B28(*(int16_t *)((char *)&randomEventTarget_19ABA7 + v12));
            *(int16_t *)((char *)&word_19ABA9 + v12) -= v22;
            if ( *(int16_t *)((char *)&word_19ABA9 + v12) <= 0 )
LABEL_41:
              randomEventStatus_19ABA5[v12] = 5;
          }
          continue;
        case 15:
          v23 = (uint8_t*)players_197F98 + 3753 * randomEventPlayer_19ABA4[9 * i];
          *(_DWORD *)(v23 + 50) -= *(int16_t *)((char *)&word_19ABA9 + 9 * i);
          if ( players_197F98[randomEventPlayer_19ABA4[9 * i]].bc < 0 )
            players_197F98[randomEventPlayer_19ABA4[9 * i]].bc = 0;
          goto LABEL_54;
        case 16:
          if ( randomEventStatus_19ABA5[9 * i] == 6 )
            continue;
          *(int16_t *)((char *)&word_19ABA9 + 9 * i) -= GetColonyResearch_23B64(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i));
          UpdateColony_E2A70(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i), a1);
          if ( *(int16_t *)((char *)&word_19ABA9 + 9 * i) <= 0 )
          {
            randomEventStatus_19ABA5[9 * i] = 5;
            if ( g_orion150 )   /* 1.50 020E68: sub_1E30EA - no chance of 4 */
              goto LABEL_126;
          }
          if ( byte_19ABA6[9 * i] > 4 && Random_1247A0(0x14u) == 1 )
            randomEventStatus_19ABA5[9 * i] = 4;
          goto LABEL_126;
        case 17:
          if ( randomEventStatus_19ABA5[9 * i] != 2 )
            continue;
          UpdateColony_E2A70(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i), a1);
LABEL_43:
          if ( byte_19ABA6[9 * i] > 4 && Random_1247A0(0x14u) == 1 )
            randomEventStatus_19ABA5[9 * i] = 5;
          goto LABEL_124;
        case 18:
          v24 = players_197F98[randomEventPlayer_19ABA4[9 * i]].researchTopic;
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i) = v24;
          sub_E4410((uint8_t*)players_197F98 + 3753 * randomEventPlayer_19ABA4[9 * i], v24, 1, a1);
          v25 = (uint8_t*)players_197F98;
          if ( !(g_orion150 && *Hook150_Eseg(0x23F0DD) == 1 && *(_BYTE *)(v25 + 3753 * randomEventPlayer_19ABA4[9 * i] + 48) == 1) )   /* 1.50 020F3A */
            players_197F98[randomEventPlayer_19ABA4[9 * i]].researchProgress = 0;
          if ( g_orion150 )   /* 1.50 020F59 */
            *(_BYTE *)(v25 + 3753 * randomEventPlayer_19ABA4[9 * i] + 48) = 1;
          else
          *(_BYTE *)(v25 + 3753 * randomEventPlayer_19ABA4[9 * i] + 801) = 0;
          goto LABEL_54;
        case 19:
          if ( randomEventStatus_19ABA5[9 * i] != 6 )
            goto LABEL_81;
          v27 = *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i);
          v28 = 10;
          goto LABEL_84;
        case 20:
          if ( randomEventStatus_19ABA5[9 * i] != 6 )
            goto LABEL_81;
          v27 = *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i);
          v28 = 11;
          goto LABEL_84;
        case 21:
          if ( randomEventStatus_19ABA5[9 * i] == 6 )
          {
            v27 = *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i);
            v28 = 12;
            goto LABEL_84;
          }
LABEL_81:
          if ( byte_19ABA6[9 * i] <= 4 )
            goto LABEL_92;
          v26 = 9 * i;
          goto LABEL_91;
        case 22:
          v26 = 9 * i;
          if ( randomEventStatus_19ABA5[v26] != 6 )
            goto LABEL_90;
          v27 = *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i);
          v28 = 13;
          goto LABEL_84;
        case 23:
          v26 = 9 * i;
          if ( randomEventStatus_19ABA5[v26] == 6 )
          {
            v27 = *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i);
            v28 = 14;
LABEL_84:
            sub_A16BF(v28, v27, 1u);
          }
          else
          {
LABEL_90:
            if ( byte_19ABA6[v26] > 4 )
LABEL_91:
              randomEventStatus_19ABA5[v26] = 5;
LABEL_92:
            v8 = 9 * i;
            if ( g_orion150 && *(int16_t *)((char *)&word_19ABA9 + v8) == -1 )   /* 1.50 021032: sub_1E2F83 */
            {
              if ( *(int16_t *)((char *)&randomEventTarget_19ABA7 + v8) != -1 )
              {
                if ( byte_19ABA6[v8] >= 10 && (byte_19ABA6[v8] <= 17 || byte_19ABA6[v8] > 20) )
                  randomEventStatus_19ABA5[v8] = 4;
              }
              else if ( byte_19ABA6[v8] > 20 )
                randomEventStatus_19ABA5[v8] = 5;
              else if ( byte_19ABA6[v8] >= 10 )
                randomEventStatus_19ABA5[v8] = 3;
            }
            else if ( *(int16_t *)((char *)&word_19ABA9 + v8) != -1 )
LABEL_93:
              randomEventStatus_19ABA5[v8] = 5;
          }
          break;
        case 24:
          if ( randomEventStatus_19ABA5[9 * i] == 6 )
            continue;
          for ( k = 0; k < 5; ++k )
          {
            v30 = stars_19306C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].planetIndex[k];
            if ( v30 != -1 )
            {
              v31 = (uint16_t)planets_1930D4[v30].colony;
              v32 = v31;
              if ( v31 != -1 )
              {
                *(int16_t *)((char *)&word_19ABA9 + 9 * i) -= GetColonyResearch_23B64(v31);
                UpdateColony_E2A70(v32, a1);
              }
            }
          }
          v33 = 9 * i;
          if ( *(int16_t *)((char *)&word_19ABA9 + v33) <= 0 )
            goto LABEL_111;
          if ( --byte_19ABA6[9 * i] <= 0 )
          {
            for ( m = 0; m < 5; ++m )
            {
              v35 = stars_19306C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].planetIndex[m];
              if ( v35 != -1 )
              {
                v36 = 17 * v35;
                v37 = (uint8_t*)planets_1930D4;
                *(_BYTE *)((uint8_t*)planets_1930D4 + v36 + 8) = 1;
                if ( g_orion150 )   /* 1.50 02113F: sub_1E2CBA */
                {
                  *(_BYTE *)((uint8_t*)planets_1930D4 + v36 + 16) = 0;
                  *(_BYTE *)((uint8_t*)planets_1930D4 + v36 + 11) = byte_17D81C[1];
                }
                v38 = *(int16_t *)(v37 + v36);
                if ( v38 != -1 )
                  DestroyColony_DCDAC((char *)((uint8_t*)colonies_192B18 + 361 * v38), -1);
              }
            }
            v33 = 9 * i;
LABEL_111:
            randomEventStatus_19ABA5[v33] = 5;
          }
          if ( Random_1247A0(0x14u) == 1 )
          {
            v5 = 9 * i;
            v6 = randomEventStatus_19ABA5[v5] == 5;
LABEL_25:
            if ( !v6 )
              randomEventStatus_19ABA5[v5] = 4;
          }
          continue;
        case 25:
          if ( randomEventStatus_19ABA5[9 * i] != 2 )
            continue;
          for ( n = 0; n < 5; ++n )
          {
            v40 = stars_19306C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * i)].planetIndex[n];
            if ( v40 != -1 )
            {
              v41 = planets_1930D4[v40].colony;
              if ( v41 != -1 )
                UpdateColony_E2A70(v41, a1);
            }
          }
          v42 = 9 * i;
LABEL_121:
          if ( byte_19ABA6[v42] > 4 && Random_1247A0(0x14u) == 1 )
            randomEventStatus_19ABA5[v42] = 5;
LABEL_124:
          if ( byte_19ABA6[9 * i] > 20 )
            randomEventStatus_19ABA5[9 * i] = 5;
          goto LABEL_126;
        case 26:
          if ( randomEventStatus_19ABA5[9 * i] != 2 )
            continue;
          if ( byte_19ABA6[9 * i] > 4 && Random_1247A0(0x14u) == 1 )
            randomEventStatus_19ABA5[9 * i] = 5;
          if ( byte_19ABA6[9 * i] > 20 )
            randomEventStatus_19ABA5[9 * i] = 5;
          if ( randomEventStatus_19ABA5[9 * i] != 5 )
          {
            sub_100618(randomEventPlayer_19ABA4[9 * i], a1);
            v43 = sub_22D57(byte_180E84[i]);   /* wave 184: 212AE result */
            randomEventPlayer_19ABA4[9 * i] = v43;
          }
LABEL_126:
          ++byte_19ABA6[9 * i];
          continue;
        case 27:
          v42 = 9 * i;
          if ( randomEventStatus_19ABA5[v42] != 2 )
            continue;
          goto LABEL_121;
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
LABEL_54:
          v8 = 9 * i;
          goto LABEL_93;
        default:
          continue;
      }
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19ABA7: using guessed type int16_t randomEventTarget_19ABA7;
// 19ABA9: using guessed type int16_t word_19ABA9;
// 19ABAB: using guessed type int16_t word_19ABAB;
// 19AC50: using guessed type char byte_19AC50;


//----- (00021371) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
void ShowEventMessage_21371(int a1, int a2)
{
  uint16_t v2; // bx
  int v3; // edx
  int16_t v4; // si
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8 = 0; // eax
  int v9; // eax
  int v10; // edx
  char v11; // al
  _BOOL1 v12; // cc
  int v13; // eax
  int v14; // eax
  unsigned int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // eax
  char v19; // al
  int v20; // eax
  int v21; // eax
  int v22; // eax
  char v23; // al
  int v24; // eax
  int v25; // eax
  char v26; // al
  int v27; // eax
  int v28; // edx
  int16_t v29; // si
  int16_t v30; // si
  hr_int128_t v31; // [esp-28h] [ebp-80h]
  int v32; // [esp+0h] [ebp-58h] BYREF
  int v33; // [esp+4h] [ebp-54h]
  hr_int128_t v34; // [esp+8h] [ebp-50h]
  int64_t v35; // [esp+18h] [ebp-40h]
  int v36; // [esp+20h] [ebp-38h]
  int v37; // [esp+24h] [ebp-34h]
  int v38; // [esp+28h] [ebp-30h]
  int v39; // [esp+2Ch] [ebp-2Ch]
  int v40; // [esp+30h] [ebp-28h]
  int v41; // [esp+34h] [ebp-24h]
  int v42; // [esp+38h] [ebp-20h]
  int v43; // [esp+3Ch] [ebp-1Ch]
  int v44; // [esp+40h] [ebp-18h]
  int v45; // [esp+44h] [ebp-14h]
  int v46; // [esp+48h] [ebp-10h]
  int v47; // [esp+4Ch] [ebp-Ch]
  int v48; // [esp+50h] [ebp-8h]
  int64_t var4; // [esp+54h] [ebp-4h] OVERLAPPED

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  v3 = 9 * (int16_t)a1;
  v42 = a1;
  LOWORD(a1) = randomEventPlayer_19ABA4[v3];
  v4 = -1;
  v39 = a1;
  v5 = v2;
  switch ( v2 )
  {
    case 0u:
      v6 = 9 * (int16_t)v2;
      LOWORD(v6) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v6);
      v40 = v6;
      v4 = 0;
      v47 = 0;
      if ( *(int16_t *)((char *)&word_19ABA9 + 9 * (int16_t)v2) )
      {
        v7 = 9 * (int16_t)v2;
        LOWORD(v7) = *(int16_t *)((char *)&word_19ABA9 + v7);
        v4 = 1;
        v47 = v7;
      }
      goto LABEL_97;
    case 1u:
LABEL_213ED:
      HIWORD(v8) = HIWORD(planets_1930D4);
      LOWORD(v8) = (uint16_t)planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2)].colony;
      v4 = 0;
      v46 = v8;
      goto LABEL_97;
    case 2u:
      v9 = 9 * (int16_t)v2;
      LOWORD(v9) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v9);
      v46 = v9;
      LOWORD(a2) = byte_19ABA6[9 * (int16_t)v2];
      v10 = 100
          * (*(int16_t *)((char *)&word_19ABAB + 9 * (int16_t)v2) - *(int16_t *)((char *)&word_19ABA9 + 9 * (int16_t)v2));
      v38 = *(int16_t *)((char *)&word_19ABAB + 9 * (int16_t)v2);
      LODWORD(var4) = v10 / v38;
      v11 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v11 >= 5u )
      {
        if ( (uint8_t)v11 > 5u )
          goto LABEL_7;
        v12 = *(int16_t *)((char *)&word_19ABA9 + 9 * (int16_t)v2) <= 0;
LABEL_13:
        if ( !v12 )
        {
LABEL_28:
          v4 = 3;
          goto LABEL_97;
        }
        goto LABEL_86;
      }
      if ( v11 == 4 )
      {
        v4 = 1;
        if ( !*(int16_t *)((char *)&word_19ABA9 + 9 * (int16_t)v2) )
          v4 = -1;
      }
      goto LABEL_97;
    case 3u:
      v13 = 9 * (int16_t)v2;
      a2 = v13;
      v4 = 0;
      LOWORD(v13) = *(int16_t *)((char *)&word_19ABA9 + v13);
      LOWORD(a2) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + a2);
      goto LABEL_16;
    case 4u:
      v14 = 9 * (int16_t)v2;
      goto LABEL_18;
    case 5u:
      v14 = 9 * (int16_t)v2;
      a2 = 100;
LABEL_18:
      LOWORD(v14) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v14);
      v4 = 0;
      v44 = v14;
      goto LABEL_97;
    case 6u:
      v15 = 9 * (int16_t)v2;
      v4 = 0;
      a2 = v15;
      LOWORD(v15) = randomEventPlayer_19ABA4[v15];
      LOWORD(a2) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + a2);
      goto LABEL_96;
    case 7u:
      v16 = 9 * (int16_t)v2;
      LOWORD(v16) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v16);
      v46 = v16;
      v17 = 9 * (int16_t)v2;
      a2 = v17;
      v4 = 0;
      LOWORD(v17) = *(int16_t *)((char *)&word_19ABAB + v17);
      LOWORD(a2) = *(int16_t *)((char *)&word_19ABA9 + a2);
      LODWORD(var4) = v17;
      if ( (int16_t)a2 < 1 )
      {
        v4 = 1;
        a2 = v17;
      }
      goto LABEL_97;
    case 8u:
      v4 = 0;
      if ( *(int16_t *)((char *)&word_19ABA9 + 9 * (int16_t)v2) != -1 )
      {
        v18 = 9 * (int16_t)v2;
        LOWORD(v18) = *(int16_t *)((char *)&word_19ABA9 + v18);
        v4 = 1;
        v41 = v18;
      }
      goto LABEL_97;
    case 9u:
      v19 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v19 < 5u )
        goto LABEL_97;
      if ( (uint8_t)v19 > 5u )
        goto LABEL_27;
      goto LABEL_86;
    case 0xAu:
      if ( g_orion150 )   /* 1.50 0215D7: jmp loc_213ED (case 1) */
        goto LABEL_213ED;
      v5 = 17 * *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2);
      LOWORD(v5) = *(uint8_t *)((uint8_t*)planets_1930D4 + v5 + 2);
      goto LABEL_30;
    case 0xBu:
      v20 = 9 * (int16_t)v2;
      LOWORD(v20) = randomEventPlayer_19ABA4[v20];
      v45 = v20;
      goto LABEL_33;
    case 0xCu:
LABEL_33:
      v21 = 17 * *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2);
      if ( g_orion150 )   /* 1.50 021625: the word of the record into var_10 */
      {
        LOWORD(v21) = *(_WORD *)((uint8_t*)planets_1930D4 + v21);
        v46 = v21;
      }
      else
      {
      LOWORD(v21) = *(uint8_t *)((uint8_t*)planets_1930D4 + v21 + 2);
      v48 = v21;
      }
      v4 = 0;
      LOWORD(a2) = planets_1930D4[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2)].minerals;
      goto LABEL_97;
    case 0xEu:
      v22 = 9 * (int16_t)v2;
      LOWORD(v22) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v22);
      v48 = v22;
      v23 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v23 < 5u )
        goto LABEL_97;
      if ( (uint8_t)v23 > 5u )
        goto LABEL_36;
      goto LABEL_86;
    case 0xFu:
      v5 = 9 * (int16_t)v2;
      a2 = v5;
      v4 = 0;
      LOWORD(v5) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v5);
      LOWORD(a2) = *(int16_t *)((char *)&word_19ABA9 + a2);
      goto LABEL_31;
    case 0x10u:
      v24 = 9 * (int16_t)v2;
      LOWORD(v24) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v24);
      v46 = v24;
      a2 = 9 * (int16_t)v2;
      v11 = randomEventStatus_19ABA5[a2];
      LOWORD(a2) = *(int16_t *)((char *)&word_19ABA9 + a2);
      if ( (uint8_t)v11 < 5u )
        goto LABEL_42;
      if ( (uint8_t)v11 > 5u )
        goto LABEL_7;
      goto LABEL_86;
    case 0x11u:
      v25 = 9 * (int16_t)v2;
      LOWORD(v25) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v25);
      v46 = v25;
      v23 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v23 < 5u )
        goto LABEL_97;
      if ( (uint8_t)v23 <= 5u )
        goto LABEL_86;
LABEL_36:
      if ( v23 == 6 )
        goto LABEL_37;
      goto LABEL_97;
    case 0x12u:
      v13 = 9 * (int16_t)v2;
      LOWORD(v13) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v13);
      v4 = 0;
LABEL_16:
      v43 = v13;
      goto LABEL_97;
    case 0x13u:
      v26 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v26 < 5u )
      {
        if ( v26 == 4 && *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2) != -1 )
        {
          if ( g_orion150 )   /* 1.50 021783, 021785, 02178A, 021793: sub_1E2F08 - the colony into var_10 */
          {
            v46 = Hook150_1E2F08(9 * (int16_t)v2);
            v4 = 3;
            goto LABEL_97;
          }
          v5 = 17 * *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2);
          LOWORD(v5) = *(uint8_t *)((uint8_t*)planets_1930D4 + v5 + 2);
          v4 = 3;
LABEL_31:
          v48 = v5;
        }
        goto LABEL_97;
      }
      if ( (uint8_t)v26 > 5u )
        goto LABEL_50;
      goto LABEL_57;
    case 0x14u:
      v26 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v26 >= 5u )
      {
        if ( (uint8_t)v26 > 5u )
          goto LABEL_50;
LABEL_57:
        if ( *(int16_t *)((char *)&word_19ABA9 + 9 * (int16_t)v2) == -1 )
        {
LABEL_86:
          v4 = 2;
          goto LABEL_97;
        }
LABEL_43:
        v4 = 1;
        goto LABEL_97;
      }
      if ( v26 != 4 )
        goto LABEL_97;
LABEL_63:
      if ( *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2) == -1 )
        goto LABEL_97;
      v27 = 17 * *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2);
      v28 = (uint8_t*)planets_1930D4;
      break;
    case 0x15u:
      v26 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v26 < 5u )
        goto LABEL_69;
      if ( (uint8_t)v26 > 5u )
        goto LABEL_50;
      goto LABEL_57;
    case 0x16u:
      v26 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( (uint8_t)v26 >= 5u )
      {
        if ( (uint8_t)v26 > 5u )
          goto LABEL_50;
        goto LABEL_57;
      }
LABEL_69:
      if ( v26 != 4 || *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2) == -1 )
        goto LABEL_97;
      v28 = 17 * *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2);
      v27 = (uint8_t*)planets_1930D4;
      break;
    case 0x17u:
      v26 = randomEventStatus_19ABA5[9 * (int16_t)v2];
      if ( g_orion150 )   /* 1.50 0218A3: as case 0x16 */
      {
        if ( (uint8_t)v26 < 5u )
          goto LABEL_69;
        if ( (uint8_t)v26 > 5u )
          goto LABEL_50;
        goto LABEL_57;
      }
      if ( (uint8_t)v26 < 4u )
      {
        if ( v26 != 3 )
          goto LABEL_97;
        goto LABEL_57;
      }
      if ( (uint8_t)v26 > 4u )
      {
LABEL_50:
        if ( v26 == 6 )
        {
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2) = -1;
          goto LABEL_37;
        }
LABEL_97:
        if ( v4 != -1 )
        {
          if ( byte_199BE5 == 1 )
          {
            if ( byte_19ACF0 )
            {
              dword_19AA70 = 0;
              FormatEventMessage_21B6D(1, (int16_t)(Random_1247A0(4u) - 1), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, (char *)&unk_19AA74);   /* wave 183: asm 21A3E / 21A02 */
              byte_19ACEF = 0;
            }
            else
            {
              ShowEventScreen_2031D();
              dword_19AA70 = 0;
              FormatEventMessage_21B6D(0, (int16_t)(Random_1247A0(4u) - 1), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, (char *)&unk_19AA74);   /* wave 183: asm 21A3E / 21A02 */
            }
            sub_20400((int16_t *)a2);
          }
          ++byte_19ACF0;
          if ( byte_199BE5 == 1 )
            LoadEventPicture_203CB(v42);
          HIDWORD(v31) = (int16_t)v45;
          DWORD2(v31) = (int16_t)v43;
          DWORD1(v31) = (int16_t)v39;
          LODWORD(v31) = (int16_t)var4;
          FormatEventMessage_21B6D((int16_t)(v42 + 2), v4, (int16_t)v46, (int16_t)a2, (int16_t)var4, (int16_t)v39, (int16_t)v43,
            (int16_t)v45, (int16_t)v41, (int16_t)v44, (int16_t)v48, (int16_t)v40, (int16_t)v47,
            (char *)&unk_19AA74);   /* wave 183: asm 21A6A - eax, edx = si, ebx, ecx = di + 10 stack */
          byte_19ACEF = 0;
          if ( byte_199BE5 == 1 )
          {
            sub_20400((int16_t *)a2);
          }
          else
          {
            LoadLbxMessage_249F9(aJimtextLbx_1, 29, (char *)&v32, 40);
            sub_87698((int)&v32, (int)&unk_19AA74, (int16_t *)a2);
            ClearFields_11C2F0();
          }
        }
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x23D99 je epilog funkce */
      }
      goto LABEL_63;
    case 0x18u:
      LOWORD(v5) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v3);
      v48 = v5;
      LOWORD(v5) = *(int16_t *)((char *)&word_19ABA9 + v3);
      LODWORD(var4) = v5;
      v11 = randomEventStatus_19ABA5[v3];
      LOWORD(a2) = byte_19ABA6[v3];
      if ( (uint8_t)v11 >= 5u )
      {
        if ( (uint8_t)v11 > 5u )
        {
LABEL_7:
          if ( v11 != 6 )
            goto LABEL_97;
LABEL_37:
          v4 = 0;
          goto LABEL_97;
        }
        v12 = (int16_t)var4 <= 0;
        goto LABEL_13;
      }
LABEL_42:
      if ( v11 != 4 )
        goto LABEL_97;
      goto LABEL_43;
    case 0x19u:
      LOWORD(v5) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v3);
      v48 = v5;
      goto LABEL_84;
    case 0x1Au:
    case 0x1Bu:
LABEL_84:
      v19 = randomEventStatus_19ABA5[v3];
      if ( (uint8_t)v19 < 5u )
        goto LABEL_97;
      if ( (uint8_t)v19 <= 5u )
        goto LABEL_86;
LABEL_27:
      if ( v19 == 6 )
        goto LABEL_28;
      goto LABEL_97;
    case 0x1Cu:
      LOWORD(a2) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v3);
      LOWORD(v5) = *(int16_t *)((char *)&word_19ABA9 + v3);
LABEL_30:
      v4 = 0;
      goto LABEL_31;
    case 0x1Du:
    case 0x21u:
      goto LABEL_94;
    case 0x1Eu:
      v4 = *(int16_t *)((char *)&word_19ABA9 + v3);
      if ( v4 > 3 )
        v4 = 3;
      a2 = 9 * (int16_t)v2;
      LOWORD(a2) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + a2);
      goto LABEL_97;
    case 0x1Fu:
      v4 = *(int16_t *)((char *)&word_19ABA9 + v3);
      a2 = 0;
      goto LABEL_97;
    case 0x20u:
      v15 = Random_1247A0(4u);
      v29 = v15;
      LOWORD(v15) = randomEventPlayer_19ABA4[v3];
      v4 = v29 - 1;
      goto LABEL_96;
    case 0x22u:
      LOWORD(v5) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v3);
      v44 = v5;
LABEL_94:
      v4 = Random_1247A0(4u) - 1;
      goto LABEL_97;
    case 0x23u:
      v15 = Random_1247A0(4u);
      v30 = v15;
      LOWORD(v15) = *(int16_t *)((char *)&randomEventTarget_19ABA7 + v3);
      v4 = v30 - 1;
LABEL_96:
      v45 = v15;
      goto LABEL_97;
    default:
      goto LABEL_97;
  }
  if ( g_orion150 )   /* 1.50 021800, 021809, 02181D, 02181F, 021824, 021871: the colony into var_10, sub_1E300F */
  {
    v46 = *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2);
    v4 = 3;
    v39 = Hook150_1E300F(9 * (int16_t)v2);
    goto LABEL_97;
  }
  LOWORD(v27) = *(uint8_t *)(v28 + v27 + 2);
  v48 = v27;
  v4 = 3;
  *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * (int16_t)v2) = -1;
  goto LABEL_97;
}
// 21371: variables would overlap: ^7C.8 and stkvar "__saved_registers" ^80.24(special frame member)
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199BE5: using guessed type char byte_199BE5;
// 19AA70: using guessed type int dword_19AA70;
// 19ABA7: using guessed type int16_t randomEventTarget_19ABA7;
// 19ABA9: using guessed type int16_t word_19ABA9;
// 19ABAB: using guessed type int16_t word_19ABAB;
// 19ACEF: using guessed type char byte_19ACEF;
// 19ACF0: using guessed type char byte_19ACF0;


//----- (00021B6D) --------------------------------------------------------
// local variable allocation has failed, the output may be wrong!
/* wave 183: rewritten from asm 21B6D-2223A (sub ebp frame, Hex-Rays made 25
   fake args and wrote through a garbage pointer). Builds an event message:
   eax = message group, edx = index (LBX entry 4 * a1 + a2), ebx / ecx and 9
   stack values are the fields the control bytes 0x80-0x92 put in, last stack
   arg = output buffer (retn 28h). Group 33 appends the player ranking. */
char FormatEventMessage_21B6D(int a1, int a2, int a3, int a4, int s1, int s2, int s3, int s4,
               int s5, int s6, int s7, int s8, int s9, char *out)
{
  char fname[16];                         /* ebp+12h (arg_2), also the temp text */
  char tmp[64];
  uint8_t text[300];                      /* var_15A */
  int vals0[8];                           /* var_2E (sub_E2671) */
  int vals[8];                            /* var_E */
  int16_t ids[8];                         /* arg_22 */
  int16_t len = 0;                        /* arg_46 */
  int16_t i;                              /* arg_3E */
  int16_t n, j, k, x, x0, row;
  uint8_t *base = (uint8_t *)players_197F98;
  const char *add;
  int16_t p;

  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  a3 = (int16_t)a3;
  a4 = (int16_t)a4;
  out[0] = 0;
  strcpy(fname, "EVENTMSE.LBX");
  switch ( language_199CAE )
  {
    case 1: strcpy(fname, aEventmsgLbx); break;
    case 2: strcpy(fname, aEventmsfLbx); break;
    case 3: strcpy(fname, aEventmssLbx); break;
    case 4: strcpy(fname, aEventmsiLbx); break;
    case 5: strcpy(fname, aEventmspLbx); break;
    default: break;
  }
  LbxLoadRecordsTo_126C91((int)fname, (int16_t)(4 * a1 + a2), (int)text, 0, 1u, 300);
  for ( i = 0; i < 300 && text[i]; ++i )
  {
    add = NULL;
    switch ( text[i] )
    {
      case 0x80:
        if ( g_orion150 && *Hook150_Ecode(0x1E30E9) )   /* 1.50 021C4F: sub_1E30C9 - a3 is the colony */
        {
          *Hook150_Ecode(0x1E30E9) = 0;
          add = (const char *)GetPlanetName_77B28((int16_t)a3);
        }
        else
        add = (const char *)GetPlanetName_77B28(colonies_192B18[a3].planet);
        break;
      case 0x81:
        out[len] = 0;
        itoa(a4, tmp, 10, 0);
        add = tmp;
        break;
      case 0x82:
        out[len] = 0;
        itoa((int16_t)s1, tmp, 10, 0);
        add = tmp;
        break;
      case 0x83:
      case 0x84:
        p = (text[i] == 0x83) ? (int16_t)a4 : (int16_t)s1;
        if ( !(p > 1 || p == 0) || language_199CAE )
          continue;
        add = aS_24;   /* "s" */
        break;
      case 0x85:
        add = (const char *)(base + 3753 * (int16_t)s2 + 21);
        break;
      case 0x86:
        add = (const char *)(intptr_t)*(int *)((char *)&off_17D904 + 23 * (int16_t)s3);
        break;
      case 0x87:
        add = (const char *)(intptr_t)*(int *)((char *)&off_17D904 + 23 * a4);
        break;
      case 0x88:
        add = (const char *)(base + 3753 * (int16_t)s4 + 1);
        break;
      case 0x89:
        add = (const char *)(leaders_1930DC + 59 * (int16_t)s5);
        break;
      case 0x8A:
        add = (const char *)(base + 3753 * (int16_t)s6 + 21);
        break;
      case 0x8B:
        add = (const char *)(((uint8_t*)stars_19306C) + 113 * (int16_t)s7);
        break;
      case 0x8C:
        add = (const char *)(intptr_t)dword_192BF4[a4];
        break;
      case 0x8D:
        add = (const char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * (int16_t)s8);
        break;
      case 0x8E:
        add = (const char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * (int16_t)s9);
        break;
      case 0x8F:   /* "your" unless it is the player himself (21E73) */
        out[len] = 0;
        if ( (int16_t)s2 != currentPlayer_19999C )
        {
          LoadLbxMessage_249F9(aJimtext2Lbx_0, 61, tmp, 30);
          strcat(out, tmp);
          if ( !len )
            out[1] -= 32;
        }
        len = (int16_t)strlen(out);
        continue;
      case 0x90:
        out[len] = 0;
        if ( (int16_t)s2 == currentPlayer_19999C )
        {
          LoadLbxMessage_249F9(aJimtext2Lbx_0, 62, tmp, 30);
          strcat(out, tmp);
          if ( !len )
            out[0] -= 32;
        }
        else if ( (int16_t)s2 >= 0 )
        {
          strcat(out, (const char *)(base + 3753 * (int16_t)s2 + 21));
        }
        len = (int16_t)strlen(out);
        continue;
      case 0x91:
        out[len] = 0;
        if ( (int16_t)s6 != currentPlayer_19999C )
        {
          LoadLbxMessage_249F9(aJimtext2Lbx_0, 61, tmp, 30);
          strcat(out, tmp);
        }
        len = (int16_t)strlen(out);
        continue;
      case 0x92:
        out[len] = 0;
        if ( (int16_t)s6 == currentPlayer_19999C )
        {
          LoadLbxMessage_249F9(aJimtext2Lbx_0, 62, tmp, 30);
          strcat(out, tmp);
        }
        else if ( (int16_t)s6 >= 0 )
        {
          strcat(out, (const char *)(base + 3753 * (int16_t)s6 + 21));
        }
        len = (int16_t)strlen(out);
        continue;
      default:
        out[len++] = text[i];
        continue;
    }
    out[len] = 0;
    strcat(out, add);
    len = (int16_t)strlen(out);
  }
  out[len] = 0;
  if ( a1 != 33 )   /* 2204D: dec eax x2, cmp eax, 1Fh */
    return 0;
  strcat(out, asc_178B9D);
  if ( !a2 )
    sub_E2671((int)vals0);
  n = 0;
  for ( j = 0; j < numPlayers_199998; ++j )
  {
    uint8_t *pl = base + 3753 * j;
    if ( pl[36] )
      continue;
    ids[n] = j;
    switch ( (uint16_t)a2 )
    {
      case 0: vals[n] = vals0[j]; break;
      case 1: vals[n] = *(int16_t *)(pl + 166); break;
      case 2: vals[n] = *(int *)(pl + 548); break;
      case 3: vals[n] = sub_2223D(j); break;
      default: break;
    }
    ++n;
  }
  for ( j = 0; j < n; ++j )
    for ( k = 0; k < n - 1; ++k )
      if ( vals[k] < vals[k + 1] )
      {
        SwapInt_1330D2(&vals[k], &vals[k + 1]);
        SwapWord_133111(&ids[k], &ids[k + 1]);
      }
  strcat(out, byte_178B9F);
  x0 = (byte_199BE5 == 1) ? 120 : 10;
  x = x0;
  if ( n > 6 )
    n = 6;
  for ( row = 0; row < n; ++row )
  {
    sprintf(tmp, "\aX%d.%d. %s", x, row + 1, (char *)(base + 3753 * ids[row] + 21));
    strcat(out, tmp);
    if ( (row + 1) % 3 )
      x += 125;
    else
    {
      x = x0;
      strcat(out, asc_178B9D);
    }
  }
  return 0;
}
// 17D904: using guessed type _UNKNOWN *off_17D904;
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192BF4: using guessed type int dword_192BF4[];
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BE5: using guessed type char byte_199BE5;
// 199CAE: using guessed type char language_199CAE;


//----- (0002223D) --------------------------------------------------------
int sub_2223D( int a1)
{
  int v2; // edx
  int16_t i; // bx
  int v4; // eax

  v2 = 0;
  for ( i = 0; i < numShips_199994; ++i )
  {
    v4 = ((uint8_t*)ships_197F9C) + 129 * i;
    if ( *(char *)(v4 + 99) == a1 && *(char *)(v4 + 100) <= 1 )
      v2 += *(uint8_t *)(v4 + 16) + 1;
  }
  return v2;
}
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (0002230A) --------------------------------------------------------
void StartRandomEvent_2230A( int a1)
{
  int v1; // eax
  _BOOL2 v2; // cx
  int v3; // ebx
  int v4; // eax
  int v5; // eax
  int v6; // ebx
  int16_t v7; // cx
  int16_t i; // di
  int16_t v9; // ax
  int16_t v10; // ax
  int v11; // edx
  int v12; // eax
  int v13; // eax
  int16_t v14; // ax
  int16_t v15; // ax
  int16_t v16; // ax
  int16_t v17; // ax
  int16_t v18; // ax
  int v19 = 0; // edx
  int v20; // eax
  int v21; // eax
  int16_t v22; // ax
  int v23; // eax
  int v24; // ebx
  int v25; // eax
  int v26; // eax
  unsigned int v27 = 0; // eax
  int16_t v28; // ax
  int v29; // eax
  _BOOL1 v30; // cc
  int v31; // eax
  int16_t v32; // dx
  int16_t v33; // ax
  int16_t v34; // ax
  int16_t v35; // ax
  int16_t v36; // ax
  int v37; // edx
  int16_t v38; // ax
  int v39; // edx
  unsigned int v40; // eax
  unsigned int v41; // edx
  int16_t v42; // ax
  int16_t v43; // ax
  int16_t v44; // ax
  char v45; // al
  int v46; // eax
  int v47; // eax
  int v48; // eax
  int16_t v49; // dx
  int16_t v50; // ax
  int v51; // eax
  char v52; // [esp+0h] [ebp-2Ch] BYREF
  int v53; // [esp+1h] [ebp-2Bh]
  int v54; // [esp+5h] [ebp-27h]
  _WORD v55[2]; // [esp+Ch] [ebp-20h] BYREF
  unsigned int v56; // [esp+10h] [ebp-1Ch]
  int v57; // [esp+14h] [ebp-18h]
  int v58; // [esp+18h] [ebp-14h]
  int16_t v59; // [esp+1Ch] [ebp-10h]
  int16_t v60; // [esp+20h] [ebp-Ch] BYREF
  int v61; // [esp+24h] [ebp-8h]
  int v62; // [esp+28h] [ebp-4h]

  sub_245C4();
  v1 = sub_24511();
  v58 = v1;
  v2 = 0;
  if ( (int16_t)v1 != -1 )
    v2 = stardate_192FD8 - 35000 >= 50;
  if ( byte_199BDE == 1 && !v2 )
  {
    if ( stardate_192FD8 < dword_19ACE8
      || stardate_192FD8 - 35000 < 50
      || (v3 = stardate_192FD8 - dword_19ACE8, stardate_192FD8 - dword_19ACE8 < 0) )
    {
      v3 = 0;
    }
    if ( word_19ACEC < 5 )
    {
      ++word_19ACEC;
      v3 = 0;
    }
    switch ( difficulty_199CB0 )
    {
      case 0:
        v4 = v3 / 2;
        goto LABEL_18;
      case 1:
        v5 = 2 * v3;
        v6 = 3;
        goto LABEL_14;
      case 2:
        v4 = (3 * v3 - (__CFSHL__((3 * v3) >> 31, 2) + 4 * ((3 * v3) >> 31))) >> 2;
        goto LABEL_18;
      case 3:
        v5 = 4 * v3;
        v6 = 5;
LABEL_14:
        v4 = v5 / v6;
        goto LABEL_18;
      case 4:
        v4 = 5 * v3 / 6;
LABEL_18:
        v3 = v4;
        break;
      default:
        break;
    }
    if ( (int)Random_1247A0(0x200u) <= v3 )
      v2 = 1;
  }
  if ( !v2 )
LABEL_174:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x23D99 je epilog funkce */
  v7 = -1;
  for ( i = 0; ; ++i )
  {
    if ( i >= 5 || v7 != -1 )
    {
      sub_23563();
      if ( Random_1247A0(0x28u) == 1 && stardate_192FD8 - 35000 > 50 && !word_19A0E2 )
      {
        byte_19ACBC = 6;
        word_19ACC0 = Random_1247A0(4u) - 1;
      }
      goto LABEL_174;
    }
    v7 = Random_1247A0(0x1Du) - 1;
    if ( !difficulty_199CB0 && !byte_180E84[v7] )
    {
      v7 = -1;
      continue;
    }
    if ( !randomEventStatus_19ABA5[9 * v7] )
    {
      v59 = -1;
      if ( (int16_t)v58 == -1 )
      {
        if ( v7 == 9 )
          goto LABEL_34;
        if ( v7 == 24 )
          goto LABEL_34;
        v9 = sub_22D57(byte_180E84[v7]);   /* wave 184: 22479 result */
        v59 = v9;
        if ( v9 != -1 )
          goto LABEL_34;
      }
      else if ( byte_180E84[v7] == 1 )
      {
        v59 = v58;
        goto LABEL_34;
      }
    }
    v7 = -1;
LABEL_34:
    if ( g_orion150 )   /* 1.50 022496: sub_1E31D3 - the first turn of the event in word 23CD80[v7], then sub_1E31B1 */
    {
      if ( v7 != -1 )
      {
        if ( (int16_t)(stardate_192FD8 - 35000) < *(int16_t *)Hook150_Eseg(0x23CD80 + 2 * v7) )
          v7 = -1;
        else if ( IsEvent9Active_233FA() && (v7 == 2 || v7 >= 19 && v7 <= 23) )
          v7 = -1;
      }
      if ( *Hook150_Eseg(0x23F0D4) )   /* 1.50 02257F: sub_1E2EE7 - the event forced by byte 23F0D4 */
        v7 = *Hook150_Eseg(0x23F0D4) - 1;
      goto LABEL_2257F;
    }
    if ( stardate_192FD8 - 35000 < 200 && (v7 == 2 || v7 == 24) )
      v7 = -1;
    if ( v7 == 2 && !IsEvent9Active_233FA() )
      v7 = -1;
    if ( stardate_192FD8 - 35000 < 100 && v7 == 19 && !IsEvent9Active_233FA() )
      v7 = -1;
    if ( stardate_192FD8 - 35000 < 150 && v7 == 22 && !IsEvent9Active_233FA() )
      v7 = -1;
    if ( stardate_192FD8 - 35000 < 200 && v7 == 20 && !IsEvent9Active_233FA() )
      v7 = -1;
    if ( stardate_192FD8 - 35000 < 250 && v7 == 23 && !IsEvent9Active_233FA() )
      v7 = -1;
    if ( stardate_192FD8 - 35000 < 300 && v7 == 21 && !IsEvent9Active_233FA() )
      v7 = -1;
LABEL_2257F:
    if ( !v7 )
    {
      sub_58853(v59, (int)v55, &v60);
      if ( v60 < 1 )
        v7 = -1;
    }
    if ( v7 == 15 && players_197F98[v59].bc < 100 )
      v7 = -1;
    if ( v7 == 1 )
    {
      v10 = sub_2310C(v59);   /* wave 184: 225CA result */
      a1 = v10;
      if ( v10 == -1 )
        v7 = -1;
    }
    if ( v7 == 4 || v7 == 5 )
    {
      v11 = v59;
      v12 = sub_23B7D(v59);   /* wave 184: 225EE result */
      v57 = v12;
      if ( (int16_t)v12 == -1 || *(char *)((uint8_t*)players_197F98 + 3753 * v11 + (int16_t)v12 + 1575) >= 4 )
        v7 = -1;
    }
    if ( v7 == 8 )
    {
      v13 = PickRandomShip_23CED(v59);   /* wave 184: 22623 result */
      v62 = v13;
      if ( (int16_t)v13 == -1 )
        v7 = -1;
    }
    if ( v7 == 10 )
    {
      if ( (uint8_t)players_197F98[v59].traits[23] == 1 || (v14 = sub_231B4(v59), a1 = v14, v14 == -1) )
        v7 = -1;
    }
    if ( v7 == 11 )
    {
      v15 = sub_2325E(v59);
      a1 = v15;
      if ( v15 == -1 )
        v7 = -1;
    }
    if ( v7 == 12 )
    {
      v16 = sub_232BB(v59);
      a1 = v16;
      if ( v16 == -1 )
        v7 = -1;
    }
    if ( v7 == 14 && (int16_t)players_197F98[v59].totalFreighters < 4 )
      v7 = -1;
    if ( v7 == 13 )
      v7 = -1;
    if ( v7 == 16 )
    {
      v17 = sub_23DA0(v59);
      a1 = v17;
      if ( v17 == -1 )
        goto LABEL_99;
      if ( byte_19AC3E == 2 && v17 == word_19AC40 )
        v7 = -1;
      if ( (int16_t)GetColonyEvent_23E60(v17) != -1 )
LABEL_99:
        v7 = -1;
    }
    if ( v7 == 17 )
    {
      v18 = PickRandomColony_23D44(v59);
      a1 = v18;
      if ( v18 == -1 )
        goto LABEL_108;
      if ( byte_19AC35 == 2 && v18 == word_19AC37 )
        v7 = -1;
      if ( (int16_t)GetColonyEvent_23E60(v18) != -1 )
        v7 = -1;
      HIWORD(v19) = HIWORD(colonies_192B18);
      v20 = (uint8_t*)colonies_192B18 + 361 * a1;
      LOWORD(v19) = *(uint8_t *)(v20 + 10);
      v21 = 17 * *(int16_t *)(v20 + 2);
      v61 = v19;
      v22 = sub_E0B4F((int16_t *)((uint8_t*)planets_1930D4 + v21), v59);   /* wave 182: 0x22785 cmp ax, [ebp+var_8] */
      if ( (_WORD)v22 == (_WORD)v61 )
LABEL_108:
        v7 = -1;
    }
    if ( v7 == 28 )
    {
      sub_100519(v59, (int)&v52);
      if ( !v52 )
        v7 = -1;
    }
    if ( v7 == 26 || v7 == 27 )
    {
      v23 = PickRandomShip_23CED(v59);   /* wave 184: 227C2 result */
      v62 = v23;
      if ( (int16_t)v23 == -1 )
        v7 = -1;
    }
    if ( v7 != -1 )
    {
      v24 = 9 * v7;
      randomEventStatus_19ABA5[v24] = 1;
      byte_19ABA6[v24] = -1;
      *(int16_t *)((char *)&randomEventTarget_19ABA7 + v24) = -1;
      v25 = stardate_192FD8;
      *(int16_t *)((char *)&word_19ABA9 + v24) = -1;
      dword_19ACE8 = v25;
      *(int16_t *)((char *)&word_19ABAB + v24) = -1;
      word_19ACEC = 0;
      randomEventPlayer_19ABA4[v24] = v59;
      v26 = (uint16_t)v7;
      switch ( v7 )
      {
        case 0:
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v55[0];
          *(int16_t *)((char *)&word_19ABA9 + 9 * v7) = 0;
          if ( v60 <= 1 )
            continue;
          v24 = 9 * v7;
          LOWORD(v27) = v55[1];
          goto LABEL_120;
        case 1:
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = (uint16_t)colonies_192B18[a1].planet;
          continue;
        case 2:
          v28 = sub_23DA0(v59);
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v28;
          if ( *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) == -1
            || (int16_t)GetColonyEvent_23E60(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7)) != -1 )
          {
            goto LABEL_131;
          }
          *(int16_t *)((char *)&word_19ABA9 + 9 * v7) = 10 * ((uint8_t)difficulty_199CB0 + Random_1247A0(5u) + 10);
          *(int16_t *)((char *)&word_19ABAB + 9 * v7) = *(int16_t *)((char *)&word_19ABA9 + 9 * v7);
          byte_19ABA6[9 * v7] = Random_1247A0(5u) + 10 - difficulty_199CB0;
          continue;
        case 3:
          v30 = players_197F98[v59].researchProgress < 10;
          goto LABEL_135;
        case 4:
        case 5:
          v31 = 9 * v7;
          v32 = v57;
          goto LABEL_138;
        case 6:
          v32 = 100 * ((stardate_192FD8 - 35000) / 20) + 100;
          v31 = 9 * v7;
          goto LABEL_138;
        case 7:
          v33 = sub_23DA0(v59);
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v33;
          if ( *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) == -1 )
            goto LABEL_136;
          continue;
        case 8:
          v31 = 9 * v7;
          v32 = v62;
          goto LABEL_138;
        case 9:
          byte_19ABA6[9 * v7] = 0;
          continue;
        case 10:
          v24 = 9 * v7;
          v34 = (uint16_t)colonies_192B18[a1].planet;
          goto LABEL_145;
        case 11:
        case 12:
          v31 = 9 * v7;
          v32 = (uint16_t)colonies_192B18[a1].planet;
LABEL_138:
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + v31) = v32;
          continue;
        case 13:
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v62;
          *(int16_t *)((char *)&word_19ABA9 + 9 * v7) = v57;
          continue;
        case 14:
          v35 = PickRandomPlayerStar_23BEC(v59);   /* wave 184: 22AEE result */
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v35;
          if ( v35 == -1 || (int16_t)GetStarEvent_242FC(v35) != -1 )
            goto LABEL_131;
          v36 = sub_2448F(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7));
          *(int16_t *)((char *)&word_19ABA9 + 9 * v7) = v36;
          *(int16_t *)((char *)&word_19ABAB + 9 * v7) = v36;
          v30 = v36 < 1;
LABEL_135:
          if ( !v30 )
            continue;
LABEL_136:
          randomEventStatus_19ABA5[9 * v7] = 0;
LABEL_159:
          v29 = 9 * v7;
          goto LABEL_132;
        case 15:
          v37 = v59;
          v38 = PickRandomPlayerStar_23BEC(v59);   /* wave 184: 22B3C result */
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v38;
          if ( v38 == -1 )
            goto LABEL_152;
          v39 = (uint8_t*)players_197F98 + 3753 * v37;
          v56 = Random_1247A0(0x15u) + 29;
          v40 = v56 * *(_DWORD *)(v39 + 50);
          v56 = 100;
          v27 = v40 / 0x64;
          if ( g_orion150 && (int)v27 > 0x7FFF )   /* 1.50 022B8C: sub_1E29DD */
            v27 = 0x7FFF;
          goto LABEL_120;
        case 16:
          LOWORD(v26) = (uint8_t)difficulty_199CB0;
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = a1;
          v61 = 2 * v26;
          v41 = Random_1247A0(8u) + 2 * v26;
          v42 = v41 * GetColonyResearch_23B64(*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7));
          *(int16_t *)((char *)&word_19ABA9 + 9 * v7) = v42;
          *(int16_t *)((char *)&word_19ABAB + 9 * v7) = v42;
          if ( v42 < 1 )
          {
LABEL_152:
            randomEventStatus_19ABA5[9 * v7] = 0;
            randomEventPlayer_19ABA4[9 * v7] = -1;
          }
          continue;
        case 17:
          byte_19ABA6[9 * v7] = 0;
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = a1;
          continue;
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
          v43 = PickRandomPlayerStar_23BEC(v59);   /* wave 184: 22BFC result */
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v43;
          if ( v43 == -1 )
          {
            randomEventStatus_19ABA5[9 * v7] = 0;
            randomEventPlayer_19ABA4[9 * v7] = -1;
          }
          goto LABEL_159;
        case 24:
          v44 = PickRandomColonyStar_23A5F();
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v44;
          if ( v44 == -1 || (int16_t)GetStarEvent_242FC(v44) != -1 )
            goto LABEL_131;
          v45 = Random_1247A0(5u);
          *(int16_t *)((char *)&word_19ABA9 + 9 * v7) = 0;
          i = 0;
          byte_19ABA6[9 * v7] = v45 + 10 - difficulty_199CB0;
          do
          {
            v46 = stars_19306C[*(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7)].planetIndex[i];
            if ( v46 != -1 )
            {
              v47 = planets_1930D4[v46].colony;
              if ( v47 != -1 )
                *(int16_t *)((char *)&word_19ABA9 + 9 * v7) += GetColonyResearch_23B64(v47);
            }
            ++i;
          }
          while ( i < 5 );
          v48 = 9 * v7;
          v49 = *(int16_t *)((char *)&word_19ABA9 + v48) * byte_19ABA6[v48];
          *(int16_t *)((char *)&word_19ABA9 + v48) = v49;
          *(int16_t *)((char *)&word_19ABAB + v48) = v49;
          continue;
        case 25:
          v50 = PickRandomPlayerStar_23BEC(v59);   /* wave 184: 22CEC result */
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v50;
          v51 = *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7);
          byte_19ABA6[9 * v7] = 0;
          if ( v51 != -1 && (int16_t)GetStarEvent_242FC(v51) == -1 )
            continue;
LABEL_131:
          v29 = 9 * v7;
          randomEventStatus_19ABA5[v29] = 0;
LABEL_132:
          randomEventPlayer_19ABA4[v29] = -1;
          break;
        case 26:
          byte_19ABA6[9 * v7] = 0;
          continue;
        case 27:
          randomEventStatus_19ABA5[9 * v7] = 3;
          v34 = v62;
          byte_19ABA6[9 * v7] = 0;
LABEL_145:
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + v24) = v34;
          continue;
        case 28:
          *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v7) = v53;
          LOWORD(v27) = v54;
LABEL_120:
          *(int16_t *)((char *)&word_19ABA9 + v24) = v27;
          continue;
        default:
          continue;
      }
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FD8: using guessed type int stardate_192FD8;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199BDE: using guessed type char byte_199BDE;
// 199CB0: using guessed type char difficulty_199CB0;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19ABA7: using guessed type int16_t randomEventTarget_19ABA7;
// 19ABA9: using guessed type int16_t word_19ABA9;
// 19ABAB: using guessed type int16_t word_19ABAB;
// 19AC35: using guessed type char byte_19AC35;
// 19AC37: using guessed type int16_t word_19AC37;
// 19AC3E: using guessed type char byte_19AC3E;
// 19AC40: using guessed type int16_t word_19AC40;
// 19ACBC: using guessed type char byte_19ACBC;
// 19ACC0: using guessed type int16_t word_19ACC0;
// 19ACE8: using guessed type int dword_19ACE8;
// 19ACEC: using guessed type int16_t word_19ACEC;


//----- (00022D57) --------------------------------------------------------
int sub_22D57( int a1)
{
  int16_t v1; // bx
  int v2; // edx
  int v3; // eax
  int16_t m; // cx
  int v5; // edi
  int v6; // eax
  int v7; // edx
  int16_t v8; // cx
  int n; // edx
  int v10; // esi
  int16_t v11; // dx
  int16_t v12; // bx
  int v13; // eax
  uint16_t v14; // si
  int16_t ii; // dx
  int v16; // eax
  uint16_t v17; // si
  int16_t i; // cx
  int v19; // eax
  int v20; // edx
  int16_t v21; // di
  int j; // edx
  int v23; // eax
  int16_t v24; // si
  int v25; // eax
  uint16_t v26; // dx
  int16_t k; // si
  int v28; // ecx
  int64_t v29; // rax
  uint16_t v30[16]; // [esp+0h] [ebp-28h] BYREF
  int v31; // [esp+20h] [ebp-8h]
  char v32; // [esp+24h] [ebp-4h]

  v32 = a1;
  v1 = 0;
  v2 = 0;
  do
  {
    v3 = (int16_t)v2++;
    v30[v3] = 0;
    v30[v3 + 8] = -1;
  }
  while ( (int16_t)v2 < 8 );
  if ( v32 )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      v19 = 3753 * i + (uint8_t*)players_197F98;
      if ( !*(_BYTE *)(v19 + 36) )
      {
        v20 = v1;
        v30[v1++ + 8] = i;
        v30[v20] = *(_WORD *)(v19 + 166);
      }
    }
    v21 = 0;
    for ( j = 0; (int16_t)j < v1; ++j )
    {
      v23 = (uint8_t*)players_197F98 + 3753 * (int16_t)v30[(int16_t)j + 8];
      if ( v21 < *(int16_t *)(v23 + 166) )
      {
        v31 = j;
        v21 = *(_WORD *)(v23 + 166);
      }
    }
    v24 = v31;
    v12 = v1 - 1;
    while ( v24 < v12 )
    {
      v25 = v24;
      v30[v24 + 8] = v30[v24 + 9];
      v26 = v30[++v24];
      v30[v25] = v26;
    }
    for ( k = 0; k < v12; ++k )
    {
      v28 = k;
      v29 = v21 - v30[k];
      v30[v28] = ((WORD2(v29) ^ v29) - WORD2(v29)) * ((WORD2(v29) ^ v29) - WORD2(v29));
    }
  }
  else
  {
    for ( m = 0; m < numPlayers_199998; ++m )
    {
      v5 = 3753 * m;
      if ( !*(_BYTE *)(v5 + (uint8_t*)players_197F98 + 36) && !(uint16_t)sub_230B6(m) )
      {
        v6 = v1;
        v7 = (uint8_t*)players_197F98;
        v30[v1++ + 8] = m;
        v30[v6] = *(_WORD *)(v7 + v5 + 166);
      }
    }
    v8 = 32000;
    for ( n = 0; (int16_t)n < v1; ++n )
    {
      v10 = 3753 * (int16_t)v30[(int16_t)n + 8];
      if ( v8 > *(int16_t *)(v10 + (uint8_t*)players_197F98 + 166) )
      {
        v31 = n;
        v8 = *(_WORD *)(v10 + (uint8_t*)players_197F98 + 166);
      }
    }
    v11 = v31;
    v12 = v1 - 1;
    while ( v11 < v12 )
    {
      v13 = v11;
      v30[v11 + 8] = v30[v11 + 9];
      v14 = v30[++v11];
      v30[v13] = v14;
    }
    for ( ii = 0; ii < v12; ++ii )
    {
      v16 = ii;
      v17 = (v30[ii] - v8) * (v30[ii] - v8);
      v30[v16] = v17;
    }
  }
  v1 = (int16_t)v30[(int16_t)sub_586D4(v30, v12) + 8];   /* wave 184: 22F12 mov ax, [var_18 + 2*r] */
  if ( !v32 && *(_BYTE *)(intptr_t)(((uint8_t*)players_197F98) + 3753 * v1 + 2233) == 1 )
    return -1;   /* wave 184: 22F3E */
  return v1;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00022F5C) --------------------------------------------------------
/* wave 181: returns ax = var_20[sub_586D4(...)] (0x23DA8 mov ax, [ebp+eax*2+var_20]). */
int16_t sub_22F5C( int a1)
{
  int16_t v1; // bx
  int v2; // edx
  int v3; // eax
  int16_t i; // si
  int v5; // edx
  int v6 = 0; // eax
  int v7; // ecx
  int v8; // edx
  int16_t v9; // si
  int16_t j; // dx
  int v11; // eax
  int16_t v12; // dx
  int16_t v13; // bx
  int v14; // eax
  uint16_t v15; // cx
  int16_t k; // dx
  int v17; // eax
  uint16_t v18; // cx
  _WORD v19[8]; // [esp+0h] [ebp-20h]
  uint16_t v20[8]; // [esp+10h] [ebp-10h] BYREF

  v1 = 0;
  v2 = 0;
  do
  {
    v3 = (int16_t)v2++;
    v20[v3] = 0;
    v19[v3] = -1;
  }
  while ( (int16_t)v2 < 8 );
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v5 = 3753 * i + (uint8_t*)players_197F98;
    if ( !*(_BYTE *)(v5 + 36) )
    {
      v19[v1] = i;
      LOWORD(v6) = *(_WORD *)(v5 + 166);
      if ( *(_BYTE *)(v5 + 40) == 100 )
      {
        switch ( difficulty_199CB0 )
        {
          case 0:
            v6 = (int16_t)v6;
            v7 = 10;
            goto LABEL_8;
          case 1:
            v6 = (int16_t)v6;
            v7 = 5;
LABEL_8:
            v6 /= v7;
            break;
          case 3:
            LOWORD(v6) = v6 + (int16_t)v6 / 2;
            break;
          case 4:
            LOWORD(v6) = 3 * v6;
            break;
          default:
            break;
        }
      }
      if ( (uint8_t)players_197F98[i].traits[26] == 1 )
        LOWORD(v6) = (int16_t)v6 / 3;
      v8 = v1++;
      v20[v8] = v6;
    }
  }
  v9 = 32000;
  for ( j = 0; j < v1; ++j )
  {
    v11 = (uint8_t*)players_197F98 + 3753 * (int16_t)v19[j];
    if ( v9 > *(int16_t *)(v11 + 166) )
    {
      a1 = j;
      v9 = *(_WORD *)(v11 + 166);
    }
  }
  v12 = a1;
  v13 = v1 - 1;
  while ( v12 < v13 )
  {
    v14 = v12;
    v19[v12] = v19[v12 + 1];
    v15 = v20[++v12];
    v20[v14] = v15;
  }
  for ( k = 0; k < v13; ++k )
  {
    v17 = k;
    v18 = (v20[k] - v9) * (v20[k] - v9);
    v20[v17] = v18;
  }
  return v19[(int16_t)sub_586D4(v20, v13)];
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (000230B6) --------------------------------------------------------
int sub_230B6( int a1)
{
  int v1; // edx
  int16_t i; // si

  v1 = 0;
  for ( i = 0; i < 36 && !(_WORD)v1; ++i )
  {
    if ( randomEventStatus_19ABA5[9 * i] && randomEventStatus_19ABA5[9 * i] != 3 && randomEventPlayer_19ABA4[9 * i] == a1 && !byte_180E84[i] )
      v1 = 1;
  }
  return v1;
}


//----- (0002310C) --------------------------------------------------------
int sub_2310C( int a1)
{
  int16_t v2; // dx
  int16_t i; // bx
  int16_t v4; // ax
  int16_t j; // bx
  char *v6; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = -1;
  for ( i = 0; v2 == -1 && i < 200; ++i )
  {
    v4 = PickRandomColony_23D44(a1);
    if ( v4 != -1 && planets_1930D4[colonies_192B18[v4].planet].climate < 8u )
      v2 = v4;
  }
  if ( v2 == -1 )
  {
    for ( j = 0; j < numColonies_199996 && v2 == -1; ++j )
    {
      v6 = (char *)((uint8_t*)colonies_192B18 + 361 * j);
      if ( *v6 == a1 && planets_1930D4[*((int16_t *)v6 + 1)].climate < 8u )
        v2 = j;
    }
  }
  return v2;   /* wave 184: 231AD mov eax, edx */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000231B4) --------------------------------------------------------
int sub_231B4( int a1)
{
  int16_t v2; // dx
  int16_t i; // bx
  int16_t v4; // ax
  int16_t j; // bx
  char *v6; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = -1;
  for ( i = 0; v2 == -1 && i < 200; ++i )
  {
    v4 = sub_23DA0(a1);
    if ( v4 != -1 && planets_1930D4[colonies_192B18[v4].planet].climate > 1u )
      v2 = v4;
  }
  if ( v2 == -1 )
  {
    for ( j = 0; j < numColonies_199996 && v2 == -1; ++j )
    {
      v6 = (char *)((uint8_t*)colonies_192B18 + 361 * j);
      if ( *v6 == a1 && planets_1930D4[*((int16_t *)v6 + 1)].climate > 1u )
        v2 = j;
    }
  }
  return v2;   /* wave 184: 231AD mov eax, edx */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199996: using guessed type int16_t numColonies_199996;


//----- (0002325E) --------------------------------------------------------
int sub_2325E( int a1)
{
  int16_t v2; // dx
  int16_t i; // bx
  int16_t v4; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = -1;
  for ( i = 0; v2 == -1 && i < 200; ++i )
  {
    v4 = sub_23DA0(a1);   /* 2328B mov esi, eax */
    if ( v4 != -1 && planets_1930D4[colonies_192B18[v4].planet].minerals > 3u )
      v2 = v4;
  }
  return v2;   /* wave 184: 23272 jnz 231AD (mov eax, edx) */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000232BB) --------------------------------------------------------
int sub_232BB( int a1)
{
  int16_t v2; // dx
  int16_t i; // bx
  int16_t v4; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = -1;
  for ( i = 0; v2 == -1 && i < 200; ++i )
  {
    v4 = PickRandomColony_23D44(a1);
    if ( v4 != -1 && planets_1930D4[colonies_192B18[v4].planet].minerals < 4u )
      v2 = v4;
  }
  return v2;   /* wave 184: 232CF jnz 231AD (mov eax, edx) */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (0002332C) --------------------------------------------------------
int sub_2332C(int a1, int a2, int a3)
{
  int16_t v4; // dx
  int result; // eax

  switch ( (int16_t)a1 )
  {
    case 10:
      v4 = 19;
      goto LABEL_7;
    case 11:
      v4 = 20;
      goto LABEL_7;
    case 12:
      v4 = 21;
      goto LABEL_7;
    case 13:
      v4 = 22;
      goto LABEL_7;
    case 14:
      v4 = 23;
LABEL_7:
      randomEventPlayer_19ABA4[9 * v4] = a3;
      if ( a2 == -1 )
      {
        *(int16_t *)((char *)&word_19ABA9 + 9 * v4) = a3;
        if ( a3 == -1 )
        {
          if ( g_orion150 && byte_19ABA6[9 * v4] >= 10 && byte_19ABA6[9 * v4] <= 17 )   /* 1.50 023394, 023395, 02339A: sub_1E2F32 */
            byte_19ABA6[9 * v4] += 20;
          else
          byte_19ABA6[9 * v4] = 20;
        }
      }
      else
      {
        *(int16_t *)((char *)&randomEventTarget_19ABA7 + 9 * v4) = a2;
        if ( g_orion150 )   /* 1.50 02337D, 02337F: sub_1E2F55 - byte_19ABA6 = 10 + the owner of the colony a2 */
          byte_19ABA6[9 * v4] = *((char *)colonies_192B18 + 361 * (uint16_t)planets_1930D4[(int16_t)a2].colony) + 10;
      }
      result = 9 * v4;
      randomEventStatus_19ABA5[result] = 4;
      break;
    default:
      result = a1 - 10;
      break;
  }
  return result;
}
// 19ABA7: using guessed type int16_t randomEventTarget_19ABA7;
// 19ABA9: using guessed type int16_t word_19ABA9;


//----- (000233AB) --------------------------------------------------------
char sub_233AB( int result)
{
  byte_19ACAA = 1;
  byte_19ACA9 = result;
  return result;
}
// 19ACA9: using guessed type char byte_19ACA9;
// 19ACAA: using guessed type char byte_19ACAA;


//----- (000233B8) --------------------------------------------------------
char sub_233B8( int result)
{
  byte_19ACC5 = 1;
  byte_19ACC4 = result;
  return result;
}
// 19ACC4: using guessed type char byte_19ACC4;
// 19ACC5: using guessed type char byte_19ACC5;


//----- (000233C5) --------------------------------------------------------
char sub_233C5( int result)
{
  byte_19ACCE = 1;
  byte_19ACCD = result;
  return result;
}
// 19ACCD: using guessed type char byte_19ACCD;
// 19ACCE: using guessed type char byte_19ACCE;


//----- (000233D2) --------------------------------------------------------
char sub_233D2( int result, int a2)
{
  byte_19ACD7 = 1;
  byte_19ACD6 = result;
  word_19ACD9 = a2;
  return result;
}
// 19ACD6: using guessed type char byte_19ACD6;
// 19ACD7: using guessed type char byte_19ACD7;
// 19ACD9: using guessed type int16_t word_19ACD9;


//----- (000233E6) --------------------------------------------------------
char sub_233E6( int result, int a2)
{
  byte_19ACE0 = 1;
  byte_19ACDF = result;
  word_19ACE2 = a2;
  return result;
}
// 19ACDF: using guessed type char byte_19ACDF;
// 19ACE0: using guessed type char byte_19ACE0;
// 19ACE2: using guessed type int16_t word_19ACE2;


//----- (000233FA) --------------------------------------------------------
bool IsEvent9Active_233FA()
{
  return byte_19ABF6 == 2 || byte_19ABF6 == 4 || byte_19ABF6 == 6;
}
// 19ABF6: using guessed type char byte_19ABF6;


//----- (0002341E) --------------------------------------------------------
bool IsEvent25AtColony_2341E( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (byte_19AC86 == 2 || byte_19AC86 == 4 || byte_19AC86 == 6)
      && planets_1930D4[colonies_192B18[a1].planet].star == word_19AC88;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19AC86: using guessed type char byte_19AC86;
// 19AC88: using guessed type int16_t word_19AC88;


//----- (0002346E) --------------------------------------------------------
bool sub_2346E( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (byte_19AC23 == 2 || byte_19AC23 == 4 || byte_19AC23 == 6)
      && (((int)stars_19306C[word_19AC25].hasColony >> a1) & 1) != 0;
}
// 19306C: using guessed type int stars_19306C;
// 19AC23: using guessed type char byte_19AC23;
// 19AC25: using guessed type int16_t word_19AC25;


//----- (000234B8) --------------------------------------------------------
bool IsEvent16AtColony_234B8( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (byte_19AC35 == 2 || byte_19AC35 == 4 || byte_19AC35 == 6) && a1 == word_19AC37;
}
// 19AC35: using guessed type char byte_19AC35;
// 19AC37: using guessed type int16_t word_19AC37;


//----- (000234E5) --------------------------------------------------------
bool sub_234E5()
{
  return byte_19AC8F == 2 || byte_19AC8F == 4 || byte_19AC8F == 6;
}
// 19AC8F: using guessed type char byte_19AC8F;


//----- (00023509) --------------------------------------------------------
bool IsEvent17AtColony_23509( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (byte_19AC3E == 2 || byte_19AC3E == 4 || byte_19AC3E == 6) && a1 == word_19AC40;
}
// 19AC3E: using guessed type char byte_19AC3E;
// 19AC40: using guessed type int16_t word_19AC40;


//----- (00023536) --------------------------------------------------------
bool sub_23536( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (byte_19ABB7 == 2 || byte_19ABB7 == 4 || byte_19ABB7 == 6) && a1 == word_19ABB9;
}
// 19ABB7: using guessed type char byte_19ABB7;
// 19ABB9: using guessed type int16_t word_19ABB9;


//----- (00023563) --------------------------------------------------------
void sub_23563()
{
  int16_t v0; // di
  int v1; // eax
  int v2; // esi
  int16_t i; // bx
  uint8_t v4; // al
  int16_t v5; // ax
  int16_t k; // dx
  int v7; // ecx
  int v8; // ecx
  int16_t v9; // bx
  int16_t j; // dx
  int64_t v11; // rax
  _WORD v12[8]; // [esp+0h] [ebp-1Ch]
  int v13; // [esp+10h] [ebp-Ch]
  int v14; // [esp+14h] [ebp-8h]
  int16_t v15; // [esp+18h] [ebp-4h]

  if ( word_19ACB7 > 2 )
    goto LABEL_51;
  v0 = numStars_19999A / 2;
  v1 = 0;
  do
  {
    v2 = (int16_t)v1++;
    v12[v2] = 0;
  }
  while ( (int16_t)v1 < 8 );
  for ( i = 0; ; ++i )
  {
    if ( i >= numStars_19999A )
    {
      v9 = 0;
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        if ( v9 < (int16_t)v12[j] )
        {
          v15 = j;
          v9 = v12[j];
        }
      }
      v11 = v0 * ((int16_t)(word_19ACB7 + 1) + 1);
      if ( v9 >= (int)(v11 - (__CFSHL__(HIDWORD(v11), 2) + 4 * HIDWORD(v11))) >> 2
        || word_19ACB7 == 2 && v9 >= v0 - 2 && v9 < v0 && !word_19A0E2 )
      {
        byte_19ACB3 = 6;
        ++word_19ACB7;
        word_19ACB5 = v9;
        byte_19ACB2 = v15;
      }
LABEL_51:
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x23D99 je epilog funkce */
    }
    v4 = stars_19306C[i].hasColony;
    if ( v4 < 8u )
    {
      if ( v4 < 2u )
      {
        if ( v4 == 1 )
        {
          v5 = 0;
          goto LABEL_29;
        }
      }
      else
      {
        if ( v4 <= 2u )
        {
          v5 = 1;
          goto LABEL_29;
        }
        if ( v4 == 4 )
        {
          v5 = 2;
          goto LABEL_29;
        }
      }
    }
    else
    {
      if ( v4 <= 8u )
      {
        v5 = 3;
        goto LABEL_29;
      }
      if ( v4 < 0x20u )
      {
        if ( v4 == 16 )
        {
          v5 = 4;
          goto LABEL_29;
        }
      }
      else
      {
        if ( v4 <= 0x20u )
        {
          v5 = 5;
          goto LABEL_29;
        }
        if ( v4 >= 0x40u )
        {
          if ( v4 <= 0x40u )
          {
            v5 = 6;
            goto LABEL_29;
          }
          if ( v4 == 0x80 )
          {
            v5 = 7;
            goto LABEL_29;
          }
        }
      }
    }
    v5 = -1;
LABEL_29:
    if ( v5 != -1 )
    {
      v14 = 0;
      for ( k = 0; k < 5; ++k )
      {
        v13 = 113 * i + ((uint8_t*)stars_19306C);
        v7 = *(int16_t *)(v13 + 2 * k + 74);
        if ( v7 != -1 )
        {
          v8 = planets_1930D4[v7].colony;
          if ( v8 != -1 && !colonies_192B18[v8].isOutpost )
            v14 = 1;
        }
      }
      if ( (_WORD)v14 == 1 )
        ++v12[v5];
    }
  }
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19A0E2: using guessed type int16_t word_19A0E2;
// 19ACB2: using guessed type char byte_19ACB2;
// 19ACB3: using guessed type char byte_19ACB3;
// 19ACB5: using guessed type int16_t word_19ACB5;
// 19ACB7: using guessed type int16_t word_19ACB7;


//----- (00023780) --------------------------------------------------------
void sub_23780( int a1)
{
  int16_t v2; // dx
  int16_t i; // ax
  int16_t v4; // dx
  unsigned int v5; // esi
  int v6; // edx
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  /* wave 182: v7..v10 are one 73-byte record in the frame (ebp-4Ch) */
  _BYTE blk23780_v7[73];
#define v7 ((_BYTE *)(blk23780_v7 + 0))
#define v8 (*(int16_t *)(blk23780_v7 + 3))
#define v9 (*(char *)(blk23780_v7 + 5))
#define v10 (*(int16_t *)(blk23780_v7 + 6))

  memset(v7, 0, 73);
  v7[0] = -1;
  v7[2] = 1;
  v7[1] = a1;
  v2 = 0;
  for ( i = 0; i < 49; ++i )
  {
    if ( *(_BYTE *)(i + 361 * a1 + (uint8_t*)colonies_192B18 + 310) )
      ++v2;
  }
  v4 = colonies_192B18[a1].population + v2;
  v5 = Random_1247A0(3u);
  v6 = (int)(v4 * (v5 + Random_1247A0(3u))) / 10;
  if ( !(_WORD)v6 )
    LOWORD(v6) = 1;
  v9 = 0;
  v10 = 0;
  v8 = v6;
  sub_DD2F2((int)v7);
#undef v7
#undef v8
#undef v9
#undef v10
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (00023833) --------------------------------------------------------
void sub_23833( int a1)
{
  int v2; // ebx
  unsigned int v3; // edx
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  /* wave 182: v4..v7 are one 73-byte record in the frame (ebp-4Ch) */
  _BYTE blk23833_v4[73];
#define v4 ((_BYTE *)(blk23833_v4 + 0))
#define v5 (*(int16_t *)(blk23833_v4 + 3))
#define v6 (*(char *)(blk23833_v4 + 5))
#define v7 (*(int16_t *)(blk23833_v4 + 6))

  memset(v4, 0, 73);
  v4[0] = -1;
  v4[2] = 1;
  v5 = 1;
  v6 = 1;
  v4[1] = a1;
  v2 = colonies_192B18[a1].population;
  v3 = Random_1247A0(3u);
  v7 = (int)(v2 * (v3 + Random_1247A0(3u))) / 10;
  sub_DD2F2((int)v4);
#undef v4
#undef v5
#undef v6
#undef v7
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000238A8) --------------------------------------------------------
int sub_238A8( int a1, _WORD *a2, _WORD *a3)
{
  int16_t v4; // dx
  int16_t i; // ax
  int16_t v6; // dx
  unsigned int v7; // edi
  int v8; // edx
  int result; // eax
  a1 = (int16_t)a1;   /* eax spilled to var_54 (word ptr): read as a word */
  /* wave 182: v11..v16 are one 73-byte record in the frame (ebp-50h) */
  _BYTE blk238A8_v11[73];
#define v11 ((_BYTE *)(blk238A8_v11 + 0))
#define v12 (*(int16_t *)(blk238A8_v11 + 3))
#define v13 (*(char *)(blk238A8_v11 + 5))
#define v14 (*(int16_t *)(blk238A8_v11 + 6))
#define v15 (*(int16_t *)(blk238A8_v11 + 12))
#define v16 ((_BYTE *)(blk238A8_v11 + 14))
  int v17; // [esp+50h] [ebp-4h]

  memset(v11, 0, 73);
  v11[0] = -1;
  v11[2] = 1;
  v4 = 0;
  v11[1] = a1;
  for ( i = 0; i < 49; ++i )
  {
    v17 = 361 * a1;
    if ( *(_BYTE *)((uint8_t*)colonies_192B18 + v17 + i + 310) )
      ++v4;
  }
  v6 = colonies_192B18[a1].population + v4;
  v7 = Random_1247A0(3u);
  v8 = (int)(v6 * (v7 + Random_1247A0(2u))) / 10;
  if ( !(_WORD)v8 )
    LOWORD(v8) = 1;
  v13 = 0;
  v14 = 0;
  v12 = v8;
  sub_DD2F2((int)v11);
  *a2 = v15;
  *a3 = 0;
  result = 0;
  do
  {
    if ( v16[(int16_t)result] == 1 )
      ++*a3;
    ++result;
  }
  while ( (int16_t)result < 49 );
  return result;
#undef v11
#undef v12
#undef v13
#undef v14
#undef v15
#undef v16
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (00023988) --------------------------------------------------------
int sub_23988( int a1, int a2)
{
  int16_t v2; // si
  int v3; // ebx
  int v4; // ecx
  int16_t v5; // dx

  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  v2 = -1;
  v3 = 0;
  v4 = -1;
  while ( (int16_t)v3 < numColonies_199996 )
  {
    if ( (int8_t)colonies_192B18[(int16_t)v3].owner == a1 )
    {
      v5 = sub_239E8(v3, a2);
      if ( v5 < v2 || v2 == -1 )
      {
        v2 = v5;
        v4 = v3;
      }
    }
    ++v3;
  }
  return v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000239E8) --------------------------------------------------------
int sub_239E8( int a1, int a2)
{
  int v2; // eax
  int16_t v3; // bx
  int16_t v4; // cx
  int v5; // eax
  int16_t v6; // si
  int64_t v7; // rax
  int v8; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 113 * planets_1930D4[colonies_192B18[a1].planet].star + ((uint8_t*)stars_19306C);
  v3 = *(_WORD *)(v2 + 15);
  v4 = *(_WORD *)(v2 + 17);
  v5 = ((uint8_t*)ships_197F9C) + 129 * a2;
  v6 = *(_WORD *)(v5 + 105);
  v7 = v3 - *(int16_t *)(v5 + 103);
  v8 = ((HIDWORD(v7) ^ v7) - HIDWORD(v7)) * ((HIDWORD(v7) ^ v7) - HIDWORD(v7));
  LODWORD(v7) = abs32(v4 - v6);
  return v8 + v7 * v7;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;


//----- (00023A5F) --------------------------------------------------------
int PickRandomColonyStar_23A5F()
{
  int16_t v0; // di
  int16_t v1; // si
  int16_t v2; // dx
  int16_t i; // bx
  int v4; // eax
  int v5; // eax
  int v6; // eax

  v0 = 0;
  v1 = 0;
  v2 = Random_1247A0(numStars_19999A) - 1;
  while ( !v0 && v1 < 1000 )
  {
    if ( stars_19306C[v2].hasColony )
    {
      for ( i = 0; i < 5; ++i )
      {
        v4 = stars_19306C[v2].planetIndex[i];
        if ( v4 != -1 )
        {
          v5 = planets_1930D4[v4].colony;
          if ( v5 != -1 )
          {
            v6 = (uint8_t*)colonies_192B18 + 361 * v5;
            if ( !*(_BYTE *)(v6 + 6) && !*(_BYTE *)(v6 + 319) )
              v0 = 1;
          }
        }
      }
    }
    else
    {
      v2 = Random_1247A0(numStars_19999A) - 1;
    }
    ++v1;
  }
  if ( v1 > 990 )   /* wave 184: 23B13 cmp si, 3DEh; jle 231AD */
    v2 = -1;
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00023B28) --------------------------------------------------------
int sub_23B28( int a1)
{
  int v2; // edx
  int16_t v3; // bx
  int v4; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    v4 = ((uint8_t*)ships_197F9C) + 129 * v3;
    if ( a1 == *(_WORD *)(v4 + 101) && !*(_BYTE *)(v4 + 100) )
    {
      LOWORD(v4) = *(uint8_t *)(v4 + 16);
      v2 += v4 + 1;
    }
    if ( ++v3 >= 500 )
      return v2;   /* wave 181: tail loc_2227B `mov     eax, edx` */
  }
}
// 197F9C: using guessed type int ships_197F9C;


//----- (00023B64) --------------------------------------------------------
int16_t GetColonyResearch_23B64( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return colonies_192B18[a1].totalResearch;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (00023B7D) --------------------------------------------------------
int sub_23B7D( int a1)
{
  int v1; // esi
  int16_t i; // bx
  int v2; // ecx - the picked player

  v1 = 0;
  v2 = -1;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( !players_197F98[i].eliminated
      && (uint16_t)GetBit_1276F0((uint8_t*)players_197F98 + 3753 * a1 + 1412, i)
      && i != a1
      && Random_1247A0((int16_t)++v1) == 1 )
    {
      v2 = i;   /* wave 184: 23BD9 mov ecx, ebx */
    }
  }
  return v2;   /* wave 184: 23BE5 mov eax, ecx */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00023BEC) --------------------------------------------------------
int PickRandomPlayerStar_23BEC( int a1)
{
  int16_t v1; // si
  int16_t i; // dx
  int16_t j; // bx
  int v4; // eax
  int v5; // eax
  char *v6; // eax
  int v7; // edi - the picked star

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  v7 = -1;
  v1 = 0;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    if ( stars_19306C[i].owner == a1 )
    {
      for ( j = 0; j < 5; ++j )
      {
        v4 = stars_19306C[i].planetIndex[j];
        if ( v4 != -1 )
        {
          v5 = planets_1930D4[v4].colony;
          if ( v5 != -1 )
          {
            v6 = (char *)((uint8_t*)colonies_192B18 + 361 * v5);
            if ( !v6[6] && *v6 == a1 )
            {
              if ( !++v1 || Random_1247A0(v1) == 1 )   /* wave 184: 23C72 inc si; jz */
                v7 = i;
            }
          }
        }
      }
    }
  }
  return v7;   /* wave 184: 23C9A mov eax, edi */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00023CA1) --------------------------------------------------------
int sub_23CA1( int a1)
{
  int v2; // esi
  int16_t v3; // dx
  int v4; // eax
  int v5; // ebx - the picked index (no caller in the original)

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 0;
  v5 = -1;
  for ( v3 = 0; v3 < 67; ++v3 )
  {
    v4 = leaders_1930DC + 59 * v3;
    if ( (int16_t)a1 == *(char *)(v4 + 58) && *(char *)(v4 + 57) >= 0 && Random_1247A0((int16_t)++v2) == 1 )
      v5 = v3;   /* wave 184: 23CDD mov ebx, edx */
  }
  return v5;   /* wave 184: 23CE6 mov eax, ebx */
}
// 1930DC: using guessed type int leaders_1930DC;


//----- (00023CED) --------------------------------------------------------
int PickRandomShip_23CED( int a1)
{
  int v2; // ebx
  int16_t i; // dx
  int v4; // eax
  int v5; // esi - the picked ship

  v2 = 0;
  v5 = -1;
  for ( i = 0; i < numShips_199994; ++i )
  {
    v4 = ((uint8_t*)ships_197F9C) + 129 * i;
    if ( (int16_t)a1 == *(char *)(v4 + 99) && *(_BYTE *)(v4 + 100) <= 1u && Random_1247A0((int16_t)++v2) == 1 )
      v5 = i;   /* wave 184: 23D34 mov esi, edx */
  }
  return v5;   /* wave 184: 23D40 mov eax, esi */
}
// 197F9C: using guessed type int ships_197F9C;
// 199994: using guessed type int16_t numShips_199994;


//----- (00023D44) --------------------------------------------------------
int PickRandomColony_23D44( int a1)
{
  int v2; // esi
  int v3; // ebx
  int i; // edx
  int v6; // [esp+0h] [ebp-4h]

  v2 = -1;
  v3 = 0;
  for ( i = 0; (int16_t)i < numColonies_199996; ++i )
  {
    v6 = 361 * (int16_t)i;
    if ( a1 == *(char *)(v6 + (uint8_t*)colonies_192B18) && !*(_BYTE *)(v6 + (uint8_t*)colonies_192B18 + 6) && Random_1247A0((int16_t)++v3) == 1 )
      v2 = i;
  }
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (00023DA0) --------------------------------------------------------
int sub_23DA0( int a1)
{
  int v2; // ebx
  int16_t i; // dx
  char *v4; // eax
  int v5; // esi - the picked colony

  v2 = 0;
  v5 = -1;
  for ( i = 0; i < numColonies_199996; ++i )
  {
    v4 = (char *)(361 * i + (uint8_t*)colonies_192B18);
    if ( (int16_t)a1 == *v4 && !v4[319] && !v4[6] && Random_1247A0((int16_t)++v2) == 1 )
      v5 = i;   /* 23DF0 mov esi, edx */
  }
  return v5;   /* wave 184: 23DFC jmp 23D97 (mov eax, esi) */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (00023DFE) --------------------------------------------------------
bool IsColonyResearchBlocked_23DFE( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (byte_19AC35 == 2 || byte_19AC35 == 6) && a1 == word_19AC37
      || (byte_19AC7D == 2 || byte_19AC7D == 6)
      && planets_1930D4[colonies_192B18[a1].planet].star == word_19AC7F;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19AC35: using guessed type char byte_19AC35;
// 19AC37: using guessed type int16_t word_19AC37;
// 19AC7D: using guessed type char byte_19AC7D;
// 19AC7F: using guessed type int16_t word_19AC7F;


//----- (00023E60) --------------------------------------------------------
int GetColonyEvent_23E60( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( (byte_19ABB7 == 2 || byte_19ABB7 == 4 || byte_19ABB7 == 6) && a1 == word_19ABB9 )
    return 2;
  if ( (byte_19AC35 == 2 || byte_19AC35 == 4 || byte_19AC35 == 6) && a1 == word_19AC37 )
    return 16;
  if ( (byte_19AC3E == 2 || byte_19AC3E == 4 || byte_19AC3E == 6) && a1 == word_19AC40 )
    return 17;
  if ( (byte_19AC86 == 2 || byte_19AC86 == 4 || byte_19AC86 == 6)
    && planets_1930D4[colonies_192B18[a1].planet].star == word_19AC88 )
  {
    return 25;
  }
  if ( (byte_19AC23 == 2 || byte_19AC23 == 4 || byte_19AC23 == 6)
    && planets_1930D4[colonies_192B18[a1].planet].star == word_19AC25 )
  {
    return 14;
  }
  if ( (byte_19AC7D == 2 || byte_19AC7D == 4 || byte_19AC7D == 6)
    && planets_1930D4[colonies_192B18[a1].planet].star == word_19AC7F )
  {
    return 24;
  }
  return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19ABB7: using guessed type char byte_19ABB7;
// 19ABB9: using guessed type int16_t word_19ABB9;
// 19AC23: using guessed type char byte_19AC23;
// 19AC25: using guessed type int16_t word_19AC25;
// 19AC35: using guessed type char byte_19AC35;
// 19AC37: using guessed type int16_t word_19AC37;
// 19AC3E: using guessed type char byte_19AC3E;
// 19AC40: using guessed type int16_t word_19AC40;
// 19AC7D: using guessed type char byte_19AC7D;
// 19AC7F: using guessed type int16_t word_19AC7F;
// 19AC86: using guessed type char byte_19AC86;
// 19AC88: using guessed type int16_t word_19AC88;


//----- (0002401F) --------------------------------------------------------
void EndColonyEvents_2401F( int a1)
{
  int16_t v5; // bx
  int16_t i; // dx
  int16_t v7; // si
  int16_t j; // dx
  int16_t v9; // si
  int16_t v10; // bx
  int16_t k; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( (byte_19ABB7 == 2 || byte_19ABB7 == 4 || byte_19ABB7 == 6) && a1 == word_19ABB9 )
  {
    byte_19ABB7 = 3;
    byte_19ABB6 = -1;
  }
  if ( (byte_19AC35 == 2 || byte_19AC35 == 4 || byte_19AC35 == 6) && a1 == word_19AC37 )
  {
    byte_19AC35 = 3;
    byte_19AC34 = -1;
  }
  if ( (byte_19AC3E == 2 || byte_19AC3E == 4 || byte_19AC3E == 6) && a1 == word_19AC40 )
  {
    byte_19AC3E = 3;
    byte_19AC3D = -1;
  }
  if ( (byte_19AC86 == 2 || byte_19AC86 == 4 || byte_19AC86 == 6)
    && planets_1930D4[colonies_192B18[a1].planet].star == word_19AC88 )
  {
    v5 = 0;
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( (((int)*(uint8_t *)(((uint8_t*)stars_19306C)
                                     + 113
                                     * planets_1930D4[colonies_192B18[a1].planet].star
                                     + 56) >> i)
          & 1) != 0 )
        ++v5;
    }
    if ( v5 < 2 )
    {
      byte_19AC86 = 3;
      byte_19AC85 = -1;
    }
  }
  if ( (byte_19AC23 == 2 || byte_19AC23 == 4 || byte_19AC23 == 6)
    && planets_1930D4[colonies_192B18[a1].planet].star == word_19AC25 )
  {
    v7 = 0;
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      if ( (((int)*(uint8_t *)(((uint8_t*)stars_19306C)
                                     + 113
                                     * planets_1930D4[colonies_192B18[a1].planet].star
                                     + 56) >> j)
          & 1) != 0 )
        ++v7;
    }
    if ( v7 < 2 )
    {
      byte_19AC23 = 3;
      byte_19AC22 = -1;
    }
  }
  if ( byte_19AC7D == 2 || byte_19AC7D == 4 || byte_19AC7D == 6 )
  {
    v9 = planets_1930D4[colonies_192B18[a1].planet].star;
    if ( v9 == word_19AC7F )
    {
      v10 = 0;
      for ( k = 0; k < numPlayers_199998; ++k )
      {
        if ( (((int)stars_19306C[v9].hasColony >> k) & 1) != 0 )
          ++v10;
      }
      if ( v10 < 2 )
      {
        byte_19AC7D = 3;
        byte_19AC7C = -1;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x23D9A je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199998: using guessed type int16_t numPlayers_199998;
// 19ABB6: using guessed type char byte_19ABB6;
// 19ABB7: using guessed type char byte_19ABB7;
// 19ABB9: using guessed type int16_t word_19ABB9;
// 19AC22: using guessed type char byte_19AC22;
// 19AC23: using guessed type char byte_19AC23;
// 19AC25: using guessed type int16_t word_19AC25;
// 19AC34: using guessed type char byte_19AC34;
// 19AC35: using guessed type char byte_19AC35;
// 19AC37: using guessed type int16_t word_19AC37;
// 19AC3D: using guessed type char byte_19AC3D;
// 19AC3E: using guessed type char byte_19AC3E;
// 19AC40: using guessed type int16_t word_19AC40;
// 19AC7C: using guessed type char byte_19AC7C;
// 19AC7D: using guessed type char byte_19AC7D;
// 19AC7F: using guessed type int16_t word_19AC7F;
// 19AC85: using guessed type char byte_19AC85;
// 19AC86: using guessed type char byte_19AC86;
// 19AC88: using guessed type int16_t word_19AC88;


//----- (000242CF) --------------------------------------------------------
bool IsEvent25AtStar_242CF( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (byte_19AC86 == 2 || byte_19AC86 == 4 || byte_19AC86 == 6) && a1 == word_19AC88;
}
// 19AC86: using guessed type char byte_19AC86;
// 19AC88: using guessed type int16_t word_19AC88;


//----- (000242FC) --------------------------------------------------------
int GetStarEvent_242FC( int a1)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( (byte_19ABB7 == 2 || byte_19ABB7 == 4 || byte_19ABB7 == 6)
    && planets_1930D4[colonies_192B18[word_19ABB9].planet].star == a1 )
  {
    return 2;
  }
  if ( (byte_19AC35 == 2 || byte_19AC35 == 4 || byte_19AC35 == 6)
    && planets_1930D4[colonies_192B18[word_19AC37].planet].star == a1 )
  {
    return 16;
  }
  if ( (byte_19AC3E == 2 || byte_19AC3E == 4 || byte_19AC3E == 6)
    && planets_1930D4[colonies_192B18[word_19AC40].planet].star == a1 )
  {
    return 17;
  }
  if ( (byte_19AC86 == 2 || byte_19AC86 == 4 || byte_19AC86 == 6) && a1 == word_19AC88 )
    return 25;
  if ( (byte_19AC23 == 2 || byte_19AC23 == 4 || byte_19AC23 == 6) && a1 == word_19AC25 )
    return 14;
  if ( (byte_19AC7D == 2 || byte_19AC7D == 4 || byte_19AC7D == 6) && a1 == word_19AC7F )
    return 24;
  return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19ABB7: using guessed type char byte_19ABB7;
// 19ABB9: using guessed type int16_t word_19ABB9;
// 19AC23: using guessed type char byte_19AC23;
// 19AC25: using guessed type int16_t word_19AC25;
// 19AC35: using guessed type char byte_19AC35;
// 19AC37: using guessed type int16_t word_19AC37;
// 19AC3E: using guessed type char byte_19AC3E;
// 19AC40: using guessed type int16_t word_19AC40;
// 19AC7D: using guessed type char byte_19AC7D;
// 19AC7F: using guessed type int16_t word_19AC7F;
// 19AC86: using guessed type char byte_19AC86;
// 19AC88: using guessed type int16_t word_19AC88;


//----- (0002448F) --------------------------------------------------------
int16_t sub_2448F( int a1)
{
  int v2 = 0; // eax
  int16_t i; // dx

  LOWORD(v2) = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( (((int)stars_19306C[a1].hasColony >> i) & 1) != 0 )
      LOWORD(v2) = (uint16_t)players_197F98[i].usedCommandPoints + v2;
  }
  switch ( difficulty_199CB0 )
  {
    case 0:
      v2 = (int16_t)v2;
      goto LABEL_8;
    case 1:
      v2 = 2 * (int16_t)v2;
      goto LABEL_8;
    case 2:
      v2 = 3 * (int16_t)v2;
      goto LABEL_8;
    case 4:
      v2 = 4 * (int16_t)v2;
LABEL_8:
      v2 /= 5;
      break;
    default:
      break;
  }
  if ( (int16_t)v2 < 5 )
    LOWORD(v2) = 0;
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00024511) --------------------------------------------------------
int sub_24511()
{
  int16_t v0; // cx
  int16_t v1; // si
  int16_t i; // bx
  int v3; // edi
  int v4; // eax
  int v5; // edx

  if ( byte_199BDE )
  {
    if ( byte_199CAF )
      v0 = 8;
    else
      v0 = 6;
  }
  else if ( byte_199CAF )
  {
    v0 = 12;
  }
  else
  {
    v0 = 10;
  }
  v1 = -1;
  for ( i = 0; i < numPlayers_199998 && v1 == -1; ++i )
  {
    v3 = 3753 * i;
    v4 = v3 + (uint8_t*)players_197F98;
    if ( !*(_BYTE *)(v3 + (uint8_t*)players_197F98 + 36) && *(_BYTE *)(v4 + 2233) == 1 )
    {
      v5 = *(int16_t *)(v4 + 3699) / v0;
      if ( (int)Random_1247A0(0x3E8u) <= v5 )
      {
        v1 = i;
        *(_WORD *)(v3 + (uint8_t*)players_197F98 + 3699) = 0;
      }
    }
  }
  return v1;   /* wave 181: tail loc_23D97 `mov     eax, esi` */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199BDE: using guessed type char byte_199BDE;
// 199CAF: using guessed type char byte_199CAF;


//----- (000245C4) --------------------------------------------------------
void sub_245C4()
{
  int16_t i; // dx
  int v1; // eax

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = 3753 * i + (uint8_t*)players_197F98;
    if ( !*(_BYTE *)(v1 + 36) && *(_BYTE *)(v1 + 2233) == 1 )
      ++*(_WORD *)(v1 + 3699);
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000245FD) --------------------------------------------------------
int16_t sub_245FD(int16_t *a1)
{
  int16_t result; // ax
  int16_t i; // ax
  int16_t j; // dx
  int v4; // ecx

  result = IsMemPoolReady_110B5C();
  if ( result != 1 )
  {
    sub_121C24(0, 0, (uint8_t)language_199CAE, (int)&unk_178BB0);
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( players_197F98[i].objective == 100 )
      {
        for ( j = 0; j < numPlayers_199998; ++j )
        {
          v4 = j;
          *(_BYTE *)(v4 + 3753 * i + (uint8_t*)players_197F98 + 1412) = 1;
        }
      }
    }
    return sub_2490D(a1);
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CAE: using guessed type char language_199CAE;


