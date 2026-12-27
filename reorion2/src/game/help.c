#include <stdarg.h>
#include "orion_common.h"

/* help lists (0x6F865 - 0x6FD24): each screen sets the areas that show a help page
   after a right click; tables that depend on the state are copied first */

//----- (0006F865) --------------------------------------------------------
void SetSaveScreenHelp_6F865(void)
{
  ReplaceHelpList_6FD10(saveScreenHelp_181A42, 7);
}


//----- (0006F87A) --------------------------------------------------------
void SetSettingsScreenHelp_6F87A(void)
{
  ReplaceHelpList_6FD10(settingsHelp_181A88, 18);
}


//----- (0006F88F) --------------------------------------------------------
/* the empty places of the 4 x 5 ship boxes get their own page */
void SetFleetsScreenHelp_6F88F(int16_t shipCount)
{
  type_help_area *areas = shownFleetsHelp_19BAD4;
  int16_t count = 12;
  int16_t i;
  int16_t x;
  int16_t y;

  memcpy(shownFleetsHelp_19BAD4, fleetsHelp_181B3C, sizeof(shownFleetsHelp_19BAD4));
  if ( shipCount )
  {
    for ( i = shipCount; i < 20; ++i )
    {
      x = 64 * (i % 4);
      y = 64 * (i / 4);
      SetHelpArea(&areas[count++], 360, x + 342, y + 52, x + 406, y + 114);
    }
  }
  else
  {
    SetHelpArea(&areas[count++], 360, 344, 53, 591, 353);
  }
  ReplaceHelpList_6FD10(areas, count);
}


//----- (0006F95F) --------------------------------------------------------
/* skillCounts: the skill lines of the four leaders, the areas begin under them */
void SetColonyLeadersHelp_6F95F(const int16_t *skillCounts)
{
  int16_t i;

  memcpy(shownColonyLeadersHelp_19BA34, colonyLeadersHelp_181C7C, sizeof(shownColonyLeadersHelp_19BA34));
  for ( i = 0; i < 4; ++i )
  {
    if ( skillCounts[i] > 0 )
      shownColonyLeadersHelp_19BA34[i + 3].top += 17 * skillCounts[i] + 16;
  }
  ReplaceHelpList_6FD10(shownColonyLeadersHelp_19BA34, 16);
}


//----- (0006F9BD) --------------------------------------------------------
/* the ship officers have 5 x 3 ship boxes at the right */
void SetShipOfficersHelp_6F9BD(const int16_t *skillCounts, int16_t shipCount)
{
  type_help_area *areas = shownShipOfficersHelp_19BC90;
  int16_t count = 18;
  int16_t i;
  int16_t x;
  int16_t y;

  memcpy(shownShipOfficersHelp_19BC90, shipOfficersHelp_181D1C, sizeof(shownShipOfficersHelp_19BC90));
  for ( i = 0; i < 4; ++i )
  {
    if ( skillCounts[i] > 0 )
      areas[i + 2].top += 17 * skillCounts[i] + 16;
  }
  if ( shipCount )
  {
    for ( i = shipCount; i < 15; ++i )
    {
      x = 63 * (i % 5);
      y = 62 * (i / 5);
      SetHelpArea(&areas[count++], 333, x + 301, y + 16, x + 364, y + 78);
    }
  }
  else
  {
    SetHelpArea(&areas[count++], 333, 301, 16, 610, 198);
  }
  ReplaceHelpList_6FD10(areas, count);
}


//----- (0006FAC0) --------------------------------------------------------
void SetMainMenuHelp_6FAC0(void)
{
  ReplaceHelpList_6FD10(mainMenuHelp_181E66, 6);
}


//----- (0006FAD5) --------------------------------------------------------
void SetNetLoadGameHelp_6FAD5(void)
{
  ReplaceHelpList_6FD10(netLoadGameHelp_181EA2, 10);
}


//----- (0006FAEA) --------------------------------------------------------
/* no caller */
void sub_6FAEA(int16_t x, int16_t y)
{
  memcpy(shownHelp_19BDDA, movedHelp_181F06, sizeof(shownHelp_19BDDA));
  MoveHelpAreas_6FC7E(shownHelp_19BDDA, 9, x, y);
  ReplaceHelpList_6FD10(shownHelp_19BDDA, 9);
}


//----- (0006FB1F) --------------------------------------------------------
/* the areas of a popup of the network screens at x, y */
void SetNetPopupHelp_6FB1F(int16_t x, int16_t y)
{
  memcpy(shownNetPopupHelp_19B9BC, netPopupHelp_181F60, sizeof(shownNetPopupHelp_19B9BC));
  MoveHelpAreas_6FC7E(shownNetPopupHelp_19B9BC, 4, x, y);
  ReplaceHelpList_6FD10(shownNetPopupHelp_19B9BC, 4);
}


//----- (0006FB5E) --------------------------------------------------------
void sub_6FB5E(void)
{
  ReplaceHelpList_6FD10(helpAreas_181F88, 1);
}


//----- (0006FB73) --------------------------------------------------------
void SetAudienceRequestHelp_6FB73(int16_t x, int16_t y)
{
  memcpy(shownAudienceHelp_19BA0C, audienceHelp_181F92, sizeof(shownAudienceHelp_19BA0C));
  MoveHelpAreas_6FC7E(shownAudienceHelp_19BA0C, 4, x, y);
  ReplaceHelpList_6FD10(shownAudienceHelp_19BA0C, 4);
}


