#include <stdarg.h>
#include "orion_common.h"

/* ship design screen (0x646BD - 0x6F850) */

//----- (000646BD) --------------------------------------------------------
char sub_646BD()
{
  char v0; // dl
  int16_t i; // bx

  v0 = 1;
  for ( i = 0; i < 9 && v0; ++i )
  {
    if ( byte_181746[i] && (uint8_t)byte_181746[i] > word_19917A[i] )
      v0 = 0;
  }
  return v0;
}


//----- (000646F9) --------------------------------------------------------
void sub_646F9(int16_t size)
{
  int left = word_19917A[size] - 1;

  word_19917A[size] = left > 0 ? left : 0;
  if ( word_19918C[size] > 0 )
  {
    --word_19918C[size];
    ++word_19917A[size];
  }
}


//----- (0006474B) --------------------------------------------------------
int sub_6474B( int16_t a1)
{
  int v2; // eax
  int16_t v3; // ax
  int16_t v4; // bx
  int16_t v5; // dx
  int result; // eax

  v2 = word_19918C[a1] - 1;
  if ( v2 <= 0 )
    v2 = 0;
  word_19918C[a1] = v2;
  v3 = word_19919E[a1] - 1;
  v4 = a1;
  if ( word_19919E[a1] - 1 <= 0 )
    v3 = 0;
  v5 = v3;
  result = v4;
  word_19919E[v4] = v5;
  return result;
}


//----- (0006478D) --------------------------------------------------------
/* wave 181: returns ebx through loc_63E00 `mov eax, ebx`. */
int16_t sub_6478D()
{
  int16_t v0; // bx
  int16_t i; // dx
  int16_t v2; // ax

  v0 = -1;
  for ( i = 8; i >= 0 && v0 == -1; --i )
  {
    v2 = word_19918C[i] - word_19919E[i];
    if ( word_19918C[i] - word_19919E[i] <= 0 )
      v2 = 0;
    if ( v2 > 0 )
      v0 = i;
  }
  return v0;
}


//----- (000647D7) --------------------------------------------------------
int16_t sub_647D7()
{
  int16_t v0; // ax

  v0 = 100;
  if ( difficulty_199CB0 == 3 )
  {
    v0 = 150;
  }
  else if ( difficulty_199CB0 == 4 )
  {
    v0 = 200;
  }
  if ( (uint8_t)difficulty_199CB0 >= 3u )
    return 12500 / v0;
  else
    return 100;
}


//----- (0006481B) --------------------------------------------------------
int16_t sub_6481B()
{
  int16_t v0; // ax

  v0 = 100;
  if ( difficulty_199CB0 == 3 )
  {
    v0 = 150;
  }
  else if ( difficulty_199CB0 == 4 )
  {
    v0 = 200;
  }
  if ( (uint8_t)difficulty_199CB0 >= 3u )
    return 20000 / v0;
  else
    return 199;
}


//----- (0006485F) --------------------------------------------------------
int16_t sub_6485F( int16_t result)
{
  int16_t v1; // dx

  v1 = word_19919E[result] - 1;
  if ( word_19919E[result] - 1 <= 0 )
    v1 = 0;
  word_19919E[result] = v1;
  return result;
}


//----- (00064883) --------------------------------------------------------
/* a failed assertion of the original; no caller is left */
char sub_64883(char *expression, char *file, int line)
{
  char blank[64];
  char number[12];
  int length;
  uint8_t key;

  memset(blank, ' ', 63);
  blank[63] = 0;
  DebugPrint_121CE5(0, 0, (int)blank);
  sprintf(number, "%d", line);
  length = strlen(file) + strlen(expression) + strlen(number);
  if ( length <= 56 )
    sprintf(byte_19B89C, "Assert (%s) failed in %s at %d", expression, file, line);
  else
    sprintf(byte_19B89C, "Assert failed in %s at %d", file, line);
  DebugPrint_121CE5(0, 0, (int)byte_19B89C);
  byte_199F09 = 117;
  key = DebugPause_6497C();
  switch ( key )
  {
    case 9:
      key = sub_1101F0(length);
      break;
    case 27:
    case 'Q':
    case 'q':
      ExitWithMessage_126487(byte_19B89C);
      break;
    case 'D':
    case 'd':
      hr_debugbreak();
      break;
  }
  byte_199F09 = 0;
  return key;
}


//----- (0006497C) --------------------------------------------------------
char DebugPause_6497C()
{
  int v0; // eax
  char v1; // cl

  DebugPrint_121CE5(0, 24, (int)asc_1791A9);
  v0 = WaitForKey_12C574();
  v1 = v0;
  if ( (v0 == 27 || v0 == 81 || v0 == 113) && byte_199F09 != 117 )
    ExitWithMemoryInfo_12643D();
  if ( v0 == 9 )
    sub_1101F0(9);
  DebugPrint_121CE5(0, 24, (int)asc_1791AB);
  return v1;
}


//----- (00064A02) --------------------------------------------------------
/* the fields of the list of computers or shields */
void AddComponentListFields_64A02(int16_t *cancelField, int16_t *screenField, int16_t *popupField)
{
  int16_t y = popupY_19B96E + listPopupTop_19275C->height + 18;
  int i;

  for ( i = 0; i < scrollList_1975C4->count; ++i )
  {
    if ( listItems_18B0E0[i] == -1 )
    {
      listFields_192738[i] = -1000;
      continue;
    }
    listFields_192738[i] = AddHiddenField_11438B(popupX_19B96C + 10, y, popupX_19B96C + 600, y + 13, &unk_1791B0, 41);
    y += 14;
  }
  *cancelField = AddButtonField_1151B0(
                             popupWidth_19B974 + popupX_19B96C - listCancelButton_192788->width - 35,
                             popupHeight_19B97A + popupY_19B96E - listCancelButton_192788->height - 16,
                             (int)&unk_1791B0, listCancelButton_192788, asc_1791B1, 40);
  *popupField = AddHiddenField_11438B(popupX_19B96C, popupY_19B96E, weaponPopupTop_1927C4->width + popupX_19B96C,
                                      popupHeight_19B97A + popupY_19B96E, &unk_1791B0, 0);
  *screenField = AddHiddenField_11438B(0, 0, 639, 479, asc_1791B1, 41);
}


//----- (00064B94) --------------------------------------------------------
static const int16_t ammoChoices[5] = { 2, 5, 10, 15, 20 };

/* the lists show ten rows at once */
static int CountShownRows(void)
{
  return scrollList_1975C4->count >= 10 ? 10 : scrollList_1975C4->count;
}

/* the part of the weapon popup with the list */
static int16_t GetWeaponListHeight(void)
{
  return scrollList_1975C4->count >= 7 ? weaponPopupMiddle_19280C->height : 102;
}

/* the fields of the weapon popup */
void AddWeaponPopupFields_64B94(int16_t *cancelField, int16_t *screenField)
{
  int16_t pictures[15] = { 0 };
  int16_t xs[15] = { 0 };
  int16_t ys[15] = { 0 };
  char message[80];
  int16_t listHeight = GetWeaponListHeight();
  int16_t x = popupX_19B96C;
  int16_t listY = popupY_19B96E + weaponPopupTop_1927C4->height;
  int16_t y = listY + listHeight;   /* below the list */
  int i;

  *cancelField = -1000;
  *screenField = -1000;
  ClearWeaponPopupFields_654EA();
  for ( i = 0; i < CountShownRows(); ++i )
    listFields_192738[i] = AddHiddenField_11438B(x + 28, listY + 19 + 14 * i, x + 598, listY + 31 + 14 * i, &unk_1791B0, 41);
  weaponsUpField_19B968 = -1000;
  scrollField_19B964 = -1000;
  weaponsDownField_19B970 = -1000;
  if ( scrollList_1975C4->count > 10 )
  {
    weaponsUpField_19B968 = AddButtonField_1151B0(popupWidth_19B974 + x - 32, listY + 1, (int)&unk_1791B0, listUpButton_192800,
                                                  asc_1791B3, 40);
    scrollField_19B964 = sub_115478(x + 605, listY + 20, 0, 120, 0, 120, 9, 120, (int)(intptr_t)scrollList_1975C4, &unk_1791B0, 0);
    weaponsDownField_19B970 = AddButtonField_1151B0(popupWidth_19B974 + x - 32, y - 14, (int)&unk_1791B0, listDownButton_192760,
                                                    asc_1791B5, 40);
  }
  showBeamsField_199842 = AddHiddenField_11438B(x + 102, y + 10, x + 197, y + 34, aB, 41);
  showMissilesField_199846 = AddHiddenField_11438B(x + 204, y + 10, x + 319, y + 34, aM, 41);
  showBombsField_199844 = AddHiddenField_11438B(x + 326, y + 10, x + 422, y + 34, aO, 41);
  showSpecialsField_199840 = AddHiddenField_11438B(x + 429, y + 10, x + 527, y + 34, aS_0, 41);
  if ( chosenRow_19B972 > -1 )
  {
    int16_t type = GetWeaponType_6EFEB(weaponList_192694[chosenRow_19B972].weapon);

    for ( i = 0; i < 5; ++i )
    {
      if ( type == 1 )
      {
        ammoFields_1991D4[i] = AddHiddenField_11438B(x + 119, y + 84 + 15 * i, x + 204, y + 99 + 15 * i, &unk_1791B0, 41);
        choiceAllowed_19B980[i] = 1;
        continue;
      }
      chosenAmmo_19B978 = 0;
      if ( type == 0 )
      {
        arcFields_1991DE[i] = AddHiddenField_11438B(x + 119, y + 84 + 16 * i, x + 211, y + 97 + 16 * i, &unk_1791B0, 41);
        choiceAllowed_19B980[i] = 1;
      }
    }
  }
  arcAreaField_19B97E = AddHiddenField_11438B(x + 29, y + 70, x + 29 + arcFrame_1927E0->width, y + 70 + arcFrame_1927E0->height,
                                              &unk_1791B0, 41);
  ListWeaponMods_6908A(modStates_19B985);
  PlaceModButtons_6649D(pictures, xs, ys);
  for ( i = 1; i < 15; ++i )
    if ( chosenRow_19B972 > -1 && IsModShown_6678C(i) && IsModListed_6825F(i) )
      modFields_1991E8[i] = AddHiddenField_11438B(x + xs[i], y + ys[i], x + xs[i] + 140, y + ys[i] + 13, &unk_1791B0, 41);
  *cancelField = AddButtonField_1151B0(x + 537, y + 82, (int)&unk_1791B0, weaponCancelButton_192804, asc_1791B1, 40);
  if ( ValidateWeaponArc_691A3(message) )
    weaponAcceptField_199848 = AddButtonField_1151B0(x + 538, y + 130, (int)&unk_1791B0, weaponAcceptButton_1927D8, aA_0, 40);
  else
    weaponAcceptField_199848 = AddHiddenField_11438B(x + 538, y + 130, x + 538 + weaponAcceptButton_1927D8->width,
                                                     y + 130 + weaponAcceptButton_1927D8->height, &unk_1791B0, 41);
  AddHiddenField_11438B(x, popupY_19B96E, weaponPopupTop_1927C4->width + x, weaponPopupBottom_1927C8->height + y, &unk_1791B0, 0);
  *screenField = AddHiddenField_11438B(0, 0, 639, 479, asc_1791B1, 41);
  scrollList_1975C4->upField = weaponsUpField_19B968;
  scrollList_1975C4->downField = weaponsDownField_19B970;
}


//----- (00065288) --------------------------------------------------------
/* the fields of the list of specials */
void AddSpecialListFields_65288(int16_t *cancelField, int16_t *screenField)
{
  int16_t x = popupX_19B96C;
  int16_t y = popupY_19B96E;
  int i;

  for ( i = 0; i < CountShownRows(); ++i )
    listFields_192738[i] = AddHiddenField_11438B(x + 25, y + 89 + 16 * i, x + 584, y + 105 + 16 * i, &unk_1791B0, 41);
  scrollField_19B964 = -1000;
  specialsUpField_199862 = -1000;
  specialsDownField_199850 = -1000;
  if ( scrollList_1975C4->count > 10 )
  {
    scrollField_19B964 = sub_115478(x + 602, y + 93, 0, 140, 0, 140, 9, 140, (int)(intptr_t)scrollList_1975C4, &unk_1791B0, 0);
    specialsUpField_199862 = AddButtonField_1151B0(x + 602, y + 93 - listUpButton_192800->height - 3, (int)&unk_1791B0,
                                                   listUpButton_192800, asc_1791B3, 40);
    specialsDownField_199850 = AddButtonField_1151B0(x + 602, y + 93 + listScrollFrame_192698->height + 3, (int)&unk_1791B0,
                                                     listDownButton_192760, asc_1791B5, 40);
  }
  *cancelField = AddButtonField_1151B0(popupWidth_19B974 + x - listCancelButton_192788->width - 35,
                                                 popupHeight_19B97A + y - listCancelButton_192788->height - 16,
                                                 (int)&unk_1791B0, listCancelButton_192788, asc_1791B1, 40);
  AddHiddenField_11438B(x, y, popupWidth_19B974 + x, popupHeight_19B97A + y, &unk_1791B0, 0);
  *screenField = AddHiddenField_11438B(0, 0, 639, 479, &unk_1791B0, 41);
  scrollList_1975C4->upField = specialsUpField_199862;
  scrollList_1975C4->downField = specialsDownField_199850;
}


//----- (000654DD) --------------------------------------------------------
int16_t sub_654DD( int16_t a1)
{
  return techs_17E079[a1].unknown12;
}


//----- (000654EA) --------------------------------------------------------
void ClearWeaponPopupFields_654EA(void)
{
  int i;

  for ( i = 0; i < 10; ++i )
    listFields_192738[i] = -1000;
  for ( i = 0; i < 5; ++i )
  {
    arcFields_1991DE[i] = -1000;
    ammoFields_1991D4[i] = -1000;
  }
  for ( i = 0; i < 15; ++i )
    modFields_1991E8[i] = -1000;
}


//----- (00065539) --------------------------------------------------------
static void ShowDesignUnderPopup(void);

/* no caller; the height comes from an unknown register */
void ShadeDesignScreen_65539(int width)
{
  ShowDesignUnderPopup();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  SetPageOff_124D41();
  ShadeRectClipped_90006(0, 0, width, 0);
  CopyOffToBack_124DEC();
}


//----- (0006558C) --------------------------------------------------------
/* a right click on the list of computers or shields */
void ShowComponentHelp_6558C(int16_t input, int16_t cancelField, int16_t screenField, int16_t popupField)
{
  int computers = designPopup_199860 == 8;
  char text[1332];
  char title[100];
  int i, item;

  if ( input == -cancelField )
    ShowHelpPage_A59A1(computers ? 686 : 683);
  else if ( input == -screenField )
    ShowHelpPage_A59A1(computers ? 685 : 682);
  else if ( input == -popupField )
    ShowHelpPage_A59A1(computers ? 684 : 681);
  else
  {
    for ( i = 0; i < scrollList_1975C4->count; ++i )
      if ( input == -listFields_192738[i] && listItems_18B0E0[i] != -1 )
        break;
    if ( i >= scrollList_1975C4->count )
      return;
    item = listItems_18B0E0[i];
    if ( !item )
    {
      ShowHelpPage_A59A1(computers ? 693 : 692);
      return;
    }
    text[0] = 0;
    GetHelpEntryTitle_6FBEA(text, computers ? computerTypes_17FDEC[item].tech : shieldTypes_17F6A1[item].tech);
    strcpy(title, (char *)(intptr_t)(computers ? computerTypes_17FDEC[item].name : shieldTypes_17F6A1[item].name));
    if ( text[0] )
      ShowTitledMessage_A5EB2(title, text);
  }
}


//----- (00065758) --------------------------------------------------------
/* the pictures around an open list */
static void DrawListPopupFrame(void)
{
  int16_t x = popupX_19B96C;
  int16_t y = popupY_19B96E + listPopupTop_19275C->height;

  FlicDraw_12A478(x, popupY_19B96E, listPopupTop_19275C);
  SetWindow_128AB6(x, y, x + popupWidth_19B974, (int16_t)(y + popupListHeight_19B96A));
  EnableClipping_12B634();
  FlicDraw_12A478(x, y, listPopupMiddle_192780);
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  FlicDraw_12A478(x, popupListHeight_19B96A + y, listPopupBottom_19277C);
}

void DrawComponentPopup_65758(void)
{
  DrawListPopupFrame();
  if ( designPopup_199860 == 2 )
    DrawShieldList_67312(popupX_19B96C, popupY_19B96E);
  else if ( designPopup_199860 == 8 )
    DrawComputerList_668FD(popupX_19B96C, popupY_19B96E);
  PlayMusic_24677(8, -1, 1);
}


//----- (00065853) --------------------------------------------------------
void DrawSpecialPopup_65853(void)
{
  DrawListPopupFrame();
  DrawSpecialList_6767F(popupX_19B96C, popupY_19B96E);
  if ( scrollList_1975C4->count > 10 && scrollField_19B964 != -1000 )
    UpdateScrollBar_A0226(scrollList_1975C4, DrawSpecialsScroll_65923);
  PlayMusic_24677(8, -1, 1);
}


//----- (00065923) --------------------------------------------------------
/* the thumb and the frame of the scroll bar of an open list */
static void DrawListScroll(int16_t x, int16_t y, int16_t bottom, type_flic_header *frame)
{
  const type_scroll_list *list = scrollList_1975C4;
  int16_t top = list->length - (list->thumb + list->thumbSize / 2) + y + 1;
  int16_t clipping;
  int i;

  SaveWindowAndClipping_8FD71(&clipping);
  SetWindow_128AB6(x, y, frame->width + x, bottom);
  EnableClipping_12B634();
  for ( i = 0; i < 9; ++i )
    DrawLine_134D2D(x + 6 + i, top + 1, x + 6 + i, list->thumbSize + top, 91 - (i + 1) / 2);
  FlicDraw_12A478(x, y, frame);
  RestoreWindowAndClipping_8FD56(clipping);
}


void DrawSpecialsScroll_65923(void)
{
  int16_t y = popupY_19B96E + 92;

  GetMouseButtons_124075();
  sub_113F8C();
  DrawListScroll(popupX_19B96C + 596, y, listScrollFrame_192698->height + y, listScrollFrame_192698);
}


//----- (00065A2B) --------------------------------------------------------
void DrawArcButtons_65A2B(int16_t x, int16_t y)
{
  int arc = 0;
  int i;

  for ( i = 4; i > 0; --i )
    if ( chosenArc_19B976 >> i & 1 )
      arc = i;
  FlicDraw_12A478(x + 29, y + 70, arcFrame_1927E0);
  for ( i = 0; i < 5; ++i )
  {
    FlicSetFrame_12B753(arcButtons_1927B0[i], i == arc);
    FlicDraw_12A478(x + 119, y + 84 + 16 * i, arcButtons_1927B0[i]);
    if ( i == arc )
      FlicDraw_12A478(x + 33, y + 73, arcPictures_19278C[i]);
  }
}


//----- (00065B25) --------------------------------------------------------
void DrawModButtons_65B25(int16_t x, int16_t y)
{
  int16_t pictures[15] = { 0 };
  int16_t xs[15] = { 0 };
  int16_t ys[15] = { 0 };
  int i;

  FlicDraw_12A478(x + 224, y + 70, modsFrame_192778);
  PlaceModButtons_6649D(pictures, xs, ys);
  for ( i = 1; i < 15; ++i )
  {
    type_flic_header *button;

    if ( chosenRow_19B972 <= -1 || !IsModShown_6678C(i) || !IsModListed_6825F(i) )
      continue;
    button = modButtons_18B260[pictures[i]];
    if ( modChosen_1991B6[i] == 1 )
      FlicSetFrame_12B753(button, 2);
    else
      FlicSetFrame_12B753(button, modStates_19B985[i] == 1);
    FlicDraw_12A478(x + xs[i], y + ys[i], button);
  }
}


//----- (00065C32) --------------------------------------------------------
void DrawAmmoButtons_65C32(int16_t x, int16_t y)
{
  int i;

  FlicDraw_12A478(x + 29, y + 70, arcFrame_1927E0);
  FlicDraw_12A478(x + 33, y + 73, arcPictures_19278C[4]);
  for ( i = 0; i < 5; ++i )
  {
    type_flic_header *button = ammoButtons_192764[i];

    if ( i == chosenAmmo_19B978 )
      FlicSetFrame_12B753(button, 2);
    else if ( choiceAllowed_19B980[i] )
      FlicSetFrame_12B753(button, 1);
    else
      sub_12B726(button);
    FlicDraw_12A478(x + 127, y + 88 + 15 * i, button);
  }
}


