#include <stdarg.h>
#include "orion_common.h"

/* file animations, picture headers (0x12C607 - 0x12E1E0) */

//----- (0012C607) --------------------------------------------------------
int OpenFileAnimation_12C607(int a1, int a2, int a3, int a4)
{
  int v4; // ecx
  _BYTE v6[68]; // [esp+0h] [ebp-88h] BYREF
  int v7; // [esp+44h] [ebp-44h]
  int v8; // [esp+64h] [ebp-24h]
  int v9; // [esp+70h] [ebp-18h]
  int v10; // [esp+74h] [ebp-14h]
  int v11; // [esp+7Ch] [ebp-Ch]

  v7 = a1;
  v11 = a2;
  dword_1BC31C = dword_1B06FC;
  if ( (a2 & 0x8000u) != 0 )
    LbxError_1273DC(v7, 4u, (int16_t)v11, a4);
  if ( *(int *)((char *)&markedTime_1845DC + 2) >> 16 == 1 )
  {
    fclose(dword_1BC338);
    dword_1BC338 = 0;
  }
    dword_1BC338 = fopen(v7, aRb);
  if ( !dword_1BC338 )
  {
    if ( !byte_184544[0] )
      LbxError_1273DC(v7, 1u, (int16_t)v11, a4);
    strcpy(v6, byte_184544);
    strcat(v6, v7);
    dword_1BC338 = fopen(v6, aRb);
    if ( !dword_1BC338 )
      LbxError_1273DC(v7, 1u, (int16_t)v11, a4);
  }
  LOWORD(dword_1845E0) = 1;
  v4 = dword_1BC338;
  fread(dword_1BC31C, 2052, 1, dword_1BC338);
  if ( *(uint16_t *)(dword_1BC31C + 2) != 65197 )
    LbxError_1273DC(v7, 7u, (int16_t)v11, v4);
  if ( (int16_t)v11 >= *(int16_t *)dword_1BC31C )
    LbxError_1273DC(v7, 8u, (int16_t)v11, v4);
  v9 = *(_DWORD *)(4 * (int16_t)v11 + dword_1BC31C + 8);
  v8 = *(_DWORD *)(dword_1BC31C + 4 * (int16_t)v11 + 12);
  v10 = v8 - v9;
  dword_1BC328 = v9;
  dword_1BC354 = v8;
  dword_1BC2E8 = v8 - v9;
  fseek(dword_1BC338, v9, SEEK_SET);
  return fread(dword_1BC31C, 0x2000, 1, dword_1BC338);
}
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 1845DC: using guessed type int markedTime_1845DC;
// 1845E0: using guessed type int dword_1845E0;
// 1B06FC: using guessed type int dword_1B06FC;
// 1BC2E8: using guessed type int dword_1BC2E8;
// 1BC31C: using guessed type int dword_1BC31C;
// 1BC328: using guessed type int dword_1BC328;
// 1BC338: using guessed type int dword_1BC338;
// 1BC354: using guessed type int dword_1BC354;


