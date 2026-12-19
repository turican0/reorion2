#include <stdarg.h>
#include "orion_common.h"

/* AIL MIDI driver internals (0x15A340 - 0x162E63) */

//----- (0015A340) --------------------------------------------------------
int sub_15A340(int a1, void *a2)
{
  int result; // eax
  int v3; // esi
  int v4; // eax
  unsigned int v5; // eax
  unsigned int v6; // edi
  int *v7; // esi

  result = sub_154B18(a1, 0);
  v3 = result;
  if ( result )
  {
    v4 = sub_154A9A(a1);
    v5 = AilInstallDriver_140819(v3, v4);   /* 15A381 */
    v6 = v5;
    off_189868(v3);
    if ( v6 )
    {
      v7 = sub_159CA0(v6, a2);
      if ( !v7 )
        AilUninstallDriver_14090C(v6);
      return (int)v7;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    strcpy(&byte_1C9440, "Driver file not found\n");
  }
  return result;
}
// 189868: using guessed type int (*off_189868)(_DWORD);
// 1C9440: using guessed type char byte_1C9440;


//----- (0015A3C0) --------------------------------------------------------
void sub_15A3C0(int a1, int a2, void *a3)
{
  int v3; // eax
  unsigned int v4; // esi

  v3 = AilInstallDriver_140819(a1, a2);   /* wave 184: AilInstallDriver_140819 returns its result */
  v4 = v3;
  if ( v3 )
  {
    if ( !sub_159CA0(v3, a3) )
      AilUninstallDriver_14090C(v4);
  }
}


//----- (0015A400) --------------------------------------------------------
void InstallMdiDriverFromIni_15A400()
{
  _BYTE v0[128]; // [esp+0h] [ebp-120h] BYREF
  char v1[128]; // [esp+80h] [ebp-A0h] BYREF
  _BYTE v2[32]; // [esp+100h] [ebp-20h] BYREF

  if ( AilApiReadIni_13FD50((int)v0, &aRmdiIni[1]) )
    AilInstallMdiDriverFile_142425(v1, v2);
  else
    strcpy(&byte_1C9440, "Unable to open file MDI.INI\n");
}
// 1C9440: using guessed type char byte_1C9440;


//----- (0015A460) --------------------------------------------------------
void sub_15A460(unsigned int *a1)
{
  AilUninstallDriver_14090C(*a1);
}


//----- (0015A470) --------------------------------------------------------
int sub_15A470(char *a1)
{
  char *v2; // edi
  char v3; // al
  char v4; // al
  int result; // eax
  unsigned int v6; // kr04_4
  unsigned int v7; // edx
  unsigned int v8; // kr08_4

  v2 = aSample;
  do
  {
    v3 = *a1;
    *v2 = *a1;
    if ( !v3 )
      break;
    v4 = a1[1];
    a1 += 2;
    v2[1] = v4;
    v2 += 2;
  }
  while ( v4 );
  result = 0;
  v6 = strlen(aSample) + 1;
  v7 = v6 - 2;
  if ( v6 != 2 )
  {
    while ( 1 )
    {
      result = (uint8_t)aSample[v7];
      if ( result == 92 )
        break;
      if ( result == 46 )
      {
        BYTE1(result) = 0;
        aSample[v7] = 0;
        return result;
      }
      if ( !--v7 )
        return result;
    }
    result = 0;
    v8 = strlen(aSample) + 1;
    if ( v7 == v8 - 2 )
      aSample[v8 - 2] = 0;
  }
  return result;
}


//----- (0015A4F0) --------------------------------------------------------
_DWORD *sub_15A4F0(int a1)
{
  int v1; // eax
  int v2; // edx
  _DWORD *v4; // esi

  sub_13F949();
  v1 = 0;
  if ( *(int *)(a1 + 28) > 0 )
  {
    v2 = *(_DWORD *)(a1 + 24);
    do
    {
      if ( *(_DWORD *)(v2 + 4) == 1 )
        break;
      ++v1;
      v2 += 1748;
    }
    while ( v1 < *(_DWORD *)(a1 + 28) );
  }
  if ( v1 == *(_DWORD *)(a1 + 28) )
  {
    strcpy(&byte_1C9440, "Out of sequence handles\n");
    sub_13F94E();
    return 0;
  }
  else
  {
    v4 = (_DWORD *)(1748 * v1 + *(_DWORD *)(a1 + 24));
    v4[1] = 2;
    sub_159330(v4);
    sub_13F94E();
    return v4;
  }
}
// 1C9440: using guessed type char byte_1C9440;


//----- (0015A570) --------------------------------------------------------
void sub_15A570(_DWORD *a1)
{
  if ( a1 )
  {
    AilStopSequence_142837(a1);
    a1[1] = 1;
  }
}


//----- (0015A590) --------------------------------------------------------
int sub_15A590(int **a1, int a2, int a3)
{
  int result; // eax
  unsigned int v4; // edi
  unsigned int v5; // esi
  int *v6; // eax
  int v7; // eax
  int *v8; // ebp
  _WORD *v9; // edi
  unsigned int v10; // esi
  unsigned int v11; // edx
  char *v12; // eax
  int *v13; // esi
  int16_t v14; // [esp+0h] [ebp-24h] BYREF
  int v15; // [esp+2h] [ebp-22h]
  _WORD v16[12]; // [esp+Ch] [ebp-18h] BYREF

  if ( !a1 )
    return 0;
  a1[1] = (int *)2;
  result = sub_1586F0(a2, a3);
  if ( !result )
  {
    strcpy(&byte_1C9440, "Invalid XMIDI sequence\n");
    return result;
  }
  v4 = result
     + ((*(_DWORD *)(result + 4) & 0xFF00) << 8)
     + ((uint8_t)*(_DWORD *)(result + 4) << 24)
     + ((*(_DWORD *)(result + 4) & 0xFF0000u) >> 8)
     + ((*(_DWORD *)(result + 4) & 0xFF000000) >> 24)
     + 8;
  a1[2] = 0;
  a1[3] = 0;
  v5 = result + 12;
  for ( a1[4] = 0;
        v5 < v4;
        v5 += ((*(_DWORD *)(v5 + 4) & 0xFF00) << 8)
            + ((uint8_t)*(_DWORD *)(v5 + 4) << 24)
            + ((*(_DWORD *)(v5 + 4) & 0xFF0000u) >> 8)
            + ((*(_DWORD *)(v5 + 4) & 0xFF000000) >> 24)
            + 8 )
  {
    if ( !strncmp(v5, aTimb, 4) )
      a1[2] = (int *)v5;
    if ( !strncmp(v5, &aAtcrbrn[3], 4) )
      a1[3] = (int *)v5;
    if ( !strncmp(v5, &aNotevnt[3], 4) )
      a1[4] = (int *)v5;
  }
  if ( !a1[4] )
  {
    result = 0;
    strcpy(&byte_1C9440, "Invalid XMIDI sequence\n");
    return result;
  }
  a1[6] = 0;
  a1[7] = 0;
  a1[8] = 0;
  a1[9] = 0;
  a1[10] = (int *)1;
  sub_159330(a1);
  v6 = a1[4];
  a1[16] = 0;
  a1[15] = 0;
  a1[17] = (int *)100;
  a1[18] = (int *)100;
  a1[20] = 0;
  a1[19] = 0;
  a1[21] = 0;
  a1[5] = v6 + 2;
  v7 = dword_1C9570;
  a1[13] = (int *)dword_1C9570;
  v8 = a1[2];
  a1[14] = (int *)v7;
  if ( !v8 )
    return 1;
  memmove(&unk_1C9628, v8, 512);
  if ( (*a1)[105] )
  {
    v9 = &unk_1C9628;
    v10 = 0;
    while ( v10 < *(uint16_t *)&byte_1C962D[3] )
    {
      if ( ((int (*)(int *, int, _DWORD))(*a1)[105])(
             *a1,
             (uint16_t)(v9[5] & 0xFF00) >> 8,
             (uint8_t)v9[5]) )
      {
        v11 = v10 + 1;
        v12 = (char *)&unk_1C9628 + 2 * v10 + 2;
        while ( v11 < *(uint16_t *)&byte_1C962D[3] )
        {
          v12 += 2;
          ++v11;
          *((_WORD *)v12 + 3) = *((_WORD *)v12 + 4);
        }
        --*(_WORD *)&byte_1C962D[3];
        if ( byte_1C962D[0] >= 2u )
        {
          byte_1C962D[0] -= 2;
        }
        else
        {
          byte_1C962D[0] -= 2;
          --unk_1C962C;
        }
      }
      else
      {
        ++v9;
        ++v10;
      }
    }
  }
  if ( !*(_WORD *)&byte_1C962D[3] )
    return 1;
  if ( sub_13FD4B() )
  {
    result = -1;
    strcpy(&byte_1C9440, "No timbres loaded\n");
    return result;
  }
  ++(*a1)[5];
  v13 = *a1;
  if ( (*a1)[106] > 0 )
  {
    v16[2] = *((_WORD *)v13 + 212);
    AilCallDriver_13FBC8(*v13, 1282, v16, 0);
    v13[106] = 0;
    v13[107] = 0;
  }
  memmove((*a1)[2] + 256, &unk_1C9628, 512);
  AilCallDriver_13FBC8(**a1, 1283, 0, &v14);
  --(*a1)[5];
  if ( v14 )
    return 1;
  sprintf(&byte_1C9440, "Driver could not install timbre bank %u, patch %u\n", (int16_t)v15 >> 8, (uint8_t)v15);
  return -1;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 13ACDE: using guessed type int strncmp(_DWORD, _DWORD, _DWORD);
// 1C9440: using guessed type char byte_1C9440;
// 1C9570: using guessed type int dword_1C9570;
// 1C962D: using guessed type uint8_t[515];


//----- (0015A940) --------------------------------------------------------
int sub_15A940(_DWORD *a1)
{
  int v1; // eax
  int result; // eax

  if ( a1 )
  {
    if ( a1[1] != 1 )
    {
      AilStopSequence_142837(a1);
      sub_159330(a1);
      v1 = a1[4];
      a1[1] = 4;
      result = v1 + 8;
      a1[5] = result;
    }
  }
  return result;
}


//----- (0015A980) --------------------------------------------------------
void sub_15A980(_DWORD *a1)
{
  _DWORD *v1; // esi
  _DWORD *v2; // ebp
  int v3; // edi

  if ( a1 && a1[1] == 4 )
  {
    v1 = a1;
    a1[1] = 8;
    sub_158FA0(a1);
    v2 = (_DWORD *)*a1;
    do
    {
      v3 = v1[36];
      if ( (int)v1[260] >= 64 )
        sub_1584A0((int)v2, v3 | 0xB0, 64, 0);
      if ( (int)v1[116] >= 64 )
        v2[v3 + 8] = 0;
      if ( (int)v1[132] >= 64 )
        sub_1584A0((int)v2, v3 | 0xB0, 112, 0);
      if ( (int)v1[100] >= 64 )
        AilReleaseChannel_143E9C(v2, v3 + 1);
      ++v1;
    }
    while ( v1 != a1 + 16 );
  }
}
// 15A980: could not find valid save-restore pair for ebx


//----- (0015AA50) --------------------------------------------------------
void sub_15AA50(_DWORD *a1)
{
  _DWORD *v1; // edi
  int v2; // esi
  int v3; // eax
  int v4; // eax
  int i; // esi
  _DWORD *v6; // [esp+0h] [ebp-10h]

  if ( a1 && a1[1] == 8 )
  {
    v1 = a1;
    v2 = 0;
    v6 = (_DWORD *)*a1;
    do
    {
      if ( (int)v1[100] >= 64 )
      {
        v3 = AilLockChannel_143DB7(v6);   /* 15AA92 */
        v4 = v3 - 1;
        if ( v4 == -1 )
          v4 = v2;
        v1[36] = v4;
      }
      ++v2;
      ++v1;
    }
    while ( v2 < 16 );
    for ( i = 0; i < 16; ++i )
      sub_159120((int)a1, i);
    a1[1] = 4;
  }
}


//----- (0015AAE0) --------------------------------------------------------
void sub_15AAE0(_DWORD *a1)
{
  if ( a1 )
  {
    if ( a1[1] != 1 )
    {
      AilStopSequence_142837(a1);
      a1[1] = 2;
    }
  }
}


//----- (0015AB10) --------------------------------------------------------
int sub_15AB10(int a1, int a2)
{
  int result; // eax

  result = a1;
  if ( a1 )
    *(_DWORD *)(a1 + 40) = a2;
  return result;
}


//----- (0015AB20) --------------------------------------------------------
int sub_15AB20(_DWORD *a1, int a2, int a3)
{
  int v3; // esi
  signed int v4; // esi
  int result; // eax

  if ( a1 )
  {
    ++*(_DWORD *)(*a1 + 20);
    a1[18] = a2;
    v3 = a1[18];
    if ( a1[17] != v3 )
    {
      if ( a3 )
      {
        v4 = abs32(a1[17] - v3);
        a1[19] = 0;
        a1[20] = 1000 * a3 / v4;
      }
      else
      {
        a1[17] = v3;
      }
    }
    result = *a1;
    --*(_DWORD *)(*a1 + 20);
  }
  return result;
}


//----- (0015AB90) --------------------------------------------------------
int sub_15AB90(_DWORD *a1, int a2, int a3)
{
  int v3; // ecx
  int result; // eax
  signed int v5; // ecx

  if ( a1 )
  {
    ++*(_DWORD *)(*a1 + 20);
    a1[14] = a2;
    v3 = a1[14];
    if ( a1[13] == v3 )
    {
      result = *a1;
      --*(_DWORD *)(*a1 + 20);
    }
    else
    {
      if ( a3 )
      {
        v5 = abs32(a1[13] - v3);
        a1[15] = 0;
        a1[16] = 1000 * a3 / v5;
      }
      else
      {
        a1[13] = v3;
      }
      sub_159400((int)a1);
      result = *a1;
      --*(_DWORD *)(*a1 + 20);
    }
  }
  return result;
}


//----- (0015AC10) --------------------------------------------------------
int sub_15AC10(int a1)
{
  int result; // eax

  result = a1;
  if ( a1 )
    return *(_DWORD *)(a1 + 4);
  return result;
}


//----- (0015AC20) --------------------------------------------------------
int sub_15AC20(int a1)
{
  if ( a1 )
    return *(_DWORD *)(a1 + 40);
  else
    return -1;
}


//----- (0015AC40) --------------------------------------------------------
int sub_15AC40(int a1)
{
  int result; // eax

  result = a1;
  if ( a1 )
    return *(_DWORD *)(a1 + 68);
  return result;
}


//----- (0015AC50) --------------------------------------------------------
int sub_15AC50(int a1)
{
  int result; // eax

  result = a1;
  if ( a1 )
    return *(_DWORD *)(a1 + 52);
  return result;
}


//----- (0015AC60) --------------------------------------------------------
int sub_15AC60(int *a1, int a2, int a3)
{
  _WORD v4[6]; // [esp+0h] [ebp-Ch] BYREF

  v4[2] = (a2 << 8) | a3;
  return AilCallDriver_13FBC8(*a1, 1284, v4, 0);
}


//----- (0015ACA0) --------------------------------------------------------
int sub_15ACA0(int *a1, int a2, int a3)
{
  int v4; // edi
  int v5; // ebp
  _WORD v6[6]; // [esp+0h] [ebp-24h] BYREF
  int16_t v7; // [esp+Ch] [ebp-18h] BYREF
  int v8; // [esp+Eh] [ebp-16h]

  if ( a1[105] && ((int (*)(int *, int, int))a1[105])(a1, a2, a3) )
    return 1;
  v4 = a1[5];
  v5 = a1[106];
  byte_18A542 = a3;
  byte_18A543 = a2;
  a1[5] = v4 + 1;
  if ( v5 > 0 )
  {
    v6[2] = *((_WORD *)a1 + 212);
    AilCallDriver_13FBC8(*a1, 1282, v6, 0);
    a1[106] = 0;
    a1[107] = 0;
  }
  memmove(a1[2] + 256, aTimb_0, 12);
  AilCallDriver_13FBC8(*a1, 1283, 0, &v7);
  --a1[5];
  if ( !v7 )
    sprintf(&byte_1C9440, "Driver could not install timbre bank %u, patch %u\n", (int16_t)v8 >> 8, (uint8_t)v8);
  return v7;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);
// 18A542: using guessed type char byte_18A542;
// 18A543: using guessed type char byte_18A543;
// 1C9440: using guessed type char byte_1C9440;


//----- (0015ADA0) --------------------------------------------------------
int sub_15ADA0(int *a1, int a2, int a3)
{
  _WORD v4[6]; // [esp+0h] [ebp-Ch] BYREF

  v4[2] = (a2 << 8) | a3;
  v4[3] = 1;
  return AilCallDriver_13FBC8(*a1, 1285, v4, 0);
}


//----- (0015ADE0) --------------------------------------------------------
int sub_15ADE0(int *a1, int a2, int a3)
{
  _WORD v4[6]; // [esp+0h] [ebp-Ch] BYREF

  v4[2] = (a2 << 8) | a3;
  v4[3] = 0;
  return AilCallDriver_13FBC8(*a1, 1285, v4, 0);
}


//----- (0015AE20) --------------------------------------------------------
int sub_15AE20(int a1)
{
  int v1; // ebx
  int v2; // eax
  int v3; // edx

  v1 = 0;
  v2 = 0;
  if ( *(int *)(a1 + 28) > 0 )
  {
    v3 = *(_DWORD *)(a1 + 24);
    do
    {
      if ( *(_DWORD *)(v3 + 4) == 4 )
        ++v1;
      ++v2;
      v3 += 1748;
    }
    while ( v2 < *(_DWORD *)(a1 + 28) );
  }
  return v1;
}


//----- (0015AE50) --------------------------------------------------------
int sub_15AE50(int a1, int a2, unsigned int a3)
{
  if ( a1 )
    return sub_158810(a1 + 208, (a2 - 1) | 0xB0, a3);
  else
    return -1;
}


//----- (0015AE80) --------------------------------------------------------
int sub_15AE80(int a1, int a2)
{
  int v3; // eax
  int v4; // edx

  if ( !a1 )
    return 0;
  v3 = a1;
  v4 = 0;
  do
  {
    if ( a2 - 1 == *(_DWORD *)(v3 + 1300) )
      ++v4;
    v3 += 4;
  }
  while ( v3 != a1 + 64 );
  return v4;
}


//----- (0015AEC0) --------------------------------------------------------
void sub_15AEC0(_DWORD *a1, _DWORD *a2, int *a3)
{
  int v3; // edi
  int v4; // ecx
  int v5; // ebx
  int v6; // esi
  int v7; // eax
  int v8; // ebp

  if ( a1 )
  {
    v3 = dword_1C9574;
    ++*(_DWORD *)(*a1 + 20);
    v4 = 0;
    v5 = a1[22];
    v6 = a1[23];
    v7 = a1[26];
    if ( v3 > 0 )
    {
      do
      {
        v8 = a1[27];
        v7 += a1[25];
        if ( v7 >= v8 )
        {
          ++v5;
          v7 -= v8;
          if ( v5 >= a1[24] )
          {
            ++v6;
            v5 = 0;
          }
        }
        ++v4;
      }
      while ( v4 < dword_1C9574 );
    }
    if ( v6 < 0 )
      v6 = 0;
    if ( a3 )
      *a3 = v6;
    if ( a2 )
      *a2 = v5;
    --*(_DWORD *)(*a1 + 20);
  }
}
// 1C9574: using guessed type int dword_1C9574;


//----- (0015AF30) --------------------------------------------------------
void sub_15AF30(_DWORD *a1, int a2)
{
  int v2; // edx
  int v3; // ebp
  int v4; // ecx
  int v5; // eax
  uint16_t *v6; // edx
  int v7; // edx
  int v8; // eax
  int v9; // ebx
  _DWORD *v10; // eax

  if ( a1 )
  {
    v2 = a1[3];
    if ( v2 )
    {
      v3 = v2 + 10;
      v4 = *(int16_t *)(v2 + 8);
      v5 = 0;
      if ( v4 > 0 )
      {
        v6 = (uint16_t *)(v2 + 10);
        do
        {
          if ( *v6 == a2 )
            break;
          ++v5;
          v6 += 3;
        }
        while ( v5 < v4 );
      }
      if ( v5 != v4 )
      {
        v7 = *(_DWORD *)(6 * v5 + v3 + 2);
        v8 = a1[4] + 8;
        a1[11] = 0;
        v9 = dword_1C9578;
        a1[5] = v7 + v8;
        if ( !v9 )
        {
          v10 = a1;
          do
          {
            ++v10;
            v10[31] = -1;
          }
          while ( v10 != a1 + 4 );
        }
      }
    }
  }
}
// 1C9578: using guessed type int dword_1C9578;


//----- (0015AFC0) --------------------------------------------------------
int sub_15AFC0(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 )
  {
    v3 = *(_DWORD *)(a1 + 28);
    *(_DWORD *)(a1 + 28) = a2;
    return v3;
  }
  return result;
}


//----- (0015AFE0) --------------------------------------------------------
int sub_15AFE0(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 )
  {
    v3 = *(_DWORD *)(a1 + 32);
    *(_DWORD *)(a1 + 32) = a2;
    return v3;
  }
  return result;
}


//----- (0015B000) --------------------------------------------------------
int sub_15B000(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 )
  {
    v3 = *(_DWORD *)(a1 + 36);
    *(_DWORD *)(a1 + 36) = a2;
    return v3;
  }
  return result;
}


//----- (0015B020) --------------------------------------------------------
int sub_15B020(int a1, int a2)
{
  int result; // eax

  result = *(_DWORD *)(a1 + 416);
  *(_DWORD *)(a1 + 416) = a2;
  return result;
}


//----- (0015B040) --------------------------------------------------------
int sub_15B040(int a1, int a2)
{
  int result; // eax

  result = *(_DWORD *)(a1 + 420);
  *(_DWORD *)(a1 + 420) = a2;
  return result;
}


//----- (0015B060) --------------------------------------------------------
int sub_15B060(int a1, int a2, int a3)
{
  int result; // eax

  if ( a1 )
  {
    result = a1 + 4 * a2;
    *(_DWORD *)(result + 1684) = a3;
  }
  return result;
}


//----- (0015B080) --------------------------------------------------------
int sub_15B080(int a1, int a2)
{
  if ( a1 )
    return *(_DWORD *)(a1 + 4 * a2 + 1684);
  else
    return 0;
}


//----- (0015B0A0) --------------------------------------------------------
int sub_15B0A0(int a1, int a2)
{
  int result; // eax

  result = a1;
  if ( a1 )
    *(_DWORD *)(a1 + 24) = a2;
  return result;
}


//----- (0015B0B0) --------------------------------------------------------
int sub_15B0B0(_DWORD *a1)
{
  int v1; // ebp
  int v2; // edi
  _DWORD *v3; // eax
  int v4; // esi
  int v5; // ebx
  int v6; // esi
  _DWORD *v7; // eax
  int result; // eax
  int v9; // edi
  int v10; // esi
  int v11; // ebx
  int v12; // eax
  _DWORD *v13; // eax
  int v14; // esi
  int v15; // [esp+0h] [ebp-18h]
  int v16; // [esp+4h] [ebp-14h]

  v1 = -1;
  v2 = 0x7FFFFFFF;
  v3 = a1 + 8;
  v4 = 8;
  ++a1[5];
  do
  {
    if ( v4 != 9 )
    {
      v5 = v3[8];
      if ( v5 != 1 && v5 != 2 && v2 > v3[88] )
      {
        v2 = v3[88];
        v1 = v4;
      }
    }
    --v4;
    --v3;
  }
  while ( v4 >= 1 );
  if ( v1 == -1 )
  {
    v6 = 8;
    v7 = a1 + 8;
    do
    {
      if ( v6 != 9 && v7[8] != 1 && v2 > v7[88] )
      {
        v2 = v7[88];
        v1 = v6;
      }
      --v6;
      --v7;
    }
    while ( v6 >= 1 );
  }
  if ( v1 == -1 )
  {
    result = 0;
    --a1[5];
  }
  else
  {
    sub_1584A0((int)a1, v1 | 0xB0, 64, 0);
    v9 = a1[6];
    v16 = a1[7];
    if ( v16 )
    {
      v15 = v9 + 128;
      do
      {
        if ( *(_DWORD *)(v9 + 4) != 1 )
        {
          v10 = v9;
          do
          {
            v11 = *(_DWORD *)(v10 + 1300);
            if ( v11 != -1 && v1 == *(_DWORD *)(v9 + 4 * v11 + 144) )
            {
              v12 = *(_DWORD *)(v10 + 1300);
              LOBYTE(v12) = v11 | 0x80;
              sub_158B50(v9, v12, *(_DWORD *)(v10 + 1428), 0, 0);
              *(_DWORD *)(v10 + 1300) = -1;
            }
            v10 += 4;
          }
          while ( v10 != v15 );
        }
        v9 += 1748;
        --v16;
        v15 += 1748;
      }
      while ( v16 );
    }
    v13 = &a1[v1];
    v13[24] = 0;
    v14 = v13[8];
    v13[8] = 1;
    v13[72] = v14;
    v13[40] = v13[56];
    result = v1 + 1;
    --a1[5];
  }
  return result;
}
// 158B50: using guessed type _DWORD sub_158B50(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD);


