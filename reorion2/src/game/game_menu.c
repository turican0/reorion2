#include <stdarg.h>
#include "orion_common.h"

/* game menu, save/load screens, main menu, credits (0x7D061 - 0x822AF) */

//----- (0007D061) --------------------------------------------------------
int DrawSaveSlotList_7D061(_WORD *a1, _WORD *a2)
{
  int *v2; // eax
  int v3; // eax
  int v4; // eax
  uint16_t v5; // dx
  int v6; // eax
  int v7; // eax
  int16_t v8; // dx
  int16_t v9; // si
  int v10; // eax
  int v11; // eax
  int v12; // edx
  _WORD *v13; // eax
  int16_t v14; // ax
  int16_t *v15; // ebx
  int v16; // eax
  int v17; // eax
  int16_t v18; // cx
  int v19; // eax
  int16_t v20; // dx
  int v21; // esi
  char v22; // al
  int16_t v23; // dx
  int16_t v24; // bx
  int v25; // esi
  int v26; // esi
  char v27; // al
  int16_t v28; // ax
  uint16_t v29; // dx
  int v30; // esi
  int v31; // edi
  int16_t v32; // dx
  int16_t v33; // bx
  int16_t v34; // ax
  int16_t v35; // dx
  int v36; // eax
  int v37; // ebx
  int16_t v38; // dx
  int result; // eax
  char v42[8]; // [esp+8h] [ebp-40h] BYREF
  char v43[8]; // [esp+10h] [ebp-38h] BYREF
  int v44; // [esp+18h] [ebp-30h]
  int v45; // [esp+1Ch] [ebp-2Ch]
  int v46; // [esp+20h] [ebp-28h]
  int v47; // [esp+24h] [ebp-24h]
  int v48; // [esp+28h] [ebp-20h]
  int v49; // [esp+2Ch] [ebp-1Ch]
  int v50; // [esp+30h] [ebp-18h]
  int v51; // [esp+34h] [ebp-14h]
  int v52; // [esp+38h] [ebp-10h]
  int v53; // [esp+3Ch] [ebp-Ch]
  int v54; // [esp+40h] [ebp-8h]
  int v55; // [esp+44h] [ebp-4h]

  v55 = 2;
  word_19C05C = -1000;
  word_19C060 = -1000;
  if ( word_199830 )
  {
    if ( (uint16_t)word_199830 <= 1u )
    {
      v7 = dword_19C044;
      v8 = *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 32);
      word_19983C = 144;
      *a1 = v8;
      word_19983A = 25;
      v10 = *(_DWORD *)(v7 + 32);
      v9 = 0;
      LOWORD(v10) = *(_WORD *)(v10 + 2);
      v52 = 0;
      *a2 = v10;
      do
      {
        LOWORD(v10) = word_19983C;
        v11 = v10 + 26;
        v47 = v11;
        LOWORD(v11) = word_19983A;
        v12 = v11 + 41 + v52;
        v13 = (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 36);
        v46 = v12;
        v14 = AddHiddenField_11438B(v47, v12, *v13 + v47, v13[1] + v12, &unk_179597, 40);
        v44 = 2 * v9;
        *(_WORD *)(v44 + dword_19C038 + 82) = v14;
        LOWORD(v12) = AddHiddenField_11438B(
                        v47 + 23,
                        v12,
                        v47 + 217,
                        *(_WORD *)(*(_DWORD *)(dword_19C044 + 36) + 2) + v46,
                        &unk_179597,
                        41);
        v10 = v44 + dword_19C038;
        v52 += 17;
        ++v9;
        *(_WORD *)(v44 + dword_19C038 + 580) = v12;
      }
      while ( v9 < 13 );
      *(_WORD *)(dword_19C038 + 108) = (uint16_t)AddButtonField_1151B0(
                                                           word_19983C + 97,
                                                           word_19983A + 338,
                                                           (int)&unk_179597,
                                                           (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 40),
                                                           &aNsqoA[5],
                                                           40);
    }
    else if ( (uint16_t)word_199830 <= 3u )
    {
      if ( currentScreen_199A08 == 10 )
      {
        v15 = (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 44);
        word_19983C = (640 - *v15) / 2;
        word_19983A = (480 - v15[1]) / 2;
      }
      else
      {
        word_19983C = 144;
        word_19983A = 25;
      }
      v16 = dword_19C044;
      if ( word_199830 == 2 )
      {
        *a1 = *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 44);
        v17 = *(_DWORD *)(v16 + 44);
      }
      else
      {
        *a1 = *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 56);
        v17 = *(_DWORD *)(v16 + 56);
      }
      *a2 = *(_WORD *)(v17 + 2);
      sub_7D954(dword_19C038 + 170);   /* vlna 111: asm `mov eax, dword_194038; add eax, 0AAh` */
      sub_7E6C1(v55, v42, v43);
      v18 = 0;
      SetFontColors3_120F07((int)v43);
      do
      {
        if ( v18 == byte_199BF1 )
        {
          v19 = sub_806A2(&saveSlotInfo_199699[1 + byte_199BF1], 37);   /* wave 182: 0x7D510 */
        }
        else
        {
          v19 = 37 * v18;
          if (saveSlotInfo_199699[v18 + 1].name[0] == 3)   /* wave 182: 0x7D522 byte_1916BE[37 * i] */
            sub_80658(&saveSlotInfo_199699[v18 + 1]);
        }
        ++v18;
      }
      while ( v18 < 10 );
      if ( word_199830 == 2 )
      {
        v54 = 0;
        v51 = 0;
        do
        {
          LOWORD(v19) = word_19983C;
          v49 = v19 + 29;
          v20 = v51 + word_19983A + 24;
          if ( *(_BYTE *)((int16_t)v54 + dword_19C038 + 170) == 2 )
            strcpy(&saveSlotInfo_199699[1 + v54], "* INVALID *");   /* wave 182: 0x7D58E */
          v21 = (int16_t)v54;
          *(_BYTE *)(v21 + dword_19C038 + 550) = GetSaveGameType_11FCC(v54);   /* wave 182: 0x7D5A2 */
          v23 = AddHiddenField_11438B(v49, v20, v49 + 197, v20 + 24, &unk_179597, 41);
          HIWORD(v19) = HIWORD(v21);
          v51 += 31;
          ++v54;
          *(_WORD *)(dword_19C038 + 2 * v21 + 56) = v23;
        }
        while ( (int16_t)v54 < 10 );
        *(_WORD *)(dword_19C038 + 76) = AddHiddenField_11438B(629, 469, 639, 479, aD_0, 51);
        *(_WORD *)(dword_19C038 + 560) = (uint16_t)AddButtonField_1151B0(
                                                             word_19983C + 37,
                                                             word_19983A + 337,
                                                             (int)&unk_179597,
                                                             (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 48),
                                                             asc_179595,
                                                             40);
      }
      else
      {
        v53 = 0;
        v50 = 0;
        do
        {
          LOWORD(v19) = word_19983C;
          v48 = v19 + 29;
          v24 = word_19983A + 24 + v50;
          v25 = (int16_t)v53;
          SetFontStyle_120BB5((int16_t)v55, (int)v42);
          if ( *(_BYTE *)(v25 + dword_19C038 + 170) == 2 )
            strcpy(&saveSlotInfo_199699[v25 + 1], "* INVALID *");
          v26 = (int16_t)v53;
          *(_BYTE *)(v26 + dword_19C038 + 550) = GetSaveGameType_11FCC(v53);   /* wave 182: 0x7D6D1 */
          v28 = GetFontHeight_122259();
          v29 = (uint16_t)sub_115BEA(v48 - 3, v24, 200, v28, (int)&saveSlotInfo_199699[1 + v26], 30, 0, 0, 41, 0);
          HIWORD(v19) = HIWORD(v26);
          v50 += 31;
          ++v53;
          *(_WORD *)(dword_19C038 + 2 * v26 + 56) = v29;
        }
        while ( (int16_t)v53 < 10 );
        v30 = 0;
        v31 = 0;
        do
        {
          v32 = v31 + word_19983A + 24;
          v33 = word_19983C + 29;
          v45 = (int16_t)(v32 + 2 * GetFontHeight_122259());
          v44 = (int16_t)(v33 + 215);
          v34 = GetFontHeight_122259();
          v31 += 31;
          v35 = AddHiddenField_11438B(v33, v32 + v34 + 1, v44, v45, &unk_179597, 41);
          v36 = dword_19C038;
          v37 = (int16_t)v30++;
          *(_WORD *)(dword_19C038 + 2 * v37 + 124) = v35;
        }
        while ( (int16_t)v30 < 10 );
        *(_WORD *)(v36 + 76) = -1000;
        *(_WORD *)(dword_19C038 + 562) = (uint16_t)AddButtonField_1151B0(
                                                             word_19983C + 37,
                                                             word_19983A + 338,
                                                             (int)&unk_179597,
                                                             (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 60),
                                                             &aNsqoA[1],
                                                             40);
      }
      *(_WORD *)(dword_19C038 + 110) = (uint16_t)AddButtonField_1151B0(
                                                           word_19983C + 171,
                                                           word_19983A + 338,
                                                           (int)&unk_179597,
                                                           (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 52),
                                                           aC_0,
                                                           40);
    }
  }
  else
  {
    v2 = (int *)dword_19C044;
    /* vlna 110: sirka ukazatele - asm ma `mov ebx, [eax]` (CTYRI bajty),
       `**(_WORD **)` by na x64 vzalo osm a horni pulku ze slotu +4. */
    *a1 = *(_WORD *)(intptr_t)*(uint32_t *)dword_19C044;
    v3 = *v2;
    word_19983C = 144;
    LOWORD(v3) = *(_WORD *)(v3 + 2);
    word_19983A = 25;
    *a2 = v3;
    if ( (uint8_t)gameMode_199F3A > 1u )
    {
      v4 = dword_19C038;
      *(_WORD *)(dword_19C038 + 40) = -1000;
      *(_WORD *)(v4 + 46) = -1000;
    }
    else
    {
      *(_WORD *)(dword_19C038 + 40) = (uint16_t)AddButtonField_1151B0(
                                                          word_19983C + 147,
                                                          word_19983A + 43,
                                                          (int)&unk_179597,
                                                          (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 8),
                                                          asc_179595,
                                                          40);
      *(_WORD *)(dword_19C038 + 46) = (uint16_t)AddButtonField_1151B0(
                                                          word_19983C + 40,
                                                          word_19983A + 88,
                                                          (int)&unk_179597,
                                                          (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 12),
                                                          aNsqoA,
                                                          40);
    }
    *(_WORD *)(dword_19C038 + 42) = (uint16_t)AddButtonField_1151B0(
                                                        word_19983C + 40,
                                                        word_19983A + 43,
                                                        (int)&unk_179597,
                                                        (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 4),
                                                        &aNsqoA[1],
                                                        40);
    *(_WORD *)(dword_19C038 + 44) = (uint16_t)AddButtonField_1151B0(
                                                        word_19983C + 147,
                                                        word_19983A + 88,
                                                        (int)&unk_179597,
                                                        (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 16),
                                                        &aNsqoA[2],
                                                        40);
    *(_WORD *)(dword_19C038 + 48) = (uint16_t)AddButtonField_1151B0(
                                                        word_19983C + 40,
                                                        word_19983A + 307,
                                                        (int)&unk_179597,
                                                        (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 20),
                                                        &aNsqoA[3],
                                                        40);
    v5 = (uint16_t)AddButtonField_1151B0(
                             word_19983C + 151,
                             word_19983A + 307,
                             (int)&unk_179597,
                             (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 24),
                             &aNsqoA[4],
                             40);
    v6 = dword_19C038;
    *(_WORD *)(dword_19C038 + 50) = v5;
    word_19C05C = sub_115478(word_19983C + 62, word_19983A + 194, 0, 156, 0, 156, 155, 12, v6 + 116, &unk_179597, 0);
    word_19C060 = sub_115478(
                    word_19983C + 62,
                    word_19983A + 216,
                    0,
                    156,
                    0,
                    156,
                    155,
                    12,
                    dword_19C038 + 118,
                    &unk_179597,
                    0);
  }
  *(_WORD *)(dword_19C038 + 114) = AddHiddenField_11438B(
                                     word_19983C,
                                     word_19983A,
                                     *a1 + word_19983C,
                                     *a2 + word_19983A,
                                     &unk_179597,
                                     0);
  v38 = AddHiddenField_11438B(0, 0, 639, 479, &aNsqoA[4], 41);
  result = dword_19C038;
  *(_WORD *)(dword_19C038 + 112) = v38;
  return result;
}
// 179598: using guessed type wchar_t aNsqoA[6];
// 199830: using guessed type int16_t word_199830;
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199BF1: using guessed type char byte_199BF1;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C05C: using guessed type int16_t word_19C05C;
// 19C060: using guessed type int16_t word_19C060;


//----- (0007D892) --------------------------------------------------------
_DWORD *sub_7D892()
{
  _DWORD *result; // eax

  dword_19C044 = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)mainPool_192ED4, 101);
  memset(dword_19C044, 0, 101);
  dword_19268C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1000);
  dword_192688 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1000);
  result = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 632);
  dword_19C038 = (int)result;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 192ED4: using guessed type int mainPool_192ED4;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;


//----- (0007D8F3) --------------------------------------------------------
int sub_7D8F3( unsigned int a1, int a2, int16_t *a3)
{
  int16_t v4; // ax
  uint16_t v5; // ax
  char *v6; // eax
  int v8; // [esp-4h] [ebp-104h]
  _BYTE v9[256]; // [esp+0h] [ebp-100h] BYREF

  v4 = a2 + 1;
  if ( a1 >= 2u )
  {
    if ( a1 <= 2u )
    {
      v8 = v4;
      v5 = 179;
    }
    else
    {
      if ( a1 != 3 )
        return sub_7E59A((int)v9, 3u, a3);
      v8 = v4;
      v5 = 180;
    }
    goto LABEL_9;
  }
  if ( a1 == 1 )
  {
    v8 = v4;
    v5 = 178;
LABEL_9:
    v6 = GetHString_7A990(v5);
    sprintf(v9, v6, v8);
  }
  return sub_7E59A((int)v9, 3u, a3);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);


//----- (0007D954) --------------------------------------------------------
void sub_7D954(int a1)
{
  int v0; // ecx
  int v1; // ebx
  char *v2; // edi
  _BYTE *v3; // ebx
  char *v4; // edi
  int v5; // eax
  char v6; // al
  int v7; // [esp+0h] [ebp-30h] BYREF
  char v8[20]; // [esp+4h] [ebp-2Ch] BYREF
  char v9[20]; // [esp+18h] [ebp-18h] BYREF
  int v10; // [esp+2Ch] [ebp-4h]

  /* vlna 111: `v7` je SPILLNUTY prvni argument (asm `enter 2Ch,0` + `push eax`,
     pak `mov ebx, [ebp+var_30]`). Volajici DrawSaveSlotList_7D061 predava dword_19C038+0xAA
     - bajtove pole priznaku po slotech, do ktereho se pise `*v3 = 0`. */
  v7 = a1;
  v0 = 0;
  do
  {
    v10 = (int16_t)v0;
    itoa((int16_t)v0 + 1, v9, 10, v0);
    strcpy(v8, "SAVE");
    v1 = v7;
    v2 = v8;   /* vlna 111: asm `lea edi, [ebp+var_2C]`; &v7+3 plati jen kdyz v7 a v8 sousedi */
    while ( *v2 )
      ++v2;
    strcpy(v2, v9);
    v3 = (_BYTE *)(v10 + v1);
    v4 = v8;
    while ( *v4 )
      ++v4;
    strcpy(v4, aGam_0);
    *v3 = 0;
    if ( FindMoxSetPath_1114D7(v8, v8) )
    {
      v5 = sub_11E56((int)v8);   /* wave 182: 0x7D9C9 */
      if ( v5 > 0 && sub_11E04((int)v8) )
      {
        v6 = GetSaveGameType_11FCC(v10);   /* wave 182: 0x7D9E6 */
        if ( v6 == 3 || v6 == 2 )
          *(_BYTE *)(v7 + (int16_t)v0) = 3;
      }
      else
      {
        *v3 = 2;
      }
    }
    else
    {
      *v3 = 1;
    }
    ++v0;
  }
  while ( (int16_t)v0 < 10 );
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);


//----- (0007DA13) --------------------------------------------------------
void sub_7DA13()
{
  MarkPaletteChanged_1318D4(0, 255);
  sub_133237();
  sub_124B65();
  SetPageOff_124D41();
  DrawMainScreen_84E9D();
  sub_12E148(22, 22, 527, 421, dword_19C150);
  ShadeRectClipped_90006(22, 22, 527, 421);
  CopyOffToBack_124DEC();
  sub_124C08();
}
// 19C150: using guessed type int dword_19C150;


