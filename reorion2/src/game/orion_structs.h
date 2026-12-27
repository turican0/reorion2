// orion_structs.h - game records (savegame layout, packed, no pointers).
// Field order from the openorion2 savegame loader; sizes match ORION150.EXE.
// The records hold no pointers, so the same layout is used at runtime and in files.
#pragma once
#include <stdint.h>

// Pool allocator: 12 byte header before each block. Pool pointers point at the data,
// the header is ptr[-1].header (PoolAlloc_110B89, AllocateNextBlock_110D3C, ...).
#pragma pack(push, 1)
typedef struct PoolMemHeader
{
    uint32_t reservedSize;  // +0  bytes of the block in use (sub-allocations, AllocateNextBlock_110D3C)
    uint32_t requestedSize; // +4  requested size (PoolAlloc_110B89)
    uint32_t flags;         // +8  written 0 on allocation (110B89), not read
} PoolMemHeader;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct PoolMemType
{
    PoolMemHeader header;   // +0
    uint8_t data[];         // +12 block data
} PoolMemType;
#pragma pack(pop)

#pragma pack(push, 1)

typedef struct {
    int16_t type;            // weapon id
    uint8_t maxCount;
    uint8_t workingCount;
    uint8_t arc;
    uint16_t mods;
    uint8_t ammo;
} type_ship_weapon;          // 8 B

typedef struct {
    char name[16];
    uint8_t size;            // +16
    uint8_t type;            // +17
    uint8_t shield;          // +18
    uint8_t drive;           // +19
    uint8_t speed;           // +20
    uint8_t computer;        // +21
    uint8_t armor;           // +22
    uint8_t specials[5];     // +23 bitset
    type_ship_weapon weapons[8];  // +28
    uint8_t picture;         // +92
    uint8_t builder;         // +93
    uint16_t cost;           // +94
    uint8_t baseCombatSpeed; // +96
    uint16_t buildDate;      // +97
} type_ship_design;          // 99 B

typedef struct {
    int8_t  owner;                   // +0
    int8_t unknown1;                 // +1
    int16_t planet;                  // +2
    int16_t unknown2;                // +4
    int8_t  isOutpost;               // +6
    int8_t morale;                   // +7
    int16_t  pollution;              // +8
    uint8_t population;              // +10
    uint8_t colonyType;              // +11
    uint32_t colonists[42];          // +12 race:4 loyalty:3 job:2 flags
    uint16_t racePopulation[10];     // +180
    uint16_t popGrowth[10];           // +200
    uint8_t age;                     // +220
    uint8_t foodPerFarmer;           // +221
    uint8_t industryPerWorker;       // +222
    uint8_t researchPerScientist;    // +223
    uint8_t maxFarms;                 // +224
    uint8_t maxPopulation;           // +225
    uint8_t climate;                 // +226
    uint16_t groundStrength;         // +227
    uint16_t spaceStrength;          // +229
    uint16_t totalFood;              // +231
    uint16_t netIndustry;            // +233
    uint16_t totalResearch;          // +235
    uint16_t totalRevenue;           // +237
    uint8_t foodConsumption;         // +239
    uint8_t industryConsumption;     // +240
    uint8_t researchConsumption;     // +241
    int8_t  upkeep;                  // +242
    int16_t foodImported;            // +243
    uint16_t industryConsumed;       // +245
    int16_t researchImported;        // +247
    int16_t budgetDeficit;           // +249
    uint8_t recycledIndustry;        // +251
    uint8_t foodConsCitizens;        // +252
    uint8_t foodConsAliens;          // +253
    uint8_t foodConsPrisoners;       // +254
    uint8_t foodConsNatives;         // +255
    uint8_t indConsCitizens;         // +256
    uint8_t indConsAndroids;         // +257
    uint8_t indConsAliens;           // +258
    uint8_t indConsPrisoners;        // +259
    uint8_t foodConsRaces[8];        // +260
    uint8_t indConsRaces[8];         // +268
    uint8_t replicatedFood;          // +276
    int16_t buildQueue[7];           // +277
    int16_t finishedProduction;      // +291
    uint16_t buildProgress;          // +293
    uint16_t taxRevenue;             // +295
    uint8_t autobuild;               // +297
    uint16_t unknown3;               // +298
    uint16_t boughtProgress;         // +300
    uint8_t assimilationProgress;    // +302
    uint8_t prisonerPolicy;          // +303
    int16_t  soldiers;               // +304
    int16_t  tanks;                  // +306
    uint8_t tankProgress;            // +308
    uint8_t soldierProgress;         // +309
    uint8_t buildings[49];           // +310
    uint16_t status;                 // +359
} type_colony;                       // 361 B

/* the parts of the food (in halves), industry or research of a colony */
typedef struct {
    int32_t planet;                  // +0
    int16_t races[10];               // +4   8 = androids, 9 = natives
    int16_t techs[212];              // +24
    int16_t buildings[49];           // +448
    int32_t climate;                 // +546 aquatic races
    int32_t special;                 // +550 artifacts on the planet
    int32_t ownTech;                 // +554 technology 84
    int32_t units;                   // +558 the output of the colonists, from here in twentieths
    int32_t gravity;                 // +562
    int32_t prisoners;               // +566
    int32_t pollution;               // +570
    int32_t morale;                  // +574
    int32_t government;              // +578
    int32_t blockade;                // +582
    int32_t leader;                  // +586
    int32_t difficulty;              // +590
    int32_t total;                   // +594
} type_production;                   // 598 B

typedef struct {
    int16_t colony;          // +0
    uint8_t star;            // +2
    uint8_t orbit;           // +3
    uint8_t type;            // +4 1 asteroids, 2 gas giant, 3 habitable
    uint8_t size;            // +5
    uint8_t gravity;         // +6
    uint8_t unknown1;        // +7
    uint8_t climate;         // +8
    uint8_t bg;              // +9
    uint8_t minerals;        // +10
    uint8_t foodbase;        // +11
    uint8_t terraforms;      // +12
    uint8_t unknown2;        // +13
    uint8_t maxPop;          // +14
    uint8_t special;         // +15
    uint8_t flags;           // +16
} type_planet;               // 17 B

/* what a planet gives to a player's colonists before there is a colony (GetPlanetYield_E5430) */
typedef struct {
    int16_t growth;
    int16_t maintenancePenalty;      // %
    int16_t unknown4;
    int16_t workerPenalty;           // %, from the gravity
    int16_t food;                    // 1.50: in halves
    int16_t industry;
    int16_t research;
} type_planet_yield;

typedef struct {
    char name[15];           // +0
    char title[20];          // +15
    uint8_t type;            // +35 0 captain, 1 administrator
    uint16_t experience;     // +36
    uint32_t commonSkills;   // +38
    uint32_t specialSkills;  // +42
    uint8_t techs[3];        // +46
    uint8_t picture;         // +49
    int16_t  skillValue;     // +50
    uint8_t level;           // +52
    int16_t location;        // +53
    int8_t  eta;             // +55
    uint8_t displayLevelUp;  // +56
    int8_t status;            // +57
    int8_t playerIndex;      // +58
} type_leader;               // 59 B

typedef struct {
    int8_t player;           // +0
    int8_t status;           // +1
    int8_t unknown2;         // +2
    int16_t target;          // +3
    int16_t unknown5;        // +5
    int16_t unknown7;        // +7
} type_random_event;         // 9 B (36 at 0x19ABA4, saved)

typedef struct {
    int16_t ship;            // +0  index in ships_197F9C
    int16_t next;            // +2  next entry, -1 = end
    int8_t selected;         // +4
} type_ship_list_entry;      // 5 B (500 at 0x1975D4)

typedef struct {
    int8_t unknown0;         // +0
    int16_t unknown1;        // +1
    int16_t unknown3;        // +3
    int16_t unknown5;        // +5
    int16_t firstShip;       // +7  index in shipListEntries_1975D4
} type_fleet_marker;         // 9 B (500 at 0x197FBC)

typedef struct {
    int32_t name;            // +0  32-bit address, set by LoadTechNames_5DF0A
    int16_t number;          // +4
    int16_t field;           // +6  index in techFields_17D904, -1 = none
    uint8_t unknown8;        // +8
    uint8_t unknown9;        // +9
    uint8_t unknown10;       // +10
    uint8_t available;       // +11
    uint8_t unknown12;       // +12
} type_tech;                 // 13 B (212 at 0x17E079)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[4];     // +4
    int16_t next;            // +8  next field of the branch
    int16_t techs[4];        // +10
    int32_t cost;            // +18
    uint8_t unknown22;       // +22
} type_tech_field;           // 23 B (83 at 0x17D904)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[2];     // +4
    int16_t tech;            // +6  index in techs_17E079
    int16_t space[6];     // +8  by ship size
    int16_t cost[6];    // +20 by ship size
    int16_t excludes[6];     // +32 devices that cannot be combined with it
    int8_t bonusType;        // +44
    int16_t bonus;           // +45
} type_special_device;       // 47 B (40 at 0x17EEE0)