//----- (0015B250) --------------------------------------------------------
_DWORD *sub_15B250(_DWORD *a1, int a2)
{
  _DWORD *result; // eax
  int v3; // edi
  int v4; // esi
  int v5; // ecx
  int v6; // esi
  int v7; // [esp+0h] [ebp-18h]
  int v8; // [esp+4h] [ebp-14h]
  int v9; // [esp+8h] [ebp-10h]

  v9 = a2 - 1;
  result = &a1[a2 - 1];
  if ( result[8] == 1 )
  {
    ++a1[5];
    result[8] = result[72];
    result[56] = result[40];
    sub_1584A0((int)a1, v9 | 0xB0, 64, 0);
    v3 = a1[6];
    v8 = a1[7];
    if ( v8 )
    {
      v7 = v3 + 128;
      do
      {
        if ( *(_DWORD *)(v3 + 4) != 1 )
        {
          v4 = v3;
          do
          {
            v5 = *(_DWORD *)(v4 + 1300);
            if ( v5 != -1 && v9 == *(_DWORD *)(v3 + 4 * v5 + 144) )
            {
              sub_158B50(v3, v5 | 0x80, *(_DWORD *)(v4 + 1428), 0, 0);
              *(_DWORD *)(v4 + 1300) = -1;
            }
            v4 += 4;
          }
          while ( v4 != v7 );
        }
        v3 += 1748;
        --v8;
        v7 += 1748;
      }
      while ( v8 );
    }
    v6 = a1[v9 + 40];
    if ( v6 )
    {
      if ( *(_DWORD *)(v6 + 4) != 1 )
        sub_159120(v6, v9);
    }
    result = a1;
    --a1[5];
  }
  return result;
}


//----- (0015B380) --------------------------------------------------------
_DWORD *sub_15B380(_DWORD *a1, int a2, int a3)
{
  _DWORD *result; // eax
  int v4; // edx

  result = a1;
  if ( a1 )
  {
    a1[a2 + 35] = a3 - 1;
    v4 = *a1 + 4 * a3;
    if ( *(_DWORD *)(v4 + 28) == 1 && a1 != *(_DWORD **)(v4 + 92) )
      *(_DWORD *)(v4 + 92) = a1;
  }
  return result;
}


//----- (0015B3C0) --------------------------------------------------------
int sub_15B3C0(int a1, int a2)
{
  if ( a1 )
    return *(_DWORD *)(a1 + 4 * a2 + 140) + 1;
  else
    return 0;
}


//----- (0015B3E0) --------------------------------------------------------
void sub_15B3E0(int a1, int a2, int a3, unsigned int a4, int a5)
{
  _WORD v5[12]; // [esp+0h] [ebp-18h] BYREF

  ++*(_DWORD *)(a1 + 20);
  if ( a2 )
  {
    sub_158B50(a2, a3, a4, a5, 0);
  }
  else if ( !*(_DWORD *)(a1 + 416)
         || !VCALL(a1 + 416, int (*)(int, _DWORD, int, unsigned int, int))(a1, 0, a3, a4, a5) )
  {
    sub_1584A0(a1, a3, a4, a5);
  }
  if ( *(int *)(a1 + 424) > 0 )
  {
    v5[2] = *(_WORD *)(a1 + 424);
    AilCallDriver_13FBC8(*(_DWORD *)a1, 1282, v5, 0);
    *(_DWORD *)(a1 + 424) = 0;
    *(_DWORD *)(a1 + 428) = 0;
  }
  --*(_DWORD *)(a1 + 20);
}


//----- (0015B490) --------------------------------------------------------
int sub_15B490(_DWORD *a1, int a2)
{
  int v2; // eax
  unsigned int v3; // ebp
  int v4; // ebx
  int result; // eax
  int v6; // [esp+0h] [ebp-14h] BYREF
  int v7; // [esp+4h] [ebp-10h]

  ++a1[5];
  v6 = a2 + 1;
  v2 = sub_158680(&v6);
  v7 = a2;
  v3 = v2 + v6 - a2;
  sub_158450((int)a1);
  if ( v3 <= 0x200 )
    v4 = v3;
  else
    v4 = 512;
  memmove(a1[2] + 256, v7, v4);
  ++a1[106];
  result = sub_158450((int)a1);
  --a1[5];
  return result;
}
// 1399FF: using guessed type int memmove(_DWORD, _DWORD, _DWORD);


//----- (0015B520) --------------------------------------------------------
bool sub_15B520()
{
  bool result; // eax

  if ( dword_18A534 )
  {
    sub_1542DF((unsigned int)sub_1582F0, (unsigned int)sub_15B520);
    sub_1543D5((unsigned int)aSample, 128);
    sub_1543D5((unsigned int)&dword_18A530, 4);
    sub_1543D5((unsigned int)&dword_1C9604, 4);
    sub_1543D5((unsigned int)&dword_1C9608, 4);
    sub_1543D5((unsigned int)&dword_1C960C, 4);
    sub_1543D5((unsigned int)&dword_1C961C, 4);
    sub_1543D5((unsigned int)&dword_1C9610, 4);
    sub_1543D5((unsigned int)&dword_1C9614, 4);
    sub_1543D5((unsigned int)&dword_1C9600, 4);
    sub_1543D5((unsigned int)&dword_1C9618, 4);
    sub_1543D5((unsigned int)&dword_1C9624, 4);
    sub_1543D5((unsigned int)&dword_1C9620, 4);
    result = sub_1543D5((unsigned int)&dword_1C95FC, 4);
    dword_18A534 = 0;
  }
  return result;
}
// 1582F0: using guessed type int sub_1582F0();
// 18A530: using guessed type int dword_18A530;
// 18A534: using guessed type int dword_18A534;
// 1C95FC: using guessed type int dword_1C95FC;
// 1C9600: using guessed type int dword_1C9600;
// 1C9604: using guessed type int dword_1C9604;
// 1C9608: using guessed type int dword_1C9608;
// 1C960C: using guessed type int dword_1C960C;
// 1C9610: using guessed type int dword_1C9610;
// 1C9614: using guessed type int dword_1C9614;
// 1C9618: using guessed type int dword_1C9618;
// 1C961C: using guessed type int dword_1C961C;
// 1C9620: using guessed type int dword_1C9620;
// 1C9624: using guessed type int dword_1C9624;


//----- (0015B814) --------------------------------------------------------
bool sub_15B814()
{
  bool result; // eax

  if ( !dword_18A544 )
  {
    result = sub_15421D((unsigned int)sub_15B814, (unsigned int)sub_15C179);
    dword_18A544 = 1;
  }
  return result;
}
// 18A544: using guessed type int dword_18A544;


//----- (0015B840) --------------------------------------------------------
_DWORD *sub_15B840(int a1, int a2, unsigned int a3, unsigned int a4)
{
  unsigned int v4; // esi
  int v5; // ecx
  _DWORD *result; // eax

  v4 = a2 & 0xF0;
  v5 = a2 & 0xF;
  result = (_DWORD *)(a1 + 4 * v5);
  if ( v4 < 0xC0 )
  {
    if ( v4 == 176 )
    {
      if ( a3 < 0x5B )
      {
        if ( a3 < 7 )
        {
          if ( a3 )
          {
            if ( a3 <= 1 )
            {
              result = (_DWORD *)a4;
              *(_DWORD *)(a1 + 4 * v5 + 576) = a4;
            }
            else if ( a3 == 6 )
            {
              result = (_DWORD *)a4;
              *(_DWORD *)(a1 + 4 * v5 + 1024) = a4;
            }
          }
        }
        else if ( a3 <= 7 )
        {
          result = (_DWORD *)a4;
          *(_DWORD *)(a1 + 4 * v5 + 640) = a4;
        }
        else if ( a3 < 0xB )
        {
          if ( a3 == 10 )
          {
            result = (_DWORD *)a4;
            *(_DWORD *)(a1 + 4 * v5 + 704) = a4;
          }
        }
        else if ( a3 <= 0xB )
        {
          result = (_DWORD *)a4;
          *(_DWORD *)(a1 + 4 * v5 + 768) = a4;
        }
        else if ( a3 == 64 )
        {
          result[208] = a4;
        }
      }
      else if ( a3 <= 0x5B )
      {
        result[224] = a4;
      }
      else if ( a3 < 0x70 )
      {
        if ( a3 < 0x6E )
        {
          if ( a3 == 93 )
            result[240] = a4;
        }
        else if ( a3 <= 0x6E )
        {
          result[48] = a4;
        }
        else
        {
          result[64] = a4;
        }
      }
      else if ( a3 <= 0x70 )
      {
        result[80] = a4;
      }
      else if ( a3 < 0x73 )
      {
        if ( a3 == 114 )
          result[96] = a4;
      }
      else if ( a3 <= 0x73 )
      {
        result[112] = a4;
      }
      else if ( a3 == 119 )
      {
        result[128] = a4;
      }
    }
  }
  else if ( v4 <= 0xC0 )
  {
    *result = (uint8_t)a3;
  }
  else if ( v4 == 224 )
  {
    result[16] = (uint8_t)a3;
    result[32] = a4;
  }
  return result;
}


//----- (0015B9F5) --------------------------------------------------------
_DWORD *sub_15B9F5(_DWORD *result, int a2, int a3)
{
  int i; // edx

  for ( i = 0; i < 512 && *result != -1; ++i )
  {
    if ( a2 == *result && a3 == result[1] )
      return result;
    result += 8;
  }
  return 0;
}


//----- (0015BA1E) --------------------------------------------------------
void sub_15BA1E(int a1, int a2)
{
  int *v2; // esi
  _DWORD *v3; // edi

  v2 = (int *)(a1 + 4 * a2);
  v3 = (_DWORD *)(a1 + 4 * v2[310]);
  AilSetSampleVolume_14129D(v2[293], v3[197] * v3[165] / 127 * v2[374] / 127);
  AilSetSamplePan_141313(v2[293], v3[181]);
}


//----- (0015BA8A) --------------------------------------------------------
void sub_15BA8A(int a1, int a2)
{
  int v4; // ebx
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // edx
  int v9; // ecx
  int v10; // eax
  int v11; // ebp
  int v12; // eax
  int v13; // edx
  int64_t v14; // rtt
  int v15; // [esp+0h] [ebp-24h]
  int v16; // [esp+8h] [ebp-1Ch]
  int v17; // [esp+Ch] [ebp-18h]

  v17 = *(_DWORD *)(a1 + 4 * a2 + 1240);
  v15 = *(_DWORD *)(a1 + 4 * a2 + 1368);
  v4 = *(_DWORD *)(a1 + 4 * a2 + 1432);
  v16 = *(_DWORD *)(a1 + 4 * a2 + 1304);
  v5 = (*(_DWORD *)(a1 + 4 * v17 + 148) << 7) | *(_DWORD *)(a1 + 4 * v17 + 84);
  if ( v5 <= 0x2000 )
  {
    if ( v5 >= 0x2000 )
    {
      v7 = 0;
      v6 = 0;
    }
    else
    {
      v7 = 0x2000 - v5;
      v6 = -1;
    }
  }
  else
  {
    v6 = 1;
    v7 = v5 - 0x1FFF;
  }
  v8 = v16 + *(_DWORD *)(a1 + 4 * v17 + 1044) * v6;
  if ( v8 < 0 )
    v8 = 0;
  if ( v8 > 127 )
    v8 = 127;
  v9 = dword_15B614[v16];
  v10 = v7 * (dword_15B614[v8] - v9);
  v11 = v9 + ((v10 - (__CFSHL__(v10 >> 31, 13) + (v10 >> 31 << 13))) >> 13);
  if ( v17 == 9 )
  {
    v13 = v11 * v4;
    v12 = v11 * v4;
  }
  else
  {
    v12 = v11 * (v9 * v4 / dword_15B614[v15]);
    v13 = v12;
  }
  LODWORD(v14) = v12;
  HIDWORD(v14) = v13 >> 31;
  AilSetSamplePlaybackRate_141227(*(_DWORD *)(a1 + 4 * a2 + 1172), v14 / v9);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x15BA84 je epilog funkce */
}
// 15B614: using guessed type int dword_15B614[];


//----- (0015BB94) --------------------------------------------------------
bool sub_15BB94(int a1, int a2, int a3)
{
  return sub_15B9F5(*(_DWORD **)(*(_DWORD *)(a1 + 432) + 8), a2, a3) != 0;
}


//----- (0015BBB9) --------------------------------------------------------
int sub_15BBB9(int a1, int a2, int a3, unsigned int a4, int a5)
{
  int v5; // edi
  unsigned int v6; // esi
  int v7; // ebp
  int k; // esi
  int v9; // eax
  int v10; // eax
  int j; // esi
  int v12; // eax
  int v13; // eax
  int m; // esi
  int v15; // ebp
  int v16; // eax
  int i; // esi
  int v18; // eax
  int v19; // eax
  int ii; // esi
  int v21; // eax
  unsigned int v22; // edx
  int jj; // eax
  int v24; // ebp
  int v25; // eax
  int n; // esi
  int *v28; // ebp
  int v29; // eax
  int v30; // [esp+0h] [ebp-14h]
  int v31; // [esp+4h] [ebp-10h]

  v5 = *(_DWORD *)(a1 + 432);
  v6 = a3 & 0xF0;
  v31 = a3 & 0xF;
  if ( v6 == 176 || v6 == 192 || v6 == 224 )
    sub_15B840(v5 + 20, a3, a4, a5);
  if ( v6 == 144 && !a5 )
    v6 = 128;
  v7 = v5 + 4 * v31;
  if ( v6 >= 0xB0 )
  {
    if ( v6 > 0xB0 )
    {
      if ( v6 >= 0xC0 )
      {
        if ( v6 <= 0xC0 )
        {
          *(_DWORD *)(v7 + 1108) = sub_15B9F5(*(_DWORD **)(v5 + 8), *(_DWORD *)(v7 + 404), a4);
        }
        else if ( v6 == 224 )
        {
          for ( i = 0; i < *(_DWORD *)(v5 + 1236); ++i )
          {
            v18 = v5 + 4 * i;
            if ( *(_DWORD *)(v18 + 1240) == v31 )
            {
              v10 = AilSampleStatus_1413FF(*(_DWORD *)(v18 + 1172));   /* 15BCD4 */
              if ( v19 == 4 )
                sub_15BA8A(v5, i);
            }
          }
        }
      }
      return 0;
    }
    if ( a4 < 7 )
    {
      if ( a4 == 6 )
      {
        for ( j = 0; j < *(_DWORD *)(v5 + 1236); ++j )
        {
          v12 = v5 + 4 * j;
          if ( *(_DWORD *)(v12 + 1240) == v31 )
          {
            v13 = AilSampleStatus_1413FF(*(_DWORD *)(v12 + 1172));   /* 15BD16 */
            if ( v13 == 4 )
              sub_15BA8A(v5, j);
          }
        }
      }
      return 0;
    }
    if ( a4 <= 7 )
    {
LABEL_26:
      for ( k = 0; k < *(_DWORD *)(v5 + 1236); ++k )
      {
        v9 = v5 + 4 * k;
        if ( *(_DWORD *)(v9 + 1240) == v31 )
        {
          v16 = AilSampleStatus_1413FF(*(_DWORD *)(v9 + 1172));   /* 15BD58 */
          if ( v10 == 4 )
            sub_15BA1E(v5, k);
        }
      }
      return 0;
    }
    if ( a4 >= 0xA )
    {
      if ( a4 > 0xB )
      {
        if ( a4 == 123 )
        {
          for ( m = 0; m < *(_DWORD *)(v5 + 1236); ++m )
          {
            v15 = v5 + 4 * m;
            if ( *(_DWORD *)(v15 + 1240) == v31 )
            {
              v19 = AilSampleStatus_1413FF(*(_DWORD *)(v15 + 1172));   /* 15BDBD */
              if ( v16 == 4 )
                AilEndSample_1411BA(*(_DWORD *)(v15 + 1172));
            }
          }
        }
        return 0;
      }
      goto LABEL_26;
    }
    return 0;
  }
  if ( v6 < 0x80 )
    return 0;
  if ( v6 <= 0x80 )
  {
    if ( v31 != 9 )
    {
      for ( n = 0; n < *(_DWORD *)(v5 + 1236); ++n )
      {
        v28 = (int *)(v5 + 4 * n);
        if ( v28[310] == v31 && v28[326] == a4 )
        {
          v21 = AilSampleStatus_1413FF(v28[293]);   /* 15BE1F */
          if ( v29 == 4 )
          {
            AilEndSample_1411BA(v28[293]);
            return 1;
          }
        }
      }
    }
    return 0;
  }
  if ( v6 != 144 )
    return 0;
  if ( v31 == 9 )
    *(_DWORD *)(v7 + 1108) = sub_15B9F5(*(_DWORD **)(v5 + 8), 127, a4);
  if ( !*(_DWORD *)(v5 + 4 * v31 + 1108) )
    return 0;
  for ( ii = 0; ii < *(_DWORD *)(v5 + 1236); ++ii )
  {
    v29 = AilSampleStatus_1413FF(*(_DWORD *)(v5 + 4 * ii + 1172));   /* 15BF8B */
    if ( v21 == 2 )
      break;
  }
  if ( ii == *(_DWORD *)(v5 + 1236) )
  {
    v22 = -1;
    for ( jj = 0; jj < *(_DWORD *)(v5 + 1236); ++jj )
    {
      v24 = v5 + 4 * jj;
      if ( v22 >= *(_DWORD *)(v24 + 1560) )
      {
        v22 = *(_DWORD *)(v24 + 1560);
        ii = jj;
      }
    }
    AilEndSample_1411BA(*(_DWORD *)(v5 + 4 * ii + 1172));
  }
  *(_DWORD *)(v5 + 4 * ii + 1240) = v31;
  *(_DWORD *)(v5 + 4 * ii + 1304) = a4;
  v30 = v5 + 4 * v31;
  *(_DWORD *)(v5 + 4 * ii + 1368) = *(_DWORD *)(*(_DWORD *)(v30 + 1108) + 8);
  *(_DWORD *)(v5 + 4 * ii + 1432) = *(_DWORD *)(*(_DWORD *)(v30 + 1108) + 28);
  *(_DWORD *)(v5 + 4 * ii + 1496) = a5;
  v25 = *(_DWORD *)(v5 + 1624);
  *(_DWORD *)(v5 + 1624) = v25 + 1;
  *(_DWORD *)(v5 + 4 * ii + 1560) = v25;
  AilInitSample_140DFC(*(int **)(v5 + 4 * ii + 1172));
  AilSetSampleType_140FF1(
    *(_DWORD *)(v5 + 4 * ii + 1172),
    *(_DWORD *)(*(_DWORD *)(v30 + 1108) + 20),
    *(_DWORD *)(*(_DWORD *)(v30 + 1108) + 24));
  AilSetSampleAddress_140F6F(
    *(_DWORD **)(v5 + 4 * ii + 1172),
    *(_DWORD *)(*(_DWORD *)(v30 + 1108) + 12) + *(_DWORD *)(v5 + 8),
    *(_DWORD *)(*(_DWORD *)(v30 + 1108) + 16));
  sub_15BA8A(v5, ii);
  sub_15BA1E(v5, ii);
  AilStartSample_141073(*(_DWORD **)(v5 + 4 * ii + 1172));
  return 1;
}


//----- (0015BFAD) --------------------------------------------------------
int *sub_15BFAD(int a1, int a2, int a3, int a4)
{
  int *result; // eax
  int *v5; // ebp
  int *v6; // esi
  int v7; // eax
  int v8; // eax
  int i; // ecx
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int j; // ecx
  int k; // ecx

  sub_15B814();
  result = (int *)sub_1540A6(1628);
  v5 = result;
  v6 = result;
  if ( result )
  {
    result[1] = a1;
    *result = a2;
    result[2] = a3;
    v7 = AilRegisterEventCallback_1439F8(a2, (int)sub_15BBB9);   /* 15C00C */
    v5[3] = v7;
    v8 = AilRegisterTimbreCallback_143AE5(a2, (int)sub_15BB94);   /* 15C021 */
    v5[4] = v8;
    *(_DWORD *)(a2 + 432) = v5;
    for ( i = 0; i < 16; ++i )
    {
      v6[i + 5] = 0;
      v6[i + 21] = 0;
      v6[i + 37] = 64;
      v6[i + 101] = 0;
      v6[i + 165] = 127;
      v6[i + 181] = 64;
      v6[i + 197] = 127;
      v6[i + 261] = dword_1C957C;
    }
    for ( v6[309] = 0; ; v6[309] = v11 + 1 )
    {
      v12 = a4 <= 16 ? a4 : 16;
      if ( v12 <= v6[309] )
        break;
      v10 = AilAllocateSampleHandle_140BB1(v6[1]);   /* 15C0A3 mov ecx, eax */
      v6[v6[309] + 293] = v10;
      v11 = v6[309];
      if ( !v6[v11 + 293] )
        break;
    }
    for ( j = 0; j < 16; ++j )
      v6[j + 277] = 0;
    for ( k = 0; k < v6[309]; ++k )
      v6[k + 310] = -1;
    v6[406] = 0;
    return v6;
  }
  else
  {
    strcpy(&byte_1C9440, "Insufficient memory for HWAVE descriptor\n");
  }
  return result;
}
// 1C9440: using guessed type char byte_1C9440;
// 1C957C: using guessed type int dword_1C957C;


//----- (0015C125) --------------------------------------------------------
void sub_15C125(int *a1)
{
  int i; // esi

  for ( i = 0; i < a1[309]; ++i )
    AilReleaseSampleHandle_140D8F(a1[i + 293]);
  AilRegisterEventCallback_1439F8(*a1, a1[3]);
  AilRegisterTimbreCallback_143AE5(*a1, a1[4]);
  sub_1540EC((unsigned int)a1, 1628);
  return;   /* wave 184: 15BFA6 is the epilogue */
}


//----- (0015C179) --------------------------------------------------------
bool sub_15C179()
{
  bool result; // eax

  if ( dword_18A544 )
  {
    result = sub_1542DF((unsigned int)sub_15B814, (unsigned int)sub_15C179);
    dword_18A544 = 0;
  }
  return result;
}
// 15B814: using guessed type int sub_15B814();
// 18A544: using guessed type int dword_18A544;


//----- (0015C24E) --------------------------------------------------------
int sub_15C24E(int a1, int a2)
{
  return *(_DWORD *)a2;
}


//----- (0015C730) --------------------------------------------------------
char sub_15C730()
{
  char result; // al

  if ( !dword_18A5B0 )
  {
    dword_1C9830 = (int)nullsub_21;
    /* asm: int     2Fh; - Multiplex - MS WINDOWS - GET DEVICE API ENTRY POINT - DOS/BIOS level, not needed in the port (wave 184) */;
    *(_WORD *)byte_1C9836 = 0;
    *(_WORD *)&byte_1C9836[2] = 0;
    *(_WORD *)&byte_1C9836[4] = 0;
    if ( *(_DWORD *)byte_1C9836 )
    {
      result = 1;
      dword_18A5AC = (int (*)(_DWORD))sub_15C7F0;
      dword_18A5B0 = 1;
    }
    else
    {
      dword_18A5AC = (int (*)(_DWORD))&off_15C810;
      dword_18A5B0 = -(int)PortDos_BiosTick(); // vlna 15: drive MEMORY[0x46C]
      hr_outbyte(0x43u, 0x34u);
      hr_outbyte(0x40u, 0);
      result = 0;
      hr_outbyte(0x40u, 0);
    }
  }
  return result;
}
// 15C7E0: using guessed type int nullsub_21();
// 15C7F0: using guessed type int sub_15C7F0();
// 15C810: using guessed type _UNKNOWN *off_15C810;
// 18A5AC: using guessed type int (*dword_18A5AC)(_DWORD);
// 18A5B0: using guessed type int dword_18A5B0;
// 1C9830: using guessed type int dword_1C9830;


//----- (0015C850) --------------------------------------------------------
// PORT (wave 24): another empty "inline asm" stub around a missed
// inline `int 21h` (DOS AH=3Dh, OPEN DISK FILE WITH HANDLE) - it never
// actually opened anything, just returned a bit-manipulated garbage "handle"
// built from its own arguments. Callers (sub_14BC40, the Smacker-style intro
// cinematic loader) then read from that fake handle via sub_15C8A9 (wave
// 23c fix), which correctly called PortFile_Read but always got 0 bytes
// back since the "handle" was never registered with Port::File - hence the
// SMK2 magic check always failing and the end-of-intro hang persisting even
// after the sub_15C8A9 fix. Reconstructed from Debug/diss/Orion2.exe.asm
// (sub_15C850 @ 0x15C850): real params are a2=filename (DS:DX), a4=access
// mode (AL: 0=read,1=write,2=read&write); a1/a3 are DOS DS-segment/decompiler
// artifact junk, same pattern as sub_15C8A9. Returns -1 on failure (matches
// the original's carry-flag -> 0xFFFF convention that callers check for).
int sub_15C850( int a1, int a2, int a3, int a4)
{
  (void)a1;
  (void)a3;
  const char* mode = (a4 == 1) ? "wb" : (a4 == 2) ? "r+b" : "rb";
  int handle = PortFile_Open((const char*)(intptr_t)a2, mode);
  return handle ? handle : -1;
}


