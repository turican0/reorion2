#include <stdarg.h>
#include "orion_common.h"

/* info screen, reference (0x106CAC - 0x10A064) */

//----- (00106CAC) --------------------------------------------------------
void InfoScreen_106CAC( int a1)
{
  int16_t v1; // si
  _DWORD *v2; // edx
  int v3; // eax
  int v4; // esi
  int v5; // eax
  _DWORD *v6; // edx
  int v7; // eax
  int v8; // esi
  int v9; // eax
  _DWORD *v10; // edx
  int v11; // eax
  uint16_t v12; // si
  _WORD *v13; // ecx
  int16_t v14; // dx
  int16_t v15; // ax
  int v16 = 0; // eax
  int v17; // esi
  int v18; // edx
  int v19; // ebx
  int16_t v20; // ax
  int v21; // eax
  char v22; // dl
  int v23; // [esp-Ch] [ebp-6Ah]
  /* PORT (vlna 122): v originale je tohle JEDNO pole 26 ctyrbajtovych handlu
     LBX obrazku na var_5E - plni ho smycka `(&v24)[v3] = v2` pro v3 = 1..25.
     IDA ho rozsekala na v24 (`_DWORD *`), v25, v26 a v27[23] (1+1+1+23 = 26).
     V portu to znamenalo dvoji chybu naraz: zapisy sly mimo `v24` (samostatna
     lokalka) a jeste s krokem 8 B misto 4 B, protoze `v24` mela typ ukazatele.
     DrawIncomeChart_107214 pak cetla `*(uint32_t *)(a1 + 92)` = prvek 20, tedy nulu, a hra
     na obrazovce INFO padla. Drzeno jako jedno pole. */
  uint32_t v24[26]; // [esp+0h] [ebp-5Eh] BYREF
#define v25 (v24[1])
#define v26 ((_WORD *)(intptr_t)v24[2])
#define v27 (v24 + 3)
  int v28[7]; // [esp+68h] [ebp+Ah] BYREF
  _DWORD v29[7]; // [esp+84h] [ebp+26h] BYREF
  _BYTE v30[28]; // [esp+A0h] [ebp+42h] BYREF
  _BYTE v31[16]; // [esp+BCh] [ebp+5Eh] BYREF
  int v32; // [esp+CCh] [ebp+6Eh] BYREF
  int v33; // [esp+D0h] [ebp+72h] BYREF
  int v34; // [esp+D4h] [ebp+76h]
  int v35; // [esp+D8h] [ebp+7Ah]
  int v36; // [esp+DCh] [ebp+7Eh]

  curPlayerPtr_192BD8 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
  GetAutoFunction_107AF(&v32);
  SavePalette_131970();
  ClearFields_11C2F0();
  FadeOut_C5BB9();
  SetPageOff_124D41();
  sub_124C08();
  byte_1AD207 = 0;
  if ( !returnScreen_199A10 )
    byte_1AD208 = 0;
  byte_199BA3[0] = currentPlayer_19999C;
  sub_10248B(1, 0);
  v1 = 1;
  v24[0] = (uint32_t)(uintptr_t)LbxReload_126AFD((int)aInfoLbx, 0, mainPool_192ED4);
  do
  {
    v2 = LbxReloadNext_126B42((int)aInfoLbx, v1, mainPool_192ED4);
    v3 = (uint16_t)v1++;
    v24[v3] = (uint32_t)(uintptr_t)v2;
  }
  while ( (uint16_t)v1 < 0x1Au );
  v4 = 0;
  do
  {
    v5 = GetPictureBufferSize_12DAA4(24, 108);
    v6 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v5);
    v7 = (uint16_t)v4++;
    v28[v7] = (int)v6;
  }
  while ( (uint16_t)v4 < 7u );
  v8 = 0;
  do
  {
    v9 = GetPictureBufferSize_12DAA4(160, 20);
    v10 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v9);
    v11 = (uint16_t)v8++;
    v29[v11] = v10;
  }
  while ( (uint16_t)v8 < 7u );
  v36 = sub_1075AB((int)v30);
  DrawIncomeChart_107214((int)(intptr_t)v24, (int)v28, (int)v29, (int)v30);
  MarkPaletteChanged_1318D4(0, 255);
  FlicUnpackIfNeeded_12B79D(v25);
  ResetPaletteDarkness_102CDF();
  sub_24E96(v25);
  v33 = (players_197F98[currentPlayer_19999C].infoPanel & 0x70) >> 4;
  v12 = 0;
  word_1AD204 = (uint16_t)AddButtonField_1151B0(535, 434, (int)&unk_17A28B, v26, asc_17A289, 40);
  do
  {
    v23 = (int16_t)v12;
    v13 = (_WORD *)(intptr_t)v27[v12];
    v14 = (uint8_t)byte_183C28[2 * v12];
    v15 = (uint8_t)byte_183C27[2 * v12++];
    AddMultiButtonField_115383(v15, v14, (int)&unk_17A28B, v13, (int)&v33, v23, &unk_17A28B, 41);
  }
  while ( v12 < 5u );
  LOWORD(v16) = GetFieldCount_113E65();
  v17 = v16;
  if ( language_199CAE )
    sprintf(v31, "%i,%i", stardate_192FD8 / 10, stardate_192FD8 % 10);
  else
    sprintf(v31, "%i.%i", stardate_192FD8 / 10, stardate_192FD8 % 10);
  v34 = v36 - 1;
  byte_1AD209 = 1;
  v35 = v17 - 1;
  while ( 1 )
  {
    word_19994C = 0;
    byte_199BA3[0] = currentPlayer_19999C;
    sub_10248B(1, 0);
    Fill_128C32(0, 0, 639, 479, 0);
    SetFontEffectColors_120DED(176, 176);
    sub_129130(212, 23, 620, 457, 178, 179, 179);
    FlicDraw_12A478(0, 0, (int)v24[0]);
    SetFontStyle_120BB5(4, (int)&unk_183B1E);
    PrintCentered_1210FD(151, 27, (int)v31);
    DrawIncomeBreakdown_10709A(v28, (int)v29, v34);
    v18 = (int)&unk_183B1E;
    MarkBlock_1112EC(mainPool_192ED4, (int)&unk_183B1E);
    v19 = dword_184378;
    RestoreFieldCount_119400(v35);
    sub_131B34();
    SetFontStyle_120BB5(5, (int)&unk_183B1E);
    switch ( (int16_t)v33 )
    {
      case 0:
        sub_103A1B();
        v18 = (int16_t)v17;
        v20 = InfoHistoryGraphPage_107E95((int)(intptr_t)v24, (int16_t)v17, a1);
        goto LABEL_17;
      case 1:
        sub_103A0C();
        v18 = (int16_t)v17;
        v20 = InfoTechReviewPage_108057((int)(intptr_t)v24, v17);
        byte_183F42 = 0;
        goto LABEL_17;
      case 2:
        sub_1039FD();
        v18 = (int16_t)v17;
        v20 = InfoRaceStatisticsPage_1089C6((int)(intptr_t)v24, v17);   /* wave 179: asm 0x107007 eax = &var_E0, edx = si */
        goto LABEL_17;
      case 3:
        sub_1039EE();
        v18 = (int16_t)v17;
        v20 = InfoTurnSummaryPage_108F98((int)(intptr_t)v24, (int16_t)v17);   /* wave 178: asm 0x106FD7 `mov edi, eax` */
        goto LABEL_17;
      case 4:
        v18 = (int16_t)v17;
        v20 = InfoReferencePage_109331((int)(intptr_t)v24, (int16_t)v17);   /* wave 123: second argument; wave 178: result */
LABEL_17:
        a1 = v20;
        break;
      default:
        break;
    }
    while ( v19 < dword_184378 )
      --dword_184378;
    ReleaseBlock_1113CC(mainPool_192ED4, v18);
    DeactivateHelpList_1196F7();
    if ( a1 == word_1AD204 )
    {
      v21 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
      v22 = v33 & 7;
      *(_BYTE *)(v21 + 3679) &= 0x8Fu;
      *(_BYTE *)(v21 + 3679) |= 16 * v22;
      ClearFields_11C2F0();
      DeactivateAutoFunction_119281();
      currentScreen_199A08 = 0;
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x107668 je epilog funkce */
    }
  }
}
#undef v25
#undef v26
#undef v27
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183F42: using guessed type char byte_183F42;
// 184378: using guessed type int dword_184378;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199CAE: using guessed type char language_199CAE;
// 1AD204: using guessed type int16_t word_1AD204;
// 1AD207: using guessed type char byte_1AD207;
// 1AD208: using guessed type char byte_1AD208;
// 1AD209: using guessed type char byte_1AD209;


//----- (0010709A) --------------------------------------------------------
int DrawIncomeBreakdown_10709A(int *a1, int a2, int a3)
{
  uint16_t v4; // si
  int v5; // edi
  int *v6; // eax
  int v7; // esi
  uint16_t i; // cx
  int16_t v9; // dx
  int v10; // ebx
  int v11; // esi
  void *v12; // edx
  char v14[64]; // [esp+0h] [ebp-12h] BYREF
  char v15[40]; // [esp+40h] [ebp+2Eh] BYREF
  char v16[40]; // [esp+68h] [ebp+56h] BYREF
  int v17; // [esp+90h] [ebp+7Eh]

  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v17 = a2;
  FlicDraw_12A478(30, 212, *a1);
  if ( a3 > 0 )
  {
    v4 = 6;
    v5 = (18 * (a3 - 1) - 24) / 2 + 120;
    do
    {
      v6 = &a1[v4];
      if ( *v6 )
      {
        FlicDraw_12A478(v5, 212, *v6);
        v5 -= 18;
      }
      --v4;
    }
    while ( v4 );
  }
  v7 = 344;
  for ( i = 0; i < 7u; ++i )
  {
    v9 = v7;
    v7 += 16;
    v10 = *(_DWORD *)(v17 + 4 * i);
    FlicDraw_12A478(25, v9, v10);
  }
  SetFontStyle_120BB5(1, (int)&unk_183B1E);
  LoadLbxMessage_249F9(aBilltextLbx, 17, v15, 40);
  PrintCentered_1210FD(42, 324, (int)v15);
  LoadLbxMessage_249F9(aBilltextLbx, 18, v16, 40);
  PrintCentered_1210FD(120, 324, (int)v16);
  v11 = *(int16_t *)(curPlayerPtr_192BD8 + 174) - *(_DWORD *)(curPlayerPtr_192BD8 + 180);
  if ( v11 < 0 )
    v12 = &unk_183B2E;
  else
    v12 = &unk_183B1E;
  SetFontStyle_120BB5(2, (int)v12);
  LoadLbxMessage_249F9(aBilltextLbx, 27, v14, 64);
  DecodeMsgNum_24E08(v14, (int16_t)v11, 64);
  return PrintCentered_1210FD(105, 196, (int)v14);
}
// 24E08: using guessed type int DecodeMsgNum_24E08(_DWORD, _DWORD, _DWORD);
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (00107214) --------------------------------------------------------
_DWORD *DrawIncomeChart_107214(int a1, int a2, int a3, int a4)
{
  int v5; // eax
  int v6; // eax
  int v7; // eax
  uint16_t v8; // di
  int v9; // edx
  int16_t *v10; // esi
  int v11; // esi
  int16_t *v12; // ecx
  int v13; // esi
  int64_t v14; // rax
  char *v15; // edi
  int16_t *v16; // ecx
  int v17; // ebx
  int v18; // ecx
  int v19; // eax
  _DWORD *result; // eax
  char v21[39]; // [esp+0h] [ebp+2h] BYREF
  char v22; // [esp+27h] [ebp+29h] BYREF
  _BYTE v23[32]; // [esp+28h] [ebp+2Ah] BYREF
  int v24; // [esp+48h] [ebp+4Ah]
  int v25; // [esp+4Ch] [ebp+4Eh]
  int v26; // [esp+50h] [ebp+52h]
  int16_t *v27; // [esp+54h] [ebp+56h]
  int16_t *v28; // [esp+58h] [ebp+5Ah]
  int16_t *v29; // [esp+5Ch] [ebp+5Eh]
  int16_t *v30; // [esp+60h] [ebp+62h]
  int v31; // [esp+64h] [ebp+66h]
  int16_t *v32; // [esp+68h] [ebp+6Ah]
  int v33; // [esp+6Ch] [ebp+6Eh]
  int v34; // [esp+70h] [ebp+72h]
  int16_t v35; // [esp+74h] [ebp+76h]
  int v36; // [esp+78h] [ebp+7Ah]
  int v37; // [esp+7Ch] [ebp+7Eh]

  v25 = a2;
  v31 = a3;
  v26 = a4;
  MarkBlock_1112EC(mainPool_192ED4, 9);
  v5 = GetPictureBufferSize_12DAA4(24, 9);
  v28 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v5);
  CreateBlankPicture_12D8F5(24, 9, (int)v28);
  AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(a1 + 92), v28);
  v6 = GetPictureBufferSize_12DAA4(24, 6);
  v32 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v6);
  CreateBlankPicture_12D8F5(24, 6, (int)v32);
  AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(a1 + 100), v32);
  v7 = GetPictureBufferSize_12DAA4(24, 108);
  v27 = (int16_t *)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  CreateBlankPicture_12D8F5(24, 108, (int)v27);
  AddPictureToBitmap_12F7E6(0, 0, (int16_t *)(intptr_t)*(uint32_t *)(a1 + 88), v27);
  v8 = 0;
  v29 = (int16_t *)(intptr_t)*(uint32_t *)(a1 + 96);
  do
  {
    v9 = 4 * v8;
    if ( *(int *)(v9 + v26) <= 0 && v8 )
    {
      *(_DWORD *)(v9 + v25) = 0;
    }
    else
    {
      v24 = 4 * v8;
      /* vlna 122: pole ctyrbajtovych handlu - na x64 se nesmi cist jako 8 B */
      v10 = (int16_t *)(intptr_t)*(uint32_t *)(v24 + v25);
      CreateBlankPicture_12D8F5(24, 108, (int)v10);
      AddPictureToBitmap_12F7E6(0, (int16_t)(100 - *(_WORD *)(v24 + v26)), v27, v10);
      sub_12EFBD(0, 99, v10, (int *)v28, 1);
      AddPictureToBitmap_12F7E6(0, 102, v32, v10);
      /* vlna 122: off_183B77 je tabulka sedmi ukazatelu - v24 je 4*i */
      sub_10A064(v10, (int)(intptr_t)off_183B77[v24 / 4], 1u, 7u);
    }
    ++v8;
  }
  while ( v8 < 7u );
  v34 = 0;
  v33 = 0;
  v36 = 0xFFFF;
  v37 = 19;
  do
  {
    v11 = (uint16_t)v34;
    v30 = (int16_t *)(intptr_t)*(uint32_t *)(v31 + 4 * (uint16_t)v33);   /* vlna 122 */
    v12 = v30;
    CreateBlankPicture_12D8F5(160, 20, (int)v30);
    v13 = 4 * v11;
    AddPictureToBitmap_12F7E6(0, 0, v29, v12);
    sub_10A064(v30, (int)(intptr_t)off_183B77[v13 / 4], 1u, 7u);   /* vlna 122 */
    SetFontStyle_120BB5(2, (int)(intptr_t)off_183BCB[v13 / 4]);   /* vlna 122 */
    if ( (_WORD)v34 )
    {
      v16 = v30;
      sprintf(v23, "%3i%%", *(_DWORD *)(v26 + v13));
      PrintToBitmap_122A6E(27, 3, (int)v23, (int)v16);
      v17 = 0;
      do
      {
        v18 = (int16_t)v17;
        v19 = (int16_t)v17++ / 2 + 1;
        v21[v18] = v19;
      }
      while ( (int16_t)v17 < 8 );
      switch ( (int16_t)v36 )
      {
        case 0:
          v35 = 20;
          break;
        case 1:
          v35 = 168;
          break;
        case 2:
          v35 = 174;
          break;
        case 3:
          v35 = 162;
          break;
        case 4:
          v35 = 151;
          break;
        case 5:
          v35 = 185;
          break;
        default:
          break;
      }
      v21[0] = v35;
      SetFontStyle_120BB5(2, (int)v21);
      LoadLbxMessage_249F9(aBilltextLbx, (int16_t)v37, v21, 40);
      PrintToBitmapCentered_1229C5(108, 3, (int)v21, (int)v30);
    }
    else
    {
      sprintf(v23, "%i", *(int16_t *)(curPlayerPtr_192BD8 + 174));
      LoadLbxMessage_249F9(aBilltextLbx, 19, v21, 40);   /* vlna 129: asm 0x10744B `mov edx, 13h` */
      v15 = (char *)v23 - 1;   /* vlna 124: cil je sousedni buffer v23, ne &v22 */
      do
        ++v15;
      while ( *v15 );
      strcpy(v15, v21);
      if ( (int16_t)GetStringWidth_12066F((int)v23) > 126 )
        SetFontCharSpacing_120E8C(1);
      PrintToBitmapCentered_1229C5(92, 3, (int)v23, (int)v30);
      fontCharSpacing_1B3EA6 = word_1B43BC;
    }
    ++v36;
    ++v34;
    ++v33;
    ++v37;
  }
  while ( (uint16_t)v33 < 7u );
  result = ReleaseBlock_1113CC(mainPool_192ED4, 3);
  byte_183B36 = -80;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183B36: using guessed type char byte_183B36;
