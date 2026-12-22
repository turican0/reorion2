#include <stdarg.h>
#include "orion_common.h"

/* AI player turn (0xD1006 - 0xDC3AA) */

//----- (000D1006) --------------------------------------------------------
int sub_D1006( int a1)
{
  int16_t v2; // bx
  int result; // eax
  int v4; // edx
  uint8_t v5; // dl

  v2 = numPlayers_199998;
  result = 0;
  while ( v2 > 0 )
  {
    if ( a1 != --v2 )
    {
      v4 = v2 + (uint8_t *)&players_197F98[a1];
      if ( *(_BYTE *)(v4 + 1412) )
      {
        v5 = *(_BYTE *)(v4 + 1575);
        if ( v5 < 5u )
        {
          if ( v5 == 4 && (int16_t)result < 1 )
            result = 1;
        }
        else if ( v5 <= 5u )
        {
          if ( (int16_t)result < 2 )
            result = 2;
        }
        else if ( v5 == 6 && (int16_t)result < 3 )
        {
          result = 3;
        }
      }
    }
  }
  return result;
}


//----- (000D108B) --------------------------------------------------------
/* price of a refit */
int sub_D108B_131(int playerId, type_ship_design *from, type_ship_design *to)
{
  int minimum = shipSizes_18001E[to->size].unknown0 / 2;
  int price = 2 * ((int16_t)to->cost - (int16_t)from->cost);

  sub_6E1A0((int16_t)playerId, &minimum);
  return price < minimum ? minimum : price;
}


//----- (000D10EE) --------------------------------------------------------
/* takes away an unfinished order that the AI may replace */
static void DropReplaceableOrder(int colonyId, bool *update)
{
  int16_t item = colonies_192B18[colonyId].buildQueue[0];
  bool drop;

  if ( item <= -100 )
  {
    drop = ships_197F9C[-(item + 100)].design.type != 0;
  }
  else
  {
    drop = (item >= -7 && item <= -4) || item == -2;
    if ( item == -2 )
      *update = true;
  }
  if ( drop )
    RemoveBuildQueueItem_B1E19(colonyId, 0);
}

/* fills the list of colonies that wait for an order, returns their count */
static int CollectWaitingColonies(int playerId, bool deficit, uint8_t *waiting)
{
  bool update = false;
  int count = 0;
  int i;

  for ( i = numColonies_199996 - 1; i >= 0; --i )
  {
    type_colony *colony = &colonies_192B18[i];

    if ( colony->owner != playerId || colony->isOutpost || !colony->population || IsEvent25AtColony_2341E(i) )
      continue;
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    if ( (uint8_t)IsColonyBlockaded_DF8C1(colony) || dword_1AA1EC[i].unknown4[1] || deficit )
      DropReplaceableOrder(i, &update);
    if ( colony->buildQueue[0] >= -3 && colony->buildQueue[0] <= -1 )
    {
      if ( colony->buildQueue[0] == -2 )
        update = true;
      colony->buildQueue[0] = -38;
      waiting[count++] = i;
    }
  }
  if ( update )
    UpdatePlayerColonies_E2D72(playerId, 0);
  return count;
}

/* defence for the colonies in danger */
static int OrderDefences(int threat, uint8_t *waiting, int count)
{
  /* missile base, ground batteries, star base, battlestation, star fortress,
     radiation / flux / barrier shield */
  static const uint8_t defences[8] = { 26, 27, 40, 8, 41, 28, 24, 23 };
  int pos = 0;

  while ( pos < count )
  {
    type_colony *colony = &colonies_192B18[waiting[pos]];
    int i = 8;

    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    if ( threat && dword_1AA1D8[planets_1930D4[colony->planet].star][9] || sub_CFF02((char *)colony) )
    {
      for ( i = 0; i < 8; ++i )
      {
        if ( CanColonyBuild_E11BC(colony, defences[i]) )
          break;
      }
    }
    if ( i < 8 )
      sub_D0CF2(waiting, pos, &count, defences[i]);
    else
      ++pos;
  }
  return count;
}

/* true: a colony should be founded on the planet */
static bool WantsNewColony(int playerId, int planet, int threat, int wealth, bool noShips)
{
  type_player *player = &players_197F98[playerId];
  type_rec_1AA204 *relations = &dword_1AA204[playerId];
  int value;
  int bonus;
  int limit;

  if ( planet == -1 )
    return false;
  if ( relations->unknown10
    && (threat || dword_1A7454[3 * playerId] <= 0)
    && dword_1A745C[3 * playerId] >= 10
    && wealth <= 1 )
  {
    return false;
  }
  if ( player->techs[41] != 3 || noShips )
    return false;
  value = off_183558[playerId][planet];
  if ( threat > 0 )
    value /= 4;
  bonus = 10 * relations->unknown2;
  if ( value / 2 < bonus )
    bonus = value / 2;
  limit = player->objective == 2 ? 100 : 200;
  return (int)Random_1247A0(700) + limit < (value + bonus) * (wealth + 64);
}

/* colony base from a colony at the same star; false: nothing more to do for the planet */
static bool OrderColonyBase(int planet, uint8_t *waiting, int *count)
{
  int pos;

  for ( pos = *count - 1; pos >= 0; --pos )
  {
    type_colony *colony = &colonies_192B18[waiting[pos]];

    if ( (uint8_t)IsColonyBlockaded_DF8C1(colony)
      || (int16_t)sub_CFEDC(colony) < 13
      || planets_1930D4[colony->planet].star != planets_1930D4[planet].star )
    {
      continue;
    }
    if ( colony->buildings[11] != 1 )
      sub_D0CF2(waiting, pos, count, 11);
    return false;
  }
  return true;
}

/* returns the ship or -1; the colony leaves the list only when the ship exists */
static int OrderShip(int playerId, int design, uint8_t *waiting, int pos, int *count)
{
  int ship = (int16_t)sub_AF7B4(playerId, design, waiting[pos]);

  if ( ship != -1 )
  {
    ships_197F9C[ship].status = 6;
    sub_D0CF2(waiting, pos, count, -(ship + 100));
  }
  return ship;
}

static void OrderColonyShip(int playerId, uint8_t *waiting, int *count, bool *noShips)
{
  type_player *player = &players_197F98[playerId];
  int pos;

  if ( player->techs[41] != 3 )
    return;
  if ( (player->objective == 2 && Random_1247A0(5) == 1) < (uint8_t)byte_1A7234[3 * playerId] )
    return;
  for ( pos = *count - 1; pos >= 0; --pos )
  {
    type_colony *colony = &colonies_192B18[waiting[pos]];

    if ( (uint8_t)IsColonyBlockaded_DF8C1(colony)
      || (int16_t)sub_CFEDC(colony) < 20
      || (int)Random_1247A0(100) <= dword_1AA204[playerId].unknown2 + 50 )
    {
      continue;
    }
    CreateColonyShipDesign_564CD(playerId, &player->selectedBlueprint);
    if ( OrderShip(playerId, 5, waiting, pos, count) == -1 )
      *noShips = true;
    return;
  }
}

/* weights of the warships: designs 0-4, doom star, star base, battlestation, star fortress */
static void WeighWarships(int playerId, int threat, int pos, int colonyId, type_ship_design *doomStar, int16_t *weights)
{
  type_player *player = &players_197F98[playerId];
  type_colony *colony = &colonies_192B18[colonyId];
  uint8_t *danger = dword_1AA1F8[planets_1930D4[colony->planet].star].unknown1[playerId];
  int turns = 2 * threat;
  int designs = dword_1A72B8[14 * playerId];
  int industry = (int16_t)sub_CFEDC(colony);
  int missingCommand = 0;
  bool starBase = false;
  bool battlestation = false;
  bool starFortress = false;

  if ( player->surplusBc > 5 && player->bc > 50 )
  {
    int income = ISqrt_134C92(player->surplusBc);

    industry += income + ISqrt_134C92(ISqrt_134C92(player->bc));
  }
  if ( player->commandPoints < (int16_t)player->usedCommandPoints )
    missingCommand = 2 * (player->usedCommandPoints - player->commandPoints);
  memset(weights, 0, 9 * sizeof(weights[0]));
  if ( (int16_t)player->blueprints[0].cost <= industry * (turns + 30) )
  {
    weights[0] = 2;
    if ( (int16_t)player->blueprints[1].cost <= industry * (turns + 33) )
    {
      weights[1] = 16;
      weights[0] = 1;
      /* original bug (0D1C44): the danger is read by the position in the list, not by the colony;
         the costs are those of colony 0 */
      if ( !colony->buildings[41] )
      {
        if ( player->techs[169] == 3 && (int16_t)GetBuildItemCost_E0DD6(colonies_192B18, 41) <= industry * (turns + 31) )
        {
          starFortress = true;
          weights[8] = 8 * dword_1AA1EC[pos].unknown4[1] + 8 * danger[2] + 4 * danger[1] + 2 * danger[0] + 8 + missingCommand;
        }
        if ( !colony->buildings[8] )
        {
          if ( player->techs[27] == 3 && (int16_t)GetBuildItemCost_E0DD6(colonies_192B18, 8) <= industry * (turns + 33) )
          {
            battlestation = true;
            weights[7] = 10 * dword_1AA1EC[pos].unknown4[1] + 10 * danger[2] + 5 * danger[1] + 3 * danger[0] + 10 + missingCommand;
          }
          if ( !colony->buildings[40]
            && player->techs[168] == 3
            && (int16_t)GetBuildItemCost_E0DD6(colonies_192B18, 40) <= industry * (turns + 35) )
          {
            starBase = true;
            weights[6] = 10 * dword_1AA1EC[pos].unknown4[1] + 10 * danger[2] + 6 * danger[1] + 4 * danger[0] + 12 + missingCommand;
          }
        }
      }
    }
  }
  if ( sub_E5275((_BYTE *)colony) )
  {
    if ( designs >= 2 && industry * (turns + 45) >= (int16_t)player->blueprints[2].cost )
    {
      weights[2] = 32;
      weights[1] = (uint16_t)weights[1] / 5;
      if ( designs >= 3 && industry * (turns + 55) >= (int16_t)player->blueprints[3].cost )
      {
        weights[3] = 64;
        weights[2] = 5;
        if ( player->techs[186] == 3 && designs >= 4 && (int16_t)player->blueprints[4].cost <= industry * (turns + 48) )
          weights[4] = 100;
        if ( player->techs[55] == 3 && designs >= 5 )
        {
          if ( !doomStar->cost )
            sub_56460(playerId, (char *)doomStar);
          if ( (int16_t)doomStar->cost <= industry * (turns + 48) )
            weights[5] = 150;
        }
      }
    }
  }
  else
  {
    if ( starBase )
      weights[6] += 7 * dword_1AA1EC[colonyId].unknown4[1] + 2;
    if ( battlestation )
      weights[7] += 6 * dword_1AA1EC[colonyId].unknown4[1] + 2;
    if ( starFortress )
      weights[8] += 5 * dword_1AA1EC[colonyId].unknown4[1] + 2;
  }
  if ( dword_1A7454[3 * playerId] && Random_1247A0(5) == 1 )
    weights[0] = 0;
}

/* a warship or an orbital base; false: nothing suitable */
static bool OrderWarship(int playerId, int threat, uint8_t *waiting, int *count, type_ship_design *doomStar, bool *noShips)
{
  int pos = *count - 1;
  int colonyId = waiting[pos];
  uint8_t *danger = dword_1AA1F8[planets_1930D4[colonies_192B18[colonyId].planet].star].unknown1[playerId];
  int *needed = &dword_1A745C[3 * playerId];
  int16_t weights[9];
  int design;
  int ship;

  WeighWarships(playerId, threat, pos, colonyId, doomStar, weights);
  design = (int16_t)RandomWeightedIndex_FE92D((const uint16_t *)weights, 9);
  switch ( design )
  {
    case -1:
      return false;
    case 6:
      sub_D0CF2(waiting, pos, count, 40);
      *needed -= 2 * danger[2] + danger[1] + danger[0];
      return true;
    case 7:
      sub_D0CF2(waiting, pos, count, 8);
      *needed -= 3 * danger[2] + 2 * danger[1] + danger[0];
      return true;
    case 8:
      sub_D0CF2(waiting, pos, count, 41);
      *needed -= 6 * danger[2] + 4 * danger[1] + danger[0];
      return true;
    case 5:
      memcpy(&players_197F98[playerId].selectedBlueprint, doomStar, sizeof(type_ship_design));
      break;
  }
  ship = OrderShip(playerId, design, waiting, pos, count);
  if ( ship == -1 )
  {
    *noShips = true;
    return false;
  }
  *needed -= sub_CFAE5((uint8_t *)&ships_197F9C[ship]);
  return true;
}

/* refit of an old ship at the star of the colony; false: there is none */
static bool OrderRefit(int playerId, int threat, uint8_t *waiting, int *count, type_ship_design *doomStar)
{
  type_player *player = &players_197F98[playerId];
  type_ai_ship_list *list = &dword_1AA1C4[playerId];
  int pos = *count - 1;
  type_colony *colony = &colonies_192B18[waiting[pos]];
  int star = planets_1930D4[colony->planet].star;
  int i;

  for ( i = list->unknown0 - 1; i >= 0; --i )
  {
    int shipId = list->unknown2[i].unknown0;
    type_ship *ship = &ships_197F9C[shipId];
    type_ship_design *design;
    int16_t cost;

    if ( ship->star != star || ship->design.size >= 2 && !sub_E5275((_BYTE *)colony) )
      continue;
    if ( ship->design.size == 5 )
    {
      if ( !doomStar->cost )
        sub_56460(playerId, (char *)doomStar);
      design = doomStar;
    }
    else
    {
      design = &player->blueprints[ship->design.size];
    }
    cost = sub_D108B(playerId, &ship->design, design);
    if ( cost > (int16_t)design->cost || cost > (threat + 10) * (int16_t)sub_CFEDC(colony) )
      continue;
    if ( ship->officer != 0xFFFF )
    {
      UnassignLeader_944A3(ship->officer, 0);
      ship->officer = 0xFFFF;
    }
    memcpy(&ship->design, design, sizeof(type_ship_design));
    ship->design.cost = cost;
    ship->status = 4;
    sub_D0CF2(waiting, pos, count, -(shipId + 100));
    --list->unknown0;
    memmove(&list->unknown2[i], &list->unknown2[i + 1], (list->unknown0 - i) * sizeof(list->unknown2[0]));
    return true;
  }
  return false;
}

/* AI: orders for the colonies whose build queue is empty */
void sub_D10EE(int playerId)
{
  type_player *player = &players_197F98[playerId];
  bool deficit = player->surplusBc + player->bc < (int32_t)player->totalMaintenance;
  int threat = (int16_t)sub_D1006(playerId);
  int wealth = 0;
  int spies = 0;
  uint8_t waiting[252];
  int count;
  int planet;
  bool noShips;
  bool newColony;
  type_ship_design doomStar;   /* created when it is needed */

  if ( !deficit && player->bc >= 1500 )
    wealth = ISqrt_134C92(player->surplusBc / 64);
  if ( wealth > 10 )
    wealth = 10;
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( player->unknown2070[0] && !threat )
    threat = player->objective == 1 ? 2 : 1;
  count = CollectWaitingColonies(playerId, deficit, waiting);
  if ( count <= 0 )
    return;
  noShips = !player->unknown804 || !player->unknown1420[20];
  planet = FindColonyTarget_D8C79(playerId);
  doomStar.cost = 0;
  count = OrderDefences(threat, waiting, count);
  newColony = WantsNewColony(playerId, planet, threat, wealth, noShips);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  qsort(waiting, count, 1, sub_D0C7F);
  if ( newColony && player->techs[40] == 3 )
    newColony = OrderColonyBase(planet, waiting, &count);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( newColony )
    OrderColonyShip(playerId, waiting, &count, &noShips);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  while ( count > 0 )
  {
    int start = count;
    int pos = count - 1;
    int colonyId = waiting[pos];
    type_colony *colony = &colonies_192B18[colonyId];
    int32_t weights[6];   /* warship, spy, refit, freighters, transport, nothing */

    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    if ( player->bc + player->surplusBc < (int32_t)player->totalMaintenance
      && player->surplusBc < 0
      && colony->industryConsumption < (int16_t)colony->netIndustry )
    {
      sub_D0CF2(waiting, pos, &count, -37);
      UpdateColony_E2A70(colonyId, 0);
      continue;
    }
    memset(weights, 0, sizeof(weights));
    if ( dword_1A745C[3 * playerId] > 0 && player->unknown804 && player->unknown1420[20] && !noShips )
    {
      weights[0] = 1000 * dword_1A745C[3 * playerId] / (dword_1A745C[3 * playerId] + dword_1A7454[3 * playerId]);
      if ( threat > 0 )
        weights[0] *= 2;
    }
    if ( !dword_1AA1EC[colonyId].unknown4[1] )
    {
      if ( byte_1A724C[playerId] && spies <= 1 && player->techs[69] == 3 )
      {
        weights[1] = 100 * ((uint8_t)byte_1A724C[playerId] + 5) - 200 * spies;
        if ( threat > 0 )
          weights[1] /= threat * threat;
      }
      if ( byte_1A7285[2 * playerId] )
      {
        weights[3] = 100 * ((uint8_t)byte_1A7285[2 * playerId] + 10);
        if ( threat > 0 )
          weights[3] /= threat * threat;
      }
      if ( byte_1A7275[2 * playerId] && player->techs[189] == 3 && !noShips )
      {
        weights[4] = 100 * ((uint8_t)byte_1A7275[2 * playerId] + 5);
        if ( threat > 0 )
          weights[4] = 3 * weights[4] / 2;
      }
    }
    weights[5] = threat ? 350 - 100 * threat : 333;
    while ( count == start )
    {
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
      switch ( (int16_t)sub_FE96F(weights, 6) )
      {
        case -1:
        case 5:
          --count;
          break;
        case 0:
          if ( !OrderWarship(playerId, threat, waiting, &count, &doomStar, &noShips) )
            weights[0] = 0;
          break;
        case 1:
          if ( (uint8_t)IsColonyBlockaded_DF8C1(colony) || (int16_t)sub_CFEDC(colony) < 12 )
          {
            weights[1] = 0;
          }
          else
          {
            sub_D0CF2(waiting, pos, &count, -15);
            ++spies;
            --byte_1A724C[playerId];
          }
          break;
        case 2:   /* never chosen: the original does not set the weight (var_EC) */
          if ( !OrderRefit(playerId, threat, waiting, &count, &doomStar) )
            weights[2] = 0;
          break;
        case 3:
          if ( (uint8_t)IsColonyBlockaded_DF8C1(colony) || (int16_t)sub_CFEDC(colony) < 15 )
          {
            weights[3] = 0;
          }
          else
          {
            sub_D0CF2(waiting, pos, &count, -7);
            --byte_1A7285[2 * playerId];
          }
          break;
        case 4:
          if ( (uint8_t)IsColonyBlockaded_DF8C1(colony) || (int16_t)sub_CFEDC(colony) < 14 )
          {
            weights[4] = 0;
          }
          else if ( colony->buildings[22] )
          {
            CreateTransportDesign_5663E(playerId, &player->selectedBlueprint);
            if ( OrderShip(playerId, 5, waiting, pos, &count) == -1 )
            {
              noShips = true;
              weights[4] = 0;
            }
            else
            {
              --byte_1A7275[2 * playerId];
            }
          }
          else
          {
            sub_D0CF2(waiting, pos, &count, 22);
            --byte_1A7275[2 * playerId];
          }
          break;
      }
    }
  }
}


//----- (000D2754) --------------------------------------------------------
void sub_D2754(type_colony *a1)
{
  uint16_t v1; // dx

  if ( !(uint8_t)a1->isOutpost )
  {
    if ( a1->population )
    {
      v1 = (uint16_t)a1->buildQueue[0];
      if ( v1 >= 0xFFDAu && (v1 <= 0xFFDAu || v1 >= 0xFFFDu) )
        sub_D0B08((char *)a1);
    }
  }
}


//----- (000D2783) --------------------------------------------------------
void sub_D2783(char *a1, int a2)
{
  if ( !g_orion150 )   /* 1.50 D2797: nop */
    UpdateColony_E2A70((int)((uint8_t*)a1 - (uint8_t*)colonies_192B18) / 361, a2);
  sub_D0B08(a1);
}


//----- (000D27A7) --------------------------------------------------------
int sub_D27A7(type_planet *a1, type_player *a2)
{
  int value;
  int16_t pop;
  int16_t minerals;
  int16_t food;
  int scaled;
  _BOOL1 hostile;
  _BOOL1 tech131;

  if ( a1->type != 3 )
    return 0;
  pop = (int16_t)sub_E0B4F((int16_t *)a1, (int)(a2 - players_197F98));   /* wave 182: 0xD27E8 cwde / add edi, eax */
  if ( a2->techs[3] == 3 )
    pop += 5;
  if ( a2->traits[13] || g_orion150 )   /* 1.50 D27F7: jmp */
    pop += sub_E0A14(a1->size);
  minerals = (uint8_t)byte_DD4B5[a1->minerals];
  scaled = pop * ((uint8_t)byte_DD4B5[a1->minerals] + 1) / 3;
  hostile = a1->climate == 5 || a1->climate == 6;
  food = a1->foodbase;
  tech131 = a2->techs[131] == 3;
  if ( !a1->foodbase )
    food = a2->techs[29] == 3;
  if ( g_orion150 && food && !a1->foodbase )   /* 1.50 0D286A: sub_1E2C61 - byte 23CDDD */
    food = *Hook150_Eseg(0x23CDDD);
  value = 0;
  switch ( a2->traits[1] )
  {
    case 0:
      value = 2 * (int16_t)scaled + 75 * minerals;
      break;
    case 50:
      value = 3 * (int16_t)scaled + 70 * minerals;
      break;
    case 100:
      value = 4 * (int16_t)scaled + 65 * minerals;
      break;
    case 0xCE:
      value = 80 * minerals + (int16_t)scaled;
      break;
  }
  if ( !a2->traits[18] )
  {
    if ( a2->traits[17] )
      value += (g_orion150 ? 38 : 75) * food;   /* 1.50 D28DC: 26h */
    else
      value += (g_orion150 ? 75 : 150) * food;   /* 1.50 D28E4: 4Bh */
  }
  switch ( a1->special )
  {
    case 4:
      value += 1280;
      break;
    case 5:
      value += 2560;
      break;
    case 10:
      value += 640;
      break;
    case 11:
      value += 1600;
      break;
  }
  value = pop * value * ((uint8_t)byte_DD4B5[a1->minerals] + 7) / 10;
  if ( !hostile || !a2->traits[12] )
  {
    value = value * (100 - ((int)*((uint8_t *)&word_DD4BA + a1->climate) >> 2)) / 100;
    if ( hostile )
      value = 3 * value / 4;
  }
  switch ( a1->gravity )
  {
    case 0:
      if ( !a2->traits[10] )
        value = value * (tech131 + 18) / 20;
      break;
    case 1:
      if ( a2->traits[10] )
        value = value * (tech131 + 18) / 20;
      break;
    case 2:
      if ( !a2->traits[11] )
        value = value * (tech131 + 4) / 6;
      break;
  }
  value /= 64;
  if ( value >= 0xFFFF )
    return 0xFFFF;
  return value;
}


//----- (000D2A08) --------------------------------------------------------
int16_t sub_D2A08(type_colony *a1)
{
  int16_t count;
  int16_t k;
  int16_t i;
  int16_t best;
  int owner;
  unsigned int race;
  uint8_t races[8];

  /* the race with most colonists, if it clearly outnumbers the owner's */
  memset(races, 0, sizeof(races));
  count = 0;
  for ( k = a1->population - 1; k >= 0; --k )
  {
    race = a1->colonists[k] & 0xF;
    if ( race < 8 )
    {
      ++count;
      ++races[race];
    }
  }
  best = numPlayers_199998 - 1;
  for ( i = numPlayers_199998 - 2; i >= 0; --i )
  {
    if ( races[best] < races[i] )
      best = i;
  }
  if ( count < 2 * races[best] )
    return best;
  owner = a1->owner;
  if ( count >= 3 * races[owner] && races[best] && races[best] != races[owner] )
    return best;
  return a1->owner;
}


//----- (000D2AA9) --------------------------------------------------------
char sub_D2AA9( int a1, int a2, int a3)
{
  char v5; // cl
  int v6; // eax
  int v7; // eax
  int v8; // eax

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v5 = 0;
  v6 = CalcStarDistance_EBEB7(a2, a1);   /* wave 182: result was dropped */
  if ( v6 <= a3 )
    return 1;
  v7 = stars_19306C[a2].wormhole;
  if ( v7 != -1 )
  {
    v8 = CalcStarDistance_EBEB7(v7, a1);   /* wave 182: result was dropped */
    if ( v8 <= a3 )
      return 1;
  }
  return v5;
}


//----- (000D2AEA) --------------------------------------------------------
int sub_D2AEA(type_colony *a1, type_player *a2)
{
  int k;
  int owner;
  int p;
  int from;
  int range;
  int nearest;
  uint16_t value;

  if ( !difficulty_199CB0 )
    return 0;
  owner = a1->owner;
  if ( players_197F98[owner].techs[5] == 3 )
    return 0;
  range = players_197F98[owner].unknown804;
  from = planets_1930D4[a1->planet].star;
  p = (int)(a2 - players_197F98);
  value = 0;
  if ( owner == p )
  {
    for ( k = numStars_19999A - 1; k >= 0; --k )
    {
      if ( stars_19306C[k].spectralClass != 6 && sub_D2AA9(k, from, range) )
        value += ((~(1 << owner) & stars_19306C[k].hasColony) != 0 ? 120 : 80) / dword_1AA1F8[k].unknown1[owner][4];
    }
  }
  else
  {
    nearest = 10000;
    for ( k = numStars_19999A - 1; k >= 0; --k )
    {
      if ( sub_D2AA9(k, from, range) && ((stars_19306C[k].hasColony >> p) & 1) != 0 )
      {
        value += 100 / dword_1AA1F8[k].unknown1[owner][4];
        if ( dword_1AA1F8[k].unknown1[owner][4] < nearest )
          nearest = dword_1AA1F8[k].unknown1[owner][4];
      }
    }
    if ( value )   /* D2C84 test di, di / 400 / var_C */
      value += 400 / nearest;
  }
  return value;   /* wave 183: D2C97 mov eax, edi (was dropped) */
}


