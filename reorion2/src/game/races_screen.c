#include <stdarg.h>
#include "orion_common.h"

/* races screen (0x10A6C0 - 0x10CFD7) */

typedef struct {
  int16_t x, y, right, bottom;
} type_icon_row_place;

static void InitIconRow_10CE64(type_icon_row *row, const type_icon_row_place *place, int16_t count, type_flic_header *picture, void *bitmap);

/* the races the player is allied or at war with, one on a line */
static void ListRaces(char *text, int16_t player, bool wars)
{
  bool found = false;

  text[0] = 0;
  for ( int16_t other = 0; other < numPlayers_199998; ++other )
  {
    int8_t policy = players_197F98[player].foreignPolicies[other];

    if ( other == player || (wars ? (uint16_t)policy < 4 : policy != 2) )
      continue;
    strcat(text, players_197F98[other].race);
    strcat(text, asc_17A31B);
    found = true;
  }
  if ( !found )
  {
    LoadLbxMessage_249F9(aBilltextLbx_1, wars ? 30 : 29, text, 40);
    strcat(text, asc_17A31B);
  }
}

//----- (0010A6C0) --------------------------------------------------------
/* the report about another player */
void DrawRaceRelations_10A6C0(int16_t player)
{
  static const type_icon_row_place spiesPlace = { 24, 216, 187, 239 };
  const type_player *other = &players_197F98[player];
  int pictures[10];                /* RACERPRT.LBX: the background, a button and the pictures of DrawTechReview */
  type_flic_header *portrait;
  type_flic_header *spyPicture;
  type_icon_row spies;
  uint16_t numSpies;
  int16_t field;
  char character[128];
  char allies[128];
  char enemies[128];
  char title[40];
  char enemiesTitle[40];
  char report[256];
  char value[4] = "";

  curPlayerPtr_192BD8 = &players_197F98[player];
  strcpy(character, (const char *)(intptr_t)dword_197FA0[other->personality]);
  if ( other->objective != 100 )
  {
    strcat(character, "\r");
    strcat(character, (const char *)(intptr_t)dword_192210[other->objective]);
  }
  sub_103C23(0, (int)(intptr_t)value);
  ClearFields_11C2F0();
  SetRaceRelationsHelp_103AB7();
  sub_1172FC();
  ServiceAudioTick_FE8BE(0);
  portrait = (type_flic_header *)LbxReload_126AFD(aRacesLbx_0, other->picture + 32, mainPool_192ED4);
  spyPicture = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx_0, other->picture + 46, mainPool_192ED4);
  ServiceAudioTick_FE8BE(0);
  for ( int i = 0; i < 10; ++i )
  {
    pictures[i] = (int)(intptr_t)LbxReloadNext_126B42(aRacerprtLbx, i, mainPool_192ED4);
    ServiceAudioTick_FE8BE(0);
  }
  numSpies = GetSpyCount_1026CF(player, currentPlayer_19999C);
  InitIconRow_10CE64(&spies, &spiesPlace, numSpies, spyPicture, 0);
  ListRaces(allies, player, false);
  ListRaces(enemies, player, true);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_1, 31, title, 40);
  LoadLbxMessage_249F9(aBilltextLbx_1, 32, enemiesTitle, 40);
  ServiceAudioTick_FE8BE(0);
  sprintf(report, "%s\n%s\n%s\n%s", title, allies, enemiesTitle, enemies);
  byte_199F00 = 1;
  word_1AD204 = (int16_t)AddButtonField_1151B0(534, 433, (int)&unk_17A32C, (_WORD *)(intptr_t)pictures[1], asc_17A32A, 40);
  do
  {
    if ( word_19994C == 1 )
      RestoreFieldCount_119400(word_1AD204);
    word_19994C = 0;
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    sub_129130(212, 23, 620, 457, 178, 179, 179);
    FlicDraw_12A478(0, 0, (type_flic_header *)(intptr_t)pictures[0]);
    if ( byte_199F00 )
      ResetPaletteDarkness_102CDF();
    FlicDraw_12A478(70, 28, portrait);
    DrawFrame_1297C3(70, 28, 76, 88, 1, byte_1840B7[other->color]);
    ServiceAudioTick_FE8BE(0);
    DrawFrame_1297C3(71, 29, 74, 86, 1, byte_1840BF[other->color]);
    SetFontStyle_120BB5(3, &unk_183F3A);
    sub_1031C6(42, 135, 128, 26, (int)(intptr_t)other->name, 2);
    SetFontStyle_120BB5(4, &unk_183F3A);
    sub_1031C6(24, 167, 164, 42, (int)(intptr_t)character, 2);
    if ( numSpies )
    {
      DrawIconRow_10CFD7(&spies);
      SetFontStyle_120BB5(2, &unk_183F3A);
      if ( numSpies == 1 )
      {
        LoadLbxMessage_249F9(aBilltextLbx_1, 75, title, 40);
      }
      else
      {
        LoadLbxMessage_249F9(aBilltextLbx_1, 74, title, 40);
        DecodeMsgNum_24E08(title, numSpies, 40);
      }
    }
    else
    {
      SetFontStyle_120BB5(3, &unk_183F3A);
      LoadLbxMessage_249F9(aBilltextLbx_1, 28, title, 40);
    }
    PrintShrinkToFitAlign2_102FA8(24, 222, (int)(intptr_t)title, 164);
    ServiceAudioTick_FE8BE(0);
    SetFontStyle_120BB5(4, &unk_183F3A);
    sub_10323B(24, 291, 164, 170, (int)(intptr_t)report, 2);
    CopyOffToBack_124DEC();
    FadeIn_C5C44();
    byte_199F00 = 0;
    byte_183F42 = 1;
    Hook150_1E1F26((int)(intptr_t)mainPool_192ED4);   /* 1.50 10AC36 */
    field = DrawTechReview_108073(&pictures[2], word_1AD204 + 1, player);
    Hook150_1E1F37((int)(intptr_t)mainPool_192ED4);   /* 1.50 10AC5B */
    ServiceAudioTick_FE8BE(0);
    byte_183F42 = 0;
  }
  while ( field != word_1AD204 );
  FadeOut_C5BB9();
  curPlayerPtr_192BD8 = &players_197F98[currentPlayer_19999C];
}