typedef struct {
    int16_t item;            // +0  index in weaponTypes_17F803 or specialDevices_17EEE0
    int16_t isWeapon;        // +2
} type_design_pick;          // 4 B (lists of the ship designer at 0x181128)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[2];     // +4
    int16_t tech;            // +6
    uint8_t unknown8;        // +8
    int8_t unknown9;         // +9
    int16_t strength;        // +10 percent of the hull
    int16_t cost;       // +12
    uint8_t unknown14;       // +14
} type_armor_type;           // 15 B (7 at 0x17F638)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[2];     // +4
    int16_t tech;            // +6
    int16_t space[6];     // +8  by ship size
    int16_t cost[6];    // +20 by ship size
    int16_t strength;        // +32
    uint8_t unknown34[25];   // +34
} type_shield_type;          // 59 B (6 at 0x17F6A1)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[2];     // +4
    int16_t tech;            // +6  index in techs_17E079
    int32_t cost;            // +8
    int16_t unknown12;       // +12
    uint8_t unknown14;       // +14
    uint8_t unknown15[4];    // +15
} type_building_type;        // 19 B (49 at 0x17EB3D)

typedef struct {
    int32_t name;            // +0
    int32_t pluralName;       // +4
    int16_t number;          // +8
    int16_t tech;            // +10
    uint8_t type;            // +12
    uint8_t unknown13;       // +13
    int16_t space;       // +14
    int16_t cost;            // +16
    int16_t unknown18;       // +18
    int16_t minDamage;       // +20
    int16_t maxDamage;       // +22
    uint8_t unknown24;       // +24
    uint8_t unknown25;       // +25
    int16_t flags;           // +26
} type_weapon_type;          // 28 B (46 at 0x17F803)

typedef struct {
    int32_t name;            // +0
    int32_t shortName;       // +4
    uint8_t number;          // +8
    uint8_t level;           // +9  refinements of the weapon it needs
    int16_t cost;            // +10 percent added
    int16_t space;           // +12 percent added
    uint8_t unknown14;       // +14
} type_weapon_mod;           // 15 B (15 at 0x17FD0B, the first one is not used)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[2];     // +4
    int16_t tech;            // +6
    int16_t space[6];     // +8  by ship size
    int16_t strength;        // +20
} type_computer_type;        // 22 B (6 at 0x17FDEC)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[2];     // +4
    int16_t tech;            // +6
    int16_t space[6];     // +8  by ship size
    int16_t cost[6];    // +20 by ship size
    int8_t combatSpeed[6];   // +32 by ship size
    uint8_t maxCombatSpeed[6];    // +38 by ship size
    int16_t speed;           // +44 on the map
} type_drive_type;           // 46 B (7 at 0x17FE70)

typedef struct {
    int32_t name;            // +0
    uint8_t unknown4[2];     // +4
    int16_t tech;            // +6
    int16_t range;           // +8
} type_fuel_type;            // 10 B (6 at 0x17FFE2)

typedef struct {
    int16_t cost;        // +0
    int16_t space;        // +2
    uint8_t unknown4;        // +4
    uint8_t unknown5;        // +5
    int16_t armor;        // +6
    int16_t structure;        // +8
    int16_t unknown10;       // +10
    int16_t unknown12;       // +12
    int16_t unknown14;       // +14
    int16_t unknown16;       // +16
    int16_t unknown18;       // +18
    int16_t unknown20;       // +20
    int16_t unknown22;       // +22
    int16_t unknown24;       // +24
    int16_t unknown26;       // +26
    int32_t name;            // +28 not used, see shipSizeNameA_18003A
    int32_t pluralName;      // +32 not used, see shipSizeNameB_18003E
} type_ship_size;            // 36 B (9 at 0x18001E)

typedef struct {
    char name[15];                   // +0
    uint16_t x;                      // +15
    uint16_t y;                      // +17
    uint8_t size;                    // +19
    int8_t owner;                    // +20
    uint8_t pictureType;             // +21
    uint8_t spectralClass;           // +22 6 = black hole
    uint8_t lastPlanetSelected[8];   // +23
    uint8_t blackHoleBlocks[9];      // +31
    uint8_t special;                 // +40
    int8_t wormhole;                 // +41
    uint8_t blockaded;               // +42
    uint8_t blockadedBy[8];          // +43
    uint8_t visited;                 // +51
    uint8_t justVisited;             // +52
    uint8_t ignoreColonyShips;       // +53
    uint8_t ignoreCombatShips;       // +54
    uint8_t colonizePlayer;           // +55
    uint8_t hasColony;               // +56
    uint8_t hasWarpFieldInterdictor; // +57
    uint8_t nextWFIInList;           // +58
    uint8_t hasTachyon;              // +59
    uint8_t hasSubspace;             // +60
    uint8_t hasStargate;             // +61
    uint8_t hasJumpgate;             // +62
    uint8_t hasArtemisNet;           // +63
    uint8_t hasDimensionalPortal;    // +64
    uint8_t isStagepoint;            // +65
    int8_t officerIndex[8];          // +66
    int16_t planetIndex[5];          // +74
    int16_t  relocateShipTo[8];      // +84
    uint8_t unknown100[3];           // +100
    int8_t surrenderTo[8];           // +103
    uint8_t inNebula;                // +111
    uint8_t artifactsGaveApp;        // +112
} type_star;                         // 113 B

typedef struct {
    type_ship_design design;         // +0
    int8_t owner;                    // +99
    int8_t status;                   // +100
    int16_t star;                    // +101
    uint16_t x;                      // +103
    uint16_t y;                      // +105
    uint8_t groupHasNavigator;       // +107
    uint8_t warpSpeed;               // +108
    uint8_t eta;                     // +109
    uint8_t shieldDamage;            // +110
    uint8_t driveDamage;             // +111
    uint8_t computerDamage;          // +112
    uint8_t crewLevel;               // +113
    uint16_t crewExp;                // +114
    uint16_t officer;                 // +116
    uint8_t damagedSpecials[5];      // +118
    uint16_t armorDamage;            // +123
    uint16_t structureDamage;        // +125
    uint8_t mission;                 // +127
    uint8_t justBuilt;               // +128
} type_ship;                         // 129 B

typedef struct {
    uint32_t bits;           // source colony:8 dest planet:8 player:4 eta:4 job:2
} type_settler;              // 4 B