//----- (0012C7CC) --------------------------------------------------------
int DrawFileAnimationFrame_12C7CC()
{
  _DWORD *v0; // edx
  int v1; // edx
  int result; // eax
  int64_t v3; // [esp+0h] [ebp-34h]
  char *v4 = 0; // [esp+8h] [ebp-2Ch]
  int v5; // [esp+14h] [ebp-20h]
  int v6; // [esp+24h] [ebp-10h]

  curFlic_1BC2A8 = dword_1B06FC;
  if ( (*(_BYTE *)(dword_1B06FC + 11) & 0x10) != 0 )
    sub_12AE00();
  v0 = (_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  v6 = v0[1] - *v0;
  if ( GetBlockRequestedSize_110C29((PoolMemType*)animBuffer_1BC324) < v6 )
    ExitWithMessage_126487(aFileAnimationF, (int)v0);
  v5 = animBuffer_1BC324;
  // Seek to the frame inside the LBX archive: the frame offset *v0 from the
  // per-frame table is RELATIVE to this animation record's base offset
  // dword_1BC328 (the record's start in the .LBX file, set in sub_12C6xx from
  // the archive directory). The original adds them: file_pos = dword_1BC328 + *v0
  // (Orion2.exe.asm DrawFileAnimationFrame_12C7CC: `mov eax, dword_1B4328; add eax, [edx]`). Wave 07
  // reconstructed the fseek but dropped the base, so the fread landed at the
  // wrong file position and the RLE decode in sub_14852C ran off into garbage.
  fseek(dword_1BC338, dword_1BC328 + *v0, SEEK_SET);
  v1 = v6;
  fread(v5, v6, 1, dword_1BC338);
  if ( dword_1BBA28 >= 2 )
  {
    v1 = 0;
    sub_138CEE(0, 0, *(int16_t *)curFlic_1BC2A8 - 1, (*(int *)curFlic_1BC2A8 >> 16) - 1);
  }
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
  {
    switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
    {
      case 0:
        sub_12ACA4(0, 0, v5);
        break;
      case 1:
        sub_12AEC0(0, 0, v5);
        break;
      case 2:
        if ( dword_1BBA42 >> 16 == 1 )
          sub_12B501(v5);
        else
          sub_12B3E0(v5);
        if ( dword_1BBA28 >= 2 )
          sub_138CEE(0, 0, 639, 479);
        break;
      case 3:
        ExitWithMessage_126487(aRefreshMaskCan_0, v1);
      default:
        break;
    }
  }
  else
  {
    LOBYTE(v3) = *(_BYTE *)(curFlic_1BC2A8 + 11) & 3;
    switch ( (char)v3 )
    {
      case 0:
        sub_14852C(0, 0, v5); // wave 20: args recovered from original asm (x=0,y=0,data=v5)
        break;
      case 1:
        sub_1485B3(0, 0, (char *)(intptr_t)v5); // wave 20
        break;
      case 2:
        if ( dword_1BBA42 >> 16 == 1 )
          sub_12B2D9(v5);
        else
          sub_12AFCC(v5);
        if ( dword_1BBA28 >= 2 )
          sub_138CEE(0, 0, 639, 479);
        break;
      case 3:
        ExitWithMessage_126487(aRefreshMaskCan_0, v1);
      default:
        break;
    }
  }
  ++*(_WORD *)(curFlic_1BC2A8 + 4);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x20) != 0 )
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      if ( *(uint8_t *)(curFlic_1BC2A8 + 8) + 1 == *(int *)(curFlic_1BC2A8 + 4) >> 16 )
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
      }
      else
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = *(uint8_t *)(curFlic_1BC2A8 + 8);
      }
    }
  }
  else
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      result = curFlic_1BC2A8;
      *(_WORD *)(curFlic_1BC2A8 + 4) = *(_WORD *)(curFlic_1BC2A8 + 6) - 1;
    }
  }
  return result;
}
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 1B06FC: using guessed type int dword_1B06FC;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BC2A8: using guessed type int curFlic_1BC2A8;
// 1BC324: using guessed type int animBuffer_1BC324;
// 1BC328: using guessed type int dword_1BC328;
// 1BC338: using guessed type int dword_1BC338;


