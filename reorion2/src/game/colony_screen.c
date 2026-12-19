#include <stdarg.h>
#include "orion_common.h"

/* colony screen (0xB93D1 - 0xC0E1D) */

//----- (000B93D1) --------------------------------------------------------
int DrawColonyBuilt_B93D1()
{
  int v0; // eax
  int v1; // eax
  char *v2; // eax
  int16_t v3; // dx
  int result; // eax
  int16_t *v5; // [esp-4h] [ebp-1F8h]
  _BYTE v6[500]; // [esp+0h] [ebp-1F4h] BYREF

  SetPageOff_124D41();
  if ( redrawBackground_182ACA )
  {
    Fill_128C32(0, 0, 639, 479, 0);
    v0 = LoadColonyGraphic_BBA8E(1);
    FlicDraw_12A478(0, 0, v0);
    v1 = LoadColonyGraphic_BBA8E(0);
    FlicDraw_12A478(0, 0, v1);
    SetColonyFont_BB04E(4u);
    v5 = GetPlanetName_77B28(curColonyPlanet_19F7BC);
    v2 = (char *)GetEString_CDF5C(229);
    sprintf(v6, v2, v5);
    PrintCentered_1210FD(319, 10, (int)v6);
  }
  if ( redrawBackground_182ACA )
  {
    CopyOffToBack_124DEC();
    sub_124C08();
    redrawBackground_182ACA = 0;
  }
  FlicDraw_12A478(0, 0, dword_19F394);
  v3 = *(_WORD *)(dword_19F394 + 4);
  result = (int16_t)(*(_WORD *)(dword_19F394 + 6) - 1) - 1;
  if ( v3 >= result )
    result = DrawColonyBuiltInfo_B953E(curColonyPlanet_19F7BC);
  switch ( v3 )
  {
    case 1:
      result = PlaySoundEffect_147D7(58);
      dword_19F398 = result;
      break;
    case 2:
      result = PlaySoundEffect_147D7(58);
      dword_19F390 = result;
      break;
    case 57:
      sub_112C96(dword_19F398, 2);
      result = PlaySoundEffect_147D7(57);
      dword_19F38C = result;
      break;
    case 62:
      sub_112C96(dword_19F390, 2);
      result = PlaySoundEffect_147D7(57);
      dword_19F39C = result;
      break;
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19F38C: using guessed type int dword_19F38C;
// 19F390: using guessed type int dword_19F390;
// 19F394: using guessed type int dword_19F394;
// 19F398: using guessed type int dword_19F398;
// 19F39C: using guessed type int dword_19F39C;
// 19F7BC: using guessed type int curColonyPlanet_19F7BC;


//----- (000B953E) --------------------------------------------------------
int DrawColonyBuiltInfo_B953E( int a1)
{
  int v2; // edx
  char *v3; // eax
  char *v4; // eax
  _BYTE *v5; // eax
  int v6; // ecx
  int v7; // ecx
  int v8; // eax
  int v9; // eax
  char *v10; // eax
  int result; // eax
  int v12; // ecx
  int16_t v13; // ax
  char *v14; // eax
  char *v15; // eax
  char *v16; // eax
  char *v17; // [esp-Ch] [ebp+72h]
  int16_t *v18; // [esp-8h] [ebp+76h]
  // PORT (vlna 93): v19/v22/v23 jdou do sprintf jako `%s` - musi to byt
  // UKAZATELE, ne `int` (na x64 se do varargs slotu ulozi jen dolni pulka).
  char *v19; // [esp-8h] [ebp+76h]
  int16_t *v20; // [esp-4h] [ebp+7Ah]
  int v21; // [esp-4h] [ebp+7Ah]
  char *v22; // [esp-4h] [ebp+7Ah]
  char *v23; // [esp-4h] [ebp+7Ah]
  int v24; // [esp-4h] [ebp+7Ah]
  int v25; // [esp-4h] [ebp+7Ah]
  int v26; // [esp-4h] [ebp+7Ah]
  _BYTE v27[500]; // [esp+0h] [ebp+7Eh] BYREF
  int v28; // [esp+1F4h] [ebp+272h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  SetColonyFont_BB04E(4u);
  v2 = planets_1930D4[a1].colony;
  if ( v2 == -1 )
  {
    v20 = GetPlanetName_77B28(a1);
    v3 = (char *)GetEString_CDF5C(70);
    sprintf(v27, v3, v20);
  }
  else
  {
    v21 = (uint8_t*)players_197F98 + 3753 * (int8_t)colonies_192B18[v2].owner + 21;
    v18 = GetPlanetName_77B28(a1);
    v4 = (char *)GetEString_CDF5C(40);
    sprintf(v27, v4, v18, (char *)(intptr_t)v21);
  }
  Print_1212B3(20, 40, (int)v27);
  v5 = (_BYTE *)((uint8_t*)planets_1930D4 + 17 * a1);
  v6 = *(int16_t *)v5;
  if ( v6 == -1 )
  {
    if ( v5[4] != 3 )
    {
      v10 = (char *)GetEString_CDF5C(306);
      sprintf(v27, v10);
      return Print_1212B3(20, 60, (int)v27);
    }
    if ( language_199CAE == 4 )
    {
      v22 = dword_18F990[(uint8_t)v5[8]];
      v8 = (uint8_t)v5[5];
      goto LABEL_7;
    }
    v23 = dword_18F990[(uint8_t)v5[8]];
    v9 = (uint8_t)v5[5];
  }
  else
  {
    v7 = 361 * v6;
    if ( language_199CAE == 4 )
    {
      v8 = (uint8_t)v5[5];
      v22 = (char *)(intptr_t)dword_18F990[*(uint8_t *)(v7 + (uint8_t*)colonies_192B18 + 226)];
LABEL_7:
      sprintf(v27, "%s, %s", (char *)(intptr_t)dword_192BE0[v8], v22);
      goto LABEL_10;
    }
    v9 = (uint8_t)v5[5];
    v23 = (char *)(intptr_t)dword_18F990[*(uint8_t *)(v7 + (uint8_t*)colonies_192B18 + 226)];
  }
  v19 = (char *)(intptr_t)dword_192BE0[v9];
  v17 = (char *)GetEString_CDF5C(45);
  sprintf(v27, v17, v19, v23);
LABEL_10:
  PrintWrappedTextEx_103915(0, 20, 60, (int)v27, 619);   /* wave 182: 0xB96E6 (esi = 1) */
  v12 = 17 * a1;
  v13 = (int16_t)sub_E0B4F((int16_t *)(v12 + (uint8_t*)planets_1930D4), currentPlayer_19999C);   /* wave 182: 0xB96FF */
  v24 = v13;
  v14 = (char *)GetEString_CDF5C(31);
  sprintf(v27, v14, v24);
  v28 = 5;
  Print_1212B3(20, 80, (int)v27);
  v25 = dword_192BF4[*(uint8_t *)(v12 + (uint8_t*)planets_1930D4 + 10)];
  v15 = (char *)GetEString_CDF5C(374);
  sprintf(v27, v15, (char *)(intptr_t)v25);
  Print_1212B3(20, 20 * v28, (int)v27);
  Print_1212B3(20, 120, dword_192C74[*(uint8_t *)(v12 + (uint8_t*)planets_1930D4 + 6)]);
  result = v12 + (uint8_t*)planets_1930D4;
  if ( *(_BYTE *)(v12 + (uint8_t*)planets_1930D4 + 15) )
  {
    v26 = dword_18F9B8[*(char *)(result + 15)];
    v16 = (char *)GetEString_CDF5C(70);
    sprintf(v27, v16, (char *)(intptr_t)v26);
    return PrintWrappedTextEx_103915(0, 20, 140, (int)v27, 619);   /* wave 182: 0xB97F0 (esi = 5) */
  }
  return result;
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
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
// 199CAE: using guessed type char language_199CAE;


//----- (000B9802) --------------------------------------------------------
int ShowColonyBuilt_B9802(int a1, int a2, int16_t *a3)
{
  int v3; // eax
  int v4; // ebx
  int v5 = 0; // edx
  int v6; // eax
  int16_t v7; // bx
  int16_t v8; // dx
  int16_t v9; // ax
  int result; // eax
  int v11; // [esp+0h] [ebp-4h] BYREF

  v3 = SetColonyShadowFont_BAEFE();
  sub_BB954(v3, a1);
  DisableClipping_12B65C();
  curColonyStar_19F7B8 = word_199830;
  curColonyOrbit_19F7C8 = word_199832;
  byte_182ACE = 1;
  curColonyPlanet_19F7BC = GetStarPlanet_79C54(word_199830, word_199832);
  byte_182AC9 = 1;
  v4 = mainPool_192ED4;
  curColony_19F7A8 = planets_1930D4[curColonyPlanet_19F7BC].colony;
  dword_19F82C = curColonyStar_19F7B8;
  byte_182AC8 = 0;
  dword_19F394 = (int)LbxReloadNext_126B42((int)aColonyLbx, 6, mainPool_192ED4);
  nullsub_7(dword_19F394, 6);
  if ( sub_C5C85() )
  {
    FadeOut_C5BB9();
    a2 = 479;
    v4 = 639;
    Fill_128C32(0, 0, 639, 479, 0);
    LoadColonyPalette_BF55A();
  }
  if ( sub_C5C85() )
  {
    SetPaletteDarkness_132C80(100);
    ClearPaletteChanged_131922(0, 255);
  }
  ApplyPaletteChanges_131F7B();
  sub_BAE88();
  ClearFields_11C2F0();
  sub_B937B();
  redrawBackground_182ACA = 1;
  GetAutoFunction_107AF(&v11);
  AssignAutoFunction_1191CA((int)DrawColonyBuilt_B93D1, 1);
  DrawColonyBuilt_B93D1();
  FadeIn_C5C44();
  sub_124C08();
  HIWORD(v5) = HIWORD(colonies_192B18);
  if ( colonies_192B18[curColony_19F7A8].prisonerPolicy == 4 )
  {
    a2 = -1;
    v4 = -1;
    HIWORD(v5) = -1;
    if ( sub_BC972(curColony_19F7A8, -1, -1, -1, -1, 1) )
    {
      ConfirmAnnihilateConquered_CD969();
      UpdateColonyScreen_BB1A6(curColony_19F7A8, (int)a3);
    }
  }
  do
  {
    MarkTime_12C2A0();
    ClearFields_11C2F0();
    sub_B937B();
    DrawColonyBuilt_B93D1();
    LOWORD(v5) = *(_WORD *)(dword_19F394 + 4);
    v6 = TogglePagesWithAudio_1077D(dword_19F394, v5, v4, a3);
    v5 = GetInput_1171AB(v6, v5, v4, a2);
    GetHoverField_114177();
    ReleaseTime_12C2C6(1);
  }
  while ( !(_WORD)v5 );
  AbortColonistDrag_BB2CB((int)a3);
  ClearFields_11C2F0();
  DeactivateAutoFunction_119281();
  sub_112C96(dword_19F398, 10);
  sub_112C96(dword_19F390, 10);
  sub_112C96(dword_19F38C, 10);
  sub_112C96(dword_19F39C, 10);
  if ( (uint16_t)sub_BA8BF(planets_1930D4[colonies_192B18[curColony_19F7A8].planet].star) == 1
    && byte_199BE2 )
  {
    v7 = planets_1930D4[colonies_192B18[curColony_19F7A8].planet].star;
    v8 = sub_923C4();
    v9 = sub_923BE();
    EnterStarName_92281(v9, v8, v7, 1);
  }
  result = SetAutoFunction_107BA(&v11);
  byte_182ACE = 0;
  currentScreen_199A08 = 1;
  return result;
}
// BB9FD: using guessed type int nullsub_7(_DWORD, _DWORD);
// 182AC8: using guessed type char byte_182AC8;
// 182AC9: using guessed type char byte_182AC9;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACE: using guessed type char byte_182ACE;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199BE2: using guessed type char byte_199BE2;
// 19F38C: using guessed type int dword_19F38C;
// 19F390: using guessed type int dword_19F390;
// 19F394: using guessed type int dword_19F394;
// 19F398: using guessed type int dword_19F398;
// 19F39C: using guessed type int dword_19F39C;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7B8: using guessed type int curColonyStar_19F7B8;
// 19F7BC: using guessed type int curColonyPlanet_19F7BC;
// 19F7C8: using guessed type int curColonyOrbit_19F7C8;
// 19F82C: using guessed type int dword_19F82C;


//----- (000B9A8C) --------------------------------------------------------
void sub_B9A8C()
{
  int16_t v0; // ax
  int v1; // eax

  while ( 1 )
  {
    v0 = FindPickedColonist_B9AD7(word_182974);
    if ( v0 == -1 )
      break;
    v1 = 361 * word_182974 + (uint8_t*)colonies_192B18 + 4 * v0;
    if ( (*(_BYTE *)(v1 + 13) & 2) == 0 )
      *(_BYTE *)(v1 + 13) |= 2u;
  }
  word_182974 = -1;
  ResetMouseCursor_C0AF4();
}
// 182974: using guessed type int16_t word_182974;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B9AD7) --------------------------------------------------------
int FindPickedColonist_B9AD7( int a1)
{
  int result; // eax
  int v3; // edx

  for ( result = 0; ; ++result )
  {
    v3 = (uint8_t*)colonies_192B18 + 361 * a1;
    if ( (int16_t)result >= *(uint8_t *)(v3 + 10) )
      break;
    if ( (*(_BYTE *)(v3 + 4 * (int16_t)result + 13) & 2) == 0 )
      return result;
  }
  return -1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B9B0F) --------------------------------------------------------
int sub_B9B0F( int a1)
{
  int v2; // edx
  int16_t i; // ax
  int v4; // ebx

  v2 = 0;
  for ( i = 0; ; ++i )
  {
    v4 = (uint8_t*)colonies_192B18 + 361 * a1;
    if ( i >= *(uint8_t *)(v4 + 10) )
      break;
    if ( (*(_BYTE *)(v4 + 4 * i + 13) & 2) == 0 )
      ++v2;
  }
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B9B49) --------------------------------------------------------
void sub_B9B49(int a1, int a2)
{
  int v3; // ebx
  int16_t v4; // ax
  int v5; // esi
  int16_t i; // cx
  int v7; // ebx
  int16_t v8; // ax
  int v9; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( word_182974 != -1 && !redrawBackground_182ACA && (int16_t)FindPickedColonist_B9AD7(word_182974) != -1 && !sub_7A7F6() && byte_182976 != 1 )
  {
    sub_1172FC();
    sub_11E718();
    sub_1172D4();
    SetWindow_128AB6(0, 0, 639, 479);
    EnableClipping_12B634();
    v3 = LoadColonyGraphic_BBA8E(15);
    v4 = a1;
    v5 = a1 + 5;
    FlicDraw_12A478(v4, a2, v3);
    for ( i = 0; ; ++i )
    {
      v9 = (uint8_t*)colonies_192B18 + 361 * word_182974;
      if ( i >= *(uint8_t *)(v9 + 10) )
        break;
      if ( (*(_BYTE *)(4 * i + v9 + 13) & 2) == 0 )
      {
        v7 = GetColonistIcon_BB4A9(word_182974, i);
        v8 = v5;
        v5 += 20;
        FlicDraw_12A478(v8, a2 - 10, v7);
      }
    }
    DisableClipping_12B65C();
  }
}
// 182974: using guessed type int16_t word_182974;
// 182976: using guessed type char byte_182976;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B9C3D) --------------------------------------------------------
void PickUpColonists_B9C3D( int a1, int a2, int a3)
{
  int v4; // eax
  int v5; // edi
  int v6; // [esp+4h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( (colonies_192B18[a1].colonists[(int16_t)a2] & 0xF) == 9 )
  {
    v4 = GetEString_CDF5C(382);
    sub_C5B5F(v4);
    AbortColonistDrag_BB2CB(a3);
  }
  else
  {
    v5 = a2;
    word_182974 = a1;
    while ( 1 )
    {
      v6 = 361 * a1;
      if ( (int16_t)v5 >= *(uint8_t *)(v6 + (uint8_t*)colonies_192B18 + 10) )
        break;
      if ( sub_B9CE3(a1, a2, a1, v5) )
        *(_BYTE *)((uint8_t*)colonies_192B18 + v6 + 4 * (int16_t)v5 + 13) &= ~2u;
      ++v5;
    }
    UpdateColony_E2A70(a1, v5);
    CancelColonistPick_C0ABC();
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xB9C37 je epilog funkce */
}
// 182974: using guessed type int16_t word_182974;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B9CE3) --------------------------------------------------------
_BOOL1 sub_B9CE3( int a1, int a2, int a3, int a4)
{
  int v6; // edi
  int16_t v7; // bx
  int v8; // edx
  int v9; // eax
  _BOOL1 result; // al
  int v11; // [esp+Ch] [ebp-8h]
  int v12; // [esp+10h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v12 = 361 * a1;
  v11 = 361 * a3;
  v6 = 4 * a4;
  result = 0;
  if ( *(_DWORD *)(v6 + v11 + (uint8_t*)colonies_192B18 + 12) << 23 >> 30 == *(_DWORD *)(4 * a2 + v12 + (uint8_t*)colonies_192B18 + 12) << 23 >> 30 )
  {
    v7 = GetColonistKind_BCACF(a1, a2);
    if ( v7 == (uint16_t)GetColonistKind_BCACF(a3, a4) )
    {
      v8 = 4 * a2 + (uint8_t*)colonies_192B18 + v12;
      v9 = v6 + v11 + (uint8_t*)colonies_192B18;
      if ( (*(_DWORD *)(v8 + 12) & 0xF) == (*(_DWORD *)(v9 + 12) & 0xF)
        && *(_DWORD *)(v8 + 12) << 21 >> 31 == *(_DWORD *)(v9 + 12) << 21 >> 31 )
      {
        return 1;
      }
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000B9DA2) --------------------------------------------------------
int64_t sub_B9DA2( int a1, int a2, int a3)
{
  uint32_t v3; // [eax+0Ch] colonist record
  int v4; // BB147 (race / work)
  int v5; // BB121
  int v6; // BAE1A (owner race name)
  int v7; // BB0F0 (job)

  /* wave 182: rewritten from the asm - four strings go to sprintf, the
     order depends on language_199CAE (language, 4 = other word order) */
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  v3 = colonies_192B18[a1].colonists[a2];
  if ( language_199CAE == 4 )
  {
    v4 = sub_BB147((int16_t)GetColonistKind_BCACF(a1, a2));
    v5 = sub_BB121((uint8_t)((v3 << 21) >> 31));
    v6 = sub_BAE1A(a1, a2);
    v7 = GetJobName_BB0F0((int16_t)((v3 << 23) >> 30));
    return sprintf((char *)(intptr_t)a3, (char *)(intptr_t)GetEString_CDF5C(76), (char *)(intptr_t)v7,
                   (char *)(intptr_t)v6, (char *)(intptr_t)v5, (char *)(intptr_t)v4);
  }
  v7 = GetJobName_BB0F0((int16_t)((v3 << 23) >> 30));
  v4 = sub_BB147((int16_t)GetColonistKind_BCACF(a1, a2));
  v6 = sub_BAE1A(a1, a2);
  v5 = sub_BB121((uint8_t)((v3 << 21) >> 31));
  return sprintf((char *)(intptr_t)a3, (char *)(intptr_t)GetEString_CDF5C(76), (char *)(intptr_t)v5,
                 (char *)(intptr_t)v6, (char *)(intptr_t)v4, (char *)(intptr_t)v7);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199CAE: using guessed type char language_199CAE;


//----- (000B9E94) --------------------------------------------------------
char MovePickedColonists_B9E94( int a1, int a2)
{
  int v1; // edi
  int v2; // eax
  int16_t v3; // ax
  int16_t v4; // dx
  int16_t v5; // si
  char *v6; // eax
  int16_t v7; // ax
  char *v8; // eax
  char *v9; // eax
  int16_t v10; // ax
  char *v11; // eax
  char *v12; // eax
  char v13; // al
  int v14; // ebx
  int16_t v15; // dx
  int v16; // eax
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // eax
  int v25; // eax
  int v26; // eax
  int v27; // eax
  int v28; // eax
  int16_t v29; // dx
  int v30; // eax
  int v31; // eax
  int v32; // eax
  int v33; // eax
  char v35; // [esp-14h] [ebp-402h]
  int v36; // [esp-Ch] [ebp-3FAh]
  int v37; // [esp-8h] [ebp-3F6h]
  int v38; // [esp-8h] [ebp-3F6h]
  int v39; // [esp-8h] [ebp-3F6h]
  int v40; // [esp-8h] [ebp-3F6h]
  int16_t v41; // [esp-8h] [ebp-3F6h]
  int16_t v42; // [esp-8h] [ebp-3F6h]
  int16_t v43; // [esp-8h] [ebp-3F6h]
  int16_t v44; // [esp-8h] [ebp-3F6h]
  int16_t v45; // [esp-8h] [ebp-3F6h]
  int16_t v46; // [esp-8h] [ebp-3F6h]
  int16_t v47; // [esp-8h] [ebp-3F6h]
  int16_t v48; // [esp-8h] [ebp-3F6h]
  int16_t v49; // [esp-8h] [ebp-3F6h]
  int v50; // [esp-4h] [ebp-3F2h]
  int v51; // [esp-4h] [ebp-3F2h]
  int v52; // [esp-4h] [ebp-3F2h]
  char v53; // [esp-4h] [ebp-3F2h]
  char v54; // [esp-4h] [ebp-3F2h]
  char v55; // [esp-4h] [ebp-3F2h]
  int16_t v56; // [esp+0h] [ebp-3EEh]
  int16_t v57; // [esp+4h] [ebp-3EAh]
  char v58[1000]; // [esp+8h] [ebp-3E6h] BYREF
  _BYTE v59[52]; // [esp+3F0h] [ebp+2h] BYREF
  char v60[20]; // [esp+424h] [ebp+36h] BYREF
  char v61[20]; // [esp+438h] [ebp+4Ah] BYREF
  _BYTE v62[9]; // [esp+44Ch] [ebp+5Eh] BYREF
  char v63; // [esp+455h] [ebp+67h]
  char v64; // [esp+456h] [ebp+68h]
  char v65; // [esp+457h] [ebp+69h]
  uint8_t v66; // [esp+459h] [ebp+6Bh]
  char v67; // [esp+45Ah] [ebp+6Ch]
  int v68; // [esp+45Ch] [ebp+6Eh]
  int v69; // [esp+460h] [ebp+72h]
  int v70; // [esp+464h] [ebp+76h]
  int v71; // [esp+468h] [ebp+7Ah]
  char v72; // [esp+46Ch] [ebp+7Eh]

  a2 = (int16_t)a2;   /* edx spilled to var_470 (word ptr): read as a word */
  v57 = a1;   /* wave 181: v57 saved by the prologue (push eax) */
  v56 = a2;   /* wave 182: push edx - the target job (-1 = none) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v72 = 0;
  v1 = 0;
  if ( a1 < 0 )
  {
    v2 = GetEString_CDF5C(528);
    LOBYTE(v3) = sub_C5B5F(v2);
    return v3;
  }
  v71 = 0;
  v4 = FindPickedColonist_B9AD7(word_182974);
  v5 = v4;
  if ( v4 != -1 )
    sub_B9DA2(word_182974, v4, (int)v59);
  while ( v5 != -1 )
  {
    if ( word_182974 != v57 )
    {
      v68 = (uint8_t*)colonies_192B18 + 361 * word_182974;
      sub_FEE4C((char *)v68, v5, (uint8_t*)colonies_192B18 + 361 * v57, v62);
      if ( v62[0] && (v66 || v63) )
      {
        if ( v66 && !v63 && (_WORD)v1 != 1 )
        {
          v50 = v66;
          v6 = (char *)GetEString_CDF5C(521);
          sprintf(v58, v6, v50);
          ResetMouseCursor_C0AF4();
          v1 = 1;
          goto LABEL_28;
        }
        if ( v63 && !v66 && (_WORD)v1 != 2 )
        {
          v7 = sub_B9B0F(word_182974);
          if ( (_WORD)v71 )
          {
            v51 = v7;
            v37 = (int16_t)v71;
            v9 = (char *)GetEString_CDF5C(515);
            sprintf(v58, v9, v37, v51);
          }
          else
          {
            v8 = (char *)GetEString_CDF5C(517);
            sprintf(v58, v8);
          }
          ResetMouseCursor_C0AF4();
          v1 = 2;
          goto LABEL_28;
        }
        if ( v63 && v66 && (_WORD)v1 != 3 )
        {
          v10 = sub_B9B0F(word_182974);
          v52 = v66;
          if ( (_WORD)v71 )
          {
            v38 = v10;
            v36 = (int16_t)v71;
            v12 = (char *)GetEString_CDF5C(516);
            sprintf(v58, v12, v36, v38, v52);
          }
          else
          {
            v11 = (char *)GetEString_CDF5C(518);
            sprintf(v58, v11, v52);
          }
          ResetMouseCursor_C0AF4();
          v1 = 3;
LABEL_28:
          v13 = ConfirmDialog_77658((int)v58);   /* wave 182: YES/NO answer was dropped */
          redrawBackground_182ACA = 1;
          v62[0] = v13;
          CancelColonistPick_C0ABC();
        }
      }
      if ( v62[0] )
      {
        if ( v64 )
          v72 = 1;
        v14 = colonies_192B18[word_182974].colonists[v5];
        v70 = 4 * v5;
        if ( (unsigned int)(v14 << 23) >> 30 != v56 && v56 != -1 )
        {
          LOBYTE(v3) = sub_BA5DA(word_182974, v5, v56);
          if ( !(_BYTE)v3 )
            return v3;
          v72 = 1;
          *(_BYTE *)(v70 + (uint8_t*)colonies_192B18 + 361 * word_182974 + 13) &= ~2u;
        }
        ++v71;
        sub_FF116((char *)(361 * word_182974 + (uint8_t*)colonies_192B18), v5, (uint8_t*)colonies_192B18 + 361 * v57, 361 * word_182974);
      }
      else
      {
        v5 = -1;
        v15 = 0;
        if ( !v66 || v63 )
        {
          if ( !v63 || v66 )
          {
            if ( v63 && v66 )
            {
              v54 = v66;
              v40 = GetEString_CDF5C(252);
              v15 = 1;
              FormatString_C5AC8(v58, 0, v40, v54);
            }
          }
          else
          {
            v16 = GetEString_CDF5C(253);
            v15 = 1;
            FormatString_C5AC8(v58, 0, v16, v56);
          }
        }
        else
        {
          v53 = v66;
          v39 = GetEString_CDF5C(254);
          v15 = 1;
          FormatString_C5AC8(v58, 0, v39, v53);
        }
        if ( v62[4] )
        {
          v17 = GetEString_CDF5C(509);
          v41 = v15++;
          FormatString_C5AC8(v58, v41, v17, v56);
        }
        if ( v62[5] )
        {
          v18 = GetEString_CDF5C(577);
          v42 = v15++;
          FormatString_C5AC8(v58, v42, v18, v56);
        }
        if ( v62[7] )
        {
          v19 = GetEString_CDF5C(589);
          v43 = v15++;
          FormatString_C5AC8(v58, v43, v19, v56);
        }
        if ( v62[2] )
        {
          v20 = GetEString_CDF5C(519);
          v44 = v15++;
          FormatString_C5AC8(v58, v44, v20, v56);
        }
        if ( v62[6] )
        {
          v21 = GetEString_CDF5C(388);
          v45 = v15++;
          FormatString_C5AC8(v58, v45, v21, v56);
        }
        if ( v62[1] )
        {
          v22 = GetEString_CDF5C(529);
          v46 = v15++;
          FormatString_C5AC8(v58, v46, v22, v56);
        }
        if ( v64 )
        {
          v23 = GetEString_CDF5C(527);
          v47 = v15++;
          FormatString_C5AC8(v58, v47, v23, v56);
        }
        if ( v67 )
        {
          v24 = GetEString_CDF5C(526);
          v48 = v15++;
          FormatString_C5AC8(v58, v48, v24, v56);
        }
        if ( v15 <= 0 )
        {
          ResetMouseCursor_C0AF4();
          redrawBackground_182ACA = 1;
          v27 = GetEString_CDF5C(228);
          sub_C5B5F(v27);
        }
        else
        {
          if ( (int16_t)v71 > 0 )
          {
            v55 = v71;
            v25 = GetEString_CDF5C(128);
            FormatString_C5AC8(v58, v15, v25, v55);
          }
          ResetMouseCursor_C0AF4();
          redrawBackground_182ACA = 1;
          v26 = GetEString_CDF5C(470);
          ShowTitledMessage_A5EB2(v26, (int)v58);
        }
        CancelColonistPick_C0ABC();
      }
      goto LABEL_72;
    }
    v69 = v56;
    if ( v56 == -1 || (v68 = 361 * word_182974, *(_DWORD *)((uint8_t*)colonies_192B18 + v68 + 4 * v5 + 12) << 23 >> 30 == v56) )
    {
      *(_BYTE *)(361 * word_182974 + (uint8_t*)colonies_192B18 + 4 * v5 + 13) |= 2u;
    }
    else
    {
      LOBYTE(v3) = sub_BA5DA_131(word_182974, v5, v69);   /* 1.50 BA416: not hooked */
      if ( !(_BYTE)v3 )
        return v3;
    }
LABEL_72:
    if ( v5 != -1 )
      v5 = FindPickedColonist_B9AD7(word_182974);
  }
  UpdateColonyScreen_BB1A6(word_182974, v1);
  if ( word_182974 != v57 )
    UpdateColonyScreen_BB1A6(v57, v1);
  if ( (int16_t)v71 > 0 )
  {
    strcpy(v60, (char *)GetPlanetName_77B28((uint16_t)colonies_192B18[word_182974].planet));
    strcpy(v61, (char *)GetPlanetName_77B28((uint16_t)colonies_192B18[v57].planet));
    v1 = (int)v61;
    v35 = v71;
    v28 = GetEString_CDF5C(465);
    v29 = 1;
    /* wave 183: BA4CB pushes count, v59 (people), v60 (from), v61 (to), v66 (ETA) - Hex-Rays kept only the count */
    FormatString_C5AC8(v58, 0, v28, (int16_t)v35, v59, v60, v61, (uint8_t)v66);
    if ( v65 )
    {
      v30 = GetEString_CDF5C(132);
      v29 = 2;
      FormatString_C5AC8(v58, 1, v30, v56);
    }
    if ( v64 )
    {
      v31 = GetEString_CDF5C(133);
      v49 = v29++;
      FormatString_C5AC8(v58, v49, v31, v56);
    }
    if ( v72 )
    {
      v32 = GetEString_CDF5C(131);
      FormatString_C5AC8(v58, v29, v32, v56);
    }
    ResetMouseCursor_C0AF4();
    v33 = GetEString_CDF5C(469);
    ShowTitledMessage_A5EB2(v33, (int)v58);
    CancelColonistPick_C0ABC();
    UpdateColony_E2A70(word_182974, (int)v61);
    UpdateColony_E2A70(v57, (int)v61);
  }
  v3 = FindPickedColonist_B9AD7(word_182974);
  if ( v3 == -1 )
  {
    ResetMouseCursor_C0AF4();
    LOBYTE(v3) = AbortColonistDrag_BB2CB(v1);
    word_182974 = -1;
  }
  return v3;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182974: using guessed type int16_t word_182974;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BA5DA) --------------------------------------------------------
char sub_BA5DA_131( int a1, int a2, int a3)
{
  int16_t v4; // ax
  int16_t v5; // ax
  int v6; // eax
  int16_t v7; // ax
  int v8; // eax
  char v10; // [esp+10h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v10 = 0;
  v4 = GetColonistKind_BCACF(a1, a2);
  if ( (v4 == 3 || v4 == 6) && (a3 == 2 || a3 == 1) )
  {
    v5 = 522;
  }
  else if ( v4 != 4 || a3 == colonies_192B18[a1].colonists[a2] << 23 >> 30 )
  {
    if ( sub_BC972(a1, a3, -1, -1, 0, -1) < 42 )
    {
      v7 = (uint8_t)colonies_192B18[a1].maxFarms;
      if ( sub_BC972(a1, a3, -1, -1, 0, -1) < v7
        || g_orion150 && *Hook150_Ecode(0x1E1265) == 1   /* 1.50 0BA6B0: sub_1E127A */
        || a3 )
      {
        v8 = 361 * a1 + (uint8_t*)colonies_192B18 + 4 * a2;
        *(_WORD *)(v8 + 12) &= 0xFE7Fu;
        *(_DWORD *)(v8 + 12) |= (a3 & 3) << 7;
        v10 = 1;
        *(_BYTE *)(v8 + 13) |= 2u;
        return v10;
      }
    }
    v5 = 391;
  }
  else
  {
    v5 = 524;
  }
  v6 = GetEString_CDF5C(v5);
  sub_C5B5F(v6);
  return v10;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BA8BF) --------------------------------------------------------
int sub_BA8BF( int a1)
{
  int v2; // edx
  int16_t i; // ax
  int v4; // ebx

  v2 = 0;
  for ( i = 0; i < 5; ++i )
  {
    v4 = stars_19306C[a1].planetIndex[i];
    if ( v4 > -1 && planets_1930D4[v4].colony > -1 )
      ++v2;
  }
  return v2;
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;


//----- (000BA90B) --------------------------------------------------------
int sub_BA90B( int a1, int a2, int a3, int a4)
{
  int16_t *v5; // esi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v5 = (int16_t *)GetColonistIcon_BB4A9(a3, a4);
  CreateBlankPicture_12D8F5(30, 30, dword_19F7B0);
  AddPictureToBitmap_12F7E6(0, 0, v5, (int16_t *)dword_19F7B0);
  sub_12E8D4((int16_t *)dword_19F7B0, (int16_t *)dword_19F7B0, 2);
  return FlicDraw_12A478(a1, a2, dword_19F7B0);
}
// 19F7B0: using guessed type int dword_19F7B0;


//----- (000BA96D) --------------------------------------------------------
int sub_BA96D( int a1)
{
  int16_t v2; // dx
  int result; // eax

  v2 = 1;
  result = 0;
  do
  {
    if ( *(_BYTE *)(v2 + 361 * a1 + (uint8_t*)colonies_192B18 + 310) )
      ++result;
    ++v2;
  }
  while ( v2 < 49 );
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BA9A5) --------------------------------------------------------
int RemoveEmptyBuildQueueItems_BA9A5( int a1)
{
  int16_t i; // bx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  for ( i = 0; i < 7; ++i )
  {
    result = a1;
    if ( colonies_192B18[a1].buildQueue[i] == -1 )
      result = RemoveBuildQueueItem_BA9EC(a1, i);
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BA9EC) --------------------------------------------------------
int RemoveBuildQueueItem_BA9EC( int a1, int a2)
{
  int v3; // eax
  int result; // eax

  while ( a2 < 6 )
  {
    v3 = 2 * a2++;
    *(_WORD *)(361 * a1 + (uint8_t*)colonies_192B18 + v3 + 277) = *(_WORD *)(361 * a1 + (uint8_t*)colonies_192B18 + v3 + 279);
  }
  result = 361 * a1;
  *(_WORD *)((uint8_t*)colonies_192B18 + result + 289) = -1;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BAA3B) --------------------------------------------------------
void PurgeColonyBuildQueue_BAA3B( int a1)
{
  RemoveEmptyBuildQueueItems_BA9A5(a1);
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  while ( colonies_192B18[a1].buildQueue[0] == -10 )
    RemoveBuildQueueItem_BA9EC(a1, 0);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xBA9E8 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BAA6B) --------------------------------------------------------
int PurgeColonyBuildQueueAlt_BAA6B( int a1)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  RemoveEmptyBuildQueueItems_BA9A5(a1);
  while ( colonies_192B18[a1].buildQueue[0] == -10 )
    RemoveBuildQueueItem_BA9EC(a1, 0);
  result = (uint8_t*)colonies_192B18 + 361 * a1;
  if ( *(int16_t *)(result + 277) == -1 )
    *(_WORD *)(result + 277) = -2;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BAAC5) --------------------------------------------------------
int sub_BAAC5( int a1, int a2, int a3)
{
  int v3; // eax
  int16_t v4; // cx
  int16_t v5; // ax
  int16_t v6; // di
  int v7; // eax
  int16_t v8; // si
  char v9; // bl
  _BYTE v12[32]; // [esp+8h] [ebp-24h] BYREF
  int v13; // [esp+28h] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_28 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* edx spilled to var_2C (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 129 * a3;
  qmemcpy(v12, &byte_BA6FB, 0x1Fu);
  v4 = *(char *)(((uint8_t*)ships_197F9C) + v3 + 92);
  v5 = *(char *)(((uint8_t*)ships_197F9C) + v3 + 93);
  if ( v4 != word_182C1D || v5 != dword_182C96 )
  {
    v13 = 208;
    v6 = 192;
    word_182C1D = v4;
    dword_182C96 = v5;
    v7 = sub_58697(v5, v4);
    DrawPictureToBitmap_12F578(dword_19F7C0, v7);
    v8 = 0;
    sub_137D86(dword_19F7C0, (int)v12, 1, 31);
    do
    {
      sub_13719F(dword_19F7C0, v6++, v12[2 * v8]);
      v9 = v12[2 * v8++];
      sub_13719F(dword_19F7C0, v13++, v9);
    }
    while ( v8 < 16 );
  }
  return FlicDrawCentered_C5CFF(a1, a2, (int16_t *)dword_19F7C0);
}
// BA6FB: using guessed type char byte_BA6FB;
// 182C1D: using guessed type int16_t word_182C1D;
// 182C96: using guessed type int dword_182C96;
// 197F9C: using guessed type int ships_197F9C;
// 19F7C0: using guessed type int dword_19F7C0;


//----- (000BABA4) --------------------------------------------------------
void sub_BABA4(int a1, int a2, int a3)
{
  int v3; // eax
  int16_t v4; // di
  int16_t v5; // si
  char v6; // bl
  _BYTE v7[32]; // [esp+0h] [ebp-24h] BYREF
  int v8; // [esp+20h] [ebp-4h]

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  qmemcpy(v7, &word_BA71A, 0x1Fu);
  if ( a3 != word_182C1D )
  {
    v8 = 208;
    word_182C1D = a3;
    dword_182C96 = currentPlayer_19999C;
    v3 = sub_58697(currentPlayer_19999C, a3);
    v4 = 192;
    DrawPictureToBitmap_12F578(dword_19F7C0, v3);
    v5 = 0;
    sub_137D86(dword_19F7C0, (int)v7, 1, 31);
    do
    {
      sub_13719F(dword_19F7C0, v4++, v7[2 * v5]);
      v6 = v7[2 * v5++];
      sub_13719F(dword_19F7C0, v8++, v6);
    }
    while ( v5 < 16 );
  }
  FlicDrawCentered_C5CFF((int16_t)a1, (int16_t)a2, (int16_t *)dword_19F7C0);   /* wave 184: BAC47 jmp BAB8C */
}
// BA71A: using guessed type int16_t word_BA71A;
// BA71C: using guessed type int dword_BA71C[24];
// 182C1D: using guessed type int16_t word_182C1D;
// 182C96: using guessed type int dword_182C96;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7C0: using guessed type int dword_19F7C0;


//----- (000BAC4C) --------------------------------------------------------
void sub_BAC4C( int a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  sub_BABA4(a1, a2, *(char *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 99 * a3 + 898));
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000BAC81) --------------------------------------------------------
int sub_BAC81( unsigned int a1)
{
  int v2; // ebx
  int v3; // edx
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int16_t i; // cx
  char v8; // al
  int16_t v9; // dx
  _BYTE v10[32]; // [esp+0h] [ebp-24h] BYREF
  int v11; // [esp+20h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  qmemcpy(v10, (char *)&dword_BA71C[7] + 1, 0x1Fu);
  if ( a1 >= 0xEu )
  {
    if ( a1 > 0xEu )
    {
      if ( a1 >= 0x28u )
      {
        if ( a1 <= 0x28u )
        {
          v11 = 40;
        }
        else if ( a1 == 41 )
        {
          v11 = 42;
        }
      }
      goto LABEL_15;
    }
    return LoadColonyGraphic_BBA8E(29);
  }
  if ( a1 >= 3u )
  {
    if ( a1 > 3u )
    {
      if ( a1 == 8 )
        v11 = 41;
      goto LABEL_15;
    }
    return LoadColonyGraphic_BBA8E(29);
  }
LABEL_15:
  if ( word_182C9A != (_WORD)v11 )
  {
    word_182C9A = v11;
    v2 = lbxCachePool_193174;
    v3 = 50 * players_197F98[currentPlayer_19999C].color + 49;
    v4 = GetEString_CDF5C(477);
    v5 = LbxCacheLoad_127C27(v4, v3, v2);
    RemapPicture_133C9C(v5, v3);
    v6 = sub_58697(currentPlayer_19999C, v11);
    DrawPictureToBitmap_12F578(dword_19F7CC, v6);
    sub_137D86(dword_19F7CC, (int)v10, 1, 31);
    for ( i = 192; i < 256; ++i )
    {
      v8 = GetRemapColor_133DE1(i);
      v9 = i;
      sub_13719F(dword_19F7CC, v9, v8);
    }
  }
  return dword_19F7CC;
}
// BA71C: using guessed type int dword_BA71C[24];
// 182C9A: using guessed type int16_t word_182C9A;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7CC: using guessed type int dword_19F7CC;


//----- (000BADA0) --------------------------------------------------------
int sub_BADA0(int a1)
{
  SetFontEffectColors_120DED(80, 80);
  SetColonyFont_BB04E(3u);
  return PrintCentered_1210FD(61, 135, a1);
}


//----- (000BADCC) --------------------------------------------------------
int16_t GetColonistOwner_BADCC( int a1, int a2)
{
  char *v4; // eax
  unsigned int v5; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = (char *)((uint8_t*)colonies_192B18 + 361 * a1);
  v5 = *(_DWORD *)&v4[4 * a2 + 12] & 0xF;
  if ( v5 < 8 || v5 > 9 )
    return colonies_192B18[a1].colonists[a2] & 0xF;
  else
    LOWORD(v4) = *v4;
  return (int16_t)v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BAE1A) --------------------------------------------------------
int sub_BAE1A( int a1, int a2)
{
  unsigned int v3; // eax
  int16_t v4; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = colonies_192B18[a1].colonists[a2] & 0xF;
  if ( v3 < 8 )
    return (uint8_t*)players_197F98 + 3753 * (colonies_192B18[a1].colonists[a2] & 0xF) + 21;
  if ( v3 <= 8 )
  {
    v4 = 179;
    return GetEString_CDF5C(v4);
  }
  if ( v3 == 9 )
  {
    v4 = 597;
    return GetEString_CDF5C(v4);
  }
  return (uint8_t*)players_197F98 + 3753 * (colonies_192B18[a1].colonists[a2] & 0xF) + 21;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000BAE88) --------------------------------------------------------
int sub_BAE88()
{
  int v0; // eax
  int v1; // edx
  int v2; // eax
  int v3; // edx
  int v4; // eax
  int v5; // edx
  int v6; // eax
  int v7; // edx
  int result; // eax
  int v9; // edx

  ResetStarPopupFields_BF500();
  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    word_19F9C0[v1] = -1000;
  }
  while ( (int16_t)v0 < 5 );
  v2 = 0;
  do
  {
    v3 = (int16_t)v2++;
    word_182ACF[v3] = -1000;
  }
  while ( (int16_t)v2 < 21 );
  v4 = 0;
  do
  {
    v5 = (int16_t)v4++;
    word_182AF9[v5] = -1000;
  }
  while ( (int16_t)v4 < 2 );
  v6 = 0;
  do
  {
    v7 = (int16_t)v6++;
    word_19F7D4[v7] = -1000;
  }
  while ( (int16_t)v6 < 42 );
  result = 0;
  do
  {
    v9 = (int16_t)result++;
    word_19F9E0[v9] = -1000;
  }
  while ( (int16_t)result < 3 );
  return result;
}
// 182ACF: using guessed type int16_t word_182ACF[];
// 182AF9: using guessed type int16_t word_182AF9[2];
// 19F7D4: using guessed type int16_t word_19F7D4[42];
// 19F9C0: using guessed type int16_t word_19F9C0[5];
// 19F9E0: using guessed type int16_t word_19F9E0[];


//----- (000BAEFE) --------------------------------------------------------
int SetColonyShadowFont_BAEFE()
{
  SetFontEffectColors_120DED(80, 80);
  SetFontEffectColors_120DED(80, 80);
  SetFontStyleShadow_120CCB(3, (int)&unk_182C2E);
  SetFontColors2_120EB9((int)&unk_182C26);
  return SetFontColors3_120F07((int)&unk_182C46);
}


//----- (000BAF3C) --------------------------------------------------------
void SetPlayerColorFont_BAF3C( unsigned int a1, unsigned int a2)
{
  SetFontEffectColors_120DED(80, 80);
  SetFontStyleShadow_120CCB(a1, (int)&unk_182C56 + 8 * players_197F98[a2].color);
  SetFontColors2_120EB9((int)&unk_182C26);
  SetFontColors3_120F07((int)&unk_182C46);   /* wave 184: BAF82 jmp BAFC2 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000BAF84) --------------------------------------------------------
int sub_BAF84( unsigned int a1, unsigned int a2)
{
  void *v4; // edx

  SetFontEffectColors_120DED(80, 80);
  if ( a2 )
    v4 = &unk_182C3E;
  else
    v4 = &unk_182C2E;
  SetFontStyleShadow_120CCB(a1, (int)v4);
  SetFontColors2_120EB9((int)&unk_182C26);
  return SetFontColors3_120F07((int)&unk_182C46 + 8 * a2);
}


//----- (000BAFC9) --------------------------------------------------------
void sub_BAFC9( unsigned int a1, int a2)
{
  void *v3; // edx

  SetFontEffectColors_120DED(80, 80);
  if ( a2 )
  {
    if ( a2 == 1 )
    {
      v3 = &unk_182C2E;
    }
    else
    {
      if ( a2 != 2 )
      {
LABEL_8:
        SetFontColors2_120EB9((int)&unk_182C26);
        SetFontColors3_120F07((int)&unk_182C46 + 8 * (uint8_t)a2);   /* wave 184: BB010 jmp BAFBA */
        return;
      }
      v3 = &unk_182C3E;
    }
  }
  else
  {
    v3 = &unk_182C36;
  }
  SetFontStyleShadow_120CCB(a1, (int)v3);
  goto LABEL_8;
}


