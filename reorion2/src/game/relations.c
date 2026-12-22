#include <stdarg.h>
#include "orion_common.h"

/* relations and treaties (0x4D141 - 0x54D4D) */

//----- (0004D141) --------------------------------------------------------
void sub_4D141()
{
  int16_t i; // bx
  int16_t j; // cx

  if ( word_199182 < 1 )
    word_199182 = 1;
  for ( i = 0; i < 5; ++i )
  {
    for ( j = 0; j < word_19917A[i]; ++j )
    {
      sub_4D10E(numCombatUnits_1998C0, i);
      ++numCombatUnits_1998C0;
    }
  }
  sub_4D18E();
}


//----- (0004D18E) --------------------------------------------------------
/* weapons of one kind for the given space, at most 99 in a slot; returns the next free slot */
static int AddGuardianWeapons(type_combat_unit *unit, int slot, int weapon, int mods, int space, int maxCount)
{
  int count = space / CalcWeaponDamage_6EE8E(combatDefender_19988E, weapon, 1, 1, 0, mods);
  int inSlot;

  if ( count > maxCount )
    count = maxCount;
  do
  {
    type_combat_weapon *w = &unit->weapons[slot++];

    inSlot = count > 99 ? 99 : count;
    w->unknown0 = weapon;
    w->unknown2 = inSlot;
    w->unknown3 = 15;
    w->unknown4 = mods;
    w->unknown6 = -1;
    w->unknown8 = 1;
    w->unknown9 = inSlot;
    count -= inSlot;
  }
  while ( count > 0 );
  return slot;
}

/* the Guardian of Orion */
void sub_4D18E()
{
  static const uint8_t specials[8] = { 5, 7, 24, 26, 14, 27, 29, 32 };
  const type_ship_size *size = &shipSizes_18001E[8];
  type_combat_unit *unit = &combatUnits_192864[numCombatUnits_1998C0];
  int strength;
  int space;
  int slot;
  int i;

  strcpy(unit->name, (char *)off_18015A);
  unit->unknown50 = 5;
  unit->unknown51 = 6;
  strength = armorTypes_17F638[unit->unknown51].strength;
  unit->unknown170 = 3 * (size->unknown8 + size->unknown8 * strength / 100);
  unit->unknown194 = 3 * (size->unknown6 + size->unknown6 * strength / 100);
  if ( g_orion150 )   /* 1.50 4D24A: word 23CD52 / 2 */
    space = *(uint16_t *)Hook150_Eseg(0x23CD52) / 2;
  else
    space = 5 * size->unknown2 / 4 / 2;
  unit->unknown37 = g_orion150 ? 8 : 4;   /* 1.50 4D256 */
  unit->unknown196 = 5;
  unit->unknown30 = -1;
  unit->unknown49 = 0;
  unit->unknown38 = 0;
  unit->unknown36 = 0;
  unit->unknown32 = combatDefender_19988E;
  unit->unknown312 = combatDefender_19988E;
  for ( i = 0; i < 5; ++i )
  {
    unit->unknown76[i] = 0;
    unit->unknown178[i] = 0;
  }
  for ( i = 0; i < 8; ++i )
    SetBit_127712(unit->unknown76, specials[i]);

  memset(unit->weapons, 0, sizeof(unit->weapons));
  slot = AddGuardianWeapons(unit, 0, 11, 2, space / 2, 99);
  slot = AddGuardianWeapons(unit, slot, 4, 0, space / 4, 198);
  slot = AddGuardianWeapons(unit, slot, 4, 4, space / 4, 198);
  AddGuardianWeapons(unit, slot, 4, 2, space / 2, 99);

  for ( i = 0; i < 8; ++i )
    unit->unknown184[i] = 1;
  unit->unknown172 = 3;
  unit->unknown173 = 66;
  unit->unknown59 = 0;
  unit->unknown192 = 0;
  unit->unknown75 = 0;
  unit->unknown175 = size->unknown4;
  CalcDesignCombatStats_36470((int)(intptr_t)unit);
  unit->unknown39 = 0;
  if ( g_orion150 )   /* 1.50 4D739: sub_1E145B */
    unit->unknown37 = *Hook150_Eseg(0x23F09F) ? 5 : 4;
  for ( i = 0; i < 4; ++i )
    unit->unknown41[i] = unit->unknown39;
  ++numCombatUnits_1998C0;
}


//----- (0004D78E) --------------------------------------------------------
int sub_4D78E( int a1)
{
  int16_t i; // di
  type_player *v2; // ebx
  char v3; // dl
  int v4; // edx
  int v5; // eax
  type_player *v6; // edx
  int result; // eax
  int16_t v8; // dx
  type_player *v9; // ecx
  int16_t v10; // [esp+14h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v10 = 0;
    while ( v10 < numPlayers_199998 )
    {
      v2 = &players_197F98[i];
      v3 = byte_180ED4[28 * v2->picture + 2 * players_197F98[v10].picture];
      v2->foreignPolicies[v10] = 0;
      v2->tradeTreaties[v10] = 0;
      v2->researchTreaties[v10] = 0;
      v2->playerRelations[v10] = v3;
      v2->baseRelations[v10] = v3;
      v4 = v10;
      *(_BYTE *)((uint8_t*)v2 + v10 + 1551) = 0;
      v2->eventSizes[v10] = 0;
      v2->events[v10] = 0;
      v2->eventItems[v10] = 0;
      v2->eventPlaces[v10] = 0;
      v2->unknown1679[v10] = 0;
      v2->unknown1695[v10] = 0;
      v2->unknown1711[v10] = 0;
      v2->unknown1727[v10] = 0;
      *(_BYTE *)((uint8_t*)v2 + v10 + 1551) = 0;
      v2->unknown1743[v10] = 0;
      v2->unknown1751[v10] = 0;
      v2->unknown1823[v10] = 0;
      v2->unknown2030[v10] = 0;
      v2->unknown2038[v10] = -1;
      v2->unknown2191[v10] = 0;
      v2->unknown1996[v10] = 0;
      v2->unknown2012[v10] = 0;
      v2->unknown2020[v10] = -1;
      v2->unknown1839[v10] = 0;
      v2->tributes[v10] = 0;
      v2->unknown1775[v10] = 0;
      v2->unknown1791[v10] = 0;
      v2->unknown1807[v10] = 0;
      v2->unknown1815[v10] = 0;
      v2->unknown1831[v10] = 0;
      v2->unknown1871[v10] = 0;
      v2->unknown1623[v10] = 0;
      v2->unknown1879[v10] = 0;
      v2->unknown1887[v10] = 0;
      v2->unknown1895[v10] = 0;
      v2->unknown1903[v10] = 0;
      v2->unknown1911[v10] = 0;
      v2->unknown1927[v10] = 0;
      *(_WORD *)(((int)(intptr_t)v2) + 2 * v10++ + 2103) = -1;
      v2->unknown2199[v4] = -1;
      v2->unknown2070[0] = 0;
      sub_27507(i, v4);
    }
    v5 = i;
    v6 = players_197F98;
    players_197F98[v5].unknown3680[17] = -1;
    v6[v5].unknown1993[2] = -1;
    v6[v5].unknown1991 = -1;
    v6[v5].unknown1993[0] = 0;
    *(_WORD *)((uint8_t*)v6 + 3753 * v5 + 3699) = 0;
  }
  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    if ( players_197F98[(int16_t)result].objective != 100 )
    {
      v8 = result;
      while ( ++v8 < numPlayers_199998 )
      {
        if ( players_197F98[v8].objective == 100 )
        {
          switch ( players_197F98[(int16_t)result].personality )
          {
            case 0:
              a1 = -3;
              break;
            case 1:
              a1 = -2;
              break;
            case 2:
            case 3:
              a1 = 0;
              break;
            case 4:
              a1 = 2;
              break;
            case 5:
              a1 = 5;
              break;
            default:
              break;
          }
          v9 = players_197F98;
          players_197F98[(int16_t)result].unknown2087[v8] = a1;
          v9[v8].unknown2087[(int16_t)result] = a1;
        }
      }
    }
  }
  word_19A0E2 = 0;
  word_19A0E0 = -1;
  nextCouncilStardate_19A0E4 = 25;
  return result;
}


//----- (0004DAB2) --------------------------------------------------------
void sub_4DAB2()
{
  int16_t i; // dx
  int16_t j; // bx
  type_player *v2; // esi
  int v3; // eax
  char v4; // cl
  int16_t k; // dx
  type_player *v6; // eax
  int16_t m; // dx
  int16_t n; // bx
  int v12; // eax
  int16_t ii; // bx
  type_player *v14; // eax
  int16_t jj; // bx
  int16_t kk; // dx
  type_player *v17; // eax
  int v18; // eax
  int v19; // eax
  int16_t mm; // si
  int16_t nn; // bx
  int v22; // eax
  type_player *v23; // [esp+0h] [ebp-8h]

  sub_52602();
  sub_277CF();
  sub_1FEF5();
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = &players_197F98[i];
      v3 = j;
      v4 = v2->foreignPolicies[j];
      *(_BYTE *)((uint8_t*)v2 + v3 + 1871) = v4;
    }
  }
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    v6 = &players_197F98[k];
    if ( v6->surplusFood < 0 )
      ++v6->unknown2028;
    else
      v6->unknown2028 = 0;
  }
  for ( m = 0; m < numPlayers_199998; ++m )
  {
    for ( n = 0; n < numPlayers_199998; ++n )
    {
      players_197F98[m].unknown1679[n] += 10;
      players_197F98[m].unknown1695[n] += 10;
      players_197F98[m].unknown1711[n] += 10;
      players_197F98[m].unknown1727[n] += 10;
      if ( players_197F98[m].unknown1679[n] > 0 )
        players_197F98[m].unknown1679[n] = 0;
      if ( players_197F98[m].unknown1695[n] > 0 )
        players_197F98[m].unknown1695[n] = 0;
      if ( players_197F98[m].unknown1711[n] > 0 )
        players_197F98[m].unknown1711[n] = 0;
      v12 = 2 * n + (uint8_t *)&players_197F98[m];
      if ( *(int16_t *)(v12 + 1727) > 0 )
        *(_WORD *)(v12 + 1727) = 0;
    }
  }
  for ( ii = 0; ii < numPlayers_199998; ++ii )
  {
    v14 = &players_197F98[ii];
    if ( v14->unknown2070[0] )
      --v14->unknown2070[0];
  }
  for ( jj = 0; jj < numPlayers_199998; ++jj )
  {
    for ( kk = 0; kk < numPlayers_199998; ++kk )
    {
      v17 = &players_197F98[jj];
      if ( v17->objective != 100
        && players_197F98[kk].objective == 100
        && v17->playerContacts[kk] )
      {
        v18 = 2 * kk + ((int)(intptr_t)v17);
        if ( *(int16_t *)(v18 + 2071) < 250 )
          ++*(_WORD *)(v18 + 2071);
        v19 = kk + 3753 * jj + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v19 + 2191) < 0xFAu )
          ++*(_BYTE *)(v19 + 2191);
      }
    }
  }
  for ( mm = 0; mm < numPlayers_199998; ++mm )
  {
    for ( nn = 0; nn < numPlayers_199998; ++nn )
    {
      v23 = players_197F98;
      v22 = nn + 3753 * mm + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v22 + 1575) == 3 && 3753 * mm + (uint8_t*)players_197F98 == -1839 )
      {
        *(_BYTE *)(v22 + 1575) = 0;
        v23[nn].foreignPolicies[mm] = 0;
        sub_EF81F(mm, nn);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
}


//----- (0004DD6B) --------------------------------------------------------
/* a treaty improves the relation, the more probably the worse the relation is */
static void TreatyImprovesRelation(int player, int other, int maxChange, int event)
{
  int chance = 100 - players_197F98[player].playerRelations[other];

  if ( (int)Random_1247A0(100) <= chance )
    AddRelationEvent_4E3B5(Random_1247A0(maxChange), player, other, event, 0, 0);
}

static void UpdateTreatyRelations(int player, int other)
{
  type_player *a = &players_197F98[player];
  type_player *b = &players_197F98[other];

  if ( a->objective == 100 && b->objective == 100 )
    return;
  if ( Random_1247A0(2) == 1 && a->playerRelations[other] < -50 && a->unknown1839[other] > 0 )
    AddRelationEvent_4E3B5(1, player, other, 0, 0, 0);
  if ( a->foreignPolicies[other] == 1 )
    TreatyImprovesRelation(player, other, 3, 0);
  if ( a->tradeTreaties[other] == 1 )
    TreatyImprovesRelation(player, other, 3, 12);
  if ( a->researchTreaties[other] == 1 )
    TreatyImprovesRelation(player, other, 3, 13);
  if ( a->foreignPolicies[other] == 2 )
    AddRelationEvent_4E3B5(Random_1247A0(5), player, other, 0, 0, 0);
  if ( a->tributes[other] == 1 )
    TreatyImprovesRelation(player, other, 3, 14);
  if ( a->tributes[other] == 2 )
    TreatyImprovesRelation(player, other, 8, 14);
  if ( a->playerRelations[other] > 100 )
    a->playerRelations[other] = 100;
  if ( b->playerRelations[player] > 100 )
    b->playerRelations[player] = 100;
}

/* a computer player does not like a strong fleet of a human at its colony */
static void FleetNearColony(int human, int computer)
{
  type_player *p = &players_197F98[human];
  int star = -1;
  int strength;
  int planet;
  int colony;
  int population;

  if ( p->objective != 100 || players_197F98[computer].objective == 100 || p->foreignPolicies[computer] == 2 )
    return;
  sub_DBCC8(human, computer, &star, &strength, &planet);
  if ( planet == -1 )
    return;
  colony = planets_1930D4[planet].colony;
  if ( colony == -1 )
    return;
  population = colonies_192B18[colony].population;
  if ( star != -1 && population > 4 && strength > 100 )
    AddRelationEvent_4E3B5(-(population - 4 + strength / 50), human, computer, 5, star, 0);
}

/* the relation returns slowly to its base value */
static void DriftToBaseRelation(int player, int other)
{
  type_player *p = &players_197F98[player];
  int8_t *relation = &p->playerRelations[other];
  int base = p->baseRelations[other];
  int step = 0;

  if ( (int)Random_1247A0(105) > abs(*relation) && Random_1247A0(4) == 1 )
    step = Random_1247A0(2) - 1;
  if ( player != other && !p->unknown1847[other] )
  {
    if ( base > *relation )
    {
      *relation += step;
      if ( *relation > base )
        *relation = base;
    }
    else
    {
      *relation -= step;
      if ( *relation < base )
        *relation = base;
    }
    if ( *relation < -100 )
      *relation = -100;
    if ( *relation > 100 )
      *relation = 100;
  }
  if ( p->foreignPolicies[other] >= 4 && *relation > -90 )
  {
    *relation = -90;
    players_197F98[other].playerRelations[player] = -90;
  }
}

/* the relations of the players, once in a turn */
void sub_4DD6B()
{
  int i;
  int j;

  for ( i = 0; i < numPlayers_199998; ++i )
    for ( j = i + 1; j < numPlayers_199998; ++j )
      UpdateTreatyRelations(i, j);
  for ( i = 0; i < numPlayers_199998; ++i )
    for ( j = 0; j < numPlayers_199998; ++j )
      FleetNearColony(i, j);
  for ( i = 0; i < numPlayers_199998; ++i )
    for ( j = 0; j < numPlayers_199998; ++j )
      DriftToBaseRelation(i, j);
  for ( i = 0; i < numPlayers_199998; ++i )
    for ( j = 0; j < numPlayers_199998; ++j )
      players_197F98[i].playerRelations[j] = i == j ? 0 : players_197F98[j].playerRelations[i];

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    type_player *p = &players_197F98[i];

    for ( j = 0; j < numPlayers_199998; ++j )
    {
      if ( p->unknown2054[j] )
        --p->unknown2054[j];
      if ( p->unknown2062[j] )
        --p->unknown2062[j];
    }
  }
  if ( word_19A0E2 == 3 )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        if ( i != j )
        {
          players_197F98[i].foreignPolicies[j] = 6;
          players_197F98[i].playerRelations[j] = -100;
        }
      }
    }
  }
}


//----- (0004E3B5) --------------------------------------------------------
/* the change depends on the present relation and on the personality of the judging player */
static int16_t ScaleRelationChange(int16_t change, int relation, int personality)
{
  if ( change > 0 )
  {
    if ( relation < 0 )
    {
      change *= 2;
      if ( relation + change > 10 )
        change = 10 - relation;
    }
    else
      change /= relation / 25 + 1;
  }
  else
  {
    if ( relation > 0 )
      change *= 2;
    else
      change /= relation / -25 + 1;
  }
  if ( personality == 4 && change < 0 )
    change *= 2;
  if ( personality == 0 && change < 0 )
    change = 3 * change / 2;
  if ( personality == 0 && change > 0 )
    change = 3 * change / 4;
  return change;
}

/* the player did something the judge likes or dislikes; -10000 = only remember the event */
void AddRelationEvent_4E3B5(int points, int playerId, int judgeId, int event, int place, int item)
{
  int16_t change = points;
  int16_t rawChange;
  int player = (int16_t)playerId;
  int judge = (int16_t)judgeId;
  type_player *p;
  type_player *q;
  int policy;

  event = (int16_t)event;
  if ( player >= 8 || judge >= 8 || player > numPlayers_199998 || judge > numPlayers_199998 || player == judge || !change )
    return;
  p = &players_197F98[player];
  q = &players_197F98[judge];
  if ( q->objective == 100 || p->eliminated == 1 || q->eliminated == 1 )
    return;
  if ( !p->playerContacts[judge] || !q->playerContacts[player] || p->foreignPolicies[judge] == 6 )
    return;
  if ( event == 10 )
    sub_4EA03(player, judge, place);
  if ( change == -10000 )
  {
    if ( p->objective == 100 && event > 0 )
    {
      q->eventSizes[player] = 10000;
      q->events[player] = event;
      q->eventItems[player] = item;
      q->eventPlaces[player] = place;
    }
    return;
  }

  change = ScaleRelationChange(change, q->playerRelations[player], q->personality);
  rawChange = change;
  if ( p->traits[20] == 1 )
  {
    if ( change > 0 )
      change *= 2;
    else
      change /= 2;
  }
  policy = q->foreignPolicies[player];
  if ( (policy == 4 || policy == 5) && event >= 1 && event <= 9 && change < 0 && p->objective == 100 )
  {
    q->unknown1727[player] += change / 4;
    p->unknown1727[judge] -= change / 4;
    return;
  }
  if ( policy >= 4 )
    return;
  if ( p->objective != 100 && stardate_192FD8 - 35000 > 100 )
  {
    if ( change > 0 )
      change *= 2;
    if ( change < 0 )
      change /= (uint8_t)difficulty_199CB0 / 2 + 1;
  }
  if ( change )
  {
    int16_t relation = q->playerRelations[player] + change;

    if ( !g_orion150 )   /* 1.50 4E810, 4E83B: the sum in 16 bits */
      relation = (int8_t)relation;
    q->playerRelations[player] = relation < -100 ? -100 : relation > 100 ? 100 : relation;
    q->unknown1679[player] += change;
    q->unknown1695[player] += change;
    q->unknown1711[player] += change;
    p->unknown1679[judge] = q->unknown1679[player];
    p->unknown1695[judge] = q->unknown1695[player];
    p->unknown1711[judge] = q->unknown1711[player];
    if ( rawChange >= 0 )
    {
      q->unknown1727[player] += rawChange;
    }
    else
    {
      q->unknown1727[player] += rawChange / 4;
      p->unknown1727[judge] -= rawChange / 4;
    }
    if ( abs(q->eventSizes[player]) < abs(change) )
    {
      q->eventSizes[player] = change;
      q->events[player] = event;
      q->eventItems[player] = item;
      q->eventPlaces[player] = place;
    }
  }
  if ( policy != 2 && q->playerRelations[player] > 65 )
    q->playerRelations[player] = 65;
  p->playerRelations[judge] = q->playerRelations[player];
}