//----- (00065CFA) --------------------------------------------------------
void DrawWeaponPopup_65CFA(void)
{
  int16_t x = popupX_19B96C;
  int16_t listY = popupY_19B96E + weaponPopupTop_1927C4->height;
  int16_t y = listY + GetWeaponListHeight();

  FlicDraw_12A478(x, popupY_19B96E, weaponPopupTop_1927C4);
  SetWindow_128AB6(x, listY, 639, y);
  EnableClipping_12B634();
  FlicDraw_12A478(x, listY, weaponPopupMiddle_19280C);
  SetWindow_128AB6(x, listY, 598, y);
  EnableClipping_12B634();
  DrawWeaponList_66CEC(x + 22, listY);
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  if ( scrollField_19B964 != -1000 )
    UpdateScrollBar_A0226(scrollList_1975C4, DrawWeaponsScroll_65F33);
  FlicDraw_12A478(x, y, weaponPopupBottom_1927C8);
  if ( chosenRow_19B972 > -1 && IsMissileWeapon_6EDAE(weaponList_192694[chosenRow_19B972].weapon) )
    DrawAmmoButtons_65C32(x, y);
  else
    DrawArcButtons_65A2B(x, y);
  DrawModButtons_65B25(x, y);
  FlicSetFrame_12B753(beamsButton_1927D4, (uint8_t)showBeams_181750);
  FlicDraw_12A478(x + 102, y + 10, beamsButton_1927D4);
  FlicSetFrame_12B753(missilesButton_192808, (uint8_t)showMissiles_181751);
  FlicDraw_12A478(x + 204, y + 10, missilesButton_192808);
  FlicSetFrame_12B753(bombsButton_1927CC, (uint8_t)showBombs_181752);
  FlicDraw_12A478(x + 326, y + 10, bombsButton_1927CC);
  FlicSetFrame_12B753(specialsButton_1927DC, (uint8_t)showSpecials_181753);
  FlicDraw_12A478(x + 429, y + 10, specialsButton_1927DC);
  PlayMusic_24677(8, -1, 1);
}


//----- (00065F33) --------------------------------------------------------
void DrawWeaponsScroll_65F33(void)
{
  int16_t y = popupY_19B96E + weaponPopupTop_1927C4->height + 19;

  sub_113F8C();
  GetMouseButtons_124075();
  DrawListScroll(popupX_19B96C + 599, y, weaponScrollFrame_1927A0->height + y - 2, weaponScrollFrame_1927A0);
}


//----- (0006603E) --------------------------------------------------------
/* memory of an open list */
static void OpenScrollList(void)
{
  MarkBlock_1112EC((uint8_t*)dword_192EE8);
  scrollList_1975C4 = (type_scroll_list *)AllocateNextBlock_110D3C(dword_192EE8, sizeof *scrollList_1975C4);
  memset(scrollList_1975C4, 0, sizeof *scrollList_1975C4);
}

/* show the design on the screen and copy it for the popup */
static void ShowDesignUnderPopup(void)
{
  SetPageOff_124D41();
  DrawShipDesignScreen_6C6CD();
  TogglePagesWithAudio_1077D(0);
  CopyOffToBack_124DEC();
}

static void ShadeDesignUnderPopup(void)
{
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  SetPageOff_124D41();
  ShadeRectClipped_90006(0, 0, 639, 479);
  CopyOffToBack_124DEC();
}

/* the popup with the list of computers or shields */
void ChooseComponent_6603E(void)
{
  int16_t cancelField, screenField, popupField;
  int16_t chosen = 0;
  bool done = false;
  bool first = true;
  bool redrawDesign = true;
  int i;

  blinkStep_19B995 = 1;
  mapAnimFrame_19995E = 0;
  OpenScrollList();
  ShowDesignUnderPopup();
  ShadeDesignUnderPopup();
  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  AssignAutoFunction_1191CA(DrawComponentPopup_65758, 1);
  ListComponents_6626E();
  PlaceComponentPopup_663B8();
  AddComponentListFields_64A02(&cancelField, &screenField, &popupField);
  if ( designSlot_199856 == -1 )
    popupChoice_19985E = 0;
  else
    chosen = popupChoice_19985E;
  chosenRow_19B972 = chosen;
  while ( !done )
  {
    int16_t input = GetInput_1171AB();

    hoverRow_19B97C = GetHoverField_114177();
    if ( input < 0 )
      ShowComponentHelp_6558C(input, cancelField, screenField, popupField);
    if ( input == cancelField )
      chosen = -1;
    done = input == cancelField || input == screenField;
    for ( i = 0; i < scrollList_1975C4->count && !done; ++i )
    {
      if ( input == listFields_192738[i] )
      {
        done = true;
        chosen = i;
      }
    }
    if ( !done && !first && redrawDesign || word_19994C )
    {
      RedrawDesignUnderPopup_67E50();
      redrawDesign = false;
      word_19994C = 0;
    }
    if ( !done )
    {
      SetPageOff_124D41();
      DrawComponentPopup_65758();
      if ( first )
        first = false;
      else
        TogglePagesWithAudio_1077D(0);
    }
  }
  if ( chosen >= 0 && designPopup_199860 == 2 )
    shipDesignState_1927A8->shield = listItems_18B0E0[chosen];
  else if ( chosen >= 0 && designPopup_199860 == 8 )
    shipDesignState_1927A8->computer = listItems_18B0E0[chosen];
  ReleaseBlock_1113CC((uint8_t*)dword_192EE8);
}


//----- (0006626E) --------------------------------------------------------
/* the known computers or shields; the others keep their row empty */
void ListComponents_6626E(void)
{
  int i;

  scrollList_1975C4->count = 1;
  memset(listItems_18B0E0, 0, sizeof(listItems_18B0E0));
  memset(shipDesignState_1927A8->listAvailable, 0, sizeof shipDesignState_1927A8->listAvailable);
  if ( designPopup_199860 != 2 && designPopup_199860 != 8 )
    return;
  scrollList_1975C4->count = 6;
  for ( i = 0; i < 6; ++i )
  {
    int tech = designPopup_199860 == 2 ? shieldTypes_17F6A1[i].tech : computerTypes_17FDEC[i].tech;

    if ( i && players_197F98[currentPlayer_19999C].techs[tech] != 3 )
    {
      listItems_18B0E0[i] = -1;
    }
    else
    {
      listItems_18B0E0[i] = i;
      shipDesignState_1927A8->listAvailable[i] = 1;
    }
  }
}


//----- (000663B8) --------------------------------------------------------
void PlaceComponentPopup_663B8(void)
{
  int rows = scrollList_1975C4->count <= 10 ? scrollList_1975C4->count : 10;

  popupListHeight_19B96A = listCancelButton_192788->height + 16 * rows;
  popupWidth_19B974 = listPopupTop_19275C->width;
  popupHeight_19B97A = listPopupBottom_19277C->height + listPopupTop_19275C->height + popupListHeight_19B96A;
  popupX_19B96C = (640 - popupWidth_19B974) / 2;
  popupY_19B96E = (440 - popupHeight_19B97A) / 2;
}


//----- (0006649D) --------------------------------------------------------
/* pictures and places of the buttons of the mods, by the number of the mod */
void PlaceModButtons_6649D(int16_t *pictures, int16_t *xs, int16_t *ys)
{
  static const int8_t modPictures[3][14] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 16, 9, 10, 15, 17 },      /* beams */
    { 0, 1, 2, 3, 13, 5, 6, 14, 8, 12, 9, 10, 11, 17 },    /* missiles */
    { 0, 1, 2, 3, 13, 5, 6, 14, 8, 16, 9, 10, 15, 17 } };
  int count = 0;
  int type, top, i;

  if ( chosenRow_19B972 <= -1 )
    return;
  type = (uint16_t)GetWeaponType_6EFEB(weaponList_192694[chosenRow_19B972].weapon);
  top = type == 1 ? 91 : type <= 3 ? 87 : 81;
  for ( i = 1; i < 15; ++i )
  {
    if ( !IsModListed_6825F(i) )
      continue;
    pictures[i] = type <= 2 ? modPictures[type][i - 1] : -1;
    xs[i] = count % 2 ? 386 : 233;
    ys[i] = 17 * (count / 2) + top;
    ++count;
  }
}


//----- (0006667C) --------------------------------------------------------
void PlaceWeaponPopup_6667C(void)
{
  int y;

  popupHeight_19B97A = weaponPopupBottom_1927C8->height + weaponPopupTop_1927C4->height + GetWeaponListHeight();
  popupWidth_19B974 = 636;
  popupX_19B96C = 2;
  y = (405 - popupHeight_19B97A) / 2 + 38;
  popupY_19B96E = y <= 38 ? 38 : y;
}


//----- (000666F5) --------------------------------------------------------
/* only one weapon 39 fits into a ship */
bool HasOtherWeapon39_666F5(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  if ( designSlot_199856 != -1 && state->weapons[designSlot_199856] == 39 )
    return false;
  for ( i = 0; i < 8; ++i )
    if ( state->weapons[i] == 39 )
      return true;
  return false;
}


//----- (00066742) --------------------------------------------------------
/* the original looks at the first ten rows, not at the rows on the screen */
int16_t CountTakenSpecials_66742(void)
{
  int count = 0;
  int i;

  for ( i = 0; i < CountShownRows(); ++i )
    count += listTaken_18B090[i] != 0;
  return count;
}


//----- (0006678C) --------------------------------------------------------
/* does the kind of the chosen weapon have the mod */
bool IsModShown_6678C(int8_t mod)
{
  static const uint16_t mods[3] = { 0x01FE, 0x3E00, 0x6520 };   /* beams, missiles, bombs */
  int type;

  if ( chosenRow_19B972 <= -1 )
    return false;
  type = (uint16_t)GetWeaponType_6EFEB(weaponList_192694[chosenRow_19B972].weapon);
  return type <= 2 && mods[type] >> mod & 1;
}


//----- (00066810) --------------------------------------------------------
/* no caller */
int GetSpaceForArc_66810(int8_t arc)
{
  if ( chosenRow_19B972 <= -1 )
    return 0;
  return GetWeaponSpace_6EE8E(currentPlayer_19999C, weaponList_192694[chosenRow_19B972].weapon, 1, 1 << arc, chosenAmmo_19B978,
                              chosenMods_19B966);
}


//----- (00066870) --------------------------------------------------------
/* the mods picked in the popup, a bit for each */
static int16_t GetPickedMods(void)
{
  int mods = 0;
  int i;

  for ( i = 1; i < 15; ++i )
    if ( modChosen_1991B6[i] == 1 )
      mods |= 1 << i;
  return mods;
}

/* the space of the chosen weapon with one more mod */
int16_t GetSpaceWithMod_66870(int8_t mod)
{
  if ( chosenRow_19B972 <= -1 )
    return 0;
  return GetWeaponSpace_6EE8E(currentPlayer_19999C, weaponList_192694[chosenRow_19B972].weapon, 1, chosenArc_19B976,
                              chosenAmmo_19B978, 1 << mod | GetPickedMods());
}


//----- (000668FD) --------------------------------------------------------
/* one step of the blinking of the row under the mouse, each limit frames */
static void Blink(int limit)
{
  if ( (uint8_t)++blinkTimer_19B994 < limit )
    return;
  mapAnimFrame_19995E += blinkStep_19B995;
  blinkTimer_19B994 = 0;
  if ( mapAnimFrame_19995E >= 3 )
  {
    mapAnimFrame_19995E = 3;
    blinkStep_19B995 = -1;
  }
  else if ( mapAnimFrame_19995E <= -1 )
  {
    mapAnimFrame_19995E = -1;
    blinkStep_19B995 = 1;
  }
}

/* the font of a row in the list of computers or shields */
static void SetComponentRowFont(int row)
{
  bool available = shipDesignState_1927A8->listAvailable[row] != 0;
  uint8_t ramp[8];
  int i;

  if ( hoverRow_19B97C == listFields_192738[row] && available )
  {
    memcpy(ramp, BuildColorRamp_8E5C5(3, 85, 89), sizeof ramp);
    ramp[0] = 0;
    for ( i = 1; i < 8; ++i )
      ramp[i] += mapAnimFrame_19995E;
  }
  else
  {
    memcpy(ramp, BuildColorRamp_8E5C5(3, 85, row == chosenRow_19B972 ? 91 : available ? 89 : 87), sizeof ramp);
  }
  SetFontStyle_120BB5(3, ramp);
}

static void StartComponentList(int16_t x, int16_t y)
{
  uint8_t ramp[8];

  memcpy(ramp, BuildColorRamp_8E5C5(4, 85, 91), sizeof ramp);
  SetWindow_128AB6(x, y, popupWidth_19B974 + x, (int16_t)(popupHeight_19B97A + y));
  EnableClipping_12B634();
  SetFontStyle_120BB5(4, ramp);
}

static void EndComponentList(void)
{
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  Blink(2);
}

void DrawComputerList_668FD(int16_t x, int16_t y)
{
  char nameTitle[80], strengthTitle[80], costTitle[80], text[80];
  int16_t strengthX, costX;
  int i;

  StartComponentList(x, y);
  CopyHString_8F6DF(41, nameTitle);
  CopyHString_8F6DF(42, strengthTitle);
  CopyHString_8F6DF(43, costTitle);
  y += 55;
  Print_1212B3(x + 23, y, nameTitle);
  Print_1212B3(x + 245, y, strengthTitle);
  Print_1212B3(x + 425, y, costTitle);
  strengthX = x + 245 + GetStringWidth_12066F(nameTitle) / 2;   /* the original takes the other title */
  costX = x + 425 + GetStringWidth_12066F(costTitle) / 2;
  y += 18;
  for ( i = 0; i < scrollList_1975C4->count; ++i )
  {
    int item = listItems_18B0E0[i];

    SetComponentRowFont(i);
    if ( item < 0 )
      continue;
    if ( item )
    {
      const type_computer_type *computer = &computerTypes_17FDEC[item];
      int16_t cost = ReduceCostByLevel_6B519(GetComputerCost_6B4D7(item), TechLevel_6E70A(currentPlayer_19999C, computer->tech));

      Print_1212B3(x + 23, y, TEXT32(computer->name));
      sprintf(text, "+%d", computer->strength);
      PrintCentered_1210FD(strengthX, y, text);
      PrintNumberCentered_121199(costX, y, cost, 0);
    }
    else
    {
      Print_1212B3(x + 23, y, GetHString_7A990(45));
      PrintNumberCentered_121199(strengthX, y, 0, 0);
      PrintNumberCentered_121199(costX, y, 0, 0);
    }
    y += 14;
  }
  EndComponentList();
}


//----- (00066CEC) --------------------------------------------------------
void DrawWeaponList_66CEC(int16_t x, int16_t y)
{
  char text[80], costText[20], spaceText[20];
  uint8_t ramp[8];
  int i, row;

  memcpy(ramp, BuildColorRamp_8E5C5(3, 85, 91), sizeof ramp);
  SetFontStyle_120BB5(3, ramp);
  Print_1212B3(x + 28, y + 3, GetHString_7A990(46));
  PrintRight_1210B7(x + 198, y + 3, GetHString_7A990(47));
  Print_1212B3(x + 253, y + 3, GetHString_7A990(48));
  Print_1212B3(x + 211, y + 3, GetHString_7A990(43));
  Print_1212B3(x + 387, y + 3, GetHString_7A990(49));
  y += 19;
  i = 0;
  row = scrollList_1975C4->first;
  do
  {
    int16_t weapon = weaponList_192694[row].weapon;
    bool chosen = chosenRow_19B972 > -1 && row == chosenRow_19B972;
    bool available = shipDesignState_1927A8->listAvailable[row] != 0;
    int cost = 0;
    int space = 0;

    if ( row > 0 && weapon > 0 )
    {
      int arc = chosen ? chosenArc_19B976 : 1;
      int mods = chosen ? chosenMods_19B966 : 0;
      int ammo = 0;

      if ( IsMissileWeapon_6EDAE(weapon) )
        ammo = chosen ? ammoChoices[chosenAmmo_19B978] : Hook150_CodeDw(0x66EDB, 5);
      cost = GetWeaponCost_6EC74(weapon, 1, arc, ammo, mods);
      space = GetWeaponSpace_6EE8E(currentPlayer_19999C, weapon, 1, arc, ammo, mods);
    }
    if ( hoverRow_19B97C == i && available )
    {
      memcpy(ramp, BuildColorRamp_8E5C5(2, 85, 88), sizeof ramp);
      SetFontStyle_120BB5(2, ramp);
      sub_8F7DF(mapAnimFrame_19995E);
    }
    else
    {
      memcpy(ramp, BuildColorRamp_8E5C5(2, 85, chosen ? 92 : available ? 90 : 87), sizeof ramp);
      SetFontStyle_120BB5(2, ramp);
    }
    if ( chosen )
      FlicDraw_12A478(x, y + 1, weaponMarker_1927FC);
    if ( weapon <= 0 )
      strcpy(text, GetHString_7A990(50));
    else   /* the number of weapons that fit is not finished in the original, only 0 or 1 */
      sprintf(text, "%s (%d)", WEAPON_NAME(0x7803, weapon), space > 0 && available);
    SetFontCharSpacing_120E8C(1);
    Print_1212B3(x + 12, y, text);
    ResetFontCharSpacing_8FE2E();
    GetWeaponDamageText_6C47E(weapon, text, chosenRow_19B972, row);
    if ( strcmp(text, GetHString_7A990(101)) )
    {
      PrintRight_1210B7(x + 198, y, text);
    }
    else
    {
      sub_8EBBB(1);
      PrintRight_1210B7(x + 198, y + 2, text);
      sub_8EBBB(2);
    }
    sprintf(costText, "%d", cost);
    sprintf(spaceText, "%d", space);
    PrintRight_1210B7(x + 233, y, costText);
    PrintRight_1210B7(x + 287, y, spaceText);
    if ( weapon )
    {
      strcpy(text, (char *)(intptr_t)weaponDescriptions_18B130[weapon]);
      GetFontCurrentColors_8F625(ramp);
      SetFontStyle_120BB5(2, ramp);
      SetFontCharSpacing_120E8C(1);
      Print_1212B3(x + 305, y, text);
      ResetFontCharSpacing_8FE2E();
    }
    y += 14;
    ++i;
    ++row;
  }
  while ( i < 10 && row < scrollList_1975C4->count );
  Blink(2);
}


//----- (00067312) --------------------------------------------------------
void DrawShieldList_67312(int16_t x, int16_t y)
{
  char costTitle[80], spaceTitle[80];
  int16_t costX, spaceX;
  int i;

  StartComponentList(x, y);
  CopyHString_8F6DF(52, costTitle);
  CopyHString_8F6DF(53, spaceTitle);
  y += 55;
  Print_1212B3(x + 20, y, GetHString_7A990(51));
  Print_1212B3(x + 240, y, costTitle);
  Print_1212B3(x + 370, y, spaceTitle);
  costX = x + 240 + GetStringWidth_12066F(spaceTitle) / 2;   /* the original has the two titles swapped */
  spaceX = x + 370 + GetStringWidth_12066F(costTitle) / 2;
  y += 18;
  for ( i = 0; i < scrollList_1975C4->count; ++i )
  {
    int item = listItems_18B0E0[i];
    int size = shipDesignState_1927A8->size;

    SetComponentRowFont(i);
    if ( item < 0 )
      continue;
    if ( item )
    {
      const type_shield_type *shield = &shieldTypes_17F6A1[item];
      int16_t level = TechLevel_6E70A(currentPlayer_19999C, shield->tech);

      Print_1212B3(x + 23, y, TEXT32(shield->name));
      PrintNumberCentered_121199(costX, y, ReduceCostByLevel_6B519(shield->cost[size], level), 0);
      PrintNumberCentered_121199(spaceX, y, ReduceSpaceByLevel_6E60E(shield->space[size], level, 0), 0);
    }
    else
    {
      Print_1212B3(x + 23, y, GetHString_7A990(54));
      PrintNumberCentered_121199(costX, y, 0, 0);
      PrintNumberCentered_121199(spaceX, y, 0, 0);
    }
    y += 14;
  }
  EndComponentList();
}