//----- (0007DA76) --------------------------------------------------------
char LoadGameSlots_7DA76(_WORD *a1, int a2, int a3, int a4)
{
  int v4; // edx
  _WORD *v5; // eax
  int16_t v6; // ax
  int16_t v7; // si
  int16_t j; // ax
  uint16_t v9; // ax
  char *v10; // eax
  int v11; // eax
  int16_t i; // bx
  char *v13; // eax
  _BYTE v15[80]; // [esp+4h] [ebp-68h] BYREF
  int v16; // [esp+54h] [ebp-18h]
  int16_t v17; // [esp+58h] [ebp-14h] BYREF
  int16_t v18; // [esp+5Ch] [ebp-10h] BYREF
  int16_t v19; // [esp+60h] [ebp-Ch]
  char v20; // [esp+64h] [ebp-8h]
  char v21; // [esp+68h] [ebp-4h]

  LoadMonthNames_7E913();
  v21 = 0;
  v16 = 0;
  v20 = 1;
  strcpy((char *)word_19C048, GetHString_7A990(0x184u));
  byte_19C068 = 0;
  if ( currentScreen_199A08 == 10 )
  {
    v20 = 0;
  }
  else
  {
    sub_6F850();
    ClearFields_11C2F0();
    a4 = 479;
    a3 = 639;
    byte_199F09 = AddHiddenField_11438B(0, 0, 639, 479, &aNsqoA[4], 41);
  }
  AssignAutoFunction_1191CA((int)DrawGameMenuScreen_7F206, 1);
  ClearFields_11C2F0();
  v4 = (int)&v17;
  v5 = (_WORD *)DrawSaveSlotList_7D061(&v18, &v17);
  byte_199F09 = 0;
  while ( 1 )
  {
    if ( (_WORD)v16 )
    {
      for ( i = 0; i < 10; ++i )
      {
        v13 = &saveSlotInfo_199699[1 + i];
        sub_80658(v13);
      }
      return v21;   /* wave 184: 7DD39 mov al, [var_4] */
    }
    v6 = GetInput_1171AB((int)v5, v4, a3, a4);
    v19 = -1;
    a3 = dword_19C038;
    v7 = v6;
    for ( j = 0; ; ++j )
    {
      if ( j >= 10 )
        goto LABEL_11;
      if ( v7 == *(_WORD *)(dword_19C038 + 2 * j + 56) )
        break;
    }
    v19 = j;
LABEL_11:
    if ( v7 == *(_WORD *)(dword_19C038 + 560) && v19 == -1 && byte_199BF1 > -1 && byte_199BF1 < 10 )
    {
      byte_1820B8 = 1;
      v19 = byte_199BF1;
    }
    v4 = v19;
    if ( v19 > -1 && v19 < 10 )
    {
      if ( *(_BYTE *)(v19 + dword_19C038 + 170) )
      {
        v9 = *(uint8_t *)(v19 + dword_19C038 + 170);
        v16 = 2;
        sub_7D8F3(v9, v19, word_19C048);
      }
      else
      {
        if ( byte_199BE2 && !lastScreen_199F19 )
        {
          ClearFields_11C2F0();
          *(_BYTE *)(dword_19C044 + 100) = 1;
          SetPageOff_124D41();
          a4 = 1;
          a3 = -1;
          sub_7EDF2((int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 44), *(int16_t *)(*(_DWORD *)(dword_19C044 + 44) + 2), -1, 1u);
        }
        v4 = v19;
        LOBYTE(a3) = LoadGame_10E2F(v19, v19, a3, a4);
        v21 = a3;
        byte_199BF1 = v19;
        LoadSettings_12030();
        if ( (_BYTE)a3 )
        {
          byte_19C066 = 1;
          if ( gameMode_199F3A == 1 )
            returnScreen_199A10 = 17;
          else
            returnScreen_199A10 = 39;
        }
        else
        {
          v10 = GetHString_7A990(0xB8u);
          sprintf(v15, v10, v4);
          v4 = 3;
          sub_7E59A((int)v15, 3u, word_19C048);
          returnScreen_199A10 = (uint8_t)lastScreen_199F19;
        }
        if ( v20 && dword_1975B8 )
        {
          v4 = (int)&byte_199F28;
          a3 = 0;
          BeginScreen_8F1C4((void (*)(int, int))DrawMainScreen_84E9D, &byte_199F28, 0);
        }
        v16 = 1;
        *a1 = 1;
      }
    }
    v5 = (_WORD *)dword_19C038;
    if ( v7 == *(_WORD *)(dword_19C038 + 110) )
    {
      word_199830 = 0;
      v16 = 1;
      if ( currentScreen_199A08 == 10 )
      {
        v5 = a1;
LABEL_37:
        *v5 = 1;
      }
    }
    else if ( v7 == *(_WORD *)(dword_19C038 + 112) )
    {
      v5 = a1;
      v21 = 0;
      v16 = 1;
      goto LABEL_37;
    }
    if ( !(_WORD)v16 )
    {
      SetPageOff_124D41();
      v11 = CallAutoFunction_1192D1();
      v5 = (_WORD *)TogglePagesWithAudio_1077D(v11, v4, a3, word_19C048);
    }
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 179598: using guessed type wchar_t aNsqoA[6];
// 1820B8: using guessed type char byte_1820B8;
// 1975B8: using guessed type int dword_1975B8;
// 199830: using guessed type int16_t word_199830;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BE2: using guessed type char byte_199BE2;
// 199BF1: using guessed type char byte_199BF1;
// 199F09: using guessed type char byte_199F09;
// 199F19: using guessed type char lastScreen_199F19;
// 199F28: using guessed type char byte_199F28;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C048: using guessed type int16_t word_19C048[10];
// 19C066: using guessed type char byte_19C066;
// 19C068: using guessed type char byte_19C068;


//----- (0007DD41) --------------------------------------------------------
void GameMenuScreen_7DD41(int a1, int16_t *a2, char *a3)
{
  int v3; // edx
  int v4; // eax
  int v5; // ebx
  int v6; // eax
  _WORD *v7; // eax
  int16_t *v8; // edi
  char v9; // al
  int16_t *v10; // edi
  char v11; // al
  int16_t *v12; // edi
  char v13; // al
  int v14; // eax
  _WORD *v15; // [esp+0h] [ebp-4Eh]
  int16_t v16[100]; // [esp+4h] [ebp-4Ah] BYREF
  int16_t v17[100]; // [esp+CCh] [ebp+7Eh] BYREF
  int16_t v18[100]; // [esp+194h] [ebp+146h] BYREF
  int v19; // [esp+25Ch] [ebp+20Eh]
  char v20; // [esp+260h] [ebp+212h]

  /* vlna 110: `v15` byla NEINICIALIZOVANA (IDA to sama hlasi na 7DDA9).
     V asm je to SPILLNUTY REGISTROVY ARGUMENT: po `enter 260h,0` nasleduje
     `push eax` a `sub ebp, 216h`, takze [ebp+216h+var_264] je puvodni a1.
     Cte se z nej pred kazdym `mov [eax], bx` (= *v15 = 1). Pozor, `a1` se
     pozdeji v tele prepisuje (`a1 = 479` = `mov ecx, 1DFh`), proto se musi
     zachytit tady na vstupu. */
  v15 = (_WORD *)(intptr_t)a1;
  v3 = 1;
  v20 = 0;
  AssignAutoFunction_1191CA((int)sub_7F701, 1);
  sub_6F826();
  v5 = 0;
  while ( 1 )
  {
    if ( (_WORD)v5 )
    {
      if ( v20 && byte_199BE2 )
      {
        ClearFields_11C2F0();
        sub_7EDF2((int16_t *)(intptr_t)*(uint32_t *)dword_19C044, *(int16_t *)(*(_DWORD *)dword_19C044 + 2), -1, 0);
        *(_BYTE *)(dword_19C044 + 100) = 1;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7E50B je epilog funkce */
    }
    v6 = GetInput_1171AB(0, v3, v5, a1);
    v19 = v6;
    if ( (_WORD)v6 == *(_WORD *)(dword_19C038 + 50) )
    {
      byte_19C06A = 1;
      v5 = 1;
      if ( word_199830 )
        goto LABEL_36;
      v7 = v15;
      goto LABEL_6;
    }
    if ( (_WORD)v6 == *(_WORD *)(dword_19C038 + 46) )
      break;
    if ( (_WORD)v6 == *(_WORD *)(dword_19C038 + 44) )
    {
      v10 = v16;
      a3 = GetHString_7A990(0xBBu);
      do
      {
        v11 = *a3++;
        *(_BYTE *)v10 = v11;
        v10 = (int16_t *)((char *)v10 + 1);
      }
      while ( v11 );
      a2 = v16;
      if ( (uint16_t)sub_7E59A((int)v16, 1u, v16) )
      {
        SaveGame_1160B(9, 1, v5, a1);
        byte_199BF1 = 10;
        LoadSettings_12030();
        if ( gameMode_199F3A == 2 || gameMode_199F3A == 3 )
        {
          sub_FA97C(currentPlayer_19999C, (int)v16);
          sub_139062();
        }
        v7 = v15;
        v5 = 1;
        returnScreen_199A10 = 7;
        goto LABEL_6;
      }
LABEL_12:
      SetPageBack_124D7A();
      a1 = 479;
      Fill_128C32(0, 0, 639, 479, 0);
      DrawMainScreen_84E9D();
      DrawMainMapArea_8440E();
      CopyBackToOff_124E36();
LABEL_13:
      v5 = 1;
      goto LABEL_36;
    }
    if ( (_WORD)v6 == *(_WORD *)(dword_19C038 + 48) )
    {
      byte_19C06A = 1;
      word_199830 = 1;
      goto LABEL_13;
    }
    if ( (_WORD)v6 == *(_WORD *)(dword_19C038 + 40) )
    {
      v5 = 1;
      AssignAutoFunction_1191CA((int)DrawGameMenuScreen_7F206, 1);
      byte_19C06A = 1;
      word_199830 = 2;
    }
    else
    {
      if ( (_WORD)v6 == *(_WORD *)(dword_19C038 + 42) )
      {
        if ( word_1999E4 )
        {
          v12 = v17;
          a3 = GetHString_7A990(0xB9u);
          do
          {
            v13 = *a3++;
            *(_BYTE *)v12 = v13;
            v12 = (int16_t *)((char *)v12 + 1);
          }
          while ( v13 );
          a2 = v17;
          sub_7E59A((int)v17, 0, v17);
          v7 = v15;
          v5 = 1;
LABEL_6:
          *v7 = 1;
          goto LABEL_36;
        }
        byte_19C06A = 1;
        word_199830 = 3;
        goto LABEL_13;
      }
      if ( (_WORD)v6 == word_19C05C )
      {
        sub_80892();
      }
      else if ( (_WORD)v6 == word_19C060 )
      {
        sub_80918(1);
      }
    }
LABEL_36:
    v4 = dword_19C038;
    v3 = v19;
    if ( (_WORD)v19 == *(_WORD *)(dword_19C038 + 112) )
    {
      v4 = (int)v15;
      v5 = 1;
      v20 = 1;
      *v15 = 1;
    }
    if ( !(_WORD)v5 )
    {
      SetPageOff_124D41();
      sub_7F701(v3, (int)a3);
      v4 = TogglePagesWithAudio_1077D(0, v3, v5, a2);
    }
  }
  v8 = v18;
  a3 = GetHString_7A990(0xBAu);
  do
  {
    v9 = *a3++;
    *(_BYTE *)v8 = v9;
    v8 = (int16_t *)((char *)v8 + 1);
  }
  while ( v9 );
  a2 = v18;
  if ( (uint16_t)sub_7E59A((int)v18, 1u, v18) )
  {
    gameMode_199F3A = 0;
    returnScreen_199A10 = 13;
    v5 = 1;
    if ( g_orion150 )   /* 1.50 07DE02: sub_1E1EEF - pusha / sub_1E8053 / popa */
      sub_1E8053();
    *v15 = 1;
    goto LABEL_36;
  }
  goto LABEL_12;
}
// 7DDA9: v15 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 199830: using guessed type int16_t word_199830;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1999E4: using guessed type int16_t word_1999E4;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BE2: using guessed type char byte_199BE2;
// 199BF1: using guessed type char byte_199BF1;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C05C: using guessed type int16_t word_19C05C;
// 19C060: using guessed type int16_t word_19C060;
// 19C06A: using guessed type char byte_19C06A;


//----- (0007E00F) --------------------------------------------------------
void GameSettingsScreen_7E00F(_WORD *a1)
{
  int v2; // ebx
  int16_t *i; // edx
  int v4; // edi
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int16_t v9; // [esp+4h] [ebp-Ch] BYREF
  int16_t v10; // [esp+8h] [ebp-8h] BYREF
  uint8_t v11; // [esp+Ch] [ebp-4h]

  v11 = language_199CAE;
  SetSettingsScreenHelp_6F87A();
  ClearFields_11C2F0();
  v2 = 639;
  byte_199F09 = AddHiddenField_11438B(0, 0, 639, 479, &aNsqoA[4], 41);
  ClearFields_11C2F0();
  AssignAutoFunction_1191CA((int)DrawGameSettingsScreen_7FA28, 1);
  i = &v9;
  v4 = 0;
  v5 = DrawSaveSlotList_7D061(&v10, &v9);
  byte_199F09 = 0;
  while ( 1 )
  {
    if ( (_WORD)v4 )
    {
      LOWORD(i) = v11;
      if ( v11 != *(_WORD *)(dword_19C038 + 606) )
      {
        language_199CAE = *(_BYTE *)(dword_19C038 + 606);
        if ( (uint8_t)language_199CAE >= 5u )
          language_199CAE = 0;
        sub_7A9B1((int)i, (char *)v2, (int16_t *)v4);
        SaveLanguageIni_7AA79();
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0C je epilog funkce */
    }
    v2 = GetInput_1171AB(v5, (int)i, v2, 479);
    for ( i = 0; ; i = (int16_t *)((char *)i + 1) )
    {
      if ( (int16_t)i >= 13 )
        goto LABEL_9;
      v6 = 2 * (int16_t)i + dword_19C038;
      if ( (_WORD)v2 == *(_WORD *)(v6 + 82) || (_WORD)v2 == *(_WORD *)(v6 + 580) )
        break;
    }
    HIWORD(i) = HIWORD(dword_19C038);
    v7 = dword_19C038 + 2 * (int16_t)i;
    LOWORD(i) = *(_WORD *)(v7 + 144) == 0;
    *(_WORD *)(v7 + 144) = (_WORD)i;
LABEL_9:
    v5 = dword_19C038;
    if ( (_WORD)v2 == *(_WORD *)(dword_19C038 + 112) )
    {
      v4 = 1;
      *a1 = 1;
    }
    else if ( (_WORD)v2 == *(_WORD *)(dword_19C038 + 108) )
    {
      word_199830 = 0;
      v4 = 1;
    }
    if ( !(_WORD)v4 )
    {
      SetPageOff_124D41();
      DrawGameSettingsScreen_7FA28();
      v5 = TogglePagesWithAudio_1077D(0, (int)i, v2, (int16_t *)v4);
    }
  }
}
// 179598: using guessed type wchar_t aNsqoA[6];
// 199830: using guessed type int16_t word_199830;
// 199CAE: using guessed type char language_199CAE;
// 199F09: using guessed type char byte_199F09;
// 19C038: using guessed type int dword_19C038;


//----- (0007E154) --------------------------------------------------------
void ChooseSaveSlot_7E154(int a1)
{
  int v0; // ecx
  char *v1; // edi
  int v2; // ebx
  uint64_t v3; // rax
  int v4; // eax
  int64_t v5; // rax
  int16_t v6; // dx
  char *v7; // esi
  int16_t i; // bx
  char *v9; // eax
  char *v10; // [esp-4h] [ebp-6h]
  char *v11; // [esp-4h] [ebp-6h]
  char *v12; // [esp-4h] [ebp-6h]
  char *v13; // [esp-4h] [ebp-6h]
  _WORD *v14; // [esp+0h] [ebp-2h]
  char v15[100]; // [esp+4h] [ebp+2h] BYREF
  int16_t v16; // [esp+68h] [ebp+66h] BYREF
  int16_t v17; // [esp+6Ch] [ebp+6Ah]
  int16_t v18; // [esp+70h] [ebp+6Eh] BYREF
  int v19; // [esp+74h] [ebp+72h]
  char v20; // [esp+78h] [ebp+76h]
  char v21; // [esp+7Ch] [ebp+7Ah]
  char v22; // [esp+80h] [ebp+7Eh]

  v14 = a1;   /* wave 181: v14 saved by the prologue (push eax) */
  /* vlna 110: `v14` byla NEINICIALIZOVANA - stejny spillnuty registrovy
     argument jako u GameMenuScreen_7DD41 (asm: enter 80h,0 / push eax / sub ebp,82h).
     Volajici LoadSaveScreen_8012F predava `lea eax, [ebp+var_C]`, IDA z funkce udelala
     bezparametrovou, takze obe `*v14 = 1` psaly pres smeti. */
  v14 = (_WORD *)(intptr_t)a1;
  v22 = 0;
  v19 = 0;
  v20 = 0;
  v0 = 479;
  strcpy((char *)word_19C048, GetHString_7A990(0x184u));
  v1 = (char *)word_19C048;
  LoadMonthNames_7E913();
  SetSaveScreenHelp_6F865();
  ClearFields_11C2F0();
  v2 = 639;
  v17 = -1;
  byte_199F09 = AddHiddenField_11438B(0, 0, 639, 479, &aNsqoA[4], 41);
  ClearFields_11C2F0();
  v21 = 0;
  AssignAutoFunction_1191CA((int)DrawGameMenuScreen_7F206, 1);
  v17 = -1;
  v3 = __PAIR64__(&v18, DrawSaveSlotList_7D061(&v16, &v18));
  byte_199F09 = 0;
  while ( 1 )
  {
    if ( (_WORD)v19 )
    {
      for ( i = 0; i < 10; ++i )
      {
        v9 = &saveSlotInfo_199699[1 + i];
        sub_80658(v9);
      }
      if ( v22 && byte_199BE2 )
      {
        ClearFields_11C2F0();
        sub_7EDF2((int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 56), *(int16_t *)(*(_DWORD *)(dword_19C044 + 56) + 2), -1, 1u);
        *(_BYTE *)(dword_19C044 + 100) = 1;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0D je epilog funkce */
    }
    v2 = GetInput_1171AB(v3, SHIDWORD(v3), v2, v0);
    if ( (_WORD)v2 )
    {
      v1 = byte_1B071C;
      for ( HIDWORD(v3) = 0; ; ++HIDWORD(v3) )
      {
        if ( SWORD2(v3) >= 10 )
          goto LABEL_15;
        v0 = 2 * SWORD2(v3);
        LODWORD(v3) = v0 + dword_19C038;
        if ( (_WORD)v2 == *(_WORD *)(v0 + dword_19C038 + 56) )
          break;
        if ( (_WORD)v2 == *(_WORD *)((uint32_t)v3 + 124) )
        {
          if ( WORD2(v3) == v17 )
          {
            v21 = 1;
            byte_1820B8 = 2;
            goto LABEL_15;
          }
          word_1844CA = 1;
          dword_1844C6 = 0;
          v17 = WORD2(v3);
          HIWORD(dword_1844CE) = *(_WORD *)((uint32_t)v3 + 56);
          v10 = v1;
          strcpy(v1, &saveSlotInfo_199699[1 + SWORD2(v3)]);
          v1 = v10;
          byte_1B3E18 = 1;
        }
      }
      if ( WORD2(v3) == v17 )
      {
        v20 = 1;
        v21 = 1;
      }
      v17 = WORD2(v3);
    }
LABEL_15:
    if ( (_WORD)v2 == *(_WORD *)(dword_19C038 + 562) )
    {
      if ( v17 <= -1 || v17 >= 10 )
      {
        if ( byte_199BF1 > -1 && byte_199BF1 < 10 )
        {
          v21 = 1;
          v17 = byte_199BF1;
        }
      }
      else
      {
        v21 = 1;
      }
    }
    if ( v21 && v17 > -1 && v17 < 10 )
      break;
LABEL_37:
    LODWORD(v3) = dword_19C038;
    if ( (_WORD)v2 == *(_WORD *)(dword_19C038 + 110)
      || (v2 & 0x8000u) != 0
      && (v1 = (char *)(int16_t)v2, v0 = *(int16_t *)(dword_19C038 + 56), v3 = (int16_t)v2, abs16(v2) >= v0)
      && (v0 = *(int16_t *)(dword_19C038 + 74), v3 = (int16_t)v2, LODWORD(v3) = abs16(v2), (int)v3 <= v0) )
    {
      word_199830 = 0;
      v19 = 1;
    }
    else
    {
      LODWORD(v3) = dword_19C038;
      if ( (_WORD)v2 == *(_WORD *)(dword_19C038 + 112) )
      {
        LODWORD(v3) = v14;
        v19 = 1;
        *v14 = 1;
      }
    }
    if ( !(_WORD)v19 )
    {
      SetPageOff_124D41();
      DrawGameMenuScreen_7F206();
      LODWORD(v3) = TogglePagesWithAudio_1077D(v3, SHIDWORD(v3), v2, (int16_t *)v1);
    }
  }
  v4 = 37 * v17;
  v21 = 0;
  byte_199BF1 = v17;
  if (saveSlotInfo_199699[1 + v4/37].name[0] && (v1 = &saveSlotInfo_199699[1 + v4 / 37], HIDWORD(v5) = word_19C048, strcmp(&saveSlotInfo_199699[1 + v4/37], word_19C048)))
  {
    if ( !v20 )
    {
LABEL_36:
      SaveGame_1160B(v17, SHIDWORD(v5), v2, v0);
      LoadSettings_12030();
      sub_7E752(dword_19268C);
      HIDWORD(v3) = dword_192688;
      DrawSaveGameList_7E7FF(dword_19C038, dword_192688, v2, v0);
      v22 = 1;
      v19 = 1;
      *v14 = 1;
      goto LABEL_37;
    }
    v7 = byte_1B071C;
  }
  else
  {
    v6 = CountPlayerColonies_C5560(currentPlayer_19999C);
    if ( v6 == 1 )
    {
      v11 = GetHString_7A990(0xBCu);
      v5 = sprintf(
             v15,
             "%s, %s, %d %s",
             (char *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 1),
             (char *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 21),
             1,
             v11);
    }
    else
    {
      v12 = GetHString_7A990(0xBDu);
      v5 = sprintf(
             v15,
             "%s, %s, %d %s",
             (char *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 1),
             (char *)(3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 21),
             v6,
             v12);
    }
    v0 = strlen(v15);
    if ( (unsigned int)v0 >= 0x25 )
      v15[36] = 0;
    v7 = v15;
    v1 = &saveSlotInfo_199699[1 + v17];
  }
  v13 = v1;
  strcpy(v1, v7);
  v1 = v13;
  goto LABEL_36;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 179598: using guessed type wchar_t aNsqoA[6];
// 1820B8: using guessed type char byte_1820B8;
// 1844C6: using guessed type int dword_1844C6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199830: using guessed type int16_t word_199830;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BE2: using guessed type char byte_199BE2;
// 199BF1: using guessed type char byte_199BF1;
// 199F09: using guessed type char byte_199F09;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C048: using guessed type int16_t word_19C048[10];
// 1B3E18: using guessed type char byte_1B3E18;


//----- (0007E514) --------------------------------------------------------
int sub_7E514(int a1, int a2, int16_t *a3)
{
  int v3; // eax

  if ( currentScreen_199A08 == 10 )
  {
    SetPageBack_124D7A();
    Fill_128C32(0, 0, 639, 479, 0);
    a2 = dword_19C088;
    a1 = 0;
    FlicDraw_12A478(0, 0, dword_19C088);
  }
  else
  {
    SetPageOff_124D41();
    DrawMainScreen_84E9D();
    CopyOffToBack_124DEC();
    sub_124C08();
    word_19994C = 0;
  }
  SetPageOff_124D41();
  v3 = CallAutoFunction_1192D1();
  return TogglePagesWithAudio_1077D(v3, a1, a2, a3);
}
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 19C088: using guessed type int dword_19C088;


//----- (0007E59A) --------------------------------------------------------
int sub_7E59A(int a1, unsigned int a2, int16_t *a3)
{
  int v5; // edx
  int v7; // eax

  v5 = 0;
  if ( a2 )
  {
    if ( a2 <= 1u )
    {
      sub_124B65();
      byte_19C06A = 1;
      v7 = ConfirmDialog_77658(a1);   /* wave 182: YES/NO answer was dropped */
      v5 = v7;
    }
    else
    {
      if ( a2 != 3 )
        return 0;
      sub_124B65();
      byte_19C06A = 1;
      sub_77433(a1);
    }
  }
  else
  {
    sub_124B65();
    byte_19C06A = 1;
    ShowMessage_77423(a1);
  }
  ClearFields_11C2F0();
  sub_7E514(v5, a1, a3);
  return v5;
}
// 77433: using guessed type int sub_77433(_DWORD);
// 19C06A: using guessed type char byte_19C06A;


//----- (0007E609) --------------------------------------------------------
void GetFileDateString_7E609(int a1, _BYTE *a2)
{
  int v4; // eax
  int16_t v5; // [esp+0h] [ebp-18h] BYREF
  int16_t v6; // [esp+4h] [ebp-14h] BYREF
  int16_t v7; // [esp+8h] [ebp-10h] BYREF
  int16_t v8; // [esp+Ch] [ebp-Ch] BYREF
  int16_t v9; // [esp+10h] [ebp-8h] BYREF
  int16_t v10; // [esp+14h] [ebp-4h] BYREF

    v4 = fopen(a1, aR);   /* 7E615 edx = aR "r" */
  if ( v4 )
  {
    fclose(v4);
    GetFileDateTimeParts_8F72D(a1, &v9, &v10, &v5, &v8, &v7, &v6);
    if ( v9 || v10 || v5 || v8 || v6 )
    {
      sprintf(a2, "%3s %2d, %-4d  %2d:%2d", &monthNames_19BFE8[6 * v9], v10, v5, v8, v7);
      if ( a2[14] == 32 )
        a2[14] = 48;
      if ( a2[17] == 32 )
        a2[17] = 48;
    }
    else
    {
      *a2 = 0;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7D88C je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 12697A: using guessed type int fclose(_DWORD);


//----- (0007E6C1) --------------------------------------------------------
char *sub_7E6C1( unsigned int a1, char *a2, char *a3)
{
  int16_t v4; // bx
  int16_t v5; // dx
  char *result; // eax
  uint16_t v7; // [esp+0h] [ebp-8h]

  if ( currentScreen_199A08 == 10 )
  {
    v7 = a1;
    v4 = 252;
    v5 = 251;
    qmemcpy(a2, BuildColorRamp_8E5C5(a1, 254, 255), 8u);
  }
  else
  {
    byte_199F34 = 89;
    v7 = a1;
    v4 = 126;
    v5 = 89;
    qmemcpy(a2, BuildColorRamp_8E5C5(a1, 86, 91), 8u);
    byte_199F34 = 91;
  }
  result = BuildColorRamp_8E5C5(v7, v5, v4);
  qmemcpy(a3, result, 8u);
  return result;
}
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199F34: using guessed type char byte_199F34;


//----- (0007E752) --------------------------------------------------------
void sub_7E752(int a1)
{
  int v1; // ecx
  char *v2; // edi
  char *v3; // edi
  int v4; // edx
  _BYTE *v5; // esi
  char v6; // al
  _BYTE v8[27]; // [esp+4h] [ebp-38h] BYREF
  char v9; // [esp+1Fh] [ebp-1Dh] BYREF
  char v10[16]; // [esp+20h] [ebp-1Ch] BYREF
  char v11[12]; // [esp+30h] [ebp-Ch] BYREF

  v1 = 0;
  while ( 1 )
  {
    itoa((int16_t)v1 + 1, v11, 10, v1);
    strcpy(v10, "SAVE");
    v2 = (char *)v10 - 1;   /* vlna 124: cil je sousedni buffer v10, ne &v9 */
    do
      ++v2;
    while ( *v2 );
    strcpy(v2, v11);
    v3 = (char *)v10 - 1;   /* vlna 124: cil je sousedni buffer v10, ne &v9 */
    do
      ++v3;
    while ( *v3 );
    strcpy(v3, aGam_0);
    memset(v8, 0, 25);
    if ( !(uint16_t)access(v10, 0) )
      GetFileDateString_7E609((int)v10, v8);
    v4 = 0;
    do
    {
      v5 = (_BYTE *)(a1 + (int16_t)v4 + 25 * (int16_t)v1);
      v6 = v8[(int16_t)v4++];
      *v5 = v6;
    }
    while ( (int16_t)v4 < 25 );
    if ( (int16_t)++v1 >= 10 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0C je epilog funkce */
  }
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 129E6B: using guessed type int access(_DWORD, _DWORD);


//----- (0007E7FF) --------------------------------------------------------
void DrawSaveGameList_7E7FF(int a1, int a2, int a3, int a4)
{
  _DWORD *v4; // edx
  unsigned int v5; // ebx
  int16_t v6; // di
  int16_t v7; // ax
  char v8; // cl
  char v11[28]; // [esp+8h] [ebp-34h] BYREF
  char v12[8]; // [esp+24h] [ebp-18h] BYREF
  int v13; // [esp+2Ch] [ebp-10h]
  int v14; // [esp+30h] [ebp-Ch]
  int v15; // [esp+34h] [ebp-8h]
  int v16; // [esp+38h] [ebp-4h]

  v14 = 0;
  v16 = 0;
  while ( 1 )
  {
    v15 = v16;
    memset(v11, 0, 25);
    v4 = (_DWORD *)(a1 + 4 * (int16_t)v14);
    if ( (int)*v4 <= 0 )
    {
      if ( (int)*v4 < 0 )
        strcpy(v11, "* INVALID *");
    }
    else
    {
      strcpy(v11, GetHString_7A990(0xCAu));
      itoa(*v4, v12, 10, a4);
      v5 = strlen(v11);
      v6 = strlen(v12);
      v7 = 0;
      v8 = 0;
      do
      {
        v13 = v6 - 1;
        if ( v7 == v13 )
        {
          v11[(int16_t)v5] = 46;
          v11[(int16_t)(v5 + 1)] = v12[v7];
          v5 += 2;
        }
        else
        {
          v11[(int16_t)v5++] = v12[v7];
        }
        if ( ++v7 == v6 )
          v8 = 1;
      }
      while ( !v8 );
      v11[(int16_t)v5] = 0;
    }
    v16 += 25;
    ++v14;
    qmemcpy((void *)(a2 + (int16_t)v15), v11, 0x19u);
    a4 = 0;
    if ( (int16_t)v14 >= 10 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7D88C je epilog funkce */
  }
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (0007E913) --------------------------------------------------------
char LoadMonthNames_7E913()
{
  char result; // al

  strcpy(monthNames_19BFE8, GetHString_7A990(0xBEu));
  strcpy(byte_19BFEE, GetHString_7A990(0xBFu));
  strcpy(byte_19BFF4, GetHString_7A990(0xC0u));
  strcpy(byte_19BFFA, GetHString_7A990(0xC1u));
  strcpy(byte_19C000, GetHString_7A990(0xC2u));
  strcpy(byte_19C006, GetHString_7A990(0xC3u));
  strcpy(byte_19C00C, GetHString_7A990(0xC4u));
  strcpy(byte_19C012, GetHString_7A990(0xC5u));
  strcpy(byte_19C018, GetHString_7A990(0xC6u));
  strcpy(byte_19C01E, GetHString_7A990(0xC7u));
  strcpy(byte_19C024, GetHString_7A990(0xC8u));
  strcpy(byte_19C02A, GetHString_7A990(0xC9u));
  return result;
}


//----- (0007EA5C) --------------------------------------------------------
_DWORD *sub_7EA5C(int a1, int a2, int a3, int16_t *a4)
{
  _DWORD *v4; // eax
  int v5; // ebx
  _DWORD *v6; // eax
  int v7; // ebx
  _DWORD *v8; // eax
  int v9; // ebx
  _DWORD *v10; // eax
  int v11; // ebx
  _DWORD *v12; // eax
  int v13; // ebx
  _DWORD *v14; // edx
  int v15; // eax
  _DWORD *v16; // eax
  int v17; // ebx
  _DWORD *v18; // eax
  int v19; // ebx
  _DWORD *v20; // eax
  int v21; // ebx
  _DWORD *v22; // eax
  int v23; // ebx
  _DWORD *v24; // edx
  int v25; // eax
  _DWORD *v26; // eax
  int v27; // ebx
  _DWORD *v28; // eax
  int v29; // ebx
  _DWORD *v30; // eax
  int v31; // ebx
  _DWORD *v32; // eax
  int v33; // ebx
  _DWORD *v34; // edx
  int v35; // eax
  _DWORD *v36; // eax
  int v37; // ebx
  _DWORD *v38; // eax
  int v39; // ebx
  _DWORD *v40; // eax
  int v41; // ebx
  _DWORD *v42; // edx
  int v43; // eax
  int v44; // eax
  int16_t *v45; // vlna 110: baze bloku (ctyrbajtovy slot)
  _DWORD *result; // eax

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  v4 = LbxReloadNext_126B42((int)off_1820B4, 0, mainPool_192ED4);
  v5 = mainPool_192ED4;
  *(_DWORD *)dword_19C044 = v4;
  v6 = LbxReloadNext_126B42((int)off_1820B4, 1, v5);
  v7 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 4) = v6;
  v8 = LbxReloadNext_126B42((int)off_1820B4, 2, v7);
  v9 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 8) = v8;
  v10 = LbxReloadNext_126B42((int)off_1820B4, 3, v9);
  v11 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 12) = v10;
  v12 = LbxReloadNext_126B42((int)off_1820B4, 4, v11);
  v13 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 16) = v12;
  v14 = LbxReloadNext_126B42((int)off_1820B4, 5, v13);
  v15 = dword_19C044;
  *(_DWORD *)(dword_19C044 + 20) = v14;
  ServiceAudioTick_FE8BE(v15, (int)v14, v13, a4);
  v16 = LbxReloadNext_126B42((int)off_1820B4, 6, mainPool_192ED4);
  v17 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 24) = v16;
  v18 = LbxReloadNext_126B42((int)off_1820B4, 7, v17);
  v19 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 28) = v18;
  v20 = LbxReloadNext_126B42((int)off_1820B4, 29, v19);
  v21 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 32) = v20;
  v22 = LbxReloadNext_126B42((int)off_1820B4, 9, v21);
  v23 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 36) = v22;
  v24 = LbxReloadNext_126B42((int)off_1820B4, 10, v23);
  v25 = dword_19C044;
  *(_DWORD *)(dword_19C044 + 40) = v24;
  ServiceAudioTick_FE8BE(v25, (int)v24, v23, a4);
  *(_DWORD *)(dword_19C044 + 44) = LbxReloadNext_126B42((int)off_1820B4, 11, mainPool_192ED4);
  v26 = LbxReloadNext_126B42((int)off_1820B4, 12, mainPool_192ED4);
  v27 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 48) = v26;
  v28 = LbxReloadNext_126B42((int)off_1820B4, 13, v27);
  v29 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 52) = v28;
  v30 = LbxReloadNext_126B42((int)off_1820B4, 14, v29);
  v31 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 56) = v30;
  v32 = LbxReloadNext_126B42((int)off_1820B4, 15, v31);
  v33 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 60) = v32;
  v34 = LbxReloadNext_126B42((int)off_1820B4, 16, v33);
  v35 = dword_19C044;
  *(_DWORD *)(dword_19C044 + 64) = v34;
  ServiceAudioTick_FE8BE(v35, (int)v34, v33, a4);
  *(_DWORD *)(dword_19C044 + 68) = LbxReloadNext_126B42((int)off_1820B4, 17, mainPool_192ED4);
  v36 = LbxReloadNext_126B42((int)off_1820B4, 18, mainPool_192ED4);
  v37 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 72) = v36;
  v38 = LbxReloadNext_126B42((int)off_1820B4, 19, v37);
  v39 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 76) = v38;
  v40 = LbxReloadNext_126B42((int)off_1820B4, 27, v39);
  v41 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 92) = v40;
  v42 = LbxReloadNext_126B42((int)off_1820B4, 28, v41);
  v43 = dword_19C044;
  *(_DWORD *)(dword_19C044 + 96) = v42;
  ServiceAudioTick_FE8BE(v43, (int)v42, v41, a4);
  /* vlna 110: totez - asm 0x7ED2E: `mov eax, dword_194044 / mov eax, [eax] /
     mov dx, [eax+2] / mov ax, [eax] / inc edx / inc eax / movsx edx, dx / cwde`.
     Baze je CTYRBAJTOVY slot (plni se `*(_DWORD *)dword_19C044 = v4;` vyse),
     obe slozky jsou 16bitove se znamenkovym rozsirenim. */
  v45 = (int16_t *)(intptr_t)*(uint32_t *)dword_19C044;
  v44 = GetPictureBufferSize_12DAA4((int16_t)(v45[0] + 1), (int16_t)(v45[1] + 1));
  result = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v44);
  dword_19C150 = (int)result;
  return result;
}
// 1820B4: using guessed type char *off_1820B4;
// 192ED4: using guessed type int mainPool_192ED4;
// 19C044: using guessed type int dword_19C044;
// 19C150: using guessed type int dword_19C150;