//----- (0012CAD6) --------------------------------------------------------
int sub_12CAD6( int a1)
{
  int v1; // edx
  _DWORD *v2; // edx
  int v3; // edx
  int result; // eax
  int v5; // [esp+14h] [ebp-20h]
  int v6; // [esp+20h] [ebp-14h]

  v1 = 2730 * a1;
  curFlic_1BC2A8 = v1 + dword_1B06FC;
  if ( *(int *)(v1 + dword_1B06FC + 4) >> 16 >= 678 )
    ExitWithMessage_126487(aTooManyFramesF, v1);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x10) != 0 )
    sub_12AE00();
  v2 = (_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  v5 = v2[1] - *v2;
  if ( GetBlockRequestedSize_110C29((PoolMemType*)animBuffer_1BC324) < v5 )
    ExitWithMessage_126487(aFileAnimationF_0, (int)v2);
  v6 = animBuffer_1BC324;
  // Multi-file animation: frame `a1` lives in file dword_1BC310[a1]; its frame
  // offset *v2 (from the per-frame table) is RELATIVE to that file's record base
  // dword_1BC348[a1]. The original adds them (Orion2.exe.asm sub_12CAD6:
  // `mov eax, dword_1B4348[eax]; add eax, [edx]`); wave 07 dropped the base, so
  // the fread landed at the wrong position and sub_12A914 decoded garbage
  // (v13 ran negative). Same class as DrawFileAnimationFrame_12C7CC.
  fseek(dword_1BC310[a1], dword_1BC348[a1] + *v2, SEEK_SET);
  v3 = v5;
  fread(v6, v5, 1, dword_1BC310[a1]);
  if ( dword_1BBA28 >= 2 )
  {
    v3 = 0;
    sub_138CEE(0, 0, *(int16_t *)curFlic_1BC2A8 - 1, (*(int *)curFlic_1BC2A8 >> 16) - 1);
  }
  switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
  {
    case 0:
      sub_12A914(0, 0, v6);
      break;
    case 1:
      ExitWithMessage_126487(aDifferentailFi, v3);
    case 2:
      ExitWithMessage_126487(aDifferentailFi_0, v3);
    case 3:
      ExitWithMessage_126487(aRefreshMaskCan_0, v3);
    default:
      break;
  }
  ++*(_WORD *)(curFlic_1BC2A8 + 4);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x20) != 0 )
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      if ( *(uint8_t *)(curFlic_1BC2A8 + 8) + 1 == *(int *)(curFlic_1BC2A8 + 4) >> 16 )
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
      }
      else
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = *(uint8_t *)(curFlic_1BC2A8 + 8);
      }
    }
  }
  else
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      result = curFlic_1BC2A8;
      *(_WORD *)(curFlic_1BC2A8 + 4) = *(_WORD *)(curFlic_1BC2A8 + 6) - 1;
    }
  }
  return result;
}
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 1B06FC: using guessed type int dword_1B06FC;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BC2A8: using guessed type int curFlic_1BC2A8;
// 1BC310: using guessed type int dword_1BC310[3];
// 1BC324: using guessed type int animBuffer_1BC324;


//----- (0012CD2D) --------------------------------------------------------
int DrawNextFileAnimationFrame_12CD2D()
{
  _DWORD *v0; // edx
  int result; // eax
  int v2; // [esp+18h] [ebp-1Ch]
  int v3; // [esp+20h] [ebp-14h]
  int v4; // [esp+24h] [ebp-10h]

  v2 = dword_1BBA28;
  dword_1BBA28 = 2;
  curFlic_1BC2A8 = dword_1B06FC;
  if ( (*(int *)(dword_1B06FC + 2) >> 16) + 1 == *(int *)(dword_1B06FC + 4) >> 16 )
    dword_1BBA28 = v2;
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x10) != 0 )
    sub_12AE00();
  v0 = (_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  v3 = v0[1] - *v0;
  if ( GetBlockRequestedSize_110C29((PoolMemType*)animBuffer_1BC324) < v3 )
    ExitWithMessage_126487(aFileAnimationF_1, (int)v0);
  v4 = animBuffer_1BC324;
  // frame offset *v0 is relative to the record base dword_1BC328 (asm DrawNextFileAnimationFrame_12CD2D:
  // `mov eax, dword_1B4328; add eax, [edx]`); same dropped-base bug as DrawFileAnimationFrame_12C7CC.
  fseek(dword_1BC338, dword_1BC328 + *v0, SEEK_SET);
  fread(v4, v3, 1, dword_1BC338);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 8) != 0 )
    ExitWithMessage_126487(aDifferentailFi_1, v3);
  switch ( *(_BYTE *)(curFlic_1BC2A8 + 11) & 3 )
  {
    case 0:
      sub_12A914(0, 0, v4);
      break;
    case 1:
      ExitWithMessage_126487(aDifferentailFi_2, v3);
    case 2:
      ExitWithMessage_126487(aDifferentailFi_3, v3);
    case 3:
      ExitWithMessage_126487(aRefreshMaskCan_0, v3);
    default:
      break;
  }
  ++*(_WORD *)(curFlic_1BC2A8 + 4);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x20) != 0 )
  {
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      if ( *(uint8_t *)(curFlic_1BC2A8 + 8) + 1 == *(int *)(curFlic_1BC2A8 + 4) >> 16 )
        *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
      else
        *(_WORD *)(curFlic_1BC2A8 + 4) = *(uint8_t *)(curFlic_1BC2A8 + 8);
    }
  }
  else if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
  {
    *(_WORD *)(curFlic_1BC2A8 + 4) = *(_WORD *)(curFlic_1BC2A8 + 6) - 1;
  }
  result = v2;
  dword_1BBA28 = v2;
  return result;
}
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 1B06FC: using guessed type int dword_1B06FC;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BC2A8: using guessed type int curFlic_1BC2A8;
// 1BC324: using guessed type int animBuffer_1BC324;
// 1BC328: using guessed type int dword_1BC328;
// 1BC338: using guessed type int dword_1BC338;


