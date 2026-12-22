#include <stdarg.h>
#include "orion_common.h"

/* colony destruction, blockades (0xDC3E3 - 0xE0A14) */

//----- (000DC3E3) --------------------------------------------------------
int sub_DC3E3(int a1)
{
  int v2; // edx

  v2 = 6;
  for ( ; v2 > 0 && *(_BYTE *)(a1 + driveTypes_17FE70[v2].tech + 279) != 3; --v2 )
    ;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}


//----- (000DC416) --------------------------------------------------------
int sub_DC416(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 5;
  for ( i = 15; i > 0 && *(_BYTE *)(a1 + *(int16_t *)((char *)&word_14A88 + i) + 279) != 3; i -= 3 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}


//----- (000DC449) --------------------------------------------------------
int sub_DC449(int a1)
{
  int v2; // edx
  int i; // eax

  v2 = 1;
  for ( i = 3; i > 0 && *(_BYTE *)(a1 + *(int16_t *)((char *)&word_14A9A + i) + 279) != 3; i -= 3 )
    --v2;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}


//----- (000DC47C) --------------------------------------------------------
void sub_DC47C(type_ai_player_tech *a1)
{
  int p;
  int item;
  int16_t q;
  int16_t k;
  int16_t d0;
  int16_t d2;
  int16_t d4;
  int16_t d7;
  int16_t d12;
  int16_t d14;
  int16_t d16;
  int16_t d17;
  int16_t bonus;
  uint8_t level;
  uint8_t contact;
  type_player *player;
  type_ai_player_tech *rec;
  type_ai_player_tech *other;
  type_army_bonus army;

  memset(a1, 0, 168);
  /* own technology levels */
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    player = &players_197F98[p];
    if ( player->eliminated )
      continue;
    rec = &a1[p];
    rec->unknown0 = sub_DC2F3((int)(intptr_t)player);
    rec->unknown2 = sub_DC323((int)(intptr_t)player);
    rec->unknown4 = sub_DC34F((int)(intptr_t)player);
    rec->unknown6 = sub_DC37B((int)(intptr_t)player);
    rec->unknown7 = sub_DC3AA((_BYTE *)player);
    rec->unknown11 = sub_DC3E3((int)(intptr_t)player);
    for ( k = 1; k <= 13; ++k )
    {
      item = weaponTypes_17F803[k].tech;
      if ( player->techs[item] == 3 )
      {
        level = techFields_17D904[techs_17E079[item].field].cost / 100;
        if ( level > rec->unknown12 )
          rec->unknown12 = level;
      }
    }
    for ( k = 14; k <= 20; ++k )
    {
      item = weaponTypes_17F803[k].tech;
      if ( player->techs[item] == 3 )
      {
        level = techFields_17D904[techs_17E079[item].field].cost / 100;
        if ( level > rec->unknown14 )
          rec->unknown14 = level;
      }
    }
    sub_EC15C(p, &army, 1);
    rec->unknown17 = army.poweredArmorBonus + (uint8_t)army.raceBonus + army.harnessBonus + army.armorBonus + army.shieldBonus + army.rifleBonus + (uint8_t)army.gravityBonus;
    rec->unknown17 += army.subterraneanBonus / 2;
    rec->unknown17 += (int)army.battleoidBonus >> 2;
    rec->unknown16 = army.battleoidHits + 4 * (army.poweredArmorHits + army.raceHits + 1);
  }
  /* how far behind the other players each one is */
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    player = &players_197F98[p];
    if ( player->eliminated )
      continue;
    rec = &a1[p];
    for ( q = numPlayers_199998 - 1; q >= 0; --q )
    {
      if ( p != q && !players_197F98[q].eliminated )
      {
        other = &a1[q];
        contact = player->playerContacts[q];
        d0 = other->unknown0 - rec->unknown0;
        d2 = other->unknown2 - rec->unknown2;
        d4 = other->unknown4 - rec->unknown4;
        d7 = other->unknown7 - rec->unknown7;
        d12 = other->unknown12 - rec->unknown12;
        d14 = other->unknown14 - rec->unknown14;
        d16 = other->unknown16 - rec->unknown16;
        d17 = other->unknown17 - rec->unknown17;
        if ( d0 > 0 )
          rec->unknown1 += contact ? 3 * d0 : d0;
        else if ( !d0 )
          rec->unknown1 += Random_1247A0(2u) - 1;
        if ( d2 > 0 )
          rec->unknown3 += contact ? 3 * d2 : d2;
        else if ( !d2 )
          rec->unknown3 += Random_1247A0(2u) - 1;
        if ( d4 > 0 )
          rec->unknown5 += contact ? 3 * d4 : d4;
        else if ( !d4 )
          rec->unknown5 += Random_1247A0(2u) - 1;
        if ( d7 > 0 && contact )
          rec->unknown8 += d7;
        if ( d12 > 0 )
          rec->unknown13 += contact ? 3 * d12 : d12;
        else if ( !d12 )
          rec->unknown13 += Random_1247A0(2u) - 1;
        if ( d14 > 0 )
          rec->unknown15 += contact ? 3 * d14 : d14;
        else if ( !d14 )
          rec->unknown15 += Random_1247A0(2u) - 1;
        if ( contact )
        {
          ++rec->unknown10;
          bonus = 1;
          if ( d16 > 0 && d17 > 0 )
            bonus = d17 * d16 / 20;
          else if ( d16 > 0 )
            bonus = d16 / 4;
          else if ( d17 > 0 )
            bonus = d17 / 5;
          if ( !bonus )
            bonus = 1;
          rec->unknown19 += bonus;
        }
      }
      if ( player->objective == 1 )
      {
        ++rec->unknown1;
        ++rec->unknown5;
      }
      else if ( player->objective == 3 )
      {
        ++rec->unknown5;
      }
      if ( player->personality == 2 )
      {
        ++rec->unknown1;
        ++rec->unknown5;
      }
    }
    rec->unknown20 = player->techs[184] != 3 && FindColonyTarget_D8C79(p) == -1;
  }
}


//----- (000DCA69) --------------------------------------------------------
void sub_DCA69()
{
  type_player *v0; // ebx
  type_ai_player_tech v1[8]; // [esp+0h] [ebp-A8h] BYREF

  dword_1AA1D0 = v1;
  sub_DC47C(v1);
  v0 = &players_197F98[numPlayers_199998];
  while ( v0 > players_197F98 )
  {
    --v0;
    if ( !v0->eliminated && v0->objective != 100 )
    {
      sub_DC288(v0);
      if ( v0->techs[62] == 3 && !v0->unknown2238[31] )
        sub_5B0AA((int)(v0 - players_197F98));
    }
  }
  dword_1AA1D0 = 0;
}


//----- (000DCAEE) --------------------------------------------------------
int sub_DCAEE( int a1)
{
  int v2; // edx
  int v4; // ebx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = 83;
  v4 = 0;
  do
  {
    --v2;
    if ( players_197F98[a1].researchTopics[v2] == 3 && v4 < techFields_17D904[v2].cost )
      v4 = techFields_17D904[v2].cost;
  }
  while ( v2 > 0 );
  return v4 / 25;
}


//----- (000DCB47) --------------------------------------------------------
int sub_DCB47(int a1, int a2)
{
  int v2; // ecx
  type_star *v3; // ebx
  uint8_t v4; // al
  int16_t v6; // [esp+0h] [ebp-Ch]

  a1 = (int16_t)a1;   /* eax spilled to var_C (word ptr): read as a word */
  v6 = a1;   /* wave 181: v6 saved by the prologue (push eax) */
  v2 = 0;
  v3 = &stars_19306C[numStars_19999A];
  while ( v3 > stars_19306C )
  {
    v4 = *(_BYTE *)(((unsigned int)(intptr_t)v3) - 57);
    --v3;
    if ( ((uint8_t)(1 << a2) & v4) != 0 )
    {
      if ( ((uint8_t)(1 << v6) & v4) != 0 )
      {
        v2 += 5;
      }
      else if ( IsStarInPlayerRange_FF666(((unsigned int)(intptr_t)v3), v6) )
      {
        ++v2;
      }
    }
  }
  return v2;
}