static const type_icon_row_place spyPlaces[7] = {
  { 121, 98, 307, 122 }, { 121, 205, 307, 229 }, { 121, 311, 307, 335 }, { 121, 417, 307, 441 },
  { 333, 98, 519, 122 }, { 333, 206, 519, 230 }, { 333, 311, 519, 335 }
};
static const type_icon_row_place homeSpiesPlace = { 332, 392, 613, 415 };
static const type_icon_row_place draggedSpiesPlace = { 0, 0, 186, 24 };

/* gives the spies the port took from a row back to a row; the mission of the panel does not change by it */
static void DropSpiesBack(type_race_panel *panels, type_icon_row *source, int16_t panel, int16_t mission)
{
  DropSpies_10CCC5(source);
  if ( source != homeSpies_1AD398 )
    panels[panel].spyMission = mission;
}

static void LoadRacesMessages(void)
{
  ServiceAudioTick_FE8BE(0);
  for ( int i = 0; i < 17; ++i )   /* the names of the relations */
  {
    LoadLbxMessage_249F9(aBilltextLbx_0, 33 + i, &byte_1AD494[15 * i], 15);
    ServiceAudioTick_FE8BE(0);
  }
  LoadLbxMessage_249F9(aBilltextLbx_0, 50, byte_1AD404, 20);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 51, byte_1AD418, 20);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 52, byte_1AD440, 20);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 53, byte_1AD42C, 20);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 57, byte_1AD472, 30);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 58, byte_1AD454, 30);
  LoadLbxMessage_249F9(aBilltextLbx_0, 59, byte_1AD2D4, 80);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 60, byte_1AD284, 80);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 76, byte_1AD3A0, 100);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltextLbx_0, 77, byte_1AD334, 100);
  ServiceAudioTick_FE8BE(0);
  LoadLbxMessage_249F9(aBilltex2Lbx_0, 26, byte_1AD20C, 120);
  ServiceAudioTick_FE8BE(0);
}

/* the audience in a network game, the other player has to agree with it */
static void OpenNetAudience(int16_t player)
{
  char text[80];
  int message;

  if ( players_197F98[player].objective == 100 )
  {
    bool answered = false;
    bool cancelled = false;
    int16_t state;

    byte_1AD593 = 1;
    state = sub_FA3F6((int8_t)player);   /* 10B71C - sub_FA521 gets its ah */
    while ( !answered && !sub_FA521(state >> 8) && !cancelled && !sub_FA5A3(player) )
    {
      MarkTime_12C2A0();
      ClearFields_11C2F0();
      AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
      if ( (uint16_t)GetInput_1171AB(479) && sub_FA54B() )
        cancelled = true;
      if ( sub_FA5B9() )
        byte_1AD593 = 2;
      if ( sub_FA79B() )
        answered = true;
      DrawRacesScreen_10C8E0();
      TogglePagesWithAudio_1077D(0);
      ServiceAudioTick_FE8BE(0);
      state = ReleaseTime_12C2C6(2);
    }
    byte_1AD593 = 0;
    if ( sub_FA5A3(player) )
    {
      message = 55;
    }
    else if ( answered )
    {
      message = 56;
    }
    else
    {
      if ( !sub_FA521(0) )   /* wave 184: 10B905 movzx eax, al cleared ah */
      {
        sub_FA556();
        return;
      }
      DiplomacyScreen_16C4E(player);
      sub_FA5AA();
      return;
    }
    LoadLbxMessage_249F9(aBilltextLbx_0, message, text, 80);
    ShowMessage_77423((int)(intptr_t)text);
    sub_FA5AA();
  }
  else
  {
    bool cancelled = false;

    byte_1AD593 = 1;
    sub_FA270(player);
    while ( !sub_FA2A9() && !cancelled && !sub_FA3DC() )
    {
      MarkTime_12C2A0();
      ClearFields_11C2F0();
      AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
      if ( (uint16_t)GetInput_1171AB(479) )
        cancelled = true;
      DrawRacesScreen_10C8E0();
      TogglePagesWithAudio_1077D(0);
      ServiceAudioTick_FE8BE(0);
      ReleaseTime_12C2C6(2);
    }
    byte_1AD593 = 0;
    if ( cancelled )
    {
      sub_FA38F();
      while ( !(uint8_t)sub_FA3D1() )
        ServiceAudioTick_FE8BE(0);
    }
    else if ( sub_FA3DC() )
    {
      LoadLbxMessage_249F9(aBilltex2Lbx_0, 27, text, 80);
      ShowMessage_77423((int)(intptr_t)text);
    }
    else
    {
      DiplomacyScreen_16C4E(player);
      sub_FA2C5();
    }
  }
}