typedef struct {
    uint8_t unknown0;                // +0
    char name[20];                   // +1
    char race[15];                   // +21
    uint8_t eliminated;              // +36
    uint8_t picture;                 // +37
    uint8_t color;                   // +38
    uint8_t personality;             // +39
    uint8_t objective;               // +40
    int16_t  homePlayerId;           // +41
    int16_t  networkPlayerId;        // +43
    uint8_t playerDoneFlags;         // +45
    uint16_t deadField;              // +46
    uint8_t researchBreakthrough;    // +48
    uint8_t taxRate;                 // +49
    int32_t  bc;                      // +50
    int16_t  totalFreighters;        // +54
    int16_t surplusFreighters;       // +56
    int16_t  commandPoints;          // +58
    uint16_t usedCommandPoints;       // +60
    uint16_t foodFreighted;          // +62
    int16_t  settlersFreighted;      // +64
    type_settler settlers[25];       // +66
    int16_t  totalPop;               // +166
    int16_t foodProduced;            // +168
    int16_t industryProduced;        // +170
    int16_t researchProduced;        // +172
    uint16_t bcProduced;              // +174
    int16_t surplusFood;             // +176
    int16_t surplusBc;               // +178
    uint32_t totalMaintenance;        // +180
    uint16_t buildingMaintenance;    // +184
    uint16_t freighterMaintenance;   // +186
    uint16_t shipMaintenance;        // +188
    uint16_t spyMaintenance;         // +190
    uint16_t tributeCost;            // +192
    uint16_t officerMaintenance;     // +194
    uint8_t researchTopics[83];      // +196
    uint8_t techs[212];              // +279
    uint32_t researchProgress;       // +491
    uint8_t unknown495[19];          // +495
    int16_t unknown514;              // +514 population of the conquered colonies
    uint8_t unknown516[24];          // +516
    uint8_t hyperTechLevels[8];      // +540
    uint8_t unknown548[253];         // +548
    uint8_t researchTopic;           // +801
    uint8_t researchItem;            // +802
    uint8_t unknown803;              // +803
    int16_t unknown804;              // +804 colony range (parsecs / 30)
    type_ship_design blueprints[5];  // +806
    type_ship_design selectedBlueprint; // +1301
    uint8_t unknown1400[12];         // +1400
    uint8_t playerContacts[8];       // +1412
    uint8_t unknown1420[24];         // +1420
    int16_t tradeIncomes[8];         // +1444 from the trade treaties
    uint8_t unknown1460[18];         // +1460
    int16_t researchIncomes[8];      // +1478 from the research treaties
    uint8_t unknown1494[22];         // +1494
    uint32_t unknown1516[8];         // +1516 firepower against each player
    uint8_t unknown1548[11];         // +1548
    int8_t playerRelations[8];       // +1559
    int8_t baseRelations[8];         // +1567 the relation returns slowly to this value
    uint8_t foreignPolicies[8];      // +1575
    uint8_t tradeTreaties[8];        // +1583
    uint8_t researchTreaties[8];     // +1591
    int16_t tributes[8];             // +1599
    uint8_t events[8];               // +1615 the strongest event of each player, see AddRelationEvent_4E3B5
    uint8_t diplomacyMessages[8];    // +1623 what the player tells each other one, 0 = nothing
    int16_t eventSizes[8];           // +1631
    int16_t eventItems[8];           // +1647
    int16_t eventPlaces[8];          // +1663
    int16_t unknown1679[8];          // +1679
    int16_t unknown1695[8];          // +1695
    int16_t unknown1711[8];          // +1711
    int16_t unknown1727[8];          // +1727
    uint8_t lastEvents[8];           // +1743 the last bad event (1 - 9)
    int8_t  unknown1751[8];          // +1751
    uint8_t treatiesBrokenBy[8];     // +1759 the treaty each player broke: a policy, 7 trade, 8 research
    uint8_t unknown1767[8];          // +1767
    int16_t fleetLosses[8];          // +1775
    int16_t unknown1791[8];          // +1791
    uint8_t unknown1807[8];          // +1807
    uint8_t warTurns[8];             // +1815 turns of the war
    int8_t  warnings[8];             // +1823 bad events, 3 = a war
    uint8_t betrayed[8];             // +1831 a treaty was broken
    int8_t  unknown1839[8];          // +1839
    int16_t unknown1847[8];          // +1847
    uint8_t lastBrokenTreaties[8];   // +1863
    uint8_t unknown1871[8];          // +1871
    uint8_t unknown1879[8];          // +1879
    uint8_t unknown1887[8];          // +1887
    uint8_t unknown1895[8];          // +1895
    uint8_t unknown1903[8];          // +1903
    int16_t unknown1911[8];          // +1911
    int8_t  messagePlayers[8];       // +1927 the player the message is about
    int32_t unknown1935[8];          // +1935
    uint8_t unknown1967[8];          // +1967
    int16_t unknown1975[8];          // +1975
    int16_t unknown1991;             // +1991
    int8_t  unknown1993[3];          // +1993
    int16_t unknown1996[8];          // +1996
    uint8_t unknown2012[8];          // +2012
    int8_t  unknown2020[8];          // +2020 asked this player for a war with the player, -1 = nobody
    int16_t unknown2028;             // +2028
    int8_t  unknown2030[8];          // +2030
    uint8_t unknown2038[8];          // +2038
    uint8_t unknown2046[8];          // +2046
    uint8_t unknown2054[8];          // +2054
    uint8_t unknown2062[8];          // +2062
    uint8_t unknown2070[17];         // +2070
    int16_t unknown2087[8];          // +2087
    int16_t unknown2103[8];          // +2103 best planet of each player for an attack, -1 = none
    uint16_t unknown2119[8];         // +2119 value of the planet unknown2103
    int32_t unknown2135[8];          // +2135 odds of the attack in %
    uint8_t unknown2167[24];         // +2167
    uint8_t unknown2191[8];          // +2191
    uint8_t unknown2199[8];          // +2199
    uint8_t traits[31];               // +2207
    uint8_t unknown2238[33];         // +2238
    uint8_t fleetHistory[350];       // +2271
    uint8_t techHistory[350];        // +2621
    uint8_t populationHistory[350];  // +2971
    uint8_t buildingHistory[350];    // +3321
    uint8_t spies[8];                // +3671
    uint8_t infoPanel;               // +3679
    uint8_t unknown3680[21];         // +3680
    uint8_t galaxyCharted;           // +3701
    uint8_t unknown3702[51];         // +3702
} type_player;                       // 3753 B

/* combat unit weapon slot; layout from the access widths */
typedef struct {
    int16_t weapon;                // +0
    uint8_t workingCount;                // +2
    uint8_t unknown3;                // +3
    int16_t mods;                // +4
    int16_t shots;                // +6
    uint8_t unknown8;                // +8
    uint8_t unknown9;                // +9
    uint8_t unknown10;               // +10
} type_combat_weapon;                // 11 B

/* ship in combat (combatUnits_192864); layout from the access widths */
typedef struct {
    char name[30];                   // +0
    int16_t shipIndex;               // +30
    uint8_t owner;               // +32
    uint8_t x;               // +33
    uint8_t y;               // +34
    uint8_t direction;               // +35
    uint8_t status;               // +36
    uint8_t size;               // +37
    uint8_t shieldType;               // +38
    int16_t shieldStrength;          // +39
    int16_t shields[4];            // +41
    uint8_t unknown49;               // +49
    uint8_t unknown50;               // +50
    uint8_t unknown51;               // +51
    int16_t unknown52;               // +52
    int16_t unknown54;               // +54
    int16_t unknown56;               // +56
    uint8_t unknown58;               // +58
    int16_t speed;               // +59
    int16_t movement;               // +61
    uint8_t unknown63;               // +63
    uint8_t unknown64;               // +64
    uint8_t unknown65;               // +65
    uint8_t unknown66;               // +66
    int16_t plasmaWeb;               // +67
    int16_t unknown69;               // +69
    uint8_t unknown71;               // +71
    uint8_t unknown72;               // +72
    uint8_t unknown73;               // +73
    uint8_t stasisHolder;            // +74 the unit whose stasis field holds it, 255 = none
    uint8_t retreat;               // +75
    uint8_t unknown76[5];            // +76 special systems, bits
    uint8_t unknown81;               // +81
    type_combat_weapon weapons[8];   // +82
    int16_t structure;              // +170
    uint8_t unknown172;              // +172
    int16_t officer;              // +173
    uint8_t unknown175;              // +175
    uint8_t captured;              // +176
    uint8_t unknown177;              // +177
    uint8_t damagedSpecials[6];           // +178
    uint8_t unknown184[8];           // +184
    int16_t structureDamage;              // +192
    int16_t armor;              // +194
    int16_t pictureIndex;              // +196
    uint32_t picture;              // +198
    int16_t driveMax;              // +202
    uint16_t unknown204;              // +204
    int16_t unknown206[24];          // +206
    int16_t shieldMax;               // +254
    int16_t drive;              // +256
    uint16_t unknown258;              // +258
    uint16_t unknown260[16];          // +260
    int16_t unknown292;              // +292
    uint8_t unknown294[14];          // +294
    int16_t shield;              // +308
    uint8_t unknown310;              // +310
    uint8_t unknown311;              // +311
    uint8_t originalOwner;              // +312
} type_combat_unit;                  // 313 B

/* missile in combat (combatMissiles_192B14); layout from the access widths */
typedef struct {
    int16_t weapon;                // +0
    uint16_t owner;                // +2
    int16_t shooter;                // +4
    uint16_t target;                // +6
    uint8_t targetIsMissile;                // +8
    uint16_t x;                // +9
    uint16_t y;               // +11
    uint16_t partialDamage;               // +13
    int16_t count;               // +15
    int16_t mods;               // +17
    int16_t range;               // +19
    uint8_t direction;               // +21
    uint8_t speed;               // +22
    uint8_t shots;               // +23
    uint8_t unknown24;               // +24
    uint8_t active;               // +25
} type_combat_missile;               // 26 B

