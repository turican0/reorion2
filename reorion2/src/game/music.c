#include <stdarg.h>
#include "orion_common.h"

/* music (0x24677 - 0x2496C) */

//----- (00024677) --------------------------------------------------------
int PlayMusic_24677(int result, int a2, int a3)
{
  int v3; // eax
  int v4; // eax

  result = (int16_t)result;   /* wave 185: the original reads only the low word */
  if ( optMusic_199BEF == 1 )
  {
    if ( (_WORD)result != word_180EB8 )
    {
      word_180EB6 = 1;
      word_180EB8 = result;
      word_180EBA = a2;
    }
    switch ( word_180EB6 )
    {
      case 1:
        result = FadeOutStreamMusic_113C28(30);
        word_180EB6 = 2;
        return result;
      case 2:
        result = GetStreamMusicSampleVolume_113B56();
        if ( (_WORD)result )
          return result;
        StopStreamMusic_113A4E();
        if ( word_180EB8 <= 100 )
        {
          SetStreamLbxName_1136EC(aStreamLbx);
          v3 = word_180EB8;
        }
        else
        {
          SetStreamLbxName_1136EC(aStreamhdLbx);
          v3 = word_180EB8 - 100;
        }
        PlayStreamMusicDefaultVolume_113A20(v3);
        word_180EB4 = word_180EB8;
        if ( word_180EBA == -1 && a3 == 1 )
          SetStreamMusicLoops_113BAC(-1);
        SetStreamMusicSampleVolume_113AF2(0);
        FadeInStreamMusic_113CBD(30);
        result = word_180EBA;
        if ( word_180EBA != -1 )
        {
          word_180EB6 = 3;
          return result;
        }
        goto LABEL_27;
      case 3:
        result = sub_113BCE();
        if ( !result )
        {
          StopStreamMusic_113A4E();
          if ( word_180EBA == -2 )
          {
            word_180EB4 = j___clock(-2, 0, a3) % 3uLL + 1;
            SetStreamLbxName_1136EC(aStreamLbx);
            PlayStreamMusicDefaultVolume_113A20(word_180EB4);
          }
          else
          {
            if ( word_180EBA <= 100 )
            {
              SetStreamLbxName_1136EC(aStreamLbx);
              v4 = word_180EBA;
            }
            else
            {
              SetStreamLbxName_1136EC(aStreamhdLbx);
              v4 = word_180EBA - 100;
            }
            PlayStreamMusicDefaultVolume_113A20(v4);
            word_180EB4 = word_180EBA;
          }
          if ( a3 == 1 )
            SetStreamMusicLoops_113BAC(-1);
          SetStreamMusicSampleVolume_113AF2(0);
          result = FadeInStreamMusic_113CBD(30);
LABEL_27:
          word_180EB6 = 4;
        }
        break;
    }
  }
  return result;
}
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 180EB4: using guessed type int16_t word_180EB4;
// 180EB6: using guessed type int16_t word_180EB6;
// 180EB8: using guessed type int16_t word_180EB8;
// 180EBA: using guessed type int16_t word_180EBA;
// 199BEF: using guessed type char optMusic_199BEF;


//----- (00024831) --------------------------------------------------------
int StopStreamMusicReset_24831()
{
  word_180EB8 = -1;
  word_180EB4 = -1;
  SetStreamMusicSampleVolume_113AF2(0);
  return StopStreamMusic_113A4E();
}
// 180EB4: using guessed type int16_t word_180EB4;
// 180EB8: using guessed type int16_t word_180EB8;


//----- (0002484F) --------------------------------------------------------
int PlayRandomMapMusic_2484F()
{
  int16_t v0; // dx
  int v1; // eax
  int v2; // eax
  int result = 0; // eax  // vlna 15: Hex-Rays artefakt neinicializovaneho navratu
                          // (optMusic_199BEF != 1 -> return result). Debug RTC jinak pada.

  PortDebug_Checkpoint("hudba.2484F_vstup", (int)word_180EB4);
  if ( optMusic_199BEF == 1 )
  {
    word_180EB8 = -1;
    if ( word_180EB4 != 1 && word_180EB4 != 2 && word_180EB4 != 3 )
    {
      PortDebug_Checkpoint("hudba.2484F_spousti", 1);
      FadeOutStreamMusic_113C28(1);
      v0 = GetStreamMusicSampleVolume_113B56();
      while ( v0 > 0 )
      {
        v1 = GetStreamMusicSampleVolume_113B56();
        v0 = v1;
        ServiceAudioTick_FE8BE(v1, 0, 0, 0);
      }
      v2 = StopStreamMusic_113A4E();
      word_180EB4 = j___clock(v2, 0, 3) % 3uLL + 1;
      SetStreamLbxName_1136EC(aStreamLbx);
      PlayStreamMusicDefaultVolume_113A20(word_180EB4);
      SetStreamMusicLoops_113BAC(-1);
      word_180EB8 = -1;
      SetStreamMusicSampleVolume_113AF2(0);
      PortDebug_Checkpoint("hudba.2484F_pred_113CBD", (int)word_180EB4);
      return FadeInStreamMusic_113CBD(30);
    }
  }
  return result;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 180EB4: using guessed type int16_t word_180EB4;
// 180EB8: using guessed type int16_t word_180EB8;
// 199BEF: using guessed type char optMusic_199BEF;


//----- (0002490D) --------------------------------------------------------
int sub_2490D(int16_t *a1)
{
  int v1; // ebx
  int16_t v2; // cx
  int result; // eax

  if ( optMusic_199BEF == 1 )
  {
    word_180EB8 = -1;
    FadeOutStreamMusic_113C28(1);
    v1 = 0;
    v2 = GetStreamMusicSampleVolume_113B56();
    while ( v2 > 0 )
    {
      v2 = GetStreamMusicSampleVolume_113B56();
      if ( !((int16_t)v1 % 18) )
        ServiceAudioTick_FE8BE((int16_t)v1 / 18, 0, v1, a1);
      ++v1;
    }
    result = StopStreamMusic_113A4E();
    word_180EB4 = -1;
  }
  return result;
}
// 180EB4: using guessed type int16_t word_180EB4;
// 180EB8: using guessed type int16_t word_180EB8;
// 199BEF: using guessed type char optMusic_199BEF;


//----- (0002496C) --------------------------------------------------------
int PlayRandomCombatMusic_2496C()
{
  int16_t v0; // dx
  int v1; // eax
  int v2; // eax
  int result; // eax

  if ( optMusic_199BEF == 1 )
  {
    word_180EB8 = -1;
    FadeOutStreamMusic_113C28(1);
    v0 = GetStreamMusicSampleVolume_113B56();
    while ( v0 > 0 )
    {
      v1 = GetStreamMusicSampleVolume_113B56();
      v0 = v1;
      ServiceAudioTick_FE8BE(v1, 0, 0, 0);
    }
    v2 = StopStreamMusic_113A4E();
    word_180EB4 = j___clock(v2, 0, 3) % 3uLL + 4;
    SetStreamLbxName_1136EC(aStreamLbx);
    PlayStreamMusicDefaultVolume_113A20(word_180EB4);
    SetStreamMusicLoops_113BAC(-1);
    SetStreamMusicSampleVolume_113AF2(0);
    return FadeInStreamMusic_113CBD(30);
  }
  return result;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 129FE4: using guessed type int64_t j___clock(_DWORD, _DWORD, _DWORD);
// 180EB4: using guessed type int16_t word_180EB4;
// 180EB8: using guessed type int16_t word_180EB8;
// 199BEF: using guessed type char optMusic_199BEF;


