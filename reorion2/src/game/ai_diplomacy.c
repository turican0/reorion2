#include <stdarg.h>
#include "orion_common.h"

/* AI trade and treaty choices (0x252D5 - 0x286E8) */

//----- (000252D5) --------------------------------------------------------
void sub_252D5()
{
  int16_t i; // bx
  int16_t j; // dx
  int v2; // eax
  int v3; // esi
  int v4; // eax
  int v5; // esi
  int v6; // eax
  int v7; // esi
  int v8; // eax
  signed int v9; // esi
  int v10; // eax
  int16_t v11; // si
  int v12; // eax
  int v13; // [esp+0h] [ebp-Ch]
  int v14; // [esp+4h] [ebp-8h]
  int16_t v15; // [esp+8h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = (uint8_t*)players_197F98 + 3753 * i;
      if ( *(_BYTE *)(v2 + 40) != 100 && players_197F98[j].objective != 100 )
      {
        v3 = v2 + 2 * j;
        if ( *(_WORD *)(v3 + 1631) )
        {
          v4 = j + v2;
          if ( *(_BYTE *)(v4 + 1615) )
          {
            if ( *(_WORD *)(v3 + 1631) != 10000 )
            {
              if ( *(char *)(v4 + 1575) >= 1 && *(char *)(v4 + 1575) <= 3
                || (v5 = (uint8_t*)players_197F98 + 3753 * i, v6 = v5 + j, *(_BYTE *)(v6 + 1583))
                || *(_BYTE *)(v6 + 1591)
                || *(int16_t *)(v5 + 2 * j + 1599) < 0 )
              {
                v15 = 2;
              }
              else
              {
                v15 = 1;
              }
              v14 = 3753 * i;
              v7 = v14 + (uint8_t*)players_197F98;
              v8 = v14 + (uint8_t*)players_197F98 + 2 * j;
              if ( *(int16_t *)(v8 + 1631) <= 0 )
              {
                if ( *(_BYTE *)(v7 + 39) == 4 && *(_BYTE *)(j + v7 + 1831) == 1 )
                  v11 = -2 * *(_WORD *)(v8 + 1631) + word_180CE8;
                else
                  v11 = word_180CDC[players_197F98[i].personality]
                      - 2 * *(_WORD *)((uint8_t*)players_197F98 + 3753 * i + 2 * j + 1631);
                if ( (int)Random_1247A0(0x64u) < v11 || v15 == 2 )
                {
                  v12 = j + (uint8_t*)players_197F98 + 3753 * i;
                  v13 = (uint8_t*)players_197F98;
                  *(_BYTE *)(v12 + 1823) += v15;
                  *(_BYTE *)(v13 + 3753 * j + i + 1823) = *(_BYTE *)(v12 + 1823);
                }
                else
                {
                  *(_BYTE *)((uint8_t*)players_197F98 + 3753 * i + j + 1615) = 0;
                }
              }
              else
              {
                v9 = (int16_t)(2 * *(_WORD *)(v8 + 1631));
                if ( (int)Random_1247A0(0x64u) >= v9 )
                {
                  *(_BYTE *)(j + v14 + (uint8_t*)players_197F98 + 1615) = 0;
                }
                else
                {
                  v10 = j + v14 + (uint8_t*)players_197F98;
                  if ( (char)--*(_BYTE *)(v10 + 1823) < 0 )
                    *(_BYTE *)(v10 + 1823) = 0;
                  *(_BYTE *)(3753 * j + (uint8_t*)players_197F98 + i + 1823) = *(_BYTE *)(j + (uint8_t*)players_197F98 + 3753 * i + 1823);
                }
              }
            }
          }
        }
      }
    }
  }
}
// 180CDC: using guessed type int16_t word_180CDC[];
// 180CE8: using guessed type int16_t word_180CE8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (0002552D) --------------------------------------------------------
void sub_2552D()
{
  int16_t v0; // di
  int16_t i; // si
  int v2; // ebx
  _BYTE *v3; // eax
  int v4; // ebx
  int v5; // ecx
  int j; // eax
  int v7; // eax
  int16_t v8; // dx
  int16_t v9; // bx
  int16_t v10; // ax
  int v11; // eax
  int v12; // edx
  int v13; // edx
  int v14; // eax
  int v15; // edx
  int v16; // eax
  int v17; // ebx
  unsigned int v18; // ebx
  int v19; // ecx
  int v20; // edx
  int v21; // eax
  int v22; // edx
  int16_t v23; // ax
  int v24; // [esp+4h] [ebp-50h]
  int v25; // [esp+8h] [ebp-4Ch]
  int v26; // [esp+8h] [ebp-4Ch]
  int v27; // [esp+18h] [ebp-3Ch]
  int v28; // [esp+20h] [ebp-34h]
  int v29; // [esp+2Ch] [ebp-28h]
  signed int v30; // [esp+38h] [ebp-1Ch]
  int v31; // [esp+44h] [ebp-10h]
  int v32; // [esp+4Ch] [ebp-8h]
  int v33; // [esp+50h] [ebp-4h]

  v0 = 0;
LABEL_72:
  if ( v0 >= numPlayers_199998 )
  {
    sub_25BC6();
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x25526 je epilog funkce */
  }
  for ( i = 0; ; ++i )
  {
    if ( i >= numPlayers_199998 )
    {
      ++v0;
      goto LABEL_72;
    }
    v28 = 3753 * v0;
    if ( *(_BYTE *)((uint8_t*)players_197F98 + v28 + 40) != 100 )
    {
      v2 = 3753 * i + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v2 + 40) != 100
        && !*(_BYTE *)((uint8_t*)players_197F98 + v28 + 2226)
        && !*(_BYTE *)(v2 + 2226)
        && v0 != i
        && Random_1247A0(250 - 40 * (uint8_t)difficulty_199CB0) == 1 )
      {
        v3 = (_BYTE *)(v28 + (uint8_t*)players_197F98 + i);
        if ( v3[1412] == 1 )
          break;
      }
    }
LABEL_69:
    ;
  }
  if ( (char)v3[1575] >= 4 || *(int16_t *)(v28 + (uint8_t*)players_197F98 + 2 * i + 1679) < -30 )
  {
LABEL_68:
    sub_25AD2(v0, i);
    LowerRelations_524C3(v0, i);
    LowerRelations_524C3(v0, i);
    LowerRelations_524C3(v0, i);
    goto LABEL_69;
  }
  v4 = (char)v3[1751];
  v5 = v4 + (char)v3[1559];
  if ( v3[1575] == 1 )
    v5 = v4 + (char)v3[1559] + 20;
  if ( *(_BYTE *)(i + (uint8_t*)players_197F98 + 3753 * v0 + 1575) == 2 )
    v5 += 40;
  if ( *(_BYTE *)(3753 * v0 + (uint8_t*)players_197F98 + i + 1583) )
    v5 += 20;
  for ( j = 0; j < numPlayers_199998; ++j )
  {
    if ( j != v0 && j != i )
    {
      if ( *(char *)((uint8_t*)players_197F98 + 3753 * v0 + j + 1575) >= 4 )
        v5 += 10;
      if ( *(char *)((uint8_t*)players_197F98 + 3753 * i + j + 1575) >= 4 )
        v5 += 20;
      if ( *(char *)((uint8_t*)players_197F98 + 3753 * i + j + 1823) > 0 )
        v5 += 5;
    }
  }
  v33 = 0;
  v7 = 0;
  v32 = 0;
  v31 = 0;
  while ( v7 < numPlayers_199998 )
  {
    if ( v7 != v0 && v7 != i )
    {
      if ( *(char *)((uint8_t*)players_197F98 + 3753 * i + v7 + 1575) >= 4 )
      {
        if ( *(_BYTE *)(v31 + (uint8_t*)players_197F98 + 40) == 100 )
          ++v33;
        else
          ++v32;
      }
      if ( *(char *)((uint8_t*)players_197F98 + 3753 * v0 + v7 + 1575) >= 4 )
      {
        if ( *(_BYTE *)(v31 + (uint8_t*)players_197F98 + 40) == 100 )
          ++v33;
        else
          ++v32;
      }
    }
    v31 += 3753;
    ++v7;
  }
  v24 = 3753 * v0;
  v8 = i;
  v25 = *(int16_t *)((uint8_t*)players_197F98 + v24 + 2 * i + 1679);
  v30 = word_180CCC[*(uint8_t *)(v24 + (uint8_t*)players_197F98 + 39)]
      + word_180CCC[players_197F98[i].personality]
      + 50 * v33
      + v5
      + Random_1247A0(0x64u)
      + v25;
  if ( v30 < 200 || *(_BYTE *)(i + v24 + (uint8_t*)players_197F98 + 1575) != 1 || v32 )
  {
    if ( v30 < 100 )
      goto LABEL_51;
    v8 = i;
    v11 = i + 3753 * v0 + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v11 + 1575) == 1 || *(_BYTE *)(v11 + 1575) == 2 )
      goto LABEL_51;
    v9 = 1;
    v10 = v0;
  }
  else
  {
    v9 = 2;
    v10 = v0;
  }
  sub_5232E(v10, v8, v9);
