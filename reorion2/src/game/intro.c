#include <stdarg.h>
#include "orion_common.h"

/* intro (0x24ED3 - 0x252A7) */

//----- (00024ED3) --------------------------------------------------------
void PlayIntro_24ED3(int16_t *a1)
{
  int16_t v1; // si
  int v2; // eax
  _DWORD *v3; // eax
  int v4; // eax
  int16_t v5; // cx
  void *v6; // eax
  int v7; // ebx
  int v8; // edx
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int16_t v12; // cx
  void *v13; // eax
  int v14; // ebx
  int v15; // eax
  int v16; // eax
  int v17 = 0; // eax

  DeactivateAutoFunction_119281();
  v1 = 0;
  SetMouseList_123E6C((int)unk_180EBC, 1);
  word_19ACF4 = 0;
  ClearFields_11C2F0();
  sub_124C08();
  SetPageOff_124D41();
  Fill_128C32(0, 0, 639, 479, 0);
  MarkBlock_1112EC(dword_192EF4, 0);
  v2 = GetRemainingBlockSpace_111499(dword_192EF4);
  v3 = (_DWORD*)AllocateNextBlock_110D3C(dword_192EF4, v2 - 100);
  SetAnimBuffer_12D7B7((int)v3);
  if ( FindSimtexLbx_25259() )
  {
    v7 = 0;
    v8 = 0;
    PlayFinaleAnimation_14DF7((int)aSimtexLbx, 0, 0);
    StopStreamMusic_113A4E();
    word_180EB4 = -1;
  }
  else
  {
    OpenFileAnimation_12C607((int)aLogoLbx, 0, 639, 479);
    SetPageOff_124D41();
    SetPaletteDarkness_132C80(100);
    SetMouseList_123E6C((int)unk_180EBC, 1);
    ClearPaletteChanged_131922(0, 255);
    v4 = TogglePages_124ECB();
    v5 = sub_81547(v4, 255);
    DrawFileAnimationFrame_12C7CC();
    v6 = CopyOffToBack_124DEC();
    ServiceAudioTick_FE8BE((int)v6, 1, 639, a1);
    TogglePages_124ECB();
    word_19ACF4 = 0;
    v1 = sub_251EF(a1);
    v7 = 15;
    SetMouseList_123E6C((int)unk_180EBC, 1);
    v8 = 0;
    PortDebug_Checkpoint("24ED3.loop1.enter", v5);
    while ( !(_WORD)v8 && !v1 )
    {
      static int loop1_iters = 0;
      if ((++loop1_iters % 200) == 0)
        PortDebug_Checkpoint("24ED3.loop1.tick", (sub_12D70B() << 16) | (uint16_t)v5);
      MarkTime_12C2A0();
      v9 = (uint8_t)KeyPressed_12C392();
      if ( v9 == 1 )
      {
        v8 = 1;
        ReadKey_12C2E1();
        v1 = 1;
      }
      if ( GetMouseButtons_124075() )
      {
        v1 = 1;
        v8 = 1;
      }
      if ( !(_WORD)v8 )
      {
        SetPageOff_124D41();
        if ( sub_12D70B() == v5 )
        {
          if ( (int16_t)--v7 < 1 )
            v8 = 1;
        }
        else
        {
          DrawFileAnimationFrame_12C7CC();
        }
        v10 = TogglePages_124ECB();
        ServiceAudioTick_FE8BE(v10, v8, v7, a1);
        ReleaseTime_12C2C6(1);
      }
    }
  }
  PortDebug_Checkpoint("24ED3.loop1.exit", (v1 << 16) | (uint16_t)v8);
  if ( !v1 )
  {
    sub_2518F(v8, v7, a1);
    SetPageOff_124D41();
    Fill_128C32(0, 0, 639, 479, 0);
    v11 = OpenFileAnimation_12C607((int)aLogoLbx, 1, 639, 479);
    v12 = sub_81547(v11, 1);
    DrawFileAnimationFrame_12C7CC();
    v13 = CopyOffToBack_124DEC();
    ServiceAudioTick_FE8BE((int)v13, 1, 639, a1);
    TogglePages_124ECB();
    FadeIn_C5C44();
    v14 = 5;
    SetMouseList_123E6C((int)unk_180EBC, 1);
    v8 = 0;
    PortDebug_Checkpoint("24ED3.loop2.enter", v12);
    while ( !(_WORD)v8 )
    {
      static int loop2_iters = 0;
      if ((++loop2_iters % 200) == 0)
        PortDebug_Checkpoint("24ED3.loop2.tick", (sub_12D70B() << 16) | (uint16_t)v12);
      MarkTime_12C2A0();
      v15 = (uint8_t)KeyPressed_12C392();
      if ( v15 == 1 )
      {
        v8 = 1;
        ReadKey_12C2E1();
        v1 = 1;
      }
      if ( GetMouseButtons_124075() )
      {
        v8 = 1;
        v1 = 1;
      }
      if ( !(_WORD)v8 )
      {
        SetPageOff_124D41();
        if ( sub_12D70B() == v12 )
        {
          if ( (int16_t)--v14 < 1 )
            v8 = 1;
        }
        else
        {
          DrawNextFileAnimationFrame_12CD2D();
        }
        v16 = TogglePages_124ECB();
        ServiceAudioTick_FE8BE(v16, v8, v14, a1);
        ReleaseTime_12C2C6(1);
      }
    }
    PortDebug_Checkpoint("24ED3.loop2.exit", (v1 << 16) | (uint16_t)v8);
  }
  PortDebug_Checkpoint("24ED3.after_loops", 0);
  ReleaseBlock_1113CC(dword_192EF4, v8);
  PortDebug_Checkpoint("24ED3.after_1113CC", 0);
  SetAnimBufferToBackPage_12D78E();
  PortDebug_Checkpoint("24ED3.after_12D78E", 0);
  sub_2518F(v8, 639, a1);
  PortDebug_Checkpoint("24ED3.after_2518F", 0);
  ServiceAudioTick_FE8BE(0, v8, 639, a1);
  PortDebug_Checkpoint("24ED3.after_FE8BE", 0);
  SetPageOff_124D41();
  PortDebug_Checkpoint("24ED3.after_124D41", 0);
  Fill_128C32(0, 0, 639, 479, 0);
  PortDebug_Checkpoint("24ED3.after_128C32", 0);
  CopyOffToBack_124DEC();
  PortDebug_Checkpoint("24ED3.after_124DEC", v1);
  if ( !v1 )
  {
    PlayFinaleAnimation_14DF7((int)aIntroLbx, 0, 1);
    PortDebug_Checkpoint("24ED3.after_14DF7", 0);
  }
}
// 180EB4: using guessed type int16_t word_180EB4;
// 192EF4: using guessed type int dword_192EF4;
// 19ACF4: using guessed type int16_t word_19ACF4;