//----- (000BB012) --------------------------------------------------------
int sub_BB012( unsigned int a1, unsigned int a2)
{
  char *v3; // edx

  SetFontEffectColors_120DED(80, 80);
  v3 = (char *)&unk_182C46 + 8 * a2;
  SetFontStyleShadow_120CCB(a1, (int)v3);
  SetFontColors2_120EB9((int)&unk_182C26);
  return SetFontColors3_120F07((int)v3);
}


//----- (000BB04E) --------------------------------------------------------
int SetColonyFont_BB04E( unsigned int a1)
{
  SetFontEffectColors_120DED(80, 80);
  SetFontStyleShadow_120CCB(a1, (int)&unk_182C2E);
  SetFontColors2_120EB9((int)&unk_182C26);
  return SetFontColors3_120F07((int)&unk_182C46);
}


//----- (000BB082) --------------------------------------------------------
int sub_BB082( int a1, int a2)
{
  int v2; // edx
  int v3; // eax
  int v4; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = planets_1930D4[a1].colony;
  if ( v3 == -1 )
  {
    v4 = numColonies_199996++;
    result = sub_12D75(v4, v2, currentPlayer_19999C);
    LOBYTE(result) = 1;
  }
  else
  {
    LOBYTE(v3) = 0;
    return nullsub_6(v3, a2);
  }
  return result;
}
// BB0C3: using guessed type int nullsub_6(_DWORD, _DWORD);
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199996: using guessed type int16_t numColonies_199996;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000BB0C4) --------------------------------------------------------
int sub_BB0C4()
{
  word_19994C = 0;
  DeactivateAutoFunction_119281();
  redrawBackground_182ACA = 1;
  AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
  return SetColonyScreenHelp_CDB01();
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19994C: using guessed type int16_t word_19994C;


//----- (000BB0F0) --------------------------------------------------------
int GetJobName_BB0F0( unsigned int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( !a1 )
    return GetEString_CDF5C(291);
  if ( a1 <= 1u )
    return GetEString_CDF5C(557);
  return GetEString_CDF5C(455);
}


//----- (000BB121) --------------------------------------------------------
int sub_BB121( int a1)
{
  if ( a1 )
    return GetEString_CDF5C(598);
  else
    return GetEString_CDF5C(12);
}


//----- (000BB147) --------------------------------------------------------
int sub_BB147( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 )
    return GetEString_CDF5C(12);   /* wave 182: tail loc_BB12F */
  return GetEString_CDF5C(286);
}


//----- (000BB16A) --------------------------------------------------------
int SetCurrentColony_BB16A( int a1)
{
  int v1; // eax
  int v2; // edx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  curColony_19F7A8 = a1;
  curColonyPlanet_19F7BC = colonies_192B18[a1].planet;
  v1 = (uint8_t*)planets_1930D4 + 17 * curColonyPlanet_19F7BC;
  v2 = *(uint8_t *)(v1 + 2);
  result = *(uint8_t *)(v1 + 3);
  curColonyStar_19F7B8 = v2;
  curColonyOrbit_19F7C8 = result;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7B8: using guessed type int curColonyStar_19F7B8;
// 19F7BC: using guessed type int curColonyPlanet_19F7BC;
// 19F7C8: using guessed type int curColonyOrbit_19F7C8;


//----- (000BB1A6) --------------------------------------------------------
int UpdateColonyScreen_BB1A6( int a1, int a2)
{
  int result; // eax
  int v4; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  UpdateColony_E2A70(a1, a2);
  result = word_182AC6;
  if ( word_182AC6 != -1 && byte_182ABB == 1 )
  {
    for ( result = 0; ; ++result )
    {
      v4 = (uint8_t*)colonies_192B18 + 361 * a1;
      if ( (int16_t)result >= *(uint8_t *)(v4 + 10) )
        break;
      if ( (*(_BYTE *)(v4 + 4 * (int16_t)result + 13) & 2) == 0 )
        word_182AC6 = result;
    }
  }
  return result;
}
// 182ABB: using guessed type char byte_182ABB;
// 182AC6: using guessed type int16_t word_182AC6;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BB1FA) --------------------------------------------------------
void sub_BB1FA()
{
  word_182AC6 = -1;
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  sub_1172FC();
  sub_1172FC();
}
// 182AC6: using guessed type int16_t word_182AC6;


//----- (000BB2CB) --------------------------------------------------------
int AbortColonistDrag_BB2CB(int a1)
{
  int result; // eax
  int v2; // eax
  int v3; // eax

  result = (int16_t)FindPickedColonist_B9AD7(curColony_19F7A8);
  if ( (int16_t)result != -1 )
  {
    if ( byte_182ABB == 1 )
    {
      sub_B9A8C();
    }
    else if ( byte_182ABB == 2 )
    {
      v2 = GetEString_CDF5C(394);
      sub_C5B5F(v2);
      sub_BB0C4();
      ++*(_WORD *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8 + 2 * word_182AC6 + 304);
      sub_BB1FA();
      v3 = UpdateColonyScreen_BB1A6(curColony_19F7A8, a1);
      AbortColonistDrag_BB2CB(v3);
    }
    result = UpdateColonyScreen_BB1A6(curColony_19F7A8, a1);
  }
  byte_182ABB = 0;
  return result;
}
// 182ABB: using guessed type char byte_182ABB;
// 182AC6: using guessed type int16_t word_182AC6;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BB382) --------------------------------------------------------
/* wave 182: 0xBB39A jumps into the tail of sub_BBB9F (LbxCacheLoad_127C27) */
int sub_BB382(int a1)
{
  return LbxCacheLoad_127C27((int)aRaceiconLbx, (int16_t)(13 * a1 + 11), lbxCachePool_193174);
}


//----- (000BB39F) --------------------------------------------------------
int16_t sub_BB39F( int a1)
{
  unsigned int v1 = 0; // eax
  int16_t v3; // [esp+0h] [ebp-8h] BYREF
  int16_t v4; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  LOWORD(v1) = sub_BBD37(a1, &v3, &v4);
  if ( (_BYTE)v1 )
  {
    v1 = 24 * v3;
    redrawBackground_182ACA = 1;
    dword_182AFD[v4 + v1 / 4] = 8;
  }
  return v1;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BB3DB) --------------------------------------------------------
/* vlna 89d: taky vraci retezec, ne int */
char *GetBuildingName_BB3DB( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 == 3 || a1 == 14 || a1 == 40 || a1 == 41 )
    return (char *)GetEString_CDF5C(322);
  if ( a1 == 8 )
    return (char *)GetEString_CDF5C(452);
  return GetTechName_BB40D(a1);
}


