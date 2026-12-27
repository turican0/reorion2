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
  int16_t y = word_19B96E + listPopupTop_19275C->height + 18;
  int i;

  for ( i = 0; i < dword_1975C4->unknown8; ++i )
  {
    if ( word_18B0E0[i] == -1 )
    {
      word_192738[i] = -1000;
      continue;
    }
    word_192738[i] = AddHiddenField_11438B(word_19B96C + 10, y, word_19B96C + 600, y + 13, &unk_1791B0, 41);
    y += 14;
  }
  *cancelField = (uint16_t)AddButtonField_1151B0(
                             word_19B974 + word_19B96C - listCancelButton_192788->width - 35,
                             word_19B97A + word_19B96E - listCancelButton_192788->height - 16,
                             (int)&unk_1791B0, listCancelButton_192788, asc_1791B1, 40);
  *popupField = AddHiddenField_11438B(word_19B96C, word_19B96E, weaponPopupTop_1927C4->width + word_19B96C,
                                      word_19B97A + word_19B96E, &unk_1791B0, 0);
  *screenField = AddHiddenField_11438B(0, 0, 639, 479, asc_1791B1, 41);
}


//----- (00064B94) --------------------------------------------------------
void sub_64B94(int a1, int a2, int a3)
{
  int v3 = 0; // eax
  int v4 = 0; // edx
  int16_t v5; // ebx
  int v6 = 0; // esi
  int v7; // edx
  int16_t v8; // edi
  int16_t v9; // ax
  int v10; // eax
  char *v11; // eax
  char *v12; // edx
  int v13; // eax
  int16_t v14; // dx
  int16_t v15; // bx
  int v16; // edi
  int16_t v17; // eax
  int v18; // edi
  int16_t v19; // dx
  int16_t v20; // bx
  int16_t v21; // ax
  int16_t v22; // ax
  int16_t v23; // dx
  int16_t v24; // cx
  int16_t v25; // dx
  int16_t v26; // bx
  int v27; // edi
  int16_t v28; // ax
  int16_t v29; // dx
  uint16_t v30; // ax
  int16_t v31; // dx
  int16_t v32; // ax
  int16_t v33; // bx
  uint16_t v34; // ax
  int16_t v35; // cx
  int16_t v36; // dx
  int16_t v37; // ax
  type_rec_1975C4 *v38; // edx
  _WORD *v39; // [esp+0h] [ebp-86h]
  _WORD *v40; // [esp+0h] [ebp-86h]
  _WORD *v41; // [esp+4h] [ebp-82h]
  uint16_t *v42; // [esp+4h] [ebp-82h]
  char v43[80]; // [esp+8h] [ebp-7Eh] BYREF
  _WORD v44[16]; // [esp+58h] [ebp-2Eh] BYREF
  int16_t v45[16]; // [esp+78h] [ebp-Eh] BYREF
  _WORD v46[16]; // [esp+98h] [ebp+12h] BYREF
  _WORD v47[5]; // [esp+B8h] [ebp+32h] - 5 words 2, 5, 10, 15, 20 (was v47[2] + v48)
  int16_t v49; // [esp+C4h] [ebp+3Eh]
  int v50; // [esp+C8h] [ebp+42h]
  int16_t v53; // [esp+D4h] [ebp+4Eh]
  int16_t v54; // [esp+D8h] [ebp+52h]
  int16_t v55; // [esp+DCh] [ebp+56h]
  int16_t v56; // [esp+E0h] [ebp+5Ah]
  int16_t v57; // [esp+E4h] [ebp+5Eh]
  int16_t v58; // [esp+E8h] [ebp+62h]
  int16_t v59; // [esp+ECh] [ebp+66h]
  uint16_t v60; // [esp+F0h] [ebp+6Ah]
  int16_t v61; // [esp+F4h] [ebp+6Eh]
  int16_t v62; // [esp+F8h] [ebp+72h]
  int16_t v63; // [esp+FCh] [ebp+76h]
  int16_t v64; // [esp+100h] [ebp+7Ah]
  int v65; // [esp+104h] [ebp+7Eh]

  v39 = a2;   /* wave 181: v39 saved by the prologue (push edx) */
  v41 = a1;   /* wave 181: v41 saved by the prologue (push eax) */
  v40 = (_WORD *)(intptr_t)a2;   /* 64B9D push edx = var_108 */
  v42 = v41;   /* 64B9C push eax = var_104 (65184 mov edx, [var_104]) */
  v47[0] = 2; v47[1] = 5; v47[2] = 10; v47[3] = 15; v47[4] = 20;
  v3 = weaponPopupMiddle_19280C->height;
  if ( dword_1975C4->unknown8 >= 7 )
    v3 = (int16_t)v3;
  else
    v3 = 102;
  word_19B964 = -1000;
  v58 = 0;
  a3 = word_19B96C;
  v65 = v3;
  v5 = a3 + 22;
  v6 = weaponPopupTop_1927C4->height;
  v3 = weaponPopupBottom_1927C8->height;
  v4 = word_19B96E;
  v56 = v3;
  v7 = v6 + v4;
  v62 = v6;
  *v41 = -1000;
  v8 = v7 + 31;
  *v39 = -1000;
  sub_654EA();
  v61 = v7 + 19;
  v57 = v5 + 576;
  v54 = v5 + 6;
  while ( 1 )
  {
    v10 = dword_1975C4->unknown8 >= 10 ? 10 : dword_1975C4->unknown8;
    v50 = v58;
    if ( v10 <= v58 )
      break;
    ++v58;
    v9 = AddHiddenField_11438B(v54, v61, v57, v8, &unk_1791B0, 41);
    v61 += 14;
    v8 += 14;
    word_192738[v50] = v9;
  }
  word_19B964 = -1000;
  if ( dword_1975C4->unknown8 <= 10 )
    word_19B968 = -1000;
  else
    word_19B968 = (uint16_t)AddButtonField_1151B0(
                                      word_19B974 + word_19B96C - 32,
                                      v6 + word_19B96E + 1,
                                      (int)&unk_1791B0,
                                      listUpButton_192800,
                                      asc_1791B3,
                                      40);
  if ( dword_1975C4->unknown8 <= 10 )
    word_19B964 = -1000;
  else
    word_19B964 = sub_115478(
                    word_19B96C + 605,
                    v6 + word_19B96E + 20,
                    0,
                    120,
                    0,
                    120,
                    9,
                    120,
                    (int)(intptr_t)dword_1975C4,
                    &unk_1791B0,
                    0);
  v11 = (char *)(v65 - 9);
  v62 += v65 - 9;
  if ( dword_1975C4->unknown8 <= 10 )
  {
    word_19B970 = -1000;
  }
  else
  {
    v11 = AddButtonField_1151B0(
            word_19B974 + word_19B96C - 32,
            v65 + v6 + word_19B96E - 14,
            (int)&unk_1791B0,
            listDownButton_192760,
            asc_1791B5,
            40);
    word_19B970 = (int16_t)v11;
  }
  LOWORD(v11) = word_19B96E;
  v12 = &v11[v6 + v65];
  word_199842 = AddHiddenField_11438B(word_19B96C + 102, (_WORD)v12 + 10, word_19B96C + 197, (_WORD)v12 + 34, aB, 41);
  v49 = (_WORD)v12 + 34;
  word_199846 = AddHiddenField_11438B(word_19B96C + 204, (_WORD)v12 + 10, word_19B96C + 319, (_WORD)v12 + 34, aM, 41);
  word_199844 = AddHiddenField_11438B(word_19B96C + 326, (_WORD)v12 + 10, word_19B96C + 422, v49, aO, 41);
  word_199840 = AddHiddenField_11438B(word_19B96C + 429, (_WORD)v12 + 10, word_19B96C + 527, v49, aS_0, 41);
  if ( word_19B972 > -1 )
  {
    v13 = 6 * word_19B972;
    v64 = 0;
    v59 = 0;
    v13 = *(_WORD *)((uint8_t*)dword_192694 + v13);
    v60 = 0;
    v55 = v13;
    do
    {
      v14 = v55;
      v15 = GetWeaponType_6EFEB(v55);
      if ( IsBeamWeapon_6EDAE(v14) )
      {
        v16 = v64;
        v17 = CalcWeaponDamage_6EE8E(currentPlayer_19999C, v14, 1, word_19B976, v47[v64], word_19B966);
        v17 = word_19B96C;
        v53 = v17 + 119;
        v17 = v60 + v65 + v6 + word_19B96E + 70 + 14;
        word_1991D4[v16] = AddHiddenField_11438B(v53, v17, word_19B96C + 204, v17 + 15, &unk_1791B0, 41);
        byte_19B980[v16] = 1;
      }
      else if ( word_19B972 <= -1 || v15 )
      {
        word_19B978 = 0;
      }
      else
      {
        v18 = v64;
        v19 = v65 + v6 + word_19B96E + 70 + 14 + v59;
        v20 = word_19B96C;
        sub_66810(v64);
        v20 += 119;
        v21 = AddHiddenField_11438B(v20, v19, v20 + 92, v19 + 13, &unk_1791B0, 41);
        word_19B978 = 0;
        byte_19B980[v18] = 1;
        word_1991DE[v18] = v21;
      }
      v59 += 16;
      ++v64;
      v60 += 15;
    }
    while ( v64 < 5 );
  }
  v22 = v65 + v6 + word_19B96E + 70;
  v23 = word_19B96C + 29 + arcFrame_1927E0->width;
  v24 = v22 + arcFrame_1927E0->height;
  word_19B97E = AddHiddenField_11438B(word_19B96C + 29, v22, v23, v24, &unk_1791B0, 41);
  memset(v45, 0, 30);
  memset(v46, 0, 30);
  memset(v44, 0, 30);
  sub_6908A((int)byte_19B985);
  v63 = 1;
  sub_6649D(v45, (int)v46, (int)v44);
  while ( 1 )
  {
    v25 = v6 + word_19B96E + v65;
    v26 = word_19B96C;
    if ( word_19B972 > -1 )
    {
      v27 = v63;
      if ( sub_6678C(v63) )
      {
        if ( sub_6825F(v27) )
        {
          v28 = v25 + v44[v27];
          v29 = v46[v27];
          v49 = v28;
          word_1991E8[v27] = AddHiddenField_11438B(v26 + v29, v28, v26 + v29 + 140, v28 + 13, &unk_1791B0, 41);
        }
      }
    }
    if ( ++v63 >= 15 )
    {
      v30 = (uint16_t)AddButtonField_1151B0(
                                word_19B96C + 537,
                                v62 + word_19B96E + 91,
                                (int)&unk_1791B0,
                                weaponCancelButton_192804,
                                asc_1791B1,
                                40);
      *v42 = v30;
      v31 = ValidateWeaponArc_691A3(v43);
      v32 = word_19B96C + 538;
      v33 = v62 + word_19B96E + 139;
      if ( v31 )
      {
        v34 = (uint16_t)AddButtonField_1151B0(v32, v33, (int)&unk_1791B0, weaponAcceptButton_1927D8, aA_0, 40);
      }
      else
      {
        v35 = v33 + weaponAcceptButton_1927D8->height;
        v36 = v32 + weaponAcceptButton_1927D8->width;
        v34 = AddHiddenField_11438B(v32, v33, v36, v35, &unk_1791B0, 41);
      }
      word_199848 = v34;
      AddHiddenField_11438B(
        word_19B96C,
        word_19B96E,
        weaponPopupTop_1927C4->width + word_19B96C,
        v56 + v65 + v6 + word_19B96E,
        &unk_1791B0,
        0);
      v37 = AddHiddenField_11438B(0, 0, 639, 479, asc_1791B1, 41);
      *v40 = v37;
      v38 = dword_1975C4;
      dword_1975C4->unknown16 = word_19B968;
      v38->unknown18 = word_19B970;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x672E8 je epilog funkce */
    }
  }
}


//----- (00065288) --------------------------------------------------------
int16_t sub_65288(_WORD *a1, _WORD *a2)
{
  int16_t v2; // di
  int16_t v3; // si
  int16_t v4; // ax
  int v5; // eax
  int16_t v6; // ax
  type_rec_1975C4 *v7; // ecx
  int16_t result; // ax
  int v10; // [esp+8h] [ebp-10h]
  int16_t i; // [esp+10h] [ebp-8h]
  int16_t v12; // [esp+14h] [ebp-4h]

  v2 = 0;
  v3 = 0;
  v12 = 0;
  for ( i = 0; ; i += 16 )
  {
    v5 = dword_1975C4->unknown8 >= 10 ? 10 : dword_1975C4->unknown8;
    v10 = v12;
    if ( v5 <= v12 )
      break;
    v4 = AddHiddenField_11438B(
           word_19B96C + 25,
           i + word_19B96E + 89,
           word_19B96C + 584,
           i + word_19B96E + 89 + 16,
           &unk_1791B0,
           41);
    ++v12;
    word_192738[v10] = v4;
  }
  word_19B964 = -1000;
  if ( dword_1975C4->unknown8 <= 10 )
  {
    word_19B964 = -1000;
  }
  else
  {
    v2 = word_19B96C + 602;
    v3 = word_19B96E + 93;
    word_19B964 = sub_115478(word_19B96C + 602, word_19B96E + 93, 0, 140, 0, 140, 9, 140, (int)(intptr_t)dword_1975C4, &unk_1791B0, 0);
  }
  if ( dword_1975C4->unknown8 <= 10 || v2 <= 0 || v3 <= 0 )
  {
    word_199862 = -1000;
    word_199850 = -1000;
    word_19B964 = -1000;
  }
  else
  {
    word_199862 = (uint16_t)AddButtonField_1151B0(
                                      v2,
                                      v3 - listUpButton_192800->height - 3,
                                      (int)&unk_1791B0,
                                      listUpButton_192800,
                                      asc_1791B3,
                                      40);
    word_199850 = (uint16_t)AddButtonField_1151B0(
                                      v2,
                                      v3 + listScrollFrame_192698->height + 3,
                                      (int)&unk_1791B0,
                                      listDownButton_192760,
                                      asc_1791B5,
                                      40);
  }
  *a1 = (uint16_t)AddButtonField_1151B0(
                            word_19B974 + word_19B96C - listCancelButton_192788->width - 35,
                            word_19B97A + word_19B96E - listCancelButton_192788->height - 16,
                            (int)&unk_1791B0,
                            listCancelButton_192788,
                            asc_1791B1,
                            40);
  AddHiddenField_11438B(word_19B96C, word_19B96E, word_19B974 + word_19B96C, word_19B97A + word_19B96E, &unk_1791B0, 0);
  v6 = AddHiddenField_11438B(0, 0, 639, 479, &unk_1791B0, 41);
  v7 = dword_1975C4;
  *a2 = v6;
  v7->unknown16 = word_199862;
  result = word_199850;
  v7->unknown18 = word_199850;
  return result;
}


//----- (000654DD) --------------------------------------------------------
int16_t sub_654DD( int16_t a1)
{
  return techs_17E079[a1].unknown12;
}


//----- (000654EA) --------------------------------------------------------
int sub_654EA()
{
  int16_t v0; // eax
  int v1; // edx
  int16_t v2; // edx
  int v3; // eax
  int result; // eax
  int v5; // edx

  v0 = 0;
  do
  {
    v1 = v0++;
    word_192738[v1] = -1000;
  }
  while ( v0 < 10 );
  v2 = 0;
  do
  {
    v3 = v2++;
    word_1991DE[v3] = -1000;
    word_1991D4[v3] = -1000;
  }
  while ( v2 < 5 );
  result = 0;
  do
  {
    v5 = (int16_t)result++;
    word_1991E8[v5] = -1000;
  }
  while ( (int16_t)result < 15 );
  return result;
}


//----- (00065539) --------------------------------------------------------
void sub_65539(int a2)
{
  int v3; // eax

  SetPageOff_124D41();
  v3 = DrawShipDesignScreen_6C6CD();
  TogglePagesWithAudio_1077D(v3);
  CopyOffToBack_124DEC();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  SetPageOff_124D41();
  ShadeRectClipped_90006(0, 0, a2, 0);   /* wave 184: 6557A - ebx = a2; ecx comes from the (unknown) caller */
  CopyOffToBack_124DEC();
}


