#include <stdarg.h>
#include "orion_common.h"

/* turn messages (0xEEC98 - 0xEFCEA) */

//----- (000EEC98) --------------------------------------------------------
/* wave 183: the original passes 32-bit values to sprintf (Hex-Rays: pointers as
   `(_DWORD)a1` for %s) - PortSprintf32 reads every argument as 32 bits. */
int PortSprintf32(char *out, const char *fmt, ...);
#define sprintf PortSprintf32
char sub_EEC98(int64_t a1)
{
  int v1; // ecx
  int v2; // esi
  char *v3; // eax
  char *v4; // eax
  char *v5; // esi
  char *v6; // edx
  int v7; // eax
  char *v8; // edi
  int v9; // eax
  char *v10; // eax
  char *v11; // edi
  char *v12; // esi
  int v13; // eax
  int v15; // [esp-10h] [ebp-5Eh]
  int v16; // [esp-Ch] [ebp-5Ah]
  char *v17; // [esp-8h] [ebp-56h]
  int v18; // [esp-8h] [ebp-56h]
  char *v19; // [esp-8h] [ebp-56h]
  int v20; // [esp-8h] [ebp-56h]
  int v21; // [esp-4h] [ebp-52h]
  int v22; // [esp-4h] [ebp-52h]
  char *v23; // [esp-4h] [ebp-52h]
  int v24; // [esp-4h] [ebp-52h]
  int v25; // [esp-4h] [ebp-52h]
  int v26; // [esp-4h] [ebp-52h]
  int v27; // [esp-4h] [ebp-52h]
  int v28; // [esp-4h] [ebp-52h]
  char *v29; // [esp+0h] [ebp-4Eh]
  _BYTE v30[200]; // [esp+4h] [ebp-4Ah] BYREF
  char v31[52]; // [esp+CCh] [ebp+7Eh] BYREF
  char v32[20]; // [esp+100h] [ebp+B2h] BYREF

  v29 = (char *)(uintptr_t)(uint32_t)a1;   /* wave 181: v29 saved by the prologue (push eax); wave 183: eax only */
  v1 = HIDWORD(a1);
  LOBYTE(a1) = *(_BYTE *)HIDWORD(a1);
  switch ( *(_BYTE *)HIDWORD(a1) )
  {
    case 0:
      LODWORD(a1) = GetPlanetName_77B28(*(uint8_t *)(HIDWORD(a1) + 2));
      switch ( *(_BYTE *)(HIDWORD(a1) + 3) )
      {
        case 0:
          LOBYTE(a1) = sprintf(
                         v29,
                         (char *)dword_1AAC44,
                         TECHNAME_AT(19 * *(int16_t *)(HIDWORD(a1) + 4)),
                         (_DWORD)a1,
                         *(int16_t *)(HIDWORD(a1) + 6));
          return a1;
        case 1:
          WORD2(a1) = *(_WORD *)(HIDWORD(a1) + 4);
          if ( SWORD2(a1) <= 0 || SWORD2(a1) >= 49 )
          {
            if ( SWORD2(a1) > -100 )
            {
              if ( WORD2(a1) < 0xFFFAu )
              {
                if ( WORD2(a1) >= 0xFFF1u )
                {
                  if ( WORD2(a1) <= 0xFFF1u )
                  {
                    sprintf(v29, (char *)dword_1AAC30, (_DWORD)a1);
                  }
                  else if ( WORD2(a1) == 0xFFF9 )
                  {
                    sprintf(v29, (char *)dword_1AAC2C, (_DWORD)a1);
                  }
                }
              }
              else if ( WORD2(a1) <= 0xFFFAu )
              {
                sprintf(v29, (char *)dword_1AAC18, (_DWORD)a1);
              }
              else if ( WORD2(a1) <= 0xFFFBu )
              {
                sprintf(v29, (char *)dword_1AAC20, (_DWORD)a1);
              }
              else if ( WORD2(a1) == 0xFFFC )
              {
                sprintf(v29, (char *)dword_1AAC04, (_DWORD)a1);
              }
            }
            else
            {
              if ( *(_BYTE *)(v1 + 8) )
                v5 = (char *)dword_1AAC10;
              else
                v5 = (char *)dword_1AABF0;
              sprintf(v29, v5, (_DWORD)a1, -129 * (SWORD2(a1) + 100) + ((uint8_t*)ships_197F9C));
            }
          }
          else
          {
            sprintf(v29, (char *)dword_1AAC3C, (_DWORD)a1, TECHNAME_AT(19 * SWORD2(a1)));
          }
          LODWORD(a1) = *(int16_t *)(v1 + 6);
          if ( (_DWORD)a1 != -1 )
          {
            if ( *(_BYTE *)(v1 + 9) )
              v6 = (char *)dword_1AABF4;
            else
              v6 = (char *)dword_1AAC1C;
            v23 = GetBuildItemNameAI_CF398(*(_WORD *)(v1 + 6));
            LOBYTE(a1) = sprintf(&v29[strlen(v29)], v6, v23);
          }
          return a1;
        case 2:
          v24 = a1;
          if ( *(uint8_t *)(HIDWORD(a1) + 4) >= numPlayers_199998 )
            v7 = dword_1AAC50;
          else
            v7 = (uint8_t*)players_197F98 + 3753 * *(uint8_t *)(HIDWORD(a1) + 4) + 21;
          LOBYTE(a1) = sprintf(v29, (char *)dword_1AAC4C, v7, v24);
          return a1;
        case 3:
          LOBYTE(a1) = sprintf(
                         v29,
                         (char *)dword_1AAC14,
                         3753 * (unsigned int)*(uint8_t *)(HIDWORD(a1) + 4) + (uint8_t*)players_197F98 + 21,
                         (_DWORD)a1);
          return a1;
        case 4:
          if ( *(_BYTE *)(HIDWORD(a1) + 4) )
          {
            if ( *(_BYTE *)(HIDWORD(a1) + 5) )
              LOBYTE(a1) = sprintf(
                             v29,
                             (char *)dword_1AAC00,
                             (_DWORD)a1,
                             *(uint8_t *)(HIDWORD(a1) + 4),
                             *(uint8_t *)(HIDWORD(a1) + 5));
            else
              LOBYTE(a1) = sprintf(v29, (char *)dword_1AAC08, (_DWORD)a1, *(uint8_t *)(HIDWORD(a1) + 4));
          }
          else
          {
            LOBYTE(a1) = sprintf(v29, (char *)dword_1AAC48, (_DWORD)a1, *(uint8_t *)(HIDWORD(a1) + 5));
          }
          return a1;
        case 5:
          v18 = *(uint8_t *)(HIDWORD(a1) + 4);
          if ( *(_BYTE *)(HIDWORD(a1) + 4) == 1 )
            LODWORD(a1) = sprintf(v29, (char *)dword_1AABB0, v18, (_DWORD)a1);
          else
            LODWORD(a1) = sprintf(v29, (char *)dword_1AABC4, v18, (_DWORD)a1);
          HIDWORD(a1) = a1;
          if ( *(_BYTE *)(v1 + 6) )
          {
            v8 = (char *)&v29[a1 - 1];
            do
              ++v8;
            while ( *v8 );
            strcpy(v8, (char *)dword_1AABE0);
            return a1;
          }
          if ( !*(_BYTE *)(v1 + 5) )
            return a1;
          v21 = *(uint8_t *)(v1 + 5);
          if ( *(_BYTE *)(v1 + 5) == 1 )
            v9 = dword_1AABEC;
          else
            v9 = dword_1AABC0;
          v17 = (char *)v9;
          LODWORD(a1) = v29;
          break;
        case 6:
          v25 = a1;
          v19 = (char *)dword_1AABA8;
          goto LABEL_67;
        case 7:
          v25 = a1;
          v19 = (char *)dword_1AAB98;
          goto LABEL_67;
        case 8:
          v25 = a1;
          v19 = (char *)dword_1AABE4;
          goto LABEL_67;
        case 9:
          if ( *(uint8_t *)(HIDWORD(a1) + 4) == currentPlayer_19999C )
          {
            BYTE4(a1) = *(_BYTE *)(HIDWORD(a1) + 6);
            if ( BYTE4(a1) >= *(_BYTE *)(v1 + 5) )
              LOBYTE(a1) = sprintf(v29, (char *)dword_1AABD4, *(uint8_t *)(v1 + 5), (_DWORD)a1);
            else
              LOBYTE(a1) = sprintf(v29, (char *)dword_1AABD0, *(uint8_t *)(v1 + 5), (_DWORD)a1, BYTE4(a1));
          }
          else
          {
            BYTE4(a1) = *(_BYTE *)(HIDWORD(a1) + 6);
            if ( BYTE4(a1) >= *(_BYTE *)(v1 + 5) )
            {
              v26 = a1;
              if ( *(_BYTE *)(v1 + 5) == 1 )
                v10 = (char *)dword_1AABAC;
              else
                v10 = (char *)dword_1AABE8;
              LOBYTE(a1) = sprintf(
                             v29,
                             v10,
                             *(uint8_t *)(v1 + 5),
                             (uint8_t*)players_197F98 + 3753 * (unsigned int)*(uint8_t *)(v1 + 4) + 21,
                             v26);
            }
            else
            {
              v16 = 3753 * *(uint8_t *)(v1 + 4) + (uint8_t*)players_197F98 + 21;
              v15 = *(uint8_t *)(v1 + 5);
              if ( *(_BYTE *)(v1 + 5) == 1 )
                LOBYTE(a1) = sprintf(v29, (char *)dword_1AAB8C, v15, v16, (_DWORD)a1, BYTE4(a1));
              else
                LOBYTE(a1) = sprintf(v29, (char *)dword_1AAB9C, v15, v16, (_DWORD)a1, BYTE4(a1));
            }
          }
          return a1;
        case 0xA:
          v25 = a1;
          v19 = (char *)dword_1AABB8;
          goto LABEL_67;
        case 0xB:
          if ( *(_BYTE *)(HIDWORD(a1) + 4) >= 8u )
            HIDWORD(a1) = dword_1AAC50;
          else
            HIDWORD(a1) = (uint8_t*)players_197F98 + 3753 * *(uint8_t *)(HIDWORD(a1) + 4) + 21;
          LOBYTE(a1) = sprintf(v29, (char *)dword_1AAB94, (_DWORD)a1, HIDWORD(a1));   /* EF258 push edx, push eax */
          return a1;
        default:
          return a1;
      }
      goto LABEL_64;
    case 1:
      LOBYTE(a1) = sprintf(
                     v29,
                     (char *)dword_1AAC28,
                     3753 * *(int16_t *)(HIDWORD(a1) + 2) + (uint8_t*)players_197F98 + 21,
                     3753 * *(int16_t *)(HIDWORD(a1) + 4) + (uint8_t*)players_197F98 + 21);
      return a1;
    case 2:
      LOBYTE(a1) = sprintf(
                     v29,
                     (char *)dword_1AABFC,
                     (uint8_t*)players_197F98 + 3753 * *(int16_t *)(HIDWORD(a1) + 2) + 21,
                     (uint8_t*)players_197F98 + 3753 * *(int16_t *)(HIDWORD(a1) + 4) + 21);
      return a1;
    case 4:
      LOBYTE(a1) = sprintf(
                     v29,
                     (char *)dword_1AAC38,
                     *(int16_t *)(HIDWORD(a1) + 2),
                     *(int16_t *)(HIDWORD(a1) + 4));
      return a1;
    case 5:
      v2 = sprintf(
             v29,
             (char *)dword_1AAC24,
             shipSizeNameA_18003A[ships_197F9C[*(int16_t *)(HIDWORD(a1) + 4)].design.size],
             ((uint8_t*)ships_197F9C) + 129 * *(int16_t *)(HIDWORD(a1) + 4),
             (int16_t)ships_197F9C[*(int16_t *)(HIDWORD(a1) + 4)].design.cost,
             113 * *(int16_t *)(HIDWORD(a1) + 2) + ((uint8_t*)stars_19306C));
      LODWORD(a1) = *(char *)(v1 + 6);
      if ( (_DWORD)a1 == -1 )
        return a1;
      v21 = leaders_1930DC + 59 * *(char *)(v1 + 6);
      v17 = (char *)dword_1AAB70[*(char *)(v1 + 7)];
      v3 = v29;
      goto LABEL_8;
    case 6:
      if ( *(int16_t *)(HIDWORD(a1) + 2) >= numStars_19999A )
        LOBYTE(a1) = sprintf(
                       v29,
                       (char *)dword_1AAC40,
                       shipSizeNameA_18003A[ships_197F9C[*(int16_t *)(HIDWORD(a1) + 6)].design.size],
                       ((uint8_t*)ships_197F9C) + 129 * *(int16_t *)(HIDWORD(a1) + 6),
                       (int16_t)ships_197F9C[*(int16_t *)(HIDWORD(a1) + 6)].design.cost);
      else
        LOBYTE(a1) = sprintf(
                       v29,
                       (char *)dword_1AABF8,
                       shipSizeNameA_18003A[ships_197F9C[*(int16_t *)(HIDWORD(a1) + 6)].design.size],
                       ((uint8_t*)ships_197F9C) + 129 * *(int16_t *)(HIDWORD(a1) + 6),
                       (int16_t)ships_197F9C[*(int16_t *)(HIDWORD(a1) + 6)].design.cost,
                       ((uint8_t*)stars_19306C) + 113 * *(int16_t *)(HIDWORD(a1) + 2),
                       *(int16_t *)(HIDWORD(a1) + 4));
      return a1;
    case 7:
      v22 = dword_1AA3F4[*(int16_t *)(HIDWORD(a1) + 4)];
      LODWORD(a1) = GetPlanetName_77B28(*(_WORD *)(HIDWORD(a1) + 2));
      LODWORD(a1) = sprintf(   /* EEEBB: sprintf_ keeps edx (the record) */
             v29,
             (char *)dword_1AAC34,
             dword_1AA404[*(uint8_t *)(HIDWORD(a1) + 8)],
             (_DWORD)a1,
             v22);
      v2 = a1;
      LODWORD(a1) = *(int16_t *)(HIDWORD(a1) + 6);
      if ( (_DWORD)a1 == -1 )
        return a1;
      v21 = leaders_1930DC + 59 * *(int16_t *)(HIDWORD(a1) + 6);
      v3 = v29;
      v17 = (char *)dword_1AAC0C;
LABEL_8:
      v4 = &v3[v2];
      goto LABEL_65;
    case 8:
      v11 = (char *)v29;
      v12 = (char *)dword_1AABB4;
      goto LABEL_88;
    case 9:
      LODWORD(a1) = *(int16_t *)(HIDWORD(a1) + 2);
      if ( (_DWORD)a1 == -1 )
      {
        v11 = (char *)v29;
        v12 = (char *)dword_1AABD8;
        goto LABEL_88;
      }
      LODWORD(a1) = 129 * a1;
      if ( !*(_BYTE *)(HIDWORD(a1) + 7) )
      {
        v25 = (uint8_t*)players_197F98 + 3753 * *(char *)(((uint8_t*)ships_197F9C) + a1 + 99) + 21;
        v19 = (char *)dword_1AAB90;
        goto LABEL_67;
      }
      HIDWORD(a1) = sprintf(
                      v29,
                      (char *)dword_1AABBC,
                      ((uint8_t*)ships_197F9C) + (int)a1,
                      ((uint8_t*)stars_19306C) + 113 * *(char *)(HIDWORD(a1) + 4));
      LODWORD(a1) = *(char *)(v1 + 5);
      if ( (_DWORD)a1 != -1 )
      {
        v27 = leaders_1930DC + 59 * a1;
        LODWORD(a1) = *(char *)(v1 + 6);
LABEL_94:
        LOBYTE(a1) = sprintf(&v29[HIDWORD(a1)], (char *)dword_1AAB70[(_DWORD)a1], v27);
      }
      return a1;
    case 0xA:
      v25 = (uint8_t*)players_197F98 + 3753 * *(int16_t *)(HIDWORD(a1) + 2) + 21;
      v19 = (char *)dword_1AABC8;
      goto LABEL_67;
    case 0xB:
      if ( *(_WORD *)(HIDWORD(a1) + 2) != 1 )
      {
        v25 = *(int16_t *)(HIDWORD(a1) + 2);
        v19 = (char *)dword_1AABA4;
        goto LABEL_67;
      }
      v11 = (char *)v29;
      v12 = (char *)dword_1AABCC;
LABEL_88:
      strcpy(v11, v12);
      break;
    case 0xC:
      v25 = ((uint8_t*)stars_19306C) + 113 * *(char *)(HIDWORD(a1) + 2);
      v19 = (char *)dword_1AABDC;
      goto LABEL_67;
    case 0xD:
      HIDWORD(a1) = sprintf(v29, (char *)dword_1AABA0, ((uint8_t*)stars_19306C) + 113 * *(char *)(HIDWORD(a1) + 2));
      v27 = leaders_1930DC + 59 * *(char *)(v1 + 3);
      LODWORD(a1) = *(char *)(v1 + 4);
      goto LABEL_94;
    case 0xE:
      v28 = ((uint8_t*)stars_19306C) + 113 * *(uint8_t *)(HIDWORD(a1) + 2);
      v20 = *(uint16_t *)(HIDWORD(a1) + 4);
      if ( *(_WORD *)(HIDWORD(a1) + 4) == 1 )
        v13 = sprintf(v29, (char *)dword_1AAB84, v20, v28);
      else
        v13 = sprintf(v29, (char *)dword_1AAB38, v20, v28);
      LODWORD(a1) = sprintf(&v29[v13], "  %s", (char *)dword_1AAB5C[*(uint8_t *)(v1 + 3)]);
      HIDWORD(a1) = v13 + (int)LODWORD(a1);   /* EF3EC mov edx, eax / EF40F add edx, eax */
      if ( !*(_BYTE *)(v1 + 6) )
        return a1;
      v21 = *(uint8_t *)(v1 + 6);
      LODWORD(a1) = v29;
      v17 = (char *)dword_1AAB68;
LABEL_64:
      v4 = (char *)(HIDWORD(a1) + a1);
LABEL_65:
      LOBYTE(a1) = sprintf(v4, v17, v21);
      return a1;
    case 0xF:
      if ( *(_BYTE *)(HIDWORD(a1) + 2) == *(_BYTE *)(HIDWORD(a1) + 3) )
        strcpy(v31, (char *)dword_1AAB30);
      else
        sprintf(v31, (char *)dword_1AAB3C, (uint8_t*)players_197F98 + 3753 * *(uint8_t *)(HIDWORD(a1) + 3) + (g_orion150 ? 21 : 1));   /* 1.50 0EF44F: sub_1E4F58 - +15h */
      if ( *(uint8_t *)(v1 + 5) == currentPlayer_19999C )
      {
        if ( language_199CAE == 4 )
          LOBYTE(a1) = sprintf(
                         v29,
                         (char *)dword_1AAB6C,
                         leaders_1930DC + 59 * (unsigned int)*(uint8_t *)(v1 + 4),
                         v31,
                         (uint8_t*)players_197F98 + 3753 * (unsigned int)*(uint8_t *)(v1 + 2) + (g_orion150 ? 21 : 1));   /* 1.50 0EF48C: sub_1E4F62 */
        else
          LOBYTE(a1) = sprintf(
                         v29,
                         (char *)dword_1AAB6C,
                         leaders_1930DC + 59 * (unsigned int)*(uint8_t *)(v1 + 4),
                         (uint8_t*)players_197F98 + 3753 * (unsigned int)*(uint8_t *)(v1 + 2) + (g_orion150 ? 21 : 1),   /* 1.50 0EF4CE: sub_1E4F6C */
                         v31);
      }
      else
      {
        v25 = (int)v31;
        v19 = (char *)dword_1AAB88;
LABEL_67:
        LOBYTE(a1) = sprintf(v29, v19, v25);
      }
      break;
    case 0x10:
      v25 = ((uint8_t*)stars_19306C) + 113 * *(uint8_t *)(HIDWORD(a1) + 2);
      v19 = (char *)dword_1AAB7C;
      goto LABEL_67;
    case 0x11:
      LOBYTE(a1) = sprintf(
                     v29,
                     (char *)dword_1AAB48[*(uint8_t *)(HIDWORD(a1) + 2)],
                     3753 * (unsigned int)*(uint8_t *)(HIDWORD(a1) + 3) + (uint8_t*)players_197F98 + 21,
                     (uint8_t*)players_197F98 + 3753 * (unsigned int)*(uint8_t *)(HIDWORD(a1) + 4) + 21);
      return a1;
    case 0x12:
      v25 = ((uint8_t*)stars_19306C) + 113 * *(uint8_t *)(HIDWORD(a1) + 2);
      v19 = (char *)dword_1AAB34;
      goto LABEL_67;
    case 0x13:
      v25 = ((uint8_t*)stars_19306C) + 113 * *(uint8_t *)(HIDWORD(a1) + 2);
      v19 = (char *)dword_1AAB80;
      goto LABEL_67;
    case 0x14:
      if ( *(_BYTE *)(HIDWORD(a1) + 4) )
      {
        LoadKenText_58F1E(104, v32, 19);
        sprintf(
          v30,
          "%s %s %s",
          (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * *(uint8_t *)(HIDWORD(a1) + 3)),
          v32,
          (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * *(uint8_t *)(HIDWORD(a1) + 4)));
      }
      else
      {
        sprintf(v30, "%s", (char *)(intptr_t)*(int *)((char *)&off_17E079 + 13 * *(uint8_t *)(HIDWORD(a1) + 3)));
      }
      LOBYTE(a1) = sprintf(
                     v29,
                     (char *)dword_1AAB40,
                     v30,
                     ((uint8_t*)stars_19306C) + 113 * (unsigned int)*(uint8_t *)(v1 + 2));
      return a1;
    case 0x15:
      v11 = (char *)v29;
      v12 = (char *)dword_1AAB2C;
      goto LABEL_88;
    case 0x16:
      v25 = leaders_1930DC + 59 * *(uint8_t *)(HIDWORD(a1) + 2);
      v19 = (char *)dword_1AAB44;
      goto LABEL_67;
    default:
      return a1;
  }
  return a1;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17EB3D: using guessed type _UNKNOWN *off_17EB3D;
// 18003A: using guessed type _UNKNOWN *off_18003A;
// 19306C: using guessed type int stars_19306C;
// 1930DC: using guessed type int leaders_1930DC;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 197F9C: using guessed type int ships_197F9C;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199CAE: using guessed type char language_199CAE;
// 1AA3F4: using guessed type int dword_1AA3F4[];
// 1AA404: using guessed type int dword_1AA404[];
// 1AAB2C: using guessed type int dword_1AAB2C;
// 1AAB30: using guessed type int dword_1AAB30;
// 1AAB34: using guessed type int dword_1AAB34;
// 1AAB38: using guessed type int dword_1AAB38;
// 1AAB3C: using guessed type int dword_1AAB3C;
// 1AAB40: using guessed type int dword_1AAB40;
// 1AAB44: using guessed type int dword_1AAB44;
// 1AAB48: using guessed type int dword_1AAB48[];
// 1AAB5C: using guessed type int dword_1AAB5C[];
// 1AAB68: using guessed type int dword_1AAB68;
// 1AAB6C: using guessed type int dword_1AAB6C;
// 1AAB70: using guessed type int dword_1AAB70[];
// 1AAB7C: using guessed type int dword_1AAB7C;
// 1AAB80: using guessed type int dword_1AAB80;
// 1AAB84: using guessed type int dword_1AAB84;
// 1AAB88: using guessed type int dword_1AAB88;
// 1AAB8C: using guessed type int dword_1AAB8C;
// 1AAB90: using guessed type int dword_1AAB90;
// 1AAB94: using guessed type int dword_1AAB94;
// 1AAB98: using guessed type int dword_1AAB98;
// 1AAB9C: using guessed type int dword_1AAB9C;
// 1AABA0: using guessed type int dword_1AABA0;
// 1AABA4: using guessed type int dword_1AABA4;
// 1AABA8: using guessed type int dword_1AABA8;
// 1AABAC: using guessed type int dword_1AABAC;
// 1AABB0: using guessed type int dword_1AABB0;
// 1AABB4: using guessed type int dword_1AABB4;
// 1AABB8: using guessed type int dword_1AABB8;
// 1AABBC: using guessed type int dword_1AABBC;
// 1AABC0: using guessed type int dword_1AABC0;
// 1AABC4: using guessed type int dword_1AABC4;
// 1AABC8: using guessed type int dword_1AABC8;
// 1AABCC: using guessed type int dword_1AABCC;
// 1AABD0: using guessed type int dword_1AABD0;
// 1AABD4: using guessed type int dword_1AABD4;
// 1AABD8: using guessed type int dword_1AABD8;
// 1AABDC: using guessed type int dword_1AABDC;
// 1AABE0: using guessed type int dword_1AABE0;
// 1AABE4: using guessed type int dword_1AABE4;
// 1AABE8: using guessed type int dword_1AABE8;
// 1AABEC: using guessed type int dword_1AABEC;
// 1AABF0: using guessed type int dword_1AABF0;
// 1AABF4: using guessed type int dword_1AABF4;
// 1AABF8: using guessed type int dword_1AABF8;
// 1AABFC: using guessed type int dword_1AABFC;
// 1AAC00: using guessed type int dword_1AAC00;
// 1AAC04: using guessed type int dword_1AAC04;
// 1AAC08: using guessed type int dword_1AAC08;
// 1AAC0C: using guessed type int dword_1AAC0C;
// 1AAC10: using guessed type int dword_1AAC10;
// 1AAC14: using guessed type int dword_1AAC14;
// 1AAC18: using guessed type int dword_1AAC18;
// 1AAC1C: using guessed type int dword_1AAC1C;
// 1AAC20: using guessed type int dword_1AAC20;
// 1AAC24: using guessed type int dword_1AAC24;
// 1AAC28: using guessed type int dword_1AAC28;
// 1AAC2C: using guessed type int dword_1AAC2C;
// 1AAC30: using guessed type int dword_1AAC30;
// 1AAC34: using guessed type int dword_1AAC34;
// 1AAC38: using guessed type int dword_1AAC38;
// 1AAC3C: using guessed type int dword_1AAC3C;
// 1AAC40: using guessed type int dword_1AAC40;
// 1AAC44: using guessed type int dword_1AAC44;
// 1AAC48: using guessed type int dword_1AAC48;
// 1AAC4C: using guessed type int dword_1AAC4C;
// 1AAC50: using guessed type int dword_1AAC50;


#undef sprintf

//----- (000EF629) --------------------------------------------------------
uint8_t AddTurnMessage_EF629(int a1, int a2, int a3, int a4, int a5, int a6)
{
  uint8_t result; // al
  uint8_t v7; // dl
  char *v8; // edi
  char *v9; // edi
  unsigned int v10; // esi
  uint8_t v11; // al
  char *v12; // edi

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_14 is read as a word */
  result = a6;
  if ( byte_1AAB24[a6] )
  {
    v7 = byte_1AAB1C[a6];
    if ( v7 >= (uint8_t)byte_1AAB24[a6] )
    {
      v9 = (char *)&turnMessages_1AA414 + 18 * (uint8_t)byte_1AA40C[a6];
      v10 = (unsigned int)&v9[18 * v7 + 18];
      while ( (unsigned int)(v9 + 18) < v10 )
      {
        v11 = *(_BYTE *)(v10 - 17);
        v10 -= 18;
        if ( v11 < (uint8_t)v9[1] )
          v9 = (char *)v10;
      }
      result = v9[1];
      if ( result < BYTE1(a1) )
      {
        *(_DWORD *)v9 = a1;
        v12 = v9 + 4;
        *(_DWORD *)v12 = a2;
        v12 += 4;
        *(_DWORD *)v12 = a3;
        v12 += 4;
        *(_DWORD *)v12 = a4;
        *((_WORD *)v12 + 2) = a5;
      }
    }
    else
    {
      v8 = (char *)&turnMessages_1AA414 + 18 * (uint8_t)byte_1AA40C[a6] + 18 * v7;
      *(_DWORD *)v8 = a1;
      v8 += 4;
      *(_DWORD *)v8 = a2;
      v8 += 4;
      *(_DWORD *)v8 = a3;
      v8 += 4;
      *(_DWORD *)v8 = a4;
      *((_WORD *)v8 + 2) = a5;
      ++byte_1AAB1C[a6];
    }
  }
  return result;
}


//----- (000EF6BE) --------------------------------------------------------
uint8_t AddTurnMessageAllPlayers_EF6BE(int a1, int a2, int a3, int a4, int a5)
{
  int i; // edx
  uint8_t result; // al

  for ( i = numPlayers_199998; i > 0; result = AddTurnMessage_EF629(a1, a2, a3, a4, a5, i) )
    --i;
  return result;
}
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000EF6F0) --------------------------------------------------------
char sub_EF6F0(_BYTE *a1)
{
  char v1; // dl
  int v2; // eax
  char *v3; // eax
  int v4; // eax
  int16_t v5; // bx

  v1 = 0;
  if ( !*a1 )
  {
    v2 = planets_1930D4[(uint8_t)a1[2]].colony;
    if ( v2 != -1 )
    {
      v3 = (char *)((uint8_t*)colonies_192B18 + 361 * v2);
      if ( *v3 == currentPlayer_19999C )
      {
        v1 = 1;
        v4 = (uint8_t*)planets_1930D4 + 17 * *((int16_t *)v3 + 1);
        currentScreen_199A08 = 1;
        returnScreen_199A10 = 9;
        v5 = *(uint8_t *)(v4 + 2);
        LOWORD(v4) = *(uint8_t *)(v4 + 3);
        word_199830 = v5;
        word_199832 = v4;
      }
    }
  }
  return v1;
}
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 1930D4: using guessed type int (uint8_t*)planets_1930D4;
// 199830: using guessed type int16_t word_199830;
// 199832: using guessed type int16_t word_199832;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199A08: using guessed type int16_t currentScreen_199A08;
// 199A10: using guessed type int16_t returnScreen_199A10;