/* netScreenState_192680; layout from the access widths */
typedef struct {
    int32_t unknown0;                // +0
    uint8_t unknown4[11];            // +4
    int32_t unknown15;               // +15
    uint32_t unknown19;               // +19
    uint8_t unknown23[4];            // +23
    uint32_t unknown27;               // +27
    int32_t unknown31;               // +31
    uint32_t unknown35;               // +35
    uint32_t unknown39;               // +39
    uint32_t unknown43;               // +43
    uint32_t unknown47;               // +47
    int32_t unknown51;               // +51
    uint8_t unknown55[28];           // +55
    int32_t unknown83;               // +83
    int32_t unknown87;               // +87
    uint8_t unknown91[4];            // +91
    int32_t unknown95;               // +95
    uint32_t unknown99;               // +99
    uint32_t unknown103;              // +103
    uint32_t unknown107;              // +107
    int32_t unknown111;              // +111
    uint32_t unknown115;              // +115
    uint8_t unknown119[4];           // +119
    int32_t unknown123;              // +123
    int32_t unknown127;              // +127
    int32_t unknown131;              // +131
    int32_t unknown135;              // +135
    int32_t unknown139;              // +139
    int32_t unknown143;              // +143
    int32_t unknown147;              // +147
    uint8_t unknown151[16];          // +151
    int16_t unknown167[10];          // +167
    int16_t unknown187[8];           // +187
    uint8_t unknown203[10];          // +203
    int16_t unknown213;              // +213
    int16_t unknown215;              // +215
    int16_t unknown217;              // +217
    int16_t unknown219;              // +219
    int16_t unknown221;              // +221
    int16_t unknown223;              // +223
    int16_t unknown225;              // +225
    int16_t unknown227;              // +227
    int16_t unknown229;              // +229
    int16_t unknown231;              // +231
    int16_t unknown233;              // +233
    uint8_t unknown235[2];           // +235
    int16_t unknown237;              // +237
    uint8_t unknown239[2];           // +239
    int16_t unknown241;              // +241
    uint16_t unknown243;              // +243
    uint16_t unknown245;              // +245
    uint16_t unknown247;              // +247
    uint16_t unknown249;              // +249
    uint16_t unknown251;              // +251
    uint16_t unknown253;              // +253
    int16_t unknown255;              // +255
    int16_t unknown257;              // +257
    uint8_t unknown259;              // +259
    uint8_t unknown260[8];           // +260
    int16_t unknown268;              // +268
    uint8_t unknown270;              // +270
    uint8_t unknown271;              // +271
    uint8_t unknown272[209];         // +272
    uint16_t unknown481;              // +481
    int16_t unknown483;              // +483
    uint8_t unknown485[2];           // +485
    uint8_t unknown487;              // +487
    int8_t  unknown488;              // +488
    uint8_t unknown489;              // +489
    uint8_t unknown490;              // +490
} type_net_screen_state;             // 491 B

/* scoreScreenState_19C7C0; layout from the access widths */
typedef struct {
    int16_t unknown0;                // +0
    uint8_t unknown2[2];             // +2
    int32_t unknown4;                // +4
    int32_t unknown8;                // +8
    int32_t unknown12[16];           // +12
    int16_t unknown76;               // +76
    int16_t unknown78;               // +78
    int16_t unknown80;               // +80
    uint16_t unknown82;               // +82
    int16_t unknown84[10];           // +84
    uint8_t unknown104;              // +104
    uint16_t unknown105;              // +105
    uint8_t unknown107;              // +107
    uint16_t unknown108;              // +108
    uint8_t unknown110;              // +110
    uint8_t unknown111[7];           // +111
    uint16_t unknown118;              // +118
    uint8_t unknown120[16];          // +120
    int16_t unknown136;              // +136
    int16_t unknown138;              // +138
    int16_t unknown140;              // +140
    uint8_t unknown142[16];          // +142
    int16_t unknown158;              // +158
    uint16_t unknown160;              // +160
    uint16_t unknown162;              // +162
    uint16_t unknown164;              // +164
    uint8_t unknown166[2];           // +166
    uint16_t unknown168;              // +168
    int16_t unknown170;              // +170
    int16_t unknown172;              // +172
    int16_t unknown174;              // +174
    uint16_t unknown176;              // +176
    int16_t unknown178;              // +178
    int16_t unknown180;              // +180
    int16_t unknown182;              // +182
    uint8_t unknown184;              // +184
    uint8_t unknown185[1];           // +185
    uint8_t unknown186;              // +186
    uint8_t unknown187;              // +187
    uint8_t unknown188[1];           // +188
    int16_t unknown189;              // +189
    int16_t unknown191;              // +191
    uint8_t unknown193[60];          // +193
    int16_t unknown253;              // +253
    int16_t unknown255;              // +255
} type_score_screen_state;           // 257 B

/* shipDesignState_1927A8; layout from the access widths */
typedef struct {
    char name[17];                   // +0
    int16_t shield;                  // +17
    int16_t shieldCost;              // +19
    int16_t shieldSpace;             // +21
    uint8_t unknown23[4];            // +23
    int16_t drive;                   // +27
    int16_t mapSpeed;                // +29
    int16_t driveCost;               // +31
    int16_t driveSpace;              // +33
    uint8_t unknown35[2];            // +35
    int16_t combatSpeed;             // +37
    uint8_t unknown39[2];            // +39
    int16_t unknown41;               // +41
    int16_t computer;                // +43
    int16_t computerCost;            // +45
    int16_t fuel;                    // +47
    int16_t armor;                   // +49
    int16_t armorCost;               // +51
    int16_t weapons[8];              // +53
    int16_t weaponCounts[8];         // +69
    uint8_t weaponArcs[8];           // +85
    int16_t weaponMods[8];           // +93
    int32_t weaponCosts[8];          // +109
    int32_t weaponSpaces[8];         // +141
    uint8_t weaponAmmo[8];           // +173
    int16_t specials[8];             // +181
    int16_t specialCosts[8];         // +197
    int16_t specialSpaces[8];        // +213
    int16_t size;                    // +229
    int16_t picture;                 // +231
    int32_t space;                   // +233
    int32_t usedSpace;               // +237
    int32_t cost;                    // +241
    uint8_t helpChanged;             // +245 the help areas have to be made again
    int16_t weaponTotal;             // +246
    int16_t specialTotal;            // +248
    uint8_t listAvailable[40];       // +250 of the open list
    uint8_t listFirst;               // +290 the first row seen
    int16_t listThumb;               // +291 the place of the scroll bar
} type_ship_design_state;            // 293 B

/* a list with a scroll bar; the places on the bar count from its lower end */
typedef struct {
    int16_t thumb;                   // +0  middle of the thumb, set by the mouse too
    int16_t setThumb;                // +2  place after the last scrolling, -1 = not set yet
    int16_t dragStart;               // +4
    int16_t thumbSize;               // +6
    int16_t count;                   // +8  rows of the list
    int16_t visible;                 // +10 rows on the screen
    int16_t first;                   // +12 the first row on the screen
    int16_t length;                  // +14 length of the bar
    int16_t upField;                 // +16
    int16_t downField;               // +18
    uint8_t unknown20[4];            // +20
    uint8_t unknown24;               // +24
    uint8_t pressed;                 // +25
    uint8_t step;                    // +26 rows of one click
    int16_t lastThumb;               // +27
} type_scroll_list;                  // 29 B

/* dword_19C044; layout from the access widths */
typedef struct {
    int32_t unknown0;                // +0
    int32_t unknown4;                // +4
    int32_t unknown8;                // +8
    int32_t unknown12;               // +12
    int32_t unknown16;               // +16
    int32_t unknown20;               // +20
    int32_t unknown24;               // +24
    int32_t unknown28;               // +28
    uint32_t unknown32;               // +32
    int32_t unknown36;               // +36
    int32_t unknown40;               // +40
    uint32_t unknown44;               // +44
    int32_t unknown48;               // +48
    int32_t unknown52;               // +52
    uint32_t unknown56;               // +56
    int32_t unknown60;               // +60
    int32_t unknown64;               // +64
    int32_t unknown68;               // +68
    int32_t unknown72;               // +72
    int32_t unknown76;               // +76
    uint8_t unknown80[12];           // +80
    int32_t unknown92;               // +92
    int32_t unknown96;               // +96
    uint8_t unknown100;              // +100
} type_rec_19C044;                   // 101 B

/* dword_19C038; layout from the access widths */
typedef struct {
    int32_t unknown0[10];            // +0
    int16_t unknown40;               // +40
    int16_t unknown42;               // +42
    int16_t unknown44;               // +44
    int16_t unknown46;               // +46
    int16_t unknown48;               // +48
    int16_t unknown50;               // +50
    uint8_t unknown52[4];            // +52
    int16_t unknown56[13];           // +56
    int16_t unknown82;               // +82
    uint8_t unknown84[24];           // +84
    int16_t unknown108;              // +108
    int16_t unknown110;              // +110
    int16_t unknown112;              // +112
    int16_t unknown114;              // +114
    int16_t unknown116;              // +116
    int16_t unknown118;              // +118
    int16_t unknown120;              // +120
    int16_t unknown122;              // +122
    int16_t unknown124[11];          // +124
    uint8_t unknown146;              // +146
    uint8_t unknown147[1];           // +147
    int16_t unknown148;              // +148
    uint8_t unknown150;              // +150
    uint8_t unknown151[1];           // +151
    uint8_t unknown152;              // +152
    uint8_t unknown153[1];           // +153
    uint8_t unknown154;              // +154
    uint8_t unknown155[1];           // +155
    uint8_t unknown156;              // +156
    uint8_t unknown157[1];           // +157
    uint8_t unknown158;              // +158
    uint8_t unknown159[1];           // +159
    uint8_t unknown160;              // +160
    uint8_t unknown161[1];           // +161
    uint8_t unknown162;              // +162
    uint8_t unknown163[1];           // +163
    uint8_t unknown164;              // +164
    uint8_t unknown165[1];           // +165
    uint8_t unknown166;              // +166
    uint8_t unknown167[1];           // +167
    uint8_t unknown168;              // +168
    uint8_t unknown169[1];           // +169
    uint8_t unknown170[390];         // +170
    int16_t unknown560;              // +560
    int16_t unknown562;              // +562
    uint8_t unknown564[16];          // +564
    int16_t unknown580;              // +580
    uint8_t unknown582[24];          // +582
    uint8_t unknown606;              // +606
    uint8_t unknown607[1];           // +607
    int16_t unknown608;              // +608
    uint8_t unknown610[10];          // +610
    int16_t unknown620;              // +620
} type_rec_19C038;                   // 622 B