//----- (000BB40D) --------------------------------------------------------
/* vlna 89d: vraci UKAZATEL na nazev technologie (asm `mov eax, off_176B3D[eax]`
   po `imul eax, 13h`). Jako `int` se na x64 orezaval. */
char *GetTechName_BB40D( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return TECHNAME_AT(19 * a1);
}
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;


//----- (000BB418) --------------------------------------------------------
char sub_BB418( int a1)
{
  int16_t *v1; // edi
  int i; // ecx
  int v3; // esi
  int v4; // ebx
  int v5; // eax
  char result; // al

  v1 = (int16_t *)a1;
  for ( i = 0; i < 6; ++i )
  {
    v3 = 0;
    do
    {
      sub_BB469(i, v3, (int16_t)v1);
      v4 = TECHNAME_AT(19 * (_DWORD)v1);
      ++v3;
      v5 = PrintCentered_1210FD(320, 240, v4);
      TogglePagesWithAudio_1077D(v5, 240, v4, v1);
      result = DebugPause_6497C();
    }
    while ( v3 < 6 );
  }
  return result;
}
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;


//----- (000BB469) --------------------------------------------------------
int64_t sub_BB469( int a1, int a2, int a3)
{
  int v3; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v3 = GetBuildingPicture_AF6DC(a1, a2, a3);
  if ( redrawBackground_182ACA )
    return (unsigned int)FlicDraw_12A478(0, 0, v3);
  else
    return (unsigned int)sub_129FF9(0, 0, v3);
}
// 182ACA: using guessed type char redrawBackground_182ACA;


//----- (000BB4A9) --------------------------------------------------------
int GetColonistIcon_BB4A9( int a1, int a2)
{
  int v3; // esi
  int v4; // edi
  int16_t v5; // dx
  int v7; // [esp+0h] [ebp-8h]
  uint16_t v8; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 361 * a1;
  v4 = a2;
  v7 = *(_DWORD *)(v3 + (uint8_t*)colonies_192B18 + 4 * a2 + 12) << 23 >> 30;
  v8 = GetColonistKind_BCACF(a1, a2);
  v5 = players_197F98[GetColonistOwner_BADCC(a1, a2)].picture;
  if ( (*(_BYTE *)(v3 + (uint8_t*)colonies_192B18 + 4 * v4 + 13) & 4) != 0 )
    return LbxCacheLoad_127C27((int)aRaceiconLbx, (int16_t)(13 * v5 + 12), lbxCachePool_193174);
  else
    return GetColonistPicture_BB54D(v7, v8, v5);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000BB53E) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xBB38C */
int sub_BB53E(int a1)
{
  int r1;

  r1 = LbxCacheLoad_127C27((int)(intptr_t)&aRaceiconLbx, (int16_t)(((a1 * 13) + 12)), (int)(intptr_t)lbxCachePool_193174);
  return r1;
}


//----- (000BB54D) --------------------------------------------------------
int GetColonistPicture_BB54D( int a1, unsigned int a2, int a3)
{
  int v3; // edx
  int v4; // eax
  int v6; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  if ( a2 == 2 )
  {
    v3 = lbxCachePool_193174;
    v4 = 13 * a3 + 2 * a1 + 1;
    return LbxCacheLoad_127C27((int)aRaceiconLbx, v4, v3);
  }
  if ( !a2 )
  {
    v3 = lbxCachePool_193174;
    v4 = 13 * a3 + 2 * a1;
    return LbxCacheLoad_127C27((int)aRaceiconLbx, v4, v3);
  }
  if ( a2 < 3u )
    return 0;
  if ( a2 <= 3u )
  {
    v6 = 170;
  }
  else
  {
    if ( a2 != 4 )
      return 0;
    v6 = 169;
  }
  return LbxCacheLoad_127C27((int)aRaceiconLbx, v6, lbxCachePool_193174);
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000BB5BB) --------------------------------------------------------
int sub_BB5BB( int a1, int a2)
{
  return LbxCacheLoad_127C27((int)aRaceiconLbx, (int16_t)(13 * a2 + a1 + 6), lbxCachePool_193174);
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000BB5DB) --------------------------------------------------------
int GetCurrentPlayerJobIcon_BB5DB( int a1, int a2)
{
  int v3; // ecx
  int16_t v4; // ax
  int16_t v5; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = a1;
  v4 = 13 * a2;
  if ( v3 == -1 )
  {
    v5 = v4 + 6;
  }
  else if ( a1 )
  {
    if ( a1 == 1 )
    {
      if ( players_197F98[currentPlayer_19999C].techs[24] == 3 )
        v5 = v4 + 10;
      else
        v5 = v4 + 9;
    }
    else
    {
      v5 = a1 + 6 + v4;
    }
  }
  else if ( players_197F98[currentPlayer_19999C].techs[144] == 3 )
  {
    v5 = v4 + 8;
  }
  else
  {
    v5 = v4 + 7;
  }
  return LbxCacheLoad_127C27((int)aRaceiconLbx, v5, lbxCachePool_193174);
}
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000BB670) --------------------------------------------------------
int sub_BB670( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return GetJobIcon_BB723(currentPlayer_19999C, a1, a2);
}
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000BB695) --------------------------------------------------------
int GetTroopTypeName_BB695( int a1, int a2)
{
  int result; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  switch ( a2 )
  {
    case 0:
      if ( players_197F98[a1].techs[24] == 3 )
        result = GetEString_CDF5C(195);
      else
        result = GetEString_CDF5C(504);
      break;
    case 1:
      if ( players_197F98[a1].techs[144] == 3 )
        result = GetEString_CDF5C(428);
      else
        result = GetEString_CDF5C(333);
      break;
    case 2:
      result = GetEString_CDF5C(372);
      break;
    case 3:
      result = GetEString_CDF5C(444);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000BB723) --------------------------------------------------------
int GetJobIcon_BB723( int a1, int a2, int a3)
{
  int16_t v4; // ax
  int16_t v5; // si
  int16_t v6; // ax
  int v7; // ebx
  int v8; // edx
  int result; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 13 * a3;
  v5 = 13 * a3 + 7;
  switch ( a2 )
  {
    case 0:
      if ( players_197F98[a1].techs[24] == 3 )
        v6 = v4 + 10;
      else
        v6 = v4 + 9;
      goto LABEL_4;
    case 1:
      if ( players_197F98[a1].techs[144] != 3 )
        goto LABEL_9;
      v6 = v4 + 8;
LABEL_4:
      v7 = lbxCachePool_193174;
      v8 = v6;
      goto LABEL_5;
    case 2:
      v6 = v4 + 6;
      goto LABEL_4;
    case 3:
LABEL_9:
      v7 = lbxCachePool_193174;
      v8 = v5;
LABEL_5:
      result = LbxCacheLoad_127C27((int)aRaceiconLbx, v8, v7);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000BB7BB) --------------------------------------------------------
_DWORD *sub_BB7BB()
{
  _DWORD *result; // eax

  result = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 14432);
  word_182C1F = -1;
  dword_19DD8C = (int)result;
  return result;
}
// 182C1F: using guessed type int16_t word_182C1F;
// 192ED4: using guessed type int mainPool_192ED4;
// 19DD8C: using guessed type int dword_19DD8C;


//----- (000BB7DB) --------------------------------------------------------
_DWORD *sub_BB7DB()
{
  _DWORD *result; // eax

  dword_19F7C0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3632);
  result = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3632);
  word_182C1D = -1;
  word_182C9A = -1;
  dword_182C96 = -1;
  dword_19F7CC = (int)result;
  return result;
}
// 182C1D: using guessed type int16_t word_182C1D;
// 182C96: using guessed type int dword_182C96;
// 182C9A: using guessed type int16_t word_182C9A;
// 192ED4: using guessed type int mainPool_192ED4;
// 19F7C0: using guessed type int dword_19F7C0;
// 19F7CC: using guessed type int dword_19F7CC;


//----- (000BB822) --------------------------------------------------------
_DWORD *LoadColonyPopupPictures_BB822()
{
  _DWORD *result; // eax

  dword_182BD9 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 1, mainPool_192ED4);
  dword_182BDD = (int)LbxReloadNext_126B42((int)aColpupsLbx, 2, mainPool_192ED4);
  dword_182BE1 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 4, mainPool_192ED4);
  dword_182BE5 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 7, mainPool_192ED4);
  dword_182BE9 = (int)LbxReloadNext_126B42((int)aColpupsLbx, 8, mainPool_192ED4);
  dword_182BED = (int)LbxReloadNext_126B42((int)aColpupsLbx, 9, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aColpupsLbx, 21, mainPool_192ED4);
  dword_182C0D = (int)result;
  return result;
}
// 182BD9: using guessed type int dword_182BD9;
// 182BDD: using guessed type int dword_182BDD;
// 182BE1: using guessed type int dword_182BE1;
// 182BE5: using guessed type int dword_182BE5;
// 182BE9: using guessed type int dword_182BE9;
// 182BED: using guessed type int dword_182BED;
// 182C0D: using guessed type int dword_182C0D;
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000BB8DD) --------------------------------------------------------
int LoadColonyLeaderPicture_BB8DD()
{
  int result; // eax
  int v1; // edx

  result = currentPlayer_19999C;
  v1 = *(char *)(113 * curColonyStar_19F7B8 + ((uint8_t*)stars_19306C) + currentPlayer_19999C + 66);
  if ( v1 != -1 )
  {
    result = (int)LoadLeaderPicture_925AE(currentPlayer_19999C, v1, mainPool_192ED4, 0, 1u);
    dword_182C05 = result;
  }
  return result;
}
// 182C05: using guessed type int dword_182C05;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7B8: using guessed type int curColonyStar_19F7B8;


//----- (000BB91D) --------------------------------------------------------
int LoadStarPictures_BB91D()
{
  int16_t v0; // si
  int v1; // ecx
  _DWORD *v2; // eax
  int v3; // edx
  int result; // eax

  v0 = 23;
  v1 = 0;
  do
  {
    v2 = LbxReloadNext_126B42((int)aGstarLbx_0, v0++, mainPool_192ED4);
    v3 = (int)v2;
    result = (int16_t)v1++;
    dword_190688[result] = v3;
  }
  while ( (int16_t)v1 < 10 );
  return result;
}
// 190688: using guessed type int dword_190688[10];
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000BB954) --------------------------------------------------------
int sub_BB954(int a1, int a2)
{
  _DWORD *v2; // eax
  _DWORD *v3; // eax
  _DWORD *v4; // eax
  _DWORD *v5; // eax
  int v6; // eax
  _DWORD *v7; // eax
  int v8; // eax
  _DWORD *v9; // eax

  v2 = LoadColonyBuildingGraphics_B0A24();
  ServiceAudioTick_FE8BE(v2, 0, 0, 0);
  v3 = LoadColonyPopupPictures2_C52F6();
  ServiceAudioTick_FE8BE(v3, 0, 0, 0);
  dword_19F7C0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3632);
  v4 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 3632);
  word_182C1D = -1;
  word_182C9A = -1;
  dword_182C96 = -1;
  dword_19F7CC = (int)v4;
  ServiceAudioTick_FE8BE(v4, 0, 0, 0);
  v5 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 14432);
  word_182C1F = -1;
  dword_19DD8C = (int)v5;
  ServiceAudioTick_FE8BE(v5, 0, 0, 0);
  v6 = LoadColonyLeaderPicture_BB8DD();
  ServiceAudioTick_FE8BE(v6, 0, 0, 0);
  sub_B5FBE();
  v7 = sub_AF74F();
  ServiceAudioTick_FE8BE(v7, 0, 0, 0);
  v8 = LoadStarPictures_BB91D();
  ServiceAudioTick_FE8BE(v8, 0, 0, 0);
  v9 = LoadColonyPopupPictures_BB822();
  return nullsub_7(v9, a2);
}
// BB9FD: using guessed type int nullsub_7(_DWORD, _DWORD);
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 182C1D: using guessed type int16_t word_182C1D;
// 182C1F: using guessed type int16_t word_182C1F;
// 182C96: using guessed type int dword_182C96;
// 182C9A: using guessed type int16_t word_182C9A;
// 192ED4: using guessed type int mainPool_192ED4;
// 19DD8C: using guessed type int dword_19DD8C;
// 19F7C0: using guessed type int dword_19F7C0;
// 19F7CC: using guessed type int dword_19F7CC;


//----- (000BBA8E) --------------------------------------------------------
int LoadColonyGraphic_BBA8E(int a1)
{
  int16_t v1; // dx
  int v2; // edx
  char *v3; // eax
  int v4; // ebx
  int result; // eax

  v1 = a1;
  ServiceAudioTick_FE8BE(a1, 0, 0, 0);
  switch ( v1 )
  {
    case 0:
      v4 = lbxCachePool_193174;
      v2 = (int16_t)(planets_1930D4[colonies_192B18[curColony_19F7A8].planet].bg
                   + 3 * colonies_192B18[curColony_19F7A8].climate);
      v3 = aPlanetsLbx;
      goto LABEL_21;
    case 1:
      v2 = 49;
      goto LABEL_3;
    case 2:
    case 11:
    case 12:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 30:
    case 31:
    case 32:
      return dword_182B8D[v1];
    case 3:
      v2 = 5;
      goto LABEL_6;
    case 4:
      v2 = 6;
      goto LABEL_6;
    case 5:
      v2 = 16;
      goto LABEL_3;
    case 6:
      v2 = 17;
      goto LABEL_3;
    case 7:
      v2 = 18;
      goto LABEL_3;
    case 8:
      v2 = 43;
      goto LABEL_3;
    case 9:
      v2 = 44;
      goto LABEL_3;
    case 10:
      v2 = 45;
      goto LABEL_3;
    case 13:
      v2 = 50;
      goto LABEL_3;
    case 14:
      v2 = 51;
      goto LABEL_3;
    case 15:
      v2 = 52;
LABEL_3:
      v3 = aColony2Lbx;
      goto LABEL_20;
    case 33:
      v2 = 22;
LABEL_6:
      v3 = aColpupsLbx;
      goto LABEL_20;
    case 34:
      v2 = 17;
      goto LABEL_19;
    case 35:
      v2 = 18;
LABEL_19:
      v3 = aColonyLbx;
LABEL_20:
      v4 = lbxCachePool_193174;
LABEL_21:
      result = LbxCacheLoad_127C27((int)v3, v2, v4);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 182B8D: using guessed type int dword_182B8D[19];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BBB8A) --------------------------------------------------------
/* wave 182: 0xBBB9D jumps into the tail of sub_BBB9F (LbxCacheLoad_127C27) */
int sub_BBB8A(int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return LbxCacheLoad_127C27((int)aColony2Lbx, (int16_t)a1 + 19, lbxCachePool_193174);
}


//----- (000BBB9F) --------------------------------------------------------
int sub_BBB9F( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return LbxCacheLoad_127C27((int)aColonyLbx, a1 + 9, lbxCachePool_193174);
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000BBBBA) --------------------------------------------------------
int sub_BBBBA( unsigned int a1)
{
  int v1; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = -1;
  if ( a1 >= 0xEu )
  {
    if ( a1 <= 0xEu )
      return 3;
    if ( a1 >= 0x28u )
    {
      if ( a1 <= 0x28u )
        return 2;
      if ( a1 != 41 )
        return -1;
      return 0;
    }
    return v1;
  }
  if ( a1 < 3u )
    return v1;
  if ( a1 <= 3u )
    return 7;
  if ( a1 == 8 )
    return 1;
  return -1;
}


//----- (000BBC16) --------------------------------------------------------
int sub_BBC16()
{
  dword_19F7B0 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EF4, 932);
  dword_19F7C4 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EF4, 932);
  return nullsub_9(dword_19F7C4);
}
// C49C8: using guessed type int nullsub_9(_DWORD);
// 192EF4: using guessed type int dword_192EF4;
// 19F7B0: using guessed type int dword_19F7B0;
// 19F7C4: using guessed type int dword_19F7C4;


//----- (000BBC46) --------------------------------------------------------
int sub_BBC46( int a1, int a2, int a3)
{
  int v3; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a3 )
    v3 = 4 * a2 + 27;
  else
    v3 = 4 * a2;
  return LbxCacheLoad_127C27((int)aColony2Lbx, a1 + v3, lbxCachePool_193174);
}
// 193174: using guessed type int lbxCachePool_193174;


//----- (000BBC6F) --------------------------------------------------------
/* PORT (vlna 129): asm 0xBBC6F je thunk - spocita `edx` a skoci na loc_BBC5D,
   coz je spolecne telo uvnitr sub_BBC46 zakoncene `jmp LbxCacheLoad_127C27`. Funkce
   tedy BERE tri registrove argumenty (eax/dx/bl) a VRACI ukazatel na sprite.
   IDA z ni udelala `void ... { JUMPOUT }`, v portu NO-OP. Proti sub_BBC46 se
   lisi jen konstantou: 8 misto 0 a 35 (23h) misto 27 (1Bh). */
int sub_BBC6F( int a1, int a2, int a3)
{
  int v3; // edx

  if ( a3 )
    v3 = 4 * a2 + 35;
  else
    v3 = 4 * a2 + 8;
  return LbxCacheLoad_127C27((int)aColony2Lbx, a1 + v3, lbxCachePool_193174);
}


//----- (000BBC8B) --------------------------------------------------------
/* PORT (vlna 129): asm 0xBBC8B - `movzx ebx,bl / movsx edx,dx / cwde` pred
   volanim sub_BBC6F, tedy tri registrove argumenty se predavaji dal, a
   `mov esi, eax` za nim, tedy se pouziva navratova hodnota. IDA nechala
   `sub_BBC6F();` a `v1 = v0;` s neinicializovanym v0. */
int sub_BBC8B( int a1, int a2, int a3)
{
  int16_t *v1; // esi

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v1 = (int16_t *)(intptr_t)sub_BBC6F(a1, a2, a3);
  CreateBlankPicture_12D8F5(30, 30, dword_19F7B0);
  AddPictureToBitmap_12F7E6(1, 1, v1, (int16_t *)dword_19F7B0);
  sub_12E64F((int16_t *)dword_19F7B0, (int16_t *)dword_19F7B0, 237, 0);
  return dword_19F7B0;
}
// 19F7B0: using guessed type int dword_19F7B0;


//----- (000BBCDC) --------------------------------------------------------
int sub_BBCDC()
{
  return memset(&word_19F99C, -1, 20);
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 19F99C: using guessed type int16_t word_19F99C;


//----- (000BBCF5) --------------------------------------------------------
void sub_BBCF5()
{
  memset(dword_182AFD, 0, 144);   /* wave 184: BBD03 jmp BBCED */
}


//----- (000BBD05) --------------------------------------------------------
int sub_BBD05()
{
  int i; // edx
  int v1; // eax
  int j; // ebx

  for ( i = 0; i < 144; i += 24 )
  {
    v1 = i;
    for ( j = 0; j < 6; ++j )
    {
      if ( *(int *)((char *)dword_182AFD + v1) )
        return 0;
      v1 += 4;
    }
  }
  return 1;
}
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BBD37) --------------------------------------------------------
_BOOL1 sub_BBD37(int a1, int16_t *a2, int16_t *a3)
{
  int16_t v3; // si
  int16_t i; // cx
  int v5; // edi
  _BOOL1 result; // al
  int16_t v7; // [esp+0h] [ebp-10h]
  int v8; // [esp+Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_10 (word ptr): read as a word */
  v7 = a1;   /* wave 181: v7 saved by the prologue (push eax) */
  v8 = 0;
  *a2 = 0;
  v3 = 0;
  *a3 = 0;
  while ( v3 < 6 )
  {
    for ( i = 0; i < 6; ++i )
    {
      v5 = dword_182AFD[6 * v3 + i];
      if ( v5 == v7 )
      {
        *a2 = v3;
        result = 1;
        *a3 = i;
        return result;
      }
      if ( !v5 && Random_1247A0((int16_t)++v8) == 1 )
      {
        *a2 = v3;
        *a3 = i;
      }
    }
    ++v3;
  }
  return v7 == -1;
}
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BBDC9) --------------------------------------------------------
void sub_BBDC9()
{
  int16_t v0; // bx
  int16_t k; // si
  int v2; // eax
  unsigned int v3; // eax
  unsigned int v4; // edx
  int v5; // ecx
  unsigned int v6; // eax
  int v7; // edi
  int v8; // edx
  int v9; // eax
  int v10; // eax
  int v11; // [esp+0h] [ebp-10h]
  int16_t j; // [esp+8h] [ebp-8h]
  int16_t i; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < 6; ++i )
  {
    v0 = 0;
    for ( j = 0; j < 6; ++j )
    {
      for ( k = 0; k < 6; ++k )
      {
        v2 = j + 1;
        if ( v2 < 6 && k + 1 < 6 )
        {
          v11 = 6 * v2;
          v3 = 4 * k;
          v4 = v3 + v11 * 4;
          v5 = 19 * dword_182B01[v3 / 4 + v11];
          v6 = 24 * j + v3;
          if ( (uint8_t)byte_17EB4B[19 * *(int *)((char *)dword_182AFD + v6)] > (uint8_t)byte_17EB4B[v5]
            && *(int *)((char *)dword_182AFD + v6)
            && *(int *)((char *)dword_182B01 + v4) )
          {
            v0 = *(_WORD *)((char *)dword_182AFD + v6);
            *(int *)((char *)dword_182AFD + v6) = *(int *)((char *)dword_182B01 + v4);
            *(int *)((char *)dword_182B01 + v4) = v0;
          }
          v7 = 4 * k;
          v8 = v7 + 24 * (j + 1);
          v9 = v7 + 24 * j;
          if ( (uint8_t)byte_17EB4B[19 * *(int *)((char *)dword_182AFD + v9)] > (uint8_t)byte_17EB4B[19 * *(int *)((char *)dword_182AFD + v8)]
            && *(int *)((char *)dword_182AFD + v9)
            && *(int *)((char *)dword_182AFD + v8) )
          {
            v0 = *(_WORD *)((char *)dword_182AFD + v9);
            *(int *)((char *)dword_182AFD + v9) = *(int *)((char *)dword_182AFD + v8);
            *(int *)((char *)dword_182AFD + v8) = v0;
          }
          v10 = 24 * j + 4 * k;
          if ( (uint8_t)byte_17EB4B[19 * *(int *)((char *)dword_182AFD + v10)] > (uint8_t)byte_17EB4B[19 * *(int *)((char *)dword_182B01 + v10)]
            && *(int *)((char *)dword_182AFD + v10) )
          {
            if ( *(int *)((char *)dword_182B01 + v10) )
            {
              v0 = *(_WORD *)((char *)dword_182AFD + v10);
              *(int *)((char *)dword_182AFD + v10) = *(int *)((char *)dword_182B01 + v10);
              *(int *)((char *)dword_182B01 + v10) = v0;
            }
          }
        }
      }
    }
    if ( !v0 )
      break;
  }
}
// 182AFD: using guessed type int dword_182AFD[];
// 182B01: using guessed type int dword_182B01[];