// 183B77: using guessed type _UNKNOWN *off_183B77;
// 183BCB: using guessed type _UNKNOWN *off_183BCB;
// 192BD8: using guessed type int curPlayerPtr_192BD8;
// 192ED4: using guessed type int mainPool_192ED4;
// 1B3EA6: using guessed type int16_t fontCharSpacing_1B3EA6;
// 1B43BC: using guessed type int16_t word_1B43BC;


//----- (001075AB) --------------------------------------------------------
int sub_1075AB(int a1)
{
  int v2; // esi
  uint16_t i; // dx
  int v4; // ecx
  int v5; // eax
  _DWORD v7[8]; // [esp+0h] [ebp-24h]
  int v8; // [esp+20h] [ebp-4h]

  v7[0] = *(int16_t *)(curPlayerPtr_192BD8 + 174);
  v7[1] = *(int16_t *)(curPlayerPtr_192BD8 + 184);
  v7[2] = *(int16_t *)(curPlayerPtr_192BD8 + 186);
  v7[3] = *(int16_t *)(curPlayerPtr_192BD8 + 188);
  v7[4] = *(int16_t *)(curPlayerPtr_192BD8 + 190);
  v7[5] = *(int16_t *)(curPlayerPtr_192BD8 + 192);
  v2 = 0;
  v7[6] = *(int16_t *)(curPlayerPtr_192BD8 + 194);
  for ( i = 0; i <= 6u; ++i )
  {
    if ( v2 < v7[i] )
      v2 = v7[i];
  }
  v4 = 0;
  if ( v2 <= 0 )
  {
    memset(a1, 0, 28);
  }
  else
  {
    v8 = 0;
    do
    {
      v5 = 1000 * v7[(uint16_t)v8] / v2 + 5;
      v7[7] = 10;
      v5 /= 10;
      *(_DWORD *)(a1 + 4 * (uint16_t)v8) = v5;
      if ( v5 )
        ++v4;
      ++v8;
    }
    while ( (uint16_t)v8 < 7u );
  }
  return v4;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (0010766E) --------------------------------------------------------
int sub_10766E()
{
  int step; // edi (wave 183: x step per turn, returned in eax at 1078A2)
  int v0; // esi
  int v1; // edi
  int16_t v2; // ax
  int16_t v3; // ax
  int v4; // esi
  int v5; // eax
  int v6; // ebx
  int v7; // edi
  int16_t v8; // cx
  int16_t v9; // cx
  int v10; // esi
  int16_t v11; // ax
  int v12; // ecx
  _BYTE v13[16]; // [esp+0h] [ebp-24h] BYREF
  int v14; // [esp+10h] [ebp-14h]
  int v15; // [esp+14h] [ebp-10h]
  int v16; // [esp+18h] [ebp-Ch]
  int v17; // [esp+1Ch] [ebp-8h]
  int v18; // [esp+20h] [ebp-4h]

  v0 = 237;
  v1 = 0;
  while ( 1 )
  {
    v2 = (uint8_t)byte_183D95[(uint16_t)v1++];
    v3 = v2 + 390;
    if ( (uint16_t)v1 >= 0xAu )
      v1 = 0;
    v14 = v3;
    DrawLine_134D2D((int16_t)v0, 389, (int16_t)v0, v3, 177);
    v4 = v0 + 1;
    v5 = (int16_t)v4;
    v6 = (int16_t)v4;
    v0 = v4 + 9;
    DrawLine_134D2D(v5, 389, v6, v14, 185);
    if ( (uint16_t)v0 > 0x24Cu )
    {
      DrawLine_134D2D(232, 390, 588, 390, 185);
      v16 = 390;
      DrawLine_134D2D(237, 140, 237, 396, 177);
      v7 = 0;
      DrawLine_134D2D(238, 140, 238, 396, 185);
      while ( 1 )
      {
        v8 = (uint8_t)byte_183D95[(uint16_t)v7++];
        v9 = 238 - v8;
        if ( (uint16_t)v7 >= 0xAu )
          v7 = 0;
        v10 = (int16_t)v16;
        PutPixel_12972D(v9 - 1, v16, 177);
        v16 -= 10;
        DrawLine_134D2D(v9, v10, 239, v10, 185);
        if ( (uint16_t)v16 < 0x8Cu )
        {
          SetFontStyle_120BB5(1, (int)&unk_183B1E);
          v11 = stardate_192FD8 + 30536;
          v12 = 35000;
          if ( (int16_t)(stardate_192FD8 + 30536) > 35 )
          {
            if ( v11 > 70 )
            {
              if ( v11 > 175 )
              {
                v18 = 50;
                step = 1;
                if ( v11 > 350 )
                  v12 = 10 * ((stardate_192FD8 - 345) / 10);
              }
              else
              {
                v18 = 25;
                step = 2;
              }
            }
            else
            {
              v18 = 10;
              step = 5;
            }
          }
          else
          {
            v18 = 5;
            step = 10;
          }
          v15 = 239;
          v17 = 0;
          while ( 1 )
          {
            if ( v12 % 5 || !(v12 % 10) )
            {
              itoa(v12 / 10, v13, 10, v12);
            }
            else if ( language_199CAE )
            {
              sprintf(v13, "%i,%i", v12 / 10, v12 % 10);
            }
            else
            {
              sprintf(v13, "%i.%i", v12 / 10, v12 % 10);
            }
            ++v17;
            PrintCentered_1210FD(v15, 400, (int)v13);
            v15 += 50;
            v12 += (int16_t)v18;
            if ( (int16_t)v17 >= 8 )
              return step;   /* wave 183: 1078A2 mov eax, edi; jmp epilog 107667 */
          }
        }
      }
    }
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 192FD8: using guessed type int stardate_192FD8;
// 199CAE: using guessed type char language_199CAE;


//----- (001078A9) --------------------------------------------------------
int sub_1078A9(int a1)
{
  int result; // eax
  int v3 = 0; // edx
  int v4; // ecx
  int v5; // edx

  result = 0;
  do
  {
    HIWORD(v3) = HIWORD(players_197F98);
    LOWORD(v3) = players_197F98[currentPlayer_19999C].infoPanel;
    v4 = v3 & (1 << result);
    v5 = (int16_t)result++;
    *(_WORD *)(a1 + 2 * v5) = v4;
  }
  while ( (int16_t)result < 4 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (001078ED) --------------------------------------------------------
int sub_1078ED(int a1)
{
  int result; // eax

  result = 0;
  do
  {
    if ( *(_WORD *)(a1 + 2 * (int16_t)result) )
      players_197F98[currentPlayer_19999C].infoPanel |= 1 << result;
    else
      players_197F98[currentPlayer_19999C].infoPanel &= ~(1 << result);
    ++result;
  }
  while ( (int16_t)result < 4 );
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010794C) --------------------------------------------------------
void sub_10794C(int a1)
{
  int v1; // eax
  int v2 = 0; // ebx
  int v3; // ecx
  int v4; // edx
  int16_t v5; // si
  int16_t v6; // ax
  int v7; // edx
  int16_t v8; // si
  int v9; // eax
  int16_t v10; // bx
  int16_t v11; // cx
  int v12; // eax
  int16_t v13; // cx
  int v14; // eax
  int v15; // edi
  int16_t i; // si
  int16_t v17; // dx
  int16_t v18; // di
  unsigned int v19; // edx
  int16_t v20; // cx
  int16_t v21; // bx
  int v22; // eax
  unsigned int v23; // ecx
  int16_t v24; // ax
  int16_t v25; // di
  int v26; // eax
  int16_t v27; // si
  int v28; // ebx
  int v29 = 0; // edx
  int16_t v30; // di
  int v31; // eax
  int16_t v32; // si
  int v33; // eax
  uint16_t v34; // dx
  _BYTE v36[11200]; // [esp+4h] [ebp-2C30h] BYREF
  _BYTE v37[32]; // [esp+2BC4h] [ebp-70h] BYREF
  _BYTE v38[12]; // [esp+2BE4h] [ebp-50h]
  unsigned int v39; // [esp+2BF0h] [ebp-44h]
  int v40; // [esp+2BF4h] [ebp-40h]
  int v41; // [esp+2BF8h] [ebp-3Ch]
  int v42; // [esp+2BFCh] [ebp-38h]
  int v43; // [esp+2C00h] [ebp-34h] BYREF
  int v44; // [esp+2C04h] [ebp-30h]
  int v45; // [esp+2C08h] [ebp-2Ch]
  int v46; // [esp+2C0Ch] [ebp-28h]
  int v47; // [esp+2C10h] [ebp-24h]
  int v48; // [esp+2C14h] [ebp-20h]
  int v49; // [esp+2C18h] [ebp-1Ch]
  int v50; // [esp+2C1Ch] [ebp-18h]
  int v51; // [esp+2C20h] [ebp-14h]
  int v52; // [esp+2C24h] [ebp-10h]
  int v53; // [esp+2C28h] [ebp-Ch]
  int v54; // [esp+2C2Ch] [ebp-8h]
  int v55; // [esp+2C30h] [ebp-4h]

  v1 = 0;
  do
  {
    HIWORD(v2) = HIWORD(players_197F98);
    LOWORD(v2) = players_197F98[currentPlayer_19999C].infoPanel;
    v3 = (1 << v1) & v2;
    v4 = (int16_t)v1++;
    *(_WORD *)&v38[2 * v4] = v3;
  }
  while ( (int16_t)v1 < 4 );
  v5 = 0;
  v6 = 0;
  do
  {
    v7 = v5;
    if ( *(_WORD *)&v38[2 * v5] )
      ++v6;
    ++v5;
  }
  while ( v5 < 4 );
  if ( !v6 )
LABEL_72:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x107667 je epilog funkce */
  v47 = *(_DWORD *)v38;
  v52 = *(_DWORD *)&v38[2];
  v46 = *(_DWORD *)&v38[4];
  v8 = word_199934 - 1;
  v45 = *(_DWORD *)&v38[6];
  while ( v8 >= 0 )
  {
    LOWORD(v7) = (uint8_t)byte_199BA3[v8];
    v9 = 3753 * (uint8_t)byte_199BA3[v8];
    v54 = v7;
    v10 = 0;
    v7 = v9 + (uint8_t*)players_197F98;
    v41 = v9 + (uint8_t*)players_197F98;
    v11 = sub_1029D1(&v43);
    while ( v10 < (int16_t)v43 )
    {
      v12 = 0;
      if ( (_WORD)v47 )
        v12 = (uint16_t)word_17D638 * *(uint8_t *)(v41 + v11 + 2971);
      if ( (_WORD)v45 )
      {
        v40 = *(uint8_t *)(v41 + v11 + 2621);
        v12 += v40 * (uint16_t)word_17D63E;
      }
      if ( (_WORD)v46 )
      {
        v40 = *(uint8_t *)(v41 + v11 + 2271);
        v12 += v40 * (uint16_t)word_17D63C;
      }
      if ( (_WORD)v52 )
      {
        v40 = *(uint8_t *)(v41 + v11 + 3321);
        v12 += v40 * (uint16_t)word_17D63A;
      }
      v7 = 4 * v10 + 1400 * (int16_t)v54;
      ++v11;
      *(_DWORD *)&v36[v7] = v12;
      if ( v11 >= 350 )
        v11 = 0;
      ++v10;
    }
    --v8;
  }
  v13 = word_199934;
  while ( --v13 >= 0 )
  {
    v14 = v13;
    LOWORD(v14) = (uint8_t)byte_199BA3[v13];
    v15 = 0;
    v55 = v14;
    do
    {
      for ( i = 0; i < (int16_t)v43; ++i )
      {
        v40 = 1400 * (int16_t)v55;
        v17 = i;
        sub_107D5B((int)&v36[v40], v17, v43);
      }
      ++v15;
    }
    while ( (int16_t)v15 < 10 );
  }
  v18 = word_199934;
  v19 = 0;
  while ( --v18 >= 0 )
  {
    v20 = 0;
    v21 = (uint8_t)byte_199BA3[v18];
    while ( v20 < (int16_t)v43 )
    {
      *(_DWORD *)&v38[8] = 1400 * v21;
      v22 = *(_DWORD *)&v38[8] + 4 * v20;
      if ( v19 < *(_DWORD *)&v36[v22] )
        v19 = *(_DWORD *)&v36[v22];
      ++v20;
    }
  }
  v23 = 25;
  v24 = 0;
  while ( 1 )
  {
    while ( 1 )
    {
      if ( v24 )
      {
        v25 = word_199934 - 1;
        v39 = 100 * v23 / 0xFA;
        while ( v25 >= 0 )
        {
          v26 = v25;
          LOWORD(v26) = (uint8_t)byte_199BA3[v25];
          v27 = 0;
          v50 = v26;
          while ( v27 < (int16_t)v43 )
          {
            v28 = 4 * v27++ + 1400 * (int16_t)v50;
            *(_DWORD *)&v36[v28] = 100 * *(_DWORD *)&v36[v28] / v39;
          }
          --v25;
        }
        SetFontStyle_120BB5(1, (int)&unk_183B1E);
        itoa(v23, v37, 10, v23);
        HIWORD(v29) = 0;
        Print_1212B3(246, 138, (int)v37);
        v30 = word_199934;
        --v43;
        while ( --v30 >= 0 )
        {
          LOWORD(v29) = (uint8_t)byte_199BA3[v30];
          v31 = dword_1ACFC0[(uint8_t)byte_199BA3[v30]];
          v51 = 238;
          v32 = 0;
          LOWORD(v31) = *(uint8_t *)(v31 + 7);
          v49 = v29;
          v44 = v31;
          while ( v32 < (int16_t)v43 )
          {
            v33 = 1400 * (int16_t)v49 + 4 * v32;
            v42 = (uint16_t)(390 - *(_WORD *)&v36[v33]);
            v34 = 390 - *(_WORD *)&v36[v33 + 4];
            v48 = a1 + v51;
            v53 = v34;
            DrawLine_134D2D((int16_t)(v51 + 1), (int16_t)(v42 + 1), (int16_t)(a1 + v51 + 1), (int16_t)(v34 + 1), 177);
            v29 = (int16_t)v42;
            DrawLine_134D2D((int16_t)v51, (int16_t)v42, (int16_t)v48, (int16_t)v53, v44);
            ++v32;
            v51 = v48;
          }
        }
        goto LABEL_72;
      }
      if ( v19 >= v23 )
        break;
      v24 = 1;
    }
    if ( v23 < 0x64 )
    {
      if ( v23 < 0x19 )
        goto LABEL_60;
      if ( v23 <= 0x19 )
      {
        v23 = 50;
      }
      else if ( v23 == 50 )
      {
        v23 = 100;
      }
      else
      {
LABEL_60:
        v23 += 2000;
      }
    }
    else if ( v23 <= 0x64 )
    {
      v23 = 250;
    }
    else if ( v23 < 0x1F4 )
    {
      if ( v23 != 250 )
        goto LABEL_60;
      v23 = 500;
    }
    else if ( v23 <= 0x1F4 )
    {
      v23 = 1000;
    }
    else
    {
      if ( v23 != 1000 )
        goto LABEL_60;
      v23 = 2000;
    }
  }
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 17D638: using guessed type int16_t word_17D638;
// 17D63A: using guessed type int16_t word_17D63A;
// 17D63C: using guessed type int16_t word_17D63C;
// 17D63E: using guessed type int16_t word_17D63E;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1ACFC0: using guessed type int dword_1ACFC0[];


//----- (00107D5B) --------------------------------------------------------
unsigned int sub_107D5B(int a1, int a2, int a3)
{
  int *v6; // eax
  int v7; // edi
  int *v8; // eax
  int v9; // eax
  unsigned int v10; // edi
  unsigned int v11; // edx
  int v12; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  if ( a2 >= a3 )
    return 0;
  v6 = (int *)(a1 + 4 * a2);
  v7 = *v6;
  if ( a2 + 1 < a3 )
    v12 = v6[1];
  else
    v12 = *v6;
  v8 = (int *)(a1 + 4 * a2);
  if ( a2 + 2 < a3 )
    v9 = v8[2];
  else
    v9 = *v8;
  v10 = (v12 + v7 + v9) / 3u;
  v11 = abs32(v12 - v10);
  if ( a3 > a2 + 1 )
    *(_DWORD *)(a1 + 4 * a2 + 4) = v10;
  return v11;
}


//----- (00107DEA) --------------------------------------------------------
void sub_107DEA()
{
  int v0; // edi
  int16_t v1; // si
  int16_t i; // cx
  int16_t v3; // bx
  int16_t v4; // dx
  int16_t v5; // [esp+0h] [ebp-4h]

  v0 = 64;
  v1 = 351;
  if ( word_199934 > 3 )
  {
    v1 = 295;
    v5 = 150;
  }
  if ( word_199934 > 6 )
  {
    v1 = 233;
    v5 = 122;
  }
  for ( i = 0; i < word_199934; ++i )
  {
    v3 = (uint8_t)byte_199BA3[i];
    SetFontStyle_120BB5(4, dword_1ACFC0[(uint8_t)byte_199BA3[i]]);
    v4 = v0;
    v0 += 19;
    Print_1212B3(v1, v4, (uint8_t*)players_197F98 + 3753 * v3 + 21);
    if ( i == 2 || i == 5 )
    {
      v0 = 64;
      v1 += v5;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x107667 je epilog funkce */
}
// 107E83: v5 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 1ACFC0: using guessed type int dword_1ACFC0[];


//----- (00107E95) --------------------------------------------------------
int InfoHistoryGraphPage_107E95(int a1, int a2, int a3)
{
  int v4; // eax
  int v5; // edx
  int16_t *v6; // edi
  int v7; // edx
  _WORD *v8; // ecx
  int16_t *i; // edx
  int16_t v10; // ax
  int v11; // eax
  int v12; // eax
  int16_t *v13; // eax
  char v15[40]; // [esp+0h] [ebp-34h] BYREF
  int16_t v16a[4]; // [esp+28h] [ebp-Ch] BYREF - v16..v19 of the frame, adjacent (the code indexes them)
  int v20; // [esp+30h] [ebp-4h]

  v20 = a2;
  LoadLbxMessage_249F9(aBilltextLbx, 5, v15, 40);
  PrintCentered_1210FD(416, 31, (int)v15);
  sub_109FBA(a1);
  byte_199BA3[0] = currentPlayer_19999C;
  if ( g_orion150 )   /* 1.50 107EE7: call sub_102597 */
    sub_102597(1, 0);
  else
  sub_102633(1, 0);
  v4 = 0;
  do
  {
    LOWORD(a3) = players_197F98[currentPlayer_19999C].infoPanel;
    a3 &= 1 << v4;
    v5 = (int16_t)v4++;
    *(v16a + v5) = a3;
  }
  while ( (int16_t)v4 < 4 );
  if ( !(v16a[0] + v16a[1] + v16a[2] + v16a[3]) )
  {
    v16a[3] = 1;
    v16a[2] = 1;
    v16a[1] = 1;
    v16a[0] = 1;
    sub_1078ED((int)v16a);
  }
  v6 = 0;
  do
  {
    v7 = (uint16_t)v6;
    v8 = (_WORD *)(intptr_t)*(uint32_t *)(a1 + 4 * (uint16_t)v6 + 32);
    v6 = (int16_t *)((char *)v6 + 1);
    AddToggleButtonField_11523B(word_183D9F[v7], 427, (int)&unk_17A28B, v8, (int)v16a + v7 * 2, &unk_17A28B, 40);
  }
  while ( (uint16_t)v6 < 4u );
  AssignAutoFunction_1191CA((int)nullsub_16, 2);
  do
  {
    /* wave 179: the original ends at word_183C63, the next table - here the end of unk_183C41 (2 records) */
    for ( i = (int16_t *)&unk_183C41; (char *)i < (char *)unk_183C41 + sizeof(unk_183C41); i = (int16_t *)((char *)i + 17) )
      sub_109E01(i);
    sub_107DEA();
    v10 = sub_10766E();   /* wave 183: 107FC3 call / cwde / call sub_10794C */
    sub_10794C(v10);
    CopyOffToBack_124DEC();
    sub_109DB5((int)word_183C63, v6);
    do
    {
      MarkTime_12C2A0();
      v12 = GetInput_1171AB(0, (int)i, (int)word_183C63, (int)word_183C63);
      i = (int16_t *)v12;
      if ( word_19994C )
      {
        v13 = 0;
        return nullsub_16(v13, i);
      }
      if ( (int16_t)v12 < (int16_t)v20 )
      {
        if ( !(_WORD)v12 )
        {
          TogglePagesWithAudio_1077D(v12, v12, (int)word_183C63, v6);
          ReleaseTime_12C2C6(2);
        }
      }
      else
      {
        sub_1078ED((int)v16a);
      }
    }
    while ( !(_WORD)i );
  }
  while ( (int16_t)i >= (int16_t)v20 );
  v13 = i;
  return nullsub_16(v13, i);
}
// 108028: using guessed type int nullsub_16(_DWORD, _DWORD);
// 183C63: using guessed type int16_t word_183C63[34];
// 183D9F: using guessed type int16_t word_183D9F[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108029) --------------------------------------------------------
int sub_108029( unsigned int a1, unsigned int a2, unsigned int a3)
{
  char *v4; // eax

  v4 = GetTechNameWithLevel_10F7A1(a3, currentPlayer_19999C);
  return PrintWrappedTextAltEx_103BC4(a1, a2, 197, (int)v4, 0);
}
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108057) --------------------------------------------------------
int InfoTechReviewPage_108057(int a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  byte_183F42 = 1;
  return DrawTechReview_108073(a1 + 48, a2, currentPlayer_19999C);
}
// 183F42: using guessed type char byte_183F42;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108073) --------------------------------------------------------
int DrawTechReview_108073(int a1, int a2, int a3)
{
  int v3; // ebx
  _DWORD *v4; // edx
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  uint16_t v9; // si
  _WORD *v10; // ecx
  int16_t v11; // dx
  int16_t v12; // ax
  int16_t *v13; // edi
  int16_t *i; // edx
  int v15; // ecx
  int v16; // ebx
  int v17; // edx
  _BYTE *v18; // eax
  int16_t v19; // ax
  unsigned int v20; // eax
  int v21; // eax
  int16_t v22; // si
  int v23; // ebx
  _DWORD *v24; // ecx
  int v25; // eax
  int v26; // eax
  int v27 = 0; // eax
  int v29; // [esp-Ch] [ebp-168h]
  int v30; // [esp-4h] [ebp-160h]
  _BYTE v34[256]; // [esp+Ch] [ebp-150h] BYREF
  char v35[40]; // [esp+10Ch] [ebp-50h] BYREF
  char v36[20]; // [esp+134h] [ebp-28h] BYREF
  _DWORD *v37; // [esp+148h] [ebp-14h]
  _DWORD *v38; // [esp+14Ch] [ebp-10h]
  char *v39; // [esp+150h] [ebp-Ch]
  int v40; // [esp+154h] [ebp-8h]
  char v41; // [esp+158h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_158 (word ptr): read as a word */
  v3 = 0;
  do
  {
    dword_1AD1E0 = (int)&v34[64 * (uint16_t)v3];
    qmemcpy(&v34[64 * (uint16_t)v3], &unk_183E15, 0x40u);
    v4 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, (uint16_t)word_183E0D[(uint16_t)v3]);
    v5 = dword_1AD1E0;
    *(_DWORD *)(dword_1AD1E0 + 22) = v4;
    sub_108611(v5, (int16_t)v3, v3);
    v6 = dword_1AD1E0;
    *(_BYTE *)(*(_DWORD *)(dword_1AD1E0 + 22) + 5) = 1;
    ++v3;
    *(_BYTE *)(*(_DWORD *)(v6 + 22) + 6) = 0;
  }
  while ( (uint16_t)v3 < 4u );
  v37 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1404);
  v7 = GetPictureBufferSize_12DAA4(180, 150);
  dword_1AD1F0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v7);
  v8 = GetPictureBufferSize_12DAA4(180, 48);
  dword_1AD1EC = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v8);
  v41 = 0;
  v38 = LbxReloadNext_126B42((int)aAppPicsLbx, 0, mainPool_192ED4);
  v9 = 0;
  AssignAutoFunction_1191CA((int)DrawTechReviewHover_10852A, 2);
  do
  {
    v29 = (int16_t)v9;
    v10 = (_WORD *)(intptr_t)*(uint32_t *)(a1 + 4 * v9 + 16);
    v11 = word_183C33[2 * v9];
    v12 = word_183C31[2 * v9++];
    v40 = AddMultiButtonField_115383(v12, v11, (int)&unk_17A28B, v10, (int)&word_183E55, v29, &unk_17A28B, 40);
  }
  while ( v9 < 4u );
  v39 = AddButtonField_1151B0(410, 65, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 8), asc_17A289, 40);
  v13 = (int16_t *)AddButtonField_1151B0(410, 395, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 12), asc_17A289, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 6, v35, 40);
  PrintCentered_1210FD(416, 31, (int)v35);
  /* wave 179: the original ends at word_183CA7 - here the end of word_183C63 (4 records) */
  for ( i = word_183C63; (char *)i < (char *)word_183C63 + sizeof(word_183C63); i = (int16_t *)((char *)i + 17) )
    sub_109E01(i);
  v15 = 253;
  Fill_128C32(433, 115, 612, 253, 0);
  v16 = (int)v38;
  FlicDraw_12A478(433, 115, (int)v38);
LABEL_9:
  v17 = word_183E55 << 6;
  v18 = &v34[v17];
  LOBYTE(v15) = 0;
  dword_1AD1E0 = (int)&v34[v17];
LABEL_10:
  ServiceAudioTick_FE8BE((int)v18, v17, v16, v13);
  sub_109E01(word_183C63);
  FlicDraw_12A478(410, 65, *(_DWORD *)a1);
  FlicDraw_12A478(410, 395, *(_DWORD *)(a1 + 4));
  sub_10A4A7(dword_1AD1E0);
  CopyOffToBack_124DEC();
  RestoreFieldCount_119400((int16_t)v13);
  word_1AD1FC = GetFieldCount_113E65();
  word_1AD200 = sub_10A188(dword_1AD1E0);   /* wave 183: mov word_1A5200, ax */
  if ( (_BYTE)v15 )
    sub_10A5E3(dword_1AD1E0, word_1AD1FC);
  v17 = (int16_t)v39;
  v16 = (int16_t)v13;
  sub_10A689(dword_1AD1E0, (int16_t)v39, (int16_t)v13);
  v20 = sub_10A659(dword_1AD1E0);
  word_1AD202 = 0;
  byte_1AD206 = 1;
  dword_1AD1E4 = v20;
  sub_109DB5((int16_t)v13, v13);
  while ( 1 )
  {
    MarkTime_12C2A0();
    if ( byte_1AD206 )
    {
      v21 = dword_1AD1E0;
      if ( *(_BYTE *)(dword_1AD1E0 + 21) )
      {
        CreateBlankPicture_12D8F5(180, 150, dword_1AD1F0);
        CreateBlankPicture_12D8F5(180, 48, dword_1AD1EC);
        v22 = *(uint8_t *)(*(uint8_t *)(dword_1AD1E4 + 6) + dword_1AD1E4 + 126);
        v23 = (int)v37;
        GetHelpLbxName_A6547(v36);
        v24 = LbxReloadRecords_126BDD((int)v36, 0, v23, v22, 1u, 1403);
        SetFontStyle_120BB5(2, (int)&unk_183B1E);
        sub_103BE2(2u, 4u, 173, (int)v24 + 103, 0, dword_1AD1F0);
        word_1AD1FE = v22;
        SetFontStyle_120BB5(4, (int)&unk_183B1E);
        v30 = dword_1AD1EC;
        v15 = (int)GetTechNameWithLevel_10F7A1(word_1AD1FE, a3);
        v25 = sub_103BE2(0, 0xCu, 176, v15, 2, v30);
        ServiceAudioTick_FE8BE(v25, 12, 176, v13);
        if ( v41 )
          ReleaseBlock_1113CC(mainPool_192ED4, 12);
        MarkBlock_1112EC(mainPool_192ED4, 12);
        v17 = v22;
        v16 = mainPool_192ED4;
        v41 = 1;
        dword_1AD1E8 = (int)LbxReloadNext_126B42((int)aAppPicsLbx_0, v22, mainPool_192ED4);
        FlicUnpackIfNeeded_12B79D(dword_1AD1E8);
        v21 = ApplyPaletteChanges_131F7B();
      }
    }
    v26 = GetInput_1171AB(v21, v17, v16, v15);
    v15 = v26;
    if ( word_19994C )
      break;
    if ( (int16_t)v26 <= (int16_t)v40 )
    {
      if ( !(_WORD)v26 )
      {
        LOBYTE(v27) = DrawTechReviewHover_10852A();
        TogglePagesWithAudio_1077D(0, v17, v16, v13);
        ReleaseTime_12C2C6(2);
      }
    }
    else if ( (_WORD)v26 == (_WORD)v13
           && (HIWORD(v18) = HIWORD(dword_1AD1E0), LOBYTE(v18) = ScrollListNext_10A527(dword_1AD1E0), (_BYTE)v18)
           || (_WORD)v15 == (_WORD)v39 && (LOBYTE(v18) = ScrollListPrev_10A540(dword_1AD1E0), (_BYTE)v18) )
    {
      LOBYTE(v15) = 1;
      goto LABEL_10;
    }
    if ( (_WORD)v15 && (int16_t)v15 <= (int16_t)v40 )
    {
      if ( (int16_t)v15 >= a2 )
        goto LABEL_9;
      FlicDraw_12A478(434, 264, dword_1AD1F0);
      v17 = 60;
      v16 = dword_1AD1EC;
      FlicDraw_12A478(434, 60, dword_1AD1EC);
      v26 = TogglePages_124ECB();
      break;
    }
  }
  ServiceAudioTick_FE8BE(v26, v17, v16, v13);
  return v15;
}
// 1084DC: conditional instruction was optimized away because cx.2!=0
// 183C31: using guessed type int16_t word_183C31[];
// 183C33: using guessed type int16_t word_183C33[7];
// 183C63: using guessed type int16_t word_183C63[34];
// 183CA7: using guessed type int16_t word_183CA7[34];
// 183E0D: using guessed type int16_t word_183E0D[4];
// 183E55: using guessed type int16_t word_183E55;
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 1AD1E0: using guessed type int dword_1AD1E0;
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1E8: using guessed type int dword_1AD1E8;
// 1AD1EC: using guessed type int dword_1AD1EC;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD1FE: using guessed type int16_t word_1AD1FE;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;


//----- (0010852A) --------------------------------------------------------
char DrawTechReviewHover_10852A()
{
  int16_t v0; // bx
  unsigned int v1; // eax

  v0 = (uint16_t)GetHoverField_114177();
  if ( GetMouseButtons_124075() || byte_1AD206 || v0 < word_1AD1FC || v0 > word_1AD200 || v0 == word_1AD202 )
  {
    if ( *(_BYTE *)(dword_1AD1E0 + 21) )
    {
      FlicDraw_12A478(433, 115, dword_1AD1E8);
      byte_1AD206 = 0;
      FlicDraw_12A478(434, 264, dword_1AD1F0);
      FlicDraw_12A478(434, 60, dword_1AD1EC);
    }
  }
  else
  {
    sub_10A5E3(dword_1AD1E0, v0);
    v1 = sub_10A659(dword_1AD1E0);
    byte_1AD206 = 1;
    dword_1AD1E4 = v1;
    word_1AD202 = v0;
  }
  sub_10A21D(dword_1AD1E0, dword_1AD1E4);
  return sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);
}
// 1AD1E0: using guessed type int dword_1AD1E0;
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1E8: using guessed type int dword_1AD1E8;
// 1AD1EC: using guessed type int dword_1AD1EC;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;