//----- (000D2CAE) --------------------------------------------------------
/* wave 183: rewritten from asm D2CAE-D3029 - Hex-Rays kept only the calls and
   dropped the whole value formula; the result (colony value for player a2,
   0..0xFFFF) fills off_183554 in sub_D302E and through it the AI star choice */
int sub_D2CAE(type_colony *a1, type_player *a2)
{
  int pidx = (int)(a2 - players_197F98);                                         /* var_8 */
  type_planet *planet = &planets_1930D4[a1->planet];                              /* edi */
  int owner = dword_1AA1EC[a1 - colonies_192B18].unknown0;                         /* bx */
  type_player *opl = &players_197F98[owner];                                      /* var_C */
  int m1, m2, avg, gas, r1, r2, r3, v, w = 0, s;
  int8_t ah;

  m1 = (int16_t)sub_E0B4F((int16_t *)planet, owner);
  m2 = (int16_t)sub_E0B4F((int16_t *)planet, pidx);
  avg = (m1 + m2 + 1) / 2;                                                       /* var_10 */
  gas = planet->climate == 5 || planet->climate == 6;                            /* var_4 */
  if ( a1->isOutpost )
    return (uint16_t)sub_D2AEA(a1, a2);   /* D2D63, eax of sub_D2AEA */
  r1 = (int16_t)sub_DE0C6((char *)a1, pidx, owner, 0) / 2;                       /* var_18 */
  r2 = (int16_t)sub_DED47((char *)a1, pidx, owner, 0);                           /* var_14 */
  r3 = (int16_t)sub_DFE77((char *)a1, pidx, owner, 0);
  v = r2 + r3;
  if ( opl->traits[18] )
    v *= 6;
  else if ( opl->traits[17] )
    v = (r3 + r1 + r2) * 4;
  else
    v = 3 * v + 6 * r1;
  switch ( a2->traits[1] )   /* var_28 stays as it was for other values (uninitialized in the original) */
  {
    case 0:    w = a1->population * 90 + avg * 10; break;
    case 50:   w = a1->population * 85 + avg * 15; break;
    case 100:  w = a1->population * 80 + avg * 20; break;
    case 0xCE: w = a1->population * 95 + avg * 5;  break;
    default: break;
  }
  v *= w;
  v = (avg + 100 - a1->population) * v / 100;
  if ( !gas || !opl->traits[12] )
  {
    v = (100 - ((uint8_t *)&word_DD4BA)[planet->climate] / 4) * v / 100;
    if ( gas )
      v = 3 * v / 4;
  }
  if ( (int16_t)a1->owner != (int16_t)pidx || !a1->buildings[25] )
  {
    ah = a2->techs[131] == 3;
    if ( planet->gravity == 0 ? !opl->traits[10] : planet->gravity == 1 ? opl->traits[10] != 0 : 0 )
      v = (ah + 12) * v / 16;
    else if ( planet->gravity == 2 && !opl->traits[11] )
      v = (ah + 6) * v / 12;
  }
  if ( a1->buildings[9] )
  {
    switch ( (int8_t)players_197F98[a1->owner].traits[0] / 2 )
    {
      case 0: v = 3 * v / 2; break;
      case 1: v = 4 * v / 3; break;
      case 2: v = 6 * v / 5; break;
      default: break;
    }
  }
  if ( planet->special == 4 )
    v += 1000;
  else if ( planet->special == 5 )
    v += 2000;
  v /= 64;
  if ( (uint8_t)difficulty_199CB0 >= 2u )
  {
    s = (uint16_t)sub_D2AEA(a1, a2);
    v += s / 8;
    if ( v < s )
      v = s;
  }
  if ( v >= 0xFFFF )
    v = 0xFFFF;
  return v;
}


//----- (000D302E) --------------------------------------------------------
void sub_D302E()
{
  int16_t p;
  int16_t i;
  int16_t value;
  type_planet *planet;

  memset(off_183554, 0, 5760);
  /* value of every planet in range for each player */
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    for ( i = numPlanets_1999A2 - 1; i >= 0; --i )
    {
      planet = &planets_1930D4[i];
      if ( ((dword_1AA200[planet->star] >> p) & 1) == 0 )
        continue;
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
      if ( planet->colony == -1 )
        value = sub_D27A7(planet, &players_197F98[p]);
      else
        value = (int16_t)sub_D2CAE(&colonies_192B18[planet->colony], &players_197F98[p]);   /* wave 183: D30F9 mov edx, eax */
      off_183554[p][i] = value;
    }
  }
}


//----- (000D3125) --------------------------------------------------------
void sub_D3125()
{
  int p;
  int k;
  int colony;
  int freeSum;
  int ownSum;
  int own;
  int other;
  int bonus;
  int16_t i;
  int16_t near;
  uint16_t *value;
  type_star *st;

  memset(off_183558, 0, 5760);
  /* planet values with the neighbours in the same system */
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    for ( i = numPlanets_1999A2 - 1; i >= 0; --i )
    {
      if ( !off_183554[p][i] )
        continue;
      st = &stars_19306C[planets_1930D4[i].star];
      freeSum = 0;
      other = 0;
      colony = planets_1930D4[i].colony;
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
      ownSum = 0;
      value = &off_183558[p][i];
      *value = off_183554[p][i];
      own = 0;
      for ( k = 4; k >= 0; --k )
      {
        near = st->planetIndex[k];
        if ( near == -1 || near == i )
          continue;
        if ( planets_1930D4[near].colony == -1 )
        {
          freeSum += off_183554[p][near];
        }
        else if ( colonies_192B18[planets_1930D4[near].colony].owner == p )
        {
          ++own;
          ownSum += off_183554[p][near];
        }
        else
        {
          ++other;
        }
      }
      bonus = freeSum / 8;
      if ( colony != -1 )
      {
        *value += bonus;
        *value = ownSum / 4 + *value;
        continue;
      }
      if ( own <= 0 )
        *value += bonus;
      else
        *value = *value * (planets_1930D4[i].size + 1) / 10;
      if ( other > 0 )
        *value = *value / (uint16_t)(other + 2);
    }
  }
}


//----- (000D3318) --------------------------------------------------------
int sub_D3318(int16_t *a1, int16_t *a2)
{
  type_ship *v2; // ebx
  type_ship *v3; // ecx
  int16_t v4; // di
  int16_t v5; // si
  int16_t v7; // si
  int16_t v8; // bx
  type_ship *v9; // eax
  type_ship *v10; // edx
  int16_t v11; // cx
  int16_t v12; // bx
  int16_t v13; // ax
  int16_t v14; // dx

  v2 = &ships_197F9C[*a1];
  v3 = &ships_197F9C[*a2];
  v4 = v2->owner;
  v5 = v3->owner;
  if ( v4 < v5 )
    return -1;
  if ( v5 < v4 )
    return 1;
  v7 = (uint16_t)v2->star;
  v8 = (uint16_t)v3->star;
  if ( v7 < v8 && v7 < 72 )
    return -1;
  if ( v8 < v7 && v8 < 72 )
    return 1;
  if ( v7 < 72 && v8 < 72 )
    return 0;
  v9 = &ships_197F9C[*a1];
  v10 = &ships_197F9C[*a2];
  v11 = v9->x;
  v12 = v10->x;
  if ( v11 < v12 )
    return -1;
  if ( v12 < v11 )
    return 1;
  v13 = v9->y;
  v14 = v10->y;
  if ( v13 < v14 )
    return -1;
  return v14 < v13;
}


//----- (000D33D1) --------------------------------------------------------
/* wave 184: rewritten from asm - returns ebx (D3568, the caller keeps it, D4E64);
   a2 = the caller's edx (2 * word_1AA218): idiv at D34A3 has no cdq, edx:eax is
   divided with edx = (a2 & ~0xFF) | [a1+22] (D3443 mov dl), then the remainder. */
int sub_D33D1(type_ship *a1, int a2)
{
  int16_t owner;
  int16_t k;
  int16_t weapon;
  int value;
  int result;
  uint8_t bestBeam;
  uint8_t bestOther;
  type_ai_player_tech *rec;
  int64_t dividend; // edx:eax

  owner = a1->owner;
  value = 0;
  if ( (int8_t)a1->design.builder != owner )
    return 0;
  /* how far the design is behind the player's best technology */
  rec = &dword_1AA1D0[owner];
  if ( a1->design.shield < rec->unknown0 )
    value = 10 * (rec->unknown0 - a1->design.shield);
  if ( a1->design.computer < rec->unknown4 )
    value += 7 * (rec->unknown4 - a1->design.computer);
  if ( a1->design.armor < rec->unknown2 )
    value += 5 * (rec->unknown2 - a1->design.armor);
  a2 = (a2 & ~0xFF) | a1->design.armor;   /* D3443 mov dl, [esi+16h] */
  bestBeam = 0;
  bestOther = 0;
  for ( k = 7; k >= 0; --k )
  {
    weapon = a1->design.weapons[k].type;
    if ( !weapon )
      continue;
    /* D34A3 idiv dword 100 without cdq: edx:eax */
    dividend = ((int64_t)a2 << 32) | (uint32_t)techFields_17D904[techs_17E079[weaponTypes_17F803[weapon].tech].field].cost;
    result = (int)(dividend / 100);
    a2 = (int)(dividend % 100);
    BYTE1(result) = weaponTypes_17F803[weapon].type;
    if ( BYTE1(result) )
    {
      if ( BYTE1(result) <= 2u && (uint8_t)result > bestOther )
        bestOther = result;
    }
    else if ( (uint8_t)result > bestBeam )
    {
      bestBeam = result;
    }
  }
  if ( bestBeam && bestBeam < rec->unknown12 )
    value += 8 * (rec->unknown12 - bestBeam);
  if ( bestOther && bestOther < rec->unknown14 )
    value += 6 * (rec->unknown14 - bestOther);
  /* D3559 repe cmpsb: same as the player's design -> 0 */
  if ( value && a1->design.size < 5u && !memcmp(a1, &players_197F98[owner].blueprints[a1->design.size], 99) )
    value = 0;
  return value;
}


//----- (000D356F) --------------------------------------------------------
int sub_D356F(int a1, int a2)
{
  return *(_DWORD *)(a1 + 2) - *(_DWORD *)(a2 + 2);
}


//----- (000D3576) --------------------------------------------------------
int16_t sub_D3576( int a1, int a2, int a3, _WORD *a4, int a5)
{
  int k;
  int dist;
  type_player *player;
  type_star *st;
  type_ai_route *route;

  a5 = (int8_t)a5;   /* wave 185: the stack byte arg_0 is read as a byte */
  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  a3 = (int16_t)a3;   /* wave 181: the original reads only the low word (movsx) */
  route = &dword_1AA1B8[a2][a3][a1];
  if ( route->unknown1 == 0xFF )
  {
    player = &players_197F98[a1];
    if ( player->unknown1420[20]
      && player->techs[99] != 3
      && player->techs[170] != 3
      && stars_19306C[a2].wormhole == -1
      && stars_19306C[a3].wormhole == -1
      && dword_1AA1E8[a2][a3][a1] != 0xFF )
    {
      dist = (CalcStarDistance_EBEB7(a2, a3) + player->unknown1420[20] - 1) / player->unknown1420[20];
      if ( dword_1AA1E8[a2][a3][a1] <= dist )
      {
        if ( ((dword_1AA214[a3] >> a1) & 1) != 0 )
        {
          route->unknown0 = dist;
          route->unknown1 = a3;
        }
        else
        {
          route->unknown1 = 72;
        }
        route->unknown2 = dist;
        route->unknown3 = a3;
      }
    }
    if ( route->unknown1 == 0xFF )
    {
      /* through a star in range */
      for ( k = numStars_19999A - 1; route->unknown0 > 1u && k >= 0; --k )
      {
        if ( ((dword_1AA200[k] >> a1) & 1) == 0 )
          continue;
        st = &stars_19306C[k];
        if ( k != a3
          && (st->spectralClass == 6 || st->special == 9 || ((st->hasColony >> a1) & 1) == 0 && st->hasColony) )
          continue;
        dist = dword_1AA1E8[a2][k][a1] + dword_1AA1E8[k][a3][a1];
        if ( ((dword_1AA214[k] >> a1) & 1) != 0 && dist < route->unknown0 )
        {
          route->unknown0 = dist;
          route->unknown1 = k == a2 ? a3 : k;
        }
        if ( dist < route->unknown2 )
        {
          route->unknown2 = dist;
          route->unknown3 = k == a2 ? a3 : k;
        }
      }
    }
    if ( route->unknown1 == 0xFF )
    {
      route->unknown1 = 72;
      if ( route->unknown3 == 0xFF )
        route->unknown3 = 72;
    }
  }
  if ( a4 )
  {
    if ( a5 && route->unknown3 < 0x48u )
      *a4 = route->unknown3;
    else if ( !a5 && route->unknown1 < 0x48u )
      *a4 = route->unknown1;
    else
      *a4 = -1;
  }
  return a5 ? route->unknown2 : route->unknown0;
}


//----- (000D383F) --------------------------------------------------------
int16_t sub_D383F( int a1, int a2, _WORD *a3)
{
  int k;
  int owner;
  int from;
  int dist;
  int16_t star;
  char special;
  type_ship *ship;
  type_star *st;
  type_ai_ship_route *route;

  a2 = (int16_t)a2;   /* edx spilled to var_24 (word ptr): read as a word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  ship = &ships_197F9C[a1];
  route = &dword_1AA1C0[a1][a2];
  special = GetBit_1276F0(ship->design.specials, 0xBu);
  if ( route->unknown1 == 0xFF )
  {
    if ( ship->star >= 72 && ship->star < 1000 )
    {
      /* in flight: through a star in range */
      owner = ship->owner;
      from = ship->star - 500;
      for ( k = numStars_19999A - 1; route->unknown0 > 1u && k >= 0; --k )
      {
        if ( ((dword_1AA214[k] >> owner) & 1) == 0 && (((dword_1AA200[k] >> owner) & 1) == 0 || !special) )
          continue;
        st = &stars_19306C[k];
        if ( a2 != k
          && k != from
          && (st->spectralClass == 6 || st->special == 9 || ((st->hasColony >> owner) & 1) == 0 && st->hasColony) )
          continue;
        if ( sub_EB7FD((int16_t)ship->x, (int16_t)ship->y, (int16_t)st->x, (int16_t)st->y) )
          continue;
        dist = dword_1AA1E8[k][a2][owner] + dword_1AA1B4[a1][k];
        if ( dist < route->unknown0 )
        {
          route->unknown0 = dist;
          route->unknown1 = k;
        }
      }
      if ( route->unknown1 == 0xFF )
        route->unknown1 = 72;
    }
    else
    {
      if ( ship->star >= 72 )
        star = FindStarAt_7A3E3(ship->x, ship->y);
      else
        star = (uint16_t)ship->star;
      route->unknown0 = sub_D3576(ship->owner, star, a2, a3, special);
      route->unknown1 = (uint8_t)*a3;
    }
  }
  if ( a3 )
  {
    if ( route->unknown1 >= 0x48u )
      *a3 = -1;
    else
      *a3 = route->unknown1;
  }
  return route->unknown0;
}


//----- (000D3A68) --------------------------------------------------------
char *sub_D3A68( int a1, uint8_t *a2, uint8_t *a3)
{
  int k;
  int owner;
  int dx;
  int dy;
  int dist;
  int16_t i;
  int16_t x;
  int16_t y;
  type_star *st;
  uint32_t range2[8];
  uint32_t range3[8];

  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  x = stars_19306C[a1].x;
  y = stars_19306C[a1].y;
  memset(a2, 0, 8);
  memset(a3, 0, 8);
  for ( i = numPlayers_199998 - 1; i >= 0; --i )
  {
    dist = 900 * players_197F98[i].unknown804 * players_197F98[i].unknown804;
    range2[i] = dist;
    range3[i] = 9 * dist / 4;
  }
  /* a2[p] / a3[p]: a colony of player p within its range / 1.5 times its range */
  for ( k = numColonies_199996 - 1; k >= 0; --k )
  {
    owner = colonies_192B18[k].owner;
    if ( owner == -1 || a2[owner] )
      continue;
    st = &stars_19306C[planets_1930D4[colonies_192B18[k].planet].star];
    dx = (int16_t)st->x - x;
    dy = (int16_t)st->y - y;
    dist = dy * dy + dx * dx;
    if ( (uint32_t)dist <= range3[owner] )
    {
      a3[owner] = 1;
      if ( (uint32_t)dist <= range2[owner] )
        a2[owner] = 1;
    }
  }
  return (char *)colonies_192B18;
}


//----- (000D3BA0) --------------------------------------------------------
void sub_D3BA0()
{
  int star;
  int k;
  int p;
  int owner;
  int16_t q;
  uint8_t policy;
  uint8_t *counts;
  uint8_t inRange[8];
  uint8_t nearRange[8];

  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    for ( k = numColonies_199996 - 1; k >= 0; --k )
    {
      owner = colonies_192B18[k].owner;
      if ( owner != -1
        && sub_D2AA9(star, planets_1930D4[colonies_192B18[k].planet].star, players_197F98[owner].unknown804) )
        ++dword_1AA1F8[star].unknown1[owner][4];
    }
    sub_D3A68(star, inRange, nearRange);
    /* per player with a colony here: the other players around, by foreign policy */
    for ( p = numPlayers_199998 - 1; p >= 0; --p )
    {
      counts = dword_1AA1F8[star].unknown1[p];
      if ( ((stars_19306C[star].hasColony >> p) & 1) == 0 )
        continue;
      for ( q = numPlayers_199998 - 1; q >= 0; --q )
      {
        if ( q == p || players_197F98[q].eliminated )
          continue;
        if ( inRange[q] )
        {
          policy = players_197F98[p].foreignPolicies[q];
          if ( !policy )
            ++counts[1];
          else if ( policy <= 3u )
            ++counts[0];
          else if ( policy <= 6u )
            ++counts[2];
        }
        else if ( nearRange[q] )
        {
          ++counts[3];
        }
      }
    }
  }
}