//----- (0012D1C5) --------------------------------------------------------
int sub_12D1C5(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int v5; // ecx
  _BYTE v7[96]; // [esp+0h] [ebp-8Ch] BYREF
  int v8; // [esp+60h] [ebp-2Ch]
  int v9; // [esp+64h] [ebp-28h]
  int v10; // [esp+68h] [ebp-24h]
  int v11; // [esp+74h] [ebp-18h]
  int v12; // [esp+7Ch] [ebp-10h]
  int v13; // [esp+80h] [ebp-Ch]

  v8 = a1;
  v12 = a2;
  v13 = a3;
  if ( (int16_t)a3 >= 3 )
    ExitWithMessage_126487(aMax3FileAnimat, a2);
  dword_1BC31C = 2730 * (int16_t)v13 + dword_1B06FC;
  if ( (v12 & 0x8000u) != 0 )
    LbxError_1273DC(v8, 4u, (int16_t)v12, a4);
  if ( *(int *)((char *)&dword_1845E0 + 2 * (int16_t)v13) >> 16 == 1 )
    fclose(dword_1BC310[(int16_t)v13]);
  dword_1BC310[(int16_t)v13] = fopen(v8, aRb_5);
  if ( !dword_1BC310[(int16_t)v13] )
  {
    if ( !byte_184544[0] )
      LbxError_1273DC(v8, 1u, (int16_t)v12, a4);
    strcpy(v7, byte_184544);
    strcat(v7, v8);
    v4 = fopen(v7, aRb_5);
    dword_1BC310[(int16_t)v13] = v4;
    if ( !dword_1BC310[(int16_t)v13] )
      LbxError_1273DC(v8, 1u, (int16_t)v12, a4);
  }
  *((_WORD *)&dword_1845E0 + (int16_t)v13 + 1) = 1;
  v5 = dword_1BC310[(int16_t)v13];
  fread(dword_1BC31C, 2052, 1, v5);
  if ( *(uint16_t *)(dword_1BC31C + 2) != 65197 )
    LbxError_1273DC(v8, 7u, (int16_t)v12, v5);
  if ( (int16_t)v12 >= *(int16_t *)dword_1BC31C )
    LbxError_1273DC(v8, 8u, (int16_t)v12, v5);
  v9 = *(_DWORD *)(dword_1BC31C + 4 * (int16_t)v12 + 8);
  v10 = *(_DWORD *)(dword_1BC31C + 4 * (int16_t)v12 + 12);
  v11 = v10 - v9;
  dword_1BC348[(int16_t)v13] = v9;
  dword_1BC32C[(int16_t)v13] = v10;
  dword_1BC33C[(int16_t)v13] = v11;
  fseek(dword_1BC310[(int16_t)v13], v9, SEEK_SET);
  return fread(dword_1BC31C, 2730, 1, dword_1BC310[(int16_t)v13]);
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 1845E0: using guessed type int dword_1845E0;
// 1B06FC: using guessed type int dword_1B06FC;
// 1BC310: using guessed type int dword_1BC310[3];
// 1BC31C: using guessed type int dword_1BC31C;
// 1BC32C: using guessed type int dword_1BC32C[3];
// 1BC33C: using guessed type int dword_1BC33C[3];
// 1BC348: using guessed type int dword_1BC348[3];


//----- (0012D408) --------------------------------------------------------
int sub_12D408( int a1)
{
  int v1; // edx
  _DWORD *v2; // edx
  int v3; // edx
  int result; // eax
  int64_t v5; // [esp+0h] [ebp-34h]
  char *v6; // [esp+8h] [ebp-2Ch]
  int v7; // [esp+14h] [ebp-20h]
  int v8; // [esp+20h] [ebp-14h]

  v1 = 2730 * a1;
  curFlic_1BC2A8 = v1 + dword_1B06FC;
  if ( *(int *)(v1 + dword_1B06FC + 4) >> 16 >= 678 )
    ExitWithMessage_126487(aTooManyFramesF_0, v1);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x10) != 0 )
    sub_12AE00();
  HIDWORD(v5) = curFlic_1BC2A8 + 12;
  v2 = (_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  v7 = v2[1] - *v2;
  if ( GetBlockRequestedSize_110C29((PoolMemType*)animBuffer_1BC324) < v7 )
    ExitWithMessage_126487(aFileAnimationF_3, (int)v2);
  v8 = animBuffer_1BC324;
  // frame offset *v2 is relative to the per-file record base dword_1BC348[a1]
  // (asm sub_12D408: `mov eax, dword_1B4348[eax]; ... var_1C`); same dropped-base
  // bug as sub_12CAD6 (this function is its twin, the non-differential variant).
  fseek(dword_1BC310[a1], dword_1BC348[a1] + *v2, SEEK_SET);
  v3 = v7;
  fread(v8, v7, 1, dword_1BC310[a1]);
  if ( dword_1BBA28 >= 2 )
  {
    v3 = 0;
    sub_138CEE(0, 0, *(int16_t *)curFlic_1BC2A8 - 1, (*(int *)curFlic_1BC2A8 >> 16) - 1);
  }
  LOBYTE(v5) = *(_BYTE *)(curFlic_1BC2A8 + 11) & 3;
  switch ( (char)v5 )
  {
    case 0:
      sub_14852C(0, 0, v8); // wave 20: args recovered from original asm (x=0,y=0,data=v8)
      break;
    case 1:
      sub_1485B3(0, 0, (char *)(intptr_t)v8); // wave 20
      break;
    case 2:
      if ( dword_1BBA42 >> 16 == 1 )
        sub_12B2D9(v8);
      else
        sub_12AFCC(v8);
      if ( dword_1BBA28 >= 2 )
        sub_138CEE(0, 0, 639, 479);
      break;
    case 3:
      ExitWithMessage_126487(aRefreshMaskCan_0, v3);
    default:
      break;
  }
  ++*(_WORD *)(curFlic_1BC2A8 + 4);
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x20) != 0 )
  {
    result = curFlic_1BC2A8;
    if ( *(uint8_t *)(curFlic_1BC2A8 + 8) < *(int16_t *)(curFlic_1BC2A8 + 4) )
    {
      if ( *(int *)(curFlic_1BC2A8 + 2) >> 16 == *(uint8_t *)(curFlic_1BC2A8 + 8) + 1 )
      {
        result = curFlic_1BC2A8;
        *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
      }
      else
      {
        result = curFlic_1BC2A8;
        if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
        {
          result = curFlic_1BC2A8;
          *(_WORD *)(curFlic_1BC2A8 + 4) = *(_WORD *)(curFlic_1BC2A8 + 6) - 1;
        }
      }
    }
  }
  else
  {
    result = curFlic_1BC2A8;
    if ( *(_WORD *)(curFlic_1BC2A8 + 4) >= *(_WORD *)(curFlic_1BC2A8 + 6) )
    {
      result = curFlic_1BC2A8;
      *(_WORD *)(curFlic_1BC2A8 + 4) = *(uint8_t *)(curFlic_1BC2A8 + 8);
    }
  }
  return result;
}
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 1B06FC: using guessed type int dword_1B06FC;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BC2A8: using guessed type int curFlic_1BC2A8;
// 1BC310: using guessed type int dword_1BC310[3];
// 1BC324: using guessed type int animBuffer_1BC324;


