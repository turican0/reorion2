#include <stdarg.h>
#include "orion_common.h"

/* network game screens (0xEFE7A - 0xF69FE) */

//----- (000EFE7A) --------------------------------------------------------
char LoadNetSavedGames_EFE7A()
{
  char v0; // dl
  char *v1; // eax
  int v2; // edi
  int v3; // esi
  int16_t v4; // dx
  int v5; // ebx
  int v6; // edx
  int v7; // eax
  char v9; // [esp+4h] [ebp-4h]

  v0 = sub_F33AE(netScreenState_192680 + 203);
  if ( !v0 )
  {
    v1 = GetHString_7A990(0xF4u);
    sub_77433(v1);
  }
  v9 = v0;
  if ( v0 )
  {
    v2 = 64;
    v3 = 0;
    do
    {
      v4 = v2 + *(_WORD *)(netScreenState_192680 + 245);
      v2 += 27;
      v5 = (int16_t)v3++;
      *(_WORD *)(netScreenState_192680 + 2 * v5 + 167) = AddHiddenField_11438B(
                                                  *(_WORD *)(netScreenState_192680 + 243) + 38,
                                                  v4,
                                                  *(_WORD *)(netScreenState_192680 + 243) + 400,
                                                  v4 + 22,
                                                  &unk_17A061,
                                                  41);
    }
    while ( (int16_t)v3 < 10 );
    v6 = LbxCacheLoad_127C27((int)aMultigmLbx, 18, lbxCachePool_193174);
    v7 = netScreenState_192680;
    *(_DWORD *)(netScreenState_192680 + 27) = v6;
    *(_WORD *)(netScreenState_192680 + 223) = (uint16_t)AddButtonField_1151B0(
                                                         *(_WORD *)(v7 + 243) + 191,
                                                         *(_WORD *)(v7 + 245) + 344,
                                                         (int)&unk_17A061,
                                                         ((_WORD *)(uintptr_t)*(uint32_t *)(v7 + 115)),
                                                         (_BYTE *)&off_17A06B + 2,
                                                         40);
  }
  return v9;
}
// 77433: using guessed type int sub_77433(_DWORD);
// 17A06B: using guessed type _UNKNOWN *off_17A06B;
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000EFF87) --------------------------------------------------------
int sub_EFF87()
{
  int16_t v0; // ax
  int v1; // eax
  int v2; // edx
  int v3; // edi
  int16_t i; // si
  int16_t v5; // dx
  int16_t v6; // dx
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int result; // eax
  int16_t v11; // [esp+4h] [ebp-4h]

  if ( sub_139659() >= 10 )
    v0 = 10;
  else
    v0 = sub_139659();
  v11 = v0;
  v1 = 0;
  do
  {
    v2 = (int16_t)v1++;
    *(_WORD *)(netScreenState_192680 + 2 * v2 + 167) = -1000;
  }
  while ( (int16_t)v1 < 10 );
  v3 = 64;
  for ( i = 0; i < v11; ++i )
  {
    v5 = v3 + *(_WORD *)(netScreenState_192680 + 245);
    v3 += 27;
    v6 = AddHiddenField_11438B(
           *(_WORD *)(netScreenState_192680 + 243) + 38,
           v5,
           *(_WORD *)(netScreenState_192680 + 243) + 400,
           v5 + 22,
           &unk_17A061,
           41);
    v7 = i;
    *(_WORD *)(netScreenState_192680 + 2 * v7 + 167) = v6;
  }
  v8 = LbxCacheLoad_127C27((int)aMultigmLbx, 41, lbxCachePool_193174);
  v9 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 27) = v8;
  LOWORD(v8) = (uint16_t)AddButtonField_1151B0(
                                   *(_WORD *)(v9 + 243) + 191,
                                   *(_WORD *)(v9 + 245) + 344,
                                   (int)&unk_17A061,
                                   ((_WORD *)(uintptr_t)*(uint32_t *)(v9 + 115)),
                                   (_BYTE *)&off_17A06B + 2,
                                   41);
  result = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 223) = v8;
  return result;
}
// 17A06B: using guessed type _UNKNOWN *off_17A06B;
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F009A) --------------------------------------------------------
int sub_F009A()
{
  int16_t v0; // dx
  int v1; // eax
  int16_t v2; // bx
  int16_t v3; // dx
  int v4; // eax
  int16_t v5; // bx
  int16_t v6; // dx
  int v7; // eax
  int16_t v8; // dx
  int v9; // eax
  uint16_t v10; // dx
  int v11; // eax
  uint16_t v12; // dx
  int v13; // eax
  uint16_t v14; // dx
  int v15; // eax
  uint16_t v16; // dx
  int v17; // eax

  ClearFields_11C2F0();
  // PORT (vlna 59): ukazatele na sprity jsou v teto strukture ulozene jako
  // 32bitove (asm: `mov edx, [eax+5Fh]` = prosty 32bitovy load), ale dekompilat
  // je cetl pres `**(_WORD **)(...)`, coz na x64 vezme OSM bajtu a horni pulku
  // slepi ze sousedniho pole -> pad. Zmereno, ze samotna pole jsou v poradku
  // (0x1949BFF0 atd.), takze slo jen o sirku cteni. Reseno makrem PORT_PTR32.
  v0 = AddHiddenField_11438B(
         *(_WORD *)(netScreenState_192680 + 243) + 59,
         *(_WORD *)(netScreenState_192680 + 245) + 91,
         *(_WORD *)(netScreenState_192680 + 243) + 59 + *PORT_PTR32(uint16_t *, netScreenState_192680 + 95),
         *(_WORD *)(netScreenState_192680 + 245) + 91 + *(_WORD *)(*(_DWORD *)(netScreenState_192680 + 95) + 2),
         byte_17A06F,
         40);
  v1 = netScreenState_192680;
  v2 = *(_WORD *)(netScreenState_192680 + 245);
  *(_WORD *)(netScreenState_192680 + 215) = v0;
  v3 = AddHiddenField_11438B(
         *(_WORD *)(v1 + 243) + 59,
         v2 + 122,
         *(_WORD *)(v1 + 243) + 59 + *PORT_PTR32(uint16_t *, v1 + 99),
         v2 + 122 + *(_WORD *)(*(_DWORD *)(v1 + 99) + 2),
         byte_17A071,
         40);
  v4 = netScreenState_192680;
  v5 = *(_WORD *)(netScreenState_192680 + 245);
  *(_WORD *)(netScreenState_192680 + 217) = v3;
  v6 = AddHiddenField_11438B(
         *(_WORD *)(v4 + 243) + 59,
         v5 + 155,
         *(_WORD *)(v4 + 243) + 59 + *PORT_PTR32(uint16_t *, v4 + 103),
         v5 + 155 + *(_WORD *)(*(_DWORD *)(v4 + 103) + 2),
         byte_17A073,
         40);
  v7 = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 219) = v6;
  v8 = AddHiddenField_11438B(
         *(_WORD *)(v7 + 243) + 59,
         *(_WORD *)(v7 + 245) + 187,
         *(_WORD *)(v7 + 243) + 59 + *PORT_PTR32(uint16_t *, v7 + 107),
         *(_WORD *)(v7 + 245) + 187 + *(_WORD *)(*(_DWORD *)(v7 + 107) + 2),
         byte_17A075,
         40);
  v9 = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 221) = v8;
  v10 = (uint16_t)AddButtonField_1151B0(
                            *(_WORD *)(v9 + 243) + 110,
                            *(_WORD *)(v9 + 245) + 220,
                            (int)&unk_17A061,
                            PORT_PTR32(uint16_t *, v9 + 139),
                            byte_17A077,
                            40);
  v11 = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 255) = 0;
  *(_WORD *)(v11 + 235) = v10;
  v12 = (uint16_t)AddButtonField_1151B0(
                            *(_WORD *)(v11 + 243) + 176,
                            *(_WORD *)(v11 + 245) + 286,
                            (int)&unk_17A061,
                            PORT_PTR32(uint16_t *, v11 + 115),
                            (_BYTE *)&off_17A06B + 2,
                            40);
  v13 = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 223) = v12;
  if ( *(_WORD *)(v13 + 247) != 1
    && *(_WORD *)(v13 + 249) != 1
    && *(_WORD *)(v13 + 251) != 1
    && *(_WORD *)(v13 + 253) != 1 )
  {
    *(_WORD *)(v13 + 227) = -1000;
    *(_WORD *)(v13 + 229) = -1000;
    *(_WORD *)(v13 + 231) = -1000;
LABEL_12:
    *(_WORD *)(v13 + 233) = -1000;
    return sub_F5691();
  }
  v14 = (uint16_t)AddButtonField_1151B0(
                            *(_WORD *)(netScreenState_192680 + 243) + 269,
                            *(_WORD *)(netScreenState_192680 + 245) + 91,
                            (int)&unk_17A061,
                            PORT_PTR32(uint16_t *, netScreenState_192680 + 123),
                            aS_21,
                            40);
  v15 = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 227) = v14;
  v16 = (uint16_t)AddButtonField_1151B0(
                            *(_WORD *)(v15 + 243) + 269,
                            *(_WORD *)(v15 + 245) + 122,
                            (int)&unk_17A061,
                            PORT_PTR32(uint16_t *, v15 + 127),
                            byte_17A079,
                            40);
  v17 = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 229) = v16;
  if ( *(_WORD *)(v17 + 253) == 1 )
    *(_WORD *)(v17 + 231) = -1000;
  else
    *(_WORD *)(netScreenState_192680 + 231) = (uint16_t)AddButtonField_1151B0(
                                                         *(_WORD *)(v17 + 243) + 269,
                                                         *(_WORD *)(v17 + 245) + 155,
                                                         (int)&unk_17A061,
                                                         PORT_PTR32(uint16_t *, v17 + 131),
                                                         byte_17A07B,
                                                         40);
  v13 = netScreenState_192680;
  if ( *(_WORD *)(netScreenState_192680 + 249) != (g_orion150 ? 2 : 1) && *(_WORD *)(netScreenState_192680 + 251) != 1 )   /* 1.50 F036E: 2 (1.31: 1) */
    goto LABEL_12;
  *(_WORD *)(netScreenState_192680 + 233) = (uint16_t)AddButtonField_1151B0(
                                                       *(_WORD *)(netScreenState_192680 + 243) + 269,
                                                       *(_WORD *)(netScreenState_192680 + 245) + 187,
                                                       (int)&unk_17A061,
                                                       PORT_PTR32(uint16_t *, netScreenState_192680 + 135),
                                                       &off_17A06B,
                                                       40);
  return sub_F5691();
}
// 17A06B: using guessed type _UNKNOWN *off_17A06B;
// 17A06F: using guessed type _BYTE byte_17A06F[2];
// 17A071: using guessed type _BYTE byte_17A071[2];
// 17A073: using guessed type _BYTE byte_17A073[2];
// 17A075: using guessed type _BYTE byte_17A075[2];
// 17A077: using guessed type _BYTE byte_17A077[2];
// 17A079: using guessed type _BYTE byte_17A079[2];
// 17A07B: using guessed type _BYTE byte_17A07B[2];
// 192680: using guessed type int netScreenState_192680;


//----- (000F03F2) --------------------------------------------------------
void sub_F03F2(int a1)
{
  int v1; // eax
  int16_t v2; // si
  int v3; // esi
  int16_t v4; // cx
  int16_t v5; // dx
  int v6; // eax
  int v7; // esi
  int16_t v8; // cx
  int16_t v9; // dx
  int v10; // eax
  uint16_t v11; // ax
  _WORD *v12; // ecx
  int16_t v13; // [esp+8h] [ebp-20h]
  int16_t v14; // [esp+Ch] [ebp-1Ch]
  int16_t v15; // [esp+10h] [ebp-18h]
  int16_t v16; // [esp+14h] [ebp-14h]
  int v17; // [esp+1Ch] [ebp-Ch]
  int v18; // [esp+20h] [ebp-8h]

  v1 = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 223) = -1000;
  v2 = *(_WORD *)(v1 + 243);
  LOWORD(a1) = *(_WORD *)(v1 + 245);
  if ( *(_WORD *)(v1 + 249) == 1 )
  {
    v18 = 0;
    v15 = v2 + 148;
    v13 = v2 + 233;
    v3 = a1 + 101;
    do
    {
      v4 = v3;
      v3 += 15;
      v5 = AddHiddenField_11438B(v15, a1 + 86 + 15 * v18, v13, v4, &unk_17A061, 40);
      v6 = (int16_t)v18++;
      *(_WORD *)(netScreenState_192680 + 2 * v6 + 167) = v5;
    }
    while ( (int16_t)v18 < 8 );
  }
  else if ( *(_WORD *)(v1 + 249) == 2 )
  {
    v17 = 0;
    v14 = v2 + 303;
    v16 = v2 + 383;
    v7 = a1 + 111;
    do
    {
      v8 = v7;
      v7 += 15;
      v9 = AddHiddenField_11438B(v14, a1 + 96 + 15 * v17, v16, v8, &unk_17A061, 40);
      v10 = (int16_t)v17++;
      *(_WORD *)(netScreenState_192680 + 2 * v10 + 167) = v9;
    }
    while ( (int16_t)v17 < 8 );
  }
  else
  {
    v11 = (uint16_t)AddButtonField_1151B0(
                              v2 + 61,
                              a1 + 199,
                              (int)&unk_17A061,
                              ((_WORD *)(uintptr_t)*(uint32_t *)(v1 + 115)),
                              (_BYTE *)&off_17A06B + 2,
                              40);
    v12 = (_WORD *)(intptr_t)*(uint32_t *)(netScreenState_192680 + 111);
    *(_WORD *)(netScreenState_192680 + 223) = v11;
    *(_WORD *)(netScreenState_192680 + 225) = (uint16_t)AddButtonField_1151B0(
                                                         v2 + 255,
                                                         a1 + 199,
                                                         (int)&unk_17A061,
                                                         v12,
                                                         (_BYTE *)&off_17A06B + 2,
                                                         40);
    *(_WORD *)(netScreenState_192680 + 167) = AddHiddenField_11438B(v2 + 122, a1 + 62, v2 + 202, a1 + 77, &unk_17A061, 40);
    *(_WORD *)(netScreenState_192680 + 169) = AddHiddenField_11438B(v2 + 292, a1 + 62, v2 + 372, a1 + 77, &unk_17A061, 40);
    *(_WORD *)(netScreenState_192680 + 177) = AddHiddenField_11438B(v2 + 294, a1 + 157, v2 + 374, a1 + 172, &unk_17A061, 40);
  }
  *(_DWORD *)(netScreenState_192680 + 47) = LbxCacheLoad_127C27((int)aMultigmLbx, 32, lbxCachePool_193174);   /* wave 184: F0659 mov [eax+2Fh], edx */
  *(_WORD *)(netScreenState_192680 + 213) = AddHiddenField_11438B(0, 0, 639, 479, &unk_17A061, 41);
}
// 17A06B: using guessed type _UNKNOWN *off_17A06B;
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F0678) --------------------------------------------------------
int sub_F0678(int a1, int a2)
{
  int v2 = 0; // eax
  int16_t v3; // si
  uint16_t v4; // dx
  int result; // eax
  _BYTE v6[8]; // [esp+0h] [ebp-10h] BYREF
  int v7; // [esp+8h] [ebp-8h]
  int v8; // [esp+Ch] [ebp-4h]

  HIWORD(v2) = HIWORD(netScreenState_192680);
  LOWORD(a2) = *(_WORD *)(netScreenState_192680 + 243);
  v7 = a2;
  LOWORD(v2) = *(_WORD *)(netScreenState_192680 + 245);
  v8 = v2;
  qmemcpy(v6, BuildColorRamp_8E5C5(1u, 146, 152), sizeof(v6));
  SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v6);
  v3 = v7 + 124;
  *(_WORD *)(netScreenState_192680 + 173) = (uint16_t)sub_115BEA(
                                                       v7 + 124,
                                                       v8 + 129,
                                                       154,
                                                       16,
                                                       (int)byte_1AAED5,
                                                       30,
                                                       0,
                                                       0,
                                                       41,
                                                       0);
  *(_WORD *)(netScreenState_192680 + 175) = (uint16_t)sub_115BEA(
                                                       v3,
                                                       v8 + 153,
                                                       154,
                                                       16,
                                                       (int)&unk_1AAEF3,
                                                       30,
                                                       0,
                                                       0,
                                                       41,
                                                       0);
  *(_WORD *)(netScreenState_192680 + 179) = (uint16_t)sub_115BEA(
                                                       v3,
                                                       v8 + 177,
                                                       154,
                                                       16,
                                                       (int)&unk_1AAF11,
                                                       30,
                                                       0,
                                                       0,
                                                       41,
                                                       0);
  byte_199F34 = -106;
  qmemcpy(v6, BuildColorRamp_8E5C5(4u, 146, 152), sizeof(v6));
  SetFontStyle_120BB5(4, (int)v6);
  v4 = (uint16_t)sub_115BEA(v7 + 145, v8 + 91, 150, 16, (int)&unk_1AAF2F, 32, 0, 0, 41, 0);
  result = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 171) = v4;
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 199F34: using guessed type char byte_199F34;


//----- (000F0801) --------------------------------------------------------
int sub_F0801()
{
  uint16_t v0; // dx
  int result; // eax

  v0 = (uint16_t)AddButtonField_1151B0(
                           *(_WORD *)(netScreenState_192680 + 243) + 158,
                           *(_WORD *)(netScreenState_192680 + 245) + 106,
                           (int)&unk_17A061,
                           (_WORD *)(intptr_t)*(uint32_t *)(netScreenState_192680 + 143),
                           aS_21,
                           40);
  result = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 237) = v0;
  return result;
}
// 192680: using guessed type int netScreenState_192680;


//----- (000F084F) --------------------------------------------------------
void sub_F084F(int a1, int a2)
{
  int v2 = 0; // eax
  int16_t v3; // cx
  _BYTE v4[8]; // [esp+0h] [ebp-10h] BYREF
  int v5; // [esp+8h] [ebp-8h]
  int v6; // [esp+Ch] [ebp-4h]

  HIWORD(v2) = HIWORD(netScreenState_192680);
  LOWORD(a2) = *(_WORD *)(netScreenState_192680 + 243);
  v5 = a2;
  LOWORD(v2) = *(_WORD *)(netScreenState_192680 + 245);
  v6 = v2;
  qmemcpy(v4, BuildColorRamp_8E5C5(1u, 146, 152), sizeof(v4));
  SetFontStyle_120BB5(1, (int)v4);
  v3 = v5 + 134;
  Print_1212B3(v5 + 134, v6 + 133, (int)byte_1AAED5);
  Print_1212B3(v3, v6 + 157, (int)&unk_1AAEF3);
  Print_1212B3(v3, v6 + 181, (int)&unk_1AAF11);
  byte_199F34 = -106;
  qmemcpy(v4, BuildColorRamp_8E5C5(4u, 146, 152), sizeof(v4));
  SetFontStyle_120BB5(4, (int)v4);
  Print_1212B3((int16_t)(v5 + 155), (int16_t)(v6 + 92), (int)(intptr_t)(dseg + 0x32F2F));   /* wave 184: F093E jmp F2F43 - byte_1AAF2F */
}
// 192680: using guessed type int netScreenState_192680;
// 199F34: using guessed type char byte_199F34;


//----- (000F0943) --------------------------------------------------------
int sub_F0943(int a1)
{
  int16_t v1; // dx
  int result; // eax
  int16_t v3; // si
  int v4; // esi
  int16_t v5; // cx
  int16_t v6; // dx
  int v7; // eax
  int16_t v8; // si
  int16_t v9; // ax
  int v10; // ebx
  int16_t v11; // cx
  int16_t v12; // dx
  int16_t v13; // di
  int16_t v14; // ax
  _WORD *v15; // ecx
  uint16_t v16; // ax
  _WORD *v17; // ecx
  int16_t v18; // [esp+0h] [ebp-20h]
  int16_t v19; // [esp+Ch] [ebp-14h]
  int v20; // [esp+10h] [ebp-10h]
  int v21; // [esp+14h] [ebp-Ch]
  int16_t v22; // [esp+18h] [ebp-8h]
  int16_t v23; // [esp+1Ch] [ebp-4h]

  v3 = *(_WORD *)(netScreenState_192680 + 243);
  LOWORD(a1) = *(_WORD *)(netScreenState_192680 + 245);
  if ( *(_WORD *)(netScreenState_192680 + 251) == 1 )
  {
    v20 = 0;
    v19 = v3 + 134;
    v23 = v3 + 214;
    v4 = a1 + 130;
    do
    {
      v5 = v4;
      v4 += 15;
      v6 = AddHiddenField_11438B(v19, a1 + 116 + 15 * v20, v23, v5, &unk_17A061, 41);
      v7 = (int16_t)v20++;
      *(_WORD *)(netScreenState_192680 + 2 * v7 + 167) = v6;
    }
    while ( (int16_t)v20 < 8 );
  }
  else if ( *(_WORD *)(netScreenState_192680 + 251) == 2 )
  {
    v21 = 0;
    v22 = v3 + 300;
    v18 = v3 + 380;
    v8 = a1 + 129;
    do
    {
      v9 = AddHiddenField_11438B(v22, a1 + 115 + 15 * v21, v18, v8, &unk_17A061, 41);
      v10 = 2 * (int16_t)v21;
      v8 += 15;
      ++v21;
      *(_WORD *)(v10 + netScreenState_192680 + 167) = v9;
    }
    while ( (int16_t)v21 < 8 );
  }
  else
  {
    *(_WORD *)(netScreenState_192680 + 167) = AddHiddenField_11438B(v3 + 118, a1 + 82, v3 + 198, a1 + 97, &unk_17A061, 41);
    v11 = a1 + 96;
    v12 = a1 + 81;
    v13 = a1 + 124;
    v14 = AddHiddenField_11438B(v3 + 289, v12, v3 + 367, v11, &unk_17A061, 41);
    v15 = (_WORD *)(intptr_t)*(uint32_t *)(netScreenState_192680 + 115);
    *(_WORD *)(netScreenState_192680 + 169) = v14;
    v16 = (uint16_t)AddButtonField_1151B0(v3 + 59, v13, (int)&unk_17A061, v15, (_BYTE *)&off_17A06B + 2, 40);
    v17 = (_WORD *)(intptr_t)*(uint32_t *)(netScreenState_192680 + 111);
    *(_WORD *)(netScreenState_192680 + 223) = v16;
    *(_WORD *)(netScreenState_192680 + 225) = (uint16_t)AddButtonField_1151B0(
                                                         v3 + 253,
                                                         v13,
                                                         (int)&unk_17A061,
                                                         v17,
                                                         (_BYTE *)&off_17A06B + 2,
                                                         40);
  }
  *(_DWORD *)(netScreenState_192680 + 47) = LbxCacheLoad_127C27((int)aMultigmLbx, 35, lbxCachePool_193174);
  v1 = AddHiddenField_11438B(0, 0, 639, 479, (_BYTE *)&off_17A06B + 2, 41);
  result = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 213) = v1;
  return result;
}
// 17A06B: using guessed type _UNKNOWN *off_17A06B;
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F0B8C) --------------------------------------------------------
char sub_F0B8C( int a1, int a2)
{
  int16_t v3; // dx
  char v4; // cl

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v3 = -1;
  v4 = 0;
  if ( a1 == -*(int16_t *)(netScreenState_192680 + 167) )
  {
    v3 = 666;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 169) )
  {
    v3 = 667;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 177) )
  {
    v3 = 672;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 223) )
  {
    v3 = 673;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 225) )
  {
    v3 = 674;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 173) )
  {
    v3 = 669;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 175) )
  {
    v3 = 670;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 179) )
  {
    v3 = 671;
  }
  else if ( a1 == -*(int16_t *)(netScreenState_192680 + 171) )
  {
    v3 = 668;
  }
  if ( v3 != -1 )
  {
    language_199CAE = a2;
    sub_7AA05();
    v4 = 1;
    ShowHelpPage_A59A1(v3);   /* F0C73 mov eax, ebx */
    language_199CAE = 0;
    sub_7AA05();
  }
  return v4;
}
// 192680: using guessed type int netScreenState_192680;
// 199CAE: using guessed type char language_199CAE;


