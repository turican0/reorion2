#include <stdarg.h>
#include "orion_common.h"

/* main screen and star map (0x82348 - 0x8BC03) */

//----- (00082348) --------------------------------------------------------
_DWORD *AllocMainScreenBuffers_82348()
{
  int v0; // eax
  _DWORD *result; // eax

  dword_1933F4 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 76000);
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  v0 = GetPictureBufferSize_12DAA4(60, 60);
  result = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v0);
  dword_1932D0 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1932D0: using guessed type int dword_1932D0;
// 1933F4: using guessed type int dword_1933F4;


//----- (0008238B) --------------------------------------------------------
int16_t sub_8238B( int a1, int a2)
{
  int16_t v4; // cx
  int16_t v5; // dx
  int16_t v6; // ax
  int16_t v7; // ax
  int16_t v8; // ax
  int16_t v9; // ax
  int16_t v10; // ax
  int16_t v11; // ax
  int16_t result; // ax

  v4 = mapOriginX_19998C;
  v5 = mapOriginY_199990;
  mapOriginX_19998C = a1 - ScaleFromMapScale_7927F(253);   /* wave 182: 0x82392 */
  mapOriginY_199990 = a2 - ScaleFromMapScale_7927F(200);
  if ( mapOriginX_19998C < 0 )
    mapOriginX_19998C = 0;
  v8 = ScaleFromMapScale_7927F(506);
  if ( mapOriginX_19998C > mapMaxX_199A0C - v8 )
    mapOriginX_19998C = mapMaxX_199A0C - ScaleFromMapScale_7927F(506);
  if ( mapOriginY_199990 < 0 )
    mapOriginY_199990 = 0;
  v10 = ScaleFromMapScale_7927F(400);
  if ( mapOriginY_199990 > mapMaxY_199A0A - v10 )
    mapOriginY_199990 = mapMaxY_199A0A - ScaleFromMapScale_7927F(400);
  result = mapOriginX_19998C - v4;
  if ( mapOriginX_19998C != v4 || mapOriginY_199990 != v5 )
    result = sub_8590A(v4, v5, 1);
  byte_199F28 = 1;
  return result;
}
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199F28: using guessed type char byte_199F28;


//----- (0008249C) --------------------------------------------------------
int sub_8249C(int16_t *a1)
{
  int v1; // ebx
  int v2; // edx
  int16_t v3; // ax
  int v4; // eax
  int v5 = 0; // eax

  v1 = planets_1930D4[(int16_t)players_197F98[currentPlayer_19999C].homePlayerId].star;
  v2 = (int16_t)sub_923D0();
  v3 = sub_923CA();
  EnterHomeStarName_922A2(v3, v2, v1);
  ClearFields_11C2F0();
  v4 = ResetMainScreenFields_89F8A();
  InitCheatCodes_81D15(v4, v2);
  sub_81D73();
  SetPageOff_124D41();
  LOWORD(v5) = DrawMainScreen_84E9D();
  TogglePagesWithAudio_1077D(0, v2, v1, a1);
  return AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 1);
}
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0008250C) --------------------------------------------------------
int ProcessAudienceRequests_8250C(int16_t *a1)
{
  int16_t v1; // dx
  int v2; // ecx
  int v3; // ebx
  uint16_t v4; // ax

  v1 = PickAudienceRequester_FA5CE();
  v2 = 0;
  v3 = 0;
  while ( v1 != -1 )
  {
    if ( (int16_t)v3 > 0 )
      sub_8A6C2();
    v2 = 1;
    v4 = HandleAudienceRequest_8354E(v1, v3, a1);   /* wave 182: 0x8253B cmp ax, 2 */
    if ( v4 < 2u )
    {
      if ( v4 == 1 )
      {
        byte_19C1A2 = 1;
        sub_FA623(v1, a1);
      }
    }
    else if ( v4 <= 2u )
    {
      sub_FA728(v1);
    }
    else if ( v4 == 3 )
    {
      sub_FA774(v1);
    }
    v1 = PickAudienceRequester_FA5CE();
    ++v3;
  }
  return v2;
}
// 19C1A2: using guessed type char byte_19C1A2;