//----- (0006767F) --------------------------------------------------------
void DrawSpecialList_6767F(int16_t x, int16_t y)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  char description[200], name[80], costText[20], spaceText[20];
  uint8_t ramp[8], normal[8], off[8];
  int16_t font = 3;
  int i;

  memcpy(ramp, BuildColorRamp_8E5C5(4, 85, 92), sizeof ramp);
  SetFontStyle_120BB5(4, ramp);
  Print_1212B3(x + 68, y + 70, GetHString_7A990(55));
  Print_1212B3(x + 190, y + 70, GetHString_7A990(48));
  Print_1212B3(x + 262, y + 70, GetHString_7A990(43));
  Print_1212B3(x + 342, y + 70, GetHString_7A990(56));
  memcpy(off, BuildColorRamp_8E5C5(2, 85, 87), sizeof off);
  memcpy(normal, BuildColorRamp_8E5C5(3, 85, 90), sizeof normal);
  SetWindow_128AB6(x + 25, y + 64, x + 583, (int16_t)(y + 64 + popupListHeight_19B96A + 5));
  EnableClipping_12B634();
  for ( i = 1; i < 39; ++i )   /* the font all names fit in */
  {
    SetFontCharSpacing_120E8C(1);
    GetFontCurrentColors_8F625(ramp);
    FitFontToWidth_8FDA1(TEXT32(specialDevices_17EEE0[i].name), ramp, font, 1, -1, 165, 1);
    if ( GetFontStyle_8F64C() < font )
      font = GetFontStyle_8F64C();
  }
  y += 89;
  for ( i = 0; i < CountShownRows(); ++i, y += 16 )
  {
    int row = scrollList_1975C4->first + i;
    int item = listItems_18B0E0[row];
    int16_t cost, space, more, other;
    bool available;

    if ( item <= -1 )
      continue;
    GetSpecialCostAndSpace_68D3D(row, &cost, &space);
    strcpy(description, (char *)(intptr_t)specialDescriptions_19269C[item]);
    strcpy(name, TEXT32(specialDevices_17EEE0[item].name));
    more = space;
    if ( designSlot_199856 > -1 && state->specials[designSlot_199856] > 0 )
      more -= state->specialSpaces[designSlot_199856];
    available = !row || state->usedSpace + more <= state->space && !IsSpecialExcluded_68613(item, &other);
    SetFontStyle_120BB5(font, available ? normal : off);
    if ( hoverRow_19B97C == i && available )
    {
      memcpy(ramp, BuildColorRamp_8E5C5(2, 85, 88), sizeof ramp);
      SetFontStyle_120BB5(font, ramp);
      sub_8F7DF(mapAnimFrame_19995E);
    }
    if ( !row )
    {
      Print_1212B3(x + 32, y, GetHString_7A990(57));
      PrintRight_1210B7(x + 227, y, a0);
      PrintRight_1210B7(x + 292, y, a0);
      Print_1212B3(x + 318, y, asc_1791D2);
      continue;
    }
    sprintf(costText, "%d", cost);
    sprintf(spaceText, "%d", space);
    SetFontCharSpacing_120E8C(1);
    Print_1212B3(x + 32, y, name);
    ResetFontCharSpacing_8FE2E();
    PrintRight_1210B7(x + 227, y, spaceText);
    PrintRight_1210B7(x + 292, y, costText);
    GetFontCurrentColors_8F625(ramp);
    SetFontStyle_120BB5(font, ramp);
    SetFontCharSpacing_120E8C(1);
    Print_1212B3(x + 318, y, description);
    ResetFontCharSpacing_8FE2E();
  }
  if ( scrollList_1975C4->first > 0 )
    FlicDraw_12A478(popupWidth_19B974 + popupX_19B96C - 32, popupY_19B96E + 71, listUpButtonOff_192784);
  if ( scrollList_1975C4->count > 10 && scrollList_1975C4->first + 10 > scrollList_1975C4->count )
    FlicDraw_12A478(popupWidth_19B974 + popupX_19B96C - 32, popupHeight_19B97A + popupY_19B96E - 30, listDownButtonOff_1927A4);
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  Blink(3);
}


//----- (00067BC7) --------------------------------------------------------
/* the help of a mod: the common text and the text of the mod */
void ShowModHelp_67BC7(int16_t mod)
{
  char text[2664];
  char modText[1332];
  char lbxName[20];
  void *buffer;
  char *record;

  GetHelpLbxName_A6547(lbxName);
  MarkBlock_1112EC(mainPool_192ED4);
  buffer = AllocateNextBlock_110D3C(mainPool_192ED4, 5000);
  AllocateNextBlock_110D3C(mainPool_192ED4, 1403);
  record = (char *)LbxReloadNextRecords_126C37(lbxName, 0, buffer, 400, 1, 1403);
  strcpy(text, record + 103);
  strcat(text, asc_1791D4);
  record = (char *)LbxReloadNextRecords_126C37(lbxName, 0, buffer, (int16_t)(mod + 400), 1, 1403);
  strcpy(modText, record + 103);
  strcat(text, modText);
  ShowTitledMessage_A5EB2(record, text);
  ReleaseBlock_1113CC(mainPool_192ED4);
}


//----- (00067CCF) --------------------------------------------------------
/* why the mod cannot be picked */
void ShowModRefused_67CCF(int16_t mod)
{
  const char *modName = TEXT32(weaponMods_17FD0B[mod].name);
  int16_t weapon = weaponList_192694[chosenRow_19B972].weapon;
  char text[200], format[200];

  switch ( modStates_19B985[mod] )
  {
    case -7:   /* no space */
    {
      int16_t space = GetSpaceWithMod_66870(mod);

      CopyHString_8F6DF(58, format);
      sprintf(text, format, modName, shipDesignState_1927A8->usedSpace + space - shipDesignState_1927A8->space);
      break;
    }
    case -6:   /* the technology is not refined enough */
    {
      int16_t tech = weaponTypes_17F803[weapon].tech;
      int missing = weaponMods_17FD0B[mod].level - CountKnownTechPrereqs_6D048(currentPlayer_19999C, tech);

      CopyHString_8F6DF(missing == 1 ? 59 : 60, format);
      sprintf(text, format, missing, TEXT32(techs_17E079[tech].name), modName);
      break;
    }
    case -5:
      strcpy(text, GetHString_7A990(61));
      break;
    case -4:
      strcpy(text, GetHString_7A990(62));
      break;
    case -3:
      strcpy(text, GetHString_7A990(63));
      break;
    case -2:   /* not for this weapon */
      CopyHString_8F6DF(64, format);
      sprintf(text, format, modName, WEAPON_NAME(0x7803, weapon));
      break;
    default:
      return;
  }
  if ( text[0] )
    ShowMessage_77423(text);
}


//----- (00067E50) --------------------------------------------------------
void RedrawDesignUnderPopup_67E50(void)
{
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  DrawShipDesignScreen_6C6CD();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  ShadeRectClipped_90006(0, 0, 639, 479);
  CopyOffToBack_124DEC();
}


//----- (00067E9C) --------------------------------------------------------
/* 0 = click on a row, 1 = right click, 4 = the mouse is over the line *shown, -1 = nothing */
int16_t FindWeaponRow_67E9C(int16_t hover, int16_t input, int16_t *shown, int16_t *row)
{
  int16_t result = -1;
  int i;

  *shown = -1;
  *row = -1;
  for ( i = 0; i < CountShownRows(); ++i )
  {
    if ( input != listFields_192738[i] && input != -listFields_192738[i] )
      continue;
    result = input != listFields_192738[i];
    *row = scrollList_1975C4->first + i;
  }
  if ( result != -1 )
    return result;
  for ( i = 0; i < CountShownRows(); ++i )
  {
    if ( hover == listFields_192738[i] )
    {
      result = 4;
      *shown = i;
    }
  }
  return result;
}


//----- (00067F5C) --------------------------------------------------------
int16_t GetChosenMods_67F5C(void)
{
  return chosenRow_19B972 > -1 ? GetPickedMods() : 0;
}


//----- (00067F9F) --------------------------------------------------------
/* no caller; the list starts at the row seen the last time */
void RestoreListPlace_67F9F(void)
{
  type_scroll_list *list = scrollList_1975C4;
  int rowHeight = (10 * list->step * list->length + 90) / list->count / 10;

  list->first = shipDesignState_1927A8->listFirst;
  list->thumb = list->length - list->thumbSize / 2 - list->first * rowHeight;
  list->setThumb = list->thumb;
  list->dragStart = list->thumb;
}


//----- (00067FFC) --------------------------------------------------------
/* the weapon of the design becomes the chosen one in the popup */
void ChooseDesignWeapon_67FFC(int16_t slot)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  memset(modChosen_1991B6, 0, sizeof modChosen_1991B6);
  chosenArc_19B976 = 0;
  chosenMods_19B966 = 0;
  if ( state->weapons[slot] > 0 )
  {
    chosenArc_19B976 = state->weaponArcs[slot];
    chosenMods_19B966 = state->weaponMods[slot] & 0x7FFE;
    for ( i = 1; i < scrollList_1975C4->count; ++i )
      if ( weaponList_192694[i].weapon == state->weapons[slot] )
        break;
    if ( i < scrollList_1975C4->count )
    {
      chosenRow_19B972 = i;
      scrollList_1975C4->first = i;
      ScrollToChosenWeapon_68177();
    }
    else
    {
      chosenRow_19B972 = -1;
    }
    chosenAmmo_19B978 = 1;
    if ( IsMissileWeapon_6EDAE(state->weapons[slot]) )
      chosenAmmo_19B978 = WordArrayIndexOf_C5AA7(state->weaponAmmo[slot], (int)(intptr_t)ammoChoices, 5);
  }
  for ( i = 1; i < 15; ++i )
    modChosen_1991B6[i] = chosenMods_19B966 >> i & 1;
}


//----- (00068177) --------------------------------------------------------
void ScrollToChosenWeapon_68177(void)
{
  type_scroll_list *list = scrollList_1975C4;

  if ( list->count < 10 )
  {
    list->first = 0;
    list->thumb = list->length;
  }
  else
  {
    int16_t rowHeight = (1200 / list->count + 9) / 10;

    if ( list->first + list->visible <= list->count )
    {
      list->thumb = list->length - rowHeight * chosenRow_19B972;
      if ( list->thumb < list->visible * rowHeight )
        list->thumb = list->visible * rowHeight;
      if ( (uint16_t)list->thumb > (uint16_t)list->length )
        list->thumb = list->length;
      if ( list->thumb < 0 )
        list->thumb = 0;
    }
    else
    {
      list->thumb = list->visible * rowHeight;
      list->first = list->count - 10;
    }
  }
  list->thumb -= list->thumbSize / 2;
  if ( list->thumb < 0 )
    list->thumb = list->thumbSize / 2;
  list->setThumb = -1;
}


//----- (0006825F) --------------------------------------------------------
/* has the mod a button; some of them say only why it cannot be picked */
bool IsModListed_6825F(int16_t mod)
{
  int state = modStates_19B985[mod];

  return state == 1 || state == -7 || state == -4 || state == -5;
}


//----- (0006828D) --------------------------------------------------------
/* which weapons of the list fit into the ship */
void MarkFittingWeapons_6828D(void)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  state->listAvailable[0] = 1;
  for ( i = 1; i < 40; ++i )
  {
    int weapon = weaponList_192694[i].weapon;

    state->listAvailable[i] = weapon > -1 && players_197F98[currentPlayer_19999C].techs[weaponTypes_17F803[weapon].tech] == 3
                              && GetUsedSpaceWithWeapon_6831F(weapon) <= state->space;
  }
}


//----- (0006831F) --------------------------------------------------------
/* the used space with the weapon in the open slot */
int16_t GetUsedSpaceWithWeapon_6831F(int16_t weapon)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  const type_weapon_type *type = &weaponTypes_17F803[weapon];
  int16_t level = TechLevel_6E70A(currentPlayer_19999C, type->tech);
  int8_t kind = sub_6F11C(type->tech);
  int16_t space = state->usedSpace + ReduceSpaceByLevel_6E60E(type->space, level, kind);

  if ( IsMissileWeapon_6EDAE(weapon) )
    space += ReduceSpaceByLevel_6E60E(GetAmmoSpace_6F1CC(2), level, kind);
  if ( designSlot_199856 > -1 && state->weapons[designSlot_199856] > 0 )
    space -= state->weaponSpaces[designSlot_199856];
  return space;
}


//----- (00068413) --------------------------------------------------------
/* the known special devices; the ones in other slots are marked as taken */
void ListSpecials_68413(void)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int i, j;

  memset(state->listAvailable, 0, sizeof state->listAvailable);
  for ( i = 0; i < 40; ++i )
  {
    listItems_18B0E0[i] = -1;
    listTaken_18B090[i] = 0;
  }
  listItems_18B0E0[0] = 0;
  scrollList_1975C4->count = 1;
  for ( i = 0; i < 39 && scrollList_1975C4->count < 40; ++i )
    if ( players_197F98[currentPlayer_19999C].techs[specialDevices_17EEE0[i].tech] == 3 )
      listItems_18B0E0[scrollList_1975C4->count++] = i;
  if ( designSlot_199856 <= -1 )
    return;
  for ( i = 0; i < 8; ++i )
  {
    if ( state->specials[i] <= 0 || state->specials[i] == state->specials[designSlot_199856] )
      continue;
    for ( j = 0; j < scrollList_1975C4->count; ++j )
      if ( state->specials[i] == listItems_18B0E0[j] )
        listTaken_18B090[j] = 1;
  }
}


//----- (00068613) --------------------------------------------------------
/* is there a device in another slot that cannot be combined with this one */
bool IsSpecialExcluded_68613(int16_t special, int16_t *other)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int i, j;

  *other = 0;
  for ( i = 0; i < 6; ++i )
  {
    int excluded = specialDevices_17EEE0[special].excludes[i];

    if ( excluded <= 0 || excluded == state->specials[designSlot_199856] )
      continue;
    for ( j = 0; j < 8; ++j )
    {
      if ( state->specials[j] == excluded )
      {
        *other = excluded;
        return true;
      }
    }
  }
  return false;
}


//----- (000686CB) --------------------------------------------------------
void PlaceSpecialPopup_686CB(int16_t count)
{
  int rows = count <= 10 ? count : 10;

  popupListHeight_19B96A = listCancelButton_192788->height + 16 * rows + 20;
  popupHeight_19B97A = listPopupBottom_19277C->height + listPopupTop_19275C->height + popupListHeight_19B96A;
  popupWidth_19B974 = listPopupTop_19275C->width;
  popupX_19B96C = (640 - popupWidth_19B974) / 2;
  popupY_19B96E = (440 - popupHeight_19B97A) / 2;
}


//----- (00068755) --------------------------------------------------------
static const char *GetArticle(const char *name)
{
  return sub_8F8DC((uint8_t)*name) ? aAn_0 : aA_2;
}

/* a click on a row of the list of specials; false = the popup stays, *refused = with a message */
static bool TakeSpecial(int row, bool *refused)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int item = listItems_18B0E0[row];
  const char *name, *otherName;
  char message[120], format[200];
  int16_t other;
  bool excluded;

  if ( !row )
  {
    if ( state->specials[designSlot_199856] > 0 )
      RemoveDesignSpecial_6B3B4(designSlot_199856);
    return true;
  }
  name = TEXT32(specialDevices_17EEE0[item].name);
  excluded = IsSpecialExcluded_68613(item, &other);
  if ( listTaken_18B090[row] && state->specials[designSlot_199856] != item )
  {
    CopyHString_8F6DF(65, format);
    sprintf(message, format, name);
  }
  else if ( excluded )
  {
    otherName = TEXT32(specialDevices_17EEE0[other].name);
    if ( !strcmp(name, otherName) )
    {
      CopyHString_8F6DF(66, format);
      sprintf(message, format, name);
    }
    else
    {
      CopyHString_8F6DF(67, format);
      sprintf(message, format, GetArticle(otherName), otherName, GetArticle(name), name);
    }
  }
  else
  {
    if ( CountTakenSpecials_66742() >= 8 )
      return false;
    chosenRow_19B972 = row;
    state->specials[designSlot_199856] = item;
    return true;
  }
  *refused = true;
  sub_77433(message);
  return false;
}

/* the popup with the list of special devices */
void ChooseSpecial_68755(void)
{
  int16_t cancelField, screenField;
  type_scroll_list *list;
  bool done = false;
  bool redrawDesign = true;
  bool skipPage = true;
  int rowHeight, i;

  OpenScrollList();
  list = scrollList_1975C4;
  chosenRow_19B972 = -1;
  mapAnimFrame_19995E = 0;
  blinkStep_19B995 = 1;
  list->thumb = 140;
  list->visible = 10;
  list->length = 140;
  list->unknown24 = 2;
  list->step = 1;
  ShowDesignUnderPopup();
  ShadeDesignUnderPopup();
  ListSpecials_68413();
  list->thumbSize = GetScrollThumbSize_A00F1(list);
  rowHeight = (10 * list->length * list->step + 90) / list->count / 10;
  list->first = shipDesignState_1927A8->listFirst;
  list->thumb = list->length - list->thumbSize / 2 - list->first * rowHeight;
  list->setThumb = list->thumb;
  list->dragStart = list->thumb;
  PlaceSpecialPopup_686CB(list->count);
  AssignAutoFunction_1191CA(DrawSpecialPopup_65853, 3);
  ClearFields_11C2F0();
  AddSpecialListFields_65288(&cancelField, &screenField);
  blinkTimer_19B994 = 0;
  while ( !done )
  {
    int16_t input = GetInput_1171AB();
    int16_t hover = GetHoverField_114177();

    hoverRow_19B97C = -1;
    for ( i = 0; i < CountShownRows() && !done; ++i )
    {
      int row = list->first + i;

      if ( hover == listFields_192738[i] )
        hoverRow_19B97C = i;
      if ( input == listFields_192738[i] )
      {
        done = TakeSpecial(row, &skipPage);
      }
      else if ( input == -listFields_192738[i] )
      {
        int item = listItems_18B0E0[row];
        char text[1332];

        if ( item <= 0 )
        {
          ShowHelpPage_A59A1(691);
        }
        else
        {
          GetHelpEntryTitle_6FBEA(text, specialDevices_17EEE0[item].tech);
          ShowTitledMessage_A5EB2(specialDevices_17EEE0[item].name, text);
        }
      }
    }
    if ( input == specialsUpField_199862 )
    {
      ScrollListUp_A01C6(list);
      blinkTimer_19B994 = 0;
    }
    if ( input == specialsDownField_199850 )
    {
      ScrollListDown_A015D(list);
      blinkTimer_19B994 = 0;
    }
    if ( input == screenField || input == cancelField )
      done = true;
    else if ( input == -screenField )
      ShowHelpPage_A59A1(689);
    else if ( input == -cancelField )
      ShowHelpPage_A59A1(687);
    ClearFields_11C2F0();
    AddSpecialListFields_65288(&cancelField, &screenField);
    if ( done )
      break;
    if ( !skipPage && redrawDesign )
    {
      RedrawDesignUnderPopup_67E50();
      redrawDesign = false;
    }
    SetPageOff_124D41();
    DrawSpecialPopup_65853();
    if ( skipPage )
      skipPage = false;
    else
      TogglePagesWithAudio_1077D(0);
  }
  shipDesignState_1927A8->listFirst = list->first;
  shipDesignState_1927A8->listThumb = list->thumb;
  scrollList_1975C4 = 0;
  ReleaseBlock_1113CC((uint8_t*)dword_192EE8);
  currentScreen_199A08 = 3;
  UpdateDesign_6E8DA(currentPlayer_19999C);
  ClearFields_11C2F0();
}


//----- (00068D3D) --------------------------------------------------------
void GetSpecialCostAndSpace_68D3D(int16_t row, int16_t *cost, int16_t *space)
{
  int item = listItems_18B0E0[row];
  const type_special_device *device = &specialDevices_17EEE0[item];
  int size = shipDesignState_1927A8->size;

  *cost = device->cost[size];
  *space = device->space[size];
  if ( item != 4 )
  {
    int16_t level = TechLevel_6E70A(currentPlayer_19999C, device->tech);

    *cost = ReduceCostByLevel_6B519(*cost, level);
    *space = ReduceSpaceByLevel_6E60E(*space, level, sub_6F11C(device->tech));
  }
}


//----- (00068DE3) --------------------------------------------------------
int16_t FindListedWeapon_68DE3(int16_t weapon)
{
  int i;

  if ( scrollList_1975C4->count > 1 && weapon > -1 )
    for ( i = 0; i < scrollList_1975C4->count; ++i )
      if ( weapon == weaponList_192694[i].weapon )
        return i;
  return -1;
}