//----- (0010ACBA) --------------------------------------------------------
/* four buttons wait for the choice of a race: audience, report, ignore, war;
   the icons of the spies are dragged between the races and home */
void RacesScreen_10ACBA(void)
{
  static const uint8_t cursorPictures[5] = { 5, 61, 62, 5, 63 };
  type_race_panel panels[7];
  type_icon_row homeSpies;
  type_icon_row draggedSpies;
  int autoFunction;

  GetAutoFunction_107AF((_DWORD *)&autoFunction);
  SavePalette_131970();
  sub_1172D4();
  LoadRacesMessages();
  FadeOut_C5BB9();
  while ( 1 )
  {
    type_icon_row *source = 0;      /* the dragged spies come from it */
    int16_t sourcePanel = -1;
    int16_t sourceMission = -1;
    int16_t button = 0;             /* the pressed button */
    int16_t exitField, audienceField, reportField, ignoreField, warField, lastField, screenField;
    int16_t audienceState, reportState, ignoreState, warState;
    type_flic_header *background;
    type_flic_header *raceCursor;
    void *draggedBitmap;

    word_19994C = 0;
    ServiceAudioTick_FE8BE(0);
    curPlayerPtr_192BD8 = &players_197F98[currentPlayer_19999C];
    racePanels_1AD330 = panels;
    homeSpies_1AD398 = &homeSpies;
    draggedSpies_1AD39C = &draggedSpies;
    ServiceAudioTick_FE8BE(0);
    SetRacesScreenHelp_103AA2();
    ClearFields_11C2F0();
    SetPageOff_124D41();
    sub_124C08();
    ServiceAudioTick_FE8BE(0);
    draggedBitmap = AllocateFirstBlock_110CEE(mainPool_192ED4, GetPictureBufferSize_12DAA4(187, 25));
    CreateBlankPicture_12D8F5(187, 25, draggedBitmap);
    ServiceAudioTick_FE8BE(0);
    background = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 0, mainPool_192ED4);
    ServiceAudioTick_FE8BE(0);
    spyCursor_1AD32C = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 1, mainPool_192ED4);
    ServiceAudioTick_FE8BE(0);
    racesCursor_1AD328 = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 4, mainPool_192ED4);
    ServiceAudioTick_FE8BE(0);
    raceCursor = (type_flic_header *)LbxReloadNext_126B42(
                   aRacesLbx, (uint8_t)language_199CAE < 5 ? cursorPictures[(uint8_t)language_199CAE] : 5, mainPool_192ED4);
    ServiceAudioTick_FE8BE(0);
    netMessageBox_1AD324 = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 59, mainPool_192ED4);
    ServiceAudioTick_FE8BE(0);
    sub_24E96((int)(intptr_t)racesCursor_1AD328);
    sub_102597(0, 0);
    ServiceAudioTick_FE8BE(0);
    InitRacePanels_10BA3D(panels, &homeSpies);
    ServiceAudioTick_FE8BE(0);
    draggedSpies.x = draggedSpiesPlace.x;
    draggedSpies.y = draggedSpiesPlace.y;
    draggedSpies.right = draggedSpiesPlace.right;
    draggedSpies.bottom = draggedSpiesPlace.bottom;
    draggedSpies.count = 0;
    draggedSpies.iconWidth = 0;
    draggedSpies.picture = 0;
    draggedSpies.bitmap = draggedBitmap;
    draggedSpies.clear = sub_10CDC1;
    LayoutIconRow_10CDD8(&draggedSpies);
    ServiceAudioTick_FE8BE(0);
    Fill_128C32(0, 0, 639, 479, 0);
    FlicDraw_12A478(0, 0, background);
    ServiceAudioTick_FE8BE(0);
    if ( GetFadeStart_C5BB0() > 0 )
      ResetPaletteDarkness_102CDF();
    sub_131B34();
    ServiceAudioTick_FE8BE(0);
    SetFontEffectColors_120DED(177, 177);
    DrawRacePortraits_10BDED(panels);
    ServiceAudioTick_FE8BE(0);
    DrawRaceTreaties_10BFBD(panels);
    ServiceAudioTick_FE8BE(0);
    sub_10248B(0, 0);
    LoadRacesScreenGraphics_10BD50(panels);
    ServiceAudioTick_FE8BE(0);
    CopyOffToBack_124DEC();
    lastField = AddRacesButtons_10C4E9(&exitField, &audienceField, &audienceState, &reportField, &reportState,
                                       &ignoreField, &ignoreState, &warField, &warState);
    ServiceAudioTick_FE8BE(0);
    AddSpyFields_10C670(panels, lastField);
    screenField = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
    AssignAutoFunction_1191CA(DrawRacesScreen_10C8E0, 2);
    ServiceAudioTick_FE8BE(0);
    DrawRacesScreen_10C8E0();
    ServiceAudioTick_FE8BE(0);
    ClearPaletteChanged_131922(0, 255);
    TogglePagesWithAudio_1077D(0);
    FadeIn_C5C44();
    draggingSpies_1AD594 = 0;
    choosingRace_1AD595 = 0;
    while ( 1 )
    {
      int16_t field = GetInput_1171AB(0);

      if ( word_19994C )
      {
        if ( draggingSpies_1AD594 )
          DropSpies_10CCC5(source);
        StoreSpies_10C88D(panels);
        break;
      }
      if ( field < 0 )
        field = -field;
      if ( !field )
      {
        MarkTime_12C2A0();
        DrawRacesScreen_10C8E0();
        TogglePagesWithAudio_1077D(0);
        ReleaseTime_12C2C6(2);
      }
      else if ( field == exitField )
      {
        if ( draggingSpies_1AD594 )
          DropSpiesBack(panels, source, sourcePanel, sourceMission);
        StoreSpies_10C88D(panels);
        FadeOut_C5BB9();
        SetAutoFunction_107BA(&autoFunction);
        DeactivateHelpList_1196F7();
        ResetMouseCursor_C0AF4();
        MarkPaletteChanged_1318D4(0, 255);
        RestorePalette_1319A3();
        ResetPaletteDarkness_102CDF();
        sub_1172FC();
        currentScreen_199A08 = 0;
        return;
      }
      else if ( field <= lastField )
      {
        bool cancel = choosingRace_1AD595;

        if ( draggingSpies_1AD594 )
        {
          DropSpiesBack(panels, source, sourcePanel, sourceMission);
          if ( !draggedSpies.count )
            draggingSpies_1AD594 = 0;
        }
        if ( field == reportField && (stars_19306C[0].name[14] & 4) != 0 )   /* option of the 1.50 patch, 169289 */
          cancel = true;
        if ( cancel )
        {
          sub_24E96((int)(intptr_t)racesCursor_1AD328);
          audienceState = 0;
          reportState = 0;
          ignoreState = 0;
          warState = 0;
          AddSpyFields_10C670(panels, lastField);
          button = 0;
          screenField = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
          choosingRace_1AD595 = 0;
        }
        else
        {
          /* the other buttons go up */
          if ( field == ignoreField || field == reportField || field == audienceField || field == warField )
          {
            if ( field != ignoreField )
              ignoreState = 0;
            if ( field != reportField )
              reportState = 0;
            if ( field != audienceField )
              audienceState = 0;
            if ( field != warField )
              warState = 0;
          }
          sub_1172FC();
          sub_11E718();
          sub_1172D4();
          sub_117493();
          CopyOffToBack_124DEC();
          AddRaceFields_10C7F6(panels, lastField);
          screenField = AddHiddenField_11438B(0, 0, 639, 479, asc_17A354, 0);
          button = field;
          PictureToMouseSimple_C0A5F((int16_t *)raceCursor);
          choosingRace_1AD595 = 1;
        }
      }
      else if ( !choosingRace_1AD595 )
      {
        int16_t panel;
        type_icon_row *row = FindSpyRow_10CBDF(field, &panel);

        audienceState = 0;
        reportState = 0;
        ignoreState = 0;
        warState = 0;
        if ( draggingSpies_1AD594 )
        {
          if ( row )
            DropSpies_10CCC5(row);
          else
            DropSpiesBack(panels, source, sourcePanel, sourceMission);
          if ( !draggedSpies.count )
          {
            draggingSpies_1AD594 = 0;
            source = 0;
          }
        }
        else if ( row && row->count )
        {
          MoveIcons_10CEBE(row, &draggedSpies, hoverSpies_1AD492);
          ShowDraggedSpies_10CC4D(spyCursor_1AD32C);
          draggingSpies_1AD594 = 1;
          source = row;
          sourcePanel = panel;
          sourceMission = panels[panel].spyMission;
        }
        for ( int i = 0; i < word_199934; ++i )
        {
          if ( !panels[i].spyMission )
            panels[i].spyMission = 3;
        }
      }
      else
      {
        int16_t player;

        if ( field == screenField )
          break;
        player = panels[field - lastField - 1].player;
        if ( button == ignoreField )
        {
          curPlayerPtr_192BD8->unknown3680[0] ^= 1 << player;
        }
        else if ( button == reportField )
        {
          sub_24E96((int)(intptr_t)racesCursor_1AD328);
          FadeOut_C5BB9();
          StoreSpies_10C88D(panels);
          DrawRaceRelations_10A6C0(player);
          ServiceAudioTick_FE8BE(0);
        }
        else if ( button == warField )
        {
          StoreSpies_10C88D(panels);
          if ( (int8_t)curPlayerPtr_192BD8->foreignPolicies[player] < 4 )
          {
            char text[120];

            strcpy(text, byte_1AD20C);
            DecodeMsgPlayer_24D30(text, player, 120);
            if ( (int16_t)ConfirmDialog_77658((int)(intptr_t)text) == 1 )
              players_197F98[currentPlayer_19999C].unknown2199[player] = 0;
          }
        }
        else if ( button == audienceField )
        {
          StoreSpies_10C88D(panels);
          players_197F98[currentPlayer_19999C].unknown3680[0] &= ~(1 << player);
          if ( gameMode_199F3A != 2 && gameMode_199F3A != 3 )
            DiplomacyScreen_16C4E(player);
          else
            OpenNetAudience(player);
        }
        break;
      }
    }
  }
}


