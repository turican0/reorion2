#include "orion_common.h"

/* lists of text groups shown in pages: technologies, turn reports, help categories (0x10A0A7 - 0x10A6BF) */

static const int16_t techRowY[17] = { 16, 29, 42, 55, 68, 81, 94, 107, 120, 133, 146, 159, 172, 185, 198, 211, 224 };
static const int16_t techFieldTop[17] = { 0, 27, 40, 53, 66, 79, 92, 105, 118, 131, 144, 157, 170, 183, 196, 209, 222 };
static const int16_t techFieldBottom[17] = { 26, 39, 52, 65, 78, 91, 104, 117, 130, 143, 156, 169, 182, 195, 208, 221, 234 };
/* the last value is the first one of the next table, the original reads it for a report of 15 lines */
static const int16_t reportRowY[16] = { 0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 9 };
static const int16_t reportFieldBottom[15] = { 9, 19, 29, 39, 49, 59, 69, 79, 89, 99, 109, 119, 129, 139, 149 };
static const int16_t categoryRowY[2] = { 0, 17 };

const type_text_list techReviewList_183E15 = {
  .x = 223, .y = 64, .width = 187, .bottom = 409,
  .rowY = techRowY, .fieldTop = techFieldTop, .fieldBottom = techFieldBottom,
  .spacing = 6, .page = 1, .titleFont = 3, .itemFont = 2, .drawItem = sub_108029, .itemIndent = 10, .lineColor = 191,
  .hoverColors = &unk_183B26, .colors = { &unk_183B1E, &unk_183B1E, &unk_183B1E, &unk_183B1E, &unk_183B3E }
};

type_text_list infoReportList_183EA3 = {
  .x = 223, .y = 96, .width = 345, .bottom = 408,
  .rowY = reportRowY, .fieldTop = reportRowY, .fieldBottom = reportFieldBottom,
  .spacing = 8, .titleFont = 4, .itemFont = 4, .drawItem = sub_108E63, .itemIndent = 13,
  .hoverColors = &unk_183B26, .colors = { &unk_183B1E, &unk_183B1E, &unk_183B1E, &unk_183B1E, &unk_183B1E }
};

type_text_list categoryList_183EE7 = {
  .x = 223, .y = 96, .width = 175, .bottom = 410,
  .rowY = categoryRowY, .fieldTop = categoryRowY, .fieldBottom = categoryRowY + 1,
  .titleFont = 3, .itemFont = 3,
  .hoverColors = &unk_183B26, .colors = { &unk_183B1E, &unk_183B1E, &unk_183B1E, &unk_183B1E, &unk_183B1E }
};

type_text_list researchList_184297 = {
  .y = 73, .width = 223, .bottom = 424,
  .rowY = word_184205, .fieldTop = word_1841F5, .fieldBottom = word_1841FD,
  .spacing = 8, .titleFont = 4, .itemFont = 3, .drawItem = sub_10DB17, .itemIndent = 10, .lineColor = 255,
  .hoverColors = &unk_1AD5AC, .colors = { &unk_1AD5C4, &unk_1AD5BC, &unk_1AD5A4, &unk_1AD5BC, &unk_1AD5B4 }
};

type_text_list turnReportList_184324 = {
  .x = 92, .y = 103, .width = 320, .bottom = 373,
  .rowY = reportRowY, .fieldTop = reportRowY, .fieldBottom = reportFieldBottom,
  .spacing = 8, .titleFont = 4, .itemFont = 4, .drawItem = sub_10FA35, .itemIndent = 13,
  .hoverColors = &aNrqqqrrsnutstt[8],
  .colors = { aNrqqqrrsnutstt, aNrqqqrrsnutstt, aNrqqqrrsnutstt, aNrqqqrrsnutstt, aNrqqqrrsnutstt }
};

/* the next group on the shown page, 0 at its end */
static type_text_group *NextOnPage(const type_text_list *list, type_text_group *group)
{
  ++group;
  return group < &list->groups[list->numGroups] && !group->startsPage ? group : 0;
}