//----- (0004EA03) --------------------------------------------------------
/* the player attacked the enemy: who asked for the war is grateful
   (the asm has a second branch for the haters of the enemy, never reached: 4EAAC cmp ax, ax / jle) */
void sub_4EA03(int player, int enemy, int place)
{
  int i;

  for ( i = 0; i < numPlayers_199998; ++i )
    if ( i != player && i != enemy && players_197F98[i].unknown2020[player] == enemy )
      AddRelationEvent_4E3B5(200, player, i, 15, place, enemy);
}


//----- (0004EB06) --------------------------------------------------------
void sub_4EB06()
{
  int16_t v0; // cx
  int16_t i; // si
  type_player *v2; // ebx
  _BYTE *v3; // eax
  type_player *v4; // edi
  type_player *v5; // ebx
  _BYTE *v6; // eax
  signed int v7; // ebx
  int64_t v8; // rax
  uint8_t v9; // dl
  int16_t v10; // ax
  _BYTE *v11; // eax
  int v12; // eax
  type_player *v13; // edi
  int16_t v14; // ax
  _BYTE *v15; // eax
  int v16; // eax
  type_player *v17; // edx
  char v18; // dl
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax
  type_player *v23; // edx

  sub_50AD1();
  v0 = 0;
LABEL_89:
  if ( v0 >= numPlayers_199998 )
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
  for ( i = 0; ; ++i )
  {
    if ( i >= numPlayers_199998 )
    {
      ++v0;
      goto LABEL_89;
    }
    v2 = &players_197F98[v0];
    v3 = (_BYTE *)((uint8_t*)v2 + i);
    if ( v3[1412] == 1 && !v3[1623] && v2->objective != 100 )
    {
      v4 = &players_197F98[i];
      if ( v4->objective == 100
        && !v4->eliminated
        && !v2->eliminated
        && (v3[1575] != 6 || v3[1871] != 6) )
      {
        v5 = &players_197F98[v0];
        v6 = (_BYTE *)((uint8_t*)v5 + i);
        if ( v6[1412] == 1 )
          break;
      }
    }
LABEL_86:
    ;
  }
  if ( word_19A0E2 == 3 )
  {
    if ( players_197F98[v0].events[i] )
    {
      if ( players_197F98[v0].events[i] <= 0xBu )
      {
        v7 = Random_1247A0(0x64u);
        v8 = players_197F98[v0].eventSizes[i] / 10;
        if ( v7 <= (int)((HIDWORD(v8) ^ v8) - HIDWORD(v8)) )
          players_197F98[v0].unknown1623[i] = 123;
      }
    }
LABEL_77:
    v20 = i + 3753 * v0 + (uint8_t*)players_197F98;
    if ( *(_BYTE *)(v20 + 1623) >= 0x13u && *(_BYTE *)(v20 + 1623) <= 0x38u
      || (v21 = i + 3753 * v0 + (uint8_t*)players_197F98, *(_BYTE *)(v21 + 1623) >= 0x56u) && *(_BYTE *)(v21 + 1623) <= 0x6Bu
      || (v22 = i + (uint8_t *)&players_197F98[v0], *(_BYTE *)(v22 + 1623) >= 0x7Cu) && *(_BYTE *)(v22 + 1623) <= 0x7Du )
    {
      if ( players_197F98[v0].traits[19] == 1 || players_197F98[i].traits[19] == 1 )
      {
        v23 = players_197F98;
        players_197F98[v0].unknown1623[i] = 0;
        v23[i].unknown1623[v0] = 0;
      }
    }
    goto LABEL_86;
  }
  v9 = v6[1615];
  if ( v9 >= 0x11u )
  {
    if ( v9 <= 0x11u )
    {
      v18 = v5->personality + 1;
    }
    else
    {
      if ( v9 >= 0x14u )
      {
        if ( v9 <= 0x14u )
        {
          v6[1623] = 108;
        }
        else if ( v9 < 0x16u )
        {
          v6[1623] = 82;
        }
        else if ( v9 <= 0x16u )
        {
          v6[1623] = 80;
        }
        else if ( v9 == 23 )
        {
          v6[1623] = 111;
        }
        goto LABEL_68;
      }
      if ( v9 > 0x12u )
      {
        v6[1623] = 70;
        goto LABEL_68;
      }
      if ( (char)v6[1559] >= 0 || (char)v6[1575] >= 4 )
      {
        players_197F98[v0].unknown1623[i] = players_197F98[v0].personality + 13;
        goto LABEL_68;
      }
      v18 = v5->personality + 7;
    }
    v6[1623] = v18;
    goto LABEL_68;
  }
  if ( v9 < 0xAu )
  {
    if ( v9 )
      sub_4F0DC(v0, i);
    goto LABEL_68;
  }
  if ( v9 <= 0xAu )
  {
    if ( (char)v6[1575] >= 4 )
      goto LABEL_68;
    if ( v5->personality == 4 && v6[1831] == 1 )
      v10 = 6;
    else
      v10 = players_197F98[v0].personality;
    if ( v10 == 4
      && ((v11 = (_BYTE *)(i + 3753 * v0 + (uint8_t*)players_197F98), v11[1575] == 1) || v11[1575] == 2 || v11[1583] || v11[1591]) )
    {
      v12 = i + (uint8_t *)&players_197F98[v0];
      v13 = &players_197F98[i];
      *(_BYTE *)(v12 + 1831) = 1;
      v13->unknown1831[v0] = 1;
      *(_BYTE *)(v12 + 1623) = 66;
    }
    else
    {
      players_197F98[v0].unknown1623[i] = 80;
    }
  }
  else
  {
    if ( v9 > 0xBu )
    {
      sub_4FE25(v0, i);
      goto LABEL_68;
    }
    if ( (char)v6[1575] >= 4 )
    {
LABEL_68:
      v19 = i + 3753 * v0 + (uint8_t*)players_197F98;
      if ( !*(_BYTE *)(v19 + 1623) && *(char *)(v19 + 1575) >= 4 )
        sub_4F694(v0, i);
      if ( !players_197F98[v0].unknown1623[i] )
        sub_4FD30(v0, i);
      if ( !players_197F98[v0].unknown1623[i] )
        sub_2689D(v0, i);
      if ( !players_197F98[v0].unknown1623[i] )
        sub_501CA(v0, i);
      goto LABEL_77;
    }
    if ( v5->personality == 4 && v6[1831] == 1 )
      v14 = 6;
    else
      v14 = players_197F98[v0].personality;
    if ( v14 == 4
      && ((v15 = (_BYTE *)(3753 * v0 + (uint8_t*)players_197F98 + i), v15[1575] == 1) || v15[1575] == 2 || v15[1583] || v15[1591]) )
    {
      v16 = i + (uint8_t *)&players_197F98[v0];
      v17 = &players_197F98[i];
      *(_BYTE *)(v16 + 1831) = 1;
      v17->unknown1831[v0] = 1;
      *(_BYTE *)(v16 + 1623) = 66;
    }
    else
    {
      players_197F98[v0].unknown1623[i] = 81;
    }
  }
  DeclareWar_51078(i, v0);
  goto LABEL_68;
}


//----- (0004F0DC) --------------------------------------------------------
char sub_4F0DC(int a1, int a2)
{
  int16_t v2; // si
  int v4; // edx
  int v5; // edx
  int v6; // ecx
  int16_t v7; // bx
  int16_t v8; // ax
  type_player *v9; // edx
  int16_t v10; // bx
  int v11; // eax
  _BYTE *v12; // eax
  int16_t v13; // bx
  int v14; // eax
  _BYTE *v15; // eax
  int v16; // edx
  int v17; // ecx
  type_player *v18; // esi
  int v19; // eax
  type_player *v20; // edx
  char v21; // dl
  int16_t v22; // ax
  int16_t v23; // dx
  int v24; // ebx
  int16_t v26; // [esp+8h] [ebp-10h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v2 = a1;
  v26 = a1;
  v4 = 3753 * (int16_t)a1;
  LOBYTE(a1) = a2;
  v5 = (uint8_t*)players_197F98 + v4;
  if ( *(_WORD *)(v5 + 2 * a2 + 1631) )
  {
    if ( *(char *)(v5 + a2 + 1575) < 4 )
    {
      if ( players_197F98[a2].traits[19] != 1 && *(_BYTE *)(v5 + 2226) != 1
        || (a1 = players_197F98[v2].eventSizes[a2], a1 == -10000) )
      {
        v6 = v2;
        v7 = abs32(2 * players_197F98[v6].eventSizes[a2]);
        if ( players_197F98[v6].personality == 4 && players_197F98[v6].unknown1831[a2] == 1 )
          v8 = 6;
        else
          v8 = players_197F98[v2].personality;
        v9 = &players_197F98[v2];
        v10 = v7 - word_180CCC[v8] - v9->unknown1751[a2] - v9->unknown2030[a2];
        if ( v9->events[a2] == 9 && v9->unknown1993[2] == a2 )
        {
          v10 = 100;
          v9->unknown1993[2] = -1;
        }
        v11 = a2 + 3753 * v2 + (uint8_t*)players_197F98;
        if ( *(char *)(v11 + 1559) < 0 )
          v10 -= *(char *)(v11 + 1559);
        if ( (int)Random_1247A0(0x64u) <= v10 )
          ++players_197F98[v2].unknown1823[a2];
        if ( (int)Random_1247A0(0x64u) <= v10 / 2 )
          ++players_197F98[v2].unknown1823[a2];
        if ( (int)Random_1247A0(0x64u) <= (int)(v10
                                           - (__CFSHL__((uint64_t)v10 >> 32, 2)
                                            + 4 * ((uint64_t)v10 >> 32))) >> 2 )
          ++players_197F98[v2].unknown1823[a2];
        v12 = (_BYTE *)(3753 * v2 + (uint8_t*)players_197F98 + a2);
        v13 = 0;
        if ( v12[1575] == 1 || v12[1575] == 2 || v12[1583] || v12[1591] )
          v13 = 1;
        v14 = a2 + 3753 * v2 + (uint8_t*)players_197F98;
        if ( *(_BYTE *)(v14 + 1615) && *(_BYTE *)(v14 + 1615) <= 9u )
          *(_BYTE *)(v14 + 1743) = *(_BYTE *)(v14 + 1615);
        if ( (int8_t)players_197F98[v2].unknown1823[a2] > 0
          && sub_53E96(v2, a2) == 4
          && ((v15 = (_BYTE *)(a2 + 3753 * v2 + (uint8_t*)players_197F98), v15[1575] == 1)
           || v15[1575] == 2
           || v15[1583]
           || v15[1591]) )
        {
          v16 = v2;
          v17 = v2;
          v18 = players_197F98;
          players_197F98[v17].unknown1831[a2] = 1;
          v18[a2].unknown1831[v16] = 1;
          DeclareWar_51078(a2, v16);
          LOBYTE(a1) = (uint8_t*)&players_197F98[v17];
          players_197F98[v17].unknown1623[a2] = 66;
        }
        else
        {
          v19 = a2 + (uint8_t *)&players_197F98[v2];
          if ( *(char *)(v19 + 1823) < 3 && (*(char *)(v19 + 1823) < 2 || v13) )
          {
            v20 = &players_197F98[v2];
            a1 = ((int)(intptr_t)v20) + a2;
            if ( *(_BYTE *)(a1 + 1823) == 1 )
            {
              if ( v13 == 1 )
                v21 = *(_BYTE *)(a1 + 1615) + 38;
              else
                v21 = *(_BYTE *)(a1 + 1615) + 18;
              *(_BYTE *)(a1 + 1623) = v21;
            }
            else if ( *(_BYTE *)(a1 + 1823) == 2 && v13 == 1 )
            {
              if ( v20->personality == 4 && *(_BYTE *)(a1 + 1831) == 1 )
                v22 = 6;
              else
                v22 = players_197F98[v2].personality;
              v23 = word_180D54[v22];
              if ( (int)Random_1247A0(0x64u) <= v23 && (uint16_t)sub_4F93B(v2, a2, 6, 1, 1, 1, 1) == 1 )
              {
                players_197F98[v2].unknown1623[a2] = players_197F98[v2].events[a2] + 27;
                LOBYTE(a1) = sub_54CC0(v2, a2);
              }
              else
              {
                BreakTreaty_5138E(a2, v2);
                CancelResearchTreaty_5175B(a2, v2);
                CancelTradeTreaty_519AC(a2, v2);
                v24 = (uint8_t *)&players_197F98[v2] + a2;
                LOBYTE(a1) = *(_BYTE *)(v24 + 1615) + 47;
                *(_BYTE *)(v24 + 1623) = a1;
              }
            }
          }
          else
          {
            LOBYTE(a1) = sub_4F59B(v2, a2, players_197F98[v2].events[a2]);
          }
        }
      }
    }
    else
    {
      LOBYTE(a1) = sub_4F694(v26, a2);
    }
  }
  return a1;
}


//----- (0004F59B) --------------------------------------------------------
int sub_4F59B( int a1, int a2, int a3)
{
  int result; // eax
  int v5; // edi
  int v6; // [esp+4h] [ebp-Ch]
  int16_t v7; // [esp+8h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v6 = a1;
  v7 = (uint16_t)players_197F98[v6].unknown2103[a2];
  if ( v7 == -1 || players_197F98[v6].unknown2135[a2] < 200 || sub_53E96(a1, a2) == 4 )
  {
    v5 = 3753 * a1;
    result = 100
           * (players_197F98[a1].unknown1516[a2] + 1)
           / (*(_DWORD *)((uint8_t *)&players_197F98[a2] + 4 * a1 + 1516) + 1);
    if ( result > 66 )
    {
      DeclareWar_51078(a2, a1);
      result = v5 + (uint8_t*)players_197F98;
      players_197F98[a1].unknown1623[a2] = a3 + 56;
    }
  }
  else
  {
    result = (uint8_t*)&players_197F98[v6];
    *(_WORD *)(result + 1991) = v7;
    *(_BYTE *)(result + 1993) = a3 + 70;
  }
  return result;
}


//----- (0004F694) --------------------------------------------------------
signed int sub_4F694( int a1, int a2)
{
  int v4; // ecx
  signed int result; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int16_t v9; // ax
  int16_t v10; // ax
  int16_t v11; // cx
  int v12; // ebx
  int v13; // eax
  int v14; // edx
  int16_t v15; // dx
  int v16; // eax
  int v17; // eax
  int v18; // edx
  int v19; // edx
  int v20; // [esp+0h] [ebp-20h]
  int v21; // [esp+0h] [ebp-20h]
  int v22; // [esp+0h] [ebp-20h]
  int v23; // [esp+0h] [ebp-20h]
  int v24; // [esp+0h] [ebp-20h]
  int v25; // [esp+8h] [ebp-18h]
  int v26; // [esp+10h] [ebp-10h]
  int v27; // [esp+1Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = a1;
  v25 = a1;
  result = a2 + (uint8_t*)&players_197F98[v25];
  if ( *(_BYTE *)(result + 1815) >= 0xAu )
  {
    LOWORD(result) = *(uint8_t *)(result + 1815);
    v27 = result - 9;
    v20 = 5 * (int16_t)sub_50028(v4, a2);
    v21 = v20 - 5 * (int16_t)sub_50028(a2, v4);
    v6 = sub_500CF(v4, a2);   /* wave 184: the result was dropped */
    v22 = v6 / 10 + v21;
    v7 = sub_DBDB8(v4, a2);   /* wave 184: the result was dropped */
    v23 = 40 * v7 + v22 - 10;
    v8 = sub_DBDB8(a2, v4);   /* wave 184: the result was dropped */
    v24 = players_197F98[v25].unknown1751[a2] / 2 + players_197F98[v25].unknown2030[a2] + v23 - 20 * v8;
    v9 = sub_51F0F(v4, a2);   /* wave 184: the result was dropped */
    v26 = v9 / 10 + v24;
    v10 = sub_53E96(v4, a2);
    v11 = 0;
    v12 = v26 - word_180CCC[v10] / 5;
    while ( v11 < numPlayers_199998 )
    {
      if ( v11 != a1 && v11 != a2 )
      {
        v13 = sub_DBDB8(v11, a2);   /* wave 184: the result was dropped */
        v12 += 20 * v13;
      }
      ++v11;
    }
    v14 = (v12 & 0x8000u) == 0 ? (int16_t)v27 / ISqrt_134C92((int16_t)v12 + 3) : v27 * -v12;
    result = Random_1247A0(0x64u);
    if ( result <= (int16_t)v14 )
    {
      if ( (int16_t)v12 >= -10 )
      {
        if ( (int16_t)v12 <= 10 )
        {
          result = (uint8_t *)&players_197F98[a1];
          v18 = a2;
          *(_BYTE *)(a2 + result + 1623) = 83;
          goto LABEL_23;
        }
        v19 = a1;
        if ( (uint16_t)sub_4F93B(a1, a2, ((int16_t)v12 - 10) / 5 + 2, 1, 1, 1, 1) == 1 )
        {
          players_197F98[v19].unknown1623[a2] = 84;
          sub_54CC0(a1, a2);
          goto LABEL_17;
        }
        v17 = a2 + (uint8_t*)&players_197F98[v19];
      }
      else
      {
        v15 = sub_4F93B(a2, a1, (-(int16_t)v12 - 10) / 5 + 2, 1, 1, 1, 1);
        v16 = a1;
        if ( v15 == 1 )
        {
          players_197F98[v16].unknown1623[a2] = 85;
          sub_54CC0(a1, a2);
LABEL_17:
          result = 3753 * a1 + (uint8_t*)players_197F98;
          v18 = a2;
LABEL_23:
          *(_BYTE *)(v18 + result + 1815) = 0;
          return result;
        }
        v17 = a2 + (uint8_t*)&players_197F98[v16];
      }
      *(_BYTE *)(v17 + 1623) = 83;
      goto LABEL_17;
    }
  }
  return result;
}