//----- (0010BA3D) --------------------------------------------------------
void InitRacePanels_10BA3D(type_race_panel *panels, type_icon_row *homeSpies)
{
  type_flic_header *spyPicture;
  type_flic_header *markerPicture;
  type_flic_header *eliminatedPicture;

  memset(panels, 0, 7 * sizeof(type_race_panel));
  spyPicture = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, players_197F98[currentPlayer_19999C].picture + 46, mainPool_192ED4);
  markerPicture = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 2, mainPool_192ED4);
  eliminatedPicture = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 31, mainPool_192ED4);
  for ( int i = 0; i < 7; ++i )
  {
    type_race_panel *panel = &panels[i];
    type_player *player;
    int16_t relation;
    int level = 0;

    panel->markerPicture = markerPicture;
    if ( i >= word_199934 )
    {
      panel->empty = 1;
      continue;
    }
    panel->player = (uint8_t)byte_199BA3[i];
    player = &players_197F98[panel->player];
    relation = curPlayerPtr_192BD8->playerRelations[panel->player] + 100;
    while ( relation > (uint8_t)byte_183F7E[level] )
      ++level;
    panel->relationName = &byte_1AD494[15 * level];
    panel->name = (const char *)player + 1;
    panel->picture = player->picture;
    panel->relationY = (uint8_t)byte_183F64[relation / 8] + word_18400F[2 * i] - 6;
    panel->eliminatedPicture = eliminatedPicture;
    if ( player->eliminated )
    {
      panel->eliminated = 1;
    }
    else
    {
      int16_t count = sub_102711(panel->player);

      panel->spyMission = sub_102739(panel->player) + 1;
      InitIconRow_10CE64(&panel->spies, &spyPlaces[i], count, spyPicture, 0);
      for ( int b = 0; b < 3; ++b )
        panel->missionButtons[b] = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 10 + 7 * b + i, mainPool_192ED4);
    }
    panel->portrait = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, (int16_t)(panel->picture + 32), mainPool_192ED4);
  }
  InitIconRow_10CE64(homeSpies, &homeSpiesPlace, sub_10275F(), spyPicture, 0);
}