//----- (00108611) --------------------------------------------------------
void sub_108611(int a1, int a2, int a3)
{
  _BYTE *v3; // esi
  uint8_t *v4; // edi
  uint8_t v5; // al
  int v6; // eax
  uint8_t v7; // cl
  int v8; // [esp+0h] [ebp-8h]
  char *v9; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v8 = a1;   /* wave 179: asm 0x108619 push eax = var_8 */
  v3 = (_BYTE *)(intptr_t)*(uint32_t *)(a1 + 22);
  v4 = off_183B0E[(int16_t)a2];   /* wave 179: asm 0x108620 off_17BB0E[edi*4] */
  v3[73] = 0;
  *(_BYTE *)(a1 + 21) = 1;
  v9 = v3 + 7;
  while ( (v4[1] & 8) == 0 )
  {
    if ( (v4[1] & 4) != 0 )
    {
      if ( v3[73] )
      {
        v9 += 158;
        v3 += 158;
        ++*(_BYTE *)(v8 + 21);
      }
      a2 = *v4;
      LoadLbxMessage_249F9(aBilltex2Lbx, a2, v9, 64);
      v5 = *v4;
      v3[72] = 0;
      v3[73] = 0;
      a3 = 0;
      v3[71] = v5;
    }
    else
    {
      a2 = curPlayerPtr_192BD8;
      if ( *(_BYTE *)(curPlayerPtr_192BD8 + *v4 + 279) == 3 )
      {
        v6 = (uint16_t)a3;
        v7 = *v4;
        v3[(uint16_t)a3 + 126] = *v4;
        a2 += v7;
        LOBYTE(a2) = *(_BYTE *)(a2 + 279);
        ++a3;
        v3[v6 + 142] = a2;
        ++v3[73];
      }
    }
    v4 += 2;
  }
  if ( !v3[73] )
    --*(_BYTE *)(v8 + 21);
  sub_10A0A7(v8, (uint16_t)a2, a3);   /* 1086D1 jmp locret_108023 */
}
// 183B0E: using guessed type _UNKNOWN *off_183B0E;
// 192BD8: using guessed type int curPlayerPtr_192BD8;