//----- (0012D6B2) --------------------------------------------------------
int SetFileAnimationFrame_12D6B2(int a1)
{
  int v1 = 0; // eax
  int result; // eax
  int v3; // [esp+0h] [ebp-4h]

  v3 = a1;
  dword_1BC320 = dword_1B06FC;
  if ( (int16_t)a1 >= *(int16_t *)(dword_1B06FC + 6) )
  {
    HIWORD(v1) = HIWORD(dword_1BC320);
    LOWORD(v1) = *(_WORD *)(dword_1BC320 + 6);
    v3 = v1 - 1;
  }
  result = v3;
  *(_WORD *)(dword_1BC320 + 4) = v3;
  return result;
}
// 1B06FC: using guessed type int dword_1B06FC;
// 1BC320: using guessed type int dword_1BC320;


//----- (0012D70B) --------------------------------------------------------
int16_t sub_12D70B()
{
  dword_1BC320 = dword_1B06FC;
  return *(_WORD *)(dword_1B06FC + 4);
}
// 1B06FC: using guessed type int dword_1B06FC;
// 1BC320: using guessed type int dword_1BC320;


//----- (0012D745) --------------------------------------------------------
int16_t sub_12D745( int a1)
{
  dword_1BC320 = 2730 * a1 + dword_1B06FC;
  return *(_WORD *)(dword_1BC320 + 4);
}
// 1B06FC: using guessed type int dword_1B06FC;
// 1BC320: using guessed type int dword_1BC320;