//----- (000BBF5E) --------------------------------------------------------
int sub_BBF5E()
{
  int v0; // edx
  int16_t v1; // bx
  int16_t i; // cx
  int v3; // eax

  v0 = 0;
  v1 = 0;
  while ( 1 )
  {
    for ( i = 0; i < 6; ++i )
    {
      v3 = 24 * v1 + 4 * i;
      if ( *(int *)((char *)dword_182AFD + v3) == 3
        || *(int *)((char *)dword_182AFD + v3) == 14
        || *(int *)((char *)dword_182AFD + v3) == 40
        || *(int *)((char *)dword_182AFD + v3) == 41 )
      {
        ++v0;
      }
    }
    if ( ++v1 >= 6 )
      return v0;   /* wave 181: tail loc_BA904 `mov     eax, edx` */
  }
}
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BBFAE) --------------------------------------------------------
int sub_BBFAE(int result, _WORD *a2, int16_t *a3)
{
  int16_t i; // cx
  int16_t v4; // si
  int v5; // esi
  int16_t v6; // [esp+4h] [ebp-4h]

  v6 = 1000;
  if ( (result & 0x8000u) == 0 )
  {
    *a2 = 0;
    result = 0;
    *a3 = 0;
    do
    {
      for ( i = 0; i < 6; ++i )
      {
        v4 = dword_182AFD[6 * (int16_t)result + i];
        if ( v4 == 3 || v4 == 14 || v4 == 40 || v4 == 41 )
        {
          *a2 = result;
          v6 = 0;
          *a3 = i;
        }
        else
        {
          v5 = 19 * v4;
          if ( *(int *)((char *)&dword_17EB45 + v5) < v6 )
          {
            *a2 = result;
            *a3 = i;
            v6 = *(_WORD *)((char *)&dword_17EB45 + v5);
          }
        }
      }
      ++result;
    }
    while ( (int16_t)result < 6 );
  }
  return result;
}
// 17EB45: using guessed type int dword_17EB45;
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BC05E) --------------------------------------------------------
int sub_BC05E( int a1, int a2, int a3, int a4)
{
  int16_t v6; // ax
  int v7; // edi
  int v8; // ebx
  int v9; // edx
  int result; // eax
  int v11; // [esp+4h] [ebp-Ch] BYREF
  int v12; // [esp+8h] [ebp-8h]
  int v13; // [esp+Ch] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v11 = -1;
  v13 = -1;
  v6 = sub_BBF5E();
  v7 = (a1 + v6) % 4;
  if ( a3 >= 36 )
  {
    sub_BBFAE(a2, &v11, (int16_t *)&v13);
LABEL_19:
    if ( a2 < 0 )
    {
      result = a2;
      if ( a2 == -3 )
      {
        switch ( (int16_t)(v7 + 1) % 4 )
        {
          case 0:
            result = (int16_t)v13;
            dword_182AFD[6 * (int16_t)v11 + (int16_t)v13] = 3;
            break;
          case 2:
            result = 24 * (int16_t)v11;
            *(int *)((char *)&dword_182AFD[(int16_t)v13] + result) = 40;
            break;
          case 3:
            result = (int16_t)v13;
            dword_182AFD[6 * (int16_t)v11 + (int16_t)v13] = 41;
            break;
          default:
            result = (int16_t)v13;
            dword_182AFD[6 * (int16_t)v11 + (int16_t)v13] = 14;
            break;
        }
      }
      else if ( a2 == -1 )
      {
        result = (int16_t)v13;
        dword_182AFD[6 * (int16_t)v11 + (int16_t)v13] = 8;
      }
    }
    else
    {
      result = (int16_t)v13;
      dword_182AFD[6 * (int16_t)v11 + (int16_t)v13] = a2;
    }
    return result;
  }
  if ( a4 == 1 )
  {
    sub_BEBAE(a3, &v11, &v13);
    goto LABEL_19;
  }
  v12 = 0;
  v8 = 0;
  do
  {
    v9 = 0;
    do
    {
      if ( !dword_182AFD[6 * (int16_t)v8 + (int16_t)v9] && Random_1247A0((int16_t)++v12) == 1 )
      {
        v11 = v8;
        v13 = v9;
      }
      ++v9;
    }
    while ( (int16_t)v9 < 6 );
    ++v8;
  }
  while ( (int16_t)v8 < 6 );
  if ( (int16_t)v11 == -1 || (int16_t)v13 == -1 && a2 != -3 )
    sub_BBFAE(a2, &v11, (int16_t *)&v13);
  result = (int16_t)v11;
  if ( (int16_t)v11 != -1 )
  {
    result = (int16_t)v13;
    if ( (int16_t)v13 != -1 )
      goto LABEL_19;
  }
  return result;
}
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BC21B) --------------------------------------------------------
_BOOL1 sub_BC21B( int a1)
{
  int v2; // eax
  _BOOL1 result; // al

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  result = 0;
  if ( a1 == 40 || a1 == 8 )
  {
    if ( a1 == 40 )
    {
      v2 = (uint8_t*)colonies_192B18 + 361 * curColony_19F7A8;
      if ( *(_BYTE *)(v2 + 318) || *(_BYTE *)(v2 + 351) )
        return 1;
    }
    if ( a1 == 8 && colonies_192B18[curColony_19F7A8].buildings[41] )
      return 1;
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BC27F) --------------------------------------------------------
int sub_BC27F( int a1)
{
  int16_t i; // dx
  int v2; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  for ( i = 0; i < 10; ++i )
  {
    if ( a1 == word_19F99C[i] )
    {
      word_19F99C[i] = 0;
      if ( word_19F99E[i] )
      {
        v2 = 0;
        do
        {
          ++v2;
          word_19F99C[i] = word_19F99E[i];
        }
        while ( (int16_t)v2 < 9 );
        word_19F9AE = -1;
      }
    }
  }
  redrawBackground_182ACA = 1;
  return sub_BC30B((int16_t)curColony_19F7A8, 0);
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F99C: using guessed type int16_t word_19F99C[];
// 19F99E: using guessed type int16_t word_19F99E[8];
// 19F9AE: using guessed type int16_t word_19F9AE;


//----- (000BC2EE) --------------------------------------------------------
char sub_BC2EE( int a1, int16_t *a2)
{
  int v3 = 0; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  LOBYTE(v3) = sub_BC21B(a1);
  if ( !(_BYTE)v3 )
  {
    v3 = *a2;
    word_19F99C[v3] = a1;
    ++*a2;
  }
  return v3;
}
// 19F99C: using guessed type int16_t word_19F99C[];


//----- (000BC30B) --------------------------------------------------------
int sub_BC30B(int a1, int a2)
{
  int16_t v2; // si
  int16_t v3; // di
  int16_t v4; // bx
  int v5; // eax
  int16_t i; // di
  int16_t v7; // cx
  int16_t j; // si
  int16_t k; // di
  int v10; // eax
  int16_t v11; // dx
  int v12; // edx
  int v13; // eax
  int v14; // edx
  int v15; // eax
  int v16; // edx
  int16_t v18; // [esp+0h] [ebp-30h]
  _DWORD v19[2]; // [esp+4h] [ebp-2Ch]
  int v20; // [esp+Ch] [ebp-24h]
  int v21; // [esp+10h] [ebp-20h]
  int v22; // [esp+14h] [ebp-1Ch]
  int16_t v23; // [esp+18h] [ebp-18h] BYREF
  int16_t v24; // [esp+1Ch] [ebp-14h] BYREF
  int v25; // [esp+20h] [ebp-10h]
  int v26; // [esp+24h] [ebp-Ch]
  char v27; // [esp+28h] [ebp-8h]
  char v28; // [esp+2Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_30 (word ptr): read as a word */
  v18 = a1;   /* wave 181: v18 saved by the prologue (push eax) */
  v28 = a2;
  v21 = GetRandomSeed_12484C();
  v2 = 0;
  SetRandomSeed_124820(v18);
  v3 = 0;
  memset(dword_182AFD, 0, 144);
  v26 = 0;
  memset(word_19F99C, -1, 20);
  do
  {
    if ( *(_BYTE *)(v3 + (uint8_t*)colonies_192B18 + 361 * v18 + 310) && (v28 && v2 < 18 || !v28) )
    {
      if ( byte_17EB4B[19 * v3] == 7 )
      {
        if ( !sub_BC21B(v3) )
        {
          v5 = (int16_t)v26++;
          word_19F99C[v5] = v3;
        }
      }
      else
      {
        v4 = v2;
        v20 = v18;
        ++v2;
        sub_BC05E(v18, v3, v4, v28);
      }
    }
    ++v3;
  }
  while ( v3 < 49 );
  for ( i = 0; i < colonies_192B18[v18].population / 3 + 1; ++i )
  {
    if ( v2 < 36 && (v28 == 1 && v2 < 18 || !v28) )
      sub_BC05E(v18, -3, v2++, v28);
  }
  sub_BBDC9();
  if ( !v28 )
  {
    v7 = 0;
    v19[0] = 0xE0003;   /* wave 181: off_BA77C = words 3, 14 (no relocation) */
    v19[1] = 2687016;
    do
    {
      if ( sub_BBD37(*((int16_t *)v19 + v7 % 4), &v24, &v23) )
      {
        v27 = 0;
        for ( j = 1; j > -2 && !v27; --j )
        {
          for ( k = 1; k > -2 && !v27; --k )
          {
            v10 = v24 - j;
            if ( v10 < 0 )
              LOWORD(v10) = 0;
            if ( (int16_t)v10 <= 5 )
              v11 = v10;
            else
              v11 = 5;
            v22 = v11;
            v20 = 24 * v11;
            if ( dword_182AFD[7 * v11] && Random_1247A0(3u) == 1 || Random_1247A0(3u) == 1 )
            {
              v12 = 24 * v11;
              v13 = v12 + 4 * (int16_t)v22;
              LOWORD(v12) = *(_WORD *)((char *)dword_182AFD + v13);
              v25 = v12;
              v20 = 24 * v24;
              v14 = v20 + 4 * v23;
              *(int *)((char *)dword_182AFD + v13) = *(int *)((char *)dword_182AFD + v14);
              v27 = 1;
              *(int *)((char *)dword_182AFD + v14) = (int16_t)v25;
            }
          }
        }
      }
      ++v7;
    }
    while ( v7 < 8 );
    if ( sub_BBD37(9, &v24, &v23) && dword_182B19 )
    {
      v15 = 4 * v23 + 24 * v24;
      v16 = (int16_t)dword_182B19;
      dword_182B19 = *(int *)((char *)dword_182AFD + v15);
      *(int *)((char *)dword_182AFD + v15) = v16;
    }
  }
  sub_B6099();
  if ( v28 )
    sub_B6932();
  else
    sub_B6977();
  return SetRandomSeed_124820(v21);
}
// BC4AA: conditional instruction was optimized away because dx.2<6
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182AFD: using guessed type int dword_182AFD[];
// 182B19: using guessed type int dword_182B19;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F99C: using guessed type int16_t word_19F99C[];


//----- (000BC5D8) --------------------------------------------------------
int16_t GetColonyGridPoint_BC5D8( int a1, int a2, int a3)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  return word_182C9C[28 * a1 + 4 * a2 + 2 * a3];
}
// 182C9C: using guessed type int16_t word_182C9C[];


//----- (000BC5F2) --------------------------------------------------------
int16_t GetColonyGridCell_BC5F2( int a1, int a2, int16_t *a3, int16_t *a4)
{
  int16_t v4; // di
  int16_t result; // ax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = a1 + 1;
  *a3 = GetColonyGridPoint_BC5D8(a1, a2, 0);
  a3[1] = GetColonyGridPoint_BC5D8(v4, a2, 0);
  a3[2] = GetColonyGridPoint_BC5D8(v4, a2 + 1, 0);
  a3[3] = GetColonyGridPoint_BC5D8(a1, a2 + 1, 0);
  *a4 = GetColonyGridPoint_BC5D8(a1, a2, 1);
  a4[1] = GetColonyGridPoint_BC5D8(v4, a2, 1);
  a4[2] = GetColonyGridPoint_BC5D8(v4, a2 + 1, 1);
  result = GetColonyGridPoint_BC5D8(a1, a2 + 1, 1);
  a4[3] = result;
  return result;
}


//----- (000BC6A5) --------------------------------------------------------
void sub_BC6A5(int16_t *a1, int16_t *a2, int16_t *a3, int16_t *a4, int16_t *a5, int16_t *a6)
{
  int16_t v6; // si
  int16_t v7; // si
  int16_t *v8; // esi
  int16_t v9; // si
  int16_t *v10; // esi
  int16_t v11; // si
  int16_t v12; // si
  int16_t v13; // si
  int16_t *v14; // [esp+0h] [ebp-10h]
  int16_t *v15; // [esp+4h] [ebp-Ch]
  int16_t v16; // [esp+Ch] [ebp-4h]

  v6 = *a1;
  *a3 = *a1;
  *a5 = v6;
  v7 = *a2;
  *a4 = *a2;
  v16 = 1;
  *a6 = v7;
  while ( 1 )
  {
    v8 = &a1[v16];
    if ( *v8 <= *a3 )
      v9 = *v8;
    else
      v9 = *a3;
    *a3 = v9;
    v10 = &a2[v16];
    if ( *v10 <= *a4 )
      v11 = *v10;
    else
      v11 = *a4;
    *a4 = v11;
    v14 = &a1[v16];
    if ( *v14 >= *a5 )
      v12 = *v14;
    else
      v12 = *a5;
    *a5 = v12;
    v15 = &a2[v16];
    if ( *v15 >= *a6 )
      v13 = *v15;
    else
      v13 = *a6;
    ++v16;
    *a6 = v13;
    if ( v16 >= 4 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xBC762 je epilog funkce */
  }
}


//----- (000BC768) --------------------------------------------------------
_BOOL1 sub_BC768( int a1, int a2, int a3, int a4)
{
  int16_t v4; // di
  int16_t v5; // si
  int16_t v8[4]; // [esp+8h] [ebp-10h] BYREF
  int16_t v9[4]; // [esp+10h] [ebp-8h] BYREF

  a1 = (int16_t)a1;   /* BC7BF movsx eax, [ebp+var_14] (push eax): the callers pass junk in the high word */
  a2 = (int16_t)a2;   /* BC7BA movsx edx, [ebp+var_18] (push edx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 0;
  v5 = 0;
  GetColonyGridCell_BC5F2(a3, a4, v8, v9);
  do
  {
    if ( sub_EB4DD(a1, a2, v8[v5], v9[v5], v8[(v5 + 1) % 4], v9[(v5 + 1) % 4], v8[(v5 + 2) % 4], v9[(v5 + 2) % 4]) > 0 )
      ++v4;
    ++v5;
  }
  while ( v5 < 4 );
  return v4 == 4;
}


//----- (000BC7E3) --------------------------------------------------------
char sub_BC7E3(int16_t *a1)
{
  int16_t i; // cx
  int v2; // ebx
  int v3; // eax
  char result; // al

  for ( i = 0; i < 6; ++i )
  {
    v2 = 0;
    do
    {
      sub_BC811(i, v2);
      TogglePagesWithAudio_1077D(0, (int16_t)v2, v2, a1);
      ++v2;
      result = DebugPause_6497C();
    }
    while ( (int16_t)v2 < 6 );
  }
  return result;
}


//----- (000BC811) --------------------------------------------------------
void sub_BC811( int a1, int a2)
{
  int16_t v3[4]; // [esp+0h] [ebp-10h] BYREF
  int16_t v4[4]; // [esp+8h] [ebp-8h] BYREF

  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  GetColonyGridCell_BC5F2(a1, a2, v4, v3);
  sub_C5E2D((int)v4, (int)v3, 1, 2);
  DisableClipping_12B65C();   /* wave 184: BC856 -> BC85B */
}


//----- (000BC866) --------------------------------------------------------
int sub_BC866(int a1, int a2, int a3)
{
  return (dword_182E2C[14 * a1 + 14 + 2 * a2 + a3] + dword_182E24[14 * a1 + 2 * a2 + a3]) / 2;
}
// 182E24: using guessed type int dword_182E24[];
// 182E2C: using guessed type int dword_182E2C[96];


//----- (000BC8A6) --------------------------------------------------------
int sub_BC8A6(int a1, int a2)
{
  int v3; // eax

  v3 = 6 * a2;
  if ( a2 % 2 )
    return v3 + 5 - a1;
  else
    return a1 + v3;
}


//----- (000BC8DF) --------------------------------------------------------
int sub_BC8DF(int a1)
{
  int16_t v1; // ax

  switch ( colonies_192B18[a1].colonyType )
  {
    case 0xFF:
      v1 = 12;
      break;
    case 0:
      v1 = 600;
      break;
    case 1:
      v1 = 601;
      break;
    case 2:
      v1 = 602;
      break;
    default:
      v1 = 602;
      break;
  }
  return GetEString_CDF5C(v1);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BC928) --------------------------------------------------------
void sub_BC928()
{
  word_182AB9 = 0;
}
// 182AB9: using guessed type int16_t word_182AB9;


//----- (000BC932) --------------------------------------------------------
char sub_BC932( int a1)
{
  int16_t i; // ax
  int v4; // edx

  for ( i = 0; ; ++i )
  {
    v4 = 361 * a1 + (uint8_t*)colonies_192B18;
    if ( i >= *(uint8_t *)(v4 + 10) )
      break;
    if ( (*(_DWORD *)(v4 + 4 * i + 12) & 0xF) == 8 )
      return 1;
  }
  return 0;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BC972) --------------------------------------------------------
int16_t sub_BC972( int a1, int a2, int a3, int a4, int a5, int a6)
{
  int16_t i; // bx
  int16_t v8; // ax
  unsigned int v9; // eax

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  word_19F9FA = 0;
  for ( i = 0; i < colonies_192B18[a1].population; ++i )
  {
    v8 = GetColonistOwner_BADCC(a1, i);
    if ( (players_197F98[v8].picture != a4
       || (colonies_192B18[a1].colonists[i] & 0xF) != v8)
      && a4 != -1 )
    {
      v9 = colonies_192B18[a1].colonists[i] & 0xF;
      if ( v9 < 0xE || v9 != a4 )
        continue;
    }
    if ( ((uint16_t)GetColonistKind_BCACF(a1, i) == a3 || a3 == -1)
      && (colonies_192B18[a1].colonists[i] << 23 >> 30 == a2 || a2 == -1)
      && (colonies_192B18[a1].colonists[i] << 21 >> 31 == a6 || a6 == -1)
      && (*(_BYTE *)(361 * a1 + (uint8_t*)colonies_192B18 + 4 * i + 13) & 2) != 0 )
    {
      ++word_19F9FA;
    }
  }
  return word_19F9FA;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F9FA: using guessed type int16_t word_19F9FA;


//----- (000BCACF) --------------------------------------------------------
int GetColonistKind_BCACF( int a1, int a2)
{
  int v2; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = colonies_192B18[a1].colonists[a2] & 0xF;
  if ( v2 == 9 )
    return 3;
  if ( v2 == 8 )
    return 4;
  return 2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BCB07) --------------------------------------------------------
/* wave 182: jumps into the tail of sub_BCB4B - sub_B4EF6 with ebx = 0 */
int sub_BCB07(int a1)
{
  a1 = (int16_t)a1;
  return sub_B4EF6(
           (int16_t)curColony_19F7A8,
           a1,
           0,
           310,
           (int16_t)(30 * a1 + 62),
           510,
           1,
           (int)&unk_19F888 + 84 * a1,
           &word_19F9D4[a1],
           &word_19F9DA[a1],
           &word_19F9E0[a1]);
}


//----- (000BCB4B) --------------------------------------------------------
int sub_BCB4B( int a1)
{
  return sub_B4EF6(
           curColony_19F7A8,
           a1,
           1,
           310,
           30 * a1 + 62,
           510,
           1,
           (int)&unk_19F888 + 84 * a1,
           &word_19F9D4[a1],
           &word_19F9DA[a1],
           &word_19F9E0[a1]);
}
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F9D4: using guessed type _WORD word_19F9D4[3];
// 19F9DA: using guessed type int16_t word_19F9DA[3];
// 19F9E0: using guessed type int16_t word_19F9E0[];


//----- (000BCBA0) --------------------------------------------------------
/* wave 182: jumps into the tail of sub_BCB4B - sub_B4EF6 with ebx = 3 */
int sub_BCBA0(int a1)
{
  a1 = (int16_t)a1;
  return sub_B4EF6(
           (int16_t)curColony_19F7A8,
           a1,
           3,
           310,
           (int16_t)(30 * a1 + 62),
           510,
           1,
           (int)&unk_19F888 + 84 * a1,
           &word_19F9D4[a1],
           &word_19F9DA[a1],
           &word_19F9E0[a1]);
}


//----- (000BCBE6) --------------------------------------------------------
/* wave 182: jumps into the tail of sub_BCB4B - sub_B4EF6 with ebx = 4 */
int sub_BCBE6(int a1)
{
  a1 = (int16_t)a1;
  word_182AB7 = curColony_19F7A8;
  return sub_B4EF6(
           (int16_t)curColony_19F7A8,
           a1,
           4,
           310,
           (int16_t)(30 * a1 + 62),
           510,
           1,
           (int)&unk_19F888 + 84 * a1,
           &word_19F9D4[a1],
           &word_19F9DA[a1],
           &word_19F9E0[a1]);
}
// 182AB7: using guessed type int16_t word_182AB7;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BCC3D) --------------------------------------------------------
int sub_BCC3D()
{
  int16_t i; // dx
  int result; // eax

  for ( i = 0; i < 3; ++i )
  {
    if ( byte_182ABB )
    {
      if ( byte_182ABB == 1 )
        result = sub_BCC6D(i);
    }
    else
    {
      result = sub_BCB4B(i);
    }
  }
  return result;
}
// 182ABB: using guessed type char byte_182ABB;


//----- (000BCC6D) --------------------------------------------------------
int sub_BCC6D( int a1)
{
  _BYTE *v2; // eax
  int16_t v3; // dx
  int result; // eax

  v2 = (_BYTE *)GetEString_CDF5C(12);
  v3 = AddHiddenField_11438B(310, 30 * a1 + 60, 510, 30 * a1 + 88, v2, 0);
  result = a1;
  word_19F9E0[a1] = v3;
  return result;
}
// 19F9E0: using guessed type int16_t word_19F9E0[];


//----- (000BCD70) --------------------------------------------------------
/* wave 182: loc_BCD8B (0xBCD8B) - text of the selected worker; sub_BD840
   calls it directly, so it is a function of its own. */
int sub_BCD8B(void)
{
  char v10[500]; // [ebp-1F4h]
  int16_t v1; // ax
  char *v2; // eax
  int result; // eax
  int16_t v4; // ax
  int v5; // eax
  int v6; // [esp-210h] [ebp-210h]
  int v7; // [esp-20Ch] [ebp-20Ch]
  int v8; // [esp-208h] [ebp-208h]
  int v9; // [esp-204h] [ebp-204h]

  result = word_182ABC;
  if ( word_182ABC != -1 )
  {
    if ( language_199CAE == 4 )
    {
      v4 = GetColonistKind_BCACF(curColony_19F7A8, word_182ABC);
      v9 = sub_BB147(v4);
      v8 = sub_BB121((colonies_192B18[curColony_19F7A8].colonists[word_182ABC] & 0x400) != 0);
      v7 = sub_BAE1A(curColony_19F7A8, word_182ABC);
      v5 = GetJobName_BB0F0((uint16_t)(*(_WORD *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8 + 4 * word_182ABC + 12) << 7) >> 14);
    }
    else
    {
      v9 = GetJobName_BB0F0((uint16_t)(*(_WORD *)(361 * curColony_19F7A8 + (uint8_t*)colonies_192B18 + 4 * word_182ABC + 12) << 7) >> 14);
      v1 = GetColonistKind_BCACF(curColony_19F7A8, word_182ABC);
      v8 = sub_BB147(v1);
      v7 = sub_BAE1A(curColony_19F7A8, word_182ABC);
      v5 = sub_BB121((colonies_192B18[curColony_19F7A8].colonists[word_182ABC] & 0x400) != 0);
    }
    v6 = v5;
    v2 = (char *)GetEString_CDF5C(76);
    sprintf(v10, v2, (char *)(intptr_t)v6, (char *)(intptr_t)v7, (char *)(intptr_t)v8, (char *)(intptr_t)v9);
    SetFontEffectColors_120DED(80, 80);
    SetColonyFont_BB04E(3u);
    return PrintBottomMessage_BD727((int)v10);
  }
  return result;
}


//----- (000BCD70) --------------------------------------------------------
int sub_BCD70(void)
{
  sub_BCB07(0);
  sub_BCB07(1);
  sub_BCB07(2);
  return sub_BCD8B();
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ABC: using guessed type int16_t word_182ABC;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199CAE: using guessed type char language_199CAE;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BCE5E) --------------------------------------------------------
void sub_BCE5E()
{
  sub_BCE7E(3);
  sub_BCE7E(0);
  sub_BCE7E(1);
  sub_BCE7E(2);
}


//----- (000BCE7E) --------------------------------------------------------
void sub_BCE7E(int a1)
{
  int16_t v1; // dx
  int16_t v2; // cx

  if ( a1 == 3 )
  {
    v1 = -1;
    v2 = -3;
  }
  else
  {
    v2 = -1;
    v1 = a1;
  }
  sub_B55A3(curColony_19F7A8, a1, 128, v2 + 30 * v1 + 65, 301, 20);
}
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BCEA2) --------------------------------------------------------
int sub_BCEA2(int a1, int a2, int a3, unsigned int a4)
{
  char *v5; // eax
  int v6; // esi
  int v7; // eax
  int v8; // ebx
  int v9; // eax
  int v10; // kr00_4
  int v11; // ebx
  int v12; // eax
  char *v13; // eax
  int64_t v14; // rax
  int16_t v15; // bx
  int v16; // eax
  int v17; // esi
  int v18; // ebx
  int v19 = 0; // esi
  _BYTE *v21; // [esp-8h] [ebp-218h]
  int v22; // [esp+0h] [ebp-210h]
  _BYTE v23[504]; // [esp+4h] [ebp-20Ch] BYREF   /* wave 183: grown to the stack slot (was [500]) */
  int v24; // [esp+1FCh] [ebp-14h]
  unsigned int v25; // [esp+200h] [ebp-10h]
  char *v26; // [esp+204h] [ebp-Ch]
  int v27; // [esp+208h] [ebp-8h]
  int v28; // [esp+20Ch] [ebp-4h]

  v22 = a1;   /* wave 181: v22 saved by the prologue (push eax) */
  v25 = a4;
  v5 = (char *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8);
  v6 = *(int16_t *)&v5[2 * v22 + 304];
  LOWORD(v5) = *v5;
  word_182AB9 = 0;
  v26 = v5;
  if ( a4 != 2 )
    sub_BCEA2(v22, a2, a3, 2);
  SetFontEffectColors_120DED(80, 80);
  SetColonyFont_BB04E(3u);
  if ( word_182AB9 )
  {
    word_182AB9 = 0;
    v28 = 0;
    if ( v6 > 0 )
    {
      v24 = 3753 * (int16_t)v26;
      v11 = GetCurrentPlayerJobIcon_BB5DB(v22, *(uint8_t *)(v24 + (uint8_t*)players_197F98 + 37));
      v12 = GetCurrentPlayerJobIcon_BB5DB(v22, *(uint8_t *)(v24 + (uint8_t*)players_197F98 + 37));
      FlicDraw_12A478(a2 * (30 - word_182AB9), 479 - *(_WORD *)(v12 + 2), v11);
      v13 = (char *)GetEString_CDF5C(124);
      v14 = sprintf(v23, v13, v6);
      SetFontEffectColors_120DED(80, 80);   /* wave 182: 0xBD039 edx = 50h, sprintf_ keeps it */
      SetFontStyleShadow_120CCB(3, (int)&unk_182C2E);
      SetFontColors2_120EB9((int)&unk_182C26);
      SetFontColors3_120F07((int)&unk_182C46);
      WORD2(v14) = 479 - *(_WORD *)(GetCurrentPlayerJobIcon_BB5DB(v22, *(uint8_t *)(v24 + (uint8_t*)players_197F98 + 37)) + 2);
      v28 = 3;
      Print_1212B3((30 - word_182AB9) * (a2 + 1), SWORD2(v14), (int)v23);
    }
  }
  else
  {
    v28 = 0;
    v27 = a2;
    while ( 1 )
    {
      v10 = v25;   /* wave 182: 0xBCF3E switches on a4 in every pass */
      if ( (int16_t)v28 >= v6 )
        break;
      if ( v25 <= 3 )
      {
        switch ( v10 )
        {
          case 0:
            v24 = 3753 * (int16_t)v26;
            v8 = GetCurrentPlayerJobIcon_BB5DB(v22, *(uint8_t *)(v24 + (uint8_t*)players_197F98 + 37));
            v9 = GetCurrentPlayerJobIcon_BB5DB(v22, *(uint8_t *)(v24 + (uint8_t*)players_197F98 + 37));
            v7 = FlicDraw_12A478(v27 * (30 - word_182AB9), 479 - *(_WORD *)(v9 + 2), v8);
            break;
          case 1:
          case 2:
          case 3:
            break;
        }
      }
      ++v27;
      ++v28;
    }
  }
  if ( v25 )
  {
    if ( v25 <= 1 )
    {
      if ( (int16_t)v28 <= 0 )
      {
        word_182AF9[v22] = -1000;
      }
      else
      {
        v21 = (_BYTE *)GetEString_CDF5C(12);
        v15 = (30 - word_182AB9) * (a2 + v28) - 1;
        v16 = GetCurrentPlayerJobIcon_BB5DB(v22, players_197F98[(int16_t)v26].picture);
        word_182AF9[v22] = AddHiddenField_11438B(a2 * (30 - word_182AB9), 479 - *(_WORD *)(v16 + 2), v15, 479, v21, 0);
      }
    }
    else if ( v25 == 2 )
    {
      v17 = *(int16_t *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8 + 2 * ((v22 + 1) % 2) + 304) + v6;
      if ( v17 <= 1 )
        v18 = 1;
      else
        v18 = v17;
      if ( 260 / v18 <= 1 )
      {
        LOWORD(v19) = 1;
      }
      else
      {
        if ( v17 <= 1 )
          v17 = 1;
        v19 = 260 / v17;
      }
      if ( (int16_t)v19 >= 30 )
        word_182AB9 = 0;
      else
        word_182AB9 = 30 - v19;
    }
  }
  return a2 + (int16_t)v28;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182AB9: using guessed type int16_t word_182AB9;
// 182AF9: using guessed type int16_t word_182AF9[2];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BD1FB) --------------------------------------------------------
int sub_BD1FB()
{
  int v0; // edi
  int v1; // edx
  int v2; // esi
  int result; // eax
  int v4; // [esp+0h] [ebp-4h]

  v0 = 0;
  v1 = 0;
  v2 = 0;
  v4 = 0;
  do
  {
    result = sub_BCEA2(v2, v1, v0, 0);
    v1 = result;
    if ( result > v4 )
    {
      v4 = result;
      ++v0;
    }
    ++v2;
  }
  while ( v2 < 2 );
  return result;
}


//----- (000BD236) --------------------------------------------------------
int sub_BD236()
{
  int v0; // edi
  int v1; // edx
  int v2; // esi
  int result; // eax
  int v4; // [esp+0h] [ebp-4h]

  v0 = 0;
  v1 = 0;
  v2 = 0;
  v4 = 0;
  do
  {
    result = sub_BCEA2(v2, v1, v0, 1u);
    v1 = result;
    if ( result > v4 )
    {
      v4 = result;
      ++v0;
    }
    ++v2;
  }
  while ( v2 < 2 );
  return result;
}


//----- (000BD26C) --------------------------------------------------------
int DrawColonyLeaderInfo_BD26C()
{
  int result; // eax
  int v1; // eax
  int v2; // eax
  int v3; // eax
  char *v4; // eax
  _BYTE *v5; // ebx
  int v6; // [esp-4h] [ebp-1F8h]
  _BYTE v7[500]; // [esp+0h] [ebp-1F4h] BYREF

  result = *(char *)(((uint8_t*)stars_19306C) + 113 * curColonyStar_19F7B8 + currentPlayer_19999C + 66);
  if ( result != -1 )
  {
    dword_192EE4 = LbxCacheLoad_127C27((int)aBuffer0Lbx_5, 0, lbxCachePool_193174);
    RemapPicture_133C9C(dword_192EE4, 0);
    v1 = LoadColonyGraphic_BBA8E(33);
    FlicDraw_12A478(544, 351, v1);
    v2 = LoadColonyGraphic_BBA8E(30);
    FlicDraw_12A478(550, 357, v2);
    SetFontEffectColors_120DED(80, 80);
    SetFontStyleShadow_120CCB(2, (int)&unk_182C2E);
    SetFontColors2_120EB9((int)&unk_182C26);
    SetFontColors3_120F07((int)&unk_182C46);
    v3 = leaders_1930DC + 59 * *(char *)(currentPlayer_19999C + 113 * curColonyStar_19F7B8 + ((uint8_t*)stars_19306C) + 66);
    if ( *(char *)(v3 + 55) <= 0 )
    {
      ShadeRect_1298DE(550, 433, 623, 442);
      v5 = (_BYTE *)(59 * *(char *)(113 * curColonyStar_19F7B8 + ((uint8_t*)stars_19306C) + currentPlayer_19999C + 66) + leaders_1930DC);
    }
    else
    {
      v6 = *(char *)(v3 + 55);
      v4 = (char *)GetEString_CDF5C(285);
      v5 = v7;
      sprintf(v7, v4, v6);
    }
    return PrintCentered_1210FD(586, 433, (int)v5);
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192EE4: using guessed type int dword_192EE4;
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 193174: using guessed type int lbxCachePool_193174;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7B8: using guessed type int curColonyStar_19F7B8;


//----- (000BD3C1) --------------------------------------------------------
int sub_BD3C1()
{
  return sub_B53B6(curColony_19F7A8, 310, 33, 510);
}
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BD3E3) --------------------------------------------------------
void sub_BD3E3()
{
  int v0; // eax
  int v1; // eax

  if ( redrawBackground_182ACA )
  {
    ShadeRect_1298DE(0, 0, 640, 150);
    if ( (int16_t)FindPickedColonist_B9AD7(curColony_19F7A8) == -1 )
      v0 = 3;
    else
      v0 = 4;
    v1 = LoadColonyGraphic_BBA8E(v0);
    FlicDraw_12A478(0, 0, v1);
  }
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BD434) --------------------------------------------------------
int DrawColonyTitle_BD434()
{
  int v0; // esi
  int v1; // edi
  char *v2; // eax
  int64_t v3; // rax
  char *v4; // eax
  uint8_t v5; // al
  uint8_t v6; // al
  int16_t v7; // ax
  uint8_t v8; // al
  int v9; // eax
  int v10; // edx
  int v11; // ecx
  int v12; // ecx
  char *v13; // eax
  int64_t v14; // rax
  int v16; // [esp-8h] [ebp-70h]
  int16_t *v17; // [esp-4h] [ebp-6Ch]
  int16_t *v18; // [esp-4h] [ebp-6Ch]
  _BYTE v19[104]; // [esp+0h] [ebp-68h] BYREF

  v0 = 0;
  v1 = 0;
  if ( colonies_192B18[curColony_19F7A8].prisonerPolicy )
  {
    v17 = GetPlanetName_77B28(curColonyPlanet_19F7BC);
    v16 = sub_BC8DF(curColony_19F7A8);
    v2 = (char *)GetEString_CDF5C(97);
    v3 = sprintf(v19, v2, (char *)(intptr_t)v16, v17);
    SetFontEffectColors_120DED((int16_t)(80), 80);
    SetFontStyleShadow_120CCB(4, (int)&unk_182C2E);
    SetFontColors2_120EB9((int)&unk_182C26);
    SetFontColors3_120F07((int)&unk_182C46);
  }
  else
  {
    v18 = GetPlanetName_77B28(curColonyPlanet_19F7BC);
    v4 = (char *)GetEString_CDF5C(181);
    sprintf(v19, v4, v18);
    v5 = sub_C5D97(30, 2);
    sub_BB012(4u, v5);
  }
  SetFontCharSpacing_120E8C(2);
  PrintCentered_1210FD(320, 0, (int)v19);
  if ( (((int)*(uint8_t *)(113
                                 * planets_1930D4[colonies_192B18[curColony_19F7A8].planet].star
                                 + ((uint8_t*)stars_19306C)
                                 + 42) >> currentPlayer_19999C)
      & 1) != 0 )
  {
    v6 = sub_C5D97(30, 2);
    sub_BB012(4u, v6);
    SetFontCharSpacing_120E8C(2);
    v7 = 202;
LABEL_10:
    v9 = GetEString_CDF5C(v7);
    Print_1212B3(0, 0, v9);
    goto LABEL_11;
  }
  if ( IsEvent16AtColony_234B8(curColony_19F7A8) )
  {
    v8 = sub_C5D97(30, 2);
    sub_BB012(4u, v8);
    SetFontCharSpacing_120E8C(2);
    v7 = 415;
    goto LABEL_10;
  }
  if ( IsEvent17AtColony_23509(curColony_19F7A8) )
  {
    SetFontEffectColors_120DED(80, 80);
    SetFontStyleShadow_120CCB(4, (int)&unk_182C2E);
    SetFontColors2_120EB9((int)&unk_182C26);
    SetFontColors3_120F07((int)&unk_182C46);
    SetFontCharSpacing_120E8C(2);
    v7 = 426;
    goto LABEL_10;
  }
LABEL_11:
  SetFontEffectColors_120DED(80, 80);
  SetFontStyleShadow_120CCB(4, (int)&unk_182C2E);
  SetFontColors2_120EB9((int)&unk_182C26);
  SetFontColors3_120F07((int)&unk_182C46);
  v10 = 0;
  SetFontCharSpacing_120E8C(3);
  v11 = 361 * curColony_19F7A8;
  do
  {
    v10 += 2;
    v0 += *(int16_t *)(v10 + v11 + (uint8_t*)colonies_192B18 + 178);
    v1 += *(int16_t *)(v10 + v11 + (uint8_t*)colonies_192B18 + 198);
  }
  while ( v10 != 20 );
  v12 = sub_BC972(curColony_19F7A8, -1, -1, -1, -1, -1);
  v13 = (char *)GetEString_CDF5C(424);
  v14 = sprintf(v19, v13, v12 + v0 / 1000, v0 % 1000, v1);
  SetFontStyleShadow_120CCB(2, (int)&unk_182C2E);
  PrintRight_1210B7(638, 3, (int)v19);
  SetFontEffectColors_120DED(80, 80);
  return SetColonyFont_BB04E(3u);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7BC: using guessed type int curColonyPlanet_19F7BC;


//----- (000BD707) --------------------------------------------------------
int sub_BD707()
{
  if ( word_182AC0 == -1 )
    return -1;   /* wave 184: BD711 jz locret_BD433 - eax = -1 */
  return PrintBottomMessage_BD727(TECHNAME_AT(19 * word_182AC0));
}
// BD727: using guessed type int PrintBottomMessage_BD727(_DWORD);
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 182AC0: using guessed type int16_t word_182AC0;


//----- (000BD727) --------------------------------------------------------
int PrintBottomMessage_BD727(int a1)
{
  int16_t v2; // ax

  SetFontEffectColors_120DED(80, 80);
  SetColonyFont_BB04E(3u);
  v2 = MeasureTextWidth_103971(640, a1, 0);
  ShadeRect_1298DE(319 - v2 / 2 - 10, 463, v2 / 2 + 329, 478);
  return PrintCentered_1210FD(319, 467, a1);
}
// 103971: using guessed type int MeasureTextWidth_103971(_DWORD, _DWORD, _DWORD);


//----- (000BD790) --------------------------------------------------------
int sub_BD790()
{
  int result; // eax
  char *v1; // eax
  int v2; // [esp-8h] [ebp-1FCh]
  int v3; // [esp-4h] [ebp-1F8h]
  _BYTE v4[500]; // [esp+0h] [ebp-1F4h] BYREF

  result = word_182ABE;
  if ( word_182ABE != -1 )
  {
    v3 = (int)*(&off_17FFB2 + 3 * word_182ABE + 3);
    v2 = *(int16_t *)((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8 + 2 * word_182ABE + 304);
    v1 = (char *)GetEString_CDF5C(14);
    sprintf(v4, v1, v2, (char *)(intptr_t)v3);
    return PrintBottomMessage_BD727((int)v4);
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17FFB2: using guessed type _UNKNOWN *off_17FFB2;
// 182ABE: using guessed type int16_t word_182ABE;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BD7F2) --------------------------------------------------------
int sub_BD7F2()
{
  int v0; // eax
  int result; // eax
  int v2; // eax

  sub_BD790();
  if ( word_182AC0 != -1 )
  {
    v0 = GetTechName_BB40D(word_182AC0);
    PrintBottomMessage_BD727(v0);
  }
  result = word_182AC2;
  if ( word_182AC2 != -1 && word_182AC4 != -1 )
  {
    v2 = GetBuildingName_BB3DB(dword_182AFD[6 * word_182AC2 + word_182AC4]);
    return PrintBottomMessage_BD727(v2);
  }
  return result;
}
// 182AC0: using guessed type int16_t word_182AC0;
// 182AC2: using guessed type int16_t word_182AC2;
// 182AC4: using guessed type int16_t word_182AC4;
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BD840) --------------------------------------------------------
int sub_BD840()
{
  sub_BD1FB();
  DrawColonyLeaderInfo_BD26C();
  sub_BCE7E(3);
  sub_BCE7E(0);
  sub_BCE7E(1);
  sub_BCE7E(2);
  sub_BCB07(0);
  sub_BCB07(1);
  sub_BCB07(2);
  sub_BCD8B();   /* wave 182: call loc_BCD8B */
  sub_B53B6(curColony_19F7A8, 310, 33, 510);
  DrawColonyTitle_BD434();
  DrawColonyBuildItem_BDD2F();
  if ( byte_182AC8 )
  {
    if ( byte_182AC8 == 1 )
      sub_BF5D4();
  }
  else
  {
    sub_BF615();
  }
  sub_BD790();
  sub_BD707();
  return sub_BE508(word_182AC2, word_182AC4);
}
// 182AC2: using guessed type int16_t word_182AC2;
// 182AC4: using guessed type int16_t word_182AC4;
// 182AC8: using guessed type char byte_182AC8;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BD8F6) --------------------------------------------------------
int sub_BD8F6( int a1)
{
  int v1; // ebx
  int16_t v2; // dx
  int v3; // eax
  int16_t v4; // bx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 361 * a1;
  v2 = GetCurrentBuildCost_E0F95(v1 + (uint8_t*)colonies_192B18);
  v3 = v1 + (uint8_t*)colonies_192B18;
  v4 = *(_WORD *)(v1 + (uint8_t*)colonies_192B18 + 293);
  if ( !v4 )
    return -1;
  if ( *(_WORD *)(v3 + 300) )
    return 0;
  return (v2 - v4) / v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BD947) --------------------------------------------------------
int sub_BD947( int a1)
{
  int v1; // edx
  int16_t v2; // cx
  int16_t v3; // ax
  int v4; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 361 * a1;
  v2 = GetCurrentBuildCost_E0F95(v1 + (uint8_t*)colonies_192B18);
  v3 = *(_WORD *)(v1 + (uint8_t*)colonies_192B18 + 233);
  if ( v3 <= 1 )
    v4 = 1;
  else
    v4 = v3;
  return v2 / v4;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BD988) --------------------------------------------------------
int sub_BD988( int a1, int a2, int a3, int a4, int a5)
{
  int16_t *v5; // edi
  int16_t v6; // si
  int16_t v9; // [esp+8h] [ebp-14h]
  int16_t v10; // [esp+Ch] [ebp-10h] BYREF
  int v11; // [esp+10h] [ebp-Ch] BYREF
  int16_t v12; // [esp+14h] [ebp-8h] BYREF
  int v13; // [esp+18h] [ebp-4h] BYREF

  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a1 = (int16_t)a1;   /* eax spilled to var_18 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  v5 = (int16_t *)GetBuildingPicture_AF6DC(a4, a5, a3);
  v9 = GetColonyGridPoint_BC5D8(a4, a5, 0) - 60;
  v6 = GetColonyGridPoint_BC5D8(a4, a5, 1) - 120;
  CreateBlankPicture_12D8F5(120, 120, dword_19DD8C);
  AddPictureToBitmap_12F7E6((int16_t)-v9, (int16_t)-v6, v5, (int16_t *)dword_19DD8C);
  sub_12F2A2((int16_t *)dword_19DD8C, 240, 255);
  sub_131528((_WORD *)dword_19DD8C, &v10, (int16_t *)&v11, &v12, &v13);
  return FlicDraw_12A478(a1 - v12 / 2 - v10, a2 - v11 - v13, dword_19DD8C);
}
// 19DD8C: using guessed type int dword_19DD8C;


//----- (000BDA57) --------------------------------------------------------
void sub_BDA57()
{
  int16_t v0; // dx
  int16_t v1; // cx

  v0 = GetCurrentBuildCost_E0F95((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8);
  v1 = colonies_192B18[curColony_19F7A8].buildProgress;
  if ( colonies_192B18[curColony_19F7A8].boughtProgress )
    v1 = v0;
  sub_B5ED2(606, 43, v0, v1);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BDAB4) --------------------------------------------------------
void sub_BDAB4( int a1, int a2, int a3)
{
  int16_t v4; // ax
  int16_t *v5; // ebx

  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  if ( a3 == -3 )
  {
    SetWindow_128AB6(517, 17, 639, 158);
    EnableClipping_12B634();
    sub_BD988(579, 106, 14, 5, 5);
LABEL_3:
    DisableClipping_12B65C();
    return;
  }
  if ( byte_17EB4B[19 * a3] != 7 )
  {
    SetWindow_128AB6(517, 17, 639, 158);
    EnableClipping_12B634();
    sub_BD988(579, 106, a3, 5, 5);
    goto LABEL_3;
  }
  v4 = sub_BBBBA(a3);
  v5 = (int16_t *)sub_BBB9F(v4);
  FlicDrawCentered_C5CFF(a1, a2 - 70, v5);
}


//----- (000BDB62) --------------------------------------------------------
void sub_BDB62( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_BDAB4(578, 148, a1);
}


//----- (000BDB79) --------------------------------------------------------
void sub_BDB79( int a1)
{
  SetWindow_128AB6(517, 17, 639, 158);
  EnableClipping_12B634();
  sub_BAAC5(578, 77, a1);
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  DisableClipping_12B65C();
}


//----- (000BDBB9) --------------------------------------------------------
int sub_BDBB9( int a1, int a2)
{
  int v2; // ebx
  int16_t v3; // cx
  int16_t v4; // ax
  int v6; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 361 * a1;
  v3 = GetBuildItemCost_E0DD6((char *)(v2 + (uint8_t*)colonies_192B18), a2);
  v4 = *(_WORD *)(v2 + (uint8_t*)colonies_192B18 + 233);
  if ( v4 >= v3 )
    return 1;
  if ( v4 <= 0 )
    return 10000;
  if ( v4 <= 1 )
    v6 = 1;
  else
    v6 = v4;
  return v3 / v6 + 1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BDC18) --------------------------------------------------------
int sub_BDC18( int a1, int a2)
{
  int v3; // eax
  int16_t v4; // si
  int16_t v5; // di
  int v6; // ecx
  int v7; // eax
  int16_t v8; // bx
  int v9; // edx
  int v10; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = 361 * a1 + (uint8_t*)colonies_192B18;
  v4 = *(_WORD *)(v3 + 277);
  v5 = *(_WORD *)(v3 + 300);
  *(_WORD *)(v3 + 277) = a2;
  if ( a2 != v4 )
    *(_WORD *)(v3 + 300) = 0;
  v6 = 361 * a1;
  v7 = CanCompleteBuildItem_E0FA4(v6 + (uint8_t*)colonies_192B18);
  v8 = v7;
  v9 = v7;
  v10 = (uint8_t*)colonies_192B18;
  *(_WORD *)(v6 + (uint8_t*)colonies_192B18 + 277) = v4;
  *(_WORD *)(v6 + v10 + 300) = v5;
  if ( v8 == -1 )
    return 10000;
  return v9;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BDC93) --------------------------------------------------------
int GetColonyBuildTurns_BDC93( int a1)
{
  int v1; // edx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 361 * a1;
  result = CanCompleteBuildItem_E0FA4(v1 + (uint8_t*)colonies_192B18);
  if ( *(_WORD *)((uint8_t*)colonies_192B18 + v1 + 300) )
    return 1;
  if ( (int16_t)result == -1 )
    return 10000;
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;


//----- (000BDCD8) --------------------------------------------------------
int PrintBuildTurns_BDCD8()
{
  int16_t v0; // bx
  char *v1; // eax
  int64_t v2; // rax
  _BYTE v4[500]; // [esp+0h] [ebp-1F4h] BYREF

  v0 = GetColonyBuildTurns_BDC93(curColony_19F7A8);
  SetFontStyleShadow_120CCB(0, (int)&unk_182C2E);
  if ( g_orion150 )   /* 1.50 0BDCFB: sub_1EE5AF, the rest nop */
  {
    sub_1EE5AF((uint16_t)v0);
    return 0;
  }
  v1 = (char *)GetEString_CDF5C(32);
  v2 = sprintf(v4, v1, v0);
  return PrintRight_1210B7(624, (int16_t)(103), (int)v4);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BDD2F) --------------------------------------------------------
int DrawColonyBuildItem_BDD2F()
{
  int16_t v0; // si
  int16_t v1; // bx
  int v2; // eax
  int v3; // edx
  int16_t *v4; // eax
  int16_t v5; // bx
  int v6; // edx
  char *v7; // eax
  int v8; // eax
  char v10[100]; // [esp+0h] [ebp-64h] BYREF

  v0 = (uint16_t)colonies_192B18[curColony_19F7A8].buildQueue[0];
  if ( v0 >= -6 )
  {
    if ( v0 <= -6 )
    {
      v3 = 3753 * currentPlayer_19999C;
      v2 = (uint8_t*)players_197F98;
    }
    else
    {
      if ( v0 >= -3 )
      {
        if ( v0 <= -3 )
        {
          v1 = -3;
LABEL_18:
          sub_BDAB4(578, 148, v1);
          goto LABEL_33;
        }
        if ( v0 <= 0 )
          goto LABEL_33;
        goto LABEL_27;
      }
      v2 = 3753 * currentPlayer_19999C;
      v3 = (uint8_t*)players_197F98;
    }
    v4 = (int16_t *)GetColonistPicture_BB54D(0, 4u, *(uint8_t *)(v3 + v2 + 37));
LABEL_20:
    FlicDrawCentered_C5CFF(578, 77, v4);
    goto LABEL_33;
  }
  if ( v0 < -11 )
  {
    if ( v0 < -15 )
      goto LABEL_27;
    if ( v0 <= -15 )
    {
      v5 = 48;
      v6 = 77;
      goto LABEL_24;
    }
    if ( v0 != -12 )
      goto LABEL_27;
    v5 = 45;
LABEL_23:
    v6 = 57;
LABEL_24:
    sub_BABA4(578, v6, v5);
    goto LABEL_33;
  }
  if ( v0 <= -11 )
  {
    v5 = 47;
    goto LABEL_23;
  }
  if ( v0 >= -8 )
  {
    if ( v0 <= -8 )
      goto LABEL_33;
    v4 = (int16_t *)LbxCacheLoad_127C27(
                      (int)aRaceiconLbx,
                      (int16_t)(13 * players_197F98[currentPlayer_19999C].picture + 11),
                      lbxCachePool_193174);
    goto LABEL_20;
  }
LABEL_27:
  SetFontEffectColors_120DED(80, 80);
  SetColonyFont_BB04E(3u);
  if ( v0 > 0 && v0 < 49 )
  {
    v1 = v0;
    goto LABEL_18;
  }
  if ( v0 > -100 )
  {
    v7 = (char *)GetEString_CDF5C(247);
    _wcpp_1_unwind_leave(0, 0, v7, v0);
    DebugPause_6497C();
  }
  else
  {
    SetWindow_128AB6(517, 17, 639, 158);
    EnableClipping_12B634();
    sub_BAAC5(578, 77, -(int16_t)(v0 + 100));
    DisableClipping_12B65C();
  }
LABEL_33:
  sub_BDA57();
  strcpy(v10, GetBuildItemName_B2FFA(v0));
  SetFontStyleShadow_120CCB(1, (int)&unk_182C2E);
  /* vlna 122: asm 0xBDE4A - eax=20Ah, edx=26h, ebx=70h, ecx=8Dh */
  sub_10315D(522, 38, 112, 141, (int)v10, 2);
  if ( colonies_192B18[curColony_19F7A8].autobuild )
  {
    SetFontStyleShadow_120CCB(1, (int)&unk_182C26);
    v8 = GetEString_CDF5C(189);
    PrintCentered_1210FD(578, 28, v8);
  }
  return PrintBuildTurns_BDCD8();
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BDFB9) --------------------------------------------------------
int sub_BDFB9()
{
  int16_t i; // si
  int result; // eax
  int16_t v2; // ax
  int16_t *v3; // eax
  int16_t v4; // di
  int16_t v5; // bx
  int16_t v6; // dx
  int16_t v7; // ax
  int16_t v8; // dx
  _BYTE *v9; // [esp-8h] [ebp-Ch]

  for ( i = 0; i < 10; ++i )
  {
    result = 2 * i;
    if ( *(int16_t *)((char *)word_19F99C + result) == -1 )
    {
      word_19F984[i] = -1000;
    }
    else
    {
      v2 = sub_BBBBA(word_19F99C[i]);
      v3 = (int16_t *)sub_BBB9F(v2);
      v4 = *v3;
      v5 = v3[1];
      v9 = (_BYTE *)GetEString_CDF5C(12);
      if ( i % 2 )
        v6 = -1;
      else
        v6 = 1;
      if ( i % 2 )
        v7 = -1;
      else
        v7 = 1;
      v8 = AddHiddenField_11438B(50 * i * v7 + 295, 162, v4 + 50 * i * v6 + 295, v5 + 162, v9, 0);
      result = i;
      word_19F984[i] = v8;
    }
  }
  return result;
}
// 19F984: using guessed type int16_t word_19F984[12];
// 19F99C: using guessed type int16_t word_19F99C[];


//----- (000BE09C) --------------------------------------------------------
int16_t ConfirmDestroyBuilding_BE09C(int16_t *a1, _WORD *a2)
{
  int16_t i; // si
  int16_t v5; // dx
  int v6; // ebx
  char *v7; // eax
  int16_t v8; // ax
  int v9; // eax
  int v10; // ebx
  int v11; // eax
  int v13; // [esp-8h] [ebp-204h]
  int v14; // [esp-4h] [ebp-200h]
  char v15[500]; // [esp+0h] [ebp-1FCh] BYREF
  int v16; // [esp+1F4h] [ebp-8h]
  int v17; // [esp+1F8h] [ebp-4h]

  word_182AC0 = -1;
  for ( i = 0; i < 10; ++i )
  {
    v5 = word_19F984[i];
    if ( v5 == *a1 )
    {
      v6 = word_19F99C[i];
      v17 = *(int *)((char *)&dword_17EB45 + 19 * v6) / 2;
      if ( colonies_192B18[curColony_19F7A8].status == stardate_192FD8 )
      {
        v9 = GetEString_CDF5C(579);
        sub_C5B5F(v9);
        word_19994C = 0;
        DeactivateAutoFunction_119281();
        redrawBackground_182ACA = 1;
        AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
        SetColonyScreenHelp_CDB01();
      }
      else
      {
        v14 = (int16_t)v17;
        v16 = (int16_t)v17;
        v13 = GetTechName_BB40D(v6);
        v7 = (char *)GetEString_CDF5C(263);
        sprintf(v15, v7, (char *)(intptr_t)v13, v14);
        v8 = ConfirmDialog_77658((int)v15);   /* wave 182: YES/NO answer was dropped */
        if ( v8 )
        {
          colonies_192B18[curColony_19F7A8].status = stardate_192FD8;
          RemoveColonyBuilding_145EA(curColony_19F7A8, v6, (int)a2);
          sub_BC27F(v6);
          UpdateColony_E2A70(curColony_19F7A8, (int)a2);
          players_197F98[currentPlayer_19999C].bc += v16;
        }
      }
      word_19994C = 0;
      DeactivateAutoFunction_119281();
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
    }
    else if ( -v5 == *a1 )
    {
      v10 = 19 * word_19F99C[i];
      sub_AFBCB(v15, *(int16_t *)((char *)&word_17EB43 + v10));
      ShowTitledMessage_A5EB2(TECHNAME_AT(v10), (int)v15);
    }
    v11 = 2 * i;
    if ( *(int16_t *)((char *)word_19F984 + v11) == *a2 )
    {
      LOWORD(v11) = word_19F99C[i];
      word_182AC0 = v11;
    }
  }
  return v11;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 17EB43: using guessed type int16_t word_17EB43;
// 17EB45: using guessed type int dword_17EB45;
// 182AC0: using guessed type int16_t word_182AC0;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F984: using guessed type int16_t word_19F984[12];
// 19F99C: using guessed type int16_t word_19F99C[];


//----- (000BE271) --------------------------------------------------------
void sub_BE271( int a1, int a2, unsigned int a3)
{
  int16_t v3; // ax
  int16_t *v4; // esi

  a1 = (int16_t)a1;   /* eax spilled to var_4 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v3 = sub_BBBBA(a3);
  v4 = (int16_t *)sub_BBB9F(v3);
  CreateBlankPicture_12D8F5(120, 120, dword_19DD8C);
  AddPictureToBitmap_12F7E6(0, 0, v4, (int16_t *)dword_19DD8C);
  sub_12F2A2((int16_t *)dword_19DD8C, 240, 255);
  sub_12E8D4((int16_t *)dword_19DD8C, (int16_t *)dword_19DD8C, 2);
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  FlicDraw_12A478(a1, a2, dword_19DD8C);
  DisableClipping_12B65C();
}
// 19DD8C: using guessed type int dword_19DD8C;


//----- (000BE306) --------------------------------------------------------
/* wave 182: rewritten from the asm - 0xBE361 jumps into sub_BBB9F
   (COLONY.LBX, entry + 9). */
int sub_BE306(int a1)
{
  int v1; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  switch ( (uint16_t)a1 )
  {
    case 3u:
      v1 = 7;
      break;
    case 8u:
      v1 = 1;
      break;
    case 0xEu:
      v1 = 3;
      break;
    case 0x28u:
      v1 = 2;
      break;
    case 0x29u:
      v1 = 0;
      break;
    default:
      v1 = -1;
      break;
  }
  return LbxCacheLoad_127C27((int)aColonyLbx, (int16_t)v1 + 9, lbxCachePool_193174);
}


//----- (000BE366) --------------------------------------------------------
void sub_BE366()
{
  int16_t i; // cx
  int16_t v1; // ax
  int v2; // eax
  int v3; // edi
  int16_t v4; // ax

  if ( !sub_7A7F6() )
  {
    for ( i = 0; i < 10; ++i )
    {
      if ( word_19F99C[i] != -1 )
      {
        if ( word_182AC0 == word_19F99C[i] && (uint16_t)sub_C5D97(30, 2) )
        {
          if ( i % 2 )
            v1 = -1;
          else
            v1 = 1;
          sub_BE271(50 * i * v1 + 295, 162, word_19F99C[i]);
        }
        else
        {
          v3 = sub_BE306(word_19F99C[i]);   /* wave 182: 0xBE3FC */
          if ( i % 2 )
            v4 = -1;
          else
            v4 = 1;
          FlicDraw_12A478(50 * i * v4 + 295, 162, v3);
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xBAD9A je epilog funkce */
}
// 182AC0: using guessed type int16_t word_182AC0;
// 19F99C: using guessed type int16_t word_19F99C[];


//----- (000BE44A) --------------------------------------------------------
unsigned int sub_BE44A()
{
  int i; // esi
  int v1; // edi
  int v2; // ecx
  unsigned int result; // eax
  int16_t v4; // cx
  _BYTE *v5; // eax
  _BYTE v6[72]; // [esp+0h] [ebp-50h] BYREF
  int v7; // [esp+48h] [ebp-8h]
  int v8; // [esp+4Ch] [ebp-4h]

  qmemcpy(v6, dword_BA784, sizeof(v6));
  for ( i = 70; i != -2; i -= 2 )
  {
    v1 = (uint8_t)v6[i];
    v2 = (uint8_t)v6[i + 1];
    result = 24 * v1 + 4 * v2;
    v7 = 12 * v1 + 2 * v2;
    if ( *(int *)((char *)dword_182AFD + result) )
    {
      v8 = sub_BC866(v1, v2, 0);
      v4 = sub_BC866(v1, v2, 1);
      v5 = (_BYTE *)GetEString_CDF5C(12);
      result = AddHiddenField_11438B(v8 - 20, v4 - 30, v8 + 20, v4 + 10, v5, 0);
      *(int16_t *)((char *)word_19F71C + v7) = result;
    }
    else
    {
      word_19F71C[6 * v1 + v2] = -1000;
    }
  }
  return result;
}
// BA784: using guessed type int dword_BA784[18];
// 182AFD: using guessed type int dword_182AFD[];
// 19F71C: using guessed type int16_t word_19F71C[70];


//----- (000BE508) --------------------------------------------------------
int sub_BE508(int result, int a2)
{
  int v2; // ebx
  int v3; // eax

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v2 = (int16_t)result;
  if ( (int16_t)result != -1 )
  {
    result = a2;
    if ( a2 != -1 )
    {
      v3 = GetBuildingName_BB3DB(dword_182AFD[6 * v2 + a2]);
      return PrintBottomMessage_BD727(v3);
    }
  }
  return result;
}
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BE530) --------------------------------------------------------
char ConfirmDestroyBuilding2_BE530(int16_t *a1, _WORD *a2)
{
  int v2; // eax
  int v3; // esi
  int v4; // eax
  int v5; // edi
  int16_t v6; // si
  int v7; // ecx
  int v8; // eax
  char *v9; // eax
  int16_t v10; // ax
  int v11; // eax
  int v12; // eax
  bool v13; // edx
  int16_t v14; // si
  int v15; // eax
  int v17; // [esp-8h] [ebp-410h]
  char v19[1000]; // [esp+8h] [ebp-400h] BYREF
  int v20; // [esp+3F0h] [ebp-18h]
  unsigned int v21; // [esp+3F4h] [ebp-14h]
  int v22; // [esp+3F8h] [ebp-10h]
  int v23; // [esp+3FCh] [ebp-Ch]
  int16_t v24; // [esp+400h] [ebp-8h] BYREF
  int16_t v25; // [esp+404h] [ebp-4h] BYREF

  word_182AC2 = -1;
  word_182AC4 = -1;
  v2 = GetMouseX_123ABA();   /* BE54E mov [ebp+var_C], eax - read back as a word (movsx) */
  v3 = 0;
  v23 = v2;
  v4 = GetMouseY_123AE7();
  v22 = v4;
  while ( 2 )
  {
    v20 = 0;
    v21 = 24 * v3;
    v5 = 6 * v3;
    do
    {
      if ( *a1 == word_19F71C[v5] || *a1 == word_182ACF[0] && sub_BC768(v23, v22, v3, v20) && dword_182AFD[v21 / 4] )
      {
        v6 = dword_182AFD[6 * v3 + v20];
        v7 = *(int *)((char *)&dword_17EB45 + 19 * v6) / 2;
        v8 = v6 != 3 && v6 != 14 && v6 != 40 && v6 != 41;
        if ( v8 )
        {
          LOBYTE(v8) = v6 != 8;
          if ( v6 != 8 && v6 != 9 )
          {
            if ( colonies_192B18[curColony_19F7A8].status == stardate_192FD8 )
            {
              v11 = GetEString_CDF5C(579);
              sub_C5B5F(v11);
              word_19994C = 0;
            }
            else
            {
              v17 = GetBuildingName_BB3DB(v6);
              v9 = (char *)GetEString_CDF5C(263);
              sprintf(v19, v9, (char *)(intptr_t)v17, (int16_t)v7);
              v10 = ConfirmDialog_77658((int)v19);   /* wave 182: YES/NO answer was dropped */
              if ( v10 )
              {
                colonies_192B18[curColony_19F7A8].status = stardate_192FD8;
                if ( sub_BBD37(v6, &v24, &v25) )
                {
                  redrawBackground_182ACA = 1;
                  dword_182AFD[6 * v24 + v25] = 8;
                }
                RemoveColonyBuilding_145EA(curColony_19F7A8, v6, v6);
                UpdateColony_E2A70(curColony_19F7A8, v6);
                players_197F98[currentPlayer_19999C].bc += (int16_t)v7;
              }
LABEL_21:
              word_19994C = 0;
            }
            DeactivateAutoFunction_119281();
            redrawBackground_182ACA = 1;
            AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
            LOBYTE(v8) = SetColonyScreenHelp_CDB01();
            return v8;
          }
        }
        return v8;
      }
      v12 = *a1;
      if ( v12 == -word_19F71C[v5] || v12 == -word_182ACF[0] && sub_BC768(v23, v22, v3, v20) && dword_182AFD[v21 / 4] )
      {
        LOWORD(v8) = dword_182AFD[6 * v3 + v20];
        v13 = (_WORD)v8 != 3 && (_WORD)v8 != 14 && (_WORD)v8 != 40 && (_WORD)v8 != 41;
        if ( v13 && (_WORD)v8 != 8 )
        {
          v14 = dword_182AFD[6 * v3 + v20];
          sub_AFBCB(v19, *(int16_t *)((char *)&word_17EB43 + 19 * (int16_t)v8));
          v15 = GetBuildingName_BB3DB(v14);
          ShowTitledMessage_A5EB2(v15, (int)v19);
          goto LABEL_21;
        }
        return v8;
      }
      if ( *a2 == word_19F71C[v5]
        || (LOBYTE(v8) = sub_BC768(v23, v22, v3, v20), (_BYTE)v8) && (LOBYTE(v8) = v21, dword_182AFD[v21 / 4]) )
      {
        LOBYTE(v8) = v20;
        word_182AC2 = v3;
        word_182AC4 = v20;
        return v8;
      }
      v21 += 4;
      ++v20;
      ++v5;
    }
    while ( v20 < 6 );
    if ( ++v3 < 6 )
      continue;
    return v8;
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17EB43: using guessed type int16_t word_17EB43;
// 17EB45: using guessed type int dword_17EB45;
// 182AC2: using guessed type int16_t word_182AC2;
// 182AC4: using guessed type int16_t word_182AC4;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACF: using guessed type int16_t word_182ACF[];
// 182AFD: using guessed type int dword_182AFD[];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F71C: using guessed type int16_t word_19F71C[70];
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BE896) --------------------------------------------------------
void sub_BE896( int a1, int a2)
{
  int16_t *v3; // edi
  int16_t v4; // si
  int16_t v5; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (int16_t *)GetBuildingPicture_AF6DC(a1, a2, dword_182AFD[6 * a1 + a2]);
  v5 = GetColonyGridPoint_BC5D8(a1, a2, 0) - 60;
  v4 = GetColonyGridPoint_BC5D8(a1, a2, 1) - 120;
  CreateBlankPicture_12D8F5(120, 120, dword_19DD8C);
  AddPictureToBitmap_12F7E6((int16_t)-v5, (int16_t)-v4, v3, (int16_t *)dword_19DD8C);
  sub_12F2A2((int16_t *)dword_19DD8C, 240, 255);
  sub_12E8D4((int16_t *)dword_19DD8C, (int16_t *)dword_19DD8C, 2);
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  FlicDraw_12A478(v5, v4, dword_19DD8C);
  DisableClipping_12B65C();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xBC860 je epilog funkce */
}
// 182AFD: using guessed type int dword_182AFD[];
// 19DD8C: using guessed type int dword_19DD8C;


//----- (000BE960) --------------------------------------------------------
void sub_BE960( int a1, int a2, int a3, int a4, int a5)
{
  int16_t v7; // bx
  int16_t v8; // si
  int16_t *v9; // edi
  int v10 = 0; // eax
  int16_t v11; // si
  int v12; // [esp+0h] [ebp-18h] BYREF
  int v13; // [esp+4h] [ebp-14h]
  int16_t v14; // [esp+8h] [ebp-10h] BYREF
  int16_t v15; // [esp+Ch] [ebp-Ch] BYREF
  int16_t v16; // [esp+10h] [ebp-8h] BYREF
  int v17; // [esp+14h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v17 = a4;
  v7 = a1;
  v8 = a3;
  v9 = (int16_t *)GetBuildingPicture_AF6DC(a2, a3, v7);
  LOWORD(v10) = GetColonyGridPoint_BC5D8(a2, v8, 0);
  v13 = v10 - 60;
  v11 = GetColonyGridPoint_BC5D8(a2, v8, 1) - 120;
  CreateBlankPicture_12D8F5(120, 120, dword_19DD8C);
  AddPictureToBitmap_12F7E6((int16_t)-(int16_t)v13, (int16_t)-v11, v9, (int16_t *)dword_19DD8C);
  sub_12F2A2((int16_t *)dword_19DD8C, 240, 255);
  sub_131528((_WORD *)dword_19DD8C, &v16, &v15, &v14, &v12);
  EnableClipping_12B634();
  FlicDraw_12A478(v17 - v14 / 2, a5 - v12, dword_19DD8C);
  DisableClipping_12B65C();
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xBDA51 je epilog funkce */
}
// 19DD8C: using guessed type int dword_19DD8C;


//----- (000BEA33) --------------------------------------------------------
void sub_BEA33( int a1, int a2)
{
  int v5; // eax
  int v6; // eax
  int v7; // ecx
  int16_t v8; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a1 < 6 && a2 < 6 && a1 >= 0 && a2 >= 0 )
  {
    v5 = 4 * a2 + 24 * a1;
    if ( *(int *)((char *)dword_182AFD + v5) )
    {
      v6 = GetBuildingPicture_AF6DC(a1, a2, *(_WORD *)((char *)dword_182AFD + v5));
      v7 = v6;
      if ( redrawBackground_182ACA )
      {
        v8 = *(_WORD *)(v6 + 4);
        sub_12B726(v6);
        while ( *(int16_t *)(v7 + 4) < v8 )
          FlicDraw_12A478(0, 0, v7);
      }
      if ( redrawBackground_182ACA )
      {
        FlicDraw_12A478(0, 0, v7);
      }
      else if ( a1 == word_182AC2 && a2 == word_182AC4 && (uint16_t)sub_C5D97(30, 2) )
      {
        sub_BE896(a1, a2);
      }
      else
      {
        sub_129FF9(0, 0, v7);
      }
    }
  }
}
// 182AC2: using guessed type int16_t word_182AC2;
// 182AC4: using guessed type int16_t word_182AC4;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BEB1D) --------------------------------------------------------
int sub_BEB1D(int result, int a2, int16_t *a3)
{
  int v3; // esi
  int v4; // eax
  int16_t *v5; // esi
  int16_t *v6; // [esp+0h] [ebp-8h]
  int16_t v7; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( (int16_t)result < 6 && a2 < 6 && (result & 0x8000u) == 0 && a2 >= 0 )
  {
    result = (int16_t)result;
    v3 = 24 * (int16_t)result + 4 * a2;
    if ( *(int *)((char *)dword_182AFD + v3) )
    {
      v4 = GetBuildingPicture_AF6DC(result, a2, *(_WORD *)((char *)dword_182AFD + v3));
      v5 = (int16_t *)v4;
      v6 = (int16_t *)v4;
      if ( redrawBackground_182ACA )
      {
        v7 = *(_WORD *)(v4 + 4);
        sub_12B726(v4);
        AddPictureToBitmap_12F7E6(0, 0, v5, a3);
        FlicSetFrame_12B753((int)v5, v7);
      }
      return AddPictureToBitmap_12F7E6(0, 0, v6, a3);
    }
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BEBAE) --------------------------------------------------------
int16_t sub_BEBAE( int a1, _WORD *a2, _WORD *a3)
{
  int16_t result; // ax
  _BYTE v4[72]; // [esp+0h] [ebp-48h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  qmemcpy(v4, dword_BA7CC, sizeof(v4));
  *a2 = (uint8_t)v4[2 * a1];
  result = (uint8_t)v4[2 * a1 + 1];
  *a3 = result;
  return result;
}
// BA7CC: using guessed type int dword_BA7CC[36];


//----- (000BEBDC) --------------------------------------------------------
void sub_BEBDC()
{
  _BOOL1 v0; // al
  int16_t v1; // cx
  int v2; // eax
  int16_t v3; // [esp+0h] [ebp-10h] BYREF
  int16_t v4; // [esp+4h] [ebp-Ch] BYREF
  uint8_t v5; // [esp+8h] [ebp-8h]
  _BOOL1 v6; // [esp+Ch] [ebp-4h]

  v0 = word_182AC2 != -1 && word_182AC4 != -1;
  v6 = v0;
  v1 = 0;
  v5 = !v0;
  while ( 1 )
  {
    sub_BEBAE(v1, &v4, &v3);
    if ( redrawBackground_182ACA || word_182AC2 != -1 && word_182AC4 != -1 )
    {
      sub_B6B95(v4, v3, v5);
      v2 = 4 * v3 + 24 * v4;
      if ( *(int *)((char *)dword_182AFD + v2)
        && (*(int16_t *)(GetBuildingPicture_AF6DC(v4, v3, *(_WORD *)((char *)dword_182AFD + v2)) + 6) > 1 || redrawBackground_182ACA || v6) )
      {
        sub_BEA33(v4, v3);
      }
    }
    if ( ++v1 >= 36 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xBA9E6 je epilog funkce */
  }
}
// 182AC2: using guessed type int16_t word_182AC2;
// 182AC4: using guessed type int16_t word_182AC4;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BECA9) --------------------------------------------------------
int sub_BECA9(int16_t *a1)
{
  int16_t i; // cx
  int result; // eax
  int16_t v4; // [esp+4h] [ebp-8h] BYREF
  int16_t v5; // [esp+8h] [ebp-4h] BYREF

  for ( i = 0; i < 36; ++i )
  {
    sub_BEBAE(i, &v4, &v5);
    result = 24 * v4 + 4 * v5;
    if ( *(int *)((char *)dword_182AFD + result) )
    {
      result = GetBuildingPicture_AF6DC(v4, v5, *(_WORD *)((char *)dword_182AFD + result));
      if ( *(int16_t *)(result + 6) > 1 || redrawBackground_182ACA )
        result = sub_BEB1D(v4, v5, a1);
    }
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182AFD: using guessed type int dword_182AFD[];


//----- (000BED21) --------------------------------------------------------
char DrawColonyScreen_BED21(int a1, int a2)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int16_t v6; // dx
  int16_t v7; // ax
  int16_t v9; // [esp-28h] [ebp-2Ch]
  int16_t v10; // [esp-24h] [ebp-28h]

  SetPageOff_124D41();
  if ( word_19994C )
  {
    word_19994C = 0;
    redrawBackground_182ACA = 1;
  }
  if ( redrawBackground_182ACA )
  {
    Fill_128C32(0, 0, 639, 479, 0);
    v2 = LoadColonyGraphic_BBA8E(1);
    FlicDraw_12A478(0, 0, v2);
    v3 = LoadColonyGraphic_BBA8E(0);
    FlicDraw_12A478(0, 0, v3);
    DrawColonyRoads_B6255();
    if ( byte_182AC9 )
      sub_BD3E3();
    if ( byte_182AC8 && byte_182AC8 != 2 )
    {
      if ( byte_182AC8 == 1 )
      {
        if ( byte_182978 )
        {
          v5 = GetEString_CDF5C(273);
          DebugPrint_121CE5(0, 0, v5);
        }
        v10 = word_199970;
        v9 = word_19995A;
        LoadColonyGraphic_BBA8E(12);
        LoadColonyGraphic_BBA8E(11);
        DrawGalaxyMinimap_90C4F(24, 7, a2, v9, v10, 11, 31, 0, 0, 3, 0, 11);   /* wave 184: BEE4A eax = 0Bh */
      }
    }
    else
    {
      if ( byte_182978 )
      {
        v4 = GetEString_CDF5C(274);
        DebugPrint_121CE5(0, 0, v4);
      }
      SetFontEffectColors_120DED(80, 80);
      SetColonyFont_BB04E(3u);
      sub_C49C9(7, 24);
    }
    if ( byte_182AC9 )
    {
      sub_BEBDC();
      sub_BE366();
    }
    CopyOffToBack_124DEC();
    sub_124C08();
    redrawBackground_182ACA = 0;
  }
  else if ( byte_182AC9 )
  {
    sub_BEBDC();
    sub_BE366();
  }
  if ( byte_182AC8 == 1 )
  {
    sub_BEF4D(curColonyStar_19F7B8);
    if ( curColonyStar_19F7B8 != dword_19F82C )
      sub_BEF4D(dword_19F82C);
  }
  if ( byte_182AC9 )
  {
    sub_BD1FB();
    DrawColonyLeaderInfo_BD26C();
    sub_BCE5E();
    sub_BCD70();
    sub_BD3C1();
    DrawColonyTitle_BD434();
    DrawColonyBuildItem_BDD2F();
    sub_BF581();
    sub_BD7F2();
  }
  sub_C6782();
  sub_11E718();
  if ( byte_182ABB == 1 )
  {
    v6 = GetMouseY_123AE7();
    v7 = GetMouseX_123ABA();
    sub_B9B49(v7, v6);
  }
  return sub_131B5D(255, 19, 16, 9, 32, 40, 21, 2);
}
// 182978: using guessed type char byte_182978;
// 182ABB: using guessed type char byte_182ABB;
// 182AC8: using guessed type char byte_182AC8;
// 182AC9: using guessed type char byte_182AC9;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19994C: using guessed type int16_t word_19994C;
// 19995A: using guessed type int16_t word_19995A;
// 199970: using guessed type int16_t word_199970;
// 19F7B8: using guessed type int curColonyStar_19F7B8;
// 19F82C: using guessed type int dword_19F82C;


//----- (000BEF4D) --------------------------------------------------------
int sub_BEF4D( int a1)
{
  int16_t v2; // [esp+0h] [ebp-8h] BYREF
  int16_t v3; // [esp+4h] [ebp-4h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_911D5(a1, 7, 24, word_19995A, word_199970, 11, 31, 0, &v2, &v3);
  sub_C5DE7(v2, v3, 5, 5, 1, 1, 2);
  return ReleaseTime_12C2C6(2);
}
// 19995A: using guessed type int16_t word_19995A;
// 199970: using guessed type int16_t word_199970;


//----- (000BEFA8) --------------------------------------------------------
_BOOL1 sub_BEFA8( int a1)
{
  int v1; // edx
  int v2; // eax
  int v3; // eax
  _BOOL1 result; // al

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = a1;
  result = 0;
  if ( sub_E10EA(a1) )
  {
    v2 = 361 * v1 + (uint8_t*)colonies_192B18;
    if ( !*(_WORD *)(v2 + 300)
      && !(uint16_t)GetBit_1276F0(
                              113 * planets_1930D4[*(int16_t *)(v2 + 2)].star
                            + ((uint8_t*)stars_19306C)
                            + 42,
                              currentPlayer_19999C) )
    {
      v3 = GetColonyBuyCost_E1085((int)(361 * v1 + (uint8_t*)colonies_192B18));   /* wave 182: 0xBF006 */
      if ( v3 > 0 )
        return 1;
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000BF01B) --------------------------------------------------------
unsigned int sub_BF01B(int a1, int a2)
{
  _BYTE *v2; // eax
  _BYTE *v3; // eax
  _BYTE *v4; // eax
  int v5; // eax
  int v6; // eax
  _WORD *v7; // ecx
  int v8; // eax
  _BYTE *v9; // eax
  _BYTE *v10; // eax
  uint16_t v11; // ax
  _WORD *v12; // ecx
  int v13; // eax
  _BYTE *v14; // eax
  _BYTE *v15; // eax
  _BYTE *v16; // eax
  _BYTE *v17; // eax
  _BYTE *v18; // eax
  _WORD *v19; // ecx
  int v20; // eax
  _BYTE *v21; // eax
  _WORD *v22; // ecx
  int v23; // eax
  uint16_t v24; // ax
  int16_t v25; // cx
  _WORD *v26; // eax
  _BYTE *v27; // eax
  unsigned int result; // eax
  _BYTE *v29; // [esp-10h] [ebp-14h]
  _BYTE *v30; // [esp-10h] [ebp-14h]
  _BYTE *v31; // [esp-10h] [ebp-14h]
  _BYTE *v32; // [esp-10h] [ebp-14h]
  _BYTE *v33; // [esp-10h] [ebp-14h]

  word_182AE3 = -1000;
  word_182AE1 = -1000;
  v2 = (_BYTE *)GetEString_CDF5C(135);
  word_182AD3 = AddHotKey_114C72(v2, a2);
  v3 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E021C) : (_BYTE *)GetEString_CDF5C(139);   /* 1.50 BF04A: "," */
  word_182ADB = AddHotKey_114C72(v3, a2);
  v4 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E021E) : (_BYTE *)GetEString_CDF5C(140);   /* 1.50 BF05F: "." */
  word_182ADD = AddHotKey_114C72(v4, a2);
  v5 = GetEString_CDF5C(245);
  word_182AF5 = sub_11ADB4(v5, a2);
  v6 = GetEString_CDF5C(536);
  word_182AF7 = sub_11ADB4(v6, a2);
  v29 = g_orion150 ? (_BYTE *)Hook150_Ecode(0x1E0220) : (_BYTE *)GetEString_CDF5C(12);   /* 1.50 BF09B: " " */
  v7 = (_WORD *)LoadColonyGraphic_BBA8E(21);
  v8 = GetEString_CDF5C(12);
  word_182AD1 = (uint16_t)AddButtonField_1151B0(556, 459, v8, v7, v29, 40);
  v9 = (_BYTE *)GetEString_CDF5C(213);
  word_182AD9 = AddHotKey_114C72(v9, 459);
  if ( *(char *)(113 * curColonyStar_19F7B8 + ((uint8_t*)stars_19306C) + currentPlayer_19999C + 66) == -1 )
  {
    v30 = (_BYTE *)GetEString_CDF5C(344);
    v12 = (_WORD *)LoadColonyGraphic_BBA8E(32);
    v13 = GetEString_CDF5C(12);
    v11 = (uint16_t)AddButtonField_1151B0(556, 427, v13, v12, v30, 40);
  }
  else
  {
    v10 = (_BYTE *)GetEString_CDF5C(344);
    v11 = AddHiddenField_11438B(550, 357, 623, 445, v10, 0);
  }
  word_182AF1 = v11;
  v14 = (_BYTE *)GetEString_CDF5C(12);
  word_182AE7 = AddHiddenField_11438B(310, 32, 510, 61, v14, 0);
  v15 = (_BYTE *)GetEString_CDF5C(12);
  word_182AE9 = AddHiddenField_11438B(128, 32, 301, 61, v15, 0);
  v16 = (_BYTE *)GetEString_CDF5C(12);
  word_182AEB = AddHiddenField_11438B(128, 62, 301, 91, v16, 0);
  v17 = (_BYTE *)GetEString_CDF5C(12);
  word_182AED = AddHiddenField_11438B(128, 92, 301, 121, v17, 0);
  v18 = (_BYTE *)GetEString_CDF5C(12);
  word_182AEF = AddHiddenField_11438B(128, 122, 301, 151, v18, 0);
  if ( byte_182AC9 )
  {
    v31 = (_BYTE *)GetEString_CDF5C(213);
    v19 = (_WORD *)LoadColonyGraphic_BBA8E(19);
    v20 = GetEString_CDF5C(12);
    word_182AD7 = (uint16_t)AddButtonField_1151B0(519, 123, v20, v19, v31, 40);
    v21 = (_BYTE *)GetEString_CDF5C(166);
    word_182AF3 = AddHiddenField_11438B(525, 26, 630, 37, v21, 41);
    if ( sub_BEFA8(curColony_19F7A8) )
    {
      v32 = (_BYTE *)GetEString_CDF5C(193);
      v22 = (_WORD *)LoadColonyGraphic_BBA8E(20);
      v23 = GetEString_CDF5C(12);
      v24 = (uint16_t)AddButtonField_1151B0(590, 123, v23, v22, v32, 40);
    }
    else
    {
      v33 = (_BYTE *)GetEString_CDF5C(193);
      v25 = *(_WORD *)(LoadColonyGraphic_BBA8E(20) + 2) + 123;
      v26 = (_WORD *)LoadColonyGraphic_BBA8E(20);
      v24 = AddHiddenField_11438B(590, 123, *v26 + 590, v25, v33, 40);
    }
    word_182AD5 = v24;
  }
  else
  {
    word_182AD7 = -1000;
    word_182AD5 = -1000;
  }
  sub_BF399();
  sub_BDFB9();
  sub_BE44A();
  v27 = (_BYTE *)GetEString_CDF5C(12);
  result = AddHiddenField_11438B(0, 0, 639, 479, v27, 0);
  word_182ACF[0] = result;
  return result;
}
// 182AC9: using guessed type char byte_182AC9;
// 182ACF: using guessed type int16_t word_182ACF[];
// 182AD1: using guessed type int16_t word_182AD1;
// 182AD3: using guessed type int16_t word_182AD3;
// 182AD5: using guessed type int16_t word_182AD5;
// 182AD7: using guessed type int16_t word_182AD7;
// 182AD9: using guessed type int16_t word_182AD9;
// 182ADB: using guessed type int16_t word_182ADB;
// 182ADD: using guessed type int16_t word_182ADD;
// 182AE1: using guessed type int16_t word_182AE1;
// 182AE3: using guessed type int16_t word_182AE3;
// 182AE7: using guessed type int16_t word_182AE7;
// 182AE9: using guessed type int16_t word_182AE9;
// 182AEB: using guessed type int16_t word_182AEB;
// 182AED: using guessed type int16_t word_182AED;
// 182AEF: using guessed type int16_t word_182AEF;
// 182AF1: using guessed type int16_t word_182AF1;
// 182AF3: using guessed type int16_t word_182AF3;
// 182AF5: using guessed type int16_t word_182AF5;
// 182AF7: using guessed type int16_t word_182AF7;
// 19306C: using guessed type int stars_19306C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7B8: using guessed type int curColonyStar_19F7B8;


//----- (000BF399) --------------------------------------------------------
char *sub_BF399()
{
  _BYTE *v0; // eax
  char *result; // eax
  _WORD *v2; // ecx
  int v3; // eax
  _BYTE *v4; // [esp-10h] [ebp-14h]

  if ( colonies_192B18[curColony_19F7A8].prisonerPolicy )
  {
    word_182ADF = -1000;
  }
  else
  {
    v0 = (_BYTE *)GetEString_CDF5C(12);
    word_182ADF = AddHiddenField_11438B(0, 0, 639, 19, v0, 40);
  }
  result = (char *)(int16_t)FindPickedColonist_B9AD7(curColony_19F7A8);
  if ( (int16_t)result == -1 || !byte_182AC9 )
  {
    word_182AE5 = -1000;
  }
  else
  {
    v4 = (_BYTE *)GetEString_CDF5C(12);
    v2 = (_WORD *)LoadColonyGraphic_BBA8E(24);
    v3 = GetEString_CDF5C(12);
    result = AddButtonField_1151B0(307, 159, v3, v2, v4, 40);
    word_182AE5 = (int16_t)result;
  }
  return result;
}
// 182AC9: using guessed type char byte_182AC9;
// 182ADF: using guessed type int16_t word_182ADF;
// 182AE5: using guessed type int16_t word_182AE5;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BF456) --------------------------------------------------------
unsigned int sub_BF456()
{
  int v0; // eax
  int v1; // edx

  ResetStarPopupFields_BF500();
  word_19F9EA[0] = -1000;
  word_19997A = -1000;
  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    word_190178[v1] = -1000;
  }
  while ( (int16_t)v0 < 72 );
  if ( byte_182AC9 )
  {
    sub_BCC3D();
    v0 = sub_BD236();
  }
  if ( byte_182AC8 )
  {
    if ( byte_182AC8 == 1 )
    {
      v1 = 24;
      LOWORD(v0) = sub_9023B(
                     7,
                     24,
                     word_19995A,
                     word_199970,
                     11,
                     31,
                     0,
                     0,
                     0,
                     word_19F9EA,
                     (int)word_190178,
                     &word_19997A);
    }
  }
  else
  {
    v1 = 24;
    v0 = sub_C4ED1(7, 24, 115);
  }
  return sub_BF01B(v0, v1);
}
// 182AC8: using guessed type char byte_182AC8;
// 182AC9: using guessed type char byte_182AC9;
// 190178: using guessed type int16_t word_190178[72];
// 19995A: using guessed type int16_t word_19995A;
// 199970: using guessed type int16_t word_199970;
// 19997A: using guessed type int16_t word_19997A;
// 19F9EA: using guessed type int16_t word_19F9EA[2];


//----- (000BF500) --------------------------------------------------------
int ResetStarPopupFields_BF500()
{
  int v0; // eax
  int v1; // edx
  int result; // eax
  int v3; // edx

  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    word_19F9CA[v1] = -1000;
  }
  while ( (int16_t)v0 < 5 );
  result = 0;
  do
  {
    v3 = (int16_t)result++;
    word_19F9BA[v3] = -1000;
  }
  while ( (int16_t)result < 3 );
  return result;
}
// 19F9BA: using guessed type int16_t word_19F9BA[];
// 19F9CA: using guessed type int16_t word_19F9CA[5];


//----- (000BF52F) --------------------------------------------------------
int sub_BF52F()
{
  int result; // eax
  int v1; // edx

  word_19F9EA[0] = -1000;
  word_19997A = -1000;
  result = 0;
  do
  {
    v1 = (int16_t)result++;
    word_190178[v1] = -1000;
  }
  while ( (int16_t)result < 72 );
  return result;
}
// 190178: using guessed type int16_t word_190178[72];
// 19997A: using guessed type int16_t word_19997A;
// 19F9EA: using guessed type int16_t word_19F9EA;


//----- (000BF55A) --------------------------------------------------------
char LoadColonyPalette_BF55A()
{
  int v0; // eax

  LoadPalette_1205E6(1, 0, 255);
  v0 = LoadColonyGraphic_BBA8E(0);
  FlicUnpackIfNeeded_12B79D(v0);
  return sub_133237();
}


//----- (000BF581) --------------------------------------------------------
void sub_BF581()
{
  if ( byte_182AC8 )
  {
    if ( byte_182AC8 == 1 && word_19F9F0 != -1 )
    {
      sub_BADA0(((uint8_t*)stars_19306C) + 113 * word_19F9F0);
      sub_BEF4D(word_19F9F0);
    }
  }
  else
  {
    sub_C500B(7, 24);
  }
}
// 182AC8: using guessed type char byte_182AC8;
// 19306C: using guessed type int stars_19306C;
// 19F9F0: using guessed type int16_t word_19F9F0;


//----- (000BF5D4) --------------------------------------------------------
int sub_BF5D4()
{
  int result; // eax
  int v1; // ebx

  result = word_19F9F0;
  if ( word_19F9F0 != -1 )
  {
    v1 = 113 * word_19F9F0 + ((uint8_t*)stars_19306C);
    SetColonyShadowFont_BAEFE();
    PrintCentered_1210FD(61, 135, v1);
    return sub_BEF4D(word_19F9F0);
  }
  return result;
}
// 19306C: using guessed type int stars_19306C;
// 19F9F0: using guessed type int16_t word_19F9F0;


//----- (000BF615) --------------------------------------------------------
void sub_BF615()
{
  sub_C500B(7, 24);
}


//----- (000BF627) --------------------------------------------------------
void sub_BF627(int16_t *a1, _WORD *a2)
{
  int16_t j; // cx
  int16_t v4; // di
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t i; // cx

  SetFontEffectColors_120DED(80, 80);
  SetColonyFont_BB04E(3u);
  word_182ABC = -1;
  if ( byte_182ABB )
  {
    if ( byte_182ABB == 1 )
    {
      for ( i = 0; i < 3; ++i )
      {
        if ( *a1 == word_19F9E0[i] )
        {
          MovePickedColonists_B9E94(curColony_19F7A8, i);   /* wave 182: edx = job row */
          word_19994C = 0;
          DeactivateAutoFunction_119281();
          redrawBackground_182ACA = 1;
          AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
          SetColonyScreenHelp_CDB01();
          *a1 = 0;
        }
      }
    }
  }
  else
  {
    for ( j = 0; j < 3; ++j )
    {
      v4 = *a1;
      if ( *a1 == word_19F9E0[j] )
      {
        v5 = (int16_t)sub_BCBA0(j);   /* wave 182: 0xBF66D */
        if ( v5 != -1 )
        {
          byte_182ABB = 1;
          PickUpColonists_B9C3D(curColony_19F7A8, v5, v4);
          redrawBackground_182ACA = 1;
          UpdateColonyScreen_BB1A6(curColony_19F7A8, v4);
          *a1 = 0;
        }
      }
      if ( *a2 == word_19F9E0[j] )
      {
        word_182ABC = sub_BCBE6(j);   /* wave 182: 0xBF6B7 */
      }
    }
  }
}
// 182ABB: using guessed type char byte_182ABB;
// 182ABC: using guessed type int16_t word_182ABC;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 19994C: using guessed type int16_t word_19994C;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F9E0: using guessed type int16_t word_19F9E0[];


//----- (000BF72C) --------------------------------------------------------
int sub_BF72C(_WORD *a1, _WORD *a2, int16_t *a3)
{
  int v4; // eax
  int v5; // ecx
  int result; // eax

  word_182ABE = -1;
  if ( byte_182ABB == 2 && *a1 )
  {
    v4 = GetEString_CDF5C(394);
    sub_C5B5F(v4);
    sub_BB0C4();
    ++*(_WORD *)(361 * curColony_19F7A8 + (uint8_t*)colonies_192B18 + 2 * word_182AC6 + 304);
    sub_BB1FA();
    UpdateColonyScreen_BB1A6(curColony_19F7A8, (int)a3);
    AbortColonistDrag_BB2CB((int)a3);
    *a1 = 0;
  }
  v5 = 0;
  do
  {
    if ( *a1 == word_182AF9[(int16_t)v5] )
    {
      sub_CF1E0(v5, (int)a1, a3);
      word_19994C = 0;
      DeactivateAutoFunction_119281();
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
      *a1 = 0;
    }
    result = (int16_t)v5;
    if ( *a2 == word_182AF9[(int16_t)v5] )
      word_182ABE = v5;
    ++v5;
  }
  while ( (int16_t)v5 < 2 );
  return result;
}
// 182ABB: using guessed type char byte_182ABB;
// 182ABE: using guessed type int16_t word_182ABE;
// 182AC6: using guessed type int16_t word_182AC6;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182AF9: using guessed type int16_t word_182AF9[2];
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19994C: using guessed type int16_t word_19994C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000BF802) --------------------------------------------------------
char sub_BF802(int16_t *a1, int16_t *a2)
{
  int i; // edi
  int v4; // ebx
  int v5; // eax
  int16_t v6; // bx
  int16_t v7; // ax
  int16_t v9; // ax
  int16_t v10; // ax
  int16_t v11; // ax
  int16_t v12; // dx
  int v13; // eax
  _BYTE v14[2000]; // [esp+0h] [ebp-7D8h] BYREF
  int16_t v15; // [esp+7D0h] [ebp-8h] BYREF
  int v16; // [esp+7D4h] [ebp-4h] BYREF

  if ( byte_182AC8 )
  {
    if ( byte_182AC8 != 1 )
    {
      if ( byte_182AC8 == 2 )
      {
        FormatColonyInfo_CA16D(word_182ACC, (int)v14);
        byte_182AC8 = 0;
        word_182ACC = -1;
        sub_C5B5F((int)v14);
        word_19994C = 0;
        DeactivateAutoFunction_119281();
        redrawBackground_182ACA = 1;
        AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
        SetColonyScreenHelp_CDB01();
      }
      return 1;
    }
    v11 = sub_890EF(*a2, *a1, (int16_t *)&v16, &v15);
    v12 = *a1;
    dword_19F828 = -1;
    if ( v12 == word_19F9EA[0] )
    {
      byte_182AC8 = 0;
      word_19F9EE = -1;
    }
    else
    {
      if ( v11 == 4 )
      {
        word_19F9F0 = v16;
        return 1;
      }
      if ( v11 != 2 )
      {
        if ( !v11 )
        {
          if ( byte_182978 )
          {
            v13 = GetEString_CDF5C(312);
            DebugPrint_121CE5(0, 0, v13);
          }
          byte_182AC8 = 0;
          word_19F9EE = -1;
          redrawBackground_182ACA = 1;
          dword_19F82C = v15;
        }
        return 1;
      }
      sub_8238B(
        5060 / word_19995A * (mapScaleMax_1999A0 * word_199968 / 10) / 10,
        4000 / word_199970 * (mapScaleMax_1999A0 * word_19996A / 10) / 10);
    }
    goto LABEL_4;
  }
  if ( *a1 == word_19F9BA[0] )
  {
    byte_182AC8 = 1;
LABEL_4:
    redrawBackground_182ACA = 1;
    return 1;
  }
  for ( i = 0; (int16_t)i < 5; ++i )
  {
    if ( *a1 == word_19F9CA[(int16_t)i] )
    {
      if ( byte_182ABB != 1 )
      {
        if ( planets_1930D4[GetStarPlanet_79C54(dword_19F82C, i)].colony == -1
          || colonies_192B18[planets_1930D4[GetStarPlanet_79C54(dword_19F82C, i)].colony].isOutpost == 1
          || planets_1930D4[GetStarPlanet_79C54(dword_19F82C, i)].colony == curColony_19F7A8
          || (int8_t)colonies_192B18[planets_1930D4[GetStarPlanet_79C54(dword_19F82C, i)].colony].owner != currentPlayer_19999C )
        {
          return 1;
        }
        word_199830 = dword_19F82C;
        word_199832 = i;
        word_199834 = (uint16_t)planets_1930D4[GetStarPlanet_79C54(dword_19F82C, i)].colony;
        v4 = (int16_t)curColony_19F7A8;
        PurgeColonyBuildQueue_BAA3B(curColony_19F7A8);
        v5 = (uint8_t*)colonies_192B18 + 361 * v4;
        if ( *(int16_t *)(v5 + 277) == -1 )
          *(_WORD *)(v5 + 277) = -2;
        AbortColonistDrag_BB2CB(i);
        ClearFields_11C2F0();
        sub_C683E();
        DeactivateAutoFunction_119281();
        redrawBackground_182ACA = 1;
        v6 = currentPlayer_19999C;
        v7 = GetStarPlanet_79C54(dword_19F82C, i);
        sub_786E9((uint16_t)planets_1930D4[v7].colony, v6);
        return 0;
      }
      v9 = GetStarPlanet_79C54(dword_19F82C, i);
      MovePickedColonists_B9E94((uint16_t)planets_1930D4[v9].colony, -1);
      word_19994C = 0;
      DeactivateAutoFunction_119281();
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
    }
    else if ( *a1 == word_19F9C0[(int16_t)i] )
    {
      if ( planets_1930D4[GetStarPlanet_79C54(dword_19F82C, i)].type == 3 )
      {
        v10 = GetStarPlanet_79C54(dword_19F82C, i);
        byte_182AC8 = 2;
        word_182ACC = v10;
        return 1;
      }
    }
    else if ( *a2 == word_19F9CA[(int16_t)i] )
    {
      word_19F9EE = GetStarPlanet_79C54(dword_19F82C, i);
    }
  }
  return 1;
}
// 182978: using guessed type char byte_182978;
// 182ABB: using guessed type char byte_182ABB;
// 182AC8: using guessed type char byte_182AC8;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACC: using guessed type int16_t word_182ACC;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 199834: using guessed type int16_t word_199834;
// 19994C: using guessed type int16_t word_19994C;
// 19995A: using guessed type int16_t word_19995A;
// 199968: using guessed type int16_t word_199968;
// 19996A: using guessed type int16_t word_19996A;
// 199970: using guessed type int16_t word_199970;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999A0: using guessed type int16_t mapScaleMax_1999A0;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F828: using guessed type int dword_19F828;
// 19F82C: using guessed type int dword_19F82C;
// 19F9BA: using guessed type int16_t word_19F9BA[];
// 19F9C0: using guessed type int16_t word_19F9C0[5];
// 19F9CA: using guessed type int16_t word_19F9CA[5];
// 19F9EA: using guessed type int16_t word_19F9EA[2];
// 19F9EE: using guessed type int16_t word_19F9EE;
// 19F9F0: using guessed type int16_t word_19F9F0;


//----- (000BFC0B) --------------------------------------------------------
int BuyProduction_BFC0B( int a1)
{
  int v3; // ebx
  int v4; // eax
  int v5; // edi
  int v6; // ecx
  int v7; // eax
  int v8; // ecx
  int v9; // eax
  char *v10; // eax
  int64_t v11; // rax
  int16_t v13; // ax
  _BYTE *v14; // eax
  int16_t v15; // ax
  char *v16; // eax
  int v17; // [esp-8h] [ebp-200h]
  int v18; // [esp-4h] [ebp-1FCh]
  int v19; // [esp-4h] [ebp-1FCh]
  _BYTE v20[500]; // [esp+0h] [ebp-1F8h] BYREF
  int v21; // [esp+1F4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = 361 * a1;
  v4 = v3 + (uint8_t*)colonies_192B18;
  if ( *(_WORD *)(v3 + (uint8_t*)colonies_192B18 + 300) )
  {
    if ( g_orion150 )   /* 1.50 0BFDB1: sub_1ECAB3, jmp loc_BFDE9 */
      return (int)(intptr_t)sub_1ECAB3((char *)(intptr_t)v4);
    v14 = (_BYTE *)GetEString_CDF5C(586);
    goto LABEL_20;
  }
  v21 = stars_19306C[planets_1930D4[*(int16_t *)(v4 + 2)].star].blockaded;
  v5 = v21 >> currentPlayer_19999C;
  if ( ((v21 >> currentPlayer_19999C) & 1) != 0 )
  {
    v13 = 569;
    goto LABEL_12;
  }
  v6 = *(int16_t *)(v4 + 277);
  if ( v6 == -2 || v6 == -3 )
  {
    v13 = 568;
    goto LABEL_12;
  }
  v7 = GetColonyBuyCost_E1085((int)v4);   /* wave 182: 0xBFC89 */
  if ( v7 <= 0 )
  {
    if ( *(int16_t *)(v3 + (uint8_t*)colonies_192B18 + 277) == -1 )
      v13 = 587;
    else
      v13 = 578;
    goto LABEL_12;
  }
  if ( !sub_E10EA(a1) )
  {
    v15 = GetColonyBuyCost_E1085((int)(v3 + (uint8_t*)colonies_192B18));   /* wave 182: 0xBFD2D */
    v19 = (int16_t)(v15 - *(_WORD *)(3753 * *(char *)(v3 + (uint8_t*)colonies_192B18) + (uint8_t*)players_197F98 + 50));
    v16 = (char *)GetEString_CDF5C(564);
    sprintf(v20, v16, v19);
    v14 = v20;
    goto LABEL_20;
  }
  if ( !sub_BEFA8(a1) )
  {
    v13 = 432;
LABEL_12:
    v14 = (_BYTE *)GetEString_CDF5C(v13);
LABEL_20:
    sub_C5B5F((int)v14);
    word_19994C = 0;
    DeactivateAutoFunction_119281();
    redrawBackground_182ACA = 1;
    AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
    return SetColonyScreenHelp_CDB01();
  }
  v8 = *(int16_t *)(v3 + (uint8_t*)colonies_192B18 + 293);
  v18 = (int16_t)GetCurrentBuildCost_E0F95(v3 + (uint8_t*)colonies_192B18) - v8;
  v9 = GetColonyBuyCost_E1085((int)(v3 + (uint8_t*)colonies_192B18));   /* wave 182: 0xBFCCE */
  v17 = v9;
  v10 = (char *)GetEString_CDF5C(269);
  v11 = sprintf(v20, v10, v17, v18);
  LOWORD(v11) = ConfirmDialog_77658((int)v20);   /* wave 182: YES/NO answer was dropped */
  if ( (_WORD)v11 )
    BuyColonyProduction_E109D((int16_t)a1);   /* wave 184: BFCFE mov eax, edx - edx = movsx a1 (BFC16), not sprintf's high word */
  return UpdateColonyScreen_BB1A6(a1, (int16_t)a1);   /* wave 184: BFD05 movsx eax, si - edx is still movsx a1 */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000BFDEE) --------------------------------------------------------
char sub_BFDEE(_WORD *a1, int a2, int a3)
{
  _WORD *v3; // ebx
  int16_t v4; // ax
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // bx
  _BOOL1 v8; // al
  int v9; // eax
  int16_t v10; // dx
  int16_t v11; // ax
  int16_t v13; // ax

  v3 = a1;
  if ( *a1 != word_182ADF )
  {
    v4 = *a1;
    if ( *v3 == word_182AF1 )
    {
      word_199836 = 1;
      word_199838 = curColonyStar_19F7B8;
      v5 = currentScreen_199A08;
      currentScreen_199A08 = 29;
LABEL_7:
      returnScreen_199A10 = v5;
      return 0;
    }
    if ( v4 == word_182AE1 && !byte_182AC8 )
    {
      byte_182AC8 = 1;
LABEL_11:
      redrawBackground_182ACA = 1;
      return 1;
    }
    if ( *v3 == word_182AE3 && byte_182AC8 == 1 )
    {
      byte_182AC8 = 0;
      word_19F9EE = -1;
      goto LABEL_11;
    }
    LOWORD(a1) = *v3;
    if ( *v3 == word_182AE5 )
    {
      v6 = sub_C5934((int)a1, a2, (int)v3);   /* BFEE4 mov ebx, eax */
      word_19994C = 0;
      v7 = v6;
      DeactivateAutoFunction_119281();
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
      if ( v7 != -1 )
        MovePickedColonists_B9E94(v7, -1);
      goto LABEL_3;
    }
    if ( (_WORD)a1 == word_182AF3 )
    {
      v8 = colonies_192B18[curColony_19F7A8].autobuild == 0;
      word_19994C = 0;
      colonies_192B18[curColony_19F7A8].autobuild = v8;
      DeactivateAutoFunction_119281();
LABEL_29:
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
      return 1;
    }
    if ( (_WORD)a1 == word_182AD5 )
    {
      BuyProduction_BFC0B(curColony_19F7A8);
      ClearFields_11C2F0();
      sub_C683E();
      sub_BF456();
      word_19994C = 0;
      DeactivateAutoFunction_119281();
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
      *v3 = 0;
      sub_119441();
      sub_117174(3);
      return 1;
    }
    if ( (_WORD)a1 == word_182AD9 )
    {
      if ( !byte_182ACB )
        goto LABEL_4;
      HandleColonyDebugKeys_C0B87();
      word_19994C = 0;
      goto LABEL_28;
    }
    if ( (_WORD)a1 == word_182AE7 )
    {
      sub_DDEFB(curColony_19F7A8);
LABEL_27:
      word_19994C = 0;
LABEL_28:
      DeactivateAutoFunction_119281();
      goto LABEL_29;
    }
    if ( (_WORD)a1 == word_182AE9 )
    {
      sub_E08C8(curColony_19F7A8);
      goto LABEL_27;
    }
    if ( (_WORD)a1 == word_182AEB )
    {
      sub_DEB1D(curColony_19F7A8);
      goto LABEL_27;
    }
    if ( (_WORD)a1 == word_182AED )
    {
      sub_DF518(curColony_19F7A8);
      goto LABEL_27;
    }
    if ( (_WORD)a1 == word_182AEF )
    {
      sub_E03C3(curColony_19F7A8);
      goto LABEL_27;
    }
    if ( (_WORD)a1 == word_182AD7 )
    {
      v5 = currentScreen_199A08;
      currentScreen_199A08 = 25;
      goto LABEL_7;
    }
    if ( (_WORD)a1 == word_182ADB )
    {
      v9 = (int16_t)curColony_19F7A8;
      v10 = 0;
LABEL_42:
      v11 = sub_C01FC(v9, v10);
      if ( v11 == curColony_19F7A8 )
        return 1;
      sub_C0257(v11, a3);
      return 0;
    }
    if ( (_WORD)a1 == word_182AF7 && IsMemPoolReady_110B5C() )
    {
      byte_182ACB = byte_182ACB == 0;
    }
    else
    {
      v13 = *v3;
      if ( *v3 != word_182AF5 )
      {
        if ( v13 != word_182ADD )
        {
          if ( v13 == word_182AD3 )
          {
            *v3 = word_182AD1;
          }
          else if ( word_19994C )
          {
            word_19994C = 0;
            DeactivateAutoFunction_119281();
            redrawBackground_182ACA = 1;
            AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
            SetColonyScreenHelp_CDB01();
            word_19994C = 0;
          }
          return 1;
        }
        v10 = 1;
        v9 = (int16_t)curColony_19F7A8;
        goto LABEL_42;
      }
      colonies_192B18[curColony_19F7A8].buildProgress = GetCurrentBuildCost_E0F95((uint8_t*)colonies_192B18 + 361 * curColony_19F7A8);
    }
    sub_8A552(currentPlayer_19999C, 6);
    PlaySoundEffect_147D7(51);
    return 1;
  }
  ConfirmAnnihilateConquered_CD969();
LABEL_3:
  word_19994C = 0;
  DeactivateAutoFunction_119281();
  redrawBackground_182ACA = 1;
  AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
  SetColonyScreenHelp_CDB01();
LABEL_4:
  UpdateColonyScreen_BB1A6(curColony_19F7A8, a3);
  return 1;
}
// 182AC8: using guessed type char byte_182AC8;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACB: using guessed type char byte_182ACB;
// 182AD1: using guessed type int16_t word_182AD1;
// 182AD3: using guessed type int16_t word_182AD3;
// 182AD5: using guessed type int16_t word_182AD5;
// 182AD7: using guessed type int16_t word_182AD7;
// 182AD9: using guessed type int16_t word_182AD9;
// 182ADB: using guessed type int16_t word_182ADB;
// 182ADD: using guessed type int16_t word_182ADD;
// 182ADF: using guessed type int16_t word_182ADF;
// 182AE1: using guessed type int16_t word_182AE1;
// 182AE3: using guessed type int16_t word_182AE3;
// 182AE5: using guessed type int16_t word_182AE5;
// 182AE7: using guessed type int16_t word_182AE7;
// 182AE9: using guessed type int16_t word_182AE9;
// 182AEB: using guessed type int16_t word_182AEB;
// 182AED: using guessed type int16_t word_182AED;
// 182AEF: using guessed type int16_t word_182AEF;
// 182AF1: using guessed type int16_t word_182AF1;
// 182AF3: using guessed type int16_t word_182AF3;
// 182AF5: using guessed type int16_t word_182AF5;
// 182AF7: using guessed type int16_t word_182AF7;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199836: using guessed type int16_t word_199836;
// 199838: using guessed type int16_t word_199838;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7B8: using guessed type int curColonyStar_19F7B8;
// 19F9EE: using guessed type int16_t word_19F9EE;


//----- (000C01FC) --------------------------------------------------------
int sub_C01FC(int result, int a2)
{
  int16_t v2; // bx
  _BYTE *v4; // edx

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v2 = result;
  do
  {
    if ( a2 )
    {
      if ( (--result & 0x8000u) != 0 )
        LOWORD(result) = numColonies_199996;
    }
    else
    {
      result = ((int16_t)result + 1) % numColonies_199996;
    }
    v4 = (_BYTE *)(361 * (int16_t)result + (uint8_t*)colonies_192B18);
  }
  while ( (colonies_192B18[v2].owner != *v4 || v4[6]) && (_WORD)result != v2 );
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000C0257) --------------------------------------------------------
int sub_C0257( int a1, int a2)
{
  int v3; // edx
  int v4; // eax
  int v5; // eax
  int16_t v6; // dx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = (int16_t)curColony_19F7A8;
  PurgeColonyBuildQueue_BAA3B(curColony_19F7A8);
  v4 = (uint8_t*)colonies_192B18 + 361 * v3;
  if ( *(int16_t *)(v4 + 277) == -1 )
    *(_WORD *)(v4 + 277) = -2;
  v5 = (uint8_t*)planets_1930D4 + 17 * colonies_192B18[a1].planet;
  word_199834 = a1;
  v6 = *(uint8_t *)(v5 + 2);
  LOWORD(v5) = *(uint8_t *)(v5 + 3);
  word_199830 = v6;
  word_199832 = v5;
  AbortColonistDrag_BB2CB(a2);
  ClearFields_11C2F0();
  sub_C683E();
  DeactivateAutoFunction_119281();
  redrawBackground_182ACA = 1;
  return sub_786E9(a1, currentPlayer_19999C);
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 199834: using guessed type int16_t word_199834;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000C02F9) --------------------------------------------------------
char sub_C02F9(int16_t *a1, int16_t *a2, int16_t *a3)
{
  char v4; // al
  char v6; // [esp+0h] [ebp-4h]

  v4 = sub_BF802(a1, a2);
  v6 = v4;
  if ( byte_182AC8 != 2 && v4 )
  {
    v6 = sub_BFDEE(a1, (int)a2, (int)a3);
    sub_BF627(a1, a2);
    sub_BF72C(a1, a2, a3);
    ConfirmDestroyBuilding_BE09C(a1, a2);
    ConfirmDestroyBuilding2_BE530(a1, a2);
  }
  return v6;
}
// 182AC8: using guessed type char byte_182AC8;


//----- (000C035E) --------------------------------------------------------
int ShowPlaceOrdersPrompt_C035E(int a1)
{
  int v1; // eax
  int v2; // edx
  char *v3; // eax
  int v4; // edx
  int v5; // eax
  int16_t v6; // ax
  char *v7; // eax
  char *v8; // eax
  int16_t *v10; // [esp-8h] [ebp+76h]
  int16_t *v11; // [esp-4h] [ebp+7Ah]
  int16_t *v12; // [esp-4h] [ebp+7Ah]
  _BYTE *v13; // [esp-4h] [ebp+7Ah]
  _BYTE v14[500]; // [esp+0h] [ebp+7Eh] BYREF

  if ( colonies_192B18[curColony_19F7A8].prisonerPolicy == 4
    && (sub_BC972(curColony_19F7A8, -1, -1, -1, -1, 1) > 0 || sub_BC932(curColony_19F7A8)) )
  {
    ConfirmAnnihilateConquered_CD969();
    UpdateColonyScreen_BB1A6(curColony_19F7A8, a1);
    word_19994C = 0;
    DeactivateAutoFunction_119281();
    redrawBackground_182ACA = 1;
    AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
    SetColonyScreenHelp_CDB01();
  }
  v1 = 361 * curColony_19F7A8 + (uint8_t*)colonies_192B18;
  v2 = *(int16_t *)(v1 + 291);
  if ( v2 != -1 )
  {
    if ( v2 == -39 )
    {
      v11 = GetPlanetName_77B28(*(_WORD *)(v1 + 2));
      v3 = (char *)GetEString_CDF5C(64);
      sprintf(v14, v3, v11);
      sub_C5B5F((int)v14);
      word_19994C = 0;
      DeactivateAutoFunction_119281();
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
      v4 = 361 * curColony_19F7A8;
      v5 = (uint8_t*)colonies_192B18;
    }
    else
    {
      if ( v2 == -40 )
      {
        v12 = GetPlanetName_77B28(*(_WORD *)(v1 + 2));
        v6 = 65;
      }
      else
      {
        if ( v2 != -41 )
        {
          v13 = GetBuildItemName_B2FFA(*(_WORD *)(v1 + 291));
          v10 = GetPlanetName_77B28((uint16_t)colonies_192B18[curColony_19F7A8].planet);
          v8 = (char *)GetEString_CDF5C(57);
          sprintf(v14, v8, v10, v13);
          sub_C5B5F((int)v14);
          word_19994C = 0;
          DeactivateAutoFunction_119281();
          redrawBackground_182ACA = 1;
          AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
          SetColonyScreenHelp_CDB01();
          v5 = 361 * curColony_19F7A8;
          v4 = (uint8_t*)colonies_192B18;
          goto LABEL_14;
        }
        v12 = GetPlanetName_77B28(*(_WORD *)(v1 + 2));
        v6 = 66;
      }
      v7 = (char *)GetEString_CDF5C(v6);
      sprintf(v14, v7, v12);
      sub_C5B5F((int)v14);
      word_19994C = 0;
      DeactivateAutoFunction_119281();
      redrawBackground_182ACA = 1;
      AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
      SetColonyScreenHelp_CDB01();
      v5 = 361 * curColony_19F7A8;
      v4 = (uint8_t*)colonies_192B18;
    }
LABEL_14:
    *(_WORD *)(v4 + v5 + 291) = -1;
  }
  return nullsub_8();
}
// C0589: using guessed type int nullsub_8(void);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 19994C: using guessed type int16_t word_19994C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000C058A) --------------------------------------------------------
int16_t ColonyScreen_C058A(int a1, int16_t *a2)
{
  int v2; // ebp
  int v3; // esi
  int v4; // eax
  int v5; // edx
  _DWORD *v6; // eax
  _DWORD *v7; // eax
  _DWORD *v8; // eax
  _DWORD *v9; // eax
  int v10; // eax
  _DWORD *v11; // eax
  int v12; // eax
  int16_t result; // ax
  int v14; // eax
  int v15; // edx
  int v16 = 0; // eax
  int v17; // eax
  int v18; // edx
  int v19; // eax
  int v20; // [esp+0h] [ebp-10h] BYREF
  char *v21; // [esp+4h] [ebp-Ch] BYREF
  _BOOL1 v22; // [esp+8h] [ebp-8h]
  char v23; // [esp+Ch] [ebp-4h]

  v20 = 0;
  v21 = 0;
  v3 = GetRandomSeed_12484C();
  SetRandomSeed_124820(curColony_19F7A8);
  DisableClipping_12B65C();
  curColonyStar_19F7B8 = word_199830;
  curColonyOrbit_19F7C8 = word_199832;
  byte_182ACE = 1;
  curColonyPlanet_19F7BC = GetStarPlanet_79C54(word_199830, word_199832);
  v23 = 0;
  v22 = 0;
  v4 = planets_1930D4[curColonyPlanet_19F7BC].colony;
  word_19F9EE = -1;
  curColony_19F7A8 = v4;
  word_19F9F0 = -1;
  dword_19F82C = curColonyStar_19F7B8;
  if ( v4 == -1 )
  {
    byte_182AC9 = 0;
    byte_182AC8 = 2;
    word_182ACC = curColonyPlanet_19F7BC;
  }
  else
  {
    byte_182AC9 = 1;
    byte_182AC8 = 0;
    word_19F9EE = -1;
  }
  sub_119441();
  sub_117174(3);
  SetColonyScreenHelp_CDB01();
  v5 = (uint8_t*)colonies_192B18;
  LOWORD(a2) = currentPlayer_19999C;
  currentPlayer_19999C = (int8_t)colonies_192B18[curColony_19F7A8].owner;
  v6 = LoadColonyBuildingGraphics_B0A24();
  ServiceAudioTick_FE8BE((int)v6, v5, a1, a2);
  v7 = LoadColonyPopupPictures2_C52F6();
  ServiceAudioTick_FE8BE((int)v7, v5, a1, a2);
  v8 = sub_BB7DB();
  ServiceAudioTick_FE8BE((int)v8, v5, a1, a2);
  v9 = sub_BB7BB();
  ServiceAudioTick_FE8BE((int)v9, v5, a1, a2);
  v10 = LoadColonyLeaderPicture_BB8DD();
  ServiceAudioTick_FE8BE(v10, v5, a1, a2);
  sub_B5FBE();
  v11 = sub_AF74F();
  ServiceAudioTick_FE8BE((int)v11, v5, a1, a2);
  v12 = LoadStarPictures_BB91D();
  ServiceAudioTick_FE8BE(v12, v5, a1, a2);
  LoadColonyPopupPictures_BB822();
  if ( byte_182AC9 )
  {
    sub_BC30B((int16_t)curColony_19F7A8, 0);
    if ( currentScreen_199A08 != returnScreen_199A10 )
      word_19F9E8 = returnScreen_199A10;
    ClearFields_11C2F0();
    SetFontEffectColors_120DED(80, 80);
    SetColonyFont_BB04E(3u);
    SetMouseList_123E6C((int)unk_1828C0, 1);
    SetPageOff_124D41();
    sub_124C08();
    if ( sub_C5C85() )
      FadeOut_C5BB9();
    LoadPalette_1205E6(1, 0, 255);
    v14 = LoadColonyGraphic_BBA8E(0);
    FlicUnpackIfNeeded_12B79D(v14);
    sub_133237();
    if ( sub_C5C85() )
    {
      SetPaletteDarkness_132C80(100);
      ClearPaletteChanged_131922(0, 255);
    }
    ApplyPaletteChanges_131F7B();
    sub_BAE88();
    ClearFields_11C2F0();
    sub_C683E();
    sub_BF456();
    redrawBackground_182ACA = 1;
    AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
    v2 = Fill_128C32(0, 0, 639, 479, 0);   /* C07F1 */
    DrawColonyScreen_BED21(v2, v3);
    FadeIn_C5C44();
    sub_124C08();
    v15 = 1;
    SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
    ShowPlaceOrdersPrompt_C035E((uint16_t)a2);
    do
    {
      MarkTime_12C2A0();
      ++dword_19F7B4;
      if ( v22 )
      {
        ClearFields_11C2F0();
        sub_C683E();
        sub_BF456();
        v20 = 0;
      }
      LOBYTE(v16) = DrawColonyScreen_BED21(v2, v3);
      v17 = TogglePagesWithAudio_1077D(v16, v15, 639, a2);
      v20 = GetInput_1171AB(v17, v15, 639, 479);
      v21 = GetHoverField_114177();
      v15 = (int)&v21;
      v22 = (_WORD)v20 != 0;
      if ( !sub_C02F9((int16_t *)&v20, (int16_t *)&v21, a2) )
        v23 = 1;
      ReleaseTime_12C2C6(1);
    }
    while ( !v23
         && (byte_182AC9 && (_WORD)v20 != word_182AD1
          || !byte_182AC9 && ((_WORD)v20 != word_182ACF[0] || (_WORD)v20 != word_182AD1)) );
    AbortColonistDrag_BB2CB((uint16_t)a2);
    ClearFields_11C2F0();
    sub_C683E();
    DeactivateAutoFunction_119281();
    byte_182ACE = 0;
    currentPlayer_19999C = (int16_t)a2;
    if ( !v23 )
    {
      v18 = (int16_t)curColony_19F7A8;
      PurgeColonyBuildQueue_BAA3B(curColony_19F7A8);
      v19 = (uint8_t*)colonies_192B18 + 361 * v18;
      if ( *(int16_t *)(v19 + 277) == -1 )
        *(_WORD *)(v19 + 277) = -2;
      if ( currentScreen_199A08 == returnScreen_199A10 )
      {
        currentScreen_199A08 = word_19F9E8;
        returnScreen_199A10 = word_19F9E8;
      }
      else
      {
        currentScreen_199A08 = returnScreen_199A10;
      }
    }
    DeactivateHelpList_1196F7();
    return SetRandomSeed_124820(v3);
  }
  else
  {
    result = returnScreen_199A10;
    currentScreen_199A08 = returnScreen_199A10;
  }
  return result;
}
// 182AC8: using guessed type char byte_182AC8;
// 182AC9: using guessed type char byte_182AC9;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACC: using guessed type int16_t word_182ACC;
// 182ACE: using guessed type char byte_182ACE;
// 182ACF: using guessed type int16_t word_182ACF[];
// 182AD1: using guessed type int16_t word_182AD1;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 19F7A8: using guessed type int curColony_19F7A8;
// 19F7B4: using guessed type int dword_19F7B4;
// 19F7B8: using guessed type int curColonyStar_19F7B8;
// 19F7BC: using guessed type int curColonyPlanet_19F7BC;
// 19F7C8: using guessed type int curColonyOrbit_19F7C8;
// 19F82C: using guessed type int dword_19F82C;
// 19F9E8: using guessed type int16_t word_19F9E8;
// 19F9EE: using guessed type int16_t word_19F9EE;
// 19F9F0: using guessed type int16_t word_19F9F0;


//----- (000C0965) --------------------------------------------------------
/* wave 182: 0xC0975 jumps into the tail of sub_BBB9F (LbxCacheLoad_127C27) */
int GetPlanetPicture_C0965(int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  return LbxCacheLoad_127C27((int)aPlanetsLbx, (int16_t)a1, lbxCachePool_193174);
}


//----- (000C097A) --------------------------------------------------------
void PictureToMouse_C097A(int16_t *a1)
{
  int v2; // ecx
  char *v3; // ebx
  int v4; // eax
  int16_t *v5; // ecx
  int16_t *v6; // eax

  ClearCursorImage_12E332(19);
  CreateBlankPicture_12D8F5(30, 30, dword_19F7C4);
  if ( (unsigned int)a1 < 0xFFFFFFFE )
  {
    if ( a1 != (int16_t *)-3 )
    {
      if ( *a1 > 24 || a1[1] > 24 )
      {
        if ( byte_182978 )
        {
          v4 = GetEString_CDF5C(290);
          DebugPrint_121CE5(0, 1, v4);
        }
        WaitForKey_12C574();
      }
      DrawPictureToBitmap_12F578(dword_19F7C4, (int)a1);
LABEL_14:
      v5 = (int16_t *)dword_19F7C4;
      v6 = (int16_t *)LoadColonyGraphic_BBA8E(15);
      AddPictureToBitmap_12F7E6(0, 0, v6, v5);
      sub_12E1E0(0, 0, 0, 0);   /* wave 184: C0A45 xor eax, eax */
      SetMouseList_123E6C((int)&unk_17CF0C, 1);
      return;
    }
    v2 = dword_19F7C4;
    v3 = (char *)GetEString_CDF5C(535);
  }
  else
  {
    if ( a1 == (int16_t *)-1 )
      goto LABEL_14;
    v3 = aWho;
    v2 = dword_19F7C4;
  }
  PrintToBitmap_122A6E(0, 0, (int)v3, v2);
  goto LABEL_14;
}
// 182978: using guessed type char byte_182978;
// 19F7C4: using guessed type int dword_19F7C4;


//----- (000C0A5F) --------------------------------------------------------
int16_t PictureToMouseSimple_C0A5F(int16_t *a1)
{
  int v3; // eax

  if ( *a1 > 24 || a1[1] > 24 )
  {
    if ( byte_182978 )
    {
      v3 = GetEString_CDF5C(290);
      DebugPrint_121CE5(0, 1, v3);
    }
    WaitForKey_12C574();
  }
  DrawPictureToBitmap_12F578(dword_19F7C4, (int)a1);
  ClearCursorImage_12E332(19);
  sub_12E1E0(0, 0, (int16_t *)dword_19F7C4, 19);
  return SetMouseList_123E6C((int)unk_17CF0C, 1);
}
// 182978: using guessed type char byte_182978;
// 19F7C4: using guessed type int dword_19F7C4;


//----- (000C0ABC) --------------------------------------------------------
void CancelColonistPick_C0ABC()
{
  ClearCursorImage_12E332(19);
  SetMouseList_123E6C((int)unk_17CF0C, 1);
  if ( word_182974 != -1 && (int16_t)FindPickedColonist_B9AD7(word_182974) != -1 )
    sub_1172D4();
}
// 182974: using guessed type int16_t word_182974;


//----- (000C0AF4) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xBB218 */
int ResetMouseCursor_C0AF4(void)
{
  int r1;

  r1 = SetMouseList_123E6C((int)(intptr_t)&defaultMouseList_17CF00, 1);
  sub_1172FC();
  return 0 /* eax after void sub_1172FC */;
}


//----- (000C0B09) --------------------------------------------------------
char sub_C0B09()
{
  int v0; // eax

  CreateBlankPicture_12D8F5(30, 30, dword_19F7C4);
  v0 = GetColonistPicture_BB54D(0, 2u, players_197F98[currentPlayer_19999C].picture);
  DrawPictureToBitmap_12F578(dword_19F7C4, v0);
  sub_13743E(dword_19F7C4, 240);
  sub_12DAFC(dword_19F7C4);
  return sub_12E64F((int16_t *)dword_19F7C4, (int16_t *)dword_19F7C4, 229, 0);
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7C4: using guessed type int dword_19F7C4;


//----- (000C0B81) --------------------------------------------------------
int sub_C0B81()
{
  return dword_19F7C4;
}
// 19F7C4: using guessed type int dword_19F7C4;


//----- (000C0B87) --------------------------------------------------------
int HandleColonyDebugKeys_C0B87()
{
  char *v0; // edi
  char *v1; // eax
  char *v2; // eax
  char *v3; // eax
  char *v4; // eax
  char *v5; // eax
  char *v6; // eax
  int v7; // eax
  int v8; // eax
  int result; // eax
  int v10; // edx
  int v11; // eax
  int v12; // eax
  int v13; // eax
  char v14[20]; // [esp+0h] [ebp-14h] BYREF

  strcpy(v14, (char *)GetEString_CDF5C(12));
  v0 = v14;
  v1 = (char *)GetEString_CDF5C(282);
  _wcpp_1_unwind_leave(0, 23, v1);
  v2 = (char *)GetEString_CDF5C(433);
  _wcpp_1_unwind_leave(0, 22, v2);
  v3 = (char *)GetEString_CDF5C(406);
  _wcpp_1_unwind_leave(0, 21, v3);
  v4 = (char *)GetEString_CDF5C(212);
  _wcpp_1_unwind_leave(0, 20, v4);
  v5 = (char *)GetEString_CDF5C(287);
  _wcpp_1_unwind_leave(0, 19, v5);
  v6 = (char *)GetEString_CDF5C(191);
  _wcpp_1_unwind_leave(0, 18, v6);
  v14[0] = WaitForKey_12C574();
  v14[1] = 0;
  v7 = GetEString_CDF5C(407);
  if ( !stricmp(v14, v7) )
  {
    v0 = (char *)colonies_192B18;
    redrawBackground_182ACA = 1;
    colonies_192B18[curColony_19F7A8].buildProgress += 100;
  }
  v8 = GetEString_CDF5C(434);
  if ( !stricmp(v14, v8) )
  {
    result = 361 * curColony_19F7A8;
    redrawBackground_182ACA = 1;
    colonies_192B18[curColony_19F7A8].buildProgress += 10000;
  }
  else
  {
    v10 = GetEString_CDF5C(214);
    result = stricmp(v14, v10);
    if ( result )
    {
      v12 = GetEString_CDF5C(288);
      if ( !stricmp(v14, v12) )
      {
        result = (uint8_t*)players_197F98;
        players_197F98[currentPlayer_19999C].totalFreighters += 5;
      }
      else
      {
        v13 = GetEString_CDF5C(192);
        if ( !stricmp(v14, v13) )
        {
          result = (uint8_t*)players_197F98;
          players_197F98[currentPlayer_19999C].bc += 100;
        }
        else
        {
          return UpdateColonyScreen_BB1A6(curColony_19F7A8, (int)v0);
        }
      }
    }
    else if ( byte_182AC8 == 2 )
    {
      result = sub_BB082(word_182ACC, v10);
      if ( !(_BYTE)result )
      {
        v11 = GetEString_CDF5C(416);
        sub_C5B5F(v11);
        word_19994C = 0;
        DeactivateAutoFunction_119281();
        redrawBackground_182ACA = 1;
        AssignAutoFunction_1191CA((int)DrawColonyScreen_BED21, 1);
        return SetColonyScreenHelp_CDB01();
      }
    }
  }
  return result;
}
// FE8D5: using guessed type int _wcpp_1_unwind_leave(_DWORD, _DWORD, char *, ...);
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 182AC8: using guessed type char byte_182AC8;
// 182ACA: using guessed type char redrawBackground_182ACA;
// 182ACC: using guessed type int16_t word_182ACC;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F7A8: using guessed type int curColony_19F7A8;


//----- (000C0DBC) --------------------------------------------------------
/* wave 182: rewritten from the asm - picture of a planet (file name
   string 222, entry = type + 5 * owner colour); 0xC0E18 jumps into the tail
   of sub_BBB9F (LbxCacheLoad_127C27). */
int sub_C0DBC(int a1)
{
  uint8_t *v1; // eax
  uint8_t v2; // bl

  v1 = (uint8_t *)planets_1930D4 + 17 * (int16_t)a1;
  if ( *(int16_t *)v1 == -1 )
    v2 = v1[8];
  else
    v2 = *((uint8_t *)colonies_192B18 + 361 * *(int16_t *)v1 + 226);
  return LbxCacheLoad_127C27(GetEString_CDF5C(222), (int16_t)(v1[5] + 5 * v2), lbxCachePool_193174);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000C0E1D) --------------------------------------------------------
void sub_C0E1D( int a1, int a2, int a3)
{
  int v4; // eax
  int v5; // eax
  _BYTE v6[2000]; // [esp+0h] [ebp-7D8h] BYREF
  int v7; // [esp+7D0h] [ebp-8h]
  int v8; // [esp+7D4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v8 = a3;
  SetFontStyleShadow_120CCB(1, (int)&unk_182C2E);
  Fill_128C32((int16_t)(a1 + 5), (int16_t)(a2 + 2), (int16_t)(a1 + 176), (int16_t)(a2 + 195), 233);
  v4 = sub_C0DBC(a3);   /* wave 182: 0xC0E73 */
  RemapPicture_133C9C(v4, (int16_t)a2);
  v7 = a1;
  v5 = LoadColonyGraphic_BBA8E(14);
  FlicDraw_12A478(a1, a2, v5);
  FormatColonyInfo_CA16D(a3, (int)v6);
  /* wave 182: 0xC0ECA - esi = a1, edi = a2 */
  sub_1031AA((int16_t)(a1 + 14), (int16_t)(a2 + 45), 154, 140, (int)v6, 0);
}