//----- (0007ED66) --------------------------------------------------------
int sub_7ED66(int a1, int a2)
{
  int16_t v2; // bx
  int16_t v3; // dx
  int result; // eax

  byte_19C062 = 1;
  v2 = word_19983C;
  v3 = word_19983A;
  dword_19C034 = a1;
  word_19983C = 0;
  word_19983A = 0;
  sub_7F701(v3, a2);
  byte_19C062 = 0;
  word_19983C = v2;
  word_19983A = v3;
  return result;
}
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 19C034: using guessed type int dword_19C034;
// 19C062: using guessed type char byte_19C062;


//----- (0007EDC4) --------------------------------------------------------
_DWORD *sub_7EDC4(int16_t *a1)
{
  return sub_7EDF2(a1, 0, 1, 0);
}


//----- (0007EDD9) --------------------------------------------------------
_DWORD *sub_7EDD9(int16_t *a1, unsigned int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  return sub_7EDF2(a1, a1[1], -1, a2);
}


//----- (0007EDF2) --------------------------------------------------------
_DWORD *sub_7EDF2(int16_t *a1, int a2, int a3, unsigned int a4)
{
  int v4; // esi
  int16_t *v5; // edi
  int v6; // eax
  _DWORD *v7; // ecx
  int16_t v8; // bx
  int16_t v9; // si
  int v10; // ebx
  int16_t v11; // dx
  int v12; // edx
  int v13; // eax
  int16_t v16; // [esp+18h] [ebp-14h]
  int16_t *v18; // [esp+20h] [ebp-Ch]
  int16_t v19; // [esp+28h] [ebp-4h]

  v4 = (int)a1;
  v5 = (int16_t *)a2;
  v19 = *a1;
  LOWORD(a1) = a1[1];
  v18 = a1;
  MarkBlock_1112EC(mainPool_192ED4, a2);
  v6 = GetPictureBufferSize_12DAA4(v19, (int16_t)v18);
  v7 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v6 + 100);
  CreateBlankPicture_12D8F5(v19, (int16_t)v18, (int)v7);
  HIWORD(a2) = HIWORD(v4);
  v16 = 1;
  DrawPictureToBitmap_12F578((int)v7, v4);
  if ( a4 )
  {
    if ( a4 <= 2u )
    {
      byte_19C062 = 1;
      dword_19C034 = (int)v7;
      DrawGameMenuScreen_7F206();
    }
    else
    {
      if ( a4 != 3 )
        goto LABEL_9;
      byte_19C062 = 1;
      dword_19C034 = (int)v7;
      DrawGameSettingsScreen_7FA28();
    }
    byte_19C062 = 0;
  }
  else
  {
    byte_19C062 = 1;
    LOWORD(a2) = word_19983C;
    v8 = word_19983A;
    dword_19C034 = (int)v7;
    word_19983C = 0;
    word_19983A = 0;
    sub_7F701(a2, v4);
    byte_19C062 = 0;
    word_19983C = a2;
    word_19983A = v8;
  }
LABEL_9:
  DrawMainMapArea_8440E();
  CopyOffToBack_124DEC();
  sub_124C08();
  do
  {
    v5 = (int16_t *)((char *)v5 + a3 * (v16 * (int16_t)v18 / 100));
    if ( (int16_t)v5 > (int16_t)v18 && (int16_t)a3 > 0 )
      v5 = v18;
    SetPageOff_124D41();
    v9 = (_WORD)v5 + 26;
    SetWindow_128AB6(144, 25, v19 + 144, (int16_t)((_WORD)v5 + 26));
    EnableClipping_12B634();
    if ( v16 == 14 && (int16_t)a3 > 0 )
    {
      v10 = (int)v7;
      v11 = 25;
    }
    else
    {
      v10 = (int)v7;
      v11 = (_WORD)v5 + 21 - (_WORD)v18;
    }
    FlicDraw_12A478(144, v11, v10);
    DisableClipping_12B65C();
    if ( (int16_t)a3 <= 0 )
    {
      v13 = 25;
      v12 = v9 - 25;
      LOBYTE(v13) = v12 <= 25;
    }
    else
    {
      v12 = v9 - 25;
      v13 = (int16_t)v18;
      LOBYTE(v13) = v12 > (int16_t)v18;
    }
    LOBYTE(v12) = v13;
    TogglePagesWithAudio_1077D(v13, v12, v10, v5);
    ++v16;
  }
  while ( !(_BYTE)v12 );
  CopyOffToBack_124DEC();
  return ReleaseBlock_1113CC(mainPool_192ED4, v12);
}
// 7EDF2: could not find valid save-restore pair for ebx
// 192ED4: using guessed type int mainPool_192ED4;
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 19C034: using guessed type int dword_19C034;
// 19C062: using guessed type char byte_19C062;


//----- (0007EFEF) --------------------------------------------------------
_WORD *sub_7EFEF()
{
  _WORD *v0; // ebx
  _WORD *result; // eax
  int16_t v2; // bx

  v0 = (_WORD *)dword_19C038;
  *(_WORD *)(dword_19C038 + 116) = 155 * (100 * (uint8_t)optMusicVolume_199BF0 / 100) / 100;
  v0[59] = 155 * (100 * (uint8_t)optSoundFxVolume_199BEE / 100) / 100;
  v0[60] = (uint8_t)optMusic_199BEF;
  v0[61] = (uint8_t)optSoundFx_199BED;
  v0[72] = (uint8_t)settings_199BDC;
  if ( gameMode_199F3A )
    v0[73] = 0;
  else
    v0[73] = (uint8_t)byte_199BDD;
  result = (_WORD *)dword_19C038;
  *(_WORD *)(dword_19C038 + 148) = (uint8_t)byte_199BDF;
  result[75] = (uint8_t)byte_199BE0;
  result[76] = (uint8_t)byte_199BE1;
  result[77] = (uint8_t)byte_199BE2;
  result[78] = (uint8_t)byte_199BE3;
  result[79] = (uint8_t)byte_199BE4;
  result[80] = (uint8_t)byte_199BE5;
  result[81] = (uint8_t)byte_199BE6;
  result[82] = (uint8_t)byte_199BE7;
  result[83] = (uint8_t)byte_199BE8;
  result[84] = (uint8_t)byte_199BE9;
  v2 = (uint8_t)language_199CAE;
  result[303] = (uint8_t)language_199CAE;
  if ( v2 >= 5 )
    result[303] = 0;
  return result;
}
// 199BDC: using guessed type char settings_199BDC;
// 199BDD: using guessed type char byte_199BDD;
// 199BDF: using guessed type char byte_199BDF;
// 199BE0: using guessed type char byte_199BE0;
// 199BE1: using guessed type char byte_199BE1;
// 199BE2: using guessed type char byte_199BE2;
// 199BE3: using guessed type char byte_199BE3;
// 199BE4: using guessed type char byte_199BE4;
// 199BE5: using guessed type char byte_199BE5;
// 199BE6: using guessed type char byte_199BE6;
// 199BE7: using guessed type char byte_199BE7;
// 199BE8: using guessed type char byte_199BE8;
// 199BE9: using guessed type char byte_199BE9;
// 199BED: using guessed type char optSoundFx_199BED;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BEF: using guessed type char optMusic_199BEF;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 199CAE: using guessed type char language_199CAE;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C038: using guessed type int dword_19C038;


