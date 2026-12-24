/* data_ov002_022bf3c4: the effects that the player starts.
 * Sorted by card number; func_ov002_02257464 searches it. */
#include "game/ov002_card_tables.h"

extern CardFunction func_ov002_021e76b4;
extern CardFunction func_ov002_021e7748;
extern CardFunction func_ov002_021e7868;
extern CardFunction func_ov002_021e8a18;
extern CardFunction func_ov002_021e8a58;
extern CardFunction func_ov002_021e8fcc;
extern CardFunction func_ov002_021e96a0;
extern CardFunction func_ov002_021e97bc;
extern CardFunction func_ov002_021e99a4;
extern CardFunction func_ov002_021e9a44;
extern CardFunction func_ov002_021e9ac4;
extern CardFunction func_ov002_021ea390;
extern CardFunction func_ov002_021eb300;
extern CardFunction func_ov002_021eb530;
extern CardFunction func_ov002_021eb964;
extern CardFunction func_ov002_021ebd5c;
extern CardFunction func_ov002_021ebe88;
extern CardFunction func_ov002_021ebf40;
extern CardFunction Ov002_FitsSlotWoodlandSprite;
extern CardFunction func_ov002_021ec1a4;
extern CardFunction func_ov002_021ec520;
extern CardFunction func_ov002_021ed1f8;
extern CardFunction func_ov002_021ed4c0;
extern CardFunction Ov002_FitsSlotSkullLair;
extern CardFunction func_ov002_021edf2c;
extern CardFunction func_ov002_021ee23c;
extern CardFunction func_ov002_021eea90;
extern CardFunction Ov002_FitsSlotXYDragonCannon;
extern CardFunction Ov002_FitsSlotYZTankDragon;
extern CardFunction func_ov002_021eed74;
extern CardFunction Ov002_FitsSlotExiledForce;
extern CardFunction func_ov002_021ef6f4;
extern CardFunction func_ov002_021ef844;
extern CardFunction func_ov002_021ef9c4;
extern CardFunction func_ov002_021efcf4;
extern CardFunction func_ov002_021efd38;
extern CardFunction func_ov002_021f00fc;
extern CardFunction func_ov002_021f02b0;
extern CardFunction Ov002_FitsSlotArmedDragonLV5;
extern CardFunction func_ov002_021f06cc;
extern CardFunction func_ov002_021f0a54;
extern CardFunction func_ov002_021f1170;
extern CardFunction func_ov002_021f126c;
extern CardFunction Ov002_FitsSlotShiftingShadows;
extern CardFunction func_ov002_021f15a8;
extern CardFunction func_ov002_021f162c;
extern CardFunction func_ov002_021f16d4;
extern CardFunction func_ov002_021f175c;
extern CardFunction func_ov002_021f1898;
extern CardFunction func_ov002_021f1bac;
extern CardFunction func_ov002_021f208c;
extern CardFunction Ov002_FitsSlotElementalHeroTempest;
extern CardFunction func_ov002_021f27b4;
extern CardFunction func_ov002_021f2ac8;
extern CardFunction func_ov002_021f3000;
extern CardFunction func_ov002_021f49d0;
extern CardFunction func_ov002_021f4a00;
extern CardFunction func_ov002_021f4a4c;
extern CardFunction Ov002_StartTheLittleSwordsmanOfAile;
extern CardFunction func_ov002_021f4e70;
extern CardFunction func_ov002_021f5180;
extern CardFunction func_ov002_021f526c;
extern CardFunction func_ov002_021f52f0;
extern CardFunction func_ov002_021f5824;
extern CardFunction func_ov002_021f60fc;
extern CardFunction func_ov002_021f6378;
extern CardFunction Ov002_StartInjectionFairyLily;
extern CardFunction func_ov002_021f63e0;
extern CardFunction Ov002_StartTypeZeroMagicCrusher;
extern CardFunction func_ov002_021f6704;
extern CardFunction func_ov002_021f6754;
extern CardFunction Ov002_StartCathedralOfNobles;
extern CardFunction Ov002_StartJowgenTheSpiritualist;
extern CardFunction func_ov002_021f699c;
extern CardFunction Ov002_StartSkullLair;
extern CardFunction func_ov002_021f77e4;
extern CardFunction func_ov002_021f81a4;
extern CardFunction Ov002_StartWaveMotionCannon;
extern CardFunction func_ov002_021f8214;
extern CardFunction Ov002_StartPitchBlackPowerStone;
extern CardFunction func_ov002_021f8490;
extern CardFunction func_ov002_021f84c8;
extern CardFunction func_ov002_021f8530;
extern CardFunction Ov002_StartStrikeNinja;
extern CardFunction func_ov002_021f85f8;
extern CardFunction func_ov002_021f8cf0;
extern CardFunction func_ov002_021f8d10;
extern CardFunction func_ov002_021f8fc0;
extern CardFunction func_ov002_021f96d8;
extern CardFunction func_ov002_021f97e8;
extern CardFunction func_ov002_021f9910;
extern CardFunction func_ov002_021f9978;
extern CardFunction Ov002_StartHandOfNephthys;
extern CardFunction func_ov002_021f9dac;
extern CardFunction func_ov002_021f9eb4;
extern CardFunction func_ov002_021fa310;
extern CardFunction func_ov002_021fa5e8;
extern CardFunction func_ov002_021faab4;
extern CardFunction func_ov002_021fab74;
extern CardFunction func_ov002_021fae4c;
extern CardFunction func_ov002_021faf44;
extern CardFunction Ov002_StartMausoleumOfTheEmperor;
extern CardFunction Ov002_StartMiracleJurassicEgg;
extern CardFunction func_ov002_021ff320;
extern CardFunction func_ov002_021ff354;
extern CardFunction func_ov002_021ff400;
extern CardFunction func_ov002_021ff46c;
extern CardFunction func_ov002_021ff500;
extern CardFunction func_ov002_021ff668;
extern CardFunction Ov002_CanActivateTheLittleSwordsmanOfAile;
extern CardFunction func_ov002_021ff7d8;
extern CardFunction func_ov002_021ff91c;
extern CardFunction Ov002_CanActivateMagicalLabyrinth;
extern CardFunction func_ov002_021fffa8;
extern CardFunction Ov002_CanActivateGearGolemTheMovingFortress;
extern CardFunction Ov002_CanActivateUltimateOffering;
extern CardFunction func_ov002_02200908;
extern CardFunction Ov002_CanActivateValkyrionTheMagnaWarrior;
extern CardFunction Ov002_CanActivateInjectionFairyLily;
extern CardFunction func_ov002_02202bec;
extern CardFunction func_ov002_02203290;
extern CardFunction func_ov002_022033cc;
extern CardFunction func_ov002_02203580;
extern CardFunction func_ov002_02203648;
extern CardFunction Ov002_CanActivateCathedralOfNobles;
extern CardFunction Ov002_CanActivateJowgenTheSpiritualist;
extern CardFunction func_ov002_02203a40;
extern CardFunction func_ov002_02203b8c;
extern CardFunction Ov002_CanActivateSoulDemolition;
extern CardFunction func_ov002_02204168;
extern CardFunction func_ov002_02204290;
extern CardFunction func_ov002_02204330;
extern CardFunction Ov002_CanActivateTheDragonsBead;
extern CardFunction func_ov002_02204768;
extern CardFunction Ov002_CanActivateRoyalOppression;
extern CardFunction func_ov002_02204bdc;
extern CardFunction func_ov002_02204c1c;
extern CardFunction Ov002_CanActivateCallOfTheMummy;
extern CardFunction Ov002_CanActivateExarionUniverse;
extern CardFunction Ov002_CanActivateToonDefense;
extern CardFunction Ov002_CanActivateCardShuffle;
extern CardFunction func_ov002_022059d8;
extern CardFunction func_ov002_02205bbc;
extern CardFunction func_ov002_02205ca0;
extern CardFunction func_ov002_02205d20;
extern CardFunction func_ov002_02205d70;
extern CardFunction func_ov002_02205e08;
extern CardFunction Ov002_CanActivateFrontlineBase;
extern CardFunction Ov002_CanActivateWaveMotionCannon;
extern CardFunction func_ov002_02206380;
extern CardFunction func_ov002_02206454;
extern CardFunction Ov002_CanActivateRoyalMagicalLibrary;
extern CardFunction Ov002_CanActivateTribeInfectingVirus;
extern CardFunction Ov002_CanActivatePitchBlackPowerStone;
extern CardFunction func_ov002_02206a98;
extern CardFunction func_ov002_02207010;
extern CardFunction Ov002_CanActivateStrikeNinja;
extern CardFunction func_ov002_022070e4;
extern CardFunction func_ov002_02207204;
extern CardFunction func_ov002_0220730c;
extern CardFunction func_ov002_022079e4;
extern CardFunction Ov002_CanActivateAbyssSoldier;
extern CardFunction func_ov002_02207e94;
extern CardFunction func_ov002_02207f24;
extern CardFunction func_ov002_02207fb0;
extern CardFunction func_ov002_0220803c;
extern CardFunction func_ov002_02208560;
extern CardFunction Ov002_CanActivateBlueEyesShiningDragon;
extern CardFunction func_ov002_02208ca8;
extern CardFunction Ov002_CanActivateRedEyesBChick;
extern CardFunction func_ov002_02209268;
extern CardFunction func_ov002_02209678;
extern CardFunction Ov002_CanActivateLightenTheLoad;
extern CardFunction Ov002_CanActivateAstralBarrier;
extern CardFunction func_ov002_02209db0;
extern CardFunction Ov002_CanActivateHandOfNephthys;
extern CardFunction func_ov002_02209ea0;
extern CardFunction func_ov002_02209ed4;
extern CardFunction func_ov002_02209f48;
extern CardFunction func_ov002_0220a008;
extern CardFunction Ov002_CanActivateVampireGenesis;
extern CardFunction func_ov002_0220a328;
extern CardFunction func_ov002_0220a480;
extern CardFunction func_ov002_0220a5b8;
extern CardFunction func_ov002_0220a780;
extern CardFunction func_ov002_0220a7b8;
extern CardFunction Ov002_CanActivateShiftingShadows;
extern CardFunction func_ov002_0220aa64;
extern CardFunction func_ov002_0220aad0;
extern CardFunction func_ov002_0220ac78;
extern CardFunction Ov002_CanActivateWingedKuribohLV10;
extern CardFunction func_ov002_0220af9c;
extern CardFunction func_ov002_0220b488;
extern CardFunction func_ov002_0220ba30;
extern CardFunction func_ov002_0220c6b8;
extern CardFunction func_ov002_0220c8d0;
extern CardFunction func_ov002_0220c940;
extern CardFunction func_ov002_0220cd70;
extern CardFunction Ov002_CanActivateMausoleumOfTheEmperor;
extern CardFunction Ov002_CanActivateChrysalisDolphin;
extern CardFunction func_ov002_0220d398;
extern CardFunction func_ov002_0220d3cc;
extern CardFunction Ov002_CanActivateMiracleJurassicEgg;
extern CardFunction Ov002_CanActivateSuperConductorTyranno;
extern CardFunction func_ov002_0220db60;
extern CardFunction func_ov002_0220dba4;
extern CardFunction func_ov002_0220e74c;
extern CardFunction func_ov002_0220e75c;
extern CardFunction func_ov002_02210104;
extern CardFunction func_ov002_022101c4;
extern CardFunction func_ov002_0221074c;
extern CardFunction func_ov002_02210810;
extern CardFunction Ov002_ResolveTimeWizard;
extern CardFunction func_ov002_02211a74;
extern CardFunction func_ov002_02211b64;
extern CardFunction func_ov002_02212300;
extern CardFunction func_ov002_02212394;
extern CardFunction func_ov002_02212488;
extern CardFunction Ov002_ResolveGoddessOfWhim;
extern CardFunction func_ov002_02212a54;
extern CardFunction func_ov002_02212b58;
extern CardFunction func_ov002_02212ce8;
extern CardFunction func_ov002_02213f9c;
extern CardFunction func_ov002_022140cc;
extern CardFunction func_ov002_0221454c;
extern CardFunction func_ov002_02214720;
extern CardFunction func_ov002_02216424;
extern CardFunction func_ov002_0221669c;
extern CardFunction Ov002_ResolveUltimateOffering;
extern CardFunction func_ov002_02216dd0;
extern CardFunction func_ov002_02217b30;
extern CardFunction func_ov002_02218068;
extern CardFunction func_ov002_02218764;
extern CardFunction func_ov002_0221af90;
extern CardFunction func_ov002_0221b5ac;
extern CardFunction func_ov002_0221c9a4;
extern CardFunction func_ov002_0221cef4;
extern CardFunction func_ov002_0221d288;
extern CardFunction Ov002_ResolveTypeZeroMagicCrusher;
extern CardFunction func_ov002_0221e2a4;
extern CardFunction func_ov002_0221eb58;
extern CardFunction Ov002_ResolveCathedralOfNobles;
extern CardFunction func_ov002_02220038;
extern CardFunction func_ov002_02220100;
extern CardFunction func_ov002_02220288;
extern CardFunction func_ov002_02220340;
extern CardFunction Ov002_ResolveSkullLair;
extern CardFunction func_ov002_02220f00;
extern CardFunction func_ov002_0222196c;
extern CardFunction func_ov002_02221a38;
extern CardFunction func_ov002_02221e3c;
extern CardFunction Ov002_ResolveTheDragonsBead;
extern CardFunction func_ov002_02222df8;
extern CardFunction Ov002_ResolveRoyalOppression;
extern CardFunction func_ov002_02223d78;
extern CardFunction func_ov002_02223ddc;
extern CardFunction Ov002_ResolveCallOfTheMummy;
extern CardFunction func_ov002_022245d8;
extern CardFunction func_ov002_02224c18;
extern CardFunction func_ov002_02225274;
extern CardFunction Ov002_ResolveCardShuffle;
extern CardFunction func_ov002_02226268;
extern CardFunction func_ov002_02226b4c;
extern CardFunction func_ov002_02226c08;
extern CardFunction Ov002_ResolveRouletteBarrel;
extern CardFunction func_ov002_0222706c;
extern CardFunction Ov002_ResolvePitchBlackPowerStone;
extern CardFunction func_ov002_02229b54;
extern CardFunction Ov002_ResolveArchfiendsOath;
extern CardFunction Ov002_ResolveStrikeNinja;
extern CardFunction func_ov002_0222a7a8;
extern CardFunction func_ov002_0222a960;
extern CardFunction func_ov002_0222b0dc;
extern CardFunction Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd;
extern CardFunction func_ov002_0222c3dc;
extern CardFunction func_ov002_0222c524;
extern CardFunction func_ov002_0222d2f8;
extern CardFunction func_ov002_0222e5e4;
extern CardFunction func_ov002_0222ed1c;
extern CardFunction func_ov002_0222fa9c;
extern CardFunction func_ov002_02230064;
extern CardFunction Ov002_ResolveLightenTheLoad;
extern CardFunction func_ov002_02230f10;
extern CardFunction func_ov002_02230ff4;
extern CardFunction func_ov002_02231094;
extern CardFunction func_ov002_022313c4;
extern CardFunction Ov002_ResolveShiftingShadows;
extern CardFunction func_ov002_0223252c;
extern CardFunction func_ov002_022326fc;
extern CardFunction Ov002_ResolveWingedKuribohLV10;
extern CardFunction Ov002_ResolveSparkBlaster;
extern CardFunction func_ov002_02233f78;
extern CardFunction func_ov002_02235904;
extern CardFunction func_ov002_02236f18;
extern CardFunction Ov002_ResolveDestinyHeroDiamondDude;
extern CardFunction func_ov002_02237ca4;
extern CardFunction Ov002_ResolveMausoleumOfTheEmperor;
extern CardFunction Ov002_ResolveChrysalisDolphin;
extern CardFunction Ov002_ResolveElementalHeroAquaNeos;
extern CardFunction Ov002_ResolveNeoSpacianAquaDolphin;
extern CardFunction func_ov002_02238f90;
extern CardFunction func_ov002_022395e8;
extern CardFunction func_ov002_0223a2e4;
extern CardFunction func_ov002_0223a3b0;
extern CardFunction func_ov002_0223a87c;
extern CardFunction func_ov002_0223bdb8;
extern CardFunction func_ov002_0223be40;
extern CardFunction func_ov002_0223f684;
extern CardFunction func_ov002_0223fa20;
extern CardFunction func_ov002_0223fd54;
extern CardFunction func_ov002_0223fdb4;
extern CardFunction func_ov002_02241400;
extern CardFunction func_ov002_02241a14;
extern CardFunction func_ov002_02241bf8;
extern CardFunction Ov002_ChooseSoulDemolition;
extern CardFunction func_ov002_0224326c;
extern CardFunction Ov002_ChoosePitchBlackPowerStone;
extern CardFunction func_ov002_02244d2c;
extern CardFunction func_ov002_02244e8c;

