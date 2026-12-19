#include <stdarg.h>
#include "orion_common.h"

/* finales (0xC5CFF - 0xC6AA4) */

//----- (000C5CFF) --------------------------------------------------------
int FlicDrawCentered_C5CFF( int a1, int a2, int16_t *a3)
{
  return FlicDraw_12A478(a1 - *a3 / 2, a2 - a3[1] / 2, (int)a3);
}


//----- (000C5D55) --------------------------------------------------------
/* wave 182: 0xC5D73 jumps into the tail of FlicDrawCentered_C5CFF - sprite a3 with its
   bottom centre at (a1, a2) */
int DrawPictureBottomCenter_C5D55(int a1, int a2, int16_t *a3)
{
  return FlicDraw_12A478((int16_t)(a1 - *a3 / 2), (int16_t)(a2 - a3[1]), (int)(intptr_t)a3);
}


//----- (000C5D75) --------------------------------------------------------
int sub_C5D75( int a1, int a2, int16_t *a3)
{
  return sub_129FF9(a1 - *a3 / 2, a2 - a3[1], (int)a3);
}


//----- (000C5D97) --------------------------------------------------------
unsigned int sub_C5D97(int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (unsigned int)(j___clock(a1, 0, a2) / (uint64_t)(unsigned int)(int16_t)a1) % (int16_t)a2;
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);