//----- (00068E78) --------------------------------------------------------
/* puts the chosen weapon (row of the list, 0 = none) into a slot of the design; *done = the popup closes */
void AcceptDesignWeapon_68E78(int16_t *done, int16_t row, int16_t slot)
{
  type_ship_design_state *design = shipDesignState_1927A8;

  if ( row == 0 )
  {
    if ( design->weapons[slot] > 0 )
    {
      RemoveDesignWeapon_6B428(slot);
      UpdateDesign_6E8DA(currentPlayer_19999C);
    }
  }
  else
  {
    char message[80];
    int16_t oldSpace = design->weaponSpaces[slot];
    int16_t newSpace;
    bool hadWeapon = design->weapons[slot] > 0;

    if ( !(uint16_t)ValidateWeaponArc_691A3(message) )
    {
      ShowMessage_77423(message);
      return;
    }
    if ( row <= -1 )
      return;
    design->weapons[slot] = GetListedWeapon_69529(row);
    design->weaponCounts[slot] = 1;
    design->weaponMods[slot] = GetChosenMods_67F5C();
    design->weaponArcs[slot] = chosenArc_19B976;
    design->weaponAmmo[slot] = IsMissileWeapon_6EDAE(design->weapons[slot]) ? ammoChoices[chosenAmmo_19B978] : 0;
    design->weaponSpaces[slot] = GetWeaponSpace_6EE8E(currentPlayer_19999C, design->weapons[slot], design->weaponCounts[slot],
                                                        design->weaponArcs[slot], design->weaponAmmo[slot], design->weaponMods[slot]);
    design->weaponCosts[slot] = GetWeaponCost_6EC74(design->weapons[slot], design->weaponCounts[slot], design->weaponArcs[slot],
                                          design->weaponAmmo[slot], design->weaponMods[slot]);
    newSpace = design->weaponSpaces[slot];
    if ( hadWeapon && newSpace > 0 )   /* as many as fit into the space of the old weapon */
    {
      int count = oldSpace / newSpace;

      if ( count < 1 )
        count = 1;
      if ( count > 99 )
        count = 99;
      design->weaponCounts[slot] = count;
    }
    UpdateDesign_6E8DA(currentPlayer_19999C);
  }
  currentScreen_199A08 = 3;
  *done = 1;
}


//----- (0006908A) --------------------------------------------------------
/* 1 = the mod can be picked, below zero = why not (see ShowModRefused) */
void ListWeaponMods_6908A(char *states)
{
  const type_player *player = &players_197F98[currentPlayer_19999C];
  const type_weapon_type *weapon;
  int i;

  memset(states, 0, 15);
  if ( chosenRow_19B972 <= -1 )
    return;
  weapon = &weaponTypes_17F803[weaponList_192694[chosenRow_19B972].weapon];
  for ( i = 1; i < 15; ++i )
  {
    if ( i == 13 )
      states[i] = weapon->type == 1 && player->techs[59] == 3 ? 1 : -3;
    else if ( !(weapon->flags >> i & 1) )
      states[i] = -2;
    else
      states[i] = CountKnownTechPrereqs_6D048(currentPlayer_19999C, weapon->tech) < weaponMods_17FD0B[i].level ? -6 : 1;
  }
}


//----- (000691A3) --------------------------------------------------------
/* 0 = no arc for a beam, *message tells it */
int16_t ValidateWeaponArc_691A3(char *message)
{
  int16_t valid = 1;

  *message = 0;
  if ( chosenRow_19B972 > -1 && !GetWeaponType_6EFEB(weaponList_192694[chosenRow_19B972].weapon) && chosenArc_19B976 == -1 )
  {
    valid = 0;
    strcpy(message, GetHString_7A990(68));
  }
  if ( chosenRow_19B972 < 0 || chosenRow_19B972 > scrollList_1975C4->count )
    chosenRow_19B972 = 0;
  return valid;
}


//----- (0006921B) --------------------------------------------------------
static bool IsWeaponKindShown(int weapon)
{
  switch ( GetWeaponType_6EFEB(weapon) )
  {
    case 0:
      return showBeams_181750 != 0;
    case 1:
    case 2:
      return showMissiles_181751 != 0;
    case 3:
      return showBombs_181752 != 0;
    case 4:
    case 5:
      return showSpecials_181753 && !(weaponTypes_17F803[weapon].number == 39 && HasOtherWeapon39_666F5());
    default:
      return false;
  }
}

/* the known weapons of the kinds that are shown */
void ListWeapons_6921B(int16_t player)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  memset(state->listAvailable, 0, sizeof state->listAvailable);
  memset(weaponList_192694, -1, 40 * sizeof *weaponList_192694);
  weaponList_192694[0].weapon = 0;
  weaponList_192694[0].cost = 99999;
  state->listAvailable[0] = 1;
  scrollList_1975C4->count = 1;
  for ( i = 1; i < 40 && scrollList_1975C4->count < 40; ++i )
  {
    int tech = weaponTypes_17F803[i].tech;
    int row = scrollList_1975C4->count;

    if ( players_197F98[player].techs[tech] != 3 || !IsWeaponKindShown(i) )
      continue;
    weaponList_192694[row].weapon = i;
    weaponList_192694[row].cost = techFields_17D904[techs_17E079[tech].field].cost;
    if ( state->weapons[designSlot_199856] == i )
      chosenRow_19B972 = row;
    ++scrollList_1975C4->count;
  }
  ScrollToChosenWeapon_68177();
  for ( i = 1; i < scrollList_1975C4->count; ++i )
    if ( GetUsedSpaceWithWeapon_6831F(weaponList_192694[i].weapon) <= state->space )
      return;
  strcpy((char *)&textBuffer_18FF78, GetHString_7A990(69));
}


//----- (00069529) --------------------------------------------------------
int16_t GetListedWeapon_69529(int16_t row)
{
  return weaponList_192694[row].weapon;
}


//----- (0006953B) --------------------------------------------------------
int SetWeaponPopupHelp_6953B(int16_t row)
{
  bool missile = row > -1 && IsMissileWeapon_6EDAE(weaponList_192694[row].weapon);

  return sub_6F5C1(scrollList_1975C4->count, popupX_19B96C, popupY_19B96E, missile);
}


//----- (00069583) --------------------------------------------------------
static void SortWeaponList(void)
{
  qsort(weaponList_192694, scrollList_1975C4->count, sizeof *weaponList_192694, CompareWeaponCost_69E59);
}

/* a click on an arc of a beam or on the ammo of a missile */
static void ChooseArcOrAmmo(int16_t input)
{
  char arcNames[5][30];
  char message[100], format[200];
  int type, i;

  if ( chosenRow_19B972 <= -1 )
    return;
  for ( i = 0; i < 4; ++i )
    strcpy(arcNames[i], GetHString_7A990(70 + i));
  strcpy(arcNames[4], (char *)&dword_1791DC);
  type = GetWeaponType_6EFEB(weaponList_192694[chosenRow_19B972].weapon);
  for ( i = 0; i < 5; ++i )
  {
    if ( type == 0 && input == arcFields_1991DE[i] )
    {
      if ( choiceAllowed_19B980[i] )
      {
        chosenArc_19B976 = 1 << i;
        continue;
      }
      CopyHString_8F6DF(75, format);
      sprintf(message, format, arcNames[i]);
      ShowMessage_77423(message);
    }
    else if ( (type == 1 || type == 2) && input == ammoFields_1991D4[i] )
    {
      if ( choiceAllowed_19B980[i] )
      {
        chosenArc_19B976 = 16;
        chosenAmmo_19B978 = i;
        continue;
      }
      CopyHString_8F6DF(76, format);
      sprintf(message, format, ammoChoices[i]);
      ShowMessage_77423(message);
    }
  }
}

/* 1 = a button of a kind of weapons was clicked */
static bool ToggleWeaponKind(int16_t input)
{
  if ( input == showBeamsField_199842 )
    showBeams_181750 = showBeams_181750 == 0;
  else if ( input == showMissilesField_199846 )
    showMissiles_181751 = showMissiles_181751 == 0;
  else if ( input == showBombsField_199844 )
    showBombs_181752 = showBombs_181752 == 0;
  else if ( input == showSpecialsField_199840 )
    showSpecials_181753 = showSpecials_181753 == 0;
  else
    return false;
  return true;
}

static void ToggleMods(int16_t input)
{
  int i;

  for ( i = 1; i < 15; ++i )
  {
    if ( input == -modFields_1991E8[i] )
    {
      ShowModHelp_67BC7(i);
    }
    else if ( input == modFields_1991E8[i] && modStates_19B985[i] == 1 )
    {
      modChosen_1991B6[i] = modChosen_1991B6[i] == 0;
      if ( i == 1 && modChosen_1991B6[1] )   /* mods 1 and 2 cannot be together */
        modChosen_1991B6[2] = 0;
      else if ( i == 2 && modChosen_1991B6[2] )
        modChosen_1991B6[1] = 0;
    }
  }
}

/* a click on a row of the list; the second click takes the weapon */
static void ClickWeaponRow(int16_t row, int16_t slot, int16_t *done)
{
  int16_t weapon;

  if ( !row )
  {
    *done = 1;
    chosenArc_19B976 = 0;
    chosenMods_19B966 = 0;
    chosenRow_19B972 = 0;
  }
  if ( row <= -1 || chosenRow_19B972 == row )
  {
    AcceptDesignWeapon_68E78(done, chosenRow_19B972, slot);
    return;
  }
  chosenRow_19B972 = row;
  weapon = weaponList_192694[row].weapon;
  if ( weapon == -1 )
  {
    *done = 1;
  }
  else if ( shipDesignState_1927A8->weapons[slot] > 0 && weapon == shipDesignState_1927A8->weapons[slot] )
  {
    ChooseDesignWeapon_67FFC(slot);
  }
  else
  {
    memset(modChosen_1991B6, 0, sizeof modChosen_1991B6);
    chosenMods_19B966 = 0;
    chosenArc_19B976 = GetWeaponType_6EFEB(weapon) ? 16 : 1;
    chosenAmmo_19B978 = Hook150_CodeWord(0x69AC6, 1);
    SetWeaponPopupHelp_6953B(chosenRow_19B972);
  }
}

static void ShowWeaponHelp(int16_t row)
{
  int weapon = weaponList_192694[row].weapon;
  char text[1332];

  if ( weapon <= 0 )
  {
    ShowHelpPage_A59A1(690);
    return;
  }
  GetHelpEntryTitle_6FBEA(text, weaponTypes_17F803[weapon].tech);
  ShowTitledMessage_A5EB2(weaponTypes_17F803[weapon].name, text);
}

/* a click on the picture of the arcs: this weapon has none */
static void ShowNoArcMessage(void)
{
  char message[100], format[200];
  int type;

  if ( chosenRow_19B972 == -1 )
  {
    ShowMessage_77423(GetHString_7A990(78));
    return;
  }
  type = GetWeaponType_6EFEB(weaponList_192694[chosenRow_19B972].weapon);
  if ( type < 3 || type > 5 )
    return;
  CopyHString_8F6DF(79, format);
  sprintf(message, format, WEAPON_NAME(0x7803, weaponList_192694[chosenRow_19B972].weapon));
  ShowMessage_77423(message);
}

/* the list after a change of the shown kinds; true = its size changed */
static bool ListWeaponsAgain(void)
{
  type_scroll_list *list = scrollList_1975C4;
  int16_t oldCount = list->count;
  int16_t weapon = chosenRow_19B972 <= -1 ? -1 : weaponList_192694[chosenRow_19B972].weapon;

  ListWeapons_6921B(currentPlayer_19999C);
  SortWeaponList();
  if ( list->count < 10 )
    list->first = 0;
  else if ( list->count < list->first + 10 )
    list->first = list->count - 10;
  chosenRow_19B972 = FindListedWeapon_68DE3(weapon);
  if ( list->count != oldCount )
    PlaceWeaponPopup_6667C();
  SetWeaponPopupHelp_6953B(chosenRow_19B972);
  MarkFittingWeapons_6828D();
  return list->count != oldCount;
}

/* the popup with the list of weapons, their arcs, ammo and mods */
void ChooseWeapon_69583(void)
{
  int16_t cancelField, screenField;
  int16_t slot = designSlot_199856;
  int16_t done = 0;
  bool redrawDesign = true;
  bool first = true;
  type_scroll_list *list;
  int i;

  OpenScrollList();
  list = scrollList_1975C4;
  chosenRow_19B972 = -1;
  chosenArc_19B976 = 0;
  mapAnimFrame_19995E = 0;
  blinkStep_19B995 = 1;
  blinkTimer_19B994 = 0;
  list->unknown24 = 3;
  ShowDesignUnderPopup();
  memset(listItems_18B0E0, 0, sizeof(listItems_18B0E0));
  ListWeapons_6921B(currentPlayer_19999C);
  SortWeaponList();
  MarkFittingWeapons_6828D();
  list->visible = 10;
  list->length = 120;
  list->thumbSize = GetScrollThumbSize_A00F1(list);
  list->setThumb = -1;
  list->step = 1;
  list->thumb = list->length - list->thumbSize / 2;
  word_199972 = 0;
  ShadeDesignUnderPopup();
  ClearFields_11C2F0();
  AddWeaponPopupFields_64B94(&cancelField, &screenField);
  AssignAutoFunction_1191CA(DrawWeaponPopup_65CFA, 1);
  PlaceWeaponPopup_6667C();
  ChooseDesignWeapon_67FFC(slot);
  SetWeaponPopupHelp_6953B(slot);
  while ( !done )
  {
    int16_t input = GetInput_1171AB();
    int16_t hover = GetHoverField_114177();
    int16_t row, click;

    if ( input == screenField || input == cancelField )
      done = 1;
    else if ( input == -screenField )
      ShowHelpPage_A59A1(688);
    ChooseArcOrAmmo(input);
    ToggleWeaponKind(input);
    ToggleMods(input);
    click = FindWeaponRow_67E9C(hover, input, &hoverRow_19B97C, &row);
    if ( click == 1 )
      ShowWeaponHelp(row);
    else if ( click == 0 )
      ClickWeaponRow(row, slot, &done);
    for ( i = 1; i < 15; ++i )
      if ( input == modFields_1991E8[i] && modStates_19B985[i] < 0 && modStates_19B985[i] > -8 )
        ShowModRefused_67CCF(i);
    if ( input == arcAreaField_19B97E )
      ShowNoArcMessage();
    if ( (input == showBeamsField_199842 || input == showMissilesField_199846 || input == showBombsField_199844
          || input == showSpecialsField_199840) && ListWeaponsAgain() )
      redrawDesign = true;
    if ( input == weaponsUpField_19B968 )
    {
      blinkTimer_19B994 = 0;
      ScrollListUp_A01C6(list);
    }
    if ( input == weaponsDownField_19B970 )
    {
      blinkTimer_19B994 = 0;
      ScrollListDown_A015D(list);
    }
    if ( input == weaponAcceptField_199848 )
      AcceptDesignWeapon_68E78(&done, chosenRow_19B972, slot);
    if ( done )
      break;
    chosenMods_19B966 = GetPickedMods();
    ClearFields_11C2F0();
    AddWeaponPopupFields_64B94(&cancelField, &screenField);
    if ( !first && redrawDesign )
    {
      RedrawDesignUnderPopup_67E50();
      redrawDesign = false;
    }
    SetPageOff_124D41();
    DrawWeaponPopup_65CFA();
    if ( first )
      first = false;
    else
      TogglePagesWithAudio_1077D(0);
  }
  scrollList_1975C4 = 0;
  ReleaseBlock_1113CC((uint8_t*)dword_192EE8);
  DeactivateAutoFunction_119281();
  ClearFields_11C2F0();
  currentScreen_199A08 = 3;
}


//----- (00069E2F) --------------------------------------------------------
int DrawFrameRect_69E2F( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6)
{
  return DrawFrame_1297C3(a1, a2, a3 - a1 + 1, a4 - a2 + 1, a5, a6);
}


//----- (00069E59) --------------------------------------------------------
/* the dearest technology first */
int CompareWeaponCost_69E59(const void *a, const void *b)
{
  return ((const type_listed_weapon *)b)->cost - ((const type_listed_weapon *)a)->cost;
}


//----- (00069E62) --------------------------------------------------------
static int16_t AddDesignArea(int16_t x, int16_t y, int16_t right, int16_t bottom)
{
  return AddHiddenField_11438B(x, y, right, bottom, &byte_1791EB, 41);
}

static int16_t AddDesignButton(int16_t x, int16_t y, type_flic_header *picture, const void *key)
{
  return AddButtonField_1151B0(x, y, (int)&byte_1791EB, picture, (_BYTE *)key, 40);
}

static int16_t CalcSpaceOfMoreWeapons(const type_ship_design_state *state, int slot)
{
  return GetWeaponSpace_6EE8E(currentPlayer_19999C, state->weapons[slot], state->weaponCounts[slot] + 1,
                                state->weaponArcs[slot], state->weaponAmmo[slot], state->weaponMods[slot]);
}

static void AddWeaponRowFields(const type_ship_design_state *state, int row, int canAdd)
{
  int slot = row + (uint8_t)weaponRowOffset_199EF5;
  int hasWeapon = state->weapons[slot] > 0;
  int16_t y = 13 * row + 169;
  int16_t space;

  word_18B1F0[row] = -1000;
  weaponMinusFields_18B200[row] = -1000;
  weaponPlusFields_18B1E0[row] = -1000;
  weaponFields_18B210[row] = -1000;
  if ( !canAdd && !(row > 0 && hasWeapon) )
    return;

  if ( hasWeapon && state->weaponCounts[slot] > 1 )
    weaponMinusFields_18B200[row] = AddDesignButton(55, y, minusButton_1927EC, &byte_1791EB);
  else if ( hasWeapon )
    AddHiddenField_11438B(55, y, 68, y + 12, &byte_1791EB, 0);

  space = CalcSpaceOfMoreWeapons(state, slot);
  if ( hasWeapon && state->usedSpace + space - (int16_t)state->weaponSpaces[slot] <= state->space )
    weaponPlusFields_18B1E0[row] = AddDesignButton(19, y, plusButton_1927F8, &byte_1791EB);
  else if ( hasWeapon )
    AddDesignArea(19, y, 32, y + 12);

  weaponFields_18B210[row] = hasWeapon ? AddDesignArea(77, y, 556, y + 13) : AddDesignArea(16, y, 623, y + 13);
}

void AddDesignFields_69E62(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  char colors[8];
  int16_t height;
  int canAdd;
  int i;

  for ( i = 0; i < 6; ++i )
    sizeButtonStates_19B9AC[i] = GetSizeButtonState_6A3E5();
  for ( i = 0; i < 6; ++i )
  {
    int16_t x, y, right, bottom;

    GetSizeButtonPlace_6C8F9(i, &x, &y, &right, &bottom);
    if ( sizeButtonStates_19B9AC[i] == 1 )
      sizeFields_192750[i] = AddMultiButtonField_115383(x, y, (int)&byte_1791EB, sizeButtons_18B248[i],
                                                        (int)&designSize_199854, i, &byte_1791EB, 41);
    else
      sizeFields_192750[i] = AddDesignArea(x, y, right, bottom);
  }
  canAdd = KnowsTechOfGroup_6E1DC(3);
  for ( i = 0; i < 8; ++i )
    AddWeaponRowFields(state, i, canAdd);
  canAdd = KnowsTechOfGroup_6E1DC(9);
  for ( i = 0; i < 8; ++i )
  {
    int16_t y = 13 * i + 319;

    word_18B1D0[i] = -1000;
    specialFields_18B220[i] = canAdd ? AddDesignArea(17, y, 623, y + 13) : -1000;
  }
  prevPictureField_199866 = AddDesignButton(17, 82, prevPictureButton_192810, &byte_1791EB);
  nextPictureField_199852 = AddDesignButton(94, 82, nextPictureButton_1927D0, &byte_1791EB);
  CopyColorRamp_8F6F8(4u, 85, 89, colors);
  SetFontStyle_120BB5(4, colors);
  height = GetFontHeight_122259();
  designNameField_19985C = (uint16_t)sub_115BEA(18, (27 - height) / 2 + 17, 134, height + 2,
                                                (int)(intptr_t)state->name, 15, 0, 0, 41, 0);
  shieldField_19B9B4 = AddDesignArea(437, 56, 627, 95);
  computerField_19B9B2 = AddDesignArea(437, 97, 627, 123);
  designCancelField_199864 = AddDesignButton(461, 443, designCancelButton_1927F0, &aLb[0]);
  designClearField_19984C = AddDesignButton(374, 443, designClearButton_1927E8, &aLb[1]);
  if ( state->space < state->usedSpace )   /* 6A36D jl */
    designAcceptField_19984E = -1000;
  else
    designAcceptField_19984E = AddDesignButton(547, 443, designAcceptButton_1927E4, &aLb[2]);
  word_19C18C = AddDesignArea(0, 470, 10, 479);
  AddHiddenField_11438B(0, 0, 639, 479, &byte_1791EB, 0);
}