//----- (0002518F) --------------------------------------------------------
void sub_2518F(int a1, int a2, int16_t *a3)
{
  int v3; // eax
  int v4; // eax

  sub_124B65();
  LOWORD(a1) = word_19ACF4;
  while ( (int16_t)a1 <= 100 )
  {
    v3 = SetPaletteDarkness_132C80((int16_t)a1);
    ServiceAudioTick_FE8BE(v3, a1, a2, a3);
    a1 += 10;
  }
  SetPageBack_124D7A();
  Fill_128C32(0, 0, 639, 479, 0);
  CopyBackToOff_124E36();
  v4 = ClearPaletteChanged_131922(0, 255);
  TogglePagesWithAudio_1077D(v4, 255, 639, a3);
  sub_124C08();
}
// 19ACF4: using guessed type int16_t word_19ACF4;


//----- (000251EF) --------------------------------------------------------
int sub_251EF(int16_t *a1)
{
  int v1; // ebx
  int v2; // edx
  int16_t v3; // cx
  int v4; // eax
  int v5; // eax

  sub_124B65();
  v1 = 100;
  v2 = 0;
  v3 = 0;
  while ( (v1 & 0x8000u) == 0 && !v3 )
  {
    v4 = (uint8_t)KeyPressed_12C392();
    if ( v4 == 1 )
    {
      v3 = 1;
      ReadKey_12C2E1();
      v2 = 1;
    }
    if ( GetMouseButtons_124075() )
    {
      v3 = 1;
      v2 = 1;
    }
    v5 = SetPaletteDarkness_132C80((int16_t)v1);
    ServiceAudioTick_FE8BE(v5, v2, v1--, a1);
  }
  sub_124C08();
  if ( (_WORD)v2 == 1 )
    word_19ACF4 = v1;
  return v2;
}
// 19ACF4: using guessed type int16_t word_19ACF4;