//----- (0012D78E) --------------------------------------------------------
int SetAnimBufferToBackPage_12D78E()
{
  int result; // eax

  result = backPage_1BB8FC;
  animBuffer_1BC324 = backPage_1BB8FC;
  return result;
}
// 1BB8FC: using guessed type int backPage_1BB8FC;
// 1BC324: using guessed type int animBuffer_1BC324;


//----- (0012D7B7) --------------------------------------------------------
int SetAnimBuffer_12D7B7(int result)
{
  animBuffer_1BC324 = result;
  return result;
}
// 1BC324: using guessed type int animBuffer_1BC324;


//----- (0012D7E3) --------------------------------------------------------
int sub_12D7E3(int a1)
{
  int result; // eax

  curFlic_1BC2A8 = 2730 * a1 + dword_1B06FC;
  if ( *(int *)(2730 * a1 + dword_1B06FC + 4) >> 16 >= 678 )
    ExitWithMessage_126487(aTooManyFramesF_1, 2730 * a1);
  result = *(_BYTE *)(curFlic_1BC2A8 + 11) & 0x10;
  if ( (*(_BYTE *)(curFlic_1BC2A8 + 11) & 0x10) != 0 )
    return sub_12AE00();
  return result;
}
// 1B06FC: using guessed type int dword_1B06FC;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012D88F) --------------------------------------------------------
int sub_12D88F( int a1, int a2)
{
  int v2 = 0; // eax
  int result; // eax
  int v4; // [esp+4h] [ebp-4h]

  v4 = a2;
  dword_1BC320 = 2730 * a1 + dword_1B06FC;
  if ( (int16_t)a2 >= *(int16_t *)(2730 * a1 + dword_1B06FC + 6) )
  {
    HIWORD(v2) = HIWORD(dword_1BC320);
    LOWORD(v2) = *(_WORD *)(dword_1BC320 + 6);
    v4 = v2 - 1;
  }
  result = v4;
  *(_WORD *)(dword_1BC320 + 4) = v4;
  return result;
}
// 1B06FC: using guessed type int dword_1B06FC;
// 1BC320: using guessed type int dword_1BC320;