//----- (000F0C8E) --------------------------------------------------------
int sub_F0C8E(int16_t *a1)
{
  int v1; // ecx
  int v2; // ebx
  void *v3; // eax
  int i; // edx
  int v5; // eax
  int16_t v6; // si
  int v7; // eax
  int v8; // eax
  char *v9; // eax
  int v10; // eax
  int v12; // [esp+0h] [ebp-Ch] BYREF
  int v13; // [esp+4h] [ebp-8h]
  int v14; // [esp+8h] [ebp-4h]

  GetAutoFunction_107AF(&v12);
  ClearFields_11C2F0();
  v1 = 479;
  sub_117174(3);
  sub_11946A(240);
  SetPageBack_124D7A();
  Fill_128C32(0, 0, 639, 479, 0);
  v2 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v2;
  FlicDraw_12A478(0, 0, v2);
  v3 = CopyBackToOff_124E36();
  TogglePagesWithAudio_1077D((int)v3, 0, v2, a1);
  i = 1;
  v5 = AssignAutoFunction_1191CA((int)sub_F1AF4, 1);
  sub_F40D3(v5, 1, v2, a1);
  v6 = 0;
  *(_BYTE *)(netScreenState_192680 + 270) = 4;
  while ( 1 )
  {
    ClearFields_11C2F0();
    sub_EFF87();
    MarkTime_12C2A0();
    v2 = GetInput_1171AB(0, i, v2, v1);
    *(_WORD *)(netScreenState_192680 + 257) = (uint16_t)GetHoverField_114177();
    v8 = sub_139659() >= 10 ? 10 : sub_139659();
    v14 = v8;
    for ( i = 0; (int16_t)i < (int16_t)v14; ++i )
    {
      if ( (int16_t)v2 > 0 )
      {
        a1 = (int16_t *)netScreenState_192680;
        v1 = netScreenState_192680 + 2 * (int16_t)i;
        if ( (_WORD)v2 == *(_WORD *)(v1 + 167) )
        {
          v9 = sub_13968A((int16_t)i);
          if ( *v9 )
          {
            strcpy((char *)byte_1AB082, v9);
            a1 = byte_1AB082;
            v6 = 1;
          }
        }
      }
    }
    if ( (_WORD)v2 == *(_WORD *)(netScreenState_192680 + 223) )
    {
      v13 = -1;
      currentScreen_199A08 = 15;
      v6 = 1;
      sub_139062();
      LOBYTE(byte_1AB082[0]) = 0;
    }
    if ( v6 )
      break;
    SetPageOff_124D41();
    sub_F1AF4();
    TogglePagesWithAudio_1077D(0, i, v2, a1);
  }
  SetAutoFunction_107BA(&v12);
  ClearFields_11C2F0();
  sub_117174(3);
  return v13;
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 1AB082: using guessed type int16_t byte_1AB082[2];


//----- (000F0E17) --------------------------------------------------------
int ConfirmStartNetGame_F0E17(void *a1, int a2, int a3, int16_t *a4)
{
  _DWORD *v5; // eax
  int16_t v6; // ax
  int v7; // ebx
  int16_t *v8; // eax
  int v9; // ebx
  int v10; // eax
  int i; // ebx
  _BYTE *v12; // edx
  void *v13; // edi
  int v14; // ecx
  int v15; // eax
  int v16; // eax
  char *v17; // eax
  int16_t v18; // ax
  void *v19; // eax
  int v20; // eax
  _WORD *v22; // [esp+0h] [ebp-28h]
  _BYTE v23[16]; // [esp+4h] [ebp-24h] BYREF
  int v24; // [esp+14h] [ebp-14h] BYREF
  int v25; // [esp+18h] [ebp-10h]
  int v26; // [esp+1Ch] [ebp-Ch]
  _BYTE v27[4]; // [esp+20h] [ebp-8h] BYREF
  char v28; // [esp+24h] [ebp-4h]

  v28 = a3;
  v27[0] = 0;
  v25 = 0;
  memset(v23, -1, sizeof(v23));
  v26 = 0;
  v5 = GetAutoFunction_107AF(&v24);
  if ( a2 )
    sub_F3FC6((int)v5, -1, 16, a4);
  v6 = sub_7A54F();
  v7 = lbxCachePool_193174;
  *(_WORD *)(netScreenState_192680 + 481) = v6;
  v8 = (int16_t *)LbxCacheLoad_127C27((int)aMultigmLbx, 27, v7);
  v9 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 35) = v8;
  *(_WORD *)(v9 + 243) = (640 - *v8) / 2;
  v10 = (480
       - (int16_t)(*(_WORD *)(*(_DWORD *)(v9 + 43) + 2)
                 + *(_WORD *)(*(_DWORD *)(v9 + 35) + 2)
                 + *(_WORD *)(v9 + 481) * *(_WORD *)(*(_DWORD *)(v9 + 39) + 2)
                 - 1))
      / 2;
  *(_BYTE *)(v9 + 488) = 0;
  *(_BYTE *)(v9 + 489) = 1;
  *(_WORD *)(v9 + 245) = v10;
  sub_EFB50();
  AssignAutoFunction_1191CA((int)DrawConfirmStartNetGame_F166E, 1);
  i = 11;
  v12 = v27;
  *(_BYTE *)(netScreenState_192680 + 270) = 4;
  BeginScreen_8F1C4((void (*)(int, int))DrawConfirmStartNetGame_F166E, v27, 11);
  LOBYTE(v12) = v28;
  v13 = (void *)(netScreenState_192680 + 260);
  *(_BYTE *)(netScreenState_192680 + 259) = v28;
  qmemcpy(v13, a1, 8u);
  v14 = 0;
  do
  {
    MarkTime_12C2A0();
    v12 = (_BYTE *)GetInput_1171AB(0, (int)v12, i, v14);
    *(_WORD *)(netScreenState_192680 + 257) = (uint16_t)GetHoverField_114177();
    for ( i = 0; (int16_t)i < numPlayers_199998 && !(_WORD)v25; ++i )
    {
      v16 = 2 * (int16_t)i + netScreenState_192680;
      if ( ((_WORD)v12 == *(_WORD *)(v16 + 187) || (_WORD)v12 == *(_WORD *)(v16 + 167))
        && !*(_BYTE *)(netScreenState_192680 + (int16_t)i + 260) )
      {
        v25 = 1;
        *v22 = i;
      }
    }
    if ( v28 && (_WORD)v12 == *(_WORD *)(netScreenState_192680 + 237) )
    {
      v17 = GetHString_7A990(0xF5u);
      v18 = ConfirmDialog_77658((int)v17);   /* wave 182: YES/NO answer was dropped */
      if ( v18 )
      {
        v25 = 1;
        v26 = 1;
      }
      else
      {
        SetPageBack_124D7A();
        v14 = 479;
        i = 639;
        v12 = 0;
        Fill_128C32(0, 0, 639, 479, 0);
        v19 = CopyBackToOff_124E36();
        TogglePagesWithAudio_1077D((int)v19, 0, 639, (int16_t *)v13);
        sub_EFB50();
      }
    }
    if ( !(_WORD)v25 )
    {
      SetPageOff_124D41();
      DrawConfirmStartNetGame_F166E();
      TogglePagesWithAudio_1077D(0, (int)v12, i, (int16_t *)v13);
    }
    ReleaseTime_12C2C6(2);
  }
  while ( !(_WORD)v25 && !word_199A0E );
  SetAutoFunction_107BA(&v24);
  ClearFields_11C2F0();
  sub_117174(3);
  netScreenState_192680 = 0;
  return v26;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199998: using guessed type int16_t numPlayers_199998;
// 199A0E: using guessed type int16_t word_199A0E;


//----- (000F1075) --------------------------------------------------------
void sub_F1075(int a1, int a2)
{
  int16_t v2; // cx
  int16_t v3; // dx
  int v4; // eax
  int v5; // edx
  int v6; // eax
  int v7; // ebx
  int v8; // eax
  int v9; // eax
  int v10; // edi
  int v11; // ecx
  int16_t v12; // si
  _BYTE *v13; // edx
  int16_t v14; // cx
  int16_t *v15; // eax
  int16_t v16; // ax
  int v17; // eax
  int64_t v18; // rax
  _BYTE v19[100]; // [esp+0h] [ebp-4Ah] BYREF
  _BYTE v20[8]; // [esp+64h] [ebp+1Ah] BYREF
  _BYTE v21[8]; // [esp+6Ch] [ebp+22h] BYREF
  _BYTE v22[8]; // [esp+74h] [ebp+2Ah] BYREF
  _BYTE v23[8]; // [esp+7Ch] [ebp+32h] BYREF
  int v24; // [esp+84h] [ebp+3Ah]
  int v25; // [esp+88h] [ebp+3Eh]
  int v26; // [esp+8Ch] [ebp+42h]
  int i; // [esp+90h] [ebp+46h]
  int v28; // [esp+94h] [ebp+4Ah]
  int v29; // [esp+98h] [ebp+4Eh]
  int v30; // [esp+9Ch] [ebp+52h]
  int v31; // [esp+A0h] [ebp+56h]
  int v32; // [esp+A4h] [ebp+5Ah]
  int v33; // [esp+A8h] [ebp+5Eh]
  int v34; // [esp+ACh] [ebp+62h]
  int v35; // [esp+B0h] [ebp+66h]
  int v36; // [esp+B4h] [ebp+6Ah]
  int v37; // [esp+B8h] [ebp+6Eh]
  int v38; // [esp+BCh] [ebp+72h]
  _BYTE v39[4]; // [esp+C0h] [ebp+76h] BYREF
  char v40[4]; // [esp+C4h] [ebp+7Ah] BYREF
  char v41[4]; // [esp+C8h] [ebp+7Eh] BYREF

  v29 = 4;
  LOWORD(a2) = *(_WORD *)(netScreenState_192680 + 243);
  v38 = 0;
  v28 = a2;
  LOWORD(a2) = *(_WORD *)(netScreenState_192680 + 245);
  ++*(_BYTE *)(netScreenState_192680 + 490);
  v37 = a2;
  v34 = a2;
  if ( word_19994C )
  {
    SetPageOff_124D41();
    byte_199F37 = 1;
    Fill_128C32(0, 0, 639, 479, 0);
    DrawMainScreen_84E9D();
    word_19994C = 0;
    *(_BYTE *)(netScreenState_192680 + 480) = 1;
  }
  v2 = 0;
  for ( *(_DWORD *)(netScreenState_192680 + 35) = LbxCacheLoad_127C27((int)aMultigmLbx, 42, lbxCachePool_193174);
        ;
        FlicDraw_12A478(v28, v37, *(_DWORD *)(netScreenState_192680 + 35)) )
  {
    v3 = *(uint8_t *)(netScreenState_192680 + 490);
    if ( v2 >= v3 )
      break;
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 35), v2++);
  }
  if ( v3 >= *(int16_t *)(*(_DWORD *)(netScreenState_192680 + 35) + 6) )
    *(_BYTE *)(netScreenState_192680 + 490) = 0;
  v4 = *(_DWORD *)(netScreenState_192680 + 35);
  LOWORD(v4) = *(_WORD *)(v4 + 2);
  v34 += v4;
  v5 = LbxCacheLoad_127C27((int)aMultigmLbx, 43, lbxCachePool_193174);
  v6 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 39) = v5;
  if ( *(_BYTE *)(v6 + 480) )
  {
    v7 = v5;
    v5 = (int16_t)v34;
    FlicDraw_12A478(v28, v34, v7);
  }
  LOWORD(v5) = *(_WORD *)(*(_DWORD *)(netScreenState_192680 + 39) + 2);
  v34 += v5;
  v33 = v34;
  if ( *(_BYTE *)(netScreenState_192680 + 480) )
  {
    v8 = LbxCacheLoad_127C27((int)aMultigmLbx, 40, lbxCachePool_193174);
    *(_DWORD *)(netScreenState_192680 + 31) = v8;
    FlicDraw_12A478(v28, v34, v8);
  }
  for ( i = 0; (int16_t)i < numPlayers_199998; ++i )
  {
    v24 = (int16_t)i;
    sub_F30B9(i, v40, v41, v39);
    byte_199F34 = v41[0] + 1;
    v25 = (int16_t)v29;
    qmemcpy(v21, BuildColorRamp_8E5C5(v29, (uint8_t)v40[0] + 1, v39[0] + 2), sizeof(v21));
    byte_199F34 = v41[0];
    qmemcpy(v22, BuildColorRamp_8E5C5(v25, (uint8_t)v40[0], v39[0]), sizeof(v22));
    byte_199F34 = v41[0] + 3;
    qmemcpy(v20, BuildColorRamp_8E5C5(v25, (uint8_t)v40[0] + 1, v39[0] + 4), sizeof(v20));
    v9 = 3753 * v24 + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v9 + 40) == 100 && !*(_BYTE *)(v9 + 36) )
    {
      v10 = *(int16_t *)(netScreenState_192680 + 243) + 92 + 294 * (v24 % 2);
      v11 = 36 * (v24 / 2) + 63 + *(int16_t *)(netScreenState_192680 + 245);
      v12 = i;
      if ( byte_1AAF7E[v24] )
      {
        sub_F2742(v24);
        v13 = v22;
      }
      else
      {
        sub_F27B7(v24, v38, 1);
        v13 = v21;
      }
      SetFontStyle_120BB5(4, (int)v13);
      SetFontCharSpacing_120E8C(1);
      v14 = v11 + (29 - GetFontHeight_122259()) / 2;
      Print_1212B3(v10, v14, (uint8_t*)players_197F98 + 3753 * v12 + 1);
      if ( (int16_t)GetStringWidth_12066F((uint8_t*)players_197F98 + 3753 * (int16_t)i + 1) < 152 )
      {
        v15 = GetPlayerNameStr_78477(v12);
        PrintRight_1210B7(v10 + 205, v14, (int)v15);
      }
      ++v38;
    }
  }
  v36 = v28 + 24;
  v32 = 0;
  v35 = v34 + 14;
  while ( (int16_t)v32 < *(_DWORD *)(dword_1AA250 + 1148) )
  {
    v26 = 82 * (int16_t)v32;
    v30 = v36;
    v16 = *(uint8_t *)(v26 + dword_1AA250);
    v31 = v35;
    if ( v16 >= 8 )
    {
      byte_199F34 = 16;
      qmemcpy(v23, BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 12, 23), sizeof(v23));
      SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v23);
      sprintf(v19, "( GNN )  %s", (char *)(v26 + dword_1AA250 + 1));
    }
    else
    {
      v25 = v16;
      sub_F30B9(v16, v40, v41, v39);
      byte_199F34 = v41[0] + 1;
      qmemcpy(
        v21,
        BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), (uint8_t)v40[0] + 1, v39[0] + 2),
        sizeof(v21));
      SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v21);
      sprintf(v19, "(%s)  %s", (char *)((uint8_t*)players_197F98 + 3753 * v25 + 1), (char *)(v26 + dword_1AA250 + 1));
    }
    if ( !(_WORD)v32 )
    {
      SetWindow_128AB6(v30, v31, v30 + 570, (int16_t)(v31 + 11));
      EnableClipping_12B634();
      v17 = LbxCacheLoad_127C27((int)aMultigmLbx, 40, lbxCachePool_193174);
      *(_DWORD *)(netScreenState_192680 + 31) = v17;
      FlicDraw_12A478(v28, v33, v17);
      DisableClipping_12B65C();
      ResetWindow_128BE7();
    }
    v35 += 12;
    ++v32;
    Print_1212B3(v30, v31, (int)v19);
  }
  v18 = sprintf(v19, "(%s)  ", (char *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 1));
  sub_F30B9(currentPlayer_19999C, (char *)HIDWORD(v18), v41, v39);
  qmemcpy(v21, BuildColorRamp_8E5C5(v29, (uint8_t)v40[0] + 1, v39[0] + 2), sizeof(v21));
  byte_199F34 = v41[0];
  SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v21);
  Print_1212B3(v28 + 25, *(_WORD *)(netScreenState_192680 + 191) + v37 + 190, (int)v19);
  if ( *(_BYTE *)(netScreenState_192680 + 480) )
  {
    CopyOffToBack_124DEC();
    sub_124C08();
  }
  *(_BYTE *)(netScreenState_192680 + 480) = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xF5204 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19994C: using guessed type int16_t word_19994C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F34: using guessed type char byte_199F34;
// 199F37: using guessed type char byte_199F37;
// 1AA250: using guessed type int dword_1AA250;


//----- (000F166E) --------------------------------------------------------
void DrawConfirmStartNetGame_F166E()
{
  int16_t v0; // di
  int16_t v1; // cx
  int v2; // eax
  int v3; // edx
  int v4; // eax
  int16_t v5; // si
  int16_t v6; // bx
  int16_t v7; // cx
  int16_t v8; // si
  int v9; // eax
  _BYTE *v10; // ebx
  int16_t v11; // si
  _BYTE *v12; // eax
  int v13 = 0; // edx
  int16_t v14; // ax
  char *v15; // edx
  int v16; // eax
  int v17; // edx
  int16_t v18; // bx
  int16_t v19; // cx
  int16_t v20; // dx
  int v21; // eax
  int16_t *v22; // eax
  _BYTE v23[100]; // [esp+0h] [ebp-1Ah] BYREF
  char v24[8]; // [esp+64h] [ebp+4Ah] BYREF
  char v25[8]; // [esp+6Ch] [ebp+52h] BYREF
  char v26[8]; // [esp+74h] [ebp+5Ah] BYREF
  int v27; // [esp+7Ch] [ebp+62h]
  _BYTE *v28; // [esp+80h] [ebp+66h]
  int v29; // [esp+84h] [ebp+6Ah]
  int v30; // [esp+88h] [ebp+6Eh]
  int v31; // [esp+8Ch] [ebp+72h]
  char v32; // [esp+90h] [ebp+76h]
  char v33; // [esp+94h] [ebp+7Ah]
  char v34; // [esp+98h] [ebp+7Eh]

  v29 = 0;
  v0 = *(_WORD *)(netScreenState_192680 + 243);
  v1 = *(_WORD *)(netScreenState_192680 + 245);
  if ( *(_BYTE *)(netScreenState_192680 + 480) )
  {
    SetPageOff_124D41();
    v2 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
    *(_DWORD *)(netScreenState_192680 + 15) = v2;
    FlicDraw_12A478(0, 0, v2);
    CopyOffToBack_124DEC();
    sub_124C08();
    *(_BYTE *)(netScreenState_192680 + 480) = 0;
  }
  v3 = LbxCacheLoad_127C27((int)aMultigmLbx, 27, lbxCachePool_193174);
  v4 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 35) = v3;
  v5 = 0;
  ++*(_BYTE *)(v4 + 490);
  while ( 1 )
  {
    v6 = *(uint8_t *)(netScreenState_192680 + 490);
    if ( v5 >= v6 )
      break;
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 35), v5++);
    FlicDraw_12A478(v0, v1, *(_DWORD *)(netScreenState_192680 + 35));
  }
  if ( v6 >= *(int16_t *)(*(_DWORD *)(netScreenState_192680 + 35) + 6) )
    *(_BYTE *)(netScreenState_192680 + 490) = 0;
  v7 = *(_WORD *)(*(_DWORD *)(netScreenState_192680 + 35) + 2) + v1;
  v8 = 0;
  *(_DWORD *)(netScreenState_192680 + 39) = LbxCacheLoad_127C27((int)aMultigmLbx, 28, lbxCachePool_193174);
  while ( *(int16_t *)(netScreenState_192680 + 481) - 1 > v8 )
  {
    FlicDraw_12A478(v0, v7, *(_DWORD *)(netScreenState_192680 + 39));
    ++v8;
    v7 += *(_WORD *)(*(_DWORD *)(netScreenState_192680 + 39) + 2);
  }
  v9 = LbxCacheLoad_127C27((int)aMultigmLbx, 29, lbxCachePool_193174);
  HIWORD(v10) = HIWORD(v9);
  *(_DWORD *)(netScreenState_192680 + 43) = v9;
  FlicDraw_12A478(v0, v7, v9);
  v11 = 0;
  v30 = 36 * v29 + 64;
  while ( v11 < numPlayers_199998 )
  {
    v12 = (_BYTE *)(3753 * v11 + (uint8_t*)players_197F98);
    if ( v12[40] == 100 && !v12[36] )
    {
      HIWORD(v13) = HIWORD(netScreenState_192680);
      LOWORD(v10) = *(_WORD *)(netScreenState_192680 + 243);
      v14 = (uint8_t)v12[38];
      LOWORD(v13) = *(_WORD *)(netScreenState_192680 + 245);
      v28 = v10 + 106;
      v31 = v30 + v13;
      sub_F3119(v14, v26, v24, v25);
      if ( *(_BYTE *)(v11 + netScreenState_192680 + 260) )
      {
        v15 = v24;
        v16 = *(uint8_t *)(netScreenState_192680 + 270);
        v32 = 0;
      }
      else
      {
        v17 = netScreenState_192680 + 2 * v11;
        v18 = *(_WORD *)(netScreenState_192680 + 257);
        v32 = 1;
        if ( v18 == *(_WORD *)(v17 + 187) || v18 == *(_WORD *)(v17 + 167) )
        {
          v19 = (uint8_t)v26[0];
          v33 = v26[0] + 5;
          v20 = 1;
          v34 = v26[0] + 1;
          do
          {
            v26[v20] += *(_BYTE *)(netScreenState_192680 + 488);
            if ( (uint8_t)v26[v20] < v19 + 1 )
              v26[v20] = v34;
            v27 = (uint8_t)v26[v20];
            if ( v19 + 5 < v27 )
              v26[v20] = v33;
            ++v20;
          }
          while ( v20 < 8 );
          v21 = netScreenState_192680;
          *(_BYTE *)(netScreenState_192680 + 488) += *(_BYTE *)(netScreenState_192680 + 489);
          if ( *(char *)(v21 + 488) < 2 )
          {
            if ( *(char *)(v21 + 488) <= -1 )
            {
              *(_BYTE *)(v21 + 488) = -1;
              *(_BYTE *)(v21 + 489) = 1;
            }
          }
          else
          {
            *(_BYTE *)(v21 + 488) = 2;
            *(_BYTE *)(v21 + 489) = -1;
          }
        }
        v15 = v26;
        v16 = *(uint8_t *)(netScreenState_192680 + 270);
      }
      SetFontStyle_120BB5(v16, (int)v15);
      v22 = GetPlayerNameStr_78477(v11);
      sprintf(v23, "%s (%s)", (char *)((uint8_t*)players_197F98 + 3753 * v11 + 1), (char *)v22);
      v10 = v23;
      v31 = (int16_t)v31 + (29 - GetFontHeight_122259()) / 2;
      Print_1212B3((int16_t)v28, v31, (int)v23);
      if ( v32 )
      {
        HIWORD(v10) = 0;
        sub_F27B7(v11, v29, 0);
      }
      v30 += 36;
      ++v29;
    }
    ++v11;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xF1662 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000F19C7) --------------------------------------------------------