//----- (00025259) --------------------------------------------------------
bool FindSimtexLbx_25259()
{
  _BYTE v1[80]; // [esp+0h] [ebp-A0h] BYREF
  _BYTE v2[80]; // [esp+50h] [ebp-50h] BYREF

  sprintf(v1, "%ssimtex.lbx", byte_184544);
  return FindMoxSetPath_1114D7(aSimtexLbx, v2) || FindMoxSetPath_1114D7(v1, v2);
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);


//----- (000252A7) --------------------------------------------------------
void sub_252A7(int a1)
{
  int v_bp[4] = { 0 };   /* 252A7 enter 10h: [ebp-10h..-4] - Hex-Rays took ebp for a1 */
  int16_t i; // bx
  int v2; // eax
  int16_t j; // cx
  int v4; // eax
  int v5; // eax
  int v6; // edx
  signed int v7; // edx
  int v8; // esi
  int v9; // eax
  unsigned int v10; // edi
  int v11; // eax
  unsigned int v12; // edi
  int v13; // edi
  int v14; // edx

  sub_53EDB();
  sub_25C7C();
  sub_252D5();
  sub_2552D();
  sub_25DF1();
  sub_2670A();
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v2 = 3753 * i + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v2 + 40) != 100 && !*(_BYTE *)(v2 + 2226) && stardate_192FD8 % numPlayers_199998 == i )
    {
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        if ( j != i )
        {
          v4 = (uint8_t*)players_197F98 + 3753 * j;
          if ( *(_BYTE *)(v4 + 40) != 100 && !*(_BYTE *)(v4 + 2226) )
          {
            v5 = j + (uint8_t*)players_197F98 + 3753 * i;
            if ( *(_BYTE *)(v5 + 1412) )
            {
              v6 = *(char *)(v5 + 1559) + 50;
              if ( (int)Random_1247A0(0x64u) < v6 )
              {
                v7 = (uint8_t)difficulty_199CB0;
                if ( (int)Random_1247A0(4u) <= v7 )
                {
                  v_bp[1] = 0;
                  v_bp[0] = 0;
                  v_bp[3] = -1;
                  v_bp[2] = -1;
                  v8 = 1;
                  do
                  {
                    if ( *(_BYTE *)((int16_t)v8 + (uint8_t*)players_197F98 + 3753 * i + 279) == 3 )
                    {
                      v9 = 3753 * j + (uint8_t*)players_197F98;
                      if ( *(_BYTE *)((int16_t)v8 + v9 + 279) != 3 )
                      {
                        if ( IsTechAvailable_E412B(v9, (int16_t)v8) )
                        {
                          v10 = *(int *)((char *)&dword_17D916
                                       + 23 * *(int16_t *)((char *)&word_17E07F + 13 * (int16_t)v8));
                          if ( byte_17E082[13 * (int16_t)v8] == 39 )
                            v10 *= 1000;
                          if ( v10 > v_bp[1] )
                          {
                            v_bp[1] = v10;
                            v_bp[3] = v8;
                          }
                        }
                      }
                    }
                    if ( *(_BYTE *)((int16_t)v8 + (uint8_t*)players_197F98 + 3753 * j + 279) == 3 )
                    {
                      v11 = 3753 * i + (uint8_t*)players_197F98;
                      if ( *(_BYTE *)((int16_t)v8 + v11 + 279) != 3 )
                      {
                        if ( IsTechAvailable_E412B(v11, (int16_t)v8) )
                        {
                          v12 = *(int *)((char *)&dword_17D916
                                       + 23 * *(int16_t *)((char *)&word_17E07F + 13 * (int16_t)v8));
                          if ( byte_17E082[13 * (int16_t)v8] == 39 )
                            v12 *= 1000;
                          if ( v12 > v_bp[0] )
                          {
                            v_bp[0] = v12;
                            v_bp[2] = v8;
                          }
                        }
                      }
                    }
                    ++v8;
                  }
                  while ( (int16_t)v8 < 204 );
                  v13 = (int16_t)v_bp[3];
                  if ( v13 != -1 )
                  {
                    v14 = (int16_t)v_bp[2];
                    if ( v14 != -1 )
                    {
                      GivePlayerTech_E4204((uint8_t*)players_197F98 + 3753 * i, v14, v13);
                      GivePlayerTech_E4204(3753 * j + (uint8_t*)players_197F98, v13, v13);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x25526 je epilog funkce */
}
// 17D916: using guessed type int dword_17D916;
// 17E07F: using guessed type int16_t word_17E07F;
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