//----- (000C5DB5) --------------------------------------------------------
int sub_C5DB5(int a1, int a2, int a3, int a4)
{
  dword_1A08F8 = dword_1A08FC;
  dword_1A08FC = j___clock(dword_1A08FC, a2, a3);
  return PrintNumber_12102B(0, 0, (int16_t)(dword_1A08FC - dword_1A08F8), a4);
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 1A08F8: using guessed type int dword_1A08F8;
// 1A08FC: using guessed type int dword_1A08FC;


//----- (000C5DE7) --------------------------------------------------------
char sub_C5DE7( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a4 = (int16_t)a4;   /* wave 181: the original reads only the low word (movsx) */
  DrawFrame_1297C3(a1, a2, a3, a4, a5, 255);
  return sub_131B5D(255, 19, 16, 9, 32, 40, 21, a7);
}


//----- (000C5E2D) --------------------------------------------------------
int sub_C5E2D(int a1, int a2, int a3, int a4)
{
  int16_t i; // si
  int v6; // edx
  int v7; // ecx
  int v8; // edx
  int v9; // eax
  int v10 = 0; // eax
  int v12; // [esp+0h] [ebp-Ch]

  for ( i = 0; i < 4; ++i )
  {
    v6 = (i + 1) % 4;
    v7 = *(int16_t *)(a2 + 2 * v6);
    v12 = *(int16_t *)(a1 + 2 * v6);
    v8 = *(int16_t *)(a2 + 2 * i);
    v9 = *(int16_t *)(a1 + 2 * i);
    DrawLine_134D2D(v9, v8, v12, v7, 255);
  }
  LOBYTE(v10) = sub_131B5D(255, 19, 16, 9, 32, 40, 21, a4);
  return nullsub_10(v10);
}
// C5E9F: using guessed type int nullsub_10(_DWORD);


//----- (000C5ED3) --------------------------------------------------------
int PrintWrappedCenteredVEx_C5ED3(int a1, int a2, int a3, int a4, int a5, int a6)
{
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  /* wave 182: text a5 centred vertically on a2 + a4 / 2 */
  a2 = a2 + (uint16_t)a4 / 2 - (int16_t)MeasureTextHeight_103952(a3, a5, a3) / 2;
  return PrintWrappedTextEx_103915((int16_t)a6, (int16_t)a1, (int16_t)a2, a5, a3);
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 103952: using guessed type int MeasureTextHeight_103952(_DWORD, _DWORD, _DWORD);


//----- (000C5F14) --------------------------------------------------------
int PrintWrappedCenteredV_C5F14(int a1, int a2, int a3, int a4, int a5)
{
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  /* wave 182: text a5 centred vertically on a2 + a4 / 2 */
  a2 = a2 + (uint16_t)a4 / 2 - (int16_t)MeasureTextHeight_103952(a3, a5, a3) / 2;
  return PrintWrappedTextEx_103915(2, (int16_t)a1, (int16_t)a2, a5, a3);
}
// 103915: using guessed type _DWORD PrintWrappedTextEx_103915(int16_t);
// 103952: using guessed type int MeasureTextHeight_103952(_DWORD, _DWORD, _DWORD);


//----- (000C5F52) --------------------------------------------------------
int sub_C5F52()
{
  nullsub_6();
  return sub_201A4();
}
// BB0C3: using guessed type int nullsub_6(void);


//----- (000C5F5C) --------------------------------------------------------
int PickRandomPlayerColony_C5F5C( int a1)
{
  int v2; // ebx
  int v3; // ecx
  int i; // edx

  v2 = -1;
  v3 = 0;
  for ( i = 0; (int16_t)i < numColonies_199996; ++i )
  {
    if ( (int8_t)colonies_192B18[(int16_t)i].owner == a1 && Random_1247A0((int16_t)++v3) == 1 )
      v2 = i;
  }
  return v2;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000C5FB0) --------------------------------------------------------
int sub_C5FB0( int a1)
{
  int i; // edx
  int v2; // ecx

  for ( i = 0; (int16_t)i < numColonies_199996; ++i )
  {
    v2 = 361 * (int16_t)i;
    if ( *(_BYTE *)(v2 + (uint8_t*)colonies_192B18 + 319) && *(char *)(v2 + (uint8_t*)colonies_192B18) == a1 )
      return i;
  }
  return PickRandomPlayerColony_C5F5C(a1);
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 199996: using guessed type int16_t numColonies_199996;


//----- (000C5FF7) --------------------------------------------------------
int PickRandomAlivePlayer_C5FF7()
{
  int v0; // ebx
  int v1; // esi
  int i; // edx

  v0 = -1;
  v1 = 0;
  for ( i = 0; (int16_t)i < numPlayers_199998; ++i )
  {
    if ( !players_197F98[(int16_t)i].eliminated && Random_1247A0((int16_t)++v1) == 1 )
      v0 = i;
  }
  return v0;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000C603D) --------------------------------------------------------
char *sub_C603D( int a1)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( a1 < 0 )
    return a2_0;
  else
    return (char *)GetEString_CDF5C(12);
}


//----- (000C6052) --------------------------------------------------------
char sub_C6052( int a1, int a2, int a3)
{
  int16_t i; // cx
  int v5; // eax
  int v6; // eax

  for ( i = 0; i < 67; ++i )
  {
    v5 = leaders_1930DC + 59 * i;
    if ( *(char *)(v5 + 58) == a1 && *(_BYTE *)(v5 + 57) == 1 && !*(_BYTE *)(v5 + 55) )
    {
      if ( !*(_BYTE *)(v5 + 35) && a3 == (uint16_t)ships_197F9C[*(int16_t *)(v5 + 53)].star
        || (v6 = leaders_1930DC + 59 * i, *(_BYTE *)(v6 + 35) == 1) && a3 == *(_WORD *)(v6 + 53) )
      {
        if ( LeaderHasSkill_9467D(a1, i, a2) )
          return 1;
      }
    }
  }
  return 0;
}
// 1930DC: using guessed type int leaders_1930DC;
// 197F9C: using guessed type int ships_197F9C;


//----- (000C60E9) --------------------------------------------------------
char sub_C60E9( int a1, int a2, int a3)
{
  int16_t i; // dx
  int v6; // eax

  for ( i = 0; i < 500; ++i )
  {
    v6 = ((uint8_t*)ships_197F9C) + 129 * i;
    if ( a3 == *(_WORD *)(v6 + 101)
      && !*(_BYTE *)(v6 + 100)
      && a1 == *(char *)(v6 + 99)
      && *(uint8_t *)(v6 + 16) >= a2 )
    {
      return 1;
    }
  }
  return 0;
}
// 197F9C: using guessed type int ships_197F9C;


//----- (000C613B) --------------------------------------------------------
char sub_C613B( int a1, int a2)
{
  int16_t v2; // ax
  int v3; // eax
  int v5; // ecx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( !(uint8_t)players_197F98[a1].traits[25] )
  {
    v2 = 563;
LABEL_3:
    v3 = GetEString_CDF5C(v2);
    ShowMessage_77423(v3);
    return 0;
  }
  v5 = 361 * a2;
  if ( !sub_C60E9(a1, 2, planets_1930D4[*(int16_t *)(v5 + (uint8_t*)colonies_192B18 + 2)].star) )
  {
    v2 = 588;
    goto LABEL_3;
  }
  if ( sub_C6052(   /* 1.50 0C61BC, 0C61E3: sub_1E3B52 / 1E3B5D - edx = 30h / 31h */
         *(char *)(v5 + (uint8_t*)colonies_192B18),
         g_orion150 ? 0x30 : 0,
         planets_1930D4[*(int16_t *)(v5 + (uint8_t*)colonies_192B18 + 2)].star)
    || sub_C6052(
         *(char *)(v5 + (uint8_t*)colonies_192B18),
         g_orion150 ? 0x31 : 0,
         planets_1930D4[*(int16_t *)(v5 + (uint8_t*)colonies_192B18 + 2)].star) )
  {
    v2 = 512;
    goto LABEL_3;
  }
  if ( (uint8_t)players_197F98[*(char *)(v5 + (uint8_t*)colonies_192B18)].traits[25] )
  {
    v2 = 513;
    goto LABEL_3;
  }
  return 1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000C622A) --------------------------------------------------------
_BOOL1 sub_C622A( int a1, int a2)
{
  int v2; // ecx
  bool v3; // eax
  _BOOL1 result; // al

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  result = 0;
  if ( (uint8_t)players_197F98[a1].traits[25] )
  {
    v2 = 361 * a2;
    if ( sub_C60E9(a1, 2, planets_1930D4[*(int16_t *)(v2 + (uint8_t*)colonies_192B18 + 2)].star) )
    {
      v3 = !sub_C6052(   /* 1.50 0C6299, 0C62C0: sub_1E3B68 / 1E3B73 - edx = 30h / 31h */
              *(char *)(v2 + (uint8_t*)colonies_192B18),
              g_orion150 ? 0x30 : 0,
              planets_1930D4[*(int16_t *)(v2 + (uint8_t*)colonies_192B18 + 2)].star)
        && !sub_C6052(
              *(char *)(v2 + (uint8_t*)colonies_192B18),
              g_orion150 ? 0x31 : 0,
              planets_1930D4[*(int16_t *)(v2 + (uint8_t*)colonies_192B18 + 2)].star);
      if ( v3 && !(uint8_t)players_197F98[(int8_t)colonies_192B18[a2].owner].traits[25] )
        return 1;
    }
  }
  return result;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000C6313) --------------------------------------------------------
int DrawFinaleBackground_C6313()
{
  int v0; // esi
  int v1; // kr04_4
  _DWORD *v2; // eax

  SetPageOff_124D41();
  v0 = (640 - *(int16_t *)LbxReloadNext_126B42((int)aMainpupsLbx, 83, mainPool_192ED4)) / 2;
  v1 = 480 - *((int16_t *)LbxReloadNext_126B42((int)aMainpupsLbx, 83, mainPool_192ED4) + 1);
  word_19994C = 1;
  byte_199F37 = 1;
  DrawMainScreen_84E9D();
  v2 = LbxReloadNext_126B42((int)aMainpupsLbx, 83, mainPool_192ED4);
  FlicDraw_12A478(v0 + 3, v1 / 2 + 1, (int)v2);
  return ClearPaletteChanged_131922(0, 255);
}
// 192ED4: using guessed type int mainPool_192ED4;
// 19994C: using guessed type int16_t word_19994C;
// 199F37: using guessed type char byte_199F37;


//----- (000C63BB) --------------------------------------------------------
void *PrepareFinale_C63BB()
{
  char v0; // al

  GetAutoFunction_107AF(&dword_1A08F4);
  DeactivateAutoFunction_119281();
  if ( optSoundFx_199BED || optMusic_199BEF )
  {
    word_18319F = (uint8_t)optSoundFxVolume_199BEE;
    v0 = optMusicVolume_199BF0;
    word_1831A1 = (uint8_t)optMusicVolume_199BF0;
    if ( (uint8_t)optMusicVolume_199BF0 < (uint8_t)optSoundFxVolume_199BEE )
      v0 = optSoundFxVolume_199BEE;
    optMusicVolume_199BF0 = v0;
  }
  else
  {
    word_18319F = 0;
    word_1831A1 = 0;
  }
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  DrawFinaleBackground_C6313();
  AssignAutoFunction_1191CA((int)DrawFinaleBackground_C6313, 1);
  MarkBlock_1112EC(mainPool_192ED4, 1);
  return CopyOffToBack_124DEC();
}
// 18319F: using guessed type int16_t word_18319F;
// 1831A1: using guessed type int16_t word_1831A1;
// 192ED4: using guessed type int mainPool_192ED4;
// 199BED: using guessed type char optSoundFx_199BED;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BEF: using guessed type char optMusic_199BEF;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 1A08F4: using guessed type _DWORD dword_1A08F4;


//----- (000C64AB) --------------------------------------------------------
uint8_t PlayAmoebaFinale_C64AB()
{
  uint8_t result; // al

  PrepareFinale_C63BB();
  PlayFinaleAnimation_14DF7((int)aAmebafinLbx, 0, 0);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA(&dword_1A08F4);
  result = (uint8_t)ReleaseBlock_1113CC(mainPool_192ED4, 1);
  if ( word_18319F || word_1831A1 )
  {
    optSoundFxVolume_199BEE = word_18319F;
    result = word_1831A1;
    optMusicVolume_199BF0 = word_1831A1;
  }
  return result;
}
// 18319F: using guessed type int16_t word_18319F;
// 1831A1: using guessed type int16_t word_1831A1;
// 192ED4: using guessed type int mainPool_192ED4;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 1A08F4: using guessed type _DWORD dword_1A08F4;


//----- (000C6513) --------------------------------------------------------
uint8_t PlayPlanetDestroyedFinale_C6513()
{
  uint8_t result; // al

  PrepareFinale_C63BB();
  PlayFinaleAnimation_14DF7((int)aPlntdfinLbx, 0, 0);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA(&dword_1A08F4);
  result = (uint8_t)ReleaseBlock_1113CC(mainPool_192ED4, 1);
  if ( word_18319F || word_1831A1 )
  {
    optSoundFxVolume_199BEE = word_18319F;
    result = word_1831A1;
    optMusicVolume_199BF0 = word_1831A1;
  }
  return result;
}
// 18319F: using guessed type int16_t word_18319F;
// 1831A1: using guessed type int16_t word_1831A1;
// 192ED4: using guessed type int mainPool_192ED4;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 1A08F4: using guessed type _DWORD dword_1A08F4;


//----- (000C657B) --------------------------------------------------------
uint8_t PlayDimensionalFinale_C657B()
{
  uint8_t result; // al

  PrepareFinale_C63BB();
  PlayFinaleAnimation_14DF7((int)aDimtvfinLbx, 0, 0);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA(&dword_1A08F4);
  result = (uint8_t)ReleaseBlock_1113CC(mainPool_192ED4, 1);
  if ( word_18319F || word_1831A1 )
  {
    optSoundFxVolume_199BEE = word_18319F;
    result = word_1831A1;
    optMusicVolume_199BF0 = word_1831A1;
  }
  return result;
}
// 18319F: using guessed type int16_t word_18319F;
// 1831A1: using guessed type int16_t word_1831A1;
// 192ED4: using guessed type int mainPool_192ED4;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 1A08F4: using guessed type _DWORD dword_1A08F4;


//----- (000C65E3) --------------------------------------------------------
uint8_t PlayAntaranAttackFinale_C65E3()
{
  int v0; // eax
  uint8_t result; // al

  PrepareFinale_C63BB();
  v0 = GetEString_CDF5C(174);
  PlayFinaleAnimation_14DF7(v0, 0, 0);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA(&dword_1A08F4);
  result = (uint8_t)ReleaseBlock_1113CC(mainPool_192ED4, 1);
  if ( word_18319F || word_1831A1 )
  {
    optSoundFxVolume_199BEE = word_18319F;
    result = word_1831A1;
    optMusicVolume_199BF0 = word_1831A1;
  }
  return result;
}
// 18319F: using guessed type int16_t word_18319F;
// 1831A1: using guessed type int16_t word_1831A1;
// 192ED4: using guessed type int mainPool_192ED4;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 1A08F4: using guessed type _DWORD dword_1A08F4;


//----- (000C6650) --------------------------------------------------------
uint8_t PlayOrionFinale_C6650()
{
  int v0; // eax
  uint8_t result; // al

  PrepareFinale_C63BB();
  v0 = GetEString_CDF5C(404);
  PlayFinaleAnimation_14DF7(v0, 0, 0);
  SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
  DeactivateAutoFunction_119281();
  SetAutoFunction_107BA(&dword_1A08F4);
  result = (uint8_t)ReleaseBlock_1113CC(mainPool_192ED4, 1);
  if ( word_18319F || word_1831A1 )
  {
    optSoundFxVolume_199BEE = word_18319F;
    result = word_1831A1;
    optMusicVolume_199BF0 = word_1831A1;
  }
  return result;
}
// 18319F: using guessed type int16_t word_18319F;
// 1831A1: using guessed type int16_t word_1831A1;
// 192ED4: using guessed type int mainPool_192ED4;
// 199BEE: using guessed type char optSoundFxVolume_199BEE;
// 199BF0: using guessed type char optMusicVolume_199BF0;
// 1A08F4: using guessed type _DWORD dword_1A08F4;


//----- (000C66BD) --------------------------------------------------------
int16_t PlayWinFinale_C66BD()
{
  int v0; // eax
  int v1; // eax

  SetMouseList_123E6C((int)unk_17CF4A, 1);
  v0 = GetEString_CDF5C(556);
  PlayFinaleAnimation_14DF7(v0, 0, 1);
  SetMouseList_123E6C((int)unk_17CF4A, 1);
  v1 = GetEString_CDF5C(310);
  PlayFinaleAnimation_14DF7(v1, 0, 1);
  return SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
}


//----- (000C671B) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xC66FF */
int PlayGenericWinFinale_C671B(void)
{
  int r1;
  int r2;
  int r3;

  r1 = SetMouseList_123E6C((int)(intptr_t)&unk_17CF4A, 1);
  r2 = GetEString_CDF5C(310);
  PlayFinaleAnimation_14DF7(r2, 1024, 1);
  r3 = SetMouseList_123E6C((int)(intptr_t)&defaultMouseList_17CF00, 1);
  return r3;
}


//----- (000C673D) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xC66DA */
int PlayAntaranWinFinale_C673D(void)
{
  int r1;
  int r2;
  int r3;
  int r4;
  int r5;

  r1 = SetMouseList_123E6C((int)(intptr_t)&unk_17CF4A, 1);
  r2 = GetEString_CDF5C(183);
  PlayFinaleAnimation_14DF7(r2, 1024, 1);
  r3 = SetMouseList_123E6C((int)(intptr_t)&unk_17CF4A, 1);
  r4 = GetEString_CDF5C(310);
  PlayFinaleAnimation_14DF7(r4, 0, 1);
  r5 = SetMouseList_123E6C((int)(intptr_t)&defaultMouseList_17CF00, 1);
  return r5;
}


//----- (000C6762) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xC66FD */
int PlayLoserFinale_C6762(void)
{
  int r1;
  int r2;
  int r3;

  r1 = SetMouseList_123E6C((int)(intptr_t)&unk_17CF4A, 1);
  r2 = GetEString_CDF5C(363);
  PlayFinaleAnimation_14DF7(r2, 0, 1);
  r3 = SetMouseList_123E6C((int)(intptr_t)&defaultMouseList_17CF00, 1);
  return r3;
}


//----- (000C6782) --------------------------------------------------------
int16_t sub_C6782()
{
  int16_t v0; // di
  int16_t i; // cx
  int16_t v2; // ax
  int v3; // ebx
  int16_t v4; // dx
  int v5; // eax
  int16_t result; // ax

  v0 = sub_113F8C();
  for ( i = 0; ; ++i )
  {
    result = (uint8_t)byte_1831A4;
    if ( i >= (uint8_t)byte_1831A4 )
      break;
    if ( v0 == word_1A0908[5 * i] )
    {
      v5 = *(int *)((char *)&dword_1A090A + 10 * i);
      if ( *(int16_t *)(v5 + 6) <= 0 )
        continue;
      FlicSetFrame_12B753(v5, 1);
      v4 = word_1A0906[5 * i];
      v3 = *(int *)((char *)&dword_1A090A + 10 * i);
      v2 = word_1A0904[5 * i];
    }
    else
    {
      sub_12B726(*(int *)((char *)&dword_1A090A + 10 * i));
      v2 = word_1A0904[5 * i];
      v3 = *(int *)((char *)&dword_1A090A + 10 * i);
      v4 = word_1A0906[5 * i];
    }
    FlicDraw_12A478(v2, v4, v3);
  }
  return result;
}
// 1831A4: using guessed type char byte_1831A4;
// 1A0904: using guessed type int16_t word_1A0904[];
// 1A0906: using guessed type int16_t word_1A0906[];
// 1A0908: using guessed type int16_t word_1A0908[];
// 1A090A: using guessed type int dword_1A090A;


//----- (000C683E) --------------------------------------------------------
int sub_C683E()
{
  int result; // eax

  result = memset(&word_1A0904, 0, 250);
  byte_1831A4 = 0;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1831A4: using guessed type char byte_1831A4;
// 1A0904: using guessed type int16_t word_1A0904;


//----- (000C685B) --------------------------------------------------------
unsigned int sub_C685B( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6)
{
  unsigned int v7; // edx
  int v8; // eax

  a6 = (uint16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v7 = AddHiddenField_11438B(a1, a2, a1 + *a4, a4[1] + a2, a5, a6);
  v8 = 5 * (uint8_t)byte_1831A4;
  word_1A0904[v8] = a1;
  word_1A0906[v8] = a2;
  *(int *)((char *)&dword_1A090A + v8 * 2) = (int)a4;
  ++byte_1831A4;
  word_1A0908[v8] = v7;
  return v7;
}
// C685B: could not find valid save-restore pair for ebx
// 1831A4: using guessed type char byte_1831A4;
// 1A0904: using guessed type int16_t word_1A0904[];
// 1A0906: using guessed type int16_t word_1A0906[];
// 1A0908: using guessed type int16_t word_1A0908[];
// 1A090A: using guessed type int dword_1A090A;


//----- (000C68C4) --------------------------------------------------------
// PORT (vlna 58): PREPSANO PODLE ASM. Hex-Rays sem vyrobila tri vetve nad
// `(v3 & 0xFFF) == 0x360` / `0x35E` a cteni typu `*(_BYTE *)(v3 - 167554)`,
// ktere v originale VUBEC NEJSOU - sub_C68C4 v asm zadny podmineny skok krome
// testu `cmp byte_198A14[esi], 0` nema (Debug/diss/Orion2.exe.asm). Zbyva
// prima cesta, ktera v dekompilatu byla LABEL_11.
// Druha (padajici) chyba: `*(int16_t **)((char *)&dword_1A0A10 + 23*i)` cetlo
// na x64 OSM bajtu z ctyrbajtoveho pole zaznamu - horni pulka se brala ze
// sousednich bajtu zaznamu. Pad: cteni z 0x0000000500A9BEF4 (dolni pulka =
// platny ukazatel, horni = 5). Asm dela `mov eax, dword_198A10[esi]`, tedy
// 32bitove cteni; port ho musi rozsirit na skutecny ukazatel.
void sub_C68C4()
{
  int16_t i; // di
  int v1; // edx
  const int16_t *v2; // eax
  int v4;

  for ( i = 0; ; ++i )
  {
    // vlna 58: `JUMPOUT(0xC6808)` je v decomp_compat.h NO-OP, takze smycka
    // bezela dal i po vycerpani zaznamu (i == byte_1831A5) a sahala na prazdny
    // zaznam -> pad na NULL. loc_C6808 je pritom jen SDILENY EPILOG
    // (`pop edi/esi/edx/ecx/ebx; retn`) funkce sub_C6782, tedy proste navrat.
    if ( i >= (uint8_t)byte_1831A5 )
      return;
    if ( byte_1A0A14[23 * i] )
      DrawFrame_1297C3(
        *(int16_t *)((char *)&word_1A09FE + 23 * i),
        *(int16_t *)((char *)&word_1A0A00 + 23 * i),
        *(int16_t *)((char *)&word_1A0A02 + 23 * i) - *(int16_t *)((char *)&word_1A09FE + 23 * i),
        *(int16_t *)((char *)&word_1A0A04 + 23 * i) - *(int16_t *)((char *)&word_1A0A00 + 23 * i),
        1,
        (uint8_t)byte_1A0A14[23 * i]);
    SetWindow_128AB6(
      *(int16_t *)((char *)&word_1A09FE + 23 * i),
      *(int16_t *)((char *)&word_1A0A00 + 23 * i),
      *(int16_t *)((char *)&word_1A0A02 + 23 * i),
      *(int16_t *)((char *)&word_1A0A04 + 23 * i));
    EnableClipping_12B634();
    v1 = *(int *)((char *)&dword_1A0A0A + 23 * i);        /* mov edx, dword_198A0A[esi] */
    v2 = PORT_PTR32(const int16_t *, (char *)&dword_1A0A10 + 23 * i);
    v4 = *(_DWORD *)(uintptr_t)(v1 + 4 * *v2);            /* push dword ptr [edx+eax*4] */
    // vlna 61: registrove argumenty sub_1031C6 (asm sub_C68C4 tesne pred
    // volanim): eax = x1, edx = y1 + 2, ebx = x2 - x1, ecx = y2 - y1 - 2.
    // Bez nich se popisek v ramecku nevykreslil.
    sub_1031C6(
      *(int16_t *)((char *)&word_1A09FE + 23 * i),
      *(int16_t *)((char *)&word_1A0A00 + 23 * i) + 2,
      *(int16_t *)((char *)&word_1A0A02 + 23 * i) - *(int16_t *)((char *)&word_1A09FE + 23 * i),
      *(int16_t *)((char *)&word_1A0A04 + 23 * i) - *(int16_t *)((char *)&word_1A0A00 + 23 * i) - 2,
      v4, 2);
    DisableClipping_12B65C();
  }
}
// 1831A5: using guessed type char byte_1831A5;
// 1A09FE: using guessed type int16_t word_1A09FE;
// 1A0A00: using guessed type int16_t word_1A0A00;
// 1A0A02: using guessed type int16_t word_1A0A02;
// 1A0A04: using guessed type int16_t word_1A0A04;
// 1A0A0A: using guessed type int dword_1A0A0A;
// 1A0A10: using guessed type int dword_1A0A10;


//----- (000C69B6) --------------------------------------------------------
int sub_C69B6( int a1, int a2, int a3, int a4, int a5,
        int a6, int a7,
        int a8, int a9, int a10)
{
  int result; // eax

  a9 = (int8_t)a9;   /* wave 185: the stack byte arg_10 is read as a byte */
  result = 23 * (uint8_t)byte_1831A5;
  *(int16_t *)((char *)&word_1A09FE + result) = a1;
  *(int16_t *)((char *)&word_1A0A00 + result) = a2;
  *(int16_t *)((char *)&word_1A0A02 + result) = a3;
  *(int16_t *)((char *)&word_1A0A04 + result) = a4;
  *(int16_t *)((char *)&word_1A0A06 + result) = a5;
  *(int *)((char *)&dword_1A0A0A + result) = a6;
  *(int16_t *)((char *)&word_1A0A0E + result) = a7;
  *(int *)((char *)&dword_1A0A10 + result) = a8;
  byte_1A0A14[result] = a9;
  ++byte_1831A5;
  *(int16_t *)((char *)&word_1A0A08 + result) = a10;
  return result;
}
// 1831A5: using guessed type char byte_1831A5;
// 1A09FE: using guessed type int16_t word_1A09FE;
// 1A0A00: using guessed type int16_t word_1A0A00;
// 1A0A02: using guessed type int16_t word_1A0A02;
// 1A0A04: using guessed type int16_t word_1A0A04;
// 1A0A06: using guessed type int16_t word_1A0A06;
// 1A0A08: using guessed type int16_t word_1A0A08;
// 1A0A0A: using guessed type int dword_1A0A0A;
// 1A0A0E: using guessed type int16_t word_1A0A0E;
// 1A0A10: using guessed type int dword_1A0A10;


//----- (000C6A26) --------------------------------------------------------
int sub_C6A26()
{
  int result; // eax

  result = memset(&word_1A09FE, 0, 575);
  byte_1831A5 = 0;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1831A5: using guessed type char byte_1831A5;
// 1A09FE: using guessed type int16_t word_1A09FE;


//----- (000C6A43) --------------------------------------------------------
unsigned int sub_C6A43( int a1, int a2, int a3, int a4,
        int a5, int a6,
        int a7, int a8,
        _BYTE *a9, int a10, int a11)
{
  unsigned int v13; // [esp+8h] [ebp-4h]

  a11 = (uint16_t)a11;   /* wave 185: the stack word arg_14 is read as a word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  v13 = AddHiddenField_11438B(a1, a2, a3, a4, a9, a10);
  sub_C69B6(a1, a2, a3, a4, v13, a5, a6, a7, a8, a11);
  return v13;
}


//----- (000C6AA4) --------------------------------------------------------
// PORT (vlna 58): PREPSANO PODLE ASM, stejne jako sub_C68C4 vys. Vetve
// `v7 == 864` / `862` (= 0x360 / 0x35E) a zapisy `*(_BYTE *)(v10 - 167554)`
// v originale NEEXISTUJI - asm ma jediny podmineny skok (shoda klavesy) a pak
// primo `mov ebx, dword_198A10[eax] / movsx edx, [ebx] / idiv / mov [ebx], dx`.
// Tez opraveno 32bitove cteni ulozeneho ukazatele (viz PORT_PTR32).
void sub_C6AA4( int a1)
{
  int16_t i; // cx
  int v3; // eax
  int16_t *v4; // ebx
  int v5; // edx
  int v6; // edi

  for ( i = 0; i < (uint8_t)byte_1831A5; ++i )
  {
    if ( (int16_t)a1 == *(int16_t *)((char *)&word_1A0A06 + 23 * i)
      || (int16_t)a1 == *(int16_t *)((char *)&word_1A0A08 + 23 * i) )
    {
      v3 = 23 * i;
      v4 = PORT_PTR32(int16_t *, (char *)&dword_1A0A10 + v3);
      v5 = *v4;                                            /* movsx edx, word ptr [ebx] */
      v6 = *(int16_t *)((char *)&word_1A0A0E + v3);
      *v4 = (int16_t)((v5 + 1) % v6);                      /* idiv edi / mov [ebx], dx */
    }
  }
  /* vlna 58: loc_C6808 = sdileny epilog, tedy navrat (viz sub_C68C4). */
}
// 1831A5: using guessed type char byte_1831A5;
// 1A0A06: using guessed type int16_t word_1A0A06;
// 1A0A08: using guessed type int16_t word_1A0A08;
// 1A0A0E: using guessed type int16_t word_1A0A0E;
// 1A0A10: using guessed type int dword_1A0A10;