//----- (000EF766) --------------------------------------------------------
uint8_t sub_EF766(int a1, int a2, int a3)
{
  int v4; // edx
  uint8_t result; // al
  int v6; // ebx
  /* wave 182: v7..v11 are one 18-byte record in the frame (ebp-1Ch) */
  _BYTE blkEF766_v7[18];
#define v7 (*(int *)(blkEF766_v7 + 0))
#define v8 (*(int *)(blkEF766_v7 + 4))
#define v9 (*(int *)(blkEF766_v7 + 8))
#define v10 (*(int *)(blkEF766_v7 + 12))
#define v11 (*(int16_t *)(blkEF766_v7 + 16))
  int v12; // [esp+14h] [ebp-8h]
  int v13; // [esp+18h] [ebp-4h]

  v12 = a2;
  v13 = a3;
  v7 = v8 = v9 = v10 = v11 = 0;   /* wave 184: was memset(&v7, 0, 18) - the 18-byte message is 5 separate locals here */
  LOBYTE(v7) = 17;
  v4 = numPlayers_199998;
  BYTE2(v7) = v13;
  result = v12;
  HIBYTE(v7) = a1;
  LOBYTE(v8) = v12;
  v6 = 3753 * numPlayers_199998;
  while ( v4 > 0 )
  {
    v6 -= 3753;
    --v4;
    if ( v13 == 4 )
    {
      if ( v4 == a1 || v4 == v12 )
        goto LABEL_8;
    }
    else if ( *(_BYTE *)(a1 + v6 + (uint8_t*)players_197F98 + 1412) || *(_BYTE *)(v12 + v6 + (uint8_t*)players_197F98 + 1412) )
    {
LABEL_8:
      result = AddTurnMessage_EF629(v7, v8, v9, v10, v11, v4);
    }
  }
  return result;
#undef v7
#undef v8
#undef v9
#undef v10
#undef v11
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000EF7FD) --------------------------------------------------------
uint8_t sub_EF7FD(int a1, int a2)
{
  return sub_EF766(a1, a2, 0);
}