//----- (0012D8F5) --------------------------------------------------------
int CreateBlankPicture_12D8F5( int a1, int a2, int a3)
{
  int result; // eax

  InitPictureHeader_12D943(a1, a2, (_WORD *)a3);
  result = a3 + 16;
  MemSet_127678((char *)(a3 + 16), a1 * a2, 0);
  return result;
}


//----- (0012D943) --------------------------------------------------------
int InitPictureHeader_12D943( int a1, int a2, _WORD *a3)
{
  int result; // eax

  curFlic_1BC2A8 = (int)a3;
  *a3 = a1;
  *(_WORD *)(curFlic_1BC2A8 + 2) = a2;
  *(_WORD *)(curFlic_1BC2A8 + 4) = 0;
  *(_WORD *)(curFlic_1BC2A8 + 6) = 1;
  *(_BYTE *)(curFlic_1BC2A8 + 8) = 0;
  *(_BYTE *)(curFlic_1BC2A8 + 9) = 0;
  *(_BYTE *)(curFlic_1BC2A8 + 10) = 0;
  *(_BYTE *)(curFlic_1BC2A8 + 11) = 1;
  result = curFlic_1BC2A8;
  *(_DWORD *)(curFlic_1BC2A8 + 12) = 16;
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012DAA4) --------------------------------------------------------
int GetPictureBufferSize_12DAA4( int a1, int a2)
{
  return 4 * ((a1 * a2 + 19 - (__CFSHL__((a1 * a2 + 19) >> 31, 2) + 4 * ((a1 * a2 + 19) >> 31))) >> 2);
}


//----- (0012DAFC) --------------------------------------------------------
int sub_12DAFC(int a1)
{
  char v1; // dl
  int result; // eax

  curFlic_1BC2A8 = a1;
  v1 = *(_BYTE *)(a1 + 11) | 8;
  result = curFlic_1BC2A8;
  *(_BYTE *)(curFlic_1BC2A8 + 11) = v1;
  return result;
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012DFB2) --------------------------------------------------------
_BYTE *sub_12DFB2(int a1, int16_t *a2, int a3)
{
  _BYTE *v5; // [esp+18h] [ebp-28h]
  int16_t v6; // [esp+2Ch] [ebp-14h]
  int16_t v7; // [esp+30h] [ebp-10h]

  curFlic_1BC2A8 = (int)a2;
  v6 = *a2;
  v7 = a2[1];
  v5 = (char *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6];
  if ( a3 && a3 != 1 )
  {
    if ( a2 == (int16_t *)a1 )
    {
      return sub_1478C3(v5, v6, v7);
    }
    else
    {
      InitPictureHeader_12D943(v6, v7, (_WORD *)a1);
      return (_BYTE *)sub_1478EF((int)v5, v6, v7, (char *)(a1 + 16));
    }
  }
  else if ( a2 == (int16_t *)a1 )
  {
    return sub_14787E(v5, v6, v7);
  }
  else
  {
    InitPictureHeader_12D943(v6, v7, (_WORD *)a1);
    return sub_1478A6(v5, v6, v7, a1 + 16);
  }
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012E0B2) --------------------------------------------------------
_BYTE *sub_12E0B2(int a1, int16_t *a2)
{
  _BYTE *v4; // [esp+8h] [ebp-18h]
  int16_t v5; // [esp+18h] [ebp-8h]
  int16_t v6; // [esp+1Ch] [ebp-4h]

  curFlic_1BC2A8 = (int)a2;
  v5 = *a2;
  v6 = a2[1];
  v4 = (char *)a2 + *(_DWORD *)&a2[2 * (*(int *)(a2 + 1) >> 16) + 6];
  InitPictureHeader_12D943(*a2, v6, (_WORD *)a1);
  return MemCopy_12779E((_BYTE *)(a1 + 16), v4, v6 * v5);
}
// 1BC2A8: using guessed type int curFlic_1BC2A8;