/* dword_19C598; layout from the access widths */
typedef struct {
    int32_t unknown0;                // +0
    int32_t unknown4;                // +4
    int32_t unknown8;                // +8
    int32_t unknown12;               // +12
    int32_t unknown16;               // +16
    uint32_t unknown20;               // +20
    int32_t unknown24;               // +24
    int32_t unknown28;               // +28
    int32_t unknown32;               // +32
    uint32_t unknown36;               // +36
    int32_t unknown40;               // +40
    int32_t unknown44;               // +44
    int32_t unknown48;               // +48
    int32_t unknown52;               // +52
    int16_t unknown56;               // +56
    int16_t unknown58;               // +58
    int16_t unknown60;               // +60
    int16_t unknown62;               // +62
    int16_t unknown64;               // +64
    int16_t unknown66;               // +66
    int16_t unknown68;               // +68
    int16_t unknown70;               // +70
    int16_t unknown72;               // +72
    int16_t unknown74;               // +74
    int16_t unknown76[8];            // +76
    int16_t unknown92;               // +92
    uint8_t unknown94[30];           // +94
    uint16_t unknown124;              // +124
    uint16_t unknown126;              // +126
    uint16_t unknown128;              // +128
    int16_t unknown130[72];          // +130
    uint8_t unknown274;              // +274
    int16_t unknown275;              // +275
} type_rec_19C598;                   // 277 B

/* dword_1A11AC; layout from the access widths */
typedef struct {
    int16_t unknown0;                // +0
    uint8_t unknown2;                // +2
    uint8_t unknown3[2];             // +3
    int16_t unknown5;                // +5
    uint8_t unknown7[4];             // +7
    uint8_t unknown11;               // +11
    uint8_t unknown12;               // +12
    int16_t unknown13;               // +13
    uint8_t unknown15[6];            // +15
    int16_t unknown21;               // +21
    int16_t unknown23;               // +23
    int16_t unknown25;               // +25
    uint32_t unknown27;               // +27
    uint32_t unknown31;               // +31
    uint32_t unknown35;               // +35
    uint32_t unknown39;               // +39
    int16_t unknown43;               // +43
} type_rec_1A11AC;                   // 45 B

/* unit of the automatic combat; record 0 = the colony itself */
typedef struct {
    uint8_t owner;                   // +0
    uint8_t size;                    // +1  index in shipSizes_18001E, 6..8 = orbital base
    int16_t ship;                    // +2  index in ships_197F9C, -1 = none
    int16_t unknown4;                // +4
    uint8_t state;                   // +6  0 = fights, 1 = just destroyed, 2 = gone
    int16_t officer;                 // +7
    uint16_t shield;                 // +9  index in shieldTypes_17F6A1
    uint16_t missile;                // +11 weapons: index in weaponTypes_17F803
    uint16_t beam;                   // +13
    int16_t bomb;                    // +15
    uint16_t fighter;                // +17
    uint16_t missileDefense;         // +19
    uint16_t beamDefense;            // +21
    int16_t beamAttack;              // +23
    int16_t beamDamageBonus;         // +25 percent
    int16_t missileDamageBonus;      // +27 percent
    uint16_t hitPoints;              // +29
    int16_t damage;                  // +31
} type_auto_combat_unit;             // 33 B (500 at autoCombatUnits_192844)

/* dword_19C5A0; layout from the access widths */
typedef struct {
    int16_t unknown0;                // +0
    int16_t unknown2;                // +2
    int16_t unknown4;                // +4
    uint8_t unknown6[4];             // +6
    uint16_t unknown10;               // +10
    int16_t unknown12;               // +12
    int16_t unknown14;               // +14
    uint16_t unknown16;               // +16
    uint16_t unknown18;               // +18
    uint8_t unknown20;               // +20
    uint16_t unknown21;               // +21
    int16_t unknown23;               // +23
    int8_t  unknown25;               // +25
    int8_t  unknown26[2];            // +26
} type_rec_19C5A0;                   // 28 B

/* dword_1AA1EC; layout from the access widths */
typedef struct {
    uint8_t unknown0;                // +0
    uint8_t unknown1;                // +1
    uint8_t unknown2[1];             // +2
    uint8_t unknown3;                // +3
    uint8_t unknown4[3];             // +4
} type_rec_1AA1EC;                   // 7 B

/* dword_1AA204; layout from the access widths */
typedef struct {
    int16_t unknown0;                // +0
    int16_t unknown2;                // +2
    uint16_t unknown4;               // +4 blockaded colonies
    uint16_t unknown6;               // +6 stars with a colony
    uint16_t unknown8;               // +8 blockaded stars with a colony
    int16_t unknown10;               // +10 contacts
    uint16_t unknown12;              // +12 players met or reachable
    uint8_t unknown14[8];            // +14 per player: met or reachable
    uint8_t unknown22[2];            // +22
    uint16_t unknown24;              // +24
    uint32_t unknown26[8];           // +26 firepower against each player
} type_rec_1AA204;                   // 58 B

/* dword_1B081C; layout from the access widths */
typedef struct {
    uint32_t unknown0;                // +0
    int16_t unknown4;                // +4
    int16_t unknown6;                // +6
    int16_t unknown8;                // +8
    int16_t unknown10;               // +10
    uint8_t unknown12[25];           // +12
    uint8_t unknown37;               // +37
    uint8_t unknown38;               // +38
    uint8_t unknown39;               // +39
} type_rec_1B081C;                   // 40 B

/* the list of weapons in the designer */
typedef struct {
    int16_t weapon;                  // +0  -1 = none
    int32_t cost;                    // +2  of the technology, the list is sorted by it
} type_listed_weapon;                // 6 B

/* dword_193184; layout from the access widths */
typedef struct {
    uint16_t unknown0;                // +0
    uint8_t unknown2[6];             // +2
    int16_t unknown8;                // +8
    uint32_t unknown10;               // +10
} type_rec_193184;                   // 14 B

/* dword_19B888; layout from the access widths */
typedef struct {
    int16_t unknown0;                // +0
    int16_t unknown2;                // +2
    int16_t unknown4;                // +4
    int16_t unknown6;                // +6
    uint8_t unknown8[360];           // +8
    int16_t unknown368;              // +368
    int16_t unknown370;              // +370
    uint8_t unknown372[287];         // +372
    int32_t unknown659;              // +659
    int16_t unknown663;              // +663
    uint8_t unknown665[3591];        // +665
} type_rec_19B888;                   // 4256 B

/* dword_1845F0; layout from the access widths */
typedef struct {
    uint8_t unknown0[4];             // +0
    int32_t unknown4;                // +4
    int32_t unknown8;                // +8
    int32_t unknown12;               // +12
    uint8_t unknown16[88];           // +16
    int32_t unknown104;              // +104
    uint8_t unknown108[772];         // +108
    int32_t unknown880;              // +880
    int32_t unknown884;              // +884
    int32_t unknown888;              // +888
    int32_t unknown892;              // +892
    int32_t unknown896;              // +896
} type_rec_1845F0;                   // 900 B

/* dword_18AC04; layout from the access widths */
typedef struct {
    int32_t unknown0;                // +0
    int32_t unknown4;                // +4
    int32_t unknown8;                // +8
    int32_t unknown12;               // +12
    uint8_t unknown16[29696];        // +16
    int16_t unknown29712;            // +29712
} type_rec_18AC04;                   // 29714 B

/* curFlic_1BC2A8; layout from the access widths */
typedef struct {
    int16_t width;                // +0
    int16_t height;                // +2
    int16_t unknown4;                // +4 (current frame)
    uint16_t unknown6;                // +6
    uint8_t unknown8;                // +8
    uint8_t unknown9;                // +9
    uint8_t unknown10;               // +10
    uint8_t unknown11;               // +11
    int32_t unknown12;               // +12
    int16_t unknown16;               // +16
} type_flic_header;                  // 18 B

/* dword_19C090; layout from the access widths */
typedef struct {
    int32_t unknown0;                // +0
    uint32_t unknown4;                // +4
    uint32_t unknown8;                // +8
    uint16_t unknown12;               // +12
} type_rec_19C090;                   // 14 B

/* dword_19B710; layout from the access widths */
typedef struct {
    uint8_t unknown0[45];            // +0
} type_rec_19B710;                   // 45 B