int sub_F19C7()
{
  int v0; // eax
  int v1; // eax
  int v2; // ebx
  int v3; // edx
  int16_t v4; // cx
  int result; // eax
  int16_t v6; // bx

  SetPageOff_124D41();
  if ( GetFadeStart_C5BB0() <= 0 )
  {
    if ( *(_BYTE *)(netScreenState_192680 + 480) )
    {
      Fill_128C32(0, 0, 639, 479, 0);
      v1 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
      *(_DWORD *)(netScreenState_192680 + 15) = v1;
      FlicDraw_12A478(0, 0, v1);
      CopyOffToBack_124DEC();
      sub_124C08();
      *(_BYTE *)(netScreenState_192680 + 480) = 0;
    }
  }
  else
  {
    Fill_128C32(0, 0, 639, 479, 0);
    v0 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
    *(_DWORD *)(netScreenState_192680 + 15) = v0;
    FlicDraw_12A478(0, 0, v0);
  }
  v2 = lbxCachePool_193174;
  v3 = *(int16_t *)(netScreenState_192680 + 241);
  ++*(_BYTE *)(netScreenState_192680 + 490);
  v4 = 0;
  for ( *(_DWORD *)(netScreenState_192680 + 47) = LbxCacheLoad_127C27((int)aMultigmLbx, v3, v2);
        ;
        FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243), *(_WORD *)(netScreenState_192680 + 245), *(_DWORD *)(netScreenState_192680 + 47)) )
  {
    result = netScreenState_192680;
    v6 = *(uint8_t *)(netScreenState_192680 + 490);
    if ( v4 >= v6 )
      break;
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 47), v4++);
  }
  if ( v6 >= *(int16_t *)(*(_DWORD *)(netScreenState_192680 + 47) + 6) )
    *(_BYTE *)(netScreenState_192680 + 490) = 0;
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F1AF4) --------------------------------------------------------
void sub_F1AF4()
{
  int v0; // edx
  int v1; // edx
  int v2; // eax
  int v3; // ebx
  _BYTE *v4; // edi
  int v5; // ebx
  char *v6; // eax
  int v7 = 0; // edx
  int v8; // edx
  char *v9; // esi
  int v10; // eax
  int16_t v11; // ax
  char v12[100]; // [esp+0h] [ebp-2h] BYREF
  _BYTE v13[8]; // [esp+64h] [ebp+62h] BYREF
  _BYTE *v14; // [esp+6Ch] [ebp+6Ah]
  int v15; // [esp+70h] [ebp+6Eh]
  int v16; // [esp+74h] [ebp+72h]
  int v17; // [esp+78h] [ebp+76h]
  int v18; // [esp+7Ch] [ebp+7Ah]
  char v19; // [esp+80h] [ebp+7Eh]

  if ( sub_139659() >= 10 )
    v0 = 10;
  else
    v0 = sub_139659();
  v16 = v0;
  v1 = LbxCacheLoad_127C27((int)aMultigmLbx, 41, lbxCachePool_193174);
  v2 = netScreenState_192680;
  v18 = 0;
  *(_DWORD *)(netScreenState_192680 + 27) = v1;
  v3 = v1;
  LOWORD(v1) = *(_WORD *)(v2 + 245);
  LOWORD(v2) = *(_WORD *)(v2 + 243);
  v17 = 67;
  FlicDraw_12A478(v2, v1, v3);
  qmemcpy(&unk_1BB598, &unk_183580, 0x40u);
  v4 = &unk_1BB598;
  while ( (int16_t)v18 < (int16_t)v16 )
  {
    v5 = (int16_t)v18;
    v19 = 0;
    v6 = sub_13968A((int16_t)v18);
    if ( *v6 )
    {
      HIWORD(v7) = HIWORD(netScreenState_192680);
      LOWORD(v4) = *(_WORD *)(netScreenState_192680 + 243);
      LOWORD(v7) = *(_WORD *)(netScreenState_192680 + 245);
      v14 = v4 + 38;
      v8 = v17 + v7;
      strcpy(v12, v6);
      v15 = v8;
      if ( *(_WORD *)(netScreenState_192680 + 257) == *(_WORD *)(netScreenState_192680 + 2 * v5 + 167) )
      {
        byte_199F34 = -105;
        v9 = BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 145, 153);
        v19 = 1;
      }
      else
      {
        byte_199F34 = -107;
        v9 = BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 145, 151);
      }
      qmemcpy(v13, v9, sizeof(v13));
      v4 = v13;
      SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v13);
      if ( v19 )
      {
        sub_8F7DF(*(char *)(netScreenState_192680 + 488));
        v10 = netScreenState_192680;
        if ( *(char *)(netScreenState_192680 + 488) < 4 )
        {
          if ( *(char *)(netScreenState_192680 + 488) <= -3 )
          {
            *(_BYTE *)(netScreenState_192680 + 488) = -3;
            *(_BYTE *)(v10 + 489) = 1;
          }
        }
        else
        {
          *(_BYTE *)(netScreenState_192680 + 488) = 4;
          *(_BYTE *)(v10 + 489) = -1;
        }
        *(_BYTE *)(netScreenState_192680 + 488) += *(_BYTE *)(netScreenState_192680 + 489);
      }
      v11 = GetFontHeight_122259();
      Print_1212B3((_WORD)v14 + 9, v15 + (22 - v11) / 2, (int)v12);
    }
    v17 += 27;
    ++v18;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xF1662 je epilog funkce */
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199F34: using guessed type char byte_199F34;


//----- (000F1CE6) --------------------------------------------------------
int DrawNetSaveSlots_F1CE6()
{
  int v0; // ebx
  int v1; // eax
  int v2; // edx
  int v3; // ebx
  int v4; // edx
  int16_t v5; // ax
  int v6 = 0; // eax
  char v7; // dl
  int v8; // eax
  int v9; // kr00_4
  int v10; // eax
  int16_t v11; // bx
  int v12; // edx
  char *v13; // eax
  int16_t v14; // cx
  int16_t v15; // dx
  int16_t v16; // ax
  int result; // eax
  uint8_t v18; // dl
  int v19; // ebx
  int16_t v20; // dx
  _BYTE v21[28]; // [esp+0h] [ebp-5Ch] BYREF
  _BYTE v22[28]; // [esp+1Ch] [ebp-40h] BYREF
  _BYTE v23[8]; // [esp+38h] [ebp-24h] BYREF
  int v24; // [esp+40h] [ebp-1Ch]
  int v25; // [esp+44h] [ebp-18h]
  int v26; // [esp+48h] [ebp-14h]
  int v27; // [esp+4Ch] [ebp-10h]
  int v28; // [esp+50h] [ebp-Ch]
  int v29; // [esp+54h] [ebp-8h]
  char v30; // [esp+58h] [ebp-4h]

  if ( *(_BYTE *)(netScreenState_192680 + 480) || word_19994C )
  {
    v0 = lbxCachePool_193174;
    *(_BYTE *)(netScreenState_192680 + 480) = 0;
    word_19994C = 0;
    v1 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, v0);
    *(_DWORD *)(netScreenState_192680 + 15) = v1;
    FlicDraw_12A478(0, 0, v1);
    CopyOffToBack_124DEC();
  }
  if ( (uint8_t)gameMode_199F3A < 2u )
  {
    if ( gameMode_199F3A != 1 )
      goto LABEL_14;
    v2 = 255;
  }
  else if ( (uint8_t)gameMode_199F3A <= 2u )
  {
    v2 = 18;
  }
  else
  {
    if ( gameMode_199F3A != 3 )
      goto LABEL_14;
    v2 = 254;
  }
  *(_DWORD *)(netScreenState_192680 + 27) = LbxCacheLoad_127C27((int)aMultigmLbx, v2, lbxCachePool_193174);
LABEL_14:
  v29 = 0;
  v25 = 64;
  v3 = *(_DWORD *)(netScreenState_192680 + 27);
  v4 = *(int16_t *)(netScreenState_192680 + 245);
  v5 = *(_WORD *)(netScreenState_192680 + 243);
  v26 = 0;
  FlicDraw_12A478(v5, v4, v3);
  qmemcpy(&unk_1BB598, &unk_183580, 0x40u);
  do
  {
    HIWORD(v6) = HIWORD(netScreenState_192680);
    LOWORD(v4) = *(_WORD *)(netScreenState_192680 + 243);
    LOWORD(v6) = *(_WORD *)(netScreenState_192680 + 245);
    v28 = v25 + v6 + 2;
    v24 = (int16_t)v29;
    v27 = v4 + 38;
    sub_80658(&saveSlotInfo_199699[1 + (int16_t)v29]);
    qmemcpy(v22, (void *)((int16_t)v26 + dword_192688), 0x19u);
    qmemcpy(v21, (void *)((int16_t)v26 + dword_19268C), 0x19u);
    qmemcpy(v23, BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 144, 147), sizeof(v23));
    v30 = 0;
    if ( *(_BYTE *)(v24 + netScreenState_192680 + 203) )
    {
      if ( *(_WORD *)(netScreenState_192680 + 257) == *(_WORD *)(netScreenState_192680 + 2 * v24 + 167) )
      {
        qmemcpy(v23, BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 144, 153), sizeof(v23));
        v7 = *(_BYTE *)(netScreenState_192680 + 489);
        v30 = 1;
        *(_BYTE *)(netScreenState_192680 + 488) += v7;
      }
      else
      {
        qmemcpy(v23, BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 144, 151), sizeof(v23));
      }
    }
    SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v23);
    if ( v30 )
    {
      sub_8F7DF(*(char *)(netScreenState_192680 + 488));
      v8 = netScreenState_192680;
      if ( *(char *)(netScreenState_192680 + 488) < 4 )
      {
        if ( *(char *)(netScreenState_192680 + 488) <= -2 )
        {
          *(_BYTE *)(netScreenState_192680 + 488) = -2;
          *(_BYTE *)(v8 + 489) = 1;
        }
      }
      else
      {
        *(_BYTE *)(netScreenState_192680 + 488) = 4;
        *(_BYTE *)(v8 + 489) = -1;
      }
      *(_BYTE *)(netScreenState_192680 + 488) += *(_BYTE *)(netScreenState_192680 + 489);
    }
    v9 = 22 - GetFontHeight_122259();
    v10 = 37 * (int16_t)v29;
    v11 = v27 + 9;
    v12 = v28 + v9 / 2;
    if (saveSlotInfo_199699[1 + v10/37].name[0])
      v13 = &saveSlotInfo_199699[1 + v10/37];
    else
      v13 = GetHString_7A990(0x184u);
    Print_1212B3(v11, v12, (int)v13);
    SetFontStyle_120BB5(1, (int)v23);
    v14 = v27 + 243;
    Print_1212B3(v27 + 243, v28, (int)v22);
    v15 = v28 + 2;
    v16 = GetFontHeight_122259();
    Print_1212B3(v14, v15 + v16, (int)v21);
    v4 = (int16_t)v29;
    result = 37 * (int16_t)v29;
    if (saveSlotInfo_199699[1 + result/37].name[0])
    {
      v18 = *(_BYTE *)((int16_t)v29 + netScreenState_192680 + 203);
      result = 0;
      if ( v18 )
      {
        if ( v18 <= 1u )
        {
          result = 259;
        }
        else if ( v18 <= 3u )
        {
          result = 260;
        }
      }
      else
      {
        result = 258;
      }
      if ( (int16_t)result > 0 )
      {
        v19 = LbxCacheLoad_127C27((int)off_17CF22, (int16_t)result, lbxCachePool_193174);
        v20 = v28 + 2;
        v4 = (int16_t)(v20 + GetFontHeight_122259());
        result = FlicDraw_12A478(v27 + 380, v4, v19);
      }
    }
    v25 += 27;
    ++v29;
    v26 += 25;
  }
  while ( (int16_t)v29 < 10 );
  return result;
}
// 17CF22: using guessed type char *off_17CF22;
// 192680: using guessed type int netScreenState_192680;
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (000F2082) --------------------------------------------------------
int DrawNetLoadGameScreen_F2082()
{
  int v0; // edx
  int v1; // eax

  v0 = LbxCacheLoad_127C27((int)aMultigmLbx, 1, lbxCachePool_193174);
  v1 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 19) = v0;
  FlicDraw_12A478(*(_WORD *)(v1 + 243), *(_WORD *)(v1 + 245), v0);
  FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 95), *(int16_t *)(netScreenState_192680 + 247));
  FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243) + 59, *(_WORD *)(netScreenState_192680 + 245) + 91, *(_DWORD *)(netScreenState_192680 + 95));
  FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 99), *(int16_t *)(netScreenState_192680 + 249));
  FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243) + 59, *(_WORD *)(netScreenState_192680 + 245) + 122, *(_DWORD *)(netScreenState_192680 + 99));
  FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 103), *(int16_t *)(netScreenState_192680 + 251));
  FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243) + 59, *(_WORD *)(netScreenState_192680 + 245) + 155, *(_DWORD *)(netScreenState_192680 + 103));
  FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 107), *(int16_t *)(netScreenState_192680 + 253));
  FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243) + 59, *(_WORD *)(netScreenState_192680 + 245) + 187, *(_DWORD *)(netScreenState_192680 + 107));
  return sub_F21B2();
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F21B2) --------------------------------------------------------
int sub_F21B2()
{
  int16_t v0; // cx
  int16_t v1; // si
  int result; // eax

  v0 = *(_WORD *)(netScreenState_192680 + 243);
  v1 = *(_WORD *)(netScreenState_192680 + 245);
  if ( *(int16_t *)(netScreenState_192680 + 227) == -1000 )
  {
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 123), 2);
    FlicDraw_12A478(v0 + 269, v1 + 91, *(_DWORD *)(netScreenState_192680 + 123));
  }
  if ( *(int16_t *)(netScreenState_192680 + 229) == -1000 )
  {
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 127), 2);
    FlicDraw_12A478(v0 + 269, v1 + 122, *(_DWORD *)(netScreenState_192680 + 127));
  }
  if ( *(int16_t *)(netScreenState_192680 + 231) == -1000 )
  {
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 131), 2);
    FlicDraw_12A478(v0 + 269, v1 + 155, *(_DWORD *)(netScreenState_192680 + 131));
  }
  result = netScreenState_192680;
  if ( *(int16_t *)(netScreenState_192680 + 233) == -1000 )
  {
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 135), 2);
    return FlicDraw_12A478(v0 + 269, v1 + 187, *(_DWORD *)(netScreenState_192680 + 135));
  }
  return result;
}
// 192680: using guessed type int netScreenState_192680;


//----- (000F22D5) --------------------------------------------------------
void sub_F22D5(int a1, int a2)
{
  int v2 = 0; // eax
  int v3; // eax
  int v4; // eax
  int16_t v5; // cx
  uint16_t v6; // ax
  char *v7; // eax
  int16_t v8; // ax
  int v9; // edi
  int v10; // esi
  int v11; // edi
  int v12; // edx
  int v13; // esi
  int v14; // ecx
  int v15; // eax
  int v16; // eax
  int64_t v17; // rax
  int v18; // ecx
  int v19; // eax
  int v20; // eax
  int16_t v21; // dx
  char *v22; // ebx
  _BYTE v23[120]; // [esp+0h] [ebp-32h] BYREF
  _BYTE v24[8]; // [esp+78h] [ebp+46h] BYREF
  int v25; // [esp+80h] [ebp+4Eh]
  int v26; // [esp+84h] [ebp+52h]
  int v27; // [esp+88h] [ebp+56h]
  int v28; // [esp+8Ch] [ebp+5Ah]
  int v29; // [esp+90h] [ebp+5Eh]
  int v30; // [esp+94h] [ebp+62h]
  int v31; // [esp+98h] [ebp+66h]
  int v32; // [esp+9Ch] [ebp+6Ah]
  int v33; // [esp+A0h] [ebp+6Eh]
  int v34; // [esp+A4h] [ebp+72h]
  int v35; // [esp+A8h] [ebp+76h]
  int v36; // [esp+ACh] [ebp+7Ah]
  int v37; // [esp+B0h] [ebp+7Eh]

  HIWORD(v2) = HIWORD(netScreenState_192680);
  LOWORD(a2) = *(_WORD *)(netScreenState_192680 + 243);
  LOWORD(v2) = *(_WORD *)(netScreenState_192680 + 245);
  v34 = a2;
  v33 = v2;
  SetPageOff_124D41();
  v3 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v3;
  FlicDraw_12A478(0, 0, v3);
  v4 = LbxCacheLoad_127C27((int)aMultigmLbx, 32, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 47) = v4;
  FlicDraw_12A478(v34, v33, v4);
  qmemcpy(&unk_1BB598, &unk_183580, 0x40u);
  byte_199F34 = -106;
  qmemcpy(v24, BuildColorRamp_8E5C5(4u, 146, 152), sizeof(v24));
  SetFontStyle_120BB5(4, (int)v24);
  sprintf(v23, "COM%d", dword_1AAEC4 + 1);
  v5 = v33 + 63;
  Print_1212B3(v34 + 130, v33 + 63, (int)v23);
  SetFontStyle_120BB5(4, (int)v24);
  sprintf(v23, "%ld", dword_1AAEC8);
  Print_1212B3(v34 + 300, v5, (int)v23);
  if ( byte_1AAF57 )
    v6 = 247;
  else
    v6 = 248;
  v7 = GetHString_7A990(v6);
  sprintf(v23, "%s", v7);
  FitFontToWidth_8FDA1((int)v23, (int)v24, 3, 2, 0, 77, 0);
  v8 = GetFontStyle_8F64C();
  v9 = v33;
  v10 = v33;
  PrintCentered_1210FD(v34 + 339, v33 + 158 + 5 - v8, (int)v23);
  v11 = v9 + 93;
  SetFontStyle_120BB5(4, (int)v24);
  v12 = v33 + 81;
  v13 = v10 + 96;
  v27 = v33 + 81;
  if ( *(_WORD *)(netScreenState_192680 + 249) == 1 )
  {
    sub_F084F(netScreenState_192680, v12);
    v14 = v34;
    v32 = 0;
    v15 = LbxCacheLoad_127C27((int)aMultigmLbx, 38, lbxCachePool_193174);
    v14 += 143;
    *(_DWORD *)(netScreenState_192680 + 83) = v15;
    v29 = v11;
    FlicDraw_12A478(v14, v27, v15);
    v30 = v13;
    v37 = v14 + 27;
    v25 = v14 + 5;
    do
    {
      if ( *(_WORD *)(netScreenState_192680 + 257) == *(_WORD *)(netScreenState_192680 + 2 * (int16_t)v32 + 167) )
      {
        qmemcpy(v24, BuildColorRamp_8E5C5(3u, 146, 154), sizeof(v24));
        SetFontStyle_120BB5(3, (int)v24);
        v16 = LbxCacheLoad_127C27((int)aMultigmLbx, 39, lbxCachePool_193174);
        *(_DWORD *)(netScreenState_192680 + 87) = v16;
        FlicDraw_12A478(v25, v29, v16);
      }
      else
      {
        qmemcpy(v24, BuildColorRamp_8E5C5(3u, 146, 151), sizeof(v24));
        SetFontStyle_120BB5(3, (int)v24);
      }
      v29 += 15;
      v30 += 15;
      v17 = sprintf(v23, "COM%d", (int16_t)v32++ + 1);
      Print_1212B3(v37, (int16_t)(v30 - 15), (int)v23);   /* F25BF: var_20 before the add */
    }
    while ( (int16_t)v32 < 8 );
  }
  else if ( *(_WORD *)(netScreenState_192680 + 249) == 2 )
  {
    sub_F084F(netScreenState_192680, v12);
    v18 = v34;
    v31 = 0;
    v19 = LbxCacheLoad_127C27((int)aMultigmLbx, 38, lbxCachePool_193174);
    v28 = v11;
    v18 += 298;
    *(_DWORD *)(netScreenState_192680 + 83) = v19;
    FlicDraw_12A478(v18, v27, v19);
    v36 = v13;
    v35 = v18 + 68;
    v26 = v18 + 5;
    do
    {
      if ( *(_WORD *)(netScreenState_192680 + 257) == *(_WORD *)(netScreenState_192680 + 2 * (int16_t)v31 + 167) )
      {
        qmemcpy(v24, BuildColorRamp_8E5C5(3u, 146, 154), sizeof(v24));
        SetFontStyle_120BB5(3, (int)v24);
        v20 = LbxCacheLoad_127C27((int)aMultigmLbx, 39, lbxCachePool_193174);
        *(_DWORD *)(netScreenState_192680 + 87) = v20;
        FlicDraw_12A478(v26, v28, v20);
      }
      else
      {
        qmemcpy(v24, BuildColorRamp_8E5C5(3u, 146, 151), sizeof(v24));
        SetFontStyle_120BB5(3, (int)v24);
      }
      v21 = v36;
      v28 += 15;
      v36 += 15;
      v22 = &a1200[6 * (int16_t)v31++];
      PrintRight_1210B7(v35, v21, (int)v22);
    }
    while ( (int16_t)v31 < 8 );
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xF1662 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199F34: using guessed type char byte_199F34;
// 1AAEC4: using guessed type int dword_1AAEC4;
// 1AAEC8: using guessed type int dword_1AAEC8;
// 1AAF57: using guessed type char byte_1AAF57;


//----- (000F2742) --------------------------------------------------------
int sub_F2742( int a1)
{
  int v1; // esi
  int v2; // ecx
  int v3; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = *(int16_t *)(netScreenState_192680 + 243) + 40 + 294 * (a1 % 2);
  v2 = *(int16_t *)(netScreenState_192680 + 245) + 36 * (a1 / 2) + 65;
  v3 = LbxCacheLoad_127C27((int)aMultigmLbx, 45, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 147) = v3;
  return FlicDraw_12A478(v1, v2, v3);
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F27B7) --------------------------------------------------------
int sub_F27B7( int a1, int a2, int a3)
{
  int v4; // ebx
  int v5; // eax
  int16_t v6; // si
  int16_t v7; // ax
  int16_t v8; // di
  int16_t v9; // cx
  int v10; // ebx
  int16_t v11; // dx
  int16_t v12; // ax
  int v13; // esi
  int v14; // ecx
  int v16; // [esp+0h] [ebp-8h]
  int16_t v17; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = a1;
  v5 = 3753 * a1;
  v6 = *(uint8_t *)((uint8_t*)players_197F98 + v5 + 38);
  v7 = 8 * *(uint8_t *)((uint8_t*)players_197F98 + v5 + 37);
  v16 = 4 * v4;
  if ( a3 )
  {
    v17 = v6 + v7 + 150;
    v13 = *(int16_t *)(netScreenState_192680 + 243) + 40 + 294 * (v4 % 2);
    v14 = *(int16_t *)(netScreenState_192680 + 245) + 36 * (v4 / 2) + 65;
    v10 = LbxCacheLoad_127C27((int)aMultigmLbx, v17, lbxCachePool_193174);
    *(_DWORD *)(v16 + netScreenState_192680 + 51) = v10;
    v11 = v14;
    v12 = v13;
  }
  else
  {
    v8 = *(_WORD *)(netScreenState_192680 + 243);
    v9 = 36 * a2 + 65 + *(_WORD *)(netScreenState_192680 + 245);
    v10 = LbxCacheLoad_127C27((int)aMultigmLbx, (int16_t)(v7 + 46 + v6), lbxCachePool_193174);
    *(_DWORD *)(v16 + netScreenState_192680 + 51) = v10;
    v11 = v9;
    v12 = v8 + 40;
  }
  return FlicDraw_12A478(v12, v11, v10);
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000F28B4) --------------------------------------------------------
int sub_F28B4(int a1, int a2)
{
  int v2 = 0; // eax
  int v3; // eax
  int v4; // eax
  int16_t v5; // cx
  int result; // eax
  int v7; // ecx
  int v8; // esi
  int v9; // eax
  int v10; // eax
  int64_t v11; // rax
  int v12; // esi
  int v13; // ecx
  int v14; // eax
  int v15; // eax
  int16_t v16; // dx
  char *v17; // ebx
  _BYTE v18[20]; // [esp+0h] [ebp-4Ch] BYREF
  _BYTE v19[8]; // [esp+14h] [ebp-38h] BYREF
  int v20; // [esp+1Ch] [ebp-30h]
  int v21; // [esp+20h] [ebp-2Ch]
  int v22; // [esp+24h] [ebp-28h]
  int v23; // [esp+28h] [ebp-24h]
  int v24; // [esp+2Ch] [ebp-20h]
  int v25; // [esp+30h] [ebp-1Ch]
  int v26; // [esp+34h] [ebp-18h]
  int v27; // [esp+38h] [ebp-14h]
  int v28; // [esp+3Ch] [ebp-10h]
  int v29; // [esp+40h] [ebp-Ch]
  int v30; // [esp+44h] [ebp-8h]
  int v31; // [esp+48h] [ebp-4h]

  HIWORD(v2) = HIWORD(netScreenState_192680);
  LOWORD(a2) = *(_WORD *)(netScreenState_192680 + 243);
  LOWORD(v2) = *(_WORD *)(netScreenState_192680 + 245);
  v27 = a2;
  v26 = v2;
  SetPageOff_124D41();
  v3 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v3;
  FlicDraw_12A478(0, 0, v3);
  v4 = LbxCacheLoad_127C27((int)aMultigmLbx, 35, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 47) = v4;
  FlicDraw_12A478(v27, v26, v4);
  qmemcpy(&unk_1BB598, &unk_183580, 0x40u);
  byte_199F34 = -106;
  qmemcpy(v19, BuildColorRamp_8E5C5(4u, 146, 152), sizeof(v19));
  SetFontStyle_120BB5(4, (int)v19);
  sprintf(v18, "COM:%d", dword_1AAEC4 + 1);
  v5 = v26 + 83;
  Print_1212B3(v27 + 119, v26 + 83, (int)v18);
  sprintf(v18, "%ld", dword_1AAEC8);
  Print_1212B3(v27 + 293, v5, (int)v18);
  result = netScreenState_192680;
  if ( *(_WORD *)(netScreenState_192680 + 251) == 1 )
  {
    v7 = v27;
    v8 = v26;
    v9 = LbxCacheLoad_127C27((int)aMultigmLbx, 38, lbxCachePool_193174);
    v7 += 129;
    v8 += 101;
    *(_DWORD *)(netScreenState_192680 + 83) = v9;
    v29 = 0;
    FlicDraw_12A478(v7, v8, v9);
    v31 = v7 + 27;
    v20 = v7 + 5;
    v24 = v8 + 15;
    v25 = v8 + 18;
    do
    {
      if ( *(_WORD *)(netScreenState_192680 + 257) == *(_WORD *)(netScreenState_192680 + 2 * (int16_t)v29 + 167) )
      {
        qmemcpy(v19, BuildColorRamp_8E5C5(3u, 146, 154), sizeof(v19));
        SetFontStyle_120BB5(3, (int)v19);
        v10 = LbxCacheLoad_127C27((int)aMultigmLbx, 39, lbxCachePool_193174);
        *(_DWORD *)(netScreenState_192680 + 87) = v10;
        FlicDraw_12A478(v20, v24, v10);
      }
      else
      {
        qmemcpy(v19, BuildColorRamp_8E5C5(3u, 146, 151), sizeof(v19));
        SetFontStyle_120BB5(3, (int)v19);
      }
      v24 += 15;
      v25 += 15;
      v11 = sprintf(v18, "COM:%d", (int16_t)v29++ + 1);
      result = Print_1212B3(v31, (int16_t)(v25 - 15), (int)v18);   /* F2AFD: var_1C before the add */
    }
    while ( (int16_t)v29 < 8 );
  }
  else if ( *(_WORD *)(netScreenState_192680 + 251) == 2 )
  {
    v12 = v27;
    v13 = v26;
    v14 = LbxCacheLoad_127C27((int)aMultigmLbx, 38, lbxCachePool_193174);
    v12 += 295;
    v13 += 100;
    *(_DWORD *)(netScreenState_192680 + 83) = v14;
    v28 = 0;
    FlicDraw_12A478(v12, v13, v14);
    v21 = v12 + 68;
    v30 = v12 + 5;
    v22 = v13 + 18;
    v23 = v13 + 15;
    do
    {
      if ( *(_WORD *)(netScreenState_192680 + 257) == *(_WORD *)(netScreenState_192680 + 2 * (int16_t)v28 + 167) )
      {
        qmemcpy(v19, BuildColorRamp_8E5C5(3u, 146, 154), sizeof(v19));
        SetFontStyle_120BB5(3, (int)v19);
        v15 = LbxCacheLoad_127C27((int)aMultigmLbx, 39, lbxCachePool_193174);
        *(_DWORD *)(netScreenState_192680 + 87) = v15;
        FlicDraw_12A478(v30, v23, v15);
      }
      else
      {
        qmemcpy(v19, BuildColorRamp_8E5C5(3u, 146, 151), sizeof(v19));
        SetFontStyle_120BB5(3, (int)v19);
      }
      v16 = v22;
      v23 += 15;
      v22 += 15;
      v17 = &a1200[6 * (int16_t)v28++];
      result = PrintRight_1210B7(v21, v16, (int)v17);
    }
    while ( (int16_t)v28 < 8 );
  }
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199F34: using guessed type char byte_199F34;
// 1AAEC4: using guessed type int dword_1AAEC4;
// 1AAEC8: using guessed type int dword_1AAEC8;


//----- (000F2C8B) --------------------------------------------------------
int16_t *DrawNetBackground_F2C8B()
{
  int v0; // eax
  int v1; // ebx
  int v2; // edx
  int16_t v3; // cx
  int16_t v4; // bx
  int16_t *result; // eax
  _BYTE v6[8]; // [esp+0h] [ebp-8h] BYREF

  Fill_128C32(0, 0, 639, 479, 0);
  v0 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v0;
  FlicDraw_12A478(0, 0, v0);
  v1 = lbxCachePool_193174;
  v2 = *(int16_t *)(netScreenState_192680 + 241);
  ++*(_BYTE *)(netScreenState_192680 + 490);
  v3 = 0;
  for ( *(_DWORD *)(netScreenState_192680 + 47) = LbxCacheLoad_127C27((int)aMultigmLbx, v2, v1);
        ;
        FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243), *(_WORD *)(netScreenState_192680 + 245), *(_DWORD *)(netScreenState_192680 + 47)) )
  {
    v4 = *(uint8_t *)(netScreenState_192680 + 490);
    if ( v3 >= v4 )
      break;
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 47), v3++);
  }
  if ( v4 >= *(int16_t *)(*(_DWORD *)(netScreenState_192680 + 47) + 6) )
    *(_BYTE *)(netScreenState_192680 + 490) = 0;
  result = &textBuffer_18FF78;
  if ( &textBuffer_18FF78 && (_BYTE)textBuffer_18FF78 )
  {
    byte_199F34 = -14;
    qmemcpy(v6, BuildColorRamp_8E5C5(4u, 156, 248), sizeof(v6));
    SetFontStyle_120BB5(4, (int)v6);
    /* wave 184: F2DE0 jmp F2F44 */
    if ( *(_BYTE *)(netScreenState_192680 + 271) )
      Print_1212B3((int16_t)(*(_WORD *)(netScreenState_192680 + 243) + 121), (int16_t)(*(_WORD *)(netScreenState_192680 + 245) + 65), (int)&textBuffer_18FF78);
    else
      Print_1212B3((int16_t)(*(_WORD *)(netScreenState_192680 + 243) + 114), (int16_t)(*(_WORD *)(netScreenState_192680 + 245) + 66), (int)&textBuffer_18FF78);
  }
  return result;
}
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199F34: using guessed type char byte_199F34;