//----- (0007F14C) --------------------------------------------------------
char sub_7F14C()
{
  char result; // al

  settings_199BDC = *(_BYTE *)(dword_19C038 + 144);
  byte_199BDD = *(_BYTE *)(dword_19C038 + 146);
  byte_199BDF = *(_BYTE *)(dword_19C038 + 148);
  byte_199BE0 = *(_BYTE *)(dword_19C038 + 150);
  byte_199BE1 = *(_BYTE *)(dword_19C038 + 152);
  byte_199BE2 = *(_BYTE *)(dword_19C038 + 154);
  byte_199BE3 = *(_BYTE *)(dword_19C038 + 156);
  byte_199BE4 = *(_BYTE *)(dword_19C038 + 158);
  byte_199BE5 = *(_BYTE *)(dword_19C038 + 160);
  byte_199BE6 = *(_BYTE *)(dword_19C038 + 162);
  byte_199BE7 = *(_BYTE *)(dword_19C038 + 164);
  byte_199BE8 = *(_BYTE *)(dword_19C038 + 166);
  result = *(_BYTE *)(dword_19C038 + 606);
  byte_199BE9 = *(_BYTE *)(dword_19C038 + 168);
  language_199CAE = result;
  if ( (uint8_t)result >= 5u )
    language_199CAE = 0;
  return result;
}
// 199BDC: using guessed type char settings_199BDC;
// 199BDD: using guessed type char byte_199BDD;
// 199BDF: using guessed type char byte_199BDF;
// 199BE0: using guessed type char byte_199BE0;
// 199BE1: using guessed type char byte_199BE1;
// 199BE2: using guessed type char byte_199BE2;
// 199BE3: using guessed type char byte_199BE3;
// 199BE4: using guessed type char byte_199BE4;
// 199BE5: using guessed type char byte_199BE5;
// 199BE6: using guessed type char byte_199BE6;
// 199BE7: using guessed type char byte_199BE7;
// 199BE8: using guessed type char byte_199BE8;
// 199BE9: using guessed type char byte_199BE9;
// 199CAE: using guessed type char language_199CAE;
// 19C038: using guessed type int dword_19C038;


//----- (0007F206) --------------------------------------------------------
void DrawGameMenuScreen_7F206()
{
  int v0; // ecx
  int v1; // ebx
  int16_t v2; // dx
  int16_t v3; // ax
  int v4 = 0; // eax
  int v5; // eax
  int v6 = 0; // edx
  uint8_t v7; // cl
  int v8; // ebx
  int16_t *v9; // esi
  int16_t *v10; // ecx
  int16_t *v11; // ebx
  int v12; // ebx
  int v13; // ecx
  int v14; // edx
  int16_t v15; // dx
  char *v16; // ebx
  int v17; // ecx
  int16_t v18; // ax
  int v19; // ecx
  int v20; // ecx
  int v21; // eax
  int v22; // ecx
  int v23; // edx
  int16_t v24; // ax
  char *v25; // ebx
  int v26; // edx
  int16_t v27; // bx
  int16_t v28; // dx
  int16_t v29; // ax
  _BYTE v30[28]; // [esp+0h] [ebp-3Ch] BYREF
  int v31; // [esp+1Ch] [ebp-20h]
  int v32; // [esp+20h] [ebp-1Ch]
  int v33; // [esp+24h] [ebp-18h]
  int v34; // [esp+28h] [ebp-14h]
  int v35; // [esp+2Ch] [ebp-10h]
  int v36; // [esp+30h] [ebp-Ch]
  int v37; // [esp+34h] [ebp-8h]
  _BOOL1 v38; // [esp+38h] [ebp-4h]

  v37 = 2;
  if ( word_199830 == 2 )
    v0 = *(_DWORD *)(dword_19C044 + 44);
  else
    v0 = *(_DWORD *)(dword_19C044 + 56);
  v1 = v0;
  if ( currentScreen_199A08 == 10 )
  {
    FlicDraw_12A478(0, 0, dword_19C088);
    v2 = word_19983A;
    v3 = word_19983C;
    v1 = v0;
  }
  else
  {
    if ( byte_19C062 || !word_19994C )
    {
      if ( !byte_19C062 )
        FlicDraw_12A478(word_19983C, word_19983A, v0);
      goto LABEL_12;
    }
    SetPageOff_124D41();
    DrawMainScreen_84E9D();
    CopyOffToBack_124DEC();
    sub_124C08();
    v2 = word_19983A;
    v3 = word_19983C;
    word_19994C = 0;
  }
  FlicDraw_12A478(v3, v2, v1);
  word_19994C = 0;
LABEL_12:
  v36 = 0;
  v33 = 0;
  v31 = 0;
  while ( 1 )
  {
    v32 = v33;
    qmemcpy(v30, (void *)(dword_192688 + (int16_t)v33), 0x19u);
    HIWORD(v4) = HIWORD(dword_19C038);
    v38 = *(_BYTE *)((int16_t)v36 + dword_19C038 + 170) == 2;
    if ( byte_19C062 )
    {
      v5 = 228;
      LOWORD(v6) = v31 + 36;
    }
    else
    {
      LOWORD(v4) = word_19983C;
      v5 = v4 + 228;
      LOWORD(v6) = v31 + word_19983A + 24 + 12;
    }
    v7 = *(_BYTE *)((int16_t)v36 + dword_19C038 + 550);
    if ( !v7 )
    {
      if ( byte_19C062 )
      {
        v8 = dword_19C034;
        v6 = (int16_t)v6;
        v5 = (int16_t)v5;
        v9 = (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 64);
LABEL_22:
        v10 = (int16_t *)v8;
        v11 = v9;
LABEL_23:
        v5 = AddPictureToBitmap_12F7E6(v5, v6, v11, v10);
        goto LABEL_32;
      }
      v12 = *(_DWORD *)(dword_19C044 + 64);
      goto LABEL_31;
    }
    if ( v7 <= 1u )
      break;
    if ( v7 <= 3u )
    {
      if ( byte_19C062 )
      {
        v6 = (int16_t)v6;
        v5 = (int16_t)v5;
        v11 = (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 72);
        v10 = (int16_t *)dword_19C034;
        goto LABEL_23;
      }
      v12 = *(_DWORD *)(dword_19C044 + 72);
LABEL_31:
      v5 = FlicDraw_12A478(v5, v6, v12);
    }
LABEL_32:
    if ( byte_19C062 )
    {
      v34 = v31 + 24;
      v13 = (int16_t)v37;
      sub_7E6C1(v37, (char *)(dword_19C038 + 564), (char *)(dword_19C038 + 572));
      v35 = 32;
      if ( byte_199BF1 == (_WORD)v36 )
        v14 = dword_19C038 + 572;
      else
        v14 = dword_19C038 + 564;
      SetFontStyle_120BB5(v13, v14);
      if ( word_199830 == 3 )
      {
        if ( v38 )
        {
          v15 = v34;
          v16 = aInvalid;
          v17 = dword_19C034;
          v18 = v35 + 4;
LABEL_39:
          PrintToBitmap_122A6E(v18, v15, (int)v16, v17);
          goto LABEL_54;
        }
        v19 = 37 * (int16_t)v36;
        if (saveSlotInfo_199699[1 + v19/37].name[0])
        {
          v15 = v34;
          v16 = &saveSlotInfo_199699[1 + v19/37];
          v17 = dword_19C034;
          v18 = v35 + 4;
          goto LABEL_39;
        }
      }
      else
      {
        v20 = 37 * (int16_t)v36;
        if (saveSlotInfo_199699[1 + v20/37].name[0])
        {
          v15 = v34;
          if ( v38 )
          {
            v18 = v35;
            v16 = aInvalid;
            v17 = dword_19C034;
          }
          else
          {
            v16 = &saveSlotInfo_199699[1 + v20/37];
            v17 = dword_19C034;
            v18 = v35;
          }
          goto LABEL_39;
        }
      }
    }
    else
    {
      LOWORD(v5) = word_19983C;
      v21 = v5 + 32;
      v35 = v21;
      LOWORD(v21) = word_19983A;
      v34 = v21 + 24 + v31;
      if ( word_199830 == 2 )
      {
        v22 = (int16_t)v37;
        sub_7E6C1(v37, (char *)(dword_19C038 + 564), (char *)(dword_19C038 + 572));
        if ( byte_199BF1 == (_WORD)v36 )
          v23 = dword_19C038 + 572;
        else
          v23 = dword_19C038 + 564;
        SetFontStyle_120BB5(v22, v23);
        if ( v38 )
        {
          v24 = v35;
          v25 = aInvalid;
        }
        else
        {
          v25 = &saveSlotInfo_199699[1 + (int16_t)v36];
          v24 = v35;
        }
        Print_1212B3(v24, v34, (int)v25);
      }
    }
LABEL_54:
    qmemcpy(v30, (void *)((int16_t)v32 + dword_192688), 0x19u);
    sub_7E6C1(1u, (char *)(dword_19C038 + 564), (char *)(dword_19C038 + 572));
    if ( byte_199BF1 == (_WORD)v36 )
      v26 = dword_19C038 + 572;
    else
      v26 = dword_19C038 + 564;
    SetFontStyle_120BB5(1, v26);
    if ( word_199830 == 3 )
      v35 += 2;
    v27 = v34 + 14;
    if ( byte_19C062 )
    {
      PrintToBitmap_122A6E(v35, v27, (int)v30, dword_19C034);
    }
    else if ( strcmp(&unk_19C048, &saveSlotInfo_199699[1 + (int16_t)v36]) )
    {
      Print_1212B3(v35, v27, (int)v30);
    }
    qmemcpy(v30, (void *)(dword_19268C + (int16_t)v32), 0x19u);
    v28 = v34 + 14;
    v29 = v35 + 100;
    if ( byte_19C062 )
      PrintToBitmap_122A6E(v29, v28, (int)v30, dword_19C034);
    else
      Print_1212B3(v29, v28, (int)v30);
    v33 += 25;
    ++v36;
    v31 += 31;
    if ( (int16_t)v36 >= 10 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0C je epilog funkce */
  }
  if ( byte_19C062 )
  {
    v8 = dword_19C034;
    v6 = (int16_t)v6;
    v5 = (int16_t)v5;
    v9 = (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 68);
    goto LABEL_22;
  }
  v12 = *(_DWORD *)(dword_19C044 + 68);
  goto LABEL_31;
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 199830: using guessed type int16_t word_199830;
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199BF1: using guessed type char byte_199BF1;
// 19C034: using guessed type int dword_19C034;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C062: using guessed type char byte_19C062;
// 19C088: using guessed type int dword_19C088;


//----- (0007F701) --------------------------------------------------------
void sub_7F701(int a1, int a2)
{
  int v2 = 0; // eax
  int v3; // esi
  int v4; // edi
  int v5; // edx
  int v6; // eax
  int v7; // ebx
  int v8; // eax
  int16_t v9; // di
  int16_t v10; // si
  int16_t v11; // di
  _BYTE v12[8]; // [esp+0h] [ebp-28h]
  int v13; // [esp+8h] [ebp-20h]
  int v14; // [esp+Ch] [ebp-1Ch]
  int v15; // [esp+10h] [ebp-18h]
  int v16; // [esp+14h] [ebp-14h]
  int v17; // [esp+18h] [ebp-10h]
  int v18; // [esp+1Ch] [ebp-Ch]
  int v19; // [esp+20h] [ebp-8h]
  int v20; // [esp+24h] [ebp-4h]

  LOWORD(v2) = sub_113F8C();
  LOWORD(a2) = word_19983C;
  v15 = v2;
  HIWORD(v2) = HIWORD(dword_19C038);
  v3 = a2 + 62;
  v4 = 1;
  v18 = v3;
  LOWORD(a1) = *(_WORD *)(dword_19C038 + 116);
  LOWORD(v2) = *(_WORD *)(dword_19C038 + 118);
  v5 = v3 + a1;
  v12[0] = -115;
  v13 = v5;
  v6 = v3 + v2;
  LOWORD(v5) = word_19983A;
  v14 = v6;
  v5 += 194;
  LOWORD(v6) = word_19983A;
  v19 = v5;
  v6 += 216;
  LOWORD(v5) = word_19983A;
  v20 = v6;
  LOWORD(v6) = word_19983A;
  v16 = v5 + 207;
  v17 = v6 + 229;
  do
  {
    v7 = (int16_t)v4;
    v8 = (int16_t)v4++ / 2 + 153;
    v12[v7] = v8;
  }
  while ( (int16_t)v4 < 8 );
  if ( !byte_19C062 )
  {
    DrawMainScreen_84E9D();
    FlicDraw_12A478(word_19983C, word_19983A, *(_DWORD *)dword_19C044);
    if ( !byte_19C064 )
    {
      FlicDraw_12A478(word_19983C + 147, word_19983A + 43, *(_DWORD *)(dword_19C044 + 92));
      FlicDraw_12A478(word_19983C + 40, word_19983A + 88, *(_DWORD *)(dword_19C044 + 96));
      byte_19C064 = 0;
    }
    word_19994C = 0;
  }
  if ( gameMode_199F3A && byte_19C062 )
  {
    CreateBlankPicture_12D8F5(*(int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 92), *(int16_t *)(*(_DWORD *)(dword_19C044 + 92) + 2), dword_19C150);
    AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 92), (int16_t *)dword_19C150);
    AddPictureToBitmap_12F7E6(147, 43, (int16_t *)dword_19C150, (int16_t *)dword_19C034);
    CreateBlankPicture_12D8F5(*(int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 96), *(int16_t *)(*(_DWORD *)(dword_19C044 + 96) + 2), dword_19C150);
    AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 96), (int16_t *)dword_19C150);
    AddPictureToBitmap_12F7E6(40, 88, (int16_t *)dword_19C150, (int16_t *)dword_19C034);
  }
  if ( byte_19C062 )
  {
    /* vlna 110: asm 0x7F8DA konci `movsx edx, ax` / `cwde`, tedy OBA rozmery
       jsou 16bitove. v13/v3/v16/v19 vznikly z `mov si, word_19183C` a
       `mov dx, [eax+74h]`, takze horni pulka je neinicializovana - bez orezu
       slo do CreateBlankPicture_12D8F5 obrovske w/h a memset32 prestrelil buffer. */
    CreateBlankPicture_12D8F5((int16_t)(v13 - v3 + 1), (int16_t)(v16 - v19 + 1), dword_19C150);
    AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 28), (int16_t *)dword_19C150);
    AddPictureToBitmap_12F7E6((int16_t)v3, (int16_t)v19, (int16_t *)dword_19C150, (int16_t *)dword_19C034);
  }
  else
  {
    v9 = v19;
    SetWindow_128AB6((int16_t)v3, (int16_t)v19, (int16_t)v13, (int16_t)v16);
    EnableClipping_12B634();
    FlicDraw_12A478((int16_t)v3, v9, *(_DWORD *)(dword_19C044 + 28));
    ResetWindow_128BE7();
    DisableClipping_12B65C();
  }
  if ( byte_19C062 )
  {
    CreateBlankPicture_12D8F5((int16_t)(v14 - v18 + 1), (int16_t)(v17 - v20 + 1), dword_19C150);
    AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 28), (int16_t *)dword_19C150);
    AddPictureToBitmap_12F7E6((int16_t)v18, (int16_t)v20, (int16_t *)dword_19C150, (int16_t *)dword_19C034);
  }
  else
  {
    v10 = v20;
    v11 = v18;
    SetWindow_128AB6((int16_t)v18, (int16_t)v20, (int16_t)v14, (int16_t)v17);
    EnableClipping_12B634();
    FlicDraw_12A478(v11, v10, *(_DWORD *)(dword_19C044 + 28));
    ResetWindow_128BE7();
    DisableClipping_12B65C();
  }
  if ( (_WORD)v15 == word_19C05C )
  {
    sub_80892();
  }
  else if ( (_WORD)v15 == word_19C060 )
  {
    sub_80918(0);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0C je epilog funkce */
}
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 19994C: using guessed type int16_t word_19994C;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C034: using guessed type int dword_19C034;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C05C: using guessed type int16_t word_19C05C;
// 19C060: using guessed type int16_t word_19C060;
// 19C062: using guessed type char byte_19C062;
// 19C064: using guessed type char byte_19C064;
// 19C150: using guessed type int dword_19C150;