static type_text_group *FirstOnPage(const type_text_list *list)
{
  return list->firstShown < &list->groups[list->numGroups] ? list->firstShown : 0;
}

static void DrawGroupTitle(const type_text_list *list, const type_text_group *group, const void *colors)
{
  SetFontStyle_120BB5(list->titleFont, colors);
  PrintShrinkToFit_102F10(group->x, group->y, (int)(intptr_t)group->title, list->width);
}

//----- (0010A0A7) --------------------------------------------------------
/* places the groups and divides them into pages */
void LayoutTextList_10A0A7(type_text_list *list)
{
  uint16_t y = list->y;
  int g = 0;

  list->numPages = 1;
  list->page = 1;
  list->firstShown = list->groups;
  do
  {
    type_text_group *group = &list->groups[g];
    int height = list->spacing + list->rowY[group->numItems];

    group->x = list->x;
    group->y = y;
    group->itemX = list->x + list->itemIndent;
    group->right = list->x + list->width - list->itemIndent;
    group->selected = 0;
    for ( int i = 0; i < group->numItems; ++i )
      group->itemY[i] = list->rowY[i];
    y += height;
    group->startsPage = y > list->bottom;
    if ( group->startsPage )
    {
      ++list->numPages;
      group->y = list->y;
      y = list->y + height;
    }
  }
  while ( ++g < list->numGroups );
  list->groups[0].startsPage = 1;
}

//----- (0010A188) --------------------------------------------------------
/* makes the input fields of the shown page, returns the last one */
int16_t AddTextListFields_10A188(type_text_list *list)
{
  for ( type_text_group *group = FirstOnPage(list); group; group = NextOnPage(list, group) )
  {
    for ( int i = 0; i < group->numItems; ++i )
      group->fields[i] = AddHiddenField_11438B(group->x, list->fieldTop[i] + group->y,
                                               group->right, list->fieldBottom[i] + group->y, byte_17A300, 0);
  }
  return GetFieldCount_113E65() - 1;   /* wave 183: 10A212 */
}

//----- (0010A21D) --------------------------------------------------------
/* the selected item and an arrow to it from the title */
void DrawSelectedItemWithArrow_10A21D(const type_text_list *list, const type_text_group *group)
{
  if ( !group )
    return;
  DrawSelectedItem_10A345(list, group);
  if ( list->drawItem && list->lineColor )
  {
    int16_t left = group->x + 2;
    int16_t tip = group->itemX - 2;
    int16_t itemY = group->itemY[group->selectedItem] + group->y;

    DrawLine_134D2D(left, group->itemY[0] + group->y - 3, left, itemY + 6, list->lineColor);
    DrawLine_134D2D(left, itemY + 6, tip, itemY + 6, list->lineColor);
    DrawLine_134D2D(tip - 3, itemY + 3, tip, itemY + 6, list->lineColor);
    DrawLine_134D2D(tip - 3, itemY + 9, tip, itemY + 6, list->lineColor);
  }
}

//----- (0010A345) --------------------------------------------------------
void DrawSelectedItem_10A345(const type_text_list *list, const type_text_group *group)
{
  if ( !group )
    return;
  DrawGroupTitle(list, group, list->hoverColors);
  if ( list->drawItem )
  {
    SetFontStyle_120BB5(list->itemFont, list->hoverColors);
    list->drawItem(group->itemX, group->itemY[group->selectedItem] + group->y, group->items[group->selectedItem]);
  }
}

//----- (0010A3AD) --------------------------------------------------------
void DrawTextGroup_10A3AD(const type_text_list *list, const type_text_group *group)
{
  if ( !group )
    return;
  DrawGroupTitle(list, group, list->colors[group->color]);
  if ( !list->drawItem )
    return;
  for ( int i = 0; i < group->numItems; ++i )
  {
    const void *colors = list->colors[group->itemColors[i]];

    if ( byte_183F42 == 1 && players_197F98[currentPlayer_19999C].techs[group->items[i]] != 3 )
      colors = list->colors[4];
    SetFontStyle_120BB5(list->itemFont, colors);
    list->drawItem(group->itemX, group->itemY[i] + group->y, group->items[i]);
  }
}