//----- (000825A8) --------------------------------------------------------
void sub_825A8(int a1, _WORD *a2, int a3, int a4)
{
  int16_t v5; // di
  int v6; // ebx
  int16_t v7; // bx
  char v8; // al
  uint16_t v9; // ax
  char *v10; // edx
  char *v11; // eax
  uint16_t v12; // ax
  char v13[200]; // [esp+0h] [ebp-11Ch] BYREF
  char v14[80]; // [esp+C8h] [ebp-54h] BYREF
  int v15; // [esp+118h] [ebp-4h] BYREF

  v5 = -1;
  if ( (int16_t)a1 != -1110 )
  {
    if ( (int16_t)a1 > -1109 && (int16_t)a1 <= -1101 )
      sub_8A216(-1101 - a1, (char)a2);
    v6 = a1 + 1010;
    switch ( (int16_t)v6 )
    {
      case 0:
        if ( word_1999E4 )
        {
          v12 = 212;
        }
        else
        {
          SaveGame_1160B(9, (int)a2, v6, a4);
          v12 = 211;
        }
        v10 = v13;
        strcpy(v13, GetHString_7A990(v12));
        goto LABEL_37;
      case 1:
        currentScreen_199A08 = 28;
        returnScreen_199A10 = 0;
        *a2 = 1;
        return;
      case 4:
        sub_8302C(&word_1999D0, currentPlayer_19999C, 0);
        if ( word_1999D0 <= -1 || word_1999D0 >= numStars_19999A )
          return;
        if ( byte_199BE3 )
          v5 = sub_7819E(word_1999D0, currentPlayer_19999C);
        v11 = (char *)v5;
        if ( v5 <= -1 )
          goto LABEL_26;
        goto LABEL_25;
      case 5:
        sub_8302C(&word_1999D0, currentPlayer_19999C, 1);
        if ( word_1999D0 <= -1 || word_1999D0 >= numStars_19999A )
          return;
        if ( byte_199BE3 )
          v5 = sub_7819E(word_1999D0, currentPlayer_19999C);
        v11 = (char *)v5;
        if ( v5 <= -1 )
        {
LABEL_26:
          word_192FDE[0] = word_1999D0;
          sub_83669(word_1999D0);
        }
        else
        {
LABEL_25:
          TryOpenColonyScreen_8310E(v11, a2);
        }
        break;
      case 6:
        v8 = sub_782ED(currentPlayer_19999C);
        if ( v8 <= 1 )
        {
          if ( v8 == 1 )
            v9 = 209;
          else
            v9 = 210;
          strcpy(v14, GetHString_7A990(v9));
          v10 = v14;
LABEL_37:
          ShowMessageByType_7A25F(&byte_199F28, (int)v10, 0);
        }
        else if ( byte_19C19C )
        {
          SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
          byte_19C19C = 0;
        }
        else
        {
          SetMouseList_123E6C((int)unk_1821B1, 2);
          byte_19C19C = 1;
        }
        return;
      case 8:
        v7 = 0;
        goto LABEL_7;
      case 9:
        v7 = 1;
LABEL_7:
        sub_82DFF_131(&word_1999B8, (int16_t *)&v15, v7);   /* 1.50 82607: not hooked */
        if ( (int16_t)v15 > -1 && (int16_t)v15 < word_1999F8 )
          sub_831B1((int16_t)v15, 0, v7, (int16_t *)0xFFFFFFFF);
        break;
      default:
        return;
    }
  }
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999D0: using guessed type int16_t word_1999D0;
// 1999E4: using guessed type int16_t word_1999E4;
// 1999F8: using guessed type int16_t word_1999F8;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BE3: using guessed type char byte_199BE3;
// 199F28: using guessed type char byte_199F28;
// 19C19C: using guessed type char byte_19C19C;


//----- (00082809) --------------------------------------------------------
int16_t ApplyCheatCode_82809_131(int a1, char *a2)
{
  int16_t v2; // cx
  int v3; // eax
  _BOOL1 v4; // dl
  int v5; // edx
  int16_t i; // bx
  int v7; // edx
  char v8; // bl
  char *v9; // eax
  char *v10; // eax
  int16_t v11; // ax
  int v13; // [esp-4h] [ebp-1E8h]
  char v14[200]; // [esp+0h] [ebp-1E4h] BYREF
  _BYTE v15[200]; // [esp+C8h] [ebp-11Ch] BYREF
  _BYTE v16[80]; // [esp+190h] [ebp-54h] BYREF
  int16_t v17; // [esp+1E0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  if ( (_WORD)a1 == word_182153 && (LOWORD(a1) = IsMemPoolReady_110B5C(), !(_WORD)a1) || v2 == word_18215D )
  {
    v3 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
    v4 = *(_BYTE *)(v3 + 2234) == 0;
    *(_BYTE *)(v3 + 2234) = v4;
    if ( v4 )
    {
      strcpy(v14, GetHString_7A990(0xD5u));
      a2 = v14;
      ShowMessageByType_7A25F(&byte_199F28, (int)v14, 0);
      a1 = 3753 * currentPlayer_19999C;
      v5 = (uint8_t*)players_197F98;
      *(_BYTE *)((uint8_t*)players_197F98 + a1 + 3689) = 1;
      *(_BYTE *)(v5 + a1 + 3703) = 1;
    }
    else
    {
      strcpy(v14, GetHString_7A990(0xD6u));
      a2 = v14;
      LOWORD(a1) = ShowMessageByType_7A25F(&byte_199F28, (int)v14, 0);
    }
    byte_199F28 = 1;
    for ( i = 0; i < numStars_19999A; ++i )
    {
      v17 = GetStarDisplayOwner_7A1A8(i, currentPlayer_19999C);
      a1 = ((uint8_t*)stars_19306C) + 113 * i;
      *(_BYTE *)(a1 + 20) = v17;
    }
  }
  if ( v2 == word_182155 )
  {
    sub_85FF2((int)a2);
    a1 = 3753 * currentPlayer_19999C;
    v7 = (uint8_t*)players_197F98;
    v8 = 2;
LABEL_12:
    *(_BYTE *)(v7 + a1 + 3689) = 1;
    *(_BYTE *)(v7 + a1 + 3703) = v8;
    return a1;
  }
  if ( v2 == word_182159 )
  {
    players_197F98[currentPlayer_19999C].bc += 1000;
    v9 = GetHString_7A990(0xD7u);
    sprintf(v16, v9);
    ShowMessageByType_7A25F(&byte_199F28, (int)v16, 0);
    a1 = 3753 * currentPlayer_19999C;
    v7 = (uint8_t*)players_197F98;
    v8 = 3;
    goto LABEL_12;
  }
  if ( v2 == word_18215B )
  {
    v13 = *(int *)((char *)&off_17E079 + 13 * players_197F98[currentPlayer_19999C].researchItem);
    v10 = GetHString_7A990(0xD8u);
    sprintf(v16, v10, v13);
    players_197F98[currentPlayer_19999C].researchProgress = Hook150_CodeDw(0x82A2A, 9999);
    ShowMessageByType_7A25F(&byte_199F28, (int)v16, 0);
    a1 = 3753 * currentPlayer_19999C;
    v7 = (uint8_t*)players_197F98;
    v8 = 4;
    goto LABEL_12;
  }
  if ( v2 == word_18215F )
  {
    LOWORD(a1) = CheatGiveCurrentPlayer_FEC99((int)a2);
  }
  else if ( v2 == word_182163 )
  {
    v11 = sub_9DB51(currentPlayer_19999C);
    sprintf(v15, "Current score for %s is %d", (char *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 1), v11);
    LOWORD(a1) = ShowMessageByType_7A25F(&byte_199F28, (int)v15, 0);
  }
  return a1;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 182153: using guessed type int16_t word_182153;
// 182155: using guessed type int16_t word_182155;
// 182159: using guessed type int16_t word_182159;
// 18215B: using guessed type int16_t word_18215B;
// 18215D: using guessed type int16_t word_18215D;
// 18215F: using guessed type int16_t word_18215F;
// 182163: using guessed type int16_t word_182163;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F28: using guessed type char byte_199F28;


//----- (00082AC1) --------------------------------------------------------
void sub_82AC1()
{
  int16_t v0; // bx
  int16_t v1; // ax
  char v2; // cl
  int16_t v3; // dx
  int16_t v4; // si

  v0 = GetMouseX_123ABA();
  v1 = GetMouseY_123AE7();
  v2 = 0;
  word_199ECD = -1;
  word_199EC9 = -1;
  v3 = v1;
  v4 = v1;
  byte_199ECF = 0;
  if ( sub_918D5(0) )
  {
    if ( v0 > word_192FE4[0]
      && v0 < (int16_t)(word_192FE2[0] + word_192FE4[0])
      && v3 > word_192FE6[0]
      && v3 < (int16_t)(word_192FE0[0] + word_192FE6[0]) )
    {
LABEL_12:
      v2 = 1;
    }
  }
  else if ( sub_918D5(2)
         && v0 > word_19301C
         && v0 < (int16_t)(word_19301A + word_19301C)
         && v3 > word_19301E
         && v3 < (int16_t)(word_193018 + word_19301E) )
  {
    goto LABEL_12;
  }
  if ( v0 > 21 && v0 < 527 && v4 > 21 && v4 < 421 && !v2 )
  {
    sub_897CC(v0, v4);   /* wave 167: asm 0x82BD1 - same x/y as sub_896A7 */
    sub_896A7(v0, v4);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 193018: using guessed type int16_t word_193018;
// 19301A: using guessed type int16_t word_19301A;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 199EC9: using guessed type int16_t word_199EC9;
// 199ECD: using guessed type int16_t word_199ECD;
// 199ECF: using guessed type char byte_199ECF;


//----- (00082BE8) --------------------------------------------------------
int sub_82BE8(int result, int a2, int a3)
{
  int16_t v3; // di
  int16_t i; // cx
  int16_t v5; // ax
  int v6; // ebx
  char v8; // [esp+Ch] [ebp-4h]

  v3 = result;
  v8 = 0;
  word_199ECB = -1;
  word_199EC7 = -1;
  for ( i = 0; i < word_1999F8 && !v8; ++i )
  {
    v5 = GetShipOwner_77FF5(*(int16_t *)((char *)&shipList_1975D4 + 5 * word_1906C2[6 * i]));
    result = LoadFleetIcon_A0D78(v5, 0);
    if ( v3 >= word_1906C8[6 * i] && v3 <= *(int16_t *)result + word_1906C8[6 * i] && a2 >= word_1906CA[6 * i] )
    {
      v6 = *(int16_t *)(result + 2) + word_1906CA[6 * i];
      result = a2;
      if ( a2 <= v6 )
      {
        v8 = 1;
        byte_199ECF = a3;
        word_199EC7 = i;
        result = PlaySoundEffect_147D7(41);
      }
    }
  }
  return result;
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 1999F8: using guessed type int16_t word_1999F8;
// 199EC7: using guessed type int16_t word_199EC7;
// 199ECB: using guessed type int16_t word_199ECB;
// 199ECF: using guessed type char byte_199ECF;


//----- (00082CB7) --------------------------------------------------------
int sub_82CB7(int result, int a2, int a3)
{
  int16_t v3; // cx
  int16_t v4; // [esp+8h] [ebp-1Ch]
  _DWORD v5[3]; // [esp+Ch] [ebp-18h]
  int16_t v6; // [esp+18h] [ebp-Ch] BYREF
  int16_t v7; // [esp+1Ch] [ebp-8h] BYREF
  char v8; // [esp+20h] [ebp-4h]

  result = (int16_t)result;   /* eax spilled to var_1C (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_20 (word ptr): read as a word */
  a3 = (int8_t)a3;   /* ebx spilled to var_24 (byte ptr): read as a byte */
  v4 = result;
  v8 = 0;
  word_199ECB = -1;
  word_199EC7 = -1;
  v3 = 0;
  v5[0] = 12;
  v5[1] = dword_81C04[1];
  v5[2] = dword_81C04[2];
  while ( v3 < numStars_19999A && !v8 )
  {
    GetStarMapPosition_85B93(v3, &v6, &v7);
    GetMapZoomIndex_79917();
    if ( stars_19306C[v3].spectralClass != 6 )
      GetMapZoomIndex_79917();
    result = stars_19306C[v3].size;
    if ( (v6 - v4) * (v6 - v4) + (v7 - a2) * (v7 - a2) <= v5[result] * v5[result] )
    {
      v8 = 1;
      byte_199ECF = a3;
      word_199ECB = v3;
      result = PlaySoundEffect_147D7(41);
    }
    ++v3;
  }
  return result;
}
// 81C04: using guessed type int dword_81C04[15];
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 199EC7: using guessed type int16_t word_199EC7;
// 199ECB: using guessed type int16_t word_199ECB;
// 199ECF: using guessed type char byte_199ECF;


//----- (00082D82) --------------------------------------------------------
int sub_82D82()
{
  return memset(&word_199EC7, -1, 9);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 199EC7: using guessed type int16_t word_199EC7;


//----- (00082D9B) --------------------------------------------------------
int sub_82D9B()
{
  int v0; // edx
  int result; // eax
  int v2; // ebx

  v0 = 0;
  do
  {
    result = 113 * (int16_t)v0;
    v2 = ((uint8_t*)stars_19306C);
    *(_BYTE *)(((uint8_t*)stars_19306C) + result + 100) = -1;
    ++v0;
    *(_BYTE *)(v2 + result + 101) = -1;
  }
  while ( (int16_t)v0 < 72 );
  word_19C164 = 0;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19C164: using guessed type int16_t word_19C164;


//----- (00082DC8) --------------------------------------------------------
int WorldToMapCoords_82DC8(_WORD *a1, _WORD *a2)
{
  int result; // eax

  *a1 = ScaleToMapScale_7926C(*a1 - mapOriginX_19998C) + 21;
  result = ScaleToMapScale_7926C(*a2 - mapOriginY_199990) + 21;
  *a2 = result;
  return result;
}
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;


//----- (00082DFF) --------------------------------------------------------
int16_t sub_82DFF_131(int16_t *a1, int16_t *a2, int a3)
{
  int v5 = 0; // eax
  int v6; // edx
  int v7; // eax
  int v8; // edi
  int v9; // edi
  _BOOL1 v10; // al
  int v11; // edx
  int v12; // eax
  int v13; // edi
  int16_t v14; // ax
  int v15; // edi
  _BOOL1 v16; // al
  int16_t i; // dx
  int16_t v19; // [esp+4h] [ebp-1Ch]
  int16_t v20; // [esp+8h] [ebp-18h]
  int16_t v21; // [esp+Ch] [ebp-14h]
  int16_t v22; // [esp+10h] [ebp-10h]
  char v23; // [esp+14h] [ebp-Ch]
  char v24; // [esp+18h] [ebp-8h]
  _BOOL1 v25; // [esp+1Ch] [ebp-4h]

  if ( word_1999B8 > 0 && word_1999B8 < 500 && sub_918D5(2) )
    LOWORD(v5) = GetShipListOwner_77FE9(fleetHeads_192248[word_1999B8]);
  else
    LOWORD(v5) = currentPlayer_19999C;
  v22 = v5;
  v23 = 0;
  v24 = 0;
  v20 = -1;
  v19 = -1;
  v21 = -1;
  if ( word_1999F8 > 0 )
  {
    v5 = *a1;
    if ( v5 != -1 )
    {
      if ( a3 )
        v6 = v5 - 1;
      else
        v6 = v5 + 1;
      while ( 1 )
      {
        v10 = a3 ? (int16_t)v6 > -1 : (int16_t)v6 < numFleetHeads_199A02;
        if ( !v10 || v23 )
          break;
        v19 = fleetHeads_192248[(int16_t)v6];
        v7 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v19);
        v8 = 129 * v7;
        v25 = GetShipOwner_77FF5(v7) == v22;
        v9 = ((uint8_t*)ships_197F9C) + v8;
        if ( v25 && *(char *)(v9 + 100) < 3 )
        {
          v23 = 1;
          v20 = v6;
        }
        if ( a3 )
          --v6;
        else
          ++v6;
      }
      if ( !v23 )
      {
        if ( a3 )
          v11 = numFleetHeads_199A02 - 1;
        else
          v11 = 0;
        while ( 1 )
        {
          v16 = a3 ? (int16_t)v11 > *a1 - 1 : (int16_t)v11 < numFleetHeads_199A02;
          if ( !v16 || v23 )
            break;
          v19 = fleetHeads_192248[(int16_t)v11];
          v12 = *(int16_t *)((char *)&shipList_1975D4 + 5 * v19);
          v13 = 129 * v12;
          v14 = GetShipOwner_77FF5(v12);
          v15 = v13 + ((uint8_t*)ships_197F9C);
          if ( v14 == v22 && *(char *)(v15 + 100) < 3 )
          {
            v23 = 1;
            v20 = v11;
          }
          if ( a3 )
            --v11;
          else
            ++v11;
        }
      }
      LOWORD(v5) = v19;
      if ( v19 > -1 )
      {
        for ( i = 0; i < word_1999F8 && !v24; ++i )
        {
          LOWORD(v5) = word_1906C2[6 * i];
          if ( (_WORD)v5 == v19 )
          {
            v24 = 1;
            v21 = i;
          }
        }
      }
    }
  }
  if ( v24 )
  {
    *a2 = v21;
    LOWORD(v5) = v20;
    *a1 = v20;
  }
  else
  {
    *a2 = -1;
    *a1 = -1;
  }
  return v5;
}
// 1906C2: using guessed type int16_t word_1906C2[];
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999F8: using guessed type int16_t word_1999F8;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (0008302C) --------------------------------------------------------
_BOOL1 sub_8302C(int16_t *a1, int a2, int a3)
{
  int v6; // ebx
  _BOOL1 result; // al
  int v8; // ebx
  int v9; // edx
  char v10; // [esp+0h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v10 = 0;
  if ( !a3 )
  {
    v6 = *a1;
LABEL_3:
    ++v6;
    goto LABEL_9;
  }
  v6 = *a1 - 1;
LABEL_9:
  while ( 1 )
  {
    result = a3 ? (int16_t)v6 > -1 : (int16_t)v6 < numStars_19999A;
    if ( !result || v10 )
      break;
    if ( HasColonyAtStar_79D1C(a2, v6) )
    {
      v10 = 1;
      *a1 = v6;
    }
    if ( !a3 )
      goto LABEL_3;
    --v6;
  }
  if ( !v10 )
  {
    if ( a3 )
      v8 = numStars_19999A - 1;
    else
      v8 = 0;
    while ( 1 )
    {
      if ( a3 )
      {
        result = (int16_t)v8 > *a1 - 1;
        v9 = result;
      }
      else
      {
        result = (int16_t)v8 < numStars_19999A;
        v9 = (int16_t)v8 < numStars_19999A;
      }
      if ( !v9 || v10 )
        break;
      if ( HasColonyAtStar_79D1C(a2, v8) )
      {
        v10 = 1;
        *a1 = v8;
      }
      if ( a3 )
        --v8;
      else
        ++v8;
    }
  }
  if ( !v10 )
    *a1 = -1;
  return result;
}
// 19999A: using guessed type int16_t numStars_19999A;


//----- (0008310E) --------------------------------------------------------
int16_t TryOpenColonyScreen_8310E(char *a1, _WORD *a2)
{
  int16_t v2; // bx
  char *v3; // eax
  int64_t v4; // rax
  int v5; // ebx
  int16_t *v7; // [esp-4h] [ebp-54h]
  _BYTE v8[80]; // [esp+0h] [ebp-50h] BYREF

  if ( (int16_t)a1 > -1 )
  {
    a1 = (char *)(361 * (int16_t)a1 + (uint8_t*)colonies_192B18);
    if ( *a1 == currentPlayer_19999C )
    {
      v2 = *((_WORD *)a1 + 1);
      if ( a1[6] )
      {
        v7 = GetPlanetName_77B28(v2);
        v3 = GetHString_7A990(0xD9u);
        v4 = sprintf(v8, v3, v7);
        LOWORD(a1) = ShowMessageByType_7A25F(&byte_199F28, (int)(intptr_t)v8, 0);
      }
      else
      {
        v5 = 17 * v2;
        currentScreen_199A08 = 1;
        returnScreen_199A10 = 0;
        LOWORD(a1) = *(uint8_t *)(v5 + (uint8_t*)planets_1930D4 + 3);
        word_199830 = *(uint8_t *)(v5 + (uint8_t*)planets_1930D4 + 2);
        word_199832 = (int16_t)a1;
        *a2 = 1;
      }
    }
  }
  return (int16_t)a1;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199F28: using guessed type char byte_199F28;


//----- (000831B1) --------------------------------------------------------
void sub_831B1(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // esi
  int v5; // edx
  int16_t v6; // ax
  int v7; // edx
  int16_t v8; // ax
  int v9 = 0; // eax
  int v10; // edx
  int v11; // eax
  int v12; // ebx
  int v13; // eax
  int16_t v14; // cx
  int16_t v15; // di
  int v16; // [esp+0h] [ebp-10h] BYREF
  int v17; // [esp+4h] [ebp-Ch] BYREF
  int v18; // [esp+8h] [ebp-8h]
  int16_t v19; // [esp+Ch] [ebp-4h] BYREF

  v16 = a1;
  LOBYTE(a3) = a2;
  v4 = -1;
  v5 = GetMapZoomIndex_79917();
  sub_A20CD();
  word_199966 = -1;
  word_1999CA = -1;
  word_19995C = -1;
  sub_77BF1();
  sub_702C5();
  v6 = 1 - v5;
  byte_199F00 = 1;
  byte_199F33 = 0;
  v7 = 1 - v5 + 12;
  v8 = v6 + 8;
  if ( (_BYTE)a3 )
  {
    a3 = v8;
    v7 = (int16_t)v7;
    if ( (uint16_t)sub_A0FA8((int16_t *)&v16, (int16_t)v7, v8) )
      byte_199F28 = 1;
  }
  if ( sub_918D5(0) )
  {
    sub_91ABC();
    sub_1172D4();
    SetPageOff_124D41();
    LOWORD(v9) = DrawMainScreen_84E9D();
    TogglePagesWithAudio_1077D(v9, v7, a3, a4);
    sub_1172FC();
    word_199A06 = -1;
  }
  else if ( sub_918D5(2) )
  {
    v4 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999B8]);
  }
  word_193016 = 1;
  /* vlna 147: asm `movsx eax, word ptr [ebp+var_10]` - jen dolnich 16 bitu */
  word_1999B8 = sub_78ABA((int16_t)v16);
  if ( word_1999B8 == -1 )
  {
    ResetMapFields_91A40();
  }
  else
  {
    v10 = (int16_t)v16;
    /* vlna 147: asm `movsx edx, word ptr [ebp+var_10]` */
    sub_856F7(2, (int16_t)v16, &word_19301C, &word_19301E);
    if ( byte_199BE0 )
      byte_199F23 = 1;
    v11 = GetShipListOwner_77FE9(fleetHeads_192248[word_1999B8]);
    v12 = v11;
    if ( (_WORD)v11 != (_WORD)v4 || byte_199F1D != 2 )
    {
      LOBYTE(v10) = (_WORD)v11 != (uint16_t)currentPlayer_19999C;
      if ( byte_19BFC4 )
      {
        SetFadeStart_C5B94(0);
        byte_19BFC4 = 0;
        DrawMainScreen_84E9D();
      }
      else
      {
        sub_1172D4();
        ResetMapFields_91A40();
        sub_88D39(0, v10, v12, a4);
        sub_1172FC();
      }
      word_193016 = 1;
      sub_71B0E(v12, (uint8_t)v10);
    }
    sub_9128C(2);
    word_199A04 = 102;
    v13 = word_1999B8;
    byte_199F1B = 0;
    if ( word_1999B8 > -1 && word_19301C <= 31 && word_19301E <= 31 )
    {
      LOWORD(v4) = word_19301C;
      LOWORD(v13) = word_19301A;
      v14 = word_19301E;
      v18 = v4 + v13;
      v15 = word_193018;
      GetFleetMarkerPos_A0A5C(v16, &v17, &v19);
      if ( sub_8FAF6(v4, v14, v18, v14 + v15, v17, v19, v17 + 10, v17 + 13) )
      {
        word_19301C = 619;
        word_19301E = 421;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x82ABB je epilog funkce */
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 193016: using guessed type int16_t word_193016;
// 193018: using guessed type int16_t word_193018;
// 19301A: using guessed type int16_t word_19301A;
// 19301C: using guessed type int16_t word_19301C;
// 19301E: using guessed type int16_t word_19301E;
// 19995C: using guessed type int16_t word_19995C;
// 199966: using guessed type int16_t word_199966;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999CA: using guessed type int16_t word_1999CA;
// 199A04: using guessed type int16_t word_199A04;
// 199A06: using guessed type int16_t word_199A06;
// 199BE0: using guessed type char byte_199BE0;
// 199F00: using guessed type char byte_199F00;
// 199F1B: using guessed type char byte_199F1B;
// 199F1D: using guessed type char byte_199F1D;
// 199F23: using guessed type char byte_199F23;
// 199F28: using guessed type char byte_199F28;
// 199F33: using guessed type char byte_199F33;
// 19BFC4: using guessed type char byte_19BFC4;


//----- (00083411) --------------------------------------------------------
int16_t sub_83411(_WORD *a1, int a2, int a3)
{
  char v4; // cl
  int16_t result; // ax
  int v6 = 0; // eax

  byte_199F2C = 0;
  byte_199F17 = 0;
  v4 = currentPlayer_19999C;
  byte_199F33 = 0;
  word_199988 = -1;
  byte_19C19F = g_orion150 ? 0xFF : 1 << currentPlayer_19999C;   /* 1.50 83425: mov al, 0FFh, no shl */
  if ( gameMode_199F3A == 1 )
    sub_88F5D();
  if ( gameMode_199F3A == 1 )
  {
    a3 = (uint8_t*)players_197F98;
    currentScreen_199A08 = 17;
    players_197F98[currentPlayer_19999C].playerDoneFlags = 1;
  }
  else
  {
    if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 )
      currentScreen_199A08 = 37;
    else
      currentScreen_199A08 = 12;
    returnScreen_199A10 = 39;
  }
  byte_199F1D = 101;
  word_199966 = -1;
  sub_A20CD();
  if ( a2 )
  {
    byte_19C196 = 1;
    LOWORD(v6) = sub_8F855();
    result = GetInput_1171AB(0, a2, a3, v4);
    byte_199F2D = result;
    if ( (_BYTE)result )
    {
      byte_19C194 = 0;
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      byte_19C198 = 0;
      result = ClearFields_11C2F0();
      currentScreen_199A08 = 0;
    }
  }
  else
  {
    byte_19C196 = 0;
    ClearFields_11C2F0();
    result = ResetMainScreenFields_89F8A();
    if ( !byte_199BDD )
    {
      result = AddHiddenField_11438B(0, 0, 639, 479, (_BYTE *)&off_17972D + 2, 41);
      word_1999DE = result;
    }
  }
  *a1 = 1;
  return result;
}
// 17972D: using guessed type _UNKNOWN *off_17972D;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199966: using guessed type int16_t word_199966;
// 199988: using guessed type int16_t word_199988;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999DE: using guessed type int16_t word_1999DE;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BDD: using guessed type char byte_199BDD;
// 199F17: using guessed type char byte_199F17;
// 199F1D: using guessed type char byte_199F1D;
// 199F2C: using guessed type char byte_199F2C;
// 199F2D: using guessed type char byte_199F2D;
// 199F33: using guessed type char byte_199F33;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C194: using guessed type char byte_19C194;
// 19C196: using guessed type char byte_19C196;
// 19C198: using guessed type char byte_19C198;
// 19C19F: using guessed type char byte_19C19F;


//----- (0008354E) --------------------------------------------------------
/* wave 182: returns edi (0x83662 mov eax, edi) */
int HandleAudienceRequest_8354E(int a1, int a2, int16_t *a3)
{
  int v4; // eax
  int v5; // ebx
  int v6; // ecx
  int16_t v7; // si
  int v8; // edx
  int v9; // edi
  int v10; // eax
  int16_t v11; // ax
  int v12; // eax
  int16_t v13; // [esp+0h] [ebp-10h] BYREF
  uint16_t v14; // [esp+4h] [ebp-Ch] BYREF
  int16_t v15; // [esp+8h] [ebp-8h] BYREF
  uint16_t v16; // [esp+Ch] [ebp-4h] BYREF

  ClearFields_11C2F0();
  ResetMainScreenFields_89F8A();
  SetPageOff_124D41();
  DrawMainScreen_84E9D();
  CopyOffToBack_124DEC();
  sub_124C08();
  TogglePagesWithAudio_1077D(0, a1, a2, a3);
  LOBYTE(textBuffer_18FF78) = 0;
  word_199830 = a1;
  ClearFields_11C2F0();
  ResetMainScreenFields_89F8A();
  sub_86111();
  sub_821A6(&v14, &v16, &v13, &v15);
  AssignAutoFunction_1191CA((int)DrawAudienceRequest_853D3, 1);
  v5 = dword_1975CC;
  v6 = (506 - *(int16_t *)dword_1975CC) / 2 + 21;
  v7 = 0;
  v8 = (int16_t)((400 - *(int16_t *)(dword_1975CC + 2)) / 2 + 21);
  v9 = 0;
  v10 = sub_6FB73(v6, v8);   /* 835F9 */
  while ( 1 )
  {
    v11 = GetInput_1171AB(v10, v8, v5, v6);
    if ( v11 == v14 )
    {
      v9 = 1;
      v7 = 1;
      goto LABEL_9;
    }
    if ( v11 == v16 )
    {
      v9 = 2;
    }
    else
    {
      if ( v11 != v13 )
        goto LABEL_9;
      v9 = 3;
    }
    v7 = 1;
LABEL_9:
    if ( v7 )
    {
      ReleaseBlock_1113CC(mainPool_192ED4, v8);
      sub_6F280();
      word_19994C = 1;
      byte_19C18E = 0;
      return v9;   /* vlna 79: cil 0x83CFF je epilog funkce */
    }
    SetPageOff_124D41();
    DrawAudienceRequest_853D3();
    v10 = TogglePagesWithAudio_1077D(0, v8, v5, (int16_t *)v9);
  }
}
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 192ED4: using guessed type int mainPool_192ED4;
// 1975CC: using guessed type int dword_1975CC;
// 199830: using guessed type int16_t word_199830;
// 19994C: using guessed type int16_t word_19994C;
// 19C18E: using guessed type char byte_19C18E;


//----- (00083669) --------------------------------------------------------
void sub_83669( int a1)
{
  int v2; // eax
  int v3; // eax
  int16_t v4; // [esp+0h] [ebp-Ch] BYREF
  int16_t v5; // [esp+4h] [ebp-8h] BYREF
  char v6; // [esp+8h] [ebp-4h]

  v6 = 0;
  sub_7229E(0, 0);
  word_192FDE[0] = a1;
  if ( sub_918D5(2) )
  {
    ResetMapFields_91A40();
    sub_A20CD();
    v6 = 1;
  }
  sub_A3FE6(word_192FDE[0]);
  GetStarMapPosition_85B93(a1, &v5, &v4);
  sub_856F7(0, a1, word_192FE4, word_192FE6);
  if ( byte_199BE0 )
  {
    sub_83EFD(v5, v4, word_192FE4[0], word_192FE6[0], word_192FE2[0], word_192FE0[0], 0);
  }
  else if ( v6 )
  {
    ClearFields_11C2F0();
    ResetMainScreenFields_89F8A();
    sub_1172D4();
    v2 = SetPageOff_124D41();
    v3 = DrawMainScreen_84E9D(v2);
    TogglePagesWithAudio_1077D(v3, 0, 0, 0);
    sub_1172FC();
  }
  sub_9128C(0);
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 84E9D: using guessed type int DrawMainScreen_84E9D(_DWORD);
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 199BE0: using guessed type char byte_199BE0;


//----- (00083741) --------------------------------------------------------
void sub_83741( int a1)
{
  int v1; // ebx
  int16_t v2; // dx
  int v3; // eax
  int16_t v4; // si
  int16_t v5; // di
  int v6; // edx
  char v7; // al
  int16_t v8; // cx
  int v9; // eax
  int16_t *v10; // eax
  int v11; // edx
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int16_t v15; // ax
  int16_t *v16; // ebx
  int v17; // eax
  int16_t v18; // di
  int16_t v19; // cx
  int v20; // eax
  int v21; // edi
  int16_t v22; // [esp+0h] [ebp-58h]
  int16_t *v23a[4]; // [esp+4h] [ebp-54h] - v23, v24 and two more of the frame (indexed as (&v23)[i])
  int v25; // [esp+14h] [ebp-44h]
  int16_t *v26; // [esp+18h] [ebp-40h]
  int v27; // [esp+1Ch] [ebp-3Ch] BYREF
  int v28; // [esp+20h] [ebp-38h] BYREF
  int v29; // [esp+24h] [ebp-34h] BYREF
  int v30; // [esp+28h] [ebp-30h] BYREF
  int v31; // [esp+2Ch] [ebp-2Ch] BYREF
  int v32; // [esp+30h] [ebp-28h]
  int v33; // [esp+34h] [ebp-24h] BYREF
  int v34; // [esp+38h] [ebp-20h]
  int v35; // [esp+3Ch] [ebp-1Ch]
  int v36; // [esp+40h] [ebp-18h]
  int v37; // [esp+44h] [ebp-14h]
  int v38; // [esp+48h] [ebp-10h]
  char v39; // [esp+4Ch] [ebp-Ch]
  char v40; // [esp+50h] [ebp-8h]
  uint8_t v41; // [esp+54h] [ebp-4h]

  v22 = a1;   /* wave 181: v22 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v28 = 0;
  v31 = 0;
  v35 = 0;
  v38 = 0;
  v32 = 20;
  v34 = 75;
  v30 = 0;
  v1 = a1;
  v29 = 0;
  if ( !IsStarExploredBy_79E32(currentPlayer_19999C, a1) )
LABEL_30:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
  v2 = stars_19306C[v1].size;
  v3 = (int16_t)(v2 + GetMapZoomIndex_79917());
  v41 = 0;
  LOWORD(v3) = word_1931AC[v3];
  v4 = 0;
  v36 = v3;
  v27 = 0;
  v5 = ((uint16_t)GetMapZoomIndex_79917() != 0) + 2;
  v33 = 0;
  sub_79DEA(currentPlayer_19999C, v1);   /* vlna 148: asm eax=currentPlayer_19999C, edx=index hvezdy */
  sub_79D68(currentPlayer_19999C, v1);
  v25 = 3753 * currentPlayer_19999C;
  v40 = sub_79CF9(v25 + (uint8_t*)players_197F98, 113 * v1 + ((uint8_t*)stars_19306C));
  v6 = 113 * v1 + ((uint8_t*)stars_19306C);
  /* vlna 146: asm `call sub_79D50` + `mov [ebp+var_C], al` - navratova
     hodnota sla do v39; IDA ji zahodila a dosadila prazdne v7. */
  v39 = sub_79D50(v25 + (uint8_t*)players_197F98, v6);
  v8 = 0;
  MarkBlock_1112EC(mainPool_192ED4, v6);
  do
  {
    v9 = GetPictureBufferSize_12DAA4(18, 18);
    v10 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v9);
    v23a[v8] = v10;
    v11 = 18;
    ++v8;
    CreateBlankPicture_12D8F5(18, 18, (int)v10);
  }
  while ( v8 < 4 );
  if ( v39 )
  {
    v11 = LbxCacheLoad_127C27((int)aBuffer0Lbx_2, (int16_t)(v5 + 19), lbxCachePool_193174);
    dword_190498[v5] = v11;
    DrawPictureToBitmap_12F578((int)v23a[v41], v11);
    v12 = dword_190498[v5];
    if ( *(int16_t *)(v12 + 2) > 0 )
      v4 = *(_WORD *)(v12 + 2);
    ++v41;
  }
  if ( v40 )
  {
    v11 = LbxCacheLoad_127C27((int)aBuffer0Lbx_2, (int16_t)(v5 + 31), lbxCachePool_193174);
    dword_1904C8[v5] = v11;
    DrawPictureToBitmap_12F578((int)v23a[v41], v11);
    v13 = dword_1904C8[v5];
    if ( v4 < *(int16_t *)(v13 + 2) )
      v4 = *(_WORD *)(v13 + 2);
    ++v41;
  }
  if ( v41 )
  {
    v11 = (int)&v30;
    GetStarMapPosition_85B93(v22, &v30, &v29);
    if ( v41 )
    {
      if ( v41 <= 1u )
      {
        sub_131528(v23a[0], (int16_t *)&v27, (int16_t *)&v33, &v31, &v28);
        v14 = (int16_t)v36 / 2 + (int16_t)v29 - v4;
        if ( v39 )
          LOWORD(v14) = v14 + 2;
        v11 = (int16_t)v14;
        v15 = v30 - v31 - 4;
        v16 = v23a[0];
      }
      else if ( v41 <= 2u )
      {
        sub_131528(v23a[0], (int16_t *)&v27, (int16_t *)&v33, &v31, &v28);
        v17 = (int16_t)v36 / 2 + (int16_t)v29 - v4;
        if ( v39 )
          LOWORD(v17) = v17 + 2;
        FlicDraw_12A478(v30 - v31 - 4, v17, (int)v23a[0]);
        sub_131528(v23a[1], (int16_t *)&v27, (int16_t *)&v33, &v31, &v28);
        v11 = (int16_t)((int16_t)v36 / 2 + v29 - v4);
        v15 = v30 + 4;
        v16 = v23a[1];
      }
      else
      {
        if ( v41 > 4u )
          goto LABEL_29;
        v18 = v32;
        v19 = v34;
        v20 = GetPictureBufferSize_12DAA4(v34, v32);
        v26 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v20);
        v37 = 0;
        CreateBlankPicture_12D8F5(v19, v18, (int)v26);
        while ( v41 > (int16_t)v37 )
        {
          v21 = (int16_t)v37;
          AddPictureToBitmap_12F7E6((int16_t)v35, (int16_t)v38, v23a[(int16_t)v37], v26);
          sub_131528(v23a[v21], (int16_t *)&v27, (int16_t *)&v33, &v31, &v28);
          ++v37;
          v35 += v31 + 1;
        }
        sub_131528(v26, (int16_t *)&v27, (int16_t *)&v33, &v31, &v28);
        v11 = (int16_t)((int16_t)v36 / 2 + v29 - v4);
        v15 = v30 - (int16_t)v31 / 2;
        v16 = v26;
      }
      FlicDraw_12A478(v15, v11, (int)v16);
    }
  }
LABEL_29:
  ReleaseBlock_1113CC(mainPool_192ED4, v11);
  goto LABEL_30;
}
// 190498: using guessed type int dword_190498[];
// 1904C8: using guessed type int dword_1904C8[];
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 193174: using guessed type int lbxCachePool_193174;
// 1931AC: using guessed type int16_t word_1931AC[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00083B02) --------------------------------------------------------
void sub_83B02( int a1)
{
  int16_t v2; // dx
  int v3; // eax
  int v4; // ecx
  int v5; // eax
  int v6; // ebx
  int v7; // ebx
  int v8; // edx
  int16_t v9; // ax
  int v10; // ebx
  int v11; // eax
  int v13; // [esp+4h] [ebp-10h]
  int v14; // [esp+8h] [ebp-Ch] BYREF
  int v15; // [esp+Ch] [ebp-8h]
  int v16; // [esp+10h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v13 = 113 * a1;
  v2 = *(uint8_t *)(v13 + ((uint8_t*)stars_19306C) + 19);
  v3 = (int16_t)(v2 + GetMapZoomIndex_79917());
  LOWORD(v3) = word_1931AC[v3];
  v15 = v3;
  v4 = sub_81CD3(
         *(_BYTE *)(v13 + ((uint8_t*)stars_19306C) + 22),
         *(uint8_t *)(v13 + ((uint8_t*)stars_19306C) + 21),
         *(_BYTE *)(v13 + ((uint8_t*)stars_19306C) + 19));
  GetStarMapPosition_85B93(a1, &v14, &v16);
  v5 = (int16_t)v15 / 2;
  v14 = (int16_t)v14 - v5;
  v6 = v13 + ((uint8_t*)stars_19306C);
  v16 = (int16_t)v16 - v5;
  if ( *(char *)(v13 + ((uint8_t*)stars_19306C) + 100) >= 0 )
  {
    v8 = (char)++*(_BYTE *)(v6 + 100) / 2 % *(int16_t *)(v4 + 6);
    if ( *(_BYTE *)(v6 + 100) >= *(_BYTE *)(v6 + 101) )
    {
      v9 = word_19C164 - 1;
      if ( word_19C164 - 1 <= 0 )
        v9 = 0;
      word_19C164 = v9;
      v10 = 113 * a1;
      v11 = ((uint8_t*)stars_19306C);
      *(_BYTE *)(v10 + ((uint8_t*)stars_19306C) + 100) = -1;
      *(_BYTE *)(v10 + v11 + 101) = -1;
    }
    FlicSetFrame_12B753(v4, (int16_t)v8);
    v7 = v4;
  }
  else
  {
    sub_12B726(v4);
    v7 = v4;
  }
  FlicDraw_12A478(v14, v16, v7);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 19306C: using guessed type int stars_19306C;
// 1931AC: using guessed type int16_t word_1931AC[];
// 19C164: using guessed type int16_t word_19C164;


//----- (00083BF9) --------------------------------------------------------
void sub_83BF9()
{
  int16_t v0; // di
  int16_t v1; // si
  int v2; // ecx
  int v3; // kr00_4
  int v4; // ebx
  uint8_t v5; // dl
  int v6; // ecx
  _DWORD v7[2]; // [esp+0h] [ebp-1Ch]
  int v8; // [esp+8h] [ebp-14h]
  int v9; // [esp+Ch] [ebp-10h] BYREF
  int v10; // [esp+10h] [ebp-Ch] BYREF
  int16_t v11; // [esp+14h] [ebp-8h] BYREF
  int v12; // [esp+18h] [ebp-4h]

  /* vlna 89c: asm `mov esi, offset asc_81C68 / movsd / movsd` = OSM bajtu.
     asc_81C68 byl v portu wchar_t[3], tedy jen sest - druhy dword se cetl
     zpola mimo pole. Ted je to int16_t[4], vyrazy zustavaji stejne. */
  v7[0] = *(_DWORD *)asc_81C68;
  v7[1] = *(_DWORD *)&asc_81C68[2];
  v12 = GetMapZoomIndex_79917();
  v0 = 0;
  SaveWindowAndClipping_8FD71(&v11);
  v1 = 0;
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  while ( v1 < numStars_19999A )
  {
    v2 = 113 * v1;
    if ( *(_BYTE *)(v2 + ((uint8_t*)stars_19306C) + 22) == 6 )
    {
      GetStarMapPosition_85B93(v1, &v10, &v9);
      v3 = *((int16_t *)v7 + (int16_t)v12);
      v10 = (int16_t)v10 - v3 / 2;
      v9 = (int16_t)v9 - v3 / 2;
      v4 = sub_81CD3(
             *(_BYTE *)(v2 + ((uint8_t*)stars_19306C) + 22),
             *(uint8_t *)(v2 + ((uint8_t*)stars_19306C) + 21),
             *(_BYTE *)(v2 + ((uint8_t*)stars_19306C) + 19));
      v8 = 2 * *(int16_t *)(v4 + 6);
      v5 = ((uint8_t)byte_1992F2[v0] + 1) % v8;
      byte_1992F2[v0] = v5;
      FlicSetFrame_12B753(v4, v5 / 2);
      v6 = v0 + 1;
      FlicDraw_12A478(v10, v9, v4);
      if ( v6 > 10 )
        LOWORD(v6) = 10;
      v0 = v6;
    }
    ++v1;
  }
  RestoreWindowAndClipping_8FD56(v11);
}
// 81C68: vlna 89c: int16_t asc_81C68[4] = velikosti spritu podle priblizeni
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (00083D06) --------------------------------------------------------
char sub_83D06()
{
  int v0 = 0; // eax
  int16_t i; // di
  int v2; // ecx
  int v3; // ecx
  int v4; // eax
  int16_t v5; // dx
  int16_t v7; // [esp+0h] [ebp-14h]
  int16_t v8; // [esp+4h] [ebp-10h]
  int16_t v9; // [esp+8h] [ebp-Ch]
  uint8_t v10; // [esp+10h] [ebp-4h]

  LOBYTE(v0) = sub_FA795();
  v9 = 0;
  v10 = v0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v0 = (int)v10 >> i;
    if ( (v0 & 1) != 0 )
    {
      v2 = 3753 * i + (uint8_t*)players_197F98;
      v8 = *(uint8_t *)(v2 + 38);
      v3 = *(uint8_t *)(v2 + 38);
      v4 = dword_19C128[v3];
      v7 = 506 - *(_WORD *)dword_19C128[0] * v9;
      v5 = *(_WORD *)(v4 + 4);
      FlicSetFrame_12B753(v4, (uint8_t)byte_19C148[v3]);
      FlicDraw_12A478(v7, 5, dword_19C128[v8]);
      if ( (uint8_t)++byte_19C148[v8] >= *(int16_t *)(dword_19C128[v8] + 6) )
        byte_19C148[v8] = 0;
      ++v9;
      LOBYTE(v0) = FlicSetFrame_12B753(dword_19C128[v8], v5);
    }
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19C128: using guessed type int dword_19C128[8];


//----- (00083DEA) --------------------------------------------------------
void sub_83DEA()
{
  int v0; // eax
  int16_t v1; // cx
  int16_t v2; // ax
  int16_t v3; // ax
  void *v4; // esi
  _BYTE v5[8]; // [esp+0h] [ebp-18h] BYREF
  int16_t v6; // [esp+8h] [ebp-10h] BYREF
  int16_t v7; // [esp+Ch] [ebp-Ch] BYREF
  int v8; // [esp+10h] [ebp-8h] BYREF
  int v9; // [esp+14h] [ebp-4h] BYREF

  v0 = 3 - (int16_t)GetMapZoomIndex_79917();
  if ( v0 <= 0 )
    LOWORD(v0) = 0;
  v1 = v0;
  v2 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  v3 = sub_78800(v2);   /* vlna 147: asm `cwde` -> prvni argument GetFleetMarkerPos_A0A5C */
  GetFleetMarkerPos_A0A5C(v3, &v9, (int16_t *)&v8);
  sub_A1BC9(v1, &byte_192E80[v1], &byte_192ECC[v1]);
  v9 = (int16_t)v9 + (uint8_t)byte_192E80[v1] / 2;
  v8 = (int16_t)v8 + (uint8_t)byte_192ECC[v1] / 2;
  GetStarMapPosition_85B93(word_19995C, &v7, &v6);
  if ( byte_1992AD && byte_1992AC )
  {
    v4 = &unk_182135;
  }
  else
  {
    if ( !byte_1992A8 && !byte_1992B5 && (!byte_1992AE || byte_1992AA) )
LABEL_12:
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
    v4 = &unk_18213D;
  }
  qmemcpy(v5, v4, sizeof(v5));
  sub_A11C0(v9, v8, v7, v6, (int)v5, mapAnimFrame_19995E);
  goto LABEL_12;
}
// 1992A8: using guessed type char byte_1992A8;
// 1992AA: using guessed type char byte_1992AA;
// 1992AC: using guessed type char byte_1992AC;
// 1992AD: using guessed type char byte_1992AD;
// 1992AE: using guessed type char byte_1992AE;
// 1992B5: using guessed type char byte_1992B5;
// 19995C: using guessed type int16_t word_19995C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 1999B8: using guessed type int16_t word_1999B8;


//----- (00083EFD) --------------------------------------------------------
void sub_83EFD(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7; // edi
  int v8; // esi
  int v9; // eax
  int16_t v10; // ax
  int16_t v11; // ax
  char v12; // al
  unsigned int v13; // eax
  int16_t v14; // cx
  int16_t v15; // ax
  int v16; // esi
  int v17; // eax
  int v18; // ebx
  int v19; // eax
  int v20; // edx
  int v21; // esi
  int v22; // eax
  unsigned int v23; // eax
  int v24; // edx
  int v25 = 0; // eax
  int v26 = 0; // eax
  int v27; // eax
  int16_t v28; // [esp+0h] [ebp-4Ch]
  _BYTE v30[8]; // [esp+8h] [ebp-44h] BYREF
  int v31; // [esp+10h] [ebp-3Ch]
  int v32; // [esp+14h] [ebp-38h]
  int16_t v33; // [esp+18h] [ebp-34h] BYREF
  int v34; // [esp+1Ch] [ebp-30h]
  int v35; // [esp+20h] [ebp-2Ch]
  int v36; // [esp+24h] [ebp-28h]
  int v37; // [esp+28h] [ebp-24h]
  int16_t v38; // [esp+2Ch] [ebp-20h]
  int v39; // [esp+30h] [ebp-1Ch]
  int v40; // [esp+34h] [ebp-18h]
  int v41; // [esp+38h] [ebp-14h]
  int v42; // [esp+3Ch] [ebp-10h]
  int v43; // [esp+40h] [ebp-Ch]
  unsigned int v44; // [esp+44h] [ebp-8h]
  uint8_t v45; // [esp+48h] [ebp-4h]
  int16_t v46; // [esp+5Ch] [ebp+10h]
  int16_t v47; // [esp+60h] [ebp+14h]

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  v28 = a2;
  v7 = a3;
  v8 = a4;
  v9 = GetRandomSeed_12484C();
  v45 = 3;
  word_199988 = -1;
  v32 = v9;
  if ( a7 == 2 )
  {
    v10 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
    v11 = sub_71465(v10);
    sub_71A37(v11);
    a5 = word_199BB2;
    a6 = word_199BB0;
  }
  SaveWindowAndClipping_8FD71(&v33);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  if ( clippingEnabled_1845D8 == 1 )
  {
    if ( (int16_t)a3 < SHIWORD(dword_1BBA4A) )
      LOWORD(v7) = HIWORD(dword_1BBA4A);
    if ( (int16_t)a4 < SHIWORD(dword_1BBA4E) )
      LOWORD(v8) = HIWORD(dword_1BBA4E);
    if ( (int16_t)v7 + a5 > (int16_t)dword_1BBA4E )
      a5 = dword_1BBA4E - v7;
    if ( (int16_t)v8 + a6 > (int16_t)dword_1BBA52 )
      a6 = dword_1BBA52 - v8;
  }
  sub_1172D4();
  v46 = a5 - v45;
  v47 = a6 - v45;
  sub_918F4(a7);
  SetPageOff_124D41();
  DrawMainScreenFrame_84A95(1);
  v38 = 0;
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  DrawMainMapArea_8440E();
  CopyOffToBack_124DEC();
  v12 = 2 * v38 + 14;
  do
  {
    v30[v38++] = v12;
    v12 += 2;
  }
  while ( v38 < 8 );
  v42 = 3;
  v13 = Random_1247A0(8u);
  v36 = v7;
  v37 = v8;
  v14 = 0;
  v44 = v13 - 1;
  if ( (int16_t)v7 <= (int16_t)a1 )
  {
    if ( (int16_t)v8 >= (int16_t)a2 )
    {
      v31 = (int16_t)v7;
      if ( (int16_t)v7 + v46 <= 527 )
        LOWORD(v7) = v7 + v46;
      LOWORD(v7) = v7 - v45;
      goto LABEL_30;
    }
    v31 = (int16_t)v7;
    if ( (int16_t)v7 + v46 <= 527 )
      LOWORD(v7) = v7 + v46;
    if ( (int16_t)v8 + v47 <= 459 )
      LOWORD(v8) = v47 + v8;
    v15 = v45;
    LOWORD(v7) = v7 - v45;
    goto LABEL_29;
  }
  if ( (int16_t)v8 < (int16_t)a2 )
  {
    if ( (int16_t)v8 + v47 <= 421 )
      LOWORD(v8) = v47 + v8;
    v15 = v45;
LABEL_29:
    LOWORD(v8) = v8 - v15;
    goto LABEL_30;
  }
  LOWORD(v7) = v45 + (_WORD)v7;
  LOWORD(v8) = v45 + (_WORD)v8;
LABEL_30:
  v40 = ((int16_t)v8 - (int16_t)a2) / 10;
  v41 = ((int16_t)v7 - (int16_t)a1) / 10;
  v35 = a2;
  v38 = 0;
  v34 = a1;
  do
  {
    if ( (int16_t)v36 <= (int16_t)a1 )
    {
      if ( (int16_t)v37 >= v28 )
      {
        v16 = v38;
        v17 = v38 * v46 / -10;
        goto LABEL_34;
      }
      v18 = v38 * v46 / -10;
      v19 = v38 * v47 / -10;
    }
    else
    {
      if ( (int16_t)v37 >= v28 )
      {
        v16 = v38;
        v17 = v38 * v46 / 10;
LABEL_34:
        v18 = v17;
        v19 = v16 * v47 / 10;
        goto LABEL_39;
      }
      v18 = v38 * v46 / 10;
      v19 = v38 * v47 / -10;
    }
LABEL_39:
    v20 = v19;
    v21 = v18 + v34;
    v22 = v19 + v35;
    if ( (int16_t)(v18 + v34) < 21 )
      v21 = 22;
    if ( (int16_t)v21 > 527 )
      v21 = 526;
    if ( (int16_t)v22 < 21 )
      v22 = 22;
    if ( (int16_t)v22 > 421 )
      v22 = 420;
    v43 = v21 - v18;
    v39 = v22 - v20;
    if ( v38 > 0 )
      SetPageOff_124D41();
    sub_136728(v43, v39, v18, v20, v42, v14, v44, (int)v30);
    v23 = Random_1247A0(0xAu);
    v24 = (int)(v14 + v23) % 256;
    TogglePagesWithAudio_1077D((int)(v14 + v23) / 256, 0, 0, 0);
    ++v38;
    v35 += v40;
    v14 = v24;
    v34 += v41;
  }
  while ( v38 < 10 );
  if ( clippingEnabled_1845D8 == 1 )
  {
    HIWORD(v25) = HIWORD(v36);
    if ( (int16_t)v36 < SHIWORD(dword_1BBA4A) )
    {
      LOWORD(v25) = HIWORD(dword_1BBA4A);
      v36 = v25;
    }
    HIWORD(v26) = HIWORD(v37);
    if ( (int16_t)v37 < SHIWORD(dword_1BBA4E) )
    {
      LOWORD(v26) = HIWORD(dword_1BBA4E);
      v37 = v26;
    }
    if ( v46 + (int16_t)v36 > (int16_t)dword_1BBA4E )
      v46 = dword_1BBA4E - v36;
    if ( v47 + (int16_t)v37 > (int16_t)dword_1BBA52 )
      v47 = dword_1BBA52 - v37;
  }
  v27 = sub_136728(v36, v37, v46, v47, v42, v24, v44, (int)v30);
  TogglePagesWithAudio_1077D(v27, 0, 0, 0);
  sub_1172FC();
  byte_199F28 = 1;
  SetRandomSeed_124820(v32);
  RestoreWindowAndClipping_8FD56(v33);
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 1845D8: using guessed type int16_t clippingEnabled_1845D8;
// 199988: using guessed type int16_t word_199988;
// 1999B8: using guessed type int16_t word_1999B8;
// 199BB0: using guessed type int16_t word_199BB0;
// 199BB2: using guessed type int16_t word_199BB2;
// 199F28: using guessed type char byte_199F28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00084357) --------------------------------------------------------
int sub_84357()
{
  sub_12B726(dword_192E7C);
  FlicDraw_12A478(544, 441, dword_192E7C);
  sub_12B726(dword_192EEC);
  return FlicDraw_12A478(249, 5, dword_192EEC);
}
// 192E7C: using guessed type int dword_192E7C;
// 192EEC: using guessed type int dword_192EEC;


//----- (000843B3) --------------------------------------------------------
void sub_843B3()
{
  int16_t v0; // ax
  int16_t v1; // ax
  int v2; // ecx
  int16_t v3; // ax
  int v4; // esi
  int16_t v5; // [esp+0h] [ebp-8h] BYREF
  int16_t v6; // [esp+4h] [ebp-4h] BYREF

  v0 = GetFleetHead_7836A(word_1999B8);   /* vlna 158 */
  v1 = sub_78800(v0);   /* vlna 147: asm `movsx ecx, ax; mov eax, ecx` */
  v2 = v1;
  v3 = sub_78879(v1);
  v4 = LoadFleetIcon_A0D78(v3, 1);
  GetFleetMarkerPos_A0A5C(v2, &v5, &v6);
  FlicDraw_12A478(word_1906C8[6 * v2], word_1906CA[6 * v2], v4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8373B je epilog funkce */
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 1999B8: using guessed type int16_t word_1999B8;


//----- (0008440E) --------------------------------------------------------
int DrawMainMapArea_8440E()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int v3; // eax
  int16_t i; // dx
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int result; // eax
  int v10 = 0; // eax

  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_85593();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_85320();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  DrawMapStars_85550();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  for ( i = 0; i < numStars_19999A; ++i )
    sub_83741(i);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_88CB7();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_83BF9();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_A070F(1);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_87BAE();
  result = ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( gameMode_199F3A )
  {
    LOBYTE(v10) = sub_83D06();
    return ServiceAudioTick_FE8BE(0, 0, 0, 0);
  }
  return result;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 19999A: using guessed type int16_t numStars_19999A;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (00084555) --------------------------------------------------------
void DrawMainScreenView_84555(_DWORD *a1)
{
  int v1; // edx
  char *v2; // eax
  int64_t v3; // rax
  int16_t i; // bx
  char *v5; // eax
  int16_t j; // bx
  int16_t k; // bx
  int16_t v8; // si
  int v9; // ecx
  int v10; // eax
  int v11; // [esp-8h] [ebp-60h]
  int v12; // [esp-4h] [ebp-5Ch]
  _BYTE v13[80]; // [esp+0h] [ebp-58h] BYREF
  int v14; // [esp+50h] [ebp-8h]
  int v15; // [esp+54h] [ebp-4h]
  _DWORD savedregs[6]; // [esp+58h] [ebp+0h] BYREF

  if ( word_199964 <= -1 || word_199964 >= 5 )
  {
    SetWindow_128AB6(22, 22, 527, 421);
    EnableClipping_12B634();
    if ( byte_199F28 == 1 || word_19994C )
    {
      DrawMainScreenFrame_84A95(1);
      byte_199F28 = 0;
    }
    else
    {
      sub_85593();
      sub_85320();
      sub_88CB7();
    }
    v1 = 22;
    SetWindow_128AB6(22, 22, 527, 421);
    EnableClipping_12B634();
    if ( byte_199BDD )
    {
      v12 = stardate_192FD8 % 10;
      v11 = stardate_192FD8 / 10;
      // PORT (vlna 86): asm kopiruje `movsd movsd` OSM BAJTU z `dword_81C78`
      // do lokalky `var_8` (= v14/v15) - je to BAREVNA RAMPA textu - a pak
      // vola `SetFontStyle_120BB5(eax=1, edx=&var_8)`. `dword_81C78` je ale adresa
      // v KODOVEM segmentu, ne symbol, ktery by port mel; IDA z prvniho
      // dwordu udelala konstantu (0x0E0C0A00) a druhy nechala jako cteni
      // z navesti. Navic ztratila druhy argument volani a napsala tam
      // `SHIDWORD(v3)` (horni pulku navratove hodnoty sprintf), takze
      // `SetFontStyle_120BB5` dostavala NULL a padala (zmereno: cteni z 0x0).
      // Bajty z Orion2.exe.lst: dd 0E0C0A00h, 16141210h.
      v14 = 0x0E0C0A00;
      v15 = 0x16141210;
      a1 = savedregs;
      v2 = GetHString_7A990(0xDAu);
      v3 = sprintf(v13, v2, v11, v12);
      SetFontStyle_120BB5(1, (int)(intptr_t)&v14);
      v1 = 0;
      PrintRight_1210B7(639, 0, (int)v13);
    }
    sub_83BF9();
    for ( i = 0; i < numStars_19999A; ++i )
      sub_83741(i);
    sub_A080D();
    if ( word_19995C > -1 && word_1999CA == -1 )
    {
      sub_83DEA();
      v1 = word_19995C;
      if ( stars_19306C[word_19995C].spectralClass != 6 )
      {
        sub_87AF9(word_19995C);
        byte_199F31 += byte_199F30;
        if ( byte_199F31 == 3 || byte_199F31 == -1 )
          byte_199F30 = -byte_199F30;
      }
    }
    if ( word_19C18A != -1 )
    {
      v1 = 113 * word_19C18A;
      if ( *(_BYTE *)(v1 + ((uint8_t*)stars_19306C) + 22) != 6 )
      {
        sub_87AF9(word_19C18A);
        byte_199F31 += byte_199F30;
        if ( byte_199F31 == 3 || byte_199F31 == -1 )
          byte_199F30 = -byte_199F30;
      }
    }
    DrawMapStars_85550();
    sub_A070F(0);
    if ( GetMouseButtons_124075() == 1 && sub_918D5(2) && IsFleetOwnedByCurrentPlayer_72651(0) && sub_91B0B() )
    {
      v5 = GetHoverField_114177();
      v1 = (int)v5;
      if ( (_WORD)v5 != word_193022 )
      {
        if ( !byte_19C19E )
          byte_19C199 = sub_7252F((int16_t)v5) == 0;
        sub_8A0B7(v1);
      }
      byte_19C19E = 1;
    }
    for ( j = 4; j > -1; --j )
    {
      if ( sub_918D5(word_1992E8[j]) && !word_1992E8[j] && stars_19306C[word_192FDE[0]].spectralClass != 6 )
      {
        sub_87AF9(word_192FDE[0]);
        byte_199F31 += byte_199F30;
        if ( byte_199F31 == 3 || byte_199F31 == -1 )
          byte_199F30 = -byte_199F30;
      }
      v1 = 2 * j;
      if ( sub_918D5(*(int16_t *)((char *)word_1992E8 + v1)) && word_1992E8[j] == 2 )
        sub_843B3();
    }
    if ( word_19C180 > -1 && word_19C180 < word_1999F8 )
      sub_854C0();
    for ( k = 4; k > -1; --k )
    {
      v1 = 2 * k;
      if ( sub_918D5(*(int16_t *)((char *)word_1992E8 + v1)) && word_1992E8[k] != word_199964 )
      {
        v8 = GetMouseButtons_124075();
        if ( v8 )
        {
          v9 = 14 * word_1992E8[k];
          if ( sub_113F8C() == word_192FEA[v9] || word_192FE8[14 * word_1992E8[k]] == 1 )
          {
            v1 = v8;
            sub_91349(word_1992E8[k], v8, (int16_t)a1);
          }
        }
        sub_91099(word_1992E8[k]);
      }
    }
    v10 = selectedStar_199960;
    if ( selectedStar_199960 > -1 )
    {
      LOWORD(v10) = selectedStar_199960;
      if ( selectedStar_199960 < numStars_19999A )
        DrawSelectedStarLabel_879BC(v10, v1, k);
    }
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    sub_87BAE();
    mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
  }
  else
  {
    sub_84DB2((int16_t)a1);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
  }
  if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 )
    sub_83D06();
  if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 || gameMode_199F3A == 1 )
    sub_8520C();
  sub_82AC1();
  if ( word_19994C )
  {
    word_199976 = 1;
    word_19994C = 0;
  }
  byte_199F07 += byte_199F06;
  if ( !byte_199F07 || byte_199F07 == 8 )
    byte_199F06 = -byte_199F06;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 81C78: using guessed type int dword_81C78[2];
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192FD8: using guessed type int stardate_192FD8;
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE8: using guessed type int16_t word_192FE8[];
// 192FEA: using guessed type int16_t word_192FEA[];
// 193022: using guessed type int16_t word_193022;
// 19306C: using guessed type int stars_19306C;
// 1992E8: using guessed type int16_t word_1992E8[5];
// 19994C: using guessed type int16_t word_19994C;
// 19995C: using guessed type int16_t word_19995C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 199960: using guessed type int16_t selectedStar_199960;
// 199964: using guessed type int16_t word_199964;
// 199976: using guessed type int16_t word_199976;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999CA: using guessed type int16_t word_1999CA;
// 1999F8: using guessed type int16_t word_1999F8;
// 199BDD: using guessed type char byte_199BDD;
// 199F06: using guessed type char byte_199F06;
// 199F07: using guessed type char byte_199F07;
// 199F28: using guessed type char byte_199F28;
// 199F30: using guessed type char byte_199F30;
// 199F31: using guessed type char byte_199F31;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C180: using guessed type int16_t word_19C180;
// 19C18A: using guessed type int16_t word_19C18A;
// 19C199: using guessed type char byte_19C199;
// 19C19E: using guessed type char byte_19C19E;


//----- (000849CC) --------------------------------------------------------
void sub_849CC( int a1)
{
  int16_t i; // cx
  int16_t v2; // ax

  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  DrawMainMapArea_8440E();
  CopyOffToBack_124DEC();
  for ( i = 4; i > -1; --i )
  {
    if ( sub_918D5(word_1992E8[i]) && word_1992E8[i] != word_199964 )
    {
      v2 = GetMouseButtons_124075();
      sub_91349(word_1992E8[i], v2, a1);
      sub_91099(word_1992E8[i]);
    }
  }
  sub_12B726(dword_192E7C);
  FlicDraw_12A478(544, 441, dword_192E7C);
  sub_12B726(dword_192EEC);
  FlicDraw_12A478(249, 5, dword_192EEC);
  sub_91099(word_199964);
}
// 192E7C: using guessed type int dword_192E7C;
// 192EEC: using guessed type int dword_192EEC;
// 1992E8: using guessed type int16_t word_1992E8[5];
// 199964: using guessed type int16_t word_199964;


//----- (00084A95) --------------------------------------------------------
void DrawMainScreenFrame_84A95( int a1)
{
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  Fill_128C32(0, 0, 639, 479, 0);
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  DrawStarBackground_8500F();
  dword_192EE4 = LbxCacheLoad_127C27((int)aBuffer0Lbx_2, 0, lbxCachePool_193174);
  FlicDraw_12A478(0, 0, dword_192EE4);
  sub_85593();
  sub_85320();
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 )
  {
    dword_1975BC = LbxCacheLoad_127C27((int)aBuffer0Lbx_2, 13, lbxCachePool_193174);
    FlicDraw_12A478(415, 0, dword_1975BC);
  }
  if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 || gameMode_199F3A == 1 )
  {
    dword_1975C8 = LbxCacheLoad_127C27((int)aBuffer0Lbx_2, 13, lbxCachePool_193174);
    FlicDraw_12A478(74, 0, dword_1975C8);
  }
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_84F8F();
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  if ( a1 == 1 )
    CopyOffToBack_124DEC();
  sub_88CB7();
  sub_87BAE();
}
// 192EE4: using guessed type int dword_192EE4;
// 193174: using guessed type int lbxCachePool_193174;
// 1975BC: using guessed type int dword_1975BC;
// 1975C8: using guessed type int dword_1975C8;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (00084BCE) --------------------------------------------------------
void sub_84BCE()
{
  int v0; // edi
  int16_t i; // ax
  int16_t v2; // dx
  int16_t v3; // ax
  int v4; // ebx
  int v5; // esi
  _BYTE v6[8]; // [esp+0h] [ebp-Ch] BYREF
  int v7; // [esp+8h] [ebp-4h]

  v0 = GetRandomSeed_12484C();
  for ( i = 0; i < 8; ++i )
  {
    if ( i >= 2 && i <= 5 )
    {
      if ( i == 2 || i == 5 )
        v6[i] = 16;
      else
        v6[i] = 19;
    }
    else
    {
      v6[i] = 12;
    }
  }
  if ( GetMouseX_123ABA() <= 22 )
    v2 = 22;
  else
    v2 = GetMouseX_123ABA();
  word_19C15E = v2;
  if ( GetMouseY_123AE7() <= 22 )
    v3 = 22;
  else
    v3 = GetMouseY_123AE7();
  word_19C160 = v3;
  v4 = 506 * (int16_t)GetMapScaleForZoom_790A4(mapZoom_19999E) / mapScale_199992;
  v7 = v4;
  v5 = 400 * (int16_t)GetMapScaleForZoom_790A4(mapZoom_19999E) / mapScale_199992;
  if ( (int16_t)v4 + word_19C15E >= 536 )
    word_19C15E = 526 - v4;
  if ( word_19C160 + (int16_t)v5 >= 420 )
    word_19C160 = 420 - v5;
  SetWindow_128AB6(word_19C15E, word_19C160, v7 + word_19C15E, (int16_t)(v5 + word_19C160));
  EnableClipping_12B634();
  FlicDraw_12A478(22, 22, dword_19C150);
  sub_7A5F7(
    word_19C15E,
    word_19C160,
    v7 + word_19C15E,
    (int16_t)(word_19C160 + v5),
    (int)v6,
    (uint8_t)byte_19C192);
  if ( !((uint8_t)++byte_19C193 % 3) )
    byte_19C192 += byte_19C197;
  if ( !((uint8_t)byte_19C193 % 12) )
  {
    byte_19C193 = 0;
    byte_19C197 = -1;
  }
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  SetRandomSeed_124820(v0);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 199992: using guessed type int16_t mapScale_199992;
// 19999E: using guessed type int16_t mapZoom_19999E;
// 19C150: using guessed type int dword_19C150;
// 19C15E: using guessed type int16_t word_19C15E;
// 19C160: using guessed type int16_t word_19C160;
// 19C192: using guessed type char byte_19C192;
// 19C193: using guessed type char byte_19C193;
// 19C197: using guessed type char byte_19C197;


//----- (00084DB2) --------------------------------------------------------
void sub_84DB2( int a1)
{
  int16_t i; // bx
  int16_t v2; // ax
  int16_t v3; // ax
  int v4; // eax

  if ( word_199956 == 1 )
  {
    sub_849CC(a1);
    word_199956 = 0;
  }
  else
  {
    SetWindow_128AB6(22, 22, 527, 421);
    EnableClipping_12B634();
    for ( i = 4; i > -1; --i )
    {
      if ( sub_918D5(word_1992E8[i]) )
      {
        v2 = word_1992E8[i];
        if ( v2 != word_199964 )
          sub_91099(v2);
      }
    }
    if ( word_199964 > -1 && word_199964 < 5 )
    {
      v3 = GetMouseButtons_124075();
      sub_91349(word_199964, v3, a1);
    }
    if ( word_199964 > -1 && word_199964 < 5 )
      sub_91099(word_199964);
    DisableClipping_12B65C();
    ResetWindow_128BE7();
    sub_87BAE();
    if ( word_199964 == -2 )
    {
      v4 = SetPageOff_124D41();
      DrawMainScreenView_84555(v4);
      word_199964 = -1;
    }
  }
}
// 84555: using guessed type int DrawMainScreenView_84555(_DWORD);
// 1992E8: using guessed type int16_t word_1992E8[5];
// 199956: using guessed type int16_t word_199956;
// 199964: using guessed type int16_t word_199964;


//----- (00084E9D) --------------------------------------------------------
int16_t DrawMainScreen_84E9D()
{
  int16_t v0; // dx
  int16_t v1; // cx
  int16_t v2; // bx
  int16_t v3; // si
  int v4; // eax

  if ( byte_199F39 )
  {
    byte_199F39 = 0;
    sub_8A6C2();
  }
  v0 = mapScale_199992;
  v1 = mapZoom_19999E;
  v2 = mapOriginX_19998C;
  v3 = mapOriginY_199990;
  if ( byte_199F37 )
  {
    DrawMainScreenFrame_84A95(0);
    byte_199F37 = 0;
  }
  else
  {
    DrawMainScreenFrame_84A95(1);
  }
  DrawMainMapArea_8440E();
  mapScale_199992 = v0;
  mapOriginX_19998C = v2;
  v4 = (mapAnimFrame_19995E + 1) / 8;
  mapZoom_19999E = v1;
  mapOriginY_199990 = v3;
  mapAnimFrame_19995E = (mapAnimFrame_19995E + 1) % 8;
  if ( !byte_199BDD )
  {
    if ( byte_19C194 )
    {
      LOWORD(v4) = GetMouseButtons_124075();
      if ( (_WORD)v4 )
        byte_199F2D = 1;
    }
  }
  if ( byte_19C194 )
    LOWORD(v4) = FlicDraw_12A478(544, 441, dword_1933F0);
  if ( word_19994C )
  {
    word_199976 = 1;
    word_19994C = 0;
  }
  return v4;
}
// 1933F0: using guessed type int dword_1933F0;
// 19994C: using guessed type int16_t word_19994C;
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 199976: using guessed type int16_t word_199976;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199992: using guessed type int16_t mapScale_199992;
// 19999E: using guessed type int16_t mapZoom_19999E;
// 199BDD: using guessed type char byte_199BDD;
// 199F2D: using guessed type char byte_199F2D;
// 199F37: using guessed type char byte_199F37;
// 199F39: using guessed type char byte_199F39;
// 19C194: using guessed type char byte_19C194;


//----- (00084F8F) --------------------------------------------------------
void sub_84F8F()
{
  int16_t i; // cx
  int16_t v1; // dx
  int v2; // ebx
  int16_t v3; // ax
  int v4; // ebx
  int v5; // [esp+0h] [ebp-4h]

  for ( i = 0; i < (uint8_t)byte_199F0D; ++i )
  {
    v1 = GetMapZoomIndex_79917();
    v2 = 5 * i;
    v5 = ScaleToMapScale_7926C(*(_WORD *)(v2 + dword_193068) - mapOriginX_19998C) + 21;
    v3 = ScaleToMapScale_7926C(*(_WORD *)(v2 + dword_193068 + 2) - mapOriginY_199990);
    v4 = dword_190298[4 * i + v1];
    FlicDraw_12A478(v5, v3 + 21, v4);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 190298: using guessed type int dword_190298[];
// 193068: using guessed type int dword_193068;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199F0D: using guessed type char byte_199F0D;


//----- (0008500F) --------------------------------------------------------
void DrawStarBackground_8500F()
{
  int16_t v0; // [esp+0h] [ebp-4h] BYREF

  SaveWindowAndClipping_8FD71(&v0);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  dword_192E84 = LbxCacheLoad_127C27((int)aStarbgLbx, 0, lbxCachePool_193174);
  FlicDraw_12A478(word_199980, word_19997E, dword_192E84);
  FlicDraw_12A478(word_199980 - 640, word_19997E, dword_192E84);
  FlicDraw_12A478(word_199980 - 640, word_19997E - 480, dword_192E84);
  FlicDraw_12A478(word_199980, word_19997E - 480, dword_192E84);
  dword_192E90 = LbxCacheLoad_127C27((int)aStarbgLbx, 1, lbxCachePool_193174);
  FlicDraw_12A478(word_19998A, word_19998E, dword_192E90);
  FlicDraw_12A478(word_19998A - 640, word_19998E, dword_192E90);
  FlicDraw_12A478(word_19998A - 640, word_19998E - 480, dword_192E90);
  FlicDraw_12A478(word_19998A, word_19998E - 480, dword_192E90);
  dword_192E88 = LbxCacheLoad_127C27((int)aStarbgLbx, 2, lbxCachePool_193174);
  FlicDraw_12A478(word_199984, word_199986, dword_192E88);
  FlicDraw_12A478(word_199984 - 640, word_199986, dword_192E88);
  FlicDraw_12A478(word_199984 - 640, word_199986 - 480, dword_192E88);
  FlicDraw_12A478(word_199984, word_199986 - 480, dword_192E88);
  RestoreWindowAndClipping_8FD56(v0);
}
// 192E84: using guessed type int dword_192E84;
// 192E88: using guessed type int dword_192E88;
// 192E90: using guessed type int dword_192E90;
// 193174: using guessed type int lbxCachePool_193174;
// 19997E: using guessed type int16_t word_19997E;
// 199980: using guessed type int16_t word_199980;
// 199984: using guessed type int16_t word_199984;
// 199986: using guessed type int16_t word_199986;
// 19998A: using guessed type int16_t word_19998A;
// 19998E: using guessed type int16_t word_19998E;


//----- (0008520C) --------------------------------------------------------
void sub_8520C()
{
  int16_t v0; // di
  int16_t v1; // dx
  int16_t i; // cx
  int16_t v3; // si
  int16_t j; // cx
  int16_t v5; // bx
  int16_t v6; // [esp+0h] [ebp-8h]
  char v7; // [esp+4h] [ebp-4h]

  v7 = 0;
  v0 = sub_7A54F();
  v1 = 0;
  for ( i = 0; ; ++i )
  {
    if ( i >= numPlayers_199998 )
    {
      if ( v1 >= v0 - 1 )
        v7 = 1;
      v3 = 0;
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        if ( (gameMode_199F3A == 2 || gameMode_199F3A == 3) && byte_1AAF7E[j]
          || gameMode_199F3A == 1 && (uint16_t)sub_F3E09(j) == 1 )
        {
          v5 = players_197F98[j].color;
          v6 = v3 * *(_WORD *)dword_19C128[0] + 73;
          if ( !v7 )
            FlicSetFrame_12B753(dword_19C128[players_197F98[j].color], 5);
          ++v3;
          FlicDraw_12A478(v6, 5, dword_19C128[v5]);
        }
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
    }
    if ( gameMode_199F3A )
    {
      if ( (uint8_t)gameMode_199F3A <= 1u )
      {
        if ( (uint16_t)sub_F3E09(i) != 1 )
          continue;
LABEL_8:
        ++v1;
        continue;
      }
      if ( (uint8_t)gameMode_199F3A <= 3u && byte_1AAF7E[i] )
        goto LABEL_8;
    }
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C128: using guessed type int dword_19C128[8];


//----- (00085320) --------------------------------------------------------
void sub_85320()
{
  int16_t i; // si
  int16_t v1; // ax
  _BYTE v2[8]; // [esp+0h] [ebp-1Ch] BYREF
  int16_t v3; // [esp+8h] [ebp-14h] BYREF
  int16_t v4; // [esp+Ch] [ebp-10h] BYREF
  int16_t v5; // [esp+10h] [ebp-Ch] BYREF
  int16_t v6; // [esp+14h] [ebp-8h] BYREF
  int16_t v7; // [esp+18h] [ebp-4h] BYREF

  qmemcpy(v2, "noppnopp", sizeof(v2));
  SaveWindowAndClipping_8FD71(&v6);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  if ( byte_199BE4 )
  {
    for ( i = 0; i < numStars_19999A; ++i )
    {
      if ( sub_78C94(i, currentPlayer_19999C) )
      {
        GetStarMapPosition_85B93(i, &v3, &v4);
        v1 = sub_784F0(i, currentPlayer_19999C);
        GetStarMapPosition_85B93(v1, &v7, &v5);
        sub_A11C0(v3, v4, v7, v5, (int)v2, mapAnimFrame_19995E);
      }
    }
  }
  RestoreWindowAndClipping_8FD56(v6);   /* wave 184: 853CE jmp 83CF6 - restores what SaveWindowAndClipping_8FD71 saved */
}
// 19995E: using guessed type int16_t mapAnimFrame_19995E;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BE4: using guessed type char byte_199BE4;


//----- (000853D3) --------------------------------------------------------
void DrawAudienceRequest_853D3()
{
  int v0; // kr04_4
  int v1; // eax
  int v2; // esi
  int v3; // ecx
  int v4; // esi
  char *v5; // eax
  char v6[8]; // [esp+0h] [ebp-10h] BYREF
  int v7; // [esp+8h] [ebp-8h]
  int v8; // [esp+Ch] [ebp-4h]

  v7 = (506 - *(int16_t *)dword_1975CC) / 2 + 21;
  v0 = 400 - *(int16_t *)(dword_1975CC + 2);
  v1 = v0 / 2 + 21;
  v2 = 3753 * word_199830;
  v3 = *(uint8_t *)((uint8_t*)players_197F98 + v2 + 38);
  LOWORD(v1) = (uint8_t)byte_10010[v3];
  v8 = v1;
  DrawMainScreen_84E9D();
  DrawMainMapArea_8440E();
  FlicDraw_12A478(v7, v0 / 2 + 21, dword_1975CC);
  CopyColorRamp_8F6F8(4u, (uint8_t)byte_10010[v3], v8 + 3, v6);
  SetFontStyle_120BB5(4, (int)v6);
  v4 = (uint8_t*)players_197F98 + v2;
  v5 = GetHString_7A990(0xDBu);
  sprintf(&textBuffer_18FF78, v5, v4 + 1, v4 + 21);
  Print_1212B3(v7 + 39, v0 / 2 + 81, (int)&textBuffer_18FF78);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 1975CC: using guessed type int dword_1975CC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199830: using guessed type int16_t word_199830;


//----- (000854C0) --------------------------------------------------------
int sub_854C0()
{
  int16_t v0; // ax
  int v1; // ecx
  int v2; // edx
  int v3 = 0; // eax
  int v5; // [esp+0h] [ebp-8h] BYREF
  int v6; // [esp+4h] [ebp-4h] BYREF

  v0 = sub_78879(word_19C180);
  v1 = LoadFleetIcon_A0D78(v0, 1);
  GetFleetMarkerPos_A0A5C(word_19C180, &v5, (int16_t *)&v6);
  v2 = 6 * word_19C180;
  LOWORD(v3) = word_1906C8[v2];
  v5 = v3;
  LOWORD(v3) = word_1906CA[v2];
  v6 = v3;
  return FlicDraw_12A478(v5, v3, v1);
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19C180: using guessed type int16_t word_19C180;


//----- (00085550) --------------------------------------------------------
void DrawMapStars_85550()
{
  int16_t i; // bx

  word_19C164 = 0;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    if ( stars_19306C[i].spectralClass != 6 && IsStarOnMapView_8A188(i) )
      sub_83B02(i);
  }
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19C164: using guessed type int16_t word_19C164;


//----- (00085593) --------------------------------------------------------
void sub_85593()
{
  int16_t v0; // si
  int16_t v1; // di
  int16_t v2; // [esp+0h] [ebp-14h] BYREF
  int16_t v3; // [esp+4h] [ebp-10h] BYREF
  int16_t v4; // [esp+8h] [ebp-Ch] BYREF
  int16_t v5; // [esp+Ch] [ebp-8h] BYREF
  int16_t v6; // [esp+10h] [ebp-4h] BYREF

  SaveWindowAndClipping_8FD71(&v6);
  v0 = 0;
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  while ( v0 < numStars_19999A )
  {
    if ( stars_19306C[v0].wormhole != -1 && (IsStarExploredBy_79E32(currentPlayer_19999C, v0) || IsPlayerOmniscient_79E06(currentPlayer_19999C)) )
    {
      v1 = stars_19306C[v0].wormhole;
      GetStarMapPosition_85B93(v0, &v4, &v3);
      GetStarMapPosition_85B93(v1, &v5, &v2);
      DrawLine_134D2D(v4, v3, v5, v2, 4);
    }
    ++v0;
  }
  RestoreWindowAndClipping_8FD56(v6);   /* wave 184: 8564D movsx eax, [var_4]; jmp 83CFA */
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00085656) --------------------------------------------------------
char sub_85656( int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  sub_11C358(a1, a2, a3);
  sub_11C358(a1 - 1, a2 - 1, a3);
  sub_11C358(a1, a2 - 1, a3);
  sub_11C358(a1 + 1, a2 - 1, a3);
  sub_11C358(a1 + 1, a2, a3);
  sub_11C358(a1 + 1, a2 + 1, a3);
  sub_11C358(a1, a2 + 1, a3);
  sub_11C358(a1 - 1, a2 + 1, a3);
  return sub_11C358(a1 - 1, a2, a3);
}


//----- (000856F7) --------------------------------------------------------
_WORD *sub_856F7(int a1, int a2, _WORD *a3, _WORD *a4)
{
  int16_t v4; // si
  int v5; // edx
  int v6; // eax
  int v8; // [esp+0h] [ebp-8h] BYREF
  int v9; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = a1;
  if ( (_WORD)a1 == 2 )
  {
    v5 = 6 * a2;
    LOWORD(a1) = word_1906C8[v5];
    v6 = a1 - 21;
    v9 = v6;
    LOWORD(v6) = word_1906CA[v5];
    v8 = v6 - 21;
  }
  else
  {
    GetStarMapPosition_85B93(a2, &v9, &v8);
  }
  return sub_8574E(v4, v9, v8, a3, a4);
}
// 1906C8: using guessed type int16_t word_1906C8[];
// 1906CA: using guessed type int16_t word_1906CA[3427];


//----- (0008574E) --------------------------------------------------------
_WORD *sub_8574E( int a1, int a2, int a3, _WORD *a4, _WORD *a5)
{
  _WORD *result; // eax
  int v7; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = a5;
  if ( a2 < 253 && a3 < 200 )
  {
    v7 = 14 * a1;
    *a4 = 527 - word_192FE2[v7];
    if ( !a1 )
    {
LABEL_4:
      *a5 = 421 - word_192FE0[v7];
      return result;
    }
LABEL_5:
    *a5 = 421;
    return result;
  }
  if ( a2 >= 253 || a3 <= 200 )
  {
    if ( a2 > 253 && a3 < 200 )
    {
      *a4 = 22;
      if ( !a1 )
      {
        v7 = 0;
        goto LABEL_4;
      }
      goto LABEL_5;
    }
    *a4 = 22;
  }
  else
  {
    *a4 = 527 - word_192FE2[14 * a1];
  }
  *a5 = 22;
  return result;
}
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];


//----- (000857F8) --------------------------------------------------------
int sub_857F8( int a1, int16_t *a2, int16_t *a3)
{
  int v4; // ecx
  _BOOL2 v5; // ax
  bool v6; // edx
  int16_t v7; // ax
  int16_t v9; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = -1;
  v5 = sub_918D5(2);
  *a2 = -1;
  *a3 = -1;
  if ( !v5 )
  {
    if ( word_199EC7 > -1 && a1 == 1 )
      goto LABEL_8;
    if ( word_199ECB > -1 && !a1 )
      goto LABEL_4;
    if ( word_199EC9 <= -1 || a1 != 1 )
    {
      if ( word_199ECD <= -1 || a1 )
        return v4;
      v9 = word_199ECD;
      goto LABEL_24;
    }
    goto LABEL_14;
  }
  if ( word_199ECB > -1 && !a1 )
  {
LABEL_4:
    v6 = byte_199ECF != 1;
    v7 = word_199ECB;
LABEL_5:
    *a3 = v7;
    return v6;
  }
  if ( word_199EC7 > -1 && a1 == 1 )
  {
LABEL_8:
    v6 = byte_199ECF != 1;
    v7 = word_199EC7;
    goto LABEL_5;
  }
  if ( word_199ECD <= -1 || a1 )
  {
    if ( word_199EC9 <= -1 || a1 != 1 )
      return v4;
LABEL_14:
    v9 = word_199EC9;
    goto LABEL_24;
  }
  v9 = word_199ECD;
LABEL_24:
  v4 = 4;
  *a2 = v9;
  return v4;
}
// 199EC7: using guessed type int16_t word_199EC7;
// 199EC9: using guessed type int16_t word_199EC9;
// 199ECB: using guessed type int16_t word_199ECB;
// 199ECD: using guessed type int16_t word_199ECD;
// 199ECF: using guessed type char byte_199ECF;


//----- (0008590A) --------------------------------------------------------
int16_t sub_8590A( int a1, int a2, int a3)
{
  int v5; // edi
  int v6; // ebx
  int v7; // edi
  int16_t v8; // ax
  int16_t v9; // dx
  int16_t v10; // ax
  int16_t v11; // dx
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v5 = a3;
  v6 = (a1 - mapOriginX_19998C) / a3;
  v7 = (a2 - mapOriginY_199990) / v5;
  if ( (int16_t)v6 <= 0 )
    v8 = (v6 & 0x8000u) != 0;
  else
    v8 = -1;
  if ( (int16_t)v7 <= 0 )
    v9 = (v7 & 0x8000u) != 0;
  else
    v9 = -1;
  if ( a1 != mapOriginX_19998C )
  {
    v10 = v6 * v8;
    word_199980 -= v10;
    word_19998A -= 2 * v10;
    word_199984 -= 4 * v10;
  }
  if ( a2 != mapOriginY_199990 )
  {
    v11 = v7 * v9;
    word_19997E -= v11;
    word_19998E -= 2 * v11;
    word_199986 -= 4 * v11;
  }
  word_199984 += word_199984 < 0 ? 0x280 : 0;
  word_199986 += word_199986 < 0 ? 0x1E0 : 0;
  word_19998A += word_19998A < 0 ? 0x280 : 0;
  word_19998E += word_19998E < 0 ? 0x1E0 : 0;
  word_199980 += word_199980 < 0 ? 0x280 : 0;
  word_19997E += word_19997E < 0 ? 0x1E0 : 0;
  word_199984 %= 640;
  word_199986 %= 480;
  word_19998A %= 640;
  word_19998E %= 480;
  word_199980 %= 640;
  result = word_19997E / 480;
  word_19997E %= 480;
  return result;
}
// 19997E: using guessed type int16_t word_19997E;
// 199980: using guessed type int16_t word_199980;
// 199984: using guessed type int16_t word_199984;
// 199986: using guessed type int16_t word_199986;
// 19998A: using guessed type int16_t word_19998A;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 19998E: using guessed type int16_t word_19998E;
// 199990: using guessed type int16_t mapOriginY_199990;


//----- (00085ABF) --------------------------------------------------------
int MapPosToScreen_85ABF( int a1, int a2, _WORD *a3, _WORD *a4)
{
  int16_t v4; // ax
  int16_t v5; // dx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v4 = ScaleToMapScale_7926C(a1 - mapOriginX_19998C);
  v5 = a2 - mapOriginY_199990;
  *a3 = v4 + 21;
  result = ScaleToMapScale_7926C(v5) + 21;
  *a4 = result;
  return result;
}
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;


//----- (00085AEC) --------------------------------------------------------
int sub_85AEC()
{
  int16_t v0; // dx
  int16_t i; // bx
  int16_t v3; // ax

  v0 = 0;
  v3 = fleetHeads_192248[0];   /* 85AEF mov ax, word_18A248 */
  if ( v3 <= -1 )
LABEL_7:
    return v3;   /* wave 184: 85AFD/85B2F jmp 8558F - eax = the last loaded word_18A248 entry */
  for ( i = ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + 5 * fleetHeads_192248[0])].owner;
        ;
        i = ships_197F9C[*(int16_t *)((char *)&shipList_1975D4 + 5 * v3)].owner )
  {
    if ( i == currentPlayer_19999C )
      goto LABEL_7;
    if ( v0 >= numFleetHeads_199A02 )
      break;
    v3 = fleetHeads_192248[v0++];
  }
  return -1;
}
// 192248: using guessed type int16_t fleetHeads_192248[500];
// 1975D4: using guessed type int16_t shipList_1975D4;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A02: using guessed type int16_t numFleetHeads_199A02;


//----- (00085B71) --------------------------------------------------------
int16_t sub_85B71( int a1)
{
  int16_t v1; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = stars_19306C[a1].size;
  return word_1931AC[(int16_t)(v1 + GetMapZoomIndex_79917())];
}
// 19306C: using guessed type int stars_19306C;
// 1931AC: using guessed type int16_t word_1931AC[];


//----- (00085B93) --------------------------------------------------------
int GetStarMapPosition_85B93( int a1, _WORD *a2, _WORD *a3)
{
  int v3; // ecx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 113 * a1;
  *a2 = ScaleToMapScale_7926C(*(_WORD *)(v3 + ((uint8_t*)stars_19306C) + 15) - mapOriginX_19998C) + 21;
  result = ScaleToMapScale_7926C(*(_WORD *)(v3 + ((uint8_t*)stars_19306C) + 17) - mapOriginY_199990) + 21;
  *a3 = result;
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 199990: using guessed type int16_t mapOriginY_199990;


//----- (00085BDD) --------------------------------------------------------
/* PORT (vlna 130): asm 0x85C83 `mov eax, ebx / jmp loc_83D00` - funkce VRACI
   `bx`. IDA z toho udelala `void` + JUMPOUT a zahodila i zaverecny blok
   loc_85C6A. Registr `bx` navic rozdelila na dve promenne (v1 a v3);
   tady je to jedna. */
int16_t sub_85BDD()
{
  int16_t v0; // di
  int16_t v1; // bx  (v IDA rozdeleno na v1 a v3)
  int v2; // ecx

  v0 = players_197F98[currentPlayer_19999C].homePlayerId;
  v1 = -1;
  if ( sub_918D5(0) )
    v1 = word_192FDE[0];
  if ( v1 == -1 || !HasColonyAtStar_79D1C(currentPlayer_19999C, v1) )
  {
    v2 = 0;
    v1 = planets_1930D4[v0].star;
    do
    {
      if ( HasColonyAtStar_79D1C(currentPlayer_19999C, v1) )
        break;
      ++v2;
      v1 = (int16_t)(v1 + 1) % numStars_19999A;
    }
    while ( (int16_t)v2 < numStars_19999A );
  }
  /* asm loc_85C6A: kdyz ani tak nic nevyslo, vezmi vychozi hvezdu rasy */
  if ( v1 == -1 )
    v1 = planets_1930D4[v0].star;
  return v1;
}
// 192FDE: using guessed type int16_t word_192FDE[];
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00085C8A) --------------------------------------------------------
void sub_85C8A(int a1, int a2, _BYTE *a3, char *a4, int16_t **a5)
{
  _BOOL1 v5; // al
  _BOOL1 v6; // dl
  int v7; // eax
  int16_t v8; // cx
  int16_t i; // si
  int v10; // eax
  int16_t v11; // ax
  char v12; // al
  int v13; // edx
  int16_t j; // si
  int v15; // eax
  char *v16; // [esp-4h] [ebp-2Ch]
  int16_t v17; // [esp+0h] [ebp-28h]
  _BYTE v18[8]; // [esp+4h] [ebp-24h] BYREF
  char *v19; // [esp+Ch] [ebp-1Ch]
  char *v20; // [esp+10h] [ebp-18h]
  int v21; // [esp+14h] [ebp-14h]
  int v22; // [esp+18h] [ebp-10h]
  int v23; // [esp+1Ch] [ebp-Ch]
  _BOOL1 v24; // [esp+20h] [ebp-8h]
  char v25; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_28 (word ptr): read as a word */
  v17 = a1;   /* wave 181: v17 saved by the prologue (push eax) */
  /* vlna 89: asm `enter 24h, 0 / push eax` - ulozene EAX lezi presne na
     [ebp-28h], coz je var_28 = v17 (`variable 'v17' is possibly undefined`).
     Je to SPILLNUTY registrovy argument = cislo hvezdy; telo funkce pouziva
     misto parametru a1 vyhradne jeho. Bez toho slo `113 * v17` mimo pole
     hvezd a padalo to uvnitr sub_7A133 (cteni z 0x17B0B8A1). */
  v17 = (int16_t)a1;
  v25 = a2;
  v19 = a4;
  v20 = a3;   /* vlna 89: asm `mov [ebp+var_18], ebx` - chybelo, takze
                 `*v20 = v12` nize zapisovalo pres neinicializovany ukazatel */
  v5 = IsPlayerOmniscient_79E06(currentPlayer_19999C);
  *a4 = 0;
  v6 = v5;
  *a3 = 0;
  v7 = GetMapZoomIndex_79917();
  if ( v25 )
  {
    LOWORD(v7) = byte_199F31;
    v21 = v7;
  }
  else
  {
    v21 = 0;
  }
  v24 = sub_7A133(v17);
  v8 = stars_19306C[v17].owner;
  if ( v6 || stars_19306C[v17].owner > -1 && v8 < 8 && StarHasContactedColony_78F4B(v17) )
  {
    if ( !v6 || v8 == currentPlayer_19999C || (a2 = v17, IsStarExploredBy_79E32(currentPlayer_19999C, v17)) )
    {
      strcpy(v19, (char *)(113 * v17 + ((uint8_t*)stars_19306C)));
    }
    else
    {
      HIWORD(a2) = HIWORD(stars_19306C);
      sprintf(v19, "(%s)", (char *)(((uint8_t*)stars_19306C) + 113 * v17));
    }
    if ( v8 <= -1 || v8 >= 8 )
    {
      LOWORD(a2) = (uint8_t)sub_7A440();
      v23 = a2;
      qmemcpy(v18, BuildColorRamp_8E5C5(a2, 1, 12), sizeof(v18));
      if ( (int16_t)v21 > 0 )
      {
        for ( i = 1; i < 8; ++i )
        {
          v10 = 9 * (int16_t)v21 / 5 + (uint8_t)v18[i];
          v18[i] = v10;
          if ( (uint8_t)v10 < v18[0] )
            v18[i] = v18[0];
          if ( v18[i] > 0x10u )
            v18[i] = 16;
        }
      }
      SetFontStyle_120BB5((int16_t)v23, (int)v18);
    }
    else
    {
      SetMapLabelFont_7A00A(v8, v25, v17);
    }
    if ( v24 )
    {
      sub_8EBFE(1);
      StrLower_132FCD((int)v19);
    }
    /* vlna 89: asm `call sub_79979 / cmp ax, 1 / jle return` - navratovou
       hodnotu IDA zahodila (`variable 'v11' is possibly undefined`) */
    v11 = sub_79979(v17);
    if ( v11 > 1 )
    {
      v12 = sub_88B5B(v17, v19, a5);
      *v20 = v12;
    }
  }
  else
  {
    v13 = v17;
    if ( IsStarExploredBy_79E32(currentPlayer_19999C, v17) )
    {
      LOWORD(v13) = (uint8_t)sub_7A440();
      v22 = v13;
      qmemcpy(v18, BuildColorRamp_8E5C5(v13, 1, 12), sizeof(v18));
      if ( (int16_t)v21 > 0 )
      {
        for ( j = 1; j < 8; ++j )
        {
          v15 = 9 * (int16_t)v21 / 5 + (uint8_t)v18[j];
          v18[j] = v15;
          if ( (uint8_t)v15 < v18[0] )
            v18[j] = v18[0];
          if ( v18[j] > 0x10u )
            v18[j] = 16;
        }
      }
      SetFontStyle_120BB5((int16_t)v22, (int)v18);
      v16 = v19;
      strcpy(v19, (char *)(((uint8_t*)stars_19306C) + 113 * v17));
      if ( v24 )
      {
        sub_8EBFE(2);
        StrLower_132FCD((int)v16);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x857F2 je epilog funkce */
}
// 85EA0: conditional instruction was optimized away because %var_14.2>=1
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 19306C: using guessed type int stars_19306C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F31: using guessed type char byte_199F31;


//----- (00085F2F) --------------------------------------------------------
void sub_85F2F()
{
  int16_t v0; // cx
  int16_t i; // dx
  int v2; // eax
  int v3; // eax
  int16_t v4; // di
  int v5; // eax
  uint64_t v6; // rax
  _WORD v7[72]; // [esp+0h] [ebp-94h] BYREF
  int v8; // [esp+90h] [ebp-4h]

  v0 = 0;
  for ( i = 0; i < numStars_19999A; ++i )
  {
    if ( mapScale_199992 != mapScaleMax_1999A0 || (int8_t)stars_19306C[i].unknown100[0] >= 0 )
    {
      if ( !IsStarOnMapView_8A188(i) )
        continue;
      v2 = 113 * i + ((uint8_t*)stars_19306C);
      if ( *(_BYTE *)(v2 + 22) == 6 || *(char *)(v2 + 100) >= 0 )
        continue;
    }
    v3 = v0++;
    v7[v3] = i;
  }
  if ( v0 > 0 )
  {
    v4 = 1;
    v5 = sub_79F26((int)v7, v0, 1);
    while ( v4 < v0 )
    {
      v8 = v4 + 1;
      v6 = j___clock(v5, 0, v4);
      v5 = v6 / (unsigned int)v8;
      ++v4;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 19306C: using guessed type int stars_19306C;
// 199992: using guessed type int16_t mapScale_199992;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (00085FF2) --------------------------------------------------------
void sub_85FF2_131(int a1)
{
  int16_t v1; // bx
  int16_t v2; // si
  char *v3; // eax
  int64_t v4; // rax
  _BYTE v5[80]; // [esp+0h] [ebp-50h] BYREF

  v1 = 1;
  v2 = 0;
  while ( 1 )
  {
    if ( IsTechAvailable_E412B(3753 * currentPlayer_19999C + (uint8_t*)players_197F98, v1) )
    {
      ++v2;
      GivePlayerTech_E4204(3753 * currentPlayer_19999C + (uint8_t*)players_197F98, v1, a1);
    }
    if ( ++v1 >= 204 )
    {
      v3 = GetHString_7A990(0xDCu);
      v4 = sprintf(v5, v3, v2);
      ShowMessageByType_7A25F(&byte_199F28, (int)(intptr_t)v5, 0);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8373B je epilog funkce */
    }
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F28: using guessed type char byte_199F28;


//----- (00086076) --------------------------------------------------------
int16_t sub_86076( int a1)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 113 * a1;
  if ( *(_BYTE *)(((uint8_t*)stars_19306C) + v2 + 22) != 6 )
  {
    sub_87AF9(a1);
    byte_199F31 += byte_199F30;
    if ( byte_199F31 == 3 || (LOWORD(v2) = byte_199F31, byte_199F31 == -1) )
    {
      LOWORD(v2) = -byte_199F30;
      byte_199F30 = -byte_199F30;
    }
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 199F30: using guessed type char byte_199F30;
// 199F31: using guessed type char byte_199F31;


//----- (000860C3) --------------------------------------------------------
_BOOL1 sub_860C3()
{
  return !lastScreen_199F19
      || lastScreen_199F19 == 11
      || lastScreen_199F19 == 30
      || lastScreen_199F19 == 31
      || lastScreen_199F19 == 35
      || lastScreen_199F19 == 28
      || lastScreen_199F19 == 36
      || lastScreen_199F19 == 8
      || lastScreen_199F19 == 39
      || lastScreen_199F19 == 43
      || lastScreen_199F19 == 40
      || lastScreen_199F19 == 12;
}
// 199F19: using guessed type char lastScreen_199F19;


//----- (00086111) --------------------------------------------------------
_DWORD *sub_86111()
{
  _DWORD *result; // eax

  MarkBlock_1112EC(mainPool_192ED4, 15);
  dword_1975CC = (int)LbxReloadNext_126B42((int)aBuffer0Lbx_2, 15, mainPool_192ED4);
  dword_1975D0 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx_2, 16, mainPool_192ED4);
  dword_1975B4 = (int)LbxReloadNext_126B42((int)aBuffer0Lbx_2, 17, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aBuffer0Lbx_2, 18, mainPool_192ED4);
  dword_1975C0 = (int)result;
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1975B4: using guessed type int dword_1975B4;
// 1975C0: using guessed type int dword_1975C0;
// 1975CC: using guessed type int dword_1975CC;
// 1975D0: using guessed type int dword_1975D0;


//----- (00086188) --------------------------------------------------------
void MainScreen_86188(char *a1)
{
  _BOOL1 v1; // al
  int v2; // eax
  int v3; // edx
  int v4; // eax
  int v5; // ebx
  int v6; // eax
  int i; // ecx
  int v8; // esi
  void *v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // edx
  int v15; // eax
  int v16; // eax
  int16_t v17; // dx
  int16_t v18; // bx
  char v19; // cl
  int16_t v20; // ax
  int16_t v21; // si
  _BOOL1 v22; // cl
  char *v23; // eax
  int16_t v24; // bx
  char *v25; // edx
  int16_t v26; // dx
  uint16_t v27; // ax
  int16_t v28; // si
  int16_t v29; // ax
  int16_t v30; // ax
  int16_t v31; // ax
  char *v32; // eax
  int16_t v33; // si
  int16_t v34; // bx
  int16_t v35; // ax
  int16_t v36; // dx
  int v37; // edx
  char *v38; // eax
  int v39 = 0; // eax
  int16_t v40; // ax
  void *v41; // eax
  int v42; // eax
  int v43; // eax
  int v44; // edx
  int v45; // eax
  int v46; // eax
  int v47; // eax
  int16_t v48; // bx
  int16_t v49; // si
  int16_t v50; // dx
  int v51; // ecx
  int16_t v52; // ax
  int16_t v53; // ax
  int16_t v54; // ax
  int16_t v55; // ax
  int16_t v56; // ax
  int16_t v57; // ax
  int16_t v58; // ax
  int16_t v59; // ax
  int16_t v60; // ax
  int16_t v61; // ax
  int v62; // eax
  int v63; // eax
  int v64; // [esp-4h] [ebp-64Eh]
  int16_t v65[500]; // [esp+0h] [ebp-64Ah] BYREF - wave 183: 1000 B ship list (BuildPlayerShipList_7802A(..., 500) memsets it), was int[23]
  int64_t v66; // [esp+5Ch] [ebp-5EEh]
  int64_t v67; // [esp+64h] [ebp-5E6h]
  int v68; // [esp+6Ch] [ebp-5DEh]
  char v69[200]; // [esp+3E8h] [ebp-262h] BYREF
  char v70[200]; // [esp+4B0h] [ebp-19Ah] BYREF
  char v71[200]; // [esp+578h] [ebp-D2h] BYREF
  _BYTE v72[80]; // [esp+640h] [ebp-Ah] BYREF
  int16_t v73; // [esp+690h] [ebp+46h] BYREF
  int v74; // [esp+694h] [ebp+4Ah] BYREF
  int16_t v75; // [esp+698h] [ebp+4Eh] BYREF
  char *v76; // [esp+69Ch] [ebp+52h]
  int16_t v77; // [esp+6A0h] [ebp+56h] BYREF
  int v78; // [esp+6A4h] [ebp+5Ah] BYREF
  int16_t v79; // [esp+6A8h] [ebp+5Eh] BYREF
  int v80; // [esp+6ACh] [ebp+62h] BYREF
  int16_t v81; // [esp+6B0h] [ebp+66h] BYREF
  int v82; // [esp+6B4h] [ebp+6Ah]
  int v83; // [esp+6B8h] [ebp+6Eh] BYREF
  int v84; // [esp+6BCh] [ebp+72h]
  int v85; // [esp+6C0h] [ebp+76h]
  int v86; // [esp+6C4h] [ebp+7Ah] BYREF
  _BOOL1 v87; // [esp+6C8h] [ebp+7Eh]

  v1 = sub_860C3();
  byte_19C19A = 0;
  v87 = v1;
  byte_19C19B = 1;
  AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 1);
  dword_1933F4 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 76000);
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  v2 = GetPictureBufferSize_12DAA4(60, 60);
  dword_1932D0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v2);
  sub_A20CD();
  memset(&word_199EC7, -1, 9);
  sub_6F280();
  v3 = 0;
  do
  {
    v4 = 113 * (int16_t)v3;
    v5 = ((uint8_t*)stars_19306C);
    *(_BYTE *)(((uint8_t*)stars_19306C) + v4 + 100) = -1;
    ++v3;
    *(_BYTE *)(v5 + v4 + 101) = -1;
  }
  while ( (int16_t)v3 < 72 );
  word_19C164 = 0;
  word_1999CA = -1;
  selectedStar_199960 = -1;
  sub_11946A(20);
  sub_113E92();
  word_199976 = 0;
  byte_19C197 = 1;
  byte_19C19D = -1;
  byte_199F21 = 0;
  word_19C18A = -1;
  if ( gameMode_199F3A != 1 && sub_918D5(2) )
  {
    if ( !sub_780D3() )
      ResetMapFields_91A40();
    word_199966 = -1;
  }
  sub_124C08();
  byte_199F28 = 1;
  v82 = 0;
  v74 = 0;
  mapZoom_19999E = GetMapZoomIndex_79917();
  ClearFields_11C2F0();
  v6 = ResetMainScreenFields_89F8A();
  InitCheatCodes_81D15(v6, v3);
  if ( !v87 && lastScreen_199F19 == 39 && sub_918D5(0) && byte_199F2C )
    byte_19D32C = 1;
  for ( i = 0; (int16_t)i < numStars_19999A; ++i )
  {
    v8 = (int16_t)i;
    v3 = GetStarDisplayOwner_7A1A8(i, currentPlayer_19999C);
    v5 = ((uint8_t*)stars_19306C);
    stars_19306C[v8].owner = v3;
  }
  BuildFleetMarkers_A0305();
  UpdateFleetMarkerPositions_A07C8();
  if ( byte_19C18F )
  {
    word_199A06 = -1;
  }
  else if ( sub_72617() )
  {
    sub_71B1C();
  }
  if ( byte_19C1A2 || !v87 && (byte_19C1A0 || byte_199F39) )
  {
    sub_8A6C2();
    byte_199EFE = 1;
  }
  else
  {
    if ( sub_918D5(0) )
    {
      word_1999C6 = -1;
      sub_A20CD();
    }
    v5 = 173;
    v3 = 0;
    LoadPalette_1205E6(0, 0, 173);
    if ( lastScreen_199F19 == 36 )
    {
      SetPageOff_124D41();
      DrawMainScreen_84E9D();
      v9 = CopyOffToBack_124DEC();
      TogglePagesWithAudio_1077D((int)v9, 0, 173, (int16_t *)a1);
      sub_124C08();
    }
    sub_81D73();
  }
  byte_19C19B = 0;
  byte_19C18F = 1;
  if ( g_orion150 )   /* 1.50 0863FD: sub_1E4C01 - pusha / sub_1FB91B / popa */
    sub_1FB91B();
  if ( !byte_190488[currentPlayer_19999C] )
  {
    if ( stardate_192FD8 == 35000 )
    {
      DeactivateHelpList_1196F7();
      sub_8249C((int16_t *)a1);
      sub_6F280();
    }
    byte_190488[currentPlayer_19999C] = 1;
  }
  byte_19C1A0 = 1;
  byte_199F39 = 0;
  if ( gameMode_199F3A )
  {
    i = currentPlayer_19999C;
    if ( (((int)(uint8_t)byte_19C19F >> currentPlayer_19999C) & 1) != 0 )
    {
      LOBYTE(i) = currentPlayer_19999C;
      byte_19C19F &= ~(1 << currentPlayer_19999C);
      sub_8A571();
    }
  }
  while ( 1 )
  {
    if ( (_WORD)v74 || word_199A0E )
    {
      byte_199F1D = 101;
      word_199966 = -1;
      DeactivateAutoFunction_119281();
      word_1999FC = 0;
      if ( byte_19C18F )
        word_199A06 = -1;
      word_19995C = -1;
      word_199964 = -1;
      word_199956 = 0;
      sub_A20CD();
      word_199988 = -1;
      DeactivateHelpList_1196F7();
      byte_19C18E = 0;
      byte_199F38 = 0;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83D00 je epilog funkce */
    }
    if ( (gameMode_199F3A == 2 || gameMode_199F3A == 3) && (uint16_t)ProcessAudienceRequests_8250C((int16_t *)a1) == 1 )
    {
      v3 = 1;
      AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 1);
      ClearFields_11C2F0();
      v10 = ResetMainScreenFields_89F8A();
      InitCheatCodes_81D15(v10, 1);
      FadeOut_C5BB9();
      sub_81D73();
      if ( sub_918D5(2) )
      {
        byte_19C18E = 0;
        byte_199F38 = 0;
      }
      else if ( sub_918D5(0) )
      {
        sub_A20CD();
      }
      sub_8A6C2();
    }
    byte_19C195 = -1;
    MarkTime_12C2A0();
    v85 = GetInput_1171AB(0, v3, v5, i);
    if ( (v85 & 0x8000u) != 0 && byte_19C19C )
      byte_19C19C = 0;
    if ( (v85 & 0x8000u) != 0 && byte_199F0C == 1 )
    {
      byte_199F0C = 0;
      SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
      v3 = 1;
      v82 = 0;
      AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 1);
      sub_6F280();
    }
    if ( cheatUsed_1ACE74 )
    {
      SetPageOff_124D41();
      DrawMainScreenView_84555(a1);
      v13 = TogglePagesWithAudio_1077D(0, v3, v5, (int16_t *)a1);
      LOWORD(v13) = word_19C162;
      v85 = v13;
    }
    v14 = (uint8_t*)players_197F98;
    if ( (int8_t)players_197F98[currentPlayer_19999C].unknown3680[18] != -1 )
    {
      SetPageOff_124D41();
      DrawMainScreenView_84555(a1);
      v16 = TogglePagesWithAudio_1077D(0, v14, v5, (int16_t *)a1);
      LOWORD(v16) = word_19C162;
      v85 = v16;
    }
    v76 = GetHoverField_114177();
    if ( (_WORD)v85 == word_1999C8 || (int16_t)v85 == -word_1999C8 )
    {
      v17 = GetMouseX_123ABA();
      v18 = GetMouseY_123AE7();
      v19 = ((int16_t)v85 <= 0) + 1;
      if ( sub_918D5(2) )
      {
        a1 = (char *)v17;
        sub_82CB7(v17, v18, v19);
        if ( word_199ECB == -1 )
          sub_82BE8(v17, v18, v19);
      }
      else
      {
        a1 = (char *)v18;
        sub_82BE8(v17, v18, v19);
        if ( word_199EC7 == -1 )
          sub_82CB7(v17, v18, v19);
      }
    }
    else
    {
      word_199EC7 = -1;
      word_199ECB = -1;
    }
    if ( !word_199976 )
    {
      v20 = sub_857F8(0, (int16_t *)&v78, &v73);
      v21 = v20;
      v22 = 0;
      word_19C18A = v78;
      if ( (!v20 || v20 == 4) && sub_918D5(2) )
        v22 = sub_72617();
      if ( !v21 && stars_19306C[v73].spectralClass != 6 && byte_19C19C )
      {
        byte_19C19C = 0;
        SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
        RedirectAllRelocations_785EC(v73, currentPlayer_19999C);
        v64 = ((uint8_t*)stars_19306C) + 113 * v73;
        v23 = GetHString_7A990(0xDDu);
        v24 = 0;
        sprintf(v72, v23, v64);
        v25 = v72;
LABEL_74:
        ShowMessageByType_7A25F(&byte_199F28, (int)v25, v24);
        goto LABEL_115;
      }
      if ( v21 || v73 <= -1 || v22 )
      {
        if ( !v22 || v73 <= -1 || v21 || stars_19306C[v73].spectralClass == 6 )
        {
          if ( v22 && v21 == 4 && sub_918D5(2) )
          {
            word_1999CA = -1;
            if ( stars_19306C[(int16_t)v78].spectralClass == 6 )
              word_19995C = -1;
            else
              word_19995C = v78;
          }
        }
        else
        {
          BuildPlayerShipList_7802A((int)v65, 500, 0xFF);
          CalcFleetTravel_FF799((int16_t *)v65, v73, &byte_1992A8);
          if ( !byte_1992AD )
          {
            v69[0] = 0;
            if ( byte_1992A8 )
            {
              v27 = 33;
              goto LABEL_97;
            }
            if ( byte_1992A9 )
            {
              v27 = 34;
              goto LABEL_97;
            }
            if ( byte_1992AA )
            {
              v27 = 35;
              goto LABEL_97;
            }
            if ( byte_1992B5 )
            {
              v27 = 36;
LABEL_97:
              strcpy(v69, GetHString_7A990(v27));
              a1 = v69;
            }
            if ( !v69[0] )
              goto LABEL_115;
            v24 = 3;
            v25 = v69;
            goto LABEL_74;
          }
          v28 = sub_712E1();
          SetShipsDestination_FFD08((int16_t *)v65, v73, &byte_1992A8);
          word_19995C = -1;
          if ( v28 == word_199BB8 )
            byte_199F33 = 1;
          else
            v84 = sub_7109B();
          if ( g_orion150 )   /* 1.50 868E0 */
            Hook150_1E3719(v65);
          else
            BuildFleetMarkers_A0305();
          UpdateFleetMarkerPositions_A07C8();
          if ( v28 == word_199BB8 )
            v29 = 0;
          else
            v29 = v84;
          v30 = GetFleetFirstShip_78013(v29);
          v31 = sub_78B0E(v30);   /* wave 184: 86906 mov word_1999B8, ax */
          word_1999B8 = v31;
          sub_7229E(0, 0);
          sub_77BF1();
          if ( word_1999B8 == -1 )
            ResetMapFields_91A40();
          byte_199F28 = 1;
          word_199A06 = -1;
        }
      }
      else
      {
        v26 = -1;
        if ( byte_199BE3 && stars_19306C[v73].spectralClass != 6 )
          v26 = sub_7819E(v73, currentPlayer_19999C);
        if ( v26 == -1 )
          sub_83669(v73);
        else
          TryOpenColonyScreen_8310E((char *)v26, &v74);
      }
    }
LABEL_115:
    if ( sub_918D5(0) && !word_199976 && word_1999C6 > -1 && word_1999C6 < numStars_19999A && (_WORD)v85 != word_192FEC[0] )
    {
      LOWORD(v32) = GetMouseX_123ABA();
      a1 = v32;
      v33 = GetMouseY_123AE7();
      v34 = sub_899AB((int16_t)v76, v85, (int)word_1992D4, &v75, &v79, (int16_t *)&v86, &v77, (int16_t *)&v80);
      word_1999DC = v86;
      if ( (int16_t)v80 == -1 && word_1999C0 > 2000 && word_1999C0 < 2004 )
      {
        word_1999C0 = -1;
      }
      else if ( (int16_t)v80 > -1 )
      {
        word_1999C0 = v80;
      }
      if ( (int16_t)a1 < word_192FE4[0]
        || (int16_t)a1 > word_192FE4[0] + word_192FE2[0]
        || v33 < word_192FE6[0]
        || v33 > word_192FE6[0] + word_192FE0[0] )
      {
        word_1999C0 = -1;
      }
      if ( !v34 )
      {
        if ( v77 <= -1 )
        {
          v36 = (uint16_t)planets_1930D4[GetStarPlanet_79C54(word_192FDE[0], v79)].colony;
          if ( v36 > -1 && v36 < numColonies_199996 && (int8_t)colonies_192B18[v36].owner == currentPlayer_19999C )
            TryOpenColonyScreen_8310E((char *)v36, &v74);
        }
        else
        {
          v35 = sub_78800(v77);   /* vlna 147: asm `cwde` -> a1 pro sub_831B1 */
          sub_831B1(v35, 0, 0, (int16_t *)a1);
        }
      }
    }
    /* wave 166: the real call is fastcall(eax, edx, ebx, ecx) plus EDI:
         cseg01:00086B09  movsx ebx, word ptr [ebp+82h+var_30]   ; v76
         cseg01:00086B0D  movsx edx, word ptr [ebp+82h+var_C]    ; v85
         cseg01:00086B11  lea   ecx, [ebp+82h+var_38]           ; &v74
         cseg01:00086B14  movsx eax, word_191976                ; word_199976
       The port already computed all three into v5/v37/i and then dropped
       them on the floor, passing 27 phantom arguments instead. */
    sub_89183(word_199976, (int16_t)v85, (int16_t)v76, (int16_t *)&v74, a1);
    if ( !word_199976 )
    {
      v5 = (int)&v81;
      v37 = sub_857F8(1, (int16_t *)&v83, &v81);
      word_19C180 = v83;
      if ( (int16_t)v83 != -1 )
        word_19995C = -1;
      if ( !(_WORD)v37 )
      {
        v37 = 1;
        sub_831B1(v81, 1, (int16_t)&v81, (int16_t *)a1);
      }
    }
    if ( !word_199976 )
    {
      i = (int16_t)v85;
      sub_825A8((int16_t)v85, &v74, v5, (int16_t)v85);
      v37 = (int)&v74;
      ApplyCheatCode_82809(i, a1);
    }
    if ( (_WORD)v85 == word_19C170 && !word_199976 )
    {
      v38 = GetHString_7A990(0xDEu);
      if ( g_orion150 )
        Hook150_Exit(v38, 1);   /* 1.50 86BA9: call sub_16957E, a normal end */
      ExitWithMessage_126487(v38, v37);
    }
    if ( (_WORD)v85 != word_19C17C || word_199976 )
    {
      if ( word_199976 || byte_199BF1 <= -1 || byte_199BF1 >= 10 || (int16_t)v85 != -1109 )
      {
        if ( !word_199976 && byte_199BF1 > -1 && byte_199BF1 < 10 && (int16_t)v85 == -1110 )
          ConfirmSaveGame_80715(&v74);
      }
      else if ( (uint8_t)gameMode_199F3A > 1u )
      {
        v5 = 3;
        v37 = (int)v71;
        strcpy(v71, GetHString_7A990(0x20u));   /* the 1.50 change is in sub_89183 (894C8) */
        a1 = v71;
        ShowMessageByType_7A25F(&byte_199F28, (int)v71, 3);
      }
      else
      {
        ConfirmLoadGame_807A6(&v74);
      }
    }
    else
    {
      word_199830 = 0;
      currentScreen_199A08 = 8;
      returnScreen_199A10 = 0;
      v74 = 1;
    }
    if ( (_WORD)v85 == word_19C188 && !word_199976 )
    {
      if ( sub_918D5(2) || sub_918D5(0) )
      {
        ClearFields_11C2F0();
        SetPageOff_124D41();
        LOWORD(v39) = DrawMainScreen_84E9D();
        TogglePagesWithAudio_1077D(0, v37, v5, (int16_t *)a1);
      }
      currentScreen_199A08 = 4;
      returnScreen_199A10 = 0;
      v74 = 1;
      byte_19C19D = 4;
    }
    if ( (_WORD)v85 == word_19C17E && !word_199976 )
    {
      currentScreen_199A08 = 20;
      returnScreen_199A10 = 0;
      v74 = 1;
    }
    if ( (_WORD)v85 == word_19C17A && !word_199976 )
    {
      currentScreen_199A08 = 9;
      returnScreen_199A10 = 0;
      v74 = 1;
    }
    if ( (_WORD)v85 == word_19C162 && !word_199976 )
    {
      nullsub_14(v85);
      byte_19C198 = 1;
      byte_199F2D = 0;
      v37 = 0;
      word_1999DE = -1000;
      sub_83411(&v74, 0, v5);
    }
    if ( (_WORD)v85 == word_19C172 && !word_199976 )
    {
      currentScreen_199A08 = 6;
      returnScreen_199A10 = 0;
      v74 = 1;
    }
    if ( (_WORD)v85 == word_19C184 && !word_199976 )
    {
      currentScreen_199A08 = 32;
      returnScreen_199A10 = 0;
      v74 = 1;
    }
    if ( (_WORD)v85 == word_19C182 && !word_199976 )
    {
      if ( byte_199F1F )
      {
        /* PORT (vlna 130): asm 0x86E39 `call sub_85BDD` -> loc_86E3E
           `mov word_191838, ax` - navratova hodnota jde do `word_199838`, coz je
           soustava, kterou ukaze obrazovka LEADERS (nastavuje se currentScreen_199A08 = 29).
           IDA ji zahodila a nechala `v40` neinicializovanou ("variable v40 is
           possibly undefined"); vychazela z ni 0, takze LEADERS ukazovaly "Orion"
           misto "Trilar", prazdny pohled na soustavu a spatne oznacenou hvezdu
           v minimape. Po oprave vraci sub_85BDD 29 = "Trilar". */
        v40 = sub_85BDD();
      }
      else if ( sub_918D5(2) )
      {
        v40 = word_1999B8;
      }
      else
      {
        v40 = sub_85AEC();
      }
      word_199838 = v40;
      byte_19C19D = 0;
      currentScreen_199A08 = 29;
      returnScreen_199A10 = 0;
      v74 = 1;
    }
    if ( (_WORD)v85 == word_19C168 && !word_199976 )
    {
      byte_199F37 = 1;
      ClearFields_11C2F0();
      ResetMainScreenFields_89F8A();
      SetPageOff_124D41();
      DrawMainScreen_84E9D();
      v41 = CopyOffToBack_124DEC();
      TogglePagesWithAudio_1077D((int)v41, v37, v5, (int16_t *)a1);
      sub_124C08();
      if ( sub_918D5(2) )
        byte_19C1A2 = 1;
      currentScreen_199A08 = 36;
      goto LABEL_197;
    }
    if ( (_WORD)v85 == word_19C166 )
    {
      if ( (int16_t)players_197F98[currentPlayer_19999C].totalFreighters <= 0 )
      {
        v5 = 3;
        strcpy(v70, GetHString_7A990(0xDFu));
        a1 = v70;
        ShowMessageByType_7A25F(&byte_199F28, (int)v70, 3);
      }
      else
      {
        currentScreen_199A08 = 35;
        returnScreen_199A10 = 0;
        v74 = 1;
        byte_19C18F = 0;
      }
      goto LABEL_207;
    }
    if ( (_WORD)v85 == word_19C158 && !word_199976 )
    {
      currentScreen_199A08 = 43;
LABEL_197:
      returnScreen_199A10 = 0;
      byte_19C18F = 0;
      v74 = 1;
      goto LABEL_207;
    }
    if ( (_WORD)v85 == word_19C15A )
    {
      ClearFields_11C2F0();
      ResetMainScreenFields_89F8A();
      AssignAutoFunction_1191CA((int)DrawMainScreen_84E9D, 1);
      SetPageOff_124D41();
      DrawMainScreen_84E9D();
      CopyOffToBack_124DEC();
      sub_124C08();
      v43 = TogglePagesWithAudio_1077D(0, 1, v5, (int16_t *)a1);
      TaxRatePopup_CC20B(v43, 1, (int *)v5, i);
      v85 = -1;
      UpdatePlayerColonies_E2D72(currentPlayer_19999C, (int)a1);
      v74 = 1;
      byte_19C18F = 0;
      currentScreen_199A08 = 0;
    }
LABEL_207:
    if ( (_WORD)v85 == word_19C178 && mapScale_199992 < mapScaleMax_1999A0 || (_WORD)v85 == word_19C176 && mapScale_199992 > 10 )
    {
      v44 = 0;
      do
      {
        v45 = 113 * (int16_t)v44;
        v5 = ((uint8_t*)stars_19306C);
        *(_BYTE *)(((uint8_t*)stars_19306C) + v45 + 100) = -1;
        ++v44;
        *(_BYTE *)(v5 + v45 + 101) = -1;
      }
      while ( (int16_t)v44 < 72 );
      word_19C164 = 0;
      DeactivateHelpList_1196F7();
    }
    if ( (_WORD)v85 != word_19C176 || mapScale_199992 <= 10 || word_199976 )
    {
      if ( (_WORD)v85 == word_19C178 && byte_199F0C == 1 && !word_199976 )
      {
        v47 = IncreaseMapZoomChecked_796E2();
        if ( !(_WORD)v47 )
        {
          v82 = v47;
          byte_199F0C = 0;
          SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
          AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 1);
          sub_6F280();
        }
      }
      else if ( (_WORD)v85 != word_19C178 || mapScale_199992 >= mapScaleMax_1999A0 || word_199976 )
      {
        if ( (_WORD)v85 == word_19C15C && byte_199F0C == 1 && !word_199976 )
        {
          sub_9191D();
          byte_199F0C = 0;
          sub_6F280();
          SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
          AssignAutoFunction_1191CA((int)DrawMainScreenView_84555, 1);
          v57 = ScaleFromMapScale_7927F((int16_t)(word_19C15E - 21));   /* wave 182: 0x87425 */
          mapOriginX_19998C += v57;
          v58 = ScaleFromMapScale_7927F((int16_t)(word_19C160 - 21));   /* wave 182: 0x8743B */
          mapOriginY_199990 += v58;
          v82 = 0;
          v59 = GetMapScaleForZoom_790A4(mapZoom_19999E);
          word_199980 = 22;
          word_19998A = 22;
          word_199984 = 22;
          word_19997E = 22;
          word_19998E = 22;
          word_199986 = 22;
          byte_199F28 = 1;
          mapScale_199992 = v59;
        }
      }
      else
      {
        v48 = mapOriginX_19998C;
        v49 = mapOriginY_199990;
        v50 = GetMapZoomIndex_79917();
        IncreaseMapZoom_796BF();
        mapScale_199992 = GetMapScaleForZoom_790A4(mapZoom_19999E);
        v51 = (int16_t)GetMapZoomIndex_79917() - v50;
        mapOriginX_19998C -= (506 * v51 - (__CFSHL__((506 * v51) >> 31, 2) + 4 * ((506 * v51) >> 31))) >> 2;
        mapOriginY_199990 -= (400 * v51 - (__CFSHL__((400 * v51) >> 31, 2) + 4 * ((400 * v51) >> 31))) >> 2;
        v82 = 0;
        if ( mapOriginX_19998C > 506 * (mapScaleMax_1999A0 - mapScale_199992) / 10 )
          mapOriginX_19998C = 506 * (mapScaleMax_1999A0 - mapScale_199992) / 10;
        i = 10;
        if ( mapOriginY_199990 > 400 * (mapScaleMax_1999A0 - mapScale_199992) / 10 )
          mapOriginY_199990 = 400 * (mapScaleMax_1999A0 - mapScale_199992) / 10;
        if ( mapOriginX_19998C < 0 )
          mapOriginX_19998C = 0;
        if ( mapOriginY_199990 < 0 )
          mapOriginY_199990 = 0;
        if ( mapScale_199992 == mapScaleMax_1999A0 )
        {
          mapOriginX_19998C = 0;
          mapOriginY_199990 = 0;
        }
        v52 = ScaleFromMapScale_7927F((int16_t)(mapMaxX_199A0C - 640));   /* wave 182: 0x87336 */
        if ( v52 < mapOriginX_19998C )
        {
          v53 = ScaleFromMapScale_7927F((int16_t)(mapMaxX_199A0C - 640));
          mapOriginX_19998C = v53;
        }
        v54 = ScaleFromMapScale_7927F(400);   /* wave 182: 0x87361 */
        if ( mapOriginY_199990 > mapMaxY_199A0A - v54 )
        {
          v55 = ScaleFromMapScale_7927F(400);
          mapOriginY_199990 = mapMaxY_199A0A - v55;
        }
        v56 = mapOriginX_19998C - v48;
        v5 = 1;
        byte_199F28 = 1;
        sub_8590A(v56, mapOriginY_199990 - v49, 1);
      }
    }
    else
    {
      if ( !(_WORD)v82 )
        sub_919A4();
      ++v82;
      if ( !byte_199F0C )
      {
        DeactivateHelpList_1196F7();
        byte_199F0C = 1;
        MarkPaletteChanged_1318D4(0, 255);
        sub_133237();
        sub_124B65();
        SetPageOff_124D41();
        DrawMainScreen_84E9D();
        MarkBlock_1112EC(mainPool_192ED4, 401);
        v46 = GetPictureBufferSize_12DAA4(507, 401);
        dword_19C150 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v46);
        sub_12E148(22, 22, 527, 421, dword_19C150);
        i = 421;
        v5 = 527;
        ReleaseBlock_1113CC(mainPool_192ED4, 22);
        ShadeRectClipped_90006(22, 22, 527, 421);
        CopyOffToBack_124DEC();
        sub_124C08();
        AssignAutoFunction_1191CA((int)sub_84BCE, 1);
      }
      byte_199F0C = 1;
      RestoreFieldCount_119400(word_19C154);
      sub_81D73();
      SetMouseList_123E6C((int)unk_182175, 5);
      DecreaseMapZoom_78FE6();
      byte_199F28 = 1;
    }
    v3 = -word_1999C8;
    if ( (int16_t)v85 == v3 && !word_199976 && mapScale_199992 != mapScaleMax_1999A0 )
    {
      v60 = ScaleFromMapScale_7927F((int16_t)word_1999C2);   /* wave 182: 0x874CE */
      v3 = (int16_t)(mapOriginY_199990 + v60);
      v61 = ScaleFromMapScale_7927F((int16_t)word_1999C4);   /* wave 182: 0x874E4 */
      CenterMapOnPoint_89DF9((int16_t)(mapOriginX_19998C + v61), v3);
    }
    if ( !(_WORD)v74 && !word_199A0E )
    {
      if ( word_199976 )
      {
        word_199976 = 0;
        sub_1172D4();
        ClearFields_11C2F0();
        v62 = ResetMainScreenFields_89F8A();
        InitCheatCodes_81D15(v62, v3);
      }
      else
      {
        RestoreFieldCount_119400(word_19C154);
        sub_1172FC();
        sub_1194C4();
      }
      sub_81D73();
      if ( byte_199F0C == 1 )
      {
        SetPageOff_124D41();
        sub_84BCE();
      }
      else
      {
        SetPageOff_124D41();
        DrawMainScreenView_84555(a1);
      }
      TogglePagesWithAudio_1077D(0, v3, v5, (int16_t *)a1);
    }
    if ( sub_918D5(2) )
    {
      if ( byte_19C19E && !GetMouseButtons_124075() )
      {
        byte_19C19E = 0;
        sub_117174(2);
      }
      sub_71B91();
      if ( !sub_72617() )
        word_19995C = -1;
    }
    ReleaseTime_12C2C6(1);
  }
}
// FE8BD: using guessed type int nullsub_14(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 192FD8: using guessed type int stardate_192FD8;
// 192FDE: using guessed type int16_t word_192FDE[];
// 192FE0: using guessed type int16_t word_192FE0[];
// 192FE2: using guessed type int16_t word_192FE2[];
// 192FE4: using guessed type int16_t word_192FE4[];
// 192FE6: using guessed type int16_t word_192FE6[];
// 192FEC: using guessed type int16_t word_192FEC[];
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1932D0: using guessed type int dword_1932D0;
// 1933F4: using guessed type int dword_1933F4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1992A8: using guessed type char byte_1992A8;
// 1992A9: using guessed type char byte_1992A9;
// 1992AA: using guessed type char byte_1992AA;
// 1992AD: using guessed type char byte_1992AD;
// 1992B5: using guessed type char byte_1992B5;
// 1992D4: using guessed type int16_t word_1992D4[10];
// 199830: using guessed type int16_t word_199830;
// 199838: using guessed type int16_t word_199838;
// 199956: using guessed type int16_t word_199956;
// 19995C: using guessed type int16_t word_19995C;
// 199960: using guessed type int16_t selectedStar_199960;
// 199964: using guessed type int16_t word_199964;
// 199966: using guessed type int16_t word_199966;
// 199976: using guessed type int16_t word_199976;
// 19997E: using guessed type int16_t word_19997E;
// 199980: using guessed type int16_t word_199980;
// 199984: using guessed type int16_t word_199984;
// 199986: using guessed type int16_t word_199986;
// 199988: using guessed type int16_t word_199988;
// 19998A: using guessed type int16_t word_19998A;
// 19998C: using guessed type int16_t mapOriginX_19998C;
// 19998E: using guessed type int16_t word_19998E;
// 199990: using guessed type int16_t mapOriginY_199990;
// 199992: using guessed type int16_t mapScale_199992;
// 199996: using guessed type int16_t numColonies_199996;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19999E: using guessed type int16_t mapZoom_19999E;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 1999B8: using guessed type int16_t word_1999B8;
// 1999C0: using guessed type int16_t word_1999C0;
// 1999C2: using guessed type int16_t word_1999C2;
// 1999C4: using guessed type int16_t word_1999C4;
// 1999C6: using guessed type int16_t word_1999C6;
// 1999C8: using guessed type int16_t word_1999C8;
// 1999CA: using guessed type int16_t word_1999CA;
// 1999DC: using guessed type int16_t word_1999DC;
// 1999DE: using guessed type int16_t word_1999DE;
// 1999FC: using guessed type int16_t word_1999FC;
// 199A06: using guessed type int16_t word_199A06;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A0A: using guessed type int16_t mapMaxY_199A0A;
// 199A0C: using guessed type int16_t mapMaxX_199A0C;
// 199A0E: using guessed type int16_t word_199A0E;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BB8: using guessed type int16_t word_199BB8;
// 199BE3: using guessed type char byte_199BE3;
// 199BF1: using guessed type char byte_199BF1;
// 199EC7: using guessed type int16_t word_199EC7;
// 199ECB: using guessed type int16_t word_199ECB;
// 199EFE: using guessed type char byte_199EFE;
// 199F0C: using guessed type char byte_199F0C;
// 199F19: using guessed type char lastScreen_199F19;
// 199F1D: using guessed type char byte_199F1D;
// 199F1F: using guessed type char byte_199F1F;
// 199F21: using guessed type char byte_199F21;
// 199F28: using guessed type char byte_199F28;
// 199F2C: using guessed type char byte_199F2C;
// 199F2D: using guessed type char byte_199F2D;
// 199F33: using guessed type char byte_199F33;
// 199F37: using guessed type char byte_199F37;
// 199F38: using guessed type char byte_199F38;
// 199F39: using guessed type char byte_199F39;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C150: using guessed type int dword_19C150;
// 19C154: using guessed type int16_t word_19C154;
// 19C158: using guessed type int16_t word_19C158;
// 19C15A: using guessed type int16_t word_19C15A;
// 19C15C: using guessed type int16_t word_19C15C;
// 19C15E: using guessed type int16_t word_19C15E;
// 19C160: using guessed type int16_t word_19C160;
// 19C162: using guessed type int16_t word_19C162;
// 19C164: using guessed type int16_t word_19C164;
// 19C166: using guessed type int16_t word_19C166;
// 19C168: using guessed type int16_t word_19C168;
// 19C170: using guessed type int16_t word_19C170;
// 19C172: using guessed type int16_t word_19C172;
// 19C176: using guessed type int16_t word_19C176;
// 19C178: using guessed type int16_t word_19C178;
// 19C17A: using guessed type int16_t word_19C17A;
// 19C17C: using guessed type int16_t word_19C17C;
// 19C17E: using guessed type int16_t word_19C17E;
// 19C180: using guessed type int16_t word_19C180;
// 19C182: using guessed type int16_t word_19C182;
// 19C184: using guessed type int16_t word_19C184;
// 19C188: using guessed type int16_t word_19C188;
// 19C18A: using guessed type int16_t word_19C18A;
// 19C18E: using guessed type char byte_19C18E;
// 19C18F: using guessed type char byte_19C18F;
// 19C195: using guessed type char byte_19C195;
// 19C197: using guessed type char byte_19C197;
// 19C198: using guessed type char byte_19C198;
// 19C19A: using guessed type char byte_19C19A;
// 19C19B: using guessed type char byte_19C19B;
// 19C19C: using guessed type char byte_19C19C;
// 19C19D: using guessed type char byte_19C19D;
// 19C19E: using guessed type char byte_19C19E;
// 19C19F: using guessed type char byte_19C19F;
// 19C1A0: using guessed type char byte_19C1A0;
// 19C1A2: using guessed type char byte_19C1A2;
// 19D32C: using guessed type char byte_19D32C;
// 1ACE74: using guessed type char cheatUsed_1ACE74;


//----- (00087644) --------------------------------------------------------
void sub_87644(int a1, int a2, int16_t *a3)
{
  int v4 = 0; // eax

  sub_124B65();
  ShowTitledMessage_A5EB2(a1, a2);
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  byte_199F28 = 1;
  if ( currentScreen_199A08 )
    LOWORD(v4) = DrawMainScreen_84E9D();
  else
    DrawMainScreenView_84555(a3);
  TogglePagesWithAudio_1077D(0, 0, 639, a3);
  sub_124C08();
}
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F28: using guessed type char byte_199F28;


//----- (00087698) --------------------------------------------------------
void sub_87698(int a1, int a2, int16_t *a3)
{
  int v4 = 0; // eax

  sub_124B65();
  ShowTitledMessage_A5EB2(a1, a2);
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  LOWORD(v4) = DrawMainScreen_84E9D();
  TogglePagesWithAudio_1077D(0, 0, 639, a3);
  sub_124C08();
  byte_199F28 = 1;
}
// 199F28: using guessed type char byte_199F28;


//----- (000876DB) --------------------------------------------------------
void sub_876DB()
{
  int v0 = 0; // eax

  byte_199BE3 = 0;
  LOWORD(v0) = word_1999C6;
  do
  {
    if ( (int16_t)v0 == -1 )
      LOWORD(v0) = 0;
    else
      v0 = ((int16_t)v0 + 1) % numStars_19999A;
  }
  while ( stars_19306C[(int16_t)v0].spectralClass >= 6u );
  sub_83669(v0);
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999C6: using guessed type int16_t word_1999C6;
// 199BE3: using guessed type char byte_199BE3;


//----- (00087720) --------------------------------------------------------
void sub_87720()
{
  int16_t v0; // ax

  byte_199BE3 = 0;
  v0 = word_1999C6;
  do
  {
    if ( v0 != -1 && --v0 >= 0 )
      continue;
    v0 = numStars_19999A - 1;
  }
  while ( stars_19306C[v0].spectralClass >= 6u );
  sub_83669(v0);
}
// 87720: could not find valid save-restore pair for esi
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;
// 1999C6: using guessed type int16_t word_1999C6;
// 199BE3: using guessed type char byte_199BE3;


//----- (00087768) --------------------------------------------------------
int sub_87768( int a1, int a2, int a3, int a4)
{
  int v5; // edi
  int16_t v6; // dx
  int v7; // eax
  int v8; // eax
  int16_t v9; // di
  int16_t v10; // bx
  int16_t v11; // si
  int16_t v12; // ax
  int result; // eax
  uint8_t v14; // cl
  int v15; // eax
  int16_t v16; // dx
  uint8_t v17; // bl
  int16_t v18; // dx
  int16_t v19; // dx
  int v20; // ecx
  int v21; // eax
  int16_t v22; // bx
  int16_t v23; // cx
  int v24; // esi
  int v25; // edx
  int16_t v26; // di
  int16_t v27; // ax
  _BYTE v28[8]; // [esp+0h] [ebp-40h] BYREF
  _DWORD v29[2]; // [esp+8h] [ebp-38h]
  int v30; // [esp+10h] [ebp-30h]
  int v31; // [esp+14h] [ebp-2Ch]
  int v32; // [esp+18h] [ebp-28h]
  int v33; // [esp+1Ch] [ebp-24h]
  int v34; // [esp+20h] [ebp-20h]
  int v35; // [esp+24h] [ebp-1Ch]
  int v36; // [esp+28h] [ebp-18h]
  int16_t v37; // [esp+2Ch] [ebp-14h] BYREF
  int v38; // [esp+30h] [ebp-10h] BYREF
  char v39; // [esp+34h] [ebp-Ch]
  uint8_t v40; // [esp+38h] [ebp-8h]
  uint8_t v41; // [esp+3Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v39 = a2;
  v31 = a3;
  v5 = a1;
  GetMapZoomIndex_79917();
  v30 = 113 * v5;
  v6 = stars_19306C[v5].size;
  v7 = (int16_t)(v6 + GetMapZoomIndex_79917());
  LOWORD(v7) = word_1931AC[v7];
  v36 = v7;
  v34 = v7;
  GetStarMapPosition_85B93(v5, &v38, &v37);
  v30 = stars_19306C[v5].size;
  v8 = v37 + (int16_t)v36 / 2 - v30;
  v9 = v38 + 1;
  v10 = v8;
  if ( v39 )
  {
    v11 = v8;
    v12 = GetStringWidth_12066F(v31);
    return FlicDraw_12A478(v9 - v12 / 2, v11, a4);
  }
  else
  {
    v14 = sub_7A440();
    GetFontCurrentColors_8F625((int)v28);
    SetFontEffectColors_120DED(2, 1);
    SetFontStyleOutline_120D79(v14, (int)v28);
    SetFontCharSpacing_120E8C(1);
    v33 = GetStringWidth_12066F(v31);
    v15 = v9 - (int16_t)v33 / 2;
    if ( mapScale_199992 == mapScaleMax_1999A0 && (int16_t)v15 < 22 )
    {
      v16 = v10;
      v17 = v31;
      Print_1212B3(22, v16, v31);
    }
    else if ( mapScale_199992 == mapScaleMax_1999A0 && (int16_t)v15 + (int16_t)v33 > 527 )
    {
      v18 = v10;
      v17 = v31;
      PrintRight_1210B7(527, v18, v31);
    }
    else
    {
      v19 = v10;
      v17 = v31;
      PrintCentered_1210FD(v9, v19, v31);
    }
    v20 = 113 * a1;
    result = ((uint8_t*)stars_19306C) + v20 + currentPlayer_19999C;
    if ( (unsigned int)*(char *)(result + 103) < 8 )
    {
      LOWORD(result) = *(char *)(result + 103);
      v32 = result;
      v29[0] = 746093440;
      v29[1] = dword_81C88[1];
      SetMapLabelFont_7A00A(0, 0, v17);
      SetFontCharSpacing_120E8C(1);
      v21 = GetStringWidth_12066F(v31);
      v22 = v21;
      v35 = v21;
      v41 = players_197F98[(int16_t)v32].color;
      v40 = *((_BYTE *)v29 + v41);
      v23 = *(uint8_t *)(v20 + ((uint8_t*)stars_19306C) + 19);
      v24 = (int16_t)v38 - (int16_t)v21 / 2;
      v25 = (int16_t)v34 / 2 + v37;
      v26 = v25 - v23 + GetFontHeight_122259();
      result = DrawLine_134D2D((int16_t)v24, v26, (int16_t)(v24 + v22), v26, v40);
      if ( mapScale_199992 < 30 )
      {
        v27 = v40 + 1;
        if ( v41 == 3 || v41 == 5 )
          v27 = v40 - 3;
        return DrawLine_134D2D((int16_t)v24, (int16_t)(v26 + 1), (int16_t)(v24 + v35), (int16_t)(v26 + 1), v27);
      }
    }
  }
  return result;
}
// 81C88: using guessed type int dword_81C88[4];
// 19306C: using guessed type int stars_19306C;
// 1931AC: using guessed type int16_t word_1931AC[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199992: using guessed type int16_t mapScale_199992;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;


//----- (000879BC) --------------------------------------------------------
void DrawSelectedStarLabel_879BC(int a1, int a2, unsigned int a3)
{
  int v3; // edx
  int16_t v4; // cx
  int v5; // eax
  int16_t *v6; // eax
  int16_t i; // cx
  int16_t j; // cx
  _BYTE v9[80]; // [esp+0h] [ebp-58h] BYREF
  _BYTE v10[8]; // [esp+50h] [ebp-8h] BYREF

  v3 = 113 * selectedStar_199960;
  v4 = *(char *)(v3 + ((uint8_t*)stars_19306C) + 20);
  v5 = *(char *)(v3 + ((uint8_t*)stars_19306C) + 20);
  if ( v5 <= -1 || v4 >= 8 )
  {
    if ( *(char *)(v3 + ((uint8_t*)stars_19306C) + 20) == -1 )
    {
      for ( i = 0; i < 8; ++i )
      {
        if ( i / 2 )
          v10[i] = 12;
        else
          v10[i] = 8;
      }
      sprintf(v9, "%s", 113 * selectedStar_199960 + ((uint8_t*)stars_19306C));
    }
    else if ( *(char *)(v3 + ((uint8_t*)stars_19306C) + 20) == -2 )
    {
      for ( j = 0; j < 8; ++j )
      {
        if ( j / 2 )
          v10[j] = 31;
        else
          v10[j] = 20;
      }
      sprintf(v9, "%s (contested)", ((uint8_t*)stars_19306C) + 113 * selectedStar_199960);
    }
  }
  else
  {
    SetMapLabelFont_7A00A(v5, 0, a3);
    v6 = GetPlayerNameStr_78477(v4);
    sprintf(v9, "%s (%s)", (char *)(((uint8_t*)stars_19306C) + 113 * selectedStar_199960), (char *)v6);
  }
  SetFontStyle_120BB5(2, (int)v10);
  /* wave 184: 87AF4 jmp 854B5 - si/di = word_193000 + word_193010 / word_193002 + word_193012 */
  Print_1212B3((int16_t)(word_192FDC[18] + word_192FDC[26] + 15),
             (int16_t)(word_192FFC + (int16_t)(word_192FDC[19] + word_192FDC[27]) - 25), (int)v9);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192FFC: using guessed type int16_t word_192FFC;
// 19306C: using guessed type int stars_19306C;
// 199960: using guessed type int16_t selectedStar_199960;


//----- (00087AF9) --------------------------------------------------------
void sub_87AF9( int a1)
{
  char v2[32]; // [esp+0h] [ebp-2Ch] BYREF
  int16_t *v3; // [esp+20h] [ebp-Ch] BYREF
  int16_t v4; // [esp+24h] [ebp-8h] BYREF
  char v5[4]; // [esp+28h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 0;
  SaveWindowAndClipping_8FD71(&v4);
  SetWindow_128AB6(22, 22, 527, 421);
  EnableClipping_12B634();
  sub_85C8A(a1, 1, v5, v2, &v3);
  if ( v2[0] )
  {
    if ( v5[0] )
    {
      sub_8FF08(0, 0, 0, 0, 1, byte_182146, v3);
      byte_182146 += byte_182145;
      if ( !byte_182146 || byte_182146 == 3 )
        byte_182145 = -byte_182145;
    }
    sub_87768(a1, v5[0], (int)v2, (int)v3);
  }
  RestoreWindowAndClipping_8FD56(v4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x8373B je epilog funkce */
}
// 182145: using guessed type char byte_182145;
// 182146: using guessed type char byte_182146;


//----- (00087BAE) --------------------------------------------------------
void sub_87BAE()
{
  uint8_t v0; // bl
  int16_t v1; // ax
  int v2; // esi
  int v3; // ecx
  int16_t v4; // ax
  int v5; // ecx
  int16_t v6; // ax
  char *v7; // eax
  int16_t v8; // di
  int16_t v9; // si
  int16_t v10; // dx
  int16_t *v11; // eax
  int v12; // edx
  int16_t v13; // ax
  char *v14; // eax
  int16_t v15; // dx
  int16_t v16; // di
  int16_t v17; // ax
  int v18; // eax
  int16_t v19; // si
  char *v20; // eax
  int16_t v21; // di
  int v22 = 0; // eax
  char *v23; // eax
  int v24; // eax
  int v25; // ecx
  int16_t v26; // si
  int v27 = 0; // eax
  char *v28; // eax
  char *v29; // eax
  int v30; // eax
  char *v31; // eax
  int16_t v32; // di
  int16_t v33; // cx
  int v34; // eax
  char *v35; // eax
  int v36; // edx
  int16_t v37; // ax
  int16_t v38; // si
  int16_t v39; // bx
  int v40; // eax
  int16_t v41; // di
  int16_t v42; // cx
  uint16_t v43; // ax
  int16_t v44; // dx
  char *v45; // ebx
  int16_t v46; // ax
  int16_t v47; // ax
  int16_t v48; // si
  int v49; // eax
  int16_t v50; // ax
  uint16_t v51; // ax
  char *v52; // eax
  int16_t v53; // di
  int16_t v54; // di
  int16_t v55; // ax
  int v56; // ecx
  uint16_t v57; // ax
  char *v58; // eax
  int16_t v59; // ax
  int16_t v60; // di
  int16_t *v61; // eax
  int v62; // eax
  int16_t *v63; // [esp-8h] [ebp-DEh]
  int16_t *v64; // [esp-8h] [ebp-DEh]
  int v65; // [esp-8h] [ebp-DEh]
  int16_t v66; // [esp-4h] [ebp-DAh]
  int16_t v67; // [esp-4h] [ebp-DAh]
  int v68; // [esp-4h] [ebp-DAh]
  int v69; // [esp-4h] [ebp-DAh]
  int16_t *v70; // [esp-4h] [ebp-DAh]
  int16_t *v71; // [esp-4h] [ebp-DAh]
  int v72; // [esp-4h] [ebp-DAh]
  int v73; // [esp-4h] [ebp-DAh]
  int v74; // [esp-4h] [ebp-DAh]
  int v75; // [esp-4h] [ebp-DAh]
  char v76[80]; // [esp+0h] [ebp-D6h] BYREF
  _BYTE v77[80]; // [esp+50h] [ebp-86h] BYREF
  char v78[32]; // [esp+A0h] [ebp-36h] BYREF
  uint8_t v79a[8]; // [esp+C0h] [ebp-16h] BYREF - v79, v80.. of the frame: the colour table CopyColorRamp_8F6F8 fills
  char v81[8]; // [esp+C8h] [ebp-Eh] BYREF
  _BYTE v82[8]; // [esp+D0h] [ebp-6h] BYREF
  char v83[8]; // [esp+D8h] [ebp+2h] BYREF
  char v84[8]; // [esp+E0h] [ebp+Ah] BYREF
  int v85; // [esp+E8h] [ebp+12h]
  int v86; // [esp+ECh] [ebp+16h]
  int v87; // [esp+F0h] [ebp+1Ah]
  int v88; // [esp+F4h] [ebp+1Eh]
  int v89; // [esp+F8h] [ebp+22h]
  int v90; // [esp+FCh] [ebp+26h]
  int v91; // [esp+100h] [ebp+2Ah]
  int v92; // [esp+104h] [ebp+2Eh]
  int v93; // [esp+108h] [ebp+32h]
  int v94; // [esp+10Ch] [ebp+36h]
  int v95; // [esp+110h] [ebp+3Ah]
  int v96; // [esp+114h] [ebp+3Eh]
  int v97; // [esp+118h] [ebp+42h]
  int v98; // [esp+11Ch] [ebp+46h]
  int v99; // [esp+120h] [ebp+4Ah]
  int v100; // [esp+124h] [ebp+4Eh]
  int v101; // [esp+128h] [ebp+52h]
  int v102; // [esp+12Ch] [ebp+56h]
  int v103; // [esp+130h] [ebp+5Ah]
  int v104; // [esp+134h] [ebp+5Eh]
  int v105; // [esp+138h] [ebp+62h]
  int v106; // [esp+13Ch] [ebp+66h]
  int v107; // [esp+140h] [ebp+6Ah]
  int v108; // [esp+144h] [ebp+6Eh]
  int v109; // [esp+148h] [ebp+72h]
  int v110; // [esp+14Ch] [ebp+76h]
  int v111; // [esp+150h] [ebp+7Ah]
  uint8_t v112; // [esp+154h] [ebp+7Eh]

  v112 = 23;
  v104 = 549;
  v110 = 28;
  v100 = 62;
  v99 = 548;
  v105 = 97;
  v96 = 181;
  v93 = 255;
  v97 = 330;
  v98 = 403;
  v102 = 67;
  v101 = 2;
  v103 = 2;
  v0 = 46;
  if ( language_199CAE == 1 || language_199CAE == 2 )
    v0 = 44;
  SetFontStyle_120BB5(0, (int)v79a);
  GetFontHeight_122259();
  sprintf(v76, "%d%c%d", stardate_192FD8 / 10, v0, stardate_192FD8 % 10);
  FitFontToWidth_8FDA1((int)v76, (int)v82, v101, v103, -1, v102, 1);
  v1 = GetFontStyle_8F64C();
  v86 = v1;
  qmemcpy(v82, BuildColorRamp_8E5C5(v1, 14, 23), sizeof(v82));
  SetFontEffectColors_120DED(2, 1);
  SetFontStyleOutline_120D79(v86, (int)v82);
  PrintCentered_1210FD(v104 + (int16_t)v100 / 2, v110 + 1, (int)v76);
  if ( Hook150_1E4D9E() )   /* 1.50 87CEC */
  {
    CopyColorRamp_8F6F8(3u, 73, 76, (char *)v79a);
    SetFontStyle_120BB5(3, (int)v79a);
    sub_8F7DF(5 * (uint8_t)byte_199F07 / 9);
    strcpy(v78, GetHString_7A990(0xE0u));
    v2 = (int16_t)(526 - GetStringWidth_12066F((int)v78));
    DrawLine_134D2D(v2, 21, 526, 21, v79a[0]);
    DrawLine_134D2D(v2, 22, 526, 22, v79a[1]);
    PrintRight_1210B7(526, 24, (int)v78);
    v66 = v79a[1];
    v3 = (int16_t)(GetFontHeight_122259() + 25);
    v4 = GetFontHeight_122259();
    DrawLine_134D2D(v2, (int16_t)(v4 + 25), 526, v3, v66);
    v67 = v79a[0];
    v5 = (int16_t)(GetFontHeight_122259() + 26);
    v6 = GetFontHeight_122259();
    DrawLine_134D2D(v2, (int16_t)(v6 + 26), 526, v5, v67);
  }
  GetFontHeight_122259();
  sub_7ABA6((int)v84);
  v63 = sub_8E6DE(players_197F98[currentPlayer_19999C].surplusBc);   /* vlna 89e: asm +0B2h */
  if ( players_197F98[currentPlayer_19999C].surplusBc < 0 )
    v7 = (char *)&unk_179716;
  else
    v7 = asc_179714;
  v8 = v103;
  sprintf(v76, "%s%s %s", v7, (char *)v63, v84);
  v9 = v101;
  v91 = (int16_t)v102;
  FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v8, 4, v102, 1);
  v10 = GetFontStyle_8F64C();
  GetFontCharSpacing_8F645();
  v86 = v10;
  CopyColorRamp_8F6F8(v10, 75, 77, (char *)v79a);
  CopyColorRamp_8F6F8(v86, 14, v112, v81);
  v92 = v105;
  v11 = sub_8E6DE(players_197F98[currentPlayer_19999C].bc);   /* vlna 89e: asm +32h, cely dword */
  sprintf(v76, "%s %s", (char *)v11, v84);
  v95 = v105 - 1;
  if ( players_197F98[currentPlayer_19999C].bc >= 0 )
  {
    FitFontToWidth_8FDA1((int)v76, (int)v81, v9, v8, 4, v91, 1);
    v12 = 1;
    v13 = 2;
  }
  else
  {
    FitFontToWidth_8FDA1((int)v76, (int)v79a, v9, v8, 4, v91, 1);
    sub_88B0A(75, 77);
    v12 = 73;
    sub_8F7DF(4 * (uint8_t)byte_199F07 / 7);
    v13 = 73;
  }
  SetFontEffectColors_120DED(v13, v12);
  PrintCentered_1210FD(v99 + (int16_t)v100 / 2, v95, (int)v76);
  v64 = sub_8E6DE(players_197F98[currentPlayer_19999C].surplusBc);   /* vlna 89e: asm +0B2h */
  if ( players_197F98[currentPlayer_19999C].surplusBc < 0 )
    v14 = (char *)&unk_179716;
  else
    v14 = asc_179714;
  sprintf(v76, "%s%s %s", v14, (char *)v64, v84);
  FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 1);
  v15 = GetFontStyle_8F64C();
  v16 = GetFontCharSpacing_8F645();
  CopyColorRamp_8F6F8(v15, 75, 77, (char *)v79a);
  CopyColorRamp_8F6F8(v15, 14, v112, v81);
  if ( players_197F98[currentPlayer_19999C].surplusBc >= 0 )
  {
    SetFontStyleOutline_120D79(v15, (int)v81);
    SetFontEffectColors_120DED(2, 1);
    SetFontCharSpacing_120E8C(v16);
  }
  else
  {
    SetFontEffectColors_120DED(73, 73);
    SetFontStyleOutline_120D79(v15, (int)v79a);
    SetFontCharSpacing_120E8C(v16);
    sub_8F7DF(4 * (uint8_t)byte_199F07 / 7);
  }
  v17 = GetFontHeight_122259();
  PrintCentered_1210FD(v99 + (int16_t)v100 / 2, v92 + v17 - 1, (int)v76);
  v18 = 3753 * currentPlayer_19999C;
  v19 = *(_WORD *)((uint8_t*)players_197F98 + v18 + 58) - *(_WORD *)((uint8_t*)players_197F98 + v18 + 60);
  v68 = *(int16_t *)((uint8_t*)players_197F98 + v18 + 58);
  if ( v19 < 0 )
    v20 = (char *)&unk_179716;
  else
    v20 = asc_179714;
  sprintf(v76, "%s%d (%d)", v20, v19, v68);
  FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 0);
  v21 = HIWORD(fontIndex_1B61E4);
  LOWORD(v22) = GetFontCharSpacing_8F645();
  v111 = v22;
  v86 = v21;
  CopyColorRamp_8F6F8(v21, 75, 77, (char *)v79a);
  CopyColorRamp_8F6F8(v86, 14, v112, v81);
  if ( v19 < 0 )
    v23 = (char *)&unk_179716;
  else
    v23 = asc_179714;
  sprintf(v76, "%s%d", v23, v19);
  v24 = GetStringWidth_12066F((int)v76);
  v69 = (int16_t)players_197F98[currentPlayer_19999C].commandPoints;
  v25 = v24 + 4;
  v108 = v96;
  sprintf(v77, "(%d)", v69);
  v106 = GetStringWidth_12066F((int)v77) + v25;
  if ( v19 >= 0 )
  {
    SetFontStyleOutline_120D79(v21, (int)v81);
    SetFontEffectColors_120DED(2, 1);
    SetFontCharSpacing_120E8C(v111);
  }
  else
  {
    SetFontStyleOutline_120D79(v21, (int)v79a);
    SetFontEffectColors_120DED(73, 73);
    SetFontCharSpacing_120E8C(v111);
    sub_8F7DF(4 * (uint8_t)byte_199F07 / 7);
  }
  v26 = v108;
  v86 = (int16_t)v100 / 2 + (int16_t)v99 + 2 - (int16_t)v106 / 2;
  Print_1212B3((int16_t)v100 / 2 + v99 + 2 - (int16_t)v106 / 2, v108, (int)v76);
  SetFontStyle_120BB5(v21, (int)v81);
  SetFontCharSpacing_120E8C(v111);
  Print_1212B3(v86 + v25, v26, (int)v77);
  LOWORD(v27) = GetFontHeight_122259();
  v109 = v27;
  if ( players_197F98[currentPlayer_19999C].surplusFood >= 0 )
  {
    v71 = sub_8E6DE(players_197F98[currentPlayer_19999C].surplusFood);   /* vlna 89e: asm +0B0h */
    if ( players_197F98[currentPlayer_19999C].surplusFood < 0 )
      v29 = (char *)&unk_179716;
    else
      v29 = asc_179714;
    sprintf(v76, "%s%s", v29, (char *)v71);
    FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 1);
    sub_88B0A(14, v112);
    SetFontEffectColors_120DED(2, 1);
  }
  else
  {
    v70 = sub_8E6DE(players_197F98[currentPlayer_19999C].surplusFood);   /* vlna 89e: asm +0B0h */
    if ( players_197F98[currentPlayer_19999C].surplusFood < 0 )
      v28 = (char *)&unk_179716;
    else
      v28 = asc_179714;
    sprintf(v76, "%s%s", v28, (char *)v70);
    FitFontToWidth_8FDA1((int)v76, (int)v79a, v101, v103, 4, v102, 1);
    sub_88B0A(75, 77);
    SetFontEffectColors_120DED(73, 73);
    sub_8F7DF(4 * (uint8_t)byte_199F07 / 7);
  }
  PrintCentered_1210FD(v99 + (int16_t)v100 / 2, v93, (int)v76);
  v30 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
  v72 = *(int16_t *)(v30 + 54);
  v65 = *(int16_t *)(v30 + 56);
  if ( *(int16_t *)(v30 + 56) < 0 )
    v31 = (char *)&unk_179716;
  else
    v31 = asc_179714;
  sprintf(v76, "%s%d (%d)", v31, v65, v72);
  FitFontToWidth_8FDA1((int)v76, (int)v79a, v101, v103, 4, v102, 1);
  v32 = GetFontStyle_8F64C();
  CopyColorRamp_8F6F8(v32, 75, 77, (char *)v79a);
  CopyColorRamp_8F6F8(v32, 14, v112, v81);
  v33 = GetFontCharSpacing_8F645();
  v107 = GetStringWidth_12066F((int)v76) + 4;
  v34 = (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C;
  v73 = *(int16_t *)(v34 + 56);
  if ( *(int16_t *)(v34 + 56) < 0 )
    v35 = (char *)&unk_179716;
  else
    v35 = asc_179714;
  sprintf(v76, "%s%d", v35, v73);
  if ( players_197F98[currentPlayer_19999C].surplusFreighters >= 0 )
  {
    SetFontStyleOutline_120D79(v32, (int)v81);
    v36 = 1;
    SetFontCharSpacing_120E8C(v33);
    v37 = 2;
  }
  else
  {
    SetFontStyleOutline_120D79(v32, (int)v79a);
    SetFontCharSpacing_120E8C(v33);
    v36 = 73;
    sub_8F7DF(4 * (uint8_t)byte_199F07 / 7);
    v37 = 73;
  }
  SetFontEffectColors_120DED(v37, v36);
  v90 = (int16_t)v99;
  v85 = (int16_t)v100 / 2;
  v38 = v97;
  v87 = v85 + (int16_t)v99 + 2 - (int16_t)v107 / 2;
  Print_1212B3(v85 + v99 + 2 - (int16_t)v107 / 2, v97, (int)v76);
  SetFontEffectColors_120DED(2, 1);
  v39 = GetStringWidth_12066F((int)v76);
  v86 = 3753 * currentPlayer_19999C;
  sprintf(v76, "(%d)", *(int16_t *)(v86 + (uint8_t*)players_197F98 + 54));
  SetFontStyleOutline_120D79(v32, (int)v81);
  SetFontCharSpacing_120E8C(v33);
  Print_1212B3(v87 + v39 + 2, v38, (int)v76);
  sub_8A7FC((int)v83);
  v40 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
  v41 = v85 + v90;
  if ( *(_BYTE *)(v40 + 48) )
  {
    SetFontEffectColors_120DED(2, 1);
    v42 = v41;
    SetFontStyleOutline_120D79(0, (int)v81);
    v43 = 387;
  }
  else
  {
    if ( *(_BYTE *)(v40 + 801) )
    {
      v47 = sub_E1F24(v40);
      v48 = v47;
      if ( v47 <= 0 )
      {
        if ( v47 >= 0 )
        {
          v62 = sub_E1EF4((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C);
          v94 = v98 - 12;
          sprintf(v76, "%d%%", v62);
          v86 = (int16_t)v102;
          v87 = (int16_t)v103;
          v88 = (int16_t)v101;
          FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 1);
          v89 = v112;
          sub_88B0A(14, v112);
          SetFontEffectColors_120DED(2, 1);
          PrintCentered_1210FD(v41, v94, (int)v76);
          v94 += v109;
          sprintf(v76, "%d %s", players_197F98[currentPlayer_19999C].researchProduced, v83);
          FitFontToWidth_8FDA1((int)v76, (int)v81, v88, v87, 4, v86, 1);
          sub_88B0A(14, v89);
          v45 = v76;
          SetFontEffectColors_120DED(2, 1);
          v44 = v94;
        }
        else
        {
          sprintf(v76, "0 %s", v83);
          FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 1);
          sub_88B0A(14, v112);
          v45 = v76;
          SetFontEffectColors_120DED(2, 1);
          v44 = v98;
        }
        v46 = v41;
      }
      else
      {
        v49 = sub_E1EF4((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C);
        if ( v49 > 0 )
        {
          sprintf(v76, "%d%%", v49);
          FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 1);
          sub_88B0A(14, v112);
          SetFontEffectColors_120DED(2, 1);
          v50 = GetFontHeight_122259();
          PrintCentered_1210FD(v41, v98 - 2 * v50, (int)v76);
        }
        if ( v48 == 1 )
        {
          v74 = 1;
          v51 = 225;
        }
        else
        {
          v74 = v48;
          v51 = 226;
        }
        v52 = GetHString_7A990(v51);
        sprintf(v76, v52, v74);
        sprintf(v77, "@%s", v76);
        FitFontToWidth_8FDA1((int)v77, (int)v81, v101, v103, 4, v102, 1);
        v53 = v98;
        sub_88B0A(14, v112);
        v54 = v53 - GetFontHeight_122259();
        SetFontEffectColors_120DED(2, 1);
        GetStringWidth_12066F((int)v76);
        v55 = GetStringWidth_12066F((int)v76);
        v56 = (int16_t)v99 + ((int16_t)v100 - v55) / 2;
        Print_1212B3(v99 + ((int16_t)v100 - v55) / 2, v54 + 3, (int)asc_1797AD);
        if ( v48 == 1 )
        {
          v75 = 1;
          v57 = 225;
        }
        else
        {
          v75 = v48;
          v57 = 226;
        }
        v58 = GetHString_7A990(v57);
        sprintf(v76, v58, v75);
        v59 = GetStringWidth_12066F((int)asc_1797AD);
        Print_1212B3(v56 + v59, v54, (int)v76);
        v60 = GetFontHeight_122259() + v54;
        v61 = sub_8E6DE(players_197F98[currentPlayer_19999C].researchProduced);   /* vlna 89e: asm +0ACh */
        sprintf(v76, "%s %s", (char *)v61, v83);
        FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 1);
        sub_88B0A(14, v112);
        SetFontEffectColors_120DED(2, 1);
        v45 = v76;
        v46 = v99 + (int16_t)v100 / 2;
        v44 = v60;
      }
LABEL_64:
      PrintCentered_1210FD(v46, v44, (int)v45);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x87638 je epilog funkce */
    }
    SetFontEffectColors_120DED(2, 1);
    FitFontToWidth_8FDA1((int)v76, (int)v81, v101, v103, 4, v102, 1);
    sub_88B0A(14, v112);
    v42 = v41;
    v43 = 392;
  }
  v44 = v98;
  v45 = GetHString_7A990(v43);
  v46 = v42;
  goto LABEL_64;
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CAE: using guessed type char language_199CAE;
// 199F07: using guessed type char byte_199F07;
// 1B61E4: using guessed type int fontIndex_1B61E4;


//----- (00088B0A) --------------------------------------------------------
void sub_88B0A( int a1, int a2)
{
  int16_t v3; // cx
  int16_t v4; // di
  char v5[8]; // [esp+0h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = GetFontStyle_8F64C();
  v4 = GetFontCharSpacing_8F645();
  CopyColorRamp_8F6F8(v3, a1, a2, v5);
  SetFontEffectColors_120DED(2, 1);
  SetFontStyleOutline_120D79(v3, (int)v5);
  SetFontCharSpacing_120E8C(v4);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x82ABB je epilog funkce */
}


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
    if ( stars_19306C[v0].spectralClass != 6 )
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
      if ( a1 == word_190178[i] && stars_19306C[i].spectralClass != 6 )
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
          v33 = ((uint8_t*)stars_19306C) + 113 * (int16_t)hitPlanet_64A;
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
            stars_19306C[v43].ignoreCombatShips &= ~(1 << currentPlayer_19999C);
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
    if ( *(_BYTE *)(v0 + ((uint8_t*)stars_19306C) + 22) == 6 )
    {
      v2 = *((_WORD *)v13 + v1);
    }
    else
    {
      v3 = *(uint8_t *)(v0 + ((uint8_t*)stars_19306C) + 19);
      v2 = word_1931AC[(int16_t)(v3 + GetMapZoomIndex_79917())];
    }
    v4 = stars_19306C[(int16_t)v17].size;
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
      v6 = GetStringWidth_12066F(v5 + ((uint8_t*)stars_19306C));
      v18 = 1;
      sprintf(v11, "%s, len = %d", (char *)(((uint8_t*)stars_19306C) + v5), v6);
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
        *a5 = WordArrayIndexOf_C5AA7(*(_WORD *)(v21 + dword_193184), 113 * word_1999C6 + ((uint8_t*)stars_19306C) + 74, 5u);
        break;
      }
      if ( a2 == -*v9 )
      {
        v8 = -1;
        if ( planets_1930D4[*(int16_t *)(v21 + dword_193184)].type != 2 )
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
        *a4 = WordArrayIndexOf_C5AA7(*(_WORD *)(v21 + dword_193184), 113 * word_1999C6 + ((uint8_t*)stars_19306C) + 74, 5u);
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
        v13 = stars_19306C[word_1999C6].planetIndex[v30];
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
        v16 = stars_19306C[word_1999C6].planetIndex[k];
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
      if ( sub_7843D(currentPlayer_19999C, ((uint8_t*)ships_197F9C) + 129 * *(int16_t *)((char *)&shipList_1975D4 + v5)) )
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
  return sub_7843D(currentPlayer_19999C, 129 * a1 + ((uint8_t*)ships_197F9C));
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
  v5 = *(uint8_t *)(v11 + ((uint8_t*)stars_19306C) + 19);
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
  *v12 = v16 + (int16_t)v17 / 2 - *(uint8_t *)(v11 + ((uint8_t*)stars_19306C) + 19);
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
    *(_BYTE *)(((uint8_t*)stars_19306C) + v2 + 20) = v1;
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
    *(_BYTE *)(((uint8_t*)stars_19306C) + result + 20) = v1;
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
        if ( (((int)players_197F98[currentPlayer_19999C].unknown3702[0] >> v6) & 1) == 0 )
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
          players_197F98[currentPlayer_19999C].unknown3702[0] |= 1 << v6;
        }
      }
    }
    LOWORD(v6) = v6 + 1;
  }
  if ( !g_orion150 )   /* 1.50 8A6B5: nop */
    players_197F98[currentPlayer_19999C].unknown3702[1] = 0;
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
      if ( ships_197F9C[v5].design.type == 4 )
      {
        LOBYTE(v1) = 1;
        v9 = v5;
      }
    }
    if ( (_BYTE)v1 )
    {
      v9 = sub_E607F((int16_t)(intptr_t)v4, currentPlayer_19999C);   /* 8AA8E */
      i = ((uint8_t*)ships_197F9C);
      ships_197F9C[v9].status = 5;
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
        if ( (uint16_t)GetBit_1276F0(113 * v1 + ((uint8_t*)stars_19306C) + 31, word_199838) && !g_orion150 )   /* 1.50 8B06E: jmp */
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
      v3 = 129 * v8 + ((uint8_t*)ships_197F9C);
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
      v3 = ((uint8_t*)ships_197F9C);
      ships_197F9C[v11].status = 5;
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
        if ( (uint16_t)players_197F98[currentPlayer_19999C].surplusFreighters == 1 )
          v8 = 240;
        else
          v8 = 241;
        v18 = GetHString_7A990(v8);
        v17 = players_197F98[currentPlayer_19999C].surplusFreighters;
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
      v13 = (int16_t)players_197F98[currentPlayer_19999C].totalFreighters - v5;
      if ( v13 <= 0 )
        LOWORD(v13) = 0;
      v14 = v13;
      v15 = currentPlayer_19999C;
      v16 = (uint8_t*)players_197F98;
      players_197F98[currentPlayer_19999C].totalFreighters = v14;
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
    if ( stars_19306C[i].special == 8 )
    {
      v6 = -1;
      v1 = 0;
      v2 = 0;
      do
      {
        v3 = Random_1247A0(0x26u) - 1;
        if ( (_WORD)v3 == 65 || leaderTable_1930DC[(int16_t)v3].status != -1 )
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
        stars_19306C[i].special = 0;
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
      stars_19306C[i].planetIndex[v2] = -1;
    }
    while ( (int16_t)v1 < 5 );
  }
}
// 19306C: using guessed type int stars_19306C;
// 19999A: using guessed type int16_t numStars_19999A;


