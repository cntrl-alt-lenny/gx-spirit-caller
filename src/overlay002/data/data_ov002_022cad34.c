/* data_ov002_022cad34: which cards an effect offers in a list.
 * Sorted by card number; func_ov002_02253638 searches it. */
#include "game/ov002_card_tables.h"

extern CardListFunction Ov002_ListCardsForSangan;
extern CardListFunction func_ov002_022483ac;
extern CardListFunction Ov002_ListCardsForBigEye;
extern CardListFunction func_ov002_0224848c;
extern CardListFunction func_ov002_02248a1c;
extern CardListFunction func_ov002_02248ab0;
extern CardListFunction func_ov002_02248b5c;
extern CardListFunction func_ov002_02248bc0;
extern CardListFunction func_ov002_02248ce8;
extern CardListFunction Ov002_ListCardsForWitchOfTheBlackForest;
extern CardListFunction func_ov002_02248e4c;
extern CardListFunction func_ov002_02248f60;
extern CardListFunction func_ov002_02248fdc;
extern CardListFunction func_ov002_02249090;
extern CardListFunction func_ov002_0224915c;
extern CardListFunction func_ov002_022491c8;
extern CardListFunction func_ov002_02249268;
extern CardListFunction func_ov002_02249310;
extern CardListFunction Ov002_ListCardsForAncientTelescope;
extern CardListFunction Ov002_ListCardsForSoulRelease;
extern CardListFunction Ov002_ListCardsForLastWill;
extern CardListFunction Ov002_ListCardsForPainfulChoice;
extern CardListFunction func_ov002_022496b4;
extern CardListFunction Ov002_ListCardsForGraverobber;
extern CardListFunction func_ov002_02249818;
extern CardListFunction func_ov002_02249918;
extern CardListFunction func_ov002_022499b0;
extern CardListFunction func_ov002_02249a54;
extern CardListFunction Ov002_ListCardsForDustTornado;
extern CardListFunction func_ov002_02249b88;
extern CardListFunction func_ov002_02249c28;
extern CardListFunction Ov002_ListCardsForBackupSoldier;
extern CardListFunction Ov002_ListCardsForSerpentinePrincess;
extern CardListFunction Ov002_ListCardsForChosenOne;
extern CardListFunction func_ov002_02249ec4;
extern CardListFunction func_ov002_02249f68;
extern CardListFunction Ov002_ListCardsForInsectImitation;
extern CardListFunction func_ov002_0224a120;
extern CardListFunction func_ov002_0224a1e4;
extern CardListFunction func_ov002_0224a28c;
extern CardListFunction func_ov002_0224a32c;
extern CardListFunction func_ov002_0224a3d0;
extern CardListFunction func_ov002_0224a4f8;
extern CardListFunction func_ov002_0224a580;
extern CardListFunction func_ov002_0224a618;
extern CardListFunction Ov002_ListCardsForDarkSage;
extern CardListFunction Ov002_ListCardsForCathedralOfNobles;
extern CardListFunction Ov002_ListCardsForFoolishBurial;
extern CardListFunction func_ov002_0224aa14;
extern CardListFunction func_ov002_0224aac0;
extern CardListFunction Ov002_ListCardsForSkullLair;
extern CardListFunction Ov002_ListCardsForMiracleDig;
extern CardListFunction Ov002_ListCardsForRopeOfLife;
extern CardListFunction Ov002_ListCardsForDramaticRescue;
extern CardListFunction Ov002_ListCardsForThePuppetMagicOfDarkRuler;
extern CardListFunction func_ov002_0224b01c;
extern CardListFunction func_ov002_0224b0b0;
extern CardListFunction Ov002_ListCardsForTheWarriorReturningAlive;
extern CardListFunction func_ov002_0224b1e0;
extern CardListFunction func_ov002_0224b27c;
extern CardListFunction Ov002_ListCardsForAgido;
extern CardListFunction func_ov002_0224b3b0;
extern CardListFunction func_ov002_0224b464;
extern CardListFunction func_ov002_0224b49c;
extern CardListFunction func_ov002_0224b550;
extern CardListFunction Ov002_ListCardsForLastTurn;
extern CardListFunction func_ov002_0224b68c;
extern CardListFunction Ov002_ListCardsForPyramidTurtle;
extern CardListFunction func_ov002_0224b948;
extern CardListFunction Ov002_ListCardsForBookOfLife;
extern CardListFunction Ov002_ListCardsForCallOfTheMummy;
extern CardListFunction Ov002_ListCardsForToonTableOfContents;
extern CardListFunction func_ov002_0224bbd8;
extern CardListFunction func_ov002_0224bc88;
extern CardListFunction Ov002_ListCardsForHiddenSoldiers;
extern CardListFunction func_ov002_0224bdd4;
extern CardListFunction func_ov002_0224be50;
extern CardListFunction func_ov002_0224bf3c;
extern CardListFunction Ov002_ListCardsForACatOfIllOmen;
extern CardListFunction func_ov002_0224c0b8;
extern CardListFunction func_ov002_0224c160;
extern CardListFunction Ov002_ListCardsForMetamorphosis;
extern CardListFunction func_ov002_0224c2a4;
extern CardListFunction Ov002_ListCardsForRopeOfSpirit;
extern CardListFunction func_ov002_0224c440;
extern CardListFunction Ov002_ListCardsForFrontlineBase;
extern CardListFunction func_ov002_0224c57c;
extern CardListFunction Ov002_ListCardsForTributeDoll;
extern CardListFunction func_ov002_0224c69c;
extern CardListFunction Ov002_ListCardsForApprenticeMagician;
extern CardListFunction func_ov002_0224c980;
extern CardListFunction Ov002_ListCardsForMagicalScientist;
extern CardListFunction Ov002_ListCardsForEmblemOfDragonDestroyer;
extern CardListFunction func_ov002_0224cbfc;
extern CardListFunction func_ov002_0224cc54;
extern CardListFunction Ov002_ListCardsForFairyOfTheSpring;
extern CardListFunction Ov002_ListCardsForArsenalRobber;
extern CardListFunction Ov002_ListCardsForMagicalDimension;
extern CardListFunction Ov002_ListCardsForDarkScorpionMeanaeTheThorn;
extern CardListFunction func_ov002_0224cf14;
extern CardListFunction Ov002_ListCardsForPandemonium;
extern CardListFunction Ov002_ListCardsForArchfiendsRoar;
extern CardListFunction Ov002_ListCardsForRayOfHope;
extern CardListFunction func_ov002_0224d19c;
extern CardListFunction func_ov002_0224d1f0;
extern CardListFunction func_ov002_0224d2ec;
extern CardListFunction func_ov002_0224d374;
extern CardListFunction Ov002_ListCardsForRecycle;
extern CardListFunction Ov002_ListCardsForPrimalSeed;
extern CardListFunction func_ov002_0224d510;
extern CardListFunction Ov002_ListCardsForManjuOfTheTenThousandHands;
extern CardListFunction Ov002_ListCardsForSalvage;
extern CardListFunction func_ov002_0224d718;
extern CardListFunction Ov002_ListCardsForJadeInsectWhistle;
extern CardListFunction func_ov002_0224d818;
extern CardListFunction func_ov002_0224d8b4;
extern CardListFunction func_ov002_0224d938;
extern CardListFunction func_ov002_0224da7c;
extern CardListFunction Ov002_ListCardsForMonsterGate;
extern CardListFunction func_ov002_0224db94;
extern CardListFunction Ov002_ListCardsForNinjitsuArtOfTransformation;
extern CardListFunction Ov002_ListCardsForBeckoningLight;
extern CardListFunction Ov002_ListCardsForSpiritOfThePharaoh;
extern CardListFunction func_ov002_0224df78;
extern CardListFunction func_ov002_0224e018;
extern CardListFunction func_ov002_0224e0dc;
extern CardListFunction Ov002_ListCardsForNightAssailant;
extern CardListFunction Ov002_ListCardsForSoulReversal;
extern CardListFunction Ov002_ListCardsForHumanWaveTactics;
extern CardListFunction Ov002_ListCardsForTheFirstSarcophagus;
extern CardListFunction func_ov002_0224e390;
extern CardListFunction Ov002_ListCardsForDarkFactoryOfMassProduction;
extern CardListFunction Ov002_ListCardsForAbyssalDesignator;
extern CardListFunction Ov002_ListCardsForTheGraveyardInTheFourthDimension;
extern CardListFunction Ov002_ListCardsForTwoManCellBattle;
extern CardListFunction Ov002_ListCardsForBigWaveSmallWave;
extern CardListFunction Ov002_ListCardsForMagiciansCircle;
extern CardListFunction func_ov002_0224e8fc;
extern CardListFunction Ov002_ListCardsForMonsterReincarnation;
extern CardListFunction Ov002_ListCardsForLightenTheLoad;
extern CardListFunction func_ov002_0224eab4;
extern CardListFunction func_ov002_0224eb3c;
extern CardListFunction func_ov002_0224ed8c;
extern CardListFunction func_ov002_0224ee48;
extern CardListFunction Ov002_ListCardsForCentrifugalField;
extern CardListFunction Ov002_ListCardsForFulfillmentOfTheContract;
extern CardListFunction Ov002_ListCardsForReFusion;
extern CardListFunction Ov002_ListCardsForBeastSoulSwap;
extern CardListFunction Ov002_ListCardsForVampireGenesis;
extern CardListFunction func_ov002_0224f370;
extern CardListFunction func_ov002_0224f3e4;
extern CardListFunction Ov002_ListCardsForDoubleAttack;
extern CardListFunction Ov002_ListCardsForBatteryCharger;
extern CardListFunction Ov002_ListCardsForHeroSignal;
extern CardListFunction Ov002_ListCardsForLevelConversionLab;
extern CardListFunction Ov002_ListCardsForRockBombardment;
extern CardListFunction Ov002_ListCardsForWroughtweiler;
extern CardListFunction func_ov002_0224f8ac;
extern CardListFunction Ov002_ListCardsForPowerBond;
extern CardListFunction func_ov002_0224f9c0;
extern CardListFunction Ov002_ListCardsForBubbleShuffle;
extern CardListFunction Ov002_ListCardsForFusionRecovery;
extern CardListFunction func_ov002_0224fb58;
extern CardListFunction Ov002_ListCardsForDragonsMirror;
extern CardListFunction Ov002_ListCardsForSpiritualEarthArtKurogane;
extern CardListFunction Ov002_ListCardsForARivalAppears;
extern CardListFunction func_ov002_0224ff28;
extern CardListFunction func_ov002_02250044;
extern CardListFunction func_ov002_02250234;
extern CardListFunction Ov002_ListCardsForDivineSwordPhoenixBlade;
extern CardListFunction Ov002_ListCardsForLevelModulation;
extern CardListFunction Ov002_ListCardsForWaterDragon;
extern CardListFunction func_ov002_02250540;
extern CardListFunction Ov002_ListCardsForPotOfAvarice;
extern CardListFunction func_ov002_02250670;
extern CardListFunction func_ov002_0225070c;
extern CardListFunction func_ov002_022507c0;
extern CardListFunction Ov002_ListCardsForRollOut;
extern CardListFunction Ov002_ListCardsForArmedChanger;
extern CardListFunction Ov002_ListCardsForMagicalMallet;
extern CardListFunction Ov002_ListCardsForInfernoRecklessSummon;
extern CardListFunction Ov002_ListCardsForWhiteHornsD;
extern CardListFunction Ov002_ListCardsForMagnetCircleLV2;
extern CardListFunction Ov002_ListCardsForAncientGearFactory;
extern CardListFunction Ov002_ListCardsForAncientGearDrill;
extern CardListFunction Ov002_ListCardsForDamageCondenser;
extern CardListFunction func_ov002_022512a4;
extern CardListFunction Ov002_ListCardsForSymbolOfHeritage;
extern CardListFunction func_ov002_02251484;
extern CardListFunction func_ov002_022515b0;
extern CardListFunction Ov002_ListCardsForDestinyHeroCaptainTenacious;
extern CardListFunction Ov002_ListCardsForDestinyHeroDreadmaster;
extern CardListFunction func_ov002_022517c0;
extern CardListFunction Ov002_ListCardsForOOversoul;
extern CardListFunction Ov002_ListCardsForHEROFlash;
extern CardListFunction Ov002_ListCardsForDestinySignal;
extern CardListFunction Ov002_ListCardsForDTime;
extern CardListFunction func_ov002_02251bb0;
extern CardListFunction func_ov002_02251c3c;
extern CardListFunction func_ov002_02251d00;
extern CardListFunction Ov002_ListCardsForCelestialTransformation;
extern CardListFunction Ov002_ListCardsForMiraculousDescent;
extern CardListFunction Ov002_ListCardsForVehicroidConnectionZone;
extern CardListFunction Ov002_ListCardsForWonderGarage;
extern CardListFunction Ov002_ListCardsForDestinyHeroDasher;
extern CardListFunction Ov002_ListCardsForDestinyHeroFearMonger;
extern CardListFunction Ov002_ListCardsForDSpirit;
extern CardListFunction Ov002_ListCardsForDestinyMirage;
extern CardListFunction Ov002_ListCardsForFakeHero;
extern CardListFunction Ov002_ListCardsForCommonSoul;
extern CardListFunction Ov002_ListCardsForSpellCalling;
extern CardListFunction Ov002_ListCardsForFutureFusion;
extern CardListFunction Ov002_ListCardsForOverloadFusion;
extern CardListFunction Ov002_ListCardsForElementalHeroAirman;
extern CardListFunction Ov002_ListCardsForMiracleJurassicEgg;
extern CardListFunction Ov002_ListCardsForBabycerasaurus;
extern CardListFunction func_ov002_02252914;
extern CardListFunction func_ov002_02252998;
extern CardListFunction Ov002_ListCardsForFossilExcavation;
extern CardListFunction Ov002_ListCardsForSurvivalInstinct;
extern CardListFunction Ov002_ListCardsForSeismicShockwave;
extern CardListFunction func_ov002_02252c08;
extern CardListFunction Ov002_ListCardsForCyberdarkDragon;
extern CardListFunction Ov002_ListCardsForRitualForegone;
extern CardListFunction Ov002_ListCardsForInstantFusion;
extern CardListFunction Ov002_ListCardsForLevelDown;
extern CardListFunction Ov002_ListCardsForAncientGearWorkshop;
extern CardListFunction Ov002_ListCardsForBurialFromADifferentDimension;
extern CardListFunction Ov002_ListCardsForReturnSoul;
extern CardListFunction Ov002_ListCardsForDestinyDraw;
extern CardListFunction Ov002_ListCardsForOverDestiny;
extern CardListFunction func_ov002_02253304;
extern CardListFunction func_ov002_02253390;
extern CardListFunction func_ov002_02259b4c;