LABEL_51:
  v27 = 3753 * v0;
  v12 = *(int16_t *)(v27 + (uint8_t*)players_197F98 + 2 * i + 1695);
  v26 = v12 + v5 + Random_1247A0(0x64u);
  v13 = (uint8_t*)players_197F98 + 3753 * i;
  v29 = word_180CCC[*(uint8_t *)(v13 + 39)] + v26;
  if ( v29 <= 110 || (v14 = i + v27 + (uint8_t*)players_197F98, *(_BYTE *)(v14 + 1591)) )
  {
    if ( v29 > 80 )
    {
      v15 = (uint8_t*)players_197F98;
      v16 = i + (uint8_t*)players_197F98 + 3753 * v0;
      if ( !*(_BYTE *)(v16 + 1583) )
      {
        *(_BYTE *)(v16 + 1583) = 1;
        *(_BYTE *)(v0 + v15 + 3753 * i + 1583) = 1;
      }
    }
  }
  else
  {
    *(_BYTE *)(v14 + 1591) = 1;
    *(_BYTE *)(v0 + v13 + 1591) = 1;
  }
  v17 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * v0 + 2 * i + 1679);
  v18 = word_180CCC[players_197F98[i].personality] + v5 + Random_1247A0(0x64u) + v17;
  v19 = 0;
  v20 = 0;
  while ( v19 < numPlayers_199998 )
  {
    if ( *(int16_t *)(3753 * v0 + (uint8_t*)players_197F98 + 2 * i + 1599) < 0 )
      v20 = 1;
    ++v19;
  }
  if ( (int)(word_180CCC[players_197F98[v0].personality] + v18) > 150 && !v20 )
  {
    v21 = sub_500CF(v0, i);   /* wave 184: the result was dropped */
    if ( v21 < 100 && (uint16_t)players_197F98[v0].bcProduced < (uint16_t)players_197F98[i].bcProduced )
    {
      v22 = (uint8_t)difficulty_199CB0 + 1;
      if ( (int)Random_1247A0(0x14u) <= v22 )
      {
        Random_1247A0(4u);
        sub_52049(v0, i, 2);
        v23 = Random_1247A0(3u);
        AddRelationEvent_4E3B5((int16_t)(v23 + 3), v0, i, 14, 0, 0);
      }
    }
  }
  goto LABEL_68;
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00025AD2) --------------------------------------------------------
int sub_25AD2( int a1, int a2)
{
  int v4; // edx
  int result; // eax
  _BYTE *v6; // eax
  int v7 = 0; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 3753 * a1 + (uint8_t*)players_197F98;
  result = a2;
  if ( *(_BYTE *)(v4 + a2 + 1575) == 2 )
  {
    for ( LOWORD(v7) = 0; ; LOWORD(v7) = v7 + 1 )
    {
      result = v7;
      if ( (int16_t)v7 >= numPlayers_199998 )
        break;
      if ( a1 != (_WORD)v7 && *(char *)((int16_t)v7 + (uint8_t*)players_197F98 + 3753 * a2 + 1575) >= 4 )
      {
        v6 = (_BYTE *)((int16_t)v7 + (uint8_t*)players_197F98 + 3753 * a1);
        if ( (char)v6[1575] < 4 && v6[1412] == 1 && v6[1429] == 1 )
        {
          if ( players_197F98[(int16_t)v7].objective == 100 )
            AddRelationEvent_4E3B5(-10000, v7, a1, 19, 0, 0);
          *(_BYTE *)(a2 + 3753 * a1 + (uint8_t*)players_197F98 + 1927) = v7;
          DeclareWar_51078(a1, v7);
        }
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00025BC6) --------------------------------------------------------
void sub_25BC6()
{
  int i; // esi
  int j; // ebx
  int v2; // eax
  int v3; // edi
  int16_t v4; // [esp+8h] [ebp-8h]

  for ( i = 0; (int16_t)i < numPlayers_199998; ++i )
  {
    for ( j = i + 1; (int16_t)j < numPlayers_199998; ++j )
    {
      v4 = i + 1;
      while ( (int16_t)j < numPlayers_199998 )
      {
        v2 = (uint8_t*)players_197F98 + 3753 * (int16_t)i;
        if ( *(_BYTE *)(v2 + 40) != 100 )
        {
          v3 = 3753 * (int16_t)j + (uint8_t*)players_197F98;
          if ( *(_BYTE *)(v3 + 40) != 100
            && *(char *)(v4 + v3 + 1575) >= 4
            && *(_BYTE *)((int16_t)j + v2 + 1575) == 2
            && *(_BYTE *)(v4 + v2 + 1575) == 2 )
          {
            BreakTreaty_5138E(i, j);
            BreakTreaty_5138E(i, v4);
          }
        }
        ++j;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x25526 je epilog funkce */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00025C7C) --------------------------------------------------------
void sub_25C7C()
{
  int16_t i; // di
  int16_t j; // si
  int v2; // ebx
  int v3; // eax
  int v4; // eax
  int v5; // edx
  int16_t v6; // ax

  if ( !((stardate_192FD8 - 35000) % 2) )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        if ( i != j )
        {
          v2 = 3753 * i;
          if ( *(_BYTE *)((uint8_t*)players_197F98 + v2 + 40) != 100 )
          {
            v3 = 3753 * j + (uint8_t*)players_197F98;
            if ( *(_BYTE *)(v3 + 40) != 100 && *(int16_t *)(v3 + 1548) > 0 )
            {
              v4 = i + v3;
              if ( *(_BYTE *)(v4 + 1575) != 2
                && *(_BYTE *)(v4 + 1575) != 3
                && *(int16_t *)((uint8_t*)players_197F98 + v2 + 1548) > 3 * ((uint8_t)galaxySize_199CB2 + 1)
                && Random_1247A0(4u) == 1 )
              {
                v5 = (3 * ((uint8_t)galaxySize_199CB2 + 1) - *(int16_t *)(v2 + (uint8_t*)players_197F98 + 1548))
                   / ((uint8_t)galaxySize_199CB2 + 6 - (uint8_t)difficulty_199CB0);
                v6 = 4 * ((int)(v5 * Random_1247A0(4u)) / 3);
                if ( *(_BYTE *)((uint8_t*)players_197F98 + v2 + 40) != 100 )
                  v6 /= 2;
                AddRelationEvent_4E3B5(v6, i, j, 8, 0, 0);
              }
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x25526 je epilog funkce */
}
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;
// 199CB2: using guessed type char galaxySize_199CB2;


//----- (00025DF1) --------------------------------------------------------
void sub_25DF1()
{
  int16_t i; // si
  int v1; // edx
  int16_t j; // ax
  int v3; // ebx
  int v4; // edx
  int16_t k; // cx
  int v6; // eax
  int v7; // eax
  int16_t m; // di
  int v9; // eax
  _BYTE *v10; // eax
  int v11; // eax
  int v12; // edx
  int v13; // edx
  int16_t n; // cx
  int v15; // eax
  int v16; // eax
  int v17; // eax
  signed int v18; // edx
  int16_t ii; // cx
  int v20; // eax
  int v21; // eax
  int v22; // eax
  int16_t jj; // cx
  int v24; // eax
  int v25; // edi
  _BYTE *v26; // eax
  int16_t kk; // cx
  int v28; // eax
  int16_t mm; // bx
  int v30; // eax
  int16_t nn; // cx
  int v32; // eax
  int v33; // ebx
  int v34; // edx
  int16_t v35; // dx
  int16_t v36; // bx
  int16_t i1; // di
  int v38; // eax
  int v39; // eax
  int16_t v40; // ax
  int v41; // eax
  int16_t i2; // ax
  int v43; // ebx
  int16_t i3; // cx
  int v45; // ebx
  int16_t i4; // di
  int v47; // edx
  int16_t v48; // di
  int16_t i5; // ax
  int v50; // ebx
  int16_t v51; // ax
  int16_t v52; // di
  int v53 = 0; // eax
  _WORD v54[16]; // [esp+0h] [ebp-58h]
  int v55; // [esp+20h] [ebp-38h]
  int v56; // [esp+24h] [ebp-34h]
  int v57; // [esp+28h] [ebp-30h]
  int v58; // [esp+2Ch] [ebp-2Ch]
  int v59; // [esp+30h] [ebp-28h]
  int v60; // [esp+34h] [ebp-24h]
  int v61; // [esp+38h] [ebp-20h]
  int v62; // [esp+3Ch] [ebp-1Ch]
  int v63; // [esp+40h] [ebp-18h]
  int v64; // [esp+44h] [ebp-14h]
  int v65; // [esp+48h] [ebp-10h]
  int v66; // [esp+4Ch] [ebp-Ch]
  int v67; // [esp+50h] [ebp-8h]
  int v68; // [esp+54h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = 3753 * i;
    if ( *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 40) != 100
      && !*(_BYTE *)(v1 + (uint8_t*)players_197F98 + 36)
      && (!IsEvent9Active_233FA() || IsEvent9Active_233FA() && *(_BYTE *)(v1 + (uint8_t*)players_197F98 + 2236) == 1) )
    {
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        v3 = j + 3753 * i + (uint8_t*)players_197F98;
        if ( *(char *)(v3 + 1575) < 4 || *(_BYTE *)(v3 + 1412) != 1 || i == j )
          v54[j] = 0;
        else
          v54[j] = 3;
        v4 = j;
        v54[v4 + 8] = 0;
      }
      if ( players_197F98[i].personality == 3 )
      {
        for ( k = 0; k < numPlayers_199998; ++k )
        {
          v59 = (uint8_t*)players_197F98;
          v6 = k + (uint8_t*)players_197F98 + 3753 * i;
          if ( *(_BYTE *)(v6 + 1429) == 1 && *(char *)(v6 + 1839) < 1 )
          {
            v60 = 3753 * k;
            if ( !*(_BYTE *)(v60 + v59 + 36) && !v54[k] && i != k )
            {
              v7 = sub_500CF(i, k);   /* wave 184: the result was dropped */
              if ( v7 >= 100
                && *(_BYTE *)(v60 + (uint8_t*)players_197F98 + 40) != 100
                && Random_1247A0(30 * ((uint8_t)difficulty_199CB0 * (uint8_t)difficulty_199CB0 + 1)) == 1 )
              {
                v54[k] = 1;
                v54[k + 8] = 20;
              }
            }
          }
        }
      }
      for ( m = 0; m < numPlayers_199998; ++m )
      {
        v9 = (uint8_t*)players_197F98 + 3753 * m;
        if ( *(_BYTE *)(v9 + 40) != 100 && !*(_BYTE *)(v9 + 36) && i != m )
        {
          v61 = 3753 * i;
          v10 = (_BYTE *)(v61 + (uint8_t*)players_197F98 + m);
          if ( v10[1412] == 1 && v10[1429] == 1 && (char)v10[1839] < 1 )
          {
            v11 = sub_500CF(i, m);   /* wave 184: the result was dropped */
            if ( v11 >= 100 && !v54[m] )
            {
              v66 = numPlayers_199998;
              if ( stardate_192FD8 % numPlayers_199998 == m )
              {
                v12 = -*(char *)(m + v61 + (uint8_t*)players_197F98 + 1559);
                v66 = 2 * (uint8_t)difficulty_199CB0 + 1;
                v13 = (v12 - 5) / v66;
                if ( (int)Random_1247A0(0x64u) <= v13 )
                {
                  v54[m] = 1;
                  v54[m + 8] = 68;
                }
              }
            }
          }
        }
      }
      if ( players_197F98[i].unknown1420[130] == 1 )
      {
        for ( n = 0; n < numPlayers_199998; ++n )
        {
          v15 = (uint8_t*)players_197F98 + 3753 * n;
          if ( *(_BYTE *)(v15 + 40) != 100 && !*(_BYTE *)(v15 + 36) && i != n )
          {
            v62 = 3753 * i;
            v16 = n + v62 + (uint8_t*)players_197F98;
            if ( *(_BYTE *)(v16 + 1412) == 1 && *(_BYTE *)(v16 + 1429) == 1 )
            {
              v17 = sub_500CF(i, n);   /* wave 184: the result was dropped */
              if ( v17 >= 100 && *(char *)(n + v62 + (uint8_t*)players_197F98 + 1839) < 1 && !v54[n] )
              {
                v54[n] = 1;
                v54[n + 8] = 113;
              }
            }
          }
        }
      }
      v18 = *(int16_t *)((uint8_t*)players_197F98 + 3753 * i + 2028);
      if ( (int)Random_1247A0(0x64u) < v18 )
      {
        for ( ii = 0; ii < numPlayers_199998; ++ii )
        {
          v20 = (uint8_t*)players_197F98 + 3753 * ii;
          if ( *(_BYTE *)(v20 + 40) != 100 && !*(_BYTE *)(v20 + 36) && i != ii )
          {
            v63 = 3753 * i;
            v21 = ii + v63 + (uint8_t*)players_197F98;
            if ( *(_BYTE *)(v21 + 1412) == 1 && *(_BYTE *)(v21 + 1429) == 1 )
            {
              v22 = sub_500CF(i, ii);   /* wave 184: the result was dropped */
              if ( v22 >= 100 && *(char *)(ii + v63 + (uint8_t*)players_197F98 + 1839) < 1 && !v54[ii] )
              {
                v54[ii] = 1;
                v54[ii + 8] = 113;
              }
            }
          }
        }
      }
      for ( jj = 0; jj < numPlayers_199998; ++jj )
      {
        v24 = (uint8_t*)players_197F98 + 3753 * jj;
        if ( *(_BYTE *)(v24 + 40) != 100 && !*(_BYTE *)(v24 + 36) && i != jj )
        {
          v25 = 3753 * i + (uint8_t*)players_197F98;
          v26 = (_BYTE *)(v25 + jj);
          if ( v26[1412] == 1
            && v26[1429] == 1
            && (char)v26[1839] < 1
            && !v54[jj]
            && *(int16_t *)(v25 + 2 * jj + 1791) > 0 )
          {
            v54[jj] = 2;
            v54[jj + 8] = 22;
          }
        }
      }
      for ( kk = 0; kk < numPlayers_199998; ++kk )
      {
        v28 = 3753 * kk + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v28 + 40) != 100 && kk != i && !*(_BYTE *)(v28 + 36) )
        {
          for ( mm = 0; mm < numPlayers_199998; ++mm )
          {
            v30 = 3753 * mm + (uint8_t*)players_197F98;
            if ( *(_BYTE *)(v30 + 40) == 100 && mm != i && !*(_BYTE *)(v30 + 36) && *(char *)(kk + v30 + 1575) >= 4 )
              v54[kk] = 0;
          }
        }
      }
      for ( nn = 0; nn < numPlayers_199998; ++nn )
      {
        v32 = (uint8_t*)players_197F98 + 3753 * nn;
        if ( *(_BYTE *)(v32 + 40) != 100 && !*(_BYTE *)(v32 + 36) && i != nn )
        {
          v64 = i;
          v33 = 3753 * i + (uint8_t*)players_197F98 + nn;
          v65 = 3753 * i;
          if ( *(_BYTE *)(v33 + 1429) == 1 && !v54[nn] )
          {
            v66 = numPlayers_199998;
            v34 = stardate_192FD8 % numPlayers_199998;
            if ( v34 == nn && *(char *)(v33 + 1839) < 1 )
            {
              v35 = 3 * word_180CCC[sub_53E96(v64, v34)];
              v36 = 25 * (uint8_t)difficulty_199CB0 + Random_1247A0(0xC8u) + 125 + v35;
              if ( *(_BYTE *)(nn + v65 + (uint8_t*)players_197F98 + 1575) == 1 )
                v36 += 50;
              if ( *(_BYTE *)(3753 * i + (uint8_t*)players_197F98 + nn + 1575) == 2 )
                v36 += 100;
              if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * i + nn + 1575) == 3 )
                v36 += 200;
              if ( *(_BYTE *)(3753 * i + (uint8_t*)players_197F98 + nn + 1583) )
                v36 += 50;
              if ( *(_BYTE *)(3753 * i + (uint8_t*)players_197F98 + nn + 1591) )
                v36 += 50;
              if ( *(_WORD *)(3753 * i + (uint8_t*)players_197F98 + 2 * nn + 1599) == 1 )
                v36 += 50;
              if ( *(_WORD *)(3753 * i + (uint8_t*)players_197F98 + 2 * nn + 1599) == 2 )
                v36 += 100;
              for ( i1 = 0; i1 < numPlayers_199998; ++i1 )
              {
                v55 = i1;
                v56 = 3753 * i1;
                v38 = v56 + (uint8_t*)players_197F98;
                if ( *(_BYTE *)(v56 + (uint8_t*)players_197F98 + 40) == 100
                  && !*(_BYTE *)(v38 + 36)
                  && i1 != nn
                  && i1 != i
                  && *(_BYTE *)(nn + v38 + 1429) == 1 )
                {
                  v67 = i;
                  v39 = sub_500CF(v55, i);   /* wave 184: the result was dropped */
                  if ( v39 > 100 )
                  {
                    v40 = sub_500CF(v55, v67);   /* wave 184: the result was dropped */
                    v36 -= v40;
                  }
                }
              }
              v41 = sub_500CF(i, nn);   /* wave 184: the result was dropped */
              if ( v41 >= v36 )
              {
                v54[nn] = 1;
                v54[nn + 8] = 23;
              }
            }
          }
        }
      }
      if ( (uint8_t)difficulty_199CB0 >= 3u )
      {
        for ( i2 = 0; i2 < numPlayers_199998; ++i2 )
        {
          v43 = 3753 * i2 + (uint8_t*)players_197F98;
          if ( *(_BYTE *)(v43 + 40) != 100 && i2 != i && !*(_BYTE *)(v43 + 36) )
          {
            for ( i3 = 0; i3 < numPlayers_199998; ++i3 )
            {
              v45 = 3753 * i3 + (uint8_t*)players_197F98;
              if ( *(_BYTE *)(v45 + 40) != 100
                && i3 != i
                && i3 != i2
                && !*(_BYTE *)(v45 + 36)
                && *(char *)(i2 + v45 + 1575) >= 4 )
              {
                v54[i2] = 0;
              }
            }
          }
        }
      }
      for ( i4 = 0; i4 < numPlayers_199998; ++i4 )
      {
        if ( v54[i4] == 2 )
        {
          v57 = i;
          if ( *(char *)(i4 + (uint8_t*)players_197F98 + 3753 * i + 1839) < 1 && i4 != i )
          {
            if ( players_197F98[i4].objective == 100 )
              AddRelationEvent_4E3B5(-10000, i4, v57, v54[i4 + 8], 0, 0);
            DeclareWar_51078(i, i4);
          }
        }
      }
      v47 = 0;
      v48 = 0;
      for ( i5 = 0; i5 < numPlayers_199998; ++i5 )
      {
        v58 = 3753 * i;
        v50 = i5 + v58 + (uint8_t*)players_197F98;
        if ( *(char *)(v50 + 1839) < 1 && i != i5 )
        {
          if ( *(char *)(v50 + 1575) >= 4 )
            ++v47;
          v66 = 3753 * i;
          if ( *(int16_t *)(v66 + (uint8_t*)players_197F98 + 1991) != -1 )
            ++v47;
          if ( v54[i5] == 1 )
            ++v48;
        }
      }
      if ( !(_WORD)v47 && v48 > 0 )
      {
        v51 = Random_1247A0(v48);
        v68 = v47;
        v52 = v51;
        while ( (int16_t)v68 < numPlayers_199998 )
        {
          if ( v54[(int16_t)v68] == 1 && i != (_WORD)v68 && !--v52 )
          {
            if ( players_197F98[(int16_t)v68].objective == 100 )
              AddRelationEvent_4E3B5(-10000, v68, i, v54[(int16_t)v68 + 8], 0, 0);
            DeclareWar_51078(i, v68);
            LOWORD(v53) = numPlayers_199998;
            v68 = v53;
          }
          ++v68;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x25526 je epilog funkce */
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (0002670A) --------------------------------------------------------
void sub_2670A()
{
  int16_t i; // bx
  int v1; // ecx
  int16_t j; // si
  int v3; // ecx
  int v4; // ecx
  int16_t v5; // di
  int16_t k; // ax
  int v7; // ecx
  int16_t v8; // ax
  int16_t v9; // di

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v1 = 3753 * i + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v1 + 40) != 100 && !*(_BYTE *)(v1 + 36) )
    {
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        if ( i != j )
        {
          v3 = (uint8_t*)players_197F98 + 3753 * j;
          if ( *(_BYTE *)(v3 + 40) != 100 && !*(_BYTE *)(v3 + 36) )
          {
            v4 = j + (uint8_t*)players_197F98 + 3753 * i;
            if ( (*(_BYTE *)(v4 + 1575) == 4 || *(_BYTE *)(v4 + 1575) == 5)
              && *(_BYTE *)(j + (uint8_t*)players_197F98 + 3753 * i + 1412) == 1 )
            {
              v5 = 0;
              for ( k = 0; k < numPlayers_199998; ++k )
              {
                v7 = (uint8_t*)players_197F98 + 3753 * k;
                if ( *(_BYTE *)(v7 + 40) == 100
                  && !*(_BYTE *)(v7 + 36)
                  && k != i
                  && k != j
                  && *(char *)(k + (uint8_t*)players_197F98 + 3753 * i + 1575) >= 4 )
                {
                  ++v5;
                }
              }
              if ( 90 - 15 * (uint8_t)difficulty_199CB0 - 20 * v5 < *(uint8_t *)(j
                                                                                         + 3753 * i
                                                                                         + (uint8_t*)players_197F98
                                                                                         + 1815) )
              {
                v8 = sub_27A3D(i);   /* wave 184: 26851 result */
                v9 = v8;
                if ( v8 == -1 )
                {
                  MakePeace_524FB(j, i);
                }
                else
                {
                  SubmitToPlayer_E4D06(i, v8);
                  sub_233D2(i, v9);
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
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (0002689D) --------------------------------------------------------
void sub_2689D( int a1, int a2)
{
  int16_t i; // dx
  int v5; // eax
  _BYTE *v6; // eax
  int v7; // eax
  int16_t v8; // [esp+0h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( *(_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2 + 1575) == 2 && Random_1247A0(0xAu) == 1 )
  {
    v8 = -1;
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( i != a1 && i != a2 )
      {
        v5 = a2 + 3753 * i + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v5 + 1575) == 4 || *(_BYTE *)(v5 + 1575) == 5 )
        {
          v6 = (_BYTE *)(i + 3753 * a1 + (uint8_t*)players_197F98);
          if ( v6[1412] == 1 && v6[1429] == 1 && (char)v6[1575] < 4 )
            v8 = i;
        }
      }
    }
    if ( v8 != -1 )
    {
      v7 = 3753 * a1 + (uint8_t*)players_197F98;
      *(_BYTE *)(a2 + v7 + 1623) = 70;
      *(_BYTE *)(a2 + v7 + 1927) = v8;
      DeclareWar_51078(a1, v8);
    }
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (00026BBD) --------------------------------------------------------
int sub_26BBD( int a1, int a2, int a3)
{
  int v5; // edi
  int v6; // eax
  int v7; // eax
  int v8; // ebx
  int v9; // eax
  int v10; // eax
  int v12; // [esp+0h] [ebp-14h]
  unsigned int v13; // [esp+Ch] [ebp-8h]
  int v14; // [esp+10h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v13 = Random_1247A0(0x96u);
  v12 = 3753 * a1;
  v5 = *(char *)(a2 + v12 + (uint8_t*)players_197F98 + 1751) + *(char *)(a2 + v12 + (uint8_t*)players_197F98 + 1559);
  v6 = sub_E5E09(a1);
  v7 = v5 + v6 - 50 * (uint8_t)difficulty_199CB0 + 150 + 20 * *(int16_t *)(v12 + (uint8_t*)players_197F98 + 2 * a2 + 2087);
  if ( *(_BYTE *)(v12 + (uint8_t*)players_197F98 + 2227) )
    v7 += 50;
  if ( players_197F98[a1].techs[200] == 3 )
    v7 += 50;
  v14 = 3753 * a2;
  if ( *(_BYTE *)(v14 + (uint8_t*)players_197F98 + 39) == 4 && *(_BYTE *)(a1 + v14 + (uint8_t*)players_197F98 + 1831) == 1 )
    v8 = word_180CD8;
  else
    v8 = word_180CCC[players_197F98[a2].personality];
  v9 = v8 + v7;
  if ( a3 == 1 )
    v10 = v9 + 150;
  else
    v10 = v13 - 1 + *(int16_t *)(3753 * a1 + (uint8_t*)players_197F98 + 2 * a2 + 1711) + v9;
  if ( v10 < 0 )
    return 10000 / (100 - v10);
  else
    return v10 + 100;
}
// 180CCC: using guessed type int16_t word_180CCC[6];
// 180CD8: using guessed type int16_t word_180CD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00026D0D) --------------------------------------------------------
int sub_26D0D(_DWORD *a1, _DWORD *a2)
{
  return *a1 - *a2;
}


//----- (00026D12) --------------------------------------------------------
int sub_26D12(_DWORD *a1, _DWORD *a2)
{
  return *a2 - *a1;
}


//----- (00026D19) --------------------------------------------------------
void sub_26D19( int a1, int a2, int16_t *a3, int a4, int a5)
{
  int16_t v6; // ax
  int v7; // ecx
  int v8; // edi
  int v9; // ebx
  int v10; // eax
  int i; // ebx
  int v12; // eax
  int v13; // ebx
  int v14; // eax
  int j; // eax
  int v16; // edx
  int v17; // ebx
  int k; // edx
  int v21; // [esp+14h] [ebp-34h]
  int v22; // [esp+20h] [ebp-28h]
  int v23; // [esp+38h] [ebp-10h]
  int v24; // [esp+3Ch] [ebp-Ch]
  int v25; // [esp+40h] [ebp-8h]
  int v26; // [esp+40h] [ebp-8h]
  int v27; // [esp+40h] [ebp-8h]
  int v28; // [esp+40h] [ebp-8h]

  a1 = (int16_t)a1;   /* eax spilled to var_44 (word ptr): read as a word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v6 = sub_26BBD(a1, a2, 0);
  v7 = v6;
  v8 = 0;
  if ( v6 <= 0 )
    goto LABEL_2;
  sub_FD219(a2);
  v25 = 0;
  v9 = 0;
  do
  {
    if ( *(_BYTE *)(v25 + (uint8_t*)players_197F98 + 3753 * a1 + 279) == 3 && IsTechAvailable_E412B((uint8_t*)players_197F98 + 3753 * a2, v25) == 1 )
    {
      v10 = sub_FC845(a2, v25);   /* wave 182: 0x26D9D */
      if ( v10 )
      {
        v9 += 5;
        *(_DWORD *)((char *)&unk_19ACF3 + v9) = v10;
        ++v8;
        byte_19ACF7[v9] = v25;
      }
    }
    ++v25;
  }
  while ( v25 < 204 );
  v23 = 0;
  v26 = 0;
  for ( i = 0; i < 5 * v8; *(_DWORD *)((char *)&unk_19ACF3 + i) = v12 )
  {
    v12 = v7 * *(int *)((char *)&dword_19ACF8 + i) / 100;
    if ( v12 > v23 )
      v23 = v7 * *(int *)((char *)&dword_19ACF8 + i) / 100;
    i += 5;
    ++v26;
  }
  v24 = 0;
  v27 = 0;
  v13 = 0;
  sub_FD219(a1);
  do
  {
    if ( *(_BYTE *)(v27 + (uint8_t*)players_197F98 + 3753 * a2 + 279) == 3 && IsTechAvailable_E412B((uint8_t*)players_197F98 + 3753 * a1, v27) == 1 )
    {
      v14 = sub_FC845(a1, v27);   /* wave 182: 0x26E6C */
      if ( v14 )
      {
        if ( v14 <= v7 * v23 / v7 )
        {
          v13 += 5;
          *(int *)((char *)&dword_19B117 + v13) = v14;
          ++v24;
          byte_19B11B[v13] = v27;
        }
      }
    }
    ++v27;
  }
  while ( v27 < 212 );
  if ( v8 && v24 )
  {
    qsort(&dword_19ACF8, v8, 5, sub_26D0D);   /* vlna 84: komparator z asm */
    qsort(&dword_19B11C, v24, 5, sub_26D12);   /* vlna 84: komparator z asm */
    v28 = 0;
    v22 = *(int *)((char *)&dword_19ACF8 + 5 * (v8 / 2));
    *a3 = 0;
    for ( j = 0; j < 5 * v24; j += 5 )
    {
      v16 = *(int *)((char *)&dword_19B11C + j);
      v21 = v16;
      if ( v16 > v23 )
      {
        *(_BYTE *)(a4 + *a3) = byte_19B120[j];
        *(_BYTE *)(a5 + *a3) = 0;
      }
      else
      {
        if ( v16 < v22 )
          v17 = 0;
        else
          v17 = v8 / 2;
        for ( k = 5 * v17; k < 5 * v8 && *(int *)((char *)&dword_19ACF8 + k) < v21; k += 5 )
          ++v17;
        *(_BYTE *)(a4 + *a3) = byte_19B120[j];
        if ( v17 >= v8 )
          *(_BYTE *)(a5 + *a3) = 1;
        else
          *(_BYTE *)(a5 + *a3) = byte_19ACFC[5 * v17];
      }
      ++*a3;
      ++v28;
    }
  }
  else
  {
LABEL_2:
    *a3 = 0;
  }
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19ACF8: using guessed type int dword_19ACF8;
// 19B117: using guessed type int dword_19B117;
// 19B11C: using guessed type int dword_19B11C;


//----- (00026FBA) --------------------------------------------------------
/* wave 184: written from asm 26FBA-2708F (the C had only the rng call): the attitude of
   player a1 (eax) towards a2 (edx), 150 random points included */
int sub_26FBA(int a1, int a2)
{
  int v_rng; // esi
  int v_eax;
  uint8_t *v_rec; // ecx
  uint8_t *v_rec2;

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v_rng = Random_1247A0(150);
  v_rec = (uint8_t *)(intptr_t)(((uint8_t*)players_197F98) + 3753 * (int16_t)a1);
  v_eax = (int8_t)v_rec[(int16_t)a2 + 1751] - 25 * (uint8_t)difficulty_199CB0 + v_rng;   /* 26FE4 */
  if ( v_rec[2227] )
    v_eax += 50;
  if ( v_rec[479] == 3 )
    v_eax += 50;
  v_rec2 = (uint8_t *)(intptr_t)(((uint8_t*)players_197F98) + 3753 * (int16_t)a2);
  if ( v_rec2[39] == 4 && v_rec2[(int16_t)a1 + 1831] == 1 )   /* 2703A */
    v_eax += word_180CD8;
  else
    v_eax += word_180CCC[v_rec2[39]];
  if ( v_eax >= 0 )
    return v_eax + 100;
  return 10000 / (100 - v_eax);   /* 27080 */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00027094) --------------------------------------------------------
_DWORD *GetTradeableTechs_27094( int a1, int a2,
        unsigned int a3,
        unsigned int a4,
        char *a5,
        _DWORD *a6,
        int16_t *a7, int a8)
{
  int i; // ebx
  unsigned int v10; // eax
  unsigned int v11; // ecx
  _DWORD *result; // eax
  int v14; // ebx
  int v15; // ecx
  char v16; // dl

  a8 = (int16_t)a8;   /* wave 185: the stack word arg_C is read as a word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  *a7 = 0;
  sub_FD219(a1);
  for ( i = 0; i < 204; ++i )
  {
    if ( *(_BYTE *)(i + 3753 * a2 + (uint8_t*)players_197F98 + 279) == 3 )
    {
      v10 = sub_FC845(a1, i);   /* wave 182: 0x270DD */
      v11 = v10;
      if ( i == 42 && (uint8_t)players_197F98[a1].traits[0] )
        v11 = 0;
      if ( i == 92 && (uint8_t)players_197F98[a1].traits[0] != 2 )
        v11 = 0;
      if ( i == 65 && (uint8_t)players_197F98[a1].traits[0] != 4 )
        v11 = 0;
      if ( i == 77 && (uint8_t)players_197F98[a1].traits[0] != 6 )
        v11 = 0;
      if ( !IsTechAvailable_E412B((uint8_t*)players_197F98 + 3753 * a1, i) )
        v11 = 0;
      if ( v11 && v11 >= a3 && v11 <= a4 )
      {
        byte_19ACFC[5 * *a7] = i;
        *(int *)((char *)&dword_19ACF8 + 5 * (*a7)++) = v11;
      }
    }
  }
  if ( a8 == 1 && *a7 )
    qsort(&dword_19ACF8, *a7, 5, sub_26D12);   /* vlna 84: komparator z asm */
  result = a6;
  v14 = 0;
  v15 = 0;
  while ( v14 < *a7 )
  {
    v16 = byte_19ACFC[v15];
    v15 += 5;
    *a5 = v16;
    ++v14;
    ++a5;
    *result++ = *(_DWORD *)((char *)&unk_19ACF3 + v15);
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19ACF8: using guessed type int dword_19ACF8;


//----- (0002720F) --------------------------------------------------------
char *sub_2720F( int a1, int a2)
{
  char *result; // eax
  int v4; // eax
  int v5; // esi
  int v6; // ecx
  int v7; // ebx
  int v8; // eax
  unsigned int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // esi
  unsigned int v13; // ecx
  int v14; // eax
  int v15; // edi
  int v16; // edx
  _DWORD v17[212]; // [esp+0h] [ebp-3BAh] BYREF
  char v18[212]; // [esp+350h] [ebp-6Ah] BYREF
  int v19; // [esp+424h] [ebp+6Ah]
  int v20; // [esp+428h] [ebp+6Eh]
  int v21; // [esp+42Ch] [ebp+72h]
  int v22; // [esp+430h] [ebp+76h]
  int16_t v23; // [esp+434h] [ebp+7Ah] BYREF
  int v24; // [esp+438h] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v24 = a2;
  result = (char *)((int16_t)a2 + (uint8_t*)players_197F98 + 3753 * a1);
  if ( !result[1623] && result[1575] < 4 )
  {
    v21 = sub_26FBA((int16_t)a2, a1);   /* wave 184: 27255 eax = a2, edx = a1 */
    if ( v21 < 10 )   /* 2725D cmp eax, 0Ah */
      v21 = 10;
    sub_FD219(a1);
    v5 = 0;
    v6 = 0;
    v7 = 0;
    do
    {
      v19 = 3753 * (int16_t)v24;
      result = (char *)(v19 + (uint8_t*)players_197F98);
      if ( *(_BYTE *)(v6 + v19 + (uint8_t*)players_197F98 + 279) == 3 )
      {
        v8 = sub_FC845(a1, v6);   /* wave 182: 0x2729C add eax, eax */
        result = (char *)(2 * v8);
        if ( result )
        {
          v7 += 5;
          byte_19ACF7[v7] = v6;
          ++v5;
          *(_DWORD *)((char *)&unk_19ACF3 + v7) = result;
        }
      }
      ++v6;
    }
    while ( v6 < 204 );
    if ( v5 > 0 )
    {
      qsort(&dword_19ACF8, v5, 5, sub_26D12);   /* vlna 84: komparator z asm */
      v9 = 5 * (Random_1247A0((v5 + 1) / 2) - 1);
      v10 = (uint8_t)byte_19ACFC[v9];
      v11 = v21 * *(int *)((char *)&dword_19ACF8 + v9);
      v20 = v10;
      v12 = v11 / 100;
      v13 = v11 / 100;
      v14 = a1;
      v15 = (int16_t)v24;
      v22 = v14;
      result = (char *)GetTradeableTechs_27094(v24, v14, 0, v13, v18, v17, &v23, 0);
      if ( v23 > 0 )
      {
        v16 = (uint8_t*)players_197F98 + 3753 * v22;
        result = (char *)(v16 + v15);
        result[1623] = 101;
        *(_DWORD *)(v16 + 4 * v15 + 1935) = v12;
        result[1967] = v20;
      }
    }
  }
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19ACF8: using guessed type int dword_19ACF8;


//----- (0002736E) --------------------------------------------------------
/* wave 184: rewritten from the asm (2736E..27502) - IDA kept only the calls; the
   computation and the result (AX, tested by sub_501CA) were lost behind the
   shared epilog 25BC0 */
int sub_2736E( int a1, int a2)
{
  uint8_t *base = (uint8_t *)players_197F98;
  uint8_t *p;
  int v, w, d;

  a1 = (int16_t)a1;   /* 2737A cwde */
  a2 = (int16_t)a2;   /* 2738C movsx esi, dx */
  p = base + 3753 * a1;
  if ( *(char *)(p + a2 + 1575) >= 4 )
    return 0;
  v = 10 - *(int16_t *)(p + 2 * a2 + 1679) / 20;
  v -= *(char *)(p + a2 + 1751) / 20;
  v += *(char *)(p + a2 + 1559) / 20;
  v -= sub_E5E09(a2) / 15;
  v += 3 * *(int16_t *)(p + 2 * a2 + 2087);
  v += 4 * (uint8_t)difficulty_199CB0;
  v -= word_180CCC[*(uint8_t *)(p + 39)] / 5;
  if ( *(char *)(base + 3753 * a2 + a1 + 1575) == 1 )
    v -= 4;
  if ( *(char *)(base + 3753 * a2 + a1 + 1575) == 2 )
    v -= 8;
  if ( *(char *)(base + 3753 * a2 + 479) == 3 )
    v -= 5;
  if ( v < 0 )
    v = 0;
  if ( v > 40 )
    v = 40;
  w = *(int16_t *)(p + 2 * a2 + 2071);
  d = v * v / 50 + 1;
  return (int)Random_1247A0(0x64u) > w / d ? 0 : 1;   /* 274F2 cmp eax, ebx / jg */
}
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00027507) --------------------------------------------------------
int sub_27507( int a1, int a2)
{
  int v4; // edx
  int v5; // ecx
  int v6; // esi
  int v7; // ebx
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = a1;
  v5 = (uint8_t*)players_197F98;
  v6 = (uint8_t*)players_197F98 + 3753 * a1;
  v7 = 3753 * a2;
  *(_WORD *)(v6 + 2 * a2 + 2071) = 0;
  result = v4;
  *(_WORD *)(v7 + v5 + 2 * v4 + 2071) = 0;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (0002755F) --------------------------------------------------------
int16_t sub_2755F( int a1, int a2, _WORD *a3)
{
  unsigned int v4 = 0; // eax
  int v5; // esi
  unsigned int v6; // eax
  int v7; // edi

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  LOWORD(v4) = *(_WORD *)(3753 * a1 + (uint8_t*)players_197F98 + 2 * a2 + 2087);
  if ( (int16_t)v4 <= -4
    && (*a3 == 138
     || *a3 == 139
     || *a3 == 140
     || *a3 == 141
     || *a3 == 142
     || *a3 == 143
     || *a3 == 144
     || *a3 == 145
     || *a3 == 146
     || *a3 == 147
     || *a3 == 148
     || *a3 == 149
     || *a3 == 150
     || *a3 == 151
     || *a3 == 152
     || *a3 == 174) )
  {
    *a3 = 175;
    v5 = 3753 * a1 + (uint8_t*)players_197F98;
    switch ( *(_BYTE *)(v5 + 39) )
    {
      case 0:
        goto LABEL_19;
      case 1:
      case 2:
        v4 = -1 - Random_1247A0(3u);
        goto LABEL_26;
      case 3:
        v6 = 4;
        goto LABEL_25;
      case 4:
        if ( *(_BYTE *)(v5 + a2 + 1831) == 1 )
        {
LABEL_19:
          v4 = Random_1247A0(4u) - 6;
        }
        else
        {
          v6 = 3;
LABEL_25:
          v4 = -Random_1247A0(v6);
        }
LABEL_26:
        v7 = (uint8_t*)players_197F98;
        *(_WORD *)(2 * a2 + (uint8_t*)players_197F98 + 3753 * a1 + 2087) = v4;
        *(_WORD *)(v7 + 3753 * a2 + 2 * a1 + 2087) = v4;
        break;
      case 5:
        v6 = 3;
        goto LABEL_25;
      default:
        goto LABEL_26;
    }
  }
  return v4;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000276E6) --------------------------------------------------------
int sub_276E6( int a1, int a2, int a3)
{
  int v5; // edi
  int v6; // edx
  int result; // eax
  int v8; // ebx
  int v9; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v5 = a2;
  v6 = 3753 * a1 + (uint8_t*)players_197F98;
  result = 2 * v5;
  LOWORD(result) = *(_WORD *)(v6 + 2 * v5 + 2087);
  if ( a3 == 1 )
  {
    v8 = result + 1;
    if ( (result & 0x8000u) == 0 )
    {
LABEL_3:
      result = v8;
      goto LABEL_12;
    }
    switch ( *(_BYTE *)(v6 + 39) )
    {
      case 0:
        goto LABEL_3;
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
        result = 1;
        break;
      default:
        break;
    }
  }
  else
  {
    v8 = result - 1;
    if ( (int16_t)result <= 0 )
      goto LABEL_3;
    switch ( *(_BYTE *)(v6 + 39) )
    {
      case 0:
        goto LABEL_10;
      case 1:
      case 2:
      case 3:
        LOWORD(result) = (int16_t)result / 2;
        break;
      case 4:
        if ( *(_BYTE *)(v6 + v5 + 1831) == 1 )
LABEL_10:
          result = -1;
        break;
      case 5:
        --result;
        break;
      default:
        break;
    }
  }
LABEL_12:
  v9 = (uint8_t*)players_197F98 + 3753 * a2;
  *(_WORD *)(2 * a2 + (uint8_t*)players_197F98 + 3753 * a1 + 2087) = result;
  *(_WORD *)(v9 + 2 * a1 + 2087) = result;
  return result;
}
// 197F98: using guessed type int (uint8_t*)players_197F98;


//----- (000277CF) --------------------------------------------------------
void sub_277CF()
{
  int16_t i; // si
  int v1; // ecx
  int16_t j; // ax
  int v3; // ebx
  int16_t k; // di
  int v5; // eax
  _BYTE *v6; // ebx
  int v7; // eax

  if ( (uint8_t)difficulty_199CB0 >= 3u )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( players_197F98[i].objective == 100 )
      {
        v1 = 0;
        for ( j = 0; j < numPlayers_199998; ++j )
        {
          v3 = 3753 * i + (uint8_t*)players_197F98 + j;
          if ( *(_BYTE *)(v3 + 1412) && j != i )
          {
            if ( *(_BYTE *)(v3 + 1575) == 1 )
              v1 += 100;
            if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * i + j + 1575) == 2 )
              v1 += 200;
            if ( *(_BYTE *)(3753 * i + (uint8_t*)players_197F98 + j + 1583) )
              v1 += 50;
            if ( *(_BYTE *)((uint8_t*)players_197F98 + 3753 * i + j + 1591) )
              v1 += 50;
          }
        }
        if ( players_197F98[i].techs[200] == 3 )
          v1 = 2 * (int16_t)v1 / 3;
        if ( difficulty_199CB0 == 3 )
          LOWORD(v1) = (int16_t)v1 / 2;
        if ( (int16_t)v1 > 0 )
        {
          for ( k = 0; k < numPlayers_199998; ++k )
          {
            v5 = (uint8_t*)players_197F98 + 3753 * k;
            if ( *(_BYTE *)(v5 + 40) != 100 )
            {
              v6 = (_BYTE *)(k + 3753 * i + (uint8_t*)players_197F98);
              if ( v6[1412] )
              {
                if ( !v6[1575] && !v6[1591] && !v6[1583] && *(_BYTE *)(v5 + 39) != 5 )
                {
                  v6[1559] -= (int16_t)v1 / 100;
                  if ( (int)Random_1247A0(0x64u) <= (int16_t)v1 % 100 )
                    --*(_BYTE *)(k + 3753 * i + (uint8_t*)players_197F98 + 1559);
                  v7 = 3753 * i + (uint8_t*)players_197F98 + k;
                  if ( *(char *)(v7 + 1559) <= -100 )
                    *(_BYTE *)(v7 + 1559) = -100;
                  *(_BYTE *)(i + 3753 * k + (uint8_t*)players_197F98 + 1559) = *(_BYTE *)((uint8_t*)players_197F98 + 3753 * i + k + 1559);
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
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00027A3D) --------------------------------------------------------
int sub_27A3D( int a1)
{
  int16_t i; // si
  int v3; // edx
  int16_t j; // ax
  int16_t k; // si
  int v6; // edx
  int v7; // ecx
  int v8; // ecx
  int v9; // esi
  int16_t m; // ax
  int v11; // esi
  int v12; // eax
  signed int v13; // ecx
  int16_t v14; // di
  int16_t v15; // si
  int16_t n; // ax
  int16_t v17 = -1; // cx - wave 184: the result (esi = ecx at 27F1D)
  int16_t ii; // si
  int16_t jj; // si
  int v20; // eax
  int16_t kk; // si
  int16_t mm; // si
  int v23; // [esp+8h] [ebp-60h]
  int v24; // [esp+10h] [ebp-58h]
  int v25; // [esp+18h] [ebp-50h]
  unsigned int v26; // [esp+20h] [ebp-48h]
  int v27; // [esp+28h] [ebp-40h]
  int v28; // [esp+30h] [ebp-38h]
  int v29; // [esp+34h] [ebp-34h]
  int v30; // [esp+40h] [ebp-28h]
  int v31; // [esp+50h] [ebp-18h]
  int16_t v32; // [esp+54h] [ebp-14h]
  int16_t v33; // [esp+58h] [ebp-10h]
  int16_t v34; // [esp+5Ch] [ebp-Ch]
  int16_t v35; // [esp+60h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( players_197F98[a1].objective != 100 && stardate_192FD8 - 35000 >= 150 )
  {
    v31 = 1;
    v26 = 1;
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( i != a1 )
      {
        v3 = 3753 * i;
        if ( !*(_BYTE *)(v3 + (uint8_t*)players_197F98 + 36) && *(int16_t *)(v3 + (uint8_t*)players_197F98 + 166) > v31 )
          v31 = *(int16_t *)(v3 + (uint8_t*)players_197F98 + 166);
      }
    }
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      for ( k = 0; k < numPlayers_199998; ++k )
      {
        if ( j != a1 && k != a1 && j != k )
        {
          v6 = 3753 * j;
          if ( !*(_BYTE *)((uint8_t*)players_197F98 + v6 + 36) && !players_197F98[k].eliminated )
          {
            v7 = 4 * k + (uint8_t*)players_197F98 + v6;
            if ( *(_DWORD *)(v7 + 1516) > v26 )
              v26 = *(_DWORD *)(v7 + 1516);
          }
        }
      }
    }
    v8 = 0;
    v9 = 0;
    for ( m = 0; m < numPlayers_199998; ++m )
    {
      if ( m != a1 )
      {
        v30 = 3753 * a1 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(m + v30 + 1412) == 1 && !players_197F98[m].eliminated )
        {
          ++v9;
          v8 += *(_DWORD *)(v30 + 4 * m + 1516);
        }
      }
    }
    if ( v9 > 0 )
      v8 /= v9;
    v11 = 100 * (int16_t)players_197F98[a1].totalPop / v31;
    v12 = 100 * v8 / v31;
    v13 = 0;
    if ( v11 < 26 || v12 < 26 )
    {
      v13 = 5;
      if ( v11 < 26 )
        v13 = 5 * (26 - v11) / 12;
      if ( v12 < 26 )
        v13 = v13 * (26 - v12) / 12;
    }
    v14 = players_197F98[a1].totalPop;
    if ( v14 < 1 )
      v14 = 1;
    v15 = 0;
    for ( n = 0; n < numPlayers_199998; ++n )
    {
      if ( a1 != n )
        v15 += *(_WORD *)(2 * n + 3753 * a1 + (uint8_t*)players_197F98 + 1791);
    }
    if ( 100 * v15 * v15 / (v14 + v15) / (v14 + v15) > v13 )
      v13 = 100 * v15 * v15 / (v14 + v15) / (v14 + v15);
    if ( v13 >= (int)Random_1247A0(0x64u) )
    {
      v17 = -1;
      v35 = 0;
      for ( ii = 0; ii < numPlayers_199998; ++ii )
      {
        v27 = 3753 * a1;
        if ( *(_BYTE *)(ii + v27 + (uint8_t*)players_197F98 + 1412) == 1 && ii != a1 )
        {
          v24 = 3753 * ii;
          if ( !*(_BYTE *)(v24 + (uint8_t*)players_197F98 + 36)
            && IsIndependentOf_E4CD2(a1, ii)
            && *(_BYTE *)(v24 + (uint8_t*)players_197F98 + 40) != 100
            && *(char *)(v27 + (uint8_t*)players_197F98 + ii + 1575) < 4
            && *(int16_t *)(v24 + (uint8_t*)players_197F98 + 166) >= v35 )
          {
            v17 = ii;
            v35 = *(_WORD *)(v24 + (uint8_t*)players_197F98 + 166);
          }
        }
      }
      if ( v17 == -1 )
      {
        v33 = 0;
        for ( jj = 0; jj < numPlayers_199998; ++jj )
        {
          if ( *(_BYTE *)(jj + (uint8_t*)players_197F98 + 3753 * a1 + 1412) == 1 && jj != a1 )
          {
            v20 = 3753 * jj + (uint8_t*)players_197F98;
            if ( !*(_BYTE *)(v20 + 36) && *(_BYTE *)(v20 + 40) != 100 && IsIndependentOf_E4CD2(a1, jj) )
            {
              v28 = 3753 * jj;
              if ( *(int16_t *)(v28 + (uint8_t*)players_197F98 + 166) < v33 )
              {
                v17 = jj;
                v33 = *(_WORD *)(v28 + (uint8_t*)players_197F98 + 166);
              }
            }
          }
        }
      }
      if ( v17 == -1 && (uint8_t)difficulty_199CB0 < 3u )
      {
        v34 = 0;
        for ( kk = 0; kk < numPlayers_199998; ++kk )
        {
          v23 = 3753 * a1;
          if ( *(_BYTE *)(kk + v23 + (uint8_t*)players_197F98 + 1412) == 1
            && kk != a1
            && !players_197F98[kk].eliminated
            && IsIndependentOf_E4CD2(a1, kk)
            && *(char *)((uint8_t*)players_197F98 + v23 + kk + 1575) < 4 )
          {
            v25 = 3753 * kk;
            if ( *(int16_t *)(v25 + (uint8_t*)players_197F98 + 166) < v34 )
            {
              v17 = kk;
              v34 = *(_WORD *)(v25 + (uint8_t*)players_197F98 + 166);
            }
          }
        }
      }
      if ( v17 == -1 && (uint8_t)difficulty_199CB0 < 3u )
      {
        v32 = 0;
        for ( mm = 0; mm < numPlayers_199998; ++mm )
        {
          if ( *(_BYTE *)(mm + (uint8_t*)players_197F98 + 3753 * a1 + 1412) == 1
            && mm != a1
            && !players_197F98[mm].eliminated
            && IsIndependentOf_E4CD2(a1, mm) )
          {
            v29 = 3753 * mm;
            if ( *(int16_t *)(v29 + (uint8_t*)players_197F98 + 166) > v32 )
            {
              v17 = mm;   /* wave 184: 27F0E mov ecx, esi */
              v32 = *(_WORD *)(v29 + (uint8_t*)players_197F98 + 166);
            }
          }
        }
      }
    }
  }
  return v17;   /* wave 184: 27F1F mov eax, esi */
}
// 192FD8: using guessed type int stardate_192FD8;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199998: using guessed type int16_t numPlayers_199998;
// 199CB0: using guessed type char difficulty_199CB0;


//----- (00027F26) --------------------------------------------------------
char sub_27F26(int a1)
{
  int v0; // ebx
  int i; // esi
  int v2; // eax
  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  int16_t v3 = (int16_t)a1;   /* wave 184: 27F2F push eax (ship) */
  char v4; // [ebp-4]

  v4 = 0;
  v0 = 0;
  for ( i = 0; v0 < 300; i += 26, ++v0 )
  {
    v2 = i + combatMissiles_192B14;
    if ( *(_WORD *)(i + combatMissiles_192B14 + 6) == (uint16_t)v3
      && *(int16_t *)v2 > 0
      && !*(_BYTE *)(v2 + 8)
      && (uint16_t)sub_2AED2(v3, (int16_t)v0)
      && (uint16_t)sub_3BB3D((int16_t)v0) != *(uint8_t *)(combatUnits_192864 + 313 * v3 + 32) )   /* wave 184: 27F82 */
      v4 = 1;
  }
  return v4;   /* wave 184: 27F97 mov al, [var_4] */
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;


//----- (00027F9F) --------------------------------------------------------
char sub_27F9F(int a1)
{
  int16_t v0; // bx
  int v1; // esi
  int v2; // ecx
  int16_t v3; // ax
  int v4; // edi
  int16_t *v5; // eax
  int16_t v6; // dx
  int16_t v7; // ax
  int16_t v8; // ax
  int16_t v9 = (int16_t)a1;   /* wave 184: 27FA8 push eax (ship) */
  int16_t v10; // [esp+18h] [ebp-18h]
  int16_t v11; // [esp+1Ch] [ebp-14h]
  int16_t v12; // [esp+20h] [ebp-10h]
  int16_t v13; // [esp+24h] [ebp-Ch]
  int16_t v14; // [esp+28h] [ebp-8h]

  v0 = 1;
  v1 = 0;
  v2 = 0;
  v12 = 0;
  v13 = 0;
  v10 = 0;
  v11 = 0;
  while ( v0 < numCombatUnits_1998C0 )
  {
    if ( !*(_BYTE *)(313 * v0 + combatUnits_192864 + 36) && v0 != v9 && !IsCombatUnitPresent_3E563(v0) )
    {
      v3 = sub_2885A(v9, v0);
      if ( *(_BYTE *)(313 * v0 + combatUnits_192864 + 32) == *(_BYTE *)(313 * v9 + combatUnits_192864 + 32) )
      {
        if ( v3 > 1 )
        {
          if ( v3 == 2 )
            ++v1;
        }
        else
        {
          v1 += 2;
        }
      }
      else if ( v3 > 1 )
      {
        if ( v3 == 2 )
          ++v2;
      }
      else
      {
        v2 += 2;
      }
    }
    ++v0;
  }
  v14 = 0;
  while ( 1 )
  {
    v4 = 26 * v14;
    v5 = (int16_t *)(v4 + combatMissiles_192B14);
    if ( *(int16_t *)(v4 + combatMissiles_192B14) > 0
      && byte_17F80F[28 * *v5] != 2
      && (int16_t)Hook150_1E25C8(v9, *(int16_t *)((char *)v5 + 9), *(int16_t *)((char *)v5 + 11)) < 3 )   /* 1.50 0280AD */
    {
      v6 = *(uint8_t *)(313 * v9 + combatUnits_192864 + 32);
      if ( sub_3BB3D(v14) == v6 )
      {
        v7 = *(_WORD *)(v4 + combatMissiles_192B14 + 15);
        if ( byte_17F80F[28 * *(int16_t *)(v4 + combatMissiles_192B14)] == 4 )
          v11 += v7;
        else
          v13 += v7;
      }
      else
      {
        v8 = *(_WORD *)(v4 + combatMissiles_192B14 + 15);
        if ( byte_17F80F[28 * *(int16_t *)(v4 + combatMissiles_192B14)] == 4 )
          v10 += v8;
        else
          v12 += v8;
      }
    }
    if ( ++v14 >= 300 )
      break;
  }
  /* wave 184: 28138 - only cx is tested, so 16-bit sums are enough */
  if ( (int16_t)(5 * v10 + v12 - 8 * v11 - v13 + 15 * v2 - 10 * v1) < 0 )
    return 0;
  return 1;   /* wave 184: 27F97 mov al, [var_4] */
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (00028168) --------------------------------------------------------
char sub_28168( int a1)
{
  int v2; // eax
  int v3; // esi
  int v4; // ecx
  int v5; // eax
  int v6; // eax
  int v7; // edx
  int v8; // eax
  int v9; // edx
  int v10; // eax
  int16_t i; // cx
  int v12; // edx
  int v13; // eax
  int v14; // eax
  _BOOL1 v15; // al
  int v16; // eax
  int16_t j; // cx
  int16_t *v18; // eax
  int16_t v19; // bx
  int16_t v20; // ax
  int16_t v21; // dx
  int v22; // eax
  int v23; // eax
  int16_t v24; // cx
  int16_t v25; // bx
  int16_t v26; // ax
  int16_t v27; // si
  int16_t v28; // si
  _BYTE v29[56]; // [esp+0h] [ebp-3Eh] BYREF - the 55-byte record sub_EC767 fills (a8); v30 = its dword 1
  _BYTE v31[56]; // [esp+38h] [ebp-6h] BYREF - the other record (a7); v32 = its dword 1
  int v33; // [esp+70h] [ebp+32h]
  int v34; // [esp+74h] [ebp+36h]
  int v35; // [esp+78h] [ebp+3Ah]
  int v36; // [esp+7Ch] [ebp+3Eh]
  int v37; // [esp+80h] [ebp+42h]
  int v38; // [esp+84h] [ebp+46h]
  int v39; // [esp+88h] [ebp+4Ah]
  int v40; // [esp+8Ch] [ebp+4Eh]
  int v41; // [esp+90h] [ebp+52h]
  int v42; // [esp+94h] [ebp+56h]
  int v43; // [esp+98h] [ebp+5Ah]
  int v44; // [esp+9Ch] [ebp+5Eh]
  int v45; // [esp+A0h] [ebp+62h]
  int v46; // [esp+A4h] [ebp+66h]
  int v47; // [esp+A8h] [ebp+6Ah]
  int v48; // [esp+ACh] [ebp+6Eh]
  int v49; // [esp+B0h] [ebp+72h]
  int v50; // [esp+B4h] [ebp+76h]
  int v51; // [esp+B8h] [ebp+7Ah]
  char v52; // [esp+BCh] [ebp+7Eh]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v52 = 0;
  v49 = 0;
  v50 = 0;
  v51 = 0;
  v42 = 0;
  v48 = 0;
  v47 = 0;
  v44 = 0;
  v2 = 313 * a1 + combatUnits_192864;
  v43 = 0;
  v3 = 0;
  if ( *(_BYTE *)(v2 + 32) > 8u
    || g_orion150 && sub_3E57C(a1) && *Hook150_Eseg(0x23DD80) != 1   /* 1.50 0281C3, 0281C8: sub_1E397E */
    || !a1 || !*(_BYTE *)(v2 + 49) )
    goto LABEL_74;
  if ( *(uint8_t *)(v2 + 32) == combatAttacker_1998AC )
    LOWORD(v2) = combatDefender_19988E;
  else
    LOWORD(v2) = combatAttacker_1998AC;
  v45 = v2;
  if ( (int16_t)v2 < numPlayers_199998 )
  {
    v4 = 313 * a1;
    v35 = (int16_t)v2;
    v5 = sub_35FDA(v2);
    v40 = v5;
    v6 = sub_35FDA(*(uint8_t *)(v4 + combatUnits_192864 + 32));
    v7 = v6;
    v8 = sub_360AA(*(uint8_t *)(v4 + combatUnits_192864 + 32));
    v41 = v7 + v8;
    v9 = 20 * CombatUnitHasWorkingSystem_4B0D3(a1, 29) + v7 + v8;
    v10 = sub_35CAD(a1);   /* wave 184: 28266 add edx, eax (full eax) */
    v43 = v10 + v9;
    sub_EC767(v35, 5, (int16_t)v40, *(uint8_t *)(v4 + combatUnits_192864 + 32), 5, (int16_t)(v10 + v9), (int16_t *)v31, (int)v29);
    v44 = *(int *)&v31[4];   /* 28294 mov eax, [ebp-2] */
    v43 = *(int *)&v29[4];   /* 2829A mov eax, [ebp-3Ah] */
  }
  for ( i = 1; ; ++i )
  {
    if ( i >= numCombatUnits_1998C0 )
    {
      for ( j = 0; j < 300; ++j )
      {
        v37 = j;
        v36 = 26 * j;
        v18 = (int16_t *)(v36 + combatMissiles_192B14);
        if ( *(int16_t *)(v36 + combatMissiles_192B14) > 0 && byte_17F80F[28 * *v18] != 2 )
        {
          v19 = *(int16_t *)((char *)v18 + 11);
          v20 = *(int16_t *)((char *)v18 + 9);
          v38 = a1;
          if ( (int16_t)Hook150_1E25C8(a1, v20, v19) < 3 )   /* 1.50 028404 */
          {
            v21 = *(uint8_t *)(combatUnits_192864 + 313 * v38 + 32);
            if ( sub_3BB3D(v37) == v21 )
            {
              v22 = v36 + combatMissiles_192B14;
              LOWORD(v22) = *(_WORD *)(v36 + combatMissiles_192B14 + 15);
              if ( byte_17F80F[28 * *(int16_t *)(v36 + combatMissiles_192B14)] == 4 )
                v47 += v22;
              else
                v42 += v22;
            }
            else
            {
              v23 = v36 + combatMissiles_192B14;
              LOWORD(v23) = *(_WORD *)(v36 + combatMissiles_192B14 + 15);
              if ( byte_17F80F[28 * *(int16_t *)(v36 + combatMissiles_192B14)] == 4 )
                v48 += v23;
              else
                v51 += v23;
            }
          }
        }
      }
      v24 = 20 * v50 + 5 * v48 + v51 - 5 * v47 - v42 - 10 * v49;
      if ( v3 > 0 && (int16_t)v45 < numPlayers_199998 )
      {
        v35 = 313 * a1;
        v25 = v44 - v43;
        v26 = *(uint8_t *)(v35 + combatUnits_192864 + 175);
        if ( (int16_t)(v44 - v43) <= 50 )
        {
          if ( v25 < 40 )
          {
            if ( v25 < 30 )
            {
              if ( v25 < 20 )
              {
                if ( v25 < 10 )
                {
                  if ( v25 >= -50 )
                  {
                    if ( v25 > -40 )
                    {
                      if ( v25 > -30 )
                      {
                        if ( v25 > -20 )
                        {
                          if ( v25 <= -10 )
                            v26 *= 2;
                        }
                        else
                        {
                          v26 *= 3;
                        }
                      }
                      else
                      {
                        v26 *= 4;
                      }
                    }
                    else
                    {
                      v26 *= 7;
                    }
                  }
                  else
                  {
                    v26 *= 10;
                  }
                }
                else
                {
                  v3 *= 2;
                }
              }
              else
              {
                v3 *= 3;
              }
            }
            else
            {
              v3 *= 4;
            }
          }
          else
          {
            v3 *= 7;
          }
        }
        else
        {
          v3 *= 10;
        }
        if ( v3 > v26 )
        {
          v27 = v3 - v26;
          if ( (uint8_t)players_197F98[(int16_t)v45].traits[25] )
            v28 = 10 * v27;
          else
            v28 = 5 * v27;
          v24 += v28;
        }
      }
      if ( v24 > 0 && (int)Random_1247A0(0x64u) < v24 && !*(_WORD *)(313 * a1 + combatUnits_192864 + 59) )
        v52 = 1;
LABEL_74:
      return v52;   /* wave 184: 285B7 mov al, [var_4] */
    }
    v39 = 313 * i;
    if ( *(_BYTE *)(v39 + combatUnits_192864 + 36) || i == a1 || IsCombatUnitPresent_3E563(i) )
      continue;
    v34 = a1;
    v13 = Hook150_1E0C69(a1, i);   /* 1.50 0282E8; wave 184: 282E8 result */
    v12 = 313 * v34;
    v46 = v13;
    v14 = sub_35CAD(i);   /* wave 184: 282FE add [var_24], eax */
    v44 += v14;
    v35 = combatUnits_192864;
    v33 = v12;
    if ( *(_BYTE *)(v39 + combatUnits_192864 + 32) == *(_BYTE *)(v12 + combatUnits_192864 + 32) )
    {
      if ( (int16_t)v46 > Hook150_CodeByte(0x28321, 1) )
      {
        if ( (_WORD)v46 == (g_orion150 ? (uint16_t)(2 * *(int8_t *)Hook150_Eseg(0x23DCDE)) : 2) )   /* 1.50 02832D: sub_1E0C7D */
          ++v49;
      }
      else
      {
        v49 += 2;
      }
      continue;
    }
    v15 = CombatUnitHasWorkingSystem_4B0D3(i, 35);
    if ( (int16_t)v46 <= Hook150_CodeByte(0x28350, 1) )
      break;
    if ( (_WORD)v46 == (g_orion150 ? (uint16_t)(2 * *(int8_t *)Hook150_Eseg(0x23DCDE)) : 2) )   /* 1.50 028383: sub_1E0C7D */
    {
      ++v50;
      goto LABEL_20;
    }
    if ( (int16_t)v46 < (g_orion150 ? (int16_t)(7 * *(int8_t *)Hook150_Eseg(0x23DCDE)) : 7) && v15 )   /* 1.50 02838F: sub_1E0C8D */
    {
      v16 = *(uint8_t *)(v39 + combatUnits_192864 + 175);
      goto LABEL_28;
    }
LABEL_29:
    ;
  }
  v50 += 2;
LABEL_20:
  if ( v15 || !*(_WORD *)(v33 + combatUnits_192864 + 59) )
  {
    v16 = *(uint8_t *)(combatUnits_192864 + 313 * i + 175);
LABEL_28:
    v3 += v16 / 2;
    goto LABEL_29;
  }
  goto LABEL_29;
}
// 192864: using guessed type int combatUnits_192864;
// 192B14: using guessed type int combatMissiles_192B14;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;
// 199998: using guessed type int16_t numPlayers_199998;


//----- (000285C6) --------------------------------------------------------
int sub_285C6(int a1)
{
  int16_t v0; // si
  int16_t i; // dx
  int v2; // edi
  int v3; // eax
  int result; // eax
  a1 = (int16_t)a1;   /* eax spilled to var_8 (word ptr): read as a word */
  int16_t v5 = (int16_t)a1;   /* wave 184: 285CE push eax (owner) */
  int16_t v6; // [esp+4h] [ebp-4h]

  v0 = -1;
  v6 = 100;
  for ( i = 1; i < numCombatUnits_1998C0; ++i )
  {
    v2 = 313 * i;
    v3 = v2 + combatUnits_192864;
    if ( !*(_BYTE *)(v2 + combatUnits_192864 + 36)
      && !*(_BYTE *)(v3 + 176)
      && *(uint8_t *)(v3 + 32) == v5
      && IsCombatUnitPresent_3E563(i)
      && *(uint8_t *)(v2 + combatUnits_192864 + 37) < v6 )
    {
      v6 = *(uint8_t *)(v2 + combatUnits_192864 + 37);
      v0 = i;
    }
  }
  result = v0;
  if ( v0 != -1 )
    return sub_3AFB3(v0);
  return result;
}
// 192864: using guessed type int combatUnits_192864;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (0002864A) --------------------------------------------------------
int sub_2864A( int a1)
{
  int16_t v5; // si
  int16_t v6; // dx
  int16_t i; // bx
  uint8_t *v8; // eax
  int16_t v9; // [ebp-4] the other side

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v5 = 0;
  v6 = 0;
  v9 = (int16_t)a1 == combatAttacker_1998AC ? combatDefender_19988E : combatAttacker_1998AC;   /* wave 184: 28659 */
  for ( i = (int16_t)GetCombatColonyDefenseFlags_3A142(v9, 0) <= 0; i < numCombatUnits_1998C0; ++i )
  {
    v8 = (uint8_t *)(combatUnits_192864 + 313 * i);
    if ( !v8[36] && !v8[176] && (uint16_t)v8[32] != (uint16_t)a1 )
    {
      ++v6;
      if ( IsCombatUnitPresent_3E563(i) )
        ++v5;
    }
  }
  if ( v6 - v5 < 1 )
    sub_285C6(v9);   /* wave 184: 286D6 movsx eax, [var_4] */
  return v6 - v5;   /* wave 184: 286DF mov eax, edx; sub eax, esi */
}
// 192864: using guessed type int combatUnits_192864;
// 19988E: using guessed type int16_t combatDefender_19988E;
// 1998AC: using guessed type int16_t combatAttacker_1998AC;
// 1998C0: using guessed type int16_t numCombatUnits_1998C0;


//----- (000286E8) --------------------------------------------------------
int sub_286E8( int a1, int a2, int a3)
{
  int v3; // ecx
  int v4 = 0; // eax
  int v5; // eax
  int16_t v6; // cx
  int16_t v7; // si
  int16_t v8; // bx
  int16_t v9; // ax
  int v10; // ecx
  int v11; // edx
  int16_t v12; // cx
  int v13 = 0; // edx
  int v14; // esi
  int v15; // esi
  int v16; // ebx
  int v17; // esi
  int v20; // [esp+18h] [ebp-Ch] BYREF
  int v21; // [esp+1Ch] [ebp-8h] BYREF
  int v22; // [esp+20h] [ebp-4h]

  a2 = (int16_t)a2;   /* edx spilled to var_20 (word ptr): read as a word */
  a3 = (int16_t)a3;   /* ebx spilled to var_24 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  GetCombatUnitSize_49ED1(a1, &v20, &v21);
  HIWORD(v4) = HIWORD(v20);
  LOWORD(v4) = (int16_t)v20 / 20;
  v20 = v4;
  HIWORD(v4) = HIWORD(v21);
  LOWORD(v4) = (int16_t)v21 / 20;
  v21 = v4;
  v5 = 313 * v3 + combatUnits_192864;
  v6 = *(uint8_t *)(v5 + 33);
  v7 = *(uint8_t *)(v5 + 34);
  v8 = a2 / 20;
  v9 = a3 / 20;
  v22 = 0;
  if ( v6 <= a2 / 20 )
  {
    v11 = v6 + (int16_t)v20;
    if ( v11 > v8 )
      LOWORD(v11) = v8;
  }
  else
  {
    v10 = v6 - (int16_t)v20;
    LOWORD(v11) = a2 / 20;
    if ( v10 >= v8 )
      LOWORD(v11) = v10;
  }
  v12 = v11;
  if ( v7 <= v9 )
  {
    v14 = (int16_t)v21 + v7;
    LOWORD(v13) = a3 / 20;
    if ( v14 <= v9 )
      LOWORD(v13) = v14;
  }
  else
  {
    v13 = v7 - (int16_t)v21;
    if ( v13 < v9 )
      LOWORD(v13) = a3 / 20;
  }
  if ( v8 <= v12 )
  {
    v16 = v8 + (int16_t)v22;
    if ( v16 > v12 )
      LOWORD(v16) = v12;
  }
  else
  {
    v15 = v8 - (int16_t)v22;
    LOWORD(v16) = v12;
    if ( v15 >= v12 )
      LOWORD(v16) = v15;
  }
  if ( v9 <= (int16_t)v13 )
  {
    v17 = v9;
    v9 = v13;
    if ( v17 <= (int16_t)v13 )
      v9 = v17;
  }
  else if ( v9 < (int16_t)v13 )
  {
    v9 = v13;
  }
  return ((int16_t)ApproxDistance_134637(v12, v13, v16, v9) + 2) / 3;
}
// 192864: using guessed type int combatUnits_192864;