//----- (001086D6) --------------------------------------------------------
/* wave 179: register arguments - asm 0x1086DC push eax (x), push edx (y),
   push ecx (bitmap), 0x1086EC movzx eax, bx (player). Hex-Rays had turned the
   locals arg_2A/arg_6A/arg_6E of the enter frame into stack arguments a2..a27
   and left x, y and the bitmap uninitialized. */
void sub_1086D6(int a1, int a2, int a3, int a4)
{
  char v27; // dl
  char *v28; // esi
  char *v29; // edi
  char *v30; // esi
  char *v31; // edi
  char *v32; // esi
  char *v33; // edi
  int16_t v34; // dx
  int16_t v35; // ax
  int v36; // ecx
  char *v37; // ebx
  int v38; // [ebp-12h] = ecx
  int16_t v39; // [ebp-Eh] = edx
  int16_t v40; // [ebp-Ah] = eax
  char v42[64]; // [ebp-6h] .. [ebp+3Ah]: sprintf target
  char v43[64]; // [ebp+3Ah] arg_2A
  uint8_t *v44; // [ebp+7Ah] arg_6A
  uint32_t v45; // [ebp+7Eh] arg_6E

  v40 = (int16_t)a1;
  v39 = (int16_t)a2;
  v38 = a4;
  if ( (uint16_t)a3 >= numPlayers_199998 )
LABEL_40:
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x1075A1 je epilog funkce */
  v45 = 0;
  v44 = 3753 * (uint16_t)a3 + (uint8_t*)players_197F98 + 2207;
  while ( 1 )
  {
    v27 = v44[(uint16_t)v45];
    if ( !v27 && (uint16_t)v45 )
      goto LABEL_39;
    strcpy(v43, "^ ");
    if ( (uint16_t)v45 )
    {
      if ( (uint16_t)v45 == 15 )
      {
        if ( v27 >= 0 )
          v28 = (char *)dword_192190[(uint16_t)v45];
        else
          v28 = (char *)dword_19220C;
      }
      else
      {
        v28 = (char *)dword_192190[(uint16_t)v45];
      }
    }
    else
    {
      v28 = (char *)dword_192228[v27];
    }
    v29 = v43 - 1;
    do
      ++v29;
    while ( *v29 );
    strcpy(v29, v28);
    if ( g_orion150 && (uint16_t)v45 && (uint16_t)v45 < 0xAu )   /* 1.50 1087A7: sub_1E1327 - sub_1E8167, jmp loc_108871 */
      sub_1E8167((_BYTE *)v43, (uint16_t)v45, v27);
    if ( !(uint16_t)v45 || (uint16_t)v45 >= 0xAu || g_orion150 )
    {
      v34 = v39;
      v35 = v40;
      v36 = v38;
      v37 = v43;
      goto LABEL_38;
    }
    if ( (uint16_t)v45 >= 2u )
    {
      if ( (uint16_t)v45 <= 2u )
      {
        strcpy(v42, v43);
        if ( v27 >= 0 )
        {
          if ( v27 == 2 )
            v32 = a1_1;
          else
            v32 = a2_1;
        }
        else
        {
          v32 = a05;
        }
LABEL_26:
        v33 = (char *)v42 - 1;   /* vlna 124: cil je sousedni buffer v42, ne &v41 */
        do
          ++v33;
        while ( *v33 );
        strcpy(v33, v32);
        goto LABEL_36;
      }
      if ( (uint16_t)v45 == 5 )
      {
        strcpy(v42, v43);
        if ( v27 >= 0 )
          v30 = asc_17A2DA;
        else
          v30 = asc_17A2D8;
        v31 = (char *)v42 - 1;   /* vlna 124: cil je sousedni buffer v42, ne &v41 */
        do
          ++v31;
        while ( *v31 );
        strcpy(v31, v30);
        if ( v27 == 2 )
          v32 = a1Bc;
        else
          v32 = a05Bc;
        goto LABEL_26;
      }
    }
    sprintf(v42, "%s%+i", v43, v27);
LABEL_36:
    v34 = v39;
    v35 = v40;
    v36 = v38;
    v37 = v42;
LABEL_38:
    PrintToBitmap_122A6E(v35, v34, (int)v37, v36);
    v39 += fontLineSpacing_1B3EA2;
LABEL_39:
    ++v45;
    if ( (uint16_t)v45 >= 0x1Fu )
      goto LABEL_40;
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192190: using guessed type int dword_192190[31];
// 19220C: using guessed type int dword_19220C;
// 192228: using guessed type int dword_192228[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1B3EA2: using guessed type int16_t fontLineSpacing_1B3EA2;


//----- (001088A0) --------------------------------------------------------
char sub_1088A0_131( int a1, int a2, unsigned int a3)
{
  int v4; // ecx
  int16_t v5; // di
  uint16_t v6; // bx
  unsigned int v7 = 0; // eax
  int v8 = 0; // edx
  int v9; // eax
  int16_t v10; // dx
  int v12; // [esp+0h] [ebp-10h]
  int16_t v13; // [esp+4h] [ebp-Ch]
  int v14; // [esp+8h] [ebp-8h]
  int16_t v15; // [esp+Ch] [ebp-4h]

  v4 = a2;
  v12 = (uint8_t*)players_197F98 + 3753 * a3 + 2207;
  v5 = 443;
  v15 = a1 + 175;
  v13 = 442;
  v6 = 0;
  v14 = a2 + 9;
  do
  {
    LOBYTE(v7) = *(_BYTE *)(v12 + v6);
    if ( (_BYTE)v7 || !v6 )
    {
      if ( v6 )
      {
        if ( v6 == 15 )
        {
          if ( (v7 & 0x80u) == 0 )
            word_1ACFEC[5 * word_1AD1FA] = 457;
          else
            word_1ACFEC[5 * word_1AD1FA] = 458;
          goto LABEL_14;
        }
        if ( v6 >= 0xFu )
        {
          word_1ACFEC[5 * word_1AD1FA] = v5;
          goto LABEL_14;
        }
        v9 = 5 * word_1AD1FA;
        LOWORD(v8) = v13;
      }
      else
      {
        v8 = (char)v7 / 2 + 474;
        v9 = 5 * word_1AD1FA;
      }
      word_1ACFEC[v9] = v8;
LABEL_14:
      v7 = 10 * word_1AD1FA;
      word_1ACFEE[v7 / 2] = a1;
      word_1ACFF0[v7 / 2] = v4;
      ++word_1AD1FA;
      word_1ACFF2[v7 / 2] = v15;
      v10 = v14;
      v4 += Hook150_CodeByte(0x1089A6, 13);
      v14 += Hook150_CodeByte(0x1089AA, 13);
      word_1ACFF4[v7 / 2] = v10;
    }
    ++v13;
    ++v6;
    ++v5;
  }
  while ( v6 < 0x1Fu );
  return v7;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 1ACFEC: using guessed type int16_t word_1ACFEC[];
// 1ACFEE: using guessed type int16_t word_1ACFEE[];
// 1ACFF0: using guessed type int16_t word_1ACFF0[];
// 1ACFF2: using guessed type int16_t word_1ACFF2[];
// 1ACFF4: using guessed type int16_t word_1ACFF4[];
// 1AD1FA: using guessed type int16_t word_1AD1FA;


//----- (001089C6) --------------------------------------------------------
/* wave 179: two register arguments - asm 0x1089CE push eax (var_108 = v25),
   0x1089CF push edx (var_10C = v24). */
int InfoRaceStatisticsPage_1089C6(int a1, int a2)
{
  int v0; // eax
  _DWORD *v1; // ecx
  int v2; // eax
  int v3; // ecx
  _DWORD *v4; // eax
  uint16_t v5; // bx
  int v6; // ecx
  uint16_t v7; // bx
  int v8; // ecx
  int v9; // eax
  int16_t *v10; // ecx
  int16_t *v11; // edi
  int v12; // edi
  int v13; // esi
  int v14; // ecx
  int v15; // ebx
  int v16; // ebx
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // edx
  int v21; // eax
  int v22; // eax
  int v24; // [esp+0h] [ebp-8Ah]
  int v25; // [esp+4h] [ebp-86h]
  int v26[8]; // [esp+8h] [ebp-82h] BYREF
  int64_t v27; // [esp+28h] [ebp-62h]
  int v28[10]; // [esp+30h] [ebp-5Ah] BYREF
  int v29[4]; // [esp+58h] [ebp-32h] BYREF
  hr_int128_t v30; // [esp+68h] [ebp-22h]
  char v31[40]; // [esp+80h] [ebp-Ah] BYREF
  char v32[64]; // [esp+A8h] [ebp+1Eh] BYREF
  _DWORD *v33; // [esp+E8h] [ebp+5Eh]
  int v34; // [esp+ECh] [ebp+62h]
  int16_t *v35; // [esp+F0h] [ebp+66h]
  int v36; // [esp+F4h] [ebp+6Ah]
  int v37; // [esp+F8h] [ebp+6Eh]
  int v38; // [esp+FCh] [ebp+72h]
  int v39; // [esp+100h] [ebp+76h]
  int v40; // [esp+104h] [ebp+7Ah]
  int v41; // [esp+108h] [ebp+7Eh]

  a2 = (int16_t)a2;   /* edx spilled to var_10C (word ptr): read as a word */
  v25 = a1;
  v24 = a2;
  LoadLbxMessage_249F9(aBilltextLbx, 14, (char *)v26, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 15, (char *)v29, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 16, (char *)v28, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 7, v31, 40);
  PrintCentered_1210FD(416, 31, (int)v31);
  sub_109FBA(v25);
  byte_199BA3[0] = currentPlayer_19999C;
  sub_102597(1, 1);
  v0 = GetPictureBufferSize_12DAA4(183, 20);
  v1 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v0);
  v33 = v1;
  CreateBlankPicture_12D8F5(183, 20, (int)v1);
  SetFontStyleOutline_120D79(2, (int)&unk_183B2E);
  v40 = 0;
  PrintToBitmapCentered_1229C5(91, 2, (int)v26, (int)v1);
  do
  {
    v2 = GetPictureBufferSize_12DAA4(183, 164);
    v3 = (uint16_t)v40;
    v4 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v2);
    v37 = 4 * v3;
    *(_DWORD *)&v32[v37 + 32] = v4;
    CreateBlankPicture_12D8F5(183, 164, (int)v4);
    if ( v3 >= word_199934 )
    {
      v8 = v37;
      SetFontStyle_120BB5(4, (int)&unk_183B1E);
      PrintToBitmapCentered_1229C5(91, 0, (int)v29, *(_DWORD *)&v32[v8 + 32]);
    }
    else
    {
      v5 = (uint8_t)byte_199BA3[v3];
      SetFontStyle_120BB5(4, dword_1ACFC0[(uint8_t)byte_199BA3[v3]]);
      v36 = v5;
      v6 = v37;
      strcpy(v32, (char *)(3753 * v5 + (uint8_t*)players_197F98 + 21));
      strupr(v32);
      PrintToBitmapCentered_1229C5(91, 0, (int)v32, *(_DWORD *)&v32[v6 + 32]);
      v7 = v36;
      SetFontStyle_120BB5(Hook150_1E1345((uint16_t)v36), dword_1ACFC0[v36]);   /* 1.50 108B8B */
      sub_1086D6(0, 22, v7, *(_DWORD *)&v32[v6 + 32]);   /* wave 179: asm 0x108B90 */
    }
    ++v40;
  }
  while ( (uint16_t)v40 < 8u );
  if ( word_199934 > 4 )
    AddButtonField_1151B0(385, 427, (int)&unk_17A28B, ((_WORD *)(uintptr_t)*(uint32_t *)(v25 + 80)), &unk_17A28B, 40);
  AssignAutoFunction_1191CA((int)nullsub_17, 2);
  v9 = (int)&unk_183CEB;
  /* wave 179: the original ends at unk_183CEB - here the end of word_183CA7 (4 records) */
  v35 = (int16_t *)((char *)word_183CA7 + sizeof(word_183CA7));
  do
  {
    word_1AD1FA = 0;
    v10 = word_183CA7;
    v11 = v35;
    while ( v10 < v11 )
    {
      v9 = sub_109E01(v10);
      v10 = (int16_t *)((char *)v10 + 17);
    }
    if ( byte_1AD209 == 1 )
      v12 = 0;
    else
      v12 = 4;
    v41 = 0;
    do
    {
      v13 = (uint16_t)v41;
      LOWORD(v9) = word_183E57[v13];
      v39 = v9;
      LOWORD(v9) = word_183E5F[v13];
      v38 = v9;
      DrawLine_134D2D(
        (int16_t)(v39 + 10),
        (int16_t)(v9 + 17),
        (int16_t)(v39 + 173),
        (int16_t)(v9 + 17),
        (uint8_t)byte_183B24);
      v14 = (uint16_t)v12;
      v15 = *(_DWORD *)&v32[4 * (uint16_t)v12 + 32];
      v34 = (int16_t)v39;
      FlicDraw_12A478(v39, v38, v15);
      v16 = (uint8_t)byte_199BA3[(uint16_t)v12];
      v36 = 3753 * v16;
      if ( players_197F98[v16].eliminated )
      {
        v16 = (int)v33;
        v9 = FlicDraw_12A478(v34, v38 + 11, (int)v33);
      }
      else
      {
        v9 = word_199934;
        if ( (uint16_t)v12 < word_199934 )
          sub_1088A0(word_183E57[v13], (int16_t)(word_183E5F[v13] + 22), v16);
      }
      ++v41;
      ++v12;
    }
    while ( (uint16_t)v41 < 4u );
    v17 = 5 * word_1AD1FA;
    word_1ACFEC[v17] = 242;
    word_1ACFEE[v17] = 0;
    word_1ACFF0[v17] = 40;
    word_1ACFF2[v17] = 205;
    ++word_1AD1FA;
    word_1ACFF4[v17] = 197;
    v18 = 5 * word_1AD1FA;
    word_1ACFEC[v18] = 243;
    word_1ACFEE[v18] = 0;
    word_1ACFF0[v18] = 198;
    word_1ACFF2[v18] = 205;
    ++word_1AD1FA;
    word_1ACFF4[v18] = 479;
    v19 = 5 * word_1AD1FA;
    word_1ACFEC[v19] = 248;
    word_1ACFEE[v19] = 206;
    word_1ACFF0[v19] = 0;
    word_1ACFF2[v19] = 639;
    ++word_1AD1FA;
    word_1ACFF4[v19] = 479;
    DeactivateHelpList_1196F7();
    v20 = word_1AD1FA;
    SetHelpList_1196B8((int)word_1ACFEC, word_1AD1FA);
    CopyOffToBack_124DEC();
    sub_109DB5(v16, (int16_t *)v12);
    do
    {
      v9 = GetInput_1171AB(v9, v20, v16, v14);
      v20 = v9;
      if ( word_19994C )
      {
        v21 = 0;
        return nullsub_17(v21, v20);
      }
      if ( (int16_t)v9 < (int16_t)v24 )
      {
        if ( !(_WORD)v9 )
        {
          MarkTime_12C2A0();
          TogglePagesWithAudio_1077D(0, v20, v16, (int16_t *)v12);
          v9 = ReleaseTime_12C2C6(2);
        }
      }
      else
      {
        LOBYTE(v9) = byte_1AD209 == 0;
        byte_1AD209 = byte_1AD209 == 0;
      }
    }
    while ( !(_WORD)v20 );
  }
  while ( (int16_t)v20 >= (int16_t)v24 );
  v21 = v20;
  return nullsub_17(v21, v20);
}
// 108E62: using guessed type int nullsub_17(_DWORD, _DWORD);
// 13EE59: using guessed type int strupr(_DWORD);
// 183B24: using guessed type char byte_183B24;
// 183CA7: using guessed type int16_t word_183CA7[34];
// 183E57: using guessed type int16_t word_183E57[];
// 183E5F: using guessed type int16_t word_183E5F[];
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199934: using guessed type int16_t word_199934;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 1ACFC0: using guessed type int dword_1ACFC0[];
// 1ACFEC: using guessed type int16_t word_1ACFEC[];
// 1ACFEE: using guessed type int16_t word_1ACFEE[];
// 1ACFF0: using guessed type int16_t word_1ACFF0[];
// 1ACFF2: using guessed type int16_t word_1ACFF2[];
// 1ACFF4: using guessed type int16_t word_1ACFF4[];
// 1AD1FA: using guessed type int16_t word_1AD1FA;
// 1AD209: using guessed type char byte_1AD209;


//----- (00108E63) --------------------------------------------------------
int sub_108E63(int result, int a2, unsigned int a3)
{
  int16_t v3; // cx
  int64_t v4[32]; // [esp+0h] [ebp-100h] BYREF

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = result;
  if ( a3 <= 0xFAu )
  {
    SetFontLineSpacing_120E24(10);
    sub_EEC98(((int64_t)(uint32_t)(uintptr_t)&byte_1AA414[18 * (uint8_t)a3] << 32) | (uint32_t)(uintptr_t)v4);   /* wave 183: 108E85 eax = buffer, edx = report bl */
    Print_1212B3(v3, a2, (int)asc_17A2F9);
    return PrintWrappedTextAltEx_103BC4(v3 + 13, a2, 345, (int)v4, 0);
  }
  return result;
}


//----- (00108EC3) --------------------------------------------------------
int sub_108EC3(int result, int a2, int a3, int a4)
{
  int v4; // esi
  _BYTE *v5; // ebx
  int v6 = 0; // eax
  uint16_t v7; // cx
  int16_t v8; // ax
  int v9; // edx
  int v10; // eax
  int v11; // edi
  int64_t v12[32]; // [esp+0h] [ebp-10Ch] BYREF
  int v13; // [esp+100h] [ebp-Ch]
  int v14; // [esp+104h] [ebp-8h]
  int v15; // [esp+108h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = result;
  v14 = a3;
  v13 = a4;
  if ( (_WORD)a2 )
  {
    v5 = ((_BYTE *)(uintptr_t)*(uint32_t *)(result + 22));
    *(_BYTE *)(result + 21) = a2;
    LOWORD(v6) = sub_EEBF8(currentPlayer_19999C);
    v7 = v6;
    v15 = a2 + v6;
    SetFontStyle_120BB5((uint16_t)v14, (int)&unk_183B1E);
    SetFontLineSpacing_120E24((int16_t)v13);
    do
    {
      v5[7] = 0;
      v5[72] = 0;
      v5[71] = v7;
      v5[126] = v7;
      sub_EEC98(((int64_t)(uint32_t)(uintptr_t)&byte_1AA414[18 * v7] << 32) | (uint32_t)(uintptr_t)v12);   /* wave 183: 108F18 edx = report cx */
      v8 = MeasureTextHeightAlt_103CAF(*(_WORD *)(v4 + 4), (int)v12);
      v9 = v8 % (int)(uint16_t)v13;
      v5[73] = v8 / (int)(uint16_t)v13;
      v10 = 0;
      do
      {
        v11 = (int16_t)v10++;
        v5[v11 + 142] = 0;
        v5[(int16_t)v10 + 126] = -1;
        LOWORD(v9) = (uint8_t)v5[73];
      }
      while ( (int16_t)v10 < (int16_t)v9 );
      ++v7;
      v5 += 158;
    }
    while ( v7 < (uint16_t)v15 );
    return sub_10A0A7(v4, v9, (int)v5);
  }
  return result;
}
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (00108F81) --------------------------------------------------------
int sub_108F81(int a1, int a2)
{
  int v2; // eax

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = sub_108EC3(a1, a2, 4, 10);
  return nullsub_18(v2);
}
// 108F97: using guessed type int nullsub_18(_DWORD);


//----- (00108F98) --------------------------------------------------------
/* wave 178: returns the clicked id (tail loc_108E55 `mov eax, edx`), 0 on
   the quit flag (0x10915D `xor eax, eax`). */
int16_t InfoTurnSummaryPage_108F98(int a1, int a2)
{
  int16_t *v3; // eax
  int16_t *v4; // edi
  char *v5; // ebx
  int v6; // edx
  int v7; // eax
  int v8; // eax
  int v9; // ebx
  int16_t v10; // ax
  int16_t v11; // dx
  int v12; // edx
  void *v13; // eax
  int v14; // eax
  char v15[0x3DB8]; // [esp+0h] [ebp-3DD6h] BYREF - wave 183: list item buffer (was 1 byte -> stack overrun)
  char v16[64]; // [esp+3DB8h] [ebp-1Eh] BYREF
  char v17[40]; // [esp+3DF8h] [ebp+22h] BYREF
  char v18[40]; // [esp+3E20h] [ebp+4Ah] BYREF
  int16_t *v19; // [esp+3E48h] [ebp+72h]
  char *v20; // [esp+3E4Ch] [ebp+76h]
  int v21; // [esp+3E50h] [ebp+7Ah]
  char *v22; // [esp+3E54h] [ebp+7Eh]

  v21 = a2;
  LoadLbxMessage_249F9(aBilltextLbx, 16, v17, 40);
  LoadLbxMessage_249F9(aBilltextLbx, 8, v18, 40);
  PrintCentered_1210FD(416, 31, (int)v18);
  LoadLbxMessage_249F9(aBilltextLbx, 26, v16, 60);
  DecodeMsgPlain_24E54(v16, 60);
  LOWORD(v3) = sub_EEC02(currentPlayer_19999C);
  v4 = v3;
  v19 = v3;
  if ( (int16_t)v3 > 0 )
  {
    v20 = AddButtonField_1151B0(592, 84, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 56), asc_17A289, 40);
    v22 = AddButtonField_1151B0(592, 395, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(a1 + 60), asc_17A289, 40);
    dword_183EB9 = (int)(intptr_t)v15;
    sub_108EC3((int)&unk_183EA3, (int16_t)v4, 4, 10);
    dword_1ACFE8 = sub_10A5A3((int)&unk_183EA3, byte_1AD208);
  }
LABEL_3:
  sub_109E01(word_183CEB);
  SetFontStyle_120BB5(4, (int)&unk_183B1E);
  PrintCentered_1210FD(414, 66, (int)v16);
  DrawLine_134D2D(238, 81, 580, 81, 184);
  FlicDraw_12A478(592, 84, *(_DWORD *)(a1 + 48));
  FlicDraw_12A478(592, 395, *(_DWORD *)(a1 + 52));
  if ( (_WORD)v19 )
  {
    v9 = (int16_t)v22;
    RestoreFieldCount_119400((int16_t)v22);
    word_1AD1FC = GetFieldCount_113E65();
    word_1AD200 = sub_10A188((int)&unk_183EA3);   /* wave 183: mov word_1A5200, ax */
    v11 = (int16_t)v20;
    sub_10A4A7((int)&unk_183EA3);
    sub_10A689((int)&unk_183EA3, v11, v9);
    v12 = 2;
    AssignAutoFunction_1191CA((int)sub_1092BD, 2);
    CopyOffToBack_124DEC();
    sub_109DB5(v9, v4);
    while ( 1 )
    {
      v13 = (void *)GetInput_1171AB(0, v12, v9, 81);
      v12 = (int)v13;
      if ( word_19994C )
        break;
      if ( (int16_t)v13 < word_1AD1FC || (int16_t)v13 > word_1AD200 )
      {
        if ( (int16_t)v13 < (int16_t)v21 || (int16_t)v19 <= 0 )
        {
          if ( !(_WORD)v13 )
          {
            MarkTime_12C2A0();
            sub_1092BD();
            TogglePagesWithAudio_1077D(0, v12, v9, v4);
            v13 = (void *)ReleaseTime_12C2C6(2);
          }
        }
        else
        {
          if ( (_WORD)v13 == (_WORD)v22 )
          {
            v13 = &unk_183EA3;
            LOBYTE(v13) = ScrollListNext_10A527((int)&unk_183EA3);
            if ( (_BYTE)v13 )
              goto LABEL_3;
          }
          if ( (_WORD)v12 == (_WORD)v20 )
          {
            LOBYTE(v13) = ScrollListPrev_10A540((int)&unk_183EA3);
            if ( (_BYTE)v13 )
              goto LABEL_3;
          }
        }
      }
      else
      {
        v9 = dword_1ACFE8;
        LOBYTE(v13) = sub_EF6F0(&byte_1AA414[18 * *(uint8_t *)(dword_1ACFE8 + 71)]);
        if ( (_BYTE)v13 )
        {
          v9 = dword_1ACFE8;
          currentScreen_199A08 = 1;
          returnScreen_199A10 = 9;
          LOBYTE(v13) = *(_BYTE *)(dword_1ACFE8 + 71);
          LOWORD(v12) = word_1AD204;
          byte_1AD208 = (char)v13;
        }
      }
      if ( (_WORD)v12 && (int16_t)v12 < (int16_t)v21 )
        return (int16_t)v12;   /* wave 178: asm 0x1092B8 -> loc_108E55 */
    }
  }
  else
  {
    v5 = v17;
    SetFontStyle_120BB5(4, (int)&unk_183B1E);
    PrintCentered_1210FD(414, 216, (int)v17);
    v6 = 2;
    AssignAutoFunction_1191CA((int)nullsub_18, 2);
    CopyOffToBack_124DEC();
    sub_109DB5((int)v17, v4);
    while ( 1 )
    {
      v5 = (char *)GetInput_1171AB(0, v6, (int)v5, 81);
      v6 = (int)v5;
      if ( word_19994C )
        break;
      MarkTime_12C2A0();
      TogglePagesWithAudio_1077D(0, (int)v5, (int)v5, v4);
      v7 = ReleaseTime_12C2C6(2);
      if ( (_WORD)v5 )
        return (int16_t)(intptr_t)v5;   /* wave 178: asm 0x10917D -> loc_108E55 */
    }
  }
  return 0;   /* wave 178: asm 0x10915D `xor eax, eax` */
}
// 24E54: using guessed type int DecodeMsgPlain_24E54(_DWORD, _DWORD);
// 108F97: using guessed type int nullsub_18();
// 183CEB: using guessed type int16_t word_183CEB[8];
// 183EB9: using guessed type int dword_183EB9;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 1AA414: using guessed type _BYTE byte_1AA414[1800];
// 1ACFE8: using guessed type int dword_1ACFE8;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD204: using guessed type int16_t word_1AD204;
// 1AD208: using guessed type char byte_1AD208;