//----- (000F2DE5) --------------------------------------------------------
int sub_F2DE5()
{
  int v0; // eax
  int v1; // edx
  int v2; // eax
  int16_t v3; // cx
  int16_t v4; // bx
  int16_t i; // ax
  int16_t v6; // ax
  uint16_t v7; // ax
  char *v8; // eax
  int v10; // [esp-4h] [ebp-5Ch]
  _BYTE v11[80]; // [esp+0h] [ebp-58h] BYREF
  _BYTE v12[8]; // [esp+50h] [ebp-8h] BYREF

  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  v0 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v0;
  FlicDraw_12A478(0, 0, v0);
  v1 = LbxCacheLoad_127C27((int)aMultigmLbx, *(int16_t *)(netScreenState_192680 + 241), lbxCachePool_193174);
  v2 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 47) = v1;
  v3 = 0;
  ++*(_BYTE *)(v2 + 490);
  while ( 1 )
  {
    v4 = *(uint8_t *)(netScreenState_192680 + 490);
    if ( v3 >= v4 )
      break;
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 47), v3++);
    FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243), *(_WORD *)(netScreenState_192680 + 245), *(_DWORD *)(netScreenState_192680 + 47));
  }
  if ( v4 >= *(int16_t *)(*(_DWORD *)(netScreenState_192680 + 47) + 6) )
    *(_BYTE *)(netScreenState_192680 + 490) = 0;
  byte_199F34 = -14;
  qmemcpy(v12, BuildColorRamp_8E5C5(4u, 156, 248), sizeof(v12));
  for ( i = 0; i < numPlayers_199998; ++i )
    ;
  v6 = sub_139294(0);
  if ( v6 == 1 )
  {
    v10 = 1;
    v7 = 249;
  }
  else
  {
    v10 = v6;
    v7 = 250;
  }
  v8 = GetHString_7A990(v7);
  sprintf(v11, v8, v10);
  SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v12);
  return Print_1212B3(*(_WORD *)(netScreenState_192680 + 243) + 120, *(_WORD *)(netScreenState_192680 + 245) + 71, (int)v11);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199998: using guessed type int16_t numPlayers_199998;
// 199F34: using guessed type char byte_199F34;


//----- (000F2F4E) --------------------------------------------------------
void DrawRaceSetupWait_F2F4E()
{
  int v0; // eax
  int v1; // ebx
  int v2; // edx
  int v3; // eax
  int16_t v4; // cx
  int16_t v5; // bx
  int16_t i; // ax
  char *v7; // eax
  int v8; // [esp-8h] [ebp-78h]
  int v9; // [esp-4h] [ebp-74h]
  _BYTE v10[100]; // [esp+0h] [ebp-70h] BYREF
  _BYTE v11[8]; // [esp+64h] [ebp-Ch] BYREF
  int v12; // [esp+6Ch] [ebp-4h]

  byte_199F34 = -14;
  qmemcpy(v11, BuildColorRamp_8E5C5(4u, 156, 248), sizeof(v11));
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  v0 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v0;
  FlicDraw_12A478(0, 0, v0);
  v1 = lbxCachePool_193174;
  v2 = *(int16_t *)(netScreenState_192680 + 241);
  ++*(_BYTE *)(netScreenState_192680 + 490);
  v3 = LbxCacheLoad_127C27((int)aMultigmLbx, v2, v1);
  v12 = 0;
  v4 = 0;
  for ( *(_DWORD *)(netScreenState_192680 + 47) = v3;
        ;
        FlicDraw_12A478(*(_WORD *)(netScreenState_192680 + 243), *(_WORD *)(netScreenState_192680 + 245), *(_DWORD *)(netScreenState_192680 + 47)) )
  {
    v5 = *(uint8_t *)(netScreenState_192680 + 490);
    if ( v4 >= v5 )
      break;
    FlicSetFrame_12B753(*(_DWORD *)(netScreenState_192680 + 47), v4++);
  }
  if ( v5 >= *(int16_t *)(*(_DWORD *)(netScreenState_192680 + 47) + 6) )
    *(_BYTE *)(netScreenState_192680 + 490) = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( byte_1AAF60[i] )
      ++v12;
  }
  v9 = sub_139294(0);
  v8 = (int16_t)v12;
  v7 = GetHString_7A990(0xFBu);
  sprintf(v10, v7, v8, v9);
  SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v11);
  Print_1212B3((int16_t)(*(_WORD *)(netScreenState_192680 + 243) + 118), (int16_t)(*(_WORD *)(netScreenState_192680 + 245) + 73), (int)v10);   /* wave 184: F30B4 jmp F2F40 */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199998: using guessed type int16_t numPlayers_199998;
// 199F34: using guessed type char byte_199F34;


//----- (000F30B9) --------------------------------------------------------
char sub_F30B9( int a1, char *a2, _BYTE *a3, _BYTE *a4)
{
  int v4; // esi
  char result; // al
  int16_t v6; // si

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = 3753 * a1;
  result = (uint8_t*)players_197F98;
  v6 = *(uint8_t *)(v4 + (uint8_t*)players_197F98 + 38);
  *a2 = 0;
  *a3 = 0;
  *a4 = 0;
  if ( v6 == 3 )
  {
    *a2 = 10;
    *a3 = 14;
    *a4 = 23;
  }
  else if ( v6 == 4 )
  {
    *a2 = 59;
    *a3 = 60;
    *a4 = 61;
  }
  else
  {
    result = byte_10010[v6];
    *a2 = result;
    *a3 = result + 2;
    *a4 = byte_10010[v6] + 3;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000F3119) --------------------------------------------------------
char *sub_F3119( int a1, char *a2, char *a3, char *a4)
{
  int16_t v4; // ax
  char *result; // eax
  int16_t v6; // [esp+0h] [ebp-10h]
  int16_t v7; // [esp+Ch] [ebp-4h]

  v4 = 6 * a1;
  v7 = v4 + 112;
  v6 = v4 + 112;
  qmemcpy(a2, BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), v4 + 112, v4 + 116), 8u);
  qmemcpy(a3, BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), v6, v7 + 2), 8u);
  result = BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), v6, v7 + 5);
  qmemcpy(a4, result, 8u);
  return result;
}
// 192680: using guessed type int netScreenState_192680;


//----- (000F31BB) --------------------------------------------------------
int sub_F31BB()
{
  int v0; // eax
  char *v1; // esi
  int result; // eax
  int v3; // [esp+4h] [ebp-10h]
  int16_t v4; // [esp+8h] [ebp-Ch]
  int i; // [esp+Ch] [ebp-8h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= numPlayers_199998 )
      break;
    v0 = (uint8_t*)players_197F98 + 3753 * (int16_t)i;
    v3 = 8 * (int16_t)i;
    v4 = (uint8_t)byte_10010[*(uint8_t *)(v0 + 38)];
    if ( *(_BYTE *)(v0 + 38) == 3 )
    {
      byte_199F34 = 12;
      qmemcpy((void *)(netScreenState_192680 + 280 + v3), BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 10, 16), 8u);
      byte_199F34 = 8;
      qmemcpy((void *)(netScreenState_192680 + 408 + v3), BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 6, 12), 8u);
      byte_199F34 = 12;
      v1 = BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), 10, 16);
    }
    else
    {
      byte_199F34 = v4 + 2;
      qmemcpy((void *)(v3 + netScreenState_192680 + 280), BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), v4, v4 + 5), 8u);
      byte_199F34 = v4 + 1;
      qmemcpy((void *)(netScreenState_192680 + 408 + v3), BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), v4, v4 + 3), 8u);
      byte_199F34 = v4 + 2;
      v1 = BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), v4, v4 + 6);
    }
    qmemcpy((void *)(netScreenState_192680 + 344 + v3), v1, 8u);
  }
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199F34: using guessed type char byte_199F34;


//----- (000F33AE) --------------------------------------------------------
char sub_F33AE(int a1)
{
  char v2; // cl
  int16_t i; // dx
  uint8_t v4; // al

  v2 = 0;
  for ( i = 0; i < 10; ++i )
  {
    v4 = GetSaveGameType_11FCC(i);   /* wave 182: 0xF33CA */
    if ( v4 && v4 <= 3u )
    {
      v2 = 1;
      *(_BYTE *)(i + a1) = v4;
    }
    else
    {
      *(_BYTE *)(a1 + i) = 0;
    }
  }
  return v2;
}


//----- (000F33EE) --------------------------------------------------------
void sub_F33EE()
{
  int v0; // edi
  int16_t i; // si
  int v2; // eax
  int v3; // eax
  int16_t v4; // bx
  int16_t v5; // [esp+Ch] [ebp-8h]

  v5 = 64;
  v0 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v2 = (uint8_t*)players_197F98 + 3753 * i;
    if ( *(_BYTE *)(v2 + 40) == 100 )
    {
      if ( *(_BYTE *)(v2 + 36) )
      {
        v3 = netScreenState_192680;
        *(_WORD *)(netScreenState_192680 + 2 * i + 187) = -1000;
        *(_WORD *)(v3 + 2 * i + 167) = -1000;
      }
      else
      {
        v4 = v5 + *(_WORD *)(netScreenState_192680 + 245);
        if ( *(_BYTE *)(i + netScreenState_192680 + 272) == 1 || *(_BYTE *)(i + netScreenState_192680 + 272) == 2 )
        {
          v5 += 36;
          *(_WORD *)(netScreenState_192680 + 2 * i + 187) = AddHiddenField_11438B(
                                                     *(_WORD *)(netScreenState_192680 + 243) + 106,
                                                     v4,
                                                     *(_WORD *)(netScreenState_192680 + 243) + 435,
                                                     v4 + 29,
                                                     &unk_17A061,
                                                     41);
          sub_EFABA(i, v0++);
        }
      }
    }
  }
}
// 192680: using guessed type int netScreenState_192680;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000F34EA) --------------------------------------------------------
int DrawNetGameScreen_F34EA()
{
  int16_t v0; // si
  int16_t v1; // cx
  int v2; // eax
  int v3; // eax
  int16_t v4; // cx
  int16_t v5; // di
  int v6; // eax
  int v7; // esi
  int v8; // ecx
  char *v9; // ebx
  int16_t v10; // dx
  int16_t v11; // ax
  int v12; // esi
  int16_t v13; // dx
  int16_t v14; // ax
  char *v15; // esi
  int16_t v16; // dx
  char v17; // al
  int v18; // eax
  int v19; // eax
  int v20; // eax
  char *v21; // edx
  int result; // eax
  char v23[8]; // [esp+0h] [ebp-30h] BYREF
  char v24[8]; // [esp+8h] [ebp-28h] BYREF
  char v25[8]; // [esp+10h] [ebp-20h] BYREF
  int16_t v26; // [esp+18h] [ebp-18h]
  int16_t v27; // [esp+1Ch] [ebp-14h]
  int v28; // [esp+20h] [ebp-10h]
  int v29; // [esp+24h] [ebp-Ch]
  char v30; // [esp+28h] [ebp-8h]
  char v31; // [esp+2Ch] [ebp-4h]

  v0 = *(_WORD *)(netScreenState_192680 + 243);
  v1 = *(_WORD *)(netScreenState_192680 + 245);
  v26 = *(uint8_t *)(netScreenState_192680 + 270);
  v2 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v2;
  FlicDraw_12A478(0, 0, v2);
  v3 = LbxCacheLoad_127C27((int)aMultigmLbx, 19, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 35) = v3;
  FlicDraw_12A478(v0, v1, v3);
  v4 = *(_WORD *)(*(_DWORD *)(netScreenState_192680 + 35) + 2) + v1;
  v5 = 0;
  *(_DWORD *)(netScreenState_192680 + 39) = LbxCacheLoad_127C27((int)aMultigmLbx, 20, lbxCachePool_193174);
  while ( *(int16_t *)(netScreenState_192680 + 481) - 1 > v5 )
  {
    FlicDraw_12A478(v0, v4, *(_DWORD *)(netScreenState_192680 + 39));
    ++v5;
    v4 += *(_WORD *)(*(_DWORD *)(netScreenState_192680 + 39) + 2);
  }
  v6 = LbxCacheLoad_127C27((int)aMultigmLbx, 21, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 43) = v6;
  FlicDraw_12A478(v0, v4, v6);
  v28 = 0;
  v29 = 0;
  *(_BYTE *)(netScreenState_192680 + 270) = 4;
  do
  {
    v7 = (int16_t)v29;
    v8 = (int)v25;
    v9 = v23;
    sub_F3119(players_197F98[(int16_t)v29].color, v24, v23, v25);
    if ( *(_BYTE *)(v7 + netScreenState_192680 + 272) == 1 )
    {
      SetFontStyle_120BB5(4, (int)v23);
      v10 = v28;
      SetFontCharSpacing_120E8C(1);
      v11 = v7;
    }
    else
    {
      if ( *(_BYTE *)(v7 + netScreenState_192680 + 272) != 2 )
        goto LABEL_24;
      v9 = 0;
      sub_F27B7(v7, v28, 0);
      v12 = netScreenState_192680 + 2 * v7;
      v13 = *(_WORD *)(netScreenState_192680 + 257);
      if ( v13 == *(_WORD *)(v12 + 187) || v13 == *(_WORD *)(v12 + 167) )
      {
        v14 = 6 * players_197F98[(int16_t)v29].color;
        v27 = v14 + 112;
        v15 = BuildColorRamp_8E5C5(4u, v14 + 112, v14 + 115);
        v16 = 1;
        v31 = v27 + 5;
        v17 = v27 + 1;
        qmemcpy((void *)(netScreenState_192680 + 472), v15, 8u);
        v30 = v17;
        do
        {
          v18 = netScreenState_192680 + v16;
          *(_BYTE *)(v18 + 472) += *(_BYTE *)(netScreenState_192680 + 488);
          if ( *(uint8_t *)(v18 + 472) < v27 + 1 )
            *(_BYTE *)(v18 + 472) = v30;
          v19 = netScreenState_192680 + v16;
          v8 = *(uint8_t *)(v19 + 472);
          v9 = (char *)(v27 + 5);
          if ( v8 > (int)v9 )
          {
            LOBYTE(v9) = v31;
            *(_BYTE *)(v19 + 472) = v31;
          }
          ++v16;
        }
        while ( v16 < 8 );
        v20 = netScreenState_192680;
        *(_BYTE *)(netScreenState_192680 + 488) += *(_BYTE *)(netScreenState_192680 + 489);
        if ( *(char *)(v20 + 488) < 2 )
        {
          if ( *(char *)(v20 + 488) <= -2 )
          {
            *(_BYTE *)(v20 + 488) = -2;
            *(_BYTE *)(v20 + 489) = 1;
          }
        }
        else
        {
          *(_BYTE *)(v20 + 488) = 2;
          *(_BYTE *)(v20 + 489) = -1;
        }
        v21 = (char *)(netScreenState_192680 + 472);
      }
      else
      {
        v21 = v24;
      }
      SetFontStyle_120BB5(4, (int)v21);
      v10 = v28;
      SetFontCharSpacing_120E8C(1);
      v11 = v29;
    }
    ++v28;
    sub_F3A27(v11, v10, (int)v9, v8);
LABEL_24:
    ++v29;
  }
  while ( (int16_t)v29 < 8 );
  result = netScreenState_192680;
  *(_BYTE *)(netScreenState_192680 + 270) = v26;
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000F37FC) --------------------------------------------------------
int sub_F37FC()
{
  int result; // eax
  int16_t i; // dx
  int v2; // ebx
  uint8_t v3; // cl
  int v4; // ebx
  int v5; // ecx
  _DWORD v6[2]; // [esp+0h] [ebp-10h]
  int16_t v7; // [esp+8h] [ebp-8h]
  uint8_t v8; // [esp+Ch] [ebp-4h]

  result = 0;
  v6[0] = 33619968;
  v6[1] = 84214787;
  while ( (int16_t)result < numPlayers_199998 )
  {
    v7 = 6 * players_197F98[(int16_t)result].color + 112;
    for ( i = 0; i < 8; ++i )
    {
      if ( i )
      {
        v8 = *((_BYTE *)v6 + i) + v7;
        v3 = v8;
        *(_BYTE *)(netScreenState_192680 + 8 * (int16_t)result + i + 280) = v8;
        v4 = v7 + 1;
        v5 = v3 - 3;
        if ( v4 < v5 )
          LOBYTE(v4) = v5;
        *(_BYTE *)(i + netScreenState_192680 + 8 * (int16_t)result + 408) = v4;
      }
      else
      {
        v8 = LOBYTE(v6[0]) + v7;
        v2 = netScreenState_192680 + 8 * (int16_t)result;
        *(_BYTE *)(v2 + 280) = LOBYTE(v6[0]) + v7;
        *(_BYTE *)(v2 + 408) = v7;
      }
    }
    ++result;
  }
  return result;
}
// EFA54: using guessed type int[14];
// 192680: using guessed type int netScreenState_192680;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000F38DC) --------------------------------------------------------
int sub_F38DC()
{
  int v0; // ebx
  int16_t i; // dx
  int v2; // eax

  v0 = 0;
  for ( i = 0; i < 8; ++i )
  {
    v2 = netScreenState_192680 + i;
    if ( *(_BYTE *)(v2 + 272) == 2 || *(_BYTE *)(v2 + 272) == 1 )
      ++v0;
  }
  return v0;
}
// 192680: using guessed type int netScreenState_192680;