//----- (000EF807) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xEF800 */
int sub_EF807(int a1, int a2)
{
  int r1;

  r1 = sub_EF766(a1, a2, 1);
  return r1;
}


//----- (000EF80F) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xEF800 */
int sub_EF80F(int a1, int a2)
{
  int r1;

  r1 = sub_EF766(a1, a2, 2);
  return r1;
}


//----- (000EF817) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xEF800 */
int sub_EF817(int a1, int a2)
{
  int r1;

  r1 = sub_EF766(a1, a2, 3);
  return r1;
}


//----- (000EF81F) --------------------------------------------------------
/* wave 182: generated by tools/compare/jumpout_gen.py - the original
   jumps into the tail at 0xEF800 */
int sub_EF81F(int a1, int a2)
{
  int r1;

  r1 = sub_EF766(a1, a2, 4);
  return r1;
}


//----- (000EF827) --------------------------------------------------------
void sub_EF827()
{
  int i; // ecx
  int v1; // ecx
  int v2; // ecx
  int v3; // edx
  int64_t v4; // rax
  int v5; // eax
  int v6; // ecx
  /* wave 182: v7..v8 are one 18-byte record in the frame (ebp-16h) */
  _BYTE blkEF827_v7[18];
#define v7 ((int *)(blkEF827_v7 + 0))
#define v8 (*(int16_t *)(blkEF827_v7 + 16))
  int v9 = 0; // [esp+14h] [ebp-2h]
  int v10; // [esp+18h] [ebp+2h]
  int v11; // [esp+1Ch] [ebp+6h]
  int v12; // [esp+20h] [ebp+Ah]
  int16_t v13; // [esp+24h] [ebp+Eh]
  int v14; // [esp+28h] [ebp+12h]
  int v15; // [esp+2Ch] [ebp+16h]
  int v16; // [esp+30h] [ebp+1Ah]
  int v17; // [esp+34h] [ebp+1Eh]
  int16_t v18; // [esp+38h] [ebp+22h]
  /* wave 182: v19..v20 are one 18-byte record in the frame (ebp+26h) */
  _BYTE blkEF827_v19[18];
#define v19 ((int *)(blkEF827_v19 + 0))
#define v20 (*(int16_t *)(blkEF827_v19 + 16))
  /* wave 182: v21..v22 are one 18-byte record in the frame (ebp+3Ah) */
  _BYTE blkEF827_v21[18];
#define v21 ((int *)(blkEF827_v21 + 0))
#define v22 (*(int16_t *)(blkEF827_v21 + 16))
  /* wave 182: v23..v24 are one 18-byte record in the frame (ebp+4Eh) */
  _BYTE blkEF827_v23[18];
#define v23 ((int *)(blkEF827_v23 + 0))
#define v24 (*(int16_t *)(blkEF827_v23 + 16))
  /* wave 182: v25..v26 are one 18-byte record in the frame (ebp+62h) */
  _BYTE blkEF827_v25[18];
#define v25 ((int *)(blkEF827_v25 + 0))
#define v26 (*(int16_t *)(blkEF827_v25 + 16))
  int v27; // [esp+8Ch] [ebp+76h]
  int v28; // [esp+90h] [ebp+7Ah]
  int v29; // [esp+94h] [ebp+7Eh] BYREF

  if ( IsEvent9Active_233FA() )
  {
    memset(v21, 0, 18);
    LOBYTE(v21[0]) = 8;
    for ( i = numPlayers_199998; i > 0; AddTurnMessage_EF629(v21[0], v21[1], v21[2], v21[3], v22, i) )
      --i;
  }
  v1 = numColonies_199996;
  v28 = 361 * numColonies_199996;
  while ( v1 > 0 )
  {
    v28 -= 361;
    --v1;
    v27 = *(char *)(v28 + (uint8_t*)colonies_192B18);
    if ( v27 >= 0 )
    {
      if ( IsEvent16AtColony_234B8(v1) )
      {
        memset(v7, 0, 18);
        LOBYTE(v7[0]) = 0;
        BYTE2(v7[0]) = *(_BYTE *)(v28 + (uint8_t*)colonies_192B18 + 2);
        HIBYTE(v7[0]) = 6;
        AddTurnMessage_EF629(v7[0], v7[1], v7[2], v7[3], v8, v27);
      }
      if ( IsEvent17AtColony_23509(v1) )
      {
        memset(v23, 0, 18);
        LOBYTE(v23[0]) = 0;
        BYTE2(v23[0]) = *(_BYTE *)(v28 + (uint8_t*)colonies_192B18 + 2);
        HIBYTE(v23[0]) = 7;
        AddTurnMessage_EF629(v23[0], v23[1], v23[2], v23[3], v24, v27);
      }
      if ( sub_23536(v1) )
      {
        memset(v25, 0, 18);
        LOBYTE(v25[0]) = 0;
        BYTE2(v25[0]) = *(_BYTE *)(v28 + (uint8_t*)colonies_192B18 + 2);
        HIBYTE(v25[0]) = 8;
        AddTurnMessage_EF629(v25[0], v25[1], v25[2], v25[3], v26, v27);
      }
    }
  }
  v2 = numStars_19999A;
  while ( v2 > 0 )
  {
    if ( IsEvent25AtStar_242CF(--v2) )
    {
      memset(v19, 0, 18);
      LOBYTE(v19[0]) = 16;
      v3 = numPlayers_199998;
      BYTE2(v19[0]) = v2;
      while ( v3 > 0 )
        AddTurnMessage_EF629(v19[0], v19[1], v19[2], v19[3], v20, --v3);
    }
  }
  if ( stardate_192FD8 == 35023 )
  {
    v4 = time(0);
    v29 = v4;
    v5 = ((int(*)())(void*)localtime)((int)&v29, (time_t *)HIDWORD(v4));
    if ( *(_DWORD *)(v5 + 16) == 3 && *(_DWORD *)(v5 + 12) == 1 )
    {
      LOBYTE(v9) = 21;
      v6 = numPlayers_199998;
      v14 = v9;
      v15 = v10;
      v16 = v11;
      v17 = v12;
      v18 = v13;
      while ( v6 > 0 )
        AddTurnMessage_EF629(v14, v15, v16, v17, v18, --v6);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xEEBF2 je epilog funkce */
#undef v21
#undef v22
#undef v7
#undef v8
#undef v23
#undef v24
#undef v25
#undef v26
#undef v19
#undef v20
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13C905: using guessed type int64_t time(_DWORD);
// 192B18: using guessed type int (uint8_t*)colonies_192B18;
// 192FD8: using guessed type int stardate_192FD8;
// 199996: using guessed type int16_t numColonies_199996;
// 199998: using guessed type int16_t numPlayers_199998;
// 19999A: using guessed type int16_t numStars_19999A;


//----- (000EFABA) --------------------------------------------------------
int sub_EFABA( int a1, int a2)
{
  int v2; // esi
  int16_t v3; // di
  int16_t v4; // cx
  _WORD *v5; // eax
  int16_t v6; // dx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  v3 = *(_WORD *)(netScreenState_192680 + 243);
  v4 = 36 * a2 + 65 + *(_WORD *)(netScreenState_192680 + 245);
  v5 = (_WORD *)LbxCacheLoad_127C27(
                  (int)aMultigmLbx,
                  (int16_t)(8 * players_197F98[a1].picture
                          + 46
                          + players_197F98[a1].color),
                  lbxCachePool_193174);
  if ( g_orion150 )   /* 1.50 EFB34 call 1E0224: the player's 2-byte text from 23E686, no text hook */
    v6 = AddHiddenField_11438B_131(v3 + 40, v4, v3 + 40 + *v5, v4 + v5[1], (_BYTE *)Hook150_Eseg(0x23E686 + 2 * v2), 41);
  else
    v6 = AddHiddenField_11438B(v3 + 40, v4, v3 + 40 + *v5, v4 + v5[1], &unk_17A061, 41);
  result = v2;
  *(_WORD *)(netScreenState_192680 + 2 * v2 + 167) = v6;
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000EFB50) --------------------------------------------------------
int sub_EFB50()
{
  int v0; // eax
  int v1; // edx
  int16_t v2; // di
  int v3; // edx
  int v4; // eax
  int v5; // edx
  int v6; // edx
  int result; // eax
  uint16_t v8; // dx
  int v9; // [esp+0h] [ebp-Ch]
  int v10; // [esp+8h] [ebp-4h]

  ClearFields_11C2F0();
  v10 = 0;
  v0 = 0;
  do
  {
    v1 = (int16_t)v0++;
    *(_WORD *)(netScreenState_192680 + 2 * v1 + 187) = -1000;
  }
  while ( (int16_t)v0 < 8 );
  v2 = 0;
  v9 = 64;
  while ( v2 < numPlayers_199998 )
  {
    v3 = 3753 * v2 + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v3 + 40) != 100 || *(_BYTE *)(v2 + netScreenState_192680 + 260) || *(_BYTE *)(v3 + 36) )
    {
      v4 = netScreenState_192680;
      v5 = 2 * v2;
      *(_WORD *)(v5 + netScreenState_192680 + 187) = -1000;
      *(_WORD *)(v5 + v4 + 167) = -1000;
    }
    else
    {
      *(_WORD *)(netScreenState_192680 + 2 * v2 + 187) = AddHiddenField_11438B(
                                                  *(_WORD *)(netScreenState_192680 + 243) + 106,
                                                  v9 + *(_WORD *)(netScreenState_192680 + 245),
                                                  *(_WORD *)(netScreenState_192680 + 243) + 435,
                                                  v9 + *(_WORD *)(netScreenState_192680 + 245) + 29,
                                                  &unk_17A061,
                                                  41);
      v9 += 36;
      sub_EFABA(v2, v10++);
    }
    ++v2;
  }
  v6 = LbxCacheLoad_127C27((int)aMultigmLbx, 27, lbxCachePool_193174);
  result = netScreenState_192680;
  *(_DWORD *)(netScreenState_192680 + 35) = v6;
  if ( *(_BYTE *)(result + 259) )
  {
    v8 = (uint16_t)AddButtonField_1151B0(
                             *(_WORD *)(result + 243),
                             *(_WORD *)(result + 245)
                           + *(_WORD *)(*(_DWORD *)(result + 35) + 2)
                           + *(_WORD *)(*(_DWORD *)(result + 39) + 2) * (*(_WORD *)(result + 481) - 1)
                           + *(_WORD *)(*(_DWORD *)(result + 43) + 2)
                           + 1,
                             (int)&unk_17A061,
                             ((_WORD *)(uintptr_t)*(uint32_t *)(result + 143)),
                             aS_21,
                             40);
    result = netScreenState_192680;
    *(_WORD *)(netScreenState_192680 + 237) = v8;
  }
  else
  {
    *(_WORD *)(result + 237) = -1000;
  }
  return result;
}
// 192680: using guessed type int netScreenState_192680;
// 193174: using guessed type int lbxCachePool_193174;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000EFCEA) --------------------------------------------------------
int sub_EFCEA(int a1, int a2)
{
  int v2 = 0; // eax
  int v3 = 0; // edx
  char *v4; // eax
  int16_t v5; // ax
  int16_t v6; // dx
  int result; // eax
  _BYTE v8[80]; // [esp+0h] [ebp-74h] BYREF
  _BYTE v9[8]; // [esp+50h] [ebp-24h] BYREF
  _BYTE v10[8]; // [esp+58h] [ebp-1Ch] BYREF
  int v11; // [esp+60h] [ebp-14h]
  int v12; // [esp+64h] [ebp-10h]
  _BYTE v13[4]; // [esp+68h] [ebp-Ch] BYREF
  _BYTE v14[4]; // [esp+6Ch] [ebp-8h] BYREF
  char v15[4]; // [esp+70h] [ebp-4h] BYREF

  HIWORD(v2) = HIWORD(netScreenState_192680);
  LOWORD(a2) = *(_WORD *)(netScreenState_192680 + 243);
  LOWORD(v2) = *(_WORD *)(netScreenState_192680 + 245);
  v11 = v2;
  ClearFields_11C2F0();
  v12 = a2;
  HIWORD(v3) = HIWORD(v11);
  LOWORD(v3) = *(_WORD *)(netScreenState_192680 + 191) + v11;
  v11 = v3 + 187;
  sub_F30B9(currentPlayer_19999C, v15, v14, v13);
  byte_199F34 = v14[0] + 1;
  qmemcpy(
    v10,
    BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), (uint8_t)v15[0] + 1, v13[0] + 2),
    sizeof(v10));
  byte_199F34 = v14[0] + 3;
  v4 = BuildColorRamp_8E5C5(*(uint8_t *)(netScreenState_192680 + 270), (uint8_t)v15[0] + 1, v13[0] + 4);
  v12 += 25;
  qmemcpy(v9, v4, sizeof(v9));
  SetFontStyle_120BB5(*(uint8_t *)(netScreenState_192680 + 270), (int)v10);
  SetFontColors3_120F07((int)v9);
  sprintf(v8, "(%s)  ", (char *)((uint8_t*)players_197F98 + 3753 * currentPlayer_19999C + 1));
  v5 = GetStringWidth_12066F((int)v8);
  byte_1AAC54 = 0;
  *(_WORD *)(netScreenState_192680 + 187) = (uint16_t)sub_115BEA(
                                                       v12 + v5,
                                                       v11,
                                                       570 - v5 - 3,
                                                       17,
                                                       (int)&byte_1AAC54,
                                                       80,
                                                       0,
                                                       0,
                                                       41,
                                                       0);
  v6 = AddHiddenField_11438B(0, 0, 639, 479, &off_17A06B, 41);
  result = netScreenState_192680;
  *(_WORD *)(netScreenState_192680 + 189) = v6;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 17A06B: using guessed type _UNKNOWN *off_17A06B;
// 192680: using guessed type int netScreenState_192680;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19999C: using guessed type int16_t currentPlayer_19999C;
// 199F34: using guessed type char byte_199F34;
// 1AAC54: using guessed type char byte_1AAC54;