//----- (0010A4A7) --------------------------------------------------------
void DrawTextList_10A4A7(type_text_list *list)
{
  ShowTextListPage_10A4E2(list);
  for ( type_text_group *group = FirstOnPage(list); group; group = NextOnPage(list, group) )
    DrawTextGroup_10A3AD(list, group);
}

//----- (0010A4E2) --------------------------------------------------------
/* finds the first group of the page; a page after the last one shows the first one */
void ShowTextListPage_10A4E2(type_text_list *list)
{
  uint8_t pagesLeft = list->page ? list->page : 1;
  int g = 0;

  list->page = 1;
  while ( g < list->numGroups && pagesLeft > 1 )
  {
    ++g;
    if ( g < list->numGroups && list->groups[g].startsPage )
    {
      --pagesLeft;
      ++list->page;
    }
  }
  list->firstShown = &list->groups[g < list->numGroups ? g : 0];
}

//----- (0010A527) --------------------------------------------------------
bool ScrollListNext_10A527(type_text_list *list)
{
  if ( list->page >= list->numPages )
    return false;
  ++list->page;
  ShowTextListPage_10A4E2(list);
  return true;
}

//----- (0010A540) --------------------------------------------------------
bool ScrollListPrev_10A540(type_text_list *list)
{
  if ( list->page <= 1u )
    return false;
  --list->page;
  ShowTextListPage_10A4E2(list);
  return true;
}

//----- (0010A554) --------------------------------------------------------
/* shows the page with the group */
void ShowTextGroup_10A554(type_text_list *list, const type_text_group *group)
{
  type_text_group *first = list->groups;
  uint8_t page = 0;

  for ( int g = 0; g < list->numGroups; ++g )
  {
    if ( list->groups[g].startsPage )
    {
      first = &list->groups[g];
      ++page;
    }
    if ( &list->groups[g] == group )
    {
      list->page = page;
      list->firstShown = first;
      return;
    }
  }
}

//----- (0010A5A3) --------------------------------------------------------
/* selects the group with the id, or the first one */
type_text_group *SelectTextGroup_10A5A3(type_text_list *list, uint8_t id)
{
  type_text_group *group = list->groups;

  for ( int g = 0; g < list->numGroups; ++g )
  {
    if ( list->groups[g].id == id )
    {
      group = &list->groups[g];
      break;
    }
  }
  group->selected = 1;
  ShowTextGroup_10A554(list, group);
  return group;
}

//----- (0010A5E3) --------------------------------------------------------
/* selects the item of the shown page that has the input field */
void SelectTextListField_10A5E3(type_text_list *list, int16_t field)
{
  bool found = false;

  for ( type_text_group *group = FirstOnPage(list); group; group = NextOnPage(list, group) )
  {
    group->selected = 0;
    for ( int i = 0; !found && i < group->numItems; ++i )
    {
      if ( group->fields[i] == field )
      {
        found = true;
        group->selected = 1;
        group->selectedItem = i;
      }
    }
  }
}

//----- (0010A659) --------------------------------------------------------
/* the selected group of the shown page or 0 */
type_text_group *GetSelectedTextGroup_10A659(const type_text_list *list)
{
  type_text_group *group = FirstOnPage(list);

  while ( group && !group->selected )
    group = NextOnPage(list, group);
  return group;
}

//----- (0010A689) --------------------------------------------------------
/* only the buttons that can scroll the list are active */
void UpdateScrollButtons_10A689(const type_text_list *list, int16_t prevField, int16_t nextField)
{
  if ( list->page < list->numPages )
    sub_1173DC(nextField);
  else
    sub_117324(nextField);
  if ( list->page > 1u )
    sub_1173DC(prevField);
  else
    sub_117324(prevField);
}