//----- (000F390E) --------------------------------------------------------
int sub_F390E(int a1, int a2)
{
  int16_t *v2; // eax
  int v3; // ebx
  int16_t v4; // si
  int v5; // eax
  int16_t v6; // cx
  int v7; // eax
  int16_t v8; // dx
  int16_t v9; // ax
  int v10; // eax

  MarkBlock_1112EC(mainPool_192ED4, a2);
  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  *(_DWORD *)(netScreenState_192680 + 15) = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  v2 = (int16_t *)LbxCacheLoad_127C27((int)aMultigmLbx, 19, lbxCachePool_193174);
  v3 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 35) = v2;
  v4 = v2[1];
  *(_WORD *)(v3 + 243) = (640 - *v2) / 2;
  v5 = LbxCacheLoad_127C27((int)aMultigmLbx, 20, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 39) = v5;
  v6 = *(_WORD *)(v5 + 2);
  v7 = LbxCacheLoad_127C27((int)aMultigmLbx, 21, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 43) = v7;
  v8 = *(_WORD *)(v7 + 2);
  sub_F3D67();
  v9 = sub_F38DC();
  *(_WORD *)(netScreenState_192680 + 481) = v9;
  v10 = (480 - (int16_t)(v4 + v6 * v9 + v8)) / 2;
  if ( v10 <= 0 )
    LOWORD(v10) = 0;
  *(_WORD *)(netScreenState_192680 + 245) = v10;
  return sub_F37FC();
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F3A27) --------------------------------------------------------
int sub_F3A27( int a1, int a2, int a3, int a4)
{
  int16_t v5; // cx
  int16_t *v6; // eax
  int16_t v7; // cx
  _BYTE v9[200]; // [esp+0h] [ebp-194h] BYREF
  char v10[200]; // [esp+C8h] [ebp-CCh] BYREF
  int v11; // [esp+190h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  LOWORD(a4) = *(_WORD *)(netScreenState_192680 + 243);
  v11 = a4 + 106;
  v5 = *(_WORD *)(netScreenState_192680 + 245);
  strcpy(v10, GetHString_7A990(0xFCu));
  /* vlna 89e: asm `call CalcPlayerScore_9ED88 / cwde / call sub_8E6DE` - vysledek
     CalcPlayerScore_9ED88 je argument sub_8E6DE, IDA ho zahodila */
  v6 = sub_8E6DE((int16_t)CalcPlayerScore_9ED88(a1));
  v7 = 36 * a2 + 64 + v5 + 8;
  sprintf(v9, v10, 3753 * a1 + (uint8_t*)players_197F98 + 1, 3753 * a1 + (uint8_t*)players_197F98 + 21, v6);
  return Print_1212B3(v11 + 10, v7, (int)v9);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 192680: using guessed type int netScreenState_192680;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000F3AC8) --------------------------------------------------------
char ClearScreenBlack_F3AC8()
{
  return Fill_128C32(0, 0, 639, 479, 0);
}


//----- (000F3AE4) --------------------------------------------------------
void NetGameScreen_F3AE4(int16_t *a1)
{
  int v1; // ebx
  int v2; // edx
  int v3 = 0; // eax
  int v4; // eax
  int16_t v5; // si
  int v6; // ecx
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int16_t v11; // [esp+0h] [ebp-10h]
  int v12; // [esp+4h] [ebp-Ch]
  _BYTE v13[4]; // [esp+8h] [ebp-8h] BYREF
  char v14; // [esp+Ch] [ebp-4h]

  v1 = 0;
  v13[0] = 0;
  BeginScreen_8F1C4((void (*)(int, int))ClearScreenBlack_F3AC8, v13, 0);
  v2 = 2;
  AssignAutoFunction_1191CA((int)DrawNetGameScreen_F34EA, 2);
  ClearFields_11C2F0();
  LOWORD(v3) = sub_117174(3);
  sub_F390E(v3, 2);
  sub_11946A(240);
  v4 = netScreenState_192680;
  v14 = 0;
  v5 = -1;
  *(_BYTE *)(netScreenState_192680 + 488) = 0;
  v6 = 0;
  *(_BYTE *)(v4 + 489) = 1;
  v12 = -1;
  if ( *(_WORD *)(v4 + 483) == 1 )
  {
    gameMode_199F3A = 0;
    v6 = 1;
    v5 = *(_WORD *)(v4 + 485);
  }
  else if ( *(_BYTE *)(v4 + 487) )
  {
    v14 = 1;
    v6 = 1;
    if ( g_orion150 )   /* 1.50 0F3B7A: sub_1E1A34 */
    {
      DeactivateHelpList_1196F7();
      sub_113E92();
    }
  }
  else
  {
    sub_F33EE();
    v1 = 11;
    v2 = (int)v13;
    BeginScreen_8F1C4((void (*)(int, int))DrawNetGameScreen_F34EA, v13, 11);
  }
  while ( !(_WORD)v6 )
  {
    v11 = GetInput_1171AB(v4, v2, v1, v6);
    v2 = (int)GetHoverField_114177();
    v4 = netScreenState_192680;
    v1 = 0;
    *(_WORD *)(netScreenState_192680 + 257) = v2;
    while ( (int16_t)v1 < numPlayers_199998 && !(_WORD)v6 )
    {
      if ( *(_BYTE *)(netScreenState_192680 + (int16_t)v1 + 272) == 2 )
      {
        v7 = netScreenState_192680 + 2 * (int16_t)v1;
        if ( v11 == *(_WORD *)(v7 + 187) || v11 == *(_WORD *)(v7 + 167) )
        {
          v6 = 1;
          byte_19C1A2 = 1;
          v5 = v1;
        }
      }
      v2 = (int16_t)v1;
      v4 = netScreenState_192680;
      a1 = (int16_t *)(int16_t)v1;
      if ( *(_BYTE *)((int16_t)v1 + netScreenState_192680 + 272) == 2 )
      {
        LOWORD(a1) = *(_WORD *)(netScreenState_192680 + 257);
        v2 = netScreenState_192680 + 2 * (int16_t)v1;
        if ( (_WORD)a1 == *(_WORD *)(v2 + 187) || (_WORD)a1 == *(_WORD *)(v2 + 167) )
        {
          v8 = netScreenState_192680;
          v2 = v12;
          if ( (_WORD)v12 != *(_WORD *)(netScreenState_192680 + 257) )
          {
            *(_BYTE *)(netScreenState_192680 + 488) = 0;
            *(_BYTE *)(v8 + 489) = 1;
          }
          HIWORD(v4) = HIWORD(netScreenState_192680);
          LOWORD(v4) = *(_WORD *)(netScreenState_192680 + 257);
          v12 = v4;
        }
      }
      ++v1;
    }
    if ( !(_WORD)v6 )
    {
      SetPageOff_124D41();
      v9 = DrawNetGameScreen_F34EA();
      v4 = TogglePagesWithAudio_1077D(v9, v2, v1, a1);
    }
  }
  ClearFields_11C2F0();
  sub_117174(3);
  DeactivateAutoFunction_119281();
  ReleaseBlock_1113CC(mainPool_192ED4, v2);
  netScreenState_192680 = 0;
  if ( v14 )
  {
    currentScreen_199A08 = 12;
    returnScreen_199A10 = 17;
  }
  else
  {
    sub_88E5A();
    if ( v5 != -1 )
      currentPlayer_19999C = v5;
    currentScreen_199A08 = 39;
    returnScreen_199A10 = 17;
    sub_88E5A();
    v10 = 113 * planets_1930D4[(int16_t)players_197F98[currentPlayer_19999C].homePlayerId].star
        + ((uint8_t*)stars_19306C);
    sub_8238B(*(_WORD *)(v10 + 15), *(_WORD *)(v10 + 17));
  }
  if ( sub_FE86B(currentPlayer_19999C, a1) )
  {
    UpdateStarDisplayOwners_8A4C4();
    dword_1975B8 = stardate_192FD8;
    sub_8A6C2();
  }
}
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 192FD8: using guessed type int stardate_192FD8;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 1975B8: using guessed type int dword_1975B8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;
// 199F3A: using guessed type char gameMode_199F3A;
// 19C1A2: using guessed type char byte_19C1A2;


//----- (000F3D67) --------------------------------------------------------
int sub_F3D67()
{
  int16_t v0; // si
  int16_t i; // dx
  int v2; // eax
  int v3; // ebx
  int result; // eax
  char v5; // [esp+0h] [ebp-4h]

  v0 = 0;
  for ( i = 0; i < 8; ++i )
  {
    if ( i < numPlayers_199998 )
    {
      v5 = sub_F3E09(i);
      v2 = netScreenState_192680;
      *(_BYTE *)(i + netScreenState_192680 + 272) = v5;
      v3 = (uint8_t*)players_197F98 + 3753 * i;
      if ( *(_BYTE *)(v3 + 40) == 100 && !*(_BYTE *)(v3 + 36) )
      {
        *(_WORD *)(v2 + 485) = i;
        ++*(_WORD *)(v2 + 483);
      }
      if ( *(_BYTE *)(i + netScreenState_192680 + 272) == 1 && !players_197F98[i].eliminated )
        ++v0;
    }
  }
  result = netScreenState_192680;
  *(_BYTE *)(netScreenState_192680 + 487) = v0 == *(_WORD *)(netScreenState_192680 + 483);
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000F3E09) --------------------------------------------------------
int sub_F3E09( int a1)
{
  _BYTE *v1; // eax
  int v2; // edx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = (_BYTE *)((uint8_t*)players_197F98 + 3753 * a1);
  v2 = 0;
  if ( v1[40] == 100 && !v1[36] )
  {
    if ( v1[45] )
      return 1;
    return 2;
  }
  return v2;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000F3E42) --------------------------------------------------------
int sub_F3E42(int a1)
{
  char v1; // cl
  int v2; // edi
  int v3; // ebx
  int16_t *v4; // eax
  int v5; // ebx
  int v6; // eax
  int16_t v7; // si
  int v8; // eax
  int16_t v9; // dx
  int v10; // eax
  int v11; // eax
  int16_t v12; // dx
  int v13; // eax
  int v14; // edx
  int v15 = 0; // eax
  int16_t v17; // [esp+0h] [ebp-8h]
  _BYTE v18[4]; // [esp+4h] [ebp-4h] BYREF

  v1 = a1;
  ServiceAudioTick_FE8BE(a1, 0, 0, 0);
  byte_1AAC54 = 0;
  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v2 = netScreenState_192680;
  v3 = lbxCachePool_193174;
  *(_DWORD *)netScreenState_192680 = *(_DWORD *)aEvanAxelrad;
  strcpy((char *)(v2 + 4), " Axelrad");
  v4 = (int16_t *)LbxCacheLoad_127C27((int)aMultigmLbx, 42, v3);
  v5 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 35) = v4;
  v17 = v4[1];
  *(_WORD *)(v5 + 243) = (640 - *v4) / 2;
  v6 = LbxCacheLoad_127C27((int)aMultigmLbx, 43, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 39) = v6;
  v7 = *(_WORD *)(v6 + 2);
  v8 = LbxCacheLoad_127C27((int)aMultigmLbx, 40, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 31) = v8;
  LOWORD(v2) = *(_WORD *)(v8 + 2);
  *(_DWORD *)(netScreenState_192680 + 147) = LbxCacheLoad_127C27((int)aMultigmLbx, 45, lbxCachePool_193174);
  v9 = sub_7A54F();
  v10 = netScreenState_192680;
  *(_BYTE *)(netScreenState_192680 + 480) = 1;
  *(_WORD *)(v10 + 481) = v9;
  sub_F31BB();
  *(_WORD *)(netScreenState_192680 + 191) = v7 + v17;
  v11 = (480 - (int16_t)(v2 + v7 + v17)) / 2;
  if ( v11 <= 0 )
    LOWORD(v11) = 0;
  v12 = v11;
  v13 = netScreenState_192680;
  *(_BYTE *)(netScreenState_192680 + 270) = 2;
  *(_WORD *)(v13 + 245) = v12;
  v14 = 1;
  AssignAutoFunction_1191CA((int)sub_F1075, 1);
  word_19994C = 1;
  LOWORD(v15) = ClearFields_11C2F0();
  if ( v1 )
  {
    v14 = (int)v18;
    BeginScreen_8F1C4(sub_F1075, v18, 0);
  }
  return sub_EFCEA(0, v14);
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 19994C: using guessed type int16_t word_19994C;
// 1AAC54: using guessed type char byte_1AAC54;


//----- (000F3FC6) --------------------------------------------------------
int sub_F3FC6(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // eax
  int v5; // edi
  int v6; // ebx
  int result; // eax

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v4 = netScreenState_192680;
  v5 = netScreenState_192680;
  v6 = lbxCachePool_193174;
  *(_DWORD *)netScreenState_192680 = *(_DWORD *)aEvanAxelrad;
  strcpy((char *)(v5 + 4), " Axelrad");
  *(_BYTE *)(v4 + 480) = 1;
  *(_DWORD *)(netScreenState_192680 + 15) = LbxCacheLoad_127C27((int)aMultigmLbx, 0, v6);
  *(_DWORD *)(netScreenState_192680 + 35) = LbxCacheLoad_127C27((int)aMultigmLbx, 27, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 39) = LbxCacheLoad_127C27((int)aMultigmLbx, 28, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 43) = LbxCacheLoad_127C27((int)aMultigmLbx, 29, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 143) = LbxReloadNext_126B42((int)aMultigmLbx, 16, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 115) = LbxReloadNext_126B42((int)aMultigmLbx, 257, mainPool_192ED4);
  LOWORD(v6) = sub_7A54F();
  result = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 481) = v6;
  return result;
}
// F3FC6: could not find valid save-restore pair for edi
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F40D3) --------------------------------------------------------
int sub_F40D3(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // edi
  int v5; // ebx
  _DWORD *v6; // eax
  int v7; // ebx
  int v8; // eax
  int result; // eax

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v4 = netScreenState_192680;
  v5 = lbxCachePool_193174;
  *(_DWORD *)netScreenState_192680 = *(_DWORD *)aEvanAxelrad;
  strcpy((char *)(v4 + 4), " Axelrad");
  *(_DWORD *)(netScreenState_192680 + 15) = LbxCacheLoad_127C27((int)aMultigmLbx, 0, v5);
  *(_DWORD *)(netScreenState_192680 + 27) = LbxCacheLoad_127C27((int)aMultigmLbx, 41, lbxCachePool_193174);
  v6 = LbxReload_126AFD((int)aMultigmLbx, 257, mainPool_192ED4);
  v7 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 115) = v6;
  *(_WORD *)(v7 + 243) = (640 - *(int16_t *)(intptr_t)*(uint32_t *)(v7 + 27)) / 2;
  v8 = (480 - *(int16_t *)(*(_DWORD *)(v7 + 27) + 2) - 81) / 2;
  *(_BYTE *)(v7 + 488) = 0;
  *(_BYTE *)(v7 + 489) = 1;
  result = v8 + 37;
  *(_WORD *)(v7 + 245) = result;
  return result;
}
// F40D3: could not find valid save-restore pair for edi
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F41AD) --------------------------------------------------------
void sub_F41AD(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // edi
  int v5; // eax
  int v6; // edx
  _DWORD *v7; // eax
  int v8; // ebx

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v4 = netScreenState_192680;
  v5 = (uint8_t*)dword_192EE8;
  *(_DWORD *)netScreenState_192680 = *(_DWORD *)aEvanAxelrad;
  strcpy((char *)(v4 + 4), " Axelrad");
  dword_19268C = (int)(_DWORD*)AllocateFirstBlock_110CEE((PoolMemType*)v5, 1000);
  dword_192688 = (int)(_DWORD*)AllocateNextBlock_110D3C(dword_192EE8, 1000);
  *(_DWORD *)(netScreenState_192680 + 15) = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  if ( (uint8_t)gameMode_199F3A < 2u )
  {
    if ( gameMode_199F3A != 1 )
      goto LABEL_11;
    v6 = 255;
  }
  else if ( (uint8_t)gameMode_199F3A <= 2u )
  {
    v6 = 18;
  }
  else
  {
    if ( gameMode_199F3A != 3 )
      goto LABEL_11;
    v6 = 254;
  }
  *(_DWORD *)(netScreenState_192680 + 27) = LbxCacheLoad_127C27((int)aMultigmLbx, v6, lbxCachePool_193174);
LABEL_11:
  v7 = LbxReload_126AFD((int)aMultigmLbx, 257, mainPool_192ED4);
  v8 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 115) = v7;
  *(_WORD *)(v8 + 243) = (640 - *(int16_t *)(intptr_t)*(uint32_t *)(v8 + 27)) / 2;
  *(_BYTE *)(v8 + 489) = 1;
  *(_BYTE *)(v8 + 488) = 0;
  *(_WORD *)(v8 + 245) = (480 - *(int16_t *)(intptr_t)(*(uint32_t *)(v8 + 27) + 2) - 81) / 2 + 37;   /* wave 184: F42C5 jmp F419E */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 192ED4: using guessed type int mainPool_192ED4;
// 192EE8: using guessed type int (uint8_t*)dword_192EE8;
// 193174: using guessed type int lbxCachePool_193174;
// 199F3A: using guessed type char gameMode_199F3A;


//----- (000F42CA) --------------------------------------------------------
void sub_F42CA(int a1, int a2, int a3, int16_t *a4)
{
  char *v4; // edi
  int v5; // ebx
  int16_t *v6; // eax
  int v7; // ebx

  ServiceAudioTick_FE8BE(a1, a2, a3, a4);
  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v4 = (char *)netScreenState_192680;
  v5 = lbxCachePool_193174;
  *(_BYTE *)(netScreenState_192680 + 480) = 1;
  strcpy(v4, "Evan Axelrad");
  *(_DWORD *)(netScreenState_192680 + 15) = LbxCacheLoad_127C27((int)aMultigmLbx, 0, v5);
  v6 = (int16_t *)LbxCacheLoad_127C27((int)aMultigmLbx, 1, lbxCachePool_193174);
  v7 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 19) = v6;
  *(_WORD *)(v7 + 243) = (640 - *v6) / 2;
  *(_WORD *)(v7 + 245) = (480 - *(int16_t *)(*(_DWORD *)(v7 + 19) + 2)) / 2;
  *(_DWORD *)(netScreenState_192680 + 95) = LbxReload_126AFD((int)aMultigmLbx, 2, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 99) = LbxReloadNext_126B42((int)aMultigmLbx, 3, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 103) = LbxReloadNext_126B42((int)aMultigmLbx, 4, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 107) = LbxReloadNext_126B42((int)aMultigmLbx, 5, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 115) = LbxReloadNext_126B42((int)aMultigmLbx, 6, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 123) = LbxReloadNext_126B42((int)aMultigmLbx, 7, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 127) = LbxReloadNext_126B42((int)aMultigmLbx, 8, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 131) = LbxReloadNext_126B42((int)aMultigmLbx, 9, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 135) = LbxReloadNext_126B42((int)aMultigmLbx, 10, mainPool_192ED4);
  *(_DWORD *)(netScreenState_192680 + 139) = LbxReloadNext_126B42((int)aMultigmLbx, 256, mainPool_192ED4);
  sub_F45DB();
}
// F42CA: could not find valid save-restore pair for edi
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F44BB) --------------------------------------------------------
void sub_F44BB()
{
  int v0; // edi
  int v1; // ebx
  _DWORD *v2; // eax
  int v3; // ebx

  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v0 = netScreenState_192680;
  v1 = lbxCachePool_193174;
  *(_DWORD *)netScreenState_192680 = *(_DWORD *)aEvanAxelrad;
  strcpy((char *)(v0 + 4), " Axelrad");
  *(_DWORD *)(netScreenState_192680 + 15) = LbxCacheLoad_127C27((int)aMultigmLbx, 0, v1);
  *(_DWORD *)(netScreenState_192680 + 47) = LbxCacheLoad_127C27((int)aMultigmLbx, 32, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 83) = LbxCacheLoad_127C27((int)aMultigmLbx, 38, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 87) = LbxCacheLoad_127C27((int)aMultigmLbx, 39, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 115) = LbxReloadNext_126B42((int)aMultigmLbx, 33, mainPool_192ED4);
  v2 = LbxReloadNext_126B42((int)aMultigmLbx, 34, mainPool_192ED4);
  v3 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 111) = v2;
  *(_WORD *)(v3 + 243) = (640 - *(int16_t *)(intptr_t)*(uint32_t *)(v3 + 47)) / 2;
  *(_BYTE *)(v3 + 270) = 1;
  *(_WORD *)(v3 + 245) = (480 - *(int16_t *)(intptr_t)(*(uint32_t *)(v3 + 47) + 2)) / 2;   /* wave 184: F45D6 jmp F41A1 */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F45DB) --------------------------------------------------------