//----- (001092BD) --------------------------------------------------------
void sub_1092BD()
{
  int16_t v0; // ax

  off_183ECF = (uint32_t)(uintptr_t)&unk_183B26;   /* wave 179: 32-bit pointer slot */
  v0 = (uint16_t)GetHoverField_114177();
  if ( v0 >= word_1AD1FC && v0 <= word_1AD200 )
    sub_10A5E3((int)&unk_183EA3, v0);
  dword_1ACFE8 = sub_10A659((int)&unk_183EA3);
  sub_10A3AD((int)&unk_183EA3, dword_1ACFE8);
  off_183ECF = (uint32_t)(uintptr_t)&unk_183B1E;   /* wave 179: 32-bit pointer slot */
  sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);   /* wave 184: 10932C jmp 108608 */
}
// 183ECF: using guessed type _UNKNOWN *off_183ECF;
// 1ACFE8: using guessed type int dword_1ACFE8;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;


//----- (00109331) --------------------------------------------------------
/* PORT (vlna 123): asm `mov esi, eax / mov edi, edx` - funkce ma DVA registrove
   argumenty a oba predava dal (`movsx edx, di / mov eax, esi`). IDA druhy
   zahodila. */
/* wave 178: returns what the selected sub-page returns (tail locret_108023);
   byte_1AD207 > 2 goes to loc_107FEE `xor eax, eax`. */
