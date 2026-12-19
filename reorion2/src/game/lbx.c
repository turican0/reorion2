#include <stdarg.h>
#include "orion_common.h"

/* LBX loading (0x126ABD - 0x12760B) */

//----- (00126ABD) --------------------------------------------------------
_DWORD *LbxLoad_126ABD(int a1, int a2)
{
  return LbxLoadEntry_126CEB(a1, a2, 0, 0);
}


//----- (00126AFD) --------------------------------------------------------
_DWORD *LbxReload_126AFD(int a1, int a2, int a3)
{
  return LbxLoadEntry_126CEB(a1, a2, a3, 1);
}


//----- (00126B42) --------------------------------------------------------
_DWORD *LbxReloadNext_126B42(int a1, int a2, int a3)
{
  return LbxLoadEntry_126CEB(a1, a2, a3, 2);
}


//----- (00126BDD) --------------------------------------------------------
_DWORD *LbxReloadRecords_126BDD(int a1, int a2, int a3, unsigned int a4, unsigned int a5, int a6)
{
  return sub_126F3B(a1, a2, a3, 1, a4, a5, a6);
}


//----- (00126C37) --------------------------------------------------------
_DWORD *LbxReloadNextRecords_126C37(int a1, int a2, int a3, unsigned int a4, unsigned int a5, int a6)
{
  return sub_126F3B(a1, a2, a3, 2, a4, a5, a6);
}


//----- (00126C91) --------------------------------------------------------
_DWORD *LbxLoadRecordsTo_126C91(int a1, int a2, int a3, unsigned int a4, unsigned int a5, int a6)
{
  return sub_126F3B(a1, a2, a3, 3, a4, a5, a6);
}