//----- (0006A3E5) --------------------------------------------------------
/* 1 = the size can be chosen, else the number of the message why not */
char GetSizeButtonState_6A3E5(void)
{
  return refitDesign_199EF1 ? -12 : 1;
}


//----- (0006A406) --------------------------------------------------------
/* what the mods add to the cost and the space of a weapon, in percent; mods 1 and 2 are the mount */
void SumModPercents_6A406(int16_t mods, int16_t *cost, int16_t *space)
{
  int i;

  *cost = 0;
  *space = 0;
  for ( i = 3; i < 15; ++i )
  {
    if ( mods >> i & 1 )
    {
      *cost += weaponMods_17FD0B[i].cost;
      *space += weaponMods_17FD0B[i].space;
    }
  }
}


//----- (0006A636) --------------------------------------------------------
/* cost and space of a weapon with the mount of the mods, in percent */
void GetMountPercents_6A636(int16_t mods, int16_t *cost, int16_t *space)
{
  int mount = mods & 2 ? 1 : mods & 4 ? 2 : 0;

  *cost = 100;
  *space = 100;
  if ( mount )
  {
    *cost += weaponMods_17FD0B[mount].cost;
    *space += weaponMods_17FD0B[mount].space;
  }
}


//----- (0006A6A1) --------------------------------------------------------
/* the design on the screen as a design of a ship */
void GetScreenDesign_6A6A1(type_ship_design *design)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  strcpy(design->name, state->name);
  design->size = state->size;
  design->shield = 0;
  design->drive = state->drive;
  design->computer = state->computer;
  design->armor = state->armor;
  memset(design->specials, 0, sizeof design->specials);
  for ( i = 0; i < 8; ++i )
    if ( state->specials[i] > 0 )
      SetBit_127712(design->specials, state->specials[i]);
  for ( i = 0; i < 8; ++i )
  {
    type_ship_weapon *weapon = &design->weapons[i];

    weapon->type = state->weapons[i];
    weapon->maxCount = state->weaponCounts[i];
    weapon->arc = state->weaponArcs[i];
    weapon->mods = state->weaponMods[i];
    weapon->ammo = state->weaponAmmo[i];
  }
  design->picture = state->picture;
  design->cost = state->cost;
  design->buildDate = stardate_192FD8;
  design->baseCombatSpeed = g_orion150 ? CalcSpeedByLoad_6B86A(state) : CalcDesignCombatSpeed_6B7CF(state);   /* 1.50 6A7B6: jmp */
}


//----- (0006A7C8) --------------------------------------------------------
static int CalcSizeSpace(int size)
{
  int space = shipSizes_18001E[size].space;

  if ( players_197F98[currentPlayer_19999C].techs[89] == 3 )   /* 1.50 06A873, 06B603, 06E95E: sub_1E13C6 */
    space = g_orion150 ? space * (*(uint16_t *)Hook150_Eseg(0x23D0FA) + 100) / 100 : 125 * space / 100;
  return space;
}

/* the devices of a bit set go to the slots of the design */
static int LoadDesignSpecials(type_ship_design_state *state, const uint8_t *devices)
{
  int count = 0;
  int i;

  for ( i = 0; i < 39 && count < 8; ++i )
    if ( (uint16_t)GetBit_1276F0(devices, i) )
      state->specials[count++] = i;
  return count;
}

void LoadBlueprint_6A7C8(int16_t player, int16_t index)
{
  const type_ship_design *blueprint = &players_197F98[player].blueprints[index];
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  memset(state, 0, sizeof *state);
  strcpy(state->name, (char *)sub_77AE6(player, index));
  state->drive = GetBestDrive_56726(player);
  state->mapSpeed = driveTypes_17FE70[state->drive].speed;
  state->size = blueprint->size;
  state->space = CalcSizeSpace(state->size);
  state->computer = Hook150_1E415C(player, index);   /* 1.50 6A890 */
  state->picture = blueprint->picture;
  state->armor = GetBestArmor_5685F(player);
  state->fuel = sub_5709F(player);
  state->shield = Hook150_1E4178(currentPlayer_19999C, index);   /* 1.50 6A8E6 */
  for ( i = 0; i < 8; ++i )
  {
    const type_ship_weapon *weapon = &blueprint->weapons[i];

    state->weapons[i] = weapon->type;
    state->weaponCounts[i] = weapon->maxCount;
    state->weaponMods[i] = weapon->mods;
    state->weaponArcs[i] = weapon->arc;
    state->weaponAmmo[i] = weapon->ammo;
    if ( weaponTypes_17F803[weapon->type].type == 2 || IsMissileWeapon_6EDAE(weapon->type) && (weapon->arc & 0xF) == 0 )
      state->weaponArcs[i] = 16;
    if ( weapon->type > 0 )
      ++state->weaponTotal;
  }
  state->specialTotal = LoadDesignSpecials(state, blueprint->specials);
  state->listThumb = 140;
  state->combatSpeed = CalcDesignCombatSpeed_6B7CF(state);
  UpdateDesign_6E8DA(player);
}


//----- (0006AB1B) --------------------------------------------------------
void CountDesignWeapons_6AB1B(void)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  state->weaponTotal = 0;
  for ( i = 0; i < 8; ++i )
    if ( state->weapons[i] > 0 )
      ++state->weaponTotal;
}


//----- (0006AB4E) --------------------------------------------------------
void CountDesignSpecials_6AB4E(void)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  state->specialTotal = 0;
  for ( i = 0; i < 8; ++i )
    if ( state->specials[i] > 0 )
      ++state->specialTotal;
}


//----- (0006AB9A) --------------------------------------------------------
static void AddOneWeapon(type_ship_design_state *state, int slot)
{
  if ( ++state->weaponCounts[slot] > 99 )
    state->weaponCounts[slot] = 99;
}

static void RemoveOneWeapon(type_ship_design_state *state, int slot)
{
  if ( --state->weaponCounts[slot] < 1 )
    state->weaponCounts[slot] = 1;
}

/* a held + or - button of a weapon repeats */
void HoldWeaponButtons_6AB9A(void)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int changed = 0;
  int16_t field;
  int row;

  if ( GetMouseButtons_124075() != 1 )
  {
    word_181760 = 0;
    return;
  }
  ++word_181760;
  field = sub_113F8C();
  for ( row = 0; row < 8; ++row )
  {
    int slot = row + (uint8_t)weaponRowOffset_199EF5;

    if ( field == -1000 || state->weapons[row] <= 0 )
      continue;
    if ( field == weaponPlusFields_18B1E0[row] && word_181760 > 4 )
    {
      int16_t space = GetWeaponSpace_6EE8E(currentPlayer_19999C, state->weapons[row], 1, state->weaponArcs[row],
                                             state->weaponAmmo[row], state->weaponMods[row]);

      if ( state->usedSpace + space <= state->space )
      {
        AddOneWeapon(state, slot);
        changed = 1;
      }
      break;
    }
    if ( field == weaponMinusFields_18B200[row] && word_181760 > 5 )
    {
      RemoveOneWeapon(state, slot);
      changed = 1;
      break;
    }
  }
  ++byte_19B9B9;
  if ( changed )
    UpdateDesign_6E8DA(currentPlayer_19999C);
}


//----- (0006AD3E) --------------------------------------------------------
/* the special device 7 excludes a shield */
_BOOL1 DropShieldByDevice_6AD3E(void)
{
  if ( !DesignHasSpecial_6B7FF(shipDesignState_1927A8, 7) )
    return 0;
  shipDesignState_1927A8->shield = 0;
  return 1;
}


//----- (0006AD7C) --------------------------------------------------------
void DesignComputerClick_6AD7C(int16_t field, int16_t *changed, int16_t *leave)
{
  type_ship_design_state *state = shipDesignState_1927A8;

  if ( field == computerField_19B9B2 )
  {
    if ( !(uint8_t)GetBestComputer_5680D(currentPlayer_19999C) )
    {
      sub_77433(GetHString_7A990(80));
      return;
    }
    designPopup_199860 = 8;
    popupChoice_19985E = state->computer;
    designCost_19B998 -= state->computerCost;
  }
  else if ( field == shieldField_19B9B4 )
  {
    if ( DropShieldByDevice_6AD3E() )
    {
      sub_77433(GetHString_7A990(81));
      return;
    }
    if ( !(uint8_t)GetBestShield_5679E(currentPlayer_19999C) )
    {
      sub_77433(GetHString_7A990(82));
      return;
    }
    designPopup_199860 = 2;
    popupChoice_19985E = state->shield;
    designCost_19B998 -= state->shieldCost;
    designFreeSpace_19B9A4 += state->shieldSpace;
  }
  else
  {
    return;
  }
  ChooseComponent_6603E();
  state->helpChanged = 1;
  *changed = 1;
  currentScreen_199A08 = 3;
  *leave = 99;
}


//----- (0006AE96) --------------------------------------------------------
/* another picture of the ship; the size 5 has only one */
void DesignPictureClick_6AE96(int16_t field)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int firstPicture = 8 * state->size;

  if ( field != prevPictureField_199866 && field != nextPictureField_199852 )
    return;
  if ( state->size != 5 )
  {
    if ( field == prevPictureField_199866 )
    {
      if ( --state->picture < firstPicture )
        state->picture = firstPicture + 7;
    }
    else if ( ++state->picture > firstPicture + 7 )
    {
      state->picture = firstPicture;
    }
  }
  if ( !designNameEdited_19B9BA )
    GetShipName_6C897(players_197F98[currentPlayer_19999C].picture, state->size,
                      state->size != 5 ? state->picture % 8 : 0, state->name);
}


//----- (0006AF9B) --------------------------------------------------------
/* a click to an empty row fills the first empty slot */
static int16_t FindDesignSlot(const int16_t *slots, int slot)
{
  int i;

  if ( slots[slot] )
    return slot;
  for ( i = 0; i < 8; ++i )
    if ( !slots[i] )
      return i;
  return slot;
}

void DesignSpecialClick_6AF9B(int16_t field, int16_t *leave)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  for ( i = 0; i < 8; ++i )
  {
    if ( word_1999BC == specialFields_18B220[i] )
      word_1999BC = i + 2000;
    if ( field == specialFields_18B220[i] )
    {
      designSlot_199856 = FindDesignSlot(state->specials, i + (uint8_t)specialRowOffset_199EF4);
      designPopup_199860 = 9;
      designFreeSpace_19B9A4 += state->specialSpaces[designSlot_199856];
      designCost_19B998 -= state->specialCosts[designSlot_199856];
      DeactivateHelpList_1196F7();
      ChooseSpecial_68755();
      state->helpChanged = 1;
      currentScreen_199A08 = 3;
      *leave = 99;
    }
    else if ( field == -specialFields_18B220[i] && state->specials[i] > 0 )
    {
      const type_special_device *device = &specialDevices_17EEE0[state->specials[i]];
      char text[1332];

      GetHelpEntryTitle_6FBEA(text, device->tech);
      ShowTitledMessage_A5EB2(device->name, (int)text);
    }
  }
}


//----- (0006B0EF) --------------------------------------------------------
void DesignWeaponClick_6B0EF(int16_t field, int16_t *leave)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  for ( i = 0; i < 8; ++i )
  {
    if ( word_1999BC == weaponFields_18B210[i] )
      word_1999BC = i + 1000;
    if ( field == weaponFields_18B210[i] )
    {
      sub_119441();
      sub_117174(20);
      designSlot_199856 = FindDesignSlot(state->weapons, i + (uint8_t)weaponRowOffset_199EF5);
      designPopup_199860 = 3;
      designFreeSpace_19B9A4 += state->weaponSpaces[designSlot_199856];
      designCost_19B998 -= state->weaponCosts[designSlot_199856];
      DeactivateHelpList_1196F7();
      ChooseWeapon_69583();
      state->helpChanged = 1;
      currentScreen_199A08 = 3;
      *leave = 99;
    }
    else if ( field == -weaponFields_18B210[i] && state->weapons[i] > 0 )
    {
      const type_weapon_type *weapon = &weaponTypes_17F803[state->weapons[i]];
      char text[1332];

      GetHelpEntryTitle_6FBEA(text, weapon->tech);
      ShowTitledMessage_A5EB2(weapon->name, (int)text);
    }
  }
}


//----- (0006B247) --------------------------------------------------------
/* the Clear button: an empty design with the best parts */
void ClearDesign_6B247(void)
{
  type_ship_design_state *state = shipDesignState_1927A8;

  state->drive = GetBestDrive_56726(currentPlayer_19999C);
  state->mapSpeed = driveTypes_17FE70[state->drive].speed;
  state->computer = GetBestComputer_5680D(currentPlayer_19999C);
  state->armor = GetBestArmor_5685F(currentPlayer_19999C);
  state->fuel = sub_5709F(currentPlayer_19999C);
  memset(state->weapons, 0, sizeof state->weapons);
  memset(state->weaponCounts, 0, sizeof state->weaponCounts);
  memset(state->weaponArcs, 0, sizeof state->weaponArcs);
  memset(state->weaponMods, 0, sizeof state->weaponMods);
  memset(state->weaponCosts, 0, sizeof state->weaponCosts);
  memset(state->weaponSpaces, 0, sizeof state->weaponSpaces);
  memset(state->weaponAmmo, 0, sizeof state->weaponAmmo);
  memset(state->specials, 0, sizeof state->specials);
  memset(state->specialCosts, 0, sizeof state->specialCosts);
  memset(state->specialSpaces, 0, sizeof state->specialSpaces);
  UpdateDesign_6E8DA(currentPlayer_19999C);
}


//----- (0006B342) --------------------------------------------------------
/* only the name stays; no caller */
void ClearBlueprint_6B342(int16_t player, int16_t index)
{
  type_ship_design *blueprint = &players_197F98[player].blueprints[index];
  char name[20];

  strcpy(name, blueprint->name);
  memset(blueprint, 0, sizeof *blueprint);
  strcpy(blueprint->name, name);
}


//----- (0006B3B4) --------------------------------------------------------
void RemoveDesignSpecial_6B3B4(int16_t slot)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int last = (uint8_t)designSpecialCount_199EF3 - 1;
  int i;

  for ( i = slot; i < last; ++i )
  {
    state->specials[i] = state->specials[i + 1];
    state->specialCosts[i] = state->specialCosts[i + 1];
    state->specialSpaces[i] = state->specialSpaces[i + 1];
  }
  state->specials[last] = 0;
  state->specialCosts[last] = 0;
  state->specialSpaces[last] = 0;
}


//----- (0006B428) --------------------------------------------------------
void RemoveDesignWeapon_6B428(int16_t slot)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  int last = (uint8_t)designWeaponCount_199EED - 1;
  int i;

  for ( i = slot; i < last; ++i )
  {
    state->weapons[i] = state->weapons[i + 1];
    state->weaponCounts[i] = state->weaponCounts[i + 1];
    state->weaponArcs[i] = state->weaponArcs[i + 1];
    state->weaponMods[i] = state->weaponMods[i + 1];
    state->weaponCosts[i] = state->weaponCosts[i + 1];
    state->weaponSpaces[i] = state->weaponSpaces[i + 1];
    state->weaponAmmo[i] = state->weaponAmmo[i + 1];
  }
  state->weapons[last] = 0;
  state->weaponCounts[last] = 0;
  state->weaponArcs[last] = 0;
  state->weaponMods[last] = 0;
  state->weaponCosts[last] = 0;
  state->weaponSpaces[last] = 0;
  state->weaponAmmo[last] = 0;
}


//----- (0006B4D7) --------------------------------------------------------
int16_t GetComputerCost_6B4D7(int16_t computer)
{
  int16_t cost = computerTypes_17FDEC[computer].space[shipDesignState_1927A8->size];

  return cost ? cost : computer > 0;
}


//----- (0006B519) --------------------------------------------------------
/* newer techs of the same field make a part cheaper */
int16_t ReduceCostByLevel_6B519(int16_t cost, int16_t level)
{
  static const uint8_t percents[5] = { 100, 75, 55, 40, 30 };
  int16_t result = cost * (level >= 0 && level < 5 ? percents[level] : 25) / 100;

  return !result && cost > 0 ? 1 : result;
}


//----- (0006B577) --------------------------------------------------------
/* the cost of a design outside the design screen */
int16_t CalcShipDesignCost_6B577(int16_t player, type_ship_design *design)
{
  type_ship_design_state state;
  int i;

  memset(&state, 0, sizeof state);
  shipDesignState_1927A8 = &state;   /* the original also leaves the pointer to its stack behind */
  strcpy(state.name, design->name);
  state.drive = design->drive;
  state.mapSpeed = driveTypes_17FE70[state.drive].speed;
  state.size = design->size;
  if ( g_orion150 )   /* 1.50 06B5D2: sub_1E0A21 */
    state.shield = design->shield;
  state.space = CalcSizeSpace(state.size);
  state.computer = design->computer;
  state.picture = (int8_t)design->picture;
  state.armor = design->armor;
  state.fuel = sub_5709F(player);
  for ( i = 0; i < 8; ++i )
  {
    state.weapons[i] = design->weapons[i].type;
    state.weaponCounts[i] = design->weapons[i].maxCount;
    state.weaponMods[i] = design->weapons[i].mods;
    state.weaponArcs[i] = design->weapons[i].arc;
    state.weaponAmmo[i] = design->weapons[i].ammo;
  }
  LoadDesignSpecials(&state, design->specials);
  Hook150_1E096A(player);   /* 1.50 6B72E: call 1E096A */
  state.combatSpeed = CalcDesignCombatSpeed_6B7CF(&state);
  if ( g_orion150 )   /* 1.50 6B75B: byte 1E0969 = the level instead of UpdateDesign_6E8DA */
    *Hook150_Ecode(0x1E0969) = state.combatSpeed;
  else
    UpdateDesign_6E8DA(player);
  return state.cost;
}


//----- (0006B77B) --------------------------------------------------------
int16_t CalcDesignArmor_6B77B(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int hull = shipSizes_18001E[state->size].armor;
  int16_t points = hull * armorTypes_17F638[state->armor].strength / 100 + hull;

  return DesignHasSpecial_6B7FF(state, 14) ? 3 * points : points;
}


//----- (0006B7CF) --------------------------------------------------------
uint8_t CalcDesignCombatSpeed_6B7CF(const type_ship_design_state *state)
{
  uint8_t speed = CalcSpeedByLoad_6B86A(state);

  return DesignHasSpecial_6B7FF(state, 2) && byte_19B9B8 ? speed + 5 : speed;
}


//----- (0006B7FF) --------------------------------------------------------
int8_t DesignHasSpecial_6B7FF(const type_ship_design_state *state, int16_t special)
{
  int i;

  for ( i = 0; i < 8; ++i )
    if ( state->specials[i] == special )
      return 1;
  return 0;
}


//----- (0006B82A) --------------------------------------------------------
char GetFullShipSpeed_6B82A(const type_ship_design_state *state)
{
  return driveTypes_17FE70[state->drive].combatSpeed[state->size];
}


//----- (0006B84A) --------------------------------------------------------
char GetEmptyShipSpeed_6B84A(const type_ship_design_state *state)
{
  return driveTypes_17FE70[state->drive].maxCombatSpeed[state->size];
}


//----- (0006B86A) --------------------------------------------------------
/* an empty ship is faster than a full one */
uint8_t CalcSpeedByLoad_6B86A(const type_ship_design_state *state)
{
  const type_drive_type *drive = &driveTypes_17FE70[state->drive];
  int fullSpeed = (uint8_t)drive->combatSpeed[state->size];
  int emptySpeed = drive->maxCombatSpeed[state->size];
  int load = 100 * state->usedSpace;
  int rules150 = g_orion150 && *Hook150_Eseg(0x23CDEB) != 1;   /* 1.50 06B89B, 06B8C3: sub_1E2B0B, sub_1E2B50 */
  int speed;

  if ( rules150 && DesignHasSpecial_6B7FF(state, 4) )
  {
    load = 100 * (state->usedSpace - specialDevices_17EEE0[4].space[state->size]);
    if ( load < 0 )
      load = 0;
  }
  speed = emptySpeed - (emptySpeed - fullSpeed) * (load / state->space) / 100;
  if ( rules150 && fullSpeed > *Hook150_Eseg(0x23CDEA) )
    fullSpeed = *Hook150_Eseg(0x23CDEA);
  return fullSpeed > speed ? fullSpeed : speed;
}


//----- (0006B8D2) --------------------------------------------------------
char GetDesignShield_6B8D2(void)
{
  return shipDesignState_1927A8->shield;
}


//----- (0006B8DB) --------------------------------------------------------
int16_t sub_6B8DB()
{
  return shipDesignState_1927A8->shieldCost;
}


//----- (0006B8E5) --------------------------------------------------------
int16_t sub_6B8E5()
{
  return shipDesignState_1927A8->shieldSpace;
}