int16_t InfoReferencePage_109331(int a1, int a2)
{
  char v2[40]; // [esp+0h] [ebp-28h] BYREF

  LoadLbxMessage_249F9(aBilltextLbx, 9, v2, 40);
  PrintCentered_1210FD(416, 31, (int)v2);
  SetFontStyle_120BB5(4, (int)&unk_183B1E);
  if ( byte_1AD207 )
  {
    if ( (uint8_t)byte_1AD207 <= 1u )
    {
      sub_1039B9();
      return ReferenceCategoryPage_10988E(a1);
    }
    if ( byte_1AD207 != 2 )
      return 0;   /* asm 0x109384 -> loc_107FEE */
    sub_1039C8();
    return ReferenceHowToPage_109762(a1);
  }
  sub_103990();
  return ReferenceCategoriesPage_1093CD(a1, (int16_t)a2);
}
// 1AD207: using guessed type char byte_1AD207;


//----- (001093CD) --------------------------------------------------------
/* PORT (vlna 123): `enter 6C4h, 0` + `push edx` - var_6C8 (= v20) je SPILLNUTY
   druhy registrovy argument. IDA ho zahodila (`variable 'v20' is possibly
   undefined`) a vstupni smycka pak porovnavala `v16 >= v20` proti smetim:
   misto ukonceni si vybrala nahodnou polozku a `dword_192C08[word_1AD1F8]`
   ukazovalo na nulu -> pad ve `strcpy`. */