//----- (0015C8A9) --------------------------------------------------------
// PORT (wave 23c): the decompiler could not follow the inline `int 21h`
// (DOS AH=3Fh, READ FROM FILE WITH HANDLE) and left an empty stub that
// never actually read anything - every caller of sub_14CD50/sub_14BC40 (the
// Smacker-style intro cinematic loader) silently got zero bytes back, so the
// "SMK2" header magic check always failed and the intro animation spun
// forever waiting on a resource that was never loaded (the end-of-intro
// hang). Reconstructed from Debug/diss/Orion2.exe.asm (sub_15C8A9 @
// 0x15C8A9): real params are a2=file handle, a3=dest buffer, a5=byte count,
// a6=output actual-bytes-read; a1/a4 are the DOS DS segment / a decompiler
// artifact duplicate and carry no information in a flat address space.
// Chunked into <=0xF000-byte reads to mirror the original's 64KB-per-INT21h
// -call limit (not load-bearing anymore, but keeps behavior identical); a
// short read (or EOF/error) stops early exactly like the original's
// "eax < ecx -> break" check.
int sub_15C8A9( unsigned int a1, int a2, int a3, int a4, unsigned int a5, _DWORD *a6)
{
  unsigned char *dst = (unsigned char *)a3;
  unsigned int total = 0;
  (void)a1;
  (void)a4;
  while ( total < a5 )
  {
    unsigned int chunk = a5 - total;
    if ( chunk > 0xFFFF )
      chunk = 0xF000;
    size_t got = PortFile_Read(dst + total, 1, chunk, a2);
    if ( !got )
      break;
    total += (unsigned int)got;
    if ( got < chunk )
      break;
  }
  *a6 = total;
  return (int)total;
}


//----- (0015C941) --------------------------------------------------------
uint64_t sub_15C941(int a1, unsigned int a2)
{
  /* 15C956: int 21h AX=4200h (lseek from start), returns DX:AX = new position (wave 184) */
  if ( PortFile_Seek(a1, (long)a2, SEEK_SET) )
    return (uint64_t)(uint32_t)-1;
  return (uint32_t)PortFile_Tell(a1);
}


//----- (0015C965) --------------------------------------------------------
uint64_t sub_15C965(int a1, unsigned int a2)
{
  /* 15C965: mov ax, 4201h; jmp loc_15C945 - lseek from the current position (wave 184) */
  if ( PortFile_Seek(a1, (long)(int)a2, SEEK_CUR) )
    return (uint64_t)(uint32_t)-1;
  return (uint32_t)PortFile_Tell(a1);
}


//----- (0015C971) --------------------------------------------------------
int64_t sub_15C971()
{
  int64_t result = 0; // rax - wave 184: DOS leaves AX = 3E00h after a good close

  BYTE1(result) = 62;
  /* asm: int     21h; DOS - 2+ - CLOSE A FILE WITH HANDLE - DOS/BIOS level, not needed in the port (wave 184) */;
  return result;
}


//----- (0015CA26) --------------------------------------------------------
int sub_15CA26(int result, int a2, int a3, int *a4)
{
  int v4; // edx
  uint16_t v5[4]; // [esp+0h] [ebp-2Ch] BYREF
  int v6; // [esp+8h] [ebp-24h]
  int v7; // [esp+Ch] [ebp-20h]
  int *v8; // [esp+10h] [ebp-1Ch]
  int v9; // [esp+14h] [ebp-18h]
  int v10; // [esp+18h] [ebp-14h]
  int v11; // [esp+1Ch] [ebp-10h]
  int v12; // [esp+20h] [ebp-Ch]
  int v13; // [esp+24h] [ebp-8h]
  int v14; // [esp+28h] [ebp-4h]

  v6 = result;
  v9 = a2;
  v7 = a3;
  v8 = a4;
  if ( a2 )
  {
    v14 = sub_1622EE(v7);
    v13 = 0;
    v11 = 0;
    sub_15D2E5();
    sub_15D68B();
    while ( 1 )
    {
      if ( v13 == v9 )
      {
        v10 = 257;
      }
      else
      {
        v10 = *(uint8_t *)(v13 + v6);
        ++v13;
      }
      v12 = sub_15D4E1(v10, v11, v5);
      sub_15CD9C(v14, v5);
      if ( v12 )
      {
        sub_15D4E1(v10, 256, v5);
        sub_15CD9C(v14, v5);
      }
      if ( v10 == 257 )
        break;
      sub_15D3E7(v10, v11);
      v11 = v10;
    }
    sub_15CF06(v14);
    v4 = sub_1623C4(v14);
    *v8 = v4;
    return sub_15D399();
  }
  return result;
}


//----- (0015CB10) --------------------------------------------------------
int sub_15CB10(int result, int a2, int a3, _DWORD *a4)
{
  uint16_t v4[4]; // [esp+0h] [ebp-30h] BYREF
  int v5; // [esp+8h] [ebp-28h]
  int v6; // [esp+Ch] [ebp-24h]
  _DWORD *v7; // [esp+10h] [ebp-20h]
  int v8; // [esp+14h] [ebp-1Ch]
  int v9; // [esp+18h] [ebp-18h]
  int v10; // [esp+1Ch] [ebp-14h]
  int v11; // [esp+20h] [ebp-10h]
  int v12; // [esp+24h] [ebp-Ch]
  int v13; // [esp+28h] [ebp-8h]
  int v14; // [esp+2Ch] [ebp-4h]

  v5 = result;
  v8 = a2;
  v6 = a3;
  v7 = a4;
  if ( a2 )
  {
    v13 = sub_162359(v5);
    v14 = 0;
    v11 = 0;
    sub_15D2E5();
    sub_15CD2E(v13);
    while ( 1 )
    {
      v12 = v11;
      do
      {
        sub_15D5B2(v11, (int)v4);
        v9 = (int16_t)sub_15D8AB((int)v4);
        v10 = sub_15D5F1(v9, v11, v4);
        sub_15CBEE(v13, v4);
        v11 = v10;
      }
      while ( v10 == 256 );
      if ( v10 == 257 )
        break;
      *(_BYTE *)(v14 + v6) = v10;
      ++v14;
      sub_15D3E7(v10, v12);
      v11 = v10;
    }
    sub_16242D(v13);
    *v7 = v14;
    return sub_15D399();
  }
  return result;
}


//----- (0015CBEE) --------------------------------------------------------
int sub_15CBEE(int a1, uint16_t *a2)
{
  int result; // eax
  int v4; // [esp+8h] [ebp-4h]

  v4 = (uint16_t)word_1C9C48 - (uint16_t)word_1C9C4A + 1;
  word_1C9C48 = word_1C9C4A + v4 * a2[1] / a2[2] - 1;
  word_1C9C4A += v4 * *a2 / a2[2];
  while ( 1 )
  {
    if ( (word_1C9C48 & 0x8000) == (word_1C9C4A & 0x8000) )
      goto LABEL_7;
    result = word_1C9C4A & 0x4000;
    if ( result != 0x4000 )
      return result;
    result = word_1C9C48 & 0x4000;
    if ( (word_1C9C48 & 0x4000) != 0 )
      return result;
    byte_1C9C4D ^= 0x40u;
    HIBYTE(word_1C9C4A) &= 0x3Fu;
    HIBYTE(word_1C9C48) |= 0x40u;
LABEL_7:
    word_1C9C4A *= 2;
    word_1C9C48 *= 2;
    LOBYTE(word_1C9C48) = word_1C9C48 | 1;
    unk_1C9C4C *= 2;
    unk_1C9C4C += sub_16267C(a1);
  }
}
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;
// 1C9C4D: using guessed type char byte_1C9C4D;


//----- (0015CD2E) --------------------------------------------------------
int sub_15CD2E(int result)
{
  int v1; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  v1 = result;
  unk_1C9C4C = 0;
  for ( i = 0; i < 16; ++i )
  {
    unk_1C9C4C *= 2;
    unk_1C9C4C += sub_16267C(v1);
    result = i;
  }
  word_1C9C4A = 0;
  word_1C9C48 = -1;
  return result;
}
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015CD9C) --------------------------------------------------------
int sub_15CD9C(int a1, uint16_t *a2)
{
  int result; // eax
  int v4; // [esp+8h] [ebp-4h]

  v4 = (uint16_t)word_1C9C48 - (uint16_t)word_1C9C4A + 1;
  word_1C9C48 = word_1C9C4A + v4 * a2[1] / a2[2] - 1;
  word_1C9C4A += v4 * *a2 / a2[2];
  while ( (word_1C9C48 & 0x8000) == (word_1C9C4A & 0x8000) )
  {
    sub_162459(a1, word_1C9C48 & 0x8000);
    while ( dword_1C9840 > 0 )
    {
      sub_162459(a1, ~word_1C9C48 & 0x8000);
      --dword_1C9840;
    }
LABEL_11:
    word_1C9C4A *= 2;
    word_1C9C48 *= 2;
    LOBYTE(word_1C9C48) = word_1C9C48 | 1;
  }
  result = word_1C9C4A & 0x4000;
  if ( (word_1C9C4A & 0x4000) != 0 )
  {
    result = word_1C9C48 & 0x4000;
    if ( (word_1C9C48 & 0x4000) == 0 )
    {
      ++dword_1C9840;
      HIBYTE(word_1C9C4A) &= 0x3Fu;
      HIBYTE(word_1C9C48) |= 0x40u;
      goto LABEL_11;
    }
  }
  return result;
}
// 1C9840: using guessed type int dword_1C9840;
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015CF06) --------------------------------------------------------
int sub_15CF06(int a1)
{
  int v1; // eax

  sub_162459(a1, word_1C9C4A & 0x4000);
  ++dword_1C9840;
  while ( 1 )
  {
    v1 = dword_1C9840--;
    if ( v1 <= 0 )
      break;
    sub_162459(a1, ~word_1C9C4A & 0x4000);
  }
  return sub_162559(a1, 0, 16);
}
// 1C9840: using guessed type int dword_1C9840;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015D2E5) --------------------------------------------------------
void sub_15D2E5()
{
  int i; // [esp+0h] [ebp-8h]
  int j; // [esp+4h] [ebp-4h]

  for ( i = 0; i < 257; ++i )
  {
    dword_1C9844[i] = calloc(1, 259);
    if ( !dword_1C9844[i] )
      FatalError_163233((int)aFailureAllocat, i);
    sub_15D3E7(256, i);
  }
  for ( j = 0; j <= 258; ++j )
    *(_DWORD *)(dword_1C9C44 + 4 * j) = j;
}
// 16321B: using guessed type int calloc(_DWORD);
// 1C9844: using guessed type int dword_1C9844[256];
// 1C9C44: using guessed type int dword_1C9C44;


//----- (0015D399) --------------------------------------------------------
int sub_15D399()
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]

  for ( i = 0; i < 257; ++i )
  {
    nfree(dword_1C9844[i]);
    result = i;
  }
  return result;
}
// 13CAF6: using guessed type int nfree(_DWORD);
// 1C9844: using guessed type int dword_1C9844[256];


//----- (0015D3E7) --------------------------------------------------------
int sub_15D3E7(int a1, int a2)
{
  _DWORD *v2; // eax
  int result; // eax
  int *v4; // ebx
  int i; // [esp+8h] [ebp-4h]
  int j; // [esp+8h] [ebp-4h]

  for ( i = a1 + 1; i <= 258; ++i )
  {
    v2 = (_DWORD *)(4 * i + dword_1C9844[a2]);
    ++*v2;
  }
  result = dword_1C9844[a2];
  if ( *(int *)(result + 1032) >= 0x3FFF )
  {
    for ( j = 1; j <= 258; ++j )
    {
      v4 = (int *)(4 * j + dword_1C9844[a2]);
      *v4 /= 2;
    }
    *(_DWORD *)(dword_1C9844[a2] + 1028) = *(_DWORD *)(dword_1C9844[a2] + 1024) + 1;
    result = dword_1C9844[a2];
    *(_DWORD *)(result + 1032) = *(_DWORD *)(result + 1028) + 1;
  }
  return result;
}
// 1C9844: using guessed type int dword_1C9844[256];


//----- (0015D4E1) --------------------------------------------------------
int sub_15D4E1(int a1, int a2, _WORD *a3)
{
  a3[2] = *(_WORD *)(dword_1C9844[a2] + 1032);
  *a3 = *(_WORD *)(4 * a1 + dword_1C9844[a2]);
  a3[1] = *(_WORD *)(4 * a1 + dword_1C9844[a2] + 4);
  if ( *a3 < a3[1] )
    return 0;
  *a3 = *(_WORD *)(dword_1C9844[a2] + 1024);
  a3[1] = *(_WORD *)(dword_1C9844[a2] + 1028);
  return 1;
}
// 1C9844: using guessed type int dword_1C9844[256];


//----- (0015D5B2) --------------------------------------------------------
int sub_15D5B2(int a1, int a2)
{
  int16_t v2; // dx
  int result; // eax

  v2 = *(_WORD *)(dword_1C9844[a1] + 1032);
  result = a2;
  *(_WORD *)(a2 + 4) = v2;
  return result;
}
// 1C9844: using guessed type int dword_1C9844[256];


//----- (0015D5F1) --------------------------------------------------------
int sub_15D5F1(int a1, int a2, _WORD *a3)
{
  int i; // [esp+Ch] [ebp-8h]

  for ( i = 0; a1 >= *(_DWORD *)(4 * i + dword_1C9844[a2] + 4); ++i )
    ;
  a3[1] = *(_WORD *)(4 * i + dword_1C9844[a2] + 4);
  *a3 = *(_WORD *)(4 * i + dword_1C9844[a2]);
  return i;
}
// 1C9844: using guessed type int dword_1C9844[256];


//----- (0015D68B) --------------------------------------------------------
void sub_15D68B()
{
  word_1C9C4A = 0;
  word_1C9C48 = -1;
  dword_1C9840 = 0;
}
// 1C9840: using guessed type int dword_1C9840;
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015D6C6) --------------------------------------------------------
int sub_15D6C6(uint8_t ***a1)
{
  int v1; // eax

  sub_162B06(a1, word_1C9C4A & 0x4000);
  ++dword_1C9840;
  while ( 1 )
  {
    v1 = dword_1C9840--;
    if ( v1 <= 0 )
      break;
    sub_162B06(a1, ~word_1C9C4A & 0x4000);
  }
  return sub_162CA3(a1, 0, 16);
}
// 1C9840: using guessed type int dword_1C9840;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015D741) --------------------------------------------------------
int sub_15D741(uint8_t ***a1, uint16_t *a2)
{
  int result; // eax
  int v4; // [esp+8h] [ebp-4h]

  v4 = (uint16_t)word_1C9C48 - (uint16_t)word_1C9C4A + 1;
  word_1C9C48 = word_1C9C4A + v4 * a2[1] / a2[2] - 1;
  word_1C9C4A += v4 * *a2 / a2[2];
  while ( (word_1C9C48 & 0x8000) == (word_1C9C4A & 0x8000) )
  {
    sub_162B06(a1, word_1C9C48 & 0x8000);
    while ( dword_1C9840 > 0 )
    {
      sub_162B06(a1, ~word_1C9C48 & 0x8000);
      --dword_1C9840;
    }
LABEL_11:
    word_1C9C4A *= 2;
    word_1C9C48 *= 2;
    LOBYTE(word_1C9C48) = word_1C9C48 | 1;
  }
  result = word_1C9C4A & 0x4000;
  if ( (word_1C9C4A & 0x4000) != 0 )
  {
    result = word_1C9C48 & 0x4000;
    if ( (word_1C9C48 & 0x4000) == 0 )
    {
      ++dword_1C9840;
      HIBYTE(word_1C9C4A) &= 0x3Fu;
      HIBYTE(word_1C9C48) |= 0x40u;
      goto LABEL_11;
    }
  }
  return result;
}
// 1C9840: using guessed type int dword_1C9840;
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015D8AB) --------------------------------------------------------
int sub_15D8AB(int a1)
{
  return (*(uint16_t *)(a1 + 4) * (unk_1C9C4C - (uint16_t)word_1C9C4A + 1) - 1)
       / ((uint16_t)word_1C9C48 - (uint16_t)word_1C9C4A + 1);
}
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015D920) --------------------------------------------------------
_DWORD *sub_15D920(_DWORD *result, int a2)
{
  _DWORD *v2; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  v2 = result;
  unk_1C9C4C = 0;
  for ( i = 0; i < 16; ++i )
  {
    unk_1C9C4C *= 2;
    unk_1C9C4C += sub_162E63(v2, a2);
    result = (_DWORD *)i;
  }
  word_1C9C4A = 0;
  word_1C9C48 = -1;
  return result;
}
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;


//----- (0015D98E) --------------------------------------------------------
int sub_15D98E(_DWORD *a1, uint16_t *a2)
{
  int v2; // edx
  int result; // eax
  int v5; // [esp+8h] [ebp-4h]

  v5 = (uint16_t)word_1C9C48 - (uint16_t)word_1C9C4A + 1;
  word_1C9C48 = word_1C9C4A + v5 * a2[1] / a2[2] - 1;
  word_1C9C4A += v5 * *a2 / a2[2];
  while ( 1 )
  {
    v2 = word_1C9C48 & 0x8000;
    if ( v2 == (word_1C9C4A & 0x8000) )
      goto LABEL_7;
    result = word_1C9C4A & 0x4000;
    if ( result != 0x4000 )
      return result;
    result = word_1C9C48 & 0x4000;
    if ( (word_1C9C48 & 0x4000) != 0 )
      return result;
    byte_1C9C4D ^= 0x40u;
    HIBYTE(word_1C9C4A) &= 0x3Fu;
    HIBYTE(word_1C9C48) |= 0x40u;
LABEL_7:
    word_1C9C4A *= 2;
    word_1C9C48 *= 2;
    LOBYTE(word_1C9C48) = word_1C9C48 | 1;
    unk_1C9C4C *= 2;
    unk_1C9C4C += sub_162E63(a1, v2);
  }
}
// 1C9C48: using guessed type int16_t word_1C9C48;
// 1C9C4A: using guessed type int16_t word_1C9C4A;
// 1C9C4D: using guessed type char byte_1C9C4D;


//----- (0015DBCA) --------------------------------------------------------
int sub_15DBCA()
{
  MEMORY[0x110] = dword_18AC86;
  MEMORY[0x76EC] = dword_18AC8A;
  MEMORY[0x76F0] = dword_18AC8E;
  MEMORY[0x76F4] = word_18AC92;
  word_18AC74 = word_18AC82;
  word_18AC72 = 256;
  word_18AC78 = word_18AC82;
  word_18AC76 = dword_18AC7E + 512;
  /* asm: int     31h; DPMI Services   ax=func xxxxh - DOS/BIOS level, not needed in the port (wave 184) */;
  return dword_18AC86;
}
// 18AC72: using guessed type int16_t word_18AC72;
// 18AC74: using guessed type int16_t word_18AC74;
// 18AC76: using guessed type int16_t word_18AC76;
// 18AC78: using guessed type int16_t word_18AC78;
// 18AC7E: using guessed type int dword_18AC7E;
// 18AC82: using guessed type int16_t word_18AC82;
// 18AC86: using guessed type int dword_18AC86;
// 18AC8A: using guessed type int dword_18AC8A;
// 18AC8E: using guessed type int dword_18AC8E;
// 18AC92: using guessed type int16_t word_18AC92;


//----- (0015DCBA) --------------------------------------------------------
int16_t sub_15DCBA( int result)
{
  MEMORY[0x10C] = result;
  return result;
}


//----- (0015DCEE) --------------------------------------------------------
void sub_15DCEE()
{
  dword_18AC94 = 276;
  dword_18AC98 = 278;
  dword_18AC9C = 280;
  dword_18ACA0 = 282;
}
// 18AC94: using guessed type int dword_18AC94;
// 18AC98: using guessed type int dword_18AC98;
// 18AC9C: using guessed type int dword_18AC9C;
// 18ACA0: using guessed type int dword_18ACA0;


//----- (0015DD1A) --------------------------------------------------------
void sub_15DD1A()
{
  dword_18ACB4 = 270;
  dword_18ACA4 = 15282;
  dword_18ACA8 = 15284;
  dword_18ACAC = 15286;
  dword_18ACB0 = 15288;
}
// 18ACA4: using guessed type int dword_18ACA4;
// 18ACA8: using guessed type int dword_18ACA8;
// 18ACAC: using guessed type int dword_18ACAC;
// 18ACB0: using guessed type int dword_18ACB0;
// 18ACB4: using guessed type int dword_18ACB4;


//----- (0015DD55) --------------------------------------------------------
void sub_15DD55()
{
  int v0; // eax
  int v1; // ecx
  uint16_t v2; // dx
  unsigned int v3; // esi
  uint8_t *v4; // edi
  unsigned int v5; // ebx
  uint8_t v6; // dh
  int v7; // ecx
  unsigned int v8; // esi
  uint8_t v9; // dl
  uint16_t v10; // cx

  v0 = dword_18ACBC;
  v1 = dword_18ACC0;
  v2 = hr_readgsword(dword_18AC9C);
  v3 = v2 + dword_18ACA0;
  if ( dword_18ACC0 + (unsigned int)v2 >= 0x3A34 )
  {
    hr_writegsword(v3, 0xFFFu);
    v3 = dword_18ACA0;
    hr_writegsword(dword_18AC9C, 0);
  }
  v4 = (uint8_t *)v0;
  hr_writegsdword(v3, dword_18ACC0);
  v5 = v3;
  v6 = 0;
  v7 = v1 - 4;
  v8 = v3 + 4;
  do
  {
    v9 = *v4++;
    v6 += v9;
    hr_writegsbyte(v8++, v9);
    --v7;
  }
  while ( v7 );
  hr_writegsbyte(v5 + 2, v6);
  v10 = dword_18ACC0;
  hr_addgsword(dword_18AC9C, dword_18ACC0);
  hr_addgsword(dword_18AC94, v10);
}
// 18AC94: using guessed type int dword_18AC94;
// 18AC9C: using guessed type int dword_18AC9C;
// 18ACA0: using guessed type int dword_18ACA0;
// 18ACBC: using guessed type int dword_18ACBC;
// 18ACC0: using guessed type int dword_18ACC0;


//----- (0015DDE1) --------------------------------------------------------
bool sub_15DDE1()
{
  return hr_readgsword(dword_18ACA4) == 0;
}
// 18ACA4: using guessed type int dword_18ACA4;


//----- (0015DE09) --------------------------------------------------------
int sub_15DE09()
{
  uint16_t v1; // dx
  unsigned int v2; // esi
  unsigned int v3; // ecx
  uint8_t *v4; // edi
  int v5; // ecx
  unsigned int v6; // eax
  char v7; // dh
  unsigned int v8; // esi
  uint8_t v9; // dl
  _BOOL1 v10; // zf
  uint16_t v11; // [esp-28h] [ebp-28h]

  if ( !hr_readgsword(dword_18ACA4) )
    return 2;
  hr_writegsword(dword_18ACB4, 1u);
  v1 = hr_readgsword(dword_18ACA8);
  if ( v1 >= 0x3A97u )
    goto LABEL_10;
  v2 = v1 + dword_18ACB0;
  v3 = hr_readgsword(v2);
  if ( (uint16_t)v3 == 4095 )
    goto LABEL_7;
  if ( (uint16_t)v3 + (unsigned int)v1 >= 0x3A97 )
  {
LABEL_10:
    _disable();
    hr_writegsword(dword_18ACA4, 0);
    hr_writegsword(dword_18ACA8, 0);
    hr_writegsword(dword_18ACAC, dword_18ACB0);
    _enable();
    hr_writegsword(dword_18ACB4, 0);
    return 0;
  }
  if ( (_WORD)v3 == 4095 )
  {
LABEL_7:
    hr_writegsword(dword_18ACA8, 0);
    v2 = dword_18ACB0;
    v3 = hr_readgsword(dword_18ACB0);
  }
  if ( v3 > 0x1F4 || v3 <= 4 )
    goto LABEL_10;
  v4 = (uint8_t *)dword_18ACBC;
  v11 = v3;
  v5 = v3 - 4;
  dword_18ACC0 = v5;
  v6 = v2;
  v7 = 0;
  v8 = v2 + 4;
  do
  {
    v9 = hr_readgsbyte(v8++);
    v7 += v9;
    *v4++ = v9;
    --v5;
  }
  while ( v5 );
  hr_addgsword(dword_18ACA8, v11);
  hr_writegsword(dword_18ACA4, hr_readgsword(dword_18ACA4) - v11);
  v10 = v7 == (char)hr_readgsbyte(v6 + 2);
  hr_writegsword(dword_18ACB4, 0);
  if ( v10 )
    return 1;
  else
    return 3;
}
// 18ACA4: using guessed type int dword_18ACA4;
// 18ACA8: using guessed type int dword_18ACA8;
// 18ACAC: using guessed type int dword_18ACAC;
// 18ACB0: using guessed type int dword_18ACB0;
// 18ACB4: using guessed type int dword_18ACB4;
// 18ACBC: using guessed type int dword_18ACBC;
// 18ACC0: using guessed type int dword_18ACC0;