//----- (0010BD50) --------------------------------------------------------
void LoadRacesScreenGraphics_10BD50(const type_race_panel *panels)
{
  type_flic_header *scale;

  MarkBlock_1112EC(mainPool_192ED4);
  scale = (type_flic_header *)LbxReloadNext_126B42(aRacesLbx, 3, mainPool_192ED4);
  for ( int i = 0; i < 7; ++i )
  {
    int16_t markerY = word_18400F[2 * i] + 75;

    if ( i < word_199934 )
    {
      FlicDraw_12A478(word_18400D[2 * i], word_18400F[2 * i], scale);
      markerY = panels[i].relationY;
    }
    FlicDraw_12A478(word_184029[i], markerY, panels[i].markerPicture);
  }
  ReleaseBlock_1113CC(mainPool_192ED4);
}


//----- (0010BDED) --------------------------------------------------------
void DrawRacePortraits_10BDED(const type_race_panel *panels)
{
  for ( int i = 0; i < word_199934; ++i )
  {
    int16_t x = word_183FF1[2 * i];
    int16_t y = word_183FF3[2 * i];
    uint8_t color = players_197F98[panels[i].player].color;

    FlicDraw_12A478(x, y, panels[i].portrait);
    if ( panels[i].eliminated )
      FlicDraw_12A478(x, y, panels[i].eliminatedPicture);
    DrawFrame_1297C3(x, y, 76, 88, 1, byte_1840B7[color]);
    DrawFrame_1297C3(x + 1, y + 1, 74, 86, 1, byte_1840BF[color]);
    PutPixel_12972D(x, y, byte_1840C7[color]);
    PutPixel_12972D(x + 75, y, byte_1840C7[color]);
    PutPixel_12972D(x, y + 87, byte_1840C7[color]);
    PutPixel_12972D(x + 75, y + 87, byte_1840C7[color]);
  }
}

static const char *ResearchUnit(int16_t amount)
{
  if ( language_199CAE == 1 )
    return amount < 0 ? aMc_0 : aFp_1;
  if ( amount < 0 )
    return aBc_0;
  return language_199CAE == 4 ? aPr_1 : aRp_0;
}

/* the treaties and tributes between the current player and the other one */
static void ListTreaties(char *text, int16_t other)
{
  const type_player *player = curPlayerPtr_192BD8;
  int16_t policy = (int8_t)player->foreignPolicies[other];
  char line[80];

  text[0] = 0;
  if ( policy > 0 )
  {
    strcpy(text, (const char *)(intptr_t)dword_199150[policy < 6 ? policy : 5]);
    strupr(text);
  }
  if ( player->researchTreaties[other] )
  {
    int16_t amount = player->researchIncomes[other];

    sprintf(line, "\r%s%i%s", byte_1AD472, amount, ResearchUnit(amount));
    strcat(text, line);
  }
  if ( player->tradeTreaties[other] )
  {
    sprintf(line, language_199CAE == 1 ? "\r%s%iMC" : "\r%s%iBC", byte_1AD454, player->tradeIncomes[other]);
    strcat(text, line);
  }
  if ( player->tributes[other] || players_197F98[other].tributes[currentPlayer_19999C] )
  {
    int16_t tribute = player->tributes[other];

    strcat(text, (const char *)&off_17A37E);
    if ( tribute )
    {
      strcpy(line, byte_1AD2D4);
    }
    else
    {
      strcpy(line, byte_1AD284);
      tribute = players_197F98[other].tributes[currentPlayer_19999C];
    }
    DecodeMsgNum_24E08(line, tribute == 1 ? 5 : 10, 64);
    strcat(text, line);
  }
  if ( !text[0] )
    strcpy(text, (const char *)(intptr_t)dword_199150[0]);
}