//----- (0006558C) --------------------------------------------------------
char sub_6558C( int16_t a1, int16_t a2, int16_t a3, int16_t a4)
{
  int16_t v5; // ax
  char v6; // bl
  int v7; // esi
  int16_t v8; // dx
  char result; // al
  int16_t i; // si
  char *v12; // esi
  char v14[1332]; // [esp+0h] [ebp-5A4h] BYREF
  char v15[100]; // [esp+534h] [ebp-70h] BYREF
  int v16; // [esp+598h] [ebp-Ch]
  int16_t v17; // [esp+59Ch] [ebp-8h]
  int16_t v18; // [esp+5A0h] [ebp-4h]

  v18 = a3;
  v17 = a4;
  v5 = -1;
  v6 = 0;
  v7 = -a2;
  v8 = -1;
  if ( a1 == v7 )
  {
    if ( (uint16_t)designPopup_199860 >= 2u )
    {
      if ( (uint16_t)designPopup_199860 <= 2u )
      {
        v5 = 683;
      }
      else if ( designPopup_199860 == 8 )
      {
        v5 = 686;
      }
    }
  }
  else if ( a1 == -v18 )
  {
    if ( (uint16_t)designPopup_199860 >= 2u )
    {
      if ( (uint16_t)designPopup_199860 <= 2u )
      {
        v5 = 682;
      }
      else if ( designPopup_199860 == 8 )
      {
        v5 = 685;
      }
    }
  }
  else if ( a1 == -v17 && (uint16_t)designPopup_199860 >= 2u )
  {
    if ( (uint16_t)designPopup_199860 <= 2u )
    {
      v5 = 681;
    }
    else if ( designPopup_199860 == 8 )
    {
      v5 = 684;
    }
  }
  if ( v5 != -1 )
    return ShowHelpPage_A59A1(v5);   /* 6563F cwde */
  for ( i = 0; ; ++i )
  {
    result = (int)(intptr_t)dword_1975C4;
    if ( i >= dword_1975C4->unknown8 || v6 )
      break;
    v16 = -word_192738[i];
    if ( a1 == v16 && word_18B0E0[i] != -1 )
    {
      v6 = 1;
      v8 = word_18B0E0[i];
    }
  }
  if ( v6 && !v8 )
  {
    if ( designPopup_199860 == 2 )   /* 6569A: dx = 0 unless the mode picks a page */
      v8 = 692;
    else if ( designPopup_199860 == 8 )
      v8 = 693;
    return ShowHelpPage_A59A1(v8);
  }
  if ( v6 && v8 > 0 )
  {
    result = designPopup_199860;
    v14[0] = 0;
    if ( (uint16_t)designPopup_199860 < 2u )
      goto LABEL_42;
    if ( (uint16_t)designPopup_199860 <= 2u )
    {
      GetHelpEntryTitle_6FBEA(v14, shieldTypes_17F6A1[v8].tech);
      v12 = (char *)(intptr_t)shieldTypes_17F6A1[v8].name;
    }
    else
    {
      if ( designPopup_199860 != 8 )
      {
LABEL_42:
        if ( v14[0] )
          return ShowTitledMessage_A5EB2((int)v15, (int)v14);
        return result;
      }
      GetHelpEntryTitle_6FBEA(v14, computerTypes_17FDEC[v8].tech);
      v12 = (char *)(intptr_t)computerTypes_17FDEC[v8].name;
    }
    strcpy(v15, v12);
    goto LABEL_42;
  }
  return result;
}