//----- (0007FA28) --------------------------------------------------------
void DrawGameSettingsScreen_7FA28()
{
  int v0; // edx
  int16_t v1; // si
  int v2; // edi
  int v3 = 0; // eax
  int v4; // edx
  int v5; // eax
  int16_t v6; // bx
  int v7; // ecx
  int16_t v8; // bx
  int16_t v9; // dx
  int v10; // ecx
  int16_t v11; // di
  char *v12; // eax
  int16_t v13; // si
  int v14; // edx
  int v15; // ecx
  char *v16; // eax
  int v17; // edx
  int v18; // ecx
  char *v19; // eax
  int v20; // ecx
  char *v21; // eax
  int v22; // edx
  int v23; // ecx
  char *v24; // eax
  int v25; // edx
  int v26; // ecx
  char *v27; // eax
  int v28; // edx
  int v29; // ecx
  char *v30; // eax
  int v31; // edx
  int v32; // ecx
  char *v33; // eax
  int v34; // ecx
  char *v35; // eax
  int v36; // ecx
  char *v37; // eax
  int v38; // ecx
  char *v39; // eax
  int v40; // ecx
  char *v41; // eax
  int v42; // ecx
  char *v43; // eax
  int v44; // edi
  int16_t v45; // si
  int v46; // edx
  int v47; // edx
  int16_t v48; // cx
  char *v49; // eax
  int16_t v50; // si
  int16_t v51; // di
  char *v52; // eax
  int16_t v53; // di
  char *v54; // eax
  int16_t v55; // dx
  char *v56; // eax
  int16_t v57; // di
  char *v58; // eax
  int16_t v59; // di
  char *v60; // eax
  int16_t v61; // di
  char *v62; // eax
  int16_t v63; // di
  char *v64; // eax
  int16_t v65; // di
  char *v66; // eax
  int16_t v67; // dx
  char *v68; // eax
  int16_t v69; // dx
  char *v70; // eax
  int16_t v71; // dx
  char *v72; // eax
  int16_t v73; // dx
  char *v74; // eax
  _BYTE v75[8]; // [esp+0h] [ebp+2h] BYREF
  int v76; // [esp+8h] [ebp+Ah]
  int v77; // [esp+Ch] [ebp+Eh]
  int v78; // [esp+10h] [ebp+12h]
  int v79; // [esp+14h] [ebp+16h]
  int v80; // [esp+18h] [ebp+1Ah]
  int v81; // [esp+1Ch] [ebp+1Eh]
  int v82; // [esp+20h] [ebp+22h]
  int v83; // [esp+24h] [ebp+26h]
  int v84; // [esp+28h] [ebp+2Ah]
  int v85; // [esp+2Ch] [ebp+2Eh]
  int v86; // [esp+30h] [ebp+32h]
  int v87; // [esp+34h] [ebp+36h]
  int v88; // [esp+38h] [ebp+3Ah]
  int v89; // [esp+3Ch] [ebp+3Eh]
  int v90; // [esp+40h] [ebp+42h]
  int v91; // [esp+44h] [ebp+46h]
  int v92; // [esp+48h] [ebp+4Ah]
  int v93; // [esp+4Ch] [ebp+4Eh]
  int v94; // [esp+50h] [ebp+52h]
  int v95; // [esp+54h] [ebp+56h]
  int v96; // [esp+58h] [ebp+5Ah]
  int v97; // [esp+5Ch] [ebp+5Eh]
  int v98; // [esp+60h] [ebp+62h]
  int v99; // [esp+64h] [ebp+66h]
  int v100; // [esp+68h] [ebp+6Ah]
  int v101; // [esp+6Ch] [ebp+6Eh]
  int v102; // [esp+70h] [ebp+72h]
  int v103; // [esp+74h] [ebp+76h]
  int v104; // [esp+78h] [ebp+7Ah]
  int v105; // [esp+7Ch] [ebp+7Eh]

  byte_199F34 = 85;
  v101 = 0;
  qmemcpy(v75, BuildColorRamp_8E5C5(2u, 85, 126), sizeof(v75));
  if ( !byte_19C062 && word_19994C )
  {
    SetPageOff_124D41();
    DrawMainScreen_84E9D();
    CopyOffToBack_124DEC();
    sub_124C08();
    word_19994C = 0;
  }
  if ( !byte_19C062 )
    FlicDraw_12A478(word_19983C, word_19983A, *(_DWORD *)(dword_19C044 + 32));
  SetFontStyleOutline_120D79(2, (int)v75);
  v0 = v75[0];
  v1 = 0;
  SetFontEffectColors_120DED(0, v75[0]);
  v2 = 0;
  SetFontCharSpacing_120E8C(1);
  while ( 1 )
  {
    LOWORD(v0) = word_19983C;
    LOWORD(v3) = word_19983A;
    v4 = v0 + 26;
    v5 = v3 + 41;
    v79 = v4;
    if ( v1 >= 13 )
      break;
    v92 = v2 + v5;
    FlicSetFrame_12B753(*(_DWORD *)(dword_19C044 + 36), *(int16_t *)(2 * v1 + dword_19C038 + 144));
    if ( byte_19C062 )
    {
      AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 36), (int16_t *)dword_19C150);
      v0 = (int16_t)(v92 - word_19983A);
      v3 = AddPictureToBitmap_12F7E6((int16_t)(v79 - word_19983C), v0, (int16_t *)dword_19C150, (int16_t *)dword_19C034);
    }
    else
    {
      v0 = (int16_t)v92;
      v3 = FlicDraw_12A478(v79, v92, *(_DWORD *)(dword_19C044 + 36));
    }
    v2 += 17;
    ++v1;
  }
  if ( byte_19C062 )
  {
    v6 = 26;
    v7 = 41;
  }
  else
  {
    v6 = v4;
    v7 = v5;
  }
  v98 = v7 + 17 * (v101 + 2) + 2;
  v87 = v101 + 3;
  v82 = v101 + 4;
  v91 = 17 * (v101 + 1) + v7 + 2;
  v85 = v101 + 5;
  v81 = 17 * (v101 + 3) + v7;
  v94 = v81 + 2;
  v89 = 17 * (v101 + 4) + v7;
  v84 = v101 + 7;
  v96 = v89 + 2;
  v88 = v101 + 8;
  v99 = v7 + 17 * (v101 + 5) + 2;
  v86 = v101 + 9;
  v97 = 17 * (v101 + 6) + v7 + 2;
  v102 = v7 + 17 * (v101 + 7) + 2;
  v83 = v101 + 10;
  v105 = v7 + 17 * (v101 + 8) + 2;
  v80 = 17 * (v101 + 9);
  v100 = v7 + v80;
  v90 = v101 + 12;
  v95 = v7 + 17 * (v101 + 10) + 2;
  v8 = v6 + 4;
  v9 = 17 * v101 + v7 + 2;
  v103 = v7 + v80 + 2;
  v104 = v7 + 17 * (v101 + 11) + 2;
  v93 = 17 * (v101 + 12) + v7 + 2;
  if ( byte_19C062 )
  {
    v10 = dword_19C034;
    v11 = v8 + *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 36);
    v12 = GetHString_7A990(0xA6u);
    v13 = v11;
    v76 = v9;
    PrintToBitmap_122A6E(v11, v9, (int)v12, v10);
    v11 += 150;
    PrintToBitmap_122A6E(v11, v76, (int)aAltF1, dword_19C034);
    v14 = (int16_t)v91;
    v15 = dword_19C034;
    v16 = GetHString_7A990(0xA7u);
    v76 = v14;
    PrintToBitmap_122A6E(v13, v14, (int)v16, v15);
    PrintToBitmap_122A6E(v11, v76, (int)aAltF2, dword_19C034);
    v17 = (int16_t)v98;
    v18 = dword_19C034;
    v19 = GetHString_7A990(0xA8u);
    v77 = v17;
    PrintToBitmap_122A6E(v13, v17, (int)v19, v18);
    PrintToBitmap_122A6E(v11, v77, (int)aAltF3, dword_19C034);
    LOWORD(v17) = v94;
    v20 = dword_19C034;
    v21 = GetHString_7A990(0xA9u);
    PrintToBitmap_122A6E(v13, v17, (int)v21, v20);
    v22 = (int16_t)v96;
    v23 = dword_19C034;
    v24 = GetHString_7A990(0xAAu);
    v76 = v22;
    PrintToBitmap_122A6E(v13, v22, (int)v24, v23);
    PrintToBitmap_122A6E(v11, v76, (int)aAltF5, dword_19C034);
    v25 = (int16_t)v99;
    v26 = dword_19C034;
    v27 = GetHString_7A990(0xABu);
    v78 = v25;
    PrintToBitmap_122A6E(v13, v25, (int)v27, v26);
    PrintToBitmap_122A6E(v11, v78, (int)aAltF6, dword_19C034);
    v28 = (int16_t)v97;
    v29 = dword_19C034;
    v30 = GetHString_7A990(0xACu);
    v76 = v28;
    PrintToBitmap_122A6E(v13, v28, (int)v30, v29);
    PrintToBitmap_122A6E(v11, v76, (int)aAltF7, dword_19C034);
    v31 = (int16_t)v102;
    v32 = dword_19C034;
    v33 = GetHString_7A990(0xADu);
    v76 = v31;
    PrintToBitmap_122A6E(v13, v31, (int)v33, v32);
    PrintToBitmap_122A6E(v11, v76, (int)aAltF8, dword_19C034);
    LOWORD(v31) = v105;
    v34 = dword_19C034;
    v35 = GetHString_7A990(0xAEu);
    PrintToBitmap_122A6E(v13, v31, (int)v35, v34);
    LOWORD(v31) = v103;
    v36 = dword_19C034;
    v37 = GetHString_7A990(0xAFu);
    PrintToBitmap_122A6E(v13, v31, (int)v37, v36);
    LOWORD(v31) = v95;
    v38 = dword_19C034;
    v39 = GetHString_7A990(0xB0u);
    PrintToBitmap_122A6E(v13, v31, (int)v39, v38);
    LOWORD(v31) = v104;
    v40 = dword_19C034;
    v41 = GetHString_7A990(0xB1u);
    PrintToBitmap_122A6E(v13, v31, (int)v41, v40);
    LOWORD(v31) = v93;
    v42 = dword_19C034;
    v43 = GetHString_7A990(0x187u);
    v44 = 41;
    PrintToBitmap_122A6E(v13, v31, (int)v43, v42);
    v45 = 0;
    do
    {
      v46 = *(int16_t *)(2 * v45++ + dword_19C038 + 144);
      FlicSetFrame_12B753(*(_DWORD *)(dword_19C044 + 36), v46);
      v47 = (int16_t)v44;
      v44 += 17;
      AddPictureToBitmap_12F7E6(26, v47, (int16_t *)(intptr_t)*(uint32_t *)(dword_19C044 + 36), (int16_t *)dword_19C034);
    }
    while ( v45 < 13 );
  }
  else
  {
    v48 = v8 + *(_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 36);
    v49 = GetHString_7A990(0xA6u);
    v50 = v48;
    Print_1212B3(v48, v9, (int)v49);
    v48 += 150;
    Print_1212B3(v48, v9, (int)aAltF1_0);
    v51 = v91;
    v52 = GetHString_7A990(0xA7u);
    Print_1212B3(v50, v51, (int)v52);
    Print_1212B3(v48, v51, (int)aAltF2_0);
    v53 = v98;
    v54 = GetHString_7A990(0xA8u);
    Print_1212B3(v50, v53, (int)v54);
    Print_1212B3(v48, v53, (int)aAltF3_0);
    v55 = v94;
    v56 = GetHString_7A990(0xA9u);
    Print_1212B3(v50, v55, (int)v56);
    v57 = v96;
    v58 = GetHString_7A990(0xAAu);
    Print_1212B3(v50, v57, (int)v58);
    Print_1212B3(v48, v57, (int)aAltF4);
    v59 = v99;
    v60 = GetHString_7A990(0xABu);
    Print_1212B3(v50, v59, (int)v60);
    Print_1212B3(v48, v59, (int)aAltF5_0);
    v61 = v97;
    v62 = GetHString_7A990(0xACu);
    Print_1212B3(v50, v61, (int)v62);
    Print_1212B3(v48, v61, (int)aAltF6_0);
    v63 = v102;
    v64 = GetHString_7A990(0xADu);
    Print_1212B3(v50, v63, (int)v64);
    Print_1212B3(v48, v63, (int)aAltF7_0);
    v65 = v105;
    v66 = GetHString_7A990(0xAEu);
    Print_1212B3(v50, v65, (int)v66);
    Print_1212B3(v48, v65, (int)aAltF8_0);
    v67 = v103;
    v68 = GetHString_7A990(0xAFu);
    Print_1212B3(v50, v67, (int)v68);
    v69 = v95;
    v70 = GetHString_7A990(0xB0u);
    Print_1212B3(v50, v69, (int)v70);
    v71 = v104;
    v72 = GetHString_7A990(0xB1u);
    Print_1212B3(v50, v71, (int)v72);
    v73 = v93;
    v74 = GetHString_7A990(0x187u);
    Print_1212B3(v50, v73, (int)v74);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7E505 je epilog funkce */
}
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 19994C: using guessed type int16_t word_19994C;
// 199F34: using guessed type char byte_199F34;
// 19C034: using guessed type int dword_19C034;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C062: using guessed type char byte_19C062;
// 19C150: using guessed type int dword_19C150;


//----- (0008012F) --------------------------------------------------------
void LoadSaveScreen_8012F(int a1, int a2)
{
  int v2; // ebx
  int v3; // eax
  int v4; // edx
  _DWORD *v5; // eax
  int v6; // eax
  int v7 = 0; // eax
  int16_t v8[278]; // [esp+0h] [ebp-240h] BYREF
  int16_t v9; // [esp+22Ch] [ebp-14h] BYREF
  int v10; // [esp+230h] [ebp-10h]
  int v11; // [esp+234h] [ebp-Ch] BYREF
  int16_t v12; // [esp+238h] [ebp-8h] BYREF
  char v13; // [esp+23Ch] [ebp-4h]

  v13 = 1;
  v11 = 0;
  byte_199F1A = 1;
  byte_19C066 = 0;
  LOWORD(a1) = word_199830;
  v10 = a1;
  ClearFields_11C2F0();
  byte_199F09 = 0;
  qmemcpy(v8, &settings_199BDC, 0x229u);
  if ( (uint16_t)word_199830 >= 4u )
    word_199830 = 0;
  sub_7D892();
  SetPageOff_124D41();
  DrawMainScreen_84E9D();
  CopyOffToBack_124DEC();
  sub_124C08();
  word_19994C = 0;
  v2 = 632;
  sub_7EA5C(0, a2, 632, v8);
  v4 = -1;
  GetRemainingBlockSpace_111499(mainPool_192ED4);
  memset(dword_19C038, -1, 632);
  sub_7EFEF();
  while ( 1 )
  {
    DeactivateAutoFunction_119281();
    byte_19C06A = 1;
    if ( v13 )
    {
      if ( byte_199BE2 )
      {
        SetPageOff_124D41();
        v2 = 1;
        v4 = 0;
        v5 = sub_7EDF2((int16_t *)(intptr_t)*(uint32_t *)dword_19C044, 0, 1, 0);
      }
      else
      {
        SetPageOff_124D41();
        DrawMainScreen_84E9D();
        CopyOffToBack_124DEC();
        sub_124C08();
        word_19994C = 0;
      }
      v13 = 0;
    }
    else
    {
      SetPageOff_124D41();
      DrawMainScreen_84E9D();
      CopyOffToBack_124DEC();
      sub_124C08();
      word_19994C = 0;
    }
    if ( word_199830 == 2 || word_199830 == 3 )
    {
      sub_1131F0(0, v4);
      LoadSaveSlotNames_80556();
      returnScreen_199A10 = (uint8_t)lastScreen_199F19;
    }
    ClearFields_11C2F0();
    v4 = (int)&v9;
    DrawSaveSlotList_7D061(&v12, &v9);
    switch ( word_199830 )
    {
      case 0:
        GameMenuScreen_7DD41((int)&v11, v8, byte_199E05);
        break;
      case 1:
        GameSettingsScreen_7E00F(&v11);
        break;
      case 2:
        LoadGameSlots_7DA76(&v11, (int)&v9, v2, 0);
        break;
      case 3:
        ChooseSaveSlot_7E154((int)&v11);
        break;
      default:
        break;
    }
    if ( (_WORD)v11 )
    {
      if ( !byte_19C068 )
      {
        sub_7F14C();
        LoadSettings_12030();
      }
      currentScreen_199A08 = returnScreen_199A10;
      DeactivateAutoFunction_119281();
      ClearFields_11C2F0();
      if ( byte_199BE2 && !*(_BYTE *)(dword_19C044 + 100) && !byte_19C068 )
      {
        byte_19C064 = 1;
        SetPageOff_124D41();
        sub_7F701((int)&v9, (int)byte_199E05);
        TogglePagesWithAudio_1077D(0, (int)&v9, v2, v8);
        MarkTime_12C2A0();
        ReleaseTime_12C2C6(7);
        SetPageOff_124D41();
        v2 = -1;
        v4 = *(int16_t *)(*(_DWORD *)dword_19C044 + 2);
        sub_7EDF2((int16_t *)(intptr_t)*(uint32_t *)dword_19C044, v4, -1, 0);
      }
      if ( currentScreen_199A08 == 13 )
      {
        FadeOut_C5BB9();
      }
      else if ( !byte_19C066 )
      {
        ClearFields_11C2F0();
        sub_1172D4();
        byte_199F28 = 1;
        AllocMainScreenBuffers_82348();
        SetPageOff_124D41();
        LOWORD(v7) = DrawMainScreen_84E9D();
        TogglePagesWithAudio_1077D(0, v4, v2, v8);
        sub_1172FC();
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0C je epilog funkce */
    }
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 199830: using guessed type int16_t word_199830;
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BDC: using guessed type char settings_199BDC;
// 199BE2: using guessed type char byte_199BE2;
// 199F09: using guessed type char byte_199F09;
// 199F19: using guessed type char lastScreen_199F19;
// 199F1A: using guessed type char byte_199F1A;
// 199F28: using guessed type char byte_199F28;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C064: using guessed type char byte_19C064;
// 19C066: using guessed type char byte_19C066;
// 19C068: using guessed type char byte_19C068;
// 19C06A: using guessed type char byte_19C06A;


//----- (000803D9) --------------------------------------------------------
int sub_803D9()
{
  _DWORD *v0; // eax
  int v1; // ebx
  _DWORD *v2; // eax
  int v3; // ebx
  _DWORD *v4; // eax
  int v5; // ebx
  _DWORD *v6; // eax
  int v7; // ebx
  _DWORD *v8; // eax
  int v9; // ebx
  _DWORD *v10; // eax
  int v11; // ebx
  _DWORD *v12; // edx
  int result; // eax

  v0 = LbxReloadNext_126B42((int)off_1820B4, 20, mainPool_192ED4);
  v1 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 44) = v0;
  v2 = LbxReloadNext_126B42((int)off_1820B4, 21, v1);
  v3 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 48) = v2;
  v4 = LbxReloadNext_126B42((int)off_1820B4, 22, v3);
  v5 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 52) = v4;
  v6 = LbxReloadNext_126B42((int)off_1820B4, 23, v5);
  v7 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 64) = v6;
  v8 = LbxReloadNext_126B42((int)off_1820B4, 24, v7);
  v9 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 68) = v8;
  v10 = LbxReloadNext_126B42((int)off_1820B4, 25, v9);
  v11 = mainPool_192ED4;
  *(_DWORD *)(dword_19C044 + 72) = v10;
  v12 = LbxReloadNext_126B42((int)off_1820B4, 26, v11);
  result = dword_19C044;
  *(_DWORD *)(dword_19C044 + 76) = v12;
  return result;
}
// 1820B4: using guessed type char *off_1820B4;
// 192ED4: using guessed type int mainPool_192ED4;
// 19C044: using guessed type int dword_19C044;


//----- (000804B7) --------------------------------------------------------
char InitMainMenu_804B7(_WORD *a1)
{
  char v2; // al

  word_199830 = 2;
  byte_19C06A = 1;
  dword_19C088 = (int)LbxReload_126AFD((int)aMainmenuLbx_0, 21, mainPool_192ED4);
  dword_19C044 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 101);
  dword_19C038 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 632);
  memset(dword_19C044, 0, 101);
  memset(dword_19C038, -1, 632);
  LoadMonthNames_7E913();
  sub_803D9();
  LoadSaveSlotNames_80556();
  v2 = LoadGameSlots_7DA76(a1, -1, 632, (int)a1);   /* wave 184: 80544 result */
  LOBYTE(a1) = v2;
  ClearFields_11C2F0();
  return (char)a1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192ED4: using guessed type int mainPool_192ED4;
// 199830: using guessed type int16_t word_199830;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;
// 19C06A: using guessed type char byte_19C06A;
// 19C088: using guessed type int dword_19C088;