//----- (000D3D34) --------------------------------------------------------
void sub_D3D34(int a1, int a2)
{
  int16_t s;
  int16_t i;
  int16_t m;
  int p;
  int q;
  int k;
  int e;
  int owner;
  int star;
  int eta;
  int found;
  int dist;
  int value;
  int limit;
  int16_t best;
  int16_t maxCount;
  int16_t from;
  int16_t near;
  uint8_t bit;
  uint8_t mask;
  uint8_t policy;
  int special;
  char inNebula;
  uint32_t firepower;
  uint32_t threat;
  uint32_t sum;
  type_ship *ship;
  type_star *st;
  type_colony *col;
  type_rec_1AA1EC *colInfo;
  type_rec_1AA204 *rec;
  type_ai_ship_list *list;
  int16_t *slot;
  int16_t bestValue[72][8];
  int16_t bestPlanet[72][8];
  uint8_t allied[8][8];
  uint32_t range2[8];
  uint32_t range3[8];
  char travelRec[16];    /* the 16-byte record CalcFleetTravel_FF799 fills */
  int16_t travel[2];

  nullsub_14(a1);
  MarkBlock_1112EC(mainPool_192ED4, 8000);
  dword_1AA1DC = (uint16_t (*)[8])AllocateNextBlock_110D3C(mainPool_192ED4, 8000);
  dword_1AA1F4 = (uint16_t (*)[8])AllocateNextBlock_110D3C(mainPool_192ED4, 8000);
  dword_1AA1FC = (uint16_t (*)[4])AllocateNextBlock_110D3C(mainPool_192ED4, 4000);
  dword_1AA1BC = (uint16_t (*)[8])AllocateNextBlock_110D3C(mainPool_192ED4, 5760);
  dword_1AA210 = (uint32_t (*)[8])AllocateNextBlock_110D3C(mainPool_192ED4, 2304);
  dword_1AA1E0 = (uint32_t (*)[8])AllocateNextBlock_110D3C(mainPool_192ED4, 2304);
  dword_1AA1E8 = (uint8_t (*)[72][8])AllocateNextBlock_110D3C(mainPool_192ED4, 41472);
  dword_1AA1B8 = (type_ai_route (*)[72][8])AllocateNextBlock_110D3C(mainPool_192ED4, 0x28800);
  dword_1AA1B4 = (uint8_t (*)[72])AllocateNextBlock_110D3C(mainPool_192ED4, 36000);
  dword_1AA1C0 = (type_ai_ship_route (*)[72])AllocateNextBlock_110D3C(mainPool_192ED4, 72000);
  dword_1AA208 = (uint32_t (*)[8][8][10])AllocateNextBlock_110D3C(mainPool_192ED4, 0x2D000);
  dword_1AA1EC = (type_rec_1AA1EC *)AllocateNextBlock_110D3C(mainPool_192ED4, 1750);
  dword_1AA204 = (type_rec_1AA204 *)AllocateNextBlock_110D3C(mainPool_192ED4, 464);
  dword_1AA1F8 = (type_ai_star_info *)AllocateNextBlock_110D3C(mainPool_192ED4, 3528);
  dword_1AA214 = (uint8_t *)AllocateNextBlock_110D3C(mainPool_192ED4, 72);
  dword_1AA200 = (uint8_t *)AllocateNextBlock_110D3C(mainPool_192ED4, 72);
  dword_1AA1F0 = (uint32_t (*)[8][8][10])AllocateNextBlock_110D3C(mainPool_192ED4, 0x2D000);
  dword_1AA1E4 = (uint8_t (*)[8][10])AllocateNextBlock_110D3C(mainPool_192ED4, 5760);
  dword_1AA1D8 = (uint8_t (*)[10])AllocateNextBlock_110D3C(mainPool_192ED4, 720);
  dword_1AA20C = (uint8_t (*)[8])AllocateNextBlock_110D3C(mainPool_192ED4, 576);
  dword_1AA1D4 = (int16_t *)AllocateNextBlock_110D3C(mainPool_192ED4, 1000);
  off_183554 = (uint16_t (*)[360])&unk_1A8B34;
  dword_1AA1C8 = (int16_t (*)[73])AllocateNextBlock_110D3C(mainPool_192ED4, 1168);
  dword_1AA1D0 = (type_ai_player_tech *)AllocateNextBlock_110D3C(mainPool_192ED4, 168);
  dword_1AA1C4 = (type_ai_ship_list *)AllocateNextBlock_110D3C(mainPool_192ED4, 24016);
  dword_1AA1CC = (uint32_t *)AllocateNextBlock_110D3C(mainPool_192ED4, 2000);
  memset(dword_1AA204, 0, 464);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  memset(dword_1AA1DC, 0, 8000);
  memset(dword_1AA1F4, 0, 8000);
  memset(dword_1AA1FC, 0, 4000);
  memset(dword_1AA1F0, 0, 0x2D000);
  memset(dword_1AA1E4, 0, 5760);
  memset(dword_1AA1D8, 0, 720);
  memset(dword_1AA20C, 0, 576);

  /* firepower of every ship against every other player, by star and turns to arrive */
  for ( s = numShips_199994 - 1; s >= 0; --s )
  {
    ship = &ships_197F9C[s];
    if ( (int8_t)ship->status >= 3 )
      continue;
    owner = ship->owner;
    star = -1;
    eta = -1;
    if ( !ship->status )
    {
      star = ship->star;
      eta = 0;
    }
    else if ( ship->status == 1 )
    {
      eta = ship->eta;
      star = ship->star - 500;
    }
    else if ( ship->status == 2 )
    {
      eta = 0;
      star = (int16_t)FindStarAt_7A3E3(ship->x, ship->y);
    }
    if ( star >= numStars_19999A )
      continue;
    inNebula = stars_19306C[star].inNebula;
    if ( owner < 8 && eta < 10 && players_197F98[owner].objective == 100 )
      dword_1AA1D8[star][eta] = 1;
    for ( p = numPlayers_199998 - 1; p >= 0; --p )
    {
      if ( p == owner || players_197F98[p].eliminated )
        continue;
      if ( !ship->design.type )
      {
        dword_1AA1DC[s][p] = CalcShipFirepowerVsShields_5EF17(s, p);
        dword_1AA204[owner].unknown26[p] += dword_1AA1DC[s][p];
        dword_1AA1F4[s][p] = CalcShipRawFirepower_5EF09(s, p);
        sub_5F379(s, dword_1AA1FC[s]);
        ServiceAudioTick_FE8BE(0, 0, 0, 0);
        if ( owner < 8 && eta < 10 )
          dword_1AA1F0[star][owner][p][eta] += (inNebula ? dword_1AA1F4 : dword_1AA1DC)[s][p];
      }
      if ( owner < 8 )
      {
        if ( eta < 10 )
          dword_1AA1E4[star][owner][eta] = 1;
        if ( !players_197F98[owner].traits[28] && !dword_1AA20C[star][owner] && !sub_5D3DB(s) )
          dword_1AA20C[star][owner] = 1;
      }
    }
  }
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
    memset(players_197F98[p].unknown1516, 0, 32);
  for ( s = numShips_199994 - 1; s >= 0; --s )
  {
    owner = ships_197F9C[s].owner;
    if ( owner < 8 )
    {
      for ( p = numPlayers_199998 - 1; p >= 0; --p )
        players_197F98[owner].unknown1516[p] += dword_1AA1DC[s][p];
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* what arrives within n turns also arrives within n + 1 */
  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    for ( eta = 0; eta < 9; ++eta )
    {
      for ( owner = numPlayers_199998 - 1; owner >= 0; --owner )
      {
        for ( p = numPlayers_199998 - 1; p >= 0; --p )
        {
          dword_1AA1F0[star][owner][p][eta + 1] += dword_1AA1F0[star][owner][p][eta];
          if ( dword_1AA1E4[star][owner][eta] )
            dword_1AA1E4[star][owner][eta + 1] = 1;
        }
      }
      if ( dword_1AA1D8[star][eta] )
        dword_1AA1D8[star][eta + 1] = 1;
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* stars in range of the colonies of each player */
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    dist = 30 * players_197F98[p].unknown804;
    range2[p] = dist * dist;
    dist = 90 * players_197F98[p].unknown804;
    range3[p] = dist / 2 * (dist / 2);
  }
  memset(dword_1AA214, 0, 72);
  memset(dword_1AA200, 0, 72);
  for ( i = numColonies_199996 - 1; i >= 0; --i )
  {
    col = &colonies_192B18[i];
    if ( col->planet == -1 )
      continue;
    st = &stars_19306C[planets_1930D4[col->planet].star];
    for ( k = numStars_19999A - 1; k >= 0; --k )
    {
      int16_t dy = st->y - stars_19306C[k].y;
      int16_t dx = st->x - stars_19306C[k].x;
      dist = dy * dy + dx * dx;
      if ( (uint32_t)dist <= range3[col->owner] && !GetBit_1276F0(st->blackHoleBlocks, k) )
      {
        dword_1AA200[k] |= 1 << (uint8_t)col->owner;
        if ( (uint32_t)dist <= range2[col->owner] && !GetBit_1276F0(st->blackHoleBlocks, k) )
          dword_1AA214[k] |= 1 << (uint8_t)col->owner;
      }
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* travel times between the stars in range */
  memset(dword_1AA1E8, 255, 41472);
  memset(dword_1AA1B8, 255, 0x28800);
  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    for ( p = numPlayers_199998 - 1; p >= 0; --p )
    {
      if ( ((dword_1AA200[star] >> p) & 1) == 0 )
        continue;
      for ( k = numStars_19999A - 1; k >= 0; --k )
      {
        if ( ((dword_1AA200[k] >> p) & 1) != 0 )
        {
          dword_1AA1E8[star][k][p] = sub_FFBD6(p, (int16_t)star, k);
          ServiceAudioTick_FE8BE(0, 0, 0, 0);
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* turns for each moving ship to the stars in range */
  memset(dword_1AA1B4, 255, 36000);
  memset(dword_1AA1C0, 255, 72000);
  for ( s = numShips_199994 - 1; s >= 0; --s )
  {
    ship = &ships_197F9C[s];
    if ( ship->status != 1 )
      continue;
    from = (int16_t)sub_1003F2((int)(intptr_t)ship, 0);
    dword_1AA1B4[s][from] = ship->eta;
    if ( !sub_FF6BE(ship) )
      continue;
    travel[1] = -1;
    travel[0] = s;
    bit = 1 << ship->owner;
    for ( k = numStars_19999A - 1; k >= 0; --k )
    {
      if ( (bit & dword_1AA200[k]) != 0 && k != from )
      {
        CalcFleetTravel_FF799(travel, k, travelRec);
        dword_1AA1B4[s][k] = travelRec[4];
        ServiceAudioTick_FE8BE(0, 0, 0, 0);
      }
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* colonies */
  memset(dword_1AA1EC, 0, 1750);
  for ( i = numColonies_199996 - 1; i >= 0; --i )
  {
    col = &colonies_192B18[i];
    if ( col->owner == -1 )
      continue;
    colInfo = &dword_1AA1EC[i];
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    colInfo->unknown4[2] = 0;
    for ( k = col->population - 1; k >= 0; --k )
    {
      if ( ((col->colonists[k] >> 8) & 4) != 0 )
        ++colInfo->unknown4[2];
    }
    colInfo->unknown0 = sub_D2A08(col);
    colInfo->unknown1 = sub_E0C1D((char *)col, colInfo->unknown0);
    if ( !players_197F98[colInfo->unknown0].traits[18] || !players_197F98[col->owner].traits[18] )
      colInfo->unknown2[0] = 1;
    if ( !players_197F98[colInfo->unknown0].traits[23] )
      colInfo->unknown4[0] = 1;
  }
  for ( i = numColonies_199996 - 1; i >= 0; --i )
  {
    owner = colonies_192B18[i].owner;
    if ( owner == -1 )
      continue;
    star = planets_1930D4[colonies_192B18[i].planet].star;
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    found = 0;
    p = numPlayers_199998;
    do
    {
      --p;
      if ( p != owner && dword_1AA1E4[star][p][9] )
      {
        found = 1;
        dword_1AA1EC[i].unknown4[1] = 1;
      }
    }
    while ( p > 0 && !found );
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* stars */
  memset(dword_1AA1F8, 0, 3528);
  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    for ( k = 4; k >= 0; --k )
    {
      if ( stars_19306C[star].planetIndex[k] != -1 )
        ++dword_1AA1F8[star].unknown0;
    }
    for ( p = numPlayers_199998 - 1; p >= 0; --p )
    {
      if ( players_197F98[p].objective == 100 || players_197F98[p].eliminated )
        continue;
      if ( ((dword_1AA200[star] >> p) & 1) == 0 )
        continue;
      for ( q = numPlayers_199998 - 1; ; --q )
      {
        if ( q != p && dword_1AA1E4[star][q][9] )
        {
          dword_1AA1F8[star].unknown1[p][5] = 1;
          break;
        }
        if ( q <= 0 )
          break;
      }
    }
  }
  sub_D3BA0();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* players */
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    rec = &dword_1AA204[p];
    for ( k = numStars_19999A - 1; k >= 0; --k )
    {
      st = &stars_19306C[k];
      if ( ((st->hasColony >> p) & 1) != 0 )
      {
        ++rec->unknown6;
        if ( ((st->blockaded >> p) & 1) != 0 )
          ++rec->unknown8;
      }
    }
    for ( q = numPlayers_199998 - 1; q >= 0; --q )
    {
      if ( q == p )
        continue;
      found = 0;
      if ( players_197F98[p].playerContacts[q] )
      {
        found = 1;
        ++rec->unknown10;
      }
      else
      {
        mask = (1 << q) | (1 << p);
        for ( k = numStars_19999A - 1; k >= 0; --k )
        {
          if ( dword_1AA1F8[k].unknown0 && (mask & dword_1AA200[k]) == mask )
          {
            found = 1;
            break;
          }
        }
      }
      if ( found )
      {
        ++rec->unknown12;
        rec->unknown14[q] = 1;
      }
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  for ( i = numColonies_199996 - 1; i >= 0; --i )
  {
    col = &colonies_192B18[i];
    if ( col->owner == -1 )
      continue;
    ++dword_1AA204[col->owner].unknown0;
    if ( ((stars_19306C[planets_1930D4[col->planet].star].blockaded >> col->owner) & 1) != 0 )
      ++dword_1AA204[col->owner].unknown4;
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  maxCount = 0;
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    if ( maxCount < dword_1AA204[p].unknown0 )
      maxCount = dword_1AA204[p].unknown0;
  }
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
    dword_1AA204[p].unknown2 = maxCount - dword_1AA204[p].unknown0;
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_D302E();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_D3125();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  sub_DC47C(dword_1AA1D0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* the ships of every player, combat ships sorted by value */
  word_1AA218 = 0;
  memset(dword_1AA1C4, 0, 24016);
  memset(dword_1AA1CC, 0, 2000);
  for ( s = numShips_199994 - 1; s >= 0; --s )
  {
    ship = &ships_197F9C[s];
    if ( ship->design.type || ship->owner >= numPlayers_199998 || (int8_t)ship->status >= 3 || ship->mission == 4 )
      continue;
    value = 2 * word_1AA218;   /* edx of sub_D33D1 (its idiv without cdq) */
    dword_1AA1D4[word_1AA218++] = s;
    if ( !ship->status )
    {
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
      dword_1AA1CC[s] = sub_D33D1(ship, value);
      list = &dword_1AA1C4[ship->owner];
      list->unknown2[list->unknown0].unknown2 = dword_1AA1CC[s];
      if ( list->unknown2[list->unknown0].unknown2 )
      {
        list->unknown2[list->unknown0].unknown0 = s;
        ++list->unknown0;
      }
    }
  }
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    qsort(dword_1AA1C4[p].unknown2, dword_1AA1C4[p].unknown0, 6, sub_D356F);   /* vlna 84: komparator z asm */
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  memset(dword_1AA1C8, -1, 1168);
  qsort(dword_1AA1D4, word_1AA218, 2, sub_D3318);   /* vlna 84: komparator z asm */
  for ( m = 0; m < word_1AA218; ++m )
  {
    ship = &ships_197F9C[dword_1AA1D4[m]];
    if ( ship->star >= 72 )
      slot = &dword_1AA1C8[ship->owner][numStars_19999A];
    else
      slot = &dword_1AA1C8[ship->owner][ship->star];
    if ( *slot == -1 )
      *slot = m;
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* firepower that can reach each star within n turns */
  memset(dword_1AA208, 0, 0x2D000);
  for ( i = word_1AA218 - 1; i >= 0; --i )
  {
    s = dword_1AA1D4[i];
    ship = &ships_197F9C[s];
    special = GetBit_1276F0(ship->design.specials, 0xBu);
    star = ship->star;
    owner = ship->owner;
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    if ( ship->status == 10 || star < numStars_19999A )
    {
      eta = 0;
    }
    else if ( star < 1000 )
    {
      star -= 500;
      eta = ship->eta;
    }
    else
    {
      eta = 0;
      star = (int16_t)FindStarAt_7A3E3((int16_t)ship->x, (int16_t)ship->y);
    }
    inNebula = stars_19306C[star].inNebula;
    for ( p = numPlayers_199998 - 1; p >= 0; --p )
    {
      if ( owner == p )
        continue;
      for ( k = numStars_19999A - 1; k >= 0; --k )
      {
        if ( ((dword_1AA200[k] >> p) & 1) != 0 || k == star )
        {
          for ( e = sub_D3576(owner, star, k, 0, special) + eta; e < 10; ++e )
            dword_1AA208[k][owner][p][e] += (inNebula ? dword_1AA1F4 : dword_1AA1DC)[s][p];
        }
      }
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  memset(dword_1AA1BC, 0, 5760);
  for ( i = numPlanets_1999A2 - 1; i >= 0; --i )
  {
    k = planets_1930D4[i].colony;
    if ( k != -1 )
    {
      owner = colonies_192B18[k].owner;
      dword_1AA1BC[i][owner] = off_183554[owner][i];
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);

  /* threat to and value of the colonies of each player at each star */
  memset(dword_1AA1E0, 0, 2304);
  memset(dword_1AA210, 0, 2304);
  memset(bestPlanet, -1, sizeof(bestPlanet));
  memset(bestValue, 0, sizeof(bestValue));
  memset(allied, 0, 64);
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    found = 0;
    for ( q = numPlayers_199998 - 1; q >= 0; --q )
    {
      if ( players_197F98[q].objective == 100 )
        allied[p][q] = 1;
      policy = players_197F98[p].foreignPolicies[q];
      if ( policy >= 4u && policy <= 6u )
        found = 1;
    }
    if ( !found )
      memset(allied[p], 1, 8);
    allied[p][p] = 0;
  }
  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    st = &stars_19306C[star];
    if ( !st->hasColony )
      continue;
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    for ( k = 4; k >= 0; --k )
    {
      near = st->planetIndex[k];
      if ( near == -1 || planets_1930D4[near].colony == -1 )
        continue;
      owner = colonies_192B18[planets_1930D4[near].colony].owner;
      if ( bestValue[star][owner] < dword_1AA1BC[near][owner] )
      {
        bestPlanet[star][owner] = near;
        bestValue[star][owner] = dword_1AA1BC[near][owner];
      }
    }
    for ( p = numPlayers_199998 - 1; p >= 0; --p )
    {
      if ( bestPlanet[star][p] == -1 )
        continue;
      best = bestPlanet[star][p];
      threat = 0;
      sum = 0;
      for ( q = numPlayers_199998 - 1; q >= 0; --q )
      {
        if ( !allied[p][q] )
          continue;
        limit = 8;
        if ( 5 * (int16_t)dword_1AA204[q].unknown6 < (int16_t)dword_1AA204[p].unknown6 )
          limit = dword_1AA204[q].unknown6 == 1 ? 1 : 4;
        ServiceAudioTick_FE8BE(0, 0, 0, 0);
        for ( k = numStars_19999A - 1; k >= 0; --k )
        {
          firepower = dword_1AA208[k][q][p][0];
          if ( firepower )
          {
            dist = sub_D3576(q, k, star, 0, 1);
            if ( dist < limit )
              threat += firepower / (dist + 1);
          }
        }
      }
      for ( i = numPlanets_1999A2 - 1; i >= 0; --i )
      {
        if ( i != best && sub_D3576(p, star, planets_1930D4[i].star, 0, 0) <= 2 )
        {
          ServiceAudioTick_FE8BE(0, 0, 0, 0);
          sum += dword_1AA1BC[i][p];
        }
      }
      value = bestValue[star][p] + (sum >> 4);
      dword_1AA210[star][p] = value;
      threat = (threat + 7) >> 3;
      dword_1AA1E0[star][p] = ((unsigned int)(value + 7) >> 3) * threat;
    }
  }
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
    sub_DBE84(p);

  /* surrender offers */
  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    for ( k = numStars_19999A - 1; k >= 0; --k )
    {
      st = &stars_19306C[k];
      if ( st->surrenderTo[p] >= 8 )
      {
        q = st->surrenderTo[p] - 8;
        st->surrenderTo[p] = -1;
        if ( !players_197F98[p].eliminated && !players_197F98[q].eliminated && CanGiveStarSystem_E4A09(k, p, q) )
          sub_E4AB3(k, p, q);
      }
    }
  }
  nullsub_14(0);
  for ( k = numStars_19999A - 1; k >= 0; --k )
    stars_19306C[k].justVisited = 0;
}


//----- (000D574D) --------------------------------------------------------
_DWORD *sub_D574D(int a1, int a2)
{
  nullsub_14(a1);
  return ReleaseBlock_1113CC(mainPool_192ED4, a2);
}


//----- (000D5761) --------------------------------------------------------
int CompareColoniesByBlockade_D5761(uint8_t *a1, uint8_t *a2)
{
  type_colony *v2; // ebx
  int v3; // edx

  v2 = &colonies_192B18[*a1];
  v3 = (uint8_t)IsColonyBlockaded_DF8C1(&colonies_192B18[*a2]);
  return v3 - (uint8_t)IsColonyBlockaded_DF8C1(v2);
}


//----- (000D5795) --------------------------------------------------------
int sub_D5795()
{
  type_colony *v0; // ebx
  int result; // eax

  word_1AA238 = 0;
  word_1AA23A = 0;
  word_1AA236 = 0;
  memset(dword_1AA22C, 0, 13 * numColonies_199996);
  v0 = &colonies_192B18[numColonies_199996];
  while ( v0 > colonies_192B18 )
  {
    --v0;
    if ( v0->owner == word_1AA234 && !IsEvent25AtColony_2341E((int)(v0 - colonies_192B18)) && !v0->isOutpost )
    {
      *(_BYTE *)(dword_1AA22C + 13 * word_1AA238) = (int)(v0 - colonies_192B18);
      if ( (uint8_t)IsColonyBlockaded_DF8C1(v0) )
        ++word_1AA23A;
      else
        ++word_1AA236;
      ++word_1AA238;
    }
  }
  qsort(dword_1AA22C, word_1AA238, 13, CompareColoniesByBlockade_D5761);   /* vlna 84: komparator z asm */
  dword_1AA220 = dword_1AA22C;
  result = 13 * word_1AA23A + dword_1AA22C;
  dword_1AA230 = result;
  return result;
}


//----- (000D589B) --------------------------------------------------------
void sub_D589B()
{
  uint8_t *i; // edx

  for ( i = (uint8_t *)(13 * word_1AA238 + dword_1AA22C);
        (unsigned int)i > dword_1AA22C;
        sub_D2754(&colonies_192B18[*i]) )
  {
    i -= 13;
  }
}


//----- (000D58D4) --------------------------------------------------------
int16_t sub_D58D4( int a1)
{
  int v1; // eax
  uint8_t *v2; // esi
  type_colony *v3; // ecx
  int v4; // eax
  int v5; // edx
  uint8_t v6; // dl
  int16_t v7; // bx
  /* wave 182: v9..v21 are one 50-byte record in the frame (ebp-38h) */
  _BYTE blkD58D4_v9[50];
#define v9 ((_BYTE *)(blkD58D4_v9 + 0))
#define v10 (*(char *)(blkD58D4_v9 + 25))
#define v11 (*(char *)(blkD58D4_v9 + 29))
#define v12 (*(char *)(blkD58D4_v9 + 30))
#define v13 (*(char *)(blkD58D4_v9 + 31))
#define v14 (*(char *)(blkD58D4_v9 + 32))
#define v15 (*(char *)(blkD58D4_v9 + 33))
#define v16 (*(char *)(blkD58D4_v9 + 34))
#define v17 (*(char *)(blkD58D4_v9 + 35))
#define v18 (*(char *)(blkD58D4_v9 + 36))
#define v19 (*(char *)(blkD58D4_v9 + 39))
#define v20 (*(char *)(blkD58D4_v9 + 43))
#define v21 (*(char *)(blkD58D4_v9 + 49))
  char v22; // [esp+34h] [ebp-4h]

  v22 = a1;
  v1 = 13 * word_1AA238;
  v2 = (uint8_t *)(v1 + dword_1AA22C);
  while ( (unsigned int)v2 > dword_1AA22C )
  {
    v2 -= 13;
    v3 = &colonies_192B18[*v2];
    if ( !v22 )
    {
      v4 = v3->buildQueue[0];
      if ( v4 != -1 )
      {
        v1 = v4 != -3 && v4 != -2 && v4 != -10;
        if ( v1 )
          continue;
      }
    }
    v1 = v3->buildQueue[0];
    if ( v1 <= -100 )
    {
      v5 = -129 * (v1 + 100);
      LOWORD(v1) = (uint8_t*)ships_197F9C;
      if ( *(_BYTE *)(v5 + (uint8_t*)ships_197F9C + 100) == 4 )
        return v1;
    }
    memset(v9, 0, 50);
    v21 = 55;
    if ( v3->population >= 5u && dword_1AA21C->techs[164] == 3 && !v3->buildings[39] )
      v19 = v3->population + 25;
    if ( v3->population >= 5u && dword_1AA21C->techs[135] == 3 && !v3->buildings[29] )
      v11 = v3->population + 20;
    if ( dword_1AA21C->techs[178] == 3 && !v3->buildings[43] )
      v20 = 20;
    if ( dword_1AA21C->techs[87] == 3 && !v3->buildings[21] )
      v9[21] = 20;
    if ( dword_1AA21C->techs[22] == 3 && !v3->buildings[7] )
      v9[7] = 35;
    if ( dword_1AA21C->techs[156] == 3 && !v3->buildings[36] )
      v18 = 20;
    if ( dword_1AA21C->techs[49] == 3 && !v3->buildings[12] )
      v9[12] = 10;
    if ( dword_1AA21C->techs[154] == 3 && !v3->buildings[34] )
      v16 = 7;
    if ( v3->population >= 5u && dword_1AA21C->techs[152] == 3 && !v3->buildings[33] )
      v15 = v3->population + 15;
    if ( v3->population >= 5u && !dword_1AA21C->unknown1420[17] )
    {
      if ( dword_1AA21C->techs[155] == 3 && !v3->buildings[35] )
        v17 = 20;
      if ( dword_1AA21C->techs[136] == 3 && !v3->buildings[30] )
        v12 = 10;
    }
    if ( (int8_t)players_197F98[((uint8_t*)dword_1AA21C - (uint8_t*)players_197F98) / 3753].traits[0] / 2 != 3 )
    {
      if ( (unsigned int)((int8_t)players_197F98[((uint8_t*)dword_1AA21C - (uint8_t*)players_197F98) / 3753].traits[0] / 2) <= 1 )
      {
        if ( dword_1AA21C->techs[103] == 3 && !v3->buildings[22] && !v3->buildings[2] )
          v9[22] = 37;
        if ( dword_1AA21C->techs[14] == 3 && !v3->buildings[2] && !v3->buildings[22] )
          v9[2] = 10;
      }
      if ( v3->population >= 3u && dword_1AA21C->techs[86] == 3 && !v3->buildings[20] )
        v9[20] = v3->population + 25;
      if ( v3->population >= 3u && dword_1AA21C->techs[141] == 3 && !v3->buildings[31] )
        v13 = v3->population + 10;
    }
    if ( dword_1AA21C->techs[61] == 3 && !v3->buildings[15] )
      v9[15] = 30;
    if ( v3->pollution >= 5 && !v2[12] )
    {
      if ( dword_1AA21C->techs[50] == 3 && !v3->buildings[13] )
        v9[13] = ISqrt_134C92(v3->pollution) + 8;
      if ( dword_1AA21C->techs[19] == 3 && !v3->buildings[5] )
        v9[5] = ISqrt_134C92(v3->pollution) + 8;
      if ( dword_1AA21C->techs[142] == 3 && !v3->buildings[32] )
        v14 = 10;
    }
    if ( dword_1AA21C->techs[131] == 3 && !v3->buildings[25] )
    {
      v6 = planets_1930D4[v3->planet].gravity;
      if ( v6 )
      {
        if ( v6 <= 1u )
        {
          if ( !dword_1AA21C->traits[10] )
            goto LABEL_94;
LABEL_89:
          v10 = 10;
          goto LABEL_94;
        }
        if ( v6 == 2 && !dword_1AA21C->traits[11] )
          v10 = 20;
      }
      else if ( !dword_1AA21C->traits[10] )
      {
        goto LABEL_89;
      }
    }
LABEL_94:
    LOWORD(v1) = RandomWeightedIndexBytes_FE8DA((const uint8_t *)v9, 50);
    v7 = v1;
    if ( (int16_t)v1 < 49 )
    {
      LOWORD(v1) = ClearBuildQueue_B20A1((v3 - colonies_192B18));
      v3->buildQueue[0] = v7;
    }
  }
  return v1;
#undef v9
#undef v10
#undef v11
#undef v12
#undef v13
#undef v14
#undef v15
#undef v16
#undef v17
#undef v18
#undef v19
#undef v20
#undef v21
}


//----- (000D5CEE) --------------------------------------------------------
void sub_D5CEE()
{
  uint8_t *v0; // ebx
  int v1; // eax
  uint8_t *v2; // edi
  char *v3; // esi
  char v4[94]; // [esp+0h] [ebp-64h] BYREF
  int16_t v5; // [esp+5Eh] [ebp-6h]

  v5 = 0;
  v0 = (uint8_t *)(13 * word_1AA238 + dword_1AA22C);
  while ( (unsigned int)v0 > dword_1AA22C )
  {
    v0 -= 13;
    v1 = colonies_192B18[*v0].buildQueue[0];
    if ( v1 <= -100 )
    {
      v2 = (uint8_t *)(-129 * (v1 + 100) + (uint8_t*)ships_197F9C);
      if ( !v2[17] )
      {
        if ( v2[16] >= 5u )
        {
          if ( !v5 )
            sub_56460(word_1AA234, v4);
          v3 = v4;
        }
        else
        {
          v3 = (char *)((uint8_t*)dword_1AA21C + 806 + 99 * v2[16]);
        }
        qmemcpy(v2, v3, 0x63u);
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}


//----- (000D5D99) --------------------------------------------------------
_WORD *sub_D5D99(int a1)
{
  _WORD *result; // eax
  int v3; // edx
  int v4; // ebx

  result = (_WORD *)&players_197F98[a1];
  if ( (int16_t)(uint16_t)players_197F98[a1].surplusFreighters < 0 || (int16_t)(uint16_t)players_197F98[a1].surplusFood < 0 )
  {
    v3 = a1;
    v4 = 1 - players_197F98[v3].surplusFreighters * (uint8_t)difficulty_199CB0;
    if ( (int)Random_1247A0(0x32u) > v4 )
    {
      result = (_WORD *)((uint8_t*)&players_197F98[v3]);
      if ( !(uint16_t)players_197F98[v3].totalFreighters )
      {
        if ( difficulty_199CB0 )
          result[27] = 5;
      }
    }
    else
    {
      result = (_WORD *)(uint8_t*)players_197F98;
      players_197F98[v3].totalFreighters += 5;
    }
  }
  return result;
}


//----- (000D5E19) --------------------------------------------------------
void sub_D5E19()
{
  int16_t *v0; // edx
  unsigned int v1; // edx
  type_ship *v2; // eax
  int v3; // ebx
  int v4; // [esp+0h] [ebp-18h]
  int16_t *v5; // [esp+4h] [ebp-14h]
  int v6; // [esp+8h] [ebp-10h]
  int v7; // [esp+Ch] [ebp-Ch]
  int v8; // [esp+10h] [ebp-8h]
  int16_t *v9; // [esp+14h] [ebp-4h]

  v0 = (int16_t *)&dword_1AA1C4[word_1AA234];
  v9 = v0;
  v8 = *v0;
  if ( stardate_192FD8 > 35035 && *v0 )
  {
    v1 = 2 * (*(_DWORD *)&v0[3 * *v0 - 1] + (uint8_t)byte_D575C[(uint8_t)difficulty_199CB0]);
    v7 = Random_1247A0(0x384u) <= v1;
    if ( dword_1AA204[word_1AA234].unknown0 < 2
      || (int)Random_1247A0(players_197F98[word_1AA234].totalPop) <= 8 )
    {
      v7 = 0;
    }
    v5 = &v9[3 * v8];
    v4 = (int)&v9[3 * v8 + 1];
    v6 = (int)&v9[3 * v8 + 4];
    while ( v8 && v7 )
    {
      v5 -= 3;
      v2 = &ships_197F9C[v5[1]];
      v3 = v2->star;
      v4 -= 6;
      v6 -= 6;
      --v8;
      if ( !dword_1AA1D8[v3][3]
        && (~(1 << word_1AA234) & stars_19306C[v3].hasColony) == 0 )
      {
        if ( v2->design.size >= 5u )
          sub_56460(word_1AA234, (char *)v2);
        else
          qmemcpy(v2, &dword_1AA21C->blueprints[v2->design.size], 0x63u);
        --*v9;
        --v7;
        memmove(v4, v6, 6 * (*v9 - v8));
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}


//----- (000D5FA9) --------------------------------------------------------
/* wave 183: qsort comparator - (b is type 8/9) - (a is type 8/9), tail loc_D578F `sub edx, eax` */
int sub_D5FA9(const void *a, const void *b)
{
  const uint32_t ta = *(const uint32_t *)a & 0xF;
  const uint32_t tb = *(const uint32_t *)b & 0xF;
  return (tb == 8 || tb == 9) - (ta == 8 || ta == 9);
}


//----- (000D5FE1) --------------------------------------------------------
void sub_D5FE1(uint8_t *a1)
{
  type_colony *col;
  type_player *owner;
  int k;
  int16_t count;
  unsigned int race;
  unsigned int job;
  char v14;

  col = &colonies_192B18[*a1];
  v14 = players_197F98[col->owner].unknown1420[17];
  a1[3] = 0;
  a1[1] = 0;
  a1[2] = 0;
  count = 0;
  for ( k = col->population - 1; k >= 0; --k )
  {
    /* races 8 and 9 counted by job; the flag 0x200 cleared except for them */
    race = col->colonists[k] & 0xF;
    if ( race == 8 || race == 9 )
    {
      ++a1[3];
      job = col->colonists[k] << 23 >> 30;
      if ( !job )
        ++a1[1];
      else if ( job <= 1 )
        ++a1[2];
      else if ( job == 2 && v14 )
        col->colonists[k] &= ~0x200u;
    }
    else
    {
      col->colonists[k] &= ~0x200u;
    }
    race = col->colonists[k] & 0xF;
    if ( race < 8 && !players_197F98[race].traits[23]
      && ((col->colonists[k] & 0x400) == 0 || col->prisonerPolicy >= 2u && col->prisonerPolicy <= 3u) )
      ++count;
  }
  if ( 2 * count < col->population )
  {
    owner = &players_197F98[col->owner];
    if ( owner->traits[18] && owner->surplusFood >= 0 )
      a1[12] = 1;
  }
  dword_1AA224 = col;
  qsort(col->colonists, col->population, 4, sub_D5FA9);   /* vlna 84: komparator z asm */
  a1[4] = a1[3];
  a1[5] = col->population;
  a1[6] = col->population;
}


//----- (000D6125) --------------------------------------------------------
int sub_D6125(type_colony *a1, uint32_t *a2)
{
  int v3; // eax
  int v4; // edi
  int v5; // eax

  v3 = sub_DDFD3(a1, a2, 0);
  v4 = v3;
  v5 = sub_DDFD3(a1, a2, 1);
  return v4 - v5;
}


//----- (000D614D) --------------------------------------------------------
int sub_D614D(uint32_t *a1, uint32_t *a2)
{
  type_colony *v3; // edi
  int16_t v4; // ax
  int16_t v5; // ax
  type_colony *v6; // edi
  int16_t v7; // ax
  int16_t v8; // ax
  int16_t v9; // ax
  int v10; // ecx
  int16_t v11; // ax
  int16_t v13; // [esp+0h] [ebp-8h]
  int16_t v14; // [esp+4h] [ebp-4h]
  int16_t v15; // [esp+4h] [ebp-4h]

  v3 = dword_1AA224;
  v4 = sub_DDFD3(dword_1AA224, a1, 0);
  v14 = v4;
  v5 = sub_DDFD3(v3, a1, 1);
  v13 = v14 - v5;
  v6 = dword_1AA224;
  v7 = sub_DDFD3(dword_1AA224, a2, 0);
  v15 = v7;
  v8 = sub_DDFD3(v6, a2, 1);
  if ( v15 - v8 != v13 )
    return (int16_t)(v15 - v8) - v13;
  v9 = sub_DDFD3(dword_1AA224, a1, 0);
  v10 = v9;
  v11 = sub_DDFD3(dword_1AA224, a2, 0);
  return v10 - v11;
}


//----- (000D61E7) --------------------------------------------------------
void sub_D61E7(uint8_t *a1)
{
  type_colony *v2; // edi
  int v3; // eax
  char v4; // al
  int v5; // edx
  uint8_t v6; // al

  v2 = &colonies_192B18[*a1];
  sub_D5FE1(a1);
  dword_1AA224 = v2;
  qsort(&v2->colonists[a1[3]], v2->population - a1[3], 4, sub_D614D);   /* vlna 84: komparator z asm */
  if ( v2->foodPerFarmer )
  {
    while ( 1 )
    {
      RecalculateColony_E1D59(v2);
      if ( a1[4] >= a1[5] )
        break;
      if ( 2 * (int16_t)v2->totalFood >= v2->foodConsPrisoners
                                       + v2->foodConsAliens
                                       + v2->foodConsCitizens
                                       + v2->foodConsNatives )
      {
        v3 = --a1[5];
        *(_WORD *)((uint8_t*)v2 + 4 * v3 + 12) &= 0xFE7Fu;
        *(_BYTE *)((uint8_t*)v2 + 4 * v3 + 12) |= 0x80u;
        *(_BYTE *)((uint8_t*)v2 + 4 * a1[5] + 13) |= 2u;
      }
      else if ( a1[1] < v2->maxFarms )
      {
        *(_WORD *)((uint8_t*)v2 + 4 * a1[4] + 12) &= 0xFE7Fu;
        *(_BYTE *)((uint8_t*)v2 + 4 * a1[4] + 13) |= 2u;
        ++a1[1];
        ++a1[4];
      }
      else if ( g_orion150 && !v2->foodPerFarmer )   /* 1.50 D6286: jnb loc_D622D */
      {
        goto LABEL_D62C4;
      }
    }
  }
  else
  {
LABEL_D62C4:
    if ( IsColonyResearchBlocked_23DFE(*a1) )
      v4 = 2;
    else
      v4 = 1;
    v5 = (v4 & 3) << 7;
    while ( 1 )
    {
      v6 = a1[4];
      if ( v6 >= a1[5] )
        break;
      *(_WORD *)((uint8_t*)v2 + 4 * v6 + 12) &= 0xFE7Fu;
      v2->colonists[v6] |= v5;
      *(_BYTE *)(((int)(intptr_t)v2) + 4 * a1[4]++ + 13) |= 2u;
    }
  }
  RecalculateColony_E1D59(v2);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE8 je epilog funkce */
}


//----- (000D6315) --------------------------------------------------------
/* wave 181: qsort comparator, rewritten from the asm (the result goes
   through loc_D61D2 `sub ecx, eax; mov eax, ecx`). */
int sub_D6315(uint32_t *a1, uint32_t *a2)
{
  int v2; // [ebp-4h] D(a1, 1)
  int v3; // edi     D(a2, 1)
  int v4; // [ebp-8h] D(a1, 2)
  int v5; // eax     D(a2, 2)
  int v6; // edx

  v2 = sub_DDFD3(dword_1AA224, a1, 1);
  v3 = sub_DDFD3(dword_1AA224, a2, 1);
  v4 = sub_DDFD3(dword_1AA224, a1, 2);
  v5 = sub_DDFD3(dword_1AA224, a2, 2);
  v5 -= v3;
  v6 = v4 - v2;
  if ( (int16_t)v6 != (int16_t)v5 )
    return (int16_t)v5 - (int16_t)v6;
  if ( (int16_t)v3 != (int16_t)v2 )
    return (int16_t)v2 - (int16_t)v3;
  return (*a1 & 0xF) - (*a2 & 0xF);
}


//----- (000D63A6) --------------------------------------------------------
/* wave 181: qsort comparator, rewritten from the asm - it compared nothing
   and returned garbage. */
int sub_D63A6(uint32_t *a1, uint32_t *a2)
{
  int v2; // edi     D(a1, 0)
  int v3; // [ebp-8h] D(a1, 1)
  int v4; // [ebp-Ch] score of a1
  int v5; // [ebp-4h] D(a2, 0)
  int v6; // [ebp-10h] D(a2, 1)
  int v7; // eax     score of a2

  if ( !dword_1AA224->foodPerFarmer )
    return sub_D6315(a1, a2);
  v2 = sub_DDFD3(dword_1AA224, a1, 0);
  v3 = sub_DDFD3(dword_1AA224, a1, 1);
  v4 = v2 + sub_DDFD3(dword_1AA224, a1, 2) - 2 * v3;
  v5 = sub_DDFD3(dword_1AA224, a2, 0);
  v6 = sub_DDFD3(dword_1AA224, a2, 1);
  v7 = sub_DDFD3(dword_1AA224, a2, 2) + v5 - 2 * v6;
  if ( (int16_t)v7 != (int16_t)v4 )
    return (int16_t)v7 - (int16_t)v4;
  if ( (int16_t)v2 != (int16_t)v5 )
    return (int16_t)v5 - (int16_t)v2;
  if ( (int16_t)v3 != (int16_t)v6 )
    return (int16_t)v3 - (int16_t)v6;
  return (*a1 & 0xF) - (*a2 & 0xF);
}


//----- (000D648A) --------------------------------------------------------
void sub_D648A(uint8_t *a1)
{
  type_colony *v2; // esi
  uint8_t v3; // al
  int16_t v5; // ax
  int16_t v6; // ax
  int16_t v7; // ax
  int16_t v8; // ax
  int16_t v10; // [esp+4h] [ebp-4h]

  v2 = &colonies_192B18[*a1];
  v3 = a1[4];
  if ( v3 >= a1[5] )
  {
    *((_WORD *)a1 + 4) = -32767;
    *((_WORD *)a1 + 5) = 0x7FFF;
  }
  else
  {
    v5 = sub_DDFD3(v2, &v2->colonists[v3], 2);
    v10 = v5;
    v6 = sub_DDFD3(v2, &v2->colonists[v3], 1);
    *((_WORD *)a1 + 4) = v10 - v6;
    v7 = sub_DDFD3(v2, &v2->colonists[a1[5] - 1], 2);
    v8 = sub_DDFD3(v2, &v2->colonists[a1[5] - 1], 1);
    *((_WORD *)a1 + 5) = v7 - v8;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}


//----- (000D652C) --------------------------------------------------------
void sub_D652C(uint8_t *a1)
{
  type_colony *v2; // edi
  char *v3; // eax
  int v4; // eax
  int v5; // [esp+0h] [ebp-4h]

  v2 = &colonies_192B18[*a1];
  v5 = (v2->population + 4) / 5;
  sub_D5FE1(a1);
  dword_1AA224 = v2;
  qsort(&v2->colonists[a1[3]], v2->population - a1[3], 4, sub_D63A6);   /* vlna 84: komparator z asm */
  if ( IsColonyResearchBlocked_23DFE(*a1) )
    v5 = 0;
  v3 = (char *)v2;
  while ( 1 )
  {
    RecalculateColony_E1D59((type_colony *)v3);
    if ( a1[4] >= a1[6]
      || a1[2] >= v5
      && 2 * (int16_t)v2->netIndustry >= v2->indConsPrisoners
                                     + v2->indConsAliens
                                     + v2->indConsCitizens
                                     + v2->indConsAndroids )
    {
      break;
    }
    v4 = --a1[6];
    *(_WORD *)((uint8_t*)v2 + 4 * v4 + 12) &= 0xFE7Fu;
    *(_BYTE *)((uint8_t*)v2 + 4 * v4 + 12) |= 0x80u;
    *(_BYTE *)((uint8_t*)v2 + 4 * a1[6] + 13) |= 2u;
    v3 = (char *)v2;
    ++a1[2];
  }
  a1[5] = a1[6];
  a1[7] = *(_BYTE *)((uint8_t*)v2 + 8);
  dword_1AA224 = v2;
  qsort(&v2->colonists[a1[3]], a1[5] - a1[4], 4, sub_D6315);   /* vlna 84: komparator z asm */
  sub_D648A(a1);
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}


//----- (000D664B) --------------------------------------------------------
void sub_D664B(uint8_t *a1)
{
  int v1; // edx
  type_colony *v2; // ebx
  int v3; // ebx
  int v4; // edx

  v1 = 361 * *a1;
  v2 = colonies_192B18;
  --a1[5];
  v3 = v1 + ((int)(intptr_t)v2);
  v4 = a1[5];
  *(_WORD *)(v3 + 4 * v4 + 12) &= 0xFE7Fu;
  *(_BYTE *)(v3 + 4 * v4 + 12) |= 0x80u;
  *(_BYTE *)(v3 + 4 * a1[5] + 13) |= 2u;
  sub_D648A(a1);
}


//----- (000D6682) --------------------------------------------------------
void sub_D6682(uint8_t *a1)
{
  type_colony *col;
  uint32_t *colonist;

  /* the next colonist gets job 2 and the flag 0x200 */
  col = &colonies_192B18[*a1];
  colonist = &col->colonists[a1[4]++];
  *colonist = (*colonist & ~0x180u) | 0x100u | 0x200u;
  sub_D648A(a1);   /* wave 184: D66B1 jmp D667A */
}


//----- (000D66B3) --------------------------------------------------------
void sub_D66B3(int a1)
{
  int v1; // ebx
  int v2; // ecx
  unsigned int v3; // eax
  uint8_t *v4; // edx
  int16_t v5; // si
  type_colony *v6; // esi
  int v7; // eax
  uint8_t *v8; // eax
  int v9; // edi
  int16_t v10; // si
  unsigned int v11; // eax
  int v12; // esi
  type_colony *v13; // eax
  int v14; // esi
  int v15; // eax
  char v16; // [esp+0h] [ebp-4h]

  v1 = 10;
  v2 = 18;
  v16 = 0;
  if ( dword_1AA21C->surplusBc < 0 )
    v2 = ISqrt_134C92(-dword_1AA21C->surplusBc) + 18;
  if ( dword_1AA21C->unknown1420[17] )
  {
    v1 = 0;
  }
  else if ( dword_1AA21C->objective == 3 )
  {
    v1 = 12;
  }
  else if ( dword_1AA21C->objective == 4 )
  {
    v2 += 2;
  }
  UpdatePlayerColonies_E2D72(word_1AA234, a1);
  while ( 1 )
  {
    while ( 1 )
    {
      if ( v16 )
        return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
      if ( v2 * dword_1AA21C->researchProduced >= (unsigned int)(v1 * dword_1AA21C->industryProduced) )
        break;
      v5 = -32767;
      v9 = dword_1AA230;
      v4 = 0;
      v3 = dword_1AA230 + 13 * word_1AA236;
      while ( v3 > dword_1AA230 )
      {
        v3 -= 13;
        if ( v5 < *(int16_t *)(v3 + 8) )
        {
          v4 = (uint8_t *)v3;
          v5 = *(_WORD *)(v3 + 8);
        }
      }
      if ( !v4 )
        goto LABEL_14;
      v6 = &colonies_192B18[*v4];
      v7 = v4[4];
      *(_WORD *)((uint8_t*)v6 + 4 * v7 + 12) &= 0xFE7Fu;
      *(_BYTE *)((uint8_t*)v6 + 4 * v7 + 13) |= 1u;
      *(_BYTE *)((uint8_t*)v6 + 4 * v4[4] + 13) |= 2u;
      v8 = v4;
      ++v4[4];
LABEL_16:
      sub_D648A(v8);
      UpdateColony_E2A70(*v4, v9);
    }
    v10 = 0x7FFF;
    v9 = dword_1AA230;
    v4 = 0;
    v11 = dword_1AA230 + 13 * word_1AA236;
    while ( v11 > dword_1AA230 )
    {
      v11 -= 13;
      if ( v10 > *(int16_t *)(v11 + 10) )
      {
        v4 = (uint8_t *)v11;
        v10 = *(_WORD *)(v11 + 10);
      }
    }
    if ( v4 )
    {
      v12 = 361 * *v4;
      v13 = colonies_192B18;
      --v4[5];
      v14 = ((int)(intptr_t)v13) + v12;
      v15 = v4[5];
      *(_WORD *)(v14 + 4 * v15 + 12) &= 0xFE7Fu;
      *(_BYTE *)(v14 + 4 * v15 + 12) |= 0x80u;
      *(_BYTE *)(v14 + 4 * v4[5] + 13) |= 2u;
      v8 = v4;
      goto LABEL_16;
    }
LABEL_14:
    v16 = 1;
  }
}


//----- (000D682A) --------------------------------------------------------
int sub_D682A(uint8_t *a1, _DWORD *a2)
{
  int16_t v3; // ax
  int v4; // edi
  int16_t v5; // ax
  int v6; // edi
  int result; // eax
  int16_t v8; // ax

  v3 = sub_DDFD3(&colonies_192B18[*a1], a2, 0);
  v4 = v3;
  if ( (*a2 & 0x180) == 0x80 )
  {
    v5 = sub_DDFD3(&colonies_192B18[*a1], a2, 1);
    v6 = v4 - v5;
    result = v6;
    if ( a1[7] < colonies_192B18[*a1].pollution )
      return v6 + 1000;
  }
  else
  {
    v8 = sub_DDFD3(&colonies_192B18[*a1], a2, 2);
    return v4 - v8;
  }
  return result;
}


//----- (000D68CB) --------------------------------------------------------
/* wave 181: qsort comparator, rewritten from the asm. */
int sub_D68CB(_DWORD *a1, _DWORD *a2)
{
  int v2; // [ebp-Ch]
  int v3; // [ebp-8h]
  int v4; // edi
  int v5; // eax
  unsigned int v6; // eax
  unsigned int v7; // edx

  v2 = (int16_t)sub_DDFD3(dword_1AA224, a1, 0);
  v3 = (int16_t)sub_DDFD3(dword_1AA224, a2, 0);
  if ( (*a1 & 0x180) == 0x80 )
  {
    v4 = v2 - (int16_t)sub_DDFD3(dword_1AA224, a1, 1);
    if ( *(uint8_t *)(dword_1AA228 + 7) < dword_1AA224->pollution )
      v4 += 1000;
  }
  else
  {
    v4 = v2 - (int16_t)sub_DDFD3(dword_1AA224, a1, 2);
  }
  if ( (*a2 & 0x180) == 0x80 )
  {
    v5 = v3 - (int16_t)sub_DDFD3(dword_1AA224, a2, 1);
    if ( *(uint8_t *)(dword_1AA228 + 7) < dword_1AA224->pollution )
      v5 += 1000;
  }
  else
  {
    v5 = v3 - (int16_t)sub_DDFD3(dword_1AA224, a2, 2);
  }
  if ( v4 != v5 )
    return v5 - v4;
  if ( v2 != v3 )
    return v2 - v3;
  v6 = (*a1 << 23) >> 30;
  v7 = (*a2 << 23) >> 30;
  if ( v6 == v7 )
  {
    v6 = *a1 & 0xF;
    v7 = *a2 & 0xF;
  }
  return v6 - v7;
}


//----- (000D6A00) --------------------------------------------------------
void sub_D6A00(uint8_t *a1)
{
  type_colony *col;
  int oldPollution;
  int first;

  /* the next colonist gets job 0 (counted in a1[1]) and the flag 0x200 */
  col = &colonies_192B18[*a1];
  oldPollution = col->pollution;
  col->colonists[a1[4]] = (col->colonists[a1[4]] & ~0x180u) | 0x200u;
  ++a1[4];
  ++a1[1];
  RecalculateColony_E1D59(col);
  if ( col->pollution < oldPollution )
  {
    dword_1AA224 = &colonies_192B18[*a1];
    first = a1[4];
    dword_1AA228 = (int)a1;
    qsort(&dword_1AA224->colonists[first], a1[5] - first, 4, sub_D68CB);   /* vlna 84: komparator z asm */
  }
  if ( a1[1] >= col->maxFarms || a1[4] >= col->population )
    *((_WORD *)a1 + 4) = -32767;
  else
    *((_WORD *)a1 + 4) = sub_D682A(a1, &colonies_192B18[*a1].colonists[a1[4]]);
}


//----- (000D6AD4) --------------------------------------------------------
void sub_D6AD4()
{
  int v0; // edi
  uint8_t *v1; // esi
  type_colony *v2; // edx
  int v3; // ebx
  int v4; // eax
  int v5; // eax
  int v6; // ebx
  int v7; // eax
  int v8; // edx
  int v9; // esi
  int v10; // esi
  int v11; // ebx
  uint8_t *v12; // eax
  type_colony *v13; // esi
  uint8_t *v14; // esi
  signed int v15; // edx
  _DWORD v16[250]; // [esp+0h] [ebp-400h] BYREF
  int v17; // [esp+3E8h] [ebp-18h]
  int v18; // [esp+3ECh] [ebp-14h]
  int v19; // [esp+3F0h] [ebp-10h]
  int v20; // [esp+3F4h] [ebp-Ch]
  char v21; // [esp+3F8h] [ebp-8h]
  char v22; // [esp+3FCh] [ebp-4h]
  _DWORD savedregs[6]; // [esp+400h] [ebp+0h] BYREF

  v22 = 0;
  v21 = 0;
  if ( word_1AA236 > 0 )
  {
    v0 = 0;
    v19 = 0;
    v1 = (uint8_t *)(13 * word_1AA236 + dword_1AA230);
    while ( (unsigned int)v1 > dword_1AA230 )
    {
      v1 -= 13;
      v2 = &colonies_192B18[*v1];
      v1[4] = v1[3];
      v1[5] = v1[6];
      if ( v1[4] < v1[5] && v1[1] < v2->maxFarms && v2->foodPerFarmer )
      {
        v3 = v1[5];
        v4 = v1[4];
        dword_1AA224 = v2;
        v17 = v3 - v4;
        dword_1AA228 = (int)v1;
        qsort(&v2->colonists[v4], v3 - v4, 4, sub_D68CB);   /* vlna 84: komparator z asm */
        *((_WORD *)v1 + 4) = sub_D682A(v1, &v2->colonists[v1[4]]);
        v5 = v19;
        ++v0;
        v19 += 4;
        *(_DWORD *)((char *)v16 + v5) = v1;
      }
    }
    RecalcPlayerColonies_E2D09(word_1AA234, v0);
    while ( (dword_1AA21C->surplusFood < 0 || dword_1AA21C->surplusFreighters < 0) && v0 > 0 && !v21 )
    {
      if ( dword_1AA21C->surplusFreighters <= 0 )
      {
        v8 = -1;
        v22 = 1;
        v20 = v0;
        v11 = v0;
        while ( v20 > 0 )
        {
          v12 = (uint8_t *)(intptr_t)v16[v11 - 1];   /* wave 181: savedregs[v11 - 257] = [ebp-404h + 4*v11] */
          v13 = &colonies_192B18[*v12];
          v18 = v13->foodConsCitizens;
          v17 = v13->foodConsAliens;
          v18 += v17;
          v17 = v13->foodConsPrisoners;
          --v20;
          v17 += v18;
          --v11;
          v18 = v13->foodConsNatives;
          if ( 2 * (int16_t)v13->totalFood < v18 + v17 && (v8 == -1 || *(int16_t *)(v16[v8] + 8) < *((int16_t *)v12 + 4)) )   /* D6CC3 cmp si, [eax+8] / jge (signed) */
            v8 = v20;
        }
      }
      else
      {
        v6 = v0;
        v7 = v0;
        v8 = 0;
        while ( 1 )
        {
          v10 = v6;
          --v7;
          --v6;
          if ( v10 <= 1 )
            break;
          v9 = v16[v8];
          v17 = v16[v7];
          if ( *(int16_t *)(v9 + 8) < *(int16_t *)(v17 + 8) )   /* D6C1D cmp cx, [esi+8] / jge (signed) */
            v8 = v6;
        }
      }
      if ( v8 == -1 )
      {
        v21 = 1;
      }
      else
      {
        v14 = (uint8_t *)v16[v8];
        sub_D6A00(v14);
        UpdateColony_E2A70(*v14, v0);
        if ( v14[4] >= v14[5] || v14[1] >= colonies_192B18[*v14].maxFarms )
          memmove(&v16[v8], &v16[v8 + 1], 4 * (--v0 - v8));
      }
    }
  }
  if ( v22 )
  {
    v15 = (uint8_t)difficulty_199CB0;
    if ( (int)Random_1247A0(0xAu) <= v15 )
      dword_1AA21C->totalFreighters += 5;
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD5CE7 je epilog funkce */
}


//----- (000D6D80) --------------------------------------------------------
void sub_D6D80(int a1)
{
  uint8_t *v1; // edx
  type_colony *v2; // ebx
  int v3; // ecx
  int i; // eax

  v1 = (uint8_t *)(dword_1AA230 + 13 * word_1AA236);
  while ( (unsigned int)v1 > dword_1AA230 )
  {
    v1 -= 13;
    v2 = &colonies_192B18[*v1];
    if ( v2->buildQueue[0] == -2 && !dword_1AA21C->unknown1420[17] || IsColonyResearchBlocked_23DFE(*v1) )
    {
      v3 = v1[6] - 1;
      for ( i = ((int)(intptr_t)v2) + 4 * v3; v1[3] <= v3 && (*(_DWORD *)(i + 12) & 0x180) == 0x80; *(_BYTE *)(i + 17) |= 1u )
      {
        i -= 4;
        *(_WORD *)(i + 16) &= 0xFE7Fu;
        --v3;
      }
      UpdateColony_E2A70(*v1, a1);
    }
  }
}


//----- (000D6E1D) --------------------------------------------------------
void sub_D6E1D(int16_t *a1)
{
  uint8_t *i; // edx
  uint8_t *j; // edx
  uint8_t *k; // edx

  for ( i = (uint8_t *)(dword_1AA220 + 13 * word_1AA23A); (unsigned int)i > dword_1AA220; sub_D61E7(i) )
    i -= 13;
  for ( j = (uint8_t *)(dword_1AA230 + 13 * word_1AA236); (unsigned int)j > dword_1AA230; sub_D652C(j) )
    j -= 13;
  sub_D66B3((int)a1);
  sub_D10EE(word_1AA234);
  for ( k = (uint8_t *)(13 * word_1AA238 + dword_1AA22C);
        (unsigned int)k > dword_1AA22C;
        sub_D2754(&colonies_192B18[*k]) )
  {
    k -= 13;
  }
  sub_D6D80((int)a1);
  if ( word_1AA236 <= 0 )
    RecalcPlayerColonies_E2D09(word_1AA234, (int)a1);
  else
    sub_D6AD4();
}


//----- (000D6ED4) --------------------------------------------------------
void sub_D6ED4( int a1, int a2, int16_t *a3)
{
  int v3; // edx
  int v4; // eax
  char v5[0xCB4]; // [esp+0h] [ebp-CB4h] BYREF - wave 182: enter 0CB4h, the AI work area (was one char)

  a1 = (int16_t)a1;   /* wave 185: the original reads only the low word */
  word_1AA234 = a1;
  v3 = 3753 * a1;
  dword_1AA21C = v3 + (uint8_t*)players_197F98;
  dword_1AA22C = (int)v5;
  sub_D5795();
  if ( difficulty_199CB0 && (int16_t)sub_D1006(word_1AA234) < 3 )
    sub_D58D4(dword_1AA21C->unknown803);
  sub_D5CEE();
  sub_D5D99(word_1AA234);
  sub_D5E19();
  sub_D0D2F((int16_t *)word_1AA234);
  sub_D6E1D(a3);
  ServiceAudioTick_FE8BE(0, v3, a2, a3);
  dword_1AA22C = 0;
}


//----- (000D6F67) --------------------------------------------------------
void sub_D6F67(int a1, int16_t *a2)
{
  int p;
  int c;

  for ( p = numPlayers_199998 - 1; p >= 0; --p )
  {
    if ( players_197F98[p].objective != 100 )
    {
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
      sub_D6ED4(p, 0, a2);
    }
  }
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  for ( c = numColonies_199996 - 1; c >= 0; --c )
  {
    if ( colonies_192B18[c].buildQueue[0] == -37 )
      colonies_192B18[c].buildQueue[0] = -2;
  }
}


//----- (000D6FDA) --------------------------------------------------------
void sub_D6FDA(int a1, int a2)
{
  type_ship *ship;
  type_ship *best;

  /* the best free warship of the player without an officer gets the leader a2 */
  best = NULL;
  for ( ship = &ships_197F9C[numShips_199994]; ship > ships_197F9C; )
  {
    --ship;
    if ( ship->owner == a1
      && (int8_t)ship->status <= 2
      && !ship->design.type
      && (int16_t)ship->officer == -1
      && (!best
       || best->design.size <= ship->design.size
       && best->design.shield <= ship->design.shield
       && best->design.armor <= ship->design.armor
       && best->design.computer <= ship->design.computer
       && best->crewExp < ship->crewExp) )
    {
      best = ship;
    }
  }
  if ( best )
    sub_98C23(&players_197F98[a1], ((int)(intptr_t)leaders_1930DC) + 59 * a2, (uint8_t *)best);
}


//----- (000D7078) --------------------------------------------------------
char sub_D7078(int a1, int a2)
{
  int v3; // eax
  int v4; // ecx
  uint8_t* v5; // ebx
  type_ship *v7; // [esp+0h] [ebp-10h]
  int v8; // [esp+Ch] [ebp-4h]

  v8 = leaders_1930DC[a2].location;
  v3 = 129 * numShips_199994;
  v7 = &ships_197F9C[v8];
  v4 = ((int)(intptr_t)v7);
  v5 = v3 + (uint8_t*)ships_197F9C;
  while ( v5 > (uint8_t*)ships_197F9C )
  {
    v3 = *(char *)(v5 - 30);
    v5 -= 129;
    if ( v3 == a1 && *(char *)(v5 + 100) <= 2 && !*(_BYTE *)(v5 + 17) )
    {
      v3 = *(int16_t *)(v5 + 116);
      if ( v3 == -1 )
      {
        LOWORD(v3) = sub_97287((int)(v5 - (uint8_t*)ships_197F9C) / 129, v8);
        if ( (_WORD)v3 && g_orion150 && *(uint8_t *)Hook150_Ecode(0x1E39AB) )   /* 1.50 D710F: called from sub_1E39CC - the first ship */
        {
          *(uint8_t *)Hook150_Ecode(0x1E39AB) = 0;
          v4 = v5;
        }
        else if ( (_WORD)v3 )
        {
          LOBYTE(v3) = *(_BYTE *)(v4 + 16);
          if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 16) )
          {
            LOBYTE(v3) = *(_BYTE *)(v4 + 18);
            if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 18) )
            {
              LOBYTE(v3) = *(_BYTE *)(v4 + 22);
              if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 22) )
              {
                LOBYTE(v3) = *(_BYTE *)(v4 + 21);
                if ( (uint8_t)v3 <= *(_BYTE *)(v5 + 21) )
                {
                  LOWORD(v3) = *(_WORD *)(v4 + 114);
                  if ( (int16_t)v3 < *(int16_t *)(v5 + 114) )
                    v4 = v5;
                }
              }
            }
          }
        }
      }
    }
  }
  if ( v4 != ((int)(intptr_t)v7) )
    LOBYTE(v3) = sub_98C23(&players_197F98[a1], ((int)(intptr_t)leaders_1930DC) + 59 * a2, v4);
  return v3;
}


//----- (000D7171) --------------------------------------------------------
void sub_D7171(int a1, int a2)
{
  int v2; // ecx
  type_colony *v3; // ebx
  int v4; // edi
  int v5; // esi
  int v6; // edx
  int v7; // edi
  int v8; // ecx
  int i; // ebx
  int v11; // [esp+4h] [ebp-130h]
  _DWORD v12[72]; // [esp+8h] [ebp-12Ch] BYREF
  int v13; // [esp+128h] [ebp-Ch]
  int v15; // [esp+130h] [ebp-4h]

  v11 = a1;
  v2 = leaders_1930DC[a2].specialSkills;
  memset(v12, 0, sizeof(v12));
  v3 = &colonies_192B18[numColonies_199996];
  v4 = 361 * numColonies_199996;
  v13 = v11;
  while ( v3 > colonies_192B18 )
  {
    --v3;
    v4 -= 361;
    if ( v3->owner == v11 && !v3->isOutpost )
    {
      v5 = planets_1930D4[v3->planet].star;
      if ( stars_19306C[v5].officerIndex[v11] == -1 )
      {
        if ( (v2 & 1) != 0 || (v2 & 2) != 0 )
        {
          v15 = 7 * (v4 / 361);
          if ( dword_1AA1EC[0].unknown4[v15] )
            v12[v5] += v3->pollution;
        }
        if ( ((v2 & 4) != 0 || (v2 & 8) != 0) && (int8_t)v3->foodPerFarmer )
          v12[v5] += (int16_t)v3->totalFood;
        if ( (v2 & 0x10) != 0 || (v2 & 0x20) != 0 )
          v12[v5] += (uint8_t)(int8_t)v3->population;
        if ( (v2 & 0x100) != 0 || (v2 & 0x200) != 0 )
          v12[v5] += (int16_t)v3->netIndustry;
        if ( (v2 & 0x1000) != 0 || (v2 & 0x2000) != 0 )
          v12[v5] += (int16_t)v3->totalResearch;
        if ( ((v2 & 0x4000) != 0 || (v2 & 0x8000) != 0) && (int8_t)players_197F98[v13].traits[0] / 2 != 3 )
          v12[v5] += (uint8_t)(int8_t)v3->population;
        if ( (v2 & 0x400) != 0 || (v2 & 0x800) != 0 )
        {
          v15 = 361;
          v15 = dword_1AA1EC[v4 / 361].unknown1;
          v6 = v15 - (uint8_t)(int8_t)v3->population;
          if ( v6 > 0 )
            v12[v5] += v6;
        }
        if ( (0x10000 & v2) != 0 || (0x20000 & v2) != 0 )
          v12[v5] += dword_1AA1F8[v5].unknown1[v11][1]
                   + dword_1AA1F8[v5].unknown1[v11][2];
      }
    }
  }
  v7 = numStars_19999A - 1;
  v8 = numStars_19999A - 2;
  for ( i = v8; ; --i )
  {
    if ( v12[v7] < v12[i] )
      v7 = v8;
    if ( --v8 < 0 )
    {
      if ( v12[v7] )
        sub_98C87(&players_197F98[v11], 59 * a2 + ((int)(intptr_t)leaders_1930DC), &stars_19306C[v7]);
      return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xD716B je epilog funkce */
    }
  }
}


//----- (000D73D4) --------------------------------------------------------
void sub_D73D4(int a1)
{
  int v2; // ebx
  int v3; // esi
  int v4; // eax
  char v5; // dl

  v2 = 67;
  v3 = 3953;
  do
  {
    v3 -= 59;
    v4 = v3 + ((int)(intptr_t)leaders_1930DC);
    --v2;
    if ( *(char *)((uint8_t*)leaders_1930DC + v3 + 58) == a1 )
    {
      v5 = *(_BYTE *)(v4 + 57);
      if ( v5 )
      {
        if ( v5 == 1 && !*(_BYTE *)(v4 + 35) )
          sub_D7078(a1, v2);
      }
      else if ( *(_BYTE *)(v4 + 35) )
      {
        sub_D7171(a1, v2);
      }
      else
      {
        sub_D6FDA(a1, v2);
      }
    }
  }
  while ( v2 > 0 );
}


//----- (000D7439) --------------------------------------------------------
void sub_D7439()
{
  int v0; // ecx
  int v1; // edi
  int v2; // esi
  int v3; // ebx
  type_leader *v4; // eax
  int v5; // esi
  type_star *v6; // esi
  int v7; // ecx
  int v8; // ecx
  int v9; // ebx
  int16_t v10; // [esp+0h] [ebp-Ch] BYREF
  char v11; // [esp+4h] [ebp-8h]
  char v12; // [esp+8h] [ebp-4h]

  v0 = numPlayers_199998;
  v1 = numPlayers_199998;
  while ( v0 > 0 )
  {
    --v1;
    v2 = (uint8_t*)&players_197F98[v1];
    --v0;
    if ( players_197F98[v1].objective != 100 )
    {
      v3 = *(char *)(v2 + 1441);
      if ( v3 != -1 )
      {
        v12 = 0;
        v4 = &leaders_1930DC[v3];
        v11 = 0;
        if ( (((_BYTE *)v4)[39] & 2) != 0
          || (((_BYTE *)v4)[39] & 1) != 0
          || (((_BYTE *)v4)[39] & 0x20) != 0 && !*(_BYTE *)(v2 + 1437)
          || (((_BYTE *)v4)[39] & 0x10) != 0 && !players_197F98[v1].unknown1420[17]
          || (char)((_BYTE *)v4)[39] < 0
          || (((_BYTE *)v4)[39] & 0x40) != 0
          || (((_BYTE *)v4)[40] & 2) != 0
          || (((_BYTE *)v4)[40] & 1) != 0
          || (((_BYTE *)v4)[38] & 2) != 0
          || (((_BYTE *)v4)[38] & 1) != 0
          || (char)((_BYTE *)v4)[38] < 0
          || (((_BYTE *)v4)[38] & 0x40) != 0
          || (((_BYTE *)v4)[39] & 8) != 0
          || (((_BYTE *)v4)[39] & 4) != 0
          || (((_BYTE *)v4)[40] & 8) != 0 && !players_197F98[v1].traits[19]
          || (((_BYTE *)v4)[40] & 4) != 0 && !players_197F98[v1].traits[19]
          || !v4->type && ((char)((_BYTE *)v4)[43] < 0 || (((_BYTE *)v4)[43] & 0x40) != 0 || (char)((_BYTE *)v4)[42] < 0 || (((_BYTE *)v4)[42] & 0x40) != 0) )
        {
          v12 = 1;
        }
        if ( v12 )
        {
          v5 = (int16_t)sub_97A29(v0, v3);
          if ( v5 + 50 < players_197F98[v1].bc )
          {
            v11 = 1;
            players_197F98[v1].bc -= v5;
          }
        }
        sub_9718F(v3, v0, v11, 3753 * v1);
      }
      players_197F98[v1].unknown1420[21] = -1;
    }
  }
  v6 = &stars_19306C[numStars_19999A];
  while ( v6 > stars_19306C )
  {
    --v6;
    if ( (int8_t)v6->special >= 80 && (int8_t)v6->special < 90 )
    {
      v7 = (int8_t)v6->special - 80;
      if ( players_197F98[v7].objective != 100 )
        sub_97F8D(&v10, v7, 3753 * v1, (int16_t)(((intptr_t)((unsigned int)(intptr_t)v6) - (intptr_t)stars_19306C) / 113));   /* wave 175: asm 0xD760A-0xD7620 */
    }
  }
  v8 = numPlayers_199998;
  v9 = numPlayers_199998;
  while ( v8 > 0 )
  {
    --v9;
    --v8;
    if ( players_197F98[v9].objective != 100 )
      sub_D73D4(v8);
  }
}


//----- (000D7662) --------------------------------------------------------
static int CompareTargets_D7662(const type_ai_ship_value *a, const type_ai_ship_value *b)
{
  return a->unknown2 - b->unknown2;
}


//----- (000D7669) --------------------------------------------------------
_BOOL1 sub_D7669( int a1, int a2)
{
  char v2; // bl
  _BYTE *v3; // eax
  uint8_t v4; // al

  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  v2 = 0;
  if ( a1 != a2 )
  {
    v3 = (_BYTE *)(3753 * a1 + (uint8_t*)players_197F98 + a2);
    if ( !v3[2062] && !v3[1583] && !v3[1591] )
    {
      v4 = v3[1575];
      if ( v4 >= 4u )
        return v4 <= 6u;
    }
  }
  return v2;
}


//----- (000D76B8) --------------------------------------------------------
/* uncolonized habitable planets at stars the player knows, with their value */
static void ListColonyTargets_D76B8(type_ai_ship_value *targets, int16_t *numTargets)
{
  int i;

  *numTargets = 0;
  for ( i = numPlanets_1999A2 - 1; i >= 0; --i )
  {
    const type_planet *planet = &planets_1930D4[i];

    if ( planet->colony == -1 && planet->type == 3 && (dword_1AA200[planet->star] & 1 << word_1AA24C) != 0 )
    {
      targets[*numTargets].unknown0 = i;
      targets[*numTargets].unknown2 = off_183558[word_1AA24C][i];
      ++*numTargets;
    }
  }
}


//----- (000D7764) --------------------------------------------------------
/* leaves out the last (best) target at the star */
static bool RemoveTargetAt(type_ai_ship_value *targets, int16_t *numTargets, int star)
{
  int i;

  for ( i = *numTargets - 1; i >= 0; --i )
    if ( planets_1930D4[targets[i].unknown0].star == star )
    {
      --*numTargets;
      memmove(&targets[i], &targets[i + 1], (*numTargets - i) * sizeof(*targets));
      return true;
    }
  return false;
}

/* leaves out the targets somebody goes to already: colony ships in flight and colony bases being built */
static void RemoveTakenTargets_D7764(type_ai_ship_value *targets, int16_t *numTargets)
{
  int i;

  if ( dword_1AA248->techs[91] != 3 )
    for ( i = numShips_199994 - 1; i >= 0; --i )
    {
      type_ship *ship = &ships_197F9C[i];

      if ( ship->owner == word_1AA24C && ship->design.type == 1 && ship->status == 1 && !sub_FF6BE(ship) )
        RemoveTargetAt(targets, numTargets, ship->star - 500);
    }
  if ( players_197F98[word_1AA24C].objective == 100 )
    return;
  for ( i = numColonies_199996 - 1; i >= 0; --i )
  {
    type_colony *colony = &colonies_192B18[i];

    if ( colony->owner == word_1AA24C && colony->buildQueue[0] == 11
      && !RemoveTargetAt(targets, numTargets, planets_1930D4[colony->planet].star) )
      colony->buildQueue[0] = -2;
  }
}


//----- (000D7923) --------------------------------------------------------
int sub_D7923(int16_t *a1, int a2, _WORD *a3, int16_t *a4)
{
  int v6 = 0; // edx
  int v7; // eax
  int result; // eax
  int v9; // eax
  int v10 = 0; // eax
  int16_t v11; // bx
  int v12; // edx
  int v13; // eax
  int16_t *v14; // eax
  int v15; // edx
  int v16; // eax
  int v17; // eax
  type_ship *v18; // edx
  char v19[16]; // [esp+0h] [ebp-40h] BYREF - the 16-byte record CalcFleetTravel_FF799 fills (v20, v21 = its bytes 4, 5)
  type_colony *v22; // [esp+10h] [ebp-30h]
  type_ship *v23; // [esp+14h] [ebp-2Ch]
  int v24; // [esp+18h] [ebp-28h]
  int v25; // [esp+1Ch] [ebp-24h]
  int v26; // [esp+20h] [ebp-20h]
  int v27; // [esp+24h] [ebp-1Ch]
  int v28; // [esp+28h] [ebp-18h]
  int v29; // [esp+2Ch] [ebp-14h]
  int v30; // [esp+30h] [ebp-10h]
  int v31; // [esp+34h] [ebp-Ch]
  int v32; // [esp+38h] [ebp-8h]
  int v33; // [esp+3Ch] [ebp-4h]

  v30 = a2;
  HIWORD(v6) = HIWORD(ships_197F9C);
  v7 = (uint8_t*)ships_197F9C + 129 * *a1;
  LOWORD(v6) = ships_197F9C[*a1].star;
  v29 = v6;
  LOWORD(v6) = ships_197F9C[*a1].x;
  v27 = v6;
  LOWORD(v7) = ships_197F9C[*a1].y;
  LOWORD(v6) = v30;
  v25 = v7;
  *a3 = -1;
  *a4 = 0x7FFF;
  CalcFleetTravel_FF799(a1, v6, v19);
  if ( ((uint8_t)v19[5]) )
  {
    *a4 = ((uint8_t)v19[4]);
    result = v30;
LABEL_22:
    *a3 = result;
    return result;
  }
  v26 = 0x7FFF;
  v32 = -1;
  v22 = &colonies_192B18[numColonies_199996];
  while ( (uint8_t*)colonies_192B18 < (unsigned int)((char *)v22) )
  {
    --v22;
    if ( v22->owner == word_1AA24C )
    {
      v9 = 17 * v22->planet;
      LOWORD(v9) = *(uint8_t *)((uint8_t*)planets_1930D4 + v9 + 2);
      v31 = v9;
      if ( (_WORD)v9 != (_WORD)v29 && (_WORD)v9 != (_WORD)v30 )
      {
        CalcFleetTravel_FF799(a1, v9, v19);
        if ( ((uint8_t)v19[5]) )
        {
          if ( ((uint8_t)v19[5]) < (int16_t)v26 )
          {
            LOWORD(v10) = ((uint8_t)v19[4]);
            v28 = 0;
            v33 = v10;
            while ( 1 )
            {
              v14 = &a1[(int16_t)v28];
              v15 = *v14;
              if ( v15 == -1 )
                break;
              v23 = ships_197F9C;
              v11 = v31;
              ships_197F9C[v15].star = v31;
              v12 = 129 * *v14;
              v24 = 113 * v11 + (uint8_t*)stars_19306C;
              *(_WORD *)((uint8_t*)v23 + v12 + 103) = stars_19306C[v11].x;
              v13 = 129 * *v14;
              ++v28;
              *(_WORD *)((uint8_t*)v23 + v13 + 105) = stars_19306C[v11].y;
            }
            CalcFleetTravel_FF799(a1, v30, v19);
            while ( (int16_t)v28 > 0 )
            {
              v17 = (int16_t)--v28;
              v18 = &ships_197F9C[a1[(int16_t)v28]];
              v24 = (uint8_t*)ships_197F9C;
              v18->star = v29;
              ships_197F9C[a1[v17]].x = v27;
              v16 = v24 + 129 * a1[v17];
              *(_WORD *)(v16 + 105) = v25;
            }
            if ( ((uint8_t)v19[5]) )
            {
              LOWORD(v16) = ((uint8_t)v19[4]);
              v33 += v16;
              if ( (int16_t)v33 < (int16_t)v26 )
              {
                v26 = v33;
                v32 = v31;
              }
            }
          }
        }
      }
    }
  }
  result = (int16_t)v32;
  if ( (int16_t)v32 != -1 )
  {
    result = v26;
    if ( (int16_t)v26 < *a4 )
    {
      *a4 = v26;
      result = v32;
      goto LABEL_22;
    }
  }
  return result;
}


//----- (000D7B48) --------------------------------------------------------
/* the ship of the list that gets to the star first goes there and leaves the list */
static void SendNearestShip_D7B48(int16_t *ships, int16_t *numShips, int star)
{
  int16_t fleet[2];
  uint8_t travel[16];
  int best = -1;
  int bestNext = -1;
  int bestTurns = 0x7FFF;
  int i;

  fleet[1] = -1;
  for ( i = *numShips - 1; i >= 0; --i )
  {
    int16_t next;
    int16_t turns;

    fleet[0] = ships[i];
    sub_D7923(fleet, star, (_WORD *)&next, &turns);
    if ( next != -1 && turns < bestTurns )
    {
      best = i;
      bestNext = next;
      bestTurns = turns;
    }
  }
  if ( best == -1 )
    return;
  fleet[0] = ships[best];
  CalcFleetTravel_FF799(fleet, bestNext, travel);
  SetShipsDestination_FFD08(fleet, bestNext, travel);
  ships[best] = ships[--*numShips];
}


//----- (000D7C04) --------------------------------------------------------
_DWORD *sub_D7C04( int a1, _DWORD *a2, _DWORD *a3)
{
  int16_t s;
  int16_t k;
  int16_t star;
  type_ship *ship;
  uint16_t (*firepower)[8];

  star = a1;   /* wave 181: v13 saved by the prologue (push eax) */
  a1 = (int16_t)a1;   /* wave 181: the original reads only the low word (movsx) */
  firepower = stars_19306C[a1].inNebula ? dword_1AA1F4 : dword_1AA1DC;
  /* a2[n]: enemy firepower arriving at the star in n turns, a3[n]: within n turns */
  memset(a2, 0, 40);
  for ( s = numShips_199994 - 1; s >= 0; --s )
  {
    ship = &ships_197F9C[s];
    if ( ship->owner == word_1AA24C || (int8_t)ship->status >= 3 )
      continue;
    if ( ship->star == star )
      *a2 += firepower[s][word_1AA24C];
    else if ( (ship->star == star + 500 || ship->star == star + 1000) && ship->eta < 0xAu )
      a2[ship->eta] += firepower[s][word_1AA24C];
  }
  *a3 = *a2;
  for ( k = 1; k < 10; ++k )
    a3[k] = a2[k] + a3[k - 1];
  return &a3[9];
}


//----- (000D7D53) --------------------------------------------------------
int sub_D7D53( int a1, int a2)
{
  int v3; // eax
  unsigned int v4; // ebx
  int v5; // edx
  unsigned int v7; // ecx
  int v8; // ecx
  unsigned int v9; // ecx
  int v10; // [esp+Ch] [ebp-1Ch]
  unsigned int v11; // [esp+10h] [ebp-18h]
  int v12; // [esp+14h] [ebp-14h]
  int v13; // [esp+18h] [ebp-10h]
  char v16; // [esp+24h] [ebp-4h]

  a1 = (int16_t)a1;   /* wave 182: movsx si */
  a2 = (int16_t)a2;
  v16 = stars_19306C[a2].inNebula;
  v3 = numPlayers_199998;
  v4 = -1;
  v12 = 0;
  v11 = -1;
  v5 = 0;
  v13 = numPlayers_199998;
  v10 = 0;
  while ( v3 > 0 )
  {
    --v13;
    --v3;
    if ( v3 != word_1AA24C )
    {
      if ( (((int)dword_1AA200[a2] >> v3) & 1) != 0
        && ((((int)dword_1AA214[a2] >> v3) & 1) != 0 || players_197F98[v13].objective == 100) )
      {
        ++v5;
        v7 = (v16 ? dword_1AA1F4 : dword_1AA1DC)[a1][v3];
        v12 += v7;
        if ( v7 < v4 )
          v4 = v7;
      }
      if ( dword_1AA204[word_1AA24C].unknown14[v3] )
      {
        v9 = (v16 ? dword_1AA1F4 : dword_1AA1DC)[a1][v3];
        v10 += v9;
        if ( v9 < v11 )
          v11 = v9;
      }
    }
  }
  if ( aiStarMonster_1AA23C[a2] )
  {
    /* wave 182: 0xD7EB7 - the known garrison caps the estimate */
    if ( v16 )
      v7 = (uint16_t)CalcShipRawFirepower_5EF09(a1, aiStarMonster_1AA23C[a2]);
    else
      v7 = (uint16_t)CalcShipFirepowerVsShields_5EF17(a1, aiStarMonster_1AA23C[a2]);
    if ( v7 < v4 )
      v4 = v7;
    return v4;
  }
  if ( v5 > 0 )   /* 0xD7ECC */
    return ((v4 + 2) * v5 + v12 - 1) / (unsigned int)(2 * v5);
  v8 = (int16_t)dword_1AA204[word_1AA24C].unknown12;
  if ( v8 > 0 )   /* 0xD7EE5 */
    return ((v11 + 2) * v8 + v10 - 1) / (unsigned int)(2 * v8);
  return ships_197F9C[a1].design.size + 1;   /* 0xD7F18 */
}


//----- (000D7F34) --------------------------------------------------------
int sub_D7F34(int a1, unsigned int a2, int a3)
{
  int16_t v3; // di
  int v4; // esi
  int v5; // ebx
  int v8; // edx
  int i; // ebx
  uint16_t v10; // ax
  char v14; // [esp+Ch] [ebp-4h]

  v3 = a1;
  v4 = 0x7FFF;
  v14 = stars_19306C[a3].inNebula;
  if ( (_BYTE)a2 )
  {
    v5 = numPlayers_199998;
    while ( v5 > 0 )
    {
      --v5;
      if ( (((int)a2 >> v5) & 1) != 0 )
      {
        v8 = (v14 ? dword_1AA1F4 : dword_1AA1DC)[a1][v5];
        if ( v8 < (int16_t)v4 )
          v4 = v8;
      }
    }
  }
  if ( BYTE1(a2) )
  {
    for ( i = 8; i < 15; ++i )
    {
      if ( (((int)a2 >> i) & 1) != 0 )
      {
        if ( v14 )
          v10 = ((int (*)(_DWORD, _DWORD))CalcShipRawFirepower_5EF09)(v3, (int16_t)i);
        else
          v10 = ((int (*)(_DWORD, _DWORD))CalcShipFirepowerVsShields_5EF17)(v3, (int16_t)i);
        if ( v10 < (int16_t)v4 )
          v4 = v10;
      }
    }
  }
  return v4;
}


//----- (000D7FF7) --------------------------------------------------------
char sub_D7FF7(int a1, int16_t *a2, int a3, int a4)
{
  int v6; // ebx
  uint8_t v7; // al
  int i; // eax
  int v9 = 0; // eax
  int v10; // ecx
  int v11; // ecx
  _BOOL1 v12; // al
  int16_t v13; // bx
  type_ship *v14; // eax
  int16_t v15; // ax
  uint8_t* v16; // ebx
  int16_t v17; // ax
  unsigned int v18; // edx
  int v19; // edx
  int v20; // eax
  _BOOL1 v21; // bl
  int16_t v22; // ax
  int v23; // ecx
  uint8_t* v24; // ebx
  int16_t v25; // ax
  type_ship *v26; // eax
  int16_t v27; // ax
  type_ship *v28; // eax
  int v29; // ebx
  int16_t v30; // bx
  int v31; // eax
  int16_t v32; // ax
  char v33; // bl
  int16_t v34; // ax
  int v35; // edi
  uint8_t* v36; // ebx
  int16_t v37; // ax
  type_ship *v38; // eax
  int v39; // eax
  int v40; // eax
  int v41; // edx
  int v42; // ebx
  _WORD *v43; // ecx
  int v44; // eax
  _WORD *v45; // eax
  int16_t v46; // cx
  int16_t v47; // dx
  int v49; // [esp+0h] [ebp-48Eh]
  int16_t v50[502]; // [esp+4h] [ebp-48Ah] BYREF
  _DWORD v51[10]; // [esp+3F0h] [ebp-9Eh] BYREF
  _DWORD v52[10]; // [esp+418h] [ebp-76h] BYREF
  _DWORD v53[10]; // [esp+440h] [ebp-4Eh] BYREF
  _BYTE v54[16]; // [esp+468h] [ebp-26h] BYREF
  int v56; // [esp+47Ch] [ebp-12h]
  unsigned int v57; // [esp+480h] [ebp-Eh]
  int v58; // [esp+484h] [ebp-Ah]
  int v59; // [esp+488h] [ebp-6h]
  type_ship *v60; // [esp+48Ch] [ebp-2h]
  type_ship *v61; // [esp+490h] [ebp+2h]
  int v64; // [esp+49Ch] [ebp+Eh]
  int v65; // [esp+4A0h] [ebp+12h]
  unsigned int v66; // [esp+4A4h] [ebp+16h]
  int v67; // [esp+4A8h] [ebp+1Ah]
  int v68; // [esp+4ACh] [ebp+1Eh]
  int v69; // [esp+4B0h] [ebp+22h]
  int16_t *v71; // [esp+4B8h] [ebp+2Ah]
  int v72; // [esp+4BCh] [ebp+2Eh]
  int v73; // [esp+4C0h] [ebp+32h]
  int v74; // [esp+4C4h] [ebp+36h]
  int v75; // [esp+4C8h] [ebp+3Ah]
  int v76; // [esp+4CCh] [ebp+3Eh]
  unsigned int v77; // [esp+4D0h] [ebp+42h]
  int16_t v78; // [esp+4D4h] [ebp+46h] BYREF
  int v79; // [esp+4D8h] [ebp+4Ah]
  int v80; // [esp+4DCh] [ebp+4Eh]
  int v81; // [esp+4E0h] [ebp+52h]
  int v82; // [esp+4E4h] [ebp+56h]
  int v83; // [esp+4E8h] [ebp+5Ah] BYREF
  int v84; // [esp+4ECh] [ebp+5Eh]
  int v85; // [esp+4F0h] [ebp+62h] BYREF
  int16_t v86; // [esp+4F4h] [ebp+66h] BYREF
  char v87; // [esp+4F8h] [ebp+6Ah]
  char v88; // [esp+4FCh] [ebp+6Eh]
  _BOOL1 v89; // [esp+500h] [ebp+72h]
  char v90; // [esp+504h] [ebp+76h]
  char v91; // [esp+508h] [ebp+7Ah]
  char v92; // [esp+50Ch] [ebp+7Eh]

  v49 = a1;   /* wave 181: v49 saved by the prologue (push eax) */
  v76 = a4;
  memset(v51, 0, sizeof(v51));
  sub_D7C04(a3, v53, v52);
  v6 = numPlayers_199998;
  v87 = 0;
  v65 = 0x7FFF;
  v64 = -1;
  v92 = -1;
  v75 = -1;
  v58 = -1;
  v72 = -1;
  while ( v6 > 0 )
  {
    --v6;
    if ( v6 != word_1AA24C )
    {
      v7 = dword_1AA248->foreignPolicies[v6];
      if ( !v7 || v7 > 3u || players_197F98[v6].objective == 100 )
      {
        for ( i = 9; i >= 0; --i )
          v51[i] += dword_1AA208[a3][v6][word_1AA24C][i];
      }
    }
  }
  v67 = *a2;
  v71 = (int16_t *)(v49 + 2 * v67);
  while ( v67 > 0 )
  {
    --v71;
    HIWORD(v9) = HIWORD(v71);
    LOWORD(v9) = *v71;
    v10 = 129 * *v71;
    --v67;
    v69 = 0;
    v11 = (uint8_t*)ships_197F9C + v10;
    v50[0] = v9;
    v73 = 1;
    if ( *(int16_t *)(v11 + 101) >= 72 )
    {
      v77 = 0;
      v23 = 1;
      v24 = 129 * numShips_199994 + (uint8_t*)ships_197F9C;
      while ( v24 > (uint8_t*)ships_197F9C )
      {
        v25 = *(char *)(v24 - 30);
        v24 -= 129;
        if ( v25 == word_1AA24C )
        {
          v61 = ships_197F9C;
          v26 = &ships_197F9C[v50[0]];
          if ( *(_WORD *)(v24 + 101) == (uint16_t)v26->star
            && *(char *)(v24 + 100) < 3
            && *(_WORD *)(v24 + 103) == v26->x
            && *(_WORD *)(v24 + 105) == v26->y )
          {
            v59 = (int16_t)a3;
            v74 = 129;
            v27 = sub_D7D53((int)(v24 - ((int)(intptr_t)v61)) / 129, a3);   /* wave 182: result was dropped */
            v77 += v27;
            v74 = 129;
            ++v23;
            ++v73;
            v50[v23 - 1] = (int)(v24 - (uint8_t*)ships_197F9C) / 129;
          }
        }
      }
      v50[v23] = -1;
      v28 = &ships_197F9C[v50[0]];
      if ( v28->star - 500 == a3 )
      {
        if ( v28->eta < 0xAu )
        {
          v29 = v28->eta;
          if ( v29 <= v76 && v29 < v65 && v52[v29] < v77 )
          {
            v90 = 1;
            v30 = v28->eta;
LABEL_65:
            ++v30;
            while ( v30 < 10 && v90 )
            {
              if ( v77 > v53[v30] )
                goto LABEL_65;
              v90 = 0;
            }
            if ( v90 )
            {
              v65 = v28->eta;
              v64 = v67;
              v92 = 0;
              v31 = v73 - 1;
              v75 = a3;
              goto LABEL_85;
            }
          }
        }
      }
      else
      {
        sub_D7923(v50, (int16_t)a3, &v78, (int16_t *)&v83);
        if ( v78 != -1 && (int16_t)v83 < 10 && (int16_t)v83 <= v76 && (int16_t)v83 < v65 && v52[(int16_t)v83] < v77 )
        {
          v32 = v83;
          v33 = 1;
LABEL_78:
          ++v32;
          while ( v32 < 10 && v33 )
          {
            if ( v77 > v53[v32] )
              goto LABEL_78;
            v33 = 0;
          }
          if ( v33 )
          {
            v65 = (int16_t)v83;
            v64 = v67;
            v75 = v78;
            v31 = v73 - 1;
            v92 = 1;
LABEL_85:
            v58 = v31;
            v72 = v31;
          }
        }
      }
    }
    else
    {
      LOWORD(v9) = *(_WORD *)(v11 + 101);
      v82 = v9;
      v9 = (int16_t)v9;
      LOWORD(v9) = (_WORD)dword_1AA1C8[word_1AA24C][(int16_t)v9];
      v79 = v9;
      if ( (int16_t)v9 != -1 )
      {
        v57 = 0;
        v56 = 0;
        v12 = v76 < 10 || v52[9];
        v88 = 0;
        v13 = v79;
        v89 = v12;
        while ( !v88 )
        {
          if ( v13 < word_1AA218
            && (v14 = &ships_197F9C[dword_1AA1D4[v13]],
                v60 = ships_197F9C,
                v14->owner == word_1AA24C)
            && (uint16_t)v14->star == (_WORD)v82 )
          {
            v74 = 129;
            ++v69;
            v15 = sub_D7D53((((int)(intptr_t)v14) - ((int)(intptr_t)v60)) / 129, a3);   /* wave 182: result was dropped */
            ++v13;
            v56 += v15;
          }
          else
          {
            v88 = 1;
          }
        }
        v81 = v79;
        v66 = 2 * v73;
        v91 = 0;
        v68 = v73 - 1;
        while ( !v91 )
        {
          if ( word_1AA218 > (int16_t)v81 )
          {
            v16 = (uint8_t*)ships_197F9C + 129 * dword_1AA1D4[(int16_t)v81];
            if ( *(char *)(v16 + 99) == word_1AA24C && *(_WORD *)(v16 + 101) == (_WORD)v82 )
            {
              v59 = (int16_t)a3;
              v17 = sub_D7D53((v16 - (uint8_t*)ships_197F9C) / 129, a3);   /* wave 182: result was dropped */
              v57 += v17;
              ++v81;
              v18 = v66;
              v66 += 2;
              *(int16_t *)((char *)v50 + v18) = (v16 - (uint8_t*)ships_197F9C) / 129;
              v19 = v59;
              v50[v66 / 2] = -1;
              ++v68;
              sub_D7923(v50, v19, &v86, (int16_t *)&v85);
              ++v73;
              if ( v86 != -1 && (int16_t)v85 <= v76 )
              {
                if ( !v89 && (int)(2 * v57) < v56 )
                  continue;
                if ( (int16_t)v85 >= 10 || (int16_t)v85 >= v65 )
                {
                  v91 = 1;
                }
                else
                {
                  v20 = (int16_t)v85 + 2;
                  if ( v20 >= 10 )
                    v20 = 9;
                  if ( v52[v20] < v57 )
                  {
                    v21 = 1;
                    v22 = v85 + 1;
                    if ( v57 < v51[(int16_t)v85] )
                      v21 = (int)v57 >= v56;
                    while ( v22 < 10 && v21 )
                    {
                      if ( v57 >= v53[v22] )
                        ++v22;
                      else
                        v21 = 0;
                    }
                    if ( v21 )
                    {
                      v65 = (int16_t)v85;
                      v64 = v67;
                      v75 = v86;
                      v58 = v68;
                      v92 = 2;
                      v72 = v69;
                    }
                  }
                }
                if ( v89 || (int)(2 * v57) < v56 )
                  continue;
              }
            }
          }
          v91 = 1;
        }
      }
    }
  }
  if ( v64 != -1 )
  {
    v34 = *(_WORD *)(v49 + 2 * v64);
    v50[0] = v34;
    if ( v92 )
    {
      if ( (uint8_t)v92 <= 1u )
      {
        v35 = 1;
        v36 = 129 * numShips_199994 + (uint8_t*)ships_197F9C;
        while ( v36 > (uint8_t*)ships_197F9C )
        {
          v37 = *(char *)(v36 - 30);
          v36 -= 129;
          if ( v37 == word_1AA24C )
          {
            v38 = &ships_197F9C[v50[0]];
            if ( *(_WORD *)(v36 + 101) == (uint16_t)v38->star
              && *(char *)(v36 + 100) < 3
              && *(_WORD *)(v36 + 103) == v38->x
              && *(_WORD *)(v36 + 105) == v38->y )
            {
              v39 = (int)(v36 - (uint8_t*)ships_197F9C) / 129;
              ++v35;
              *(_BYTE *)(v36 + 127) = 4;
              v50[v35 - 1] = v39;
            }
          }
        }
        v50[v35] = -1;
      }
      else if ( v92 == 2 )
      {
        v40 = 129 * v34;
        LOWORD(v40) = ships_197F9C[v34].star;
        v84 = v40;
        v41 = (int16_t)v40;
        v42 = 0;
        v43 = (_WORD *)(2 * dword_1AA1C8[word_1AA24C][(int16_t)v40] + ((int)(intptr_t)dword_1AA1D4));
        v44 = 1;
        while ( v42 < v58 )
        {
          LOWORD(v41) = *v43;
          v80 = v41;
          ++v44;
          ++v42;
          ships_197F9C[(int16_t)v41].mission = 4;
          HIWORD(v41) = HIWORD(v80);
          ++v43;
          v50[v44 - 1] = v80;
        }
        v50[v44] = -1;
        if ( v58 >= v72 )
        {
          dword_1AA1C8[word_1AA24C][(int16_t)v84] = -1;
        }
        else
        {
          v45 = (_WORD *)&dword_1AA1C8[word_1AA24C][(int16_t)v84];
          *v45 += v58;
        }
      }
    }
    if ( v92 )
    {
      v46 = v75;
      CalcFleetTravel_FF799(v50, v75, v54);
      SetShipsDestination_FFD08(v50, v46, v54);
    }
    v47 = *(_WORD *)(2 * --*a2 + v49);
    v87 = 1;
    *(_WORD *)(v49 + 2 * v64) = v47;
  }
  return v87;
}


//----- (000D87BB) --------------------------------------------------------
/* index of the ship that is at the star or arrives there first, -1 = none */
static int FindFirstShip_D87BB(const int16_t *ships, int numShips, int star)
{
  int best = -1;
  int bestEta = 0x7FFF;
  int i;

  for ( i = numShips - 1; i >= 0; --i )
  {
    const type_ship *ship = &ships_197F9C[ships[i]];

    if ( ship->star == star )
      return i;
    if ( (ship->star - 500 == star || ship->star - 1000 == star) && ship->eta < bestEta )
    {
      best = i;
      bestEta = ship->eta;
    }
  }
  return best;
}


//----- (000D8847) --------------------------------------------------------
/* Stars by the firepower of the player against the weakest rival; the rivals who know the first star count for both. */
static int CompareStarsBySafety_D8847(const uint8_t *a, const uint8_t *b)
{
  uint32_t weakestA = 0xFFFFFFFF;
  uint32_t weakestB = 0xFFFFFFFF;
  int player;

  for ( player = numPlayers_199998 - 1; player >= 0; --player )
  {
    if ( player == word_1AA24C || ((dword_1AA214[*a] >> player) & 1) == 0 )
      continue;
    if ( dword_1AA208[*a][word_1AA24C][player][0] < weakestA )
      weakestA = dword_1AA208[*a][word_1AA24C][player][0];
    if ( dword_1AA208[*b][word_1AA24C][player][0] < weakestB )
      weakestB = dword_1AA208[*b][word_1AA24C][player][0];
  }
  if ( weakestA == 0xFFFFFFFF )
    weakestA = 0;
  if ( weakestB == 0xFFFFFFFF )
    weakestB = 0;
  return weakestA < weakestB ? -1 : weakestA > weakestB;
}


//----- (000D892B) --------------------------------------------------------
static bool AreMonstersAtStar_D892B(int star)
{
  int i;

  for ( i = numShips_199994 - 1; i >= 0; --i )
    if ( ships_197F9C[i].owner >= 8 && ships_197F9C[i].star == star && !ships_197F9C[i].status )
      return true;
  return false;
}


//----- (000D896F) --------------------------------------------------------
/* the free colony ships go to the best targets, with an escort where somebody else can be; the rest waits at a post */
static void SendColonyShips_D896F(const type_ai_ship_value *targets, int16_t *numTargets)
{
  int16_t ships[500];
  int16_t otherShips[500];
  int16_t *others = &otherShips[500];   /* filled from the end */
  int16_t fleet[2];
  uint8_t posts[72];
  uint8_t travel[16];
  int16_t numShips = 0;
  int numOthers = 0;
  int numPosts = 0;
  int star;
  int i;

  for ( i = numShips_199994 - 1; i >= 0; --i )
  {
    type_ship *ship = &ships_197F9C[i];

    if ( ship->design.type != 1 )
      continue;
    if ( ship->owner == word_1AA24C && sub_FF6BE(ship) )
      ships[numShips++] = i;
    else if ( (int8_t)ship->status < 3 )
    {
      *--others = i;
      ++numOthers;
    }
  }

  for ( ; *numTargets > 0 && numShips > 0; --*numTargets )
  {
    star = planets_1930D4[targets[*numTargets - 1].unknown0].star;
    if ( (dword_1AA200[star] & ~(1 << word_1AA24C)) != 0 || dword_1AA1F8[star].unknown1[word_1AA24C][5] || AreMonstersAtStar_D892B(star) )
    {
      int first = FindFirstShip_D87BB(others, numOthers, star);

      if ( !sub_D7FF7((int)(intptr_t)ships, &numShips, star, first == -1 ? 0x7FFF : ships_197F9C[others[first]].eta) && first != -1 )
      {
        others[first] = others[0];
        ++others;
        --numOthers;
      }
    }
    else if ( (uint8_t)difficulty_199CB0 >= 2 || difficulty_199CB0 && dword_1AA248->objective == 2
      || ((dword_1AA214[star] >> word_1AA24C) & 1) != 0 )
      SendNearestShip_D7B48(ships, &numShips, star);
  }
  if ( numShips <= 0 )
    return;

  for ( star = numStars_19999A - 1; star >= 0; --star )
    if ( ((stars_19306C[star].isStagepoint >> word_1AA24C) & 1) != 0 && ((stars_19306C[star].blockaded >> word_1AA24C) & 1) == 0 )
      posts[numPosts++] = star;
  fleet[1] = -1;
  while ( numShips > 0 )
  {
    ShuffleByteArray_FE9B5(posts, numPosts);
    fleet[0] = ships[--numShips];
    qsort(posts, numPosts, 1, CompareStarsBySafety_D8847);
    for ( i = numPosts - 1; i >= 0; --i )
    {
      CalcFleetTravel_FF799(fleet, posts[i], travel);
      if ( travel[5] )
      {
        SetShipsDestination_FFD08(fleet, posts[i], travel);
        posts[i] = posts[--numPosts];
        break;
      }
    }
  }
}


//----- (000D8C79) --------------------------------------------------------
/* the planet the next colony ship would go to, -1 = none */
int FindColonyTarget_D8C79(int playerId)
{
  type_ai_ship_value targets[360];

  word_1AA24C = playerId;
  dword_1AA248 = &players_197F98[playerId];
  ListColonyTargets_D76B8(targets, &word_1AA24E);
  qsort(targets, word_1AA24E, sizeof(*targets), CompareTargets_D7662);
  RemoveTakenTargets_D7764(targets, &word_1AA24E);
  return word_1AA24E > 0 ? targets[word_1AA24E - 1].unknown0 : -1;
}


//----- (000D8D11) --------------------------------------------------------
int sub_D8D11(int a1, int a2)
{
  int v3;
  int v4;
  int v5;
  int v6;
  uint16_t *v7;

  /* wave 182: rewritten from the asm - Hex-Rays lost the whole body */
  a1 = (int16_t)a1;
  a2 = (int16_t)a2;
  v3 = colonies_192B18[a1].owner;
  switch ( *((uint8_t *)&players_197F98[a2] + 1575 + v3) )   /* 0xD8D2F [edx+ebx+627h] */
  {
    case 4:
      v4 = 2;
      v5 = 4;
      break;
    case 6:
      v4 = 0;
      v5 = 6;
      break;
    default:
      v4 = 1;
      v5 = 5;
      break;
  }
  if ( *((uint8_t *)&players_197F98[a2] + 2232) && !*((uint8_t *)&players_197F98[v3] + 2232) )
  {
    ++v4;
    --v5;
  }
  v6 = colonies_192B18[a1].planet;
  v7 = (uint16_t *)off_183554;
  return (v7[360 * v3 + v6] * v5 + v7[360 * a2 + v6] * v4) / 6;
}


//----- (000D8DE1) --------------------------------------------------------
char sub_D8DE1(int a1, int a2)
{
  uint8_t v3; // dl
  char result; // al
  uint8_t v5; // dl

  v3 = players_197F98[a1].foreignPolicies[a2];
  result = 2;
  if ( v3 >= 4u && v3 <= 6u )
    result = 1;
  if ( result == 2 )
  {
    v5 = players_197F98[a1].personality;
    if ( v5 <= 3u )
    {
      result = 1;
    }
    else if ( v5 <= 5u )
    {
      result = 0;
    }
  }
  if ( result == 2 && players_197F98[a1].objective == 1 )
    result = 1;
  if ( result == 2 )
    return 1;
  return result;
}


//----- (000D8E52) --------------------------------------------------------
int sub_D8E52(int a1, int a2, int a3)
{
  int v3; // ebx
  int v4; // edi
  int v5; // esi
  int v6; // eax
  int v7; // eax
  int v11; // [esp+Ch] [ebp-4h]

  a2 = (int8_t)a2;   /* edx spilled to var_C (byte ptr): read as a byte */
  a3 = (int16_t)a3;   /* ebx spilled to var_10 (word ptr): read as a word */
  v3 = numStars_19999A;
  v4 = 0;
  v5 = numStars_19999A;
  while ( v3 > 0 )
  {
    v6 = stars_19306C[v5 - 1].hasColony;
    --v5;
    --v3;
    if ( ((v6 >> a2) & 1) != 0 )
    {
      v11 = players_197F98[a1].unknown804;
      v7 = CalcStarDistance_EBEB7(v3, a3);   /* wave 182: result was dropped */
      if ( v7 <= v11 && !(uint16_t)GetBit_1276F0((uint8_t*)&stars_19306C[v5] + 31, a3) )
        ++v4;
    }
  }
  return v4;
}


//----- (000D8ED2) --------------------------------------------------------
/* only the ratio counts: at most 3 : 1, never a zero */
static void LimitOdds(uint32_t *ours, uint32_t *theirs)
{
  if ( 3 * *theirs < *ours )
  {
    *ours = 3;
    *theirs = 1;
  }
  else if ( !*ours )
  {
    *ours = 1;
    *theirs = 1;
  }
}

static void ScaleDown(uint32_t *ours, uint32_t *theirs)
{
  if ( *theirs >= 0x10000 )
  {
    *ours >>= 8;
    *theirs >>= 8;
  }
}

/* the firepower of the ships the colony finishes before the fleet arrives */
static int CountNewDefenders(const type_colony *colony, int turns)
{
  int production = (int16_t)colony->buildProgress;
  int money = players_197F98[colony->owner].bc;
  int firepower = 0;
  int finished = 0;
  int i;

  for ( i = 0; i < 7 && production + money > 0 && finished < turns; ++i )
  {
    int item = colony->buildQueue[i];
    int design = -(item + 100);
    int cost;

    if ( item > -100 || ships_197F9C[design].design.type )
      continue;
    cost = (int16_t)ships_197F9C[design].design.cost;
    if ( cost <= production )
      production -= cost;
    else
    {
      int price = CalcBuyCost_E1002((char *)colony, item, production);

      if ( price > money )
        continue;
      money -= price;
      production = 0;
    }
    firepower += (uint16_t)CalcShipFirepowerVsShields_5EF17(design, word_1AA24C);
    ++finished;
  }
  return firepower;
}

/* How good is the colony as a target of the fleet that arrives there in the given turns, 0 = not at all.
   mission: 1 = invade, 6 = invade, the ships win for sure, 2 = blockade. */
int RateTarget_D8ED2(int colonyId, const int16_t *ships, int turns, uint8_t *mission, uint8_t *hopeless,
                     type_ai_target *target, int minPopulation)
{
  const type_colony *colony = &colonies_192B18[colonyId];
  int owner = colony->owner;
  int star = planets_1930D4[colony->planet].star;
  int race;
  uint8_t margin = sub_D8DE1(word_1AA24C, owner);
  uint32_t attack = 0;
  uint32_t defence;
  uint32_t bases;
  uint32_t soldiers = 0;
  uint32_t garrison;
  uint32_t size = 0;
  uint32_t score;
  int value;
  int i;

  if ( colony->population < minPopulation && !colony->isOutpost && dword_1AA248->personality != 1 )
    for ( i = colony->population - 1; i >= 0; --i )
      if ( (colony->colonists[i] & 0xF) == word_1AA24C )
        return 0;

  race = (int16_t)sub_E5AE7((char *)colony);
  for ( i = 0; ships[i] != -1; ++i )
  {
    attack += (stars_19306C[star].inNebula ? dword_1AA1F4 : dword_1AA1DC)[ships[i]][owner];
    soldiers += dword_1AA1FC[ships[i]][race];
    size += 1 << ships_197F9C[ships[i]].design.size;
  }
  if ( !target && size > 150 && size * (attack / 150) > attack )
    attack = size * (attack / 150);
  defence = dword_1AA208[star][owner][word_1AA24C][turns] + CountNewDefenders(colony, turns);
  if ( !(attack + soldiers) || 4 * defence > 3 * attack )
  {
    *hopeless = 1;
    for ( i = turns; i < 10; ++i )
      aiStarDanger_1AA240[star][i] = 1;
    return 0;
  }

  value = sub_D8D11(colonyId, word_1AA24C);
  bases = (uint16_t)sub_5F804(colonyId, word_1AA24C);
  garrison = (uint16_t)sub_5F747(colonyId, word_1AA24C);
  if ( defence + bases >= attack + margin || garrison >= soldiers + margin )
  {
    *mission = 2;
    LimitOdds(&attack, &defence);
    score = attack * value / (2 * defence);
    /* somebody else blockades it already */
    if ( ((stars_19306C[star].blockaded >> owner) & 1) != 0 && stars_19306C[star].blockadedBy[owner] != 1 << word_1AA24C )
      score = 0;
  }
  else
  {
    *mission = 1;
    defence += bases;
    LimitOdds(&attack, &defence);
    LimitOdds(&soldiers, &garrison);
    if ( !target && attack == 3 && defence == 1 )
      *mission = 6;
    ScaleDown(&attack, &defence);
    ScaleDown(&soldiers, &garrison);
    score = soldiers * (attack * value / defence) / garrison * ISqrt_134C92(100 * sub_D8E52(word_1AA24C, owner, star)) / 10;
    if ( target )
    {
      target->score = soldiers * (100 * attack / defence) / garrison;
      if ( target->score > target->minScore )
      {
        target->planet = colony->planet;
        target->value = value;
      }
      else
        score = 0;
    }
  }
  if ( turns <= 1 )
    score += score / 6;
  return score > 0xFFFF ? 0xFFFF : score;
}


//----- (000D93F8) --------------------------------------------------------
/* the ships of the player's fleet at the star, -1 at the end; returns the count */
static int ListFleet_D93F8(int playerId, int star, int16_t *ships)
{
  int first = dword_1AA1C8[playerId][star];
  int count = 0;
  int i;

  ships[count++] = dword_1AA1D4[first];
  for ( i = first + 1; i != word_1AA218; ++i )
  {
    const type_ship *ship = &ships_197F9C[dword_1AA1D4[i]];

    if ( ship->owner != playerId || ship->star != star )
      break;
    if ( ship->mission != 5 || star == (int8_t)dword_1AA248->unknown1420[18] )
      ships[count++] = dword_1AA1D4[i];
  }
  ships[count] = -1;
  return count;
}


//----- (000D94B3) --------------------------------------------------------
/* Sends the fleet at the star to one of the best targets for the mission; with a target it only looks for the
   best planet of target->owner. */
static void SendFleetToTarget_D94B3(int star, type_ai_target *target, int mission, int minPopulation)
{
  uint16_t scores[250] = { 0 };
  uint8_t missions[250];
  uint8_t hopeless[72] = { 0 };
  int16_t ships[502];
  uint8_t travel[16];
  type_ai_target found = { 0 };
  int numShips = ListFleet_D93F8(word_1AA24C, star, ships);
  int best = 0;
  int goal;
  int i;

  if ( target )
    found = *target;
  for ( i = numColonies_199996 - 1; i >= 0; --i )
  {
    int owner = colonies_192B18[i].owner;

    if ( owner == -1 || (target ? target->owner != owner : !sub_D7669(word_1AA24C, owner)) )
      continue;
    goal = planets_1930D4[colonies_192B18[i].planet].star;
    if ( hopeless[goal] || ((dword_1AA214[goal] >> word_1AA24C) & 1) == 0 )
      continue;
    CalcFleetTravel_FF799(ships, goal, travel);
    if ( !travel[5] || travel[4] >= 10 )
      continue;
    scores[i] = RateTarget_D8ED2(i, ships, travel[4], &missions[i], &hopeless[goal], target ? &found : 0, minPopulation);
    if ( !scores[i] )
      continue;
    if ( missions[i] != mission )
      scores[i] = 0;
    else if ( scores[i] > best )
    {
      best = scores[i];
      if ( target && found.planet != -1 )
      {
        target->planet = found.planet;
        target->value = found.value;
        target->score = found.score;
      }
    }
  }
  if ( !best || target )
    return;

  for ( i = 0; i < 250; ++i )
    if ( 3 * scores[i] < 2 * best )
      scores[i] = 0;
  i = (int16_t)RandomWeightedIndex_FE92D(scores, 250);
  goal = planets_1930D4[colonies_192B18[i].planet].star;
  dword_1AA1C8[word_1AA24C][star] = -1;
  CalcFleetTravel_FF799(ships, goal, travel);
  SetShipsDestination_FFD08(ships, goal, travel);
  while ( numShips > 0 )
    ships_197F9C[ships[--numShips]].mission = missions[i];
}


//----- (000D97EE) --------------------------------------------------------
/* all fleets of the player that have no task yet */
static void SendFleets_D97EE(int mission, int minPopulation)
{
  int star;

  for ( star = numStars_19999A - 1; star >= 0; --star )
    if ( dword_1AA1C8[word_1AA24C][star] != -1 )
      SendFleetToTarget_D94B3(star, 0, mission, minPopulation);
}


//----- (000D983F) --------------------------------------------------------
/* a star of the AI player where enemies are or arrive within 10 turns */
typedef struct {
  int star;
  uint16_t attackers;       /* bit per player, 8..14 the monsters */
  uint8_t firstTurn;
  uint32_t strength[10];    /* of the attackers, per turn */
  uint8_t players[8];       /* which players attack */
} type_ai_threat;

/* Leaves out the stars that cannot be held in any turn; keepLast: not the last one. */
static void DropHopelessStars_D983F(type_ai_threat *threats, int *numThreats, bool keepLast)
{
  int i;
  int turn;
  int player;

  for ( i = *numThreats - 1; i >= 0; --i )
  {
    int star = threats[i].star;
    bool hopeless = true;

    for ( turn = 0; turn < 10 && hopeless; ++turn )
    {
      uint32_t ours = 0xFFFFFFFF;
      uint32_t theirs = 0;

      for ( player = numPlayers_199998 - 1; player >= 0; --player )
        if ( threats[i].players[player] )
        {
          if ( dword_1AA208[star][word_1AA24C][player][turn] < ours )
            ours = dword_1AA208[star][word_1AA24C][player][turn];
          theirs += dword_1AA1F0[star][player][word_1AA24C][turn];
        }
      if ( theirs < ours )
        hopeless = false;
    }
    if ( hopeless && (!keepLast || *numThreats > 1) )
    {
      --*numThreats;
      memmove(&threats[i], &threats[i + 1], (*numThreats - i) * sizeof(*threats));
      memset(aiStarDanger_1AA240[star], 1, 10);
    }
  }
}


//----- (000D99D8) --------------------------------------------------------
/* the player's ships from the list that are free for a new task or fly to a threatened star; returns the count */
static int ListDefenders_D99D8(int16_t *ships, const int8_t *threatIndex)
{
  int count = 0;
  int i;

  for ( i = word_1AA218 - 1; i >= 0; --i )
  {
    int index = dword_1AA1D4[i];
    type_ship *ship = &ships_197F9C[index];

    if ( ship->owner != word_1AA24C )
      continue;
    if ( sub_FF6BE(ship) )
    {
      switch ( ship->mission )
      {
        case 0:
        case 2:
        case 3:
        case 5:
        case 7:
          ships[count++] = index;
          break;
      }
    }
    else if ( threatIndex[(int16_t)sub_1003F2((int)(intptr_t)ship, 0)] != -1 )
      ships[count++] = index;
  }
  return count;
}


//----- (000D9A7E) --------------------------------------------------------
/* Every ship goes to the threatened star it reaches first; from those the one where it helps more. When a star
   cannot be held with it, the last star of the list is left out and the ships are divided again. */
static void SendDefenders_D9A7E(type_ai_threat *threats, int numThreats, const int8_t *threatIndex, bool keepHopeless)
{
  int16_t ships[500];
  int numShips = ListDefenders_D99D8(ships, threatIndex);
  uint32_t sent[72][10];     /* our strength at the star per turn */
  int16_t power[72];         /* of the current ship at the star */
  int8_t goal[500];          /* star the ship goes to */
  int8_t nextStop[500];
  int8_t equalTurn[72];      /* the first turn we are as strong as the attackers, -1 = never */
  int8_t safeTurn[72];       /* the first turn we are 4 times stronger */
  uint8_t travel[16];
  int16_t fleet[2];
  bool failed;
  int i;
  int k;
  int turn;

  DropHopelessStars_D983F(threats, &numThreats, keepHopeless);
  do
  {
    if ( numThreats <= 0 )
      return;
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    memset(goal, -1, sizeof(goal));
    memset(nextStop, -1, sizeof(nextStop));
    memset(sent, 0, sizeof(sent));
    /* The original does not clear it and reads the garbage of the stack for a star that cannot be held
       (keepHopeless). -1 is the value it stores for such a star in the other case; DOSBox has the same fix. */
    memset(equalTurn, -1, sizeof(equalTurn));
    for ( i = numShips - 1; i >= 0; --i )
    {
      const type_ship *ship = &ships_197F9C[ships[i]];
      char dimensional = GetBit_1276F0(ship->design.specials, 11);
      const type_ai_threat *best = 0;
      int bestTurns = 10;

      for ( k = numThreats - 1; k >= 0; --k )
      {
        const type_ai_threat *threat = &threats[k];
        int star = threat->star;
        uint16_t next;
        int turns;
        bool better;

        power[star] = sub_D7F34(ships[i], threat->attackers, star);
        if ( ship->star >= 72 )
          turns = sub_D383F(ships[i], star, &next);
        else
          turns = sub_D3576(word_1AA24C, ship->star, star, &next, dimensional);
        if ( turns >= 10 )
          continue;
        better = turns < bestTurns || turns == bestTurns && !best;
        if ( turns == bestTurns && best )
        {
          for ( turn = turns; !threat->strength[turn] && !best->strength[turn]; ++turn )
            ;
          better = threat->strength[turn]
                && (!best->strength[turn]
                 || sub_FEB70(sent[star][turn], threat->strength[turn], sent[best->star][turn], best->strength[turn]) < 0);
        }
        if ( better )
        {
          best = threat;
          bestTurns = turns;
          goal[ships[i]] = star;
          nextStop[ships[i]] = next;
        }
      }
      if ( best )
        for ( turn = bestTurns; turn < 10; ++turn )
          sent[best->star][turn] += power[best->star];
    }

    failed = false;
    for ( k = numThreats - 1; k >= 0; --k )
    {
      const type_ai_threat *threat = &threats[k];
      int star = threat->star;
      bool equal = false;

      safeTurn[star] = 10;
      for ( turn = 0; turn < 10 && safeTurn[star] == 10; ++turn )
      {
        if ( !threat->strength[turn] && threat->strength[9] || threat->strength[turn] > sent[star][turn] )
          continue;
        if ( !equal )
          equalTurn[star] = turn;
        equal = true;
        if ( 4 * (threat->strength[turn] + 2) < sent[star][turn] )
          safeTurn[star] = turn;
      }
      if ( !equal && !keepHopeless )
        failed = true;
    }
    if ( failed )
      --numThreats;
  }
  while ( failed );

  fleet[1] = -1;
  for ( i = numShips - 1; i >= 0; --i )
  {
    int index = ships[i];
    type_ship *ship = &ships_197F9C[index];
    int star;

    if ( nextStop[index] == -1 || !sub_FF6BE(ship) )
      continue;
    fleet[0] = index;
    CalcFleetTravel_FF799(fleet, nextStop[index], travel);
    if ( safeTurn[goal[index]] < travel[4] )
      continue;
    star = (int16_t)FindStarAt_7A3E3(ship->x, ship->y);
    ship->mission = 5;
    if ( equalTurn[goal[index]] > travel[4] && ship->status != 1 )
    {
      if ( ship->status == 2 )
      {
        ship->star = star;
        ship->status = 0;
      }
      continue;
    }
    SetShipsDestination_FFD08(fleet, nextStop[index], travel);
    dword_1AA1C8[word_1AA24C][star] = -1;
  }
}


//----- (000D9F85) --------------------------------------------------------
/* the threatened stars of the AI player word_1AA24C, then the ships for them */
void DefendStars_D9F85(void)
{
  type_ai_threat threats[72];
  int8_t threatIndex[72];
  uint32_t monsters[72][7];
  bool anyMonster = false;
  int numThreats = 0;
  int star;
  int player;
  int turn;
  int i;

  memset(threats, 0, sizeof(threats));
  memset(threatIndex, -1, sizeof(threatIndex));
  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    type_ai_threat *threat;

    if ( ((stars_19306C[star].hasColony >> word_1AA24C) & 1) == 0 )
      continue;
    for ( player = numPlayers_199998 - 1; player >= 0; --player )
    {
      const uint8_t *arrives = dword_1AA1E4[star][player];

      if ( player == word_1AA24C || !arrives[9] || !arrives[0] && !dword_1AA20C[star][player] )
        continue;
      for ( turn = 0; !arrives[turn]; ++turn )
        ;
      ServiceAudioTick_FE8BE(0, 0, 0, 0);
      if ( threatIndex[star] == -1 )
      {
        threats[numThreats].firstTurn = 0xFF;
        threats[numThreats].star = star;
        threatIndex[star] = numThreats++;
      }
      threat = &threats[threatIndex[star]];
      threat->attackers |= 1 << player;
      threat->players[player] = 1;
      if ( threat->firstTurn > turn )
        threat->firstTurn = turn;
      for ( ; turn < 10; ++turn )
        threat->strength[turn] += dword_1AA1F0[star][player][word_1AA24C][turn];
    }
    if ( threatIndex[star] != -1 )
    {
      threat = &threats[threatIndex[star]];
      for ( turn = threat->firstTurn; turn < 10; ++turn )
        if ( !threat->strength[turn] )
          threat->strength[turn] = 1;
    }
  }

  /* The original looks for the first arrival of the monsters too, but starts with 0: they always count from now on. */
  memset(monsters, 0, sizeof(monsters));
  for ( i = numShips_199994 - 1; i >= 0; --i )
  {
    const type_ship *ship = &ships_197F9C[i];
    uint32_t *strength;

    if ( ship->owner < 8 || !ship->design.speed || ship->status > 2 )
      continue;
    star = ship->star - 500 * ship->status;
    if ( ((stars_19306C[star].hasColony >> word_1AA24C) & 1) == 0 )
      continue;
    strength = &monsters[star][ship->owner - 8];
    *strength += (uint16_t)CalcShipFirepowerVsShields_5EF17(i, word_1AA24C);
    if ( !*strength )
      *strength = 1;
    anyMonster = true;
  }
  if ( anyMonster )
    for ( i = 6; i >= 0; --i )
      for ( star = numStars_19999A - 1; star >= 0; --star )
      {
        type_ai_threat *threat;

        if ( !monsters[star][i] )
          continue;
        if ( threatIndex[star] == -1 )
        {
          threats[numThreats].star = star;
          threatIndex[star] = numThreats++;
        }
        threat = &threats[threatIndex[star]];
        threat->attackers |= 1 << (i + 8);
        threat->firstTurn = 0;
        for ( turn = 0; turn < 10; ++turn )
          threat->strength[turn] += monsters[star][i];
      }
  if ( numThreats > 0 )
    SendDefenders_D9A7E(threats, numThreats, threatIndex, dword_1AA204[word_1AA24C].unknown6 <= 3);
}


//----- (000DA485) --------------------------------------------------------
/* The free warships go to the posts (isStagepoint): always one ship to the post that is the weakest for its need. */
void SpreadFleets_DA485(void)
{
  struct {
    int star;
    uint32_t strength;
  } posts[72];
  int8_t postOfStar[72];
  int16_t ships[500];
  int16_t fleet[2];
  uint8_t travel[16];
  bool nearOnly = (uint16_t)sub_234E5() && !dword_1AA248->traits[26];   /* only ways of one turn */
  uint32_t need = 0;
  int numPosts = 0;
  int count = 0;
  int star;
  int i;

  memset(postOfStar, -1, sizeof(postOfStar));
  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    if ( aiStarDanger_1AA240[star][9] || ((stars_19306C[star].isStagepoint >> word_1AA24C) & 1) == 0 )
      continue;
    postOfStar[star] = numPosts;
    posts[numPosts].star = star;
    posts[numPosts++].strength = 0;
    need += dword_1AA1E0[star][word_1AA24C];
  }
  dword_1AA1E0[(int8_t)dword_1AA248->unknown1420[18]][word_1AA24C] += need * ((int16_t)sub_D1006(word_1AA24C) + 1);

  for ( i = numShips_199994 - 1; i >= 0; --i )
  {
    type_ship *ship = &ships_197F9C[i];

    if ( ship->owner != word_1AA24C || (int8_t)ship->status > 2 || ship->design.type )
      continue;
    switch ( ship->mission )
    {
      case 1:
      case 2:
      case 4:
      case 5:
      case 6:
      case 7:
        continue;
    }
    if ( sub_FF6BE(ship) )
      ships[count++] = i;
    else
    {
      star = (int16_t)sub_1003F2((int)(intptr_t)ship, 0);
      if ( postOfStar[star] != -1 )
        posts[postOfStar[star]].strength += (int16_t)sub_D7D53(i, star);
    }
  }
  if ( !numPosts )
    return;

  fleet[1] = -1;
  if ( numPosts == 1 )
  {
    for ( i = count - 1; i >= 0; --i )
    {
      type_ship *ship = &ships_197F9C[ships[i]];
      int16_t next;
      int16_t turns;

      fleet[0] = ships[i];
      if ( ship->star >= 72 )
        sub_D7923(fleet, posts[0].star, (_WORD *)&next, &turns);
      else
        sub_D3576(word_1AA24C, ship->star, posts[0].star, (_WORD *)&next, GetBit_1276F0(ship->design.specials, 11));
      if ( next == -1 )
        continue;
      ship->mission = 3;
      CalcFleetTravel_FF799(fleet, next, travel);
      if ( travel[4] <= 1 || !nearOnly )
        SetShipsDestination_FFD08(fleet, next, travel);
    }
    return;
  }

  ShuffleWordArray_FE9F5((int)(intptr_t)ships, count);
  while ( count > 0 && numPosts > 0 )
  {
    uint32_t weakestNeed = 0;
    int weakest = -1;
    int chosen = -1;
    int chosenNext = -1;
    int chosenTurns = nearOnly ? 2 : 255;

    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    for ( i = numPosts - 1; i >= 0; --i )
    {
      need = dword_1AA1E0[posts[i].star][word_1AA24C];
      if ( weakest != -1 )
      {
        int order = sub_FEB70(posts[i].strength, need, posts[weakest].strength, weakestNeed);

        if ( order != -1 && (order || weakestNeed >= need) )
          continue;
      }
      weakest = i;
      weakestNeed = need;
    }
    star = posts[weakest].star;
    for ( i = count - 1; i >= 0; --i )
    {
      const type_ship *ship = &ships_197F9C[ships[i]];
      int16_t next = star;
      int16_t turns = 0;

      if ( ship->star != star )
      {
        if ( ship->star >= 72 )
        {
          fleet[0] = ships[i];
          sub_D7923(fleet, star, (_WORD *)&next, &turns);
        }
        else
          turns = sub_D3576(word_1AA24C, ship->star, star, (_WORD *)&next, GetBit_1276F0(ship->design.specials, 11));
        if ( turns >= chosenTurns )
          continue;
      }
      chosen = i;
      chosenNext = next;
      chosenTurns = turns;
    }
    if ( chosen == -1 )
    {
      /* DA98F: the original moves the index of a star here, not the last post: the weakest one stays in the list
         and the last post is left out */
      --numPosts;
      postOfStar[weakest] = postOfStar[numPosts];
      continue;
    }
    fleet[0] = ships[chosen];
    ships_197F9C[fleet[0]].mission = 3;
    CalcFleetTravel_FF799(fleet, chosenNext, travel);
    SetShipsDestination_FFD08(fleet, chosenNext, travel);
    posts[weakest].strength += (int16_t)sub_D7D53(fleet[0], star);
    ships[chosen] = ships[--count];
  }
}


//----- (000DA99C) --------------------------------------------------------
/* A fleet arrives at the star in the given turn (from 1, 0 = no fleet) and it is dangerous there then. For turn 0
   the original reads the byte before the star: the last turn of the previous one, garbage for the first star. */
static bool IsArrivalDangerous(int star, int turn)
{
  if ( !turn && !star )
    return false;   /* DOSBox has the same fix */
  return turn < 11 && aiStarDanger_1AA240[0][10 * star + turn - 1];
}

static void SetArrival(uint8_t *arrival, int turn)
{
  if ( !*arrival || turn < *arrival )
    *arrival = turn;
}

/* a transport at a star with a colony of the player that needs soldiers: they stay there */
static void UnloadTransport(int index)
{
  const type_ship *ship = &ships_197F9C[index];
  int16_t transport = index;
  int i;

  if ( ship->star >= 72 || !difficulty_199CB0 || ((stars_19306C[ship->star].hasColony >> word_1AA24C) & 1) == 0
    || (uint8_t)difficulty_199CB0 < 2 && dword_1AA248->objective != 1 )
    return;
  for ( i = 4; i >= 0; --i )
  {
    int planet = stars_19306C[ship->star].planetIndex[i];
    int colony = planet != -1 ? planets_1930D4[planet].colony : -1;

    if ( colony == -1 || colonies_192B18[colony].owner != word_1AA24C || colonies_192B18[colony].isOutpost )
      continue;
    if ( (dword_1AA1EC[colony].unknown4[1] || 2 * dword_1AA1EC[colony].unknown4[2] > colonies_192B18[colony].soldiers)
      && sub_ED6B7((char *)&colonies_192B18[colony], &transport, 1) == 1 )
      return;
  }
}

static void SendTransport(int16_t *fleet, int star)
{
  uint8_t travel[16];

  CalcFleetTravel_FF799(fleet, star, travel);
  SetShipsDestination_FFD08(fleet, star, travel);
}

/* from a dangerous star to the nearest own one that stays safe */
static void SaveTransport(int16_t *fleet, int from)
{
  int home = (int8_t)dword_1AA248->unknown1420[18];
  int best = -1;
  int bestTurns = 0x7FFF;
  uint8_t travel[16];
  int star;

  /* without a home star (-1) the original reads the records before the arrays; DOSBox has the same fix */
  if ( home != -1 && !aiStarDanger_1AA240[home][9] && ((stars_19306C[home].blockaded >> word_1AA24C) & 1) == 0 && from != home )
  {
    CalcFleetTravel_FF799(fleet, home, travel);
    if ( travel[5] )
    {
      SetShipsDestination_FFD08(fleet, home, travel);
      return;
    }
  }
  if ( !aiStarDanger_1AA240[from][1] )
    return;
  for ( star = numStars_19999A - 1; star >= 0; --star )
  {
    if ( aiStarDanger_1AA240[star][9] || ((stars_19306C[star].hasColony >> word_1AA24C) & 1) == 0 )
      continue;
    CalcFleetTravel_FF799(fleet, star, travel);
    if ( !travel[5] )
      continue;
    if ( dword_1AA1F8[star].unknown1[word_1AA24C][5] )
      travel[4] -= 24;   /* DAED9: a byte - a short way becomes the longest */
    if ( travel[4] < bestTurns )
    {
      bestTurns = travel[4];
      best = star;
    }
  }
  if ( best != -1 )
    SendTransport(fleet, best);
}

/* the transports go with the attack fleets: mission 1 and 6 */
void SendTransports_DA99C(void)
{
  uint8_t arrival1[72] = { 0 };   /* the first turn (from 1) a fleet of the mission is at the star */
  uint8_t arrival6[72] = { 0 };
  bool fleetHere[72] = { 0 };
  int16_t transports[500];
  int16_t fleet[2];
  int16_t next;
  int16_t turns;
  int count = 0;
  int star;
  int i;

  for ( i = numShips_199994 - 1; i >= 0; --i )
  {
    const type_ship *ship = &ships_197F9C[i];

    if ( ship->owner != word_1AA24C || (int8_t)ship->status > 2 )
      continue;
    if ( ship->design.type == 2 )
    {
      UnloadTransport(i);
      if ( ship->status != 5 )
        transports[count++] = i;
    }
    else if ( !ship->design.type && (ship->mission == 1 || ship->mission == 6) )
    {
      uint8_t *arrival = ship->mission == 1 ? arrival1 : arrival6;

      if ( ship->star < 72 )
      {
        arrival[ship->star] = 1;
        fleetHere[ship->star] = true;
      }
      else
        SetArrival(&arrival[(int16_t)sub_1003F2((int)(intptr_t)ship, 0)], ship->eta + 1);
    }
  }

  while ( count > 0 )
  {
    int from;
    int best = -1;
    int bestTurns = 0x7FFF;
    bool bestWaits = false;

    fleet[0] = transports[--count];
    fleet[1] = -1;
    from = ships_197F9C[fleet[0]].star;
    ServiceAudioTick_FE8BE(0, 0, 0, 0);
    if ( from >= 72 )
      continue;
    if ( fleetHere[from] )
    {
      sub_D7923(fleet, from, (_WORD *)&next, &turns);
      if ( next != -1 )
      {
        if ( arrival6[from] - 1 <= turns || arrival1[from] - 1 == turns )
          SendTransport(fleet, next);
        continue;
      }
    }
    for ( star = numStars_19999A - 1; star >= 0; --star )
    {
      int score;
      bool waits = false;

      if ( !arrival1[star] && !arrival6[star]
        || arrival1[from] >= 2 && IsArrivalDangerous(star, arrival1[star])
        || arrival6[from] >= 2 && IsArrivalDangerous(star, arrival6[star]) )
        continue;
      sub_D7923(fleet, star, (_WORD *)&next, &turns);
      if ( next == -1 )
        continue;
      score = turns;
      if ( turns < arrival6[star] - 1 || turns < arrival1[star] - 1 )
      {
        /* before the fleet: later */
        waits = true;
        score = arrival1[star] - 1;
      }
      else if ( turns > arrival1[star] - 1 && !arrival6[star] || turns >= 10 || aiStarDanger_1AA240[star][turns] )
        continue;
      if ( score < bestTurns )
      {
        bestTurns = score;
        bestWaits = waits;
        best = next;
      }
    }
    if ( best == -1 )
      SaveTransport(fleet, from);
    else if ( !bestWaits )
      SendTransport(fleet, best);
  }
}


//----- (000DAFD4) --------------------------------------------------------
/* free warships explore the stars the player has not visited yet */
void SendScouts_DAFD4(void)
{
  bool taken[72] = { 0 };   /* a ship is or flies there */
  int16_t ships[500];
  uint32_t arriving[10];    /* firepower of the others at the star per turn */
  uint32_t within[10];
  uint8_t travel[16];
  int16_t fleet[2];
  int count = 0;
  int star;
  int i;

  for ( i = numShips_199994 - 1; i >= 0; --i )
  {
    const type_ship *ship = &ships_197F9C[i];

    if ( ship->owner != word_1AA24C || ship->status > 2 )
      continue;
    if ( !ship->status && (!ship->mission || ship->mission == 3) && !ship->design.type )
      ships[count++] = i;
    taken[ship->star - 500 * ship->status] = true;
  }
  for ( star = numStars_19999A - 1; star >= 0 && count > 0; --star )
  {
    int best = -1;
    int bestTurns = 255;

    if ( ((dword_1AA200[star] >> word_1AA24C) & 1) == 0 || ((stars_19306C[star].visited >> word_1AA24C) & 1) != 0
      || taken[star] || !difficulty_199CB0 && stars_19306C[star].hasColony )
      continue;
    sub_D7C04(star, arriving, within);
    for ( i = count - 1; i >= 0; --i )
    {
      const type_ship *ship = &ships_197F9C[ships[i]];
      int turns = dword_1AA1E8[ship->star][star][word_1AA24C];

      if ( !(uint8_t)GetBit_1276F0(ship->design.specials, 11) && ((dword_1AA214[star] >> word_1AA24C) & 1) == 0 )
        continue;
      if ( turns < bestTurns && turns < 10 && !within[turns] )
      {
        bestTurns = turns;
        best = i;
      }
    }
    if ( best == -1 )
      continue;
    fleet[0] = ships[best];
    fleet[1] = -1;
    ships[best] = ships[--count];
    CalcFleetTravel_FF799(fleet, star, travel);
    ships_197F9C[fleet[0]].mission = 7;
    SetShipsDestination_FFD08(fleet, star, travel);
  }
}


//----- (000DB257) --------------------------------------------------------
/* the planned war (unknown1991 = planet, unknown1993[1] = its owner): the home fleet goes to the planet */
void StartPlannedWar_DB257(void)
{
  int enemy;
  int star;
  int colony;

  if ( dword_1AA248->unknown1991 != -1 && (uint16_t)sub_D1006(word_1AA24C) )
    dword_1AA248->unknown1991 = -1;
  if ( dword_1AA248->unknown1991 == -1 )
    return;
  enemy = dword_1AA248->unknown1993[1];
  star = planets_1930D4[dword_1AA248->unknown1991].star;
  colony = planets_1930D4[dword_1AA248->unknown1991].colony;
  if ( colony != -1 && colonies_192B18[colony].owner == enemy )
  {
    int home = (int8_t)dword_1AA248->unknown1420[18];

    if ( dword_1AA1C8[word_1AA24C][home] != -1 )
    {
      int16_t ships[502];
      uint8_t travel[16];
      int numShips = ListFleet_D93F8(word_1AA24C, home, ships);

      CalcFleetTravel_FF799(ships, star, travel);
      if ( travel[5] )
      {
        while ( numShips > 0 )
          ships_197F9C[ships[--numShips]].mission = 6;
        SetShipsDestination_FFD08(ships, star, travel);
        dword_1AA1C8[word_1AA24C][home] = -1;
      }
    }
  }
  if ( dword_1AA1F0[star][word_1AA24C][enemy][1] )
    DeclareWar_51078(word_1AA24C, enemy);
}


//----- (000DB3E5) --------------------------------------------------------
/* the colonies of the players marked in unknown2062 are closed for the fleets */
void CloseStars_DB3E5(int playerId)
{
  int player;
  int star;

  for ( player = numPlayers_199998 - 1; player >= 0; --player )
  {
    if ( !players_197F98[playerId].unknown2062[player] )
      continue;
    for ( star = numStars_19999A - 1; star >= 0; --star )
      if ( !aiStarDanger_1AA240[star][0] && ((stars_19306C[star].hasColony >> player) & 1) != 0 )
        memset(aiStarDanger_1AA240[star], 1, 10);
  }
}


//----- (000DB47E) --------------------------------------------------------
/* the fleets of an AI player */
void sub_DB47E(int playerId)
{
  type_ai_ship_value targets[360];   /* for the colony ships */
  uint8_t danger[72][10] = { 0 };
  uint8_t monsters[72] = { 0 };
  int i;

  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  word_1AA24C = playerId;
  dword_1AA248 = &players_197F98[playerId];
  ListColonyTargets_D76B8(targets, &word_1AA24E);
  qsort(targets, word_1AA24E, sizeof(*targets), CompareTargets_D7662);
  aiStarDanger_1AA240 = danger;
  CloseStars_DB3E5(playerId);
  aiStarMonster_1AA23C = monsters;
  for ( i = numShips_199994 - 1; i >= 0; --i )
    if ( ships_197F9C[i].owner >= 8 && !ships_197F9C[i].status )
      monsters[ships_197F9C[i].star] = ships_197F9C[i].owner;
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  RemoveTakenTargets_D7764(targets, &word_1AA24E);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  StartPlannedWar_DB257();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendFleets_D97EE(6, 2);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  DefendStars_D9F85();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendFleets_D97EE(1, 2);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendColonyShips_D896F(targets, &word_1AA24E);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendFleets_D97EE(2, 2);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendFleets_D97EE(6, 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendFleets_D97EE(1, 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendFleets_D97EE(2, 0);
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SendTransports_DA99C();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  SpreadFleets_DA485();
  ServiceAudioTick_FE8BE(0, 0, 0, 0);
  if ( dword_1AA204[playerId].unknown24 == (uint16_t)dword_1AA204[playerId].unknown10 || !difficulty_199CB0 )
    SendScouts_DAFD4();
  aiStarDanger_1AA240 = 0;
  aiStarMonster_1AA23C = 0;
}


//----- (000DB659) --------------------------------------------------------
/* wave 183: qsort comparator rewritten from asm DB659-DB6CD (12-byte records) */
int sub_DB659(const void *pa, const void *pb)
{
  const uint8_t *a = (const uint8_t *)pa, *b = (const uint8_t *)pb;
  int r = (a[2] - a[3]) - (b[2] - b[3]);
  if ( r )
    return r;
  r = a[1] / 8 - b[1] / 8;
  if ( r )
    return r;
  r = *(const int32_t *)(b + 8) - *(const int32_t *)(a + 8);
  if ( r )
    return r;
  r = *(const int32_t *)(b + 4) - *(const int32_t *)(a + 4);
  if ( r )
    return r;
  return a[1] - b[1];
}


//----- (000DB6D2) --------------------------------------------------------
int sub_DB6D2(int a1, int a2)
{
  int v2; // esi
  int v3; // edi
  int v4; // ebx
  int v5; // eax
  int v6; // edx
  unsigned int v7; // eax
  int v8; // esi
  int v9; // edx
  int v10; // ebx
  type_player *v11; // edi
  int v12; // edx
  unsigned int v13; // ecx
  unsigned int v14; // ecx
  int16_t v15; // ax
  char v16; // al
  int i; // edx
  int v18; // ebx
  int v19; // ecx
  int v20; // edx
  _BYTE v22[896]; // [esp+4h] [ebp-390h] BYREF
  int v23; // [esp+384h] [ebp-10h]
  int v24; // [esp+388h] [ebp-Ch]
  int v25; // [esp+38Ch] [ebp-8h]
  int v26; // [esp+390h] [ebp-4h]

  v24 = ships_197F9C[a1].star;
  memset(v22, 0, 864);
  v2 = numPlayers_199998;
  v3 = 3753 * numPlayers_199998;
  v25 = -1;
  v4 = 4 * numPlayers_199998;
  while ( v4 > 0 )
  {
    v3 -= 3753;
    v5 = v3 + (uint8_t*)players_197F98;
    v4 -= 4;
    --v2;
    if ( !*(_BYTE *)(v3 + (uint8_t*)players_197F98 + 36) )
    {
      v6 = *(int16_t *)(v5 + 1514);
      v7 = ISqrt_134C92(*(_DWORD *)(v5 + 50));
      v23 = v6 + ISqrt_134C92(v7);
      *(_DWORD *)&v22[v4 + 864] = (*(int16_t *)((uint8_t*)players_197F98 + v3 + 1512) / 4)
                                + v23
                                + 4 * *(int16_t *)((uint8_t*)players_197F98 + v3 + 1548);
    }
  }
  v26 = numColonies_199996;
  v8 = numColonies_199996;
  while ( 361 * v8 > 0 )
  {
    --v8;
    v9 = colonies_192B18[v8].owner;
    --v26;
    if ( v9 != -1 )
    {
      v10 = planets_1930D4[colonies_192B18[v8].planet].star;
      if ( v10 != v24 && !*(_BYTE *)(v10 + a2) )
      {
        v11 = &players_197F98[v9];
        v12 = 4 * v9;
        if ( v11->traits[26] )
        {
          v13 = *(_DWORD *)&v22[12 * v10 + 4];
          v22[12 * v10 + 2] = 1;
          if ( v13 < *(_DWORD *)&v22[v12 + 864] )
            *(_DWORD *)&v22[12 * v10 + 4] = *(_DWORD *)&v22[v12 + 864];
        }
        else
        {
          v14 = *(_DWORD *)&v22[12 * v10 + 8];
          v22[12 * v10 + 3] = 1;
          if ( v14 < *(_DWORD *)&v22[v12 + 864] )
            *(_DWORD *)&v22[12 * v10 + 8] = *(_DWORD *)&v22[v12 + 864];
        }
        v15 = v24;
        v22[12 * v10] = v10;
        v16 = CalcStarDistance_EBEB7(v15, v10);   /* wave 182: result was dropped */
        v22[12 * v10 + 1] = v16;
      }
    }
  }
  qsort(v22, numStars_19999A, 12, sub_DB659);   /* vlna 84: komparator z asm */
  for ( i = 0; i < numStars_19999A; ++i )
    ;
  v18 = 0;
  v19 = 0;
  v20 = 0;
  while ( v19 < numStars_19999A && v18 < 7 )
  {
    if ( v22[v20 + 1] && v22[v20 + 1] < (g_orion150 ? 20u : 15u) && Random_1247A0(++v18) == 1 )   /* 1.50 DB8AF: 14h */
      v25 = (uint8_t)v22[v20];
    v20 += 12;
    ++v19;
  }
  return v25;   /* wave 184: DB8D0 mov eax, [var_8] */
}


//----- (000DB8D8) --------------------------------------------------------
// bad sp value at call has been detected, the output may be wrong!
void sub_DB8D8()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int v3; // ecx
  int v4; // edx
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // edx
  char v9; // al
  int v10; // eax
  char v11; // al
  int16_t v12; // cx
  int16_t v13; // [esp-2h] [ebp-C0h] BYREF
  _BYTE v14[100]; // [esp+0h] [ebp-BEh] BYREF
  _BYTE v15[144]; // [esp+64h] [ebp-5Ah] BYREF   /* wave 183: grown to the stack slot (was [72]) */
  /* wave 182: v16..v17 are one 72-byte record in the frame (ebp-12h) */
  _BYTE blkDB8D8_v16[72];
#define v16 ((_BYTE *)(blkDB8D8_v16 + 0))
#define v17 (*(int16_t *)(blkDB8D8_v16 + 18))
  int v18 = 0; // [esp+F4h] [ebp+36h]
  int v19 = 0; // [esp+F8h] [ebp+3Ah]   /* stack garbage in the original, zeroed (dosbox hook kOrigFixZero) */
  int v20 = 0; // [esp+FCh] [ebp+3Eh]
  int v21 = 0; // [esp+100h] [ebp+42h]
  int16_t v22 = 0; // [esp+104h] [ebp+46h]
  int v23 = 0; // [esp+108h] [ebp+4Ah]
  int v24 = 0; // [esp+10Ch] [ebp+4Eh]   /* stack garbage in the original, zeroed (dosbox hook kOrigFixZero) */
  int v25 = 0; // [esp+110h] [ebp+52h]
  int v26 = 0; // [esp+114h] [ebp+56h]
  int16_t v27 = 0; // [esp+118h] [ebp+5Ah]
  _BYTE v28[16]; // [esp+11Ch] [ebp+5Eh] BYREF
  int16_t v29[2]; // [esp+12Ch] [ebp+6Eh] BYREF
  int v30; // [esp+130h] [ebp+72h]
  int v31; // [esp+134h] [ebp+76h]
  int v32; // [esp+138h] [ebp+7Ah]
  _BOOL1 v33; // [esp+13Ch] [ebp+7Eh]

  memset(v15, 0, sizeof(v15));
  memset(v16, 0, 72);
  v32 = numShips_199994;
  v30 = -1;
  v31 = numShips_199994;
  while ( v32 > 0 )
  {
    --v31;
    v0 = (uint8_t*)&ships_197F9C[v31];
    --v32;
    if ( ships_197F9C[v31].owner >= 8 && *(_BYTE *)(v0 + 20) )
    {
      if ( *(_BYTE *)(v0 + 100) == 1 )
      {
        *((_BYTE *)&v17 + *(int16_t *)(v0 + 101) - 518) = 1;
      }
      else if ( !*(_BYTE *)(v0 + 100) )
      {
        v33 = 0;
        if ( *(_BYTE *)(v0 + 99) == 13 )
        {
          v33 = v15[*(int16_t *)(v0 + 101)] != 0;
          v1 = (uint8_t*)&ships_197F9C[v31];
          v15[ships_197F9C[v31].star] = 1;
          v16[*(int16_t *)(v1 + 101)] = 1;
          if ( ++*(_WORD *)(v1 + 97) == 30 )
          {
            v2 = sub_DB6D2(v32, (int)v16);   /* DB9C6 mov edx, eax */
            ships_197F9C[v31].design.buildDate = 0;
            if ( v2 != -1 && v30 == -1 )
            {
              v3 = numShips_199994;
              v30 = 0;
              v4 = 129 * numShips_199994;
              while ( v4 > 0 )
              {
                v4 -= 129;
                v5 = v4 + (uint8_t*)ships_197F9C;
                --v3;
                if ( *(_BYTE *)(v4 + (uint8_t*)ships_197F9C + 99) == 13 && *(_BYTE *)(v5 + 20) && *(char *)(v5 + 100) < 5 )
                  ++v30;
              }
            }
            if ( v30 < 4 )
            {
              sub_57D14((int)v14, 1);
              v6 = ships_197F9C[v31].star;
              v7 = sub_100010(13, v14, stars_19306C[v6].x, stars_19306C[v6].y);
              if ( v7 != -1 )
              {
                v8 = v7;
                v9 = *(_BYTE *)((uint8_t*)&ships_197F9C[v31] + 101);
                LOBYTE(v23) = 18;
                BYTE2(v23) = v9;
                AddTurnMessageAllPlayers_EF6BE(v23, v24, v25, v26, v27);
                ships_197F9C[v8].design.buildDate = 0;
              }
              ++v30;
            }
          }
        }
        else
        {
          v33 = 1;
        }
        if ( v33 )
        {
          v10 = sub_DB6D2(v32, (int)v16);   /* DBAB9 mov ecx, eax */
          if ( v10 == -1 )
          {
            v11 = *(_BYTE *)((uint8_t*)&ships_197F9C[v31] + 101);
            LOBYTE(v18) = 19;
            BYTE2(v18) = v11;
            AddTurnMessageAllPlayers_EF6BE(v18, v19, v20, v21, v22);
            DestroyShip_A163A(v32, (int)&v13);
          }
          else
          {
            v12 = v10;
            v29[0] = v32;
            v29[1] = -1;
            CalcFleetTravel_FF799(v29, v10, v28);
            SetShipsDestination_FFD08(v29, v12, v28);
          }
        }
      }
    }
  }
  return;   /* vlna 79: JUMPOUT byl NO-OP, cil 0xDA478 je epilog funkce */
#undef v16
#undef v17
}
// DBAE9: bad sp value at call


//----- (000DBB29) --------------------------------------------------------
void sub_DBB29(int16_t *a1)
{
  int v1; // edx
  int v2; // ebx
  int v3; // eax
  int i; // eax

  v1 = numPlayers_199998;
  v2 = 3753 * numPlayers_199998;
  while ( v1 > 0 )
  {
    v2 -= 3753;
    v3 = v2 + (uint8_t*)players_197F98;
    --v1;
    if ( *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 40) != 100 )
    {
      if ( *(_BYTE *)(v3 + 1440) )
      {
        ServiceAudioTick_FE8BE(v3, v1, v2, a1);
        if ( *(_BYTE *)(v2 + (uint8_t*)players_197F98 + 2236) || !IsEvent9Active_233FA() )
          sub_DB47E(v1);
      }
    }
    for ( i = numPlayers_199998; i > 0; --i )
      ;
  }
  sub_DB8D8();
}


//----- (000DBB9F) --------------------------------------------------------
/* the best planet of the enemy for the player's fleet at the star; planet = -1: none with more than minScore % */
static void FindTarget_DBB9F(int playerId, int enemy, int minScore, int star, type_ai_target *target)
{
  uint8_t danger[72][10];   /* only written there */

  memset(target, 0, sizeof(*target));
  target->owner = enemy;
  target->minScore = minScore;
  target->planet = -1;
  if ( dword_1AA1C8[playerId][star] == -1 || (uint8_t)difficulty_199CB0 <= 1 )
    return;
  aiStarDanger_1AA240 = danger;
  dword_1AA248 = &players_197F98[playerId];
  word_1AA24C = playerId;
  SendFleetToTarget_D94B3(star, target, 1, 2);
  aiStarDanger_1AA240 = 0;
}


//----- (000DBC5C) --------------------------------------------------------
/* the same for the fleet at the home star */
void FindHomeFleetTarget_DBC5C(int playerId, int enemy, int minScore, type_ai_target *target)
{
  memset(target, 0, sizeof(*target));
  target->planet = -1;
  if ( dword_1AA1C8 && (players_197F98[playerId].traits[29] || !IsEvent9Active_233FA()) )
    FindTarget_DBB9F(playerId, enemy, minScore, (int8_t)players_197F98[playerId].unknown1420[18], target);
}


//----- (000DBCC8) --------------------------------------------------------
/* the first star (from the end) where the player's fleet is a match for the enemy and has a target; else planet = -1 */
void FindThreatenedStar_DBCC8(int playerId, int enemy, int *star, type_ai_target *target)
{
  int i;

  target->planet = -1;
  if ( !players_197F98[playerId].traits[29] && IsEvent9Active_233FA() )
    return;
  for ( i = numStars_19999A - 1; i >= 0; --i )
  {
    if ( dword_1AA204[playerId].unknown26[enemy] >> 2 > dword_1AA208[i][playerId][enemy][0] / 10 )
      continue;
    FindTarget_DBB9F(playerId, enemy, 150, i, target);
    if ( target->planet != -1 )
    {
      *star = i;
      return;
    }
  }
}


//----- (000DBDB8) --------------------------------------------------------
int sub_DBDB8(int a1, int a2)
{
  int v3; // esi
  type_ship *v4; // eax
  int v5; // edx
  uint8_t v6; // bl
  int v7; // edx
  int i; // edx
  int v9; // eax
  _BYTE v10[72]; // [esp+0h] [ebp-4Ch] BYREF
  int v11; // [esp+48h] [ebp-4h]
  _DWORD savedregs[5]; // [esp+4Ch] [ebp+0h] BYREF

  v11 = a2;
  memset(v10, 0, sizeof(v10));
  v3 = 0;
  v4 = &ships_197F9C[numShips_199994];
  while ( v4 > ships_197F9C )
  {
    v5 = *(char *)(((unsigned int)(intptr_t)v4) - 30);
    --v4;
    if ( v5 == a1 && !v4->design.type )
    {
      v6 = v4->status;
      v7 = -1;
      if ( v6 )
      {
        if ( v6 <= 1u )
        {
          v7 = v4->star - 500;
        }
        else if ( v6 == 2 )
        {
          v7 = v4->star - 1000;
        }
      }
      else
      {
        v7 = v4->star;
      }
      if ( v7 != -1 && (((int)stars_19306C[v7].hasColony >> v11) & 1) != 0 )
        v10[v7] = 1;
    }
  }
  for ( i = numStars_19999A; i > 0; --i )
  {
    v9 = v10[i - 1]   /* wave 181: [ebp-4Dh + i] */;
    v3 += v9;
  }
  return v3;   /* wave 184: DBE7D mov eax, esi */
}


//----- (000DBE84) --------------------------------------------------------
void sub_DBE84( int a1)
{
  int16_t player;
  int16_t s;
  int16_t t;
  int p;
  int16_t best;
  uint32_t bestValue;
  int range;
  int stagepoints;
  char done;
  _BYTE taken[72];

  player = a1;   /* wave 181: the original reads only the low word (movsx) */
  if ( players_197F98[player].eliminated )
    return;
  /* pick the stagepoints: best stars first, dropping their neighbours */
  memset(taken, 0, sizeof(taken));
  players_197F98[player].unknown1420[18] = -1;
  for ( s = numStars_19999A - 1; s >= 0; --s )
    stars_19306C[s].isStagepoint &= ~(1 << player);
  stagepoints = 0;
  done = 0;
  do
  {
    best = -1;
    bestValue = 0;
    for ( s = numStars_19999A - 1; s >= 0; --s )
    {
      if ( !taken[s] && bestValue < dword_1AA1E0[s][player] )
      {
        best = s;
        bestValue = dword_1AA1E0[s][player];
      }
    }
    if ( best == -1 )
    {
      done = 1;
      continue;
    }
    stars_19306C[best].isStagepoint |= 1 << player;
    if ( !stagepoints )
      players_197F98[player].unknown1420[18] = best;
    ++stagepoints;
    taken[best] = 1;
    for ( t = numStars_19999A - 1; t >= 0; --t )
    {
      if ( t != best && dword_1AA1E0[t][player] && ((stars_19306C[t].isStagepoint >> player) & 1) == 0
        && dword_1AA1E8[best][t][player] <= 1u )
      {
        dword_1AA1E0[t][player] = 0;
        taken[t] = 1;
      }
    }
  }
  while ( !done );
  if ( stagepoints )
    return;
  /* none: an own colony star near another player's star, widening the range */
  best = -1;
  bestValue = 0;
  range = players_197F98[player].unknown1420[20];
  do
  {
    for ( s = numStars_19999A - 1; s >= 0; --s )
    {
      if ( ((stars_19306C[s].hasColony >> player) & 1) == 0 || (~(1 << player) & dword_1AA214[s]) == 0 )
        continue;
      for ( p = numPlayers_199998 - 1; p >= 0; --p )
      {
        if ( p != player && ((dword_1AA214[s] >> p) & 1) != 0
          && IsStarWithinRange_FF5F8(&stars_19306C[s], p, range) && bestValue < dword_1AA210[s][player] )
        {
          best = s;
          bestValue = dword_1AA210[s][player];
          break;
        }
      }
    }
    if ( best != -1 )
      break;
    range += 3;
  }
  while ( range < 50 );
  if ( best == -1 )
  {
    /* an own colony star within the colony range of a foreign colony */
    for ( s = numStars_19999A - 1; s >= 0; --s )
    {
      if ( ((stars_19306C[s].hasColony >> player) & 1) == 0 )
        continue;
      for ( t = numStars_19999A - 1; t >= 0; --t )
      {
        if ( (~(1 << player) & stars_19306C[t].hasColony) != 0
          && CalcStarDistance_EBEB7(s, t) <= players_197F98[player].unknown804 && bestValue < dword_1AA210[s][player] )
        {
          best = s;
          bestValue = dword_1AA210[s][player];
        }
      }
    }
    if ( best == -1 )
    {
      /* any own colony star */
      for ( s = numStars_19999A - 1; s >= 0; --s )
      {
        if ( ((stars_19306C[s].hasColony >> player) & 1) != 0 && bestValue <= dword_1AA210[s][player] )
        {
          best = s;
          bestValue = dword_1AA210[s][player];
        }
      }
    }
  }
  players_197F98[player].unknown1420[18] = best;
  stars_19306C[best].isStagepoint |= 1 << player;   /* best == -1 writes before the table, as the original */
}


//----- (000DC288) --------------------------------------------------------
char sub_DC288(type_player *a1)
{
  int v2; // eax
  char v3; // dl

  v2 = a1->researchTopic;
  v3 = 0;
  if ( ((uint8_t *)a1)[v2 + 196] == 3 || a1->unknown803 )
    v3 = 1;
  a1->unknown803 = 0;
  if ( v3 )
  {
    LOBYTE(v2) = sub_FD335((int)(a1 - players_197F98));
    a1->researchItem = v2;
    if ( g_orion150 )   /* 1.50 0DC2CC: sub_1E293A */
      a1->researchBreakthrough = 0;
    LOBYTE(v2) = techs_17E079[(uint8_t)v2].field;
    a1->researchTopic = v2;
    if ( (uint8_t)v2 >= 0x4Bu && !g_orion150 )   /* 1.50 DC2E6: jmp */
      a1->unknown1420[17] = 1;
  }
  return v2;
}


//----- (000DC2F3) --------------------------------------------------------
int sub_DC2F3(int a1)
{
  int v2; // edx

  v2 = 5;
  for ( ; v2 > 0 && *(_BYTE *)(a1 + shieldTypes_17F6A1[v2].tech + 279) != 3; --v2 )
    ;
  return v2;
}


//----- (000DC323) --------------------------------------------------------
int sub_DC323(int a1)
{
  int v2; // edx

  v2 = 6;
  for ( ; v2 > 0 && *(_BYTE *)(a1 + armorTypes_17F638[v2].tech + 279) != 3; --v2 )
    ;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}


//----- (000DC34F) --------------------------------------------------------
int sub_DC34F(int a1)
{
  int v2; // edx

  v2 = 5;
  for ( ; v2 > 0 && *(_BYTE *)(a1 + computerTypes_17FDEC[v2].tech + 279) != 3; --v2 )
    ;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}


//----- (000DC37B) --------------------------------------------------------
int sub_DC37B(int a1)
{
  int v2; // edx

  v2 = 5;
  for ( ; v2 > 0 && *(_BYTE *)(a1 + fuelTypes_17FFE2[v2].tech + 279) != 3; --v2 )
    ;
  return v2;   /* wave 181: tail loc_DC31D `mov     eax, edx` */
}


//----- (000DC3AA) --------------------------------------------------------
int sub_DC3AA(_BYTE *a1)
{
  if ( a1[408] == 3 )
    return 3;
  if ( a1[409] == 3 )
    return 2;
  return a1[413] == 3;
}