//----- (0004F93B) --------------------------------------------------------
int sub_4F93B( int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int16_t v8; // si
  int v9; // ebx
  unsigned int v11; // ebx
  int v12; // edx
  int v13; // ebx
  int v14; // ecx
  int result; // eax
  unsigned int v16; // ebx
  int v17; // ebx
  type_player *v18; // eax
  int v19; // ebx
  int v20; // edx
  int16_t v21; // ax
  int v22[25]; // [esp+0h] [ebp-3CEh] BYREF
  hr_int128_t v23; // [esp+64h] [ebp-36Ah]
  char v24[212]; // [esp+350h] [ebp-7Eh] BYREF
  unsigned int v25; // [esp+424h] [ebp+56h]
  unsigned int v26; // [esp+428h] [ebp+5Ah]
  int v27; // [esp+42Ch] [ebp+5Eh] BYREF
  int v28 = 0; // [esp+430h] [ebp+62h]
  int v29; // [esp+434h] [ebp+66h]
  int16_t v30; // [esp+438h] [ebp+6Ah]
  unsigned int v31 = 0; // [esp+43Ch] [ebp+6Eh]
  int v32; // [esp+440h] [ebp+72h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v32 = a2;
  v8 = a3;
  v29 = a4;
  byte_19B584 = 0;
  byte_19B587 = 0;
  word_19B580 = 0;
  word_19B582 = -1;
  if ( a3 > 10 )
    v8 = 10;
  v27 = 0;
  if ( a5 == 1 )
  {
    v26 = 1;
    v25 = 1;
    GetTradeableTechs_27094(a1, v32, 0, 0xC343CB00, v24, v22, (int16_t *)&v27, 1);
    v9 = 0;
    do
    {
      if ( players_197F98[a1].techs[v9] == 3
        && techFields_17D904[techs_17E079[v9].field].unknown22 > v26 )
      {
        v26 = techFields_17D904[techs_17E079[v9].field].unknown22;
      }
      if ( players_197F98[(int16_t)v32].techs[v9] == 3
        && techFields_17D904[techs_17E079[v9].field].unknown22 > v25 )
      {
        v25 = techFields_17D904[techs_17E079[v9].field].unknown22;
      }
      ++v9;
    }
    while ( v9 < 204 );
    if ( v25 < v26 )
      v31 = 10 * v25 / v26;
    else
      v31 = 10;
    if ( (int16_t)v31 < 1 )
      v31 = 1;
  }
  if ( a6 == 1 )
  {
    v11 = players_197F98[a1].totalMaintenance;
    if ( v11 < 0xA )
      v11 = 10;
    v12 = (int16_t)v32;
    if ( players_197F98[v12].bc )
      v28 = players_197F98[v12].bc / (int)v11 / 10;
    else
      v28 = 0;
    if ( (int16_t)v28 > 10 )
      v28 = 10;
  }
  if ( !v8 )
    return 0;
  if ( v8 > 6 )
    v29 = 0;
  if ( v8 > (int16_t)v31 )
    a5 = 0;
  if ( !(_WORD)v27 )
    a5 = 0;
  if ( v8 > (int16_t)v28 )
    a6 = 0;
  if ( v8 < 6 )
    a7 = 0;
  v13 = a6 + a5 + (int16_t)v29;
  if ( !(v13 + a7) )
    return 0;
  v14 = 0;
  if ( a7 == 1 && (Random_1247A0(3u) == 1 || !v13) )
  {
    v14 = 3;
  }
  else if ( a5 == 1 && (Random_1247A0(3u) == 1 || !(a6 + (int16_t)v29)) )
  {
    v14 = 2;
  }
  else if ( (_WORD)v29 == 1 && (Random_1247A0(2u) == 1 || !a6) )
  {
    v14 = 4;
  }
  else if ( a6 )
  {
    v14 = 1;
  }
  if ( v14 == 4 )
  {
    byte_19B584 = (v8 >= 3) + 1;
    return 1;
  }
  if ( v14 != 1 )
  {
    if ( v14 == 3 )
    {
      v30 = sub_E5BE3(v32, a1, v8 > 6);   /* wave 184: 4FC89 ebx = si > 6 */
      if ( v30 != -1 && CanGiveStarSystem_E4A09(v30, (int16_t)v32, a1) == 1 )
      {
        word_19B582 = (char)v30;
        return 1;
      }
    }
    if ( v14 == 2 )
    {
      v20 = v8 * (int16_t)v27 / (int16_t)v31;
      v21 = v27 - 1 - (Random_1247A0(3u) + v20 - 2);
      if ( v21 < 0 )
        v21 = 0;
      if ( v21 >= (int16_t)v27 )
        v21 = v27 - 1;
      byte_19B587 = v24[v21];
      return 1;
    }
    return 0;
  }
  v16 = players_197F98[a1].totalMaintenance;
  if ( v16 < 0xA )
    v16 = 10;
  v17 = 10 * v8 * v16;
  v18 = &players_197F98[(int16_t)v32];
  if ( v17 > v18->bc )
    v17 = v18->bc;
  v19 = v17 >= 100 ? 100 * (v17 / 100) : 10 * (v17 / 10);
  if ( !v19 )
    return 0;
  if ( v19 > 32000 )
    LOWORD(v19) = 32000;
  result = 1;
  word_19B580 = v19;
  return result;
}


//----- (0004FD30) --------------------------------------------------------
unsigned int sub_4FD30( int a1, int a2)
{
  unsigned int result; // eax
  int16_t i; // dx
  _BYTE *v6; // eax
  int16_t v7; // [esp+4h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  result = (uint8_t *)&players_197F98[a1];
  if ( players_197F98[a1].foreignPolicies[a2] == 2 )
  {
    result = Random_1247A0(0xAu);
    if ( result == 1 )
    {
      v7 = -1;
      for ( i = 0; i < numPlayers_199998; ++i )
      {
        if ( i != a1 && i != a2 && (int8_t)players_197F98[i].foreignPolicies[a1] >= 4 )
        {
          v6 = (_BYTE *)(i + (uint8_t *)&players_197F98[a2]);
          if ( v6[1412] == 1 && v6[1429] == 1 && (char)v6[1575] < 4 )
            v7 = i;
        }
      }
      result = v7;
      if ( v7 != -1 )
      {
        result = (uint8_t *)&players_197F98[a1];
        players_197F98[a1].unknown1623[a2] = 86;
        players_197F98[a1].unknown1927[a2] = v7;
      }
    }
  }
  return result;
}


//----- (0004FE25) --------------------------------------------------------
int sub_4FE25( int a1, int a2)
{
  int16_t v2; // si
  int result; // eax
  char v4; // dl
  int v5; // edx
  int v6; // edx
  int v7; // eax
  int16_t v8; // dx
  int v11; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 3;
  if ( players_197F98[a1].events[a2] == 15 )
    v2 = 10;
  if ( players_197F98[a1].events[a2] == 16 )
    v2 = 20;
  result = Random_1247A0(0x64u);
  if ( result <= v2 )
  {
    v11 = 3753 * a1;
    result = a2 + v11 + (uint8_t*)players_197F98;
    v4 = *(_BYTE *)(result + 1615) - 12;
    *(_BYTE *)(result + 1823) = 0;
    switch ( v4 )
    {
      case 0:
        *(_BYTE *)(result + 1623) = 89;
        break;
      case 1:
        *(_BYTE *)(result + 1623) = 90;
        break;
      case 2:
        *(_BYTE *)(result + 1623) = 91;
        break;
      case 3:
        if ( *(char *)(result + 2020) == -1 )
        {
          v5 = *(char *)(result + 1559);
          if ( (int)(v5 + Random_1247A0(0x64u)) < 75 )
          {
            if ( Random_1247A0(3u) == 1 && (uint16_t)sub_4F93B(a2, a1, 4, 0, 1, 1, 0) == 1 )
            {
              v6 = v11 + (uint8_t*)players_197F98;
              *(_WORD *)(v6 + 2 * a2 + 1996) = word_19B580;
              v7 = v6 + a2;
              LOBYTE(v6) = byte_19B587;
              *(_BYTE *)(v7 + 1623) = 93;
              *(_BYTE *)(v7 + 2012) = v6;
              v8 = a2;
              goto LABEL_17;
            }
            result = (uint8_t *)&players_197F98[a1];
            players_197F98[a1].unknown1623[a2] = 92;
          }
          else
          {
            result = v11 + (uint8_t*)players_197F98;
            players_197F98[a1].unknown1623[a2] = 94;
          }
        }
        else
        {
          *(_BYTE *)(result + 2020) = -1;
          *(_BYTE *)(result + 1623) = 93;
        }
        break;
      case 4:
        if ( Random_1247A0(4u) == 1 && (uint16_t)sub_4F93B(a2, a1, 4, 0, 1, 1, 0) == 1 )
        {
          v8 = a2;
          players_197F98[a1].unknown1623[a2] = 96;
LABEL_17:
          result = sub_54CC0(a1, v8);
        }
        else
        {
          result = a2;
          players_197F98[a1].unknown1623[a2] = 95;
        }
        break;
      default:
        return result;
    }
  }
  return result;
}


//----- (00050028) --------------------------------------------------------
int sub_50028( int a1, int a2)
{
  int v3; // edx
  int16_t i; // ax

  v3 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != a1 && i != a2 && (int8_t)players_197F98[a1].foreignPolicies[i] >= 4 )
    {
      if ( players_197F98[i].objective == 100 )
        ++v3;
      ++v3;
    }
  }
  return v3;
}


//----- (0005008B) --------------------------------------------------------
int sub_5008B( int a1)
{
  int v2; // edx
  int16_t i; // ax

  v2 = 1;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != a1 && players_197F98[a1].playerContacts[i] == 1 )
      ++v2;
  }
  return v2;
}


//----- (000500CF) --------------------------------------------------------
unsigned int sub_500CF( int a1, int a2)
{
  unsigned int v4; // eax
  unsigned int i; // edx

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = 100
     * (*(_DWORD *)(4 * a2 + (uint8_t *)&players_197F98[a1] + 1516) + 1)
     / (unsigned int)(*(_DWORD *)(3753 * a2 + (uint8_t*)players_197F98 + 4 * a1 + 1516) + 1);
  if ( v4 > 0x320 )
    v4 = 800;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( i != a1 && i != a2 && (int8_t)players_197F98[a1].foreignPolicies[i] >= 4 )
      v4 >>= 1;
  }
  return v4;   /* wave 184: eax at 5015F */
}


//----- (00050164) --------------------------------------------------------
unsigned int sub_50164( int a1, int a2)
{
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  return 100
       * *(int16_t *)((uint8_t *)&players_197F98[a1] + 1512)
       / (unsigned int)(*(int16_t *)((uint8_t *)&players_197F98[a2] + 1512) + 1)
       + 1;
}


//----- (0005019E) --------------------------------------------------------
unsigned int sub_5019E(int a1, int a2)
{
  /* wave 184: 501AD imul ebx, [rec+0B4h], 64h; jmp 50196 (div ecx; inc eax) */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  return (unsigned int)(100 * (int32_t)players_197F98[(int16_t)a1].totalMaintenance)
       / (unsigned int)((int32_t)players_197F98[(int16_t)a2].totalMaintenance + 1)
       + 1;
}


//----- (000501CA) --------------------------------------------------------
void sub_501CA( int a1, int a2)
{
  int v4; // ebx
  int16_t v5; // ax
  int v6; // ecx
  unsigned int v7; // eax
  int v8; // eax
  int v9; // eax
  int16_t v10; // cx
  int16_t v11; // dx
  int16_t v12; // ax
  signed int v13; // eax
  signed int v14; // eax
  type_player *v15; // ecx
  int16_t v16; // dx
  type_player *v17; // ecx
  int16_t v18; // dx
  int16_t i; // dx
  _BYTE *v20; // eax
  int v21; // ebx
  int v22; // eax
  int v23; // eax
  type_player *v24; // edx
  _BYTE *v25; // eax
  int v26; // edx
  _WORD v27[21]; // [esp+0h] [ebp-7Ah]
  unsigned int v28; // [esp+2Ah] [ebp-50h]
  unsigned int v29; // [esp+2Eh] [ebp-4Ch]
  unsigned int v30; // [esp+32h] [ebp-48h]
  int v31; // [esp+36h] [ebp-44h]
  int v32; // [esp+3Ah] [ebp-40h]
  int v33; // [esp+3Eh] [ebp-3Ch]
  int v34; // [esp+42h] [ebp-38h]
  int v35; // [esp+46h] [ebp-34h]
  int v36; // [esp+4Ah] [ebp-30h]
  int v37; // [esp+4Eh] [ebp-2Ch]
  type_player *v38; // [esp+52h] [ebp-28h]
  int v39; // [esp+56h] [ebp-24h]
  type_player *v40; // [esp+5Ah] [ebp-20h]
  int v41; // [esp+5Eh] [ebp-1Ch]
  int v42; // [esp+62h] [ebp-18h]
  int v43; // [esp+66h] [ebp-14h]
  int v44; // [esp+6Ah] [ebp-10h]
  int v45; // [esp+6Eh] [ebp-Ch]
  int v46; // [esp+72h] [ebp-8h]
  int16_t v47; // [esp+76h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( (int8_t)players_197F98[a1].foreignPolicies[a2] >= 4 || (v5 = sub_2736E(a1, a2), v4 = 0, !v5) )   /* wave 184: 501F6 call / test ax, ax */
    return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
  v6 = 0;
  do
  {
    v7 = Random_1247A0(0x14u);
    if ( v7 < 0xA )
    {
      if ( v7 )
      {
        if ( v7 > 5 )
        {
          if ( !players_197F98[a1].foreignPolicies[a2] )
            v4 = 2;
        }
        else
        {
          v4 = 5;
        }
      }
    }
    else if ( v7 <= 0xC )
    {
      v32 = 3753 * a1;
      v8 = a2 + v32 + (uint8_t*)players_197F98;
      if ( *(char *)(v8 + 1559) >= 0 && !*(_BYTE *)(v8 + 1583) )
        v4 = 1;
    }
    else if ( v7 < 0x10 )
    {
      v9 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
      if ( *(char *)(v9 + 1559) >= 0 && !*(_BYTE *)(v9 + 1591) )
        v4 = 4;
    }
    else if ( v7 <= 0x12 )
    {
      if ( players_197F98[a1].foreignPolicies[a2] == 1 )
        v4 = 3;
    }
    else if ( v7 <= 0x14 )
    {
      v36 = a1;
      if ( players_197F98[v36].foreignPolicies[a2] != 2
        && Random_1247A0(3u) == 1
        && players_197F98[v36].playerRelations[a2] >= 0 )
      {
        v4 = 6;
      }
    }
    ++v6;
  }
  while ( (int16_t)v6 < 3 );
  if ( v4 == 5 && (v10 = a1, v37 = a2, sub_2720F(a1, a2), players_197F98[a1].unknown1623[a2]) )
  {
    v11 = v37;
  }
  else if ( v4 == 2
         && (v10 = a1,
             v41 = a2,
             v13 = sub_500CF(a1, a2),   /* wave 184: the result was dropped */
             v29 = v13,
             v34 = a1,
             v28 = 2 * word_180CCC[players_197F98[v34].personality],
             (int)Random_1247A0(v28 + 500 - 50 * (uint8_t)difficulty_199CB0) >= v13) )
  {
    v11 = v41;
    *(_BYTE *)(v41 + (uint8_t*)&players_197F98[v34] + 1623) = 97;
  }
  else
  {
    if ( v4 != 3
      || (v10 = a1,
          v39 = a2,
          v14 = sub_500CF(a1, a2),   /* wave 184: the result was dropped */
          v29 = v14,
          v33 = a1,
          v28 = 2 * word_180CCC[players_197F98[v33].personality],
          (int)Random_1247A0(v28 + 350 - 50 * (uint8_t)difficulty_199CB0) < v14) )
    {
      if ( v4 != 4 )
        goto LABEL_50;
      v15 = &players_197F98[a1];
      v29 = 100 * *(int16_t *)((uint8_t*)v15 + 1512);
      v30 = a2;
      v28 = v29 / (*(int16_t *)(3753 * a2 + (uint8_t*)players_197F98 + 1512) + 1) + 1;
      v46 = 2 * (uint16_t)word_180CCC[v15->personality];
      v16 = 50 * (uint8_t)difficulty_199CB0 + v28 - v46;
      if ( v15->foreignPolicies[a2] == 1 )
        v16 -= 25;
      v28 = 3753 * a1;
      if ( players_197F98[a1].foreignPolicies[a2] == 2 )
        v16 -= 50;
      if ( v16 <= (int)Random_1247A0(0x12Cu) )
      {
        v12 = a1;
        v11 = a2;
        players_197F98[a1].unknown1623[a2] = 100;
      }
      else
      {
LABEL_50:
        if ( v4 != 1 )
          goto LABEL_77;
        v17 = &players_197F98[a1];
        v29 = 100 * v17->totalMaintenance;
        v28 = a2;
        v30 = players_197F98[a2].totalMaintenance + 1;
        v29 = v29 / v30 + 1;
        v18 = v29 + 50 * (uint8_t)difficulty_199CB0 - 2 * word_180CCC[v17->personality];
        if ( v17->foreignPolicies[a2] == 1 )
          v18 -= 25;
        if ( players_197F98[a1].foreignPolicies[a2] == 2 )
          v18 -= 50;
        if ( v18 <= (int)Random_1247A0(0x12Cu) )
        {
          v12 = a1;
          v11 = a2;
          players_197F98[a1].unknown1623[a2] = 99;
        }
        else
        {
LABEL_77:
          if ( v4 == 1 )
          {
            v45 = 0;
            for ( i = 0; i < numPlayers_199998; ++i )
            {
              if ( i != a1 && i != a2 )
              {
                v31 = a1;
                v38 = players_197F98;
                v43 = i;
                v20 = (_BYTE *)(i + 3753 * a1 + (uint8_t*)players_197F98);
                v40 = &players_197F98[a1];
                if ( v20[1412] == 1 )
                {
                  v21 = v43 + ((int)(intptr_t)v38) + 3753 * a2;
                  if ( *(_BYTE *)(v21 + 1412) == 1 && *(char *)(v21 + 1575) < 4 && (char)v20[1559] <= -50 )
                  {
                    v35 = 2 * v43 + ((int)(intptr_t)v40);
                    if ( *(_WORD *)(v35 + 1775) > (uint16_t)v38[v43].unknown1775[v31]
                      && v40->personality
                      && v20[1815] >= 0x14u
                      && *(int16_t *)(v35 + 1775) > 0 )
                    {
                      v22 = (int16_t)v45++;
                      v27[v22 + 1] = i;
                    }
                  }
                }
              }
            }
            if ( (int16_t)v45 > 0 )
            {
              v47 = v27[Random_1247A0((int16_t)v45)];
              v30 = a1;
              v28 = players_197F98[i].unknown1775[a1];
              v23 = players_197F98[a1].unknown1775[i] / (int)(v28 + 1);
              if ( (int16_t)v23 > 6 )
                LOWORD(v23) = 6;
              v42 = a1;
              v44 = a2;
              if ( (uint16_t)sub_4F93B(a2, a1, v23, 0, 1, 1, 0) == 1 )
              {
                v24 = &players_197F98[v42];
                v25 = (_BYTE *)((uint8_t*)v24 + v44);
                v26 = 2 * v44 + ((int)(intptr_t)v24);
                v25[1623] = 125;
                *(_WORD *)(v26 + 1996) = word_19B580;
                v25[2012] = byte_19B587;
                v25[2020] = v47;
                sub_27507(v42, v44);
                sub_54CC0(v42, v44);
                return;
              }
            }
          }
          v11 = a2;
          v12 = a1;
        }
      }
      goto LABEL_73;
    }
    v11 = v39;
    *(_BYTE *)(v39 + (uint8_t*)&players_197F98[v33] + 1623) = 98;
  }
  v12 = v10;
LABEL_73:
  sub_27507(v12, v11);
  return;
}


