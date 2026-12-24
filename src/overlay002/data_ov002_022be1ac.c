/* data_ov002_022be1ac: the effects that start by themselves, for a card elsewhere (hand,
 * Graveyard). Sorted by card number; func_ov002_02257464 searches it. */
#include "game/ov002_card_tables.h"

extern CardFunction func_ov002_021e7748;
extern CardFunction func_ov002_021e8a18;
extern CardFunction func_ov002_021e99a4;
extern CardFunction func_ov002_021e9a44;
extern CardFunction func_ov002_021e9ac4;
extern CardFunction func_ov002_021eb704;
extern CardFunction func_ov002_021eb964;
extern CardFunction func_ov002_021ec1a4;
extern CardFunction func_ov002_021ec38c;
extern CardFunction func_ov002_021ec82c;
extern CardFunction func_ov002_021f162c;
extern CardFunction func_ov002_021f49d0;
extern CardFunction func_ov002_021f4a84;
extern CardFunction func_ov002_021f4cd4;
extern CardFunction Ov002_StartAxeOfDespair;
extern CardFunction func_ov002_021f4df4;
extern CardFunction func_ov002_021f4ed0;
extern CardFunction func_ov002_021f5058;
extern CardFunction func_ov002_021f5824;
extern CardFunction Ov002_StartParasiteParacide;
extern CardFunction func_ov002_021f634c;
extern CardFunction func_ov002_021f64e8;
extern CardFunction func_ov002_021f6704;
extern CardFunction func_ov002_021f72e0;
extern CardFunction func_ov002_021f7fe0;
extern CardFunction Ov002_StartHelpoemer;
extern CardFunction func_ov002_021f84ec;
extern CardFunction func_ov002_021f85c4;
extern CardFunction Ov002_StartManticoreOfDarkness;
extern CardFunction func_ov002_021f93a0;
extern CardFunction func_ov002_021f980c;
extern CardFunction Ov002_StartKingOfTheSkullServants;
extern CardFunction Ov002_StartForestGuardGreenBaboon;
extern CardFunction func_ov002_021fab74;
extern CardFunction func_ov002_021facbc;
extern CardFunction Ov002_StartDandylion;
extern CardFunction func_ov002_021fb488;
extern CardFunction func_ov002_021fb5b4;
extern CardFunction Ov002_StartDestinyHeroDasher;
extern CardFunction func_ov002_021fbec8;
extern CardFunction func_ov002_021ff3bc;
extern CardFunction func_ov002_021ff500;
extern CardFunction Ov002_CanActivateKuriboh;
extern CardFunction func_ov002_021ff690;
extern CardFunction Ov002_CanActivateAxeOfDespair;
extern CardFunction func_ov002_022000e4;
extern CardFunction func_ov002_022003c4;
extern CardFunction func_ov002_02200748;
extern CardFunction func_ov002_02200908;
extern CardFunction Ov002_CanActivateLastWill;
extern CardFunction func_ov002_02202680;
extern CardFunction func_ov002_02202840;
extern CardFunction func_ov002_02202c8c;
extern CardFunction Ov002_CanActivateDimensionhole;
extern CardFunction func_ov002_02203074;
extern CardFunction func_ov002_02203580;
extern CardFunction Ov002_CanActivateDarkNecrofear;
extern CardFunction func_ov002_02203aec;
extern CardFunction func_ov002_02204b08;
extern CardFunction Ov002_CanActivateHelpoemer;
extern CardFunction func_ov002_02205508;
extern CardFunction func_ov002_02205548;
extern CardFunction func_ov002_02205b30;
extern CardFunction Ov002_CanActivateDifferentDimensionGate;
extern CardFunction func_ov002_02206da0;
extern CardFunction func_ov002_02207144;
extern CardFunction Ov002_CanActivateManticoreOfDarkness;
extern CardFunction func_ov002_02207f24;
extern CardFunction func_ov002_022083b4;
extern CardFunction Ov002_CanActivateKingOfTheSwamp;
extern CardFunction func_ov002_022096e4;
extern CardFunction Ov002_CanActivateNecklaceOfCommand;
extern CardFunction func_ov002_0220a6bc;
extern CardFunction func_ov002_0220a744;
extern CardFunction func_ov002_0220ae74;
extern CardFunction func_ov002_0220b120;
extern CardFunction Ov002_CanActivateDivineSwordPhoenixBlade;
extern CardFunction func_ov002_0220b740;
extern CardFunction Ov002_CanActivateOxygeddon;
extern CardFunction Ov002_CanActivateTreebornFrog;
extern CardFunction func_ov002_0220cff8;
extern CardFunction Ov002_CanActivateDestinyHeroFearMonger;
extern CardFunction func_ov002_0220e254;
extern CardFunction func_ov002_0220e3c8;
extern CardFunction func_ov002_0220e74c;
extern CardFunction func_ov002_0220e75c;
extern CardFunction func_ov002_02210104;
extern CardFunction func_ov002_022101c4;
extern CardFunction func_ov002_0221074c;
extern CardFunction func_ov002_02210810;
extern CardFunction func_ov002_022112f8;
extern CardFunction Ov002_ResolveKuriboh;
extern CardFunction func_ov002_02211708;
extern CardFunction func_ov002_022117e0;
extern CardFunction Ov002_ResolvePenguinKnight;
extern CardFunction func_ov002_02211b38;
extern CardFunction func_ov002_02211b64;
extern CardFunction func_ov002_022125e8;
extern CardFunction func_ov002_022128a4;
extern CardFunction func_ov002_02212b58;
extern CardFunction func_ov002_022145ec;
extern CardFunction func_ov002_02214720;
extern CardFunction Ov002_ResolveParasiteParacide;
extern CardFunction func_ov002_02215344;
extern CardFunction func_ov002_02216424;
extern CardFunction func_ov002_02216dd0;
extern CardFunction func_ov002_02216fb8;
extern CardFunction Ov002_ResolveTheUnhappyMaiden;
extern CardFunction Ov002_ResolveLastWill;
extern CardFunction func_ov002_02218068;
extern CardFunction func_ov002_022183b8;
extern CardFunction func_ov002_02218740;
extern CardFunction Ov002_ResolveKryuel;
extern CardFunction Ov002_ResolveTwinHeadedBehemoth;
extern CardFunction Ov002_ResolveRevivalJam;
extern CardFunction func_ov002_0221baa4;
extern CardFunction func_ov002_0221bbd8;
extern CardFunction Ov002_ResolveReturnOfTheDoomed;
extern CardFunction func_ov002_0221c9a4;
extern CardFunction func_ov002_0221d288;
extern CardFunction Ov002_ResolveDimensionhole;
extern CardFunction func_ov002_0221da74;
extern CardFunction func_ov002_0221e6c0;
extern CardFunction func_ov002_0221eb58;
extern CardFunction Ov002_ResolveMarieTheFallenOne;
extern CardFunction Ov002_ResolveDarkNecrofear;
extern CardFunction func_ov002_02220f00;
extern CardFunction func_ov002_0222118c;
extern CardFunction func_ov002_02221348;
extern CardFunction Ov002_ResolveSuperRejuvenation;
extern CardFunction func_ov002_022222d8;
extern CardFunction Ov002_ResolveAgido;
extern CardFunction func_ov002_02222aac;
extern CardFunction func_ov002_02223b74;
extern CardFunction func_ov002_022245d8;
extern CardFunction Ov002_ResolveDarkCoffin;
extern CardFunction Ov002_ResolveHelpoemer;
extern CardFunction func_ov002_02225704;
extern CardFunction func_ov002_02226574;
extern CardFunction func_ov002_02227b40;
extern CardFunction func_ov002_022286ec;
extern CardFunction func_ov002_022287c4;
extern CardFunction func_ov002_02228a9c;
extern CardFunction Ov002_ResolveDifferentDimensionGate;
extern CardFunction func_ov002_02229a40;
extern CardFunction func_ov002_02229a88;
extern CardFunction func_ov002_0222a688;
extern CardFunction func_ov002_0222bf50;
extern CardFunction func_ov002_0222cee4;
extern CardFunction func_ov002_0222cfbc;
extern CardFunction func_ov002_0222d1a0;
extern CardFunction func_ov002_0222d464;
extern CardFunction func_ov002_0222d5d8;
extern CardFunction func_ov002_0222e720;
extern CardFunction func_ov002_0222e868;
extern CardFunction func_ov002_0222ec50;
extern CardFunction Ov002_ResolveNecklaceOfCommand;
extern CardFunction func_ov002_02230cdc;
extern CardFunction func_ov002_022319f4;
extern CardFunction Ov002_ResolveForestGuardGreenBaboon;
extern CardFunction func_ov002_02232b60;
extern CardFunction Ov002_ResolveOjamagic;
extern CardFunction func_ov002_022344c8;
extern CardFunction func_ov002_02234650;
extern CardFunction Ov002_ResolveMagicalBlast;
extern CardFunction func_ov002_02235690;
extern CardFunction Ov002_ResolveTreebornFrog;
extern CardFunction func_ov002_02237e94;
extern CardFunction Ov002_ResolveDestinyHeroDasher;
extern CardFunction func_ov002_02239700;
extern CardFunction func_ov002_0223b228;
extern CardFunction func_ov002_0223f684;
extern CardFunction func_ov002_0223fa20;
extern CardFunction func_ov002_02240cec;
extern CardFunction func_ov002_022414ec;
extern CardFunction func_ov002_022418a0;
extern CardFunction func_ov002_02241fec;
extern CardFunction func_ov002_0224345c;
extern CardFunction func_ov002_0224375c;
extern CardFunction Ov002_ChooseFlint;
extern CardFunction func_ov002_022442e4;
extern CardFunction Ov002_ChooseWaterDragon;
extern CardFunction func_ov002_022447f4;
extern CardFunction func_ov002_02244fc4;
extern CardFunction func_ov002_0225745c;