//----- (000DCBB0) --------------------------------------------------------
void sub_DCBB0()
{
  type_player *v0; // eax
  char *v1; // edx
  char *v2; // ebx
  char v3; // [esp+0h] [ebp-4h]

  v0 = &players_197F98[numPlayers_199998];
  v1 = ((_BYTE *)v0) + 2207;
  v2 = ((_BYTE *)v0) + 2238;
  while ( v0 > players_197F98 )
  {
    --v0;
    v1 -= 3753;
    v2 -= 3753;
    if ( v0->unknown2238[31] )
    {
      if ( !v0->unknown2238[32] )
      {
        v3 = v0->traits[0];
        qmemcpy(v1, v2, 0x1Fu);
        v0->unknown2238[32] = 1;
        v0->traits[0] = v3;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDCA62 je epilog funkce */
}


//----- (000DCC31) --------------------------------------------------------
char sub_DCC31(int a1, int a2)
{
  int16_t v3; // ax
  char v4; // cl
  int16_t v5; // si

  v3 = numPlayers_199998;
  v4 = 0;
  v5 = 0;
  while ( v3 > 0 )
  {
    if ( *(_BYTE *)(--v3 + a1 + 1583) )
      v5 += *(_WORD *)(2 * v3 + a1 + 1444);
  }
  if ( v5 >= 0 && (int16_t)CalcTradeTreatyBase_101B3C(a1, a2) < *(int16_t *)(a1 + 178) )
    return 1;
  return v4;
}


//----- (000DCC83) --------------------------------------------------------
char sub_DCC83(int a1, int a2)
{
  int16_t v3; // ax
  int16_t v4; // si

  v3 = numPlayers_199998;
  v4 = 0;
  while ( v3 > 0 )
  {
    if ( *(_BYTE *)(--v3 + a1 + 1591) )
      v4 += *(_WORD *)(2 * v3 + a1 + 1478);
  }
  if ( v4 >= 0 )
  {
    /* wave 184: DCCC3 cmp ax, [ebx+0ACh]; jmp DCC78 (jge -> al = 0, else al = 1) */
    return sub_101C93(a1, a2) < *(int16_t *)(a1 + 172);
  }
  return 0;   /* DCCB7 jl DCC7C - cl = 0 */
}


//----- (000DCCCC) --------------------------------------------------------
int sub_DCCCC(char *a1)
{
  int v2; // eax
  int v3; // edi
  int v4; // esi
  int v5; // ecx
  int v6; // eax
  int v7; // eax
  int v9; // [esp+4h] [ebp-14h]
  int v10; // [esp+8h] [ebp-10h]
  int v11; // [esp+Ch] [ebp-Ch]
  char v12; // [esp+14h] [ebp-4h]

  v11 = *a1;
  v2 = 113 * planets_1930D4[*((int16_t *)a1 + 1)].star;
  v3 = v2 + (uint8_t*)stars_19306C;
  v4 = stars_19306C[planets_1930D4[*((int16_t *)a1 + 1)].star].officerIndex[v11];
  v10 = -1;
  if ( v4 != -1 )
  {
    v5 = v3 + 10;
    v12 = 0;
    v9 = v2 + (uint8_t*)stars_19306C;
    do
    {
      v6 = *(int16_t *)(v5 + 72);
      v5 -= 2;
      if ( v6 != -1 )
      {
        v7 = planets_1930D4[v6].colony;
        if ( v7 != -1 && colonies_192B18[v7].owner == v11 && (int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361 != v7 )
          v12 = 1;
      }
    }
    while ( v5 != v9 );
    if ( !v12 )
    {
      if ( leaders_1930DC[v4].eta <= 0 )
      {
        DetachLeader_941C6(v4, v3);
        v10 = v4;
      }
      else
      {
        UnassignLeader_944A3(v4, v3);
      }
      *(_BYTE *)(v11 + v3 + 66) = -1;
    }
  }
  return v10;
}


//----- (000DCDAC) --------------------------------------------------------
void DestroyColony_DCDAC(type_colony *a1, int a2)
{
  int16_t v3; // si
  _BYTE *v4; // eax
  /* wave 182: v5..v9 are one 18-byte record in the frame (ebp-18h) */
  _BYTE blkDCDAC_v5[18];
#define v5 (*(int *)(blkDCDAC_v5 + 0))
#define v6 (*(int *)(blkDCDAC_v5 + 4))
#define v7 (*(int *)(blkDCDAC_v5 + 8))
#define v8 (*(int *)(blkDCDAC_v5 + 12))
#define v9 (*(int16_t *)(blkDCDAC_v5 + 16))
  type_star *v10; // [esp+14h] [ebp-4h]

  v10 = &stars_19306C[planets_1930D4[a1->planet].star];
  EndColonyEvents_2401F((int)(a1 - colonies_192B18));
  v3 = sub_DCCCC(((char *)a1));
  if ( a2 != -1 )
  {
    v5 = v6 = v7 = v8 = v9 = 0;   /* wave 184: was memset(&v5, 0, 18) - the 18-byte message is 5 separate locals here */
    LOBYTE(v5) = 7;
    HIWORD(v5) = (uint16_t)a1->planet;
    LOWORD(v6) = a2;
    HIWORD(v6) = v3;
    LOBYTE(v7) = a1->isOutpost;
    AddTurnMessage_EF629(v5, v6, v7, v8, v9, a1->owner);
  }
  if ( (uint16_t)players_197F98[*((char *)a1)].homePlayerId == (uint16_t)a1->planet )
    sub_ECB65(a1->owner, (int)(a1 - colonies_192B18));
  ClearBuildQueue_B20A1((int)(a1 - colonies_192B18));
  planets_1930D4[a1->planet].colony = -1;
  memset(((char *)a1), 0, 361);
  a1->owner = -1;
  v4 = (_BYTE *)v10;
  a1->planet = -1;
  UpdateStarSummary_E5296((type_star *)v4);
#undef v5
#undef v6
#undef v7
#undef v8
#undef v9
}


//----- (000DCEBD) --------------------------------------------------------
static bool IsBombTarget(int building)
{
  switch ( building )
  {
    case 8:
    case 9:
    case 40:
    case 41:
      return false;
    case 26:
    case 27:
    case 42:
    case 47:
      return g_orion150;   /* 1.50 DCF01, DCF06, DCF0B, DCF10: 1Ah, 1Bh, 2Ah, 2Fh -> 8 */
  }
  return true;
}

static void SetColonyDestroyed(const type_colony *colony, type_bombardment *bombing)
{
  bombing->destroyed = 1;
  players_197F98[colony->owner].unknown1791[bombing->attacker] += 10;
}

static void KillColonist(type_colony *colony, type_bombardment *bombing, int index)
{
  ++bombing->populationLost;
  colony->colonists[index] = colony->colonists[--colony->population];
  ++players_197F98[colony->owner].unknown1791[bombing->attacker];
}

/* one hit on a random target of the colony; returns the number of the bombs used, 0 = not enough of them */
int BombColony_DCEBD(type_colony *colony, type_bombardment *bombing, int bombs)
{
  const type_player *owner = &players_197F98[colony->owner];
  int colonyId = colony - colonies_192B18;
  uint8_t targets[49];
  int numTargets = 0;
  int total;
  int hit;
  int cost;
  int i;

  for ( i = 48; i >= 0; --i )
    if ( colony->buildings[i] && IsBombTarget(i) )
      targets[numTargets++] = i;
  total = numTargets + colony->soldiers + colony->tanks;
  if ( colony->buildProgress )
    ++total;
  if ( colony->population != 1 )
    total += colony->population;
  else if ( !total )
  {
    uint16_t *people = &colony->racePopulation[colony->colonists[0] & 0xF];

    if ( (int16_t)*people > 100 )
      *people -= 100;
    else
    {
      ++bombing->populationLost;
      *people = 0;
      colony->population = 0;
      if ( colony->buildings[9] )
        RemoveColonyBuilding_145EA(colonyId, 9, 0);
      SetColonyDestroyed(colony, bombing);
    }
    bombing->hit = 1;
    return 1;
  }
  if ( !total )
    return 0;

  hit = Random_1247A0(total) - 1;
  if ( hit < numTargets )
  {
    /* 1.50 DD021, DD03B: sub_1E085C, 1E087B - the last building of an empty colony counts as the colony */
    bool last = g_orion150 && !colony->population && numTargets == 1;

    RemoveColonyBuilding_145EA(colonyId, targets[hit], 0);
    bombing->buildingsLost[targets[hit]] = 1;
    if ( last )
      SetColonyDestroyed(colony, bombing);
    bombing->hit = 1;
    return 1;
  }
  hit -= numTargets;
  if ( hit < colony->soldiers )
  {
    cost = owner->techs[144] == 3 ? 2 : 1;
    if ( owner->traits[11] )
      ++cost;
    if ( cost > bombs )
      return 0;
    --colony->soldiers;
    ++bombing->soldiersLost;
    bombing->hit = 1;
    return cost;
  }
  hit -= colony->soldiers;
  if ( hit < colony->tanks )
  {
    cost = owner->techs[24] == 3 ? 3 : 2;
    if ( owner->traits[11] )
      ++cost;
    if ( cost > bombs )
      return 0;
    --colony->tanks;
    ++bombing->tanksLost;
    bombing->hit = 1;
    return cost;
  }
  hit -= colony->tanks;
  if ( hit < (int16_t)colony->buildProgress )   /* DD0E8: a larger stored production is hit more often (1.50 manual, Planet Hits) */
  {
    bombing->productionLost = colony->buildProgress;
    colony->buildProgress = 0;
  }
  else
    KillColonist(colony, bombing, hit);
  bombing->hit = 1;
  return 1;
}


//----- (000DD13E) --------------------------------------------------------
static bool ColonyHasBuilding(const type_colony *colony)
{
  int i;

  for ( i = 0; i < 49; ++i )
    if ( colony->buildings[i] )
      return true;
  return false;
}

/* one hit of a biological weapon */
void DropSpores_DD13E(type_colony *colony, type_bombardment *bombing)
{
  int victim = -1;
  int count = 0;
  int i;

  for ( i = colony->population - 1; i >= 0; --i )
    if ( (colony->colonists[i] & 0xF) != 8 && Random_1247A0(++count) == 1 )
      victim = i;
  if ( victim < 0 )
    return;
  bombing->hit = 1;
  if ( colony->population >= 2
    && (int)Random_1247A0(colony->population + colony->soldiers + colony->tanks) <= colony->population )
  {
    ++bombing->sporePopulationLost;
    KillColonist(colony, bombing, victim);
  }
  else if ( colony->soldiers && (int)Random_1247A0(colony->soldiers + colony->tanks) <= colony->soldiers )
  {
    --colony->soldiers;
    ++bombing->soldiersLost;
  }
  else if ( colony->population >= 2 || colony->tanks )
  {
    --colony->tanks;
    ++bombing->tanksLost;
  }
  else
  {
    uint16_t *people = &colony->racePopulation[colony->colonists[0] & 0xF];

    if ( (int16_t)*people > 100 )
    {
      colony->racePopulation[colony->colonists[victim] & 0xF] -= 100;
      return;
    }
    ++bombing->populationLost;
    ++bombing->sporePopulationLost;
    *people = 0;
    colony->population = 0;
    if ( !ColonyHasBuilding(colony) )
      SetColonyDestroyed(colony, bombing);
  }
}


//----- (000DD2F2) --------------------------------------------------------
/* all hits: the biological weapons first, then the bombs */
void BombardColony_DD2F2(type_bombardment *bombing)
{
  type_colony *colony = &colonies_192B18[bombing->colony];
  int spores = bombing->sporeHits;
  int bombs = bombing->bombs;

  while ( bombs + spores > 0 )
  {
    if ( spores )
    {
      DropSpores_DD13E(colony, bombing);
      --spores;
    }
    else
    {
      int used = BombColony_DCEBD(colony, bombing, bombs);

      if ( !used )
        break;
      bombs -= used;
      bombing->bombsUsed += used;
    }
  }
}


//----- (000DD351) --------------------------------------------------------
int sub_DD351( int a1, char *a2)
{
  int v3; // eax
  int result; // eax

  if ( *(_DWORD *)(dword_1AA250 + 1148) == 14 )
  {
    memmove(dword_1AA250, dword_1AA250 + 82, 1066);
    *(_DWORD *)(dword_1AA250 + 1148) = 13;
  }
  v3 = dword_1AA250;
  *(_BYTE *)(82 * *(_DWORD *)(dword_1AA250 + 1148) + dword_1AA250) = a1;
  strcpy((char *)(82 * *(_DWORD *)(v3 + 1148) + v3 + 1), a2);
  result = dword_1AA250;
  ++*(_DWORD *)(dword_1AA250 + 1148);
  return result;
}


//----- (000DD3B8) --------------------------------------------------------
int sub_DD3B8(char *a1)
{
  int result; // eax
  int v3; // eax
  int v4; // [esp+0h] [ebp-8h]
  int v5; // [esp+4h] [ebp-4h]

  v5 = numPlayers_199998;
  result = 3753 * numPlayers_199998;
  v4 = result;
  while ( v4 > 0 )
  {
    v4 -= 3753;
    result = v4 + (uint8_t*)players_197F98;
    --v5;
    if ( *(_BYTE *)(v4 + (uint8_t*)players_197F98 + 40) == 100 )
    {
      v3 = NetSendMessage_F6816(*(int16_t *)(v4 + (uint8_t*)players_197F98 + 43), 39, (int)a1, strlen(a1) + 1);
      result = ServiceAudioTick_FE8BE(v3, 0, 0, 0);
    }
  }
  return result;
}


//----- (000DD42A) --------------------------------------------------------
void sub_DD42A(char *a1)
{
  unsigned int v2; // kr04_4
  int16_t v3; // ax
  int v4; // eax
  int v5; // [esp+0h] [ebp-Ch]
  _BYTE *v6; // [esp+4h] [ebp-8h]
  int v7; // [esp+8h] [ebp-4h]

  v5 = numPlayers_199998;
  v6 = a1 + 80;
  v7 = numPlayers_199998;
  while ( 3753 * v7 > 0 )
  {
    --v7;
    --v5;
    if ( players_197F98[v7].objective == 100 )
    {
      v2 = strlen(a1) + 1;
      v3 = v2 - 1;
      if ( (int)(v2 - 1) > 80 )
      {
        v3 = 80;
        *v6 = 0;
      }
      v4 = NetSendMessage_F6816(players_197F98[v7].networkPlayerId, 45, (int)a1, v3 + 1);
      ServiceAudioTick_FE8BE(v4, 0, 0, 0);
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDD423 je epilog funkce */
}


//----- (000DD4FD) --------------------------------------------------------
/* the texts of the colony screens follow one another; returns the first byte after them */
char *SetColonyTexts_DD4FD(char *text)
{
  char **const slots[] = {
    &dword_1AA31C, &dword_1AA32C, &dword_1AA2FC, &dword_1AA308, &dword_1AA320, &dword_1AA314,
    &dword_1AA30C, &dword_1AA328, &dword_1AA324, &dword_1AA310, &dword_1AA304, &dword_1AA33C,
    &dword_1AA318, &dword_1AA300, &dword_1AA2F4, &dword_1AA2F8, &dword_1AA330, &dword_1AA338,
    &dword_1AA334, &dword_1AA340, &dword_1AA2D0, &dword_1AA2E4, &dword_1AA290, &dword_1AA2CC,
    &dword_1AA2EC, &dword_1AA294, &dword_1AA2A8, &dword_1AA2BC, &dword_1AA2C4, &dword_1AA2E8,
    &dword_1AA2C8, &dword_1AA2D4, &dword_1AA2B0, &dword_1AA2B8, &dword_1AA2A4, &dword_1AA298,
    &dword_1AA2AC, &dword_1AA2D8, &dword_1AA29C, &dword_1AA2C0, &dword_1AA2DC, &dword_1AA2A0,
    &dword_1AA2E0, &dword_1AA2F0, &dword_1AA2B4, &dword_1AA260, &dword_1AA288, &dword_1AA258,
    &dword_1AA28C, &dword_1AA270, &dword_1AA264, &dword_1AA274, &dword_1AA284, &dword_1AA254,
    &dword_1AA26C, &dword_1AA280, &dword_1AA27C, &dword_1AA268, &dword_1AA278, &dword_1AA25C
  };
  size_t i;

  for ( i = 0; i < sizeof(slots) / sizeof(slots[0]); ++i )
  {
    *slots[i] = text;
    text += strlen(text) + 1;
  }
  return text;
}


//----- (000DD9F2) --------------------------------------------------------
/* the leader of the system who is there already, -1 = none */
int GetColonyLeader_DD9F2(const type_colony *colony)
{
  int leader = stars_19306C[planets_1930D4[colony->planet].star].officerIndex[colony->owner];

  return leader != -1 && leaders_1930DC[leader].eta ? -1 : leader;
}


//----- (000DDA36) --------------------------------------------------------
char *FormatSignedFraction_DDA36(int a1, int a2)
{
  int v2; // ebx
  int v3; // esi
  int v4; // edi
  int i; // ebx
  char *v6; // [esp+4h] [ebp-4h]

  v2 = a1;
  if ( a1 >= 0 )
  {
    byte_1AA344 = 43;
  }
  else
  {
    byte_1AA344 = 45;
    v2 = -a1;
  }
  v6 = (char *)&unk_1AA345 + sprintf(&unk_1AA345, "%d", v2 / a2);
  v3 = v2 % a2;
  if ( v2 % a2 )
  {
    v4 = 1;
    for ( i = 10; a2 * (v3 * i / a2) != v3 * i && v4 < 5; i *= 10 )
      ++v4;
    if ( i )
      sprintf(v6, ".%d", v3 * i / a2);
  }
  return (char *)&byte_1AA344;   /* wave 184: DDACA mov eax, offset byte_1A2344 */
}


//----- (000DDAD4) --------------------------------------------------------
int sub_DDAD4(int a1)
{
  int v1; // ebx
  int v2; // ecx
  int v3; // edx
  int v5; // eax
  int v6; // eax

  if ( *(_BYTE *)(a1 + 10) >= 2u && !*(_BYTE *)(a1 + 311) )
  {
    v1 = *(uint8_t *)(a1 + 10);
    v2 = -1;
    v3 = a1 + 4 * v1;
    while ( v1 > 0 )
    {
      v5 = *(_DWORD *)(v3 + 8);
      v3 -= 4;
      v6 = v5 & 0xF;
      --v1;
      if ( v6 < 8 )
      {
        if ( v2 == -1 )
        {
          v2 = v6;
        }
        else if ( v6 != v2 )
        {
          return -4;
        }
      }
    }
  }
  return 0;
}


//----- (000DDB25) --------------------------------------------------------
void sub_DDB25(char *a1, char *a2)
{
  type_player *v4; // ecx
  unsigned int v5; // esi
  int v6; // eax
  type_leader *v7; // edx
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  char *v13; // edi
  char *v14; // edi
  char *v15; // edi
  char *v16; // [esp+0h] [ebp-2Ch]
  int v17; // [esp+8h] [ebp-24h]
  int v18; // [esp+Ch] [ebp-20h]
  int v19; // [esp+10h] [ebp-1Ch]
  int v20; // [esp+14h] [ebp-18h]
  int v21; // [esp+18h] [ebp-14h]
  int v22; // [esp+1Ch] [ebp-10h]
  int v23; // [esp+20h] [ebp-Ch]
  int v24; // [esp+24h] [ebp-8h]
  int v25; // [esp+28h] [ebp-4h]

  v4 = &players_197F98[*a1];
  v17 = 0;
  v24 = 0;
  v19 = 0;
  v25 = 0;
  v23 = 0;
  v20 = 0;
  v21 = 0;
  v5 = (int8_t)v4->traits[0] / 2;
  v22 = 0;
  v18 = Hook150_1E2AE8((int)a1, (char *)(uintptr_t)((int)(intptr_t)v4));   /* 1.50 DDB8A: call sub_1E2AE8 */
  v16 = (char *)&unk_179F5F;
  a1[7] = byte_DD4C4[(int8_t)v4->traits[0]];
  if ( v5 == 3 )
    goto LABEL_31;
  v6 = GetColonyLeader_DD9F2((type_colony *)a1);
  if ( v6 != -1 )
  {
    v7 = &leaders_1930DC[v6];
    if ( *(char *)((uint8_t*)v7 + 43) < 0 )
    {
      v8 = (3 * (int16_t)GetLeaderLevelForPlayer_94951(v6) + 4) / 2;
LABEL_7:
      v25 = v8;
      goto LABEL_8;
    }
    if ( (*(_BYTE *)((uint8_t*)v7 + 43) & 0x40) != 0 )
    {
      v8 = (int16_t)GetLeaderLevelForPlayer_94951(v6) + 1;
      goto LABEL_7;
    }
  }
LABEL_8:
  if ( a1[330] )
    v9 = 4;
  else
    v9 = 0;
  v17 = v9;
  if ( v4->techs[195] == 3 )
    v10 = 4;
  else
    v10 = 0;
  v24 = v10;
  if ( a1[341] )
    v11 = 6;
  else
    v11 = 0;
  v19 = v11;
  if ( (int8_t)players_197F98[*a1].traits[0] / 2 != 3 )
  {
    v12 = v4->homePlayerId;
    if ( v12 == -1 || !colonies_192B18[planets_1930D4[v12].colony].buildings[9] )
      v20 = byte_DD4CC[(int8_t)players_197F98[*a1].traits[0] / 2];
  }
  if ( v5 <= 1 && v4->techs[147] == 3 )
    v23 = 2;
  if ( a1[332] )
  {
    v22 = (uint8_t)byte_DD4CF[(int8_t)v4->traits[0]];
  }
  else if ( a1[312] )
  {
    v21 = (uint8_t)byte_DD4CF[(int8_t)v4->traits[0]];
  }
  else if ( v5 <= 1 )
  {
    v16 = dword_1AA32C;
  }
  a1[7] += v18 + v25 + v19 + v24 + v17;
  a1[7] += v23;
  a1[7] += v22 + v21;
  a1[7] += v20;
LABEL_31:
  if ( a2 )
  {
    if ( v5 != 3 )
    {
      v13 = &a2[sprintf(a2, "%s", aT1565)];
      v14 = &v13[sprintf(v13, "%s", byte_179F6E)];
      v15 = &v14[sprintf(v14, "\t%+d%%\t%s%s\r", 5 * byte_DD4C4[(int8_t)v4->traits[0]], dword_1AA308, v16)];
      if ( v20 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v20, dword_1AA320);
      if ( v18 )
        v15 += sprintf(v15, "\t%d%%\t%s\r", 5 * v18, dword_1AA314);
      if ( v21 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v21, (char *)off_17EB63);
      if ( v22 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v22, (char *)off_17ECDF);
      if ( v23 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v23, (char *)(intptr_t)off_17E7F0);
      if ( v17 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v17, (char *)off_17ECB9);
      if ( v24 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v24, (char *)(intptr_t)off_17EA60);
      if ( v19 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v19, (char *)off_17ED8A);
      if ( v25 )
        v15 += sprintf(v15, "\t%+d%%\t%s\r", 5 * v25, dword_1AA328);
      v15 += sprintf(v15, asc_179F93);
      sprintf(v15, "\t%+d%%\t%s\r", 5 * *(char *)(a1 + 7), dword_1AA324);   /* wave 184: DDEF6 jmp DEB0E (aDS_4) */
      return;
    }
    strcpy(a2, dword_1AA2FC);
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}


//----- (000DDEFB) --------------------------------------------------------
int16_t sub_DDEFB( int a1)
{
  char v2[2000]; // [esp+0h] [ebp-7D0h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_DDB25((char *)(361 * a1 + (uint8_t*)colonies_192B18), v2);
  return ShowTitledMessage_A5EB2(dword_1AA310, (int)v2);
}


//----- (000DDF2C) --------------------------------------------------------
/* the output of a colonist of each race on the colony used last, 99 = not known */
typedef struct {
  const type_colony *colony;
  int8_t player;
  int8_t output[10];
} type_output_cache;

static int8_t *GetCachedOutput(type_output_cache *cache, const type_colony *colony, int player, int race, bool reset)
{
  if ( cache->colony != colony || cache->player != player || reset )
  {
    memset(cache->output, 99, sizeof(cache->output));
    cache->colony = colony;
    cache->player = player;
  }
  return &cache->output[race];
}

static int AddBuilding(const type_colony *colony, type_production *production, int building, int bonus)
{
  if ( !colony->buildings[building] )
    return 0;
  if ( production )
    production->buildings[building] = bonus;
  return bonus;
}

/* food, industry, research */
static int16_t (*const raceOutput[3])(const type_colony *colony, int player, int race, type_production *production) = {
  GetRaceFood_DE0C6, GetRaceIndustry_DED47, GetRaceResearch_DFE77
};

/* the quarters of the output a colonist of the race keeps in the gravity of the planet */
int GetGravityFactor_DDF2C(const type_colony *colony, int race)
{
  if ( colony->buildings[25] || race >= 8 )
    return 4;
  switch ( planets_1930D4[colony->planet].gravity )
  {
    case 0:
      return players_197F98[race].traits[10] ? 4 : 3;
    case 1:
      return players_197F98[race].traits[10] ? 3 : 4;
    case 2:
      return players_197F98[race].traits[11] ? 4 : 2;
  }
  return 4;
}


//----- (000DDFD3) --------------------------------------------------------
/* the output of the colonist in the job, in sixteenths */
int16_t GetColonistOutput_DDFD3(const type_colony *colony, const uint32_t *colonist, int job)
{
  int race = *colonist & 0xF;
  int output = raceOutput[job](colony, colony->owner, race, NULL);

  if ( output > 0 )
    output *= ((*colonist & 0x400) != 0 ? 3 : 4) * GetGravityFactor_DDF2C(colony, race);
  return job == 0 ? output / 2 : output;
}


//----- (000DE03E) --------------------------------------------------------
/* food in halves; the parts go to production if it is given */
int16_t GetFoodPerFarmer_DE03E(const type_colony *colony, int player, type_production *production)
{
  int food = planets_1930D4[colony->planet].foodbase;

  if ( !g_orion150 )   /* 1.50 DE056: nop */
    food *= 2;
  if ( production )
    production->planet = food;
  if ( !food && players_197F98[player].techs[29] == 3 )
  {
    food = g_orion150 ? *Hook150_Eseg(0x23CDDD) : 2;   /* 1.50 0DE07E: sub_1E2C4D - byte 23CDDD */
    if ( production )
      production->techs[29] = food;
  }
  if ( food > 0 )
  {
    food += AddBuilding(colony, production, 46, 4);
    food += AddBuilding(colony, production, 4, g_orion150 ? *Hook150_Eseg(0x23CDDF) : 2);   /* 1.50 0DE0B2: sub_1E2C86 */
  }
  return food;
}


//----- (000DE0C6) --------------------------------------------------------
/* food in halves of a farmer of the race (9 = natives, 8 = androids) */
int16_t GetRaceFood_DE0C6(const type_colony *colony, int player, int race, type_production *production)
{
  static type_output_cache cache;
  int food = colony->owner != player || production ? GetFoodPerFarmer_DE03E(colony, player, production) : colony->foodPerFarmer;
  int8_t *cached;
  int bonus = 0;
  int climate = 0;

  if ( food <= 0 )
    return food;
  cached = GetCachedOutput(&cache, colony, player, race, production);
  if ( !g_orion150 && *cached != 99 )   /* 1.50 DE14B: nop */
    return *cached;
  if ( race < 8 )
  {
    bonus = (int8_t)players_197F98[race].traits[2];
    if ( players_197F98[race].traits[12] )   /* aquatic: as on a better climate */
    {
      switch ( colony->climate )
      {
        case 4:   /* 1.50 0DE18B: sub_1E441A */
          climate = byte_17D81C[g_orion150 && *Hook150_Eseg(0x23F0A2) == 1 ? 6 : 8] - byte_17D81C[4];
          break;
        case 6:
          climate = byte_17D81C[8] - byte_17D81C[6];
          break;
        case 5:
        case 8:
          climate = byte_17D81C[9] - byte_17D81C[colony->climate];
          break;
      }
      if ( !g_orion150 )   /* 1.50 DE1BC: nop */
        climate *= 2;
    }
  }
  else if ( race == 8 )
    bonus = 6;
  else if ( race == 9 )
    bonus = 4;
  if ( production )
  {
    production->races[race] = bonus;
    production->climate = climate;
  }
  food += bonus + climate;
  *cached = food;
  return food;
}


//----- (000DE22C) --------------------------------------------------------
/* the output of a working colonist: at least 1, food only where the planet gives any */
int16_t GetUnitOutput_DE22C(const type_colony *colony, const uint32_t *colonist, int job, type_production *production)
{
  int16_t output = raceOutput[job](colony, colony->owner, *colonist & 0xF, production);

  if ( output <= 0 )
    return job || colony->foodPerFarmer ? 1 : 0;
  return output;
}


//----- (000DE280) --------------------------------------------------------
/* twentieths of the output the government adds in the job */
static int GetGovernmentBonus(int government, int job)
{
  static const int8_t research[8] = { -10, -5, 0, 0, 10, 15, 0, 0 };

  if ( job == 2 )
    return research[government];
  if ( government < 6 )
    return 0;
  if ( g_orion150 && job == 0 )   /* 1.50 0DE500: sub_1E1700 */
    return (int8_t)*Hook150_Eseg(government == 7 ? 0x23D0E7 : 0x23D0E6);
  return government == 7 ? 20 : 10;
}

/* food (job 0), industry (1) or research (2) of all the working colonists; the parts go to production if it is given */
int16_t CalcProduction_DE280(const type_colony *colony, int job, type_production *production)
{
  static const uint32_t leaderSkills[3] = { 4, 0x100, 0x1000 };   /* the advanced skill is the next bit */
  const type_player *owner = &players_197F98[colony->owner];
  const bool blockaded = ((stars_19306C[planets_1930D4[colony->planet].star].blockaded >> colony->owner) & 1) != 0;
  const int government = owner->traits[0];
  const int leader = GetColonyLeader_DD9F2(colony);
  type_production sum = { 0 };
  int leaderBonus = 0;
  int c;
  int i;

  if ( leader != -1 )
  {
    if ( (leaders_1930DC[leader].specialSkills & (leaderSkills[job] << 1)) != 0 )
      leaderBonus = 3 * (GetLeaderLevelForPlayer_94951(leader) + 1);
    else if ( (leaders_1930DC[leader].specialSkills & leaderSkills[job]) != 0 )
      leaderBonus = 2 * (GetLeaderLevelForPlayer_94951(leader) + 1);
  }
  for ( c = colony->population - 1; c >= 0; --c )
  {
    const uint32_t *colonist = &colony->colonists[c];
    const int race = *colonist & 0xF;
    type_production unit = { 0 };
    int output;

    if ( (*colonist & 0x200) == 0 || ((*colonist >> 7) & 3) != job )
      continue;
    output = GetUnitOutput_DE22C(colony, colonist, job, production ? &unit : NULL);
    if ( production )
    {
      sum.planet += unit.planet;
      sum.races[race] += unit.races[race];
      for ( i = 0; i < 204; ++i )
        sum.techs[i] += unit.techs[i];
      for ( i = 0; i < 49; ++i )
        sum.buildings[i] += unit.buildings[i];
      sum.climate += unit.climate;
      sum.special += unit.special;
      sum.ownTech += unit.ownTech;
    }
    /* in twentieths */
    unit.units = 20 * output;
    unit.gravity = -5 * output * (4 - GetGravityFactor_DDF2C(colony, race));
    unit.leader = leaderBonus * output;
    if ( (*colonist & 0x400) != 0 )
      unit.prisoners = -5 * output;
    if ( government / 2 != 3 && (job == 1 || race != 8) )
      unit.morale = colony->morale * output;
    unit.government = GetGovernmentBonus(government, job) * output;
    if ( blockaded && job != 2 )
      unit.blockade = -10 * output;
    if ( owner->objective != 100 )
      unit.difficulty = byte_DD4D7[difficulty_199CB0];
    unit.total = unit.units + unit.gravity + unit.leader + unit.prisoners + unit.morale + unit.government + unit.blockade + unit.difficulty;
    if ( !g_orion150 )   /* 1.50 DE609: nop */
      unit.total += unit.special;

    sum.units += unit.units;
    sum.gravity += unit.gravity;
    sum.leader += unit.leader;
    sum.prisoners += unit.prisoners;
    sum.morale += unit.morale;
    sum.government += unit.government;
    sum.blockade += unit.blockade;
    sum.difficulty += unit.difficulty;
    if ( unit.total > 0 )
      sum.total += unit.total;
  }
  if ( production )
    *production = sum;
  return job == 0 ? (sum.total + 20) / 40 : (sum.total + 10) / 20;
}


//----- (000DE664) --------------------------------------------------------
static const char *GetBuildingName(int building)
{
  return techName_17EB2A[building + 1];
}

static const char *GetTechName(int tech)
{
  return (const char *)(intptr_t)techs_17E079[tech].name;
}

/* the lines of the production windows */
static char *PrintValue(char *text, int value, const char *label)
{
  return text + sprintf(text, "\t%+d\t%s\r", value, label);
}

static char *PrintFraction(char *text, int value, int unit, const char *label)
{
  return text + sprintf(text, "\t%s\t%s\r", FormatSignedFraction_DDA36(value, unit), label);
}

/* 1.50 0DE76F, 0DE794, 0DE854, 0DE881, 0DE8BF, 0DE901: sub_1E2C9D - halves of food with the fraction */
static char *PrintFood(char *text, int halves, const char *label)
{
  return g_orion150 ? PrintFraction(text, halves, 2, label) : PrintValue(text, halves / 2, label);
}

static char *PrintTechsAndBuildings(char *text, const type_production *production, char *(*print)(char *, int, const char *))
{
  int i;

  for ( i = 203; i >= 0; --i )
    if ( production->techs[i] )
      text = print(text, production->techs[i], GetTechName(i));
  for ( i = 48; i >= 0; --i )
    if ( production->buildings[i] )
      text = print(text, production->buildings[i], GetBuildingName(i));
  return text;
}

/* what the races, techs and buildings add to the industry or research */
static char *PrintSources(char *text, const type_production *production)
{
  int i;

  for ( i = 7; i >= 0; --i )
    if ( production->races[i] )
      text += sprintf(text, "\t%+d\t%s %s\r", production->races[i], players_197F98[i].race, dword_1AA30C);
  if ( production->races[8] )
    text = PrintValue(text, production->races[8], dword_1AA300);
  return PrintTechsAndBuildings(text, production, PrintValue);
}

static char *PrintModifiers(char *text, const type_production *production, int unit)
{
  if ( production->gravity )
    text = PrintFraction(text, production->gravity, unit, dword_1AA2F8);
  if ( production->prisoners )
    text = PrintFraction(text, production->prisoners, unit, dword_1AA330);
  if ( production->blockade )
    text = PrintFraction(text, production->blockade, unit, dword_1AA338);
  if ( production->morale )
    text = PrintFraction(text, production->morale, unit, production->morale > 0 ? dword_1AA334 : dword_1AA340);
  if ( production->government )
    text = PrintFraction(text, production->government, unit, production->government > 0 ? dword_1AA2D0 : dword_1AA2E4);
  if ( production->leader )
    text = PrintFraction(text, production->leader, unit, dword_1AA328);
  return text;
}

/* the food of the colony; with text also the lines of the food window */
void CalcFood_DE664(type_colony *colony, char *text)
{
  type_production production = { 0 };
  const int building21 = colony->buildings[21] ? 2 : 0;
  const int building43 = colony->buildings[43] ? 4 : 0;
  int food = 0;
  int i;

  if ( !colony->population )
  {
    colony->totalFood = 0;
    return;
  }
  if ( IsEvent25AtColony_2341E(colony - colonies_192B18) )
  {
    colony->totalFood = 0;
    if ( text )
      strcpy(text, dword_1AA31C);
    return;
  }
  if ( colony->foodPerFarmer )
    food = CalcProduction_DE280(colony, 0, text ? &production : NULL);
  colony->totalFood = food + building21 + building43;
  if ( !text )
    return;

  text += sprintf(text, "%s%s", aT1565, byte_179F6E);
  if ( production.planet )
    text = PrintFood(text, production.planet, dword_1AA304);
  if ( production.climate )
    text = PrintFood(text, production.climate, dword_1AA33C);
  for ( i = 7; i >= 0; --i )
  {
    if ( production.races[i] > 0 )
      text += sprintf(text, "\t%+d\t%s %s\r", production.races[i] / 2, players_197F98[i].race, dword_1AA30C);
    else if ( production.races[i] < 0 )
      text += sprintf(text, "\t%s\t%s %s\r", FormatSignedFraction_DDA36(production.races[i], 2), players_197F98[i].race, dword_1AA30C);
  }
  if ( production.races[9] )
  {
    if ( g_orion150 )
      text = PrintFood(text, production.races[9], dword_1AA318);
    else
      text += sprintf(text, "\t%+d\t %s\r", production.races[9] / 2, dword_1AA318);
  }
  if ( production.races[8] )
    text = PrintFood(text, production.races[8], dword_1AA300);
  text = PrintTechsAndBuildings(text, &production, PrintFood);
  text = PrintModifiers(text, &production, 40);
  if ( building21 )
    text = PrintValue(text, building21, GetBuildingName(21));
  if ( building43 )
    text = PrintValue(text, building43, GetBuildingName(43));
  if ( colony->replicatedFood )
  {
    text = PrintValue(text, colony->replicatedFood, GetBuildingName(16));
    colony->totalFood += colony->replicatedFood;
  }
  text += sprintf(text, asc_179F93);
  PrintValue(text, (int16_t)colony->totalFood, dword_1AA290);
}


//----- (000DEB1D) --------------------------------------------------------
void ShowFood_DEB1D(int16_t colonyId)
{
  char text[3000];

  CalcFood_DE664(&colonies_192B18[colonyId], text);
  ShowTitledMessage_A5EB2(dword_1AA2CC, text);
}


//----- (000DEB4B) --------------------------------------------------------
void sub_DEB4B(uint8_t *a1)
{
  int16_t v2; // si
  uint8_t *v3; // edi
  int v4; // edx
  type_player *v5; // eax
  char v6; // al
  int16_t v7; // [esp+4h] [ebp-4h]

  v7 = (char)*a1;
  if ( IsEvent25AtColony_2341E((int)(a1 - (uint8_t*)colonies_192B18) / 361) )
  {
    a1[239] = 0;
  }
  else
  {
    memset(a1 + 260, 0, 8);
    a1[252] = 0;
    a1[255] = 0;
    v2 = 0;
    a1[254] = 0;
    v3 = a1 + 12;
    a1[253] = 0;
    while ( v2 < a1[10] )
    {
      v4 = *(_DWORD *)&v3[4 * v2] & 0xF;
      if ( (*(_WORD *)&v3[4 * v2] & 0xFu) >= 8 )
      {
        if ( (_WORD)v4 == 9 )
          a1[255] += 2;
      }
      else
      {
        v5 = &players_197F98[(int16_t)v4];
        if ( v5->traits[17] )
        {
          v6 = 1;
        }
        else if ( v5->traits[18] )
        {
          v6 = 0;
        }
        else
        {
          v6 = 2;
        }
        if ( (int16_t)v4 == v7 )
        {
          a1[252] += v6;
        }
        else if ( (*(_WORD *)&v3[4 * v2] & 0x400) != 0 )
        {
          a1[254] += v6;
        }
        else
        {
          a1[253] += v6;
        }
        a1[(int16_t)v4 + 260] += v6;
      }
      ++v2;
    }
    a1[239] = ((int16_t)(a1[253] + a1[255] + a1[252] + a1[254]) + 1) / 2;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}


//----- (000DEC95) --------------------------------------------------------
int16_t GetIndustryPerWorker_DEC95_131(const type_colony *colony, int player, type_production *production)
{
  int industry = byte_DD4B5[planets_1930D4[colony->planet].minerals];

  if ( production )
    production->planet = industry;
  industry += AddBuilding(colony, production, 4, 1);
  industry += AddBuilding(colony, production, 7, 1);
  industry += AddBuilding(colony, production, 36, 2);
  industry += AddBuilding(colony, production, 12, 3);
  if ( players_197F98[player].techs[108] == 3 )
  {
    ++industry;
    if ( production )
      production->techs[108] = 1;
  }
  return industry;
}


//----- (000DED47) --------------------------------------------------------
/* industry of a worker of the race (8 = androids) */
int16_t GetRaceIndustry_DED47(const type_colony *colony, int player, int race, type_production *production)
{
  static type_output_cache cache;
  int industry = colony->owner != player || production ? GetIndustryPerWorker_DEC95(colony, player, production) : colony->industryPerWorker;
  int8_t *cached = GetCachedOutput(&cache, colony, player, race, production);
  int bonus = 0;

  if ( !g_orion150 && *cached != 99 )   /* 1.50 DEDC3: nop */
    return *cached;
  if ( race < 8 )
    bonus = (int8_t)players_197F98[race].traits[3];
  else if ( race == 8 )
    bonus = 3;
  if ( production )
    production->races[race] = bonus;
  industry += bonus;
  *cached = industry;
  return industry;
}


//----- (000DEE1B) --------------------------------------------------------
/* the pollution the industry makes, paid with industry */
static int CalcPollution(const type_colony *colony, int waste)
{
  const type_player *owner = &players_197F98[colony->owner];
  const int leader = GetColonyLeader_DD9F2(colony);
  int absorbed = byte_DD4E1[planets_1930D4[colony->planet].size];
  int tolerant = 0;
  int pollution;
  int c;

  if ( g_orion150 )   /* 1.50 0DEFD0: sub_1E116C - byte 23D106, words 23D104 / 23D102 */
  {
    if ( owner->techs[113] == 3 )
      absorbed *= *Hook150_Eseg(0x23D106);
    if ( colony->buildings[32] )
      waste = (waste * *(uint16_t *)Hook150_Eseg(0x23D104) + 99) / 100;
    if ( colony->buildings[5] )
      waste = (waste * *(uint16_t *)Hook150_Eseg(0x23D102) + 99) / 100;
  }
  else
  {
    if ( owner->techs[113] == 3 )
      absorbed *= 2;
    if ( colony->buildings[32] )
      waste = (waste + 1) / 2;
    if ( colony->buildings[5] )
      waste = (waste + 3) / 4;
  }
  if ( leader != -1 )
  {
    int percent = 0;

    if ( (leaders_1930DC[leader].specialSkills & 2) != 0 )
      percent = 15 * (GetLeaderLevelForPlayer_94951(leader) + 1);
    else if ( (leaders_1930DC[leader].specialSkills & 1) != 0 )
      percent = 10 * (GetLeaderLevelForPlayer_94951(leader) + 1);
    waste -= waste * percent / 100;
  }
  pollution = (waste - absorbed + 1) / 2;
  if ( pollution <= 0 )
    return 0;
  for ( c = colony->population - 1; c >= 0; --c )
  {
    int race = colony->colonists[c] & 0xF;

    if ( race == 8 || race < 8 && players_197F98[race].traits[23] )
      ++tolerant;
  }
  if ( tolerant )
    pollution = ((colony->population - tolerant) * pollution + colony->population / 2) / colony->population;
  return pollution;
}

/* the industry of the colony; with text also the lines of the industry window */
void CalcIndustry_DEE1B(type_colony *colony, char *text)
{
  type_production production = { 0 };
  int industry;
  int minerals = 0;
  int recycled = 0;
  int building7;
  int building36;
  int building12;
  int total;

  colony->recycledIndustry = 0;
  if ( !colony->population )
  {
    colony->netIndustry = 0;
    return;
  }
  if ( IsEvent25AtColony_2341E(colony - colonies_192B18) )
  {
    colony->netIndustry = 0;
    if ( g_orion150 )   /* 1.50 0DEE63: sub_1E5063 */
    {
      colony->pollution = 0;
      colony->foodImported = 0;
    }
    if ( text )
      strcpy(text, dword_1AA31C);
    return;
  }
  industry = CalcProduction_DE280(colony, 1, text ? &production : NULL);
  building7 = colony->buildings[7] ? 5 : 0;
  building36 = colony->buildings[36] ? 10 : 0;
  building12 = colony->buildings[12] ? 15 : 0;
  if ( colony->buildings[34] )
    minerals = byte_DD4DC[planets_1930D4[colony->planet].minerals];
  if ( colony->buildings[33] )
  {
    recycled = colony->population;
    if ( g_orion150 )   /* 1.50 0DEF22: sub_1E2DB4 */
      recycled *= *Hook150_Eseg(0x23CDCB);
    colony->recycledIndustry = recycled;
  }
  if ( players_197F98[colony->owner].objective != 100 )
    colony->recycledIndustry += (colony->population * difficulty_199CB0 + 4) / 8;
  total = industry + minerals + recycled + building7 + building36 + building12;
  colony->pollution = colony->buildings[13] ? 0 : CalcPollution(colony, industry + minerals);
  total -= colony->pollution;
  colony->netIndustry = total;
  if ( !text )
    return;

  text += sprintf(text, "%s%s", aT1565, byte_179F6E);
  if ( production.planet )
    text = PrintValue(text, production.planet, dword_1AA2EC);
  text = PrintSources(text, &production);
  text = PrintModifiers(text, &production, 20);
  if ( recycled )
    text = PrintValue(text, recycled, GetBuildingName(33));
  if ( building7 )
    text = PrintValue(text, building7, GetBuildingName(7));
  if ( building36 )
    text = PrintValue(text, building36, GetBuildingName(36));
  if ( building12 )
    text = PrintValue(text, building12, GetBuildingName(12));
  if ( minerals )
    text += sprintf(text, "\t%+d\t%s %s\r", minerals, GetBuildingName(34), dword_1AA294);
  if ( colony->pollution )
    text = PrintFraction(text, -20 * colony->pollution, 20, dword_1AA2A8);
  if ( colony->replicatedFood )
  {
    char label[100];
    int used = (g_orion150 ? *Hook150_Eseg(0x23CD1F) : 2) * colony->replicatedFood;   /* 1.50 0DF47D, 0DF496: sub_1E48B4 */

    sprintf(label, dword_1AA2BC, colony->replicatedFood);
    text += sprintf(text, "\t%d\t%s\r", -used, label);
    colony->netIndustry -= used;
  }
  if ( colony->taxRevenue )
  {
    text += sprintf(text, "\t-%d\t%s\r", (int16_t)colony->taxRevenue, dword_1AA2C0);
    colony->netIndustry -= colony->taxRevenue;
  }
  text += sprintf(text, asc_179F93);
  PrintValue(text, (int16_t)colony->netIndustry, dword_1AA2E8);
}


//----- (000DF518) --------------------------------------------------------
void ShowIndustry_DF518(int16_t colonyId)
{
  char text[3000];

  CalcIndustry_DEE1B(&colonies_192B18[colonyId], text);
  ShowTitledMessage_A5EB2(dword_1AA2C8, text);
}


//----- (000DF546) --------------------------------------------------------
/* the industry the colonists eat: androids 1, cybernetic races a half */
void CalcIndustryConsumption_DF546(type_colony *colony)
{
  int c;

  if ( IsEvent25AtColony_2341E(colony - colonies_192B18) )
  {
    colony->industryConsumption = 0;
    return;
  }
  memset(colony->indConsRaces, 0, sizeof(colony->indConsRaces));
  colony->indConsCitizens = 0;
  colony->indConsAndroids = 0;
  colony->indConsPrisoners = 0;
  colony->indConsAliens = 0;
  for ( c = 0; c < colony->population; ++c )
  {
    int race = colony->colonists[c] & 0xF;

    if ( race == 8 )
      colony->indConsAndroids += 2;
    else if ( race < 8 && players_197F98[race].traits[17] )
    {
      if ( race == colony->owner )
        ++colony->indConsCitizens;
      else if ( (colony->colonists[c] & 0x400) != 0 )
        ++colony->indConsPrisoners;
      else
        ++colony->indConsAliens;
      ++colony->indConsRaces[race];
    }
  }
  colony->industryConsumption = (colony->indConsPrisoners + colony->indConsAndroids + colony->indConsCitizens + colony->indConsAliens + 1) / 2;
}


//----- (000DF66F) --------------------------------------------------------
/* Building 16 makes the missing food from the industry left over: first for the citizens, then the aliens, the
   prisoners and the natives. Counted in halves. */
void ReplicateFood_DF66F(type_colony *colony)
{
  const int citizens = colony->indConsCitizens;
  const int aliens = citizens + colony->indConsAndroids + colony->indConsAliens;
  const int prisoners = aliens + colony->indConsPrisoners;
  const int reserved[4] = { citizens, aliens, prisoners, prisoners };
  int16_t industry = 2 * colony->netIndustry;
  int16_t food = 2 * colony->totalFood;
  int wanted = 0;
  int made = 0;
  int i;

  colony->replicatedFood = 0;
  if ( !colony->buildings[16] )
    return;
  for ( i = 0; i < 4; ++i )
  {
    int spare = (industry - reserved[i]) / 2;
    int missing;

    wanted += i == 0 ? colony->foodConsCitizens : i == 1 ? colony->foodConsAliens : i == 2 ? colony->foodConsPrisoners : colony->foodConsNatives;
    if ( spare <= 0 )
      break;
    missing = (wanted - food + 1) / 2;
    if ( missing > 0 )
    {
      int n = (2 * missing < spare ? 2 * missing : spare) / 2;

      made += n;
      food += 2 * n;
      industry -= n;
    }
  }
  if ( g_orion150 )   /* 1.50 0DF89D: sub_1E487C - the industry for one food, 0 = free */
  {
    const int cost = *Hook150_Eseg(0x23CD1F);

    if ( cost && made > (int16_t)colony->netIndustry / cost )
      made = (int16_t)colony->netIndustry / cost;
    colony->replicatedFood = made;
    colony->netIndustry -= made * cost;
  }
  else
  {
    colony->replicatedFood = made;
    colony->netIndustry -= 2 * made;
  }
  colony->totalFood += made;
}


//----- (000DF8C1) --------------------------------------------------------
int IsColonyBlockaded_DF8C1(type_colony *a1)
{
  return ((int)stars_19306C[planets_1930D4[a1->planet].star].blockaded >> (uint8_t)a1->owner)
       & 1;
}


//----- (000DF8F0) --------------------------------------------------------
void sub_DF8F0( int a1, char *a2, int a3)
{
  int v3 = 0; // eax
  _WORD *v4; // ebx
  int v5; // esi
  int v6; // edi
  type_colony *v7; // ecx
  int v8; // edx
  int v9; // eax
  int v10; // edx
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int16_t i; // cx
  type_colony *v15; // eax
  int16_t v16; // di
  int16_t v17; // cx
  int16_t v18; // cx
  type_colony *v19; // eax
  int16_t v20; // cx
  type_colony *v21; // eax
  int16_t v22; // cx
  type_colony *v23; // eax
  int16_t v24; // ax
  int16_t v25; // ax
  char v26; // dl
  int16_t j; // bx
  int v28; // esi
  int v29; // ecx
  _WORD v32[250]; // [esp+8h] [ebp-22Ch]
  int v33; // [esp+1FCh] [ebp-38h]
  int v34; // [esp+200h] [ebp-34h]
  int v35; // [esp+204h] [ebp-30h]
  int v36; // [esp+208h] [ebp-2Ch]
  int v37; // [esp+20Ch] [ebp-28h]
  int v38; // [esp+210h] [ebp-24h]
  int v39; // [esp+214h] [ebp-20h]
  int v40; // [esp+218h] [ebp-1Ch]
  int v41; // [esp+21Ch] [ebp-18h]
  int v42; // [esp+220h] [ebp-14h]
  int v43; // [esp+224h] [ebp-10h]
  int v44; // [esp+228h] [ebp-Ch]
  int v45; // [esp+22Ch] [ebp-8h]
  int v46; // [esp+230h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  HIWORD(v3) = HIWORD(players_197F98);
  v4 = (_WORD *)&players_197F98[a1];
  LOWORD(a3) = 5 * (uint16_t)players_197F98[a1].settlersFreighted;
  v37 = 0;
  v39 = 0;
  LOWORD(v3) = players_197F98[a1].totalFreighters;
  v5 = 0;
  v46 = 0;
  v6 = v3 - a3;
  while ( (int16_t)v46 < numColonies_199996 )
  {
    v7 = &colonies_192B18[(int16_t)v46];
    if ( v7->owner == a1 && !v7->isOutpost )
    {
      v36 = 361;
      v8 = 361 * (int16_t)v46 % 361;
      v9 = IsEvent25AtColony_2341E(361 * (int16_t)v46 / 361);
      if ( !(_WORD)v9 )
      {
        LOWORD(v9) = (uint8_t)(int8_t)v7->foodConsumption;
        LOWORD(v8) = v7->totalFood;
        v10 = v8 - v9;
        v44 = v10;
        if ( (v10 & 0x8000u) == 0 )
        {
          v12 = 17 * v7->planet;
          v7->foodImported = v10;
          v13 = (uint8_t*)planets_1930D4 + v12;
          v7->foodImported = -(uint16_t)v7->foodImported;
          if ( (((int)stars_19306C[*(uint8_t *)(v13 + 2)].blockaded >> v7->owner) & 1) == 0 )
            v5 += v44;
        }
        else
        {
          v11 = (uint8_t*)planets_1930D4 + 17 * v7->planet;
          v7->foodImported = 0;
          if ( (((int)stars_19306C[*(uint8_t *)(v11 + 2)].blockaded >> v7->owner) & 1) == 0 )
          {
            v32[(int16_t)v37++] = v46;
            v39 -= v44;
          }
        }
      }
    }
    ++v46;
  }
  players_197F98[a1].surplusFood = v5 - v39;
  if ( (int16_t)v5 < (int16_t)v39 || (int16_t)v6 < (int16_t)v39 )
  {
    v40 = v6;
    v17 = 0;
    v41 = v5;
    v43 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v43 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0
        || (v33 = (int16_t)v32[v17],
            v35 = colonies_192B18[v33].foodImported,
            v34 = (int16_t)colonies_192B18[v33].totalFood,
            v35 = 2 * (v34 + v35),
            v34 = colonies_192B18[v33].foodConsCitizens,
            v35 >= v34) )
      {
        ++v43;
      }
      else
      {
        v43 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++colonies_192B18[v33].foodImported;
      }
      if ( ++v17 == (int16_t)v37 )
        v17 = 0;
    }
    v18 = 0;
    v42 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v42 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0
        || (v19 = &colonies_192B18[(int16_t)v32[v18]],
            v35 = v19->foodImported,
            v34 = (int16_t)v19->totalFood,
            v35 = 2 * (v34 + v35),
            v36 = v19->foodConsCitizens,
            v34 = v19->foodConsAliens,
            v34 += v36,
            v35 >= v34) )
      {
        ++v42;
      }
      else
      {
        v42 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++v19->foodImported;
      }
      if ( ++v18 == (int16_t)v37 )
        v18 = 0;
    }
    v20 = 0;
    v38 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v38 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0 )
        goto LABEL_42;
      v21 = &colonies_192B18[(int16_t)v32[v20]];
      v34 = v21->foodConsCitizens;
      v35 = v21->foodConsAliens;
      v35 += v34;
      v34 = v21->foodConsPrisoners;
      v35 += v34;
      v34 = v21->foodImported;
      v36 = (int16_t)v21->totalFood;
      if ( 2 * (v36 + v34) >= v35 )
      {
LABEL_42:
        ++v38;
      }
      else
      {
        v38 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++v21->foodImported;
      }
      if ( ++v20 == (int16_t)v37 )
        v20 = 0;
    }
    v22 = 0;
    v45 = 0;
    while ( (int16_t)v6 > 0 && (int16_t)v45 < (int16_t)v37 )
    {
      if ( (int16_t)v5 <= 0
        || (v23 = &colonies_192B18[(int16_t)v32[v22]],
            v36 = v23->foodImported,
            v35 = (int16_t)v23->totalFood,
            v35 += v36,
            v36 = v23->foodConsumption,
            v35 >= v36) )
      {
        ++v45;
      }
      else
      {
        v45 = 0;
        LOWORD(v5) = v5 - 1;
        LOWORD(v6) = v6 - 1;
        ++v23->foodImported;
      }
      if ( ++v22 == (int16_t)v37 )
        v22 = 0;
    }
    v24 = v41 - v5;
    v4[31] = v41 - v5;
    if ( (_WORD)v6 )
    {
      v4[28] = v40 - v24;
    }
    else
    {
      if ( (int16_t)v39 >= (int16_t)v41 )
        v25 = v41;
      else
        v25 = v39;
      v4[28] = v25 - v4[31];
      v4[28] = -v4[28];
    }
  }
  else
  {
    for ( i = 0; i < (int16_t)v37; ++i )
    {
      v15 = &colonies_192B18[(int16_t)v32[i]];
      v15->foodImported = v15->foodConsumption - v15->totalFood;
    }
    v16 = v6 - v39;
    v4[31] = v39;
    v4[28] = v16;
  }
  if ( a2 )
  {
    v26 = 0;
    for ( j = 0; j < (int16_t)v37; ++j )
    {
      v28 = 361 * (int16_t)v32[j];
      v29 = v28 + (uint8_t*)colonies_192B18;
      sub_E1839((type_colony *)(uintptr_t)((char *)(v28 + (uint8_t*)colonies_192B18)));
      UpdateColonyMainOutput_E1E1F((type_colony *)(uintptr_t)(v29));
      if ( (char *)(v28 + (uint8_t*)colonies_192B18) == a2 )
        v26 = 1;
    }
    if ( !v26 )
    {
      sub_E1839((type_colony *)a2);
      UpdateColonyMainOutput_E1E1F((type_colony *)(uintptr_t)((int)a2));
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}


//----- (000DFDC6) --------------------------------------------------------
int16_t GetResearchPerScientist_DFDC6_131(const type_colony *colony, int player, type_production *production)
{
  int research = 3;
  int special;

  if ( production )
    production->planet = 3;
  research += AddBuilding(colony, production, 4, 1);
  research += AddBuilding(colony, production, 30, 2);
  research += AddBuilding(colony, production, 19, 3);
  research += AddBuilding(colony, production, 35, 1);
  switch ( planets_1930D4[colony->planet].special )
  {
    case 10:
      special = 2;
      break;
    case 11:
      special = 5;
      break;
    default:
      return research;
  }
  if ( production )
    production->special += special;
  return research + special;
}


//----- (000DFE77) --------------------------------------------------------
/* research of a scientist of the race (8 = androids) */
int16_t GetRaceResearch_DFE77(const type_colony *colony, int player, int race, type_production *production)
{
  static type_output_cache cache;
  int research = colony->owner != player || production ? GetResearchPerScientist_DFDC6(colony, player, production) : colony->researchPerScientist;
  int8_t *cached = GetCachedOutput(&cache, colony, player, race, production);
  int bonus = 0;
  int ownTech = 0;

  if ( !g_orion150 && *cached != 99 )   /* 1.50 DFEF3: nop */
    return *cached;
  if ( race < 8 )
  {
    bonus = (int8_t)players_197F98[race].traits[4];
    if ( race == colony->owner && players_197F98[race].techs[84] == 3 )
      ownTech = 1;
  }
  else if ( race == 8 )
    bonus = 3;
  if ( production )
  {
    production->races[race] = bonus;
    production->ownTech = ownTech;
  }
  research += bonus + ownTech;
  *cached = research;
  return research;
}


//----- (000DFF74) --------------------------------------------------------
/* the research of the colony; with text also the lines of the research window */
void CalcResearch_DFF74(type_colony *colony, char *text)
{
  type_production production = { 0 };
  int building35;
  int building30;
  int building19;
  int building6;

  if ( !colony->population )
  {
    colony->totalResearch = 0;
    return;
  }
  if ( IsEvent25AtColony_2341E(colony - colonies_192B18) )
  {
    colony->totalResearch = 0;
    if ( text )
      strcpy(text, dword_1AA31C);
    return;
  }
  building35 = colony->buildings[35] ? 5 : 0;
  building30 = colony->buildings[30] ? 10 : 0;
  building19 = colony->buildings[19] ? 15 : 0;
  building6 = colony->buildings[6] ? 30 : 0;
  colony->totalResearch = CalcProduction_DE280(colony, 2, text ? &production : NULL) + building35 + building30 + building19 + building6;
  if ( !text )
    return;

  text += sprintf(text, "%s%s", aT1565, byte_179F6E);
  if ( production.planet )
    text = PrintValue(text, production.planet, dword_1AA2D4);
  if ( production.special )
    text = PrintValue(text, production.special, dword_1AA2B0);
  if ( production.ownTech )
    text = PrintValue(text, production.ownTech, dword_1AA2B8);
  text = PrintSources(text, &production);
  text = PrintModifiers(text, &production, 20);
  if ( building35 )
    text = PrintValue(text, building35, GetBuildingName(35));
  if ( building30 )
    text = PrintValue(text, building30, GetBuildingName(30));
  if ( building19 )
    text = PrintValue(text, building19, GetBuildingName(19));
  if ( building6 )
    text = PrintValue(text, building6, GetBuildingName(6));
  text += sprintf(text, asc_179F93);
  PrintValue(text, (int16_t)colony->totalResearch, dword_1AA2A4);
}


//----- (000E03C3) --------------------------------------------------------
void ShowResearch_E03C3(int16_t colonyId)
{
  char text[3000];

  CalcResearch_DFF74(&colonies_192B18[colonyId], text);
  ShowTitledMessage_A5EB2(dword_1AA298, text);
}


//----- (000E03F1) --------------------------------------------------------
void sub_E03F1(char *a1, char *a2)
{
  int v3; // ecx
  type_player *v4; // ebx
  unsigned int v5; // eax
  int v6; // eax
  uint8_t v7; // al
  uint16_t v8; // ax
  int v9; // ebx
  uint8_t v10; // al
  int v11; // eax
  type_leader *v12; // eax
  int v13; // eax
  int v14; // ebx
  char *v15; // edi
  char *v16; // edi
  int v17; // [esp+0h] [ebp-40h]
  int v18; // [esp+4h] [ebp-3Ch]
  int v19; // [esp+8h] [ebp-38h]
  int v20; // [esp+10h] [ebp-30h]
  int v21; // [esp+14h] [ebp-2Ch]
  int v22; // [esp+18h] [ebp-28h]
  char *v23; // [esp+1Ch] [ebp-24h]
  int v24; // [esp+20h] [ebp-20h]
  int v25; // [esp+24h] [ebp-1Ch]
  int v26; // [esp+28h] [ebp-18h]
  int v27; // [esp+2Ch] [ebp-14h]
  int v28; // [esp+30h] [ebp-10h]
  int v29; // [esp+34h] [ebp-Ch]
  int v30; // [esp+38h] [ebp-8h]
  int v31; // [esp+3Ch] [ebp-4h]

  if ( !a1[10] )
  {
    *(_WORD *)(a1 + 237) = 0;
    return;
  }
  if ( IsEvent25AtColony_2341E((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
  {
    *(_WORD *)(a1 + 237) = 0;
    if ( a2 )
      strcpy(a2, dword_1AA31C);
    return;
  }
  v3 = 0;
  v4 = &players_197F98[*a1];
  v30 = 0;
  v25 = GetColonyLeader_DD9F2((type_colony *)a1);
  v27 = 0;
  v24 = 0;
  v26 = 0;
  v20 = 2 * (int8_t)v4->traits[5] + 4;
  v29 = 0;
  v28 = 0;
  v22 = 0;
  v21 = 0;
  v23 = &a1[4 * (uint8_t)a1[10] + 12];
  while ( a1 + 12 < v23 )
  {
    v23 -= 4;
    v5 = *(_DWORD *)v23 & 0xF;
    if ( v5 < 8 )
    {
      if ( players_197F98[v5].traits[23] )
        ++v21;
      else
        ++v22;
    }
  }
  v18 = v21 + v22;
  if ( players_197F98[*a1].objective != 100 )
    v20 += (uint8_t)byte_DD4E6[(uint8_t)difficulty_199CB0];
  v17 = (v20 * v18 + 2) / 4;
  if ( v18 > 0 && (int8_t)players_197F98[(v4 - players_197F98)].traits[0] / 2 != 3 )
  {
    v6 = v17 * a1[7];
    if ( v6 < 0 )
      v3 = (10 - v6) / -20;
    else
      v3 = (v6 + 10) / 20;
  }
  v7 = planets_1930D4[*((int16_t *)a1 + 1)].special;
  if ( v7 < 4u )
    goto LABEL_25;
  if ( v7 <= 4u )
  {
    v31 = 5;
    goto LABEL_26;
  }
  if ( v7 == 5 )
    v31 = 10;
  else
LABEL_25:
    v31 = 0;
LABEL_26:
  v8 = *(_WORD *)(a1 + 277);
  if ( v8 >= 0xFFDBu && (v8 <= 0xFFDBu || v8 >= 0xFFFEu) )
  {
    v19 = *(int16_t *)(a1 + 233);
    if ( v19 - (uint8_t)a1[240] > 0 )
    {
      if ( g_orion150 )   /* 1.50 0E0601, E0606: sub_1E2090 - words 23CE02 / 23CE00 in % */
        v30 = ((v19 - (uint8_t)a1[240])
               * *(uint16_t *)Hook150_Eseg(v4->traits[24] ? 0x23CE02 : 0x23CE00) + 99) / 100;
      else if ( v4->traits[24] )
        v30 = v19 - (uint8_t)a1[240];
      else
        v30 = (v19 - (uint8_t)a1[240] + 1) / 2;
    }
  }
  v9 = v31 + v17;
  if ( g_orion150 )   /* 1.50 0E0634, E0639: sub_1E2BFA - words 23CDE8 / 23CDE6 / 23CDE4 in % */
  {
    if ( players_197F98[*a1].techs[75] == 3 )
      v27 = v9 * *(uint16_t *)Hook150_Eseg(0x23CDE8) / 100;
    if ( a1[339] )
      v24 = v9 * *(uint16_t *)Hook150_Eseg(0x23CDE6) / 100;
    if ( a1[349] )
      v26 = v9 * *(uint16_t *)Hook150_Eseg(0x23CDE4) / 100;
  }
  else
  {
  if ( players_197F98[*a1].techs[75] == 3 )
    v27 = v9 / 2;
  if ( a1[339] )
    v24 = v31 + v17;
  if ( a1[349] )
    v26 = v9 / 2;
  }
  v10 = players_197F98[*a1].traits[0];
  if ( v10 >= 4u )
  {
    if ( v10 <= 4u )
    {
      v11 = g_orion150 ? v9 * (5 * *(int8_t *)Hook150_Eseg(0x23D0E4)) / 100 : v9 / 2;   /* 1.50 0E0689: sub_1E1741 */
    }
    else
    {
      if ( v10 != 5 )
        goto LABEL_46;
      v11 = g_orion150 ? v9 * (5 * *(int8_t *)Hook150_Eseg(0x23D0E5)) / 100   /* 1.50 0E0692: sub_1E175B */
                       : 3 * v9 / 4;
    }
    v29 = v11;
  }
LABEL_46:
  if ( v25 == -1 )
    goto LABEL_52;
  v12 = &leaders_1930DC[v25];
  if ( (*(_BYTE *)((uint8_t*)v12 + 42) & 0x20) != 0 )
  {
    v13 = 3 * ((int16_t)GetLeaderLevelForPlayer_94951(v25) + 1) * v9 + 10;
    v14 = 20;
  }
  else
  {
    if ( (*(_BYTE *)((uint8_t*)v12 + 42) & 0x10) == 0 )
      goto LABEL_52;
    v13 = v9 * ((int16_t)GetLeaderLevelForPlayer_94951(v25) + 1) + 5;
    v14 = 10;
  }
  v28 = v13 / v14;
LABEL_52:
  *(_WORD *)(a1 + 237) = *(_WORD *)(a1 + 295) + v29 + v26 + v24 + v27 + v30 + v31 + v3 + v17 + v28;
  if ( a2 )
  {
    v15 = &a2[sprintf(a2, "%s", aT1565)];
    v16 = &v15[sprintf(v15, "%s", byte_179F6E)];
    if ( v17 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v17, dword_1AA2AC);
    if ( v3 > 0 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v3, dword_1AA334);
    if ( v3 < 0 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v3, dword_1AA340);
    if ( v31 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v31, dword_1AA2D8);
    if ( v28 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v28, dword_1AA328);
    if ( v27 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v27, (char *)off_17EC93);
    if ( v24 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v24, (char *)off_17ED64);
    if ( v26 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v26, (char *)off_17EE22);
    if ( v29 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v29, dword_1AA2D0);
    if ( v30 )
      v16 += sprintf(v16, "\t%+d\t%s\r", v30, dword_1AA29C);
    if ( *(_WORD *)(a1 + 295) )
      v16 += sprintf(v16, "\t%+d\t%s\r", *(int16_t *)(a1 + 295), dword_1AA2C0);
    v16 += sprintf(v16, asc_179F93);
    sprintf(v16, "\t%+d\t%s\r", *(int16_t *)(a1 + 237), dword_1AA2DC);   /* wave 184: E08C3 jmp DEB08 (aDS_6) */
    return;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDEB17 je epilog funkce */
}


//----- (000E08C8) --------------------------------------------------------
void sub_E08C8( int a1)
{
  char v1[3000]; // [esp+0h] [ebp-BB8h] BYREF

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  sub_E03F1((char *)(361 * a1 + (uint8_t*)colonies_192B18), v1);
  ShowTitledMessage_A5EB2(dword_1AA2A0, (int)(intptr_t)v1);   /* wave 184: E08F1 jmp DDF24 */
}


//----- (000E08F6) --------------------------------------------------------
int sub_E08F6(char *a1)
{
  int result; // eax

  result = *(int16_t *)(a1 + 233) - (uint8_t)a1[240];
  if ( result > 0 )
  {
    result = result * players_197F98[*a1].taxRate / 100;
    *(_WORD *)(a1 + 295) = result;
    *(_WORD *)(a1 + 233) -= result;
  }
  else
  {
    *(_WORD *)(a1 + 295) = 0;
  }
  return result;
}


//----- (000E094F) --------------------------------------------------------
void sub_E094F(int a1)
{
  int v2; // esi
  int16_t i; // dx

  if ( *(_BYTE *)(a1 + 10) )
  {
    if ( IsEvent25AtColony_2341E(((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361) )
    {
      *(_BYTE *)(a1 + 242) = 0;
    }
    else
    {
      v2 = 0;
      for ( i = 0; i < 49; ++i )
      {
        if ( *(_BYTE *)(i + a1 + 310) )
          v2 += buildingTypes_17EB3D[i].unknown12;
      }
      if ( g_orion150 )   /* 1.50 E09C2, E09CE, 0E09F1: sub_1E48C6 - +114h * byte 23CD1E after the bonus */
        *(_BYTE *)(a1 + 242) = ((*((uint8_t *)&word_DD4BA + *(uint8_t *)(a1 + 226)) + 100) * (100 * v2) + 5000) / 10000
                             + *(uint8_t *)(a1 + 276) * *Hook150_Eseg(0x23CD1E);
      else
      *(_BYTE *)(a1 + 242) = ((*((uint8_t *)&word_DD4BA + *(uint8_t *)(a1 + 226)) + 100)
                            * (100 * *(uint8_t *)(a1 + 276) + 100 * v2)
                            + 5000)
                           / 10000;
    }
  }
  else
  {
    *(_BYTE *)(a1 + 242) = 0;
  }
  *(_WORD *)(a1 + 249) = *(uint8_t *)(a1 + 242) - *(_WORD *)(a1 + 237);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xE1F97 je epilog funkce */
}


//----- (000E0A14) --------------------------------------------------------
int sub_E0A14(int a1)
{
  return 2 * (a1 + 1);
}