//----- (0006B8EF) --------------------------------------------------------
int GetDesignShieldStrength_6B8EF(void)
{
  int strength = shieldTypes_17F6A1[shipDesignState_1927A8->shield].strength;

  return DesignHasSpecial_6B7FF(shipDesignState_1927A8, 13) ? strength + 3 : strength;
}


//----- (0006B91A) --------------------------------------------------------
int CalcDesignStructure_6B91A(void)
{
  return CalcStructurePoints_58330(shipDesignState_1927A8->size, DesignHasSpecial_6B7FF(shipDesignState_1927A8, 27), currentPlayer_19999C);
}


//----- (0006B949) --------------------------------------------------------
int16_t GetDesignCost_6B949()
{
  type_ship_design design;

  if ( !refitDesign_199EF1 )
    return designCost_19B998;
  GetScreenDesign_6A6A1(&design);
  return sub_D108B(currentPlayer_19999C, &players_197F98[currentPlayer_19999C].blueprints[curBlueprint_199838], &design);
}


//----- (0006B9B2) --------------------------------------------------------
/* the + and - buttons of the weapons */
static int ChangeWeaponCount(type_ship_design_state *state, int16_t field)
{
  int row;

  for ( row = 0; row < 8; ++row )
  {
    int slot = row + (uint8_t)weaponRowOffset_199EF5;

    if ( field == weaponPlusFields_18B1E0[row] )
    {
      int16_t space = state->usedSpace + CalcSpaceOfMoreWeapons(state, slot) - state->weaponSpaces[slot];

      if ( space > state->space )
        return 0;
      AddOneWeapon(state, slot);
      byte_19B9B9 = 0;
      return 1;
    }
    if ( field == weaponMinusFields_18B200[row] )
    {
      RemoveOneWeapon(state, slot);
      byte_19B9B9 = 0;
      return 1;
    }
  }
  return 0;
}

static void ShowDesignCost(const type_ship_design_state *state)
{
  designFreeSpace_19B9A4 = state->space - state->usedSpace;
  designCost_19B998 = state->cost;
}

static void ClearDesignFields(void)
{
  ClearFields_11C2F0();
  word_19B9B6 = -1000;
}

static void EnterDesignScreen(void)
{
  if ( enterDesignScreen_199EF2 )
  {
    byte_199EEF = 1;
    LoadDesignScreen_6C98D();
    LoadBlueprint_6A7C8(currentPlayer_19999C, curBlueprint_199838);
    dword_19274C = SumDesignCost_6E777();
    if ( refitDesign_199EF1 && !g_orion150 )   /* 1.50 6BA64: jmp */
      shipDesignState_1927A8->cost = 0;
    ShowDesignCost(shipDesignState_1927A8);
    designSize_199854 = shipDesignState_1927A8->size;
    ClearDesignFields();
    AddDesignFields_69E62();
    sub_1172D4();
    sub_124B65();
    FadeOut_C5BB9();
    LoadPalette_1205E6(4, 0, 255);
    MarkPaletteChanged_1318D4(0, 255);
    LoadShipColorPalette_585E0(currentPlayer_19999C, 255);
    ApplyPaletteChanges_131F7B();
    SetPaletteDarkness_132C80(100);
    SetPageOff_124D41();
    DrawShipDesignScreen_6C6CD();
    ClearPaletteChanged_131922(0, 255);
    TogglePagesWithAudio_1077D(0);
    FadeIn_C5C44();
    sub_1172FC();
    enterDesignScreen_199EF2 = 0;
    ResetWindow_128BE7();
    DisableClipping_12B65C();
  }
  else
  {
    /* back from a list */
    designNameEdited_19B9BA = 0;
    LoadShipColorPalette_585E0(currentPlayer_19999C, 1);
    ResetWindow_128BE7();
    DisableClipping_12B65C();
    designSize_199854 = shipDesignState_1927A8->size;
    ClearDesignFields();
    AddDesignFields_69E62();
    byte_199EEF = 1;
    SetPageOff_124D41();
    ShowDesignCost(shipDesignState_1927A8);
    DrawShipDesignScreen_6C6CD();
    TogglePagesWithAudio_1077D(0);
  }
}

void ShipDesignScreen_6B9B2(void)
{
  type_ship_design_state *state;
  int16_t blueprint = curBlueprint_199838;
  int16_t leave = 0;   /* 99 = draw once more, then start the screen again */
  int addFields = 1;

  sub_124B65();
  mapAnimFrame_19995E = 0;
  blinkStep_19B995 = 1;
  weaponRowOffset_199EF5 = 0;
  specialRowOffset_199EF4 = 0;
  byte_19B9B9 = 0;
  byte_19B9B8 = 1;
  AssignAutoFunction_1191CA(DrawShipDesignScreen_6C6CD, 2);
  ClearDesignFields();
  SetMouseList_123E6C(unk_17CF0C, 1);
  EnterDesignScreen();
  SetMouseList_123E6C(defaultMouseList_17CF00, 1);
  state = shipDesignState_1927A8;
  sub_6F544(state->weaponTotal, state->specialTotal);
  while ( !leave )
  {
    int16_t changed = 0;
    int16_t field;
    int i;

    MarkTime_12C2A0();
    field = GetInput_1171AB(0);
    word_1999BC = GetHoverField_114177();
    if ( !designNameEdited_19B9BA && strcmp(state->name, (char *)sub_77AE6(currentPlayer_19999C, curBlueprint_199838)) )
      designNameEdited_19B9BA = 1;

    if ( field == designNameField_19985C )
      addFields = 0;
    else if ( field )
      addFields = 1;

    if ( field == designCancelField_199864 )
    {
      leave = 1;
      curBlueprint_199838 = 0;
      currentScreen_199A08 = returnScreen_199A10;
    }
    if ( field == designClearField_19984C )
    {
      ClearDesign_6B247();
      sub_6F544(state->weaponTotal, state->specialTotal);
    }
    if ( field == designAcceptField_19984E )
    {
      StoreBlueprint_6EA48(currentPlayer_19999C, blueprint);
      leave = 1;
      curBlueprint_199838 = 1;
      currentScreen_199A08 = returnScreen_199A10;
    }
    DesignComputerClick_6AD7C(field, &changed, &leave);
    DesignWeaponClick_6B0EF(field, &leave);
    DesignSpecialClick_6AF9B(field, &leave);
    DesignPictureClick_6AE96(field);

    if ( designSize_199854 != state->size )
    {
      state->size = designSize_199854;
      state->space = shipSizes_18001E[state->size].space;
      state->picture = state->size == 5 ? 43 : 8 * state->size;
      changed = 1;
    }
    if ( ChangeWeaponCount(state, field) )
      changed = 1;
    if ( changed )
      UpdateDesign_6E8DA(currentPlayer_19999C);
    if ( addFields )
    {
      ClearDesignFields();
      AddDesignFields_69E62();
    }
    for ( i = 0; i < 6; ++i )
    {
      if ( field != sizeFields_192750[i] )
        continue;
      if ( (uint8_t)sizeButtonStates_19B9AC[i] > 0xF0 )
      {
        sub_6E091(i);
      }
      else
      {
        designNameEdited_19B9BA = 0;
        GetShipName_6C897(players_197F98[currentPlayer_19999C].picture, state->size, state->picture % 8, state->name);
      }
    }
    if ( !leave || leave == 99 )
    {
      SetPageOff_124D41();
      if ( !leave )
        ShowDesignCost(state);
      DrawShipDesignScreen_6C6CD();
      TogglePagesWithAudio_1077D(0);
    }
    TrimString_13303E((int)(intptr_t)state->name);
    if ( !state->name[0] )
      strcpy(state->name, (char *)sub_77AE6(currentPlayer_19999C, blueprint));
    ReleaseTime_12C2C6(2);
  }
  sub_113F0A();
  ClearFields_11C2F0();
  byte_199F38 = 0;
  if ( currentScreen_199A08 != 3 )
    PlayRandomMapMusic_2484F();
}


//----- (0006C087) --------------------------------------------------------
void CalcDesignCosts_6C087(int16_t player)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  const type_drive_type *drive = &driveTypes_17FE70[state->drive];
  int i;

  state->shieldCost = ReduceCostByLevel_6B519(sub_6E2E8(state->shield),
                                              TechLevel_6E70A(player, shieldTypes_17F6A1[state->shield].tech));
  state->driveCost = ReduceCostByLevel_6B519(drive->cost[state->size], TechLevel_6E70A(player, drive->tech));
  state->armorCost = armorTypes_17F638[state->armor].cost * shipSizes_18001E[state->size].cost / 100;
  for ( i = 0; i < 8; ++i )
    if ( state->weapons[i] > 0 )
      state->weaponCosts[i] = GetWeaponCost_6EC74(state->weapons[i], state->weaponCounts[i], state->weaponArcs[i],
                                        state->weaponAmmo[i], state->weaponMods[i]);
  for ( i = 0; i < 8; ++i )
  {
    const type_special_device *device = &specialDevices_17EEE0[state->specials[i]];

    if ( state->specials[i] == 4 )
      state->specialCosts[i] = device->cost[state->size];
    else if ( state->specials[i] > 0 )
      state->specialCosts[i] = ReduceCostByLevel_6B519(device->cost[state->size], TechLevel_6E70A(player, device->tech));
  }
  state->computerCost = ReduceCostByLevel_6B519(GetComputerCost_6B4D7(state->computer),
                                                TechLevel_6E70A(player, computerTypes_17FDEC[state->computer].tech));
}


//----- (0006C287) --------------------------------------------------------
void CalcDesignSpaces_6C287(int16_t player)
{
  type_ship_design_state *state = shipDesignState_1927A8;
  const type_drive_type *drive = &driveTypes_17FE70[state->drive];
  int i;

  state->driveSpace = ReduceSpaceByLevel_6E60E(drive->space[state->size], TechLevel_6E70A(player, drive->tech),
                                               sub_6F11C(drive->tech));
  state->unknown41 = 0;
  for ( i = 0; i < 8; ++i )
    if ( state->weapons[i] > 0 )
      state->weaponSpaces[i] = GetWeaponSpace_6EE8E(currentPlayer_19999C, state->weapons[i], state->weaponCounts[i],
                                                      state->weaponArcs[i], state->weaponAmmo[i], state->weaponMods[i]);
  /* the player at the screen, not the one of the parameter */
  state->shieldSpace = ReduceSpaceByLevel_6E60E(sub_6E369(state->shield, state->size),
                                                TechLevel_6E70A(currentPlayer_19999C, shieldTypes_17F6A1[state->shield].tech), 0);
  for ( i = 0; i < 8; ++i )
  {
    const type_special_device *device = &specialDevices_17EEE0[state->specials[i]];

    if ( state->specials[i] == 4 )
      state->specialSpaces[i] = device->space[state->size];
    else if ( state->specials[i] > 0 )
      state->specialSpaces[i] = ReduceSpaceByLevel_6E60E(device->space[state->size], TechLevel_6E70A(player, device->tech),
                                                         sub_6F11C(device->tech));
  }
}


//----- (0006C47E) --------------------------------------------------------
static int HasSpecialDamage(int weapon)
{
  return weapon == 13 || weapon == 25 || weapon == 26 || (weapon >= 28 && weapon <= 37) || weapon == 39;
}

/* the damage of a weapon of the design (selected and row are -1) or of a weapon in the list, there the mods being
   picked count for the selected row */
void GetWeaponDamageText_6C47E(int16_t item, char *text, int16_t selected, int16_t row)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int inDesign = selected == -1 && row == -1;
  int weapon = inDesign ? state->weapons[item] : item;
  int minDamage = weaponTypes_17F803[weapon].minDamage;
  int maxDamage = weaponTypes_17F803[weapon].maxDamage;
  int more = 0;
  int half = 0;

  if ( inDesign )
  {
    more = (state->weaponMods[item] & 0x4000) != 0;
    half = !more && (state->weaponMods[item] & 4) != 0;
    more |= !half && (state->weaponMods[item] & 2) != 0;
  }
  else if ( selected == row )
  {
    more = modChosen_1991B6[14] > 0;
    half = !more && modChosen_1991B6[2] > 0;
    more |= !half && modChosen_1991B6[1] > 0;
  }
  if ( half )
  {
    minDamage = (50 * minDamage + 50) / 100;
    maxDamage = 50 * maxDamage / 100;
    if ( maxDamage < minDamage )
      maxDamage = minDamage;
  }
  else if ( more )
  {
    minDamage = 150 * minDamage / 100;
    maxDamage = 150 * maxDamage / 100;
  }
  if ( !weapon )
    strcpy(text, "0");
  else if ( HasSpecialDamage(weapon) )
    strcpy(text, GetHString_7A990(101));
  else if ( minDamage == maxDamage )
    sprintf(text, "%d", maxDamage);
  else
    sprintf(text, "%d-%d", minDamage, maxDamage);
}


//----- (0006C6CD) --------------------------------------------------------
int DrawShipDesignScreen_6C6CD(void)
{
  FlicDraw_12A478(0, 0, designBackground_1927F4);
  DrawDesignButtons_6C704();
  DrawDesignInfo_6D29C();
  HoldWeaponButtons_6AB9A();
  return PlayMusic_24677(8, -1, 1);
}


//----- (0006C704) --------------------------------------------------------
static void DrawSizeButton(int size)
{
  int16_t x, y, right, bottom;

  GetSizeButtonPlace_6C8F9(size, &x, &y, &right, &bottom);
  sub_12B726(sizeButtonsOff_18B230[size]);
  FlicDraw_12A478(x, y, sizeButtonsOff_18B230[size]);
}

/* the buttons that cannot be used */
void DrawDesignButtons_6C704(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  for ( i = 0; i < 8; ++i )
  {
    if ( state->weapons[i + (uint8_t)weaponRowOffset_199EF5] <= 0 )
      continue;
    if ( weaponMinusFields_18B200[i] == -1000 )
      FlicDraw_12A478(55, 13 * i + 169, minusButtonOff_19B99C);
    if ( weaponPlusFields_18B1E0[i] == -1000 )
      FlicDraw_12A478(19, 13 * i + 169, plusButtonOff_19B9A8);
  }
  if ( designAcceptField_19984E == -1000 )
    FlicDraw_12A478(544, 439, designAcceptButtonOff_19B9A0);
  for ( i = 0; i < 6; ++i )
    if ( refitDesign_199EF1 ? i == state->size : sizeButtonStates_19B9AC[i] != 1 )
      DrawSizeButton(i);
}


//----- (0006C897) --------------------------------------------------------
char GetShipName_6C897(int16_t a1, int16_t a2, int16_t a3, char *a4)
{
  int16_t v4; // edx
  char *v5; // esi
  char result = 0; // al

  v4 = 48 * a1 + 8 * a2;
  MarkBlock_1112EC((uint8_t*)dword_192EE8);
  v5 = (char *)LbxReloadNextRecords_126C37(aShipnameLbx, 0, (uint8_t*)dword_192EE8, (int16_t)(a3 + v4), 1u, 16);
  ReleaseBlock_1113CC((uint8_t*)dword_192EE8);
  strcpy(a4, v5);
  return result;
}


//----- (0006C8F9) --------------------------------------------------------
void GetSizeButtonPlace_6C8F9(int16_t size, int16_t *x, int16_t *y, int16_t *right, int16_t *bottom)
{
  static const int16_t tops[6] = { 54, 70, 85, 103, 118, 133 };
  static const int16_t bottoms[6] = { 69, 84, 102, 117, 132, 149 };
  int valid = size >= 0 && size < 6;

  *x = valid ? 118 : 0;
  *y = valid ? tops[size] : 0;
  *right = valid ? 227 : 0;
  *bottom = valid ? bottoms[size] : 0;
}


//----- (0006C98D) --------------------------------------------------------
static type_flic_header *LoadDesignPicture(int index)
{
  return (type_flic_header *)LbxReloadNext_126B42(off_18175C, index, mainPool_192ED4);
}

void LoadDesignScreen_6C98D(void)
{
  char lbxName[20];
  int i;

  ServiceAudioTick_FE8BE(0);
  designBackground_1927F4 = (type_flic_header *)LbxReload_126AFD(off_18175C, 0, mainPool_192ED4);
  prevPictureButton_192810 = LoadDesignPicture(1);
  nextPictureButton_1927D0 = LoadDesignPicture(2);
  designClearButton_1927E8 = LoadDesignPicture(3);
  designCancelButton_1927F0 = LoadDesignPicture(4);
  designAcceptButton_1927E4 = LoadDesignPicture(5);
  ServiceAudioTick_FE8BE(0);
  for ( i = 0; i < 6; ++i )
    sizeButtons_18B248[i] = LoadDesignPicture(6 + i);
  for ( i = 0; i < 6; ++i )
    sizeButtonsOff_18B230[i] = LoadDesignPicture(6 + i);
  designAcceptButtonOff_19B9A0 = LoadDesignPicture(12);
  ServiceAudioTick_FE8BE(0);
  plusButton_1927F8 = LoadDesignPicture(13);
  minusButton_1927EC = LoadDesignPicture(14);
  listUpButton_192800 = LoadDesignPicture(15);
  listDownButton_192760 = LoadDesignPicture(16);
  plusButtonOff_19B9A8 = LoadDesignPicture(17);
  minusButtonOff_19B99C = LoadDesignPicture(18);
  listUpButtonOff_192784 = LoadDesignPicture(19);
  listDownButtonOff_1927A4 = LoadDesignPicture(20);
  weaponScrollFrame_1927A0 = LoadDesignPicture(21);
  beamsButton_1927D4 = LoadDesignPicture(22);
  missilesButton_192808 = LoadDesignPicture(23);
  bombsButton_1927CC = LoadDesignPicture(24);
  specialsButton_1927DC = LoadDesignPicture(25);
  weaponCancelButton_192804 = LoadDesignPicture(26);
  weaponAcceptButton_1927D8 = LoadDesignPicture(27);
  ServiceAudioTick_FE8BE(0);
  weaponPopupTop_1927C4 = LoadDesignPicture(28);
  weaponPopupMiddle_19280C = LoadDesignPicture(29);
  weaponPopupBottom_1927C8 = LoadDesignPicture(30);
  weaponMarker_1927FC = LoadDesignPicture(31);
  ServiceAudioTick_FE8BE(0);
  arcFrame_1927E0 = LoadDesignPicture(32);
  for ( i = 0; i < 5; ++i )
    arcPictures_19278C[i] = LoadDesignPicture(33 + i);
  for ( i = 0; i < 5; ++i )
    arcButtons_1927B0[i] = LoadDesignPicture(38 + i);
  ServiceAudioTick_FE8BE(0);
  for ( i = 0; i < 5; ++i )
    ammoButtons_192764[i] = LoadDesignPicture(43 + i);
  modsFrame_192778 = LoadDesignPicture(48);
  for ( i = 0; i < 18; ++i )
    modButtons_18B260[i] = LoadDesignPicture(49 + i);
  ServiceAudioTick_FE8BE(0);
  listScrollFrame_192698 = LoadDesignPicture(67);
  listPopupTop_19275C = LoadDesignPicture(68);
  listPopupMiddle_192780 = LoadDesignPicture(69);
  listPopupBottom_19277C = LoadDesignPicture(70);
  listCancelButton_192788 = LoadDesignPicture(71);
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  shipDesignState_1927A8 = (type_ship_design_state *)AllocateFirstBlock_110CEE(dword_192EE8, sizeof *shipDesignState_1927A8);
  weaponList_192694 = (type_listed_weapon *)AllocateNextBlock_110D3C(dword_192EE8, 40 * sizeof *weaponList_192694);
  GetTechDescLbxName_6F23C(lbxName);
  for ( i = 0; i < 39; ++i )
  {
    specialDescriptions_19269C[i] = (int)(intptr_t)LbxReloadNextRecords_126C37(lbxName, 1, (uint8_t *)dword_192EE8, i, 1u, 100);
    ServiceAudioTick_FE8BE(0);
  }
  for ( i = 0; i < 40; ++i )
  {
    weaponDescriptions_18B130[i] = (int)(intptr_t)LbxReloadNextRecords_126C37(lbxName, 3, (uint8_t *)dword_192EE8, i, 1u, 100);
    ServiceAudioTick_FE8BE(0);
  }
}


//----- (0006D048) --------------------------------------------------------
/* how many fields after the one of the tech the player has researched */
int16_t CountKnownTechPrereqs_6D048(int16_t playerId, int16_t tech)
{
  const type_player *player = &players_197F98[playerId];
  int16_t field = techFields_17D904[techs_17E079[tech].field].next;
  int16_t count = 0;

  while ( field && field < 75 )
  {
    if ( player->researchTopics[field] != 3 )
      return count;
    ++count;
    field = techFields_17D904[field].next;
  }
  if ( field )
    count += player->hyperTechLevels[field - 75];
  return count;
}