static void DrawRaceName(const type_race_panel *panel, int i)
{
  SetFontStyleOutline_120D79(2, &unk_1840AF);
  PrintShrinkToFitAlign2_102FA8(word_183FF1[2 * i], word_183FF3[2 * i] + 76, (int)(intptr_t)panel->name, 76);
}

//----- (0010BFBD) --------------------------------------------------------
void DrawRaceTreaties_10BFBD(const type_race_panel *panels)
{
  char text[200];
  int16_t spyDefense;
  int16_t spyAttack;

  for ( int i = 0; i < 7; ++i )
  {
    const type_race_panel *panel = &panels[i];
    int16_t x = word_184037[2 * i];
    int16_t y = word_184039[2 * i];
    bool noContact = !panel->empty && IsPlayerOmniscient_79E06(currentPlayer_19999C)
                  && !players_197F98[currentPlayer_19999C].playerContacts[panel->player];

    if ( panel->empty || noContact )
    {
      SetFontStyle_120BB5(4, &unk_1840A7);
      PrintCentered_1210FD(x + 91, y + 10, byte_1AD418);
      if ( noContact )
        DrawRaceName(panel, i);
      continue;
    }
    DrawRaceName(panel, i);
    if ( panel->eliminated )
      continue;
    ListTreaties(text, panel->player);
    SetFontStyle_120BB5(2, &unk_1840A7);
    sub_1031C6(x, y, 182, 43, (int)(intptr_t)text, 2);
  }
  SetFontStyle_120BB5(3, &unk_1840A7);
  sub_100A83((_BYTE *)curPlayerPtr_192BD8, (_WORD *)&spyDefense, (_WORD *)&spyAttack);
  sprintf(text, "%s%hi%%", byte_1AD440, spyDefense);
  PrintShrinkToFitAlign2_102FA8(417, 372, (int)(intptr_t)text, 98);
  sprintf(text, "%s%hi%%", byte_1AD42C, spyAttack);
  PrintShrinkToFitAlign2_102FA8(519, 372, (int)(intptr_t)text, 97);
}


//----- (0010C4E9) --------------------------------------------------------
/* returns the last field */
int16_t AddRacesButtons_10C4E9(int16_t *exitField, int16_t *audienceField, int16_t *audienceState,
                               int16_t *reportField, int16_t *reportState, int16_t *ignoreField, int16_t *ignoreState,
                               int16_t *warField, int16_t *warState)
{
  ClearFields_11C2F0();
  *exitField = (int16_t)AddButtonField_1151B0(535, 433, (int)&byte_17A356, (_WORD *)LbxReloadNext_126B42(aRacesLbx, 9, mainPool_192ED4),
                                              (_BYTE *)&off_17A37E + 2, 40);
  *audienceState = 0;
  *reportState = 0;
  *ignoreState = 0;
  *warState = 0;
  if ( word_199934 <= 0 )
  {
    *ignoreField = 0;
    *reportField = 0;
    *audienceField = 0;
    *warField = 0;
  }
  else
  {
    *ignoreField = AddToggleButtonField_11523B(429, 444, (int)&byte_17A356, (_WORD *)LbxReloadNext_126B42(aRacesLbx, 6, mainPool_192ED4),
                                               (int)(intptr_t)ignoreState, byte_17A382, 40);
    *reportField = Hook150_1E4C28(429, 423, (int)&byte_17A356, (_WORD *)LbxReloadNext_126B42(aRacesLbx, 7, mainPool_192ED4),
                                  (int)(intptr_t)reportState, aRad, 40);   /* 1.50 10C5CD */
    *audienceField = AddToggleButtonField_11523B(334, 423, (int)&byte_17A356, (_WORD *)LbxReloadNext_126B42(aRacesLbx, 8, mainPool_192ED4),
                                                 (int)(intptr_t)audienceState, &aRad[1], 40);
    *warField = AddToggleButtonField_11523B(334, 444, (int)&byte_17A356, (_WORD *)LbxReloadNext_126B42(aRacesLbx, 60, mainPool_192ED4),
                                            (int)(intptr_t)warState, &aRad[2], 40);
  }
  return GetFieldCount_113E65() - 1;
}


//----- (0010C670) --------------------------------------------------------
void AddSpyFields_10C670(type_race_panel *panels, int16_t lastField)
{
  if ( word_199934 <= 0 )
    return;
  RestoreFieldCount_119400(lastField);
  homeSpiesField_1AD490 = AddHiddenField_11438B(328, 386, 613, 415, (_BYTE *)&byte_17A356, 0);
  for ( int i = 0; i < word_199934; ++i )
  {
    static const uint8_t buttonX[3] = { 0, 76, 149 };
    type_race_panel *panel = &panels[i];

    for ( int b = 0; b < 3; ++b )
      AddMultiButtonField_115383(word_18406F[2 * i] + buttonX[b], word_184071[2 * i], (int)&byte_17A356,
                                 (_WORD *)panel->missionButtons[b], (int)(intptr_t)&panel->spyMission, b + 1, (_BYTE *)&byte_17A356, 41);
    panel->spyField = AddHiddenField_11438B(word_184053[2 * i], word_184055[2 * i] - 6,
                                            word_184053[2 * i] + 187, word_184055[2 * i] + 25, (_BYTE *)&byte_17A356, 0);
    panel->relationField = AddHiddenField_11438B(word_18400D[2 * i] - 6, word_18400F[2 * i] - 6,
                                                 word_18400D[2 * i] + 8, word_18400F[2 * i] + 88, (_BYTE *)&byte_17A356, 0);
  }
}