//----- (0006FB88) --------------------------------------------------------
void SetHumanPlayersHelp_6FB88(int16_t x, int16_t y)
{
  memcpy(shownHumanPlayersHelp_19B9E4, humanPlayersHelp_181FBA, sizeof(shownHumanPlayersHelp_19B9E4));
  MoveHelpAreas_6FC7E(shownHumanPlayersHelp_19B9E4, 4, x, y);
  ReplaceHelpList_6FD10(shownHumanPlayersHelp_19B9E4, 4);
}


//----- (0006FBEA) --------------------------------------------------------
_DWORD *GetHelpEntryTitle_6FBEA(char *a1, int16_t a2)
{
  _DWORD *v3; // ebx
  char v5[20]; // [esp+0h] [ebp-14h] BYREF

  GetHelpLbxName_A6547(v5);
  MarkBlock_1112EC(mainPool_192ED4);
  v3 = (_DWORD*)AllocateNextBlock_110D3C(mainPool_192ED4, 2000);
  (_DWORD*)AllocateNextBlock_110D3C(mainPool_192ED4, 1403);
  strcpy(a1, (char *)LbxReloadNextRecords_126C37(v5, 0, v3, a2, 1u, 1403) + 103);
  return ReleaseBlock_1113CC(mainPool_192ED4);
}


//----- (0006FC59) --------------------------------------------------------
void sub_6FC59(int16_t a1, int a2)
{
  char v2[20]; // [esp+0h] [ebp-14h] BYREF

  int v3; // ebx

  MarkBlock_1112EC(mainPool_192ED4);
  GetHelpLbxName_A6547(v2);
  /* wave 184: 6FC7C jmp 6FC0D - same tail as GetHelpEntryTitle_6FBEA, edx = 1388h from the GetHelpLbxName_A6547 call */
  v3 = (int)(intptr_t)AllocateNextBlock_110D3C(mainPool_192ED4, 5000);
  AllocateNextBlock_110D3C(mainPool_192ED4, 1403);
  strcpy((char *)(intptr_t)a2, (char *)LbxReloadNextRecords_126C37((int)(intptr_t)v2, 0, v3, a1, 1u, 1403) + 103);
  ReleaseBlock_1113CC(mainPool_192ED4);
}


//----- (0006FC7E) --------------------------------------------------------
void MoveHelpAreas_6FC7E(type_help_area *areas, int16_t count, int16_t dx, int16_t dy)
{
  int16_t i;

  for ( i = 0; i < count; ++i )
  {
    areas[i].left += dx;
    areas[i].top += dy;
    areas[i].right += dx;
    areas[i].bottom += dy;
  }
}


//----- (0006FCAB) --------------------------------------------------------
void SaveHelpList_6FCAB(void)
{
  savedHelpListCount_19BEB8 = helpListCount_1844DA;
  savedHelpListActive_19BEB6 = helpListActive_1844D8;
  savedHelpList_19BC8C = helpList_1B0838;
}


//----- (0006FCCE) --------------------------------------------------------
void RestoreHelpList_6FCCE(void)
{
  if ( savedHelpListActive_19BEB6 )
    SetHelpList_1196B8(savedHelpList_19BC8C, savedHelpListCount_19BEB8);
  else
    DeactivateHelpList_1196F7();
}


//----- (0006FD10) --------------------------------------------------------
void ReplaceHelpList_6FD10(const type_help_area *areas, int16_t count)
{
  DeactivateHelpList_1196F7();
  SetHelpList_1196B8(areas, count);
}


//----- (0006FD24) --------------------------------------------------------
/* the row under the ships and the five orders below it; other pictures when the
   panel shows more than 9 ships */
void GetFleetRowPictures(type_flic_header *pictures[6])
{
  bool large = word_199BB8 > 9;

  pictures[0] = large ? fleetButton_193278 : dword_1931B8;
  pictures[1] = large ? dword_1932B4 : dword_193288;
  pictures[2] = large ? dword_1932A0 : dword_1932B8;
  pictures[3] = large ? dword_1932C0 : dword_19329C;
  pictures[4] = large ? dword_193290 : dword_193280;
  pictures[5] = large ? dword_193284 : dword_1932C4;
}

/* the fields of the rows of the fleet panel at x, y */
void AddFleetRowFields_6FD24(int16_t x, int16_t y)
{
  const char shown[5] = { byte_199BCC, byte_199BCA, byte_199BC9, byte_199BCB, byte_199BC8 };
  int16_t *const fields[5] = { &word_1999CC, &word_1999CE, &word_1999DA, &word_1999D6, &word_1999D4 };
  type_flic_header *pictures[6];
  int16_t rowHeight = fleetButton_193278->height;
  int16_t i;

  GetFleetRowPictures(pictures);
  x += 2;
  y += word_199BBA - rowHeight;
  word_193024 = sub_11C3C5(x, y, (int)&unk_1792A6, &pictures[0]->width, asc_1792A4, 40);
  for ( i = 0; i < 5; ++i )
  {
    if ( shown[i] )
    {
      y += rowHeight;
      *fields[i] = sub_11C3C5(x, y, (int)&unk_1792A6, &pictures[i + 1]->width, &unk_1792A6, 40);
    }
  }
}