/* what the owner of an army adds to its strength (sub_EC15C) */
typedef struct {
    uint8_t harnessBonus;            // +0
    uint8_t battleoidBonus;          // +1
    uint8_t battleoidHits;           // +2
    uint8_t poweredArmorBonus;       // +3
    uint8_t poweredArmorHits;        // +4
    uint8_t armorTech;               // +5
    uint8_t armorBonus;              // +6
    uint8_t shieldTech;              // +7
    uint8_t shieldBonus;             // +8
    uint8_t rifleTech;               // +9
    uint8_t rifleBonus;              // +10
    int8_t raceBonus;                // +11
    uint8_t raceHits;                // +12
    int8_t gravityBonus;             // +13
    uint8_t subterraneanBonus;       // +14
    int8_t difficultyBonus;          // +15
    int16_t leaderBonus;             // +16
    int8_t leader;                   // +18
} type_army_bonus;                   // 19 B

/* one side of a ground battle (attacker dword_19F378, defender dword_19F37C); troop kinds:
   0 = tanks, 1 = soldiers, 2 = militia, 3 = the last stand */
typedef struct {
    int16_t owner;                   // +0
    int16_t strength[4];             // +2
    int16_t troops[4];               // +10
    uint8_t hits[4];                 // +18  hits to kill one unit
    uint8_t unit;                    // +22  kind that fights now, 4 = none left
    uint8_t damage;                  // +23  hits taken by the fighting unit
    uint8_t hitUnit;                 // +24  result of the last round, 255 = none
    uint8_t lostUnit;                // +25
    int16_t colony;                  // +26
    uint32_t ships;                  // +28  address of the ship list
    int16_t shipCount;               // +32
    int16_t enemy;                   // +34
    type_army_bonus bonus;           // +36
} type_ground_army;                  // 55 B

/* a bombardment of a colony: what hits it and what it lost */
typedef struct {
    int8_t attacker;                 // +0  player or monster, -1 = an event
    uint8_t colony;                  // +1
    uint8_t bombed;                  // +2
    int16_t bombs;                   // +3
    uint8_t spores;                  // +5  a biological weapon was used
    int16_t sporeHits;               // +6
    int16_t soldiersLost;            // +8
    int16_t tanksLost;               // +10
    int16_t populationLost;          // +12
    uint8_t buildingsLost[49];       // +14
    int16_t sporePopulationLost;     // +63
    uint8_t hit;                     // +65
    uint8_t destroyed;               // +66
    int16_t productionLost;          // +67
    int32_t bombsUsed;               // +69
} type_bombardment;                  // 73 B

/* the result of a combat for the other player (network message 22, 24) */
typedef struct {
    uint8_t unknown0[4];             // +0
    int16_t planet;                  // +4
    uint8_t unknown6[4];             // +6
    int8_t result;                   // +10 1 = the attacker won, -1 = the defender
    uint8_t unknown11;               // +11
    uint8_t outpostDestroyed;        // +12
    int16_t unknown13;               // +13
    type_bombardment bombing;        // +15
    type_ground_army armies[2];      // +88 attacker, defender
    int32_t seed;                    // +198 random seed of the ground combat
    int16_t techs[212];              // +202 techs taken with the colony
    int16_t numTechs;                // +626
    int16_t techPlanet;              // +628
    uint8_t planetDestroyed;         // +630
    uint8_t unknown631[8];           // +631
    int16_t unknown639;              // +639
    char title[100];                 // +641
    char text[1000];                 // +741
    uint8_t mindControlled;          // +1741
} type_combat_report;                // 1742 B


/* dword_19D224; layout from the access widths */
typedef struct {
    uint8_t unknown0[4];             // +0
    int16_t unknown4;                // +4
    int16_t unknown6;                // +6
    uint8_t unknown8;                // +8
    uint8_t unknown9[2];             // +9
    uint8_t unknown11;               // +11
} type_rec_19D224;                   // 12 B

/* what one player has at a star during the combat phase */
typedef struct {
    uint8_t shipTypes[5];            // +0  by type_ship_design.type, 0 = warships
    uint8_t transports;              // +5
    uint8_t ships;                   // +6  any ships at all
    uint8_t colonies;                // +7  number of colonies
    int16_t transportsNextTurn;      // +8  number of transports arriving next turn
    uint8_t transportsLater;         // +10
} type_presence;                     // 11 B

typedef struct {
    type_presence players[8];        // +0
} type_star_presence;                // 88 B (73 at starPresence_1AA3B0)

/* dword_19C5A4; layout from the access widths */
typedef struct {
    int16_t unknown0;                // +0
    int16_t unknown2;                // +2
    int16_t unknown4;                // +4
    uint8_t unknown6;                // +6
    uint8_t unknown7;                // +7
} type_rec_19C5A4;                   // 8 B

/* mouseList_1B9204; layout from the access widths */
typedef struct {
    int16_t cursor;                // +0
    int16_t offset;                // +2
    int16_t x1;                // +4
    int16_t y1;                // +6
    int16_t x2;                // +8
    int16_t y2;               // +10
} type_mouse_region;                 // 12 B

/* a part of the screen that shows a help page after a right click */
typedef struct {
    int16_t page;                    // +0  record of the help LBX, -1 = no area
    int16_t left;                    // +2
    int16_t top;                     // +4
    int16_t right;                   // +6  inclusive
    int16_t bottom;                  // +8
} type_help_area;                    // 10 B
typedef char type_help_area_size_check[(sizeof(type_help_area) == 10) ? 1 : -1];

/* fields_184480; layout from the access widths */
typedef struct {
    int16_t unknown0;                // +0
    int16_t unknown2;                // +2
    int16_t unknown4;                // +4
    int16_t unknown6;                // +6
    int16_t unknown8;                // +8
    int16_t unknown10;               // +10
    uint32_t unknown12;               // +12
    int16_t unknown16;               // +16
    uint16_t unknown18;               // +18
    uint32_t unknown20;               // +20
    uint32_t unknown24;               // +24
    int16_t unknown28;               // +28
    int32_t unknown30;               // +30
    uint8_t unknown34[2];            // +34
    int16_t unknown36;               // +36
    uint8_t unknown38[2];            // +38
    int16_t unknown40;               // +40
    uint8_t unknown42[2];            // +42
    uint32_t unknown44;               // +44
    uint16_t unknown48;               // +48
    uint8_t unknown50[3];            // +50
    uint16_t unknown53;               // +53
} type_field;                        // 55 B

// One laid out character of the text formatter (text.c, buffer v18 of PrintWrappedTextAlt_103D53).
typedef struct type_text_glyph {
    int16_t unknown0;                // +0 x
    int16_t unknown2;                // +2 y
    uint8_t unknown4;                // +4 font, 0x80 = flag
    uint8_t unknown5;                // +5 color and effect
    uint8_t unknown6;                // +6
    uint8_t unknown7;                // +7 character
} type_text_glyph;                   // 8 B

// Text formatter state (text.c). In the original these are one stack frame of
// PrintWrappedTextAlt_103D53 (ebp-558h..ebp-1h), reached through dword_1ACF08 etc.
typedef struct type_text_font {
    uint8_t unknown0;                // +0 font
    uint8_t unknown1;                // +1
    uint8_t unknown2;                // +2 effect
    uint8_t unknown3;                // +3
    uint8_t unknown4;                // +4
    uint16_t unknown5;               // +5
    uint32_t unknown7;               // +7 font data (32-bit address)
    uint16_t unknown11;              // +11
} type_text_font;                    // 13 B

typedef struct type_text_line {
    uint16_t unknown0;               // +0
    uint16_t unknown2;               // +2
    uint16_t unknown4;               // +4
    uint16_t unknown6;               // +6
    uint16_t unknown8;               // +8
    uint16_t unknown10;              // +10
    int16_t unknown12;               // +12 glyph count
    uint16_t unknown14;              // +14
    uint16_t unknown16;              // +16
    uint16_t unknown18;              // +18
    uint16_t unknown20;              // +20
    uint16_t unknown22;              // +22
    uint8_t unknown24;               // +24
    uint8_t unknown25;               // +25
    type_text_font font;             // +26
} type_text_line;                    // 39 B

typedef struct type_text_save {      // line state saved at a possible break
    uint32_t unknown0;               // +0 text position (32-bit address)
    uint16_t unknown4;               // +4
    uint16_t unknown6;               // +6
    uint16_t unknown8;               // +8
    uint16_t unknown10;              // +10
    uint16_t unknown12;              // +12
    uint16_t unknown14;              // +14
    uint16_t unknown16;              // +16
    uint16_t unknown18;              // +18
    uint8_t unknown20;               // +20
    uint8_t unknown21;               // +21
    type_text_font font;             // +22
} type_text_save;                    // 35 B