const CardEffect data_ov002_022be1ac[193] = {
    { 0x0fd6, func_ov002_022112f8, 0, 0, 0, 0 },
    { 0x0fe0, Ov002_ResolveKuriboh, 0, Ov002_CanActivateKuriboh, func_ov002_021f4cd4, 0 },
    { 0x106d, Ov002_ResolvePenguinKnight, 0, 0, 0, 0 },
    { 0x10d6, func_ov002_02211b38, 0, Ov002_CanActivateAxeOfDespair, Ov002_StartAxeOfDespair, 0 },
    { 0x10dd, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x10df, func_ov002_02211b38, 0, 0, func_ov002_021f4df4, 0 },
    { 0x10e0, func_ov002_02211b38, 0, 0, 0, 0 },
    { 0x10e7, func_ov002_02211b38, 0, 0, func_ov002_021f4df4, 0 },
    { 0x114f, func_ov002_022125e8, 0, func_ov002_021ff690, func_ov002_021f4cd4, 0 },
    { 0x1174, func_ov002_022128a4, 0, 0, func_ov002_021f4ed0, 0 },
    { 0x1175, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1181, func_ov002_02228a9c, 0, 0, func_ov002_021f5058, 0 },
    { 0x1185, func_ov002_02211b38, 0, 0, 0, 0 },
    { 0x11bc, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x11e4, func_ov002_022112f8, 0, 0, 0, 0 },
    { 0x1294, func_ov002_02214720, 0, func_ov002_021ff500, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x12a1, Ov002_ResolveParasiteParacide, 0, 0, Ov002_StartParasiteParacide, 0 },
    { 0x12a2, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x12a4, func_ov002_02210810, 0, func_ov002_022000e4, func_ov002_021f980c, 0 },
    { 0x1309, func_ov002_02211b38, 0, 0, 0, 0 },
    { 0x130b, Ov002_ResolveTheUnhappyMaiden, 0, 0, 0, 0 },
    { 0x1315, Ov002_ResolveLastWill, 0, Ov002_CanActivateLastWill, 0, 0 },
    { 0x1333, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x1335, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x1339, func_ov002_022183b8, 0, 0, 0, 0 },
    { 0x133a, func_ov002_022183b8, 0, 0, 0, 0 },
    { 0x133b, func_ov002_02218740, 0, 0, func_ov002_021f4ed0, func_ov002_022418a0 },
    { 0x133c, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x133e, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x133f, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x1342, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x139d, func_ov002_022145ec, 0, 0, func_ov002_021f634c, 0 },
    { 0x139e, Ov002_ResolveKryuel, func_ov002_021e7748, 0, 0, func_ov002_0223f684 },
    { 0x13a1, func_ov002_0221d288, 0, 0, 0, 0 },
    { 0x13a6, Ov002_ResolveTwinHeadedBehemoth, 0, func_ov002_02202680, 0, 0 },
    { 0x13ad, func_ov002_02227b40, func_ov002_021ec38c, 0, 0, 0 },
    { 0x13b0, func_ov002_02227b40, func_ov002_021ec38c, 0, 0, 0 },
    { 0x13b4, func_ov002_02227b40, func_ov002_021ec38c, 0, 0, 0 },
    { 0x13c7, Ov002_ResolveRevivalJam, 0, func_ov002_02202840, func_ov002_021f64e8, 0 },
    { 0x13e3, func_ov002_0221baa4, func_ov002_021e8a18, 0, func_ov002_021facbc, func_ov002_0223f684 },
    { 0x13e9, func_ov002_0221bbd8, func_ov002_021e8a18, 0, 0, func_ov002_0223f684 },
    { 0x13f5, Ov002_ResolveReturnOfTheDoomed, 0, func_ov002_021ff500, 0, 0 },
    { 0x140c, Ov002_ResolveDimensionhole, 0, Ov002_CanActivateDimensionhole, 0, 0 },
    { 0x1415, func_ov002_0221da74, 0, func_ov002_02203074, 0, func_ov002_02241fec },
    { 0x1435, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1445, func_ov002_0221e6c0, 0, 0, func_ov002_021facbc, 0 },
    { 0x1449, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x144c, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x1452, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x1457, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x1459, Ov002_ResolveMarieTheFallenOne, 0, 0, 0, 0 },
    { 0x1466, Ov002_ResolveDarkNecrofear, func_ov002_021e8a18, Ov002_CanActivateDarkNecrofear, 0, func_ov002_0223f684 },
    { 0x1467, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x14ab, func_ov002_02221348, 0, func_ov002_022003c4, func_ov002_021f4df4, 0 },
    { 0x14ba, func_ov002_02218068, 0, func_ov002_02205508, 0, 0 },
    { 0x14dd, func_ov002_02218068, 0, 0, func_ov002_021f72e0, 0 },
    { 0x14e2, Ov002_ResolveSuperRejuvenation, 0, 0, 0, 0 },
    { 0x14e7, func_ov002_022222d8, 0, func_ov002_02203aec, 0, func_ov002_022414ec },
    { 0x14e9, func_ov002_02212b58, func_ov002_021e9a44, 0, 0, func_ov002_0223f684 },
    { 0x14f3, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x14f6, Ov002_ResolveAgido, 0, 0, func_ov002_021f72e0, 0 },
    { 0x14fd, func_ov002_02222aac, 0, 0, 0, 0 },
    { 0x1511, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x1522, func_ov002_02223b74, 0, func_ov002_02204b08, 0, 0 },
    { 0x152f, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x1543, func_ov002_022245d8, 0, 0, 0, 0 },
    { 0x1544, Ov002_ResolveDarkCoffin, 0, 0, 0, 0 },
    { 0x156b, func_ov002_022287c4, 0, func_ov002_02204b08, 0, 0 },
    { 0x156c, func_ov002_0220e74c, func_ov002_021e99a4, 0, 0, func_ov002_0223f684 },
    { 0x156d, func_ov002_02214720, 0, 0, func_ov002_021f7fe0, func_ov002_0223fa20 },
    { 0x1571, Ov002_ResolveHelpoemer, 0, Ov002_CanActivateHelpoemer, Ov002_StartHelpoemer, 0 },
    { 0x158a, func_ov002_022101c4, 0, func_ov002_02205548, func_ov002_021f84ec, 0 },
    { 0x1591, func_ov002_02225704, 0, 0, 0, 0 },
    { 0x1594, func_ov002_02220f00, 0, 0, func_ov002_021f4cd4, 0 },
    { 0x15b8, func_ov002_02226574, 0, func_ov002_02205b30, 0, 0 },
    { 0x15b9, func_ov002_022112f8, 0, 0, 0, 0 },
    { 0x1612, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x1616, func_ov002_0222d1a0, 0, 0, 0, func_ov002_0224345c },
    { 0x163f, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1642, func_ov002_02211b64, 0, 0, func_ov002_021f72e0, 0 },
    { 0x164f, func_ov002_022286ec, 0, 0, 0, 0 },
    { 0x1653, func_ov002_022287c4, 0, 0, 0, 0 },
    { 0x1655, func_ov002_022287c4, 0, 0, 0, 0 },
    { 0x165c, func_ov002_02228a9c, 0, 0, func_ov002_021f4a84, 0 },
    { 0x1668, Ov002_ResolveDifferentDimensionGate, 0, Ov002_CanActivateDifferentDimensionGate, 0, 0 },
    { 0x1687, func_ov002_02229a40, 0, 0, 0, 0 },
    { 0x168f, func_ov002_02229a88, 0, func_ov002_02206da0, func_ov002_021f84ec, func_ov002_0224375c },
    { 0x16b9, func_ov002_02226574, 0, func_ov002_02205b30, 0, 0 },
    { 0x16be, func_ov002_0222a688, 0, func_ov002_02207144, func_ov002_021f85c4, 0 },
    { 0x16c7, func_ov002_0220e75c, func_ov002_021eb704, 0, 0, 0 },
    { 0x16c8, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x16cc, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x16f5, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x16f6, func_ov002_02210810, 0, func_ov002_022000e4, func_ov002_021f980c, 0 },
    { 0x16f9, func_ov002_022287c4, 0, Ov002_CanActivateManticoreOfDarkness, Ov002_StartManticoreOfDarkness, 0 },
    { 0x16fe, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x172f, func_ov002_0222bf50, 0, 0, 0, 0 },
    { 0x174e, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1774, func_ov002_0222cee4, 0, func_ov002_022083b4, func_ov002_021f84ec, 0 },
    { 0x1775, func_ov002_02228a9c, 0, func_ov002_0220b120, func_ov002_021f49d0, 0 },
    { 0x1793, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1794, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1796, func_ov002_0222d464, 0, 0, 0, 0 },
    { 0x1799, func_ov002_0222d5d8, 0, 0, 0, 0 },
    { 0x179a, func_ov002_02211708, 0, 0, 0, func_ov002_0223fa20 },
    { 0x179c, func_ov002_02216fb8, 0, Ov002_CanActivateKingOfTheSwamp, func_ov002_021f4cd4, 0 },
    { 0x17a5, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x17c3, func_ov002_0222e868, 0, 0, 0, 0 },
    { 0x17c5, func_ov002_02211b64, 0, 0, func_ov002_021f93a0, 0 },
    { 0x17c9, func_ov002_02211b64, 0, func_ov002_021ff3bc, func_ov002_021f4df4, 0 },
    { 0x17cc, func_ov002_0222ec50, 0, func_ov002_021ff3bc, func_ov002_021facbc, 0 },
    { 0x17d6, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x17de, func_ov002_022287c4, 0, func_ov002_02204b08, 0, 0 },
    { 0x17e5, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x17e6, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x1828, func_ov002_02229a40, 0, 0, 0, 0 },
    { 0x1836, func_ov002_022287c4, 0, func_ov002_022096e4, 0, 0 },
    { 0x183d, func_ov002_0222e720, 0, 0, func_ov002_021f634c, 0 },
    { 0x1841, Ov002_ResolveNecklaceOfCommand, 0, Ov002_CanActivateNecklaceOfCommand, func_ov002_021f5824, 0 },
    { 0x1842, func_ov002_0221baa4, func_ov002_021e8a18, 0, 0, Ov002_ChooseFlint },
    { 0x185c, func_ov002_022287c4, 0, func_ov002_02204b08, 0, 0 },
    { 0x1867, func_ov002_02230cdc, 0, 0, func_ov002_021f634c, 0 },
    { 0x1869, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x188f, func_ov002_022319f4, 0, func_ov002_02202840, func_ov002_021f64e8, 0 },
    { 0x18aa, func_ov002_02220f00, 0, 0, 0, 0 },
    { 0x18b7, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x18bc, func_ov002_0222a688, 0, func_ov002_0220a6bc, func_ov002_021f85c4, 0 },
    { 0x18c5, func_ov002_022287c4, 0, func_ov002_0220a744, Ov002_StartKingOfTheSkullServants, 0 },
    { 0x18d1, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x18ec, Ov002_ResolveForestGuardGreenBaboon, 0, 0, Ov002_StartForestGuardGreenBaboon, 0 },
    { 0x18f4, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x18f7, func_ov002_02211708, 0, 0, 0, func_ov002_022442e4 },
    { 0x190a, func_ov002_02232b60, 0, func_ov002_0220ae74, func_ov002_021facbc, 0 },
    { 0x1914, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1919, func_ov002_022125e8, 0, func_ov002_021ff690, func_ov002_021f4a84, 0 },
    { 0x191a, func_ov002_0221074c, 0, func_ov002_02202c8c, func_ov002_021f4a84, 0 },
    { 0x1939, func_ov002_02218068, 0, 0, func_ov002_021f634c, 0 },
    { 0x193a, func_ov002_02228a9c, 0, Ov002_CanActivateDivineSwordPhoenixBlade, func_ov002_021fab74, 0 },
    { 0x1946, Ov002_ResolveOjamagic, 0, 0, 0, 0 },
    { 0x194a, func_ov002_02210104, 0, func_ov002_0220b740, 0, 0 },
    { 0x1950, func_ov002_02210104, 0, Ov002_CanActivateOxygeddon, 0, 0 },
    { 0x1951, func_ov002_0222cfbc, 0, 0, func_ov002_021facbc, Ov002_ChooseWaterDragon },
    { 0x1965, func_ov002_022287c4, 0, 0, 0, 0 },
    { 0x1966, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1968, func_ov002_022344c8, 0, 0, 0, 0 },
    { 0x1969, func_ov002_02234650, func_ov002_021f162c, func_ov002_0225745c, 0, func_ov002_022447f4 },
    { 0x196a, func_ov002_022112f8, 0, 0, 0, 0 },
    { 0x197d, func_ov002_0222ec50, 0, 0, func_ov002_021facbc, 0 },
    { 0x1984, Ov002_ResolveMagicalBlast, 0, 0, func_ov002_021f4a84, 0 },
    { 0x19b0, func_ov002_0222118c, func_ov002_021eb704, 0, 0, 0 },
    { 0x19c5, func_ov002_022112f8, 0, 0, func_ov002_021f634c, 0 },
    { 0x19cb, Ov002_ResolveTreebornFrog, 0, Ov002_CanActivateTreebornFrog, func_ov002_021f5058, 0 },
    { 0x19d2, func_ov002_022287c4, 0, 0, 0, 0 },
    { 0x19f7, func_ov002_022287c4, 0, func_ov002_022096e4, 0, 0 },
    { 0x19f8, func_ov002_022287c4, 0, func_ov002_022096e4, 0, 0 },
    { 0x19fe, func_ov002_0221c9a4, 0, 0, Ov002_StartDandylion, 0 },
    { 0x1a02, func_ov002_02226574, 0, func_ov002_02205b30, 0, 0 },
    { 0x1a07, func_ov002_0221074c, 0, 0, func_ov002_021f4a84, 0 },
    { 0x1a0c, func_ov002_02211b64, 0, func_ov002_02207f24, 0, 0 },
    { 0x1a24, func_ov002_022101c4, 0, func_ov002_02200908, func_ov002_021fb488, 0 },
    { 0x1a25, func_ov002_022101c4, 0, func_ov002_02200908, func_ov002_021fb488, 0 },
    { 0x1a28, func_ov002_02237e94, 0, 0, func_ov002_021fb5b4, 0 },
    { 0x1a5d, func_ov002_02210810, 0, func_ov002_022000e4, func_ov002_021f980c, 0 },
    { 0x1a60, func_ov002_02215344, func_ov002_021ec82c, func_ov002_0220cff8, func_ov002_021f4cd4, 0 },
    { 0x1a61, Ov002_ResolveDestinyHeroDasher, 0, func_ov002_02207144, Ov002_StartDestinyHeroDasher, 0 },
    { 0x1a62, func_ov002_0221c9a4, 0, func_ov002_022096e4, func_ov002_021f4a84, 0 },
    { 0x1a64, func_ov002_02214720, 0, Ov002_CanActivateDestinyHeroFearMonger, 0, func_ov002_0223fa20 },
    { 0x1a7a, func_ov002_02226574, 0, func_ov002_02205b30, 0, 0 },
    { 0x1a7d, func_ov002_02235690, 0, func_ov002_021ff690, 0, 0 },
    { 0x1a8e, func_ov002_0222d5d8, 0, 0, 0, 0 },
    { 0x1a8f, func_ov002_02218068, 0, func_ov002_021ff690, func_ov002_021f72e0, 0 },
    { 0x1a90, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1a94, func_ov002_02239700, func_ov002_021ec38c, 0, 0, 0 },
    { 0x1a9f, func_ov002_022287c4, 0, func_ov002_022096e4, 0, 0 },
    { 0x1aa9, func_ov002_02211708, 0, func_ov002_021ff500, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x1aba, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1b18, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1b19, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1b25, func_ov002_02218068, 0, func_ov002_0220e254, func_ov002_021fbec8, 0 },
    { 0x1b2c, func_ov002_0223b228, 0, func_ov002_0220e3c8, func_ov002_021fbec8, func_ov002_02244fc4 },
    { 0x1b2d, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1b3e, func_ov002_0220e74c, func_ov002_021e99a4, 0, 0, func_ov002_0223f684 },
    { 0x1b3f, func_ov002_0220e74c, func_ov002_021eb964, 0, 0, func_ov002_0223f684 },
    { 0x1b41, func_ov002_02216dd0, func_ov002_021ec1a4, 0, func_ov002_021f4cd4, func_ov002_0223f684 },
    { 0x1b42, func_ov002_02216dd0, func_ov002_021ec1a4, 0, func_ov002_021f4cd4, func_ov002_0223f684 },
    { 0x1b43, func_ov002_02216dd0, func_ov002_021ec1a4, 0, func_ov002_021f4cd4, func_ov002_0223f684 },
    { 0x1b44, func_ov002_02216424, 0, func_ov002_02200748, func_ov002_021f4cd4, func_ov002_02240cec },
    { 0x1b45, func_ov002_0220e75c, func_ov002_021e9ac4, 0, 0, 0 },
    { 0x1b46, func_ov002_0220e75c, func_ov002_021e9ac4, 0, 0, 0 },
    { 0x1b47, func_ov002_0220e75c, func_ov002_021e9ac4, 0, 0, 0 },
    { 0x1b48, func_ov002_0220e75c, func_ov002_021e9ac4, 0, 0, 0 },
    { 0x1b49, func_ov002_0220e75c, func_ov002_021e9ac4, 0, 0, 0 },
    { 0x1b4a, func_ov002_0220e75c, func_ov002_021e9ac4, 0, 0, 0 },
};