//----- (00065758) --------------------------------------------------------
void sub_65758()
{
  int16_t v0; // di
  int16_t v1; // si
  int16_t v2; // si

  v0 = word_19B96C;
  v1 = word_19B96E;
  if ( (uint16_t)designPopup_199860 >= 2u && ((uint16_t)designPopup_199860 <= 2u || designPopup_199860 == 8) )
    FlicDraw_12A478(word_19B96C, word_19B96E, listPopupTop_19275C);
  v2 = listPopupTop_19275C->height + v1;
  SetWindow_128AB6(v0, v2, v0 + word_19B974, (int16_t)(v2 + word_19B96A));
  EnableClipping_12B634();
  FlicDraw_12A478(v0, v2, listPopupMiddle_192780);
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  FlicDraw_12A478(v0, word_19B96A + v2, listPopupBottom_19277C);
  if ( (uint16_t)designPopup_199860 >= 2u )
  {
    if ( (uint16_t)designPopup_199860 <= 2u )
    {
      DesignShieldPopup_67312(word_19B96C, word_19B96E);   /* 65812 */
    }
    else if ( designPopup_199860 == 8 )
    {
      DesignComputerPopup_668FD(word_19B96C, word_19B96E);   /* 65827 */
    }
  }
  PlayMusic_24677(8, -1, 1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x66268 je epilog funkce */
}


//----- (00065853) --------------------------------------------------------
void sub_65853()
{
  int16_t v0; // cx
  int16_t v1; // si
  int16_t v2; // di
  int16_t v3; // si

  v0 = word_19B96C;
  v1 = word_19B96E;
  v2 = word_19B96C;
  FlicDraw_12A478(word_19B96C, word_19B96E, listPopupTop_19275C);
  v3 = listPopupTop_19275C->height + v1;
  SetWindow_128AB6(v2, v3, word_19B974 + v0, (int16_t)(v3 + word_19B96A));
  EnableClipping_12B634();
  FlicDraw_12A478(v2, v3, listPopupMiddle_192780);
  DisableClipping_12B65C();
  ResetWindow_128BE7();
  FlicDraw_12A478(v2, word_19B96A + v3, listPopupBottom_19277C);
  DesignSpecialPopup_6767F(word_19B96C, word_19B96E);   /* 658DE */
  if ( dword_1975C4->unknown8 > 10 && word_19B964 != -1000 )
    UpdateScrollBar_A0226((int16_t *)dword_1975C4, (void (*)(_DWORD))sub_65923);
  PlayMusic_24677(8, -1, 1);   /* wave 184: 6583A */
}


//----- (00065923) --------------------------------------------------------
void sub_65923(int a1)
{
  int v1; // eax
  int16_t v1_w; // low word of v1
  int16_t v2; // di
  int16_t v3; // edx
  int16_t v4; // si
  int16_t v5; // di
  int16_t v6; // [esp+0h] [ebp-1Ch] BYREF
  int16_t v7; // [esp+4h] [ebp-18h]
  int16_t v8; // [esp+8h] [ebp-14h]
  uint8_t v9; // [esp+Ch] [ebp-10h]
  int16_t v10; // [esp+10h] [ebp-Ch]
  int16_t v11; // [esp+14h] [ebp-8h]
  int16_t v12; // [esp+18h] [ebp-4h]

  a1 = word_19B96C;
  v1 = a1 + 596;
  v11 = v1;
  v1 = word_19B96E;
  v1 += 92;
  v12 = v1;
  v1_w = word_19B96E;
  v2 = word_19B96C;
  v7 = v1_w + 93;
  GetMouseButtons_124075();
  sub_113F8C();
  SaveWindowAndClipping_8FD71(&v6);
  SetWindow_128AB6(v11, v12, listScrollFrame_192698->width + v11, (int16_t)(listScrollFrame_192698->height + v12));
  EnableClipping_12B634();
  v3 = dword_1975C4->unknown14 - (dword_1975C4->unknown0 + dword_1975C4->unknown6 / 2);
  v9 = 91;
  v4 = 0;
  v8 = v3 + v7;
  v5 = v2 + 602;
  v10 = v3 + v7 + 1;
  while ( 1 )
  {
    DrawLine_134D2D(v5, v10, v5, dword_1975C4->unknown6 + v8, v9);
    if ( !(v4 % 2) )
      --v9;
    ++v4;
    ++v5;
    if ( v4 >= 9 )
    {
      FlicDraw_12A478(v11, v12, listScrollFrame_192698);
      RestoreWindowAndClipping_8FD56(v6);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x66268 je epilog funkce */
    }
  }
}


//----- (00065A2B) --------------------------------------------------------
void sub_65A2B(int16_t a1, int16_t a2)
{
  int16_t v3; // di
  _BYTE v4[8]; // [esp+0h] [ebp-18h] BYREF
  int16_t v5; // [esp+8h] [ebp-10h]
  int16_t v6; // [esp+Ch] [ebp-Ch]
  int16_t v7; // [esp+10h] [ebp-8h]
  int16_t v8; // [esp+14h] [ebp-4h]

  memset(v4, 0, 5);
  if ( ((word_19B976 >> 1) & 1) != 0 )
  {
    v4[1] = 1;
  }
  else if ( ((word_19B976 >> 2) & 1) != 0 )
  {
    v4[2] = 1;
  }
  else if ( ((word_19B976 >> 3) & 1) != 0 )
  {
    v4[3] = 1;
  }
  else if ( ((word_19B976 >> 4) & 1) != 0 )
  {
    v4[4] = 1;
  }
  else
  {
    v4[0] = 1;
  }
  FlicDraw_12A478(a1 + 29, a2 + 70, arcFrame_1927E0);
  v7 = a1 + 33;
  v3 = 0;
  v8 = a2 + 73;
  v6 = a1 + 119;
  v5 = a2 + 84;
  while ( 1 )
  {
    FlicSetFrame_12B753(arcButtons_1927B0[v3], v4[v3]);
    FlicDraw_12A478(v6, v5, arcButtons_1927B0[v3]);
    if ( v4[v3] == 1 )
      FlicDraw_12A478(v7, v8, arcPictures_19278C[v3]);
    ++v3;
    v5 += 16;
    if ( v3 >= 5 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x654D7 je epilog funkce */
  }
}


//----- (00065B25) --------------------------------------------------------
void sub_65B25( int16_t a1, int16_t a2)
{
  int16_t v4; // cx
  int v5; // edx
  _WORD v6[16]; // [esp+0h] [ebp-60h] BYREF
  _WORD v7[16]; // [esp+20h] [ebp-40h] BYREF
  int16_t v8[16]; // [esp+40h] [ebp-20h] BYREF

  memset(v8, 0, 30);
  memset(v6, 0, 30);
  memset(v7, 0, 30);
  FlicDraw_12A478(a1 + 224, a2 + 70, modsFrame_192778);
  v4 = 1;
  sub_6649D(v8, (int)v6, (int)v7);
  while ( 1 )
  {
    if ( word_19B972 > -1 && sub_6678C(v4) && sub_6825F(v4) )
    {
      if ( word_1991B6[v4] == 1 )
        v5 = 2;
      else
        v5 = byte_19B985[v4] == 1;
      FlicSetFrame_12B753(modButtons_18B260[v8[v4]], v5);
      FlicDraw_12A478(a1 + v6[v4], a2 + v7[v4], modButtons_18B260[v8[v4]]);
    }
    if ( ++v4 >= 15 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x654D7 je epilog funkce */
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

    if ( i == word_19B978 )
      FlicSetFrame_12B753(button, 2);
    else if ( byte_19B980[i] )
      FlicSetFrame_12B753(button, 1);
    else
      sub_12B726(button);
    FlicDraw_12A478(x + 127, y + 88 + 15 * i, button);
  }
}


//----- (00065CFA) --------------------------------------------------------
void DrawChooseWeaponArc_65CFA()
{
  int16_t v0; // di
  int16_t v1; // si
  int16_t v2; // ax
  int16_t v3; // cx
  int16_t v4; // cx
  int v5; // [esp+0h] [ebp-8h]
  int16_t v6; // [esp+4h] [ebp-4h]

  if ( dword_1975C4->unknown8 >= 7 )
    v0 = weaponPopupMiddle_19280C->height;
  else
    v0 = 102;
  v1 = weaponPopupTop_1927C4->height;
  FlicDraw_12A478(word_19B96C, word_19B96E, weaponPopupTop_1927C4);
  v6 = v1 + word_19B96E;
  v5 = (int16_t)(v0 + v1 + word_19B96E);
  SetWindow_128AB6(word_19B96C, v1 + word_19B96E, 639, v5);
  EnableClipping_12B634();
  FlicDraw_12A478(word_19B96C, v1 + word_19B96E, weaponPopupMiddle_19280C);
  SetWindow_128AB6(word_19B96C, v6, 598, v5);
  EnableClipping_12B634();
  DesignWeaponPopup_66CEC(word_19B96C + 22, v1 + word_19B96E);   /* 65DAA */
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  if ( word_19B964 != -1000 )
    UpdateScrollBar_A0226((int16_t *)dword_1975C4, (void (*)(_DWORD))sub_65F33);
  FlicDraw_12A478(word_19B96C, v0 + v1 + word_19B96E, weaponPopupBottom_1927C8);
  if ( word_19B972 > -1 && (v2 = sub_69529(word_19B972), IsBeamWeapon_6EDAE(v2)) )
    DrawAmmoButtons_65C32(word_19B96C, v0 + v1 + word_19B96E);
  else
    sub_65A2B(word_19B96C, v0 + v1 + word_19B96E);
  sub_65B25(word_19B96C, v0 + v1 + word_19B96E);
  v3 = word_19B96E + v1;
  FlicSetFrame_12B753(beamsButton_1927D4, (uint8_t)byte_181750);
  v4 = v0 + v3 + 10;
  FlicDraw_12A478(word_19B96C + 102, v4, beamsButton_1927D4);
  FlicSetFrame_12B753(missilesButton_192808, (uint8_t)byte_181751);
  FlicDraw_12A478(word_19B96C + 204, v4, missilesButton_192808);
  FlicSetFrame_12B753(bombsButton_1927CC, (uint8_t)byte_181752);
  FlicDraw_12A478(word_19B96C + 326, v4, bombsButton_1927CC);
  FlicSetFrame_12B753(specialsButton_1927DC, (uint8_t)byte_181753);
  FlicDraw_12A478(word_19B96C + 429, v4, specialsButton_1927DC);
  PlayMusic_24677(8, -1, 1);   /* wave 184: 65F2E jmp 6583A */
}


//----- (00065F33) --------------------------------------------------------
void sub_65F33()
{
  int16_t v0 = 0; // eax
  int16_t v1; // di
  int16_t v2; // dx
  int16_t v3; // di
  int16_t v4; // si
  int16_t v5; // [esp+4h] [ebp-18h]
  int16_t v6; // [esp+8h] [ebp-14h]
  int16_t v7; // [esp+Ch] [ebp-10h]
  int16_t v8; // [esp+10h] [ebp-Ch]
  int16_t v9; // [esp+14h] [ebp-8h]
  int16_t v10; // [esp+18h] [ebp-4h] BYREF

  v0 = word_19B96E + weaponPopupTop_1927C4->height;
  v1 = word_19B96C;
  v8 = v0 + 19;
  v5 = v0 + 20;
  v2 = word_19B96C;
  sub_113F8C();
  GetMouseButtons_124075();
  SaveWindowAndClipping_8FD71(&v10);
  v7 = v2 + 605;
  v3 = v1 + 599;
  SetWindow_128AB6(v3, v8, v3 + weaponScrollFrame_1927A0->width, (int16_t)(weaponScrollFrame_1927A0->height + v8 - 2));
  EnableClipping_12B634();
  v9 = 91;
  v6 = dword_1975C4->unknown14 - (dword_1975C4->unknown0 + dword_1975C4->unknown6 / 2) + v5;
  v4 = 0;
  while ( 1 )
  {
    DrawLine_134D2D(v7, v6 + 1, v7, dword_1975C4->unknown6 + v6, v9);
    if ( !(v4 % 2) )
      --v9;
    ++v4;
    ++v7;
    if ( v4 >= 9 )
    {
      FlicDraw_12A478(v3, v8, weaponScrollFrame_1927A0);
      RestoreWindowAndClipping_8FD56(v10);   /* wave 184: 66035 movsx eax, [var_4]; jmp 65A21 */
      return;
    }
  }
}


//----- (0006603E) --------------------------------------------------------
void sub_6603E(void)
{
  int16_t v1; // si
  int v2; // ecx
  int v3; // eax
  int16_t *v4; // ebx
  int16_t v5; // edx
  int i; // eax
  int16_t i_w; // low word of i
  int16_t v7; // edi
  int v8; // eax
  int16_t v9; // dx
  int16_t v10; // [esp+8h] [ebp-18h] BYREF
  int16_t v11; // [esp+Ch] [ebp-14h] BYREF
  int16_t *v12; // [esp+10h] [ebp-10h]
  int16_t v13; // [esp+14h] [ebp-Ch] BYREF
  char v14; // [esp+18h] [ebp-8h]
  char v15; // [esp+1Ch] [ebp-4h]

  byte_19B995 = 1;
  v1 = 0;
  mapAnimFrame_19995E = 0;
  MarkBlock_1112EC((uint8_t*)dword_192EE8);
  v2 = 479;
  dword_1975C4 = (type_rec_1975C4 *)AllocateNextBlock_110D3C(dword_192EE8, 29);
  memset((int)(intptr_t)dword_1975C4, 0, 29);
  SetPageOff_124D41();
  v3 = DrawShipDesignScreen_6C6CD();
  TogglePagesWithAudio_1077D(v3);
  CopyOffToBack_124DEC();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  SetPageOff_124D41();
  ShadeRectClipped_90006(0, 0, 639, 479);
  CopyOffToBack_124DEC();
  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  v4 = &v11;
  AssignAutoFunction_1191CA(sub_65758, 1);
  sub_6626E();
  PlaceComponentPopup_663B8();
  v5 = (int)&v10;
  v15 = 1;
  AddComponentListFields_64A02(&v13, &v10, &v11);
  v14 = 1;
  if ( designSlot_199856 == -1 )
  {
    popupChoice_19985E = 0;
    word_19B972 = 0;
    v7 = 0;
  }
  else
  {
    i_w = popupChoice_19985E;
    word_19B972 = popupChoice_19985E;
    v7 = i_w;
  }
  while ( 1 )
  {
    if ( v1 )
    {
      if ( (v7 & 0x8000u) == 0 && (uint16_t)designPopup_199860 >= 2u )
      {
        if ( (uint16_t)designPopup_199860 <= 2u )
        {
          v5 = v7;
          v5 = word_18B0E0[v7];
          shipDesignState_1927A8->shield = v5;
        }
        else if ( designPopup_199860 == 8 )
        {
          v5 = (int)(intptr_t)shipDesignState_1927A8;
          shipDesignState_1927A8->computer = word_18B0E0[v7];
        }
      }
      ReleaseBlock_1113CC((uint8_t*)dword_192EE8);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x68D37 je epilog funkce */
    }
    v8 = GetInput_1171AB(v2);
    v9 = v8;
    v12 = (int16_t *)v8;
    word_19B97C = (uint16_t)GetHoverField_114177();
    if ( v9 < 0 )
    {
      v2 = v11;
      sub_6558C(v9, v13, v10, v11);
    }
    if ( (int16_t)v12 == v13 )
      break;
    if ( (int16_t)v12 == v10 )
      goto LABEL_10;
LABEL_11:
    v4 = v12;
    for ( i = 0; ; ++i )
    {
      v5 = (int)(intptr_t)dword_1975C4;
      if ( (int16_t)i >= dword_1975C4->unknown8 || v1 )
        break;
      if ( (int16_t)v12 == word_192738[(int16_t)i] )
      {
        v1 = 1;
        v7 = i;
      }
    }
    if ( !v1 && !v15 && v14 || word_19994C )
    {
      i = (int)sub_67E50();
      v14 = 0;
      word_19994C = 0;
    }
    if ( !v1 )
    {
      SetPageOff_124D41();
      sub_65758();
      if ( v15 )
        v15 = 0;
      else
        i = TogglePagesWithAudio_1077D(i);
    }
  }
  v7 = -1;
LABEL_10:
  v1 = 1;
  goto LABEL_11;
}


//----- (0006626E) --------------------------------------------------------
int16_t sub_6626E()
{
  int16_t result; // ax
  type_ship_design_state *v1; // edx
  type_ship_design_state *v2; // edx

  dword_1975C4->unknown8 = 1;
  memset(word_18B0E0, 0, sizeof(word_18B0E0));
  memset(shipDesignState_1927A8->listAvailable, 0, sizeof shipDesignState_1927A8->listAvailable);
  result = designPopup_199860;
  if ( (uint16_t)designPopup_199860 >= 2u )
  {
    if ( (uint16_t)designPopup_199860 <= 2u )
    {
      dword_1975C4->unknown8 = 6;
      for ( result = 0; result < dword_1975C4->unknown8; ++result )
      {
        if ( result
          && players_197F98[currentPlayer_19999C].techs[shieldTypes_17F6A1[result].tech] != 3 )
        {
          word_18B0E0[result] = -1;
        }
        else
        {
          v1 = shipDesignState_1927A8;
          word_18B0E0[result] = result;
          v1->listAvailable[result] = 1;
        }
      }
    }
    else if ( designPopup_199860 == 8 )
    {
      dword_1975C4->unknown8 = 6;
      for ( result = 0; result < dword_1975C4->unknown8; ++result )
      {
        if ( result && players_197F98[currentPlayer_19999C].techs[computerTypes_17FDEC[result].tech] != 3 )
        {
          word_18B0E0[result] = -1;
        }
        else
        {
          v2 = shipDesignState_1927A8;
          word_18B0E0[result] = result;
          v2->listAvailable[result] = 1;
        }
      }
    }
  }
  return result;
}


//----- (000663B8) --------------------------------------------------------
void PlaceComponentPopup_663B8(void)
{
  int rows = dword_1975C4->unknown8 <= 10 ? dword_1975C4->unknown8 : 10;

  word_19B96A = listCancelButton_192788->height + 16 * rows;
  word_19B974 = listPopupTop_19275C->width;
  word_19B97A = listPopupBottom_19277C->height + listPopupTop_19275C->height + word_19B96A;
  word_19B96C = (640 - word_19B974) / 2;
  word_19B96E = (440 - word_19B97A) / 2;
}


//----- (0006649D) --------------------------------------------------------
char sub_6649D(int16_t *a1, int a2, int a3)
{
  int16_t v3; // cx
  int16_t i; // si
  int16_t v5; // bx
  int16_t v6; // ax
  int16_t v7; // ax
  int16_t *v10; // [esp+8h] [ebp-18h]
  int16_t v11; // [esp+14h] [ebp-Ch]
  int16_t v12; // [esp+18h] [ebp-8h]
  int16_t v13; // [esp+1Ch] [ebp-4h]

  v10 = a1;
  v13 = 11;
  v12 = 11;
  LOBYTE(a1) = word_19B972;
  v11 = 0;
  if ( word_19B972 > -1 )
  {
    v3 = 1;
    for ( i = 0; ; ++i )
    {
      v5 = -1;
      LOBYTE(a1) = sub_6825F(v3);
      if ( (_BYTE)a1 )
        break;
LABEL_37:
      if ( ++v3 >= 15 )
        return (char)a1;
    }
    v6 = GetWeaponType_6EFEB(dword_192694[word_19B972].unknown0);
    if ( (uint16_t)v6 <= 2u )
    {
      switch ( i )
      {
        case 0:
          v5 = 0;
          break;
        case 1:
          v5 = 1;
          break;
        case 2:
          v5 = 2;
          break;
        case 3:
          v5 = 3;
          break;
        case 4:
          if ( v6 )
            v5 = 13;
          else
            v5 = 4;
          break;
        case 5:
          v5 = 5;
          break;
        case 6:
          v5 = 6;
          break;
        case 7:
          if ( v6 )
            v5 = 14;
          else
            v5 = 7;
          break;
        case 8:
          v5 = 8;
          break;
        case 9:
          if ( v6 == 1 )
            v5 = 12;
          else
            v5 = 16;
          break;
        case 10:
          v5 = 9;
          break;
        case 11:
          v5 = 10;
          break;
        case 12:
          if ( v6 == 1 )
            v5 = 11;
          else
            v5 = 15;
          break;
        case 13:
          v5 = 17;
          break;
        default:
          break;
      }
    }
    if ( !v6 )
      goto LABEL_31;
    if ( (uint16_t)v6 <= 1u )
    {
      v13 = 21;
      v12 = 21;
      goto LABEL_33;
    }
    if ( (uint16_t)v6 <= 3u )
    {
LABEL_31:
      v13 = 17;
      v12 = 17;
    }
LABEL_33:
    if ( v11 % 2 )
    {
      *(_WORD *)(a2 + 2 * v3) = 386;
      v7 = v12;
    }
    else
    {
      *(_WORD *)(a2 + 2 * v3) = 233;
      v7 = v13;
    }
    *(_WORD *)(a3 + 2 * v3) = 17 * (v11 / 2) + v7 + 70;
    a1 = &v10[v3];
    ++v11;
    *a1 = v5;
    goto LABEL_37;
  }
  return (char)a1;
}


//----- (0006667C) --------------------------------------------------------
int sub_6667C()
{
  int16_t v0; // ax
  int result; // eax

  if ( dword_1975C4->unknown8 >= 7 )
    v0 = weaponPopupMiddle_19280C->height;
  else
    v0 = 102;
  word_19B97A = weaponPopupBottom_1927C8->height + weaponPopupTop_1927C4->height + v0;
  word_19B974 = 636;
  result = (405 - word_19B97A) / 2 + 38;
  word_19B96C = 2;
  if ( result <= 38 )
    result = 38;
  word_19B96E = result;
  return result;
}


//----- (000666F5) --------------------------------------------------------
_BOOL1 sub_666F5()
{
  _BOOL1 v0; // dl
  int16_t i; // ax

  v0 = 0;
  if ( designSlot_199856 != -1 && (uint16_t)shipDesignState_1927A8->weapons[designSlot_199856] == 39 )
    return 0;
  for ( i = 0; i < 8 && !v0; ++i )
    v0 = (uint16_t)shipDesignState_1927A8->weapons[i] == 39;
  return v0;
}


//----- (00066742) --------------------------------------------------------
int16_t sub_66742()
{
  int16_t v0; // edx
  int16_t i; // bx
  int v2; // eax

  v0 = 0;
  for ( i = 0; ; ++i )
  {
    v2 = dword_1975C4->unknown8 >= 10 ? 10 : dword_1975C4->unknown8;
    if ( i >= v2 )
      break;
    if ( word_18B090[i] )
      ++v0;
  }
  return v0;
}


//----- (0006678C) --------------------------------------------------------
char sub_6678C( int8_t a1)
{
  int16_t v2; // ax
  char v3 = 0; // edx
  int v5; // edx

  v2 = -1;
  LOBYTE(v3) = 0;
  if ( word_19B972 > -1 )
    v2 = GetWeaponType_6EFEB(dword_192694[word_19B972].unknown0);
  switch ( v2 )
  {
    case 0:
      LOBYTE(v3) = (510 >> a1) & 1;
      break;
    case 1:
      v5 = 15872;
      goto LABEL_7;
    case 2:
      v5 = 25888;
LABEL_7:
      v3 = (v5 >> a1) & 1;
      break;
    default:
      return v3;
  }
  return v3;
}


//----- (00066810) --------------------------------------------------------
int sub_66810( int8_t a1)
{
  if ( word_19B972 <= -1 )
    return 0;
  else
    return CalcWeaponDamage_6EE8E(currentPlayer_19999C, dword_192694[word_19B972].unknown0, 1, 1 << a1, word_19B978, word_19B966);
}


//----- (00066870) --------------------------------------------------------
int16_t sub_66870( int8_t a1)
{
  int16_t v1; // edx
  int16_t i; // ax

  v1 = 0;
  if ( word_19B972 > -1 )
  {
    for ( i = 0; i < 15; ++i )
    {
      if ( word_1991B6[i] == 1 )
        v1 |= 1 << i;
    }
    return CalcWeaponDamage_6EE8E(currentPlayer_19999C, dword_192694[word_19B972].unknown0, 1, word_19B976, word_19B978, (1 << a1) | v1);   /* wave 184: 668EC */
  }
  return 0;   /* wave 184: 668F6 xor eax, eax */
}


//----- (000668FD) --------------------------------------------------------
void DesignComputerPopup_668FD(int16_t a1, int16_t a2)
{
  int16_t v0; // di
  int16_t v1; // si
  int16_t v2; // ecx
  int v3; // eax
  char v4; // dl
  _BYTE *v5; // edx
  int v6; // ecx
  int16_t v7; // di
  char *v8; // eax
  int v9; // ebx
  int16_t v10; // ax
  int16_t v11; // edx
  int16_t v12; // ax
  int16_t v13; // dx
  int16_t v14; // ax
  int16_t v15; // [esp+0h] [ebp-7Ah]
  int16_t v16; // [esp+0h] [ebp-7Ah]
  int16_t v17; // [esp+0h] [ebp-7Ah]
  int16_t v18; // [esp+4h] [ebp-76h]
  int16_t v19; // [esp+4h] [ebp-76h]
  char v20[80]; // [esp+8h] [ebp-72h] BYREF
  char v21[80]; // [esp+58h] [ebp-22h] BYREF
  char v22[80]; // [esp+A8h] [ebp+2Eh] BYREF
  _BYTE v23[80]; // [esp+F8h] [ebp+7Eh] BYREF
  _BYTE v24[8]; // [esp+148h] [ebp+CEh] BYREF
  _BYTE v25[8]; // [esp+150h] [ebp+D6h] BYREF
  _BYTE v26[8]; // [esp+158h] [ebp+DEh] BYREF
  _BYTE v27[8]; // [esp+160h] [ebp+E6h] BYREF
  int16_t v28; // [esp+168h] [ebp+EEh]
  int16_t v29; // [esp+16Ch] [ebp+F2h]
  int16_t v30; // [esp+170h] [ebp+F6h]
  int16_t v31; // [esp+174h] [ebp+FAh]
  int16_t v32; // [esp+178h] [ebp+FEh]

  v18 = a1;
  v15 = a2;
  v17 = a2;   /* wave 184: eax/edx spilled by push after enter */
  qmemcpy(v25, BuildColorRamp_8E5C5(4u, 85, 91), sizeof(v25));
  SetWindow_128AB6(v18, v15, word_19B974 + v18, (int16_t)(word_19B97A + v15));
  EnableClipping_12B634();
  v16 = v15 + 55;
  SetFontStyle_120BB5(4, v25);
  CopyHString_8F6DF(0x29u, v22);
  CopyHString_8F6DF(0x2Au, v21);
  CopyHString_8F6DF(0x2Bu, v20);
  Print_1212B3(v18 + 23, v16, v22);
  v0 = v18 + 425;
  Print_1212B3(v18 + 245, v16, v21);
  v19 = v18 + 20;
  Print_1212B3(v0, v16, v20);
  v17 = v16 + 18;
  v30 = GetStringWidth_12066F(v22);
  GetStringWidth_12066F(v21);
  v29 = GetStringWidth_12066F(v20);
  qmemcpy(v25, BuildColorRamp_8E5C5(3u, 85, 91), sizeof(v25));
  qmemcpy(v24, BuildColorRamp_8E5C5(3u, 85, 89), sizeof(v24));
  qmemcpy(v26, BuildColorRamp_8E5C5(3u, 85, 87), sizeof(v26));
  v1 = 0;
  v31 = v19 + 3;
  while ( 1 )
  {
    if ( v1 >= dword_1975C4->unknown8 )
    {
      ResetWindow_128BE7();
      DisableClipping_12B65C();
      if ( (uint8_t)++byte_19B994 >= 2u )
      {
        mapAnimFrame_19995E += byte_19B995;
        byte_19B994 = 0;
        if ( mapAnimFrame_19995E < 3 )
        {
          if ( mapAnimFrame_19995E <= -1 )
          {
            mapAnimFrame_19995E = -1;
            byte_19B995 = 1;
          }
        }
        else
        {
          mapAnimFrame_19995E = 3;
          byte_19B995 = -1;
        }
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x672EE je epilog funkce */
    }
    if ( word_19B97C == word_192738[v1] && shipDesignState_1927A8->listAvailable[v1] )
    {
      v27[0] = 0;
      v2 = 1;
      do
      {
        v3 = v2;
        v4 = mapAnimFrame_19995E + v24[v2++];
        v27[v3] = v4;
      }
      while ( v2 < 8 );
      v5 = v27;
    }
    else if ( v1 == word_19B972 )
    {
      v5 = v25;
    }
    else if ( shipDesignState_1927A8->listAvailable[v1] )
    {
      v5 = v24;
    }
    else
    {
      v5 = v26;
    }
    SetFontStyle_120BB5(3, v5);
    v32 = v17 + 14;
    if ( word_18B0E0[v1] )
    {
      if ( word_18B0E0[v1] <= 0 )
        goto LABEL_17;
      v12 = TechLevel_6E70A(currentPlayer_19999C, computerTypes_17FDEC[word_18B0E0[v1]].tech);   /* wave 182: result was dropped */
      v13 = v12;
      v14 = GetComputerCost_6B4D7(word_18B0E0[v1]);
      v28 = ReduceCostByLevel_6B519(v14, v13);
      Print_1212B3(v31, v17, computerTypes_17FDEC[word_18B0E0[v1]].name);
      sprintf(v23, "+%d", computerTypes_17FDEC[word_18B0E0[v1]].strength);
      PrintCentered_1210FD(v19 + 225 + v30 / 2, v17, v23);
      v6 = v19 + 405;
      v9 = v28;
      v10 = v6 + v29 / 2;
      v11 = v17;
    }
    else
    {
      v6 = v17;
      v7 = v31;
      v8 = GetHString_7A990(0x2Du);
      Print_1212B3(v7, v17, v8);
      PrintNumberCentered_121199(v19 + 225 + v30 / 2, v6, 0, v6);
      v9 = 0;
      v10 = v19 + 405 + v29 / 2;
      v11 = v17;
    }
    PrintNumberCentered_121199(v10, v11, v9, v6);
    v17 = v32;
LABEL_17:
    ++v1;
  }
}


//----- (00066CEC) --------------------------------------------------------
int16_t DesignWeaponPopup_66CEC(int16_t a1, int16_t a2)
{
  char *v0; // eax
  char *v1; // eax
  char *v2; // eax
  char *v3; // eax
  char *v4; // eax
  int16_t v5 = 0; // eax
  int16_t v6 = 0; // eax
  uint16_t v7; // ax
  int16_t v8; // si
  uint16_t v9; // di
  int v10; // eax
  uint16_t v11; // ax
  int16_t v12; // si
  uint16_t v13; // di
  _BYTE *v14; // edi
  char *v15; // eax
  _BYTE *v16; // edx
  int16_t v17 = 0; // eax
  int16_t v18; // si
  int16_t v19; // cx
  char *v20; // eax
  int v21; // eax
  int16_t v22; // dx
  int16_t v23; // ecx
  int16_t v24; // edx
  int16_t v25; // cx
  int16_t result; // ax
  int16_t v27; // edx
  int16_t v28; // [esp+0h] [ebp-56h]
  int16_t v29; // [esp+4h] [ebp-52h]
  char v30[80]; // [esp+8h] [ebp-4Eh] BYREF
  _BYTE v31[20]; // [esp+58h] [ebp+2h] BYREF
  _BYTE v32[20]; // [esp+6Ch] [ebp+16h] BYREF
  static const int16_t ammoChoices[5] = { 2, 5, 10, 15, 20 };   // 649DF
  _BYTE v35[8]; // [esp+8Ch] [ebp+36h] BYREF
  _BYTE v36[8]; // [esp+94h] [ebp+3Eh] BYREF
  _BYTE v37[8]; // [esp+9Ch] [ebp+46h] BYREF
  _BYTE v38[8]; // [esp+A4h] [ebp+4Eh] BYREF
  int v39; // [esp+ACh] [ebp+56h]
  int v40; // [esp+B0h] [ebp+5Ah]
  int16_t v41; // [esp+B4h] [ebp+5Eh]
  int16_t v42; // [esp+B8h] [ebp+62h]
  int16_t v43; // [esp+BCh] [ebp+66h]
  int16_t v44; // [esp+C0h] [ebp+6Ah]
  int16_t v45; // [esp+C4h] [ebp+6Eh]
  int16_t v46; // [esp+C8h] [ebp+72h]
  int16_t v47; // [esp+CCh] [ebp+76h]
  int16_t v48; // [esp+D0h] [ebp+7Ah]
  char v49; // [esp+D4h] [ebp+7Eh]

  v29 = a1;
  v28 = a2;   /* wave 184: eax/edx spilled by push after enter */
  qmemcpy(v35, BuildColorRamp_8E5C5(3u, 85, 91), sizeof(v35));
  SetFontStyle_120BB5(3, v35);
  v0 = GetHString_7A990(0x2Eu);
  Print_1212B3(v29 + 28, v28 + 3, v0);
  v1 = GetHString_7A990(0x2Fu);
  PrintRight_1210B7(v29 + 198, v28 + 3, v1);
  v2 = GetHString_7A990(0x30u);
  Print_1212B3(v29 + 253, v28 + 3, v2);
  v3 = GetHString_7A990(0x2Bu);
  Print_1212B3(v29 + 211, v28 + 3, v3);
  v4 = GetHString_7A990(0x31u);
  Print_1212B3(v29 + 387, v28 + 3, v4);
  v5 = dword_1975C4->unknown12;
  v47 = v5;
  v41 = v29 + 305;
  v39 = 0;
  v42 = v29 + 3;
  v40 = 0;
  v46 = 0;
  v45 = v28 + 19;
  do
  {
    v6 = dword_192694[v47].unknown0;
    v49 = 0;
    v48 = v6;
    if ( v47 > 0 )
    {
      if ( word_19B972 > -1 && v6 > 0 && v47 == word_19B972 )
      {
        v7 = IsBeamWeapon_6EDAE(v6);
        if ( v7 )
          v7 = ammoChoices[word_19B978];
        v8 = v48;
        v9 = v7;
        v39 = sub_6EC74(v48, 1, word_19B976, v7, word_19B966);
        v10 = CalcWeaponDamage_6EE8E(currentPlayer_19999C, v8, 1, word_19B976, v9, word_19B966);
LABEL_13:
        v40 = v10;
        goto LABEL_14;
      }
      if ( v48 > 0 )
      {
        v11 = IsBeamWeapon_6EDAE(v48);
        if ( v11 )
          v11 = Hook150_CodeDw(0x66EDB, 5);
        v12 = v48;
        v13 = v11;
        v39 = sub_6EC74(v48, 1, 1, v11, 0);
        v10 = CalcWeaponDamage_6EE8E(currentPlayer_19999C, v12, 1, 1, v13, 0);
        goto LABEL_13;
      }
    }
LABEL_14:
    if ( word_19B972 > -1 && v47 == word_19B972 )
      v49 = 1;
    if ( word_19B97C == v46 && v47 > -1 && shipDesignState_1927A8->listAvailable[v47] )
    {
      qmemcpy(v38, BuildColorRamp_8E5C5(2u, 85, 88), sizeof(v38));
      SetFontStyle_120BB5(2, v38);
      sub_8F7DF(mapAnimFrame_19995E);
    }
    else
    {
      if ( v49 )
      {
        v14 = v36;
        v15 = BuildColorRamp_8E5C5(2u, 85, 92);
        v16 = v36;
      }
      else if ( v47 > -1 && shipDesignState_1927A8->listAvailable[v47] )
      {
        v14 = v35;
        v15 = BuildColorRamp_8E5C5(2u, 85, 90);
        v16 = v35;
      }
      else if ( v47 <= -1 || shipDesignState_1927A8->listAvailable[v47] )
      {
        v14 = v35;
        v15 = BuildColorRamp_8E5C5(2u, 85, 89);
        v16 = v35;
      }
      else
      {
        v14 = v37;
        v15 = BuildColorRamp_8E5C5(2u, 85, 87);
        v16 = v37;
      }
      qmemcpy(v14, v15, 8u);
      SetFontStyle_120BB5(2, v16);
    }
    sprintf(v31, "%d", v39);
    sprintf(v32, "%d", v40);
    v44 = v42;
    v43 = v45;
    if ( v49 )
      FlicDraw_12A478(v42 - 3, v45 + 1, weaponMarker_1927FC);
    if ( v40 <= 0 )
    {
      v17 = 0;
    }
    else
    {
      v17 = 0 / v40;
      if ( 0 / v40 > 99 )
        v17 = 99;
      if ( shipDesignState_1927A8->listAvailable[v47] && v17 <= 1 )
        v17 = 1;
    }
    if ( v48 <= 0 )
      strcpy(v30, GetHString_7A990(0x32u));
    else
      sprintf(v30, "%s (%d)", WEAPON_NAME(0x7803, v48), v17);
    v18 = v43;
    SetFontCharSpacing_120E8C(1);
    v19 = v47;
    Print_1212B3(v44 + 9, v18, v30);
    ResetFontCharSpacing_8FE2E();
    GetWeaponDamageText_6C47E(v48, v30, word_19B972, v19);
    v20 = GetHString_7A990(0x65u);
    v21 = strcmp(v30, v20);
    v22 = v44 + 195;
    if ( v21 )
    {
      PrintRight_1210B7(v22, v18, v30);
    }
    else
    {
      sub_8EBBB(1);
      PrintRight_1210B7(v22, v43 + 2, v30);
      sub_8EBBB(2);
    }
    v23 = v43;
    PrintRight_1210B7(v44 + 230, v43, v31);
    PrintRight_1210B7(v44 + 284, v23, v32);
    if ( v48 > 0 )
    {
      v25 = v48;
      v24 = weaponTypes_17F803[v48].tech;
      TechLevel_6E70A(currentPlayer_19999C, v24);
      if ( IsBeamWeapon_6EDAE(v25) > 0 )
        sub_6F1CC(2u);
    }
    if ( (_WORD)v48 )
    {
      strcpy(v30, (char *)dword_18B130[v48]);
      GetFontCurrentColors_8F625((uint8_t *)v38);
      SetFontStyle_120BB5(2, v38);
      v24 = v43;
      SetFontCharSpacing_120E8C(1);
      Print_1212B3(v41, v24, v30);
      ResetFontCharSpacing_8FE2E();
    }
    else
    {
      v30[0] = 0;
    }
    result = (int)(intptr_t)dword_1975C4;
    ++v46;
    v24 = dword_1975C4->unknown12;
    v27 = v46 + v24;
    v45 += 14;
    v47 = v27;
  }
  while ( v46 < 10 && v27 < dword_1975C4->unknown8 );
  if ( (uint8_t)++byte_19B994 >= 2u )
  {
    result = byte_19B995;
    mapAnimFrame_19995E += byte_19B995;
    byte_19B994 = 0;
    if ( mapAnimFrame_19995E < 3 )
    {
      result = mapAnimFrame_19995E;
      if ( mapAnimFrame_19995E <= -1 )
      {
        mapAnimFrame_19995E = -1;
        byte_19B995 = 1;
      }
    }
    else
    {
      mapAnimFrame_19995E = 3;
      byte_19B995 = -1;
    }
  }
  return result;
}


/* wave 184: 672B6 - the blink step shared by DesignWeaponPopup_66CEC, DesignShieldPopup_67312 and DesignSpecialPopup_6767F */
static void Blink_672B6(int limit)
{
  if ( (uint8_t)byte_19B994 < limit )
    return;
  mapAnimFrame_19995E += byte_19B995;
  byte_19B994 = 0;
  if ( mapAnimFrame_19995E >= 3 )
  {
    mapAnimFrame_19995E = 3;
    byte_19B995 = -1;
  }
  else if ( mapAnimFrame_19995E <= -1 )
  {
    mapAnimFrame_19995E = -1;
    byte_19B995 = 1;
  }
}


//----- (00067312) --------------------------------------------------------
void DesignShieldPopup_67312(int16_t a1, int16_t a2)
{
  char *v0; // eax
  int16_t v1; // si
  int16_t v2; // ecx
  int v3; // eax
  char v4; // dl
  _BYTE *v5; // edx
  int v6; // ecx
  int16_t v7; // di
  char *v8; // eax
  int v9; // ebx
  int16_t v10; // edx
  int16_t v11; // eax
  int16_t v12; // ax
  int16_t v13; // ax
  int16_t v14; // ax
  int16_t v15; // [esp+0h] [ebp-5Eh]
  int16_t v16; // [esp+0h] [ebp-5Eh]
  int16_t v17; // [esp+0h] [ebp-5Eh]
  int16_t v18; // [esp+4h] [ebp-5Ah]
  int16_t v19; // [esp+4h] [ebp-5Ah]
  char v20[80]; // [esp+8h] [ebp-56h] BYREF
  char v21[80]; // [esp+58h] [ebp-6h] BYREF
  _BYTE v22[8]; // [esp+A8h] [ebp+4Ah] BYREF
  _BYTE v23[8]; // [esp+B0h] [ebp+52h] BYREF
  _BYTE v24[8]; // [esp+B8h] [ebp+5Ah] BYREF
  _BYTE v25[8]; // [esp+C0h] [ebp+62h] BYREF
  int16_t v27; // [esp+CCh] [ebp+6Eh]
  int16_t v28; // [esp+D0h] [ebp+72h]
  int16_t v29; // [esp+D4h] [ebp+76h]
  int16_t v30; // [esp+D8h] [ebp+7Ah]
  int16_t v31; // [esp+DCh] [ebp+7Eh]

  v18 = a1;
  v15 = a2;
  v17 = a2;   /* wave 184: eax/edx spilled by push after enter */
  qmemcpy(v23, BuildColorRamp_8E5C5(4u, 85, 91), sizeof(v23));
  SetWindow_128AB6(v18, v15, word_19B974 + v18, (int16_t)(word_19B97A + v15));
  EnableClipping_12B634();
  v16 = v15 + 55;
  SetFontStyle_120BB5(4, v23);
  v19 = v18 + 20;
  CopyHString_8F6DF(0x34u, v21);
  CopyHString_8F6DF(0x35u, v20);
  v0 = GetHString_7A990(0x33u);
  Print_1212B3(v19, v16, v0);
  Print_1212B3(v19 + 220, v16, v21);
  Print_1212B3(v19 + 350, v16, v20);
  v29 = GetStringWidth_12066F(v21);
  v31 = GetStringWidth_12066F(v20);
  v17 = v16 + 18;
  qmemcpy(v23, BuildColorRamp_8E5C5(3u, 85, 91), sizeof(v23));
  qmemcpy(v22, BuildColorRamp_8E5C5(3u, 85, 89), sizeof(v22));
  qmemcpy(v24, BuildColorRamp_8E5C5(3u, 85, 87), sizeof(v24));
  v1 = 0;
  v30 = v19 + 3;
  while ( 1 )
  {
    if ( v1 >= dword_1975C4->unknown8 )
    {
      ResetWindow_128BE7();
      DisableClipping_12B65C();
      ++byte_19B994;   /* wave 184: 6767A jmp 672A9 */
      Blink_672B6(2);
      return;
    }
    if ( word_19B97C == word_192738[v1] && shipDesignState_1927A8->listAvailable[v1] )
    {
      v25[0] = 0;
      v2 = 1;
      do
      {
        v3 = v2;
        v4 = mapAnimFrame_19995E + v22[v2++];
        v25[v3] = v4;
      }
      while ( v2 < 8 );
      v5 = v25;
    }
    else if ( v1 == word_19B972 )
    {
      v5 = v23;
    }
    else if ( shipDesignState_1927A8->listAvailable[v1] )
    {
      v5 = v22;
    }
    else
    {
      v5 = v24;
    }
    SetFontStyle_120BB5(3, v5);
    v6 = 2 * v1;
    v28 = v17 + 14;
    if ( *(int16_t *)((char *)word_18B0E0 + v6) )
    {
      if ( word_18B0E0[v1] <= 0 )
        goto LABEL_17;
      Print_1212B3(v30, v17, shieldTypes_17F6A1[word_18B0E0[v1]].name);
      v12 = TechLevel_6E70A(currentPlayer_19999C, shieldTypes_17F6A1[word_18B0E0[v1]].tech);   /* wave 182: result was dropped */
      v13 = ReduceCostByLevel_6B519(shieldTypes_17F6A1[word_18B0E0[v1]].cost[shipDesignState_1927A8->size], v12);
      v27 = v19;
      PrintNumberCentered_121199(v19 + 220 + v31 / 2, v17, v13, v6);
      v14 = TechLevel_6E70A(currentPlayer_19999C, shieldTypes_17F6A1[word_18B0E0[v1]].tech);   /* wave 182: result was dropped */
      v9 = ReduceSpaceByLevel_6E60E(
                      shieldTypes_17F6A1[word_18B0E0[v1]].space[shipDesignState_1927A8->size],
                      v14,
                      0);
      v11 = v27 + 350 + v29 / 2;
      v10 = v17;
    }
    else
    {
      v6 = v17;
      v7 = v30;
      v8 = GetHString_7A990(0x36u);
      Print_1212B3(v7, v17, v8);
      PrintNumberCentered_121199(v19 + 220 + v31 / 2, v6, 0, v6);
      v9 = 0;
      v10 = v17;
      v11 = v19 + 350 + v29 / 2;
    }
    PrintNumberCentered_121199(v11, v10, v9, v6);
    v17 = v28;
LABEL_17:
    ++v1;
  }
}


//----- (0006767F) --------------------------------------------------------
void DesignSpecialPopup_6767F(int16_t a1, int16_t a2)
{
  char *v0; // eax
  char *v1; // eax
  char *v2; // eax
  char *v3; // eax
  char *v4; // edi
  int v5; // ecx
  int16_t v6; // dx
  int16_t v7; // si
  int16_t v8 = 0; // eax
  int16_t v9 = 0; // edx
  int v10; // eax
  int16_t v11; // dx
  int16_t v12; // ax
  char v13; // al
  int16_t v14; // cx
  int16_t v15; // si
  char *v16; // eax
  int16_t v17; // cx
  int v18; // eax
  int16_t v19; // [esp+0h] [ebp-11Ah]
  int16_t v20; // [esp+0h] [ebp-11Ah]
  int16_t v21; // [esp+4h] [ebp-116h]
  char v22[200]; // [esp+8h] [ebp-112h] BYREF
  char v23[80]; // [esp+D0h] [ebp-4Ah] BYREF
  _BYTE v24[20]; // [esp+120h] [ebp+6h] BYREF
  _BYTE v25[20]; // [esp+134h] [ebp+1Ah] BYREF
  _BYTE v26[8]; // [esp+148h] [ebp+2Eh] BYREF
  _BYTE v27[8]; // [esp+150h] [ebp+36h] BYREF
  _BYTE v28[8]; // [esp+158h] [ebp+3Eh] BYREF
  _BYTE v29[8]; // [esp+160h] [ebp+46h] BYREF
  int16_t v30; // [esp+168h] [ebp+4Eh] BYREF
  int16_t v31; // [esp+16Ch] [ebp+52h] BYREF
  int16_t v32; // [esp+170h] [ebp+56h] BYREF
  int16_t v33; // [esp+174h] [ebp+5Ah]
  int16_t v34; // [esp+178h] [ebp+5Eh]
  int16_t v35; // [esp+17Ch] [ebp+62h]
  int16_t v36; // [esp+180h] [ebp+66h]
  int16_t i; // [esp+184h] [ebp+6Ah]
  int16_t v38; // [esp+188h] [ebp+6Eh]
  int16_t v39; // [esp+18Ch] [ebp+72h]
  int16_t v40; // [esp+190h] [ebp+76h]
  int16_t v41; // [esp+194h] [ebp+7Ah]
  uint16_t v42; // [esp+198h] [ebp+7Eh]

  v21 = a1;
  v19 = a2;
  qmemcpy(v27, BuildColorRamp_8E5C5(4u, 85, 92), sizeof(v27));
  SetFontStyle_120BB5(4, v27);
  v0 = GetHString_7A990(0x37u);
  Print_1212B3(v21 + 68, v19 + 70, v0);
  v1 = GetHString_7A990(0x30u);
  Print_1212B3(v21 + 190, v19 + 70, v1);
  v2 = GetHString_7A990(0x2Bu);
  v41 = 3;
  Print_1212B3(v21 + 262, v19 + 70, v2);
  v3 = GetHString_7A990(0x38u);
  v38 = 16;
  Print_1212B3(v21 + 342, v19 + 70, v3);
  qmemcpy(v29, BuildColorRamp_8E5C5(2u, 85, 87), sizeof(v29));
  qmemcpy(v27, BuildColorRamp_8E5C5(2u, 85, 92), sizeof(v27));
  qmemcpy(v26, BuildColorRamp_8E5C5(3u, 85, 90), sizeof(v26));
  v4 = v26;
  v5 = (int16_t)(v19 + 64 + word_19B96A + 5);
  v6 = v19 + 64;
  v7 = 1;
  v20 = v19 + 89;
  SetWindow_128AB6(v21 + 25, v6, v21 + 583, v5);
  EnableClipping_12B634();
  while ( 1 )
  {
    SetFontCharSpacing_120E8C(1);
    GetFontCurrentColors_8F625((uint8_t *)v28);
    FitFontToWidth_8FDA1(specialDevices_17EEE0[v7].name, v28, v41, 1, -1, 165, 1);
    if ( GetFontStyle_8F64C() < v41 )
    {
      v8 = GetFontStyle_8F64C();
      v41 = v8;
    }
    if ( ++v7 >= 39 )
    {
      v36 = v21 + 318;
      v35 = v21 + 292;
      v34 = v21 + 227;
      v39 = v21 + 32;
      v33 = v38;
      v40 = 0;
      for ( i = v20; ; i += v33 )
      {
        v18 = dword_1975C4->unknown8 >= 10 ? 10 : dword_1975C4->unknown8;
        if ( v40 >= v18 )
          break;
        v9 = dword_1975C4->unknown12 + v40;
        v42 = v9;
        if ( word_18B0E0[v9] > -1 )
        {
          sub_68D3D(v9, &v31, (int16_t *)&v30, (int)v4);
          strcpy(v22, (char *)dword_19269C[word_18B0E0[v9]]);
          strcpy(v23, (char *)(intptr_t)specialDevices_17EEE0[word_18B0E0[v9]].name);
          v4 = v23;
          if ( designSlot_199856 <= -1 || (v10 = ((int)(intptr_t)shipDesignState_1927A8) + 2 * designSlot_199856, *(int16_t *)(v10 + 181) <= 0) )
            v11 = v30;
          else
            v11 = v30 - *(_WORD *)(v10 + 213);
          if ( v42
            && (shipDesignState_1927A8->usedSpace + v11 > shipDesignState_1927A8->space
             || (v12 = sub_68613(word_18B0E0[(int16_t)v42], &v32))) )
          {
            SetFontStyle_120BB5(v41, v29);
            v13 = 0;
          }
          else
          {
            SetFontStyle_120BB5(v41, v26);
            v13 = 1;
          }
          if ( word_19B97C == v40 && v13 )
          {
            qmemcpy(v28, BuildColorRamp_8E5C5(2u, 85, 88), sizeof(v28));
            v4 = v28;
            SetFontStyle_120BB5(v41, v28);
            sub_8F7DF(mapAnimFrame_19995E);
          }
          if ( v42 )
          {
            GetFontStyle_8F64C();
            sprintf(v25, "%d", v31);   /* sub_68D3D sets the low word */
            v17 = i;
            sprintf(v24, "%d", v30);
            SetFontCharSpacing_120E8C(1);
            Print_1212B3(v39, v17, v23);
            ResetFontCharSpacing_8FE2E();
            PrintRight_1210B7(v34, v17, v24);
            PrintRight_1210B7(v35, v17, v25);
            GetFontCurrentColors_8F625((uint8_t *)v28);
            SetFontStyle_120BB5(v41, v28);
            SetFontCharSpacing_120E8C(1);
            Print_1212B3(v36, v17, v22);
            ResetFontCharSpacing_8FE2E();
          }
          else
          {
            v14 = i;
            v15 = v39;
            v16 = GetHString_7A990(0x39u);
            Print_1212B3(v15, v14, v16);
            PrintRight_1210B7(v34, v14, a0);
            PrintRight_1210B7(v35, v14, a0);
            Print_1212B3(v36, v14, asc_1791D2);
          }
        }
        ++v40;
      }
      if ( dword_1975C4->unknown12 > 0 )
        FlicDraw_12A478(word_19B974 + word_19B96C - 32, word_19B96E + 71, listUpButtonOff_192784);
      if ( dword_1975C4->unknown8 > 10 && dword_1975C4->unknown12 + 10 > dword_1975C4->unknown8 )
        FlicDraw_12A478(word_19B974 + word_19B96C - 32, word_19B97A + word_19B96E - 30, listDownButtonOff_1927A4);
      DisableClipping_12B65C();
      ResetWindow_128BE7();
      ++byte_19B994;
      Blink_672B6(3);   /* wave 184: 67BBB cmp byte_193994, 3; jmp 672B6 */
      return;
    }
  }
}


//----- (00067BC7) --------------------------------------------------------
void sub_67BC7(int16_t a1)
{
  _DWORD *v1; // ebx
  char *v2; // edi
  char *v3; // ebx
  char *v4; // edi
  int16_t v5; // [esp+0h] [ebp-FB8h] BYREF
  char v6[2664]; // [esp+4h] [ebp-FB4h] BYREF
  char v7[1332]; // [esp+A6Ch] [ebp-54Ch] BYREF
  char v8[20]; // [esp+FA0h] [ebp-18h] BYREF
  _DWORD *v9; // [esp+FB4h] [ebp-4h]

  v5 = a1;
  GetHelpLbxName_A6547(v8);
  MarkBlock_1112EC(mainPool_192ED4);
  v9 = (_DWORD*)AllocateNextBlock_110D3C(mainPool_192ED4, 5000);
  (_DWORD*)AllocateNextBlock_110D3C(mainPool_192ED4, 1403);
  strcpy(v6, (char *)LbxReloadNextRecords_126C37(v8, 0, v9, 0x190u, 1u, 1403) + 103);
  v1 = v9;
  v2 = (char *)v6 - 1;   /* vlna 124: cil je sousedni buffer v6, ne &v5 */
  do
    ++v2;
  while ( *v2 );
  strcpy(v2, asc_1791D4);
  v3 = (char *)LbxReloadNextRecords_126C37(v8, 0, v1, (int16_t)(v5 + 400), 1u, 1403);
  strcpy(v7, v3 + 103);
  v4 = (char *)v6 - 1;   /* vlna 124: cil je sousedni buffer v6, ne &v5 */
  do
    ++v4;
  while ( *v4 );
  strcpy(v4, v7);
  ShowTitledMessage_A5EB2((int)v3, (int)v6);
  ReleaseBlock_1113CC(mainPool_192ED4);   /* wave 184: 67CB2 jmp 66263 */
}


//----- (00067CCF) --------------------------------------------------------
void sub_67CCF( int16_t a1)
{
  char v2; // dl
  int v3; // esi
  int16_t v4; // ax
  int16_t v5; // di
  int16_t v6; // bx
  int16_t v7; // eax
  int16_t v8; // cx
  uint16_t v9; // ax
  uint16_t v10; // ax
  int16_t v11; // bx
  char v12[200]; // [esp+0h] [ebp-4Ah] BYREF
  char v13[200]; // [esp+C8h] [ebp+7Eh] BYREF
  int16_t v14; // [esp+190h] [ebp+146h]

  v2 = byte_19B985[a1] + 7;
  v12[0] = 0;
  v3 = 15 * a1;
  switch ( v2 )
  {
    case 0:
      v4 = sub_66870(a1);   /* wave 184: 67D08 result */
      v5 = v4;
      CopyHString_8F6DF(0x3Au, v13);
      sprintf(
        v12,
        v13,
        (_UNKNOWN *)(intptr_t)*(int *)((char *)&off_17FD0B + v3),
        shipDesignState_1927A8->usedSpace + v5 - shipDesignState_1927A8->space);
      break;
    case 1:
      v6 = weaponTypes_17F803[(int16_t)dword_192694[word_19B972].unknown0].tech;
      v7 = CountKnownTechPrereqs_6D048(currentPlayer_19999C, v6);   /* wave 182: result was dropped */
      v14 = v7;
      v8 = weaponMods_17FD0F[a1].unknown5;
      if ( weaponMods_17FD0F[a1].unknown5 - v7 == 1 )
        v9 = 59;
      else
        v9 = 60;
      CopyHString_8F6DF(v9, v13);
      sprintf(
        v12,
        v13,
        v8 - v14,
        (_UNKNOWN *)(intptr_t)techs_17E079[v6].name,
        (_UNKNOWN *)(intptr_t)*(int *)((char *)&off_17FD0B + 15 * a1));
      break;
    case 2:
      v10 = 61;
      goto LABEL_8;
    case 3:
      v10 = 62;
      goto LABEL_8;
    case 4:
      v10 = 63;
LABEL_8:
      strcpy(v12, GetHString_7A990(v10));
      break;
    case 5:
      v11 = dword_192694[word_19B972].unknown0;
      CopyHString_8F6DF(0x40u, v13);
      sprintf(v12, v13, (_UNKNOWN *)(intptr_t)*(int *)((char *)&off_17FD0B + v3), WEAPON_NAME(0x7803, v11));
      break;
    default:
      break;
  }
  if ( v12[0] )
    ShowMessage_77423((int)v12);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x68D36 je epilog funkce */
}


//----- (00067E50) --------------------------------------------------------
void *sub_67E50()
{
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  DrawShipDesignScreen_6C6CD();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  ShadeRectClipped_90006(0, 0, 639, 479);
  return CopyOffToBack_124DEC();
}


//----- (00067E9C) --------------------------------------------------------
int16_t sub_67E9C( int a1, int a2, _WORD *a3, _WORD *a4)
{
  int16_t v4; // edx
  int16_t v5; // si
  int16_t v6; // di
  int v7; // eax
  int16_t i; // cx
  int v9; // esi

  v4 = -1;
  *a3 = -1;
  v5 = 0;
  *a4 = -1;
  while ( 1 )
  {
    v7 = dword_1975C4->unknown8 <= 10 ? dword_1975C4->unknown8 : 10;
    if ( v7 <= v5 )
      break;
    if ( a2 == word_192738[v5] )
    {
      v6 = dword_1975C4->unknown12 + v5;
      v4 = 0;
    }
    else
    {
      if ( -word_192738[v5] != a2 )
        goto LABEL_7;
      v6 = dword_1975C4->unknown12 + v5;
      v4 = 1;
    }
    *a4 = v6;
LABEL_7:
    ++v5;
  }
  if ( v4 == -1 )
  {
    for ( i = 0; ; ++i )
    {
      v9 = dword_1975C4->unknown8 <= 10 ? dword_1975C4->unknown8 : 10;
      if ( i >= v9 )
        break;
      if ( a1 == word_192738[i] )
      {
        v4 = 4;
        *a3 = i;
      }
    }
  }
  return v4;
}


//----- (00067F5C) --------------------------------------------------------
_WORD *sub_67F5C(_WORD *result)
{
  int v1; // ebx
  int16_t v2; // dx

  v1 = word_19B972;
  *result = 0;
  if ( v1 > -1 )
  {
    v2 = 1;
    *result = 0;
    do
    {
      if ( word_1991B6[v2] == 1 )
        *result |= 1 << v2;
      ++v2;
    }
    while ( v2 < 15 );
  }
  return result;
}


//----- (00067F9F) --------------------------------------------------------
int16_t sub_67F9F()
{
  _WORD *v0; // ebx
  int v1; // ecx
  uint16_t v2; // esi
  uint16_t v3; // ecx
  int16_t result; // ax

  v0 = (_WORD *)dword_1975C4;
  v1 = dword_1975C4->unknown14;
  v2 = (dword_1975C4->unknown26 * 10 * v1 + 90) / dword_1975C4->unknown8 / 10;
  v3 = v1 - dword_1975C4->unknown6 / 2;
  result = shipDesignState_1927A8->listFirst;
  dword_1975C4->unknown12 = result;
  v3 = v3 - result * v2;
  *v0 = v3;
  v0[1] = v3;
  v0[2] = v3;
  return result;
}


//----- (00067FFC) --------------------------------------------------------
void sub_67FFC( int16_t a1)
{
  int v2; // eax
  int16_t v3; // ax
  char v4; // bl
  int16_t i; // dx
  int16_t v6; // ax
  int16_t v7; // ax
  _DWORD v8[2]; // [esp+0h] [ebp-10h] BYREF
  int16_t v9; // [esp+8h] [ebp-8h]
  int v10; // [esp+Ch] [ebp-4h]

  v8[0] = 327682;
  v8[1] = 983050;
  v9 = 20;
  memset(word_1991B6, 0, 30);
  v2 = ((int)(intptr_t)shipDesignState_1927A8) + 2 * a1;
  word_19B976 = 0;
  if ( *(int16_t *)(v2 + 53) <= 0 )
  {
    word_19B966 = 0;
  }
  else
  {
    v3 = *(_WORD *)(v2 + 93);
    v4 = 0;
    word_19B976 = shipDesignState_1927A8->weaponArcs[a1];
    word_19B966 = v3;
    for ( i = 1; i < dword_1975C4->unknown8 && !v4; ++i )
    {
      v10 = ((int)(intptr_t)shipDesignState_1927A8) + 2 * a1;
      if ( dword_192694[i].unknown0 == *(_WORD *)(v10 + 53) )
      {
        v4 = 1;
        word_19B972 = i;
        dword_1975C4->unknown12 = i;
        sub_68177();
      }
    }
    if ( !v4 )
      word_19B972 = -1;
    if ( IsBeamWeapon_6EDAE(shipDesignState_1927A8->weapons[a1]) )
      word_19B978 = WordArrayIndexOf_C5AA7(shipDesignState_1927A8->weaponAmmo[a1], (int)v8, 5u);
    else
      word_19B978 = 1;
  }
  v6 = 1;
  while ( 1 )
  {
    if ( ((word_19B966 >> v6) & 1) != 0 )
      word_1991B6[v6] = 1;
    if ( ++v6 >= 15 )
    {
      word_19B966 = 0;
      v7 = 1;
      while ( 1 )
      {
        if ( word_1991B6[v7] == 1 )
          word_19B966 |= 1 << v7;
        if ( ++v7 >= 15 )
          return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x66268 je epilog funkce */
      }
    }
  }
}


//----- (00068177) --------------------------------------------------------
int sub_68177()
{
  int16_t *v0; // ebx
  int16_t v1; // eax
  int v2; // edx
  _WORD *v3; // ebx
  int16_t v4; // eax
  int result; // eax

  v0 = (int16_t *)dword_1975C4;
  if ( dword_1975C4->unknown8 >= 10 )
  {
    v1 = (1200 / dword_1975C4->unknown8 + 9) / 10;
    if ( dword_1975C4->unknown12 + dword_1975C4->unknown10 <= dword_1975C4->unknown8 )
    {
      v2 = dword_1975C4->unknown10;
      dword_1975C4->unknown0 = dword_1975C4->unknown14 - v1 * word_19B972;
      if ( *v0 < v2 * v1 )
        *v0 = v0[5] * v1;
      if ( (uint16_t)dword_1975C4->unknown0 > (uint16_t)dword_1975C4->unknown14 )
        dword_1975C4->unknown0 = dword_1975C4->unknown14;
      if ( dword_1975C4->unknown0 < 0 )
        dword_1975C4->unknown0 = 0;
    }
    else
    {
      dword_1975C4->unknown0 = dword_1975C4->unknown10 * v1;
      v0[6] = v0[4] - 10;
    }
  }
  else
  {
    dword_1975C4->unknown12 = 0;
    *v0 = v0[7];
  }
  v3 = (_WORD *)dword_1975C4;
  v4 = dword_1975C4->unknown0 - dword_1975C4->unknown6 / 2;
  dword_1975C4->unknown0 = v4;
  if ( (v4 & 0x8000u) != 0 )
    *v3 = (int16_t)v3[3] / 2;
  result = (int)(intptr_t)dword_1975C4;
  dword_1975C4->unknown2 = -1;
  return result;
}


//----- (0006825F) --------------------------------------------------------
char sub_6825F( int16_t a1)
{
  char v1; // dl

  v1 = 0;
  if ( byte_19B985[a1] == 1 || byte_19B985[a1] == -7 || byte_19B985[a1] == -4 || byte_19B985[a1] == -5 )
    return 1;
  return v1;
}


//----- (0006828D) --------------------------------------------------------
void sub_6828D()
{
  int16_t v0; // dx
  int16_t v1; // bx

  v0 = 1;
  shipDesignState_1927A8->listAvailable[0] = 1;
  while ( 1 )
  {
    v1 = dword_192694[v0].unknown0;
    shipDesignState_1927A8->listAvailable[v0] = 0;
    if ( v1 > -1
      && players_197F98[currentPlayer_19999C].techs[weaponTypes_17F803[v1].tech] == 3
      && sub_6831F(v1, v0, v0) <= shipDesignState_1927A8->space )
    {
      shipDesignState_1927A8->listAvailable[v0] = 1;
    }
    if ( ++v0 >= 40 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x68D37 je epilog funkce */
  }
}


//----- (0006831F) --------------------------------------------------------
int16_t sub_6831F( int16_t a1, int16_t a2, int16_t a3)
{
  int v3; // ecx
  char v4; // bl
  int16_t v5; // ax
  char v6; // bl
  int16_t v7; // ax
  int16_t v8; // dx
  int16_t v9; // ax
  char v10; // bl
  int16_t v11; // ax
  int16_t result; // ax

  if ( a1 > 0 )
  {
    v3 = a1;
    if ( IsBeamWeapon_6EDAE(a1) )
    {
      v4 = sub_6F11C(weaponTypes_17F803[v3].tech);
      v5 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[v3].tech);   /* wave 182: result was dropped */
      a3 = ReduceSpaceByLevel_6E60E(weaponTypes_17F803[v3].space, v5, v4);
      v6 = sub_6F11C(weaponTypes_17F803[v3].tech);
      v7 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[v3].tech);   /* wave 182: result was dropped */
      v8 = v7;
      v9 = sub_6F1CC(2u);
      a2 = ReduceSpaceByLevel_6E60E(v9, v8, v6);
    }
    else
    {
      v10 = sub_6F11C(weaponTypes_17F803[v3].tech);
      v11 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[v3].tech);   /* wave 182: result was dropped */
      a3 = ReduceSpaceByLevel_6E60E(weaponTypes_17F803[v3].space, v11, v10);
      a2 = 0;
    }
  }
  result = a2 + a3 + *(_WORD *)((uint8_t*)shipDesignState_1927A8 + 237);
  if ( designSlot_199856 > -1 && shipDesignState_1927A8->weapons[designSlot_199856] > 0 )
    result -= *(_WORD *)((uint8_t*)shipDesignState_1927A8 + 4 * designSlot_199856 + 141);
  return result;
}


//----- (00068413) --------------------------------------------------------
void sub_68413()
{
  int16_t v0; // edx
  int v1; // eax
  int16_t v2; // bx
  type_rec_1975C4 *v3; // eax
  type_ship_design_state *v4; // edi
  int16_t v5; // cx
  int16_t i; // dx
  int16_t v7; // cx
  int v8; // esi
  char v9; // di
  int16_t v10; // ax
  int16_t v11; // bx
  int v12; // eax

  memset(shipDesignState_1927A8->listAvailable, 0, sizeof shipDesignState_1927A8->listAvailable);
  v0 = 0;
  do
  {
    v1 = v0++;
    word_18B0E0[v1] = -1;
    word_18B090[v1] = 0;
  }
  while ( v0 < 40 );
  word_18B0E0[0] = 0;
  v2 = 0;
  dword_1975C4->unknown8 = 1;
  while ( v2 < 39 )
  {
    v3 = dword_1975C4;
    if ( dword_1975C4->unknown8 >= 40 )
      break;
    if ( *(specialDevices_17EEE0[v2].tech + (uint8_t *)&players_197F98[currentPlayer_19999C] + 279) == 3 )
    {
      word_18B0E0[dword_1975C4->unknown8] = v2;
      if ( ++v3->unknown8 >= 40 )
        break;
    }
    ++v2;
  }
  v4 = shipDesignState_1927A8;
  v5 = 0;
  while ( 1 )
  {
    if ( shipDesignState_1927A8->specials[v5] > 0 )
    {
      for ( i = 0; i < dword_1975C4->unknown8; ++i )
      {
        if ( v4->specials[v5] == word_18B0E0[i]
          && designSlot_199856 > -1
          && v4->specials[designSlot_199856] != word_18B0E0[i] )
        {
          word_18B090[i] = 1;
        }
      }
    }
    if ( ++v5 >= 8 )
    {
      v7 = 1;
      v8 = 0;
      while ( v7 < dword_1975C4->unknown8 )
      {
        v9 = sub_6F11C(specialDevices_17EEE0[word_18B0E0[v7]].tech);
        v10 = TechLevel_6E70A(currentPlayer_19999C, specialDevices_17EEE0[word_18B0E0[v7]].tech);   /* wave 182: result was dropped */
        v11 = ReduceSpaceByLevel_6E60E(
                specialDevices_17EEE0[word_18B0E0[v7]].space[shipDesignState_1927A8->size],
                v10,
                v9);
        v12 = 2 * designSlot_199856 + ((int)(intptr_t)shipDesignState_1927A8);
        if ( *(int16_t *)(v12 + 181) > 0 )
          v11 -= *(_WORD *)(v12 + 213);
        if ( shipDesignState_1927A8->usedSpace + v11 <= shipDesignState_1927A8->space && !word_18B090[v7] )
          ++v8;
        ++v7;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x66268 je epilog funkce */
    }
  }
}


//----- (00068613) --------------------------------------------------------
int16_t sub_68613(int16_t a1, _WORD *a2)
{
  int16_t i; // bx
  int16_t j; // cx
  int16_t v4; // di
  int16_t v5; // [esp+0h] [ebp-10h]
  int16_t v6; // [esp+Ch] [ebp-4h]

  v5 = a1;   /* wave 181: v5 saved by the prologue (push eax) */
  v6 = 0;
  *a2 = 0;
  for ( i = 0; i < 6 && !v6; ++i )
  {
    if ( specialDevices_17EEE0[v5].excludes[i] > 0 )
    {
      for ( j = 0; j < 8 && !v6; ++j )
      {
        v4 = shipDesignState_1927A8->specials[j];
        if ( v4 == specialDevices_17EEE0[v5].excludes[i]
          && v4 != shipDesignState_1927A8->specials[designSlot_199856] )
        {
          v6 = 1;
          *a2 = v4;
        }
      }
    }
  }
  return v6;   /* wave 184: 686C3 mov eax, [var_8] */
}


//----- (000686CB) --------------------------------------------------------
void PlaceSpecialPopup_686CB(int16_t count)
{
  int rows = count <= 10 ? count : 10;

  word_19B96A = listCancelButton_192788->height + 16 * rows + 20;
  word_19B97A = listPopupBottom_19277C->height + listPopupTop_19275C->height + word_19B96A;
  word_19B974 = listPopupTop_19275C->width;
  word_19B96C = (640 - word_19B974) / 2;
  word_19B96E = (440 - word_19B97A) / 2;
}


//----- (00068755) --------------------------------------------------------
int16_t sub_68755(void)
{
  int v1; // eax
  int v2; // eax
  int16_t v3; // ax
  int v4; // ebx
  int v5; // ecx
  int v6; // esi
  int v7; // ecx
  int v8 = 0; // eax
  int v9; // ecx
  int16_t v10; // dx
  int16_t *v11; // edx
  uint16_t v12; // edi
  void *v13; // eax
  int16_t v14; // si
  char *v15; // eax
  uint16_t v16; // eax
  int16_t v17; // ax
  int16_t v18; // ax
  _BOOL1 v19; // al
  char *v20; // eax
  char *v21; // eax
  int16_t v22; // ax
  int v23; // eax
  _WORD *v24; // eax
  type_ship_design_state *v25; // ebx
  uint8_t *v27; // [esp-Ch] [ebp-7BEh]
  char *v28; // [esp-8h] [ebp-7BAh]
  uint8_t *v29; // [esp-4h] [ebp-7B6h]
  char v30[1332]; // [esp+0h] [ebp-7B2h] BYREF
  char v31[200]; // [esp+534h] [ebp-27Eh] BYREF
  char v32[200]; // [esp+5FCh] [ebp-1B6h] BYREF
  char v33[200]; // [esp+6C4h] [ebp-EEh] BYREF
  _BYTE v34[120]; // [esp+78Ch] [ebp-26h] BYREF
  int8_t v36; // [esp+808h] [ebp+56h]
  int16_t v37; // [esp+80Ch] [ebp+5Ah] BYREF
  int16_t v38; // [esp+810h] [ebp+5Eh] BYREF
  uint16_t v39; // [esp+814h] [ebp+62h]
  uint16_t v40; // [esp+818h] [ebp+66h]
  int16_t v41; // [esp+81Ch] [ebp+6Ah]
  char *v42; // [esp+820h] [ebp+6Eh]
  int16_t v43; // [esp+824h] [ebp+72h] BYREF
  int16_t v44; // [esp+828h] [ebp+76h]
  char v45; // [esp+82Ch] [ebp+7Ah]
  _BOOL1 v46; // [esp+830h] [ebp+7Eh]

  MarkBlock_1112EC((uint8_t*)dword_192EE8);
  dword_1975C4 = (type_rec_1975C4 *)AllocateNextBlock_110D3C(dword_192EE8, 29);
  memset((int)(intptr_t)dword_1975C4, 0, 29);
  v1 = (int)(intptr_t)dword_1975C4;
  dword_1975C4->unknown12 = 0;
  *(_WORD *)v1 = 140;
  word_19B972 = -1;
  *(_WORD *)(v1 + 10) = 10;
  mapAnimFrame_19995E = 0;
  *(_WORD *)(v1 + 14) = 140;
  byte_19B995 = 1;
  *(_BYTE *)(v1 + 24) = 2;
  *(_BYTE *)(v1 + 26) = 1;
  SetPageOff_124D41();
  v2 = DrawShipDesignScreen_6C6CD();
  TogglePagesWithAudio_1077D(v2);
  CopyOffToBack_124DEC();
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  MarkPaletteChanged_1318D4(0, 255);
  SetPageOff_124D41();
  ShadeRectClipped_90006(0, 0, 639, 479);
  CopyOffToBack_124DEC();
  sub_68413();
  v3 = GetScrollThumbPos_A00F1((_WORD *)dword_1975C4);
  v4 = (int)(intptr_t)dword_1975C4;
  v45 = 1;
  v39 = 1;
  dword_1975C4->unknown6 = v3;
  v5 = *(int16_t *)(v4 + 14);
  v6 = (10 * v5 * *(uint8_t *)(v4 + 26) + 90) / *(int16_t *)(v4 + 8) / 10;
  v7 = v5 - *(int16_t *)(v4 + 6) / 2;
  v8 = shipDesignState_1927A8->listFirst;
  *(_WORD *)(v4 + 12) = v8;
  v9 = v7 - v8 * v6;
  *(_WORD *)v4 = v9;
  v10 = *(_WORD *)(v4 + 8);
  *(_WORD *)(v4 + 2) = v9;
  *(_WORD *)(v4 + 4) = v9;
  PlaceSpecialPopup_686CB(v10);
  AssignAutoFunction_1191CA(sub_65853, 3);
  ClearFields_11C2F0();
  v11 = &v38;
  v12 = 0;
  LOWORD(v13) = sub_65288(&v37, &v38);
  byte_19B994 = 0;
  while ( !v12 )
  {
    v14 = GetInput_1171AB(v9);
    v15 = GetHoverField_114177();
    v44 = v12;
    word_19B97C = -1;
    v42 = v15;
    while ( 1 )
    {
      v23 = dword_1975C4->unknown8 >= 10 ? 10 : dword_1975C4->unknown8;
      if ( v44 >= v23 || v12 )
        break;
      v9 = (int16_t)(dword_1975C4->unknown12 + v44);
      if ( (int16_t)v42 == word_192738[v44] )
        word_19B97C = v44;
      if ( v14 == word_192738[v44] )
      {
        if ( (_WORD)v9 )
        {
          v16 = sub_68613(word_18B0E0[(int16_t)v9], &v43);   /* wave 184: the result was dropped */
          v40 = v16;
          v41 = sub_66742();
          if ( word_18B0E0[(int16_t)v9] != 4 )
          {
            v36 = sub_6F11C(specialDevices_17EEE0[word_18B0E0[(int16_t)v9]].tech);
            v17 = specialDevices_17EEE0[word_18B0E0[(int16_t)v9]].tech;
            v18 = TechLevel_6E70A(currentPlayer_19999C, v17);   /* wave 182: result was dropped */
            ReduceSpaceByLevel_6E60E(
              specialDevices_17EEE0[word_18B0E0[(int16_t)v9]].space[shipDesignState_1927A8->size],
              v18,
              v36);
          }
          v19 = v41 < 8 && !v40;
          v4 = 2 * (int16_t)v9;
          v46 = v19;
          if ( *(int16_t *)((char *)word_18B090 + v4)
            && shipDesignState_1927A8->specials[designSlot_199856] != word_18B0E0[(int16_t)v9] )
          {
            CopyHString_8F6DF(0x41u, v33);
            sprintf(v34, v33, (_UNKNOWN *)(intptr_t)specialDevices_17EEE0[word_18B0E0[(int16_t)v9]].name);
LABEL_20:
            v39 = 1;
            sub_77433(v34);
            goto LABEL_37;
          }
          if ( v46 )
          {
            v4 = (int)(intptr_t)shipDesignState_1927A8;
            word_19B972 = v9;
            v12 = 1;
            shipDesignState_1927A8->specials[designSlot_199856] = word_18B0E0[(int16_t)v9];
          }
          else if ( v40 )
          {
            v4 = 2 * (int16_t)v9;
            if ( !strcmp(
                    (_UNKNOWN *)(intptr_t)specialDevices_17EEE0[*(int16_t *)((char *)word_18B0E0 + v4)].name,
                    (_UNKNOWN *)(intptr_t)specialDevices_17EEE0[v43].name) )
            {
              CopyHString_8F6DF(0x42u, v32);
              sprintf(v34, v32, (_UNKNOWN *)(intptr_t)specialDevices_17EEE0[word_18B0E0[(int16_t)v9]].name);
            }
            else
            {
              CopyHString_8F6DF(0x43u, v31);
              v29 = (uint8_t *)(intptr_t)specialDevices_17EEE0[word_18B0E0[(int16_t)v9]].name;
              if ( sub_8F8DC(*v29) )
                v20 = aAn_0;
              else
                v20 = aA_2;
              v28 = v20;
              v27 = (uint8_t *)(intptr_t)specialDevices_17EEE0[v43].name;
              if ( sub_8F8DC(*v27) )
                v21 = aAn_0;
              else
                v21 = aA_2;
              sprintf(v34, v31, v21, v27, v28, v29);
            }
            goto LABEL_20;
          }
        }
        else
        {
          v4 = designSlot_199856;
          if ( shipDesignState_1927A8->specials[designSlot_199856] > 0 )
            RemoveDesignSpecial_6B3B4(designSlot_199856);
          v12 = 1;
        }
      }
      else if ( v14 == -word_192738[v44] )
      {
        v22 = word_18B0E0[(int16_t)v9];
        if ( v22 <= 0 )
        {
          ShowHelpPage_A59A1(691);   /* 68BE9 mov eax, 2B3h */
        }
        else
        {
          v4 = 47 * v22;
          GetHelpEntryTitle_6FBEA(v30, specialDevices_17EEE0[v22].tech);
          ShowTitledMessage_A5EB2(specialDevices_17EEE0[v22].name, (int)v30);
        }
      }
LABEL_37:
      ++v44;
    }
    if ( v14 == word_199862 )
    {
      ScrollBarDown_A01C6((int16_t *)dword_1975C4);
      byte_19B994 = 0;
    }
    if ( v14 == word_199850 )
    {
      ScrollBarUp_A015D((int16_t *)dword_1975C4);
      byte_19B994 = 0;
    }
    if ( v14 == v38 || v14 == v37 )
    {
      v12 = 1;
    }
    else if ( v14 == -v38 || v14 == -v37 )
    {
      ShowHelpPage_A59A1(v14 == -v38 ? 689 : 687);   /* 68C72 2B1h / 68C83 2AFh */
    }
    ClearFields_11C2F0();
    v11 = &v38;
    LOWORD(v13) = sub_65288(&v37, &v38);
    if ( !v12 && !v39 && v45 )
    {
      v13 = sub_67E50();
      v45 = 0;
    }
    if ( !v12 )
    {
      SetPageOff_124D41();
      sub_65853();
      if ( v39 )
        v39 = v12;
      else
        v13 = (void *)TogglePagesWithAudio_1077D(0);
    }
  }
  v24 = (_WORD *)dword_1975C4;
  v25 = shipDesignState_1927A8;
  LOBYTE(v11) = *((uint8_t*)dword_1975C4 + 12);
  shipDesignState_1927A8->listFirst = (_BYTE)v11;
  v25->listThumb = *v24;
  dword_1975C4 = 0;
  ReleaseBlock_1113CC((uint8_t*)dword_192EE8);
  currentScreen_199A08 = 3;
  UpdateDesign_6E8DA(currentPlayer_19999C);
  return ClearFields_11C2F0();
}
// 689E6: conditional instruction was optimized away because cx.2!=0


//----- (00068D3D) --------------------------------------------------------
int sub_68D3D( int16_t a1, _WORD *a2, int16_t *a3, int16_t a4)
{
  int16_t v6; // dx
  int v8; // eax
  int16_t v9; // di
  int result; // eax
  int16_t v11; // ax
  char v12; // cl
  int16_t v13; // ax
  int16_t v14; // [esp+0h] [ebp-4h]

  v6 = word_18B0E0[a1];
  v8 = shipDesignState_1927A8->size;
  a4 = specialDevices_17EEE0[v6].cost[v8];
  v14 = a4;
  v9 = specialDevices_17EEE0[v6].space[v8];
  if ( v6 == 4 )
  {
    result = v14;
    *a2 = v14;
    *a3 = v9;
  }
  else
  {
    v11 = TechLevel_6E70A(currentPlayer_19999C, specialDevices_17EEE0[v6].tech);   /* wave 182: result was dropped */
    *a2 = ReduceCostByLevel_6B519(v14, v11);   /* 68DA0 movsx eax, word ptr [var_4] */
    v12 = sub_6F11C(specialDevices_17EEE0[v6].tech);
    v13 = TechLevel_6E70A(currentPlayer_19999C, specialDevices_17EEE0[v6].tech);   /* wave 182: result was dropped */
    result = ReduceSpaceByLevel_6E60E(v9, v13, v12);
    *a3 = result;
  }
  return result;
}


//----- (00068DE3) --------------------------------------------------------
int16_t sub_68DE3( int16_t a1)
{
  int16_t i; // ax
  int v4; // ecx - the index found

  v4 = -1;
  if ( dword_1975C4->unknown8 > 1 && a1 > -1 )
  {
    for ( i = 0; i < dword_1975C4->unknown8 && v4 == -1; ++i )
      if ( a1 == (int16_t)dword_192694[i].unknown0 )
        v4 = i;   /* wave 184: 68E24 mov ecx, eax */
  }
  return v4;   /* wave 184: 68E39 mov eax, ecx */
}


//----- (00068E78) --------------------------------------------------------
/* puts the chosen weapon (row of the list, 0 = none) into a slot of the design; *done = the popup closes */
void AcceptDesignWeapon_68E78(int16_t *done, int16_t row, int16_t slot)
{
  static const int16_t ammoChoices[5] = { 2, 5, 10, 15, 20 };   // 649F3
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
      ShowMessage_77423((int)message);
      return;
    }
    if ( row <= -1 )
      return;
    design->weapons[slot] = sub_69529(row);
    design->weaponCounts[slot] = 1;
    sub_67F5C(&design->weaponMods[slot]);
    design->weaponArcs[slot] = word_19B976;
    design->weaponAmmo[slot] = IsBeamWeapon_6EDAE(design->weapons[slot]) ? ammoChoices[word_19B978] : 0;
    design->weaponSpaces[slot] = CalcWeaponDamage_6EE8E(currentPlayer_19999C, design->weapons[slot], design->weaponCounts[slot],
                                                        design->weaponArcs[slot], design->weaponAmmo[slot], design->weaponMods[slot]);
    design->weaponCosts[slot] = sub_6EC74(design->weapons[slot], design->weaponCounts[slot], design->weaponArcs[slot],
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
void sub_6908A(int a1)
{
  int v2; // edi
  int16_t v3; // bx
  _BYTE *v4; // edx
  int16_t v5; // ax
  int16_t v6; // [esp+4h] [ebp-10h]
  int16_t v7; // [esp+Ch] [ebp-8h]

  memset(a1, 0, 15);
  v2 = 0;
  if ( word_19B972 > -1 )
  {
    v6 = dword_192694[word_19B972].unknown0;
    v3 = 1;
    v7 = weaponTypes_17F803[v6].tech;
    do
    {
      if ( v3 == 13 )
      {
        if ( weaponTypes_17F803[v6].type == 1 && players_197F98[currentPlayer_19999C].techs[59] == 3 )
        {
          ++v2;
          sub_66870(13);
          *(_BYTE *)(a1 + 13) = 1;
        }
        else
        {
          *(_BYTE *)(a1 + 13) = -3;
        }
      }
      else if ( ((weaponTypes_17F803[v6].flags >> v3) & 1) != 0 )
      {
        v5 = CountKnownTechPrereqs_6D048(currentPlayer_19999C, v7);   /* wave 182: result was dropped */
        v4 = (_BYTE *)(a1 + v3);
        if ( v5 < weaponMods_17FD0F[v3].unknown5 )
        {
          *v4 = -6;
        }
        else
        {
          sub_66870(v3);
          ++v2;
          *v4 = 1;
        }
      }
      else
      {
        *(_BYTE *)(a1 + v3) = -2;
      }
      ++v3;
    }
    while ( v3 < 15 );
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x66268 je epilog funkce */
}


//----- (000691A3) --------------------------------------------------------
int16_t ValidateWeaponArc_691A3(char *a1)
{
  int16_t v2; // edx
  int16_t v3; // ax

  *a1 = 0;
  v2 = 1;
  if ( word_19B972 > -1 )
  {
    v3 = sub_69529(word_19B972);
    if ( !GetWeaponType_6EFEB(v3) && word_19B976 == -1 )
    {
      v2 = 0;
      strcpy(a1, GetHString_7A990(0x44u));
    }
  }
  if ( word_19B972 < 0 || word_19B972 > dword_1975C4->unknown8 )
    word_19B972 = 0;
  return v2;
}


//----- (0006921B) --------------------------------------------------------
void TryAddDesignWeapon_6921B( int16_t a1)
{
  type_rec_192694 *v2; // edx
  type_ship_design_state *v3; // eax
  int16_t v4; // bx
  int16_t v5; // ax
  char v6; // cl
  _BOOL1 v7; // zf
  int16_t v8; // ax
  type_rec_1975C4 *v9; // ecx
  type_rec_192694 *v10; // edx
  int v11; // edx
  int16_t v12; // si
  int16_t v13; // di
  int v14; // ecx
  char v15; // bl
  int16_t v16; // ax
  char v17; // bl
  int16_t v18; // ax
  int16_t v19; // dx
  int16_t v20; // ax
  int16_t v21; // dx
  char v22; // bl
  int16_t v23; // ax
  int16_t v24; // bx
  int16_t v25; // [esp+4h] [ebp-10h]
  int16_t v26; // [esp+8h] [ebp-Ch]

  memset(shipDesignState_1927A8->listAvailable, 0, sizeof shipDesignState_1927A8->listAvailable);
  memset((int)(intptr_t)dword_192694, -1, 240);
  v2 = dword_192694;
  dword_192694->unknown0 = 0;
  v3 = shipDesignState_1927A8;
  *(_DWORD *)((uint8_t*)v2 + 2) = 99999;
  v3->listAvailable[0] = 1;
  v4 = 1;
  dword_1975C4->unknown8 = 1;
  while ( 1 )
  {
    if ( v4 >= 40 )
    {
LABEL_26:
      sub_68177();
      v12 = 1;
      v13 = 0;
      while ( v12 < dword_1975C4->unknown8 )
      {
        v14 = (int16_t)dword_192694[v12].unknown0;
        if ( IsBeamWeapon_6EDAE(dword_192694[v12].unknown0) )
        {
          v15 = sub_6F11C(weaponTypes_17F803[v14].tech);
          v16 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[v14].tech);   /* wave 182: result was dropped */
          v25 = ReduceSpaceByLevel_6E60E(weaponTypes_17F803[v14].space, v16, v15);
          v17 = sub_6F11C(weaponTypes_17F803[v14].tech);
          v18 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[v14].tech);   /* wave 182: result was dropped */
          v19 = v18;
          v20 = sub_6F1CC(2u);
          v21 = ReduceSpaceByLevel_6E60E(v20, v19, v17);
        }
        else
        {
          v22 = sub_6F11C(weaponTypes_17F803[v14].tech);
          v23 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[v14].tech);   /* wave 182: result was dropped */
          v25 = ReduceSpaceByLevel_6E60E(weaponTypes_17F803[v14].space, v23, v22);
          v21 = 0;
        }
        v24 = v21 + v25 + *(_WORD *)((uint8_t*)shipDesignState_1927A8 + 237);
        if ( shipDesignState_1927A8->weapons[designSlot_199856] > 0 )
          v24 -= *(_WORD *)((uint8_t*)shipDesignState_1927A8 + 4 * designSlot_199856 + 141);
        if ( v24 <= shipDesignState_1927A8->space )
          ++v13;
        ++v12;
      }
      if ( !v13 )
        strcpy((char *)&textBuffer_18FF78, GetHString_7A990(0x45u));
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x66268 je epilog funkce */
    }
    shipDesignState_1927A8->listAvailable[v4] = 0;
    v26 = weaponTypes_17F803[v4].tech;
    if ( players_197F98[a1].techs[v26] == 3 )
      break;
LABEL_24:
    ++v4;
  }
  if ( v4 <= -1 )
  {
LABEL_23:
    if ( dword_1975C4->unknown8 >= 40 )
      goto LABEL_26;
    goto LABEL_24;
  }
  v5 = GetWeaponType_6EFEB(v4);
  v6 = 0;
  if ( v5 )
  {
    if ( (uint16_t)v5 <= 2u )
    {
      v7 = byte_181751 == 0;
    }
    else
    {
      if ( (uint16_t)v5 > 3u )
      {
        if ( (uint16_t)v5 > 5u || !byte_181753 || weaponTypes_17F803[v4].unknown8 == 39 && sub_666F5() )
        {
LABEL_18:
          if ( v6 )
          {
            v8 = techs_17E079[v26].field;
            v9 = dword_1975C4;
            v10 = dword_192694;
            dword_192694[dword_1975C4->unknown8].unknown0 = v4;
            *(_DWORD *)((uint8_t*)v10 + 6 * v9->unknown8 + 2) = techFields_17D904[v8].cost;
            v11 = 2 * designSlot_199856 + ((int)(intptr_t)shipDesignState_1927A8);
            if ( *(int16_t *)(v11 + 53) > 0 && *(int16_t *)(v11 + 53) == v4 )
              word_19B972 = v9->unknown8;
            ++dword_1975C4->unknown8;
          }
          goto LABEL_23;
        }
LABEL_17:
        v6 = 1;
        goto LABEL_18;
      }
      v7 = byte_181752 == 0;
    }
  }
  else
  {
    v7 = byte_181750 == 0;
  }
  if ( v7 )
    goto LABEL_18;
  goto LABEL_17;
}
// 692D5: conditional instruction was optimized away because bx.2<28


//----- (00069529) --------------------------------------------------------
int16_t sub_69529( int16_t a1)
{
  return dword_192694[a1].unknown0;
}


//----- (0006953B) --------------------------------------------------------
int sub_6953B( int16_t a1)
{
  char v1; // dl

  v1 = 0;
  if ( a1 > -1 )
    v1 = IsBeamWeapon_6EDAE(dword_192694[a1].unknown0);
  return sub_6F5C1(dword_1975C4->unknown8, word_19B96C, word_19B96E, v1);
}


//----- (00069583) --------------------------------------------------------
void ChooseWeaponArc_69583()
{
  int16_t v1_w; // low word of v1
  type_rec_1975C4 *v0; // eax
  int v2; // eax
  _WORD *v3; // eax
  int16_t v4; // ax
  int v5; // ebx
  int v6; // ecx
  int16_t v7; // dx
  int v8; // ebx
  int64_t v9; // rax
  int16_t v10; // dx
  int16_t v11; // si
  int16_t v12; // bx
  int v13 = 0; // eax
  int16_t i; // dx
  _BOOL2 v15; // bx
  int16_t v16; // ax
  uint16_t v17 = 0; // edx
  int v18 = 0; // eax
  int16_t j; // ax
  int16_t v20; // ax
  int16_t v21; // ax
  int16_t v22 = 0; // eax
  int16_t v23; // ax
  int16_t k; // ax
  char v25[1332]; // [esp+0h] [ebp-83Eh] BYREF
  char v26[200]; // [esp+534h] [ebp-30Ah] BYREF
  char v27[200]; // [esp+5FCh] [ebp-242h] BYREF
  char v28[200]; // [esp+6C4h] [ebp-17Ah] BYREF
  char v29[30]; // [esp+78Ch] [ebp-B2h] BYREF
  char v30[30]; // [esp+7AAh] [ebp-94h] BYREF
  char v31[30]; // [esp+7C8h] [ebp-76h] BYREF
  char v32[30]; // [esp+7E6h] [ebp-58h] BYREF
  int v33; // [esp+804h] [ebp-3Ah]
  _BYTE v34[100]; // [esp+824h] [ebp-1Ah] BYREF
  static const uint8_t ammoChoices[5] = { 2, 5, 10, 15, 20 };   // 649FD
  int v37; // [esp+890h] [ebp+52h]
  int16_t v38; // [esp+894h] [ebp+56h] BYREF
  int16_t v39; // [esp+898h] [ebp+5Ah]
  uint16_t v40; // [esp+89Ch] [ebp+5Eh]
  char *v41; // [esp+8A0h] [ebp+62h]
  int16_t v42; // [esp+8A4h] [ebp+66h] BYREF
  uint16_t v43; // [esp+8A8h] [ebp+6Ah]
  int16_t v44; // [esp+8ACh] [ebp+6Eh]
  int v45; // [esp+8B0h] [ebp+72h] BYREF
  int v46; // [esp+8B4h] [ebp+76h] BYREF
  int16_t v47; // [esp+8B8h] [ebp+7Ah] BYREF
  char v48; // [esp+8BCh] [ebp+7Eh]

  strcpy(v29, GetHString_7A990(0x46u));
  strcpy(v30, GetHString_7A990(0x47u));
  strcpy(v31, GetHString_7A990(0x48u));
  strcpy(v32, GetHString_7A990(0x49u));
  v33 = dword_1791DC;
  MarkBlock_1112EC((uint8_t*)dword_192EE8);
  dword_1975C4 = (type_rec_1975C4 *)AllocateNextBlock_110D3C(dword_192EE8, 29);
  memset((int)(intptr_t)dword_1975C4, 0, 29);
  word_19B972 = -1;
  word_19B976 = 0;
  mapAnimFrame_19995E = 0;
  byte_19B995 = 1;
  byte_19B994 = 0;
  v0 = dword_1975C4;
  v1_w = designSlot_199856;
  dword_1975C4->unknown12 = 0;
  v0->unknown20[4] = 3;
  SetPageOff_124D41();
  v2 = DrawShipDesignScreen_6C6CD();
  TogglePagesWithAudio_1077D(v2);
  CopyOffToBack_124DEC();
  memset(word_18B0E0, 0, sizeof(word_18B0E0));
  v38 = 0;
  TryAddDesignWeapon_6921B(currentPlayer_19999C);
  v48 = 1;
  if ( dword_1975C4->unknown8 > 1 )
    qsort((int)(intptr_t)dword_192694, dword_1975C4->unknown8, 6, sub_69E59);   /* vlna 84: komparator z asm */
  sub_6828D();
  v3 = (_WORD *)dword_1975C4;
  dword_1975C4->unknown10 = 10;
  v3[7] = 120;
  v4 = GetScrollThumbPos_A00F1(v3);
  v5 = (int)(intptr_t)dword_1975C4;
  dword_1975C4->unknown6 = v4;
  *(_WORD *)(v5 + 2) = -1;
  v6 = 479;
  v7 = *(_WORD *)(v5 + 14);
  *(_BYTE *)(v5 + 26) = 1;
  word_199972 = 0;
  *(_WORD *)v5 = v7 - v4 / 2;
  ResetWindow_128BE7();
  DisableClipping_12B65C();
  sub_133237();
  v8 = 639;
  MarkPaletteChanged_1318D4(0, 255);
  SetPageOff_124D41();
  ShadeRectClipped_90006(0, 0, 639, 479);
  CopyOffToBack_124DEC();
  ClearFields_11C2F0();
  sub_64B94((int)&v42, (int)&v47, 639);
  HIDWORD(v9) = 1;
  AssignAutoFunction_1191CA(DrawChooseWeaponArc_65CFA, 1);
  sub_6667C();
  sub_67FFC(v1_w);
  v40 = 1;
  LODWORD(v9) = sub_6953B(designSlot_199856);
  while ( 1 )
  {
    if ( (_WORD)v38 )
    {
      dword_1975C4 = 0;
      ReleaseBlock_1113CC((uint8_t*)dword_192EE8);
      DeactivateAutoFunction_119281();
      ClearFields_11C2F0();
      currentScreen_199A08 = 3;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x68D30 je epilog funkce */
    }
    v10 = GetInput_1171AB(v6);
    v11 = v10;
    v41 = GetHoverField_114177();
    if ( v10 == v47 || v10 == v42 )
    {
      v38 = 1;
    }
    else if ( v10 == -v47 )
    {
      ShowHelpPage_A59A1(688);   /* 697D3 mov eax, 2B0h */
    }
    if ( word_19B972 > -1 )
    {
      v12 = 0;
      v13 = GetWeaponType_6EFEB(dword_192694[word_19B972].unknown0);
      v43 = v13;
      do
      {
        if ( v43 || v11 != word_1991DE[v12] )
        {
          if ( v43 != 1 && v43 != 2 || v11 != word_1991D4[v12] )
            goto LABEL_24;
          if ( !byte_19B980[v12] )
          {
            CopyHString_8F6DF(0x4Cu, v27);
            sprintf(v34, v27, ammoChoices[v12]);
            goto LABEL_23;
          }
          word_19B976 = 16;
          word_19B978 = v12;
        }
        else
        {
          if ( !byte_19B980[v12] )
          {
            CopyHString_8F6DF(0x4Bu, v26);
            sprintf(v34, v26, &v29[30 * v12]);
LABEL_23:
            ShowMessage_77423((int)v34);
            goto LABEL_24;
          }
          word_19B976 = 1 << v12;
        }
LABEL_24:
        ++v12;
      }
      while ( v12 < 5 );
    }
    if ( v11 == word_199842 )
    {
      byte_181750 = byte_181750 == 0;
    }
    else if ( v11 == word_199846 )
    {
      byte_181751 = byte_181751 == 0;
    }
    else if ( v11 == word_199844 )
    {
      byte_181752 = byte_181752 == 0;
    }
    else if ( v11 == word_199840 )
    {
      byte_181753 = byte_181753 == 0;
    }
    for ( i = 1; i < 15; ++i )
    {
      v37 = word_1991E8[i];
      v37 = -v37;
      if ( v11 == v37 )
      {
        sub_67BC7(i);
      }
      else if ( v11 == word_1991E8[i] && byte_19B985[i] == 1 )
      {
        v15 = word_1991B6[i] == 0;
        word_1991B6[i] = v15;
        if ( i == 1 && v15 )
        {
          word_1991BA = 0;
        }
        else if ( i == 2 && word_1991BA )
        {
          word_1991B8 = 0;
        }
      }
    }
    v6 = (int)&v45;
    v8 = (int)&v46;
    v16 = sub_67E9C((int16_t)v41, v11, &v46, &v45);
    word_19B97C = v46;
    if ( v16 )
    {
      if ( v16 == 1 )
      {
        v20 = dword_192694[(int16_t)v45].unknown0;
        if ( v20 <= 0 )
        {
          ShowHelpPage_A59A1(690);   /* 69B64 mov eax, 2B2h */
        }
        else
        {
          v8 = 28 * v20;
          GetHelpEntryTitle_6FBEA(v25, weaponTypes_17F803[v20].tech);
          ShowTitledMessage_A5EB2(*(int *)(dseg + 0x7803 + (v8)), (int)v25);
        }
      }
    }
    else
    {
      if ( !(_WORD)v45 )
      {
        v38 = 1;
        word_19B976 = 0;
        word_19B966 = 0;
        word_19B972 = 0;
      }
      if ( (int16_t)v45 <= -1 || word_19B972 == (int16_t)v45 )
      {
        v8 = v1_w;
        AcceptDesignWeapon_68E78(&v38, word_19B972, v1_w);
      }
      else
      {
        word_19B972 = v45;
        v17 = dword_192694[(int16_t)v45].unknown0;
        v6 = v17;
        if ( (int16_t)v17 == -1 )
        {
          v38 = 1;
        }
        else
        {
          v8 = 2 * v1_w;
          if ( *(int16_t *)((uint8_t*)shipDesignState_1927A8 + v8 + 53) > 0 && v17 == *(_WORD *)((uint8_t*)shipDesignState_1927A8 + v8 + 53) )
          {
            sub_67FFC(designSlot_199856);
          }
          else
          {
            v8 = 30;
            v18 = GetWeaponType_6EFEB(v17);
            v6 = v18;
            word_19B966 = 0;
            memset(word_1991B6, 0, 30);
            if ( (_WORD)v6 )
              word_19B976 = 16;
            else
              word_19B976 = 1;
            word_19B978 = Hook150_CodeWord(0x69AC6, 1);
            word_19B966 = 0;
            for ( j = 1; j < 15; ++j )
            {
              if ( word_1991B6[j] == 1 )
              {
                LOBYTE(v6) = j;
                word_19B966 |= 1 << j;
              }
            }
            sub_6953B(word_19B972);
          }
        }
      }
    }
    HIDWORD(v9) = 0;
    do
    {
      LODWORD(v9) = SWORD2(v9);
      if ( v11 == word_1991E8[SWORD2(v9)] && (uint8_t)byte_19B985[SWORD2(v9)] > 0xF8u )
        sub_67CCF(v9);
      ++HIDWORD(v9);
    }
    while ( SWORD2(v9) < 15 );
    if ( v11 == word_19B97E )
    {
      if ( word_19B972 == -1 )
      {
        LODWORD(v9) = GetHString_7A990(0x4Eu);
LABEL_80:
        LOWORD(v9) = ShowMessage_77423(v9);
        goto LABEL_81;
      }
      HIDWORD(v9) = (int)(intptr_t)dword_192694;
      LOWORD(v9) = GetWeaponType_6EFEB(dword_192694[word_19B972].unknown0);
      if ( (_WORD)v9 == 3 || (_WORD)v9 == 4 || (_WORD)v9 == 5 )
      {
        CopyHString_8F6DF(0x4Fu, v28);
        v21 = sub_69529(word_19B972);
        v9 = sprintf(v34, v28, WEAPON_NAME(0x7803, v21));
        LODWORD(v9) = v34;
        goto LABEL_80;
      }
    }
LABEL_81:
    if ( v11 == word_199842 || v11 == word_199846 || v11 == word_199844 || v11 == word_199840 )
    {
      v22 = dword_1975C4->unknown8;
      v39 = v22;
      if ( word_19B972 <= -1 )
      {
        v44 = -1;
      }
      else
      {
        HIDWORD(v9) = 6 * word_19B972;
        WORD1(v9) = HIWORD(((int)(intptr_t)dword_192694));
        LOWORD(v9) = *(_WORD *)((uint8_t*)dword_192694 + HIDWORD(v9));
        v44 = v9;
      }
      TryAddDesignWeapon_6921B(currentPlayer_19999C);
      if ( dword_1975C4->unknown8 > 0 )
      {
        v6 = (int)sub_69E59;
        v8 = 6;
        HIDWORD(v9) = dword_1975C4->unknown8;
        qsort((int)(intptr_t)dword_192694, HIDWORD(v9), 6, sub_69E59);   /* vlna 84: komparator z asm */
        if ( dword_1975C4->unknown8 >= 10 )
        {
          HIDWORD(v9) = dword_1975C4->unknown12 + 10;
          LODWORD(v9) = dword_1975C4->unknown8;
          if ( (int)v9 < SHIDWORD(v9) )
          {
            LODWORD(v9) = v9 - 10;
            if ( (int)v9 <= 0 )
              LODWORD(v9) = 0;
            HIDWORD(v9) = v9;
            dword_1975C4->unknown12 = v9;
          }
        }
        else
        {
          dword_1975C4->unknown12 = 0;
        }
      }
      v23 = sub_68DE3(v44);   /* wave 184: the result was dropped */
      word_19B972 = v23;
      if ( (uint16_t)dword_1975C4->unknown8 != (_WORD)v39 )
      {
        sub_6667C();
        v48 = 1;
      }
      sub_6953B(word_19B972);
      sub_6828D();
    }
    if ( v11 == word_19B968 )
    {
      byte_19B994 = 0;
      LOWORD(v9) = ScrollBarDown_A01C6((int16_t *)dword_1975C4);
    }
    if ( v11 == word_19B970 )
    {
      byte_19B994 = 0;
      LOWORD(v9) = ScrollBarUp_A015D((int16_t *)dword_1975C4);
    }
    if ( v11 == word_199848 )
    {
      HIDWORD(v9) = word_19B972;
      v8 = v1_w;
      AcceptDesignWeapon_68E78(&v38, word_19B972, v1_w);
    }
    if ( !(_WORD)v38 )
    {
      word_19B966 = 0;
      for ( k = 1; k < 15; ++k )
      {
        v8 = k;
        if ( word_1991B6[k] == 1 )
        {
          LOBYTE(v6) = k;
          word_19B966 |= 1 << k;
        }
      }
      ClearFields_11C2F0();
      HIDWORD(v9) = &v47;
      sub_64B94((int)&v42, (int)&v47, v8);
    }
    if ( !(_WORD)v38 && !v40 && v48 )
    {
      LODWORD(v9) = sub_67E50();
      v48 = 0;
    }
    if ( !(_WORD)v38 )
    {
      SetPageOff_124D41();
      DrawChooseWeaponArc_65CFA();
      if ( v40 )
        v40 = 0;
      else
        LODWORD(v9) = TogglePagesWithAudio_1077D(v9);
    }
  }
}


//----- (00069E2F) --------------------------------------------------------
int DrawFrameRect_69E2F( int16_t a1, int16_t a2, int16_t a3, int16_t a4, int16_t a5, int16_t a6)
{
  return DrawFrame_1297C3(a1, a2, a3 - a1 + 1, a4 - a2 + 1, a5, a6);
}


//----- (00069E59) --------------------------------------------------------
int sub_69E59(int a1, int a2)
{
  return *(_DWORD *)(a2 + 2) - *(_DWORD *)(a1 + 2);
}


//----- (00069E62) --------------------------------------------------------
static int16_t AddDesignArea(int16_t x, int16_t y, int16_t right, int16_t bottom)
{
  return AddHiddenField_11438B(x, y, right, bottom, &byte_1791EB, 41);
}

static int16_t AddDesignButton(int16_t x, int16_t y, type_flic_header *picture, const void *key)
{
  return (uint16_t)AddButtonField_1151B0(x, y, (int)&byte_1791EB, picture, (_BYTE *)key, 40);
}

static int16_t CalcSpaceOfMoreWeapons(const type_ship_design_state *state, int slot)
{
  return CalcWeaponDamage_6EE8E(currentPlayer_19999C, state->weapons[slot], state->weaponCounts[slot] + 1,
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
int16_t GetWeaponModDamageBonus_6A406( int16_t result, _WORD *a2, _WORD *a3)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int16_t v15; // [esp+0h] [ebp-4h]

  v15 = result;
  *a2 = 0;
  *a3 = 0;
  if ( (result & 0x4000) != 0 )
  {
    v3 = sub_8E94D(0x4000, 15);
    *a2 += weaponMods_17FD0F[v3].unknown6;
    result = weaponMods_17FD0F[v3].unknown8;
    *a3 += result;
  }
  if ( (v15 & 8) != 0 )
  {
    v4 = sub_8E94D(8, 15);
    *a2 += weaponMods_17FD0F[v4].unknown6;
    result = weaponMods_17FD0F[v4].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x10) != 0 )
  {
    v5 = sub_8E94D(16, 15);
    *a2 += weaponMods_17FD0F[v5].unknown6;
    result = weaponMods_17FD0F[v5].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x20) != 0 )
  {
    v6 = sub_8E94D(32, 15);
    *a2 += weaponMods_17FD0F[v6].unknown6;
    result = weaponMods_17FD0F[v6].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x40) != 0 )
  {
    v7 = sub_8E94D(64, 15);
    *a2 += weaponMods_17FD0F[v7].unknown6;
    result = weaponMods_17FD0F[v7].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x80u) != 0 )
  {
    v8 = sub_8E94D(128, 15);
    *a2 += weaponMods_17FD0F[v8].unknown6;
    result = weaponMods_17FD0F[v8].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x100) != 0 )
  {
    v9 = sub_8E94D(256, 15);
    *a2 += weaponMods_17FD0F[v9].unknown6;
    result = weaponMods_17FD0F[v9].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x200) != 0 )
  {
    v10 = sub_8E94D(512, 15);
    *a2 += weaponMods_17FD0F[v10].unknown6;
    result = weaponMods_17FD0F[v10].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x400) != 0 )
  {
    v11 = sub_8E94D(1024, 15);
    *a2 += weaponMods_17FD0F[v11].unknown6;
    result = weaponMods_17FD0F[v11].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x800) != 0 )
  {
    v12 = sub_8E94D(2048, 15);
    *a2 += weaponMods_17FD0F[v12].unknown6;
    result = weaponMods_17FD0F[v12].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x1000) != 0 )
  {
    v13 = sub_8E94D(4096, 15);
    *a2 += weaponMods_17FD0F[v13].unknown6;
    result = weaponMods_17FD0F[v13].unknown8;
    *a3 += result;
  }
  if ( (v15 & 0x2000) != 0 )
  {
    v14 = sub_8E94D(0x2000, 15);
    *a2 += weaponMods_17FD0F[v14].unknown6;
    result = weaponMods_17FD0F[v14].unknown8;
    *a3 += result;
  }
  return result;
}