//----- (0015E0F0) --------------------------------------------------------
int sub_15E0F0(unsigned int a1, int a2)
{
  if ( a1 > 0x22 )
    return 0;
  return (int)calloc(1, a2);   /* 15E0F9: eax = 1, edx = size */
}


//----- (0015E108) --------------------------------------------------------
int sub_15E108(unsigned int a1, int a2)
{
  int result; // eax

  result = a2;
  if ( a1 <= 0x22 )
  {
    if ( a2 )
      return nfree(a2);
  }
  return result;
}
// 13CAF6: using guessed type int nfree(_DWORD);


//----- (0015E124) --------------------------------------------------------
int sub_15E124(int a1)
{
  return (int)calloc(1, a1);   /* 15E125: edx = eax (size), eax = 1 */
}


//----- (0015E154) --------------------------------------------------------
int sub_15E154(unsigned int a1, int a2)
{
  int result; // eax

  result = a2;
  if ( a1 <= 0x22 )
    return nfree(a2);
  return result;
}
// 13CAF6: using guessed type int nfree(_DWORD);


//----- (0015E184) --------------------------------------------------------
int sub_15E184(unsigned int a1, int a2)
{
  int result; // eax

  result = a2;
  if ( a1 <= 0x22 )
    return nfree(a2);
  return result;
}
// 13CAF6: using guessed type int nfree(_DWORD);


//----- (0015E1A0) --------------------------------------------------------
int sub_15E1A0(int a1, int a2, int a3, int a4)
{
  int v5; // ebx
  int v6; // eax
  int v7; // edx
  int result; // eax

  v5 = sub_15E270(a1, a1, a3, a4);
  v6 = 55 * a1;
  v7 = v5 + 55 * a1;
  while ( 1 )
  {
    result = sub_15E270(v6, v7, 0, a4);
    if ( v7 <= result )
      break;
    v6 = off_18ACD8();
  }
  return result;
}
// 18ACD8: using guessed type int (*off_18ACD8)();


//----- (0015E1D4) --------------------------------------------------------
int sub_15E1D4(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int v6; // edx

  result = sub_15E270(a1, a2, a1, a4);
  v6 = result + a2;
  while ( v6 > sub_15E270(result, v6, a1, a4) )
  {
    result = off_18ACD8();
    if ( result < 0 )
      return result;
  }
  return 0;
}
// 18ACD8: using guessed type int (*off_18ACD8)();


//----- (0015E200) --------------------------------------------------------
int sub_15E200(int a1, char *a2, int a3)
{
  int v5; // edx

  *(_DWORD *)(a1 + 23) = 0;
  if ( a3 >= -2 && a3 <= 255 )
  {
    VCALL(a1 + 87, void (*)(int, char *, unsigned int))(a1, a2, strlen(a2));
    if ( *(int *)(a1 + 14) < 0 )
      return *(_DWORD *)(a1 + 14);
    if ( a3 < 0 )
    {
      if ( a3 != -2 )
        return *(_DWORD *)(a1 + 14);
      VCALL(a1 + 35, void (*)(int, int))(a1, 13);
      v5 = 10;
    }
    else
    {
      v5 = a3;
    }
    VCALL(a1 + 35, void (*)(int, int))(a1, v5);
    return *(_DWORD *)(a1 + 14);
  }
  *(_DWORD *)(a1 + 14) = -7;
  return *(_DWORD *)(a1 + 14);
}


//----- (0015E270) --------------------------------------------------------
int sub_15E270(int a1, int a2, int a3, int a4)
{
  int v5 = 0; // [esp+4h] [ebp-18h]
  int v6; // [esp+8h] [ebp-14h] BYREF
  _DWORD v7[4]; // [esp+Ch] [ebp-10h] BYREF

  v7[2] = a4;
  LOWORD(v5) = sub_15EB44();
  do
  {
    sub_15E3A8((int)&v6, 4, 0, 1132, 0x46Cu, 0, 4);
    sub_15E3A8((int)v7, 4, 0, 1132, 0x46Cu, 0, 4);
  }
  while ( v6 != v7[0] );
  if ( v6 < dword_18ACCC )
    dword_18ACD0 += 86517200;
  dword_18ACCC = v6;
  return dword_18ACD0 + 55 * v6;
}
// 18ACCC: using guessed type int dword_18ACCC;
// 18ACD0: using guessed type int dword_18ACD0;


//----- (0015E2F0) --------------------------------------------------------
int sub_15E2F0(int a1, int a2)
{
  bool v2; // eax

  if ( dword_1897CC != 0xFFFF )
  {
    while ( 1 )
    {
      v2 = sub_16356C(a1, a2);
      if ( !v2 )
        break;
      a1 = sub_1634AC(v2, a2);
      if ( a1 == dword_1897CC )
        return -16;
    }
  }
  return 0;
}
// 1897CC: using guessed type int dword_1897CC;


//----- (0015E324) --------------------------------------------------------
int (*sub_15E324(int (*result)()))()
{
  off_18ACD4[0] = result;
  return result;
}
// 18ACD4: using guessed type int (*off_18ACD4[2])();


//----- (0015E330) --------------------------------------------------------
int sub_15E330()
{
  sub_15F300();
  sub_15F32C();
  return 0;
}


//----- (0015E340) --------------------------------------------------------
int (*sub_15E340(int (*result)()))()
{
  off_18ACD8 = result;
  return result;
}
// 18ACD8: using guessed type int (*off_18ACD8)();


//----- (0015E350) --------------------------------------------------------
int sub_15E350(unsigned int a1, int a2, unsigned int a3, int a4)
{
  int result; // eax

  result = a4;
  while ( --result != -1 )
    hr_writegsbyte(a1++, a3);
  return result;
}


//----- (0015E37C) --------------------------------------------------------
void sub_15E37C(unsigned int a1, int a2, uint8_t *a3, int a4)
{
  int v6; // ecx

  while ( 1 )
  {
    v6 = a4--;
    if ( v6 <= 0 )
      break;
    hr_writegsbyte(a1++, *a3++);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x15E375 je epilog funkce */
}


//----- (0015E3A8) --------------------------------------------------------
int sub_15E3A8(int result, int a2, int a3, int a4, unsigned int a5, int a6, int a7)
{
  int v8; // ebx
  uint8_t v9; // bl

  while ( 1 )
  {
    v8 = a7--;
    if ( v8 <= 0 )
      break;
    ++result;
    v9 = hr_readgsbyte(a5++);
    *(_BYTE *)(result - 1) = v9;
  }
  return result;
}


//----- (0015E3D8) --------------------------------------------------------
int sub_15E3D8()
{
  return __CS__;
}


//----- (0015E3E4) --------------------------------------------------------
int sub_15E3E4()
{
  return __DS__;
}


//----- (0015E3F0) --------------------------------------------------------
int sub_15E3F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10)
{
  int v10; // eax
  int v11; // ebp
  int v12; // ecx
  int v13; // ebx
  int v14; // edx
  unsigned int v16; // edx
  int v17; // ebx
  int v18; // ebx
  int v19; // edx
  int v20; // esi
  int v21; // eax
  uint8_t v22[6]; // [esp+0h] [ebp-68h] BYREF
  int v23; // [esp+6h] [ebp-62h]
  int v24; // [esp+Ah] [ebp-5Eh]
  int16_t v25; // [esp+Eh] [ebp-5Ah]
  int v26; // [esp+10h] [ebp-58h]
  int v27; // [esp+14h] [ebp-54h]
  int16_t v28; // [esp+18h] [ebp-50h]
  int v29; // [esp+1Ah] [ebp-4Eh]
  int v30; // [esp+1Eh] [ebp-4Ah]
  int v31; // [esp+22h] [ebp-46h]
  int v32; // [esp+26h] [ebp-42h]
  int v33; // [esp+2Ah] [ebp-3Eh]
  int v34; // [esp+2Eh] [ebp-3Ah]
  int v35; // [esp+32h] [ebp-36h]
  int v36; // [esp+36h] [ebp-32h]
  int v37; // [esp+3Ah] [ebp-2Eh]
  int v38; // [esp+40h] [ebp-28h]
  int v39 = 0; // [esp+44h] [ebp-24h]
  int64_t v40; // [esp+48h] [ebp-20h]
  int v41; // [esp+50h] [ebp-18h]
  int v42; // [esp+54h] [ebp-14h]

  v42 = a1;
  v41 = a2;
  LODWORD(v40) = a3;
  if ( dword_18ACDC )
  {
    sub_15E68C();
    dword_18ACDC = 0;
    v10 = atexit(sub_15E7C8);
    if ( v42 != 27 && v42 != 35 )
      sub_16371C(v10, a2, 0, v42, 0);
  }
  v11 = -1;
  v12 = v42;
  v13 = 0;
  v14 = 0;
  do
  {
    sub_15E3A8(
      (int)v22,
      v14,
      v13,
      v12,
      *(int *)((char *)&dword_1C9C70 + v14),
      *(int *)((char *)&dword_1C9C74 + v14),
      62);
    if ( v31 == v12 )
      return -39;
    if ( !v31 && v11 == -1 )
      v11 = v13;
    ++v13;
    v14 += 6;
  }
  while ( v13 < 10 );
  if ( v11 == -1 )
    return -38;
  v16 = *(int *)((char *)&dword_1C9C70 + 6 * v11);
  v17 = v41;
  sub_15E3A8((int)v22, v16, v41, v12, v16, *(int *)((char *)&dword_1C9C74 + 6 * v11), 62);
  if ( v17 )
  {
    v25 = sub_15E3D8();
  }
  else
  {
    v16 = 0;
    v25 = 0;
  }
  v24 = v41;
  v27 = a5;
  v28 = a6;
  v29 = sub_15EBF0(v41, v16, v17, a6, a5, a6);
  v30 = a7;
  v33 = a8;
  v34 = a9;
  v35 = a10;
  v31 = v42;
  v36 = 0;
  v26 = v40;
  v37 = 0;
  sub_15EC70(v42, (int)v22);
  v18 = *(_DWORD *)((char *)&v40 + 2);
  v23 = sub_15ECC8(v42);
  if ( (_WORD)v18 )
  {
    HIWORD64(v40) = HIWORD(dword_1C9CAC);
    WORD2(v40) = *((_WORD *)&off_18B04A + 2 * v11);
    WORD2(v40) -= (uint16_t)&byte_168130;
  }
  else
  {
    HIDWORD(v40) = 0;
  }
  v19 = v41;
  if ( v41 )
  {
    LOWORD(v39) = sub_15E3D8();
    v38 = (int)*(&off_18B018 + v11);
  }
  else
  {
    v38 = 0;
    LOWORD(v39) = 0;
  }
  sub_15ED18(v42, v19, v18, SHIDWORD(v40), v38, v39, SHIDWORD(v40));
  sub_168545();
  if ( a9 )
  {
    v20 = a9 + 1;
LABEL_27:
    v21 = sub_168549(v20);
    v32 = v21 & a10;
    sub_168560(v20, ~a10 & v21);
    goto LABEL_28;
  }
  if ( a8 )
  {
    v20 = a8 + 1;
    goto LABEL_27;
  }
LABEL_28:
  sub_15E37C(*(int *)((char *)&dword_1C9C70 + 6 * v11), *(int *)((char *)&dword_1C9C74 + 6 * v11), v22, 62);
  sub_168541();
  return 0;
}
// 144906: using guessed type int atexit(_DWORD);
// 168130: using guessed type char byte_168130;
// 18ACDC: using guessed type int dword_18ACDC;
// 18B018: using guessed type _UNKNOWN *off_18B018;
// 18B04A: using guessed type _UNKNOWN *off_18B04A;
// 1C9C70: using guessed type int dword_1C9C70;
// 1C9C74: using guessed type int dword_1C9C74;
// 1C9CAC: using guessed type int dword_1C9CAC;


//----- (0015E650) --------------------------------------------------------
int sub_15E650(int a1, int a2)
{
  int16_t v3; // [esp+4h] [ebp-10h]

  v3 = dword_1C9CB6;
  *(_DWORD *)a2 = dword_1C9CB2 + a1 - (_DWORD)&byte_168130;
  *(_WORD *)(a2 + 4) = v3;
  return a2;
}
// 168130: using guessed type char byte_168130;
// 1C9CB2: using guessed type int dword_1C9CB2;
// 1C9CB6: using guessed type int dword_1C9CB6;


//----- (0015E68C) --------------------------------------------------------
int sub_15E68C()
{
  int v0; // eax
  int v1; // edx
  int v2; // ebx
  char *v3; // edx
  char *v4; // edi
  int v5; // ecx
  unsigned int v7; // [esp-10h] [ebp-48h]
  int16_t v8; // [esp-Ch] [ebp-44h]
  int v9; // [esp+0h] [ebp-38h] BYREF
  int v10; // [esp+4h] [ebp-34h]
  int v11; // [esp+8h] [ebp-30h]
  int v12 = 0; // [esp+Ch] [ebp-2Ch]
  int v13; // [esp+10h] [ebp-28h] BYREF
  int16_t v14; // [esp+14h] [ebp-24h]
  _UNKNOWN **v15; // [esp+18h] [ebp-20h]
  int v16 = 0; // [esp+1Ch] [ebp-1Ch]

  if ( !dword_18ACE0 )
  {
    dword_18ACE0 = 1;
    v0 = sub_15EA74((char *)&dword_16853C - &byte_168130 + 2, (int)&v9);
    dword_1C9CB2 = v9;
    LOWORD(dword_1C9CB6) = v10;
    v1 = (char *)&dword_16853C - &byte_168130 + 1;
    v2 = 0;
    dword_1C9CAC = sub_15EBF0(v0, v1, 0, v10, v9, v10);
    LOWORD(v12) = dword_1C9CB6;
    v8 = dword_1C9CB6;
    v11 = dword_1C9CB2 + byte_168131 - &byte_168130;
    v7 = dword_1C9CB2;
    *(_DWORD *)byte_18B040 = v11;
    *(_WORD *)&byte_18B040[4] = dword_1C9CB6;
    sub_15E37C(v7, v8, (uint8_t *)&byte_168130, v1);
    v3 = byte_168131;
    do
    {
      sub_15E650((int)v3, (int)&v13);
      v4 = (char *)&dword_1C9C70 + v2;
      v2 += 6;
      v3 += 62;
      *(_DWORD *)v4 = v13;
      *((_WORD *)v4 + 2) = v14;
    }
    while ( v2 != 60 );
    LOWORD(v16) = sub_15E3D8();
    v5 = v16;
    sub_15EDB4(
      (char *)dword_168694 - &byte_168540 + 1,
      (int)v3,
      (int)&byte_168540,
      v16,
      (int)&byte_168540,
      v16,
      (char *)dword_168694 - &byte_168540 + 1);
    LOWORD(v16) = sub_15E3E4();
    v15 = &off_18B018;
    sub_15EDB4(
      &unk_18B072 - (_UNKNOWN *)&off_18B018 + 1,
      (int)v3,
      (int)&byte_168540,
      v5,
      (int)&off_18B018,
      v16,
      &unk_18B072 - (_UNKNOWN *)&off_18B018 + 1);
    word_18B074 = sub_15E3E4();
  }
  return 1;
}
// 168130: using guessed type char byte_168130;
// 16853C: using guessed type int dword_16853C;
// 168540: using guessed type char byte_168540;
// 168694: using guessed type int dword_168694[603];
// 18ACE0: using guessed type int dword_18ACE0;
// 18B018: using guessed type _UNKNOWN *off_18B018;
// 18B074: using guessed type int16_t word_18B074;
// 1C9C70: using guessed type int dword_1C9C70;
// 1C9CAC: using guessed type int dword_1C9CAC;
// 1C9CB2: using guessed type int dword_1C9CB2;
// 1C9CB6: using guessed type int dword_1C9CB6;


//----- (0015E7C8) --------------------------------------------------------
int sub_15E7C8(int a1, int a2, int a3, int a4)
{
  int i; // edx
  int result; // eax
  _BYTE v6[34]; // [esp+0h] [ebp-50h] BYREF
  int v7; // [esp+22h] [ebp-2Eh]
  int v8; // [esp+48h] [ebp-8h]

  v8 = a4;
  sub_15EF04();
  for ( i = 54; i != -6; i -= 6 )
  {
    result = sub_15E3A8(
               (int)v6,
               i,
               *(int *)((char *)&dword_1C9C74 + i),
               *(int *)((char *)&dword_1C9C70 + i),
               *(int *)((char *)&dword_1C9C70 + i),
               *(int *)((char *)&dword_1C9C74 + i),
               62);
    if ( v7 )
      result = sub_15E814(v7);
  }
  return result;
}
// 1C9C70: using guessed type int dword_1C9C70;
// 1C9C74: using guessed type int dword_1C9C74;


//----- (0015E814) --------------------------------------------------------
int sub_15E814(int a1)
{
  int v2; // esi
  int i; // edx
  int v4; // ecx
  int v6; // eax
  int v7; // eax
  unsigned int v8; // [esp-8h] [ebp-68h]
  int v9; // [esp-4h] [ebp-64h]
  int v10; // [esp+8h] [ebp-58h] BYREF
  _BYTE v11[16]; // [esp+Ch] [ebp-54h]   /* wave 183: grown to the stack slot (was [6]) */
  int v12; // [esp+1Ch] [ebp-44h]
  int v13; // [esp+20h] [ebp-40h]
  void (*v14)(int, int); // [esp+26h] [ebp-3Ah]
  int v15; // [esp+2Ah] [ebp-36h]
  int v16; // [esp+2Eh] [ebp-32h]
  int v17; // [esp+32h] [ebp-2Eh]
  int v18; // [esp+36h] [ebp-2Ah]
  int v19; // [esp+3Ah] [ebp-26h]

  v2 = 0;
  for ( i = 0; i < 60; i += 6 )
  {
    v4 = *(int *)((char *)&dword_1C9C74 + i);
    sub_15E3A8((int)&v10, i, a1, v4, *(int *)((char *)&dword_1C9C70 + i), v4, 62);
    if ( a1 == v15 )
      break;
    ++v2;
  }
  if ( v2 == 10 )
    return -38;
  if ( v14 )
  {
    i = v13;
    v4 = v12;
    v14(v12, v13);
  }
  sub_15ED18(a1, i, a1, v4, v10, *(int *)v11, *(int *)&v11[2]);
  if ( v18 )
  {
    v6 = sub_168549(v18 + 1);
    sub_168560(v18 + 1, v16 | ~v19 & v6);
  }
  else if ( v17 )
  {
    v7 = sub_168549(v17 + 1);
    sub_168560(v17 + 1, v16 | ~v19 & v7);
  }
  v9 = *(int *)((char *)&dword_1C9C74 + 6 * v2);
  v8 = *(int *)((char *)&dword_1C9C70 + 6 * v2);
  v15 = 0;
  sub_15E37C(v8, v9, (uint8_t *)&v10, 62);
  return 0;
}
// 1C9C70: using guessed type int dword_1C9C70;
// 1C9C74: using guessed type int dword_1C9C74;


//----- (0015E918) --------------------------------------------------------
int sub_15E918(int a1, int a2)
{
  int v4; // esi
  char *v5; // esi
  _BYTE v7[34]; // [esp+0h] [ebp-64h] BYREF
  int v8; // [esp+22h] [ebp-42h]
  int16_t v9; // [esp+44h] [ebp-20h]
  int v10; // [esp+48h] [ebp-1Ch]
  int16_t v11; // [esp+4Ch] [ebp-18h]

  v11 = 0;
  v4 = 0;
  v10 = 0;
  while ( 1 )
  {
    sub_15E3A8((int)v7, a1, a2, 0, *(int *)((char *)&dword_1C9C70 + v4), *(int *)((char *)&dword_1C9C74 + v4), 62);
    if ( a1 == v8 )
      break;
    v4 += 6;
    if ( v4 >= 60 )
      goto LABEL_5;
  }
  v5 = (char *)&dword_1C9C70 + v4;
  v10 = *(_DWORD *)v5;
  v11 = *((_WORD *)v5 + 2);
LABEL_5:
  v9 = v11;
  *(_DWORD *)a2 = v10;
  *(_WORD *)(a2 + 4) = v9;
  return a2;
}
// 1C9C70: using guessed type int dword_1C9C70;
// 1C9C74: using guessed type int dword_1C9C74;