//----- (00050827) --------------------------------------------------------
void sub_50827( int a1, int a2, int a3, int a4)
{
  type_player *v6; // eax
  int v7; // eax
  type_player *v8; // eax
  int16_t v9; // dx
  int v10; // eax
  type_player *v11; // ebx
  int v12; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v6 = &players_197F98[a1];
  if ( v6->personality != 4
    || (v7 = a2 + ((int)(intptr_t)v6), *(_BYTE *)(v7 + 1831))
    || *(_BYTE *)(v7 + 1575) != 1 && *(_BYTE *)(v7 + 1575) != 2 )
  {
    sub_50028(a1, a2);
    v8 = &players_197F98[a1];
    v9 = (uint16_t)v8->unknown2103[a2];
    if ( v9 == -1 || v8->personality == 4 && v8->unknown1831[a2] != 1 )
    {
      v12 = a2 + (uint8_t *)&players_197F98[a1];
      if ( *(_BYTE *)(v12 + 1429) == 1 )
      {
        *(_BYTE *)(v12 + 1623) = a4;
        DeclareWar_51078(a1, a2);
      }
    }
    else
    {
      v10 = a1;
      v11 = players_197F98;
      players_197F98[v10].unknown1991 = v9;
      v11[v10].unknown1993[0] = a3;
    }
  }
}