//----- (0010C7F6) --------------------------------------------------------
/* a race can be chosen in the half of the screen next to its portrait */
void AddRaceFields_10C7F6(type_race_panel *panels, int16_t lastField)
{
  if ( word_199934 <= 0 )
    return;
  RestoreFieldCount_119400(lastField);
  for ( int i = 0; i < word_199934; ++i )
  {
    int16_t x = i < 4 ? 0 : 320;
    int16_t y = word_183FF3[2 * i];

    panels[i].spyField = AddHiddenField_11438B(x, y, x + 319, y + 88, (_BYTE *)&byte_17A356, 0);
  }
  homeSpiesField_1AD490 = 9999;
}


//----- (0010C88D) --------------------------------------------------------
void StoreSpies_10C88D(const type_race_panel *panels)
{
  for ( int i = 0; i < word_199934; ++i )
  {
    if ( panels[i].spyMission > 0 )
      sub_10280D(panels[i].player, panels[i].spyMission - 1);   /* 10C8AE dec eax; movsx edx, ax */
    sub_1027D9(panels[i].player, panels[i].spies.count);
  }
  sub_10283D(homeSpies_1AD398->count);
}


//----- (0010C8E0) --------------------------------------------------------
void DrawRacesScreen_10C8E0()
{
  char text[100];
  int16_t hover = GetHoverField_114177();
  int16_t mouseX = GetMouseX_123ABA();
  int16_t mouseY = GetMouseY_123AE7();

  sub_1172FC();
  sub_11E718();
  sub_1172D4();
  for ( int i = 0; i < word_199934; ++i )
  {
    type_race_panel *panel = &racePanels_1AD330[i];
    int16_t x = word_183FF1[2 * i];
    int16_t y = word_183FF3[2 * i];

    DrawIconRow_10CFD7(&panel->spies);
    if ( choosingRace_1AD595 )
    {
      if ( panel->spyField == hover )
        DrawFrame_1297C3(x, y, 76, 88, 1, 255);
    }
    else if ( panel->spyField == hover )
    {
      if ( draggingSpies_1AD594 || panel->spies.count )
      {
        SetFontStyleOutline_120D79(2, &unk_1840AF);
        hoverSpies_1AD492 = DrawIconRowFrame_10CEF6(&panel->spies, mouseX, 255, true);
      }
    }
    else if ( panel->relationField == hover )
    {
      SetFontStyleOutline_120D79(2, &unk_1840AF);
      PrintCentered_1210FD(word_18400D[2 * i] + 4, panel->relationY + 1, panel->relationName);
    }
    if ( curPlayerPtr_192BD8->unknown3680[0] & (1 << panel->player) )
    {
      SetFontStyleOutline_120D79(1, &unk_1840AF);
      PrintCentered_1210FD(x + 37, y + 66, byte_1AD404);
    }
  }
  DrawIconRow_10CFD7(homeSpies_1AD398);
  if ( homeSpiesField_1AD490 == hover && (homeSpies_1AD398->count || draggingSpies_1AD594) )
  {
    SetFontStyleOutline_120D79(2, &unk_1840AF);
    hoverSpies_1AD492 = DrawIconRowFrame_10CEF6(homeSpies_1AD398, mouseX, 255, true);
  }
  if ( draggedSpies_1AD39C->count )
  {
    EnableClipping_12B634();
    FlicDraw_12A478(mouseX + 3, mouseY + 2, (type_flic_header *)draggedSpies_1AD39C->bitmap);
    DisableClipping_12B65C();
  }
  sub_131B5D(255, 10, 20, 5, 40, 60, 10, 7);
  SetFontStyleOutline_120D79(4, &unk_1840AF);
  if ( byte_1AD593 == 1 || byte_1AD593 == 2 )
  {
    bool waits = byte_1AD593 == 1;

    FlicDraw_12A478(133, 191, netMessageBox_1AD324);
    strcpy(text, waits ? byte_1AD3A0 : byte_1AD334);
    DecodeMsgPlayer_24D30(text, sub_FA5C6(), 100);   /* wave 182: 0x10CB72 */
    PrintWrappedTextAltEx_103BC4(143, waits ? 218 : 209, 350, (int)(intptr_t)text, 2);
  }
}


//----- (0010CBDF) --------------------------------------------------------
/* the row of spies with the input field or 0; panel = the index of its race */
type_icon_row *FindSpyRow_10CBDF(int16_t field, int16_t *panel)
{
  *panel = 0;
  if ( field == homeSpiesField_1AD490 )
    return homeSpies_1AD398;
  for ( ; *panel < word_199934; ++*panel )
  {
    if ( field == racePanels_1AD330[*panel].spyField )
      return &racePanels_1AD330[*panel].spies;
  }
  return 0;
}