CardListEntry data_ov002_022cad34[391] = {
    { 0x0fb6, func_ov002_0224848c },
    { 0x0fd6, Ov002_ListCardsForSangan },
    { 0x100c, func_ov002_022483ac },
    { 0x1051, Ov002_ListCardsForBigEye },
    { 0x10e4, func_ov002_0224848c },
    { 0x1138, func_ov002_02248a1c },
    { 0x114a, func_ov002_02248ab0 },
    { 0x114f, func_ov002_02248bc0 },
    { 0x1152, func_ov002_02248ce8 },
    { 0x11a0, func_ov002_02248b5c },
    { 0x11e4, Ov002_ListCardsForWitchOfTheBlackForest },
    { 0x1232, func_ov002_02249090 },
    { 0x1293, func_ov002_02248bc0 },
    { 0x1294, func_ov002_02248e4c },
    { 0x12a4, func_ov002_02248f60 },
    { 0x12a7, func_ov002_02248fdc },
    { 0x12ca, func_ov002_0224915c },
    { 0x12de, func_ov002_02249090 },
    { 0x12e5, func_ov002_022491c8 },
    { 0x12ea, func_ov002_02249268 },
    { 0x12ed, func_ov002_02249310 },
    { 0x12f4, Ov002_ListCardsForAncientTelescope },
    { 0x12f9, Ov002_ListCardsForSoulRelease },
    { 0x1303, func_ov002_022491c8 },
    { 0x1308, func_ov002_02248bc0 },
    { 0x1315, Ov002_ListCardsForLastWill },
    { 0x132f, Ov002_ListCardsForPainfulChoice },
    { 0x1333, func_ov002_02249818 },
    { 0x1334, func_ov002_02249918 },
    { 0x1335, func_ov002_02249818 },
    { 0x1339, func_ov002_022499b0 },
    { 0x133a, func_ov002_022499b0 },
    { 0x133b, func_ov002_02249c28 },
    { 0x133c, func_ov002_02249818 },
    { 0x133e, func_ov002_02249818 },
    { 0x133f, func_ov002_02249818 },
    { 0x1341, func_ov002_02249a54 },
    { 0x1342, func_ov002_02249818 },
    { 0x1359, Ov002_ListCardsForBackupSoldier },
    { 0x135b, func_ov002_0224b01c },
    { 0x1362, func_ov002_022496b4 },
    { 0x1365, func_ov002_02249b88 },
    { 0x1366, func_ov002_02249b88 },
    { 0x136a, func_ov002_022499b0 },
    { 0x1379, Ov002_ListCardsForGraverobber },
    { 0x137c, Ov002_ListCardsForDustTornado },
    { 0x137d, func_ov002_02249b88 },
    { 0x139d, func_ov002_02248bc0 },
    { 0x13a1, Ov002_ListCardsForSerpentinePrincess },
    { 0x13ed, Ov002_ListCardsForChosenOne },
    { 0x13f5, func_ov002_02249ec4 },
    { 0x13fe, func_ov002_02249f68 },
    { 0x140b, Ov002_ListCardsForInsectImitation },
    { 0x143d, func_ov002_0224a120 },
    { 0x1445, func_ov002_0224a1e4 },
    { 0x1446, func_ov002_0224a28c },
    { 0x1449, func_ov002_02249ec4 },
    { 0x144c, func_ov002_02249ec4 },
    { 0x1452, func_ov002_0224a32c },
    { 0x1457, func_ov002_02249ec4 },
    { 0x1466, func_ov002_0224a580 },
    { 0x1468, func_ov002_0224a618 },
    { 0x146e, Ov002_ListCardsForDarkSage },
    { 0x146f, Ov002_ListCardsForCathedralOfNobles },
    { 0x1474, Ov002_ListCardsForFoolishBurial },
    { 0x1476, func_ov002_0224a3d0 },
    { 0x1480, func_ov002_02249310 },
    { 0x1481, func_ov002_02248ab0 },
    { 0x1482, func_ov002_0224a4f8 },
    { 0x1483, func_ov002_0224aa14 },
    { 0x1484, func_ov002_0224aa14 },
    { 0x1485, func_ov002_0224aa14 },
    { 0x1486, func_ov002_0224aa14 },
    { 0x1487, func_ov002_0224aa14 },
    { 0x1488, func_ov002_02249b88 },
    { 0x148b, func_ov002_0224aac0 },
    { 0x1490, Ov002_ListCardsForSkullLair },
    { 0x149c, func_ov002_022491c8 },
    { 0x149e, Ov002_ListCardsForMiracleDig },
    { 0x14a7, Ov002_ListCardsForRopeOfLife },
    { 0x14b3, Ov002_ListCardsForDramaticRescue },
    { 0x14ba, func_ov002_022499b0 },
    { 0x14c1, Ov002_ListCardsForThePuppetMagicOfDarkRuler },
    { 0x14c2, func_ov002_02249310 },
    { 0x14c4, func_ov002_0224b0b0 },
    { 0x14c6, func_ov002_0224b01c },
    { 0x14d0, func_ov002_0224b0b0 },
    { 0x14d2, Ov002_ListCardsForTheWarriorReturningAlive },
    { 0x14d7, func_ov002_0224b1e0 },
    { 0x14dd, func_ov002_022499b0 },
    { 0x14e7, func_ov002_0224b550 },
    { 0x14ea, func_ov002_02248ce8 },
    { 0x14ee, func_ov002_0224b948 },
    { 0x14ef, func_ov002_0224b27c },
    { 0x14f6, Ov002_ListCardsForAgido },
    { 0x14f7, func_ov002_0224b3b0 },
    { 0x14fd, func_ov002_0224b464 },
    { 0x1507, func_ov002_0224b49c },
    { 0x1508, func_ov002_0224b49c },
    { 0x1515, func_ov002_0224b550 },
    { 0x151e, Ov002_ListCardsForLastTurn },
    { 0x1522, func_ov002_0224b68c },
    { 0x1529, func_ov002_0224848c },
    { 0x152f, Ov002_ListCardsForPyramidTurtle },
    { 0x1531, func_ov002_0224b948 },
    { 0x1534, func_ov002_0224bbd8 },
    { 0x1536, Ov002_ListCardsForBookOfLife },
    { 0x153b, Ov002_ListCardsForCallOfTheMummy },
    { 0x1562, Ov002_ListCardsForToonTableOfContents },
    { 0x156a, func_ov002_0224bbd8 },
    { 0x156d, func_ov002_0224bc88 },
    { 0x1572, Ov002_ListCardsForHiddenSoldiers },
    { 0x1579, func_ov002_0224bdd4 },
    { 0x157a, func_ov002_0224be50 },
    { 0x1585, func_ov002_0224bf3c },
    { 0x158b, func_ov002_0224c2a4 },
    { 0x1590, Ov002_ListCardsForACatOfIllOmen },
    { 0x1593, func_ov002_0224c160 },
    { 0x159c, func_ov002_0224c0b8 },
    { 0x15a1, func_ov002_0224c160 },
    { 0x15a3, Ov002_ListCardsForMetamorphosis },
    { 0x15ac, func_ov002_0224c2a4 },
    { 0x15b5, Ov002_ListCardsForRopeOfSpirit },
    { 0x15b6, func_ov002_022499b0 },
    { 0x15b9, func_ov002_0224c440 },
    { 0x15bc, func_ov002_0224aa14 },
    { 0x15d0, func_ov002_0224a3d0 },
    { 0x15d4, func_ov002_0224a3d0 },
    { 0x15dd, func_ov002_0224b550 },
    { 0x15e0, func_ov002_0224848c },
    { 0x15e2, Ov002_ListCardsForFrontlineBase },
    { 0x15e6, func_ov002_0224c57c },
    { 0x15ed, Ov002_ListCardsForTributeDoll },
    { 0x1610, func_ov002_0224c69c },
    { 0x1611, func_ov002_0224c69c },
    { 0x1612, Ov002_ListCardsForApprenticeMagician },
    { 0x1616, func_ov002_0224c980 },
    { 0x1619, Ov002_ListCardsForMagicalScientist },
    { 0x1626, func_ov002_02248bc0 },
    { 0x1628, func_ov002_0224cc54 },
    { 0x1629, Ov002_ListCardsForEmblemOfDragonDestroyer },
    { 0x162c, func_ov002_0224cbfc },
    { 0x1630, func_ov002_02248ce8 },
    { 0x1631, func_ov002_02248e4c },
    { 0x1638, func_ov002_02248ce8 },
    { 0x1642, func_ov002_0224848c },
    { 0x1647, func_ov002_0224d8b4 },
    { 0x164a, func_ov002_0224d938 },
    { 0x1656, func_ov002_0224cc54 },
    { 0x165a, func_ov002_0224848c },
    { 0x165b, func_ov002_0224a3d0 },
    { 0x1664, Ov002_ListCardsForFairyOfTheSpring },
    { 0x166b, Ov002_ListCardsForArsenalRobber },
    { 0x1678, Ov002_ListCardsForMagicalDimension },
    { 0x167d, func_ov002_0224c69c },
    { 0x167e, func_ov002_0224848c },
    { 0x1686, Ov002_ListCardsForDarkScorpionMeanaeTheThorn },
    { 0x1689, func_ov002_0224cf14 },
    { 0x169f, Ov002_ListCardsForPandemonium },
    { 0x16a4, Ov002_ListCardsForArchfiendsRoar },
    { 0x16a8, Ov002_ListCardsForRayOfHope },
    { 0x16b9, func_ov002_0224aa14 },
    { 0x16bc, func_ov002_0224d938 },
    { 0x16c0, func_ov002_0224aa14 },
    { 0x16c1, func_ov002_0224d19c },
    { 0x16c2, func_ov002_0224d1f0 },
    { 0x16c4, func_ov002_0224d2ec },
    { 0x16c5, func_ov002_0224aa14 },
    { 0x16c6, func_ov002_0224aa14 },
    { 0x16c7, func_ov002_0224aa14 },
    { 0x16c8, func_ov002_0224aa14 },
    { 0x16c9, func_ov002_0224d374 },
    { 0x16cb, func_ov002_0224d374 },
    { 0x16d5, Ov002_ListCardsForRecycle },
    { 0x16d6, Ov002_ListCardsForPrimalSeed },
    { 0x16d8, func_ov002_0224d510 },
    { 0x16e4, func_ov002_0224d374 },
    { 0x16f6, func_ov002_02248f60 },
    { 0x16f8, func_ov002_02248ce8 },
    { 0x16fd, func_ov002_0224a3d0 },
    { 0x170c, Ov002_ListCardsForManjuOfTheTenThousandHands },
    { 0x1712, func_ov002_0224d510 },
    { 0x1713, func_ov002_0224c69c },
    { 0x1714, Ov002_ListCardsForSalvage },
    { 0x1715, func_ov002_0224d718 },
    { 0x1717, Ov002_ListCardsForJadeInsectWhistle },
    { 0x1727, func_ov002_0224d818 },
    { 0x1741, func_ov002_0224848c },
    { 0x1745, func_ov002_0224d938 },
    { 0x1746, func_ov002_0224b68c },
    { 0x1748, func_ov002_0224da7c },
    { 0x1754, func_ov002_0224d818 },
    { 0x1758, func_ov002_0224db94 },
    { 0x175c, Ov002_ListCardsForMonsterGate },
    { 0x1764, func_ov002_0224db94 },
    { 0x1768, Ov002_ListCardsForNinjitsuArtOfTransformation },
    { 0x1769, Ov002_ListCardsForBeckoningLight },
    { 0x1788, Ov002_ListCardsForSpiritOfThePharaoh },
    { 0x178a, func_ov002_022483ac },
    { 0x178c, func_ov002_0224df78 },
    { 0x1795, func_ov002_0224e018 },
    { 0x1796, func_ov002_0224e0dc },
    { 0x179a, Ov002_ListCardsForNightAssailant },
    { 0x17a2, Ov002_ListCardsForSoulReversal },
    { 0x17af, Ov002_ListCardsForTheFirstSarcophagus },
    { 0x17b2, Ov002_ListCardsForHumanWaveTactics },
    { 0x17b7, func_ov002_0224b3b0 },
    { 0x17be, func_ov002_0224d510 },
    { 0x17c3, func_ov002_0224bdd4 },
    { 0x17c5, func_ov002_0224848c },
    { 0x17c9, func_ov002_0224848c },
    { 0x17d1, func_ov002_0224848c },
    { 0x17d2, func_ov002_0224848c },
    { 0x17d3, func_ov002_0224848c },
    { 0x17d5, func_ov002_0224848c },
    { 0x17d7, func_ov002_0224848c },
    { 0x17d8, func_ov002_0224848c },
    { 0x17d9, func_ov002_0224848c },
    { 0x17da, func_ov002_0224848c },
    { 0x17dd, func_ov002_0224a3d0 },
    { 0x17e5, func_ov002_0224e390 },
    { 0x17e6, func_ov002_0224e390 },
    { 0x17f1, Ov002_ListCardsForDarkFactoryOfMassProduction },
    { 0x17f4, Ov002_ListCardsForAbyssalDesignator },
    { 0x17f5, func_ov002_0224848c },
    { 0x17f7, Ov002_ListCardsForTheGraveyardInTheFourthDimension },
    { 0x17f8, Ov002_ListCardsForTwoManCellBattle },
    { 0x17f9, Ov002_ListCardsForBigWaveSmallWave },
    { 0x1807, func_ov002_02248bc0 },
    { 0x180b, func_ov002_02248bc0 },
    { 0x180c, func_ov002_02248bc0 },
    { 0x1811, func_ov002_0224c0b8 },
    { 0x1812, func_ov002_0224848c },
    { 0x1814, func_ov002_0224848c },
    { 0x1817, func_ov002_0224848c },
    { 0x1818, Ov002_ListCardsForMagiciansCircle },
    { 0x1820, func_ov002_02249b88 },
    { 0x1821, func_ov002_0224a3d0 },
    { 0x1822, func_ov002_0224848c },
    { 0x183c, func_ov002_02249310 },
    { 0x183d, func_ov002_0224e8fc },
    { 0x1845, Ov002_ListCardsForMonsterReincarnation },
    { 0x1847, Ov002_ListCardsForLightenTheLoad },
    { 0x184c, func_ov002_0224cbfc },
    { 0x185d, func_ov002_0224848c },
    { 0x185e, func_ov002_0224848c },
    { 0x1864, func_ov002_0224eab4 },
    { 0x1867, func_ov002_022499b0 },
    { 0x1870, func_ov002_0224eb3c },
    { 0x1871, func_ov002_0224eb3c },
    { 0x1872, func_ov002_0224eb3c },
    { 0x1876, func_ov002_0224ed8c },
    { 0x1879, func_ov002_0224915c },
    { 0x187a, func_ov002_0224ee48 },
    { 0x187e, func_ov002_0224848c },
    { 0x187f, Ov002_ListCardsForCentrifugalField },
    { 0x1880, Ov002_ListCardsForFulfillmentOfTheContract },
    { 0x1881, Ov002_ListCardsForReFusion },
    { 0x1889, Ov002_ListCardsForBeastSoulSwap },
    { 0x1895, Ov002_ListCardsForVampireGenesis },
    { 0x189a, func_ov002_0224a3d0 },
    { 0x189e, func_ov002_0224f370 },
    { 0x189f, func_ov002_02248bc0 },
    { 0x18a3, func_ov002_0224848c },
    { 0x18b4, func_ov002_0224a580 },
    { 0x18c5, func_ov002_0224f3e4 },
    { 0x18cb, Ov002_ListCardsForDoubleAttack },
    { 0x18cc, Ov002_ListCardsForBatteryCharger },
    { 0x18d4, Ov002_ListCardsForHeroSignal },
    { 0x18d9, Ov002_ListCardsForLevelConversionLab },
    { 0x18da, Ov002_ListCardsForRockBombardment },
    { 0x18e0, func_ov002_0224aa14 },
    { 0x18f4, func_ov002_0224e390 },
    { 0x18f7, Ov002_ListCardsForWroughtweiler },
    { 0x18f8, func_ov002_0224f8ac },
    { 0x18fe, Ov002_ListCardsForPowerBond },
    { 0x1900, func_ov002_0224f9c0 },
    { 0x1907, func_ov002_0224848c },
    { 0x1908, Ov002_ListCardsForBubbleShuffle },
    { 0x190a, func_ov002_02249b88 },
    { 0x1918, func_ov002_0224848c },
    { 0x1919, func_ov002_02248bc0 },
    { 0x191e, func_ov002_0224d510 },
    { 0x191f, Ov002_ListCardsForFusionRecovery },
    { 0x1920, func_ov002_0224fb58 },
    { 0x1921, Ov002_ListCardsForDragonsMirror },
    { 0x1927, Ov002_ListCardsForSpiritualEarthArtKurogane },
    { 0x192b, Ov002_ListCardsForARivalAppears },
    { 0x1935, func_ov002_0224ff28 },
    { 0x1938, func_ov002_02250044 },
    { 0x1939, func_ov002_02250234 },
    { 0x193a, Ov002_ListCardsForDivineSwordPhoenixBlade },
    { 0x1944, Ov002_ListCardsForLevelModulation },
    { 0x194f, func_ov002_022499b0 },
    { 0x1951, Ov002_ListCardsForWaterDragon },
    { 0x195c, func_ov002_0224c69c },
    { 0x196a, func_ov002_02250540 },
    { 0x196f, Ov002_ListCardsForPotOfAvarice },
    { 0x1971, func_ov002_02249f68 },
    { 0x1972, func_ov002_02250670 },
    { 0x1973, func_ov002_0225070c },
    { 0x1974, func_ov002_022507c0 },
    { 0x1978, func_ov002_0224be50 },
    { 0x1979, Ov002_ListCardsForRollOut },
    { 0x197c, Ov002_ListCardsForArmedChanger },
    { 0x198d, Ov002_ListCardsForMagicalMallet },
    { 0x198e, Ov002_ListCardsForInfernoRecklessSummon },
    { 0x1990, func_ov002_02249b88 },
    { 0x1996, Ov002_ListCardsForWhiteHornsD },
    { 0x19a7, func_ov002_022499b0 },
    { 0x19ac, Ov002_ListCardsForMagnetCircleLV2 },
    { 0x19ad, Ov002_ListCardsForAncientGearFactory },
    { 0x19ae, Ov002_ListCardsForAncientGearDrill },
    { 0x19b1, func_ov002_0224c69c },
    { 0x19b5, func_ov002_0224848c },
    { 0x19b6, Ov002_ListCardsForDamageCondenser },
    { 0x19c0, func_ov002_0224b550 },
    { 0x19c5, func_ov002_022512a4 },
    { 0x19ca, func_ov002_0224a580 },
    { 0x19d7, Ov002_ListCardsForSymbolOfHeritage },
    { 0x19d8, func_ov002_0224848c },
    { 0x19dc, func_ov002_02251484 },
    { 0x19dd, func_ov002_02251484 },
    { 0x19ec, func_ov002_022515b0 },
    { 0x19f4, func_ov002_0224c57c },
    { 0x1a03, Ov002_ListCardsForDestinyHeroCaptainTenacious },
    { 0x1a05, Ov002_ListCardsForDestinyHeroDreadmaster },
    { 0x1a0c, func_ov002_0224848c },
    { 0x1a10, func_ov002_022517c0 },
    { 0x1a12, Ov002_ListCardsForOOversoul },
    { 0x1a13, Ov002_ListCardsForHEROFlash },
    { 0x1a16, Ov002_ListCardsForDTime },
    { 0x1a17, Ov002_ListCardsForDestinySignal },
    { 0x1a1a, func_ov002_0224848c },
    { 0x1a24, func_ov002_02251bb0 },
    { 0x1a25, func_ov002_02251bb0 },
    { 0x1a26, func_ov002_02251c3c },
    { 0x1a2b, func_ov002_02251d00 },
    { 0x1a2c, func_ov002_02251d00 },
    { 0x1a2d, func_ov002_02251d00 },
    { 0x1a2e, func_ov002_02251d00 },
    { 0x1a31, Ov002_ListCardsForCelestialTransformation },
    { 0x1a36, Ov002_ListCardsForMiraculousDescent },
    { 0x1a42, func_ov002_0224e8fc },
    { 0x1a5c, Ov002_ListCardsForVehicroidConnectionZone },
    { 0x1a5d, Ov002_ListCardsForWonderGarage },
    { 0x1a61, Ov002_ListCardsForDestinyHeroDasher },
    { 0x1a64, Ov002_ListCardsForDestinyHeroFearMonger },
    { 0x1a6a, Ov002_ListCardsForDSpirit },
    { 0x1a6b, Ov002_ListCardsForDestinyMirage },
    { 0x1a6c, func_ov002_0224848c },
    { 0x1a76, func_ov002_0224848c },
    { 0x1a7b, Ov002_ListCardsForFakeHero },
    { 0x1a7c, Ov002_ListCardsForCommonSoul },
    { 0x1a7d, Ov002_ListCardsForSpellCalling },
    { 0x1a7e, Ov002_ListCardsForFutureFusion },
    { 0x1a7f, Ov002_ListCardsForOverloadFusion },
    { 0x1a80, Ov002_ListCardsForElementalHeroAirman },
    { 0x1a8d, Ov002_ListCardsForMiracleJurassicEgg },
    { 0x1a8f, Ov002_ListCardsForBabycerasaurus },
    { 0x1a97, func_ov002_02252914 },
    { 0x1a98, func_ov002_02252998 },
    { 0x1a9b, Ov002_ListCardsForFossilExcavation },
    { 0x1aa1, func_ov002_0224d718 },
    { 0x1aa2, Ov002_ListCardsForSurvivalInstinct },
    { 0x1aa9, Ov002_ListCardsForSeismicShockwave },
    { 0x1aae, func_ov002_02252c08 },
    { 0x1aaf, func_ov002_02252c08 },
    { 0x1ab0, func_ov002_02252c08 },
    { 0x1ab1, Ov002_ListCardsForCyberdarkDragon },
    { 0x1ad6, func_ov002_0224848c },
    { 0x1ad7, func_ov002_0224848c },
    { 0x1adc, func_ov002_0224848c },
    { 0x1add, func_ov002_0224848c },
    { 0x1af4, Ov002_ListCardsForRitualForegone },
    { 0x1af5, Ov002_ListCardsForInstantFusion },
    { 0x1af9, func_ov002_02249268 },
    { 0x1afb, Ov002_ListCardsForLevelDown },
    { 0x1b17, Ov002_ListCardsForAncientGearWorkshop },
    { 0x1b1d, Ov002_ListCardsForBurialFromADifferentDimension },
    { 0x1b1f, func_ov002_022517c0 },
    { 0x1b22, Ov002_ListCardsForReturnSoul },
    { 0x1b25, func_ov002_022499b0 },
    { 0x1b26, Ov002_ListCardsForDestinyDraw },
    { 0x1b27, Ov002_ListCardsForOverDestiny },
    { 0x1b44, func_ov002_0224b550 },
    { 0x1b53, func_ov002_02253304 },
    { 0x1b62, func_ov002_0224ee48 },
    { 0x1b65, func_ov002_0224b3b0 },
    { 0xfffe, func_ov002_02259b4c },
    { 0xffff, func_ov002_02253390 },
};