//----- (0012E148) --------------------------------------------------------
char *sub_12E148(int a1, int a2, int a3, int a4, int a5)
{
  int v6; // [esp+10h] [ebp-24h] BYREF
  int16_t v7[6]; // [esp+14h] [ebp-20h] BYREF
  int v8; // [esp+20h] [ebp-14h] BYREF
  int16_t v9[4]; // [esp+24h] [ebp-10h] BYREF
  int v10; // [esp+2Ch] [ebp-8h]
  int v11; // [esp+30h] [ebp-4h]

  *(_DWORD *)v9 = a1;
  *(_DWORD *)v7 = a2;
  v6 = a3;
  v8 = a4;
  if ( (int16_t)a3 < (int16_t)a1 )
  {
    SwapWord_133111(v9, (int16_t *)&v6);
    SwapWord_133111(v7, (int16_t *)&v8);
  }
  v10 = v6 - *(_DWORD *)v9 + 1;
  v11 = v8 - *(_DWORD *)v7 + 1;
  InitPictureHeader_12D943(v6 - v9[0] + 1, v11, (_WORD *)a5);
  return sub_14791B(
           (char *)(drawPage_1BB904 + v9[0] + HIDWORD(qword_184530) * v7[0]),
           (int16_t)v10,
           (int16_t)v11,
           (char *)(a5 + 16));
}
// 184530: using guessed type int64_t qword_184530;
// 1BB904: using guessed type int drawPage_1BB904;


//----- (0012E1E0) --------------------------------------------------------
int sub_12E1E0( int a1, int a2, int16_t *a3, int a4)
{
  int result; // eax
  int v5; // [esp+4h] [ebp-38h]
  int v6; // [esp+14h] [ebp-28h]
  int v7; // [esp+18h] [ebp-24h]
  int16_t v8; // [esp+20h] [ebp-1Ch]
  int i; // [esp+24h] [ebp-18h]
  int16_t v10; // [esp+28h] [ebp-14h]
  int16_t v11; // [esp+2Ch] [ebp-10h]
  int16_t j; // [esp+30h] [ebp-Ch]
  char v13; // [esp+34h] [ebp-8h]

  curFlic_1BC2A8 = (int)a3;
  v11 = *a3;
  v8 = a3[1];
  if ( *a3 + a1 <= 24 )
  {
    v10 = 0;
  }
  else
  {
    v10 = a1 + *a3 - 24;
    v11 = 24 - a1;
  }
  if ( a3[1] + a2 > 24 )
    v8 = 24 - a2;
  v6 = curFlic_1BC2A8 + *(_DWORD *)(curFlic_1BC2A8 + 12 + 4 * (*(int *)(curFlic_1BC2A8 + 2) >> 16));
  v5 = 0;
  v7 = a1 + 24 * a2;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( (int16_t)i >= v8 )
      break;
    for ( j = 0; j < v11; ++j )
    {
      v13 = *(_BYTE *)(v5 + v6);
      if ( v13 )
        *(_BYTE *)(v7 + dword_1BB900 + 576 * a4) = v13;
      ++v5;
      ++v7;
    }
    v5 += v10;
    v7 += 24 - v11;
  }
  return result;
}
// 1BB900: using guessed type int dword_1BB900;
// 1BC2A8: using guessed type int curFlic_1BC2A8;