/* wave 178: returns the clicked id (loc_108E55) or 0 (loc_10964D). */
int16_t ReferenceCategoriesPage_1093CD(int a1, int a2)
{
  int16_t *v0; // edx
  int v1; // ecx
  int v2; // ebx
  int v3; // eax
  int16_t v4; // ax
  uint16_t v5; // si
  int v6; // edi
  _OWORD *v7; // ebx
  int64_t v8; // rax
  int16_t *v9; // edi
  uint16_t v10; // si
  char *v11; // eax
  _OWORD *v12; // ebx
  int64_t v13; // rax
  void *v14; // edx
  int v15; // eax
  int v16; // eax
  int16_t v17; // ax
  int v18; // eax
  char *v19; // [esp-4h] [ebp-64Ah]
  int16_t v20; // [esp+0h] [ebp-646h]
  _OWORD v21[48]; // [esp+4h] [ebp-642h] BYREF
  _OWORD v22[52]; // [esp+304h] [ebp-342h] BYREF
  char v23[76]; // [esp+644h] [ebp-2h] BYREF
  char v24[20]; // [esp+690h] [ebp+4Ah] BYREF
  _DWORD *v25; // [esp+6A4h] [ebp+5Eh]
  int v26; // [esp+6A8h] [ebp+62h]
  int v27; // [esp+6ACh] [ebp+66h]
  int v28; // [esp+6B0h] [ebp+6Ah]
  int v29; // [esp+6B4h] [ebp+6Eh]
  int v30; // [esp+6B8h] [ebp+72h]
  int v31; // [esp+6BCh] [ebp+76h]
  int v32; // [esp+6C0h] [ebp+7Ah]
  int v33; // [esp+6C4h] [ebp+7Eh]

  a2 = (int16_t)a2;   /* edx spilled to var_6C8 (word ptr): read as a word */
  v20 = a2;   /* wave 181: v20 saved by the prologue (push edx) */
  v20 = (int16_t)a2;
  (void)a1;   /* eax se v teto funkci nepouziva (v asm se nespilluje) */
  v0 = (int16_t *)unk_183CFC;
  dword_1ACFE0 = (int)v22;
  dword_1ACFE4 = (int)v21;
  /* PORT (vlna 123): v originale je hranice smycky ADRESA nasledujiciho
     symbolu (`v0 < word_183D40`), coz v C neplati - pole jsou samostatne
     objekty. Pocitame proto pres velikost tabulky: 68 B = ctyri zaznamy. */
  while ( (char *)v0 < unk_183CFC + sizeof(unk_183CFC) )
  {
    sub_109E01(v0);
    v0 = (int16_t *)((char *)v0 + 17);
  }
  LoadLbxMessage_249F9(aBilltextLbx, 10, v23, 40);
  v1 = 40;
  Print_1212B3(224, 67, (int)v23);
  LoadLbxMessage_249F9(aBilltextLbx, 11, v23, 40);
  v2 = (int)v23;
  Print_1212B3(424, 67, (int)v23);
  if ( language_199CAE == 1 || language_199CAE == 2 )
    v3 = 3;
  else
    v3 = 4;
  SetFontStyle_120BB5(v3, (int)&unk_183B1E);
  v4 = GetFieldCount_113E65();
  v31 = 100;
  v27 = 0;
  v5 = 1;
  v33 = 98;
  v6 = 118;
  word_1AD1F6 = v4;
  do
  {
    if ( *(_BYTE *)dword_192C08[v5] > 0x39u )
    {
      v19 = (char *)dword_192C08[v5];
      v26 = (uint16_t)v27;
      v7 = &v22[3 * (uint16_t)v27];
      v1 = (int16_t)v6;
      /* PORT (vlna 123): asm `movsx edx, word ptr [ebp+82h+var_C]` je JESTE PRED
         `call sprintf_`, tedy y se bere z var_C (=v31) pred jeho zvysenim.
         IDA to spojila do int64 navratu sprintf a nechala `SWORD2(v8)` - text
         se pak kreslil na nesmyslne y a seznam v zelenem panelu na INFO byl
         prazdny. */
      int16_t y31 = (int16_t)v31;
      v8 = sprintf(v7, "^ %s", v19);
      v31 += 20;
      Print_1212B3(221, y31, (int)v7);
      v2 = 411;
      v6 += 20;
      AddHiddenField_11438B(221, v33, 411, v1, &unk_17A28B, 0);
      ++v27;
      v33 += 20;
      *(_WORD *)&v23[2 * v26 + 40] = v5;
    }
    ++v5;
  }
  while ( v5 < 0x11u );
  v30 = 100;
  v29 = 98;
  v28 = 118;
  v9 = 0;
  v25 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 84);
  word_1AD1F4 = GetFieldCount_113E65();
  GetHelpLbxName_A6547(v24);
  v10 = 0;
  v32 = sub_127233((int)v24, 15, v2, v1);
  while ( v10 < (uint16_t)v32 )
  {
    v11 = (char *)LbxReloadRecords_126BDD((int)v24, 15, (int)v25, (int16_t)v10++, 1u, 84);
    *((_DWORD *)&v22[48] + (uint16_t)v9) = *((_DWORD *)v11 + 20);
    /* vlna 123: totez v druhem sloupci - `movsx edx, word ptr [var_10]` je pred
       `add [var_10], 14h`, takze y je hodnota v30 PRED zvysenim. */
    int16_t y30 = (int16_t)v30;
    v30 += 20;
    v12 = &v21[3 * (uint16_t)v9];
    v9 = (int16_t *)((char *)v9 + 1);
    v1 = (int16_t)v28;
    v13 = sprintf(v12, "^ %s", v11);
    v28 += 20;
    Print_1212B3(421, y30, (int)v12);
    WORD2(v13) = v29;
    v2 = 611;
    v29 += 20;
    AddHiddenField_11438B(421, SWORD2(v13), 611, v1, &unk_17A28B, 0);
  }
  CopyOffToBack_124DEC();
  AssignAutoFunction_1191CA((int)DrawReferenceCategoriesHover_1096D9, 2);
  sub_109DB5(v2, v9);
  if ( language_199CAE == 1 || language_199CAE == 2 )
  {
    v14 = &unk_183B26;
    v15 = 3;
  }
  else
  {
    v14 = &unk_183B26;
    v15 = 4;
  }
  v16 = SetFontStyle_120BB5(v15, (int)&unk_183B26);
  while ( 1 )
  {
    v16 = GetInput_1171AB(v16, (int)v14, v2, v1);
    v14 = (void *)v16;
    if ( word_19994C )
      goto LABEL_31;
    if ( (int16_t)v16 >= v20 )
      break;
    if ( !(_WORD)v16 )
    {
      MarkTime_12C2A0();
      DrawReferenceCategoriesHover_1096D9();
      TogglePagesWithAudio_1077D(0, (int)v14, v2, v9);
      v16 = ReleaseTime_12C2C6(2);
    }
    if ( (_WORD)v14 && (int16_t)v14 < v20 )
      return (int16_t)(intptr_t)v14;   /* wave 178: asm 0x1096D4 -> loc_108E55 */
  }
  if ( (int16_t)v16 < word_1AD1F4 )
  {
    v17 = *(_WORD *)&v23[2 * ((int16_t)v16 - word_1AD1F6) + 40];
    byte_1AD207 = 1;
  }
  else
  {
    v17 = *((_WORD *)&v22[48] + 2 * ((int16_t)v16 - word_1AD1F4));
    byte_1AD207 = 2;
  }
  word_1AD1F8 = v17;
LABEL_31:
  return 0;   /* wave 178: asm 0x10969E -> loc_10964D `xor eax, eax` */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 183D40: using guessed type int16_t word_183D40[17];
// 192C08: using guessed type int dword_192C08[];
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199CAE: using guessed type char language_199CAE;
// 1ACFE0: using guessed type int dword_1ACFE0;
// 1ACFE4: using guessed type int dword_1ACFE4;
// 1AD1F4: using guessed type int16_t word_1AD1F4;
// 1AD1F6: using guessed type int16_t word_1AD1F6;
// 1AD1F8: using guessed type int16_t word_1AD1F8;
// 1AD207: using guessed type char byte_1AD207;


//----- (001096D9) --------------------------------------------------------
void DrawReferenceCategoriesHover_1096D9()
{
  int16_t v0; // ax
  int16_t v1; // ax
  int v2; // ebx
  int16_t v3; // dx
  int16_t v4; // ax
  int16_t v5; // ax

  v0 = (uint16_t)GetHoverField_114177();
  if ( v0 < word_1AD1F4 )
  {
    if ( v0 < word_1AD1F6 )
      goto LABEL_6;
    v5 = v0 - word_1AD1F6;
    v2 = 48 * v5 + dword_1ACFE0;
    v3 = 20 * v5 + 100;
    v4 = 221;
  }
  else
  {
    v1 = v0 - word_1AD1F4;
    v2 = 48 * v1 + dword_1ACFE4;
    v3 = 20 * v1 + 100;
    v4 = 421;
  }
  Print_1212B3(v4, v3, v2);
LABEL_6:
  sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);   /* wave 184: 10975D jmp 108608 */
}
// 1ACFE0: using guessed type int dword_1ACFE0;
// 1ACFE4: using guessed type int dword_1ACFE4;
// 1AD1F4: using guessed type int16_t word_1AD1F4;
// 1AD1F6: using guessed type int16_t word_1AD1F6;


//----- (00109762) --------------------------------------------------------
/* wave 178: returns the clicked id (tail loc_108021 `mov eax, edx`). */
int16_t ReferenceHowToPage_109762(int a1)
{
  int16_t *v1; // edx
  char *v2; // esi
  char *v3; // edi
  _WORD *v4; // ecx
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // [esp+0h] [ebp-6Ch] BYREF
  int16_t v9[40]; // [esp+4h] [ebp-68h] BYREF
  char v10[20]; // [esp+54h] [ebp-18h] BYREF
  char *v11; // [esp+68h] [ebp-4h]

  v8 = a1;
  v1 = word_183D40;
  GetHelpLbxName_A6547(v10);
  /* vlna 123: totez - `word_183D40` ma 34 B, tedy dva zaznamy po 17 B. */
  while ( (char *)v1 < (char *)word_183D40 + sizeof(word_183D40) )
  {
    sub_109E01(v1);
    v1 = (int16_t *)((char *)v1 + 17);
  }
  v2 = (char *)LbxReloadNextRecords_126C37((int)v10, 0, mainPool_192ED4, word_1AD1F8, 1u, 1403);
  v11 = v2;
  LoadLbxMessage_249F9(aBilltextLbx, 13, (char *)v9, 80);
  v3 = (char *)v9 - 1;   /* vlna 124: cil je sousedni buffer v9, ne &v8 */
  do
    ++v3;
  while ( *v3 );
  strcpy(v3, v2);
  PrintCentered_1210FD(414, 67, (int)v9);
  if ( language_199CAE == 1 || language_199CAE == 2 )
    SetFontStyle_120BB5(3, (int)&unk_183B1E);
  PrintWrappedTextAltEx_103BC4(0xE0u, 0x63u, 381, (int)(v11 + 103), 3);
  CopyOffToBack_124DEC();
  v4 = ((_WORD *)(uintptr_t)*(uint32_t *)(v8 + 84));
  AddButtonField_1151B0(386, 427, (int)&unk_17A28B, v4, &unk_17A28B, 40);
  v5 = 2;
  AssignAutoFunction_1191CA((int)nullsub_18, 2);
  byte_1AD207 = 0;
  sub_109DB5((int)&unk_17A28B, v9);
  while ( 1 )
  {
    v7 = GetInput_1171AB(0, v5, (int)&unk_17A28B, (int)v4);
    v5 = v7;
    if ( (_WORD)v7 || word_19994C )
      break;
    v6 = TogglePagesWithAudio_1077D(v7, v7, (int)&unk_17A28B, v9);
  }
  return (int16_t)v7;   /* wave 178: loc_108021 `mov eax, edx` */
}
// 108F97: using guessed type int nullsub_18();
// 183D40: using guessed type int16_t word_183D40[17];
// 183D62: using guessed type int16_t word_183D62[8];
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199CAE: using guessed type char language_199CAE;
// 1AD1F8: using guessed type int16_t word_1AD1F8;
// 1AD207: using guessed type char byte_1AD207;


//----- (0010988E) --------------------------------------------------------
/* PORT (vlna 123): `enter 2680h, 0` + `push eax` - var_2684 (= v25) je
   SPILLNUTY registrovy argument (`variable 'v25' is possibly undefined`). */