//----- (0006D0DE) --------------------------------------------------------
int sub_6D0DE(int a1, int16_t a2)
{
  int16_t v3; // ax
  int16_t v4; // ax

  v3 = sub_6D10F(a2);
  if ( v3 == 2 )
  {
    v4 = 50;
  }
  else if ( v3 <= 2 )
  {
    v4 = 0;
  }
  else
  {
    v4 = 100;
  }
  return a1 * v4 / 100;
}


//----- (0006D10F) --------------------------------------------------------
int sub_6D10F( int8_t a1)
{
  int result; // eax

  result = (a1 & 1) != 0;
  if ( (a1 & 2) != 0 )
    ++result;
  if ( (a1 & 4) != 0 )
    ++result;
  if ( (a1 & 8) != 0 )
    ++result;
  return result;
}


//----- (0006D167) --------------------------------------------------------
char sub_6D167()
{
  char v0; // dl
  int16_t v1; // ax

  v0 = 0;
  v1 = 0;
  while ( 1 )
  {
    if ( shipDesignState_1927A8->specials[v1] > 0 )
      ++v0;
    if ( ++v1 >= 8 )
      return v0;   /* wave 181: tail loc_6D18B `mov     al, dl` */
  }
}


//----- (0006D191) --------------------------------------------------------
char sub_6D191()
{
  char v1; // dl
  int16_t i; // ax

  v1 = 0;
  for ( i = 0; i < 8; ++i )
  {
    if ( shipDesignState_1927A8->weapons[i] > 0 )
      ++v1;
  }
  return v1;
}


//----- (0006D1B4) --------------------------------------------------------
/* what a wider arc of a beam adds to the cost and the space, in percent */
static int16_t GetArcPercent(int16_t weapon, int16_t arc)
{
  if ( weaponTypes_17F803[weapon].type )
    return 0;
  return arc & 6 ? 25 : arc & 0x10 ? 50 : 0;
}

/* no caller */
int16_t GetBaseWeaponSpace_6D1B4(int16_t weapon, int16_t arc, int16_t ammo, int16_t mods)
{
  int16_t cost, space, more;

  GetMountPercents_6A636(mods, &cost, &space);
  SumModPercents_6A406(mods, &cost, &more);
  return (GetAmmoSpace_6F1CC(ammo) + weaponTypes_17F803[weapon].space) * space / 100 * (more + GetArcPercent(weapon, arc) + 100) / 100;
}


//----- (0006D29C) --------------------------------------------------------
static void SetDesignFont(int style, const char *colors)
{
  SetFontStyle_120BB5(style, colors);
  SetFontCharSpacing_120E8C(1);
}

static void PrintDesignValue(int16_t x, int16_t y, int16_t message, int value)
{
  char text[80];

  sprintf(text, GetHString_7A990(message), value);
  Print_1212B3(x, y, text);
}

static void PrintPerWeapon(int16_t x, int16_t y, int total, int count)
{
  int value = count ? total / count : 0;
  char text[16];

  sprintf(text, "%d", value > 1 ? value : 1);
  PrintCentered_1210FD(x, y, text);
}

/* the line below the weapons or the special devices: another one can be added, or why not */
static void PrintAddLine(int special, int16_t y, int count, const char *colors)
{
  int16_t message;

  if ( count >= 8 )
    return;
  if ( count < 7 )
    y += ((special ? 125 : 127) - 13 * count) / 2 - 14;
  if ( special ? CanAddSpecial_6E42E() : CanAddWeapon_6E571() )
  {
    SetFontStyle_120BB5(2, colors);
    message = 383;
  }
  else
  {
    SetFontStyle_120BB5(2, BuildColorRamp_8E5C5(2, 73, special ? 78 : 77));
    message = designFreeSpace_19B9A4 > 0 ? 24 : 26;
  }
  SetBlinkingFont_6E240(2, 2);
  PrintCentered_1210FD(310, y, GetHString_7A990(message + special));
}

static void DrawDesignComponents(const type_ship_design_state *state, const char *titleColors, const char *colors)
{
  type_ship_design design;
  int16_t beamAttack;
  int16_t beamDefense;
  int16_t missileEvasion;
  char text[80];
  int strength;

  GetScreenDesign_6A6A1(&design);
  CalcDesignCombatRatings_54D80(&design, &beamAttack, &beamDefense, &missileEvasion);

  SetDesignFont(3, titleColors);
  Print_1212B3(236, 56, TEXT32(driveTypes_17FE70[state->drive].name));
  SetDesignFont(2, colors);
  PrintDesignValue(251, 71, 382, driveTypes_17FE70[state->drive].speed);
  PrintDesignValue(251, 86, 84, CalcDesignCombatSpeed_6B7CF(state));

  SetDesignFont(3, titleColors);
  Print_1212B3(236, 107, TEXT32(armorTypes_17F638[state->armor].name));
  SetDesignFont(2, colors);
  PrintDesignValue(251, 122, 85, (int16_t)CalcDesignStructure_6B91A());
  PrintDesignValue(251, 137, 86, CalcDesignArmor_6B77B());

  SetDesignFont(3, titleColors);
  if ( word_1999BC == shieldField_19B9B4 )
    SetBlinkingFont_6E240(3, 1);
  if ( state->shield )
  {
    Print_1212B3(437, 56, TEXT32(shieldTypes_17F6A1[state->shield].name));
    SetDesignFont(2, colors);
    PrintDesignValue(453, 71, 89, CalcDesignShieldPoints_6E3D3());
    strength = GetDesignShieldStrength_6B8EF();
    sprintf(text, GetHString_7A990(90), strength, strength == 1 ? "" : "s");
    Print_1212B3(453, 85, text);
  }
  else
  {
    Print_1212B3(437, 56, GetHString_7A990(54));
    SetDesignFont(2, colors);
    Print_1212B3(453, 71, GetHString_7A990(87));
    Print_1212B3(453, 85, GetHString_7A990(88));
  }

  SetDesignFont(3, titleColors);
  if ( word_1999BC == computerField_19B9B2 )
    SetBlinkingFont_6E240(3, 1);
  Print_1212B3(437, 97, TEXT32(computerTypes_17FDEC[state->computer].name));
  SetDesignFont(2, colors);
  strength = computerTypes_17FDEC[state->computer].strength;
  if ( g_orion150 && DesignHasSpecial_6B7FF(state, 5) )   /* 1.50 06D6ED: sub_1E0AB0 */
    strength += *Hook150_Eseg(0x23E20C);
  PrintDesignValue(453, 112, 91, strength);

  SetDesignFont(3, titleColors);
  Print_1212B3(437, 125, GetHString_7A990(92));
  sprintf(text, "%s%d", beamDefense >= 0 ? "+" : "-", beamDefense);
  PrintRight_1210B7(618, 125, text);
  Print_1212B3(437, 137, GetHString_7A990(93));
  sprintf(text, "%d%%", missileEvasion);
  PrintRight_1210B7(618, 137, text);
}

static void DrawDesignWeapons(const type_ship_design_state *state, const char *titleColors, const char *colors)
{
  int16_t y = 170;
  int addLine = 0;
  int row;

  SetFontStyle_120BB5(3, titleColors);
  Print_1212B3(83, 156, GetHString_7A990(94));
  Print_1212B3(249, 156, GetHString_7A990(95));
  Print_1212B3(316, 156, GetHString_7A990(96));
  Print_1212B3(414, 156, GetHString_7A990(48));
  Print_1212B3(359, 156, GetHString_7A990(389));
  Print_1212B3(479, 156, GetHString_7A990(97));
  SetFontStyle_120BB5(2, colors);
  for ( row = 0; row < 8; ++row )
  {
    int slot = row + (uint8_t)weaponRowOffset_199EF5;
    int weapon = state->weapons[slot];
    int count = state->weaponCounts[slot];
    const char *name;
    char mods[80];
    char arc[12];
    char text[120];
    int special;

    if ( word_1999BC != row + 1000 )
      SetFontStyle_120BB5(2, colors);
    else if ( weapon > 0 )
      SetBlinkingFont_6E240(2, 2);
    else
      addLine = 1;
    if ( weapon <= 0 )
      continue;

    GetWeaponModsText_6F07F(state->weaponMods[row], mods);
    GetWeaponArcText_6EFF8(state->weaponArcs[row], arc);
    name = TEXT32(count > 1 ? weaponTypes_17F803[weapon].pluralName : weaponTypes_17F803[weapon].name);
    if ( GetWeaponType_6EFEB(weapon) == 1 )
    {
      sprintf(text, "%s (%d)", name, state->weaponAmmo[slot]);
      name = text;
    }
    Print_1212B3(85, y, name);
    PrintNumberRight_121153(49, y, count, 0);

    GetWeaponDamageText_6C47E(slot, text, -1, -1);
    special = !strcmp(text, "special");
    if ( special )
      sub_8EBBB(1);
    PrintCentered_1210FD(267, y, text);
    if ( special )
      sub_8EBBB(2);
    PrintCentered_1210FD(329, y, arc);
    PrintPerWeapon(436, y, state->weaponSpaces[slot], count);
    PrintPerWeapon(377, y, state->weaponCosts[slot], count);
    PrintCentered_1210FD(529, y, mods);
    y += 13;
  }
  if ( addLine )
    PrintAddLine(0, y, (uint8_t)designWeaponCount_199EED, colors);
}

static void DrawDesignSpecials(const type_ship_design_state *state, const char *titleColors, const char *colors)
{
  int16_t y = 320;
  int addLine = 0;
  int row;

  SetFontStyle_120BB5(3, titleColors);
  Print_1212B3(30, 306, GetHString_7A990(98));
  Print_1212B3(280, 306, GetHString_7A990(56));
  SetFontStyle_120BB5(2, colors);
  for ( row = 0; row < 8; ++row )
  {
    int device = state->specials[row + (uint8_t)specialRowOffset_199EF4];

    if ( word_1999BC == row + 2000 && device <= 0 )
      addLine = 1;
    else
      SetFontStyle_120BB5(2, colors);
    if ( device <= 0 )
      continue;
    if ( word_1999BC == row + 2000 )
      SetBlinkingFont_6E240(2, 2);
    Print_1212B3(35, y, TEXT32(specialDevices_17EEE0[device].name));
    Print_1212B3(270, y, TEXT32(specialDescriptions_19269C[device]));
    y += 13;
  }
  if ( addLine )
    PrintAddLine(1, y, (uint8_t)designSpecialCount_199EF3, colors);
}

static void DrawDesignSummary(const type_ship_design_state *state, const char *titleColors)
{
  type_flic_header *picture = (type_flic_header *)(intptr_t)sub_58697(currentPlayer_19999C, state->picture);
  char costColors[8];
  int16_t y;

  FlicDraw_12A478((54 - picture->width) / 2 + 39, (58 - picture->height) / 2 + 58, picture);
  SetFontStyle_120BB5(3, titleColors);
  Print_1212B3(25, 129, GetHString_7A990(48));
  PrintNumberRight_121153(106, 129, state->space, 0);
  CopyColorRamp_8F6F8(4, 85, 89, costColors);
  SetFontStyle_120BB5(4, costColors);
  y = (24 - GetFontHeight_122259()) / 2 + 444;
  Print_1212B3(24, y, GetHString_7A990(389));
  PrintNumberRight_121153(135, y, GetDesignCost_6B949(), 0);
  Print_1212B3(163, y, GetHString_7A990(99));
  PrintNumberRight_121153(352, y, designFreeSpace_19B9A4, 0);
}

void DrawDesignInfo_6D29C(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  char titleColors[8];
  char colors[8];

  ResetWindow_128BE7();
  DisableClipping_12B65C();
  SetFontEffectColors_120DED(0, 0);
  CopyColorRamp_8F6F8(3, 85, 91, titleColors);
  CopyColorRamp_8F6F8(2, 85, 91, colors);
  DrawDesignComponents(state, titleColors, colors);

  SetFontCharSpacing_120E8C(2);
  SetWindow_128AB6(16, 155, 626, 284);
  EnableClipping_12B634();
  DrawDesignWeapons(state, titleColors, colors);
  DisableClipping_12B65C();
  SetWindow_128AB6(17, 305, 626, 432);
  EnableClipping_12B634();
  DrawDesignSpecials(state, titleColors, colors);
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  DrawDesignSummary(state, titleColors);
}


//----- (0006E091) --------------------------------------------------------
int16_t sub_6E091( int16_t a1)
{
  int16_t v1; // bx
  int16_t v2; // dx
  char v3; // cl
  int16_t v4; // ax
  int16_t *v5; // eax
  int16_t result; // ax
  char *v7; // eax
  char v8[200]; // [esp+0h] [ebp-AEh] BYREF
  _BYTE v9[100]; // [esp+C8h] [ebp+1Ah] BYREF
  _BYTE v10[80]; // [esp+12Ch] [ebp+7Eh] BYREF

  v1 = -1;
  v2 = (uint8_t)sizeButtonStates_19B9AC[a1];
  v3 = 0;
  v10[0] = 0;
  switch ( v2 )
  {
    case 241:
      v1 = a1 - 3;
      break;
    case 242:
      v1 = a1 + 1;
      break;
    case 243:
      v1 = a1 + 7;
      break;
    case 244:
      v1 = 13;
      break;
    case 245:
      v1 = 14;
      if ( returnScreen_199A10 == 25 )
      {
        v4 = GetStarPlanet_79C54(word_199830, word_199832);
        v5 = GetPlanetName_77B28(colonies_192B18[planets_1930D4[v4].colony].planet);
        v3 = 1;
        sprintf(v10, (char *)v5);
      }
      break;
    default:
      break;
  }
  result = v1;
  if ( v1 > -1 )
  {
    CopyHString_8F6DF(v1, v8);
    if ( v3 == 1 )
    {
      sprintf(v9, v8, v10, shipSizeNameA_18003A[shipDesignState_1927A8->size]);   /* vlna 81 */
      v7 = v9;
    }
    else
    {
      v7 = v8;
    }
    return ShowMessage_77423((int)v7);
  }
  return result;
}


//----- (0006E1A0) --------------------------------------------------------
int sub_6E1A0_131( int16_t a1, int *a2)
{
  int result; // eax
  int v3; // eax

  result = (uint8_t *)&players_197F98[a1];
  if ( players_197F98[a1].traits[0] )
  {
    if ( players_197F98[a1].traits[0] != 1 )
      return result;
    v3 = *a2;
  }
  else
  {
    v3 = 2 * *a2;
  }
  result = (v3 + 2) / 3;
  *a2 = result;
  return result;
}


//----- (0006E1DC) --------------------------------------------------------
int16_t KnowsTechOfGroup_6E1DC( int16_t a1)
{
  int16_t v2; // ecx
  int16_t v3; // bx

  v2 = a1 == 2 || a1 == 5;
  v3 = 0;
  while ( 1 )
  {
    if ( players_197F98[currentPlayer_19999C].techs[v3] == 3 && sub_654DD(v3) == a1 )
      ++v2;
    if ( ++v3 >= 212 )
      return v2 > 0;   /* wave 184: 6E231 test cx, cx; setnle al */
  }
}


//----- (0006E240) --------------------------------------------------------
int16_t SetBlinkingFont_6E240( int16_t a1, int16_t a2)
{
  int16_t i; // ax
  int v5; // edx
  char v6; // cl
  int v7; // edx
  int16_t result; // ax
  _BYTE v9[8]; // [esp+0h] [ebp-Ch] BYREF
  uint8_t v10; // [esp+8h] [ebp-4h]

  GetFontCurrentColors_8F625((uint8_t *)v9);
  v10 = v9[0];
  for ( i = 1; i < 8; ++i )
  {
    v5 = mapAnimFrame_19995E + v9[i];
    if ( v10 >= v5 )
      LOBYTE(v5) = v10;
    v6 = v5;
    v7 = i;
    v9[v7] = v6;
  }
  SetFontStyle_120BB5(a1, v9);
  SetFontCharSpacing_120E8C(a2);
  mapAnimFrame_19995E += blinkStep_19B995;
  result = -blinkStep_19B995;
  if ( mapAnimFrame_19995E < 3 )
  {
    if ( mapAnimFrame_19995E > -2 )
      return result;
    mapAnimFrame_19995E = -2;
  }
  else
  {
    mapAnimFrame_19995E = 3;
  }
  blinkStep_19B995 = -blinkStep_19B995;
  return result;
}


//----- (0006E2E8) --------------------------------------------------------
int16_t sub_6E2E8( int16_t a1)
{
  int16_t result; // ax

  result = shieldTypes_17F6A1[a1].cost[shipDesignState_1927A8->size];
  if ( a1 > 0 && !result )
    return 1;
  return result;
}


//----- (0006E316) --------------------------------------------------------
int sub_6E316( int16_t a1)
{
  int16_t v1; // bx
  int16_t v2; // ax

  v1 = shieldTypes_17F6A1[a1].cost[shipDesignState_1927A8->size];
  if ( a1 > 0 && !v1 )
    v1 = 1;
  v2 = TechLevel_6E70A(currentPlayer_19999C, shieldTypes_17F6A1[a1].tech);   /* wave 182: result was dropped */
  return ReduceCostByLevel_6B519(v1, v2);
}


//----- (0006E369) --------------------------------------------------------
int16_t sub_6E369( int16_t a1, int16_t a2)
{
  int16_t result; // ax

  result = shieldTypes_17F6A1[a1].space[a2];
  if ( a1 > 0 && !result )
    return 1;
  return result;
}


//----- (0006E38E) --------------------------------------------------------
int16_t sub_6E38E( int16_t a1, int16_t a2, int16_t a3)
{
  int16_t v4; // bx
  int16_t v5; // ax

  v4 = shieldTypes_17F6A1[a1].space[a2];
  if ( a1 > 0 && !v4 )
    v4 = 1;
  v5 = TechLevel_6E70A(a3, shieldTypes_17F6A1[a1].tech);   /* wave 182: result was dropped */
  return ReduceSpaceByLevel_6E60E(v4, v5, 0);
}


//----- (0006E3D3) --------------------------------------------------------
int16_t CalcDesignShieldPoints_6E3D3(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int16_t strength = shieldTypes_17F6A1[state->shield].strength;
  int16_t points;

  if ( g_orion150 )   /* 1.50 06E3E7: sub_1E847B - word table 23CF08 by size */
    points = strength * *(uint16_t *)Hook150_Eseg(0x23CF08 + 2 * state->size);
  else
    points = 5 * strength * (state->size >= 5 ? state->size + 2 : state->size + 1);
  if ( DesignHasSpecial_6B7FF(state, 20) )   /* 1.50 06E41F: sub_1E11CB */
    points = g_orion150 ? points * (*(uint16_t *)Hook150_Eseg(0x23D100) + 100) / 100 : 3 * points / 2;
  return points;
}


//----- (0006E42E) --------------------------------------------------------
/* is there a known special device that is not in the design and fits in the free space? */
int8_t CanAddSpecial_6E42E(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int i;
  int device;

  for ( i = 0; i < 212; ++i )
  {
    if ( players_197F98[currentPlayer_19999C].techs[i] != 3 || sub_654DD(i) != 9 )
      continue;
    for ( device = 1; device < 39; ++device )
    {
      int tech = specialDevices_17EEE0[device].tech;
      int space;

      if ( tech != techs_17E079[i].number || DesignHasSpecial_6B7FF(state, device) )
        continue;
      space = ReduceSpaceByLevel_6E60E(specialDevices_17EEE0[device].space[state->size], TechLevel_6E70A(currentPlayer_19999C, tech), sub_6F11C(tech));
      if ( state->usedSpace + space <= state->space )
        return 1;
    }
  }
  return 0;
}


//----- (0006E571) --------------------------------------------------------
/* is there a known weapon that fits in the free space? */
int8_t CanAddWeapon_6E571(void)
{
  int i;

  for ( i = 0; i < 212; ++i )
    if ( players_197F98[currentPlayer_19999C].techs[i] == 3 && sub_654DD(i) == 3
      && sub_6EDC6(sub_6E69E(i, 3)) <= designFreeSpace_19B9A4 )
      return 1;
  return 0;
}


//----- (0006E60E) --------------------------------------------------------
/* newer techs of the same field make a part smaller: kind 0 fast, 1 slower, 2 not at all */
int16_t ReduceSpaceByLevel_6E60E(int16_t space, int16_t level, int8_t kind)
{
  static const int16_t shares[2][6] = { { 1000, 800, 650, 500, 350, 250 }, { 1000, 800, 700, 600, 500, 400 } };
  int share = 1000;
  int result;

  if ( kind == 0 || kind == 1 )
    share = shares[kind][level >= 0 && level < 5 ? level : 5];
  result = (space * share + 500) / 1000;
  return result ? result : space > 0;
}