//----- (0010CC4D) --------------------------------------------------------
/* draws the dragged spies with the cursor and their number to a bitmap */
void ShowDraggedSpies_10CC4D(type_flic_header *cursor)
{
  char number[16];

  DrawIconRow_10CFD7(draggedSpies_1AD39C);
  AddPictureToBitmap_12F7E6(1, 1, (int16_t *)cursor, (int16_t *)draggedSpies_1AD39C->bitmap);
  if ( hoverSpies_1AD492 > 1 )
  {
    SetFontStyleOutline_120D79(2, &unk_1840AF);
    sprintf(number, "%i", hoverSpies_1AD492);
    PrintToBitmap_122A6E(8, 4, number, (type_flic_header *)draggedSpies_1AD39C->bitmap);
  }
  CancelColonistPick_C0ABC();
}


//----- (0010CCC5) --------------------------------------------------------
/* moves the dragged spies to the row; it holds 63 spies, the rest stays dragged */
void DropSpies_10CCC5(type_icon_row *row)
{
  int count = draggedSpies_1AD39C->count;

  if ( !count )
    return;
  if ( row->count + count > 63 )
  {
    count = 63 - row->count;
    hoverSpies_1AD492 = draggedSpies_1AD39C->count - count;
  }
  MoveIcons_10CEBE(draggedSpies_1AD39C, row, count);
  if ( draggedSpies_1AD39C->count )
    ShowDraggedSpies_10CC4D(spyCursor_1AD32C);
  else
    sub_24E96((int)(intptr_t)racesCursor_1AD328);
}


//----- (0010CD65) --------------------------------------------------------
void sub_10CD65(type_icon_row *row, type_flic_header *cursor)
{
  MoveIcons_10CEBE(row, draggedSpies_1AD39C, hoverSpies_1AD492);
  ShowDraggedSpies_10CC4D(cursor);
}


//----- (0010CDC1) --------------------------------------------------------
void sub_10CDC1(type_icon_row *row)
{
  CreateBlankPicture_12D8F5(187, 25, row->bitmap);
}


//----- (0010CDD8) --------------------------------------------------------
/* the icons overlap when they do not fit in the row */
void LayoutIconRow_10CDD8(type_icon_row *row)
{
  int16_t width = row->right - row->x + 1;

  row->height = row->bottom - row->y + 1;
  if ( row->count <= 1 )
  {
    row->step = row->iconWidth;
    row->usedWidth = row->iconWidth;
    return;
  }
  row->step = (width - row->iconWidth) / (row->count - 1);
  if ( row->step > row->iconWidth )
    row->step = row->iconWidth;
  if ( row->step < 0 )
    row->step = 0;
  row->usedWidth = row->iconWidth + (row->count - 1) * row->step;
  if ( row->usedWidth > width )
    row->usedWidth = width;
}


//----- (0010CE64) --------------------------------------------------------
static void InitIconRow_10CE64(type_icon_row *row, const type_icon_row_place *place, int16_t count, type_flic_header *picture, void *bitmap)
{
  row->x = place->x;
  row->y = place->y;
  row->right = place->right;
  row->bottom = place->bottom;
  row->clear = 0;
  row->count = count;
  row->iconWidth = picture ? picture->width : 0;
  row->picture = picture;
  row->bitmap = bitmap;
  LayoutIconRow_10CDD8(row);
}


//----- (0010CEBE) --------------------------------------------------------
void MoveIcons_10CEBE(type_icon_row *from, type_icon_row *to, uint16_t count)
{
  if ( count > from->count )
    count = from->count;
  if ( !count )
    return;
  to->count += count;
  from->count -= count;
  to->iconWidth = from->iconWidth;
  to->picture = from->picture;
  LayoutIconRow_10CDD8(to);
  LayoutIconRow_10CDD8(from);
}


//----- (0010CEF6) --------------------------------------------------------
/* a frame around the icons from the one under the mouse to the last one, returns their number */
int16_t DrawIconRowFrame_10CEF6(const type_icon_row *row, int16_t mouseX, uint8_t color, bool showNumber)
{
  int16_t end = row->x + row->usedWidth - 1;
  int16_t first;
  int16_t number;
  int16_t left;

  if ( !row->count )
  {
    DrawFrame_1297C3(row->x, row->y, row->iconWidth, row->height, 1, color);
    return 0;
  }
  if ( mouseX > end )
    mouseX = end;
  if ( mouseX < row->x )
    mouseX = row->x;
  first = (mouseX - row->x) / row->step;
  if ( first >= row->count )
    first = row->count - 1;
  number = row->count - first;
  left = row->x + first * row->step;
  DrawFrame_1297C3(left, row->y, end - left + 1, row->height, 1, color);
  if ( showNumber && number > 1 )
    PrintNumber_12102B(left + 3, row->y + 3, number, row->height);
  return number;
}


//----- (0010CFD7) --------------------------------------------------------
void DrawIconRow_10CFD7(type_icon_row *row)
{
  int16_t x = row->x;

  if ( row->clear )
    row->clear(row);
  for ( int i = 0; i < row->count; ++i )
  {
    if ( row->bitmap )
      AddPictureToBitmap_12F7E6(x, row->y, (int16_t *)row->picture, (int16_t *)row->bitmap);
    else
      FlicDraw_12A478(x, row->y, row->picture);
    x += row->step;
  }
}