const CardEffect data_ov002_022bf3c4[224] = {
    { 0x0fb6, Ov002_ResolveTimeWizard, func_ov002_021e96a0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x0fff, func_ov002_02210104, func_ov002_021e8a58, 0, func_ov002_021f52f0, 0 },
    { 0x10ac, func_ov002_02211a74, 0, Ov002_CanActivateTheLittleSwordsmanOfAile, Ov002_StartTheLittleSwordsmanOfAile, 0 },
    { 0x1119, func_ov002_02212300, 0, func_ov002_021ff7d8, func_ov002_021f4e70, func_ov002_0223fd54 },
    { 0x111a, func_ov002_02212300, 0, func_ov002_021ff7d8, func_ov002_021f4e70, func_ov002_0223fd54 },
    { 0x111b, func_ov002_02212300, 0, func_ov002_021ff7d8, func_ov002_021f4e70, func_ov002_0223fd54 },
    { 0x1138, func_ov002_02212394, 0, func_ov002_021ff500, func_ov002_021f49d0, 0 },
    { 0x114a, func_ov002_02212488, 0, func_ov002_021ff400, func_ov002_021f49d0, 0 },
    { 0x1153, Ov002_ResolveGoddessOfWhim, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x11a0, func_ov002_02212a54, 0, func_ov002_021ff91c, func_ov002_021f49d0, 0 },
    { 0x11a6, func_ov002_02210104, 0, func_ov002_021ff668, func_ov002_021f5180, 0 },
    { 0x1232, func_ov002_02218068, 0, Ov002_CanActivateMagicalLabyrinth, func_ov002_021f526c, 0 },
    { 0x1281, func_ov002_022140cc, func_ov002_021e7868, func_ov002_021fffa8, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1284, func_ov002_022140cc, func_ov002_021e7868, func_ov002_021fffa8, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x128d, func_ov002_0221454c, func_ov002_021e7748, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x128e, func_ov002_0220e74c, func_ov002_021eb530, func_ov002_02206454, func_ov002_021f8214, func_ov002_0223f684 },
    { 0x1295, func_ov002_02211a74, 0, Ov002_CanActivateGearGolemTheMovingFortress, func_ov002_021f84c8, 0 },
    { 0x12f3, Ov002_ResolveUltimateOffering, 0, Ov002_CanActivateUltimateOffering, func_ov002_021f60fc, 0 },
    { 0x1337, func_ov002_02211a74, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x1386, func_ov002_0220e75c, func_ov002_021e96a0, func_ov002_02203648, func_ov002_021f6754, 0 },
    { 0x138a, func_ov002_0221af90, 0, Ov002_CanActivateValkyrionTheMagnaWarrior, func_ov002_021f6378, func_ov002_02241bf8 },
    { 0x13a7, func_ov002_0221b5ac, 0, Ov002_CanActivateInjectionFairyLily, Ov002_StartInjectionFairyLily, 0 },
    { 0x13a8, func_ov002_02210104, Ov002_FitsSlotWoodlandSprite, 0, func_ov002_021f63e0, 0 },
    { 0x1402, func_ov002_0221cef4, func_ov002_021f27b4, func_ov002_02202bec, 0, func_ov002_0223f684 },
    { 0x1421, Ov002_ResolveTypeZeroMagicCrusher, 0, func_ov002_02203290, Ov002_StartTypeZeroMagicCrusher, 0 },
    { 0x1436, func_ov002_0221e2a4, func_ov002_021ed1f8, func_ov002_022033cc, 0, 0 },
    { 0x143b, func_ov002_0221cef4, func_ov002_021f27b4, func_ov002_02202bec, 0, func_ov002_0223f684 },
    { 0x1449, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x144b, func_ov002_02210104, 0, func_ov002_02203648, func_ov002_021f6754, 0 },
    { 0x144c, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x1452, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x1455, func_ov002_02210104, 0, func_ov002_02203648, func_ov002_021f6754, 0 },
    { 0x1457, func_ov002_0221eb58, 0, func_ov002_02203580, func_ov002_021f6704, 0 },
    { 0x146f, Ov002_ResolveCathedralOfNobles, func_ov002_021ed4c0, Ov002_CanActivateCathedralOfNobles, Ov002_StartCathedralOfNobles, 0 },
    { 0x1476, func_ov002_02210810, 0, func_ov002_021ff46c, 0, 0 },
    { 0x147f, func_ov002_0220e75c, func_ov002_021edf2c, Ov002_CanActivateJowgenTheSpiritualist, Ov002_StartJowgenTheSpiritualist, 0 },
    { 0x1482, func_ov002_02220288, 0, func_ov002_02203a40, func_ov002_021f699c, 0 },
    { 0x148c, func_ov002_022101c4, 0, func_ov002_02200908, func_ov002_021f6378, 0 },
    { 0x1490, Ov002_ResolveSkullLair, Ov002_FitsSlotSkullLair, func_ov002_02203b8c, Ov002_StartSkullLair, 0 },
    { 0x149c, func_ov002_0223be40, 0, func_ov002_0223bdb8, 0, 0 },
    { 0x14b6, func_ov002_0222196c, 0, func_ov002_02200908, func_ov002_021f49d0, 0 },
    { 0x14b8, func_ov002_02221a38, func_ov002_021ee23c, func_ov002_02204168, func_ov002_021f6378, 0 },
    { 0x14b9, func_ov002_02225274, func_ov002_021e8fcc, func_ov002_02204168, func_ov002_021f6378, func_ov002_0223f684 },
    { 0x14c2, func_ov002_02216424, 0, Ov002_CanActivateSoulDemolition, func_ov002_021f60fc, Ov002_ChooseSoulDemolition },
    { 0x14c5, func_ov002_0220e74c, func_ov002_021eed74, 0, func_ov002_021f52f0, func_ov002_0223f684 },
    { 0x14c7, func_ov002_02221e3c, 0, func_ov002_02200908, func_ov002_021f49d0, 0 },
    { 0x14cb, func_ov002_0220e74c, Ov002_FitsSlotExiledForce, func_ov002_02204168, func_ov002_021f6378, func_ov002_0223f684 },
    { 0x14d7, func_ov002_02211a74, 0, func_ov002_02204290, func_ov002_021f8fc0, 0 },
    { 0x14dc, func_ov002_02211a74, 0, func_ov002_02204330, func_ov002_021fa5e8, 0 },
    { 0x14de, Ov002_ResolveTheDragonsBead, 0, Ov002_CanActivateTheDragonsBead, func_ov002_021f60fc, 0 },
    { 0x1507, func_ov002_02222df8, 0, func_ov002_02204768, 0, 0 },
    { 0x1508, func_ov002_02222df8, 0, func_ov002_02204768, 0, 0 },
    { 0x1517, Ov002_ResolveRoyalOppression, 0, Ov002_CanActivateRoyalOppression, func_ov002_021f60fc, 0 },
    { 0x1527, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x1528, func_ov002_02223d78, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x1529, func_ov002_02211b64, 0, func_ov002_02204bdc, func_ov002_021f6378, 0 },
    { 0x152a, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x152b, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x152c, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x152d, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x152e, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x1533, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x1534, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x1535, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x153b, Ov002_ResolveCallOfTheMummy, 0, Ov002_CanActivateCallOfTheMummy, func_ov002_021f4a4c, 0 },
    { 0x154c, func_ov002_02211a74, 0, Ov002_CanActivateExarionUniverse, 0, 0 },
    { 0x1561, func_ov002_02224c18, 0, Ov002_CanActivateToonDefense, 0, 0 },
    { 0x1565, func_ov002_02210104, 0, func_ov002_021ff668, func_ov002_021f5180, 0 },
    { 0x158c, func_ov002_02210104, func_ov002_021ef6f4, 0, func_ov002_021f52f0, 0 },
    { 0x1599, Ov002_ResolveCardShuffle, 0, Ov002_CanActivateCardShuffle, func_ov002_021f5824, 0 },
    { 0x15b0, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x15b1, func_ov002_0220e74c, Ov002_FitsSlotXYDragonCannon, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x15b3, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x15b4, func_ov002_0220e74c, func_ov002_021f162c, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x15bc, func_ov002_022245d8, 0, func_ov002_02205bbc, func_ov002_021fab74, 0 },
    { 0x15ce, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x15cf, func_ov002_02226b4c, func_ov002_021e8a18, func_ov002_02205ca0, func_ov002_021f81a4, func_ov002_0224326c },
    { 0x15d1, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x15d3, func_ov002_02226c08, func_ov002_021e8a18, func_ov002_02205d20, func_ov002_021f81a4, func_ov002_0224326c },
    { 0x15d5, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x15d6, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x15d7, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x15d8, func_ov002_022140cc, func_ov002_021ec1a4, func_ov002_02205d70, 0, func_ov002_0223f684 },
    { 0x15df, Ov002_ResolveRouletteBarrel, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x15e0, func_ov002_0222706c, 0, func_ov002_02205e08, func_ov002_021f6378, 0 },
    { 0x15e2, func_ov002_02210810, 0, Ov002_CanActivateFrontlineBase, func_ov002_021f4a4c, 0 },
    { 0x15ee, func_ov002_02210104, 0, Ov002_CanActivateWaveMotionCannon, Ov002_StartWaveMotionCannon, 0 },
    { 0x15f9, func_ov002_0220e74c, func_ov002_021eea90, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x15fa, func_ov002_0220e74c, Ov002_FitsSlotYZTankDragon, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x15fc, func_ov002_022101c4, 0, func_ov002_02200908, func_ov002_021f4a00, 0 },
    { 0x1610, func_ov002_02211b64, 0, func_ov002_02206380, func_ov002_021f6378, 0 },
    { 0x1611, func_ov002_02211b64, 0, func_ov002_02206380, func_ov002_021f6378, 0 },
    { 0x1615, func_ov002_0220e74c, func_ov002_021e99a4, func_ov002_02206454, func_ov002_021f8214, func_ov002_0223f684 },
    { 0x1617, func_ov002_0220e74c, func_ov002_021eb964, func_ov002_02206454, func_ov002_021f8214, func_ov002_0223f684 },
    { 0x1619, func_ov002_02220100, 0, func_ov002_021ff400, func_ov002_021f49d0, 0 },
    { 0x161a, func_ov002_0221074c, 0, Ov002_CanActivateRoyalMagicalLibrary, func_ov002_021f8214, 0 },
    { 0x161c, func_ov002_0220e75c, func_ov002_021e9ac4, Ov002_CanActivateTribeInfectingVirus, func_ov002_021f4a00, func_ov002_02241400 },
    { 0x1620, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x1624, Ov002_ResolvePitchBlackPowerStone, func_ov002_021f1bac, Ov002_CanActivatePitchBlackPowerStone, Ov002_StartPitchBlackPowerStone, Ov002_ChoosePitchBlackPowerStone },
    { 0x1627, func_ov002_02210104, 0, func_ov002_021ff668, func_ov002_021f5180, 0 },
    { 0x164b, func_ov002_0220e74c, func_ov002_021ef844, 0, func_ov002_021f63e0, func_ov002_0223f684 },
    { 0x1684, func_ov002_02218764, 0, func_ov002_021ff320, func_ov002_021f84c8, 0 },
    { 0x1693, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x1695, func_ov002_0220e75c, func_ov002_021ef9c4, func_ov002_02206454, func_ov002_021f8214, 0 },
    { 0x1696, func_ov002_02229b54, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x169d, Ov002_ResolveArchfiendsOath, 0, func_ov002_0220c940, func_ov002_021f84c8, func_ov002_02241a14 },
    { 0x16b2, func_ov002_0220e74c, func_ov002_021ebe88, func_ov002_02207010, func_ov002_021f8530, func_ov002_0223f684 },
    { 0x16b9, Ov002_ResolveStrikeNinja, 0, Ov002_CanActivateStrikeNinja, Ov002_StartStrikeNinja, 0 },
    { 0x16c0, func_ov002_0220e74c, func_ov002_021e8fcc, func_ov002_022070e4, func_ov002_021f85f8, func_ov002_0223f684 },
    { 0x16c4, func_ov002_0222a7a8, 0, func_ov002_02207204, func_ov002_021f4a4c, 0 },
    { 0x16c9, func_ov002_0222a960, func_ov002_021e97bc, func_ov002_0220730c, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x16cb, func_ov002_0222a960, func_ov002_021e9a44, func_ov002_0220730c, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x16e4, Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd, 0, 0, func_ov002_021f49d0, 0 },
    { 0x16fa, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x1702, func_ov002_02210104, func_ov002_021ea390, 0, func_ov002_021f52f0, 0 },
    { 0x1707, func_ov002_0220e75c, func_ov002_021efcf4, func_ov002_022079e4, func_ov002_021f8cf0, 0 },
    { 0x1708, func_ov002_0220e74c, func_ov002_021efd38, 0, func_ov002_021f52f0, func_ov002_0223f684 },
    { 0x1727, func_ov002_02212b58, func_ov002_021f1898, Ov002_CanActivateAbyssSoldier, func_ov002_021f8fc0, func_ov002_0223f684 },
    { 0x173f, func_ov002_0222c3dc, 0, func_ov002_02207e94, func_ov002_021f6378, 0 },
    { 0x1741, func_ov002_02211b64, 0, func_ov002_02207f24, func_ov002_021f49d0, 0 },
    { 0x1748, func_ov002_0221074c, 0, func_ov002_02207fb0, func_ov002_021f8d10, 0 },
    { 0x174c, func_ov002_0221454c, func_ov002_021f162c, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1753, func_ov002_0220e74c, func_ov002_021eed74, 0, func_ov002_021f52f0, func_ov002_0223f684 },
    { 0x1754, func_ov002_02217b30, func_ov002_021f00fc, func_ov002_0220803c, func_ov002_021f8fc0, 0 },
    { 0x1758, func_ov002_0222c524, func_ov002_021e96a0, func_ov002_0220803c, func_ov002_021f8fc0, 0 },
    { 0x178f, func_ov002_0222d2f8, func_ov002_021e96a0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x1790, func_ov002_0221074c, func_ov002_021ea390, func_ov002_02208560, func_ov002_021faf44, 0 },
    { 0x179b, func_ov002_02210104, func_ov002_021f02b0, 0, func_ov002_021f52f0, 0 },
    { 0x17bc, func_ov002_0222e5e4, func_ov002_021f175c, 0, func_ov002_021f49d0, 0 },
    { 0x17c2, func_ov002_0222196c, 0, Ov002_CanActivateBlueEyesShiningDragon, 0, 0 },
    { 0x17c6, func_ov002_0222ed1c, 0, func_ov002_02200908, 0, 0 },
    { 0x17d4, func_ov002_0222ed1c, 0, func_ov002_02200908, 0, 0 },
    { 0x17da, func_ov002_0220e74c, Ov002_FitsSlotArmedDragonLV5, func_ov002_02208ca8, func_ov002_021f96d8, func_ov002_0223f684 },
    { 0x17db, func_ov002_0220e75c, func_ov002_021f06cc, func_ov002_02208ca8, func_ov002_021f96d8, 0 },
    { 0x17dd, func_ov002_02210810, 0, Ov002_CanActivateRedEyesBChick, func_ov002_021f97e8, 0 },
    { 0x17e1, func_ov002_02210104, func_ov002_021f0a54, 0, func_ov002_021f63e0, 0 },
    { 0x1810, func_ov002_0221c9a4, 0, func_ov002_02209268, func_ov002_021f9910, 0 },
    { 0x1820, func_ov002_0222fa9c, 0, func_ov002_02209678, func_ov002_021f4a4c, func_ov002_0223fa20 },
    { 0x1821, func_ov002_02210810, 0, func_ov002_0220a328, func_ov002_021f6378, 0 },
    { 0x1825, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x1835, func_ov002_02220038, func_ov002_021ea390, func_ov002_021ff320, func_ov002_021f9978, 0 },
    { 0x183a, func_ov002_022101c4, 0, func_ov002_02200908, func_ov002_021f6378, 0 },
    { 0x183b, func_ov002_02230064, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x1847, Ov002_ResolveLightenTheLoad, 0, Ov002_CanActivateLightenTheLoad, func_ov002_021f4a4c, 0 },
    { 0x1852, func_ov002_02224c18, 0, Ov002_CanActivateAstralBarrier, 0, 0 },
    { 0x1855, func_ov002_02210104, func_ov002_021ea390, func_ov002_02209db0, func_ov002_021f52f0, 0 },
    { 0x185d, func_ov002_02211b64, func_ov002_021f1170, Ov002_CanActivateHandOfNephthys, Ov002_StartHandOfNephthys, 0 },
    { 0x1863, func_ov002_0221669c, func_ov002_021eb300, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x186a, func_ov002_0220e74c, func_ov002_021e8fcc, func_ov002_02209ea0, func_ov002_021f9dac, func_ov002_0223f684 },
    { 0x186e, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x186f, func_ov002_02230f10, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x1870, func_ov002_02230ff4, func_ov002_021f126c, func_ov002_02209ed4, func_ov002_021f9eb4, 0 },
    { 0x1871, func_ov002_02230ff4, func_ov002_021f126c, func_ov002_02209ed4, func_ov002_021f9eb4, 0 },
    { 0x1872, func_ov002_02230ff4, func_ov002_021f126c, func_ov002_02209ed4, func_ov002_021f9eb4, 0 },
    { 0x1876, func_ov002_02231094, 0, func_ov002_02209f48, func_ov002_021f97e8, 0 },
    { 0x1878, func_ov002_022313c4, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x1879, func_ov002_02210810, 0, func_ov002_0220a008, func_ov002_021f4a4c, 0 },
    { 0x1895, func_ov002_02214720, 0, Ov002_CanActivateVampireGenesis, func_ov002_021f8fc0, func_ov002_0223fa20 },
    { 0x189a, func_ov002_02210810, 0, func_ov002_0220a328, func_ov002_021f6378, 0 },
    { 0x18a3, func_ov002_02211b64, func_ov002_021ed4c0, func_ov002_0220a480, func_ov002_021fa310, 0 },
    { 0x18a4, func_ov002_0221af90, 0, func_ov002_0220a5b8, func_ov002_021f97e8, func_ov002_02241bf8 },
    { 0x18b3, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x18ba, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x18bb, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x18bd, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x18c6, func_ov002_02216dd0, func_ov002_021e7868, func_ov002_0220a780, func_ov002_021f8530, func_ov002_0223f684 },
    { 0x18c9, func_ov002_0220e74c, func_ov002_021e8fcc, func_ov002_0220a7b8, func_ov002_021fa5e8, func_ov002_0223f684 },
    { 0x18d2, Ov002_ResolveShiftingShadows, Ov002_FitsSlotShiftingShadows, Ov002_CanActivateShiftingShadows, func_ov002_021f84c8, 0 },
    { 0x18e8, func_ov002_0223252c, func_ov002_021efcf4, func_ov002_0220aa64, func_ov002_021f8cf0, 0 },
    { 0x18f0, func_ov002_02212ce8, func_ov002_021f15a8, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x18f8, func_ov002_022326fc, func_ov002_021eb964, func_ov002_0220aad0, func_ov002_021fab74, func_ov002_0223fdb4 },
    { 0x1900, func_ov002_02218068, 0, func_ov002_0220ac78, func_ov002_021f8530, 0 },
    { 0x1906, Ov002_ResolveWingedKuribohLV10, func_ov002_021ebd5c, Ov002_CanActivateWingedKuribohLV10, func_ov002_021f6378, 0 },
    { 0x1909, Ov002_ResolveSparkBlaster, func_ov002_021e97bc, 0, 0, func_ov002_0223f684 },
    { 0x190e, func_ov002_0221669c, func_ov002_021e8fcc, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x1913, func_ov002_02220340, func_ov002_021f208c, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1916, func_ov002_02226c08, func_ov002_021e8a18, func_ov002_02205d20, func_ov002_021f81a4, func_ov002_0224326c },
    { 0x1917, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x191e, func_ov002_0222b0dc, 0, func_ov002_0220af9c, func_ov002_021f8530, func_ov002_0223fa20 },
    { 0x1936, func_ov002_0222196c, 0, func_ov002_0220b488, func_ov002_021faab4, 0 },
    { 0x1941, func_ov002_02211a74, func_ov002_021ea390, 0, func_ov002_021f52f0, 0 },
    { 0x194b, func_ov002_02226268, func_ov002_021e8a18, func_ov002_022059d8, func_ov002_021f4a4c, func_ov002_0224326c },
    { 0x1953, func_ov002_02233f78, func_ov002_021e76b4, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x1954, func_ov002_0222a960, func_ov002_021f16d4, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1957, func_ov002_02213f9c, Ov002_FitsSlotElementalHeroTempest, 0, func_ov002_021f63e0, func_ov002_0223f684 },
    { 0x1962, func_ov002_0220e74c, func_ov002_021eb964, func_ov002_0220ba30, func_ov002_021fae4c, func_ov002_0223f684 },
    { 0x198c, func_ov002_0220e75c, func_ov002_021ebf40, func_ov002_02206a98, func_ov002_021f8490, 0 },
    { 0x19a3, func_ov002_0220e74c, func_ov002_021eea90, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x19a5, func_ov002_02211a74, func_ov002_021f1170, func_ov002_021ff320, func_ov002_021f52f0, 0 },
    { 0x19a9, func_ov002_0220e74c, func_ov002_021e8fcc, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x19bb, func_ov002_02235904, 0, func_ov002_02204168, func_ov002_021f6378, 0 },
    { 0x19c8, func_ov002_0220e74c, func_ov002_021ebe88, func_ov002_0220730c, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x19d5, func_ov002_0220e75c, func_ov002_021f175c, 0, func_ov002_021f49d0, 0 },
    { 0x19d8, func_ov002_02211b64, 0, func_ov002_0220c6b8, func_ov002_021f526c, 0 },
    { 0x19f1, func_ov002_02223ddc, 0, func_ov002_02204c1c, func_ov002_021f77e4, 0 },
    { 0x19f3, func_ov002_0220e74c, func_ov002_021eb964, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x1a02, func_ov002_02236f18, func_ov002_021e76b4, func_ov002_0220c8d0, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1a04, Ov002_ResolveDestinyHeroDiamondDude, 0, func_ov002_0220c940, func_ov002_021f4a4c, 0 },
    { 0x1a06, func_ov002_02220f00, 0, 0, func_ov002_021f6378, 0 },
    { 0x1a09, func_ov002_0220e74c, func_ov002_021f2ac8, func_ov002_0220a7b8, func_ov002_021fa5e8, func_ov002_0223f684 },
    { 0x1a1e, func_ov002_02237ca4, func_ov002_021f162c, func_ov002_0220cd70, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1a2b, func_ov002_02210810, func_ov002_021ec520, func_ov002_0220a008, func_ov002_021f52f0, 0 },
    { 0x1a2c, func_ov002_02210810, func_ov002_021ec520, func_ov002_0220a008, func_ov002_021f52f0, 0 },
    { 0x1a2d, func_ov002_02210810, func_ov002_021ec520, func_ov002_0220a008, func_ov002_021f52f0, 0 },
    { 0x1a2e, func_ov002_02210810, func_ov002_021ec520, func_ov002_0220a008, func_ov002_021f52f0, 0 },
    { 0x1a61, func_ov002_02211a74, func_ov002_021f1170, func_ov002_021ff320, func_ov002_021f52f0, 0 },
    { 0x1a67, Ov002_ResolveMausoleumOfTheEmperor, 0, Ov002_CanActivateMausoleumOfTheEmperor, Ov002_StartMausoleumOfTheEmperor, 0 },
    { 0x1a6c, Ov002_ResolveChrysalisDolphin, 0, Ov002_CanActivateChrysalisDolphin, func_ov002_021f6378, 0 },
    { 0x1a6d, func_ov002_02213f9c, func_ov002_021e8fcc, func_ov002_0220d398, 0, func_ov002_0223f684 },
    { 0x1a6e, Ov002_ResolveElementalHeroAquaNeos, 0, func_ov002_0220d3cc, func_ov002_021fa5e8, 0 },
    { 0x1a70, Ov002_ResolveNeoSpacianAquaDolphin, 0, func_ov002_0220d3cc, func_ov002_021fa5e8, 0 },
    { 0x1a71, func_ov002_02210104, 0, func_ov002_021ff320, func_ov002_021f4a4c, 0 },
    { 0x1a74, func_ov002_02238f90, func_ov002_021eb300, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1a8d, func_ov002_0221d288, 0, Ov002_CanActivateMiracleJurassicEgg, Ov002_StartMiracleJurassicEgg, 0 },
    { 0x1a96, func_ov002_022395e8, func_ov002_021eb300, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1aa0, func_ov002_02210104, func_ov002_021e8a58, Ov002_CanActivateSuperConductorTyranno, func_ov002_021f52f0, 0 },
    { 0x1ad6, func_ov002_022140cc, func_ov002_021ec1a4, func_ov002_021fffa8, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1ad7, func_ov002_022140cc, func_ov002_021ec1a4, func_ov002_0220db60, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1ad8, func_ov002_022140cc, func_ov002_021e7868, func_ov002_0220db60, func_ov002_021f4a4c, func_ov002_0223f684 },
    { 0x1adf, func_ov002_0223a2e4, func_ov002_021f1898, func_ov002_021ff354, func_ov002_021f4a00, func_ov002_0223f684 },
    { 0x1aef, func_ov002_0223a3b0, 0, func_ov002_0220dba4, func_ov002_021f4a4c, func_ov002_02244d2c },
    { 0x1af1, func_ov002_0223a3b0, 0, func_ov002_0220dba4, func_ov002_021f4a4c, func_ov002_02244d2c },
    { 0x1afd, func_ov002_0223a87c, func_ov002_021f3000, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_02244e8c },
    { 0x1b4e, func_ov002_02212b58, func_ov002_021e76b4, func_ov002_021ff320, func_ov002_021f4a4c, func_ov002_0223f684 },
};