//----- (0006E69E) --------------------------------------------------------
int16_t sub_6E69E( int16_t a1, int16_t a2)
{
  int16_t result; // eax
  int16_t i; // edx
  int16_t j; // edx

  result = -1;
  if ( a2 >= 3u )
  {
    if ( a2 <= 3u )
    {
      for ( i = 0; i < 40 && result == -1; ++i )
      {
        if ( a1 == weaponTypes_17F803[i].tech )
          result = i;
      }
    }
    else if ( a2 == 9 )
    {
      for ( j = 0; j < 39 && result == -1; ++j )
      {
        if ( a1 == specialDevices_17EEE0[j].tech )
          result = j;
      }
    }
  }
  return result;
}


//----- (0006E70A) --------------------------------------------------------
int16_t TechLevel_6E70A( int a1, int16_t a2)
{
  if ( a1 > -1 && a1 < numPlayers_199998 )
  {
    if ( (uint16_t)a2 >= 0xD4u )
    {
      _wcpp_1_unwind_leave(0, 2, "Bad required_tech in Tech_Level()... %d", a2);
      DebugPause_6497C();
    }
    if ( a2 )
    {
      if ( players_197F98[a1].techs[a2] != 1 )
        return CountKnownTechPrereqs_6D048(a1, a2);   /* wave 182: 0x6E76F tail call */
    }
    return 0;
  }
  return 0;   /* 0x6E714 xor eax, eax */
}


//----- (0006E777) --------------------------------------------------------
int SumDesignCost_6E777(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int cost = state->computerCost + state->driveCost + shipSizes_18001E[state->size].cost + state->shieldCost + state->armorCost;
  int i;

  for ( i = 0; i < 8; ++i )
  {
    if ( state->weapons[i] > 0 )
      cost += state->weaponCosts[i];
    if ( state->specials[i] > 0 )
      cost += state->specialCosts[i];
  }
  sub_6E1A0(currentPlayer_19999C, &cost);
  return cost;
}


//----- (0006E81F) --------------------------------------------------------
int sub_6E81F()
{
  int result; // eax

  result = shipSizes_18001E[shipDesignState_1927A8->size].space;
  if ( players_197F98[currentPlayer_19999C].techs[89] == 3 )
    return 125 * result / 100;
  return result;
}


//----- (0006E862) --------------------------------------------------------
int SumDesignSpace_6E862(void)
{
  const type_ship_design_state *state = shipDesignState_1927A8;
  int space = state->shieldSpace + state->driveSpace;
  int i;

  for ( i = 0; i < 8; ++i )
  {
    if ( state->weapons[i] > 0 )
      space += state->weaponSpaces[i];
    if ( state->specials[i] > 0 )
      space += state->specialSpaces[i];
  }
  return space;
}


//----- (0006E8DA) --------------------------------------------------------
/* counts the cost and the space of the design again */
void UpdateDesign_6E8DA(int16_t player)
{
  type_ship_design_state *state = shipDesignState_1927A8;

  DropShieldByDevice_6AD3E();
  CalcDesignCosts_6C087(player);
  CalcDesignSpaces_6C287(player);
  state->cost = SumDesignCost_6E777();
  state->usedSpace = SumDesignSpace_6E862();
  state->space = CalcSizeSpace(state->size);
  designFreeSpace_19B9A4 = state->space - state->usedSpace;
  designCost_19B998 = state->cost;
  CountDesignSpecials_6AB4E();
  CountDesignWeapons_6AB1B();
  designSpecialCount_199EF3 = state->specialTotal;
  designWeaponCount_199EED = state->weaponTotal;
  if ( state->helpChanged )
  {
    sub_6F544(state->weaponTotal, state->specialTotal);
    state->helpChanged = 0;
  }
}


//----- (0006EA48) --------------------------------------------------------
void StoreBlueprint_6EA48(int16_t player, int16_t index)
{
  type_ship_design *blueprint = &players_197F98[player].blueprints[index];
  type_ship_design_state *state = shipDesignState_1927A8;
  int i;

  TrimString_13303E((int)(intptr_t)state->name);
  if ( !state->name[0] )
    strcpy(state->name, (char *)sub_77AE6(currentPlayer_19999C, index));
  strcpy(blueprint->name, state->name);
  blueprint->size = state->size;
  blueprint->shield = state->shield;
  blueprint->drive = state->drive;
  blueprint->computer = state->computer;
  blueprint->armor = state->armor;
  memset(blueprint->specials, 0, sizeof blueprint->specials);
  for ( i = 0; i < 8; ++i )
    if ( state->specials[i] > 0 )
      SetBit_127712(blueprint->specials, state->specials[i]);
  for ( i = 0; i < 8; ++i )
  {
    type_ship_weapon *weapon = &blueprint->weapons[i];

    weapon->type = state->weapons[i];
    weapon->maxCount = state->weaponCounts[i];
    weapon->workingCount = state->weaponCounts[i];
    weapon->arc = state->weaponArcs[i];
    weapon->mods = state->weaponMods[i];
    weapon->ammo = state->weaponAmmo[i];
  }
  blueprint->picture = state->picture;
  blueprint->cost = state->cost;
  blueprint->buildDate = stardate_192FD8;
  byte_19B9B8 = 0;
  blueprint->baseCombatSpeed = CalcDesignCombatSpeed_6B7CF(state);
  blueprint->speed = GetDriveSpeed_575D6(player, state->drive);
}


//----- (0006EC74) --------------------------------------------------------
int GetWeaponCost_6EC74(int16_t weapon, int16_t number, int16_t arc, uint16_t ammo, int16_t mods)
{
  const type_weapon_type *type = &weaponTypes_17F803[weapon];
  int cost = type->cost;
  int16_t mountCost, modCost, space;

  if ( type->type == 1 )
    cost += GetAmmoSpace_6F1CC(ammo);
  GetMountPercents_6A636(mods, &mountCost, &space);
  SumModPercents_6A406(mods, &modCost, &space);
  cost = number * (cost * mountCost / 100 * (modCost + GetArcPercent(weapon, arc) + 100) / 100);
  return ReduceCostByLevel_6B519(cost, TechLevel_6E70A(currentPlayer_19999C, type->tech));
}


//----- (0006EDAE) --------------------------------------------------------
bool IsMissileWeapon_6EDAE(int16_t weapon)
{
  return weaponTypes_17F803[weapon].type == 1;
}


//----- (0006EDC6) --------------------------------------------------------
int16_t sub_6EDC6( int16_t a1)
{
  int v2; // ecx
  char v3; // bl
  int16_t v4; // ax
  int16_t v5; // esi
  char v6; // bl
  int16_t v7; // ax
  int16_t v8; // eax
  char v9; // bl
  int16_t v10; // ax

  v2 = a1;
  if ( GetWeaponType_6EFEB(a1) == 1 )
  {
    v3 = sub_6F11C(weaponTypes_17F803[v2].tech);
    v4 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[a1].tech);   /* wave 182: result was dropped */
    v5 = ReduceSpaceByLevel_6E60E(weaponTypes_17F803[v2].space, v4, v3);
    v6 = sub_6F11C(weaponTypes_17F803[v2].tech);
    v7 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[v2].tech);   /* wave 182: result was dropped */
    v8 = ReduceSpaceByLevel_6E60E(10, v7, v6);
  }
  else
  {
    v9 = sub_6F11C(weaponTypes_17F803[v2].tech);
    v10 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[a1].tech);   /* wave 182: result was dropped */
    v5 = ReduceSpaceByLevel_6E60E(weaponTypes_17F803[v2].space, v10, v9);
    v8 = 0;
  }
  return v5 + v8;
}


//----- (0006EE8E) --------------------------------------------------------
int GetWeaponSpace_6EE8E(int16_t player, int16_t weapon, int16_t number, int16_t arc, uint16_t ammo, int16_t mods)
{
  const type_weapon_type *type = &weaponTypes_17F803[weapon];
  int space = type->space;
  int16_t cost, mountSpace, modSpace;

  if ( type->type == 1 )
    space += GetAmmoSpace_6F1CC(ammo);
  GetMountPercents_6A636(mods, &cost, &mountSpace);
  SumModPercents_6A406(mods, &cost, &modSpace);
  space = space * mountSpace / 100 * (modSpace + GetArcPercent(weapon, arc) + 100) / 100;
  space = number * ReduceSpaceByLevel_6E60E(space, TechLevel_6E70A(player, type->tech), sub_6F11C(type->tech));
  return space <= 1 ? 1 : space;
}


//----- (0006EFEB) --------------------------------------------------------
int16_t GetWeaponType_6EFEB( int16_t a1)
{
  return weaponTypes_17F803[a1].type;
}


//----- (0006EFF8) --------------------------------------------------------
void GetWeaponArcText_6EFF8(int8_t arc, char *text)
{
  char arcName[8];

  *text = 0;
  if ( arc & 0xF )
  {
    LoadKenText_58F1E(arc & 1 ? 3 : arc & 2 ? 4 : arc & 4 ? 6 : 5, arcName, 6);
    strcpy(text, arcName);
  }
  else if ( arc & 0x10 )
    strcpy(text, "360");
}


//----- (0006F07F) --------------------------------------------------------
void GetWeaponModsText_6F07F(int mods, char *text)
{
  int length;
  int i;

  *text = 0;
  for ( i = 0; i < 15; ++i )
    if ( (mods >> i) & 1 )
    {
      strcat(text, TEXT32(weaponMods_17FD0B[i].shortName));
      strcat(text, ", ");
    }
  if ( !*text )
    strcpy(text, GetHString_7A990(100));
  length = strlen(text);
  if ( length > 2 && text[length - 2] == ',' )
    text[length - 2] = 0;
}


//----- (0006F11C) --------------------------------------------------------
char sub_6F11C_131( int16_t a1)
{
  int16_t v2; // cx
  char v3; // dl
  int v4; // ebx
  int16_t v5; // ax

  v2 = techs_17E079[a1].unknown12;
  v3 = 1;
  if ( v2 == 3 )
  {
    if ( a1 == weaponTypes_17F803[31].tech || a1 == weaponTypes_17F803[30].tech || a1 == weaponTypes_17F803[28].tech || a1 == weaponTypes_17F803[29].tech )
      return 2;
    v4 = (int16_t)sub_78D3E(a1);
    v5 = weaponTypes_17F803[v4].type;
    if ( v5 == 3 || v5 == 1 || !weaponTypes_17F803[v4].type )
      return 0;
  }
  else if ( v2 == 9
         && (a1 == specialDevices_17EEE0[2].tech || a1 == specialDevices_17EEE0[27].tech || a1 == specialDevices_17EEE0[11].tech || a1 == specialDevices_17EEE0[14].tech || a1 == specialDevices_17EEE0[36].tech) )
  {
    return 2;
  }
  return v3;
}


//----- (0006F1CC) --------------------------------------------------------
/* cost and space of the ammo of a missile */
int16_t GetAmmoSpace_6F1CC(int16_t ammo)
{
  switch ( ammo )
  {
    case 2:
      return 10;
    case 5:
      return 20;
    case 10:
      return 30;
    case 15:
      return 35;
    case 20:
      return 40;
    default:
      return 0;
  }
}


//----- (0006F23C) --------------------------------------------------------
void GetTechDescLbxName_6F23C(char *name)
{
  switch ( language_199CAE )
  {
    case 1:
      strcpy(name, aGertecdLbx);
      break;
    case 2:
      strcpy(name, aFretecdLbx);
      break;
    case 3:
      strcpy(name, aSpatecdLbx);
      break;
    case 4:
      strcpy(name, aItatecdLbx);
      break;
    default:
      strcpy(name, "TECHDESC.LBX");
      break;
  }
}


//----- (0006F280) --------------------------------------------------------
int sub_6F280()
{
  int16_t v0; // dx
  int16_t v1; // cx
  int16_t v2; // di
  _WORD *v3; // eax
  int16_t v4; // dx
  _WORD *v5; // eax
  int16_t v6; // bx
  _WORD *v7; // eax
  _WORD *v8; // eax
  _WORD *v9; // eax
  _WORD *v10; // eax
  _WORD *v11; // eax
  int16_t v13; // [esp+10h] [ebp-10h]
  int16_t v14; // [esp+14h] [ebp-Ch]
  int16_t v15; // [esp+18h] [ebp-8h]
  int16_t v16; // [esp+18h] [ebp-8h]
  int16_t v17; // [esp+18h] [ebp-8h]

  v0 = 15;
  if ( gameMode_199F3A == 2 )
  {
    unk_1817FE = 303;
    unk_181800 = 73;
    unk_181802 = 0;
    unk_181804 = 156;
    unk_181806 = 19;
    unk_18180A = 418;
    unk_18180C = 0;
    unk_18180E = 519;
    unk_181810 = 19;
    v0 = 17;
    unk_181808 = 302;
  }
  else if ( gameMode_199F3A == 1 )
  {
    unk_1817FE = 303;
    unk_181800 = 73;
    unk_181802 = 0;
    unk_181804 = 156;
    v0 = 16;
    unk_181806 = 19;
  }
  if ( sub_918D5(2) )
  {
    v13 = word_199BB2;
    v1 = *(_WORD *)(dword_193278 + 2);
    v14 = word_199BAE + word_199BBA - v1;
    v2 = word_199BAC + 2;
    v3 = (_WORD *)(&unk_181768 + 10 * v0);
    *v3 = 310;
    v3[1] = v2;
    v3[2] = v14 - 35;
    v3[3] = v2 + v13;
    v3[4] = v14;
    v4 = v0 + 1;
    v5 = (_WORD *)(&unk_181768 + 10 * v4);
    *v5 = 304;
    v5[1] = v2;
    v5[2] = v14;
    v5[3] = v2 + v13;
    v0 = v4 + 1;
    v5[4] = v1 + v14;
    v6 = v1;
    if ( byte_199BCC )
    {
      v7 = (_WORD *)(&unk_181768 + 10 * v0);
      *v7 = 309;
      v7[1] = v2;
      v7[2] = v14;
      v6 = 2 * v1;
      v7[3] = v2 + v13;
      ++v0;
      v7[4] = v1 + v1 + v14;
    }
    if ( byte_199BCA )
    {
      v15 = v6 + v1 + v14;
      v8 = (_WORD *)(&unk_181768 + 10 * v0);
      *v8 = 306;
      v8[1] = v2;
      v8[2] = v14;
      v6 += v1;
      v8[3] = v2 + v13;
      ++v0;
      v8[4] = v15;
    }
    if ( byte_199BC9 )
    {
      v16 = v6 + v1 + v14;
      v9 = (_WORD *)(&unk_181768 + 10 * v0);
      *v9 = 307;
      v9[1] = v2;
      v9[2] = v14;
      v6 += v1;
      v9[3] = v2 + v13;
      ++v0;
      v9[4] = v16;
    }
    if ( byte_199BCB )
    {
      v17 = v6 + v1 + v14;
      v10 = (_WORD *)(&unk_181768 + 10 * v0);
      *v10 = 308;
      v10[1] = v2;
      v10[2] = v14;
      v6 += v1;
      v10[3] = v2 + v13;
      ++v0;
      v10[4] = v17;
    }
    if ( byte_199BC8 )
    {
      v11 = (_WORD *)(&unk_181768 + 10 * v0);
      *v11 = 305;
      v11[1] = v2;
      v11[2] = v14;
      v11[3] = v2 + v13;
      ++v0;
      v11[4] = v14 + v1 + v6;
    }
  }
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8((int)&unk_181768, v0);
}


//----- (0006F52D) --------------------------------------------------------
int sub_6F52D()
{
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8((int)&unk_181862, 15);
}


//----- (0006F544) --------------------------------------------------------
void sub_6F544( int16_t a1, int16_t a2)
{
  int v2; // ebx
  int16_t v3; // ax
  int v4; // ebx
  int16_t v5; // ax

  qmemcpy(&unk_19BE34, &off_1818F8, 0x82u);
  if ( a1 > 0 )
  {
    v2 = 14 * a1 + 15;
    v3 = word_19BE78;
    v4 = word_19BE74 + v2;
    if ( word_19BE78 > v4 )
      v3 = v4;
    word_19BE74 = v3;
  }
  if ( a2 > 0 )
  {
    v5 = word_19BE82;
    if ( word_19BE82 > 14 * a2 + 15 + word_19BE7E )
      v5 = 14 * a2 + 15 + word_19BE7E;
    word_19BE7E = v5;
  }
  DeactivateHelpList_1196F7();
  SetHelpList_1196B8((int)(intptr_t)&unk_19BE34, 13);   /* wave 184: 6F5BC jmp 6FB54 */
}


//----- (0006F5C1) --------------------------------------------------------
int sub_6F5C1( int16_t a1, uint16_t a2, int16_t a3, int8_t a4)
{
  int16_t v5; // ax
  int16_t v6; // di
  int16_t v7; // bx
  int16_t v8; // ax
  int16_t v9; // bx
  int16_t v10; // ax
  int16_t v11; // bx
  int16_t v12; // ax
  int16_t v13; // bx
  int16_t v14; // ax
  int16_t v15; // ax
  int16_t v16; // bx
  int16_t v17; // bx
  int16_t v19; // [esp+38h] [ebp-Ch]

  v5 = weaponPopupMiddle_19280C->height;
  if ( a1 < 7 )
    v5 = 102;
  v6 = a3 + weaponPopupTop_1927C4->height + v5;
  memset(word_19BC14, 0, sizeof(word_19BC14));
  v7 = beamsButton_1927D4->width + a2 + 101;
  v8 = beamsButton_1927D4->height;
  word_19BC14[0] = 392;
  word_19BC14[1] = a2 + 101;
  word_19BC14[2] = v6 + 10;
  word_19BC14[3] = v7;
  word_19BC14[4] = v6 + 10 + v8;
  v9 = missilesButton_192808->width + a2 + 203;
  v10 = missilesButton_192808->height;
  word_19BC14[5] = 393;
  word_19BC14[6] = a2 + 203;
  word_19BC14[7] = v6 + 10;
  word_19BC14[8] = v9;
  word_19BC14[9] = v6 + 10 + v10;
  v11 = bombsButton_1927CC->width + a2 + 326;
  v12 = bombsButton_1927CC->height;
  word_19BC14[10] = 394;
  word_19BC14[11] = a2 + 326;
  word_19BC14[12] = v6 + 10;
  word_19BC14[13] = v11;
  word_19BC14[14] = v6 + 10 + v12;
  v13 = specialsButton_1927DC->width + a2 + 429;
  v14 = specialsButton_1927DC->height;
  word_19BC14[15] = 395;
  word_19BC14[16] = a2 + 429;
  word_19BC14[17] = v6 + 10;
  word_19BC14[18] = v13;
  word_19BC14[19] = v6 + 10 + v14;
  v15 = weaponCancelButton_192804->height;
  v16 = a2 + 538 + weaponCancelButton_192804->width;
  word_19BC14[20] = 396;
  word_19BC14[21] = a2 + 538;
  word_19BC14[22] = v6 + 82;
  word_19BC14[23] = v16;
  word_19BC14[24] = v6 + 82 + v15;
  v17 = weaponAcceptButton_1927D8->width;
  v19 = v6 + 130 + weaponAcceptButton_1927D8->height;
  word_19BC14[25] = 397;
  word_19BC14[26] = a2 + 538;
  word_19BC14[27] = v6 + 130;
  word_19BC14[28] = a2 + 538 + v17;
  word_19BC14[29] = v19;
  word_19BC14[30] = (a4 != 0) + 398;
  word_19BC14[31] = a2 + 24;
  word_19BC14[32] = v6 + 69;
  word_19BC14[34] = v6 + 170;
  word_19BC14[33] = a2 + 210;
  DeactivateHelpList_1196F7();
  return SetHelpList_1196B8((int)word_19BC14, 7);
}


//----- (0006F826) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x6F53D */
int sub_6F826(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x0997A) /* unk_18197A */;
  r2 = SetHelpList_1196B8(t1, 12);
  return r2;
}


//----- (0006F83B) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x6F53D */
int sub_6F83B(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x099F2) /* unk_1819F2 */;
  r2 = SetHelpList_1196B8(t1, 1);
  return r2;
}


//----- (0006F850) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x6F53D */
int sub_6F850(void)
{
  int t1;
  int r2;

  DeactivateHelpList_1196F7();
  t1 = (int)(intptr_t)(dseg + 0x099FC) /* unk_1819FC */;
  r2 = SetHelpList_1196B8(t1, 7);
  return r2;
}


