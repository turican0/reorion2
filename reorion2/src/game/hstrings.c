#include <stdarg.h>
#include "orion_common.h"

/* HSTRINGS, language (0x7A816 - 0x7AC30) */

//----- (0007A816) --------------------------------------------------------
void LoadHStrings_7A816()
{
  char v0; // al
  int16_t v1; // di
  int v2; // esi
  char v3; // dl
  int v4; // eax
  int64_t v5; // rax
  char v6[200]; // [esp+0h] [ebp-66h] BYREF
  char v7[20]; // [esp+C8h] [ebp+62h] BYREF
  int v8; // [esp+DCh] [ebp+76h]
  int v9; // [esp+E0h] [ebp+7Ah]
  int v10; // [esp+E4h] [ebp+7Eh]

  v10 = 0;
  v9 = 0;
  v0 = language_199CAE;
  v8 = 0;
  if ( (uint8_t)language_199CAE >= 6u )
  {
    language_199CAE = 0;
    v0 = 0;
  }
  switch ( v0 )
  {
    case 1:
      strcpy(v7, "HGSTRNGS.LBX");
      v1 = 15617;
      v2 = 416;
      break;
    case 2:
      strcpy(v7, "HFSTRNGS.LBX");
      v1 = 16525;
      v2 = 280;
      break;
    case 3:
      strcpy(v7, "HSSTRNGS.LBX");
      v1 = 15592;
      v2 = 417;
      break;
    case 4:
      strcpy(v7, "HISTRNGS.LBX");
      v1 = g_orion150 ? 14064 : 14031;   /* 1.50 7A8C8: 36F0h */
      v2 = 370;
      break;
    default:
      strcpy(v7, "HESTRNGS.LBX");
      v1 = 13521;
      v2 = 385;
      break;
  }
  memset(hStringsData_19341C, 0, sizeof(hStringsData_19341C));
  v3 = 0;
  LbxLoadRecordsTo_126C91((int)v7, 0, (int)hStringsData_19341C, 0, 1u, v1);
  while ( !v3 )
  {
    v4 = 0;
    while ( hStringsData_19341C[(int16_t)v10] && (unsigned int)(int16_t)v10 < 0x4074 )
    {
      ++v10;
      ++v4;
    }
    if ( (int16_t)v10 + 1 > 16500 )
      break;
    if ( v4 > v2 )
    {
      v5 = sprintf(v6, "(%s) String #%d Too Long, check terminator (strlen: %i)", v7, (int16_t)v9, v4);
      ExitWithMessage_126487(v6, SHIDWORD(v5));
    }
    ++v10;
    hStringOffsets_1992FC[(int16_t)v9++] = v8;
    v8 = (int16_t)v10;
    if ( (_WORD)v9 == 397 )
      v3 = 1;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x78F45 je epilog funkce */
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1992FC: using guessed type int16_t hStringOffsets_1992FC[462];
// 199CAE: using guessed type char language_199CAE;


//----- (0007A990) --------------------------------------------------------
char *GetHString_7A990( unsigned int a1)
{
  uint16_t v1; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v1 = 0;
  if ( a1 <= 0x18Cu )
    v1 = hStringOffsets_1992FC[(int16_t)a1];
  return &hStringsData_19341C[v1];
}
// 1992FC: using guessed type int16_t hStringOffsets_1992FC[462];


//----- (0007A9B1) --------------------------------------------------------
void sub_7A9B1(int a1, char *a2, int16_t *a3)
{
  unsigned int v3; // eax
  int v4; // eax
  char v5[20]; // [esp+0h] [ebp-14h] BYREF

  if ( !g_orion150 )   /* 1.50 7A9BC: jmp 7A9CC - the race byte stays */
  {
    if ( language_199CAE == 1 )
      language_199CAE = 0;
    language_199CAE = 0;
  }
  LoadHStrings_7A816();
  v3 = LoadRStrings_FECDA();
  LoadEStrings_CDF65(v3, a1, a2);
  v5[0] = 0;
  GetFontsLbxName_7AA33(v5);
  v4 = sub_120526((int)v5);
  sub_7AB13(v4, a1);
  sub_7ABD7();
  LoadTechNames_5DF0A(a1, (int)a2, a3);
  TranslateShipNames_56484();
}
// 199CAE: using guessed type char language_199CAE;


//----- (0007AA05) --------------------------------------------------------
int sub_7AA05()
{
  char v1[20]; // [esp+0h] [ebp-14h] BYREF

  v1[0] = 0;
  GetFontsLbxName_7AA33(v1);
  return sub_120526((int)v1);
}


//----- (0007AA33) --------------------------------------------------------
char *GetFontsLbxName_7AA33(char *a1)
{
  char *v1; // edi
  char *result; // eax
  char *v3; // kr00_4
  char *v4; // esi
  char *v5; // edi
  char *v6; // esi

  v1 = a1;
  LOBYTE(a1) = language_199CAE;
  v3 = a1;
  result = (char *)(uint8_t)language_199CAE;
  switch ( language_199CAE )
  {
    case 1:
      v4 = aFontsgLbx;
      goto LABEL_6;
    case 2:
      v4 = aFontsfLbx;
      goto LABEL_6;
    case 3:
      v4 = aFontssLbx;
      goto LABEL_6;
    case 4:
      v4 = aFontsiLbx;
LABEL_6:
      *(_DWORD *)v1 = *(_DWORD *)v4;
      v6 = v4 + 4;
      v5 = v1 + 4;
      *(_DWORD *)v5 = *(_DWORD *)v6;
      v6 += 4;
      v5 += 4;
      *(_WORD *)v5 = *(_WORD *)v6;
      v5[2] = v6[2];
      break;
    default:
      result = v3;
      strcpy(v1, "fonts.lbx");
      break;
  }
  return result;
}
// 199CAE: using guessed type char language_199CAE;


//----- (0007AA79) --------------------------------------------------------
int SaveLanguageIni_7AA79()
{
  int result; // eax
  int v1; // ecx
  _BYTE v2[80]; // [esp+0h] [ebp-50h] BYREF

  result = fopen(aLanguageIni, aWt);
  v1 = result;
  if ( result )
  {
    itoa((uint8_t)language_199CAE, v2, 10, result);
    fputs(v2, v1);
    return fclose(v1);
  }
  return result;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 138EB6: using guessed type int fputs(_DWORD, _DWORD);
// 199CAE: using guessed type char language_199CAE;


//----- (0007AAD3) --------------------------------------------------------
int GetHeroDataLbxName_7AAD3(_DWORD *a1)
{
  _DWORD *v1; // edi
  int result; // eax
  _DWORD *v3; // kr00_4
  char *v4; // esi
  _DWORD *v5; // edi
  char *v6; // esi

  v1 = a1;
  LOBYTE(a1) = language_199CAE;
  v3 = a1;
  result = (uint8_t)language_199CAE;
  switch ( language_199CAE )
  {
    case 1:
      v4 = aHerodatgLbx;
      break;
    case 2:
      v4 = aHerodatfLbx;
      break;
    case 3:
      v4 = aHerodatsLbx;
      break;
    case 4:
      v4 = aHerodatiLbx;
      break;
    default:
      result = (int)v3;
      v4 = aHerodataLbx;
      break;
  }
  *v1 = *(_DWORD *)v4;
  v6 = v4 + 4;
  v5 = v1 + 1;
  *v5 = *(_DWORD *)v6;
  v6 += 4;
  *++v5 = *(_DWORD *)v6;
  *((_BYTE *)v5 + 4) = v6[4];
  return result;
}
// 199CAE: using guessed type char language_199CAE;


//----- (0007AB13) --------------------------------------------------------
void sub_7AB13(int a1, int a2)
{
  unsigned int v2; // ecx
  int v3; // esi
  _DWORD v4[5]; // [esp+0h] [ebp-18h] BYREF
  int v5; // [esp+14h] [ebp-4h]

  if ( mainPool_192ED4 )
  {
    v5 = 0;
    GetHeroDataLbxName_7AAD3(v4);
    do
    {
      v2 = (int16_t)v5;
      v3 = 59 * (int16_t)v5;
      MarkBlock_1112EC(mainPool_192ED4, a2);
      a2 = 0;
      strcpy((char *)(v3 + leaders_1930DC + 15), (char *)LbxReloadNextRecords_126C37((int)v4, 0, mainPool_192ED4, v2, 1u, 59) + 15);
      ++v5;
      ReleaseBlock_1113CC(mainPool_192ED4, 0);
    }
    while ( (int16_t)v5 < 67 );
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x78F44 je epilog funkce */
}
// 192ED4: using guessed type int mainPool_192ED4;
// 1930DC: using guessed type int leaders_1930DC;


//----- (0007ABA6) --------------------------------------------------------
int sub_7ABA6(int a1)
{
  int v1; // edi
  int result; // eax
  int v3; // kr00_4
  char *v4; // esi

  v1 = a1;
  LOBYTE(a1) = language_199CAE;
  v3 = a1;
  result = (uint8_t)language_199CAE;
  switch ( language_199CAE )
  {
    case 1:
      v4 = aMc;
      break;
    case 4:
      v4 = aBc;
      break;
    default:
      result = v3;
      v4 = aBc;
      break;
  }
  *(_WORD *)v1 = *(_WORD *)v4;
  *(_BYTE *)(v1 + 2) = v4[2];
  return result;
}
// 199CAE: using guessed type char language_199CAE;


//----- (0007ABD7) --------------------------------------------------------
void sub_7ABD7()
{
  int16_t i; // dx
  type_player *v1; // eax

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = &players_197F98[i];
    if ( v1->objective != 100 && (uint8_t)v1->picture < 0x14u )
      strcpy(((_BYTE *)v1) + 21, (char *)dword_192630[(uint8_t)v1->picture]);
  }
}
// 192630: using guessed type int dword_192630[];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0007AC30) --------------------------------------------------------
int sub_7AC30( int a1, int a2, _WORD *a3)
{
  int result; // eax
  int16_t v5; // di

  result = 0;
  do
  {
    v5 = (uint16_t)stars_19306C[a1].planetIndex[(int16_t)result];
    if ( v5 > -1 )
      *(_WORD *)(a2 + 2 * (int16_t)(*a3)++) = v5;
    ++result;
  }
  while ( (int16_t)result < 5 );
  return result;
}
// 19306C: using guessed type int stars_19306C;