//----- (00126CEB) --------------------------------------------------------
_DWORD *LbxLoadEntry_126CEB_131(int a1, int a2, int a3, int a4)
{
  int v4; // edx
  _BYTE v6[60]; // [esp+0h] [ebp-80h] BYREF
  int v7; // [esp+3Ch] [ebp-44h]
  int v8; // [esp+40h] [ebp-40h]
  int v9; // [esp+44h] [ebp-3Ch]
  int v10; // [esp+50h] [ebp-30h]
  int v11; // [esp+68h] [ebp-18h]
  int v12; // [esp+6Ch] [ebp-14h]
  int v13; // [esp+70h] [ebp-10h]
  _DWORD *v14; // [esp+78h] [ebp-8h]

  v7 = a1;
  v10 = a2;
  v8 = a3;
  v9 = a4;
  if ( a2 < 0 )
    LbxError_1273DC(v7, 4u, v10, a4);
  if ( !dword_184576 || stricmp(v7, LBX_LAST_NAME) )
  {
    if ( dword_184576 )
      fclose(dword_1BC26C);
    strcpy(LBX_LAST_NAME, v7);
    dword_1BC26C = fopen(v7, aRb_3);
    if ( !dword_1BC26C )
    {
      if ( !byte_184544[0] )
        LbxError_1273DC(v7, 1u, v10, a4);
      strcpy(v6, byte_184544);
      strcat(v6, LBX_LAST_NAME);
      dword_1BC26C = fopen(v6, aRb_3);
      if ( !dword_1BC26C )
        LbxError_1273DC(v7, 1u, v10, a4);
    }
    a4 = dword_1BC26C;
    fread(&unk_1BBA6C, 2048, 1, dword_1BC26C);
    if ( (uint16_t)word_1BBA6E != 65197 )
      LbxError_1273DC(v7, 7u, v10, a4);
    dword_184576 = 1;
  }
  if ( (int)unk_1BBA6A >> 16 <= v10 )
    LbxError_1273DC(v7, 8u, v10, a4);
  v11 = dword_1BBA74[v10];
  v12 = dword_1BBA78[v10];
  v13 = v12 - v11;
  v4 = v11;
  fseek(dword_1BC26C, v11, SEEK_SET);
  switch ( v9 )
  {
    case 0:
      v14 = PoolAllocNoHeader_111131(v13, v4);
      if ( !v14 )
        LbxError_1273DC(v7, 3u, v10, a4);
      goto LABEL_28;
    case 1:
      v14 = TryAllocateFirstBlock_111188(v8, v13);
      if ( !v14 )
        LbxError_1273DC(v7, 5u, v10, a4);
      goto LABEL_28;
    case 2:
      v14 = TryAllocateNextBlock_1111D6(v8, v13);
      if ( !v14 )
        LbxError_1273DC(v7, 5u, v10, a4);
      goto LABEL_28;
    case 4:
      return 0;
    default:
LABEL_28:
      fread(v14, v13, 1, dword_1BC26C);
      return v14;
  }
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184576: using guessed type int dword_184576;
// 1BBA6E: using guessed type int16_t word_1BBA6E;
// 1BBA74: using guessed type int dword_1BBA74[];
// 1BBA78: using guessed type int dword_1BBA78[509];
// 1BC26C: using guessed type int dword_1BC26C;


//----- (00126F3B) --------------------------------------------------------
_DWORD *sub_126F3B_131(int a1, int a2, int a3, int a4, unsigned int a5, unsigned int a6, int a7)
{
  int v7; // ecx
  _BYTE v9[60]; // [esp+0h] [ebp-88h] BYREF
  int v10; // [esp+3Ch] [ebp-4Ch]
  _DWORD *v11; // [esp+40h] [ebp-48h]
  int v12; // [esp+44h] [ebp-44h]
  int v13; // [esp+4Ch] [ebp-3Ch]
  int v14; // [esp+50h] [ebp-38h]
  int v15; // [esp+64h] [ebp-24h]
  int v16; // [esp+6Ch] [ebp-1Ch]
  _DWORD *v17; // [esp+7Ch] [ebp-Ch]
  int v18; // [esp+80h] [ebp-8h] BYREF
  int v19; // [esp+84h] [ebp-4h] BYREF

  v12 = a1;
  v10 = a2;
  v11 = (_DWORD *)a3;
  v14 = a4;
  if ( a2 < 0 )
    LbxError_1273DC(v12, 4u, v10, a4);
  if ( !dword_184576 || stricmp(v12, LBX_LAST_NAME) )
  {
    if ( dword_184576 )
      fclose(dword_1BC26C);
    strcpy(LBX_LAST_NAME,v12);
    dword_1BC26C = fopen(v12, aRb_3);
    if ( !dword_1BC26C )
    {
      if ( !byte_184544[0] )
        LbxError_1273DC(v12, 1u, v10, a4);
      strcpy(v9, byte_184544);
      strcat(v9, LBX_LAST_NAME);
      dword_1BC26C = fopen(v9, aRb_3);
      if ( !dword_1BC26C )
        LbxError_1273DC(v12, 1u, v10, a4);
    }
    a4 = dword_1BC26C;
    fread(&unk_1BBA6C, 2048, 1, dword_1BC26C);
    if ( (uint16_t)word_1BBA6E != 65197 )
      LbxError_1273DC(v12, 7u, v10, a4);
    dword_184576 = 1;
  }
  if ( (int)unk_1BBA6A >> 16 <= v10 )
    LbxError_1273DC(v12, 8u, v10, a4);
  v16 = dword_1BBA74[v10];
  v13 = dword_1BBA78[v10];
  v15 = v13 - v16;
  fseek(dword_1BC26C, v16, SEEK_SET);
  fread(&v18, 2, 1, dword_1BC26C);
  v7 = dword_1BC26C;
  fread(&v19, 2, 1, dword_1BC26C);
  if ( a6 == -1 )
    a6 = v18 - a5;
  if ( (uint16_t)v18 <= a5 )
    LbxError_1273DC(v12, 0xAu, v10, v7);
  if ( (_WORD)v19 != a7 )
    LbxError_1273DC(v12, 9u, v10, v7);
  fseek(dword_1BC26C, (uint16_t)v19 * a5, SEEK_CUR);   /* 127155: edx = word var_4 * arg_0, ebx = 1 */
  // PORT (wave 23b): Hex-Rays inserted spurious `return result;` (result is
  // never assigned - always garbage) at the end of case 0/1/2, but the real
  // asm (Debug/diss/Orion2.exe.asm sub_126F3B @ 0x126F3B) shows ALL FOUR
  // cases just store their pointer into var_C and jump to the SAME shared
  // `def_127190` epilogue (fread + return) - there is no early return
  // anywhere in the switch. This is why LbxReloadNextRecords_126C37 (mode 2, used by e.g.
  // orion_part_07.c's estrings-record loader) returned garbage/-1 instead of
  // the freshly-read buffer: callers treating that -1 as a valid pointer
  // crashed downstream (sub_12760B reading through it).
  v15 = a6 * (uint16_t)v19;
  switch ( v14 )
  {
    case 0:
      v17 = PoolAllocNoHeader_111131(v15, a6 * (uint16_t)v19);
      if ( !v17 )
        LbxError_1273DC(v12, 3u, v10, v7);
      break;
    case 1:
      v17 = TryAllocateFirstBlock_111188((int)v11, v15);
      if ( !v17 )
        LbxError_1273DC(v12, 5u, v10, v7);
      break;
    case 2:
      v17 = TryAllocateNextBlock_1111D6((int)v11, v15);
      if ( !v17 )
        LbxError_1273DC(v12, 5u, v10, v7);
      break;
    case 3:
      v17 = v11;
      break;
    default:
      break;
  }
  fread(v17, v15, 1, dword_1BC26C);
  return v17;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184576: using guessed type int dword_184576;
// 1BBA6E: using guessed type int16_t word_1BBA6E;
// 1BBA74: using guessed type int dword_1BBA74[];
// 1BBA78: using guessed type int dword_1BBA78[509];
// 1BC26C: using guessed type int dword_1BC26C;


//----- (00127233) --------------------------------------------------------
int sub_127233_131(int a1, int a2, int a3, int a4)
{
  _BYTE v5[60]; // [esp+0h] [ebp-80h] BYREF
  int v6; // [esp+3Ch] [ebp-44h]
  int v7; // [esp+50h] [ebp-30h]
  int v8; // [esp+68h] [ebp-18h]
  int v9; // [esp+6Ch] [ebp-14h]
  int v10; // [esp+70h] [ebp-10h]
  int v11; // [esp+74h] [ebp-Ch] BYREF

  v6 = a1;
  v7 = a2;
  if ( a2 < 0 )
    LbxError_1273DC(v6, 4u, v7, a4);
  if ( !dword_184576 || stricmp(v6, LBX_LAST_NAME) )
  {
    if ( dword_184576 )
      fclose(dword_1BC26C);
    strcpy(LBX_LAST_NAME,v6);
    dword_1BC26C = fopen(v6, aRb);
    if ( !dword_1BC26C )
    {
      if ( !byte_184544[0] )
        LbxError_1273DC(v6, 1u, v7, a4);
      strcpy(v5, byte_184544);
      strcat(v5, LBX_LAST_NAME);
    dword_1BC26C = fopen(v5, aRb);
      if ( !dword_1BC26C )
        LbxError_1273DC(v6, 1u, v7, a4);
    }
    a4 = dword_1BC26C;
    fread(&unk_1BBA6C, 2048, 1, dword_1BC26C);
    if ( (uint16_t)word_1BBA6E != 65197 )
      LbxError_1273DC(v6, 7u, v7, a4);
    dword_184576 = 1;
  }
  if ( (int)unk_1BBA6A >> 16 <= v7 )
    LbxError_1273DC(v6, 8u, v7, a4);
  v8 = dword_1BBA74[v7];
  v9 = dword_1BBA78[v7];
  v10 = v9 - v8;
  fseek(dword_1BC26C, v8, SEEK_SET);
  fread(&v11, 2, 1, dword_1BC26C);
  return v11;
}
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 13C896: using guessed type int stricmp(_DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184576: using guessed type int dword_184576;
// 1BBA6E: using guessed type int16_t word_1BBA6E;
// 1BBA74: using guessed type int dword_1BBA74[];
// 1BBA78: using guessed type int dword_1BBA78[509];
// 1BC26C: using guessed type int dword_1BC26C;


//----- (001273DC) --------------------------------------------------------
void LbxError_1273DC(int a1, unsigned int a2, int a3, int a4)
{
  char *v4; // edx
  char v5[120]; // [esp+0h] [ebp-98h] BYREF
  _BYTE v6[20]; // [esp+78h] [ebp-20h] BYREF
  int v7; // [esp+8Ch] [ebp-Ch]
  unsigned int v8; // [esp+90h] [ebp-8h]
  int v9 = 0; // [esp+94h] [ebp-4h]

  v7 = a1;
  v8 = a2;
  strcpy(v5, a1);
  strcat(v5, aEntry);
  itoa(v9, v6, 10, a4);
  strcat(v5, v6);
  v4 = asc_17A680;
  strcat(v5, asc_17A680);
  if ( v8 < 5 )
  {
    if ( v8 < 2 )
    {
      if ( v8 == 1 )
      {
        v4 = aCouldNotBeFoun;
        strcat(v5, aCouldNotBeFoun);
      }
    }
    else if ( v8 <= 2 )
    {
      v4 = aHasBeenCorrupt;
      strcat(v5, aHasBeenCorrupt);
    }
    else if ( v8 <= 3 )
    {
      strcpy(v5, "Insufficient memory. You need at least 575K free. Try removing all TSR's.");
    }
    else
    {
      v4 = aHasAnImproperE;
      strcat(v5, aHasAnImproperE);
    }
  }
  else if ( v8 <= 5 )
  {
    v4 = aFailedToReload;
    strcat(v5, aFailedToReload);
  }
  else if ( v8 < 9 )
  {
    if ( v8 >= 7 )
    {
      if ( v8 <= 7 )
      {
        v4 = aIsNotAnLbxFile;
        strcat(v5, aIsNotAnLbxFile);
      }
      else
      {
        v4 = aExceedsNumberO;
        strcat(v5, aExceedsNumberO);
      }
    }
  }
  else if ( v8 <= 9 )
  {
    v4 = aHasAnIncorrect;
    strcat(v5, aHasAnIncorrect);
  }
  else if ( v8 <= 0xA )
  {
    v4 = aExceedsNumberO_0;
    strcat(v5, aExceedsNumberO_0);
  }
  else if ( v8 == 16 )
  {
    v4 = aVgaFileAnimati;
    strcat(v5, aVgaFileAnimati);
  }
  ExitWithMessage_126487(v5, (int)v4);   /* 1.50 127588: sub_16957E - Hook150_Exit inside ExitWithMessage_126487 */
}
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);


//----- (00127593) --------------------------------------------------------
int sub_127593(int a1)
{
  int result; // eax
  int i; // [esp+4h] [ebp-8h]

  strcpy(byte_184544, a1);
  for ( i = 0; i < 100 && byte_184544[i]; ++i )
    ;
  result = *((uint8_t *)&dword_184540 + i + 3);
  if ( result != 92 )
    return strcat(byte_184544, asc_17A7E7);
  return result;
}
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184540: using guessed type int dword_184540;


//----- (0012760B) --------------------------------------------------------
int sub_12760B(char *a1)
{
  int v1; // edx
  char v2; // cl
  int v3; // ebx
  int v4; // ebx

  PortDebug_Checkpoint("12760B.enter.a1", (int)(intptr_t)a1);
  while ( 1 )
  {
    v1 = IsTable[(uint8_t)(*a1 + 1)] & 2;
    if ( (IsTable[(uint8_t)(*a1 + 1)] & 2) == 0 )
      break;
    ++a1;
  }
  v2 = *a1;
  LOBYTE(v1) = *a1;
  if ( v1 == 43 || v1 == 45 )
    ++a1;
  v3 = 0;
  while ( (IsTable[(uint8_t)(*a1 + 1)] & 0x20) != 0 )
  {
    v4 = (uint8_t)*a1++ + 10 * v3;
    v3 = v4 - 48;
  }
  if ( v2 == 45 )
    return -v3;
  return v3;
}