//----- (0015E990) --------------------------------------------------------
int16_t sub_15E990(int a1, int a2, int a3, int a4)
{
  int v5; // [esp+0h] [ebp-40h] BYREF
  int v6; // [esp+4h] [ebp-3Ch]
  _BYTE *v7; // [esp+14h] [ebp-2Ch]
  int v8; // [esp+18h] [ebp-28h]
  int16_t v9; // [esp+1Ch] [ebp-24h] BYREF
  uint16_t v10; // [esp+1Eh] [ebp-22h]
  int v11; // [esp+22h] [ebp-1Eh]
  _BYTE v12[16]; // [esp+28h] [ebp-18h] BYREF
  int v13; // [esp+38h] [ebp-8h]

  v13 = a4;
  if ( !word_18ACE4 )
  {
    segread(&v9, 10, &v5);
    v5 = 10;
    v6 = v10;
    int386(49, &v5, &v5);
    if ( v8 == 1 )
      return 0;
    word_18ACE4 = v5;
    v6 = (uint16_t)v5;
    v5 = 11;
    segread(&v9, &v5, &v5);
    v9 = v11;
    v7 = v12;
    int386x(49, &v5);
    v5 = 11;
    segread(&v9, &v5, &v5);
    v6 = v10;
    v9 = v11;
    v7 = v12;
    int386x(49, &v5);
  }
  return word_18ACE4;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 153EAF: using guessed type int segread(_DWORD, _DWORD, _DWORD);
// 18ACE4: using guessed type int16_t word_18ACE4;


//----- (0015EA74) --------------------------------------------------------
int sub_15EA74(int a1, int a2)
{
  int16_t v4; // bp
  _DWORD v6[3]; // [esp+0h] [ebp-40h] BYREF
  int v7; // [esp+Ch] [ebp-34h]
  int v8; // [esp+18h] [ebp-28h]
  int16_t v9; // [esp+20h] [ebp-20h]
  unsigned int v10; // [esp+24h] [ebp-1Ch]
  int v11 = 0; // [esp+28h] [ebp-18h]

  LOWORD(v11) = 0;
  v6[0] = 256;
  v10 = 0;
  v6[1] = (a1 + 15) >> 4;
  int386(49, v6, v6);
  if ( !v8 )
  {
    LOWORD(v11) = v7;
    v4 = v7;
    sub_15EDB4(v10, (int)v6, (int)v6, a2, v10, v7, a1);
    sub_15E350(v10, v4, 0, a1);
  }
  v9 = v11;
  *(_DWORD *)a2 = v10;
  *(_WORD *)(a2 + 4) = v9;
  return a2;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (0015EB04) --------------------------------------------------------
int sub_15EB04(int a1, unsigned int a2)
{
  _DWORD v3[9]; // [esp+0h] [ebp-24h] BYREF

  v3[0] = 257;
  v3[3] = a2;
  int386(49, v3, v3);
  if ( v3[6] )
    return -33;
  else
    return 0;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (0015EB44) --------------------------------------------------------
int16_t sub_15EB44()
{
  int v1; // [esp+0h] [ebp-30h] BYREF
  int v2; // [esp+4h] [ebp-2Ch]
  int v3; // [esp+8h] [ebp-28h]
  int v4; // [esp+Ch] [ebp-24h]

  if ( !word_18ACE6 )
  {
    v1 = 0;
    v3 = 1;
    int386(49, &v1, &v1);
    word_18ACE6 = v1;
    v3 = 0;
    v4 = 0;
    v2 = (uint16_t)v1;
    v1 = 7;
    int386(49, &v1, &v1);
    v4 = 0xFFFF;
    v2 = (uint16_t)word_18ACE6;
    v3 = 15;
    v1 = 8;
    int386(49, &v1, &v1);
  }
  return word_18ACE6;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18ACE6: using guessed type int16_t word_18ACE6;


//----- (0015EBF0) --------------------------------------------------------
int sub_15EBF0(int a1, int a2, int a3, int a4, int a5, unsigned int a6)
{
  int v6; // eax
  _DWORD v8[2]; // [esp+0h] [ebp-2Ch] BYREF
  int v9; // [esp+8h] [ebp-24h]
  int v10; // [esp+Ch] [ebp-20h]
  int v11; // [esp+18h] [ebp-14h]
  int v12; // [esp+1Ch] [ebp-10h]
  int v13; // [esp+24h] [ebp-8h]

  v13 = a4;
  v12 = 0;
  v8[1] = a6;
  v8[0] = 6;
  int386(49, v8, v8);
  if ( !v11 )
  {
    v6 = a5 + (uint16_t)v10 + ((uint16_t)v9 << 16);
    if ( v6 < 0x100000 ) // PORT (wave 25q): asm `cmp eax, offset loc_100000` = constant 0x100000
    {
      HIWORD(v12) = (a5 + (uint16_t)v10 + ((uint16_t)v9 << 16)) >> 4;
      LOWORD(v12) = v6 & 0xF;
    }
  }
  return v12;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (0015EC70) --------------------------------------------------------
int sub_15EC70(int a1, int a2)
{
  char v2; // dl
  _BYTE v4[4]; // [esp+0h] [ebp-44h] BYREF
  int v5; // [esp+4h] [ebp-40h]
  _DWORD v6[4]; // [esp+1Ch] [ebp-28h] BYREF   /* wave 183: grown to the stack slot (was [3]) */
  int16_t v7; // [esp+2Ch] [ebp-18h]

  v2 = a1;
  segread(v6, a1, v4);
  v4[0] = v2;
  v4[1] = 53;
  int386x(33, v4);
  v7 = v6[0];
  *(_DWORD *)a2 = v5;
  *(_WORD *)(a2 + 4) = v7;
  return a2;
}
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 153EAF: using guessed type int segread(_DWORD, _DWORD, _DWORD);


//----- (0015ECC8) --------------------------------------------------------
int sub_15ECC8( int a1)
{
  int v2; // [esp+0h] [ebp-28h] BYREF
  char v3; // [esp+4h] [ebp-24h]
  int v4; // [esp+8h] [ebp-20h]
  int v5; // [esp+Ch] [ebp-1Ch]
  int v6; // [esp+18h] [ebp-10h]
  int v7 = 0; // [esp+1Ch] [ebp-Ch]

  v3 = a1;
  v2 = 512;
  int386(49, &v2, &v2);
  if ( v6 )
    return 0;
  HIWORD(v7) = v4;
  LOWORD(v7) = v5;
  return v7;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (0015ED18) --------------------------------------------------------
int sub_15ED18(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v8 = 0; // [esp+0h] [ebp-38h] BYREF
  char v9; // [esp+4h] [ebp-34h]
  int v10; // [esp+8h] [ebp-30h]
  int v11; // [esp+Ch] [ebp-2Ch]
  int v12; // [esp+18h] [ebp-20h]
  _BYTE v13[6]; // [esp+1Ch] [ebp-1Ch] BYREF
  int16_t v14; // [esp+22h] [ebp-16h]
  int v15; // [esp+28h] [ebp-10h]
  int v16; // [esp+30h] [ebp-8h]

  v16 = a4;
  v15 = a1;
  if ( (_WORD)a6 )
  {
    segread(v13, a6, a3);
    BYTE1(v8) = 37;
    v14 = a6;
    LOBYTE(v8) = v15;
    v11 = a5;
    int386x(33, &v8);
  }
  if ( HIWORD(a7) && (v9 = v15, v8 = 513, v10 = HIWORD(a7), v11 = (uint16_t)a7, int386(49, &v8, &v8), v12) )
    return -33;
  else
    return 0;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 153EAF: using guessed type int segread(_DWORD, _DWORD, _DWORD);


//----- (0015EDB4) --------------------------------------------------------
int sub_15EDB4(int a1, int a2, int a3, int a4, int a5, unsigned int a6, int a7)
{
  int v8; // edx
  int v9; // [esp+0h] [ebp-2Ch] BYREF
  int v10; // [esp+4h] [ebp-28h]
  int v11; // [esp+8h] [ebp-24h]
  int v12; // [esp+Ch] [ebp-20h]
  int v13; // [esp+10h] [ebp-1Ch]
  int v14; // [esp+14h] [ebp-18h]
  int v15; // [esp+18h] [ebp-14h]
  int v16; // [esp+24h] [ebp-8h]

  v16 = a4;
  v9 = 6;
  v10 = a6;
  int386(49, &v9, &v9);
  if ( v15 )
    return -33;
  v8 = a5 + (uint16_t)v12 + (v11 << 16);
  v11 = (uint16_t)(a5 + v12);
  v13 = HIWORD(a7);
  v10 = HIWORD(v8);
  v14 = (uint16_t)a7;
  v9 = 1536;
  int386(49, &v9, &v9);
  if ( v15 )
    return -33;
  else
    return 0;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (0015EE80) --------------------------------------------------------
int sub_15EE80(int a1)
{
  *(_DWORD *)(a1 + 14) = -24;
  return *(_DWORD *)(a1 + 14);
}


//----- (0015EE8C) --------------------------------------------------------
int sub_15EE8C(int a1, int a2, int a3, int a4, int a5)
{
  *(_DWORD *)(a1 + 14) = -24;
  return *(_DWORD *)(a1 + 14);
}


//----- (0015EE9C) --------------------------------------------------------
int sub_15EE9C(int a1, void (*a2)(_DWORD))
{
  ((void (*)(char *, void (*)(_DWORD), int))a2)(aPortDumpNotSup, a2, a1);
  a2(&unk_17C8CC);
  *(_DWORD *)(a1 + 14) = -24;
  return *(_DWORD *)(a1 + 14);
}


//----- (0015EEC4) --------------------------------------------------------
int sub_15EEC4(int a1)
{
  int v2; // eax
  int *i; // ebx

  v2 = dword_18ACE8;
  for ( i = &dword_18ACE8; v2; v2 = *(_DWORD *)(v2 + 6) )
  {
    if ( v2 == a1 )
      break;
    i = (int *)(v2 + 6);
  }
  if ( v2 )
    *i = *(_DWORD *)(v2 + 6);
  j__nfree(a1);
  return 0;
}
// 15E134: using guessed type int j__nfree(_DWORD);
// 18ACE8: using guessed type int dword_18ACE8;


//----- (0015EF04) --------------------------------------------------------
int sub_15EF04()
{
  int result; // eax

  for ( ; dword_18ACE8; result = VCALL(dword_18ACE8 + 39, int (*)(int))(dword_18ACE8) )
    ;
  return result;
}
// 18ACE8: using guessed type int dword_18ACE8;


//----- (0015EF24) --------------------------------------------------------
int sub_15EF24(int a1)
{
  int result; // eax

  if ( !dword_18ACEC )
  {
    atexit(sub_15EF04);
    dword_18ACEC = 1;
  }
  *(_DWORD *)(a1 + 19) = 0;
  *(_WORD *)(a1 + 127) = 0;
  *(_DWORD *)(a1 + 123) = 0;
  *(_DWORD *)(a1 + 27) = sub_15EE80;
  *(_DWORD *)(a1 + 31) = sub_15EE80;
  *(_DWORD *)(a1 + 35) = sub_15EE80;
  *(_DWORD *)(a1 + 39) = sub_15EEC4;
  *(_DWORD *)(a1 + 43) = sub_15EE8C;
  *(_DWORD *)(a1 + 47) = sub_15EE80;
  *(_DWORD *)(a1 + 55) = sub_15EE80;
  *(_DWORD *)(a1 + 51) = sub_15EE80;
  *(_DWORD *)(a1 + 59) = sub_15EE80;
  *(_DWORD *)(a1 + 63) = sub_15EE80;
  *(_DWORD *)(a1 + 67) = sub_15EE80;
  *(_DWORD *)(a1 + 71) = sub_15EE80;
  *(_DWORD *)(a1 + 75) = sub_15EE80;
  *(_DWORD *)(a1 + 79) = sub_15EE80;
  *(_DWORD *)(a1 + 83) = sub_15EE80;
  *(_DWORD *)(a1 + 87) = sub_15EE80;
  *(_DWORD *)(a1 + 91) = sub_15EE80;
  *(_DWORD *)(a1 + 95) = sub_15EE9C;
  *(_DWORD *)(a1 + 99) = sub_15EE80;
  *(_DWORD *)(a1 + 107) = sub_15EE80;
  *(_DWORD *)(a1 + 103) = sub_15EE80;
  *(_DWORD *)(a1 + 111) = sub_15EE80;
  *(_DWORD *)(a1 + 115) = sub_15EE80;
  result = dword_18ACE8;
  *(_DWORD *)(a1 + 119) = &off_15EEFC;
  dword_18ACE8 = a1;
  *(_DWORD *)(a1 + 6) = result;
  return result;
}
// 144906: using guessed type int atexit(_DWORD);
// 15EEFC: using guessed type _UNKNOWN *off_15EEFC;
// 18ACE8: using guessed type int dword_18ACE8;
// 18ACEC: using guessed type int dword_18ACEC;


//----- (0015F014) --------------------------------------------------------
int sub_15F014(int a1)
{
  int v2; // eax
  int *i; // ebx

  v2 = dword_18ACE8;
  for ( i = &dword_18ACE8; v2; v2 = *(_DWORD *)(v2 + 6) )
  {
    if ( v2 == a1 )
      break;
    i = (int *)(v2 + 6);
  }
  if ( v2 )
    *i = *(_DWORD *)(v2 + 6);
  return j__nfree(a1);
}
// 15E134: using guessed type int j__nfree(_DWORD);
// 18ACE8: using guessed type int dword_18ACE8;


//----- (0015F048) --------------------------------------------------------
int *sub_15F048()
{
  int *result; // eax

  sub_15EF24((int)&dword_1C9CC0);
  dword_1C9CCA = -1;
  dword_1C9CC0 = 0;
  dword_1C9CCE = -5;
  byte_1C9CD2 = -1;
  result = &dword_1C9CC0;
  word_1C9CC4 = 0;
  return result;
}
// 1C9CC0: using guessed type int dword_1C9CC0;
// 1C9CC4: using guessed type int16_t word_1C9CC4;
// 1C9CCA: using guessed type int dword_1C9CCA;
// 1C9CCE: using guessed type int dword_1C9CCE;
// 1C9CD2: using guessed type char byte_1C9CD2;


//----- (0015F090) --------------------------------------------------------
int sub_15F090()
{
  _DWORD v1[4]; // [esp+0h] [ebp-9Ch] BYREF
  int v2; // [esp+10h] [ebp-8Ch]
  int v3; // [esp+14h] [ebp-88h]
  int v4; // [esp+18h] [ebp-84h]
  int v5; // [esp+1Ch] [ebp-80h]
  int16_t v6; // [esp+20h] [ebp-7Ch]
  uint16_t v7; // [esp+22h] [ebp-7Ah]
  int16_t v8; // [esp+24h] [ebp-78h]
  int16_t v9; // [esp+26h] [ebp-76h]
  int16_t v10; // [esp+28h] [ebp-74h]
  int16_t v11; // [esp+2Ah] [ebp-72h]
  int16_t v12; // [esp+2Ch] [ebp-70h]
  int16_t v13; // [esp+2Eh] [ebp-6Eh]
  int16_t v14; // [esp+30h] [ebp-6Ch]
  int v15; // [esp+34h] [ebp-68h] BYREF
  char v16; // [esp+38h] [ebp-64h]
  char v17; // [esp+39h] [ebp-63h]
  int v18; // [esp+3Ch] [ebp-60h]
  _DWORD *v19; // [esp+48h] [ebp-54h]
  _DWORD v20[7]; // [esp+50h] [ebp-4Ch] BYREF
  _WORD v21[6]; // [esp+6Ch] [ebp-30h] BYREF
  int v22; // [esp+78h] [ebp-24h]
  int v23 = 0; // [esp+7Ch] [ebp-20h]
  _BYTE v24[28]; // [esp+80h] [ebp-1Ch] BYREF

  if ( dword_18ACF0 == -1 )
  {
    dword_18ACF0 = 0;
    segread(v21, 0xFFFF, 0);
    memset(v1, 0, sizeof(v1));
    v2 = 0;
    v3 = 0;
    v4 = 0;
    v5 = 49152;
    v6 = -1;
    v15 = 768;
    v7 = v21[0];
    v9 = 0;
    v10 = 0;
    v11 = 0;
    v14 = 0;
    v8 = v21[3];
    v13 = 0;
    v12 = v21[1];
    v17 = 0;
    v16 = 21;
    v21[0] = v21[2];
    v19 = v1;
    v18 = 0;
    int386x(49, &v15);
    v20[1] = v7;
    v20[0] = 2;
    int386(49, v20, v20);
    LOWORD(v23) = v20[0];
    v22 = v2 + 5;
    sub_15E3A8((int)v24, v2 + 5, (int)v20, (int)v21, v2 + 5, v20[0], 1);
    dword_18ACF0 = (v24[0] & 2) != 0;
  }
  return dword_18ACF0;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 144A4A: using guessed type int int386x(_DWORD, _DWORD);
// 153EAF: using guessed type int segread(_DWORD, _DWORD, _DWORD);
// 18ACF0: using guessed type int dword_18ACF0;


//----- (0015F1E0) --------------------------------------------------------
int sub_15F1E0()
{
  uint8_t v1[40]; // [esp+0h] [ebp-28h] BYREF

  if ( dword_18ACF4 >= 0 )
    return dword_18ACF4;
  *(_DWORD *)v1 = 5632;
  int386(47, v1, v1);
  dword_18ACF4 = v1[0] && v1[0] != 128 && v1[0] != 1 && v1[0] != 255;
  return dword_18ACF4;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18ACF4: using guessed type int dword_18ACF4;


//----- (0015F248) --------------------------------------------------------
int sub_15F248()
{
  uint16_t v1[4]; // [esp+0h] [ebp-30h] BYREF
  char v2; // [esp+8h] [ebp-28h]
  char v3; // [esp+9h] [ebp-27h]
  char v4; // [esp+Ch] [ebp-24h]
  char v5; // [esp+Dh] [ebp-23h]

  if ( dword_18ACFC == -1 )
  {
    v1[0] = 12289;
    int386(33, v1, v1);
    dword_18ACFC = LOBYTE(v1[0]) == 20;
  }
  if ( dword_18ACFC )
    return 0;
  if ( dword_18ACF8 == -1 )
  {
    v3 = 68;
    v5 = 83;
    *(_DWORD *)v1 = 11009;
    v2 = 69;
    v4 = 81;
    int386(33, v1, v1);
    dword_18ACF8 = v1[0] == 11009;
  }
  return dword_18ACF8;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 18ACF8: using guessed type int dword_18ACF8;
// 18ACFC: using guessed type int dword_18ACFC;


//----- (0015F300) --------------------------------------------------------
int sub_15F300()
{
  int result; // eax
  _DWORD v1[9]; // [esp+0h] [ebp-24h] BYREF

  result = sub_15F1E0();
  if ( result )
  {
    v1[0] = 5760;
    return int386(47, v1, v1);
  }
  return result;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (0015F32C) --------------------------------------------------------
int sub_15F32C()
{
  int result; // eax
  _DWORD v1[9]; // [esp+0h] [ebp-24h] BYREF

  result = sub_15F248();
  if ( result )
  {
    v1[0] = 4096;
    return int386(21, v1, v1);
  }
  return result;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (0015F360) --------------------------------------------------------
int sub_15F360(int a1, int a2, int (*a3)(_BYTE *, _DWORD))
{
  int v3; // edi
  char v4; // bl
  int v5; // esi
  int64_t v6; // rax
  _BYTE v8[88]; // [esp+0h] [ebp-5Ch] BYREF   /* wave 183: grown to the stack slot (was [84]) */
  int (*v9)(_BYTE *, _DWORD); // [esp+54h] [ebp-8h]
  int v10; // [esp+58h] [ebp-4h]

  v10 = a1;
  v9 = a3;
  v3 = sub_168549(*(_DWORD *)(a2 + 14) + 3);
  v4 = sub_168549(*(_DWORD *)(a2 + 14) + 4);
  v5 = sub_163800(*(_DWORD *)(a2 + 14), 8);
  if ( !v5 )
    v5 = 115201;
  v6 = sprintf(
         v8,
         "COM%02d: %6ld,%c,%1d,%1d  DTR: %c  RTS: %c  OUT1: %c  OUT2: %c  LOOP: %c",
         v10 + 1,
         115200 / v5,
         (uint8_t)byte_17C8D0[(v3 >> 3) & 7],
         (v3 & 3u) + 5,
         ((v3 >> 2) & 1u) + 1,
         (unsigned int)((v4 & 1) != 0) + 48,
         (unsigned int)((v4 & 2) != 0) + 48,
         (unsigned int)((v4 & 4) != 0) + 48,
         (unsigned int)((v4 & 8) != 0) + 48,
         (unsigned int)((v4 & 0x10) != 0) + 48);
  return v9(v8, HIDWORD(v6));
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);


//----- (0015F448) --------------------------------------------------------
int sub_15F448(int a1, int (*a2)(_BYTE *))
{
  int v2; // edx
  int v3; // edx
  int v4; // ecx
  int v5; // ebx
  int v6; // ebx
  int v8; // [esp-8h] [ebp-60h]
  _BYTE v9[84]; // [esp+0h] [ebp-58h] BYREF
  int (*v10)(_BYTE *); // [esp+54h] [ebp-4h]

  v10 = a2;
  v2 = *(_DWORD *)(a1 + 26);
  if ( v2 < 8 || v2 >= 16 )
  {
    v4 = *(_DWORD *)(a1 + 26);
    if ( v4 < 112 || v4 >= 120 )
      v3 = -1;
    else
      v3 = v4 - 104;
  }
  else
  {
    v3 = v2 - 8;
  }
  if ( *(_DWORD *)(a1 + 50) )
    v5 = 89;
  else
    v5 = 78;
  v8 = v5;
  if ( *(_DWORD *)(a1 + 46) )
    v6 = 89;
  else
    v6 = 78;
  sprintf(
    v9,
    "Uart at: %04x  IRQ%-2d  Int. no.: %-2d  Is16550: %c  UseTXFifo: %c  Trigger Level: %2d",
    *(_DWORD *)(a1 + 14),
    v3,
    *(_DWORD *)(a1 + 26),
    v6,
    v8,
    *(_DWORD *)(a1 + 54));
  return v10(v9);
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);


//----- (0015F4D4) --------------------------------------------------------
int sub_15F4D4(int a1, int a2, int (*a3)(_BYTE *, _DWORD))
{
  int v4; // eax
  int v5; // esi
  int v6; // eax
  int v7; // eax
  int v8; // ebx
  int64_t v9; // rax
  _BYTE v11[84]; // [esp+0h] [ebp-70h] BYREF
  int v12; // [esp+54h] [ebp-1Ch]
  int v13 = 0; // [esp+58h] [ebp-18h]
  int (*v14)(_BYTE *, _DWORD); // [esp+5Ch] [ebp-14h]
  _BYTE v15[16]; // [esp+60h] [ebp-10h] BYREF

  v14 = a3;
  v12 = *(_DWORD *)a1;
  LOWORD(v13) = *(_WORD *)(a1 + 4);
  v4 = *(_DWORD *)(a2 + 22);
  v12 += 58;
  v5 = v12 + v4;
  sub_15E3A8((int)v15, a2, v12, a1, v12 + v4, v13, 1);
  v6 = *(_DWORD *)(a2 + 18) - *(_DWORD *)(a2 + 22);
  v12 = v5;
  v7 = v6 + (v6 < 0 ? 0x400 : 0);
  if ( v7 )
    v8 = v15[0];
  else
    v8 = -8;
  v9 = sprintf(
         v11,
         "Buffer at: %04x:%08x  Head: %4d  Tail: %4d  Count: %4d  Peek: %3d",
         *(uint16_t *)(a1 + 4),
         *(_DWORD *)a1 + 58,
         *(_DWORD *)(a2 + 18),
         *(_DWORD *)(a2 + 22),
         v7,
         v8);
  return v14(v11, HIDWORD(v9));
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);


//----- (0015F568) --------------------------------------------------------
int sub_15F568(int a1, int (*a2)(_BYTE *))
{
  int v2; // ebx
  int v3; // edx
  _BYTE v5[84]; // [esp+0h] [ebp-58h] BYREF
  int (*v6)(_BYTE *); // [esp+54h] [ebp-4h]

  v2 = a1;
  v6 = a2;
  v3 = VCALL(a1 + 103, int (*)(void))();
  LOBYTE(v2) = VCALL(v2 + 107, int (*)(int, int))(v2, v3);
  sprintf(
    v5,
    "DSR: %c  CTS: %c  CD: %c  RI: %c  PE: %c  FE: %c  BREAK: %c OE: %c",
    ((v3 & 0x20) != 0) + 48,
    ((v3 & 0x10) != 0) + 48,
    ((v3 & 0x80u) != 0) + 48,
    ((v3 & 0x40) != 0) + 48,
    ((v2 & 4) != 0) + 48,
    ((v2 & 8) != 0) + 48,
    ((v2 & 0x10) != 0) + 48,
    ((v2 & 2) != 0) + 48);
  return v6(v5);
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);


//----- (0015F614) --------------------------------------------------------
int sub_15F614(int a1, int (*a2)(_BYTE *))
{
  int v2; // edx
  int v3; // edx
  int v4; // edx
  int v5; // edx
  int v6; // eax
  int v8; // [esp-Ch] [ebp-64h]
  int v9; // [esp-8h] [ebp-60h]
  int v10; // [esp-4h] [ebp-5Ch]
  _BYTE v11[84]; // [esp+0h] [ebp-58h] BYREF
  int (*v12)(_BYTE *); // [esp+54h] [ebp-4h]

  v12 = a2;
  if ( *(_DWORD *)(a1 + 42) )
    v2 = 89;
  else
    v2 = 78;
  v10 = v2;
  if ( (*(_BYTE *)(a1 + 38) & 0x20) != 0 )
    v3 = 89;
  else
    v3 = 78;
  v9 = v3;
  if ( (*(_BYTE *)(a1 + 34) & 1) != 0 )
    v4 = 89;
  else
    v4 = 78;
  v8 = v4;
  if ( (*(_BYTE *)(a1 + 38) & 0x10) != 0 )
    v5 = 89;
  else
    v5 = 78;
  if ( (*(_BYTE *)(a1 + 34) & 2) != 0 )
    v6 = 89;
  else
    v6 = 78;
  sprintf(v11, "Handshaking:  RTS: %c  CTS: %c  DTR: %c  DSR: %c  Blocking: %c", v6, v5, v8, v9, v10);
  return v12(v11);
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);


//----- (0015F6A0) --------------------------------------------------------
int sub_15F6A0(int a1, int a2, int (*a3)(_BYTE *))
{
  _BYTE v4[84]; // [esp+0h] [ebp-60h] BYREF
  int (*v5)(_BYTE *); // [esp+54h] [ebp-Ch]

  v5 = a3;
  sprintf(
    v4,
    "Fast port: %04x:%04x  Fast id: %04x  Next port: %04x:%04x  Next real: %04x:%04x",
    *(uint16_t *)(a1 + 4),
    *(_DWORD *)a1,
    *(_DWORD *)(a2 + 10),
    *(uint16_t *)(a2 + 4),
    *(_DWORD *)a2,
    *(uint16_t *)(a2 + 8),
    *(uint16_t *)(a2 + 6));
  return v5(v4);
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);


//----- (0015F6F4) --------------------------------------------------------
int sub_15F6F4(int a1, int (*a2)(_BYTE *))
{
  int v3; // eax
  int v5; // [esp-Ch] [ebp-68h]
  int v6; // [esp-8h] [ebp-64h]
  int v7; // [esp-4h] [ebp-60h]
  _BYTE v8[84]; // [esp+0h] [ebp-5Ch] BYREF
  int (*v9)(_BYTE *); // [esp+54h] [ebp-8h]

  v9 = a2;
  v7 = VCALL(a1 + 75, int (*)(void))();
  v6 = VCALL(a1 + 79, int (*)(int))(a1);
  v5 = VCALL(a1 + 67, int (*)(int))(a1);
  v3 = VCALL(a1 + 71, int (*)(int))(a1);
  sprintf(
    v8,
    "Status: %6d  TXUsed: %5ld  TXFree: %5ld  RXUsed: %5ld  RXFree: %5ld  ",
    *(_DWORD *)(a1 + 14),
    v3,
    v5,
    v6,
    v7);
  return v9(v8);
}
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);


//----- (0015F738) --------------------------------------------------------
int sub_15F738(int a1, void (*a2)(_BYTE *, _DWORD), int a3, int a4)
{
  int64_t v4; // rax
  int64_t v5; // rax
  int64_t v6; // rax
  int64_t v7; // rax
  _BYTE v9[84]; // [esp+0h] [ebp-B4h] BYREF
  int v10; // [esp+54h] [ebp-60h] BYREF
  uint16_t v11; // [esp+58h] [ebp-5Ch]
  uint16_t v12; // [esp+5Ah] [ebp-5Ah]
  uint16_t v13; // [esp+5Ch] [ebp-58h]
  int v14; // [esp+5Eh] [ebp-56h]
  uint16_t v15; // [esp+62h] [ebp-52h]
  uint16_t v16; // [esp+64h] [ebp-50h]
  uint16_t v17; // [esp+66h] [ebp-4Eh]
  int v18; // [esp+68h] [ebp-4Ch]
  uint16_t v19; // [esp+6Ch] [ebp-48h]
  uint16_t v20; // [esp+6Eh] [ebp-46h]
  uint16_t v21; // [esp+70h] [ebp-44h]
  int v22; // [esp+7Ah] [ebp-3Ah]
  int v23; // [esp+7Eh] [ebp-36h]
  int v24; // [esp+82h] [ebp-32h]
  int v25; // [esp+8Ah] [ebp-2Ah]
  int v26; // [esp+8Eh] [ebp-26h]
  unsigned int v27; // [esp+94h] [ebp-20h] BYREF
  int v28; // [esp+98h] [ebp-1Ch]
  void (*v29)(_BYTE *, _DWORD); // [esp+9Ch] [ebp-18h]

  v29 = a2;
  sub_15E918(*(_DWORD *)(a1 + 26), (int)&v27);
  sub_15E3A8((int)&v10, v28, v27, a4, v27, v28, 62);
  v4 = sprintf(
         v9,
         "8259: %02x  Sec 8259: %02x  8259 bit: %04x Int count: %04x  Real count: %04x",
         v23,
         v24,
         v22,
         v25,
         v26);
  v29(v9, HIDWORD(v4));
  v5 = sprintf(v9, "Saved vector: %04x:%08x  Handler: %04x:%08x  Data: %04x:%08x", v10, v11, v15, v14, v19, v18);
  v29(v9, HIDWORD(v5));
  v6 = sprintf(
         v9,
         "Saved real vector: %04x:%04x  Real handler: %04x:%04x  Real data: %04x:%04x",
         v13,
         v12,
         v17,
         v16,
         v21,
         v20);
  v29(v9, HIDWORD(v6));
  v7 = sprintf(v9, "Interrupt 1B count: %08x  Interrupt 23 count: %08x", dword_18AD70, dword_18AD6C);
  return ((int (*)(_BYTE *, _DWORD))v29)(v9, HIDWORD(v7));
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 18AD6C: using guessed type int dword_18AD6C;
// 18AD70: using guessed type int dword_18AD70;


//----- (0015F884) --------------------------------------------------------
int sub_15F884(int *a1, int (*a2)(_BYTE *), int a3, int a4)
{
  int (*v5)(_BYTE *); // ebx
  int (*v6)(_BYTE *); // ebx
  int (*v7)(_BYTE *); // ebx
  _BYTE v9[60]; // [esp+0h] [ebp-4Ch] BYREF
  int (*v10)(_BYTE *); // [esp+3Ch] [ebp-10h]

  v10 = a2;
  sub_168545();
  sub_15E3A8((int)v9, a1[1], *a1, a4, *a1, a1[1], 58);
  sub_168541();
  v5 = v10;
  v10(&aD_15[1]);
  ((void (*)(char *, _BYTE *, int (*)(_BYTE *)))v10)(&aVecportTypeGre[3], v9, v5);
  sub_15F360(*(int *)((char *)a1 + 10), (int)v9, (int (*)(_BYTE *, _DWORD))v5);
  v6 = v10;
  sub_15F448((int)v9, v10);
  sub_15F4D4((int)a1, (int)v9, (int (*)(_BYTE *, _DWORD))v6);
  sub_15F568((int)a1, v10);
  sub_15F614((int)v9, v10);
  v7 = v10;
  sub_15F6F4((int)a1, v10);
  sub_15F6A0((int)a1, (int)v9, v7);
  sub_15F738((int)v9, (void (*)(_BYTE *, _DWORD))v10, (int)v7, a4);
  return 0;
}


//----- (001606F8) --------------------------------------------------------
int sub_1606F8(int a1, _BYTE *a2, int *a3)
{
  int v3; // eax
  int result; // eax

  do
  {
    v3 = *a3++;
    result = v3 ^ 0x8000;
    *a2++ = BYTE1(result);
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160709) --------------------------------------------------------
int sub_160709(int a1, _BYTE *a2, int *a3)
{
  int result; // eax

  do
  {
    result = *a3++;
    *a2++ = BYTE1(result);
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160715) --------------------------------------------------------
int sub_160715(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    result = v3 ^ 0x8000;
    BYTE1(v4) ^= 0x80u;
    LOBYTE(v4) = BYTE1(result);
    *a2++ = v4;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160734) --------------------------------------------------------
int sub_160734(int a1, _WORD *a2, int *a3)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    LOBYTE(v4) = BYTE1(result);
    *a2++ = v4;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160748) --------------------------------------------------------
char sub_160748(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int16_t v5; // ax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    HIBYTE(v5) = BYTE1(v3) ^ 0x80;
    LOBYTE(v5) = (uint16_t)(v4 ^ 0x8000) >> 8;
    *a2++ = v5;
    --a1;
  }
  while ( a1 );
  return v5;
}


//----- (00160767) --------------------------------------------------------
char sub_160767(int a1, _WORD *a2, int *a3)
{
  int v3; // edx
  int v4; // eax

  do
  {
    v4 = *a3;
    v3 = a3[1];
    a3 += 2;
    LOBYTE(v4) = BYTE1(v3);
    *a2++ = v4;
    --a1;
  }
  while ( a1 );
  return v4;
}


//----- (0016077B) --------------------------------------------------------
int sub_16077B(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    result = v4 ^ 0x8000;
    *a3 = BYTE1(result);
    *a2 = (uint16_t)(v5 ^ 0x8000) >> 8;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160798) --------------------------------------------------------
int sub_160798(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    *a3 = BYTE1(result);
    *a2 = BYTE1(v5);
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001607AA) --------------------------------------------------------
int sub_1607AA(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    result = v4 ^ 0x8000;
    *a3 = (uint16_t)(v5 ^ 0x8000) >> 8;
    *a2 = BYTE1(result);
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001607C7) --------------------------------------------------------
int sub_1607C7(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    *a3 = BYTE1(v5);
    *a2 = BYTE1(result);
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001607D9) --------------------------------------------------------
int sub_1607D9(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int result; // eax

  do
  {
    v3 = *a3++;
    result = v3 ^ 0x8000;
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001607ED) --------------------------------------------------------
int sub_1607ED(int a1, _WORD *a2, int *a3)
{
  int result; // eax

  do
  {
    result = *a3++;
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001607FC) --------------------------------------------------------
int16_t sub_1607FC(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int16_t result; // ax
  char v5; // t0

  do
  {
    v3 = *a3++;
    LOWORD(v3) = v3 ^ 0x8000;
    v5 = v3;
    LOBYTE(result) = BYTE1(v3);
    HIBYTE(result) = v5;
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160812) --------------------------------------------------------
int16_t sub_160812(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int16_t result; // ax
  char v5; // t0

  do
  {
    v3 = *a3++;
    v5 = v3;
    LOBYTE(result) = BYTE1(v3);
    HIBYTE(result) = v5;
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160823) --------------------------------------------------------
int sub_160823(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    result = v3 ^ 0x8000;
    *a2 = result;
    a2[1] = v4 ^ 0x8000;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160844) --------------------------------------------------------
int sub_160844(int a1, _WORD *a2, int *a3)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    *a2 = result;
    a2[1] = v4;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (0016085A) --------------------------------------------------------
int sub_16085A(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    result = v3 ^ 0x8000;
    *a2 = v4 ^ 0x8000;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (0016087B) --------------------------------------------------------
int sub_16087B(int a1, _WORD *a2, int *a3)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    *a2 = v4;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160891) --------------------------------------------------------
int sub_160891(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax
  char v6; // t0
  char v7; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    result = v3 ^ 0x8000;
    LOWORD(v4) = v4 ^ 0x8000;
    v6 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v6;
    v7 = v4;
    LOBYTE(v4) = BYTE1(v4);
    BYTE1(v4) = v7;
    *a2 = result;
    a2[1] = v4;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001608B6) --------------------------------------------------------
int sub_1608B6(int a1, _WORD *a2, int *a3)
{
  int v3; // edx
  int result; // eax
  char v5; // t0
  char v6; // t1

  do
  {
    result = *a3;
    v3 = a3[1];
    a3 += 2;
    v5 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v5;
    v6 = v3;
    LOBYTE(v3) = BYTE1(v3);
    BYTE1(v3) = v6;
    *a2 = result;
    a2[1] = v3;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001608D0) --------------------------------------------------------
int sub_1608D0(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax
  char v6; // t0
  char v7; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    result = v3 ^ 0x8000;
    LOWORD(v4) = v4 ^ 0x8000;
    v6 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v6;
    v7 = v4;
    LOBYTE(v4) = BYTE1(v4);
    BYTE1(v4) = v7;
    *a2 = v4;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001608F5) --------------------------------------------------------
int sub_1608F5(int a1, _WORD *a2, int *a3)
{
  int v3; // edx
  int result; // eax
  char v5; // t0
  char v6; // t1

  do
  {
    result = *a3;
    v3 = a3[1];
    a3 += 2;
    v5 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v5;
    v6 = v3;
    LOBYTE(v3) = BYTE1(v3);
    BYTE1(v3) = v6;
    *a2 = v3;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (0016090F) --------------------------------------------------------
int sub_16090F(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    result = v4 ^ 0x8000;
    *a3 = result;
    *a2 = v5 ^ 0x8000;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160932) --------------------------------------------------------
int sub_160932(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    *a3 = result;
    *a2 = v5;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (0016094A) --------------------------------------------------------
int sub_16094A(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    result = v4 ^ 0x8000;
    *a3 = v5 ^ 0x8000;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (0016096D) --------------------------------------------------------
int sub_16096D(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    *a3 = v5;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160985) --------------------------------------------------------
int sub_160985(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax
  char v7; // t0
  char v8; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    result = v4 ^ 0x8000;
    LOWORD(v5) = v5 ^ 0x8000;
    v7 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v7;
    v8 = v5;
    LOBYTE(v5) = BYTE1(v5);
    BYTE1(v5) = v8;
    *a3 = result;
    *a2 = v5;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001609AC) --------------------------------------------------------
int sub_1609AC(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // edx
  int result; // eax
  char v6; // t0
  char v7; // t1

  do
  {
    result = *a4;
    v4 = a4[1];
    a4 += 2;
    v6 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v6;
    v7 = v4;
    LOBYTE(v4) = BYTE1(v4);
    BYTE1(v4) = v7;
    *a3 = result;
    *a2 = v4;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001609C8) --------------------------------------------------------
int sub_1609C8(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax
  char v7; // t0
  char v8; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    result = v4 ^ 0x8000;
    LOWORD(v5) = v5 ^ 0x8000;
    v7 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v7;
    v8 = v5;
    LOBYTE(v5) = BYTE1(v5);
    BYTE1(v5) = v8;
    *a3 = v5;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001609EF) --------------------------------------------------------
int sub_1609EF(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // edx
  int result; // eax
  char v6; // t0
  char v7; // t1

  do
  {
    result = *a4;
    v4 = a4[1];
    a4 += 2;
    v6 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v6;
    v7 = v4;
    LOBYTE(v4) = BYTE1(v4);
    BYTE1(v4) = v7;
    *a3 = v4;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160A0B) --------------------------------------------------------
int sub_160A0B(int a1, _BYTE *a2, int *a3)
{
  int v3; // eax
  int result; // eax

  do
  {
    v3 = *a3++;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    result = v3 ^ 0x8000;
    *a2++ = BYTE1(result);
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160A38) --------------------------------------------------------
int sub_160A38(int a1, _BYTE *a2, int *a3)
{
  int result; // eax

  do
  {
    result = *a3++;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    *a2++ = BYTE1(result);
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160A60) --------------------------------------------------------
int sub_160A60(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax
  int16_t v6; // dx

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      BYTE1(v4) = 127;
    }
    else if ( v4 < -32768 )
    {
      BYTE1(v4) = 0x80;
    }
    result = v3 ^ 0x8000;
    HIBYTE(v6) = BYTE1(v4) ^ 0x80;
    LOBYTE(v6) = BYTE1(result);
    *a2++ = v6;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160AB9) --------------------------------------------------------
int sub_160AB9(int a1, _WORD *a2, int *a3)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      BYTE1(v4) = 127;
    }
    else if ( v4 < -32768 )
    {
      BYTE1(v4) = 0x80;
    }
    LOBYTE(v4) = BYTE1(result);
    *a2++ = v4;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160B07) --------------------------------------------------------
char sub_160B07(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int16_t v5; // ax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      BYTE1(v3) = 127;
    }
    else if ( v3 < -32768 )
    {
      BYTE1(v3) = 0x80;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    HIBYTE(v5) = BYTE1(v3) ^ 0x80;
    LOBYTE(v5) = (uint16_t)(v4 ^ 0x8000) >> 8;
    *a2++ = v5;
    --a1;
  }
  while ( a1 );
  return v5;
}


//----- (00160B60) --------------------------------------------------------
char sub_160B60(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      BYTE1(v3) = 127;
    }
    else if ( v3 < -32768 )
    {
      BYTE1(v3) = 0x80;
    }
    if ( v4 > 0x7FFF )
    {
      BYTE1(v4) = 127;
    }
    else if ( v4 < -32768 )
    {
      BYTE1(v4) = 0x80;
    }
    LOBYTE(v3) = BYTE1(v4);
    *a2++ = v3;
    --a1;
  }
  while ( a1 );
  return v3;
}


//----- (00160BAE) --------------------------------------------------------
int sub_160BAE(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      v4 = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      v4 = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    result = v4 ^ 0x8000;
    *a3 = BYTE1(result);
    *a2 = (uint16_t)(v5 ^ 0x8000) >> 8;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160C05) --------------------------------------------------------
int sub_160C05(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      BYTE1(v5) = 127;
    }
    else if ( v5 < -32768 )
    {
      BYTE1(v5) = 0x80;
    }
    *a3 = BYTE1(result);
    *a2 = BYTE1(v5);
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160C51) --------------------------------------------------------
int sub_160C51(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      v4 = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      v4 = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    result = v4 ^ 0x8000;
    *a3 = (uint16_t)(v5 ^ 0x8000) >> 8;
    *a2 = BYTE1(result);
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160CA8) --------------------------------------------------------
int sub_160CA8(int a1, _BYTE *a2, _BYTE *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      BYTE1(v5) = 127;
    }
    else if ( v5 < -32768 )
    {
      BYTE1(v5) = 0x80;
    }
    *a3 = BYTE1(v5);
    *a2 = BYTE1(result);
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160CF4) --------------------------------------------------------
int sub_160CF4(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int result; // eax

  do
  {
    v3 = *a3++;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    result = v3 ^ 0x8000;
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160D24) --------------------------------------------------------
int sub_160D24(int a1, _WORD *a2, int *a3)
{
  int result; // eax

  do
  {
    result = *a3++;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160D4F) --------------------------------------------------------
int16_t sub_160D4F(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int16_t v4; // ax
  int16_t result; // ax
  char v6; // t0

  do
  {
    v3 = *a3++;
    if ( v3 > 0x7FFF )
    {
      LOWORD(v3) = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      LOWORD(v3) = 0x8000;
    }
    v4 = v3 ^ 0x8000;
    v6 = v4;
    LOBYTE(result) = HIBYTE(v4);
    HIBYTE(result) = v6;
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160D81) --------------------------------------------------------
int16_t sub_160D81(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int16_t result; // ax
  char v5; // t0

  do
  {
    v3 = *a3++;
    if ( v3 > 0x7FFF )
    {
      LOWORD(v3) = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      LOWORD(v3) = 0x8000;
    }
    v5 = v3;
    LOBYTE(result) = BYTE1(v3);
    HIBYTE(result) = v5;
    *a2++ = result;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160DAE) --------------------------------------------------------
int sub_160DAE(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    result = v3 ^ 0x8000;
    *a2 = result;
    a2[1] = v4 ^ 0x8000;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160E09) --------------------------------------------------------
int sub_160E09(int a1, _WORD *a2, int *a3)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    *a2 = result;
    a2[1] = v4;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160E59) --------------------------------------------------------
int sub_160E59(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int result; // eax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    result = v3 ^ 0x8000;
    *a2 = v4 ^ 0x8000;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160EB4) --------------------------------------------------------
int sub_160EB4(int a1, _WORD *a2, int *a3)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    *a2 = v4;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160F04) --------------------------------------------------------
int sub_160F04(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int16_t v5; // dx
  int result; // eax
  char v7; // t0
  char v8; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    result = v3 ^ 0x8000;
    v5 = v4 ^ 0x8000;
    v7 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v7;
    v8 = v5;
    LOBYTE(v5) = HIBYTE(v5);
    HIBYTE(v5) = v8;
    *a2 = result;
    a2[1] = v5;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160F63) --------------------------------------------------------
int16_t sub_160F63(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int16_t result; // ax
  char v6; // t0
  int16_t v7; // dx
  char v8; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      LOWORD(v3) = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      LOWORD(v3) = 0x8000;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    v6 = v3;
    LOBYTE(result) = BYTE1(v3);
    HIBYTE(result) = v6;
    v8 = v4;
    LOBYTE(v7) = BYTE1(v4);
    HIBYTE(v7) = v8;
    *a2 = result;
    a2[1] = v7;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00160FB7) --------------------------------------------------------
int sub_160FB7(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int16_t v5; // dx
  int result; // eax
  char v7; // t0
  char v8; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    result = v3 ^ 0x8000;
    v5 = v4 ^ 0x8000;
    v7 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v7;
    v8 = v5;
    LOBYTE(v5) = HIBYTE(v5);
    HIBYTE(v5) = v8;
    *a2 = v5;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00161016) --------------------------------------------------------
int16_t sub_161016(int a1, _WORD *a2, int *a3)
{
  int v3; // eax
  int v4; // edx
  int16_t result; // ax
  char v6; // t0
  int16_t v7; // dx
  char v8; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      LOWORD(v3) = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      LOWORD(v3) = 0x8000;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    v6 = v3;
    LOBYTE(result) = BYTE1(v3);
    HIBYTE(result) = v6;
    v8 = v4;
    LOBYTE(v7) = BYTE1(v4);
    HIBYTE(v7) = v8;
    *a2 = v7;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (0016106A) --------------------------------------------------------
int sub_16106A(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      v4 = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      v4 = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    result = v4 ^ 0x8000;
    *a3 = result;
    *a2 = v5 ^ 0x8000;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001610C7) --------------------------------------------------------
int sub_1610C7(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    *a3 = result;
    *a2 = v5;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00161119) --------------------------------------------------------
int sub_161119(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int result; // eax

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      v4 = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      v4 = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    result = v4 ^ 0x8000;
    *a3 = v5 ^ 0x8000;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00161176) --------------------------------------------------------
int sub_161176(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    *a3 = v5;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001611C8) --------------------------------------------------------
int sub_1611C8(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int16_t v6; // dx
  int result; // eax
  char v8; // t0
  char v9; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      v4 = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      v4 = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    result = v4 ^ 0x8000;
    v6 = v5 ^ 0x8000;
    v8 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v8;
    v9 = v6;
    LOBYTE(v6) = HIBYTE(v6);
    HIBYTE(v6) = v9;
    *a3 = result;
    *a2 = v6;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00161229) --------------------------------------------------------
int16_t sub_161229(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int16_t result; // ax
  char v7; // t0
  int16_t v8; // dx
  char v9; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    v7 = v4;
    LOBYTE(result) = BYTE1(v4);
    HIBYTE(result) = v7;
    v9 = v5;
    LOBYTE(v8) = BYTE1(v5);
    HIBYTE(v8) = v9;
    *a3 = result;
    *a2 = v8;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (0016127F) --------------------------------------------------------
int sub_16127F(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int16_t v6; // dx
  int result; // eax
  char v8; // t0
  char v9; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      v4 = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      v4 = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    result = v4 ^ 0x8000;
    v6 = v5 ^ 0x8000;
    v8 = result;
    LOBYTE(result) = BYTE1(result);
    BYTE1(result) = v8;
    v9 = v6;
    LOBYTE(v6) = HIBYTE(v6);
    HIBYTE(v6) = v9;
    *a3 = v6;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (001612E0) --------------------------------------------------------
int16_t sub_1612E0(int a1, _WORD *a2, _WORD *a3, int *a4)
{
  int v4; // eax
  int v5; // edx
  int16_t result; // ax
  char v7; // t0
  int16_t v8; // dx
  char v9; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    v7 = v4;
    LOBYTE(result) = BYTE1(v4);
    HIBYTE(result) = v7;
    v9 = v5;
    LOBYTE(v8) = BYTE1(v5);
    HIBYTE(v8) = v9;
    *a3 = v8;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 );
  return result;
}


//----- (00161336) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161336: eax, edi, esi
int sub_161336(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        _BYTE *a3)
{
  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *a3;
    result ^= 0x8000u;
    ++a3;
    *a2++ += (int16_t)result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161357) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161357: eax, edi, esi
int sub_161357(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        _BYTE *a3)
{
  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *a3;
    result ^= 0x8000u;
    ++a3;
    *a2 += (int16_t)result;
    a2[1] += (int16_t)result;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (0016137B) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16137B: eax, edi, esi
int sub_16137B(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        _BYTE *a3)
{
  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *a3;
    result ^= 0x8000u;
    a3 += 2;
    *a2++ += (int16_t)result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001613A7) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1613A7: eax, ebx, edi, esi
int sub_1613A7(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int a2,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a2) = a4[1];
    result ^= 0x8000u;
    a2 ^= 0x8000u;
    a4 += 2;
    *a3 += (int16_t)result;
    a3[1] += (int16_t)a2;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001613D9) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1613D9: eax, edi, esi
int sub_1613D9(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        unsigned int a3)
{
  do
  {
    if ( a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *(_BYTE *)(a3 + 1);
    result ^= 0x8000u;
    a3 += 2;
    *a2++ += (int16_t)result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161405) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161405: eax, ebx, edi, esi
int sub_161405(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int a2,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a2) = *a4;
    BYTE1(result) = a4[1];
    result ^= 0x8000u;
    a2 ^= 0x8000u;
    a4 += 2;
    *a3 += (int16_t)result;
    a3[1] += (int16_t)a2;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161437) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161437: edi, esi
int16_t sub_161437(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        _WORD *a2)
{
  int16_t result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2++ ^ 0x8000;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (0016145B) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16145B: edi, esi
int16_t sub_16145B(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        _WORD *a2)
{
  int16_t result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2++ ^ 0x8000;
    *a1 += result;
    a1[1] += result;
    a1 += 2;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161482) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161482: edi, esi
int16_t sub_161482(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        _WORD *a2)
{
  int16_t result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2 ^ 0x8000;
    a2 += 2;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001614B0) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1614B0: edi, esi
int16_t sub_1614B0(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        _WORD *a2)
{
  int16_t result; // ax
  int16_t v3; // bx

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2 ^ 0x8000;
    v3 = a2[1] ^ 0x8000;
    a2 += 2;
    *a1 += result;
    a1[1] += v3;
    a1 += 2;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001614E4) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1614E4: edi, esi
int16_t sub_1614E4(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        unsigned int a2)
{
  int16_t result; // ax

  do
  {
    if ( a2 >= dword_18AD30 )
      break;
    result = *(_WORD *)(a2 + 2) ^ 0x8000;
    a2 += 4;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161512) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161512: edi, esi
int16_t sub_161512(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        _WORD *a2)
{
  int16_t result; // ax
  int16_t v3; // bx

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = a2[1] ^ 0x8000;
    v3 = *a2 ^ 0x8000;
    a2 += 2;
    *a1 += result;
    a1[1] += v3;
    a1 += 2;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161546) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161546: eax, edi, esi
int16_t sub_161546(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        _BYTE *a3)
{
  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *a3++;
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161562) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161562: eax, edi, esi
int16_t sub_161562(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        _BYTE *a3)
{
  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *a3++;
    *a2 += result;
    a2[1] += result;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161581) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161581: eax, edi, esi
int16_t sub_161581(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        _BYTE *a3)
{
  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *a3;
    a3 += 2;
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001615A2) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1615A2: eax, ebx, edi, esi
int16_t sub_1615A2(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int a2,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a2) = a4[1];
    a4 += 2;
    *a3 += result;
    a3[1] += (int16_t)a2;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001615C9) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1615C9: eax, edi, esi
int16_t sub_1615C9(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a2,
        unsigned int a3)
{
  do
  {
    if ( a3 >= dword_18AD30 )
      break;
    BYTE1(result) = *(_BYTE *)(a3 + 1);
    a3 += 2;
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001615EA) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1615EA: eax, ebx, edi, esi
int16_t sub_1615EA(
        int result,
        int mix_edx,
        unsigned int mix_ecx,
        int a2,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a2) = *a4;
    BYTE1(result) = a4[1];
    a4 += 2;
    *a3 += result;
    a3[1] += (int16_t)a2;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161611) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161611: edi, esi
int16_t sub_161611(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        int16_t *a2)
{
  int16_t result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2++;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161630) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161630: edi, esi
int16_t sub_161630(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        int16_t *a2)
{
  int16_t result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2++;
    *a1 += result;
    a1[1] += result;
    a1 += 2;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161652) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161652: edi, esi
int16_t sub_161652(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        int16_t *a2)
{
  int16_t result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2;
    a2 += 2;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161675) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161675: edi, esi
int16_t sub_161675(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        int16_t *a2)
{
  int16_t result; // ax
  int16_t v3; // bx

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    result = *a2;
    v3 = a2[1];
    a2 += 2;
    *a1 += result;
    a1[1] += v3;
    a1 += 2;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (0016169E) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16169E: edi, esi
int16_t sub_16169E(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        unsigned int a2)
{
  int16_t result; // ax

  do
  {
    if ( a2 >= dword_18AD30 )
      break;
    result = *(_WORD *)(a2 + 2);
    a2 += 4;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001616C1) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1616C1: edi, esi
int16_t sub_1616C1(
        int mix_eax,
        int mix_edx,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a1,
        int16_t *a2)
{
  int16_t v2; // bx
  int16_t result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_18AD30 )
      break;
    v2 = *a2;
    result = a2[1];
    a2 += 2;
    *a1 += result;
    a1[1] += v2;
    a1 += 2;
  }
  while ( (unsigned int)a1 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a2;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a1;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (001616EA) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1616EA: eax, ecx, edi, esi
int sub_1616EA(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    result ^= 0x8000u;
    a4 = (_BYTE *)((qword_18AD3C + __PAIR64__((unsigned int)a4, a2)) >> 32);
    a2 += qword_18AD3C;
    *a3++ += (int16_t)result;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161716) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161716: eax, ecx, edi, esi
int sub_161716(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    result ^= 0x8000u;
    a4 = (_BYTE *)((qword_18AD3C + __PAIR64__((unsigned int)a4, a2)) >> 32);
    a2 += qword_18AD3C;
    *a3 += (int16_t)result;
    a3[1] += (int16_t)result;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161745) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161745: eax, ecx, edi, esi
int sub_161745(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  int v4; // ebp

  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    result ^= 0x8000u;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a4 += *((_DWORD *)&qword_18AD3C + v4 + 1);
    *a3++ += (int16_t)result;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (0016177F) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16177F: eax, ecx, ebx, edi, esi
int sub_16177F(
        int result,
        int mix_edx,
        unsigned int a2,
        int a3,
        _DWORD *a4,
        _BYTE *a5)
{
  int v5; // ebp

  // PORT (vlna 26 pokr. 14): diagnostika mezi. Zapina REORION2_MIX_TRACE=1.
  { static int s_n = 0; static int s_on = -1;
    if ( s_on < 0 ) { const char *e = getenv("REORION2_MIX_TRACE"); s_on = (e && *e != '0') ? 1 : 0; }
    if ( s_on && s_n < 4 )
    {
      ++s_n;
      PortDebug_CheckpointPtr("m77.a5_zdroj", a5);
      PortDebug_CheckpointPtr("m77.a4_cil",   a4);
      PortDebug_Checkpoint("m77.konec_zdroje", dword_18AD30);
      PortDebug_Checkpoint("m77.konec_cile",   dword_18AD38);
      PortDebug_Checkpoint("m77.krok_lo", (int)(uint32_t)qword_18AD3C);
      PortDebug_Checkpoint("m77.krok_hi", (int)(uint32_t)(qword_18AD3C >> 32));
      PortDebug_Checkpoint("m77.krok_plus1", dword_18AD44);
    }
  }
  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    // PORT (vlna 26 pokr. 26): DVE chyby dekompilatu v PRAVEM kanalu, overene
    // proti asm (sub_16177F):
    //     mov ah, [esi]      -> EAX bity 8..15  = BYTE1  (levy, IDA spravne)
    //     mov bh, [esi+1]    -> EBX bity 8..15  = BYTE1  (pravy!) - IDA napsala
    //                           HIBYTE, coz je u 32bit hodnoty bity 24..31
    //     movsx ebp, bx      -> znamenkove rozsireni BX = (int16_t) pred
    //                           pricetenim; IDA pricitala celych 32 bitu
    // Dusledek: pravy kanal dostaval bajt o 16 bitu vys a neorezany, cimz
    // vznikala obrovska kladne vychylena hodnota. Zmereno na vystupu:
    // prumer 165 misto 128 (stejnosmerna slozka = brum) a max pripicnute na
    // 255 (orezavani = sum).
    BYTE1(result) = *a5;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a3) = a5[1];
    result ^= 0x8000u;
    a3 ^= 0x8000u;
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4 += (int16_t)result;
    a4[1] += (int16_t)a3;
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 15): posunute ukazatele chodi zpet v ESI/EDI.
  g_mixSrcAfter = a5;
  g_mixDstAfter = a4;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (001617BF) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1617BF: eax, ecx, edi, esi
int sub_1617BF(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        unsigned int a4)
{
  int v4; // ebp

  do
  {
    if ( a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *(_BYTE *)(a4 + 1);
    result ^= 0x8000u;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a4 += *((_DWORD *)&qword_18AD3C + v4 + 1);
    *a3++ += (int16_t)result;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (001617F9) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1617F9: eax, ecx, ebx, edi, esi
int sub_1617F9(
        int result,
        int mix_edx,
        unsigned int a2,
        int a3,
        _DWORD *a4,
        _BYTE *a5)
{
  int v5; // ebp

  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a3) = *a5;
    BYTE1(result) = a5[1];
    result ^= 0x8000u;
    a3 ^= 0x8000u;
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4 += (int16_t)result;
    a4[1] += (int16_t)a3;
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161839) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161839: ecx, edi, esi
int16_t sub_161839(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        _WORD *a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3 ^ 0x8000;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (_WORD *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v4 + 1));
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (0016186B) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16186B: ecx, edi, esi
int16_t sub_16186B(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        _WORD *a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3 ^ 0x8000;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (_WORD *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v4 + 1));
    *a2 += result;
    a2[1] += result;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (001618A0) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1618A0: ecx, edi, esi
int16_t sub_1618A0(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        _WORD *a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3 ^ 0x8000;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (_WORD *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v4 + 1));
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (001618DC) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1618DC: ecx, edi, esi
int16_t sub_1618DC(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        _WORD *a3)
{
  int16_t result; // ax
  int16_t v4; // bx
  int v5; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3 ^ 0x8000;
    v4 = a3[1] ^ 0x8000;
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (_WORD *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v5 + 1));
    *a2 += result;
    a2[1] += v4;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (0016191E) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16191E: ecx, edi, esi
int16_t sub_16191E(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        unsigned int a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( a3 >= dword_18AD30 )
      break;
    result = *(_WORD *)(a3 + 2) ^ 0x8000;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 += *((_DWORD *)&qword_18AD3C + v4 + 1);
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (0016195A) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16195A: ecx, edi, esi
int16_t sub_16195A(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        _WORD *a3)
{
  int16_t result; // ax
  int16_t v4; // bx
  int v5; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = a3[1] ^ 0x8000;
    v4 = *a3 ^ 0x8000;
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (_WORD *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v5 + 1));
    *a2 += result;
    a2[1] += v4;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (0016199C) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_16199C: eax, ecx, edi, esi
int16_t sub_16199C(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    a4 = (_BYTE *)((qword_18AD3C + __PAIR64__((unsigned int)a4, a2)) >> 32);
    a2 += qword_18AD3C;
    *a3++ += result;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (001619C3) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1619C3: eax, ecx, edi, esi
int16_t sub_1619C3(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    a4 = (_BYTE *)((qword_18AD3C + __PAIR64__((unsigned int)a4, a2)) >> 32);
    a2 += qword_18AD3C;
    *a3 += result;
    a3[1] += result;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (001619ED) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_1619ED: eax, ecx, edi, esi
int16_t sub_1619ED(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  int v4; // ebp

  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *a4;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a4 += *((_DWORD *)&qword_18AD3C + v4 + 1);
    *a3++ += result;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161A1C) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161A1C: eax, ecx, ebx, edi, esi
int16_t sub_161A1C(
        int result,
        int mix_edx,
        unsigned int a2,
        int a3,
        _DWORD *a4,
        _BYTE *a5)
{
  int v5; // ebp

  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    BYTE1(result) = *a5;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a3) = a5[1];
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4 += result;
    a4[1] += (int16_t)a3;
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161A51) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161A51: eax, ecx, edi, esi
int16_t sub_161A51(
        int result,
        int mix_edx,
        unsigned int a2,
        int mix_ebx,
        _DWORD *a3,
        unsigned int a4)
{
  int v4; // ebp

  do
  {
    if ( a4 >= dword_18AD30 )
      break;
    BYTE1(result) = *(_BYTE *)(a4 + 1);
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a4 += *((_DWORD *)&qword_18AD3C + v4 + 1);
    *a3++ += result;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161A80) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161A80: eax, ecx, ebx, edi, esi
int16_t sub_161A80(
        int result,
        int mix_edx,
        unsigned int a2,
        int a3,
        _DWORD *a4,
        _BYTE *a5)
{
  int v5; // ebp

  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    // PORT (vlna 26 pokr. 26): asm dela `mov ?h, [..]` = bity 8..15, tedy
    // BYTE1, ne HIBYTE (bity 24..31), a pred pricitanim je `movsx ebp, bx`,
    // tedy orez na 16 bitu. Stejna dvojice chyb jako v sub_16177F, ktera
    // zpusobovala stejnosmernou slozku a orezavani (prumer 165 misto 128).
    BYTE1(a3) = *a5;
    BYTE1(result) = a5[1];
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a2) >> 32;
    a2 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4 += result;
    a4[1] += (int16_t)a3;
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161AB5) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161AB5: ecx, edi, esi
int16_t sub_161AB5(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        int16_t *a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (int16_t *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v4 + 1));
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161AE2) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161AE2: ecx, edi, esi
int16_t sub_161AE2(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        int16_t *a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (int16_t *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v4 + 1));
    *a2 += result;
    a2[1] += result;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161B12) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161B12: ecx, edi, esi
int16_t sub_161B12(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        int16_t *a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3;
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (int16_t *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v4 + 1));
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161B43) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161B43: ecx, edi, esi
int16_t sub_161B43(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        int16_t *a3)
{
  int16_t result; // ax
  int16_t v4; // bx
  int v5; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    result = *a3;
    v4 = a3[1];
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (int16_t *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v5 + 1));
    *a2 += result;
    a2[1] += v4;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161B7A) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161B7A: ecx, edi, esi
int16_t sub_161B7A(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        unsigned int a3)
{
  int16_t result; // ax
  int v4; // ebp

  do
  {
    if ( a3 >= dword_18AD30 )
      break;
    result = *(_WORD *)(a3 + 2);
    v4 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 += *((_DWORD *)&qword_18AD3C + v4 + 1);
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161BAB) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161BAB: ecx, edi, esi
int16_t sub_161BAB(
        int mix_eax,
        int mix_edx,
        unsigned int a1,
        int mix_ebx,
        _DWORD *a2,
        int16_t *a3)
{
  int16_t v3; // bx
  int16_t result; // ax
  int v5; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_18AD30 )
      break;
    v3 = *a3;
    result = a3[1];
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a1) >> 32;
    a1 += qword_18AD3C;
    a3 = (int16_t *)((char *)a3 + *((_DWORD *)&qword_18AD3C + v5 + 1));
    *a2 += result;
    a2[1] += v3;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a3;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a2;
  return result;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161BE2) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161BE2: eax, edx, edi, esi
char sub_161BE2(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a4++;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161BFE) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161BFE: eax, edx, edi, esi
char sub_161BFE(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a4++;
    *a3 += *(_DWORD *)(a2 + 4 * a1);
    a3[1] += *(_DWORD *)(a2 + 4 * a1 + 1024);
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161C24) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161C24: eax, edx, edi, esi
char sub_161C24(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        _BYTE *a4)
{
  do
  {
    if ( (unsigned int)a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a4;
    a4 += 2;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161C45) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161C45: eax, edx, ebx, edi, esi
char sub_161C45(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int a3,
        _DWORD *a4,
        _BYTE *a5)
{
  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a5;
    LOBYTE(a3) = a5[1];
    a5 += 2;
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a3 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161C70) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161C70: eax, edx, edi, esi
char sub_161C70(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        unsigned int a4)
{
  do
  {
    if ( a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a4 + 1);
    a4 += 2;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161C91) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161C91: eax, edx, ebx, edi, esi
char sub_161C91(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int a3,
        _DWORD *a4,
        _BYTE *a5)
{
  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    LOBYTE(a3) = *a5;
    LOBYTE(a1) = a5[1];
    a5 += 2;
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a3 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161CBC) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161CBC: eax, edx, edi, esi
char sub_161CBC(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        unsigned int a4)
{
  do
  {
    if ( a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a4 + 1);
    a4 += 2;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161CDB) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161CDB: eax, edx, edi, esi
char sub_161CDB(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        unsigned int a4)
{
  do
  {
    if ( a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a4 + 1);
    a4 += 2;
    *a3 += *(_DWORD *)(a2 + 4 * a1);
    a3[1] += *(_DWORD *)(a2 + 4 * a1 + 1024);
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161D04) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161D04: eax, edx, edi, esi
char sub_161D04(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        unsigned int a4)
{
  do
  {
    if ( a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a4 + 1);
    a4 += 4;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161D26) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161D26: eax, edx, ebx, edi, esi
char sub_161D26(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int a3,
        _DWORD *a4,
        unsigned int a5)
{
  do
  {
    if ( a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a5 + 1);
    LOBYTE(a3) = *(_BYTE *)(a5 + 3);
    a5 += 4;
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a3 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161D52) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161D52: eax, edx, edi, esi
char sub_161D52(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int mix_ebx,
        _DWORD *a3,
        unsigned int a4)
{
  do
  {
    if ( a4 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a4 + 3);
    a4 += 4;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a4;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a3;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161D74) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161D74: eax, edx, ebx, edi, esi
char sub_161D74(
        int a1,
        int a2,
        unsigned int mix_ecx,
        int a3,
        _DWORD *a4,
        unsigned int a5)
{
  do
  {
    if ( a5 >= dword_18AD30 )
      break;
    LOBYTE(a3) = *(_BYTE *)(a5 + 1);
    LOBYTE(a1) = *(_BYTE *)(a5 + 3);
    a5 += 4;
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a3 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;


//----- (00161DA0) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161DA0: eax, edx, ecx, edi, esi
char sub_161DA0(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        _BYTE *a5)
{
  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a5;
    a5 = (_BYTE *)((qword_18AD3C + __PAIR64__((unsigned int)a5, a3)) >> 32);
    a3 += qword_18AD3C;
    *a4++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161DC7) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161DC7: eax, edx, ecx, edi, esi
char sub_161DC7(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        _BYTE *a5)
{
  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a5;
    a5 = (_BYTE *)((qword_18AD3C + __PAIR64__((unsigned int)a5, a3)) >> 32);
    a3 += qword_18AD3C;
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a1 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161DF8) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161DF8: eax, edx, ecx, edi, esi
char sub_161DF8(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        _BYTE *a5)
{
  int v5; // ebp

  do
  {
    if ( (unsigned int)a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a5;
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161E27) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161E27: eax, edx, ecx, ebx, edi, esi
char sub_161E27(
        int a1,
        int a2,
        unsigned int a3,
        int a4,
        _DWORD *a5,
        _BYTE *a6)
{
  int v6; // ebp

  do
  {
    if ( (unsigned int)a6 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *a6;
    LOBYTE(a4) = a6[1];
    v6 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a6 += *((_DWORD *)&qword_18AD3C + v6 + 1);
    *a5 += *(_DWORD *)(a2 + 4 * a1);
    a5[1] += *(_DWORD *)(a2 + 4 * a4 + 1024);
    a5 += 2;
  }
  while ( (unsigned int)a5 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a6;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a5;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161E60) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161E60: eax, edx, ecx, edi, esi
char sub_161E60(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        unsigned int a5)
{
  int v5; // ebp

  do
  {
    if ( a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a5 + 1);
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161E8F) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161E8F: eax, edx, ecx, ebx, edi, esi
char sub_161E8F(
        int a1,
        int a2,
        unsigned int a3,
        int a4,
        _DWORD *a5,
        _BYTE *a6)
{
  int v6; // ebp

  do
  {
    if ( (unsigned int)a6 >= dword_18AD30 )
      break;
    LOBYTE(a4) = *a6;
    LOBYTE(a1) = a6[1];
    v6 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a6 += *((_DWORD *)&qword_18AD3C + v6 + 1);
    *a5 += *(_DWORD *)(a2 + 4 * a1);
    a5[1] += *(_DWORD *)(a2 + 4 * a4 + 1024);
    a5 += 2;
  }
  while ( (unsigned int)a5 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a6;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a5;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161EC8) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161EC8: eax, edx, ecx, edi, esi
char sub_161EC8(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        unsigned int a5)
{
  int v5; // ebp

  do
  {
    if ( a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a5 + 1);
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161EF5) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161EF5: eax, edx, ecx, edi, esi
char sub_161EF5(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        unsigned int a5)
{
  int v5; // ebp

  do
  {
    if ( a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a5 + 1);
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a1 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161F2C) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161F2C: eax, edx, ecx, edi, esi
char sub_161F2C(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        unsigned int a5)
{
  int v5; // ebp

  do
  {
    if ( a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a5 + 1);
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161F5C) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161F5C: eax, edx, ecx, ebx, edi, esi
char sub_161F5C(
        int a1,
        int a2,
        unsigned int a3,
        int a4,
        _DWORD *a5,
        unsigned int a6)
{
  int v6; // ebp

  do
  {
    if ( a6 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a6 + 1);
    LOBYTE(a4) = *(_BYTE *)(a6 + 3);
    v6 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a6 += *((_DWORD *)&qword_18AD3C + v6 + 1);
    *a5 += *(_DWORD *)(a2 + 4 * a1);
    a5[1] += *(_DWORD *)(a2 + 4 * a4 + 1024);
    a5 += 2;
  }
  while ( (unsigned int)a5 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a6;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a5;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161F96) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161F96: eax, edx, ecx, edi, esi
char sub_161F96(
        int a1,
        int a2,
        unsigned int a3,
        int mix_ebx,
        _DWORD *a4,
        unsigned int a5)
{
  int v5; // ebp

  do
  {
    if ( a5 >= dword_18AD30 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a5 + 3);
    v5 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a5 += *((_DWORD *)&qword_18AD3C + v5 + 1);
    *a4++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a4 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a5;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a4;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00161FC6) --------------------------------------------------------
// PORT (vlna 26 pokr. 51): VLASTNI (registrova) konvence originalu -
// parametry jsou v poradi EAX, EDX, ECX, EBX, EDI, ESI. IDA vypustila ty
// registry, ktere tahle varianta nepouziva, ale volajici (sub_162000) plni
// VZDY vsechny, takze se argumenty trefovaly do spatnych parametru.
// Doplneno na jednotny tvar; nepouzite parametry maji jmeno mix_<reg>.
// asm: sub_161FC6: eax, edx, ecx, ebx, edi, esi
char sub_161FC6(
        int a1,
        int a2,
        unsigned int a3,
        int a4,
        _DWORD *a5,
        unsigned int a6)
{
  int v6; // ebp

  do
  {
    if ( a6 >= dword_18AD30 )
      break;
    LOBYTE(a4) = *(_BYTE *)(a6 + 1);
    LOBYTE(a1) = *(_BYTE *)(a6 + 3);
    v6 = ((unsigned int)qword_18AD3C + (uint64_t)a3) >> 32;
    a3 += qword_18AD3C;
    a6 += *((_DWORD *)&qword_18AD3C + v6 + 1);
    *a5 += *(_DWORD *)(a2 + 4 * a1);
    a5[1] += *(_DWORD *)(a2 + 4 * a4 + 1024);
    a5 += 2;
  }
  while ( (unsigned int)a5 < dword_18AD38 );
  // PORT (vlna 26 pokr. 51): posunuty zdroj (ESI) a cil (EDI) se v
  // originale VRACEJI v registrech (volajici hned za `call` dela
  // `mov eax, esi`), v portu chodi zpet pres tyto globaly.
  g_mixSrcAfter = (_BYTE *)(uintptr_t)a6;
  g_mixDstAfter = (_DWORD *)(uintptr_t)a5;
  return a1;
}
// 18AD30: using guessed type int dword_18AD30;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;


//----- (00162000) --------------------------------------------------------
int sub_162000(int a1)
{
  int v1; // ecx
  _DWORD *v2; // edi
  int v3; // eax
  uint64_t v4; // rax
  int v5; // eax
  char *v6; // edx
  unsigned int v7; // eax
  int v8; // ebx
  _DWORD *v9; // edi
  int v10; // ebx
  unsigned int v11; // esi
  int v12; // ebx
  int result; // eax
  int v14; // ebx

  v1 = a1;
  // PORT (vlna 26 pokr. 13): sirka ukazatele. Na `sample+0` je 32bitovy zpetny
  // ukazatel na DIG_DRIVER; `*(_DWORD **)` z nej na x64 nacte 8 bajtu a jako
  // horni pulku prilepi `sample+4` = stav samplu (4 = hraje), takze vysla
  // adresa 0x4_16D69A24.
  v2 = (_DWORD *)(uintptr_t)*(uint32_t *)a1;
  v3 = 0;
  if ( *(_DWORD *)(*(_DWORD *)a1 + 24) == 2 || v2[6] == 3 )
    v3 = 1;
  if ( *(_DWORD *)(a1 + 52) == 2 || *(_DWORD *)(a1 + 52) == 3 )
  {
    v3 |= 2u;
    if ( (*(_DWORD *)(a1 + 56) & 2) != 0 )
      v3 |= 4u;
  }
  if ( *(_DWORD *)(a1 + 52) == 1 || *(_DWORD *)(a1 + 52) == 3 )
    v3 |= 8u;
  if ( *(_DWORD *)(a1 + 64) == 127 && *(_DWORD *)(a1 + 68) == 64 )
  {
    if ( (*(_DWORD *)(a1 + 56) & 1) != 0 )
      v3 |= 0x10u;
  }
  else
  {
    v3 |= 0x40u;
  }
  dword_18AD28 = v3;
  LODWORD(v4) = 0;
  HIDWORD(v4) = *(_DWORD *)(a1 + 60);
  if ( SHIDWORD(v4) <= 0 )
    HIDWORD(v4) = 1;
  v5 = v4 / (unsigned int)(v2[5] << 16);
  v6 = (char *)(v5 - (_DWORD)sub_10000);
  if ( v5 <= (int)sub_10000 )
    v6 = (char *)sub_10000 - v5;
  if ( (unsigned int)v6 > dword_1C9558 )
  {
    LODWORD(qword_18AD3C) = v5 << 16;
    v7 = HIWORD(v5);
    v8 = v7 + 1;
    if ( (dword_18AD28 & 2) != 0 )
    {
      v7 *= 2;
      v8 *= 2;
    }
    if ( (dword_18AD28 & 8) != 0 )
    {
      v7 *= 2;
      v8 *= 2;
    }
    HIDWORD(qword_18AD3C) = v7;
    dword_18AD44 = v8;
    dword_18AD28 |= 0x20u;
  }
  dword_18AD34 = v2[20];
  dword_18AD38 = v2[19] + dword_18AD34;
  v9 = (_DWORD *)dword_18AD34;
  do
  {
    v10 = *(_DWORD *)(v1 + 40);
    dword_18AD2C = *(_DWORD *)(v1 + 4 * v10 + 24) + *(_DWORD *)(v1 + 4 * v10 + 8);
    dword_18AD30 = *(_DWORD *)(v1 + 4 * v10 + 16) + *(_DWORD *)(v1 + 4 * v10 + 8);
    if ( *(_DWORD *)(v1 + 2120) )
      VCALL(v1 + 2120, void (*)(int))(v1);
    v11 = dword_18AD2C;
    // PORT (vlna 26 pokr. 14): diagnostika vstupu do mixeru - odkud se ctou
    // zvukova data. printf se z tohohle kodu ztraci, takze pres checkpointy.
    // Zapina REORION2_MIX_TRACE=1.
    { static int s_n = 0; static int s_on = -1;
      if ( s_on < 0 ) { const char *e = getenv("REORION2_MIX_TRACE"); s_on = (e && *e != '0') ? 1 : 0; }
      if ( s_on && s_n < 6 )
      {
        ++s_n;
        PortDebug_Checkpoint("mix.pulka",   v10);
        PortDebug_Checkpoint("mix.base",    *(_DWORD *)(v1 + 4 * v10 + 8));
        PortDebug_Checkpoint("mix.off",     *(_DWORD *)(v1 + 4 * v10 + 24));
        PortDebug_Checkpoint("mix.len",     *(_DWORD *)(v1 + 4 * v10 + 16));
        PortDebug_Checkpoint("mix.cti",     dword_18AD2C);
        PortDebug_Checkpoint("mix.konec",   dword_18AD30);
        PortDebug_Checkpoint("mix.idx",     dword_18AD28);
        PortDebug_CheckpointPtr("mix.driver_v2", v2);
        PortDebug_Checkpoint("mix.drv76_velikost", v2[19]);
        PortDebug_Checkpoint("mix.drv80_mixbuf",   v2[20]);
        PortDebug_Checkpoint("mix.18AD34", dword_18AD34);
        PortDebug_Checkpoint("mix.18AD38", dword_18AD38);
      }
    }
    // PORT (vlna 26 pokr. 51): OPRAVENO. Rutiny v `funcs_16213C` maji VLASTNI
    // (REGISTROVOU) konvenci; asm (sub_162000, loc_16211D) predava
    //     mov esi, dword_182D2C   ; ESI = zdroj (dword_18AD2C)
    //     lea edx, [ecx+48h]      ; EDX = &sample+0x48 = tabulka hlasitosti
    //     mov eax, 0              ; EAX = akumulator L
    //     mov ebx, 0              ; EBX = akumulator R
    //     mov ecx, 80000000h      ; ECX = faze pro prevzorkovani
    //                             ; EDI = cil (mix buffer), drzi se pres smycku
    // a posunuty zdroj (ESI) i cil (EDI) se VRACI - asm hned za volanim dela
    // `mov eax, esi`.
    // Driv se volalo jen s peti argumenty ve tvaru varianty sub_16177F (ta
    // ECX pouziva, EDX ne), takze u kazde jine varianty sedly argumenty o
    // jedno vedle. U hudby menu se tak do EDX (tabulka hlasitosti) dostala
    // faze 0x80000000 a sub_161C45 cetla `*(0x80000000 + 4*vzorek)` -> pad na
    // adrese 0x80000008.
    // Vsech 72 rutin tabulky proto dostalo JEDNOTNY tvar parametru
    // (EAX, EDX, ECX, EBX, EDI, ESI) - viz komentare u nich; mesit ruzne
    // arity nejde, protoze volani je jedno pro celou tabulku.
    // Tabulka hlasitosti opravdu konci na +2120: tam uz je callback
    // `*(_DWORD *)(v1 + 2120)` volany o par radek vys (0x48 + 2048 = 2120).
    g_mixSrcAfter = (_BYTE *)(uintptr_t)dword_18AD2C;
    g_mixDstAfter = v9;
    ((void (*)(int, int, unsigned int, int, _DWORD *, _BYTE *))funcs_16213C[dword_18AD28])(
      0,                                    /* EAX */
      v1 + 72,                              /* EDX = &sample+0x48 */
      0x80000000u,                          /* ECX */
      0,                                    /* EBX */
      v9,                                   /* EDI */
      (_BYTE *)(uintptr_t)dword_18AD2C);    /* ESI */
    v9  = g_mixDstAfter;
    v11 = (unsigned int)(uintptr_t)g_mixSrcAfter;
    // PORT (vlna 26 pokr. 17): o kolik mixer POSUNUL zdroj a cil za jedno
    // volani. Original spotrebuje cely 8192B zdrojovy buffer za 8 volani a
    // pak prepne head; port head neprepnul ani jednou. Zapina
    // REORION2_MIX_TRACE=1.
    { static int s_n = 0; static int s_on = -1;
      if ( s_on < 0 ) { const char *e = getenv("REORION2_MIX_TRACE"); s_on = (e && *e != '0') ? 1 : 0; }
      if ( s_on && s_n < 10 )
      {
        ++s_n;
        PortDebug_Checkpoint("adv.volani", s_n);
        PortDebug_Checkpoint("adv.zdroj_o", (int)(v11 - (unsigned int)dword_18AD2C));
        PortDebug_Checkpoint("adv.zdroj_zbyva", (int)(dword_18AD30 - v11));
        PortDebug_Checkpoint("adv.cil_o", (int)((char *)v9 - (char *)(uintptr_t)dword_18AD34));
      }
    }
    v1 = a1;
    v12 = *(_DWORD *)(a1 + 40);
    result = v11 - *(_DWORD *)(a1 + 4 * v12 + 8);
    *(_DWORD *)(a1 + 4 * v12 + 24) = result;
    if ( v11 < dword_18AD30 )
      break;
    if ( *(_DWORD *)(a1 + 2124) )
      result = VCALL(a1 + 2124, int (*)(int))(a1);
    if ( *(_DWORD *)(a1 + 48) )
    {
      if ( *(_DWORD *)(a1 + 48) == 1 )
      {
        v14 = *(_DWORD *)(a1 + 40) ^ 1;
        if ( *(_DWORD *)(a1 + 4 * v14 + 32) )
        {
          *(_DWORD *)(a1 + 4) = 2;
          if ( *(_DWORD *)(a1 + 2128) )
            return VCALL(a1 + 2128, int (*)(int))(a1);
          return result;
        }
        if ( !*(_DWORD *)(a1 + 4 * v14 + 16) || *(_DWORD *)(a1 + 4 * v14 + 24) )
          return result;
        // PORT (vlna 26 pokr. 16): tohle je posun HEAD kruhoveho bufferu
        // samplu (MSS: SAMPLE.head; tail je +44, viz sub_157B90). V originalu
        // se head prepina 0<->1 presne 8x (zmereno v dosboxu pres
        // DUMPREGS cond=changed:0x004FA9A0:4) - tady se totez pocita, aby slo
        // primo porovnat, kde se prubeh laame. Zapina REORION2_HEAD_TRACE=1.
        { static int s_n = 0; static int s_on = -1;
          if ( s_on < 0 ) { const char *e = getenv("REORION2_HEAD_TRACE"); s_on = (e && *e != '0') ? 1 : 0; }
          if ( s_on && s_n < 40 )
          {
            ++s_n;
            PortDebug_Checkpoint("head.n", s_n);
            PortDebug_Checkpoint("head.novy", v14);
            PortDebug_Checkpoint("head.tail_44", *(_DWORD *)(a1 + 44));
          }
        }
        *(_DWORD *)(a1 + 40) = v14;
      }
      else
      {
        --*(_DWORD *)(a1 + 48);
      }
    }
    *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 40) + 24) = 0;
  }
  while ( (unsigned int)v9 < dword_18AD38 );
  return result;
}
// 10000: using guessed type void sub_10000();
// 1604F8: using guessed type int (*funcs_16213C[4])();
// 18AD28: using guessed type int dword_18AD28;
// 18AD2C: using guessed type int dword_18AD2C;
// 18AD30: using guessed type int dword_18AD30;
// 18AD34: using guessed type int dword_18AD34;
// 18AD38: using guessed type int dword_18AD38;
// 18AD3C: using guessed type int64_t qword_18AD3C;
// 18AD44: using guessed type int dword_18AD44;
// 1C9558: using guessed type int dword_1C9558;


//----- (00162201) --------------------------------------------------------
int sub_162201(_DWORD *a1, int a2)
{
  int v2; // eax
  int *v3; // esi
  int v4; // ecx
  _BYTE *v5; // edi

  v2 = a1[7] & 0xF;
  if ( a1[6] == 2 || a1[6] == 3 )
    v2 |= 0x10u;
  if ( a1[6] == 1 || a1[6] == 3 )
    v2 |= 0x20u;
  if ( a1[25] )
    v2 |= 0x40u;
  dword_18AD28 = v2;
  v3 = (int *)a1[20];
  v4 = a1[18];
  if ( (a1[7] & 0x20) != 0 )
  {
    dword_18AD28 |= 8u;
    v5 = (_BYTE *)(a2 * (a1[4] >> 1) + a1[11]);
  }
  else
  {
    v5 = (_BYTE *)a1[a2 + 11];
  }
  // PORT (vlna 26 pokr. 23): index PREVODNI rutiny. Original tu ma 0x50
  // (zmereno v dosboxu: DUMPREGS cond=changed:0x003A0D28:4, zmena nastava na
  // eip 0038623E = IDA 0x16223E, tj. presne tady). 0x50 = 0x10 | 0x40, kde
  // 0x40 znamena `driver+100` (pocet hrajicich samplu) != 0.
  { static int s_n = 0; static int s_on = -1;
    if ( s_on < 0 ) { const char *e = getenv("REORION2_MIX_TRACE"); s_on = (e && *e != '0') ? 1 : 0; }
    // Logovat AZ ustaleny stav: prvni volani jsou inicializacni
    // (sub_162201(drv,0) + (drv,1) pri startu driveru), kdy jeste nic nehraje
    // a driver+100 je pravem 0. Original ma v te fazi 0x03, v ustalenem
    // stavu 0x50.
    if ( s_on && a1[25] != 0 && s_n < 6 )
    {
      ++s_n;
      PortDebug_Checkpoint("conv.idx",      dword_18AD28);
      PortDebug_Checkpoint("conv.drv28",    a1[7]);
      PortDebug_Checkpoint("conv.drv24",    a1[6]);
      PortDebug_Checkpoint("conv.drv100",   a1[25]);
      PortDebug_Checkpoint("conv.pulka",    a2);
    }
  }
  return ((int (*)(int, _BYTE *, int *))off_1602F8[dword_18AD28])(v4, v5, v3);
}
// 1602F8: using guessed type int (*off_1602F8[2])();
// 18AD28: using guessed type int dword_18AD28;


//----- (00162293) --------------------------------------------------------
int sub_162293(int a1)
{
  char *v1; // edi
  int result; // eax
  unsigned int v3; // [esp-Ch] [ebp-18h]

  // PORT (vlna 26 pokr. 13): sirka ukazatele. `+80` je 32bitovy ukazatel na
  // mixovaci buffer, ale `*(char **)` z nej na x64 nacte 8 bajtu a jako horni
  // pulku prilepi sousedni `+84` (priznak "driver bezi" = 1). Vysledkem byla
  // adresa 0x1_16CA7280 a pad v memset uvnitr VCRUNTIME.
  v1 = (char *)(uintptr_t)*(uint32_t *)(a1 + 80);
  result = 0;
  v3 = *(_DWORD *)(a1 + 76);
  memset(v1, 0, v3 & 3);
  memset(&v1[v3 & 3], 0, 4 * (v3 >> 2));
  return result;
}


//----- (001622BF) --------------------------------------------------------
bool sub_1622BF()
{
  sub_15421D((unsigned int)&dword_18AD28, (unsigned int)&off_18AD48);
  return sub_15421D((unsigned int)off_1602F8, (unsigned int)sub_1622BF);
}
// 1602F8: using guessed type int (*off_1602F8[2])();
// 18AD28: using guessed type int dword_18AD28;
// 18AD48: using guessed type void (*off_18AD48)();


//----- (001622EE) --------------------------------------------------------
int sub_1622EE(int a1)
{
  int v3; // [esp+4h] [ebp-8h]

  v3 = nmalloc(13);
  if ( !v3 )
    return 0;
  *(_DWORD *)v3 = a1;
  *(_DWORD *)(v3 + 5) = 0;
  *(_BYTE *)(v3 + 4) = 0x80;
  *(_DWORD *)(v3 + 9) = 0;
  return v3;
}
// 13CB78: using guessed type int nmalloc(_DWORD);


//----- (00162359) --------------------------------------------------------
int sub_162359(int a1)
{
  int v3; // [esp+4h] [ebp-8h]

  v3 = nmalloc(13);
  if ( !v3 )
    return 0;
  *(_DWORD *)v3 = a1;
  *(_DWORD *)(v3 + 5) = 0;
  *(_BYTE *)(v3 + 4) = 0x80;
  *(_DWORD *)(v3 + 9) = 0;
  return v3;
}
// 13CB78: using guessed type int nmalloc(_DWORD);


//----- (001623C4) --------------------------------------------------------
int sub_1623C4(int a1)
{
  int v2; // [esp+4h] [ebp-8h]

  if ( *(uint8_t *)(a1 + 4) != 128 )
  {
    *(_BYTE *)(*(_DWORD *)(a1 + 9) + *(_DWORD *)a1) = *(_BYTE *)(a1 + 5);
    ++*(_DWORD *)(a1 + 9);
  }
  v2 = *(_DWORD *)(a1 + 9);
  nfree(a1);
  return v2;
}
// 13CAF6: using guessed type int nfree(_DWORD);


//----- (0016242D) --------------------------------------------------------
int sub_16242D(int a1)
{
  return nfree(a1);
}
// 13CAF6: using guessed type int nfree(_DWORD);


//----- (00162459) --------------------------------------------------------
int sub_162459(int result, int a2)
{
  _BYTE *v2; // eax
  int v3; // [esp+8h] [ebp-8h]

  v3 = result;
  if ( a2 )
    *(_DWORD *)(result + 5) |= *(uint8_t *)(result + 4);
  *(_BYTE *)(result + 4) >>= 1;
  if ( !*(_BYTE *)(result + 4) )
  {
    *(_BYTE *)(*(_DWORD *)(result + 9) + *(_DWORD *)result) = *(_BYTE *)(result + 5);
    ++*(_DWORD *)(result + 9);
    if ( (*(_WORD *)(result + 9) & 0x7FF) == 0 )
    {
      if ( (byte_188DCB & 4) != 0 || (unsigned int)(dword_188DD2 - dword_188DC2) <= 1 )
      {
        fputc(46, &dword_188DBE);
      }
      else
      {
        v2 = (_BYTE *)dword_188DBE;
        *(_BYTE *)dword_188DBE = 46;
        if ( *v2 == 10 )
        {
          fputc(10, &dword_188DBE);
        }
        else
        {
          byte_188DCB |= 0x10u;
          ++dword_188DC2;
          ++dword_188DBE;
        }
      }
    }
    *(_DWORD *)(v3 + 5) = 0;
    result = v3;
    *(_BYTE *)(v3 + 4) = 0x80;
  }
  return result;
}
// 148337: using guessed type int fputc(_DWORD, _DWORD);
// 188DBE: using guessed type int dword_188DBE;
// 188DC2: using guessed type int dword_188DC2;
// 188DCB: using guessed type char byte_188DCB;
// 188DD2: using guessed type int dword_188DD2;


//----- (00162559) --------------------------------------------------------
int sub_162559(int a1, int a2, int a3)
{
  int result; // eax
  _BYTE *v4; // eax
  unsigned int i; // [esp+14h] [ebp-4h]

  result = 1 << (a3 - 1);
  for ( i = result; i; i >>= 1 )
  {
    if ( (i & a2) != 0 )
      *(_DWORD *)(a1 + 5) |= *(uint8_t *)(a1 + 4);
    *(_BYTE *)(a1 + 4) >>= 1;
    result = a1;
    if ( !*(_BYTE *)(a1 + 4) )
    {
      *(_BYTE *)(*(_DWORD *)(a1 + 9) + *(_DWORD *)a1) = *(_BYTE *)(a1 + 5);
      ++*(_DWORD *)(a1 + 9);
      if ( (*(_WORD *)(a1 + 9) & 0x7FF) == 0 )
      {
        if ( (byte_188DCB & 4) != 0 || (unsigned int)(dword_188DD2 - dword_188DC2) <= 1 )
        {
          fputc(46, &dword_188DBE);
        }
        else
        {
          v4 = (_BYTE *)dword_188DBE;
          *(_BYTE *)dword_188DBE = 46;
          if ( *v4 == 10 )
          {
            fputc(10, &dword_188DBE);
          }
          else
          {
            byte_188DCB |= 0x10u;
            ++dword_188DC2;
            ++dword_188DBE;
          }
        }
      }
      *(_DWORD *)(a1 + 5) = 0;
      result = a1;
      *(_BYTE *)(a1 + 4) = 0x80;
    }
  }
  return result;
}
// 148337: using guessed type int fputc(_DWORD, _DWORD);
// 188DBE: using guessed type int dword_188DBE;
// 188DC2: using guessed type int dword_188DC2;
// 188DCB: using guessed type char byte_188DCB;
// 188DD2: using guessed type int dword_188DD2;


//----- (0016267C) --------------------------------------------------------
bool sub_16267C(int a1)
{
  _BYTE *v1; // eax
  int v4; // [esp+10h] [ebp-8h]

  if ( *(uint8_t *)(a1 + 4) == 128 )
  {
    *(_DWORD *)(a1 + 5) = *(uint8_t *)(*(_DWORD *)a1 + (*(_DWORD *)(a1 + 9))++);
    if ( (*(_WORD *)(a1 + 9) & 0x7FF) == 0 )
    {
      if ( (byte_188DCB & 4) != 0 || (unsigned int)(dword_188DD2 - dword_188DC2) <= 1 )
      {
        fputc(46, &dword_188DBE);
      }
      else
      {
        v1 = (_BYTE *)dword_188DBE;
        *(_BYTE *)dword_188DBE = 46;
        if ( *v1 == 10 )
        {
          fputc(10, &dword_188DBE);
        }
        else
        {
          byte_188DCB |= 0x10u;
          ++dword_188DC2;
          ++dword_188DBE;
        }
      }
    }
  }
  v4 = *(uint8_t *)(a1 + 4) & *(_DWORD *)(a1 + 5);
  *(_BYTE *)(a1 + 4) >>= 1;
  if ( !*(_BYTE *)(a1 + 4) )
    *(_BYTE *)(a1 + 4) = 0x80;
  return v4 != 0;
}
// 148337: using guessed type int fputc(_DWORD, _DWORD);
// 188DBE: using guessed type int dword_188DBE;
// 188DC2: using guessed type int dword_188DC2;
// 188DCB: using guessed type char byte_188DCB;
// 188DD2: using guessed type int dword_188DD2;


//----- (00162B06) --------------------------------------------------------
uint8_t ***sub_162B06(uint8_t ***result, int a2)
{
  uint8_t *v2; // eax
  uint8_t *v3; // edx
  int v4; // edx
  _BYTE *v5; // eax
  char v6; // [esp+0h] [ebp-18h]
  int v7; // [esp+8h] [ebp-10h]
  int v8; // [esp+Ch] [ebp-Ch]
  uint8_t ***v9; // [esp+10h] [ebp-8h]

  v9 = result;
  if ( a2 )
    *(uint8_t ***)((char *)result + 5) = (uint8_t **)(*((uint8_t *)result + 4)
                                                                    | *(unsigned int *)((char *)result + 5));
  *((_BYTE *)result + 4) >>= 1;
  if ( !*((_BYTE *)result + 4) )
  {
    if ( (*((_BYTE *)*result + 13) & 4) != 0 || (unsigned int)((*result)[5] - (*result)[1]) <= 1 )
    {
      v7 = fputc(*(uint8_t ***)((char *)result + 5), *result);
    }
    else
    {
      v2 = **result;
      *v2 = *((_BYTE *)v9 + 5);
      if ( *v2 == 10 )
      {
        v8 = fputc(10, *v9);
      }
      else
      {
        *((_BYTE *)*v9 + 13) |= 0x10u;
        ++(*v9)[1];
        v3 = **v9;
        **v9 = v3 + 1;
        v8 = *v3;
      }
      v7 = v8;
    }
    if ( (uint8_t **)v7 != *(uint8_t ***)((char *)v9 + 5) )
      FatalError_163233((int)aFatalErrorInOu, v6);
    v4 = *(int *)((char *)v9 + 9);
    *(uint8_t ***)((char *)v9 + 9) = (uint8_t **)(v4 + 1);
    if ( (v4 & 0x7FF) == 0 )
    {
      if ( (byte_188DCB & 4) != 0 || (unsigned int)(dword_188DD2 - dword_188DC2) <= 1 )
      {
        fputc(46, &dword_188DBE);
      }
      else
      {
        v5 = (_BYTE *)dword_188DBE;
        *(_BYTE *)dword_188DBE = 46;
        if ( *v5 == 10 )
        {
          fputc(10, &dword_188DBE);
        }
        else
        {
          byte_188DCB |= 0x10u;
          ++dword_188DC2;
          ++dword_188DBE;
        }
      }
    }
    *(uint8_t ***)((char *)v9 + 5) = 0;
    result = v9;
    *((_BYTE *)v9 + 4) = 0x80;
  }
  return result;
}
// 148337: using guessed type int fputc(_DWORD, _DWORD);
// 188DBE: using guessed type int dword_188DBE;
// 188DC2: using guessed type int dword_188DC2;
// 188DCB: using guessed type char byte_188DCB;
// 188DD2: using guessed type int dword_188DD2;


//----- (00162CA3) --------------------------------------------------------
int sub_162CA3(uint8_t ***a1, int a2, int a3)
{
  int result; // eax
  uint8_t *v4; // eax
  uint8_t *v5; // edx
  int v6; // edx
  _BYTE *v7; // eax
  char *v8; // edx
  char v9; // [esp+0h] [ebp-20h]
  int v10; // [esp+8h] [ebp-18h]
  int v11; // [esp+Ch] [ebp-14h]
  unsigned int i; // [esp+1Ch] [ebp-4h]

  result = 1 << (a3 - 1);
  for ( i = result; i; i >>= 1 )
  {
    if ( (i & a2) != 0 )
      *(uint8_t ***)((char *)a1 + 5) = (uint8_t **)(*((uint8_t *)a1 + 4)
                                                                  | *(unsigned int *)((char *)a1 + 5));
    *((_BYTE *)a1 + 4) >>= 1;
    result = (int)a1;
    if ( !*((_BYTE *)a1 + 4) )
    {
      if ( (*((_BYTE *)*a1 + 13) & 4) != 0 || (unsigned int)((*a1)[5] - (*a1)[1]) <= 1 )
      {
        v10 = fputc(*(uint8_t ***)((char *)a1 + 5), *a1);
      }
      else
      {
        v4 = **a1;
        *v4 = *((_BYTE *)a1 + 5);
        if ( *v4 == 10 )
        {
          v11 = fputc(10, *a1);
        }
        else
        {
          *((_BYTE *)*a1 + 13) |= 0x10u;
          ++(*a1)[1];
          v5 = **a1;
          **a1 = v5 + 1;
          v11 = *v5;
        }
        v10 = v11;
      }
      if ( (uint8_t **)v10 != *(uint8_t ***)((char *)a1 + 5) )
        FatalError_163233((int)aFatalErrorInOu, v9);
      v6 = *(int *)((char *)a1 + 9);
      *(uint8_t ***)((char *)a1 + 9) = (uint8_t **)(v6 + 1);
      if ( (v6 & 0x7FF) == 0 )
      {
        if ( (byte_188DCB & 4) != 0 || (unsigned int)(dword_188DD2 - dword_188DC2) <= 1 )
        {
          fputc(46, &dword_188DBE);
        }
        else
        {
          v7 = (_BYTE *)dword_188DBE;
          *(_BYTE *)dword_188DBE = 46;
          if ( *v7 == 10 )
          {
            v9 = fputc(10, &dword_188DBE);
          }
          else
          {
            byte_188DCB |= 0x10u;
            ++dword_188DC2;
            v8 = (char *)dword_188DBE++;
            v9 = *v8;
          }
        }
      }
      *(uint8_t ***)((char *)a1 + 5) = 0;
      result = (int)a1;
      *((_BYTE *)a1 + 4) = 0x80;
    }
  }
  return result;
}
// 162DA4: v9 (stack slot) is unset on one path - the original reads the same uninitialized slot there
// 148337: using guessed type int fputc(_DWORD, _DWORD);
// 188DBE: using guessed type int dword_188DBE;
// 188DC2: using guessed type int dword_188DC2;
// 188DCB: using guessed type char byte_188DCB;
// 188DD2: using guessed type int dword_188DD2;


//----- (00162E63) --------------------------------------------------------
bool sub_162E63(_DWORD *a1, int a2)
{
  uint8_t *v2; // edx
  int v3; // edx
  _BYTE *v4; // eax
  char v6; // [esp+0h] [ebp-1Ch]
  int v7; // [esp+Ch] [ebp-10h]
  int v9; // [esp+14h] [ebp-8h]

  if ( *((uint8_t *)a1 + 4) == 128 )
  {
    if ( *(int *)(*a1 + 4) <= 0 || (*(_BYTE *)(*a1 + 12) & 4) != 0 || *(_BYTE *)(intptr_t)*(uint32_t *)(intptr_t)*a1 == 13 || *(_BYTE *)(intptr_t)*(uint32_t *)(intptr_t)*a1 == 26 )
    {
      v7 = fgetc(*a1);
    }
    else
    {
      --*(_DWORD *)(*a1 + 4);
      v2 = *(uint8_t **)*a1;
      *(_DWORD *)*a1 = v2 + 1;
      v7 = *v2;
    }
    *(_DWORD *)((char *)a1 + 5) = v7;
    if ( *(_DWORD *)((char *)a1 + 5) == -1 )
      FatalError_163233((int)aFatalErrorInIn, v6);
    v3 = *(_DWORD *)((char *)a1 + 9);
    *(_DWORD *)((char *)a1 + 9) = v3 + 1;
    if ( (v3 & 0x7FF) == 0 )
    {
      if ( (byte_188DCB & 4) != 0 || (unsigned int)(dword_188DD2 - dword_188DC2) <= 1 )
      {
        fputc(46, &dword_188DBE);
      }
      else
      {
        v4 = (_BYTE *)dword_188DBE;
        *(_BYTE *)dword_188DBE = 46;
        if ( *v4 == 10 )
        {
          fputc(10, &dword_188DBE);
        }
        else
        {
          byte_188DCB |= 0x10u;
          ++dword_188DC2;
          ++dword_188DBE;
        }
      }
    }
  }
  v9 = (uint8_t)a1[1] & *(_DWORD *)((char *)a1 + 5);
  *((_BYTE *)a1 + 4) >>= 1;
  if ( !*((_BYTE *)a1 + 4) )
    *((_BYTE *)a1 + 4) = 0x80;
  return v9 != 0;
}
// 13C992: using guessed type int fgetc(_DWORD, _DWORD);
// 148337: using guessed type int fputc(_DWORD, _DWORD);
// 188DBE: using guessed type int dword_188DBE;
// 188DC2: using guessed type int dword_188DC2;
// 188DCB: using guessed type char byte_188DCB;
// 188DD2: using guessed type int dword_188DD2;