typedef struct type_text_fmt {
    uint16_t unknown0;               // +0
    uint32_t unknown2;               // +2 text position (32-bit address)
    int16_t unknown6;                // +6
    int16_t unknown8;                // +8
    int16_t unknown10;               // +10
    uint16_t unknown12;              // +12
    int16_t unknown14;               // +14
    uint32_t unknown16;              // +16 destination bitmap (32-bit address)
    uint8_t unknown20;               // +20
    uint16_t unknown21;              // +21
    uint16_t unknown23;              // +23
    uint16_t unknown25;              // +25
    uint8_t unknown27[2];            // +27
    uint16_t unknown29;              // +29
    uint16_t unknown31;              // +31
    uint16_t unknown33;              // +33
    uint16_t unknown35;              // +35
    uint16_t unknown37;              // +37
    uint8_t unknown39;               // +39
    uint8_t unknown40;               // +40
    uint16_t unknown41;              // +41
    uint32_t unknown43[9];           // +43 text position stack, top = +41
    uint32_t unknown79;              // +79
    uint32_t unknown83;              // +83
    uint32_t unknown87;              // +87
} type_text_fmt;                     // 91 B

typedef struct type_text_frame {     // the locals of PrintWrappedTextAlt_103D53
    type_text_line line;             // +0 (v15 + v16)
    type_text_save save;             // +39 (v17)
    type_text_glyph glyphs[150];     // +74 (v18)
    uint8_t unknown1274[2];          // +1274
    type_text_fmt fmt;               // +1276 (v19..v38)
} type_text_frame;                   // 1367 B

/* dword_1AA1D0[player]: best technology levels and how far behind the others (sub_DC47C) */
typedef struct {
    uint8_t shield;                // +0
    uint8_t unknown1;                // +1
    uint8_t armor;                // +2
    uint8_t unknown3;                // +3
    uint8_t computer;                // +4
    uint8_t unknown5;                // +5
    uint8_t unknown6;                // +6
    uint8_t unknown7;                // +7
    uint8_t unknown8;                // +8
    uint8_t unknown9;                // +9
    uint8_t unknown10;               // +10
    uint8_t unknown11;               // +11
    uint8_t beam;               // +12
    uint8_t unknown13;               // +13
    uint8_t otherWeapon;               // +14
    uint8_t unknown15;               // +15
    uint8_t unknown16;               // +16
    uint16_t unknown17;              // +17
    uint8_t unknown19;               // +19
    uint8_t unknown20;               // +20
} type_ai_player_tech;              // 21 B

/* dword_1AA1B8[from][to][player]: AI route between two stars (sub_D3576) */
typedef struct {
    uint8_t unknown0;                // +0 turns, through stars in range
    uint8_t unknown1;                // +1 next star; 72 none, 0xFF not known yet
    uint8_t unknown2;                // +2 turns, through any star
    uint8_t unknown3;                // +3 next star
} type_ai_route;                     // 4 B

/* dword_1AA1C0[ship][star]: AI route of a ship (sub_D383F) */
typedef struct {
    uint8_t unknown0;                // +0 turns
    uint8_t unknown1;                // +1 next star; 72 none, 0xFF not known yet
} type_ai_ship_route;                // 2 B

/* a planet of the enemy an AI fleet can attack */
typedef struct {
    int16_t owner;                   // +0
    int16_t minScore;                // +2
    int16_t planet;                  // +4 -1 = none
    int16_t value;                   // +6
    int16_t score;                   // +8 odds in %
} type_ai_target;                    // 10 B

/* dword_1AA1F8: AI data per star */
typedef struct {
    uint8_t unknown0;                // +0 planets
    uint8_t unknown1[8][6];          // +1 per player; [5] an enemy can arrive
} type_ai_star_info;                 // 49 B

/* a title and the lines under it, a part of type_text_list */
typedef struct {
    int16_t x;                   // +0
    int16_t y;                   // +2
    uint8_t startsPage;          // +4
    uint8_t selected;            // +5
    uint8_t selectedItem;        // +6
    char title[64];              // +7
    uint8_t id;                  // +71
    uint8_t color;               // +72 index to the colors of the list
    uint8_t numItems;            // +73
    int16_t itemX;               // +74
    int16_t right;               // +76
    int16_t itemY[16];           // +78 from the top of the group
    int8_t fields[16];           // +110 the hidden input fields
    uint8_t items[16];           // +126
    uint8_t itemColors[16];      // +142
} type_text_group;                   // 158 B

/* a colony of the computer player whose colonists get their jobs */
typedef struct {
    uint8_t colony;              // +0
    uint8_t farmers;             // +1
    uint8_t workers;             // +2
    uint8_t fixed;               // +3 the colonists before this one are races 8 and 9, they keep their job
    uint8_t first;               // +4 the colonists first .. end - 1 have no final job yet
    uint8_t end;                 // +5
    uint8_t scientistsEnd;       // +6 end before the scientists were chosen
    uint8_t pollution;           // +7 with the needed workers only
    int16_t scienceGain;         // +8 the colonist first: science - industry (or food - his work)
    int16_t scienceLoss;         // +10 the colonist end - 1: science - industry
    uint8_t unknown12;           // +12
} type_ai_colony;                    // 13 B

/* one entry of type_ai_ship_list */
typedef struct {
    int16_t ship;                // +0 ship
    uint32_t value;               // +2 value (sub_D33D1)
} type_ai_ship_value;                // 6 B

/* dword_1AA1C4: the idle combat ships of a player, sorted by value */
typedef struct {
    int16_t count;                // +0 count
    type_ai_ship_value ships[500];   // +2
} type_ai_ship_list;                 // 3002 B

#pragma pack(pop)