//----- (0005090C) --------------------------------------------------------
void sub_5090C()
{
  int16_t i; // si
  int16_t j; // bx
  type_player *v2; // ecx
  int v3; // edx
  int16_t v4; // di
  int16_t k; // dx
  int16_t v6; // bx
  int v7; // eax
  int v8; // eax
  type_player *v9; // esi
  int v10; // eax
  int16_t m; // dx
  int16_t v12; // bx
  int v13; // eax
  int v14; // eax

  sub_50DAC();
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = &players_197F98[i];
      v3 = j;
      v4 = (uint16_t)v2->eventSizes[j];
      v2->eventSizes[j] = 0;
      v2->unknown1847[j] = v4;
      v2->events[j] = 0;
      *(_BYTE *)((uint8_t*)v2 + j + 1879) = 0;
      *(_BYTE *)((uint8_t*)v2 + j + 1887) = 0;
      *(_BYTE *)((uint8_t*)v2 + j + 1895) = 0;
      *(_BYTE *)((uint8_t*)v2 + j + 1903) = 0;
      *(_WORD *)((uint8_t*)v2 + 2 * j + 1911) = 0;
      v2->unknown1623[v3] = 0;
    }
  }
  for ( k = 0; k < numPlayers_199998; ++k )
  {
    v6 = k;
    while ( ++v6 < numPlayers_199998 )
    {
      v7 = (uint8_t *)&players_197F98[k] + v6;
      if ( *(char *)(v7 + 1839) > 0 )
        --*(_BYTE *)(v7 + 1839);
      v8 = (uint8_t *)&players_197F98[v6] + k;
      if ( *(char *)(v8 + 1839) > 0 )
        --*(_BYTE *)(v8 + 1839);
      v9 = players_197F98;
      v10 = v6 + (uint8_t *)&players_197F98[k];
      if ( !*(_BYTE *)(v10 + 1839) && *(_BYTE *)(v10 + 1575) == 3 )
      {
        *(_BYTE *)(v10 + 1575) = 0;
        v9[v6].foreignPolicies[k] = 0;
      }
    }
  }
  for ( m = 0; m < numPlayers_199998; ++m )
  {
    v12 = m;
    while ( ++v12 < numPlayers_199998 )
    {
      v13 = 3753 * m + (uint8_t*)players_197F98 + v12;
      if ( *(char *)(v13 + 1575) >= 4 )
      {
        if ( *(_BYTE *)(v13 + 1815) < 0xFAu )
          ++*(_BYTE *)(v13 + 1815);
        v14 = m + (uint8_t *)&players_197F98[v12];
        if ( *(_BYTE *)(v14 + 1815) < 0xFAu )
          ++*(_BYTE *)(v14 + 1815);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
}


//----- (00050AD1) --------------------------------------------------------
int sub_50AD1()
{
  int result; // eax
  int16_t i; // bx
  int v3; // edx

  for ( result = 0; (int16_t)result < numPlayers_199998; ++result )
  {
    for ( i = 0; i < numPlayers_199998; ++i )
    {
      if ( (_WORD)result != i )
      {
        if ( players_197F98[(int16_t)result].unknown1679[i] > 120 )
          players_197F98[(int16_t)result].unknown1679[i] = 120;
        v3 = (uint8_t *)&players_197F98[(int16_t)result] + 2 * i;
        if ( *(int16_t *)(v3 + 1679) < -200 )
          *(_WORD *)(v3 + 1679) = -200;
      }
    }
  }
  return result;
}


//----- (00050B57) --------------------------------------------------------
void sub_50B57()
{
  int16_t i; // si
  int16_t j; // di
  type_player *v2; // ebx
  _BYTE *v3; // eax
  char *v4; // edx
  int16_t v5; // dx
  type_player *v6; // ebx
  int v7; // eax
  int v8; // eax
  int16_t v9; // bx
  type_player *v10; // edx
  int v11; // eax
  type_player *v12; // [esp+8h] [ebp-10h]
  type_player *v13; // [esp+14h] [ebp-4h]

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    if ( players_197F98[i].objective == 100 )
    {
      for ( j = 0; j < numPlayers_199998; ++j )
      {
        v2 = &players_197F98[i];
        v3 = &((_BYTE *)v2)[j];
        if ( v3[1412] == 1 )
        {
          v12 = &players_197F98[j];
          v4 = (char *)((uint8_t*)v12 + i);
          if ( v3[1551] )
          {
            if ( (((int)(uint8_t)v2->unknown1420[0] >> j) & 1) != 0 )
            {
              if ( v2->objective == 100 && v12->objective == 100 )
              {
                if ( word_19A0E2 != 3 )
                {
                  if ( v4[1559] < 0 && v4[1575] < 4 )
                    v4[1623] = v12->personality + 7;
                  else
                    players_197F98[j].unknown1623[i] = players_197F98[j].personality + 13;
                }
              }
              else
              {
                AddRelationEvent_4E3B5(-10000, i, j, 18, 0, 0);
              }
            }
          }
          else
          {
            v3[1551] = 1;
            v3[1575] = 0;
            v4[1575] = 0;
            if ( v2->personality == 4 && v3[1831] == 1 )
              v5 = 6;
            else
              v5 = players_197F98[i].personality;
            v6 = players_197F98;
            v7 = j + (uint8_t *)&players_197F98[i];
            *(_BYTE *)(v7 + 1839) += 2 * LOBYTE(word_18105C[v5]);
            v8 = ((int)(intptr_t)v6) + 3753 * j;
            if ( *(_BYTE *)(v8 + 39) == 4 && *(_BYTE *)(i + v8 + 1831) == 1 )
              v9 = 6;
            else
              v9 = players_197F98[j].personality;
            v13 = players_197F98;
            v10 = &players_197F98[j];
            v11 = ((int)(intptr_t)v10) + i;
            *(_BYTE *)(v11 + 1839) += 2 * LOBYTE(word_18105C[v9]);
            if ( v13[i].objective == 100 && v10->objective == 100 )
            {
              if ( word_19A0E2 != 3 )
                *(_BYTE *)(v11 + 1623) = v10->personality + 1;
            }
            else
            {
              AddRelationEvent_4E3B5(-10000, i, j, 17, 0, 0);
            }
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
}


//----- (00050DAC) --------------------------------------------------------
void sub_50DAC()
{
  int16_t i; // bx
  int16_t j; // dx
  type_player *v2; // edi
  int v3; // ecx
  int v7; // ecx
  int v8; // ecx

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = &players_197F98[i];
      if ( v2->foreignPolicies[j] != 6 )
      {
        v3 = ((int)(intptr_t)v2) + 2 * j;
        if ( *(int16_t *)(v3 + 1679) < 0 )
          *(_WORD *)(v3 + 1679) += Random_1247A0(5u);
        if ( players_197F98[i].unknown1679[j] < 50 )
          players_197F98[i].unknown1679[j] += Random_1247A0(5u);
        if ( players_197F98[i].unknown1695[j] < 0 )
          players_197F98[i].unknown1695[j] += Random_1247A0(5u);
        if ( players_197F98[i].unknown1695[j] < 50 )
          players_197F98[i].unknown1695[j] += Random_1247A0(5u);
        v7 = 2 * j + (uint8_t *)&players_197F98[i];
        if ( *(int16_t *)(v7 + 1711) < 0 )
          *(_WORD *)(v7 + 1711) += Random_1247A0(5u);
        v8 = (uint8_t *)&players_197F98[i] + 2 * j;
        if ( *(int16_t *)(v8 + 1711) < 50 )
          *(_WORD *)(v8 + 1711) += Random_1247A0(5u);
        if ( players_197F98[i].unknown1727[j] < 0 )
          players_197F98[i].unknown1727[j] += Random_1247A0(5u);
        if ( players_197F98[i].unknown1727[j] < 50 )
          players_197F98[i].unknown1727[j] += Random_1247A0(5u);
        if ( players_197F98[i].unknown1727[j] < -200 )
          players_197F98[i].unknown1727[j] = -200;
        if ( players_197F98[i].unknown1727[j] > 200 )
          players_197F98[i].unknown1727[j] = 200;
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAC je epilog funkce */
}


//----- (00050FDF) --------------------------------------------------------
int GetPlayerRelation_50FDF( int a1, int a2)
{
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // eax

  if ( word_19A0E2 == 3 )
    return 0;
  v6 = 3753 * a1 + (uint8_t*)players_197F98;
  v5 = v6 + 2 * a2;
  LOWORD(v6) = *(_WORD *)(v5 + 1679);
  if ( (int16_t)v6 > *(int16_t *)(v5 + 1695) )
    LOWORD(v6) = *(_WORD *)(v5 + 1695);
  v7 = (uint8_t *)&players_197F98[a1] + 2 * a2;
  if ( (int16_t)v6 > *(int16_t *)(v7 + 1711) )
    LOWORD(v6) = *(_WORD *)(v7 + 1711);
  v8 = 2 * a2 + (uint8_t *)&players_197F98[a1];
  if ( (int16_t)v6 > *(int16_t *)(v8 + 1727) )
    LOWORD(v6) = *(_WORD *)(v8 + 1727);
  return v6;
}


//----- (00051078) --------------------------------------------------------
void DeclareWar_51078( int a1, int a2)
{
  type_player *v4; // eax
  int v5; // eax
  type_player *v6; // eax
  int v7; // eax
  char *v8; // eax
  int v9; // edx
  int v10; // eax
  type_player *v11; // edx
  type_player *v12; // edx
  type_player *v13; // ebx
  int v14; // edx
  int v15; // ecx
  type_player *v16; // edi
  type_player *v17; // esi
  int v18; // ebx
  _BYTE *v19; // ebx
  int v20; // [esp+0h] [ebp-24h]
  int v21; // [esp+4h] [ebp-20h]
  int v22; // [esp+8h] [ebp-1Ch]
  int v23; // [esp+Ch] [ebp-18h]
  type_player *v24; // [esp+Ch] [ebp-18h]
  int v25; // [esp+10h] [ebp-14h]
  int v26; // [esp+18h] [ebp-Ch]
  int v27; // [esp+1Ch] [ebp-8h]
  char v28; // [esp+20h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = &players_197F98[a1];
  if ( v4->objective == 100 )
  {
    v5 = a2 + ((int)(intptr_t)v4);
    if ( !*(_BYTE *)(v5 + 1551) )
      *(_BYTE *)(v5 + 1551) = 1;
  }
  v6 = &players_197F98[a2];
  if ( v6->objective == 100 )
  {
    v7 = a1 + ((int)(intptr_t)v6);
    if ( !*(_BYTE *)(v7 + 1551) )
      *(_BYTE *)(v7 + 1551) = 1;
  }
  if ( a1 < numPlayers_199998 && a2 < numPlayers_199998 )
  {
    v27 = 3753 * a1;
    v25 = v27 + (uint8_t*)players_197F98;
    v8 = (char *)(a2 + v27 + (uint8_t*)players_197F98);
    if ( v8[1575] < 4 )
    {
      v26 = 3753 * a2;
      v20 = v26 + (uint8_t*)players_197F98;
      v8[1823] = 0;
      v21 = a1 + v20;
      *(_BYTE *)(v21 + 1823) = 0;
      v22 = 2 * a2 + v25;
      *(_WORD *)(v22 + 1775) = 0;
      v23 = 2 * a1 + v20;
      *(_WORD *)(v23 + 1775) = 0;
      *(_WORD *)(v22 + 1791) = 0;
      *(_WORD *)(v23 + 1791) = 0;
      v8[1807] = 0;
      *(_BYTE *)(v21 + 1807) = 0;
      CancelTradeTreaty_519AC(a1, a2);
      CancelResearchTreaty_5175B(a1, a2);
      CancelTribute_51C02(a1, a2);
      BreakTreaty_5138E(a1, a2);
      v9 = v26 + (uint8_t*)players_197F98;
      players_197F98[a1].baseRelations[a2] -= 10;
      *(_BYTE *)(a1 + v9 + 1567) -= 10;
      v28 = -75 - Random_1247A0(0x19u);
      v24 = players_197F98;
      v10 = v27 + (uint8_t*)players_197F98;
      *(_BYTE *)(a2 + v10 + 1559) = v28;
      *(_BYTE *)((uint8_t*)v24 + v26 + a1 + 1559) = *(_BYTE *)(a2 + v10 + 1559);
      if ( *(_BYTE *)(v10 + 40) == 100 || (v11 = players_197F98, players_197F98[a2].objective == 100) )
      {
        if ( (uint8_t)difficulty_199CB0 >= 3u )
        {
          v13 = players_197F98;
          players_197F98[a1].foreignPolicies[a2] = 6;
          v13[a2].foreignPolicies[a1] = 6;
        }
        else
        {
          v12 = players_197F98;
          players_197F98[a1].foreignPolicies[a2] = 5;
          v12[a2].foreignPolicies[a1] = 5;
        }
      }
      else
      {
        players_197F98[a1].foreignPolicies[a2] = 4;
        v11[a2].foreignPolicies[a1] = 4;
      }
      v14 = a1;
      v15 = a2;
      v16 = &players_197F98[a1];
      v17 = &players_197F98[a2];
      v18 = ((int)(intptr_t)v17) + 2 * v14;
      v16->unknown1679[v15] = -200;
      *(_WORD *)(v18 + 1679) = -200;
      v16->unknown1695[v15] = -200;
      *(_WORD *)(v18 + 1695) = -200;
      v16->unknown1711[v15] = -200;
      *(_WORD *)(v18 + 1711) = -200;
      v16->unknown1727[v15] = -130;
      *(_WORD *)(v18 + 1727) = -130;
      v19 = (_BYTE *)((uint8_t*)v16 + v15);
      v19[2020] = -1;
      *(_BYTE *)((uint8_t*)v17 + v14 + 2020) = -1;
      v19[1815] = 0;
      v17->unknown1815[v14] = 0;
      v19[1839] = 0;
      v17->unknown1839[v14] = 0;
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}


//----- (0005138E) --------------------------------------------------------
static void LoseReputation(type_player *judge, int player, int victim, int policy)
{
  judge->unknown2030[player] -= judge->personality == 4 ? 20 : 10;
  judge->unknown2038[player] = victim;
  judge->unknown2046[player] = policy;
}

/* the player breaks the treaty with the other player */
void BreakTreaty_5138E(int playerId, int otherId)
{
  int player = (int16_t)playerId;
  int other = (int16_t)otherId;
  type_player *p = &players_197F98[player];
  type_player *q = &players_197F98[other];
  int policy;
  int penalty = 0;
  int i;

  if ( other >= numPlayers_199998 || player >= numPlayers_199998 )
    return;
  policy = p->foreignPolicies[other];
  if ( !policy || q->foreignPolicies[player] >= 4 )
    return;
  q->unknown1831[player] = 1;
  ++q->unknown1823[player];
  q->unknown1759[player] = q->foreignPolicies[player];
  p->unknown1839[other] = 0;
  q->unknown1839[player] = 0;
  if ( policy == 1 )
    penalty = -20;
  if ( policy == 2 || policy == 3 )
    penalty = -40;
  if ( p->personality == 4 )
    penalty *= 3;
  p->unknown1751[other] -= penalty;
  for ( i = 0; i < numPlayers_199998; ++i )
    if ( i != player && i != other && !players_197F98[i].eliminated && (p->playerContacts[i] == 1 || q->playerContacts[i] == 1) )
      LoseReputation(&players_197F98[i], player, other, policy);
  LoseReputation(q, player, other, policy);
  if ( policy == 2 )
  {
    if ( p->baseRelations[other] - penalty >= -100 )
      p->baseRelations[other] -= penalty;
    else
      p->baseRelations[other] = -100;
    if ( p->baseRelations[other] < -100 )
      p->baseRelations[other] = -100;
    q->baseRelations[player] = p->baseRelations[other];
  }
  if ( penalty )
  {
    p->unknown1863[other] = policy;
    q->unknown1863[player] = policy;
  }
  p->foreignPolicies[other] = 0;
  q->foreignPolicies[player] = 0;
  p->unknown2020[other] = 0;
  q->unknown2020[player] = 0;
  if ( p->playerRelations[other] < -100 )
    p->playerRelations[other] = -100;
  q->playerRelations[player] = p->playerRelations[other];
  p->unknown1679[other] = q->unknown1679[player] = -200;
  p->unknown1695[other] = q->unknown1695[player] = -200;
  p->unknown1711[other] = q->unknown1711[player] = -200;
  p->unknown1727[other] = q->unknown1727[player] = -200;
}


//----- (0005175B) --------------------------------------------------------
void CancelResearchTreaty_5175B( int a1, int a2)
{
  int v4; // edx
  int v5; // eax
  type_player *v6; // edi
  _BYTE *v7; // eax
  _BYTE *v8; // edx
  int16_t v9; // dx
  int16_t v10; // dx
  int v11; // eax
  int v12; // eax
  int16_t v13; // cx
  int v14; // eax
  int v15; // eax
  int16_t i; // ax
  int v17; // [esp+4h] [ebp-14h]
  int16_t v18; // [esp+14h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a2 < numPlayers_199998 && a1 < numPlayers_199998 )
  {
    v4 = a1;
    v5 = a2 + (uint8_t *)&players_197F98[a1];
    if ( *(_BYTE *)(v5 + 1591) )
    {
      players_197F98[a2].unknown1759[v4] = 8;
      v18 = *(uint8_t *)(v5 + 1591);
      if ( *(char *)(v5 + 1559) < -100 )
        *(_BYTE *)(v5 + 1559) = -100;
      v6 = &players_197F98[a1];
      v7 = (_BYTE *)((uint8_t*)v6 + a2);
      v8 = (_BYTE *)(a1 + (uint8_t *)&players_197F98[a2]);
      v8[1559] = v7[1559];
      v7[1591] = 0;
      v8[1591] = 0;
      v7[2020] = 0;
      v8[2020] = 0;
      if ( (char)v8[1575] < 4 && v18 == 1 )
      {
        if ( v6->personality == 4 )
          v7[1751] -= 15;
        else
          v7[1751] -= 5;
        v9 = Random_1247A0(0x14u);
        v10 = Random_1247A0(0x14u) + v9;
        v11 = (uint8_t *)&players_197F98[a1] + a2;
        if ( *(char *)(v11 + 1559) - v10 >= -100 )
          *(_BYTE *)(v11 + 1559) -= v10;
        else
          *(_BYTE *)(v11 + 1559) = -100;
        v12 = a2 + (uint8_t *)&players_197F98[a1];
        if ( *(char *)(v12 + 1559) < -100 )
          *(_BYTE *)(v12 + 1559) = -100;
        v17 = a1;
        players_197F98[a2].playerRelations[a1] = (uint8_t)players_197F98[v17].playerRelations[a2];
        v13 = Random_1247A0(0x14u);
        v14 = a2 + (uint8_t*)&players_197F98[v17];
        if ( *(char *)(v14 + 1567) - v13 >= -100 )
          *(_BYTE *)(v14 + 1567) -= v13;
        else
          *(_BYTE *)(v14 + 1567) = -100;
        v15 = a2 + (uint8_t *)&players_197F98[a1];
        players_197F98[a2].baseRelations[a1] = *(_BYTE *)(v15 + 1567);
        *(_BYTE *)(v15 + 1863) = 8;
        for ( i = 0; i < numPlayers_199998; ++i )
        {
          if ( i != a1 && i != a2 )
            players_197F98[a1].unknown1751[i] -= 5;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}


//----- (000519AC) --------------------------------------------------------
void CancelTradeTreaty_519AC( int a1, int a2)
{
  int v4; // eax
  type_player *v5; // edi
  _BYTE *v6; // eax
  _BYTE *v7; // edx
  int16_t v8; // dx
  int16_t v9; // dx
  int v10; // eax
  int v11; // eax
  int16_t v12; // cx
  int v13; // eax
  int v14; // eax
  int16_t i; // dx
  int v16; // [esp+14h] [ebp-8h]
  int16_t v17; // [esp+18h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  if ( a2 < numPlayers_199998 && a1 < numPlayers_199998 )
  {
    v16 = a1;
    v4 = a2 + (uint8_t *)&players_197F98[a1];
    if ( *(_BYTE *)(v4 + 1583) )
    {
      players_197F98[a2].unknown1759[v16] = 7;
      v17 = *(uint8_t *)(v4 + 1583);
      if ( *(char *)(v4 + 1559) < -100 )
        *(_BYTE *)(v4 + 1559) = -100;
      v5 = &players_197F98[a1];
      v6 = (_BYTE *)((uint8_t*)v5 + a2);
      v7 = (_BYTE *)(a1 + 3753 * a2 + (uint8_t*)players_197F98);
      v7[1559] = v6[1559];
      v6[1583] = 0;
      v7[1583] = 0;
      v6[2020] = 0;
      v7[2020] = 0;
      if ( (char)v7[1575] < 4 && v17 == 1 )
      {
        if ( v5->personality == 4 )
          v6[1751] -= 15;
        else
          v6[1751] -= 5;
        v8 = Random_1247A0(0x14u);
        v9 = Random_1247A0(0x14u) + v8;
        v10 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
        if ( *(char *)(v10 + 1559) - v9 >= -100 )
          *(_BYTE *)(v10 + 1559) -= v9;
        else
          *(_BYTE *)(v10 + 1559) = -100;
        v11 = (uint8_t *)&players_197F98[a1] + a2;
        if ( *(char *)(v11 + 1559) < -100 )
          *(_BYTE *)(v11 + 1559) = -100;
        players_197F98[a2].playerRelations[a1] = (uint8_t)players_197F98[a1].playerRelations[a2];
        v12 = Random_1247A0(0x14u);
        v13 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
        if ( *(char *)(v13 + 1567) - v12 >= -100 )
          *(_BYTE *)(v13 + 1567) -= v12;
        else
          *(_BYTE *)(v13 + 1567) = -100;
        v14 = a2 + (uint8_t *)&players_197F98[a1];
        players_197F98[a2].baseRelations[a1] = *(_BYTE *)(v14 + 1567);
        *(_BYTE *)(v14 + 1863) = 7;
        for ( i = 0; i < numPlayers_199998; ++i )
        {
          if ( i != a1 && i != a2 )
            players_197F98[a1].unknown1751[i] -= 5;
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}


//----- (00051C02) --------------------------------------------------------
void CancelTribute_51C02( int a1, int a2)
{
  type_player *v4; // edx
  int v5; // eax
  type_player *v6; // edi
  _BYTE *v7; // eax
  _BYTE *v8; // edx
  int16_t v9; // dx
  int16_t v10; // dx
  int v11; // eax
  int v12; // eax
  type_player *v13; // [esp+4h] [ebp-14h]
  int16_t v14; // [esp+14h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  if ( a2 < numPlayers_199998 && a1 < numPlayers_199998 )
  {
    v4 = &players_197F98[a1];
    if ( ((int)(intptr_t)v4) != -1599 )
    {
      ++players_197F98[a2].unknown1823[a1];
      v14 = v4->tributes[a2];
      v5 = ((int)(intptr_t)v4) + a2;
      if ( *(char *)(v5 + 1559) < -100 )
        *(_BYTE *)(v5 + 1559) = -100;
      v6 = &players_197F98[a1];
      v7 = (_BYTE *)((uint8_t*)v6 + a2);
      v8 = (_BYTE *)(a1 + (uint8_t *)&players_197F98[a2]);
      v13 = &players_197F98[a2];
      v8[1559] = v7[1559];
      v6->tributes[a2] = 0;
      v13->tributes[a1] = 0;
      v7[2020] = 0;
      v8[2020] = 0;
      if ( (char)v8[1575] < 4 && v14 > 0 )
      {
        if ( v6->personality == 4 )
          v7[1751] -= 20;
        else
          v7[1751] -= 10;
        v9 = Random_1247A0(0x32u);
        v10 = Random_1247A0(0x32u) + v9;
        v11 = a2 + (uint8_t *)&players_197F98[a1];
        if ( *(char *)(v11 + 1559) - v10 >= -100 )
          *(_BYTE *)(v11 + 1559) -= v10;
        else
          *(_BYTE *)(v11 + 1559) = -100;
        v12 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
        if ( *(char *)(v12 + 1559) < -100 )
          *(_BYTE *)(v12 + 1559) = -100;
        players_197F98[a2].playerRelations[a1] = (uint8_t)players_197F98[a1].playerRelations[a2];
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}


//----- (00051DCE) --------------------------------------------------------
int sub_51DCE( int a1, int a2)
{
  int v2; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v2 = 100
     * (*(_DWORD *)((uint8_t *)&players_197F98[a1] + 4 * a2 + 1516) + 1)
     / (*(_DWORD *)((uint8_t *)&players_197F98[a2] + 4 * a1 + 1516) + 1);
  if ( v2 < 100 )
    result = -100 / (v2 + 1);
  else
    result = v2 + 1;
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    return -300;
  return result;
}


//----- (00051E3B) --------------------------------------------------------
int sub_51E3B( int a1, int a2)
{
  int result; // eax
  int v5; // ebx
  int v6; // ebx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( !(uint16_t)sub_DCAEE(a1) )
    return 300;
  v5 = (int16_t)sub_DCAEE(a2);
  v6 = 100 * (v5 - (int16_t)sub_DCAEE(a1));
  result = v6 / (int16_t)sub_DCAEE(a1);
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    return -300;
  return result;
}


//----- (00051E98) --------------------------------------------------------
int sub_51E98( int a1, int a2)
{
  type_player *v2; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = &players_197F98[a1];
  if ( !(uint16_t)v2->totalPop )
    return 300;
  result = 100 * (v2->totalPop - players_197F98[a2].totalPop) / v2->totalPop;
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    result = -300;
  if ( result )
  {
    if ( result >= 0 )
      return Random_1247A0(result);
    else
      return -Random_1247A0(-result);
  }
  return result;
}


//----- (00051F0F) --------------------------------------------------------
int sub_51F0F(int a1, int a2)
{
  int v3; // ebx
  int v4; // ecx
  int v5; // eax
  int v6; // edx
  int v7; // [esp+4h] [ebp-8h]

  v3 = 0;
  v4 = 0;
  v5 = 0;
  v7 = 0;
  while ( v4 < numPlayers_199998 )
  {
    if ( players_197F98[v7].objective != 100 )
    {
      v6 = 3753 * a2;
      if ( (int8_t)players_197F98[a2].foreignPolicies[v4] >= 4 )
        v3 += *(int16_t *)(v6 + (uint8_t*)players_197F98 + v5 + 1775);
    }
    ++v7;
    v5 += 2;
    ++v4;
  }
  /* wave 184: 51F7A - the ratio Hex-Rays lost, clamped to -300..300 */
  if ( v3 < 10 )
    v3 = 10;
  v6 = players_197F98[(int16_t)a1].unknown1775[(int16_t)a2];
  if ( v6 < 10 )
    v6 = 10;
  if ( v6 > v3 )
    v6 = 100 - 100 * v6 / v3;
  else
    v6 = 100 * v3 / v6 - 100;
  if ( v6 > 300 )
    v6 = 300;
  if ( v6 < -300 )
    v6 = -300;
  return v6;   /* wave 184: 51FDE mov eax, ecx */
}


//----- (00051FE5) --------------------------------------------------------
int sub_51FE5( int a1, int a2)
{
  int v2; // ecx
  int v3; // eax
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = (uint8_t *)&players_197F98[a1] + 2 * a2;
  if ( !*(_WORD *)(v3 + 1775) )
    return -300;
  result = 100
         * (players_197F98[a2].unknown1775[v2] - *(int16_t *)(v3 + 1775))
         / *(int16_t *)(v3 + 1775);
  if ( result > 300 )
    result = 300;
  if ( result < -300 )
    return -300;
  return result;
}


//----- (00052049) --------------------------------------------------------
int sub_52049( int a1, int a2, int a3)
{
  type_player *v5; // edx
  int v6; // eax
  int16_t v7; // dx
  int v8; // eax
  int v9; // eax
  int16_t v10; // dx
  int result; // eax
  int v12; // [esp+0h] [ebp-Ch]
  type_player *v13; // [esp+4h] [ebp-8h]
  type_player *v14; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  v12 = a1;
  v13 = players_197F98;
  v5 = &players_197F98[a1];
  v5->tributes[a2] = a3;
  v6 = ((int)(intptr_t)v5) + a2;
  *(_BYTE *)(v6 + 1823) = 0;
  v13[a2].unknown1823[v12] = 0;
  if ( v5->personality == 4 && *(_BYTE *)(v6 + 1831) == 1 )
    v7 = 6;
  else
    v7 = players_197F98[a1].personality;
  v14 = players_197F98;
  v8 = a2 + (uint8_t *)&players_197F98[a1];
  *(_BYTE *)(v8 + 1839) += 2 * LOBYTE(word_18105C[v7]);
  v9 = ((int)(intptr_t)v14) + 3753 * a2;
  if ( *(_BYTE *)(v9 + 39) == 4 && *(_BYTE *)(a1 + v9 + 1831) == 1 )
    v10 = 6;
  else
    v10 = players_197F98[a2].personality;
  result = a1;
  players_197F98[a2].unknown1839[a1] += 2 * LOBYTE(word_18105C[v10]);
  return result;
}


//----- (00052150) --------------------------------------------------------
void SignResearchTreaty_52150( int a1, int a2)
{
  type_player *v4; // eax
  int16_t v5; // cx
  type_player *v6; // edi
  int v7; // eax
  int v8; // eax
  type_player *v9; // edi
  int16_t v10; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = &players_197F98[a1];
  if ( v4->personality == 4 && v4->unknown1831[a2] == 1 )
    v5 = 6;
  else
    v5 = players_197F98[a1].personality;
  v6 = players_197F98;
  v7 = a2 + (uint8_t *)&players_197F98[a1];
  *(_BYTE *)(v7 + 1839) += LOBYTE(word_18105C[v5]);
  v8 = ((int)(intptr_t)v6) + 3753 * a2;
  if ( *(_BYTE *)(v8 + 39) == 4 && *(_BYTE *)(a1 + v8 + 1831) == 1 )
    v10 = 6;
  else
    v10 = players_197F98[a2].personality;
  v9 = players_197F98;
  players_197F98[a2].unknown1839[a1] += LOBYTE(word_18105C[v10]);
  StartResearchTreaty_101F82((type_player *)((uint8_t*)v9 + 3753 * a1), a2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}


//----- (0005223F) --------------------------------------------------------
void SignTradeTreaty_5223F( int a1, int a2)
{
  type_player *v4; // eax
  int16_t v5; // cx
  type_player *v6; // edi
  int v7; // eax
  int v8; // eax
  type_player *v9; // edi
  int16_t v10; // [esp+8h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v4 = &players_197F98[a1];
  if ( v4->personality == 4 && v4->unknown1831[a2] == 1 )
    v5 = 6;
  else
    v5 = players_197F98[a1].personality;
  v6 = players_197F98;
  v7 = a2 + (uint8_t *)&players_197F98[a1];
  *(_BYTE *)(v7 + 1839) += LOBYTE(word_18105C[v5]);
  v8 = ((int)(intptr_t)v6) + 3753 * a2;
  if ( *(_BYTE *)(v8 + 39) == 4 && *(_BYTE *)(a1 + v8 + 1831) == 1 )
    v10 = 6;
  else
    v10 = players_197F98[a2].personality;
  v9 = players_197F98;
  players_197F98[a2].unknown1839[a1] += LOBYTE(word_18105C[v10]);
  StartTradeTreaty_101EE3((type_player *)((uint8_t*)v9 + 3753 * a1), a2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}


//----- (0005232E) --------------------------------------------------------
int sub_5232E( int a1, int a2, int a3)
{
  type_player *v4; // esi
  type_player *v5; // edi
  _BYTE *v6; // eax
  int v7; // esi
  int16_t v8; // si
  type_player *v9; // eax
  int result; // eax
  int16_t v11; // di
  int v12; // kr00_4
  int v13; // ebx
  int v14; // [esp+0h] [ebp-14h]
  type_player *v15; // [esp+4h] [ebp-10h]
  type_player *v16; // [esp+8h] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v14 = a1;
  v4 = players_197F98;
  v5 = &players_197F98[a1];
  v6 = (_BYTE *)((uint8_t*)v5 + a2);
  v6[1575] = a3;
  v7 = v14 + 3753 * a2 + ((int)(intptr_t)v4);
  *(_BYTE *)(v7 + 1575) = a3;
  v6[1823] = 0;
  *(_BYTE *)(v7 + 1823) = 0;
  if ( v5->personality == 4 && v6[1831] == 1 )
    v8 = 6;
  else
    v8 = players_197F98[a1].personality;
  v9 = &players_197F98[a2];
  if ( v9->personality == 4 && (result = a1 + ((int)(intptr_t)v9), *(_BYTE *)(result + 1831) == 1) )
  {
    v11 = 6;
  }
  else
  {
    result = (uint8_t*)players_197F98;
    v11 = players_197F98[a2].personality;
  }
  if ( a3 == 1 )
  {
    v15 = players_197F98;
    v12 = word_18105C[v8];
    players_197F98[a1].unknown1839[a2] += v12 / 2 + v12;
    v13 = a1 + 3753 * a2 + ((int)(intptr_t)v15);
    result = word_18105C[v11] / 2 + word_18105C[v11] + *(char *)(v13 + 1839);
    *(_BYTE *)(v13 + 1839) = result;
  }
  else if ( a3 == 2 )
  {
    v16 = players_197F98;
    players_197F98[a1].unknown1839[a2] += 2 * LOBYTE(word_18105C[v8]);
    result = a1 + 3753 * a2 + ((int)(intptr_t)v16);
    *(_BYTE *)(result + 1839) += 2 * LOBYTE(word_18105C[v11]);
  }
  return result;
}


//----- (000524C3) --------------------------------------------------------
int LowerRelations_524C3( int a1, int a2)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = 3753 * a1 + (uint8_t*)players_197F98;
  players_197F98[a1].unknown1695[a2] -= 10;
  players_197F98[a1].unknown1679[a2] -= 10;
  players_197F98[a1].unknown1711[a2] -= 10;
  players_197F98[a1].unknown1727[a2] -= 10;
  return result;
}


//----- (000524FB) --------------------------------------------------------
void MakePeace_524FB( int a1, int a2)
{
  int v3; // ecx
  int v4; // eax
  type_player *v5; // esi
  type_player *v6; // ecx
  int v7; // esi
  type_player *v8; // edi
  type_player *v9; // edx

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  v4 = a2 + (uint8_t *)&players_197F98[a1];
  v5 = &players_197F98[a2];
  *(_BYTE *)(v4 + 1575) = 3;
  v5->foreignPolicies[v3] = 3;
  *(_BYTE *)(v4 + 1559) += 50;
  if ( *(char *)(v4 + 1559) > 0 )
    *(_BYTE *)(v4 + 1559) = 0;
  v6 = players_197F98;
  players_197F98[a2].playerRelations[a1] = (uint8_t)players_197F98[a1].playerRelations[a2];
  v7 = a2;
  v6[a1].unknown1839[a2] = 30;
  v8 = &players_197F98[a2];
  v9 = &players_197F98[a1];
  v8->unknown1839[a1] = 30;
  v9->unknown1823[v7] = 0;
  v8->unknown1823[a1] = 0;
  v9->unknown1775[v7] = 0;
  v8->unknown1775[a1] = 0;
  v9->unknown1791[v7] = 0;
  v8->unknown1791[a1] = 0;
  v8->unknown1807[a1] = 0;
  v9->unknown1807[v7] = 0;
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4FE0B je epilog funkce */
}


//----- (00052602) --------------------------------------------------------
void sub_52602()
{
  int16_t i; // dx
  int16_t j; // bx
  type_player *v2; // esi
  _BYTE *v3; // eax

  for ( i = 0; i < numPlayers_199998; ++i )
  {
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      v2 = &players_197F98[i];
      v3 = (_BYTE *)((uint8_t*)v2 + j);
      if ( !v3[1412] )
      {
        v2->unknown1695[j] = 0;
        v3[1583] = 0;
        v3[1591] = 0;
      }
    }
  }
}


//----- (0005265E) --------------------------------------------------------
int CanProposeTreaty_5265E( int a1, int a2, unsigned int a3)
{
  char *v3; // eax
  _BOOL1 v4; // zf

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = (char *)(a2 + 3753 * a1 + (uint8_t*)players_197F98);
  if ( v3[1575] == a3 )
    return 0;
  if ( a3 < 3u )
  {
    if ( !a3 )
      return 1;
    if ( a3 > 1u )
      return v3[1575] == 1;
    if ( v3[1575] < 4 )
    {
      v4 = v3[1575] == 2;
      return !v4;
    }
    return 0;
  }
  if ( a3 <= 3u )
    return v3[1575] >= 4;
  if ( a3 < 7u )
    return 1;
  if ( a3 > 7u )
  {
    if ( a3 != 8 )
      return 1;
    if ( v3[1575] < 4 )
    {
      v4 = v3[1591] == 1;
      return !v4;
    }
    return 0;
  }
  if ( v3[1575] >= 4 )
    return 0;
  v4 = v3[1583] == 1;
  return !v4;
}


//----- (0005272D) --------------------------------------------------------
int sub_5272D(
        int a1, int a2, unsigned int a3,
        _WORD *a4,
        _WORD *a5,
        _WORD *a6,
        _WORD *a7,
        _WORD *a8,
        _WORD *a9)
{
  type_player *v11; // eax
  int v12; // eax
  int16_t v13; // ax
  type_player *v14; // eax
  int v15; // eax
  int v16; // edx
  int v17; // edx
  int v18; // eax
  int v19; // eax
  int v20; // edx
  int v21; // eax
  int v22; // edx
  type_player *v23; // eax
  int v24; // eax
  int v25; // edx
  type_player *v26; // eax
  int v27; // ecx
  int v28; // ebx
  int v29; // eax
  int v30; // ebx
  int16_t v31; // ax
  int16_t v32; // ax
  int16_t v33; // ax
  type_player *v34; // eax
  int16_t v36; // [esp+0h] [ebp-40h]
  int v37; // [esp+18h] [ebp-28h]
  int v38; // [esp+24h] [ebp-1Ch]
  int16_t v39; // [esp+38h] [ebp-8h]
  int v40; // [esp+3Ch] [ebp-4h]

  a1 = (int16_t)a1;   /* eax spilled to var_40 (word ptr): read as a word */
  v36 = a1;   /* wave 181: v36 saved by the prologue (push eax) */
  v40 = 0;
  v39 = 4;
  *a5 = 0;
  if ( a3 < 3u )
  {
    if ( !a3 )
      return v40;
    if ( a3 > 1u )
    {
      v40 = sub_53146(v36, a2, (int16_t)(players_197F98[v36].unknown1751[a2] + 125), 0);
      if ( players_197F98[v36].playerRelations[a2] < 50 )
        v40 = 0;
      switch ( (int16_t)v40 )
      {
        case 0:
          if ( Random_1247A0(4u) == 1 && players_197F98[v36].unknown1759[a2] )
            goto LABEL_12;
          if ( Random_1247A0(4u) == 1 )
          {
            v14 = &players_197F98[v36];
            if ( v14->personality == 4 )
            {
              if ( v14->unknown1831[a2] )
                goto LABEL_16;
            }
          }
          if ( Random_1247A0(4u) != 1 )
            goto LABEL_55;
          v15 = 3753 * v36;
          v16 = (uint8_t*)players_197F98;
LABEL_53:
          v17 = v15 + v16;
          v18 = a2;
          goto LABEL_54;
        case 1:
          goto LABEL_60;
        case 2:
          v39 = 8;
LABEL_60:
          if ( Random_1247A0(4u) != 1 || (uint16_t)sub_4F93B(v36, a2, v39, 0, 1, 1, 0) != 1 )
            goto LABEL_35;
          if ( !byte_19B584 )
            goto LABEL_29;
          *a5 = 3;
          *a9 = byte_19B584;
          v13 = v36;
          break;
        case 3:
          if ( Random_1247A0(4u) == 1 && players_197F98[a2].unknown1767[v36] )
            goto LABEL_41;
          *a4 = 132;
          return v40;
        default:
          return v40;
      }
    }
    else
    {
      v40 = sub_53146(v36, a2, 75, 0);
      switch ( (int16_t)v40 )
      {
        case 0:
          if ( Random_1247A0(4u) == 1 && players_197F98[v36].unknown1759[a2] )
            goto LABEL_12;
          if ( Random_1247A0(4u) == 1 )
          {
            v11 = &players_197F98[v36];
            if ( v11->personality == 4 )
            {
              if ( v11->unknown1831[a2] )
                goto LABEL_16;
            }
          }
          if ( Random_1247A0(4u) == 1 && players_197F98[v36].unknown2030[a2] )
            goto LABEL_19;
          if ( Random_1247A0(4u) == 1 )
          {
            v12 = (uint8_t *)&players_197F98[v36] + a2;
            if ( *(_BYTE *)(v12 + 1743) )
              goto LABEL_22;
          }
          goto LABEL_58;
        case 1:
          goto LABEL_24;
        case 2:
          v39 = 8;
LABEL_24:
          if ( Random_1247A0(2u) != 1 || (uint16_t)sub_4F93B(v36, a2, v39, 0, 1, 1, 0) != 1 )
            goto LABEL_35;
          if ( !byte_19B584 )
            goto LABEL_29;
          *a5 = 3;
          *a9 = byte_19B584;
          v13 = v36;
          break;
        case 3:
          if ( Random_1247A0(3u) == 1 && players_197F98[v36].foreignPolicies[a2] == 2 )
            goto LABEL_38;
          if ( Random_1247A0(4u) == 1 && players_197F98[a2].unknown1767[v36] )
            goto LABEL_41;
          *a4 = 131;
          return v40;
        default:
          return v40;
      }
    }
    goto LABEL_28;
  }
  if ( a3 <= 3u )
  {
    v37 = a2;
    v27 = 100 - 25 * (int16_t)sub_50028(v36, a2);
    v28 = (int16_t)sub_50028(a2, v36);
    v29 = sub_500CF(v36, a2);   /* wave 184: the result was dropped */
    v30 = (v29 - 100) / 2 + v27 + 25 * v28;
    v31 = sub_DBDB8(v36, a2);   /* wave 184: the result was dropped */
    LOWORD(v30) = 100 * v31 + v30;
    v32 = sub_DBDB8(a2, v36);   /* wave 184: the result was dropped */
    v38 = v36;
    LOWORD(v30) = v30
                - 50 * v32
                - players_197F98[v38].unknown2030[v37]
                - players_197F98[v38].unknown1751[v37];
    v33 = sub_51F0F(v36, a2);   /* wave 184: the result was dropped */
    v40 = sub_53146(
            v36,
            v37,
            (int16_t)(players_197F98[v38].playerRelations[v37]
                    + v30
                    - v33
                    - (players_197F98[v38].unknown1815[v37]
                     - 9)),
            g_orion150 && *Hook150_Eseg(0x23F0CF) == 1 ? 3 : 0);   /* 1.50 052FAD: sub_1E36C9 */
    if ( players_197F98[v38].unknown1815[a2] < 0xAu )
      v40 = 0;
    switch ( (int16_t)v40 )
    {
      case 0:
        if ( Random_1247A0(4u) == 1 && players_197F98[v36].unknown1759[a2] )
          goto LABEL_12;
        if ( Random_1247A0(4u) == 1 )
        {
          v34 = &players_197F98[v36];
          if ( v34->personality == 4 )
          {
            if ( v34->unknown1831[a2] )
              goto LABEL_16;
          }
        }
        if ( Random_1247A0(4u) != 1 )
          goto LABEL_55;
        v16 = 3753 * v36;
        v15 = (uint8_t*)players_197F98;
        goto LABEL_53;
      case 1:
        goto LABEL_113;
      case 2:
        v39 = 8;
LABEL_113:
        if ( (uint16_t)sub_4F93B(v36, a2, v39, 1, 1, 1, 1) != 1 )
          goto LABEL_35;
        if ( !byte_19B584 )
          goto LABEL_29;
        *a5 = 3;
        *a9 = byte_19B584;
        v13 = v36;
        break;
      case 3:
        if ( Random_1247A0(4u) == 1 && players_197F98[a2].unknown1767[v36] )
          goto LABEL_41;
        *a4 = 135;
        return v40;
      default:
        return v40;
    }
LABEL_28:
    *a4 = 170;
    sub_54CC0(v13, a2);
LABEL_29:
    if ( word_19B580 )
    {
      *a5 = 1;
      *a7 = word_19B580;
      *a4 = 170;
      sub_54CC0(v36, a2);
    }
    if ( word_19B582 != -1 )
    {
      *a5 = 2;
      *a8 = word_19B582;
      *a4 = 170;
      sub_54CC0(v36, a2);
    }
    if ( byte_19B587 )
    {
      *a5 = 4;
      *a6 = (uint8_t)byte_19B587;
      *a4 = 170;
      sub_54CC0(v36, a2);
    }
    return v40;
  }
  if ( a3 < 7u )
    return v40;
  if ( a3 > 7u )
  {
    if ( a3 != 8 )
      return v40;
    v24 = sub_53146(v36, a2, 40, g_orion150 && *Hook150_Eseg(0x23F0CF) == 1);   /* 1.50 052DB5: sub_1E36A1 */
    v25 = v36;
    v40 = v24;
    if ( (_WORD)v24 )
    {
      if ( (uint16_t)v24 > 2u )
      {
        if ( (_WORD)v24 != 3 )
          return v40;
        if ( Random_1247A0(3u) != 1 || players_197F98[v25].foreignPolicies[a2] != 2 )
        {
          if ( Random_1247A0(4u) != 1 || !players_197F98[a2].unknown1767[v36] )
          {
            *a4 = 134;
            return v40;
          }
LABEL_41:
          *a4 = 137;
          return v40;
        }
LABEL_38:
        *a4 = 136;
        return v40;
      }
LABEL_35:
      v40 = 0;
LABEL_58:
      *a4 = 138;
      return v40;
    }
    if ( Random_1247A0(4u) != 1 || !*(_BYTE *)(a2 + (uint8_t*)&players_197F98[v25] + 1759) )
    {
      if ( Random_1247A0(4u) != 1
        || (v26 = &players_197F98[v36], v26->personality != 4)
        || !v26->unknown1831[a2] )
      {
        if ( Random_1247A0(4u) != 1 )
          goto LABEL_55;
        v18 = (uint8_t *)&players_197F98[v36];
        v17 = a2;
LABEL_54:
        if ( !*(_BYTE *)(v17 + v18 + 2030) )
        {
LABEL_55:
          if ( Random_1247A0(4u) != 1 )
            goto LABEL_58;
          v19 = 3753 * v36;
          v20 = (uint8_t*)players_197F98;
          goto LABEL_57;
        }
LABEL_19:
        *a4 = 141;
        return v40;
      }
LABEL_16:
      *a4 = 140;
      return v40;
    }
LABEL_12:
    *a4 = 139;
    return v40;
  }
  v21 = sub_53146(v36, a2, 60, g_orion150 && *Hook150_Eseg(0x23F0CF) == 1);   /* 1.50 052C42: sub_1E36B5 */
  v22 = v36;
  v40 = v21;
  if ( (_WORD)v21 )
  {
    if ( (uint16_t)v21 <= 2u )
      return 0;
    if ( (_WORD)v21 != 3 )
      return v40;
    if ( Random_1247A0(3u) != 1 || players_197F98[v22].foreignPolicies[a2] != 2 )
    {
      if ( Random_1247A0(4u) != 1 || !players_197F98[a2].unknown1767[v36] )
      {
        *a4 = 133;
        return v40;
      }
      goto LABEL_41;
    }
    goto LABEL_38;
  }
  if ( Random_1247A0(4u) == 1 && *(_BYTE *)(a2 + (uint8_t*)&players_197F98[v22] + 1759) )
    goto LABEL_12;
  if ( Random_1247A0(4u) == 1 )
  {
    v23 = &players_197F98[v36];
    if ( v23->personality == 4 )
    {
      if ( v23->unknown1831[a2] )
        goto LABEL_16;
    }
  }
  if ( Random_1247A0(4u) == 1 && players_197F98[v36].unknown2030[a2] )
    goto LABEL_19;
  if ( Random_1247A0(4u) != 1 )
    goto LABEL_58;
  v20 = 3753 * v36;
  v19 = (uint8_t*)players_197F98;
LABEL_57:
  v12 = v19 + v20 + a2;
  if ( !*(_BYTE *)(v12 + 1743) )
    goto LABEL_58;
LABEL_22:
  *a4 = *(uint8_t *)(v12 + 1743) + 141;
  return v40;
}


//----- (00053146) --------------------------------------------------------
int sub_53146( int a1, int a2, int a3, int a4)
{
  int v6; // edx
  int v7; // eax
  type_player *v8; // eax
  char *v9; // ebx
  int v10; // eax
  int v11; // edx
  int v12; // edx
  int v13; // edx
  int v14; // edx
  int v15; // edx
  type_player *v16; // eax
  int16_t v17; // ax
  int16_t v18; // bx
  int v20; // [esp+0h] [ebp-18h]
  char *v21; // [esp+Ch] [ebp-Ch]
  int v22; // [esp+10h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  v6 = 3753 * a1 + (uint8_t*)players_197F98;
  v7 = v6 + a2;
  v20 = v6;
  LOWORD(v6) = *(char *)(v7 + 1751);
  v22 = v6;
  LOWORD(v6) = *(char *)(v7 + 1559);
  LOWORD(v7) = *(char *)(v7 + 2030);
  v21 = (char *)(v7 + v6 + v22);
  if ( *(_BYTE *)(v20 + 39) == 4 )
    v21 += v7;
  v8 = &players_197F98[a1];
  if ( v8->personality == 4 && v8->unknown1831[a2] == 1 )
    LOWORD(a3) = a3 - word_180CD8;
  else
    LOWORD(a3) = a3 - word_180CCC[players_197F98[a1].personality];
  v9 = &v21[Random_1247A0(0x64u) - a3];
  switch ( a4 )
  {
    case 0:
      LOWORD(v9) = (uint16_t)players_197F98[a1].unknown1679[a2] + (_WORD)v9;
      break;
    case 1:
      LOWORD(v9) = (uint16_t)players_197F98[a1].unknown1695[a2] + (_WORD)v9;
      break;
    case 2:
      LOWORD(v9) = (uint16_t)players_197F98[a1].unknown1711[a2] + (_WORD)v9;
      break;
    case 3:
      LOWORD(v9) = (uint16_t)players_197F98[a1].unknown1727[a2] + (_WORD)v9;
      break;
    default:
      break;
  }
  LowerRelations_524C3(a1, a2);
  v10 = 2 * a2;
  v11 = 3753 * a1;
  switch ( a4 )
  {
    case 0:
      v12 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v12 + 1679) -= Random_1247A0(0x1Eu) + 20;
      break;
    case 1:
      v13 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v13 + 1695) -= Random_1247A0(0x1Eu) + 20;
      break;
    case 2:
      v14 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v14 + 1711) -= Random_1247A0(0x32u) + 20;
      break;
    case 3:
      v15 = v10 + (uint8_t*)players_197F98 + v11;
      *(_WORD *)(v15 + 1727) -= Random_1247A0(0x32u) + 50;
      break;
    default:
      break;
  }
  v16 = &players_197F98[a2];
  if ( v16->traits[20] )
  {
    LOWORD(v9) = (_WORD)v9 + 50;
  }
  else if ( v16->traits[19] )
  {
    LOWORD(v9) = (_WORD)v9 - 50;
  }
  if ( players_197F98[a2].traits[25] )
    LOWORD(v9) = (_WORD)v9 + 25;
  if ( players_197F98[a2].techs[200] == 3 )
    LOWORD(v9) = (_WORD)v9 + 30;
  v17 = sub_E5E09(a2);
  v18 = v17 + (_WORD)v9;
  if ( v18 < -75 )
    return 0;
  if ( v18 < -50 )
    return 2;
  if ( v18 >= 0 )
    return 3;
  return 1;
}


//----- (000533F4) --------------------------------------------------------
int sub_533F4( int a1, int a2, _WORD *a3)
{
  int v5; // ecx
  unsigned int v6; // edx
  type_player *v7; // ebx
  int result; // eax
  signed int v10; // [esp+4h] [ebp-8h]
  int v11; // [esp+8h] [ebp-4h]
  unsigned int v12; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = a2;
  v11 = sub_51DCE(a2, a1);
  v12 = Random_1247A0(0xC8u) - v11;
  v6 = v12 - 50 * sub_50028(a2, a1);
  v10 = word_180DB8[players_197F98[v5].personality];
  if ( (int)Random_1247A0(0x64u) <= v10 && (int16_t)v6 > 100 )
  {
    DeclareWar_51078(a1, v5);
    *a3 = 155;
  }
  *a3 = (players_197F98[a2].personality == 4) + 153;
  v7 = players_197F98;
  result = (uint8_t *)&players_197F98[a1];
  players_197F98[a1].unknown1831[a2] = 1;
  v7[a2].unknown1831[a1] = 1;
  return result;
}


//----- (000534C9) --------------------------------------------------------
void sub_534C9( int a1, int a2, _WORD *a3)
{
  int v4; // ecx
  int v5; // esi
  unsigned int v6; // edx
  int v7; // eax
  signed int v9; // [esp+4h] [ebp-8h]
  int v10; // [esp+8h] [ebp-4h]
  unsigned int v11; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = a1;
  v10 = sub_51DCE(a2, a1);
  v11 = Random_1247A0(0xC8u) - v10;
  v5 = a2;
  v6 = v11 - 50 * sub_50028(a2, v4);
  v9 = word_180DB8[players_197F98[v5].personality];
  if ( (int)Random_1247A0(0x64u) <= v9 && (int16_t)v6 > 100 )
  {
    v7 = v4 + (uint8_t*)&players_197F98[v5];
    if ( *(_BYTE *)(v7 + 1575) == 1 || *(_BYTE *)(v7 + 1575) == 2 )
    {
      BreakTreaty_5138E(a1, a2);
      *a3 = 159;
    }
  }
  *a3 = 158;
}


//----- (0005356C) --------------------------------------------------------
void sub_5356C( int a1, int a2, _WORD *a3)
{
  int v4; // ecx
  int v5; // esi
  unsigned int v6; // edx
  int v7; // eax
  signed int v9; // [esp+4h] [ebp-8h]
  int v10; // [esp+8h] [ebp-4h]
  unsigned int v11; // [esp+8h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v4 = a1;
  v10 = sub_51DCE(a2, a1);
  v11 = Random_1247A0(0xC8u) - v10;
  v5 = a2;
  v6 = v11 - 50 * sub_50028(a2, v4);
  v9 = word_180DB8[players_197F98[v5].personality];
  if ( (int)Random_1247A0(0x64u) <= v9 && (int16_t)v6 > 100 )
  {
    v7 = v4 + (uint8_t*)&players_197F98[v5];
    if ( *(_BYTE *)(v7 + 1575) == 1 || *(_BYTE *)(v7 + 1575) == 2 )
    {
      BreakTreaty_5138E(a1, a2);
      *a3 = 157;
    }
  }
  *a3 = 156;
}


//----- (0005360F) --------------------------------------------------------
int sub_5360F( int a1, int a2, _WORD *a3)
{
  int v6; // ebx
  int v7; // edx
  unsigned int v8; // edx
  int v9; // eax
  int result; // eax
  signed int v11; // [esp+0h] [ebp-8h]
  unsigned int v12; // [esp+4h] [ebp-4h]

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v6 = a2;
  v7 = sub_51DCE(a2, a1);
  v12 = Random_1247A0(0xC8u) - v7;
  v8 = v12 - 50 * sub_50028(v6, a1);
  v11 = word_180DB8[players_197F98[v6].personality];
  if ( (int)Random_1247A0(0x96u) <= v11 && (int16_t)v8 > 75 )
  {
    DeclareWar_51078(a1, v6);
    *a3 = 173;
  }
  v9 = 3753 * a2;
  LOWORD(v9) = players_197F98[a2].personality == 4;
  result = v9 + 171;
  *a3 = result;
  return result;
}


//----- (000536BC) --------------------------------------------------------
int sub_536BC( int a1, int a2, _WORD *a3)
{
  int result; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  result = (uint8_t *)&players_197F98[a2];
  if ( players_197F98[a2].personality == 4
    && !players_197F98[a1].unknown1831[a2]
    && ((result += a1, *(_BYTE *)(result + 1575) == 1) || *(_BYTE *)(result + 1575) == 2) )
  {
    *a3 = 66;
  }
  else
  {
    *a3 = 160;
  }
  return result;
}


//----- (00053723) --------------------------------------------------------
void sub_53723( int a1, int a2, int a3, int a4, _WORD *a5)
{
  int v7; // ebx
  int v8; // ebx
  int16_t v10; // ax
  int v11; // ecx
  int v12; // ecx
  unsigned int v13; // edx
  int v14; // eax
  int v15; // eax
  int v16; // eax
  int v17; // eax
  int v18; // ebx
  int v19; // eax
  type_player *v20; // [esp+0h] [ebp-20h]
  int v21; // [esp+4h] [ebp-1Ch]
  type_player *v22; // [esp+Ch] [ebp-14h]
  int v23; // [esp+14h] [ebp-Ch]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v20 = players_197F98;
  players_197F98[a2].unknown1767[a1] = a3;
  v7 = 0;
  switch ( a3 )
  {
    case 1:
      *a5 = 163;
      v8 = v20[a1].totalMaintenance;
      if ( v8 < 10 )
        v8 = 10;
      v7 = a4 / v8 / 10;
      if ( v7 > 8 )
        v7 = 8;
      break;
    case 2:
      v7 = 2;
      *a5 = 162;
      break;
    case 3:
      v23 = 1;
      v21 = 0;
      *a5 = 161;
      do
      {
        if ( players_197F98[a1].techs[v21] == 3
          && techFields_17D904[techs_17E079[v21].field].unknown22 > v23 )
        {
          v23 = techFields_17D904[techs_17E079[v21].field].unknown22;
        }
        ++v21;
      }
      while ( v21 < 204 );
      v7 = 5 * techFields_17D904[techs_17E079[a4].field].unknown22 / v23;
      break;
    case 4:
      *a5 = 164;
      v10 = (int16_t)GetPopulationAtStar_E5B69(a1, a4);   /* 53851 cwde */
      v7 = v10 / 2 + 1;
      break;
    default:
      break;
  }
  if ( v7 )
  {
    v22 = players_197F98;
    v11 = 2 * a2 + (uint8_t *)&players_197F98[a1];
    *(int16_t *)(v11 + 2071) /= (int16_t)v7;
    v12 = 2 * a1 + ((int)(intptr_t)v22) + 3753 * a2;
    *(int16_t *)(v12 + 2071) /= (int16_t)v7;
  }
  v13 = (Random_1247A0(4u) + 4) * v7;
  v14 = a2 + (uint8_t *)&players_197F98[a1];
  if ( (int)(v13 + *(char *)(v14 + 1559)) <= 100 )
    *(_BYTE *)(v14 + 1559) += v13;
  else
    *(_BYTE *)(v14 + 1559) = 100;
  v15 = a2 + (uint8_t *)&players_197F98[a1];
  if ( *(char *)(v15 + 1559) > 100 )
    *(_BYTE *)(v15 + 1559) = 100;
  v16 = a2 + (uint8_t *)&players_197F98[a1];
  if ( v7 + *(char *)(v16 + 1567) <= 100 )
    *(_BYTE *)(v16 + 1567) += v7;
  else
    *(_BYTE *)(v16 + 1567) = 100;
  v17 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
  if ( *(char *)(v17 + 1567) > 100 )
    *(_BYTE *)(v17 + 1567) = 100;
  v18 = a2 + (uint8_t *)&players_197F98[a1];
  v19 = a1 + 3753 * a2 + (uint8_t*)players_197F98;
  *(_BYTE *)(v19 + 1567) = *(_BYTE *)(v18 + 1567);
  *(_BYTE *)(v19 + 1559) = *(_BYTE *)(v18 + 1559);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4EB00 je epilog funkce */
}


//----- (000539D9) --------------------------------------------------------
void sub_539D9( int a1, int a2, int a3, int a4, _WORD *a5, _WORD *a6)
{
  int v6; // edi
  int v7; // ebx
  int v8; // ebx
  int v9; // edx
  unsigned int v10; // ebx
  int v11; // ebx
  int16_t v12; // ax
  int v13; // eax
  int16_t v14; // bx
  int v15; // ebx
  int16_t v16; // ax
  int v17; // eax
  int v18 = 0; // eax
  int v19; // eax
  int16_t v20; // ax
  int v21; // eax
  int v22; // eax
  type_player *v23; // edx
  int v24; // eax
  int v25; // edx
  int v26; // ebx
  int v27; // eax
  int v28; // eax
  int v29; // edi
  char v30; // dl
  int v31; // [esp+0h] [ebp-38h]
  int v32; // [esp+14h] [ebp-24h]
  int v33; // [esp+18h] [ebp-20h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v6 = a2;
  v33 = a1;
  v7 = (int16_t)sub_51DCE(a1, a2);
  v8 = sub_51E98(v33, a2) + v7;
  v9 = (v8 + (int16_t)sub_51E3B(v33, a2)) / 3;
  v10 = v9 + Random_1247A0(0xC8u);
  v11 = GetPlayerRelation_50FDF(v33, v6) + v10;
  if ( players_197F98[v6].personality == 4 && players_197F98[v33].unknown1831[v6] == 1 )
    v12 = word_180CD8;
  else
    v12 = word_180CCC[players_197F98[a2].personality];
  LOWORD(v11) = 2 * v12 + v11;
  switch ( a3 )
  {
    case 0:
      v13 = a4 + 3753 * a2 + (uint8_t*)players_197F98;
      if ( *(_BYTE *)(v13 + 1575) == 1 )
      {
        v14 = v11 - 75;
      }
      else if ( *(_BYTE *)(v13 + 1575) == 2 )
      {
        v14 = v11 - 150;
      }
      else
      {
        v14 = v11 - 25;
      }
      v15 = v14 - players_197F98[a2].playerRelations[a4] / 2;
      v16 = sub_51DCE(a2, a4);
      v11 = (int16_t)v15
          - ((int)(v16 - (__CFSHL__((uint64_t)v16 >> 32, 2) + 4 * ((uint64_t)v16 >> 32))) >> 2);
      if ( players_197F98[a4].objective != 100 )
        LOWORD(v11) = v11 - 25;
      break;
    case 1:
      v17 = a4;
      LOWORD(v11) = v11 - (word_180CCC[players_197F98[v17].personality] + 80);
      if ( players_197F98[v17].objective == 100 )
        LOWORD(v11) = 0;
      break;
    case 2:
      LOWORD(v18) = 2 * players_197F98[a2].playerRelations[a4];
      goto LABEL_16;
    case 3:
    case 5:
    case 8:
      LOWORD(v11) = v11 - 50;
      break;
    case 4:
      LOWORD(v11) = v11 - 150;
      break;
    case 6:
      v19 = sub_FC845(a1, a4);   /* wave 182: 0x53BB8 */
      v18 = 100 * v19 / (int16_t)sub_DCAEE(a1);
      goto LABEL_16;
    case 7:
      v31 = players_197F98[a2].totalPop;
      v20 = (int16_t)GetPopulationAtStar_E5B69(a2, a4);   /* 53BFA cwde */
      v18 = 1000 * v20 / v31;
      if ( (int16_t)v18 > 300 )
        LOWORD(v18) = 300;
LABEL_16:
      LOWORD(v11) = v11 - v18;
      break;
    default:
      break;
  }
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  LowerRelations_524C3(a1, a2);
  v21 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
  if ( *(_BYTE *)(v21 + 1575) == 1 || *(_BYTE *)(v21 + 1575) == 2 )
  {
    if ( (int16_t)v11 < -100 || sub_53E96(a2, a1) == 6 )
    {
LABEL_26:
      *a6 = 165;
      DeclareWar_51078(a1, a2);
LABEL_36:
      *a5 = 0;
      goto LABEL_46;
    }
    v32 = a2;
    v22 = a1;
    if ( (int16_t)v11 < -50 )
    {
      v23 = players_197F98;
      ++players_197F98[v22].unknown1823[a2];
      ++v23[v32].unknown1823[a1];
      *a6 = 166;
      BreakTreaty_5138E(a1, a2);
      CancelResearchTreaty_5175B(a1, a2);
      CancelTradeTreaty_519AC(a1, a2);
      goto LABEL_36;
    }
    if ( (int16_t)v11 < -25 )
    {
      v24 = a2 + (uint8_t*)&players_197F98[v22];
      v25 = (uint8_t*)&players_197F98[v32];
      ++*(_BYTE *)(v24 + 1823);
      ++*(_BYTE *)(v25 + a1 + 1823);
      *(_BYTE *)(v24 + 1567) -= 10;
      if ( *(char *)(v24 + 1567) < -100 )
        *(_BYTE *)(v24 + 1567) = -100;
      v26 = a2 + (uint8_t *)&players_197F98[a1];
      v27 = a1 + (uint8_t *)&players_197F98[a2];
LABEL_33:
      *(_BYTE *)(v27 + 1567) = *(_BYTE *)(v26 + 1567);
      *a6 = 167;
      goto LABEL_36;
    }
    if ( (v11 & 0x8000u) != 0 )
      goto LABEL_35;
  }
  else
  {
    if ( (int16_t)v11 < -150 || sub_53E96(a2, a1) == 6 )
      goto LABEL_26;
    if ( (int16_t)v11 < -75 )
    {
      v28 = a2 + (uint8_t *)&players_197F98[a1];
      v29 = a1 + (uint8_t *)&players_197F98[a2];
      ++*(_BYTE *)(v28 + 1823);
      ++*(_BYTE *)(v29 + 1823);
      *(_BYTE *)(v28 + 1567) -= 10;
      if ( *(char *)(v28 + 1567) < -100 )
        *(_BYTE *)(v28 + 1567) = -100;
      v26 = a2 + (uint8_t *)&players_197F98[a1];
      v27 = 3753 * a2 + (uint8_t*)players_197F98 + a1;
      goto LABEL_33;
    }
    if ( (v11 & 0x8000u) != 0 )
    {
LABEL_35:
      *a6 = 168;
      goto LABEL_36;
    }
    if ( (int16_t)v11 <= 0 )
    {
LABEL_46:
      if ( *a5 == 1 && a3 == 5 )
      {
        v30 = Random_1247A0(0x32u) + 10;
        players_197F98[a2].unknown2054[a4] = Random_1247A0(0x32u) + v30;
      }
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4E9FD je epilog funkce */
    }
  }
  *a6 = 169;
  *a5 = 1;
  goto LABEL_46;
}


//----- (00053E96) --------------------------------------------------------
int16_t sub_53E96( int a1, int a2)
{
  type_player *v3; // eax

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v3 = &players_197F98[a1];
  if ( v3->personality == 4 && v3->unknown1831[a2] == 1 )
    return 6;
  else
    return players_197F98[a1].personality;
}


//----- (00053EDB) --------------------------------------------------------
void sub_53EDB()
{
  int16_t i; // si
  type_player *v1; // eax
  int16_t v2; // dx
  int v3; // edx
  int v4; // edx
  type_player *v5; // ebx
  int v6; // eax
  type_player *v7; // edx
  _BYTE *v8; // eax
  int v9; // edi
  int16_t v10; // ax
  int v11; // edi
  int v12; // ebx
  signed int v13; // edx
  int v14; // ebx
  int v15; // edx
  type_player *v16; // edi
  type_player *v17; // eax
  int v18; // edx
  int16_t k; // bx
  signed int v20; // edx
  int16_t j; // bx
  int v22; // ebx
  unsigned int v23; // edx
  int v24; // eax
  int v25; // edi
  char v26; // cl
  int v27; // eax
  int16_t v28; // dx
  int16_t v29; // ax
  int v30; // eax
  int v31; // edi
  int v32; // ecx
  int v33; // edi
  int v34; // edi
  _WORD v35[32]; // [esp+0h] [ebp-6Ch] BYREF
  int v36; // [esp+40h] [ebp-2Ch]
  int v37; // [esp+44h] [ebp-28h]
  int v38; // [esp+48h] [ebp-24h]
  int v39; // [esp+4Ch] [ebp-20h]
  int v40; // [esp+50h] [ebp-1Ch]
  int v41; // [esp+54h] [ebp-18h]
  int v42; // [esp+58h] [ebp-14h]
  int v43; // [esp+5Ch] [ebp-10h]
  int v44; // [esp+60h] [ebp-Ch]
  int v45 = 0; // [esp+64h] [ebp-8h]
  int v46; // [esp+68h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    if ( i >= numPlayers_199998 )
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0x4DAAB je epilog funkce */
    v1 = &players_197F98[i];
    if ( v1->objective != 100 && !v1->eliminated )
    {
      v2 = 0;
      v46 = 0;
      LOWORD(v45) = 0;
      while ( (int16_t)v45 < numPlayers_199998 )
      {
        if ( (int8_t)players_197F98[i].foreignPolicies[(int16_t)v45] >= 4 )
        {
          if ( players_197F98[(int16_t)v45].objective == 100 )
            ++v2;
          else
            ++v46;
        }
        LOWORD(v45) = v45 + 1;
      }
      if ( players_197F98[i].unknown1991 == -1 && v2 <= 0 )
      {
        LOWORD(v45) = 0;
        while ( (int16_t)v45 < numPlayers_199998 )
        {
          v4 = (int16_t)v45;
          v5 = &players_197F98[i];
          v6 = ((int)(intptr_t)v5) + 2 * (int16_t)v45;
          if ( *(int16_t *)(v6 + 2103) == -1 )
          {
            *(_WORD *)(v6 + 2119) = 0;
            v5->unknown2135[v4] = 0;
          }
          LOWORD(v45) = v45 + 1;
        }
        LOWORD(v45) = 0;
        while ( (int16_t)v45 < numPlayers_199998 )
        {
          v41 = (int16_t)v45;
          v7 = &players_197F98[(int16_t)v45];
          if ( v7->objective != 100
            || (v42 = i, v8 = (_BYTE *)(v41 + 3753 * i + (uint8_t*)players_197F98), (char)v8[1575] >= 4)
            || v8[1429] != 1
            || v8[1412] != 1
            || v7->eliminated
            || v8[1871] == 1
            || v8[1871] == 2
            || v8[1871] == 3 )
          {
            v35[(int16_t)v45] = 0;
          }
          else
          {
            v9 = v41;
            v10 = sub_544A1(v42, v41, &v35[v41 + 24], &v35[v41 + 8], (int)&v35[v41 + 16]);   /* wave 184: 54092 result */
            v35[v9] = v10;
          }
          LOWORD(v45) = v45 + 1;
        }
        LOWORD(v45) = 0;
LABEL_68:
        if ( (int16_t)v45 >= numPlayers_199998 )
          continue;
        v11 = i;
        v12 = (int16_t)v45;
        if ( *(_BYTE *)((uint8_t*)&players_197F98[v11] + (int16_t)v45 + 1839) )
        {
          v13 = word_181070[sub_53E96(i, v45)];
          if ( (int)Random_1247A0(0x64u) > v13 )
          {
            if ( v35[v12] )
            {
              players_197F98[v11].unknown2070[0] = Random_1247A0(0x14u) + 20;
LABEL_67:
              LOWORD(v45) = v45 + 1;
              goto LABEL_68;
            }
          }
        }
        v44 = (int16_t)v45;
        v14 = (int16_t)v45;
        if ( v35[v14] == 2 )
        {
          v39 = i;
          if ( sub_53E96(i, v44) != 4 )
          {
            v15 = v44;
            v16 = players_197F98;
            v43 = v39;
            v17 = &players_197F98[v39];
            v17->unknown2191[v44] = 0;
            v16[v15].unknown2191[v39] = 0;
            v18 = ((int)(intptr_t)v17) + v14 * 2;
            if ( v17->unknown2103[v14] == -1
              || (v40 = (int16_t)v35[v14 + 24], v17->unknown2135[v44] <= v40) )
            {
              players_197F98[i].unknown2070[0] = Random_1247A0(0x14u) + 20;
              if ( (int16_t)v46 > 0 )
              {
                v20 = (uint8_t)difficulty_199CB0;
                if ( (int)Random_1247A0(4u) < v20 )
                {
                  for ( j = 0; j < numPlayers_199998; ++j )
                  {
                    if ( players_197F98[j].objective != 100
                      && (int8_t)players_197F98[i].foreignPolicies[j] >= 4 )
                    {
                      MakePeace_524FB(i, j);
                    }
                  }
                }
              }
            }
            else if ( *(int16_t *)(v18 + 2119) > 0 )
            {
              v17->unknown1991 = *(_WORD *)(v18 + 2103);
              v17->unknown1993[0] = v35[v14 + 8];
              players_197F98[v43].unknown2070[0] = Random_1247A0(0x14u) + 20;
              if ( (int16_t)v46 > 0 )
              {
                for ( k = 0; k < numPlayers_199998; ++k )
                {
                  if ( players_197F98[k].objective != 100
                    && (int8_t)players_197F98[i].foreignPolicies[k] >= 4 )
                  {
                    MakePeace_524FB(i, k);
                  }
                }
              }
            }
            goto LABEL_67;
          }
        }
        v22 = (int16_t)v45;
        v23 = 2 * (int16_t)v45;
        v37 = 3753 * (int16_t)v45;
        if ( v35[v23 / 2] == 1 )
        {
          v38 = i;
          v40 = 3753 * i;
          v24 = (uint8_t*)players_197F98 + v40;
          v25 = i + v37 + (uint8_t*)players_197F98;
          *(_BYTE *)((int16_t)v45 + v24 + 2191) = 0;
          *(_BYTE *)(v25 + 2191) = 0;
          *(_BYTE *)(v22 + v24 + 2183) = v35[v23 / 2 + 8];
          v26 = Random_1247A0(0x14u);
          v27 = v40 + (uint8_t*)players_197F98;
          *(_BYTE *)(v27 + 2070) = v26 + 20;
          *(_WORD *)(v23 + v27 + 1631) = 10000;
          *(_BYTE *)(v22 + v27 + 1615) = 0;
          v28 = v22;
          *(_BYTE *)(v22 + v27 + 1623) = 106;
          v29 = v38;
        }
        else if ( v35[(int16_t)v45] == 3 )
        {
          v38 = i;
          v36 = 3753 * i;
          v30 = (uint8_t*)players_197F98 + v36;
          v31 = i + v37 + (uint8_t*)players_197F98;
          *(_BYTE *)((int16_t)v45 + v30 + 2191) = 0;
          *(_BYTE *)(v31 + 2191) = 0;
          *(_WORD *)(v30 + v23 + 1631) = 10000;
          *(_BYTE *)(v22 + v30 + 1615) = 0;
          *(_BYTE *)(v22 + v30 + 1623) = 105;
          players_197F98[0].unknown2070[v36] = Random_1247A0(0x14u) + 10;
          v29 = v38;
          v28 = v22;
        }
        else
        {
          if ( v35[(int16_t)v45] != 4 )
            goto LABEL_67;
          v36 = i;
          v40 = 3753 * i;
          v38 = (uint8_t*)players_197F98 + v40;
          v32 = (uint8_t*)players_197F98 + v40;
          v33 = v37 + (uint8_t*)players_197F98;
          *(_BYTE *)(v32 + 1995) = v45;
          v34 = v36 + v33;
          *(_BYTE *)(v22 + v32 + 2191) = 0;
          *(_BYTE *)(v34 + 2191) = 0;
          *(_WORD *)(v32 + v23 + 1631) = 10000;
          *(_BYTE *)(v22 + v32 + 1615) = 0;
          *(_BYTE *)(v22 + v32 + 1623) = 124;
          players_197F98[0].unknown2070[v40] = Random_1247A0(0x14u) + 20;
          v29 = v36;
          v28 = v22;
        }
        sub_54CC0(v29, v28);
        goto LABEL_67;
      }
      v3 = i;
      if ( !players_197F98[v3].unknown2070[0] )
        *(_WORD *)((uint8_t*)&players_197F98[v3] + 1991) = -1;
    }
  }
}


//----- (000544A1) --------------------------------------------------------
int sub_544A1( int a1, int a2, int16_t *a3, int16_t *a4, int a5)
{
  int v_ret = 0; // ebx - wave 184: the answer (54B2B xor ebx, ebx)
  int v7; // eax
  int v8; // eax
  int v9; // ebx
  int v10; // ebx
  int v11; // eax
  type_player *v12; // eax
  int v13; // ecx
  int v14; // edx
  signed int v15; // edx
  int v16; // eax
  int v17; // eax
  int v18; // eax
  signed int v19; // edx
  int v20; // ecx
  int v21; // eax
  int v22; // ebx
  int v23; // eax
  int v24; // eax
  int v25; // eax
  int v26; // eax
  int16_t i; // dx
  type_player *v28; // eax
  int16_t v29; // ax
  int16_t v30; // dx
  int v31; // eax
  type_player *v32; // eax
  int16_t v33; // ax
  int v34; // eax
  int v35; // ebx
  int v36; // ebx
  int v37; // edx
  int v38; // edx
  int v39; // eax
  int v40; // eax
  int v41; // edx
  int16_t j; // ax
  int16_t *v43; // edx
  int16_t v44; // ax
  signed int v45; // edx
  int v46; // [esp+0h] [ebp-50h]
  int v47; // [esp+8h] [ebp-48h]
  int v48; // [esp+10h] [ebp-40h]
  int v49; // [esp+14h] [ebp-3Ch]
  int16_t v52; // [esp+20h] [ebp-30h]
  int v53; // [esp+24h] [ebp-2Ch]
  int16_t v54; // [esp+28h] [ebp-28h]
  int16_t v55; // [esp+2Ch] [ebp-24h]
  int v56; // [esp+30h] [ebp-20h]
  int16_t v57; // [esp+34h] [ebp-1Ch]
  unsigned int v58; // [esp+3Ch] [ebp-14h]
  int16_t v59; // [esp+40h] [ebp-10h]
  int16_t v60; // [esp+44h] [ebp-Ch]
  int16_t v61; // [esp+48h] [ebp-8h]

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  v7 = (uint8_t *)&players_197F98[a1] + a2;
  if ( *(char *)(v7 + 1559) > 49 )
  {
    v8 = *(char *)(v7 + 1559);
    v9 = 5;
  }
  else
  {
    v8 = *(char *)(v7 + 1559);
    v9 = 10;
  }
  v53 = v8 / v9;
  v10 = v8 / v9;
  v47 = a1;
  v11 = a2 + (uint8_t*)&players_197F98[v47];
  v54 = 67;
  v61 = 200;
  if ( *(char *)(v11 + 1823) > 0 && *(_BYTE *)(v11 + 1743) )
  {
    v49 = -10 * *(char *)(v11 + 1823);
    v46 = word_180CF0[sub_53E96(a1, a2)];
    if ( (int16_t)(v49 / v46) < (int16_t)v10 )
    {
      v53 = v49 / v46;
      v54 = players_197F98[v47].unknown1743[a2] + 70;
    }
    v10 += v49 / v46;
  }
  v12 = &players_197F98[a1];
  if ( v12->unknown1548[2] == 1 )
  {
    if ( v12->objective == 2 || (v13 = v12->totalPop, v13 > (int16_t)sub_E5B17(a2) / 2) )
    {
      LOWORD(v53) = -150;
      v10 = -150;
      v54 = 114;
    }
  }
  if ( players_197F98[a1].personality == 3 )
  {
    v14 = (uint8_t)difficulty_199CB0 + 1;
    if ( (int)Random_1247A0(0xC8u) <= v14 )
    {
      LOWORD(v53) = -150;
      v10 = -150;
      v54 = 109;
      v61 = 100;
    }
  }
  v15 = players_197F98[a1].unknown2028;
  if ( (int)Random_1247A0(0x64u) < v15 )
  {
    LOWORD(v53) = -150;
    v10 = -150;
    v54 = 119;
  }
  v48 = a1;
  if ( players_197F98[v48].personality == 1 )
  {
    v16 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
    if ( v16 >= 100 )
    {
      v17 = (uint8_t*)&players_197F98[v48] + 4 * a2;
      if ( *(int *)(v17 + 2135) >= 200 && players_197F98[v48].unknown2103[a2] != -1 )
      {
        v18 = -*(int32_t *)(v17 + 2135) / 20;
        if ( (int16_t)v18 < (int16_t)v53 )
        {
          v54 = 115;
          LOWORD(v53) = v18;
        }
        v10 += v18;
      }
    }
  }
  if ( !players_197F98[a1].personality )
  {
    v19 = (int16_t)sub_DCB47(a1, a2);
    if ( (int)Random_1247A0(0x190u) <= v19 )
    {
      LOWORD(v53) = -150;
      v10 = -150;
      v54 = 121;
    }
  }
  v20 = 3753 * a1 + (uint8_t*)players_197F98 + a2;
  v21 = 3 * *(char *)(v20 + 2030) / 5;
  if ( (int16_t)v21 < (int16_t)v53 && *(char *)(v20 + 2038) != -1 )
  {
    LOWORD(v53) = 3 * *(char *)(v20 + 2030) / 5;
    if ( *(char *)(v20 + 2038) == a1 )
      v54 = 177;
    else
      v54 = 176;
  }
  v22 = v21 + v10;
  v23 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
  if ( v23 >= 300 || (v24 = players_197F98[a1].totalPop, 2 * v24 >= 3 * v24) )
  {
    if ( players_197F98[a1].personality != 5 )
    {
      v25 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
      v26 = -v25 / 40;
      if ( (int16_t)v26 < (int16_t)v53 )
      {
        v54 = 112;
        LOWORD(v53) = v26;
      }
      v61 = 150;
      v22 += v26;
    }
  }
  v60 = 0;
  v52 = 0;
  for ( i = 0; i < numPlayers_199998; ++i )
  {
    v28 = &players_197F98[i];
    if ( v28->objective != 100 && !v28->eliminated )
    {
      ++v60;
      if ( i != a1 && v52 < v28->totalPop )
        v52 = (uint16_t)v28->totalPop;
    }
  }
  if ( v60 < 3 && players_197F98[a1].totalPop > v52 || v60 == 1 )
  {
    if ( (int16_t)v53 > -10 )
    {
      v54 = 178;
      LOWORD(v53) = -10;
    }
    v61 = 150;
    v22 -= 10;
  }
  v29 = stardate_192FD8 + 30535;
  if ( (int16_t)(stardate_192FD8 + 30535) >= 100 )
  {
    v59 = v29 < 350 ? stardate_192FD8 + 30495 : 309;
    v57 = players_197F98[a1].populationHistory[v29]
        - players_197F98[a1].populationHistory[v59];
    v30 = players_197F98[a2].populationHistory[v29]
        - players_197F98[a2].populationHistory[v59];
    if ( v30 > v57 )
    {
      v31 = (v57 - v30) / 2;
      if ( (int16_t)v31 < (int16_t)v53 )
      {
        v54 = 117;
        LOWORD(v53) = (v57 - v30) / 2;
      }
      v22 += v31;
    }
  }
  if ( players_197F98[a1].foreignPolicies[a2] == 1 )
    v22 += 10;
  if ( players_197F98[a1].foreignPolicies[a2] == 2 )
    v22 += 20;
  v32 = &players_197F98[a1];
  if ( v32->personality == 4 && v32->unknown1831[a2] == 1 )
    v33 = 6;
  else
    v33 = players_197F98[a1].personality;
  LOWORD(v22) = word_181080[v33] + v22;
  if ( players_197F98[a2].techs[200] == 3 )
    v22 += 5;
  if ( players_197F98[a2].traits[20] == 1 )
    v22 += 10;
  v34 = sub_E5E09(a2);
  v35 = v34 + v22;
  LOWORD(v34) = (uint8_t)difficulty_199CB0;
  v36 = v35 + 15 - v34;
  if ( (v36 & 0x8000u) != 0 )
  {
    v38 = 3753 * a1 + (uint8_t*)players_197F98;
    LOWORD(v38) = players_197F98[a1].unknown2191[a2];
    v56 = -v36 * v38;
  }
  else
  {
    v37 = players_197F98[a1].unknown2191[a2];
    v56 = v37 / ISqrt_134C92((int16_t)v36 * (int16_t)v36 * (int16_t)v36 + 5);
  }
  v39 = a2 + 3753 * a1 + (uint8_t*)players_197F98;
  if ( (*(_BYTE *)(v39 + 1575) == 1 || *(_BYTE *)(v39 + 1575) == 2) && sub_53E96(a1, a2) == 4 )
    LOWORD(v56) = 0;
  v40 = sub_500CF(a1, a2);   /* wave 184: the result was dropped */
  v58 = v40 / 40 + Random_1247A0(3u) - 1;
  if ( (int16_t)v58 < 1 )
    LOWORD(v58) = 1;
  if ( !(uint16_t)sub_4F93B(a1, a2, v58, 1, 1, 1, 1) )
    LOWORD(v58) = 0;
  if ( (int)Random_1247A0(0x64u) <= (int16_t)v56 && players_197F98[a1].unknown2191[a2] >= 0xAu )
  {
    v41 = (uint8_t)difficulty_199CB0;
    if ( (int)(v41 + Random_1247A0(0x10u)) >= 16 || (int16_t)v58 <= 0 || (int16_t)v53 == -150 )
    {
      v_ret = 2;   /* wave 184: 54CB1 */
      *a3 = v61;
      v43 = a4;
      v44 = v54;
      goto LABEL_106;
    }
    v55 = 1;
    for ( j = 0; j < numPlayers_199998; ++j )
    {
      if ( (uint16_t)players_197F98[a1].totalPop < (uint16_t)players_197F98[j].totalPop && j != a1 )
        v55 = 0;
    }
    if ( (int)Random_1247A0(4u) <= 3 && v55 == 1 && word_19A0E2 == 1 && (int16_t)v58 > 3 )
    {
      v_ret = 4;   /* wave 184: 54C20 */
      *a3 = v61;
      v43 = a4;
      v44 = v54;
LABEL_106:
      *v43 = v44;
      return v_ret;
    }
    if ( !players_197F98[a1].traits[19] && !players_197F98[a2].traits[19] )
    {
      v45 = Random_1247A0(4u);
      if ( v45 <= ISqrt_134C92((int16_t)v58 + 4) )
      {
        v_ret = 1;   /* wave 184: 54C9B */
        *a3 = v61;
        v43 = a4;
        v44 = v54;
      }
      else
      {
        v_ret = 3;   /* wave 184: 54C85 */
        *a3 = v61;
        v43 = a4;
        v44 = v54;
      }
      goto LABEL_106;
    }
  }
  return v_ret;   /* wave 184: 54CB9 mov eax, ebx */
}


//----- (00054CC0) --------------------------------------------------------
int sub_54CC0( int a1, int a2)
{
  int v2; // ebx
  type_player *v3; // edi
  int v4; // esi
  char v5; // cl
  int v6; // eax
  int v7; // edi
  char v8; // dl
  int result; // eax
  int16_t v10; // dx

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v2 = a1;
  v3 = players_197F98;
  v4 = (uint8_t *)&players_197F98[a1];
  *(_BYTE *)(a2 + v4 + 1887) = byte_19B584;
  v5 = byte_19B587;
  *(_BYTE *)(a2 + v4 + 1895) = byte_19B587;
  v6 = v4 + 2 * a2;
  *(_WORD *)(v6 + 1911) = word_19B580;
  LOWORD(v4) = word_19B582;
  v7 = 3753 * a2 + ((int)(intptr_t)v3);
  *(_WORD *)(v6 + 1975) = word_19B582;
  v8 = byte_19B584;
  *(_BYTE *)(v7 + v2 + 1895) = v5;
  result = v2;
  *(_BYTE *)(v7 + v2 + 1887) = v8;
  v10 = word_19B580;
  *(_WORD *)(v7 + 2 * v2 + 1975) = v4;
  *(_WORD *)(v7 + 2 * v2 + 1911) = v10;
  return result;
}


//----- (00054D4D) --------------------------------------------------------
int sub_54D4D( int a1, int a2)
{
  int v3; // ecx
  type_player *v4; // edx
  int result; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v3 = a1;
  v4 = players_197F98;
  players_197F98[a1].unknown2191[a2] = 0;
  result = ((int)(intptr_t)v4) + 3753 * a2;
  *(_BYTE *)(v3 + result + 2191) = 0;
  return result;
}