//----- (00080556) --------------------------------------------------------
void LoadSaveSlotNames_80556()
{
  int v0; // edx
  int v1; // ecx
  int i; // eax
  int v3; // ebx
  int v4; // eax
  int16_t v5; // bx
  char *v6; // eax
  _BOOL1 v7; // bl
  _BYTE v8[25]; // [esp+0h] [ebp-20h] BYREF
  int v9; // [esp+1Ch] [ebp-4h]

  ReadSaveSlotInfo_11C83(dword_19C038);   /* vlna 111: asm `mov eax, dword_194038` */
  v0 = 0;
  do
  {
    v1 = strlen(&saveSlotInfo_199699[1 + (int16_t)v0]);
    for ( i = v1; (int16_t)i < 37; ++i )
    {
      v1 = 37 * (int16_t)v0;
      v3 = (int16_t)i;
      /* vlna 111: asm ma `mov byte_1916BE[ecx+ebx], 0` s ecx = 37*v0 (BAJTOVY
         posun slotu) a ebx = i (bajt UVNITR slotu) - je to dopnuti zbytku
         37bajtoveho slotu nulami. Port indexoval po SLOTECH, takze psal na
         indexy 1..37 jedenactiprvkoveho pole. */
      ((char *)&saveSlotInfo_199699[1 + v1/37])[v3] = 0;
    }
    ++v0;
  }
  while ( (int16_t)v0 < 10 );
  sub_1131F0(i, v0);
  sub_7E752(dword_19268C);
  sub_1131F0(0, v0);
  v5 = 0;
  DrawSaveGameList_7E7FF(dword_19C038, dword_192688, 0, v1);
  v9 = 0;
  while ( 1 )
  {
    qmemcpy(v8, (void *)(dword_192688 + (int16_t)v9), sizeof(v8));
    if ( !saveSlotInfo_199699[1 + v5].name[0] && v8[0])
    {
      v6 = GetHString_7A990(0xCBu);
      sprintf(&saveSlotInfo_199699[1 + v5], v6, v5);
    }
    ++v5;
    v9 += 25;
    if ( v5 >= 10 )
    {
      v7 = 1;
      if ( (uint16_t)byte_199BF1 <= 9u )
        v7 = *(int32_t *)(dword_19C038 + 4 * byte_199BF1) <= 0;   /* wave 182: 0x80640 jle, stardate -1 = empty slot */
      if ( v7 )
        byte_199BF1 = -1;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0C je epilog funkce */
    }
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 199BF1: using guessed type char byte_199BF1;
// 19C038: using guessed type int dword_19C038;


//----- (00080658) --------------------------------------------------------
void sub_80658(char *a1)
{
  if ( *a1 == 3 )
  {
    memmove(a1, a1 + 1, (int16_t)strlen(a1));
    a1[(int16_t)sub_8FE65(a1, "\x01")] = 0;   /* wave 182: 0x8068A var_4 = "\1" - cut at the cursor mark */
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7D88C je epilog funkce */
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);


//----- (000806A2) --------------------------------------------------------
int sub_806A2(char *a1, int a2)
{
  int16_t v2; // cx
  int result; // eax
  _BYTE *v4; // [esp+0h] [ebp+7Ah]
  /* wave 182: var_D0 is one 204-byte buffer - the 03 prefix and the text must
     be adjacent (split locals got padding and broke the save name) */
  _BYTE blk806A2[204];
#define v5 blk806A2[0]
#define v6 (blk806A2 + 1)

  /* vlna 112: `v4` byla NEINICIALIZOVANA - opet spillnuty registrovy argument
     (asm `enter 0CCh,0` / `push eax` / `sub ebp, 14Ah`, pak
     `mov esi, [ebp+14Ah+var_D0]`). Je to `a1`, ne samostatna lokalka. */
  v4 = (_BYTE *)a1;
  v2 = strlen(a1);
  result = memset(&v5, 0, 201);
  if ( v2 <= 200 )
  {
    result = v2;
    if ( v2 < a2 - 2 && *v4 != 3 )
    {
      v5 = 3;
      qmemcpy(v6, v4, v2);
      v6[v2] = 1;
      qmemcpy(v4, &v5, v2 + 2);
    }
  }
  return result;
#undef v5
#undef v6
}
// 806E4: v4 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);


//----- (00080715) --------------------------------------------------------
int16_t ConfirmSaveGame_80715(_WORD *a1)
{
  char *v2; // eax
  int16_t result; // ax
  int v4; // [esp-8h] [ebp-F8h]
  char *v5; // [esp-4h] [ebp-F4h]
  _BYTE v6[200]; // [esp+0h] [ebp-F0h] BYREF
  int slotDates[10];   /* vlna 111: [ebp-28h], vystup ReadSaveSlotInfo_11C83 */

  ReadSaveSlotInfo_11C83((int)slotDates);   /* vlna 111: asm `lea eax, [ebp+var_28]`, 40 B za v6 */
  v5 = &saveSlotInfo_199699[1 + byte_199BF1];
  v4 = byte_199BF1;
  v2 = GetHString_7A990(0xCCu);
  sprintf(v6, v2, v4, v5);
  result = ShowMessageByType_7A25F(&byte_199F28, (int)v6, 1);
  if ( result )
  {
    SaveGame_1160B(byte_199BF1, (int)v6, 1, (int)a1);
    byte_19C1A2 = 1;
    result = currentScreen_199A08;
    *a1 = 1;
    returnScreen_199A10 = result;
  }
  else
  {
    word_19994C = 1;
    *a1 = 0;
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19994C: using guessed type int16_t word_19994C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BF1: using guessed type char byte_199BF1;
// 199F28: using guessed type char byte_199F28;
// 19C1A2: using guessed type char byte_19C1A2;


//----- (000807A6) --------------------------------------------------------
char ConfirmLoadGame_807A6(_WORD *a1)
{
  char *v2; // eax
  int16_t v3; // ax
  int v5; // [esp-8h] [ebp-F8h]
  char *v6; // [esp-4h] [ebp-F4h]
  _BYTE v7[200]; // [esp+0h] [ebp-F0h] BYREF
  int slotDates[10];   /* vlna 111: [ebp-28h], vystup ReadSaveSlotInfo_11C83 */

  ReadSaveSlotInfo_11C83((int)slotDates);   /* vlna 111: asm `lea eax, [ebp+var_28]`, 40 B za v7 */
  v6 = &saveSlotInfo_199699[1 + byte_199BF1];
  v5 = byte_199BF1;
  v2 = GetHString_7A990(0xCDu);
  sprintf(v7, v2, v5, v6);
  v3 = ShowMessageByType_7A25F(&byte_199F28, (int)v7, 1);
  if ( v3 )
  {
    LOBYTE(v3) = LoadGame_10E2F(byte_199BF1, (int)v7, 1, (int)a1);
    if ( gameMode_199F3A == 1 )
      returnScreen_199A10 = 17;
    else
      returnScreen_199A10 = 39;
    *a1 = 1;
  }
  else
  {
    word_19994C = 1;
    *a1 = 0;
  }
  return v3;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 19994C: using guessed type int16_t word_19994C;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199BF1: using guessed type char byte_199BF1;
// 199F28: using guessed type char byte_199F28;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (00080841) --------------------------------------------------------
int sub_80841()
{
  return FlicDraw_12A478(word_19983C + 147, word_19983A + 43, *(_DWORD *)(dword_19C044 + 92));
}
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 19C044: using guessed type int dword_19C044;


//----- (0008086D) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0x80864 */
int sub_8086D(void)
{
  int t1;
  int t2;
  int t3;
  int r4;

  t1 = *(int *)(intptr_t)((int)(intptr_t)dword_19C044 + 96);
  t2 = (((int)(intptr_t)dword_19C044 & ~0xFFFF) | (uint16_t)((int16_t)word_19983A));
  t3 = (((t2 + 88) & ~0xFFFF) | (uint16_t)((int16_t)word_19983C));
  r4 = FlicDraw_12A478((int16_t)((t3 + 40)), (int16_t)((t2 + 88)), t1);
  return r4;
}
// 19C044: using guessed type int dword_19C044;


//----- (00080892) --------------------------------------------------------
void sub_80892()
{
  int v0; // edx

  v0 = 100 * (100 * *(int16_t *)(dword_19C038 + 116) / 155) / 100;
  if ( (int16_t)v0 <= 5 )
  {
    DisableStreamMusic_113D23();
    StopStreamMusicReset_24831();
    optMusic_199BEF = 0;
    LOWORD(v0) = 0;
    *(_WORD *)(dword_19C038 + 120) = 0;
  }
  else
  {
    *(_WORD *)(dword_19C038 + 120) = 1;
    if ( !optMusic_199BEF )
    {
      EnableStreamMusic_113CFB();
      optMusic_199BEF = 1;
      PlayRandomMapMusic_2484F();
    }
  }
  optMusicVolume_199BF0 = v0;
  SetStreamMusicVolume_113C6B((int16_t)v0);
  SetStreamMusicSampleVolume_113AF2((int16_t)v0);
}
// 199BEF: using guessed type char optMusic_199BEF;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 19C038: using guessed type int dword_19C038;


//----- (00080918) --------------------------------------------------------
int sub_80918( int a1)
{
  int v2; // eax
  int result; // eax

  v2 = 100 * (100 * *(int16_t *)(dword_19C038 + 118) / 155) / 100;
  byte_199F09 = 0;
  optSoundFxVolume_199BEE = v2;
  if ( (uint8_t)v2 <= 5u )
  {
    optSoundFxVolume_199BEE = 0;
    sub_112686(0);
    result = dword_19C038;
    optSoundFx_199BED = 0;
    *(_WORD *)(dword_19C038 + 122) = 0;
  }
  else
  {
    if ( !optSoundFx_199BED )
      EnableSoundFx_112269();
    optSoundFx_199BED = 1;
    sub_112686((uint8_t)optSoundFxVolume_199BEE);
    if ( a1 )
      sub_112399(33);
    result = dword_19C038;
    *(_WORD *)(dword_19C038 + 122) = 1;
  }
  return result;
}
// 199BED: using guessed type char optSoundFx_199BED;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199F09: using guessed type char byte_199F09;
// 19C038: using guessed type int dword_19C038;


//----- (000809AE) --------------------------------------------------------
void sub_809AE( int a1)
{
  int16_t v1; // si
  int16_t v2; // dx
  int16_t v3; // ax
  int v4; // ebx
  int v5; // edx
  int16_t v6; // [esp+0h] [ebp-14h]
  int v7; // [esp+4h] [ebp-10h]
  int v8; // [esp+8h] [ebp-Ch]
  int v9; // [esp+Ch] [ebp-8h]
  int v10; // [esp+10h] [ebp-4h]

  v6 = a1;   /* wave 181: v6 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v10 = 0;
  v1 = 0;
  v9 = 17 - (a1 + 1) / 2;
  while ( 1 )
  {
    if ( v1 >= v6 )
    {
      v5 = dword_19C038;
      *(_WORD *)(dword_19C038 + 2 * v1 + 620) = -1000;
      *(_WORD *)(v5 + 2 * v1 + 608) = -1000;
    }
    else
    {
      v8 = 124 * ((int16_t)v10 % 2) + word_19983C + 26;
      v2 = 17 * (v9 + (int16_t)v10 / 2) + word_19983A + 41;
      v3 = AddHiddenField_11438B(
             124 * ((int16_t)v10 % 2) + word_19983C + 26 + 23,
             v2,
             124 * ((int16_t)v10 % 2) + word_19983C + 26 + 106,
             v2 + *(_WORD *)(*(_DWORD *)(dword_19C044 + 36) + 2),
             &unk_179597,
             41);
      v4 = dword_19C038 + 606;
      v7 = 2 * v1;
      *(_WORD *)(v4 + v7 + 14) = v3;
      ++v10;
      *(_WORD *)(v7 + dword_19C038 + 608) = AddMultiButtonField_115383(
                                              v8,
                                              v2,
                                              (int)&unk_179597,
                                              (_WORD *)(intptr_t)*(uint32_t *)(dword_19C044 + 36),
                                              v4,
                                              v1,
                                              &unk_179597,
                                              41);
    }
    if ( ++v1 >= 5 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x7DA0C je epilog funkce */
  }
}
// 19983A: using guessed type int16_t word_19983A;
// 19983C: using guessed type int16_t word_19983C;
// 19C038: using guessed type int dword_19C038;
// 19C044: using guessed type int dword_19C044;


//----- (00080AE4) --------------------------------------------------------
int SetupMainMenuButtons_80AE4()
{
  int64_t v0; // rax
  int16_t v2; // dx
  int result; // eax
  _BYTE v4[16]; // [esp+0h] [ebp-20h] BYREF
  _BYTE v5[16]; // [esp+10h] [ebp-10h] BYREF
  int8_t v6; // dl

  v6 = GetSaveGameType_11FCC(9);   /* wave 182: 0x80AFC mov dl, al */
  v0 = sprintf(v4, "save%d.gam", 10);
  ClearFields_11C2F0();
  if ( (uint8_t)v6 <= 1u && FindMoxSetPath_1114D7(v4, v5) == 1 )
    *(_WORD *)(dword_19C090 + 12) = AddHiddenField_11438B(415, 172, 567, 193, aC_1, 41);
  else
    *(_WORD *)(dword_19C090 + 12) = -1000;
  if ( word_1999E4 || FindMoxSetPath_1114D7(aSaveGam, v5) != 1 )
    *(_WORD *)(dword_19C090 + 26) = -1000;
  else
    *(_WORD *)(dword_19C090 + 26) = AddHiddenField_11438B(415, 195, 567, 215, aLnmhq, 41);
  *(_WORD *)(dword_19C090 + 40) = AddHiddenField_11438B(415, 217, 567, 238, &aLnmhq[1], 41);
  *(_WORD *)(dword_19C090 + 54) = AddHiddenField_11438B(415, 240, 567, 260, &aLnmhq[2], 41);
  *(_WORD *)(dword_19C090 + 68) = AddHiddenField_11438B(415, 262, 567, 283, &aLnmhq[3], 41);
  v2 = AddHiddenField_11438B(415, 285, 567, 306, &aLnmhq[4], 41);
  result = dword_19C090;
  *(_WORD *)(dword_19C090 + 82) = v2;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17969C: using guessed type wchar_t aLnmhq[6];
// 1999E4: using guessed type int16_t word_1999E4;
// 19C090: using guessed type int dword_19C090;


//----- (00080C6F) --------------------------------------------------------
int sub_80C6F( int a1, int a2)
{
  int v4; // edx
  int result; // eax

  v4 = 1;
  do
  {
    result = (int16_t)v4++;
    *(_BYTE *)(a2 + result) += a1;
  }
  while ( (int16_t)v4 < 8 );
  return result;
}


//----- (00080C8A) --------------------------------------------------------
char sub_80C8A( int a1, int a2)
{
  _BYTE *v2; // eax
  int v3; // eax
  _BYTE *v4; // eax
  int v5; // eax
  int16_t v6; // bx
  char v9[100]; // [esp+8h] [ebp-6Ch] BYREF
  int v10; // [esp+6Ch] [ebp-8h]
  char v11; // [esp+70h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = (_BYTE *)(dword_19C06C + 254 * a1);
  v10 = 0;
  if ( *v2 || v2[127] )
  {
    strcpy(v9, (char *)(dword_19C06C + 254 * a1));
    // PORT (vlna 26 pokr. 55): `v10` (vodorovny kurzor, asm var_8) se v
    // originale VZDY cte jako WORD: `movsx eax, word ptr [ebp+var_8]` pred
    // kazdym PrintToBitmap_122A6E a `cmp ax, word ptr [ebp+var_8]` v podmince smycky.
    // Je to nutne, protoze `GetStringWidth_12066F` (sirka textu) vraci hodnotu se
    // SMETIM V HORNI PULCE: v ni je `mov ax, word_1ABEA6` nad EAX, ktery
    // jeste drzi UKAZATEL na text, takze se ke kazdemu znaku pricte i
    // (ukazatel >> 16) << 16. Dolnich 16 bitu tim ale zustava spravnych
    // (pricitaji se nasobky 0x10000).
    // Zmereno v portu: sirka 11znakoveho retezce vysla 149225554, sirka
    // tecky 9371651 - dekompilat totiz `v10` pouzival CELY, takze se text
    // titulku kreslil daleko mimo obraz a v okne zbyl jen jeden blob.
    PrintToBitmap_122A6E((int16_t)v10, 0, (int)v9, a2);
    if ( v9[0] )
      v3 = GetStringWidth_12066F((int)v9) + 4;
    else
      v3 = 0;
    v10 += v3;
    v4 = (_BYTE *)(254 * a1 + dword_19C06C);
    if ( *v4 && v4[127] )
    {
      v11 = 0;
      do
      {
        PrintToBitmap_122A6E((int16_t)v10, 0, (int)&aLnmhq[5], a2);   // asm: movsx eax, word ptr [ebp+var_8]
        v5 = GetStringWidth_12066F((int)&aLnmhq[5]);
        v10 += v5;
        if ( (uint8_t)byte_19C09A <= (int16_t)v10 )
          v11 = 1;
      }
      while ( !v11 );
    }
    v6 = (uint8_t)byte_19C09A + 4;
    strcpy(v9, (char *)(dword_19C06C + 254 * a1 + 127));
    LOBYTE(v2) = PrintToBitmap_122A6E(v6, 0, (int)v9, a2);
  }
  return (char)v2;
}
// 17969C: using guessed type wchar_t aLnmhq[6];
// 19C06C: using guessed type int dword_19C06C;
// 19C09A: using guessed type char byte_19C09A;


//----- (00080DB4) --------------------------------------------------------
int PlayMainMenuAnimation_80DB4(int a1, int a2, int a3, int a4)
{
  int v4; // edx
  char *v5; // eax
  int v6 = 0; // eax
  _DWORD *v7; // eax
  int16_t *v8; // edi
  int v9; // edx
  unsigned int v10; // ebx
  int v11; // eax
  int16_t v12; // si
  int v13 = 0; // eax
  int v14; // eax
  int16_t i; // ax
  int v16; // eax
  _WORD v18[8]; // [esp+0h] [ebp-24h]
  int v19; // [esp+10h] [ebp-14h]
  int v20; // [esp+14h] [ebp-10h]
  int v21; // [esp+18h] [ebp-Ch]
  int v22; // [esp+1Ch] [ebp-8h]
  char v23; // [esp+20h] [ebp-4h]

  v21 = 0;
  v22 = -1;
  v23 = 0;
  OpenFileAnimation_12C607((int)aMainmenuLbx, 0, a3, a4);
  v4 = sub_8152B();
  if ( !(_WORD)dword_1845E0 )
  {
    v5 = GetHString_7A990(0xCEu);
    ExitWithMessage_126487(v5, v4);
  }
  HIWORD(v6) = HIWORD(dword_1B06FC);
  LOWORD(v6) = *(_WORD *)(dword_1B06FC + 6);
  v20 = v6 - 1;
  v7 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v4);
  SetAnimBuffer_12D7B7((int)v7);
  MarkPaletteChanged_1318D4(0, 255);
  FlicUnpackIfNeeded_12B79D(dword_19C08C);
  ClearFields_11C2F0();
  v18[0] = AddHiddenField_11438B(10, 20, 25, 35, aC_1, 41);
  v18[1] = AddHiddenField_11438B(20, 30, 35, 45, aS_4, 41);
  v18[2] = AddHiddenField_11438B(30, 40, 45, 55, aLnmhq, 41);
  v18[3] = AddHiddenField_11438B(40, 50, 55, 65, &aLnmhq[2], 41);
  v18[4] = AddHiddenField_11438B(50, 60, 65, 75, &aLnmhq[3], 41);
  v18[5] = AddHiddenField_11438B(60, 70, 75, 85, &aLnmhq[4], 41);
  v8 = (int16_t *)AddHotKey_114C72(&off_1796B7, 70);
  v9 = 1;
  v10 = AddHiddenField_11438B(0, 0, 639, 479, (_BYTE *)&off_1796B7 + 2, 41);
  AssignAutoFunction_1191CA((int)sub_8139F, 1);
  // PORT (vlna 26 pokr. 53): tohle je prehravac ANIMACE OTEVIRAJICIHO SE MENU
  // (zaznam 0 z MAINMENU.LBX, snimek po snimku pres DrawFileAnimationFrame_12C7CC, se zvukem na
  // snimcich 5 a 46). Konci bud dobehnutim snimku (v9 == v20), nebo kdyz
  // uzivatel klikne / zmackne klavesu.
  // REGRESNI MIRA: v ORIGINALE se smycka otoci 51x - zmereno v dosboxu
  // (DUMPREGS cond=eip:0x002A4FA5 repeat=always, tj. loc_80FA5 =
  // IDA 0x80FA5 + 0x224000). Port se drive otocil JEN 1x, protoze
  // sub_11CEF5 hlasila "kliknuto" hned v prvni iteraci a v12 vyslo rovno
  // celoobrazovkove oblasti v10 - proto se menu objevilo rovnou otevrene.
  // Skutecna pricina byla az v sub_11CEF5 (orion_part_19.c), tady bylo vse
  // v poradku: pocet snimku sedel, dolni slovo v20 = 49 na obou stranach.
  while ( !(_WORD)v21 )
  {
    { static int n = 0; PortDebug_Checkpoint("anim.iterace", ++n); }
    MarkTime_12C2A0();
    v12 = GetInput_1171AB(0, v9, v10, 479);
    LOWORD(v13) = sub_12D70B();
    PortDebug_Checkpoint("anim.snimek_12D70B", (int16_t)v13);
    v9 = v13;
    if ( (_WORD)v13 == 5 )
    {
      v14 = 53;
LABEL_9:
      v19 = PlaySoundEffect_147D7(v14);
      goto LABEL_10;
    }
    if ( (_WORD)v13 == 46 )
    {
      StopSoundFx_1127A3(v19);
      v14 = 54;
      goto LABEL_9;
    }
LABEL_10:
    if ( v12 == (_WORD)v10 || v12 == (_WORD)v8 )
    {
      v23 = 1;
LABEL_14:
      v21 = 1;
      goto LABEL_15;
    }
    if ( (_WORD)v9 == (_WORD)v20 )
      goto LABEL_14;
LABEL_15:
    for ( i = 0; i < 6 && !(_WORD)v21; ++i )
    {
      v9 = i;
      if ( v12 == v18[i] )
      {
        v9 = (uint16_t)i;
        switch ( i )
        {
          case 0:
            v22 = 67;
            break;
          case 1:
            v22 = 83;
            break;
          case 2:
            v22 = 76;
            break;
          case 3:
            v22 = 77;
            break;
          case 4:
            v22 = 72;
            break;
          case 5:
            v22 = 81;
            break;
          default:
            v9 = i;
            v22 = -1;
            break;
        }
        v23 = 1;
        v21 = 1;
      }
    }
    if ( !(_WORD)v21 )
    {
      SetPageOff_124D41();
      v16 = DrawFileAnimationFrame_12C7CC();
      TogglePagesWithAudio_1077D(v16, v9, v10, v8);
    }
    ReleaseTime_12C2C6(1);
  }
  if ( v23 )
  {
    StopSoundFx_1127A3(v19);
    PlaySoundEffect_147D7(54);
  }
  return v22;
}
// 17969C: using guessed type wchar_t aLnmhq[6];
// 1796B7: using guessed type _UNKNOWN *off_1796B7;
// 1845E0: using guessed type int dword_1845E0;
// 192ED4: using guessed type int mainPool_192ED4;
// 19C08C: using guessed type int dword_19C08C;
// 1B06FC: using guessed type int dword_1B06FC;


//----- (000810C7) --------------------------------------------------------
char sub_810C7(int16_t *a1)
{
  int v1; // ebx
  void *v2; // eax
  char result; // al
  int v4; // [esp+0h] [ebp-4h] BYREF

  v4 = 0;
  dword_19C080 = (int)LbxReload_126AFD((int)aMainmenuLbx, 21, mainPool_192ED4);
  sub_124C08();
  SetPageBack_124D7A();
  Fill_128C32(0, 0, 649, 479, 0);
  v1 = dword_19C080;
  FlicDraw_12A478(0, 0, dword_19C080);
  v2 = CopyBackToOff_124E36();
  TogglePagesWithAudio_1077D((int)v2, 0, v1, a1);
  DeactivateHelpList_1196F7();
  lastScreen_199F19 = 10;
  do
    result = InitMainMenu_804B7(&v4);
  while ( (_WORD)v4 != 1 );
  return result;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 199F19: using guessed type char lastScreen_199F19;
// 19C080: using guessed type int dword_19C080;


//----- (00081147) --------------------------------------------------------
void sub_81147()
{
  { static int n = 0; ++n; if ( (n % 50) == 1 ) {
      PortDebug_Checkpoint("tit.81147_volani", n);
      PortDebug_Checkpoint("tit.radku_19C098", (int16_t)word_19C098);
      PortDebug_Checkpoint("tit.pozice_19C078", dword_19C078);
      // zdroj blitu (FlicDraw_12A478 tise zahazuje blit s nulovym zdrojem)
      // a buffer s textem titulku
      PortDebug_Checkpoint("tit.kreslici_buffer_19C070", dword_19C070);
      PortDebug_Checkpoint("tit.text_buffer_19C06C", dword_19C06C);
      if ( dword_19C06C )
        PortDebug_Checkpoint("tit.prvni_znak_textu", *(uint8_t *)(uintptr_t)dword_19C06C); } }
  int v0; // eax
  int v1; // edx
  char v2; // bl
  int v3; // eax
  int v4; // edx
  char v5; // cl
  int v6; // eax
  _DWORD v7[2]; // [esp+0h] [ebp-34h] BYREF
  _DWORD v8[2]; // [esp+8h] [ebp-2Ch] BYREF
  _DWORD v9[2]; // [esp+10h] [ebp-24h] BYREF
  _BYTE v10[8]; // [esp+18h] [ebp-1Ch] BYREF
  int v11; // [esp+20h] [ebp-14h]
  int v12; // [esp+24h] [ebp-10h]
  int v13; // [esp+28h] [ebp-Ch]
  int v14; // [esp+2Ch] [ebp-8h]
  int v15; // [esp+30h] [ebp-4h]

  v9[0] = -707471917;
  v9[1] = dword_80ACC[1];
  v8[0] = -589636395;
  v8[1] = dword_80AD4[1];
  v11 = 66;
  v7[0] = -640165420;
  v7[1] = dword_80ADC[1];
  if ( word_19C096 > 0 )
  {
    --word_19C096;
  }
  else
  {
    dword_19C078 -= 2;
    dword_19C074 = 422 - dword_19C078;
    if ( dword_19C078 > 179 )
      v14 = -1;
    else
      v14 = (179 - dword_19C078) / 14;
    v0 = (422 - dword_19C078) / 14;
    v12 = v0;
    LOWORD(v0) = dword_19C078;
    v15 = 0;
    v13 = v0;
    while ( (int16_t)v15 < word_19C098 )
    {
      if ( (_WORD)v15 == (_WORD)v14 )
      {
        qmemcpy(v10, v7, sizeof(v10));
        v4 = 1;
        v5 = 2 * ((int16_t)(dword_19C078 - 179) % 14 / 3);
        do
        {
          v6 = (int16_t)v4++;
          v10[v6] += v5;
        }
        while ( (int16_t)v4 < 8 );
      }
      else if ( (_WORD)v15 == (_WORD)v12 )
      {
        qmemcpy(v10, v9, sizeof(v10));
        v1 = 1;
        v2 = 2
           * ((int)((422 - dword_19C078) % 14
                  - (__CFSHL__((uint64_t)((422 - dword_19C078) % 14) >> 32, 2)
                   + 4 * ((uint64_t)((422 - dword_19C078) % 14) >> 32))) >> 2);
        do
        {
          v3 = (int16_t)v1++;
          v10[v3] += v2;
        }
        while ( (int16_t)v1 < 8 );
      }
      else
      {
        qmemcpy(v10, v8, sizeof(v10));
      }
      SetFontEffectColors_120DED(253, 253);
      SetFontStyleOutline_120D79(word_19C094, (int)v10);
      SetFontCharSpacing_120E8C((uint8_t)byte_19C09E);
      CreateBlankPicture_12D8F5(289, 14, dword_19C070);
      sub_80C8A(v15, dword_19C070);
      SetWindow_128AB6(66, 179, 354, 422);
      EnableClipping_12B634();
      ++v15;
      { static int n = 0; if ( n++ < 4 ) {
          PortDebug_Checkpoint("tit.blit_x", (int16_t)v11);
          PortDebug_Checkpoint("tit.blit_y", (int16_t)v13);
          // hlavicka sprite bufferu radku: +0 sirka, +2 vyska, +11 priznaky
          PortDebug_Checkpoint("tit.sprite_sirka",  *(uint16_t *)(uintptr_t)dword_19C070);
          PortDebug_Checkpoint("tit.sprite_vyska",  *(uint16_t *)(uintptr_t)(dword_19C070 + 2));
          PortDebug_Checkpoint("tit.sprite_prizn",  *(uint8_t  *)(uintptr_t)(dword_19C070 + 11));
          PortDebug_Checkpoint("tit.sirka_okna_19C09A", (uint8_t)byte_19C09A); } }
      FlicDraw_12A478(v11, v13, dword_19C070);
      DisableClipping_12B65C();
      v13 += 14;
    }
  }
  if ( (int)abs32(dword_19C078 - 179) > 14 * word_19C098 )
  {
    word_19C096 = 10;
    dword_19C07C = 66;
    dword_19C078 = 422;
  }
  // PORT (vlna 26 pokr. 52): `locret_810C0` je SDILENY EPILOG PlayMainMenuAnimation_80DB4
  // (`leave / pop edi / pop esi / pop edx / pop ecx / pop ebx / retn`),
  // ktery Watcom sdili mezi funkcemi se shodnym prologem - skok tam
  // znamena NAVRAT. Tady stoji az na konci tela, takze no-op stub
  // JUMPOUT nevadil; pojmenovano vyslovne, at je vzor jasny (v teze
  // funkci MainMenuScreen_816F2 tentyz vzor uprostred smycky hru zamrazoval).
  return;
}
// 80ACC: using guessed type int dword_80ACC[2];
// 80AD4: using guessed type int dword_80AD4[2];
// 80ADC: using guessed type int dword_80ADC[2];
// 19C070: using guessed type int dword_19C070;
// 19C074: using guessed type int dword_19C074;
// 19C078: using guessed type int dword_19C078;
// 19C07C: using guessed type int dword_19C07C;
// 19C094: using guessed type int16_t word_19C094;
// 19C096: using guessed type int16_t word_19C096;
// 19C098: using guessed type int16_t word_19C098;
// 19C09E: using guessed type char byte_19C09E;


//----- (00081381) --------------------------------------------------------
int sub_81381()
{
  return FlicDraw_12A478(0, 0, dword_19C08C);
}
// 19C08C: using guessed type int dword_19C08C;


//----- (00081395) --------------------------------------------------------
// PORT (vlna 26 pokr. 52): IDA z teto funkce nechala jen `JUMPOUT(0x81389)`,
// tedy PRAZDNE telo. V asm je to plnohodnotne dvojce sub_81381 - obe skoci do
// stejneho spolecneho ocasu a lisi se JEN zdrojovym obrazkem v EBX:
//     sub_81395:  push ebx / push edx / mov ebx, dword_194088 / jmp loc_81389
//     sub_81381:  push ebx / push edx / mov ebx, dword_19408C
//     loc_81389:  xor edx, edx / xor eax, eax / call FlicDraw_12A478 / pop.. / retn
// (datove symboly v asm dumpu jsou o -0x8000: dword_194088 = C dword_19C088,
//  coz je prave nactena MAINMENU.LBX ze zacatku MainMenuScreen_816F2.)
// MainMenuScreen_816F2 tuhle funkci predava jako kreslici callback do BeginScreen_8F1C4 v
// jedine vetvi `if (byte_19A005)`, tedy pri PRVNIM vstupu do hlavniho menu.
// Prazdne telo znamenalo, ze se behem nabihani menu nevykreslilo nic - to je
// ta "po SPACE neni videt animace otevirajiciho se menu". BeginScreen_8F1C4 pritom
// kolem tohohle volani dela roztmivani palety, takze se roztmivalo do prazdna.
void sub_81395()
{
  FlicDraw_12A478(0, 0, dword_19C088);
}
// 19C088: using guessed type int dword_19C088;


//----- (000813A4) --------------------------------------------------------
void DrawMainMenuScreen_813A4(int16_t *a1)
{
  int v1; // ebx
  void *v2; // eax
  int16_t v3; // dx
  int v4; // ebx
  int16_t v5; // ax
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  if ( word_19994C )
  {
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    v1 = dword_19C08C;
    FlicDraw_12A478(0, 0, dword_19C08C);
    v2 = CopyOffToBack_124DEC();
    TogglePagesWithAudio_1077D((int)v2, 0, v1, a1);
    word_19C096 = 10;
    dword_19C07C = 66;
    dword_19C078 = 422;
    word_19994C = 0;
  }
  if ( word_1999BC == *(_WORD *)(dword_19C090 + 12) )
  {
    v3 = 172;
    v4 = *(_DWORD *)(dword_19C090 + 4);
  }
  else if ( word_1999BC == *(_WORD *)(dword_19C090 + 26) )
  {
    v3 = 195;
    v4 = *(_DWORD *)(dword_19C090 + 18);
  }
  else if ( word_1999BC == *(_WORD *)(dword_19C090 + 40) )
  {
    v3 = 217;
    v4 = *(_DWORD *)(dword_19C090 + 32);
  }
  else if ( word_1999BC == *(_WORD *)(dword_19C090 + 54) )
  {
    v3 = 240;
    v4 = *(_DWORD *)(dword_19C090 + 46);
  }
  else if ( word_1999BC == *(_WORD *)(dword_19C090 + 68) )
  {
    v3 = 262;
    v4 = *(_DWORD *)(dword_19C090 + 60);
  }
  else
  {
    if ( word_1999BC != *(_WORD *)(dword_19C090 + 82) )
      goto LABEL_16;
    v3 = 285;
    v4 = *(_DWORD *)(dword_19C090 + 74);
  }
  FlicDraw_12A478(415, v3, v4);
LABEL_16:
  if ( *(int16_t *)(dword_19C090 + 12) == -1000 )
    FlicDraw_12A478(415, 172, *(_DWORD *)(dword_19C090 + 8));
  if ( *(int16_t *)(dword_19C090 + 26) == -1000 )
    FlicDraw_12A478(415, 195, *(_DWORD *)(dword_19C090 + 22));
  { static int n = 0; if ( n++ < 5 ) {
      PortDebug_Checkpoint("tit.813A4_vstup", n);
      PortDebug_Checkpoint("tit.povoleno_19C09D", (uint8_t)byte_19C09D); } }
  if ( byte_19C09D )
    sub_81147();
  qmemcpy(v6, BuildColorRamp_8E5C5(1u, 210, 215), sizeof(v6));
  SetFontStyle_120BB5(1, (int)v6);
  v5 = GetFontHeight_122259();
  Hook150_1EE553(517, 443 - (v5 + 1), (int)aVersion150);   /* 1.50 081521 */
  // PORT (vlna 26 pokr. 52): `locret_810C0` je SDILENY EPILOG PlayMainMenuAnimation_80DB4
  // (`leave / pop edi / pop esi / pop edx / pop ecx / pop ebx / retn`),
  // ktery Watcom sdili mezi funkcemi se shodnym prologem - skok tam
  // znamena NAVRAT. Tady stoji az na konci tela, takze no-op stub
  // JUMPOUT nevadil; pojmenovano vyslovne, at je vzor jasny (v teze
  // funkci MainMenuScreen_816F2 tentyz vzor uprostred smycky hru zamrazoval).
  return;
}
// 19994C: using guessed type int16_t word_19994C;
// 1999BC: using guessed type int16_t word_1999BC;
// 19C078: using guessed type int dword_19C078;
// 19C07C: using guessed type int dword_19C07C;
// 19C08C: using guessed type int dword_19C08C;
// 19C090: using guessed type int dword_19C090;
// 19C096: using guessed type int16_t word_19C096;
// 19C09D: using guessed type char byte_19C09D;


//----- (0008152B) --------------------------------------------------------
int sub_8152B()
{
  _DWORD *v0; // eax

  v0 = (_DWORD *)(dword_1B06FC + 12 + 4 * *(int16_t *)(dword_1B06FC + 4));
  return v0[1] - *v0 + 1;
}
// 1B06FC: using guessed type int dword_1B06FC;


//----- (00081547) --------------------------------------------------------
int sub_81547(int a1, int a2)
{
  char *v2; // eax

  if ( !(_WORD)dword_1845E0 )
  {
    v2 = GetHString_7A990(0xCEu);
    ExitWithMessage_126487(v2, a2);
  }
  // PORT (wave 25f): asm is `mov eax, dword_1A86FC; mov ax, [eax+6]; dec eax;
  // retn` - `mov ax, ...` only writes AX (the low 16 bits), so EAX's upper
  // half is left over from the preceding pointer load. Faithfully porting
  // that as `HIWORD(v3) = HIWORD(dword_1B06FC)` is harmless in the original
  // DOS4GW environment because that pool's flat-mode address happens to
  // have a small/predictable upper half - but in this port, the pool comes
  // from a real heap allocation whose upper 16 bits are large and
  // essentially arbitrary. The single caller (PlayIntro_24ED3) compares this
  // return value against sub_12D70B()'s plain int16_t "has the displayed
  // frame's ID changed" result - with the pointer-derived upper half mixed
  // in, that comparison is reliably FALSE (or true only by heap-layout
  // coincidence, observed once), so the intended "wait for frame N to load,
  // else keep polling" loop in PlayIntro_24ED3 never takes the real branch and
  // just times out immediately instead of actually waiting - the missing
  // multi-second "hold" between fade-in and fade-out that dosbox-x's
  // reference trace showed (~36M cycle gap). The low 16 bits of `v3 - 1`
  // are identical whether or not the upper half participates in the borrow
  // (subtracting 1 from a value ending in the same low bits always produces
  // the same low bits), so dropping the upper-half mixing changes nothing
  // for the original's own comparisons - it only removes the address
  // dependence that breaks it in this port.
  return (int16_t)(*(_WORD *)(dword_1B06FC + 6) - 1);
}
// 1845E0: using guessed type int dword_1845E0;
// 1B06FC: using guessed type int dword_1B06FC;


//----- (0008156B) --------------------------------------------------------
void ShowCredits_8156B(int a1, int a2, int16_t *a3)
{
  char *v3; // eax
  int v4; // ebx
  char *v5; // edx
  int16_t v6; // ax
  int v7; // edx
  char *v8; // esi
  char *v9; // esi
  int v10; // edx
  char *v11; // [esp-4h] [ebp-24h]
  char v12[20]; // [esp+0h] [ebp-20h] BYREF
  int v13; // [esp+14h] [ebp-Ch]
  int v14; // [esp+18h] [ebp-8h]
  int v15; // [esp+1Ch] [ebp-4h]

  v3 = GetCreditsLbxName_81B7C(v12);
  ServiceAudioTick_FE8BE((int)v3, a1, a2, a3);
  v4 = mainPool_192ED4;
  v5 = (char *)LbxReloadNextRecords_126C37((int)v12, 0, mainPool_192ED4, 0, 1u, 127);
  ServiceAudioTick_FE8BE((int)v5, (int)v5, v4, a3);
  v6 = sub_12760B(v5);
  v7 = 254 * v6;
  v15 = 1;
  word_19C098 = v6;
  v14 = 0;
  dword_19C06C = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  while ( (int16_t)v14 < word_19C098 )
  {
    ServiceAudioTick_FE8BE(v14, v7, v4, a3);
    MarkBlock_1112EC(mainPool_192ED4, v7);
    v8 = (char *)LbxReloadNextRecords_126C37((int)v12, 0, mainPool_192ED4, (int16_t)v15, 1u, 127);
    ReleaseBlock_1113CC(mainPool_192ED4, 0);
    v13 = 254 * (int16_t)v14;
    strcpy((char *)(v13 + dword_19C06C), v8);
    ++v15;
    MarkBlock_1112EC(mainPool_192ED4, 0);
    v7 = 0;
    v4 = mainPool_192ED4;
    v9 = (char *)LbxReloadNextRecords_126C37((int)v12, 0, mainPool_192ED4, (int16_t)v15, 1u, 127);
    ReleaseBlock_1113CC(mainPool_192ED4, 0);
    ++v15;
    ++v14;
    v11 = (char *)(v13 + dword_19C06C + 127);
    strcpy(v11, v9);
    a3 = (int16_t *)v11;
  }
  byte_19C09D = 1;
  word_19C096 = 0;
  word_1820C0 = 0;
  word_1820C2 = 0;
  dword_19C074 = 0;
  dword_19C07C = 66;
  dword_19C078 = 422;
  v10 = GetPictureBufferSize_12DAA4(289, 14);
  dword_19C070 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v10);
  ServiceAudioTick_FE8BE(dword_19C070, v10, v4, a3);
  // PORT (vlna 26 pokr. 52): `locret_810C0` je SDILENY EPILOG PlayMainMenuAnimation_80DB4
  // (`leave / pop edi / pop esi / pop edx / pop ecx / pop ebx / retn`),
  // ktery Watcom sdili mezi funkcemi se shodnym prologem - skok tam
  // znamena NAVRAT. Tady stoji az na konci tela, takze no-op stub
  // JUMPOUT nevadil; pojmenovano vyslovne, at je vzor jasny (v teze
  // funkci MainMenuScreen_816F2 tentyz vzor uprostred smycky hru zamrazoval).
  return;
}
// 1820C0: using guessed type int16_t word_1820C0;
// 1820C2: using guessed type int16_t word_1820C2;
// 192ED4: using guessed type int mainPool_192ED4;
// 19C06C: using guessed type int dword_19C06C;
// 19C070: using guessed type int dword_19C070;
// 19C074: using guessed type int dword_19C074;
// 19C078: using guessed type int dword_19C078;
// 19C07C: using guessed type int dword_19C07C;
// 19C096: using guessed type int16_t word_19C096;
// 19C098: using guessed type int16_t word_19C098;
// 19C09D: using guessed type char byte_19C09D;


//----- (000816F2) --------------------------------------------------------
void MainMenuScreen_816F2(int a1, int a2, int a3, int16_t *a4)
{
  int v4 = 0; // eax
  int v5; // ebx
  int v6; // eax
  int16_t v7; // si
  int v8; // eax
  int v9; // eax
  int v10; // ebx
  int v11; // eax
  int v12; // ecx
  int v13; // ebx
  void *v14; // eax
  int16_t *v15; // edi
  int v16; // eax
  int v17; // edx
  uint16_t v18; // ax
  char *v19; // eax
  int v20; // eax
  _BYTE v21[4]; // [esp+0h] [ebp-4h] BYREF

  PortInput_Sync("816F2");   /* wave 183: anchor = DOSBox after=0x002A56F2 */
  sub_124B65();
  LOWORD(v4) = ClearFields_11C2F0();
  ServiceAudioTick_FE8BE(0, a1, a3, a4);
  v5 = mainPool_192ED4;
  dword_19C088 = (int)LbxReload_126AFD((int)aMainmenuLbx, 1, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19C088, 210, v5, a4);
  ShowCredits_8156B(210, v5, a4);
  ServiceAudioTick_FE8BE(0, 210, v5, a4);
  gameMode_199F3A = 0;
  dword_19C090 = (int)(_DWORD*)AllocateFirstBlock_110CEE(dword_192EE8, 210);
  dword_19C084 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 40);
  ServiceAudioTick_FE8BE(dword_19C084, -1, 210, a4);
  memset(dword_19C090, -1, 210);
  dword_19C038 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 632);
  dword_19268C = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 1000);
  v7 = -1;
  dword_192688 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 1000);
  ServiceAudioTick_FE8BE(dword_192688, 1000, 210, a4);
  if ( byte_19A005 )
  {
    sub_81ABE(v8, 1000, 210, a4);
    byte_19A005 = 0;
    BeginScreen_8F1C4((void (*)(int, int))sub_81395, v21, 5);
    sub_124B65();
    v7 = PlayMainMenuAnimation_80DB4(0, (int)v21, 5, a2);
  }
  else if ( lastScreen_199F19 == 8
         || lastScreen_199F19 == 14
         || lastScreen_199F19 == 15
         || lastScreen_199F19 == 12
         || lastScreen_199F19 == 13
         || word_19994C )
  {
    word_19994C = 0;
    sub_81ABE(v8, (int)v21, 5, a4);
    BeginScreen_8F1C4((void (*)(int, int))sub_81381, v21, 5);
  }
  else
  {
    if ( lastScreen_199F19 != 10 )
    {
LABEL_13:
      sub_124C08();
      SetPageBack_124D7A();
      v12 = 479;
      Fill_128C32(0, 0, 639, 479, 0);
      v13 = dword_19C08C;
      FlicDraw_12A478(0, 0, dword_19C08C);
      v14 = CopyBackToOff_124E36();
      TogglePagesWithAudio_1077D((int)v14, 0, v13, a4);
      v15 = (int16_t *)AddHotKey_114C72(&aLnmhq[1], 2);
      AssignAutoFunction_1191CA((int)DrawMainMenuScreen_813A4, 2);
      sub_6FAC0();
      word_19C096 = 10;
      dword_19C07C = 66;
      dword_19C078 = 422;
      v17 = 0;
      while ( 1 )
      {
        if ( (_WORD)v17 )
        {
          word_19994C = 0;
          byte_19C1A0 = 1;
          DeactivateAutoFunction_119281();
          // PORT (vlna 26 pokr. 52): TADY HRA MRZLA PO KLIKNUTI NA QUIT.
          // `JUMPOUT` je v decomp_compat.h no-op stub, takze se pokracovalo
          // dal ve `while (1)` a smycka menu uz nikdy neskoncila.
          // `locret_810C0` NENI cizi kod - je to SDILENY EPILOG funkce
          // PlayMainMenuAnimation_80DB4 (`leave / pop edi / pop esi / pop edx / pop ecx /
          // pop ebx / retn`). Watcom ho sdili mezi funkcemi se shodnym
          // prologem; MainMenuScreen_816F2 ma presne stejny (`push ebx/ecx/edx/esi/edi`
          // + `enter 4,0`) a jeji POSLEDNI instrukce je prave
          // `81AB9: jmp locret_810C0`. Skok tam tedy znamena proste NAVRAT.
          // (Stejny vzor je v tomhle souboru jeste 4x - viz nize; tam ale
          // JUMPOUT stoji az na konci tela, takze se choval spravne.)
          return;
        }
        v12 = GetInput_1171AB(0, v17, v13, v12);
        v13 = v12;
        word_1999BC = (uint16_t)GetHoverField_114177();
        MarkTime_12C2A0();
        if ( (_WORD)v12 == *(_WORD *)(dword_19C090 + 12) || v7 == 67 && *(int16_t *)(dword_19C090 + 12) != -1000 )
          break;
        if ( (_WORD)v12 == *(_WORD *)(dword_19C090 + 40) || (_WORD)v12 == (_WORD)v15 || v7 == 78 )
        {
          currentScreen_199A08 = 13;
          returnScreen_199A10 = 0;
          goto LABEL_50;
        }
        if ( (_WORD)v12 == *(_WORD *)(dword_19C090 + 26) || v7 == 76 )
        {
          if ( sub_810C7(v15) )
          {
            if ( gameMode_199F3A != 2 && gameMode_199F3A != 3 )
            {
LABEL_24:
              if ( gameMode_199F3A == 1 )
                currentScreen_199A08 = 17;
              else
                currentScreen_199A08 = 39;
              goto LABEL_50;
            }
            v18 = 208;
LABEL_22:
            v19 = GetHString_7A990(v18);
            sub_77433(v19);
LABEL_23:
            currentScreen_199A08 = 10;
            goto LABEL_50;
          }
          if ( lastScreen_199F19 )
          {
            v17 = 1;
            currentScreen_199A08 = 10;
            goto LABEL_51;
          }
          currentScreen_199A08 = 0;
        }
        else
        {
          if ( (_WORD)v12 == *(_WORD *)(dword_19C090 + 54) || v7 == 77 )
          {
            currentScreen_199A08 = 15;
          }
          else
          {
            if ( (_WORD)v12 != *(_WORD *)(dword_19C090 + 68) && v7 != 72 )
            {
              if ( (_WORD)v12 != *(_WORD *)(dword_19C090 + 82) && v7 != 81 )
                goto LABEL_51;
              currentScreen_199A08 = 7;
              goto LABEL_50;
            }
            currentScreen_199A08 = 14;
          }
          returnScreen_199A10 = 10;
        }
LABEL_50:
        v17 = 1;
LABEL_51:
        if ( !(_WORD)v17 )
        {
          SetPageOff_124D41();
          DrawMainMenuScreen_813A4(v15);
          TogglePagesWithAudio_1077D(0, v17, v12, v15);
        }
        v16 = ReleaseTime_12C2C6(3);
      }
      if ( LoadGame_10E2F(9, v17, v12, v12) )
      {
        if ( gameMode_199F3A != 2 && gameMode_199F3A != 3 )
          goto LABEL_24;
        v18 = 207;
        goto LABEL_22;
      }
      goto LABEL_23;
    }
    sub_81ABE(v8, 1000, 210, a4);
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    v10 = dword_19C08C;
    v11 = FlicDraw_12A478(0, 0, dword_19C08C);
    TogglePagesWithAudio_1077D(v11, 0, v10, a4);
  }
  SetupMainMenuButtons_80AE4();
  goto LABEL_13;
}
// 77433: using guessed type int sub_77433(_DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 17969C: using guessed type wchar_t aLnmhq[6];
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 192ED4: using guessed type int mainPool_192ED4;
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 19994C: using guessed type int16_t word_19994C;
// 1999BC: using guessed type int16_t word_1999BC;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199F19: using guessed type char lastScreen_199F19;
// 199F3A: using guessed type char gameMode_199F3A;
// 19A005: using guessed type char byte_19A005;
// 19C038: using guessed type int dword_19C038;
// 19C078: using guessed type int dword_19C078;
// 19C07C: using guessed type int dword_19C07C;
// 19C084: using guessed type int dword_19C084;
// 19C088: using guessed type int dword_19C088;
// 19C08C: using guessed type int dword_19C08C;
// 19C090: using guessed type int dword_19C090;
// 19C096: using guessed type int16_t word_19C096;
// 19C1A0: using guessed type char byte_19C1A0;


//----- (00081ABE) --------------------------------------------------------
void sub_81ABE(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // ebx
  int v5; // ecx
  int16_t v6; // si
  int16_t *v7; // edi
  _DWORD *v8; // eax
  int v9; // ebx
  int v10; // ecx
  _DWORD *v11; // eax
  int v12; // ebx
  _DWORD *v13; // edx
  int v14; // eax

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  v4 = mainPool_192ED4;
  v5 = 3;
  v6 = 0;
  dword_19C08C = (int)LbxReloadNext_126B42((int)aMainmenuLbx, 2, mainPool_192ED4);
  ServiceAudioTick_FE8BE(dword_19C08C, 2, v4, a4);
  do
  {
    v7 = (int16_t *)(14 * v6);
    v8 = LbxReloadNext_126B42((int)aMainmenuLbx, (int16_t)v5, mainPool_192ED4);
    v9 = mainPool_192ED4;
    v10 = v5 + 1;
    *(_DWORD *)((char *)v7 + dword_19C090) = v8;
    v11 = LbxReloadNext_126B42((int)aMainmenuLbx, (int16_t)v10, v9);
    v12 = mainPool_192ED4;
    ++v10;
    *(_DWORD *)((char *)v7 + dword_19C090 + 4) = v11;
    v13 = LbxReloadNext_126B42((int)aMainmenuLbx, (int16_t)v10, v12);
    v14 = dword_19C090;
    ++v6;
    *(int16_t *)((char *)v7 + dword_19C090 + 12) = -1000;
    v5 = v10 + 1;
    *(_DWORD *)((char *)v7 + v14 + 8) = v13;
    ServiceAudioTick_FE8BE(v14, (int)v13, v12, v7);
  }
  while ( v6 < 6 );
  // PORT (vlna 26 pokr. 52): `loc_810C1` je tyz sdileny epilog PlayMainMenuAnimation_80DB4,
  // jen o instrukci dal (bez `leave`, protoze sub_81ABE nema `enter`):
  // `pop edi / pop esi / pop edx / pop ecx / pop ebx / retn` = NAVRAT.
  return;
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19C08C: using guessed type int dword_19C08C;
// 19C090: using guessed type int dword_19C090;


//----- (00081B7C) --------------------------------------------------------
char *GetCreditsLbxName_81B7C(char *a1)
{
  char *v1; // edi
  char *result; // eax
  char *v3; // kr00_4
  char v4; // dh
  char *v5; // esi
  int16_t v6; // bx
  char v7; // dl
  char *v8; // edi
  char *v9; // esi

  v1 = a1;
  LOBYTE(a1) = language_199CAE;
  v3 = a1;
  result = (char *)(uint8_t)language_199CAE;
  switch ( language_199CAE )
  {
    case 1:
      v4 = -102;
      v5 = aGercrdtsLbx;
      v6 = 2;
      v7 = 2;
      goto LABEL_7;
    case 2:
      v4 = -92;
      v5 = aFrecrdtsLbx;
      goto LABEL_4;
    case 3:
      v4 = -110;
      v5 = aSpacrdtsLbx;
LABEL_4:
      v6 = 2;
      v7 = 1;
      goto LABEL_7;
    case 4:
      v4 = -110;
      v5 = aItacrdtsLbx;
      v6 = 2;
      v7 = 1;
LABEL_7:
      *(_DWORD *)v1 = *(_DWORD *)v5;
      v9 = v5 + 4;
      v8 = v1 + 4;
      *(_DWORD *)v8 = *(_DWORD *)v9;
      v9 += 4;
      v8 += 4;
      *(_DWORD *)v8 = *(_DWORD *)v9;
      v8[4] = v9[4];
      break;
    default:
      result = v3;
      v4 = 124;
      v6 = 3;
      v7 = 1;
      strcpy(v1, "CREDITS.LBX");
      break;
  }
  byte_19C09A = v4;
  word_19C094 = v6;
  byte_19C09E = v7;
  return result;
}
// 199CAE: using guessed type char language_199CAE;
// 19C094: using guessed type int16_t word_19C094;
// 19C09A: using guessed type char byte_19C09A;
// 19C09E: using guessed type char byte_19C09E;


//----- (00081CD3) --------------------------------------------------------
int sub_81CD3( unsigned int a1, int a2, unsigned int a3)
{
  int16_t v3; // dx
  int16_t v4; // ax
  int v5; // ecx
  int result; // eax

  v3 = 6 * a1;
  if ( a1 == 6 )
    v4 = GetMapZoomIndex_79917();
  else
    v4 = a3 + (uint16_t)GetMapZoomIndex_79917();
  v5 = (int16_t)(v3 + v4);
  result = LbxCacheLoad_127C27((int)aBuffer0Lbx_2, v5 + 148, lbxCachePool_193174);
  dword_19330C[v5] = result;
  return result;
}
// 193174: using guessed type int lbxCachePool_193174;
// 19330C: using guessed type int dword_19330C[57];


//----- (00081D15) --------------------------------------------------------
int InitCheatCodes_81D15(int a1, int a2)
{
  int v2; // eax
  int result; // eax

  word_182155 = sub_11ADB4((int)aEinstein, a2);
  word_182159 = sub_11ADB4((int)aMoola, a2);
  word_18215B = sub_11ADB4((int)aMenlo, a2);
  word_18215D = sub_11ADB4((int)aIseeall, a2);
  v2 = Hook150_1E6F7F((int)aScore, a2);   /* 1.50 081D5A */
  word_182163 = v2;
  LOWORD(v2) = numFields_1B3E0E;
  result = v2 - 1;
  word_19C154 = result;
  return result;
}
// 182155: using guessed type int16_t word_182155;
// 182159: using guessed type int16_t word_182159;
// 18215B: using guessed type int16_t word_18215B;
// 18215D: using guessed type int16_t word_18215D;
// 182163: using guessed type int16_t word_182163;
// 19C154: using guessed type int16_t word_19C154;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00081D73) --------------------------------------------------------
unsigned int sub_81D73()
{
  int v0; // edx
  int v1; // eax
  unsigned int result; // eax
  int v3; // edx
  int64_t v4; // [esp-Ch] [ebp-10h]
  int16_t v5; // [esp+0h] [ebp-4h] BYREF

  if ( byte_199F0C == 1 )
  {
    ResetMainScreenFields_89F8A();
    v0 = 0;
    do
    {
      v1 = 14 * (int16_t)v0;
      word_192FEA[v1] = -1000;
      ++v0;
      word_192FEC[v1] = -1000;
    }
    while ( (int16_t)v0 < 5 );
    word_19C176 = (uint16_t)AddButtonField_1151B0(244, 428, (int)&unk_179716, (_WORD *)dword_192EF8, asc_179714, 40);
    word_19C178 = (uint16_t)AddButtonField_1151B0(244, 455, (int)&unk_179716, (_WORD *)dword_192F00, asc_179717, 40);
    result = AddHiddenField_11438B(0, 0, 639, 479, &unk_179716, 41);
    word_19C15C = result;
  }
  else
  {
    sub_918D5(2);
    word_19C15C = -1000;
    word_19C17C = (uint16_t)AddButtonField_1151B0(249, 5, (int)&unk_179716, (_WORD *)dword_192EEC, aG, 41);
    word_19C162 = (uint16_t)AddButtonField_1151B0(544, 441, (int)&unk_179716, (_WORD *)dword_192E7C, aT, 40);
    word_19C176 = (uint16_t)AddButtonField_1151B0(244, 428, (int)&unk_179716, (_WORD *)dword_192EF8, asc_179714, 40);
    word_19C178 = (uint16_t)AddButtonField_1151B0(244, 455, (int)&unk_179716, (_WORD *)dword_192F00, asc_179717, 40);
    word_19C17E = sub_11A92E(17, 434, 79, 471, (int)&unk_179716, dword_192F10, 0, 425, aC_2, 40);
    word_19C184 = sub_11A92E(91, 434, 154, 471, (int)&unk_179716, dword_1932C8, 0, 425, aP, 40);
    word_19C188 = sub_11A92E(167, 434, 230, 471, (int)&unk_179716, dword_192ED8, 0, 425, asc_179721, 40);
    word_19C182 = sub_11A92E(312, 435, 379, 471, (int)&unk_179716, dword_1932A8, 306, 425, asc_179723, 40);
    word_19C172 = sub_11A92E(386, 435, 453, 471, (int)&unk_179716, dword_192E8C, 306, 425, aR_0, 40);
    word_19C17A = sub_11A92E(462, 435, 526, 471, (int)&unk_179716, dword_192EC4, 306, 425, aI, 40);
    word_19C15A = AddHiddenField_11438B(545, 49, 613, 119, &unk_179716, 41);
    word_19C158 = AddHiddenField_11438B(545, 122, 613, 192, &unk_179716, 41);
    word_19C16A = AddHiddenField_11438B(545, 197, 613, 267, &unk_179716, 41);
    word_19C166 = AddHiddenField_11438B(545, 270, 613, 340, &unk_179716, 41);
    word_19C168 = AddHiddenField_11438B(545, 344, 613, 415, &unk_179716, 41);
    sub_90430();
    v3 = 22;
    SaveWindowAndClipping_8FD71(&v5);
    SetWindow_128AB6(22, 22, 527, 421);
    EnableClipping_12B634();
    RestoreWindowAndClipping_8FD56(v5);
    word_19C16E = word_190208[0];
    if ( byte_19C190 )
    {
      v3 = 470;
      word_19C18C = AddHiddenField_11438B(630, 470, 639, 479, &unk_179716, 0);
    }
    else
    {
      word_19C18C = -1000;
    }
    ResetWindow_128BE7();
    HIDWORD(v4) = &word_1999C2;
    LODWORD(v4) = &word_1999C4;
    word_19C170 = sub_11ADB4((int)aQ, v3);
    result = sub_114DCA(22, 22, 1, 1, 506, 400, v4, 0);
    word_1999C8 = result;
  }
  return result;
}
// 190208: using guessed type int16_t word_190208[72];
// 192E7C: using guessed type int dword_192E7C;
// 192E8C: using guessed type int dword_192E8C;
// 192EC4: using guessed type int dword_192EC4;
// 192ED8: using guessed type int dword_192ED8;
// 192EEC: using guessed type int dword_192EEC;
// 192EF8: using guessed type int dword_192EF8;
// 192F00: using guessed type int dword_192F00;
// 192F10: using guessed type int dword_192F10;
// 192FEA: using guessed type int16_t word_192FEA[];
// 192FEC: using guessed type int16_t word_192FEC[];
// 1932A8: using guessed type int dword_1932A8;
// 1932C8: using guessed type int dword_1932C8;
// 1999C2: using guessed type int16_t word_1999C2;
// 1999C4: using guessed type int16_t word_1999C4;
// 1999C8: using guessed type int16_t word_1999C8;
// 199F0C: using guessed type char byte_199F0C;
// 19C158: using guessed type int16_t word_19C158;
// 19C15A: using guessed type int16_t word_19C15A;
// 19C15C: using guessed type int16_t word_19C15C;
// 19C162: using guessed type int16_t word_19C162;
// 19C166: using guessed type int16_t word_19C166;
// 19C168: using guessed type int16_t word_19C168;
// 19C16A: using guessed type int16_t word_19C16A;
// 19C16E: using guessed type int16_t word_19C16E;
// 19C170: using guessed type int16_t word_19C170;
// 19C172: using guessed type int16_t word_19C172;
// 19C176: using guessed type int16_t word_19C176;
// 19C178: using guessed type int16_t word_19C178;
// 19C17A: using guessed type int16_t word_19C17A;
// 19C17C: using guessed type int16_t word_19C17C;
// 19C17E: using guessed type int16_t word_19C17E;
// 19C182: using guessed type int16_t word_19C182;
// 19C184: using guessed type int16_t word_19C184;
// 19C188: using guessed type int16_t word_19C188;
// 19C18C: using guessed type int16_t word_19C18C;
// 19C190: using guessed type char byte_19C190;


//----- (000821A6) --------------------------------------------------------
unsigned int sub_821A6(uint16_t *a1, uint16_t *a2, _WORD *a3, _WORD *a4)
{
  int v4; // kr00_4
  int v5; // kr04_4
  uint16_t v6; // ax
  _WORD *v7; // ecx
  uint16_t v8; // ax
  _WORD *v9; // ecx
  unsigned int result; // eax

  v4 = 506 - *(int16_t *)dword_1975CC;
  v5 = 400 - *(int16_t *)(dword_1975CC + 2);
  v6 = (uint16_t)AddButtonField_1151B0(v4 / 2 + 85, v5 / 2 + 111, (int)&unk_179716, (_WORD *)dword_1975D0, aA_1, 40);
  v7 = (_WORD *)dword_1975B4;
  *a1 = v6;
  v8 = (uint16_t)AddButtonField_1151B0(v4 / 2 + 209, v5 / 2 + 111, (int)&unk_179716, v7, aI, 40);
  v9 = (_WORD *)dword_1975C0;
  *a2 = v8;
  *a3 = (uint16_t)AddButtonField_1151B0(v4 / 2 + 336, v5 / 2 + 111, (int)&unk_179716, v9, &off_17972D, 40);
  AddHiddenField_11438B(
    v4 / 2 + 21,
    v5 / 2 + 21,
    v4 / 2 + 21 + *(_WORD *)dword_1975CC,
    *(_WORD *)(dword_1975CC + 2) + v5 / 2 + 21,
    &unk_179716,
    0);
  result = AddHiddenField_11438B(0, 0, 639, 479, (_BYTE *)&off_17972D + 2, 41);
  *a4 = result;
  return result;
}
// 17972D: using guessed type _UNKNOWN *off_17972D;
// 1975B4: using guessed type int dword_1975B4;
// 1975C0: using guessed type int dword_1975C0;
// 1975CC: using guessed type int dword_1975CC;
// 1975D0: using guessed type int dword_1975D0;


//----- (000822AF) --------------------------------------------------------
void sub_822AF()
{
  int16_t i; // si
  int16_t v1; // bx
  int v2; // eax
  int16_t v3; // ax
  int16_t v4; // dx
  int16_t v5; // bx
  int v6; // eax
  _DWORD v7[2]; // [esp+0h] [ebp-10h]
  int16_t v8; // [esp+8h] [ebp-8h] BYREF
  int16_t v9; // [esp+Ch] [ebp-4h] BYREF

  v7[0] = *(_DWORD *)asc_81BFC;
  v7[1] = *(_DWORD *)&asc_81BFC[2];
  for ( i = 0; i < numStars_19999A; ++i )
  {
    GetStarMapPosition_85B93(i, &v9, &v8);
    v1 = GetMapZoomIndex_79917();
    v2 = ((uint8_t*)stars_19306C) + 113 * i;
    if ( *(_BYTE *)(v2 + 22) == 6 )
    {
      v3 = *((_WORD *)v7 + v1);
    }
    else
    {
      v4 = *(uint8_t *)(v2 + 19);
      v3 = word_1931AC[(int16_t)(v4 + GetMapZoomIndex_79917())];
    }
    v5 = AddCircleField_1146FD(v9, v8, v3 / 2 - 2, &unk_179716, 0);
    v6 = i;
    word_190208[v6] = v5;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x83CFF je epilog funkce */
}
// 81BFC: using guessed type wchar_t asc_81BFC[3];
// 190208: using guessed type int16_t word_190208[72];
// 19306C: using guessed type int stars_19306C;
// 1931AC: using guessed type int16_t word_1931AC[];
// 19999A: using guessed type int16_t numStars_19999A;