void sub_F45DB()
{
  qmemcpy(&unk_1AAED5, &dword_199C0D, 0x83u);
  qmemcpy(&dword_1AAEC4, &dword_199BFC, 0x11u);
  if ( (unsigned int)dword_1AAEC4 >= 8 )
    dword_1AAEC4 = 1;
  if ( dword_1AAEC8 != 1200
    && dword_1AAEC8 != 4800
    && dword_1AAEC8 != 9600
    && dword_1AAEC8 != 14400
    && dword_1AAEC8 != 19200
    && dword_1AAEC8 != 28800
    && dword_1AAEC8 != 38400 )
  {
    dword_1AAEC8 = 14400;
  }
  if ( byte_1AAECC != 69 && byte_1AAECC != 79 )
    byte_1AAECC = 69;
  if ( (unsigned int)dword_1AAEC4 >= 8 )
    dword_1AAEC4 = 0;
  if ( dword_1AAEC8 >= 1200 )
  {
    if ( dword_1AAEC8 > 38400 )
      dword_1AAEC8 = 38400;
  }
  else
  {
    dword_1AAEC8 = 1200;
  }
}
// 199BFC: using guessed type int dword_199BFC;
// 199C0D: using guessed type int dword_199C0D;
// 1AAEC4: using guessed type int dword_1AAEC4;
// 1AAEC8: using guessed type int dword_1AAEC8;
// 1AAECC: using guessed type char byte_1AAECC;


//----- (000F46E7) --------------------------------------------------------
int InitModemSettings_F46E7()
{
  int result; // eax

  dword_199C00 = 19200;
  byte_199C04 = 69;
  dword_199C05 = 7;
  result = dword_17A0BB;
  dword_199C09 = 0;
  dword_199C0D = dword_17A0BB;
  strcpy(byte_199C2B, "AT &K0 M1 &D2");
  strcpy(byte_199C49, "AT H0 S0=0");
  strcpy(byte_199C67, "5551212");
  byte_199C8F = 1;
  dword_199BFC = 0;
  return result;
}
// 17A0BB: using guessed type int dword_17A0BB;
// 199BFC: using guessed type int dword_199BFC;
// 199C00: using guessed type int dword_199C00;
// 199C04: using guessed type char byte_199C04;
// 199C05: using guessed type int dword_199C05;
// 199C09: using guessed type int dword_199C09;
// 199C0D: using guessed type int dword_199C0D;
// 199C8F: using guessed type char byte_199C8F;


//----- (000F4760) --------------------------------------------------------
int CheckMultiplayerSave_F4760(int a1, int16_t *a2)
{
  int v2; // ecx
  int v3; // eax
  int v4 = 0; // eax
  int v5; // ebx
  int16_t j; // dx - slot index
  int16_t *v7; // edi
  int v8; // eax
  int i; // ecx
  _BYTE v10[120]; // [esp+0h] [ebp-2Ah] BYREF
  _BYTE v11[40]; // [esp+78h] [ebp+4Eh] BYREF
  int v13; // [esp+A4h] [ebp+7Ah] BYREF
  int v14; // [esp+A8h] [ebp+7Eh]

  v2 = 0;
  v3 = 0;
  v14 = 0;   /* var_4 is set on every exit of the loop below */
  if ( gameMode_199F3A == 2 )
  {
    EnterNetGameName_F5777(byte_1AB082);
    strcpy((char *)byte_1AB082, &byte_199BF3);
    a2 = byte_1AB082;
    if ( !LOBYTE(byte_1AB082[0]) )
    {
      a1 = 25;
      strcpy((char *)byte_1AB082, "MooII ");
      a2 = (int16_t *)&unk_1AB089;
      byte_1AB087 = j___clock(v3, 0, 25) % 0x19uLL + 97;
    }
  }
  GetAutoFunction_107AF(&v13);
  ClearFields_11C2F0();
  LOWORD(v4) = sub_11946A(240);
  sub_F41AD(v4, 1, a1, a2);
  AssignAutoFunction_1191CA((int)DrawNetSaveSlots_F1CE6, 1);
  *(_BYTE *)(netScreenState_192680 + 270) = 2;
  ReadSaveSlotInfo_11C83((int)v11);   /* wave 111: the same &var_34 also goes to DrawSaveGameList_7E7FF */
  DrawSaveGameList_7E7FF((int)v11, dword_192688, a1, 0);
  sub_7E752(dword_19268C);
  if ( !LoadNetSavedGames_EFE7A() )
    return -1;   /* wave 184: F4821 mov eax, 0FFFFFFFFh */
  v5 = 11;
  BeginScreen_8F1C4((void (*)(int, int))DrawNetSaveSlots_F1CE6, (_BYTE *)(netScreenState_192680 + 480), 11);
  while ( 1 )
  {
    MarkTime_12C2A0();
    v7 = (int16_t *)GetInput_1171AB(0, 0, v5, v2);
    *(_WORD *)(netScreenState_192680 + 257) = (uint16_t)GetHoverField_114177();
    for ( j = 0; j < 10; ++j )   /* F4867 */
    {
      if ( (int16_t)v7 <= 0 || (_WORD)v7 != *(_WORD *)(2 * j + netScreenState_192680 + 167) )
        continue;
      if ( *(_BYTE *)(netScreenState_192680 + j + 203) )
      {
        v5 = (uint8_t)gameMode_199F3A;
        if ( LoadGame_10E2F(j, j, (uint8_t)gameMode_199F3A, v2) )
        {
          gameMode_199F3A = v5;
          v8 = 0;
          for ( i = 0; ; *(_WORD *)(i + (uint8_t*)players_197F98 - 3710) = -1 )
          {
            v5 = numPlayers_199998;
            if ( v8 >= numPlayers_199998 )
              break;
            i += 3753;
            ++v8;
          }
          v2 = 1;
          v14 = j;   /* F48EB mov [var_4], edx */
        }
        else
        {
          v14 = -1;
          v2 = 1;
        }
      }
      else
      {
        sprintf(v10, (char *)GetHString_7A990(0xFDu), j);   /* F48F0: edx (slot) survives the call */
        v14 = -1;
        sub_77433(v10);
      }
    }
    if ( (_WORD)v7 == *(_WORD *)(netScreenState_192680 + 223) )
    {
      v14 = -1;
      currentScreen_199A08 = 15;
      v2 = 1;
    }
    if ( (_WORD)v2 )
      break;
    SetPageOff_124D41();
    TogglePagesWithAudio_1077D(DrawNetSaveSlots_F1CE6(), j, v5, v7);
  }
  SetAutoFunction_107BA(&v13);
  ClearFields_11C2F0();
  sub_117174(3);
  return v14;   /* wave 184: F4979 mov eax, [var_4] */
}
// 77433: using guessed type int sub_77433(_DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192688: using guessed type int dword_192688;
// 19268C: using guessed type int dword_19268C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199BF3: using guessed type char byte_199BF3;
// 199F3A: using guessed type char gameMode_199F3A;
// 1AB082: using guessed type int16_t byte_1AB082[2];
// 1AB087: using guessed type char byte_1AB087;


//----- (000F4981) --------------------------------------------------------
void sub_F4981()
{
  int v0; // edi
  int v1; // ebx
  _DWORD *v2; // eax
  int v3; // ebx

  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v0 = netScreenState_192680;
  v1 = lbxCachePool_193174;
  *(_DWORD *)netScreenState_192680 = *(_DWORD *)aEvanAxelrad;
  strcpy((char *)(v0 + 4), " Axelrad");
  *(_DWORD *)(netScreenState_192680 + 15) = LbxCacheLoad_127C27((int)aMultigmLbx, 0, v1);
  *(_DWORD *)(netScreenState_192680 + 47) = LbxCacheLoad_127C27((int)aMultigmLbx, 35, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 83) = LbxCacheLoad_127C27((int)aMultigmLbx, 38, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 87) = LbxCacheLoad_127C27((int)aMultigmLbx, 39, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 115) = LbxReloadNext_126B42((int)aMultigmLbx, 36, mainPool_192ED4);
  v2 = LbxReloadNext_126B42((int)aMultigmLbx, 37, mainPool_192ED4);
  v3 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 111) = v2;
  *(_WORD *)(v3 + 243) = (640 - *(int16_t *)(intptr_t)*(uint32_t *)(v3 + 47)) / 2;
  *(_WORD *)(v3 + 245) = (480 - *(int16_t *)(*(_DWORD *)(v3 + 47) + 2)) / 2;
  qmemcpy(&unk_1AAED5, &dword_199C0D, 0x83u);
  qmemcpy(&dword_1AAEC4, &dword_199BFC, 0x11u);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xF5204 je epilog funkce */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 193174: using guessed type int lbxCachePool_193174;
// 199BFC: using guessed type int dword_199BFC;
// 199C0D: using guessed type int dword_199C0D;
// 1AAEC4: using guessed type int dword_1AAEC4;


//----- (000F4B41) --------------------------------------------------------
int sub_F4B41( int a1, int a2, int a3)
{
  _BOOL1 v3; // zf

  v3 = a1 == 6;
  if ( a1 == 6 )
    v3 = byte_1783DA == -1;
  if ( v3 )
    Random_1247A0(6u);
  return 113 * a3;
}
// 1783DA: using guessed type char byte_1783DA;


//----- (000F4B81) --------------------------------------------------------
void *GetGameFlagsTable_F4B81()
{
  return &unk_1784DD;
}


//----- (000F4C45) --------------------------------------------------------
char sub_F4C45(int a1)
{
  int v1; // ecx

  v1 = (uint8_t*)players_197F98
     + 3753 * (uint8_t)stars_19306C[planets_1930D4[a1].star].owner;
  return *(_BYTE *)(v1 + 2218) + 1 - *(_BYTE *)(v1 + 2217);
}
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000F4D0E) --------------------------------------------------------
void sub_F4D0E()
{
  ;
}


//----- (000F4D24) --------------------------------------------------------
char sub_F4D24(int a1, int a2)
{
  char result; // al

  result = RandomWeightedIndex_FE92D((const uint16_t *)(intptr_t)a1, a2);   /* vlna 82 */
  if ( byte_178461 == -1 && result == 7 )
    return 4;
  return result;
}
// 178461: using guessed type char byte_178461;


//----- (000F4D39) --------------------------------------------------------
char sub_F4D39( int a1, _WORD *a2, _BYTE *a3, int a4, int a5)
{
  byte_178461 |= 1u;
  return sub_8C840(a1, a2, a3, a4, a5);
}
// 178461: using guessed type char byte_178461;


//----- (000F4D46) --------------------------------------------------------
char sub_F4D46( int a1, _WORD *a2, _BYTE *a3, int a4, int a5)
{
  byte_178461 &= ~1u;
  return sub_8C840(a1, a2, a3, a4, a5);
}
// 178461: using guessed type char byte_178461;


//----- (000F4D53) --------------------------------------------------------
void sub_F4D53()
{
  ;
}


//----- (000F4D99) --------------------------------------------------------
void NetLoadGameScreen_F4D99(int16_t *a1)
{
  int v1 = 0; // eax
  int v2; // ebx
  int v3; // eax
  int v4; // ebx
  int v5; // ecx
  int64_t v6; // rax
  char *v7; // eax
  char *v8; // eax
  char *v9; // eax
  int16_t v10; // ax
  _BYTE v11[12]; // [esp+61Ch] [ebp-10h] BYREF
  int v12; // [esp+628h] [ebp-4h] BYREF

  LOBYTE(textBuffer_18FF78) = 0;
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  GetAutoFunction_107AF(&v12);
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  LOWORD(v1) = ClearFields_11C2F0();
  sub_F42CA(0, 1, 255, a1);
  FadeOut_C5BB9();
  LoadPalette_1205E6(11, 0, 255);
  MarkPaletteChanged_1318D4(0, 255);
  ApplyPaletteChanges_131F7B();
  SetPaletteDarkness_132C80(100);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  sub_6FAD5();
  SetPageOff_124D41();
  v2 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, lbxCachePool_193174);
  *(_DWORD *)(netScreenState_192680 + 15) = v2;
  FlicDraw_12A478(0, 0, v2);
  v3 = ClearPaletteChanged_131922(0, 255);
  TogglePagesWithAudio_1077D(v3, 255, v2, a1);
  FadeIn_C5C44();
  SetPageBack_124D7A();
  v4 = *(_DWORD *)(netScreenState_192680 + 15);
  FlicDraw_12A478(0, 0, v4);
  CopyBackToOff_124E36();
  AssignAutoFunction_1191CA((int)DrawNetLoadGameScreen_F2082, 1);
  HIDWORD(v6) = 1;
  v5 = 0;
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  sub_F009A();
  while ( 1 )
  {
    if ( (_WORD)v5 )
    {
      ClearFields_11C2F0();
      SetAutoFunction_107BA(&v12);
      ClearFields_11C2F0();
      netScreenState_192680 = 0;
      DeactivateHelpList_1196F7();
      sub_11BE4();
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xF5203 je epilog funkce */
    }
    MarkTime_12C2A0();
    HIDWORD(v6) = GetInput_1171AB(0, SHIDWORD(v6), v4, v5);
    v4 = HIDWORD(v6);
    if ( WORD2(v6) != *(_WORD *)(netScreenState_192680 + 215) || *(_WORD *)(netScreenState_192680 + 247) )
    {
      if ( WORD2(v6) != *(_WORD *)(netScreenState_192680 + 217) || *(_WORD *)(netScreenState_192680 + 249) )
      {
        if ( WORD2(v6) != *(_WORD *)(netScreenState_192680 + 219) || *(_WORD *)(netScreenState_192680 + 251) )
        {
          if ( WORD2(v6) != *(_WORD *)(netScreenState_192680 + 221) || *(_WORD *)(netScreenState_192680 + 253) )
          {
            if ( WORD2(v6) == *(_WORD *)(netScreenState_192680 + 223) )
            {
              v5 = 1;
              currentScreen_199A08 = 10;
            }
          }
          else
          {
            byte_199BF2 = 4;
          }
        }
        else
        {
          byte_199BF2 = 3;
        }
      }
      else
      {
        byte_199BF2 = 2;
      }
    }
    else
    {
      byte_199BF2 = 1;
    }
    if ( WORD2(v6) == *(_WORD *)(netScreenState_192680 + 233) )
    {
      if ( *(_WORD *)(netScreenState_192680 + 251) )
      {
        SetPageOff_124D41();
        LODWORD(v6) = DrawNetLoadGameScreen_F2082();
        TogglePagesWithAudio_1077D(v6, SHIDWORD(v6), SHIDWORD(v6), a1);
        byte_199BF2 = 3;
        HIDWORD(v6) = 1;
        sub_F520A(v4, (int)a1);
LABEL_20:
        sub_F42CA(v6, 1, v4, a1);
        AssignAutoFunction_1191CA((int)DrawNetLoadGameScreen_F2082, 1);
        ClearFields_11C2F0();
        sub_F009A();
        sub_6FAD5();
        goto LABEL_44;
      }
      if ( *(_WORD *)(netScreenState_192680 + 249) )
      {
        SetPageOff_124D41();
        LODWORD(v6) = DrawNetLoadGameScreen_F2082();
        v6 = (unsigned int)TogglePagesWithAudio_1077D(v6, SHIDWORD(v6), SHIDWORD(v6), a1) | 0x100000000LL;
        byte_199BF2 = 2;
        LODWORD(v6) = nullsub_13(v6, 1);
        goto LABEL_20;
      }
    }
    else
    {
      if ( WORD2(v6) != *(_WORD *)(netScreenState_192680 + 229) )
      {
        if ( WORD2(v6) == *(_WORD *)(netScreenState_192680 + 227) )
        {
          if ( byte_199BF2 == 3 )
          {
            v9 = GetHString_7A990(0x1Cu);
            v10 = ConfirmDialog_77658((int)v9);   /* wave 182: YES/NO answer was dropped */
            if ( !v10 )
              goto LABEL_44;
          }
          else if ( !byte_199BF3 )
          {
            strcpy(&byte_199BF3, "Moo II ");
            a1 = (int16_t *)&algn_199BFA[1];
            v6 = j___clock(netScreenState_192680, HIDWORD(v6), HIDWORD(v6));
            byte_199BF9 = (v6 & 0x1F) + 97;
          }
          currentScreen_199A08 = 13;
        }
        else
        {
          if ( WORD2(v6) != *(_WORD *)(netScreenState_192680 + 231) )
            goto LABEL_44;
          currentScreen_199A08 = 22;
        }
        goto LABEL_43;
      }
      BYTE4(v6) = 1;
      currentScreen_199A08 = 15;
      BYTE5(v6) = sub_F33AE((int)v11);
      if ( !BYTE5(v6) )
      {
        v7 = GetHString_7A990(0xF4u);
        sub_77433(v7);
        goto LABEL_44;
      }
      if ( byte_199BF2 == 3 )
      {
        v8 = GetHString_7A990(0x1Cu);
        LOWORD(v6) = ConfirmDialog_77658((int)v8);   /* wave 182: YES/NO answer was dropped */
        BYTE4(v6) = (_WORD)v6 != 0;
      }
      if ( BYTE4(v6) )
      {
        currentScreen_199A08 = 41;
        sub_11BE4();
        ClearFields_11C2F0();
        LODWORD(v6) = CheckMultiplayerSave_F4760(v4, a1);   /* F5102 movsx edx, ax */
        HIDWORD(v6) = (int16_t)v6;
        if ( (int16_t)v6 <= -1 || (int16_t)v6 >= 10 )
        {
          sub_F42CA(v6, (int16_t)v6, v4, a1);
          currentScreen_199A08 = 15;
        }
        else if ( gameMode_199F3A == 1 )
        {
          currentScreen_199A08 = 17;
        }
        else
        {
          currentScreen_199A08 = 41;
        }
LABEL_43:
        v5 = 1;
      }
    }
LABEL_44:
    if ( !(_WORD)v5 )
    {
      sub_F009A();
      SetPageOff_124D41();
      LODWORD(v6) = DrawNetLoadGameScreen_F2082();
      TogglePagesWithAudio_1077D(v6, SHIDWORD(v6), v4, a1);
    }
    ReleaseTime_12C2C6(2);
  }
}
// 77433: using guessed type int sub_77433(_DWORD);
// F4AC8: using guessed type int nullsub_13(_DWORD, _DWORD);
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199BF2: using guessed type char byte_199BF2;
// 199BF3: using guessed type char byte_199BF3;
// 199BF9: using guessed type char byte_199BF9;
// 199BFA: using guessed type _BYTE[2];
// 199F3A: using guessed type char gameMode_199F3A;


//----- (000F4FD5) --------------------------------------------------------
// F4FD5 (1.40/1.50): strstr([ebp+arg_6] = the argument, edx = switch string); edx then points behind the
// string's NUL, where dseg keeps the switch flag (aNowh -> byte_1783D3): FFh when the switch is given
int MarkCheatPatternFlag_F4FD5(char *pattern_a1, char *argText_a2)
{
  int patternFound_result; // eax - 1 pokud se vzor v argText_a2 nasel, jinak 0
  char *patternEnd_v3;     // edx - ukazatel na bajt hned za koncem vzoru v pameti

  patternFound_result = strstr(argText_a2, pattern_a1) != NULL;
  patternEnd_v3 = pattern_a1;
  while ( *patternEnd_v3 )
    ++patternEnd_v3;
  ++patternEnd_v3;
  if ( patternFound_result )
    *patternEnd_v3 = -1;
  return patternFound_result;
}


//----- (000F520A) --------------------------------------------------------
void sub_F520A(int j, int a2)
{
  int v2; // edx
  int v3; // ecx
  int v4; // eax
  int16_t i; // bx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // [esp+0h] [ebp-8h]
  int v10; // [esp+4h] [ebp-4h]

  v9 = dword_1AAEC4;
  v10 = dword_1AAEC8;
  sub_F4981();
  AssignAutoFunction_1191CA((int)sub_F28B4, 1);
  v2 = *(int16_t *)(netScreenState_192680 + 245);
  v3 = 0;
  sub_6FB1F(*(_WORD *)(netScreenState_192680 + 243), v2);
  while ( 1 )
  {
    ClearFields_11C2F0();
    v4 = sub_F0943(a2);
    v2 = GetInput_1171AB(v4, v2, j, v3);
    *(_WORD *)(netScreenState_192680 + 257) = (uint16_t)GetHoverField_114177();
    for ( i = 0; i < 8 && *(_WORD *)(netScreenState_192680 + 251) == 1; ++i )
    {
      a2 = i;
      if ( (_WORD)v2 == *(_WORD *)(2 * i + netScreenState_192680 + 167) )
      {
        v2 = -1;
        dword_1AAEC4 = i;
        *(_WORD *)(netScreenState_192680 + 251) = 0;
      }
    }
    for ( j = 0; (int16_t)j < 8 && *(_WORD *)(netScreenState_192680 + 251) == 2; ++j )
    {
      a2 = 2 * (int16_t)j;
      if ( (_WORD)v2 == *(_WORD *)(a2 + netScreenState_192680 + 167) )
      {
        dword_1AAEC8 = atoi(&a1200[6 * (int16_t)j]);
        v2 = -1;
        *(_WORD *)(netScreenState_192680 + 251) = 0;
      }
    }
    v6 = netScreenState_192680;
    if ( (_WORD)v2 == *(_WORD *)(netScreenState_192680 + 167) )
    {
      *(_WORD *)(netScreenState_192680 + 251) = 1;
    }
    else
    {
      if ( (_WORD)v2 != *(_WORD *)(netScreenState_192680 + 169) )
        goto LABEL_19;
      *(_WORD *)(netScreenState_192680 + 251) = 2;
    }
    *(_WORD *)(v6 + 257) = -1;
    ClearFields_11C2F0();
LABEL_19:
    if ( (_WORD)v2 == *(_WORD *)(netScreenState_192680 + 213) )
    {
      *(_WORD *)(netScreenState_192680 + 251) = 0;
    }
    else if ( (_WORD)v2 == *(_WORD *)(netScreenState_192680 + 223) )
    {
      dword_1AAEC4 = v9;
      v3 = 1;
      dword_1AAEC8 = v10;
    }
    else if ( (_WORD)v2 == *(_WORD *)(netScreenState_192680 + 225) )
    {
      v3 = 1;
    }
    if ( (_WORD)v3 )
    {
      qmemcpy(&dword_199C0D, &unk_1AAED5, 0x83u);
      qmemcpy(&dword_199BFC, &dword_1AAEC4, 0x11u);
      sub_11BE4();   /* wave 184: F53C6 jmp F51FE */
      return;
    }
    v7 = SetPageOff_124D41();
    v8 = sub_F28B4(v7, v2);
    TogglePagesWithAudio_1077D(v8, v2, j, (int16_t *)a2);
  }
}
// 126622: using guessed type int atoi(_DWORD);
// 192680: using guessed type int netScreenState_192680;
// 199BFC: using guessed type int dword_199BFC;
// 199C0D: using guessed type int dword_199C0D;
// 1AAEC4: using guessed type int dword_1AAEC4;
// 1AAEC8: using guessed type int dword_1AAEC8;


//----- (000F53CB) --------------------------------------------------------
int sub_F53CB()
{
  byte_1AAE9F = 1;
  return InitNetScreenState_F53D7(30);
}
// F53D7: using guessed type int InitNetScreenState_F53D7(_DWORD);
// 1AAE9F: using guessed type char byte_1AAE9F;


