#include <stdarg.h>
#include "orion_common.h"

/* ship refit (0xC0ED4 - 0xC20AF) */

//----- (000C0ED4) --------------------------------------------------------
_DWORD *LoadRefitGraphics_C0ED4()
{
  _DWORD *result; // eax

  dword_1830D2 = (int)LbxReloadNext_126B42((int)aRefitpupLbx, 0, mainPool_192ED4);
  dword_1830DA = (int)LbxReloadNext_126B42((int)aRefitpupLbx, 1, mainPool_192ED4);
  dword_1830D6 = (int)LbxReloadNext_126B42((int)aRefitpupLbx, 2, mainPool_192ED4);
  result = LbxReloadNext_126B42((int)aRefitpupLbx, 3, mainPool_192ED4);
  dword_1830DE = (int)result;
  return result;
}
// 1830D2: using guessed type int dword_1830D2;
// 1830D6: using guessed type int dword_1830D6;
// 1830DA: using guessed type int dword_1830DA;
// 1830DE: using guessed type int dword_1830DE;
// 192ED4: using guessed type int mainPool_192ED4;


//----- (000C0F3E) --------------------------------------------------------
int sub_C0F3E(int16_t *a1, int16_t *a2)
{
  int v3; // esi
  int result; // eax
  int16_t v5; // ax

  v3 = 5 * ((word_19FA28 + 5) / 5);
  result = v3;
  if ( (int16_t)v3 >= 15 )
  {
    if ( (int16_t)v3 - 15 - *a1 != *a2 )
    {
      v5 = v3 - 15 - *a2;
      *a1 = v5;
      *a1 = 5 * (v5 / 5);
      result = word_1830CC;
      redrawBackground_182ACA = 1;
      word_1830CE = v3 - 15 - word_1830CC;
    }
  }
  else
  {
    *a2 = -1;
    *a1 = 0;
  }
  return result;
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830CC: using guessed type int16_t word_1830CC;
// 1830CE: using guessed type int16_t word_1830CE;
// 19FA28: using guessed type int16_t word_19FA28;


//----- (000C0FBD) --------------------------------------------------------
void sub_C0FBD()
{
  int v0; // edi
  int v1; // esi

  sub_C0F3E(&word_1830CC, &word_1830CE);
  if ( word_19FA28 >= 15 )
  {
    v0 = (int16_t)(335 * word_1830CC / word_19FA28 + 69);
    v1 = (int16_t)(335 * (word_1830CC + 15) / (5 * ((word_19FA28 + 5) / 5)) + 69);
    Fill_128C32(468, v0, 478, v1, 229);
    DrawLine_134D2D(468, v0, 478, v0, 230);
    DrawLine_134D2D(468, v0, 468, v1, 230);
    DrawLine_134D2D(478, v0, 478, v1, 228);
    DrawLine_134D2D(468, v1, 478, v1, 228);
    PutPixel_12972D(468, 69, 80);
    PutPixel_12972D(478, 69, 80);
    PutPixel_12972D(468, 404, 80);
    PutPixel_12972D(478, 404, 80);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC12A5 je epilog funkce */
}
// 1830CC: using guessed type int16_t word_1830CC;
// 1830CE: using guessed type int16_t word_1830CE;
// 19FA28: using guessed type int16_t word_19FA28;


//----- (000C10EA) --------------------------------------------------------
unsigned int sub_C10EA()
{
  _WORD *v0; // ecx
  int v1; // eax
  _WORD *v2; // ecx
  int v3; // eax
  _WORD *v4; // ecx
  int v5; // eax
  int16_t v6; // ax
  _BYTE *v7; // eax
  unsigned int result; // eax
  _BYTE *v9; // [esp-10h] [ebp-14h]
  _BYTE *v10; // [esp-10h] [ebp-14h]
  _BYTE *v11; // [esp-10h] [ebp-14h]
  _BYTE *v12; // [esp-10h] [ebp-14h]

  sub_C1209();
  v9 = (_BYTE *)GetEString_CDF5C(137);
  v0 = (_WORD *)dword_1830D6;
  v1 = GetEString_CDF5C(12);
  word_19F9FE = (uint16_t)AddButtonField_1151B0(469, 407, v1, v0, v9, 40);
  v10 = (_BYTE *)GetEString_CDF5C(11);
  v2 = (_WORD *)dword_1830DA;
  v3 = GetEString_CDF5C(12);
  word_19FA00 = (uint16_t)AddButtonField_1151B0(468, 46, v3, v2, v10, 40);
  v11 = (_BYTE *)GetEString_CDF5C(12);
  v4 = (_WORD *)dword_1830DE;
  v5 = GetEString_CDF5C(12);
  word_19FA02 = (uint16_t)AddButtonField_1151B0(274, 440, v5, v4, v11, 40);
  v12 = (_BYTE *)GetEString_CDF5C(12);
  v6 = 5 * ((word_19FA28 + 5) / 5);
  word_19FA04 = sub_115478(468, 69, 0, v6, 0, v6 - 15, 11, 336, (int)&word_1830CE, v12, 0);
  v7 = (_BYTE *)GetEString_CDF5C(12);
  result = AddHiddenField_11438B(0, 0, 639, 479, v7, 0);
  word_19F9FC = result;
  return result;
}
// 1830CE: using guessed type int16_t word_1830CE;
// 1830D6: using guessed type int dword_1830D6;
// 1830DA: using guessed type int dword_1830DA;
// 1830DE: using guessed type int dword_1830DE;
// 19F9FC: using guessed type int16_t word_19F9FC;
// 19F9FE: using guessed type int16_t word_19F9FE;
// 19FA00: using guessed type int16_t word_19FA00;
// 19FA02: using guessed type int16_t word_19FA02;
// 19FA04: using guessed type int16_t word_19FA04;
// 19FA28: using guessed type int16_t word_19FA28;


//----- (000C1209) --------------------------------------------------------
unsigned int sub_C1209()
{
  int16_t i; // si
  int v1; // edi
  _BYTE *v2; // eax
  unsigned int result; // eax

  for ( i = 0; i < 15; ++i )
  {
    v1 = 2 * i;
    if ( *(int16_t *)(v1 + dword_19FA14) == -1 )
    {
      result = dword_19FA20;
      *(_WORD *)(v1 + dword_19FA20) = -1000;
    }
    else
    {
      v2 = (_BYTE *)GetEString_CDF5C(12);
      result = AddHiddenField_11438B(60 * (i % 5) + 161, 61 * (i / 5) + 49, 60 * (i % 5) + 216, 61 * (i / 5) + 105, v2, 0);
      *(_WORD *)(dword_19FA20 + 2 * i) = result;
    }
  }
  return result;
}
// 19FA14: using guessed type int dword_19FA14;
// 19FA20: using guessed type int dword_19FA20;


//----- (000C12AB) --------------------------------------------------------
int sub_C12AB()
{
  int16_t v0; // dx
  int16_t i; // bx
  int result; // eax

  v0 = 0;
  for ( i = 0; i < 500; ++i )
  {
    result = 129 * i + (uint8_t*)ships_197F9C;
    if ( *(char *)(result + 99) == currentPlayer_19999C
      && *(char *)(result + 100) < 3
      && *(_WORD *)(result + 101) == word_199830
      && !*(_BYTE *)(result + 17)
      && v0 < 500 )
    {
      result = v0++;
      *(_WORD *)(dword_19FA14 + 2 * result) = i;
    }
  }
  word_19FA28 = v0;
  while ( v0 < 500 )
  {
    result = v0++;
    *(_WORD *)(dword_19FA14 + 2 * result) = -1;
  }
  return result;
}
// 197F9C: using guessed type int ships_197F9C;
// 199830: using guessed type int16_t word_199830;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19FA14: using guessed type int dword_19FA14;
// 19FA28: using guessed type int16_t word_19FA28;


//----- (000C132A) --------------------------------------------------------
void sub_C132A( int a1, int a2)
{
  int v3; // esi
  int16_t v4; // ax
  char v5; // al
  int16_t v6; // ax
  type_ship *v7; // eax
  int v8; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  sub_BAAC5(60 * (a2 % 5) + 188, 61 * (a2 / 5) + 77, a1);
  v4 = GetStarPlanet_79C54(word_199830, word_199832);
  v5 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * planets_1930D4[v4].colony), -(int16_t)(a1 + 100));   /* wave 182: result in al */
  if ( v5 )
  {
    v7 = &ships_197F9C[v3];
    if ( (int8_t)v7->design.builder == currentPlayer_19999C )
    {
      if ( v7->design.picture != 44 )
        goto LABEL_8;
      sub_BB012(1u, 1u);
      v6 = 362;
    }
    else
    {
      sub_BB012(1u, 1u);
      v6 = 216;
    }
  }
  else
  {
    sub_BB012(1u, 1u);
    v6 = 395;
  }
  v8 = GetEString_CDF5C(v6);
  /* wave 185: C141E eax = cx = edi + 0A1h (C13A3), edx = bx = var_8 + 31h (C13B5), ebx = 37h, ecx = 38h */
  sub_1031C6((int16_t)(60 * (a2 % 5) + 161), (int16_t)(61 * (a2 / 5) + 49), 55, 56, v8, 2);
LABEL_8:
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC1875 je epilog funkce */
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 19999C: using guessed type int16_t currentPlayer_19999C;


//----- (000C143E) --------------------------------------------------------
void sub_C143E( int a1)
{
  int v1; // edx
  type_ship *v2; // ecx
  _BYTE v3[10000]; // [esp+0h] [ebp-2710h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 129 * a1;
  v2 = ships_197F9C;
  SetColonyFont_BB04E(1u);
  FormatShipDesignSpecs_B0CF6(v1 + ((int)(intptr_t)v2), (int)v3, 1);
  /* vlna 95: asm 0xC148F - eax=0A8h, edx=0F8h, ebx=11Bh, ecx=0A9h */
  sub_1031AA(168, 248, 283, 169, (int)v3, 0);
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000C1499) --------------------------------------------------------
void sub_C1499()
{
  int16_t i; // bx
  int v1; // eax

  SetColonyFont_BB04E(1u);
  for ( i = 0; i < 15; ++i )
  {
    v1 = *(int16_t *)(dword_19FA14 + 2 * (i + word_1830CC));
    if ( v1 != -1 )
    {
      if ( redrawBackground_182ACA )
        sub_C132A(v1, i);
    }
  }
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830CC: using guessed type int16_t word_1830CC;
// 19FA14: using guessed type int dword_19FA14;


//----- (000C14E8) --------------------------------------------------------
void DrawChooseRefitShip_C14E8()
{
  int16_t v0; // ax

  if ( redrawBackground_182ACA )
  {
    SetColonyShadowFont_BAEFE();
    SetPageOff_124D41();
    CallStoredFunction_107C2(&dword_19FA1C);
    redrawBackground_182ACA = 1;
    FlicDraw_12A478(147, 6, dword_1830D2);
    sub_C0FBD();
    sub_C1499();
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
    if ( word_1830E2 == -1 )
      return;
    v0 = *(_WORD *)(dword_19FA14 + 2 * word_1830E2);
  }
  else
  {
    sub_C0FBD();
    if ( word_1830E2 == -1 )
      return;
    v0 = *(_WORD *)(2 * word_1830E2 + dword_19FA14);
  }
  sub_C143E(v0);
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830D2: using guessed type int dword_1830D2;
// 1830E2: using guessed type int16_t word_1830E2;
// 19FA14: using guessed type int dword_19FA14;
// 19FA1C: using guessed type int (*dword_19FA1C)(void);


//----- (000C1576) --------------------------------------------------------
int RefitListClick_C1576(_WORD *a1, _WORD *a2)
{
  int i; // edi
  int v4; // ebx
  int v5; // ecx
  int16_t v6; // ax
  char v7; // al
  int v8; // eax
  char *v9; // eax
  int16_t v10; // ax
  int v12; // eax
  int16_t j; // di
  int v14; // eax
  int16_t v15; // ax
  int v16; // eax
  int16_t *v17; // [esp-4h] [ebp-208h]
  _BYTE v18[500]; // [esp+0h] [ebp-204h] BYREF
  int v19; // [esp+1F4h] [ebp-10h]
  int v20; // [esp+1F8h] [ebp-Ch]
  _WORD *v21; // [esp+1FCh] [ebp-8h]
  int v22; // [esp+200h] [ebp-4h]

  v21 = a2;
  word_1830E2 = -1;
  for ( i = 0; (int16_t)i < 15; ++i )
  {
    v4 = 2 * ((int16_t)i + word_1830CC);
    LOWORD(v4) = *(_WORD *)(dword_19FA14 + v4);
    if ( *(_WORD *)(dword_19FA20 + 2 * (int16_t)i) == *a1 && (int16_t)v4 != -1 )
    {
      v5 = 129 * (int16_t)v4;
      if ( *(_BYTE *)(v5 + (uint8_t*)ships_197F9C + 92) == 44 )
      {
        v6 = 575;
      }
      else
      {
        v20 = (int16_t)-(int16_t)(v4 + 100);
        v19 = 17 * GetStarPlanet_79C54(word_199830, word_199832);
        v7 = CanColonyBuild_E11BC((char *)((uint8_t*)colonies_192B18 + 361 * *(int16_t *)(v19 + (uint8_t*)planets_1930D4)), v20);   /* wave 182: result in al */
        if ( v7 )
        {
          if ( *(char *)(v5 + (uint8_t*)ships_197F9C + 93) == currentPlayer_19999C )
          {
            v8 = *(int16_t *)(v5 + (uint8_t*)ships_197F9C + 116);
            if ( v8 == -1
              || (v17 = FormatLeaderTitle_97588(v8, 0),
                  v9 = (char *)GetEString_CDF5C(530),
                  sprintf(v18, v9, v17),
                  !(int16_t)ConfirmDialog_77658((int)v18)) )   /* C1688 test ax, ax */
            {
              word_1830D0 = 1;
            }
            else
            {
              UnassignLeader_944A3(*(_WORD *)(v5 + (uint8_t*)ships_197F9C + 116), i);
              word_1830D0 = 1;
              *(_WORD *)(v5 + (uint8_t*)ships_197F9C + 116) = -1;
            }
            return v4;
          }
          v6 = 573;
        }
        else
        {
          v6 = 574;
        }
      }
      v12 = GetEString_CDF5C(v6);
      sub_C5B5F(v12);
      redrawBackground_182ACA = 1;
    }
  }
  for ( j = 0; j < 15; ++j )
  {
    v14 = j + word_1830CC;
    LOWORD(v14) = *(_WORD *)(dword_19FA14 + 2 * v14);
    v22 = v14;
    if ( *(_WORD *)(dword_19FA20 + 2 * j) == *v21 && (int16_t)v22 != -1 )
    {
      v20 = (int16_t)(61 * (j / 5) + 49);
      sub_C5DE7(60 * (j % 5) + 161, 61 * (j / 5) + 49, 55, 56, 1, 1, 2);
      word_1830E2 = j + word_1830CC;
    }
  }
  if ( word_19F9FE == *a1 && *(int16_t *)(dword_19FA14 + 2 * word_1830CC + 30) != -1 )
  {
    v15 = word_1830CC + 5;
    if ( word_1830CC + 5 > 500 )
      v15 = 500;
    word_1830CC = v15;
    word_1830CE = 5 * ((word_19FA28 + 5) / 5) - 15 - v15;
    redrawBackground_182ACA = 1;
    sub_C0F3E(&word_1830CC, &word_1830CE);
  }
  if ( word_19FA00 == *a1 )
  {
    v16 = word_1830CC - 5;
    if ( v16 < 0 )
      LOWORD(v16) = 0;
    word_1830CC = v16;
    word_1830CE = 5 * ((word_19FA28 + 5) / 5) - 15 - v16;
    sub_C0F3E(&word_1830CC, &word_1830CE);
    redrawBackground_182ACA = 1;
  }
  if ( word_19FA02 == *a1 )
    word_1830D0 = 1;
  if ( word_19994C )
  {
    redrawBackground_182ACA = 1;
    word_19994C = 0;
  }
  return -1;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830CC: using guessed type int16_t word_1830CC;
// 1830CE: using guessed type int16_t word_1830CE;
// 1830D0: using guessed type int16_t word_1830D0;
// 1830E2: using guessed type int16_t word_1830E2;
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F9C: using guessed type int ships_197F9C;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 19994C: using guessed type int16_t word_19994C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F9FE: using guessed type int16_t word_19F9FE;
// 19FA00: using guessed type int16_t word_19FA00;
// 19FA02: using guessed type int16_t word_19FA02;
// 19FA14: using guessed type int dword_19FA14;
// 19FA20: using guessed type int dword_19FA20;
// 19FA28: using guessed type int16_t word_19FA28;


//----- (000C187B) --------------------------------------------------------
int ChooseRefitShip_C187B(int16_t *a1)
{
  int v1; // edx
  int v2; // eax
  char v4[1000]; // [esp+0h] [ebp-7F0h] BYREF
  char v5[1000]; // [esp+3E8h] [ebp-408h] BYREF
  _BYTE v6[24]; // [esp+7D0h] [ebp-20h] BYREF
  int v7; // [esp+7E8h] [ebp-8h] BYREF
  char *v8; // [esp+7ECh] [ebp-4h] BYREF

  v7 = 0;
  memset(v6, 0, sizeof(v6));
  dword_19FA18 = (int)v6;
  dword_19FA14 = (int)(intptr_t)v4;   /* wave 183: 1000 B buffers, were 1 byte */
  dword_19FA20 = (int)(intptr_t)v5;
  sub_C12AB();
  word_1830CE = 5 * ((word_19FA28 + 5) / 5) - 15;
  word_1830CC = 0;
  MarkBlock_1112EC(mainPool_192ED4, (word_19FA28 + 5) % 5);
  SetColonyShadowFont_BAEFE();
  word_1830D0 = 0;
  LoadRefitGraphics_C0ED4();
  GetAutoFunction_107AF(&dword_19FA1C);
  DeactivateAutoFunction_119281();
  AssignAutoFunction_1191CA((int)DrawChooseRefitShip_C14E8, 1);
  sub_CDB2A();
  ClearFields_11C2F0();
  sub_C10EA();
  v1 = 0;
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  DrawChooseRefitShip_C14E8();
  sub_124C08();
  redrawBackground_182ACA = 1;
  do
  {
    v7 = GetInput_1171AB(0, v1, 639, 479);
    v8 = GetHoverField_114177();
    DrawChooseRefitShip_C14E8();
    v1 = RefitListClick_C1576(&v7, &v8);
    v2 = TogglePagesWithAudio_1077D(v1, v1, 639, a1);
  }
  while ( !word_1830D0 );
  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA((int *)&dword_19FA1C);
  CopyBackToOff_124E36();
  ReleaseBlock_1113CC(mainPool_192ED4, v1);
  DisableClipping_12B65C();
  return v1;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830CC: using guessed type int16_t word_1830CC;
// 1830CE: using guessed type int16_t word_1830CE;
// 1830D0: using guessed type int16_t word_1830D0;
// 192ED4: using guessed type int mainPool_192ED4;
// 19FA14: using guessed type int dword_19FA14;
// 19FA18: using guessed type int dword_19FA18;
// 19FA1C: using guessed type int (*dword_19FA1C)(void);
// 19FA20: using guessed type int dword_19FA20;
// 19FA28: using guessed type int16_t word_19FA28;


//----- (000C19BA) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xC0EE3 */
int LoadCustomRefitGraphics_C19BA(void)
{
  int r1;
  int r2;
  int r3;
  int r4;

  r1 = LbxReloadNext_126B42((int)(intptr_t)&aRefitpupLbx, 4, (int)(intptr_t)mainPool_192ED4);
  dword_1830D2 = r1;
  r2 = LbxReloadNext_126B42((int)(intptr_t)&aRefitpupLbx, 1, (int)(intptr_t)mainPool_192ED4);
  dword_1830DA = r2;
  r3 = LbxReloadNext_126B42((int)(intptr_t)&aRefitpupLbx, 2, (int)(intptr_t)mainPool_192ED4);
  dword_1830D6 = r3;
  r4 = LbxReloadNext_126B42((int)(intptr_t)&aRefitpupLbx, 3, (int)(intptr_t)mainPool_192ED4);
  dword_1830DE = r4;
  return r4;
}


//----- (000C19D6) --------------------------------------------------------
void sub_C19D6()
{
  _WORD *v0; // ecx
  int v1; // eax
  int16_t v2; // si
  _BYTE *v3; // edx
  int v4; // eax
  _BYTE *v5; // eax
  int16_t v6; // si
  _BYTE *v7; // eax
  _BYTE *v8; // eax
  _BYTE *v9; // [esp-8h] [ebp-Ch]
  int16_t v10; // [esp+0h] [ebp-4h]

  v10 = -50;
  v9 = (_BYTE *)GetEString_CDF5C(12);
  v0 = (_WORD *)dword_1830DE;
  v1 = GetEString_CDF5C(12);
  v2 = 0;
  word_19FA02 = (uint16_t)AddButtonField_1151B0(274, 440, v1, v0, v9, 40);
  while ( 1 )
  {
    v3 = GetBuildItemName_B2FFA(v10);
    v4 = GetEString_CDF5C(12);
    if ( !strcmp(v4, v3) )
    {
      word_19FA06[v2] = -1000;
    }
    else
    {
      v5 = (_BYTE *)GetEString_CDF5C(12);
      word_19FA06[v2] = AddHiddenField_11438B(
                          161,
                          ((179 * (v2 + 1) - (__CFSHL__((179 * (v2 + 1)) >> 31, 3) + 8 * ((179 * (v2 + 1)) >> 31))) >> 3)
                        + 49,
                          478,
                          ((179 * (v2 + 2) - (__CFSHL__((179 * (v2 + 2)) >> 31, 3) + 8 * ((179 * (v2 + 2)) >> 31))) >> 3)
                        + 48,
                          v5,
                          41);
    }
    ++v2;
    --v10;
    if ( v2 >= (g_orion150 ? 6 : 5) )   /* 1.50 C1AA7: 6 */
    {
      v6 = v2 + 1;
      v7 = (_BYTE *)GetEString_CDF5C(12);
      word_19FA12 = AddHiddenField_11438B(   /* 1.50 C1AEB: +18h, C1AD3: +17h */
                      161,
                      ((179 * (v6 + 1) - (__CFSHL__((179 * (v6 + 1)) >> 31, 3) + 8 * ((179 * (v6 + 1)) >> 31))) >> 3)
                    + (g_orion150 ? 24 : 49),
                      478,
                      ((179 * (v6 + 2) - (__CFSHL__((179 * (v6 + 2)) >> 31, 3) + 8 * ((179 * (v6 + 2)) >> 31))) >> 3)
                    + (g_orion150 ? 23 : 48),
                      v7,
                      41);
      v8 = (_BYTE *)GetEString_CDF5C(12);
      word_19F9FC = AddHiddenField_11438B(0, 0, 639, 479, v8, 0);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC12A4 je epilog funkce */
    }
  }
}
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 1830DE: using guessed type int dword_1830DE;
// 19F9FC: using guessed type int16_t word_19F9FC;
// 19FA02: using guessed type int16_t word_19FA02;
// 19FA06: using guessed type int16_t word_19FA06[6];
// 19FA12: using guessed type int16_t word_19FA12;


//----- (000C1B2F) --------------------------------------------------------
void sub_C1B2F(int a1)
{
  _BYTE v2[10000]; // [esp+0h] [ebp-2710h] BYREF

  SetColonyFont_BB04E(1u);
  FormatShipDesignSpecs_B0CF6(a1, (int)v2, 0);
  sub_1031AA(168, 248, 305, 169, (int)(intptr_t)v2, 0);   /* wave 184: C1B63 jmp C1484 */
}


//----- (000C1B68) --------------------------------------------------------
void PickRefitDesign_C1B68()
{
  int16_t v0; // di
  int16_t v1; // cx
  char v2; // al
  _BYTE *v3; // edx
  int v4; // eax
  _BYTE *v5; // eax
  int16_t v6; // si
  char v7; // al
  int16_t v8; // cx
  int v9; // eax
  char *v10; // eax
  int64_t v11; // rax
  type_ship *v12; // [esp-4h] [ebp-1FCh]
  _BYTE v13[500]; // [esp+0h] [ebp-1F8h] BYREF
  int v14; // [esp+1F4h] [ebp-4h]

  v0 = -50;
  v1 = 0;
  while ( 1 )
  {
    v2 = 0;
    if ( word_19FA06[v1] == word_1830E6 )
      v2 = ships_197F9C[word_19FA26].design.size == *(_BYTE *)(3753 * currentPlayer_19999C
                                                                         + (uint8_t*)players_197F98
                                                                         + 99 * v1
                                                                         + 822);
    if ( ships_197F9C[word_19FA26].design.size == *(_BYTE *)(99 * v1
                                                                       + (uint8_t*)players_197F98
                                                                       + 3753 * currentPlayer_19999C
                                                                       + 822) )
      ++v2;
    sub_BAFC9(4u, v2);
    v3 = GetBuildItemName_B2FFA(v0);
    v4 = GetEString_CDF5C(12);
    if ( strcmp(v4, v3) )
    {
      v5 = GetBuildItemName_B2FFA(v0);
      v14 = v1;
      v6 = ((179 * (v1 + 1) - (__CFSHL__((179 * (v1 + 1)) >> 31, 3) + 8 * ((179 * (v1 + 1)) >> 31))) >> 3) + 49;
      Print_1212B3(183, v6, (int)v5);
      PrintRight_1210B7(
        457,
        v6,
        (int)shipSizeNameA_18003A[*(uint8_t *)(99 * v1 + (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 822)]);
      PrintCentered_1210FD(320, v6, (int)asc_179DFD);
    }
    ++v1;
    --v0;
    if ( v1 >= (g_orion150 ? 6 : 5) )   /* 1.50 C1CB3: 6 */
    {
      v7 = 1;
      v8 = v1 + 1;
      if ( word_19FA12 == word_1830E6 )
        v7 = 2;
      sub_BAFC9(4u, v7);
      v9 = GetEString_CDF5C(800);
      PrintCentered_1210FD(
        320,
        ((179 * (v8 + 1) - (__CFSHL__((179 * (v8 + 1)) >> 31, 3) + 8 * ((179 * (v8 + 1)) >> 31))) >> 3)
      + (g_orion150 ? 24 : 49),   /* 1.50 C1D04: +18h */
        v9);
      v12 = &ships_197F9C[word_19FA26];
      v10 = (char *)GetEString_CDF5C(801);
      v11 = sprintf(v13, v10, (char *)(intptr_t)((int)(intptr_t)v12));
      sub_BAFC9(4u, 1);   /* C1D3A mov edx, 1 */
      PrintCentered_1210FD(320, 20, (int)v13);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xC12A4 je epilog funkce */
    }
  }
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 138B90: using guessed type int strcmp(_DWORD, _DWORD);
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 1830E6: using guessed type int16_t word_1830E6;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19FA06: using guessed type int16_t word_19FA06[6];
// 19FA12: using guessed type int16_t word_19FA12;
// 19FA26: using guessed type int16_t word_19FA26;


//----- (000C1D6B) --------------------------------------------------------
void DrawChooseCustomRefitShip_C1D6B()
{
  int v0; // ecx
  int v1; // eax
  _BYTE v2[10000]; // [esp+0h] [ebp-2710h] BYREF

  if ( redrawBackground_182ACA )
  {
    SetColonyShadowFont_BAEFE();
    SetPageOff_124D41();
    CallStoredFunction_107C2(&dword_19FA1C);
    redrawBackground_182ACA = 1;
    FlicDraw_12A478(147, 6, dword_1830D2);
    PickRefitDesign_C1B68();
    CopyOffToBack_124DEC();
    redrawBackground_182ACA = 0;
  }
  else
  {
    PickRefitDesign_C1B68();
  }
  if ( word_1830E4 != -1 )
  {
    v0 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 806 + 99 * word_1830E4;
    SetColonyFont_BB04E(1u);
    FormatShipDesignSpecs_B0CF6(v0, (int)v2, 0);
    /* vlna 95: asm 0xC1E26 - eax=0A8h, edx=0F8h, ebx=131h, ecx=0A9h */
    sub_1031AA(168, 248, 305, 169, (int)v2, 0);
  }
  if ( word_19FA12 == word_1830E6 )
  {
    sub_BAFC9(g_orion150 ? 3u : 4u, 1);   /* 1.50 C1E40: 3 */
    v1 = GetEString_CDF5C(802);
    /* vlna 121: asm 0xC1E26 - eax=0A8h, edx=0F8h, ebx=131h, ecx=0A9h
       (ecx zustava z drivejsiho `mov ecx, 0A9h` pred sub_BAFC9) */
    sub_10323B(168, 248, 305, 169, v1, 2);
  }
}
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830D2: using guessed type int dword_1830D2;
// 1830E4: using guessed type int16_t word_1830E4;
// 1830E6: using guessed type int16_t word_1830E6;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19FA12: using guessed type int16_t word_19FA12;
// 19FA1C: using guessed type int (*dword_19FA1C)(void);


//----- (000C1E74) --------------------------------------------------------
int QuickRefitPopup_C1E74(int16_t *a1, _WORD *a2)
{
  int16_t i; // si
  int v5; // eax
  char *v6; // eax
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // edx
  int v13; // eax
  type_ship *v14; // [esp-8h] [ebp-208h]
  int v15; // [esp-4h] [ebp-204h]
  _BYTE v16[500]; // [esp+0h] [ebp-200h] BYREF
  int v17; // [esp+1F4h] [ebp-Ch]
  int v18; // [esp+1F8h] [ebp-8h]
  int v19; // [esp+1FCh] [ebp-4h]

  word_1830E4 = -1;
  word_1830E6 = -1000;
  for ( i = 0; i < (g_orion150 ? 6 : 5); ++i )   /* 1.50 C1FDF: 6 */
  {
    if ( word_19FA06[i] == *a2 )
    {
      word_1830E6 = word_19FA06[i];
      word_1830E4 = i;
    }
    if ( word_19FA06[i] == *a1 )
    {
      v18 = 99 * i;
      v19 = 3753 * currentPlayer_19999C + (uint8_t*)players_197F98;
      if ( ships_197F9C[word_19FA26].design.size == *(_BYTE *)(v18 + v19 + 822) )
      {
        Hook150_1E10DC((_BYTE *)(v19 + 1301), (_BYTE *)(v18 + v19 + 806), 0x63u);   /* 1.50 0C1F25 */
        word_199838 = 5;
        word_1830D0 = 1;
        return -3;   /* wave 184: C1F3C mov eax, 0FFFFFFFDh */
      }
      v5 = GetEString_CDF5C(803);
      sub_C5B5F(v5);
      word_1830D0 = 0;
    }
    v17 = word_19FA06[i];
    if ( -*a1 == v17 )
    {
      v15 = 99 * i + (uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 806;
      v14 = &ships_197F9C[word_19FA26];
      v6 = (char *)GetEString_CDF5C(804);
      sprintf(v16, v6, (char *)(intptr_t)((int)(intptr_t)v14), (char *)(intptr_t)v15);
      v7 = GetEString_CDF5C(805);
      ShowTitledMessage_A5EB2(v7, (int)v16);
    }
  }
  if ( word_19FA12 == *a2 )
    word_1830E6 = word_19FA12;
  if ( word_19FA12 == *a1 )
  {
    word_1830D0 = 1;
    return -2;   /* wave 184: C200B mov eax, 0FFFFFFFEh */
  }
  {
    if ( word_19FA12 == -*a1 )
    {
      v8 = GetEString_CDF5C(807);
      v9 = GetEString_CDF5C(806);
      ShowTitledMessage_A5EB2(v9, v8);
    }
    if ( word_19FA02 == *a1 )
      word_1830D0 = 1;
    if ( word_19F9FC == -*a1 )
    {
      v10 = GetEString_CDF5C(809);
      v11 = GetEString_CDF5C(808);
      ShowTitledMessage_A5EB2(v11, v10);
    }
    if ( word_19FA02 == -*a1 )
    {
      v12 = GetEString_CDF5C(811);
      v13 = GetEString_CDF5C(810);
      ShowTitledMessage_A5EB2(v13, v12);
    }
  }
  if ( word_19994C )   /* C1856: shared tail of RefitListClick_C1576 */
  {
    redrawBackground_182ACA = 1;
    word_19994C = 0;
  }
  return -1;   /* wave 184: C1870 mov eax, 0FFFFFFFFh */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1830D0: using guessed type int16_t word_1830D0;
// 1830E4: using guessed type int16_t word_1830E4;
// 1830E6: using guessed type int16_t word_1830E6;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199838: using guessed type int16_t word_199838;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19F9FC: using guessed type int16_t word_19F9FC;
// 19FA02: using guessed type int16_t word_19FA02;
// 19FA06: using guessed type int16_t word_19FA06[6];
// 19FA12: using guessed type int16_t word_19FA12;
// 19FA26: using guessed type int16_t word_19FA26;


//----- (000C20AF) --------------------------------------------------------
int ChooseCustomRefitShip_C20AF( int a1, int16_t *a2)
{
  int16_t v3; // bx
  int16_t i; // ax
  int v6; // edx
  int v7; // eax
  int v8; // eax
  char v9[1000]; // [esp+0h] [ebp-7F0h] BYREF
  char v10[1000]; // [esp+3E8h] [ebp-408h] BYREF
  _BYTE v11[24]; // [esp+7D0h] [ebp-20h] BYREF
  int v12; // [esp+7E8h] [ebp-8h] BYREF
  char *v13; // [esp+7ECh] [ebp-4h] BYREF

  v12 = 0;
  memset(v11, 0, sizeof(v11));
  dword_19FA18 = (int)v11;
  word_19FA26 = a1;
  dword_19FA14 = (int)(intptr_t)v9;   /* wave 183: 1000 B buffers, were 1 byte */
  v3 = 0;
  dword_19FA20 = (int)(intptr_t)v10;
  for ( i = 0; i < (g_orion150 ? 6 : 5); ++i )   /* 1.50 C2138: 6 */
  {
    if ( ships_197F9C[word_19FA26].design.size == *(_BYTE *)(99 * i + 3753 * currentPlayer_19999C + (uint8_t*)players_197F98 + 822) )
      ++v3;
  }
  if ( !v3 )
    return -2;
  MarkBlock_1112EC(mainPool_192ED4, 1);
  SetColonyShadowFont_BAEFE();
  word_1830D0 = 0;
  LoadCustomRefitGraphics_C19BA();
  GetAutoFunction_107AF(&dword_19FA1C);
  DeactivateAutoFunction_119281();
  AssignAutoFunction_1191CA((int)DrawChooseCustomRefitShip_C1D6B, 1);
  ClearFields_11C2F0();
  sub_C19D6();
  v6 = 0;
  SetWindow_128AB6(0, 0, 639, 479);
  EnableClipping_12B634();
  DrawChooseCustomRefitShip_C1D6B();
  sub_124C08();
  redrawBackground_182ACA = 1;
  do
  {
    v12 = GetInput_1171AB(0, v6, 639, 479);
    v13 = GetHoverField_114177();
    DrawChooseCustomRefitShip_C1D6B();
    v8 = QuickRefitPopup_C1E74((int16_t *)&v12, (_WORD *)&v13);   /* C21D9 mov edx, eax */
    v6 = v8;
    v7 = TogglePagesWithAudio_1077D(v8, v8, 639, a2);
  }
  while ( !word_1830D0 );
  ClearFields_11C2F0();
  DeactivateHelpList_1196F7();
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA((int *)&dword_19FA1C);
  CopyBackToOff_124E36();
  ReleaseBlock_1113CC(mainPool_192ED4, v6);
  DisableClipping_12B65C();
  return v6;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 182ACA: using guessed type char redrawBackground_182ACA;
// 1830D0: using guessed type int16_t word_1830D0;
// 192ED4: using guessed type int mainPool_192ED4;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 19FA14: using guessed type int dword_19FA14;
// 19FA18: using guessed type int dword_19FA18;
// 19FA1C: using guessed type int (*dword_19FA1C)(void);
// 19FA20: using guessed type int dword_19FA20;
// 19FA26: using guessed type int16_t word_19FA26;