typedef char type_ship_weapon_size_check[(sizeof(type_ship_weapon) == 8) ? 1 : -1];
typedef char type_ship_design_size_check[(sizeof(type_ship_design) == 99) ? 1 : -1];
typedef char type_colony_size_check[(sizeof(type_colony) == 361) ? 1 : -1];
typedef char type_planet_size_check[(sizeof(type_planet) == 17) ? 1 : -1];
typedef char type_leader_size_check[(sizeof(type_leader) == 59) ? 1 : -1];
typedef char type_random_event_size_check[(sizeof(type_random_event) == 9) ? 1 : -1];
typedef char type_star_size_check[(sizeof(type_star) == 113) ? 1 : -1];
typedef char type_ship_size_check[(sizeof(type_ship) == 129) ? 1 : -1];
typedef char type_player_size_check[(sizeof(type_player) == 3753) ? 1 : -1];
typedef char type_combat_weapon_size_check[(sizeof(type_combat_weapon) == 11) ? 1 : -1];
typedef char type_combat_unit_size_check[(sizeof(type_combat_unit) == 313) ? 1 : -1];
typedef char type_combat_missile_size_check[(sizeof(type_combat_missile) == 26) ? 1 : -1];
typedef char type_net_screen_state_size_check[(sizeof(type_net_screen_state) == 491) ? 1 : -1];
typedef char type_score_screen_state_size_check[(sizeof(type_score_screen_state) == 257) ? 1 : -1];
typedef char type_ship_design_state_size_check[(sizeof(type_ship_design_state) == 293) ? 1 : -1];
typedef char type_scroll_list_size_check[(sizeof(type_scroll_list) == 29) ? 1 : -1];
typedef char type_rec_19C044_size_check[(sizeof(type_rec_19C044) == 101) ? 1 : -1];
typedef char type_rec_19C038_size_check[(sizeof(type_rec_19C038) == 622) ? 1 : -1];
typedef char type_rec_19C598_size_check[(sizeof(type_rec_19C598) == 277) ? 1 : -1];
typedef char type_rec_1A11AC_size_check[(sizeof(type_rec_1A11AC) == 45) ? 1 : -1];
typedef char type_auto_combat_unit_size_check[(sizeof(type_auto_combat_unit) == 33) ? 1 : -1];
typedef char type_rec_19C5A0_size_check[(sizeof(type_rec_19C5A0) == 28) ? 1 : -1];
typedef char type_rec_1AA1EC_size_check[(sizeof(type_rec_1AA1EC) == 7) ? 1 : -1];
typedef char type_ai_player_tech_size_check[(sizeof(type_ai_player_tech) == 21) ? 1 : -1];
typedef char type_ai_route_size_check[(sizeof(type_ai_route) == 4) ? 1 : -1];
typedef char type_ai_ship_route_size_check[(sizeof(type_ai_ship_route) == 2) ? 1 : -1];
typedef char type_ai_star_info_size_check[(sizeof(type_ai_star_info) == 49) ? 1 : -1];
typedef char type_text_group_size_check[(sizeof(type_text_group) == 158) ? 1 : -1];
typedef char type_ai_colony_size_check[(sizeof(type_ai_colony) == 13) ? 1 : -1];
typedef char type_ai_ship_list_size_check[(sizeof(type_ai_ship_list) == 3002) ? 1 : -1];
typedef char type_rec_1AA204_size_check[(sizeof(type_rec_1AA204) == 58) ? 1 : -1];
typedef char type_rec_1B081C_size_check[(sizeof(type_rec_1B081C) == 40) ? 1 : -1];
typedef char type_listed_weapon_size_check[(sizeof(type_listed_weapon) == 6) ? 1 : -1];
typedef char type_rec_193184_size_check[(sizeof(type_rec_193184) == 14) ? 1 : -1];
typedef char type_rec_19B888_size_check[(sizeof(type_rec_19B888) == 4256) ? 1 : -1];
typedef char type_rec_1845F0_size_check[(sizeof(type_rec_1845F0) == 900) ? 1 : -1];
typedef char type_rec_18AC04_size_check[(sizeof(type_rec_18AC04) == 29714) ? 1 : -1];
typedef char type_flic_header_size_check[(sizeof(type_flic_header) == 18) ? 1 : -1];
typedef char type_rec_19C090_size_check[(sizeof(type_rec_19C090) == 14) ? 1 : -1];
typedef char type_rec_19B710_size_check[(sizeof(type_rec_19B710) == 45) ? 1 : -1];
typedef char type_bombardment_size_check[(sizeof(type_bombardment) == 73) ? 1 : -1];
typedef char type_ground_army_size_check[(sizeof(type_ground_army) == 55) ? 1 : -1];
typedef char type_combat_report_size_check[(sizeof(type_combat_report) == 1742) ? 1 : -1];
typedef char type_rec_19D224_size_check[(sizeof(type_rec_19D224) == 12) ? 1 : -1];
typedef char type_presence_size_check[(sizeof(type_presence) == 11) ? 1 : -1];
typedef char type_star_presence_size_check[(sizeof(type_star_presence) == 88) ? 1 : -1];
typedef char type_rec_19C5A4_size_check[(sizeof(type_rec_19C5A4) == 8) ? 1 : -1];
typedef char type_mouse_region_size_check[(sizeof(type_mouse_region) == 12) ? 1 : -1];
typedef char type_field_size_check[(sizeof(type_field) == 55) ? 1 : -1];
typedef char type_text_glyph_size_check[(sizeof(type_text_glyph) == 8) ? 1 : -1];
typedef char type_text_font_size_check[(sizeof(type_text_font) == 13) ? 1 : -1];
typedef char type_text_line_size_check[(sizeof(type_text_line) == 39) ? 1 : -1];
typedef char type_text_save_size_check[(sizeof(type_text_save) == 35) ? 1 : -1];
typedef char type_text_fmt_size_check[(sizeof(type_text_fmt) == 91) ? 1 : -1];
typedef char type_text_frame_size_check[(sizeof(type_text_frame) == 1367) ? 1 : -1];
/* soldier of the ground battle; 25 B in the original, native here (holds a pointer) */
typedef struct type_ground_soldier {
    int16_t x;               // +0
    int16_t y;               // +2
    uint8_t state;           // +5  0 = free, 1 = dying, 4 = walking
    uint8_t type;            // +6  0..3, 255 = none
    uint8_t side;            // +7  0 / 1
    int8_t frame;            // +8  animation frame
    int8_t shotFrame;        // +9
    int16_t stepY;           // +10 vertical direction of the walk
    uint8_t targeted;        // +12
    struct type_ground_soldier *target; // +13
    int32_t shotSound;       // +17
    int32_t moveSound;       // +21
} type_ground_soldier;

/* records built on the stack and passed by address */
#pragma pack(push, 1)
/* network message 1000: order of the tactical combat (sub_42B0F) */
typedef struct type_net_combat_order {
    int16_t viewX;           // +0
    int16_t viewY;           // +2
    int32_t randomSeed;      // +4
    int16_t order;           // +8  10001...
    int16_t x;               // +10
    int16_t y;               // +12
    int16_t param;           // +14
} type_net_combat_order;

/* network message 4 (sub_FC470_131) */
typedef struct type_net_slot {
    int32_t slot;            // +0
    uint8_t ready;           // +4
} type_net_slot;

/* network messages 10 and 34: two players after a treaty (sub_FA2C5, sub_F69FE) */
typedef struct type_net_two_players {
    int32_t player;          // +0
    type_player first;       // +4
    uint8_t surrenderTo[72]; // +3757  of all stars, for this player
    int32_t other;           // +3829
    type_player second;      // +3833
} type_net_two_players;

/* network messages 0 and 42: the host announces the game (sub_FB7E5, sub_FB27B) */
typedef struct type_net_host_info {
    int32_t id;              // +0
    int16_t kind;            // +4
    int32_t playerIds[8];    // +6
    uint8_t randomEvents;    // +38
    uint8_t difficulty;      // +39
    uint8_t numPlayers;      // +40
    uint8_t galaxySize;      // +41
    uint8_t galaxyAge;       // +42
    uint8_t strategicCombat; // +43
    uint8_t antarans;        // +44
    uint8_t unknown45;       // +45  byte_199CAF
    char version[50];        // +46
} type_net_host_info;

/* entry of the list byte_1AB14C: technology or building passed on (sub_FD846) */
typedef struct type_net_event {
    uint8_t type;            // +0   1 = given, 2 = received
    int16_t player;          // +1
    uint8_t building;        // +3   1 = building, 0 = technology
    int16_t other;           // +4
    int16_t value;           // +6
    uint8_t unknown8[11];    // +8   never written by the original
} type_net_event;

/* header of a PCX file (sub_1101F0) */
typedef struct type_pcx_header {
    uint8_t manufacturer;    // +0   10
    uint8_t version;         // +1
    uint8_t encoding;        // +2
    uint8_t bitsPerPixel;    // +3
    int16_t xMin;            // +4
    int16_t yMin;            // +6
    int16_t xMax;            // +8
    int16_t yMax;            // +10
    int16_t hDpi;            // +12
    int16_t vDpi;            // +14
    uint8_t palette[48];     // +16
    uint8_t reserved;        // +64
    uint8_t planes;          // +65
    int16_t bytesPerLine;    // +66
    int16_t paletteType;     // +68
    int16_t hScreenSize;     // +70
    int16_t vScreenSize;     // +72
    uint8_t filler[54];      // +74
} type_pcx_header;
#pragma pack(pop)

/* the same icon drawn several times in a row (the spies of the races screen); never saved */
typedef struct type_icon_row {
    int16_t x;
    int16_t y;
    int16_t right;
    int16_t bottom;
    int16_t height;
    int16_t usedWidth;
    uint16_t count;
    int16_t iconWidth;
    int16_t step;                /* less than iconWidth when the icons overlap */
    type_flic_header *picture;
    void *bitmap;                /* draws to it instead of the screen */
    void (*clear)(struct type_icon_row *row);
} type_icon_row;

/* another player on the races screen; never saved */
typedef struct {
    int16_t player;
    int16_t picture;
    uint8_t empty;
    uint8_t eliminated;
    type_icon_row spies;
    int16_t spyMission;          /* the state of the mission buttons, from 1 */
    int16_t relationY;
    int16_t relationField;
    int16_t spyField;            /* or the field of the race when a race is chosen */
    const char *relationName;
    const char *name;
    type_flic_header *portrait;
    type_flic_header *markerPicture;
    type_flic_header *eliminatedPicture;
    type_flic_header *missionButtons[3];
} type_race_panel;

/* a list of text groups shown in pages; never saved, so it has real pointers */
typedef struct {
    int16_t x;
    int16_t y;
    int16_t width;
    uint16_t bottom;
    const int16_t *rowY;         /* of the items; [numItems] = the height of the group */
    const int16_t *fieldTop;
    const int16_t *fieldBottom;
    uint8_t spacing;
    uint8_t numGroups;
    type_text_group *groups;
    type_text_group *firstShown;
    uint8_t numPages;
    uint8_t page;                /* from 1 */
    uint8_t titleFont;
    uint8_t itemFont;
    void (*drawItem)(int16_t x, int16_t y, uint8_t item);
    uint8_t itemIndent;
    uint8_t lineColor;           /* of the arrow to the selected item, 0 = no arrow */
    const void *hoverColors;
    const void *colors[5];
} type_text_list;
typedef char type_net_combat_order_size_check[(sizeof(type_net_combat_order) == 16) ? 1 : -1];
typedef char type_net_slot_size_check[(sizeof(type_net_slot) == 5) ? 1 : -1];
typedef char type_net_two_players_size_check[(sizeof(type_net_two_players) == 0x1DA2) ? 1 : -1];
typedef char type_net_host_info_size_check[(sizeof(type_net_host_info) == 0x60) ? 1 : -1];
typedef char type_net_event_size_check[(sizeof(type_net_event) == 19) ? 1 : -1];
typedef char type_pcx_header_size_check[(sizeof(type_pcx_header) == 128) ? 1 : -1];