//----- (000F53D7) --------------------------------------------------------
int InitNetScreenState_F53D7( int a1)
{
  int v2; // eax
  int v3; // edi
  int v4; // ebx
  int v5; // eax
  int v6; // ebx
  int16_t *v7; // eax
  int v8; // ebx
  int16_t v9; // cx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  LOBYTE(textBuffer_18FF78) = 0;
  netScreenState_192680 = (int)&unk_1AACB4;
  memset(&unk_1AACB4, 0, 491);
  v2 = netScreenState_192680;
  v3 = netScreenState_192680;
  v4 = lbxCachePool_193174;
  *(_DWORD *)netScreenState_192680 = *(_DWORD *)aEvanAxelrad;
  strcpy((char *)(v3 + 4), " Axelrad");
  *(_WORD *)(v2 + 241) = a1;
  v5 = LbxCacheLoad_127C27((int)aMultigmLbx, 0, v4);
  v6 = lbxCachePool_193174;
  *(_DWORD *)(netScreenState_192680 + 15) = v5;
  v7 = (int16_t *)LbxCacheLoad_127C27((int)aMultigmLbx, a1, v6);
  v8 = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 47) = v7;
  v9 = v7[1];
  *(_WORD *)(v8 + 243) = (640 - *v7) / 2;
  *(_BYTE *)(v8 + 270) = 4;
  *(_BYTE *)(v8 + 480) = 1;
  *(_WORD *)(v8 + 268) = v9;
  *(_WORD *)(v8 + 245) = (480 - v9) / 2;
  return;   /* wave 184: F5204 is the epilogue */
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 18FF78: using guessed type int16_t textBuffer_18FF78;
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;


//----- (000F54A0) --------------------------------------------------------
int sub_F54A0()
{
  int result; // eax

  byte_1AAE9F = 0;
  InitNetScreenState_F53D7(31);
  result = netScreenState_192680;
  *(_BYTE *)(netScreenState_192680 + 271) = 1;
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 1AAE9F: using guessed type char byte_1AAE9F;


//----- (000F54BE) --------------------------------------------------------
void ResetNetScreenState_F54BE()
{
  byte_1AAE9F = 0;
  InitNetScreenState_F53D7(25);
}
// 1AAE9F: using guessed type char byte_1AAE9F;


//----- (000F54CF) --------------------------------------------------------
void sub_F54CF()
{
  byte_1AAE9F = 1;   /* wave 184: F54D4 jmp F53D0 */
  InitNetScreenState_F53D7(23);
}


//----- (000F54D9) --------------------------------------------------------
void sub_F54D9()
{
  _BYTE v0[4]; // [esp+0h] [ebp-4h] BYREF

  v0[0] = 0;
  byte_1AAE9F = 0;
  ClearFields_11C2F0();
  InitNetScreenState_F53D7(26);
  *(_BYTE *)(netScreenState_192680 + 271) = 0;
  BeginScreen_8F1C4((void (*)(int, int))sub_F19C7, v0, 11);
}
// 192680: using guessed type int netScreenState_192680;
// 1AAE9F: using guessed type char byte_1AAE9F;


//----- (000F551B) --------------------------------------------------------
void sub_F551B()
{
  ClearFields_11C2F0();
  byte_1AAE9F = 1;   /* wave 184: F5525 jmp F53D0 */
  InitNetScreenState_F53D7(24);
}


//----- (000F552A) --------------------------------------------------------
int sub_F552A()
{
  int v0; // ebx
  _DWORD *v1; // edx
  int result; // eax

  ClearFields_11C2F0();
  byte_1AAE9F = 1;
  InitNetScreenState_F53D7(15);
  v0 = mainPool_192ED4;
  *(_BYTE *)(netScreenState_192680 + 270) = 4;
  v1 = LbxReload_126AFD((int)aMultigmLbx, 16, v0);
  result = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 143) = v1;
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 192ED4: using guessed type int mainPool_192ED4;
// 1AAE9F: using guessed type char byte_1AAE9F;


//----- (000F5573) --------------------------------------------------------
int sub_F5573()
{
  int result; // eax
  int16_t i; // dx

  result = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( (int16_t)players_197F98[i].networkPlayerId != -1 )
      ++result;
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000F55A4) --------------------------------------------------------
int sub_F55A4(int a1, int a2, int a3, int a4)
{
  int v4; // edx
  int16_t v5; // bx
  int16_t v6; // ax
  int v7; // eax
  int v8; // eax

  v4 = GetInput_1171AB(a1, a2, a3, a4);
  if ( !*(_WORD *)(netScreenState_192680 + 268) )
  {
    word_1844CA = 1;
    dword_1844C6 = 0;
    byte_1B071C[0] = 0;
    byte_1B3E18 = 1;
    v5 = *(_WORD *)(netScreenState_192680 + 187);
    byte_1AAC54 = 0;
    HIWORD(dword_1844CE) = v5;
    *(_WORD *)(netScreenState_192680 + 268) = 1;
  }
  if ( (_WORD)v4 == *(_WORD *)(netScreenState_192680 + 187) || (_WORD)v4 == *(_WORD *)(netScreenState_192680 + 189) )
  {
    if ( byte_1AAC54 )
    {
      sub_DD3B8(&byte_1AAC54);
      dword_1844C6 = 0;
      byte_1B071C[0] = 0;
      byte_1AAC54 = 0;
    }
    byte_1B3E18 = 1;
    v6 = *(_WORD *)(netScreenState_192680 + 187);
    word_1844CA = 1;
    HIWORD(dword_1844CE) = v6;
  }
  v7 = SetPageOff_124D41();
  sub_F1075(v7, v4);
  return TogglePagesWithAudio_1077D(0, 0, 0, 0);
}
// 1077D: using guessed type int TogglePagesWithAudio_1077D(_DWORD);
// 1844C6: using guessed type int dword_1844C6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 192680: using guessed type int netScreenState_192680;
// 1AAC54: using guessed type char byte_1AAC54;
// 1B3E18: using guessed type char byte_1B3E18;


//----- (000F5691) --------------------------------------------------------
int sub_F5691()
{
  int result; // eax

  switch ( byte_199BF2 )
  {
    case 2:
      result = netScreenState_192680;
      *(_WORD *)(netScreenState_192680 + 247) = 0;
      *(_WORD *)(result + 249) = 1;
      gameMode_199F3A = 3;
      *(_WORD *)(result + 251) = 0;
      byte_1AAF58 = 1;
      goto LABEL_6;
    case 3:
      result = netScreenState_192680;
      *(_WORD *)(netScreenState_192680 + 247) = 0;
      *(_WORD *)(result + 249) = 0;
      gameMode_199F3A = 3;
      *(_WORD *)(result + 251) = 1;
      byte_1AAF58 = 2;
      goto LABEL_6;
    case 4:
      result = netScreenState_192680;
      *(_WORD *)(netScreenState_192680 + 247) = 0;
      *(_WORD *)(result + 249) = 0;
      *(_WORD *)(result + 251) = 0;
      gameMode_199F3A = 1;
      *(_WORD *)(result + 253) = 1;
      return result;
    default:
      result = netScreenState_192680;
      *(_WORD *)(netScreenState_192680 + 247) = 1;
      *(_WORD *)(result + 249) = 0;
      gameMode_199F3A = 2;
      *(_WORD *)(result + 251) = 0;
      byte_1AAF58 = 0;
LABEL_6:
      *(_WORD *)(result + 253) = 0;
      return result;
  }
}
// 192680: using guessed type int netScreenState_192680;
// 199BF2: using guessed type char byte_199BF2;
// 199F3A: using guessed type char gameMode_199F3A;
// 1AAF58: using guessed type char byte_1AAF58;


//----- (000F5777) --------------------------------------------------------
void EnterNetGameName_F5777(int16_t *a1)
{
  int v1; // eax
  int v2; // ebx
  void *v3; // eax
  int16_t v4; // ax
  char v5; // cl
  int16_t v6; // bx
  char v7; // ch
  char *v8; // edx
  char *v9; // eax
  int16_t v10; // [esp-4h] [ebp-148h]
  char v11[200]; // [esp+0h] [ebp-144h] BYREF
  _BYTE v12[120]; // [esp+C8h] [ebp-7Ch] BYREF
  int v13; // [esp+140h] [ebp-4h]

  if ( sub_139659() >= 10 )
    v1 = 10;
  else
    v1 = sub_139659();
  v13 = v1;
  do
  {
    SetPageBack_124D7A();
    Fill_128C32(0, 0, 639, 479, 0);
    v2 = *(_DWORD *)(netScreenState_192680 + 15);
    FlicDraw_12A478(0, 0, v2);
    v3 = CopyBackToOff_124E36();
    TogglePagesWithAudio_1077D((int)v3, 0, v2, a1);
    AssignAutoFunction_1191CA((int)nullsub_15, 1);
    strcpy(v11, GetHString_7A990(0xFEu));
    a1 = (int16_t *)v11;
    v10 = sub_923C4();
    v4 = sub_923BE();
    sub_91BB4(&byte_199BF3, 8, 0, v11, v4, v10);
    v5 = 0;
    v6 = 0;
    v7 = 1;
    while ( v6 < (int16_t)v13 && !v5 )
    {
      v8 = sub_13968A(v6);
      if ( !strcmp(&byte_199BF3, v8) )
      {
        v9 = GetHString_7A990(0xFFu);
        v5 = 1;
        sprintf(v12, v9, &byte_199BF3);
        v7 = 0;
        sub_77433(v12);
      }
      ++v6;
    }
  }
  while ( !v7 );
  LoadSettings_12030();
}
// 77433: using guessed type int sub_77433(_DWORD);
// FE8D4: using guessed type int nullsub_15(_DWORD, _DWORD);
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 192680: using guessed type int netScreenState_192680;
// 199BF3: using guessed type char byte_199BF3;


//----- (000F5883) --------------------------------------------------------
unsigned int sub_F5883(char *a1)
{
  dword_1AAEA4 = (int)a1;
  dword_1AAEAC = (int)&a1[strlen(a1) + 1];
  dword_1AAEA8 = strlen((char *)dword_1AAEAC) + 1 + dword_1AAEAC;
  dword_1AAEB8 = strlen((char *)dword_1AAEA8) + 1 + dword_1AAEA8;
  dword_1AAEC0 = strlen((char *)dword_1AAEB8) + 1 + dword_1AAEB8;
  dword_1AAEB4 = strlen((char *)dword_1AAEC0) + 1 + dword_1AAEC0;
  dword_1AAEB0 = strlen((char *)dword_1AAEB4) + 1 + dword_1AAEB4;
  dword_1AAEBC = strlen((char *)dword_1AAEB0) + 1 + dword_1AAEB0;
  return dword_1AAEBC + strlen((char *)dword_1AAEBC) + 1;
}
// 1AAEA4: using guessed type int dword_1AAEA4;
// 1AAEA8: using guessed type int dword_1AAEA8;
// 1AAEAC: using guessed type int dword_1AAEAC;
// 1AAEB0: using guessed type int dword_1AAEB0;
// 1AAEB4: using guessed type int dword_1AAEB4;
// 1AAEB8: using guessed type int dword_1AAEB8;
// 1AAEBC: using guessed type int dword_1AAEBC;
// 1AAEC0: using guessed type int dword_1AAEC0;


//----- (000F5A9F) --------------------------------------------------------
void sub_F5A9F(int a1, int a2, unsigned int a3, unsigned int a4, char *a5)
{
  int v7; // ecx
  int *v8; // edi
  _BOOL1 v9; // zf
  int v10; // esi
  char *v11; // ecx
  int v12; // esi
  int i; // eax
  unsigned int v14; // ecx
  int v15; // ebx
  int v16; // ecx
  int v17; // esi
  int v18; // edi
  int v19; // eax
  int v20; // edx
  int v21; // eax
  int v22; // eax
  int v23; // edx
  int v24; // eax
  int v25; // eax
  int v26; // eax
  int v27; // edi
  int v28; // esi
  char *v29; // ecx
  char v30; // bl
  int v31; // edx
  int v32; // eax
  char v33; // cl
  int v34; // esi
  int v35; // ecx
  char *v36; // eax
  char v37; // bl
  char v38; // al
  char v39; // al
  char v40; // al
  int v41; // edx
  int v42; // esi
  char *v43; // ecx
  int j; // edi
  int v45; // edx
  char v46; // al
  int v47; // edx
  char v48; // al
  int v49; // eax
  int16_t v50; // [esp+0h] [ebp-52h]
  int v51; // [esp+4h] [ebp-4Eh]
  char v52[100]; // [esp+8h] [ebp-4Ah] BYREF
  char v53[100]; // [esp+6Ch] [ebp+1Ah] BYREF
  _BYTE v54[52]; // [esp+D0h] [ebp+7Eh] BYREF
  _BYTE v55[52]; // [esp+104h] [ebp+B2h] BYREF

  v50 = a2;   /* wave 181: v50 saved by the prologue (push edx) */
  v51 = a1;   /* wave 181: v51 saved by the prologue (push eax) */
  if ( a3 <= 0x64u )
  {
    v7 = 68;
    v8 = dword_F594C;
    do
    {
      if ( !v7 )
        break;
      v9 = *(_BYTE *)v8 == (uint8_t)a3;
      v8 = (int *)((char *)v8 + 1);
      --v7;
    }
    while ( !v9 );
    v10 = 3753 * v51;
    switch ( v7 )
    {
      case 0:
        return;
      case 1:
        numPlayers_199998 = (uint8_t)a5[40];
        byte_199BDE = a5[38];
        difficulty_199CB0 = a5[39];
        optNumPlayers_199CB1 = a5[40];
        galaxySize_199CB2 = a5[41];
        galaxyAge_199CB3 = a5[42];
        byte_199CB4 = a5[43];
        byte_199CB5 = a5[44];
        byte_199CAF = a5[45];
        sprintf(v55, "%s", aDec232024_0);
        if ( strcmp(a5 + 46, v55) )
        {
          sprintf(v53, (char *)dword_1AAEA8, a5 + 46, v55);
          ExitWithMessage_126487(v53, (int)v55);
        }
        currentPlayer_19999C = -1;
        v11 = a5;
        if ( g_orion150 )   /* 1.50 0F5B84: sub_1E1394 - the saved Lua data (+60h size, +64h data) */
          sub_1FB5D3((int)(intptr_t)a5, 0);
        word_1AAF68 = *(_WORD *)a5;
        v12 = 0;
        byte_1AAF5D = a5[4];
        for ( i = 0; i < numPlayers_199998; ++i )
        {
          *(_WORD *)((uint8_t*)players_197F98 + v12 + 43) = *((_WORD *)v11 + 3);
          if ( word_1AAF5E == *(_DWORD *)(v11 + 6) )
            currentPlayer_19999C = i;
          v12 += 3753;
          v11 += 4;
        }
        if ( currentPlayer_19999C == -1 )
          netState_1AB03F = 45;
        else
          netState_1AB03F = 6;
        return;
      case 2:
        v14 = a4;
        v15 = 3753 * v51;
        byte_1AAF60[v51] = 1;
        qmemcpy((void *)((uint8_t*)players_197F98 + 3753 * v51), a5, v14);
        v16 = numPlayers_199998;
        v17 = 3753 * numPlayers_199998;
        while ( v16 > 0 )
        {
          --v16;
          v17 -= 3753;
          if ( v16 != v51 && *(_BYTE *)((uint8_t*)players_197F98 + v17 + 38) == *(_BYTE *)(v15 + (uint8_t*)players_197F98 + 38) )
            *(_BYTE *)(v15 + (uint8_t*)players_197F98 + 38) = 8;
        }
        return;
      case 3:
        qmemcpy(&word_1AAF70, a5, sizeof(word_1AAF70));
        word_1AAF6E = 0;
        dword_1AAF6A = 0;
        MarkBlock_1112EC(mainPool_192ED4, 0xE1000);
        dword_1AAF72 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 0xE1000);
        word_1AB09C = v50;
        sub_FC6A5();
        return;
      case 4:
      case 49:
        v18 = 30720 * word_1AAF6E;
        v19 = dword_1AAF72;
        goto LABEL_25;
      case 5:
        byte_1AAF76[v51] = *a5;
        byte_1AAF7E[v51] = a5[4];
        if ( byte_1AAF76[currentPlayer_19999C] == -1 || byte_1AAF76[v51] < byte_1AAF76[currentPlayer_19999C] )
          byte_1AAF76[currentPlayer_19999C] = byte_1AAF76[v51];
        return;
      case 6:
        v20 = *a5;
        byte_1AAF96[12 * v51] = v20;
        byte_1AAF8B[12 * v51] = 38;
        v21 = sub_FA1A3(v20);   /* F5D5C cmp eax, -1 */
        if ( v21 == -1 )
        {
          byte_1AB050 |= 1 << v51;
        }
        else
        {
          byte_1AB051 |= 1 << v51;
          byte_1AAF96[12 * v51] = v20;
          v22 = 12 * v51;
LABEL_32:
          byte_1AAF8B[v22] = 40;
        }
        return;
      case 7:
        if ( netState_1AB03F == 37 || netState_1AB03F == 38 )
          netState_1AB03F = 40;
        return;
      case 8:
        if ( netState_1AB03F == 37 )
          netState_1AB03F = 38;
        return;
      case 9:
        if ( byte_1AAF8B[12 * v51] != 38 )
        {
          v23 = byte_1AAF96[12 * v51];
          byte_1AB051 &= ~(1 << v51);
          v24 = sub_FA1A3(v23);   /* F5E03 cmp eax, -1 */
          if ( v24 != -1 )
          {
            byte_1AB051 |= 1 << v24;
            byte_1AAF8B[12 * v24] = 40;
          }
        }
        v25 = 12 * v51;
        byte_1AAF96[v25] = -1;
        byte_1AAF8B[v25] = 4;
        byte_1AB052 |= 1 << v51;
        return;
      case 10:
        byte_1AB04A = -1;
        netState_1AB03F = 4;
        return;
      case 11:
        v26 = byte_1AAF96[12 * v51];
        qmemcpy((void *)(3753 * v26 + (uint8_t*)players_197F98), a5 + 4, 0xEA9u);
        qmemcpy((void *)((uint8_t*)players_197F98 + 3753 * v51), a5 + 3833, 0xEA9u);
        v27 = numStars_19999A;
        v28 = 113 * numStars_19999A;
        v29 = &a5[numStars_19999A];
        while ( v28 > 0 )
        {
          v28 -= 113;
          v30 = v29[3756];
          --v29;
          --v27;
          *(_BYTE *)(v28 + ((uint8_t*)stars_19306C) + v26 + 103) = v30;
        }
        v31 = 12 * v51;
        byte_1AAF96[v31] = -1;
        byte_1AAF8B[v31] = 4;
        byte_1AB055[v26] = -1;
        byte_1AB05D[v26] = v51;
        v32 = sub_FA1A3(v26);   /* F5EE5 mov ecx, eax */
        v33 = v32;
        if ( v32 == -1 )
          return;
        v22 = 12 * v32;
        byte_1AB051 |= 1 << v33;
        goto LABEL_32;
      case 12:
        byte_1AB072[v51] = 1;
        return;
      case 13:
        netState_1AB03F = 13;
        return;
      case 14:
        qmemcpy(&word_1AAF70, a5, sizeof(word_1AAF70));
        goto LABEL_51;
      case 15:
        qmemcpy((void *)(dword_1AAF72 + 30720 * word_1AAF6E++), a5, a4);
        dword_1AAF6A += a4;
        if ( word_1AAF6E == word_1AAF70 )
        {
          if ( (uint8_t)++byte_1AAF89 == numPlayers_199998 )
            netState_1AB03F = 11;
          else
            netState_1AB03F = 9;
        }
        return;
      case 16:
        memset(byte_1AAF8B, 0, 180);
        goto LABEL_57;
      case 17:
        netState_1AB03F = 16;
        sub_F8C8E(a5);
        return;
      case 18:
        qmemcpy(&byte_1AAF8B[12 * v51 + 2], a5, 6u);
        byte_1AAF8B[12 * v51] = 17;
        return;
      case 19:
        sub_F93E3(a5);
        return;
      case 20:
        goto LABEL_61;
      case 21:
        if ( byte_199CB4 )
        {
          netState_1AB03F = 24;
        }
        else if ( word_1AB045 < 8 && players_197F98[word_1AB045].objective == 100 )
        {
LABEL_61:
          netState_1AB03F = 20;
        }
        else
        {
          netState_1AB03F = 22;
        }
        return;
      case 22:
        sub_F9C58(a5);
        return;
      case 23:
        qmemcpy((void *)dword_1AB04C, a5, 0x6CEu);
        netState_1AB03F = 25;
        return;
      case 24:
        byte_1AAF8B[12 * v51] = 14;
        byte_1AAF94[12 * v51] = -1;
        byte_1AB04B = 0;
        return;
      case 25:
        qmemcpy((void *)dword_1AB04C, a5, 0x6CEu);
        netState_1AB03F = 26;
        return;
      case 26:
LABEL_57:
        netState_1AB03F = 14;
        return;
      case 27:
        netState_1AB03F = 7;
        return;
      case 28:
        if ( byte_1AAF7E[currentPlayer_19999C] )
          return;
        qmemcpy((void *)((uint8_t*)players_197F98 + 3753 * v51), a5, 0xEA9u);
        v34 = numStars_19999A;
        v35 = 113 * numStars_19999A;
        v36 = &a5[numStars_19999A];
        while ( v35 > 0 )
        {
          v35 -= 113;
          v37 = v36[3752];
          --v36;
          --v34;
          *(_BYTE *)(v51 + v35 + ((uint8_t*)stars_19306C) + 103) = v37;
        }
        if ( netState_1AB03F == 41 && byte_1AB04A == v51 )
        {
          byte_1AB0CB = v51;
          v38 = ~(1 << v51);
          byte_1AB054 &= v38;
          audienceRequests_1AB069 &= v38;
          netState_1AB03F = 46;
          byte_1AB066 = byte_1AB04A > currentPlayer_19999C;
          return;
        }
        v39 = 1 << v51;
        if ( (((int)players_197F98[currentPlayer_19999C].unknown3680[0] >> v51) & 1) != 0 )
          goto LABEL_80;
        goto LABEL_81;
      case 29:
        qmemcpy((void *)((uint8_t*)players_197F98 + 3753 * v51), a5, 0xEA9u);
        if ( netState_1AB03F == 41 && byte_1AB04A == v51 )
        {
          byte_1AB0CB = v51;
          byte_1AB054 &= ~(1 << v51);
          netState_1AB03F = 46;
          v40 = ~(1 << v51);
          byte_1AB066 = 1;
LABEL_85:
          audienceRequests_1AB069 &= v40;
        }
        else
        {
          v39 = 1 << v51;
          if ( (((int)players_197F98[currentPlayer_19999C].unknown3680[0] >> v51) & 1) != 0 )
          {
LABEL_80:
            byte_1AB053 |= v39;
          }
          else
          {
LABEL_81:
            byte_1AB054 |= v39;
            audienceRequests_1AB069 |= v39;
          }
        }
        break;
      case 30:
        netState_1AB03F = 42;
        return;
      case 31:
        byte_1AB054 &= ~(1 << v51);
        audienceRequests_1AB069 &= ~(1 << v51);
        if ( netState_1AB03F == 43 && byte_1AB04A == v51 )
        {
          netState_1AB03F = 4;
          byte_1AB04A = -1;
          byte_1AB0CC = 0;
        }
        if ( netState_1AB03F == 46 && byte_1AB04A == v51 )
        {
          if ( byte_1AB0CC )
            netState_1AB03F = 4;
          else
            netState_1AB03F = 41;
          byte_1AB0CC = 0;
          byte_1AB0CB = -1;
        }
        return;
      case 32:
        netState_1AB03F = 44;
        word_1AAF68 = v50;
        qmemcpy(&numPlayers_199998, a5, sizeof(numPlayers_199998));
        qmemcpy((void *)(uint8_t*)players_197F98, a5 + 2, 3753 * numPlayers_199998);
        return;
      case 33:
        players_197F98[*(_DWORD *)a5].networkPlayerId = v50;
        dword_1AAF59 = -1;
        return;
      case 34:
        v41 = (uint8_t*)players_197F98;
        qmemcpy((void *)((uint8_t*)players_197F98 + 3753 * *(_DWORD *)a5), a5 + 4, 0xEA9u);
        qmemcpy((void *)(v41 + 3753 * *(_DWORD *)(a5 + 3829)), a5 + 3833, 0xEA9u);
        v42 = numStars_19999A;
        v43 = &a5[numStars_19999A];
        for ( j = 113 * numStars_19999A; j > 0; v43[3757] = *(_BYTE *)(*(_DWORD *)a5 + j + ((uint8_t*)stars_19306C) + 103) )
        {
          j -= 113;
          --v43;
          --v42;
        }
        return;
      case 35:
        v45 = 17 * colonies_192B18[*(_DWORD *)a5].planet;
        word_1AB043 = (uint16_t)colonies_192B18[*(_DWORD *)a5].planet;
        v46 = *(_BYTE *)(v45 + (uint8_t*)planets_1930D4 + 2);
        netState_1AB03F = 28;
        byte_1AB040 = v46;
        return;
      case 36:
        byte_1AAF8B[12 * v51] = 29;
        return;
      case 37:
        v47 = *(_DWORD *)a5;
        byte_1AAF8B[12 * v51] = 30;
        byte_1AB0CD = v47;
        return;
      case 38:
        if ( netState_1AB03F == 41 && byte_1AB04A == v51 )
          byte_1AB067 = 1;
        return;
      case 39:
        if ( !dword_1AA250 )
          return;
        v48 = v51;
        goto LABEL_111;
      case 40:
        sprintf(v54, "%s", aDec232024_0);
        if ( strcmp(a5 + 46, v54) )
        {
          sprintf(v52, (char *)dword_1AAEA8, a5 + 46, v54);
          ExitWithMessage_126487(v52, (int)v54);
        }
        do
        {
          --a5[40];
          players_197F98[(uint8_t)a5[40]].networkPlayerId = *(_WORD *)&a5[4 * (uint8_t)a5[40] + 6];
        }
        while ( a5[40] );
        return;
      case 41:
        byte_19B814[(uint8_t)*a5] = 1;
        players_197F98[(uint8_t)a5[1]].color = *a5;
        return;
      case 42:
        if ( !byte_19B814[(uint8_t)*a5] )
        {
          byte_19B814[(uint8_t)*a5] = 1;
          players_197F98[v51].color = *a5;
          byte_1AB08B[v51] = 1;
        }
        return;
      case 43:
        if ( !dword_1AA250 )
          return;
        v48 = 8;
LABEL_111:
        sub_DD351(v48, a5);
        return;
      case 44:
        qmemcpy(&word_1AAF70, a5, sizeof(word_1AAF70));
        netState_1AB03F = 15;
        goto LABEL_51;
      case 45:
      case 51:
        v19 = 30720 * word_1AAF6E;
        v18 = dword_1AAF72;
LABEL_25:
        qmemcpy((void *)(v19 + v18), a5, a4);
        ++word_1AAF6E;
        dword_1AAF6A += a4;
        return;
      case 46:
        byte_1AAF8B[12 * v51] = 31;
        return;
      case 47:
        netState_1AB03F = 32;
        return;
      case 48:
        qmemcpy(&word_1AAF70, a5, sizeof(word_1AAF70));
        netState_1AB03F = 34;
        goto LABEL_51;
      case 50:
        qmemcpy(&word_1AAF70, a5, sizeof(word_1AAF70));
        netState_1AB03F = 18;
LABEL_51:
        word_1AAF6E = 0;
        dword_1AAF6A = 0;
        MarkBlock_1112EC(mainPool_192ED4, 0xE1000);
        dword_1AAF72 = (int)(_DWORD*)AllocateNextBlock_110D3C((PoolMemType*)mainPool_192ED4, 0xE1000);
        return;
      case 52:
        byte_1AB094[v51] = 1;
        return;
      case 53:
      case 54:
        sub_FA8A2(v51, a5);
        return;
      case 55:
        if ( word_1AAF68 == word_1AAF5E )
          ExitWithMessage_126487((char *)dword_1AAEB8, (int)a5);
        byte_19B848[(uint8_t)*a5] = 1;
        players_197F98[(uint8_t)a5[1]].picture = *a5;
        return;
      case 56:
        v49 = (uint8_t)*a5;
        if ( !byte_19B848[v49] )
        {
          byte_19B848[v49] = 1;
          *(_BYTE *)(v10 + (uint8_t*)players_197F98 + 37) = *a5;
          byte_1AB0A7[v51] = 1;
        }
        return;
      case 57:
        players_197F98[currentPlayer_19999C].eliminated = 1;
        return;
      case 58:
        sub_2332C(*(int16_t *)a5, *((_WORD *)a5 + 2), *((_WORD *)a5 + 4));
        return;
      case 59:
        byte_19B848[(uint8_t)*a5] = 0;
        return;
      case 60:
        byte_19B848[(uint8_t)*a5] = 0;
        byte_1AB0AF[v51] = 1;
        return;
      case 61:
        byte_1AB0BF = 0;
        return;
      case 62:
        byte_1AB0C0 = 1;
        return;
      case 63:
        byte_1AB0C0 = 2;
        return;
      case 64:
        if ( !*(_DWORD *)a5 )
          byte_1AB0C1 = 0;
        return;
      case 65:
        AddRelationEvent_4E3B5(
          *(int16_t *)a5,
          *((_WORD *)a5 + 1),
          *((_WORD *)a5 + 2),
          *((_WORD *)a5 + 3),
          *((_WORD *)a5 + 4),
          *((_WORD *)a5 + 5));
        return;
      case 66:
        qmemcpy((void *)(v10 + (uint8_t*)players_197F98), a5, 0xEA9u);
        if ( netState_1AB03F != 46 || byte_1AB04A != v51 )
          return;
        v40 = ~(1 << v51);
        netState_1AB03F = 43;
        byte_1AB054 &= v40;
        goto LABEL_85;
      case 67:
        DeclareWar_51078(v51, *(_WORD *)a5);
        return;
    }
  }
}
// F594C: using guessed type int dword_F594C[16];
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192ED4: using guessed type int mainPool_192ED4;
// 19306C: using guessed type int stars_19306C;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199BDE: using guessed type char byte_199BDE;
// 199CAF: using guessed type char byte_199CAF;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB1: using guessed type char optNumPlayers_199CB1;
// 199CB2: using guessed type char galaxySize_199CB2;
// 199CB3: using guessed type char galaxyAge_199CB3;
// 199CB4: using guessed type char byte_199CB4;
// 199CB5: using guessed type char byte_199CB5;
// 1AA250: using guessed type int dword_1AA250;
// 1AAEA8: using guessed type int dword_1AAEA8;
// 1AAEB8: using guessed type int dword_1AAEB8;
// 1AAF59: using guessed type int dword_1AAF59;
// 1AAF5D: using guessed type char byte_1AAF5D;
// 1AAF5E: using guessed type int16_t word_1AAF5E;
// 1AAF68: using guessed type int16_t word_1AAF68;
// 1AAF6A: using guessed type int dword_1AAF6A;
// 1AAF6E: using guessed type int16_t word_1AAF6E;
// 1AAF70: using guessed type int16_t word_1AAF70;
// 1AAF72: using guessed type int dword_1AAF72;
// 1AAF89: using guessed type char byte_1AAF89;
// 1AB03F: using guessed type char netState_1AB03F;
// 1AB040: using guessed type char byte_1AB040;
// 1AB043: using guessed type int16_t word_1AB043;
// 1AB045: using guessed type int16_t word_1AB045;
// 1AB04A: using guessed type char byte_1AB04A;
// 1AB04B: using guessed type char byte_1AB04B;
// 1AB04C: using guessed type int dword_1AB04C;
// 1AB050: using guessed type char byte_1AB050;
// 1AB051: using guessed type char byte_1AB051;
// 1AB052: using guessed type char byte_1AB052;
// 1AB053: using guessed type char byte_1AB053;
// 1AB054: using guessed type char byte_1AB054;
// 1AB066: using guessed type char byte_1AB066;
// 1AB067: using guessed type char byte_1AB067;
// 1AB069: using guessed type char audienceRequests_1AB069;
// 1AB09C: using guessed type int16_t word_1AB09C;
// 1AB0BF: using guessed type char byte_1AB0BF;
// 1AB0C0: using guessed type char byte_1AB0C0;
// 1AB0C1: using guessed type char byte_1AB0C1;
// 1AB0CB: using guessed type char byte_1AB0CB;
// 1AB0CC: using guessed type char byte_1AB0CC;
// 1AB0CD: using guessed type char byte_1AB0CD;