//----- (0006A636) --------------------------------------------------------
int16_t GetWeaponMountMultiplier_6A636( int16_t result, _WORD *a2, _WORD *a3)
{
  int v3; // eax
  int v4; // eax

  *a2 = 100;
  *a3 = 100;
  if ( (result & 2) != 0 )
  {
    v3 = 2;
  }
  else
  {
    if ( (result & 4) == 0 )
      return result;
    v3 = 4;
  }
  v4 = sub_8E94D(v3, 15);
  *a2 += weaponMods_17FD0F[v4].unknown6;
  result = weaponMods_17FD0F[v4].unknown8;
  *a3 += result;
  return result;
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
    if ( weaponTypes_17F803[weapon->type].type == 2 || IsBeamWeapon_6EDAE(weapon->type) && (weapon->arc & 0xF) == 0 )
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
      int16_t space = CalcWeaponDamage_6EE8E(currentPlayer_19999C, state->weapons[row], 1, state->weaponArcs[row],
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
  sub_6603E();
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
      sub_68755();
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
      ChooseWeaponArc_69583();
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
  byte_19B995 = 1;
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
    word_1999BC = (uint16_t)GetHoverField_114177();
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
      state->weaponCosts[i] = sub_6EC74(state->weapons[i], state->weaponCounts[i], state->weaponArcs[i],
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
      state->weaponSpaces[i] = CalcWeaponDamage_6EE8E(currentPlayer_19999C, state->weapons[i], state->weaponCounts[i],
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
    more = word_1991D2 > 0;
    half = !more && word_1991BA > 0;
    more |= !half && word_1991B8 > 0;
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
  dword_192694 = (type_rec_192694 *)AllocateNextBlock_110D3C(dword_192EE8, 40 * sizeof *dword_192694);
  GetTechDescLbxName_6F23C(lbxName);
  for ( i = 0; i < 39; ++i )
  {
    dword_19269C[i] = (int)(intptr_t)LbxReloadNextRecords_126C37(lbxName, 1, (uint8_t *)dword_192EE8, i, 1u, 100);
    ServiceAudioTick_FE8BE(0);
  }
  for ( i = 0; i < 40; ++i )
  {
    dword_18B130[i] = (int)(intptr_t)LbxReloadNextRecords_126C37(lbxName, 3, (uint8_t *)dword_192EE8, i, 1u, 100);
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
int16_t sub_6D1B4( int16_t a1, int16_t a2, int16_t a3, int16_t a4)
{
  int v6; // ecx
  int16_t v7; // ax
  int v8; // ecx
  int v9; // ecx
  int v10; // ecx
  int16_t v11; // ax
  int16_t v12; // si
  int16_t v14; // [esp+0h] [ebp-10h] BYREF
  int16_t v15; // [esp+4h] [ebp-Ch] BYREF
  int16_t v16; // [esp+8h] [ebp-8h]
  int16_t v17; // [esp+Ch] [ebp-4h] BYREF

  v16 = a2;
  v6 = a1;
  v7 = 0;
  v8 = weaponTypes_17F803[v6].space;
  if ( a3 < 0xAu )
  {
    if ( a3 >= 2u )
    {
      if ( a3 <= 2u )
      {
        v7 = 10;
      }
      else if ( a3 == 5 )
      {
        v7 = 20;
      }
    }
  }
  else if ( a3 <= 0xAu )
  {
    v7 = 30;
  }
  else if ( a3 >= 0xFu )
  {
    if ( a3 <= 0xFu )
    {
      v7 = 35;
    }
    else if ( a3 == 20 )
    {
      v7 = 40;
    }
  }
  v9 = v7 + v8;
  GetWeaponMountMultiplier_6A636(a4, &v17, &v15);
  v10 = v9 * v15 / 100;
  v11 = weaponTypes_17F803[a1].type;
  if ( weaponTypes_17F803[a1].type )
  {
    v12 = 0;
  }
  else
  {
    if ( (v16 & 2) != 0 || (v16 & 4) != 0 )
    {
      v11 = 25;
    }
    else if ( (v16 & 0x10) != 0 )
    {
      v11 = 50;
    }
    v12 = v11;
  }
  GetWeaponModDamageBonus_6A406(a4, &v17, &v14);
  return v10 * (v14 + v12 + 100) / 100;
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
    Print_1212B3(270, y, TEXT32(dword_19269C[device]));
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
  mapAnimFrame_19995E += byte_19B995;
  result = -byte_19B995;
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
  byte_19B995 = -byte_19B995;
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
int sub_6EC74( int16_t a1, int16_t a2, int16_t a3, uint16_t a4, int16_t a5)
{
  int v6; // esi
  int16_t v7 = 0; // eax
  int v8; // esi
  int v9; // esi
  int16_t v10; // ax
  int16_t v11; // cx
  int16_t v12; // ebx
  int16_t v13; // ax
  int16_t v15; // [esp+0h] [ebp-14h] BYREF
  int16_t v16; // [esp+4h] [ebp-10h] BYREF
  int16_t v17; // [esp+8h] [ebp-Ch] BYREF
  int16_t v18; // [esp+Ch] [ebp-8h]
  int16_t v19; // [esp+10h] [ebp-4h]

  v19 = a2;
  v18 = a3;
  v6 = weaponTypes_17F803[a1].unknown16;
  if ( GetWeaponType_6EFEB(a1) == 1 )
  {
    v7 = 0;
    if ( a4 < 0xAu )
    {
      if ( a4 >= 2u )
      {
        if ( a4 <= 2u )
        {
          v7 = 10;
        }
        else if ( a4 == 5 )
        {
          v7 = 20;
        }
      }
    }
    else if ( a4 <= 0xAu )
    {
      v7 = 30;
    }
    else if ( a4 >= 0xFu )
    {
      if ( a4 <= 0xFu )
      {
        v7 = 35;
      }
      else if ( a4 == 20 )
      {
        v7 = 40;
      }
    }
    v7 = v7;
  }
  else
  {
    v7 = 0;
  }
  v8 = v7 + v6;
  GetWeaponMountMultiplier_6A636(a5, &v17, &v15);
  v9 = v8 * v17 / 100;
  v10 = weaponTypes_17F803[a1].type;
  if ( weaponTypes_17F803[a1].type )
  {
    v11 = 0;
  }
  else
  {
    if ( (v18 & 2) != 0 || (v18 & 4) != 0 )
    {
      v10 = 25;
    }
    else if ( (v18 & 0x10) != 0 )
    {
      v10 = 50;
    }
    v11 = v10;
  }
  GetWeaponModDamageBonus_6A406(a5, &v16, &v15);
  v12 = v19 * (v9 * (v16 + v11 + 100) / 100);
  v13 = TechLevel_6E70A(currentPlayer_19999C, weaponTypes_17F803[a1].tech);   /* wave 182: result was dropped */
  return ReduceCostByLevel_6B519(v12, v13);
}


//----- (0006EDAE) --------------------------------------------------------
_BOOL2 IsBeamWeapon_6EDAE( int16_t a1)
{
  return weaponTypes_17F803[a1].type == 1;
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
int CalcWeaponDamage_6EE8E(int16_t a1, int16_t a2, int16_t a3, int16_t a4, uint16_t a5, int16_t a6)
{
  int v7; // ecx
  int16_t v8 = 0; // eax
  int v9; // ecx
  int v10; // ecx
  uint16_t v11; // eax
  int16_t v12; // ecx
  char v13; // bl
  int16_t v14; // ax
  int v15; // ecx
  int16_t v17; // [esp+0h] [ebp-18h]
  int16_t v18; // [esp+4h] [ebp-14h] BYREF
  int16_t v19; // [esp+8h] [ebp-10h]
  int16_t v20; // [esp+Ch] [ebp-Ch]
  int16_t v21; // [esp+10h] [ebp-8h] BYREF
  int16_t v22; // [esp+14h] [ebp-4h] BYREF

  v17 = a1;   /* wave 181: v17 saved by the prologue (push eax) */
  v20 = a4;
  v7 = weaponTypes_17F803[a2].space;
  if ( GetWeaponType_6EFEB(a2) == 1 )
  {
    v8 = 0;
    if ( a5 < 0xAu )
    {
      if ( a5 >= 2u )
      {
        if ( a5 <= 2u )
        {
          v8 = 10;
        }
        else if ( a5 == 5 )
        {
          v8 = 20;
        }
      }
    }
    else if ( a5 <= 0xAu )
    {
      v8 = 30;
    }
    else if ( a5 >= 0xFu )
    {
      if ( a5 <= 0xFu )
      {
        v8 = 35;
      }
      else if ( a5 == 20 )
      {
        v8 = 40;
      }
    }
    v8 = v8;
  }
  else
  {
    v8 = 0;
  }
  v9 = v8 + v7;
  GetWeaponMountMultiplier_6A636(a6, &v21, &v18);
  v10 = v9 * v18 / 100;
  v11 = 28 * a2;
  v11 = weaponTypes_17F803[a2].type;
  if ( v11 )
  {
    v19 = 0;
  }
  else
  {
    if ( (v20 & 2) != 0 || (v20 & 4) != 0 )
    {
      v11 = 25;
    }
    else if ( (v20 & 0x10) != 0 )
    {
      v11 = 50;
    }
    v19 = v11;
  }
  GetWeaponModDamageBonus_6A406(a6, &v21, &v22);
  v12 = v10 * (v22 + v19 + 100) / 100;
  v13 = sub_6F11C(weaponTypes_17F803[a2].tech);
  v14 = TechLevel_6E70A(v17, weaponTypes_17F803[a2].tech);   /* wave 182: result was dropped */
  v15 = a3 * ReduceSpaceByLevel_6E60E(v12, v14, v13);
  if ( v15 <= 1 )
    return 1;
  else
    return v15;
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
      strcat(text, TEXT32(weaponMods_17FD0F[i].name));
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
int16_t sub_6F1CC( int16_t a1)
{
  int16_t v1; // edx

  v1 = 0;
  if ( a1 >= 0xAu )
  {
    if ( a1 <= 0xAu )
      return 30;
    if ( a1 >= 0xFu )
    {
      if ( a1 <= 0xFu )
        return 35;
      if ( a1 != 20 )
        return 0;
      return 40;
    }
    return v1;
  }
  if ( a1 < 2u )
    return v1;
  if ( a1 <= 2u )
    return 10;
  if ( a1 == 5 )
    return 20;
  return 0;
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