/* wave 178: returns the clicked id (loc_108E55) or 0 (0x109CBE). */
int16_t ReferenceCategoryPage_10988E(int a1)
{
  char *v0; // edi
  int v1; // eax
  int v2; // ebx
  char *v3; // eax
  int v4; // ecx
  int v5; // edx
  char *v6; // ebx
  char *v7; // ebx
  int v8; // edx
  int v9; // eax
  char *v10; // ecx
  int v11; // eax
  int16_t *v12; // edi
  _WORD *v13; // ecx
  int16_t *v14; // edx
  char *v15; // ebx
  int v16; // ebx
  int16_t v17; // ax
  int16_t v18; // ax
  int v19; // edx
  unsigned int v20; // eax
  int v21; // eax
  _DWORD *v22; // esi
  int v23; // eax
  int v24; // eax
  int v25; // [esp+0h] [ebp-2602h]
  _BYTE v26[9719]; // [esp+4h] [ebp-25FEh] BYREF
  char v27; // [esp+25FBh] [ebp-7h] BYREF
  char v28[80]; // [esp+25FCh] [ebp-6h] BYREF
  char v29[20]; // [esp+264Ch] [ebp+4Ah] BYREF
  char *v30; // [esp+2660h] [ebp+5Eh]
  int v31; // [esp+2664h] [ebp+62h]
  _DWORD *v32; // [esp+2668h] [ebp+66h]
  char *v33; // [esp+266Ch] [ebp+6Ah]
  int16_t v34; // [esp+2670h] [ebp+6Eh]
  uint16_t v35; // [esp+2674h] [ebp+72h]
  int i; // [esp+2678h] [ebp+76h]
  int j; // [esp+267Ch] [ebp+7Ah]
  char *v38; // [esp+2680h] [ebp+7Eh]

  v25 = a1;
  sub_109E01(word_183D62);
  LoadLbxMessage_249F9(aBilltextLbx, 12, v28, 80);
  /* PORT (vlna 123): skladani retezce pres sousedni lokalku - `v27` je jen
     osamocena `char` a skutecny buffer zacina o bajt dal (`v28`, ebp-6).
     asm: `lea edi, [ebp-6] / dec edi / inc edi / cmp byte [edi],0`. */
  v0 = v28 - 1;
  do
    ++v0;
  while ( *v0 );
  strcpy(v0, (char *)dword_192C08[word_1AD1F8]);
  PrintCentered_1210FD(416, 67, (int)v28);
  dword_183EFD = (int)v26;
  v1 = GetPictureBufferSize_12DAA4(190, 314);
  v2 = mainPool_192ED4;
  dword_1AD1F0 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, v1);
  v32 = (_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 1404);
  GetHelpLbxName_A6547(v29);
  v34 = sub_127233((int)v29, word_1AD1F8, v2, 80);
  v35 = 0;
  byte_183EFC = v34;
  do
  {
    v3 = (char *)LbxReloadRecords_126BDD((int)v29, word_1AD1F8, (int)v32, (int16_t)v35, 1u, 84);
    v4 = v35;
    v5 = 158 * v35;
    v6 = v3;
    strcpy(&v26[v5 + 7], v3);
    v7 = (char *)*((_DWORD *)v6 + 20);
    v26[v5 + 72] = 0;
    LOBYTE(v3) = v35;
    v26[v5 + 73] = 1;
    ++v35;
    v26[v5 + 71] = (_BYTE)v3;
    v8 = v35;
    v9 = v34;
    *(_DWORD *)&v26[4 * v4 + 9480] = v7;
  }
  while ( v8 < v9 );
  for ( i = 0; (int16_t)i < (int)v35; ++i )
  {
    for ( j = 0; ; ++j )
    {
      v31 = (int16_t)j;
      if ( v35 - 1 <= (int16_t)j )
        break;
      v7 = &v26[158 * (int16_t)j + 165];
      v10 = &v26[158 * v31 + 7];
      if ( strcmp(v10, v7) > 0 )
      {
        strcpy(v28, v10);
        strcpy(v10, v7);
        strcpy(v7, v28);
        v11 = v31;
        v7 = *(char **)&v26[4 * v31 + 9480];
        *(_DWORD *)&v26[4 * v31 + 9480] = *(_DWORD *)&v26[4 * v31 + 9484];
        *(_DWORD *)&v26[4 * v11 + 9484] = v7;
      }
    }
  }
  sub_10A0A7((int)&unk_183EE7, (int16_t)i, (int)v7);
  v33 = AddButtonField_1151B0(386, 427, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(v25 + 84), &unk_17A28B, 40);
  v12 = (int16_t *)AddButtonField_1151B0(398, 96, (int)&unk_17A28B, (_WORD *)(intptr_t)*(uint32_t *)(v25 + 56), asc_17A289, 40);
  v13 = (_WORD *)(intptr_t)*(uint32_t *)(v25 + 60);
  v38 = AddButtonField_1151B0(398, 396, (int)&unk_17A28B, v13, asc_17A289, 40);
  AssignAutoFunction_1191CA((int)DrawReferenceCategoryHover_109D25, 2);
  byte_1AD207 = 0;
  v30 = byte_183D95;
  while ( 1 )
  {
    v14 = (int16_t *)unk_183D73;
    v15 = v30;
    /* vlna 123: hranice byla adresa `byte_183D95`; tabulka ma 34 B = dva zaznamy. */
    while ( (char *)v14 < unk_183D73 + sizeof(unk_183D73) )
    {
      sub_109E01(v14);
      v14 = (int16_t *)((char *)v14 + 17);
    }
    FlicDraw_12A478(398, 96, *(_DWORD *)(v25 + 48));
    FlicDraw_12A478(398, 396, *(_DWORD *)(v25 + 52));
    v16 = (int16_t)v38;
    sub_10A4A7((int)&unk_183EE7);
    CopyOffToBack_124DEC();
    RestoreFieldCount_119400(v16);
    word_1AD1FC = GetFieldCount_113E65();
    word_1AD200 = sub_10A188((int)&unk_183EE7);   /* wave 183: mov word_1A5200, ax */
    sub_10A689((int)&unk_183EE7, (int16_t)v12, v16);
    v18 = (uint16_t)GetHoverField_114177();
    word_1AD202 = v18;
    if ( v18 < word_1AD1FC || v18 > word_1AD200 )
      word_1AD202 = word_1AD1FC;
    v19 = word_1AD202;
    sub_10A5E3((int)&unk_183EE7, word_1AD202);
    v20 = sub_10A659((int)&unk_183EE7);
    byte_1AD206 = 1;
    dword_1AD1E4 = v20;
    sub_109DB5(v16, v12);
    while ( 1 )
    {
      MarkTime_12C2A0();
      if ( byte_1AD206 )
      {
        CreateBlankPicture_12D8F5(190, 314, dword_1AD1F0);
        v22 = LbxReloadRecords_126BDD(
                (int)v29,
                0,
                (int)v32,
                (int16_t)*(_DWORD *)&v26[4 * *(uint8_t *)(dword_1AD1E4 + 71) + 9480],
                1u,
                1403);
        SetFontStyle_120BB5(4, (int)&unk_183B1E);
        sub_1032D8(0, 24, 186, (int)(intptr_t)v22, dword_1AD1F0);   /* wave 184: 109C7D eax = 0, edx = 18h, ebx = 0BAh, ecx = esi */
        v16 = 186;
        SetFontStyle_120BB5(3, (int)&unk_183B1E);
        v13 = (_WORD *)((char *)v22 + 103);
        v19 = 64;
        v21 = sub_103BE2(0, 0x40u, 186, (int)v22 + 103, 3, dword_1AD1F0);
      }
      v23 = GetInput_1171AB(v21, v19, v16, (int)v13);
      v19 = v23;
      if ( word_19994C )
        return 0;   /* wave 178: asm 0x109CBE `xor eax, eax` */
      if ( (_WORD)v23 == (_WORD)v38 && ScrollListNext_10A527((int)&unk_183EE7)
        || (_WORD)v19 == (_WORD)v12 && ScrollListPrev_10A540((int)&unk_183EE7) )
      {
        break;
      }
      if ( (_WORD)v19 )
      {
        if ( (int16_t)v19 <= (int16_t)v33 )
          return (int16_t)v19;   /* wave 178: asm 0x109D20 -> loc_108E55 */
      }
      else
      {
        DrawReferenceCategoryHover_109D25();
        TogglePagesWithAudio_1077D(0, v19, v16, v12);
        ReleaseTime_12C2C6(2);
      }
    }
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 183D62: using guessed type int16_t word_183D62[8];
// 183EFC: using guessed type char byte_183EFC;
// 183EFD: using guessed type int dword_183EFD;
// 192C08: using guessed type int dword_192C08[];
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1F8: using guessed type int16_t word_1AD1F8;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;
// 1AD207: using guessed type char byte_1AD207;


//----- (00109D25) --------------------------------------------------------
void DrawReferenceCategoryHover_109D25()
{
  int16_t v0; // bx
  unsigned int v1; // eax

  v0 = (uint16_t)GetHoverField_114177();
  if ( GetMouseButtons_124075() || byte_1AD206 || v0 < word_1AD1FC || v0 > word_1AD200 || v0 == word_1AD202 )
  {
    byte_1AD206 = 0;
    FlicDraw_12A478(422, 96, dword_1AD1F0);
  }
  else
  {
    sub_10A5E3((int)&unk_183EE7, v0);
    v1 = sub_10A659((int)&unk_183EE7);
    byte_1AD206 = 1;
    dword_1AD1E4 = v1;
    word_1AD202 = v0;
  }
  sub_10A21D((int)&unk_183EE7, dword_1AD1E4);   /* wave 184: 109DB0 jmp 1085EA */
  sub_131B5D(191, 8, 32, 0, 40, 63, 8, 8);
}
// 1AD1E4: using guessed type int dword_1AD1E4;
// 1AD1F0: using guessed type int dword_1AD1F0;
// 1AD1FC: using guessed type int16_t word_1AD1FC;
// 1AD200: using guessed type int16_t word_1AD200;
// 1AD202: using guessed type int16_t word_1AD202;
// 1AD206: using guessed type char byte_1AD206;


//----- (00109DB5) --------------------------------------------------------
void sub_109DB5(int a1, int16_t *a2)
{
  int v2; // eax

  if ( GetFadeStart_C5BB0() )
  {
    v2 = ClearPaletteChanged_131922(0, 255);
    TogglePagesWithAudio_1077D(v2, 255, a1, a2);
    ResetPaletteDarkness_102CDF();
    FadeIn_C5C44();
  }
  else
  {
    sub_13EE7E(0, 0, 639, 479, 3);
  }
}


//----- (00109E01) --------------------------------------------------------
int sub_109E01(int16_t *a1)
{
  sub_129130(
    (int16_t)(*a1 + 2),
    a1[1],
    (int16_t)(a1[2] - 2),
    (int16_t)(a1[1] + 2),
    *((uint8_t *)a1 + 8),
    *((uint8_t *)a1 + 9),
    *((uint8_t *)a1 + 10));
  sub_129130(
    (int16_t)(*a1 + 2),
    a1[1],
    (int16_t)(*a1 + 2),
    (int16_t)(a1[1] + 2),
    *((uint8_t *)a1 + 11),
    *((uint8_t *)a1 + 12),
    *((uint8_t *)a1 + 13));
  sub_129130(
    (int16_t)(a1[2] - 2),
    a1[1],
    (int16_t)(a1[2] - 2),
    (int16_t)(a1[1] + 2),
    *((uint8_t *)a1 + 14),
    *((uint8_t *)a1 + 15),
    *((uint8_t *)a1 + 16));
  sub_129130(
    *a1,
    (int16_t)(a1[1] + 3),
    a1[2],
    (int16_t)(a1[3] - 3),
    *((uint8_t *)a1 + 8),
    *((uint8_t *)a1 + 9),
    *((uint8_t *)a1 + 10));
  sub_129130(
    *a1,
    (int16_t)(a1[1] + 3),
    *a1,
    (int16_t)(a1[3] - 3),
    *((uint8_t *)a1 + 11),
    *((uint8_t *)a1 + 12),
    *((uint8_t *)a1 + 13));
  sub_129130(
    a1[2],
    (int16_t)(a1[1] + 3),
    a1[2],
    (int16_t)(a1[3] - 3),
    *((uint8_t *)a1 + 14),
    *((uint8_t *)a1 + 15),
    *((uint8_t *)a1 + 16));
  sub_129130(
    (int16_t)(*a1 + 2),
    (int16_t)(a1[3] - 2),
    (int16_t)(a1[2] - 2),
    a1[3],
    *((uint8_t *)a1 + 8),
    *((uint8_t *)a1 + 9),
    *((uint8_t *)a1 + 10));
  sub_129130(
    (int16_t)(*a1 + 2),
    (int16_t)(a1[3] - 2),
    (int16_t)(*a1 + 2),
    a1[3],
    *((uint8_t *)a1 + 11),
    *((uint8_t *)a1 + 12),
    *((uint8_t *)a1 + 13));
  return sub_129130(
           (int16_t)(a1[2] - 2),
           (int16_t)(a1[3] - 2),
           (int16_t)(a1[2] - 2),
           a1[3],
           *((uint8_t *)a1 + 14),
           *((uint8_t *)a1 + 15),
           *((uint8_t *)a1 + 16));
}


//----- (00109F9E) --------------------------------------------------------
void sub_109F9E(int16_t *a1, unsigned int a2)
{
  int16_t *v2; // ebx
  unsigned int v3; // edx

  v2 = a1;
  v3 = (unsigned int)a1 + 17 * a2;
  while ( (unsigned int)v2 < v3 )
  {
    sub_109E01(v2);
    v2 = (int16_t *)((char *)v2 + 17);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x109F9C je epilog funkce */
}


//----- (00109FBA) --------------------------------------------------------
int sub_109FBA(int a1)
{
  int result; // eax
  char *v3; // ecx
  int v4; // ebx

  MarkPaletteChanged_1318D4(192, 255);
  FlicUnpackIfNeeded_12B79D(*(_DWORD *)(a1 + 4));
  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    v3 = (char *)&unk_183BE7 + 8 * players_197F98[(int16_t)result].color;
    v4 = (int16_t)result;
    dword_1ACFC0[v4] = (int)v3;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1ACFC0: using guessed type int dword_1ACFC0[];


//----- (0010A036) --------------------------------------------------------
int sub_10A036( int a1)
{
  int v1; // ebx
  char v2; // dl
  int result; // eax

  v1 = 3753 * currentPlayer_19999C;
  v2 = a1 & 7;
  result = (uint8_t*)players_197F98;
  *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 3679) &= 0x8Fu;
  *(_BYTE *)(v1 + result + 3679) |= 16 * v2;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (0010A064) --------------------------------------------------------
int16_t *sub_10A064(int16_t *result, int a2, unsigned int a3, unsigned int a4)
{
  int v5; // edx

  v5 = result[1] * *result;
  if ( v5 > 0 )
  {
    result = (int16_t *)((char *)result + *(_DWORD *)&result[2 * result[2] + 6]);
    do
    {
      if ( a3 <= *(_BYTE *)result && *(_BYTE *)result <= a4 )
        *(_BYTE *)result = *(_BYTE *)(*(uint8_t *)result - a3 + a2);
      --v5;
      result = (int16_t *)((char *)result + 1);
    }
    while ( v5 > 0 );
  }
  return result;
}