//----- (000F67C1) --------------------------------------------------------
void sub_F67C1( unsigned int a1, unsigned int a2, unsigned int a3, char *a4)
{
  int v4; // esi
  int v5; // eax

  v4 = a1;
  v5 = sub_FA16C(a1);
  byte_1AB0DF = 1;
  if ( a2 < 0x7D0u )
  {
    if ( a2 < 0x3E8u )
      sub_F5A9F(v5, v4, a2, a3, a4);
    else
      sub_3FCD8(v4, a2, a3, a4);
  }
  else
  {
    sub_1F230(v4, a2, a3, (int)a4);
  }
  byte_1AB0DF = 0;
}
// 1AB0DF: using guessed type char byte_1AB0DF;


//----- (000F6816) --------------------------------------------------------
int NetSendMessage_F6816(int a1, int a2, int a3, unsigned int a4)
{
  char *v4; // edi
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  unsigned int v9; // esi
  int v10; // ecx
  int v11; // eax
  unsigned int v12; // esi
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int v18; // [esp+4h] [ebp-14h]
  int v19; // [esp+Ch] [ebp-Ch]
  uint16_t v20; // [esp+10h] [ebp-8h]
  char v21; // [esp+14h] [ebp-4h] BYREF

  a2 = (uint16_t)a2;   /* edx spilled to var_18 (word ptr): read as a word */
  v18 = a1;
  v4 = (char *)a3;
  v20 = a4;
  v5 = 1;
  byte_183608 = 1;
  if ( !a4 )
  {
    v20 = 1;
    v4 = &v21;
  }
  sub_1131F0(a1, 1);
  if ( !byte_1AB0DF )
    sub_1390BB(v6, 1, a3);
  v7 = word_1AAF5E;
  if ( word_1AAF5E == v18 )
  {
    sub_F67C1(v18, a2, v20, v4);
    v5 = 1;
  }
  else
  {
    LOBYTE(a3) = 0;
    do
    {
      sub_1131F0(v7, 1);
      if ( !byte_1AB0DF )
        sub_1390BB(v8, 1, a3);
      v7 = sub_139127();
    }
    while ( v7 );
    if ( v18 == 32766 )
    {
      v19 = -1;
      v9 = 3753 * numPlayers_199998 + (uint8_t*)players_197F98;
      while ( v9 > (uint8_t*)players_197F98 )
      {
        v10 = *(int16_t *)(v9 - 3710);
        v9 -= 3753;
        if ( v10 != -1 && *(_WORD *)(v9 + 43) != word_1AAF5E )
        {
          ++v7;
          v19 = v10;
        }
      }
      if ( v7 )
      {
        if ( v7 == 1 )
        {
          v7 = v19;
          v18 = v19;
        }
      }
      else
      {
        LOBYTE(a3) = 1;
      }
    }
    if ( !(_BYTE)a3 )
    {
      if ( byte_1AAF58 || v18 != 32766 )
      {
        sub_1131F0(v7, 1);
        if ( !byte_1AB0DF )
          sub_1390BB(v14, 1, a3);
        v5 = sub_139153(v18, a2, (int)v4, v20);
        sub_1131F0(v5, v5);
        if ( !byte_1AB0DF )
          sub_1390BB(v15, v5, (int)v4);
      }
      else
      {
        v11 = 3753 * numPlayers_199998;
        v12 = v11 + (uint8_t*)players_197F98;
        while ( v12 > (uint8_t*)players_197F98 )
        {
          v12 -= 3753;
          if ( *(int16_t *)(v12 + 43) > 0 )
          {
            LOWORD(v11) = *(_WORD *)(v12 + 43);
            if ( (_WORD)v11 != word_1AAF5E )
            {
              sub_1131F0(v11, v5);
              if ( !byte_1AB0DF )
                sub_1390BB(v13, v5, a3);
              a3 = (int)v4;
              v5 = sub_139153(*(int16_t *)(v12 + 43), a2, (int)v4, v20);
              sub_1131F0(v5, v5);
              if ( !byte_1AB0DF )
                sub_1390BB(v11, v5, (int)v4);
              if ( !v5 )
                ExitWithMessage_126487((char *)dword_1AAEC0, 0);
            }
          }
        }
      }
    }
    if ( !v5 )
      ExitWithMessage_126487((char *)dword_1AAEC0, 0);
  }
  byte_183608 = 0;
  return v5;
}
// F684C: v6 = eax left by sub_1131F0 (network send path), passed on to sub_1390BB as in the original
// F688A: v8 = eax left by sub_1131F0 (network send path), passed on to sub_1390BB as in the original
// F6964: v13 = eax left by sub_1131F0 (network send path), passed on to sub_1390BB as in the original
// F69B7: v14 = eax left by sub_1131F0 (network send path), passed on to sub_1390BB as in the original
// F69DE: v15 = eax left by sub_1131F0 (network send path), passed on to sub_1390BB as in the original
// 183608: using guessed type char byte_183608;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 1AAEC0: using guessed type int dword_1AAEC0;
// 1AAF58: using guessed type char byte_1AAF58;
// 1AAF5E: using guessed type int16_t word_1AAF5E;
// 1AB0DF: using guessed type char byte_1AB0DF;


//----- (000F69FE) --------------------------------------------------------
int sub_F69FE(int a1, int a2, int a3, int16_t *a4)
{
  int v4; // eax
  int v5; // edx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  void *v11; // esi
  int v12; // eax
  int v13; // ebx
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // ebx
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // [esp+0h] [ebp-1DDCh] BYREF
  _BYTE v25[3825]; // [esp+4h] [ebp-1DD8h] BYREF
  int v26; // [esp+EF5h] [ebp-EE7h]
  _BYTE v27[3753]; // [esp+EF9h] [ebp-EE3h] BYREF
  int16_t v28; // [esp+1DA2h] [ebp-3Ah] BYREF
  int v29; // [esp+1DA4h] [ebp-38h] BYREF
  char v30; // [esp+1DA8h] [ebp-34h]
  int v31; // [esp+1DACh] [ebp-30h]
  int v32; // [esp+1DB0h] [ebp-2Ch]
  int v33; // [esp+1DB4h] [ebp-28h]
  int v34; // [esp+1DB8h] [ebp-24h]
  _BYTE v35[4]; // [esp+1DBCh] [ebp-20h] BYREF
  _BYTE v36[4]; // [esp+1DC0h] [ebp-1Ch] BYREF
  char v37; // [esp+1DC4h] [ebp-18h]
  char v38[4]; // [esp+1DC8h] [ebp-14h] BYREF
  char v39[4]; // [esp+1DCCh] [ebp-10h] BYREF
  uint8_t v40; // [esp+1DD0h] [ebp-Ch]
  char v41[4]; // [esp+1DD4h] [ebp-8h] BYREF
  char v42[4]; // [esp+1DD8h] [ebp-4h] BYREF

  if ( (gameMode_199F3A == 2 || gameMode_199F3A == 3) && !byte_183609 && !byte_1AB0DF )
  {
    byte_183609 = 1;
    sub_1390BB(a1, a2, a3);
    if ( byte_1AB09E )
    {
      if ( numPlayers_199998 )
      {
        v4 = (uint8_t)byte_18360A / numPlayers_199998;
        v5 = (uint8_t)byte_18360A % numPlayers_199998;
      }
      else
      {
        v5 = -1;
      }
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
      ++byte_18360A;
      v31 = v5;
      if ( v5 != -1 && !sub_139127() )
      {
        v40 = 0;
        if ( netState_1AB03F == 4 || netState_1AB03F == 8 )
        {
          v6 = v31;
          if ( !byte_1AB09F[v31] )
          {
            v5 = 3753 * v31;
            byte_1AB09F[v31] = 1;
            v7 = (int16_t)players_197F98[v6].networkPlayerId;
            if ( v7 != -1 )
            {
              v5 = 54;
              v40 = 1;
              NetSendMessage_F6816(v7, 54, 0, 0);
            }
          }
        }
        if ( !v40 && (((int)(uint8_t)byte_1AB050 >> v31) & 1) != 0 )
        {
          v38[0] = byte_1AAF96[12 * v31];
          byte_1AB050 &= ~(1 << v31);
          v8 = (int16_t)players_197F98[v31].networkPlayerId;
          v5 = 7;
          v40 = 1;
          NetSendMessage_F6816(v8, 7, (int)v38, 1u);
        }
        v33 = numPlayers_199998;
        v37 = 1 << v31;
        v32 = 3753 * v31;
        v34 = 3753 * numPlayers_199998;
        while ( v33 > 0 )
        {
          v9 = (int)(uint8_t)byte_1AB055[--v33] >> v31;
          v34 -= 3753;
          if ( (v9 & 1) != 0 )
          {
            v24 = v33;
            v10 = (uint8_t)byte_1AB05D[v33];
            qmemcpy(v25, (void *)((uint8_t*)players_197F98 + v34), 0xEA9u);
            v26 = v10;
            v11 = (void *)((uint8_t*)players_197F98 + 3753 * v10);
            v12 = numStars_19999A;
            qmemcpy(v27, v11, sizeof(v27));
            a4 = &v28;
            v13 = 113 * numStars_19999A;
            while ( v12 > 0 )
            {
              v13 -= 113;
              v25[--v12 + 3753] = *(_BYTE *)(v33 + v13 + ((uint8_t*)stars_19306C) + 103);
            }
            if ( currentPlayer_19999C != v31
              && (uint8_t)byte_1AB05D[v33] != v31
              && *(_BYTE *)(v32 + (uint8_t*)players_197F98 + 40) == 100
              && !v40
              && byte_1AB094[v31] )
            {
              v14 = *(int16_t *)(v32 + (uint8_t*)players_197F98 + 43);
              v40 = 1;
              NetSendMessage_F6816(v14, 34, (int)&v24, 0x1DA2u);
            }
            v5 = v33;
            byte_1AB055[v33] &= ~v37;
          }
        }
        if ( !v40 && (((int)(uint8_t)byte_1AB051 >> v31) & 1) != 0 )
        {
          v42[0] = byte_1AAF96[12 * v31];
          if ( (((int)(uint8_t)byte_1AB055[v42[0]] >> v31) & 1) == 0 )
          {
            byte_1AB051 &= ~(1 << v31);
            v15 = (int16_t)players_197F98[v31].networkPlayerId;
            v5 = 6;
            v40 = 1;
            NetSendMessage_F6816(v15, 6, (int)v42, 1u);
          }
        }
        if ( !v40 && (((int)(uint8_t)byte_1AB052 >> v31) & 1) != 0 )
        {
          v39[0] = byte_1AAF96[12 * v31];
          byte_1AB052 &= ~(1 << v31);
          v16 = (int16_t)players_197F98[v31].networkPlayerId;
          v5 = 9;
          v40 = 1;
          NetSendMessage_F6816(v16, 9, (int)v39, 1u);
        }
        if ( !v40 && (((int)(uint8_t)byte_1AB053 >> v31) & 1) != 0 )
        {
          byte_1AB053 &= ~(1 << v31);
          v17 = (int16_t)players_197F98[v31].networkPlayerId;
          v5 = 29;
          v40 = 1;
          NetSendMessage_F6816(v17, 29, 0, 0);
        }
        if ( !v40 )
        {
          v5 = currentPlayer_19999C;
          if ( currentPlayer_19999C != v31 )
          {
            v18 = (uint8_t*)players_197F98 + 3753 * v31;
            if ( *(_BYTE *)(v18 + 40) == 100 && byte_1AB07A[v31] != byte_1AAF76[currentPlayer_19999C] )
            {
              v29 = byte_1AAF76[currentPlayer_19999C];
              v30 = byte_1AAF7E[currentPlayer_19999C];
              byte_1AB07A[v31] = v29;
              v5 = 4;
              v19 = *(int16_t *)(v18 + 43);
              v40 = 1;
              NetSendMessage_F6816(v19, 4, (int)&v29, 5u);
            }
          }
        }
        if ( !v40
          && word_1AAF86 == word_1AAF5E
          && (uint8_t)netState_1AB03F >= 0xEu
          && (uint8_t)netState_1AB03F < 0x23u )
        {
          sub_EAAA1(v40, v5, (int)a4);
        }
        if ( !v40 && byte_1AB08B[v31] )
        {
          v35[0] = players_197F98[v31].color;
          v35[1] = v31;
          byte_1AB08B[v31] = 0;
          v40 = 1;
          NetSendMessage_F6816(32766, 43, (int)v35, 2u);
        }
        if ( !v40 && byte_1AB0A7[v31] )
        {
          v36[0] = players_197F98[v31].picture;
          v36[1] = v31;
          byte_1AB0A7[v31] = 0;
          v40 = 1;
          NetSendMessage_F6816(32766, 57, (int)v36, 2u);
        }
        if ( !v40 && byte_1AB0AF[v31] )
        {
          v41[0] = players_197F98[v31].picture;
          v20 = v31;
          byte_1AB0AF[v31] = 0;
          byte_1AB0B7[v20] = 1;
          v40 = 1;
          NetSendMessage_F6816(32766, 61, (int)v41, 1u);
        }
        if ( !v40 )
        {
          v21 = v31;
          if ( byte_1AB0B7[v31] )
          {
            byte_1AB0B7[v31] = 0;
            v22 = (int16_t)players_197F98[v21].networkPlayerId;
            v40 = 1;
            NetSendMessage_F6816(v22, 63, 0, 0);
          }
        }
        if ( !v40 && byte_1AB0CB != -1 )
        {
          v23 = (int16_t)players_197F98[byte_1AB04A].networkPlayerId;
          byte_1AB0CB = -1;
          NetSendMessage_F6816(v23, 68, (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C, 0xEA9u);
        }
      }
    }
    byte_183609 = 0;
  }
  return a1;   /* F6A17 jnz locret_FA388: eax kept (network turn: the last call's eax) */
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 183609: using guessed type char byte_183609;
// 18360A: using guessed type char byte_18360A;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F3A: using guessed type char gameMode_199F3A;
// 1AAF5E: using guessed type int16_t word_1AAF5E;
// 1AAF86: using guessed type int16_t word_1AAF86;
// 1AB03F: using guessed type char netState_1AB03F;
// 1AB04A: using guessed type char byte_1AB04A;
// 1AB050: using guessed type char byte_1AB050;
// 1AB051: using guessed type char byte_1AB051;
// 1AB052: using guessed type char byte_1AB052;
// 1AB053: using guessed type char byte_1AB053;
// 1AB09E: using guessed type char byte_1AB09E;
// 1AB0CB: using guessed type char byte_1AB0CB;
// 1AB0DF: using guessed type char byte_1AB0DF;


